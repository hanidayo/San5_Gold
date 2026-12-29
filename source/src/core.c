// 게임 창·단추 목록을 읽어 포커스를 옮기고, 게임의 "눌림" 그림(빨강)으로 보여 준다. 모두 게임 주 스레드에서만 실행
#include "pad.h"
typedef uint32_t u;
#define M(a) (*(volatile u*)(u)(a))
#define I(a) (*(volatile int*)(u)(a))
#define TOP M(0x4c5de0)      // 맨 위 창
// 제작자가 덧붙인 구역은 판·버전마다 자리가 달라 이름으로 찾음
#include "syms.h"
static u symAt[SYMS],fishLo,fishHi;static int fishOk,titleOk;
static u sec(const char*nm,u*sz){BYTE*b=(BYTE*)0x400000;IMAGE_NT_HEADERS*h=(void*)(b+((IMAGE_DOS_HEADER*)b)->e_lfanew);IMAGE_SECTION_HEADER*s=IMAGE_FIRST_SECTION(h);for(int i=0;i<h->FileHeader.NumberOfSections;i++)if(!strncmp((char*)s[i].Name,nm,8)){*sz=s[i].Misc.VirtualSize;return 0x400000+s[i].VirtualAddress;}return *sz=0;}
static u secAt(const char*nm){u z;return sec(nm,&z);}
static int hx(char c){return c<='9'?c-'0':c-'a'+10;}
static u scan(u lo,u sz,const char*p){int k=0,m[64];for(;p[2*k]&&k<64;k++)m[k]=p[2*k]=='?'?-1:hx(p[2*k])*16+hx(p[2*k+1]);u at=0;const BYTE*b=(BYTE*)lo;for(u i=0;i+k<=sz;i++){int q=0;while(q<k&&(m[q]<0||b[i+q]==m[q]))q++;if(q==k){if(at)return 0;at=lo+i;}}return at;} // 꼭 하나일 때만
static void sections(void){static int d;if(d)return;d=1;u tz,fz;u t=sec(".title",&tz);fishLo=sec(".fish",&fz);fishHi=fishLo+fz;int bad[SYMS]={0};
 for(unsigned i=0;i<sizeof symSig/sizeof*symSig;i++){int y=symSig[i].sym,ti=y>=T_BA8;u lo=ti?t:fishLo,z=ti?tz:fz;if(!lo)continue;u a=scan(lo,z,symSig[i].pat);if(!a)continue;if(symSig[i].off!=255)a=M(a+symSig[i].off);if(a<lo||a>=lo+z+4096||(symAt[y]&&symAt[y]!=a)){bad[y]=1;continue;}symAt[y]=a;}
 fishOk=titleOk=1;for(int y=0;y<SYMS;y++)if(!symAt[y]||bad[y]){if(y>=T_BA8)titleOk=0;else fishOk=0;say("자리를 찾지 못함: %s %d",y>=T_BA8?"메뉴":"낚시",y);}if(!titleOk)for(int y=T_BA8;y<SYMS;y++)symAt[y]=0x4c5de0;}
#define FX(y) symAt[y]
#define TX(y) symAt[y]
static int base; // 게임이 한 겹 쥔 채 도는 화면(낚시 등)에서는 그만큼 빼고 봄
#define DRAWING (I(0x4b43a4)>base)  // 0이면 게임이 그리는 중이 아님
#define BTN M(0x4c35c8)      // 게임이 기억하는 마우스 단추
#define SCR 0x4c5dd8
#define TC __attribute__((thiscall))
enum{T_PUSH,T_TOGGLE,T_ROW,T_CITY,T_MENU,T_SPOT,T_WATER};
enum{H_WIN=0x48ed25,H_PUSH=0x4741f0,H_PUSH2=0x48e828,H_TOGGLE=0x474e80,H_SCROLL=0x475f40,H_MAP=0x4674b0,H_LIST=0x4799a0,H_NUM=0x410040,H_MENU=0x40f2c0,H_INFO=0x4699b0,H_CITY=0x47ce30,H_BAT=0x42d8e0};
enum{P_OK=0x3680,P_STOP=0x39a0,P_SWAP=0xa5e0};
typedef struct{int x,y,w,h,type;u obj,win;int id,pic,zone;}It;
static It it[400];static int n,cur=-1,mode,zones,busyScroll;static u listWin,numWin,mapWin;
static int lx,ly;static POINT realAt,setAt;static float fx,fy;static DWORD lastT,downT,upT,repT,wheelT;static int down,downBtn,repDir,repN;static u painted,paintedWin;static int paintedRow=-1;
static It keep;static struct{u win,vt,obj;int id,type;}memo[32];static int memoAt;static u prevTop;
int devRun;volatile int devGo=-1;
int coreActive(void){return mode;}int coreHideCursor(void){return mode==1;}
static HWND hwnd(void){return(HWND)M(0x4c5090+4*M(0x4c61cc));}
static int LW(void){int w=I(0x4bd538);return w>=320&&w<=4096?w:800;}static int LH(void){int h=I(0x4bd53c);return h>=200&&h<=4096?h:592;}
// ── 이 판의 게임이 맞는지: 쓰는 함수들의 첫 부분을 확인 ──
static const struct{u at;BYTE b[8];}sig[]={{0x48e828,{0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x56}},{0x48eeb5,{0x55,0x8b,0xec,0x83,0xec,0x10,0x56,0x57}},{0x48ef53,{0xa1,0xa4,0x43,0x4b,0,0xff,5,0xa4}},{0x48ef3c,{0x83,0x3d,0xa4,0x43,0x4b,0,0,0x7e}},{0x48f0b0,{0x55,0x8b,0xec,0x83,0xec,0x10,0x56,0x6a}},{0x48f124,{0x55,0x8b,0xec,0x56,0x8b,0x75,8,0x85}},{0x48ed25,{0x55,0x8b,0xec,0x83,0xec,0x24,0x53,0x56}},{0x474e80,{0x83,0xec,8,0x8b,0x44,0x24,0x0c,0x53}},{0x4741f0,{0x56,0x8b,0xf1,0x8b,0x46,0x34,0x85,0xc0}},{0x4674b0,{0x83,0xec,0x10,0x53,0x56,0x57,0x8b,0xf9}},{0x4772d0,{0x51,0x53,0x55,0x56,0x8b,0xf1,0x57,0x6a}},{0x480880,{0x8b,0x44,0x24,4,0x85,0xc0,0x74,5}}};
int coreCheck(void){for(unsigned i=0;i<sizeof sig/sizeof*sig;i++)if(IsBadReadPtr((void*)sig[i].at,8)||memcmp((void*)sig[i].at,sig[i].b,8)){say("게임 코드가 다름: %06X",sig[i].at);return 0;}return 1;}
// ── 목록 모으기 ──
static u handler(u o){if(o<0x10000||IsBadReadPtr((void*)o,0x48))return 0;u v=M(o);if(v<0x10000||IsBadReadPtr((void*)v,32))return 0;return M(v+4);}
static void add(int x,int y,int w,int h,int type,u obj,u win,int id,int pic,int zone){if(n>=400||w<=0||h<=0||w>2000||h>2000)return;int cx=x+w/2,cy=y+h/2;if(cx<0||cy<0||cx>=LW()||cy>=LH())return;it[n++]=(It){x,y,w,h,type,obj,win,id,pic,zone};}
static void origin(u w,int*x,int*y){*x=I(w+8)+I(w+0x28);*y=I(w+12)+I(w+0x2c);int g=0;for(u p=M(w+0x18);p&&g<8&&!IsBadReadPtr((void*)p,0x30);p=M(p+0x18),g++){*x+=I(p+8);*y+=I(p+12);}}
static void kids(u w,int zone,int depth){int ox,oy,g=0;origin(w,&ox,&oy);
 for(u c=M(w+0x44);c&&g<300;c=M(c+0x20),g++){u h=handler(c);if(!h)break;if(!(M(c+0x24)&2)&&(M(c+4)&0xf000)==0xf000)continue;
  if((M(c+4)&0xf000)==0xf000){if(depth<3)kids(c,zone,depth+1);continue;}
  if(M(c)==0x499a80&&I(c+16)<=40&&I(c+20)<=40){add(ox+I(c+8),oy+I(c+12),I(c+16),I(c+20),T_SPOT,c,w,I(c+4)&0xfff,-1,zone);continue;} // 등록 화면의 능력치 ▲▼
  int push=h==H_PUSH||h==H_PUSH2,tog=h==H_TOGGLE;if(!push&&!tog)continue;
  int pic=-1;if(h!=H_PUSH2){if(!(M(c+0x24)&2)||!I(c+0x34))continue;pic=I(c+0x28);}
  add(ox+I(c+8),oy+I(c+12),I(c+16),I(c+20),push?T_PUSH:T_TOGGLE,c,w,I(c+4)&0xfff,pic,zone);}}
static int covered(int x,int y,u upto){int g=0;for(u w=TOP;w&&w!=upto&&g<32;w=M(w+0x20),g++){if(!handler(w))return 1;int ox,oy;origin(w,&ox,&oy);if((M(w+0x24)&2)&&x>=ox&&y>=oy&&x<ox+I(w+16)&&y<oy+I(w+20))return 1;}return 0;}
// 선택 메뉴: 게임의 "이 점은 몇 번째 줄인가" 판정 함수를 훑어 누를 수 있는 곳을 모두 찾음(화면마다 배치가 달라도 됨)
static struct{int x0,y0,x1,y1,id;}area[80];static int areas;static u areaKey[6];static DWORD areaT;
static int isFace(u w){return !IsBadReadPtr((void*)M(w),32)&&M(M(w)+0x18)==0x483830&&*(BYTE*)0x4838d7==0xe8;} // 얼굴 고르기
static int scanHit(u w,int kind,int x,int y,int ox,int oy){if(kind==2)return((TC int(*)(u,int,int))(0x4838dc+I(0x4838d8)))(w,x-ox,y-oy);if(!kind)return((TC int(*)(u,int,int))0x40efc0)(w,x,y);int p[2]={x-ox,y-oy};int r=((int(*)(int*))0x46d760)(p);return((int(*)(int))0x480310)(r)?0xffff:r;}
static void menuRows(u w,int zone,int kind){sections();u key[6]={w,M(w+0x8c),M(w+0x90),M(TX(T_BB0)),M(TX(T_BAC)),(u)I(w+20)};
 if(memcmp(key,areaKey,sizeof key)||GetTickCount()-areaT>700){memcpy(areaKey,key,sizeof key);areaT=GetTickCount();areas=0;int ox,oy;origin(w,&ox,&oy);int X0=ox,Y0=oy,x1=ox+I(w+16),y1=oy+I(w+20);if(ox<0)ox=0;if(oy<0)oy=0;if(x1>LW())x1=LW();if(y1>LH())y1=LH();
  for(int y=oy+2;y<y1;y+=4)for(int x=ox+2;x<x1;x+=4){int r=scanHit(w,kind,x,y,X0,Y0);if(r==0xffff||r==-1)continue;int k=0;while(k<areas&&area[k].id!=r)k++;if(k==areas){if(areas==80)continue;area[areas].x0=area[areas].x1=x;area[areas].y0=area[areas].y1=y;area[areas++].id=r;}else{if(x<area[k].x0)area[k].x0=x;if(x>area[k].x1)area[k].x1=x;if(y>area[k].y1)area[k].y1=y;}}}
 for(int k=0;k<areas;k++)add(area[k].x0-2,area[k].y0-2,area[k].x1-area[k].x0+4,area[k].y1-area[k].y0+4,kind?T_SPOT:T_MENU,w,w,area[k].id,-1,zone);}
