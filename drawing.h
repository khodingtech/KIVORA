// Same layout for Win32 GDI and the documentation renderer. Colours in RGB.
enum { ink=0x251e32, paper=0xfff2ce, milk=0xfffdf3, lilac=0xbaa1ef,
       rose=0xff98b3, sun=0xffcf57, lime=0xbce478, aqua=0x62d8ce };
static void tile(int x,int y,int w,int h,U c,int shadow){
 if(shadow) fill(x+shadow,y+shadow,w,h,ink);
 fill(x,y,w,h,ink);fill(x+2,y+2,w-4,h-4,c);
}
static void folder(int x,int y,U tone){
 tile(x+4,y,26,14,sun,0);tile(x+4,y+7,54,32,sun,3);
 fill(x+6,y+6,22,5,sun);
 tile(x+10,y+12,43,22,milk,0);
 for(int i=0;i<26;i+=4) fill(x+i/4,y+18+i,55,i==24?2:4,ink);
 for(int i=2;i<24;i+=2) fill(x+i/4+2,y+18+i,51,2,tone);
}
static void floppy(int x,int y){
 tile(x,y,48,45,rose,3);tile(x+10,y,28,17,paper,0);
 fill(x+28,y+3,6,10,ink);tile(x+7,y+22,34,23,milk,0);
 fill(x+13,y+29,22,2,ink);fill(x+13,y+35,16,2,ink);
}
static void keycap(int x,int y,int w,int h,W *s,U c,int pressed,int focus){
 int d=pressed?3:0;
 tile(x+d,y+d,w-3,h-3,pressed?sun:c,3-d);
 if(focus){tile(x+d+4,y+d+4,w-11,h-11,c,0);}
 label(x+d+2,y+d+2,w-7,h-7,4,s);
}
