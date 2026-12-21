#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <ctime>
namespace sampling {
constexpr int S=1160,N=40,B=64,M=9,DX=128;
struct Menu{int n,best,solo,when;int x[B][12];float h[B][80];};
static Menu menu;
static int force=-1;
static void die(int code){::_exit(code);}
static bool spawn(){
    int p=fork();if(p<0)die(51);
    if(!p)return true;
    int st=0;if(waitpid(p,&st,0)<0||!WIFEXITED(st))die(52);
    if(WEXITSTATUS(st))die(WEXITSTATUS(st));
    return false;
}
static long long ns(clockid_t id){timespec t;clock_gettime(id,&t);return 1000000000LL*t.tv_sec+t.tv_nsec;}
struct Plan {int t,slot,next,sub,vx,vy;};
struct Trace{int event,end,next,sub1,sub2,steps,kicks,last,own,spin;uint64_t hash;};
struct Answer{
    Menu menu;
    int n,pick[M],info[16];
    int label[M][16];
    uint64_t times[M],all,off,plain,menuonly;
    Plan recipe;
    uint64_t key;
};
struct Arena{
    Answer ans[N];int completed;
    int ntime,tm[82000][4];Trace trial;
};
static Arena *a;
static int observed[40][47];
static int side,me,them,settings;
static uint64_t bit(int end){return 1ull<<(end-S-1);}
static int first(uint64_t m){return m?S+__builtin_ctzll(m)+1:0;}
static int last(uint64_t m){return m?S+64-__builtin_clzll(m):0;}
}
