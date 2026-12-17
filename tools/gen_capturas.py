"""Genera capturas aproximadas de las pantallas del display para el manual.

Lee el diseño de EEZ Studio (main/ui/Change Screen.eez-project) y dibuja cada
pantalla en PNG de 800x480 con datos de ejemplo. No es el render real de LVGL:
fuentes e íconos son parecidos, no iguales. Sirve hasta tener fotos reales.

Uso:  python tools/gen_capturas.py      -> docs/manual/img/*.png
Requiere Pillow (pip install pillow). Pensado para Windows (fuentes Segoe UI).
"""
import csv
import json
import re
import unicodedata
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parent.parent
EEZ = ROOT / "main/ui/Change Screen.eez-project"
CSV = ROOT / "main/i18n/textos.csv"
OUT = ROOT / "docs/manual/img"

W, H = 800, 480
FONT_DIR = Path("C:/Windows/Fonts")
SIZES = {"MONTSERRAT_16": 16, "MONTSERRAT_20": 20, "MONTSERRAT_24": 24, "MONTSERRAT_32": 32}

# Símbolos de LVGL (FontAwesome) -> parecidos en Segoe UI Symbol
SYMBOLS = {"\uf00c": "✔", "\uf021": "⟳", "\uf04b": "▶", "\uf013": "⚙", "\uf071": "⚠",
           "\uf053": "❮", "\uf00d": "✕", "\uf55a": "⌫", "\uf077": "▲", "\uf078": "▼"}


def font(size, bold=False):
    name = "seguisym.ttf" if size is None else ("segoeuib.ttf" if bold else "segoeui.ttf")
    return ImageFont.truetype(str(FONT_DIR / name), size or 20)


def sym_font(size):
    return ImageFont.truetype(str(FONT_DIR / "seguisym.ttf"), size)


def slug(s):
    s = unicodedata.normalize("NFKD", s).encode("ascii", "ignore").decode()
    s = re.sub(r"[^a-z0-9]+", "_", s.lower()).strip("_")
    return s[:40].rstrip("_")


def load_texts():
    t = {}
    with open(CSV, encoding="utf-8") as f:
        for row in csv.reader(f):
            if not row or row[0] == "es":
                continue
            es = row[0].replace("\\n", "\n")
            k = slug(es.replace("\n", " "))
            n, key = 2, k
            while key in t:
                key = f"{k}_{n}"
                n += 1
            t[key] = es
    return t


TEXTS = load_texts()


def tr(o):
    txt = o.get("text") or ""
    if o.get("textType") == "translated-literal":
        return TEXTS.get(txt, txt)
    return txt


def style(o):
    return o.get("localStyles", {}).get("definition", {}).get("MAIN", {}).get("DEFAULT", {})


def draw_text(d, xy, text, size=20, color="#000", bold=False, anchor="la"):
    """Texto con símbolos de LVGL reemplazados; soporta varias líneas."""
    f = font(size, bold)
    lines = text.split("\n")
    x, y = xy
    lh = int(size * 1.25)
    if anchor[1] == "m":
        y -= lh * (len(lines) - 1) / 2
    for ln in lines:
        parts = re.split(r"([\uf000-\uf8ff])", ln)
        widths = [sym_font(size).getlength(SYMBOLS.get(p, "?")) if re.fullmatch(r"[\uf000-\uf8ff]", p)
                  else f.getlength(p) for p in parts]
        tw = sum(widths)
        cx = x - (tw / 2 if anchor[0] == "m" else 0)
        for p, w in zip(parts, widths):
            if re.fullmatch(r"[\uf000-\uf8ff]", p):
                d.text((cx, y), SYMBOLS.get(p, "?"), font=sym_font(size), fill=color, anchor="l" + anchor[1])
            else:
                d.text((cx, y), p, font=f, fill=color, anchor="l" + anchor[1])
            cx += w
        y += lh