// ── 낚시: 창 목록에 없는 별도 화면이라 칸 좌표를 직접 넣음 ──
#define FS FX(F_STATE)
static u fishTop;static DWORD fishIdle,fishIn;
static int fishing(void){sections();if(!fishOk)return 0;u p=(u)GetWindowLongA(hwnd(),GWL_WNDPROC);return p>=fishLo&&p<fishHi;} // 낚시 중에는 창 처리 함수가 낚시 구역에 있음
int fishState(void){return fishTop?I(FS):-1;}
static void fishItems(void){int nw=I(FX(F_BTNW))!=32; /* 12월 28일 판부터 칸 배치가 다름 */int ox=I(FX(F_OX)),oy=I(FX(F_OY)),st=I(FS);zones=1;if(st&&st<0x100)fishIdle=GetTickCount()-(st==5&&M(FX(F_BOOK))?1000:0); /* 0x100 이상은 들어올 때의 준비 상태 */
 if(st==5){if(M(FX(F_BOOK))){int c=I(FX(F_BOOKN));for(int i=0;i<c&&i<40;i++)add(ox+0x12+i/12*0x94,oy+0x26+i%12*20,0x92,20,T_SPOT,FS,FS,0x700+i,-1,0);}return;}
 for(int y=0;y<7;y++)for(int x=0;x<11;x++){int px=x*40+24,py=y*38+22;if(((BYTE(*)(int,int))FX(F_WATER))(px+8,py+8)&255)add(ox+8+px-20,oy+8+py-19,40,38,T_WATER,FS,FS,0x500+y*16+x,-1,0);}
 for(int i=0;i<5;i++)add(ox+0x1d0+i*(nw?55:52),oy+0x4a,44,44,T_SPOT,FS,FS,0x100+i,-1,0);
 for(int i=0;i<18;i++)add(ox+0x1d0+i%6*44,oy+0x92+i/6*44,44,44,T_SPOT,FS,FS,0x200+i,-1,0);
 for(int k=0;k<3;k++){int c=I(FX(F_BOXC)+k*4),m=I(FX(F_BOXN)+k*4),x=I(FX(F_BOXX)+k*4);BYTE*p=((BYTE*(*)(int))FX(F_LIST))(k);if(c>0&&c<9)for(int i=0;i<m&&i<40;i++)if(p[i*8]<0xfe)add(ox+x+i%c*34,oy+0x134+i/c*26,34,26,T_SPOT,FS,FS,0x300+k*64+i,-1,0);}
 for(int i=0;i<4;i++)add(ox+I(FX(F_BTNX)+i*4),oy+0x1e6,I(FX(F_BTNW)+i*4),30,T_SPOT,FS,FS,0x800+i,-1,0);
 add(ox+(nw?0x290:0x298),oy+0x1e6,nw?72:64,30,T_SPOT,FS,FS,0x600,GetTickCount()-fishIdle>1300?P_STOP:-1,0);}
static void collect(void){n=0;zones=0;listWin=numWin=mapWin=0;int g=0;
 if(fishTop&&TOP==fishTop){fishItems();return;}
 if(TOP&&!IsBadReadPtr((void*)TOP,0x48)&&(M(TOP)==0x4992c8||M(TOP)==0x4993c0)){ // 회의: 신하를 가리켜 의견을 듣고 고름
  for(u w=TOP;w&&g<3;w=M(w+0x20),g++){if(!handler(w))break;if(M(w)!=0x4992c8)continue;int ox=I(w+0x28),oy=I(w+0x2c),bx,by;origin(w,&bx,&by);ox=bx;oy=by;for(int i=0;i<8;i++){short*a=(short*)(w+0x164+i*0x28);if(a[0]!=0x7fff&&a[2]!=-1)add(ox+a[0],oy+a[1],32,48,T_SPOT,w,w,0x700+i,-1,0);}if(n){zones=1;return;}break;}
  g=0;}
 for(u w=TOP;w&&g<32;w=M(w+0x20),g++){u h=handler(w);if(!h)break;int was=n;
  if(h==H_NUM&&!numWin)numWin=w;
  if(h==H_LIST&&!listWin){listWin=w;int ox,oy;origin(w,&ox,&oy);int first=I(w+0x5c0),vis=I(w+0x5c8),tot=I(w+0x5d0);if(vis>0&&vis<64&&first>=0&&tot>0&&tot<5000)for(int i=0;i<vis&&first+i<tot;i++)add(ox+I(w+0xa8),oy+I(w+0xac)+i*20,I(w+0xb0),20,T_ROW,w,w,first+i,-1,zones);}
  if(h==H_MENU){menuRows(w,zones,0);}
  else kids(w,zones,0);
  if(h==H_INFO||h==H_CITY)menuRows(w,zones,1);
  if(h==H_WIN&&isFace(w))menuRows(w,zones,2);
  if(h==H_WIN&&M(M(w)+0x18)==M(0x4998f8+0x18)&&M(M(w)+0x1c)!=0&&(M(w)==0x4998f8)&&I(w+16)==800&&n==was){static const short b[6][3]={{466,40,0},{520,40,0},{572,68,0},{654,38,0},{704,42,0},{652,112,1}}; // 사운드 모드(새 화면)
   for(int i=0;i<20;i++)add(43+i/10*185,99+(int)(i%10*40.35),168,38,T_SPOT,w,w,0x700+i,-1,zones);for(int i=0;i<6;i++)add(b[i][0],b[i][2]?532:254,b[i][1],b[i][2]?36:30,T_SPOT,w,w,0x720+i,-1,zones);}
  if(h==H_BAT&&M(M(w)+0x1c)==0x42e240&&I(w+0x94)>0&&I(w+0x94)<=40){int ox,oy;origin(w,&ox,&oy);for(int i=0;i<I(w+0x94);i++)add(ox+4,oy+16+i*20,I(w+0x168),20,T_MENU,w,w,I(w+0x98)+i,-1,zones);}
  if(h==H_MAP&&(M(w+0x24)&2)){int ox,oy,city=I(0x4ab32c);origin(w,&ox,&oy);if(city>=1&&city<=32&&n>was+10){add(ox+0xbf,oy+0x98,20,20,T_SPOT,w,w,1,-1,zones);add(ox+0xbf,oy+0xad,20,20,T_SPOT,w,w,2,-1,zones);}} // 낚싯대 · 상(인)
  if(n>was)zones++;
  if(h==H_MAP&&!mapWin){mapWin=w;was=n;int sx=I(0x4be540)*16,sy=I(0x4be544);for(int c=1;c<48;c++){u e=0x4acd90+c*32;int x=*(short*)(e+0x18)-sx,y=*(short*)(e+0x1a)-sy;int v=x+16,q=y+16;if(v<0||q<0||v>=LW()||q>=LH()||covered(v,q,w))continue;int ox,oy;origin(w,&ox,&oy);int hid=v>=ox&&q>=oy&&v<ox+I(w+16)&&q<oy+I(w+20);if(hid&&(was<13||it[0].win!=w))continue;add(x,y,32,32,T_CITY,w,w,c,hid?-2:-1,zones);}if(n>was)zones++;}
  if(M(w+0x24)&0x2000)break;}}
// ── 포커스 그림 ──
static int byPic(int pic){if(n&&handler(it[0].win)==H_NUM)pic=pic==P_OK?0x6780:pic==P_STOP?0x6aa0:pic;for(int i=0;i<n;i++)if(it[i].pic==pic&&it[i].win==it[0].win)return i;return -1;}
static void draw(u win,u b,int on){u ctx=((u(*)(void))0x48f0b0)();((TC void(*)(u))0x48eeb5)(win);((TC void(*)(u))0x48ef53)(SCR);((TC void(*)(u,int))M(M(b)+0x14))(b,on);((TC void(*)(u))0x48ef3c)(SCR);((void(*)(u))0x48f124)(ctx);}
static void drawRow(u w,int row,int on){u a=M(w+0x5ec);if(!a||IsBadWritePtr((void*)(a+row*4),4))return;u old=M(a+row*4);if(on)M(a+row*4)=1;u ctx=((u(*)(void))0x48f0b0)();((TC void(*)(u))0x48eeb5)(w);((TC void(*)(u))0x48ef53)(SCR);((TC void(*)(u,int))0x4772d0)(w,row);((TC void(*)(u))0x48ef3c)(SCR);((void(*)(u))0x48f124)(ctx);M(a+row*4)=old;}
static void drawMenu(u w,int row,int on){if(handler(w)==H_BAT){M(w+0x9c)=on?row:0xffff;u ctx=((u(*)(void))0x48f0b0)();((TC void(*)(u))0x48eeb5)(w);((TC void(*)(u))0x48ef53)(SCR);((TC void(*)(u,int))0x42e160)(w,row);((TC void(*)(u))0x48ef3c)(SCR);((void(*)(u))0x48f124)(ctx);return;}
 if(row<I(w+0x90)||row>=I(w+0x90)+I(w+0x8c)){M(w+0x80)=0xffff;return;}M(w+0x80)=on?row:0xffff;u ctx=((u(*)(void))0x48f0b0)();((TC void(*)(u))0x48eeb5)(w);((TC void(*)(u))0x48ef53)(SCR);((TC void(*)(u,int))0x40f080)(w,row);((TC void(*)(u))0x48ef3c)(SCR);((void(*)(u))0x48f124)(ctx);}
