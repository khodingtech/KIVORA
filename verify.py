"""Independent checks of the Kivora Studio Windows binaries, not a runtime dependency."""
import struct, hashlib
from pathlib import Path
u=lambda b,i:struct.unpack_from('<I',b,i)[0]
exe=Path('Kivora.exe').read_bytes()
setup=Path('Kivora-Setup.exe').read_bytes()
icon=Path('icon.png').read_bytes()
n=u(exe,-8)
assert exe[-4:]==b'KIVB' and setup[-4:]==b'KIV3'
assert n==u(setup,-8) and setup[:n]==exe[-8-n:-8]
assert n==len(Path('out/setup.exe').read_bytes())
gate=Path('out/access.exe').read_bytes()
assert exe[-n-16-len(gate):-n-16]==gate
assert b'NCryptSignHash' not in gate and b'BCryptVerifySignature' in gate
for b,level in [(exe[:-(n+16+len(gate))],b'asInvoker'),(setup[:n],b'requireAdministrator')]:
    pe=u(b,60)
    assert b[:2]==b'MZ' and b[pe:pe+6]==b'PE\0\0d\x86' and level in b
    assert b.count(icon)==1 and b'bcrypt.dll' in b and b'cabinet.dll' in b
    assert b'v\x000\x00.\x001\x00.\x003\x00' in b
off=u(exe,-n-12)
assert setup[off+232:off+232+len(icon)]==icon and u(setup,off+92)==len(icon)
r=setup[n:n+568]
assert r[:520].decode('utf-16le').rstrip('\0')=='Kivora.exe'
size,folder,extra,stored=struct.unpack_from('<IIII',r,520)
assert size==len(exe) and folder==extra==0 and size+12==stored
assert r[-32:]==hashlib.sha256(exe).digest()
start=n+568
assert struct.unpack_from('<II',setup,start)==(size,0)
assert setup[start+12:start+stored]==exe
header=setup[start+stored:]
assert header[128:192].decode('utf-16le').rstrip('\0')=='0.1.3'
assert hashlib.sha256(header[:-40]+header[-8:]+r).digest()==header[-40:-8]
print('PASS: native x64 executables, icons, manifests, v0.1.3, SHA-256 and exact installer payload')
