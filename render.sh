set -eu
base64 -w0 icon.png >out/icon.b64
gcc -std=gnu11 -O2 -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections render.c -lcrypto -o out/render
out/render >out/preview.svg
inkscape out/preview.svg -w 610 -o /tmp/preview13.png 2>/dev/null
