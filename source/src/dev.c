// 점검용: SAM5PadDev\cmd.txt 를 읽어 가상 패드를 누르고, 화면과 단추 목록을 저장
#include "pad.h"
extern int coreDump(char*b,int cap);void hudOver(BYTE*,int,int);
char gameDir[MAX_PATH];HMODULE selfMod;int cfgSwap,cfgUpdate,cfgIcons=1,cfgSpeed=100,cfgRumble=100;
void say(const char*f,...){char p[MAX_PATH+30],b[600];wsprintfA(p,"%s\\SAM5PadDev\\log.txt",gameDir);va_list a;va_start(a,f);int n=vsnprintf(b,598,f,a);va_end(a);if(n>597)n=597;b[n++]='\n';HANDLE h=CreateFileA(p,FILE_APPEND_DATA,3,0,OPEN_ALWAYS,0,0);DWORD w;WriteFile(h,b,n,&w,0);CloseHandle(h);}
static void put(const char*n,const void*d,int k){char t[MAX_PATH+40];wsprintfA(t,"%s\\SAM5PadDev\\%s",gameDir,n);HANDLE h=CreateFileA(t,GENERIC_WRITE,3,0,CREATE_ALWAYS,0,0);DWORD w;WriteFile(h,d,k,&w,0);CloseHandle(h);}
static HWND gw(void){return *(HWND*)(0x4c5090+4**(volatile DWORD*)0x4c61cc);}
static void shot(int n){HWND g=gw();RECT r;GetClientRect(g,&r);int w=r.right,h=r.bottom;HDC s=GetDC(g),m=CreateCompatibleDC(s),m2=CreateCompatibleDC(s);BITMAPINFO b={{sizeof(BITMAPINFOHEADER),w,-h,1,32}};BYTE*p,*q;HBITMAP A=CreateDIBSection(m,&b,0,(void**)&p,0,0);SelectObject(m,A);
 PrintWindow(g,m,1|2);GdiFlush();hudOver(p,w,h);int W=1000,H=h*1000/w;H&=~3;b.bmiHeader.biWidth=W;b.bmiHeader.biHeight=H;b.bmiHeader.biBitCount=24;HBITMAP B=CreateDIBSection(m2,&b,0,(void**)&q,0,0);SelectObject(m2,B);SetStretchBltMode(m2,HALFTONE);SetBrushOrgEx(m2,0,0,0);b.bmiHeader.biHeight=-H;StretchBlt(m2,0,0,W,H,m,0,0,w,h,SRCCOPY);GdiFlush();
 // PackBits 비슷한 간단 압축 없이 그대로 저장
 int sz=W*3*H;BYTE*o=HeapAlloc(GetProcessHeap(),0,sz+54);BITMAPFILEHEADER f={0x4d42,sz+54,0,0,54};BITMAPINFOHEADER hh={40,W,H,1,24};memcpy(o,&f,14);memcpy(o+14,&hh,40);memcpy(o+54,q,sz);char nm[30];wsprintfA(nm,"s%d.bmp",n);put(nm,o,sz+54);HeapFree(GetProcessHeap(),0,o);DeleteDC(m);DeleteDC(m2);DeleteObject(A);DeleteObject(B);ReleaseDC(g,s);}
