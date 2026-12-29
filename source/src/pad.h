#pragma once
#include <windows.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#define VERSION "0.8.5"
#define BUILD 14
enum{K_UP=1,K_DOWN=2,K_LEFT=4,K_RIGHT=8,K_MENU=16,K_VIEW=32,K_L3=64,K_R3=128,K_LB=256,K_RB=512,K_LT=1024,K_RT=2048,K_A=4096,K_B=8192,K_X=16384,K_Y=32768};
typedef struct{int on,k;float lx,ly,rx,ry;}Pad;
extern volatile LONG padHit,padHeld,padPS;extern volatile float padL[2],padR[2];
extern int cfgSwap,cfgUpdate,cfgIcons,cfgSpeed,cfgRumble;extern char gameDir[MAX_PATH];extern HMODULE selfMod;
typedef struct{void(*tick)(void);BOOL(*cursor)(POINT*,BOOL(WINAPI*)(POINT*));int(*hide)(void);void(*stop)(void);}Mod;void modStop(void);extern volatile LONG quit;extern int devRun;void devDump(void);
void padStart(void);void padRumble(int lo,int hi,int ms);void say(const char*f,...);void updateStart(void);
int dsDecode(const BYTE*r,int n,Pad*p);
int coreCheck(void);void coreTick(void);int coreActive(void);BOOL coreCursor(POINT*p,BOOL(WINAPI*real)(POINT*));int coreHideCursor(void);
typedef struct{int x,y,ic,sz;}Icon; // 논리 좌표(800x592). ic: 0~10 단추, 100 노란 점
void hudShow(HWND game,const Icon*l,int n,int lw,int lh);
void hudRect(HWND game,int lw,int lh,double*s,int*ox,int*oy);
enum{ICN=20};typedef struct{signed char a,b;const char*t;}HelpRow; // a,b: 아이콘 번호(-1 없음). t: 화면에 쓸 글(UTF-8). a==-2 이면 제목
void helpShow(HWND game,const HelpRow*left,int nl,const HelpRow*right,int nr);void helpHide(void);
#define OURS 0x5A350000u // 우리가 보낸 마우스 알림 표시
