# tools

## serial_api.py — Puente serie ↔ API

Conecta el display (UART) con una central real por HTTP.

```
python tools/serial_api.py COM5 http://192.168.1.50
python tools/serial_api.py COM5 http://192.168.1.50 --password CLAVE --poll 2 -v
```

- `{"cmdGetData":"SSI_xxx"}` → `GET /api/...` → respuesta por serie.
- `cmdACK` / `cmdReset` / `cmdTest` → `POST /api/cmd`.
- `{"cmdSetData":{…}}` (Guardar en pantallas de configuración) → `POST /api/cmd`; devuelve `RESULT`. Requiere firmware de central con `cmdSetData`.
- Estado, líneas y usuarios: consulta cada `--poll` s, envía si cambian (o cada 30 s).
- `SSI_GETINFOSYS`: la central no tiene ruta HTTP para ese comando; el puente arma la información con la API (instalación, firmware, uptime, RAM, MAC, hora, WiFi, batería, módulos y, tras ~6 s, motivo de reinicio y cantidad de reportes) y la IP solo si la URL es una IP. Chip, CPU y memoria detallada no están disponibles y se ven como `-`.
- Reportes: la API devuelve todo junto; el puente envía de a 15 por pedido, del más nuevo al más viejo.
- `localhost` se usa como `127.0.0.1` (evita ~2 s extra por pedido en Windows).
- `SSI_GETINFOSYS` no tiene URL en la central.
- Máximo 2048 B por trama.

## sim_central.py — Simulador de la central CDI

Simula desde la PC los mensajes JSON que la central CDI manda al display por UART. Sirve para probar la pantalla Main (spec `specs/001-main-panel`) sin el panel real.

### Requisitos

- Python 3.8+
- `pyserial`:
  ```
  pip install pyserial
  ```
- Un adaptador USB-serie (3.3 V) conectado a la UART del display:

  | Adaptador | Display |
  |-----------|---------|
  | TX | RX (`UART_RX_GPIO`) |
  | RX | TX (`UART_TX_GPIO`) |
  | GND | GND |

  Los pines están en `main/main.c` (`UART_RX_GPIO` / `UART_TX_GPIO`). La velocidad es 9600 baudios.

### Uso

```
python tools/sim_central.py COM5              # menú interactivo
python tools/sim_central.py COM5 --auto 2     # envía el estado cada 2 s, sin menú
python tools/sim_central.py COM5 -v           # muestra el JSON de cada envío
python tools/sim_central.py COM5 --baud 115200
```

En Linux/macOS el puerto es `/dev/ttyUSB0`, `/dev/tty.usbserial-…`, etc.

Al conectarse envía el estado completo una vez.

**Keepalive:** el display pide la hora cada 1 s con `{"cmdGetData":"SSI_TIEMPO"}` y el simulador responde `{"TIEMPO":"2026-11-21T12:21:11-03:00","MAC":"…","TIMESTAMP":N}`. Esa respuesta mantiene el enlace vivo y el display usa el primer `TIMESTAMP` tras arrancar, y luego cada 24 h, para poner su hora (la guarda en NVS); entre resincronizaciones lo compara con su reloj: si difieren más de 5 s muestra la barra "Diferencia de hora con la central" en Main. Opcionalmente `--keepalive SEG` reenvía además `barstatus` cada `SEG` s (por defecto `0`, desactivado).

### Comandos del menú

| Comando | Acción |
|---------|--------|
| `h` | Ayuda |
| `s` | Enviar `barstatus` |
| `l` | Enviar `LINEAS` + `ENTRADAS` |
| `u` | Enviar `USR` (usuarios) |
| `a` | Enviar todo |
| `f <CLAVE>` | Alternar un flag de `barstatus` y enviar (`f ALARMA`, `f FALLA`, `f MANUALMODE`…) |
| `b <0-100>` | Batería % y enviar |
| `m <MOD> <v>` | Estado de un módulo y enviar (`m O2 0`). MOD: `I1` `I2` `O1` `O2`; v: `1` normal, `0` falla (barra), `-1` no instalado |
| `L <n> <estado>` | Estado de la línea `n` (`L 1 2` = línea 1 en alarma) |
| `E <n> <estado>` | Estado de la entrada `n` |
| `le <n> <0\|1>` | Habilitar o deshabilitar la línea `n` |
| `ie <n> <0\|1>` | Habilitar o deshabilitar la entrada `n` |
| `r` | Estados aleatorios y enviar todo |
| `raw <json>` | Enviar un JSON crudo (`raw {"barstatus":{"ALARMA":true}}`) |
| `bad` | Enviar una trama con CRC roto (el display la debe descartar) |
| `big` | Enviar una trama > 2048 B (el display la debe descartar) |
| `v` | Verbose on/off: JSON de cada envío y log del keepalive |
| `p` | Dejar de responder el keepalive o reanudarlo (a los 5 s el display muestra "Sin conexion con la central") |
| `t` | Enviar `TIEMPO` ahora, sin que lo pida el display |
| `o <seg>` | Desfasar el `TIMESTAMP` (en segundos) para probar la falla de hora (`o 10` la dispara; `o 0` la quita). Usarlo **después** de que el display arrancó: el primer `TIMESTAMP` pone su hora |
| `k` | Estado del keepalive: pedidos de hora recibidos, último, pausado y desfase |
| `q` | Salir |

