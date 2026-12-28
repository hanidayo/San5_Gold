// 엑스박스 패드(XInput)와 듀얼센스(HID)를 읽어 한 가지 모양으로 만든다. 마지막으로 만진 패드 하나만 씀
#include "pad.h"
#include <setupapi.h>
volatile LONG padHit,padHeld,padPS,quit;volatile float padL[2],padR[2];
typedef struct{DWORD pkt;WORD b;BYTE lt,rt;SHORT lx,ly,rx,ry;}XS;typedef DWORD(WINAPI*XGet)(DWORD,XS*);
static float ax(int v){float f=v/32767.f;return f<-1?-1:f;}
int dsDecode(const BYTE*r,int n,Pad*p){ // USB 0x01(64바이트) · 블루투스 0x31 · 블루투스 간단형 0x01(10바이트)
 const BYTE*d,*b;int lt,rt;memset(p,0,sizeof*p);
 if(n>=64&&r[0]==1){d=r+1;b=r+8;lt=r[5];rt=r[6];}else if(n>=70&&r[0]==0x31){d=r+2;b=r+9;lt=r[6];rt=r[7];}else if(n>=10&&r[0]==1){d=r+1;b=r+5;lt=r[8];rt=r[9];}else return 0;
 static const BYTE hat[8]={K_UP,K_UP|K_RIGHT,K_RIGHT,K_DOWN|K_RIGHT,K_DOWN,K_DOWN|K_LEFT,K_LEFT,K_UP|K_LEFT};
 int k=(b[0]&15)<8?hat[b[0]&15]:0;if(b[0]&16)k|=K_X;if(b[0]&32)k|=K_A;if(b[0]&64)k|=K_B;if(b[0]&128)k|=K_Y;
 if(b[1]&1)k|=K_LB;if(b[1]&2)k|=K_RB;if(b[1]&16)k|=K_VIEW;if(b[1]&32)k|=K_MENU;if(b[1]&64)k|=K_L3;if(b[1]&128)k|=K_R3;if(lt>90)k|=K_LT;if(rt>90)k|=K_RT;
 p->on=1;p->k=k;p->lx=(d[0]-128)/127.f;p->ly=-(d[1]-128)/127.f;p->rx=(d[2]-128)/127.f;p->ry=-(d[3]-128)/127.f;return 1;}
static HANDLE dsH=INVALID_HANDLE_VALUE;static OVERLAPPED dsO;static BYTE dsBuf[128];static int dsLen,dsPend;static Pad dsNow;static DWORD dsAt;
static HANDLE dsW=INVALID_HANDLE_VALUE;static char dsPath[600];
static void dsClose(void){if(dsH!=INVALID_HANDLE_VALUE){CancelIo(dsH);CloseHandle(dsH);}dsH=INVALID_HANDLE_VALUE;dsPend=0;dsNow.on=0;}
static void dsFind(void){
 typedef struct{USHORT Usage,Page,In,Out,Feat,rest[27];}Caps;
 static void(WINAPI*gg)(GUID*);static BOOLEAN(WINAPI*gp)(HANDLE,void**);static BOOLEAN(WINAPI*fp)(void*);static LONG(WINAPI*gc)(void*,Caps*);static BOOLEAN(WINAPI*gf)(HANDLE,void*,ULONG);
 static HDEVINFO(WINAPI*cd)(const GUID*,PCSTR,HWND,DWORD);static BOOL(WINAPI*en)(HDEVINFO,void*,const GUID*,DWORD,SP_DEVICE_INTERFACE_DATA*);static BOOL(WINAPI*det)(HDEVINFO,SP_DEVICE_INTERFACE_DATA*,SP_DEVICE_INTERFACE_DETAIL_DATA_A*,DWORD,DWORD*,void*);static BOOL(WINAPI*dl)(HDEVINFO);
 if(!gg){HMODULE h=LoadLibraryA("hid.dll"),s=LoadLibraryA("setupapi.dll");if(!h||!s)return;
  gp=(void*)GetProcAddress(h,"HidD_GetPreparsedData");fp=(void*)GetProcAddress(h,"HidD_FreePreparsedData");gc=(void*)GetProcAddress(h,"HidP_GetCaps");gf=(void*)GetProcAddress(h,"HidD_GetFeature");
  cd=(void*)GetProcAddress(s,"SetupDiGetClassDevsA");en=(void*)GetProcAddress(s,"SetupDiEnumDeviceInterfaces");det=(void*)GetProcAddress(s,"SetupDiGetDeviceInterfaceDetailA");dl=(void*)GetProcAddress(s,"SetupDiDestroyDeviceInfoList");gg=(void*)GetProcAddress(h,"HidD_GetHidGuid");}
 if(!gg||!gp||!fp||!gc||!gf||!cd||!en||!det||!dl)return;
 GUID g;gg(&g);HDEVINFO s=cd(&g,0,0,0x12);if(s==INVALID_HANDLE_VALUE)return;SP_DEVICE_INTERFACE_DATA d={sizeof d};
 for(DWORD i=0;en(s,0,&g,i,&d);i++){union{SP_DEVICE_INTERFACE_DETAIL_DATA_A a;char b[600];}u;u.a.cbSize=sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_A);DWORD need;if(!det(s,&d,&u.a,sizeof u,&need,0))continue;
  char q[600];lstrcpynA(q,u.a.DevicePath,600);CharLowerA(q);if(!(strstr(q,"vid_054c")||strstr(q,"vid&0002054c"))||!(strstr(q,"0ce6")||strstr(q,"0df2")))continue;
  HANDLE h=CreateFileA(u.a.DevicePath,GENERIC_READ,3,0,3,FILE_FLAG_OVERLAPPED,0);if(h==INVALID_HANDLE_VALUE)continue;
  void*pp;Caps c;memset(&c,0,sizeof c);if(!gp(h,&pp)){CloseHandle(h);continue;}gc(pp,&c);fp(pp);if(c.Page!=1||c.Usage!=5||c.In<64||c.In>128){CloseHandle(h);continue;}
  BYTE f[64]={5};gf(h,f,41); // 블루투스에서 전체 보고를 켬
  if(dsW!=INVALID_HANDLE_VALUE){CloseHandle(dsW);dsW=INVALID_HANDLE_VALUE;}lstrcpynA(dsPath,u.a.DevicePath,600);dsH=h;dsLen=c.In;dsAt=GetTickCount();say("듀얼센스 연결 (%s)",c.In>=78?"블루투스":"USB");break;}
 dl(s);}
