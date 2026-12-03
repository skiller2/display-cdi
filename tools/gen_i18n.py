#!/usr/bin/env python3
"""
Traducciones del display (español, inglés, portugués, italiano).

Fuente única: main/i18n/textos.csv (columnas es,en,pt,it; editable en Excel).
En las celdas, un salto de línea se escribe \\n y una barra invertida \\\\.

Este script:
  1. Valida la tabla: sin vacíos ni repetidos, y los %d / %s de cada idioma en el mismo orden.
  2. Proyecto EEZ: crea los textos traducibles y convierte cada texto de las pantallas cuyo
     español esté en la tabla (etiquetas, casillas y listas). Los demás quedan como están.
  3. Escribe main/i18n_table.c para T("texto en español") del código C.
  4. Avisa los textos traducidos que probablemente no entran en su botón o etiqueta.

Uso (con EEZ Studio cerrado; después, Build en EEZ):
    python tools/gen_i18n.py
"""
import csv
import json
import re
import sys
import unicodedata
import uuid
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CSV_PATH = ROOT / "main" / "i18n" / "textos.csv"
PROJECT = ROOT / "main" / "ui" / "Change Screen.eez-project"
TABLE_C = ROOT / "main" / "i18n_table.c"
FONTS = ROOT / "main" / "fonts"
LANGS = ("es", "en", "pt", "it")      # el orden define el indice de idioma (es = 0)

FORMAT_RE = re.compile(r"%[-+ #0]*\d*(?:\.\d+)?(?:hh|h|ll|l|z)?[diouxXcsfeEgGp%]")


def decode(cell):
    return re.sub(r"\\(n|\\)", lambda m: "\n" if m.group(1) == "n" else "\\", cell)


def c_string(s):
    out = s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n")
    return f'"{out}"'


def slug(text, used):
    t = unicodedata.normalize("NFKD", text).encode("ascii", "ignore").decode().lower()
    t = re.sub(r"[^a-z0-9]+", "_", t).strip("_")[:40] or "texto"
    base, n = t, 2
    while t in used:
        t = f"{base}_{n}"
        n += 1
    used.add(t)
    return t


