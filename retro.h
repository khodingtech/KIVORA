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
static void scene(int setup,int remove,int ready,W *name,W *version,W *status){
 U accent=remove?rose:setup?aqua:lilac;
 tile(0,0,640,460,paper,0);tile(0,0,640,42,accent,0);
 tile(14,10,22,22,ink,0);fill(19,15,4,12,milk);
 for(int i=0;i<6;i++){fill(23+i,20-i,3,3,milk);fill(23+i,20+i,3,3,milk);}
 label(48,3,360,36,1,setup?(remove?L"Kivora / Uninstaller":L"Kivora / Setup"):L"Kivora / Builder");
 label(454,3,90,36,0,L"v0.1.1");
 folder(30,68,setup?rose:sun);
 label(116,55,500,40,2,done==2?L"Something went wrong":done?L"All done!":busy?(setup?(remove?L"Removing files":L"Installing files"):L"Building installer"):setup?(remove?L"Remove application":L"Install application"):L"Build an installer");
 label(117,94,505,26,3,setup?(remove?L"Installed files and shortcuts will be removed.":L"All users  /  Start menu + Desktop"):L"All files in the selected folder will be included.");
 label(28,137,390,24,0,L"APPLICATION");label(455,137,150,24,0,L"VERSION");
 tile(28,165,404,42,milk,3);tile(455,165,154,42,milk,3);
 if(setup){label(40,168,380,36,1,name);label(467,168,132,36,1,version);}
 tile(28,231,581,134,milk,4);tile(28,231,581,32,done==2?rose:sun,0);
 label(42,233,546,28,0,done==2?L"CHECK DETAILS":done?(setup?L"STATUS":L"OUTPUT FILE"):busy?L"FILE TRANSFER":setup?L"INSTALL LOCATION":L"SOURCE FOLDER");
 label(43,268,552,33,3,status);
 folder(46,306,lime);floppy(541,305);
 tile(127,316,392,26,paper,0);
 for(U i=0;i<24;i++){
  int active=busy&&((phase+24-i)%24<5);
  fill(132+i*16,321,14,16,done==1?lime:done==2?rose:active?0x7952c9:0xe6dcec);
 }
 label(28,385,300,24,0,L"KHODING TECHNOLOGIES");
 label(28,409,288,22,3,L"Windows x64   /   Offline");
 (void)ready;
}
static void keycap(int x,int y,int w,int h,W *s,U c,int pressed,int focus){
 int d=pressed?3:0;
 tile(x+d,y+d,w-3,h-3,pressed?sun:c,3-d);
 if(focus){tile(x+d+4,y+d+4,w-11,h-11,c,0);}
 label(x+d+2,y+d+2,w-7,h-7,4,s);
}
