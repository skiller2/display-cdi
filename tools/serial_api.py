#!/usr/bin/env python3
"""
Puente UART <-> API HTTP de la central CDI.

El display habla por serie con la PC; la PC consulta la central real por HTTP.

  display {"cmdGetData":"SSI_xxx"}          -> GET  /api/...  -> trama serie
  display {"cmdACK"|"cmdReset"|"cmdTest"}   -> POST /api/cmd
  display {"cmdSetData":{...}}              -> POST /api/cmd, devuelve RESULT
  PC consulta estado y lineas cada --poll s -> trama serie solo si cambió

Uso:
    pip install pyserial
    python tools/serial_api.py COM5 http://192.168.1.50
"""
import argparse
import base64
import json
import queue
import re
import threading
import time
import urllib.request

import serial

from sim_central import FrameReader, build_frame

# SSI -> URL (pages/*.json y paginas_web en la central)
SSI_URL = {
    "SSI_CONFIGWIFI": "/api/config/wifi",
    "SSI_BARRAESTADOS": "/api/barstatus",
    "SSI_ESTADOLINEAS": "/api/linesstatus",
    "SSI_TIEMPO": "/api/tiempo",
    "SSI_CONFIGRAL": "/api/config/general",
    "SSI_CONFIGLINEAS": "/api/config/lineas",
    "SSI_CONFIGENTRADAS": "/api/config/entradas",
    "SSI_GETUSUARIOS": "/api/config/usuarios",
    "SSI_GETTELEGRAM": "/api/config/telegram",
    "SSI_GETREPORTES": "/api/config/report",
    "SSI_CANTLI": "/api/config/lye",
    "SSI_TOUTPUTS": "/api/config/toutputs",
    "SSI_IZONES": "/api/config/zonas",
    "SSI_IDEVICES": "/api/config/inalambricos",
    "SSI_RZONES": "/api/config/zonasrobo",
}
# Se consultan solos: la API no avisa cambios como lo hace la central por serie
# SSI_GETUSUARIOS: el teclado PIN del display usa los usuarios de la central
POLL = ("SSI_BARRAESTADOS", "SSI_ESTADOLINEAS", "SSI_GETUSUARIOS")
COMMANDS = ("cmdACK", "cmdReset", "cmdTest", "cmdPair")
# Reportes: la API devuelve todo junto (~100 KB); por serie van de a REPORT_PAGE
REPORT_PAGE = 15
REPORT_TIMEOUT_S = 20
REPORT_KEYS = ("date", "type", "number", "status", "gps")
# Sin cambios se reenvia igual cada RESEND_S (por si el display se reinicio)
RESEND_S = 30


def hide_users(text):
    """No mostrar en consola usuarios (base64 de nombres y codigos) ni datos de Telegram."""
    return re.sub(r'("(?:USR|token|chatID|PASS_STA|PASS_AP)"\s*:\s*")[^"]*', r"\g<1>***", text)


