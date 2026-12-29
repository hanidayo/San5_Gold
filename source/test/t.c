#define _WIN32_WINNT 0x600
#include "../src/pad.h"
#include "../src/core.c"
int cfgSwap,cfgUpdate,cfgIcons=1,cfgSpeed=100,cfgRumble=100;char gameDir[MAX_PATH]=".";HMODULE selfMod;
void say(const char*f,...){va_list a;va_start(a,f);vprintf(f,a);puts("");va_end(a);}
int updGet(const char*,const char*,char*,int);int updSha(const BYTE*,DWORD,char*);int updOk(const BYTE*,DWORD,int,const char*);int updSwap(const char*,const BYTE*,DWORD);
static int bad,ok;
#define CK(c,...) do{if(c)ok++;else{bad++;printf("FAIL %d: ",__LINE__);printf(__VA_ARGS__);puts("");}}while(0)
static int draws[2];static u lastDrawn;static TC void fdraw(u o,int on){draws[on]++;lastDrawn=o;}
static BOOL WINAPI g(POINT*p){coreTick();return coreCursor(p,GetCursorPos);}
static BOOL WINAPI pk(MSG*m,HWND h,UINT a,UINT b,UINT r){coreTick();return PeekMessageA(m,h,a,b,r);}
static void map(const char*f){FILE*h=fopen(f,"rb");fseek(h,0,2);int n=ftell(h);rewind(h);BYTE*d=malloc(n);fread(d,1,n,h);fclose(h);IMAGE_NT_HEADERS*nt=(void*)(d+((IMAGE_DOS_HEADER*)d)->e_lfanew);BYTE*b=(void*)0x400000;if(!VirtualAlloc(b,nt->OptionalHeader.SizeOfImage,0x1000,PAGE_EXECUTE_READWRITE))b=0;if((u)b!=0x400000){printf("map fail %p %lu\n",b,GetLastError());exit(9);}
 memcpy(b,d,nt->OptionalHeader.SizeOfHeaders);IMAGE_SECTION_HEADER*s=IMAGE_FIRST_SECTION(nt);for(int i=0;i<nt->FileHeader.NumberOfSections;i++,s++)memcpy(b+s->VirtualAddress,d+s->PointerToRawData,s->SizeOfRawData<s->Misc.VirtualSize?s->SizeOfRawData:s->Misc.VirtualSize);
 IMAGE_IMPORT_DESCRIPTOR*e=(void*)(b+nt->OptionalHeader.DataDirectory[1].VirtualAddress);for(;e->Name;e++){HMODULE m=LoadLibraryA((char*)b+e->Name);u*o=(void*)(b+e->OriginalFirstThunk),*t=(void*)(b+e->FirstThunk);for(;*o;o++,t++){char*nm=(char*)b+*o+2;*t=(u)GetProcAddress(m,nm);if(!strcmp(nm,"GetCursorPos"))*t=(u)g;if(!strcmp(nm,"PeekMessageA"))*t=(u)pk;}}}
