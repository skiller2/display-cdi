#!/bin/sh
# Genera docs/manual/manual-display-cdi.pdf imprimiendo /print_page/ con Chrome headless.
# mkdocs lo publica como archivo estático: https://docs.efaisa.com.ar/display-cdi/manual-display-cdi.pdf
# Lo usa la Action "Docs" antes del build final. Si no hay Chrome, avisa y sigue sin PDF.
set -e
DEST=docs/manual/manual-display-cdi.pdf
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

rm -f "$DEST"
TMP=$(mktemp -d)
python -m mkdocs build -q -d "$TMP/site"
python -m http.server "$PORT" --bind 127.0.0.1 --directory "$TMP/site" >/dev/null 2>&1 &
SRV=$!
trap 'kill $SRV 2>/dev/null; rm -rf "$TMP"' EXIT
sleep 2

ABS="$(cd "$(dirname "$DEST")" && (pwd -W 2>/dev/null || pwd))/$(basename "$DEST")"
"$CHROME" --user-data-dir="$TMP/chrome-profile" --headless=new --disable-gpu --no-sandbox --no-pdf-header-footer \
  --virtual-time-budget=30000 --print-to-pdf="$ABS" "http://127.0.0.1:$PORT/print_page/" >/dev/null 2>&1 || true
[ -s "$DEST" ] && echo "[pdf] generado: $DEST ($(wc -c < "$DEST") bytes)" || { echo "[pdf] falló"; exit 1; }
