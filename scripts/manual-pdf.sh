#!/bin/sh
# Genera un PDF por idioma en docs/manual (manual-display-cdi.pdf = es, manual-display-cdi.<idioma>.pdf) imprimiendo /print_page/ con Chrome headless.
# mkdocs lo publica como archivo estático: https://docs.efaisa.com.ar/display-cdi/manual-display-cdi.pdf
# Lo usa la Action "Docs" antes del build final. Si no hay Chrome, avisa y sigue sin PDF.
set -e
PORT=8765

CHROME="${CHROME:-}"
if [ -z "$CHROME" ]; then
  for c in google-chrome google-chrome-stable chromium chromium-browser \
           "/c/Program Files/Google/Chrome/Application/chrome.exe" \
           "/c/Program Files (x86)/Google/Chrome/Application/chrome.exe" \
           "/c/Program Files (x86)/Microsoft/Edge/Application/msedge.exe"; do
    if command -v "$c" >/dev/null 2>&1 || [ -x "$c" ]; then CHROME="$c"; break; fi
  done
fi
if [ -z "$CHROME" ]; then echo "[pdf] no hay Chrome/Edge: sin PDF"; exit 1; fi

LANGS="${LANGS:-es en pt it}"
OUTDIR=docs/manual
rm -f "$OUTDIR"/manual-display-cdi*.pdf
TMP=$(mktemp -d)
python -m mkdocs build -q -d "$TMP/site"
python -m http.server "$PORT" --bind 127.0.0.1 --directory "$TMP/site" >/dev/null 2>&1 &
SRV=$!
trap 'kill $SRV 2>/dev/null; rm -rf "$TMP"' EXIT
sleep 2

ABSDIR="$(cd "$OUTDIR" && (pwd -W 2>/dev/null || pwd))"
for L in $LANGS; do
  if [ "$L" = "es" ]; then F=manual-display-cdi.pdf; URL="http://127.0.0.1:$PORT/print_page/"
  else F="manual-display-cdi.$L.pdf"; URL="http://127.0.0.1:$PORT/$L/print_page/"; fi
  "$CHROME" --user-data-dir="$TMP/chrome-profile-$L" --headless=new --disable-gpu --no-sandbox --no-pdf-header-footer \
    --virtual-time-budget=30000 --print-to-pdf="$ABSDIR/$F" "$URL" >/dev/null 2>&1 || true
  [ -s "$OUTDIR/$F" ] && echo "[pdf] generado: $F ($(wc -c < "$OUTDIR/$F") bytes)" || { echo "[pdf] falló: $F"; exit 1; }
done
