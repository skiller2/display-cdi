#!/usr/bin/env python3
"""
Regenera las fuentes Montserrat de LVGL con acentos (español, portugués, italiano e inglés).

Las fuentes integradas de LVGL solo traen ASCII: faltan á é í ó ú ñ ü ç ã õ à è ì ò ù ¿ ¡ º ª.
Este script usa los mismos TTF y los mismos símbolos que LVGL (scripts/built_in_font) y agrega
el bloque Latin-1 completo (0xA0-0xFF) y algunos signos de puntuación y el euro.
Cada fuente conserva su nombre (lv_font_montserrat_NN): el código de EEZ y el propio no cambian.

Requisitos: Node.js (npm). La primera vez descarga la herramienta oficial lv_font_conv
(https://github.com/lvgl/lv_font_conv) en tools/.fontgen/ con npm.

Uso:
    python tools/gen_fonts.py            # genera main/fonts/lv_font_montserrat_{16,20,24,32}.c
    python tools/gen_fonts.py 16 20      # solo esos tamaños
"""
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LVGL_FONTS = ROOT / "managed_components" / "lvgl__lvgl" / "scripts" / "built_in_font"
WORK = ROOT / "tools" / ".fontgen"
OUT = ROOT / "main" / "fonts"

SIZES = (16, 20, 24, 32)       # los que usa la interfaz de EEZ
BPP = 4

# ASCII + Latin-1 (acentos de es/pt/it/en) + puntuacion tipografica + euro
RANGE = "0x20-0x7F,0xA0-0xFF,0x2013,0x2014,0x2018,0x2019,0x201C,0x201D,0x2022,0x2026,0x20AC"
# Simbolos de LVGL (LV_SYMBOL_*), iguales a built_in_font_gen.py
SYMBOLS = ("61441,61448,61451,61452,61452,61453,61457,61459,61461,61465,61468,61473,61478,61479,61480,"
           "61502,61507,61512,61515,61516,61517,61521,61522,61523,61524,61543,61544,61550,61552,61553,"
           "61556,61559,61560,61561,61563,61587,61589,61636,61637,61639,61641,61664,61671,61674,61683,"
           "61724,61732,61787,61931,62016,62017,62018,62019,62020,62087,62099,62212,62189,62810,63426,63650")

TTF = "Montserrat-Medium.ttf"
WOFF = "FontAwesome5-Solid+Brands+Regular.woff"
CONV_VERSION = "1.5.3"


def run(cmd, cwd):
    print("  $", " ".join(cmd))
    subprocess.run(cmd, cwd=cwd, check=True, shell=(sys.platform == "win32"))


def quitar_guarda(path):
    """lv_font_conv envuelve la fuente en `#if LV_FONT_MONTSERRAT_NN`. Como las fuentes integradas
    de LVGL se desactivan en sdkconfig (para que estas ocupen su lugar), esa macro vale 0 y la
    guarda dejaria el archivo vacio: se saca."""
    s = path.read_text(encoding="utf-8")
    s, n1 = re.subn(r"#ifndef (LV_FONT_MONTSERRAT_\d+)\n#define \1 1\n#endif\n\n#if \1\n", "", s)
    s, n2 = re.subn(r"\n#endif /\*#if LV_FONT_MONTSERRAT_\d+\*/\n?", "\n", s)
    if n1 != 1 or n2 != 1:
        sys.exit(f"{path.name}: no se encontro la guarda esperada de lv_font_conv ({n1}, {n2})")
    path.write_text(s, encoding="utf-8", newline="\n")


def main():
    sizes = [int(a) for a in sys.argv[1:]] or list(SIZES)
    for f in (TTF, WOFF):
        if not (LVGL_FONTS / f).exists():
            sys.exit(f"No se encontro {LVGL_FONTS / f}: falta el componente lvgl (idf.py reconfigure).")

    WORK.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    for f in (TTF, WOFF):
        shutil.copyfile(LVGL_FONTS / f, WORK / f)

    conv = WORK / "node_modules" / ".bin" / ("lv_font_conv.cmd" if sys.platform == "win32" else "lv_font_conv")
    if not conv.exists():
        print("Instalando lv_font_conv", CONV_VERSION, "en", WORK)
        run(["npm", "install", f"lv_font_conv@{CONV_VERSION}", "--no-audit", "--no-fund"], WORK)

    for size in sizes:
        out = OUT / f"lv_font_montserrat_{size}.c"
        print(f"Generando {out.name}")
        run([str(conv), "--no-compress", "--no-prefilter", "--bpp", str(BPP), "--size", str(size),
             "--font", TTF, "-r", RANGE,
             "--font", WOFF, "-r", SYMBOLS,
             "--format", "lvgl", "--force-fast-kern-format", "--lv-include", "lvgl.h",
             "-o", str(out)], WORK)
        quitar_guarda(out)
    print("Listo. Las fuentes se compilan con el resto (main/CMakeLists.txt) y reemplazan a las integradas de LVGL.")


if __name__ == "__main__":
    main()