static void rowDraw(u w,int row,int on){if(handler(w)==H_MENU||handler(w)==H_BAT)drawMenu(w,row,on);else drawRow(w,row,on);}
static int alive(u obj){for(int i=0;i<n;i++)if(it[i].obj==obj)return 1;return 0;}
// 가려진 창의 단추는 바로 못 지우므로 적어 두었다가 다시 보일 때 지움
static struct{u obj,win;}stale[16];static int staleAt;
static void sweep(u keepObj){if(!DRAWING&&!down&&!(BTN&3)&&GetTickCount()-upT>250)for(int i=0;i<n;i++)if(it[i].type==T_PUSH&&it[i].win==it[0].win&&it[i].pic>=0&&it[i].obj!=painted&&(M(it[i].obj+0x24)&3)==3){M(it[i].obj+0x24)&=~1u;draw(it[i].win,it[i].obj,0);}for(int i=0;i<16;i++)if(stale[i].obj&&alive(stale[i].obj)){u o=stale[i].obj;stale[i].obj=0;if(o!=keepObj&&(M(o+0x24)&1)){M(o+0x24)&=~1u;draw(stale[i].win,o,0);}}}
static void unpaint(void){if(!painted)return;if(paintedRow<0&&(DRAWING||!alive(painted))){stale[staleAt&15].obj=painted;stale[staleAt++&15].win=paintedWin;}else if(!DRAWING&&alive(painted)){if(paintedRow>=0)rowDraw(painted,paintedRow,0);else if(M(painted+0x24)&1){M(painted+0x24)&=~1u;draw(paintedWin,painted,0);}}painted=0;paintedRow=-1;}
static u rowTop=~0u;
static void paint(void){if(cur<0||mode!=1){unpaint();return;}It*f=&it[cur];int row=f->type==T_ROW||f->type==T_MENU?f->id:-1;if(f->type==T_ROW&&byPic(P_OK)>=0)row=-2;
 if(painted&&(painted!=f->obj||paintedRow!=row))unpaint();
 if(f->type==T_PUSH){if(down&&painted==f->obj)return;if(!(M(f->obj+0x24)&1)){M(f->obj+0x24)|=1;draw(f->win,f->obj,1);}painted=f->obj;paintedWin=f->win;paintedRow=-1;}
 else if(f->type==T_MENU){if(painted!=f->obj||M(f->obj+(handler(f->obj)==H_BAT?0x9c:0x80))!=(u)row)drawMenu(f->obj,row,1);painted=paintedWin=f->obj;paintedRow=row;}
 else if(f->type==T_ROW&&byPic(P_OK)>=0){} // 여러 명 고르기: 진짜 체크와 헷갈리지 않게 점만
 else if(f->type==T_ROW){static DWORD rt;if(painted!=f->obj||paintedRow!=row||rowTop!=M(f->obj+0x5c0)||GetTickCount()-rt>300){rt=GetTickCount();drawRow(f->obj,row,1);rowTop=M(f->obj+0x5c0);}painted=paintedWin=f->obj;paintedRow=row;}}
// ── 입력 넣기 ──
static LPARAM at(void){double s;int ox,oy;hudRect(hwnd(),LW(),LH(),&s,&ox,&oy);return MAKELPARAM(ox+(int)(lx*s),oy+(int)(ly*s));}
static void press(int right){if(down)return;down=1;downBtn=right;downT=GetTickCount();PostMessageA(hwnd(),right?WM_RBUTTONDOWN:WM_LBUTTONDOWN,right?MK_RBUTTON:MK_LBUTTON,at());}
static void release(void){if(!down)return;down=0;upT=GetTickCount();PostMessageA(hwnd(),downBtn?WM_RBUTTONUP:WM_LBUTTONUP,0,at());}
static void key(int vk){UINT sc=MapVirtualKeyA(vk,0);PostMessageA(hwnd(),WM_KEYDOWN,vk,1|sc<<16);PostMessageA(hwnd(),WM_KEYUP,vk,0xC0000001|sc<<16);}
static void wheel(int d){POINT p;LPARAM l=at();p.x=(short)LOWORD(l);p.y=(short)HIWORD(l);ClientToScreen(hwnd(),&p);PostMessageA(hwnd(),WM_MOUSEWHEEL,MAKEWPARAM(0,(short)(d*120)),MAKELPARAM(p.x,p.y));}
static int classic(void);
static void focus(int i){cur=i;if(i>=0){keep=it[i];lx=it[i].x+it[i].w/2;ly=it[i].y+it[i].h/2;}}
static void toReal(void){double s;int ox,oy;hudRect(hwnd(),LW(),LH(),&s,&ox,&oy);POINT p={ox+(int)((lx+.5)*s),oy+(int)((ly+.5)*s)};ClientToScreen(hwnd(),&p);SetCursorPos(p.x,p.y);setAt=realAt=p;}
// 게임의 마우스 오버 색: 화면 층이 WM_MOUSEMOVE 로만 위치를 알므로 포커스 자리를 알려 줌. 진짜 마우스의 것은 패드 중에 가려 냄(main.c)
static u hovObj;static DWORD hovT;static LPARAM hovAt;
static void hover(int reset){u o=!reset&&mode==1&&!classic()&&cur>=0&&cur<n&&it[cur].type==T_TOGGLE&&!down?it[cur].obj:0;LPARAM l=o?at():0;DWORD t=GetTickCount();if(!reset&&o==hovObj&&l==hovAt&&(!o||t-hovT<500))return;if(reset||!o)PostMessageA(hwnd(),WM_MOUSELEAVE,OURS,0);else PostMessageA(hwnd(),WM_MOUSEMOVE,OURS,l);hovObj=o;hovAt=l;hovT=t;}
static void setMode(int m){if(m==mode)return;if(m==1||hovObj)hover(1);release();if(mode==1)unpaint();mode=m;if(m==2){if(lx<=0&&ly<=0){lx=LW()/2;ly=LH()/2;}fx=lx;fy=ly;toReal();SetCursor(LoadCursorA(0,(LPCSTR)IDC_ARROW));}if(m==1)SetCursor(0);}
// ── 전장: 32px 칸 단위 이동. 화면 밖 칸으로 가면 가장자리에 커서를 두어 게임이 지도를 넘기게 함 ──
#define BAT 0x4baed8
static int gx=-1,gy,gridOn,popSel; // popSel: 부대 명령창에서 단추 쪽을 고르는 중(X 로 지도와 오감)
static int popBoth(void){return n&&TOP&&handler(TOP)==H_BAT&&M(M(TOP)+0x1c)==0x42e600&&I(TOP+0x8c);}
static int inBattle(void){return TOP&&handler(TOP)==H_BAT&&(!n||(popBoth()&&!popSel))&&I(BAT+0x2c)>4&&I(BAT+0x2c)<=40&&I(BAT+0x30)>4&&I(BAT+0x30)<=40;}
// 칸 표시: 0x400·0x800 고를 수 없는 어두운 칸, 8 부대 있음(안개에 가린 적은 게임이 이미 빼고 알려 줌)
static WORD cell[24][25];static int bright;static DWORD cellT,cellKey;
static int mine(int x,int y);
static void cells(int force){DWORD t=GetTickCount();if(!force&&t-cellT<120)return;cellT=t;if(*(BYTE*)0x43a36e!=0xe8)return;int(*f)(int,int,int)=(void*)(0x43a373+I(0x43a36f));DWORD k=5381;bright=0;int dep=TOP&&M(TOP)==0x499508;
 for(int y=0;y<24;y++)for(int x=0;x<25;x++){int v=f(x,y,0)&0xffff;if(dep&&(v&8))v|=0x400;cell[y][x]=v;int b=!(v&0xc00);bright+=b;k=k*33+b;}
 static int was;int first=dep&&!was;was=dep;if(!bright&&first&&gx>=0&&!(cell[gy][gx]&0x4000)){int bx=-1,by=0,d=1<<30;for(int y=0;y<24;y++)for(int x=0;x<25;x++)if(cell[y][x]&0x4000){int q=(x-gx)*(x-gx)+(y-gy)*(y-gy);if(q<d){d=q;bx=x;by=y;}}if(bx>=0){gx=bx;gy=by;}} // 배치할 곳이 화면 밖
 if(k!=cellKey){cellKey=k;if(bright&&bright<600&&gx>=0&&(cell[gy][gx]&0xc00)&&(dep||bright<=12||!mine(gx,gy))){int bx=gx,by=gy,d=1<<30;for(int y=0;y<24;y++)for(int x=0;x<25;x++)if(!(cell[y][x]&0xc00)){int q=(x-gx)*(x-gx)+(y-gy)*(y-gy);if(q<d){d=q;bx=x;by=y;}}gx=bx;gy=by;}}}
static int mine(int x,int y){int id=((int(*)(int,int))0x43b950)(x,y);return id>=0&&id<0x1000&&((int(*)(int))0x402260)(id)==I(0x4ab32c);}
static void nextUnit(int dir);static int selX=-1,selY; // 명령 중인 부대 자리
static int nextFoe(int dir){if(selX<0||selX>24)return 0;int me=-1,best=-1,wrap=-1;
#define KEY(x,y) ((abs((x)-selX)+abs((y)-selY))*1000+(y)*25+(x))
 if((cell[gy][gx]&8)&&!mine(gx,gy))me=KEY(gx,gy);for(int y=0;y<24;y++)for(int x=0;x<25;x++)if((cell[y][x]&8)&&!mine(x,y)){int k=KEY(x,y);if(me<0||(dir>0?k>me:k<me))if(best<0||(dir>0||me<0?k<best:k>best))best=k;if(wrap<0||(dir>0?k<wrap:k>wrap))wrap=k;}
 if(best<0)best=wrap;if(best<0)return 0;best%=1000;gx=best%25;gy=best/25;return 1;}
static void nextUnit(int dir){cells(1);if(popBoth()&&nextFoe(dir))return;int only=0;for(int y=0;y<24;y++)for(int x=0;x<25;x++)if(bright<600&&(cell[y][x]&0xc08)==8)only=1; // 고르는 중이면 고를 수 있는 부대만
 int own=0;if(!only)for(int y=0;y<24;y++)for(int x=0;x<25;x++)if((cell[y][x]&8)&&mine(x,y))own=1; // 명령할 부대를 찾는 중이면 우리 부대만
 int me=-1,best=-1,wrap=-1,bx=0,by=0,wx=0,wy=0;for(int pass=0;pass<2;pass++)for(int y=0;y<24;y++)for(int x=0;x<25;x++){if(!(cell[y][x]&8)||(only&&(cell[y][x]&0xc00))||(own&&!mine(x,y)))continue;int id=((int(*)(int,int))0x43b950)(x,y);if(!pass){if(x==gx&&y==gy)me=id;continue;}
   if(me>=0&&id==me)continue;if(me<0||(dir>0?id>me:id<me)){if(best<0||(dir>0?id<best:id>best)){best=id;bx=x;by=y;}}if(wrap<0||(dir>0?id<wrap:id>wrap)){wrap=id;wx=x;wy=y;}}
 if(best>=0){gx=bx;gy=by;}else if(wrap>=0){gx=wx;gy=wy;}}
