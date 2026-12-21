#include "arena.hpp"
namespace sampling {
using namespace soccer;
bool ready(const Game&g,int j){
    i64 x=g.px[j]-g.bx,y=g.py[j]-g.by;
    return !g.cd[j]&&x*x+y*y<=250000;
}
bool ours(const Game&g){
    return (ready(g,me)||ready(g,me+1))&&!(ready(g,them)||ready(g,them+1));
}
static void check(const Game&g){
    auto q=observed[g.t-S];
    if(g.t!=q[0]||g.score[0]!=q[1]||g.score[1]!=q[2]||g.bx!=q[3]||g.by!=q[4]||g.bvx!=q[5]||g.bvy!=q[6])die(45);
    for(int j=0;j<4;j++){
        auto v=q+7+j*5;
        if(g.px[j]!=v[0]||g.py[j]!=v[1]||g.pvx[j]!=v[2]||g.pvy[j]!=v[3]||g.cd[j]!=v[4])die(45);
    }
}
static int step(Game&g,TeamBot&foe,Action*u,int forced,bool actual,int vx=0,int vy=0){
    if(g.over||a->ntime>=82000)die(44);
    force=forced;menu.n=0;menu.when=-1;
    int*tm=a->tm[a->ntime++];
    auto run=[&](int i,auto f){
        auto t=ns(CLOCK_THREAD_CPUTIME_ID),w=ns(CLOCK_MONOTONIC);f();
        if(!i&&noFork[0]){noFork[0]=0;return;}
        tm[i]=int(std::clamp(ns(CLOCK_THREAD_CPUTIME_ID)-t-(!i?skipTime[0]:0),0LL,2147483646LL));
        tm[i+1]=int(std::clamp(ns(CLOCK_MONOTONIC)-w-(!i?skipTime[1]:0),0LL,2147483646LL));skipTime[0]=skipTime[1]=0;
    };
    run(0,[&](){
        auto o=g.observe(me);long long r[29]={o.t,o.left,o.my_score,o.opp_score,o.mate_msg,o.bx,o.by,o.bvx,o.bvy};
        for(int j=0;j<4;j++){auto p=o.pl[j];auto v=r+9+5*j;v[0]=p.x;v[1]=p.y;v[2]=p.vx;v[3]=p.vy;v[4]=p.cd;}
        int x[2][5]{};arena_decide_team(r,nullptr,x[0],x[1]);
        for(int j=0;j<2;j++){auto v=x[j];u[me+j]={v[0],v[1],v[2],v[3],v[4]};}
    });
    if(forced>=0&&menu.when!=g.t)die(47);
    run(2,[&](){foe.run(g,them,u);});
    if(vx||vy){
        int who=ready(g,me)?me:me+1;
        if(!ours(g)||!ready(g,who))die(47);
        for(int j=me;j<me+2;j++)u[j].kx=u[j].ky=0;
        u[who].kx=vx;u[who].ky=vy;
    }
    for(int j=0;j<4;j++){
        if(!Game::action_in_range(u[j]))die(43);
        if(actual&&g.t>=S){
            auto p=observed[g.t-S]+27+j*5;
            if(p[0]!=u[j].ax||p[1]!=u[j].ay||p[2]!=u[j].kx||p[3]!=u[j].ky||p[4]!=u[j].msg)die(46);
        }
    }
    int away=g.kicks[them]+g.kicks[them+1],st=g.stalls;
    int sc=g.step(u);
    for(auto err:g.invalid)if(err)die(43);
    return sc>=0?(sc==side?1:-1):g.stalls!=st?-3:g.kicks[them]+g.kicks[them+1]>away?-2:0;
}
}
