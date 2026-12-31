// Kivora offline licence v1. The signing key never leaves the Windows key store.
#define DAY 864000000000LL
#define ACCESS L"KivoraAccess.exe"
#define POLICY_MAGIC 0x314c564b
typedef struct {
 I issued,expires;
 U mode,format;
 W customer[64],serial[30];
 B signature[64];
} Ticket;
typedef struct {
 W name[64],publisher[80],exe[260];
 B pub[72];
 Ticket included;
 U hasCard,magic;
} Policy;
static Policy policy;
static Ticket card;
static U term,bundled,licensed;
static W holder[64];
static int sha256buf(void *data,U n,B *digest){
 I h=newHash();CHECK(h);
 int ok=!BCryptHashData(h,data,n,0);
 return finishHash(h,digest)&&ok;
}
static W *plan(U m){
 switch(m){case 0:return L"7-day trial";case 1:return L"14-day trial";case 2:return L"3 months";case 3:return L"Perpetual";
 case 4:return L"30 days";case 5:return L"6 months";default:return L"12 months";}
}
static I utcNow(void){I t;GetSystemTimeAsFileTime(&t);return t;}
static U daysIn(U y,U m){
 if(m==2)return 28+(!(y%4)&&(y%100||!(y%400)));
 return (m==4||m==6||m==9||m==11)?30:31;
}
static I expiry(I now,U mode){
 if(mode==3)return 0;
 if(mode==0||mode==1||mode==4)return now+DAY*(mode==4?30:mode==0?7:14);
 W d[8];I t;
 if(!FileTimeToSystemTime(&now,d))return -1;
 U m=d[1]-1+(mode==2?3:mode==5?6:12);
 d[0]+=m/12;d[1]=m%12+1;
 if(d[3]>daysIn(d[0],d[1]))d[3]=daysIn(d[0],d[1]);
 return SystemTimeToFileTime(d,&t)?t:-1;
}
static int state(Ticket *t,I now){
 if(t->format!=POLICY_MAGIC||t->mode>6||t->issued<=0||t->issued>now||t->customer[63]||t->serial[29]||LEN(t->serial)!=29)return 0;
 if((t->mode==3)!=(t->expires==0))return 0;
 if(!t->expires)return 1;
 if(now>=t->expires)return -1;
 return t->expires-now<=DAY*3?2:1;
}
static int matchSerial(W *input,W *expected){
 int n=0;
 for(;*input;input++){
  W c=*input;
  if(c==' '||c=='-')continue;
  if(c>='a'&&c<='z')c-=32;
  if(n>=29)return 0;
  if(expected[n]=='-')n++;
  if(c!=expected[n++])return 0;
 }
 return n==29;
}
static int signedByProduct(Ticket *t){
 I alg=0,k=0;B digest[32];
 CHECK(sha256buf(t,__builtin_offsetof(Ticket,signature),digest));
 CHECK(!BCryptOpenAlgorithmProvider(&alg,L"ECDSA_P256",0,0));
 int ok=!BCryptImportKeyPair(alg,0,L"ECCPUBLICBLOB",&k,policy.pub,72,0)&&
    !BCryptVerifySignature(k,0,digest,32,t->signature,64,0);
 if(k)BCryptDestroyKey(k);
 BCryptCloseAlgorithmProvider(alg,0);return ok;
}
static W digits16[]=L"0123456789ABCDEF";
static void hex(W *s,B *b,U n){
 s+=LEN(s);for(U i=0;i<n;i++){*s++=digits16[b[i]>>4];*s++=digits16[b[i]&15];}*s=0;
}
static int unhex(W *s,B *b,U n){
 for(U i=0;i<n*2;i++){
  W c=s[i];int d=c>='0'&&c<='9'?c-'0':c>='A'&&c<='F'?c-'A'+10:-1;
  if(d<0)return 0;
  if(!(i%2))b[i/2]=d<<4;else b[i/2]|=d;
 }
 return 1;
}
static void stamp(W *s,I t){
 if(!t){add(s,L"No expiry");return;}
 W d[8];if(!FileTimeToSystemTime(&t,d))return;
 number(s,d[0]);for(int i=1;i<=6;i++){
  if(i==2)continue;
  add(s,i<4?L"-":i==4?L" ":L":");
  if(d[i]<10)add(s,L"0");
  number(s,d[i]);
 }
 add(s,L" UTC");
}
static W html[26000];
static void escaped(W *s){
 for(;*s;s++){
  if(*s=='&')add(html,L"&amp;");else if(*s=='<')add(html,L"&lt;");
  else if(*s=='>')add(html,L"&gt;");else{int p=LEN(html);html[p]=*s;html[p+1]=0;}
 }
}
static void certificate(Ticket *t){
 copy(html,L"<!doctype html><!--KIVORA1:");hex(html,(B*)t,sizeof *t);
 add(html,L"--><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'><title>Product licence</title>"
 L"<style>*{box-sizing:border-box}body{margin:0;background:#ece5ff;color:#241d33;font:16px Arial;padding:4vw}main{margin:auto;max-width:740px;background:#fff3cf;border:3px solid;box-shadow:7px 7px #251e32;overflow-wrap:anywhere}header,footer{display:flex;align-items:center;justify-content:space-between;padding:17px 5%;background:#baa1ef;font:bold 14px monospace;letter-spacing:1px}header{border-bottom:3px solid}footer{border-top:3px solid;background:#62d8ce;font-size:12px}article{padding:5%}h1{font-size:clamp(30px,7vw,55px);margin:10px 0 24px;letter-spacing:-1px}small{font:bold 13px monospace;letter-spacing:1px}section{padding:5%;background:#fffdf3;border:2px solid;box-shadow:4px 4px #251e32}strong{display:block;margin-top:14px;font:bold clamp(14px,3.5vw,28px) monospace;user-select:all}dl{display:grid;grid-template-columns:1fr 2fr;line-height:1.4}dt,dd{margin:0;padding:12px 0;border-bottom:1px solid #b9ac92}dd{font-weight:bold}p{line-height:1.55;font-size:15px}b{background:#ffcf57;border:2px solid;padding:4px 9px}svg{display:block;margin:0 0 14px}@media print{body{background:white;padding:0}main{box-shadow:none}*{print-color-adjust:exact}}</style>"
 L"<main><header>KIVORA / LICENCE CENTRE <b>OFFLINE</b></header><article>"
 L"<svg width='90' height='72' viewBox='0 0 90 72'><g stroke='#251e32' stroke-width='3' stroke-linejoin='round'><path fill='#baa1ef' d='M10 12H74V59H10Z'/><path fill='#ffcf57' d='M3 21V9H31L40 20H78V62H4Z'/><circle fill='#62d8ce' cx='60' cy='41' r='13'/><path fill='#fff3cf' d='M61 37a3 3 0 1 1 0 1Z'/><path d='M50 48L33 64M40 58L34 52M46 53L40 47' fill='none' stroke-width='5'/></g></svg><small>");
 escaped(policy.publisher);add(html,L"</small><h1>");escaped(policy.name);
 add(html,L"</h1><section><small>PRODUCT SERIAL NUMBER</small><strong>");escaped(t->serial);
 add(html,L"</strong></section><dl><dt>Licensed to</dt><dd>");escaped(t->customer);
 add(html,L"</dd><dt>Access</dt><dd>");escaped(plan(t->mode));
 add(html,L"</dd><dt>Issued</dt><dd>");stamp(html,t->issued);add(html,L"</dd><dt>Expires</dt><dd>");stamp(html,t->expires);
 add(html,L"</dd></dl><p>Open the application shortcut. Select this original HTML file if prompted, then paste the serial number above. Keep this document private. Contact the publisher to renew.</p></article><footer>KHODING TECHNOLOGIES <span>PRODUCT LICENCE / 01</span></footer></main>");
}
static int parseCard(W *s,Ticket *t){
 W *mark=L"<!doctype html><!--KIVORA1:";
 U n=LEN(mark);
 if((U)LEN(s)<n+2*sizeof(*t)+3)return 0;
 for(U i=0;i<n;i++)if(s[i]!=mark[i])return 0;
 return unhex(s+n,(B*)t,sizeof *t)&&s[n+sizeof(*t)*2]=='-';
}
static int identity(int issue){
 B id[32];static W name[160];name[0]=0;
 CHECK(clean(app.name)&&clean(app.publisher)&&clean(app.exe));
 copy(name,app.publisher);add(name,L"|");add(name,app.name);
 CHECK(sha256buf(name,LEN(name)*2,id));
 copy(name,L"Kivora-");hex(name,id,32);
 zero(&policy,sizeof policy);policy.magic=POLICY_MAGIC;
 copy(policy.name,app.name);copy(policy.publisher,app.publisher);copy(policy.exe,app.exe);
 I provider=0,k=0;U len=0;
 CHECK(!NCryptOpenStorageProvider(&provider,L"Microsoft Software Key Storage Provider",0));
 int ok=!NCryptOpenKey(provider,&k,name,0,0);
 if(!ok)ok=!NCryptCreatePersistedKey(provider,&k,L"ECDSA_P256",name,0,0)&&!NCryptFinalizeKey(k,0);
 if(ok)ok=!NCryptExportKey(k,0,L"ECCPUBLICBLOB",0,policy.pub,72,&len,0)&&len==72;
 if(ok&&issue){
  B digest[32];
  ok=sha256buf(&card,__builtin_offsetof(Ticket,signature),digest)&&!NCryptSignHash(k,0,digest,32,card.signature,64,&len,0)&&len==64;
 }
 if(k)NCryptFreeObject(k);
 NCryptFreeObject(provider);
 return ok;
}
static int issueCard(void){
 static W chars[]=L"ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
 B random[25];CHECK(holder[0]&&!BCryptGenRandom(0,random,25,2));
 zero(&card,sizeof card);card.issued=utcNow();card.mode=term;card.format=POLICY_MAGIC;
 card.expires=expiry(card.issued,term);CHECK(card.expires>=0);
 copy(card.customer,holder);
 int j=0;for(int i=0;i<25;i++){if(i&&i%5==0)card.serial[j++]='-';card.serial[j++]=chars[random[i]&31];}
 return identity(1)&&signedByProduct(&card);
}
static B gateImage[N];
static U gateSize;
static int prepareAccess(void){
 U size=0;
 CHECK(identity(0));
 if(bundled){
  CHECK(same(holder,card.customer)&&term==card.mode&&signedByProduct(&card)&&state(&card,utcNow())>0);
  policy.hasCard=1;
  for(U i=0;i<sizeof card;i++)((B*)&policy.included)[i]=((B*)&card)[i];
 }
 CHECK(bytes>stub+16&&seek(in,bytes-stub-16)&&readn(in,&size,4)&&size>1024&&size<N-sizeof policy&&bytes>stub+16+size);
 CHECK(seek(in,bytes-stub-16-size)&&readn(in,gateImage,size));
 for(U j=0;j<sizeof policy;j++)gateImage[size+j]=((B*)&policy)[j];
 gateSize=size+sizeof policy;
 return 1;
}
static int writeAccess(Record *r){
 Block b={gateSize,0,checksum(gateImage,gateSize)};
 r->stored=gateSize+sizeof b;
 CHECK(sha256buf(gateImage,gateSize,r->digest)&&put(out,&b,sizeof b)&&put(out,gateImage,gateSize));
 processed+=gateSize;return 1;
}