static void gridMove(int dx,int dy){gx+=dx;gy+=dy;if(gx<0)gx=0;if(gx>24)gx=24;if(gy<0)gy=0;if(gy>23)gy=23;}
// 지도 한 줄 밀기: 게임이 마우스 휠에서 쓰는 것과 같은 차례. 1 위 2 아래 4 오른쪽 8 왼쪽
static void mapScroll(int d){u ctx=((u(*)(void))0x48f0b0)();((TC void(*)(u))0x48ef53)(SCR);int w=((int(*)(void))0x439810)()&15;((void(*)(int))0x439850)(w);((TC void(*)(u,int))0x4396c0)(BAT,d);((void(*)(int))0x4398a0)(w);((TC void(*)(u))0x48ef3c)(SCR);((void(*)(u))0x48f124)(ctx);}
static void gridPlace(void){int ox=I(BAT+0x34),oy=I(BAT+0x38),c=I(BAT+0x2c),r=I(BAT+0x30);if(gx<0){gx=ox+c/2;gy=oy+r/2;cells(1);int e=0;for(int y=0;y<24;y++)for(int x=0;x<25;x++)if((cell[y][x]&8)&&mine(x,y))e=1;if(e&&M(TOP)==0x499508)nextUnit(1);}
 static DWORD st;DWORD now=GetTickCount();if(!DRAWING&&now-st>=45){int d=gy<oy&&oy>0?1:gy>=oy+r&&oy+r<24?2:0;if(gx<ox&&ox>0)d|=8;else if(gx>=ox+c&&ox+c<25)d|=4;if(d){st=now;mapScroll(d);ox=I(BAT+0x34);oy=I(BAT+0x38);}}
 int x=gx-ox,y=gy-oy;lx=x<0?4:x>=c?c*32-4:x*32+(x?14:17);ly=y<0?40:y>=r?r*32+40:48+y*32+14;}
// ── 이동 ──
#define FIRSTROW(f) (I((f)->obj+0x90))
static int same(const It*a,const It*b){return a->type==b->type&&a->obj==b->obj&&(a->type==T_PUSH||a->type==T_TOGGLE||a->id==b->id);}
static int find(const It*f){for(int i=0;i<n;i++)if(same(&it[i],f))return i;return -1;}
static void remember(void){if((keep.type==T_TOGGLE&&handler(keep.win)==H_LIST)||!keep.obj||(keep.win==FS&&keep.id==0x600)||(keep.type==T_MENU&&handler(keep.obj)==H_BAT))return;for(int i=0;i<32;i++)if(memo[i].win==keep.win){memo[i].obj=keep.obj;memo[i].id=keep.id;memo[i].type=keep.type;return;}int i=memoAt++&31;memo[i].win=keep.win;memo[i].obj=keep.obj;memo[i].id=keep.id;memo[i].type=keep.type;}
static int home(void){int f=I(0x4ab32c);return f>=1&&f<=32?((int(*)(int))0x440450)(f):-1;} // 지금 세력의 본거지 도시
static int byId(int id);static int pageList(void);
static int hbar(int*x,int*y,int*w){if(!listWin||!n||it[0].win!=listWin||zones>1)return 0;int ox,oy,g=0;origin(listWin,&ox,&oy);for(u c=M(listWin+0x44);c&&g<60;c=M(c+0x20),g++){if(!handler(c))break;if(M(c)==0x499110&&I(c+16)>100&&I(c+20)>0&&I(c+20)<40){*x=ox+I(c+8);*y=oy+I(c+12);*w=I(c+16);return 1;}}return 0;} // 목록의 가로 스크롤 막대
static int start(void){for(int m=0;m<32;m++)if(memo[m].win&&memo[m].win==it[0].win)for(int i=0;i<n;i++)if(it[i].win==memo[m].win&&it[i].id==memo[m].id&&it[i].type==memo[m].type)return i;
 if(M(it[0].win)==0x4992c8)for(int i=0;i<n;i++)if(it[i].id==0x702)return i;
 if(it[0].win==FS){for(int i=0;i<n;i++)if(it[i].id==0x500+3*16+6)return i;return 0;}
 if(it[0].win==mapWin)for(int i=0;i<n;i++)if(it[i].win==mapWin&&it[i].id==0x100&&it[i].type==T_PUSH)return i;
 if(it[0].win==mapWin)for(int i=0;i<n;i++)if(it[i].type==T_CITY&&it[i].id==home())return i;
 for(int i=0;i<n;i++)if(it[i].type==T_ROW&&it[i].win==it[0].win)return i;
 if(isFace(it[0].win))for(int i=0;i<n;i++)if(it[i].type==T_SPOT)return i;
 if(M(it[0].win)==0x499538&&byId(0x200)>=0)return byId(0x200); // 부대 방향
 if(pageList())return byId(0x300);
 if(handler(it[0].win)==H_CITY)for(int i=0;i<n;i++)if(it[i].type==T_PUSH&&it[i].id==0x100)return i; // 군주 고르기: 첫 군주부터
 if(handler(it[0].win)==H_INFO&&byPic(P_SWAP)>=0){for(int i=0;i<n;i++)if(it[i].type==T_SPOT&&it[i].id==home())return i;}
 int b=0;for(int i=1;i<n&&it[i].zone==it[0].zone;i++)if(it[i].y<it[b].y-6||(abs(it[i].y-it[b].y)<=6&&it[i].x<it[b].x))b=i;return b;}
static int go(int from,int dx,int dy){It*f=&it[from];int fx2=2*f->x+f->w,fy2=2*f->y+f->h,b=-1;double best=1e18;
 for(int pass=0;pass<2&&b<0;pass++)for(int i=0;i<n;i++){if(i==from||it[i].zone!=f->zone)continue;double ax=2*it[i].x+it[i].w-fx2,ay=2*it[i].y+it[i].h-fy2,al=dx?ax*dx:ay*dy,pe=fabs(dx?ay:ax);
  // 옆으로는 같은 줄, 위아래로는 겹치는 칸을 먼저 고름
  int over=dx?(it[i].y<f->y+f->h&&f->y<it[i].y+it[i].h):(it[i].x<f->x+f->w&&f->x<it[i].x+it[i].w);double c;
  if(!pass){if(al<=4||(!over&&pe>al*(dx&&f->type!=T_SPOT?1.0:2.5)))continue;c=al+(over?0:pe*2+40);}else{if(al>=-4||!over)continue;c=al+pe*3;}
  if(c<best){best=c;b=i;}}
 return b;}
static void foldFor(int city);
static int pageList(void){return n>14&&it[0].win>0xffff&&I(it[0].win+16)>=LW()&&byId(0x300)>=0&&byId(0x320)>=0&&byId(0x342)>=0;} // 편집용 큰 목록
static int pageEnd(int dy){int a=-1;for(int i=0;i<n;i++)if(it[i].type==T_PUSH&&it[i].id>=0x300&&it[i].id<0x320&&(a<0||(dy>0?it[i].id>it[a].id:it[i].id<it[a].id)))a=i;return a;}
static void move(int dx,int dy){if(!n)return;if(cur<0){focus(start());return;}It*f=&it[cur];
 if(dy&&pageList()&&f->type==T_PUSH&&f->id>=0x300&&f->id<0x320&&cur==pageEnd(dy)&&n>=14&&byId(0x30c)>=0){wheel(-dy);return;}
 if(f->type==T_ROW&&dy){int j=cur+dy;if(j>=0&&j<n&&it[j].type==T_ROW&&it[j].obj==f->obj){focus(j);return;}u w=f->obj;int first=I(w+0x5c0),vis=I(w+0x5c8),tot=I(w+0x5d0);if(dy>0?first+vis<tot:first>0){wheel(-dy);busyScroll=dy;wheelT=GetTickCount();return;}}
 int j=go(cur,dx,dy);if(j<0&&f->type==T_ROW&&dy)for(int i=0;i<n;i++)if(it[i].win==f->win&&it[i].type!=T_ROW&&it[i].zone!=9&&(j<0||(dy>0?it[i].y>it[j].y:it[i].y<it[j].y)))j=i;
 if(j>=0&&it[j].pic==-2){foldFor(it[j].id);return;}
 if(j>=0)focus(j);}