class Bridge:
    def __init__(self, a):
        # "localhost" en Windows prueba primero IPv6: ~2 s extra por pedido
        self.base = a.url.rstrip("/").replace("//localhost", "//127.0.0.1")
        self.timeout = a.timeout
        self.verbose = a.verbose
        self.headers = {}
        if a.password:
            token = base64.b64encode(f"{a.user}:{a.password}".encode()).decode()
            self.headers["Authorization"] = "Basic " + token
        self.ser = serial.Serial(a.port, a.baud, timeout=0.1)
        self.last = {}
        self.lock = threading.Lock()  # escritura serie desde dos hilos
        self.reports = []             # lista completa, del mas nuevo al mas viejo
        self.report_pos = 0
        self.report_busy = False

    def send_frame(self, obj):
        frame = build_frame(obj)  # ValueError si supera 2048 B
        with self.lock:
            self.ser.write(frame)

    def report_page(self, restart):
        """En otro hilo: bajar la lista tarda y no debe frenar el keepalive."""
        try:
            if restart or not self.reports:
                data = self.http(SSI_URL["SSI_GETREPORTES"], timeout=REPORT_TIMEOUT_S)
                self.reports = sorted(data["REPORTES"], key=lambda r: int(r["date"]), reverse=True)
                self.report_mac = data.get("MAC", "")
                self.report_pos = 0
            start = self.report_pos
            page = [{k: r[k] for k in REPORT_KEYS if k in r}
                    for r in self.reports[start:start + REPORT_PAGE]]
            self.report_pos = start + len(page)
            # logsSentPart como la central: -1 en la primera pagina
            part = -1 if start == 0 else len(self.reports) - start
            self.send_frame({"MAC": self.report_mac, "totalLogs": len(self.reports),
                             "logsSentPart": part, "REPORTES": page})
            print(f">> reportes {start + 1}-{self.report_pos} de {len(self.reports)}")
        except (OSError, ValueError, KeyError, TypeError) as e:
            print("!! reportes:", e)
        finally:
            self.report_busy = False

    def http(self, path, body=None, timeout=None):
        headers = dict(self.headers)
        if body is not None:
            headers["Content-Type"] = "application/json"
        req = urllib.request.Request(self.base + path, data=body, headers=headers)
        with urllib.request.urlopen(req, timeout=timeout or self.timeout) as r:
            return json.loads(r.read().decode("utf-8", errors="replace"))

    def forward(self, ssi, only_changes=False):
        """GET a la API y envío por serie."""
        obj = self.http(SSI_URL[ssi])
        # TIMESTAMP cambia siempre: no cuenta como cambio
        data = {k: v for k, v in obj.items() if k != "TIMESTAMP"}
        old, sent = self.last.get(ssi, (None, 0.0))
        if only_changes and old == data and time.monotonic() - sent < RESEND_S:
            return
        self.send_frame(obj)
        self.last[ssi] = (data, time.monotonic())
        if self.verbose or (ssi != "SSI_TIEMPO"):
            print(f">> {ssi}" + (f" {hide_users(json.dumps(obj))}" if self.verbose else ""))

    def handle(self, obj):
        """Mensaje recibido del display."""
        ssi = obj.get("cmdGetData")
        if ssi == "SSI_GETREPORTES":
            if not self.report_busy:
                self.report_busy = True
                threading.Thread(target=self.report_page, args=(bool(obj.get("restart")),),
                                 daemon=True).start()
        elif ssi is not None:
            if ssi in SSI_URL:
                self.forward(ssi)
            else:
                print("!! SSI sin URL:", ssi)
        elif any(c in obj for c in COMMANDS):
            rta = self.http("/api/cmd", json.dumps(obj).encode())
            print("-- /api/cmd:", rta)
            self.last.clear()  # reenviar estado en la próxima consulta
        elif "cmdSetData" in obj:  # guardado desde las pantallas de configuracion
            rta = self.http("/api/cmd", json.dumps(obj).encode())
            print("-- /api/cmd (cmdSetData):", rta)
            self.send_frame(rta)  # {"RESULT":...} para el display
        elif obj.get("cmd") == "getStatus":
            for s in POLL:
                self.forward(s)
        else:
            print("!! mensaje desconocido:", obj)

    def safe(self, func, *args):
        try:
            func(*args)
        except (OSError, ValueError) as e:  # red, HTTP, JSON inválido, trama grande
            if isinstance(e, serial.SerialException):
                raise
            # Sin respuesta al keepalive: el display muestra "Sin conexion"
            print("!!", e)

    def run(self, poll):
        # Un solo hilo para HTTP: la central es un ESP32
        rx = queue.Queue()
        threading.Thread(target=self._read, args=(rx,), daemon=True).start()
        next_poll = 0.0
        while True:
            try:
                item = rx.get(timeout=0.1)
            except queue.Empty:
                item = None
            if isinstance(item, Exception):
                raise item
            if item is not None:
                self.safe(self.handle, item)
            if time.monotonic() >= next_poll:
                for s in POLL:
                    self.safe(self.forward, s, True)
                next_poll = time.monotonic() + poll

    def _read(self, rx):
        reader = FrameReader()
        try:
            while True:
                for payload, ok in reader.feed(self.ser.read(self.ser.in_waiting or 1)):
                    txt = payload.decode(errors="replace")
                    if not ok:
                        print("<< CRC MAL", txt)
                        continue
                    try:
                        obj = json.loads(txt)
                    except ValueError:
                        print("<< JSON MAL", txt)
                        continue
                    if not isinstance(obj, dict):
                        continue
                    keepalive = obj.get("cmdGetData") == "SSI_TIEMPO"
                    if keepalive and not rx.empty():
                        continue  # HTTP lento: no acumular keepalives
                    if self.verbose or not keepalive:
                        print("<<", hide_users(txt))
                    rx.put(obj)
        except serial.SerialException as e:
            rx.put(e)


def main():
    ap = argparse.ArgumentParser(description="Puente serie <-> API de la central CDI")
    ap.add_argument("port", help="puerto serie, ej: COM5")
    ap.add_argument("url", help="URL de la central, ej: http://192.168.1.50")
    ap.add_argument("--baud", type=int, default=9600)
    ap.add_argument("--user", default="admin")
    ap.add_argument("--password", default="")
    ap.add_argument("--poll", type=float, default=2.0, metavar="SEG",
                    help="cada cuánto consultar estado y líneas (default 2)")
    ap.add_argument("--timeout", type=float, default=3.0, metavar="SEG")
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()

    bridge = Bridge(a)
    print(f"Puente {a.port} @ {a.baud} <-> {bridge.base}. Ctrl+C = salir")
    try:
        bridge.run(a.poll)
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
