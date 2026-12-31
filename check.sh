set -eu
python3 build.py
sed -n '/^static int transfer(/,/^}/p' kivora.c | sed 's/int transfer(/int unpack(/;s/if(!STUB)/if(0)/' > out/unpack.h
gcc -O2 -fshort-wchar -ffunction-sections -fdata-sections -Wl,--gc-sections test.c -o out/test
out/test
python3 - <<'PY'
from pathlib import Path
import struct
b=Path('Kivora.exe').read_bytes()
n,m=struct.unpack('<II',b[-8:])
assert m==0x4256494b and b[-8-n:-8]==Path('out/setup.exe').read_bytes()
for p,level in [(b[:-8-n],b'asInvoker'),(b[-8-n:-8],b'requireAdministrator')]:
 pe=struct.unpack_from('<I',p,60)[0]
 assert p[:2]==b'MZ' and p[pe:pe+6]==b'PE\0\0d\x86' and level in p and Path('icon.png').read_bytes() in p
print('PASS: x64 builder, embedded stub, icons and manifests')
PY
base64 -w0 icon.png > out/icon.b64
gcc -Wall -Werror preview.c -o out/preview
out/preview > out/render.svg
cmp preview.svg out/render.svg
echo 'PASS: shared builder and installer preview'
