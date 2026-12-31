// Kivora, Windows x64. Win32 imports use the Microsoft x64 ABI.
typedef long long I;
typedef unsigned int U;
typedef unsigned short W;
typedef unsigned char B;
#include "out/api.h"
#define BAD ((I)-1)
#define CHECK(x) do{if(!(x))return 0;}while(0)
#define N 1048576
#define LEN(x) ((int)lstrlenW(x))
#define copy(d,s) lstrcpyW(d,s)
#define add(d,s) lstrcatW(d,s)
#define same(a,b) (!(int)lstrcmpiW(a,b))
typedef W Path[520];
typedef struct {U stub,magic;} Tail;
typedef struct {W name[64],version[32],exe[260];U count,hash;Tail tail;} Header;
typedef struct {W rel[260];U size,dir;} Record;
typedef struct {U raw,packed,crc;} Block;
static Header app;
static Path self,root,target,output,link1,link2,key;
static I in,out,codec,window,primary,field,ver,instance,bg,mint,font,title,icon;
static U stub,bytes,busy,done,phase,removeMode,hash;
static B raw[N],packed[N*2];
static Record files[10000];
static U checksum(B *p,U n){
 U h=2166136261u;
 while(n--)h=(h^*p++)*16777619u;
 return h;
}
static I openFile(W *p,int write){
 return CreateFileW(p,write?0x40000000u:0x80000000u,write?0:1,0,write?1:3,128,0);
}
static int readn(I f,void *p,U n){
 U got=0;
 return ReadFile(f,p,n,&got,0)&&got==n;
}
static int put(I f,void *p,U n){
 U got=0;
 return WriteFile(f,p,n,&got,0)&&got==n;
}
static int seek(I f,I pos){return SetFilePointerEx(f,pos,0,0)!=0;}
static int clone(I dest){
 CHECK(stub<N&&seek(in,STUB?0:bytes-stub-8)&&readn(in,raw,stub));
 return put(dest,raw,stub);
}
static int clean(W *s){
 int n=LEN(s);
 if(!n||s[n-1]=='.'||s[n-1]==' ')return 0;
 for(;*s;s++)if(*s<32||*s=='/'||*s=='\\'||*s==':'||*s=='"'||*s=='*'||*s=='?'||*s=='<'||*s=='>'||*s=='|')return 0;
 return 1;
}
static int join(W *d,W *base,W *rel){
 CHECK(LEN(base)+LEN(rel)<258);
 copy(d,base);add(d,L"\\");add(d,rel);return 1;
}
static void pump(){
 I msg[8];
 while(PeekMessageW(msg,0,0,0,1)){TranslateMessage(msg);DispatchMessageW(msg);}
}
static int transfer(I f,U size){
 while(size){
  Block b;
  I used=0;
  U n=size>N?N:size;
  if(!STUB){
   CHECK(readn(f,raw,n));
   b.raw=n;b.crc=checksum(raw,n);
   CHECK(Compress(codec,raw,(I)n,packed,(I)sizeof packed,&used)&&used>0&&used<=sizeof packed);
   b.packed=used<n?used:0;
   CHECK(put(out,&b,sizeof b)&&put(out,b.packed?packed:raw,b.packed?b.packed:n));
  }else{
   CHECK(readn(in,&b,sizeof b)&&b.raw==n&&b.packed<n);
   if(!b.packed){CHECK(readn(in,raw,n));}
   else CHECK(readn(in,packed,b.packed)&&Decompress(codec,packed,(I)b.packed,raw,(I)n,&used)&&used==n);
   CHECK(checksum(raw,n)==b.crc&&put(f,raw,n));
  }
  size-=n;pump();
 }
 return 1;
}
typedef struct {U attr,times[6],high,low,res[2];W name[260],alt[14];} Find;
static int walk(W *prefix,int depth){
 static Path path; Path base;
 Find x;
 CHECK(depth<32);
 copy(base,root);add(base,prefix);
 CHECK(join(path,base,L"*"));
 I h=FindFirstFileW(path,&x);
 if(h==BAD)return 0;
 int ok=0;
 do{
  if(same(x.name,L".")||same(x.name,L".."))continue;
  if(app.count>=10000||x.high||x.attr&1024||!clean(x.name)||!join(path,base,x.name)||same(path,output))goto end;
  Record *r=files+app.count++;
  copy(r->rel,prefix);add(r->rel,x.name);
  r->dir=!!(x.attr&16);r->size=r->dir?0:x.low;
  hash=hash*33+checksum((B*)r,sizeof *r);
  if(!put(out,r,sizeof *r))goto end;
  if(r->dir){
   Path sub;
   copy(sub,r->rel);add(sub,L"\\");
   if(!walk(sub,depth+1))goto end;
  }else{
   I f=openFile(path,0);
   if(f==BAD)goto end;
   int good=transfer(f,r->size);CloseHandle(f);
   if(!good)goto end;
  }
 }while(FindNextFileW(h,&x));
 ok=GetLastError()==18;
 end:FindClose(h);return ok;
}
static int build(){
 CHECK(!same(app.exe,L"KivoraRemove.exe")&&clean(app.name)&&clean(app.version)&&clean(app.exe)&&CreateCompressor(5,0,&codec));
 out=openFile(output,1);CHECK(out!=BAD);
 I finalSize=0; int ok=clone(out)&&walk(L"",0)&&app.count;
 app.hash=hash;app.tail.stub=stub;app.tail.magic=0x5356494b;
 ok=ok&&put(out,&app,sizeof app)&&FlushFileBuffers(out)&&GetFileSizeEx(out,&finalSize)&&finalSize<0xffffffff;
 CloseHandle(out);
 if(!ok)DeleteFileW(output);
 return ok;
}
// ShellLink and IPersistFile
typedef I (*Method)();
typedef Method **Obj;
static int shortcut(W *dest,W *exe){
 U cls[]={0x21401,0,0xc0,0x46000000},iid[]={0x214f9,0,0xc0,0x46000000},persist[]={0x10b,0,0xc0,0x46000000};
 Obj a=0,b=0;
 CHECK(!(int)CoCreateInstance(cls,0,1,iid,&a));
 int ok=!(int)a[0][20](a,exe)&&!(int)a[0][9](a,root)&&!(int)a[0][0](a,persist,&b);
 if(ok){ok=!(int)b[0][6](b,dest,1);b[0][2](b);}
 a[0][2](a);
 return ok;
}
#define HKLM ((I)-2147483646)
static int value(I k,W *name,W *s){return !(int)RegSetValueExW(k,name,0,1,s,(LEN(s)+1)*2);}
static int absent(W *p){return (U)GetFileAttributesW(p)==0xffffffff&&GetLastError()==2;}
static int location(){
 Path dir;
 CHECK(clean(app.name)&&clean(app.exe)&&clean(app.version));
 CHECK(!(int)SHGetFolderPathW(0,38,0,0,dir)&&join(root,dir,app.name));
 CHECK(!(int)SHGetFolderPathW(0,23,0,0,dir)&&join(link1,dir,app.name));
 CHECK(!(int)SHGetFolderPathW(0,25,0,0,dir)&&join(link2,dir,app.name));
 CHECK(LEN(link1)<255&&LEN(link2)<255);
 add(link1,L".lnk");add(link2,L".lnk");
 copy(key,L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Kivora.");add(key,app.name);
 CHECK(join(target,root,app.exe)&&join(output,root,L"KivoraRemove.exe"));
 return 1;
}
static int valid(Record *r){
 CHECK(!r->rel[259]&&r->dir<=1);
 W *p=r->rel;
 for(W *q=p;*q;q++)if(*q=='\\'){
  *q=0;int ok=clean(p);*q='\\';CHECK(ok);p=q+1;
 }
 return clean(p);
}
static int erase(U count,int later){
 Path path;
 int ok=1;
 while(count){
  Record *r=files+--count;
  CHECK(join(path,root,r->rel));
  if(r->dir)RemoveDirectoryW(path);
  else if(!DeleteFileW(path)&&GetLastError()!=2&&(!later||!MoveFileExW(path,0,4)))ok=0;
 }
 return ok;
}
static int install(){
 static Path path,cmd;
 I k=0;
 U disposition=0,n=0;
 int first=0,second=0,ok=0,created=0;
 CHECK(absent(link1)&&absent(link2)&&CreateDecompressor(5,0,&codec)&&seek(in,stub));
 CHECK(CreateDirectoryW(root,0));
 for(U i=0;i<app.count;i++){
  Record *r=files+i;
  if(!readn(in,r,sizeof *r)||!valid(r)||!join(path,root,r->rel))goto end;
  hash=hash*33+checksum((B*)r,sizeof *r);
  if(r->dir){
   if(!CreateDirectoryW(path,0))goto end;
   n++;
  }else{
   I f=openFile(path,1);
   if(f==BAD)goto end;
   n++;
   int good=transfer(f,r->size);CloseHandle(f);if(!good)goto end;
  }
  pump();
 }
 I pos;
 if(!SetFilePointerEx(in,(I)0,&pos,1)||pos!=bytes-sizeof app||hash!=app.hash||((U)GetFileAttributesW(target)&16))goto end;
 out=openFile(output,1);
 if(out==BAD)goto end;
 created=1;app.tail.magic=0x5556494b;
 int saved=clone(out)&&put(out,files,n*sizeof(Record))&&put(out,&app,sizeof app)&&FlushFileBuffers(out);
 CloseHandle(out);
 if(!saved)goto end;
 if((int)RegCreateKeyExW(HKLM,key,0,0,0,0x20006,0,&k,&disposition)||disposition!=1)goto end;
 copy(cmd,L"\"");add(cmd,output);add(cmd,L"\"");
 first=shortcut(link1,target);second=shortcut(link2,target);
 ok=first&&second&&value(k,L"UninstallString",cmd)&&value(k,L"DisplayVersion",app.version)&&value(k,L"DisplayIcon",target)&&value(k,L"InstallLocation",root)&&value(k,L"DisplayName",app.name);
 end:
 if(k)RegCloseKey(k);
 if(!ok){
  if(disposition==1)RegDeleteKeyW(HKLM,key);
  if(first)DeleteFileW(link1);
  if(second)DeleteFileW(link2);
  if(created)DeleteFileW(output);
  erase(n,0);RemoveDirectoryW(root);
 }
 return ok;
}
static int uninstall(){
 Path path;
 CHECK(same(self,output)&&GetFileAttributesW(root)!=0xffffffff&&!((U)GetFileAttributesW(root)&1024));
 CHECK(bytes==stub+sizeof app+app.count*sizeof(Record)&&seek(in,stub)&&readn(in,files,app.count*sizeof(Record)));
 for(U i=0;i<app.count;i++){
  Record *r=files+i;
  CHECK(valid(r)&&join(path,root,r->rel));
  for(W *p=path+LEN(root)+1;*p;p++)if(*p=='\\'){
   *p=0;U a=GetFileAttributesW(path);*p='\\';
   CHECK(a!=0xffffffff&&!(a&1024));
  }
  hash=hash*33+checksum((B*)r,sizeof *r);
 }
 CHECK(hash==app.hash&&erase(app.count,1));
 DeleteFileW(link1);DeleteFileW(link2);
 CHECK(MoveFileExW(self,0,4));
 MoveFileExW(root,0,4);
 return !(int)RegDeleteKeyW(HKLM,key);
}
typedef struct {U size;I owner,instance;W *filter,*custom;U max,index;W *file;U capacity;W *title;U limit;W *dir,*label;U flags;W offset,ext;W *def;I data,hook,templ,res;U ext1,ext2;} Dialog;
static int selectExe(W *path){
 int i=LEN(path);
 CHECK(i>4&&path[1]==58&&path[2]==92&&i<250&&same(path+i-4,L".exe"));
 while(i&&path[i-1]!='\\')i--;
 CHECK(i>3&&LEN(path+i)<64);
 copy(app.exe,path+i);copy(app.name,app.exe);app.name[LEN(app.name)-4]=0;
 copy(root,path);root[i]=0;
 copy(output,root);output[i-1]=0;add(output,L"-Setup.exe");
 return 1;
}
static I control(W *cls,W *text,U style,int x,int y,int w,int h,I id,I face){
 I c=CreateWindowExW(0,cls,text,0x50000000u|style,x,y,w,h,window,id,instance,0);
 SendMessageW(c,48,face,1);return c;
}
#include "winui.h"
static I proc(I h,U m,I w,I l){
 if(m==15){paint(h);return 0;}
 if(m==20)return 1;
 if(m==43){drawButton((Draw*)l);return 1;}
 if(m==0x133||m==0x138){SetTextColor(w,rgb(ink));SetBkColor(w,rgb(milk));return mint;}
 if(m==513&&((U)l>>16)<42){ReleaseCapture();SendMessageW(h,161,2,0);return 0;}
 if(m==16){if(!busy)ExitProcess(done==2?1:0);return 0;}
 if(m==275&&busy){phase=(phase+1)%24;int r[]={127,316,519,342};InvalidateRect(h,r,0);return 0;}
 if(m==273&&(w&65535)==3){ShowWindow(h,6);return 0;}
 if(m==273&&(w&65535)==2){SendMessageW(h,16,0,0);return 0;}
 if(m==273&&((w&65535)==1||(w&65535)==4)&&!busy){
  if(done)ExitProcess(done==2?1:0);
  if(!STUB&&(!app.exe[0]||(w&65535)==4)){
   Path path={0};
   Dialog d={0};d.size=sizeof d;d.owner=h;d.filter=L"Application (*.exe)\0*.exe\0";d.file=path;d.capacity=260;d.flags=0x180c;
   if(!GetOpenFileNameW(&d))return 0;
   if(!selectExe(path)){MessageBoxW(h,L"Choose a release EXE inside a short folder path.",L"Kivora",16);return 0;}
   SetWindowTextW(field,app.name);copy(note,root);ShowWindow(choose,5);refresh();SetWindowTextW(primary,L"Build installer");
   return 0;
  }
  if(!STUB){
   GetWindowTextW(field,app.name,64);GetWindowTextW(ver,app.version,32);
   if(!clean(app.name)||!clean(app.version)){copy(note,L"Enter a valid app name and version.");refresh();return 0;}
   Path msg;copy(msg,L"Include ALL files in this folder and its subfolders?\n");add(msg,root);
   if(MessageBoxW(h,msg,L"Confirm release folder",0x124)!=6)return 0;
  }
  busy=1;EnableWindow(primary,0);
  if(!STUB){EnableWindow(choose,0);SendMessageW(field,207,1,0);SendMessageW(ver,207,1,0);}
  SetWindowTextW(primary,L"Working...");
  copy(note,STUB?(removeMode?L"Removing files...":L"Installing files..."):L"Compressing files...");
  refresh();pump();
  int ok=STUB?(removeMode?uninstall():install()):build();
  done=ok?1:2;
  copy(note,ok?(STUB?(removeMode?L"Removed. Restart Windows to finish cleanup.":L"Installed. Open the app from Start or your desktop."):output):L"Check existing files, permissions and package integrity.");
  SetWindowTextW(primary,L"Close");EnableWindow(primary,1);busy=0;SetFocus(primary);refresh();return 0;
 }
 return DefWindowProcW(h,m,w,l);
}
static I face(int size,int weight){return CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,L"Segoe UI");}
static int start(){
 I length;
 CHECK(GetModuleFileNameW(0,self,260)<260);
 in=openFile(self,0);CHECK(in!=BAD&&GetFileSizeEx(in,&length)&&length>8&&length<0xffffffff);
 bytes=length;
 Tail t;CHECK(seek(in,length-8)&&readn(in,&t,8));stub=t.stub;
 CHECK(stub>1024&&stub<N&&stub<bytes);
 CoInitialize(0);
 if(STUB){
  CHECK(t.magic==0x5356494b||t.magic==0x5556494b);
  removeMode=t.magic==0x5556494b;
  CHECK(seek(in,length-sizeof app)&&readn(in,&app,sizeof app)&&app.count&&app.count<=10000);
  CHECK(!app.name[63]&&!app.version[31]&&!app.exe[259]&&location());
 }else{
  CHECK(t.magic==0x4256494b);
  int argc=0;
  W **argv=(W**)CommandLineToArgvW(GetCommandLineW(),&argc);
  copy(app.version,L"1.0.0");
  if(argc>1){
   CHECK(argc==4&&selectExe(argv[1])&&LEN(argv[2])<64&&LEN(argv[3])<32);
   copy(app.name,argv[2]);copy(app.version,argv[3]);ExitProcess(build()?0:1);
  }
 }
 instance=GetModuleHandleW(0);bg=CreateSolidBrush(rgb(paper));mint=CreateSolidBrush(rgb(milk));
 icon=LoadImageW(instance,1,1,32,32,0);
 largeIcon=LoadImageW(instance,1,1,78,78,0);
 CHECK(icon&&largeIcon);
 I wc[]={0,(I)proc,0,instance,icon,LoadCursorW(0,32512),bg,0,(I)L"Kivora"};
 CHECK(RegisterClassW(wc));
 title=face(30,700);font=face(18,600);soft=face(16,400);
 mono=CreateFontW(-18,0,0,0,700,0,0,0,1,0,0,5,0,L"Consolas");
 small=CreateFontW(-15,0,0,0,700,0,0,0,1,0,0,5,0,L"Consolas");
 window=CreateWindowExW(0x40000,L"Kivora",STUB?(removeMode?L"Kivora / Uninstaller":L"Kivora / Setup"):L"Kivora / Builder",0x82000000u,((int)GetSystemMetrics(0)-640)/2,((int)GetSystemMetrics(1)-460)/2,640,460,0,0,instance,0);
 CHECK(window);
 copy(note,STUB?root:L"Select the main EXE in your release folder.");
 if(!STUB){
  field=control(L"EDIT",L"",0x10080,40,175,380,24,11,font);
  ver=control(L"EDIT",app.version,0x10080,467,175,132,24,12,font);
  SendMessageW(field,197,63,0);SendMessageW(ver,197,31,0);
  choose=control(L"BUTTON",L"Change",0x1000b,313,388,105,47,4,font);
  ShowWindow(choose,0);
 }
 primary=control(L"BUTTON",STUB?(removeMode?L"Uninstall":L"Install"):L"Select EXE...",0x1000b,434,388,178,47,1,font);
 minKey=control(L"BUTTON",L"-",0x1000b,551,6,34,30,3,font);
 exitKey=control(L"BUTTON",L"X",0x1000b,594,6,34,30,2,font);
 CHECK(primary&&minKey&&exitKey&&(STUB||(field&&ver&&choose)));
 ShowWindow(window,5);SetFocus(primary);SetTimer(window,1,90,0);
 I msg[8];while((int)GetMessageW(msg,0,0,0)>0){
  if((U)msg[1]==256&&msg[2]==13){
   I focus=GetFocus();SendMessageW(window,273,focus==choose?4:focus==minKey?3:focus==exitKey?2:1,0);continue;
  }
  if(!IsDialogMessageW(window,msg)){TranslateMessage(msg);DispatchMessageW(msg);}
 }
 return 1;
}
void entry(){
 if(!start()){if(STUB)MessageBoxW(0,L"Cannot open this package.",L"Kivora",16);ExitProcess(1);}
 ExitProcess(0);
}
