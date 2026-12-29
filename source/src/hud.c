// 게임 창 위에 겹치는 투명 창. 패드 단추 아이콘과 작은 노란 점만 그림(클릭은 통과)
#include "pad.h"
static HWND hud;static HDC mdc;static HBITMAP bmp;static DWORD*px;static int bw,bh;static Icon last[64];static int lastN=-1,lastPS;static RECT lastR;
void hudRect(HWND g,int lw,int lh,double*s,int*ox,int*oy){RECT r;GetClientRect(g,&r);double a=(double)r.right/lw,b=(double)r.bottom/lh;*s=a<b?a:b;*ox=(int)((r.right-lw**s)/2);*oy=(int)((r.bottom-lh**s)/2);}
static const BYTE*icons(void){static const BYTE*p;if(!p){HRSRC r=FindResourceA(selfMod,"ICONS",(char*)RT_RCDATA);if(r)p=LockResource(LoadResource(selfMod,r));}return p;}
static void put(int x,int y,const DWORD*src,int d){ // 64px를 d px로 (면적 평균)
 for(int j=0;j<d;j++)for(int i=0;i<d;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=bw||Y>=bh)continue;int x0=i*64/d,x1=(i+1)*64/d,y0=j*64/d,y1=(j+1)*64/d;if(x1<=x0)x1=x0+1;if(y1<=y0)y1=y0+1;
  unsigned c[4]={0},n=(x1-x0)*(y1-y0);for(int v=y0;v<y1;v++)for(int u=x0;u<x1;u++){DWORD q=src[v*64+u];for(int k=0;k<4;k++)c[k]+=q>>(8*k)&255;}
  DWORD o=px[Y*bw+X],ia=255-c[3]/n,q=0;for(int k=0;k<4;k++)q|=(c[k]/n+(o>>(8*k)&255)*ia/255)<<(8*k);px[Y*bw+X]=q;}}
static void dot(int cx,int cy,double r){for(int y=(int)(cy-r-2);y<=cy+r+2;y++)for(int x=(int)(cx-r-2);x<=cx+r+2;x++){if(x<0||y<0||x>=bw||y>=bh)continue;double d=sqrt((x-cx)*(double)(x-cx)+(y-cy)*(double)(y-cy)),a=r+1-d;if(a<=0)continue;if(a>1)a=1;
 double in=r-1.2-d;in=in<0?0:in>1?1:in;int A=(int)(a*255);px[y*bw+x]=(DWORD)A<<24|(DWORD)(A*(.2+.8*in))<<16|(DWORD)(A*(.12+.68*in))<<8|(DWORD)(A*.1*in);}}
void hudShow(HWND g,const Icon*l,int n,int lw,int lh){
 if(n>64)n=64;if(n<=0||!g){if(hud&&lastN){ShowWindow(hud,SW_HIDE);lastN=0;}return;}
 RECT r;GetClientRect(g,&r);POINT o={0,0};ClientToScreen(g,&o);OffsetRect(&r,o.x,o.y);if(r.right<=r.left||r.bottom<=r.top)return;
 if(n==lastN&&lastPS==padPS&&EqualRect(&r,&lastR)&&!memcmp(l,last,n*sizeof*l))return;
 if(!hud){WNDCLASSA c={0};c.lpfnWndProc=DefWindowProcA;c.hInstance=selfMod;c.lpszClassName="SAM5PadHud";RegisterClassA(&c);hud=CreateWindowExA(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,"SAM5PadHud","",WS_POPUP,r.left,r.top,8,8,g,0,selfMod,0);if(!hud)return;mdc=CreateCompatibleDC(0);}
 int w=r.right-r.left,h=r.bottom-r.top;if(w!=bw||h!=bh||!bmp){BITMAPINFO b={{sizeof(BITMAPINFOHEADER),w,-h,1,32}};HBITMAP nb=CreateDIBSection(mdc,&b,0,(void**)&px,0,0);if(!nb)return;SelectObject(mdc,nb);if(bmp)DeleteObject(bmp);bmp=nb;bw=w;bh=h;}
 memset(px,0,bw*bh*4);double s;int ox,oy;hudRect(g,lw,lh,&s,&ox,&oy);const BYTE*ic=icons();
 for(int i=0;i<n;i++){int x=ox+(int)(l[i].x*s),y=oy+(int)(l[i].y*s);if(l[i].ic==100){double q=3.3*s;dot(x,y,q<3?3:q);}else if(ic){int d=(int)(l[i].sz*s);if(d<18)d=18;put(x-d/2,y-d/2,(const DWORD*)(ic+((padPS?ICN:0)+l[i].ic)*64*64*4),d);}}
 GdiFlush();POINT z={0,0},at={r.left,r.top};SIZE sz={w,h};BLENDFUNCTION bf={AC_SRC_OVER,0,255,AC_SRC_ALPHA};UpdateLayeredWindow(hud,0,&at,&sz,mdc,&z,0,&bf,ULW_ALPHA);if(!IsWindowVisible(hud))ShowWindow(hud,SW_SHOWNOACTIVATE);
 memcpy(last,l,n*sizeof*l);lastN=n;lastR=r;lastPS=padPS;}