static LRESULT CALLBACK wp(HWND h,UINT m,WPARAM w,LPARAM l){if(m==WM_LBUTTONDOWN)M(0x4c35c8)|=1;if(m==WM_LBUTTONUP)M(0x4c35c8)&=~1;if(m==WM_RBUTTONDOWN)M(0x4c35c8)|=2;if(m==WM_RBUTTONUP)M(0x4c35c8)&=~2;return DefWindowProcA(h,m,w,l);}
static u vtP[16],vtT[16];static u Z(int n){return(u)calloc(1,n);}
static int cmds;static TC void fcmd(u o,u*e){cmds++;}
static u win(u vt0,int x,int y,int w,int h,u fl){u o=Z(0x700),vt=Z(0x60);memcpy((void*)vt,(void*)vt0,0x60);M(vt+0x1c)=(u)fcmd;M(o)=vt;M(o+4)=0xf001;M(o+0x24)=2|fl;I(o+0x28)=x;I(o+0x2c)=y;I(o+0x10)=w;I(o+0x14)=h;return o;}
static u btn(u w,u vt,int id,int x,int y,int bw,int bh,int pic,int en){u o=Z(0x40);M(o)=vt;M(o+4)=id;I(o+8)=x;I(o+12)=y;I(o+16)=bw;I(o+20)=bh;M(o+0x18)=w;M(o+0x24)=2;I(o+0x28)=pic;I(o+0x34)=en;if(!M(w+0x44))M(w+0x44)=o;else{u c=M(w+0x44);while(M(c+0x20))c=M(c+0x20);M(c+0x20)=o;M(o+0x1c)=c;}M(w+0x48)=o;return o;}
static u ev[8];static int poll1(void){memset(ev,0,sizeof ev);return((TC int(*)(u,u*))0x48f7cb)(0x4c5de0,ev);} // 게임의 진짜 "입력 한 번 받기"
static int spin(int ms){DWORD t=GetTickCount();int r=-1;while(GetTickCount()-t<(DWORD)ms){if(poll1())r=ev[0]<<16|(ev[1]&0xffff);Sleep(2);}return r;}
static DWORD WINAPI rel(void*x){Sleep(40);padHeld=0;return 0;}
static int tapk(int k){padHeld=k;InterlockedOr(&padHit,k);CloseHandle(CreateThread(0,0,rel,0,0,0));int a=spin(60);int b=spin(120);return a>=0?a:b;}
static int id(void){return tCur()<0?-1:tIt(tCur())->id;}
int main(int c,char**v){if(c<3){ // 게임이 쓰는 주소를 비워 두려고, 멈춘 자식 프로세스에 자리를 먼저 잡고 시작
 char cl[600];sprintf(cl,"\"%s\" %s child",v[0],v[1]);STARTUPINFOA si={sizeof si};PROCESS_INFORMATION pi;if(!CreateProcessA(0,cl,0,0,1,CREATE_SUSPENDED,0,0,&si,&pi))return 8;if(!VirtualAllocEx(pi.hProcess,(void*)0x400000,0x700000,0x2000,PAGE_EXECUTE_READWRITE)){printf("reserve %lu\n",GetLastError());return 7;}ResumeThread(pi.hThread);WaitForSingleObject(pi.hProcess,120000);DWORD x;GetExitCodeProcess(pi.hProcess,&x);return x;}
setvbuf(stdout,0,_IONBF,0);selfMod=GetModuleHandleA(0);map(v[1]);CK(coreCheck(),"sig");CK(((int(*)(void))0x493100)(),"heap");M(0x4c6a08)=M(0x4c6a04)=((u(*)(int))0x490200)(0x1000);

 WNDCLASSA k={0};k.lpfnWndProc=wp;k.hInstance=selfMod;k.lpszClassName="G";RegisterClassA(&k);RECT rc={0,0,1600,1200};HWND h=CreateWindowA("G","t",WS_POPUP|WS_VISIBLE,20,30,rc.right,rc.bottom,0,0,selfMod,0);SetForegroundWindow(h);
 M(0x4c61cc)=0;M(0x4c5090)=(u)h;M(0x4c5238)=1;I(0x4bd538)=800;I(0x4bd53c)=592;I(0x4c2430)=800;I(0x4c2cf0)=592;I(0x4b43a4)=0;
 memcpy(vtP,(void*)0x499880,64);memcpy(vtT,(void*)0x499030,64);CK(vtP[1]==H_PUSH&&vtT[1]==H_TOGGLE,"vt");vtP[5]=vtT[5]=(u)fdraw;
 // 본 화면: 게임 코드의 표에서 읽은 단추 위치 그대로
 u m=win(0x499790,496,32,0x110,0x130,0);u b[13];for(int i=0;i<13;i++){int x=i<7?10+i*36:I(0x4aac84+i*4),y=i<7?0x78:((i-7)>>1)*32+0xc4;b[i]=btn(m,(u)vtP,0x100+i,x,y,36,24,I(0x4aacb8+i*4),1);}
 M(TOP==0?0x4c5de0:0x4c5de0)=m;SetCursorPos(100,100);spin(50);CK(tMode()==0,"mouse first");
 CK(tN()>13,"items %d",tN());printf("items %d (cities %d)\n",tN(),tN()-13);
 tapk(K_DOWN);CK(tMode()==1,"focus mode");printf("start id %x\n",id());CK(id()==0x100||id()==0x103,"start");
 while(id()>0x100&&id()<0x107)tapk(K_LEFT);CK(id()==0x100,"left to %x",id());CK(M(b[0]+0x24)&1,"red flag");CK(draws[1]>0,"red drawn");
 // 게임이 읽는 좌표가 단추 가운데인지
 int gx,gy,gb;((void(*)(int*,int*,int*))0x48ba00)(&gx,&gy,&gb);int X,Y;tPos(&X,&Y);CK(gx==X&&gy==Y,"cursor %d,%d want %d,%d",gx,gy,X,Y);CK(X==496+10+18&&Y==32+0x78+12,"pos %d %d",X,Y);
 for(int i=1;i<7;i++){tapk(K_RIGHT);CK(id()==0x100+i,"right %x want %x",id(),0x100+i);int red=0;for(int j=0;j<13;j++)red+=M(b[j]+0x24)&1;CK(red==1&&(M(b[i]+0x24)&1),"one red (%d)",red);}
 tapk(K_RIGHT);CK(id()==0x100,"wrap right %x",id());tapk(K_LEFT);CK(id()==0x106,"wrap left %x",id());
 tapk(K_DOWN);printf("휴양 아래 -> %x\n",id());CK(id()>=0x107,"down");
 for(int i=0;i<6;i++){int was=id();tapk(K_DOWN);printf(" %x->%x",was,id());}puts("");
 while(id()!=0x107&&bad<20){static const int q[]={K_UP,K_LEFT};static int z;tapk(q[z++&1]);if(z>40)break;}CK(id()==0x107,"reach 외교 %x",id());
 // A 단추 = 진짜 클릭으로 인정되는지 (게임의 단추 처리 함수가 번호를 돌려줘야 함)
 int r=tapk(K_A);CK(r==(1<<16|0x107),"click result %x",r);CK(tMode()==1,"still pad");
 r=tapk(K_Y);CK(r==(1<<16|0x104),"hot Y 정보 %x",r);r=tapk(K_X);CK(r==-1&&id()==0x100,"X 이동 포커스 %x",r);r=tapk(K_MENU);CK(r==(1<<16|0x105),"기능 %x",r);r=tapk(K_VIEW);CK(1,"장");for(int q=0;q<6;q++){int kk=grpKey[q].g==1?K_LB:K_RB;padHeld=kk;InterlockedOr(&padHit,kk);spin(60);padHeld=kk|grpKey[q].d;InterlockedOr(&padHit,grpKey[q].d);r=spin(150);int r2=spin(600);CK((r==(1<<16|grpKey[q].id)||r2==(1<<16|grpKey[q].id)),"조합 %d %x",q,r);padHeld=0;spin(60);CK(id()==grpKey[q].id,"조합 포커스 %x",id());}padHeld=K_X;InterlockedOr(&padHit,K_X);r=spin(750);padHeld=0;spin(100);CK(r==(1<<16|0x106),"길게 휴양 %x",r);r=tapk(K_B);CK(r==-1&&tIt(tCur())->type==T_CITY,"B 지도로 %x",r);tapk(K_LEFT);CK(tIt(tCur())->type==T_CITY,"도시 이동");tapk(K_B);CK(id()==0x106,"B 명령 창으로 %x",id());
 // 도시로 넘어가기
 tapk(K_RT);CK(tCur()>=0&&tIt(tCur())->type==T_CITY,"RT city");printf("도시 %d번\n",id());{int seen[48]={0},cnt=0;static const int q[]={K_LEFT,K_DOWN,K_RIGHT,K_UP,K_LEFT,K_LEFT,K_DOWN};for(int i=0;i<70;i++){tapk(q[(i*5+i/7)%7]);if(tIt(tCur())->type==T_CITY&&!seen[id()]){seen[id()]=1;cnt++;}}printf("가 본 도시 %d\n",cnt);CK(cnt>12,"city walk");}
 {int red=0;for(int j=0;j<13;j++)red+=M(b[j]+0x24)&1;CK(!red,"no red while on map");}
 tapk(K_RT);CK(tIt(tCur())->type==T_PUSH,"RT back");
 // 결정·중지 창 (모달): 겹친 창만 잡히는지, B = 중지, X = 결정
 u d=win(0x4999d0,200,200,200,80,0x2000);u y=btn(d,(u)vtP,0x998,20,40,40,20,P_OK,1),s=btn(d,(u)vtP,0x999,100,40,40,20,P_STOP,1),q=btn(d,(u)vtP,0x55,20,10,40,20,0x1111,0);u tg=btn(d,(u)vtT,0x60,60,10,16,16,0x222,1);(void)q;(void)tg;
 M(d+0x20)=m;M(m+0x1c)=d;M(0x4c5de0)=d;spin(50);CK(tN()==3,"modal items %d",tN());
 r=tapk(K_B);CK(r==(1<<16|0x999),"B 중지 %x",r);r=tapk(K_X);CK(r==(1<<16|0x998),"X 결정 %x",r);
 for(int i=0;i<3&&id()!=0x60;i++)tapk(K_UP);CK(id()==0x60,"toggle focus %x",id());CK(!(M(tg+0x24)&1),"toggle not painted");r=tapk(K_A);CK(r==(1<<16|0x60)&&(M(tg+0x24)&1),"toggle click %x",r);
 (void)y;(void)s;M(0x4c5de0)=m;M(m+0x1c)=0;spin(50);
 // 중지 단추가 없는 창에서 B = 오른쪽 클릭
 M(s+0x34)=0;M(d+0x20)=m;M(0x4c5de0)=d;spin(50);InterlockedOr(&padHit,K_B);padHeld=K_B;int sawR=0;DWORD t=GetTickCount();while(GetTickCount()-t<60){MSG g2;coreTick();while(PeekMessageA(&g2,0,0,0,1))DispatchMessageA(&g2);if(BTN&2)sawR=1;Sleep(2);}padHeld=0;spin(150);CK(sawR&&!(BTN&2),"right click");
 // 마우스를 움직이면 바로 마우스로, 빨강도 지움
 M(0x4c5de0)=m;spin(50);tapk(K_DOWN);SetCursorPos(400,500);spin(60);CK(tMode()==0,"back to mouse");{int red=0;for(int j=0;j<13;j++)red+=M(b[j]+0x24)&1;CK(!red,"cleaned");}
 // 창이 위에 떴다 닫힌 뒤, 아래 창에는 포커스 하나만 빨강
 tapk(K_RIGHT);tapk(K_RIGHT);M(0x4c5de0)=d;spin(60);tapk(K_UP);M(0x4c5de0)=m;spin(60);tapk(K_UP);{int red=0;for(int j=0;j<13;j++)red+=M(b[j]+0x24)&1;CK(red==1,"one red after popup (%d)",red);}
 // 목록 창: 줄 이동과 휠 넘김
 u l=win(0x4995e8,80,60,500,300,0x2000);I(l+0xa8)=10;I(l+0xac)=40;I(l+0xb0)=460;I(l+0x5c8)=10;I(l+0x5d0)=30;M(0x4c5de0)=l;spin(40);tapk(K_DOWN);CK(tN()==10,"rows %d",tN());for(int i=0;i<9;i++)tapk(K_DOWN);CK(id()==9,"row %d",id());tapk(K_DOWN);I(l+0x5c0)=1;spin(40);CK(id()==10,"row after scroll %d",id());{padHeld=K_LT;InterlockedOr(&padHit,K_LT);spin(60);padR[1]=-1.f;spin(500);int m1=tMode();padR[1]=0;padHeld=0;spin(100);CK(m1==1&&tMode()==1,"L2+R스틱 포커스 유지 %d",m1);CK(tIt(tCur())->type==T_ROW,"줄 유지");padHeld=K_VIEW;InterlockedOr(&padHit,K_VIEW);spin(700);CK(helpOn==1&&hl==hList,"도움말 %d",helpOn);padHeld=0;spin(60);CK(helpOn==1,"떼도 유지");{extern void helpDump(const char*);helpDump("help1.raw");hl=hMain;hn=sizeof hMain/sizeof*hMain;padPS=1;spin(60);helpDump("help2.raw");padPS=0;}tapk(K_A);CK(!helpOn,"닫기");}
 // 그리는 중에는 아무것도 건드리지 않음
 int d0=draws[0]+draws[1];I(0x4b43a4)=1;InterlockedOr(&padHit,K_DOWN);for(int i=0;i<20;i++){coreTick();Sleep(3);}CK(draws[0]+draws[1]==d0,"no draw while drawing");I(0x4b43a4)=0;
 // 듀얼센스 보고
 {Pad p;BYTE a[64]={1,128,128,255,0};a[8]=0x28;a[9]=2;CK(dsDecode(a,64,&p)&&p.k==(K_A|K_RB)&&p.rx>.99f&&p.ry>.99f&&!p.lx,"ds usb %x",p.k);BYTE w[78]={0x31,0,0,128,128,128};w[9]=0x82;w[7]=255;CK(dsDecode(w,78,&p)&&p.k==(K_Y|K_RIGHT|K_RT)&&p.lx<-.99f,"ds bt %x",p.k);BYTE z[10]={1,128,128,128,128,0x48,0x10};CK(dsDecode(z,10,&p)&&p.k==(K_B|K_VIEW),"ds bt simple %x",p.k);}
 // 업데이트: 파일 검사와 바꿔 끼우기
 {char o[70];CK(updGet("build=3\r\nsha256=ab\nversion=0.2.0\n","version",o,40)&&!strcmp(o,"0.2.0"),"ver");static BYTE f[60000]="MZ";memcpy(f+500,"SAM5PADBUILD=3;",15);char hx[65];CK(updSha((BYTE*)"abc",3,hx)&&!strncmp(hx,"ba7816bf8f01cfea",16),"sha");updSha(f,sizeof f,hx);CK(updOk(f,sizeof f,3,hx),"ok");CK(!updOk(f,sizeof f,4,hx),"wrong build");f[900]=1;CK(!updOk(f,sizeof f,3,hx),"broken file");
  FILE*q1=fopen("me.dll","wb");fputs("old",q1);fclose(q1);CK(updSwap("me.dll",f,sizeof f),"swap");q1=fopen("me.dll","rb");CK(fgetc(q1)=='M',"new in place");fclose(q1);q1=fopen("me.dll.old","rb");CK(q1&&fgetc(q1)=='o',"old kept");if(q1)fclose(q1);}
 M(0x4c5de0)=m;spin(50);tapk(K_DOWN);{extern int hudDump(const char*);hudDump("hud.bin");padPS=1;spin(60);hudDump("hud_ps.bin");}
 printf("%s: ok %d, fail %d\n",v[1],ok,bad);ExitProcess(bad);}