def render(o, d, ox, oy, pw, ph, overrides):
    if o.get("hiddenFlag") and o.get("identifier") not in overrides.get("show", ()):
        return
    if o.get("identifier") in overrides.get("hide", ()):
        return
    t = o["type"]
    st = style(o)
    x, y, w, h = ox + o["left"], oy + o["top"], o["width"], o["height"]
    ident = o.get("identifier", "")
    size = SIZES.get(st.get("text_font"), 20)
    color = st.get("text_color", "#000")
    txt = overrides.get("text", {}).get(ident, tr(o))

    if t == "LVGLScreenWidget":
        d.rectangle([0, 0, W, H], fill=overrides.get("bg", st.get("bg_color", "#808080")))
    elif t in ("LVGLContainerWidget", "LVGLButtonWidget", "LVGLPanelWidget"):
        if t == "LVGLButtonWidget":
            fill, border, bw, r = st.get("bg_color", "#f8f9fa"), st.get("border_color", "#000"), st.get("border_width", 2), st.get("radius", 8)
        else:
            fill = st.get("bg_color") if st.get("bg_opa", 255) else None
            border = st.get("border_color", "#000") if st.get("border_width") else None
            bw, r = st.get("border_width", 0), st.get("radius", 0)
        if fill or border:
            d.rounded_rectangle([x, y, x + w, y + h], r, fill=fill, outline=border, width=bw or 1)
        for c in o.get("children", []):
            if t == "LVGLButtonWidget" and c["type"] == "LVGLLabelWidget":
                cs = style(c)
                draw_text(d, (x + w / 2, y + h / 2), overrides.get("text", {}).get(c.get("identifier", ""), tr(c)),
                          SIZES.get(cs.get("text_font"), 20), cs.get("text_color", "#000"), anchor="mm")
            else:
                pad = st.get("pad_left", 0) if t == "LVGLContainerWidget" else 0
                render(c, d, x + pad, y + st.get("pad_top", 0) if t == "LVGLContainerWidget" else y, w, h, overrides)
        return
    elif t == "LVGLLabelWidget":
        if st.get("align") == "CENTER":
            draw_text(d, (ox + pw / 2, oy + ph / 2), txt, size, color, anchor="mm")
        elif w >= 700 and o["left"] == 0:
            draw_text(d, (x + w / 2, y + 14), txt, size, color, anchor="mm")
        elif st.get("align") == "LEFT_MID":
            draw_text(d, (x, oy + ph / 2), txt, size, color, anchor="lm")
        else:
            draw_text(d, (x, y), txt, size, color)
    elif t == "LVGLTextareaWidget":
        d.rounded_rectangle([x, y, x + w, y + h], 6, fill="#ffffff", outline="#a0a0a0", width=1)
        val = overrides.get("text", {}).get(ident)
        ph_ = o.get("placeholder", "")
        draw_text(d, (x + 10, y + min(h, 44) / 2), val if val is not None else ph_, 18,
                  "#000" if val is not None else "#9e9e9e", anchor="lm")
    elif t == "LVGLCheckboxWidget":
        on = ident in overrides.get("checked", ())
        d.rounded_rectangle([x, y + 2, x + 22, y + 24], 4, fill="#2196f3" if on else "#fff", outline="#2196f3", width=2)
        if on:
            d.text((x + 11, y + 13), "✔", font=sym_font(16), fill="#fff", anchor="mm")
        draw_text(d, (x + 32, y + 13), txt, 20, color, anchor="lm")
    elif t == "LVGLDropdownWidget":
        opts = o.get("options", "")
        if "\n" not in opts:   # clave traducida de toda la lista: tomar la 1.a opción conocida
            keys = [k for k in TEXTS if opts.startswith(k)]
            opts = TEXTS[max(keys, key=len)] if keys else opts
        first = overrides.get("text", {}).get(ident, opts.split("\n")[0])
        d.rounded_rectangle([x, y, x + w, y + h], 6, fill="#fff", outline="#a0a0a0", width=1)
        draw_text(d, (x + 12, y + h / 2), first, 18, "#000", anchor="lm")
        d.text((x + w - 20, y + h / 2), "▼", font=sym_font(14), fill="#333", anchor="mm")
    for c in o.get("children", []):
        render(c, d, x, y, w, h, overrides)