static void zone(int d){if(zones<2||cur<0)return;int z=(it[cur].zone+d+zones)%zones,b=-1;double best=1e18;for(int i=0;i<n;i++)if(it[i].zone==z&&it[i].pic!=-2){double a=it[i].x+it[i].w/2-lx,c=it[i].y+it[i].h/2-ly,q=a*a+c*c;if(q<best){best=q;b=i;}}if(b>=0)focus(b);}
static int byMain(int id){if(!mapWin)return -1;for(int i=0;i<n;i++)if(it[i].win==mapWin&&it[i].type==T_PUSH&&it[i].id==id)return i;return -1;}
static const struct{int id,k;}hot[]={{0x104,K_Y},{0x200,K_VIEW}}; // 정보 · 장수 목록
// L1/R1 을 누른 채 십자키: 왼쪽 · 오른쪽 세 단추
static const struct{int g,d,id,ic;}grpKey[]={{1,K_UP,0x107,11},{1,K_LEFT,0x109,12},{1,K_DOWN,0x10b,14},{2,K_UP,0x108,11},{2,K_RIGHT,0x10a,13},{2,K_DOWN,0x10c,14},{2,K_LEFT,-1,12}};
static int grp,dirLock,wantCity,wantMenu,lastCity;static It menuAt,rowAt;static int lpKey;static DWORD lpT; // lpKey: 짧게/길게를 가리는 중인 단추
static int onMain(void){return n&&mapWin&&it[0].win==mapWin;}
static int bigMain(void);
static int bigPage(void);
static int hits;static int hit(int k){int r=hits&k;hits&=~k;return r;}
static int tapWait; // 단축 단추: 옮기고 바로 누름
static It back;static int backOn; // 단축 단추를 누른 뒤 원래 자리로
static void tap(int i){unpaint();focus(i);tapWait=1;}
static void foldFor(int city){int j=byMain(0x201);if(j<0)return;wantCity=city;lastCity=city;tap(j);} // 명령 창 뒤의 도시로 가면 창을 접음
static void tapBack(int i){back=keep;backOn=1;tap(i);}
static int byId(int id){for(int i=0;i<n;i++)if(it[i].win==it[0].win&&it[i].type==T_PUSH&&it[i].id==id)return i;return -1;}
static int byAt(int x){for(int i=0;i<n;i++)if(it[i].win==it[0].win&&it[i].type==T_PUSH&&it[i].x==x&&it[i].y==532&&it[i].w==120)return i;return -1;} // 큰 화면 오른쪽 아래의 결정(512) · 돌아가기(648)
static int typing(void){return n>=33&&it[0].win>0xffff&&I(it[0].win+16)>=LW()&&byId(0x600)>=0&&byId(0x61b)>=0&&byId(0x61f)>=0&&byId(0x620)>=0;} // 이름 입력 글자판
static int digits(void){return n>=16&&it[0].win>0xffff&&byId(0x210)>=0&&byId(0x213)>=0&&byId(0x217)>=0&&byId(0x21d)>=0&&byId(0xc8)>=0&&byId(0xc9)>=0;} // 등록 화면의 숫자판
// 눌린 그림이 테두리만 바뀌어 구분이 안 되는 단추 (결정 · 중지 · 전환 · 숫자 창의 색 단추 · 청록 글자 단추)
static int classic(void){static int c=-1;if(c<0)c=secAt(".cebg")<0x600000;return c;} // 클래식판은 눌림 그림이 옅음
static int faint(const It*f){if(f->win==mapWin&&f->type==T_PUSH&&f->w<24)return 1;if(classic()&&f->pic>=0)return 1;int p=f->pic;return M(f->obj)==0x499050||p==P_OK||p==P_STOP||p==P_SWAP||(p>=0x5880&&p<=0x6aa0);}
static int bigPage(void){return n&&it[0].win>0xffff&&it[0].win!=listWin&&(handler(it[0].win)==H_CITY||(I(it[0].win+8)==0&&I(it[0].win+12)==0&&I(it[0].win+16)>=LW()));} // 게임이 스스로 ◆로 표시하는 큰 화면
static int spot(int id){for(int i=0;i<n;i++)if(it[i].win==mapWin&&it[i].type==T_SPOT&&it[i].id==id)return i;return -1;} // 1 낚시 2 상인
static int grpAt(int h){return grpKey[h].id<0?spot(1):byMain(grpKey[h].id);}
static int cityAt(int id){for(int i=0;i<n;i++)if(it[i].type==T_CITY&&it[i].id==id)return i;return -1;}
static int toolAt(void){int b=-1;if(n&&listWin&&it[0].win==listWin)for(int i=0;i<n;i++)if(it[i].win==listWin&&(it[i].type==T_PUSH||it[i].type==T_TOGGLE)&&(b<0||it[i].y*1000+it[i].x<it[b].y*1000+it[b].x))b=i;return b;} // 목록 왼쪽 위 도구 단추
static int bigMain(void){return byMain(0x100)>=0;}
// ── 낚시창 단추: L1 소지품 · R1 어통 · 네모 어보 · 세모 하사 · Create 보관 늘리기 · 옵션 장비 만들기 · R2 낚아채기/감기 ──
static It fishWater,fishBag,fishFish;static const struct{int id,k,ic;}fishKey[]={{0x800,K_X,2},{0x801,K_Y,3},{0x802,K_VIEW,8},{0x803,K_MENU,9}};
static int fishAtId(int id){for(int i=0;i<n;i++)if(it[i].win==FS&&it[i].id==id)return i;return -1;}
static int fishIdleNow(void){return fishTop&&TOP==fishTop&&!I(FS)&&fishAtId(0x800)>=0;}
static int fishZone(const It*f){return f->type==T_WATER?0:f->id<0x300?1:f->id<0x500?2:3;}
static int fishBasket(void){for(int i=0;i<n;i++)if(it[i].type==T_SPOT&&it[i].id>=0x300&&it[i].id<0x500)return i;return -1;}
#ifdef DEV
static int force;
#else
enum{force=0};
#endif
static int fishPad(int held,DWORD t){int st=fishTop&&TOP==fishTop?force?force:I(FS):-1;if(st<1||st==5)return held;(void)t;
 int trig=held&(K_RT|K_A|K_B),h=hits&(K_RT|K_A|K_B);hits&=~(K_RT|K_LT|K_LB|K_RB|K_X|K_Y|K_MENU|K_VIEW);
 if(st==6){held&=~(K_RT|K_B);hits&=~(K_A|K_B);if(trig){held|=K_A;if(!down)hits|=K_A;}return held;} // 줄 겨루기: 누르면 감고 떼면 풂
 if(st==4&&h){hits=(hits&~K_A)|K_B;}else if(h&K_RT)hits|=K_B;if(trig&(st==4?~0:K_RT))held|=K_B;return held;} // 찌가 잠기면 A 도 낚아채기
static void fishGo(int z){int c=-1;if(cur>=0&&fishZone(&it[cur])==z)z=0;if(z==1){c=find(&fishBag);if(c<0)c=fishAtId(0x200);}else if(z==2){c=find(&fishFish);if(c<0)c=fishBasket();}else{c=find(&fishWater);if(c<0)c=start();}if(c>=0)focus(c);} // 접히지 않은 명령 창
// 어보 한 줄의 글자 수(반 칸). 아직 못 낚은 것은 ? ? ?
static int bookLen(int i){static u nm,got,map;static int st;if(!st){st=-1;u z=fishHi-fishLo;nm=scan(fishLo,z,"be????????895424108bc28bcac1f80583e11f");got=scan(fishLo,z,"c1f80583e11f528b3c85????????d3ef");map=scan(fishLo,z,"83fb287d068883????????");if(nm&&got&&map){nm=M(nm+1);got=M(got+10);map=M(map+7);st=1;}}
 if(st<0||i<0||i>=40)return 9;int f=*(BYTE*)(map+i);if(!(M(got+f/32*4)>>(f&31)&1))return 5;u p=M(nm+f*12);if(p<0x10000||IsBadReadPtr((void*)p,20))return 9;int l=0;while(l<16&&*(BYTE*)(p+l))l++;return l;}
static void icons(void){Icon l[64];int k=0;
 if(mode==1&&cfgIcons){if(cur>=0){It*f=&it[cur];int own=bigPage()&&(f->type==T_PUSH||f->type==T_TOGGLE||(f->type==T_SPOT&&f->obj!=f->win));if(own||f->zone==9);else if(f->type==T_TOGGLE&&!classic()); /* HD 판은 게임의 마우스 오버 색으로 */
   else if(f->win==listWin&&listWin&&f->type==T_PUSH&&f->w>=60)l[k++]=(Icon){f->x+f->w+4,f->y+f->h/2,100,0}; /* 나열순 */
   else if(f->win==listWin&&listWin&&f->type==T_TOGGLE)l[k++]=(Icon){f->x-1,f->y+f->h/2,100,0};else if(f->type==T_PUSH&&classic()&&faint(f))l[k++]=(f->win==mapWin&&f->w<24)||(classic()&&f->w<=48)?(Icon){f->x-2,f->y+f->h/2,100,0}:(Icon){f->x-4,f->y+f->h/2+3,100,0};else if(f->type==T_TOGGLE)l[k++]=(Icon){f->x-3,f->y+f->h/2,100,0};else if(f->type==T_WATER){if(!I(FS))l[k++]=(Icon){f->x+f->w/2,f->y+f->h/2,100,0};}else if(f->type==T_SPOT&&f->win==FS&&f->id>=0x600)l[k++]=f->id>=0x700&&f->id<0x800?(Icon){f->x+37+bookLen(f->id-0x700)*8+5,f->y+10,100,0}:(Icon){f->x+6,f->y+f->h/2,100,0}; /* 어보 이름 뒤, 아래 단추의 글자 앞 */
   else if(f->type==T_SPOT&&f->win==mapWin)l[k++]=(Icon){f->x-2,f->y+f->h/2,100,0};else if(f->type==T_SPOT)l[k++]=M(f->win)==0x4998f8?(Icon){f->x+4,f->y+f->h/2,100,0}:M(f->win)==0x4992c8?(Icon){f->x+f->w/2+8,f->y+6,100,0}:(Icon){f->x+f->w/2,f->y-1,100,0};else if(f->type==T_CITY){int one=f->id==7||f->id==20||f->id==22||f->id==34,x=f->x+(one?3:-5);l[k++]=(Icon){x<4?4:x,f->y+28,100,0};} /* 도시 이름 앞. 업 초 완 오는 한 글자 */else if(f->type==T_ROW&&(!M(f->obj+0x5ec)||byPic(P_OK)>=0))l[k++]=(Icon){f->x-3,f->y+10,100,0};}
  int a=n?byPic(P_OK):-1,b=n?byPic(P_STOP):-1;if(fishIdleNow()&&cur>=0&&it[cur].type!=T_WATER)b=-1;if(a>=0)l[k++]=it[a].w>=100?(Icon){it[a].x+it[a].w/2-29,it[a].y+it[a].h/2,2,15}:(Icon){it[a].x+1,it[a].y+1,2,13};if(b>=0)l[k++]=it[b].w>=100?(Icon){it[b].x+it[b].w/2-48,it[b].y+it[b].h/2,1,15}:(Icon){it[b].x+1,it[b].y+1,1,13};
  if(numWin&&n&&it[0].win==numWin){int ox,oy;origin(numWin,&ox,&oy);l[k++]=(Icon){ox-2,oy+8,6,13};l[k++]=(Icon){ox+194,oy+8,7,13};for(int i=0;i<n;i++)if(it[i].win==numWin&&(it[i].id==0x20f||it[i].id==0x20d))l[k++]=(Icon){it[i].x+it[i].w,it[i].y+2,it[i].id==0x20f?5:4,13};}
  if(n&&it[0].win>0xffff&&isFace(it[0].win)){int a=byId(0x64),b=byId(0x65);if(a>=0)l[k++]=(Icon){it[a].x+(it[a].w>=100?it[a].w/2-40:2),it[a].y+(it[a].w>=100?it[a].h/2:1),4,14};if(b>=0)l[k++]=(Icon){it[b].x+(it[b].w>=100?it[b].w/2-40:it[b].w-2),it[b].y+(it[b].w>=100?it[b].h/2:1),5,14};}
  if(!typing()&&bigPage()&&byAt(648)>=0&&byPic(P_STOP)<0){It*f=&it[byAt(648)];l[k++]=(Icon){f->x+f->w/2-48,f->y+f->h/2,1,15};int a=pageList()?byId(0x342):byAt(512);if(a>=0){f=&it[a];l[k++]=(Icon){f->x+f->w/2-29,f->y+f->h/2,2,15};}}
  if(digits()){static const struct{int id,ic;}q[]={{0x21d,4},{0x213,7},{0x217,6},{0xc8,2},{0xc9,1}};for(int j=0;j<5;j++){It*f=&it[byId(q[j].id)];l[k++]=(Icon){j<3?f->x+f->w/2+17:f->x+f->w/2-(j==4?48:29),f->y+f->h/2+(j<3?1:0),q[j].ic,14};}}
  if(typing()){static const struct{int id,ic;}q[]={{0x61b,2},{0x613,3},{0x61f,9},{0x620,1}};for(int j=0;j<4;j++){It*f=&it[byId(q[j].id)];l[k++]=(Icon){j<2?f->x+f->w-2:f->x+f->w/2-(j==3?48:29),j<2?f->y+2:f->y+f->h/2,q[j].ic,j<2?13:15};}}
  if(popBoth()){int ox,oy;origin(TOP,&ox,&oy);l[k++]=(Icon){ox+2,oy+2,2,14};}
  {int x,y,w;if(hbar(&x,&y,&w)){l[k++]=(Icon){x-28,y+8,6,17};l[k++]=(Icon){x-10,y+8,18,17};}}
  {int a=toolAt();if(a>=0)l[k++]=(Icon){it[a].x,it[a].y,8,15};}
  if(fishIdleNow()||(fishTop&&TOP==fishTop&&I(FS)==0x100&&n>70&&GetTickCount()-fishIn>30)){for(int h=0;h<4;h++){int i=fishAtId(fishKey[h].id);if(i>=0)l[k++]=(Icon){it[i].x+2,it[i].y,fishKey[h].ic,15};}int i=fishAtId(0x200);if(i>=0)l[k++]=(Icon){it[i].x+2,it[i].y+1,4,19};i=fishBasket();if(i>=0)l[k++]=(Icon){it[i].x+2,it[i].y+1,5,19};}
  else if(fishTop&&TOP==fishTop&&(I(FS)==4||I(FS)==6)&&fishWater.obj)l[k++]=(Icon){fishWater.x+fishWater.w/2,fishWater.y-22,7,30}; // 지금 누르기
  int sw=n?byPic(P_SWAP):-1;if(sw>=0)l[k++]=(Icon){it[sw].x+1,it[sw].y+1,3,13};
  if(onMain()&&bigMain()){static const struct{int id,ic;}q[]={{0x100,2},{0x104,3},{0x105,9},{0x106,15},{0x200,8},{0x201,16}};
   for(int h=0;h<6;h++){int i=byMain(q[h].id);if(i>=0)l[k++]=(Icon){it[i].x+(it[i].w<24?10:2),it[i].y-(it[i].w<24?4:0),q[h].ic,15};}
   if(grp)for(int h=0;h<7;h++){int i=grpAt(h);if(i>=0&&grpKey[h].g==grp)l[k++]=(Icon){it[i].x+(grp==1||h==6?1:it[i].w-1),it[i].y+1,grpKey[h].ic,16};}
   else{int a=byMain(0x107),b=byMain(0x108);if(a>=0)l[k++]=(Icon){it[a].x+1,it[a].y,4,19};if(b>=0)l[k++]=(Icon){it[b].x+it[b].w-1,it[b].y,5,19};}}
  else if(onMain()){int i=byMain(0x201);if(i>=0)l[k++]=(Icon){it[i].x+2,it[i].y,1,13};}
 }
 hudShow(hwnd(),l,k,LW(),LH());}
