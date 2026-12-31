// Windows C++17. Call before creating any product window or loading paid features.
// Requires KivoraAccess.exe in the application directory installed under Program Files.
#pragma once
#include <windows.h>
#include <string>
namespace kivora {
inline bool active(){
 wchar_t path[MAX_PATH]={};
 DWORD n=GetModuleFileNameW(nullptr,path,MAX_PATH);
 if(!n||n>=MAX_PATH)return false;
 std::wstring dir(path);
 auto at=dir.rfind(L'\\');
 if(at==std::wstring::npos)return false;
 dir.resize(at);
 auto exe=dir+L"\\KivoraAccess.exe";
 auto cmd=L"\""+exe+L"\" --check";
 STARTUPINFOW startup{};
 startup.cb=sizeof startup;
 PROCESS_INFORMATION proc{};
 if(!CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,FALSE,0,nullptr,dir.c_str(),&startup,&proc))return false;
 CloseHandle(proc.hThread);
 DWORD code=1;
 bool ok=WaitForSingleObject(proc.hProcess,10000)==WAIT_OBJECT_0 &&
   GetExitCodeProcess(proc.hProcess,&code) && code==0;
 CloseHandle(proc.hProcess);
 return ok;
}
}
