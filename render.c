#define main integration
#include "test.c"
#undef main
#define RENDER
#include "studio.h"
typedef struct {int x,y,w,h,on,edit;Path s;} View;
static View views[100];
I CreateWindowExW(int ex,W*cls,W*t,U flags,int x,int y,int w,int h,I parent,I id,I module,I arg){
 View *v=&views[id];v->x=x;v->y=y;v->w=w;v->h=h;v->edit=same(cls,L"EDIT");copy(v->s,t);return id;
}
I SendMessageW(){return 0;}
int SetWindowTextW(I id,W*s){copy(views[id].s,s);return 1;}
int GetWindowTextW(I id,W*s,int n){copy(s,views[id].s);return 1;}
int ShowWindow(I id,int on){views[id].on=on;return 1;}
int InvalidateRect(){return 1;}
int UpdateWindow(){return 1;}
int SetFocus(){return 1;}
int EnableWindow(){return 1;}
I BeginPaint(){return 1;}
int EndPaint(){return 1;}
I GetTickCount64(){return 3500;}
int MultiByteToWideChar(){return 0;}
static void draw(int n,int p){
 printf("<g transform='translate(24 %d)'>",24+n*620);
 fill(6,6,WIDTH,HEIGHT,ink);
 showPage(p);paint(0);
 for(int i=1;i<100;i++){
  View *v=&views[i];if(!v->on)continue;
  printf("<g transform='translate(%d %d)'>",v->x,v->y);
  if(v->edit){tile(0,0,v->w,v->h,milk,0);textLine(8,2,v->w-16,v->s);}
  else{Draw d={0};d.id=d.hwnd=i;d.right=v->w;d.bottom=v->h;drawButton(&d);}
  puts("</g>");
 }
 puts("</g>");
}
int main(void){
 defaults();controlsInit();
 copy(source,L"C:\\Build\\Zenith\\Zenith.exe");selectExe(source);copy(app.name,L"Zenith Studio");copy(app.folder,app.name);
 copy(project,L"C:\\Projects\\Zenith.kiv");copy(output,L"C:\\Build\\Zenith-Setup.exe");
 licensed=1;term=2;copy(holder,L"Sample customer");copy(card.serial,L"DEMOX-XXXXX-XXXXX-XXXXX-XXXXX");copy(note,L"Signed. Expiry: 2027-03-31 12:00:00 UTC");
 fields();
 puts("<svg xmlns='http://www.w3.org/2000/svg' xmlns:xlink='http://www.w3.org/1999/xlink' width='924' height='636' viewBox='0 0 924 636'>");
 fill(0,0,924,636,0xede5fa);draw(0,LICENCES);puts("</svg>");
}