BOOL coreCursor(POINT*p,BOOL(WINAPI*real)(POINT*)){
 POINT r;BOOL ok=real(&r);if(!ok)return ok;if(mode!=1){*p=r;return ok;}
 // 게임이 화면 좌표를 자기 좌표로 바꾸는 함수를 거꾸로 풀어, 결과가 정확히 (lx,ly)가 되는 값을 돌려줌
 if(*(BYTE*)0x48ba28==0xe8){BOOL(WINAPI*g)(HWND,POINT*)=(void*)(0x48ba2d+I(0x48ba29)); // 클래식: 화면 밖을 잘라 버리는 변환이라, 화면 안의 예상 자리에서 맞춰 감
  LPARAM l=at();POINT e={(short)LOWORD(l),(short)HIWORD(l)},v;double s;int ox,oy;hudRect(hwnd(),LW(),LH(),&s,&ox,&oy);ClientToScreen(hwnd(),&e);
  for(int i=0;i<24;i++){v=e;g(hwnd(),&v);int dx=lx-v.x,dy=ly-v.y;if(!dx&&!dy)break;double k=i<8?s:s/2;int mx=(int)(dx*k),my=(int)(dy*k);e.x+=mx?mx:dx>0?1:dx<0?-1:0;e.y+=my?my:dy>0?1:dy<0?-1:0;}
  *p=e;return ok;}
 HWND h=hwnd();BOOL(WINAPI*f)(HWND,POINT*)=ScreenToClient;if(*(BYTE*)0x48ba28==0xe8)f=(void*)(0x48ba2d+I(0x48ba29));
 POINT a={0,0},b={2000,2000},q;f(h,&a);f(h,&b);if(b.x<=a.x||b.y<=a.y){a=(POINT){0,0};b=(POINT){2000,2000};f=ScreenToClient;f(h,&a);f(h,&b);}
 double sx=(b.x-a.x)/2000.,sy=(b.y-a.y)/2000.;int X=(int)floor((lx-a.x)/sx+.5),Y=(int)floor((ly-a.y)/sy+.5);
 for(int i=0;i<6;i++){q=(POINT){X,Y};f(h,&q);if(q.x==lx&&q.y==ly)break;X+=q.x<lx?1:q.x>lx?-1:0;Y+=q.y<ly?1:q.y>ly?-1:0;}
 p->x=X;p->y=Y;return ok;}
int devMain(void){return TOP&&handler(TOP)==H_MAP&&!DRAWING;}
// ── 도움말 내용: 왼쪽은 지금 화면, 오른쪽은 어디서나 ──
static int helpOn;static const HelpRow*hl;static int hn;
#define R(...) static const HelpRow __VA_ARGS__
R(hMain[]={{-2,-1,"본 화면"},{4,11,"외교"},{4,12,"계략"},{4,14,"특수"},{5,11,"군사"},{5,13,"인사"},{5,14,"내정"},{5,12,"낚시 (한 번 더 누르면 상인)"},{2,-1,"이동에 포커스"},{15,-1,"(길게) 휴양"},{3,-1,"정보"},{9,-1,"기능"},{16,-1,"(길게) 명령 창 접기, 펴기"},{8,-1,"장수 목록"},{1,-1,"명령 창과 지도의 도시 오가기"}});
R(hList[]={{-2,-1,"목록"},{10,-1,"줄 고르기"},{0,-1,"선택"},{2,-1,"결정"},{3,-1,"전환"},{1,-1,"중지"},{4,5,"여러 줄 넘기기"},{6,18,"스크롤 (상하좌우)"},{8,-1,"왼쪽 위 도구 단추와 목록 오가기"}});
R(hBat[]={{-2,-1,"전투"},{10,-1,"칸 이동"},{0,-1,"부대 선택, 이동, 공격할 적 선택"},{4,5,"우리 부대 차례로"},{-1,-1,"부대를 고른 뒤에는 가까운 적부터"},{2,-1,"지도와 명령 단추 오가기"},{1,-1,"취소, 전투 메뉴 (명령종료 등)"},{6,18,"지도 위아래로 밀기"}});
R(hFish[]={{-2,-1,"낚시"},{10,-1,"찌 던질 곳 고르기"},{0,-1,"던지기"},{7,-1,"찌가 잠기면 낚아채기"},{-1,-1,"줄 겨루기: 누르면 감고 떼면 풂"},{4,-1,"소지품과 물 오가기"},{5,-1,"잡은 물고기와 물 오가기"},{2,-1,"어보"},{3,-1,"하사"},{8,-1,"보관 늘리기"},{9,-1,"장비 만들기"},{1,-1,"물로 돌아가기, 나가기"}});
R(hNum[]={{-2,-1,"숫자 입력"},{6,7,"줄이기, 늘리기"},{4,5,"최소, 최대"},{10,-1,"숫자 단추 고르기"},{0,-1,"누르기"},{2,-1,"결정"},{1,-1,"중지"}});
R(hType[]={{-2,-1,"이름 입력"},{10,-1,"글자 고르기"},{0,-1,"글자 넣기"},{2,-1,"지우기"},{3,-1,"쌍자음"},{9,-1,"결정"},{1,-1,"돌아가기"}});
R(hWin[]={{-2,-1,"메뉴와 창"},{10,-1,"고르기"},{0,-1,"결정"},{1,-1,"돌아가기, 닫기"},{2,-1,"[결정] 단추 바로 누르기"},{4,5,"얼굴 고르기에서 앞뒤 쪽"}});
R(hAll[]={{-2,-1,"어디서나"},{17,10,"포커스 이동"},{0,-1,"결정"},{1,-1,"뒤로"},{18,-1,"마우스 포인터"},{-2,-1,"포인터를 쓸 때"},{6,-1,"왼쪽 클릭"},{7,-1,"오른쪽 클릭"},{-2,-1,"도움말"},{19,-1,"(길게) 이 도움말"},{-1,-1,"안 쓰는 화면에서는 짧게도 됨"}});
#undef R
#define HP(x) (hl=x,hn=sizeof x/sizeof*x)
static void helpPick(void){if(fishTop&&TOP==fishTop)HP(hFish);else if(n&&numWin&&it[0].win==numWin)HP(hNum);else if(listWin&&n&&it[0].win==listWin)HP(hList);else if(typing())HP(hType);else if(inBattle())HP(hBat);else if(onMain())HP(hMain);else HP(hWin);}
// 낚시창에 들어간 뒤 6초 동안의 시간 기록(늦게 먹히는 까닭을 찾으려고). 끝나면 SAM5Pad.log 에 한 번 남김
static DWORD flT;static void fishLog(DWORD t){static DWORD last,from;static char b[560];static int k,st=-9,dr=-9,bt=-9,rd=-9,tot;if(!flT){last=t;return;}
 if(from!=flT){from=flT;k=tot=0;st=dr=bt=rd=-9;k+=wsprintfA(b,"낚시: 누름 %d",(int)(flT-downT));}
 if(t-last>90&&k<480)k+=wsprintfA(b+k," 멈춤%d@%d",(int)(t-last),(int)(last-flT));last=t;tot++;
 int S=I(FX(F_STATE)),D=I(0x4b43a4),B=BTN&3,R=fishTop&&TOP==fishTop&&n>70&&mode==1;
 if((S!=st||D!=dr||B!=bt||R!=rd)&&k<480){k+=wsprintfA(b+k," %d:%d/%d/%d/%d",(int)(t-flT),S,D,B,R);st=S;dr=D;bt=B;rd=R;}
 if((int)(t-flT)>6000||!fishTop){say("%s 틱%d",b,tot);flT=0;}}