def screen(name, overrides=None):
    p = json.loads(EEZ.read_text(encoding="utf-8"))
    pg = next(g for g in p["userPages"] if g["name"] == name)
    img = Image.new("RGB", (W, H), "#808080")
    d = ImageDraw.Draw(img)
    render(pg["components"][0], d, 0, 0, W, H, overrides or {})
    return img, d


# ---- Elementos que el firmware crea en C (no están en EEZ) ------------------
BAR = {"red": ("#f8d7da", "#f5c6cb", "#721c24"), "orange": ("#fcd6a4", "#fbc784", "#7d4925"),
       "yellow": ("#fff3cd", "#ffeeba", "#856404"), "green": ("#d1e7dd", "#badbcc", "#0f5132")}


def load_icons():
    """Íconos reales del display: main/icons/ui_icons.c (ARGB8888 en orden B G R A, 36x36)."""
    src = (ROOT / "main/icons/ui_icons.c").read_text(encoding="utf-8")
    icons = {}
    for name, body in re.findall(r"static const uint8_t (\w+)_map\[\] = \{(.*?)\};", src, re.S):
        b = bytes(int(x, 16) for x in re.findall(r"0x[0-9a-fA-F]{2}", body))
        rgba = bytearray(len(b))
        rgba[0::4], rgba[1::4], rgba[2::4], rgba[3::4] = b[2::4], b[1::4], b[0::4], b[3::4]
        icons[name] = Image.frombytes("RGBA", (36, 36), bytes(rgba))
    return icons


ICONS = load_icons()


def paste_icon(img, name, cx, cy):
    ic = ICONS[name]
    img.paste(ic, (int(cx - 18), int(cy - 18)), ic)
SYS_BG = {"red": "#dc3545", "orange": "#fd7e14", "yellow": "#f5c000", "green": "#198754", "unknown": "#808080"}


def bars(img, d, items, y=68):
    for col, icon, title, sub in items:
        bg, br, tc = BAR[col]
        d.rounded_rectangle([8, y, 792, y + 56], 4, fill=bg, outline=br)
        paste_icon(img, icon, 30, y + 28)
        draw_text(d, (58, y + (16 if sub else 28)), title, 20, tc, bold=True, anchor="lm")
        if sub:
            draw_text(d, (58, y + 40), sub, 16, tc, anchor="lm")
        y += 62


def main_screen(color, items=(), clock="14:32:05", manual=False, hide_conn=True):
    ov = {"bg": SYS_BG[color], "text": {"main_clock": clock, "st_autman": "MAN" if manual else "AUT"}}
    if not hide_conn:
        ov["show"] = ("fault_conn",)
    img, d = screen("Main", ov)
    if manual:
        d.rounded_rectangle([226, 17, 292, 47], 6, fill="#ef4444")
        draw_text(d, (259, 32), "MAN", 20, "#fff", anchor="mm")
    # Botones del encabezado: el firmware reemplaza el símbolo de EEZ por el ícono de la web
    for bx, icon in ((540, "check"), (604, "reset"), (668, "test"), (732, "config")):
        d.rounded_rectangle([bx, 2, bx + 60, 62], 8, fill="#f8f9fa", outline="#000", width=2)
        paste_icon(img, icon, bx + 30, 32)
    bars(img, d, items, 68 + (62 if not hide_conn else 0))
    return img, d


def overlay(img):
    shade = Image.new("RGBA", img.size, (0, 0, 0, 128))
    out = Image.alpha_composite(img.convert("RGBA"), shade).convert("RGB")
    return out, ImageDraw.Draw(out)


