// 켤 때 한 번 공개 저장소의 version.txt 를 보고, 새 판이면 받아 두었다가 다음 실행부터 씀 (올든 에라 패드모드와 같은 방식)
#include "pad.h"
#include <wininet.h>
#include <wincrypt.h>
#ifndef UPDATE_URL
#define UPDATE_URL "https://raw.githubusercontent.com/hanidayo/San5_Gold/main/"
#endif
int updGet(const char*text,const char*key,char*out,int cap){int k=lstrlenA(key);for(const char*p=text;p&&*p;){const char*e=strchr(p,'\n');int n=e?(int)(e-p):lstrlenA(p);if(n>k&&!strncmp(p,key,k)&&p[k]=='='){n-=k+1;p+=k+1;while(n&&(p[n-1]=='\r'||p[n-1]==' '))n--;if(n>=cap)return 0;memcpy(out,p,n);out[n]=0;return 1;}p=e?e+1:0;}return 0;}
int updSha(const BYTE*d,DWORD n,char*hex){HCRYPTPROV p;HCRYPTHASH h;BYTE o[32];DWORD l=32;int ok=0;if(!CryptAcquireContextA(&p,0,0,PROV_RSA_AES,CRYPT_VERIFYCONTEXT))return 0;if(CryptCreateHash(p,CALG_SHA_256,0,0,&h)){ok=CryptHashData(h,d,n,0)&&CryptGetHashParam(h,HP_HASHVAL,o,&l,0);CryptDestroyHash(h);}CryptReleaseContext(p,0);for(int i=0;i<32&&ok;i++)wsprintfA(hex+2*i,"%02x",o[i]);return ok;}
int updOk(const BYTE*d,DWORD n,int build,const char*sha){char h[65],m[40];if(n<50000||d[0]!='M'||d[1]!='Z'||!updSha(d,n,h)||lstrcmpiA(h,sha))return 0;int k=wsprintfA(m,"SAM5PADBUILD=%d;",build);for(DWORD i=0;i+k<=n;i++)if(d[i]=='S'&&!memcmp(d+i,m,k))return 1;return 0;}
int updSwap(const char*me,const BYTE*d,DWORD n){char a[MAX_PATH+8],o[MAX_PATH+8];wsprintfA(a,"%s.new",me);wsprintfA(o,"%s.old",me);HANDLE h=CreateFileA(a,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(h==INVALID_HANDLE_VALUE)return 0;DWORD w=0;WriteFile(h,d,n,&w,0);CloseHandle(h);if(w!=n){DeleteFileA(a);return 0;}DeleteFileA(o);if(!MoveFileA(me,o)){DeleteFileA(a);return 0;}if(!MoveFileA(a,me)){MoveFileA(o,me);DeleteFileA(a);return 0;}return 1;}
static BYTE*fetch(HINTERNET s,const char*u,DWORD*n){HINTERNET h=InternetOpenUrlA(s,u,0,0,INTERNET_FLAG_RELOAD|INTERNET_FLAG_SECURE|INTERNET_FLAG_NO_UI,0);if(!h)return 0;DWORD st=0,l=4,cap=1<<20,g;BYTE*b=0;*n=0;if(HttpQueryInfoA(h,HTTP_QUERY_STATUS_CODE|HTTP_QUERY_FLAG_NUMBER,&st,&l,0)&&st==200){b=HeapAlloc(GetProcessHeap(),0,cap+1);while(b&&InternetReadFile(h,b+*n,cap-*n,&g)&&g){*n+=g;if(*n==cap){if(cap>=1<<24){HeapFree(GetProcessHeap(),0,b);b=0;break;}cap*=2;b=HeapReAlloc(GetProcessHeap(),0,b,cap+1);}}if(b)b[*n]=0;}InternetCloseHandle(h);return b;}
static DWORD WINAPI run(void*x){(void)x;char me[MAX_PATH],u[300],v[40],sha[80],name[40]="";GetModuleFileNameA(selfMod,me,MAX_PATH);wsprintfA(u,"%s.old",me);DeleteFileA(u);if(!cfgUpdate||!*UPDATE_URL)return 0;
 HINTERNET s=InternetOpenA("SAM5Pad/" VERSION,0,0,0,0);if(!s)return 0;DWORD n;BYTE*t=fetch(s,UPDATE_URL "version.txt",&n);
 if(!t||!updGet((char*)t,"build",v,40)||!updGet((char*)t,"sha256",sha,80))say("업데이트 확인 실패");else{int b=atoi(v);updGet((char*)t,"version",name,40);if(b<=BUILD)say("최신 판");else{BYTE*d=fetch(s,UPDATE_URL "winmm.dll",&n);if(d&&updOk(d,n,b,sha)&&updSwap(me,d,n))say("새 판 %s 받음 - 다음 실행부터 사용",name);else say("새 판 파일이 맞지 않아 바꾸지 않음");}}
 InternetCloseHandle(s);return 0;}
void updateStart(void){HANDLE h=CreateThread(0,0,run,0,0,0);if(h)CloseHandle(h);}
