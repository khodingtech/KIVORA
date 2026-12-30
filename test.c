// Exercise actual writer and reader with memory-backed stand-ins for Win32 I/O and codec.
#include <assert.h>
#include <string.h>
#include <stdio.h>
#define STUB 0
#include "kivora.c"
static B payload[N*3],decoded[N*2],source[N*2];
static U cursor[5];
I ReadFile(I f,B *p,U n,U *got,I unused){
 memcpy(p,(f==1?source:payload)+cursor[f],n);
 cursor[f]+=n;*got=n;return 1;
}
I WriteFile(I f,B *p,U n,U *got,I unused){
 memcpy((f==2?payload:decoded)+cursor[f],p,n);
 cursor[f]+=n;*got=n;return 1;
}
I Compress(I c,B *p,I n,B *d,I cap,I *used){
 assert(n<=cap);memcpy(d,p,n);*used=n;return 1;
}
I Decompress(I c,B *p,I n,B *d,I cap,I *used){return Compress(c,p,n,d,cap,used);}
I PeekMessageW(){return 0;}
I TranslateMessage(){return 0;}
I DispatchMessageW(){return 0;}
I lstrlenW(W *p){I i=0;while(p[i])i++;return i;}
#include "out/unpack.h"
int main(void){
 assert(sizeof(Dialog)==152&&sizeof(Find)==592&&sizeof(Header)==728);
 Record a={L"assets\\readme.txt"},b={L"..\\secret"},c={L"item:stream"},d={L"C:\\test"};
 assert(valid(&a)&&!valid(&b)&&!valid(&c)&&!valid(&d));
 U n=N+57;
 for(U i=0;i<n;i++)source[i]=i*37;
 out=2;in=3;
 assert(transfer(1,n));assert(unpack(4,n));assert(!memcmp(source,decoded,n));
 cursor[3]=cursor[4]=0;payload[30]^=1;assert(!unpack(4,n));
 cursor[3]=0;memset(payload,255,sizeof(Block));assert(!unpack(4,n));
 puts("PASS: layouts, paths, multi-block round trip, corrupted and oversized records");
}
