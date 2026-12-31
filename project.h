// Project files use UTF-8 key=value lines. No executable expressions.
static Path recent,history,cache,logPath;
static W dataText[24000];
static void defaults(void){
 licensed=bundled=term=0;holder[0]=0;zero(&card,sizeof card);loadArt(L"");zero(&app,sizeof app);source[0]=output[0]=project[0]=root[0]=report[0]=0;
 copy(app.version,L"1.0.0");copy(app.publisher,L"Khoding Technologies");
 copy(app.welcome,L"Welcome! Review your installation settings to get started.");
 copy(exclude,L".git;.env;*.pdb;*.kiv;*.kvs;*.bak;node_modules.cache");
 app.theme=1;app.codec=5;app.menu=app.desktop=app.optional=app.brand=1;
}
static int readText(W *path){
 I f=openFile(path,0),n=0;CHECK(f!=BAD);
 int ok=GetFileSizeEx(f,&n)&&n>0&&n<72000&&readn(f,raw,n);
 CloseHandle(f);CHECK(ok);
 int count=MultiByteToWideChar(65001,8,raw,(int)n,dataText,23999);
 CHECK(count>0);dataText[count]=0;
 return LEN(dataText)==count;
}
static int writeText(W *path,W *txt,int append){
 static Path tmp;
 CHECK(LEN(path)<250);
 int n=WideCharToMultiByte(65001,0,txt,LEN(txt),raw,N,(I)0,(I)0);
 CHECK(n>0);
 copy(tmp,path);add(tmp,L".tmp");
 I f=append?CreateFileW(path,4,1,0,4,128,(I)0):openFile(tmp,1);
 CHECK(f!=BAD);
 int ok=put(f,raw,n)&&FlushFileBuffers(f);
 CloseHandle(f);
 if(append)return ok;
 if(!ok||!MoveFileExW(tmp,path,9)){DeleteFileW(tmp);return 0;}
 return 1;
}
static int ends(W *s,W *ext){return LEN(s)>=LEN(ext)&&same(s+LEN(s)-LEN(ext),ext);}
static void configPaths(void){
 static Path tmp;
 if(SHGetFolderPathW(0,28,0,0,tmp)||!join(cache,tmp,L"KivoraStudio"))return;
 CreateDirectoryW(cache,0);
 join(recent,cache,L"recent.txt");join(history,cache,L"history.txt");join(logPath,cache,L"recovery.kiv");
}
static int chooseFile(W *path,int kind,int save){
 Dialog d={0};d.size=sizeof d;d.owner=window;
 d.filter=kind==3?L"128 x 128 PNG\0*.png\0":kind==1?L"Kivora project (*.kiv;*.kvs)\0*.kiv;*.kvs\0":kind==2?L"UTF-8 text\0*.txt\0":L"Application (*.exe)\0*.exe\0";
 d.file=path;d.capacity=250;d.flags=save?0x80a:0x180c;
 d.def=kind==1?L"kiv":kind==2?L"txt":L"exe";
 return save?GetSaveFileNameW(&d):GetOpenFileNameW(&d);
}
static void remember(void){if(recent[0]&&project[0])writeText(recent,project,0);}
static int saveProject(W *path,int backup){
 static Path bak;
 CHECK(path[0]&&source[0]&&(ends(path,L".kiv")||ends(path,L".kvs"))&&LEN(path)<245);
 copy(dataText,L"KIVORA=13\r\n");
 #define SET(k,v) add(dataText,L##k L"=");add(dataText,v);add(dataText,L"\r\n")
 #define NUM(k,v) add(dataText,L##k L"=");number(dataText,v);add(dataText,L"\r\n")
 SET("source",source);SET("output",output);SET("name",app.name);SET("version",app.version);
 SET("icon",art);SET("publisher",app.publisher);SET("folder",app.folder);SET("welcome",app.welcome);SET("exclude",exclude);
 NUM("licensing",licensed);NUM("duration",term);
 NUM("theme",app.theme);NUM("compression",app.codec);NUM("desktop",app.desktop);NUM("menu",app.menu);
 NUM("extras",app.optional);NUM("brand",app.brand);NUM("accent",app.accent);
 add(dataText,L"terms=");
 W *t=dataText+LEN(dataText);
 for(W *p=app.terms;*p;p++){
  if(*p=='\r')continue;
  if(*p=='\\'||*p=='\n')*t++='\\';
  *t++=*p=='\n'?'n':*p;
 }
 *t=0;add(dataText,L"\r\n");
 if(backup&&normal(path,0)){
  copy(bak,path);add(bak,L".bak");
  if(!CopyFileW(path,bak,0))return 0;
 }
 return writeText(path,dataText,0);
}
static int parseProject(void){
 W *line=dataText;if(*line==0xfeff)line++;
 int format=0,found=0;
 while(*line){
  W *k=line;while(*line&&*line!='\r'&&*line!='\n')line++;
  if(*line){*line++=0;while(*line=='\r'||*line=='\n')line++;}
  if(!*k||*k=='#')continue;
  W *v=k;while(*v&&*v!='=')v++;CHECK(*v);*v++=0;
  if(same(k,L"KIVORA")){CHECK(same(v,L"13"));format=1;continue;}
  if(same(k,L"source")){
   CHECK(!found&&selectExe(v));copy(source,v);found=1;continue;
  }
  CHECK(found);
  #define STR(key,x) if(same(k,L##key)){CHECK(LEN(v)<sizeof(x)/2);copy(x,v);continue;}
  STR("icon",art) STR("output",output) STR("name",app.name) STR("version",app.version) STR("publisher",app.publisher)
  STR("folder",app.folder) STR("welcome",app.welcome) STR("exclude",exclude)
  if(same(k,L"terms")){
   U n=0;
   for(;*v;v++){
    CHECK(n<2046);
    if(*v=='\\'){v++;CHECK(*v=='\\'||*v=='n');if(*v=='n'){app.terms[n++]='\r';app.terms[n++]='\n';continue;}}
    app.terms[n++]=*v;
   }
   app.terms[n]=0;continue;
  }
  U n=0;CHECK(*v);for(;*v;v++){CHECK(*v>='0'&&*v<='9'&&n<=1677721);n=n*10+*v-'0';}
  #define OPT(key,x,max) if(same(k,L##key)){CHECK(n<=max);x=n;continue;}
  OPT("licensing",licensed,1) OPT("duration",term,6)
  OPT("theme",app.theme,6) OPT("compression",app.codec,5) OPT("desktop",app.desktop,1)
  OPT("menu",app.menu,1) OPT("extras",app.optional,1) OPT("brand",app.brand,1) OPT("accent",app.accent,16777215)
  return 0;
 }
 if(!app.folder[0])copy(app.folder,app.name);
 return format&&found&&LEN(output)>4&&LEN(output)<250&&output[1]==':'&&output[2]=='\\'&&ends(output,L".exe")&&
  (!app.codec||app.codec==4||app.codec==5);
}
static int loadProject(W *path){
 static Path saved;
 CHECK(LEN(path)<250&&readText(path));
 copy(saved,path);defaults();
 if(!parseProject()||!loadArt(art)){defaults();return 0;}
 copy(project,saved);return 1;
}
static void logResult(int ok){
 static W line[1800];W dt[8];
 GetLocalTime(dt);*line=0;number(line,dt[0]);add(line,L"-");number(line,dt[1]);add(line,L"-");number(line,dt[3]);
 add(line,L"  ");number(line,dt[4]);add(line,L":");number(line,dt[5]);add(line,ok?L"   OK   ":L"   STOP   ");
 add(line,app.name);add(line,L"  ");add(line,app.version);add(line,L"  |  ");add(line,report);add(line,L"  |  ");
 add(line,ok?output:note);add(line,L"\r\n");
 if(history[0])writeText(history,line,1);
}
