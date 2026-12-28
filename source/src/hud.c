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
 for(int i=0;i<n;i++){int x=ox+(int)(l[i].x*s),y=oy+(int)(l[i].y*s);if(l[i].ic==100){double q=3.3*s;dot(x,y,q<3?3:q);}else if(ic){int d=(int)(l[i].sz*s);if(d<18)d=18;put(x-d/2,y-d/2,(const DWORD*)(ic+((padPS?17:0)+l[i].ic)*64*64*4),d);}}
 GdiFlush();POINT z={0,0},at={r.left,r.top};SIZE sz={w,h};BLENDFUNCTION bf={AC_SRC_OVER,0,255,AC_SRC_ALPHA};UpdateLayeredWindow(hud,0,&at,&sz,mdc,&z,0,&bf,ULW_ALPHA);if(!IsWindowVisible(hud))ShowWindow(hud,SW_SHOWNOACTIVATE);
 memcpy(last,l,n*sizeof*l);lastN=n;lastR=r;lastPS=padPS;}
#ifdef TEST
int hudDump(const char*f){FILE*o=fopen(f,"wb");fwrite(&bw,4,1,o);fwrite(&bh,4,1,o);fwrite(px,4,bw*bh,o);fclose(o);return lastN;}
#endif
void hudOver(BYTE*d,int w,int h){if(!px||lastN<=0||w!=bw||h!=bh)return;for(int i=0;i<w*h;i++){DWORD q=px[i];int a=255-(q>>24);for(int k=0;k<3;k++)d[i*4+k]=(BYTE)((q>>(8*k)&255)+d[i*4+k]*a/255);}}
