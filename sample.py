"""Generate a self-installing example using Kivora's stored-block format."""
from pathlib import Path
from struct import pack
def checksum(data):
    h=2166136261
    for byte in data:
        h=((h^byte)*16777619)&0xffffffff
    return h
def wide(text, length):
    return text.encode('utf-16le').ljust(length*2,b'\0')
stub=Path('out/setup.exe').read_bytes()
data=Path('Kivora.exe').read_bytes()
record=wide('Kivora.exe',260)+pack('<II',len(data),0)
header=wide('Kivora',64)+wide('0.1.0',32)+wide('Kivora.exe',260)
header+=pack('<IIII',1,checksum(record),len(stub),0x5356494b)
assert len(header)==728 and len(record)==528
Path('Kivora-Setup.exe').write_bytes(stub+record+pack('<III',len(data),0,checksum(data))+data+header)
