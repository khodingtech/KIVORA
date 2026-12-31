// Kivora Studio 0.1.3 — native x64, no external runtime.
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
#define SETUP 0x3356494b
#define REMOVE 0x33554b56
#define LIMIT 10000
typedef W Path[520];
typedef struct {U stub,magic;} Tail;
typedef struct {
 W name[64],version[32],exe[260],publisher[80],welcome[160],terms[2048],folder[64];
 U licence,theme,codec,desktop,menu,optional,brand,accent,count;
 I total;
 B digest[32];
 Tail tail;
} Header;
typedef struct {W rel[260];U size,dir,extra,stored;B digest[32];} Record;
typedef struct {U raw,packed,crc;} Block;
static Header app;
static Path art;
static I customIcon;
static U artSize;
static B pngData[65536];
static Path self,root,target,output,link1,link2,key,source,exclude,project,note,current,report;
static I in,out,codec,window,primary,instance,bg,mint,font,title,icon;
static U stub,bytes,busy,done,removeMode,cancelled,paused,cli,repair,scanCount,kept;
static I processed,started,elapsed,packedBytes;
static B raw[N],packed[N*2];
static Record files[LIMIT];
static U created[LIMIT],chosen[LIMIT],extraFiles;
static void zero(void *p,U n){B *b=p;while(n--)*b++=0;}
static void number(W *s,I v){
 W digits[24];int i=0;
 do{digits[i++]='0'+v%10;v/=10;}while(v);
 s+=LEN(s);while(i)*s++=digits[--i];*s=0;
}
static void sizeText(W *s,I n){
 if(n<1024){number(s,n);add(s,L" B");}
 else if(n<1048576){number(s,n/1024);add(s,L" KB");}
 else{number(s,n/N);add(s,L".");number(s,(n%N)*10/N);add(s,L" MB");}
}
static int fail(W *msg){copy(note,msg);return 0;}
#ifdef HOST_TEST
static void tick(void){}
#else
static void tick(void);
#endif
static U checksum(B *p,U n){
 U h=2166136261u;
 while(n--)h=(h^*p++)*16777619u;
 return h;
}
static I openFile(W *p,int write){
 return CreateFileW(p,write?0x40000000u:0x80000000u,write?0:1,0,write?1:3,128,(I)0);
}
static int readn(I f,void *p,U n){
 U got=0;
 return ReadFile(f,p,n,&got,(I)0)&&got==n;
}
static int put(I f,void *p,U n){
 U got=0;
 return WriteFile(f,p,n,&got,(I)0)&&got==n;
}
static int seek(I f,I pos){return SetFilePointerEx(f,pos,0,0)!=0;}
static int loadArt(W *path){
 if(!*path){
  if(customIcon)DestroyIcon(customIcon);
  customIcon=0;artSize=0;art[0]=0;return 1;
 }
 I f=openFile(path,0),n=0;CHECK(f!=BAD);
 int ok=GetFileSizeEx(f,&n)&&n>32&&n<=65536&&readn(f,raw,n);CloseHandle(f);
 CHECK(ok&&raw[0]==137&&raw[1]=='P'&&raw[2]=='N'&&raw[3]=='G'&&raw[4]==13&&raw[5]==10&&raw[6]==26&&raw[7]==10);
 for(int j=16;j<24;j++)CHECK(raw[j]==(j==19||j==23?128:0));
 I image=CreateIconFromResourceEx(raw,(U)n,1,0x30000,78,78,0);
 CHECK(image);
 if(customIcon)DestroyIcon(customIcon);
 customIcon=image;artSize=n;for(U i=0;i<artSize;i++)pngData[i]=raw[i];
 if(path!=art)copy(art,path);
 return 1;
}
static void le32(B *p,U n){for(int j=0;j<4;j++)p[j]=n>>(8*j);}
static int applyIcon(U offset){
 CHECK(offset<stub&&stub-offset>=232+65536+20&&artSize&&artSize<=65536);
 B *r=raw+offset;
 zero(r+232,65536);
 for(U j=0;j<artSize;j++)r[232+j]=pngData[j];
 le32(r+92,artSize);le32(r+232+65536+14,artSize);
 return 1;
}
static int clone(I dest){
 CHECK(stub<N&&seek(in,(STUB||app.tail.magic==REMOVE)?0:bytes-stub-8)&&readn(in,raw,stub));
 if(!STUB&&artSize&&app.tail.magic!=REMOVE){
  U off;CHECK(bytes>stub+12&&seek(in,bytes-stub-12)&&readn(in,&off,4)&&applyIcon(off));
 }
 return put(dest,raw,stub);
}
static int clean(W *s){
 int n=LEN(s);
 if(n==0||s[0]==' '||s[n-1]=='.'||s[n-1]==' ')return 0;
 W base[5];int i=0;
 while(i<4&&s[i]&&s[i]!='.'){base[i]=s[i]>='a'&&s[i]<='z'?s[i]-32:s[i];i++;}
 base[i]=0;
 if(!s[i]||s[i]=='.'){
  if(same(base,L"CON")||same(base,L"PRN")||same(base,L"AUX")||same(base,L"NUL"))return 0;
  if(i==4&&base[3]>='1'&&base[3]<='9'){base[3]=0;if(same(base,L"COM")||same(base,L"LPT"))return 0;}
 }
 for(;*s;s++)if(*s<32||*s=='/'||*s=='\\'||*s==':'||*s=='"'||*s=='*'||*s=='?'||*s=='<'||*s=='>'||*s=='|')return 0;
 return 1;
}
static int join(W *d,W *base,W *rel){
 CHECK(LEN(base)+LEN(rel)<258);
 copy(d,base);add(d,L"\\");add(d,rel);return 1;
}
static int valid(Record *r){
 CHECK(r->rel[0]&&!r->rel[259]&&r->dir<=1&&r->extra<=1&&(!r->dir||(!r->size&&!r->stored)));
 W *p=r->rel;
 for(W *q=p;*q;q++)if(*q=='\\'){
  *q=0;int ok=clean(p);*q='\\';CHECK(ok);p=q+1;
 }
 return clean(p)&&!same(r->rel,L"KivoraRemove.exe");
}
static int equal(B *p,B *q){for(int i=0;i<32;i++)if(p[i]!=q[i])return 0;return 1;}
static I sha;
static I newHash(void){
 I h=0;
 if(!sha&&BCryptOpenAlgorithmProvider(&sha,L"SHA256",0,0))return 0;
 if(BCryptCreateHash(sha,&h,0,0,(I)0,0,0))return 0;
 return h;
}
static int finishHash(I h,B *d){
 int ok=!BCryptFinishHash(h,d,32,0);
 BCryptDestroyHash(h);return ok;
}
#include "licensing.h"
static int manifest(B *d){
 I h=newHash();CHECK(h);
 if(BCryptHashData(h,(B*)&app,__builtin_offsetof(Header,digest),0)||
    BCryptHashData(h,(B*)&app.tail,sizeof(Tail),0)||
    BCryptHashData(h,(B*)files,app.count*sizeof(Record),0)){BCryptDestroyHash(h);return 0;}
 return finishHash(h,d);
}
static int hashFile(W *path,B *d){
 I f=openFile(path,0);CHECK(f!=BAD);
 I h=newHash();U n=0;int ok=!!h;
 while(ok){
  if(!ReadFile(f,raw,N,&n,(I)0)){ok=0;break;}
  if(!n)break;
  ok=!BCryptHashData(h,raw,n,0);tick();if(cancelled)ok=0;
 }
 CloseHandle(f);return h&&finishHash(h,d)&&ok;
}
static int transfer(I f,Record *r,int unpack){
 I h=newHash();CHECK(h);
 U size=r->size;I usedBytes=0;B digest[32];int ok=0;
 while(size){
  Block b;I used=0;U n=size>N?N:size;
  if(!unpack){
   if(!readn(f,raw,n))goto end;
   b.raw=n;b.crc=checksum(raw,n);
   if(app.codec&&(!Compress(codec,raw,(I)n,packed,(I)sizeof packed,&used)||used<=0||used>sizeof packed))goto end;
   b.packed=used<n?used:0;
   if(!put(out,&b,sizeof b)||!put(out,b.packed?packed:raw,b.packed?b.packed:n))goto end;
  }else{
   if(!readn(in,&b,sizeof b)||b.raw!=n||b.packed>=n)goto end;
   if(!b.packed){if(!readn(in,raw,n))goto end;}
   else if(!codec||!readn(in,packed,b.packed)||!Decompress(codec,packed,(I)b.packed,raw,(I)n,&used)||used!=n)goto end;
   if(checksum(raw,n)!=b.crc||(f!=BAD&&!put(f,raw,n)))goto end;
  }
  if(BCryptHashData(h,raw,n,0))goto end;
  usedBytes+=sizeof b+(b.packed?b.packed:n);
  if(usedBytes>=0xffffffff)goto end;
  size-=n;processed+=n;tick();if(cancelled)goto end;
 }
 ok=1;
 end:
 if(!finishHash(h,digest)||!ok)return 0;
 if(unpack)return usedBytes==r->stored&&equal(digest,r->digest);
 for(int j=0;j<32;j++)r->digest[j]=digest[j];
 r->stored=usedBytes;return 1;
}
typedef struct {U attr,times[6],high,low,res[2];W name[260],alt[14];} Find;
static int excluded(W *name){
 W part[260];int n=0;
 for(W *q=exclude;;q++){
  if(*q&&*q!=';'){if(n<259)part[n++]=*q;continue;}
  part[n]=0;
  if(n&&(same(part,name)||(part[0]=='*'&&LEN(name)>=n-1&&same(name+LEN(name)-n+1,part+1))))return 1;
  n=0;if(!*q)break;
 }
 return 0;
}
static int endsCard(W *p){
 int n=LEN(p);return n>=12&&same(p+n-12,L".kivora.html");
}
static int walk(W *prefix,int depth){
 static Path path;
 Path base;Find x;
 CHECK(depth<32);
 copy(base,root);add(base,prefix);
 CHECK(join(path,base,L"*"));
 I h=FindFirstFileW(path,&x);if(h==BAD)return 0;
 int ok=0;
 do{
  if(same(x.name,L".")||same(x.name,L"..")||excluded(x.name))continue;
  if(app.count>=LIMIT||x.high||x.attr&1024||!clean(x.name)||!join(path,base,x.name)||same(path,output))goto end;
  if(project[0]&&same(path,project))continue;
  Record *r=files+app.count++;zero(r,sizeof *r);
  copy(r->rel,prefix);add(r->rel,x.name);
  r->dir=!!(x.attr&16);r->size=r->dir?0:x.low;
  r->extra=(depth==0&&r->dir&&same(x.name,L"Extras"))||(LEN(prefix)>=7&&prefix[6]=='\\'&&
     (prefix[0]=='E'||prefix[0]=='e')&&(prefix[1]=='x'||prefix[1]=='X')&&(prefix[2]=='t'||prefix[2]=='T')&&
     (prefix[3]=='r'||prefix[3]=='R')&&(prefix[4]=='a'||prefix[4]=='A')&&(prefix[5]=='s'||prefix[5]=='S'));
  if(r->extra)extraFiles++;
  if(!valid(r)||same(r->rel,ACCESS)||endsCard(x.name))goto end;
  if(r->dir){
   Path sub;copy(sub,r->rel);add(sub,L"\\");
   if(!walk(sub,depth+1))goto end;
  }else{app.total+=r->size;scanCount++;}
  tick();if(cancelled)goto end;
 }while(FindNextFileW(h,&x));
 ok=GetLastError()==18;
 end:FindClose(h);return ok;
}
static int scan(void){
 app.total=0;scanCount=extraFiles=app.count=0;
 if(!source[0]||!clean(app.exe))return fail(L"Choose a main .exe in a dedicated release folder.");
 if(!walk(L"",0))return fail(L"Scan failed. Check links, path length, permissions and reserved names.");
 for(U i=0;i<app.count;i++)if(!files[i].dir&&same(files[i].rel,app.exe))return 1;
 return fail(L"Main application missing or excluded.");
}
static int writePackage(void){
 CHECK(clone(out)&&put(out,files,app.count*sizeof(Record)));
 for(U i=0;i<app.count;i++){
  Record *r=files+i;
  if(r->dir)continue;
  if(app.licence&&same(r->rel,ACCESS)){CHECK(writeAccess(r));continue;}
  Path path;CHECK(join(path,root,r->rel));copy(current,r->rel);
  I f=openFile(path,0),n=0;CHECK(f!=BAD);
  int ok=GetFileSizeEx(f,&n)&&n==r->size&&transfer(f,r,0);
  CloseHandle(f);CHECK(ok);
 }
 app.tail.stub=stub;app.tail.magic=SETUP;
 CHECK(manifest(app.digest)&&put(out,&app,sizeof app)&&GetFileSizeEx(out,&packedBytes)&&packedBytes<0xffffffff);
 return seek(out,stub)&&put(out,files,app.count*sizeof(Record))&&FlushFileBuffers(out);
}
static int outputAllowed(void){
 static Path full;
 int len=GetFullPathNameW(output,510,full,0);
 if(len<5||len>=250||!same(full,output)||output[1]!=':'||output[2]!=92||!same(output+len-4,L".exe"))return 0;
 int r=LEN(root);
 if(len>r){W c=full[r];full[r]=0;int inner=same(full,root);full[r]=c;if(inner)return 0;}
 return 1;
}
static int build(void){
 if(!outputAllowed())return fail(L"Use an absolute EXE output path outside the source folder.");
 if(!clean(app.name)||!clean(app.version)||!clean(app.folder)||!output[0])return fail(L"Check application name, version, folder and output path.");
 if(!scan())return 0;
 app.licence=licensed;
 if(licensed){
  if(app.count>=LIMIT||!prepareAccess())return fail(L"Check publisher, signing key and card. Reissue if expired.");
  Record *r=files+app.count++;zero(r,sizeof *r);copy(r->rel,ACCESS);
  r->size=gateSize;app.total+=gateSize;scanCount++;
 }
 if(app.codec&&!CreateCompressor(app.codec,0,&codec))return fail(L"Windows compression unavailable. Choose Store.");
 out=openFile(output,1);int ok=0;
 if(out==BAD)fail(L"Choose a new output filename. Existing files are protected.");
 else{
  ok=writePackage();CloseHandle(out);
  if(!ok){DeleteFileW(output);fail(L"Build failed. Check free space and source files.");}
 }
 if(codec){CloseCompressor(codec);codec=0;}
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
 CHECK(clean(app.name)&&clean(app.exe)&&clean(app.version)&&clean(app.folder));
 CHECK(!(int)SHGetFolderPathW(0,38,0,0,dir)&&join(root,dir,app.folder));
 CHECK(!(int)SHGetFolderPathW(0,23,0,0,dir)&&join(link1,dir,app.name));
 CHECK(!(int)SHGetFolderPathW(0,25,0,0,dir)&&join(link2,dir,app.name));
 CHECK(LEN(link1)<255&&LEN(link2)<255);
 add(link1,L".lnk");add(link2,L".lnk");
 copy(key,L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\Kivora.");add(key,app.name);
 CHECK(join(target,root,app.licence?ACCESS:app.exe)&&join(output,root,L"KivoraRemove.exe"));
 return 1;
}
static int verify(void){
 I stored=stub+sizeof app+(I)app.count*sizeof(Record),total=0;
 B d[32];extraFiles=0;
 CHECK(stored<=bytes&&seek(in,stub)&&readn(in,files,app.count*sizeof(Record)));
 CHECK(manifest(d)&&equal(d,app.digest));
 CHECK(app.theme<7&&app.desktop<=1&&app.menu<=1&&app.brand<=1&&app.optional<=1);
 CHECK(!app.publisher[79]&&!app.welcome[159]&&!app.terms[2047]&&!app.folder[63]);
 CHECK(!app.codec||app.codec==5||app.codec==4);
 int mainFound=0,accessFound=0;
 for(U i=0;i<app.count;i++){
  Record *r=files+i;CHECK(valid(r));
  if(r->extra)extraFiles++;
  if(!r->dir&&!r->extra&&same(ACCESS,r->rel))accessFound++;
  if(!r->dir&&!r->extra&&same(app.exe,r->rel))mainFound=1;
  if(!removeMode)stored+=r->stored;
  total+=r->size;
 }
 return app.licence<=1&&accessFound==(int)app.licence&&mainFound&&stored==bytes&&total==app.total;
}
// Installation roots are limited to a single child of Program Files.
static int safeParents(W *path){
 for(W *p=path+LEN(root)+1;*p;p++)if(*p=='\\'){
  *p=0;U attr=GetFileAttributesW(path);*p='\\';
  CHECK(attr!=0xffffffff&&(attr&16)&&!(attr&1024));
 }
 return 1;
}
static int normal(W *path,int dir){
 U a=GetFileAttributesW(path);return a!=0xffffffff&&!(a&1024)&&!!(a&16)==dir;
}
static int erase(U count,int rollback){
 Path path;B d[32];int ok=1;
 while(count){
  U i=--count;Record *r=files+i;
  if(rollback?!created[i]:!chosen[i])continue;
  CHECK(join(path,root,r->rel));
  if(!safeParents(path)||!normal(path,r->dir))continue;
  if(r->dir){RemoveDirectoryW(path);continue;}
  if(!rollback){
   copy(current,r->rel);
   if(!hashFile(path,d)||!equal(d,r->digest)){kept++;continue;}
   processed+=r->size;tick();
  }
  if(!DeleteFileW(path))ok=0;
 }
 return ok;
}
static int verifyExternal(W *path){
 I f=openFile(path,0),len=0;CHECK(f!=BAD);
 CloseHandle(in);in=f;
 CHECK(GetFileSizeEx(in,&len)&&len>sizeof app&&len<0xffffffff);
 bytes=len;
 CHECK(seek(in,len-sizeof app)&&readn(in,&app,sizeof app)&&app.tail.magic==SETUP);
 stub=app.tail.stub;
 CHECK(stub>1024&&stub<N&&app.count&&app.count<=LIMIT&&verify());
 if(app.codec)CHECK(CreateDecompressor(app.codec,0,&codec));
 for(U i=0;i<app.count;i++)if(!files[i].dir&&!transfer(BAD,files+i,1))return 0;
 return 1;
}
static int previous(void){
 static Header old;
 if(!normal(root,1)||!normal(output,0))return 0;
 I h=openFile(output,0),sz=0;
 if(h==BAD)return 0;
 int ok=GetFileSizeEx(h,&sz)&&sz>sizeof old&&seek(h,sz-sizeof old)&&readn(h,&old,sizeof old)&&old.tail.magic==REMOVE&&
  !old.name[63]&&!old.folder[63]&&!old.version[31]&&!old.exe[259]&&same(old.name,app.name)&&same(old.folder,app.folder)&&same(old.version,app.version)&&same(old.exe,app.exe)&&old.count==app.count;
 if(ok){
  ok=seek(h,old.tail.stub);
  for(U i=0;ok&&i<app.count;i++){
   Record r;
   ok=readn(h,&r,sizeof r)&&valid(&r)&&same(r.rel,files[i].rel)&&equal(r.digest,files[i].digest);
  }
 }
 CloseHandle(h);
 if(ok){app.desktop=old.desktop;app.menu=old.menu;app.optional=old.optional;}
 return ok;
}
static void selectFiles(void){
 for(U i=0;i<app.count;i++)chosen[i]=!files[i].extra||app.optional;
}
static int install(void){
 static Path path,cmd;
 I k=0,freeBytes=0;
 U disposition=0;
 int first=0,second=0,ok=0,made=0;
 if(repair&&!previous())return fail(L"Repair requires the original setup for this exact version.");
 if(!repair&&((app.menu&&!absent(link1))||(app.desktop&&!absent(link2))))return fail(L"A shortcut already exists. Remove the older installation first.");
 W drive[]={root[0],58,92,0}; if(!repair&&GetDiskFreeSpaceExW(drive,&freeBytes,0,0)&&freeBytes<app.total+bytes/100+sizeof app+stub+(I)app.count*sizeof(Record))
  return fail(L"Insufficient disk space for installation.");
 CHECK(seek(in,stub+app.count*sizeof(Record)));
 if(app.codec&&!CreateDecompressor(app.codec,0,&codec))return fail(L"Cannot start Windows decompression.");
 if(!repair&&!CreateDirectoryW(root,0))return fail(L"Destination exists or is unavailable. Choose a different app folder.");
 selectFiles();
 for(U i=0;i<app.count;i++){
  Record *r=files+i;
  int skip=!chosen[i];
  if(!join(path,root,r->rel))goto end;
  copy(current,r->rel);
  if(!skip&&!safeParents(path))goto end;
  if(!skip&&repair&&normal(path,r->dir)){
   skip=1;
   if(!r->dir){B digest[32];if(!hashFile(path,digest)||!equal(digest,r->digest))kept++;}
  }
  if(r->dir){
   if(!skip){if(!CreateDirectoryW(path,0))goto end;created[i]=1;}
  }else{
   I f=skip?BAD:openFile(path,1);
   if(!skip&&f==BAD)goto end;
   created[i]=!skip;
   int good=transfer(f,r,1);
   if(!skip){if(!FlushFileBuffers(f))good=0;CloseHandle(f);}
   if(!good)goto end;
  }
  tick();if(cancelled)goto end;
 }
 if(!normal(target,0))goto end;
 if(repair){ok=1;goto end;}
 out=openFile(output,1);if(out==BAD)goto end;
 made=1;app.tail.magic=REMOVE;
 int saved=manifest(app.digest)&&clone(out)&&put(out,files,app.count*sizeof(Record))&&put(out,&app,sizeof app)&&FlushFileBuffers(out);
 CloseHandle(out);if(!saved)goto end;
 if(RegCreateKeyExW(HKLM,key,0,0,0,0x20006,(I)0,&k,&disposition)||disposition!=1)goto end;
 copy(cmd,L"\"");add(cmd,output);add(cmd,L"\"");
 if(app.menu)first=shortcut(link1,target);
 if(app.desktop)second=shortcut(link2,target);
 ok=(!app.menu||first)&&(!app.desktop||second)&&value(k,L"UninstallString",cmd)&&value(k,L"DisplayVersion",app.version)&&value(k,L"Publisher",app.publisher)&&value(k,L"DisplayIcon",target)&&value(k,L"InstallLocation",root)&&value(k,L"DisplayName",app.name);
 end:
 if(k)RegCloseKey(k);
 if(codec){CloseDecompressor(codec);codec=0;}
 if(!ok){
  if(disposition==1)RegDeleteKeyW(HKLM,key);
  if(first)DeleteFileW(link1);
  if(second)DeleteFileW(link2);
  if(made)DeleteFileW(output);
  erase(app.count,1);if(!repair)RemoveDirectoryW(root);
  fail(L"Install stopped. Check file integrity, existing installs and permissions.");
 }
 return ok;
}
static int uninstall(void){
 CHECK(same(self,output)&&normal(root,1));
 selectFiles();
 if(!erase(app.count,0))return fail(L"Some files are locked. Close the app and retry.");
 if(app.menu)DeleteFileW(link1);
 if(app.desktop)DeleteFileW(link2);
 CHECK(MoveFileExW(self,0,4));
 MoveFileExW(root,0,4);
 return !RegDeleteKeyW(HKLM,key);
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
#include "project.h"
static I control(W *cls,W *text,U style,int x,int y,int w,int h,I id,I face){
 I c=CreateWindowExW(0,cls,text,0x50000000u|style,x,y,w,h,window,id,instance,(I)0);
 SendMessageW(c,48,face,1);return c;
}
static I face(int size,int weight){return CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,L"Segoe UI");}
#ifndef HOST_TEST
#include "studio.h"
static W listing[600000];
static void tick(void){
 if(cli||!window)return;
 do{
  I msg[8];
  while(PeekMessageW(msg,0,0,0,1)){TranslateMessage(msg);DispatchMessageW(msg);}
  U now=GetTickCount64();
  if(now-lastTick>=80){lastTick=now;refresh();}
  if(paused)Sleep(35);
 }while(paused&&!cancelled);
}
static void scanUI(void){
 collect();cancelled=0;busy=1;listing[0]=0;
 copy(note,L"Scanning...");refresh();
 if(scan()){
  copy(note,L"Included: ");number(note,scanCount);add(note,L" files   /   ");sizeText(note,app.total);
  W *p=listing;
  for(U i=0;i<app.count;i++){
   if(p-listing>599600){copy(p,L"... more files omitted from this view.");break;}
   Record *r=files+i;
   copy(p,r->dir?L"[+] ":r->extra?L"[optional] ":L"    ");
   add(p,r->rel);if(!r->dir){add(p,L"    ");sizeText(p,r->size);}
   add(p,L"\r\n");p+=LEN(p);
  }
 }
 set(38,listing);busy=0;showPage(FILES);
}
static void runTask(void){
 processed=packedBytes=kept=cancelled=paused=done=0;report[0]=0;
 started=GetTickCount64();busy=1;copy(current,L"Checking files...");copy(note,L"Operation failed. Check access and available space.");
 if(!cli)showPage(WORK);
 int ok=STUB?(removeMode?uninstall():install()):build();
 busy=0;elapsed=GetTickCount64()-started;done=ok?1:2;
 if(ok){
  if(!STUB)copy(note,output);
  else copy(note,removeMode?L"Removed. Restart Windows to complete cleanup.":repair?L"Missing files restored. Existing files were preserved.":L"Installation complete.");
 }else if(cancelled)copy(note,L"Cancelled. Check the destination if any files were in use.");
 number(report,scanCount?scanCount:app.count);add(report,L" entries   /   ");number(report,elapsed);add(report,L" ms");
 if(packedBytes){add(report,L"   /   Output ");sizeText(report,packedBytes);}
 if(kept){add(report,L"   /   Preserved ");number(report,kept);}
 if(!STUB)logResult(ok);
 if(!cli)showPage(FINISH);
}
static int loadSource(W *path){
 CHECK(normal(path,0)&&selectExe(path));
 copy(source,path);copy(app.folder,app.name);bundled=0;zero(&card,sizeof card);
 note[0]=0;fields();set(38,L"Rescan to review files.");showPage(PROJECT);return 1;
}
static void loadUI(W *path){
 if(!loadProject(path)){copy(note,L"Cannot read project. Check its format and source.");fields();showPage(PROJECT);return;}
 if(same(project,logPath))project[0]=0;else remember();
 fields();set(38,L"Rescan to review files.");copy(note,L"Project opened.");showPage(PROJECT);
}
static void leavePreview(void){
 preview=accepted=0;app.desktop=chosen[0];app.menu=chosen[1];app.optional=chosen[2];
 showPage(DESIGN);
}
static void advance(int back){
 if(page==WELCOME){showPage(app.terms[0]?TERMS:repair?REVIEW:DESTINATION);return;}
 if(page==TERMS){if(back||accepted)showPage(back?WELCOME:repair?REVIEW:DESTINATION);return;}
 if(page==DESTINATION){showPage(back?(app.terms[0]?TERMS:WELCOME):REVIEW);return;}
 if(page==REVIEW){
  if(back&&!removeMode)showPage(repair?(app.terms[0]?TERMS:WELCOME):DESTINATION);
  else if(preview)leavePreview();
  else if(!back)runTask();
 }
}
static int cardDialog(W *path,int save){
 Dialog d={0};d.size=sizeof d;d.owner=window;d.filter=L"Kivora licence card\0*.html\0";
 d.file=path;d.capacity=240;d.flags=save?0x80a:0x180c;d.def=L"html";
 return save?GetSaveFileNameW(&d):GetOpenFileNameW(&d);
}
static void licenceAction(int id){
 static Path path;
 path[0]=note[0]=0;
 if(id==61){licensed=!licensed;if(!licensed)bundled=0;}
 if(id==62){term=(term+1)%7;bundled=0;zero(&card,sizeof card);}
 if(id==65){
  if(!card.serial[0])copy(note,L"Issue or import a card first.");
  else{bundled=!bundled;if(bundled)licensed=1;}
 }
 if(id==64){
  if(!source[0]||!holder[0]||!app.name[0]||!app.publisher[0]){copy(note,L"Choose EXE, name, publisher and customer first.");return;}
  bundled=0;zero(&card,sizeof card);
  if(!issueCard()){zero(&card,sizeof card);copy(note,L"Cannot sign. Check product details and Windows key storage.");return;}
  copy(path,L"Licence-");add(path,card.serial+24);add(path,L".kivora.html");
  if(!cardDialog(path,1)){zero(&card,sizeof card);return;}
  certificate(&card);
  if(!ends(path,L".kivora.html")||!writeText(path,html,0)){
   zero(&card,sizeof card);copy(note,L"Save as a .kivora.html file in a writable folder.");return;
  }
  licensed=1;copy(note,L"Signed. Expiry: ");stamp(note,card.expires);
 }
 if(id==67&&cardDialog(path,0)){
  Ticket t;
  if(!identity(0)||!readText(path)||!parseCard(dataText,&t)||!signedByProduct(&t)||state(&t,utcNow())<1){
   copy(note,L"Card expired, invalid or signed by another issuer.");return;
  }
  for(U i=0;i<sizeof card;i++)((B*)&card)[i]=((B*)&t)[i];
  copy(holder,card.customer);set(63,holder);term=card.mode;licensed=1;bundled=0;
  copy(note,L"Verified. Expiry: ");stamp(note,card.expires);
 }
 if(id==68)MessageBoxW(window,L"1. Set the publisher, product name and main EXE.\n2. Pick a term. Enter a customer and issue an HTML card.\n3. Send the card privately or include it in one customer's build.\n4. Build. Shortcuts open KivoraAccess.exe first.\n\nUse the same Windows signing account, publisher and name for renewals. Licences are transferable offline. Direct EXE launches require the application check described in the guide.",L"Offline licences",64);
}
static void action(int id){
 static Path path;
 if(id==3){ShowWindow(window,6);return;}
 if(busy){
  if(id==58&&!removeMode){static I since;if(!paused)since=GetTickCount64();else started+=GetTickCount64()-since;paused=!paused;set(58,paused?L"Resume":L"Pause");refresh();}
  if((id==1||id==2)&&!removeMode){cancelled=1;paused=0;}
  return;
 }
 if(id==2){if(preview)leavePreview();else ExitProcess(done==2?1:0);return;}
 if(id==59){leavePreview();return;}
 if(page==FINISH&&id==1){if(STUB)ExitProcess(done==2?1:0);done=0;showPage(PROJECT);return;}
 if(page>=WELCOME&&(id==1||id==4)){advance(id==4);return;}
 if(id==54){accepted=!accepted;EnableWindow(primary,accepted);}
 if(id==55||id==50)app.desktop=!app.desktop;
 if(id==56||id==51)app.menu=!app.menu;
 if(id==57||id==52)app.optional=!app.optional;
 if(page>=WELCOME){toggles();refresh();return;}
 collect();path[0]=0;
 if(id>=61&&id<=68){licenceAction(id);toggles();refresh();return;}
 if(id>=10&&id<=15){if(id==11)scanUI();else{note[0]=0;showPage(id-10);}return;}
 if(id>=40&&id<=46)app.theme=id-40;
 if(id==60){
  if(artSize)loadArt(L"");
  else if(chooseFile(path,3,0)&&!loadArt(path))MessageBoxW(window,L"Choose a 128 x 128 PNG under 64 KiB.",L"Custom logo",48);
 }
 if(id==47){app.theme=6;app.accent=app.accent==sun?rose:app.accent==rose?lime:app.accent==lime?aqua:app.accent==aqua?lilac:sun;}
 if(id==48)app.brand=!app.brand;
 if(id==49)app.codec=app.codec==5?4:app.codec==4?0:5;
 if(id==4||id==24){scanUI();return;}
 if(id==17){
  if(source[0]&&MessageBoxW(window,L"Start a new project and discard unsaved edits?",L"Kivora",0x124)!=6)return;
  defaults();fields();set(38,L"");note[0]=0;showPage(PROJECT);return;
 }
 if(id==23&&chooseFile(path,0,0)&&!loadSource(path))copy(note,L"Choose an EXE in a local release folder.");
 if(id==22&&chooseFile(path,0,1)){copy(output,path);set(33,output);}
 if(id==18&&chooseFile(path,1,0)){loadUI(path);return;}
 if(id==21){loadUI(logPath);return;}
 if(id==20){
  if(readText(recent)&&LEN(dataText)<250){copy(path,dataText);loadUI(path);return;}
  copy(note,L"No saved project yet.");
 }
 if(id==19||id==16){
  if(id==16&&project[0])copy(path,project);else if(!chooseFile(path,1,1))return;
  if(saveProject(path,1)){copy(project,path);remember();copy(note,L"Project saved.");}
  else copy(note,L"Save failed. Choose an EXE and a writable .kiv path.");
 }
 if(id==25||id==1){
  if(!source[0]||!clean(app.name)||!clean(app.version)||!clean(app.folder)||!ends(output,L".exe")||LEN(output)<6||output[1]!=':'||output[2]!='\\'){
   copy(note,L"Check source, name, version, destination and EXE output.");showPage(PROJECT);return;
  }
  if(logPath[0])saveProject(logPath,0);
  if(id==25){
   cancelled=0;busy=1;int scanned=scan();busy=0;if(!scanned){showPage(FILES);return;}
   preview=1;accepted=0;chosen[0]=app.desktop;chosen[1]=app.menu;chosen[2]=app.optional;
   showPage(WELCOME);return;
  }
  static W msg[1200];copy(msg,L"Package all included files from:\n");add(msg,root);add(msg,L"\n\nSave installer to:\n");add(msg,output);
  if(licensed)add(msg,bundled?L"\n\nPERSONALISED BUILD: includes a serial. Do not share publicly.":L"\n\nLicensed build. Deliver a separate card to each customer.");
  add(msg,L"\n\nCheck that the folder contains no private files. Continue?");
  if(MessageBoxW(window,msg,L"Build installer",0x124)==6)runTask();
  return;
 }
 toggles();refresh();
}
static I proc(I h,U m,I w,I l){
 if(m==15){paint(h);return 0;}
 if(m==20)return 1;
 if(m==43){drawButton((Draw*)l);return 1;}
 if(m==0x133||m==0x138){SetTextColor(w,rgb(ink));SetBkColor(w,rgb(milk));return mint;}
 if(m==513&&((U)l>>16)<51){ReleaseCapture();SendMessageW(h,161,2,(I)0);return 0;}
 if(m==16){action(2);return 0;}
 if(m==273&&!(w>>16)){action(w&65535);return 0;}
 if(m==0x233&&!STUB){
  static Path dropped;
  if(!busy&&page<WELCOME&&DragQueryFileW(w,0,0,0)<250&&DragQueryFileW(w,0,dropped,250)){
   if(ends(dropped,L".exe"))loadSource(dropped);else loadUI(dropped);
  }
  DragFinish(w);return 0;
 }
 if(m==275&&!busy&&!STUB&&page<WELCOME&&source[0]&&logPath[0]){
  if(!same(project,logPath)){collect();saveProject(logPath,0);}return 0;
 }
 return DefWindowProcW(h,m,w,l);
}
static int start(void){
 I length;
 CHECK(GetModuleFileNameW(0,self,260)<260);
 in=openFile(self,0);CHECK(in!=BAD&&GetFileSizeEx(in,&length)&&length>8&&length<0xffffffff);
 bytes=length;Tail t;CHECK(seek(in,length-8)&&readn(in,&t,8));stub=t.stub;
 CHECK(stub>1024&&stub<N&&stub<bytes);
 CoInitialize(0);
 int argc=0;W **argv=(W**)CommandLineToArgvW(GetCommandLineW(),&argc);
 CHECK(argv&&argc);
 if(STUB){
  CHECK(t.magic==SETUP||t.magic==REMOVE);
  removeMode=t.magic==REMOVE;
  CHECK(length>sizeof app&&seek(in,length-sizeof app)&&readn(in,&app,sizeof app)&&app.count&&app.count<=LIMIT);
  CHECK(!app.name[63]&&!app.version[31]&&!app.exe[259]&&verify()&&location());
  repair=!removeMode&&previous();
  if(argc==2&&same(argv[1],L"/silent")){
   cli=1;CHECK(!removeMode&&!app.terms[0]);
   cli=1;runTask();ExitProcess(done==1?0:1);
  }
 }else{
  CHECK(t.magic==0x4256494b);configPaths();defaults();
  if(argc==2){CHECK(loadProject(argv[1]));}
  else if(argc>1){
   cli=1;
   if(argc==3&&same(argv[1],L"/verify")){ExitProcess(verifyExternal(argv[2])?0:1);return 0;}
   if(argc==3&&same(argv[1],L"/build")){CHECK(loadProject(argv[2]));}
   else{
    CHECK(argc==4&&selectExe(argv[1])&&LEN(argv[2])<64&&LEN(argv[3])<32);
    copy(source,argv[1]);copy(app.name,argv[2]);copy(app.folder,app.name);copy(app.version,argv[3]);
   }
   runTask();ExitProcess(done==1?0:1);
  }
 }
 instance=GetModuleHandleW(0);bg=CreateSolidBrush(rgb(paper));mint=CreateSolidBrush(rgb(milk));
 icon=LoadImageW(instance,1,1,32,32,0);largeIcon=LoadImageW(instance,1,1,78,78,0);CHECK(icon&&largeIcon);
 I wc[]={0,(I)proc,0,instance,icon,LoadCursorW(0,32512),bg,0,(I)L"KivoraStudio13"};
 CHECK(RegisterClassW(wc));
 title=face(29,700);font=face(17,600);soft=face(17,400);
 mono=CreateFontW(-17,0,0,0,700,0,0,0,1,0,0,5,0,L"Consolas");
 small=CreateFontW(-15,0,0,0,700,0,0,0,1,0,0,5,0,L"Consolas");
 window=CreateWindowExW(0x40000,L"KivoraStudio13",STUB?L"Kivora Setup":L"Kivora Studio",0x82000000u,(GetSystemMetrics(0)-WIDTH)/2,(GetSystemMetrics(1)-HEIGHT)/2,WIDTH,HEIGHT,(I)0,(I)0,instance,(I)0);
 CHECK(window);
 controlsInit();CHECK(primary&&controls[2]);
 if(!STUB){fields();DragAcceptFiles(window,1);SetTimer(window,1,30000,0);}
 showPage(STUB?(removeMode?REVIEW:WELCOME):PROJECT);
 ShowWindow(window,5);
 I msg[8];
 while(GetMessageW(msg,0,0,0)>0){
  if((U)msg[1]==256&&msg[2]==13&&GetFocus()!=controls[37]){
   I focus=GetFocus();int id=1;
   for(int j=1;j<100;j++)if(controls[j]==focus&&(j<30||j>=40)&&j!=53)id=j;
   if(id!=1||page!=WORK)action(id);
   continue;
  }
  if(!IsDialogMessageW(window,msg)){TranslateMessage(msg);DispatchMessageW(msg);}
 }
 return 1;
}
void entry(void){
 if(!start()){if(STUB&&!cli)MessageBoxW(0,L"Invalid or damaged Kivora package.",L"Kivora",16);ExitProcess(1);}
 ExitProcess(0);
}
#endif