# ---------------------------------------------------------------- tabla
def load_table():
    rows, errors = {}, []
    with CSV_PATH.open(encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        for line, r in enumerate(reader, start=2):
            vals = [decode((r.get(l) or "").strip("\r")) for l in LANGS]
            es = vals[0]
            if not all(v.strip() for v in vals):
                errors.append(f"linea {line}: hay una traduccion vacia ({es!r})")
            if es in rows:
                errors.append(f"linea {line}: texto repetido ({es!r})")
            fmts = [FORMAT_RE.findall(v) for v in vals]
            for lang, fm in zip(LANGS[1:], fmts[1:]):
                if fm != fmts[0]:
                    errors.append(f"linea {line}: formato distinto en {lang}: {fmts[0]} vs {fm} ({es!r})")
            rows[es] = vals
    if errors:
        sys.exit("Errores en textos.csv:\n  " + "\n  ".join(errors))
    return rows


# ---------------------------------------------------------------- ancho del texto
class FontWidth:
    """Ancho aproximado de un texto con las fuentes de main/fonts (adv_w de cada glifo)."""

    def __init__(self, size):
        src = (FONTS / f"lv_font_montserrat_{size}.c").read_text(encoding="utf-8")
        self.adv = [int(x) / 16 for x in re.findall(r"\.adv_w = (\d+)", src)]
        self.ranges = [(int(a), int(b), int(c)) for a, b, c in re.findall(
            r"\.range_start = (\d+), \.range_length = (\d+), \.glyph_id_start = (\d+)", src)]
        self.avg = sum(self.adv) / max(len(self.adv), 1)

    def char(self, ch):
        cp = ord(ch)
        for start, length, gid in self.ranges[:2]:          # ASCII y Latin-1 (rangos continuos)
            if start <= cp < start + length:
                return self.adv[gid + cp - start]
        return self.avg

    def text(self, s):
        return max(sum(self.char(c) for c in line) for line in s.split("\n"))


FONT_CACHE = {}


def width_of(text, font_name):
    size = int(re.sub(r"\D", "", font_name or "16") or 16)
    if size not in FONT_CACHE:
        try:
            FONT_CACHE[size] = FontWidth(size)
        except FileNotFoundError:
            FONT_CACHE[size] = None
    f = FONT_CACHE[size]
    return f.text(text) if f else None


def font_of(w):
    st = (w.get("localStyles") or {}).get("definition", {}).get("MAIN", {}).get("DEFAULT", {})
    return st.get("text_font")


# ---------------------------------------------------------------- EEZ
def update_eez(rows):
    raw = PROJECT.read_bytes()
    d = json.loads(raw.decode("utf-8"))

    def dump(o):
        s = json.dumps(o, indent=2, ensure_ascii=False)
        return (s.replace("\n", "\r\n") if b"\r\n" in raw else s).encode("utf-8")

    def walk(w, parent=None):
        yield w, parent
        for c in w.get("children", []):
            yield from walk(c, w)

    old = d.get("texts") or {}
    old_ids = {}                                   # texto espanol -> id ya asignado
    rid_to_es = {}                                 # id -> texto espanol
    for res in old.get("resources", []):
        es = next((t["text"] for t in res["translations"] if t["languageID"] == "es"), None)
        if es is not None:
            old_ids.setdefault(es, res["resourceID"])
            rid_to_es[res["resourceID"]] = es

    used, resources, warnings, converted = set(old_ids.values()), {}, [], 0

    es_to_rid = {}                                 # un unico recurso por texto

    def resource_for(es_text, translations):
        rid = es_to_rid.get(es_text) or old_ids.get(es_text) or slug(es_text, used)
        es_to_rid[es_text] = rid
        resources[rid] = [es_text] + translations[1:]
        return rid

    for page in d["userPages"]:
        for w, parent in walk(page["components"][0]):
            # Un texto ya traducible guarda el id: se recupera su espanol para regenerarlo
            for key, type_key in (("text", "textType"), ("options", "optionsType")):
                value = w.get(key)
                if not isinstance(value, str) or not value:
                    continue
                if w.get(type_key) == "translated-literal":
                    es = rid_to_es.get(value)
                    if es is None:
                        continue
                    value = es
                elif w.get(type_key, "literal") != "literal":
                    continue

                if key == "options":
                    lines = value.split("\n")
                    if not all(l in rows for l in lines):
                        continue
                    trans = ["\n".join(rows[l][i] for l in lines) for i in range(len(LANGS))]
                    tr_all = trans
                else:
                    if value not in rows:
                        continue
                    tr_all = rows[value]
                rid = resource_for(value, tr_all)
                if w.get(type_key) != "translated-literal" or w.get(key) != rid:
                    converted += 1
                w[type_key] = "translated-literal"
                w[key] = rid
                if key == "text" and "useStaticText" in w:
                    w["useStaticText"] = False

                # Control de ancho: etiqueta dentro de un boton, o con ancho fijo
                box = None
                if parent and parent.get("type") == "LVGLButtonWidget" and parent.get("widthUnit") == "px":
                    box = parent["width"] - 8
                elif w.get("widthUnit") == "px" and w.get("width"):
                    box = w["width"] - (40 if key == "options" else 0)
                if box:
                    for lang, t in zip(LANGS, tr_all):
                        wd = width_of(t, font_of(w) or font_of(parent or {}))
                        if wd and wd > box:
                            name = w.get("identifier") or (parent or {}).get("identifier") or ""
                            warnings.append(f"{page['name']}/{name or '?'} [{lang}] "
                                            f"{t.splitlines()[0]!r}: {wd:.0f} px > {box} px")

    texts = {
        "objID": old.get("objID") or str(uuid.uuid4()),
        "languages": [{"objID": str(uuid.uuid4()), "languageID": l} for l in LANGS],
        "resources": [{"objID": str(uuid.uuid4()), "resourceID": rid,
                       "translations": [{"objID": str(uuid.uuid4()), "languageID": l, "text": t}
                                        for l, t in zip(LANGS, tr)]}
                      for rid, tr in sorted(resources.items())],
    }
    d["texts"] = texts
    rids = set(resources)
    for page in d["userPages"]:
        for w, _ in walk(page["components"][0]):
            for key, type_key in (("text", "textType"), ("options", "optionsType")):
                if w.get(type_key) == "translated-literal" and w.get(key) not in rids:
                    sys.exit(f"{page['name']}: el texto traducible {w.get(key)!r} no tiene recurso")
    PROJECT.write_bytes(dump(d))
    return converted, resources, warnings


# ---------------------------------------------------------------- C
def write_table(rows, eez_resources):
    items = sorted(rows.items(), key=lambda kv: kv[0].encode("utf-8"))   # orden de strcmp
    out = ["/* Generado por tools/gen_i18n.py desde main/i18n/textos.csv: no editar a mano. */",
           '#include "i18n.h"', "",
           "const i18n_row_t I18N_ROWS[] = {"]
    for es, vals in items:
        out.append("    { " + c_string(es) + ", { " + ", ".join(c_string(v) for v in vals[1:]) + " } },")
    out += ["};", "", "const size_t I18N_ROWS_N = sizeof(I18N_ROWS) / sizeof(I18N_ROWS[0]);", "",
            "/* Textos de las pantallas de EEZ: _(\"id\") (id = recurso del panel Texts) */",
            "const i18n_eez_row_t I18N_EEZ_ROWS[] = {"]
    for rid, vals in sorted(eez_resources.items(), key=lambda kv: kv[0].encode("utf-8")):
        out.append("    { " + c_string(rid) + ", { " + ", ".join(c_string(v) for v in vals) + " } },")
    out += ["};", "", "const size_t I18N_EEZ_ROWS_N = sizeof(I18N_EEZ_ROWS) / sizeof(I18N_EEZ_ROWS[0]);", ""]
    TABLE_C.write_text("\n".join(out), encoding="utf-8", newline="\n")
    return len(items)


def main():
    rows = load_table()
    converted, eez_resources, warnings = update_eez(rows)
    n_c = write_table(rows, eez_resources)
    n_res = len(eez_resources)
    print(f"Tabla: {len(rows)} textos. i18n_table.c: {n_c} filas.")
    print(f"EEZ: {n_res} textos traducibles, {converted} cambiados en este paso.")
    if warnings:
        print(f"\nPosibles textos que no entran ({len(warnings)}):")
        for w in warnings:
            print("  " + w)
    print("\nSiguiente paso: abrir el proyecto en EEZ, Build y compilar el firmware.")


if __name__ == "__main__":
    main()
