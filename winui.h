static void brand(int,int,int);
static void fill(int,int,int,int,U);
static void label(int,int,int,int,int,W*);
#include "retro.h"
static I dc,mono,small,soft,exitKey,minKey,choose;
static Path note;
static I largeIcon;
static void brand(int x,int y,int side){
 DrawIconEx(dc,x,y,side==32?icon:largeIcon,side,side,0,0,3);
}
static U rgb(U c){return (c>>16)|(c&0xff00)|((c&255)<<16);}
static void fill(int x,int y,int w,int h,U c){
 int rect[]={x,y,x+w,y+h};
 SetDCBrushColor(dc,rgb(c));FillRect(dc,rect,GetStockObject(18));
}
static void label(int x,int y,int w,int h,int style,W *text){
 int rect[]={x,y,x+w,y+h};
 I prev=SelectObject(dc,style==2?title:style==0?small:style==3?soft:mono);
 SetTextColor(dc,rgb(ink));SetBkMode(dc,1);
 DrawTextW(dc,text,-1,rect,0x824|(style==4?1:0)|(style==3?0x4000:0x8000));
 SelectObject(dc,prev);
}
static void refresh(){InvalidateRect(window,0,0);UpdateWindow(window);}
static void paint(I h){
 I ps[12];dc=BeginPaint(h,ps);
 scene(STUB,removeMode,!!app.exe[0],app.name,app.version,note);
 EndPaint(h,ps);
}
typedef struct {U type,id,item,action,state;I hwnd,hdc;int left,top,right,bottom;I data;} Draw;
static void drawButton(Draw *d){
 W s[64];GetWindowTextW(d->hwnd,s,64);dc=d->hdc;
 U c=d->state&4?paper:d->id==2?rose:d->id==3?sun:d->id==4?lilac:removeMode?rose:lime;
 fill(0,0,d->right,d->bottom,d->id==2||d->id==3?(removeMode?rose:STUB?aqua:lilac):paper);
 keycap(0,0,d->right,d->bottom,s,c,d->state&1,d->state&16);
}