static void dsPoll(void){if(dsH==INVALID_HANDLE_VALUE)return;
 for(int i=0;i<16;i++){DWORD n=0;if(!dsPend){ResetEvent(dsO.hEvent);if(!ReadFile(dsH,dsBuf,dsLen,0,&dsO)&&GetLastError()!=ERROR_IO_PENDING){dsClose();say("듀얼센스 끊김");return;}dsPend=1;}
  if(!GetOverlappedResult(dsH,&dsO,&n,FALSE)){if(GetLastError()!=ERROR_IO_INCOMPLETE){dsClose();say("듀얼센스 끊김");}else if(GetTickCount()-dsAt>1000)dsNow.on=0;return;}
  dsPend=0;Pad p;if(dsDecode(dsBuf,n,&p)){dsNow=p;dsAt=GetTickCount();}}}
// ── 진동 ──
static volatile LONG rumLo,rumHi,rumEnd,rumNew;
void padRumble(int lo,int hi,int ms){if(!cfgRumble)return;rumLo=lo*cfgRumble/100;rumHi=hi*cfgRumble/100;rumEnd=GetTickCount()+ms;InterlockedExchange(&rumNew,1);}
static DWORD crc32(DWORD c,const BYTE*p,int n){while(n--){c^=*p++;for(int i=0;i<8;i++)c=c>>1^(c&1?0xEDB88320:0);}return c;}
int dsRumbleReport(BYTE*o,int bt,int lo,int hi,int seq){memset(o,0,78);BYTE*c;if(bt){o[0]=0x31;o[1]=(BYTE)(seq<<4);o[2]=0x10;c=o+3;}else{o[0]=2;c=o+1;}c[0]=3;c[2]=(BYTE)hi;c[3]=(BYTE)lo;if(!bt)return 48;BYTE a=0xA2;DWORD k=~crc32(crc32(~0u,&a,1),o,74);memcpy(o+74,&k,4);return 78;}
static void dsRumble(int lo,int hi){static int seq;static OVERLAPPED w;if(dsH==INVALID_HANDLE_VALUE){if(dsW!=INVALID_HANDLE_VALUE){CloseHandle(dsW);dsW=INVALID_HANDLE_VALUE;}return;}
 if(dsW==INVALID_HANDLE_VALUE){dsW=CreateFileA(dsPath,GENERIC_WRITE,3,0,3,FILE_FLAG_OVERLAPPED,0);if(dsW==INVALID_HANDLE_VALUE)return;}
 static BYTE o[78];if(!w.hEvent)w.hEvent=CreateEventA(0,1,0,0);else if(WaitForSingleObject(w.hEvent,40)!=0&&w.Internal==0x103)return;int n=dsRumbleReport(o,dsLen>=78,lo,hi,seq++&15);ResetEvent(w.hEvent);if(!WriteFile(dsW,o,n,0,&w)&&GetLastError()!=ERROR_IO_PENDING){CloseHandle(dsW);dsW=INVALID_HANDLE_VALUE;SetEvent(w.hEvent);}}
