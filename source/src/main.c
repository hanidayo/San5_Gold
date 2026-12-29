// winmm.dll 자리로 들어와 진짜 winmm 으로 모두 넘기고, 게임의 세 입구(마우스 위치·메시지·커서)만 이어 붙인다
#include "pad.h"
#include "fwd_names.h"
extern FARPROC fwdPtr[];HMODULE selfMod;char gameDir[MAX_PATH];int cfgSwap,cfgUpdate=1,cfgIcons=1,cfgSpeed=100,cfgRumble=100;static int cfgOn=1;
#define STR2(x) #x
#define STR(x) STR2(x)
__declspec(dllexport) const char SAM5Pad_Mark[]="SAM5PADBUILD=" STR(BUILD) ";VERSION=" VERSION ";"; // 업데이트가 새 파일을 확인하는 표시
void say(const char*f,...){static int first=1;char p[MAX_PATH+20],b[600];wsprintfA(p,"%s\\SAM5Pad.log",gameDir);va_list a;va_start(a,f);vsnprintf(b,sizeof b,f,a);va_end(a);HANDLE h=CreateFileA(p,first?GENERIC_WRITE:FILE_APPEND_DATA,3,0,first?CREATE_ALWAYS:OPEN_ALWAYS,0,0);first=0;if(h==INVALID_HANDLE_VALUE)return;SYSTEMTIME s;GetLocalTime(&s);char l[700];int n=snprintf(l,sizeof l,"%02d:%02d:%02d %s\r\n",s.wHour,s.wMinute,s.wSecond,b);DWORD w;WriteFile(h,l,n>699?699:n,&w,0);CloseHandle(h);}
static BOOL(WINAPI*oGet)(POINT*);static BOOL(WINAPI*oPeek)(MSG*,HWND,UINT,UINT,UINT);static HCURSOR(WINAPI*oCur)(HCURSOR);static DWORD mainTid;
static Mod mod={coreTick,coreCursor,coreHideCursor,modStop};
#ifdef DEV
static Mod next;static volatile LONG have;
static void tick(void){static int in;if(in)return;in=1;if(have){mod.stop();mod=next;have=0;}mod.tick();in=0;}
static LONG CALLBACK veh(EXCEPTION_POINTERS*e){static int c;EXCEPTION_RECORD*r=e->ExceptionRecord;if(r->ExceptionCode<0xC0000000u||c>40)return 0;MEMORY_BASIC_INFORMATION b;char n[MAX_PATH]="?";if(VirtualQuery(r->ExceptionAddress,&b,sizeof b)&&b.AllocationBase)GetModuleFileNameA(b.AllocationBase,n,MAX_PATH);char*s=strrchr(n,'\\');s=s?s+1:n;if(!lstrcmpiA(s,"KERNELBASE.dll")||!lstrcmpiA(s,"kernel32.dll")||!lstrcmpiA(s,"ntdll.dll")){if(r->ExceptionCode==0xC0000005)return 0;}c++;DWORD*sp=(DWORD*)e->ContextRecord->Esp;say("오류 %08lx %s+%lx (%lx) ecx %lx eax %lx esi %lx 스택 %lx %lx %lx %lx %lx %lx %lx %lx",r->ExceptionCode,s,(DWORD)r->ExceptionAddress-(DWORD)b.AllocationBase,r->NumberParameters>1?(DWORD)r->ExceptionInformation[1]:0,e->ContextRecord->Ecx,e->ContextRecord->Eax,e->ContextRecord->Esi,sp[0],sp[1],sp[2],sp[3],sp[4],sp[5],sp[6],sp[7]);return 0;}
static DWORD WINAPI devHost(void*x){(void)x;AddVectoredExceptionHandler(1,veh);char f[MAX_PATH+40],was[80]="",b[80];for(;;Sleep(150)){wsprintfA(f,"%s\\SAM5PadDev\\cur.txt",gameDir);HANDLE h=CreateFileA(f,GENERIC_READ,7,0,OPEN_EXISTING,0,0);if(h==INVALID_HANDLE_VALUE)continue;DWORD n=0;ReadFile(h,b,79,&n,0);CloseHandle(h);b[n]=0;for(char*q=b;*q;q++)if(*q<33)*q=0;if(!*b||!strcmp(b,was)||have)continue;lstrcpyA(was,b);wsprintfA(f,"%s\\SAM5PadDev\\%s",gameDir,b);HMODULE m=LoadLibraryA(f);void(*g)(Mod*,const char*)=m?(void*)GetProcAddress(m,"modInit"):0;say("모듈 %s %s",b,g?"불러옴":"실패");if(g){g(&next,gameDir);InterlockedExchange(&have,1);}}return 0;}
#else
#define tick() mod.tick()
#endif
static BOOL WINAPI nGet(POINT*p){if(GetCurrentThreadId()==mainTid)tick();return mod.cursor(p,oGet);}
static BOOL WINAPI nPeek(MSG*m,HWND h,UINT a,UINT b,UINT r){if(GetCurrentThreadId()==mainTid)tick();BOOL k=oPeek(m,h,a,b,r);if(k&&(r&PM_REMOVE)&&(m->message==WM_MOUSEMOVE||m->message==WM_MOUSELEAVE)){if((DWORD)m->wParam==OURS)m->wParam=0;else if(mod.hide())m->message=WM_NULL;}return k;} // 패드 중에는 숨은 마우스의 오버 효과를 막음
static HCURSOR WINAPI nCur(HCURSOR c){return oCur(mod.hide()?0:c);}
static void**slot(const char*name){BYTE*b=(BYTE*)GetModuleHandleA(0);IMAGE_NT_HEADERS*nt=(void*)(b+((IMAGE_DOS_HEADER*)b)->e_lfanew);IMAGE_IMPORT_DESCRIPTOR*d=(void*)(b+nt->OptionalHeader.DataDirectory[1].VirtualAddress);
 for(;d->Name;d++){if(lstrcmpiA((char*)b+d->Name,"user32.dll")||!d->OriginalFirstThunk)continue;u_long*o=(void*)(b+d->OriginalFirstThunk),*f=(void*)(b+d->FirstThunk);for(;*o;o++,f++)if(!(*o&0x80000000)&&!lstrcmpA((char*)b+*o+2,name))return(void**)f;}return 0;}