#ifdef TEST
int hudDump(const char*f){FILE*o=fopen(f,"wb");fwrite(&bw,4,1,o);fwrite(&bh,4,1,o);fwrite(px,4,bw*bh,o);fclose(o);return lastN;}
#endif
static HWND hw;static DWORD*hp;static int hW,hH,hX,hY,hOn;
void hudOver(BYTE*d,int w,int h){if(hOn)for(int j=0;j<hH;j++)for(int i=0;i<hW;i++)if(i+hX>=0&&j+hY>=0&&i+hX<w&&j+hY<h)*(DWORD*)(d+((j+hY)*w+i+hX)*4)=hp[j*hW+i];if(hOn)return;if(!px||lastN<=0||w!=bw||h!=bh)return;for(int i=0;i<w*h;i++){DWORD q=px[i];int a=255-(q>>24);for(int k=0;k<3;k++)d[i*4+k]=(BYTE)((q>>(8*k)&255)+d[i*4+k]*a/255);}}

#ifdef TEST
#define FONT L"Noto Sans CJK KR"
#else
#define FONT L"Malgun Gothic"
#endif
// ── 도움말: 화면 가운데에 뜨는 판 하나 ──
static HWND hw;static HDC hd;static HBITMAP hb;static DWORD*hp;static int hW,hH,hX,hY,hOn;
void helpHide(void){if(hOn){hOn=0;ShowWindow(hw,SW_HIDE);}}
static void txt(int x,int y,const char*s,HFONT f,COLORREF c){WCHAR w[200];int n=MultiByteToWideChar(65001,0,s,-1,w,200);if(n<2)return;SelectObject(hd,f);SetTextColor(hd,c);SetBkMode(hd,TRANSPARENT);TextOutW(hd,x,y,w,n-1);}
static void fill(int x,int y,int w,int h,DWORD c){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)if(i>=0&&j>=0&&i<hW&&j<hH)hp[j*hW+i]=c;}
void helpShow(HWND g,const HelpRow*L,int nl,const HelpRow*R,int nr){static const void*wl,*wr;static RECT was;static int wps;RECT r;GetClientRect(g,&r);POINT o={0,0};ClientToScreen(g,&o);OffsetRect(&r,o.x,o.y);
 if(hOn&&wl==L&&wr==R&&wps==padPS&&EqualRect(&r,&was))return;double s;int ox,oy;hudRect(g,800,592,&s,&ox,&oy);
 int rows=nl>nr?nl:nr,rh=(int)(26*s),W=(int)(740*s),H=(int)(56*s)+rows*rh;
 if(!hw){WNDCLASSA c={0};c.lpfnWndProc=DefWindowProcA;c.hInstance=selfMod;c.lpszClassName="SAM5PadHelp";RegisterClassA(&c);hw=CreateWindowExA(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,"SAM5PadHelp","",WS_POPUP,0,0,8,8,g,0,selfMod,0);if(!hw)return;hd=CreateCompatibleDC(0);}
 if(W!=hW||H!=hH||!hb){BITMAPINFO b={{sizeof(BITMAPINFOHEADER),W,-H,1,32}};HBITMAP nb=CreateDIBSection(hd,&b,0,(void**)&hp,0,0);if(!nb)return;SelectObject(hd,nb);if(hb)DeleteObject(hb);hb=nb;hW=W;hH=H;}
 int e=(int)(1.2*s);if(e<1)e=1;fill(0,0,W,H,0x8a6a33);fill(e,e,W-2*e,H-2*e,0x14171d);fill(W/2,(int)(16*s),e,H-(int)(48*s),0x3b3a36);
 HFONT f=CreateFontW(-(int)(14*s),0,0,0,400,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,FONT),t=CreateFontW(-(int)(15*s),0,0,0,700,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,FONT);
 for(int k=0;k<2;k++){const HelpRow*q=k?R:L;int n=k?nr:nl,x0=(int)((k?386:18)*s);for(int i=0;i<n;i++){int y=(int)(14*s)+i*rh;if(q[i].a==-2)txt(x0,y+(int)(2*s),q[i].t,t,RGB(255,205,95));else txt(x0+(int)(60*s),y+(int)(3*s),q[i].t,f,RGB(232,226,212));}}
 txt((int)(18*s),H-(int)(28*s),"아무 버튼이나 누르면 닫힙니다",f,RGB(150,144,130));
 GdiFlush();for(int i=0;i<W*H;i++)hp[i]=0xff000000|(hp[i]&0xffffff);
 const BYTE*ic=icons();DWORD*sp=px;int sw=bw,sh=bh;px=hp;bw=W;bh=H;int d=(int)(22*s);
 for(int k=0;k<2&&ic;k++){const HelpRow*q=k?R:L;int n=k?nr:nl,x0=(int)((k?386:18)*s);for(int i=0;i<n;i++){int y=(int)(14*s)+i*rh+(int)(1*s);if(q[i].a>=0)put(x0+(q[i].b>=0?0:(int)(28*s)),y,(const DWORD*)(ic+((padPS?ICN:0)+q[i].a)*64*64*4),d);if(q[i].b>=0)put(x0+(int)(28*s),y,(const DWORD*)(ic+((padPS?ICN:0)+q[i].b)*64*64*4),d);}}
 px=sp;bw=sw;bh=sh;DeleteObject(f);DeleteObject(t);
 hX=ox+(int)((800*s-W)/2);hY=oy+(int)((592*s-H)/2);POINT z={0,0},at={r.left+hX,r.top+hY};SIZE sz={W,H};BLENDFUNCTION bf={AC_SRC_OVER,0,248,AC_SRC_ALPHA};UpdateLayeredWindow(hw,0,&at,&sz,hd,&z,0,&bf,ULW_ALPHA);ShowWindow(hw,SW_SHOWNOACTIVATE);hOn=1;wl=L;wr=R;was=r;wps=padPS;}
#ifdef TEST
void helpDump(const char*f){FILE*o=fopen(f,"wb");fwrite(&hW,4,1,o);fwrite(&hH,4,1,o);fwrite(hp,4,hW*hH,o);fclose(o);}
#endif