typedef struct{WORD l,r;}XV;typedef DWORD(WINAPI*XSet)(DWORD,XV*);static XSet xset;
static void rumble(int cur){static int on=-1;LONG now=GetTickCount();
 if(on>=0&&(now-rumEnd>=0||cur!=on)){if(on<4){XV v={0,0};if(xset)xset(on,&v);}else dsRumble(0,0);on=-1;}
 if(InterlockedExchange(&rumNew,0)&&cur>=0&&now-rumEnd<0){if(cur<4){XV v={(WORD)(rumLo*257),(WORD)(rumHi*257)};if(xset)xset(cur,&v);}else dsRumble(rumLo,rumHi);on=cur;}}
static int busy(const Pad*p){return p->on&&(p->k||p->lx*p->lx+p->ly*p->ly>.09f||p->rx*p->rx+p->ry*p->ry>.09f);}
static float dead(float v,float m){return m<.24f?0:v/m*(m>1?1:(m-.24f)/.76f);}
static DWORD WINAPI loop(void*u){(void)u;XGet get=0;const char*dll[]={"xinput1_4.dll","xinput1_3.dll","xinput9_1_0.dll"};for(int i=0;i<3&&!get;i++){HMODULE m=LoadLibraryA(dll[i]);if(m){get=(XGet)(void*)GetProcAddress(m,"XInputGetState");xset=(XSet)(void*)GetProcAddress(m,"XInputSetState");}}
 dsO.hEvent=CreateEventA(0,1,0,0);Pad x[5];memset(x,0,sizeof x);int cur=-1,was=0;DWORD scan=0,rest=0,seen=0;
 for(;!quit;Sleep(4)){if(devRun)continue;DWORD t=GetTickCount();int sc=t-scan>1500||!scan;if(sc){scan=t|1;if(dsH==INVALID_HANDLE_VALUE)dsFind();}
  for(int i=0;i<4&&get;i++){if(!x[i].on&&!sc)continue;XS s;int on=get(i,&s)==0;if(on!=x[i].on)say("엑스박스 패드 %d %s",i+1,on?"연결":"끊김");x[i].on=on;if(!on){x[i].k=0;continue;}
   x[i].k=(s.b&0xF3FF)|(s.lt>90?K_LT:0)|(s.rt>90?K_RT:0);x[i].lx=ax(s.lx);x[i].ly=ax(s.ly);x[i].rx=ax(s.rx);x[i].ry=ax(s.ry);}
  dsPoll();x[4]=dsNow;
  if(cur>=0&&!x[cur].on)cur=-1;
  if(cur>=0&&busy(&x[cur]))rest=t;else if(cur<0||t-rest>=250)for(int i=0;i<5;i++)if(i!=cur&&busy(&x[i])){cur=i;rest=t;break;}
  rumble(cur);
  Pad p;memset(&p,0,sizeof p);if(cur>=0){p=x[cur];if(padPS!=(cur==4))InterlockedExchange(&padPS,cur==4);}
  int k=p.k;if(cfgSwap)k=(k&~(K_A|K_B))|(k&K_A?K_B:0)|(k&K_B?K_A:0);
  float l=sqrtf(p.lx*p.lx+p.ly*p.ly),r=sqrtf(p.rx*p.rx+p.ry*p.ry);padL[0]=dead(p.lx,l);padL[1]=dead(p.ly,l);padR[0]=dead(p.rx,r);padR[1]=dead(p.ry,r);
  int hit=k&~was;was=k;if(hit)InterlockedOr(&padHit,hit);InterlockedExchange(&padHeld,k);(void)seen;}
 rumEnd=GetTickCount();rumble(-1);dsClose();return 0;}
void padStart(void){CloseHandle(CreateThread(0,0,loop,0,0,0));}