def keypad(img, user="Usuario 1", digits=0, error=False):
    img, d = overlay(img)
    x0, y0 = 220, 20
    d.rectangle([x0, y0, x0 + 360, y0 + 440], fill="#303030")
    d.rounded_rectangle([x0 + 308, y0 + 12, x0 + 348, y0 + 52], 6, fill="#606060")
    d.text((x0 + 328, y0 + 32), "✕", font=sym_font(20), fill="#fff", anchor="mm")
    d.rounded_rectangle([x0 + 12, y0 + 12, x0 + 292, y0 + 52], 6, fill="#fff")
    draw_text(d, (x0 + 24, y0 + 32), user, 18, anchor="lm")
    d.text((x0 + 272, y0 + 32), "▼", font=sym_font(14), fill="#333", anchor="mm")
    d.rounded_rectangle([x0 + 12, y0 + 62, x0 + 348, y0 + 112], 6, fill="#fff",
                        outline="#ff6666" if error else "#fafafa", width=2)
    draw_text(d, (x0 + 24, y0 + 87), "•" * digits, 28, anchor="lm")
    keys = [["1", "2", "3", "⌫"], ["4", "5", "6", "✔"], ["7", "8", "9", ""], ["", "0", "", ""]]
    kw, kh = 78, 72
    for r, row in enumerate(keys):
        for c, k in enumerate(row):
            if not k:
                continue
            kx, ky = x0 + 16 + c * (kw + 6), y0 + 126 + r * (kh + 6)
            d.rounded_rectangle([kx, ky, kx + kw, ky + kh], 8, fill="#f0f0f0")
            f = sym_font(26) if k in "⌫✔" else font(26)
            d.text((kx + kw / 2, ky + kh / 2), k, font=f, fill="#000", anchor="mm")
    return img


def toast(img, title, text, error=False):
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([190, 360, 610, 460], 8, fill="#c62828" if error else "#2e7d32")
    draw_text(d, (400, 392), title, 24, "#fff", anchor="mm")
    draw_text(d, (400, 430), text, 20, "#fff", anchor="mm")
    return img


def table(img, cols, rows, y=101):
    """Filas de ejemplo bajo el encabezado de una tabla de EEZ (colores por fila opcionales)."""
    d = ImageDraw.Draw(img)
    for i, row in enumerate(rows):
        *cells, col = row if len(row) > len(cols) else (*row, None)
        bg = BAR[col][0] if col else ("#ffffff" if i % 2 == 0 else "#f0f0f0")
        d.rectangle([8, y, 792, y + 36], fill=bg, outline="#d0d0d0")
        for cx, c in zip(cols, cells):
            draw_text(d, (16 + cx, y + 18), c, 16, BAR[col][2] if col else "#000", anchor="lm")
        y += 36
    return img


def save(img, name):
    OUT.mkdir(parents=True, exist_ok=True)
    img.save(OUT / f"{name}.png", optimize=True)
    print("ok", name)


