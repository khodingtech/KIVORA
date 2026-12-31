// Linux test adapter uses OpenSSL for P-256. Keys exist only for the test process.
#define main packageTests
#include "test.c"
#undef main
#include <openssl/ec.h>
#include <openssl/rand.h>
#include <time.h>
static EC_KEY *signer;
static I clockNow;
#define EPOCH 11644473600LL
int GetSystemTimeAsFileTime(I *p){*p=clockNow;return 0;}
int FileTimeToSystemTime(I *p,W *w){
 time_t n=*p/10000000-EPOCH;struct tm t;
 if(!gmtime_r(&n,&t))return 0;
 w[0]=t.tm_year+1900;w[1]=t.tm_mon+1;w[3]=t.tm_mday;w[4]=t.tm_hour;w[5]=t.tm_min;w[6]=t.tm_sec;return 1;
}
int SystemTimeToFileTime(W *w,I *p){
 struct tm t={.tm_year=w[0]-1900,.tm_mon=w[1]-1,.tm_mday=w[3],.tm_hour=w[4],.tm_min=w[5],.tm_sec=w[6]};
 *p=(timegm(&t)+EPOCH)*10000000;return 1;
}
int NCryptOpenStorageProvider(I*p,W*s,int f){*p=1;return 0;}
int NCryptOpenKey(I p,I*k,W*s,int a,int b){*k=(I)signer;return !signer;}
int NCryptCreatePersistedKey(I p,I*k,W*a,W*b,int c,int d){
 signer=EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);*k=(I)signer;
 return !EC_KEY_generate_key(signer);
}
int NCryptFinalizeKey(){return 0;}
int NCryptFreeObject(){return 0;}
int NCryptExportKey(I k,I a,W*b,I c,B*pub,int max,U*n,U flags){
 B *p=NULL;assert(i2o_ECPublicKey((EC_KEY*)k,&p)==65);
 memcpy(pub,"ECS1\x20\0\0\0",8);memcpy(pub+8,p+1,64);OPENSSL_free(p);*n=72;return 0;
}
int NCryptSignHash(I k,I pad,B*d,int n,B*sig,int max,U*len,int f){
 ECDSA_SIG *s=ECDSA_do_sign(d,n,(EC_KEY*)k);assert(s);
 assert(BN_bn2binpad(ECDSA_SIG_get0_r(s),sig,32)==32);
 assert(BN_bn2binpad(ECDSA_SIG_get0_s(s),sig+32,32)==32);
 *len=64;ECDSA_SIG_free(s);return 0;
}
int BCryptImportKeyPair(I a,I b,W*t,I*k,B*p,int n,int flags){
 EC_KEY *key=EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);
 B point[65]={4};memcpy(point+1,p+8,64);
 *k=(I)key;return !EC_KEY_oct2key(key,point,65,NULL);
}
int BCryptVerifySignature(I k,I p,B*d,int n,B*sig,int len,int flags){
 ECDSA_SIG *s=ECDSA_SIG_new();ECDSA_SIG_set0(s,BN_bin2bn(sig,32,0),BN_bin2bn(sig+32,32,0));
 int ok=ECDSA_do_verify(d,n,s,(EC_KEY*)k);ECDSA_SIG_free(s);return ok!=1;
}
int BCryptDestroyKey(I k){EC_KEY_free((EC_KEY*)k);return 0;}
int BCryptCloseAlgorithmProvider(){return 0;}
int BCryptGenRandom(I p,B*d,int n,int f){return RAND_bytes(d,n)!=1;}
int main(void){
 defaults();copy(app.name,L"Zenith Studio");copy(app.exe,L"Kivora.exe");copy(holder,L"Demo customer");
 W d[8]={2026,12,0,31,12,0,0};SystemTimeToFileTime(d,&clockNow);
 for(term=0;term<7;term++){
  assert(issueCard()&&signedByProduct(&card));assert(state(&card,clockNow)==1);
  if(term==3)assert(state(&card,clockNow+10000*DAY)==1);
  else{
   assert(state(&card,card.expires-1)==2&&state(&card,card.expires)==-1);
   if(term<2)assert(card.expires-clockNow==(term+1)*7*DAY);
  }
  assert(!state(&card,clockNow-1));
  certificate(&card);Ticket tmp;assert(parseCard(html,&tmp)&&signedByProduct(&tmp));
  tmp.expires+=DAY;assert(!signedByProduct(&tmp));
  tmp=card;tmp.customer[0]='X';assert(!signedByProduct(&tmp));
  assert(matchSerial(card.serial,card.serial)&&!matchSerial(L"AAAAA",card.serial));
 }
 W jan[8]={2027,1,0,31},res[8];I t;SystemTimeToFileTime(jan,&t);t=expiry(t,2);FileTimeToSystemTime(&t,res);assert(res[1]==4&&res[3]==30);
 term=2;assert(issueCard());EC_KEY *orig=signer;signer=NULL;
 assert(identity(0)&&!signedByProduct(&card));EC_KEY_free(signer);signer=orig;
 assert(identity(0)&&signedByProduct(&card));
 in=openFile(L"Kivora.exe",0);I len;GetFileSizeEx(in,&len);bytes=len;Tail tail;assert(seek(in,len-8)&&readn(in,&tail,8));stub=tail.stub;
 bundled=1;term=3;assert(!prepareAccess());term=2;assert(prepareAccess()&&policy.hasCard&&gateImage[0]=='M'&&gateImage[1]=='Z');
 assert(memcmp(&policy,gateImage+gateSize-sizeof policy,sizeof policy)==0);
 copy(root,L".");app.codec=0;app.licence=1;app.count=2;app.total=0;record(0,L"Kivora.exe",bytes,0,0);record(1,ACCESS,gateSize,0,0);
 out=(I)tmpfile();assert(writePackage());CloseHandle(in);in=out;I full;GetFileSizeEx(in,&full);bytes=full;assert(seek(in,full-sizeof app)&&readn(in,&app,sizeof app)&&verify());assert(transfer(BAD,&files[0],1)&&transfer(BAD,&files[1],1));CloseHandle(in);
 copy(card.customer,L"Sample customer");copy(card.serial,L"DEMOX-XXXXX-XXXXX-XXXXX-XXXXX");zero(card.signature,64);
 certificate(&card);assert(!signedByProduct(&card));
 FILE *file=fopen("out/Sample.html","w");for(W *p=html;*p;p++)fputc(*p,file);fclose(file);
 EC_KEY_free(signer);
 puts("PASS: seven terms, month-end, expiry, warning, serial, modified claims, wrong signing key, HTML parsing, embedded launcher and card");
}