void coreTick(void){static int in;if(in)return;DWORD t=GetTickCount();if(t-lastT<8)return;in=1;float dt=(t-lastT)/1000.f;if(dt>.1f)dt=.1f;lastT=t;
 HWND h=hwnd();DWORD pid=0;HWND fg=GetForegroundWindow();if(fg)GetWindowThreadProcessId(fg,&pid);
 if(!h||(!devRun&&pid!=GetCurrentProcessId())){InterlockedExchange(&padHit,0);release();if(mode==1&&!DRAWING){collect();unpaint();}mode=0;helpOn=0;helpHide();hudShow(h,0,0,800,592);in=0;return;}
 hits|=InterlockedExchange(&padHit,0);int held=padHeld;if(mode==2){if(held&K_RT)held|=K_B;if(hits&K_RT)hits|=K_B;hits&=~K_RT;if(DRAWING){if(hits&K_LT)hits|=K_A;hits&=~K_LT;}} /* 포인터: L2 왼쪽 클릭, R2 오른쪽 클릭 */ float LX=padL[0],LY=padL[1],RX=padR[0],RY=padR[1];
 if(helpOn){if(hits||DRAWING){helpOn=0;helpHide();dirLock=1;hits=0;}else{helpShow(h,hl,hn,hAll,sizeof hAll/sizeof*hAll);hudShow(h,0,0,800,592);in=0;return;}}
 POINT r;GetCursorPos(&r);if(devRun)realAt=r;if(mode&&(abs(r.x-realAt.x)>4||abs(r.y-realAt.y)>4)){if(!DRAWING)collect();setMode(0);}if(!mode)realAt=r; // 마우스를 움직이면 마우스로

 if(fishing()){if(!fishTop){fishTop=TOP;fishIdle=t-1300;fishIn=t;flT=t?t:1;}base=1;}else if(fishTop){fishTop=0;base=0;}
 fishLog(t);
 {static int stash;if(fishTop&&I(FS)==0x100){stash|=hits&(K_B|K_X|K_Y|K_LB|K_RB|K_VIEW|K_MENU);hits=0;}else{if(fishTop)hits|=stash;stash=0;}} // 준비 중에 누른 단추는 준비가 끝나면 실행
 {static int fs;static DWORD tug;int s=fishState();if(s!=fs){if(s==4)padRumble(150,220,260);else if(s==5&&(fs==4||fs==6))padRumble(90,120,350);else if(s==1)padRumble(0,70,60);fs=s;}static int jerk;if(s==6){int j=I(FX(F_JERK));if(j!=jerk){padRumble(255,220,380);tug=t+200;}else if((BTN&1)&&(int)(t-tug)>220){tug=t;padRumble(20,90,120);}jerk=j;}}
 if(mode==1)held=fishPad(held,t);
 static DWORD busyT;if(DRAWING){ // 연출·메시지 중: 아이콘은 숨기고 A/B 는 화면을 눌러 넘기기로
  if(!busyT)busyT=t|1;if(t-busyT>150){hudShow(h,0,0,800,592);if(down){if(t-downT>=70)release();}else if(t-upT>40&&hit(K_A|K_B|K_MENU)){if(!mode||(!lx&&!ly)){lx=LW()/2;ly=LH()/2;}press(0);}hits=0;}in=0;return;}
 if(busyT&&t-busyT>150)hits=0;busyT=0;
 collect();{int x,y,w;if(hbar(&x,&y,&w)){add(x,y,16,16,T_SPOT,listWin,listWin,0x900,-1,9);add(x+w-16,y,16,16,T_SPOT,listWin,listWin,0x901,-1,9);}}
#ifdef DEV
 devDump();
 if(devGo>=0){if(!mode&&n){focus(-1);setMode(1);}for(int i=0;i<n;i++)if(it[i].id==devGo&&it[i].type!=T_CITY&&it[i].type!=T_ROW){unpaint();focus(i);break;}devGo=-1;}
#endif
static int refr;static DWORD refT;if(TOP!=prevTop){refr=2;refT=t+200;prevTop=TOP;rowTop=~0u;popSel=0;repN=0;busyScroll=0;}
 int dir=held&15;if(!dir&&LX*LX+LY*LY>.3f)dir=fabsf(LX)>fabsf(LY)?(LX>0?K_RIGHT:K_LEFT):(LY>0?K_UP:K_DOWN);
 // L2 를 누른 채 오른쪽 스틱: 목록·전투 지도 스크롤. 그 화면에서 L2 짧게는 뗄 때 실행
 float SX=0,SY=0;int scr=0;int side=0;static int ltWait,ltUsed;{int x,y,w,bt=inBattle();scr=bt?(I(BAT+0x30)<24?1:0):listWin&&n&&it[0].win==listWin?((I(listWin+0x5d0)>I(listWin+0x5c8))|(hbar(&x,&y,&w)?2:0)):pageList()?1:0;
  if(scr&&(hits&K_LT)){hits&=~K_LT;ltWait=1;ltUsed=0;}
  if(ltWait){if(held&K_LT){if(scr&&(RX||RY)){SX=RX;SY=RY;RX=RY=0;ltUsed=1;if(!mode)hits|=K_R3<<20;}held&=~K_LT;}else{ltWait=0;if(scr&&!ltUsed&&(mode==2||!(listWin&&n&&it[0].win==listWin))){hits|=K_LT;held|=K_LT;}}}
  if(mode&&(SX||SY)&&!down&&!tapWait&&!backOn){static DWORD st;float a=fabsf(SY);
   if(a>=fabsf(SX)&&a>.25f){if(t-st>=(DWORD)(190-150*a)){st=t;if(bt){int oy=I(BAT+0x38),vr=I(BAT+0x30);if(SY>0?oy>0:oy+vr<24){mapScroll(SY>0?1:2);oy=I(BAT+0x38);if(gy>=0){if(gy<oy)gy=oy;if(gy>oy+vr-1)gy=oy+vr-1;}}}else wheel(SY>0?1:-1);}}
   else if(fabsf(SX)>.4f&&(scr&2)){if(mode==2){setMode(1);realAt=r;}side=SX>0?1:-1;}}}
 if(mode==2){if(held&K_LT)held|=K_A;if(hits&K_LT)hits|=K_A;hits&=~K_LT;}
 // 보기/Create: 짧게 쓰는 기능이 있으면 그것은 뗄 때, 길게는 도움말. 쓰지 않는 화면에서는 바로 도움말
 {static int vw;static DWORD vt;if(hits&K_VIEW){hits&=~K_VIEW;if((onMain()&&bigMain())||toolAt()>=0||fishIdleNow()){vw=1;vt=t;}else if(!down)helpOn=1;}
  if(vw){if(!(held&K_VIEW)){vw=0;hits|=K_VIEW;}else if(t-vt>=500&&!down){vw=0;helpOn=1;}}
  if(helpOn){helpPick();hits=0;}}
 if(!mode&&(hits||dir||RX||RY)){if(!n)focus(-1);setMode((RX||RY)?2:1);if((hits&~15)&&n){int e=hits&K_A;hits&=~(e|15);}if(dir){repDir=dir&K_UP?K_UP:dir&K_DOWN?K_DOWN:dir&K_LEFT?K_LEFT:K_RIGHT;repN=1;repT=t+400;hits&=~15;}} // 첫 입력은 패드로 바꾸기만(취소는 바로 받음)
 if(mode==2&&onMain()&&(hits&(K_X|K_Y|K_LB|K_RB|K_MENU|K_VIEW))){setMode(1);realAt=r;}
 if(mode==2&&dir&&n){setMode(1);realAt=r;}
 if(mode==1&&(RX||RY))setMode(2);
 if(mode==1){
  if(wantCity&&onMain()&&!bigMain()){int c=cityAt(wantCity);if(c>=0)keep=it[c];wantCity=0;}
  if(wantMenu&&onMain()&&bigMain()){int c=find(&menuAt);keep=it[c>=0?c:byMain(0x100)];wantMenu=0;}
  int i=n?find(&keep):-1;if(i<0&&n&&!busyScroll&&keep.type==T_ROW&&listWin&&keep.obj==listWin&&it[0].win==listWin&&prevTop==listWin){int lo=-1,hi=-1;for(int q=0;q<n;q++)if(it[q].type==T_ROW&&it[q].obj==listWin){if(lo<0)lo=q;hi=q;}if(lo>=0)i=keep.id<it[lo].id?lo:hi;}
  if(i<0&&n){i=start();if(busyScroll&&keep.type==T_ROW){int e=-1;for(int j=0;j<n;j++)if(it[j].type==T_ROW&&it[j].obj==keep.obj&&(e<0||busyScroll>0))e=j;if(e>=0)i=e;}}
  if(busyScroll&&i>=0&&it[i].type==T_ROW){int j=i+busyScroll;if(j>=0&&j<n&&it[j].type==T_ROW&&it[j].obj==it[i].obj){i=j;busyScroll=0;}else if(t-wheelT>300)busyScroll=0;}
  if(!down&&popBoth()&&hit(K_X))popSel=!popSel;
  {static int pk;int k=0;if(popBoth())for(int q=0;q<n;q++)k=k*31+it[q].id+1;if(k!=pk){pk=k;popSel=k&&gx>=0&&(cell[gy][gx]&8)&&!mine(gx,gy);}} // 적을 고르면 공격 종류 단추로
  gridOn=inBattle();if(gridOn){unpaint();cur=-1;if(gx>=0)cells(0);if(!popBoth())selX=-1;else if(selX<0&&gx>=0){if(mine(gx,gy)){selX=gx;selY=gy;}else selX=99;}if(!down){if(hit(K_RB))nextUnit(1);else if(hit(K_LB))nextUnit(-1);gridPlace();}}
  else if(!down||i<0||!same(&it[i],&keep))focus(i);
  if(cur<0&&!lx&&!ly){lx=LW()/2;ly=LH()/2;}
  {int g=onMain()&&bigMain()?held&K_LB?1:held&K_RB?2:0:0;if(!dir)dirLock=0;if(g&&!grp&&dir&&!(hits&15))dirLock=1;
   if(g){hit(K_LB|K_RB);if(dir&&!dirLock&&!down&&!tapWait){dirLock=1;for(int q=0;q<7;q++)if(grpKey[q].g==g&&(dir&15&-dir)==grpKey[q].d){int j=grpAt(q);if(q==6){if(cur>=0&&cur==j&&spot(2)>=0)j=spot(2);if(j>=0){unpaint();focus(j);}}else if(j>=0){tap(j);remember();}break;}}}
   else if(grp&&dir)dirLock=1; // 먼저 L1/R1 을 놓아도 포커스가 따라 움직이지 않게
   grp=g;if(g||dirLock){dir=0;hits&=~15;repN=0;}}
  if(!down){if(dir){int d=dir&K_UP?K_UP:dir&K_DOWN?K_DOWN:dir&K_LEFT?K_LEFT:K_RIGHT;if(d!=repDir||!repN||t>=repT){if(d!=repDir)repN=0;repDir=d;repT=t+(repN?90:330);repN++;{int DX=d==K_RIGHT?1:d==K_LEFT?-1:0,DY=d==K_DOWN?1:d==K_UP?-1:0;if(gridOn)gridMove(DX,DY);else move(DX,DY);}hits&=~15;}}
   else{repN=0;repDir=0;if(hit(15)){}}
   int hx0,hy0,hw0;if(n&&numWin&&it[0].win==numWin){static DWORD bt;static int bn;int d=held&K_RT?1:held&K_LT?-1:0;hit(K_LT|K_RT);if(!d)bn=0;else if(t>=bt||!bn){bt=t+(bn?110:300);int p=I(numWin+0xcc)+d*(bn>8?8:bn>2?4:2);bn++;if(p<0)p=0;if(p>176)p=176;int ox,oy;origin(numWin,&ox,&oy);lx=ox+8+p;ly=oy+8;press(0);tapWait=1;}}
   else if(hbar(&hx0,&hy0,&hw0)){static DWORD bt;int d=side;hit(K_LT|K_RT);if(d&&!down&&!tapWait&&!backOn&&t>=bt){bt=t+160;for(int q=n-1;q>=0;q--)if(it[q].zone==9&&it[q].id==(d<0?0x900:0x901)){tapBack(q);break;}}}
  else if(listWin&&n&&it[0].win==listWin)hit(K_LT|K_RT);
  else if(!digits()){if(hit(K_LT))zone(-1);if(hit(K_RT))zone(1);}}
  if(fishTop&&TOP==fishTop&&cur>=0&&it[cur].win==FS&&!I(FS)){int z=fishZone(&it[cur]);if(!z)fishWater=it[cur];else if(z==1)fishBag=it[cur];else if(z==2)fishFish=it[cur];}
  if(onMain()&&cur>=0){if(it[cur].type==T_CITY)lastCity=it[cur].id;else if(bigMain()&&it[cur].id!=0x201)menuAt=it[cur];}
  hover(0);paint();if(refr&&t>=refT){refr--;refT=t+400;if(painted&&paintedRow<0&&alive(painted)&&(M(painted+0x24)&1))draw(paintedWin,painted,1);}
 }
 if(mode==2){ // 자유 포인터 (진짜 마우스를 움직임)
  if(!n&&!RX&&!RY){RX=LX;RY=LY;}if(RX||RY){float v=420.f*cfgSpeed/100.f;fx+=RX*fabsf(RX)*v*dt;fy-=RY*fabsf(RY)*v*dt;if(fx<0)fx=0;if(fy<0)fy=0;if(fx>LW()-1)fx=LW()-1;if(fy>LH()-1)fy=LH()-1;lx=(int)fx;ly=(int)fy;toReal();}}
 if(mode){
  if(lpKey&&(!onMain()||mode!=1))lpKey=0;
  if(lpKey&&!down&&!tapWait&&!DRAWING){int lg=t-lpT>=500;if(lg||!(held&lpKey)){int id=lpKey==K_X?lg?0x106:0x100:lg?0x201:0x105,j=byMain(id);lpKey=0;if(j>=0){if(id==0x100){unpaint();focus(j);}else{tap(j);if(id!=0x201)remember();}}else if(id==0x201)press(1);}}
  if(down){int want=downBtn?K_B:K_A;if((!(held&want)||tapWait)&&t-downT>=70){release();tapWait=0;if(backOn)backOn=2;}}
  else if(backOn==2&&t-upT<110){}
  else if(t-upT>40){
   if(backOn==2){backOn=0;int j=find(&back);if(j<0&&n)j=start();if(j>=0){unpaint();focus(j);}}
   if(tapWait&&cur>=0&&!down)press(0);
   else if(hit(K_A)){remember();press(0);}
   else if(mode==1&&fishIdleNow()&&((hits&(K_LB|K_RB|K_X|K_Y|K_VIEW|K_MENU))||((hits&K_B)&&cur>=0&&it[cur].type!=T_WATER))){
    if(hit(K_B))fishGo(0);else if(hit(K_LB))fishGo(1);else if(hit(K_RB)){if(fishBasket()>=0)fishGo(2);}else for(int q=0;q<4;q++)if(hit(fishKey[q].k)){int c=fishAtId(fishKey[q].id);if(c>=0){tap(c);remember();}break;}}
   else if(onMain()&&bigMain()&&mode==1&&hit(K_B)){int c;unpaint();if(cur>=0&&it[cur].type==T_CITY){c=find(&menuAt);focus(c>=0?c:byMain(0x100));}else{if(cur>=0)menuAt=it[cur];c=cityAt(lastCity);if(c<0||it[c].pic==-2)c=cityAt(home());if(c<0||it[c].pic==-2){zone(1);c=-1;}if(c>=0)focus(c);}} // 명령 창 <-> 지도
   else if(onMain()&&mode==1&&hit(K_B)){wantMenu=1;press(1);}
   else if(mode==1&&toolAt()>=0&&hit(K_VIEW)){int c=-1;if(cur>=0&&it[cur].type==T_ROW){rowAt=it[cur];c=toolAt();}else{c=find(&rowAt);for(int q=0;q<n&&c<0;q++)if(it[q].type==T_ROW)c=q;}if(c>=0){unpaint();focus(c);}} // 본 화면에서는 창을 접지 않음
   else if(hit(K_B)){remember();if(!DRAWING)unpaint();int b=n&&mode==1?byPic(P_STOP):-1;if(b>=0)tap(b);else press(1);}
   else if(mode==1&&n&&it[0].win>0xffff&&isFace(it[0].win)&&(hits&(K_LB|K_RB))){int j=byId(hit(K_LB)?0x64:0x65);hits&=~K_RB;if(j>=0)tapBack(j);}
   else if(mode==1&&pageList()&&(hits&(K_X|K_LB|K_RB))){if(hit(K_X))tapBack(byId(0x342));else{int k=hit(K_LB)?1:-1;hits&=~K_RB;for(int q=0;q<5;q++)wheel(k);}}
   else if(mode==1&&!typing()&&bigPage()&&byPic(P_OK)<0&&byAt(512)>=0&&hit(K_X))tap(byAt(512));
   else if(mode==1&&digits()&&(hits&(K_X|K_LB|K_LT|K_RT))){if(hit(K_X))tap(byId(0xc8));else if(hit(K_LB))tapBack(byId(0x21d));else if(hit(K_RT))tapBack(byId(0x213));else{hit(K_LT);tapBack(byId(0x217));}}
   else if(mode==1&&typing()&&(hits&(K_X|K_Y|K_MENU))){if(hit(K_X))tapBack(byId(0x61b));else if(hit(K_Y))tapBack(byId(0x613));else{hit(K_MENU);tap(byId(0x61f));}}
   else if(mode==1&&n){int a=byPic(P_OK);if(a>=0&&hit(K_X))tap(a);int sw=byPic(P_SWAP);if(sw>=0&&hit(K_Y))tap(sw);
    if(listWin&&it[0].win==listWin){int k=hit(K_RB)?-1:hit(K_LB)?1:0;if(k)for(int q=0;q<5;q++)wheel(k);}
    else if(numWin&&it[0].win==numWin){if(hit(K_LB))key('C');if(hit(K_RB))key('X');}
    else if(it[0].win==mapWin)for(unsigned q=0;q<sizeof hot/sizeof*hot;q++){int j=byMain(hot[q].id);if(j>=0&&hit(hot[q].k)){tap(j);remember();break;}}
    if(onMain()&&(hits&(K_X|K_MENU))){lpKey=hits&K_X?K_X:K_MENU;lpT=t;hits&=~(K_X|K_MENU);}}
   
   hits=0;}
 }else hits=0;
 sweep(mode==1&&cur>=0&&it[cur].type==T_PUSH?it[cur].obj:0);icons();in=0;}