static void**sG,**sP,**sC;
static void put(void**s,void*fn,void**old){if(!s||*s==fn)return;DWORD p;if(!VirtualProtect(s,4,PAGE_READWRITE,&p))return;*old=*s;MemoryBarrier();*s=fn;VirtualProtect(s,4,p,&p);}
static DWORD WINAPI worker(void*x){(void)x;char p[MAX_PATH+20];wsprintfA(p,"%s\\SAM5Pad.ini",gameDir);
 {HRSRC q=FindResourceA(selfMod,"INI",(char*)RT_RCDATA);HANDLE f=q?CreateFileA(p,GENERIC_WRITE,0,0,CREATE_NEW,0,0):INVALID_HANDLE_VALUE;if(f!=INVALID_HANDLE_VALUE){DWORD w;WriteFile(f,LockResource(LoadResource(selfMod,q)),SizeofResource(selfMod,q),&w,0);CloseHandle(f);}} // 설정 파일이 없으면 만듦
 cfgOn=GetPrivateProfileIntA("Pad","Enabled",1,p);cfgSwap=GetPrivateProfileIntA("Pad","SwapAB",0,p);cfgIcons=GetPrivateProfileIntA("Pad","Icons",1,p);cfgRumble=GetPrivateProfileIntA("Pad","Rumble",100,p);if(cfgRumble<0)cfgRumble=0;if(cfgRumble>100)cfgRumble=100;cfgSpeed=GetPrivateProfileIntA("Pad","PointerSpeed",100,p);cfgUpdate=GetPrivateProfileIntA("Pad","AutoUpdate",1,p);if(cfgSpeed<20)cfgSpeed=20;if(cfgSpeed>400)cfgSpeed=400;
 say("SAM5Pad %s",VERSION);if(!cfgOn){say("꺼져 있음");return 0;}
 if((DWORD)GetModuleHandleA(0)!=0x400000||!coreCheck()){say("지원하지 않는 실행 파일이라 아무것도 하지 않음");updateStart();return 0;}
 sG=slot("GetCursorPos");sP=slot("PeekMessageA");sC=slot("SetCursor");if(!sG||!sP||!sC){say("입구를 찾지 못함");return 0;}
 // 게임 창이 생긴 뒤에 붙임(HD 판이 자기 것을 먼저 붙이도록)
 HWND h=0;while(!h||!IsWindow(h)||!IsWindowVisible(h)){Sleep(100);h=*(HWND*)(0x4c5090+4**(volatile DWORD*)0x4c61cc);}Sleep(500);mainTid=GetWindowThreadProcessId(h,0);padStart();
 put(sG,nGet,(void**)&oGet);put(sP,nPeek,(void**)&oPeek);put(sC,nCur,(void**)&oCur);say("게임에 연결됨");
#ifdef DEV
 CloseHandle(CreateThread(0,0,devHost,0,0,0));
#endif
 updateStart();return 0;}
BOOL WINAPI DllMain(HINSTANCE h,DWORD why,void*r){(void)r;if(why!=1)return 1;selfMod=h;DisableThreadLibraryCalls(h);GetModuleFileNameA(0,gameDir,MAX_PATH);char*s=strrchr(gameDir,'\\');char exe[MAX_PATH];lstrcpyA(exe,s?s+1:gameDir);if(s)*s=0;
 char p[MAX_PATH+20];GetSystemDirectoryA(p,MAX_PATH);lstrcatA(p,"\\winmm.dll");HMODULE m=LoadLibraryA(p);if(!m||m==h)return 0;for(unsigned i=0;i<sizeof fwdName/sizeof*fwdName;i++)fwdPtr[i]=GetProcAddress(m,fwdName[i]);
 CharLowerA(exe);if(!strncmp(exe,"sam5gold",8)){HANDLE t=CreateThread(0,0,worker,0,0,0);if(t)CloseHandle(t);}return 1;}