static const struct{const char*n;int k;}nm[]={{"U",1},{"D",2},{"L",4},{"R",8},{"MENU",16},{"VIEW",32},{"LB",256},{"RB",512},{"LT",1024},{"RT",2048},{"A",4096},{"B",8192},{"X",16384},{"Y",32768}};
static char out[60000];volatile LONG dumpReq;static int len;
void devDump(void){if(dumpReq){len+=coreDump(out+len,sizeof out-len-200);dumpReq=0;}}
static DWORD WINAPI run(void*x){(void)x;char p[MAX_PATH+40],b[2000],was[20]="";wsprintfA(p,"%s\\SAM5PadDev\\cmd.txt",gameDir);
 {char q[MAX_PATH+40];wsprintfA(q,"%s\\SAM5PadDev\\out.txt",gameDir);HANDLE h=CreateFileA(q,GENERIC_READ,7,0,OPEN_EXISTING,0,0);if(h!=INVALID_HANDLE_VALUE){static char z[60001];DWORD n=0;ReadFile(h,z,60000,&n,0);CloseHandle(h);z[n]=0;char*e=0;for(char*s=z;(s=strstr(s,"done "));s+=5)e=s;if(e)sscanf(e+5,"%19s",was);}}
 while(!quit){Sleep(60);HANDLE h=CreateFileA(p,GENERIC_READ,7,0,OPEN_EXISTING,0,0);if(h==INVALID_HANDLE_VALUE)continue;DWORD n=0;ReadFile(h,b,1999,&n,0);CloseHandle(h);b[n]=0;char*t=strtok(b," \r\n");if(!t||!strcmp(t,was)||strlen(t)>18)continue;char*last=0;(void)last;
  int first=0;strcpy(was,t);char seq[20];strcpy(seq,t);if(first&&strcmp(seq,"0")==0)continue;devRun=1;len=0;out[0]=0;int sh=0;padL[0]=padL[1]=padR[0]=padR[1]=0;
  while((t=strtok(0," \r\n"))&&!quit){int rep=1;char*st=strchr(t,'*');if(st){rep=atoi(st+1);*st=0;}
   if(*t=='w'&&t[1]>='0'&&t[1]<='9'){Sleep(atoi(t+1));continue;}if(!strcmp(t,"shot")){shot(sh++);continue;}if(!strcmp(t,"PS")){padPS=1;continue;}if(!strcmp(t,"XB")){padPS=0;continue;}
   if(!strcmp(t,"dump")){dumpReq=1;for(int i=0;i<150&&dumpReq;i++)Sleep(10);if(dumpReq){len+=sprintf(out+len,"(게임이 입력을 기다리지 않음)\n");dumpReq=0;}continue;}
   if(!strncmp(t,"ls",2)||!strncmp(t,"rs",2)){int a=0,c=0,ms=0;sscanf(t+2,"%d,%d,%d",&a,&c,&ms);volatile float*q=t[0]=='l'?padL:padR;q[0]=a/100.f;q[1]=c/100.f;Sleep(ms);q[0]=q[1]=0;Sleep(60);continue;}
   if(!strncmp(t,"go",2)){extern volatile int devGo;devGo=strtol(t+2,0,16);for(int i=0;i<100&&devGo>=0;i++)Sleep(10);Sleep(80);continue;}
   if(!strncmp(t,"poke",4)){extern void devPoke(int);devPoke(atoi(t+4));continue;}
   if(!strcmp(t,"btn")){extern int devBtn(void);len+=sprintf(out+len,"btn %d\n",devBtn());continue;}
   if(!strncmp(t,"keep",4)){int v=strtol(t+4,0,0);padHeld=v;InterlockedOr(&padHit,v);continue;}
   if(!strcmp(t,"prompt")||!strcmp(t,"next")){int key=*t=='p'?8192:4096,ok=0;for(int i=0;i<600&&ok<6;i++){DWORD w=*(volatile DWORD*)0x4c5de0;if(w&&*(DWORD*)w==0x499508&&*(volatile int*)0x4b43a4==0)ok++;else{ok=0;if(i%10==9){padHeld=key;InterlockedOr(&padHit,key);Sleep(70);padHeld=0;}}Sleep(100);}continue;}
   if(!strcmp(t,"home")){int ok=0;for(int i=0;i<300&&ok<5;i++){extern int devMain(void);if(devMain()&&*(volatile DWORD*)0x4c5de0==0x4bbf98)ok++;else{ok=0;if(i%9==8){padHeld=8192;InterlockedOr(&padHit,8192);Sleep(70);padHeld=0;}}Sleep(100);}continue;}
   if(!strcmp(t,"main")){extern int devMain(void);int ok=0;for(int i=0;i<400&&ok<8;i++){if(devMain())ok++;else{ok=0;if(i%8==7){padHeld=4096;InterlockedOr(&padHit,4096);Sleep(70);padHeld=0;}}Sleep(100);}continue;}
   if(!strncmp(t,"fs",2)){extern int fishState(void);int v=atoi(t+2);for(int i=0;i<4000&&fishState()!=v;i++)Sleep(10);continue;}
   if(!strcmp(t,"off")){devRun=0;continue;}
   int hold=70,k=0;char*pl=strchr(t,'~');if(pl){hold=atoi(pl+1);*pl=0;}for(char*q=t;q;){char*e=strchr(q,'+');if(e)*e=0;for(unsigned i=0;i<sizeof nm/sizeof*nm;i++)if(!strcmp(nm[i].n,q))k|=nm[i].k;q=e?e+1:0;}
   if(!k){len+=sprintf(out+len,"? %s\n",t);continue;}for(int i=0;i<rep;i++){padHeld=k;InterlockedOr(&padHit,k);Sleep(hold);padHeld=0;Sleep(130);}}
  len+=sprintf(out+len,"done %s shots %d\n",seq,sh);put("out.txt",out,len);}
 return 0;}
__declspec(dllexport) void modInit(Mod*m,const char*dir){lstrcpyA(gameDir,dir);m->tick=coreTick;m->cursor=coreCursor;m->hide=coreHideCursor;m->stop=modStop;padStart();CloseHandle(CreateThread(0,0,run,0,0,0));}
BOOL WINAPI DllMain(HINSTANCE h,DWORD w,void*r){(void)r;if(w==1){selfMod=h;DisableThreadLibraryCalls(h);}return 1;}
