"""Build using Linux x86-64 GCC and GNU binutils with PE support."""
from pathlib import Path
import subprocess as sp,struct as s
def run(cmd): sp.run(cmd.split(),check=True)
apis={
'kernel32':'GetSystemTimeAsFileTime FileTimeToSystemTime SystemTimeToFileTime GetFileSize GetDiskFreeSpaceExW GetTickCount64 Sleep GetFullPathNameW GetFileAttributesExW GetEnvironmentVariableW WideCharToMultiByte MultiByteToWideChar CopyFileW SetEndOfFile GetLocalTime ExitProcess GetModuleHandleW GetModuleFileNameW CreateFileW ReadFile WriteFile GetFileSizeEx SetFilePointerEx CloseHandle FindFirstFileW FindNextFileW FindClose GetLastError CreateDirectoryW DeleteFileW RemoveDirectoryW MoveFileExW GetFileAttributesW lstrlenW lstrcpyW lstrcatW lstrcmpiW GetCommandLineW FlushFileBuffers',
'user32':'CreateIconFromResourceEx DestroyIcon WaitMessage DestroyWindow SetWindowPos LoadIconW DrawIconEx BeginPaint EndPaint InvalidateRect UpdateWindow FillRect DrawTextW SetFocus IsDialogMessageW ReleaseCapture GetFocus MessageBoxW CreateWindowExW RegisterClassW GetMessageW TranslateMessage DispatchMessageW DefWindowProcW ShowWindow SendMessageW LoadImageW LoadCursorW SetWindowTextW GetWindowTextW SetTimer MoveWindow GetSystemMetrics PeekMessageW EnableWindow',
'gdi32':'SetTextColor SetBkMode SetDCBrushColor GetStockObject SelectObject SetBkColor CreateFontW CreateSolidBrush',
'shell32':'ShellExecuteW DragAcceptFiles DragQueryFileW DragFinish SHGetFolderPathW CommandLineToArgvW',
'comdlg32':'GetSaveFileNameW GetOpenFileNameW',
'ole32':'CoInitialize CoCreateInstance',
'advapi32':'RegCreateKeyExW RegSetValueExW RegCloseKey RegDeleteKeyW',
'ncrypt':'NCryptOpenStorageProvider NCryptOpenKey NCryptCreatePersistedKey NCryptFinalizeKey NCryptExportKey NCryptSignHash NCryptFreeObject',
'bcrypt':'BCryptGenRandom BCryptImportKeyPair BCryptVerifySignature BCryptDestroyKey BCryptOpenAlgorithmProvider BCryptCreateHash BCryptHashData BCryptFinishHash BCryptDestroyHash BCryptCloseAlgorithmProvider',
'cabinet':'CloseCompressor CloseDecompressor CreateCompressor CreateDecompressor Compress Decompress'}
Path('out').mkdir(exist_ok=True)
libs=''
with open('out/api.h','w') as h:
 for dll,names in apis.items():
  base='out/'+dll
  Path(base+'.def').write_text('LIBRARY '+dll+'.dll\nEXPORTS\n'+names.replace(' ','\n')+'\n')
  with open(base+'.s','w') as f:
   for n in names.split():
    wide='ShellExecuteW CreateIconFromResourceEx GetModuleHandleW CreateFileW FindFirstFileW GetCommandLineW GetTickCount64 CommandLineToArgvW CreateWindowExW DefWindowProcW DispatchMessageW SendMessageW LoadImageW LoadCursorW LoadIconW BeginPaint GetFocus SetTimer CreateFontW CreateSolidBrush GetStockObject SelectObject lstrcatW lstrcpyW'.split()
    print('extern '+('I' if n in wide else 'int')+' '+n+'();',file=h)
    print('.global '+n+'\n'+n+': ret',file=f)
  run(f'as {base}.s -o {base}.o')
  run(f'ld -mi386pep -shared --out-implib {base}.a {base}.o {base}.def -o {base}.dll')
  Path(base+'.dll').unlink()
  libs+=' '+base+'.a'
def resources(admin,rva):
 level='requireAdministrator' if admin else 'asInvoker'
 xml=f'<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="{level}" uiAccess="false"/></requestedPrivileges></security></trustInfo></assembly>'.encode()
 png=Path('icon.png').read_bytes()
 group=s.pack('<HHHBBBBHHIH',0,1,1,128,128,0,0,1,32,len(png),1)
 b=bytearray(40+64*3)
 def directory(pos,count):s.pack_into('<H',b,pos+14,count)
 directory(0,3)
 for i,(kind,data) in enumerate([(3,png),(14,group),(24,xml)]):
  p=40+64*i
  s.pack_into('<II',b,16+8*i,kind,0x80000000+p)
  directory(p,1);directory(p+24,1)
  s.pack_into('<II',b,p+16,1,0x80000000+p+24)
  s.pack_into('<II',b,p+40,1033,p+48)
  s.pack_into('<II',b,p+48,rva+len(b),len(data))
  b+=data+bytes(65536-len(data) if admin and kind==3 else -len(data)%4)
 return b
for mode in [2,1,0]:
 source='gate.c' if mode==2 else 'kivora.c'
 name='out/access.exe' if mode==2 else 'out/setup.exe' if mode else 'Kivora.exe'
 Path('out/res').write_bytes(resources(mode==1,0))
 run('objcopy -I binary -O pe-x86-64 -B i386:x86-64 --rename-section .data=.rsrc,alloc,load,readonly,data,contents out/res out/res.o')
 run(f'gcc -std=gnu11 -DSTUB={int(mode==1)} -Wno-unused-function -Wno-unused-variable -Os -fno-jump-tables -maccumulate-outgoing-args -mabi=ms -mno-red-zone -fshort-wchar -fno-ident -fno-asynchronous-unwind-tables -fno-builtin -fno-stack-protector -fpie -ffreestanding -Wall -Werror -Wframe-larger-than=3500 -c {source} -o out/code.o')
 run('ld -mi386pep --no-insert-timestamp -s --subsystem windows -e entry out/code.o out/res.o -o '+name+libs)
 b=bytearray(Path(name).read_bytes())
 pe=s.unpack_from('<I',b,60)[0]
 off=pe+24+240
 for i in range(s.unpack_from('<H',b,pe+6)[0]):
  if b[off:off+5]==b'.rsrc':
   rva,_,raw=s.unpack_from('<III',b,off+12)
   res=resources(mode==1,rva)
   b[raw:raw+len(res)]=res
   break
  off+=40
 else: raise ValueError('missing resources')
 s.pack_into('<I',b,pe+24+64,0)
 if mode==2: gate=b
 elif mode: stub=b; resource_offset=raw
 else: b+=gate+s.pack('<II',len(gate),resource_offset)+stub+s.pack('<II',len(stub),0x4256494b)
 Path(name).write_bytes(b)