def main():
    img, d = screen("Splash", {"text": {"sp_status": "Cargando líneas y entradas..."}})
    save(img, "splash")

    img, d = main_screen("green")
    draw_text(d, (400, 250), "Edificio Central", 32, "#fff", anchor="mm")
    draw_text(d, (400, 300), "Equipo normalizado", 24, "#fff", anchor="mm")
    save(img, "main-normal")

    img, _ = main_screen("red", [
        ("red", "bell", "Línea 3 - Depósito", "Alarma"),
        ("orange", "bell", "Línea 5 - Oficinas", "Pre alarma"),
        ("yellow", "fault", "Línea 7 - Cocina", "Línea abierta"),
        ("yellow", "battery_fault", "Batería", "Falla 20%"),
    ])
    save(img, "main-alarma")

    img, _ = main_screen("yellow", [
        ("yellow", "fault", "Línea 2 - Hall", "Línea en corto"),
        ("yellow", "disconnect", "Falla", "Desconexión"),
    ])
    save(img, "main-falla")

    img, _ = main_screen("unknown", hide_conn=False, clock="--:--:--")
    save(img, "main-sin-conexion")

    base, _ = main_screen("green")
    save(keypad(base, digits=3), "pin")
    save(keypad(base, user="Usuario 2", digits=0, error=True), "pin-error")

    base, _ = main_screen("green")
    save(toast(base, "Reset", "Reset enviado correctamente"), "aviso")

    save(screen("Config")[0], "config")
    save(screen("Config", {"show": ("lang_panel",)})[0], "idioma")
    save(screen("Config", {"show": ("fa_panel",), "text": {"fa_status": ""}})[0], "fabrica")

    save(screen("General", {"text": {"gen_status": "Listo", "gen_name": "Edificio Central",
                                     "gen_location": "Planta baja, sala de control"},
                            "checked": ("gen_filter",)})[0], "general")
    save(screen("Lines", {"text": {"ln_status": "Listo", "ln_title": "Línea 3  (3 de 8)", "ln_alias": "Depósito"},
                          "checked": ("ln_enable",)})[0], "lineas")
    save(screen("Inputs", {"text": {"in_status": "Listo", "in_title": "Entrada 1  (1 de 4)",
                                    "in_alias": "Pulsador hall"}, "checked": ("in_enable",)})[0], "entradas")
    save(screen("Outputs", {"text": {"ot_status": "Listo", "ot_title": "M_O1 - Relé 1", "ot_alias": "Sirena",
                                     "ot_ton": "0", "ot_toff": "300"}, "checked": ("ot_enable",)})[0], "salidas")
    save(screen("RobZones", {"text": {"rz_status": "Listo", "rz_title": "Zona 1", "rz_alias": "Perímetro"},
                             "checked": ("rz_enable",)})[0], "zonas-robo")
    save(screen("Users", {"text": {"us_status": "Listo", "us_title": "Usuario 1  (1 de 2)",
                                   "us_name": "Operador", "us_code": "••••"}})[0], "usuarios")
    save(screen("WirelessZones", {"text": {"wz_status": "Listo", "wz_title": "Zona 1", "wz_alias": "Planta alta"},
                                  "checked": ("wz_enable",)})[0], "zonas-inalambricas")
    save(table(screen("Devices", {"text": {"wd_status": "Tocar una fila para editar"}, "hide": ("wd_panel",)})[0],
               [0, 190, 300, 550, 700],
               [("7C:87:CE:CB:42:3C", "Sí", "Pulsador hall", "Pulsador", "Zona 1"),
                ("7C:87:CE:CB:51:A0", "Sí", "Detector depósito", "Detector", "Zona 2"),
                ("7C:87:CE:CB:60:11", "No", "Sin registrar", "Detector", "Zona 1")]), "dispositivos")
    save(screen("Devices", {"text": {"wd_status": "Listo", "wd_name": "Pulsador hall", "wd_mac": "7C:87:CE:CB:42:3C"},
                            "show": ("wd_panel",), "checked": ("wd_enable",)})[0], "dispositivo-editar")
    save(screen("Network", {"text": {"nw_status": "Listo", "nw_sta_ssid": "Oficina", "nw_sta_pass": "••••••••",
                                     "nw_ap_ssid": "CDI-AP", "nw_ap_pass": "••••••••"}})[0], "red")
    save(screen("Telegram", {"text": {"tg_status": "Listo"}, "checked": ("tg_enable",)})[0], "telegram")
    save(table(screen("Reports", {"text": {"rp_status": "1 a 15 de 120"}})[0], [0, 200, 460],
               [("17/12/2026 14:30:12", "Línea 3 - Depósito", "Alarma", "red"),
                ("17/12/2026 14:31:40", "Sistema - Local", "Aceptación", None),
                ("17/12/2026 14:35:02", "Sistema - Local", "Reset", None),
                ("17/12/2026 09:12:55", "Línea 7 - Cocina", "Línea abierta", "yellow"),
                ("16/12/2026 22:04:10", "Sistema - Remoto", "Test Activado", None)]), "reportes")
    save(screen("SysInfo")[0], "sistema")


if __name__ == "__main__":
    main()