### Códigos de estado

| Líneas | | Entradas | |
|---|---|---|---|
| 0 | Normal | 0 | Normal |
| 2 | Alarma | 1 | Alarma |
| 3 | Pre-alarma | 4 | Alarma técnica |
| 4 | Alarma técnica | 5 | Falla |
| 6 | Abierto | 8 | Deshabilitado |
| 7 | Cortocircuito | 9 | PDM |
| 8 | Deshabilitado | 10 | ACK (aviso) |
| 19 | Robo | 11 | Reset (aviso) |
| 21–26 | Puerta / presencia / temperatura / baja presión / corte / evacuación | 12 | Aborto |

### Estado inicial

- `barstatus`: todo en normal, batería 100 %, alimentación y red OK, modo automático.
- Líneas 1–10: habilitadas la 1 y la 2.
- Entradas 1–14: deshabilitadas.
- Usuarios: `Operador` / 1111 / nivel 1 y `Tecnico` / 2222 / nivel 2.
- MAC: `D4-8A-FC-C8-46-58`.

### Respuestas automáticas

El simulador muestra cada trama que manda el display (`<< OK …` o `<< CRC MAL …`) y responde como la central:

| Recibe | Responde |
|--------|----------|
| `{"MAC":…,"cmd":"getStatus"}` | `barstatus`, `LINEAS` + `ENTRADAS` y `USR` |
| `{"cmdTest":{}}` | `barstatus` con `TEST=true` |
| `{"cmdReset":{}}` | Todo a normal y envío completo |
| `{"cmdACK":{}}` | Solo lo muestra |
| `{"cmdGetData":"SSI_CONFIGRAL"}` | `cfgGeneral` |
| `{"cmdGetData":"SSI_CANTLI"}` | `getCantLi` |
| `{"cmdGetData":"SSI_CONFIGLINEAS"}` | `cfgLines` |
| `{"cfgLines":[…]}` | Aplica en memoria, responde `{"RESULT":"OK"}` y envía el estado |
| `{"cmdGetData":"SSI_CONFIGENTRADAS"}` / `SSI_RZONES` / `SSI_TOUTPUTS` | `cfgInputs` / `cfgZonesRobo` / `OUTPUTS` |
| `{"cmdGetData":"SSI_GETUSUARIOS"}` / `{"cfgUsers":{"USR":…}}` | `USR` / aplica en memoria y responde `RESULT` |
| `{"cmdGetData":"SSI_GETTELEGRAM"}` / `{"cfgTelegram":{…}}` | `cfgTelegram` / aplica en memoria y responde `RESULT` |
| `{"cmdGetData":"SSI_CONFIGWIFI"}` / `{"cfgWifi":{…}}` | `cfgWifi` / aplica en memoria y responde `RESULT` |
| `{"cmdGetData":"SSI_BARRAESTADOS"}` / `SSI_ESTADOLINEAS` (el display los pide al arrancar y al reconectar) | `barstatus` / `LINEAS` + `ENTRADAS` |
| `{"cmdGetData":"SSI_GETREPORTES"}` (`"restart":true` vuelve al más nuevo) | 15 `REPORTES` de prueba por pedido (40 en total) |
| `{"cmdGetData":"SSI_IZONES"}` / `SSI_IDEVICES` | `cfgZones` / `cfgInalambricos` |
| `{"cfgZones"\|"cfgInalambricos":[…]}` | Aplica en memoria y responde `RESULT` |
| `{"cmdPair":{}}` | Agrega un dispositivo sin registrar |
| `{"cmdGetData":"SSI_GETINFOSYS"}` (la pantalla Sistema lo pide cada 3 s) | Información de la central (`chip`, `firmware`, `uptime_s`, `heap`…) |
| `{"cfgFactory":{"MODE":"FULL"}}` | Vuelve los datos del simulador a los iniciales, responde `RESULT` y simula un reinicio (8 s sin responder) |
| `{"cfgInputs"\|"cfgZonesRobo"\|"cfgOutputs":[…]}` | Aplica en memoria y responde `{"RESULT":"OK"}` |
| `{"cfgGeneral":{…}}` | Guarda en memoria (se pierde al cerrar) y responde `{"RESULT":"OK"}` |
| (cada `cmdGetData`) | Además de los datos, `{"RESULT":"OK"}`, como la central actual |
| `{"cmdGetData":"SSI_TIEMPO"}` | `{"TIEMPO":"2026-11-21T12:21:11-03:00","MAC":"…","TIMESTAMP":N}` (sin log; con `v` muestra pedido y respuesta, 1 por segundo; ver `k`) |

Los guardados llegan envueltos: `{"cmdSetData":{"cfgGeneral":{…}}}` (igual para las demás secciones).

### Formato de trama

```
[AA 55][len u16 LE][crc16 u16 LE][JSON compacto UTF-8]
```

- `crc16 = esp_crc16_le(0xFFFF, payload, len)`: CRC-16 reflejado (polinomio 0x8408), con complemento a la entrada y a la salida.
- Payload máximo: 2048 bytes. `LINEAS` + `ENTRADAS` por defecto ocupa ~1860 B.

### Verificar el CRC

Tocar **ACK** en el display. Si el simulador muestra `<< OK {"cmdACK":{}}`, el CRC coincide en los dos sentidos.
