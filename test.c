// Local integration tests run the same record writer, verifier and extraction loop.
// The host adapters below use real files and OpenSSL in place of Windows CNG.
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/evp.h>
#define HOST_TEST
#define STUB 0
#include "kivora.c"
I lstrcatW(W*d,W*s){W *p=d;while(*p)p++;while((*p++=*s++));return (I)d;}
I lstrcpyW(W*d,W*s){W *p=d;while((*p++=*s++));return (I)d;}
int lstrlenW(W*s){int n=0;while(s[n])n++;return n;}
int lstrcmpiW(W*a,W*b){while(*a&&*a==*b){a++;b++;}return *a-*b;}
static char nameBuf[600];
I CreateFileW(W *s,U access,U share,I sa,int mode,U flags,I temp){
 int i=0;while(*s){nameBuf[i++]=*s==92?47:*s;s++;}nameBuf[i]=0;
 FILE *f=fopen(nameBuf,mode==1?"wbx":"rb");return f?(I)f:BAD;
}
int CloseHandle(I f){return !fclose((FILE*)f);}
int ReadFile(I f,void *p,U n,U *got,I unused){*got=fread(p,1,n,(FILE*)f);return !ferror((FILE*)f);}
int WriteFile(I f,void *p,U n,U *got,I unused){*got=fwrite(p,1,n,(FILE*)f);return !ferror((FILE*)f);}
int FlushFileBuffers(I f){return !fflush((FILE*)f);}
int GetFileSizeEx(I f,I*n){long p=ftell((FILE*)f);fseek((FILE*)f,0,SEEK_END);*n=ftell((FILE*)f);return !fseek((FILE*)f,p,0);}
int SetFilePointerEx(I f,I n,I *pos,int how){return !fseek((FILE*)f,n,how);}
int BCryptOpenAlgorithmProvider(I *p,W *name,I prov,U flags){*p=1;return 0;}
int BCryptCreateHash(I a,I *h,B *b,U n,I c,U d,U e){*h=(I)EVP_MD_CTX_new();return !EVP_DigestInit_ex((EVP_MD_CTX*)*h,EVP_sha256(),NULL);}
int BCryptHashData(I h,B *b,U n,U flags){return !EVP_DigestUpdate((EVP_MD_CTX*)h,b,n);}
int BCryptFinishHash(I h,B *d,U n,U flags){return !EVP_DigestFinal_ex((EVP_MD_CTX*)h,d,NULL);}
int BCryptDestroyHash(I h){EVP_MD_CTX_free((EVP_MD_CTX*)h);return 0;}
int DestroyIcon(){return 1;}
int Compress(){abort();}
int Decompress(){return 0;}
static void record(int i,W *name,U n,int dir,int extra){
 Record *r=&files[i];copy(r->rel,name);r->size=n;r->dir=dir;r->extra=extra;app.total+=n;
}
static void make(int demo){
 defaults();app.codec=0;copy(root,L".");copy(app.exe,L"Kivora.exe");copy(app.name,L"Kivora Studio");
 copy(app.folder,L"Kivora Studio");copy(app.version,L"0.1.3");
 in=openFile(app.exe,0);assert(in!=BAD);I sz;assert(GetFileSizeEx(in,&sz));bytes=sz;
 Tail t;assert(seek(in,sz-8)&&readn(in,&t,8)&&t.magic==0x4256494b);stub=t.stub;
 app.count=demo?4:1;record(0,L"Kivora.exe",bytes,0,0);
 if(demo){
  FILE *f=fopen("out/large.bin","wb");assert(f);
  for(int i=0;i<2*N+13;i++)fputc(i%251,f);
  fclose(f);fclose(fopen("out/empty","wb"));
  record(1,L"out",0,1,1);record(2,L"out\\large.bin",2*N+13,0,1);record(3,L"out\\empty",0,0,1);
 }
 out=(I)fopen(demo?"out/test.exe":"Kivora-Setup.exe","wb+");
 assert(out&&writePackage());CloseHandle(out);CloseHandle(in);
}
#include "hostfs.h"
static void check(int demo){
 in=(I)fopen(demo?"out/test.exe":"Kivora-Setup.exe","rb+");I n;GetFileSizeEx(in,&n);bytes=n;
 assert(seek(in,n-sizeof app)&&readn(in,&app,sizeof app));stub=app.tail.stub;
 assert(verify());app.version[0]++;assert(!verify());app.version[0]--;assert(verify());
 assert(seek(in,stub+app.count*sizeof(Record)));
 processed=0;
 for(U i=0;i<app.count;i++)if(!files[i].dir)assert(transfer(BAD,&files[i],1));
 assert(processed==app.total);
 if(demo){
  lifecycle();
  app.optional=0;selectFiles();assert(chosen[0]&&!chosen[1]&&!chosen[2]&&!chosen[3]);
  I start=stub+app.count*sizeof(Record);
  assert(seek(in,start));cancelled=1;assert(!transfer(BAD,&files[0],1));cancelled=0;
  B v=0;assert(seek(in,start+sizeof(Block))&&put(in,&v,1)&&seek(in,start)&&!transfer(BAD,&files[0],1));
  U huge=0xffffffff;assert(seek(in,start+4)&&put(in,&huge,4)&&seek(in,start)&&!transfer(BAD,&files[0],1));
 }
 CloseHandle(in);zero(files,sizeof files);
}
int main(void){
 assert(sizeof(Dialog)==152&&sizeof(Find)==592&&sizeof(Record)==568);
 assert(__builtin_offsetof(Header,tail)==sizeof(Header)-8);
 Record r={0};
 W *bad[]={L"..\\secret",L"item:stream",L"C:\\test",L"a\\\\b",L"aux. ",L"KivoraRemove.exe",L".\\a"};
 for(int j=0;j<7;j++){copy(r.rel,bad[j]);assert(!valid(&r));}
 copy(r.rel,L"assets\\readme.txt");assert(valid(&r));
 defaults();assert(excluded(L".env")&&excluded(L"stuff.pdb")&&!excluded(L"main.exe"));
 copy(dataText,L"KIVORA=13\nsource=C:\\Demo\\App.exe\nname=My App\nterms=a\\nb\ncompression=4\nextras=0\n");
 assert(parseProject()&&same(app.terms,L"a\r\nb")&&same(app.name,L"My App")&&!app.optional&&app.codec==4);
 copy(dataText,L"KIVORA=13\nsource=C:\\D\\a.exe\ncompression=3\n");assert(!parseProject());
 copy(dataText,L"KIVORA=13\nsource=C:\\D\\a.exe\nexecute=bad\n");assert(!parseProject());
 make(1);check(1);make(0);check(0);
 puts("PASS: project validation, path filters, nested and optional records, empty file, multi-block round trip, cancellation, manifest and payload corruption, setup creation");
}
