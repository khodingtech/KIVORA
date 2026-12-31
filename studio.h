static int preview;
static void brand(int,int,int);
static void fill(int,int,int,int,U);
static void label(int,int,int,int,int,W*);
#include "drawing.h"
static I dc,mono,small,soft;
static I largeIcon;
#ifndef RENDER
static void brand(int x,int y,int side){
 DrawIconEx(dc,x,y,customIcon&&(preview||(side==34&&y>100))?customIcon:side<=34?icon:largeIcon,side,side,(I)0,(I)0,3);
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
#else
#include "svg.h"
#endif
#define WIDTH 876
#define HEIGHT 588
enum {PROJECT,FILES,DESIGN,OPTIONS,REPORT,LICENCES,WELCOME,TERMS,DESTINATION,REVIEW,WORK,FINISH};
static I controls[100];
static int group[100],page,accepted;
static U lastTick;
static Path detail;
static W *tabName(int p){
 switch(p){
 case LICENCES:return L"Licences";case PROJECT:return L"Project";case FILES:return L"Files";case DESIGN:return L"Designer";
 case OPTIONS:return L"Options";case REPORT:return L"Build log";case TERMS:return L"Licence";
 case DESTINATION:return L"Preferences";case REVIEW:return L"Review";case WORK:return L"Progress";
 case FINISH:return L"Result";default:return L"Welcome";
 }
}
static W *themeName(U i){
 switch(i){
 case 0:return L"Classic";case 1:return L"Retro";case 2:return L"Modern";case 3:return L"Fluent";
 case 4:return L"Arcade";case 5:return L"Corporate";default:return L"Custom";
 }
}
static U themeColor(void){
 switch(app.theme){
 case 0:return 0xc7c9cd;case 2:return 0x99daca;case 3:return 0x9dcfff;case 4:return 0xff9ee0;
 case 5:return 0xb4c3da;case 6:return app.accent?app.accent:sun;default:return page>=WELCOME?aqua:lilac;
 }
}
static W *codecName(void){return app.codec==5?L"Adaptive LZMS":app.codec==4?L"Fast XPRESS Huff":L"Store only";}
static void refresh(void){InvalidateRect(window,0,0);UpdateWindow(window);}
static void button(int id,int p,W *s,int x,int y,int w,int ht){
 controls[id]=control(L"BUTTON",s,0x1000b,x,y,w,ht,id,font);group[id]=p;
}
static void edit(int id,int p,int x,int y,int w,int h,U limit,U flags){
 controls[id]=control(L"EDIT",L"",0x810000|(h>42?0x200044:0x80)|flags,x,y,w,h,id,soft);
 SendMessageW(controls[id],197,limit,0);group[id]=p;
}
static void set(int id,W *s){SetWindowTextW(controls[id],s);}
static void get(int id,W *s,int n){GetWindowTextW(controls[id],s,n);}
static void fields(void){
 set(63,holder);set(30,app.name);set(31,app.version);set(32,app.publisher);set(33,output);
 set(34,exclude);set(35,app.welcome);set(36,app.folder);set(37,app.terms);
}
static void collect(void){
 if(STUB||page>=WELCOME)return;
 get(63,holder,64);get(30,app.name,64);get(31,app.version,32);get(32,app.publisher,80);get(33,output,250);
 get(34,exclude,260);get(35,app.welcome,160);get(36,app.folder,64);get(37,app.terms,2048);
 if(!app.folder[0]){copy(app.folder,app.name);set(36,app.folder);}
}
static void controlsInit(void){
 button(2,-1,L"X",824,9,39,33);button(3,-1,L"-",775,9,39,33);
 button(1,-1,L"Build",653,520,191,45);button(4,-1,L"Back",485,520,151,45);
 if(!STUB){
  for(int j=0;j<6;j++)button(10+j,-2,tabName(j),21,87+j*50,158,42);
  button(25,-2,L"Preview",21,399,158,43);
  button(16,-2,L"Save project",21,454,158,43);
  button(17,PROJECT,L"New",225,122,94,41);button(18,PROJECT,L"Open",329,122,94,41);
  button(19,PROJECT,L"Save as",433,122,125,41);button(20,PROJECT,L"Recent",568,122,120,41);button(21,PROJECT,L"Recover",698,122,136,41);
  edit(30,PROJECT,227,213,387,33,63,0);edit(31,PROJECT,637,213,197,33,31,0);
  edit(32,PROJECT,227,292,607,33,79,0);
  edit(33,PROJECT,227,374,470,33,249,0);button(22,PROJECT,L"Save to...",707,369,127,42);
  button(23,-2,L"Choose EXE",226,520,183,45);
  edit(34,FILES,226,193,609,33,259,0);edit(38,FILES,226,283,609,192,640000,0x800);
  button(24,FILES,L"Rescan",693,233,142,40);
  for(int i=0;i<7;i++)button(40+i,DESIGN,themeName(i),225+i%4*156,155+i/4*51,145,41);
  button(47,DESIGN,L"Accent",693,206,145,41);
  edit(35,DESIGN,226,302,609,33,159,0);
  button(60,DESIGN,L"PNG logo",526,422,308,45);
  button(48,DESIGN,L"",226,422,280,45);
  edit(36,OPTIONS,226,149,338,33,63,0);
  button(49,OPTIONS,L"",582,142,252,45);
  button(50,OPTIONS,L"",226,206,192,44);button(51,OPTIONS,L"",432,206,192,44);button(52,OPTIONS,L"",638,206,196,44);
  edit(37,OPTIONS,226,302,608,158,2047,0x1000);
  button(61,LICENCES,L"",226,122,285,42);
  button(62,LICENCES,L"",528,122,306,42);
  edit(63,LICENCES,226,204,608,34,63,0);
  button(64,LICENCES,L"Issue licence...",226,259,288,43);
  button(65,LICENCES,L"",528,259,306,43);
  edit(66,LICENCES,226,342,608,34,40,0x800);
  button(67,LICENCES,L"Load existing card",226,394,288,40);
  button(68,LICENCES,L"Open guide",528,394,306,40);
  edit(39,REPORT,226,132,610,338,24000,0x800);
 }
 edit(53,TERMS,50,144,774,264,2047,0x800);
 button(54,TERMS,L"",50,423,369,47);
 button(55,DESTINATION,L"",51,283,225,48);button(56,DESTINATION,L"",300,283,225,48);
 button(57,DESTINATION,L"",549,283,263,48);
 button(58,WORK,L"Pause",485,520,151,45);
 button(59,-3,L"Exit preview",36,520,196,45);
 primary=controls[1];
}
static void toggles(void){
 if(!STUB){
  set(61,licensed?L"[x] Licensed product":L"[ ] Licensed product");
  set(62,plan(term));set(65,bundled?L"[x] Include this card":L"[ ] Include this card");
  set(66,card.serial[0]?card.serial:L"No serial issued yet");
  set(60,artSize?L"Reset app logo":L"Load 128 x 128 PNG");
  set(48,app.brand?L"[x] Show Kivora credit":L"[ ] Show Kivora credit");set(49,codecName());
  set(50,app.desktop?L"[x] Desktop":L"[ ] Desktop");set(51,app.menu?L"[x] Start menu":L"[ ] Start menu");
  set(52,app.optional?L"[x] Extras":L"[ ] Extras");
 }
 set(54,accepted?L"[x] I accept these terms":L"[ ] I accept these terms");
 set(55,app.desktop?L"[x] Desktop":L"[ ] Desktop");set(56,app.menu?L"[x] Start menu":L"[ ] Start menu");
 set(57,app.optional?L"[x] Extras folder":L"[ ] Extras folder");
}
static void showPage(int p){
 page=p;toggles();
 if(p==TERMS)set(53,app.terms);
 if(p==REPORT)set(39,readText(history)?dataText:L"No recent build log available. See %LOCALAPPDATA%\\KivoraStudio.");
 set(1,p<WELCOME?L"Build installer":p==FINISH?(STUB?L"Close":L"Back to Studio"):p==WORK?L"Cancel":p==REVIEW?(preview?L"End preview":removeMode?L"Uninstall":repair?L"Repair":L"Install"):L"Next >");
 set(4,p<WELCOME?L"Quick scan":L"< Back");
 for(int i=1;i<100;i++)if(controls[i]){
  int on=group[i]==p||group[i]==-1||(group[i]==-2&&p<WELCOME)||(group[i]==-3&&preview&&p>=WELCOME);
  if(i==4&&(p==WELCOME||p==WORK||p==FINISH||(removeMode&&p==REVIEW)))on=0;
  if(i==57&&!extraFiles)on=0;
  if((i==1||i==58)&&removeMode&&p==WORK)on=0;
  if(i==58)set(58,L"Pause");
  ShowWindow(controls[i],on?5:0);
  InvalidateRect(controls[i],0,1);
 }
 EnableWindow(primary,p!=TERMS||accepted);
 SetFocus(p==TERMS?controls[54]:primary);refresh();
}
static void textLine(int x,int y,int w,W *s){label(x,y,w,27,3,s);}
static void paint(I h){
 I ps[12];dc=BeginPaint(h,ps);
 U accent=removeMode?rose:themeColor();
 tile(0,0,WIDTH,HEIGHT,paper,0);tile(0,0,WIDTH,51,accent,0);
 brand(12,8,34);
 label(56,5,535,40,1,page<WELCOME?L"Kivora Studio  /  Installer builder":preview?L"Kivora Studio  /  Preview":removeMode?L"Kivora  /  Remove":L"Kivora  /  Setup");
 label(665,6,96,39,0,L"v0.1.3");
 if(page<WELCOME){
  fill(195,51,2,535,ink);
  label(23,61,157,26,0,L"WORKSPACE");
  label(23,525,161,32,0,L"KHODING TECH");
  label(225,66,280,43,2,tabName(page));
  textLine(514,74,320,project[0]?project:L"Unsaved project");
  if(page==PROJECT){
   textLine(226,181,390,L"Application name");textLine(637,181,195,L"Version");
   textLine(226,260,600,L"Publisher");textLine(226,342,600,L"Installer output (.exe)");
   tile(226,425,609,45,milk,3);textLine(238,434,580,source[0]?source:L"Drop a main EXE or project here, or click Choose EXE.");
  }else if(page==LICENCES){
   textLine(226,173,607,L"Customer name or account reference");
   textLine(226,310,607,L"Last serial   /   Signed for this product");
   textLine(226,442,608,bundled?L"Personalised installer. Give this build to one customer only.":L"Deliver the HTML card separately. Timed access starts at issue.");
  }else if(page==FILES){
   textLine(225,116,608,root[0]?root:L"Choose your release folder by selecting its main EXE.");
   textLine(225,159,606,L"Skip names or suffixes, separated by semicolons");
   textLine(225,239,459,L"Package contents   /   Extras is an optional folder");
  }else if(page==DESIGN){
   textLine(225,112,605,L"Colour preset");textLine(225,261,600,L"Welcome message");
   tile(226,352,608,51,accent,3);brand(234,361,32);label(278,359,527,36,1,app.name[0]?app.name:L"Application setup");
  }else if(page==OPTIONS){
   textLine(226,115,351,L"Folder inside Program Files");textLine(582,115,249,L"Compression");
   textLine(226,266,609,L"Optional licence text   /   Leave empty to skip acceptance");
  }
  label(226,480,614,30,0,note);
 }else{
  brand(45,64,66);label(126,66,689,39,2,page==WORK?(paused?L"Paused":STUB?(removeMode?L"Removing files":L"Installing files"):L"Building installer"):page==FINISH?(done==1?L"All done!":cancelled?L"Cancelled":L"Action needed"):page==WELCOME?app.name:tabName(page));
  textLine(128,104,692,app.publisher);
  if(page==WELCOME){
   tile(50,172,771,186,milk,4);
   textLine(76,203,715,app.welcome);
   label(76,254,690,41,1,repair?L"Repair missing files":L"Setup for all users");
   textLine(76,305,703,app.version);
  }else if(page==DESTINATION||page==REVIEW){
   tile(50,168,765,86,milk,4);
   label(67,178,714,26,0,removeMode?L"REMOVE FROM":L"DESTINATION  /  ALL USERS");
   if(preview){copy(detail,L"%ProgramFiles%\\");add(detail,app.folder);}
   textLine(67,211,715,preview?detail:root);
   if(page==REVIEW){
    detail[0]=0;number(detail,app.count);add(detail,L" entries    /    ");sizeText(detail,app.total);
    add(detail,app.desktop?L"    /    Desktop":L"");add(detail,app.menu?L"    /    Start menu":L"");
    if(extraFiles&&app.optional)add(detail,L"    /    Extras");
    textLine(53,281,744,detail);
    textLine(53,337,748,removeMode?L"Modified files are kept. Restart to finish removing the uninstaller.":repair?L"Only missing files will be restored. Existing files are preserved.":L"Review these settings before continuing.");
   }else textLine(51,357,759,L"Choose which shortcuts and optional files to install.");
  }else if(page==WORK||page==FINISH){
   U pct=done==1?100:app.total?(U)(processed*100/app.total):0;if(pct>99&&done!=1)pct=99;
   textLine(52,175,756,page==FINISH?note:current);
   folder(52,244,lime);floppy(756,242);tile(142,249,586,37,milk,2);
   for(U i=0;i<32;i++)fill(147+i*18,254,15,27,i*100<pct*32?(done==2?rose:done?lime:accent):0xe6dcec);
   detail[0]=0;number(detail,pct);add(detail,L"%    ");sizeText(detail,processed);add(detail,L" / ");sizeText(detail,app.total);
   I delta=GetTickCount64()-started;
   if(delta>0&&processed>0&&!done){
    add(detail,L"     ");sizeText(detail,processed*1000/delta);add(detail,L"/s    ETA ");
    number(detail,(app.total-processed)*delta/processed/1000);add(detail,L" s");
   }
   label(52,319,760,39,1,detail);textLine(52,387,754,report);
  }
  if(app.brand)label(48,463,500,26,0,L"KIVORA   /   KHODING TECHNOLOGIES");
 }
 EndPaint(h,ps);
}
typedef struct {U type,id,item,action,state;I hwnd,hdc;int left,top,right,bottom;I data;} Draw;
static void drawButton(Draw *d){
 W s[64];GetWindowTextW(d->hwnd,s,64);dc=d->hdc;
 U id=d->id,c=id==2?rose:id==3?sun:id==1?(page==WORK||removeMode?rose:lime):id==(U)page+10?lilac:id>=40&&id<=46?(id==40+app.theme?lime:milk):id==25?aqua:id==23?sun:milk;
 fill(0,0,d->right,d->bottom,id==2||id==3?(removeMode?rose:themeColor()):paper);
 keycap(0,0,d->right,d->bottom,s,d->state&4?paper:c,d->state&1,d->state&16);
}
