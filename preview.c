#include <stdlib.h>
// Documentation backend. Render the same painting calls without Windows.
#include <stdio.h>
#include <wchar.h>
typedef unsigned U;
typedef wchar_t W;
static void brand(int x,int y,int size){
 printf("<image x='%d' y='%d' width='%d' height='%d' xlink:href='data:image/png;base64,",x,y,size,size);
 FILE *f=fopen("out/icon.b64","r");
 if(!f)exit(1);
 int c;
 while((c=fgetc(f))!=EOF)putchar(c);
 fclose(f);
 puts("'/>");
}
static U busy,phase=14,done;
static void fill(int x,int y,int w,int h,U color){
 printf("<rect x='%d' y='%d' width='%d' height='%d' fill='#%06x'/>\n",x,y,w,h,color);
}
static void label(int x,int y,int w,int h,int style,W *text){
 int size[]={14,17,29,16,17};
 printf("<text x='%d' y='%d' text-anchor='%s' font-size='%d' font-weight='%d' font-family='%s' fill='#251e32'>%ls</text>\n",
 x+(style==4?w/2:0),y+h/2+size[style]/3,style==4?"middle":"start",size[style],style==3?400:700,
 style==2||style==3?"Liberation Sans":"DejaVu Sans Mono",text);
}
#include "retro.h"
int main(void){
 puts("<svg xmlns:xlink='http://www.w3.org/1999/xlink' xmlns='http://www.w3.org/2000/svg' width='704' height='1012' viewBox='0 0 704 1012'>");
 fill(0,0,704,1012,0xe6ddff);
 for(int i=0;i<2;i++){
  printf("<g transform='translate(29 %d)'>\n",28+i*492);
  fill(6,6,640,460,ink);busy=i;
  scene(i,0,1,L"Zenith Studio",L"1.0.0",i?L"Installing files...":L"C:\\Build\\Zenith\\");
  if(!i){
   label(40,168,380,36,3,L"Zenith Studio");label(467,168,132,36,3,L"1.0.0");
   keycap(313,388,105,47,L"Change",lilac,0,0);
  }
  keycap(434,388,178,47,i?L"Working...":L"Build installer",i?paper:lime,0,0);
  keycap(551,6,34,30,L"-",sun,0,0);keycap(594,6,34,30,L"X",rose,0,0);
  puts("</g>");
 }
 puts("</svg>");
}
