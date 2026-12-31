// Non-elevated launcher. No signing, key creation or private data in this executable.
#define HOST_TEST
#include "kivora.c"
static Path docs,act,cardPath,dir,message,serialInput;
static I statusLine,serialBox;
static int checking;
typedef struct {Ticket t;I latest;} Active;
static Active saved;
static int ready;
static int setupPaths(void){
 static Path parent,folder,id;
 B hash[32];CHECK(sha256buf(policy.pub,sizeof policy.pub,hash));
 copy(id,L"Kivora-");hex(id,hash,16);
 CHECK(!SHGetFolderPathW(0,28,0,0,parent)&&join(folder,parent,id));
 CreateDirectoryW(folder,0);
 CHECK(join(act,folder,L"activation.dat"));
 CHECK(!SHGetFolderPathW(0,5,0,0,parent)&&join(docs,parent,policy.name));
 CreateDirectoryW(docs,0);
 CHECK(join(cardPath,docs,L"Product.kivora.html"));
 return 1;
}
static int readActive(void){
 I f=openFile(act,0);
 if(f==BAD)return 0;
 int ok=readn(f,&saved,sizeof saved);CloseHandle(f);
 if(!ok||!signedByProduct(&saved.t)){zero(&saved,sizeof saved);return 0;}
 return 1;
}
static int persist(Ticket *t){
 Active a;zero(&a,sizeof a);
 for(U i=0;i<sizeof *t;i++)((B*)&a.t)[i]=((B*)t)[i];
 a.latest=utcNow();
 static Path tmp;copy(tmp,act);add(tmp,L".new");
 I f=CreateFileW(tmp,0x40000000u,0,0,2,128,(I)0);
 CHECK(f!=BAD);
 int ok=put(f,&a,sizeof a)&&FlushFileBuffers(f);
 CloseHandle(f);
 return ok&&MoveFileExW(tmp,act,9);
}
static int runProduct(void){
 if(checking)ExitProcess(0);
 if((I)ShellExecuteW(window,L"open",target,0,dir,1)<=32){
  MessageBoxW(window,L"Cannot start the product. Run its original setup to repair missing files.",policy.name,16);return 0;
 }
 ExitProcess(0);return 1;
}
static void showStatus(W *s){SetWindowTextW(statusLine,s);}
static int offer(Ticket *t){
 if(!signedByProduct(t)){showStatus(L"Wrong publisher, wrong product or damaged card.");return 0;}
 int st=state(t,utcNow());
 if(st<1){showStatus(st<0?L"This licence has expired. Import a renewal.":L"Invalid licence or system clock. Check your date and time.");return 0;}
 for(U i=0;i<sizeof card;i++)((B*)&card)[i]=((B*)t)[i];
 ready=1;copy(message,L"Licence for ");add(message,card.customer);add(message,L"    /    ");add(message,plan(card.mode));
 add(message,L"\r\nExpires: ");stamp(message,card.expires);showStatus(message);return 1;
}
static I handler(I h,U m,I w,I l){
 if(m==16)ExitProcess(1);
 if(m==0x138){SetBkColor(w,0xcef2ff);SetTextColor(w,0x321e25);return bg;}
 if(m==273&&!(w>>16)){
  if(w==11){
   static Path path;static Ticket candidate;path[0]=0;
   Dialog d={0};d.size=sizeof d;d.owner=h;d.filter=L"Kivora licence card\0*.html\0";d.file=path;d.capacity=250;d.flags=0x180c;
   if(GetOpenFileNameW(&d)){
    ready=0;SetWindowTextW(serialBox,L"");
    if(!readText(path)||!parseCard(dataText,&candidate))showStatus(L"Choose the original HTML licence card from your publisher.");
    else offer(&candidate);
    SetFocus(serialBox);
   }
  }else if(w==12){
   ShellExecuteW(h,L"open",docs,0,(I)0,1);
  }else if(w==1){
   GetWindowTextW(serialBox,serialInput,90);
   if(!ready)showStatus(L"Import a valid licence card before entering the serial.");
   else if(!matchSerial(serialInput,card.serial))showStatus(L"Serial does not match this card. Check all five groups.");
   else if(offer(&card)){
    if(saved.latest>utcNow()+3000000000LL){showStatus(L"Correct your system clock before continuing.");return 0;}
    certificate(&card);
    if(!writeText(cardPath,html,0)||!persist(&card))showStatus(L"Cannot save activation. Check Documents and app data permissions.");
    else runProduct();
   }
  }else if(w==2)ExitProcess(1);
  return 0;
 }
 return DefWindowProcW(h,m,w,l);
}
static int gate(void){
 static Path caption;
 int argc=0;W **argv=(W**)CommandLineToArgvW(GetCommandLineW(),&argc);
 checking=argc==2&&same(argv[1],L"--check");
 int renew=argc==2&&same(argv[1],L"--renew");
 CHECK(GetModuleFileNameW(0,self,260)<260);
 I f=openFile(self,0),n=0;
 CHECK(f!=BAD&&GetFileSizeEx(f,&n)&&n>sizeof policy&&seek(f,n-sizeof policy)&&readn(f,&policy,sizeof policy));
 CloseHandle(f);
 CHECK(policy.magic==POLICY_MAGIC&&!policy.name[63]&&!policy.publisher[79]&&!policy.exe[259]&&clean(policy.name)&&clean(policy.exe)&&!same(policy.exe,ACCESS));
 int i=LEN(self);while(i&&self[i-1]!=92)i--;CHECK(i>3);
 copy(dir,self);dir[i-1]=0;CHECK(join(target,dir,policy.exe)&&setupPaths());
 int existing=readActive();I now=utcNow();
 int st=existing?state(&saved.t,now):0;
 if(saved.latest>now+3000000000LL)st=0;
 if(st>0&&!renew){
  if(now-saved.latest>36000000000LL&&!persist(&saved.t))return 0;
  if(st==2&&!checking){
   copy(message,L"Your licence expires ");stamp(message,saved.t.expires);
   add(message,L".\nSelect Yes to import a renewal or No to continue.");
   renew=MessageBoxW(0,message,policy.name,0x134)==6;
  }
  if(!renew)return runProduct();
 }
 if(checking)ExitProcess(st<0?3:2);
 instance=GetModuleHandleW(0);bg=CreateSolidBrush(0xcef2ff);
 I wc[]={0,(I)handler,0,instance,LoadImageW(instance,1,1,32,32,0),LoadCursorW(0,32512),bg,0,(I)L"KivoraActivation13"};
 CHECK(RegisterClassW(wc));
 copy(caption,policy.name);add(caption,L"  /  Product activation");
 window=CreateWindowExW(0,L"KivoraActivation13",caption,0xca0000,(GetSystemMetrics(0)-660)/2,(GetSystemMetrics(1)-455)/2,660,455,(I)0,(I)0,instance,(I)0);
 CHECK(window);
 font=face(17,400);title=face(25,700);
 control(L"STATIC",policy.name,0x80,28,20,586,36,0,title);
 control(L"STATIC",L"Import your licence card, then paste the serial from the document.",0,28,61,585,41,0,font);
 statusLine=control(L"STATIC",st==-1?L"Licence expired. Import a new card from your publisher.":L"Waiting for a signed product licence.",0,28,109,580,54,0,font);
 serialBox=control(L"EDIT",L"",0x810080,28,172,581,38,10,face(21,600));
 SendMessageW(serialBox,197,88,0);
 control(L"BUTTON",L"Import card...",0x10000,28,234,182,45,11,font);
 control(L"BUTTON",L"Open folder",0x10000,224,234,168,45,12,font);
 control(L"BUTTON",L"Activate and open",0x10001,405,234,205,45,1,font);
 control(L"STATIC",L"Your licence document is stored here",0,28,307,570,26,0,font);
 control(L"STATIC",cardPath,0x4080,28,338,578,51,0,font);
 if((!existing||st<=0)&&!renew&&policy.hasCard&&offer(&policy.included)){
  certificate(&card);
  if(!writeText(cardPath,html,0))showStatus(L"Cannot save your licence. Check the Documents folder.");
 }
 ShowWindow(window,5);SetFocus(serialBox);
 I msg[8];while(GetMessageW(msg,0,0,0)>0){
  if((U)msg[1]==256&&msg[2]==13&&GetFocus()==serialBox){handler(window,273,1,0);continue;}
  if(!IsDialogMessageW(window,msg)){TranslateMessage(msg);DispatchMessageW(msg);}
 }
 return 0;
}
void entry(void){
 if(!gate()&&!checking)MessageBoxW(0,L"Unable to open the licence store or product. Check folder permissions.",L"Kivora",16);
 ExitProcess(1);
}