void modStop(void){helpOn=0;helpHide();if(!DRAWING){collect();release();if(mode==1)unpaint();sweep(0);}mode=0;hudShow(hwnd(),0,0,800,592);quit=1;}
#ifdef DEV

int coreDump(char*b,int cap){int l=0;
#define P(...) do{if(l<cap-300)l+=snprintf(b+l,cap-l,__VA_ARGS__);}while(0)
 P("낚시 %d\n",fishState());P("mode %d cur %d/%d at %d,%d zones %d scr %dx%d btn %d drawing %d\n",mode,cur,n,lx,ly,zones,LW(),LH(),BTN,DRAWING);
 if(gridOn){for(int y=0;y<24;y++){for(int x=0;x<25;x++)P("%x ",cell[y][x]);P("\n");}}for(int y=0;gridOn&&y<24;y++)for(int x=0;x<25;x++)if(cell[y][x]&8){int u_=((int(*)(int,int))0x43b950)(x,y);P("부대 %d (%d,%d) 편 %d 끝 %d 우리 %d\n",u_,x,y,((int(*)(int))0x417740)(u_),((int(*)(int))0x417dc0)(u_),mine(x,y));}P("grid %d (%d,%d) view %d,%d %dx%d\n",gridOn,gx,gy,I(BAT+0x34),I(BAT+0x38),I(BAT+0x2c),I(BAT+0x30));
 if(cur>=0)P("focus type %d id %x pic %x\n",it[cur].type,it[cur].id,it[cur].pic);
 int g=0;for(u w=TOP;w&&g<20;w=M(w+0x20),g++){u h=handler(w);if(!h)break;int ox,oy;origin(w,&ox,&oy);P("win %08x vt %x h %x id %x fl %x [%d,%d %dx%d] h2 %x h3 %x h7 %x\n",w,M(w),h,I(w+4),M(w+0x24),ox,oy,I(w+16),I(w+20),M(M(w)+8),M(M(w)+12),M(M(w)+28));
  if(h==H_MENU){P("  menu");for(int i=0x74;i<0xc0;i+=4)P(" %x",M(w+i));P("\n  page %x bac %x ba8 %x\n",M(TX(T_BB0)),M(TX(T_BAC)),M(TX(T_BA8)));if(M(TX(T_BB0))&&!IsBadReadPtr((void*)M(TX(T_BB0)),0x330)){for(int i=0x300;i<0x330;i+=4)P(" %x",M(M(TX(T_BB0))+i));P("\n");}}if(h==H_MENU||h==H_INFO||h==H_CITY){for(int i=0;i<n;i++)if(it[i].win==w)P("  item %d id %x [%d,%d %dx%d]\n",i,it[i].id,it[i].x,it[i].y,it[i].w,it[i].h);}
  int q=0;if(g<6)for(u c=M(w+0x44);c&&q<70;c=M(c+0x20),q++){u hh=handler(c);if(!hh)break;P("  %x h %x id %x [%d,%d %dx%d] fl %x pic %x en %x\n",M(c),hh,I(c+4),ox+I(c+8),oy+I(c+12),I(c+16),I(c+20),M(c+0x24),I(c+0x28),I(c+0x34));
   if((M(c+4)&0xf000)==0xf000){int z=0;for(u e=M(c+0x44);e&&z<40;e=M(e+0x20),z++){u h3=handler(e);if(!h3)break;P("     . %x h %x id %x [%d,%d %dx%d] fl %x pic %x en %x\n",M(e),h3,I(e+4),I(e+8),I(e+12),I(e+16),I(e+20),M(e+0x24),I(e+0x28),I(e+0x34));}}}}
 return l;}
void devPoke(int v){force=v;}int devBtn(void){return BTN;}
#endif
#ifdef TEST
int tN(void){collect();return n;}It*tIt(int i){return &it[i];}int tCur(void){return cur;}int tMode(void){return mode;}void tPos(int*x,int*y){*x=lx;*y=ly;}
#endif
