// Simulate Windows filesystem and registry operations inside a disposable folder.
// Shortcuts are disabled. COM and reboot scheduling are not tested on Linux.
#include <sys/stat.h>
#include <errno.h>
static char *native(W *s){
 static char result[600];int i=0;
 while(*s){result[i++]=*s==92?47:*s;s++;}
 result[i]=0;return result;
}
int GetFileAttributesW(W *s){struct stat st;if(lstat(native(s),&st))return -1;return S_ISLNK(st.st_mode)?1024:S_ISDIR(st.st_mode)?16:128;}
int GetLastError(){return errno;}
int CreateDirectoryW(W*s,I unused){return !mkdir(native(s),0700);}
int DeleteFileW(W*s){return !remove(native(s));}
int RemoveDirectoryW(W*s){return !remove(native(s));}
int MoveFileExW(W*s,W*dst,U mode){assert(mode==4);return 1;}
int GetDiskFreeSpaceExW(W*s,I *n,I x,I y){*n=100000000;return 1;}
int RegCreateKeyExW(I k,W*s,int a,I b,U c,U d,I e,I *v,U *made){*v=1;*made=1;return 0;}
int RegCloseKey(){return 0;}
int RegDeleteKeyW(){return 0;}
int RegSetValueExW(){return 0;}
int CoCreateInstance(){abort();}
int CloseDecompressor(){return 1;}
int CreateDecompressor(){abort();}
static void lifecycle(void){
 copy(root,L"out/installed");copy(target,L"out/installed\\Kivora.exe");copy(output,L"out/installed\\KivoraRemove.exe");
 assert(!normal(root,1));app.desktop=app.menu=0;app.optional=1;
 assert(install());assert(normal(target,0)&&normal(output,0));
 assert(normal(L"out/installed/out/empty",0));
 assert(!remove("out/installed/Kivora.exe"));
 assert(previous());repair=1;zero(created,sizeof created);
 assert(install());assert(normal(target,0));
 B restored[32];assert(hashFile(target,restored)&&equal(restored,files[0].digest));
 FILE *changed=fopen("out/installed/out/empty","wb");fputs("user content",changed);fclose(changed);
 FILE *extra=fopen("out/installed/notes","wb");fputs("notes",extra);fclose(extra);
 copy(self,output);I oldIn=in;U oldSize=bytes;
 in=openFile(self,0);I n;assert(GetFileSizeEx(in,&n));bytes=n;
 assert(seek(in,n-sizeof app)&&readn(in,&app,sizeof app)&&app.tail.magic==REMOVE);
 removeMode=1;assert(verify());assert(uninstall());assert(kept==1);
 assert(!normal(target,0)&&normal(L"out/installed/notes",0)&&normal(L"out/installed/out/empty",0));
 CloseHandle(in);in=oldIn;bytes=oldSize;repair=removeMode=0;
 assert(!remove("out/installed/notes"));assert(!remove("out/installed/out/empty"));assert(!remove("out/installed/out"));
 assert(DeleteFileW(output)&&RemoveDirectoryW(root));
 assert(seek(in,bytes-sizeof app)&&readn(in,&app,sizeof app)&&verify());
 app.desktop=app.menu=0;zero(created,sizeof created);
 cancelled=1;assert(!install());cancelled=0;assert(!normal(root,1));
 puts("PASS: real file extraction, restore missing executable, preserve modified and untracked files, cancel and roll back");
}
