#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <ctime>
#include <type_traits>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3", "no-math-errno")
#endif
#include "soccer.hpp"
#include <array>
#include <limits>
#include <utility>
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
#include <immintrin.h>
#endif
namespace attack{
struct Frame;namespace arc{inline soccer::Game initial(const Frame&);inline Frame nextFrame(const soccer::Game&,const Frame&);}
namespace allowance{
static std::clock_t start;
inline void begin(int tick){start=tick?std::clock():-1;}
inline bool used(int us){
    return start!=-1 && std::clock()-start>=us*(CLOCKS_PER_SEC/1000000.);
}
}
#define DR(n, l, text, k, v)                                                                                 \
alignas(32)float n[l];\
const int init_##n=expandRice(text,n,k,v);

inline unsigned weightWord(char32_t c){
if(c>=65536)
return unsigned(c)-65536u;
unsigned id=unsigned(c)-0x5200u;
return((id/2)<<16)|65534u|(id&1u);
}
template<std::size_t N>int expandRice(const char32_t*encoded,float(&out)[N],int k,float scale){
std::uint32_t word=0;
unsigned remaining=0;
auto get=[&](){
if(!remaining){
word=weightWord(*encoded++);
remaining=20;
}
return(word>>--remaining)&1u;
};
for(auto&v:out){
unsigned hi=0;
while(get())
++hi;
unsigned u=hi;
for(int i=0;i<k;++i)
u=(u<<1)|get();
v=(u&1u?-(int(u)>>1)-1:int(u)>>1)*scale;
}
return int(N);
}

#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
static inline bool simdReady(){
static const bool ok = (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma"));
return ok;
}
template<int I,int O,bool RELU>
__attribute__((target("avx2,fma"))) inline void gemvAvx2(const float *__restrict x, const float *__restrict w,
float*__restrict y){
if constexpr(O%8==0&&O<=96){
__m256 sum[O/8];
for(int j=0;j<O/8;j++)sum[j]=_mm256_loadu_ps(y+8*j);
for(int i=0;i<I;i++){
float xi=x[i];if(RELU&&xi<=0.f)continue;
__m256 v=_mm256_set1_ps(xi);
for(int j=0;j<O/8;j++)
sum[j]=_mm256_fmadd_ps(v,_mm256_loadu_ps(w+O*i+8*j),sum[j]);
}
for(int j=0;j<O/8;j++)_mm256_storeu_ps(y+8*j,sum[j]);
return;
}
constexpr int V=O&~7;
for(int j=0;j<I;++j){
float xj=RELU?(x[j]>0.f?x[j]:0.f):x[j];
if(RELU&&xj==0.f)
continue;
__m256 vx=_mm256_set1_ps(xj);
const float*r=w+j*O;
int i=0;
for(;i<V;i+=8)
_mm256_storeu_ps(y+i,_mm256_fmadd_ps(vx,_mm256_loadu_ps(r+i),_mm256_loadu_ps(y+i)));
for(;i<O;++i)
y[i]+=xj*r[i];
}
}
#endif
template<int I,int O,bool RELU>
inline void gemvAdd(const float*__restrict x,const float*__restrict w,float*__restrict y){
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
if(O>=8&&simdReady()){
gemvAvx2<I,O,RELU>(x,w,y);
return;
}
#endif
for(int j=0;j<I;++j){
float xj=RELU?(x[j]>0.f?x[j]:0.f):x[j];
if(RELU&&xj==0.f)
continue;
const float*r=w+j*O;
for(int i=0;i<O;++i)
y[i]+=xj*r[i];
}
}
constexpr int H=48;
constexpr double pi=3.141592653589793;
struct V{
double x=0,y=0;
};
inline V operator+(V a,V b){
return{a.x+b.x,a.y+b.y};
}
inline V operator-(V a,V b){
return{a.x-b.x,a.y-b.y};
}
inline V operator*(V a,double c){
return{a.x*c,a.y*c};
}
inline double sq(V a){
return a.x*a.x+a.y*a.y;
}
inline double norm(V a){
return std::sqrt(sq(a));
}
inline double clip(double v,double lo,double hi){
return std::clamp(v,lo,hi);
}
inline V unit(V a){
double d=norm(a);
return d>0.001?a*(1./d):V{};
}
inline V limited(V a,double cap){
double d=sq(a);
return d>cap*cap?a*(cap/std::sqrt(d)):a;
}
struct Ball{
int x=0,y=0,vx=0,vy=0;
V pos()const{return{double(x),double(y)};}
};
struct Player{
V p,v;
int cd=0;
};
struct Frame{
int exchanges=0;
double adaptive=.26;
Ball b;
Player p[4];
V acc[2];
double press[2]{};
int t=0,age=0,left=1200,scoreDiff=0;
bool flip=false;
};
inline bool restarting(const Frame&s){return s.b.x==6000&&!s.b.vx&&!s.b.vy&&s.p[0].v.x==0&&s.p[1].v.x==0&&
(s.p[0].p.x==5500||s.p[0].p.x==4500)&&s.p[1].p.x==2000;}
struct Move{
int ax=0,ay=0,kx=0,ky=0;
};
struct Team{
Move a[2];
};
struct ResponseMemory{
V forecast[2][4];
double loss[4]{},mass=0.;
bool pending=false;
};
namespace finale{static bool live=false;constexpr double c[]={36,29,12,-1,28,7,6,0,8,18,65,8,400,12,55,0,100,81,0,0,0};}
namespace kite{
struct Pace{
int n=0,a[24]{};
void add(int t){a[n++%24]=t;}
int q(double p,int fallback)const{
int b[24],k=std::min(n,24);
if(!k)return fallback;
std::copy_n(a,k,b);std::sort(b,b+k);return b[int((k-1)*p+.5)];
}
};
struct Status{int run=0;
Pace own,opp;
int beg=0,score=0,phase=0,press=0,safe=0;
bool ours=false,clean=true,sampleStarted=false;
void watch(const Frame&s,bool reset,bool stolen){
if(reset){
if(sampleStarted&&s.t&&clean&&s.scoreDiff-score==(ours?1:-1))(ours?own:opp).add(s.t-beg);
sampleStarted=true;beg=s.t;score=s.scoreDiff;ours=s.p[0].p.x==5500;clean=true;phase=0;
}else if(ours?stolen:(s.p[0].cd==5||s.p[1].cd==5))clean=false;
if(stolen)phase=2;
}
};
static bool orbit=false;static int runAt=-1;

}
namespace kite{

constexpr double par[32]={5,440,33,440,30,28,20,-1,28,-6,1,28,-10,0.17400000000000002,1.4000000000000001,0.6000000000000001,0.2,0.2,6,8,4,9,0.25,3.5,1,0.07,0.06,46,0.3,-69,0.65,1.0};
}
struct SupportRun{
int actor=-1,count=0,pinned=100,span[2]{},at=-1,mode=0,turn=0,until=0;
double dx=0.,dy=0.;
};
struct Memory{
struct Choice822{int due=-1,who=-1,last=-2,mode=0;double sign=0.;}off822;
int wait715=-2;
int softEnd=-1; V softA{};
int style200=0, tap200=-1;int wavePlan=0;
int shotEnd=-1,shotPlayer=-1,shotMode=0;int meet=0;
kite::Status control;
SupportRun follow;
bool attack=false;
ResponseMemory opposition;
V lastVel[2],smooth[2];
double pressure[2]{};
int lastTick=-99,age=0;
int receiver=-1,due=-1;
Ball expected;
bool valid=false,flip=false;
int exchanges=0;
};
struct Kick{
int x=0,y=0;
};
inline Kick impulse(V direction,double speed=800){
V v=unit(direction)*speed;
int x=int(std::round(v.x)),y=int(std::round(v.y));
if(x*x+y*y>640000){
int d=int(std::sqrt(double(x*x+y*y)));
x=x*800/d;
y=y*800/d;
}
return{x,y};
}
struct Tables{
double drift[H+1]{},act[H+1]{},radius[H+1]{};
V dir[128]{};
Tables(){
for(int t=1;t<=H;++t){
drift[t]=1+0.9*drift[t-1];
act[t]=10*(t-0.9*drift[t]);
radius[t]=act[t]*39.45;
}
for(int i=0;i<128;++i)
dir[i]={std::cos(2*pi*i/128),std::sin(2*pi*i/128)};
}
};
const Tables tab;
namespace danger{struct Map;}
struct Path{
mutable danger::Map*preview=nullptr;
V center[4][H+1];
int impact[2]{};
V offset[2],impulseAfter[2];
void contacts(const Frame&s){
for(int j=2;j<4;++j){
int b=j-2;
for(int h=1;h<=4&&!impact[b];++h){
for(int i=0;i<4;i++){
if((h>2&&i<2)||i==j)
continue;
V d=center[j][h]-center[i][h];
double d2=sq(d);
if(d2>=360000.||d2<1.)
continue;
V dv=(s.p[j].v-s.p[i].v)*(1.-.1*tab.drift[h-1]);
double dot=d.x*dv.x+d.y*dv.y;
if(dot>=0.)
continue;
double l=norm(d);
impact[b]=h;
offset[b]=offset[b]+d*((601.-l)*.5/l);
impulseAfter[b]=impulseAfter[b]+d*(-.675*dot/d2);
}
}
}
}
explicit Path(const Frame&s){
for(int j=0;j<4;++j)
for(int k=0;k<=H;++k)
center[j][k]=s.p[j].p+s.p[j].v*tab.drift[k];
contacts(s);
}
};
inline double enemyGap(const Frame&s,const Path&path,V q,int k,bool goal,int lag){
double g=1e8;
for(int j=2;j<4;++j){
const double r=(goal||s.p[j].cd>k)?450:500;
double m=norm(q-path.center[j][k])-tab.radius[std::max(0,k-lag)]-r;
if(q.x>11700.){
V center=path.center[j][k];
double rad=tab.radius[std::max(0,k-lag)];
double dx=11700.-center.x,dy=q.y-center.y,d=norm(q-center);
if(dx>=0&&dx<=rad&&d>1&&center.x+(q.x-center.x)*rad/d>11700.){
double span=std::sqrt(std::max(0.,rad*rad-dx*dx));
double lateral=std::max(0.,std::abs(dy)-span);
m=std::max(m,std::hypot(q.x-11700.,lateral)-r);
}
m=std::max(m,q.x-11700.-r);
}
g=std::min(m,g);
}
return g;
}
inline double extraGap(const Path&path,int j,V q,int k,double r){
V c=path.center[j][k];
double a=1e10;
if(c.x>11700.)
a=norm(q-V{11700.,c.y});
int h=path.impact[j-2];
if(h&&k>=h){
V z=c+path.offset[j-2]+path.impulseAfter[j-2]*tab.drift[k-h];
z.x=std::min(11700.,z.x);
a=std::min(a,norm(q-z));
}
return std::max(q.x-11700.,a-tab.radius[k])-r;
}
inline void enemyGaps(const Frame&s,const Path&path,V q,int k,bool goal,double&full,double&lag,
bool check=false){
for(int j=2;j<4;++j){
const double r=(goal||s.p[j].cd>k)?450:500;
V c=path.center[j][k],delta=q-c;
double d=norm(delta),m0=d-tab.radius[k]-r,m2=d-tab.radius[std::max(0,k-2)]-r;
if(q.x>11700.){
double dx=11700.-c.x;
auto bounded=[&](double rad,double m){
if(dx>=0&&dx<=rad&&d>.1&&delta.x*rad>dx*d){
double v=std::max(0.,std::abs(delta.y)-std::sqrt(std::max(0.,rad*rad-dx*dx)));
m=std::max(m,std::sqrt((q.x-11700.)*(q.x-11700.)+v*v)-r);
}
return std::max(m,q.x-11700.-r);
};
m0=bounded(tab.radius[k],m0);
m2=bounded(tab.radius[std::max(0,k-2)],m2);
}
if(check&&(c.x>11700.||(path.impact[j-2]&&path.impact[j-2]<=k))){
double g=extraGap(path,j,q,k,r);
m0=std::min(m0,g);
m2=std::min(m2,g+tab.radius[k]-tab.radius[std::max(0,k-2)]);
}
full=std::min(full,m0);
lag=std::min(lag,m2);
}
}
inline double kickDistance(const Player&p,const Ball&b){
return sq(p.p-b.pos());
}
inline bool available(const Player&p,const Ball&b){
return p.cd==0&&kickDistance(p,b)<=250000;
}
inline soccer::i64 exactRoot(soccer::i64 n){
if(n<=0)
return 0;
if(n>(1LL<<51))
return soccer::isqrt(n);
auto d=static_cast<soccer::i64>(std::sqrt(double(n)));
if(d*d>n)
--d;
else if((d+1)*(d+1)<=n)
++d;
return d;
}
inline void exactClamp(soccer::i64&x,soccer::i64&y,soccer::i64 m){
auto n=x*x+y*y;
if(n>m*m){
auto d=exactRoot(n);
x=x*m/d;
y=y*m/d;
}
}
inline V roundedAccel(V a){
soccer::i64 x=std::lround(a.x),y=std::lround(a.y);
exactClamp(x,y,40);
return{double(x),double(y)};
}
inline void assign(Move&m,V a){
m.ax=int(std::round(a.x));
m.ay=int(std::round(a.y));
}
inline unsigned finishBall(Ball&b){
unsigned hit=0;
if(b.x<150||b.x>11850||b.y<150||b.y>7850||
std::min(b.x,12000-b.x)+std::min(b.y,8000-b.y)<1212){
static constexpr soccer::Wall surface[]={{1,0,0},{-1,0,-12000},{0,1,0},{0,-1,-8000},{1,1,1000},{-1,1,-11000},{1,-1,-7000},{-1,-1,-19000}};
soccer::i64 x=b.x,y=b.y,vx=b.vx,vy=b.vy;
hit=soccer::wall_collide(surface,8,3000,5000,true,150,4,5,x,y,vx,vy);
b={int(x),int(y),int(vx),int(vy)};
}
b.vx=b.vx*97/100;
b.vy=b.vy*97/100;
return hit;
}
inline int ballStep(Ball&b,unsigned*walls=nullptr){
b.x+=b.vx;
b.y+=b.vy;
if(b.y>=3000&&b.y<=5000){
if(b.x>12000)
return 1;
if(b.x<0)
return-1;
}
unsigned hit=finishBall(b);
if(walls)
*walls|=hit;
return 0;
}
inline Ball previewBall(const Frame&s,const Team&a,int&goal){
static const soccer::Game blank(soccer::Config{},0,0,false);
auto g=blank;
g.bx=s.b.x;
g.by=s.b.y;
g.bvx=s.b.vx;
g.bvy=s.b.vy;
soccer::Action actions[4]{};
for(int i=0;i<4;++i){
g.px[i]=int(s.p[i].p.x);
g.py[i]=int(s.p[i].p.y);
g.pvx[i]=int(s.p[i].v.x);
g.pvy[i]=int(s.p[i].v.y);
g.cd[i]=s.p[i].cd;
if(i<2){
const auto&m=a.a[i];
actions[i]={m.ax,m.ay,m.kx,m.ky};
}
}
const int scorer=g.step(actions);
goal=scorer<0?0:(scorer==0?1:-1);
if(goal)
return{};
return{int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
}
inline double releaseClearance(const Frame&s,Kick kick,V a0,V a1,int rivalStyle){
V center[4],vel[4],adjust[2]{};
V raw={double(s.b.x+kick.x),double(s.b.y+kick.y)};
for(int j=0;j<4;++j){
V a=j==0?a0:a1;
if(j>=2){
a=s.acc[j-2];
if(rivalStyle==1){
int i=sq(s.p[j].p-s.p[0].p)<sq(s.p[j].p-s.p[1].p)?0:1;
a=unit(s.p[i].p+s.p[i].v-s.p[j].p-s.p[j].v)*40.;
}else if(rivalStyle==2)
a=unit(raw-s.p[j].p-s.p[j].v)*40.;
}
vel[j]=s.p[j].v+roundedAccel(a);
center[j]=s.p[j].p+vel[j];
}
for(int i=0;i<2;++i)
for(int j=i+1;j<4;++j){
V delta=center[j]-center[i];
int n2=int(sq(delta));
if(n2>=360000)
continue;
int pen=601;
if(!n2){
delta=vel[i]-vel[j];
if(sq(delta)==0)
delta=j<2?V{0,1}:V{1,0};
}else
pen=601-int(std::sqrt(double(n2)));
int d=int(std::sqrt(sq(delta)));
V push={double(int(pen*delta.x/(2*d))),double(int(pen*delta.y/(2*d)))};
adjust[i]=adjust[i]-push;
if(j<2)
adjust[j]=adjust[j]+push;
}
double gap=1e6;
for(int i=0;i<2;++i){
V p=center[i]+adjust[i];
p.x=clip(p.x,300,11700);
p.y=clip(p.y,300,7700);
for(int sx:{1,-1})
for(int sy:{1,-1}){
double x=sx>0?p.x:12000.-p.x,y=sy>0?p.y:8000.-p.y;
if(x+y<1424){
int correction=(1425-int(x+y))/2;
p.x+=sx*correction;
p.y+=sy*correction;
}
}
gap=std::min(gap,norm(raw-p)-450.);
}
return gap;
}
inline bool tightRelease(const Frame&s,V raw){
for(int i=0;i<2;++i){
V coast=s.p[i].p+s.p[i].v;
if(sq(raw-coast)<501. *501.)
return true;
if(sq(raw-coast)>850. *850.)
continue;
for(int j=0;j<4;++j)
if(i!=j&&sq(coast-s.p[j].p-s.p[j].v)<675. *675.)
return true;
}
return false;
}
inline bool feasibleRelease(const Frame&s,Kick kick){
V raw={double(s.b.x+kick.x),double(s.b.y+kick.y)};
if(!tightRelease(s,raw))
return true;
V away[2];
for(int i=0;i<2;++i)
away[i]=unit(s.p[i].p+s.p[i].v-raw)*40.;
for(int style=0;style<3;++style)
if(releaseClearance(s,kick,away[0],away[1],style)<4.)
return false;
return true;
}
struct Shot{
Kick k;
double score=-1e9,guaranteed=-1e9,reactive=-1e9;
int t=0;
};
namespace danger{
inline double price(Map*,Kick,Ball,bool,int,double);
}
inline void rateShot(const Frame&s,const Path&path,Kick kick,Shot&best){
if(!feasibleRelease(s,kick))
return;
Ball b=s.b;
b.vx=kick.x;
b.vy=kick.y;
double worst=4500,react=4500,own=4500;
for(int k=1;k<=std::min(35,s.left);++k){
V pre={double(b.x+b.vx),double(b.y+b.vy)};
int end=ballStep(b);
if(end<0)
return;
V q=b.pos();
enemyGaps(s,path,q,k,end==1,worst,react,true);
if(sq(pre-q)>1)
worst=std::min(worst,enemyGap(s,path,pre,k,true,0));
if(k<=4)
for(int j=0;j<2;++j){
double gap=norm(pre-path.center[j][k])-450;
if(k==1)
gap-=24;
own=std::min(own,gap+std::max(0,k-1)*55.);
}
if((k&1)&&end==0&&best.t){
double bound=
.80*std::min({700.,worst,own})+.20*std::min({650.,react,own})-3.2*(k+1);
if(bound<=best.score)
return;
}
if(end==1){
double safe=std::min(worst,own),realistic=std::min(react,own);
double score=std::min(700.,safe)*0.80+std::min(650.,realistic)*0.2-3.2*k;
if(path.preview&&score>best.score)score-=danger::price(path.preview,kick,Ball{},false,k,safe);
if(score>best.score)
best={kick,score,safe,realistic,k};
return;
}
}
}
struct BallisticTable{
static constexpr int angles=1024;
int distance[801][H+1]{},velocity[801][H+1]{};
Kick shot[angles+1]{};
BallisticTable(){
for(int v=0;v<=800;++v){
velocity[v][0]=v;
for(int t=1;t<=H;++t){
distance[v][t]=distance[v][t-1]+velocity[v][t-1];
velocity[v][t]=velocity[v][t-1]*97/100;
}
}
for(int i=0;i<=angles;++i){
double a=pi*(i/double(angles)-.5);
shot[i]=impulse({std::cos(a),std::sin(a)});
}
}
};
const BallisticTable trajectory;
struct TravelInverse{
static constexpr int distanceLimit=22000;
unsigned short first[H+1][distanceLimit+1]{};
TravelInverse(){
for(int t=0;t<=H;t++){
int v=0;
for(int x=0;x<=distanceLimit;x++){
while(v<=800&&trajectory.distance[v][t]<x)
++v;
first[t][x]=static_cast<unsigned short>(v);
}
}
}
void arrivalTimes(int dx,int*result)const{
if(dx>=0&&dx<distanceLimit){
int high=801;
for(int t=1;t<=36;t++){
int low=first[t][dx+1];
std::fill(result+low,result+high,t);
high=low;
}
std::fill(result,result+high,0);
return;
}
int k=36;
for(int v=0;v<=800;v++){
while(k>1&&trajectory.distance[v][k-1]>dx)
--k;
result[v]=trajectory.distance[v][k]>dx?k:0;
}
}
};
const TravelInverse exactTravel;
struct WallTimeTable{
unsigned char lower[801][482]{};
WallTimeTable(){
for(int v=0;v<=800;v++){
int t=1;
for(int i=0;i<482;i++){
while(t<=H&&trajectory.distance[v][t]<=16*i)
++t;
lower[v][i]=t;
}
}
}
int hit(int v,int n,int room)const{
if(room<0||room>7700)
return int(std::upper_bound(trajectory.distance[v]+1,trajectory.distance[v]+n+1,room)-
trajectory.distance[v]);
int t=lower[v][room/16];
while(t<=n&&trajectory.distance[v][t]<=room)
++t;
return std::min(t,n+1);
}
};
static const WallTimeTable wallTimes;
inline int inverseTravel(double distance,int t);

struct VerticalFlight{
int ticks[4],origins[4],speeds[4],count=1,firstSign;
VerticalFlight(int y,int vy,int horizon):firstSign(vy<0?-1:1){
int sign=firstSign;
ticks[0]=0;
origins[0]=y;
speeds[0]=std::abs(vy);
for(int i=0;i<3;i++){
int left=horizon-ticks[i],room=sign<0?origins[i]-150:7850-origins[i];
if(trajectory.distance[speeds[i]][left]<=room)
break;
int k=wallTimes.hit(speeds[i],left,room);
ticks[i+1]=ticks[i]+k;
origins[i+1]=sign<0?150:7850;
speeds[i+1]=trajectory.velocity[speeds[i]][k-1]*4/5*97/100;
++count;
sign=-sign;
}
}
int at(int n)const{
int i=0;
if(count>1&&n>=ticks[1]){
i=1;
if(count>2&&n>=ticks[2]){
i=2;
if(count>3&&n>=ticks[3])
i=3;
}
}
return origins[i]+((i&1)?-firstSign:firstSign)*trajectory.distance[speeds[i]][n-ticks[i]];
}
};
inline void spectrum(const Frame&s,const Path&path,Shot&best,const int*times){
if(best.guaranteed>22.&&best.t<=times[800]+2)
return;
struct Slot{
double priority=-1e30;
Kick k;
};
Slot cells[4][2][8]{};
for(int vx=295;vx<=800;vx+=13){if(allowance::used(3950))return;
int t=times[vx];
if(!t||t>s.left||t>32)
continue;
struct Probe{
int verticalTick;
double dx2,y,radius,body,wallGap;
bool wall;
};
Probe probes[6];
int total=0,nt=0,used[6]{};
for(int j=2;j<4;j++){
int tick=std::clamp(
int((path.center[j][std::min(t,7)].x-s.b.x)/std::max(80.,vx*.88)+.5),1,t);
for(int k=std::max(1,tick-1);k<=std::min(t,tick+1);++k){
int ix=0;
while(ix<nt&&used[ix]!=k)
++ix;
if(ix==nt)
used[nt++]=k;
int bx=s.b.x+trajectory.distance[vx][k];
double dx=bx-path.center[j][k].x;
double body=(k==t||s.p[j].cd>k)?450.:500.;
probes[total++]={
ix,dx*dx,path.center[j][k].y,tab.radius[k],body,bx-11700.-body,bx>11700};
}
}
int vmax=int(std::sqrt(double(640000-vx*vx)));
for(int vy=-vmax+((vmax+vx)%16);vy<=vmax;vy+=16){
VerticalFlight flight(s.b.y,vy,t);
double gy=flight.at(t);
if(gy<3000||gy>5000)
continue;
double ys[6],uBound=3300.;
for(int a=0;a<nt;a++)
ys[a]=flight.at(used[a]);
for(int a=0;a<total;a++){
const auto&p=probes[a];
double d=ys[p.verticalTick]-p.y;
double m=std::sqrt(p.dx2+d*d)-p.radius-p.body;
if(p.wall)
m=std::max(m,p.wallGap);
uBound=std::min(uBound,m);
}
int branch=trajectory.distance[std::abs(vy)][t]>(vy<0?s.b.y-150:7850-s.b.y)
?(vy>0?2:1)
:0;
if(branch&&trajectory.distance[std::abs(vy)][t]>11300)
branch=3;
double priority=
std::min(950.,uBound)-3.3*t+.018*(s.b.x+trajectory.distance[vx][t]-12000);
auto&slot=cells[branch][t&1][std::clamp(int((gy-3000)/251),0,7)];
if(priority>slot.priority)
slot={priority,{vx,vy}};
}
}
for(auto&branch:cells)
for(auto&parity:branch)
for(auto&slot:parity){
if(slot.priority<=-1e29)
continue;
rateShot(s,path,slot.k,best);
if(best.guaranteed>31.&&best.t<=times[800]+3)
return;
}
if(best.t&&best.guaranteed<38.&&best.guaranteed>-210.){
Kick k=best.k;
for(int x:{-7,0,7})
for(int y:{-9,0,9}){
Kick v={k.x+x,k.y+y};
if(v.x<=0||v.x*v.x+v.y*v.y>640000)
continue;
rateShot(s,path,v,best);
}
}
}
inline Shot shots(const Frame&s,const Path&path){
Shot best;
for(int y:{3015,4985,3180,4820,4000}){
for(int x:{12125,12490}){
rateShot(s,path,impulse({double(x-s.b.x),double(y-s.b.y)}),best);
if(best.guaranteed>94.&&best.t<=12)
return best;
}
}
struct Angle{
int id=-1;
int error=200000;
};
Angle byCell[3][28][2];
const int dx=12000-s.b.x;
int times[801];
exactTravel.arrivalTimes(dx,times);
for(int j=1;j<BallisticTable::angles;++j){
Kick v=trajectory.shot[j];
int t=times[v.x];
if(!t||t>35)
continue;
int sign=v.y<0?-1:1,ay=std::abs(v.y),room=sign<0?s.b.y-150:7850-s.b.y;
int dist=trajectory.distance[ay][t],y,wall=0;
if(dist<=room)
y=s.b.y+sign*dist;
else{
int hit=wallTimes.hit(ay,t,room);
int refl=trajectory.velocity[ay][hit-1]*4/5*97/100;
int after=trajectory.distance[refl][t-hit];
if(after>7700)
continue;
y=(sign<0?150:7850)-sign*after;
wall=sign<0?1:2;
}
if(y<3000||y>5000)
continue;
int cell=y<3020?0:(y>4980?27:1+(y-3020)*26/1961);
int target=cell==0?3001:(cell==27?4999:3020+int((cell-.5)*1961/26));
int error=std::abs(y-target)*20-(s.b.x+trajectory.distance[v.x][t]-12000)/32;
Angle&z=byCell[wall][cell][t&1];
if(error<z.error)
z={j,error};
}
for(auto&wall:byCell)
for(auto&cell:wall)
for(auto&choice:cell)
if(choice.id>=0){
rateShot(s,path,trajectory.shot[choice.id],best);
if(best.guaranteed>100.&&best.t<=times[800]+1)
return best;
}
if(best.t){
V v={double(best.k.x),double(best.k.y)},perp={-v.y,v.x};
for(double delta:{-.003,-.0015,.0015,.003})
rateShot(s,path,impulse(v+perp*delta),best);
}
if(best.guaranteed<55&&s.b.x>8200){
int fastest=times[800];
for(int t=std::max(1,fastest);t<=std::min(12,fastest+4);++t){
for(int targetX:{12002,12158,12320,12500}){
int vx=inverseTravel(targetX-s.b.x,t);
if(s.b.x+trajectory.distance[vx][t]<=12000||
s.b.x+trajectory.distance[vx][t-1]>12000)
continue;
for(int ty:{3003,3070,3320,4000,4680,4930,4997}){
int vy=inverseTravel(ty-s.b.y,t)*(ty<s.b.y?-1:1);
int speed2=vx*vx+vy*vy;
if(speed2>640000||speed2<480*480)
continue;
rateShot(s,path,{vx,vy},best);
}
}
}
}
spectrum(s,path,best,times);
return best;
}
inline int inverseTravel(double distance,int t){
int lo=0,hi=800;
distance=std::abs(distance);
if(distance<TravelInverse::distanceLimit){
int di=int(distance);
lo=std::min(800,int(exactTravel.first[t][di+(distance>di)]));
}else
while(lo<hi){
int mid=(lo+hi)/2;
if(trajectory.distance[mid][t]<distance)
lo=mid+1;
else
hi=mid;
}
if(lo&&
std::abs(trajectory.distance[lo-1][t]-distance)<std::abs(trajectory.distance[lo][t]-distance))
--lo;
return lo;
}
inline int railLanding(int start,int vy,int t){
int sign=vy<0?-1:1,ay=std::abs(vy);
int room=sign<0?start-150:7850-start;
if(trajectory.distance[ay][t]<=room)
return start+sign*trajectory.distance[ay][t];
int hit=wallTimes.hit(ay,t,room);
int post=trajectory.velocity[ay][hit-1]*4/5*97/100;
return(sign<0?150:7850)-sign*trajectory.distance[post][t-hit];
}
inline Kick targeted(const Ball&b,V q,int t,int wall){
double dx=q.x-b.x,dy=q.y-b.y;
int vx=(dx<0?-1:1)*inverseTravel(dx,t);
if(wall==0){
int vy=(dy<0?-1:1)*inverseTravel(dy,t);
if(vx*vx+vy*vy>640000)
return{};
return{vx,vy};
}
int sign=wall==1?-1:1,rail=wall==1?150:7850;
double unfold=std::abs(b.y-rail)+1.25*std::abs(q.y-rail);
if(unfold>trajectory.distance[800][t]+590)
return{};
int est=inverseTravel(unfold,t),limit=int(std::sqrt(double(640000-vx*vx)));
int best=0;
double miss=1e9;
for(int diff:{-36,-16,0,14,28,45,65}){
int vy=std::clamp(est+diff,1,std::max(1,limit));
if(trajectory.distance[vy][t]<=std::abs(b.y-rail))
continue;
double error=std::abs(railLanding(b.y,sign*vy,t)-q.y);
if(error<miss){
miss=error;
best=vy;
}
}
return miss<440&&vx*vx+best*best<=640000?Kick{vx,sign*best}:Kick{};
}
namespace tc{
struct S{
Kick k{0,0};
int ax=0,ay=0;
double sc=-1e9,guaranteed=-1e9,re=-1e9;
int t=0;
Ball nb{};
unsigned firstWall=0;
};
inline bool safe(const Frame&s,const Path&pt,int u,int ax,int ay,long long&x1,long long&y1,
long long&vx1,long long&vy1){
if(ax*ax+ay*ay>1600)
return false;
const auto&p=s.p[u];
vx1=(long long)std::llround(p.v.x)+ax;
vy1=(long long)std::llround(p.v.y)+ay;
x1=(long long)std::llround(p.p.x)+vx1;
y1=(long long)std::llround(p.p.y)+vy1;
if(x1<303||x1>11697||y1<303||y1>7697||
std::min(x1,12000-x1)+std::min(y1,8000-y1)<1428)
return false;
V q1{double(x1),double(y1)};
for(int j=2;j<4;++j)
if(norm(q1-pt.center[j][1])<646.)
return false;
return norm(q1-pt.center[1-u][1])>=646.;
}
inline void rate(const Frame&s,const Path&pt,int u,int ax,int ay,long long x1,long long y1,
long long vx1,long long vy1,Kick kk,S&bs){
if(kk.x*kk.x+kk.y*kk.y>640000)
return;
long long x0=(long long)s.b.x+kk.x,y0=(long long)s.b.y+kk.y,dx=x0-x1,dy=y0-y1,
d2=dx*dx+dy*dy;
if(d2>=202500LL||d2<64LL||(kk.x-vx1)*dx+(kk.y-vy1)*dy<0)
return;
long long d=soccer::isqrt(d2),pn=451-d,bx1=x0+(pn*dx)/d,by1=y0+(pn*dy)/d;
bool g1=by1>=3000&&by1<=5000&&bx1>12000;
if(!g1&&by1>=3000&&by1<=5000&&bx1<0)
return;
V v0{double(x0),double(y0)},v1{double(bx1),double(by1)};
int mt=1-u;
double ow=std::min(norm(v0-pt.center[mt][1]),norm(v1-pt.center[mt][1]))-494.;
if(ow<-20.)
return;
double wr=std::min({4500.,enemyGap(s,pt,v0,1,true,0),enemyGap(s,pt,v1,1,g1,0)});
double rc=std::min({4500.,enemyGap(s,pt,v0,1,true,2),enemyGap(s,pt,v1,1,g1,2)});
Ball b{int(bx1),int(by1),kk.x,kk.y};
unsigned firstWall=0;
if(!g1){
int ox=b.x,oy=b.y;
firstWall=finishBall(b);
if(b.x!=ox||b.y!=oy){
V vw{double(b.x),double(b.y)};
wr=std::min(wr,enemyGap(s,pt,vw,1,false,0));
rc=std::min(rc,enemyGap(s,pt,vw,1,false,2));
}
}
Ball nb=b;
if(g1){
double sf=std::min(wr,ow),rf=std::min(rc,ow),
sc=std::min(700.,sf)*.8+std::min(650.,rf)*.2-3.2;
if(sc>bs.sc)
bs={kk,ax,ay,sc,sf,rf,1,nb,firstWall};
return;
}
V kp{double(x1),double(y1)},kv{double(vx1*9/10),double(vy1*9/10)};
int mT=std::min(22,s.left);
for(int k=2;k<=mT;++k){
V pr{double(b.x+b.vx),double(b.y+b.vy)};
int e=ballStep(b);
if(e<0)
return;
V q=b.pos();
enemyGaps(s,pt,q,k,e==1,wr,rc,true);
if(sq(pr-q)>1.)
wr=std::min(wr,enemyGap(s,pt,pr,k,true,0));
if(k<=4){
ow=std::min(ow,norm(pr-pt.center[mt][k])-450.+(k-1)*55.);
kp=kp+kv;
kv=kv*.9;
ow=std::min(ow,norm(pr-kp)-450.+(k-1)*55.);
}
if(!e&&bs.t&&
.8*std::min({700.,wr,ow})+.2*std::min({650.,rc,ow})-3.2*(k+1)<=bs.sc)
return;
if(e==1){
double sf=std::min(wr,ow),rf=std::min(rc,ow),
sc=std::min(700.,sf)*.8+std::min(650.,rf)*.2-3.2*k;
if(pt.preview&&sc>bs.sc)sc-=danger::price(pt.preview,kk,nb,true,k,sf);
if(sc>bs.sc)
bs={kk,ax,ay,sc,sf,rf,k,nb,firstWall};
return;
}
}
}
inline S search(const Frame&s,const Path&pt,int u){
S bs;
V p1=s.p[u].p+s.p[u].v,rl=p1-s.b.pos();
if(norm(rl)>1290.)
return bs;
const double gy[5]={3045.,3420.,4000.,4580.,4955.},
ph[9]={-1.35,-1.,-.68,-.35,0.,.35,.68,1.,1.35},ds[2]={30.,130.};
for(double y:gy){if(allowance::used(5650))return bs;
V G{12060.,y},ub=unit(G-p1);
double ba=std::atan2(ub.y,ub.x);
for(double dp:ph){
V uf{std::cos(ba+dp),std::sin(ba+dp)},ug=unit(G-(p1+uf*451.));
if(ug.x<.2)
continue;
for(double d:ds){
double so=(p1.x+d*uf.x-s.b.x)*ug.x+(p1.y+d*uf.y-s.b.y)*ug.y,
sp[2]={clip(so,420.,800.),800.};
int ns=(so>=785.||so<380.)?1:2;
for(int si=0;si<ns;++si){
Kick k=impulse(ug,sp[si]);
V rA=roundedAccel(
limited((V{double(s.b.x+k.x),double(s.b.y+k.y)}-uf*d)-p1,40.));
long long x1,y1,vx1,vy1;
if(safe(s,pt,u,int(rA.x),int(rA.y),x1,y1,vx1,vy1))
rate(s,pt,u,int(rA.x),int(rA.y),x1,y1,vx1,vy1,k,bs);
}
}
}
}
if(bs.guaranteed<40.)
for(int wl=1;wl<=2;++wl)
for(double ty:{3100.,4000.,4900.}){if(allowance::used(5750))return bs;
V G{12120.,wl==1?150.-1.25*(ty-150.):7850.+1.25*(7850.-ty)},
ub=unit(G-p1);
double ba=std::atan2(ub.y,ub.x);
for(double dp:{-.9,-.4,0.,.4,.9}){
V uf{std::cos(ba+dp),std::sin(ba+dp)},ug=unit(G-(p1+uf*451.));
double so=(p1.x+50. *uf.x-s.b.x)*ug.x+(p1.y+50. *uf.y-s.b.y)*ug.y;
Kick k=impulse(ug,clip(so,500.,800.));
V rA=roundedAccel(
limited((V{double(s.b.x+k.x),double(s.b.y+k.y)}-uf*50.)-p1,40.));
long long x1,y1,vx1,vy1;
if(safe(s,pt,u,int(rA.x),int(rA.y),x1,y1,vx1,vy1))
rate(s,pt,u,int(rA.x),int(rA.y),x1,y1,vx1,vy1,k,bs);
}
}
if(bs.guaranteed<90.||bs.t>3){
const int ac[5][2]={{0,0},{40,0},{-40,0},{0,40},{0,-40}};
const double sp[3]={800.,680.,560.};
double a0=std::atan2(2650.-s.b.y,12000.-s.b.x),a1=std::atan2(5350.-s.b.y,12000.-s.b.x),
at=std::atan2(rl.y,rl.x);
for(int ai=0;ai<5;++ai){if(allowance::used(5800))return bs;
long long x1,y1,vx1,vy1;
if(!safe(s,pt,u,ac[ai][0],ac[ai][1],x1,y1,vx1,vy1))
continue;
for(int m=0;m<=16;++m){
double a=a0+(a1-a0)*(m/16.);
V dr{std::cos(a),std::sin(a)};
for(double sv:sp)
rate(s,pt,u,ac[ai][0],ac[ai][1],x1,y1,vx1,vy1,impulse(dr,sv),bs);
}
for(int m=-5;m<=5;++m){
double a=at+m*.08;
V dr{std::cos(a),std::sin(a)};
if(dr.x<.15)
continue;
for(double sv:sp)
rate(s,pt,u,ac[ai][0],ac[ai][1],x1,y1,vx1,vy1,impulse(dr,sv),bs);
}
if(bs.guaranteed>120.&&bs.t<=3)
break;
}
}
if(bs.t&&bs.guaranteed<120.&&bs.guaranteed>-120.){
S sd=bs;
for(int k=0;k<16;++k){
if(!(k%4)&&allowance::used(5870))return bs;V av=tab.dir[k*8]*40.;
int ax=int(std::lround(av.x)),ay=int(std::lround(av.y));
long long x1,y1,vx1,vy1;
if(!safe(s,pt,u,ax,ay,x1,y1,vx1,vy1))
continue;
for(int dx:{-14,0,14})
for(int dy:{-14,0,14}){
Kick kk{sd.k.x+dx,sd.k.y+dy};
if(kk.x>0&&kk.x*kk.x+kk.y*kk.y<=640000)
rate(s,pt,u,ax,ay,x1,y1,vx1,vy1,kk,bs);
}
}
}
return bs;
}
}
struct Catch{
int who=-1,t=H;
V q;
double error=1e9;
};
inline Catch flight(const Frame&s,const Path&path,int fixed=-1){
Ball b=s.b;
Catch best;
for(int k=1;k<=H;++k){
int end=ballStep(b);
if(end!=0)
break;
for(int i=0;i<2;++i){
if((fixed>=0&&i!=fixed)||k<s.p[i].cd)
continue;
double d=norm(b.pos()-path.center[i][k])-tab.radius[k]-485;
if(d<best.error)
best={i,k,b.pos(),d};
}
if(best.error<=-8)
break;
}
if(best.who<0){
int i=fixed>=0?fixed:(kickDistance(s.p[0],s.b)<kickDistance(s.p[1],s.b)?0:1);
best={i,3,s.b.pos(),1e6};
}
return best;
}
inline V catchPoint(V p,int k){
if(k!=1||(p.y>=300.&&p.y<=7700.&&p.x>=300.&&p.x<=11700.&&
std::min(p.x,12000.-p.x)+std::min(p.y,8000.-p.y)>1426.))return p;
static const auto walls=[](){
std::array<soccer::Wall,8>h{};
soccer::make_walls(soccer::Config(),h.data());return h;
}();
soccer::i64 x=std::lround(p.x),y=std::lround(p.y),vx=0,vy=0;
soccer::wall_collide(walls.data(),8,3000,5000,false,300,0,1,x,y,vx,vy);
if(x==std::lround(p.x)&&y==std::lround(p.y))return p;
return{double(x),double(y)};
}
inline V catchAccel(const Frame&s,int i,int k,V q,Ball initial){
k=std::clamp(k,1,H);
const Player&p=s.p[i];
V c=p.p+p.v*tab.drift[k],best;
double value=-1e18;
Ball b=s.b;
V before[H+1];
before[0]=b.pos();
for(int t=1;t<=k;++t){
if(t==1)
b=initial;
else
ballStep(b);
before[t]=b.pos();
}
V closest=unit(c-q);
for(int j=-1;j<16;++j){
V offset=j<0?closest:tab.dir[j*8];
V target=q+offset*475;
V a=limited((target-c)*(1./tab.act[k]),40.);
V landing=c+a*tab.act[k];
double distance=norm(catchPoint(landing,k)-q);
double score=-std::abs(distance-475)*2.0-std::max(0.,distance-497)*6.-
std::max(0.,451-distance)*8.;
score-=0.25*norm(a)+0.023*(landing.x-q.x);
if(score<=value)continue;
for(int t=std::max(1,k-4);t<k;++t){
V pp=p.p+p.v*tab.drift[t]+a*tab.act[t];
score-=2.3*std::max(0.,465.-norm(pp-before[t]));
}
if(score>value){
value=score;
best=a;
}
}
return best;
}
inline V compute800(const Frame&s,int who,int k,V q,Ball initial){
V baseline=catchAccel(s,who,k,q,initial);
if(k>30)
return baseline;
k=std::clamp(k,1,30);
const auto&p=s.p[who];
V coast[4][31];
for(int j=0;j<4;++j)
for(int n=0;n<=k;++n)
coast[j][n]=s.p[j].p+s.p[j].v*tab.drift[n];
double exposure=1e6;
for(int n=1;n<=std::min(k,15);++n){
V own=coast[who][n]+baseline*tab.act[n];
for(int j=2;j<4;++j)
exposure=std::min(exposure,norm(own-coast[j][n])-tab.radius[n]-610.);
}
if(exposure>90.)
return baseline;
bool threat=false;
for(int n=1;n<=std::min(k,7);++n)
for(int j=2;j<4;++j){
V running=coast[who][n]+baseline*tab.act[n];
V rival=coast[j][n]+s.acc[j-2]*std::min(tab.act[n],.55*tab.act[n]+5.);
if(sq(running-rival)<680. *680.||
(n<=3&&norm(running-coast[j][n])-tab.radius[n]<605.))
threat=true;
}
if(!threat)
return baseline;
V ball[31];
Ball b=s.b;
for(int n=1;n<=k;++n){
if(n==1)
b=initial;
else
ballStep(b);
ball[n]=b.pos();
}
int first=std::min(k,std::clamp(k/3,1,4)),remaining=k-first;
V best=baseline;
double bestScore=-1e30;
V tangent=unit(V{-baseline.y,baseline.x});
V a1s[9]={baseline,
limited(baseline+tangent*17,40),
limited(baseline-tangent*17,40),
limited(baseline+tangent*33,40),
limited(baseline-tangent*33,40),
{40,0},
{0,40},
{0,-40},
baseline*.52};
V rivals[2][31];
for(int n=1;n<=k;n++)for(int d=2;d<4;d++)
rivals[d-2][n]=coast[d][n]+s.acc[d-2]*std::min(tab.act[n],.30*tab.act[n]+9.);
for(V a1:a1s){
V pos=coast[who][first]+a1*tab.act[first];
V vel=p.v*(1.-.1*tab.drift[first])+a1*(.9*tab.drift[first]);
V center=pos+vel*tab.drift[remaining];
V natural=unit(center-q);
double w0=1200.,l0=1200.,e0=1200.,b0=1200.;
auto update=[&](V own,int n,double&w,double&l,double&e,double&b){
if(n<k)b=std::min(b,norm(own-ball[n])-454.);
for(int d=2;d<4;d++){
double margin=norm(own-coast[d][n])-tab.radius[n]-600.;
w=std::min(w,margin);
double gap=norm(own-rivals[d-2][n])-600.-.30*tab.radius[std::max(0,n-2)];
l=std::min(l,gap);
if(n<=4)e=std::min(e,margin);
}
};
for(int n=1;n<=first;n++)
update(coast[who][n]+a1*tab.act[n],n,w0,l0,e0,b0);
double prefix=.19*clip(w0,-780.,240.)+.32*clip(l0,-620.,130.)+.25*std::min(0.,e0);
for(int j=-1;j<(remaining?12:0);++j){
V offset=j<0?natural:tab.dir[(j*128+6)/12];
V target=q+offset*475.;
V a2=remaining?limited((target-center)*(1./tab.act[remaining]),40.):V{};
V land=center+a2*tab.act[remaining];
double ring=norm(catchPoint(land,k)-q);
double value=-1.10*std::abs(ring-475.)-8.5*std::max(0.,ring-496.)-
8.5*std::max(0.,452.-ring)-.22*norm(a1-baseline)-
.012*(land.x-q.x);
if(value+prefix+1.85*std::min(0.,b0)+1e-8<bestScore)continue;
double worst=w0,likely=l0,early=e0,body=b0;
for(int n=first+1;n<=k;++n){
if(n>5&&n<k-1&&(n&1))continue;
V own=pos+vel*tab.drift[n-first]+a2*tab.act[n-first];
update(own,n,worst,likely,early,body);
}
value+=
.19*clip(worst,-780.,240.)+.32*clip(likely,-620.,130.)+.25*std::min(0.,early);
value+=1.85*std::min(0.,body);
if(value>bestScore){
bestScore=value;
best=a1;
}
}
}
return best;
}
inline V secureCatch(const Frame&s,int who,int k,V q,Ball initial){
    struct Item{Frame f;V pos,v;Ball ball;int id,t;bool live;};
    static Item a[1024];auto&z=s.p[who];
    unsigned h=unsigned(s.b.x)*103u+unsigned(int(z.p.x))*71u+unsigned(int(z.p.y))*337u+unsigned(k)*37u+unsigned(s.b.y);
    auto&e=a[(h^(h>>10))&1023];
    if(e.live&&e.t==k&&e.id==who&&e.pos.x==q.x&&e.pos.y==q.y&&!std::memcmp(&e.ball,&initial,sizeof initial)&&!std::memcmp(&e.f,&s,sizeof s))return e.v;
    std::memcpy(&e.f,&s,sizeof s);e.ball=initial;e.live=true;e.t=k;e.id=who;e.pos=q;
    return e.v=compute800(s,who,k,q,initial);
}
inline int advance(Ball&b){
b.x+=b.vx;
b.y+=b.vy;
bool mouth=b.y>=3000&&b.y<=5000;
if(mouth&&b.x>12000)
return 1;
if((!mouth&&(b.x<150||b.x>11850))||b.x<0)
return-1;
if(b.y<150){
b.y=150;
if(b.vy<0)
b.vy=-b.vy*4/5;
}
if(b.y>7850){
b.y=7850;
if(b.vy>0)
b.vy=-b.vy*4/5;
}
if(std::min(b.x,12000-b.x)+std::min(b.y,8000-b.y)<1212)
return-1;
b.vx=b.vx*97/100;
b.vy=b.vy*97/100;
return 0;
}
struct TensorBytes{
const char32_t*src;
unsigned word=0,bits=0;
unsigned byte(){
if(bits<8){
unsigned n=weightWord(*src++);
word=(word<<20)|n;
bits+=20;
}
bits-=8;
return(word>>bits)&255u;
}
float real(){
unsigned u=0;
for(int i=0;i<4;i++)
u|=byte()<<(8*i);
float r;
std::memcpy(&r,&u,4);
return r;
}
};
template<int N>struct Table788{
float a[N];
Table788(const char32_t*data){
TensorBytes stream{data};for(auto&v:a)v=stream.real();
}
};
template<int A,int B>struct Tensor{
alignas(32)float w[A*B],b[B];
explicit Tensor(const char32_t*src){
TensorBytes r{src};
float sc[B];
for(float&v:b)
v=r.real();
for(float&v:sc)
v=r.real();
for(int i=0;i<A;i++)
for(int j=0;j<B;j++){
int v=r.byte();
w[i*B+j]=(v<128?v:v-256)*sc[j];
}
}
template<bool R>inline void run(const float*x,float*y)const{
std::copy_n(b,B,y);
gemvAdd<A,B,R>(x,w,y);
}
};
namespace pin{
struct Q{double x=0,y=0;
Q operator+(Q q)const{return{x+q.x,y+q.y};}
Q operator-(Q q)const{return{x-q.x,y-q.y};}
Q operator*(double k)const{return{x*k,y*k};}
double d2()const{return x*x+y*y;}
double len()const{return std::sqrt(d2());}
Q scale(double n)const{return(*this)*(n/std::max(.001,len()));}
Q cap(double n)const{return d2()>n*n?scale(n):*this;}
};
struct Table{
double drift[25]{},reach[25]{};
Table(){for(int k=1;k<=24;k++){drift[k]=1+.9*drift[k-1];reach[k]=reach[k-1]+drift[k];}}
};
inline const Table tab;
struct Body{Q p,v;int cd;
Q at(int k)const{
Q z=p+v*tab.drift[k];return{std::clamp(z.x,300.,11700.),std::clamp(z.y,300.,7700.)};
}
};
struct Pos{Body p[4];Q b,u;int age;};
struct Track{
Q q[25];int n=0,goal=0;double room[4]{},time[4]{};
int control[4]{},carrier,pressed;
explicit Track(const Pos&s){
using namespace soccer;
static const auto blank=Game(Config{},7,0,false);
i64 x=s.b.x,y=s.b.y,vx=s.u.x,vy=s.u.y;
q[0]=s.b;
for(int h=1;h<=20;h++){
x+=vx;y+=vy;
if((x<0||x>12000)&&y>=3000&&y<=5000){goal=x<0?1:-1;q[n=h]={double(x),double(y)};break;}
wall_collide(blank.walls,blank.nwalls,3000,5000,true,150,4,5,x,y,vx,vy);
vx=vx*97/100;vy=vy*97/100;
q[n=h]={double(x),double(y)};
}
for(int i=0;i<4;i++){
auto&z=s.p[i];double best=1e50;
for(int k=0;k<=n;k++){
double d=(q[k]-z.at(k)).len()-39.45*tab.reach[k]-(z.cd<=k&&(!goal||k<n)?498.:444.);
if(k==0&&z.cd>0)continue;
double r=k+std::max(0.,d)/360.;
if(r<best){best=r;control[i]=k;room[i]=d;}
if(d<=0)break;
}
time[i]=best;
}
carrier=time[2]<=time[3]?2:3;pressed=time[0]<=time[1]?0:1;
}
};
inline Q to(const Body&z,Q q,int k){
return(q-z.p-z.v*tab.drift[k]).scale(40.);
}
inline Q arrive(const Body&z,Q q,double stop){
Q d=q-z.p;
return(d.scale(std::min(358.,std::sqrt(68.*std::max(0.,d.len()-stop))))-z.v).cap(40.);
}
inline Q push(const Body&d,const Body&t,int mode,int side){
int best=1;double opt=1e6;
for(int k=1;k<=13;k++){
auto x=t.at(k)-d.at(k);
double gap=x.len()-585.-39.45*tab.reach[k];
if(gap<opt){best=k;opt=gap;}
if(gap<=0)break;
}
double skew=mode==2?280.:mode==3?-210.:0.;
Q bias={mode==1?-175.:0.,skew*side};
auto delta=t.at(best)+bias-d.at(best);
if(mode==4)delta=t.at(3)-d.at(3);
if(mode==5)delta=t.at(std::max(1,best-1))-d.at(best);
return delta.scale(40.);
}
inline Q keeper(const Pos&s,const Track&t,int i,int deep){
auto&d=s.p[i];
int at=std::clamp(t.control[t.carrier],0,t.n);
Q f=t.q[at];
double x=std::min(f.x-500.,double(deep));
x=std::clamp(x,345.,3300.);
Q q={x,4000.+(f.y-4000.)*(x+320.)/std::max(1000.,f.x+150.)};
q.y=std::clamp(q.y,2930.,5070.);
return arrive(d,q,35.);
}
inline Q attackBall(const Pos&s,const Track&t,int i){
const Body&z=s.p[i];double v=1e20;Q r{};
for(int k=1;k<=t.n;k++){
Q vec=t.q[k]-z.at(k);
double gap=vec.len()-39.55*tab.reach[k]-(k>=z.cd&&(k!=t.n||!t.goal)?480:442);
double risk=gap+12*k;
if(risk<v){v=risk;r=vec;}
if(gap<=0)break;
}
return r.scale(40.);
}
}
namespace pin{

inline void see(const Pos&s,const Track&t,float*x){
float*y=x;
auto add=[&](double u){*y++=float(std::clamp(u,-4.,4.));};
auto vec=[&](Q p,double k){add(p.x/k);add(p.y/k);};
auto rel=[&](Q p){vec(p.scale(1.),1.);};
add(s.b.x/6000.-1);add(s.b.y/4000.-1);vec(s.u,800);
add(s.age/50.);add(std::min(s.age,24)/24.);add(t.goal);add(t.n/20.);
for(auto&p:s.p){
add(p.p.x/6000.-1);add(p.p.y/4000.-1);vec(p.v,340);add(p.cd/5.);
Q delta=s.b-p.p;
vec(delta,4000);rel(delta);add((delta.len()-500.)/800.);
add(p.cd==0&&delta.d2()<=250000);
}
for(int j=0;j<4;j++){
add(t.time[j]/10.);add(t.control[j]/10.);add(t.room[j]/600.);
Q d=t.q[t.control[j]]-s.p[j].at(t.control[j]);vec(d,1700);rel(d);
}
for(int i=0;i<2;i++)for(int j=2;j<4;j++){
Q d=s.p[j].p-s.p[i].p,v=s.p[j].v-s.p[i].v;
vec(d,3000);vec(v,400);rel(d);
add((d.len()-600)/800);add(d.d2()<630.*630.);
add((d.x*v.x+d.y*v.y)/(std::max(d.len(),1.)*400.));
for(int k:{1,3,7}){
Q q=s.p[j].at(k)-s.p[i].at(k);
rel(q);add((q.len()-600.-tab.reach[k]*40.)/800.);
}
rel(push(s.p[i],s.p[j],0,1));
}
for(int i=0;i<2;i++){
vec(attackBall(s,t,i),40);vec(keeper(s,t,i,1400),40);
rel(s.p[1-i].p-s.p[i].p);
for(int k:{1,4,8})rel(t.q[std::min(k,t.n)]-s.p[i].at(k));
add(t.pressed==i);add(t.carrier==i+2);
int k=t.control[t.carrier];
rel(t.q[k]-s.p[i].at(k));
}
}
}
namespace mode0{
static const Tensor<192,128> layer0(U"📁󋷲򁜣򸠎񠏘򠤟񍢙󯠼󸻹󓷔𜓛󭱡𽏞𬸢󍢸𧒽򱥙󃷺񉈃󦗾򚯗𞶁󍰷񘆼򺫓𫷶󳠫򺾕񾎾򒽟񍜌󑐼􅍑򻴞񵂫󪀁񥯇󻘭󍦵󬬼𨸡𣶣𔡳󓭜򎯘󷠠󋣜񘰽􃯲󋴥񄉻󪛱󢯈񬩹񍵻򲊽򨝩񛭮𠾓󌽑𐏚𷐟󍕹𸴼񁲙򣵯󒔃󪨇򇏟󛫓񍗰󯮽񴊹󳴢񩊛󧻓򙯑񻅠񍂖򲦽񐂮𛯳򵅋󂌻񼯒󧺫񌺎𻸼𖿡𻵾𳧳󒻽񀯑򂃈󊁄𵬼󇸠񫲗𭆛󃉯󌏆򰻐󍨋𸺼𑹦򣴛񧧫󑚰񗎻򺮔󌿯򨤼󁐄񃮝󝉓󉌌򚏛󃎉񍟩𱘽򤼺𛶏񮷣󦎭󆯟򕳥󌡵􅔽񢞆񓶩󠇋󐃀񏯐𱞉󌖘𮤼񽴜󓯶񥴋󔳭񖏀𥡝󍂒󜶽򖳛󓭼𰎓󢸵򀏐񸽥󍉁񑌼􉚪𻷠񣊫󣘑񾏏󎩦񍼫񄰼󚡋򛷀󊿛󛀷𸯗𽠇񍚐󾆺񘧬򫱿񶂃󖺐󒯀񺵁󍨕󂚽𶒇󓵝􄔋󕁢𝏔􌋇󍻩򛺼񩬐𳮗򗌣󈤺򨮆򺿆󉑀򤾼􊌸󓱉񊂃󭥫𕯚𓞏񍍼𻘼𪄩󣵩󞌓󫼉𡏗򼚛񌀀𣠼􊽑򓰴򷚣󒈦򍏁􊞋񌁧􄌼􍙠󓳙􍝣󜸕𾏅􂨝񌮧𷈼򥌣󃱬򇞓󗸸񓏂򗱱񌷷󒴼𫳄󓳍񚖃󜛭򘏄񡲐񌒛򡬼򎻨򣲶򎨣󑛛󅏎𐀡񌸤򆔼񍒁󳰌򯨣󓦰񸏅򶎧񌉰񱐼𤒀􃱏񲔃󐵟񠏋򾾇񌏀󕘼񏀲񃳓󽌃󘄁񨏇񞝲񌱎􇠼󚛬𳱪󨒣󙰧񐏏򀅎񌇵򶄼򋦤󳲦𗫓󑎪󜎽򕸟񌶎󗐼򹁂񣲏򻍳󗶙򥏍񀄗񌾠􃼼𤣴󓱃󩅃󐍏񜏂򼒮񌝰񰜼񶥆򣲢𑌓󖺰򔏎򽺃񌻈򺸼󤥃󃳚򙧓󙅥򛏏򢀪񌰕𴐼𓅣𓲜񱗃󝼧𤏊򬈍񌇉򨼼򐱥𣳹򊟣󖡍𴏃򄴜񌇿􆠼󔧄󳰉󎪣󟊴𮏁𱔜񌽐󴄼󀗃󳲛𶸣󄰣񔏆򢸥񌂧񛄼򍍤𳳰󚍃󒯵򘏆񴠱񌀵𕼼􍃖󓱧򵌃󙔠򎏈󀖩񌝴󃠼𳡘񓱩𡌓󝒍𶏂򎭊񌐔󔜼􊆦򣲫򝩃󒵖񅏍𛘡񌙼񴸼󍜙󣲕򽡃󞆫𽏊񭩿񌉬󷬼񪩴򓲹񝥓󕪶򯏏񧪍񌿤񑜼󝎴𳱍󗄣󖴺񗏌񓝼񌩓󷨼𞨶򣰀𒃏򯼅𐼟󀯳􄼠𱏸𜂏񿜃􅁏򰇵𕁿򟏿󺿟򠬆􄿟􀧻􆿟򰬀𗁏󢨍𙁐񠃷𓁿󯓹𕿰񰃼􇂯񐨣𝅯󀋼𓾰񠐆𗃏󰛸𗾮󯻴􆿰񿬀𛁯𿛴𓿀򏟼􈁯񱀍􋿐񏻾𓁿󟟸𜿿񀟳􇂟􀛮𕀟򐃽𢀀𰯷􍁏򠐄􎃏󀔀􎿏🄈𓁟􀛽􆀠𿳻􊾟􏤀􍁐񀏼􌀿󏀂􌁿󐘁𚾯󀟺􋀿򐘄𙂏򠃻𗾞􀗾𑿟򰬀􍾿󐈀􍀀򏤅􏿯󰣹𗾠𰇿𘾰񀗼􍿯򰋽􎁰񀜅𘿐𠏺􏁀񟸄𓽀𰔂􋺽𠈂󷅐🨈􏾯𑗵􏄠𿸂􊀰𐈁𘃯􎳵􄺯𰌄𑁀򮟲𙹐󟷾􅃀񏬃󳽾􀨁𘾱񐣸𞁞󟐅󾼠𡈢􊼿򯰅𝾠򠔍𗃐󞷹􎿎򑌃󹀮󱤀𑁠򠓞􅿟󠇤𐾱񞼙􃁱񏿺𑆐􏧸􌂠򐌃𳾿󎨇𠺐󟗴􂃰𿠍𕀯򀫴􍁰񡏭𞀿󰀈󷀁󮓻𤾟𰬆􏆏򐣼𕾏񡐆􁃀񝄔􎷐󀴱󼃏𐋼􉁠𭈞𐂠󽿭􍁓𞷮𣀟򎿼󺁟񀫻𑾠񏷵􏀏򐃯𓿾🌀󱾿򠧼𒃀񯷷􏽟󀠊󶃠񀌐󴾐𐓾𑾯󟣹𖼿񿔄𓼯񿛳𐿟🷾􎼯񠧸𗀠򯴀􊁏򏃲刟󀀃􌁏󠇿􅀠򀈅􈀰𿬀𒿐𐗹􊀿􏷾𕀰򟸄􏀀𠋾𜽀丸􋀀񟼁𔿯􀏷󿼠刋𑀏󐇺􁾰𯫽􎾿󀋾𚿿󀌃􅽿񯟼𐾰񀌀􍽯󯷿𐾯􏼇𓼀𣲼𔼏򯳾𑀟􀃶􇽟􏳽􊿀񐜃􍽞󿣿􈿠󟨂􌿰𿯰𖼿򠇽𔃯󠗺􋾏򿟿𕽀񀃹􎁀񟷳𕿿󯳺􈿐𿣸􈿎􏣽􏼿􀇴􆁟􏛹􆿟󯯽􈂀🸌􉾿󿟻𐀟󿨃􏿐🨅𑿠𾜗𐹰񡠐􆻡𿓾󾀾𰯫𦂀򏜛𚾮򀀚𙁞򯨀􉼀񡔱􂽐򠛸󽃠𮐉𒽍񐻥􌼮􀜛󽽰񏀒􃅏󰷴𜼐񀣼􇁮񝃢𥿰𞳨𑄐𑛻𚽟𐼔󤀽󞤅󺾰󰬑𝺢񮸛𜺰򟓵􉿯򀇺𜂰𿏘𪽀񮠌𑂿󟼄𐀰񠐄􏁏򠀁𕀠𐈁􏁯󏴁􋿏򰈆􍂟󰨆𐿟񐄂𐾰񀤂𢾠񐐆􌽯􏼀􊿿񰃿􏂠񀗼􏿀񏧽𚾠򐀁􍃀񟸆𗀏򀃽𛾯񿸁𘿟򰋼𓀠񀯾􉾰񏴃􅁿򟴃𜀐𠌄􎀐𿿽𐾐𰓾􏁠񯨈𔿟󐌎󿁠񯗰𖀡񯬃􊾏񰏺𐿀򎼌􎀀񠓸𑼁🿩􁿠񾷻􎼀𰘃𗿡𐰇􏀯󯇶𗀟񿧾􍃟󟿻𜾠򁔊𬾰𐨃􅁏򿘀𥀏󍼕􋾰򿋷􊁿򯀆𙁟􏸊𔁟󏏵𐿏󐫴𐃯󠗽𜾯񮴋􊿟􏯫𔾿򎷬􊾏򟼝𡃰򿓵􍻯𰻮🻰񀃽􅹾򠠂𖿡򐗹𘿠󏋼􎿿𐏾𗁟󎿾𣽿𐓻𑽁񰀃􅀂𮳺𔽠򐐉𚾰𿤅􃿐𿴋𒺠񰓻𒼞󠋨𐃟򠬄􌿀񿤕􇿰򠠕􌽯򏃼𚁐񟄇𗁐񐐓𓿠񰏴𘁏󐤋𕁠󞐄􎼰󐰁𡸯񃇺󥿰򟟴󺆯󐳾􀀾󾧻𗂀𠣼󹀂񯧛𕹀񰗼𐂠󐀖􏹏񟟸𤺑󠌂󬿁򂃿󤄡𒀛􆺯󀬃􆄟񂋬􎆀񀇳𢇏򠠄􉽿󣄖𫽏󀗱𡁾󯠘𙺐򞠅𡻯󰸊󶾿󁸂𴁐𮻶𐂽𐠙􋹏򑠁􄅏𿸀􌻮󂀦𽁐󠸊🃁񯓟􊁿󰐂󪃐񀫜󩶠񠰒𣹏򮸆􀇠󀄜𣺰󓇬􌾡𐫺𕄠񐷽𘼿󠳹􃻯򏌎𢁞񮰌󿵯𭷰𖀐񏠊𯅰񱇐𞽿񿏬𕻽򾌃𞀲򡟫𘽟񿿶𤽯𿜓𚆠􀸐𒁀𠌄􎿰𿴄𗀐𠓿􎾰𠄂𒿀𠋾𖾿򰌁􎁏󠇻􎿐񐐁𐿯󠔅𒀟󐈆𔿟򰈃𐁠𠌄􏿀񀌃𓀰񠏿􌀐񯷹􎀏󰀃𔀟󿼀𓿿󀟺𔀟󠗿𐁏󐃼𑾿󠗽𓀀𐃺𖿰񀈅𔿐񠋾𔁠񀈂𐀠񐐂𒀏􏷻􊾐񿰀􊀐񐘅𑀀𯻹𖀯󰋼𑽯򀃯􆁿󠬅𞁀𐄂􏂰𰔁􏁀򀃿𚿀𯸂𗂯󀄇𕽰񀋽𑿐򀷾􈾯󰌃𒀀򰳿𐿰򐇹𑽠𰃿􍀀򀨁𒾏󿯶􍀐񐫿􌾠󀴉𑿟󯠄􋀠񀄄􍼯󯰁𓿰򿈋𗿐񏠀􈿰𰓿𖁐􏼂𔀠𿸂􏿐񏠄𒀟󏰃􋿯򠴁𓁟󰀆􏿰񏬂􌾿󯸄􎁠𐈋􌿯񠇽𖿐𐇿􋿰𰄈𓿠񠃶􇀐򟤂𒾀򀔁𔁐𯴃􏀠𰗹􊿯󐄁􎁠𠛽􋁀𰟸􋀀񐧾𐁀򿬌􍁐𐃿𓼐񐌆𐿀𠔀􋾰񐌀􍿠𐃽𑽿󿬃􏿀🯿􄅏󰰄𓽏󯴇𐿰󁇽𕀏󡀆𔾠񠄅𗄯󰗸𞀏򟐃􍿐🬊𗀏󀘅𖃀𰈇𐿰𰀋􍼯򀳿𑽰򯔎𗁠𿸄𗀀񐋹𘀿󐘍􊁏󿼃𖀿􏷸􎽡𐐀𕁠񏷴􋁐񀄇􏁰󠔅𓀯󯣼􉁏󯿻􍀟򟴁𓁠񀤅􎀰򀈃􍾟󟬁􏾐񀇸𐃀򏈊􆀰񀰆𔿠𐔇􋀐𯸇𜾰򐗴􌂯󰀄𓁯󠣷􋁟򐫾𓂠񟴇𕀀񐟾𐀀𰟼𙃿􀌀􎽯󀌀􏿠🸈𒀐𯴄𚾠🳽𒀟񿻾𓿠񏷼𔀿󿬁𒁐󏷻𓿰🳿􌁐񐀀𐀯󏰅􏾰򠇽𔀰𐓽𑿟󰀃􅾐񐏼𔾐𯿼𓾠𿯾􍀠𯸈𔀠𐈆𘿯󿷾􊀏󏷾􋿐񿳹𑿿󰀀􎿐𠈀􎁏󠜃􏀐񐈄𑁟󀇻􊿠𐈁􊁠𰔃􎁀𠛲🿢񭟱󼻎򿗷𸆀񮜁􇽡󯜏𳹐󝃽􂽾𰈇󯾎򽼂𠸡񞣤𑷳𞴐􂅎񑃑𬽠󯛸󸻽󀋿󱃡򱯩𽅎𿫏󮸑񝿫𖾞𮔗􎅐𱟜􀹂򟸆󹀐󱻩󹌁󿷏񁿏󂟵􊀼􏬏􎻀󮟏􋾳𡧹𒴝𐴤𑀁𰗾􎁿󏄄𓾯󯫽𓿐𐬃􋀟򐄃𓽰򐔀􍀿𯳿𝁏󠀂𕀐𿷾𐁯𐈂𕀏󠋼𕀏򠧾𒿠񰃹􎀟򯻻􎄐󀬅􎿀񏰇𓁿󐀁𒾠𠀁𑽿򿴇𒿠🻸􎿠񯼆􋾟󰃿􎂯󰄌􏿰񐌂􉀏􏛶􌁟󀠀􀺿񎿴𘺣𡤁𫻝𯻗􍿰𲏚𥀏􎟙󦄰󃇺𺀾򀇲􎄏񟣹􀾀󢌄𔻏񀏾󲅏񠋜𶄂򮇳𔺮󐳴𔿱񀧙𦼡򞇸􋼿󝻶񁄏􀃣󩾏񀈄󟿱񀋢𘽑򽣸󻿑𐷻󿿀򀌅𽻁󟴋𗃓𠇿𬀠򑰅󫁐򑴑􏀾󽻭󳇾􎟔􃌍󐧷􎸯򰄍󪄠󿿬󴺰򟏙􆄿󜿫􁆒󽄇􆅂񎨒񁼾󱀃􄿭𱌒􁊠󟋏􋄑򎸮𷀁󯄛𐌝󐏾󾂝򿴅𕃏򲰤󿾯󏐈󾆟󯿱𸀍𞜡󻀟󀗿񁀍􁈑𪿏񯰛𙆮񒘅󤻰򭄮𒵣𭐆𜈀򏯵𔇀򾷾󴀑򰬱󱈏󡳏󲿜􏔖𖃞󏃵𔽾򏰇󾀰񑘥𙅀𝯵󴅠󞠋􍅰󝻬𳿯𐣱󻾭􃃰󟾏񟤅𮼲󮟣􆅑򀨂𓴟􏳳􄶐󢘈􄽠𿛡󼾾񀃯􎁠󡋭󿃎󣇰􅂟򱔀󼷱򍠢𠿣𠋾􍿿󿴀􈿐🸂􍀰𯼄𒾿􀄁𒀿􏰀𒿟󟸅􌀀񀈄􎀀𰃽𑿯󏰁𒀏򰌀􋿠🬀𔾟󿸀𔿐🸃􏀠񀈅𐀏􀗾􌀯􀄂􏀏󏬄􋾀𯳾𕁏󯯾𔿟󯻻𓿠񿯽􍿟􀋾􎿟򰋽􍿠𐏻􍀐𰋼𓁯󟤃􎿟󠨀𐁯􀄄􎾯􏣽𕁿􀋽􉁿򟫼􋿐𐌃􇿀𰔃𕿿󏴁𐾠􀏽𡀰񐓾􎀰󐇸𔀀🨊􌀟􀣾𑽐񏣴􏁀񠄂𐀐񐣾􎁰𠄋􎂐𰈃􍿰񯿽𖀟􏸀􉀯򠋿𓀰򠋹􎀏󐔂􏾀񐤈𑽠򏰂𓽰񠈀􎀠𿴀􋾠􏸅𑁯󟬆􏀀񠏻𙾏󮨂􋀀񀌂𒾠񟸃􍁏򯷽􋀐񀏹𑾿򿼊􍾀𐐀🿐𰓺𓂏򠠈􊀠𐜀𖿿󿯺􉿰𯴁𝿠🼏𜂯񿰄𒿟󐨂𖀐񿗻𙀯󀃻􉀏񰣿􏁏񠋼􎀀񯏾𓾟󯷻𓁏󐔈􊁀𠏾𔿀🼂𑀰𐓽􏿐򟳻􏁏􀌅𐀐𰏿𐿟󯷽􌿠񀄂􏂰򿷶𓿏󀃬𐾿􀤃𗀀񐄈𔀏󿯴􎾐񟤄􍿐񟷸􏽐󀇵􎁠򀔅􉿯󏷷􎀠🻾􎽐𰃹􏁰񀓾􏁰𐃿𒀠􏼅􊀰𠈁􍃏𠧽􍁿􀠃𒁐񐀈𐀐򀈆􏀠𠋼𔂏򐣺􍀰񐔈􊀰🨂𘿟􀟺𕾟򐏧􍼠𰋽􉃿򿷼􊂯򏤅𕀠񟷽𔀠񀧹𐿟󯣻󿾐𐈇􊼰񿇾𗀯󯰀𐿀񰌂􏾀𰓴􍂏创𔿟򿠃𒀰񰃾􏀿󠗿􎿿𐀁𗀀𐋽𒿯󯿺􉿠񯴅𔁟􀐈􎿐񏴃𐀯󿼃􉀟󰄂􍿀𿷻􎀿󠀂𒾯򰏾􎾐񟰁􈀐񀀅􍿐🳼􈾯򟸂􌁐𠋿𐀀񟴅𐿠񿰀􌂀񠠁𐁠𰃿刟􏻾􏿏󰏼𐿯󰗺𐀐񿿽􎀿􏳸􋿠񐃽􌀀򢇒𵳽𞨛񀀳𭀙􂼰󜼄𿌟󃇏𱆮򝟏􀺾򐨃󤳰󞧑𨺜􀛏􍴁󌼊󬽀󲠐󟸐񼿘󠅽󣃏񁋿򀔅􏼍𽓏𿵯󯏏󣵀򾠔𰇟񑨍󫴰񏧳𚹯򐸩񁷐񐧏􊌞򯌘𘺒񐧯󠀾񽬊𳺣𠷳𡃑񠯹𛽠񟌊𖻏􀏨􃂿󑌀𔾿񯤂􄃏񰧮𞁏𿼁􊽮󰰅󬀐񐫳􀿯󯿼𖀯􃃴􏄡񀇱􃃠𿧾𣾐򰇸􃂯󀨰𒃟򯸊􎀠񀔃􏅏򿳨𝾏򀣸􃂁򰗺𛂯𯻽􎾿􏓷􄁏򯴉􆾰򿴀𖂏񏛹🁟󿣹􅂟򯷴𐾿򟬀𤄀󀼁􇾿🌍􅁿񀤃􌾟𾤍𑿠𰨆􈀿󰟽􊀏򯴀􋁯󿟸𐃐򾼒󿾿򀠂𩽿󱓴􇂏񰌆𚂠񀇺𝽮􏷽𙿟񡈃􋀏𾯽􋁰򟌇􏿏򀏶𢾐𠀅𘿟򟠃􎀠򠫷𕀀򀜎𜁟󠴀𘁏󿧿𔁐󯼂􇽟򀘣𑀭񿠓􀽿󐧮󻷑🐒𧽰🏳𑾁𐫼􇸏򀿼𩾐񏨋𙾠󰧬𧀰򟳱󵁿򿔏𒻾󏔊𠀢񑇸􉿐򯬮󶾿򯇲󮿠𠯴􂉯󏛮𡀡񝄍􉿞񡐄󶁐𡴋𝁿󡼂􉀠󀃫􎺱񀘋𕽠񰌃𝼁🼂𔻿򐜌􄼐񏨁𡿏𿬓𝾱𰔋𓂯򯇴󼀠򰀀󼼠񰰃􃀠𯿸𒄯󏧶􉼰􏠂🆟󟴌􈅐񰄅􎼐񐀏􋃯򟃽􍻎򐯽𑽀򀳳𫿮󐈅𓂰񯯶􍆀𐇰􂼿󏴁􂿭󠜃𠀿􀬃􇂟𿔈􅁠񯯡𠷯󠫶𡼒򀓘􂼡򐳺𖄢𠄈𫁱󮠟𕾍􀠍𐻠򐣹𕺎􎿸𠇀񒬃𒁰򑌙𘂟󞰇󻿑񍜊𐻰񮓮􎀰󑃷𗿀󠼖􊇯񐄊𕿟񰨋􎂰򀀅􇺰𐃪􈽠𐏼󹽾򞯲𚃑򯟻𩁁󰈀𕸮񰷯𠃑򠏽􇿠򟳲𡻮񿨃𒆏򠗻􍁐񀔇􏽐񰀂𢀐𿸅𓿐𿬊􉁿󿷽􀽰񏬈𤁠񿯿𙀰𰰊􉂐🴌𒾏򿬈𓿠𩐊􀿏򀇾𑿠𠌄𐃟񰛳𘿰񏴏𒿰𰨂􈂿򿫿𑽿򯬒􍁀🧶𓿟􏤅􎿿󐸏𘀿󿟺𑾀񰃺􎺀񀷼𘿰򰣽􍁠񀈆􎾟򰈀􏀠𐋶𚀠񀔂𕀯񐧶𓀯󿛿𔁠𰄅𖽠򰏼𒁟򰏼𑾿󐏿𔀠񏷺􇿐𰗻𔀐񀈅􍿯󰟼􏁐񐏹􅾯􀃽𒿏󰔀𐁯􀇽􊀠񐃿􎀏􏯽􎿀񰛻􎼏񏘃􋀏󯬆􎾠𿿹𔀠𰇻𐽏𐃻􎂀🃸􈾟𿫶􃁯􁃾􍁀񯤃𒼿󀃲𓼑򏻱􎿐𞿼􋽀𠓽𘄀񯬏􌿯񿷽􉃐򯌍􏿏򠇻􉀰🌄􆼠󟸚􈿀🯼𡁠🸄𘂿󀄂􅀏󿻷􋾠󀏾􆁰𿿹􂁯򿸁𜂐😂􋂐򀀃𒿡𠷷𒂯󟻽𐁀񟴁󻂐񠀁􋽟􏿹𘀐򿼇𓿯񯸂𒿏􀋳􍃰󯫽􎿰🯷𐂟󯠄󼀏򏷿𚂰𐣾𒼠𠇲𓁐🻻𗿿󐌂𠀀󐋻𖁿򟿺𘿐򐣿𛀰񐧿􋽀񏬁􉁰񀀁􉿯򰗼𔁐򯗽𐾠󐓿𕿯󏣹􍂿􀜆𞿿󰨀􍀿󯔇􉂿򿴀𒀯󐈃􊾰񏸂􍀯󿤂􎀏򿰁𔿟򠄌􆂰𿼁􋁿󠀃󾿰𰟻𑁿񠔀𓀯𯯼𐁀𐀃􎽠𐐀􎾏􏬃􌀀頋􌿠𣪍𐾯􀌇􍿏򿷽􈿿􀘅𒾰𰄃𒽠𯴀𑀠刎𑀀𞳶𐿿򰗰𻾍􁀁𘽀񟯺󫸯𠋾􅿎񐓻𐺏󀘥𤋀񯳸󶀡񁜅𕿑󰌇𥿰񮸈𿄟𮜑𕽯񐜃􊃏󰇐𷂿󮷜𝿡𯐂𪄑􀛘󿁟򽄑𓼠𭃏𝂿丸􇄠󐰢𧃯񡯼􈵠񒫰𦻿򮐏􍀂𭀆𠼱𿯏󶇮򟳮𤼐𰘆􍀯󠋵𕂟🣾􍂏󏸂􍾰򏰆􏁏󠳻􇾠𯘋􉂐񯗺􌿀񐀄􀄏򰀂􈆀󠜆𒀿񯤚􉾯򠳼𒽀𯟿􄃁񠤒𑂠󐃰𕀠񐐌𐾿񠳻𐾯𯳴􌿠񀌋􈿯󠈀􋾯񟫾􌂐󐈇𓿠񰸁􍾏𠻾􆿏򮴌𖾮󟷻􍁟󡔌𗅀𮬀􇂿򿴔􀀯󏷴󺽀񀔈𑄟󯯽􎿿􏏱𑼿􀐌𓁯򏤎􊽐񰌀􁂠򠗳􋄏򐠊􇁐𠤌􉄏󀛻𔁀򀏯􃂯󠄅􋼏󯃶𑼐񐳿􂿟񐓭􎾯􀰅􇀿󟻸􋀯󀔁𒂰򁐃􉄰𰨂𔼀񠠜􈿟򏓼􌽁🫾􂁑񿘋􍁟󯋸􍼰򐸀􃽏񀀋􆀠򏣭􆁱񀳳􌽰󐗳𙃟𠻿𔿟򟰅𐿰󀃺􀾐񠧳􄄐🷾􎽏򟈂𙾱𮜂􆁀𿌏𪁏􀐀𡀰򰼇󾂠🗹𛾑󰴐􎅟򾧾􈁐񿯷𕀟󿀉𡿏󀃩𙽟򿟲􍾁𮻿󾈐򰏺􄻠𑼗🿑🼋􄄾򮬂𙿟𰜃􊀰𯯪􎽐􏼑􋀏􏟹􂾯񁓸􊂠𐃰𓁟𿻼𔀏󠈈􋁟𠜋􇃿󠐇􃾿󟗻􄿿𯫻𜽯𰔏𛼯󿰄􈽀🛽􅽯򀨃􏄁񯨆𓿐򏨑𑽞󰓱𕀠𡧬𙉎򟬇𙂀񮰐𤼀񱰐𙷞򂋹􃁏򰻽𩊿󰰂󠽰𢈊𑆿𰯷𗀰񡤑󹅿󎜂𚳿񀋯𶾐񐔁󴃯򟗮􋵀񐇺𠆞𿳶𒁡󞐀𐼰񮻾􌻿󿜆􊃁🈏􅸀򑻭𰂿󯌇𮌐񮗬􇿟󏇏􎁀🀂󵴲񱀏󽹿􀛾􇿐🼄􍽠򏿻􊽠𡗺􊿠𐋿􎿯󿔌𐿿􏫪􏀠񀓿𓀟񿻻𗾐񏴄𓻀𯼀𗾠򀋼𔀏󰃾𒁟󏴂􎁰𰗺􊁏򀨂𐾰򏯺𐀀񏰆𑃠񠀄𘁀🼅𒿐🻹𓀠񯴁𐁟𿿹􌀯򿿷𓿠񀛽􋁐𠧻􍿏񀜁􏀏󰘄𐀏񐧾􍀀񯤁𕂯􀏾𔀿򰓼􏁐񟬀􎿐󐄂𔀏􏻽𔽯􀏱𔽰򟬅􎀏򐰆𒿀񟘀􋿐🼂𓀠򀓹􄀞󟬄𑿰񿸉􎂯󠀌𐀰𯘃𛀠򯨈𓀏􀟵𙀠񰃼􎿯􏷶􍿠𐇾𐀏񿷼𑀿􀄄􉁐𐇽𐾟􀌁􅿐񠌃􎀿򿸏𐿰🨁𙿀񐃿𒁀󏴂􆿐𐔀𑽰񿤋􅿀򠟾􎂿󿫼􌁠񏳳􍼟󠀃𔿐񐔊𑽟򟿻􌿰򐣺􍿰𯘀𑃯󏨂𓿀𠤀𒾿󏴂􏽟򀀂𓾰𾷹􍀯󐋾􏀿򿠋󲾐񿰇𔾯󰔆𒂀񁓼𓽰򏨃𓽟󯼅𓀏󠏾𒀏󰳼𐀿񰗾𐂀񟬇􍿐𰓽􅀀񀟽􅾰𯯿𓀿󰃯􊿮𐐍􌂀𯘅𐂿󿓿𞽠𯘁􉿟󟯺􉂏򯼑􌾀񯠂𑄯󏬄𑀀🷷𑼰󯻾􋂐񯻹𕾿󿤂𑀠񯬄􏁿󐧿𐀰񰄃𑂐𐃺􉀀񀀇􏀀򏳾􍿰񯰅􎀰񠘃𔿐񯸂𓿟􀈀􍀀𐀂􆿠񿐀􎁀񀇾􏾿󠈅􏁟򰣼􏿠񟷺𔀀򏼆𑾠𿓿𐀠𿛾􉿀񯷻􏁏􏨆𕾿󟬃􏂐񀫽𖀀񟬃􈾟󠫿𒀟󿸄􏶠򯻼􍁿🬑󱁑񀘋𞃀󯋪􈄀🛰󹃠𽿬􅽝𰟪󿃯򮷾􋌑񾼃𐾠򀿿􂷢𱋻􁹀񁸏􏀀񎫰󱽍򞛸􅀎񯸅􇼒𡸛􉺐󎸓𓾍񏣴𑽯󱈂𐃿񀛩􄾎󰐆🄠𿻣􁿿򰘀􍼯󀜂𲂯񱇱𓁽󞰒𜾰򀇩􍺟񐓿𒂏󐗽􍀠🳷􈂐𿫻􎀟󀃻􈿯񯫻𒿐󰈃􎁠񟴇􅀀񏻺􉼠𐌅𔾐񠏾􊾿󀏽􍃀𿴇􎿰񀄀􏀏򯼉𓀯󰗺􏾰𐀁𗿰򠄆􌀠򰟾𒀿򰤁􎁿󠐃𒁟񟛶􏿰🻼􅾀񿸀􍿟򠃺􍀟󀏺􀾏򠐀􅀰򟴇􀾐񠠄𣿰🿺􋀠𠈄𝀐򯔂󱾿򏯮𞿀񰣿􋀀򐤆𕿀󀃺􋽐򯷾􁃏񟻸𛀰🸃𑀀񀠀􏿐񰛼𑀰񿿽𑀟򿴄𔂰󿴅𚾰󰛸􉾰𿠈􍿠񿌓􇿐򀈇􎿮󀏼􈾰򐠄􍾏󀀃𕀐񀋿􍀠񯳿􌾟򠀂􏀯󐣽𒾯򐀃􏀀񟷿􎿠񟻺􋾯󀟼𓿐񠇺􏿠𯻼𕀿󀈄𒁐񏬄􏿠񐋻𕁟󀛺𑀀𐘄𒀰𠄅𑀰𠏾𑀀񯼂𔾰𐓺􍿠🿽𓀐񿼃􈀐򟷼𑿟󐄂􌾐񏴀􎁀𰌊𐀰𠈂𓿠񰌀􎾰𿴅􊀏󐀃􋁯򐈄𑀐񟻸𑀏󿳼􊽟􏯿🁰𰌇􍀯󰯿􍾰𑿻􊃀𿼃𘀰񠋽🀏󯻾􎿿􏤆􎿀򠫶𑀐𿨍􌀿󰜁𐀀񟛹􏿐𐔅􊿏򐀃􉀀𠀂𒁏󐸁􍀀񏤁􏿐𠌇𘽯򐀀𒁰𐏿􍀐򏷸𒀯򯤀𑂯󠃿􍿐񿰁􋀟󯧻𒁰🜅𕽀🸆𒀿􏿽𐁐🫹𑀀󏴃𓀏􀋾𔾠𰓿𕁏󟸄𒿰🸂􎾿󰋼𑿀򰧻𓿠򯤆𔁀𠇽􊿟򟸂􈀰񐏽𓃏󰐂𑀐𯸂𐿀򏨅𒀐񠋲􇿠񀀂􋿀򐗽􏾰򠏼𕿯󿴄𐀠𿸂􏁀񏳾􋀰񟸃􎿠򀠉𔃟򰐂􉀠𐬄􎀰𿸁𐾐񏰂𗿟򀟻􌿏򿣸􌾿𿼅𘃟񯳶𞀰񟻾𙿟򠋺􋂏󰈉􏀏󀨂􍁐🴃𗂠񰜁􋀿󯼃􆽰𿷻𘽿󯴈􈿿򀠁𔾏񿨀𕿏󠋻􇿯󿳾𒀐񏧳𒿐𰀀𕿠𰋿􆀰񠀀𒀀񟸃􍿏􏬇𓀯󟸂𔁀𯯿𓀿􀷼𙽰𿸌𗀏􀘂􎿯󠜂􏾰򰔁𓁀𿟼􃿐𿼊𓾰񿼀𒄀𰀅􈀏󐐂𔾰󐏴𗀠󏰅􎾿񏫾􎿰𯿴𖄟򿸀􌁐򯸅𐾟󰃹􍁏򀓾􉽯󟟼𓀿󠧼􎾿򟷺􈿟󐗿􆿟񰄁􉿯򠋶𖽐񐃼𦾿󐜂􍽰🟶𐀏🸀􏁠🴀𔾟򐇷􉁀𰃾􋀏󀐁𐁟󿤉􊿠𿯿𐾯󰧻􍿐񐓽𖀯򐔂𕀠𿿶𕁟󰋻􎂰򐯻􎿿􀌂𚃟󰃼􎃀񰛰𐀠񏠅𞾠𐔀𓿞񰀃􌄯􏧿􍁠򯣸􈽰򯯽􍿯󯯵𔀏􀨇􍾿󿨈𕂰򠈂􄾀񰋶𕾰񰈋󾁏򀗭𒂟󏫼𒀀𰌇𐿀񯼃􎃿𯸁􊿟򠃭􌁿󁏴𗾏򐧾𤿯󏣿𛿐񀇸𓀰𐫺𑁀𐇽􍀯󯿽𒁰񏰂𑿯󰄃𒀰񏤃𓀿󀇿􎁠𰀀􌿟󿛹􌀠񐀀􊿰񯻽􏿀𰃸􋀰񀄀􆿠𠌅􉿯􏻶􎿿򯬄𓿟򿷿􎀀򏷿𐁏󰃻𓀏󀌀𐿰񏷿𕾰𰜃𐿟򐄁𑾿񰗿􎿠🸁𐿏񯷾􏀿󰀂𐾏񀋿𔁐񐃻􎀰򠋾𑁯󀇾􎂐񰗻𓀀񠄂􎁀򀋽𐾀򀗿􋿿􀜈􍿀𠌍􊿰񿴀􍀏󯗹􌀀񐃾􏁿󀀂􋀿󏳸􏀰񿴇􋀯󰄋􌿀񐃾𐀿󏼂􍁏􏧾􎿏󠌁􌿟󿬆􍁀𿻻𒀠񏳺􆀰򀘃􉀀񐏼𔿿􀋾􍁐𰴐􇁿򟻿􏿯􀌂𐿀񐌆𕿠𠄉𔾟򐀉𗀀𐏼􏽏􏿻𖀯񏼄􊂠񏗺𓀯󿨒􎼰𯴀􋀠񐃸􎀀򰈅􈁐񠓺𚿠򀐃􋁀刑􋀐🴂􄂰𐀊􉁏񐗻􏀐򠔈􏿐𰘂􈿰񟼀􇿟򯳹𘿯􏐃𔀠񀃾𒁀񠋿􏁠𠈄𔀐𿷾􍿿􀠄􏀯󰟾𕁯󯸆􎁏󀋾𙁠𐌂𖁟򿟼𐿟󾷹𕀠󏴁𓀠𠃾􍀯󠀀𖁏󀐃𖁠񟗽𑂿򿜂𔀟󠐄􋁟􏴃𒿿󏼃𓾿󏸀𚾿󿬄𗾟󯬅􏂟򀨁𗀏򿸀𖀏򯸀􎾰򀤉𛾰𐣽𘀿󰧺􎀟󯠆𗁟󰘁𜾿󰄂􏼿򀔁􌿰񿨃𙾀𞻺􇿀񯯴𘁰𠋾𢾟񰣽􍾰񏫶􍿀񯐀􌁠𰏾𓄠𐨆𐀯򠟵􉁠򟯽𒿐򟫿𐽀乁􍾿󀏽𐿿󏬅􋀀񠓾𠾠򠀀𖂯򰨌𓁿󰇾􍾏󰐂𔀯󏳵𕿟󿤂𔾟񿟴􎁏󯘆𘁏󰐂𞾯󐔄􎽐🫸𔽐򏫽𚿟򟷼𐽰𿏹𐂐񠄃𒿟򠃹􈀎󰄅𓾟񐓿𕾀񏳯𑁐򏸄𒾰񀏻𓿟󰈃􍀠𯫷𔿟򟬃􌀀񠌂􌀀񠏨􉁐🴉􌽿󿯺𘾯󠗽𛂐򐘄􉁾󀟹􎿠򀣹󿼰񀌃􇀯񿬂􎿀𐌆𝂀𐟿􎿀𰋝🾯񠋿𕀎􏘅𕺰󏐇𖾰򀗾󹼿񟧼􏀠𠏫􉁏񀏹􍂟򐜀􂀡񟷻󾾿򏸀􏄏􀐑􈾀𠨄􊾟󠄈𞀰򐜂􈅭򯬂𓽀򯷿𜁏󿻿𑿯򰔅𕿠񐀀𐁏􏰅𕀏󯋷􍁐񿻸𐀿򀄇𗁯򐔅𑿟𠌀𔁟󿐇􋀰🏸𒁀񠛰𘁰򀈁𕁠񏘄𐀯􏃼𐂏􀗽􌀠𿷼􈼏􏗾𒀠𐌁𒁀𐈋𐂟󰋿𓁯򿬀𒾠򀃾𒀟􀜃􅾐񀇺𕿠󐜀􋿟󿻾􊀟򠄃􎁀񀐇􍂡駾􏼰񠘃𔁀񏏺𖀀󐏽􍀀񿻼𗂟󐈂􎀐񀘂􍿿󿬁􍿟񏫻􍀏󯔀􏀏􀀊𙿀𰌂􌀐🤀𜂏􏷲􎿯󟤂𔀟󠤊𑾰񰏽􊽰𐌀𕂯󠀀𖀏󀛿𐿠񟣽􋿯􀟿􍀏򠀀􎿠񟿽􊁐🫺𙾏򿸃𕀟󰌎􌃐𐇾𒿀񠓾􍁯󯔃𔀐񟬄𓿟󿈏􏁰񏻾􏁐񿯾􌀀򏷿􎿿󰄂𖿟񠟻𐀀񠀇􋽐𯓹􌾟򠌁𑀿򰏿𐾐𐌁􋿐񠏾𐿟􏬈􍿟󏳾􏿠𯰃𒽠𰛻𑀟󏻹𑀠򠰋􂼀󀃸􉿏򐻹🾿򠀒􅁞󞸂𙿯󯬉𕿏򀧶𙾏󟬁􁻠𿓽􎽠򀇧􈀯􏌀󼿰񏤇􊾿򏬀􇁞򎻿􍁐񐈆􍾁🷲𕿯񰫿𖁯󟻵𞾮𰤇𚾠󐘃𕺰񰗶𐻠񞤁􁂐񿤁􍁯򎸕𫂰𿗾􏀰􀐄􎃐𐤅𔿟􏯾􎂟򠔇􍀏󠋹𕂀󏸂𐿠𐈏􉿐񀟻􉽰𡇺􎀿񿸃𒁐񀬅􋀠󞴄𒾠𰛻𐿯󟴅𒃏񯸊􃾐񯼀􌾰񯴂𗁯􀛻𚿠🰀𒾿刔􍽐𠋲􌀠𰐅􎀟󐄄𐿏󏻽𒽏󀗾𗀁𯼈􎁿򿴅𠾰𠘀𕁀񠀅􍾰𰓹􎀰𐘃𗿠🴅𕀏򀓼𕀠𰌂𑀰򐏱𒁀񿓹􂿐🤂􏃰񀋱􋀀񀔇􊀿󏛿𑾯򐗶󽀏򠇾􊁀񯓴𓽟񏯿𓽏󠛲􀿏󀀇𖀀񐈈𓀟󯫽􊿯𿜈􈀯򐏷󰅏󀈀𓾰𯬂𑾯􀬊𔀐🠄𔀟񐌊𔾞󿼅𓀀𒜅􎿀䬳􎾰󿸁𔁐񀓾𓾿𯰀󺽟󟤁𔀯󯬈𞿏󀗴𓿿󠌄𔻮󯯿􀀠𐀃􃃟􀀃𓾿󯟼􏿰𐈀􉅀񟜓𑀰𐠇𖃀򿬇󹁟𐓹𐁏񰈀𐆀󞇴𓿿񀔂􎾟󿳾𙀟󿼇𓿰𐄂𓾰𐜂𑂀𠈆𒁐𿸅𓾠񰄇𑂟􏼅𐿀򐈅􏀰𰀃𑾀񏷼􌿠򟰃􍾰񀔄𖽠񿯻􏿯􀃹􃻀񎔅𓾟􏠆􏾿𞫼𒀿󟼄􇀀𰋿𘁠𐌂􉂀񀋽𕾿󏟽𑿠򀈅􍷟刖􍀿󡃾􉿠𠈁􏀀򿳼􎾐𠤀𐿰񐘀􏿐𯼂𑿠񯗶􏃏󯧾𐿏󯴀􎿀񐃺𐾏󠇻𓀯󏸉𓂏󿷾𒀀𐋻􋁀򠟿􌿯򏼂􍾏󰌁𒀠😁􎁐򐄄􈿯򏘃􊿠𯬀𔾐𯬅𐽠򯨃􎿏󠀇𓿿󐈁𓁠񀐂𓿠򏳶􉀀򀐄􏿠򰜁𖀰🨃𐽿󏨇􏂏󰃼􍿠񟼃􍾰𐜂𔁰񟷽􌿿򟰆𝾐𿸂𒁐𯼇􌽿򿏾𒁯􀌂􌃟򟰃􎾐𠟾𙾐񐐁􊁟򿨄𑀀🼂𐂠𰛿􏽯󰗸􍁟󀃹𒂏􀠋𕁐񏸁𕀰𰀆􎀀𰓽𖁰𐀁𑀿􏰃􈿿󏰉𓾐񯨅𚀠𠏽𖾠𠛻􌾟򏰅𕀠򀋸𒺟󏼅􏾠𿯿􏁟􀓸󾾿󠀇𚼿􀘅􄾀񏰁􈾟򯟸􎿐􀃳􈿐񏫻𧄰𐈂𙾰񯻾􌂀򐃾𒿞􀋷􋀯򟘁𓀏󀟻𔂯򯓶󫽐򯤁􌿏󠔅􊁰򰔇𐾠𐋼𚀿򿯸􋽿􀏸𓁯򱓽𠁏򠠀𕿰򏀊𗿐򀈃􏾠򰣾𓿟􏈅𖽠񀧬􉿏𰏿􉀀𿼆𕾟񿨌𖀏򯤈􅂿򠜀𒂯񀔃􎾿󿳼𑁟󀄂􎿟򐗹􉿰𐈄𐁐򀔁𐁏򏟼􎀐🴆𘀯󰜂𐹀򟋿􅽟󿬃𐃿򀔇􍀀🫼􌃿􀀁𐽿򏬃􇽰񰀃􌃿󐔇􍼐񀟼𓾐𐓳􊃐򀏼􎿀񐜀𚁟󠘄􆁏󀼗𐼏􀨉􉈿󠠇𐿏󰘈􏀰𒌈𒀐𐳿𗁏𿬂􇾿򏠉𘀰񐣶𑿯󰿽𒀿􏼈𐃟󿸋𐀿󯷶𛾠񀜁􎀏񀜃𑁯􀏿𓀐񐤄􏿠򿼅􌿠񀘁􆽟󏠇􉀯󀔇􄂀򟷸𐂁򟴎󽿏񿘆𜀯򟘅􇁏򰄅𓀀񰌃𙀯򯷽𖽀񠰂􍾠񏬃𑀀񿣽𞀠񡀅􎾰񯰂􋁠𿬍􏀯󰃺􍻐򰌋􍀟󡟳𣀀𯳻􅽰🌠􃽰񟨞𐽿򯷩􍆯򐗻􌼮󯷾𞁀򀜂􍺰򐗹􉼯󏃾𾽢􎴎𚽯󀈀𗃑󐬀􏿑񮠉𑆯𞻲𝌑𰗙􃀁񏼛􊁭𯷕􊁮򰛼􍄟򏣑𐁑񮣩󻹿򰿽􈾯򰟾􋽑򑀏􇾡򿻥􋿠􀳱𗸱𿴌𮾰򑷴􆽂𱃲􍿰🠐𩿡𠿺􁳰򿗰􊿾󽫾𕁰񠄊􁇏󐳩𤋑񯣬󷿱񰀁􉁎􎿾󴀱𮻩𑄀􏃻𖺿򟘇􍂰🷱􌀯򐠉󻸟򂄒𜃀􀘯𛁑򐏺􃺾􀏐𯺀򐨏𐂞򢀣𝾿񝻵𛽿󀀅􉾐󰣿𐵎򿟷𕁀񏸃􇿟󟋿􎀏􀐁𖀎󠫾􎀰󟛽􏿯򰰁􏁏󰀂􎿟󯠃𐀠🛹􊀟򰟽𖽠򿣽􍀯󟔓𗿑𰐇𓀏󀈂􌃠򠌊􃂠𰨆𝃯򠘀𐿐񐈃𤀐𐜊􎀠񐏻􌁏󿤅𑿀񀋾𔽿򯻾􌿐񏫽􍂯󯠏􎽐񰐀𐽰🷾𕃠񠌆𐁠𠗷𘿠𐃽􏿯󿫺𐃟󏴀𖿠񿨀􍁟򟼄􉿿󿘁𑿿􁀂􋿟񿷹􍾐𯼀𛿟񟷾𕁐񐐀􎿰񏐉􏀏􏐂𘾿󐴂􆿯񰬆􏀠񟻺𐁀𠜆􅀰􀫻􊾿󀓿𚿰񠌈𑃠𐀃𛁐𰈈􌽠𐤄𔾐񐄇𔾀񿻸𕾟󏷶􆿿􏰂􎿯󟯸𑿟󿼈𓀏􀧿𑀟󯿱𕀰񀗺𒁏󏻾𐀀𐔃􌁏󿻼􍿿󏷾􎾐𿯿𖀯󟷯𓁠𿸆􏀠򿨀𕼀򏻻𕾿󿘆𔀟󿸀𒾏􏴇􎀠񐋿𒾰񐇾􎀐𠋼𖿀𰐃􂁟󮸋􊾯񯷥􎀯򯯶𒃿򠗽􁾎󯓺󺺐񿫽𘀐񰬂􁿯𑣾󯀀񠏱𗾐򿷧𣻏𐳻𨾾󰫴􌺐񐯽􈿏󐜏􇀮򯠍􎂠󟴆􄽠𰐅􎿍🈇𞀀򱳠𘃯􏧶𗽯񯗻􌄟󿛛􆀯󀨋𐿐񯫽􄾏󠼈𖁯򱃕󭂎󯓱󺁠󝄃𜿑񀄏𝾰򐔄􊾟򐬔󱽿򟌀􆶿󰨃𨽀񯗱𦾠񯏴🁒򟠏𤶿󰼏𴅰񑄬𘼱𿸁𒂾򠀐𿽡𐌣𐽮񾯽󼼾񿋰𷿡𿀈𐳰􀋦󭽏􎻸􀀁򡐄􁀐񀈒🾿򞸎􍾟񏐅󭊮񾣼𒀏򰌁𚿏󏼂𓂏󏿼𘁯󐟻刟򟫹𑿐𠴂𒻀񎠊􏾠🤎􊂏􀃷􏀏󀣽􋿿󰋿􍾿򏘅􏿡𰌂􊿀𰯾􇃀𿼃􈁠򞬃􏀿󀔂𒻐񏠅􀂟󯬉􎂀򟨃􌀀🨌𒿀𰗽𒾰𐏾􄀿񀈂𒂀𿬈𕿰𿸆􍁟󰬂𒿿􀣼􎂏󿷻𑀏򠄀🾰񿫹􏁰𠃿􊿠𰄅􌀠𠔄𑾠񏤃􎁀񀏶􌀠񏬃𑿐򰜀􎀏𯬁𒽰񠇿􅿀񿼍􋽏񿴁􍀀𰐀𒁏󰤃𐾀񯬁󾁟󀏾􁁐𯴇𖿟󟬀𗀀񯨂𘿏󠄃􃾀涅􌿯􀜋𗼠񀇻􏀀𐓻􏀏򯠀􈀐𐀅𑀯󐌁𔀟񿼉𑁰𐃼𙀠𯿴𐁰🷺𒀿󀋻􏀠񠠈𕀿󿧺𐾠񏨃􏿏󯷸𖂀𐃰􌀰񟴂𐿰򏠄􎾏򯻼𓀀𞸅𘀏󿨃𗾐񯰁𐿠񠃾𒿟󀈂􋿰񐟳𐀐𐜁􋽐􀤕􆾏𠈂𛿯󰏾􎀿󯷾􎷏򿫼𕿐򠀁󮀞񐻯􄀏󐷺𛀑𯓼𑿀񠃩𓽀񠣸􍽾󟗸𑀯󿧾􍂀󰇬𐼀𯷫􇁝𠣵𒿏򐠄􄂯񰳒𙿟򠯮􆀯򡓷𑀀񀀂𕿐񀓸􍿰󟳴𑽟􀔃􍻏󀬈𭽠񀠉𠀀󰔇𒽠񏔂𧽟񟸄􄀿󀐊􏁏󏸀􃀠񟻵􃽯󐇿𞄠𠀃􊿏񀈁𛿟򞔆􉆏򀴂𑁱񟸈𗹟󠋽􊁠񠋺􏿀񑃼󼻐񐇷𔃟򀤘𐀱񠃽􊄿󰗮𒾟󯣸􊼏󠴂𙀏񯼂𗀯🸅󶿟󰋡􆾿󠛾􍀿󀈃󳿟򰛽𕿟􏧻𔀏򰃺𔿟񐗼􎂀𿘀􍻟󐃺𓿀🻿𕿟󏈇𓿟􏷿𔼀𐋶𓾐򀘅􎀠񀋶􎾰𐐂􆿯򠌄𕁐🔂􎁠񟻼𐁟𠨆􅀏􀓻𓿭񿻾􏿐񀋿𓿰񠀃𒀰񏻾􏾐𿗻􍀠񾰄𔿐🿸􍄠𡗵􋽐򐄔􍿰򏴉𞽐򯿺󸼟󏫺𓂐񯷮𑳱𞷻􌼰񿨒𔆿󏨆𒿟􎼁􊀰񿬆􉺞򿯻􃽯򯘁𢃠𼼀󹀐񏇨𜺀򎰀𒀰򏷻𗻐𾨒𓁏򞬂󷾱򿠀𕁐򐘁􍂿􏬇􎅐😊󾂀򐏰󴿟󰤨􆀐󠈌𕄐񰿲𓀟󠘓􄽀𰇸􋀀򀿼𘿟󿻺𕃠𿿷􋀀񰐌𬁀🳳􋽰򐈓􏇎񯼂𜾁𐗿􎄐𱀆󼀀򰃶􋁿󏣹􏂠􏿴􉁐񏐅𞾐󑘃􈄰񏫽𕽯򿸂󼾿򐓸􉀠󀀍𒼠򀘀𔾏󠟰􎿯󽻷􍾰򏼇𗀏򐃮􎿠񏨈􁀿񿌀􋀐񮫿𓿯󿸀𛀿񀏺󻾯󾼁𗁀񟨆𑀏󯴃􏾰򟰉􆁠󞗼𐂠𰇻𐆟􏨅𑀯󯳼􋀐𰄇𓿮󯬁􍿏􏘄􌽰󏿨􍿠򾄌􍺯񠐈􈀿󀃺𘿟􀌃􈁠🳭􁾿񟫾𐀎򀴂􀀿󾼈𝾐򠄃􋀯񐻹􌿏󐏶􌀯񿋟􇿠𾼀𕂐򾠆󳂠񏬇󳅾󠴆𒾀񁇲𘀭񐈃􁂯򰋴𑀰𰋳􌾯𯼄𝿯񏿷𒀾􏔃󯂞󰗿􈁐񎤏󯽮򑋾􆃏𠌏􊂯󀔄􏂀򮫹𝁮󰃻𗀠𐿸􎁀𿯺􁀱𐃲𔂰𰰄𛁑𰄀𗽰񡛱􉁀򏓿􉁐􏴆􉽐𞼇𛿐񯫿𕁏󠤐𔂀񏳾􈁯򑀀𤽀񏬚􈂠񀏽𥿠򀃠􍀐񏬁𓽯򀃵𖆟󿛧𛿏񠔍󺀑񀧳🀟󿌜𐾞𿷰𐿏󯣳𕂀󀤄􅁠𐀃󵾰􎫽􏿭򠃼􎂏񰇾􎾠񠓺􆾠𐧽𔁿󐛺􋀐分􋀰刁𒀯󟻿𑿟󠀄𖁿󟨅𗀯􀘁𑀯򰿽𒀟󿿽𖄠刉𝿯󯬁􎁟򰋾􍂰𐈉􌾿󰓻𐀯􀤂𓀰刃𓼠𰋿𒿟򐈀􏁟󟴇𔀠񀜋𒁐🰃𜀿􀐇𘾟򿯹􎀰󏷹𢀠𰏷􄽯񰏽􉀰𐿧𠂐𯳽𓾿򐟹𑁿󰋻􊽰񟷾􅻿󀋼𘿀𠇼􏀏􏳻𐀟󏠀𘿟򯀅𕁠𯴅􎿟󀏾𘁯򰃾􋼰񐇻𒀠񠌂􍀿􏸇𚁏󐄂𑾐🏼𔃠𐐌𓽟򟴀𓿏󐇾𔿐🴂𢾀񯸃𐄿🔆􈾠𿌈􂽀񰨆􉇏󰀅􍁾󟻽𔀯񐃾􍼞󐛽􋿯𯀈𲼠󏈎𔽀𐟮􏀱򠠀𔿡𿤐𐆟񯗳𛆎󐣯􍀀󏋼􁀟𐗻􈁟刊􍀀𰏽𒁠􀟲􎿯񰋺􏾀򠈘􎂀򐴂􁾀𰓾􊄀󀏰􀼱𯷽𒻠򂓵󵽱𠋼􄄮󡠎􍿑񠫮􆼰񏗷􉽞󯟹𤀀𐃴🆏󀟴𥁓🃾􈽱򐠌􇀭󯫲􀻁񟋛𝻰𿟳𓾟𿫱𐁐񐃨𧇠򀌈􌾿񱴘󾁱􀰄􎀠󿬀􇹯򟏷𪽯򠔊𙁐񡐝𕾿񝤂𝽡񐈂𓿀򯼅􎿿񮿵𝽰򯟼􏁏󐘄𓾀𯸃𓿐𿧻􌿠򏟿􌀐񐌃𓁐񟻽􏾯񿈅𕀯󟼀𖿠𰘂􆿰񏯾𐿐񰠉𑀿󰐆􈿐򀌂􎂰􀄆􆁐򏯿𓾟򠣿󿾟󯳻􈾿󯷺𒿟􀫺􋿯󯴃􃿟򰠅𑁯󠏾𕿐򟴃􏽀񀈍𒿐𐐉􏿏􏼅􏃰񿸆𖼰񰰅𔿐򏼀􋾟󟳹𐂏􏯾𚽯󯼂𒽠񏈆􋿿􀋻􌁀񰻼􉾟󀀈𕾰𿣿􎾰񀔀𔾠񠌆􎽀񀏳𓁀𰫽􈼿􏰀􋁟󀏼􍾿򿠂􎀠񐄁𔂠񏛷𜽯񠇿􍀀𰄈􋂿􏸃𐾿񟨁𐾿􀇿􍿠𐃽𑀯󟻾𐿏󿜈𓀰𰔀𔿿刚􎀯󠜂𒀐𰓾􇿟󠌂𕀿󀐆𐂯󐗻𖀟󐔄𓁿􏷾􏿀񀌂􏿠񏸆𕾐񀈆􏀠񐏻􎾀𐏾􉁯򟻷𒁏󰋼􋀿󿰃𑀠𿷻刟􀓾𑿐𐟾𐀿󀛻𑿐񐐂𙀯򿇐𒁰񟸡󽽟񀔈􋄡𾬁􏿍󟔂𩁯𯛰󟁠󜼂𐻏􎜗􅾐𾰌𓼝󰜡𾻐򜼊🿠񐷻􄻀񎠈𓺾󰋵𜅐򯼀𱀱򏤤󺀰𼿴𗃁򿫥𑿡񽋮􎀽󟻷􂸿🌇𖈟𾸅􎀀򯯡􄺭𐇧􅼁񿧯󟿀󯐍𓀀🴅𦺟򀐎𘄠򾴆󱼐𿸉𓻏󏓻􃾰𠷿𑀀񠷹𑼿򟃰𕂀𿿷𒿎𠨃𢀿򯣼𒃱𠛵󻅯󠀌􍿀񯬍􆽟񏬀𚀞󾿾􊁀𰄆􈿢񡃻󻄿🈊𗀠𿟭􆺰򀟸𙾞󿋾𓾡򟤃𨀰𐠁􃺏򐟿􂿠򯓾𓀏򐬃𓀐🷼􌿐򏷽𒀀򯤃𒁿􏬅􎁀񿰃􆾀🰀🁠𯼆􇁯󠀃􂿯󰛾𐿏򯯮𒀰򠈈𖀀򰄀􎀀𯬀􅂰򏰂􎾟򰏽􁾰𠘁􍂯󡤅𘁐𐔄􎀟󿬇􉁏󀌇𐻯򠃿𚿐񏰁􎽯򀛽𕿯󀋸􌿿󠌉𚁐𾿿𔼯󿴂𚃰񠀀􎾐𯬎􃂏򐄀􌿐񏧼𐁀񁄃􏿀񐣾𑀠񎗴𓿟󿴑𔽠񐀀􈀰𿸁𓿰񀈃􉂠𿸎􎀠񠣹􉽟󿨇􎂟󠛺􎺿򟨊􏂿󰐄𖁯󏗽𑽿󑔅􊁟󰔅􉁟򰈃刟񐋿𔾠񀗶𘀐𐀇𐾯򀔃𐿟󏷻𒀐񟯼𓀐񏷵􎀯􀌉􍀐񀘀𑾏󠄁𑾐𐀇𐀀𐌇􋀏󀄃􊀠𐧼􏀀񰀀𔿟􀓿𕿰󏰃􍿿󟴅𓿠🠁𖿠񠋳􌀠𯼂𒁐𐏾𑿠𐄀􎀰񯸂􍀠𰀂𒁐𠋼𓾰𿷿𐂯󏴂𐀰􀀂􊿀𿴀𓅯򐀀𒾟񿸁􎾿󠌄􎀯񏳵􈀏􏼋􏿯􀃵𗀏󰟳𖿟󯯾𒽾󯧾𖀠𰔈􎃟򐋶􋀿󯻼𓿰𐐃􊿏񿫻􀀡𰓽𒀁򯿺𕾰񠤀􎁐𿯴𚀀𰈁󽾐񟨆􌀟􀋿􇾰󏼁𐿯򿓺𕾐񠈏􆿎𿸈􊀐𰈆𧀟򟷺𔁐𢇮𐿀񿿷𖂏󿬅𞀱󐨂􌁠򐈆𔀍񏀄𔽟񐫽􌄀񀇷𔃏󠃾􎀠𰛸𨀀򁻿􏀰񟛳󻿟񰜅𘂀𰃻󷼿󯻽𗾰򏸄𗾟󐳾􎿁򀋷𔿀𠤀𘀏􀫳𓿏􀋽𐀠񀄄𓀠񰗽􋂏􀇽𐀏򯐀𐀟󐋾􎾠🻿􍀰🿻􌀐񯿽􌿀񀏻􊿯󐌁􇀀񏴅𒁠񀐅𓀯􀀃􍿰񏸀􎁀񐨁􎾯􀀃𖿀🴄𔾠񟸆􏾟􎼀𓀰񟨄𒀏󯴁𖂀𰈂􊾿󀏿𕀐񠌄𒿠𯗴􋀐񀋿𘂠򐏶􍄠񀋶􎀿򐟾𻽐𿰆𙾯󀄌􉂐𰋼𘿟󯯸𖀿񑗭𙀀𞸄𗿯󏏻􋁠𿸊􇺮񟳺𒿠򰬁𝾠񎴁􈿰񎸋𒀀򀴈􅼿󐃩􋅑𰃽􏅏􎼎􈀠򀀅􈿠🐄􍿏󟷤􊁐򐀀􍿐񿔃􏃰򱃻􃿟񯏽𑁏󰣲𑷠񠇽􊼏󟸒𙾐𰔀􎁱󞿷􉁐𿨌𗿀𠔄𗆐񀧺􉀿􏿽􋸾򀐒􃽠򯘈𝿠𿏾𘿠񠄂􏀰򯘜𐀂􀈄𒂯𿧦􎁀򐼆𓿯򰃱􆾱🼍􋁿󐌇􉁀񟻻𜁯񰔂𒾰𠈋𒀰󏰄𛿯򐌅􎁐񰘂𓀰𯷿𗁟󐀆􆼞򯨂􍀐񯻽𖀟񀋾𓾰𐈀𕿀񐓴􏿰🷺􌾟󠃦𘀰󀏹􌾟񿠁𐁯󀀀𖿠񰃿􌂯򯸃𒾐𰋾𒿯򰌈𐁐񀬃𔿿򠌅􍀠񀐂𒂀𠋾𗿠𐟶􊿐𿬁􎁰򯸁􎀞񯫹𑿀񐸑󻀯󠇵𙁰򮳽􄾀񐈑𧿯򯻱􆁀򁐀􇁰񏯼󺿎󿌃􎾡򐬇􍁟🻦𘁾򐇽𓾟򐃲􂺏򰌍𝾐󠌏􎂯򏷼􎁎򐛾􊿱𰣳󠽠󏋴𯄟򀧻񁾁񏳸󱀯񀐃𒁿񐬇􄂐𝈀𓾰񏫶􅁐𮟮𚁀󏫭𚽟󯌂𓿐󎷼󺂠񏘂􍼠񲟼􉀀񠔀􉇎򁇴􏿠𑔍􊾐𠼑𸂀𿯾𧁐񐇾󠼰񀗭􇄏􏌡􈿿𰠄􈁏󏰀𒃮󱰋􊌏󰛿􋿰𞌁𛁠𠴒𑿟󮣳􎀐򡓵𔿟󐇹𒂏򯐁𭀿󯸀𓁰𡀀𒁟򐇾𚀟󀳾􄿐񠃻𒀏򿴁􋂟󠃾􋽰񏸃𜀿󯬃􏾰𠀀𕃠𿯾􉁿󀃼􏿟󠓷𚀟􀤃􏀠񏴀𓀟􀏿􎀠񀈂􏀯􀗵􋽯򯠌𐿐𰜀𒁀񏸉𔿐򏴇𒁐🳵􏂀񟼀􎀏󰔊􊀰𐇹𑀏󟨂𒀯󰃾𗃐𿿻𔿯򿻺𕿿󯔊􍁠𐌃𝀀񟌐􈿐񯴀􏁐󟬀􋼿󰌅𒿠𰃵􎂐🨇􉾟󿠀𑁀󠌉􉾿򯟹􍿿􀠃𓿯򐓽􎂐󟤂𘿯򟼂𚂟𰀂􉀏􏸄􁿀򀨃􏿰刕𐂠򐸈𘾯򟬄􏂐񯛺􊂀𰀂􆁏󠘁􋾯󠓻􋻀𰄄𞁰񁣹🄠🿮𛼰򀴂􄻐𒔃𜾑򠴍􉿑􀯶􌆟󡷴󾇐頩􊁿񞠁𦿿򠃹𥽿𯏰􇻐󟴆􉃀𿛵󹂟򐯿𛾏򠃫𢁰𰏶􆀎򰫻𠁰󮸄𕿟򿋿𱆮󰼀𠿐񯇻🾿󟏷𗾏񏳹𤺟􁜆𜃮򟠘󺃐🷱􂽠􎧵𑿟񀈖𓼾󱏷𖿱򐋲􉃟󰇾𑾀󀄉𔂯򐟺􍾎򿫰􋆠󏻮𗇟򰐆􃌐󾫼𘽀򐌐𞹠򠬃􌽎𿠂󾿰󠫫𛽾򐄛𕄐򀄌󿂟󰧺􀾡񐄀𚀿򐛽𗾰󐠌𒸿񿧽󿀠񁀁􀾏񠋽󸀯򐃲𐿠🰀􏁐𿻻𓀰𐋹􎀀񟬅􌾠񰐂𔁟􀘄𐁀򀬄􋀟󀃾􍀰𠐀𖿰򀐁𓁏󀌆𐀐🷵𑀰𐟽􍀟􀘂􋽯󰐃𔂀𯻼𔀀𿸇􊁀𐫽𐾀🰂𐿰𿻻􊁀𐃽􎾰񏼂𖿰񠀅􎿐񿴁􏾯󐋻􄼰񐏻𐂟􏬅𚁟󰃾􌀿򠏹􃀯󐇻𐁠𯸁𘁿󐰅𓽿򟯼𙀰򟰈𐾀𐷳𐃿󏤄􄁏򠓿􋿯󀣹𓀿󿻺𔿀򐀄𐀀򟷰𓾟󰗵𓁏󠈆𐀀񟼗𐀯󰘁􎀠🷿􌿠𯰍􇽟𿰊𐃟򰇽𚁏򿴅𓁰𿴁􏀀🴀𓁐񟯽𑿠񯴃𐀐𰀃􍀟󠈇𐀏󀄂􌁏􀓼􇿐񏰁􏁐񠇼𐾿󐓻􎀐𐌅􇿟󿧽𐀟󟻺𒀀𐗼𕀰𠃾􎿿򯯹𑁀񯫾𗿐񀋿𐀯񰈃𐿯󿷽􌀯刞𐾐񏬂􎽰𐏾𐿟􏤃􊁐𐇼𗃀򑛪𙾐𿜊𧺞򏠎󶽯񯸛󻴠񰳵𓺽񐷛􈿑򽷦󾾰𰼀𳀯񞬇󻿟񏗾󽻁񞤆􇄏񾜠􉂏󑓰𙽣𯫹󵷟𾿜󴅽񿌁𒀀򰔕􊺰񂣤􆹏󮤏񁹮󐏜𙿾󑇢𮴯󀷽󟽜􎸃𔿽򡀒󶻜􂿣󬀑򏀀􅺑𰰈􉃁򐄂𠾟򟷑𑆠󠃥󳃰𡃾𗽏𐈚𜾀񟐋􋽿򠜀𙀐񟸊􎀎󑏳𝅰𐫳𚾮񿌂𘀐򏼈􏀯򐀗𓀟򱯰􋽞󀀀𕂾񐸉󴃱􁈀𪸏񰄂𙆐󑃽󾀏񠀑𕻀񠜌𗽟𐟱􊽠񀃢􃁀򢃱􄀐𰋴􋾿󏯽𔿐𐈁􏁟󯳻􋀟󿼂𒀀𰈂𕀟񀐀𗀰򀐇𔀏􏰂􎁀𯳻𐾰󟷾𒿟򠜂􏿯󀋾􍀏󠯼􎿀򐣽𖾏񐐀𚾰񯳽􎽿򿷾𑿿󰋾𐿿󐇻𓿠񐗼􋿟􀋾𐀿󟻾𖿠🷿􍿏󿧼𑿐𿳿􉻿󏸁𑄿󐘂𕀰񏤃􅀯󀀀􄁿󠃼𔁰🧿𑿯󠤂𒾰񯻹𙿠󟴃􉿿󰻸𒀟񏠆􅀟󀔀􁀠񀗹𒿏󠋽𝾰򀨂𒀐🷺𖀏􀌀􎂠򏼄𑁐󀈔𔀿󰈀𓀰񿓸𑾰𿯿􇾏񏠃𐁯󀃽𛿮󰈈𗁯󐇻􊀀񀜂􎂏󟻻𓀀񀄂𓀀𠔂􎀐𿴈𐀏󿬀𓁐𐏽􏀯󟤀􎁐񀇻𒽐𰃿𓀠𠐃𒾰񀇿􎀏􏸀􎿐🼂𑀿򰄂􎀯򿿺𒿰񀔅𘀐𠄀􋀯񰃼􊿠🨂􏿰𠏿􌁀񀋽􏀏󿷾􎀏􏰅􉿠񯿽𔃠𾴂􉁀񠋸𓂰🼅𐿰𿬃􎀠񀀃𖁠𐌈􏿀󰋾𑀀򀿾𒿿󿰅𒀿󏼐􋁐񯷾𚾠󯻽𒽯󿬁􎾐򏨁􊾯􏬈􎼐䬳􏁟󏸆􍿰𱐀𚁀򏨀􍀰𐔄𑿐񐓹𓀿󰏽􏿐🻾􍾠򀋾􏁏𐌂􏀿􀇵􃼿󏻿𘾀񯸈𕿟󰗳􈿟򠋻𔿰񀀅𕾿󰌊𙾐򐈄􅀏󟸈􏃏𰘀􈿯󿷿􏽯񠫻𓿀򿫱𓀠񟨄𒿏󐈌􊀐򠔀𕿿􀐂𐀟󰗾𛁀𰰀𔂐𑰀􎽰񰌇𙾿򟿺𒁿󰟳􆼯񀈀𘽿󠈊𓼏򀜂𔿟򠋽𓀠𐇽􎾐𐈀􏀀𯻺𑀀򀃾𑿐񀤁􍀀񯷾𒿐𐈁𑿏󯿽􍿟􀏾𙾟􏻹𓀟󰟹𐿀񀗿𐀐刄𒁐𰏾𕀏􏴃􎿰𰏾𖀠񐏶𒀯􏯺􏿟󟻿𑀀🷿􆿠񀏿𑿐𰄃􎀿󟳽𑀀񟴈𔀟󿴃𙁿𠋼𕿐񀀁𤿯􀜂𑀟򠋽𑂐񠈁𙀐𠜀􍁟󰃿𗿐󠠃𕿟𯫽􎁟󁀈􏀯򟰃􇀐򟬀􊂀񠘅􋁿񰓸𓀟󠜂󽀏󠴆𖿯󐳺􍁀󰀏𐂯󐏹􍿐򐓽𓾿󟐁𓀐񠯻𑿟󠓾􍾰刐􊼠񟿺𐿠𿋹󶾰񯸃􆿯󀬋􋼟򿟸𒿀񏗿𐀐𰗸􉀿󰜋􉃀𯿺𓿯󠗿𚻿󰃻𒁯𿰂𑽡🗽𕅏򰀀𔁏􀈏􅿯󰤄􊿱񠜈􆽀🧽𑽰򠔅𢀰񠗹𕁡񏬂𒀯􀴍􊁟󠇾𓀠󎳽􁾠񐈇􍾠𐤂󼿠񐀎𑽟򟣼􌿐򟫿𐾀򐔅􍀟􏻿𒁠𠃾𓾠򀋿𐂟󀀁􌿏򏳿􏿯􏣿􏀠񏴇𒿰𐃽𐿿󰣼􌾠𐣽􏀀🸃𗁯򿧹𛀏򀇽􆀐𿿹𒀐񠳽𒀐񿸀􉁀񀐃􏀯󰋼𔀐𯸂􍿐𰏸𖀀񐃼􌁐𠔁𗿿󐌁𒼰𯼇𘿯󀀑􏀀񿷽𓾰🰃𒀰𰔆𚀐󐋴𙀀񯼅􆃐񠐂􉼀𿬆𕾰򐔄􉽠񀋽𗿠񠋺𑾯􀄀𚾠𯗼𔀠🻶𒿠񀋿􏀀🠀􌂀𠤄𚀐𿷺􊀰𐀉􍀏򀈆􏀰򏣾􊿐񏸀􌁿􏤅􃾐𿤃􋀏񟯱𒀿󂋬𒾰񀤄􉀯􀀁􇀯񰘀𞀱頋􆿿􀇾𝿠񯋽𔁰񯼎􂿯󰋽𒻐𯸃􂂿󀻵𜾿𠋽𔿠񀫻􌾰󿧹𓄟􀏸𒁟򐗿𒁡𠜊𚂰򠔓𓇏򿿶𛿐򐣷􄿟񠄄􌁏񟳭󺁟󿳹􋀿󀛪󿀀򀯿􇀠󏷺𒂀𰐃􏁀񿷻􋿟􀀂􏿰񀀈􍀏󠏾𖃟󿛾𒁯􀀆􎿿󠗽𜀯󀠉𓁰񿸂𘀀𠏽𐿠🰃𔀏󰛻􉀏򐔀􍀟󯸁𗂏􀘀𓿰𯴁𓾿򠀄𒀿􀟼𔀯󀐅􏁟􀧾𗀐🨈𔁿󀓺𘿰񟯺𓿠񐧿𚁐񯘎􇽠񿠀𚁐򰐂􏁯󾰃􌀟󐏲􏼰񏣹𑾰񟻩􏼰񏘄􎾀񐐀𒆎󠓹𕀀󿣼􅽰𿻿𙿰񐔀􎀀򟸅𐄿󰔌𙁟򿟶􎀀񟰇􀿟􀴆𐾠𿿺􊿰񀿼𖿟󠜀􎀏󿠀􈁠򀀀􋀿󠛽𓼿󀨃𑾿🧼🃏򰿰􍄀񠜃𘿰򐈇􍾿򂃿𠁟񐬈􋂰򰧸􎃿󁐂󻃯󟸆􈿀񮯶𨿀򀟼𳾐񏯸􆾰󯼀􍾾񯨂􁁯𯳯𛿐񀨊􈀟񿳺􌽀񐌄𒀰򠼅𜁟򿠃񁂯𰌔🂟􎿺􃽯񏨈𔾿򿣸𗼐򁰂􍀮󯠡󢃿󯃾􂂿𑟸𐁏񀇿𜂮񡈁𕾱񁿷𧂐񏧢𫁀񰀊🼏򐄐􎾾񠗻􉆏񠿬𗀯񀘂􉄐󮻾􍿰򐸂𨷐򁿹𦃿🬀󱃡𠇲󻼯𿬐􉀡񯤏􋽐𿠉􍅀󐄆𜀡𿃰𓾱񑌐𓹀񯯿􊁏󰤅􅃯𿏼󹀯򰇻􎁠𯬀𔾟􀐄𖀀񟠊𒿰󀄀􎿿󯻿􎿠񠏾𘿯󠃾􏿠𰓽𒂰񀏾􄂰飢􍁐𠌃􋿿󀋻􍀟󰃸𓀏󿿹𑿠񐐃𖾿󰄁􋁐򯬄𑁐𯸆𐀠𐐆𐿟􏴁􎿀񀃾𐂀񏻾𒿠񏴃􎁏󏻸􈿰𯬂􎀀򀋳𔆐񟫻𓿿𿸄􎽐񰔁𞿰񀟴𕿐񀈀􎾯󐋼􁾿򿨄􏀐𰀆􌁟󠯳􇂠򟿱􉁰񯫻􋽐󠛼𔀠򀈇𐀏󿋾􍀿󠷸𐾿󏿴􉾯🴇𐁐򀀃𐽿􀜃􁂀򏷽𑿠𯸇􎿯󰷾𗿀򠨂􌀾򟯽􉿐🫾𐿠𿷴􎾿􀃽𐀀񏴅𒿯󐇻􎿠񏿸𐀟󿴁􎁐🫽􌀯󰌁􍁐🯿􏁠񯼁􍁐𐃾𐿠𐋽𐿿􀏾𓀏􏰀􉾿񰌄𑾰𯸀􎿐񠏾𗀐񠇻􌀯򯷿􍿯􀃿􏁯򠋽􏿟󿳾􏀠𿻻𒁏􀏼𐀯󿼃󽋭򱫵󹀳🋵𠼟󮌒󟁟򟌃𥽠񟏪󪴠𿏱󱽞󠃧𚁮􍈀󶹟񑏺𕻐򿏶󪽟𢐃𲅭񽗱󶈿񰻿􉀭򠐀𕿟񑗦𩀰񐔇𮻠􀄏󽶿񎻵􎽯𞟰󧽑񀋾󭻠򑇐𗂠􏷔𦳱🷛𫻿񟗶𕃍􁰓􃁁󿿐𕺟󐬍􆃾򠬁𓄀𯜈􅁀𿰂􎁠𯐀􁾰𿬃𥀠򿨖𕅰𐄈􍽠󏐀􍾀𱀄􊀿󱫽𕃯􀃸𘁿󠇹􈿯󿬃􃼾񿿴􂁐󐷾􏿏񀗸𕀯򿴃𕄀🬑􈀿򁰃􍂀񐇿𝽯󰋳􉀏􀃽􌿯󞳰𗄠񯨃􈀠򠗯􎿠𐋽􊀟򰀀𛁐񯴈𐿠򰀃𒿰񀀂𒀀񠋿􎿯򰄄􏾰𠏾𕂏󠌀􂁀𠄇𒀯򠀅𕿰񀋸􍀏򿯷𐿟򟣻𘿿􀌂𓀠𠇿𕿐񏴈􌾠񏜉􏀰򀔆𗿠񀀀􎀀񯸂􈾰𿯾𒀠刅􎿐񐗽􊀏􏬅𑾿󠃾𑇿󏏹􍿟򠜅𚾿󐄈𝀰𐗹𓽀񏸀𕀠𐴂􋿿󯨂􌀐򟓻𑀏󟫾𑀰񏟹􎂐򠃹􎿑𐄁􎁀򀀒𑀯󿘉􉁐𠠀􍿿򯻵􉿀񏜆𕀐񀈋𘁏󠤀𓁐񿳾𑾿󯸁􎁟󀛺𐾐𠘁􆁎򯛼􎂀𿨀𖀀𐃴𓀀񠈁􏀏󠓾􋿠񀏾􍿿󰏸􍀐񏛾􋿏󐃽𓀐񠋽𐿟󯻼𐂀񐀄𑿰𰀅𕁐🻽􍿏􏻼𒀠񯬁􍿯񏻿􋀏󠈂𑿐񯰇𕁰񠈀􋿏􀀁𕿟󿣾􍿟󠓻􎀠򀏾􎿠񏻿𔁀񏬅􅿏󿿽􎆠񞔀􏿀񯿽􊀿󰐇𔿐𐌂𐁿󠌃􍀏𰄇􏃠𯷻􎿠񯳻𑀐񟓾𗁀𯷲𗾰򀐀𒀿򐸁𐁰𠋽􎾿򿣻𖿏􏤇𕿠񐄂􉿟󀀁􅿿󐰀􋀿򐈃𐁐񠄇𓁐񐗾𐁠𰄂􊾿򏸈𓿯󿼃􍁐🻾𓂯򟿶􄽟󠄇𽀾󿴃𐽠𰌄𓀿󀤎𒀠񿴃􀁟󰄀􋁐񯳻􄿏󠄉𑄎󿻸􅿀򰀃𕁿󏫵𐂀🫻􌁿󰃻𒀐𑧳𚀠🷵𚀰󏜃􌿮􀋾𐿟񀼄􏂿􁄃𐽐󰀈𖿯򰋻􋀿򰨀𛾀򯳿􊀀񰋺𔴯򀃸𝿿󿻼􏀯󿄁􌿏󏳾𓁏󿴃􍀀𿬂𑿿􏳽􌀀𰇿𑀰𿬀𑀀𠈃𑀏􀌀𖿀𰈅𐁟􀟾􎿿􀀂𑁠𐛽𔿟򰄂𑼠񯷿𔀠񀄂𖿰񀀂􋁠񏬂𒿯􏳿􊀿򟨂𖾿󏯾􎀀񯸃𔀰𰐃𓾟󠇴𗀐𐏻𳃍􀈀𐿐𿷶𔾠򀘀𒾰񠟽􍁀񠗸𐾐𰌂𑀏򐃾􄿯򿻽𕁏򏼅􏿟򟜁𖁐𰋾𐾀󀋻􎿏񿻺􍾿󰃾􎾟󯼆𐀀񐏹􎾰𰧺𗾀𿳹𒾰𠄉􏂏󰔄􌁠񏸈𙀀𠃽􋿐񀐃􍀀𯻼𐀟򟸀𕾟򯃾􅀯󰤟􏽏򠛻􉀟󠬋𚼑𐐅𒀀񏏸𘾟􏔀𒂯刐𘀀񱈀𡻿󯣮𔄟񠃽𜀏𯴀𢀯񟘋𗿏刞􇃂𿬎𘾯󾤎􍂟󟬃􋺿󿯿𕼰򰏾𒀐󠀍􍄐𿰈𔻰񮰁𐁀󀜍􊂀🳵𒀀񰄂󟼿􏼃􎽐񯣿􌁏􏰀𐿯󠋹𔀟󀓽􎿀🸄𐾟󐃽𕾏􏧽𐿠𠟽𐀀𯷿􏁀񰀂􎾠򠀁𗀀🬁𐿠𯛿􏿐񯷾􏿠🸆𐿯􀃻𖿰🿺𗀠刅𐿿􀌁𕀰𯯽𓀟󀜂𓿟󏴇𑀠𰗾𓿐񐈀􍿯򠄀􌁏󟬉𓽟󠋼􏀀񿜃􊀐刃𐂐񐃼𕀰񯛻􇁏􀐆􍿟󐃻􆀟󟤀􏾰𠜅􎾞󠯹𘁟󀓸􃾀񏸈􌀏划􎾀񐋽𑽐𐟽𖀰流􉀰󏠇𓿰刋􎿰񟻾𖁠򠀅𐁟򠔄􎁐🟾􎿀񀐀𓀏󠔄𕿀刁􌿏󏷸𘁠𲃹󿾟񐤉􉁡񀨅􀃏󠏾𘀯󯯼􂁮󠈅𛾟󟨄𓀀򰐙󼽿򯧽􍀀𐨈􃽏𠓼𙿿򰰎􍀯󰃸􌆏񰼄𕾿𰔉𘀟𿯶󾃰󏬊􉁰򟤀􏄠򁇯𪁀񠋸􇀯𰃾􉁏򐫸𒾏򟏶𖀯򐏤󾾏󰜀􎃟󠀇􋻰񰠇𑾟򮬇𨂰񯯺󵄏򰛶􃀿󿫾𚁰򏓴􏸠󟷴𒿐🰀𖿟󎬄􆽏񠇵􋻟𠌀󴄯񯬂􆽯򐛠􁾐򀐌𒁀񐘉􈽰򁀂􊾐󰘈􍼡𐘃􊽀𠈊𚀀񐏹𜺯󎧲𚁐񱐉􌿿󿏽𓀎󀀅􏾿񐘃𗀯񀗰􍿟𰃾𒽁񐬂󽀠𠌇𗃐󡃱𔿏󡜋􅃯󯴐󷿏񟰁𓾮􀠇𘻿󐀕􋀁𞫾􅂿󏸐􅀐򠠃􂽯󰫽􀿾򯰀􆸠𿬊􉀠򠯼񁿰򐈂𚂀􁃮𗀠񀐀􄁞򿔎𙄡󐯺􎄏򠏯􎿐񐤌𞾐򯫾􊺏򿤉𐀰🴂𖃟󀇼􍂏󐀅𐾟񯸀𚀏򿧾􄿟󯛽􋀐򟈇􍀀󀜂𑂐🠃􋿀󰀃𓀟􏻼􍂿󟤀𑂐🷲􆾿񀋽𒾿󿰅􆁏򠏴𑀏󿷻􋁐򰃶􌿯񰼍􏀠𯰎𗿿򟷻󾁐򿷲􎿀𰀅𐿟򰠄🾏񡬇􍾀𰟾󾺟񯯽􉿿󱘂􊿟󟻴􏿀𰋻𓿟󏿹􅅿񐇹𢆒𠀈􊁑򰄑𔂎򠠋􃼿󿧣􌇀򏻦𓿞󰋺􏿏񠳱𡃰򐬆𓼿󀸁󿂁񐄏𘀿􏐃􅾿󁳼𜽏󀠎􍾝􁐆𤀿񎳪𞼏񯠆𜽠򿴊􍀏򯬁􊿁򐇶􌾿󀌃𖿰򐐃􉿟󟬁􎀿󟻾􎾏󯣾􉿟󯻺𒀟󏸁𑁰񏻺𔾿󰃻𞀯󟸇􏽿󿰂𑀏󀌅􌀐񰓾𚿠𯳸𒿿򠨂𒿯󏨀𕿰񿔃􍿀𰟻􇀀𯳼􌿰񿻼􀾟􀄀𔿟󰈁􋿰🰀􋃰𠔈􏀐🸆􇁞󿼂􍄐𿸀𓾿򰤀𙾯񿐅𓀀丽􇀯򯸂􋁠󟻽􍁿􀷿𑀐󀇻𛀟󯠑𔸀񏻱􍀟󠬃􉁏򟧼􎿰󟨂􋁀򀐆􌁏󎬋𕁠𠰇􋾑𿯻􌀠𰟻𒀰𐀂𘾏󐬂𖾿󿿪􋁐🴀􍁟󰀁􏾾򟰀𐁀🼉𕁰񏻸𕀐𰏽􋿐񐛳􍀯󏤇􍀐􏴂􎿿򰃾𐀰𠳵􀁰🬆𛁿󰄁𕾠򟼉􊀠𐐌􁁰񁇿􁾐𐃺􋾠󏫻􉀠𰏿𐀠񠇿𔀏򯨃􅀿创𓿐󐌄𚁐񯼌𓁯󿬃𒁠󟼉𕀏􏨂𕿿񏻾𥿐񏠇􏽀񐌇𑁯󯳺􉁟󠈃􆁠󀟼􌀯􀄀𘿀񏷽𒿰񿐌􍁿󿸃􋁐񀫿𕁠񿣵𓁰񀠀𒾠🔂𒽠󯷺𐽿󠇿𕁠񯤓𐿐񿳿􇀿󿸉𐀯򰤀􎿠񀨀𞾯󰌀􎿟򟠅𘽐򰌅𓀯󟫾􉾿򏸂􎼿󰯿𕀀񀇱𒀰򠀇􌁰򠌋𕀟򰄓𑁀𠀄𕾟􏿹𑾯󀀏􁿯򟛾􍀀񠨀𗿟󏷯𙿠𐛼𘿯󯬊􍾠񰠅𑾏󠸀􈿿󰣹􈀐󠜃􌾀𐄆𓿰🛸𔾠𐰅􌀰𰘏𒿐񠄃🿐🫿𗁟񰌅𕿰𿫹𐀯򿫽􈃰🿻𐽿󀠅􆼠򿿶􏽟󿗿􍁀񀘉􋽿󰜋𗄰򟻾𓿰󰓾𥾟󰓵􌀰񠌈𔾀򐯽󻂐񠓿􊀮򰟹𕁾󠔈𑂐🧽𓀁򠷾𐀿񏿶􊻰񯜂𩀯򐀆􌀐𿘆𒀰󀘁􉾿󟻻𕂟󰴅􊂏򏳴𛀀񟔁𔾰𠈊𒂐򠈃𝁰񿴃􈻀񠛻􎾯򯄂𫃀񯧼􂃀🬅𑃐񰌁𚁏󿗮𕹠󰠁𐀯񯓹􈂏򍻳􉿯􀗽𐁏򰔇􊀿𠌆􎿟󠜃􅾰𰣼􎿟򠘀𒿠𯯷󼿟􏨋𒿐񯤈􌂯񟰊𕁀򐯻􏿐𯓹􋀰񰟻􋁟􏘉𐾰񠗸􊀯󿔉􎽯򰌌𐃠𠗻􏂀񰓽􉾿򐀆𑁐𰇹𕂏󰯿􍿟󠀂􉿯𿻿􋃏򀀈􎼀򐤐𗿀􏜃𘂿򰣽𕿀񰫿􌿐󀌐𗻮󀋽󼿏򯷻𓄐񟜂𐀰🷼􇿞𐘆𒿠𰘂􉄀🤆𐁰񀏻𖀰񀇯𑀯񟬃𣁏󯸇􏄀򐘃􏿐𰛼𖾟󏷽𒀟󯻹􌂰񠐃􋾠񀓽􉀿񀗸𒁟󐓿𑁠𠏸􍀿󿴂𒿏󏸂𓁿󿰅􍁟󿯹􉿿󰣾𚿀񠗵􉁯󠇼𔁯򠀅􃾐񰗵𕾯󰄅􆿰񏫿􏂀𐃽􃀰򀀅𘀏򯛿𑁐𐀂𩀿󏠆𗁟􏻿􍿠𿼀𐿠񯬁􊿰񰈊􍁯󠈀􎿠񀧸􍾿򏔊𐀰񰘍𘀰𐤃􌀟򰌁𔀟򏬁􊾰🷺􌽟򰄈􉀀🻾𖿯򯴃𓀐𰀆􍿯񰟿𘀐񯷻􆾯󯯽􎀏󠌀𙁿󐌂𑿟󠈄􏁟󠧼𒿏󰋾𑀏󰐁𢿠񿳾𔾰񟔁𔀏򰤈􇾐򐌂𒿠𿛿𕀀񟘂􍃠񏫽􍀀𠈂􍽐񟛾𗀟􀈋𕀀򰟽􉁯󯴅𐿀𠄆𗿠񿣸􋀟󰳾􋀯󿐂𗿏󿴀𕀠𯰀􍀰񿸆𖂀🐇􋂐񠄆𓀯󿼀𓁿􀀀􎀯󰔀𕁿󀘆𗽀𿨍𓀏󐋽􏃯󰏼𙀯󠇸𒿯󐌀𔀿򰗻𐁀𐀇􅂀񯴀􏁞􀳾𖁐򟫾􎀐򐘃𐀰񐀂𕁀🰃􉾀𰏼􃁏󐄁𑿏򯬍𗾐񀣽􋀿󟷹𖾠񀣾𙿠񐏾𒀰򟼃𐾯򐃻􆀏򐘃􋁟󰀇𒾀𐃼􍽠񏼀𓃁񏬂𓿠񀣴𕁏󐄃􉀰򑧽𕾰񟫿􎁏󀷸􎿡𐏹𗁰𰋽𒾯󏏠𒁏刜𗁠🛽𚁀🯿𞁟򠋸𔃀򀛽𞾀򿻹􊁠𯿵􆀠𿟺􉂐񐣽𐁐򟘄􇀰𠃰𜾰񀏹𖁏􏘂􊼯󟀁𒁐󟤂𒿿󏌆𒾎􀈅𒿠𐏾𐀟򰟾􍀱󐣶𐻯󑀁𚿟󿫹􃁐🳸𖀏𐗿􏂟򠀋𛿞󁀂􉀠񯯴􎂀󎻸🼀𐃼𕽏򏃽𡿠𐟳􈁠򡇾𝀠񏏱𔁠󯛧𛿏🸉𬀀𿼅􆀏󱗿𕾿񿬔􍅿򏣷𡼟򠀄𤽀񱓸􍾀񠄁􆃟󱇹􌂀񯻽󻾏󯯷𞾟􀠌𣀿󿴃𔼰򠠍􄾿򐷽􉾀🰅𒀠򏔂􀽀🳳𔾏󿴎𚿱򐔈𕂰𼼁󳅯󠛶󼅐𰔂𣿟󮳰􏾀򰬁𒼿󞨀􎿿򿷽𗽀񠜀􋂏󐐁􋄐󐓦􎽯󠠄􏾀񿬒𗼱򎳽􃁀󐄃󫂿򿔀􎀀򿌐𔿏󟓬𙿰񟬅􆀰򏴂􄾀󀌅𜃠􎬂􍀠󑈀􏀠򐧷􅂀񠇱𔽠񀤊𒿟󠋥􎽿񟼂􊽾򠗹𔁀𐷿𒂏󰠂􋻠񀣽􊀟򠘁􎿠񐰏󽼰񐈂𐈐𠐁𧾰𿻾󿿰流􈃏󠧮𑿱𠠇􎁀񐬑𑀀񏨃󴀰򐃾𓀟󿷽􆿐񀯽𒀿􏻼􋀰񠄀𗁐񐈃𔾰񀋾𐀰򀗽􌀠񏔄𒁰𯛻𐽿􀐆􊀰񠄃􍀀񀓺􎀰񏠁𐂠񯨁𖽐𐀄𒁯󰄀𓂰󏤉𓀀𰜀𒁀񟸀𑀏􀼃􏀠🷾𓿰🷺􏀠񀗱𓿟􀘆𓾿󠌆𡿿򠏰𐿠𠐅􏼿򟤃𙂿򿨁𐁀𰳹𖀏󠠄􅁠𐏻𑽟􀘁􉽠򟛸𒁟񠀟𐀠􏻸𐾏󟸃𘂀񐀃􊃏򀈀􈼀𰛼􏅏🧲􏼐񀬁󿀐𠋾􇿀𯸁􍿰🸂𗻰𿬈𓁀󰳽𘀯󠫸􏁐񯜍𜁟󠇺􎾠𰀃𓁐򀈂𐁯󠓿𘀠𰀇𑁿򠏾𗾯󰌀𑀡񐗽𐿿󐏿􃿿󿨄𓁐流𗿰𐈂𗀿񠿼𐀟􀫾􏿰򯬁𐿰🨈𚾀򀀅𒿠𐏶𙀿򀌈𔀠񿻹𐿯򐗿􍽠𐃱𒁏󟧽𐿰𐀄􎾰񏸁􏿠񠠊􏁠𠄆􇀟󏔀𔾏񠯸𖁐񀜀𑁏񀗽􍀯􀰋􃾿򟳰􃁐򟛽󺾰񐟾𕃿󠃸􃿯񿯿􌀏򟘄􋼠𰗸􆽀🫹𕁐񀟾𝁐𠣳􋾰𯟰𕿏󀫿𕼟󯴌𑾰𑋺𞾑𐄄𑾾󀔇𕀐𿫦𒽠򀓹􍼯򰌂􉀠𿼇􆀿򠏸𐿟󠌀𘀠󐈅𑀿󠌀𗿐𯇺𔂠񏇾􎀀󐈂𛀯󿯹𕽟󰇽𒀠񿷬𘀟󐃽􏁐𯄑𕾰򀀌􎿟򀃵𓁀𐇽𥾠𠓼𓽰𐈃𑃐񀤀𓀯􏴅􍿠񯬄𓿐𿰂􉽿󯗹𘀐񀌅􏿐𐠀𐿰𠳻􍀠򯌃𛀠򿿳𛿯񏫾󽂠𯸑𚿯򯤀󻀀򐈄𑀏󏣽􇀏򐫻􉽱񟼀𓀱񰀃𙽰񑀄𠺠񯟶𔾾󀀆􊁰򿷿􎂯򀨁𓁯񱀆􊁏򯣼􅾿񾛼𓀰򾼄𠂏󰄑􄂟򀘇𔂏󾗼􍿟󟛹󽿿򰨂􌿏񏣶𕁐󟬃𛽐񰗻􏀿񟷹𕂟򀴄𙀠񟀈􋿠񿷸􋀰󐔅􎀀񏻯􎾰🧽􂿟󯛾𐁟󰀅􀁏󀀐𙿠𠟶􊂟󠯽𗾐񿯼󿿐񿯼𒅀𰀉􊿀刈𓿰󀌀􆿟󯻷􎁏􏻷􋂯󯳽𕁠𰋻􋀠򀜁𒀯󿴈𕿿􀐋􎀏􀣵𑿰򑀄􅾏򟯺􎂠񏴉𪿿򟻽􈿟򯷾􎾏򐏸􎃰𿼆􎁰򀘀􄿯󰄂𒂰𐘔𔁎󯻾𞀐򟣾𑂀𰃸𑁰񏘌𠀠򏐋󻃐􀨆􎂿􏗰𛾰𿛹𐁀𰀀🀏񰓽𕄀𐼇𔿰𐏾􇿠򠀃􎀏򟠂𑁰򐧣𐿐𯯮󻾠񰓹𒀐𐨅􎀰𯏺𐿐񏻷􉾟󏜀􅾠𐄀𒿐󯳼􌺠񀫷𑿯󱓧􋁀񰟾𘂯󿷶􏂐𰠍􆿠򀤄𐀠𯌂􋀯󯸈𓀏󞓵􈿯󱀂􎽠𠀃𔾿𰠅􍂿򏳧􏿀񀌅􊀏𯗻𒂯𯷼𛀰𿘀𞂏󏻸𔀀𠌂𐿯󯼇󺁏󰠄􉿯򿫼𓀟󐌀𒽁񀄈𜿯󰄉𐾿񯯶𒽟创􏂏򀐆𖀐𿰅􋁿󠘊刟𰧵𒀰🜈􍾏󟤂𔿠򏸄􎿐𾼁𐿰𡏵􊿿󿘂𘀿󯸆𑼰🨅𒾿󰓼􎀯򿼅􊁀𿠁𐀀🄂􌀀񀃺􅾠𐛾𓿐񏴇􉿐𯸄􉀯􀐀𔾠𰈂𑿿󰈂𙁰񠌇􎂯򰋴􌿯󰔅𒿏򐀀𐿐🸁􌼰򐗽𗀿󏴀􋀟󀐄􍾿󟴇􏀿󠄂𒀐񯼆𔿿󠜁𒁠𿣽􎿰𰌀􈿐頩𕽯󀀃􋀯󿴁􍁰񐏹􍁿񰘃𔿀𰧬𖾏򯼉􊁀񟼌𐀠񠸀𒁏󏯽𒿐󰜈𐾐𰓾􏁿󯯴􎽿󠀆𠿿􏧶𑂀񏿽􎿏򐻽󿀐񏰀􉁏򯼉𕾐𐈁𔁯󯄉􍽯񟣸􏾠𿋾􇾐񐜆􍾑🰆𗂀🬃𑺯򐣽􌿿􎳺􀿠򀟸𒿯􁈅𝿰򐛱");
static const Tensor<128,96> layer1(U"󽫧󓰲󮩳󛎢򡏎񔛹񍒿򄲽򊸦󛶶򂣻󢠈󪏃󝽕񍃊񁴾񫃂񛷗􍂋󫍬󒯆򥆏񍱟󙜽򒒉󛰍񘆋󡋀󱏃􄹸󍴱񘈽󮼫񳴇󥱓󥊱𙏔񔜊񋕌􀊽𛘹𻶣󧨃󂮌𬏬􋇙󍄍𒔽򯽱񳷘񽅻󨇹򼯖򆄂󍊍񶈽󻞑񣴝񛥛󗽅򱏄򥰩񎦰󺠽󒭕񓱻𛿳󡰚𸏑񄛼󌭲򯎼𹿐𫮲󷔃󣂺򳯄򾖓󍱺󊬽񊡛򣶞򩴛󚖣𽏑𰐇񎭡󭀼󋛎򳷲𼯳󧗾򢏕򡙼񌀅􁸽񃖰񋸓󫔓󪘝󴯌񐪝񍲂󊄽񓗳𫶦򬶛󪠬󵯚򩕠󋗣󯂽񚍂񃸈󀇻󘴏󻯟󸠒󍣺󚔽󫰸󻮅𱃓󱷞󔏒򀮀񌚟򉦽񩯛񓷋񆗃󨚳󷯝𧧪񌧎񀦽󋕳𻵏񀪣󥵭򜏪񆲄󍶈󇞽񉯩񛲏𲐫󯗌򚏌𯺚񍻩񥘾𖗰󃸓󩘳󚑦𬏊󕼥񌭧񀈼𢔞𳯺񊑓󛛦𭏌򤸖񌶑𛄻񯋋񣬡񺠓󐡁𯎼󀘷񋳍񢬼񾫿󣮘􃴣󅶉𔏂򯗚񋸋򐐼𕤑񳲎򿀓󒡶񵏊󪸌񌏏񡤼󐴏󃮋𗽃󋪆𣏅𛉽񋁾򏔻񲫱񓲌𬋃󕍇󬎸񤜗񌉻𪈻򝤵񃳔𲟣󎏔𔏂𻻿񋈝󉈻񆗌򣭲򇀃󔗁򕎻򗕦񌉡򒤼󪼛򃮽𨴃󍙦󄎲񌫬񋶶񭠻񈷚𳭄󣯣󓗻𜏅򀼿񌊐񙄼󮙍𳮩𶈳󛙟󱎿򭛝񋸱𼄻󞉿󓯸󲠓󑃈񽎷󘆬񋮓񙌻򞫼󓯆򦟣󏂧򙏆󶀾񌴡񁀼󻲃􃭆񖣃󋱈󜎻򿸣񋶺𓴼􈊞󓯲􎆣󀉌󌎽񆳎񋳨󠈼󐌑𳳐򦢃󇶞󃎲򨠱񌒭񖬼󋓰󓲧񟉃󑄽𡏂󫎰񋲵󟜻𿴡򃱇񖽓󍓞𖏉󿃗񋟿𤜼񩒸𓭙󛢳󏋾𓀐񏫽𘁯򯠖􌾿񠣷𲀎򭔀󡀠񱠎𭀿񀗹𒼯󯗢􊇱򰔘􇀁򠓱􅻏򍀑𚁏󟜉􃸭󰴀􍼰󐇾󼻀񢏿􁀐󠇿􂼠𰣷𓀿򰜉󽂐𿳸𨀿򮐄􃿍񐬉󵾍񏴅𑸠򰧳󩂟򠀅􂃟𯬄􁳰𱬉􍿞󟳜𧹁򱼂𔂽󜼱󱿟􍸈􈂟𬿿󳃿򠀉󮀮􀳯􃻝𡤮󹃀󿇗􃁰𱸜𡽎󡃸󫿟􏠐󠁰񟠟􈿟𰄌𖽾󁨓𖂯𿜄𐁿򰏵𗿰񎣸􌻠򎓴􄃿󐰅􏄯󯘇􋽯󀔘􌂰򯌗􏀏𰈅􈃏󠜋𐁰򿯸󴿠񰋡􏁟🴁󮼠𰌂􅷠󟻨􊿟𱔔𘀠񟔐𐼰񠜁󷇞񢧧𾄭𰰉󠼱󭷽𔅮󿰦󵺁񏿶􀃡񰣥𨅀򱟱𓂒񯔎𩸝𿓯󸽮􏓷𕿰񮣶𭼽񾗺󻾟򁗢􋀮󯼏􃴾􏃺𚹡񁸌𩄠񒀗􁆁󀯶󽂯󭨜𝽟󟧻𧻰𾌅􄿐񰗾𑄏󠈉𚀞񯐂􂹯񑤛𙿑񿣽󴻞񿋹𦆿󀜢󬽀򍛷􃿏😕𰽜􀼐𨴟🛣𝺟🨗􀿎򯄏􂂏󿄊󹂐󏿼􍀯񎬚􃀒񟿻𘾾񟿳𩀿񠇟󲸐󁐄𖻯򯨄🂮󟬓𠼰𠗾𕵐񱷿𒼁񀀆􍄯𮀰􉃏𰛼𜀠󱈇𚿐🳵𞾯󏈆􄁁񏷰󬁀𱨐𛁾󠛾􃿯󏬏􍺰󰈀􎂁𰘀􍂱񿇿𝁿󑣽􌼠񟴅𔾠🜏􉂰򠿡𒿞򏘃􏀰򟘡𔂞󰋺􂂰򐣾󶿰򀬃􁁠𡄀𝀐󠟽🼯𯻲𙸯󏠉𘆟🠏􈁐𐏶󹾟󿜁􊅠񏰆􋀯򑃶􋾰􏿷􎂯򠐃􁸱񟀈􌼐򰋾􃁏򾿴𜃏󰘎􀾠򏧮󹀯󰳾􍄎󯼎𜂿򟘃𕁰񠗰𕾱𰟨𔾂񯴕􅁠򯷧𒼭󯀆𓃿󡀅𗿐򐋸􀀯󐄁􎼿󠏼𡽀򡸌􋾿򒃫􄂟򍼗􊴟󡼋􎺞򏘊􈄀󰜏𜀰񞫰􃆐򐨛􌼲񿇿𩻾򯛫𔾱🫿𝽞􀏼􈼰𐟳𪻠򐴌𜃏򟷿􎾿󿣶🺑񍼂𙃟񰣿𚂁񏧿󸼯񾄏𢀠񏠑􌽯󏇐𕁐󀈍𜂏񟻹􊂁񯸏󣾟󯤅󶁰󠋻𓂐𱗸𞂰𯀏􇿏󠠈􍀰𐗫󴀟󡓸🄮񐓢􅸁񏧔􀁁𐇧􎁀񠃴𐃰􏼄𘸐񎘁𔾟񟷻𘃠񰐃􀀠𰏧󢼁𱀂𖽯󏨅􂀰󀏸𦾯󟠊􍻐𒃱𓀀񿨑𓀑򯨂𛀐񏯷􌁐𿔏􅀎񮬌􋃰񮸀𚂟󱇮􉂐󿟼󾂿𰃶𑾿񠐎􋻰򀫭𔂠󠃳􄂟𡈎􊀞񏌌󷾐𐯞🅑󀧴􋾞𱿼𓽯񐌟𓁏󿨄𣾰񍀜𵂍񱸃􋀿󢈃𚾟𭠃󤆾󯷾𐃑🛹􊿏򰴏󲂰󠿡󼄿􎧲􊷯󡷮󺿟󝰔󸺠𯈈𔵾􀇪𔀀鬒𑷀򰔃𨿍򀌆𐾏򼼂􆁮򀋳􅽯󏓼󾻯󾧛𓿀򯰍🀟􁀂𔁐򮿮􏂠񠘎𔿒񀨔󹁐򏯬󽀀𡳻󬃑򮿸𗹰񮻻󺽰🸀𘅠񯌖𚁠񿴅𛻰񿰏󿹱񏰀􅼮󿏷𔀠🰁𝄐򱤖𗾯򐔓𚹯𯈓𕿀򠈂𙁰񐧴𛿯񐔇􉃟񀋻󲁮􁳰􆾏򮳿🀱񑠅􆂀񰐉􊀯􎘃􇽏񟗿􁾐񠘃􂂏򠛪􋀠𠈃𖿰𿧨󺾱𱔋𚽟𰀈􈿯󀀇𝁰𰳷𕁀񰫸𔀰󝧺􉾀𰣹􌿐𰣸􍁰򰳺􊿐񁔜𑃿񐰕􏂏󯻑􈁡񀘁􈿡򡋪𗁿󰀊􉼠𰬄𗁮򿻰􆂿񿇹𜀟󀷷𖺐򰏰𙼯􀀊𕃞󀬏󿼀򿘅􉽯󎷫𐃟򟀈􅁑򏴈𦼯󿸃𛀰𠏺𓿎򟷴𨃡򑄅𒂎𱀊𣾯򯨃𔂠񯿻􉽯𠘆𗽐󀼆𗀟񏌃􎃮򿄄𔾐󐤅􀅁򰃮𕁑𿄇𕀐򯘐𖃮񟐈𐿐𿨄􋃿񏳵􎾰񠣵𡆍􀋺𒂟𱈃􊷿񠘊𮃏󰏤􌿮򎴮􀃾󱗵󿺐񿬝󱽰򰘌𓂱󁌕󻂿𠰏󿆟񰀄𞀟󐜀􈁏򎨟󬻞񐟰𱃁򀀏󪻿񍼉𘀿🇽𘂱𿃠􎁠󁃺􍁁򲳧􂃐𽔢𨷀󡤉𖀀󿿝𑾿󡈂󩷿򀗴􋀐𿣛󵻀𐴆𭂱򏈋􄀐򠐆􎀏󍯸𕀟񠟫􆿏񎛱􆼏󮈑􇀿󀫸􎾞񰗮𚀐󏼃𖾏򀃲􉁟󿤁𢿐񿳻󺿎񰸅󾀯򠜏𡿟񯼈𔀏󟳽𐁎󯠃𕺐󐣰𘄲𿠃𘿰󀔒𘿐򀗷𥀯󯷼𖀑񰌆󾂠𾠍𕼯󯯾􍃰񿃰󾇟𱃽𥀀󮴏𑽠𐏣𝺠󾘊𛀁𾄞􅽰𡏰􋺟񎣶􉁠􀗥􁿮𿫯􀀲򀧸𔁭󏬙􎀿򀄈𓃀🋰𝽀񿜈􌹑򏼅𝻀򟷻󾾯򀗳􀀏񀿨󹁿򐜈𓼯󀇴􁷏񀛿𓄀󮠐𐁟󰟳𙿐񁇸􌅐򠓾𑼍򯿸𤻑󏿤𧼀󎫻𒺮򁏷𰂀󭔂𞿰񠴒𱿰򞟺𔻞񰀌􊽐񏴂𘺯􀃽🁰񀧸󵁰񰌌􎼀󟬌􋄟󰴆𞹿🸉􏁰򏼊𘾐򿤄𢀯𐠋𐺠󾨄􎂟􏐎󼂿􁴃𢼿򿳶𕽟򟌋󿶀󀌋􉾠𐬇􈿠󰀂􊇾󁔍𤂀񮔁󦾰򡫻􉁐򰈐𒂿𰐌󯹾񱫺𒿯񠇸󺄍󱟲􌊰񱼄𡿮򮏦󵻯󠐡􎷰񎔯􉀮򟴛󾼿🠇𐁯󱧐󿿟񐣶󾻁򿓽󲃎򯨎􁾠񯷻𗀠򰳺󭼰󞴌𯁯󐯝𖁎𰓹𒼭󍬊􍺐񯗮􇿀񠨚􄿀𱧯􉺟󠧨􂄟񟷹􍁎󿐀𐳲🜅𗀰񐿹𨻡𠷸􋀰󁈈󾽠𿟾􉁟🣽𱷀𯈓􀼯󿼈󺂑񁌋𭾒𰼀󾽯󐃼𞀯򝷮𪺠󍰅𗀮񟣮􈁁𠤁󠽠񏿺𘼱򐃾𭄞󱄔󼄮􎗹𚁐񢐟􌽏􍿥𐀟刞􆂠񱛳𹻰𠋿􅾟򠛸󼄁򰀀􎅁𑃏􈽐򯯿𤻠񿄣􈄁𯘐􆻐񠬜􂃏󜿻􏀟󰌋󹿐񐠌􎃀𿼀𖷀񯸃􂃏񎠉𐼿򯠍𗀀🸘􌄁󠏴􏾏󀯱􂃯􀔗𯃯󠨌􆂁򮤃󸽠񍷼􎿠񡀄󯃀􏔂􎹯󠣺𐻟𡔃􃼠𠷺󷂑𞛱󲂀񐨗󿁏񟃽𘂮􎈉􎃟󐣬󽻮󰗧󼂰򠘒𛹀񀿷𘾮󏨁􈀀𐼆🃎󿏺🀟򁄅􍿯󱏰𐷯򮻭􃀏򝠕􇾐🈊𣼀񿻳𣀀򑣧𠿟󿷾􍁠􏔃𕁝󠛨􆃀򌿬𐿰𰫴𗽰󀠉󾼏󮯴􌀿򐧷􂃏񯯿󪄟񐣸􍾀𰐍𣼠󏃳𖵾񯌋􂁏򿟺𡾾󿟲𓃏򯣹𠇿򿧾𝃟򏴇𒂯󀬍􈃮򯼂􄀰񟐍𔂿𿀂𠾿𰟺􅿐𐤆󻁏􏨃𕼮󠷱𓅠򏬊􎽟񰋸𕀀􏴀󳁀󠀂𞼰񐼎􃃁󾔑􆄟򿗾􊀟󱋾􆺀𿤇𒄁񯟾𞁏󀄇🿠󀼉􊃐񿜅󿻀󀀍𞻰󯇺􁃀򐸄􅾀񯰀𚽰🴐𮾠󐈏􃿯􀗶𓽀򯻽􄅟񰯵🽰򐨍𕀎􏜔𙼐𱗦𨾎󟸇􏃐򏤆􉼾𡌅􍾿򯷧􉀟򎷽􏁠򀄊𐀀𱬛𐾡𰋻𴀿񯰂󭽀򡛰􋅎򏴈𣷱񑐑􆹁𿷏𯿏򐳴􀃠򲔕𔽯򯬙󠂎󀄊𦀱󐟨𣸯􏳝𚾁񮼆􇼱񏔓𞄞󮨂𜷠󲘙􎀯򀃱𗁎򱐫󮂾񝃸􈾰􀘉􃁯񐴀􃻠𰏸􎀠󟸁􈿏󠬉𖁞򐓻􌹠🴐􆽰򠃹𛾰񀌋􈿑򟼄𕀠𿰄􌁿𠛸🻰󀷶􌺠𯔎􎂟𰳭􊂿񟻾𔾐丸􍀐𠫺􍂰𰄂𓄏󠜕𓼰󏀄􊻐񎳿􀂟󯈂𚁯􀰈􈀑𾿷𣻁󞯺􊁯𲃺𛅀󯯷𜁞􀨁􎾯󰇨𘺀󯀈𒿟󾀎􉁀񏓳􎁎󰧴󰂠񀀄󴃯𯬈𕸿򏐋🁟󰻧󲿮񀨌􏀀𰰓􃀑󿣺𔿐󡇪𐿰񏀀󾂰󡸈􇾱🗴􍺏񟗷𓂞󠜍𞽟󐛥𠾐򐈂𖿯񯿬󥿱󟬊𚼎󽃻󴆞򾄁𪄀󟰈􎽐󟇴𐂱񠀕𞀯􀯴􆃿񡇳􇁰𠐐𗻾󰜊𕾰𱀎􄀐񠈎𣵯󯟹􄽐𞧿􅃠򟄌􊀡𮟿𘸽󐟸𕃠𐄃𐈟󡃾󾄟򠃵𖁰񀧽𝻰򍋰􍾁񯌊𒿏򯧸􂁏򯘙􂾀񂔋𘿿񏴍𘻿򏼗􌀟񠟿󣅿򏤘􇻾񏠄𘅏񀀊𩀏󯋧􆀿򠷴𙄯򰃴􏃠𽬕󽺐󀐎𐾡򰸈𓽿򏏱􊇰􀈃𗅞󏃠𩁟󮃭􉾿򭸉𝁟򱌚𩁁𐈇􂂯򾫺􎂿󞫶􂁿󀌈􎄟󯛧󽿿򰤂􆀠􏓹𖂾񰷓􍀁񎸑􂂐񀛷𖽀񯬀􅄟򀐁􇁠񯿶􊹱򑋿𜺐򮬀𐀏󮸅𒁰񀋧􁂐𠔣𘀠򞼊𚽮񰫮𨁾򾄕𕀀񰛹𑁏󮗿𣿁򠯼􊄟𰷰󿿯𠤄𘾮󰃱󵆐񀴓𪂠񿈀𒌟󀈋􎽐򯬃􌼯򐋝􊿎󑯭􅼮񞯢􍀾񰣳󲂰󿣴𣺐񝷨󷁯򠬅𗁑򟼋𑁰񿬁𰺍򮰊󿿡𰟺𕽑𠷦𑁰󠫸􋀿󠔇𚂀󮟶􍶁򎌑􂽐󮿱𠹐𰛻􃽰񏿹𕁑𯷹𑺾򠟽𙿑󰜔󾺿񠼆󻂀󀃫𕀁🠐􏃀񿤈􇃀򟻜𔁐򐛶𡿐񀬆􎾐񽓷􍆟񿗹󹀿񠛴𔽢𠓠􎿾򯗷󷂰𢗽𝀠򏘍􉀿𿘃􍂠𯀤𰷿󯀊𤂀𠌈𸿠𠀒𘷏񿳵𨀱殻􍼞񀨇󦁀𞨇𔾠𐓷􇺯𯼊󶀯􁜌𞹐􀇢𒸀򏧺󾾠𡟐𛃌􏟻􋺐񮰕􍽀򱋜𧻯󮀏󺂏􀔆􃾏󱈂󾅠񟐎􎼾𰧰𧀰􏨅󸄏񯴂𛽠𠐖󲂏𰈉󰃡𽼑𙁀򭔃𠀞򐤋󟅏򎴄􍿏𯫲󽻏󠣲􆄯󀔎􀂏󿌏􃀑򯏷􊄁󯤈𠁞𮰙𛿯񟰂􂁠򀳭􊁰󯋽󽽯󰜌𑾡󿬃𦽏󎳾􎾿򍴀𕃐𿗽𗾑񠀂𛽐𐰁􊀏󁘃𥆟󐻨􅳿󟻲𔀿𯷺􏻐򰇩􎿢񠤎􎿝􎻮𗴂򠯯𒂡󱸂𱇏󮐡􀁿򟈋𕁑򀤓􊻏󰴁󱀱𐃩𘃱𡻖􂿱񡃢𮿐􁄒𧿰󁀆🾟򌼀𘄟򟯼󼃂𿟫𛀰򏴔𛻢𐨌􎹿򿷸􂽐󿳴󿾰񞼋􎉿򰷾𗀰񮈂𐇯񁘖𢼐񟰉􋼁񀘊𙀐𰴀𱿀򑐑󨾎򁘙𖿐񀌈󹁿򀔂󻼯𰰘􌾟𐘀󾁡񯨓􊁰񐜂🆠񀓶􄂀򭳲󼂀𿿮􊾯󿳭𔂀𿸔𑅰𞿢󶼰𰬆􍂏򟛣􏿐򞘈󴼑񟛷𭽿󯰀𑸐򎯿􆻿󡧨􍂎񀷷𤿮󁟳𣀟񐼉𡄏򡇿􅂀𠴒𪵰󟿵𑸀󯯹􇀟𯻼􊂠񰗠󲁟󠐉𙀰󀄈𗾐񀯷𦷰𮤀􈾰򑔁𛃐󿳮𑿏񟀅𚂾񐌆􉀰񰔈𡃯󏰀􏄯򿜂􂁡𑋭􄀐𞸀𕻀𐨌􁿐񟻻𨀟򑈄🀐򁠄􎹞񀬔󡹎􀟽𐃰񠰑󧂞󰏸𐁎󀔃􄂏򏴎𦉁𿟠􄼐򟼈􉾿𝜕󿄯򠄂󩽟󭜇󥁀𡓸􍀏󠯿􀸟񰜇𯷎򠗞𑂏򒃨𦂿򒇑󡻢𯰅󮽰🄡􌂏􏜅􊵐򰨋𓽐󐋪􅁠𰏾𒁠刑𒿐񯔅􆁏񏛿𚂐򡯳󼂐𐃵𘃟񏫻𔀀𠄄𔺐򀟻𒃿򠣷􉀯󰯤􆂞񾠉𗽐򰌆􉁰򠇺𒾁򯷺𐽏򟬁𖀟󏛩🄟󽏑􅂍򐏼𲃟𡄧􊿼􀧭𢁀𞻧𗿡򀴅𙁿🬩􌆢񰟨𪊾🜃󼀞򀧹󥃞񟌍􀿏򟣱􌼎􏿢𛀡𽧱𒵿񟳝𚻡񞻶𱻞򿧰󾀮𐣽𗃏󞟲𛄀𞐏𗽐񝐊𒀰􀌍𝂏󏯷􋁑񀔞𻃟򿣒􏁏񞧰𜅐򐐈􎾐򰿳󼿏󐫿𓾠𐀅󮽐񞰎󽆯򠋺􍂡􁿷􎁰񯘄𒂑􀯿􍀯򯏨􉿰🷶𛅐𿯮󰅯𯷿􄼰򐟴􉺿񰗽􄁐󞫺󽃯󠣡􌀮􀻺􎾐򏜁𗀏󀬣𕿞󀌏𐼿򐃐󿾿𿈎𓼯񟯸𕾑𮿺󴁾󟧽󽾰󟃹𝃏𱃩􈿏󏿻􃿏􏗹𖁁𐠋𞽿򱈀󱿡𰫶𤶟󾼂𣾟󯠏𖃠󠃬􇃎󠛮𐀾򐛕󽾐𯫻󭼰񐛤𘾟󿗻􊃀𐋼𖀐򟫽𗂟񐜃􋹐󿛼𓹏񞫟􈄰󮜒􉿐񮔋􎿽𱃽𙺐񮳾􋂿򎧴𔁏򞨆􎹿񟬀𞽀🨇􎀾󟴉𖂀񟬋𐿿𠨌𚁁𿟲𗂀񰫯𓽐򾣺𐄎񟻲𘀠񐐌􉅞򾻯󽂀򿷪􀁮󰨍󴿀񜼁𓿐񀯺􉼐񡓫􇀟񯟾𞁏񿋼󽿰񞧼􃀞񎧲𚾿񾤀􄆠񀫶𖸎𞫵𐾐􏌅􋸏𐐄􂼾򠄃􊄀񁏿𕿰🴂󸃯𯰐􆹁񡔆𘻰񯐅𚻱򑻵􇼐񀧰𧿐񿋹􍽐󟤝􈿏򀏳𧂀񟣱􄼠񀜈󻂰񀃩𤿐􀬎􋽎𿣿􅼿󠌘􁁰򐋴􆁠򿠌𡾡񁓾􇂿񯷲􍿟󠣮􏀐𱛸􆿠񟤤𐆟񏗷􈺟򰏢𛂝󰟶󯂏򯜍𒾏񰗷𗀰󀠆𗃰󟻼􌼯󐛬𐻱𐏭󺾟󠟴􍽐򟼀𗂠𐏸􉽯􎻸􄽯󎿳𚿠🴊𒾀􁐌􍿟򠈆𐿿񠌐􆃡𠃿􃁿򯠆󲀎񏜎􆃏򟨈𝾟񡐀􄁀𯻿𙻀󯳽𒿰󰳹󻂱񿴅􄼯􏜆𕾰񠏼𬿐򐗴𑀯󑔄𐄟򯣨󬀰򏨉􊿰𐈒𭁰򀀆󾽎󿈁𔂀򞜋𠾀񟔅𛼮𰤅􎿾򟃷𗻐򐣩𢿝󠈒𫄯򯻲􋾏𾤏󭀿󠐖􌀀𰸓􃶐񠴃󯵽𰯾𪿠񀳻􁁡򠧽𛼐󱋨𦺞󠇷􍀯󡋵𝼐󟀎𒁯򰋸􋀀򟼐𭿱񿧨􀸐𞠗􄁱򭃾󺁑򟏩󵃭󿌂􍄽򯯻󨾠򡰗𫁝򠴇󪿠𾰅𗿟򠳶􌽝󝸐𙽟򰄂􋁐񰐒󾀯򑋱𚽿񀃻􌆐񮨋󼾏񰏒𞾾񿠚𗁯􏄆𚂞􀃩􌾿󏄃􏃠򠌁󱃀񟤄􊼀𿴃𖵡񿗷𤿮􁗟󸿑򏰋󾺠񠬗𗀿񡤊𗁎󭐊􌽡򏗽𐿠򀴋􎁯🷽𕁀񰳶󾀑򟨌𕿯󏻿𙾰񐏻𗂰𐰈􆽀󿘐𐀀𐔋𖄟򟿪􇸁򿻕􊺯󰛶𨀏𐫩𐀰𐔅𚼏󾳷𑽠🻾􍈰򠋻󺆯񐯫𑾿𰛯􇅯󑄊󼸠񏟾𩹠򟸇𜃏󎛸𞾐󐀒󰂁𠟸􎿒𿻥􍀎𿨑𕀞󏧖𭿀񟛿𛼰򟄃􉀰򍀟𕄠󟠂󣾞񯣮𜿎𯓣󴀏񟀃𑂰򰌊􇾮􏫿𖶐𿬌𡃟􀃰𓁿󐣿𦻞񐠌􆁿􀏶𓄟򐄃󹂏󾃲𓀏𿤂𙂯󿏴𑁯􀰈𤹿򏫩􍾀񱣪🼰򐫿𜿿񠛷𒁰󐳷𒁠񠜊𗿏󁨒􎄎򎜎󽾏򰔂𒻿򑇭𞀰򏻹𒾿𠇾𐀿港􅂯󾋶􁷟򑈎􃽏񀀏𑂰񟼐𔂀򀃹𒅯򐳱𘃿𐠖􀺏󠷫󽿐𐫲󺽿󠏴𜀐񯿸􎽯􀏺󾀟󏸂􉾰򀀃𣀰􀘌􄾀𐟭􋀟𡗽𗹀񏫡𖾎󏏫𛃾􏈄𚹀􏔚𨁿񿨌𝂀񿼛􅾏􀄄􃽰🫩􄁿򑏿𒽠𞯼𖄿򠸆󻆟򿟼􍀀񰴇􅼏𰫸󺾐𐘆󳅯񏬂󼀠񮟸􌅠򯔁𘂟񰬔🁐򯼋􎻠񠏷𜹯󠀂𦾢🧷󭽏𲏥􈀀󟐋󼿠𐠁󼼞𿳡𜂀𠀂󭁐񟳻𐹠󀣬􎁱񐇭󽺠󰃨𒿡񿼍𙁿񟸃󹂮󐄁􈽠񠓱􊄀򀗵󟽏򐧱𘁿𠫽􊿏򟤂󼃰򿸅𤾐🼉􂁯񿼈􋽠򱇵𝾀򐐆􊀞󐋨􃂿񟷷􋅟󱫾􎁠񯰆󽾀񠸖𑾐񁔞𦃐𰋰􍂞𯷤󿀡񰤚􃁀򿼌𑀐𰼃󫿠􏴑𝀎􂈂􉷑𽃮􊀭񿯞􅄯󯸑𚁠񯐌🾐󿫸𞿀򡳸󢽮󰿵􍃏󯔃􄾿󎸎􇽎􏓩􍽏򁀖󴽎󀜎𘽏񰘇􍆀򟴃𡂁􎴆𖾟񠄑𔃎𠧰𓶀򞿽𒽏󠸂𒿯񎠊𕿱񠃴􅂯򠔀𩂎󟿶𙾠񯷺𬁯􎼔𓼁񐧽􈾏񏼃𚁯🏻󵽐񿏻𐃀񝓴𙁟񐬉𛁾􀓼𓿱𯫰􄸀􏧺𒂟󟌐􋴐󝌈󰼽񾴇󯅽􏜇􏽠򿟷󼼰𮤅􌷐𰌚󷻏񾳷􎀎񐌍𗃀󠛷𹀀񟿼𐾐򰟿󿿢𒃔𢺐򏧽􃼿򍬄𰹰򰌇􇉏򟿺𖀀򰘉𘾯󯋹𑅐𞃷𖹟򯻶􋃀򎿻󻺭󐐀𤾰򰀀􅼰񀴀􏿠񡃵𧀎􏷲􅾾򰈄󺆟󯀆𚈰񰠐𐄾󯓴𕃠񢛥􆽐𐤁𠁞񯬄𘀮򠜨𜿠򿷮𣁏񐜊𭾯󿟡󠿀𯼆𛼠򿫬􌈁𾼁𗺑񠏾􌁏󐌅􆸯򟿼𚃟󰯷𥺐󡌊𠻰𰧰𗀐􏰯􆂏󠇩􌁀򐰝𐿿󏯹𻀰񰘉󿿞񯜋󹀏񠠈􍃏񯏥𐿾񐓽𣁾񠌏𜂟񍰆𣾰򀐆𙅏򏗺𘀠񀛷𦀎񾿾􍂡🤄𛃰𯟺𑽀񀌩𪅁󑔋𧀟򀃧𜽱񞋼𢃐𰼎𘽟󎸁􆅐􁳷𘷿򞴛󭷿􏷟𕾯󯨔𛿟󰘍􉿐񰘌𛹠򮫢􎽠򍤃􀿠𱀇􏁎򟈘𜿿񐟽𠁐󠓼󼻿󿀂𕃮򮜁𜃀򏬈𑂐񠷳󯁐񁇩􎼿񀌏🀟򟣭􋇠񀧰􃂀󁓻𘽽򐗮󻁰𰃸􌼰򿣽𦀯󰏽𕃀𿸁󷀏󠸊􀀟𠴇􉁰􏣷􋼠󰻱􀀰񰗻􈿟󁇸􅃎󰌎𛂰򿬋􈀐𯴇󴸿򿄗􆾿𠬂𚾟򿷸𕂑񾴅𡾰𐌈􏀯񟔀𕅏񟐊􈺿򏰆𕁠񰟿𛂀󏌅􃽠🫓􍿿򟯽𜁿󏰍𝾡𐛬𖿟󐀊𐂯󏸀󶿏󰔀𤾾􎰃𗿀𞟹𜿠񰛽𠾐𰗼􇿏􀏾𓾯󟓿𢄞􀈄𔅱񮿩󼿟󐛵􁁠󯣽𐺑񰏺􌾀𐟲𐃀򟬌𕶯󰏦𐅿򯘑􅌏󝳪󱄠񿳻𓿐򞧪󧄀򞐟󶾿򽬉𛄮􏷛𘿰򐟞􄇮򀏬􃁠񰯟𞃟󀟯𜁝򰔁􌀎󮘉􀾰򡰊𞼰󝛶𚀿󎧺𘺐􀰅󹻱񎳮󱂡𿔄󱽟򰀐𝾰񐄮𐽞򠬎𖃠𐛸𛄿𿜌􌽟񠨊􊈯򞔔􊁂𾗛𓿜􀟾𖾿񡫳𤼿򁈃󹴀򢀁􇂿󯘏󻺏󽷤􃼰񿯱𨂟񰈔𤆏󡜅𷁿􀳲𘄽𐴌𜂀􏗶𠂑𽨔𔀯򮇰􋿠򎘋𙽐񎸋􎸝򟼀󨹭󑀏𠋁𰧴𞻮𠫯􎀀􀋿􏄯󍬃􏴠󿀠􍼱񎃴𧄰󯬅𖽀񏌅𚁿񐗽􃺠񮏵𙺞󰘒𙀠򿠉􆽠🇵􊼀򯄀𐾰󠛮􍷰𯈋𑃠𯴘𖀎򿼒􎼐🷯𕂰񰌆􃾀򯠑􏾮󿏾𥼰򯻮𚁠󏿰􇼰򀔅󳅯󑜃𗸟򏫭􅃿𠳻𐄀󀧿𛂁𐐊𶄰𠋺􎿀𐛫𙁰񽓨󾀠𮘒𗿠󀬋􈁀𑓶𖽱񐴂𜃐🿻𒂞󾫿𒾱򏈊𔿯􀬅󺂀񡀁􃂐𢣰󰀽𠤁𜿰󯤗􀀿󰠒󺂏򡜏𙃟򀇿𑽠􎳻􂆰񯔉𐿁񟧿𥁏񟳾󳿿𐜅𓿞򿳻􁿿񰤅􎀀򐀀𚂠򲀉🂰𿫴􇀿󿐏􊀮􏸋𗁐󐠑𐾏󠠆𒽠𯄑󸀟󰘀􏽾򡋺󼀠򏓯𖀏𐐊𑇠񠤃􍾑򿼆􆿠򿨌𕂟􀣿󺽀󿠉𑿐򟻟􃾯񐜆􇁱🗵􈾠򀓥𖾀󿰆􃾏񯴎􊀀🧺􎾐𾳬􄽿󟨃􎿟򀗸􎀯󾇼𝷁𯓸𖀿򠬐󹁯򰗹􎃯𾴁􌁠󏨝𑁎񱜱𐇁𠐁𒇿󐬚􇼝񰬈𢽢𯰔󱻎򂧶􀴞񿈂𣾝󿧠𣿐򏳤𘽐󿀈𓿀𡄋􍂀󰀰󸂱󿃹𞂏𐓺𔿏񰟼𣂰񝴂􃅯󏇻󾽏󠫕􈀾򟻻𙾾񰣹󾁠򞜖󾀮🬃𛹰𠌊􆁐𠼆𕸱񞨆􊃱򐀎𕽐򯓰􌽁𐓾𩂞񑯽🁀🷹􆼿􏜗􊀠򰏯𐿟󏟾󨁟򰻹󿀁𿘌𓺠򿔏🂟񰘀𗃟󠳵𘀀𐔀𙁯򿧴🁠𐣣𛽐具𙾏񟫶𔁰򰋼󩿠񏠈🿯򐴋􂀀񎟳𓿰񯻵𕀏󯷱𐀯򏷺𒾠񱄆𗀀󾋾𕃾򏟜𗻭򿬊󲿮򿘀𑂿󯨑𐿏򐣾􎁑󠄈􇾐򐫾𕁱񾳧󷽟󀧿􍀐󟼂𠾰󿿵􋻐𰬅􆁏􍯱􆅰򯻷𗻿򰨎􋀱𠀆􋾠񀜇𐁏򯳻􋂀𠛺𑁎񞠏󴃏󏐇𕿠񐳰􃀟񞻾𖾞񰗴􌿑񀋫󬃏󞟼􅀁𠌂􅼞򏣷𕃾􀔆𓀟򰐉𜹎𿻲􆼐񿸀􄻯󞓲􀁐񾴃𡀟󟰆𣽏񰷴𖃟􀤆𙺏󀔎𓁏󞰅􏷟񐤍𛃡񐄅𣿟򰣽𐿯󏨉􎁮򐴏𔁱𰄆􏼟񠴂􅹭󠀆󷁠󯧽𕀎򀓹𖄀񎓙􊅿񰜁𧁐􎋶􉾏󰜎􀼰􎇽󽾿񎴍􊾾𡟹𜅾󟷥󷁟󀷽􍂁🨌󷀰󽯗𤽀񠌀𝄡򏃿􀿠󏠒𐀐󏗻𞿏񏰅𢼾󟛽𖾀񿰁𘁏󏷽𚽀򠨄𔀿󟴄􋼠񏨉𛼐񰀅􆀠𰐈𓿠񯟾𓂟󠈆𞁑󏀔𒃿󎰀􉄿򟻷􋷀󐳾􋅟𐐂􄁀𰋶𖾀𐔂𥀁񒫮𞾿󱇽𑃐򾷬􋀮󀗜􏽐󀈌󴁏󏷟𓃀򠋨󦿰򰬃𙀐􀨃󼿐򟛧𦼠򡘗􌾟􀯺􆾿𝘊󺆾򰯭􄹀󐟬􊵍􁀎󻂰򱿷𑼯񟈃󬷁𞐆𚹿󯛼􀂐򟻵􎃐􏈐􆿰򰣼𜿯󰨃𐂯󀘁𖂯󿗿􊃯򱏴𔂠񟸒𐀯󠧰􉾟􀋻􋀀񏫵􎾠󯰆𡅰񀃺󾾼􀰍󼻰򽸉𓁀򀟶􇀠🤉𕸠񟘆🁏򱘃􊁏􏳵𘀿󀟹󭾀𞸋󥀿􀔁𞀠󟘀􃽞򐈆􏀟􏋱􆀰𐐌󣀐򠈃𦂠󐯾􌁐񯤂𐀰󏯿𰇐󀌋𐁠🛴𛺿򿨀𗀡񟰗𡸟󠗲􎃁𰋭􇻰𡠉𒿠򽯧􌾎󯷳󸿏񰃻􇽰򏷸􅿮񯸉𳃡󰻓􋈰򢄆􆿐󾄔󽇞򏷻􅽁򍷰𑀯󞈃󠄭􁓯𘅟𡌃􎾿򀏹𰽟񰜉􃼟𠫗𷾏􀯽𐂿􀀔󽿁刻􍀏𡗿󳂿󟳼􇀍򀯻𓳰񯄃𑂀򀨃𒹾󠤃􉺠򟬉􊈽󰿮󽀯񐳹􃺠𠨞󻀟󀯫𓂯󏜡􏀀𿔃󹽯󠠃𠺠𠓻􌿰𠨃󴷟񯃼􀃁񏷟𝾀񐧥𠁜􀴓􈿀򏻮𙁰𡗫􆀮򠨄󹿡񯳬𞿰򠣾𡸁𡨄􏂱𯴒󡂝𑫶𗈟򟴖󻄯򯛐󟃏񯯽𵈰񏫵𥼿򐔖𮺎򾠜􇁏󿬑󯀠򽌃𥻑񀬍𩁮񮀇󸆰񠧲􋁠򮿯󹃯󟣭𞁾񑻜󠷰񠬍􋿞𞈀𶇿󿐍󶅿򐯨𕀟񯋔🄞򮳿􋁱񠗑𖽑🜉𝾏񏷮𩀀𮰀𘽏򯸅𕀟𐿸🽿񟷵𞁟񀜙􊆯󐓪𗁟𮟿𖻐񯧽󻁯񐗹𣂀𞄎𓅐񀓨𓻀񰤖󻋾􏫼𒾞􀏣󴽿󠤃𱳰𿟸􍾾򏗵󳽰򐨂𑵿򀠃𝽿󰛷󠂀𿠕􎼰𯬏􏻯󿘊􂽿񿷼𓻿񁃫􍂀򿋼𝼠𾬑􅸀򰗭􎼑򮛧􍁰񟬚󠁟𰋼𦂟󟫴􏼭񱇾󸂌􀻾𞉀񿏘𐆯󎨓𕻯􀀑𐆀񍏬𑁁􎄘󵾎󟗱𱾾𐼚􉀰𑬒󫹯񏣐󼁠񐜃􋂏񏻹𐾠𐟻𖂠򀛰𓿯򮋺𐿐刌𗀀񟿷􀃰񀬃𗿯󿴕􎇀򐈇􍃏󟧷𥁐񑋺𙿎􏨀𝼠򐐁􆾂𮿩󰹯򏻸󶺯󾳷𠀠򏷽􊼏𐀇𑀿򯰄󼽠񰏾𢁠𐨒󢃯𐧷𜼞񟌠𪀐󮌁󿾏񀟾󹷠𐰇󾾟򿘐𜾭򞓻􃆯񭓺𜅑𑓳􀇰񏏿𐾰񀠂􎸰𾰐𜃀󠏼𞃞􎯲􋁡𰈋𗾑𽃩𖸿􁋫𣽎󮣶𕆀𐇻󳆏􏏏𞽾򐌎󶁽󐓧􊻿􏏹𕅬􀧾𗀰񾨐𛽭𞏕𢿟󠳷󪅒𝻤􎿯򀄀󿂑󿇳􃀞󞰒🁏񀄏􉿁𞏷𢼀𿰊𞸬􀤍𑿎󡀋􃺒𯴚𘂀󑋳𕁮󁋵󼂐򯐂􄀟󱔙􏃏񰔀𐃀񟀅􈿐񠬇𠀎𿤅􉾿򱘅𩼠𮫽𖁿񐬀􌂐񐠀𑿟񯀂𙺐򠷱𘽐񯻲􊁠󀼙𪻯񰔅󼹐𐠉𜀞򐰉𘁿󀿻􎾀񾐆𔁀򍬒􇹏񠸗󯿠񱤇𓽯󀌈􌂏񮸆𞂀󑼁􈿿󟳶𙷀𿜖𬺰󮧹􎼟򟧝􈼯󐔆􎾎󠫼𩾽􏏾𫄿򀰆𕂏񿴒𐻀򯨃󯿏𠓻􋷰􏸯􏀯󿼃􊿟󿫨𖀰񿟽􉀯񐋺𔽠񏜀𐂿󠫵𝾯񟸏𕄠𰬒􆂀󐌄􈿟񟷾𔀐򟧽𙿯񐈃𕁐򏘒𗼿򟰉􃁐򯴁𗹐🷹𖂐򏓽𓀿󡓸𕾠󀈄𫾏󠏵󶄠􎣷􆿰􏤌󾂏񁄆󴃐񾫱􎿠𿌙􄀾󠋷𓁑󠘌󽿿񰫿􌿠򟓬􎼯󠘊𔂠𰨖󹀟󯻧𠹿򏻟𗶞􏔙󼃐𞻽𖁍􁯧􎃠񐔆𖽏񰻴𒾐󯔅𕼿𿴁􂁰􀏶􄁐񿰁􇁠𿼀􈁿򽼂󳀿󑌓🃟𡜂􌽰𰫻𝿿򑇲𙀱򯯹􌿞𯸇󷈡񠸛􂃰񍸅􇺯󾐍𚾐򰷽𕀐񮜘􌂀񿫮𐿟򾤁􇽰򐓹𛺏𯏽𕀀򏴈󾻏􏜉𙼰񟯹𖂯򠴄𖾀𠫻𛿿󏸉􏃱𰘃􌀿򯨍𘼯򯜃𑾟󐣿𕾯񯯻𜅀󀧫􍼠񮃰􅽟񐇠𙀠򟯴𛻐񏴅􈁿𰀉􆿠𑀋🃎󞼎𓾿𱜑𐵿󀫵𜃿񀈛𨿡򠀅󴽍򰿷󠽏􀰈󡄀򀋗𝃀󏤊🂿򠓰􊼿򿰓𛄡񡀉􋽀󀛷󰀱🯻󵂱𮳴🀑𑧱𝅘𝅥򀛿􅀏򯛴􃁟󀟷𤁑񀛞𔽀񮠂􀻰񿻺􇂭򯸛𢆠𞜇󷴠򽜇𐃾򁃽󻼑𾫻𨿐򟳲􈅰񰬅󶀀󾿾󰿟򒐌𐾮󰫖􋺟񯫮󨂱񿀂􊶢𡓲𨽏򰌉􈷾㴳􂾟𞴆􋃠񰨉󿂰񞰂􍄀񡌋󰂰񿷱􋃑󠜕􏂞򏓢􄄀򐟽􆂠𠤊𙁠񀔈􌅐􏤏𠾯򞻙𔁐񟐉𠂿􁇢𚼎􀄏𒺞񰀄𙾞󱈘𛿀󾴇𗽰𯰀󤀰񐏰𓿮󠿾𐂿󟸂𠺽􀌃󥁟򞯺􈄠𐣽􏀿󎐆𖻠󀨉𜅰񠛿󴽞򑋫𕿽򯃬󿿑🬁𚾱򐜓𐽠󀀌󲿎󯬅𘽿񏷴󯃿򞄉𒽿򽬖􉼁򐏽𻶟񀠞􂁯🋷𐼐𠐃󼁮󐏹󦃏򑃸𒾰𠏺􊂠𐤌𔄽𮧠􊻯򿬑􌾠񰋴𤁏𿈊󾁰򟻽𘾯򮤅􂾀𐇶𙆎񐿿􉁿󑈁𞁀񿣸􁀽󀀒􎸿򠀊󻀏󼿿󸄿󐇭󾿰󱏳􄽞󁄈􋽞𾰁󨾮򟸒𛾠񀃸𔁍򯓹𓄠񡸇𠾏񟷧󻻿󐐑𞹑򞇴􈃰𿰅𛀱󡳰𗉑󁳮𖻎󐓬􍂀񱐀󽀐񢼊󟁑𿿮𐿱󿿚󹾠𿄔􍀏󑃷󼃐􁟝𨀰񎯻𖁡񟜃𒾮򟰐𛾠񱈂􋾟󏀅􉀀򰳼𔄀𰫩𙹽񀀉󸀏񀃽𬃠񏘅􇾑𝼇𥹏󑀐󱾾􍌎􅂐򏗜􏽟񰜀𐅾򿣓𜂢񮷽󸺰񐃯󨀰󀌂􇼰񿤅𛂏󟼓􎀀񐏻𐀐򀈉󺀐򿏳􏿟󀋾􈀰󠣣𢂿𿿰􁀿񀘐𕀡𠃏󵿯󿈑􈀟𮬃􅽠򠏛􎁿󰫶𑁑򁯲􃁯񯨅􃾟񟻶𙃟򿘉𐿡🟾󮿿𯌂󱿾󾷶𙂟򠓷𔀠򰿷🌐򮗿󹉏𰳳􎀡𐬆𐾱𐫸🺽󰃺􂀰񠛷初󯋨􁃏򎷵􄼿󯀎𒻏񯨋𞁀򑈄􈿠򠃽𗃠󠀆􍿑𠌉􎿰𯔆􊻑񀴁󪽱𡀒􋼟񏬃􌂏󑗶𐁟򐓽􎾾󐃺􄀰񞔊󴀰򰇻􅾡񐣿𖿟񏰋𚾯򯃸􏃀񰫼𙿐󝸉𖼏񐈒𦿠𿛶𝵟񠬅𗂐񿸄󼺐񯣻𕀐𿘌􎽯󟳻􅶽񐯬􈾐򐤃󴀏񟠏𢂠𿬇􄾎򯰇𐼏𠗸𚃯򯓤𓀯󍬊􏽯󐗫􌻾򯈆􏅏󰋾􌁰󰳩𝁭򐔆󫽯򟄂𖂰󟈄𑿯𡋩𓀀󐓳𬀏􀷳𙁯񯏼𖀠􀤅𥂀󟫽𖁿򟛻𐿐𱋷𝾏𰠍𘄱𐬑𕿠򟧷𖁏󠜃𒿐𿄂􍾯𠸏􌽁򍠔􂁰🐈󠂠񞗵􇺯򏳲􋼿󿧿𛁀񠻼𑀯񯠄󾼿󯋟􆺀򀣸􅂎􀗡􎻯񰜂𜿏𿯩󽿐񐜌󹁿􀠐𴿱񿇾􁾞򠛳􆼿򀈑􇂿􏀅􍀍􁯻𓀠󁿳􁼠🿮􆺯󏿶𖅞􏯻𓄐􎷹𝿐🬄𒸠𾰐􆸱🛶􌽞񠨇󣆮󡜁􊃮󾗹󯼎𠨂􈁐񡏴􁁿󏟵𑁠񏟫􂇑񎸅󱄮𽈡𢼑󀜌𞽡񮼜󸽢󀟸𨃡𾴄􅉁𡷛𜁰򯨀𰾐񿌇𓃰􎴗𓁢򯇹𑾝󎄉𒾀𰗼𕁠򑄈𧿀􀃲􌿯󰏾𓷿󰌄􏆁🼊󵂟򯴊𖂁񠤂󩃠񰐐􊻠𱋷􂼀񰼆󾿾𱛸􄂎񠳪􈃟𭿿􅹀񐻖􌽿󐰃𤾠𐘄𔂡򯗺𓺐򟿽􎃑𑋱󹸿𞌡􉹮񞨅𰽣𠸊𨿮񰄏􉿾𯏱𠂓𬼅𱌞𿧾󪿑򟼛𵶐􀓞􏂿󀏴𖴡󲼊􏼀󌿢􆻟񀷾𪉰󠄜󴋳𡓽񀂀𰤗󹴍𡷔󟸯􀴜𮾐𝓵􏂁񞼑𨽰񐧻􎅟𿇱𕁏󠨎􇄏󾿵𥽿󐬀􃿰񠌕𞺠󯧱𞿞󐨁􊾟󀃼󷁏򠷻𚿬􀿹􈼟󐠁󶁐󡓿𔄐񠯻𖄑򀧾𐿟򠤐𧅠񏸂󱾿󰯿􃽯󮯽􀀰񭳼􁀞󰧻𔿠󯫸𙀠񀐌󷁏򏬍􃿟򱄆􊃿񏰈𕼿񯈇􏁟󿧭𖀠𿏹🁠𰳛𙻰🷵𑀰񯴀􋀟񠔃𐾿󟌇􎁠𰀊𗃰򐐈􎀀󏗮𗂝󠨆􌻟򐰄󷽐򮈈𓼰󀘇󿿠𠳘𔻿𐰒𢽀􀼀𐽰򏌆􋾁񮿺𪼟󰋰𓿑󿐝􌅮󏸅𒅞򮿾󫀾󀗷􂽡𞓽􏂿򰓧𪿿󠸐𦿯򰋽𧀏򱄆􊹯񯯻𖀯񯻹𧺿󑄊󯁟󐜂𙃮񠌁􇿏𰈉􇺠򟫯𘻁񑐃𒀿򰠍𘼠򑿷􈿐𽳹𘅰񀠄􃆿񯋳􈁮𾴍􍹐򏨊𪁏򰰝󾹯􀿠􈽯򟘈􏁰񿘜􉂠􁼕􅁯𲠆𓃎󠏻􂶡򡃶􋁐𿣾􎾝񰷮􆁐󑳰󴁿򟠡󽄯򠯷𡆟󱇿𓁁򏫝𑽡𰬈􍀱񁘁􏽐񾸃𨂽򠛺􄄁񡀁🺐󀫱󰀮󏟚󶹿򏴕𗀀");
static const Tensor<96,64> layer2(U"󇔟𓵕񫔓󲹂񷏑񛃭񍜴𬐽􌣤􃰹򊬓󥨙򤯒󾧡󌍁񃀾򙐑򃹺񠳓󬪼􍏓񁴬񎲇򏎽򊃫񻲇򒔳󷞵𩯥􎯰񍝧𛼽򿰛󳵔򛇓󷆫𓏬󋳓񍎭񃸽󫏵򳵝񝹣󜃐􎏝𷅑󌋕񋸼򠦏򣴚󕌓󷓓򸯘񟄇񍒓𝦽󪳮𣵛􋝳򾠙𝏢񞨊񎸮򵸽򉧙󻰢񢕛󦆿􌯆񶧚󋙱򑬼򶫘𫰬򏡋󻷦󕏔󓭹󍈃󑴾󘇑񛸹𼩓󦪼񱏜󟃽󍹡󏸽򌖙񛰊򵁣󺢏𮎱𤨨񎲂󩶼򼿅𳯰񉢻󸘻򶏀􈡄󌏬􁐼󫾴𳰽𡀃󛫪󕎶󓰐񌠐􄬼󼤃𣳯𙝃󞃈񾎳򮠍񌘦𠌼򠗤񳳬𥿓󈭶񦏃󎃰񋁽򠴼񓑧򃲟򻂃󛾇󖎹󗌘񌿩񃘼򹤤𓰿񹔓󘃸𘏊𩍸񌳕򲤼񌡿􃬬􎶣󎶞󄎸󿜋񌋖𜸻񝦗󓳳񕎃󍂙𡏈򌭿񋫑򦄼򷏧􃳻򁜳󔧂񬏅򭘝񌢪񱘼𿌶󓮮𶒣󗧒􉎹򶬩񌡹򠼼񩃤󳲇󋜣󑷍󽎸񪸨񌩂򰌼󿈠󣲙򘺓󃅕𽏂􅰕񌒍񲠼򗋲񃲉񖰣󀇽𵏏𘥶񋘓񡜼򕁘򣱦󭻣󊲵󠎾񭫼𰽀񠰆𔴏򟬅􎄐򟌂𕻀󏤃𮼰񎻱𤻽𮐖𕹠񟸀􊀠򾗽𒿀򁘆𞃟󠇸𖴀𐼫𔺟񐀀󽷿񏨆􀿠🋳𲾀񠋺𸻞󡈌􌀎򏳬󺾱򾨅𐹐񾈁󲂿󰰈𙄐񠓳𐂠򐐁𜼾𭫤󷿱𾋩󽴟􏤖𠀲󁧔𱺟󠫸􍃞񐴕𭀯󮠔󳶠𿏷𚻭𡗐𘀽󎛿𒀯񎻲􊀎񽘌􆿾򞯷􂀂􀴂𝁠񍷢𦴱񝜋𒈎򟈠󹼐񠬂𪼀𰜀􌃡򠻷𒁰񠿽𨀀󟠄𑀰񀀆􏂏󐀆􃿞󡛷􍼠󠋡󸻠򿴄𔁰񞳼󽁮󏓲𚀾󰨂􎁰񐷮􊁠󀔈𕾯򠋺𗽰񐣾􆇀񾿼𢀏񐤇𖻱񠛩𐃠𮜐𕀐􁜊𡿏򠐁󳿡񏻿𑾰񐧱􇿜􀧵𦽯񎼗􀁰񏬇􏿟򠫮􃽿󟬙𔄠󰔕𐽟洖𚽠򎤆𞵍򯼂󼿐񯷽𜀠󠔝􊀰񑛽𣂰񀣥𚄠𯌊􋃾񾀉􇇠򯬢𓀭𑧻􇀀򎨞􅀰𐘔􏁐󐟑􃄎󐓢𨃀󐼰𐀀򟟵𔻏􎧺󻁐񐗐𖂽򿔈󪻟󱌣𭆀󞼜􂽠񠫾􍀯𠄙󾉏񡇼􆁲񰿠􈼠󱨌𛀟򠏠􍾾󰔄𜸀􏇰󹽃🄚􌁿𐃹􌄐🤈􂽠򐣾𛻰򰏴𘀰󏫾􏀀󏳻𘻏􀳹𚽯󾿻𐿿󰠐󯂟񰄇𛽿𐣵𚿯򯤋􆼐򰬋􁿰𰨁𑁠򿄃􆁠򯴈𛁏񟳿𔼿􏼉𐂟󀀇𖃟򟠃󲿿򰐇𒁠򐃿𖾐񏓿𙀏󀀔􌿐񯟶􀀏񠀁𓿟񿗵𒀰𿸍𐹮󀬓󭀡󐋭􃳿󞿩𜃟񏈊𚄀񟌇𦄽𞏱𗄰񟋾𒷠򰫷󼿏𭈪󟼰𡐍󶻡񐬓􈿠񯳾􏀠𐘅􋿀𠃿􂁰񿳴𜾿󟰉𖁿񰻶􅽰񿨄󸿐刅􅿰𠘈𘂏򯻹𐁠򯟻􎀐򀣺𢂠񏻲􊀿񿤉􋿐𠴍𑿿򐓴𗾯󿴀􎀰򟨁𖾯񯷼𙂡򐯾𕀐񰇴􍻏򐔂􆽠🟹􃃐򀤇􍿞򀔎𜀠򀄑𩸎󯻮𜼯𐫷􈄿󁀗𐄑𰣿󴀽创𤽭򡜂𑃀񰫲􍿰󐀇󷄱򀓩󹃎񾷭󶽟򱌛􄂞򿫩𦳲񏤀􁂀󽘌𐼀񿟿𠼐񭄀𐅿󀐅􉿐񯘃𮻀񰘁􉿟􏐀􉃏󠻳𗆮󞨅􏼏􏄋􃀰򐄋􀾡񟼒􃿯񟬎𖺑𯄉􊀏󯧯𛽰񀌀􉁠󀀊􅂠򿻼𐻰󯣳􋹠򀟲􅾟󎻹𑂟𠠅𙂏𠤆􂀿󱃭𓾏􎼌󣿯󯔡𜾰򏼍𔷰򲇐𙵿󐼈𐾯󝟝󣹠񑌄𫿿􀼅𚻽􀌃𚿮𰌏􍀡񟌀𛽐𠫵􋻡𿐆󺿡񰣹𚾰𰃷𑿠򀃶􏀐򰋟󺿐𠌅𐽠񀀁𓼟򐘓􇁎񿸏𔀏𯻦󷺟򠨀􇁠񯻻􂁰󠬁𒽏񯫻𗁠򂄂𓺾󱐃𙁯󐔌󬿠񏷶􍂐󀴍󳀠򾸈𛽾񀴊􏃿򐫻𔿏񠓳󦿰𿷦􆀟󯻬𠼰򱧮􋂝񎰂𘿐􀬉󸷾󰨃󼺱񀷻𘀭􏐂𠃯􀯿𗹡𰠏𞽯󀜈𜇠𠘃𖀿󎳦𔂐򏷷𐂞񍷢􍄏􀟻𡽯🼀𡄏󟘍𗁐񀏿􃃯󰏹𐅁򭈒🽯󠃾􍽏񱏬🽏󏿩𘄐񠌈𒂰󟤊􌁮󁃿𐃏󎃖󽽰񀓴􂹮񿧞􎁐񢇽𙆟🿷􇁰򍻾􍽰𰀀􊼯󠯱􎾟򟴍􇁠񑇷󹿯򯟴𔁀򠟳𪂀񿋭𚁰𐸂𐂐񏈑󲁎򰇗󪺟􂓼􅀿򿏺􌁏󏨢􏸡𯷢􌿀最𛃟𯸒󤾿󀔐𒾐󀰊𕻀񏳾𖆠𐈙􁀮󎇝􈅯񮷹󠀏𠛷𗼁𡳱􂁀󿏜𒁾📳𐀀𿴍􍹞򿃟𑂭󰣝􏀱򞫴󳾰񟔊󱁱򏠉𧺁񰨓𢽟򠓣𒀯񯷽🀁󀏻󱃟󍠉􎄟󐧵􄿑񏏿𗾏󀬐𐂿𿴇𥁠񞸁𭼾􀈂𕁀񰼄𓄍洴𗾠񱋿􈀏󍈍􅀀󿰌􍁀񠏹􏃀񯬉􋶿𐈃􍾿񿣵􃽿򠔄𐀰𾃿𨿰񏻡􂃰𰇞𔴎󐗛𓀯񰣻􍅾󟠒𔿐񏨁𙿐򐘈𐀰񠓸𒀏󠟕󶾰񑌀𕂰񯇤𕾀񏼂𛿞𮼚𓂟󀜅󹻠𞓼󤴽󯄌𡾮񏯹𗃱𰜗􏃎񑀊􋄿󰬏𓂀򰌄􀂠񮘅􎀠󟷦􆀎򯫾𑀟􏴃􆂐񟄃𒁰􏷣𔀠񿿸􏸿󠐀􋾟􎌀􃂀󐬋􋾏󯰃𘀀򱏼󭄏􀻯􉀾򯋽􅀠񎯽𓄼􀏸􋿯􏣾􆃒󮋬􅺐🜊𕺏񮘚􇿼􀿹𛼰󿿹𒉡񯫾𖄿󯘌􁅽󯳹𜅠󿸃𑀏󞳽􁀁󏨎󹀿􀠀𕿀􀯾󵿟򏓽󹄎󏰇􏿱񠃥𚁿􏴎𕀀􀇻𑾏񰄀󿿍🟼𤾿򿳴􆄟񀓶񀀡񁄰􋁠񰄊𔼐򱗵󡾐󐔥𥂞󠃰􊺏񯫼𮻐򠯽𧀏񠀅󺾽󮸁𑀯򐷯𣸠񲏼𙁏󀓔􁽐𠳫𢾯􀔂𙾀𲀊𙿏񯻭𝀱𯃝􆻰񡐎􏀿󠘅𓁞󠰃𔂾󯿼󺇞𾌄𓻮񎗾󼾀𾨀􉽰󒫵𖾀𾷬𕃯򿼌𖁠񟀇􀻟򏨏􀂀񢬄󬽿򠿻􍾟󑜕󻃏󏌄󷇟𐌨𫃞󾳣󺆠󑃥􄿐򾀇𔁮򏘃􈀾񿸇􍽠񎘃􋁯򟻻𙿟򰈆𙼿𰃹𖻮􀤈𕿯􀛵􅿏󟳭􀁐񯔀􌽐􀷼𓂰򿤃􊃐󐈅𜹑𐄅􏼟󟘝𥽞򿟽𒼏󿐀􁀏񯣺𦀡𡈀􄄿󎷲𒅐𠛒𒀀򝼄􇁰󞻸𛁏󏼀𖄰󀜎𑂀񐌄􇿀𐣺󿁐񟰖􌾠򰈊􍾠𯟸󾾀𰧼􍾡񀋸𘼯򀀄𚀰𠀃􏀞򟠈􃾠𣫺𒁠󐌊𚽱𐫾𞽟񾔌􀼀􀫼􊃮򱓼𛄏񰷾𐁟𿿮󭾀񡘕𣻟򮈀􄀿󠔆􌀾򐬍􆻠𰷰𜸯􏧭􍁰򞫛𜀑🨌𘀰񽣻𑽏򾼔􅁟𿯷𦀁򐸆􏁯򯘅􋂎󮨌𖀏󏓽􇾠񠤈􁻀򠈎􍻟򁯶𔽏󐨇􉸐𰏯􉀞󟼊􏀐򰳺𒁏򏔌􎃐𐏦𕹿񀈉𘀏󟬊𚾀𐣻𕶀򀳿𖀰𰀐󿀐𰛼􎁠򰀋𝃿񰯷𕻏󞔋􎁰󐜆𓁀𐔃𘹎󯫹􌁮𞘈􆀰򯯺􍀐򰣺𜄏𰯼􇸁񏬄􊿏򏧸􋀿񟓽􏿯򾰌𚁿󏔃𖃐󀗺𞄏񎸂𗂀򟔎𚶟󀜆𑀯󰏯󱽀󯓿𐁐򏀆🼰񎫛􎃟󰏮𖀏󝃻􍃏𑇺𖄏򐷿􃽀񀜗􈻯󿼒􋿐񯓹􋻀񐏠􆀰񁀅󶃠򯓼􎀿򐗵􎀏򱀃􄀏󿌉󼿏󟴊𐾏𯸁𖾏򟼅𐽯񀃿𘿟󠻼󻂠񰸃􍽽󰘊󼃁򯧯🸯񯸐𐇞󮓱𘻐򠃺𕿑򞧼􂾞񟜊􏃠𿀄􂀏󠳨󸀠򱤈􅆡𿻼𒃍󏼈𩀯򠌆𗂯񠀐󵁏񯿨𕹐񀷶𐂀񏳳𕀎󿯶􍺡󐣴𑺰򠠅􄁰𠈂􈽏𰧼􇺏򟰋𛽟󐐃􄇯􀻽􆾟򿴀󶽀𿰃𒃿򰗱𜾿򟰂𑾠񠓽𙼯󠟻𤺮󰐂󲼞񯼊𐾐󏧠􎾯􀻺𝀯򐌇𞂀󏇾􅻽🬆𙂐񀃦𚽯󀋼􁿿𝈇􊂾򐃲􍂐򾨄𚽿󀏻􀼿񯴊󻂰򠐆󫾰𯀁𖽯򐘅𓁞􀛺􇾟񐀕􃃠𿻾𢿏򰤛􈄎񐄀􊽿󎴆𔁠񮴌􉀐𐨂􍽯򞯼􇀟󽇸𐿰𰃸􄿎𿓷􏽠򞰆𕴠񰇾𒂀󯰈󹿎󾼄𑀀𮃐𒀏󰈃􎿏󰏸𘼱󠴊􈿠񠇽𓂯󯧽𖁮󟳯𙀀򯿻􄆰񀳺󪼏󾧭􅷎񠜆􎸁񏯝􉀡𯻝􀽱𠤁𔁏򟳺􍂐𡴑􀾐񞘊􁿯򯯾􋃠񿻤􈂏򐸂𓀰񰰅󸾿􀗮𙁿󀤈𣻭􍸅𙺾򯋷𐾿񑔍𝻯󐘆𓁐򐀄􂂀񠃸𝀰𿧸􎄏򀛽􇿀񠐇󷿯󏨂𗽏刟􎂠򍿰􌀏񏷻󾅰􏧺𔀞񰟵􎾽􏠇𕀰񯫱􄁯񰃻􇅾򍬋􏾀𮳷􇃟󡃷􍀎󯳤􄁀񠀉𔃑򑰎𒄮󠷽􇄀򟧒󰺀󏫔􏸬􏳬􍿏򾴦𖻯󰰋󸽱񰣾𛻀򿇭󿁐󿓩𘀾񐄊𖁯򾛯󿀟򏐑𖀎򟬃􀼰󐟼𦋁🏺􀁐򯯶𔀀󀣽􂻁󏨗𙽀񾟸𔄀񯸖󪁟򀫳𑅐󮻳􀂏򲟵󤾏򠛩􌾰𰐌𖺠򯷵𳅏񀌐𘂐񽫦𔃏󡯾􁀐󞈒𒼮􏗸𖃀󭔑𖄰񿏲𔴯򰈁􇀠񯛺󟃲񾸍􃽍𐯼𕴠𭛞𞳰󯫥􄀏񟫪𑁱𿟷𘀏󮜊𛅟󠘂𒻟󯿮􊻟򞓸𕿟򰄇𔂀𰀀􀾯󎏺􁀀򯄅𓿞󐣭𑃟򐏹𗁠𞿻󷽿𿟸􇀏󰃾𪀯🬅􉂮󏘋𮁡🐇󬾀񠸂𐆟򀈋􉾰򿣿𞾿󰜄􍾯򏔐􇽀󏼅􍁡񮬅􄄟󡗽󴃀󐸇󰺟񰳭𔼐񯯶󷿀񁋿󽿞򯷚𕻐񎯽𕃿򯘙𓀰򏘉𑾟󟔇𒆠񝸐􅀟񏸋􁽟󠄂𒂯򟓵𝽠㴳𝾀𑻸󾀯󟏲􂾁񁓾🁐𠬄𖾿񐌊𣃀򟳺𠿀𾗵𓂮󐘆􈿮򟗣𝁐񿄉𝾐𿘓󯅏􎨎𒀀􏃭𓃟򰃭􇾟𠋺𑾡𽼃𕁐󐸃𔀏􁳼􉇠񟼄􎀿򿰂𘿀񀠄𓺯𠰂𗿏󀬅􀂐򟷪𖂀񯤍󴺯󯿮􌻏󯯦𔹠򟴉􃼏񏌊󠄱񯷼𒂠󿯭𳃱𐯲𕁿􀄔𒾏􏤄􎀯󐌃𘀁񐛷𘾏򠇺𛃞񯿮󲁰򟏲𑀟󾨃󸼠񿳾􃄏񠰂􍃰򎔀𔻿􏘋𞽿򟤅𝸠򠿿󶿱𰄗𑺀𐔃􀂟󠜈􎀀򀀐𛿟򎧷𘃯𠔁􄼏𰟩𔂠򯳴􌀿󯗤𗃠󐔀􄽯󠔃𙾀𠜇𐂰𐧯􍃠񐓽􋾰𐌂𒿎򠈌𐂯񰌀𗀐򯈈𔁿󡄈󳃀𿰊𑿑󐋱𩼐񰠑󽀍󐨥𕿠񀯹􏺠𿃲􋁭􀟧􍿯񯣧𞾐򞰄𝂐񾈍𓁏􀛽󸽯񿓿􁃐󐘋􍸯󽰂𓂐𠏵𗾠򰔀𔾯󯷙𓁏󐣱𖀯򰔇􏁠󏣾𗼟􎏾𒀰𰋹􂂰򿻼􊁟󿤁𐂏􀄇􌾏򟼈􋾡𯫫𞀿򰔆𗸝򯸀􉀞󮓵󵽎󠀈𐽠񯫢􁀀𐇬𐀰􀀅􅿏򑏿􅁰񐤐􏁐󠰆𗿠񞤑𡂏𑇽𞻯򿬊􁁯󀋻􀀀򿸈𚁯􀐁􍾀񠄇􊀀𰜇𕁯􀋾𔅠񀠇𑼐𱔀𖾀󐓼𑿰򟟽𘁏򯼆􇀰򏿶􌂏򐸚𦂏𑨣󹻐񮻲𤆮󞳱􎀯񯈁􃀮󿃲𑸟񐐄󴽯񟨇􄁿􏜇𖴁🐜𦉂󮗺𓂁򱼁𢃏򑟬󷁍򁻣𨅿􎠒󼾱󾬣􊺱󰷩􋷯𰏻𠁿󯏥􃄮򮬍𒾑񰇨𭂡󀳰􅿡񭫶􀻝􏯼󵁮󮸉􈃍󱀈􏄏𿻵􄻿󿳶􍁎󯳩𓃁𐬄􄽟򑣱𢁽򐗹𒄱񠟼􄀰𰌍􈂠𰣴􊽾󏼕󿿰𐌈􃀿򰳲􌂀🼂􊀏󐘂􍹠󏴁􍀐񀌂𐽠𰋻𕿀𰃾􁁰񯸄𐿯񐔄􏀀񰈉𘀀򏯺𒀠򟤁𛿐񯼆􇁐򐜃􂄏󠌋𒿏񰨅󹁯񯼀𕺟𐇯𗁰🻿􇀯􀔊𦂁𠀀􀼰򏼁𓿯󯛽𑽏𰌇􄀯񰐏􌁀񟠉􍂀󏼑􌁯􏔗𐿿񐓞𜁯𡛽􄽐񰤈􎅐񠄀𔿠𰋻􉿿󯌀󽁯󐏼𙀠🴗􃼀񿸉􎃿򏳾𜀏󀯾󮿟󀄎𕿠񞿽􍿯􀷻􋁟򐛿􅾿򀃽𚾐𐃿𘀯񿏺􀿒񏘅􎿀𠓾𒁯󰛽𜁀𐳻􅽯󀃷𘀱񏴈􍀏򠌋􇉽􀰎󴁀𿜄𳹿🳬􆼏󠫭󫾀񰋴󼀾񍣼􎼀񮓼􂂱𐌋🽯󂃼𖻱򱐃🁿񞼈𗂁񀟳􀀐򐻻𔿠񀤅𗾏񟨀􏿯񐳻􇂀򿼁􎁐󐟸𕅰𐤅󾂐򀔀􏿟𮗷󽀑𭴀𔸀𡈆𝃰񠣧𨾮󀸀𕂰񯻹𦁟􀀀𣿠񐋷􍃏񯴁􊿯􀄁􍀟󿰇𙀿􀋬􍅐񐘃𑿀򀔆𙿀𰇽𘀐򐋹􌽠񐐔𓾀𿧼𐁐񱀄𕿟󰗸􏂀🼅􍼐𠛵𜀟󀛿􋿱𡓨𓁠🇺󳂀񰋽𑁟􀜐􆽏򰌂􏾰􀠄􍄀񿀄󳁏򰄅𐂀𐔉􋁯򿀋𒾯򐬓󺀀󠼒𜁀񐈈􎾰񾄉𒿾󀫭􏁐򟸑𘃠򏤀🿏􏷼􉁎􏤐􎼰򿴅𒿐񰇲𖇲􁜙󹾿񰧘𓺏򐛯𐅡򏛽􃁟򯛤𐾃𯓪􏂠񯼊𐂿𐤤󺀮񠇶𰽡󑣷􉹾򏼋𫿠󏯫󹻍򯷹󡼰񾰂𒁟􏻤󾃀𲈈􈃏󰗫𕷎򟷳𛁰𐻻󨸿𠘅􌼯򏧟𖄎􀓽􏆟񰣵𗼯񞄄󾹎򐐀􉺀񀠁𖿠󟨈󨀰󀐁𕾯򯷩􄂿􀨉𜁯󿷮𬺀񀀉𙁰󀟾􈀟򭬊􍽏򠈁􆾿򏰐𚁐𰬒𜷐򿌃􋀏󿇿􍽰󐋢𒀐𠳽𜄀󀓽􅂿󯷗􆂟򡘁𙾰򁋹𐼿󿼎𒿑񿴗􉇀񠣵𘄯󯫼􋀐򠳶𓽠󯼘𿃱򞗶🺀򎼎𠈰򯤘󭄏󠀑󣿞󐏹􉄏𝼈𫁱񏜋􏼿󠓕󟺟𮄌􍼾􏻏􉿟򱬔􏳲򞼂𰾎򰄋𒃍򽄅𔀞򁄍􍻟􏟽𑆱򀏶𝁠𠀃𪀞󀰌𝂯򠔆𐿯󏿪󸿰𰀔󤽰𽼈󹼐󠜃󲁟񭿭􅹿󠜂󨁿򰘋􍽐𯏷𘺿񟔂􊁰𐃻􁾞󰃵𡆰򰄆𝽎򀃺􈀿󿘍𐀾񮜆𕾀񀏹𕀐𰌁𧽮򠤔𜁐񐏿󬾿󟇸𥿞򠐁􀀍򰌅􉿎󠃮󷶾󏫴󹄯󠗡􊿯􎯻𖿐񞤂𑀀󯧩󺼿񏈁𕿟򯴒􈁐𠇷𑿰񰴃􈂎򏴂🼐🋴􂾯󟔈􄾟񿯲􋺰񯜎􍅠𾰅󹾯񿨈􆼰󰗹𐁞􎷮􂾎󀔉𙻿񡰂􋀏󟧭𚂯򯰆􎃀🤏􎂰󀠈𖿠𐴇􋾰𿯶𚿀󐤍𑀿񏯵􎀠񀨇𝶏󰌎󿽰򀘀𔿰񐄍􍂡𠨃𑁏􏧺􅻏򡏷𞀱򠼂𓆿񭀑𔄑񯴌𨾰򾃷𣾟𰻾𑾐񐇻􉃰󿗭􆁀󿣏􇂎񏘋􄺏򰠇􎃐񢓫𜄑򀐂𘾿򠫐􎁐𝜃󿳿򟨃𘀰򐄆󠾾񍣼󻸎򮜂􅽏񰇏𐁠𐄌􍾐󐴑󢀠񠧸􅀠򏘃𔾞󿷸􁀿󿇷𚀟񐬈🽠𯸏􄁯񰧹􀺐񰏻􇿯􏌛󼃀🧤􍻐🬂𕃀򠘁🼏򠰃󹂁񠈅󽿡򐟶𑁐𐷾𒼏󠘃𐾝򀃫􊳰񟛛􎾟􎯯􎂏󭓢󟳿󿓫󾂯󀰏󹀝򠘊􊃠򮸌𞃰󝜑𝂟󀷽𕿰󠓷󬀯󀋩𔀟󝟰􏁟󯗶𝾯򀔄􆿿󠷹􃁿󿴄𓃀򡀀𕀍򯷾􎀏󠓽􁽠𿔉􃸀񠣣􊽡𠏸𕹯󠠖𛿀󏧢󠿱񀗶𢀠󎏯􌁟󲔇𙀎򟌗𖂏򠋼󥺡􎧝󣶯󐄀𐀐򰈐󿀠񏧵𩂏񁋘􈄟򮏹𘄟񾻬𒽾󯼃𖀏񠋿􋿰󐬈􇂎󠫾𑃀󐔊𜄠🼇􉾀򐰄􄿞񐈈𔾟󠛺􍀐󞷷𐀠񟤈𙿀񐃽𑁰񠏴􍁠󀟸𤿟򰛺𗃯򠄄􏼟񀐇𙂰򿬃𒀀񐫽𛂰󠨀𘴠񠨁𓽟󀣼𘁠󯠃𐾾󯘊𓿯򯔓􇃀󀐈𒀀");
static const Tensor<64,4> layer3(U"򄊞򻰌󲗃󠈵񁯕񨲂񍈜񓠼󈕦𓳚򄄓󑧨񠏁🧷􌅟刞𔿾󡇪􏼰𯃪𝽟򿼇󤿿􁻯𥄿𰨄􈄿󐬍􎀀򯸝𐀠𝘅𑿠𞠃􍈡𑏟􏀑󐗵𥂎񏨀󼺟􏬆𗀰񀳸󾁿򐗤􌀿񾓲𑀒񁋺􋷏󀀇𰈏󟬡𑂠󏰃𚿐🃱𗽀󠔄𐻰򿘊𔅀򐀀􏁯򀣹𗃑񰔅𒁀𠃶𛿠𲘌𒅏􀌁𒸾󏈓󿁮򱌉𐾯󿸁􃃐񏔊𑽏𰄁􉉐󢴀𙋿􀼀𐀲󎸉󺼮󮘁𤿐󀐞𑽎󏰈􁻰򟷞𒾠𡏸􋿠񐳓𝸠񟓿􅽀󿼄􋸐󠣽􆁏󾸁𑿀𿬯􂼿򯜁𖽯򀀀");
inline void infer(const float*x,float*y){
alignas(32)float q0[128];
layer0.run<false>(x,q0);
alignas(32)float q1[96];
layer1.run<true>(q0,q1);
alignas(32)float q2[64];
layer2.run<true>(q1,q2);
layer3.run<true>(q2,y);
}
}
namespace compactDef{
inline pin::Pos position(const Frame&s){
pin::Pos z{};
z.age=s.age;z.b={double(s.b.x),double(s.b.y)};z.u={double(s.b.vx),double(s.b.vy)};
for(int j=0;j<4;j++){auto&p=s.p[j];z.p[j]={{p.p.x,p.p.y},{p.v.x,p.v.y},p.cd};}
return z;
}
}
namespace compactDef{
using pin::Q;using pin::Pos;using pin::Track;
struct Race{
int when=30;double gap=1e9;Q accel{};
};
inline Race meet(const Pos&z,const Track&t,int i){
const auto&p=z.p[i];Race best;
for(int h=(i>=2?0:1);h<=t.n;h++){
Q v=t.q[h]-p.at(h);
bool last=t.goal&&h==t.n;
double radius=(p.cd<=h&&!last)?499.:445.;
double g=v.len()-radius-39.6*pin::tab.reach[h];
if(h==0&&p.cd>0)continue;
if(g<best.gap){best.gap=g;best.accel=v.scale(40.);}
if(g<0){best.when=h;best.accel=v.scale(40.);break;}
}
return best;
}
inline Q post(const Pos&z,const Track&t,int i,int mark,double depth,double fraction){
auto&p=z.p[i];
int k=std::clamp(t.control[mark],0,t.n);
auto point=t.q[k];
Q lead=z.p[mark].at(std::min(5,k+1));
Q origin=point*.65+lead*.35;
double x=std::clamp(depth+fraction*(origin.x-3900.),310.,std::max(315.,std::min(3750.,origin.x-450.)));
double slope=(origin.y-4000.)/std::max(1000.,origin.x);
return pin::arrive(p,{x,4000.+std::clamp(slope*(x+450.),-1220.,1220.)},20.);
}
inline void options(const Pos&z,const Track&t,float*x,float*y,int m){
mode0::infer(x,y);
}
inline Team coreCommand(const Pos&z,const Track&t,float*x,int style){
Race a[4];for(int i=0;i<4;i++)a[i]=meet(z,t,i);
int carrier=a[2].when==a[3].when?t.carrier:(a[2].when<a[3].when?2:3);
int fast=a[0].when==a[1].when?t.pressed:(a[0].when<a[1].when?0:1);
int marker=z.p[0].p.x>z.p[1].p.x?0:1;
int net=style==1||style==5||style==9?1:0;
float y[4]{};options(z,t,x,y,net);
int enemy=a[carrier].when;
Team out;
for(int i=0;i<2;i++){
Q v{double(y[i*2])*40.,double(y[i*2+1])*40.};
const auto&d=z.p[i];
if(style!=7)v=v.scale(40.);
if(style==2||style==5){
if(i!=marker&&d.p.x<4400&&z.b.x>2850)v=post(z,t,i,carrier,850.,.08);
}
if(style==3&&i==marker&&z.b.x>1600){
Q gut=pin::push(d,z.p[5-carrier],0,1);
if((d.p-z.p[5-carrier].p).len()<3300)v=(v*.35+gut*.65).scale(40.);
}
bool win=a[i].when<=enemy&&a[i].when<=t.n;
bool chase=a[i].when<=t.n&&enemy>0&&a[i].when<=enemy+1;
if((win&&(fast==i||a[i].when<=2))||(t.goal==1&&a[i].when<=t.n&&enemy>0)){
v=a[i].accel;
}else if(style!=7&&style!=10&&fast==i&&chase){
v=(v*.24+a[i].accel*.76).scale(40.);
}else if(style==11&&fast==i&&enemy>0){
v=(v*.35+pin::attackBall(z,t,i)*.65).scale(40.);
}
assign(out.a[i],roundedAccel({v.x,v.y}));
}
return out;
}
}
namespace compactDef{
inline Team command(const Pos&z,const Track&t,float*x,int style){
if(style<12)return coreCommand(z,t,x,style);
Race a[4];for(int i=0;i<4;i++)a[i]=meet(z,t,i);
int c=a[2].when==a[3].when?t.carrier:(a[2].when<a[3].when?2:3),b=5-c;
int left=a[c].when;
int fast=a[0].when==a[1].when?t.pressed:int(a[0].when>a[1].when);
int h=z.p[0].p.x>z.p[1].p.x?0:1;
float y[4]{};mode0::infer(x,y);Team out;
for(int i=0;i<2;i++){
const auto&d=z.p[i];
Q net=Q{y[i*2],y[i*2+1]}.scale(40.);
Q v=i==h?net:post(z,t,i,c,1380.,.19);
if(left>0&&a[i].when<=t.n){
if((a[i].when<=left&&(i==fast||a[i].when<=2))||t.goal==1)
v=a[i].accel;

}
assign(out.a[i],roundedAccel({v.x,v.y}));
}
return out;
}
}
namespace compactDef{
inline double lfDot(V a,V b){return a.x*b.x+a.y*b.y;}
struct WI{
bool ok=false;
V n{},t{},b{},sm{};
double vp=0.,vs=0.,aff=0.;
};
inline double bDisp(double v0,double vs,double am,int sg){
double x=0.,v=v0,a=-sg*am;
for(int i=0;i<24&&(v*(10./9.)-vs)*sg>12.;++i){
v+=a;
x+=v-vs;
v*=.9;
}
return x*sg;
}
inline double trkT(double p,double va,double vp,double vs,double af,double lm){
double rv=va-vp;
int sg=rv>0.?1:-1;
if(p*rv<0.&&std::abs(rv)>45.&&bDisp(va,vs,std::max(12.,lm-2.),sg)>=std::abs(p)-28.)
return clip(-sg*lm,-lm,lm);
return clip(af-.22*p-.92*rv,-lm,lm);
}
inline WI pinChk(const Frame&s){
WI w;
if(s.age<18||s.b.vx*s.b.vx+s.b.vy*s.b.vy>28900)
return w;
if(norm(s.p[2].p-s.b.pos())>880.||norm(s.p[3].p-s.b.pos())>880.||
norm(s.p[2].p-s.p[3].p)>1350.)
return w;
bool gm=s.b.y>=2900&&s.b.y<=5100;
constexpr double q=.70710678;
double ds[8]={gm?1e9:s.b.x-150.,
gm?1e9:11850.-s.b.x,
s.b.y-150.,
7850.-s.b.y,
(s.b.x+s.b.y-1212.)*q,
(10788.-s.b.x+s.b.y)*q,
(s.b.x+6788.-s.b.y)*q,
(18788.-s.b.x-s.b.y)*q};
V ns[8]={{1,0},{-1,0},{0,1},{0,-1},{q,q},{-q,q},{q,-q},{-q,-q}};
int bi=-1;
double bd=420.;
for(int i=0;i<8;++i)
if(ds[i]<bd){
bd=ds[i];
bi=i;
}
if(bi<0)
return w;
w.ok=true;
w.n=ns[bi];
w.t={-w.n.y,w.n.x};
w.b={double(s.b.x),double(s.b.y)};
V m=(s.p[2].p+s.p[3].p)*.5-w.b;
w.sm=w.b+w.t*clip(m.x*w.t.x+m.y*w.t.y,-180.,180.);
V mv=(s.p[2].v+s.p[3].v)*.5;
double bvn=s.b.vx*w.t.x+s.b.vy*w.t.y,vp=clip(mv.x*w.t.x+mv.y*w.t.y,-290.,290.);
if(vp*bvn<0.&&std::abs(bvn)<60.)
vp*=.5;
w.vp=vp;
w.vs=vp*(10./9.);
w.aff=vp/9.;
return w;
}
// Attack the end of a pin at the short bevel. Detect in the
// canonical half-pitch. The ordinary moving and stationary sides are unchanged.
struct CornerBreak {
    int last=-2,seen=0,pressure=0,f=0,phase=0,due=0;
    bool splitting=false;
    bool accept(const Frame&s){
        if(last+1!=s.t||s.age<12)seen=0;
        last=s.t;
        V b=s.b.pos();
        double x=12000-b.x;
        // A tangential knock against the bevel may be fast with no
        // escape velocity. Keep pressing until the ball separates.
        int speed=s.b.vx*s.b.vx+s.b.vy*s.b.vy;
        bool sliding=seen>=4&&x+b.y<1280&&std::abs(s.b.vy-s.b.vx)<140;
        if(s.age<12||x<330||x+b.y>1680||b.y>830||
           sq(s.p[2].p-b)>710.*710.||sq(s.p[3].p-b)>710.*710.||
           speed>(sliding?360*360:240*240)){
            seen=0;return false;
        }
        if(seen<4){
            if(b.y>265||x+b.y>1420){seen=0;return false;}
            // The side controller still owns a fast-moving pair.
            if(seen<3){++seen;return false;}
            // Confirm the ball is within one kick margin of the bevel.
            if(x+b.y>1280||speed>70*70)return false;
            seen=4;
            pressure=0;splitting=false;
        }
        return true;
    }
    Team play(const Frame&s){
        V b=s.b.pos();
        // Give the outside pair one sustained contact. Count from arrival,
        // not from detection, and keep the forward pressure while climbing.
        if(!splitting){
            if(pressure||(sq(s.p[0].p-b)<1850.*1850&&sq(s.p[1].p-b)<1850.*1850))++pressure;
            if(pressure<26||(pressure<34&&12000-b.x<770))return lateral(s);
            splitting=true;
            f=sq(s.p[0].p-b)<=sq(s.p[1].p-b)?0:1;
            phase=0;
        }
        return split(s);
    }
    Team lateral(const Frame&s){
        Team act;
        double x=std::min(s.p[2].p.x,s.p[3].p.x);
        for(int i=0;i<2;i++){
            const auto&p=s.p[i];
            // Lean into the wall through first impact. Trade normal load for
            // forward pressure if the opponent continues to brace.
            V u=pressure<14?V{37,-17}:V{39,-11};
            if(p.p.y>395||p.v.y>42){
                // Move outside the holder before joining the line.
                double space=x-p.p.x;
                if(space<1730){
                    double vx=clip((space-810)*.15-.88*p.v.x,-40.,40.);
                    double vy=space<540?clip(.19*(900-p.p.y)-.8*p.v.y,-23.,36.):-40.;
                    u=limited({vx,vy},40.);
                }else u=unit({space-1350.,300.-p.p.y})*40.;
            }
            assign(act.a[i],u);
        }
        return act;
    }
    // A resisting pair can absorb the lateral pressure. Approach the seam
    // on a separate axis and select both last strides against several replies.
    Team contact(const Frame&s,V af,V ar){
        auto zero=arc::initial(s);
        double high=-1e12;
        Team act;
        int r=1-f,l=s.p[2].p.x<s.p[3].p.x?2:3;
        for(int i=-4;i<=4;i++)for(int j=-4;j<=4;j++){
            V a=i==0?af:V{double(10*i),-std::sqrt(1600.-100.*i*i)};
            V b=j==0?ar:V{double(10*j),-std::sqrt(1600.-100.*j*j)};
            double mean=0.,low=1e9;
            for(int mode=0;mode<4;mode++){
                auto g=zero;
                double val=-1e9;
                for(int h=1;h<=5;h++){
                    soccer::Action u[4]{};
                    auto go=[&](int k,V q){
                        V v=roundedAccel(q);u[k]={int(k<2?v.x:-v.x),int(v.y),0,0};
                    };
                    go(f,h<=2?a:V{0,-40});go(r,h<=2?b:V{0,-40});
                    if(!mode){
                        go(l,s.acc[l-2]);go(5-l,s.acc[3-l]);
                    }else{
                        go(l,mode==1?V{28,28}:mode==2?V{40,0}:V{0,-40});
                        go(5-l,mode==1?V{-28,-28}:mode==2?V{-28,28}:V{0,-40});
                    }
                    g.step(u);
                    double d=std::hypot(g.px[f]-g.bx,g.py[f]-g.by);
                    val=std::max(val,(d<=500.?240.+.08*(500.-d):500.-d)-h*11.);
                    if(d<=500.)break;
                }
                mean+=val;low=std::min(low,val);
            }
            double score=mean+low*.8-.06*(i*i+j*j);
            if(score>high){high=score;assign(act.a[f],a);assign(act.a[r],b);}
        }
        return act;
    }
    Team split(const Frame&s){
        int r=1-f;const Player&m=s.p[f],&d=s.p[r];
        V midpoint=(s.p[2].p+s.p[3].p)*.5;
        V gap=s.p[2].p-s.p[3].p;
        if(gap.x<0)gap=gap*(-1.);
        V n=unit({-gap.y,gap.x});
        V target=midpoint+n*525.;
        double a=clip(.17*(target.x-m.p.x)-.72*m.v.x,-39.,39.);
        V af={a,-std::sqrt(1600.-a*a)};
        if(std::abs(m.p.x-target.x)>220)
            af=limited((target-m.p)*.2-m.v*.8,40.);
        else if(norm(target-m.p)<140.)af=unit(s.b.pos()-m.p)*40.;
        constexpr double k=.21;
        V dir={-k,std::sqrt(1-k*k)};
        V spot=V{10680.,825.}+dir*635.;
        V line=spot+dir*6120.;
        double dist=norm(d.p-m.p);
        if(phase==1&&(dist<580||s.t>due)){phase=2;due=s.t+6;}
        if(phase==2&&s.t>=due){pressure=phase=0;splitting=false;return lateral(s);}
        if(!phase&&norm(d.p-line)<125.&&norm(d.v)<45.){
            phase=1;
            int h=1;
            while(h<30&&norm(spot-d.p-d.v*tab.drift[h])>39.*tab.act[h])h++;
            due=s.t+h;
        }
        V ar=limited((line-d.p)*.19-d.v*.86,40.);
        if(phase==1){
            int left=std::max(1,due-s.t);
            V dest=spot;
            if(left<=10){
                V end=target+dir*631.;
                dest=spot+limited(end-spot,200.);
            }
            ar=limited((dest-d.p-d.v*tab.drift[left])*(1./tab.act[left]),40.);
            if(left<=2&&dist<1510.)return contact(s,af,ar);
        }
        if(phase==2)return contact(s,af,unit(m.p-d.p)*40.);
        Team out;assign(out.a[r],ar);assign(out.a[f],af);return out;
    }
};
static CornerBreak corner;

struct Rail46{int last=-1,f=0,slow=0,mode=0,attempt=0,press=0;double bias=0.;bool launched=false;};
static Rail46 rail46;
inline Team sideline(const Frame&s){
    auto&[last,f,slow,mode,attempt,press,bias,launched]=rail46;
    V b=s.b.pos();
    if(last+1!=s.t){
        f=sq(s.p[0].p-b+s.p[0].v*2.)<sq(s.p[1].p-b+s.p[1].v*2.)?0:1;
        launched=false;slow=mode=attempt=press=0;
    }
    last=s.t;
    Team out;
    int r=1-f;
    auto&d=s.p[r];auto&m=s.p[f];
    double x=.5*(s.p[2].p.x+s.p[3].p.x),v=.5*(s.p[2].v.x+s.p[3].v.x);
    double ft=m.p.x-x;
 double dir=x>6200?-1:1;
 double span=3350;
 double ahead=dir*v>-5?0:std::abs(v)*std::abs(v)/(49.);
 double accel=dir*v<0&&std::abs(x-6200)+ahead>span?dir*38:std::abs(v)<245&&std::abs(x-6200)>1850?dir*(4):0;
 double dx=x-m.p.x;
 double a=clip(.15*dx+.80*(v-m.v.x)+v/9+accel,-39.,39.);
 double h=-std::sqrt(1600.-a*a);
 if(std::abs(dx)>190)h=clip(.22*(885.-m.p.y)-.9*m.v.y,h,-h);

    double y=d.p.y,w=d.v.y;
    double z=y,u=w;int k=0;
    do{z+=u-40;u=.9*(u-40);k++;}while(z>1360&&k<23);
    double t=tab.drift[k],g=tab.act[k];
    slow=std::abs(v)<49?slow+1:0;
    if(!mode&&slow>=17){mode=1;bias=x>6000?-1:1;launched=false;}
    if(mode==1&&std::abs(v)>85)mode=0;
    if(mode){
        a=trkT(ft,m.v.x,v,v/.9,v/9,std::abs(ft)>135?39:34);
        h=-std::sqrt(1600.-a*a);
        if(std::abs(ft)>230)h=clip(.2*(910.-m.p.y)-.9*m.v.y,h,-h);
        double off=x+bias*(850+(attempt%4==1?-180:attempt%4==2?160:0))-d.p.x;
        if(mode==1&&std::abs(y-6330)<9&&std::abs(w)<=1&&std::abs(off)<75&&std::abs(d.v.x)<12)mode=2;
        double da=clip(.18*off-.8*d.v.x,-32.,32.);
        double dy=clip(.18*(6330-y)-.8*w,-30.,30.);
        if(mode==2){
            da=clip(.08*off-.69*d.v.x,-10.,10.);
            if(y<=3960){
                a=clip(bias*15.4+v/9.-.19*ft-.68*(m.v.x-v),-39.,39.);
                double lim=std::sqrt(1600.-a*a);
                h=k>3?clip(.22*(820.-m.p.y)-.88*m.v.y,-lim,lim):-lim;
                double pos=x+k*(v+7*bias*(k+1))/.9;
                if(k<=3)pos=m.p.x+t*m.v.x+g*a;
                da=clip((pos-d.p.x-d.v.x*t)/g,-33.,33.);
            }
            dy=-std::sqrt(1600.-da*da);
            if(y<1380){mode=0;attempt++;}
        }
        assign(out.a[r],limited({da,dy},40));
    }else{
 double goal=5050-(press%3==1?460:press%3==2?890:0);
 double cap=press%3==1?220:265;
 if(!launched&&y>goal-200&&std::abs(x-6200)>1950&&v*dir>40&&v*dir<162)launched=1;
 if(launched&&(y<1320||w>=0&&y<2200)){launched=0;press++;}
 double pos=x,v0=v;
 for(int j=0;j<k;j++){
  if(std::abs(v)>25&&std::abs(v0)<cap&&(x-6200)*v<=0)
    v0=std::copysign(std::min(cap,std::abs(v0*.9)+32),v);
  pos+=v0/.9;
 }
 double da=clip(.16*(6150-d.p.x)-.8*d.v.x,-28.,28.);
 if(launched){
  if(k<=3)pos=m.p.x+m.v.x*t+a*g;
  da=clip((pos-d.p.x-d.v.x*t)/g,-32.,32.);
 }
 double lim=std::sqrt(1600.-da*da);
 assign(out.a[r],{da,launched?-lim:clip(.21*(goal-y)-.85*w,-lim,lim)});
    }
    assign(out.a[f],{a,h});
    return out;
}

inline Team wedge(const Frame&s,const WI&w,bool&ram){
Team o;
V ld=w.sm+w.t*(w.vs*3.);
double d0=norm(s.p[0].p+s.p[0].v*tab.drift[3]-ld),
d1=norm(s.p[1].p+s.p[1].v*tab.drift[3]-ld);
bool p0=(d0<d1-1e-6)||
(std::abs(d0-d1)<=1e-6&&
(s.p[0].p.x<s.p[1].p.x||(s.p[0].p.x==s.p[1].p.x&&s.p[0].p.y<s.p[1].p.y)));
int f=p0?0:1,r=1-f;
const auto&pf=s.p[f],&pr=s.p[r];
V rf=pf.p-w.sm,rr=pr.p-w.sm;
double ft=lfDot(rf,w.t),fvA=lfDot(pf.v,w.t),fn=lfDot(rf,w.n),fvn=-lfDot(pf.v,w.n);
double rt=lfDot(rr,w.t),rvA=lfDot(pr.v,w.t),rvt=rvA-w.vp,rn=lfDot(pr.p-pf.p,w.n),
rvn=-lfDot(pr.v,w.n),rFn=lfDot(rr,w.n);
V af;
if(std::abs(ft)>180.&&fn<840.){
double cn=clip((920.-fn+fvn*tab.drift[3])/tab.act[3],-36.,36.);
if(fn<690.&&std::abs(ft)>240.)
af=w.t*trkT(ft,fvA,w.vp,w.vs,w.aff,34.)+w.n*std::max(16.,cn);
else{
double ct=trkT(ft,fvA,w.vp,w.vs,w.aff,std::abs(ft)>260.?38.:34.),
rm=std::sqrt(std::max(0.,1600.-ct*ct));
af=w.t*ct+w.n*clip(cn,-rm,rm);
}
}else{
double c=trkT(
ft,fvA,w.vp,w.vs,w.aff,
std::abs(ft)>240.?38.:(std::abs(ft)>100.?32.:std::max(22.,std::abs(w.aff)+14.)));
af=w.n*(-std::sqrt(std::max(0.,1600.-c*c)))+w.t*c;
}
bool al=std::abs(rt)<=155.&&std::abs(rvt)<=60.&&std::abs(ft)<=190.&&fn<=920.;
if(!ram&&al&&rn>=4200.)
ram=true;
if(ram&&(std::abs(rt)>260.||rn<380.||std::abs(ft)>300.))
ram=false;
V ar;
if(ram){
double c=trkT(rt,rvA,w.vp,w.vs,w.aff,std::max(20.,std::abs(w.aff)+12.));
ar=w.n*(-std::sqrt(std::max(0.,1600.-c*c)))+w.t*c;
}else{
double wN=std::min(5730.,std::max(fn+4300.,1620.)),
ct=trkT(rt,rvA,w.vp,w.vs,w.aff,std::abs(rt)>260.?39.:35.),
rm=std::sqrt(std::max(0.,1600.-ct*ct));
ar=w.t*ct+w.n*clip(.19*(wN-rFn)+.85*rvn,-rm,rm);
}
assign(o.a[f],limited(af,40.));
assign(o.a[r],limited(ar,40.));
return o;
}
namespace rescue {
// Check a possible cut against the game's stepwise integer friction. Use only the current in-flight ball.
inline Q drive(Q v){
    Q best{};double score=-1e30;
    if(v.len()<40.)return {std::round(v.x),std::round(v.y)};
    Q d=v.scale(40.);
    static const auto bound=[](){
        std::array<int,41> a{};for(int j=0;j<=40;++j)a[j]=int(std::sqrt(1680-j*j));return a;
    }();
    for(int x=std::max(-40,int(d.x)-5);x<=std::min(40,int(d.x)+5);++x){
        int h=bound[std::abs(x)],lo=std::max(-h,int(d.y)-5),hi=std::min(h,int(d.y)+5);
        if(lo>hi)continue;
        int y=v.y>0.?hi:lo;
        double dot=x*v.x+y*v.y;
        if(dot>score){score=dot;best={double(x),double(y)};}
    }
    return best;
}
inline Team tryCut(const Frame&s,const Pos&z,const Track&t,Team out){
    if(available(s.p[2],s.b)||available(s.p[3],s.b))return out;
    int rival=std::min(meet(z,t,2).when,meet(z,t,3).when);
    for(int i=0;i<2;i++){
        auto&p=z.p[i];int old=meet(z,t,i).when;
        for(int h=1;h<=std::min(t.n,rival);h++){
            if(old<=h)break;
            int rad=(h==t.n&&t.goal)||p.cd>h?449:500;
            Q target=t.q[h];
            if((target-p.at(h)).len()>rad+41*pin::tab.reach[h]+2*h*h)continue;
            Q pos=p.p,v=p.v,first{};
            for(int j=h;j>0;j--){
                Q u=drive(target-(pos+v*pin::tab.drift[j]));
                if(j==h)first=u;
                v=v+u;pos=pos+v;
                v={double(int(v.x)*9/10),double(int(v.y)*9/10)};
            }
            if((pos-target).len()<=rad){
                assign(out.a[i],{first.x,first.y});

                break;
            }
        }
    }
    return out;
}
}

namespace burst{
struct Drive{
int closed=1,passed=0,deadline=-1,target=-1,goal=0,last=-1;
int index=0,hits=0,tests=0,stamp=-2;
Ball pending{};
V old[2]{},smooth[2]{};
void sync(const Frame&s,bool reset){
if(reset||s.t!=last+1){
*this=Drive{};
closed=s.p[0].p.x!=4500;
}
last=s.t;
if(stamp+1==s.t){
double err=norm(pending.pos()-s.b.pos())+std::hypot(pending.vx-s.b.vx,pending.vy-s.b.vy)*.5;
hits+=err<24.;++tests;
}
for(int i=0;i<2;i++){
if(s.p[2+i].cd==5)++passed;
V a=s.p[i].v*(10./9.)-old[i];
if(!reset&&sq(a)<49.*49.)smooth[i]=smooth[i]*.48+a*.52;
old[i]=s.p[i].v;
if(available(s.p[i],s.b))closed=1;
}
}
};
static Drive drive;
struct KickGuess{int x=0,y=0,k=0,who=-1;Ball first;bool contact=false,shot=false;};
inline KickGuess guess(const Frame&s);
}
namespace burst{
struct Projection{double weight[2]{};V target[2]{};};
inline Projection forecast(const Frame&s,const Pos&z,const Track&track){
Projection result;
if(drive.closed||s.age>=110)return result;
bool kick=available(s.p[2],s.b)||available(s.p[3],s.b);
int k,who;
Pos p=z;
if(kick){
auto pred=guess(s);
if(pred.k){
drive.index=drive.hits>=2&&drive.hits*2>=drive.tests;
drive.pending=pred.first;if(s.flip){drive.pending.y=8000-pred.first.y;drive.pending.vy=-pred.first.vy;}
drive.stamp=s.t;
}
if(!pred.k){drive.deadline=-1;return result;}
drive.goal=pred.shot;drive.deadline=s.t+pred.k;drive.target=pred.who;
p.u={double(pred.x),double(pred.y)};
if(pred.contact){
p.u={double(pred.first.vx*100/97),double(pred.first.vy*100/97)};
p.b={pred.first.x-p.u.x,pred.first.y-p.u.y};
}
}
if(s.t>=drive.deadline)return result;
Track flight(p);
const auto&t=kick?flight:track;
k=std::clamp(drive.deadline-s.t,1,t.n);who=drive.target;
if(who<2||who>3)who=t.carrier;
int lead=z.p[0].p.x>z.p[1].p.x?0:1;
for(int i=0;i<2;i++){
int pct=i==lead?65:40;
auto&d=z.p[i];Q v;double best=1e6;
for(int j=1;j<=k;j++){
Q delta=t.q[j]-d.at(j);
double diff=delta.len()-39.65*pin::tab.reach[j]-((j==k&&drive.goal)?447.:500.);
if(diff<best){best=diff;v=delta.scale(40.);}
if(diff<=0)break;
}
if(kick&&best<130){
    for(int h=1;h<=k;h++){
       int r=(drive.goal&&h==k)||d.cd>h?449:500;
       Q target=t.q[h];
       if((target-d.at(h)).len()>r+41*pin::tab.reach[h]+2*h*h)continue;
       Q pos=d.p,u=d.v,a{};
       for(int j=h;j>0;j--){
          Q f=rescue::drive(target-pos-u*pin::tab.drift[j]);
          if(j==h)a=f;
          u=u+f;pos=pos+u;u={double(int(u.x)*9/10),double(int(u.y)*9/10)};
       }
       double g=(pos-target).len()-r;
       if(g<=0||(g<55&&best>=1)){
v=a;best=0;
          break;
       }
    }
}
if(best<1.){

result.weight[i]=1.;result.target[i]={v.x,v.y};
continue;
}
if(!drive.index||drive.goal||best>7500||!kick)continue;
auto&r=z.p[who];
Q delta=t.q[k]-r.at(k);
Q accel=delta.scale(std::min(39.7,std::max(0.,delta.len()-315.)/pin::tab.reach[k]));
Q q=r.at(k)+accel*pin::tab.reach[k];
Q u=(i==lead?q+(t.q[k]-q).scale(290.):t.q[k])-d.at(k);

result.weight[i]=pct*.01;auto aim=u.scale(40.);
result.target[i]={aim.x,aim.y};
}
return result;
}
}
namespace hunt{
struct Touch{int tick,x,y,room;};
struct State{
Touch recent[7]{},previous{};
int last=-1,begin=0,total=0,idle=0,reason=0,swap=-1;
bool active()const{return reason!=0;}
void feed(const Frame&s,bool reset){
bool own=s.p[0].cd==5||s.p[1].cd==5;
bool other=s.p[2].cd==5||s.p[3].cd==5;
if(reset||s.t!=last+1||(own&&!other)){
*this=State{};begin=s.t;
}else if(other&&!own&&!reason){
recent[total++%7]=previous;
int m=std::min(total,7);
auto&start=recent[(total-m)%7];
int free=0,recycle=0,high=0,swing=0,low=12000;
for(int j=total-m;j<total;j++){
auto&p=recent[j%7];
high+=p.x>=5200;low=std::min(low,p.x);
if(j==total-m)continue;
auto&q=recent[(j-1)%7];
free+=q.room;
recycle+=q.room&&p.x>=q.x-170;
swing+=std::abs(p.y-q.y);
}
if(m==7&&previous.tick-start.tick>=31&&free>=5&&recycle>=3&&
high>=6&&previous.x>=start.x-1100&&low>=3400)reason=1;
if(s.t-begin>=92&&m>=4&&free>=3&&recycle>=2&&
previous.x>=start.x-550&&swing>=3800&&low>=2900)reason=2;
// Four unchallenged releases around the same spot. A lateral reset or real forward progress cancels the evidence.
if(!reason&&m>=4){
    auto&first=recent[(total-4)%7];
    int x0=previous.x,x1=x0,y0=previous.y,y1=y0;
    bool clear=true;
    for(int i=total-4;i<total;i++){
        auto&u=recent[i%7];
        clear=clear&&u.room;
        x0=std::min(x0,u.x);x1=std::max(x1,u.x);
        y0=std::min(y0,u.y);y1=std::max(y1,u.y);
    }
    if(clear&&previous.tick-first.tick>=18&&x1-x0<=1000&&y1-y0<=1000&&previous.x>=first.x-500)reason=4;
}
// Count slow recycling only after the opponent has kept the ball for a sustained spell.
if(!reason&&m>=5&&s.t-begin>=82){
    auto&head=recent[(total-5)%7];
    int back=0;
    for(int j=total-4;j<total;j++)back+=recent[j%7].x>=recent[(j-1)%7].x-180;
    if(previous.tick-head.tick>=24&&previous.x>=head.x-1850&&back>=2)reason=5;
}
}
last=s.t;
bool room=std::min(sq(s.p[0].p-s.b.pos()),sq(s.p[1].p-s.b.pos()))>1600.*1600.;
previous={s.t,s.b.x,s.b.y,int(room)};
bool ready=available(s.p[2],s.b)||available(s.p[3],s.b);
idle=room&&ready&&!other?idle+1:0;
if(idle>=14&&!reason)reason=3;
}
};

static State state;
inline Team rush(const Frame&s,const Pos&z,const Track&t){
auto&m=state;
Race r[4];for(int i=0;i<4;i++)r[i]=meet(z,t,i);
int c=r[2].when==r[3].when?t.carrier:(r[2].when<r[3].when?2:3),b=5-c;
int k=std::clamp(t.control[c],0,t.n);
Q point=t.q[k];
auto gap=[&](int i,int j){return(z.p[i].at(4)-z.p[j].at(4)).len();};
double cost=gap(0,2)+gap(1,3)-gap(0,3)-gap(1,2);
if(m.swap<0||std::abs(cost)>2250.)m.swap=cost>0;
int press=(c-2)^m.swap;
int fast=r[0].when==r[1].when?t.pressed:int(r[1].when<r[0].when);
// Change assignments only for a race we can reach.
if(r[fast].when<=k)press=fast;
Team out;
for(int i=0;i<2;i++){
auto&d=z.p[i];bool close=i==press;
auto&e=z.p[close?c:b];
Q v;
if(close){
    // Align both players' projected drift with the carrier's next possible recovery.
    int h=std::min(20,k+9);
    Q q=e.at(h)+(point-e.at(k))*(35*.01);
    q=q+(Q{0.,4000.}-q).scale(420.);
    q=q+(z.p[b].at(h)-q).scale(120.);
    v=(q-d.at(h)).scale(40.);
}else{
    // Close the incoming pass while keeping the first route back to goal covered.
    int h=9;
    Q q=e.at(h);q=q+(point-q).scale(430.);
    q=q+(Q{0.,4000.}-q).scale(295.);
    v=(q-d.at(h)).scale(40.);
}
// A ball the other player reaches first is already a new decision for them.
if(r[i].when<=t.n&&r[i].when<=r[c].when&&(i==fast||r[i].when<=2))v=r[i].accel;
assign(out.a[i],roundedAccel({v.x,v.y}));
}
return out;
}
}
// Keep existing pressure only while both opponents remain reachable in their half.
// A shot, a break beyond the pair or a lost mark ends the press for this possession.
inline bool contain(const Frame&s,const Pos&z,const Track&t,int floor,int line,int gap,int flight,int side){
    if(s.scoreDiff>0&&!side)return false;
    if(!hunt::state.active()||s.left<=floor||t.goal==1)return false;
    int k=std::clamp(t.control[t.carrier],0,t.n);
    if(std::min(z.b.x,t.q[k].x)<line)return false;
    auto paired=[&](int j){
        for(int i=0;i<2;i++){
            const auto&d=z.p[i];const auto&a=z.p[j^i];
            if((d.p-a.p).len()>gap)return false;
            if(flight&&(d.at(flight)-a.at(flight)).len()>gap+450)return false;
        }
        return true;
    };
    return paired(2)||paired(3);
}
struct Sequence{int railCount=0;bool slide=false,railActive=false;int changed31=-60;bool seated=false;int pins=0;bool ram=false;int age=-1,step=-1,plan=2,expert=2,since=-1;};
static Sequence seq;
namespace keeper32{
static const Tensor<24,16> layer0(U"񛌓񫺷𝮫󜃨򗏕𿇐񍈟񮂽󺼨󓸝􉍓􉛩򋏧񇠎񏸻𚲽򱆯󻱞񄀃󠉂񣏩󷣹󍨁󚪾񖞒񋼜񹖃󕰧𓏅򴉂񋠭񒔼򜍹򓭏𯁳󐚷򒏅񹌆񌈦𹰻󫹸򓩊󅥃󁱵󺎵󅈩񌔹񳤼𪄭󣮱󩜳󟔒󄽮𝜌󦻞󐗯􏀎🌅󯎒񿤆􎁂򒔔􁂱򎣽󼾥򱃤󦾪􀀅򏉍􁶣󺂤𰨐􅮟򸄎􍶗􈇎𪸰󏁁𣱭񯰙𭠐񐛱𔅠򿠬񧀾񟿹𣈏򾋸𬅒񿐤񋃀񿯱𡹹򾔹񙿁󂤈􏺏򳌓𙁎󻓇򅯠󐳡􌿀񔸔𛴰򏄅𤷾򿷷􌸯򁷓𫴱🯳𥊑󠛮󻃐񾤃󏾮󰯻𗅒򢸏􍾰񑤋󜌱󣏜𛽇􎌢􉾟򿻼󻁽𯫩󴂞󾴄󶿯󀓺􁀒󓌗󽿞񠵧񗿡󀔥𥿟􀇋𒇯򀗿􌃏񠨂𘀯󿬕𒿠󮬀𙌱򐣿󽾐򠆁򏘘𧾁𴰐𪂱򬅘𧾁𓾎󀔂𑿟󏷫􃁟󰓴𒄐򲐎󯼨湮򴸲򠣹𒂏󢗏𓀾󐋱󻾐󯐂􆅠򏿽򏉞􎧼󢹎񤤁􎀁𯫴𡚒򠛮𒸱񎲜􃎏򡿽𠀬󏸾􎀰񿄲󟺟󡏤𡾯𝷮𢅀򏜂󧻐󠻲󾁀");
static const Tensor<16,5> layer1(U"􎄷󫷭򇑋󩯪񖯒򣏄󍸒򯘼򝚌񳯵󂭓󁮎򤎼󘂍񋧝򩘻𜇡􏎳򽮍񜷎𐃵򧙓􃺽򩳈󿾂𣀞󒺉񟿺򏟷􇽿󯸞򊻄󣵬𝗘𠂏񾫻󤶐󒿚􁸬􎎺󢱛񭒸񁿿󫓭򋘣񂐩񖭦򋮵");
inline void infer(const float*x,float*y){
alignas(32) float t0[16];
layer0.run<false>(x,t0);
layer1.run<true>(t0,y);
}
}
namespace keeper31{
static const Tensor<24,16> layer0(U"򊉠򃻸񏈣󷧾񥯮󭤳󏙆񀞾􄃓񫱜򃞻󳱎󖯛񆋉󎴌󵂽󫈙𳾙􁩃󣦠򙯧󯨕󎲱󲢾񬿉񓹼󷢳󁱰񮏁󼛿񋓒𾌻󗍬󃮞󅡃󄺈󴎶򥋆񋻉򠬼򋩌񳯸񬺓󆹎򛎳󺻒񋫋򕤻񜸚󣪰󺽃󍨇󵐂񴧫󵫐𣏗𰲬𢱿󱵠󕜤񃼂𯸤𖹔􇼢󮅋󾀎𷠖󊞶򣠚񟴽󨭠􎧩󑹠𮸍𙽭𘧙𤅌򐀐򑚪񡂁񃧨𤥃𾹸𨨜𫫱񈔓񑊖񤤃󰰢񝼸󻵬􅠔𡷐󌸁𠾄񃓯󭿠𭈝򑀲򮨹𞞗􁰉񓇀𠟷𣕱񾛐𞻐󾚴𰹿򠤒𒸏𰛪𾻍򽗯𫸮򠏷􂽯󟀭󱰯𰪝󱔜򎈍􁴿󃻒𞹥󐌑񂋾󿴘󽼐򟑞𛰮𩦋򻹻񬺸𘇢𒮢𓳡󏗼𛷽󏄐𸲯򰖴𔻑𐄊𐀯񢓩󱱏򠘄񁼯󍟱􊁟􏰀𞂳򯈥𑟾񈄏󴊈𮃋󶼱􉸭󤠑񰁇򆉡𥥿󇿞𨇜򫀣񏩔𩣟񮇢󾽽󐄃󍻎􏬝𐻂󏿫𘂐𰏶􏉐򫼁񂿯󣧼𵆏包􊻌󟳈𘁞𰙋􌘀𠳿𢾷𴃻𽾑𿔸𷁑𐿻𧁲򂘑𫻠𚘧􊀱񑳸􍀾󮼚󚋐");
static const Tensor<16,5> layer1(U"󂒅񳰪󘦃󚱂𓯒𠨅󎳻񓞼򔨯򣭑󒼓󈴒󉎴󡎺񋉏񻸻󐴐󍋞򼭫𬎸񑏥𕉍񕑦𵅕𵊓򤤴𰈂󔘳񮖻󾵥򩥭򞾢򭦘񚊆򑠚񬚅򽪈𨆁𶉲򎄜󅬙󫾥󆉾񟥇𠁀򰄈񃌴󧍔");
inline void infer(const float*x,float*y){
alignas(32) float q0[16];
layer0.run<false>(x,q0);
layer1.run<true>(q0,y);
}
}
namespace intercept{
static constexpr double move[4][26]={{3,0.32,0.45,4,318,227,2.63,0,130,2800,0.22,550,0.01,345,320,2726,1520,298,1.12,0.38,29,4,0.49,0.1,0,140},{3,0.67,0.45,4,-40,227,2.63,0.0,130,5000,0.47,418,0.01,-400,460,1700,1381,298,1.12,0.38,103,4,1.4,0.69,1,120},{3,0.32,0.45,4,318,227,3.5,0.0,420,2800,0.22,550,0.35,0,480,1700,1270,100,0.7,0.1,29,4,0.8,0.58,0,120},{3,0.67,0.1,4,-40,0,1.0,0.0,130,5000,0.46,418,0.01,345,460,2726,1381,298,1.12,0.38,19,4,0.49,0.69,1,36}};
static constexpr double endMove[29]={5,1,0.05,4,318,227,2.63,0,130,2800,0.22,550,0.01,345,320,2726,1520,298,1.12,0.1,29,4,0.8,0.58,0,6800,0,0,0};
// Evaluate direct and rebounding options from the expected touch. Compare both defenders on each
// path before taking the most dangerous lane. Both players retain their mark by default.
inline Team screen(const Frame&s,const Pos&z,const Track&t,Team base,int k,int marker,const int*opt){
    // Once a shot is visible, check the actual contact and any residual path
    // through the goal. A touch alone need not take the ball out of the mouth.
    if(t.goal==1&&t.n<=std::min(s.left,6)&&k>0){
        Team pick=base;
        auto safe=[&](Team u){
            int goal=0;auto b=previewBall(s,u,goal);
            for(int h=1;!goal&&h<std::min(7,s.left);h++)goal=ballStep(b);
            return goal>=0;
        };
        for(int i=0;i<2;i++){
            if((t.q[1]-z.p[i].p-z.p[i].v).len()>570)continue;
            if(safe(base))return base;
            for(int a=0;a<16;a++){
                auto v=tab.dir[8*a]*40.;
                assign(pick.a[i],roundedAccel(v));
                if(safe(pick))return pick;
            }
            pick=base;
        }
    }
    if(s.left>opt[0]||k>opt[1]||t.goal==1||t.q[k].x>opt[2]||k>=s.left)return base;
    // Without a second defender in reach, avoid exposing the near post on approach.
    bool alone=false;
    {
        auto&mark=z.p[marker];
        int h=std::min({s.left,12,k+1+int(t.q[k].x/700.)});
        Q future=mark.at(h);
        double radius=opt[13]+39.*pin::tab.reach[h];
        alone=(future-Q{1300.,4000.}).len()>radius&&(future-t.q[k]).len()>radius;
        
    }
    constexpr int N=9;
    Q acc[2][N];int count[2];
    for(int i=0;i<2;i++){
        const auto&a=base.a[i];acc[i][0]={double(a.ax),double(a.ay)};
        count[i]=N;
        for(int u=1;u<count[i];u++){
            double phi=(u-1)*pi/4;
            acc[i][u]={std::round(40.*std::cos(phi)),std::round(40.*std::sin(phi))};
        }
    }
    // Aim at both posts and sample the walls independently. The attacker can
    // wait for the next touch, so count only part of our pre-release mobility.
    double peak[3][N][N]{},total[3][N][N]{},mass[3]{};
    auto lane=[&](const Q*path,int n,int r,int group,double w){
        double gap[2][N];
        for(int i=0;i<2;i++)std::fill_n(gap[i],count[i],3000.);
        for(int h=1;h<=n;h++){
            int j=r+h;
            double reach=pin::tab.reach[j-1];
            reach-=opt[18]*.01*(reach-pin::tab.reach[h-1]);
            for(int i=0;i<2;i++){
                auto&p=z.p[i];Q d=path[h]-p.at(j);
                double radius=(h==n?double(opt[10]):(p.cd<=j?498.:448.))+opt[9]*reach;
                for(int a=0;a<count[i];a++){
                    double m=(d-acc[i][a]*pin::tab.drift[j]).len()-radius;
                    gap[i][a]=std::min(gap[i][a],m);
                }
            }
        }
        mass[group]+=w;
        for(int i=0;i<count[0];i++)for(int j=0;j<count[1];j++){
            double v=clip(std::min(gap[0][i],gap[1][j])+opt[11],0.,double(opt[23]));
            total[group][i][j]+=w*v;
            peak[group][i][j]=std::max(peak[group][i][j],v);
        }
    };
    Q path[25];
    for(int r=k;r<=std::min({k+opt[4],t.n,s.left-1});r+=2){
        Q b=t.q[r];
        if(b.x<160||b.x>6800)continue;
        int end=std::min(12,s.left-r),start=1;
        while(start<=end&&trajectory.distance[800][start]<=b.x)start++;
        double weight=r==k?1.:opt[20]*.01;
        for(int n=start;n<=std::min(end,start+3);n++){
            int dx=exactTravel.first[n][int(b.x)+1];
            for(int y=3020;y<=4980;y+=245){
                int dy=exactTravel.first[n][int(std::abs(y-b.y))];
                if(dx*dx+dy*dy>=801*801)continue;
                int vx=std::min({int(exactTravel.first[n][int(b.x)+opt[8]]),int(std::sqrt(641600.-dy*dy)),800});
                if(trajectory.distance[vx][n-1]>=b.x)vx=dx;
                bool ok=true;
                for(int h=1;h<=n;h++){
                    Q ball={b.x-trajectory.distance[vx][h],b.y+(y>=b.y?1:-1)*trajectory.distance[dy][h]};
                    if(ball.x<150&&(ball.y<3000||ball.y>5000)){ok=false;break;}
                    path[h]=ball;
                }
                if(ok)lane(path,n,r,0,weight/(1.+n-start));
            }
        }
        if(start>s.left-r)continue;
        // Integer flight. A defender touching the ball preempts that step's
        // wall collision. Keep the pre-collision point for each contact test.
        for(int a=0;a<=1024;a+=4){
            auto shot=trajectory.shot[a];
            int power=(a&4)?opt[24]:800;
            Ball ball{int(b.x),int(b.y),-shot.x*power/800,shot.y*power/800};
            unsigned walls=0;
            for(int h=1;h<=std::min({s.left-r,24-r,19});h++){
                path[h]={double(ball.x+ball.vx),double(ball.y+ball.vy)};
                int goal=ballStep(ball,&walls);
                if(goal){
                    if(goal<0&&walls)lane(path,h,r,(walls&240)?2:1,weight);
                    break;
                }
                if(ball.vx>=0&&ball.x>1212)break;
            }
        }
    }
    Team result=base;double best=1e15;
    if(mass[0]+mass[1]+mass[2])for(int i=0;i<count[0];i++)for(int j=0;j<count[1];j++){
        double price=0;
        for(int h=0;h<3;h++)if(mass[h]){
            double p=total[h][i][j]/mass[h]+peak[h][i][j]*opt[5]*.01;
            price+=p*(h==0?1.:opt[15+h]*.01);
        }
        // Retain lateral braking room until we can see the real release.
        if(mass[1]||mass[2]){
            int u=1-marker;
            Q v=z.p[u].v+acc[u][u?j:i];
            price+=opt[19]*.01*std::max(0.,std::abs(v.y)-opt[22]);
        }
        for(int d=0;d<2;d++){
            int a=d?j:i;
            if(a)price+=opt[6]*(1.+(acc[d][a]-acc[d][0]).d2()/2400.)*(d==marker?opt[3]:1);
        }
        if(alone){
            int u=1-marker;auto&d=z.p[u];int a=u?j:i;
            double depth=d.at(4).x+acc[u][a].x*pin::tab.drift[4];
            if(a)price+=opt[15]*.01*std::max(0.,std::min(1400.,d.at(4).x+acc[u][0].x*pin::tab.drift[4])-depth);
        }
        if(price<best){
            best=price;
            for(int d=0;d<2;d++){
                Q v=acc[d][d?j:i];assign(result.a[d],{v.x,v.y});
            }
        }
    }
    return result;
}
inline Team cover(const Frame&s,const Pos&z,const Track&t,int style){
const double*w=style>=4?endMove:move[style];
Race r[4];
for(int i=0;i<4;i++)r[i]=meet(z,t,i);
int c=r[2].when==r[3].when?t.carrier:r[2].when<r[3].when?2:3,b=5-c;
int k=std::clamp(r[c].when==30?t.control[c]:r[c].when,0,t.n);
auto q=t.q[k];
Q goal{0.,4000.};
auto predict=[&](int j,int h){return z.p[j].at(std::clamp(h,1,18));};
const auto&runner=z.p[b];
Q next=predict(b,k+2);
Q source=q+(predict(c,k)-q).cap(480.)*w[12];
auto grade=[&](int i){
auto d=predict(i,int(w[0]));auto mate=predict(1-i,3);
return(d-next).len()-d.x*w[1]+(mate-Q{1250.,4000.}).len()*w[2];
};
int marker=grade(0)<=grade(1)?0:1;
int fast=r[0].when==r[1].when?t.pressed:r[0].when<r[1].when?0:1;
Team out;
for(int i=0;i<2;i++){
auto&d=z.p[i];bool man=i==marker;
Q move;
if(man){
int lead=1;
while(lead<14&&(runner.at(lead)-d.at(lead)).len()>600.+39.*pin::tab.reach[lead])lead++;
int h=std::clamp(lead+int(w[3]),1,20);
Q raw=runner.at(h);
Q tgt=raw+(q-raw).scale(w[4])+(goal-raw).scale(w[5]);
Q diff=tgt-d.at(h),n=(runner.p-d.p).scale(1.);
Q vel=runner.v-d.v;
if((runner.p-d.p).len()<1330.)diff=diff+(vel-n*(vel.x*n.x+vel.y*n.y))*w[6];
move=diff.scale(40.);
if(w[7]>0.){
Q s=source+(goal-source).scale(w[8]);
auto close=(s-d.at(std::clamp(k+2,2,10))).scale(40.);
double cut=std::clamp((source.x-w[9])/1800.,0.,1.)*w[7];
if(style>=4){
 double hot=clip((w[25]-source.x)/1800.,0.,1.);
 cut=clip(cut+hot*w[26],0.,1.);
}
move=(move*(1.-cut)+close*cut).scale(40.);
}
}else{
Q lo=(Q{0,3020}-source).scale(1.),hi=(Q{0,4980}-source).scale(1.);
double side=std::abs(source.y-4000.)/3000.;
double depth=std::clamp((goal-source).len()*w[10]+w[11]+side*w[13],w[14],w[15]);
Q aim=source+(hi+lo).scale(depth);
double x=std::clamp(aim.x,306.,w[16]);
double m=(source.y-4000.)*(x+w[17])/std::max(500.,source.x+w[17]);
double u=source.y-4000.+(lo.y+hi.y)*(source.x-x)/std::max(.35,-lo.x-hi.x);
double y=4000.+std::clamp(m+(u-m)*w[18],-1700.,1700.);
if(style>=4){
 double stretch=clip((source.x-3500.)/2400.,0.,1.);
 y+=stretch*clip((next.y-source.y)*w[27],-800.,800.);
 y+=clip(z.p[c].v.y*w[28],-400.,400.);
 y=clip(y,2400.,5600.);
}
Q p{x,y};Q diff=p-d.p;
Q drift=z.p[c].v*w[19];
Q brake=(diff.scale(std::min(349.,std::sqrt(w[20]*diff.len())))+drift-d.v).cap(40.);
Q sharp=(p-d.at(std::clamp(k+int(w[21]),1,18))+drift*w[22]).scale(40.);
move=(brake*(1.-w[23])+sharp*w[23]).cap(40.);
}
if(r[i].when<=t.n&&(t.goal==1||((i==fast||r[i].when<=2)&&r[i].when<=r[c].when+w[24]&&r[c].when>0)))move=r[i].accel;
assign(out.a[i],roundedAccel({move.x,move.y}));
}
if(style>=4){
    static constexpr int weights[]={36,5,5300,1,2,90,2,2,320,36,390,208,1,1800,5700,160,59,116,1,48,18,0,116,657,756};
    auto chosen=screen(s,z,t,out,k,marker,weights);
    // Choose only the goalkeeper's acceleration. Both players keep the
    // original kick decisions and last-step emergency interception.
    if(style==4&&t.goal==1&&t.n>1&&t.n<=s.left&&s.left<=36){
        int u=1-marker;
        const auto&d=z.p[u];
        auto&m=chosen.a[u];
        const auto&v=out.a[u];
        Q l=z.p[marker].p;
        float x[24],y[5];
        int idx=0;
        auto pair=[&](double a,double b){x[idx++]=a;x[idx++]=b;};
        pair(z.b.x/4000.,(z.b.y-4000)/3000.);
        pair(z.u.x/800.,z.u.y/800.);
        pair(d.p.x/1600.,(d.p.y-4000)/1400.);
        pair(d.v.x/180.,d.v.y/180.);
        pair(m.ax/40.,m.ay/40.);
        pair(v.ax/40.,v.ay/40.);
        pair(q.x/4000.,(q.y-4000)/3000.);
        pair(l.x/3000.,(l.y-4000)/3000.);
        pair(k/6.,t.goal==1);
        pair(s.left/24.,s.scoreDiff>0);
        pair(z.p[c].v.x/220.,z.p[c].v.y/220.);
        pair((next.x-q.x)/5000.,(next.y-q.y)/5000.);
        // Rank recoveries, but never give up a reachable baseline save.
        auto safe=[&](Team u){
            auto g=arc::initial(s);Frame f=s;
            for(int h=0;h<std::min(s.left,t.n+2);h++){
                soccer::Action a[4]{};
                for(int i=0;i<2;i++){
                    if(available(f.p[i],f.b))return true;
                    a[i]={u.a[i].ax,u.a[i].ay};
                }
                int sc=g.step(a);
                if(sc>=0)return sc==0;
                f=arc::nextFrame(g,f);
                auto p=position(f);Track traj(p);
                if(traj.goal!=1)return true;
                u=cover(f,p,traj,5);
            }
            return true;
        };
        if(safe(chosen))return chosen;
        keeper31::infer(x,y);
        Team original=chosen;
        for(int rank=0;rank<4;rank++){
            int a=1;
            for(int j=2;j<5;j++)if(y[j]>y[a])a=j;
            y[a]=-1e9f;
            m=original.a[u];
            if(a==1)m=v;
            if(a==2)assign(m,{-40.,0.});
            if(a>=3){
                Q move=a==3?d.v*(-1.):q-d.at(4);
                Q f=move.cap(40.);
                assign(m,{f.x,f.y});
            }
            if((m.ax!=original.a[u].ax||m.ay!=original.a[u].ay)&&safe(chosen)){
                
                return chosen;
            }
        }
        return original;
    }
    if(style==4&&t.goal!=1&&s.left<=72&&s.left>1){
        int u=1-marker;
        const auto&d=z.p[u];
        auto&m=chosen.a[u];
        const auto&v=out.a[u];
        Q l=z.p[marker].p;
        float x[24],y[5];
        int idx=0;
        auto pair=[&](double a,double b){x[idx++]=a;x[idx++]=b;};
        pair(z.b.x/4000.,(z.b.y-4000)/3000.);
        pair(z.u.x/800.,z.u.y/800.);
        pair(d.p.x/1600.,(d.p.y-4000)/1400.);
        pair(d.v.x/180.,d.v.y/180.);
        pair(m.ax/40.,m.ay/40.);
        pair(v.ax/40.,v.ay/40.);
        pair(q.x/4000.,(q.y-4000)/3000.);
        pair(l.x/3000.,(l.y-4000)/3000.);
        pair(k/6.,t.goal==1);
        pair(s.left/24.,s.scoreDiff>0);
        pair(z.p[c].v.x/220.,z.p[c].v.y/220.);
        pair((next.x-q.x)/5000.,(next.y-q.y)/5000.);
        int a=0;
        if(s.t-seq.changed31>4){
            keeper32::infer(x,y);
            y[0]+=110*.001f;
            for(int j=1;j<5;j++)if(y[j]>y[a])a=j;
            if(a)seq.changed31=s.t;
        }
        if(a==1)m=v;
        if(a==2)assign(m,{-40.,0.});
        if(a>=3){
            Q move=a==3?d.v*(-1.):q-d.at(4);
            Q f=move.cap(40.);
            assign(m,{f.x,f.y});
        }
    }
    return chosen;
}
return out;
}
}
namespace readNet{
static const Tensor<192,96> layer0(U"𖒄񋵡򼍻󨻩򶯏𠼃񎖕򰎽񲰝𛵄󠞫󤵯񓯛󳭾󍆾񂊽򡋏󣱝𕸫󄃏򃯙󦠏󍵬𲪽𜟈󻴄򂣻󮋇񣯑򨱖󍶤󧨽󙙛򋮷򋟋󭇬𲯖𒰼󌎱򌔼񥋨𻩎񱓛󭵿󚯁򼚦󍦡񎨽󫎶󓰭󆑓󐙱𒏛󙼚񍁕𱈽򻺹𛮔𮳃󧸽񤏑񱔟󍮃𐎽񶪙􋴠𻦛򠒣򬮿󘮳󌳛񄬼𞉚񛷨󿷃󤞥𜏜򡼀󌵢𧒽󈍻񛱘񧒣󤗭򂯝򛪑󋿊񨆽򌯬񋴇󑙛󂌿򛏀򮖀񋎘򍨺񶑸𳳂𞪋󡃒񏮿񱍰󍞯𗸼򽒨𛵗򮴻򼬠񈯀𗘚󍋮񙶽󞖦􋳔񕚋󕞓񒯔𗂢񍝎󈠽񫪗󋶐򝾳򾇣򚏘𫲔󌟴򂀽򭲋򋱊󶩛󞃩󇏒񕙍󍶛󷐼𔨪򛫈󜢫󩨡򗯑􃒀󍃜񒒽򪮍򛱒񪦓󟚂򲯁𘶝񍕬𼂼􇡞𳶬򔚓󖹖𜎼򇓟񋨹󲀼󺞦򓰢񣆓󜧴񔏇򎋫񊅥򣔼󓦷󃳆򒿃󁸮𺏃򁃄񊦼󲘼𺗒򳱜򀞃󙃙𰏂򩇘񊎣񦴼󽻴򃳮󞏓󔒟󯎿򀽯񌠯󆄼񽳎񓭙񭾣󂠜󡎣𚧶񋲝𘄼󨬅𓱩񭞓󜤶󣎧􅅂񌬥𼌺񿏰􃲅󂿣󈰖𵏋򁣛񋃹􏀻񌄶𣳮󖀳󁃛񕏆򰡘񌌾􂨼񈶣򣱚񙂃󂟺򟏍񚍤񌕹񓴼󰓷񃭝򲦃󏣫񓏀򂗌񊯓󄨼󒂕󳲕󎐳󐒈􉎦򏱀񌐓񘠼􃶍񣪛𭒃󝎤򔏌񵀇񋥆󝠺󠍥򳭉󊠃󚓴𸏀񳔭񋀄򄜼􅮽򳪥𳨳󍚙񫏇󟧮񋀣𴈼񯀂򓱺񫞣󞤕򐏋𶜐񌱨􍌺򖵶򣰂򨂓󚙝𠏆𗱨񌺩𼴺񼌎񣩇􁡣󔜱𤏂񚂴񌒙󰬻󲩔񃲊􊡳󒡊񥏅󐑧񌺖󧐼󞦞񃯩󵘃󐜏􇵟񯸅𮀠𠈡𢂿󿛼􋀯񞛽𳀡🇽𘃽󯬢󾄞🗐𛻿󰧓𑽀񢧰󽄀𰻱𓿯􀐭𚿞󯴅𵂰񀌱𛈲𰇾􃸏𠋦􇄠򀄋􆋀󠄥𮾯񠔈𠿽󯀅􈿿󟫸􌉑𐌐𔋏򿸊𕿟􀈀𕾀𣲼𘂏󀄌𘀳🬄𕿠񯿺􏾯󿼛𒀀𠼎𘄀񡄈🾰񁯻𣃯󏬂𕽯󁄎􍾯􀣮􍂾񰄀􇀰򡄃刟񰄇𔀯􏗿𗄀񟧯𐆐񠧻􉄑򣀃􃅱󣄃𕼿󟸒𬹂򳄏𔾞񾴘􈁰𠻲􅇯񡓾􏿡󟼛𘁐󢸂󫅒𮗵􂾡򃀜󡂀󀤠𡾡򁄇􎃯򾸧𒅜􁔮󠈿󢐘􌾐𲀘􊃐򀄂𑾐򐣽𑊏񮓴􁼮򡗶𕿐󀃾𚂐󯘄𓻑󯟳􀿿򟿱𠂡𯓾󸿟󰔄􈃐󿄆􍈟񿬀􍿠񃀣􇾟񿰋🾀񏯷𔂀𰀡𘾑𿨝𘀏󰄣􎀁𐔎􍁟󐠁𪆾򠇽𚻿󯻤𑆠🔐𕄢󱀀𓿑򏴒􋆟󑳽󩂾󁰏𤿭𠫾􇁀񀗭􃁿􁓧𓀽򿌆􀸰𠠇󥼭񽏺𛀞󐳫𝀠􁠅󵽱񿃴􄀽𝻽󷀠🼕𛾳🋸􆆀󭳷󣀿𰌆􌀁񏴃􀿡𱿽􌽀󡇰𙿱񿌁𕽰񞘍🇏󽤉􍾐񍸃󼁮󟘀󻀠񎯑𒾎𠌁󦾎򟃦󻁾񞬉󸄀𰤊􏄏񠣶􍸐򮇨𑺠𯰃𞂠󂇧􎾁󱓩􎸐󟿭􂇾𑰍𕵿􁘋𢂿񡗙󱾏𑯻󷄟񐿸𘹯𡃟𐀱🣫𔽟򟌋𦂯󯠰𜻢񀨐𕻭򏠣􄿿󯇭󧁁򍜄𡆰𿘨􅈐𯌧󺾐򯿷􄻟򀨩􊁟򯯸𑿐򿤇𒂞򏬂􋀀󿗽􎾀𠌎𒽿򐏵􎼏􀫲􏀰􀗾󸽯􏫽󱁟򏸊􋀰󿸀󿻏􏏝􊿰󏧬󺾐򠻑􈿰󏨉𑁿󞻺􄀿󞐒󾀐񏌂􋀠񟧸􀁱󯣐𖽀񢘎𖉢򀰕𓽟񟘀𤷾񁏶𰽲󐘙󢀏񮰥󨀍򲧰𐆭򟣴𩇾󾛰𓅿󀰂􎄿򡫶𪽐򞠪𚄁򟔤𘁿򾣢󹿞𮧺🁱񞀒󽿢𱀚􄁠􁟸􉸎񱟴𝀀🜕𠾒󰟔􅾱񟬟􃂐𡿪𴸿𐈇􍀀򽸂󵾿񿼋􊂠򟻵􌽠􏷷􉼢򡄒􅇠󰋻𑂐𢌑􍈏􀴓𢾯🳦𞃝񏰌𷾟󯃽𧼏󰐀􊀯򡗾𕾟󰜙🸁🸃🃯🼧𷄐港𞁢񱗛𮂀򍠋𕅰񐨡󰀁򞧲𚀐𐏵󻹿𑧣􃷱񂧽𗾱񀘔􎁾󿠉󳸠񠬝𨆞󠃽􃼐𱛪𥆐󠼂􆁎𿴃񁄯򁄅𗼯񡗥𾅏򯟺􆀾􏸧󯼾󿼗𛆐𐗵𓄣𐿡􈁿󿼏󽂞󱯶𐾟񱏷𐻀󠇲𗼟􁘆𙀡𠀏𺁰񐓐𒼱󀟽𑅐񾯻􏁀򁀏􏿁򀤁𓽁򂃹􏾱󏻺𪾎񀰂􌽀𐄀􋁟񀃾𒁞𿨃𐀑򰃾􎾐刂􍂟󀋾𒀏󾼆𔾯󠀂𜿠񟸂􍿰񀗱𘀮􏸃􏾏󀋨𕀱񀘀𐁀🴌􉁀񏻻𒀀𰼀𗿐񏌎𑾿􏇾𐀀𐄂𒀠𐴀􍁰󑛸𑾯󀏾􊁐򐀁􀀀󠌌􆁏򠯷𑀠󑌇𓿐𞳺𔆯񐏾􎻀򀜣𐁰𱷼𗀏񏠈𐂏󠋯􋀁򠫸𻂐򡌁𢁟򑀪􊾐񱃯𩂐񐋠𓁟򏬀𒂰򟃾􋿐񀗹𖿿򰧻􋿐𠣪𐿐𠧺􌂠񐧼􎀀򾌂𧿰𿻸𔿁񰐀􏂏򏻿􍃿񰀱𘃏󰏺𒈏򐏽𨂠񀛹􌀀񰋼􉾏򏰅𮿐񐄄󼼰𰈂󾀐򏻻𐀐𯻸𓄯򱿿􏾀𠐈𼃠𐛻𖾿򐰊𔁠󮰨𩾀󯼜𝾠򀷸􀅰򡐈𘃰𞸏𤂠󁀇𞀀򀏽􎃭񰸁𐾁𐘀􈽡񐼊𪁁򯯫𜸯󾨌𠾎🣹􎹰𐔀􇾑🰅󼁀񀔅𓃰򐈂𑺐𐜇𝃟󏸉𔁐𐃹𕁐񀄈𸀟🛼𒿠񏨄􏀠𰀍𑀿򐈃𐇰򐌀𧀟󿧵𓺿䬳􍾯򡐂􎂀𩐊􏾏󏷿􈂿𿄀𓿑񰗻𖀏󯐅􍂰񟻽𗂯󿻿􊀽󐤊􊀝񀄁𒿟򯴆𔹠󐋼􆷀򞀈𖾐🨁󽁀𿿻􍾿󐐆􃿾񟷿𗺐𿫛𕽰񠇽𐁏󠇣􇀰򿨎􉼿򱌀􈃀񐐓􉁰񮘂􌿰刈𒁏򰏾𐾯􏘃􏀀𰯽􍿠񟘀􍿐񐓽𐾾则𔀡񟳜𒀯󏬄􍿿󀌀𐺯󠐃𝽟󠻻􎀯񿴂􄿯􁔁𘀀𿇽􇂰𯬄𑀯􏬁𒿯󠌠󺀯󠄊𓿟󟻽𔀰񲠈􅿠򐌨𑀰󐄨𑀰񀈮𐀏򠄁𓽯򾴈𒾏󱼃𓿐🏲􊀱󏷾𓀲𰀅􎾀󀌬𒀀򃄁𔋠𠈦𐁰򐸢􌄰创􍿯󯗺𷁀񠀅𸃀򯰂𻿠򐟹􎁟𯬛󼿿񿛹𞉯󑤑𘿐񑌀𦂀򀨊􄆯󎧲𗽐򡇼𕋀򾴀􋿡񯃸󳿠񂇻􊾏𠐌󺽢󟯺󼀁񀐮𝂟󰀎🽑򡋽󸂰񍃺𱻠򟧝􉽱񠀑𐊀򐟿􉽀󀄐󿀾򢛙􏀾򝄕𥿡򰸃𱿰򲸛𬄀􍄜𱽢񍯽𜀁񯿧󧁍󟠛􃷞򠜉󷽿񑬓󱂠𿏼􌀐󂫬𣂁򠧾􎇰󾜓􃾏񎜆𿹌􏌪󤽿𰧶󬂏􀬡𘄠𿠏󢀰񐠊𚿢񞧽𭼡񀌆𘳲񰄀𓼎񠿵𘊡񯴁𐆀񢜪𓾿򯘦􈿠𰟺􊾰𰄐𚀿𯴀𒺟🻹􄊱𡸘𗽰򡴟󼾯򐈆􂀏򑜅𖹍󠸢𑃀𞷻󢂿󞸍􈿐򟻺𓿏󞏿􏿯󠨄𓿠𾻾􌿐񏻿􎾰𰌂􌀁󐓪􋿿󠋻𐆯󰀀𐼿󠌄𕂠𰓾􏀯𰌂󺀏󿋮􏁏󯛼󰿏󯿽𕀰𯿨􍀐񀌤𜀟􀄆􌀿󠋿􋀏󐓽􀾟񐛙𐁐񠠆𑁟􀏱􎿏󠌃􊃯󱓿𗽿󽫴𠻿󰔒𔀀񿗹􅿡򟷲𝻾񟿮􍁿񿄌􂷐𐐂􁿐𠯾𖽏􀫿􏽐𿬁󷀟􀟵󵻯񠤃𐾿󯼊𔽀󀛱𘀯󟬂𵃐𰔉󼁏򐜃𠾿򰈄􊿰򟸅􎀏􀴚𐇎󠜂𗿏񟨄🀐񃄂𓀡򟤇🁰򰐗𓁏򟸇𨀏񯴁𗁁񯴁𐾰🐄􎆯򟴁𗂱򀇽𒄠񐐉𗂮󰛺􇼰𐏯􋂰񏳻𑹯󠋽𓀏򐃹􏀟򠔄𙿀񀔀􅿞󯻴𗀰𰃩𐽀🯰𗿑𿧢􄻏󠏸𓿰𾀆􏂠􎿻𗀟򰻹𒿯򿣾􌅟񿼇􊁞򝜀𒀍󟴀􁀿󠧼𘻐򟼀𔁡󀌄𛿿򏸂𛾡😄􇄟󟧾􍽐񀓾🾏󲌂𐁀𐗹􎀠󟸈𠀰𠄚􅂟󀘆𒾐𐈣􄁾󮴇𓾰񏬘𗀠🬂􇿐򏗼𒀠񎣼𑿟􏴄𕀏󐣹􊁟򰄇􇂠𮄂􍀀񍈋􏀏󠏾𓀀🼁􎁠𿬂𔾑򠏲𛁀𠐊􎶟􀈅􎿐񰋽􆿀𝐂􌾰𿿼􂾰𝠅󭾠񍬅󯽰񟯽𐾿󯣙𒁟󰀔󶿐𿸎􍀀񠔈􌁯󱘈𑿰𐃠𕀟􏯱𐁟󯬙𓾿􀀂𓿀񾤆𐀰𞔄𖀟󰀀􋿱񟷽􍿡򐌂𕃏󏯸􍀯􏀃𓻯󏸐𦾠񟸀𔿀򯳾􌀠𿷽󲁀񯸄𧁐🨀􏿠🴂𑾏󠨝􅳿򠈉􃄿󀘬𻃐򎳶𫀏󞄃𼁐󰀝𜆍񏼟󿂞𯃏𖶯򀣑􍾐𢣴󴾐󠯯𫀰𰼁𤾲󞰆𲄿󁄟󽌁򰟷􇸎󿧣󵃱🴆󵄎򀤜𭇐񠐌𱿎󎃹𪾀𯓹􌽁󐌈𜼟򏴇𔄀񐇾𣾠򯗹𥾐🨂󱀢🼁𐀏򀗯𑂀𰈇􌽿󱔎𓁏􁌇󸿠𽧾🅏󰬂𗀀🈍􍽐񟻪􋿞󟯶􈀀󐻾𕿠󐀈𖀿򐘁𙀱񟐍󱂱򀯨𠆂𐌕𕿡򏘏𼅢𰠀𚂡񒸍𛅞􂈧󢃁򰈉􊃿񟈙𲿎򟘘𖃰󮻿􃽯󰄓𒂠𲴂􆿒𢌁𚀰𿏳𦾱󭔋𧀟󮗫􅿂𠌉🿁񟧴𬾀󰷳𒿿󯫴􍆞􁋺𔅐񁿽􇽯🀏􊿝󐨂􏾿𐘓𶿯󟬄𪄿󎘉􏹀񐄊𡁏򀴍􂁡򠏽𼻀󾯹🾯򡘖𯾐񏈊𯀠򟴪𔃐𞣦𚀟򏻬􋷐􀋥𠾱🟴𪅱𠧛𞂝򱣦𢂏󐃝𩼂𭬉􍄏󿄏𛇞󿄆􋂁񡜋𒾀𑨈𮺯񰸒𢿯򀗝􍃀򠌕𢅟󐘇􇹲񀳼𞹀񿬂𿀀􍨗𼂎󠐐🀐񱈆􃂁𯜅􉈱񀈍𞽿򑃿𱼀󀤇𹿟󠰏𔿟󰀙𙂡𯌄𡿀񠃱􊼟򐈂𠄀򀷿𔾱񿏽𙇐𠔀𖽯򯫫𐁐񁈀󬈟󯜤􊀑򐜆𕿐󐣳𦉀𐠊𚃯򏰗𜂏񰷵􀁐𐸐𬾯􀇶􍈐򀋺􎂟󟰈𐉯񠐁􁽏🷹𱂠𰀐󾿯󟟿􏽠򟷷𕼿󰟷𕁯󢈊𗋀󀏾𦾏󡯹𞅟󐇾𕁐񎠆􍾿򐇴􏂁񀀂𔀡𿴂𓿠򀠁𔿠򰄆𒂐򏿸󯺃𮈈𩼱󀇏𛃽񀃱􁇰󐧸􀂎򠈋􋽎󰷷𗀯򯐅𶆠򏬐𚻀򲸔𜃀𰛿𓅀񰴅𛾲󁘁􌆟󟈘􊃯󰧯􁼂𐘞􀻏󾛬􀿟󠗫𛽾򠀂􂇀􏣻􇿐𑜉􎹡𑘂􈄾󾧲𔀱񟣠􌀠󠔁􍀲󠏰􆀀񏻵󾄀񀰀𧆐𰗸刁󏰒𝿏􀌆𕿁񏬠𗿠񑄃𭁀🸀🻠񏼅􉾏򐠒𷀐𠀊𓄱񯼆􋀰𾘇􎽟򟔐􋾿򿻶􇀏𯔊􅀰📺􈁰򡧻􋀿􎋹󢁯󐴈𐁮򀠎􎽰򟻛􈿎󀬆􎀀񿫽𗻠񯤏𓂠񟓦􋵿񀜁􅁟򯔀󫽯򿤄𫶰񎿽𐿮󿠂􂾐󢇝󽆂𞨃𗽟🷦𬁟򏿺𐀀񬼟􌽽򣀃󤄯񀄑􏶯𯈃𮵰𰌇󫳿󾏿𕼿􎨊􉺾􀛧􀉀񏻯󬾯򽜢𔽱󞄉𵂏񾫶𠁁򾛭𝷀󠻽𓿐򏼛𚄠򟐉𮼭񎴆𕃠󠓸𖋿󯧽􍴠񐏪󵁰񁇰𤀐򝄃𝾁񾘄󺄏򯤇󫽠𠧶􆽿󟧽􎺐𯼌􆁿󏷽𘻑񏸃𨼐򂃹􅽾󎬂󹽟񯼕𚻡􏄈𥂀񏜅􎂏񞯝􆼟󀗴􅽠󐫽𱿿󰠃𤾏򠐀􎇮򁛶􈉟􏴈􅂐𾬋􂾿򟤍􋀞􀐁𧿿򟻩🃯񯌟𧁏𯻨􊈰򑜈􏁠󑛸𓿮򁘇󱿁𡔃􁸿񯄜􍂐񏈋􋃟󯣿𒃏󠗦𔺟󿀌􊀠􁻻𠀐񎠈𖂰𑸄􎀒򰔙𓿞󮼤𱹏򑰅􏂯򯓸𒈟񞻢𙁟򠄐𔻰𠓴𰁀􁋮𥿀𱜕𭁯󟋮𠄀񏨌􍅿󯄧􉼠򡠖􎇰򏰇󻋭𑤆𓀎􀘗󵀾󰴠𓼁񮷰🀁𒃬𷁟𠴋𐿿񟸅􃺯򡜏𐺽򠀋𐅞𰃻􇂡򀈔􌆮򯤀𕇞񏤎󲉰򯗛𗃯󐇵𖅟󀏕𴂏񯔂𸄀𿴁𙂞󀰀󟽿򯣝􍆓𐀚𒵰򞈃􂿎𾷛􈃁򯷫𘽯󃀅𚄠򌿠􎵂𡀝𓻀񟀕󺀰񎰊𝇎󎣪􀻐񢌄񁂽􁈅󺄎򰬁𝀰񜼄񁆏󟇒􄹽󾈞𮿐𱠮􎀁󟟪𜼱􁜅𞀠𐀅𒾟񿘔𓂀򀔂􎆿򯤄𨿐𯘇􋁀𠓽􇁏􀗷𓼰񠠩􍂰𰋾𑾢񁘒𘼐𰐂􌿰🻻􋆯󀬄􇆠񯘐𡿠򐷿􇆰񠃺􌀿􁿵􂿰󿼆𘁐󐔌𛁏󿼀𗁁󰷽􋂐򿣽𓂡񏜃𒂿󿷽􊽯󠋿𞸰𱏶􋂏󰟵𥁰񿳾𳀰񏴅􄿞򐔊􉂟󿸖􌁀𞻮𔁞􏛯𖀐𿤂􄀀񎿻𕁠򿴡𒀀🯾𖀿󀏺𐀀􀯭􎁀񂐀􅂀🔂𔀀󂓾􊿯󰌆𒂐󟸀􌀿𠘥􆾠򿰀􍀏񀳻𙈿󞰕𧁰𞘅𕂏򿳾􌿐񟨤𐄯𑬎𨂀󿜄𩂏󑓾􋁟񏘖󺿏𠗽􈂀𯴈􃁯󀴊𓃏󐐟𙿑򏧭𗿰񐜏𓿀񁋻𘿠񞼂𐀀񟼂󻾀񯿻􌁀󀇶􏻱󠌁𔾰𑤦􍂀񿇼􊁐𯳺𽂐񏸋𕀀𰈅𓀟򟼊𕀿󀄂􂾟刞𒀿󀄀􆽠򏼃𑃠𠈈󯀀񏛶󻁐󏴀󼿰񀫳􋀰򐯠𗁰򰇚𙺰򐌆𗃏򰘉𓀿󀀅􎅀𯷺𚀟󟧒𐿠🴀􀀎􀐂􍾝񐏾𐀰𰌑𑷿􏸆𐶾򟸃􋺠񏸃𒀀򿻵𕾮󀯻󠂍𑓾𠷟𐰯􉇟񾿮𤃮򒣗󱿮񐋩󪾎򲔉󳽝򠤉𚿯򀣱󽷽񞷳𖴑󏀇𢺣𞌂􃺍󟴀􍾁𯏻𙀏򁷱󧿽񠓱𞃰񡟻󦾿򟜋𑽁򎸡𐀿𯇼𗀞򏬀𑿡𠘁􋿮򯰁􌾯󰋺􇅰𐇯􆆟򯃾􊽐񰃸󭽀򿓼𓽯񑇷􄀮𯰁􋿏󏜏􆀭򐌂􈁝󐏺𗾟󿛾𐁟󍣷􂿯𞻮􂀠򿳸𒀏󮷦􇁰󐈚𒁢񏓭𓻏󮄔􋂏򏜌𤆯񟄔󶃢𠗳􁽯󡬛𰁞򏋾󽸯󰋺􇽁񑠇𘽯􍜊𐆎򟌁𦿰򁏧􋁰񾳽𦃿􀜌𕽟񟛳􌼠򰳢􉁱󎿬􍁰𐐂􃾿󐋻𐿀򰐎􊀿󏟡𞁯򿧕􉾿󯛾􈀐񭐎𒂞򽣻𩅀񿿰􏁐򰠇􎀎􏷾𖽏􏷶􍀯򿛼𓽿􏗳󭼠񐋨􎀮򯠍􎀏񐓼𠂟󏘃􃹏󿤄󲁯􏣸𐾰󟷶𡾟󰠄𛿟񏷹󷾠񟔁󯾯򰐈𔾟󰏴𒿐񏤊𗺀񞼐𒿀񎳵􏿠𿐃􊅱񟻼􊾿􏬒􇂡񯸃󽊰򟼈𝀿𠈇𐿐󐓿𠂐󏣴𗅡􀨄𗀟󏯴􉂯񐨆􂿟󠇿􏃐򠇽𗅯󏷾𒿐񯬉𘀏󿻿𚾯􏷽🀎񠈀􌾠🋲𑿿󀐩𐿰񏴂􎹠𐠀􅾐񁐀𙽰񞬃𖿯󎴃𒁟􏛺􏂎򏯿􁂒𾼀𗿰󐌆􍿯􏬃􈂁򯫿𞻞𐇺􏁿𠃷􈽱񏷼𡁐򿘄􂈿􏨋𛆯򭫬􄂁񡼅𙿀򰄀􁂟򰀔􏀰񯧼􈀠񠔌𑂞􍿽𕻎򠘐𥀿񐐎𓾡𠷿󺼯򠘅􍹠񠏸􌾟񰠁􈁏񐘁􎀯󟨇􋁠𮔄𐂠񀧻𑀰􀿽􎿯󯸃𑂀򏷼􍾀𐜁􍁰🼅𑁰𰋺􋀠𞜌𘂂񐀂􉽀񂃭𓿠𿻷􁁿󰫿􄿯򰟸𐾏򠔒𫀠񀀐􎿐󟰃􆁏􀻴􄁏򠧹𓿿􀗕𚂯򿧳􍁀񏬀􍀠𞼅𗾿􏳱𚽿񠐌􉿞򯘁􄀰󯯯𔁠跰􌀯󍜆􄵿󠃪󮸏򯨁𞸿󟻸𑂠򐏯𦿰𐣷􎻮􀈄𝿯󠔅𓼑𱃭􋼮򀨖𧃏򏓱󰾞󰀂𢃏񐼂􏁭񐬃􃀠𮤠𕻟򯏺𸀿󰻿􌾀򰧹􊀡𿨀𒽿󮴇𤼠񯳴𗅐񏰄𐄏򟰓􉂠𿬔󺿐򰿢󺴠𭿬𕾿򐐃𓆏𱨁𕿡𑌂􍵏􏼄𘷀񀣺􍿯󠰆􈿯󰛱󾿰񠠂󴿯󀯽𙁟򿧷𔾐񟯥𗾠򾿬􅽐𠏷󱿟󿛻𓂾󮫵􋼀𠇲󹿟󐔂󶁏򯫲􏁽񭘀𜿿񟼇𓀿􀃿􈂿񏇻􏀏񀛼𞂁󐠊􂿏򯸅􋂯󯰀􏃀󐃿𒸿񁟼𐾏򠌀𛾐𿻾𓾾􀣾􈀑𰄃𐽀𿘈𐀿󽻙􂿭󰘄􋽏񿿻𔽿󍏻􇁯򾸀􉁐𯛻𒾐𐃭𑂎򟻿𓀀𞰋𓊀򡘂􈃐𐋿𒃰񎴀𓾠񀸁𐁲񠔪􈁀𠫲􋇀𯼃􂃀𠔂𞀿􁬈𧼀񠋽𴽁򿛷𘿐񞬄🃀𯳵􍹏󠋸􇁀񀈪𮀯򠌋𗂠񠀓􆼯󾏷𓀏󟧭􉾠򏗤􅁏񰀎􎁏򐛾􎾟񐻸􈁰򍠀󽀿󯫹􀀽󀧳􋀍󠛹𒺾񿋹􌾿򱋳𐅐🷰󶹟񐃽􌽏󏯶𐿿󀌎𒾰󏃾𡹏񿧾󤿿󟧵𓀏󏤛𚀰򯤃󴁏󳀀􋁟򐧬𢾐񠐓􋂯􏔗𙀠𐔥𐂀񿠇􏁐񡰁𕁞󑐃􈀿󠴍􅀐􏫾􍿿񯔘𒿠刓𜂁񟘀􎾀𾷻𓆯􀜀􍺯𿸅𑿠󀐅􋅏򟯹􂾐񠗦𑃀񠓽𔂰𠛯􆸰򿴇􁿾󐰐󬂿󰏺󬾱򿻺𞂀򟛷𒃯󎧢𑻁🃲𕼿򠄅􁂐󟸂𑸾𐜁𒺟󐤂􏾐𿷾􍁟񯻦𚿽񁀀􈾍󠋸𑃟񀃻𒽑𲋺󻅞􀈊􄃐𐣻􎾞󀿰𧀏󾬝𞄟󟐒􋀟􀈐𡉑𡳺𑁡𐏾󤄯򱨃􌁠󐀎􍾡񏈒𓀟🌊𚽏񏷱𗽀󠨄􊵁𯫫󲁀򭗤𕾯񑀀􇾡𾼈𧽞󮫾𕼿򭔆􍹯𿜄𚺐򑌉󽀭򯃫􋂁񡀃􌽡𰜎􄀡𐋺􍀀𰜃󟂐𯄈􉀀𾯿𐂟𐄔􄿟󿼉󲃀󠋽󧼟򠐊􄀰󟸆𑀰𯬘􅁏󟣛𗿯􀛼􎀏𰀏𘾿𰤃􇁠򟘗𗂠󁌊𡀏󐨃𕄠󮠠𓄟󀘄𑀰򰻷𛂐𐼉𛂞󰔚𪇀򿻨𘼿𯀂𔶱𐓝􉽟𑛹􊻿󐨍𙄠񀌐𯄯􀟾𷾞󒣾𞄟󿯰𗇐󱐐🾯󠃻􊃀𐧿𫿟򐫷𝾏󰓹􈺰򐠫𓿠𠟧𓽿󠀈􀀏򠴊􎀰𯄂𚿰𠼉𬂐򰀛􈿡🴉𬈀🼀𡿟񑄅𙿐񮳽𕁀𠻿𘾮󏿼􏊀𰼃𒂞󰓽􍃎򟷏󼁏򟘓𤀐򎴈𡀀񯀄𣆯򟛸󺻁򠏲𓷐􎋩􊇟򀐌𖄿򠴘󺹳𢜊𓹰􀓻􂀰񟓼𠅢򿏹𔽀򏔊𛴟򰴁𔄮񱯴󽻲􁏟𙂁𮐈𐽀𿛶𥽟􏻸𐿑񐻿󳃏𐗽𨹀😈𓀯񝳼𖈀󀄀𕋐񂻼𕿠񿏭􉀑𰜗𞁐񯬀􋿏𱠏󾂠񀔚􂄿񲃾􏾰򐏨􎿯𿨗󾀰񏿹􏾀񡷻𐾐𰬃􍆯􏯶𒀏🣩􉾐񝘉𐹠𝈀𑾐򀓽𖀎񀄃􇿁𯷿󻁁򠀃􄀀𰿱􅾏𐌀𒷟򯌍􏾏򞇾􍁀𿻺󰽀򏀈󼿿񾨄𕿟🏽𓁑𩐊􄀯򯛔𓀯􏷫𐁟󏣾󷽟񰤂􎀾󐘇􂅯򞛒󽹀񱀙􃁎𮯹𑇱󠃦𖿁𮟲𛀰򱤧􂼭򐀊􎀟󰇐𷿾𿄐𑿟𐫷󽀟񐋞󨹐𢳢𑂀󠳦𧿟򁄊𖽠񰗬󤾠򢋻􇼠񐀕􂻐𐀊𓁐񰜆𢁯󰔉􈿐񏻽󰿐󀗶𓁟󀃞𝿿򟗨𗅏󀧾􆀀񀣳􎀐򯔀𘁮񯰁󮾟򰿱𒀿򠈃𝅘𝅥󯷰𔁐󿏽𑻀󰌌𑶟񟴅𕷀󐟽𐂠򟓶􏀯򐣿𝀐򀓸􍾟񏠖􊾠򟬁􍉰򀔅𤿯򠸋𢀿󱟿𺀂󟻳𙿐򐘗𖂠𰇺𒾲񲄆𕼯􀠀𷂏􂌅􉁮󏫽𑆟󮤗𠾐󟓷􆄭󱫴􈿠􁓷􃿰󀇿𓀰򡌎𖀰񿸊􍿟󡌄𠁑򠇹􍿁刏𓃏󰋶𓉏􀃺𐴰񟤀􍁏󐜃􌾐🯻𦀏󐋼􃁁𰘃𒁰🼑𖂿󞴎􊀟𯰙𓀏󿯸󿀟󏠄𒀏󮿻􎾐🔃𑂀𰀏𐁂𑇰􎀀𿃺􎅐򀔇𘿐񱋾𔁀𰈃𜀏󏼂􎿯灷􇿐𠜄𒊎󟫹𞾏󿈟𝅘𝅥􎸃𖃓𠓾􌿀𠻯􎅐񀨉𳁀󟌃􅁏󱸤􏾟󯬕𡿠𠠋􍀰򏴃𖄏󟨂􎂿򠈂𖿲𠋢𓾀򟧩𚀯󱗶𑿠񠬇𒀏򾣾𥺀񀋽𘀡󿣶𑻏󠌃𕃠񁜡􈁑𐗾􌹠񯯭􉻠🧺𖽿񠇼𘿠𐈂󽁿󯬅𞀀🷾󾀏󐃿󾁐񀘡􋁟򠘐􊀟򮃺𓀿󯼃󟀏񐈁𑁎򱄙刁񟻪𥂀󟷸󹻿􏫶𜿿𠰈𛀀񯏺𗁐򀸟􂀠񟣽𠀟󠄀𑾑𡔄𡿰񯧾󮼰🧼𝄎񱀁􏾀򠣵􍾟򯜄𣀿򯫽𒀠򯿱🀏򰌁𒊀򟷽𕄿󯻶𫀰𐈃󩀯򏫺𗀟򯳧𑁏񰛢􏿟󱘆􋊰󠛰𱁐𾟾􌻲🬀𓃟񁋽􌿯󏠄𑾝񟧾􌀏񿯽𐀒𿠆􆀯򐓽𓽰򱘄􅃠򟷵𡿭񏤊𞿑𯏷𠋀𰗭𷈐򱔔𐼠񠔆󿃡򰜁𞆀򰔛𴅏򡤚􀅟🯻􄅀񯨜𙁐򟰋󺺠򠌞🿰񠇵𔃰􀋼􍀰𽬍􆽯񀬌𕿀򠷴𔃎񿛾𘁠񿋼𔾠򡈋𒃯򒤀􌾏񌿭􀃎򟼄􍷁񯨣𦀠𐘋𠁿񟨅𙂏񰜆𖄟𿀀􉼭􀀀𩁰󁤊􃿏󰔏󿽯􎳻𗾐𠓤􏄯󾣯󤁟񰀡􊼐񀃿𭾏򞷽𒿀𯻱𕁮񰏿􍁟􏐃􎾟󿠃𐽐񠃽􈾐𐠇𦁠񰌄􁁐󀋽𕺿󠏺󺁯󿬙𔿏򮣼𘂯󯗽󤽐򠀓𙄐􀘌𝀯󮳐𒿎񯘂􏁠񠬁󰀰񏫾𒿯𰜏𞿯􏯽􇼠𠌃􅿠𰜌􊿀🼔𛾐񠃭􏿏􏇒􎆁🨃𘽰󟸁𝾐𿇽刟󰃼𱃰򠀃􎿰󿋺𜊰񰇿􅾲🜂􊿠􀯿􇂠񰃻􈆞󰐀􎼏򿴃𔼐𿨃𒀰񐔍𐺿󏼄􋅏󰈁𔺠򀄄􈾀𠀅󣿀港󿿭󏧹𓁟򟿭􈾯򐛒􉀀򐋳􏿟󏴀󣿀󞘂𐶯𾨂􏹿󞈅𑁏󯴄􅼁􀏵􋀮򝸃󿿟񰄅􎀠񏴃􃹿񟻴󫹏🀄󫿑񰛾􂁰񰏽􂾟󎟦𪷎񟯷􈋰򟯦𥂡𿤃􀄏𿳷𲁏𮳼􀻏񀬀􈼟񿐃𒼐🣫􎈾򐋰􂁁񿻵󾼟򞃼󢂏󯌈󾅰𮀕𨾐񮨐􂼐󿄇🽑񯘆𕌟𑃬𤃏򑓨𲁞񀇫𷶮󒐐𽻡󯇙􋂎􏤞𻿢򠬂𚋰􎸕􉆮󾷲􁸯񰜇􌃰𐳝􇹰񰃽𱻁𑔆􋿏󮻐𩁟񿴫𧻲򰗽𕻀򐇽𷿟񠔀􊿏󿷦𔿾񐻶𐀟󏔄􉾐𐀅𐀠񽘄􈽿󭰉𐂀񠄅􃀎󀏹􎻟򰓽󵾟򯘀𓾟񯛼𚿐🨈𝽀񰋲𡿀򐜈𚀯󯣨𓾾󟴅󺀰𯴄􉁟􏫾􋀿򐴊𜁿󯷽𴽐񟧾􉀐񀴁󿀀񠈌𝾏󿟶𖿐񿃳𗽰􀐇𛿰󡗽𘾰𾣿𐿀🬀􃅰򏻮𐀠񯣵𨄮􀀃􂾲󯰀􏁀򐤀􄆀򰇽􂄱񐃺𐀟򟳽𕽠񏬄󿿐񐈈𐁐񏤂􌹐񀏼𒶿󰈆𔼿􀄇􋀯󀄂🁁󿔃𓿯󯼁􍿯򐏝􎿀򠯴𒃟񿨂󣽰󭌂𓀐򎄂𒽏󁟻𔿟򰌀􊹿򰣾􉀟󾀃􅀎񏬅􎾰𮴆􇂠𯌀𖿿񐧺􀄞󐃻􍻿🧽𜾰򠋭𤀿򀃞𜄰򞐃𓃠󮯹󯼿󯛭𜁟󮬈􍽐󏳻􆺠񰟯􃀏𾻮􎿯󑛺𥂀򰔁𙿿򁧹󻻀🷳𔁐񏣽𔾀񟨀􆂟󠼂􋁟󢇳𐽠񂣼𘂠򯷻􍿡򀟺𐁑񏷿𖸿񐃽𢾰񀈀𔀿􀐀𕸟󐛽𑽀򀼙𚀡񏬃𔽞􁴖𖿟􏿼𬽰𿫾🂰񟰗𚿿􏗘𝀯􏻫􊿰𰃱􍿰򀏻􎁐򀄋𓿠񏳤𑂏􀃩𐿀񠃱􌁯󒄇𒁀𞋹󱾯򀈀𕀿򿠀􉁯𐃾𔾏񯼏􄀏󠇻𙁯󰌋󣾿򿳶𓹿򠌅𒾠🟦𜂯󿛽𦀠񯟿𔿐񏷾𓾀🣵􎂀񀌛𨂏򟀀􎿀󏫮󨽿𡘁𕀏򂓜𨂯𡓷𢄿򐌇🹯󟌀􌀏𮬕𜾁󐗷􈾏􏌇𡃯򿧿􆺿󿴌󽂀𰰍𹃱𐈉𒷿󏐃𗾎򏴎􈻑𐇶𐀀󮼇􇄐򯴁􏿞򀀐􍊿󀔏𕂯򠓼𧿞􏿻𯾰𿿠𒿏򢫿𔂯򡐋􊂏󯣧􋃀𠻽𜅱𰀄󸀐𠳭􂾐𯳼􍁟򰄊􏾀񐰐𓾡󀯼􅼿󎻿􊿟🷿𓁞򀟴𖂟󮟿𧄞񰛺𛾐񀫹􏀱򯛿􊸾󐇭􄺀𠋾􄼭򿃺􄺠񟘂󷿀𾗽􄾏𠬈􄼠𯟽􊁟𠧮􃀿򯋲􍾿󐏬𗽰񟿹𑿯󞬙󺺿𯸈𓿰򠟷𓿿񯯤􅼠񠛻𐵾𾰏􏻡𰇫􋀿𰿾􉀟󰧱𠄮󿛺󺂂𑏧󿿱򂔆𑀟򿄊􀿰񾓡􌼏򱬅􃾀󟸋􆁐𯋸𣁟󿼘𔂠󏨅𐀿󿯗󿼿򟠪󲾰𰏛􌁏򠘃𝽐򯔌𓾿􏸚󵿠𰔋􈂀󀇵𐿿󡐅􁃏󠘆􏀾򠬀􎅯󀄄􆁱𯴄􎁞񏼅􇾠𰃲𤁰񠔀𐿞󾰢󼽀𐓼𐾐񰟴􊁱򀃻􇂀񟷱􊅯􀈀𠾐𰀂􀀯󀏛􈾟刂󭀠񮋹𙾿񰄄󯁏󿓽𒁯󰋥􎿏򟻛𓴰𠧻􆾯󁋾𕁐🼄𜀮󟸁𔀐𿷿􎀱𐓿􍶐󀄋𛾠񏃶𡿐𐜀􉻰𐸃𓄰󰼊𓁐񐋶􉾰🐋􄿏񿟷􈇾􏿪􈄐𿴁􍅀񿯻􌿿𿰃𸾏󰏮󷿮򀔀􉿠𠗰𐾠񀫰􏿠🫷􍃿􀈀󼿰🷽𙼂🨀𓁐򯜉𕾐򯌈𒀰󰓼􉿑𰤀𔀰򐀅􇿯򯘊𓼿󟣳􀀢񏻽𙀢🨊𕿢𰏰𐉠򐏺𡀠𐨂􆽰𑀇􄾑𠛿𚀀󟴅𜁏򟣴𖿐􁋾󽹏􏌪𓂟𒨥􆾁򠏞𣾿𯰊𕃾󟋵􏿯񁜣󿂿󠴄𣁯󡋻𧹽󞜁𔾑𮸁𓷲𡰍􃾮𝌇􊅳𮃭𓆁󰈁𚻎󯜚󣀠򱏿󴁐񲻶𠾏򐓳󹇿򱧬𣹐񿈃􂂿󠨕󠃏񠨀󲼐𿼁􎽏󾨡𒼾󠜀𝂀򀔁𚸿򀋹󾽀񎃳􈽏󯓽􇂎򯷻􎾀񰈗􍁯󯐇𛽯򀛰􎹰𝔈𙀰򐄂􉿠򏴁𓀰񯤊𙾀🴝􍿀𾼁𕿀򀟝󶀰𠋱􊂯󿣼􌄐񰇷𯿯򯫿🃀􀀂󾀠𯫼􆼾򡇽􅿠𰀁𤹰𞳸𡀐𐗿󵀰𿼞􉺿򿈂􋿿󿃨𘺐򿿽􄂏򿇿􁿰󑀇𐾏򯸆󢀟󟬞􋀲򀈉󰈐򯼁􉂁𰋼􎾿򀀀𐇠🋾𜾰𐋻􎂀𐓻􋾯𐤅󴽠𰈀𖼿󟿼𒁀񿜄􎅯󰤅󩀰񠈀󬾿󠄃󣾯𐄆𑀟󯳣􋀠𐌆􊿠𿛪􍾠񀃹􅾐🟿􏀀򟿵􎁟󀛥􄽰񟔃𞀿򀈅𒀮򀴀􊀭񯫵𑾐򟯷􍀾󰻷🾏󎠏􍼎򀃵􈾿򞻵𜋏󀘜𘊐𰀓𐇿򯤓𴆀󰜅􋂠񐧿🅠󟷹󟈯񏔃󿿰񯴌𛹰󟋞𜂏🣣𗀁򠗸􊂎񭷒󲀀󎃱􊽞𯸆􏼐󽈗𖿁􀏮􀺠𾧺𓅰򰼈𔀐񞨁𑀒񑇻􃅠񀴗𜁲򟌞𞼿򡷼𕄐𞿻𥊿󾧪𦂮򰴁􋿽󰇵𳾐򑔃𦀿𱔍󼃿򯃿𒾠󱋺􏾟𞯻􇻠񏿻𐆀󯷲󺂀򐏼􆽀𿟢􎂎򀔣􍾰񰟖𒿯񠀃𜁟򰋸𐹿󽬂𛿿󿷸𔾯𯼁􋿐񟤉𝿠񿿳𑾐𯗸𐶠򐏭𜀀𠌅𑹿򿟾􆄀񿳵𮿟񰈀𐻰􀄃𤿀񯔁􈾞򑇯􇾰𯫼􊺠񎿳𖾠񐣽𞂏󟰞􇻏󯠨𗿯󿗱𗋰򯗴􎀯򠷼􅁐򱈄𒀿񯤅𔾰񏣹􍁟񏴊󪺰򀄃􆃁񠈂􉀿񿼃𕷐𯓿𗀟񐄂􌾯󟻻􏾿𠰀󬾟󀇼𒃿􀋳􍼀񏼂􏶰񠤂󬀰񏻷􍁰🼂🿀񯨀􆾏򐋺􊁏󀋞􌀰񠳠􈆟􏿼􈀟󝣾􌹎򟃾𐽿󐫢􇽠񯔀𛁭󟬇𑿾𑀁𔀝𯳸𑿐񀈀𜼟󯟾𘽞󰀁􆀯🳺𓁏򟸆𑂀𐴀􅈟󟷫𓇐񏠐𘀟󀋶𓁿􀄅󼾱𐗫􌀯𯷿𒾰𿨃𐂞񰷵􍂰󿯚􎾐󏬔𓁿񱗷󿀯􏠃𙂀𑌅𑾯򿐃􅀮𯟽𓀐񟇢𔿏򿠃𐁟񝬉𒾢񏓫𕾠󀃽􍼎򏸖𗿯󿳼􈀠𮸃𛻠񀣾􈾰𞓻􄽾򏸅􆾰񭣟𜿐𞬐󵂰񟣾􃁰𿿽𐽐񀯬󱀠񐃯𒾏򠃼􊃀𠧶􎿠񰓤􍿟򯿖𓿐𯯕𕁏󍨀𑿯򝤅𑀀𡏼󤀠򯧳􎿟򟿽𐀾􏰁𖾞󯇞𓿀𾟽𑴰𠃤󻁀𠓶􍀮󿯻􏼟󰘆🿀񿷿𖺰񀄀􈿯򰟵𕿰𠻪􈽟򟷿𙀠񏇿𰽯򰠌󡀐󀼃𒃟📩􎀏󯬅𕅢🳼𘀿򎻽􎁏񰿾𣼐񠛻𖿿􏴈𘼐󐌋󧺐󟰅􁀾󏏷􆾲񀨒􁀿񎟴􍇟򰀊𒂐񰣿􎿐񡃷󮾏󀌄𔃝􏼀􁼏􏻿􎺐򏸊𵾟󠣸󺿐𿧵􈿁󰏺𠀿󯓿􏾟󰓩𐁐񐀃􏅏󟓽𒀠📭􍼍󏼀􈃰򑗺𒾟󿬇𔂽􀓶􇂁񡋼𔀿򀏴􎁏򯀆􈼯􏟵󾾰򏸅𐀁񯼁􊿾򀔅􀺐򏤇􎅏󰓿􏵿󎃸􈽠󠀂󴼟󐔈􍾯򟫸􍻍򀟸𘷿񟴄􍀮򿨝𖀟򯳶𕻯󏃦􈁰򏘅􍀏󠫰𒁀𯋷𓀯𠋷􄃯󯠀􅇰򞿹𔹏򮜅􅂐󭷾􏀀񠈗􂀯𠤄󰿁󠳲𝄏񟈂􉿐򀛼􍹟󱬌𒼠𰿾𓾿󰗽󶿐񰳙𞀁񯋷𡼟󱻽𤿯򟛿􄾠򰳬𵄠򐀍𜀯񿯸𙼀󠘃􉀠🷴󯿟񯴂􊽰񟠇𕀟󡻸󶿟󑀃􎿏𐨂󿿟󀈂􆺑🳸􇁁񀌃𐽯򰤜􋿟󏬃𓀯󰤅􌃀𿿻𚾠򿯱𐾰񀀅𫀏񰀈󿈿󯰂𐀏󯘂􋽐򯴋􄽟󏌆􆁟󯜈𛁯󿴀󵿐𐔀𒿐󐸂𙂏𯳺􃴏󞼃𡾏򮿷􇽟󎓾􄼟󾻾󧽰򏨐𖼯񰀀𒷿󏸁󻃠𯃾􊽿𯸁􇻠𠀋􁷏󟜄𑀟􏣾𝀏񟤂𔃿󏿽𕇠󰀏𗿀🫾𢺰𿯼𞿠𿨄𣀀񏷿󿁝򏌀􌄏򏓨𔄯󟸃􏀐𑸋􎸟􀛾󻁰񎔁􅾏󐘀𓃿򿻺􏽟󠈄􏼾򟟿𑁝򾰀􎀡󟸅𗂠🏻𔅱𠋵􂃒񱛽𐄾򯈒𓼮򞷯𳆑𰔜􇺡񑬛𜀏𐬤󲋳𡀅𱆏󰤎𑃏񐌑𔌎򏘎􋁀񿘕𝾑󐰀􈼁󑜅𗁠𿣿𠺂󡬖􈇟󑄣􍇑󑴃𘾐􏇨𝇞􏓳􁿏󎿺𑃯򐏷􎅂󏈀􌼯򀀇􍽏󯷿􌽁񐇳𗿀𐀉𓅟򍼆𗿠𿸌𜾟󑄎􃂏񀷾𰼎󐈕􂾿󢴋𓿐񐄊𝄐񀣦􌃰􏰇􏾟򐄝􈆀򰋴𜁠𿃲𠽯򯫼􄀀򯧯𒿏󿐐􌾠𯛽􍀀񍘀􍂰񡈄󬂏󿷹𙁽񰳺𕀎󐇽󻻮󟻹𓾰𭿼𕺰򟳥𙁐🫢􏸾󰓽𓿟󯴀􏁏񏘅𓄯󯯿󤀀𰃿􎂰𿜒𠀯򠜃𡂐𡄋󴀠򐬃󹂰񀄤􂿿񯫸𗀐𰓤𓀰񯔀𘿠򀜈𝀀񎼅􊿑򀏼󾿠𐏿𒀀󰇽󿃏󰀁􉾡𯷽􉁠𐗾􇂠񏷾􊆮񰈇𑁰𠌉􎿰񰔀󽽰𣴞􌵐🼇𑻀𯳽𒶐񏏹􌀏󏧾􍾿􀃽𞀎񰀂𖾠𿻥𒀀񏻚𔿿񿧭􊾀񀓼󬀰𡠄􍽞󏌃􎾐񏣾𗁯󰓾𐾾󏿼𔀽🏻𗀏򀀄􎀿󀣵𓴽񀫹􀅮򲗴󮆮󠷮𫃐𲋠𖻎𐳐𳾾󞃨󲷲񁇳𶃀𜿽􆽼􁜅𙌒󰿏🈮񮋺􁺟🫩󽾝󭏺𓹠񠈟􈁀򱻏𛉱𱃾󶸀񱯫󿹠𐸞𙄯𐴱𐁰󰃲🾰󐨍􉃀󰓵𦂟󁣫𚈡󡈊𲶿񀌓𔿰񮰏𳳲𒼠𖾰򏏷𥿟򾷼𦆡󁿱𕂾򏄇𻂀򲐘􊀞򀜢𷂐򏓫􀂽􃄘𭻡𰄋𡂿􁼬󷃰񐣤󡇯󀷽𚾏񿳮􆀰񿴐􍾏󯇙􋾠🣿𐽐񎯿𐄰𾟻󥂰򀗽𖁮񀷺𕿠𠐄󹽾𰧴􎾯󎇻􎵰񟣔󧻀𐀈􌻏򀠁𓁟󏴅𚁏򟸇󻾟򰏾𔁐𿬂􌁏󟠉𗁯򐠁􂁯󰘄󲀀𠠇𞁠𠔗􇿟򀇜𙿟􏸏𖆐񏬃􍿀񑨃𝁀񏌅􏀁󐋻𸁀񰤝𑀰󯻼􍼀󀇾􉾢񰌂􃁰񀜁􉄰𐓶􏿏򏸅𓽀񠄃𑾯򀌀󱁐򏜂𔀀񀐈𕹿󠌀􋿐񏓽􅀏󀘊𕿯󰟻𗀏񟘅𔾀񯿴􍿠𐃗𓿿񯿸􌹐𠌀􎁿󁛾􎿽𮄇𓷀𞘀𛁠𠋻􎾍󰔄𗀀򐻽􏿯򰌀𒁠𰓺􌀿򀣲􅾾񐀃𚿮󟻼􍽡𿯹𔾐🻵𕼯󟸎𗄠񎸅𒿏򿬅􇂟򐔂󱁏󯋽󴁯񿼀􊿿󏧤𔿟􀓸𔀏𿷠􁁠𐘂􏁀𾤃𗾰𰸎􈿀𾣿𓿀򏬌𓾿񑌃􈀀񟤁𒃰򠃽𙄀󂴃􌀑𿇽󼁠󀟾􎿱𠛙𘿠񯸃𘂀񀬂􍅀񟫺𔽠𞧾𐁟򟰄󱾏񱌏􅀰𑗸𮾠񏜇𐂐𯔅􌁀🻚𡀠񰄍𖂀󐃻𑂟󮃸𙾐򐌎􎀐𰄚􏀟󯼗􋽐𠄂􎂀򏣼􏀿󍜀􆿀󟻷𑀟񯯽𒀠񰐄􁁿󠈉􎿯󀀃𒂠񏷻󵻀񠳾𑵿򠴊𔾏󯻿𣁏􀈄􃶐𠏾𓁐񀀈𒁰𐄇􏂿񏘇􎿐𰜁𵀰򟷱󴿟𐏿𑀟򠰙𘀁𰨝𐁠񯻾𔀀񠘐𑿐𐈊𐀐򟀒󦿰𯌒􍼏򐏷󧴍򯼇􏿞򿐅𓂐𐀅𔼀񑇽𗆮񏜃𑾠򠓵𛾠𐗽𣃰𿟽􍅿򟴔𞅰񀔘𝂀񏟾𒼟񯠅𤁟󰋺𚀎𰏽􍀀򏸞𐃀𰠍􏿯󡣵𑄰𐌃􋀿󾿾󼇎󞗽􋻿񱔂􍻠򠀓𒿾񯣹􋿝򠗹𑁀񠘍𚀐񠔉􏅏򟧿𝁰𐋼𑂱񰈎𐀿񟛽𘼰𿰅𓶠𰋺􆿠𮿸𙀿􏿺󿽏󿴂󴀰𮗽󾿀񟧿𘵠🳕􇀽񰇤𕁠󰗚􌃀񀃾𑽯列􂀿󠋞𐁐񿤂𕾰󏨀𗿞󯤎󿾏󠗾𔃏򿷽􉀎򿗾󸁰刍𖂮𰗿𦂁񀀍🁠񐐉𐁁񟬂𐽰򿿴𓺐򠫾𐽐񰛯𔁏򎛸󺿰񎧽􌽰򐘈􋀰󠯒𐃐񠇢󶼠󀋮𛁏񀋿🀯󾰌𘽀񟯧􏿱𠤐𔁱𠴅𓾿󱗲􋻏󽬌𕿟򍼂𜃟󏰈𒂱񐐎𘿰刚􎄟𠔌𓀠󟤁𓵟򿣯􄁟򠘎􋻠񠛸𜁐􏿻󮾯󯯶􁿏󐜂󾿠𠻾􏂠򿷽􄼟򀃽󳁰𣴞􄾟󏷼𣿰񯟾􏾐򿷽𑁟򠃲􇹟𿻽𝿏󐣴􆀯􎏽􊿮򯴁𢿠🳔𗾍󏴅󳺐񀄂󻁭󯀃􉿯󀔅󺸀𠤂􇺟򟴃𔺐🳼𑾿􏻸𑂿򠃽𑼟𰐉􁂰񠃿􇿰񀋼𠹰񏌂𹁐𰃴𰾑򏴂􂀠񰈖𔀯󿴃􍀠񰓻𒆏򿘎𬾿󯃺𘽿𮳾􈾁񿈂􉁠󠨁𕽑󐃶􊿱􍼁􏁏󠃼𗂀񿨁𑁠򮓯􉀢󱘎􉁞򾴁𔾮򐃱􍀒𐄐󼻰򰰑𖂾󏤤󸂂򁓼𗀐𰈆󹀏񏘇𝆺𝅥𝅯󑘍􋈀񾸇𛁯񏠎􏿒𠸒𘀎􏄑𠽯󰴈𔃟𰿳􅈁򰏻𤀟񠓳𱾰󟄀􇼀񿜃􍺠􏈃􆁱򾌈𑂁󰜓𞽀񏼅𓽏񏫻󢿁񰸅󟷰𰏹🁠񏷹􉿐񮯱𝼟򐐄𹼝󏿴􀀿􏻯􋄠񿴄𐃠񎴔𑽠𱼈󾀯󠔅𜃯򏷬󷂏󏻰𠽰𐇩𐀀񟧨𑿟󟳚𐾟󿷽􍁏󍨆𐄯񽰀󾿰񿸁𑀿𐳽𓂀򰠁􎼀񐨏􎿯󏏹𓹀񀃢􉀯󠏽􋹮󀏿𖾯󏟯􃿠񯰂󺿀񏻿󦿏񯼃𖀰򏻣􁀟򐌆𠾀𡿸񀀐񏷸󦀏򟼁󺁯鉼􈾰񏐇􌊐񰋽𗁀𞗵𑿟򾜀𒿏񟘇󶾀𑄋􋿟𿄄􋅯𯰄󲃐򏬀𐁯򠌅􌼠𐣴𓆠񐀁𑹰𿸁𐁀򠓼􃼏󰇵􍷏󠈂𐻀𠘀𒁠𐏾􏾰𿜀𝾟􀄃󶀝󿣷􎀐򀋙𑽯󰃹􎿯􎿾􎷯󰋾􌀰񀋿􎹐򏌁𕀀񎫳𑿠񿣽𒾠򏳽𕀝񎯾􊀎򿴃𕿐🰁𐴠񢰠𐃏񯈉􋄯󾻾𕾠􀄗𐁏񟘚𛈒񡸑󴽣𯔚𪊱񀜆𛁞򲼔𕇏񠈒􁻞򀻯𬆰򱔒𦿟񐛵􏾾򿘜􀋑򏏮􌽱󂈓𵌑󑣿🇰򡐰􈇓𯴱𶾣𓇤􀼿󡈐𤀟󐛰𗾞󲰁􏁟򢇶𒻯񠰅𩃑𮰂𪼠񲀒􍃠𐛹􊹰𾇨𜃀󡰔𛁐󯷵𛀰𡄋𮁏󰐎𜃏򏃺𷃎󿷱𔽰񏐡𗿑񁰰􄃐򯌐󻅿񿷸𛾀񀇵𑀠򯻩􈾠񏛢􋿐𿰀􊂏򝔈𓂿񽸂󪁯򠛵􎁎򰤂𑀯󠐀􋁾󐫞􋿿󯛹𐸐򟷯󟻏󏻹􋼮򰘌𒾿󯛩𚀐🸂𞽀𰔁󿀿񿯻𓃐񰈓􋿿񰀆𑾀񑣺󺿯󟷶󭀟󏼐󾂏𿸋𕀀񏏳𒽀񏣺𓿏󯟷𒀏󟻾𐿀񀌆𛀏򠳭􌿠񯇼𣾐🜂􆄀񀗽𐂟򰔁􎿟󐗸𒋑刅􎁏󰈄𓀰򀋾􁽟󰃺􌻯򀓿􍵯򿫿𓃰🷾𗿯􏸆󧀠🷾􉀯򏯼􎁀񟳡𓾿򯸃􎀯󰟴􉾀🸆􎀀񭄂𐻯𞻿𐵰񐋱􋾐𿬃𒽽󠃻􊿮򞄄𔀀󿴀𒿿󐈀𐷯񰿷􋁀󟬄𗀲󟬇𓽡𯻸𙁿󟸀􍂀𐔖􊄠񎸍𕀯򯴊󻄏󠐇􋁰򀃳󾂽򟿸􊽰𠀀𚀏𯸉􍿞񿧔􍂀刍􍼝򑸆𒿠򭄘𐿟󭜃􈿐𐨊𘀰򯟹􈿀񰻷𑆯򁳸􊿀𰨄𑾑񏄆𕾾񀔀􏼮􀈉􋀏󠄄􆽯󀄁𐀠🷾􇽐񐔁􎁱񰃿󻼏󿌕􋽰񮠎󶿯򿬄􎁰񯔕𑿟󠐝𖿰𐏫𐀀񐔀􍀯򭯴𒀏󏷽􋀿򯴉𓿰𿸄𓁐񐌁𑀀񟄅𒿐񐿼𐾏򠔁𓀟񠃸𓿿񀈁􉾿􏷸􋿠񐣾𕅐𠃟􊿟󿿽𒀏򟿼𖼰񀄃󰀐𠋾󮹰񰌀𕾿􏸄􎾿􏸆􂂏񯘅􃿰𐨃𾀏󠀀𨿯򠈊𐿐񯸔𚿰󯤛𖽰󐠀𖀠񀈍𕀐򰔄𒾏񞴑􆀯򿄇𑿟𰐁󫂀𯴈𚾯󰀇𖿏󀇵󸺀𐔄𘵍󟻿𒼰񯠀􎀰񠬀𛾐𿗽𔾯񰌇􇂿󏿷𔴀񠇽𧾠񠘁􅽿􏻱󶀀𿸃􍄏򿄐􆁰𰫤𒀯󞠃􌀰🰄𢾀񂣰􈃞򀸂𙂠񯠄􌾀񀌉𗸂򰇻𐃡󠴀􏀯񰔂𙿯򠄃􎁯󿻽𑂟񟸌􍀐񯿻􏿞𰄇𒿰𰨅𚷰򰋸𐵠񮄄𝀠򐄄𞀏򐀇󹿰򟋾􀽾󟼅𒻠󀏨𓀀񭳲𔃎󠋶􎀠󯿮􎽏򮛻􉁿󡃐𓁰񟯿𑁐񏴃􍀎󏘉􅾀𰰄𒀿󞧷􍁏򏛾􆂐򯸀𐀟󰌃𜽯󀗨𝾀🜅􍻀򐈇𗻠񀧹󺀀󍳿𒼿񰇻󭀰𽨀𘾐򐟻󲺠񠀁􈾿򏀛􏃀𰏥𑿠򿴆􌿟򀈆𜃀񐗵􎾏󰛮􌿰􏌬􈿏򀈁𔀠𑳶𖁯󯻽􎁟🰂𥾐𐈅􎼮񟳺􏂾󐋾􎿠򐣘􋀏󎧸𓽟򿣹󯼿󀋾𘁯񰐉𔿟󰓻𡿰񠘎􊸯󠄁󮂰𰐃􏀐򠀛𓀟􎬝󶾏򾰁􉻰񰟩󻁿𐟩􌾡𱐟𭃯􀸌𚻿򐨇􂾯򐠄𘇠񐰗𓼑𱃺􊄯󟗽𝽑񰄀𺺰󀈐􈽡񠇾𺀠򟷹󿃠򏄦𒈱񾼬􅶐󿰂𕄡󯷥𣿐񏼁𒀁󠌡𔽠🜃􏆀󐔃󷽀􀣾𤿰🿽𪽮𳃸􍾐󯌛􌃰𞿽􌿐𞤉􈼟񀀑􄁰񰳿𡅡𐔀𘅯򠗾𑿐𿣶𑃁🼋􅿐𾬀􏁰𰟽𚿯󑠃𖀐򿇰𖁒򿷾𖀯򐏻𑁯񰏷𗁏󰟰𓿯򀃵􍂰𢛹􈀏򏰁𙽠񠔈􌾟󿬒𢾱򐠆􎄀񏘤􉁀񿠘𐼰󠄑𜾞󐀢􎁎􂳵􊽯򐔎􎽰𠫿𕿟󀷷󵅏񁯾𖿠򂇴􉾐􁼉􈽰񐨆𕿟󠣩􎅎󿸂𐽐񿴐󳀟󏻻􈁐𰷻􋅿􀨇𮁞񀸆󼽮񿧿𬁮🨔󸀿񟇮𡽰𡏹𠇠񐋛𕾯񀿱󾀠񿼏𐁟򰌍􆀀񒌁􃀿󐜢𙾟􀐄𗀠񀈝𒀠򐣽𕀰𾣾𒿐𿋾􀃏󀇽𐿱򟫿􍀀󯯿𒅠򟿵􏁏󰄀􏁿򰐓𯾯󿷷􏃀󟻽𐂠𠣳𗽿򿯽󶅰𐄂𷾰刐𘀯򡀞𫽟𯟽󾽠񎬅􀾰𰋿􋁰񿿻𭽀򏃰􈀐𿐟􏹰🔅𚿰򍣻􉾰񡫾𘁑󀰀𳄠񏀑􊿯𯷱􁹁𐋾𑻠񿸀􌀡𱏿𓄠񿧰𓊡񐀄􌀯󀋸􋸰򐋺􍁠󏸠􎆿񟻫𠂠󟤀􎺐𿬔􇂠󀛨􏄀𐰃􀁞񠔈􇼱򰈘𚁱🨛𝃠򏘃𗾟󰨃𡁐𾤆􎽎򰸄􍶰񓀔𗃐𑣽􄂰񟿫𘁠󿣲󽀁𰔃􉾏󀣹𓅠򐔂𔿡󐣿𙂑񠤀𙂰𿷽𗃿󠃼􌺰􀈀𝺏󮿹􍾠🻹𑿰𐃺𮀏􀈊𒀯񐠆𒺟󿬝􎁿𲀀􍿏􏜤𘿰񰇼􉀀񢠁􌿡𐠝𒀠𠀆𐃀񀃰𔀮򰿺􄊏󠣹􋽀𑨑􍽟񎛾􄀯󀏹􈷲񑬆𝄡򟐗𜁞󽤊𐆀󀠆􀃐񏤗􇁏򐔇􉾑𾸈𞁏󀻮𤽿󿌀􀄞񑓿𘿰񏈘𝺯󯟨𜽯񿻬𓿿󎠍􄼏󱳾􎾿󠓴􅿠򠠁􍾯􏔦􋿿󮸈􊽰񏏳􎿞򡫶􅀿󰐏􁀁򐘂􍿁򿴈𐁠򯠏𚀠񐜁􍂯򯴋󿽠🌀𚺰񐌀􅀠򀌇𣁐󟘃𝄠񏴄𚁏򐔇􊻐𯳻𙀿󾸙𮿯񞷽􈃑󞼃𓂏򑋨􃻱𱔡񁆀𿜓𐅐򐘅􌄯􏤊𐆠񏔒􈿀򠃭𔄯􎷾𐿐􏰅􎁀𿄒𕾠󐳣𵄏򿼀􄇱𯘝􋺡󞠠􆂑𯜀𐆡򯈀𕼠񿠂𔼀񿷵𒃿򿫩󺀰򐓾􍿞􀌋𩀿󐏳􌿮󯿻𒂟󯄠𔂿󠨀𒁿󟛽􌇿񠳶􋿠𞬉𕃯􀨇􇂀𑔊𖂏􏣳􎃀􀀋􋂀񞀂􌿱򰄉􃁠񠀈􆽏󠗻􋀐򰛾𚿞󟼃𐿎񠗳𓿿󯧾􇄯󯴓􌾟󐧾𘂐򐓼󩀟󯴀󫂠򀏸􍾰򀋺𚁯󠰏𐿾񀓱𘁟򰈆󭿀𐃮􋀰􁈁󸿠񿋛𚁠𞜆󽿠񐌇𐿮񐀀􆿟𯃺𕼿󡫯􍿀򍣺𓾁򏴆𥺲🛸𓀮򀋡􍂏񑀋􉿟򏀐𐸀񟫾􎾰񞋼􊿭󟐄􊀠𐋷𔀿򞄀󣽠🟷𛿐򠔡𐀰󠓨􁂀𿼙􊿟󠈂𑽟򟨌𗿁򐘐𐀿񑌣𞂠򀋓𒾑𯬊𗅰񏌚𒂠񠨆𬀰򯼀𧀾񐄒𡽠򐼎𢾰󐇙𓀎􁐌􇷠𐗧𠂿񀇫𗆠𰨑􎃰񐌒𱁎򰿽􋾾򰠁𕄀񟷼􆂏񏸝𞀐刄󾃰𐴇󼁏􀘇𭿿􀘆𒿐񯜚𝀠򐴣􌆿󿬀􈁀𱔃􎀯󰼅􎀀񀟽󷁠񐘖􎿲򟸄𔇏򏸀𥿎񯗻𘿯󯜁𔺰񠜀𚺀񟼃􍇠洴􎀀񀗹􊀏󍫬􊄯򠐗􄺿🛿𓄰𾯾𕽰񏗻󨿠𡔇𦀝򠿹𓿏󰫼𦾟󱌏𖀿𐓱󽷀񏧾􎽮򟐆􄀭򠿷􊻏󡈄􌿀񐗲􏅿򐓴􉽮𭫩𠿮񠇿􊾀󐇼󨼁񠔂𖿟切𵀑򠜀􈵾󠳹􌁮󁳬𙺟򏯾􉅀򎻷􌀐򠛼𙁳𠟪刂󟜊􎂟􌼑𡽯򐃖𠄱񰼈􍀐񰀕􈿿񀴂􅿯󀟹􆼐𲀖𓂐𡄅󺼐𐄌𒾟󐠈󴁡𡯩𗈐🜕􉀐򐯬󨉠􏬈𖇎󂐎𙃮򽤀𕁢󡤗𐂁󡈌𖀠񐘆􆺀񂿣𐹁𰗚𘁿񯋦󱼍񡘊𱻀񿼍𞾏򑼋󯷐􏰑􈽁񏗫􍻌􏗠𠾡􁠕􃄯󀬐󫀁󿷭𐾯󟷫􈁯󽗮󺁡񞫺𐀐񑓺𦀰򀈌􍃰󿼇􎾏🬃𖻀􎜁𜴰󞨉􍂏򟤪𬴏󯯿𖅎񐀕􅅱򠐀􂿢𱿺𕷀🟿􄾍󰸉𜾿󯤅􏁟򿳽􂽰刈𔾿󏯶􌀏󏯻􎽰🻥􌀠򠀏􎵯󀰃𔾰刃􏀯󏬃𔾎󿔁󭿏󏯸􍀠𯻿󹄾􏼇􌾾񯔄𝿿񠇻𖂠򏼄𑁾򟿻􍺀񏔁𕽰𰟱􍹐𰰂𑸰󰌞􁴯󀇺􎄯󟰀􍸐򟀈󻂟󰀋𖁐󟜉􈾠򯏼𐁀񀇼􎽰𞛷𕿞󿴉𢂏󟴆𜽱񿛾𒁀󒗼􋾿󎷱􏿞򯠅𥿑񎌃􉁟刁𖀡򰈂􎾿񿣣􅾎񟸁𕁑􏷻􊂍򯻸􆂟􏸃𒸏刚𗺐𱫹􁽠򟼂𚿏񯬂𝁠𐼄󶼾򏧾􂀯򯬁𕿟񞿱􍁾󯻿𐀀򏯶𐀑򍔂𘀿󾗥􉁀𭫺𐼿󟨃󾁏򠛼𓾐񾐊􍅏􀯻􋀿󱟵𖿠򏳽𑿱򀜀𒃑🷡􈾰🿻􆁠񰯾𕁰񟸆𜾐􁄊𖂢񏤀𙾰񟛼􏀟􏘃𨂟򯴀𚿟󐠚𐁏󐐎􉿐񏿭𒀠򏸏􅀐񏜂𖸀񠳦􂀰񠨡𛀐񰏡𓾯񱓾𛂱񀐊𐾏󮨃󧁠𰌊􎿿񰓺𕿱󰨎𨿞򠏱𗁟򟀄󵄯󰃸󷀏󀓵𐼟񱄙􋾟󿠉􍀍󰏷𝄟𐘂􂀏􏸌􅁟򏰡􌀀򏬁𔀠𡓶󳀯񿠎􇼠񠄉􋂟򟘕𙀟󏯫𐀯򟫽􆀏􏰀𒀯񞧼􊂯򟧽𮁠񡔍􆿒𠇿𵃟󏠁􋀟󰃼􆾏񟤁􌄰񏼄𑄽􏸀􍽠𠜐􍄏󏬑󺾠󎼉𗁿񰄃􏆰򏤆🺰𿜊𜾑𯋲𘁰񯻶𖂮򠻷𗀿򟠄𓿰𰏩𝄰򀠀􇸠򏰂𒾮񐨂􃃯񀋴𖽠󀈀􅂟󐃳􅃾󀇦􉿎󀫴𥿰󠄋􌀟񰐁􃽀󰔂𗿡󁜆𶂍𰣼􈾐󟧳𘾿𑏾𘇠񿼃􈄀񏏷􊽐򐗽𭁰񀋯􍿏򿴓𝼿𾨏𞅯􀌓𝅒𠧲􍁁񠟷𚿿􏫺󺀠򽬄𕂟񡷚𑁠񀰆𔃏󠨂􌿰􀔌𛼟󰃹𗿞􍟹􍀟􀇩𜃏򟸂𘀏򐋶􌀿𿧟𕾠񏬀𔿀􏣯𐶯񟟳𓹐󍓽􋻏𠫱󣁰񝳡𘽯򝻹󱼰򱐌𰀀񟣝󾃏󟛮󸹯𐛴􅀟򯨅󼃞򠃺𫅟񱈂􎾁𰧜𚽐𾛡𕅁𽔅󟻒񭀌𞅍􎇱𓀿󁳦󿁀󡜋󶹰󰄔􇻏򿰝􉽯񝰐𑽀🷾󶼏񠃤𑾾󐜙𜽿󿄅󬀽󞣻󥼮𯘄􇄐򠔃𐃲򯷷􆀿񯛽𕀀𐏽𷾯󯫿􃾏񟘃𐿟򿯶􃀐𠏵𒇟󿧸𘀏󭣾􀿰𰤄􋁟𝿬𛿿󿧤𐿞𐘁𑵮󿼇􉾀󾳿􍾰🳺𪄰𿰀􊆁񏣽𐻀񏟼􍾰󏄇𠂏򰬃𕁀񰔜􏽰񟼇𒂿񠓸𛀯󠌁󻁐𿤑𵿠󯘅𐁐🿬􏾰𿼤𒿰𐋼𕃰񰄈𢾀𿋺𓿟񎻼􍄟󰸅􊽟󠫱𑾡󰄑􈁎󿬀𓀏𠘇𘀀󰫾");
static const Tensor<96,48> layer1(U"󕭖􃷧򗻛󌳑򴯅𸶨񍮨򜰼󒢾򫩱򭨛󯩜𲏖򗠪񎘎𩔽𮚖񳬜򲠳󮙮󆮿𷋝󌬁򹺽􈯀񣶓𮆃󳂔򛯞󧯴󊣜􃢼󖝍󣰘򮆣󫷡󑯌󽣹񋊗󏦼򓮟򫲡󃧳󋂈󵯜𙢍󌕭𑪽򿤩󋶕񴂻󤵽󈏄󷬉󍜙񑰽󏸑􃴈󾘫󯺍򷯞񅺲󌫿򣾽񆮚󫵌򨺳󒪟򀯔󨲡󍿵򫤼򥜀򓵪󢬓󢇮󦯕𑧉񋓉󣔻򽖾񃬭󬓃󘤅𰎸񁵕񌟹򠬻𷝨󃮓𿔓󘃎򢎹𰶫񋕹𝘻𣝣񣰀󑍃󉬼񄎶񀐜񋫇񝨻󑎃󃮻𬂳󍠙𺎱𜇪񋴜򸜼󟦥򳯘𺍳󜙅񭎶񃨂񋢎𐨼񄵒𣬞󼭣󀂴𸎾񖤵񋶬񶜼񭃪򃭻񢂓󊨫𚏀򦘲񌆙󲄻󐢲𓬻񼄓󌉠􋎽󘤨񋛀𪠻򥊰񃳫󂇓󄵀􉎷򤘩񋨨𡀼󏮢񳬝𥿑񐰀󱾿𰐞𝃟񞻹𕹮򭰬􀾀鋗󿺡򡏽𣶐𱓚󾄎񠟵󢀠𿿢𓃏󮓻𕶰񠗱􌀯򠐄􆾮𯰇𥽐𠃺􋃞񟷦􋿀🨋𐁀𾃩󽂠𰣻𘿏󯷰󴇏𐬂𝵝򠏳􏀟󿛨􍿞𰏝􋅰􏳱𚾐񞳻𭃍󝯾􂆯򭋨󽺐󐰂𫀏񐋏􇄰򀋸𕁿󭬌𓾞󿜒𚵠𐔇󟼮󝄉𞂽񎼉􀶑򁟔󰁰񎟼􋹱𮠅󥄑𰴭󫌞񑏘󿁱𡻯󹅡𱋨󴄀񎫻𤉡𱠗󫺑򏬄񁊾􏟪𓼡򀤆𾺀񠌊􈶠󟛻􎾟󱫮𖀮󎗭𑀁󁐜􌽠󮐅𑼁󮏦􉿐򠟭󭿠𐯝􆂟🠘🸟񟳽𓼿󝘑􋁯󁀇󾼍󯇺󨶡𿰉𐿠󐏞𐷯󯘝𘂯󠫹𔃏񀜒􈃟򰫰􎅀񠛺𐄐𰗸􏂠񀤂􎀀𽟭􏁁񏷼󹂐񀐏􉁐󀘉􋀱𰗽󬂐񑤃𤁟񟜉𦺍􏻢𥃰񞷾󾺠󀘌󶇯󿓮󼃾󱬇󹀏󠛹􆇠􁿡𐼟񱇺𒁐󽸆􂿐񠰂𖿎𯈑𡺏񠔌󰸑𐏖󻽀񽼅𖾀򭸖󷾯񡣓􊾏󾗦􍻲𿣖𔾰򀷵𗽢𞤈􄃮򿴌􎀡񎧩𘂯𾜀𱿠񠗝𝾰𾌐𓃾񠄌󠴟򐧿𬂱򐀏𖿿󍴍􋿠𐼏􍄠񏧴󪷾󁄍𓹀򏯤𐾠񠀁𭅠񟔀󰀯󁇴𞃀𑀇𚽞𑋢􏾯񟻫􊻾󰇽𙁠🸍𣃡򍬕􉁏񟨈􁿎򏫠𣿏𐛹𐁾󞐋􀁰񯌂󷿐𠷱􃁭򠃯𑾱󐜈􌸏򟯿󭾽󰳽󫀀򯤄󻀮񮃺󽷑񟗣󟻠򝏲𙁿􏀇𚁍񐔃􀂰𑫸𖆠𯔑𩃐𭬋󺄟􀠅󹴐򿀄􊸠򁈓𚃀񰻗𘺀󀧵𘂀򎘒􅿐󰬉􉄍􀼈𘂐񱃣􃁾񀔌𞅏򎬀𣂠򏳡􋈯󀃼𜽟􀿾𬃯󠣝𔀾򯠇󴾯𰣳𪿀񏿸󰃽󢘓􊼾󯘂􉀱󞿫𗂮󐏳𮂁򀘖󶿁𰛳󴿾󠋻𗅰𯫠􋺀𯰉􍂰򞰂𪃯񠠏𖀾󯴋󺂠𿟱𓀏򀘇􎅟񁳹󿀯񯣺𡿎𣄍𛈯򂛫𗺱񀤮񁵿􁻝󯺞𱴖􁀀򒀦𚽝󟐗𥷏󿷺𜄰􀋻𯷱񮈂𙿽򑐑󸄰󐐁󴿿󟟒𡁿󠠖𣻠󮤌􏽐򿣥󻸐򐫭𞇾󯤂􈀠򐣦𤿟򭨇𓀐󀠓󲃿󎻽𕾞򯜑􅿐󎈀􉸯󮳑􎻠񮗯𛺞񁜈􀺠򠜖􇀝򁇵𚃟򮏿󷸏򾇾􇿏󿳳𧻾𠛲𠂟󽣯𐻏򮯹𤃡򎻖𫆎󾗭󶀽򾫿🂁񐌃􅽠򾜃􊴰𠰙񁾾򏻷𑄯񽛵𗷾򁋸𨽰򁀋􍁞񀜄􍼐󁠐􇿀񎗴𔄏򁋦􊈿񰟓𕶠򎬕𮀏𝯶󷿎񒫿􆿡񎯺󰇟񿰓󶶁򍰋󳂱𾃫𠂐󞔅󽀀񏓻󪁟񑓽𚄀🧿𤃠񿈁󻀀񿜊􄵐򝤑󳸯󐳐􍾽򍷪𖵰󿔏𜺀򯌍󬀿󀘂􏁀񰣻𚃟𠯣𣻀񐔂􋿭󾛵𜃏򀌃􍀐񠬐𛽯󰫠􋄐𠧡􍹡𑟲􍃟󡠊𓾠򰐄𕻰𯷮󧂯󐌒𐽿􀓸􍂁񏤊󱾠𰓲𳿱򀋸󫁞𐗾𜹀𰋛𘸀󯘋𙂯󐣽󡼞񍫣𕿰񿧰􅁿򠟝􎀱񝧺􇂽𭼌󢿐𿌅󮃐񏿶𘼿𠗙𓹡򟄈􏂞󁃻􉻠񁯷𙿏񭼗􍾏񿃣𲻐󠋭𕽏􎨓🃟􀗻􈂝󀄝􇈝𠧱󾀐򰋻󷂟󮷬𒻡񀋫󼾰󿫵􀸯󠀇𠉠󿻓𕈐𠫶𬺐򍗣󻆝񡓟􊹂񝇹􂾁񰷕𾾯򟷏􀻯󀧵󠼀𠬏􄽮𡜱􋷰򽌇󪴡𣴞󾷠󞰁𓾰񏬆𒃰񯣾􅾮񐐀󫅿􀏿𒃢򟰛􍆁򀇮𡾰𾻣󴿰񰴃𢁟򰯝🃐񁄃𝺠񠇫􂾀񾬒𙽽􀷟󾄰񏯮𥂾򰼐􅁑񞧹𝻐𿸈󹅐𑈃🀰򯧱𕀐򐋑𖀏񰋻􉆱񮸄𕽱𐃿𤀿󀄋􌿝󞻹𕶟󀄜􏈟򰌌􉺟􀐁󴃀𱘓🄀򠏷􆂱񑏵󰻾򰟚󮂀񯷫𔂐𽬊󲁿򰰂𛺀񯳱𞷐򀜄𨺀򟋶󮿠𿏶𣁰񡘄􎁾񀷥𝼀񽬀𗾰򠠄𖶠򯔌𒾀񏰀󰼝򠰈𚁭񟫲𘼯󏏩􋀰󐃵𕾏򰜃𔼾󁟵𠴾􏿭􎾁󠛫𑸍񐋺󱄑󍟟􆽱񀘃􆅯񠇡𗾰񯬐𝂡򱘌𐽯񯴎𦃮󭳠𓿾񟰀􇂽󏫔𚿏󠈀𤼯󰫹􊁟񿨐􀿽𐛮𜁽񰰔𡿯􏌁􀻎󎫷𚁏𿤃󭃎򯬂󹂿󰣶􌁐𐋟𛼠󑘋􇹰􀸅􋀯򠠕􎁽􁇰𘀠𰏺󽽿𮄌𞾁𯋼􍷀򎐋󪽀𡗖𕼱򐋳𝿁򐔖𐄠􎤌󽀀񀠄𣁿󯌌􆁍󑔗􇺯񑛼𒺠𐏴𔺀󏈅􎀀񐌀󯽏񟳽􉀱񯘑𑸑򏓹𢷰󐬄􁀟򱌏𒸰􀇲𘂐񑇶􀸞񰴒􌿀𠌄󼃐󽫻󵁿񯤏󻁿󏿥􄃟󍠔󽶂𠌊􁽍󱄎􀿮󾤌𗵠񏨏󩾮򡋮𐀮񽯾𬷏𽿿󠻯񞰇󴃏񠨆𠂍򰨖𚂏󀜀􃷰󾰊􊷁򀠇􀀏󮼋𑅡򯷾􋁞󰛐𙶁𮐐􎶏򯀏􊁠𡈝􌄰󐷩􏂠󀫲󻾯󀏿󡀁󯇽􊉠󠰀󽃠򰗽􏁠𯓗𗽠󐐒𛆐򟨌󵽐򁧽􃾐񠨄𔿿񎐓𘾍񞇸𔅐񏳷𗆐򯌌􎃁󿸈𥁝󰔘􃽡𐟝􎅀𠋺𝼠򠔢𒽾󏧽􁿐򿣿𣸯󀟝󡹭𰰀􎿐󟰊🾱𞳲􊂮𠬇𓁑򀫬𔶿򑇤𕃰󝀐󻅲𿟐󰽿󐄄𦃏󀏾󼃿񡻱󰾁𾼇􁽯󽼜𮇡񐤔󠃍󰠈󳼠񯏷񁿐򟴎􂀠󐇽󯾠󐣟􋼾􁻽𤌀󀋰𞵁񑘏􎅳𯗻𜁠񟠱󿁀򟸐𔀀򏼀􆼟򀋵𙾁񮘋󼂰򿜈𗆿򁏯󾿰񎌐𒽐񏇣𑃯🻝🹀🄇🂐򱔈𗃀𰫹􋁰滋𓃡󀄈𐃏󞳧􎼀񯘌𖀑𰠊𠆞񐏝𢿠􀐖􉃿񟷵󢅏񁐓𠀑񯣮𓂯󁫾𜺁𽔅𑂲򿃡𘻿񯟬󧆡􏴓𚾠򮴅􍀯𠌖𗺀򰀙􌺐񟯲𒀏􎈏𝿿񀗥𐀮񀐇𤾮󀘂𨿯󟋽𘾀񽴅󯼿󮔅􇀲𡃶􅆏󱷮𜹿򠔕𢼐󐓵𧺝󐘕𖾀񐼏𠿎󀰎𫹑򿳼󵺰󠼙𤸁󽠃𖁎򏷷󹿀򲣻𸽐򐨍𑆟󿯡󼆿𿄇𜾡񠼟󿹞󲛸𠂍󟴊𖾁򱌊🁠򟐀􆂳刁􌼝򐓽𓄯󯣺󷿯􎫶񁾟񀨎􌵿򯴌𛿭򏇣󳀱򏷻􇀍󿄊􋾯򯗹𕶿󾛰𐂿󿌄𛅀󿴀󴺠񀈂𖄭󰜛􏃿񀈃󶾰򏴇𔀏𿯷𤿀󠇚􎻎􏣚􊃡𰤄􊄱񟀇𕃿򁯹𦿎񠯲􈃽񐸍󫼡򭰍𝀾򏐆󯁀󽐊􋂍򯘈󽇭𿣕󳺭񮻹𓻏𾇽𗄮򿐩󻻏򾋮􏽐򮜇𔾿𾧝𙿠𿨁􂁎􎃴󶀐򟬀𝿿񎤂󽁐񐄅􅻀𰬢󫿐𠋻􆿏󡜀𛅠𐇝𖾽󁼆􊶿󿨈􈽯򯐂󿾠󞴏𖾿𯌀𑀠􏻻𓃽򾇶𝺮󞘆𖾏򎻫𕆍򰈆󫶟𿻧𤀀󐗶􍷟􍤌󱽟򿸓𦁏񀏳󱻐󱏫𐀟􍰃𑽞𐋿𢀞󏯬𘃲򁄔󧿽󏔀󴂾򰫡􇿐񏷯𔻿𐃴􆂀򞰕𢀀񮫡􊀰񰘌󴿐񐀒󰁀󀏽𐁞񯧻󻅀񎘉􋁟𿠅􎁯󰋫󻁐𐣵􋅟񏌁􃾀񏣽𗿱𮤌𠾑񾰃𕅰򰇺󻵀󟼐􍿐𰫺𦂏񠈊󳂎򞌀𑿟򀔄𞼿􎯮𚂀󞜂􉀏񮴁𖿀𐨅􉁱򐏷􉄯񑀏􍃀駾󹽒𾧾𤶞󎌍𔀮񠛲󵼎򾌉𼄯򎻹󼂭񰨊𠸟񞿛􋼱򮧯󟿀񎯯󼹰📻􌶿򏛹􍈠򀈉󷀐򠫿𝾰򰈊􍹭򰛲􍾾𝀢􌽿󮠀󩂎򡠃􌿞𠃴𔅐򏬔􉅏񏼉🽰𠇧􄾾󾐑𔀾򠘔􊿠񐫨𥿟򽤃􊽮􎰀𙃏󐼊􍿮􏰑𑽁񐗠🁀񀗺􂽠񍤎􁁐𰟲􁁮񭤈𐆎𠟶󿵰󀗚􄹰𞀈𐼐󰠈󦽡󐯼󹿑𯓽󼂯􀈜𘃀񀔞󨁐🀃󸁀򮇱𛄐񟻮𐿑򑗨􉁟񯠈􈂿󎘂􎂐񮃽󻼀𯳻􏀏󞟖𔿡򾄒􇺿󾰣𓆐🇴􏺿󏷱𕽏񰿥􈿁񏣶􍾠򟬋𘂁🌡󺂯𡘈􍂭򯷨󾃱𑓡􉃍򱿯𒻯򏬡󺁑򟠀󹃐񡜑󴆎򐴌𜵐𰋒􈸰󟟺𑂀򟻽𜾟􏌄🁟󀏴􉂭򐳿󾻁񠇼𓂱񝘊𑀰񠃹𠂝񐓤􎂞𰰔𘾿𯸜𣀠󏄈􉴽󠧽󷹏񑫾􁿿񁔋􅁁򠫣󴵠򑏭𞼠􍸈𕽟𭜫🅝񭈅󰀰󠟱𒽿򞇚􆸲񰬇𣿀𿯚🷱򲀕𐾞󽴋􃽱򾯖𑆿派􃆾񮷿󯇰󁀊𘿏􎘆𧻟󮐂󳺐󎫘𘆁򡋸􈾭𱸮􂹮񰃸􏃞򁏐🾎񐄄󶵏񝧰𮄯𿣴󸼀򁿲􉷎󮰊󼂾򝬂󼁟򠛱󯁒񐘀󴹭􍳫𕽏󿷻󷹠􎇷󧀯󱷵􏻿񯧪󹊀򾻲𥻀󀣪󲷱𡘗𥹠񠀊𤼑򭯶𙿟񀇴󾾟񐘘􌀏󿷥􇾯񟤎𑁾򮄋󺅱򠛽𐀟򂘅􀃯򀨃𙅠򏷹𥼀𑘃𒅟󱏺􈽀񏬌󣾀񭿾󩻿𰟧𘸏󾗡􉷑􎐘􃈿򰳖󭸀񯴛󯀿󁧕󪇿񮯠󼄎񾻵🾮󱤁𧃡򁌧𜿎𽿾𬸀򱀎󼼿󀯘􉀐񡓴􂸁򡸇𡂭󠯳􉄟󐳮𙅿񍨆􋶯􍸑􌆎􀗼󮂭󟣹󫼰𰛜􋽍񠧞𡵠󎴓𐾿󾫯󹀾󱘅𐂎򐫨􋻯󁛪𓀰🨎𥃠򝀁󩀽򏏷𔄏🣒􏀮𑋳󟁐񏘌𐺀󿴊􅂠𠤊󦃞𰄌􅿁􀏲􎾠󀫻􍹰񏛿󾉠𠫼􄁐􁋼󮁟𯌂􈿀򿷽𣽠𯰊􎺟󟬅􆁂򀔇𐿰🜅𒃐󰃺𠾠𿌛󬀰񮿽􈃠򠨅𬇯󟰇𘾰񾻺𝃯񯯶𕸀𡐀󲴂󐨂􃁯𐓻𘅐񎋕󻹽󀔄𺷟􎇮𐁿򼿪𗀑򏓨􅸭񐠁􊁠򿰎􍹿򾇺􎅐𾰎𓅞󏤅􃶞𿯡󿽯򟿼􃀠񐼅􅺞򰌫𔽏󽻥􉿞򡨋󶿞󠫱󴸢񝨙􆸯򀜜𒀭򀬋󶄾񰗺𖺏򀳤󬽁𐫥󮺮󰸍󴄰򁜌󷂯󠟶󪀰򟘍􎿰񐗤𠀠򐛵𒹡񾟸𕹡𿐂􊀀𾠆𖀿𠈂􎴿􏧯􎿏󰴏􆁯􏸆𢿮񀣼􍁭񑇽𙽐񐸆󵵠𡏧𛃠񏓶󺇠𽸅􅸟򐨔􉁠𿨄𛻀󰳵𑿐񮘐󺅐񑀊𥂟󯄌𞂮񰯠󾽠󐨖󯾏򁏬􈃱񀗟􀴁񐿘󲸟򑸀󴆐򀧲𜽒񀟸𯿡򱔓󽀠𰰛𚻐󰐇󡆀󑀇󿀏󀰄𝸎𐜄􆇑𿜠𩃟񰀒𖃰𠫛𚸮򯻤𑻱𠏼𥾀򍫪󰅀𮗷𗀠񟫸󪀎񑿿󨿠񍴗𦂿񐈂􍄠񀬐􊿐𱈋󿊐򠴕󢺮򏤝𵻞􎻢𒶱񏰦􃿾󝿷🷀񀄕𷁯󎋫􈼏󮋷􉻯󎷴􋄞񏜊𩂯򐿾𡼐򠛨󷿿󐻹𨄀𿯾􀷠򁄔𓵰🣫𙄁򡐙𢾏󠐗𘁐􀀜󰈀򠬗𝈏􀔀𙃭𭛛𠴰𽟿𘽀򏓖𥼀񽇪𘆠𲌤􌺽󠣕𤄍𡻝𕂀");
static const Tensor<48,64> layer2(U"񍆹򫵹񌙫󘗾󘯗󺂓󍯮񺎽򱯚𛺗󞘛󹐡񶯔򻘧󍄟󀾽񽅼򳳷𐦓󬬎𧏛𻻠󎪉𰘾񅷒򓴄񜤣󬺷󍏓񑺺󍔂񇈽󶃰񛵎򬲋󴨓𸏖􊞞񍌅𰚽񸉚񋯅򓪋󠓖񙯝󦩌󍎢񪊾􊍚򣷀򑑫󯋢󱯏򕰐񍉡𐀾􀌂󃻠􀕋󨄗󊯩򱯱󍉑􅬼񉖐󫷎򲤳󛙙񦏖󢷶󍬖𾒽󊎨󛶳󡤫󴼳􋯂󦆩񍳝򰰾񒪾󻶟󷹳󪹷𫏯򔍋󎤟󃖾񝗳󣰵򚠣󤒿󐯊󤛛󌚺󯒼􎶢󃹵󓷛󿚃􅏖𦑯񍞦󹴼񰩺򓰤򶢃󓳵򭏌󖞧񌱪񛈼𩓹񃳏򬤃󌊆򽏀򌒏񌓚𹬼𨟬𳱛󈟣󜽘򗏆򗮛񌽽󶔻򑠉󓰩󢥓󜯖򢏎𣚵񌮋󹨼񌁉󃳴󮩣󝽯񤎰򶞫񌆯󛀼𻓻񓳒񵴃󜅾򰏁񬪬񌟨􉜼𛪴񣮣񀠣󛫇򮏋򫒍񌏮𹠼􂀨󣳯󘥃󚩱򢏍򕀭񋟄𷼼񌐚񃳋𚟃󗩨򮏃𠓺񌀝򊰼󪘚񓲭񂊓󂭮򞏆󺮱񌶾򷔼񂠪𳲈󤵣󛝬򸏏􅎣񌬷𤼻󪡧򳲅𬣓󖳡򏏈򥡬񌡬󫀼𙖘򣲺񮫃󚑈𵎿򯣿􉾐򯼍􈼏𠃗𓁿򏏴􎾮󠔃􁽿񿼁󽾐򐗷􃽿􎳾􎂟򟟽􇾱🠆􅽏򯣽𚼾󯟱􅿮񠐀🾟􏬂􏁟󀃾𓾯󟸂𒂿򿫻􏀿󠃪􎀐𰀁𐾮򀐀𔀰𠌀􉿿򯧼𐾿󍼂𑾿󯸁􍃏򟴀􏿟􏼏󾼭󿫟𙁯󏛯󻃝󿨔𜼟񮨝􃻡򰫸󾻰򞓰𡂟𿓬𝻞񂌎󵺮𞻥𞿿񎣲󟻞񠤇􋾿􏬰􀾁񰣨󶷎𠌙􂀭򽇓􍁱󿤇󲷭񿔉𭾯򍏒󢿠󱧺𔶾𭛪🇿񠟖󱴞𐨘􅀽򭿔󫂱󯐂󭶭󎌃𫾐񐀃􎀏󯫼󶀟򟿽􎾏󠷿𔿐𰈃􏸯󏻿𒁏󀟾􌀟򀓸􈀎򰘄刟󿫻󺀀𰋽􌾟󁌆𐁐񐋿𐇎򾷪􄳱𰈃󼺎󿏙𴽠񿛳􁽿𢗸𞻏𯓵󺇟񯧩󽼟񎐣􋿎񾫬󼸡񐄀󻼟񞿟𫿐񾋦󸻭򲛼𙿏򰈅𐿏􎷽𐾯󠛽􎂠񀀁𐾠񏸁􎀟󟯼􏿮񀃿􋿐񰏾󠾏󠐁𒀿􁠄􋾏󀈁􎂰񠋽𑿯򯯯􏀐񐓲􀁑𠇼􋀎􏈊𖾰🧿󽽀񮣸􉾐񏧲𗹟򰓾􏼎򀄆𑾿񀋳󽀲𯼀􎀟򮴀􎾯􏐀󸽐𞴜𳃒񠗛𷿲𢰔𹼭𢧻𽌑񂳺󢈯󢈟𡈀𝐦􆌃𡰮􋳲򿤭𽆢󰓠𹂣𒸡񀁭󢴍𻋱񢷸󢈟򰇼􉿿󽴄🿠񯸃􅳰󟼆𗀐񟗑𜂀𐔁𓽭󐗸􍾟󟻶󧁰񏷽􆿀񝻽󺿯򯏸𓷏󿟾􉽰󀛓𖾰🧾􍽯񐀅􊽟򿗫􃽞򿏨󾺟𿋹󠼯򟷹􆻯𞷱􉿿򟏩𙹟🧼􊽯񐏳󹼯򞳷􀂐𰋿󻾿𿋺󻼯𿃼𜿯񰿷􇽰򮯷𔄏󟸂𕻿򐃧𒾿󐧧𑀮񿫽􆂾񏬂𖼿񞻹𐁏󂏲􅼟򟼃􏁟򏳳􆼟󿼢󢴽𝴫􌿯󎻡󻾾󯬆𓻾󮳽󼼠򑇠󰹿󾟴𚃭򮛫󸹯񠌋󽼞򟠊􊁠󾓫󭺀񯜅𖺯𮧵􊽠𰃽􎾯󿨄􋹰񀈅􋾿󀏮𐁐🴁􏿞𠋻𓀐𠇽󸁯󯫾𔀠𾬁𔿐񯴅𐅿󠐄􏿟􀋐𐀰𿬀􉿡󯴄􌿀𰄀􁿿򿯾􈁟󐣾􊿰񀇻𔼟򰄁𐿰𯳱􍿿򐓹􏿲𰛽􈾿󟨃𸁐񏳻𓁏󍧻􌿯󰓸𓾰𯼄𑾟򰔃􋁟򠓹􏿞󿿻􋁏󯰃𒀐񟴂𔾠񾓻𕿰񟤃􉷐񠈆𓿟󰀑𓀟򐇻𓀿𿿻􈿯󠐂𝂠󐰋󧿿򰠎🂟󿳴􎅀󠬍𒼿񰏻𠄠󰫣􇂑𰔅𔀎󟗻𑅰󐬇􎾟󑄉𙃏󰀀􂁠񡈍𣾿𿷻𑾿򏫽𐀀󟯾􉾿􏼇􍀀𠏿􏾠񐘁􊀀🿺􏾯񿻽􎁯򰈍𓿠𰀃𐾐񰏾𒿟󟳻󽁟󰐅􍾿􀻹􌾏󠐃𒺯򰏿𐀠𐐓𔿯󿿺𑿟򠋽􊿿󟿽󽾀𯿽􎿐񝴅𓁠񀄂􊾯􏻼𓿰񐇪𑾀𠇼􍀐󟯼􊀟󰈂􄿠𐇺𖾀𝏻􌀟󟻿􌃰𐏺𑁀񐃜􉾐񀇸𓁡񟛹􋾿󿨃󠀰񏤀􋿐񞨆𑁀񀌂􍺿񟏵􌀀𰗽􌾯􀿨󳄟󐄁𖃞󞠓𜾟򯸊󼹱񐳻􎽿񾻤🂏񟘁𐀰򐛼􉽰𿰃𗁟󀄀𓃎󾜓𥸞򞇫𯃟󯷔󠳾񒜔􃽭𭓐󳊁񟓽󥶽򾘦𣼏򜿘󣵂򁏸􄹎򎇯𜃏󏟝󴴞񰰈􌾝𝯏󪈱򏟷𐾟􏧹􋾎󟳼􈾿󰔁􊿿󠀀𕿀񐼄􏾠𐇾𒅐𐈀􋀐񏰋􋀀񏷿𕁀򏤁𕾠𿷿􃿯􏬃𐀀𰐨𹉢􎟹𶋟򯋫𑼟󐳫𚁀񐻤􏄠񀈁􆀱񁀋󷾐𾨐𞅁񎷿􌁟􎻽𙾁򱈝𪼐𡀜󠷽򀯼𐆍𐔄􎿟󰋿󾿀񀐂𖀐񏸅𔿯󿳿􌅐񐓻𓁀🼅𕀯󐇻𒾱🧼𔿯󯨅󮀯󰐄􎾿󍰀𖁠񿳿􎄏򿬅𑿀𰄓􍾰񠃹􊾿􏴆𓾿󐃾􃀿󿳿𐿯󿟾􋾠𯴂􍾐񟻾𑀰񀓫􎿟󠛼𑀰􀄀𕾟󀗽󹿏򟼀􋾏􀇸􃽿򯛶𓁯򯳽􉽎􀈕􇿏򟳲􀀱񟟹􉿯򏛼􍿟󿣽􃼐𡏻􋾟󯗲𔅟𯫺𔽾󠏴􉁀񯳽𒾯🷹𕿿򐀀𪾯󰃽􊁐𐌁𒀀񟼅􉶐𿯽𔿐𐈚𑾟󐀀𒀞󠘁􌀰𠛼󵀐🬂􊁠񑈅𗿐𞛶𗁰𐇻𙽮񠨕􌀏󠣫󪀰򟟻􊃏󮠏􋽯񿣯􄹐񟃼􏀿򀋹𐿏󏿶􌾿󀔔𜁠󯧭󼁁򐌁􊿰񏬂𤁀𐈂𓁀󁟽𓁐𿯼𛀀񰏿􎿟󐃲􎀰񠗿􈂏󏴅􎿐𿸂𺿐🳽𒿟󭫼𖿰🷺􍆐񏯻𐾯􀋷𒿯󟸁􎿟򟣻􉿟􏬂𠁏򿬁􊁏󁫻𒿟󿬃𕂰񠇻􎿿􏰎𑀐񰈂􎀰󟸄􊿿􏿼𐷭򾷥􀅜􏼆𑂍🈫󟀏𿔉󳷲󍋿􊿀𬿬𩳰🋳𔹾񡷐𐸞񯧝𑈽𠋤刜򰌧󟀯󿤆󯼒󝋽􆿯濆󟂟򯳺􊼿󭗽𓽟񯋿𒸏􏛾􏿟񿷡􌾯󯫺􎁝򰟬􊀏􏻻󟁿񰇿𑿿󽌉𝾞􎿶𕴠񾿺𑁐𐇺𕁯􏳻𓀯󯳲􍁟򯴂􎀐򐐃􋀏󐄇󻿰𠃻𑀰𮠅􎀿󿴄􌾐񯷼􎀰🷱􎀠񰇻𑀱􀌁𖿾𠳻􏀀񀌋󮁀񟘉𛿰󽇷􌃯􏿺𗵯󿴁􋾿򐃗􎿟򠔈𙀿򰣶𛿰𯰃􉁟󟨀𒀡񾷻𓽑񁀑𜴟򠛻𙃐򟟐􎾯𠌅𗾍󀗿􆃰􀷶󢁿򞼘𢃐󽈅𒾀򐨇𘴏󀟬𣃱񁇏􈁿񰼉𚾭𐀀􌁀񠃻􎿏󡗾􋀿󐔀𓿟󿴃􋾐񀋺􌁀񀐂𓿞󯠀𑿐񏿻􋿠񯫽𒀿󿷻􌾀񠌅𓃰񯨂𓿿󟳞􎿿󏧻􎀰𰀂𑀰𐌀􌁀񟯽􇿀򞫼𒿿󿤀𑸯󐈀𒀟򠣖𒁀𯻽􈁏󀇻􄁏󀈂􂽯򰃻𐿐񯼁􏁏􏷽􎿏􀌂􊾠񯻯􋾯󟫼𑿎򟤁𓿯󟼁􉿿󰐄𔀏򡬆􊾀񐀃􉅰񯸃𓿏󠋺𐾯􏯼􋀡􏴀􍿿򯤂𔀀𯬈􆻰񐏻􍽀🯵𕆏󏟶𚿟𐜀􆾯򿿻􂁐񾿳󽾯󏌆󯼯򯃵􇽐𠏹𑽟󯋴􍷏񯻷𐀐𯘊􏀟򐐀􋀠􏰃􆀿󯼆􇿯󐀃𕀀򠳾𔽠𯫾𑇿󿰁𐿀񟣳􍿯󏼂􊿟򠃴􇿿󰃼󢀟򠇸􉶠񠗸􊾿󰗢􉹿񿓺􍾭󟷨􎽯󯘂󯽮󏣺􃽟󍧾🿰𐀅􉶠󑣵􊿏󿫒𖹯򟛺𐀍󰐚􄾏򟳿􆿾󟣼􋀎󾸆𠿿򏧿󺻰򏠁􌀀𯇮𝁟򯳲􎸾􀛾󿽾􏧺􋀾񟷼􋿏񯤃􎽿񿗻󿻠񁛿𐀟󰈁𕻠񏧽􏾰񀟣􊿠🷽𒿯􏼄𐀰𯴃􁀀𰃿􋀏󠯹􏿰񠋾􌄯󿫹𕾿򯿽􍀰񠛿𑿝񟴀􈾞󏻻􉿏󯼄󳽿󰋽􊀟򾏹𑾯򿷶𑹟󀌕􈾟򿳧􈀐򠘀𓀯񟻽󹁏󰃿󿀀𐜃􊽯󾫽􍼰񏯽􊀏򰃹􉀠𰏿𑀁򐏼􎾐񐄅𤀯􏰀􋀏󳇾𐾟󟳺􎄿򰀀􉾰𯷧𒀏񿼂𔿏񿯾􇁟򠌁𤿰🤂󿼰𾨀􌿀򿛮𘹯󯫺𕼮󠗲􌾿򰨀􀃁񟿽􍀿򞰆󿿟󿳸􍼟󯷶􍼟򟣯􊷿򀃻􁼮󯯱􍿿󯰂𔾰󟿺􊁏򰈉􏾟󠋾𓾠񑣻𒿀𿴂𗁟󐋸𓾰񠌣𔿰񏨀􊾰󀇽􇀠𰋺𦀠񏳿𔀿􏈀");
inline void infer(const float*x,float*y){
alignas(32)float q0[96];
layer0.run<false>(x,q0);
alignas(32)float q1[48];
layer1.run<true>(q0,q1);
layer2.run<true>(q1,y);
}
}
}
struct Pass{
Kick k{};
int who=-1,t=0;
V q{};
double full=0,lag=0;
};
enum class Intent{Pass,Shot,Coast,InFlight};
struct Route{
bool soft=false;
int run=0;V dir{};
double clearance=-1e6;
Intent intent=Intent::InFlight;
int kicker=-1;
Pass ball{};
bool contact=false;
V required{};
Ball next{};
unsigned walls=0;
int banks=0;
double own=0.,gap=0.,slack=0.;
bool kicks()const{return ball.k.x||ball.k.y;}
};
namespace closing {
// Maximum travel of one component after n integer friction steps.
// A legal initial vector has squared length < 801^2, including isqrt truncation.
struct Flight {
    int dist[22][801]{};
    Flight(){
        for(int j=0;j<=800;j++){
            int v=j;
            for(int h=1;h<=21;h++){dist[h][j]=dist[h-1][j]+v;v=v*97/100;}
        }
    }
    bool possible(V q,int n)const{
        if(n<1)return false;
        if(n>=21)return true;
        int x=12001-int(q.x),y=std::max(0,std::abs(int(q.y)-4000)-1000);
        auto d=dist[n];
        if(x>d[800])return false;
        if(!y)return true;
        int a=std::lower_bound(d,d+801,x)-d;
        int b=std::lower_bound(d,d+801,y)-d;
        return b<=800&&a*a+b*b<801*801;
    }
}static const flight;
inline bool active(const Frame&s){
    return finale::live&&s.left<=40&&s.scoreDiff>=-1&&!available(s.p[2],s.b)&&!available(s.p[3],s.b);
}

}

struct Motion{
Team team;
int goal=0;
Ball next{};
};
using RouteRow=std::array<float,66>;
using MotionRow=std::array<float,81>;
inline RouteRow routeRow(const Frame&s,const Route&r){
RouteRow x{};
int i=0;
auto put=[&](double v){x[i++]=float(v);};
put((s.b.x-6000.)/6000.);
put((s.b.y-4000.)/4000.);
put(s.b.vx/800.);
put(s.b.vy/800.);
for(auto&p:s.p){
put((p.p.x-s.b.x)/4000.);
put((p.p.y-s.b.y)/4000.);
put(p.v.x/400.);
put(p.v.y/400.);
put(p.cd/5.);
}
for(int j=0;j<2;++j){
put(s.acc[j].x/40.);
put(s.acc[j].y/40.);
put(s.press[j]);
}
put(s.exchanges/10.);
put(s.adaptive);
for(int t=0;t<4;++t)
put(int(r.intent)==t);
for(int j=0;j<2;++j)
put(r.kicker==j);
for(int j=0;j<2;++j)
put(r.ball.who==j);
put(r.ball.k.x/800.);
put(r.ball.k.y/800.);
put(r.required.x/40.);
put(r.required.y/40.);
put(r.contact);
put(r.ball.t/30.);
put((r.ball.q.x-s.b.x)/4000.);
put((r.ball.q.y-s.b.y)/4000.);
put(r.ball.full/1000.);
put(r.ball.lag/1000.);
put(r.own/1000.);
put(r.gap/1000.);
put((r.next.x-s.b.x)/800.);
put((r.next.y-s.b.y)/800.);
put(r.next.vx/800.);
put(r.next.vy/800.);
for(int j=0;j<8;++j)
put((r.walls>>j)&1u);
put(r.banks);
put(r.slack/500.);
return x;
}
inline MotionRow motionRow(const Frame&s,const RouteRow&x,const Catch&f,const Motion&a){
MotionRow y{};
std::copy(x.begin(),x.end(),y.begin());
int i=int(x.size());
auto put=[&](double v){y[i++]=float(v);};
for(const auto&m:a.team.a){
put(m.ax/40.);
put(m.ay/40.);
}
put(a.goal?0.:(a.next.x-s.b.x)/800.);
put(a.goal?0.:(a.next.y-s.b.y)/800.);
put(a.next.vx/800.);
put(a.next.vy/800.);
put(clip(f.error/500.,-4.,4.));
put(f.t/double(H));
put((f.q.x-s.b.x)/4000.);
put((f.q.y-s.b.y)/4000.);
put(f.who==0);
put(f.who==1);
put(a.goal);
return y;
}
inline V shadow(const Frame&s,int i,const Catch&f){
if(kite::orbit&&s.left-f.t>kite::runAt){
auto&p=s.p[i];
int h=std::clamp(f.t+3,5,12);
V origin=p.p+p.v*tab.drift[h],q=f.q;
V d0=s.p[2].p+s.p[2].v*tab.drift[h],d1=s.p[3].p+s.p[3].v*tab.drift[h];
double best=-1.e30;V move{};
for(int j=0;j<=12;j++){
V a=j==12?limited(p.v*(-.28),40.):tab.dir[(128*j+6)/12]*40.;
V t=origin+a*tab.act[h];
t.x=clip(t.x,300.,11700.);t.y=clip(t.y,300.,7700.);
V d=t-q;double dd=sq(d),l=std::sqrt(dd);
auto gap=[&](V x){
V v=x-q;
double u=clip((d.x*v.x+d.y*v.y)/(dd+1.),.08,1.);
return std::min(norm(v-d*u)+420.*(1.-u),norm(x-t));
};
double room=std::min(gap(d0),gap(d1));
double safe=std::min(1950.,room)-std::max(0.,1350.-l)-.42*std::max(0.,l-4100.)
+.21*std::min(2500.,std::min(norm(t-d0),norm(t-d1)))-.05*norm(p.v+a*3.);
if(safe>best){move=a;best=safe;}
}
return move;
}
const auto&p=s.p[i];
const auto&m=s.p[1-i];
double u[]={(p.p.x-7000)/3000,
(p.p.y-4000)/1500,
p.v.x/300,
p.v.y/250,
(m.p.x-p.p.x)/3000,
(m.p.y-4000)/1500,
m.v.x/300,
m.v.y/250,
(f.q.x-p.p.x)/3000,
(f.q.y-4000)/1500,
f.t*.1,
double(s.exchanges==1),
0,
0,
0,
0,
0,
0,
0,
0};
int l=sq(s.p[2].p-p.p)<sq(s.p[3].p-p.p)?2:3,k=12;
for(int j:{l,5-l}){
auto d=s.p[j];
u[k++]=(d.p.x-p.p.x)/2500;
u[k++]=(d.p.y-p.p.y)/1800;
u[k++]=d.v.x/300;
u[k++]=d.v.y/250;
}
for(auto&x:u)
x=clip(x,-3.,3.);
const char16_t*w=
u"澴炃溲溦沤歈漤漌榡滭焃灙穄殄狏煝溥烬烠犋统瀹湓濁班爁湸焙牯溞磶樫秴濠熵涐楓瀳溓熨畖災狨犵獛炊犌敕灧滶櫰熟欽胳昦疞濭焒烖欬燳沮熟廮畔犴滑珟熫焮歄燺泮盥泆皙潜熥瀲满潿猝甀羲牪潍犁檸烥煗溍涺棧敱樻攠玾渕潖烕玁渺片投灴煠狁玆浯澵爁漉揸葮枸籢灶濭潽灞瀛榌樜揈灻潝溿沲瓱澀疀瞍栿淂珣滂瓢熳璻璞紝猀樦紁琜甮清潥特狸湤殿瀂滨瀤秋滬梌爡渗烸沁瀏沭殠橤焸梣炽瀲昸猉甅渼犍暵淽相浀爱澐澡歌淑浍溤眳櫜櫌櫘湱澅检稌澿瓏氜漌溩烗濪眇滠篕漧椈煌沜焇檊瀌熂洪牮浱焇爂溪痩泣浟漀漿缫櫶玹疧獌溗璐湑焯电暩烟毬焦照沐橩瀟灛眆梦瀋潬疢疸煃氯狉狿砢甔粋笷瀖湁烧枖熥水猐烣碖澙甃煤畬渨氿瓥慉栭栜涔烗洗焸滟狳濎眩汉潆湸璟湋棐研樶渚榯祄梇爸犗獅殶榒汆癉焋糘癃洲狄溎溣滛涉淝瓠殂瞸炟涉海渰歂皍漛瀋爴糐濯獄琺磌灚氱洶涌挩猁杭獊熡漑瀑烕炁濜爽玀洠瑍煻瘭玽漣汱抿祇涸猎猰瀶濿犀杞焂泊瑍湊溷濺澶点溧犾痣紫摀絽攺焻渔烼焿派濱瀽熘珎皱熼灨珏泖泆疷櫾抉璸樝玏滮橒滕瘧殘泟煔沖牪檝潵暢烅畐淦怀梞歭汯濄涏潛濿灅猫犅罭猱焀法漵漬溥灪燬攒榪渍擞猣潰涟獙燀箄熧缶瀗涽漨炥溶殲狞术漡汸淐欯洒澕瓨泈澾椈碖楎瀻滾甴瘽灂燺狴坿眫杈炜獩桗漤瞻欓熆湚槹毐漣灋炴汄测煩犝玄磯窼粌瞆濔煿炲瑄治猃烝犿焍玩痼笩父澤槚熙沠濟皩琙狤潪渺樰牃殥漮爄潙殪爠狌炙漚湿禂沍皂毶渳珗炱犃漾橴爬炭翰潓狔獠璞枸瑑疶挷涌笞犏桫樗泺焇檑症滦桜熧橰氀氳猷檝熜爷泣维略珫痟焗洄溒浲樦暓瘷淦狆皌牺界潦潸瀂獌犨烡癜燛煋滘溊椺熷癣濛矠竛櫂氜椙狣止煐沐梱漇澍濓滁添浏洦淒琾擔煴殗猢痺癑爝濵沈濍瑹瘖巇癸炷汲爏水瀴桺牼皩淔浪淇涏焗濣瘘熆照痒焒疶泄瀜渒燋滕甕烿瘒燂潁犑溽煝洝椧溂潪滫涅煊滆温漜涤炙泅灘涸炤溪溥濳浙瀗瀁熹潬泜煶涺熕炇涫漄涁泂浍洖瀺瓖球檍滁皑欌澨烟濄渠檻涅瀣湖歎歐滹怠溈熍碔淵獸澓獳狔磑澔浵沓猊焀擰瀋瑯瓼淖焄溚瓬棩潟牑洊瓛欹澉滋熥烑灸椐狮澙矝渗烋皨欮浔潍淊獥狌洪淫潀灵椖潧狞焪烏洙欏猩玬矗橎溡玝燏津桳欗簞棕永溘渰涮澠灻漇牀漚捤熻牚灔澳猺檹毬櫳浚炨犺漸燧洓濯淣瀶狍椣潳烻瑩爤沜焠楯琄溩焚璽烹犮炅櫁焖浄珹禚瑑眠濠獎牾獜熴淑眽沊犓淟珰滑櫔汥炞璅瀒材澈獐潀盲昛皁渭漾掹炣浆煪甭瀂灹獄源毈曨潘椳溢晚瑦瑐漦滊爭爂款潢獗碛熷杂晆燯矠毟沇瀆憉燗磿歕矗熷瑔炐殩泬瀿獵梢瀇烙琭浆殓瀰汚煔獁涥濞滏玃森歐皂濚楳炕眾硍狱焚犖瑳殂潁滯癘琼篌毸扼桹煱痈欪璍滎殝溦秚焸漞棢歂樶棢珀瀜灑珎畗珠氫洑滦氞池疘烺瓿烷涹旅涵磃猢澊皦滳獂獞洧座流渕熔炙殾濆燵弝硵炔滯瘔瑋獉珥焝氘潐沅溯潞煣氻攰牨澲灡漍淫瀚昡琌瑁础汈牘毂炾狯湐浱歛沊煸檒當犾溈淿琙灂璣瑂瀸瓭涓瑖渝桴泤溕煪絿煝珉漥歷淗溍炴瀁澩洰浌濮熢溘濥渾湦涛源浊灂潳漯潍爨溄灊潌瀸瀫点濣洷焢濋灨漀滓栋瞜熞橃澴炻焲痔熯濡瑟洜滁燋焅淹泘珶懱琦烮桜玃溯濋毉滷澏湵樯浥孑瞃濆爼猇熂曘淮浙濳珡猸搤煯瑬狈犉獇犾枑沦檮甅牮獥灒濁淡溱癗滬珔澇汙澠珺嶎焤癞様盂爿狺濙澨瑐氶瀲漛漕煀犢晷淭湏澻煾煅欝爰歵改浡栥楿甖柠炙猽漲澴灷歙牪槰沮盇灿睠煰濂母瓿畄琬烚痃焬灁漥挿洟濗掽洭熏獇抨砲潡昦琐泐泡硲珵甆淠槇瀀氂焞演潓焤焤灁燹煃杂焀滏癝浖櫊狫梾瓅癊瀛歎牉渨癶焿桙琛渴爬甯涧溻櫂氘梷椪灁瞼爲炁瓯朽瘃洤硵瀲枔碄漀燸洎穙皋眃漩棳瀅母攂洶烩痮痘瀘浸獄珄由猯澷爑炪棩玙瓺泅歀櫍涆琰椕熢揅櫀炚玝滬焑煝溮瀸灵炒溡烖猫猯熑班湯烤洇猷焙灕煞滞獐栴殻牍沠泮烷礵眮洲瀐椄爭犲攫瘆烿溂泤浼猟滃沗澙燛礨禠晅猾甤栺枤爀皒煳柌棐牗犔棘犜瀳殂燀犅琎湊氂猊牄洍瀎濸炭睲癑牀濁楡炑槠沶漵漳狁礧爵煵淣煏滁檠瞟猶犌牱滁歿泪瓥榴烬煬淝游椭汞浆璖猄攂洬曚灪甭澵爣猊獑溓潙煖炶燺烪疯爹渄猎瘒烨澡湊烹湗獮滹焣湧犫焲漴湀滼瀷珫浵澃玩矞甯朼纎疱扽筜毺猕湧砃瘡湐痥戹挘樲牋糡玈瓼熗挂氿懚瀢湸玷歁皩殝稑瘘瀒牛珋暤糍擣止梔毢硣痃檢煱烽";
struct Hidden{
alignas(32)double w[20*32+32+32*24+24+24*2+2];
explicit Hidden(const char16_t*p){
double*dst=w;
auto pack=[&](int n,int m){
for(int j=0;j<m;j++)dst[j]=int(p[n*m+j])-28672;
dst+=m;
for(int h=0;h<n;h++)for(int j=0;j<m;j++)*dst++=int(p[j*n+h])-28672;
p+=n*m+m;
};
pack(20,32);pack(32,24);pack(24,2);
}
};
static const Hidden bank(w);
const double*weights=bank.w;
alignas(32)double a[32],b[24],y[2];
auto nn=[&](const double*__restrict x,double*__restrict z,int n,int m){
std::copy_n(weights,m,z);weights+=m;
for(int h=0;h<n;h++){
for(int j=0;j<m;j++)z[j]+=weights[j]*x[h];
weights+=m;
}
for(int j=0;j<m;j++)z[j]=(m==2?z[j]:std::max(0.,z[j]))/4096.;
};
nn(u,a,20,32);nn(a,b,32,24);nn(b,y,24,2);
return limited({y[0]*47.,y[1]*47.},40.);
}
struct SeedPolicy{
double route(const Frame&,const Route&r,const RouteRow&,int)const{
constexpr double speed=400.,turnover=2. *12000./speed;
double margin=.5*(r.ball.full+r.ball.lag);
double risk=1./(1.+std::exp(clip(margin/150.,-30.,30.)));
if(r.intent==Intent::Coast)
risk=1./(1.+std::exp(clip(std::min(margin,r.slack)/150.,-30.,30.)));
if(r.intent==Intent::Shot)
risk=1.-std::exp(std::min(0.,r.ball.full)/150.);
double remaining=r.intent==Intent::Shot?0.:norm(V{12000.,4000.}-r.ball.q);
return-(r.ball.t+remaining/speed+turnover*risk);
}
double motion(const Frame&,const Route&,const Catch&,const Motion&,const MotionRow&,
int slot)const{
return slot==0?1.:0.;
}
};
inline double runnerGap(const Frame&s,const Path&path,int i,V q,int k){
V a=limited((q-path.center[i][k])*(1./tab.act[k]),40);
V towards[2]={unit(q-path.center[2][k]),unit(q-path.center[3][k])};
double g=2000;
for(int t=2;t<=std::min(k,9);t+=2){
V runner=path.center[i][t]+a*tab.act[t];
for(int j=2;j<4;++j){
V rival=path.center[j][t]+towards[j-2]*tab.radius[t];
g=std::min(g,norm(runner-rival)-600.);
}
}
return g;
}
static bool turnGrid=false,cold137=false,enrich137=false;
 // Cleared at frame entry. Geometry depends only on the ball, the four players and the kicker.
 // The motion and single-attack scoring below still see the candidate they are competing with.
 static Route turnList[66];static int turnCount=-1;
struct Relay82{Frame origin;Route found[768];double score[768];int n,used;bool active,complete;};
static Relay82 relay82[2];
template<class Emit>inline void passRoutes(const Frame&s,const Path&path,int u,Emit&emit){
auto&bank=relay82[u];
if(!turnGrid&&!enrich137){
    if(bank.complete&&bank.active==finale::live&&!std::memcmp(&bank.origin,&s,sizeof s)){
        for(int j=0;j<bank.n;j++){
            if(j%12==0&&allowance::used(3950))return;
            emit(bank.found[j]);
        }
        return;
    }
    bank.complete=false;bank.n=0;bank.used=0;bank.active=finale::live;std::memcpy(&bank.origin,&s,sizeof s);
}
const int horizon=std::min(30,s.left-1);
if(horizon<1)
return;
const V kickerCoast=path.center[u][1];
 auto trace=[&](Kick k,bool contact,V required){
if(!(k.x||k.y))
return;
Ball b{s.b.x,s.b.y,k.x,k.y};
const V raw=s.b.pos()+V{double(k.x),double(k.y)};
V start=kickerCoast+required;
const V velocity=s.p[u].v+required;
V drift{double(int(velocity.x)*9/10),double(int(velocity.y)*9/10)};
Route r;
r.intent=Intent::Pass;
r.kicker=u;
r.contact=contact;
r.required=required;
r.ball.k=k;
r.own=norm(raw-path.center[1-u][1])-450.;
V shift{};
if(contact){
const int dx=int(raw.x-start.x),dy=int(raw.y-start.y);
const int dd=dx*dx+dy*dy;
if(!dd||dd>=450*450||(k.x-velocity.x)*dx+(k.y-velocity.y)*dy<0.)
return;
int d=int(exactRoot(dd));
shift={double((451-d)*dx/d),double((451-d)*dy/d)};
r.own=std::min(r.own,norm(raw+shift-path.center[1-u][1])-450.);
}else{
r.own=std::min(r.own,norm(raw-start)-450.);
if(r.own<-40.)
return;
}
if(turnGrid&&r.own< -5.)return;
 double full=4500,lag=4500;
int seen=0;
for(int t=1;t<=horizon&&(!turnGrid||t<=16);++t){
V pre=b.pos()+V{double(b.vx),double(b.vy)};
if(t==1&&contact){
b.x+=int(shift.x);
b.y+=int(shift.y);
}
unsigned hit=0;
if(ballStep(b,&hit))
break;
if(t==1)
r.next=b;
if(hit){
r.walls|=hit;
++r.banks;
seen=0;
}
if(hit||(contact&&t==1))
enemyGaps(s,path,pre,t,true,full,lag,true);
enemyGaps(s,path,b.pos(),t,false,full,lag,true);
 // full is a running minimum. A later bank cannot undo a failed safety margin.
 if(turnGrid&&full<80.)return;
 for(int w=0;w<2;++w){

if((seen&(1<<w))||t<(w==u?6:s.p[w].cd))
continue;
const bool locked=(contact&&w==u);
const V center=locked?start+drift*tab.drift[t-1]:path.center[w][t];
const double reach=500.+tab.radius[locked?t-1:t];
if(sq(b.pos()-center)>reach*reach)
continue;
seen|=1<<w;
r.ball.who=w;
r.ball.t=t;
r.ball.q=b.pos();
r.ball.full=full;
r.ball.lag=lag;
r.slack=reach-norm(b.pos()-center);
r.gap=runnerGap(s,path,w,r.ball.q,t);
if(finale::live&&r.intent==Intent::Pass){
   bool deep=r.ball.q.x<finale::c[18]&&r.ball.q.x<s.b.x-150.;
   bool line=(r.walls&unsigned(finale::c[17]))!=0;
   if(line||deep||(closing::active(s)&&!closing::flight.possible(r.ball.q,s.left-r.ball.t)))continue;
}
if(!turnGrid&&!enrich137){
    if(bank.n<768)bank.found[bank.n]=r;
    ++bank.n;
}
emit(r);
}
if(seen==3){
int n=horizon-t,x=b.x+n*b.vx,y=b.y+n*b.vy;
int dx=std::min(std::min(x,b.x),12000-std::max(x,b.x));
int dy=std::min(std::min(y,b.y),8000-std::max(y,b.y));
if(dx>=150&&dy>=150&&dx+dy>=1212)return;
}
}
};
// Extra sampling uses the same route validator, receiver reach and contact rules as passRoutes.
if(enrich137){
    for(int j=0;j<128;j++){
        if(!(j&7)&&allowance::used(3700))return;
        for(double v:{225.,342.,492.,578.,707.,800.})trace(impulse(tab.dir[j],v),false,{});
    }
    for(int t:{2,4,6,7,8,10,12,15,19}){
        if(allowance::used(3700))return;
        for(int w=0;w<2;w++){
            if(w==u&&t<6)continue;
            V q=path.center[w][t];
            int closer=norm(q-path.center[2][t])<norm(q-path.center[3][t])?2:3;
            V outside=unit(q-path.center[closer][t]);
            V side={outside.y,-outside.x};
            for(V offset:{outside,side,side*(-1.)}){
                V p=q+offset*std::min(930.,460.+.35*tab.radius[t]);
                p.x=clip(p.x,155.,11845.);p.y=clip(p.y,155.,7845.);
                for(int rail:{0,1,2})trace(targeted(s.b,p,t,rail),false,{});
            }
        }
    }
    return;
}

std::array<Kick,32*5+2*6*3>tried{};
int n=0;
auto ordinary=[&](Kick k){
for(int i=0;i<n;++i)
if(k.x==tried[i].x&&k.y==tried[i].y)
return;
tried[n++]=k;
trace(k,false,{});
};
static const auto grid=[](){
std::array<Kick,160>out{};
int n=0;
for(int d=0;d<128;d+=4)
for(double speed:{175.,280.,420.,620.,800.})
out[n++]=impulse(tab.dir[d],speed);
return out;
}();
if(turnGrid){
    for(int l=0;l<=22;l++){int v=((l+1)/2)*(l%2?1:-1)*29;for(int z:{-1,1}){
        if(allowance::used(4500))return;
        int vy=int(std::sqrt(640000-v*v));
        for(int w=vy;w>=vy-210;w-=60)trace(Kick{v,z*w},false,{});}
    }
}
for(Kick k:grid){tried[n++]=k;trace(k,false,{});if(n%12==0&&allowance::used(3950)){return;}}
if(s.b.x>6100&&std::min(sq(s.p[1-u].p-s.p[2].p),sq(s.p[1-u].p-s.p[3].p))<1850.*1850.)
for(int j=2;j<128;j+=8){if(j%32==2&&allowance::used(3950)){return;}for(double speed:{136.,224.,340.})trace(impulse(tab.dir[j],speed),false,{});}
for(int w=0;w<2;++w)
for(int t:{3,6,9,12,16,21})
if(t<=horizon)
for(int wall=0;wall<3;++wall)
ordinary(targeted(s.b,path.center[w][t],t,wall));
const V lock[]={{0,0},{40,0},{-40,0},{0,40},{0,-40}};
for(V a:lock){if(allowance::used(3950)){return;}
long long x,y,vx,vy;
if(!tc::safe(s,path,u,int(a.x),int(a.y),x,y,vx,vy))
continue;
V offset=kickerCoast+a-s.b.pos();
double angle=std::atan2(offset.y,offset.x);
for(int i=-8;i<=8;++i){
double theta=angle+.12*i;
const V v{std::cos(theta),std::sin(theta)};
for(double speed:{420.,620.,800.})
trace(impulse(v,speed),true,a);
}
if(!turnGrid&&!enrich137)bank.complete=bank.n<=768;
}

}
namespace danger{
struct I{
double lo,hi;
I operator+(I b)const{return{lo+b.lo,hi+b.hi};}
I operator-(I b)const{return{lo-b.hi,hi-b.lo};}
I operator-()const{return{-hi,-lo};}
double absmax()const{return std::max(-lo,hi);}
double gap(double q=0)const{return std::max({lo-q,q-hi,0.});}
I decay()const{return{std::trunc(9*lo/10),std::trunc(9*hi/10)};}
void expand(double d){lo-=d;hi+=d;}
};
struct State{
I x,y,u,v;bool free,peer,wall;
void load(const Player&p){
x={p.p.x,p.p.x};y={p.p.y,p.p.y};u={p.v.x,p.v.x};v={p.v.y,p.v.y};
free=true;peer=wall=false;
}
void advance(){
u.expand(40);v.expand(40);
x=x+u;y=y+v;
}
void axis(I&z,I&w,int hi){
if(z.lo<300){
w.lo=z.hi<300?std::max(0.,w.lo):w.lo;
w.hi=std::max(0.,w.hi);z.lo=300;z.hi=std::max(z.hi,300.);free=false;wall=true;
}
if(z.hi>hi){
w.hi=z.lo>hi?std::min(0.,w.hi):w.hi;
w.lo=std::min(0.,w.lo);z.hi=hi;z.lo=std::min(z.lo,double(hi));free=false;wall=true;
}
}
void bevel(int a,int b,int limit){
const double p=limit-(a>0?x.lo:-x.hi)-(b>0?y.lo:-y.hi);
if(p<=0)return;
free=false;wall=true;
double dist=std::ceil(p*.5);
double rate=std::max(0.,std::floor((-(a>0?u.lo:-u.hi)-(b>0?v.lo:-v.hi))*.5));
if(a>0){x.hi+=dist;u.hi+=rate;}else{x.lo-=dist;u.lo-=rate;}
if(b>0){y.hi+=dist;v.hi+=rate;}else{y.lo-=dist;v.lo-=rate;}
}
void finish(){
axis(x,u,11700);axis(y,v,7700);
constexpr int limit=1424;
bevel(1,1,limit);bevel(-1,1,limit-12000);
bevel(1,-1,limit-8000);bevel(-1,-1,limit-20000);
u=u.decay();v=v.decay();
}
};
inline void pair(const State&a,const State&b,State&m,State&n,bool peer){
I x=b.x-a.x,y=b.y-a.y;
double dx=x.gap(),dy=y.gap(),d2=dx*dx+dy*dy;
if(d2>=360000)return;
I u=b.u-a.u,v=b.v-a.v;
const double d=std::floor(std::sqrt(d2));
const double pen=std::floor((601-d)*.5);
double vel=std::ceil(.75*std::sqrt(u.absmax()*u.absmax()+v.absmax()*v.absmax()));
auto separate=[&](I delta,I&pa,I&pb,I&va,I&vb){
if(delta.hi>0||d==0){pa.lo-=pen;pb.hi+=pen;va.lo-=vel;vb.hi+=vel;}
if(delta.lo<0||d==0){pa.hi+=pen;pb.lo-=pen;va.hi+=vel;vb.lo-=vel;}
};
separate(x,m.x,n.x,m.u,n.u);separate(y,m.y,n.y,m.v,n.v);
m.free=n.free=false;
if(peer)m.peer=n.peer=true;
}
struct Window{
I x,y;double radius,freeMargin,wallMargin;V coast;
bool free,peer,wall;
};
struct Map{
static constexpr int cap=12;
Window w[cap+1][2];
const Frame&s;const Path&path;
State p[4];int built=0;
explicit Map(const Frame&f,const Path&b):s(f),path(b){for(int j=0;j<4;j++)p[j].load(f.p[j]);}
void step(){
int h=++built;
for(auto&q:p)q.advance();
State prior[4];std::copy_n(p,4,prior);
for(int j=0;j<3;j++)for(int i=j+1;i<4;i++)pair(prior[j],prior[i],p[j],p[i],j==2);
for(auto&q:p)q.finish();
for(int j=2;j<4;j++){
auto&q=p[j];auto&a=w[h][j-2];
a.x=q.x;a.y=q.y;a.free=q.free;a.peer=q.peer;a.wall=q.wall;
a.radius=41.*tab.act[h]+1.272793*(tab.act[h]-tab.drift[h]);
a.coast=path.center[j][h];
a.freeMargin=a.radius-tab.radius[h];
a.wallMargin=std::max(0.,std::max({300.-a.coast.x,a.coast.x-11700.,300.-a.coast.y,a.coast.y-7700.}));
}
}
};
}
namespace danger{
static double conf[6]={12,0.22,14,29,1.0,0.0};
struct Review{
double hard=1e6,likely=1e6;
void visit(Map&map,int k,V q,bool kickable){
if(k>Map::cap){hard=std::min(hard,0.);return;}
while(map.built<k)map.step();
for(int j=2;j<4;j++){
const auto&a=map.w[k][j-2];
double r=kickable&&map.s.p[j].cd<=k?500.:450.;
double x=a.x.gap(q.x),y=a.y.gap(q.y);
double cut=std::sqrt(x*x+y*y)-r;
double direct=norm(q-a.coast)-r-a.radius;
if(a.free)cut=std::max(cut,direct);
hard=std::min(hard,cut);
double peer=0;
if(a.peer){
int h=k;while(h>1&&map.w[h-1][j-2].peer)--h;
double speed=norm(map.s.p[2].v-map.s.p[3].v);
peer=conf[1]*(std::min(300.,tab.radius[h])+.75*(speed+82.*tab.drift[h])*tab.drift[k-h]);
}
double soft=std::max(cut,direct-a.wallMargin-peer);
if(!a.free&&cut<=0.)soft=std::min(soft,std::max(cut,direct-a.wallMargin-conf[2]));
likely=std::min(likely,soft);
}
}
void apply(Map&map,Route&r){
double old=r.ball.full;
r.clearance=std::min(old,hard);
double revised=std::min(old,likely);
if(hard<=0&&old<conf[3])revised=std::min(revised,std::max(hard,-conf[0]));
r.ball.full=std::min(old,std::max(old-240.,revised));
}
};
}
namespace danger{
inline double price(Map*mp,Kick v,Ball next,bool contact,int t,double old){
if(conf[4]==0.||old<-350.)return 0.;
Ball b=mp->s.b;b.vx=v.x;b.vy=v.y;
Review u;
for(int h=1;h<=t;h++){
V pre=b.pos()+V{double(b.vx),double(b.vy)};
if(h==1&&contact)b=next;else ballStep(b);
if(h<t)u.visit(*mp,h,b.pos(),true);
if(h==t||sq(b.pos()-pre)>.1)u.visit(*mp,h,pre,false);
}
double risk=std::max(-250.,std::min(220.,u.likely));
return conf[4]*std::max(0.,std::min(220.,old)-risk);
}
}
namespace exits{
static double cfg[5]={1,12,2000,1.8,24};
inline double edge(double y){
return std::max(0.,std::abs(y-4000.)-cfg[2])/(3700.-cfg[2]);
}
}
namespace joint{
static SupportRun*state;
inline void enter(const Frame&s,SupportRun&h,bool reset){
if(reset)h=SupportRun{};
state=&h;
for(int i=0;i<2;i++){
V q=s.p[i].p;
double d=std::min(sq(q-s.p[2].p),sq(q-s.p[3].p));
h.span[i]=d>900.*900.?h.span[i]+1:0;
if(h.actor==1-i)h.pinned=d<800.*800.?0:h.pinned+1;
if(available(s.p[i],s.b))h.mode=0;
}
}
inline V acceleration(int mode,int age,int eta,V dir){
if(mode>=10)mode-=10;int split=std::clamp(eta/2,2,4);
double factor=mode==1?-40.:mode==2?40.:age<split?40.:-40.;
return roundedAccel(dir*factor);
}
inline void commit(const Frame&s,SupportRun&h,const Route&r,const Catch&f,Team&team){
if(r.kicks()){
if(h.actor!=r.kicker){h.count=0;h.pinned=100;}
h.actor=r.kicker;++h.count;h.mode=r.run;
h.at=s.t;h.until=s.t+std::min(10,r.ball.t);
h.dx=r.dir.x;h.dy=s.flip?-r.dir.y:r.dir.y;
}
if(!h.mode)return;
int w=1-h.actor;
if(s.t>=h.until||f.who!=h.actor||sq(s.p[w].p-s.b.pos())<1050.*1050.){h.mode=0;return;}
assign(team.a[w],acceleration(h.mode,s.t-h.at,h.until-h.at,{h.dx,s.flip?-h.dy:h.dy}));
}
struct Shelf{
Route coast{};
Route slot[10]{};double best[10]={-1e10,-1e10,-1e10,-1e10,-1e10,-1e10,-1e10,-1e10,-1e10,-1e10};
V ball{};int u=-1;
void offer(const Route&r,double price){
if(r.intent==Intent::Coast)coast=r;
auto keep=[&](int i,double value){if(value>best[i]){best[i]=value;slot[i]=r;}};
if(r.intent==Intent::Shot){
keep(0,price+.018*clip(r.ball.full,-550.,450.));return;
}
if(r.intent!=Intent::Pass||r.ball.full<45.)return;
double z=price+.006*clip(r.ball.full,0.,500.)+.013*clip(r.gap,-340.,0.);
bool self=r.kicker==r.ball.who;
keep(self?1:2,z);
if(r.slack>=35.&&r.own>=12.){
double reliability=.036*clip(r.slack,0.,220.)+.018*clip(r.gap,-450.,280.)+.018*clip(r.ball.full,0.,460.)+.021*clip(r.own,0.,100.);
double inward=std::abs(ball.y-4000.)-std::abs(r.ball.q.y-4000.);
keep(self?6:7,.45*z+reliability+.006*inward-.2*r.ball.t);
keep(self?8:9,.25*z+reliability+.001*inward+.005*(r.ball.q.x-ball.x)-.45*r.ball.t);
}
if(!self){if(r.contact)keep(5,z);return;}
if(r.gap<-55.||r.ball.t>12)return;
V delta=r.ball.q-ball;
double inward=std::abs(ball.y-4000.)-std::abs(r.ball.q.y-4000.);
keep(3,.30*z+.012*inward+.002*delta.x-r.ball.t);
keep(4,.26*z+.009*delta.x+.005*std::abs(delta.y)+.003*inward-r.ball.t);
}
};
inline int category(const Route&r){
return r.intent==Intent::Shot?0:r.intent==Intent::Coast?3:r.ball.who==r.kicker?1:2;
}
inline V tangent(const Frame&s,int w,int marker){
V delta=unit(s.p[w].p-s.p[marker].p),side{-delta.y,delta.x};
V v=s.p[marker].v;double speed=v.x*side.x+v.y*side.y;
if(std::abs(speed)<8.)speed=side.y*(4000.-s.p[w].p.y)+1000.*side.x;
return speed<0.?side*(-1.):side;
}
inline void context(const Frame&s,const Route&r,const Motion&m,double regular,float*out){
int i=0;
auto put=[&](double z){out[i++]=float(clip(z,-4.,4.));};
auto dot=[](V a,V b){return a.x*b.x+a.y*b.y;};
auto vec=[&](V a,V z,double b){put(dot(a,z)/b);put(std::abs(z.x*a.y-z.y*a.x)/b);};
auto&h=*state;
int u=r.kicker,w=1-u;
V q=r.ball.q,goal{12000.,4000.},spot=s.b.pos(),g=unit(goal-q);
int t=std::clamp(r.ball.t,1,24);
int l=sq(s.p[w].p-s.p[2].p)<sq(s.p[w].p-s.p[3].p)?2:3;
auto&enemy=s.p[5-l],&mark=s.p[l],&runner=s.p[w],&actor=s.p[u];
V side=tangent(s,w,l);
put(h.actor==u?h.count/6.:0.);put(h.pinned/8.);put(h.span[w]/8.);put(s.age/60.);
for(int k=0;k<4;k++)put(r.run==k);
put(regular);put(category(r)==1);put(category(r)==2);put(s.press[3-l]);
V move{double(m.team.a[w].ax),double(m.team.a[w].ay)};
put(dot(move,side)/40.);put(dot(mark.v,side)/180.);
put(dot(runner.v,side)/180.);put(norm(runner.p-mark.p)/900.);
put((std::abs(spot.y-4000.)-std::abs(q.y-4000.))/1000.);
put(std::abs(q.y-4000.)/3000.);put(norm(goal-q)/3000.);
put((norm(goal-spot)-norm(goal-q))/1200.);
vec(spot-q,g,1200.);vec(actor.v,g,220.);vec(enemy.v,g,220.);vec(enemy.p-spot,g,2800.);
vec(s.acc[3-l],g,40.);vec(runner.v-mark.v,unit(runner.p-mark.p),160.);
for(int a:{3,6,9}){
int n=std::min(t,a);
V push=move*tab.act[n];
if(r.run==3){int swap=std::max(0,n-std::clamp(std::min(t,10)/2,2,4));push=push-move*(2.*tab.act[swap]);}
V dst=runner.p+runner.v*tab.drift[n]+push;
put(norm(dst-mark.p-mark.v*tab.drift[n])/1200.);
put(norm(dst-mark.p-mark.v*tab.drift[n]-s.acc[l-2]*std::min(8.,tab.act[n]))/1200.);
put(norm(dst-q)/4000.);put(std::abs(dst.y-4000.)/3000.);
}
for(int k=0;k<2;k++){
V dst=enemy.p+enemy.v*tab.drift[t];
if(k)dst=dst+limited(q+g*std::min(norm(goal-q)*.5,1800.)-dst,.74*tab.radius[t]);
V rel=dst-q;
vec(rel,g,1700.);put(norm(rel)/2000.);put(std::abs(dst.y-4000.)/2000.);
double lo=1e7,hi=-1e7;
for(double gy:{3070.,4000.,4930.}){
V z={12000.-q.x,gy-q.y};V dir=unit(z);
double d=clip(dot(rel,dir),0.,norm(z));
double clearance=norm(rel-dir*d)-470.-17.*(d/740.)*(d/740.);
lo=std::min(lo,clearance);hi=std::max(hi,clearance);
}
put(lo/650.);put(hi/650.);
}
auto&recv=s.p[r.ball.who];auto a=m.team.a[r.ball.who];V accel{double(a.ax),double(a.ay)};
vec(recv.p+recv.v*tab.drift[t]+accel*tab.act[t]-q,g,480.);
vec(accel,g,40.);
vec(recv.v,g,200.);
put(norm(enemy.p-q)/1800.);put(norm(mark.p-q)/1800.);
}
}
struct Shortlist{
joint::Shelf shelf;
Route r[8]{};double score[8]{};int n=0;
static bool same(const Route&a,const Route&b){
return a.kicker==b.kicker&&a.ball.k.x==b.ball.k.x&&a.ball.k.y==b.ball.k.y&&a.run==b.run&&
a.ball.who==b.ball.who&&a.ball.t==b.ball.t&&sq(a.required-b.required)==0;
}
void offer(const Route&u,double value){
shelf.offer(u,value);
if(n==8&&value<=score[7])return;
for(int i=0;i<n;i++)if(same(r[i],u))return;
int k=std::min(7,n);
while(k>0&&value>score[k-1]){score[k]=score[k-1];r[k]=r[k-1];--k;}
score[k]=value;r[k]=u;n=std::min(n+1,8);
}
int assemble(const Frame&s,Route*out){
int count=0;
auto add=[&](const Route&v){
if(count>=8||v.kicker<0)return;
for(int j=0;j<count;j++)if(same(out[j],v))return;
out[count++]=v;
};
for(int j=0;j<std::min(3,n);j++)add(r[j]);
for(int k:{0,1,2})add(shelf.slot[k]);
int u=shelf.u,w=1-u;
int l=sq(s.p[w].p-s.p[2].p)<sq(s.p[w].p-s.p[3].p)?2:3;
double dist=norm(s.p[w].p-s.p[l].p);
bool crowd=dist<1560.&&sq(s.p[w].p-s.b.pos())>1350.*1350.;
if(s.b.x>6400&&dist<2000.){
add(shelf.slot[3]);if(count<6||!crowd)add(shelf.slot[4]);
}
if(crowd){
V dir=joint::tangent(s,w,l);
int end=count;
for(int j=0;j<end&&count<8;j++)if(joint::category(out[j])==1&&out[j].ball.full>=45.){
Route v=out[j];v.dir=dir;v.run=1;add(v);
v.run=dotSign(s.p[l].v,dir)>45.?3:2;add(v);
break;
}
}
for(int j=3;j<n;j++)add(r[j]);
for(int k:{4,3,5})add(shelf.slot[k]);
return count;
}
static double dotSign(V a,V b){return a.x*b.x+a.y*b.y;}
};
template<class Policy>inline Route chooseRoute(const Frame&s,const Path&path,Policy&policy){
Shortlist top;


top.shelf.ball=s.b.pos();
top.shelf.u=available(s.p[0],s.b)?0:1;
danger::Map reach(s,path);
path.preview=&reach;
int count=0;
int seen86[2]{};
auto offer=[&](const Route&r){if(r.intent==Intent::Pass&&!turnGrid){
   auto&z=relay82[r.kicker];int k=seen86[r.kicker]++;
   if(k<z.used){top.offer(r,z.score[k]);++count;return;}
   double v=policy.route(s,r,routeRow(s,r),count++);
   if(k<768){z.score[k]=v;z.used=k+1;}
   top.offer(r,v);
}else top.offer(r,policy.route(s,r,routeRow(s,r),count++));
};
auto shot=[&](int u,Kick k,bool contact,V lock,Ball b,int t,double full,double lag,
unsigned firstWall=0){
if(!t)
return;
Route r;
r.intent=Intent::Shot;
r.kicker=u;
r.contact=contact;
r.walls=firstWall;
r.banks=int(firstWall!=0);
r.required=lock;
r.ball.k=k;
r.ball.who=u;
r.ball.t=t;
r.ball.full=full;
r.ball.lag=lag;
if(!contact){
b=s.b;
if(k.x||k.y){
b.vx=k.x;
b.vy=k.y;
}
}
danger::Review safety;
for(int h=1;h<=t;++h){
unsigned hit=0;
V pre=(h==1&&contact)?s.b.pos()+V{double(k.x),double(k.y)}:b.pos()+V{double(b.vx),double(b.vy)};
if(h>1||!contact)
ballStep(b,&hit);
if(h!=t)safety.visit(reach,h,b.pos(),true);
if(h==t||sq(b.pos()-pre)>.1)safety.visit(reach,h,pre,false);
if(h==1)
r.next=b;
if(hit){
r.walls|=hit;
++r.banks;
}
}
r.ball.q=b.pos();
safety.apply(reach,r);
offer(r);
};
const Shot direct=shots(s,path);
bool coast=false;
for(int u=0;u<2;++u){
if(!available(s.p[u],s.b))
continue;
if(!coast){
coast=true;
Route r;
r.intent=Intent::Coast;
r.kicker=u;
r.ball.who=u;
r.ball.t=1;
r.next=s.b;
ballStep(r.next,&r.walls);
r.banks=int(r.walls!=0);
r.ball.q=r.next.pos();
r.slack=500.+tab.radius[1]-norm(r.ball.q-path.center[u][1]);
r.ball.full=enemyGap(s,path,r.ball.q,1,false,0);
r.ball.lag=enemyGap(s,path,r.ball.q,1,false,2);
offer(r);
Shot natural;
if(s.b.vx||s.b.vy)
rateShot(s,path,{s.b.vx,s.b.vy},natural);
shot(u,{},false,{},{},natural.t,natural.guaranteed,natural.reactive);
}
passRoutes(s,path,u,offer);

shot(u,direct.k,false,{},{},direct.t,direct.guaranteed,direct.reactive);

if(allowance::used(5200))break;const auto push=tc::search(s,path,u);
shot(u,push.k,true,{double(push.ax),double(push.ay)},push.nb,push.t,push.guaranteed,push.re,
push.firstWall);
}
path.preview=nullptr;
if(!top.n)return Route{};
Route chosen=policy.pick(s,top);

return chosen;
}
template<int N,int H1,int H2,int Prefix>
struct ValueHead{
static constexpr int count=N*H1+H1+H1*H2+H2+H2*4+4;
alignas(32)float w[count]{};
ValueHead(const char32_t*s){
unsigned long long buf=0;int bits=0;
for(auto&f:w){
while(bits<28){buf=(buf<<20)|weightWord(*s++);bits+=20;}
bits-=28;
std::uint32_t v=std::uint32_t(buf>>bits);
v=(v&134217727u)|((v&134217728u)<<4)|939524096u;
std::memcpy(&f,&v,4);
}
}
double eval(float*x,float*cached,int slot)const{
const float*b0=w+N*H1,*w1=b0+H1,*b1=w1+H1*H2,*w2=b1+H2,*b2=w2+H2*4;
alignas(32)float a[H1],b[H2],z[4];
for(int i=slot==0?0:Prefix;i<N;++i)x[i]=std::clamp(x[i],-4.f,4.f);
if(slot==0){
std::copy_n(b0,H1,cached);
gemvAdd<Prefix,H1,false>(x,w,cached);
}
std::copy_n(cached,H1,a);
gemvAdd<N-Prefix,H1,false>(x+Prefix,w+Prefix*H1,a);
std::copy_n(b1,H2,b);
for(auto&f:a)f=std::max(0.f,f);
gemvAdd<H1,H2,false>(a,w1,b);
std::copy_n(b2,4,z);
for(auto&f:b)f=std::max(0.f,f);
gemvAdd<H2,4,false>(b,w2,z);
auto prob=[](float v){return 1./(1.+std::exp(-std::clamp(double(v),-24.,24.)));};
return-3.*prob(z[0])-.30*prob(z[1])-.32*prob(z[2])-z[3];
}
};
static ValueHead<96,64,32,40> routeNet(U"񭵐𐚣񀀍𬰀𖂥𐁐񏀀񙼰𐘫񠀆򍴀𝼝𐃗򡀀񰣐𐖚򠀅򪴀𖤵𐁛􃀀󩊠𐕣𠀅􁤀𖉸𐃏󆀀񵒐𐕤򐀄򸘀𔤵𐁨𷀀󩳠𐸚󐀆𴌀𕻚𐃞򸀀񮳐𐹯𠀅𤼀𖊻𐁌𯀀񦗐𐓓􀀅󈐀𝌍𐁛򕀀񗬐𐐹󠀍󅜀𖤙𐁓򜀀󳂐𐴷򰀅򧴀𜢔𐁑򪀀񨳠𐗀򐀍򔄀𖮾𐃥󀀀󬥠𐒒򀀎񘸀𙴐𐃤󹀀񡖠𐷨򰀌򾤀𝁆𐃙򱀀󣫀𐖜󀀎🌀𝨶𐃘򶀀󦇠𐖄􀀅𰈀𕧳𐁑񪀀񧜀𐕼򰀌񧼀𝉥𐃕񏀀󁎀𐳕񐀍𺴀𞩘𐃚񽀀󨴠𐹞񰀍󦰀𙲝𐃠񏀀񣑰𐘡򐀆񜔀𔳃𐁚𔀀񨰀𐲙󀀅񌌀𛺉𐁞񽀀񥌰𐲢򀀍񯈀𕣏𐁝𝀀񪺰𐴣𐀊󗔀𜊱𐂓󷀀󢷠𐚀󀀅󢘀𕣩𐃣󉀀񫘠𐶻񀀄򮀀𕈲𐁞󭀀󐊠𐕽񐀆𽰀𔼇𐃝𧀀񡛰𐔩򐀎𸼀𖤲𐁝󟀀󷀠𐚉󠀎򺴀𔶟𐀼󍀀񟺀𐘨񠀆񩨀𝿘𐃣𪀀󩟠𐙗򰀌򣴀𝢝𐁡𙀀񬥠𐙲񐀅󚄀𖓦𐃡􅀀󚟰𐺰󠀅񚘀𖑸𐁗𚀀񠁠𐷭򠀅󑌀𞭘𐃠𗀀󾓰𐺟񀀅񺼀𝳾𐁐񻀀񐃠𐷛󐀎񜸀𝆌𐃩𐀀񹨐𐒲񠀍󈤀𝴏𐃚𾀀񶿀𐰧򰀅򞄀𝵫𐁣򛀀󶃠𐗺񀀄󗔀𞋬𐁗􉀀󋱰𐴳񀀏񐠀𖒓𐁙򯀀񥘰𐅍񰀆𡬀𝥿𐀲󦀀񶟰𐖺񰀅𿬀𕣩𐃀󵀀󡝐𐔝񐀅𞈀𔜚𐁤􁀀񝆐𐗲󠀄򍴀𜌂𐃏𴀀󗻀𐘈󰀍򭴀𜈓𐁧󩀀󝚰𐘇񐀍򒨀𛯟𐃘󭀀󹣰𐵪򠀌󜜀𕩁𐃖򯀀񣞐𐶩𰀅𫐀𜷤𐁟󜀀񡃐𐴍󀀆𨈀𝗅𐃆򨀀󡎠𐓇򀀋𽐀𚰸𐃜𣀀󱀠𐓐󠀅󚘀𝪯𐁃𧀀󟬐𐖍􀀅󈸀𒁞𐃥򮀀󭬐𐴈𐀍񮜀𖌴𐃌􉀀񱓐𐷇󰀋񅠀𝰁𐃠𝀀󚁠𐶠񰀎񇈀𞈫𐁝򮀀󯈐𐴂􀀆𡬀𕏲𐁔򅀀񓓰𐶗􀀎𶌀𓰋𐃮򧀀󭴰𐹏򐀁񣐀𝎕𐃓󛀀󜽰𐹅󐀍󞈀𞙼𐃒󓀀󴸐𐖌򠀍򂸀𖁦𐁡󯀀󨃀𐹼򀀍󐼀𝅑𐃒𚀀󰊠𐷢􀀌򕰀𞓳𐃚󂀀󦻀𐲸񐀍򫌀𞉱𐃜󄀀񝸐𐵤򀀎𯄀𝷴𐃀򪀀󯡐𐸖򀀎񽴀𞒯𐃣񘀀񢣰𐸋񰀄򍨀𝡘𐃡񮀀󤪰𐶞􀀍񻘀𖆕𐁖𙀀󫗠𐒥𰀌𐔀𓦵𐃏򶀀󛒀𐕜𐀎񕘀𝊣𐁁򘀀󚘠𐔌𰀋󟌀𓒨𐁧𰀀󧢀𐓤񠀅𾐀𕑤𐃏𿀀񫛐𐱯󀀅񎠀𝋹𐁓򝀀񔉐𐶎񠀌򢔀𕐁𐁚𤀀񥈐𐵡򀀅񖴀𕈋𐃛񡀀񮬀𐓼󐀍񟔀𜴳𐁈񹀀񟐠𐶈񰀍򾈀𔵤𐃁󉀀񤹰𐫣񀀌􌌀𝆡𐃘񺀀󩬠𐵼񐀅󶌀𝩑𐃐񨀀񠰐𐱤򠀍񉐀𕲓𐁞򝀀󲟠𐐧񀀆񦌀𖘸𐀺󣀀󝡀𐸅񐀍𘔀𝈠𐃡򇀀󈛀𐘛񠀍󆰀𕬁𐃘򜀀󯫐𐙤񐀌󜴀𝫊𐁡򌀀񠪠𐶙𰀎񋀀𕛩𐃛󕀀񩁀𐰔򐀅򣀀𛿤𐃨󋀀񣉀𐶘󰀌󪬀𝷪𐃑𩀀񰬰𐖮񀀍򌴀𓊙𐁌򭀀󗽀𐖮󐀆𣌀𕠠𐃞򤀀󱵠𐚋񐀅򭘀𕲠𐃑񫀀󪠰𐹏󐀅𦠀𝣿𐃄𵀀񝻐𐴴𐀅􍼀𔨥𐃍򰀀񋣠𐴁􀀅򤨀𞜠𐃣򒀀󙇰𐳑􀀅񵜀𔻩𐁘򀀀򳈐𐒫󐀍򳰀𝦌𐃓򫀀񬂀𐔋􀀌񱸀𕤂𐁖󋀀񩸠𐕮󠀅󿼀𝝦𐁒􂀀񳵀𐒎󰀌󞼀𔵩𐂲񞀀񭗠𐘠򠀅󊤀𜅂𐀸󇀀󥩠𐔁󠀍񚀀𕱺𐁚𜀀󰻀𐓆󠀆𠐀𕕸𐃚񦀀񟏀𐓎񐀆丽𝿠𐃎󋀀񕹐𐶋󠀌򗘀𝳰𐁟󋀀󄄠𐗾򐀎򯐀𖜂𐃔󖀀񷻐𐷥𰀄򖈀𝋴𐃣򁀀񜑰𐘜򰀄󏀀𖚜𐃨񑀀󨅐𐸑𰀅𥔀𕮱𐁓𖀀󲩠𐗾񰀎󅼀𖪓𐃚񪀀񥲠𐸋􀀅𼼀𖐪𐁦񫀀󰊀𐘃򐀍򣨀𞋆𐃱򾀀󲓠𐘋𐀅󁤀𝞜𐁦򜀀񩔠𐳢𠀍񃤀𝯺𐃙񬀀󱴰𐰬󠀍󭰀𝄳𐃢򥀀󭁰𐸄񀀆𖌀𞂒𐃠򇀀󪋰𐑙𐀍򣘀𖸡𐁖򿀀񶀀𐖄𐀆񊌀𕘄𐁮񶀀񴘠𐸻󐀆񭤀𔧈𐃖򸀀񳀐𐺈𠀅󧴀𞂄𐃎􉀀󳇠𐸆򰀃񀌀𝷰𐃠𸀀󄤐𐶍񀀍󩤀𞃥𐁞񦀀󱩐𐲌󰀆𑬀𕓾𐁓𸀀񗶠𐶭񐀎𪌀𛾺𐃭񼀀󫂀𐺃󀀃򦈀𝓎𐃘񌀀󠈠𐸗󰀍󩸀𞛤𐃒򦀀󷎐𐖌񰀍󺐀𖃕𐁠󢀀󢁠𐹽񠀍򟐀𜾒𐃖񓀀󰎠𐷾𠀍𠈀𞒭𐃘􍀀񠣰𐳞򐀍򸌀𝶷𐃡󧀀񔌐𐴺󰀎𤨀𝭹𐃎񸀀󰚐𐸊񰀎񚌀𞎏𐃢򲀀񜮀𐷼񐀃򟨀𝆩𐃟󣀀󣨰𐶜񀀍񾘀𖒳𐁘񂀀󪇰𐭫󐀌𘈀𓳘𐃈𫀀󝋰𐕞𐀎񛼀𝍳𐁆򦀀󗗀𐔢򰀂򑌀𓯨𐁦𲀀󩌀𐓱񀀅𳔀𕒏𐂱󅀀񭦰𐱷𰀅𹠀𝐜𐃋򢀀񘔠𐶲򠀌򨌀𕑧𐁙񺀀񦍐𐵏󀀅񡬀𕈚𐃜󚀀񬲐𐓻򠀍񲸀𜰁𐁑򁀀񞘀𐶊񠀎𓐀𔈽𐃁􇀀񥷰𐃝󠀌􄔀𝂊𐃘񭀀󩹐𐯨𐀅󲘀𝩾𐃐񐀀񡔠𐯙򠀍񭠀𕳝𐁐򉀀󱩀𐲊𰀅󰬀𖘟𐃐󺀀񢐐𐶮󐀍𬴀𝍏𐃙򺀀񚺀𐘋󀀍󡀀𔓉𐃓󴀀󬍀𐘸򐀍񐬀𝄾𐁜󛀀񫃐𐲝𰀎񳠀𔔢𐃚򿀀񫽠𐶈񰀄򩤀𝽣𐃨񚀀񟡐𐵙󰀍󚐀𝎟𐃓𛀀񪟰𐗀񰀍󑔀𔪊𐁖𾀀󩠐𐗯񰀆𸜀𝿁𐃢򗀀󱻠𐚖򰀆񉸀𕞸𐃔󼀀󭑐𐸶񠀌񎴀𝬬𐁉🀀񕻐𐷁󰀅󪀀𛺑𐃑񯀀󡷐𐖔񰀆𝼀𞟧𐃣򈀀󡏐𐰴񠀅򘴀𕒟𐁌򭀀񈘀𐑿򀀎𙸀𝤳𐃓򿀀񪚐𐔏󐀌󩰀𕘙𐁖񒀀񦅐𐖳󠀅򺄀𝫶𐁓󧀀񳷠𐒱񐀌򲌀𕈷𐃆𻀀񬫠𐘗󰀄𭘀𔪇𐁌𮀀󩖰𐔗𐀍񗄀𔱁𐀾􅀀󰯰𐌌󐀆𯬀𕯣𐃚򌀀񛭐𐒊􀀆𮀀𝵂𐃒􌀀󑄀𐖷񠀌񲨀𝴲𐁞򒀀󆒐𐘠𐀎򭸀𖝖𐃃𤀀񸉠𐷧𐀄􀠀𝔲𐃣𱀀񫝐𐘛򰀅򮴀𖙎𐃧񴀀񘂐𐸩󠀍𝨀𕙺𐀿񕀀󲰰𐘟񰀎󇌀𖬂𐃕򬀀񤲐𐹅󰀅򧨀𖏤𐁧񙀀󭎰𐙖򠀍𛰀𝳱𐃰򁀀󫽀𐗊򀀆𵠀𝦂𐁤𨀀񢑀𐒦󀀍񍤀𝨂𐃕򎀀󲇠𐖪񰀍󰴀𞄀𐃤񥀀󮍐𐷾󠀅􀠀𞆅𐃟𔀀󭱐𐔘񀀍󨈀𖵲𐃓򰀀񲧐𐔫򰀅󬨀𝀩𐁭􇀀񶜠𐸨񐀆񅀀𝡘𐃟𮀀񲯐𐹠𠀆𛤀𞊅𐃝򫀀󲒐𐔆񐀆𮴀𝆁𐁘򑀀񦤐𐕐򰀄󮤀𕬮𐃔󅀀󘉀𐷡񀀆񼌀𔿱𐁣𗀀󊟐𐘦𐀌򽘀𖃪𐁓𿀀󔞐𐚖򰀅󲐀𕳆𐁭🀀񰭠𐗉򰀆򋨀𞆕𐃗𠀀󤢐𐘃򰀍󎘀𝳰𐁥򗀀񭹐𐘄𠀄󧬀𞕰𐃔򰀀񚔀𐘄󐀅򰤀𔶟𐁈󶀀󮟐𐹎󀀍𪴀𖊥𐁢񲀀󸽰𐴃򠀄򡸀𜠠𐁛𺀀󩵐𐸗򀀍񡰀𕦱𐁌󃀀񶜀𐹙򠀆񣜀𖀚𐃛𦀀񩁐𐐯󀀅𻐀𔪴𐁘󅀀󏦀𐶈񀀋񇈀𓺻𐁌񆀀󡀀𐒸򐀍􇈀𔮫𐂬􊀀󐽰𐔊󐀌􉸀𞁶𐁢𣀀񖿠𐴌􀀅󈜀𝂓𐀳󏀀񩾠𐴄􀀅򺄀𝆖𐃕򩀀󐜐𐕾􀀌򓘀𔽟𐁆󶀀񁲠𐒨򰀊򅐀𜚞𐃖򑀀󧑠𐑿􀀍𗰀𛊰𐁋󬀀񌫠𐔳𐀍񂤀𕁼𐁘񣀀󩫰𐑛򰀋𼀀𔴩𐁎󡀀󝹐𐕔򰀅񡄀𕩑𐁋𣀀󗄠𐴵􀀅񥌀𝥫𐁚󋀀񵇀𐗨󐀎񊰀𞤶𐁛򏀀󱅰𐖁񰀄򩬀𞕃𐃓򍀀󹊐𐕧𠀆𺬀𕀣𐃤񉀀󩾰𐷛񰀆򘠀𞟀𐁜􀀀󶔀𐘆􀀆󢔀𖑐𐁚񅀀󳑠𐶫򠀄󛀀𖐵𐁨󤀀񲍀𐖺򠀆񶜀𝳏𐃛󯀀񲟠𐶽򠀅󤔀𝊥𐁖󹀀񭖀𐎓򐀆򄜀𕞠𐃢𫀀񽙐𐘖𰀎򄠀𖧬𐁞󸀀󴻰𐘧𐀆󊌀𞊆𐃣𬀀󞯰𐵎򠀎򸼀𖱱𐃐򦀀񪐰𐴕򰀍󵈀𜈇𐃁񁀀񰹀𐶦񠀍񦬀𜷯𐁕󮀀󐆐𐒮񰀄󖼀𕞕𐃞󋀀񱗰𐖘𠀅򝈀𔳔𐃑𮀀󕳐𐖙􀀎򻘀𝒶𐃘򰀀񪊰𐘫󰀎𫠀𝱩𐃗񃀀󨉠𐗍񠀅𾄀𔞉𐂸󭀀񈽐𐖓𰀋񑌀𕱣𐁓򬀀񡞰𐖉򐀍񣰀𜪷𐃉󮀀󞖐𐔆󐀅񴼀𔴄𐁘񁀀񮻠𐖇񐀍򆐀𞣆𐁡𜀀񟲰𐗑񰀎񶐀𖢅𐁙𱀀񧬐𐚰񐀋𑴀𚲗𐃙󇀀󉼐𐹖򐀆򝸀𖤻𐁦󏀀񶻠𐚪󐀎𬨀𖯭𐁖񾀀󽦰𐙬򠀆󁐀𞨘𐃘񆀀񧏠𐳙񐀆򧜀𞦏𐁪𸀀󺤐𐘱󀀍􃸀𞲩𐃡󑀀󼛐𐽆󐀎񏜀𞅑𐃧󓀀񶝠𐸂󀀎󺨀𕶛𐃲񽀀󯭰𐛜𐀎񅴀𞉞𐃨񽀀󾍠𐹨񐀆𗴀𞴪𐃮󈀀󽩰𐸏񰀏𭠀𞴮𐁡򜀀󹄰𐴼򰀅􇘀𖚱𐃥򪀀񺕀𐘶󀀆򪼀𖫦𐁛󥀀󮭰𐸱񀀆򡸀𔼕𐁛𸀀񽘰𐖠񀀆񘰀𝫩𐁘򟀀󊨀𐯓񠀅򝔀𕻰𐃖󴀀󑆐𐷌󠀆񰌀𕋐𐁣򳀀󀇀𐗹𐀍򏬀𖆠𐁔󿀀򥼐𐚟񠀅􍈀𕜑𐁭𿀀񵺐𐓣󠀆񴴀𞂌𐃕𫀀񪤰𐕬򀀃򑔀𝥘𐁢񧀀񬈰𐘃񐀄󪼀𞐴𐃗򷀀񣏰𐘏𐀅򘨀𔸷𐁍𫀀񣬠𐸻𠀌􉔀𖅦𐁠􄀀󸡐𐶝󰀌򏐀𜃻𐁠񯀀󢮠𐸊򠀅񬨀𕜣𐁔󛀀񸼐𐸸󐀆񘀀𕫀𐃑𗀀񩲠𐒓􀀄􂈀𝔝𐁘񇀀񟤐𐶤𐀃񲔀𛡖𐃍񀀀󦊠𐔠򰀍򉌀𕍓𐂺𺀀񝶠𐓪𐀌𑠀𞂪𐁡󨀀󡂐𐶂𰀅򿈀𝅫𐁐򝀀񤯀𐮔񰀅򘴀𝘉𐁙񦀀󚢀𐕅򠀄𜼀𕋿𐃕𲀀񨇠𐐍򠀅𕔀𜙳𐃛񭀀󤁠𐐥񰀃򴐀𓣩𐁚񐀀񢈠𐕠򀀍󌘀𜰉𐁖򲀀󠽰𐖹􀀁􃠀𕣐𐁎򯀀󣢐𐗷񀀃򯼀𕦯𐂨󺀀󛾰𐶯󐀅򭀀𝏏𐂻󊀀񳖐𐗵񠀍󟨀𞜤𐃔񼀀󦡀𐐰򰀅𦈀𞉴𐃅􌀀󵼐𐯛𠀆񣔀𕜢𐃨󀀀󒢐𐷠񐀆򚘀𞗳𐁠󤀀󱯐𐙢󠀆󠼀𖈋𐁛🀀󰣠𐷍񐀄󦤀𜶪𐁭𖀀񠣰𐖊򠀆򧔀𞋪𐃘􇀀񷷰𐶡򰀄󃄀𞁾𐁘󦀀񲴐𐔱񐀆񩰀𞁅𐃏򴀀񼹠𐐛𐀎򐀀𖱔𐁥򲀀󳶰𐘋񐀆򅼀𞏳𐃦񸀀񧀠𐴻񀀎󖘀𖭞𐂹򾀀񪣀𐸣񀀎𠠀𔷢𐁡񹀀񱊐𐷉𠀍񣜀𛗫𐁁􋀀󝱰𐔋򰀊񱬀𖄆𐃀󪀀񢤀𐴧򀀍𛼀𝉏𐂪􊀀󠠰𐓝󠀎󦌀𓎲𐃒𖀀񨝰𐘸񐀍򍸀𞁼𐃕󌀀󘣀𐘟񀀁󞘀𝠲𐁘򇀀󊆰𐒭񐀋𙨀𜽊𐃘򫀀񓾀𐒡񰀍𿴀𓦿𐁔򷀀񣶀𐓑󠀍񸠀𛧪𐁗󬀀󌵠𐳩񰀅򐤀𞭊𐁢򄀀󕽀𐘏򰀎򙨀𖊹𐃈򢀀񲆰𐚒󀀍𭀀𕥔𐃂򉀀󗵀𐹍񀀍򣄀𖜔𐁤󦀀񫨀𐚙򰀎𣀀𖷺𐁙򅀀󾬠𐚳󐀆󈼀𞊀𐃝񋀀񵔰𐱕󠀆󉄀🀇𐁬񹀀󢛐𐘍􀀎񏜀𞻍𐃨󍀀󽗠𐼯𠀎򌬀𞧖𐃩󗀀񻖰𐹱񰀏𯔀𞀢𐃳􋀀󢵠𐚨󠀎񐀀𞉞𐃤򊀀󻨰𐸠𰀅󖔀𞳲𐃪򟀀󽯠𐷉󠀏𸔀𞬜𐁡򚀀󶷐𐔻򐀄򗨀𖚻𐃤󆀀񵺀𐙝򰀆򨄀𖜸𐃐󺀀󱮠𐺓𰀆𱼀𖂸𐁞󠀀򀖠𐷚򠀎񃰀𖚒𐃇򭀀񤝰𐴢󠀍󈈀𝏭𐃅󾀀󱢐𐔒񀀎򵰀𒣻𐁚򨀀񝕰𐵎󠀍󁔀𞌂𐁟𷀀󦉐𐏸𐀆𘈀𕬍𐁜򡀀󩠠𐗑󐀍𪬀𞘁𐀹󞀀󱯀𐓓󠀆𷘀𕩍𐁌򌀀񫫠𐗧򰀆𞨀𕛮𐁞򡀀󮠠𐲢񰀍𕜀𕪧𐁙𽀀󙧀𐵲򐀅󖸀𖤽𐁝𸀀񶞀𐘑𰀍𥰀𖀴𐁩򧀀󰉰𐶧򀀍򨌀𝈽𐃝󈀀񰿐𐗌񐀊󗠀𝥠𐁔񓀀񹙰𐳇󐀌󼜀𖓅𐁥󃀀󠤐𐵊񐀋򺐀𝀀𐁙򘀀󊟰𐖙𰀎񴄀𝙹𐁋􋀀󣂠𐓭򰀍𯔀𕕝𐁠򶀀󓄰𐐩󐀍򖬀𝈍𐁆򐀀󤼠𐒑󠀎񅴀𞑒𐁔𥀀񄃀𐳸󠀅񛨀𒼛𐁢𤀀󧟰𐱖􀀆𓜀𛶳𐃖􉀀󷋰𐮷񠀌򩌀𜣸𐃖𨀀񘠠𐮥𰀅𞘀𞁿𐁑񑀀񠱐𐳹󀀊􆔀𝟨𐁙󀀀󠼀𐴃󰀎񭔀𕦞𐂻𬀀񬃰𐙀񀀋󝼀𞁅𐁚񜀀񊏀𐸾񐀆򇤀𖒺𐁙񋀀񮡐𐶄򰀍򮈀𖅸𐃠􂀀񪵀𐷣򀀍􅴀𜀞𐁢񬀀󰷐𐘈𠀆𒘀𖬧𐁆􈀀񮚀𐵘􀀍򜤀𖄓𐃙򟀀񨌠𐵱󠀆𮌀𝃼𐁈􋀀󭊀𐸎𐀎񹐀𕱲𐁣򮀀󡭠𐕸򐀅󝄀𚈑𐁢򓀀󨻰𐷯񐀌򼴀𝙲𐁘󀀀󲫐𐴂񐀍𠰀𕁸𐃩񏀀񸆐𐺘𠀅򛸀𖰝𐃎񁀀񊥰𐖗􀀆𠤀𞬒𐁙􄀀񩁐𐗤񰀆𵴀𛙸𐃡񓀀񴂰𐶁󠀄񂀀𜅹𐃙􍀀񏳀𐴰󠀎𲬀𒠷𐃫􆀀񒀐𐖆𐀍𹈀𝤬𐃢񶀀󲿠𐘬󰀍𿘀𕍪𐁟𹀀󊪐𐘉񰀌򗼀𕒙𐃗󈀀󴭐𐑭򰀅򉐀𝮏𐁠񲀀񰟰𐳴𰀍򝌀𕴑𐁤𿀀񩣐𐘒򀀍񸨀𝛃𐃙񪀀񫸠𐗄򠀄𘴀𝺏𐁜򪀀񷸐𐑪𐀆񅐀𕤳𐃑􉀀񱈠𐚞󠀍󑀀𜲆𐁌񏀀󧈐𐴙𐀆𸘀𕺨𐃎򓀀񐂠𐖰𠀆񾜀𝕿𐃍𴀀񹒰𐙱򰀍𙸀𝅙𐀪򰀀󠴀𐓌󰀍𥘀𛾀𐃥񙀀󓑰𐕊󐀍򞌀𘧡𐁂󦀀񝺠𐘙􀀅򗐀𓷜𐃗󊀀󢏀𐑊񐀍򖨀𜲮𐃣򄀀󵸀𐘓򀀅𜀀𝪿𐁗񀀀񜟀𐕲󐀌򵄀𕔬𐁟󭀀񏱠𐵪𰀎񸀀𜰋𐃓󞀀󘃐𐴖򰀄𢴀𛼰𐃡󤀀󨆀𐰽𠀅򪼀𝖘𐀼􇀀󫼰𐗋񀀋󴬀𕟩𐃨𜀀񬕠𐭘񠀅𬈀𖅺𐁑󤀀󮡐𐗴𠀅𐤀𞝕𐁢󣀀񳧠𐗁򀀆𙄀𝅗𝅥𐃜󹀀񴶰𐸌𠀅󽼀𞀥𐃛񩀀󡏐𐔪񐀎񁨀𕽋𐁣񪀀񺼠𐳫񀀅󮠀𝱠𐃈򽀀񳜠𐶙󰀅򓘀𝢞𐁤񋀀񙴐𐢩󐀍🰀𞁻𐃧􂀀񴡀𐘴񰀅񑤀𕷟𐁚􅀀񣽀𐗍􀀍򜈀𝷨𐃄􌀀󬱐𐘄򐀎𵠀𖀐𐁐𲀀񤲀𐺒󀀆򟀀𞦆𐁘󌀀񼩐𐔅󀀅󼔀𕢅𐁢𓀀󹩠𐗼󀀅񏘀𕤸𐁤󝀀𿯀𐑼􀀍򺀀𔺔𐃐󐀀񯶰𐎝󐀍󖀀𞅷𐁂𪀀񷒀𐶿򰀄򬨀𖄒𐁓𐀀񲏐𐹡󐀍񃰀𝔙𐁑𩀀󳴀𐒅򐀋󄼀𔣖𐃞򥀀񲨐𐺤􀀅󻈀𓑑𐁚𙀀󗮀𐷑򰀎𠴀𓸿𐁙𴀀󺙰𐘀򐀄󣀀𝈓𐁘񴀀󜶐𐹸𠀂񗴀𕺑𐃠𠀀񐸠𐖞򐀍򐴀𞊁𐁁򾀀񧮰𐶀󠀄󞤀𖥭𐁁󗀀񛛀𐙒񰀆𘔀𞋬𐃧𻀀񳤐𐘘󰀍򴼀𞆝𐃏񌀀󴋀𐸧󀀅𛰀𖗷𐁨򶀀󍝠𐸅񐀆񴬀𝥠𐁛󤀀󵄀𐷾𰀅𔴀𕹼𐁝􊀀󱘐𐸲򰀎񸴀𜾡𐃬򵀀񠗠𐹯򀀎𕬀𕁜𐁜򌀀󶷐𐸝󀀅򏄀𝼆𐁚󙀀񰶐𐗨򀀃񨄀𛙏𐃬󀀀񿰐𐔻򀀎񗴀𞤼𐁐𿀀󼫠𐔲􀀍񺐀𝿟𐃎𙀀񶺠𐔌󀀎򪸀𖝱𐃦񻀀񓙐𐕝񠀆򮀀𕫇𐁖񻀀󪈐𐖺𐀍󥌀𖁟𐁢򆀀񜳠𐸣󰀍񥤀𝋒𐃕󲀀󫚀𐘘𠀅񶤀𞏗𐁚󩀀񎣐𐷻𠀅󅌀𝦚𐃎𽀀񀬠𐘍򐀌񠄀𕸀𐃪𤀀񠍀𐕦𐀍󉀀𖃾𐃫򨀀񮺠𐙛񀀌𱄀𝣣𐁀򃀀󏛰𐸢򀀍󶄀𝘁𐃃񀀀󿑰𐵾󐀆𬴀𜲣𐁠񸀀񥤀𐹃󀀎񙔀𕦄𐁘񦀀󴦀𐶆񐀍򐬀𝿣𐃝񖀀񯟐𐓬񐀍󁤀𜵥𐃞񗀀󞥀𐵾󰀍񅤀𕓑𐁢𮀀񢫀𐶤򰀎𞄀𖂒𐁜񼀀񎭠𐺊󀀎񄴀𞷰𐁢󓀀󱙠𐚧񐀅󿼀𕂇𐃰񯀀󝦀𐙕򰀆󾬀𞈻𐁜񶀀󸌀𐚰򀀆񯄀𝽴𐃨󣀀񯏠𐗠򀀍􆬀𖍒𐃐󧀀󻡐𐸆𐀌󣴀𝊶𐁡󒀀񹌀𐓫򠀏𘬀𖁖𐃕񻀀󙭰𐔘򰀆派𖧢𐁟󁀀񴞐𐗍򐀍󍴀𕎑𐁄󆀀󵏰𐰢񀀆򭄀𖀀𐃧𐀀񠉐𐗣􀀍򹄀𖚜𐃪񲀀񧔠𐘏򠀆񗨀𛵌𐃑񄀀񰥐𐔖򰀆񣐀𜋔𐁐𠀀񷬰𐙠𐀄򤐀𔤏𐃡򩀀󸢀𐺡󠀆𠤀𕧪𐂸򡀀󜌐𐘒𰀌󓴀𞡸𐁩󪀀񔔠𐴌󰀆񘌀𖂂𐁩򏀀󰪐𐗹𰀄󫰀𞯃𐃠󄀀񼵠𐘶񠀅󾰀𞆴𐃨𻀀󛭐𐏖񠀆񖰀𖄲𐁡󎀀񡒀𐷤󠀍𻄀𖘗𐃪󸀀󒑀𐶋񰀎󌬀𖣌𐁨򵀀󚬐𐸃󠀅򗐀𝷚𐁠󱀀񦹰𐖼󐀅򂠀𞜷𐁝𤀀񛫠𐘫󰀅򥤀𖖸𐃕􊀀󩘀𐐕𐀎񁰀𕩟𐁦􂀀󭼰𐨺𠀍󮤀𕻂𐀸󵀀񨋀𐗣򰀅򧈀𜙧𐁅񑀀񈖀𐷈󐀌򕰀𕭚𐃛񨀀󩇠𐗎𠀅򥴀𜽴𐁙񍀀󮅠𐔥򐀅񴄀𝏮𐁐򐀀񘳀𐶧󰀄񢬀𜤰𐁑񎀀񬡰𐶉󐀅󡨀𝞾𐃜򛀀񨉐𐗆򠀄󖤀𕈨𐃓󭀀񇀠𐖼􀀍𡔀𜧢𐁝񄀀񨜀𐏼񀀅󉌀𝷚𐃝󯀀󪪰𐵍񐀅򷸀𝠚𐃓󘀀򸣠𐷓󀀌󂘀𕳶𐁞򨀀󪌠𐷀񐀄򞄀𝝚𐁙񃀀󟊀𐔭򐀅򗠀𕴡𐃙򆀀񥻐𐕱𐀍󎐀𕣃𐁗񎀀񣇀𐰺򠀆𠐀𖂴𐁙󲀀񇶐𐔢񰀄󗴀𓺩𐁐򌀀񫛀𐕧񠀌񰄀𕪼𐁖󲀀񚰰𐒶񐀅񎴀𕹴𐃝󘀀񯍐𐸈񀀅󞬀𖆏𐁊񥀀񱙐𐶅򰀍񟀀𚪱𐁎򸀀󣶐𐶅󰀅󩠀𝺑𐃌񅀀񯐀𐮤􀀅􀔀𝊼𐃎𰀀񜵰𐵠󠀆𱴀𕲌𐁙򳀀񲖰𐒺󐀅􎠀𝮜𐁜𺀀񬪰𐯃񐀅񞬀𕵉𐃐󃀀񤙰𐓙񐀅򥠀𝶽𐁠񪀀񥦀𐶺񰀅󆨀𕟚𐁖𩀀󏐐𐘆񰀆𜰀𕈂𐀩󆀀񡮀𐑓󐀄𯀀𕕀𐁜󫀀񩺐𐐍󐀄󥈀𕷠𐁉񗀀񘈐𐔱􀀅󡬀𝰭𐁠򔀀󣨠𐗒򠀆🬀𔝿𐁝󢀀󩌀𐵋򠀂󱤀𔾋𐃔񌀀󦗀𐖹󠀍񳄀𝁕𐁟􁀀񚖰𐖽񰀍񙤀𝋌𐁀񢀀󦦰𐘭𐀅󟸀𕨊𐁞򚀀񏡐𐗷򐀍򯬀𕭢𐁛񴀀񡉠𐕬󀀄󦰀𕟣𐁄񻀀񙾠𐖪󰀍򒔀𖋲𐁘򅀀󚑀𐘫𠀍򍠀𛒒𐁐񱀀񴅐𐘆󀀆𘨀𝓼𐃘󃀀񥧐𐔓􀀌񎐀𕏮𐁚𪀀񫈀𐐒򀀅񚴀𕝶𐁒񆀀󦟀𐳙𰀍򭔀𕀫𐃔𢀀񧇰𐗍񰀅򢀀𔐚𐁆򛀀󩆀𐲃򐀅򘠀𛣋𐃓񿀀񙗠𐒍𰀌񬠀𕗢𐁞𗀀񯞀𐏇񠀌𩜀𕱧𐃙򺀀񝴰𐗩􀀅򌬀𕃻𐃈񬀀񬸰𐶍򠀅󆠀𕣊𐁘򮀀񤿀𐯀򰀅򎄀𓢧𐁘󥀀񭢠𐵃𰀅􅌀𕢉𐃌򕀀񲐠𐶀󠀊񿤀𕀧𐁤󒀀񰿀𐘹󐀍񰔀𝡢𐁛񸀀񝨀𐴴󠀅񆸀𕤕𐁘򽀀񨅐𐏾񀀅򊘀𕄐𐃖𓀀񜨰𐶹􀀄򱤀𞁮𐁗񃀀񭃀𐖗񰀅𤐀𔟑𐃘𤀀󔁠𐖔񐀋󓼀𝒨𐁍𻀀󬃰𐲑󰀅񊄀𕢐𐁞󈀀񘏀𐮗󰀅󡌀𝧚𐁊𷀀񮙀𐕤񰀅򡐀𜢥𐁜񽀀󩩐𐖴򀀅򮨀𔒂𐁓𤀀󵌐𐱤󐀆򓈀𝦘𐃙󨀀󪤰𐕞򀀌򿄀𕼑𐁡񇀀󹹐𐶪򀀌󫜀𞠿𐁨񍀀񱄀𐲡򐀍󀰀𖃔𐃠񯀀󱂠𐒠󰀆𞸀𞞬𐁞񴀀񠻰𐹫𠀅򾤀𝯛𐁚󴀀󮈐𐘹򀀅򟀀𖡩𐁙򍀀񺄰𐚞󐀆𧴀𕛇𐁡񊀀󮵀𐹛󀀍򚘀𞙕𐃗𐀀񛨰𐳣񠀎𕠀𖁠𐁤񏀀񥈰𐸁𠀄󕸀𝬨𐃖𬀀񪶰𐴅𰀆𙘀𕆑𐃔􎀀񩸀𐕣󠀄񞈀𖋃𐃖񷀀󥾐𐴌󀀆𣴀𖆭𐁘򋀀񰋠𐴻򠀍񪈀𖐟𐃥򉀀񧲐𐸻󀀌񭠀𕉎𐃜򍀀󡸠𐷿󀀍󾴀𖘲𐃠􀀀󕻰𐔨𰀄󔀀𝭷𐁢򘀀󓩰𐹽򐀎񨰀𕷫𐁖𐀀񡴐𐕜񰀍񬴀𝠳𐃒𶀀󫾐𐑪򐀅񇈀𔳰𐁝𡀀񩧐𐴯񰀌􍼀𜰧𐃏󛀀񠴀𐶡򰀍򄨀𓩱𐁘򌀀󬳀𐖏􀀍󉐀𕐁𐃧󙀀󣀰𐸿𐀎򕨀𝃕𐃐񱀀󨖀𐕠򀀆񗌀𝦸𐃆򬀀񠃠𐖈򰀍񱔀𕇩𐃙񔀀񩹠𐔮󠀍򭌀𕸨𐁝𜀀񙃠𐸨񐀍𷘀𕩒𐀹򞀀񩵠𐳰񠀍򘀀𞁥𐃓򲀀󭅰𐸌􀀎𲀀𝠯𐁚􅀀󕦠𐖇񀀍򭐀𞫖𐁖򯀀󤅐𐑣񀀎򑤀𝼃𐁨񨀀󉑰𐔲򀀍񍜀𞅠𐁏񞀀񎺰𐵾򠀋񧨀𔀴𐃣􉀀񧞐𐹓񐀌󱘀𝬮𐃃󨀀񣏐𐸢𰀆𓸀𕱧𐁙񒀀󯃠𐳅򀀎򰨀𖠪𐁡𦀀󠝠𐖳󐀎𱤀𜣠𐁊󡀀񡙰𐷓󀀌򢈀𝀙𐃋󨀀󪒠𐷣󰀋򬀀𛃉𐃨򔀀񡐠𐂚󐀍񐬀𜴳𐁉󖀀󲛐𐷮񀀆𷠀𓎔𐃜𓀀񧉰𐲲񠀎񆄀𜄅𐃑񳀀񬟠𐴾􀀅񴠀𕴭𐀲𞀀󝲠𐶤򠀅𺘀𝤐𐁙󱀀񌌠𐱄𠀆𴰀𕈂𐃑񾀀񭍰𐕈򰀃򶌀𜝜𐁒𮀀񯦰𐱿𐀆񅔀𕾠𐃓󳀀񓛰𐖍򀀅𥜀𕃡𐃑󺀀񩄠𐏷򐀄𩐀𝫴𐁎񴀀񕏐𐶫󐀆𳐀𕸐𐁞𑀀񯱰𐵈򀀎𴘀𕡋𐁚򚀀󴆀𐔜񐀅񒔀𝕬𐃠󕀀󻢐𐴘򐀌򿄀𖖺𐁨񳀀񙟠𐏔􀀍򹀀𞞅𐁉𖀀񥽐𐸎򰀍󖼀𝧏𐁤𜀀󷊀𐶫򰀎𯌀𝱼𐃣񇀀󱑐𐚨𠀄񑔀𝥰𐃈򾀀󭌰𐺅󀀅󌈀𝴀𐃧󈀀󮐰𐵴񰀅򫼀𕫬𐁜򢀀󔣐𐷶򀀍󟈀𕸕𐃠񡀀񱗠𐵼򰀍񙤀𝔦𐃔򿀀󳾀𐹔􀀅𱔀𝇟𐁃񡀀񭭀𐕷𠀅񂠀𕐦𐃚񸀀󹾐𐘬񠀆񲨀𝡆𐃒𮀀󰃰𐙽󰀍󷤀𖿄𐁤𗀀񺝰𐸋񐀆𼀀𕳆𐃤𵀀񼪀𐺐𠀆񙴀𖲾𐃠󟀀񲔰𐙬𰀎񼄀𝜀𐁠򣀀󉜀𐙗򐀎񚌀𖠋𐁥񋀀񂓰𐙀𰀆򱴀𝪏𐁣񆀀񫡠𐵟󠀍󻴀𖇯𐃟򕀀󢮰𐸊󀀍򯠀𞎚𐃢񗀀񏉀𐶨􀀎𮌀𞏁𐁤𴀀󩓀𐘹𠀆񰰀𞂾𐁘򢀀󠊀𐚬񠀆𿜀𝰮𐃦򾀀󺦠𐚍𰀎񑄀𖄦𐁔򜀀񠹠𐲻󰀆񍈀𖇵𐃟􃀀󫈰𐗯򐀎󟬀𖋕𐁤󛀀󱬀𐷾󀀎򡘀𝇚𐃤񆀀񮄀𐘇򰀎򼌀𛋞𐁧񏀀񴄀𐷑񰀌𗼀𖣂𐃧􊀀񶇐𐸏񰀎󘀀𕦐𐃨񥀀񱴀𐘑򀀅􌜀𖊏𐁝򝀀񣾰𐘒򰀎񱨀𕏆𐁢񥀀󶦰𐹚򰀍𨴀𕼟𐁘𒀀񰶠𐏦𠀅񛤀𖝍𐁦𺀀񳫰𐙊񰀅󗼀𞒶𐁢񤀀񌬰𐚦𐀅򼄀𝮘𐃙򦀀񣚰𐛐󰀆򹤀𕩆𐁣𣀀񥵰𐖉񀀅򾘀𕡝𐁛󌀀󸮠𐔉񠀅񁤀𝣶𐃚𵀀󯥠𐖋󐀆𩌀𝖟𐃋𴀀񸸰𐸕󐀆񼤀𖧚𐃓􏀀󥏰𐺍󰀍𼸀𝄎𐃋󕀀񩎠𐖱𐀎𙸀𜠇𐃣񣀀񺩐𐵯񐀎򱰀𝡟𐂷򦀀󣈠𐴛򀀍򔸀𕺨𐃞񖀀󶙰𐷑󐀆𠘀𖨌𐃢񋀀󦢀𐷗򰀆񁀀𞧥𐃅񿀀󹃐𐺐񐀍񢀀𕾾𐁏󯀀񰃀𐘞󰀍󢠀𔛰𐁎򣀀񮄐𐘀󰀏𦼀𛲚𐁈󲀀󮬰𐔪񐀎񜬀𕩧𐁖񑀀󹛠𐗝񀀍񗀀𝈰𐃒􊀀󟣀𐔪򐀅󟰀🗜𐁛򟀀󂺐𐖬󐀄򝤀𕛅𐃨𪀀񙄀𐖹񀀅񗴀𝠆𐁜󼀀󮵠𐴄𐀅򳸀𕵔𐃬𨀀􀐰𐺱𐀋񶨀𖌏𐃑𫀀󻲀𐖈󠀎򒼀𕀑𐁟󣀀񫉰𐑚򠀄񲔀𜷥𐁤񿀀񥭠𐙚𰀍򠄀𜧩𐀯񿀀񊊐𐷾𐀅񎌀𕂩𐃊򓀀󕸰𐷷򐀅򛼀𜡒𐁙񳀀񛋠𐺷򰀆񆀀𕤡𐃨򤀀񠫀𐵮񰀅󥰀𕺪𐃟󳀀󯔰𐗉񀀎񅘀𜵮𐃞񟀀񫦐𐘂󀀏𯬀𜦉𐃘򽀀񪝰𐕛񠀌򴌀𞧎𐁚񃀀񰤀𐘁񀀎𖐀𕭚𐃈񧀀񯃰𐎸󠀅􇸀𞞢𐃨񛀀󹷰𐵵𠀃򜠀𞤱𐃘񎀀󫣰𐻀󠀍󟐀𕰅𐁢򄀀󵅠𐶈򀀎񁐀𖉔𐃒򊀀󟋀𐕙󠀅򼼀𝠯𐁞𒀀󒓰𐵭򀀅񵌀𝣑𐃗񬀀񧓰𐵺󀀍򞴀𞦞𐁒򃀀񓈐𐘏𐀍򡌀𔁽𐁠񣀀񦋰𐴾񰀅𼴀𖀊𐁛􋀀󪡀𐵅򰀎򟠀𔼔𐃙􂀀񩨀𐹈󀀆񑔀𕱅𐁝𧀀񝞠𐸉􀀍򥠀𝯧𐁗𢀀󝿠𐔦񀀎񖸀𕌼𐁙󘀀󠚐𐗏𰀅𱼀𞈄𐁠񘀀񯓀𐗟򐀍𑄀𝤥𐃙𬀀󝋰𐘚񠀎𥌀𜦨𐁃򫀀󡔠𐒀񀀍񃨀𖅘𐃘񲀀󡏐𐗩򐀅𥀀𝘁𐁠󕀀񭻰𐘄􀀅򑤀𜃉𐃕񨀀񪕰𐍠󰀍󌜀𕢈𐁚󓀀󢳠𐴖򠀎󆴀𕊚𐁡󧀀󰒐𐰫󠀅򐜀𝏙𐁟񭀀񫓀𐶽􀀅񶄀𕨡𐀱񄀀񹜰𐲡򰀆𫴀𕃷𐃤𺀀󓿰𐴵𰀆𷄀𔡚𐃜񉀀󨺐𐻬𰀌󿬀𕜄𐁝󓀀񰄰𐵿񠀌󉌀𞆧𐁟􊀀񩶠𐼕񠀄򶘀𝰑𐁩󙀀񢮀𐖁򐀋󯀀𕮳𐀰񢀀񞟐𐗝򀀅񦨀𝏹𐃙𠀀󧎰𐸵󰀅𦔀𝸗𐁠󘀀񤮠𐳊󀀄񜸀𚰣𐃑򝀀񲡰𐶟񀀆񆀀𔉧𐁏􏀀񚼀𐕣󰀅󠜀𞐬𐃟𲀀𶷰𐒿𠀄󩄀𖙐𐃟򃀀񱩰𐱿򰀍󁠀𝥭𐃝򕀀񣸰𐼑򐀅񒬀𖚖𐃨󳀀󨋐𐰾󀀅􊴀𝾘𐁏򤀀󻭀𐸁򀀅󦀀𞁪𐁩򡀀񩆐𐗊񰀍󤌀𝦚𐃨񉀀񺪀𐸊񰀌󂘀𕻆𐁣򒀀󜗀𐮟󠀆𐜀𖔁𐁗񣀀󭶐𐙨󠀋񊀀𖕔𐁡󙀀񳎰𐔕𰀎򛘀𖏩𐁍򄀀񴥰𐗘󀀃󧼀𜃳𐃚񞀀񴛀𐖆𰀍󴐀𓸢𐁘󏀀򞁰𐕨񀀃򙠀𞃽𐃪𜀀󛰐𐷞񐀍򂐀𔡢𐁗󯀀󤍠𐮽򠀍񑄀𝐐𐁕􉀀󘐐𐏍𰀅𫀀𕧩𐃙񹀀󹶀𐔴񀀅򣼀𝑖𐁘𼀀񥏐𐷺󀀅򙼀𚾯𐃅󓀀󪖰𐖦􀀅󁌀𝠈𐀾񦀀񨅀𐔲󰀌򚐀𔿠𐃢򈀀󦪐𐮞񠀆񛠀𝼻𐁘򱀀񢴠𐙂񠀎󑼀𕀑𐃡􁀀󨉐𐫝򰀋񔀀𖝲𐃗󵀀񱔰𐶚񰀄󟔀𖑫𐃥󑀀񲛀𐲚󀀅񹼀𞔾𐁦񱀀񫦠𐲍󰀎񘈀𖇻𐃑􅀀񵞰𐖈𰀍򱜀𖓼𐃔󋀀񩱀𐸦񠀅𸌀𕲖𐃰򩀀󨦠𐘢򰀎򕔀𞉃𐃞𶀀񭂠𐺘󰀍𙜀𞶏𐃡񔀀񟿰𐻃􀀆𗰀𝵙𐁐񨀀󨩐𐗼񐀎򆼀𖏬𐃛򩀀񩠀𐷏񀀆񞤀𞑺𐂩󝀀񸗠𐘘󀀍𷬀𞋣𐁦󢀀󭫀𐙣𐀆𒬀𕫀𐃢􊀀󻟰𐘛󠀆𬠀𖄥𐁚󣀀񭀰𐎤𐀅򦼀𖗽𐁡󝀀󠽰𐳑󠀍񐼀𕃌𐁓󌀀󠋰𐱏𰀎󍄀𔺧𐃚𗀀󒤰𐰏󠀄񸬀𓂾𐁨𵀀񨡰𐕱򠀍򚘀𝗭𐁗񠀀񱐀𐯸񠀎񣬀𞢸𐁝񲀀󟣀𐐰󠀍񢠀𝤠𐀣񐀀񙻠𐘁񠀍󑀀𕮩𐁜󻀀񖏀𐳩񰀅󫨀𛑅𐁚𪀀󫻰𐳫򐀎񕀀𝹪𐃙󟀀񹇀𐹅󠀍򶄀𜌶𐁡󬀀󼶠𐵨󰀎𱘀𞛞𐁄𕀀󩻀𐘲񰀃񆨀𕼍𐀳񎀀󺘐𐼇𠀍򄄀𞒱𐃦񺀀󼑰𐸷򀀅𞴀𝍦𐃨򗀀󰛀𐹂򠀆񁌀𞂹𐃨󢀀󽒀𐗱󐀏𧀀𝾡𐃦񬀀󾮠𐺻󐀎򩸀𞾮𐃧񐀀󽣀𐒈􀀄񙔀𞖂𐃩򣀀񯈐𐐷󐀌􏴀𞌄𐃬񭀀󿯠𐙈򀀅󧼀𔞱𐃢򶀀􂽐𐎛򐀎󀨀𜶒𐃭𽀀󪝐𐗗󀀏𞬀𖨘𐃉񆀀󿕰𐶵򰀎򻌀𞣖𐃠󐀀񭛀𐸘𐀍󅴀𞜋𐂾򐀀󶶐𐷖󐀍񕌀𖕑𐁉􍀀󭐰𐘘򠀎񪜀𝱆𐁡񫀀񰻠𐵆󐀅𥜀𞕖𐃧󔀀񲒀𐗐򰀎𧔀𝲁𐃢􁀀󹗰𐹌󀀎񿄀𓷑𐁘􋀀񔞐𐴭𰀆񆼀𖃥𐃛򆀀񟎐𐴚𰀆񙈀𕋭𐁜򗀀󳣀𐔱򰀅򑸀𖓱𐃚􈀀󩢐𐸙􀀎𲌀𕨔𐁟񤀀󽦠𐺳񀀂򪸀𜱡𐁕񵀀󤒰𐎅򰀎񹬀𕪰𐃨𡀀񵸠𐖿񐀎񍤀𞝅𐃜󘀀񱕠𐸌򰀍򷜀𚥽𐃨򳀀𿋰𐔩򰀅񪠀𕳬𐃩𮀀󼾰𐗡󀀎򄤀𛞋𐃢𳀀񬷰𐶼󀀍􁴀𝹎𐃤񢀀󰭀𐘟􀀌򱰀𖅔𐃠𩀀񯾀𐳂񐀅񈸀𞠋𐃡𠀀󚹰𐑀𠀅􏀀𝺎𐁄򾀀󋿰𐕹򠀎𞰀𕙯𐁬𕀀񵐐𐕕󰀅𑤀𖔚𐁛𹀀󧍰𐘃𰀎򗜀𜘯𐁙𾀀񡢐𐴀񠀄󎤀𞋤𐁑𾀀󪘠𐔹񐀆񷸀𕂦𐃛󬀀񠔀𐸈񀀌󅬀𖓵𐃘򉀀񨦰𐔄򀀆𙈀𜬻𐃓𞀀񦪠𐸛򰀊򐸀𞊜𐁕񫀀󸋐𐺣򐀅󈤀𝯲𐁕𵀀񨕀𐗔󰀅򕼀𔻔𐃨𢀀񡮀𐒝񀀆𭌀𝣬𐃙򋀀񱈰𐷿󠀎𚐀𝟪𐁐򒀀񡏐𐖞񠀎򂐀𞔒𐁢񜀀񱕐𐷷𰀆𘬀𖕜𐁟󐀀󪾀𐰵𰀅󱘀𜹗𐃙򠀀񬺀𐘒𐀎񴼀𕨌𐁔񙀀󡷠𐓽񰀍󻰀𞬖𐁖񸀀𻘰𐷲񰀆𣨀𝰋𐃔􋀀󲃐𐹋񰀅󱔀𝴛𐁖񕀀񣆰𐏥񠀎𭔀𞃑𐁃𬀀񖱀𐹎񠀆򠈀𔀝𐁡񞀀񷔠𐵾󀀎𻴀𝏡𐃚𴀀󞁠𐖗񐀅󙼀𕷇𐃥󳀀󢁀𐸽񠀌􎔀𝶞𐃞򞀀󵉠𐖊񐀎󟄀𞚨𐃧󡀀񩷰𐲠󀀆񗨀𖘺𐃚񆀀󱥀𐙌񠀄򚈀𝤾𐃟󈀀󸴰𐰸򀀍򑰀𝉠𐃚񇀀񫿰𐵍󀀋􃸀𕭮𐀸򠀀󻒰𐹺󐀅𸴀𔾤𐁎򁀀񞦠𐸡𐀎񃌀𕠡𐃑󼀀񷴰𐘩𠀍񺄀𝇲𐂲򗀀񴠐𐸆󀀅򧤀𞒞𐃕󵀀񰱀𐸬򐀄񷀀𖣗𐃜𫀀󘈰𐒺򠀍񯄀𕦼𐃡򛀀􀢀𐖿򰀍񝼀𝢱𐃗򤀀񦷐𐙤󐀆򙈀𝛺𐃛󙀀󢔀𐖇񐀎󳈀𕱪𐃎𖀀󲳐𐎿򠀎񒜀𓶍𐁣򬀀󺬰𐓯񐀅𧨀𕅜𐃢𝀀񔃰𐮏󐀎𮨀𕃝𐃗񭀀񸗐𐸩򀀅򙄀𝉝𐃚󐀀󱤰𐰤򠀅򸸀𝣏𐀹󻀀󹑀𐶯𰀅򸸀𔌀𐃩󧀀񭢐𐌃𐀅񜴀𖔶𐃞𽀀񪨰𐔌󀀅󃀀𖡉𐃞𩀀񻝠𐚇򐀆𤬀𔱻𐁑򜀀󸇰𐖿򠀅󣤀𝇋𐁖𙀀󴞀𐮰򐀎򭠀𝯸𐃦𽀀󲧠𐻁󐀃񮠀𞟢𐁚񸀀󺩐𐶁򐀍񸌀𛡷𐁜򁀀񟰰𐘶󀀍򿌀𛁕𐁕򶀀񫯀𐰯񀀅򫜀𞜦𐃠🀀󵉀𐖝򠀅񝬀𖉬𐁣𪀀󭜀𐓼󰀍𝸀𝅋𐃡󳀀󷨐𐙘𠀆񀐀𕾗𐃜󳀀󳌀𐷉񀀎🴀𗁔𐁙󭀀񧰠𐴴򠀎񤔀𖤽𐃎񖀀񭫠𐚎񀀎񉤀𕲨𐃅𘀀񷬀𐴫򰀎𤤀𞁮𐃔𻀀󚗀𐶤󐀍󿀀𞵔𐃬򹀀󭅠𐷳􀀍󱠀𕟕𐁟𗀀񮠐𐰅󠀎񰬀𓥟𐀳򲀀󴓀𐗚􀀅𽄀𞡍𐃝񠀀񶌰𐗊񠀅󭴀𞫐𐁕􆀀𲆠𐍡񀀍𿸀𝩐𐃘󄀀󫿀𐴒򐀌𡰀𖗑𐃡󠀀󜥰𐶵򠀎𙠀𓰺𐃞񰀀󩐐𐵺𐀎𪔀𝉬𐃙򔀀񩓀𐺃𐀍񕨀𕮥𐁑񾀀󵤠𐗝񀀎𴴀𖚭𐃑􄀀󰟐𐳪򀀍񩀀𞸹𐃝󡀀󱷰𐺦󠀄􋼀𝄵𐁕𵀀󘑰𐶑􀀍𷌀𝼜𐃦񟀀󩈠𐖯􀀍򟐀𛲛𐁔󝀀󡚀𐔣񀀎𲌀𝯅𐃧񤀀񩳠𐗒򰀎򌤀𝦞𐁉󑀀񬶐𐸐󰀆񁤀𖲛𐁟𹀀󱩰𐖹񀀍󲘀𜦷𐃞񈀀󞹐𐸂򐀄򃴀𝱪𐃢􄀀򫰀𐸗񀀎𳠀𝐹𐁛􈀀󝥀𐴭𠀎򍰀𞚥𐁖󝀀󹢀𐷱𐀆񇐀𝾄𐃚󖀀󣈠𐘶񰀎񟴀𜟉𐃌񺀀󕢰𐵷𠀅󨼀𞑋𐁝񔀀󰯐𐲙񀀍󏌀𞔷𐁩񶀀񯈐𐔥򐀎񯔀𔚹𐁯􃀀񼃐𐵻򠀎􁠀𖞦𐁙񺀀󷯠𐛐󐀅𐄀𕔿𐃙􃀀󦚀𐙆󀀆򈐀𔨠𐃚񋀀􀚰𐙱򀀍𪔀𕍫𐁥𿀀񲖠𐛢􀀎򐐀𖠒𐁜򅀀񱹀𐘀𠀍򢸀𞑮𐃊򸀀񹵀𐙙򠀎󗨀𖂘𐁡󓀀񵍐𐸔򐀍􍔀𖠧𐃒𾀀񵫀𐘂𰀆򙨀𕗼𐁨񴀀񰆀𐶉𠀆򺀀𕳁𐁡󻀀󹢠𐜧𰀎򟠀𖝣𐃰𭀀񪷐𐹚󀀎󳬀𖮡𐁭󔀀󲜐𐗡𰀅󤜀𖾁𐁠񣀀񴞰𐼨𐀅򠘀𖳢𐃨񲀀􀤠𐘮񰀅򡀀𕥘𐁣𯀀񴪀𐺚󐀆򛼀𓬩𐃟򠀀񰛀𐘅󰀍􏀀𖒕𐁥򫀀񵟀𐻞򠀏𝐀🁜𐁕񇀀񺇠𐻆𠀆𬈀𖇅𐃬􁀀󾃀𐹖򠀆󃬀𖝅𐁪𹀀񵆀𐘀􀀅󼸀𗃩𐁬𨀀󔱀𐙃񰀆󁌀𖩉𐁨񄀀񭸀𐛂𠀇𜠀𕨒𐃡𤀀񨵰𐕔𰀍𛸀𜏖𐁂򴀀񪹰𐎯򠀅񣘀𝂙𐁣󺀀󵡠𐘝򐀌񱜀𖔖𐃘򳀀󯉰𐯤𰀅񳔀𖋌𐃎𲀀󣤠𐖷󠀍󌨀𕖜𐁤󋀀󯋰𐳩󀀍򕤀𝲮𐁡󞀀󳐀𐘐򀀅򓌀𕺆𐁣󊀀󱜠𐸺򐀌􂜀𕹌𐃙򘀀󹿠𐗂򰀅񫬀𝮍𐁠񃀀󋺠𐑟􀀍񛤀𞌮𐃂򎀀󨫰𐶸󀀆𾘀𕁈𐁡󚀀񉓐𐕐𐀅񡠀𝑍𐁣𴀀񨂀𐴵􀀅񸄀𕟹𐃝󩀀񯜀𐵦򠀅󶰀𖇥𐀽񹀀󒖠𐗤𰀆𦸀𖂛𐃖𰀀񨱰𐗌􀀍󆔀𕥛𐂽񺀀񤐠𐴶󰀅󈸀𓩭𐃖𞀀󷋠𐗕𐀆𦔀𕚰𐁛񨀀󢤰𐖽򀀍򮈀𕛫𐁉𳀀󻊐𐖦񐀅򣴀𖗎𐁐𸀀񩟠𐶝𰀅󣜀𕷵𐁘󘀀񢽀𐶹𰀄󳤀𔼯𐁝򤀀󖍐𐗘󠀅􇐀𕮇𐃛𸀀񶽀𐑻񰀄񾬀𜭩𐁑𧀀󫰀𐸐񀀅󸴀𜳱𐁙󨀀󫽠𐺟򀀌󢌀𝹀𐁨񅀀񰽀𐓛􀀅󣼀𝡝𐃆􃀀󞲠𐸫𐀌񥤀𞮘𐁘𧀀񗒀𐲙󀀅󛠀𛽟𐃣𳀀񰻰𐺜󐀅񪘀𖣜𐃃𘀀񣖐𐘒򐀍񀰀𞋎𐃬򝀀񪡀𐶺󰀅󯈀𕃶𐁚󱀀󨦰𐒦󀀍󠈀𖌍𐀰񮀀󻟰𐗴􀀅􀄀𞇨𐃍󠀀󠿐𐘮򐀌󏈀𝭹𐁡񳀀񦠀𐔸𰀎򹈀𕗷𐃄񯀀񸢀𐹻񠀌񆀀𞗨𐃦񪀀󦆰𐖊򠀅􀈀𝡊𐁔󙀀񦣰𐸉󠀅󖬀𕠴𐃧󧀀󑭀𐗸񠀌򗼀𞋼𐁟񤀀󨍠𐺃󠀋􆼀𞋡𐃓򧀀񐘐𐔜񀀍򫴀𞕿𐁟񼀀񳖐𐕒𐀎񈤀𝂷𐃤󬀀񶀰𐘕󰀆򋈀𝫔𐁢򌀀񜦠𐵐򠀍򠴀𖅶𐁍𔀀󘄠𐔧󐀆򋐀𕁣𐁞󼀀󰧐𐙉󀀂󁤀𕘩𐂺񖀀񒈐𐺂𰀅򢴀𕾣𐃟򛀀񳨀𐗆񰀅򷰀𕬎𐃡񨀀񳬰𐘝񐀌󰠀𖄋𐁦򆀀󡊠𐷔񰀅򜴀𜓈𐁒񭀀񢵀𐖔𰀆񐄀𜛀𐃝񸀀󮥐𐖕񠀏򃌀𝆹𝅥𐃗񎀀񨛀𐷪񰀎񢔀𚴭𐁒򟀀󥸐𐷼􀀅򨀀𝐨𐁡򍀀񹨠𐸕򠀅􌐀𕊰𐁎񔀀񩤰𐕐񀀍񯐀𞗿𐃛󦀀񩡐𐺪򐀍򨠀𓡙𐁜񢀀񫜰𐺏𐀏𙸀𞹞𐁞󖀀񴓐𐽤񠀎񵼀𞀏𐃖󇀀񱪀𐖚𰀅򡨀𝓾𐁙󙀀󳞰𐖔򐀅򞠀𖄢𐁒񪀀󰅐𐹓򰀍𱌀𕥟𐃙񒀀񭱐𐗲𰀎񸘀𕇸𐃋򜀀񟮀𐲙󠀄񃸀𕕋𐁚򗀀󣏀𐙘񰀅򆠀𛍬𐃖󈀀󩐀𐓥𰀄񏤀𝔕𐁠񘀀󘨰𐕩𐀌󡰀𕄗𐀯􁀀񈮀𐶤򐀅󡌀𕞏𐃚򅀀񤟠𐕡򠀌񘰀𝦵𐁗𑀀񤼀𐲺񀀌򕘀𓤣𐃊􉀀󞜠𐕅򰀍񦨀𛇅𐃕񂀀񪰀𐓁󠀃𣴀𖅲𐁖񼀀󣿰𐗊󐀅򯔀𕏞𐁊򉀀񖳠𐲩򐀅𻠀𕙭𐀍򮀀󡣐𐒤󐀋𥤀𜱱𐃖򄀀񛱠𐖓򠀅򖀀𕎳𐁞󦀀񣉠𐶻򐀅񂸀𔳌𐃍󀀀󩪠𐵴󐀅򜐀𕐃𐁗𸀀󦰐𐴍򀀌񌨀𔠀𐃎򫀀񡓀𐔒񠀍򩰀𕑀𐃖󧀀񝽐𐫒󐀄񣨀𕱓𐁖􊀀񙢀𐕌󐀅𿠀𔄹𐁐񂀀󒳀𐎃𠀆𬘀𝠨𐃋𹀀󇹀𐴃󠀃򴴀𖈚𐁕򠀀񝬀𐑊􀀄񋈀𕉖𐁙􄀀񛏰𐲶󀀅򿤀𔱰𐃥򤀀󤠀𐲷󰀄񴸀𚨑𐃅𒀀񩣠𐗸򠀄󉄀𜡥𐁋񟀀񭒰𐳆󠀍𢔀𕤟𐁌񡀀񤤀𐘐񰀍񿴀𝥙𐂒񃀀󮞰𐭩󐀅򕜀𕛀𐃇𪀀󰀠𐶈󠀄󙄀𖆡𐃑򪀀񐠠𐕫򰀅򏘀𝶺𐁚򟀀񱮐𐔈񰀍񨴀𓋢𐁘󹀀񢚰𐚦􀀍𾜀𕶘𐃙􁀀󠊰𐯓򀀎񏈀𝅨𐃈𼀀󩐐𐳁򐀌񺨀𜤎𐁖򫀀񓘰𐴿󐀄󽐀𖗎𐁄񜀀񅖐𐰐󐀅󵌀𕭕𐃠񂀀񡴠𐰜񰀋򒰀𔓮𐁍򯀀󹛀𐵤𐀅񬐀𝨑𐁓󀀀󩢐𐵣󀀅񺠀𝍳𐁊񒀀󝈠𐴸򠀅󊠀𕂌𐃍񼀀񝎐𐖑񐀂򏰀𝜲𐁕򎀀񧠰𐴆􀀍񔀀𝑔𐃐񚀀񧅐𐱒𐀅򜐀𖆔𐃆󑀀󞀀𐖩򀀄󃼀𔄨𐃋󞀀󝽐𐕧𠀎𫀀𔘕𐁆𙀀󤶠𐖁񀀅񹬀𕡬𐁛񂀀񜾀𐗖򀀍򬬀𜶙𐃄򸀀񙝠𐬎𐀎𐤀𝩋𐁅󴀀񜬰𐖞󠀍󾘀𝔶𐁚򒀀󔃰𐕧𰀅󎤀𔹄𐃚󪀀󢆐𐖔򀀃񒄀𔽝𐃔󴀀󥾀𐳂򰀅󉜀𕑸𐃕񗀀󥭠𐶮󠀍󸌀𝟧𐁓􂀀񔗀𐩑򰀍񣴀𝪩𐃘󥀀񞖰𐗘񀀍󫜀𜔍𐁋򢀀񃌰𐸥񀀅򯐀𝼨𐃔󴀀񛯐𐴂𰀂󷠀𔘁𐁏𒀀󪳰𐐤򰀄򏬀𝟰𐃔󲀀󢵠𐄊󰀌󻘀𜆝𐃓󑀀񎢀𐯕񠀍򒜀𜑹𐃙􆀀󗴰𐖢󐀅𱬀𝬣𐃙󲀀󠘰𐘨򀀌򌰀𝫎𐃜񱀀񡛰𐵘񰀍򑬀𜘠𐃙񷀀󣛀𐶻𠀍񏼀𕥑𐁘𬀀󣫀𐓌𠀍񲌀𝆴𐁕󓀀񰂰𐏲󐀅󧔀𝠺𐁗򎀀󰄐𐖑񰀄򕸀𕪍𐀾𹀀񐌰𐴿󠀌򫰀𕥚𐁆򬀀󍭰𐴠򀀅𾸀𓦸𐁐񑀀󞰀𐵡񐀌򀜀𝙼𐁖񉀀󵕀𐖓񠀅򕔀𜨖𐁠𳀀󨘠𐔣𠀅𵠀𕴅𐃌񵀀󥸠𐱤󰀌񞈀𕔿𐃚𓀀󓂐𐔛򰀅𱤀𝦗𐁅򕀀󳹰𐴔񰀄񚈀𜦿𐁑󄀀񨾠𐲝󠀋񖘀𕄼𐁌󷀀񭕠𐴜񐀎𔄀𞐺𐁠񘀀󬼠𐔎򀀄󤀀𔫪𐃠󒀀󎻰𐳹񠀅񛴀𕲾𐁙𿀀󱙀𐚀񀀍񤠀𜢠𐁛򓀀󨉀𐶁򠀄򢌀𜱎𐃂񞀀񈳠𐷉󐀄򧄀𝐺𐃚񷀀񱆐𐭺񰀅󂌀𕶁𐁥񸀀񭃰𐐀񀀆𖨀𝤙𐃗񲀀񋚠𐰟􀀌򿀀𔋉𐃢򐀀󮊐𐱈𠀍𡴀𝾇𐃘󎀀񣒠𐔾񰀅󒠀𝙋𐁛󳀀󩛀𐐬񀀅󁔀𕡂𐃊󷀀󪫐𐑵񠀌󭌀𔄫𐃘𪀀񭘠𐶖󐀎򛼀𚟏𐃘񧀀󕳀𐶒󀀅򝔀𝅁𐃒􅀀񬷰𐖼𠀅񋬀𝻘𐃖󃀀񠯠𐔌󰀍󑄀𕅉𐁄𦀀񙔰𐎰𐀆𑴀𕃥𐃨󔀀񰧰𐐄򀀎񇤀𔘒𐃜𯀀󩶰𐹂򀀅򲤀𞐛𐃠󔀀󓚰𐴏򰀆𘘀𒼎𐃘󱀀񩤰𐔟󀀌󭌀𜮫𐃡􆀀󔹠𐖾򀀌򾨀𝎟𐁙򁀀񮘠𐨉򀀍󿨀𜡿𐁢􋀀𵌀𐕓󐀌򢰀𔍪𐁒򸀀󺖐𐕡񐀍𓀀𕡸𐃓󉀀󪸐𐺎񀀄𗜀𝿽𐁕󔀀񔮰𐒝񀀆𷀀𕭥𐁛󓀀񪱰𐘅󰀍𭌀𝠁𐃔𸀀󠓐𐗶􀀅󄸀𝽲𐁐󄀀󐲠𐔒󀀎򡐀𞣖𐁘򎀀񥚠𐸄𰀍𐠀𝩫𐀼򰀀󵫰𐖉󠀌򷸀𕢲𐁜򾀀󬚰𐶖󐀌򴸀𔸞𐁔󍀀񣟐𐳅񀀍񼤀𝈫𐃅𶀀񳏀𐲪򠀄󏘀𓂱𐁠򜀀񭼐𐐋񰀍򻌀𔠎𐃛򳀀񷖐𐕯񰀅󇼀𔢘𐃣񩀀󓯠𐳜𠀅􈸀𕫦𐁐񹀀󰭰𐗗𐀎𖼀𛧫𐃁򅀀񄼀𐴸򐀅򵈀𝠑𐃪𪀀󭊰𐴀𠀎𐈀𕽔𐁖򏀀󲶠𐹙񀀆񅴀𕲸𐃛𭀀񙷠𐑢󐀎񖈀𔵇𐁖򠀀񩛰𐖛𰀅򃼀𜏀𐁐񚀀񵿰𐸠񀀌򪌀𝡸𐁪󃀀󩭐𐖕󐀌󬰀𔒖𐃋񜀀񩺐𐹀𠀎𠀀𜔉𐃀񹀀񨨠𐺒򐀅񤐀𖠜𐁒󰀀󢚀𐖼񐀍󩨀𝃠𐁈𘀀񥬐𐓌񰀆񔄀𓆥𐃐񊀀󥈠𐲨񐀅󆸀𔟮𐃊񽀀񟯠𐵗񀀌󠠀𜢆𐁒󎀀󰊠𐶎𐀍𾼀𖁄𐀹󰀀񦚐𐓃𐀍򑘀𝈃𐁒󄀀񨪠𐔹񐀌󽴀𜖀𐂹𸀀񘰰𐖗򐀍󨐀𕪴𐃛񀀀񣐀𐓂񐀅򜔀𕆏𐁘񬀀񸭀𐴉󰀃􍀀𞌴𐃕𮀀񪃐𐙽񰀅𮌀𓾉𐁟񋀀񪪀𐔩󀀌񟘀𕯈𐁡󓀀󤮰𐵮𐀍𝔀𕝕𐁓𼀀񧥰𐴗񀀄𸄀𕆠𐁜􃀀󠼐𐒴􀀎񒐀𔯓𐃋􏀀𹡰𐵜𰀍󕴀𚥁𐃜񋀀񤗐𐹢𐀅򮄀𞕟𐁑󂀀񴉐𐸄񀀍򣰀𔂌𐁔񈀀󴩰𐘆򀀄󪜀𖶟𐃒񹀀񲯰𐖅󠀅񍤀𝪿𐃚񑀀󸂰𐓆􀀅𛐀𜸙𐃛񖀀󲭰𐘾򀀆𖀀𕭴𐁬񍀀󢭰𐹮񠀆񷨀𖫁𐃟񮀀󨍀𐳳󐀎𢬀𞡺𐁦򪀀󴺀𐑏򐀍񞔀𕟗𐁓𾀀񬽰𐚜񰀌򌰀𖔠𐁜󶀀񠥠𐙍𰀆𑀀𝔔𐁦򑀀󚯰𐹂񀀆𘤀𜦴𐃚򇀀񴐠𐗬򀀆𯜀𜯳𐁝󾀀񮽠𐘇󐀅򧰀𞧹𐃠񹀀񜜰𐔢󀀍𪬀𕢖𐁘𥀀󳦀𐸚񀀄󹨀𕿿𐃨󺀀񜆰𐖢𠀎𐼀𝷬𐁘񚀀񯗐𐸨𠀎񐔀𓙜𐀧󝀀󪿰𐷊󰀎񋠀𖙹𐁇򯀀񡌀𐘁󠀎򯜀𖏝𐁝󏀀񱥀𐘃𠀍𱨀𝫽𐁡󄀀󔓰𐸡񐀎𳘀𖟜𐁛򷀀󣎠𐗔񀀎񒴀𞌌𐃌󴀀󼇰𐴶񠀌󗜀𝠫𐃙󢀀󠝰𐸴񠀍񴴀𝺔𐀜𖀀񷏐𐎍񰀄󄸀𞺁𐃬򾀀񸎠𐔂󐀋𣔀𖭉𐁦򴀀󨰀𐚛񰀎򹼀𕔶𐁤𱀀󦚰𐜬񐀍󌬀𕏣𐃧򴀀񵯰𐷶񀀇𭼀𖤺𐁰󁀀񺗐𐻚󀀅񔈀𞘶𐁢𾀀񤲰𐨝𠀅򕨀𕊛𐁐𷀀󸢰𐚎𠀍񠨀𖗮𐁠󬀀񱍰𐘏𰀌󡨀𞏷𐀺𛀀񹏐𐷩𠀎𑔀𞟋𐁯񟀀񲡐𐸭򰀎񲴀𕫲𐃧󪀀񸆐𐺊𐀄󞨀𕤱𐁱򿀀񰌀𐖫򰀆󉸀𕫸𐀹󙀀󟙰𐑗󐀅򺀀𞎬𐁅򶀀񃦰𐷩񀀍󗀀𔵔𐁐򋀀󬫐𐸲򐀎񡬀𞛞𐃏󧀀񰋐𐚁󐀅𤠀𕰒𐁠򺀀񰘐𐶒򀀍񂄀𞵛𐁎񃀀񬣠𐶽􀀍󜴀𕠮𐁣🀀󟨐𐙡𠀄󂤀𝱜𐁞񆀀󣙰𐴵󠀅󵘀𝻞𐃥􋀀󪵐𐺍𠀆𑄀𔔻𐀾􄀀󷗠𐓽񠀌𚜀𝀲𐁏򲀀񥘠𐑕򐀍󆘀𖓮𐁡󫀀񪋠𐷐󀀌󎀀𖉉𐃕񚀀񱓠𐸎򐀍񚔀𜾒𐁍򄀀󡌠𐳕񐀄󈘀𜔰𐃚󥀀󮢐𐙁󠀌򨼀𜳮𐁕񐀀󗝐𐵎󀀅󳠀𜰘𐃞򴀀󪍀𐔊𠀍򈠀𝉦𐃘󵀀𿕀𐸺򐀄򈤀𝷢𐃦󺀀񡵠𐍾򠀍򤀀𞠱𐁛􁀀󺡐𐕶󠀉򥔀𔨡𐁟󕀀󔨠𐌺򐀌𖠀𜬕𐃝򱀀񝀐𐸩􀀌񢸀𕋧𐁋񹀀󩃰𐶗񀀅󍰀𝳕𐃚𶀀󴥰𐕖􀀎𔜀𝾹𐃎󇀀󪁀𐴁𰀎򜐀𕢗𐃕󖀀󜌰𐶷𰀅򦨀𖁼𐀸􃀀󭮰𐖗󀀅򈈀𓭣𐁝򨀀󅼰𐒗𐀄𒠀𕢏𐀩򌀀󚌠𐗁󐀅񠘀𞅕𐃎񵀀񛹠𐷷󰀌􊈀𕵪𐁚𧀀񫺰𐔓񰀍񾘀𝳅𐁖󯀀񚣀𐳕񀀅񏀀𕰢𐃡򑀀󤸰𐖠񰀍𿴀𖅂𐃖򢀀񓅐𐔿𠀅󏀀𔎈𐃝񌀀񟻐𐱉󰀅򯼀𕨬𐃟򙀀󲑐𐘔􀀋𲔀𔭕𐃠𤀀񣨐𐴥򐀍󶜀𕃣𐁄𡀀󱉐𐺤񠀃􅼀𖁟𐁍󬀀󞃠𐷲􀀎񫼀𔔆𐁚󇀀񯇰𐴞󰀍󎬀𞄆𐁕𦀀󧊀𐶻󠀄𕴀𛒃𐃜􀀀󳙰𐕙𐀎򔀀𕗠𐂅󕀀񏞐𐸩𰀍򔘀𞇫𐃧򜀀󮋠𐵭򠀅񕨀𕀡𐁚𫀀󭪀𐴸󠀅𩴀𞱒𐃝𛀀󰣐𐗏𠀆𛼀𔩉𐀹󪀀󛔰𐶲񠀎𤐀𕽧𐃖󨀀񓨰𐴯󠀎񈔀𕦙𐁒󠀀񳳀𐲢𰀄򾴀𔽊𐁚򭀀󥼰𐪐򰀂􄄀𝥭𐁙􀀀󶽀𐒭򰀄󣈀𝟄𐃔𧀀񲂰𐘳􀀄󋔀𕨴𐂹𱀀󢕠𐒍𰀅򿈀𝡿𐁙򫀀󑇰𐲷񀀍񯴀𕫯𐃌񿀀񯛠𐗾󀀎𛔀𖔺𐁜񋀀񞅠𐳟񰀅񤌀𖞷𐁛񵀀񟗀𐗊󐀅񟠀𕸇𐁆󹀀񚽐𐖏񀀍󄠀𔄎𐃋񟀀񯺀𐕭󰀃򯀀𑜺𐃔񓀀񭬐𐗯򀀅󄈀𑅮𐁄󳀀󡁀𐓜򐀅𕨀𕂫𐁙񅀀񑲐𐑉􀀎񮀀𕧙𐁌󪀀󦪠𐲗񠀅𮤀𕞴𐃇񅀀񰖠𐓺񐀅򲜀𕈧𐁋𧀀񩼐𐖏󐀄󟄀𓢸𐀿򎀀󙹀𐸓𰀌𭜀𛾎𐀲򨀀󞐐𐳢𰀊򒼀𛐸𐁄񦀀񱒠𐷁򰀅󀸀𝈞𐃌𠀀󨬐𐴭󐀅􈔀𜋫𐃒󘀀򸽐𐌶񠀅󐰀𝂊𐃓򼀀𴃀𐘓󀀋򒬀𝠈𐁤񛀀󴓠𐕬񀀄󌸀𜉳𐃈񔀀񩽠𐵊񰀌󹬀𜐨𐃃𰀀񡮐𐏔򰀌򼄀𝬺𐁋񊀀󡆰𐐳񀀍򐠀𜐓𐃉񽀀󠲰𐎝񀀍󣌀𕲸𐃂󭀀󨤐𐶡󠀅򐰀𝤹𐃋󚀀󌍀𐒆򀀄𰘀𙯲𐃑𧀀񠛰𐖑񐀍񴠀𕝣𐃝􍀀񪂀𐒇򠀅𯸀𝤈𐁙򴀀󱋀𐘳񰀋󆜀𕛤𐁈󪀀󤨐𐒜񐀄󃐀𓲆𐁡񻀀񤗀𐴿󀀄🰀𔊢𐃐񍀀񪽀𐮻񐀍𽸀𔙙𐁒󆀀󜹀𐰥񀀅𝌀𝪳𐃛𖀀񓨀𐗭𠀌񩀀𔅅𐁓󔀀󎰐𐮣򠀍򈄀𝫱𐁡󓀀񱧰𐵖񠀅򷤀𓦨𐃎󐀀񥭰𐖊򰀆񆌀𜤤𐃍񖀀󦆰𐒔󐀍򆬀𞅀𐃣𨀀󦫐𐸒򠀅󣐀𜦸𐃠󱀀𻜐𐕢򀀆𹀀𚵠𐃘򱀀񪘰𐔆񐀅񌘀𝷄𐁡𺀀󺂰𐴄𠀎𲰀𕆄𐃦򠀀񲗀𐺉󀀍򷸀𝑄𐁊򫀀󷲰𐵭󰀌󥄀𝋤𐃥񏀀񶻀𐮟󰀎򒄀𕫶𐁜񄀀񵛀𐒷񐀍𔨀𕼊𐃚򔀀񪌠𐱎񠀌󄸀𞣉𐁖񞀀󱤠𐷒򐀌󆤀𞍾𐁑𓀀󪓐𐸉󠀍񾠀𕍍𐁘󹀀󦁠𐐇𐀅󀴀𝧿𐃑񕀀󭭀𐬜𐀅𳜀𕠲𐁍򱀀󖔐𐼊󀀅񊴀𔱯𐁗󷀀񊸀𐖆񰀍𤤀𝄩𐀿𠀀񣰐𐮕򀀅󄸀𝔈𐁓𸀀񓀐𐗄𠀏𧼀𕴣𐃉󉀀񮴀𐕎򐀅񁄀𕙽𐁑񅀀󙷠𐓂񠀌򢔀𔳏𐁉𪀀񋸀𐖐򐀍򘈀𕓐𐃤󓀀񚚀𐊶򐀌𿸀𕤩𐃁򈀀𺌰𐕰񀀄򴈀𜎀𐁚􇀀񪿰𐔉󠀄󧼀𔞅𐃉𒀀񢃰𐓽𰀍𤼀𜣔𐀽򴀀񲾐𐲘򀀃񃈀𔃼𐁔􍀀󛈰𐮼񠀃􃘀𔺨𐃚񈀀󯊰𐐧񀀌򚄀𓽪𐃊𼀀񛼰𐔺񠀍񆔀𓒰𐁎򯀀񋨠𐒾񐀄𨔀𝚐𐂲򌀀񨲰𐹂񠀅𙌀𔚓𐁏𞀀񁼐𐆡򀀄𝼀𝌶𐃕񋀀񘝀𐳸􀀃򍄀𕤖𐃋󭀀󖉠𐵬񠀅񁬀𕜲𐁁􅀀󡦠𐲉񀀄󂸀𜈅𐀜󔀀񡥀𐴚󀀅𘼀𔣟𐃊񋀀󞱀𐱛򐀄𶼀𝎚𐀸򼀀󞕠𐳼𰀌񶔀𜶦𐁟񽀀󜝐𐳤򀀌򩴀𚵴𐁇򒀀󬵐𐶌񀀌򥼀𝲨𐃛𿀀񨉐𐘇󀀍񌨀𕪍𐃓󽀀󘨰𐸙򠀆𞨀𖆚𐁔𘀀󯚠𐕍󠀅󉼀𝎤𐃉񅀀󦙰𐲻𠀍񇐀𕚌𐁏񰀀󢎠𐵳򰀅񵴀𕿭𐁙􂀀񥳰𐸔򰀍񭄀𝂲𐁖򯀀񱸠𐷫򐀍򱠀𜃪𐁇𡀀񢈀𐶩􀀆𱼀𝻸𐃠򴀀񦢰𐔯𠀄􁐀𔴰𐃉򄀀񢅀𐸋󐀄򠐀𛕓𐁡󧀀񐅀𐘷񐀌󌬀𞈦𐁟򼀀񬩐𐕗󠀄󪨀𖓾𐁟󐀀񱺠𐘵򰀆񡤀𖊒𐁪𑀀񴁰𐖿𠀎𼌀𕔏𐁤󓀀󭿐𐘢𠀆񁤀𝾆𐃠񮀀󲁀𐚏􀀅󬀀𞎵𐁕󳀀񙄐𐗿򐀃󾈀𕬸𐁚򔀀󬷀𐚍񀀆󙸀𝪏𐂸񿀀󥫐𐶩򠀆񈐀𕸕𐃗󡀀񑉀𐛹񰀎𫜀𝾼𐃚󮀀񮬀𐙎񐀆񮼀𖣤𐁪􊀀󴛐𐓢𠀅򠘀𖧛𐁨򐀀󯩠𐜍򠀅󮤀𕿿𐁍𮀀󝩀𐖏󐀍󬨀𕏂𐁃򟀀󲡠𐷅򐀆򖰀𖸄𐁥𷀀񺢀𐚎򐀆󝈀🗖𐁕񒀀񸹐𐖌󀀅󋐀𖖎𐃰򛀀󊐠𐘥󰀅򮨀𔆹𐁖􄀀󢙐𐖄򀀏򄔀𞱑𐁭󜀀񄤰𐘤󀀆񐌀𖉳𐃡񾀀񽳐𐘙􀀆򘴀𜶋𐃢򚀀󨉀𐓤󐀍񵸀𝚸𐃞񷀀񲪠𐹐񠀍󥀀𝕑𐃢񵀀󧷰𐚺󀀌𯰀𖁷𐁔񎀀󧙠𐖃󀀆񌐀𜣟𐁪󥀀񧈰𐹠񐀎𘀀𝫌𐃝񕀀񚺀𐒺󰀍򮨀𝖗𐁕򪀀󭡀𐗬򐀄󗠀𖆂𐁦𲀀񵆀𐚃򀀍򝐀𜁃𐁢򙀀񧘠𐙸𐀆🤀𞥛𐁤𢀀񶚠𐷕񀀍򤔀𕇘𐁗𠀀󨾰𐹦󀀎񵈀𖖚𐁞􁀀񰑰𐚪𰀅󆌀𝨄𐁦򄀀񷀠𐚊򠀃񼄀🁑𐃯񥀀󿳐𐼆󐀏𢄀🏬𐃞󿀀󵲰𐻢򐀍񜸀𞾵𐃕򦀀򀡰𐺓񐀍󬠀𝧅𐁒𗀀󩨰𐖠򰀎𢰀𗁳𐃤񈀀󶍐𐼅􀀎򞀀𞻱𐃱𬀀󈻰𐺡􀀎󂴀🁸𐃙󼀀񪜰𐗨񰀆𭈀𓣘𐁢󒀀񱦠𐙩󠀍򸴀𕝴𐃟𯀀񠃠𐳿򀀆񈸀𕮬𐁘񺀀󞣰𐵒󠀄򸄀𖣄𐃝񂀀𽿠𐷜𠀍񈌀𝱺𐃖񫀀񰺐𐓨򰀎𦔀𖌖𐃒򴀀󩜰𐷫󠀍򼜀𝊴𐃚󃀀󵁀𐸦󀀎𱼀𕯑𐁓򑀀󳄐𐸎󰀍󺀀𖞉𐁪񍀀񰨰𐑀񰀍򦐀𝥔𐃑򴀀󡜀𐙤񰀅򲴀𝌃𐃚򶀀󥯐𐶉𐀄񵘀𚩢𐃅𞀀󱌠𐹏󰀎򀴀𜷅𐃲񎀀􁤰𐻙󐀏🌀🊘𐃲򗀀󵘀𐶱񰀎􂨀𔿂𐃰񯀀󶊀𐜫𐀎󭤀𝄎𐃌󸀀󧐐𐶒򐀅󨀀𞟺𐁰򙀀񸹀𐼖󐀏񓔀𞤣𐃰򷀀􁍰𐨗񰀎󻴀𞸉𐃮𠀀񔝠𐙼񐀅򼜀𖜻𐁣񖀀񳆰𐘑󐀍򶌀𖐽𐁥񋀀񨷀𐖯󰀌𓄀𞌌𐁡𓀀񡁐𐳂񰀅𥸀𝻼𐁡𦀀󣄰𐶄𠀌񰈀𖄩𐁨󎀀񨯠𐘵񰀅򭠀𝛲𐁣򙀀񲫰𐕽𐀃󴄀𖜜𐁗򞀀񄜰𐚞򰀆򫴀𖬌𐃳𙀀󡧠𐘼򰀍󤸀𕴞𐃡𮀀󙤰𐖶󀀏𮠀𝋋𐁛𫀀񨬐𐳼򠀍򯼀𞑽𐃰󅀀󵦐𐔝􀀅󥜀𖃇𐁌𦀀񘯐𐗣󠀆񽬀𖌹𐂰𧀀󯃀𐸌񰀎񓈀𞊨𐃥񃀀󕵰𐘃񐀎񄈀𜻝𐃠񋀀󸢐𐷅󐀆󖸀𜆒𐃚򐀀󰍐𐭖񐀎𙰀𞣺𐃈󡀀񷙠𐷢򰀍򮸀𝶪𐃉􉀀󜮠𐵋𠀍󧐀𝨖𐃜񵀀󴓐𐳅𰀆򗸀𖓅𐁞󠀀񸂐𐚢򰀆򕬀𖇜𐁫񠀀񰻐𐒸򠀆򼼀𖫛𐃨򲀀񵗐𐛜󰀃򵌀𓧝𐁖񥀀񭉀𐶀𐀎􁔀𕤓𐁩󰀀񼻠𐕃󐀆򖀀𕸴𐁜𬀀񴸰𐛴򰀄򧸀𝺄𐁩񒀀񲆀𐛇񰀆򛔀𖤢𐁱򒀀񯠐𐘥򀀆񗄀𜥩𐁪𹀀񻊰𐻋󐀆򱨀𖘹𐁍򘀀󱶰𐖏􀀆򝘀𕬄𐃯󍀀󱗠𐙩󀀆򰀀𕮺𐁣󷀀񴮐𐵑񀀆󀴀𖼗𐁞󃀀󥧀𐕋󰀎𛌀𔭮𐁃𝀀󛬐𐧛󀀏񭘀𝨾𐁡𒀀󘤰𐗕󠀋􍴀𕱱𐃗򕀀􀨠𐶭򐀍񈐀𔴆𐃠򝀀󨚠𐴌𰀎񭴀𖐵𐁨𿀀񈎐𐖌󠀍󁔀𞇣𐃈𦀀񣋠𐘩񰀍񑰀𔺝𐁑񀀀񳴐𐒑񀀍񲼀𕙗𐁠񐀀񠦠𐖎􀀅𠜀𕗌𐁗񺀀󝙀𐘥򠀄󖨀𜺧𐀺󇀀󦲀𐘡򠀅񄘀𞙫𐁛𯀀񤘐𐭊𰀅򼜀𖔿𐁆񪀀󲇠𐶶󰀅􇨀𕖘𐃚򋀀񷯀𐙏𠀅󵄀𖄵𐁫󾀀񺝰𐺚񐀆󊜀𖑘𐃠񷀀񾺐𐚡򰀎񁀀𖁦𐁱󻀀󛱠𐴖􀀍􂴀𖧮𐁞񚀀󾁠𐬫򐀆􉴀𖱸𐁧񗀀񹃀𐘄󰀄򽔀𖵍𐁧􁀀񹜀𐖊󰀎򖸀𞠛𐃩𪀀󻍰𐹰󀀎򼄀𖽵𐁒󓀀󹡰𐸦󐀎󫴀𝯷𐁲𹀀󹢀𐛐񰀍󤤀𝾔𐃝񑀀񾡐𐸲􀀇񁐀𖹳𐃤󌀀󫘀𐹂򠀎򱐀𞚚𐃙󰀀󹘀𐷱𰀎󟨀𝣶𐃘󷀀󮡰𐗳񠀅󧴀𕱚𐁙󆀀󷩀𐱛󠀌󏜀𝡪𐃈󂀀󮟰𐙗𐀅󒨀🃇𐁆򎀀󫺀𐵺𐀏񈐀𔠱𐁨𠀀󬶐𐖰𰀅񡄀𕜴𐃚󬀀񡝰𐵸򰀌񯔀𔋕𐁛𿀀󯽐𐗎􀀅𔼀𔋇𐃐򆀀󚟠𐏶󰀏𔈀𞋚𐁘󡀀󱓠𐓓𰀎𢐀𔟓𐁙􂀀󿇰𐓚񐀌􈬀𕞸𐃡񴀀󱕠𐙣󠀎򑬀𜇧𐃠򍀀󨷰𐶲񰀃񸴀𕖚𐃢󪀀󭸠𐗸𠀋򜨀𝤛𐃁𾀀񰚠𐵱𰀎𠐀𝳽𐃊񄀀񰿠𐖩𠀍򏀀𕯈𐁏󼀀񺠐𐕘󐀅󥀀𕑝𐃛񪀀񥠐𐘠򐀅򔜀𖤹𐃙𕀀񱌰𐕔𠀅􋠀𔯮𐁒򃀀񤖀𐶥𠀍𾘀𕪓𐃆󀀀􅧐𐼖󀀏𯸀🙬𐃱𸀀􆧰𐶩򐀍񜜀🎝𐁈󆀀􄫠𐸠򐀇𝜀🀯𐃐򴀀󘍰𐶛𰀍񏄀𖑺𐃁򃀀񼨀𐘣򐀎󤴀𞧇𐃰􈀀􅙐𐻶𰀅􃈀🁁𐃮󖀀􃻀𐴚򀀎򛈀𞨺𐃦󹀀󨊰𐺄򀀎𧐀𜮸𐃱󠀀󫁰𐵺򠀎𯘀𞌮𐁯񓀀񛭐𐼜󠀎񀼀𕃭𐃡󫀀󮃰𐗿󐀅󔼀𞆻𐃰𦀀󥂠𐸻񠀎𥌀𞋒𐃖񧀀󽁐𐸵򀀎񮀀𔡾𐃂񓀀󻘀𐴸򠀆𚜀𞀵𐁥󋀀󴱰𐶊񰀆𠠀𝮚𐁦󪀀񰑐𐘹󀀅􊀀𞹇𐁓򬀀񪤀𐷒󰀎󧠀𖚸𐃱򋀀񢉐𐚗򐀆󅘀𝰏𐁟񈀀񫸀𐲂󀀅򾜀𖝙𐃁򣀀󯇰𐘊򀀅򜴀𞍺𐁤򅀀񊋀𐗋󰀆򺼀𝶥𐁣󿀀󪵀𐗣񠀍򍌀𖆙𐁏󢀀񥼠𐔫񰀍󞬀𞆑𐃪󿀀񥫰𐙋𰀍󧌀𖅛𐁣򩀀񪻀𐮊𠀌󑐀𝯤𐁚񻀀񡧐𐵸󠀍󟜀𖐓𐁢򐀀񱒰𐖠󐀆𘸀𖐛𐂩񖀀񯮠𐗗򐀌򑈀𕶊𐁖󱀀񮂰𐗊󀀆񔌀𔁋𐂻󼀀񣲰𐗉󰀍򞼀𕢣𐁑򍀀񨂰𐘪𠀅򻬀𖏉𐁢􃀀񥠰𐘋򠀆𛰀𖜬𐁚󮀀񡑀𐔺򠀌󤜀𕿮𐃝񳀀󨔰𐽐󰀌􉠀𕉑𐃙𾀀󪣰𐴹𰀆򺸀𕾆𐃰󱀀󨿠𐔊򠀍󍤀𞢂𐁚򛀀󓡀𐼕񠀍𻸀𔿒𐁌𚀀񙱐𐶐󰀍񗤀𕨶𐃣򿀀󠧰𐔲񰀎򸬀𞭒𐃡񎀀󼇀𐺠񀀎󢸀𕧏𐃡𒀀󵜰𐶞󰀎􏤀𞏶𐁦𙀀󹵠𐲊󀀍񰜀𕌥𐃔󲀀񸵀𐶹𠀆򜈀𖣰𐃱񒀀􀂀𐺖𰀎򝬀𝹲𐁜񇀀󬁰𐺍񰀎󬌀𔻂𐁣󙀀񱎐𐚇񀀆𮸀𖁶𐁦󪀀񰴐𐮓󠀅􁌀𝫌𐁦񟀀񯳀𐹷𠀅򫌀𖡔𐁓򓀀󒶐𐒭򰀎񛄀𞁪𐃧򄀀󶱰𐙔󐀌񴘀𖆴𐁨󵀀񙻰𐴀򐀅󡬀𖈞𐁤􃀀󪝐𐖨󀀅𰈀𕸎𐁈𡀀񲚠𐱼𠀎𶈀𖊉𐁑񲀀󰒠𐘰񐀆𺼀𝉧𐁘󊀀񼦠𐸓𠀍򧐀𕣇𐁕󻀀񧢰𐭒󀀅󁼀𔐧𐁚򺀀񞍠𐕟󠀅򄤀𝘼𐁣򇀀񱝐𐖦󰀎𥤀𖧩𐁪񦀀򻿀𐚆򀀄򷘀𖠗𐁕󀀀񳃀𐶊𐀍򢼀𖠗𐁬򲀀񩑐𐘚𐀇𬤀𕊧𐃡񝀀󩤰𐹒󠀆򮄀𞲓𐃭𵀀񼖰𐜍𰀆񊠀𖜀𐃘𴀀񚇰𐙟𠀆񲌀𕪿𐃛񵀀񨅰𐖿󠀅󋐀𝐭𐁞򐀀񩗠𐸪򠀆񕨀𜹶𐃜򀀀񸆠𐖪񐀅󁐀𔸉𐃯񴀀󩚀𐷍󐀎𣀀𞙤𐃜𔀀󰄰𐘬󠀄󯀀𝞖𐁡𻀀񵬐𐖳𐀍򼘀𖊜𐁞򟀀񮈀𐳏򰀇𚴀𖹚𐁧񟀀򀄐𐚸򐀆󝜀𗈲𐁮𛀀񸉀𐷤񀀆󟬀𖱛𐃰򻀀񴇐𐹳񰀍􌄀𕯺𐁔񂀀󸁀𐯡𠀏𨐀🎷𐁯󔀀򀼐𐚖򀀆󙌀𖈘𐃛􄀀򀝐𐛡򀀆򦘀𕎞𐃂􌀀󲭰𐘷񰀎𔼀𕪠𐁓󳀀񲞀𐗕򀀍󓴀𕌎𐃎񸀀񷟠𐕥𰀆𯘀𝵛𐁊񫀀𠬐𐶣𰀃񎨀𖌓𐃲򖀀񳏐𐙵𐀍􏜀𕽛𐀷񣀀󤺀𐕧𰀍񶨀𝶁𐁗񖀀񔬰𐘆󐀍󬼀𑦥𐁜𬀀񠴰𐑉񀀅򕤀𔹨𐁠󄀀󪿀𐱰񠀆𗀀𕧿𐁜񇀀񯹰𐶃򐀍򶤀𝱤𐁧󔀀񰊰𐷻󐀎𲜀𔶽𐁔򨀀񬄐𐘶򰀅󗠀𞆪𐃈񐀀󠅐𐴣󰀂򎈀𝥣𐃛򊀀󫮐𐗧򐀄򘸀𞄃𐃋񨀀󫈐𐶤󀀍󇜀𜖾𐃚򦀀񱎀𐏍𐀎򾘀𝮑𐁛񑀀󪼀𐽔𐀎𙠀𖏕𐃩𺀀𫆀𐸁𐀅𾔀𛭃𐁒􁀀󭌀𐔉򐀌󇰀𜫩𐃠􀀀񟄐𐴔􀀍󶴀𝌒𐁚񪀀񢇠𐼗󰀎𭴀𜦤𐃖􉀀󩈠𐖯󀀆򈬀𕘅𐃸񈀀󬻐𐵃􀀍󢜀𜪿𐁚򭀀󦕰𐷵񐀍񑴀𝍃𐃘󶀀󳠐𐔜𰀅𭐀𞆻𐁛󮀀󨧠𐷎󀀎􏬀𞮔𐃠𔀀󿋐𐻨񀀎󕬀𖇦𐃕򕀀󶂐𐖤򀀏𣈀𕤸𐁩􀀀󹷀𐶮񀀎𞸀𕘈𐁜𗀀񺖐𐖶񠀆򓸀𖹭𐃯𝀀󾇀𐺅񐀎򵴀𞲴𐃠𠀀󺾀𐷹񐀎􃘀𝮫𐃫򇀀􂟠𐼊󐀎􈨀🃖𐃳񆀀󨄐𐓷𠀏𶄀𝷗𐃱𤀀󬘐𐚑񠀎򤌀𕸸𐃒𑀀󥑠𐴁󠀆􄼀𞚡𐁡񣀀񹤠𐼑󠀏񻼀🇸𐃴񱀀􀱠𐶓󠀏񣔀𞙘𐃰𘀀񖤐𐺷򰀎񸨀𝤡𐃬󑀀󺆐𐻱񰀃󇌀𖓐𐃫񭀀󫠀𐺏𐀍򷬀𖢑𐃨򳀀񪤐𐳋󀀅򚸀𕋣𐁩󇀀񫞀𐚺󰀆򴜀𞫱𐃲𷀀󲣰𐼊𠀎􅴀𝭩𐃣󔀀󱓰𐼋񰀅󀔀𖋛𐃢򘀀񨹀𐕣󰀅󴜀𖝔𐃓􇀀񚨀𐒆񰀎𔨀𖑾𐁐󂀀󃛐𐘾􀀋򼜀𝀦𐀴󤀀󨺰𐷤󰀆񝀀𞎤𐃚𐀀񯭀𐚭𐀆𒌀𖗱𐀰󙀀󒿠𐖏󠀆򑀀𝓏𐁈񈀀񭐀𐴛𐀅𶠀𖍧𐁝𺀀񶳰𐒀񠀆𸔀𖌔𐃐򍀀񹢰𐖴򐀎𩈀𖑢𐁨󂀀󮱰𐖊􀀅𘨀𖯓𐁔򥀀󼹐𐻛񐀌󗤀𖃵𐃎🀀񬆰𐘎𰀅򛠀𖔑𐁥񘀀񸏀𐗆񐀎󬔀𞣐𐃬򈀀󽁰𐺟񠀏𧼀𖹜𐃪򡀀􀐀𐸑𠀏𕐀𞝱𐁮񎀀󹿠𐶝񀀅򱸀𝽯𐁕󰀀񻳠𐉱򠀆􋬀𗐪𐃮𰀀󾎠𐻂󰀎􊔀𞤴𐁗􃀀󸄀𐸯𐀏𳤀𝺿𐁯󣀀񺫀𐚪񐀆𮈀𖷮𐁮󬀀񰖰𐙙񠀅󓀀𝥑𐁛򒀀񶬀𐺵򀀅􎠀𔬇𐁕𲀀󛛀𐵣񰀆󃬀𖂣𐃴𝀀񥪠𐚺򐀇𒔀𖃭𐁓񻀀񴴀𐕕􀀆󟰀𗅂𐁙􀀀󧴰𐖌󰀅􊤀𛮷𐃀𰀀󠯠𐕻򀀅󃤀𜌣𐃖𐀀񨅀𐵈򐀅􎰀𝔓𐃖𖀀󥂰𐳋򠀂񥐀𝬸𐃂񕀀󥦠𐕴󀀄򖨀𔢙𐁙􅀀󀷀𐵀񰀄𙨀𝇺𐁐񹀀󦊀𐳭󀀅񍴀𞻛𐃫󂀀󵄰𐼎򠀏𭰀𞰼𐃏􄀀񡓰𐹀􀀅򜬀𞿯𐃥󂀀񹱠𐸿򠀅󖌀𞁾𐃚򘀀󫊠𐚤󰀍󿜀𖧪𐁏񋀀􁂀𐼌𠀎򵬀𞸪𐃯򥀀󨭠𐻧󰀎򳘀𞾼𐃅𚀀󷲐𐸬󀀎񔘀𞌋𐃥񨀀󺷠𐶡𐀎򬰀𞩝𐃔𜀀󼑰𐸭񰀇񚜀𞀒𐃌𝀀󮟀𐒞󐀎𩬀𞻠𐃔󯀀򅆰𐛭񰀎􃴀𞣐𐃡򱀀󰮐𐸉񀀍󽈀𞔣𐃥􍀀󽺠𐑎𐀎𷰀𞂇𐃠񃀀󨄠𐔙򀀎𸐀𖑄𐁑򠀀󱸰𐶋􀀍򻤀𞏨𐁬𰀀񔦠𐚞򐀅񑌀𞃑𐁐󚀀񵗰𐓏񠀆򥤀𕞋𐃝󺀀󟯐𐸆󐀍󢌀𕖷𐁒򷀀󲳠𐶙󠀍񨴀𝸧𐁎󊀀񢴀𐖣񠀅􁤀𕐇𐁓􀀀󩢐𐰐󐀅򛀀𜅸𐃕𛀀󥰠𐚃𠀍񇜀𞕃𐃢񦀀󀍰𐯷򐀍񄜀𝇐𐁦𲀀󰱠𐵎򰀍􌤀𕆆𐃖𐀀󩾰𐑔󠀆𚰀𝴜𐁟񹀀󮆐𐚊򀀆􁸀𖢩𐁤𵀀񼐐𐚚򐀇񑼀𖖘𐁦𒀀󮉠𐚱񀀆򙀀🂱𐁨򴀀񵠐𐵯򠀅󜼀𞆣𐃡󏀀󰩰𐼋𠀎񓤀𖀆𐁤񭀀񸇰𐚽􀀆򝜀𕀝𐁤񕀀񸱠𐙜𠀅򑌀𖙜𐁧􅀀񬫰𐑷􀀆򘸀𖔜𐃖􍀀񴃀𐙩󠀍򛨀𖍷𐁟󓀀񃫀𐘚򐀅񎠀𕃶𐁚􋀀󧴰𐼕𰀎񱴀𞐀𐃠񌀀񐧐𐍷򐀂󕨀𕡎𐁜󪀀󖶀𐚚󰀆񉴀𕭓𐁞񓀀񏕠𐖯򰀍򏸀𖥡𐁧񢀀񗇠𐕣􀀍񋈀𕡐𐃁𓀀񯱐𐘣󠀎񲴀𕵶𐁒򵀀񟒰𐖛񠀍򶌀𖉏𐁖􏀀󵸐𐵸򠀆񥔀𖡄𐁟𒀀񮭠𐖫򰀃񐨀𕑋𐁩𴀀񷣀𐶰󠀆񋬀𖠵𐁠񝀀񱉀𐚓񠀆󫜀𕲌𐁨𞀀󋗠𐓩򀀆󽜀𖙜𐃯񬀀񬐠𐷚󠀅𹘀𝬯𐃓񏀀󻝰𐔄򠀏򎤀🟿𐁰򜀀񼰰𐙅򰀆򒄀𕧎𐃈񢀀򁏠𐚿񐀆򣀀𔷿𐁚򧀀󰫐𐸒񰀍𗌀𝎤𐃏󘀀󽨀𐸝󰀎𠸀𝈮𐃝󛀀󪔰𐙓񀀍򰈀𞨼𐃇򻀀󯇰𐷱󀀍򪄀𓤱𐁧򳀀񯧰𐻃󐀎򖐀𞒜𐃢򀀀󷐰𐲜󠀍񰈀𖁥𐃤񋀀񐤠𐗶񠀆򫴀𖜾𐁦񥀀񺾐𐙎񠀎𤴀𕗬𐁣񝀀󱛰𐚋񀀃򬤀𞴛𐁣񥀀󲫐𐴛𰀍󷘀𝹝𐃪𕀀󤁰𐻚󰀎񳴀𖚦𐁣񇀀񪋀𐘙򐀆񗐀𔺒𐁨򌀀񰦠𐚒󀀍򟈀𖡢𐁨񵀀񷡀𐕆􀀆򒼀𖡞𐁁󠀀񯻰𐙍𰀍򔌀𖃯𐁌񖀀󲈰𐘛𠀍𪤀𝻿𐃝𘀀񗟠𐸫󐀍򏠀𝆲𐁒􉀀񭃀𐖟񰀅𲈀𖗤𐁥򸀀󮫰𐘑􀀆񰨀𖝴𐃒󔀀񋈐𐗆񐀄𘨀𞀣𐁢󭀀񭐠𐺜򰀅󘔀𝫨𐁀𬀀󫱐𐗧񐀅񠼀𖅹𐁠󡀀󝪠𐵡򐀅򑠀𖩖𐀴󯀀񝃐𐘛𰀍򧀀𞖡𐁠񘀀񫘠𐳀󀀄𭔀𜏠𐁝󡀀񫫠𐵚󐀅񾐀𖀧𐃍򭀀񷿠𐙓񀀆𣔀𕌏𐁞񉀀񰭰𐴛񠀆򘬀𕰣𐃠󨀀񴧰𐗉񠀍󛌀𚰼𐃜󂀀󭸠𐘠󠀎󙄀𝠥𐁦񤀀񹚠𐘁񀀆򓄀𕾠𐀣񣀀񱞠𐙩󰀆𓈀𓗕𐁘񧀀񨶐𐸋񐀅󎘀𕏼𐁢𺀀󻩠𐶴𠀆𭴀𝪢𐁝񐀀󮂐𐘪񠀅𚬀𞤟𐁌󎀀󆷠𐔶󐀎𫜀𝳠𐁥𳀀󲃐𐵈󐀄򿨀𕡺𐃖򃀀񝁠𐖨𐀅󔨀𝫂𐁚􍀀󩘠𐴇󐀎򶤀𞌪𐃛񩀀󯆠𐲊􀀎􎘀𞇁𐁢􂀀󫍠𐕤򀀆񏐀𖝂𐃐񧀀󼦰𐸗񀀍򧸀𝭮𐁩񰀀񯢐𐿂𰀏𙴀𖨢𐁨󯀀񚺀𐱡򰀃󻈀𝾎𐁞󝀀񭯰𐕄𰀍𓨀𕓛𐁠󿀀񰳐𐘰񐀆򘰀𕲆𐃙񃀀󫁰𐴓𐀅񃤀𓑌𐀳󜀀󲥐𐒣񰀎𐠀𝿖𐃓񯀀󰿠𐸚򠀅򲜀𝥡𐁗􋀀񩇰𐗞񐀅򖠀𜩷𐁜񑀀󪥀𐗄򀀆򣜀𖔡𐁘𼀀񲒰𐖟񐀅񷨀𕝒𐃐򾀀󙥠𐳦򠀅􂤀𕮇𐁔񡀀񳠠𐖒𠀅񯄀𕬎𐁨򌀀󰟐𐷧򐀅򒬀𕣛𐁦񇀀󹣐𐗿𐀆񾔀𖋉𐁠񯀀󕺠𐕩񀀍򌴀𝤷𐁞񄀀󀞠𐓾񀀅񺬀𖀙𐁟񷀀񨀐𐴯򠀅󸔀𖃕𐁝􃀀񮥀𐳶𠀆𙬀𕔒𐃒򀀀񳥀𐹋󐀅񋼀𞂌𐃠󬀀󣩐𐖖󐀎𫈀𝤂𐁞􇀀񽤠𐘐񐀅󤼀𖃟𐃟񻀀񜉠𐘺񀀆𚄀𝦆𐁜󴀀񷓐𐘆󐀆񔴀𖔇𐁣񨀀󺲀𐕑𐀆񗤀𝭬𐁪𼀀񩶠𐺔󐀌񬨀𞐳𐃏񹀀񦹰𐒔󐀎򽰀𝁺𐃥󊀀󦟰𐙶򰀆񓠀𖈁𐁧񊀀񴏰𐲂򠀅󝈀𖖰𐁫𤀀󢏰𐖛𰀅򞄀𖒊𐃙򖀀񫹐𐔬󀀆𶔀𔥨𐃚񎀀󜹐𐔂𠀅󴰀𒍋𐁙󽀀񣉀𐸡󰀎𒠀𝻌𐁜𭀀񬷠𐲚𰀅󏬀𝢃𐃞򛀀򢙐𐴡󠀆𹸀𝾥𐃘󼀀񣞠𐵱􀀄񔌀𞩐𐃬𯀀󵟐𐶔󀀏𭈀𞟿𐃩񮀀񘋠𐻖򐀍򲀀𞲴𐁞񄀀󻁀𐼌񰀎򞰀𝮸𐃭񗀀󰤰𐻏𠀍𸘀𞤒𐃯򏀀󸂐𐲨􀀏𪬀🂭𐃲񊀀򂃰𐼢𐀏𕼀🊳𐁋򧀀󷻀𐽓򰀎􉌀𞃴𐃇󅀀񥶰𐗄򀀅򲬀𞘜𐃴󣀀󼍐𐰥󠀄󉌀𞤣𐃨􍀀񬛠𐛤𠀇𪈀𗃼𐁔򐀀󳢐𐹚񀀍󋼀𖇑𐃸󒀀􉪰𐾐򐀏𑬀𝐎𐂺񂀀񤐠𐶂񐀅󲴀𜫥𐃗򗀀񱧀𐳎󠀅򟨀𔦼𐃛񦀀􂅰𐼨󰀏𿐀𛚄𐁡󳀀󸼀𐔙󐀆𳔀𗟅𐁶򪀀򅽠𐏭񠀎򗌀🁅𐃩􅀀񱙐𐓠񰀏𻤀𞽻𐁋󇀀񨮐𐾢󀀎񸤀𜵔𐃩𛀀󶃀𐹋񠀆𝬀𞫫𐃱񕀀􀉀𐗫􀀎󒘀𞠛𐃤򧀀񮠐𐷠𠀄򶬀𕽫𐁒񳀀󽮀𐻸󐀏񐬀𝛂𐃟𹀀󾯠𐹲񠀍򔜀𞻲𐃬񁀀􀘐𐵗򰀍񈔀𖆽𐃜񥀀󰧀𐷙񰀆򽬀𕦱𐀿񑀀");
static double gate[4]={38,11,19,14};
struct Trained:SeedPolicy{
double review(const Route&,const Motion&,const float*)const;
alignas(32)float rh[36][64];
std::uint64_t populated=0;
double route(const Frame&s,const Route&r,const RouteRow&x,int slot){
double prior=SeedPolicy{}.route(s,r,x,slot);
return routeCore(x,slot,prior);
}
Route pick(const Frame&,Shortlist&);
void prepareRoute(const RouteRow&x,double prior,float*y){
std::copy_n(x.data(),66,y);
y[66]=float(prior/60.);
y[68]=x[0]*1.5f+x[46];y[69]=x[1]+x[47];
float dx=1.5f-y[68];
y[67]=std::sqrt(dx*dx+y[69]*y[69]);
y[70]=x[36]*x[38]+x[37]*x[39];
y[71]=std::min(x[48],x[51]);
int k=std::clamp(int(x[45]*30.f+.5f),1,48);
double dr=tab.drift[k],reach=tab.radius[k];
auto v=[&](int i){return V{double(x[i]),double(x[i+1])};};
auto center=[&](int i){return v(i)*4000.+v(i+2)*(400.*dr);};
auto product=[](V a,V b){return a.x*b.x+a.y*b.y;};
auto dir=[](V a){return a*(1./std::max(.001,norm(a)));};
V q=v(46)*4000.,goal={6000.*(1.-x[0]),-4000.*x[1]},g=goal-q;
int w=x[38]>.5f?4:9;
V c=center(w),b=center(13-w),a=center(14),d=center(19),r=q-c,vel=v(w+2);
auto nearest=[&](V t){return std::min(norm(t-a),norm(t-d));};
auto margin=[&](V t){
V delta=t-q;double inv=1./std::max(1.,sq(delta));
auto lane=[&](V e){return norm(q+delta*clip(product(e-q,delta)*inv,0.,1.)-e);};
return std::min(lane(a),lane(d));
};
V toGoal=dir(g),toCatch=dir(r),launch=v(40);
int i=72;
auto put=[&](double f){y[i++]=float(f);};
put((nearest(q)-reach-500.)/500.);put((nearest(b)-reach-500.)/750.);
put((norm(r)-reach-500.)/250.);put(norm(r)/2000.);put(nearest(c)/1800.);
put(norm(b-q)/4000.);put((b.x-q.x)/4000.);put(std::abs(b.y-q.y)/3000.);
put(product(toGoal,dir(b-q)));put(margin(goal)/1000.);put(margin(b)/1000.);
put(product(toCatch,toGoal));put(product(vel,toGoal));put(product(vel,toCatch));
put(product(dir(launch),toGoal));put(norm(launch));put(norm(q)/5000.);
put((norm(goal)-norm(g))/2000.);put((norm(goal-b)-norm(g))/3000.);
put((4000.-std::abs(g.y))/1500.);put((4000.-std::abs(goal.y-b.y))/1500.);
put((clip(y[49],-4.,4.)-clip(y[48],-4.,4.))*2.);put(y[48]*5.);put(y[49]*5.);
}
double routeCore(const RouteRow&x,int slot,double prior){
float y[96];
prepareRoute(x,prior,y);
if(!slot)populated=0;
int intent=int(y[33]+2*y[34]+3*y[35]);
int key=9*intent+3*int(y[36]+2*y[37])+int(y[38]+2*y[39]);
auto bit=std::uint64_t(1)<<key;
double model=40.*routeNet.eval(y,rh[key],(populated&bit)!=0);
populated|=bit;
return prior+0.55*(model-prior);
}
};
template<class Policy>
inline Motion chooseMotion(const Frame&s,const Frame&after,const Route&r,const Catch&f,Policy&){
int w=f.who,b=1-w;
Motion a;
auto&u=a.team.a;
V take=(r.contact&&r.kicker==w)?r.required:secureCatch(after,w,f.t,f.q,r.next);
V run=(r.contact&&r.kicker==b)?r.required:shadow(after,b,f);
assign(u[w],roundedAccel(take));
if(r.run)run=joint::acceleration(r.run,0,std::min(10,r.ball.t),r.dir);
assign(u[b],roundedAccel(run));
if(r.kicks()){u[r.kicker].kx=r.ball.k.x;u[r.kicker].ky=r.ball.k.y;}
a.next=previewBall(s,a.team,a.goal);
return a;
}
namespace approach210{
static int orientation=0;
// Persistent reception motor. The first command and kick are identical in a
// controlled pair. During flight choose an approach to a point on the feasible
// kick annulus using current friction, runner inertia and predicted contact.
inline V reception(const Frame&s,int who,int k,V q,Ball initial,V reference,int id){
    if(id<=0||id>12||k<1||k>24)return reference;
    auto&a=s.p[who];
    Ball free=initial;V trail[25]{},flow=unit(V{double(free.vx),double(free.vy)});
    trail[1]=free.pos();
    for(int i=2;i<=k;i++){if(ballStep(free))return reference;trail[i]=free.pos();}
    flow=unit(V{double(free.vx),double(free.vy)});
    V goal=unit(V{12000.,4000.}-q),side={-goal.y,goal.x};
    if(q.y>4000.||(q.y==4000.&&s.b.y>4000))side=side*(-1.);
    V coast=a.p+a.v*tab.drift[k];
    V enemy[2];for(int i=0;i<2;i++){
        auto&p=s.p[i+2];enemy[i]=p.p+p.v*tab.drift[k]+s.acc[i]*std::min(7.,tab.act[k]);
    }
    V near=norm(enemy[0]-q)<norm(enemy[1]-q)?enemy[0]:enemy[1];
    V aim=id==1?goal*(-1.):id==2?goal:id==3?side:id==4?side*(-1.):id==5?flow*(-1.):id==6?flow:
        id==7?unit(q-near):unit(side*.82-goal*.56);
    if(id==9)aim=unit(side*.8+goal*.6);
    if(id==10)aim=unit(side*.72-flow*.69);
    if(id==11)aim=unit(side*.72+flow*.69);
    if(id==12)aim=unit(goal*(-.7)+side*.45+unit(q-near)*.35);
    if(sq(aim)<.5)return reference;
    double best=-1e12;V chosen=reference;
    double upside=id>=9?.32*(norm(a.v)+420.):0.;
    int seen[37];int nseen=0;
    auto test=[&](V accelerator){
        V step=roundedAccel(limited(accelerator,40.));
        int key=int(step.x)*128+int(step.y);
        for(int h=0;h<nseen;h++)if(seen[h]==key)return;
        seen[nseen++]=key;
        V dst=catchPoint(coast+step*tab.act[k],k);
        V diff=dst-q;double d=norm(diff);
        double penalty=std::max({0.,454.-d,d-496.});
        double cost=penalty*18.+std::abs(d-475.)*.57;
        if(.19*(aim.x*diff.x+aim.y*diff.y)+upside-cost+1.e-7<best)return;
        V pt=a.p,vel=a.v;
        int edge=std::max(1,k-7);
        for(int j=1;j<=k;j++){
            vel=vel+step;
            pt=pt+vel;
            vel={double(int(9*vel.x)/10),double(int(9*vel.y)/10)};
            if(j>=edge&&j<k)cost+=4.*std::max(0.,465.-norm(pt-trail[j]));
            if(j<=3)for(int u=0;u<4;u++)if(u!=who){
                auto&f=s.p[u];
                V candidate=f.p+f.v*tab.drift[j];
                if(u>=2)candidate=candidate+s.acc[u-2]*tab.act[j];
                cost+=std::max(0.,607.-norm(candidate-pt))*(j==1?1.25:.47);
            }
        }
        double close=std::min(norm(dst-enemy[0]),norm(dst-enemy[1]));
        double facing=aim.x*diff.x+aim.y*diff.y;
        double value=.19*facing-cost-.13*norm(step)-.44*std::max(0.,650.-close);
        if(id>=9){
            V desired=id==9?goal:id==10?flow*(-1.):id==11?flow:side;
            value+=.32*(vel.x*desired.x+vel.y*desired.y)-.19*std::abs(norm(vel)-145.);
            value-=.48*std::max(0.,norm(diff+vel-flow*185.)-670.);
        }
        if(value>best){best=value;chosen=step;}
    };
    test(reference);
    test((q+aim*475.-coast)*(1./tab.act[k]));
    for(int i=0;i<32;i++)test((q+tab.dir[4*i]*475.-coast)*(1./tab.act[k]));
    return chosen;
}

}
namespace angles150{static bool again=false;}
namespace arc{
struct Track{
V pre[33],q[33];int end=0;
explicit Track(const Frame&s,const Route&r){
if(r.soft){
    auto g=initial(s);soccer::Action a[4]{};int u=r.kicker;
    a[u]={int(r.required.x),int(r.required.y),r.ball.k.x,r.ball.k.y};
    q[0]=s.b.pos();
    for(int i=1;i<=6;i++){
        pre[i]={double(g.bx+(i==1?a[u].kx:g.bvx)),double(g.by+(i==1?a[u].ky:g.bvy))};
        g.step(a);a[u].kx=a[u].ky=0;q[i]={double(g.bx),double(g.by)};
    }
    end=6;return;
}
Ball b=s.b;
if(r.kicks()){b.vx=r.ball.k.x;b.vy=r.ball.k.y;}
q[0]=s.b.pos();
const int limit=std::min(32,std::max(1,r.ball.t));
for(int k=1;k<=limit;k++){
pre[k]=b.pos()+V{double(b.vx),double(b.vy)};
unsigned wall=0;
int finish=ballStep(b,&wall);
if(k==1&&r.contact)b=r.next;
q[k]=b.pos();end=k;
if(finish&&!(k==1&&r.contact))break;
}
}
};
struct Race{
double room=4000.,miss=4000.,contact=4000.,drift=0.;
int steps=0,goal=0,actor=-1,ready=0,deflected=0;
};
inline Frame nextFrame(const soccer::Game&g,const Frame&old){
Frame f{};
f.t=old.t+1;f.left=old.left-1;f.exchanges=old.exchanges;
f.b={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
for(int j=0;j<4;j++){
f.p[j]={{double(g.px[j]),double(g.py[j])},{double(g.pvx[j]),double(g.pvy[j])},int(g.cd[j])};
if(j>=2){
V a=f.p[j].v*(10./9.)-old.p[j].v;
f.acc[j-2]=sq(a)<49.*49.?old.acc[j-2]*.48+a*.52:old.acc[j-2];
}
}
return f;
}
inline soccer::Game initial(const Frame&s){
static const soccer::Game zero(soccer::Config{},0,0,false);
auto g=zero;
g.bx=s.b.x;g.by=s.b.y;g.bvx=s.b.vx;g.bvy=s.b.vy;
for(int i=0;i<4;i++){
g.px[i]=int(s.p[i].p.x);g.py[i]=int(s.p[i].p.y);
g.pvx[i]=int(s.p[i].v.x);g.pvy[i]=int(s.p[i].v.y);g.cd[i]=s.p[i].cd;
}
return g;
}
// Own possession only. Drive one opponent towards each cut using legal integer impulses.
static bool attack147=false;
inline bool pursuit147(const Player&origin,int passed,const Track&b,V&first){
    for(int k=1;k<=b.end-passed;k++){
        int r=passed+k==b.end||origin.cd>k?449:500;
        V goal=b.q[passed+k];auto q=origin;
        if(norm(goal-q.p-q.v*tab.drift[k])>r+42*tab.act[k]+2*k*k)continue;
        for(int t=k;t>0;--t){
            auto x=goal-q.p-q.v*tab.drift[t];auto a=compactDef::rescue::drive({x.x,x.y});
            V v{a.x,a.y};if(t==k)first=v;
            q.v=q.v+v;q.p=q.p+q.v;
            q.v={double(int(q.v.x)*9/10),double(int(q.v.y)*9/10)};
        }
        if(sq(q.p-goal)<=r*r)return true;
    }
    return false;
}

inline bool intercept203(const Player&origin,int passed,const Track&b,V&first){
    for(int k=1;k<=b.end-passed;k++){
        int r=origin.cd>k?449:500;
        V goal=b.q[passed+k];auto q=origin;
        if(norm(goal-q.p-q.v*tab.drift[k])>r+42*tab.act[k]+2*k*k)continue;
        for(int t=k;t>0;--t){
            auto x=goal-q.p-q.v*tab.drift[t];auto a=compactDef::rescue::drive({x.x,x.y});
            V v{a.x,a.y};if(t==k)first=v;
            q.v=q.v+v;q.p=q.p+q.v;
            q.v={double(int(q.v.x)*9/10),double(int(q.v.y)*9/10)};
        }
        if(sq(q.p-goal)<=r*r)return true;
    }
    return false;
}

inline V raceTo(const Frame&f,int d,int who,int passed,const Track&b,int mode,bool shot){
auto p=f.p[d];
if(mode==-35){
    V drive{};
    if(intercept203(p,passed,b,drive))return drive;
    mode=2;
}
if(mode==-33&&shot){if(!passed)return V{};mode=-32;}
if(mode==-32&&shot){V a{};if(pursuit147(p,passed,b,a))return a;mode=1;}
if(mode==0&&!passed)return f.acc[d-2];
if(mode==-7){
    V goal={11500.,4000.};
    if(d==(norm(goal-f.p[2].p)<norm(goal-f.p[3].p)?2:3)){
        int h=std::max(1,b.end-passed);
        return limited((b.q[b.end]*.48+goal*.52-p.p-p.v*tab.drift[h])*(1./tab.act[h]),40.);
    }
    mode=2;
}
 if(mode<0){
    if(mode==-1)return f.acc[d-2];
    V line=b.q[b.end];
    V goal={11300.,4000.};
    if(mode==-2||(mode==-3&&d==2)||(mode==-4&&d==3)){
       V stop=mode==-2?goal:(line*.43+goal*.57);
       int k=std::max(1,b.end-passed);
       return limited((stop-p.p-p.v*tab.drift[k])*(1./tab.act[k]),40.);
    }
 }
int left=b.end-passed;
if(left<=0)return unit(f.b.pos()+V{double(f.b.vx),double(f.b.vy)}-p.p-p.v)*40.;
double best=1e12;V dir{};
if((mode==2||mode==3)&&!shot){
auto q=f.p[who];
V planned=limited((b.q[b.end]-q.p-q.v*tab.drift[left])*(1./tab.act[left]),40.);
for(int k=1;k<=left;k++){
V base=p.p+p.v*tab.drift[k];
V receiver=q.p+q.v*tab.drift[k];
V delta=receiver+planned*tab.act[k]-base;
double gap=norm(delta)-tab.radius[k]-600.;
if(gap<best){best=gap;dir=delta;}
if(gap<0)break;
}
if(best<0||mode==3)return unit(dir)*40.;
}
for(int k=1;k<=left;k++){
int h=passed+k;
V center=p.p+p.v*tab.drift[k];
for(int j=0;j<2;j++){
auto delta=(j?b.q[h]:b.pre[h])-center;
double gap=norm(delta)-tab.radius[k]-(j&&p.cd<=k&&(!shot||k<left)?500.:450.);
if(gap<best){best=gap;dir=delta;}
}
if(best<0)break;
}
return unit(dir)*40.;
}
inline V contest134(const Frame&f,int j,int who,int h,const Track&tr,int style,bool shot){
    if(style==-9){if(!h)return f.acc[j-2];style=2;}
    if(style==-11){
        int k=std::clamp(tr.end-h,1,3);auto&q=f.p[who];
        auto gap=[&](int i){auto&v=f.p[i];return norm(v.p+v.v*tab.drift[k]-q.p-q.v*tab.drift[k]);};
        style=gap(j)<=gap(5-j)?3:1;
    }
    return raceTo(f,j,who,h,tr,style,shot);
}
inline Race calculate82(const Frame&s,const Route&r,const Motion&m,const Track&b,int style,int&budget,Frame*leaf=nullptr,bool extended=false){
auto g=initial(s);
Frame f=s;
Race a;
int who=r.ball.who;
bool fire=r.intent==Intent::Shot;bool collide=false;
int limit=std::min({s.left,b.end+2,extended?32:22});
for(int h=0;h<limit;h++){
if(--budget<0)break;
soccer::Action actions[4]{};
if(!h){
for(int i=0;i<2;i++){
auto&v=m.team.a[i];actions[i]={v.ax,v.ay,v.kx,v.ky};
}
}else{
int w=who,k=b.end-h;V q=b.q[b.end];
if(fire||k<=0||a.deflected){
Path path(f);
Catch t=flight(f,path);w=t.who;k=t.t;q=t.q;
}
Ball first=f.b;ballStep(first);
V recv=roundedAccel(secureCatch(f,w,k,q,first));
if(approach210::orientation&&r.intent==Intent::Pass&&!a.deflected&&k>0&&w==who)
    recv=approach210::reception(f,w,k,q,first,recv,approach210::orientation);
V run{};
if(r.soft&&k>0&&w==who&&!a.deflected)recv=r.required;
actions[w]={int(recv.x),int(recv.y),0,0};
if(r.run&&w==who&&h<std::min(10,b.end)&&sq(f.p[1-w].p-f.b.pos())>=1050.*1050.)
run=joint::acceleration(r.run,h,std::min(10,b.end),r.dir);else run=roundedAccel(shadow(f,1-w,Catch{w,k,q,0.}));
actions[1-w]={int(run.x),int(run.y),0,0};
}
for(int j=2;j<4;j++){
V u=roundedAccel(style>=4&&!collide?tab.dir[((style-4)>>(j==2?0:3)&7)*16]*40.:contest134(f,j,who,h,b,style,fire));
actions[j]={-int(u.x),int(u.y),0,0};
}
int sc=g.step(actions);
a.steps=h+1;
if(sc>=0){a.goal=sc?-1:1;break;}
f=nextFrame(g,f);
 if(style>=4&&!collide){
    collide=sq(f.p[2].p-f.p[3].p)<605.*605.;
    if(!collide&&h>=4)break;
 }
if(!h&&r.kicks())++f.exchanges;
V t=f.b.pos();
if(h<b.end){
double dif=norm(t-b.q[h+1]);
a.drift=std::max(a.drift,dif);
if(dif>1.)a.deflected=1;
}
for(int j=2;j<4;j++){
double gap=norm(f.p[j].p-t)-(f.p[j].cd?450.:500.);
a.room=std::min(a.room,gap);
a.contact=std::min(a.contact,norm(f.p[j].p-f.p[who].p)-600.);
if(!f.p[j].cd&&gap<=0.)a.ready=1;
}
for(int j=0;j<2;j++)if(!f.p[j].cd){
double gap=norm(f.p[j].p-t)-500.;
a.miss=std::min(a.miss,gap);
if(gap<=0.)a.actor=j;
}
if(a.actor>=0||a.ready)break;
}
if(leaf)*leaf=f;
return a;
}
struct Work82{
    int epoch,style,horizon,wind,phase,face;Route route;Team team;Frame end;Race result;
};
static int round82=1;
static Work82 pool82[512];
static Frame original82;
inline Race straight(const Frame&s,const Route&r,const Motion&m,const Track&b,int style,int&budget,Frame*leaf=nullptr,bool extended=false){
   int cap=std::min({s.left,b.end+2,extended?32:22});
   if(budget<cap)return calculate82(s,r,m,b,style,budget,leaf,extended);
   if(std::memcmp(&s,&original82,sizeof s)){
       std::memcpy(&original82,&s,sizeof s);++round82;
   }
   unsigned h=unsigned(approach210::orientation)*541u+unsigned(style+8)*131+unsigned(r.ball.t)*313+unsigned(r.run)*53;
   for(auto&a:m.team.a)h=h*73u+unsigned(a.kx)*43u+unsigned(a.ky)*997u+unsigned(a.ax)*109u+unsigned(a.ay)*3u;
   auto&z=pool82[(h^(h>>11))&511];
   if(z.epoch==round82&&z.face==approach210::orientation&&z.style==style&&z.horizon==cap&&z.wind==kite::orbit&&z.phase==kite::runAt
      &&!std::memcmp(&z.team,&m.team,sizeof z.team)&&!std::memcmp(&z.route,&r,sizeof r)){
        budget-=z.result.steps;
   }else{
       z.epoch=round82;z.face=approach210::orientation;z.style=style;z.horizon=cap;z.wind=kite::orbit;z.phase=kite::runAt;
       z.team=m.team;std::memcpy(&z.route,&r,sizeof r);
       z.result=calculate82(s,r,m,b,style,budget,&z.end,extended);
   }
   if(leaf)*leaf=z.end;
   return z.result;
}
inline Race trial(const Frame&s,const Route&r,const Motion&m,const Track&b,int style,int&budget,Frame*leaf=nullptr,bool decisive=false){
    auto a=straight(s,r,m,b,style,budget,leaf);
    if(attack147&&style==1&&r.intent==Intent::Shot&&a.goal==1&&r.clearance<=0.
       &&(s.left<=440||angles150::again)){
        int n=40;Frame p{};auto z=straight(s,r,m,b,-32,n,&p);
        if(z.goal!=1){a=z;if(leaf)*leaf=p;}
    }
    if(style!=1||r.intent!=Intent::Shot||a.goal!=1||r.clearance>0.||(r.ball.full<0.&&!(attack147&&(s.left<=440||angles150::again))))return a;
    for(int h=1;h<=5&&h<b.end;h++){
        const auto&p=s.p[2];const auto&q=s.p[3];
        if(norm(p.p-q.p+(p.v-q.v)*tab.drift[h])>600.+82.*tab.act[h])continue;
        for(int j=0;j<64;j++){
            if(j%8==0&&allowance::used(decisive?5150:5900)){
                if(decisive){a.goal=0;return a;}
                break;
            }
            int n=22;
            auto u=straight(s,r,m,b,j+4,n);
            if(u.ready)return u;
        }
        break;
    }
    return a;
}

}
namespace arc{
inline void survey(const Frame&s,int w,float*y){
auto put=[&](double v){*y++=float(clip(v,-4.,4.));};
Path path(s);
const auto&p=s.p[w];V ball=s.b.pos();
int open=0,late=0;
double safe=-1200,reactive=-1200,flight=35;
for(int gy=3100;gy<=4900;gy+=300){
Shot q;
rateShot(s,path,impulse(V{12000.,double(gy)}-ball),q);
if(!q.t)continue;
open+=q.guaranteed>0;late+=q.reactive>0;
safe=std::max(safe,q.guaranteed);reactive=std::max(reactive,q.reactive);
if(q.guaranteed>0)flight=std::min(flight,double(q.t));
}
put(open/7.);put(late/7.);put(safe/400.);put(reactive/400.);put(flight/12.);
double quality=-1200.,front=-1200.,other=-1200.,retain=-1200.,forward=-6000.;
int availableRays=0,safeRays=0,mateRays=0,advance=0;
for(int j=0;j<128;j+=8){
int valid=0;
for(double speed:{200.,460.,800.}){
auto k=impulse(tab.dir[j],speed);
Ball b{s.b.x,s.b.y,k.x,k.y};
V a=ball+V{double(k.x),double(k.y)};
if(std::min(sq(path.center[w][1]-a),sq(path.center[1-w][1]-a))<430.*430.)continue;
double full=1800.,lag=1800.;
for(int h=1;h<=9;h++){
if(ballStep(b))break;
V q=b.pos();
enemyGaps(s,path,q,h,false,full,lag);
if(full<-240.)break;
for(int z=0;z<2;z++){
if(h<(z==w?6:s.p[z].cd))continue;
double slack=tab.radius[h]+485.-norm(q-path.center[z][h]);
if(slack<0)continue;
double own=norm(a-path.center[0][1]);
own=std::min(own,norm(a-path.center[1][1]))-450.;
double val=std::min(full,slack*2.)+.12*std::min(slack,400.)-.6*std::max(0.,30.-own)-6.*h;
quality=std::max(quality,val);
if(q.x>=ball.x-100.)front=std::max(front,val);
auto&best=z==w?retain:other;
best=std::max(best,val);
if(val>0){valid|=1;forward=std::max(forward,q.x-ball.x);}
if(val>125)valid|=2;
if(val>0&&z!=w)valid|=4;
if(val>0&&q.x>=ball.x+150)valid|=8;
}
}
}
availableRays+=(valid&1)!=0;safeRays+=(valid&2)!=0;
mateRays+=(valid&4)!=0;advance+=(valid&8)!=0;
}
put(quality/400.);put(front/400.);put(other/400.);put(retain/400.);put(forward/2200.);
put(availableRays/8.);put(safeRays/8.);put(mateRays/8.);put(advance/8.);
V vel=p.v;
put((norm(p.p+vel-ball)-475.)/250.);
put(std::abs(ball.y-4000.)/3000.);
}
// Evaluate every simulated catch separately, including the least favorable defense.
struct Door{
 int valid=0,safe=0,count=0,earliest=50,budget=32;
 double floor=800.,avg=0.,peak=-1600.,room=1400.,time=0.;
 void view(const Frame&leaf,const Race&a,const Route&r){
    if(a.actor<0||a.ready||a.goal||a.deflected||a.actor!=r.ball.who||leaf.left<1||
       !closing::flight.possible(leaf.b.pos(),leaf.left)){
        floor=-1600.;budget=-1;avg-=600.;return;
    }
    ++valid;
    int f=1;
    while(f<=20&&!closing::flight.possible(leaf.b.pos(),f))++f;
    budget=std::min(budget,leaf.left-f);
    Path path(leaf);double margin=-1600.;int rays=0;
    for(int y=3060;y<=4940;y+=235){
        Shot z;
        rateShot(leaf,path,impulse(V{12001.,double(y)}-leaf.b.pos()),z);
        if(!z.t)continue;
        margin=std::max(margin,z.guaranteed);
        if(z.guaranteed>=55.){
            ++rays;earliest=std::min(earliest,a.steps+z.t);
        }
    }
    floor=std::min(floor,margin);peak=std::max(peak,margin);
    avg+=clip(margin,-600.,600.);safe+=rays>0;count+=rays;
    room=std::min(room,a.room);time+=a.steps;
 }
 double quality()const{
    return .095*safe+.006*count+.00025*clip(floor,-400.,380.)+.00012*avg
      -.011*time/3.+.035*clip(budget/7.,0.,2.)+.00015*std::min(300.,room);
 }
};
inline void project(const Frame&s,const Route&r,const Motion&m,float*out,double&bias,int&biasCount,Door*door=nullptr,bool keeper=false,Door*prev=nullptr){
Track b(s,r);int budget=100;
Frame leaf{};
bool surveyed=false;
std::fill_n(out,64,0.f);
for(int i=0;i<3;i++){
auto a=trial(s,r,m,b,i,budget,&leaf);
if(door){
    if(prev&&i==2){*prev=*door;prev->view(leaf,a,r);}
    if(keeper&&i==2&&r.intent!=Intent::Shot){
        int h=26;Frame end{};auto judge=trial(s,r,m,b,-7,h,&end);door->view(end,judge,r);
    }else door->view(leaf,a,r);
}
float*y=out+16*i;
auto put=[&](double v){*y++=float(clip(v,-4.,4.));};
put(a.goal);put(a.actor>=0);put(a.actor==r.ball.who);put(a.ready);
put(a.room/500.);put(a.miss/250.);put(a.contact/300.);put(a.drift/800.);
put((a.steps-b.end)*.25);put(a.deflected);
if(a.actor>=0&&!a.ready&&!a.goal){
if(exits::cfg[3]>0.){
double ballSide=exits::edge(leaf.p[a.actor].p.y);
double support=exits::edge(leaf.p[1-a.actor].p.y);
bias+=ballSide*ballSide+.35*support*support;++biasCount;
}
V q=leaf.b.pos(),p=leaf.p[a.actor].p;
V mate=leaf.p[1-a.actor].p;
V enemy0=leaf.p[2].p,enemy1=leaf.p[3].p;
put((p.x-q.x)/500.);put(norm(p-q)/500.);
put(std::min(norm(q-enemy0),norm(q-enemy1))/1200.);
put(std::min(norm(mate-enemy0),norm(mate-enemy1))/1800.);
put((mate.x-q.x)/3500.);put(norm(V{12000.,4000.}-q)/4000.);
if(!surveyed){survey(leaf,a.actor,out+48);surveyed=true;}
}
}
}
}
inline void continuation(const float*x,float*out){
auto read=[&](int i,int scale){return int(std::lround(x[i]*scale));};
static const soccer::Game blank(soccer::Config{},0,0,false);
auto start=blank;
start.bx=6000+read(0,6000);start.by=4000+read(1,4000);
start.bvx=read(2,800);start.bvy=read(3,800);
for(int j=0;j<4;j++){
int i=4+5*j;
start.px[j]=start.bx+read(i,4000);start.py[j]=start.by+read(i+1,4000);
start.pvx[j]=read(i+2,400);start.pvy[j]=read(i+3,400);
start.cd[j]=read(i+4,5);
}
int who=x[38]>.5f?0:1;
int eta=std::max(1,read(45,30));
V point={double(start.bx+read(46,4000)),double(start.by+read(47,4000))};
for(int mode=0;mode<2;mode++){
auto g=start;
int tick=0,end=-1;double pressure=4500.,body=4500.;
auto pos=[&](int j){return V{double(g.px[j]),double(g.py[j])};};
auto vel=[&](int j){return V{double(g.pvx[j]),double(g.pvy[j])};};
auto ball=[&](){return V{double(g.bx),double(g.by)};};
auto ready=[&](int j){return g.cd[j]==0&&sq(pos(j)-ball())<=250000.;};
int horizon=std::min(eta+2,16);
while(tick<horizon){
soccer::Action a[4]{};
int n=std::clamp(eta-tick,1,16);
for(int j=0;j<2;j++){
if(!tick)a[j]={read(66+2*j,40),read(67+2*j,40),int(x[36+j])*read(40,800),int(x[36+j])*read(41,800)};
else if(j==who){
V c=pos(j)+vel(j)*tab.drift[n];
V v=roundedAccel(limited((point+unit(c-point)*475.-c)*(1./tab.act[n]),40.));
a[j]={int(v.x),int(v.y),0,0};
}else a[j]={read(66+2*j,40),read(67+2*j,40),0,0};
}
for(int j=2;j<4;j++){
int m=std::min(n,4);
V v0={double(g.bvx),double(g.bvy)};
V predicted=!tick?V{double(start.bx+read(52,800)),double(start.by+read(53,800))}+V{double(read(54,800)),double(read(55,800))}*(m-1.)
:ball()+v0*double(m);
V dest=mode&&x[33]<.5f?pos(who)+vel(who)*tab.drift[m]+(point-pos(who)-vel(who)*tab.drift[m])*(double(m)/n)
:(m==n?point:predicted);
V chase=unit(dest-pos(j)-vel(j)*tab.drift[m])*40.;
int i=24+(j-2)*3;
if(!mode&&!tick)chase=V{40.*x[i],40.*x[i+1]};
V step=roundedAccel(chase);
a[j]={-int(step.x),int(step.y),0,0};
}
++tick;
end=g.step(a);
if(end>=0)break;
for(int j=2;j<4;j++){
pressure=std::min(pressure,norm(pos(j)-ball())-(g.cd[j]?450.:500.));
body=std::min(body,norm(pos(j)-pos(who))-600.);
}
if(ready(0)||ready(1)||ready(2)||ready(3))break;
}
int ix=16*mode;
auto put=[&](double v){out[ix++]=float(clip(v,-4.,4.));};
bool live=end<0;
put(end==0?1:end==1?-1:0);
put(live&&ready(who));put(live&&ready(1-who));put(live&&(ready(2)||ready(3)));
put((tick-eta)*.25);put(pressure/400.);put(body/300.);
put(live?(norm(pos(who)-ball())-475.)/250.:0.);
put(live?norm(point-ball())/800.:0.);
put(live?norm(ball()-V{12000.,4000.})/4000.:0.);
put(live?std::min(norm(pos(1-who)-pos(2)),norm(pos(1-who)-pos(3)))/1800.:0.);
put(live?(std::min(norm(pos(2)-ball()),norm(pos(3)-ball()))-500.)/800.:0.);
double clear=0.,late=0.,best=-1200.,reaction=-1200.;
if(live&&(ready(0)||ready(1))){
Frame f{};
f.b={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
for(int j=0;j<4;j++)f.p[j]={pos(j),vel(j),int(g.cd[j])};
Path path(f);
for(int y=3100;y<=4900;y+=300){
Shot sh;
rateShot(f,path,impulse(V{12000.,double(y)}-ball()),sh);
if(!sh.t)continue;
best=std::max(best,sh.guaranteed);reaction=std::max(reaction,sh.reactive);
clear+=sh.guaranteed>=0.;late+=sh.reactive>=0.;
}
}
put(clear/7.);put(late/7.);put(best/500.);put(reaction/500.);
}
}
inline double Trained::review(const Route&r,const Motion&m,const float*y)const{
if(m.goal)return m.goal==1?0.:100.;
bool shot=r.intent==Intent::Shot,wait=r.intent==Intent::Coast;
bool exact=m.next.x==r.next.x&&m.next.y==r.next.y&&m.next.vx==r.next.vx&&m.next.vy==r.next.vy;
bool tight=r.ball.full<45.||r.gap<120.||wait||r.own<100.||r.slack<60.||!exact;
bool wide=gate[3]>0&&r.intent==Intent::Pass;
if(!wide&&!tight)return 0.;
double toll=0.;
for(int i=0;i<(shot?2:3);i++){
const float*v=y+128+16*i;
bool scored=v[0]>.5,hit=v[3]>.5,arrived=v[1]>.5,alternate=v[2]<.5;
bool ok=scored||(v[0]>-.5&&arrived&&!hit);
bool late=v[8]>0||(!scored&&arrived&&alternate);
toll+=gate[0]*(.7*(!ok)+.3*hit)+2.*clip(1.-v[4]*500./85.,0.,1.)+4.*late;
if(shot&&!scored)toll+=9.;
if(wide&&v[9]>.5&&!scored)toll+=gate[3]*(late?1.:.5);
}
return toll/(shot?2:3)+(!exact&&!wait?gate[1]:0.)+gate[2]*clip((45.-r.ball.full)/120.,0.,1.);
}
namespace teamValue{
static const Tensor<256,48> layer0(U"񘙩򣰝򰩓󬰨󫯉򖞹񋣋񓬽򼃣𓵐🋓󨃾𡯆񃅗񍹅񾴻򯦸񛲱􊳛󀯂򯏖񶶙񍐁񡐼򭏉𣶣񯲫򸦎򦏟򻷣񌏵󱂽򵘵񛶘򂈫󯜫󥯊󕚎񍥶򂀻򈝈􃴮򲖳󨼆򅏒𔌐󍯱򐆽𶀔򣷧𐪳󐢿򢎯򰸈񌎄𧆽񋋀󛷞𷖃󬇖򓏚𾈘󍍖󫎼􂿹󓷫򹦳󪩜񡎷񚰢񍈟򐀾򰂉񃲋񢂫󧲹𥏗󒛡񋹡򴈻򍉆򣮇􏣃󎷲򙎻𭶃񋠶򎴻󆅶􃭒𭯣󅯌󘎹􅡼񋙈􍈻󜼙𣬿񠽃󈸨񽎹󛝮񋠯󑸻񹹅𓭨󭨓󏎯򝎽񉖜񋆰𛠻𪁩񣭆򌡳󅼧󖎿󶍗񋞕򫐻𚆽𣯢𭨣󏽤񎎲񚜄񌼜񔼻񚢋񣮦򖥓󋙛򔎳󠙎񋣘󋼻򲛨󃬎𵚓󃥃򊎾𓎓񋔶򹈻󎻽񣭠𳤳󎏇󪎳𣣀񋬵򘼻񸖚􃯳𧺢󭐪􂊀󠓸𗎡𿜈𻈿򳸌𷁕󠘎𡆰򛴉񋷠񰔦𳾠𡌵𬽂𳬥𛇠򐿼𑁀򏼃􏿠񿯹𐁏򿤊𖾠𯳻𑁐򀄄𛿐😇𗼿񠃾􊿿񟸇􆁐񐠁󞅀𞫚􄽧􀓺񀿭􁌊򿄍𑰡񷿲񟷽󃀁󞀁󭒕򽚺𐋛򂉁𿋅𲔚𮭰򟸋𔁐򂇻􌾀񐻯􌽟侻𛂏󑠅􋽟򯫶􌀰𰨓𖼰򏇶🅠󎗯􄻰񯸋𗽏󑏸𘆟񰤂􌿀𱗳𮃢񏄆􊉀񀤃􋅟󯿼𥀟󐰏𤅏󽓯󺄿󐯪􈀿񐻺􌿯󰏼𐿰𰈊􏁐򀗳𜁰񯟭𑿿򰠃􎀏򰐂𔿯񠃹𐽰󿤈􌀯󰃼𓾿񯫽𭽾񏼴􉻑򟣠𙿑󒳴𣉒𢐍󾻬򯌈𓸐𑿸𮀐񡔨𙅁򐷺𓿐𿼎🿃𠤄􆁿􀛾󾽀󐷿􇺐󏓻􅀀🸃𝁯􏐋𖁯򐠅𢄠𐗽󱺰𿸁𑿟󰮷𚃒򀼑𚿒򁜝𐽑𳣞󈎯򤿉􆿟󻜭𐸣󀼪񫘱򁘵𲼝񑤗𖈐󐾩𝿿󱣸𚆟𠜄􉁠󓏹𬻟𿛹𕊑𑘙􎊏򏫱𫁠񠇣𙃟󯋦󿀟򱷕􌾞񐨂􌾰񯠃􍀠񀌋􌿐𠋹𥁟󐌃􊁯󀓻𒾰񯓸𠃮񏣶𖿀󯤓􌀯󟳮􇼏񎧰􉽭񟼫􆻢𠔉𞾀򣇶𠉁􁨟􅽝􏄂𓸐𱧤𰼰􁈓𫄑񱯼􅽿󐠗𐿞󏸁󻃎􏳮􁁍򏓿𙺱𯈂􆹐񁣼𞻐𐐃𘽏򰧞𠄰񐿯󮀯񱋲𗁿񰿅𫅲񳀅𧺢󑤭𩺡𱖿󀊿񶳦𚼿􎐂𕹃񡸨񞖳󳄟𻽬𒻮𴹑񁾸𙁀񀄈🀠󿋣𞂰򳋴􋾝𰛸𙎯񏴔𲁠񮯽񵿀񑘜𿍾򑔐􊁀𐺮󬁁𿃿𙺮󠌃􍿐񐌃􍁠𯿵􋼿󏼁𕿏𠀄􌿏󏴃𡾰𐻽􋁐񿠂􂀯򰏿𗀢𳻻񖲲󠛈𖂱􀇟𔅮񁧽􇙇􀸭𷂒󰐬𽘠񯔗𡚰󽧮𞼣򯗫󵼳򴜦𘁒𿜌􄁰񰼀𐿟󁈑􂂠􏫵􎀏񿌂𺾐󟘇𕹯𐋵𤂡񠬄󿺀🄅𒽀򿧳􎀀🠀􊿯󏴈􍁰𠯯𚾯򏷶𕽏󮼂􌿱񀟼𙾀񠗹𐽰􏳹􊃀𠃿􋾾􁄊𧾁𾷲𛃿󲻯􆃝򟣻𥊿󏤒𵀐񟇺񤁀𡬝𸇞󲄏􏿀𐞭󭃂𯜈𓂿􀈈􎂰𐇼𘁠񟰅󾻯򯰃𔁏󟳶𒁯񀓿𖽠򐬏􎾯􏠃𗀏򠗸𛾠񂏯𺶏􀇕𙀁󠓢𒀏򓇬􊕵􏜩𩿣𿘻񈘠𐄈􎟿𭟠𐼳󠋩􀾣񅬨𒾠򰗸􌀐񠣰𕾾𿨀𐅀򏻼􀽀񏨀􁀿󏼡𕁏򯿳𴁟󰀈󾿰򏳵𙁀𰓽𝿀򐰃𐿰𰔇𓁯𿛳𚾏􀟼􈼿򀳺􋂟򿴀􏾟򐄆􏂀񀈍𗽰𰈁𐎰񒜉󳉽󬌈􅐃󊷮󔻡𝫲􍾁񐳫􉁮򀿴󮻮򌧳􊇿􋴖󤱮򎝉󑼐񢟼𒃰󿬤􆂐򐄋􋀁񟳮󿃿􏼇􎂐񠄋􂀠𐐀󻽾󮌏􏽰󏬁𝀠𯰂􎀯􋃨󩐿𐤎􆇏𑠭𛂏󅏝񁅏򟨤򮺱𔤒𭷐񢨖񌺺񲢽𝋃󎋹󺽀󲴍𭾁򯧫𰴼񱃨񍒬񎲿󫆎񎃷􍾰򞸀𝽁񮿒􄹜򬗹􂁊󒓔󣽟񳯇󭂒񏸉𐾠񁏿𕂀󱧰󿻿񾷫􉿠𱀒𖀯򿤁𔾟􀏶𣶐󀐈𜽐󐃳𝀠𰣫𓹽󍼓񘿰󀿬𫼲󒤘𠀓𿈡𭸽󒎯󿽱򡰢󐂐񐙭󖻒񌘗𻄭󯟋󨄒󰟽󿹏󝈣𨌏񿷨􆎯󾈽񙯞􂀐𰄀􏌐􈻯򣴄𰌰񲇭𐂾򠌬𘁓󠴚𗁰􎓾𜋿򓗻𯂲񐨓󯉲󏣻𰹐񑟲􈭏𽳰𦁐񜐵𾺐𠓡򏊏󞫭𬅠񽬐𗀯򟴆􎂟𡜌𜀟􀌐𨀒𱠄𗾾󑘈𪾐񿀄􇃟􀜃𚂐𐈉􎆿􀫺􇽱􏷳񄁠񑟹𖿞􀛪𙿏򞌈󺽾򼤊𗁁񰜖􃼁𰯧􂼎𠬌𢁟񠃼𝹡񟌐𓽚𣁬𸍛񍿖𰘇􇆭񝲖񯜛𒉍򽅬􁲮򴤝􊁛󡚙𜼋𭫅񞏃򊸿񗜧􈄆􆁏򿈃𗂟󯷴𙿀񀌆􋿠񠯷􋽟󟠑􍾰񏟺𢿠򠃯𐽠󰯳􉿿񰌀𙀐񑨆􌃐𠈈𑿯󿈈𐿐􏜐𕃯󿜗𩀰񰟵􌿰𰐎􂀠󰼈􎀀򠘓𓃏񟼄𕇟󐴑𔁏󠠄𒾀􀄁𘃡񏸌􍿀󡐄􏀯󯨌𐽰𿣵𘁠򟬐𔃏󐔋𔽰󐨓𓼀󏨁𔿠󐨃𓃀򮀅𤂿򐻲𣅠񱬏􅾎򟼐𗽾󠷾𑂰󏼃􌀱񠄃𝾠􀘊𖿠򟘅𜁟􁌋􋃀󠐈􋿠񀜓𛀰󯰇𕀟󿷷􉄀򏨉􏀠󰘇𞁏󠐅𒿰򰄈𛆯󏿼􄊯򯴣񠺀񲜜𓅏󿏵𞀞𠄃􃿰򌿷􆽯񰐨󻂠🛷𕂀񱔃􏃰񏨁𔀐񠀊𛃞󰼇􌀟򰣿􇀟񯜈𔿏󏇴󾀐𿷻𚀠󰣸𕀯򐠂􀾐􃓌𒼽󐄋񚓜򀜋𢽁𚘕󷄠񭗯񏼲񿸌󾧞򞻵񩀠򕛾􉎟򱇮𐳏񰔊𢽏􀀁𭃀򏠅𑀠񎟼􎾯򭿮𔁐𰛽𑂏󟨔𤅏򞷻􈺀񞸅𗀰񏌜𓀬󒔵🂮񏜅𢂑񁴩󸺡񰳳𞄰𲘨􇅿򐜑󦃞򮐲𒖝򾹜􋂠򠠡𤆐􁯻🂞򯔅𭿰򰛢􎽐񡀭𗿰󯌐𔃐񠧸􍀯𱻿𝃀𳈥􏃣𿣷𪀠򿗱􇾿􏟱𝿁𠜝𘀏𰠌𐿱񂯭𖇠㒞𝿐𿣺󝼠򞳺𮻠񞤐󹄀󟄅󼼏􏛷􅾑򯇿𣀰󰯼𐁁𠋾𓽿񿨈􁿏󠄃󵁀񏧴􍁟򿠃𒁿𰼅𖄠񠟾􇂐𐄔𔄏򯧼𕉱󏰂􈅑𞸜􏅐򯘓𒽏񐨅𚃎񐴈􃼮񿗸􇻀򀈁􏂰𞳺􂀐򏈍􃺀򠠲𚻐󏈘􏼀󮤃􏂑򠇱𑄯񠴀􇁀󯓼󼆰򿧭𘂟򿰏􊽞񬜀􉁏𑧢􍻡񯌗󸀰󿨜𰽯􀘂󺆟𿤕󿆡𿌅󳾰񰿽􆁱󀻤􊽏򟓯󵺀𞟕􁻐󐧸🀡񍬡𛻠񏛭𜃟񱌓𩽽񿴉𦈯󠣱𑹎񿧛󷄰򐘙🽭𰰇🼁򟏼𣃂񿌂𱀀􏷻𜔮󏠞𭄢𰿹𔄠񭣵𠾰񱃜􉽏🻹𴾀󏋸𐺰񏴄𖽀󏟴􈂰򎸁𞂠򀃱􉿐񠔆𘅯򐃺􏁰񟷿􊼠񐘀􈽟󑓾𒂀񯨒𗁡𑗰𓄀󱘆𕁏򡧷𔄴􏻺𠉁𱼇𒂡񯳍𒄀򏼂󱄏𿔀𣊎񠗭􆀏񠀅􃃀񟰉􇁏󀓷􍽐𯼋󾂾򰟯􋂀󏟩𓿰󿰂𒂿󏬁𓀀󰘑𙀱🣿𖀜򧼄𱶋󐠚񂊾򓹿󡵰񚜴񧻓󧩿􂂌񐴘򝵞򦬪󦋺񈄆򦽟𴥉𿖃𞐪𤈤󋟡󵺯򱁒𱳓􂿽􁇾񟬐𳇱򳜕󛻑򠈍𛿻􄸥񈱹􍌽󢷌󏈔򲖻󮧩󓂒𢓵􎿯󏳻󠺄񏐫􄃱񁇲􌽡򟗞𦁠󎋺􌃾󲈑󶄂񏗷󾄞𯸉󘽎򻇑𼆏򬴂􆿏򼷬񔽯󱃾𨃰񟄓𞷟񱜚𜵏󐴀𥉰򝰚񉸯򎜚󛅁񭘏񗛰𘅸𣶫𿐔𬒎􀥤񋨽󒡜򏈲󀅋𝸍󎼄򏼮𑍳񙟻󎬐񽆐󾠨𺄝򫨔𯬳򬼐𝆐􁿵󆱤𑣟􁁍򟇛𡌯𱼈𱻱󑣿𖻟𱵆󰻮󍜛𫋰򫃭𠽑󽂚񜀼𻛡񖃔𠧰񁸘𮯻񖙍􃇿𳌏񎜤𔙡󀐹񰔔􈔔𶞡󂟠𬊡񁣓񪿺𤟌𞇑񣠩𥭽򳳗𘽒񾼈󷈑򝴄􉈮󁴬󽼟񼬚񌼞󹳌񌀲󿣑𙻏𝛣􍌎򏨍𴂰𝓚񉽢򐨓𩉿򮼆𱹽󡘉🸏🨘𑇰􍨔񐷯򎬙􁃑𻄇􂃀񰨟􌈸𫐘󰃭񣤠𮆐􎧺􊼰񲗸𫀠񱄊􋾭󁛶𢎐𱇻𞂐󑌉󧉠񾘬𜱑񾨺󢹡󿇸񃸎򱳛󛂲򡈽􏁀𥇺𛵏𔜜󿾎򠘄􏱏򼨙𖾿񁷢􎽂🐋􋂝񀐄𒿀󐇩􊷱𐋾􆻿򀼕𑅟򠐧􃿯🄑𑽐򢌌󻂠񿜆𖃠񾴁󽅽􂓯𺽿􏬒𯃀񱼷𙿴񀐚𯏏󑗿𝼽񰜟􃃭󱰘𨺯򱨕𑅱򁗲𛿟򯫮󹂰𿧳􉀐񯣹􏀠𰛺􋼰򱃿􆾏񟠁𩀟󠏱𕼐𿷼􏁐𿴃􈁐𯰅𢀞𰰒𓁯񏇸􇿡𞬉𳅏𠃶􈅡򀳤𑁠𮴂􋾁򎜎𪁡񰘉􈀁򏫶􁄀󏟱󱻿򿳬𑀀򿰑𜁿񾐝􉽟򱜉𧀭򱼒𤼠󯗲󰺞􏧟􏼟񯼌𓼽󿿬𜺱򏸇󴻰󀐉𛽱񎰦􁇀󏌂􏁟򮠀􁃠󁠕𒂿򏓮󵂭񿏿󴂐𠘇󡆏򰚄񀋣򿛮𪂞򰐉􇅀򫾚󠀰󽻛󘽿񣀏􉿞񡘫𷉮򎟺􆅲񡳮􊰁𑔜𑽟񞬎𢽯񏐌𣼐񏠏𕽯򎸈𕷡𰛿𒽾󿇮􁁟񿗶󮄾񿋸􍿞򰓩𓻀󀧴𣼾򏘂𡼠򐜂𚽠񯼞󺼯􎬁􎁠􀬏􅁾𒋼𙁟򒐁􉃀򯻬𢀿𿋼𝿏󠸑󾽱񟯯𘆿񾛯𘄠񯸛𗿠􁏿𬼮򏜎􋺯򏻰􎁀􏯲𗿠񡛵𜽁񿓹𢄰𿬃𔃐񯼋􉃽󿼃𒾟򯏸󻽏󏐆󽁰񿋳􉀠𐘪􅾑刉𔿏񁈀𤀏🏷𠂀򿐐􎀏󐓽𨂿󑴉󨂀򒜏􉾿􁃻𘄁󠜠􎿃񯐈𑿠𿀎𖾰񰋻𒾯󯴌􃻯󱏼􅈮񏣩𠆰򐰊𖀀򁛵𐹡𡛵􍿱𿷻􀾠𓻞񋽑񡀏𳂯򟓘󿇄񟴐𝌰򁀝񚂁𠰊𺯟󃼝񘅠𐇿􊈟񡈘񣽶򰌢󩓾􀠫𩃬𠉂񇄯󎗤󪂾󀋵𜼒𰣮󴂰𿏮􌽠񰗿󓃀󰛽𜆀𑀜􆴜򿜄𓂾𿻶𔀭򀗳􄭿𠋶󾀣𒔔𙻒񯘚𵃹󡨃󽄱񾗷󺸎𡌒𑳰𐓨𕿻𿧪𣉀󤣡󻼏󐹍𤅀󑗫𢇁󴏳􉼢򟜭𥋏󮔎𚯿򭀥𰁬𐄗𚆿𐓹􌽴𠧸𒁁񎷼𚀂󂰦􀹡񐫛𨋝󀧷𨊱𠄁𝁭󿸑􉂠񏨝𛉏󟿨𗂰󿷰𹈑􀴍𞄾𞫢􃉁񏣜􇈁񟧈𽂯󯈰񈲭򑨏􀹯🫹󽀭󀴖𳆔񍤍𦈎󑀒𯁞򍰅󾁂񐥊󯊭򂓸󻼢𯘓𯿃𳉍􏭞񰜮󜽾󐻯𣹰𱇲𯶼򡐍𖂴񏻭󹷯𰠗𐀾󐀔𖻡􀔁𷶏󏜓􅋏񠌄􂽡򮣺􌄯򐿩𛼐򿗬𣂿񐈀𓽠񏤠􊃀񟓴𖂰򰀄𑾀򰰃𘿡񀔔󧁯􏿺𞀟򯫾􇼢񯠏𚁒򐯷𙿞󠰁􉀮􏼃𔂟񀘏􊃀񿓻𞀏󏃾𣉡𮫽𝃠񰯮􇊏󀃰􁀯𐘏􆁟򡋿𙁭󠧧􍀏𯬧𐷾𐐅󹽯񀇳󴳿򰧛􈈰𭧓󳁀󀘟􌀐񰐂󥅐򞟭􀂟󏠓󸀂󁗰𙼱񡃠𙄰񟿸􏿡񭌕𢂿񑤑𘻠𿜅𒂟򯼀􍽀񟸌𔹱򯤏𢻁🤐􂇟派𡾯𡄄𚂯򠄃𝾐󐛸𙆱񏸘􇽐󠜅󱁠񟨉𕀠񎏡𚅿𠜁𮸟񏘈𔂰򯨌𐽏񏜓𝄯񾨃􍁿􀳿􃀟󱌎𖻐󰏮𐀂𰌄󽉯𔴐🁏􂈈𗁿𰛰􃀰󂋼𔀰𠣽𝊿𿘁􇺯񏟿𖄑󏫸𔾠󠀔􆂡񰈃􉾿󮼇􅼀󀗭􎼲𞈂𤅯𐋺𕁐􁄢𛄐󍋰􁄰𿤍𘽁򐄗𔾀󰏳𶿐𐐊􎾠񯨜𖁿󀋵􈰍󟬭𭄡󚌑􄾱𼷘𒁫􁘋𢄽󡜇󶂽󲌅󟆀򯌑🇀󍛺􂽡񿫽􏀏𲄋􆻡񿐏𜀐𾿻𠂠򰋼𙄁񏟼𡼐򰈉𤀀󰯳􆼯򐌋𠃐򰯼𝿐𐐂🁰󿤂󊷜󐟧򙖟񍏶𾆒򄦋󕽅􀯍𔚠𡫒򘳏󟸟󾿰񈄞𖳲񫈘󢾠򈓓𬀾򬣥𚯽򡐀𡮯󯳘𛀿🼙􅸞򮃴𬆏򯓺󼁰󭴏󵡯􀃣𬁁񯔜𕄬𰰂𛉀󾯪􅼳򖓠𐳴򟄆𠆎񮻟􌺾󏼙󮁟🔗󐼓󫸬𩺦񏴎󵺝򞯹񌾐񞸀𓼿󀔊𧀐󿬀𝸰󒜄𓀿󠜔𔂟񏰁􉸠𐿳𠿱򠃻󾀡򰏹𤼾􏧌􂅟򟧼𣼀񿰅𙿏󐋴􃂐󟿷􅿰󐏶𙽐򾼆􏃎󿋫𠄰𝔌􆂀򀘊􏷰𭴑𗀐򽴆𖁟򑀉􄸿񠋙𬂏񒃺􊽑󐼅􇄢󐌀𝀰񮔆𘾠󮧗𕾿񐬝󱿀򟏨􏴯󭜥𣺞󎸄𨇼򠄎􈹞򿸀𓋮𯿳􂾠񏫴􄬮󽳌􍹽񿗸𚼍򏠌𥅟􀫨𢲟򿼆􋾐🨁󍂯􀈋󾀠񰘇𑽰𠳴𪹎򱧱𘅑𮻰𣾾񿿶𑇀򼤌􌋏󠔅𝿯񐣯􆾰􏨀􎁰󏯵𑀟󿯹𧀯򐻽𬹱򿿶𛀐󟯿𜀿򰃺𤃑𾫶􃿯󐜆􏁰򰀓􇋰񏷾𜻿񡰀󣼐􏤗𑿾񰀒󧼮񀏻􃁯󯧾󵂯򰯮񡓾񀗭𤆁򲜂񅎳񿘽􎺍񟧞𤆱񂠒𓃽􏷢𯂏🳮􏌏񂘁𓼁򏼣󵁞򡬲󺽰񟨛􋁀񱜟𣾟󏳫􎈟񡬈𝀯򠋳󾼏񰔇󸔠􀨘𐅏򏘇𐿯򿼈􇂐񟼂𜼐𿣻𗁯󡄄𣽟򏣾𑀿󟈛𔀯򯛻􉁡🄞𖁟򏷳􂁐𠇻􌁰򞴌𤀀򠼂𕾀𐠄𑾰򯷶􊾀򀈎􁻱򰇿􎃯񿄍𑆰󯔂􃽏򾠅𝃏񠏸󫺂󢐒𲠐𰔍񄵬󏻹􉉐򑏾􁂿󞗼󣅿󻼐𚄐򡰞𠼁󏠁𾻎򰇽󗆀򎸑𘼰𲏺􍵱𱨉􌾿󁄡𝿰𑟽􃅟󡴊𨁟􏌊󮃠𯷺𧀿𐀉𛾠򐻿𒳂򐷪󜅽󺡓󷼁𔜒񂜊񊳲򏾝񏅿􆉛𸇈𯱮񌺪񔁏񽎙񐸀򭯚􉠙򟌧𮲿񠫞󢿮󐻔𓻟󐳥󯂰󾷷󵾾򡁫𩀝󬐅󶶟󫧛𤾽򏷫𜀟񁀖󭀏𾽇񤼰󏿴񁏟󠣞񳀁𠫠􋻻󁣲􃽂򍄂𠶁񏗗𪭁򢇹񍄒򎻽󵿯򽿼􏾟󐇻􌁠𠴅􈽰򏛞𒾐󠿻𕀿􏨖󏿠𠛻𓁀򐬇󳻿󰔂𕽐񏧷􊽭􏛵󿁀󀈁􃀀񯰁𖀎򯇦􄀰󠠁𢸿򱋹􍿿򿯿𠽯򱻬􂺐𿬒𐾿󠨀􍻁򰯲𚾠򀧿􊉑𢋮􄷞􁬃𒃯򱟸𩀐򿣻𓁮􁠏􆂏🼆𝻾󰓯􇆠񏓱𙂹󟇕􈹀񑗩􏂾󁟮󴅰򿜒􊺎񰠪􋁟󑈂󩁟󏟈󽷰𯏌󷀟󐸂𐁰𐬭􃅿󱓠􆾰򰳻􏼟􌤃􅼯󟧵𑄐򱠄𔃏󁫽󰁯𰌛𢹝񠫷􅀮󰌐𖾱񟤋𠾁𮤉󼂿񀫲􊶑񏘃󿽰򐘒𥽯𰫰􅄰򁳵􈃠򁘍󹿀𾴄􎃮󐴒𜂮񾷻𔅐򯏺𛽏򐰧𚁟󁇶󹆰󋯾𢁰󐈗𕽁񎇳􇄞򞷻𖀠򮐕􍼲񧼴󝐀񓬑🆮򰇽𒵤񀽂󱣐𡈌󾗰󽬣󯀍󐑊󽏡񎼤򑻀󱄞𻂓򍿿𚆱􁔐𕴁𠇯𳃟􎛖􁍵𾫃􏿞򾙁󾿯󍤆󫽔𾤂𛴡񎐆􅺞𠈸𜾐𭼪􊽿󐯬􅁏򠋰𔹾󂀊􅼝򠠆􏁁􀟸𛿯򯼎𠼡󟼊𒻀񟔆𙁰񏰄𘹡񁳺𖃯򿔀􇾟񿨉􇿟􀠈𔄀󯟶𨀿󐧹􆻡𑏸𴼀񠿤􈿀𐗻𔁯񪈤񓈒󣆦𭄘𣷳󐻡󄗛􎀱𚬉𞂽󸰼𙩬򏬎𪱈󀗭󽺁󁫯􌇟񾧧𠁿󐃻􃆠񱋦󺼀򀧹􀉲󑄉𜺟񰗾𑎟󿴂𢾂𠳪􂀟򲋿𑀁򀄝𗄏𒫾𑿠񀸜𔀮𮨖𖾠𞀍𺾯󿛹􈁀򰼝𡿐򰛸𧀮򯿹𖊠򿃹𖀢򀔐􀅐󑟹󻾐񂓌𔋀𠔀󭀼󲀛𕁌󾗢𖈏󭳼􌎑𫇜🀞𞋰􄁟𿴉􊁟󡇾𤻏󑛻𜄐򽻥𑾯񁎹𨁀󏣲􉂱񠜉󼀎򀓲𗃐򾓲􂂐򠧛􈂯󠿯􇾽򠨗𘅐򀃾𔀰򁓹𒁿򝄠𜽯򰠋􆺡񬜈􈂑񠄆􉾰񠗄􁿰񰃪𝿑񿸗􏾯򠫳𡾟󰳺􁃏󏧽􉿟󐧳􎽟󀜇􋾠𰄇𝀀򐋾🊁𠯠􃁐𐌄𕀎𠿹􀏓򞸎񁄟􃎱𒸟򲱀򲆿𢤨󭵂򱫨򜀠𿯻𥄥𑚳󖅌󂠂𞼍󂬃𦃏򑤭񪴠񠫹𶙈򠣎򏺟򌜦󴹻񲧺󶿳𞔀򑸀󲧻𕱁󞿺񃻎󿓾󋹞󂧨𡃃󏋰􇂐󁀊􆂡󰗸𚸿񠠚𸭯𯄀󴼟󐃴􍼭󢃵􏋑򰣵􌼀𑘍𕶐񐗶􆿠񠌓𣼀󱗙􆾏򿐋󽽰񢗽􎅏򞴃󾅣񞴖𑻀𼗭𤿀񡃬󾹱𯟷󿁀򿣾􆂟񐿹􊿟򠜑󴇀󱷸𒂟􀐎𘏠񿼍𚿑򠄄􂂠𰿽􄃀򯸓🅟񐸆𮽏񎻸􉇠𯘀𙂐򠻹𽆯򀘉􇂑𿄓𚂡𱐈𘿠󠻷𞃡񏔃􀾟񏰁􀂿􎠃􍿡򏴘𠽯񯣼𜿀򭜊𗂰𯘃󿁃򐓹𪆿􀐥񁂡򁄃𳁯📹𓿠򂄇󴹽󮰄􋍓𡀀􅹐󱨙𲃼𢬢𨂎󍣥󙼰򿂼𝸍􎐵󵾑󍸙񂿏񎫱󼮠򐬊𓺑𐠈󼾾󠗴􊿎􏿴𝽿񾧴𑾐󱬔􍀀󿼆𦹟􀤀𚇞񟬈𘻐񯛮𡄀񑔔󄾿󏋛񇐅🬉񥢟𑬢󍀲񔮞򇂧󮾏񝙇󕹋󫻴򪯯󖟳󞭿񥊔𓈇𙼠𮼅􏾠󑈈𚿯󱌜𳼑󀬅󿀐򏬻🀟񏏲𺼠𿇱𚈽򟻾􈿀󡌋󰇱񁃳􍂡񿰇􌁐󏸃𖂰񢻾🀑🿶𝀑󑏷􇾟򳀇𙼎􀜏󮁰𿟿𛂰񝨐🋞򯀅􌉎򠼂󓽽󏜒􉈡򁗻󉺽𯐊񈺀񌳦𖳮򞴓初𞘏󯁯𑨎󰽁񀫿𩁿򀔕𒷿򯣼𚀞򰰧𗄠󀔂𞁡񍬇󼄠󰐙𗿟󯃿𞽾񠫿􁁎󿟷󿽐􀠍𕽑🼆􆹏𣻑𕵿񯌅􆁠򠠄𙶟򠌁􇂟🳴𝁜񎫻𖽿𐓫𖾒🷻𜾠񀐎𓽯񯜔𔿯򟿵􅼏𐈂􋀯󯬌𒿿󀸄𜃿񰌐􁻐󰈅𒿠񯘄󽿏򏈙󶃢󒀏􅻨񡻊􂉔񻨜𐈰򼋈𶃽񸛽𪉐򭻲񛾟񌠌󌄡񮟴󤂀񮈊𗻳򓃬𡿾򒉄󠼟񓗣񃀝򯧻􋆟󞫿𛷏򝨒𠂟񑫭𴇐񏷬񇆠󟯾𣽎󟐈􇊯򀌋󹿮򰣫𝼏󂣅𮀠󱤁󾂯󮓣𒼾􏿢𗽐󢐙􋄮򮣸𐼱𐏦𑁎񟐆𓿱񂇸𗀍󯿱􃾑𠋴𒁿񿏽􂌮󾠁𤽎󁛹󶼮򐋨𠂏񏫝𜀐𽔁󽿏󏴓􋆎􏴕􊁁񌐚􈽮񰘄𝃁񠓘𞾢񒟺𭂡𰈐𛉠򿸜􈾠񀐉󷵐𐫵𜽐򿬥󵀀񀀗𓼠񂻨􏃀򠠒􍽾󀷪𢇠򢐇𤄀𰘄𧾰񎿺𢽮򟗜𖀐񮘃𘾏󰨓𘿏򰿷􈸐񠌄𳿿󰸉􅄟𑴰􈈀򳨁𩃡񰯹𑹿򽯳🀭󎓴􊺁𮸮𥀰񯻰𫿢񳜧󡇐񒋾󾺎󾷩𧅈𯷀󵱄񞷤󾸅𣻶􅻠𐧗񗄀󐛿𝀿󞐈𒅎򐰇󩀮򯣷􌁟󰃶𙷡𿐓񃀱򁇳􏀑񡄟󰾀🿠󾽞󬰎󎂄񼸋󸄎򤿾񪇱𡲫𮯢󞏈񅏬𗼨񴲺󧭿񪋀򹷱󪸑񝑹򏻄򖰽񋍀󠔆𒀡𠄋􆀏􏼊􉻰񟼏𗿠򀷾𫿢񏼂𠿰𐴍𑾰򟰞􈾁񰈄𦄰񎨗􍀁󑜏𼁠󎏸𝿐𯯳𡅀򏨃􇂏񰔈𝂟􀴁􋉁򿇾𣁢󏃰􏀀񰨔𓼿򠨚󵶯򏠑󳄐𽯪􆀐񟰕𦈐𾌃󶄰񀀋𘹞󏼀􀾼󾧾􍷠񏔐󿁰򾋤𨃯򡠦𠀠񰈕􍹯󏨅􎁑􏤈􉁟񿟼􌁯󀄇𭃾񿋯􇽠󟌘𓸠􏣻􀼞􎷹𚽿򀻾􇃰񏳮􊾐򰋞𞂿򱻹𐁯򐟛􏁍񯔅􈾰𯳳󜹀񰏱𞀟𯻸𚿿󡄂𠁰󰐂􋿏󟼇􇽞󰜋􎀰𿰎󳾰𰔈􃂰𑠃𖄠󟛻𗻏󏓴􇿰򏔀􉹲󎫳𱆏􏓯򑅽򟀛񞯰񐈕􋲬󐴙󛠟󑰓𓷟񃛰𗱢񬗾𕾟򾛿𙻀𐨑𫉮򯔥󸇄󪜃󱍿򓏚󱽽􏘚𡷾󽟢􈲰󠸇󸂜󲌕𒁀򒯵𞽠񰿯􂾁󯨡􊾟􀔀󱎯𒃩􃅯򡬄𔃠񟔜𑺯𯴒󲿭𿟩􏂢󎸔𑺀𰰒𰀮󐄃􊺁񠫲𕿯񠳯󶿏򱔆􂿐񀴚󿾐򏄇􊀀񿻲𖼠򾻯􄻏𰋷󷽭񰓿􁹰󐣽𙅒򟤏􎿲񀌝􌽑󀗳𓃠󠈈𔾱𠟶𘁟󡌌𖀐󠸜𗼁𰌆𑀱𿧿𓀀񀬅𣼁𐯷𕿰򰘍􎄯񿛻􆃀󏣼𗂏𱔑𡂐󿸊𧽎򟳭𖺿񱀀􈁏񿻫🸀򁯿𢂰󠈆𗀠񟇭𫄯򑛽􋄟󱜀􍅲󀋾𰉑񑛻𩿱𯯳􅻟𡸈𙻀𿇮𒹒󂃹􉷞򠄐􄎁񌜬𯄞󿛥󺺀񰫸󙿮򍛛񋽟򑫱񈆀󟛜􄂬􂤊𞂮񰔏𒼟列􌾿󎐐󠀰󯻼􅿀򠘁𪀡𲇾𧅾񰇵𕊀񮏿𗿏񏣽󾄏𽤗񕅢𭴩𥄲򟬒𹾞񗿼𓽚򏌏󾹵𠃶𐴁񯀌𩵜􏋎􅇴𠇫𘑐𯛛𝽽򲬝􂄐򏧾𞇿󡏠󶼾򿗾󶾰񡗠𛂿󏴓􆿠򡰝𖽌񐫣񀃍򑄝𖃌򰐖􌎐񎜁𗄁񀃩𑅢󮀒𞈰􌳿󻅿񿇽􄄍𰎿𡃠񠄗􈸰🌈󱌁񐫳𘂀򰡭􀳱󎠉󺀿򃬂񘆊򮤒𴈲򱔁󲿯򿜓􊆠򂤗񝔡򎌃𩋀򏨟𛀒𳈊􁂼򟜥􆾰𯻲𔺰񏔏𣂿󀃸𒄏򠀦𜄐񏳻𢃠𠈍𓽎󟴂􅿀񰜒󶂰򒀭󘽠񮼎𜀰􎸆􊅏󑰙𝽠񐇯􏀑򟰂𫂀񀯻𡾎󿧱🼟𿯳𒅀񟳳𤼿񿋾􊂰🣲󾀞򏗸􋁂𰧷􎿿񯟹󹀯🴘𝉡񿨆𧼐󏨙𭁯񐤀􇿎󀔕𛮞񽗸𙀰𱷺𝿁𠌤󳿂򐘉􉁏󿻽𖃁󎰊𓻟󍿷􊂟󾴙􁾟򯸐𥂯󠳵𔅏񯧳􍽐񏻻𒆡󑛿𓇀򐃸𕽠򎴘󨃂񡌆𚄿🨔􉁀𲋨􅺟񯓷𢆞򑧿𠀯𐓨􋹟񎷪𒿁򠟼𡇐򮠍􊀟򱰎𞉀𮳸􊇡󒀏􎄯🛸􂆟򠠠𞿍󿓨󷻁򫧻𗁯򠟑􊀟󀘟􈆾򏷺𳄿񟸇󱾑򭴆􈸎򮴍𐈿򯨅􎿱񑔀󤽿󟻮𰮠𠘯󹆞򰻻𔾰򝔉󕀐򢬋􊿁񌸐𡷞򰇚󩾠򞀘󺼰򮨍𤼾𝔆񠂂󲏗𛂕򐉩󁏏􀬚􍅀򠛦󫽔󮠬𺪤򾜊􉂽󂔂󷎠񐂽𚻑򐠥󨱰򱀩𛶠񠘋􉼮񝘧𣋠񐸏􉁯󱻜󳀃򡧮𫺟𿷩𝂣𐏛􀽿񓀀󭁑󯌂􈁄򲏉󧾁󰏨𤄁󟻡􏾼񠸇𡶠󾇺𡺯򎗱󽽏󎻷󵽑񁓟󺻠𱬟􋃑󏷭𣻟򱜋󽆱􏗪󨁝􀜊𬄴񏼕􋽟𲔜󺃒񠿯􆍐񰳱𝿒񟔊𔑢򱿉􍿋󟰇󹁁󠰛𴽢򟠌󺀐󿜏􏄐󑯫󸈞򐣱􏆄򒃲󹼞􏼖𚆰𠗳𙾐񐘀􆁯򑈃𤿐򑄒𛾰𐀉𐂰𠣹􍻯񀌬􈃿􀿴􍅰󀫿𚼟򐼀𔸾񎘏􂄐򾰑􄾱𑴂􃂱򚄌􇄱񢸈𖺐𯴋𖀑􁰟񒂯񲋿􈆽𱃳𜿟񠘊񙇯񎘀𗅯򐇧𥅰򀟾󧍏󏠔𑷔򱌓𾈠򐻷񁿝􁳱𱁎𞠝𰿯𱩃􈅿􏳩𠂟󰀉𙀰򏰂𔃀񟬃𘄀󯰀𛃰񠻽𐃐񏓼󽿐𰄡𡃀񱀂􍂰򟟽刟󨏕򏇽򟄡𒽯򰿛􍆔񎊵𔶯󱟱󹆡񳓷𙳭򐯾𱂺𱣍􊻎񣸻󵅳𰣳񺪣𭓦󛇿񡰋𖆸𫯡񁳑􍛡𐃂񣯸􏂾񀘱󛂑򒠊󵻴򠬨􍵿󡿯𻀠򰬏󟎁𬬤􆇠􂤙񖄼󏓶󲳏񠧝𮽰􏧯򦊅񮏖񏚮򺸕󔁽𰔆񗰎􏪠󝘎򺿋󪁐򞮔񎉌񰬪󮾘𠢷𽄢񼄓𖊹󞦗🮞󦲊񯥾𑇦𶠒򨄢􂀯􀔄󜾿𐧦􁀯󮿦𧻱񑰓󝀿󠃽𜁠񏜓􉵯󢧐񂳡򑧱𕇏􀫸𝷟􎰲𘆍򤫹𒁎򣘬𱈥񞌳𥬿󶣺𿸞􏳪𢃎򿱆󯸣񨄬􅯱𠤠󿇠𽸢𪆱🻜􅶂󙼩񓻟󭗸𤀽󚟨񒑚񾆽𚻟񳜻􀉾𿌷򏄾򏃊񟁒򝏳𗲏򯲵󕂞򊷗򸇰󟧟𙈭򍿶𙀱􌿧𳐑󫐮􌁮򀬉𪿍򡿩𳃠򀼡𾿐𑜤󽅍􁃛𵽠󝻙𫀒𿇂𻁟񏉀𻹭󳸑󻉬򿴖􊂠򏼐󗂯󞐄𜎏򠔦󭾮𡼉񫀐󒤛𔴢𐳕󱁏񁧚🻾񒼸󟅲󏯠𜃁򓸓􈋮󟰖󴽂񣵝󩄽񿣷𫅐񝄓𐴞񀌇𛀯󟸄𗾿󑌐𦺰򐄃𑂮򑄍𑃐񟸆􉁀򐘄􃃱򒌆刟񽷻𝅐򰈆𵉠󀣳󹾀󀗎𰂠𣧩􇀠񏸴𖇿򭛳𘄭򮿩󿼢󷔍𝀯󂼑􏀟򿰗𘼎󢃽𒁟򯀅𔿁𡜂𕁟𐋮🿯򀄌𙇁񡏼𑀡󏓫𧃁𯬚𣂑󿼙􊂀򟓾𦅿𑟳𕳰𿟾𚁐򠘃󣁿􏘆󾼑𑐇𨀿󂌀𛻮􀏮􅁠󰓼🁯򠛿𔂠򐻼𘂠𠈄𔁰񯘐􇁰𠻵􋄲񰄍􆿠􏼉󷻀󏇸𣻱𿿵􄃱򟈃󹾀󏰉􁹰𯈅󻸰򿬑󱻠󑯷󆶁򟸆󑶞􀜄𣽿񠄌𒿞󽻼🁟񠟷󧅡򀈧􋁏􏘌𑄐򑜅𘽠򰄄𝁀񟯮󞁐󠀎𗅀񠻿􄷡𿨀𓃢񀷲𚂾󀀇𚽏񐔉􈁑𓜓􀹀󑧓𞒽𡀌􋌅󀻽􆎽󝜈􌿏񯀳𜅁򮯷󽂑򞃮𻊡񽨝󾉽󞴁􏁭󿋎󷅰󑋾𰿀򞟨􃾰𐟲􃊏򱤃𓃰򐠃񂁀񯳱􌼯񐤆𕀞󀸊󳾯󄨅񸰅𼿂􊄀񐑊𦓧􀶎󼅜􀄹􂾥񏘪񂸰񎟴񞂝󞟉󡱮𲈑󪾱󐓦󴾠󱗑񂻬󐀐𙁡刏𫾒򟴜𥉁񀧹𵅐🤩𘁂򭨩􆼛󜓷𢃎𰳧𙹿񠗸􅃞󱛿󺀯󠘖𑹒񑘑􉄐𐠑𒽰󞸍𕽠󠈈􁂿𲀂𨀒𿴀𒿿򿬫􄵝򰌭𑆰򳋲𒇏󠨊􀌃󊧴񁾱򁗱𚽎󏗣𰿰󁀔𳋿񢜘󴄯񐼕􇽏􏝿񮄈𦏖󣳬𾿬󺪑𽢹󣗏򜶒󓲝󟭿󴳴򚳁🄒񽫍𲸲񸳅󥱏𽘍󚾠󅜷񟂓𝱘􌉒󟸝􈖣򤯹𙎔󁼃𓿿򡠌𲽿󲸂𰎰񱆰󡀐򣬛𤊱񲜃𞾒󁤄𓅀򱟰󚂯𜯿󾆊󯳢𠻀󏰅󽿡򠤰󾷲񿧪􆿼󾏮󻊏񑤅󵹿􎣞󜃯񠄨񚄞񾸫𪁱򱳰򳅲񡄙񐻏򭻕󻁞񐤗􋁃𲷾􀏯򤇿𩼑򑔧􍀎񰔁𚄐𾿺􌹾󰬏𔽯󏷺􄀟񾼐𒾯󟨋𚀁򑄓𭹰󯼗𑽞󀛯󾿰󯳽󝺐򐳹𔹏򱇻􋿠񡗼𚸯񿘄􆺀񯬆􍁠򏄁𞄁𱧹𕀡򱣺􆿮𮸁𩿰𰷤󾃠񠗿𓃎񰯗𒼏򡔘􊼿𐀑𚁿𐨊􅾿󐫶𲂟򟷺􄀠󀄂𕀑𿬁􊀞񾗨𝀓򿈈􇼲🫾𑌏񐇕𯇡򑧼􇅯󀘋𖿯󾳮󸺎񮸗􅈱𴘙𡰏󐃧􂃯񑛸𖁿񿏸𕂑󮰩􌃐񎤆𐃰򀔈􃀎򰄋𚃰󞌄􄆯󰬆𖅰򏬔𐁌󯼄𗇏򡀂𗾯򠬆𯅓󭀌𭽀𰰅𐁯񏤍𒿐򟨠🽟񾐞𑆠񰈎􎾁񠐉𐾞򰋺𑽿񰧞𧺐𠟴𠆏􎇠􌃰򠇪𚃎򮳾􋾁󯗫􌿐񁘀𔾱񿬕𙽏񡌄􀺟󯴢􆿍🬈􌽯󏀦􇳡񡄅񀿝򐰌􅽰𯄏𓷟񑃵󬄞󒄔𤄐􍄅𛹰󏘁𖀐񀟭􃾠🬦􋾮򰈂􃀟󑋻𜿀𡯰𑀞󀴐􀁿󠋶􉿿򰳾􀀐🮾􅀁𰀃𘄞󐨆𛃒򑘆򸄁𯸄􈿀𿇶􆇎񯷻􏅁񟇼𓀠🜉􋄯񏄈𖄟󮟪𙀯򠏺𓾡򭷿𕺞󐘄󯼀𿰇􎾰󐟳󼿎򯸍𒸟󟣬𘽏򿸘􈅏񠇷𐾮󞠚􋌎򀟙󺆏󿤐󹇏󍰟𗼱򏧤𤾾􏰌𙂯񽐓𖃟󀻹𴄡񠠒󠿀𾬃𝺯򰃺􌀰򿼈􎾀򏻯𡆀󀫻𔀠񐐂󹾿򐧟𡾂򿫵𒆞􀿸􊽠񁼌􌆿񏧽𐁾񠨀󿃠𰈆𙼠𐃚𗿟󿸄𧁀𐄐𐀁򞬀󌽰󑟽󭂮󠏭􉀠𿏽􍃮򏼃𐄰򟴄𦾁􂋲􊁡򀰈𓾏򎸄𖼁񀈅𔅡𰯸𛃠􏇻􇀯􀌌𖁏𞣣𞅯򟄂󾀎󯸇􌊡􀷹􁹏򠇪𚂁栟􇽠򁞩𝂐񰻨𥃰󟤪􊸯󟣴􈶯🰊􉁿󿯬𧾯󿯞𠃰𮬟𘾏򠈙󼅎􀟽𚃰񾺷󵼀󏫧𙺡񎧒􌾡󑃚􃁠񑓽􋼯򐘂𒃽󿽀𡹿󞰀󼻒🸅𵈯󿄟􂿭󾛲𠺎󟯱􄀍񠔁𐀠𡗳􅽟񟬇􇽀𯸀𓼟񰠄𖅠򟯺􁀐򏌄􊅎񿫻𨂏󿰇􃀯󿄆􎅿򮤌󶂡󟟩􊅯􏬐𡁰𒔩󿀏򮨏󭼾󀟼𡅁𯿰𮿰򹿢􎼏񾇶󸃀񾰒𝾯󿜝􇼏󟈂𖀰𠟹𜂾񟠄𑀀񰣽􏀠刉𒁰󯃲􋼯񰨋𔿐񠃮𛾱𐓼𖉯񂴄𜴐򯇡𐼿򱤊𲀽􏋡􆂿􀗾𭇠󟏩🀝񱿧􌃐񑛳𕻐􏣽􉂏񮼈􍄰񏐅􅽯򰿭𞉰񢧷􀿑󀓺𡀏񟔢􈁏󰈏𗅋刍􀹮񀏦𕺎񾨄𖹽󂨏𞁒󰃮𖺐􁜁𹓀򏜌󹅀󽷸􊂟􁈮𗁢񏈽󦱀񠇹𔽮󿸠󬅀󎛺𕹀🇽􇀡񎧨𚀟񠷵𡽑񁏱𓃐󃈍𒿄𐟫􍂡񟄑􂽞󡄁𘺿󱃱𚾰󡻿𔾿􀨂􄽐󠀆􂅟󰳶𐸁񯘆𗀟󰃵𕿱񟰂𕆟󡀘􃾏󐣽𚂐񰔕𖜢󎼗𗺱𑴼􆊿󿌽񁂯󰻗𖉞𯻔𜆿𬿿𧂃񟜘󮿑򲰣􌽟񀇝𿂐𿷯𒃠򰳸𧾠𐀈𞽿򰬐􃅐񠜎􄅁𑨈𧻠򲜎𞼯򎘑𧽀󞟵𗽯񠰈􌍣𲋱󳃠񝸏񁷰􀈨𬋞󡄅𢵠񐬃􅽮󱘔𯼰򍧶𣂮򾸡𱆠𑬙𙺏򏐀􌺞򼿮𹿏󑬖𨀾𞠇𪽀򑋱𴿐󟣶􏿐񐴮𛆏󟬀􉂱񠟹𠾐󠫰􂾾򟻼𕀐񏈁𘽑𡇽𡂠𞬄𛄰񯘌􃾟󰏴𓁠󯨅𗿟𠄂􍿰򰇽􃂏󀛺𱃯󟤄𐄠𰔆𐽰񁠔𬁀񮧹􍁏񿫮𚂿񝬅󽹯󞟰𒽯󯠃𩂱񐣫􆾰");
static const Tensor<48,32> layer1(U"򁯫򛿼𜚓􈰺󃏠󳖵󌰭򄂿󭷙󓽼򷀴𑕝󴏺󪈂񏶫󤘿𣃈󃽌𬜛󘈤󰏶𗷁񏮤󺰿򖸌򃾋𮹃􆿭󦏵𼹎󏂟𩨼򩳬󳼣򪐔𐎞󋯳󭄩񏎖󽸾򨋔𓿊𙠫󱕫󻏴򜶬󏢄􁱀𥫻󳿒򎠳􊬓󵎹򃮭񋷷𺤻𹠔𳬨󞞃󌞽񪎽򭢅񋴯󴠻𶞻񳬋񼑃󇷳󐎴񍸩񋹅󶬻񚳵񳮘􌊃󌨛򗎿񳂍񋇳􈘻񠚆򓮕󭤓󋑨񲎷񮺐񋍥񻨻𷷂񃭌󥓣󋘌򸎵񏶕񋧧񆼻񩖺񓬤𵨓󂼼򖎺𛘻񋿿𞤋🀓򢼆􋹺𽛉󶿟𰄩𨱤򱈊𥱠󞋯𞅉򁟬󮈓󃐫󾹀𑃏󺖇񀻧𻘭򡋢򮊺􏇣𿶏񀛡󥐰񞓡𝴐񿓛􍌆𔿱󷁃󱋬𩼂𤗳𩸀򠛏𢀠𿕖𢌱򭷦𦇑񑬯𤄡򵜇󰋹򮻻񝖂󎏲𱊂񢫛񺯐󋛠𱣮򘹜󣰍𱋲􂼇􀁿󧺚񨇖󆹿񠇁񎐐򣧥𒎯򃩒󫌖𑼄𚈐򝯣𣼳𠩆𰅱򻠵񤰎𱣘𠇣򁗣𕿢􀀂󿴱򠳂򑶀􁏮𽄤󯫵򏅓󴅓𾂶󊪼񨊉򳃆𷟤񧄡󶊔𸛞󣉜񑨬𥱾󔄮󆭩򜼥󓐏􀨵􎈍򽫚󚄡񞿾𨁡󠟃򜑠󁰄󶁳𡮉򑺼񷘿󗗸𯚁򩧫􄓬𠉱􁸌𳨝󑈘񩊓󝍘𗓳𠬇𲳀󛝩𗘥򜳤󿷟􍥇𴿑񒘕񑃛򙥑񛸎񒓕𬍢񡔈򑄬񾆡򙶁򟠀𲹂򾇄𙹓􎿧𰹂񂻢𛻀󎴘񋆊󄀀􂇿񯜋𫎿񒀧𞁯򑼐𴄭󿉈𖆱񏝑𽑁򁌫𵀿򑡃􄍽󿇲󹹎񵏼񉒿򣜭񐆑𚦁􏠞񶐝𽶩򯿴󰲍𐃥󻈂򛡋􏰈𪻥򷇩򋼔󾷯𡴎􅒝𠼖񑀐𳭧򽌑􂢽􉎤򐯵🍏񁈭􅋭򭠥𭩭𠠹𷼐𡭃𯙰򱟺𭄌񥘎𔱼򿧘𱳱򭠛󡭭񻹃󟉡񊌆󀽭󾔷𙳑񂬄𼷎􋯀􉾃񜴩𧙛񠖻􈔝𱋷𧟼򬫴󳠓򣋋𯽠񓣑󟿯🀌󍸿򲻳􈑍𝽈𝫱񱛲𯺅𓘳񄍞򋄟􃫰򣏯󝉜󠔃􃋍𐰝𝆲𪬋󯾭񩶘𨄢򺯘𴱠𰧩𕀲򣑈𦼰򯀴񉪽􇼢𽲂𲔽򆜀񟘡񶫽򟤥𱊀򑠪𯃎񺖴𮂠󰼡񗾽򟀫𜑴󒿧􎎓𫼲󅃡𥰴𘅞𣧺􂠒񋯵񇐞򜳸􇷿񤎋򴗐򋟉񦑿񊼺𕎎󽇷󷒄𱳤𿱐򀜢𠓻񢰶𤚁򲏘𦄿񞌝񕽕񽈒񏂀󯛆񃰚􎨞򏻀򯯺𭹮񁹹󲟷􁃛𗾡򾯅𝉒􄃂񧍦󓴸󪐜􍃋𖼬򔙉𒾑򽛅󭙃󏻧񟅮𮰙𖒟񛻽𕽺񮟶󸎏󏂪𝀾񻳂󯅍򳤎񐾰􈧕𨼴󑠋􁋣𡗸𺪍򲈎󲐒󡰯𛿂򻯗𮃥򳏵񢒯𣎸𝹏򉻚􏱷󟫶󣬑񳸒󗆎򿈀󑃿󁴃񃻤󴠾􋳐󏗻󙼣𱋫󳖒󮷏􀋤񦭿𶲰󴫱􍁄󁡉􀻁򠹡󕷻򡷭񇓅𯪾𺀉򠟷󬶀󐄍􊸳󼷛񕍗􏸩񞑃𜼱󬏢򟤰󛸅󟼶𠒧􃇐􌌁𜄗򛏃񡔹񲈎񒨥𝯳򒔡􅸔𢑒􋶐􋴅󊓮󜛑𚽋󎠚󽌸𬄩􎿿򍐎􆵱𰭃􆹃󟘪𾳋𭿟𓨏󁶴􄉙􀠫𓮰󱐎󢂾񽝨􉃋󬇆𯉛󬴁󦀻򬭺􅑪򿜪󼷿󃐐󶺲𣨓񘾀򚛟񨁁򁩤񎮲󡫕󴸂򍰃𵏷񳃢񀏅􅇋𸲓򲱀󣠞򐻚𣎠󭸹󾹰󏐚𖁢񧄢𕶟񓵐󟄞󿃶񲶬񼨠󪛟󩘎󮫎񯏬񁈞񯘖𮇾󧼄𦸁󮳾𲿈𡋤𞉳򱣾𨽯򼠼􍾎󏿺󨺨󞋺󮼻򢅃𦋏󕣄񸆄󢝆𓻧􏋯񎒆󰆍󰪔🐥񎏽𢐋򏾿𱼗𤎟򾞪𲋁󡀢􂆯񲬢𨌣𭄡𾀑󲓆񀌴𾨴􋀏󓰆𖺋򐹂񅇍󂱛🾣񢗖񯵘𥧶􎫻󞏧𪳀򑤘򽲓󎿏󻆟󰸭񓁐򀠝󞻯󯃫󫒁򯀐𢎈𬒷񓽍񐧶񑃋򂠊񦔱򮇨񓊠󝗻򏀱𹬟󭸓􍬌󭿽򁧆𙆰񑰈󷀭򽟢񠄣򂏑𷩿󟳌󰄛򃳐񭆡񠨁𘎽𠋽󦵲򲠝𸇮򾬪󵺎򾃩𿈟󠼳񧙟򱌢򸷪󽰦𧐻𬯨󜭜𼸉𳆢𡶁񘌛󺮺󳺡񈇡󴔰");
static const Tensor<32,24> layer2(U"􆋾򣸐𚐳􇷲򉏺򨝗󍘽򶎿𮐚򳷒񵛻􃙰񆯿򘉰񏌫𳀿򑩗󃵂󢥳󺉌󁯤𯇳񋥴򡤿󪬲񳺯񼴃󼝎󍏭񫰒񏎧󬌿򟥔򃾦𼾃󵳷񌯽󒘧񏡜󭤺򊫆򳯙񨩓󆿔􊎻񮒱񋯠𙰻񁒵󣭸󌵳󎬏𴎴󨠐񋏆񯤻𠸸󃭚򆘃󌡾􏎯򾼭񋽬𽜻񿠺񓮜󬨳󋿠񲎴򘟮񋤆󪰻󳼻𓬡󩤓󆶼򡎾򐇔𖂀򾿞󢾯򱐏󷖀𾌦𓷭􀜛󪕌🬅󴵍򞔲󭂱񠌒𺌜🷦𭈥򰜼𥍒󁣒🮼򻿴󺺱󿗼𪒣󟴁𚉌󍯮󒽠󑼌񋿲󢠃􏇣񢔟𨁁񎫨𜄎򀯫񉉍򂫢􇵹𝘄񋂴󶁟񏙳򸲊񵿱󼗞󳌠򑠈򤵯򒠖񈛟򂃻𬷛􌀯󿑼𶔼򑵼󎲭򆾱𤇺𒙜󂄂򎆄𤋻󦻀󏤸𧎎񮻳𓁞󁸓􅓀𰧗󜱐񂺹񼩛󄯝𥆤𝼊𝮓𳛒󸀫򻭀􃯀񣴖𪀎񟣦𱋮𱏣𺗰򂣓🟽🸜󼆷󠜠𢆱𲨓񒉒򢘙񥅟򎬢𰼳󳷯𴫳󘣄𮱴񡣪󧽂𛾁񜵨򞧬󵄻󭋑򏏫􌵭򙛑􂤣񦊈򟿀򑂌񠾋򏈈󇠹񇌯򍻻𵄮󀃼𛺜򘇔􋀴𡸝󓂯񴠜񌉀񅲴􇰅𯀆򏃠􂭳𿉱󰄱񓼭󧽫𯽖󊳬􃑭󘄌񅭍𧼍􏁑񟜣󑏞󞨬􁀢򱕄𾆏􀅏󟄿񞯙𱋒򮬡񄆳􁧺􍻀񚌺󶼕񞄃𦊡񡸣􎺲񭩙󥺎򁓚񁇂􈄑􌄯󴇺󴁲򏫬󿄑򑒽󽻎񫯟𰻝񾑶񊁄󂖭󨿣񿼉𹆵񬼛􎱜󹯧􍃐񖕅􁈲񼨫􃽂񇼘񠮾󢼷󲍠񰃵񕾍𐔀󫄀񣯲񇄱󑓻񌬲򠇮𾦜򮛜󞃥󂹈񍺤񮐦󰈧􏙃󘠘𤦁򏟷􎹿񂣜򰾬򗠜󨅲򃦇􌿻󵽁񟐰𝋫񠰙󻍾򿨱󬲯򣌩󪆾𒨁󜏍𒜚𞮂򡋳񰊬񣫠񈪰򼫃𜱴󭰞𖹯󐷄󜷟𰺦𱊡򒧲🲽򑪺𲈜񞠿󰕁󎳖𶇞󁳽󴽏񊺿𒍭󮰞𪰾󎰒𕃰𲬜󴵮򩗛𸮐󎠛𗳢󬬲𫃳𶐸􎆡󏃺񂳑񍨖񤇾󟯈𔶄𝛲󬍟󃰩𨅂󿿝󸖟񍚫󘇟񒚮𛯵򂘜𦏐󮗏𼁾򂩡󣹄􀜲󽃌🠂");
static const Tensor<24,16> layer3(U"𞖀󋽨򮑋􁱢񀯲򿙩󏴳𡆿𪦄񻿄󋥳󼕼򱯳𺷕񎔸𽪾𭍈󬁶񼲜🧦𾯬񀐨󏿪򶂿򨘸񫾰𪂃󓶫𩏁󿗰񋂟󠐼򼶯񓯲󧛓󔶇򮎲񄘙񌻽󠬼󽡕􃯚񄧓󉰢󸎹󅠾񋫍󠘼𮪄󣱼󆅣󟐌󣶎񟴹󳋒񀋖󎻯󯇓􄺱򐘉𩸑󎅅񁀜🟙􏂿񟼉󵁀򀛼򼄎񏄑𞌢񁘝𸻞򟄚𑆔􀠹𶋒󑠗𪆎򮘅𬄥񡫄񄃂񟏯􇼯𛴒􎾀򰈂񅾞󞸢񊐀󑂭򼸟񩶍𗟱󢌮񆊁󣀯𚷝񬄤󽃾񴘚񈵭򞇥󼽱򔄘𶄠𯋒󾵲󢓽𰾰󯬇󙔥򣢽𾄢򬣜􈴮󱼌􋳃񾳐󳰿򝄀󼼯󟴀􌂄񠉼􈂠򿬌𔼁󀔐󼶩񲋲򼽎🻭󯀁󀴊􍃾󂤕󢀓񋋾𣅎󍟳𕻟񠘳󳀡󈇸󲸜򃤹񵉣򽞅󟽀񌿙񈓡򓓐󞸾񾍿𦐠󟤳𤼝򍧓𥈀􁼥􄻁𩬲񛉍󑀭𴾎򟇨󩼰񻰃󼯢򀣴󹻗􇽿򏟼󈆁򑲛𱎥򏟷􋢨󪶍򼠵󷂝􊂖𷮻󪗿𩁱󱀂􃍾򮖵󹂟󁈜􉄃񐬄󹳫󞶁𗆻󁟫𶄽򠧫󬄿򀯥󿠝񟤐󫷀");
inline void infer(const float*x,float*y){
alignas(32)float q0[192];
layer0.run<false>(x,q0);
alignas(32)float q1[128];
layer1.run<true>(q0,q1);
alignas(32)float q2[64];
layer2.run<true>(q1,q2);
layer3.run<true>(q2,y);
}
}
namespace joint{static double params[]={1.8,0.25,0.25,15.0,120.0,24.0,5.0,7.0,1.5,2.0};}
namespace contest{
inline double branch(const Frame&s,const Team&team,int rival,Kick reply,bool both){
auto g=arc::initial(s);
soccer::Action a[4]{};
for(int i=0;i<2;i++){
auto q=team.a[i];
a[i]={q.ax,q.ay,q.kx,q.ky};
V v=roundedAccel(s.acc[i]);
a[2+i]={-int(v.x),int(v.y),0,0};
}
a[rival].kx=-reply.x;a[rival].ky=reply.y;
if(both){a[5-rival].kx=-reply.x;a[5-rival].ky=reply.y;}
int sc=g.step(a);
if(sc>=0)return sc?-2.1:1.8;
double far=1e8,ours=1e8;
Ball b{int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
int lim=std::min(18,s.left-1);
for(int h=0;h<=lim;h++){
bool goal=false;
if(h){
int edge=ballStep(b);
goal=edge!=0;
}
double h0=1e8,h1=1e8;
for(int i=0;i<4;i++){
V center={clip(g.px[i]+tab.drift[h]*g.pvx[i],300.,11700.),
clip(g.py[i]+tab.drift[h]*g.pvy[i],300.,7700.)};
double gap=norm(b.pos()-center)-tab.radius[h]-(g.cd[i]<=h&&!goal?495.:440.);
if(i<2)h0=std::min(h0,gap);else h1=std::min(h1,gap);
if(g.cd[i]<=h){
double&d=i<2?ours:far;d=std::min(d,gap);
}
}
if(goal){
if(b.x>12000)return h1>0?1.72:0.23;
return h0>0?-2.05:-.42;
}
double position=clip((b.x-6000.)/6000.,-1.,1.);
if(std::min(ours,far)<=0.){
double race=std::tanh((far-ours)/260.);
return .98*race+.26*position-.055*std::abs(b.y-4000.)/4000.;
}
if(h1<=0.&&h0>120.)return-.40+.18*position;
if(h0<=0.&&h1>120.)return .35+.18*position;
}
return .28*clip((b.x-6000.)/6000.,-1.,1.);
}
inline Route choose(const Frame&s,Route*menu,int n,Trained&policy){
int rival=available(s.p[2],s.b)?2:3,u=available(s.p[0],s.b)?0:1;
bool both=available(s.p[5-rival],s.b);
V ball=s.b.pos(),direct=V{0.,4000.}-ball;
V mate=s.p[5-rival].p+s.p[5-rival].v*3.-ball;
const Kick replies[]={{},impulse(direct),impulse(V{0.,3040.}-ball),impulse(V{0.,4960.}-ball),
impulse(mate),impulse(mate,450.),impulse({-1.,1.}),impulse({-1.,-1.}),
impulse({-.15,-1.},540.),impulse({-.15,1.},540.),impulse(direct,340.)};
static constexpr double prob[]={.14,.20,.07,.07,.11,.06,.08,.08,.06,.06,.07};
double best=-1e9;Route chosen=menu[0];Path path(s);
for(int i=0;i<n+24;i++){
if(i&&allowance::used(7100))break;
Route r;
if(i<n)r=menu[i];
else{
int a=i-n;
Kick k=a<16?impulse(tab.dir[a*8],800.):impulse(tab.dir[(a-16)*16],480.);
r.kicker=u;r.intent=Intent::Pass;r.ball.k=k;
Frame after=s;after.b.vx=k.x;after.b.vy=k.y;after.p[u].cd=6;
auto aim=flight(after,path);
r.ball.who=aim.who;r.ball.t=aim.t;r.ball.q=aim.q;
r.next=after.b;ballStep(r.next,&r.walls);
}
Frame after=s;
if(r.kicks()){after.b.vx=r.ball.k.x;after.b.vy=r.ball.k.y;after.p[r.kicker].cd=6;}
Catch f{r.ball.who,r.ball.t,r.ball.q,0.};
Team team=chooseMotion(s,after,r,f,policy).team;
double mean=0.,worst=10.;
for(int j=0;j<11;j++){
double val=branch(s,team,rival,replies[j],both&&j%2==1);
mean+=val*(prob[j]+(j==0?.33:0.));worst=std::min(val,worst);
}
double price=mean+.12*worst;
if(price>best){best=price;chosen=r;}
}
return chosen;
}
}
inline Route Trained::pick(const Frame&s,Shortlist&top){
Route menu[32];int n=top.assemble(s,menu);
if(available(s.p[2],s.b)||available(s.p[3],s.b))
return contest::choose(s,menu,n,*this);
double scores[32],toll[32],reg[32];int original=n;bool outlet=false;
int fallback=0;
double bestBase=-1.e100;
int win=0;
for(int j=0;j<n;j++){
if(allowance::used(j?6450:6990))break;auto&r=menu[j];auto x=routeRow(s,r);
Frame after=s;
if(r.kicks()){
after.b.vx=r.ball.k.x;after.b.vy=r.ball.k.y;after.p[r.kicker].cd=6;
}
Catch f{r.ball.who,r.ball.t,r.ball.q,0.};
auto m=chooseMotion(s,after,r,f,*this);
auto inputs=motionRow(s,x,f,m);
double prior=SeedPolicy{}.route(s,r,x,j);
alignas(32)float y[256]{};
prepareRoute(x,prior,y);
continuation(inputs.data(),y+96);
double bias=0.;int biasCount=0;
arc::project(s,r,m,y+128,bias,biasCount,nullptr);
 if(r.intent==Intent::Shot&&y[147]>.5)r.ball.full=std::min(r.ball.full,-1.);
reg[j]=r.intent==Intent::Shot||biasCount==0?0.:bias/biasCount;
joint::context(s,r,m,reg[j],y+192);
for(int i=0;i<256;i++)y[i]=std::clamp(y[i],-4.f,4.f);
toll[j]=review(r,m,y);
double v=0.;
alignas(32)float z[16];
teamValue::infer(y,z);
auto p=[&](int k){return 1./(1.+std::exp(-clip(z[k],-18.,18.)));};
const auto*cfg=joint::params;
double future=cfg[3]*(.58*p(3)+.42*p(4));
double loss=cfg[4]*p(1)+cfg[5]*p(0)+12.*p(5)+cfg[6]*p(9);
double reward=32.0*p(6)+cfg[8]*p(7)-cfg[9]*p(8);
double estimate=reward-108.0*p(2)-loss-future-(46.0*p(10)+55*p(11)+7*(.58*p(3)+.42*p(4)));
double anchor=40.*clip(z[12],-5.,1.);
double value=0.25*anchor+0.75*estimate;
v=cfg[2]*prior+(1.-cfg[2])*value;
double shut=p(10);
double deficit=clip((45.-r.ball.full)/90.,0.,1.);
double danger=clip(toll[j]/12.,0.,1.);
double extra=54.*shut+danger*(5.+12.*deficit);
double base=v-toll[j]-joint::params[0]*reg[j];
scores[j]=base-extra;
if(base>bestBase){fallback=j;bestBase=base;}
if(scores[j]>scores[win])win=j;
if(r.intent!=Intent::Coast&&r.ball.full>=45.&&toll[j]<.001)outlet=true;
if(j+1==original){if(!outlet)
for(int k:{6,7,8,9}){
auto&a=top.shelf.slot[k];if(a.kicker<0)continue;
bool dup=false;for(int h=0;h<n;h++)if(Shortlist::same(menu[h],a))dup=true;
if(!dup)menu[n++]=a;
}
auto&wait=top.shelf.coast;
bool found=false;
for(int h=0;h<n;h++)if(menu[h].intent==Intent::Coast)found=true;
if(!found&&wait.kicker>=0&&(!outlet||(wait.slack>0.&&wait.ball.full>0.)))menu[n++]=wait;

}
}
if(!outlet){cold137=true;win=fallback;}
return menu[win];
}
inline bool matchesPlan(const Frame&s,const Memory&m){
if(!m.valid)
return false;
Ball b=m.expected;
if(m.flip!=s.flip){
b.y=8000-b.y;
b.vy=-b.vy;
}
return b.x==s.b.x&&b.vx==s.b.vx&&b.y==s.b.y&&b.vy==s.b.vy;
}
inline Catch targetFor(const Frame&s,const Path&path,const Route&r,const Memory&m){
if(r.intent==Intent::Pass||r.intent==Intent::Coast)
return{r.ball.who,r.ball.t,r.ball.q,0.};
if(r.intent==Intent::Shot)
return{r.kicker,r.ball.t,r.ball.q,0.};
int t=m.due-s.t;
if(m.receiver>=0&&t>0&&t<=H){
Ball b=s.b;
for(int i=0;i<t;++i)
if(ballStep(b))
return flight(s,path);
return{m.receiver,t,b.pos(),norm(b.pos()-path.center[m.receiver][t])-tab.radius[t]-500.};
}
return flight(s,path);
}
namespace kite{static bool selected=false;}
namespace turn {
// Let a fast return travel past the runner, then use the opposite side of the body.
inline double changeSide(const Frame&s,int u,Route&out){
    auto p=s.p[u];V b=s.b.pos();
    double best=-1.e6;
    for(int j=0;j<=12;j++){
        V a=j==12?V{}:roundedAccel(tab.dir[(j*128)/12]*40.);
        V x=p.p+p.v+a,w=b+V{double(s.b.vx),double(s.b.vy)}-x;
        double d=norm(w);
        if(d<4||d>497)continue;
        V q=x+w;
        if(d<450.){
            int n=int(d);
            q=q+V{double(int(w.x)*(451-n)/n),double(int(w.y)*(451-n)/n)};
            if(sq(q-x)>250000.)continue;
        }
        if(q.y<310||q.y>7690||q.x<4900||q.x>11350)continue;
        double y=std::abs(b.y-4000.)-std::abs(q.y-4000.);
        double gain=y+.34*(q.x-b.x);
        if(gain>best){
            best=gain;out.intent=Intent::Coast;out.kicker=u;out.contact=true;out.required=a;
            out.ball.who=u;out.ball.t=1;out.ball.q=q;out.ball.full=500.;
            out.next=s.b;ballStep(out.next);
        }
    }
    return best;
}
}
namespace protect216 {
struct Result {
    int own=0,bad=0,exclusive=0,free=0;
    double distance=0.,margin=0.,quality=0.;
};
inline V opponent(const Frame&f,int j,int who,int k,V q,V pr,int kind){
    auto&p=f.p[j];
    V a=f.acc[j-2];
    V v=q-p.p-p.v*tab.drift[k],r=pr-p.p-p.v;
    auto drive=[](V v){return unit(v)*40.;};
    if(kind==0)return a;
    if(kind==1)return drive(v);
    if(kind==2)return drive(r);
    if(kind==3)return V{};
    if(kind==4)return limited(a*1.4+unit(v)*14.,40.);
    if(kind==5)return limited((q*.70+V{12000.,4000.}*.30-p.p-p.v*tab.drift[k])*(1./tab.act[k]),40.);
    V slide=unit(V{-r.y,r.x})*(kind==6?23.:-23.);
    return limited(drive(r)+slide,40.);
}
inline Result forecast(const Frame&s,int w,int k,const Team&base,V desired,const Ball*track,V q){
    Result r;
    auto zero=arc::initial(s);
    double worst=1.;int times=0;
    for(int mode:{0,1,2,3,4,5,6,7}){
        Frame f=s;auto g=zero;int quality=0;double best=1e12,space=1e12;
        for(int step=1;step<=k;step++){
            int left=k-step+1;
            soccer::Action commands[4]{};
            V self=step==1?desired:roundedAccel(catchAccel(f,w,left,q,track[step]));
            auto&a=base.a[1-w];
            V other=step==1?V{double(a.ax),double(a.ay)}:roundedAccel(shadow(f,1-w,Catch{w,left,q,0.}));
            commands[w]={int(self.x),int(self.y)};
            commands[1-w]={int(other.x),int(other.y)};
            V expect=f.p[w].p+f.p[w].v+self;
            for(int j:{2,3}){
                V d=roundedAccel(opponent(f,j,w,left,q,expect,mode));
                commands[j]={-int(d.x),int(d.y)};
            }
            int goal=g.step(commands);
            if(goal>=0){quality=goal?-1:2;break;}
            f=arc::nextFrame(g,f);
            double foe=1.e6,own=1.e6;
            for(int j=2;j<4;j++)if(!g.cd[j])foe=std::min(foe,norm(f.p[j].p-f.b.pos()));
            for(int j=0;j<2;j++)if(!g.cd[j])own=std::min(own,norm(f.p[j].p-f.b.pos()));
            best=std::min(best,own);
            space=std::min(space,foe);
            if(foe<=500.){quality=-1;break;}
            if(own<=500.){quality=2;break;}
            if(step<k&&(f.b.x!=track[step].x||f.b.y!=track[step].y)){
                // A deflected ball may be regained. Never continue on the fictitious unbent path.
                quality=0;break;
            }
        }
        int weight=mode==0?4:mode==1||mode==2||mode==4?2:1;
        r.own+=weight*(quality>0);r.bad+=weight*(quality<0);r.exclusive+=quality>0;
        r.free+=weight;
        r.distance+=weight*std::clamp((500.-best)/210.,-1.,.12);
        r.margin+=weight*std::clamp((space-500.)/240.,-1.,1.);
        worst=std::min(worst,quality>0?1.:quality<0?-1.:0.);
        times+=1;
    }
    r.quality=(r.own-.25*r.bad+.047*r.distance+.017*r.margin)/r.free+.032*worst;
    return r;
}
inline bool protect(const Frame&s,int w,int k,Team&cmd,int policy,int*log=nullptr){
    int age=policy%10,strict=policy/10;
    if(k<=0||k>age||k>5||w<0||w>1||s.p[w].cd>k)return false;
    auto&a=cmd.a[w];auto&p=s.p[w];
    V reference{double(a.ax),double(a.ay)};
    Ball track[6];track[0]=s.b;
    for(int j=1;j<=k;j++){track[j]=track[j-1];if(ballStep(track[j]))return false;}
    V q=track[k].pos(),coast=p.p+p.v*tab.drift[k],landing=coast+reference*tab.act[k];
    V next=p.p+p.v+reference;
    bool close=false;
    for(int j=0;j<4;j++)if(j!=w){
        auto&r=s.p[j];
        V other=r.p+r.v;
        close|=sq(next-other)<650.*650.;
        if(k>1)close|=norm(landing-r.p-r.v*tab.drift[k])<637.+tab.radius[k];
    }
    if(!close&&norm(landing-q)<495.&&norm(next-track[1].pos())>=452.)return false;
    auto original=forecast(s,w,k,cmd,reference,track,q);
    if(log){log[0]=1;log[1]=original.own;log[2]=original.bad;log[3]=original.exclusive;}
    if(original.own==original.free)return false;
    if(strict==1&&original.own*2>original.free)return false;
    if(strict>=2&&original.own)return false;
    V candidates[96]{};int used=0;
    auto append=[&](V v){
        v=roundedAccel(limited(v,40.));
        if(sq(v-reference)<.001)return;
        for(int i=0;i<used;i++)if(sq(candidates[i]-v)<.001)return;
        candidates[used++]=v;
    };
    append(V{});append(q-coast);append(reference*.58);
    for(int j=0;j<32;j++){
        V d=tab.dir[j*4];append(d*40.);
        append((q+d*472.-coast)*(1./tab.act[k]));
        if(j%2==0)append(reference+d*14.);
    }
    V pick=reference;auto best=original;
    double z=original.quality+(strict==0?.115:.23);
    for(int j=0;j<used;j++){
        V v=candidates[j];auto a=forecast(s,w,k,cmd,v,track,q);
        if(a.own<=original.own||a.bad>original.bad)continue;
        double value=a.quality-.00072*norm(v-reference);
        if(value>z){z=value;pick=v;best=a;}
    }
    if(sq(pick-reference)<.5)return false;
    if(strict>=2&&best.own*2<best.free)return false;
    assign(a,pick);
    if(log){log[4]=best.own;log[5]=best.bad;log[6]=best.exclusive;log[7]=1;}
    return true;
}
}

// Both defenders can convert relative velocity into a new interception.
// Free motion ranks joint accelerations. Only a replay on Game can supply
// a witness. No recorded future or opposing instruction is an input.
namespace pair242{
struct Effort{
    int near=0,offers=0,tests=0,first=0,arrive=0,hits=0,active=0;
    int strength=0,mode=0,angle=-1,peak=0,blocked=0;
    double gap=20000.,direct=20000.;
};
struct Flight{
    V x,v;
};
inline V damp(V a){return {double(int(a.x)*9/10),double(int(a.y)*9/10)};}
inline V kick242(V q,V speed){
    // q is the post-move separation vector before simultaneous separation.
    long long x=q.x,y=q.y,r=x*x+y*y;
    if(r>=360000ll)return {};
    if(!r){x=-int(speed.x);y=-int(speed.y);r=x*x+y*y;if(!r)return {};}
    long long dot=x*int(speed.x)+y*int(speed.y);
    if(dot>=0)return {};
    return {double((3*dot*x)/(4*r)),double((3*dot*y)/(4*r))};
}
struct Compass{
    V exact[32],normal[32];
    Compass(){
        for(int i=0;i<32;i++){
            auto d=tab.dir[4*i];normal[i]=roundedAccel(d*40.);
            auto a=compactDef::rescue::drive({d.x*200.,d.y*200.});
            exact[i]={a.x,a.y};
        }
    }
};
inline V heading(int i,bool small){
    static const Compass c;
    return small?c.normal[i]:c.exact[i];
}
struct Pair{double cost;int key;};
inline int screen(const Frame&s,const Route&r,const arc::Track&b,int limit,int stage,int width,Pair*best,Effort&info,bool rounded){
    Flight path[2][32][15];
    V initial[]={roundedAccel(s.acc[0]),roundedAccel(s.acc[1])};
    int n=0;
    bool shot=r.intent==Intent::Shot;
    for(int d=0;d<2;d++)for(int a=0;a<width;a++){
        auto p=s.p[d+2];V dir=heading(a*32/width,rounded);
        for(int k=1;k<=limit;k++){
            V v=k==1&&stage?initial[d]:dir;
            p.v=p.v+v;p.p=p.p+p.v;
            path[d][a][k]={p.p,p.v};p.v=damp(p.v);
        }
    }
    for(int i=0;i<width;i++)for(int j=0;j<width;j++)for(int h=info.near;h<=limit;h++){
        auto&a=path[0][i][h];auto&c=path[1][j][h];V span=c.x-a.x;
        double dd=sq(span);
        if(dd>=360000.)continue;
        V impulse=kick242(span,c.v-a.v);
        if(sq(impulse)<1.)break;
        int dist=std::max(1,int(std::sqrt(dd)));
        V split{double((601-dist)*int(span.x)/(2*dist)),double((601-dist)*int(span.y)/(2*dist))};
        double top=1.e7;
        for(int d=0;d<2;d++){
            auto z=d?c:a;
            V p=z.x+split*(d?1.:-1.);
            V v=damp(z.v+impulse*(d?-1.:1.));
            for(int u=h;u<=b.end;u++){
                int left=u-h;
                V origin=p+v*tab.drift[left];
                double reach=41.*tab.act[left]+1.274*(tab.act[left]-tab.drift[left]);
                double radius=s.p[2+d].cd>u||(shot&&u==b.end)?449.:500.;
                double margin=norm(b.q[u]-origin)-radius-reach;
                if(sq(b.pre[u]-b.q[u])>1.)margin=std::min(margin,norm(b.pre[u]-origin)-449.-reach);
                top=std::min(top,margin);
            }
        }
        info.gap=std::min(info.gap,top);
        if(top<=30.)best[n++]={top+1.5*h,i*32/width+32*(j*32/width)};
        break;
    }
    info.offers+=n;
    return n;
}
inline bool challenge(const Frame&s,const Route&r,const Motion&m,const arc::Track&b,Effort&info,int stage,int key,int limit,bool softer){
    auto g=arc::initial(s);Frame f=s;bool shot=r.intent==Intent::Shot;
    V pair[2]={heading(key%32,softer),heading(key/32,softer)};
    int collision=0,impact=0;++info.tests;
    for(int h=0;h<std::min(b.end+1,s.left);h++){
        soccer::Action a[4]{};
        if(!h){
            for(int j=0;j<2;j++){
                auto x=m.team.a[j];a[j]={x.ax,x.ay,x.kx,x.ky};
            }
        }else if(!shot){
            int w=r.ball.who,t=std::max(1,b.end-h);
            Ball next=f.b;ballStep(next);
            V go=roundedAccel(secureCatch(f,w,t,b.q[b.end],next));
            V run=r.run&&h<std::min(10,b.end)&&sq(f.p[1-w].p-f.b.pos())>=1050.*1050.?
                 joint::acceleration(r.run,h,std::min(10,b.end),r.dir):roundedAccel(shadow(f,1-w,Catch{w,t,b.q[b.end],0.}));
            a[w]={int(go.x),int(go.y),0,0};a[1-w]={int(run.x),int(run.y),0,0};
        }
        V vel[2];
        for(int j=0;j<2;j++){
            V cmd=collision?roundedAccel(arc::raceTo(f,j+2,r.ball.who,h,b,shot?-32:-35,shot)):
                 (stage&&!h?roundedAccel(f.acc[j]):pair[j]);
            vel[j]=f.p[j+2].v+cmd;a[j+2]={-int(cmd.x),int(cmd.y),0,0};
        }
        if(!collision){
            V relative=vel[1]-vel[0];
            auto bump=kick242(f.p[3].p-f.p[2].p+relative,relative);
            if(sq(bump)>=1.){collision=h+1;impact=int(norm(bump));}
            if(!collision&&h+1>=limit)return false;
        }
        // Evaluate the alternate path.
        int score=g.step(a);
        if(score>=0)return false;
        f=arc::nextFrame(g,f);
        bool other=available(f.p[2],f.b)||available(f.p[3],f.b);
        bool ours=available(f.p[0],f.b)||available(f.p[1],f.b);
        if(other||ours){
            if(!collision||!other||ours)return false;
            if(!info.hits){info.first=collision;info.arrive=h+1;info.strength=impact;info.angle=key;info.mode=stage;}
            info.peak=std::max(info.peak,impact);
            ++info.hits;
            return true;
        }
    }
    return false;
}
inline Effort look(const Frame&s,const Route&r,const Motion&m,int stage,int width,int cap,int depth,bool softer=false){
    Effort z;
    if(r.ball.t<2||r.ball.t>32||r.ball.t>s.left||!r.kicks())return z;
    arc::Track b(s,r);int limit=std::min({b.end,14,depth});
    for(int h=1;h<=limit;h++){
        auto&p=s.p[2];auto&q=s.p[3];
        if(norm(p.p-q.p+(p.v-q.v)*tab.drift[h])<=601.+82.*tab.act[h]+2.55*(tab.act[h]-tab.drift[h])){
            z.near=h;break;
        }
    }
    if(!z.near)return z;
    for(int h=1;h<=b.end;h++)for(int j=2;j<4;j++){
        auto&p=s.p[j];
        double radius=(p.cd>h||(h==b.end&&r.intent==Intent::Shot))?449.:500.;
        z.direct=std::min(z.direct,norm(b.q[h]-p.p-p.v*tab.drift[h])-radius-tab.radius[h]);
    }
    Pair offers[1024];
    int n=screen(s,r,b,limit,stage,width,offers,z,softer);
    int count=std::min(cap,n);
    std::partial_sort(offers,offers+count,offers+n,[](Pair a,Pair b){
        return a.cost<b.cost||(a.cost==b.cost&&a.key<b.key);
    });
    for(int j=0;j<count;j++){
        bool done=challenge(s,r,m,b,z,stage,offers[j].key,limit,softer);
        if(done&&z.hits>=3)break;
    }
    return z;
}
}

namespace unified {
static constexpr int D=320,N=64;
inline bool solo(const Frame&s){
    int i=available(s.p[0],s.b)?1:0;auto p=s.p[i].p;
    return s.b.x>=5200&&s.b.x<=10200&&norm(p-s.b.pos())>=2700.&&
        std::min(norm(s.p[2].p-p),norm(s.p[3].p-p))<=1450.;
}
static int phaseEnd=440;
inline bool business(const Frame&s){
    return s.scoreDiff>=-1&&s.scoreDiff<=0&&s.left<=phaseEnd;
}
struct Pick{Route r;int kind,phase,run,wind;};
struct Act {
    Pick plan;
    Motion action;
    SupportRun follow;
    int receiver,due;
    
    int tap=-1, style=0, proof=0, source=0, meet=0;bool pairCut=false;
    kite::Status phase{};
    float f[D]{};
    bool same(const Act&u)const{
        for(int i=0;i<2;i++){
            auto&a=action.team.a[i];auto&b=u.action.team.a[i];
            if(a.ax!=b.ax||a.ay!=b.ay||a.kx!=b.kx||a.ky!=b.ky)return false;
        }
        if(meet!=u.meet||tap!=u.tap||plan.wind!=u.plan.wind||plan.phase!=u.plan.phase||plan.run!=u.plan.run||receiver!=u.receiver||due!=u.due||
           plan.r.kicks()!=u.plan.r.kicks())return false;
        auto&a=follow;auto&b=u.follow;
        if(a.actor!=b.actor||a.count!=b.count||a.pinned!=b.pinned||a.span[0]!=b.span[0]||a.span[1]!=b.span[1]||a.mode!=b.mode)return false;
        if(a.mode&&(a.at!=b.at||a.until!=b.until||a.dx!=b.dx||a.dy!=b.dy||a.turn!=b.turn))return false;
        auto&c=action.next;auto&d=u.action.next;
        return c.x==d.x&&c.y==d.y&&c.vx==d.vx&&c.vy==d.vy;
    }
};
inline void describe(const Frame&s,Act&v,const Memory&mem,bool quick){
    auto&a=v.plan.r;auto&b=a.ball;auto q=b.q;auto&m=v.action;int u=a.kicker,h=0;
    auto w=[&](double d){v.f[h++]=float(clip(d,-5.,5.));};
    w(s.left/60.);w(s.scoreDiff);w((s.b.x-6000.)/3000.);w((s.b.y-4000.)/2800.);
    w(s.b.vx/800.);w(s.b.vy/800.);w(s.age/80.);w(mem.exchanges/8.);w(s.adaptive);
    w(mem.control.phase==2);w(mem.control.phase==3);w(mem.control.opp.q(.1,18)/24.);w(mem.control.opp.q(.25,24)/32.);
    w(mem.control.own.q(.25,26)/32.);w(s.left<=29);w(s.left<=60);w(cold137);
    int g=norm(s.p[2].p-V{12000.,4000.})<norm(s.p[3].p-V{12000.,4000.})?2:3;
    for(int i:{u,1-u,g,5-g}){
        auto&p=s.p[i];w((p.p.x-s.b.x)/3500.);w((p.p.y-s.b.y)/2500.);w(p.v.x/300.);w(p.v.y/300.);w(p.cd/6.);
        w((norm(p.p-q)-500.)/1800.);
        w(((q.x-p.p.x)*p.v.x+(q.y-p.p.y)*p.v.y)/850000.);
    }
    for(int i:{g,5-g}){w(s.press[i-2]);w(s.acc[i-2].x/40.);w(s.acc[i-2].y/40.);}
    w(mem.control.phase==1);w(v.plan.phase==1);w(0.);
    w(0.);
    w(0.);w(0.);
    w(v.tap>=s.t);w(mem.control.opp.n>0);w(mem.control.own.n>0);
    w(std::min(mem.control.own.n,8)/8.);w(std::min(mem.control.opp.n,8)/8.);
    w(std::log1p(s.left/60.));w(s.left>440);w(s.left>100);w(solo(s));
    w(v.plan.phase==2);w(v.plan.wind);w(v.plan.run==2);w(a.intent==Intent::Shot);w(!a.kicks());w(b.who!=u);w(a.contact);
    w(a.banks);w(b.t/10.);w(b.full/450.);w(b.lag/500.);w(a.slack/350.);w(a.gap/600.);w(a.own/450.);
    w((q.x-6000.)/3000.);w((q.y-4000.)/2800.);w(std::abs(q.y-4000.)/2500.);
    w((q.x-s.b.x)/2500.);w((q.y-s.b.y)/2500.);w(m.goal);w(m.next.x!=a.next.x||m.next.y!=a.next.y);
    w(b.k.x/800.);w(b.k.y/800.);w(std::hypot(b.k.x,b.k.y)/800.);
    for(int i:{u,1-u}){w(m.team.a[i].ax/40.);w(m.team.a[i].ay/40.);}
    int rem=s.left-b.t;
    double flight=norm(V{12000.-q.x,std::max(0.,std::abs(q.y-4000.)-950.)})/760.;
    w(rem/32.);w((rem-8.)/12.);w((rem-flight)/16.);w((rem-flight-8.)/12.);w(rem<=8);w((q.x-s.b.x)/(450.*b.t));
    w(closing::flight.possible(q,rem));w(std::max(0.,std::abs(q.y-4000.)-2000.)/1200.);
    w((s.left-29.)/12.);w((rem-29.)/16.);
    if(h!=104)std::abort();
    v.f[6]=float(std::log1p(s.age/60.));v.f[7]=float(std::log1p(mem.exchanges/6.));
    if(quick)return;
    double ra=exits::edge(b.q.y),rb=exits::edge(s.p[1-b.who].p.y);
    v.f[190]=a.intent==Intent::Shot?0.f:std::min(5.,ra*ra+.35*rb*rb);
    h=191;
    if(h!=191)std::abort();
}
// Use the actual movement after joint::commit, not the pre-commit acceleration.
inline void extend(const Frame&s,Act&v,const Memory&mem){
    auto&r=v.plan.r;auto&b=r.ball;auto x=v.f;
    x[6]=float(std::log1p(s.age/60.));x[7]=float(std::log1p(mem.exchanges/6.));
    x[191]=float(std::min(1.,s.age/400.));
    int h=192;
    auto put=[&](double a){x[h++]=float(clip(a,-5.,5.));};
    auto&follow=v.follow;
    put(follow.mode!=0);put(follow.mode==3);put(std::min(24,follow.pinned)/12.);
    put(std::min(24,follow.span[1-r.kicker])/12.);
    put(std::min(s.age,800)/600.);put(std::min(mem.exchanges,110)/64.);
    put(mem.control.ours);put(mem.control.clean);
    put(mem.control.opp.n>0);put(mem.control.own.n>0);
    put(mem.control.opp.q(.50,30)/30.);put(mem.control.own.q(.50,30)/30.);
    put(1.*mem.exchanges/std::max(1,s.age)*8.);
    put((s.left-b.t-std::max(8,mem.control.opp.q(.1,17)))/15.);
    put(std::abs(s.p[r.kicker].p.y-4000.)/2500.);put(std::abs(s.p[1-r.kicker].p.y-4000.)/2500.);
    h=256;
    if(h!=256)std::abort();
}
static const Tensor<24,32> start54a(U"򖠁󓼂򷭻󙁕󡯢򾽏󎯫񲞾򿰊񫹰𹦣󰕇𔏙𣌯󎯕󮐽񶛼򓰆🏛󿦀􉏅𲈝󎫥򝺽𔿹󳳱󝌛󾋢򁏕󗚦񎘅򡚾񡱀󋺇򭫳󳇣𲯬𿇺񌨐񔎾񶚚񛱐𹧃󰌠󧏪󸓽񎮁򶤾񯍂𻺹񇵻󬌏񈏎򷔗񌛞񚜼𽸍􃬡񳲳󊎺󗎿򛆚񋪏󑌼񄭻񓮵򙽣󃰨𬏅򤐙񌺂𹈻𒦱󓱾񣉃󓎇󴎼􊵢񌕂񡔼󶭾񃮳󫮃󅧛󗎳𞛵񋴪󩌻򤞱򃳤󝸓󄤦􃎸󙫶񋆞󥰼򛸚󃱄򵼓󎕬󔎸󏪵񋂀󐀌𪉝򟄙􏼯󂔅𛃞󿘆􋁞𡨄􍄸󽃤𖹼񿯵􋐦􇼂񅝯𣋷󟼿򕹏𿈏𥋯򏇑򝯯𸊠󄭂񊵯񟷩𑋰򁜐􅸓񮔆𙼱󓫰𴹒񠗔󩺮򾋬𮉑񁐊󬇢򸇓􋨖񎶁𠟰򳃽󯧿񈇳󎱋𵃘𒠟򧄂󯾞󤤿󕿢񴩿􌮐񰄃󶺮𰰡􃆽򒏾񧻰񓧠󠂡򀗇󘯏𽛈𨶁𰓿𔴫󜿬𒭿󭋦􇁚󬣔𜳩󟔓𘆁򟛇󺿟𐈆󮿯򠿷󧽱񐘋󰾰򢇏􀿰􌚰񞸏񋪠򿋞󼐾󦻲􏘏󍳯񓷽󏾼񞿝󫾍𜗷󯺿񯴄󠷠󬿩󺼍𠌂󷂮󯣤🾎𿃒󧎠񨇲􊵯󒼏󽀊􈆺񀯪򡟯󷎯󠮩􌶃􎛁𹨻􌧚񌻐񐛠𭵢󰓩𪀩󞺾󎻑񚐦𙳂󯢫𦰸򫞿𘉱𡰣󚮰򮜕𔶾𮳝󵷞񀄕𛄞򝰊􎵑󎣧󑼟񑏵𙁎򎘋󬃡򼧭󒪌󻷱򾉠򡤂󗭛󝀠򶳽𬸮𴢘𨇢󕮈𥽿􊊁𺗪𠻏񵲲񱀰򿏮򠏱🛸􉟔󞃝󼀝󮸅􋂨𪦜𪠘𮿨𤂐񡆔􉠑񟢁𑠸𯐞𑫘񾶁򑜸𬴃󳻔򿸈𶿸𥋓􌻠򠥿򔀠򝜋󃠐􀣂󽁿򰣼􍳌򛔀󺳱󍼏𾼠񭫋󤁿񬠌򻺍񡇫󿹯󬢿𧄿񿇘󿉞󎤅􍀒񯣷􌼏𰤉󵈟󞷣𠄰򡠌􂲠򀓺󳻜󏫭󨁏𯼞􈁬򝃩􌂬򱆳󾷠򞻡󹂜򬄃𩼏񏯘􋺾񟀃𞾠𿧙􁺱񾼈𝻿🜊𡂱򡿐󻚜򼍌򇒑񲕫񐹭򁞲񀟱򡩕𬙑򧠤󇸎򓌏􆃣󩵓񊮣𚞣󂳨𨹕􏟼򝶁󓯗񈜍󐭷􅏍󰹌􉱍󸿡򂥔񦢰񂳋𱺀񱩢𺹽򿎁𑭃𞚹󍊐🣪󰵐򀫵𝻮򮐕󽉰򐉊󸾟𿼇𪂏􍋲𰭡󰤘􌊡𯈀");
static const Tensor<32,16> start54b(U"򬝘񛹔񼲣󵤁󗏥􂊌󎜛󣨾񯱮𣺎񕝋󤆫󻏭񯻊񍎼󥼾񞚊󋭰񭓻󯊇򦯠񅮦󍡊𡖾󈶊􋶶򖠃󞮰󹎳󏷓񋵤𩴼𼬣𓲤𻰣󂯴򦏀󏯎񋧬򎌻񝘌񓭤򡙣󕎑󯎳𡒥񌇦񁘼𬎎􃬡񠨃󘄑􏤿𱋑󜻠󟜚􆂟񸘎󬵑󔐇𜲮󀨙𢂐򀸝򻉙𰨥򑸻񒑂𧉂𖏯𗅛򋔓󛱰򍟘󬶾񠠍󱆐񹾬𚳌򟿏𖵞񞻿𵵰񁦊󉆽󮬒󜁽񮔋🇫󡛶􋇮􀠚󬼆𳿭򟺢󝃯𫫋𑯀􇄌󿛆󫬰񰿬𲈙򝔝󕺰򏟝󛸾󏨉󲆝򌟮􁸓򿻰󭀂񼻢𝴎򡐪򑅎𜧺򑄸𠽌𑅔𡨐󸮡򲞨𞰻󁬍񈄒󐠘􌺡򿿱𲀵񠠌􌹞󟳄􅶢𛀋񍯯򉿄𬆢󰰬􍃁񎓧􌄭󮈆󵬡򘄤򤟰񱆮󦄜򭸈󳹝񝟚𔂽񑤈򑰡򽷺🦒󉳓񄄢񢘘𶭻򢏃􂂫񟋕󰰐򲫷𳰡񯧏󺄞򳴖𡿐򮷱􇲲󊯩𥾬𡏨󹁐󱔘𧏑񡪴󶉜񽴔󲸽񍗹􎁏𱸌󐋿򐵕𛻧􄷸򶽢􁈈𱫌􁟇󵂭򏓟󾴰𱃦𩅌񚬓󨸀񋣐󐼛𠟺􍆓󯃤𝈒񭧓􇰭򎈑󢏁򱣒𦆁񿌒𕵂󰥄𙊑񑘈񈈯񞤍􇪿󌒁򅇔𡻭򽆝񼟕󕺃񑠬𢈰򷿉󚣅򲶁򑓈𧈨󾯪𘇞󐠐󎄟􎂱󰓴󬓢򬤀􍶀񱷃󟅽󯀋󁺫򾋎𑆞򒄃󌮑𬛍􈷿􎄀򴂂񝔓");
static const Tensor<16,8> start54c(U"񳃣񫸡󏇳󷲿򭯪򝪒󎧘򫆾󌤽񛸾𩧓󨻝󆯡𠴺񌟵򜈻򕰓񓱬􌈓󙙨񃏇󔌕񌲎󔌼􈩣𓱌񯀗􇽿򏟱򞒁𐄬󱔋􄮾򏗏󻻞񇽉󶊔𓌛𜀭򦇳􇺠򎛭𐅞񾇣󾵖𮙑􍀱󟬕󸇺𮃛𛷰񍧑󺈂󭻯󠵫󿿏󾀮񯻹󿕟󾛹󣍱𓑐󯲸󭮱񏚂􌷈󣷼񏖁𒴋󼣗􅈣񐀤𼍡􄝼򀴳󓅍񂌀");
inline int opening54(const Frame&s){
    float b=s.b.y-4000,f=s.p[2].p.y-4000,g=s.p[3].p.y-4000;
    if(b<f)b=-b,f=-f,g=-g;
    float y=(b-f)/600,z=(b-g)/600,t=s.left-20;
    float x[24]{b/600,f/600,g/600,t/6,float(s.scoreDiff),y,z,(g-f)/600,
        std::abs(b)/600,std::abs(f)/600,std::abs(g)/600,std::abs(z)};
    int n=12;
    for(float a:{-1000.f,1000.f}){
        float u=(.75f*b+.25f*a-f)/600,w=(b/3+a*2/3-g)/600;
        for(float q:{u,w,std::abs(u),std::abs(w)})x[n++]=q;
    }
    x[20]=b*g/360000;x[21]=f*g/360000;x[22]=t*y/6;x[23]=std::clamp(t+4,-2.f,2.f);
    alignas(32)float h[32],a[32/2],r[16];
    start54a.run<false>(x,h);
    for(float&q:h)q/=1.f+std::exp(-q);
    start54b.run<false>(h,a);
    for(float&q:a)q/=1.f+std::exp(-q);
    start54c.run<false>(a,r);
    static constexpr int arm[8]={0,8,9,14,18,24,26,36};
    int pick=0;
    for(int i=0;i<8;i++)if(r[i]>r[pick])pick=i;
    return arm[pick];
}


// One-action expansion. This code sees the very same pre-kick row in offline
// reconstruction and at play time. It never reads a stochastic seed or future tape.
inline int vertical(const float*x){
    for(int j:{3,5,18,25,32,39,20,27,34,41,47,50,81,84,88,91,93})if(x[j]!=0)return x[j]>0?1:-1;
    return 1;
}
// Forecast features computed for the projected receiver against two different
// defensive reactions. No teacher, rollout result or current winner enters here.
inline void landing258(const Frame&before,const Frame&leaf,int who,const Route&r,float*y){
    auto&p=leaf.p[who];auto&mate=leaf.p[1-who];
    V q=leaf.b.pos(),v{double(leaf.b.vx),double(leaf.b.vy)},radius=q-p.p;
    V towards=unit(V{12000.,4000.}-q);
    V old=unit(before.b.pos()-before.p[r.kicker].p);
    auto dot=[](V a,V b){return a.x*b.x+a.y*b.y;};
    auto to=[&](V a,V b){return dot(a,unit(b));};
    int n=0;
    auto put=[&](double f){y[n++]=float(clip(f,-3.,3.));};
    put(1);put(dot(old,unit(radius)));put(dot(unit(radius),towards));put(norm(radius)/500.);
    put(to(p.v,towards)/240.);put(to(v,towards)/650.);put(to(v-p.v,radius)/400.);
    put((norm(radius+v-p.v)-450.)/320.);
    put((norm(radius+towards*800.-p.v)-450.)/400.);
    put((norm(radius-towards*800.-p.v)-450.)/400.);
    put((q.x-8000.)/3600.);put(std::abs(q.y-4000.)/2800.);
    int close=sq(q-leaf.p[2].p)<sq(q-leaf.p[3].p)?2:3;
    for(int j:{close,5-close}){
        auto&d=leaf.p[j];
        put((norm(q-d.p)-500.)/1600.);
        put(to(d.v,q-d.p)/250.);
        put((norm(p.p+p.v*1.9-d.p-d.v*1.9)-600.)/1400.);
        put((norm(mate.p+mate.v*2.7-d.p-d.v*2.7)-600.)/1600.);
    }
    // Three approximate rays. Separate the shooter's own next contact
    // from the opponent's drift and reachable envelope at closest approach.
    for(double aim:{3180.,4000.,4820.}){
        V path=V{12000.,aim}-q;
        V dir=unit(path);int count=std::clamp(int(std::ceil(norm(path)/740.)),1,24);
        double bound=4000.,inertia=4000.;
        for(int j:{2,3}){
            auto&d=leaf.p[j];
            int t=std::clamp(int(.5+to(d.p-q,dir)/std::max(320.,760.-dot(d.v,dir))),1,count);
            V dst=q+dir*std::min(norm(path),760.*t);
            double margin=norm(dst-d.p-d.v*tab.drift[t])-(t==count||t<d.cd?450.:500.);
            inertia=std::min(inertia,margin);
            bound=std::min(bound,margin-tab.radius[t]);
        }
        put((norm(radius+dir*790.-p.v)-450.)/400.);
        put(bound/650.);put(inertia/850.);
    }
    auto&a=leaf.p[2];auto&b=leaf.p[3];
    put((norm(a.p-b.p)-600.)/1550.);
    put((norm(a.p+a.v*1.9-b.p-b.v*1.9)-600.)/1550.);
    put(to(a.v-b.v,b.p-a.p)/250.);
}


// Two forecast reactions. Analytic advected diffusion kernels are sampled on
// the receiver's moving ring. Ball tracer has its own drag and wall bounces.
// It measures the option of not kicking; a kick never inherits old ball speed.
struct Space360 {
    float f[12]{};
};
static Space360 lake360[N][3];
static float water360[N][64];
inline double rim360(V v){
    double x=6000.-std::abs(v.x-6000.),y=4000.-std::abs(v.y-4000.);
    return std::min({x-300.,y-300.,(x+y-1424.)*.70710678});
}
inline Space360 scan360(const Frame&s,int u,bool fluid){
    Space360 z;auto p=s.p[u];V q=s.b.pos();auto&y=z.f;
    y[0]=1.f;y[1]=float(norm(p.v)/300.);
    y[2]=float(clip(rim360(p.p)/1800.,0.,1.));
    y[3]=float(clip((std::min(norm(s.p[2].p-p.p),norm(s.p[3].p-p.p))-600.)/1600.,0.,1.));
    for(int n:{6,10}){
        int h=n/2;double d=tab.drift[n],r=tab.radius[n];
        V c=p.p+p.v*d,e[2],m[2];
        for(int i=0;i<2;i++){
            auto&a=s.p[i+2];e[i]=a.p+a.v*d;m[i]=a.p+a.v*tab.drift[h];
        }
        double b[16],best=0,sum=0,sweep=0;
        for(int i=0;i<16;i++){
            V dir=tab.dir[i*8],v=c+dir*(r*.86),ball=v+dir*315.;
            V half=q+(ball-q)*(.5+.0039*n);
            double end=std::min(norm(e[0]-ball),norm(e[1]-ball))-r-500.;
            double gap=std::min(norm(m[0]-half),norm(m[1]-half))-tab.radius[h]-500.;
            b[i]=clip((rim360(v)+120.)/520.,0.,1.)*clip((std::min(end,gap)+150.)/650.,0.,1.);
            best=std::max(best,b[i]);sum+=b[i];
        }
        for(int i=0;i<16;i++)sweep=std::max(sweep,std::min({b[i],b[(i+1)%16],b[(i+2)%16]}));
        int j=n==6?4:6;y[j]=.72*sum/16.+.28*best;y[j+1]=sweep;
    }
    if(!fluid)return z;
    // Transport each density with its own velocity; variance growth models
    // uncertainty from acceleration. Integrate overlap along the ball path.
    Ball ball=s.b;double open=0,feed=0,unsafe=0,keep=0;
    for(int i=1;i<=8;i++){
        if(ballStep(ball))break;
        if(i%2)continue;
        V c[4];for(int j=0;j<4;j++)c[j]=catchPoint(s.p[j].p+s.p[j].v*tab.drift[i],1);
        double variance=360.*360.+2.*16000.*i+.36*sq(V{tab.radius[i],0.});
        auto rho=[&](V a,V b){double r=.5*sq(a-b)/variance;return r>10.?0.:std::exp(-r);};
        auto pressure=[&](V a){return 1.-(1.-rho(a,c[2]))*(1.-rho(a,c[3]));};
        V b=ball.pos();
        double opp=pressure(b),own=rho(b,c[u]),other=rho(b,c[1-u]);
        keep+=own*(1.-opp);unsafe+=opp*(1.-own);
        // Sample pressure normal to and along the moving front of control.
        // A point near the free rolling ball counts even during kick cooldown.
        for(int j=0;j<8;j++){
            V v=c[u]+tab.dir[j*16]*(380.+tab.radius[i]*.75);
            double alive=clip((rim360(v)+140.)/420.,0.,1.)*(1.-pressure(v));
            open+=alive/8.;feed+=alive*rho(b,v)/8.;
        }
        feed+=.35*other*(1.-opp);
    }
    y[8]=open*.25;y[9]=feed*.25;y[10]=keep*.25;y[11]=unsafe*.25;
    return z;
}
inline float potential360(const Space360&a){
    auto y=a.f;return .375f*(y[4]+y[6])+.125f*(y[5]+y[7]);
}
inline void join360(const float*x,int real,const Space360*r,const float*b,float*z){
    // All variables are available before making this choice.
    auto&p=r[0];auto&a=r[1];auto&c=r[2];
    auto mix=[&](int i){return .5f*(a.f[i]+c.f[i]);};
    z[0]=real/200.f;z[1]=x[1];z[2]=x[0]*.25f;z[3]=x[2];z[4]=std::abs(x[3]);
    z[5]=x[6];z[6]=x[7];z[7]=x[11];z[8]=x[12];z[9]=x[65];
    z[10]=x[70];z[11]=x[71];z[12]=x[72];z[13]=x[73];z[14]=x[74];z[15]=x[75];
    z[16]=x[76];z[17]=x[77];z[18]=x[78];z[19]=x[79];z[20]=x[80];z[21]=std::abs(x[81]);
    z[22]=x[83];z[23]=std::abs(x[84]);z[24]=x[89];z[25]=b[31];z[26]=mix(0);
    z[27]=b[1]+b[33];z[28]=b[2]+b[34];z[29]=std::min(b[4],b[36]);z[30]=std::max(b[5],b[37]);z[31]=x[190];
    for(int i=1;i<=7;i++){
        z[31+i]=p.f[i];z[38+i]=mix(i);
    }
    float low=std::min(potential360(a),potential360(c)),hi=std::max(potential360(a),potential360(c));
    z[46]=low;z[47]=hi;
    for(int i=0;i<4;i++){
        z[48+i]=p.f[i+8];z[52+i]=mix(i+8);z[56+i]=std::abs(a.f[8+i]-c.f[8+i]);
    }
    z[60]=float(std::hypot(x[4],x[5]));z[61]=x[4]*x[19]+x[5]*x[20];
    z[62]=x[87]*x[19]+x[88]*x[20];z[63]=x[87]*x[4]+x[88]*x[5];
}

inline void horizons(const float*x,float*out,bool soft,Space360*field){
    std::fill_n(out,128,0.f);out[31]=soft;
    if(x[69]>.5f||x[0]*60<2.f)return;
    Frame s{};Route r{};Motion m{};
    int sy=vertical(x);
    auto read=[&](int i,double scale){return int(std::round(x[i]*scale));};
    s.left=std::clamp(read(0,60.),1,300);s.t=1200-s.left;
    s.age=int(std::round(std::expm1(x[6])*60));s.exchanges=int(std::round(std::expm1(x[7])*6));
    s.scoreDiff=read(1,1.);s.adaptive=x[8];
    s.b={6000+read(2,3000),4000+read(3,2800*sy),read(4,800),read(5,800*sy)};
    for(int j=0;j<4;++j){
        int i=17+7*j;
        s.p[j]={{double(s.b.x+read(i,3500)),double(s.b.y+read(i+1,2500*sy))},
            {double(read(i+2,300)),double(read(i+3,300*sy))},read(i+4,6)};
        if(j>=2){int k=45+(j-2)*3;s.press[j-2]=x[k];s.acc[j-2]={x[k+1]*40.,x[k+2]*40.*sy};}
    }
    if(!available(s.p[0],s.b))return;
    if(field)field[0]=scan360(s,0,false);
    r.soft=soft;r.kicker=0;r.intent=x[70]>.5f?Intent::Coast:Intent::Pass;
    r.ball.who=x[71]>.5f;r.contact=x[72]>.5f;r.banks=read(73,1);r.ball.t=std::clamp(read(74,10),1,30);
    r.ball.full=x[75]*450;r.ball.lag=x[76]*500;r.slack=x[77]*350;r.gap=x[78]*600;r.own=x[79]*450;
    r.ball.q={6000.+read(80,3000),4000.+read(81,2800*sy)};
    r.ball.k={read(87,800),read(88,800*sy)};
    for(int i=0;i<2;i++){
        auto&a=m.team.a[i];
        a.ax=read(90+2*i,40);a.ay=read(91+2*i,40*sy);
        if(!i){a.kx=r.ball.k.x;a.ky=r.ball.k.y;}
    }
    r.required={double(m.team.a[0].ax),double(m.team.a[0].ay)};
    r.run=x[276]>.5f?1:x[277]>.5f?2:x[278]>.5f?3:0;
    if(r.run){
        auto&q=m.team.a[1-r.ball.who];
        r.dir=unit(V{double(q.ax),double(q.ay)})*(r.run==1?-1.:1.);
    }
    r.next=m.next=previewBall(s,m.team,m.goal);
    arc::Track route(s,r);
    bool old=kite::orbit,live=finale::live;
    int prev=kite::runAt;
    auto data=out;
    for(int style:{0,-11}){
        float*y=data;data+=32;
        auto put=[&](double a){*y++=float(clip(a,-3.5,3.5));};
        int budget=48;kite::orbit=x[67]>.5f;kite::runAt=-100;finale::live=false;
        Frame leaf{};
        auto a=arc::straight(s,r,m,route,style,budget,&leaf,true);
        bool ok=a.actor>=0&&a.actor<2&&!a.goal&&!a.ready&&leaf.left>=1;
        put(ok);put(a.ready);put(a.deflected);put(a.goal);
        put(a.room/400.);put((a.steps-route.end)/4.);put(a.miss/270.);put(a.actor==r.ball.who);
        if(!ok)continue;
        int u=a.actor;
        if(field)field[1+(style!=0)]=scan360(leaf,u,false);
        landing258(s,leaf,u,r,out+(style==0?64:96));
        kite::orbit=false;
        y+=8;
        auto mate=leaf.p[1-u];int j=norm(mate.p-leaf.p[2].p)<norm(mate.p-leaf.p[3].p)?2:3;
        auto diff=mate.p-leaf.p[j].p,dv=mate.v-leaf.p[j].v;
        put(norm(diff)/1100.);put(norm(diff+dv*2.7)/1400.);
        put((dv.x*diff.x+dv.y*diff.y)/195000.);
        put(sq(leaf.b.pos()-mate.p)/10000000.);
        auto recv=leaf.p[u];auto next=leaf.b.pos()+V{double(leaf.b.vx),double(leaf.b.vy)};
        put(norm(next-recv.p-recv.v)/550.);
        put((norm(leaf.b.pos()-V{12000.,4000.})-norm(next-V{12000.,4000.}))/500.);
    }
    kite::runAt=prev;kite::orbit=old;finale::live=live;
}

// Geometry and time are both defined from observed features. The first 64 signals
// are computable before either runner commits. All 128 are invariant to a Y reflection.
struct LinkVec {
    float x,y;
    LinkVec operator+(LinkVec a)const{return {x+a.x,y+a.y};}
    LinkVec operator-(LinkVec a)const{return {x-a.x,y-a.y};}
    LinkVec operator*(float z)const{return {z*x,z*y};}
    float dot(LinkVec v)const{return x*v.x+y*v.y;}
    float length()const{return std::sqrt(x*x+y*y);}
    float project(LinkVec a)const{return dot(a)/std::max(1.f,a.length());}
};
inline void relation(const float*x,float*out){
    int h=0;
    auto put=[&](float q){out[h++]=std::clamp(q,-3.5f,3.5f);};
    int receiver=x[71]>.5f,other=1-receiver;
    int t=std::clamp(int(std::round(x[74]*10.f)),1,30);
    float drift=0.f,radius=0.f,power=1.f;
    for(int i=0;i<t;i++){drift+=power;radius+=drift;power*=.9f;}
    LinkVec b{x[2]*3000+6000,x[3]*2800},q{x[80]*3000+6000,x[81]*2800};
    LinkVec ball{x[4]*800,x[5]*800},k{x[87]*800,x[88]*800};
    LinkVec gate{12000,0},delta=q-b,aim=gate-q;
    LinkVec v[4],src[4],end[4];
    for(int i=0;i<4;i++){
        auto a=x+17+7*i;src[i]=b+LinkVec{a[0]*3500,a[1]*2500};v[i]={a[2]*300,a[3]*300};
        end[i]=src[i]+v[i]*drift;
    }
    // Raw path, residual velocity and displacement relative to both defenders.
    put((delta.length()-k.length()*t)/1800.f);put(k.project(aim)/800);
    put(k.project(delta)/800);put(ball.project(aim)/800);put(ball.project(k)/800);
    put((q.x-end[receiver].x)/900);put((aim.length()-4800)/2400);put((std::abs(q.y)-std::abs(b.y))/1500);
    for(int i:{receiver,other,2,3}){
        auto pos=end[i];LinkVec r=q-pos,m=end[receiver]-pos;
        put((r.length()-500-40*radius)/950);put((m.length()-600-40*radius)/1200);
        put(v[i].project(aim)/240);put(v[i].project(r)/240);put(v[i].project(delta)/240);
        put((pos.x-q.x)/1900);put(std::abs(pos.y)/2200);
        put((r.length()-(q-src[i]).length())/1100);
    }
    for(int j:{2,3}){
        float gap=(src[other]-src[j]).length(),after=(end[other]-end[j]).length();
        LinkVec a=end[j]-q;
        auto cross=a-aim*std::clamp(a.dot(aim)/std::max(1.f,aim.dot(aim)),0.f,1.f);
        put((gap-650)/1300);put((after-gap)/1300);put((after-40*radius-650)/1250);
        put((v[other]-v[j]).project(src[other]-src[j])/220);
        put((cross.length()-40*radius-500)/1200);
        put((a.length()-(gate-end[j]).length())/2600);
    }
    // Local arrival time relative to geometry and the two measured response clocks.
    float now=std::round(x[0]*60),left=now-t;
    float dx=std::max(0.f,12001-q.x),dy=std::max(0.f,std::abs(q.y)-1000);
    float trip=std::sqrt(dx*dx+dy*dy)/800,room=left-trip;
    float low=x[11]*24,quart=x[12]*32;
    put((room-8)/4);put((room-low)/6);put((room-quart)/8);put((left-x[13]*32)/10);
    put((low-12)/10);put((quart-low)/6);put((room-18)/18);
    put((t-trip)/10);put((40*radius-delta.length())/1000);
    put(std::min(x[75],x[77]));put(x[75]-x[76]);put((now-60)/45);
    if(h!=64)std::abort();
}
inline bool omit(int j){return (j>=52&&j<55)||j==57||(j>=66&&j<69)||j==85||j==86||(j>=90&&j<94);}
static const Tensor<155,32> piece235_0(U"򳤙􋷐󧉋󩇖󀮼𽫞󍧂򀂽񥖞𫴚󏨳󫗃𫏨񀝝񍼵􃬼򇽇􋵩񾾛󦅢𧏗񲼊󍁹𳆾𡲺󻷪򖧋󡔆񥏝񽱒󎠖񆖽󜏉󫵸󎈛󨰁񄯖􍄬񍞿񷬼󠘟󻴺񉳻󯲩𔯕򒜑󍛠񼮽󗶖󛶗򭅓󽍣򘎲򁮽񋯫󉰻􂟖򃭻󔢳󄐻򟎴󍍰񋭈򎜻􈔘𓬿򐜳󂍡򜎴񇂕񋑻󏬻󪠘󃬉􃝳󖭈𛏌󽦍񌵁􈐻󝻘򃲤󆪣󆞲񗏌񁚤񋂏򲴻񔒘𓬃󱜃󇩇򣏁󩛊񋭪𩐻󹞥󣯪򶤳󌷰􉎰񐥕񋻽󠬼󷂁󜍚󯇰􁇭𑁏𮨅􊁍񰷵􁀰򢷰𠄪򐢫𯳃񑔾򑄎󸄓𜖱񀦁𒿞𨄗󜟰󰠆𦟻񈅿𷃰󬘉󹺡򀔋󩠑󿔆􇀽񟫽𐈡񻳭􏏜󲞱𒃟񰏽𕿿򿛼𓀟򰠂􏁏􀀀􏿯刞𘂀🿸􅂯󿛁𥊏񒘇􃼁𞳵🾐󠄜𐺟􏳼􍃜򂓶𖊀𒔇𒿐񀃼􊁠򿫭􅃟󰀈𐀐📿􊀠𱀓􏿰🻫𛿰򿗴􈏯󿋸𓷟𠈘􈽏򰷾𪿯򠀂𱃿񰈈􃇏󰄋󹽀񄟷󾂐񏯪󿀐𠗺𔿱򀌁𒃡񰻯􎁿򁤅𓆮𡠉񀼀򼈄𐁌񀋼𢀐򐀚𑼠𐼰􀄏󠘥󮋠񁄁󽽾򠛲𘉮𑴛󶻏刉𐇯󍴁𴴍󰈇􂩾񏘏𘿱񋴜􁻟񠋛𴅡򿛵􊻐񜼀𓀂󑣸𲿮󠀨󸃒󟰣𔄾􎇑􌾱򁗵𘆠񰛸󷀮񁇱𠽣񏸏𬹀𐼌􉁎򿤈𗵏򎻹𘀿򿯿𜿟񰌂𡼎򯣮􎼁񠌌𛿱򁫛񃂮񯰕𥾑򟠘􈃰񿬯􋺀󂑤󡉯􀠟𰼞󰻼󴄒𑏫􊈐񏀉􅾟𿯾􏶠𞻼􍻟󞰂𖬮󮏹𧆿𯌣𞁁秫􆼲󿗷𚻐𿘀🁀𒰘𦂯񿫢񅁳򂗡𞶰񃜭􍯾󐳶𢇟󾜃􅁯󀇍􍉝񀰉󕼀󰠤󜾮򯜒𣆟󰯶􏁰𿴃🿯򿤁𓾮񁤐𐿰󱗃𔾯򰃼𜁯񱀄𒾟𿠅􏀠񰃹刟􀜐𘿿􏸀𘼠񏌢󶸢󡄅𡀎򞷘􁁐񠤍𒀏򾨀𐻾򎴄𔽮𐄁󬃯򰌍􊂐𠋭𕿐𯸈𐁀🰁𐿿􏃾􌀀񐨅􂀀𰛻􋿟􏠀􎾯􏣾􋁐𠏾􏀐񠃼􆾠򰄄􇾯򰋻𜈀󎳹􃶠𰋖𔆐􎤄􉀠𰄋𑁏󐔐􏄰𯘔􎹭򞷟𫿐񎗽􆁿𰯺𮿲򏼂􋿐񏴎𳇯󰃾𳃀񿗖􆁯񾓄𵿁񿇿󣼀񿧻􎄠𾟽󿹱񱃼􄺝򝛫􋁀🧻􉀏򿿶𗿐𐄎􎀰𐬀𙀏򠄀􂿰𠌅𚾐𐧟𗮠𾴟𔼫򬜉𔧀񐸀􌿿򯴔񡳤񐋏󫊞󠇕􌾿򿜏􏽟􀓱􌿀𯴁􎀏􏼁𐀐􀬆𑿿񠯻􏁍񠃴𐂾򁧵󩉍򞷳𻁿򰈐􌽟􀤤󗁟󟻨󾷯󟐑𚽣򎠅󥿏𿬉􂀿󀠔􏿐𐷿􎎾􍰄􊀏񐴑𐁠򐗝􋼢񿳏􅸐񿏻𔽐𐏽􋀰󳋘񳁯񯈐󵿡󐓸󫃁򲣦􀷿򱕋􂶠񠨁󜁯󏴂🇐򰋼񩿁񰢾𔿐𠫾𒽿򠀆􉿿󯘃𐀏󠈀􎾿󡀅􏿯򿛽𒾟򱋲𙵯񁓿𠾯𲴏􇿰🴊𒿰򿧵𓿰񀴊􏉯񀘄𓿠񰋻𔀀𩐊𔿀򯷿𐿰𐄀􎽐򿓾𐿑𿔃􏸞𽏷𮺠􍰐𬫠󬠛􊅿򞏘󢼝򏧸􎿮􀿞󢵴񏰚􌂀񑻍𓺿򏸬𒃠򮴃𒁠򯻶𖅞񯸃𵃱󀧻􌂠򡜆𩹰򿯻𗇯𢤂􎀏󠔊𐁭󏛳𛄰󏫥􉂎񿧞􁃏󰴉𢄏􀛸􆼀񏼏𒽀🳠𶷟󾜐󯀟󁀆𕂏󐋹􍁏󏈆𓿀򠇾𐾐𰐁𐄰󏘁􎿀􀧿􉱟𱄎𙇟􏋸𣲿󿣑􏺿󿬃􍿑𰐟󴁀󳐕𙿝򠜁𐁠𰣱􏿯񾿹􏿀𐀀􋀐𐇿𡿯󀀀𔽠񯬇󄌁񠌫𪅬󯂊󻶑󎟵𱿑򞻎󼵳򴍰𔦸󎲱􋔰򠤆𯁏􍀃𝿭󠄂𘂏𐀠􎄯󁓵𓾟񐃼𚅀񠧫􈀢🗿𻽡􂒱𝁑򰋻𒁐𡯿󻿁󓻾􍿰𳨌􂵀񲈋󥁎񀨔󋉰􀐺𐹰𑛽𔀏􊯻􎿍񿡐󿀡񭣺𗽏󰋰􎂝򾄨𘿠𿠁𤀀񯳳󭻼刟𛿌򿯶􎁐񏯼𐁀🼆􍀟󰃾𒀏򀄁𐽠󿧷𒿟򏇷􍿿򁘍󢈮󾯷𜱰󠻴𠽰𰀯𓷠𢾿􅽐𠀆󡱰񁌊𝅘𝅥𝅰𐃭𴃠𢔉􁁱񿼁𐿠𐳿󬍑򰃼󸁮􀼃𛁯􏣻𖀿򏼆𛁯󯤇􎿠𐤁􍿠񀯲􉀰񏧲􊿰󞨐󸁮򑛍𲷠򿪸􈓯󠈂󿿟񠔄􂌯𿫬𝁭󐠞𒇎󒘛𣳑󝈼𜆰𾨂𭀭񐔃𒂓񞓕𗼑򞷧𐉠򱓦𯈂𜬞󥏐󑫼󻀡򀃔𖁟󟼺󵴰񏘝󳻰𒗁􁅯𒐨𡅃񒈂𩃀𯰋𖅟򰷭􋲰𮷿􇅰񠇦𒵠󮴛𝅏𰜗𦾟𿘅𑃰𐯼􊂎􎘇󾿿򰗺󮂯󌨕􈂞򮳖𙼃򀟿󺉏󰏴𘿾񐰋󭁎󿴂􉂝𲷻󸃯򟗰𑺁򀨵𡂿򠴂󽿿򐋷𙽏񟯵𓅰𯯔𷻏񋴷𬹠񵗇򏺿𱄑􀀰򏌀𒼽󏏥󷀰𐝆𰂍򟟈󹉣󰠍񎴳񾂰𖿿􀔄󯄀𰧱󙀮򓗿𮀰􁋪󜾰𑘺𓃏𯄱󾍳򐯨􁁏񞣽𖁞𒐡􇀏򿓑𫄜򟈒𨂿󏧖𣼣񓌂𘆏񠈁󱀡񐀗𕷾󰜁󾅎🧾𗊕𠘔󧹭򠗛񀇒򐤋􏀲𠗧􍠟󀗁𐇞򋼉𒊮󰠪񗴝󽜅󴅄𾨪𭽲𯻨􅌟󐭫󔅁񁷒󭷏𓌍􎸾򿳸􋃲𼈝􀾾񀋞𐾯󯟾𱃏󑠀􍄁񯷺𜼏󁮾𡅾򠛘𡭰򰟵𓽰𐃼󶀰򮐚񁺯򏼆𶾮󎗬𠍾𽷤󪲡󡰑󷸀𱴃󫾾󿯿𜽻񟧹𞺀򐲸񙄎򮺿􂿰𐳫􆃟񿨅󼀀𐛷𑿡񃋹􊀠򣄘𒾑񓰊𷁰񿜍󷁐𿴭🸰󏰠󤁠𡦷𝉀𑬌􆁟𠔰񅸰򟛻🿏𑈌􎊒𾈌𑋌󀬈𯱲󿠆𝉾󁣰􏳼񐻂𙄒򟳹򏄁𽄕􄰀𝏿󽿯򪘣󛵟󁮸񋀰𽈏󯼁򰰁􈺍󯭀􎻎򰜂󰀐􀋻󀕑򯸇𡳳󟼂􉾏򿇮󾾟񱗵󍶠𓌋𜿰񰏹𖀳񏜒􏼠󒤈􍾀鬒󯊝󯟼𤼎򻠂󩁯󀇷􈺏􀸈􃻏􃔃𘴐🇲􇀟󿻾𐾯󟗽𔾿󿼀𐀐🰁𐽿󀄀𐀏󟸄𒹞񭳭񄻣񀣶􂄾󿇝􌅯􃧲𮾿󓌓󖀻󡞊󼾽򞯵𙂲𝸉􄃮󿻸􈺟􀬂𓾮󰋿􅄞󰀊𡀎򀇬􅿀񰐇𞀏󏸃𖃐𞿾𓿿񠃾𐂿񟤂𒀠򟛼𒀭󎠎󹂠𐨂􏾲𱈊􎿰򠈑􍿏􀌔􊇏󐓽􆁰𰴊𒁠𿴀𐂐󀀋􌿀􏼄𐾠𐌀􆿿􏧿􎽯󯷹𓾒򳤈􉸍񮳻󼈡𑘍𓁀𝬇󾁀􋯹𙾡򲇨󴁍񏷨𙔞񯄓󕕎򤄑𗼀񠋿􆁮򠷘񉸟𠌂񑸀𒊝󾋮𯓏󦿠󮁎󾿏󀄇􊂁󐣎𓐠󭐎􏽗􃿃𔿯󑗻𪴞𿼅􁊱𮷽􉁯󀈈𕴀𳄕󤽰񏥍񃵠򾿽𦹁𝟚𗿯󳐈󹁏𐳺𗃠򜼆𾉬󰄄𑚄𼔌􀻑𮷾𨅫򀻔􊃋񐛻󿇯󬇽𥀽󖈚𮀠󀦳𥻝򟷵𨶠񿛺􂿍񀠈􏾰򳤁𵀞򠌀􋅏󯧾􃿏򿇻𕃔􂻀򾜑򻉎􃕀򔜔󳾾򐈄𖄵󭥩􉊾򁼡󿴨𠛲󼆰𿄑􃂃򐧣񀿀򐈢𒉯񟼯𯯟򨇹򳂟󐐀𶾐񝋞𘂞𣔅𘀿𰋼𒅀񝄁񃀾􀐁􊒓𭘂􀻠򯬱󧹠򟌍𛉰𠟱𕀿󰄆󷂀􂗮􅀏񓈌􀃋󝿧󽼰򱘛􅾎𿇩󾻀󟧿񀁯򿷥𿷁򿫬󾈰򱯩𱿽򻳤𳻰򠨁𯉞󣣯󮿒񠴀􌿯񲅙𐿐𡈙􄃐򰉰󨽭𱈭񴼳𰸡񕄫閷𜹯򰜧𨊟򡀚񰷿򵶰􊵑񐈃󸃟􍙇𬹎񭭼𐸟򱜉𤼋󳄃􃲙󯓲𰇔𾝆𔊡򱕂󫹌𣌇𙵐񎴂󬀱𕴺𻃀𿘰󻹴񞻩􈰁􀓹𖄘񠿚󽻰򾤁񅁭򐀌𥍱񐘄𮁋󐈭󘼛󒬑񇃏񾄍𠏯񟻼􎁏𰈝𕸢𯿘𐥐򮀫𜶣򀔗򑸠򒬯𩵒񀼅𨿼󐁂𙊯󑧼𒸿򝨤򲁞󯰌𹉠񳃚􊼒𩴄𙇮􀔒𒋀򐐁󝾐񯤋𛵌󿇾𝹯񑀡𴄐񏏶𙂐򿿹𖆰񟜆🀏򯷔􆂱𐓰􏂽򥓷𩴮򼹂𪐢𛣝𥇐󍐀𤀛󟰨􍿗􀜾𚵠񰅎󮲱󣴎󰀯􀏃􅀍񟔍󴿾𰌟􉷤󑟮􍼀󄛵𢹾񌠔􅻞񓃼񀳭򾻦􈿺񰌊𐺿􀰘𪀎񽸠𺹏􏻹𔽃򎬘𒿽󦳩𹂑򐄓𓴀񃟺󰿭󏛷􊻰񤈁󏩭𮨵􌵂񐬍𒻪񾗨𐅿󡣼󻁿𭠨񂿍𜛱󕀑񲤼𗮢񤛶𝄃󑬭񌊯򯰂𳁐𠔂򬾞񀈜𯯢򯅊󽄐󯬆􃄀򀰕􄺀󠇸􍿑򏷴𖼼򯌚􍼯􍇵􍃽󿌋􈾿򿳷𒷎󞿼𚀰񏻽𓾏󿣷󶾰𯯦􊺠𯘶𭁢󽗝񄆟񍛬󏶰󏈘􎉀𮠃𿴃𲤁󮳮񽐀𢽰𯾿񎆮򯏫𨅓󠀑􏿀𠏿􇂐񐻤􉿠󰓳𫿢󣫥􍾁񎏐􏵜񼃵󶇁𒗾󫁞򯴊𶵱𿸔󠎏🋧􎽱񐧋󻉏򑫢𒿠𰌂𐿱񠏻𑽿򠐘𐁏𿳵􊁽🋯󯈰򞛡𑳾򯤒􀼾󠋜􎇟󎟢󕰯򎷱𵽑񍄉𞄁󏤁􌃞񏃽𠁽󯸔𐾯򱨀𕸁񿏹󢽠񐀂􇭐𱿪􉿒񟸣𕼱񀨍􏻀𠠀􃿯󍗿􅾰񁜁􌃡򎻽󦹠񱈎𐻽󀘞𑭯񰤀𝿐𯬃󉅱󐀄𕵀񟰎𨅝򐓣󯉀󯬄􎇞󏫽􆿿󠿲􏅞񒹫𐌱񿸜𒀿񂫪󴐄𐬋􃒢񞐒𻼿󰀦􇉀򏇦󸷿󾴂򵻎󏏜𝳻򂡎🃤񣸈󹿑񟇚𔆟󑈄𧧐𾓵󦏿󮤁𸄀򾀊󧂢𡀇𘼑󠯥􆾿􎏽􎾠🈑𢿮􁣬𘾐򫃟􌏠𿓪𑅽󼏠󸄿󟴀𰁀񀫫󞑞񐓓󛿿󿘥􍺭򁷛󝂏򰎾𞽟񭈅𔀝󐌂𜃳𠰕􊺮󲰏𰂠򐤅𙂿𿠔𥼎񾤋􉾾󿸋􍁏󿸄􅁏򟫯𔶏򒇫𔿿򿼀𳀿򱏰􁿐𠄅𐽐񀀂􌵯则𒺿𾋿𗵠𱴃􂈱򯨎󖵑󟯷𔾰񀤉􉿿􀕗󺁒􎿯󯻀𐘅𶃱󐐓􈹃󑼷𘁟󑋿𼾠񀏹򺄱𰜉󥭣𿗠􊂍񐯻󝽯򍴘󉻾󾫸𯀚񟧼𓿻񰷩􍅯񬈇􇯞󟿯𞿢𡗼𞁿򁸃🾠𐄈􍄀񟏱𨳠񎿶𒇐񐃣􅽏󾟔󅆡𝰙󥀮􀔇𓽐򐋻󾉭𡛸󲭂󜔚􆁏󐣸󴁜򾿜󘌐󟛜𗾰𬨄𗿐𴓜󟾀󏨺󫃠񾷸􉁢򑋪𙁠􍤯𒿏󰣾󱿀󠇫􃀾򿻶𲻯񯼌􁁯򌛟𛳠򂒾󇾞󱠐𳿱󏛫𚊬𠛥𖃐󔔓𒋀𯯽􆉡𞀅𩃝󂫼𜁠񐃋􏀐𯿤􍺐𿔤󽸰񐟌𶳭󟄕󌿏𯳵𳾳񐘈𑶿􀸆𚽿󫐂𓼒𓻯𐽑󗼝󲯮󟔀􀹭􀍿􉂯􇼆󣀁񨄓񑁢򞏻􃃡󂠒󵷏󐇥𘷟񯀅𬳐󎼃󖾏򏠅􊼿󏩊𩇞󠫡𚽟𼗠𕺀򱓸𘀟󮯻󻿱򠇬𒃀񯷢􍿐󏄈􊆒򐣺󼰏򰔋󵫰񞌋󫿑𠀶􊁰𰷯𱀰񐋼𚃟󀧴𐀌􎼜󼃟𮧸𞀿񀃻􏉰𿜆𤂞𭘃𒁏򀨀𫷐𐀹󪴠򐋼󉻋󟣇𢾯􀰇􃾿󥘀󽀑򯌕􌿏𑌇𭇂𯏃􊀎􏴀𘃀𐨂􃀀󠃼􎹰򏸘􌻎󀋯󿂼􀜌𗂮􁳷󹺯󏐃􊀿􏷹𕄾򐟄􎀀􁇹𕸀򡓾󹠙򣀆񏋮򱠋𕀎񰌗􌵟󑻡𞎰𑔪𬶏񴳺𛁑񰇩􄄞󯟶􁁠񠗰𑅿󾄆𬷠񠳿𗋲󯠋𠽀󀀩𓺰񀧰􅾰񀋾𔁏󟷽󻀡򐗲􂀏򡫹􄿯򮨌􁸬񏘗􏾒𯛺𖁏󀜁𔀎󠄆􆃐򀋶𢅟𰀕󱿿󝳿􂄁󠈍𙽯󯫾󿿠󯯽𐃀򀷾􌼿󡫺􃈟򏔊󎿠󁌂􄾏򽻺𞿯󯴅􍀏􏾴𧼏󐏴􉂠𡧘𠻰󹆁𡄰򑷻󚀟𐃷􏀟󨄀𩅎𯟾􈊡𨄂🏠򱋔󗭯򀠨󾹻󟻿𒺟򠋽󟀱򯘫🽳𿤼󤾠󣳬󫃟򲋯𓁂񒀁󻄠𠘂𒿿􀃼𼾍񐛴𔊿􀜌𯟴𜌞󳟲󆈵󿉷􁆁򑀧􈇵􌅨񞑪򑍓􉜪󨕾𑱚񖇀󜸃􃳁񂈖󲂀񯸌𞀀𐗪󻖟񲫴􌿠𿻲󱃤񽧭𯱶𝜩𞄍󟸂􆻀𝤉󣇯󮸀𔉽𯐕򽀀");
static const Tensor<32,16> piece235_1(U"򝷰򓹭񤼋󣁵񭏣󨮌񎊍򞶽𹢫򃺱𦨓󤅾򇏫󇝧񎸹򴜾󷼲𛴲񺫣򰚷򬏫𘺥󍚒񴈾󧹟𫷏񟀣󒲀򮎲򖒐񋺨𪘻񉎰򓯴򪞳󎲲񕎹𖖚񋗅𛐻񷫩󣮝𮚣󍯎򦎽󭶱񋴏񙄻󭼈󃯁񡦳󀟃𚄀򬀇𞽿򏈴𞄓𝠀򿻏򐟻􋊝𯻡🃠񯄇𗆑񁘵򑸮򱓿􈉑񄃿󑶡񁇻񍱳󬤂𸕜􍿤𗏐𢀐򷩟𫏾𙄦𤳲𤀒񀼅􂥢🨒󄱂󅛩󳲐󒼄󳄐􅀭𐹑𱗥󴾞򐳎𜄯𾏼𭎢򀳿𒈀󏸟𪺡񐐬𽄀𾄗𥸏𢣳𨼰𚫾𒠑򡜖􋿝󏤄󙾀񟳾𥁿򎈜󋱰🧓􁄀󐯽𚾾𽕁󟄝񂈹𸂜󌴸􇫂𢈎𘂿񐠇𥄲򳻟𛼮񁰦𯶝񰨎󺵂󐌒𭆟􂫽􈘎򞗉󤿒񚧂𜠞򱊔򼠔󘠽󵽸𤎽󑾍󑒁𭠒򕀠򏶿󺐔񂐣񲧱􅲱𢸰󲽠󿫫􄈏󃄎󕀷􌞯𒵲򍪯󔉈𪎤󁧐񿣾󕼋󯂻𙆯􏿵𓌓񌳹򢂒򟍧􌻛󢬭𤉒󞻮𜃯🿲𥉯🼉󻁘󒇜🋞􀬸󫼬󭨕񞷼󌗋񉂾񿷴󆈮򀈈󿍁󱻳𜇠𻸄𳃿󣄣𮹾󱤈󱂝򰺣󌽷񾤪򑠒󷿰򑠝񐰓􇿱񔾙􎸐򻮿􄀄𔞺𜁰𲿋𤾯򯼕򽀠𾧾򑀃򁄧𣾞򑗼𝀁󏗯𗳠񫳳󉉽󓳚󗏑𜻚󏻔𽜌󢋟󂜌𐲱񑈟􊃀𽣼𕅁񕤗𦇁򰰓􈉟򏤑");
static const Tensor<16,16> piece235_2(U"􈧰򣹳񋦫󱽨񸯾󷀲󏐶󻈾󽖞𫻖󹋣󰷀𧯸𥆕񎡗򃞾𷟾𛸝󿹃󕚣𴯦򔡎񎢦񭂼񐷱񣻝󢣣󉥶򽎱𶦁񋆹񈴻􋵰𓲮𾴳󄊺󍎹򴂕񋮹񻠻𿶉򣮓􌁓󗓄򨎴񃚠񋪗􊬻󅹚𓮉󆸳򳊁𺫯򾌤🻖𠱐􏻇𗾁񜯃󝕢򲫸𫗂򭟸𫂒񆳼󘨁󧷯񢟤𤉎񰯳򋒻󘟩𕷢󟘡򑁺󝔖򑀛󓳙񒭐󫸎󺧀󮴍𛬍񱇣󲳲񻛻󶇝󨄟󴆏󯗽𒦡񡠆􇳐🷍𑾿񁒵𰶼􌔵󝉻򓝘򯟻򒑱񠟺񪆌񲲒򇼯􃈒򌠯🎯𐾎󛖡򐟋􏱝񬏣𗯲𻷲𷮝񾦷󈰫򻺬񇬻𾘈􏿨񢈣𸾐򖴩񗂲󶣘񗭯𨑃򑿢􄈂􎁪򂜉𥒍񫂩򑽘񂨱􎏑󌬵𢅂𺯙򑚯𴳫􇻰񂷢󷁠񸼆򏶢򒮁󩰻񯶢񔮪񼀀");
static const Tensor<350,48> layer404_3(U"񹯳󫴲󙑓󣽤򝯕񿆿󉹲򕒽򋫒󓹴򊟃󣖄򗯟򴴐񎭝񞶽󒅹𳶰󚸣󡧸󜮬񉕝񌺟񌦽𬁀򃺍󕆃󸸾󴏘𼲬󍢋󉮽򹞬󫰟𠱃󯻭𓯂񃴣󍄯𖂼񩎹𻴼񥞳󩙐񳮍񡖑󌄳󕬾񦎔𳸀󘮃󕎏򟮳񆌯󎆽򛰽𗘻􃴿򏢃󮺄𼏪󬖐񎃄򌰽𑡲󓹿񡭓󯈗󂏛𒷂񌖏𑴻򎶈񓧩񀠫󯡠񥏩񬒐񋋺𑠼򘓨񳮯򦰳󁚳𡏍򡲂񋁻󝄻񀣏󳯛򺑳󏎨􊎻𻦼񋃧񩄻󡽛򓬼񛾃󏊇򖎳𩇑񋛤򀰼򠏂􃯚󩬃󏥢󲎶񂜚񌾓򮈻񍡓񳭫򩂓󛵥󐎴񠏞񋥜󋀻񨮡󓮇򈀳󖧰񭎹𫄡񋁀򲌻򥯙򃬌󂹓󊶵񩎱􊛚񋆀񹌻򥼧򳭞򚎃󊟡񫎻󓛅񋋻𴤻񏨂􃯖򨐳󊓼񂎺󏿺񋝔򛸻򿉄󣳍􎌀񎷍𚅾񏻦􌃿󡔊𙠟󀻨󱷟򐧰􅆯󮫟􄈰􁯫󷸝񮨂𿻠򜌎𜼾🨏󽡎􏷷󱅠񠯹􃿰񀂠𤸈򀯸𔽈񐧣􅀢񟌅􇾐򰘝󚾁𭗾𩚿򱨋􊿻𢣧󰻠򡴅𘫡􍋜𕺎􏗻𒷫򱓝􋍼򰻥񁍁񁤤𓽝𲃨𖆀󯼊󽉏򐧾􉾏󀓻𛾟񯬄􏿟󐗸𔁟􀇾𓀐𐫹󿾯󜻗􅁟򀇸𕼭򞿜󵅡𐤀􌁟𲌖𗶏򏄇􄅟򀋶𗇰𰋶𓀰򐔌􈻏󁰉𐄀򟳰𦂀𿻹􈄏򯔯󢻐󐤃􎁿󿼏􉿟󰃼􎀠𿫻𐂠𠏾􊁠𿬄𑂰🳸𐿀𠌃􊽿򠀃􉾠𐀂􊀐􏠊􈾠􏷰󍾯񐈈􂄎񁈮􌁏􏗶􉿑񏠟𗶺󭈇𖌠񿓲󡅐򏃮𗹯񰟿󭼾񡗼􈼏򎌍𓻀󠨇󚿀򀗼􏼏󰈃􃃓𱃼𿼯򡈕𜉐🨎􅌟򡓽𐷀񐗻𲾯񯬉𣍏򿨅𕀟񟼅󽁏󰃽󼾐𯳹𣀠󯫟𙁟񠈗𒽀𯼌􏅏񟇿𑇟󠷩𒍁򰼅􇃐񯼋󾽀򯟱𓀑𒧽􍽏򮗽𓼰𮫸󸃑򭧱𬻡󱫻𘼰𞼑􎾯🈤𕀑򰐒𔁠󠬋􋊏󿿹𐐯󀷵󾽯򮋻𢻿􎟰𠇏򰘄󵉏񀳽􉿯񟼚􈁞񮜄􉾞񎀆􏂿򠜅􌀟󰛧􄾠񀿯𐂏󀋾􎅰򟧳𤀿󏯹🶿򯴆􊀱🨃􊃿󝰂􈿐󟜁􍁑𠜁𕿰󟬁𑽯񏻷𜺀󐃱𘂑𠓾𞄁𐗫􈾯􀼇􏁟򰯨􌽠񐇿𞀰򐧻𬻯򯰋𥾟񰌈􎿯󐌨𑼿󠗴𚾯􁃤𤾠񰧼𖿿󽷵􎂱񠿹􎁭򰣹􊀐򑗗􉁐򋳺􈂿􎜄𛅾󰘁􊿱󞜋񄀳𬐝󲁠𿔋􏉞􏼚􍼰񐸂𼇠񲀎𡅱𿳺𧼀񟻺􆀐𑇮𘿏򮗭􉽞󃻺󽆄򎨕𖿮񏸌𝿯򐯭𻿝򀌈􌺏󏧨􀃟󠓷􅁯򿬛􏄟󿀐􈂐򰯾𘁿􏰂𚷿򿰁􃿟󐴂🽞񱴋󨀑􏫬􎀁񏨇𔀞򯻻􍂁񯼐𨾠𯼁𗃮󟯴􊉐🔧􋾐𠄂𐀏􏟼𗿿󰠀􍿟򰗼􌿟刔􎀯􀀄􉀏🧱􍿿󯻿𐽟򟯸􈄠🫿􏁟􍀙𑹎󯿴𞻿򏇯􏃿򝋦𕿿򏳶􎾀񞈌𛉡򏗷𓃡򏸠𔼯򰫮󝃀󀃺􍁠񐃯𒀀󿼂􊀰𿷿􏂟󿻿𔀐𰄂𓀠񏛽􍿏󠘁𓿏񿰁𒿟򰛾𐿟󐈄􍀠刃􍀠𠃽􎀏刚􌿠𰃽􎿯󿼩􎺾󎟽􄆠񯰋􋃠󯸑󼾏񟼉􎀿򏤁󝾐񰗸𖻿󠀁􅀲󐬀𓽐򠛶𒺰񠓿񞹱󠸅􆶯򢏖󻍏񭔨𔿠𿤀􊻰񭫮𔁑海𔁮󯷷􂂏󰓯􏾰𰐃𗿁𠓬𗀰򿼍􊼯򯔉𚺝򐃻􏀀􍌟𓅀񍗄𚋬򱘁􊻟󠻠󽾾񝠃󺂞񳈋𣷏򏔙𪎠𱋺𘿯🻃󫀯󐔈𒃏􏸏𗿟񐌄􎀏󰋽𕃯󯸅􋃀񟳶𔿠񎼉􇂐񐤎𕂓🳿􍄯󯬂􉀐񐣭󽽭󏨄􂄁􍟽􉽑🨛󻼿󠈙𕁠񠣰𓃠𿛻𘻑򮐈𚀎񟧿󾹟𐴁𒿿򠀁􍿿򰃿􏀀𰓺𒀀刎𑀰🼁𑀑𠌄𓾿󿷻𓀀󏸄𖀀񐘇􏿏􀯻󦋏󁓰􄵿򯷾󰼠񟔃􅁀𐈓𐁀𠋺𰁰񮤊􁀠󐔂􌼀􀌈􌼭򠗼𑻏򠫣𑿒񿘛𖷐𾨆􆿠􎋰􉿠𮻻𒄏򐨁𛁡򿣨🹞𿤋𢅐󡷚񅾡񠘃𖽠򯤑𣽾򞻽𘾿񯨋􏄏򏬈𠃠񐗻􎼰𑟼􈽠򾐇􂹿󮗹𛻁𡣽􍿑򏬭󫽲𡘃󭃐󂘝𛽑𑀶𨄀𽼦𖀯񰧙𝾿󢯻𝶿𿏯𜵿򰃭𾂟󐫮𓁀𠇿𔿿􀌉􎁠񿻯𚀞򀗾􎿁𯴂𒾰󀔐󹿯󏸅𚿟󐋵𕀰🤄𑂐𠳴𓅰𱃷𗄏򰃳𕿀򾠋𚆀򟻾𐁠򐐉𙀟񰄐􊀰񮷿􅼰򿴄󷆐񑈗􇁀񏫲􎿠񠋳𓁰񐜅𒁰🸀𐀟刚􋀐𯸀𑼯򯿻􌀰򰏴􂿯񰃺􌀯󠈥􉻀񰄱𤾌󟸚󧂀򐧩􊽏򐿤󺙰󏨘󵂑𡰰𓀀󱤀󪿯󮠀񈶵󴗽𦽡󑇷𘀐򠰕𚿱񀤈􍂰🣴􂂐򂍂􏁏򯜅􍷁𭿅󹹏􏠋󲀞񀃾𤅿񝳺𙁑򯟲𧿠󿬕𖿰󀟵󽀡󿈀𐻎󿰆􈼝𐐏󸁁򐛦𖿟񾟜𕄞󡻌􉀀𠜂󳂿󎔈𕅏񒣦𜽯󯳽􀂿󀯸󾁐񀣬􁃟򡻑󽽯𿇕𨆭􀰊󰹏𰇮𒾯􀗿𑼯󯷮􏾐򟸁𔿠񎜀𕾰𐣿𔀟󟛾𠻿󐀀􍾏񏿬􌀯򿣥􈾰򰈂𔆡򟯛🁒񱘀􁁰🜂􈃀򰈂􇹡𞬄􍶯󎜮񅃀񿏫􊁟󠔙𬻡𞰍𢿰񐋽𗁠𯿸􋿿򯿻􏾏򠇸􌿠𿤗􏀯󯸂𒾿􏼃􏁀𯳹𐁀𐀇􉽰𠋿󷁮󠰕󋋮󑻋𝂒󡴙􄿒򑃹𐽲󐜓𐸜𰋱󩀾񟣉𾮾򰣣𐈏󡭣𖀏򿸈􈄿󾠐􌺱󑀁𣂁򏋺񃾐𰓱𦿯􏨕𹂏񰃩󿁰򑠵𠱯󮼂􇁠𠣮𒼏󭿰𐃠􀬉󼃟򀬐𞂐񐔊􍀎󮷼􉿟󠟷𜿿򠛻𝀾񟠑𯾰򑏅𐅠𰀊𛿠𿼌𜄮𰐈􉺏񱳵􇹿󀈄𛄯󟴃𓹰򞳣􅼐𑘑􌀰򮣥𖿀􀸃􉿐񯫸𗁀򠼇𐾠򿇹󾃟򠋗􋾯󮷱􉿀񀈁􏼐󐇥𘀏󀗿𜁿􁓰􎽰򀋺􍿯󀓿􌁟󏴃𒿐񯴊􋿯􏨂􍁐񯜂𓀀𰌁𓁐𯸇􎿠񐔀𓿯򠧿􌀀𱏹􊅟򢏻𖾎𐀑𝿾󠯾􊅰򐜋𚂰󠀊𡁯󯃴􍿀𐓹𜽠𐛾􌳎󐣶𓃯󱬝􏁞𠏛󹄠񏐍􁻠򀰉𕀀𡔋𞀟􏀅𜁯󁋼𑀯󟻽𡾏򐃨􍽰🻼􍁯􏴆􋿯󟰌𔀿􀈄􎁀𐓽𕾠𿯽𒄐𠤂𒁟󠠄􇁰頋𕀠󐇾𓁠񀇼􄿐󞈀󨅐󀧷󿺟𰏻􅂏򰏿􌂠񿰂􊀏񟧻􊁰񊧳􊺏򎸩𞿮򰇿𒽬󏄇􌁏􀯶𕀀򯳸􌾠􀧽𔁠򏤄𘿐񠐆􊼟򏧷𜾏󏠐􎀾󎧪𝀰𭸎󗆟򿈁𦁯𞧮󲄍򾴷󲾠𐴍𐽀󃣼󌀏󟼘𔼱񏗧󷽎򑣙𕂒𰈐􉌏񓟚𒌱𿄩𗍂󑠄𭴜􁋓􃽝񁐜𜶟񕓿𗂞򡴏󣆲񀳻񖹲􀷰􂃎󠇹𜍎󐧕𴻏򐔟𦾁𳠗󿶏򱨎𤮠򐋸󾹯򒏣𥼟󼏷𜹀𭫯𕽴񠴄󸼐򐰭󼃎𲯫􆂑󑿶𤑱񿣨􈆰󑒴𖁟򏟯𙆞񑣭􇰯򏷸𞄯񾃲񎽐􏇻𙀏򮄦󿾿򳜄􋺿񀄐𢻌𿈌􎾑􀷼𑀟򁌉󦵰󰆭𧌿󲌋󫸁񻴈𗃠򏠃󿁀񿻺􎃯󰏾𐃑񯷽􃂰񯸅𞁿򱇻􉁞󟟠􌿠򑔃𒹀򿳨𼿾򟷲􅁀񀌈𐀰񠠌􆀏󏟿𗿐𿴃𒿯󿟽􎂀󼷿􎁠𠈂􂁑򰣸􉁎𐃬􍾀􀐂􉿠𿯺􍀞򠠈􇀏񰤂􌾠񯟾𖁯򀋸􇾐𯇾􋼿󰧼𢽟󟧷𔿿󡐅􎿐򏠄􍀰󠏼󻸏􏜍􎂰񰈙󶾟򠧿􁁠񯿋􌆽򏤂􊃠񠟳𩿐񟟽󸆐𰗾󹁒𿣸󾿁𰗾􏇀󐔢𓁭𯸀󽻰𐫽󽂌󐇵󻸰򱇫𑃱񮰃𜂁𱯗𖄏󋳻𪀑񽤂𛄯񰃺𒿡𿜁𶃰󑔆𘀏𒰀􄿯􍯨𘁯𯰬􁻟񰇚󢽮𐐏􆻿󡨍􏽠𰘄𔿀𠐀𜀠􍰀𒿀𭻹𘂮򟸅𫆱󡟪􏺀𞨴􈿂󎬅򤀏󀇺𑷻􀈏􃽰🠗𓾿􏐉𐶟򀛻􌁿󟬏𝽯򎻜󿁏𑇭𗊂𿨃󿁡𯫼􊿐򁃺􇀢򠈈𕀁򠓷𡂞񐐧􁿠򰇢󽿐򿠔􌀀􃏶􌁿󞋻􋿰񀬃􄿟򀰉𗽻󑏿􏂀𾟿􌃀󰻾􈼮񁀆𒁑󿷷𛻀򐤀𐁱𿋿𛅠𾈋𗺢򲓼𠀰򀣬􁼀󡘌􆌿񮓲𜀑򑜆𗀿򟳻􈺾󠬃􏾀񾛽󸾏񐇹󾁱񿷿􂁡򟫷􋯲𥏌􊠐񠼲󶆐򱐴𯹾򛷽𕂮󒇺𪼱񢰝𜽾񡼑񛵜񻙺򏂠򈅊𿀠󀏵󻅐𰀑􂾡򍳽􀁮􀠋𨄮􏏻𰹯󞸆𖇁𝸃𘃰􀇪𳄞񿠑𑂁񟰘󶂠𰁈􊂀񀤅󝾂𞈔󸻱𱀗􍾰🛶􌁀򎯌􋼎󰸇𡴯󎠣􇂰􁛌𿁀񠳹􄿯𯌌𞂀򮄓𕁿򰘖􅀡򠄁􎿠񏟳􏽞󟰄𖼰󁟮𗼐򐻲􆆾󿛸𝀿򯧿􂃟􀃣􍁱򏫫􇼫򣬁󷀯󠜅􌂞󾟷󭀟𠤈􁽑򏣞􉆯񐸘󷰼򠈋𐻏񲃛𒽐𿸴🿕𠀪𖆀𳔆􏽰񃼁𑼋󹧲󱑱𽟑󡶯󀴇񵻱򱎯󭃎򟷾𖶀񿫪𒂻󿜇􍾟񿈂𕄿񟣿𮼐񏧺𑾐򽷷󞾰񎫼󺺰񮄉􏹰𲳾𒂐􏼌󾀽󿤂􂽠񟷨𔀰񀋼𫂿󮧮𚽠򐀾􆅿󞧙󽂯𰃫􈀯􏣮󼈰񿫻𘿱󐻽􎀀񴻮􉾰󀿳󸿝򠟶𑽁𐰅𘀟񯼄󠾟򿓧􋄠򯇳𘳠򲇓􇽰𐿿𱈿򭐎𛹐𱘃𞄟󎼆𴇿񰃾􍁀🰁􁀮󠤙𧀠🴀𧵞򱃸𗼯񱘇􉃀𒿿􏅠񀤋𓀠𿻽𕀀򯏺􋿐񠷺𕂰󍴃𒻑󀋷􏼡🄏𣾝􀄎𛿯󏻺🸡󀇓󻾿󟫼󾅟򿜀􄿞󯼅􊭰񐇹𦴑𜩄𩃑񕿧𒶑𲛰􋂞񏄒𬾰򏻼􅿁𿬋𒾯򰐀􋽰񯣱𖀀񠄂𐁠򯰌𓺭񿸅􍼯󏋶󾽿󯄐󹸏󠫹𦃟𠋱󎹰󔈛𣀏󐟣𖽡񒓾𛳱󠧷𙽃񏜄𼄁𾻵𪿡򁋢􁻳򡀜􄃐񿔆𛀰󞄂􍹏񿐀𜂏󯯿􈀏򮴌󝾐񀓫󥀝󓣸𞻞򭼜󿿑񿔐𕵍󰧷𚀰񿤀𗆟󟸀𘀠𐌀􋿐򟴀𕿀񐈀􋿐񏏼𭃠򿧼􌁱🠐𤃏򯬦𛁿𰜈𕳿񀎶󯄐򐿽􄴱򟌑􂀀󏸅𰦯񡸆𷿱󕃡񵹯񲧨􈀳𥃙𴦏򾘖󵇀򿋲𜂡򑷾􊀐򱋤𑅼񠜧󾀿󭷧􋿐񐣢𕁱񐌘𝽯󠧮􊶞󢓚𵄰󑃺􌿎򿬅󽃟󲷺𜽏򯨒󴿁󀏸𑼞󠋵𞃂򠣻𕽀𠬡􇀁񞟴𝅁񞈋𕾟󏧿𗾠𮰃𒃀𿳼𓀀񠇾􍿟󐏼􍀐𯸃𒿀򐜃􏁐򟸀𚾰🰄𘿰󐓼𐀯󒰄𒻌򯺿𚀽򏻦𗄿􎤍𙁏󑠃𝼱󯼄󷎑񴃻𥼿󀣰􈁎񏗼𱀿񰫱𐊐񟟛𮽽𠜘𖾿񐗼𒺞񿨄􃁏񱋻𤺀򡀤󺻠񯫽𒾰𿀀􍄡򀯪𝀟􏼀𑿯򰃹𒀿󰠃𑽐񀓾𒾰𐃾􎁀𿿬􏽏򿓿𑿏򀃹𗽯󠓱𓀏󟻽𢄓󟜏𡻑𾘓𖄱񏷭𗾰򎃬􎸞񟔈􄂝󰄆􊼮򏟱𗃯񏟲􆹰򆈚𓀀񟫿𕿯󰄁􊂰𰃺𐀠񐄀􌿟􀋽𓿐海𙀿󠋷􎀀𠐂𕂰񀌂𔽏󠈁𑺠񠟿􍺿󱏴􊽯󰣼𒁱󫓩􍽠򾳵𒆠𮷿🯞󰤃𞾎򾻷󬀒𰟟󂽏񰉚𗻠𠔸𔃭􎬁󴀠󠤝𗈽𞋵󼘀𾠄􏼀󝗃􎼀󁌐􆀠򰫣󽄯刋𐀂𠣜􍾑񏤅􂽏󝰅􌃀򐿽󢺯󟜝𖿿񡇽𓳂񠷧𛾀𝀈𓃟񐘔󭁀𾨂𩂜󿌆𚀀󟏶􃴀򀘆𡆝񬓡􊼳𰣰𑀏򰯱񂃾򟬩𓹞򽀖󿴀𐜀􎽏򠒶􍽀񿠓􌼐񞻸𗾍򎯱𦿀񠘇🽠򀫺􆂮񓿸𤂀󮄜𬺟񿄟𶐟󯇷􌻿񠻴𖷿𯰍𑽐𿧩𣍿󼴊𓾏򳫷𜾢󍸀󶻣򟨄𬆞󯬔󑾺򲄶𤵣𑋲􋸍𿴧󷺳񾧯􈄿𭛤󨄡󀋰󲏿刋𑁿󢛯􃷁򿴍􊉒򡗸󅅞򟰑􁀐𐫡󺽱𠓾񚽱򿻴󿸡񟗲𚂀񮌁􃽐󝬏􍿾🗰􀾁𐀅󷂰񯤓􏽿񟣿񋿠񯬂񅁠򟏹𖿏𠌇𓿱󍧠𕸄񠓳􏼁􏗑󾾠𠈆􊽱񅐗󿽲񿼆𐽰񀠅󶿟𱰊𞻟򟻡𐻠񠨎󻷞󟤄𡀐𐀈𑁞󏿯􇁞󐧵􇾂󟋩󮀞󀟾􎀠񐈄􌄐𯜉𐂟󰈂𕁰򀳾􌀐򀀄𓾐񞠊􈺐𰘆𤁠񠀂􌀐񰻽𢁠򠃿􌁐🬋􎾯󟰅𖿠򰧷􌿠🔂𝹀񿬀􋿠򿸬𘂏󲏺𥻱󏤃𽂱󟤀󾀰𰓩𒿠񠘂𒿐𐇾𐿟񀃯𔿟􀜂􏁠񏸕𘀯𑓾𒂰𠓸𖂿񯜉𜄠𠗽􌿟󰄀􄀟򿬇􏁏􏸁𔁏𠏾􎿿󰄁􋂠񠏺􉿿󰐍􎁾󁓮𐿠􀜏𑁿󐈂𖿀🨃􏀯󰔁𒿐𰄁􋁟􀄋􎿀𯻹𩁿󱄍𑿯🳸􊅐򿨄𝁰𐃽􋀀𐟿𓾰🰅𐿐򏨊𘁟󿻷􎿯󐼃𐀐񱼌𓽠􏳿𖾠󀠚𣁠𡸇𒁀񟼃𑿯󐀆𐀟򀃿􏀀刄􏿯󰄁𓿐🸃𓀰񀈍􏿯󿟼𞿰򰜄􊅠󰌀􎾠𠌇𔿠󰇶𔀀򀄃𕁀񐠋􍀀𠣻𓿿񰯠𛼞񏀄𖄰񰼂􋻰𠸏󳃀򰔀𑾐򟿼𙿟򿧺𘁟􀴈􆽿򿳶𔃍􀛼􏽯򡇷񂅱🼔􀇏򀤀𔉁񓴅􍻠񰌈󬀯򯬈𖁏🼃􊀏󭷽󽂏򏼎􍿀󠟷𩂰񜔰󿂏󿳾󿹏󯋱􈀁򏰇􈿐𱃼􋿯󏿹𗀐𐏽􌃏󟛿𒿐🗽􎾰󏟿􍅠򏨅􎽰𯀄􉂀󀨁𕿰𠀂𒀏򰇸𔾰񏴈𔀟󠇼𕿀򐄀𜁏󠋼􆊠􏘉𾀟􍿵􉀠񐫽􅁐񰟼𔀐𐈚􍁟󏿸􉽯􀤀𖿰򿯼􁿯􏐋􏁀𰗽𥾯򢠁𐼏􀐜𨂏򾨩𠾰񁘄𐿿񟴁𜁀𰌂􌁯􀤂𐿿🳽􎁯󟷽𖂟󐘈𝅯򐏬􏃰􀈂𛻡񠠊􍿏􀐀𓾯􎷼􎽱񯰆􍿯􏤂􉂟󏴀𑀀񀄈𑾰򰯵𐀯𯌅𕁎󠨀𫅠򏼇􏿀񁏾𐂰𿰁􁁐𰐂􎄏󟣳𔀀🷼􎿀𰔕􂂳񯬂􂀀𐀍𢿏򀳾𓿰񰌃􎄿󀟳𙾿󰘂𡄐󀬋𓾿򀛿𙾰𯃰𐹠󎗷󦿰𮼂𛾿󝯳𣽽󿈄􆀀򟤅􊁏󏴃𐀐󯠂𗽰򯷮𔀀񟰁􍀀𞼌𢾯𑤊𑶯𯐐󝾿򭰅𢈀𠗿􌀠񰏻󸿠񀏵􏀿󀀅􄿰󠋴𑀿򟤅𔾠򏷻󻆞􀇦􌼏򽃝𔾭󞼆􌿯󠐈𤾯򱣺𚁿򠓶𕀏򰛷𤾀񠄄􅾯󐛷𒿰򡸔􌾮򀇱𡷁񰔒􁿿񀏴𕀟󟄂𐀠𿨅𑀰񟰂𒾰񐜂𔿏󐼇𐿟􀤍􅹓🴅􉀠񐣗󺁍򿈇𪁑𰣾𑁰𠀄𑿿񏨅􋂿񏄃𐀠񐄂􆺿򰌁􈸀񟄋𤂏򞠊􁁮񮇶󺾀񰐂𝀿򿿶𖀟􀔀𤀏􀣽𕁐񀇴𑾿󐀂􌀯􀔎𔀏𲇾𑾐񿜋􀼟􏏳􌄠𰈈𖀏󯷽􆿀񟴈􍿰🯻􇿰񰯽刟󏼂𕿟򿐋𖾀񯷮𑽰󭿨𔀿򠘅𒀠񀴀𛂠𑄄𐅾󐓽𔿠񰔁𙀿𿰅􏿟󟬁􌿒񢰑𢽱󠀂𞉱󱈨𣅌刖𒂯􁤎􈆀񬣧𕼟𠴑􀂠𜯩𞂐𶏶􉀐񃤝🳏񑬌𕿀򐧮𢁾󃯧􎂀󐈋𓽠𰠊􋿯򿯿𘀀񠌂𘇀󰄂𔀀🸂𔂏򿄗𦼯󁤘𒅂󒔁𬊐󁗾𒃠񐄂𔿰𠋿𕀀𐇾𓀐񀈍𘀠𰫽􎿠𐋤𓾰񰷻􏁰𿇻𡀀󑈅􎾯򐄇􋾮󁌇󿀟񿴄􎾯󟣹𖀢􀇼􈾀󠋽𗁾𰤖𼃠񰤈𡀠񂛿𗄯󿬈𑂀𰠆𐿏󒟹𑿀𠧱􈃰􏜈𥿰󠜎󮿯󿴅🿐𱳿𝀟򟟼𨁓񠠉𪻮񯧵􍁰򟬆𓂰񀈃􎀰𐋹􆾠𠄁􏀀񀋽𗀏򟜅󵷰򯜅𧃏񱐂𛃎𯛓󶀿񐄆􎀰𐇸􁄠򠛯𐀟򟤃􋈏󟻼􍺯󿘂𕀯󲈉𡁟󿿯󿾐􃛸􌼏񿜀🿐🬡􊀟🻾󺽟􀤆􊸞񑔤􌂿󐔗𓽿󐓠􂁡򿰀􈹞􀃾𤇰𯘄𘼀𑇿𗁍𑔁􈁀𡗴􂀐򡌐󲾯򰔅𗃀򀋱𐀱񐌌𓼠򯯠􌽟𯷮􍈀򏌫𙿯􏸂󦄀𩬰𑹿󟘀􍿱𞛹􋽰򐈂󻾀񯯶􋿏󑔈𒃠񰏷􏽠𰀈􄆠创􎃯󲠄𘾮󰟫󼀡񐇩𔄠񮄇𙀀𲻸𓂐񏘉󺼾󿧾𚄮򰼛󽽞򍺙𽈿񿘃𒂲򏻰󸂣񯛨𖃽򾈋􈋿𾸉𞂟󐇵𒲐񟷶󽿐񜬃􇿯򭇳󴻟󿷶􃿠󰴒𘽀󿣶󫁏򟻽􋹾󐰝𦁠񠼘􋁰󮜧􎁏􀨑𑆠򾿸󶷏􎨖𭄰𿸀𕀠񀨀𒼯򰳺􅺡򏸠􇂭񾐄􏽢𰈃􍀏𿟳􈌀𯯞𓻐򒠐􎿿򟷓􇆯󟣾󸂰񑣽􉀟󀯶􏅡𯫽𐼐󟸄𛾯󯯹𙁠򐀦𐾂𠏽𣄑󑟼􌿯󀌅􍹠򲬌𜿱񁸚𤻏򐟾􂁿𿤋􇂐󋈂􋁡񏔂𳿽򾛿󭻰󐿛𸂝񱛿􈿐󰻶𐹰񐓸𑿐򏸃􌿐󡫻􏿠򐔀𖆐򟠍􏁰𿓧􈁟򞿿􋁠򑣻𘾡󟜀𑾀񰋾𘀯󠌉𗾟􀃻􎿿󐛺􍀀🤄􏿐񠀱𒀽󿇾𗂁𾇷𦂏󀬋𛿯򟟺𝿲𮻹􂻰򯯾𐿐򐟴􉾾󾸆𔿰򏼈𕻯񀏸𱹏󠧼􅅐񯏹𖾟𯼟𑀯󯬃𥃏􀳾􅷏􀘚󾁏񐰎𕀰򏿷𜁰񟔊􏀀򏧼𕾯򠀂𡁒𿳿𣂟󟼅􏾐񜀂􍷠񾜌􏄯𰃵𘿟񣿺􎁏򏘉󸿏󑜆𓽐񐀄𞆁񠷦󬽑𠷥􍁰񠏲𔄿񀰄􌃞񏿽󾀠񝻺𑯾򏴂􇾏񰄊𒴿󯯰􂿠𰻸𩀰򰇹􄽟򲔊𓀮󏤎𐀐򐄇􂂿򿰈􇷯򁄟􍼠񞻣􃁠𰗵􈼯󞻯􇄏󽿲􇁿񀠃𲀏񰳿􋂁񰬋􌻿𼣨󲄟󠜆𞂒񯷮􁿐񟸉𐃰𐀊􀀰񟻻𜾏񏨒􏻐򢜈𚾀񍄄𥾮򀤎𓈐񱘷𤄃񰐇󭂡𮘏󴅟𞗷󛀱񌷬𐼮񯰔􊱃𐳣􏊏𿔐􏶠𒓯򑼎󏐋𕀁񏤂𡿿򹀌󰠟򍠏𥠟󾏻󽏽𿃾󺽡󠃡𨽍󮘗򏁑򰜎𐷿𐌎􌾯󐃿􇀟󟏺􂉰񯼃􋋀򯧻􆇟󎧲𡺠𿔔𫁏󀓺󪾟󅟺󿀵󎿮𠘱񐌖󺂾񉯾𕻟򰋎󮆤򽩛򑰗𯟹􄲰򄳉󑒟󋷘񇄾򿠀󷣠񜨄􌀞񻼀𗽿񿻽𤀿򰓸𞿭򏰉􏿟󟯾𡾟󿷰𬇠񯴇𗃏򠔟􏺑𒠏𛀐𭿼􊶯𙻱񎻱񝯕𓉠򾬀񔠒񎔥񦼟􃇳𭼾󠧻񁻐🺁􄴑􏻦􄼚񌠙𕅿򄈔𗸓񑌍𠈢򀨆𷺲򐫬􀅣󌔖󺁫񉫧񼎖𗼃󮴮򡇩񉆱󫼒𓁐󎸴􆻿񰻽󱃠𯫼󹂱𱘅𤾌󎋬󼏐𾴊𜄐򹻪𽸿󐌀󢾟𡋬󿉀򾷺𘀀🛵𯼟򾀕􅁿􎗷𧸠𯿭𒅟󮃺𙿎󢤃𐸀򓫠􏅀􀘠󳏾󏌗󽲀𮄒􍀟񡋾𯽡𮬆􏁾󟌍𕿮󀘃𑼭򏰆􍀟󟸆󥿞򠠓􅃠𞜁𖶏󁷫𖀀񱤍𨽰󢈌􆳏󱄁􎼰򐃹񈺍󿐫󾾯󠻣񇁡􎏚𦿟󯓜􉂏򠌄𖹤󰼘􎇟񁣺􎀱񐇴󵃰򁫢𡹯􂣴􎀁񏄃􈼮􎷼􌿿񑠗🼯򏼒𡀽󀈗𞄟򯔨𓃾󐤠𢃰󟐋𙄏򂏷𝇭񾈃🅀񐛖𦂞񟥀𞅏𓐌􏿡󲄎񇂯𮘆󠼷􏀸󸄓𠌍𿽁󑬝🍠𠕆򻴏𯁯𦾻󠽪􈳏󃃶🅱󏤺􊍑񞘸󾄠𭜃􁁐񏤃🀀󞋾􋾟򏨆􋆽󮏰𗽟󿷾𧿎󏟲􆂐󐋼􏶰󳃴𑊡񏻂𙀟󟻵󙽰񿬂𐀿򰔀𙿯刊𚁿򐘄𔾰񠣾𚾰񿬙􎿐󏫭𠄯򐀅􅄐𐀀𔆞󠜐𡆠󿬻􅽏򢣽𫋯񐃱󺃟󒏼𐁽񭘅𑃯񾷻󾸐𿔳𠀐𾣽􇽀򰤄𞾯𐘆𕂟󠔓𖾱񑧠𐈿𠀍𑸯񯰉􈻰󟯰󨂐🰇𓼰񲟯𘄠򐈓𦿑򯔁񉿅񠀀󇽠󐬅􄣏󱕉󿀮񏼢􆁑񐇌􅹓󠇵𒷘𩫔󢳐򯃱􂗟𠤅𠀀𞀢󼾿󓨃􎼏𰌐𩻌򎸊􋽢񠳾􏀜󐣢󍰑􀟊𺁭󳀍󗵒򜧱𔁠񟟻󞂑򏟭𝌀𮤄𢂠򠫿󳃐𠴉𔁟󁛾󨿐󮷵𞀏񟜚􃼟񯧷󻁏󐨂𐀐🔍􈺰񯠓􈁰񿴈􎶰񏓷𖾰📿𐿠񟘂􁅏􀄂􎁏󐛧􋻠񠏵􏁐򐌄𓶐􀟻𖾟殻𖿐𐫨􌃠𰌁𓽿񿧽𛾐𰌀􊀐🣾𐂟󠠃𚀠򞸂𖿯򀘅󵀐𑯸􅂯򠫱􍀎󯌚𤁀񰻙𐁱丽𔅑򏼒𐁮􀼘𡼠񰗫󴀞󿴂􆀟񀀀𖄟񀈔𢼀𐠆􏁑򠻲𒾟񠗰􉿽򯷱􋉂𰟔𒅠􀷛􁾍􌬟𓁀񰸄𖅠󿔘𜂡񯼇􆆒񿠂󔶑򟣨𓽑𑐒񋂿󐿜􌽱𡤎𦽾򯸟𴯐򱀥􋂏󰿼􆊁𯫮𜆞񏾺󿇀󂳴𘿰򁠁􍂏񮨍󼇭􂀊󿾭򱼕󟁾򑄟𵃢󐜎􌶁񀄵𔼂􁠁􇆱𿤏􌇠󏼆𙍱򐓮􋁏󑄐𜁡򮟻񆾰􃣹𛾠򯈇􍁟񎇢𰿃򁷹󪿲򠀦𐼲񠂮󴾠񏌉𙃞򏼙􊽲􁔊􅀏🏬𨏮󒧖𠺱𯘌􌀠🟽𒆏𱼄🿱󟯰𢼍􏴂𗽡򠔒𓼠񯷿𖿀񀘃󿿱񯸆􊀿񐠉􄻰񯬣𣼟򋻒𝺱򏴒󾀣񰼅󇳮􁈅񸄴🀍򷅏򮴡𠌯󽻂򙆒򾨍󦿰񁧷􋄯󰸆𙾯񀃸𙁠򀬆𚊀񯷲𛿟򑻲🀮򲰄􍁎񠳠󿁱򿳦𸁱𡇫𥅯󠃴􏁿򟬉􄿝񀫶󿂠𝌬𘹞񠄃𐀿󰛹𴂠񎴃󰉐񾛿𓹟󐣼𧹂񁬎󽀀񟘃􏀐򁄌𐺠򟯤􍹰򯗥𖼰񏠀􋽀𱧘𑅀󾔃􋷀󡌀􌿾󟋺𕀏𯟴􅻞𾿮𪆿񁇪󲄠􎣳𔼁󀃷󿾯򁸣􅼒𯰗󤁮󁈚𛄞򕤁󫂁􎯩􁿐𮷼󿽐򱄎􌂝򿼂􎾯򍳷󻋱􀜃􁺞򟼉񇿞򑋾󽼮񯼂􀱡򭜡󷻲򟳫𚃡򁏿𛌿򰬑𥿠󡈉󱶰񬇧􍁏󰋩􅿏󣀀𡶽󟟪𢈑񰷃񈄟𿏧󼁎񠟽𐃮𠸦𕀁񬴁𣻁򎇣𕸮񀬕󿀏񯷺𯽠񯿡󦰬񰇴󓂮񠓫𔋿𫐍󦾏󰆽􎀞󠛱󤂏񟗼𒄐򐋅􉀿󿠗𘾰򯤤􉽟򿓼􈅠𱯵𕆀󿰆𓼀󿗼􉾎񎻿𠀏򝤐􎸾󐟻𗽱𢋮𐻡򾫐􉁾򠜠𭹼򞏪􌾿󎋿󸽀򱌤󻼐󀸄󽺐񀫭󤅰񡂺𐹰񰻫󜀰񀔍𘅡𿘈񀻿񽣊􅂰󰃲𕉲𑳉󺴌𯘋𕸀񋇸􏹑󿇢󸷁񰰣𢸐򏛯𚿎򍳰􊺰򯳾󴅾񰿳𩂂𼿚𬴢􌼌񔂎񟀚𢁐𰌔󼁟񁈃󴺢🠀𛀻􁗴󟽏񮛯󿽱𠧰𲳞􀠑󲄳򏏸𐼟󿧴󢿎󞻬󷿠󯼀񀀏󱴆𒃾𐷣􇁡񠄏􋆠󰬍󸳯󎴊󵱏𯇾󜈯񒰞񜦡𮣮􇁂򾣾𪃀𛴍󢼟󠫘􉽮𿰌𜀢򰄏􏀽򯨀𜻟󿔀􀸰𡰗􆄰򯾱󬀯󏳼󣈀񂰁𖖒񳨄𖄢𜯺𫁰򯃷𑾿𡇹񣀿𞠭􇁰񰴆𺻲𡇾𾸎񠜄𕻏򄧮𑿿򞏦𞽰𯷱􃂐򁌁􌾀񯣼𑾰񌋿𖸾󏰂􃻐󾯰󨆟򎩂􊼐򏿸􄊎󏜇􁀁𯔅񆾂񝼊􆙀񰟵󾈰𠟱𓁀򰄪𪻀񜛽󶅞򰴊𬃎񰘃𣁯򿿼𛾰𰔃𥀐𮗴􁹍􀫩􌂠񐄘􅄀񐐠𗶮𞫽𔿱񟟷𚾀򀷓󊅏󿛻𚀟󯸀𯿠񯷸𞶁𯃍􌀁񰋤𓽀񟸁𙺟񯫥󻸱𿿺􊻠򑔜􄹮󱰑󾸟􏫶􃿯򯋺𗀿󮘙󨁏񟔁􏈰𐜇󩂟󟷵􈀑񰔎􌾐􎼊􎽞󀈛􇊏򿨋𔅏𠫿𕀮󰴐󿼎𰯡󰇀🄂󷾐񣇾𒼐񜋼􈂟򏋶􁽽򯠌𦺍򒃶󽃿𰀖𑹐󐘃𒾰󟳱𜿏􏐂􌼏񱀍𕈠򰈅𓂰𠘈􎂏񿇿󻀰򐗱𑾰򎨋􈿠󟰎􏿯򡜌𧃐򯬍𣃀󟧸􄽟󏀂􈼰󯫫􉷱񑛰𑃏𯀓𬾯󟫡󻸠󐠂󶂑𿴆𣿏󼘄𕄯񀏠𐃰󏘂𔿽󟧹𦁿󐓸𕿀񾌏􊽰󐔋􍽀󀈃􇿀𿯸𭿏򏧱􍱮󑛟𐀯􏼆𬾰񯠆񂆐𯘎𕂮󰸄𓁢𢄠𓻡󰔢񀄕񎫣𑿐𱏦𐼟󯌁𖂟󱌀􌷐𝿽􏀠󮘄􇿏󞷽󸻾󏯬􀺰򏿣􍁝󮔈𦃏󠈊􋼰򿿫􆀱򎯨󽾏򱘘􌁟󰃼􄸟󏛼􊷏򁤆𣁱񟛷𙀿󮐁􁿱񞧰𝁏𐈃𑿏񀐒󼾿򟸊􌁀򱳆󾽿򀣮􅀑򐃛𖅯򁷽􊈀񜴊𐾏􂯷𛹠󰳽󺁀򟯾􀀁🛽􁁐󯷿𝇻𾻻􆁿񏟽𨃯󠌇𖂰洖􌷿𒃞𙒿򒿁𞁯򯄄󢄏򾰆𘈏򀏲􂃯󀓹𽃏򠜊􂿐񏠃𸀱𿬇𞿰𠯭𝼟􏇯𪹏򟠁𓅿󣐄􋑀񢨁􏆾󒀔󜾿񀋩􌂠󟸃𦀁򐗻󰁀򱨀󡳭򐴒𻃐󂇩񏃯񐃽𑻠򰐎𓼿󟴊􀾑򀳺􋾟񐠁𖂏򯯹􇂟򏛾󳅿󰧴𖸱𑼃𲁁񢃳􈀟񿺶𞺯񡜞𙁿𯳴𓀣򏭡𘃾񱐞󶀠𱠇󪑮󐷗󼽏🯴򙱾򒸣󴭏򽻦𭼴򞋤󳅏񭰄󡻞󞟖𣉜𿬠󲄁򯟻󨂺𠄢񳉠􂌢𪃑񴬦𛆬𒇿􇻏񜻰𠼯􋸦󩫒񫗼󵷛񾼟󊐝򑄎𑁿󞨏𱺎񶏇🽜󐫷󩈯󞙏􆄎𐘬􎇿󁀕𡇠𮧥𕂏񐜁𜺏󛛾𕂀𢄇􉿞񒴗􌷲󐧫󵀿񰵉󨽪󂴊󄂝󰓶𑻟񿻹􈁎𯻻􏀐🿻􏄫󮨀􇽐񟼀𔍰򿜦𺁀򀀋􊺟󑐇󳼟󿀆𓿽񿿴􍂀󀷻󯹿􍫺󷻮󑄈􌶐󰯎􃇯󾆨􆆗􃿮𢿑󂔍𼻾񠑈󌎀񠈑🁞򿗵𠆯􁇟𣂯񁐒􉀂򏐂􍅏򿫾􋹀񱀃𙿫򟤓𘾽󽸔􇆟񛼤𒃯򯤂󽽑𬳱𓽿󞰊𤾾񐃸𪀎󐳾󿀯񰧢𫾿󴤘𢻠󯯣󷿏𱘖𐷝󏳥􌿯𢈂𜾎򏤍􌽀񎫪𕂏𒗵𓀎򠀐𕻟򞸄􂶰𐨃󷀰򠺨󲿾򾯴󾁑𐗽𕍑񟰃𓼎󯧻𞿞񯴌𠆯񠟯󻽰񱋯𞂰𞠺􉆠񰳳𔺣򾴡𹾏򎏮􉃍󐷯􁹞򀀔𪇯򐇳𐼯𞾯𮉾􏤭􍸟󏙗􋾋󫇤󵿁𽸦񘅯𖆯򲽐󏳵𽹭􀨌󵁰񢐌􏸯񫋉𘷩򯈁𓃳񏷏𝄯񯠎󫼐󀨜󾹀󃛧􊐋󑖻􏆐𱻱􂹀𿣮𑽿񎘊􁃟𮜀􏀿𐧷󫶱򁌁񏁺󦩤􏾠򠧴𝖢񮐐􅀟🫷􊾏􀸂𘅰򀈚􈿁򀄇􌁠𰴍􉃑𑌂𑃟򟓷󦹯󯣰󾾲񑠄𐃡🫘󩁰򿼟􌾝񟐖􍁮𾷑􀃑𽣧􃲏񰗴􌏿򀗹􉉑񇿈𱂮򳗺󉁘𮔋𬰏󶫺󪁐񿓬󻁡󿿶𑽟񾬋􏲱󿒼􅃏󏪾󶄏󡓺𨋾򝐅𘄾󞗲󅃿􂗬𻀟񿓼󚼬󎻴𧀟򳄄􀁝󯒣􀅶򒟼𕂐񀏴􎁝򀫁𽁐򿐅􁽟𾘅𝱛𡄄􋾐𰓿𑾰𐓻􍻯򿿼𔀐񿻿􈺟󿼅􃀀񠄄𕁡񎣸𔁿񟻸𕾐𐜚𮄿󟧶􎀰񐰁𐀿󰜆𚁯󰄅𙿰𯼏􏀟򯗼􌁀𞰃󳊝󐜏􋀿󰃴􇽡񰨠􍁀󟴆􎃐򠈄𒀰񐨃􋀀𰻿􏿐󐰁􋿰🰁𗯠񞫊𤿠🯯􅀜😃󢻞񰬂𐀰𐀆􏀯𐌄􀂿󿬁𔂿󐔃𒀰𯷱𒀀𿿸􍿝򠜉􍹠򠬕􎸰𽼃𬹰𯳸􋿰𯷾𜀯􁓺𐁏󟫾𘀐𰄊􋾯򰈂𑿠򏘆󶻟󎜍𓾯񏘅𘼓󍇲𓂯􏳿􎾯󟘃𓻀󟯽𔀏󰄀􁂀𿻷􌿠🻽𬁏񡔈󽀯񠠇􈅱򿰉􋁯򀌂􋁀𠣽𒂏󠇺𕀠򠐁𫂀񏓵𜀠𝷿𑁟􁓺󟇑𑯽󼾯􂐂񀀀󀼒𜻠𐈌𙆐񰀃􆀭򐈃􎁀󑴉􎽀𐌃𔃐񑨊𥹰񎴖𑄐󮣷𯻌󡫾􃀁񯷻􌽠𠌃􊀰󯟿𖼀񰠂𗃀𐄓􇀐𰘂􍀰𠘌􌁠򠧿𓻰𱜥󰾐򟜨􀹟󾼀𙿲񠐀𔀰񑇺𑁰񀠒𗀏󂬎𓀠򟷿𑽿򟇍󚿿􀛘􄾐񰟨􈀎񱙌􃃐򠀁𘀏󐧯𓷀񟿽𛀰𠬀󿁯󟻽􋀀󯼑󻀡򝔏𠁾򮸂𐹝򿫊􉾏󏃪𕃏󀼅𖂟񿔂􅀏󯿼𡃟󰜍𐀀񭿽𞽰񎠖𥼏󑟼󻾯򞃣􂅝󠨄𢀏񠄊􏁰񿼂𖀠𠠂𑀯􏸃𔿰򀋽􍁟􏨁􅄾􎀏𱁰򝧯𐀂𐫼󰿁򲣷𓿀𐛽􌀀򏘆􏻐񰘃𙄯󐀠􎾐񀋾􌁰𰇳𓈑򟿸𐵠񱋶𺆀󍄥􈅏󐃾𗿑񏼅􊿟򱗲􌁿󰀉𒿍􁀃𐿏𰋾􍀂񀀕񅸀󟻸𓅰񝿥𫵑𑼞𒀐🳽𴂿򑷾􄅀𐏼􉿡𯳼󷻒𮘋𲁎􏏲𗃑񋻑󿀯񯴪𴒿󠀣𲀝󀓼𚁠󰤯􏅎󠴳󽌑󲤉񂾐𒓸🽼􀼑𳂟򾜓𠳢󡠇󼀂񁨗𼅢𰜖𮁁񀖸󭃸񡼉􇳀򮢁󤲠򋀦񇾎𛫱󨹬􋟧𣃯󅽔򢷙򟃖󥃍𵴍𻌡󠬳𐺀𿬖𚃡򰜆󤃮􀏛󩲢񁋂􂾏񱏧󻂎󠘄􏺞񎣦󻅏񠋟𚃟𑟥𺿡񮳹𔟵򄌖󁠷􃫈񌊧􇽳𑠐󞹿󼸺񤁿𝅖򷿡񜩕򷼒𻲓򴬽򒠛𘄨򑙧􏼊􀇯򠿳𱋰𰯼𘃏󎓥🃡𠤅𓁮󰣷𹁠󁤛𘁏񀐈𦂁𠬗𽅐򎛺𕿀󮓢󱳮񁍘񙿱񋤞󚇏𤅹񀄷􄄄􋂫𺓠𘸊𼒺򝻒񷼾􏻮󀓥𹷃񯯅􏷐𱚹􎄸𡗨򸂌󮠤𗢲􍨇𺖰󌧒𻄎󙱁󩁯򞌉󓅞􎌕𠱽򔜜􂿀􀐗񃾑񝬂𻻡󁀧𕆯񯡃󻀯񻸅𣀠񐤤𠊐𴔠𡀠󃘉񄍠񱡁𨿞򿨎𘀡󐯻􎀟񟃵𪁑򏇺󳾑󍰄𑼠󰈎􆃰󰻳𨹰񐟲􎽡🰏􋽁򾸂􋀐򯳿􁃐󏴕􎾮􀿻􋿯򎇺󺽐򿼓𺽿𿬂𲃾񑌯𒾡𡃶𹇿󐛼𒻐𯐅𒿠􎼂𒻞򰰄𰿿񏼂𚼯񰋸𔀟򐤁𓿠𠇼𔂯򞐌􇃐󠏱􂿱񁄊󵿐𿫹𘽱񟷽􍅠𠧸𑁰򢓡𓾐񀟽󿄿򿐆𑰿𱐊𥀯󰄆􄾿󿇖􎈬󯿻𐾱򀜉𧀯񞿷🅁򏏮𓃍󰀋𢾎􎉋𝲯󰄗𖃜񳋴𡼏򡟬񁉐󱐲􊂯󡀅􋿀󡯼󬂰񐯿󙼿󍿳𗁑𱛽𖁿𠰈𙺢􏤇𙾽󏤄𔀡򿯡𗅑񾷩􌿀񐃫󛈠򏷲𓻠󞌙􉆞򐔓󶾿򰇉񒁱𿐋󶂾񵫕𫄀򿷶󴵴􂐏𤅿𯜈􍀐󱴷􎃞򠴸􈆁󢸏񋼿񑛲🿜񿰓𥁟񏯿𡽑𞼌𞀠񲰋🁢󱷚𗽿󐲬󆾨𡃭󻶐𜾖󧫞𩄯񪅱􍋩𬆝󎏞􂾀񰼼􁲎𯷎𴺬񉴵񗄒򮠒𠹁򏨞􄂕񽄂󸺐𯓝􁹠򏰥𖾟󟰖󽁍򰳨􉊟񁫠􍂠󏛫𿐰򿄘􃽀򯟽𭕇򇋺􄠑򰮁􉟱𧉊𓦪򣵙󿽘𠼅􌟷􃵆񅠓󆙿󰰕򔴫򑧬򍟿򲟴𰋺󸃐𰐏🀐񱃣𐾡𝇨🽰󀃶𝾀񀠒𧾑񠴄𠃿􏼑𿇁򯐎𤆎󏓷𑶞󎏳􏬟򑋋񖷿󍟬󑈱򛭛𔀶𵃪􌵝򭗰𠼯򩆽󕸛󓴄𿵭񝆰󥽟𰗝󿵾񀨌𓻛󁛟󂷝񾸰𢶁􏿼𝏎񛣓𙅐𑇷𖿯򏌉󹈲򱀛𓌎򔸙𢀀𠠋񁾿󞌎𤿡򡌳𒊞򾸛󿂟񜰏𨄏󟗩𗄰񲷵𩻱𑘗𧈿񞋰􎀮󑈉𓿁񱇸􌂏󐃵𓀠󯇷󲀱󮸄𕀟󰈄𐿑򟳧􇻑񰗵􈼾󰷻𐂡󑰍􍃐𯰁􌆀􎰇𔂿򠔂􇿯󝳾􀿠񿬄𙀀񀈐󸃿󂜝􇀀󰫾𚿎󠧦𧈏𐃺􎀐񿈇𗆿󮿤𖾐񿤅𓻯􀣽􌀯𰃶𞀐󀋿𑾀󝗼􆿐🄀𔹀󯴏􎿏򯳽􏾑񠓧𙁾􀓣𒽠򲏦𑿟򐄀􀂏󮸂􊀯򠠓􈾯򰴀􏃏󐃩𩿍򯨆𜾾񰗾𲿟򯤇􏍐񏗴􍽮🫜𰁀򭥈𗯀񀐈𖇮򳃷𣂐򑃼𖂠򿸁󵂯򰸀𨼠񿷾𬁠𱯩𗃯򰟺𤀒񏯶󽅞󀬍𓾑󿷺󽽯󏐎𒄲򭔈𫷟󍟢󿀏󏠁􎁠򿛾𑂟󠈃𒁀󏜈􄾠򯿸𠀠𠛸􉄡񫼡𘁠򠈚𒿑󀤌𢿀򿈎𕿠񡐈􌃐񰛸𒀏􏷽𐀿󀀀𔀀🐁􍿠𰼅🅀󟨅􊁰񿴈𓀡򏰎𒀠𠐁𐁀񠜋􍀱𠧿𔁀񐔀𓂠񏼅􍀏󿰅􎴐򠛶󱾿󟸃􇽎񿨄􃺠񯘆𘿠𯰋𗀯񏸀𚼰񠔃𔃏񟫿􆂿򯟽𓂐𿨀𜃍򒌋𛀐󡀊􋇠򠘛󱄏𠬀𜾑񠈃􋽠𐔆𒽟򠜇􉀍🴇𔽠񁇸􎁡𰘃𸉟󠧼𕀀򠸧𒼀𿳵𘿀񞰇󽁠𭗰􌳟򞬄􍼐🼉𚹰򠓷𤁟󯓵𗂿󑟺􏼯󀇿𑼿󞷻𞆏󀣩𛀐񟬀􍅯󐿢𒿿򰓺𑿿􍤉𗁿򟴀􏿠󀌃􅂠󠗿𔃰񞫛𕁿򏴒𧿿󯿷􊾏򿻋🾡񀇾𞿀󀈘𐉀🣻𜂐𐸀􍿿􏸟𚸐󐛿󶋰򜟲󹵫􀌂𡿠𠇿刟󐃾𓿟􀄁􎿰𠀂𐀟􏼃𑿰🸍𔁟󠼁𑁰񠐃𚀿􀘌􅿯󠠄𕀰򀃾𔾿򠿿𓿰𐋾𔿀򿴀𑿀􀋷𐼰𠄋􈾿򏤎𓂿󠬋􂆑󏔆􇄠𰓼𫀀𲠃􀆏󯰇􉂱񯧸𙿀񏨀𒂰򀋧󳀑󀐔𦻮󟸊󲴡𡰮𨿯񟀅𐼠𲏼􂽾󰟞𓾯󿻽𒀯񏨈𘿐򲷸􍁠󯈖𣃱󿳿🾯𱇰𬼱񑋧𘁿򀇼􋃯򯐓􋿠񰼄􏀀𯸂􏄐𐐁𓽐򐟸𔄠򏰧􏃟󯬉𐽁񀫪𩂎򏳽𥾰𰐎􍀐󀿸𗂀򏰄􍾀𠓶𒀏󿸅􌁠񰨭􉾯񁀍􋃯􀈁􅃀񯫽𖿯󠸁􈿿񏧸𨾰𠈅𐁠𐐁𕀑󐔋𕁯򀌄􎁀򏰇􇼀򟨒􋀀𰬚𗆠𭓯𓁐񟣿􇿿󏫼𖂀򰄀𓁠頋𐁯󯸅𜿏􏿼𥀠򏜆𒿰񠋽􈾠𰤌𕸟󯬀􏀟􀄀𒿏󟴂𑀏򿻿𖿀𯜂𕀐𠌁𐀰刁𙀱𐻻𗀿󿐂􏿐񟻸🿠𰈇𐄀񟿶𙿯񑘉􅁿񏼀𕼀򿿼𒻠𿳽􏍠𞠂󺻰𐧽𫺠򝤆󷿢򢛺𙃀𿿻􍿿􏸀􏿠🳿𑿯򀏶𓀿󰤀􌿐𰄛􍁐񰗼􏿏󯫽􇀰𰃾刟􀋿􌀰𠌁󽁐򏜆𓀏󟰁𐿟򠌀𓿠񿴁𓿱񏴑󸁯􏿳􋽱𰈎𔂏􀃹𐁟󠔁􌿿򏼁􍿟򏻻𒾿򀋽𒁟󯸀􅁐𿰁𾁟񱸚􎁠򀳳𘃿󿨅𔺀񯬀𐀰𰓺􋅐𐇻􈿠􀀅􍁐𲛺𒿯󰇼􌿿򀬀􆃮󰃽𐁁񿷥􋁑󠧩󿀟񐄅𑼟󰛹𕁯󐔐􆾐𠟽𑵠𠌀􊿀𠷾𜸰򾔄􋂏󐨄􈁰􀫽󼾱򠳼􋿀𠇿刟󐃾𒿟􀄁􍿠𠀂𐀏􀀂𑿿􏸎𔁏􀸁𑁰񠐃𚀿􀘌􅿯󠜃􏀐򀋾􇿰򏨅𐿠𠛿􇀀𰄅𑿯񀏻𓾏𠯶𖿠񀜑𖄯𽧴􆽀񰃼𗾠񿼃𑁿󬿼􄃀񰋼􍼠󐟺󖀯򐀄𧾟􏴒􋾟򀴝􂁮񟻩񀉮򡇣󹂾󐈍𒿯󠃾𐿠𯻿𖿠񯻽𕁀𐋽􏀟󰟾􊿯򯣼𡼰򯷼𖀰񿼅𔂀󡄈􆀀򐔄􌂠𯬔𑁟󿔀𐿰򯓾𑇿󐗿􏼿󯻾𒀐󀀀􊾐򁄂𛽾𰟲𠂐𿣻􊀀𠃺𛂟􏿳𠁏𰔐􇿰򐇵𜿐𿣨𒿐񟧴􋳐񎄐􋵿񟔀𪄏򀏉𐾀𮿼􎿿󯴁􈾯􏣸𓾰񯷺𑾟򯿽􏿎򐄄􍁢𰛿𶄏󠣺𔃀𡤒𚾁𐋷𒁯󟼁􌿯󠷻𒄏􀓻𒀐𠠀􊀐𐋼𒿿􀓿󮁯񠈗􊿐򯷿𜃱񠐐𜽿񰈃𓁐񯴀𒁰򯣹初󟸎𑾠𿸃􌀠󠬃𑁏񰐉𫺟𰃺𞾐𐓥𞿀𱗣􏽿𰃶𑁐񰣹􍀀򠀂𑀀򀛸𘽯򠘂􊅐𰄄􍿰󀿘𩀰򰌄𠀰𱌆𘃾񿿶𠀠񏿴􏿰𿧺𖿿󰌂𜿏󀗧𒾠񀋽􍁏󿠆𑁏󐘈􊀿󟣱𣅐򀘈􊀟󐣼􇁿󠀉𧿯󿬁𘂀𐬊𑾠񯸀𒿠񟘀𓿜򠓽󷵰丽􉄎󝗰􅂏񱻻𗁟󏷽🁠񏟼􏂟󐈃𐁰񿧻􈽰򏿹𘀰񰋽󿁰񞰟𒃯􀴃𑽱񰠄𤸠𯔎􎼰񿷵􊼐񁃪􍿀𐛽𐁯󂣼𚾰򀣺𑿀񤟹𒆡𯜄􃁑󿨡󲽲򲤋􍾯񏯭𐳎󐯬󲿾񿬃􏀯򏰄𖸾󠈃􉈿󿫳𓷡񯇮􊄿򮤇🂏󱐏󯃾򐣺󼿰分􍿰󏷼􉀿󯠁𑀿򯸁􎁀🷯􋀯󯸅𘽱򏴇􋃰򠧰􄄎􀔓𪁿󟘂𕁏󀘂󫀯򱇽𕿯򐳰𫿢𐬁􎀁𐀍𐾁𰋴􇽭򐻩𐺰󑃡𒇞𮋢𖄿󏼀𕿰刀􏿠𠇿􏀏󠀂􊿏󰄀𖀟󿼁𙀐򠀂􎀟󰌉􏂰񟼅𝾏󐀄𒿰𐛿􌾏򰌃𒿟񟿺􃀰򟫼􊀯􀴅􋿐񐘁𩄞􏈂􉂰񟄜􏀑򱗲􊀰𰈘􉈀񯸙𯽐񱗽𑀞󠈁􋾯󰃾􍿠񰜃􏏀񠉈󼀿򎏹󞻟񌤔𼃀񍿷𒾞􀘭𖾿🴃󭀰񀋼􇂞󟴔𔂰񠰷􇁠򰫔𥆬􀜃􏃰🔌󲈬򱤇󩾁𱇹􈽰񟸊𡀯󟠋􎿠񯼇𕁟𰈅􎁀𠋿𖽮󟻽󲂱🷻􏽞𾻳􁅯󁷯􏅿󐟻􈀏󟬅􊂿򠣻􌿏򐐂􋀿󯨎􁿐񀜒𺾿񱐧􏁏񿬇𡅐𰷿𤇏򠈉𑾯󀀂𝆏󰓱􅾿󠧽𕀿򰨅𗾿󎠂􏀏󤇲󺂟򡇼𡿯񯨖𡂿򟠕𝾐𯬁􏽐𠃶𑁀񀃾𓀀񿷹􍂐򏻼𕁏󰈁𘄟󯴀𣿐񠣽𗾟򯔉𚀀񟠄􇀟󯰂𓀟񀋿􌁟󯣻􎁰񏬄𓀠𿫿𓁟􏬁𐁀򱐑􍁀򏋻𩿯󐐂􉃏󠓿𐀀𐀃􌂯񟰈𜽏􏤃􋂟󰌁􍃯򀇿􎂡𯫦𗀿񀧻𖃀󀓱􄽰򀬏𓅀򯻿𐀟􏬂𔀠刊􍀰𰋾􏀠𠃿𒿐𯿹𫀀򐄄𑿰𯻳𗄠񐈆􌀿󟴅􏁿􏬀􎽏󰈆𖀀񟬄􈽠򏜂􉿠򐏺𖀀𲿺𗃏丽󸿀񀀋𛆐񀇮􊁠񿬂𒿐𯫿𐿟򰀁􊀏􏠃𑾀񏴂𑀐񏸀𐉐򀄈𤾐񰌅􊾠󯳼𔂏𐃽􏀀񰣾􌿿󠇹􌂠񰐂􋾐򐀩􏀠𐇟􊀠🯵𘀂񰐊𘃠񁈐􍀐𡣽􍾠񟔅𔽟񠜃𥀰򀏸􉿰񠈀􄂯񰻳𐄏󰄅􎀏󐓬󢳐丽􎿾񯗢􆾏򱀝𔹯򿼀𕿰刀􏿠𠇿􏀏󠄂􊿏󰀀𕀟󿼁𙀐򐄂􍀟󰌉􏂰񟼅𝾟󐀄𒿐񐯽𑼠𐗻𐁟󐐃𑀏󟔁𗀀🌃𐿰𬴉􈂱򀄀𨁯󀳥􄻑𠗯􊀰𐛾􊃠򰛲𔀁򟋵𒾯􀀀􇲿񠟽􅉯󟈂𦇿󎇙􈹰𾷷󺀀񠋸󕿟򯇵􊀟󿰉􏿀🴂􋀠𠇽􍀟􀃸􈾰🴀𐿯򰈈􆄁刁𑾀򀬄𙂐񐔐𗾀𠈂𖿯򯼁􌀠񟐂𙿰𿷿􎁁𯰁􍿾􏷿𑂏򀌎𜃿􀬈􏃠򿜄𛅟􏛷𑁯󠄃􂂟򱛽􋁰򟘉􋀐񟼀🿯򿿴𕀟󿣶􀽾󡆻𔽎󏧴󲽿󯿮󩽡񠗠􏿟􀛾𑾰𯿵􍀐񐓾􈀟󿳻𑿿􎴁𖾿󰓽𑇠𠀅𔿰󯈅􍿏򠌑𒀀񀀀𒁯􏰊𕀠񰀁𒀯󰀄𓿐𐀀𑀰𠈀􋲐🰀𐿯󀻹􈾿񟿹𡿐󰇿􎀰🷿􍾡񯬈𜁠𿯹𘾰򀃺􊀰𿗵􍀰񏻰𓂯󟨁𐄿󾻷𓃏񰄜𠽐򯏹󯾝􏷓󬁞񯸚𻺎􂆴󡲀󳯭􇱍𐴕󮼴𠣻󰬬򁟷𣺠򯃅󞓛𫄌󋃟򽃽􏊟𾂶󫽯򭴞󮂿񅛥󛀀򯬆󶂡򞀟񞅡󞟗󌹃𢸃𗿮󞼇𕄜𠓩𞶿󏼕􍅽򍘸􃹁󟠞񖷞󮛿𓁠񟈒𜇠􁀊𕴬񟔜𒾯󾿙󏼁󟿯𳀮񿸇󭰀𿳋𶷀􀼢󕿢󽧗󗹣񍃼􀪁󱏹𑓐򎗇󎱿􀈐𩇝𾀃𗧞񯋠󾁞򽊁󩺛󰫠󕁒𬿚🰀򬤷񅺠񐃋𢈾񾸼𒽎𫏁𦹠󯤝󡱾򓖙󱲍񿛹󩽺󞼉󵍿𰶲􀊂򝩿􅾰񙘎𝎓𑀦󼈠񮤦𘼇񍻍𩀢󬴓𔳆򤄞􊀱🸐󊽎񯰚󳑁򓷆𦋌񸆼𯃾򏫆󾂰󠛯񆂿򭣧󲇐󁻿񀺱򎴔󞷞򛏧􍷞󿜓󿽎򞤈𝼞񁭊􂤏𑸿􅃏񞘐𜈀񵐐􃶪󭴩𦃝򠫝󙹆񽊳𴀞󏜀");
static const Tensor<48,48> layer404_4(U"򨡒񻽄𷘻󷇇򠯠󕔧󏒜񘊿񴷨񣴘򀺛󴜆񇏴򛼹񎐿񌖾񵈰𳼜𶆃󹍹򔏞𰣇񎈶򳠾􍫎񳻬񧹳󴲤𙏹𷲯󎣣񢴽񨟚𣹒򇓓󽑼󚯯񐓎񏮳򾆾򕛉򣹑󼃄𞟄􄯦򺞘󏃋𸈿򔭋񃽷𙄓󱝼򏏯񡘛񏦪󬞾🌺񓻧򴎋󼶲񏯲𦡊񏽸󉨿󎦒񋿴󾱻󺇳񨯴򼈗񏅹𹼾𘷯􋶮񀎫󺕤񦯰󑺹񋃉󔴻򮕕􃭱𧠃󂷙󵎸񵊤񋧣򶀻𭤹󣯟󀣳󇡮񸎸񸸾񋰳򣨻󗿚􃬫򋗣󊴛򅎼򶦌񋲀򤌻𤲉󳮄𲏳󃢼򕎲􆁘񋱣򄤻򊬥򃯌񺣳󌰭𻎱󲌚񋗰򊐻򟅔񣮮򢪣󂻂򃎴񂺲񋣸񩔻񘷦󳯚򭔃󉟨񀎰񽄨񋏣󩤻󒥉񓮣󺫓󆰜񄎴򉐼񋜈𛤻𙟔𣮽􉊳󋽶񴎿󭉣񋉂𨜻􈣇񓬿🄥򏚁򪫴𙂼󗀞񔛸񱵐򢇨󶋲򾫤𓀣񿘏𸆘󋃉􋱁򁳤󁄑𔤂𳻊򤋢󸂔򐔜򾴡򢰊𿳀񞐐򽌐󻸠🝮򏋗󧂾򢏻󽅃𼗡􃑽󀓽􍁿򱀣𮀵𓬅𔃜􁤍󻀞񴛣𺯁󂣅󻱋򌻊񃂳򡙎󯄑񲸐󭋮򲛃𤷞𡓺𐾡񀘏񏈀񯳰𡂞𐄖󙎝򎰏𐻟􏗒𮿒𭛑񉈃񾣿𰇔򳯺𲃾񴈭󫺞󐧠𵃽񍿴񟽅𰈉𱬼򁝒𜅏򮧷𩼾󱐔𒭀񭏾󱋭󼗤󵀠򿓯𧼍񯣫󗂃󱓶𷿟𯫬𒃮󮿫񉾽𯿭𣼈󽈵𢋐󒜼𔾯󁠅𕁏񛌈󞉟𠷏𧃂􋫊󳇺𐤆𚺟󃌾𜼞񪼨𷄛󎟮􅸑🈁𮊟򞔈򳃐񑃣🾪􋜗󙃫􎘬𰃌񢓾󥆴󾫽𙾾񭼗𐐮􂓆􌿟򂠌󽽟򀗇󶶁𕰘󿀀񮄮𒽒󐠁񈀏🴵𳀁񐩜񋂠񐤄𑾱󮘦􀋮򱔚􁃝󾫻񆄲󳓵񷻰񽐲𰺰󳰋𼀾򢌛􀱊󾈣𓰣󾯤𔀁󓠄󳃎󞕃𲹛𐀣𮎂򵤱񣖿󌪧𒽏󯐂𖁉򱖝񬌯񡤪􎰀𱰐𥍲񐣰𥸰󎛘𖺝򭘃􋇁𠨚𡌐񌬋􊉲𿇤􍅢𳕗󍂁򱀊𶼞񏌧𝄢򕿨񞾐𧣻󖋮򀟸󬻟󳿺𴑲򏜂󻌯񂀢𤌀󀼈󰎖𑿺􅄤񐻟𹺱󒨚􆻦󒠐􇄫󜾶𛎽𬧪􂐰񿰻󞺐𚿡󵂄񢫼􄃠󢄒𜹠𱎿🿡򤣛񆆏򏴮򑿞󯀓􉆟񐜞󶼎𭗤󺽡򡧵𹊕񌴈𵺻󞧸𚯽񽫰𵇏񼼄𴈊󟰼􀃁򐬓𚆍񬿪𰩄𬾾󄍇􀇌𶼢🰞𩏑𮇺󾷒󣒥𪃑򀈡🐝򎌏𤈢񯏠􂲍𐷳񃇀񀫄􇶣񒪼󴻀񫬞𥌁󄔾󼷊񀤤𔭏󁖭󳇮󏓁󯾠𾶝􉿸𯴊򑅳񃀅􊐂𖌼𢊌󮈮𦇂󍔒𝂮򯒘󡺂񢄟𘉅񻠺󷺎񯴜􅇎񯝕𷃴𡤩󼈝󐸀󱽝񡏵𳵑𑠁𼂁񰫨񀉭󳔦󬃏𱨐𙿿񰄷􁊁񺫐󧋝󚕋𥳯򢜑𨃻󨤊𤇟񜺛󽑱򇯍񁷲𣛭𻠓􍿬􂔍񭾁񍨴񢜊􎰌􈗌𹾲󽨇􎽁򲯱󚰝𿯴󲆟󒬚𾁼󟯦𲉿񤺵𑿭󴤪󽸲󁿒󷊴𞷔󡐞򠔊򑂼򗿺󱂿󜸔󸅡򿓷󣅾򠅘񂂅򶠋𯍍񅻢𰶂򞐉􏼞󕿮𚂔񚰢񂸝򵌀𮹀񠵟󕹚󠋬􌐉𰬚򞪟󎼙𵓵񂿝󿼐򽫤􊾫𘼄󹑬򓜇򏷚򏷢􄺎󞻿󱅏󯴈𐊐𓌢󧋀󥜇񇵲򃕝𜇽󡔖𜇎𬀎𞶐򟡆󤷽񀫚󥁑󝬯񊚜𒶁􂴡򌠪􆆾𢟪􅜀񯈒󘧨𭤂𑸍񡏬𢊩򱀖򑃏􄣏𛀃񀫑󧒏򵧿𔈑񘆁򕿏󈅝񼆾𗿯􄾑񪮁򁮇􁀤𻷅󽨺񆒒񈭿򑟼򢧴󃅲񑸈򳉌𴰄𝃠󏴼󽽭򟟷𻸿􏟜򑃒򆼁𒘾񢯲􏍬򠾾􈌁򞠥𠻁򲐚􃅜󎧹󩁓𫯛󧔵􀌗񌾔󯴝󚠒󴫍𛋌𬓦􃎰􇿳󲯠󁐌𧓂񨇝􆌀򮚋􂂾󐬎􅁿񑔺򑹯󾬅𬊀񻭝񈊎񁠙򧿲񯐋󜼝񯭝񬄟􏊹񄿇򗷣􀿌󯏦𶼠𒰫𞻡򟮯𧫍򣓔𑞰򝱚𐮟򷿼𸻀򎙯󝃇󾫬𼹎󂷲􆱃񟻳􆼱򮃝𜼎򀐊􍶑򂇿󘸱򣃵🐑𱃛򦸿𖛥򑾏񱸶𶚟󀟚􎁁󂩂𦍐񱗴񆅟򀧞񕄯򛸂򏈱󨆷󌉿𱖫𴉌󰖥󿌍󿛴𧹆򏼌󽄀񽤓󷾝򟟰􍺰𮣪𓃿񭓝𷟽󔳲󖌔񯣡򏌓򴡿󬯻𑬍󹎟򞋨󃸞񁄒󻮂򁇘񱬁𓔂􎮑񁔊𝰾򏣒󄰌􁓥񥎰񠴀󝅚𜿥𪂠񀏬󞵣󑪗󉊌􁢢𾿭𱈠񄪃񿖕𬇏󢮂󤐠񄰫󡔁򗿷𗿱񠗢򭺞񷜀󆶀򐈖󿅟񟍝򵇊򼎻𑶤򰗥񛁱񿨂𗽿񳌌򺏠񮉩𡴃񐣥𙄾񄛴񴻎𒟍𓿂󄯿򮪠󯄦񛀾􄑒󉸾񯀋𫐀򟌆𨷢󭸁󘃗􌻹󸻒򽫯𼁛𜛻󵺀􀻪󳇄𞽅𙂀󯛑􅦰񯘴𒚏񑲳𑂯򡬀󼃭󛣲𲄡񟳊󏍏񮻭󳍎񟟭󼿟񍈴񳈟򁷭􉹅󁽐󹵏󱝁􆎡񰻭𥼲󍨡󤄠󐕗𔓟򂷑𨺪򯻄񌋲𣸊󦵳􂤛󙅜򎆬󷹴񿓜󤼤񏓻𪉠񠴑󶂡󁄆􃑢򂣪􌀂򯈶󫿠𦓢🋔🈆𶎕򒐀񗊀򑬯񉊰🽿󶄀򰷿􎃢򌸪񁻍򀼐􏃂򭌣𚅒򏓯𘈁񜜄󲀡𯯽򏺑񞔇𑻌󱲠󯋡𯈋󸃡򰴅𴃢𰭀𯻟񮳸𔅻񍼭󖊾񏀊􍅐􀅿󠽌󜐕𳻎󱚻𚙡򄐋􈳠񮇼􅃠񡿨𠓬󄜦󻙐󳿾􂧯𣝆𸽱𐓁񚺿􏤁򰗝􏜃𬔏򎳅񋐝񱅊𦄑񑋸􆻯󣄼񿴍𜓾󪻠񧩓򑹂𡟏𜹰񲃭􅀾󝄗󢂼񱴄𪂌󎝌𣊽󰫳󳽁𐌆𲾼𴃷񃶏󬨖񑀮򵐬𧽔򀘁𥽰􄌊󲴯󹇺󪹀󼫋󇎣񯇞󱆧񲗲𑶍񠬀󯼭󍑄񗈽򰈱󷃰𮏎𮇯󧿉􊷏򲥿󼾣񾇩򧅱񿗷򑾀񏊧󿺐򟳣񧆰񡬤𓆜򱲉𙵉򻩏𤓎񱩭󲽞󎬨𲠞󳞁󞽊񏳙𞄀񵊁𩼠񓬦𗼟񒈽󊊡򬯬񎁀𑗰󋺡􉧇𣏳󑍺􃽌񼠑𖇰𿠄󦭭󿮜󗭻󰿋🵟󀐎𚀝򴏵񄰰񠐾𤇿򒏻𥄏򲹉𭈾𾴢𚋁񾷳𢀲򢏺󎸗􄌘𨁗􀀀");
static const Tensor<64,48> layer404_6(U"󧿵򃻲󢀳󶛒򲰊򯌨񏠫񳽀𨗽󋼦򕄼𘴠󰏙񝑄󎑟󟸾򒳠􄁁񒤻󯍣򃯷񪴞񐾰󲟀󨆪󻸆𔐌𓬩󌏽𻁿󍆙𦘾򴫤򼁅􏩓􄟳񲏼􋴼񐯑𘆿􁆬𳽄򊞳󷮑򋐆󇗕񏟾󛌿򥸫򔀠󩙓􋻥󼏸񤫂񐡾񪎿񗇅򋺅󛉃󹇙񾐊񣾡񐥺𔄿񈟦򳾧𱔜𒕨󇯦𳇝񏕊􋘾󐗚󃼊󙕴𒏆򔏺𹡀񎄮󈀽񵾴񓸂􄅃󺵦𲏗򵗣񍤂󑜾𾊃𣵋򀀳󻒒򒏖򕅌񍇔𺰽򒐖񣲈󋐳󗈢󜏒򚇊񍡥󁄾򷅾󳶚򛧃󤨾񇏧󉌬񎕾𦤽򟭽򓲉𷀃󵲽򣏜񲀛񎚟󆴽񔌤𣸚򓘃󸹳򆏚𔃾񍱱񎠽񞸘򓶎򮡓󾪫󧏚􄯖񌼸򮬼󫄵񃺟𣔓󸗉򗏏𜭹񍛭񣼽򬟡򓴛󕧣󦤹𝏂񃐗񌽂򋐽󀔸󃴂𒿿􀀁􎀀𿼁􍻱򀀅􏀀𐋿𔿟󿻿𒀯􏷿𒀐𰀏𛀐𐜄􊀠𞔄􍿀餩􎀐𠘄𔾿􀇙𢀰𐃾􍿠𠀍𐀿󟼁𐿰🼂𐀐򰰀􏄀򐜀𒅠񠄃𑀐𐇷𓀟񐄁􏿀𐧽𐀀𠗿􏿏󠀃􏀏󰃾𐀯󯼁􆀠🸆𓿿􏼍𩀰𐃿􎿿𠀁􍀐𠏼􅂠𐈀𓿰𠀂􊀏󏼀𐿰񐇾􏀯􀜄􏀟򠏾𖿽󿐂𑀐򠈁􏿰𐋽𕿰𾰎􏀠𐀁𐀀刃𒿰𠀀𓀠𐋿𑀰򏼀􇀀񀄃󽂀𿸂􋁐񀈃𑁰񯧴𗇿󿼁􏀏󯻿􉾀񀄀𝀟󿨀𐀿􀌃󽿠𠈀𛽐𓴍􍁐𠄀􍀐𯸂𑀠𯴋𗀐𠇾􍿿􀃷𐀐𠰀𐾰𯻼𐿰𿨀𑀿􀄂𖆀򯴂􋿟􏴌􉀯󟼃𓀡򐸀􏿯􀘀􍁰񀄁𑿰񟳿𐀐𐇾􏁀𠇺􉂯󯸉􃁠񀇾𒿿󠄂𒀟󯼁􄿠刅𐿰𐃿􍀀𐋾􏀏󿰃􌀏􀗿𐀐񿼃𑀏񁔀􎀀𐇿􏀀𠌀𒿐🴒􎿿󿼃􎀀񐐀𒀀𠀁𐀐🼁𒿰񐄁𑿐𐈀󨺿󰃽􏀀𠫾𐀟􀄀𔈾󀌂𐾰𐃿𔿰𯴃𓿰🼃𐀯󰃿􋿰🸁􋁏󮨅𖿰𿨂𐿀񀇿𑿟󯳺􁀀𰀁􋿰🳿𑀿󿠁􏀟󰃻𑀀򀜁𐾰񐌀𒿟刟𐿐𯼄􍿿刑􊀣񬯼􎿿􏷿𑂀分𑿯􏼇𕿠𯼃𐾐𯿼𓁏񿻵𛀏􏼁𐀀𿼀𓀀🸅𞽰𐀁􎿠𐇿𘀟􀄀𑀏󰃾􊿰🣼𐀟󠇿􎀏󑟾𐀏􀈂𓀀𐄂𐀀򀯵𔀀𐃺𐀠𠣿􍀰𯸀𒿰𠌀􏁰񐈁􃀟󟸀𖿀𰌁𓀠𿘀􎿐𐀀𚃟刘𑀿󐇾􏿀刃𑀐𯼁􏿯刟􆿯􀐃𔾿󲏰𔿿􀃿􎿐🸁𐀐񯻽􏀠🸀𐀀𠀋𑀠𐇿􏿰𠇻𐀏󐐁𐾟􀘊𑻟𯸀𑿐𰄄𐀏󠇽𓀯񡰀􍿰🼀􏿯򠃾𓀐刂𒀯󠄃𐽀𠀈􍁯刕𚀏􀀂𐀀򀃿􍀀𰔀𙄰𠈀􏀐𐇽𔀐刃𐀟􀄀𒀐𠄃𑀏󐔃𘁏󎜁􏀀𠀀􌀏􀈁𑾯󯘌𐀐𐋿𒿿􀈁𑀐򀀁􏀐𠌀􏽯􀀀𓿰海󿂀𐋾𐿰𐇿𐿰𐈊𑁁򠀀𐀟􀄁𕁟󿻿𓿰🰁􏾏􀋰𛀟󾸀𐿐𾠈􎀠𐀀𐁠🿽𑀀🼒𠿰𠄀𐀯󿿸𐿠𠗿𑀠𠄂􏿠򏧿􏂀🳾𐿡创􏀿􀄃􏀏􏼀𐿏񞴁𒀿􏴁𐿐𠄀􏿠𰀆𐀀񠀁􋀯󠃬𔀐񠋦󻀏􀀄𐿿󀃾􌿠񟷽𙾠𠈃􏀟􀀅𑀐🼁𐀏󯴀􌀀𐈂𒿿񐄂􎀟󀬀𒀀𯼁𐀀🼀𐀐񁨏𐀏􏼃𑿰𿏿𔿠𐃿􍀠𰌀𑾿󀀁𦀏󟬃񈸐🴀􋀏􀛿𑾠𯳾𑇀򰇿𐀐𐈁􎂀𐋿𑿰𰈀􎀯􀀁􉀐🼀𐿯󠼔𔿰𐈀􎿠𐄃𐀐񰇹􊁏􀏽𒿰🸀􏀠刁􎀏򿴀􏀐񰀀𑅐𠐆𑿏򯨂𐀰𐄇􎀏󿼁􌀁񿟾􎀠𠃿𐀠񀄀𓁠𐀀𐿰刁𕿿刟􋿯󀇽𠾰𠀀𐀏򠄁𒀟􏸂􉀀刃􏿠𐄁𙀀🴂􏀏󿼁𐀀𐌅𑀀刂𐀟񠰀𑀀𿷿􌀏􀋿𑁟󿬋𒿯􀇾𐿰𰋽𒀏󏼀𑿰𠀂𐂐򠄀𞿐񏴃𛾰𰇽􍀏󐻺􍽏󀄄𓋯🿽􎿯󿸂𑁠䬳𕀟􀌃􎀐𐋽􅀐𞿿􅀠񟃯𑀠𐃿􏽠𐀃𐀟򰃵􂀐𠇿􎀏􏸀𑿯刟􏀐𐃿𑿐񰐀𐾀𠄇􏄯򟼁𑿰𰃼𑀀񠈂􊾞󠘁𑀐𯴁􏀿𯴂􎁀𠀀􏀏󟼁􋿰𐃽𕁰𿿫􍿰𰋿􏀯򀄁􋀿􏯽󱅰𯼁𐀀𐇽𜀀񯴀􎀏󠀂𖿿􀛿𐿿񠤃𒿰򒤁􎀏􀄀𚀀𯼀􎿀𑃺𔀐𯼁𐿰𠣿𒿿󰈀𓿟󰇿􎀰𠀀𜀠񿠃𩻟􀈁𑀀🠀𐿿􀄂𑼿􏸁𓀿􀄂𔁐𯼀􍿰🿽􎀰𐄀𓿯􀐂𓾟󮬃􎀐𿬀𐿐𠄉𒿐񀌄𺀐𰇿𔀐🷺𐿯󰋿􎾿󰀁􏀀񯣿𐿠񟫽𔂱򏼂􏀟􀀁􎿯󿼃𑀀򯳾𓀐𠈀𐀐𐈂𒀀𐀅𑀀𰇾𒁏􀄁􌿏󰀓􆀐𠄁刟𰄀𑀐𯴂􋽀𐄀𑿐𐃾􍿠刃􏀀𠀂𐿰🠂𐀀񟻼𑀀򟘂𐿰񐃿𛿠𯫿𓀰񁐋𑿿􏸀􎀟󐌁𑀯􀇿􍀏􀃿􏾿􀈀𓁯󀫿𬀀𿸀𓀀𯳿􏁰𐀀𑿾𯼅𒿯󿼁􊻰𯼁𒀐🬀𑀏󿿼𒿠🜀􏂟󾈙􏾰𐄀𐂟􀃽􏿠񐈞􏀟󰀁𑀐🴃𐀠𠀀𑿐刁􏀟􏫿􏃐𠏻𐂏󠄂􎀏󠀌􎿿󯸁􍿐󟌁刟󰋿𐀐򠄂𐿠𐀂𓿰𠀀𑿰𠃿􍿀𰈄􉀠𠇾刟󠋿𑀏􏴆𗃟􀇿𒀟􀐀𚀀𿼄𑀠𯸁𓿰𯬂􏀀𰀃􌀿񟨁刟􀇾𞀟􀈁􍀰𰳵𑿐𐏹𐀀𐜁􏁯󯸀𒿿􀌁􏀀𿼁􊿠򿷽󪿠𐔀𕀀񏌁𐀀𠈊𓀎򠄁𐀏򰈁𓀰𿻾𐿠🴀𓁀🴊𘿰🸊𛾯󟐷𑿠𐇿􏽐𯿼𐀰񏻶􊿿󰀃𑀀𐄉􏀐🷽𒀟􏼁𒀟򰈂𐾰𯴄􎃐󰄁􏀟刞𑀀🸄𐾰񾔀𑀠𠓿𑁟򀄀􎿀🴄􏀐񠀃𛾠𠃪􎾐򯳴𘿰𺱬򵦳󊾜󋥷𷽗𘶺󨆡򵧉򺩫򑕛񴰑񯖶􅡙򲕺񂺊񺙾𹬹󃚿򳡟󈽒򿃨𒽞󰇥𨈟򉤧􇶞񮛭󶻱򎰖􌂭󱜑𰅑򎐑󸋏𢀛𧶠𮨭򪊡񎿻𴼯𮃽􂁿𡨕𘺤𯫥􅽠🋵𜽠󏸅􅃐󡐈𜻐󏀇󸅑𢓩𒺠󱑂𖿾𠛦󵌭􎟞󴄁󲸾󎸮󎣩󰺎򂓧𦸡󒈙𪇑񁋬𫹿񮸕𦲞򱋴𤂻𲇨󺂮󾬨󹻞򎨌𯆡𞋮􀻞􎫮󿇯𱇭𣃱񑌚𝃿𱏭𡾡𡇙󷃿򱛧󟅿񒌄𩈛𒐘𷈯򝗛󿈡󱰦𵋂𑳔𫹂𾇬󮹭󾟨𭸲🀑󳸴𒗬𢷦񣋛𹉟𲄣󞉲𢔠󳵽𭬪𴉂𡸥𱈭򂗣𲷭􍷝󬸞𱿟𰾳𞇟𩇾񑫟􀏽򡰹󤍓󫌻񅋃󽎭󏸣򒭁񍏣󳨱򼎭𲻏􂰍𫣚󠏌󳧣𬰜򔹊󶉜𑡍󓊧􊡿򏠗􇽿򏠘𸇡󣟷󗽿򏟷􈅴򑟸𬦁򑠘𨅿򑟳񇦁򑔷􉩿򑟴󸅿󨤞򾭠󭸉󠐂󮌷𛞮𓻎󛿚󣵺񣓅񎜑񣗹񝊠񂯲򡧯򱖢񭗰򐫌𜊪񟀇􅼒񞻶􅻰񁄑𒶟򯏰󿻏񏘘􍂯񐬅𡂁𰔉􁂿𑃿𞃎𾣿𑄾񛼐􆷽󮏦񁸎񌧱𛽣񴃔󢹮񾧖󫷠󌘦󦉣󑤨𠋢𞐡󹲌򁄗󶅳񟐗󅶂򼫽󡄠񅣵𢻠񍀘𩓺򀸋𑁀񐘔𹼮򏓲𣿞󏃢󶂞󐽎𭼮󈇹􋊾󾿙􊅫񂂽󋜺󜂯󇍅𕽶󧰌񛮼󔰌񆓌񉩔񳁅񍍓񳦸񎯾󍩀񋡊󃛊񄾨𤇎񄟱󱾙𹊷𐇳𺮘𧽤𛇁󴼻񊉧񫩋󅠝􋯻򰲠󌠖򏟿򽽝򪠐𮱑󸲦󠾆𤂞󁌛𥋚𰣶󁕐󱗽􊇀􀤋𬻐󯟩􋼰𯇸􎼠򢜮􈽲񯓰􌿙􎷳𠀀");
static const Tensor<120,80> layer404_7(U"𢟘򛿜񘕃󵤀𞯢񈦻󌪄񳼾󬂸񃰇󝻣󿵱󪏨򧕺񎢒򐢿񨆣󻺯򩂣􂪟􎯭𣄦󏏟񜨾𘇺󻻟򷹳󭱬򼏚󶐵󎱾򹨾򛨉󫿇𢪃󵠤򨏯򲆞󌄻񇶾񰼱󫺙򾗛󷿡򪏠񱸃󍗭񇚿𭾄𛹭󀚫󎭝򊯗񚔹󎇡򑖽𥎗󃼞񞎻􀫪񙯿𩳁񍨪񻒾󞝼󃿴󥓓􄔝򡯹񯫴󌔣󿨿𹂈𣿩򽫋􈡯􂯂򉌷󏍘􊎿󁜠󄀈𗁃􎉬󏏪󕕵񏑎򹼾􂱩󋴵󅆄𒓂󊯴򁹻񏝷󗞾󍇾򃿚🥓􏢕򮏾𙕖󏢿𙚾񓄊𳹆򽜋󻉛񪯾󬣏񎻌𧔿𻒸򻻀󵑓􈢪󕏥󥬛񏓫󂐿𫕎󳴵𤠣󤳬񥏠𪮭󏙿񑞼򌑡񃳟𿀣󘈕򄎼񊜷񋮕󁨻򁾩󓬀𵌃󊘅򭎿𾄭񋨚󧬻򬞴򳭟󚠳󋶆󝎸򆛖񋜻𽐻󟗎񃯨񐡣󊣗򡎸񥼹񋃣󕜻񧩠򣱣󗞓󋓷𷎱󃥑񋘫󫈻󗽶򣭋򡎳󆽄񝎴񶿖񋜞󡔼򧍧򳬙򳞓󎒏󕎸򞣖񋫯񲔼󅜛񣯩𜩳󜹄򚏍򾮌񌀪󞐻񆭥񓲭󎣣󐓀𜏌󶖨񌎳󑈽𶩵󣲌񏆳󜶒󙎽񦒆񌟙񉸼򷓘򃳯󌠃󙘷󕏍񽗧񌞎񍠼񊏣𳳞򚣳󜭒򝏇𢷲񋫳񡀼񉪛􃭡񷐳󞉃񘏌򆏙񋉛񚈻񙉛􃬡򺦳󇯂񟏂򷞓񋅩𺸻󖊮󣭊򊵳󂞦򹎻񍘞񌎗򙸻􏵕󓰛򦡓󏪬򶎵󭄐񌍗󴔼􃀮􁿵𕷰󒬪􉃟񀇶𑷜򮌇󶸡󡛺𩱀򰏼󢺱򐸎𩿠𱘈𒀑񐨃𔾣󠈋􀾠𐄁𒹿󿋩􆄯􏸒🼟𯇧𕿞𠌞𛽾𐈎󤁰󛤅𔠟򯿭􌠟󝿏𑿿􂀄󄁹𱨘𗂸󁯖𘿲𒇩􇿿񰠃𠿏񀏽🾿񠋻􎾯􏨄􌂟􁣽􆀟󡯽𖿟󠫽𕼟򯸀𑂀󀇻󼀁񠐊􎄠󁬛𠀲󯐘󿿂񢀁𛃡𰯗𓬢򎜟𜻠񰄃􂀯󰧸􄿐󟤁􉀾𰛽𕁐򏴀􎾀􀔈􇀐򯌈󶿠񳰊􀽀򀳻𓼞򠫳􋄀񿿶𑂫󳳋󱼰􏬋𮼬𮀆󽿁񍟳򑽯􀣽󱺮𾓝𤹾򰗾𛾽󀨇𛻃𱿸󻀯񟼁𚃐򡼡𑹳񰰌򑍯򶇆󽹕񮼂󺸠𿇶󧿲𾣒􁄡񼫦􌾞񏇽􃅒򣟹󥋞򭛺􌃟񐧛𾌯󿗸𝿎􏇨𔂟򀄀􈹐񟠆𝾯򰌅􅽮򿠍𲄿󐳫𕀠򠧾𧅟𯯼𒹱򽣾𔿽􀄙𐃐񯿻𞂑󰘓𢾮􀓧􊴑򀧭𔋿򯘂􅻿󐐍󱿐񰸛𓂢񐐅𛽿󐗵􌁟𰀀𥂐򰔏𣁏󡘌𗽿򐓸𑺡󒰆􎼮󿟱𜃫򮯛􊊾𭻳󼾠󲼊𙽭񎛸𓹍𳀁𗼯󏠊󟽠󳴘󫿰𿬂􃂑񐘆􏌌𐓵􎁯󟼄􎾯򾨜𯿐򯫥𷵀񡸝𘽝򐨊􇉿𰠗𘱝󑠎􍇱󾴔񄽎򰌅𺀏󂅎􎄏򟯰􅽠􀬀𳸠񱗺𰿠񯻡􇻟󀳰󸻎𰜈􎀟򏿵􆃱𱀉󻼁񟨕󛄏󝋫𓄤񐸎𙽰񭟜􇁛󿔛􋆰񱐊𗁏򰿾􅼾򬔌𙽀򏗢􍻎񎘏󶀞󿠁𐀠󿼌𜿟񐃾𓻐򠈅𡾐񟰆􌁀󰨅􅿀򀣸𦀿󯨆􉁑񯨏𑿐򐋱󲽐򞓥𑻰󏤈𲾠󿷶𔅏򟯰󣹛𮌋􌄾󐯛𡁎􏰣󿿯򠏽􊀰󀛿𠽯􀤇𗀯󰏾􁽐񮘝𙾀󢼎𘄠𞜊𕀲󠫷𔲟񠷾􆀿񠌒𑀠򐌈􏁿򠨀􎿐񰓶􈿰򏠅𖂟򯿵􌂁򟈅𝾟򟻰􏁁񿴂𤿀􀄂𥺏򟿼󻽿󝼌󭿐󯃯𗼏􀳳𕿟󟼂𐿐󠋽􎁡🸛𑃱򐟵𙁠񐓿𗾁񟤓􎁟򎘏􊇀򠛻𡂡󾣬𧀯񎻧𐽮񯰀􌀜􏷷􏉠򏻺󵆀򯣦񆽑󢟻𯀰𯳺𛃡򯼅𒾠񟸄􅿱񿧏􃻯󾀋􁽯󎧻􍁟󏣝󧄿񟇫􍺾򏻰𒂏󟯷􈾿󟨂𓽯򐐂𥾏񏳺𕂀񰄂􄂐𱯨𾂀󠀋𣽯󿯮􆿏򀀈􁾯򍿶􅾀򟯻𕊟򰌉𤾰񿯶􇄡󠜨􄁀򟜖𑈀𠳵𠃎񁜉􇁠򐫘𙾁񠈁􋽠󰔃𚿐򠗻𑿟򁫨󰀿󱛲􏃿󀌂𓽡򿟻􏽁𠔇􆿎􏫽􈀐𐜍􆃟𐗴􃻠𮄙􎁑񎠆􇿰񐈓󽻳𭧸𑀐񰈌𢾯􏘄􃃽򡇷𕆑𰀅𞀟􀣨􏀀򏼆􃂿򟛥􃾏󐟷𝻀򐬃􈿿򏷶􆁏򯳽􍀰𠜃𖂏󐓸󿃟񰈊𑃀񐏞𔁀𢯿󧿟󀋷󿿰󟧾󷅁浩󵃿󐃸𦿰𐋺􄿿򞣪𛾐򠻻🿟󏟰􄀁񠯻𙀯񾏪􃅟򟼅󨾟􀋽􅾠󟣽􉂮𠇺🼱񏯬𑁁𡀇𾂱󑈅𓽑񐼈􊽼򿧻𓽰󀈍𜁟󐗯󿀾􍏺􍽏􁗼𒀞󐀕𗾰򠀃𙀟򀗼􌅰񠋽􌃏򐣽􊻯򿄔𢀿󿠋𘀀򐀕􈻒򢃖󮄲𐔒𠹟𯛹􀈰񀸗𔾠򠨍𛁐񁀅􍽰𯃵􋿰𐇽𐾐򰳽𖁟򀳹󞽞񌟺𜄴򞸌𨅽󑄂􍁮򑳥󄸞򯈢󐍐𡳸󳸐򀼪񉃿󟆿􄃟󑛽𚠱󭤞𘃯񮴊󸺯󂤫󼋀𣇘𫬠񲋆󵼯񰏵󿶟񰬋􌂁𯔅𔹟鱀𒽡🄂𑄁𯗮􍁏񑧶𱻯󿧳􍄟򰳳𕾯򿰎􉀱񠯿􊾠񠇵􎁯󐇻𓾿񏟴𘁠𒄏𚁰򐸔𘁞򯌏􇃏򟬃𛿐񐛬𓾞􏰇𡿀񏸁𔃐𠣳􀽏󀐂𘾟򠏲𚃀򿼫򑂟򠤤񀈁񿧹󼻀󟟿􎆟𑀏󩾐򱠰𝀞򐄃🀯󰀅𝃯񏣿􍿯򰃹𘽿󑔆𐅀򰼏𱿿󀈇𜾟󿴤𕺑񏷹󽀿󐓿𓼂򰔗𯁡򑌉􊃲򏧾󺿏🼄𞂯󰟾𒼐򁬎󥁯󍌋􌀟򎟤􉂯󐴌𒻯񏻾􀀯񟳥􉾐򿫾􁄏򿼂􎿀򠋪𙂰񀐂𗂐󯳿𓿾򁛯󶃐𑬄󯀀󁀋𥾡򎸌󼹠򀈁􇁿󏰀𥁾󬷶􊻐񁃾􈀯𰌂𑁐򰔀𦃏󐨨𦿭󒨅𔀰񠬂􎽿򾰦𒻠񡻴𽽯򾰔󿿟󽟬𕻾󟫠𓁐񏻺𵾳񿰅𬽀񿏶𑼐򒯽𙀡򒻴􏈿󐗺𝿼򠀔𔼟𰫲􎿰򍨃􏿐􎋮󽽯򰗻􂃱򰫶𐀾򽼋􂀞􀋯𕈰򍷾󷁯񰃴𓿿𿬃𢸾򮳱𝾰𰄅󢀏󀠤𐄿򯛰🻠𠜑𔃯󾣜􊍂𑃹󡼇􌲼𫮐󨓽𠨿󛳯󧔥򷾛򴟼򎂪󞭘𠇣񟟷􈄸𗵞󏌁􍆒𞳼󺿳񡷷𴸿񀳺󿃮򯠜🐎򍫭󩂿𾸗𗅋󻷙􂢲򿔔𦺞󂛯􊂰򠨗𢽟􀿹􀽟򜨣􀺟񡘅􌵠􀈔􎮳򲴊񃀿򰠕󸽾񀌈𝿡󾰟􉻱񿫷􁽱񑛓𙀀򾳷𶽮򾋦𞁞𠇨𒂠𯴆􍿏𑧻𙿠𰯼𖁰𯴀􊿞򿀍𗺠񯰆􍿐𠐌󻻡𠘺􄽿􀓽􍂰󀗿􍽯򐔆𞼯󏼈􋼯򯿻𑅀𝻽􌀏򀛯󻿀񰨉𗺞񰌂𐿐𯴄𔼯󐈂𙀏󰋼􌁝򿤍𔾀𐄁𑽰𰇺􌀞򏇩𮃑񟜄𕂐𯬆𚉲𿄙􀂐򀘎𐿀򠻱𓺡􏤋􋀟󟧷􏾯򟸌𖺰🸂𒿑󟜍𒼐񞼃𣼐頋􋂡񐷤󾀯󿿼󽀿񰄆𣃍􀟶񎀏󾸙𞿭󿣺􋃲񐨋𚃰򟨀𥽰򞷨𕿱򂜆􍂐񏇲𒂐𯗻􊽰򟼃􎻯򾤇􋀐򟄈𒽟󏓺􉿰􀛸𚃐񟼂􁁏󐇤🇏򟟷🽰򞃹𝁏񎿶􉁮󿰁𺿐񯛳𛃿𽿮𑆠񞟾𗽐񞻲􍃁񐌀𒀀񡔄𕁯􀔦𤂏󑇾𳾿򏻷􇿎򱔘􏽐󰘀𕁯󟿵𒄿𱜤𩁰񿰩𸃍򠓽􌇽󁓺󺽿󿌈𧿯󎨓𨽠񱧾􀁿򰇶𕿏򀇸𕳿񰄊𑾐𰏷􃾐􏗼󿿐𰀂𒽐򟐍𓅿񀓽󽽐󀃿𘿐𴀁𿿡􀸼🺭򟳿𝃰󡬄􀼠🫼𘃿󃠕󝁠󀌊𗾯󿌄􉿱񰘁􏇠񟜁􄿿򠰊􎁟󰗼􉁟򰏾􉿠🸔𕾰𐃺𓼐񰇽󹽯򏸒񑂡򐳰𤹰񑄃􋾾􁇷𒿀񟸉􁃏򞣶􃿐򁘆𛀏󏄄􍁎򟳼𒁯𠌀𐀐񱠛𡽱񰟴𨾰󏧾􍁟񏸊𠺠򱿽􅼯𐇹􁽯򯓈󯿱񀫀󯾯󯟸𞂔񯌋􌼱񟸄𒁏󁓡􄿭򾨊𔁀񏧾􊼞󏳹􅵞򡌋􌂿󟤕𧄾󠧿𙃟󠋷𘃟􀰐􄼠𐣼𭿟򯿸𖾞򾄞𬿑𠐇𧽱𐛽𗁌𠓵􃻠񏨅󜅐🸻𿁣𯃴􌁀񱤓𘁿󀔆𐷽􀳼𒂯􏟻􎿎𱌅󶂀򠃼𙾎󠛺􏀀񐟿𠀟󟴆􍿐򾇲􂿠𰓢𓀐񐰇𧼡𠸊𕿠𐃿𘿯򏗱􍷯񑼑󾂀񰠑􏸟򀄘𝾿󏈁𢿠򰏸􎺐🿻􊽰񟬆􍾰𿧰􎄟򁃼𗺠񏿵𑿒󯃣􍀰򏰚􁿰󐤄􎀾󿿵􁿿􀜄𥂯򏀃𒼾򎟿𗾐分𕁟󐜄􎁐泍𐿱򯳹􆂿򐐇􆿠󏿼𘁱񠜋􏅏񠔊𝀟󐏻𤁎򱌅𓄀򟛴􂂐󯷾􏿐񐐈𒿠𰠃𡁿򰻫𨾿󀟻􂀰􁄚𒼟󟜄􋃑񏠅𝁟󐄃􏄞񏄁􁁀󀔈𢅟򁟿􁁀񀘂𕈏􀛽𫆟񏟿󦀾􀗼󷂎󮼉􂽒𽻳􊅀󐟸􃹿񓳧𕁐񴄍􆾐񯈊𐾐񿼊𑸐𯓷𓿠񐛒􁽐󰏺𓁐񿨄𒽰󠷰𗅯򐌇􏁰񰓻􎿯򞄘𔀯񯳽􉂠󀌅𔽾򀟴𐁰񟴄𔿟󞘕𵻟󐘃𑻐򠈉􊿾񀃰􉅰򮤁󺼐󿫻􅃁󏄕󵁐񿤌𓼑񿤆􍅠񽟼󷼰񰗯𬾀񀘤󾂏􀍃𗀏󯧵􀯾󁤁𘺟򠏿󵃐򞬿񂆯􏤌𜿠񱇽🾓񀸐􏈟񠇻𑿰񐸂𞂀𠯻𨿿󠌂𙂜󀜎𗴰򏰃𐿏󠔋􆻑𽘌𺾟񿋩􆽬􏿳𑂰򞴄􂅏񰀓𙂟𽔄􇅾􍨆􆁿򏗿􊀡񠈏𓼮󰳾𛿏󠌄𚁡񀤁𫀰🴆𒻿񏌅𣸰񠗺􍿐򏬌􆻠󀓵􍾏󿣾𒁯񏴁𖿀򰘇𭂠񰐁𚁀𢋢𣅠􂐅𠁏񿛿􋄐𠘍􋀾񠓽𐁮򐛾𦿿𑃺𡅠񀄉𞾽󁗾𩹐󠰈🀐񟴆󽼑󀻼󒅿𱄏𖁾񏟴𕂃񿌘󲊡򏴍𚅐񣼡񇀱򳰂󺂀񂄝𖺐𠀃􈿟񲌃􏁰򐐖𠼞󁣼􈂾􀌀􋿾񐌙𙺏򐻼𛾰󰀋􋻎𡷣􄀎􎘍𖽝􏣵󹃂򭼂𔆠󏷺􊾿񱓃𑂒𤐋􌃿󐔊􃼟򠀐𒾽󯴂􏀮󠧦􉁟󐨋󷁐񠨄𓽿􀓪􊂐򠐂𙂀󐌀𒻮𳨌󾄁񁀁🿱𠧾􁿡􀨃􊿀𰀋𣿀򰐆𵂯𑀈􊿿󟿣􈽟򰔆𡵿󰋻􎀠󰃺𘻟󀃺𘼰񯤅𕃯󱯧𕁠𠔅𓁰񠗿𒂟򐸜񖿠񟸐􌾁󠼅􌾏񐟯􉁯򏤀􈾏󐴓󦽀𣗹􏁰󀘎𘾯󎻩􇁀𰀊􂂑割𙼰񁯿󼿿񟟶𑸾񏧾𐅞󮃰𖾿󯟾􁄟󣋵􍂱񱈨𗻿򟴀𛽱򀌓𐺰񠈂􎀰򓈏􇃟􎧧򶨢󂳴񕍎򁳼𩐵񌋡򏿛򅕿󼾝󗽪𛕔񲅃🥨𨤼򏦷􃟷𐌔𬭿򯤜𓯣𜉑񳍶󿺃𑤃􊆠𑋪򑿍􀏻𹶖񒅿򝣏𜙕󌜢𗿌󂫲򇼊🌋󗿏􎀀𠏺𔿐𰋼𔿰𐄁𒁐𰃻􋿟󏨁𑀏󰓸𔿀򟗼􈿯󏷴􋁀񀀀𒽯󯷼𒁰𠈀𑀯󯗶􌿟󿳖󯼀󐳠𔎮󠷰𕊟󎫶𠾂𣨸𡽼󦬠񘹂󍓶𔾎񾌫󿿰󑷛𨳎󏤎𔺃󖏾񸅲𡁶𘵳򀿫󕍾򡇱􆌡򱣲𖉯󣊹􀿴񴘉񃋎𭟼𮃝򿻻􀪜󮷨󇇐򩎞𢻱򪖺󯽻󠯦󼇱𕊵󼍬򬸣􎊞񑟚􍈝󿠞󎽡􀻅񒼼󾘎𥾴􁠙񀵀󮔔𨽾􌨭񧌾󀇊󟼱𴰇􄼼񭣈𤄡񐈖􄿿𭻭𔂑󼣳󺂿𑌂􏀁𐷱𓾰𭰓􉇠򐫶􍿾𮼀󢿏𰗟􊅭󀐊𦹀񏸊􁹟𿔆􎹡🐧𙁭𾠦󹊑񠏧􀻱𰯥􍟼𑐅􌂀𠷷𓿐𿷷􆿏񠃽𑃏𠇯􆀟𐛻􏹠󀓵􌂠򐏽􌾰𯫸𓂟򿫺􋂯􀄂􎾀🴂􇀟󿓳􈀰񾘤􊷏𰯩󾁑񰔔󾽠򀜡􏀿򐏸𑿯򠗼𓂟󐌃𑀞򐿾𑾐𠌂􏁐𰀁􊿏󀔅𕁀𠏿𑽯󐐂􏀏򐈁􇿰񀄄𐁟􏜆𞁰𰗫􇁯񰣴􁄰𾼃􊹱򎰂𓿀򠌋𓀀񟰁􌾠刂𐀑򟜈􍁏󟻾𑾿󀋼𐿰򠴂􀿀𯷾𔃐񯫻􏂰򟴄𝁀𐃿􉾰񐫼􆿠񯴐󖓰򟗚𠀰򰇣𕆠񾻽󋔬󘆨򁦍򟪁󓬈𤦂򝝴򀀮񉂰񩕲򯍙󷠁󏀫񁿙𿟇𗿜󚠸𧽳򅔓񘙣󫤦񗽿󄟨𫉍󥼻𨲣𪠘񞂴􈲃󺣂򏇔󯱿𗼲𑘧𙿮󒜖𷷱񾏰𗅑򎬟󺁯񁋪🵏𰀂𭿡򃷴񚁐󐈽𓺑񰣱󥇟󐜄𖇐􀳰𑇯󂃊􊂣𒹃󤋠𰋔𥂮󟻯𕷻򏻥𠀏񿯾􌼟󐔉𥂟򟨂𔂀񟗻𞀡񟷻􎁟󏼁𙾾񀴀󽀟򠣿𑂿񐈃􌂂񠄍􎼟刟𯽿򿷲𤂿񁐌򙼀󢮉򑈃񾃊𦻁󒇱󱿀𯏗𒽰񝼂𢽐񿯿􏼠򠗩󖾍򯜈𒾟𐏢􊂡𐌉􄿯󠇰􈿀򟻼󻿯𯼆𜄟􀇶􁼯󮯽𣀯𠣣󰴯𿨂𖸟󠘡𐸀򯓾󹼀󑬙𜄰􍻿𳺏󯫸􏈁󰀘󬂎񀧸𚺮򠯬𮅣񠌈𣿐񯷶󷀑񠿽𙻍򐈁𩻯򀧻󹀏򯻳󩃮񾻻𭾏􋱌𝎝򍒩𞓏󞟵𖀯򟬆􆾠񀬂󼀐񠔄𐼏󟧽𖂐򠟺􄿀𰈇􉿰񡈀𤀿󏸍􍺯򀧿􉂐𠏽􃀠񿴂𙁟򟏰𚂀񑌆𵸿𿕴󢁏񀇺𕼿󮛸𣃏򟫹􁺟򑘃􇅀񠔄𑺎񎫽𫄑󏌃􄾀񟰇󲹎񡇬􆂐򐜅𪽾頩􇂓񐴉󵀰񿴊𲀰򰨁񂼐񑗱󼅐𮗽􂼀🗀𞏞󰗾𓿟󰤊𘂯󰔁🿯􀃿𐁯񿸏􏿀𰋿𕂟󀈆𐁀񟬅𘁀񏼃𒿐򠋿􏿠𐀃𐁀𠈄􍀐𰛾􍿰񰿢𶃏򝌍􃾾񯻉𖃿򮧧𞄀󑄩𪾝򁓹𢿀𰫶𑅏񡛰𗾐𐤅𕅎󠄃𖆎򯛺󲁯򰃬󰾑򀌁𗽠􍿲𘉰󠯽􇿏󏘀󐾀󒷳􍿠𠰝𘾀񾠀􌀀󐼁􍀏􏀏􆁑🰆􉿟󿼁𓿐񯗾􄃐񠛼􊽐񯸅𘿿􎔅𔽏񟻰􃂠񠐆𦺠𿴄𕺰𯫺󽀐𿠁􉀐𾗟񸯏򟉿󐽼󮴹􅄁🜉􂀟򏏦􍀁񏛼􆁏󟤄􍿐𿯺􈼠𯔀𓼰򏿼􏻐󠌄𤿠񐄓𥂎󯴁􌼿󱌒􎼯󯨁𑁟󠼁𺂰񀏻🻰񯻺􉀞󿌃𒄞򠔀𒿐񀐅𘂏󠔀𖀀𿿼𐀯򟼉𓼏􏳾𑁟则􉿿󐄆𛀟󟻸􍂏򿷾𑿀񿼁𒿠񀄀􏿰𰛫𒿰򰳝𳃿􏻾🂏󮯞𕆟󾫴󾽁񾤏􋄠򾳿𑹀򏘂𜆢񀘜󵁽򿀓󼅐򀫵𼂮󐿴𐽿򾳵𛃲򯗻􍻽󠟺𲺟🣫󩽁󱔓󴹠򐛵󳍡򁳸􎃠🿕􅀡񟷯􎿰򀃶𑀏󯸀􃿿󟸂𔾠񯣸􎂏󯴂􍿀򿿹􎀠򰜃𢀠򯯺𐽐𰌀􏅏񐠃􎀀񠄀𐁟򰃻􎀀󀜲𔏐򡌉𜻰񁣧􌰏򟛿􌀟򰐀􎾰񏤂􉿯􀄁𒾠򠐉𒁏󠔂􍾿򰌄􌼯󀬂𙿠񀤋𒀐𯴃𑻑򰇼􉻏󯯾􌀰򐫽𔃟򮬵󳍟򂔉󻺢򯒵𛩍񎯹񥮁𧰠򑑄󬑰𥝖򍵿񧠝𑦁􁁑󷾁򂫕󘇷𶂤򬵈󠠘򉠋𫟱򈲠򵬡󶮲𙟺򘎡򏠔񣖳񭐁𕁅󟑧􂕃𗌘𤻹򩿜񯶂𖀀𠔃􏀰񟸃𕀐񀌀􎿠𠔂􊀟􀐅𔂯􀄉𓂠񏜁𑀰񯼈𐁐𿼀𕽰􀜀𐾟󰀂􎿀򠀉􎀏􏛘𓅿󿧷􇁝򐼀𗻰񏧿𘁏􀔇􍼿󠓵𦀀刈􋀟򠧾𓿞􏻾𓿟򯼁􏂀􀼆𔿿󠌕𠼏񰓽􄇽󏷺𒅐񏸀𢂯򀐁􊀀𑎲􉀮󍏭􎀀򾟌𨻀񍼃􅿁🰡𥆞򂌃𢻠𾻵𧅏🨬󾻎򾤅􎁟󠠀𛽿򯃳󶿠🗿𙀲󀃶􉾍񰏸𠿏񰋱󴂂𩅅󵺡񠘖󢌰󢇰𙽒򯷣𕺝󰋱􌿯􀣽𓾀𰓽𖀯󀄁𓿀񠌈𖿿򐃽􍾠񀇿𐀠򀗹𞀐򀇿􎾐񐈀𐀏򐗺􎾠𐋾􉁯󠓿􈾠𠏾󷙠򮣾𔿀񒋆􍴱󮳳𓿿􏷿􊁀򏸄󸿰񿸀􎀰򏛾𜀠򟻽𐿯󏴁𒿯󀬊􉿯󰀋􌾟񐀁𖁐񏼃􎀀𯜀􏿟󀘌𑂏񞻺󠒏򲧹􂹓󞪁𓱐򿇶􉻰񐤄𓀡񯨁𰺯𿛾𜁐𞸭􀾟򮜆󱇟򀻹𢾒󼼘𭀰󰇺𑀡󰗾󺷸𢜀𭁎󐌃𓇡𭘸𭿮񼜳󩈀𿳕􏆵򁏟𥱑􀷯𘁯򿫯󽁯򏸁󰄁𰔆􅽰񐟫𘅠񁧽𥶑񏈈􃀎񃻢󤾯񐄄􏾞񿤁𠍷𮇽󶺠󿳼𒸯񢻃􆀰􁜎􆻀𡘛𠁋𯿽􅒁񎤍􎁿󠄁􏁟򐋼􋁰񯯼􍿿򐳮𔾠🣾𙿠񯴅𓃠𐷹𖁀𯬇𒾟𯳽𐆒񿧼􉿰񟳿𐾠񠻝𔂐򒈆󠲱򒨊🂾񿇬􏀁𿳲񉶾򥱚􍈡򮨦񳂑򟤋􏄠򍠴🵃񢬏󣒎򀌳𛂜򬜆񲿞󾺁󳺬񀏮󱉀𰰧𛹎򟗻𕼠򪬃𹅞򄨓󹄾󝞶󧺡󐧗𝷟񄿱刟󠐉𐀀𰄃􍀟󯼀𑿠𰣽𕿠𰀂𒀟󠀆𓿠򟔁􊿿󠇼𒀰󐀀􎿏刌𖿯􏼁􎀀񯜎􊀟󐃐􆹰󑯥𐎏󰸆𙂏󐿷𛁊󮒺󣅃񼻿󥑮󳌜􄴝󝿴񒃃󏌠􊔒󯤜󤾊󏴜󘁮򟎜􊽭񀔋𸹯刕􆼟򮬝𥼰򬘯񈂭𾃃𒵠󂄒󚸣򒘭𤖯񥫻󴁣򭟿𱮍񑇮􎳰🛣𗀞𒷗􅅙򟛥𸪼󿛭𕽓𥘓󩄁󡽺􊿔𯬄𦹔񮘆􊃱󡧨󜊎򇿙󲄕🼭􏇐񯸔𺌺🤅􅒯򜘆𑀲򰼳𩽮񱨁𴷟􎛱𗉯󱓿󵼿𡓮􎷞𰇮𜃂񿯺𺽟󏬯𑇀򏟻󽃀򏐁𘀐񀃬􈂏󁗪𓃒􀠎񄎏򎣤𥁞󯌤󴾽񡰄𛀎󯗽􉾟񀌆􄀠󠠆􌁿𢯸𔽐𰴊𓀰񏤐𙿠򁌋𤁰󐌘𑂰򀇿􈄯𠤂􆀰𯼁𘀰򏟿􉿯󯩂􇿠򏴂𕲿󀐀𑄐𒌛􋿰𯘀𑽠𯴃􋾰򟸀􍁰򀫽􎀏刟𘾀𿳿𘿱𿬇𝀀񐗿􋄐󿼃𕾟򿤀𚀐𠐀􁀿󰴃𒿿򎣖𑾿􀨈󸆌󏠖􎵐𿴈𒀟󠨉𓁿󠈄𘀏󀗾𐀏󟘈𓀏列􋁯󰋿􌀎򁏿􉿏򟧼𘿎󏿻􋃠򐜄􎿠🯾𛿠𯛽𖂀󱟝󷑡𮷸🇎􁐀𘻐򐈄󴟺𹸃񶲘𧮡򠯺򕲑򲐡󽘱񕺲󻩽򪟺񶔥򑶬𿞁򫜷􆣏󌢭􆅯񸟴򘅝󓣇􆕤󿎌󬕆򑠝𹾘󟾺򦶑󻠖񚫕񮂃򄙽􅂌򞇤󽃁󽿻󨊟𱨌􈸎󞬀𰃲񞘘􎈡󠓻󲽝򾰄󦿯𯖽𖁟𠌉𪹟򐇲𑾏󏈓🽀񝸜𛁎󯠍󉾀􆧌󮱂񁷊𢌰򡏥𓀀񱀁𑾿򿷻𕿯󏻼􏃀񏘍𓾰򯯻􇾮󀏪𢾯𿨀􏾯񿧯􄀮刌𖂐򀄅𑾐𯫼𫿯򰗫𙄿􏔍򛶰񑆜򑈅𝇎🷠򐏤𥂏󏸶𚂟򢄆𕂿󐠂𘀠𠨐𦾲𐯺𔂠򿬤􉼯񲣼􌁏󐐟𣁿򏻼􌿯􏯶􌿠񐌀𧿠񿷟󰻐󰀗󳴯𠰥􌀟򁴙􆂏򠰊𙅟𮯭􈾞􂨇󠅠𐓾𕸿򀏤𥀱򞐇􂅁񿴔􄺽񐻜󞂠򟼕𸺞񏯿􏇀󱏳󲀀񿴈𪿑𐈍􄷡򳏸𕄿񂜇󸶯񯟳𕄱󐐂􅀿󰋹􍿰񏏻􁿯󐀂𕀰󰣴􇃯𿿽𗿐򀃲𖄰񾳻󾾏󟷼𕽠񏴂􌾮󐋼𒁯􏸀𗿟񠐈𝀏񟧚𶶿𾥓󮼜񏛯𚷰𞧹􆼠򿰄𗃀򮧿𧼏󟴁𐄰󑌋󻻾򡇾𠂏󰃸𢃰򎨍𸽏􏷱󹅁񀈃𐹍󏀅𞿟򐃻󻿯򿀊􄃯񌻰𩆠𽄑􃆞񞫴􏶃񯨀􎀰𯜅𓀟󠀃􇀟􀀁𑁀񯻺􎾐񏰀􏾰񠃶𒀠񠌂𕀐񀄏􏀠򐄂𐀯󟿽𕁀刂􉀐񏰏𔿏󏟵𵂠濆􂀿򐛴􋾠񟿳􄹿򿟥󵃒򮄐􃾠🨈􌽿󎈔􎿿򿳼􄷀򏸀𙻱󀨓𢾰򐀛𬾿􏰀􈁞𑘃𗺏𯗿􊿠􀸍𠁏𽬄𑴯򏇫󿁯󁓹𑉞󐓺􏂐𰃹􏁏񠛽􍁏󰄁𓁠𐫨􎀐𯳼𔄀񏻺𐂟򟋴􃀏򯻫𒽟򠏿􌽰򐘃􍁠򏰅𫿟󐜀𜿯󡟮񏵐𑕌󟽽񾸚𑽰𐄇𗂠󀀍𓾮򀿹􁁠𰄀𒁿󠧲𙿠􀘂𘃰𯼀􎃎󏯮𓿯󏻫􄁯󰈁𔿠󏛳􉃐񠄂𞿟󯏷􋀏􀳪􁂰񰳶𐁯򯨇𓾏􏻾􏁿󰔅𑽰񯼃􎀿󠃾𑀰򐻳􌀟􏧿𒿀񀋻𖁰򏨀𒀀𠀅𒀠𠀂𔿀򀈅𒀟􏴂􍿐񏬏𙿟񯳎𼃟􁓽𰀀򿳰􏄠󏃱􋿏􀫻𒼁񽔗𖁏񀛻􃿰󰿟𘀯󀿯𼷏󏛿𡃡󞜦𤁟񠰄󳂿𠬃𖀞򟬈􌄯􀔍𒁞򞿾𾇝󞸘𙽰򏄁𜊜񰰖𝻿򀫷􍿏򰈁𑽰񟰁𖀐🼄􍿿󠏿𙿰񐈂𑿟󠇸𑾠񠄈𗀀𰃻𐿯􀋿􍀞󟷺􍾯󠄀􍀏􀐀􇀿󏝀𠿯󠔷𧻠򐨣􎺎󏳻𖾯򯓾𗃏󐀂𜀀𰛾𕾀𠈙𒼐񀓿􆁐𐔁􎁀𿈎􈀿󿳿􌀐񿳾𑾰󿿼􏀠񐀂􊁰浩𖁀󡜲𻅮􀈾𗺓𾬪􀦯󀋤𮣶󥥉󉗣𐍇򏊦󨅡򏳜񠜱򮁼􂚔񁦅򻏒򀀄񀼾𱡙򈥅򏚖𨾁򑢼򗪁񥜈󩶉𗴶񴢝𪏇􇽿󠟵򎬹𿜬󄰟򝵸𬒄𔿐񐏼􍁯򏼂𠿐񐋼􎀿􏴏𓿟󰐃􍁿󐈅􎀯򰫺􊁠򀄍􍿀񠈁􇁟󐏽𔀠񐔀𔀯󟿽􄿰򰗾𚃯󎌍􇻭򠨇𚆯󎿼􂁠򰋷􍿐򀛹󷁐🬇􍽠󐏮􈿏󟯾𗾐󯳹󿁠񰃾𥽯򰌆𝁟𿴂𑁀򯼁􌁐𿛾𛿐𡛼𝀯󏯬󾇏󯠌󬹝󾈕􆾯󞧧􂿀񿯚􀹂򋘃󲀏򠨇󼾑󱯁􇅟󰧷🺯󟯱𑄀񰨓𹾟򠐄􂄎򏸊𘽀󰰏𐿏򏰂􌼞򡐔𻉮󀤎𖻠􀗪􋂏򠳣𘇰򏸆𐀯򐇺𑽠刃􎀿򿰂𒿀񀷼𓀰🸃𖀀򐀀𙾠򿴊𑿐𿳽𒾠𯻿𒁏𠟷􎿯󰃿􈁏󐘆𔁐𠋪𐊠𯯴𠀟񢫐𕸁򰃮𔽰𠨀𙁠󀈇𝾠𰛽𒀀𯯸􃀀𰄃􈀏򐐄􌻰󯸐𡀠񏼚𒃠刂􌼀񿸁𓂐񯼁𗀐񿘅􄀠𐤊𯂿𢸀󽀒񟇶􎱀󿰅𒍡򯬋𷺍򲋦󟅠𐟾􅂀񃺟𠼿󀈄𞆀񟠁󾁮󯿮󝿞󰄉􈄭񿟿𫅕𭃷󳂰󏨄󾸞򡄋􊇁񒋼󹼑񥈘𩾽𭻸󾾀򢀛𕴮򀴄󺄡󾐗񚻟򿷺𜿐𼡙􁅠񟷺􂀎󠬁𨿑𰌎𲂱𰟽􌹳񠬂󸶌𢌔𱿟󐷻𓆁𯳾􂷿񞰬􍾎򫏢𖈃𡧺𘀀󞧯𖼀񟤆􄀀􎠍𝾠𿼃𑾐񞈞􌃐񠀃􋁿𠓿𞀐򀈒𠀰򐄄􎾡񀄁􋽯𠠃🀯󰟿􈂐񯴋􇼯򟌗𷳰𞘌󽑒󁸾𔬃򮨁𐀡𿨄􅿏􀌃􃀐򝛻𑾞򏀑𑿿򏓫􉁯󟫸𗿂򐻼􃁠𡀋􇽁𰌁𑂀񰔋󿿰񀐆𚾯󰫰􍼯񯗦𙵿򐈘𯹎񏫘𨆬򝣿􊀁򏬀􀂐񀔌󽁿􀇽􎹯􎧶􉁯󾫫𙵀𽰃􎺡򰣺𒀐񰔂𚿐󠄂󾽀󐜃􎄠񠔌𥿟􀫟􅽿򞟬𳽀򫗦𫅰𿼇􀊝󡏼􉀐񟋱􇿀򯳽󸀀񀄀𑽀󀏨􍄯񯛼𐽠󠔇𘀏񁯼𚀐񰄂𜁏񯯼􄀯򰜅􋿰񐈂𞿰񲄀􇂿󰈋𳯿󺧺󿄬🛼􏖐򠰆𐿐󑫻𚆎􏫽𔾠򮬁𒇁󡈃𖽀𑋶􉄀󟣼𖈞񠬋𮿀򠌌𕾿񐈀𘿠𰀂𕿯󟷽󾁐򀔕𓁐񰯦􂂏񒫼􌶭񰸛𧳎🌃􌀿񰜃𑁐񒫯𐄏񯇼𓸎󏘅𓿁🯻􏿰񯴔󪺿򾣷􉾐𠋽𕂿𿧿𘀟󟯻𐾏󟫼􅾐񏸏󾁱򀤬󨆁󬨨􉰐򏓵􊍉򯬔𕁯󏬃􎾟񭜈􈽠򠛾𔃏􀧲􏁮󀷵𞀯󟷹𨈟󁴈􋁠󀄒􈀡𠛿􃂞񰌂􈼯󐐀𛀠󯈁􌿟񽓠𮸿󋧺𷸱򿔁𪐯񎴋𑀠𰏿𔀟󀋿􌿰𰃾𑿏󏳿𑁠🿽𓀏󟸀􋀐𐃽􆿿󰄀􍿰𠈁𓀏􏬃􍿯􀇿􍿰𰃽𔀰𯛭𔼰񃧪󦿝􏛤􈼞򞬙");
static const Tensor<48,8> layer404_risk(U"𹥼􋽡󘽻􍦉򧏓󫻵󎄪񨄼𐀀𐀀𐀀𐀀𐀄򮚴񋒫򭠻𠪷񣯳󉰳󉣗󱎕􇂉񀗷𘤰񯜈򣂫󢟼񪘀𐀎𽦴𲼠𐀀򳯭񡣶𐀀𜇛񝆠󰀀𐾾򿀑𩀀𐃠󣽀򫤀𐀎󎼰󲈰𐀀𐶪򢇪𐀀𐗾񛸬񠀀𐇱􀠌񄀀𐀦𭵁󑠀𐀏񠰆𒕠𐀀񣌒򰈔𐀀𔄫𚂽󀀀𐿯񣗹𔀀𐃢󫑽񌨀𐀋􌒻𶦠𐀀𥾄񫗧𐀀🛳󢾁𐀀𐵎򑴌𝀀𐀉𒂝󢤀𐀂򣋲𕾠𐀀󱸽􀓝𐀀𝏭􊹾򠀀𐹭񴃒󯀀𐀯𰀼󱘀𐀀򿧱𣸀𐀀𦆀򐝃𐀀🋔񅻀𠀀𐀡𼜊􌀀𐁁񍃯󾸀𐀀񾨛𠿰𐀀򾳿񀜴𐀀𝖿􌻼𠀀𐽐󍌐񆀀𐃑󤾿򯼀𐀍񾁱򑟰𐀀󴵞񟧰𐀀🳶𭻵󀀀𐂡򬄈񀀀𐂺󗊯򋤀𐀋𭚱􉿠𐀀񘎊󁼋𐀀𐋿𠀴򰀀𐼡󃈏󠀀𐂁򑑼󯘀𐀀󀇲𐥰𐀀𕇀򀤌𐀀𐀀");
static const Tensor<32,8> layer404_8(U"򠭓񳸦񵜻󓖓򉯯𿞊󏝿𠠿򸦕󫿼󭬋􀀀𐀄񺂅񊷎󣜺񽨅򣲹𵐣󗨭􇎴􉻥񋠵􀜼񯜈򣂖󿃣𼁝񷀁񀈃󷆭񮈀󗶱𯀌𱡰𔤢𿄡񟰇𐕥􂛟𡽀𠃗򏿎򏈉󻀀󿴓򬶎񁸀􅾮񱲟𘅐𑄆𗴴񺪦𐆐𡋓𾴼􀃝񹽢񞥑󱀁򯼣򑷞򢜀𙀟򁅏󒡀🰆񲃬񝹞𐄟񯯙𒄻𐀃𓿟󷾁򑀍񐗶􎷿򰀀󩬐􀓥􌏀𝗳󹅎񡷦𐁠􀇝𵰎􀂁𛼥󝼥񪀏򉀁􊁟񍜀񚄓񳐋􏇐𑜑󝻣󛖻𐼀𨨆𓳲𰀂􈁎󒗑󯀌󠣭񁴾𔈀񲻂򒰈𴅰🠆򑂰򎷿𐣯𿽛󙑇򠃖󠾑򀜖󘀍򚤈󼻐󿀀");
static const Tensor<80,24> situation404(U"􌘫𳿫𲚳􃚁𫏷󒡂󎡟񫊿񬊃򣿛񏡓􏔷򓯷󪬎󐚊򽲿񙏽񫼀򱎻􀮭򩏦𗖩񎈅𻚽𞉪񋵳񼸻󪖖𠯵򶡔󎣷񠒿󻹬𳳩򠺻󼴺󲯦󇺬󎂺𱜼񌞏󓮱󃌓󒶷𑏃򹐉񌆦򯘻󖿻򳬽𮬣󋭥󞎲񥤷񌬎𮰻񆥗򃭩򉣃򸄚󑎫𷒙񊞢񪠺񥮯񃮱𲂓󖺵󛎱󖪼񋈽򫤻󨸍򃭮񡻃󅻢󾎰򑔐𡀁󒓚𥽐󂒈󋳾󀘑𰕬񖕊𴂤𿈑􅇑񿣥󽂯񳠡𘁱򍧋􊼭򐀟􆾀򿠕𚁁𙀍􉼏򏳷􁅏򠘄𒇐񎜨𽿰򐬤𨱑򟃢𶁯𰃶󢌍󾡤𒵞򁴧󺄱󓜔󺿏󞼼𓀀𠻺𷽰𣠀󵴾𮋺􁹽𾤩󷅂򍣸𗒕𭗹𴋺񾬈񎺭𝷎􇰾𾄌󲷾𠏿𜅭񏣪􆅘𠠄󵹮󍓑󫮮𓗤󑢾񮯴􃯚񾜂󇿑򘄛𽽽𐬦𩶞򍤑񞎳󀟼𲰭񽨏􅷀񱈨𾐞󅌐󗁾򯧗񤏏񐜊󚳍򱟜󃲮𞋹𗽍򬑿󔉟񎳡󳓥񯄁񞕯򡈠󠻜񁗚􀻼񠐪󹅼󰌅𔃡𜇡󽇪𮫽𛊟򀟷𳗊󩳵򢍀󱯲􇠗󽃃𕄭󀇹󼄑򏿰󛱆񮠁󠷮󟛷񎽮𡀗𒄱򀈡􈽟󱤬𓠟𩠰󪹞󮆉񩁠񓳪🺻񬴀􈀿񔺉󞻘𣐀𤽏񎍩򑠞󰾲􇀎𞓁􎵞𑯾􆴍򭯥񂍜󮴕𞾡󢷎􂂯񿼇􈀎󲗼􁊿󠃌󗁮򟃶𳉁𭓽🂠񯼠􉄟񡛩󉸾򾃚󻃁񠫷𦽾𠇕󮨠𝼀󮄘𢍂𥂢򁜖򑸛񮓝󴯞򏄀𥀑񢢞𡽞򃓹𭴿򐔪𚕫񦐽񍺟򟏣􌽰񠻚𙄔񮟶򑩀🬒􀀞𾇺𽆠𮋻𰁯񂟻𤍿􏘍𓾾🏦񫁮򯨓𹄣𐔆񃭼򠇃􄐳𰌁󸎊񞛋󼹏󁿼𛷽󠷵󓍌𰤔𧿐򿟼󒱋񸄋󈶾򑳵򏃰􁋟󿿀񉘈𢿐𑇳󁪎񠏃𙂎󮔍󷶭􋭟󦂙󌯀𱃏񂯏𕴴񿤘𬍀󎬊𳄰󐔗𤎟󯷒󋃎򰰕񽼐񫐌𓁽񟌎􍿠򏘇𞃰򯳽􎱯𝎘𙴾󾃪𑆏𑄪򹇟򿍇󢼍󟔔񇃔􌍟񓍞󮯤𐼞񐔛󜃿𰷬􋳎󎠖𜾾񀿹􋽟򿋿􅽏򀧦𛿫󎛭󰲾񞜀𑅯򏇚𑀐𐀁𐀀𠀀􏀐𠄁𑿰𐄀𐿰🼀𐀐𐀀𐿰𐀀𐀀刁𐀐𐀀􏀀𐈁𒀰𐈁𐀀𐄁𑀏󟰁𑿟򰏿􋀐𠇿𐀀𠀀𐀀𐀀𐿿􀀀𐀐𐀁􏀀𐀀􏀀𠀀𐀀𐀀􏿰𐀀𐀏􀀀𐀀𐀀𐀀𐀀𐀐𐀀𐀀𐀀𐀀𐀀𐀐𠄀𑀀𐀀􏀐𐄁𐀏􏼁𐿰𠃿𐿰𐀀􏀀𐀀𐀀𠄁𐿿􏼀􏀀𠇿𑀠🼁𐀀🼀􏀐🸀𑀀𐇿𐿿􀀀𐿿󰇿𑿿􀀀𐀐𐇿􎿠🻿𐀀𐇾𐀏􀃿𐀀𐀁𑀀刁𐿿􀀁𑀀𐀀𐿰𐀀𐀐𐀀𐀀𐀀𐀏􀀁𐀟􀄀𐀐𐃿𐿿􏼀𐀀𐇿𐀀𠀀􏀀𐀁𐀀𐈁𑀠𯼁𐀀𠄀􏀐𰄅􏀐𠋾𒿿󐄁􎿠𐄀𐁯󠀃𑀐🼀𑿰𠀀𐀐𐃿􏀀🼀􎀐𐀀𐿰𠇿𐿰𐀁􏀐刃𑀏􏼀𐿰𠄂𑿿󰄁𐿰𐀃𑀐𐀀𐀀𠏿𐀏刟𐀏􏸃𐀟刟􏀀𐃿𑀟􀀁𐀀𐀀𐀀𯼀𐀀𐀀􏿰𐀀𐀀𐀀𐀀𐄀𐀟􏼀𑀐𠇿𐀐刁𐀏􀄀𐀀𠀀𐿰𯼁𐀐𠀀𑀀🼀𑿰𠃿𐀀刁𑀀𐃾􏿰🼀􏀀𠀀𐀀𐃿𐀟􀀀􏿰𐀁𐀰񀀀𐀐𐄁𐀀刁𑿰𐇿𐿰𐀀𒀯􀀀𐿰𠀀􌿏􀇾􌿰𠄁𑿏󟴆𖀐𐄀􎀀𠈀刟􀃿𑿿􀀀𐿯􀌃􏀐𐀀𐀀𠀁􏀯󰄀􏀀𐃾𒀐𰌀𒿟􀃾􏀠𐀀𐀀𐀀𐀀𐀁𑿯󰀀􏿰𐃿𐀏刟𐿰刃𐀀𠄁𐀀𐇿𐿰𰀀𐀀𐀀𑀟􀄀𐀐𠇾􎀀𐀀𑀀𐃿𐀀𐀀𐀏􀀀𐀐𠈂𐀀𐄀𑀐𖉃𤵑򣠗􁷭󠰣񽕢񲰤򸺋񑿯󂄯🶰𦁠𭬖𢁿񬃰󼀟񾳧𠾿񟳯󸂓񭧦򄁂򎓌􁄴񄑃𝆂񾻞󾇡𠏵𝃰񏷫𣑛󍓬𒅒󲰽񖷕򫊷񋼌򰠨𐾝񯧾󴀱𿄄𐁰𰄁󿻎򬯈󾮪𐴕󳆯󱤑􃽯򀐇𣄐򀜄𘶼󐛵󟀡󐥘𫴟򿠀𤂏򀃙󷽟񿴂􅂰񭿰𠄺􏫙󎼉񂥂􌶈𨆘󒭫򚤩𧰀񁳃򣭘𫯕򫏽𬫱􅔰򂀉𯀲򭗹􃀠񑴃𓅽򵫁􎇍􁌀𕿯󠨈􊆢𴷫񡙀𘆁󔪘𨇈񗵁򐫵󇺬󎸉󡈃򭓇󭼂󡴔񄄂𯐀𚿰𝘗𘁟󀫢󤤝𐂁󮝳􃀒󄔡񞿯󶃡󓤯𕃡񎖺򬁮𘳳􊭡򒋃􉨿󗨀󺥸񨆥򑱮󐦦󨉊򾴆󙵿񽻇򑑦񣗗򳥺𿓣󆌴𦾘𘉭󝟆󔹠𭶰𫈀񍾦󚴿󿃬󯆰𻄓𡱠");
static const Tensor<80,64> context404(U"򲡄򫶡񳸳󚦧񨏒􈺧񌭰𢲽񽸈񋴯򐏋󢦱𭏤򴸀󍄔󂠾󙈄󻴦􁀛󐚑򉯘𨆘󍷨򄌾񎵆𳶮򠇓󰚍𿯗􋰦񎤣񟎽󾗘򳴡򝎃󭫔񟏘񔫿񍖶񊊽򇧂񫶜𯭫󡲜󯯁񜟈󍺴𚌽񖤂񫵱𠽫򶈥򶯛󰥺󌌓𲸽򴐁򣸉򓸳󬰴󎯛𴼒󍴦𑤽񱵣􃴀𔲣󐛷򒏖󔬮󎞧򙚼񇮿􃴚򍂫󽡋򄯞񄸢󌸠󚚽񤰳􃹴􄺃󗡫𞏧򯮐󍣅򘰼񓩣򓱕񭌳󖕛𞏛󲒡󍬬󲐾򨺘󳶛򥈳󟛒󍏌򬀯񎧙𒬻򿖝񳨑򮀓󌴡󩎡􁎿񊴽𝄺򄐼򃫮񿴳򶔈󈎬񆈷񋰶󮈺򥱹񳩈򧱣򰙺󍎤􌧬񊞊񻄺𾙍񓪬󛽃򴝉󦎨𢚊񊞩𠈻򡑊󓪢󟻣򱛍􍎨򸸏񋒖񩄺󿼂񓭫󍁣󍹴𥎺񨿭񊿨񔈻񮰼񃪰𵲣򼝞󗎩󔯃񊓆𼬺񷂞󃨒򼱳򸴇󝎥󍯍񊱇񏰺񤸍𓪎󪁃󁯡򾎦𗰉񋐽򫐺񼋟𳪂󈺓򿻚󴎩󻯵񊡏󭰺񉫂򓭈𱇣󎨝󍎧𨮟񊠶𐜻񠮏𓨸󊵳򽗟򷎢󾫃񊵙񚠺򗭼񳫖𵊓󎷾󋎠򬫢􀁓󨦽𡩁񔵐򝅾򃏁󚕩󎯞𝈾𡄌􂚐𥐂󀳮񭦲𙥳򁾺🃮󠜔󘽰󮞦𼀄𜋾󶽠󮌦򙃢񛿖󮱰􂱸𜂣􃮶􁠛󻋣𙀡󞠉􆺢򎊷󋿑򊐝𵼤𰖧󥸄񚅦򑹯򬄣򯆎񲗭𩑓𯆌󾷑񲰩󵋁󡸛񒇿񽰇󴭭򋮵󱅏󳡝𽺝󿯃񻂯񪫟𱰂񙖟󣄒򾌩򏉞󨅀񓲤򐽏󱹼񚿇󵺇􌈱󲀃󼸳𸵓񀂟󘎤󒔝򦕉󣰉󚇒򃷐󾽱񏷂󧍟󯄎򾽏򠸄􏾎򇐌𕻭𲛧􌮓񎸬󲅘𫛏񌻯񔗋򏂞񱌢󛲐񜦪󺭱񯂰񏻶𥧰𾳒򐛰񈃞󶓸󿼼󑻷􄀢񓁟󲱄𭒷􋅒􏤽󦊟񍈖𶺱󻯂󷱯񀰥𦳀񛋥򰫈𢋕򸈯󢞮𰃽󍟽󞛝󣫘𥉥񄖼󼳯񬰻􀯠􁔵􍁮􀐱򿺣󮢸󭋍􏵓󸭰򒗪󭒉񥖿񱾟􌰐𙭟󛭆􅻀񂬉񣂝򪙨󷿲񐽅𜟲񞐢􃀯󳬭𥺄񀌯𾇀񑤾𘌔񠣕󉹟񱑉򇴽󈰂𡻍򾑖󶓰򟰱񦴍𩇟󶕎򇟝􌟾񥶛󭑭󄋽󵏀񁇺📅𗾹󧇐󭟵񟰑񏴀󏋯󑶓񘾌󯈤􈎧򒐒􂅠򳘔𛽢󞐀󞆐𢬤󾐡𐯘𾐌񁨞񐃣񤓓󦊀󝇹򯆙󴥄𕿤󠰨󬅆󌍢󹃒󛬀𰖊򜄕񑮩򟊔󉿓󤼀󂶭􁸪񎏓𞤭𤥰񱋠񇸜󭲫􀷞󟮫󱅞򱌩󘂅󜠨󺄎𿀶򿇢񃛲󥆕𣃺𑤗􀯸񈥼򟗂󖆡򝓋𰉓𬀈򑌢񍴇󮭐񠇾񀷐򽧌󜧬񠣯𓽔񲐻󝹚􏠟󶮍󐓮𨉟򠨚񜱮򳼴𻂌񐐭􌿈𣏵񜍱񱰌𶓱󧣇󿂁񴇤𫋰󬻴񫒢𳈈󐾞񑐉𮾭󯠱񦾁󝗺󥲼𯈂󾈢𬨳𝺢󟬹񨄌񚙂󦻰𑵙𩲯񉛰𺜿𩧦􅸘𫘊򧉓򾁁󰟰򮏸񄺢𢼶󷰽󾼃🿇􇼃򧊽󎗨󃌚𒩍󊃄󃼳𲑠𒌊𯀿񎋌񏺭𳣹􈾾𐔨􀳅󹌼󳀊񕔷𿆮򭕀􁿝𰠂𼻒𼻫􅳩𝰡󗂃񾷄𒎫󐫰󧩴򭻷򿅯󣋻򩈽􏃥󔃿򎠵񃷻􏿑𥮒񋐰𞀕𖜦𸈠𞿰򏼀񐬆󫎅򁛍𪉆򳘮󵭿񝐺򧶓񄣮􉃰󑜡􀝵𭡙󫋄𣠚񌍍񀓯𐆾𮪸𸅟󱔡𢈓򀩐󹇴򞐣񔵭򒭟𽺦󓱟󲹐󂌲񴈰󳰗𧐽򁠈󡁳񠀄󟐍򐣧􊿱򤂲󳸬󠀾󦄲􁐫󤌲񬭀𪹙𑐍𹶣򡷹􎶚󾷬𭯟񃲭񟕍􌄔􌂚򭔽𰼝򮡄򲁏𐫧𣽣𒿝𜼴󍹓󻶍򀴅𘹤񖈖񔾌󓻼􅍍񳐑񅋛򌟎󬾤󢣗𢹾񁏟񐈿󟍎󢬭󠺖𵼚򯥤󣮅󛓠󾥕񔢿󗟻񁿊򸪯򎪥񉄲񚶾󹆢񄤡񤃠󃳄𙽟󟄝񋆁򼿱𴶾𮝤󾱪𑾺󮖎񮧨򿹪񕗝𑽜񋜇󯁂󳝔􎅚񤩚𸶲󖄕񑋾􌹍􊑔􏃌򏻀򪲐󼟱񈄫𱊄𼬮𰏔𢄁񚽢񍴹񝌟򑄄򏈏􍪺𒖟󡜇𵎟𴛘󥀮񩂡󝱴𾯋𤣲󙣻𓘿󀐋򿆖򏸗􁳌񄼕񗴎񮷘􍦞򃧶񥳢𜥪𠾜񑋍򅆱򹭅򔬿󼚼󆴁󏐜𓋳񌌏􍫰񑬸􈶏󢏸񘉤󿗵񜲃𠻯󱋞񡰇󴺎񭓖𛿵𮉜񟉢񁗌򑿭󁃼񎉍󳇧𦿜󍸪󵅌󬖿󱌍򝼄󆘮𯌉󺮎󞼲񦊱󇿲󈅁򐛤𠅥򮠊𝌎󐓉񜹿𽷚􍁟򱀉񤄀󌵹󘼱󞽌󔄲򝤴𬱪񢮘񩐍𠤜𳀮󓤢󇒞󣓑񻷀񽶠􃀮𠼌𗺄񥐅񓌢𲋟󤩻𠡖󐸬󂙃𕿚񼓩񈃿𳪽􅠗😅𔈢󟀜󽃱񓉢󉱕񀥝􂉝𫮩󳴱𵟀􌒲􊎵󙍣𻹊򙽡򏢻󯄎񾈤𻵑󬀿𠎥򀨌󤀌򑈼𨄯󡐂󷁲򾳬󡌣𑗾󖾠󠰔𱳠򃄯𰴌𭃀񂁰󼜞񐔯󰫝􇀐򤏕􆆻𾘐𣾁򎇭󈱑󑣧񃄑񟟶𽲠񃲁񡬳𡼪󸽄򵴄񥌅򸄐𯀡󒫦򏅿򍏲󗳲򔈺𖌯򠃨𑍾򥼿񆄽🐥򹫱򝗥󞮿𔢜򘮩򆊻𬾜񖲽񓖒񥳠񀻝񄬌􌷢򁼂􋳠򠣦󒎠򯜿𯌗􁸘􉴌󞏾􍷡𣏞󡟲𢀬􅈠򯸶󜽿𰠟󦈼񡤹󥿑𞬻􄋽𓨘󳍝򾫸񉃂򐳚񷏫򑜕􃉁󲇟𗶞󃓛􏉋𮯈𳷓󏬼󒴽񀰱𣗮󒴇𘲡𮍰񂆤􎨥􃸞򽇒󯅾𾭧󷖙񬠀񇭰􌇚𑶑򼴒󸻲󽿾𫊛񍲁𴬈𯔘𭓏󑭅񪼑󛴦󊞪񃿻󥄘𯖊􁱽𽗡񓳀𒦯񏼍󧗗𫷁󽈁󮫒󴻰󪾀􀝐𨎢򻮾󋽥񋉒𛼯񑨑󭼚􊰙𰀟񌗗󀺬󒘗󿀁񰻺񆲬򀘗𹑤𮔽󭵃񍟸󑿦𱪵􏃅񔣤𴬃󜯂󅀣򃌌򺷮󔛨𴎡𮳮񎗪񏏝󗚛𞫿񮸟򶙋󟉾򑳌𹎀񳕤񖑴􄄲񌬲񄬖񐃭󞮾𕂌􏫒󬽟񟀆𠆅򞓠󿰰􁿵񞆮󢳹񱋒𡰖󾊽򀜪󹃐񯸀󣍏񱰮􉁚񋇽񊀢󮻌𲅌񥤼𼈞􀢺񷌳򀥏𪺞󲘀𭻿񏈥񪅁񝔑􋽡󂰉𶉁񾘑𠀉󁈀󍐛􀋧𐴯򏰧񆲣󌤨󡳗􎻲󞈱񳸣񰇩𷿼𿁁򭴧󤂭񶂲򮿃𰢢񃹙􀀑󾱱񮩐􃇉󡬱󿉁񥜿𴗥𿀗񠰏񕸦􅵀𝐁򄶓􂋃𙶶򁫳򏙌􆫡񘶦𰢱𒁎𡟕񌯀񿘑񣗾󑷿􅀌󼟏𧭁󽄔󶜆񡬺󤶵񐇲𱻏񒄩𡍕􄴟󾍍󶀡󹕾󿫼񊁴񟡊󿞁𠸪􁹤񔙅𯍾񓔿񯇯񯀸𻾐𳟴񏚏񞇸񉹿񒓒𧇞󽼇󸋳󿔀􄖞򳯙􄂠򾴈󶂡񠶽󾼅񞷬𰇾򀳩󯌰򎡁񄍒𭝓󬂭𔨱񴈐󓜶􏾡򰔨񅳏񱨙񤋍򽐆񂋀𠏎𒇔𞧛񂅑󔿽𡰍󐳣󎒟񬟛񁈮𯇀𱳱񭰣񻴤􍴙󬽞򝤬􋇭񲜢󧈓򍟡𫀽򟺱󦼞򟝵𳑡󟯦󯘽󽒘󽶾򢯅󯿯𜵭򳾒񤴿񆇚򲌈𺔟򑛌󫼽󳀇򼈟􏔘񌟱򦔜󚆥􄘐񀳴򎤊𘑢񞥑󓸃򳷊󴿜񯸁򾷏󨬗󺈯򥗊𔖲󐈤󦮐򭀫񄶴񀀁񔸥񝗐𾶚񩃙𣼟𲛖󦉣񑷷𓐆񐿔񊠝񁢿󴮷􉣽񄀐򾏔󸁍󴕨󿃂򂿋󓅤񳀦𢔝󀼶򑮎򌰣𚍧􀫋􌬟򓸈𙒋񾰘𖭠񟐜󤗬𳵰󺾲񮔚󔊧􄛣񌣌򝁻𹕐󀕍񨱏󏴂󍇛򍇂𱂧񿛤𻻯񟹯𖏩򎇓𮃜󯯫񠂐𝄌󍺓󲑆󜖌󗼶󦿛󧄁􅹒򀋏󜅡𠁮𓴵𲰌􆇳󁅔𝯿񁋫󤍟񟧿𪯱􄘤󷀪򠷴󦉀򍤡󷼌󆀾𝰳񆜶񇁐󰷀󧍟񛛉𐸿𼕥񴖱򣨉󒔳󬏪𧍌􎯟󻷞󮴋񢒖򞌏󂰲񾅙򷺿򗿊󻽞󱈛𦃅񿀾􆗠񾗍񃑠􍦻𳿊󡸶𳳐󈹒𘏅򟰯񽅬􂽃󽿰􁜗𮽎񳤖񣋞񳈃󝴛򠇚󍍮򢣢񒍀򏴠󾋑򒘀񝌹􌓪󱆼󍏿𭎾򻤊𜆁󴨞򑺰򒔑󯄑🶾𷰊􂤮􉷑񿡚󛲼𬸝󙒳񸄔𐅱򾅄󹾿󼭒󚉐򼷬򧸘􁔝񉁍򥪢𿯌󴸌󧟜򭋣򔄶򓊿𑙰󁧐񋴑𿘈𓋱𴨃񜖿񯍀򯲭󋱆񐔐󃃱𲺤𝧈򥾰󚐵􊩜𼈆񛸟񟛐󳉛󎬸񗵠񂸇𨼯𭿈𑋍򑉢󻾕󚿙󸬄𴖠񃻥򽈟󨹑񓢶򫻲񭓌􇀮򮈋𙊷񶀄𓴾򎗙􊏪𭆷񆾡򌝿󶈤󟌞󏈂񛩜􆛫􀏒𼄜򿓋󴀛􀍇𠷳𹳡󷇳񝄅󶊳񥌛𵴅󸪢􉃄𭇫󥈋񋗘𮡃􀄔􃉯򴺹󦑼𴉍󰦦򲩨𲀍󏨥󭯓𨑝󄄞񄼫󿊬􁐐􍽜󜏅􁵿񌸶򖋝𧼁􅯆󖏞񠽵󔀹󪎽󡡜𵎂򌯰񑭀򳍐񉼬񎟉񃛼򂁘򑸦񡊺񑌍񾷰󕗯񃜠𐺕񕋽􀼇􏘖򞻟󖧡򯳾󱵘𒄑򵮳񣏡󢃭𯟂򿵗🇃󭔻􊓿񾧪񳪱򑈣󖘟􋰺򏍽񃠿𠆃񯡎񙒯𽛔𮂟򢷑񛉒򳾧􄿀򝏛󜿌󴷈󪎆򂌃𠽬󢳑𴵰󝘬𘔡򁾜𥺰𜣹𡗋񝇇񎇟􎸪󰼥𣤣󞽤񁭿𖄑򰧁󠶇􄸶񦏕򐁡􀭱󭭘􀙀󞖳񑌎󤕉󷴆򁯮󶈭񩬬𬈲򑭥󁇟𝌤񞶰󿏩󫺱񼚼󱐆𿳢󶺞񠗅𮔒񶀹𦎓񴯠󛽺𮶌􍿿򥼚􈩽󛗃󠬉𿨳񊳞񎼑񟰏򣂦󶓺񅡱񱀀񯬴򺊺񊛫𭃬񝫧󯹁񑇘񧕄𭰑򫂶𤁣񅽑𾧎񆈿󛿕𣄐𒫴񞿡𤎱󒇳󀃶􆐗􀂱򸾫󳜛𖈂񂢥𙰍񯸹񆃒󾟔󽀷򱈼񬾁񍏽󽱼󹠩􎄞􋏺򑐱􄑃񂹊𠪳򗃳𥝃󝿔𮛸𺁔󎗼񊀒𢖼񂠱󻥏󶂘𮋀󙶿򁸸󦽬󶸉򼭶󤯩񊸏󒑐𯌓񎛚􌔤𲓶􅕭𼗫􈁭򯴞󧼣􋻛𓏢𐴭󣮯𜧮𙃓󔑕𮓭󝕚񦉠񔧄󣲥𓦥󚉾𡓕񃽡𽋚󯆾𓬥񇲏󯵠𧿤񊃬򜉲󥘴𻼏𢌽􂂵񔫢𶕒򟌷򚗮󽼤󢃴񅔈󃀯󷾻񏳭𚬒󛓫񽻵񍹀򱾚𯼜򧐎򏁄𓀛񵀁򦷮󒯆𰼊񠡤񓣕𸫃𸱝񓆤򣋼񢇎񯴴􊱑򱐳񆆪񂭉󯈾򪔫󄺖񑜺򏏐󺔏􉓠񾸯󬽃򲼙򑿯򳴊񀭑𮟮𚊋򼑃򡟠󝼇󺬜󃢽񈫎𿈇򼔏𰜕𰽔򌳤񏿞񞺽󪐁񥣻񝶂򣜁񫚤򤃰񁚯񰥆󩇫𤷭񙁣񠇒𠊐񜾭􎾚􃤜񐁢򳤙𱺎󤠷𧐱𱇦𿬞򙋿󥭰󮀟򏶲𼠝񈴵񿍏񴐓򒯮􉶱􃖴󮰟󿧰򑈃󛲾𵤻򲓷󧹯򃃉𜎀𱬴񣉟𱣫񌅇򱁆􍖍񟈏𣿔񟸗𦂾󟐢􆄰𐃰𝄐𒔓􍋟󁳻􅼿򠛤󲅠򞬖􌂮򁻸𖂿󾰌􍁰󯐍𨂡𠗸􆃐󏓻􍁟𰰌𜂐𰧾𐁠񐜅𛾠𠘉􅄟󱧼󼂯񯟶􂈐𠤆􍾎󏐉𖾿񿯸𖽀初𤾠򠧨𑀀򠳪􃀀𮸂􆁍󟳴𕼟󁏴𪈱𱌖𚽐񀘏􋉎󟀇𤃰󏗴󹿰򀇲􍾠𿴐𕁰񿟹􏂞󰌒󷸠𾸄🿏򀂷𝄠𰣱􍈿􎄯𚿏󰋪𺀯󯯷𒂏򠯫󿿯􎏯𲂰񠌄𑾡􏔅𨇰𒗻𐾀򯨌󫀽􀯫󵀁􀈅𔂿𑧸􍆿򑤇𔁟󐠀􋻐􀀊􆿀🧾􉿠򰋻􇁰񿰅𗾠񐛼𔂏󯼂𖂀򠠉􄿟򰇸􍀀񯤀𚿠򿨁𖀿򿏻𚀐򟋜􋂏󰀇𠂀񡸀𒽏󠗺𒼐󿄤􎽏󏓬􇿂🟻􌂏򞯤􍀀𡌀􎂯򰟿𰆯򀨑𔿯󰄖􂈟󁣽􎽿󿏾􈿿𿄉􃽐񐐘𗃞􎳸󭈏𿿨󚾏󟀂𛊎򠄖󾂏񞄓􎽐򠏹􎀀񿣻𜻢𿼈􂾐񁀉󌼾񀗰𚼏򠣩𛿿񎌐󾅐񟫢􇅰򟌞𙿑񠔗𒃿򐻿󾃿񀠆𔁰󑀚􊇰򐿹𑻿򁤖𖹠򠯼󽻮􀣊􏷡𯴐􃽠󏈁𙁰󁃿𥀠񁀛𚆯􏜀󶀟񿠓𗃀󡀕𞺠񰧷𚇠𯐝𔾟򎨆􉿟󏸄󾁀󮴂𠁰𐐓󺀱񎈏󷻐򯏷􊇏񐐉𕄿򱃳󶿾󒋻𦾯򟜅􍼯󢿱𕇟𐈂󾄯󿴩􉿐🴗𚺠񮄝􋻿􀋽𙸁🱑􊀿󐀁𘹱🬑𑁐𠬀􋁡񯔎􏼿󞯥𒀠񐄁󳾂𐈅􉀮򁏥􁂏󀣪􉿯򐄕𦂯񠇺􊷠𰜂𘁰󁣶𐹮򮃷𚿰🯹𐾯񟻼􉂀񐟶􌾿򟗼􂿟󿤊𔾟󯿻𒿿󟟽􍀿񠤀𒀏󯯹𐁀𯷷􎿟󿰂󳿟󐇾𒂐󰋼􌀠񀳶󿀠񏜁􈻠𯯺𐿠𿟯𒻟􀓻󵿐𰯽𖀏􏬑􊀠񐄈𑿿񀋼𓿏򯜀𓾿󠄌𗻯򰈀𖆐񟻶􅷟󏈊􇀡򟣰𓾏𠸚𑅎񐗬􋼡񲀧󾾯󯬓𡺢񀻸󒆯򟤌􃿎󠋵𭿐󞫺􇺱𮟷𞄞󱋸🀀󐇻􌾏󠓿𑃠򞟼𗄎𰳮𷽟񰏯𢾱񞴆􎿟񀳻𠂮񯼖􎿟𿧡𙶯󀠅𞀟񐔓𓽿򐧥􎁟򠫿􌁡𯗸󶿀𞼓󶃿󎜄􅁞󱃩􎀏󰼄𣀝󿷸𛿀񀴎􍈎𠘋𞀐򯻱󾼯􍛪𡼡񰏯𖳐񟟵􍄠򡤒𠅰");
static const Tensor<11,64> time404(U"𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐸂󭤻򦬑󣬈𳔓󐙭𼏁𜜈񌭸󵐼𥫳󳲥󬰃󄛠𯎺򶾒񌘭𥠼񤘂󓱩󜋃󘮨񳏎񍰯񌷄򲸼󗳟򣭁򞏣󔨴򽎵𤭂񌃗񳘼󑒀񣲂򶉳󋷨򤎶򕪇񌏲󳄼󽅲𓱵񯬳󃚫𺏂򭁷񋏃𨌻򰽛񃩗𼘳󀏂𧏉󢘡񋍇󿄻𤓑󣮰񱶓󂶰񼏂𿭎񌑷񹨻񳠆򳱘񏦣󐲥󐎽󮸰񌩾𲌼򷆞󣭲󩥓󝺰򈏂񍒰񌍺񟤻񹈈󳮦񱉓󗇇󹎰𚎲񋟴𐸼򈣕񳳧򰳳󎻑𷏎󵤏񌉃𸘻𲍀󓰩𱼣󏶗󖎿󭸆󹆿򏻹򈁡򂈘𞃐񽸔񦻱󰽽񌿿󐮡𦂴𢹇􁭀񶤄􅽁𡘃󤇑󎿱𓾀󌨢󑈿񰄃􎾿񑰉𒸭򟤛𣃿񰅳🾱􏼀󫹯󰟮𥾐񟧻𑁰񂘀󃍡󜷳󈵓𐻶󼰐𿧚𬿑󟏩􋿍񑣃𷵰𑠁􏉏𭗇𚑎󠣵􁷜񓰏𡆠􎯷󸀁񓴛𤂿󾣪𩄈󀂺𰌊򮠏𝽝󿋧󡅲󱳼􍅞򯯮󸴢򜸌󘊑񮫊񉴽򮔮󆼎򏇶𜴢񰘈𕀿񏰒󫸃󰫳𴒞񯸏􅴞򒬿񠰏𒳍򷇠񐔐🈁󎿻󶺠򟌟󗅯𑷫𲀰􌣿𠺎𢍿󹆝󰏧򷙟򱘡󻿼􎳖􁭰󐨁񦉀񱳖􄆀񅝨󕻶𾣐𰾏􌣟󻁢񌀑􏺯𠠜􃠒񛔃𵼑􃔃󽭂󦟖􍿱󠢐󽀟򱟮𚳎񟌒󶇏񳵗񟼱񏴿𕊃򧮁􏈫񞼳𐺊򝷧񉃽񔛰󺺱󏧰󣁝𰸀𤶮󟣡򱅂򯴀𖾏񌤩𐆡񱀧􌀍񡯶􎁰򑬩𛅯𱛻𥆫񝷤򁷣񳴋𛆏񯅜󴷒􏳶􍵄򐇉󗷀񼸄􂃱򲐀𣊏򏴊𫇌򨄐􁹞򯷼🺿𬏟𨐐򁐏􍅕󁕿󞔁򒟃󐟲𰻾򽀭󣣴𒆁񿇿󖬞񎃦𐶼񱘁򏃠򞃆􈅰󐫻𝸌􎸉󡻏𼐆󳀻󞨃񁌓򟿞󻛀𐁝򑹠󼒳񗻿󲎁􉷢򏛲𧀎񐐀󭶰򾓨󧁑񾀓񁲐󍸁񆑌򓹃񋄻󬧂󯍋򔚲񩱭񼣣𤋳򝫫𤌿󀭓􅈭󨇦𾑃򨿖󓾤𭁤񃭳򛔻󎹌󐷖󲒃򟴫󝎨𢁿򏠗􇽿򞠘𨆁򏠗􈅿򖠚񸅆񆟸𨅿򏲫𛈀򏩊聰򏟹򈆁􉟸𧽿򑟸𧾁􅠗􈆁򏟻򧾁򏀀");
static const Tensor<64,32> tail404(U"𥏝𳷪񅎓󧿥򾏖򇣇񍨞򐎽󹊈񣴊򌰫󜔎󷯜𴯰񌝒󜠽󉟖򃵼򼻋󒏏󺏞󅧦󍂾𘼼𺉨򓵅󀱣󫷬򬏗񮿿񌡏񨊼󣯷󣷽𑀃󳏈􋏖񪛃󍌪񖄼󟀃򳴀򔃻󧠿󒎵񏤕񎳈󗪽𣓤󃲙򓙳󺏩򅎽􄴸񋆛𹌻񍉦񓭳𕌳󀾢񎎲󝜸񋬛񑨻𳗣􃭂񿩃󈊂񠎲񖝶񋝑򆈻򮙾񓩲󹔳󍅤𩎻򪬬񋅦򡬻򆇶񳬎󵕳󅖱񐎳񨐨񋊧򟼺񱡁𳭠󲚓󌊁𱎺򂤒񋢌񳄻񴺰򓭉󥉓󁽪񕎵󽐮񋽰𝈂𑇺󾬜𣴲𝿴𚅌𼾾𝻍󯈕𑆟𡮩𛴐򐻫󱇒𒛋􂸐񰰓𸾑񮈥󓁑󐚻󧅰􎣢𻮁񟋱񚃱񏠳󶾀󭧊𽺟򡋜򳎯󢼚𕾽𭠖𧏱󑍌񲐰􏠇󲉮񎇤񧶄񐘟𜻃򟰪󘂦󭧖񬃅򗴩󩀞񟴑𩹏󯀷𧄰𲣔󷂡𑻺󯽒𢠛𗉀񂣺󨕞󍴿񃅜񍇜𦽑񏸯󳌑󣀮󟎂󠫯𥉿󬌝󽐅􀞍󦰻􁧭𺽢𯹜􉁏򲐚𨱻񎩌񆍝󱻟󓵐񒤤󣗤󱬏񴐣󝋯󦑤𙬋󊵏󠆜󱏁񵓕󟚻󜋖򴯰񱤕𒒏󎣪𻄐񿨨󨽮󀄗𗃯󠜑􅇯򀰪񜆑󹻪􉻃񄷳򑌾򧄐𽊱񪴍𨋮񍅓𤾢񝟛󄴆񠅧񨬡񠦡򭶏󌄗󪋋􀘴𶉲󯋳𠟼󞯠􈄓񒐘􌊒򂇘􆾏𭰆󽏝򮒮𕴢󟈦󻀢񾷌􁫑򟟶񘇠󒛲𙱞񡌑𷑿󳏴񐈯񰘤󼶡󍨱𝁝􃿿𑏓󲔪󔠓󿿖񎂿𮈷𴏰𡋅𮽳𢉒󸁍򏹝𼺢󋴉񪷑񭇵񍒾𫼜񮊡򞘷􌍾񲷥󱶏𣍌𶖔򲟋񝾻񠇜𐇄񊰷񐉀򓇲𾋢󏛺󲀞󲐖󻮐㒹󯁏񠼫􄁲򯵙𵊠񲉈􈄠󁣑󮹣𽀈󠮱񏔡񔃲􀸥񭹠󠫊𾋾񳴿𵳐𱁔򑉴𷧚򏽃󣧅𶀠򻿧𴃪񷋸𣑀򘡁􀪂򬵐𦋟񑻿񗶿񞏿𪯹󠋠𫿯񟔂񟆱𽟭񽇑𿏝𡲣򌜛󔂝񱏔𠊁򮌜󯾟󡴀󹂐𳜐􀑉󽀺𞄚󎯕𡬵򥩆󹍃󏐋𧇵󐨿󗠒򸤬󮿴񎐝𾭎򏧱󿼌񿱂𣵎񡛿󭱾󤏛񄼿󾤈𰸠񽐋񼳛􂔏𕀱𒜒􆷾񏘓󫉿󽨊􏃡񺄪󨊰𡴞𒊎򣈂𴕀򳻹󴴎򽈪􊽺󡄇򺄰𯟴󧿱򁰃󭅯񞰄𢷳򒳮򬁰򽐣󍲎񎄿󬉙𰞴򱅰򠷲𙆃򯭖𿉪𩲴򑸲􍼆𗎏􍠗𴀎󲌒󿿼򻫖𾍍񂓗􊏬񐲵󜆰񃿊󮅁𐹟񍋽󽯛􁏏񿄉񣔂󓋮􌔢򥬦񆯒𳓱𕁯󨅊󩀟򏷏𑊒𷿞񪻄񰯉񐼓󋦪𝊠򐜳󒫱󭿾𫒌󻗵𒿔񲨰󠀮񣂵󥁣󋿫𱂃񀻓􀌟𰏷򰈑𒧦󩭬򏈕􏿲񂺜򻸟󎼞󪳂􏩑𧻬񠧚󛅻񫫞𐶀𰐭󚆰󸇼𡆁􁃺𐃼𳌙􊶃󐤅󯊡󾣮󼽾󂀛𳁠򱻭𢪏򣠜󳸂򠓪𛂲򃓉𸈒󮼨𦏡򼨆𜍏󭼸𥵠󃧋𩋴򴔀𘔂񏨆𐅝𗗖􁊭򪤵󾏽򴏂󖹻􎏾𡼰񋷮𹶏񉸝򵻐󿔓񃔭󌳭󲀏񿌀󄶎󏟳󹽌򯄀󡫜񾗯𝋿󐛳󈇎񜴜񛂓󑬢򧏿񰸎𳸭񟺿񇲓𴬂񘼰􃿙𻈮󞟟󙟱󡬲𧇟󲈇󳸲󜠣󱲝򁘊󥻮򀌤񔂿󜐏󷒎򄌱􌹁󾁌󷽒򔯂񨅭񱾰񐅋񫫏󦸭򵧙񕋐񲵐𤆟񠴊􇋞񁌰󱷅𢐐󜼬򡟐􎃟򜤔񛷓𱧇𔎮񡀎󲑠𯯪𤿲󭏻􍳼򫤃񢾰򬿾𓅤񍏸񅳑󢜧𹁑󡰑󮌰󠫰𑂽񤋃󿁜򵐝񴓽􄜛񀎭𒚁󧄡􄃱񕳳󻡱񃂬򄯐󶋝𻼫񗒞󋄿𖉍𒁏򹟧􎃠󵇲𗢢𵅯󷼤󮇢𮸺󎚄񢍿󃰲󂡿󗒯󎔆𽑝򬜭𗽋􀯡󞃤򑄊󶵀򙇰𨁣񨇄􌹅񸿸𵼌񾌨𷾮󣏙󡽠񏌜􏻩󑪳𡴚􂬟󻇂񲈘󒻓𿬕𮖃󓇋𧱥󦮾𥵿󜰐󏩥𶍋󾡱񺃗󰠞򛵻򂀄𢋐󳲳􈷒򽿮򓓤𫁽򑶁𐱡󶻈󅎿񗏻𤪀񿺶񖼴𰸎󍿒𫣏𘾒󩏀󺈐򡔣񖁢񮟦񡹮󿼇𔂁𲬝񊠓򂛶𔌭񏄉󶔀󰟰𓈂󀅭󱏽𐍳󅤃񂝂󶉝𣫭񊗲񟀑󿼍򸨌񵉃󞎴𖠓𼾨󮂕򃈂𐃎􏀉󎅞󳧾𺴠𭃯􃾱𓜖񅈑򰨷𣼺󃃢𐒂񐤸󷊄񾓶􏾐𑇿𪧯򡀊􄂯􀠪󊆠𴛔𯬞󟟶񗳄񿓶󂭎󴇱𢊭𱛱񁆟󌣸򹅺񴌆񄍏񭿂𘆆𰱿򯗾񷽿򤵈򼃬𱬾񤙿򏺭񿲶򑰔񬮣𿙰򯃵𤀟񾀐􅲫󿪠𧺭򁛃󵼎𢏝󥓭񢄊𠀁𝬲𵟽򂐛󿑥􂄠򑯈𡳧󇻝𷡶𥍿񥖎𙒡񡌏񡀹󑓃􊹣񭱉񰗎􂸏􄒼񑤬𒂞񙫺󠐏󽱵򑛓򟀦𦆎𿓑𛀾􎗻𻅢򯰆񐇎񟴑𔴴󡯼🻣񮈂𫋀𭴬󔀼񰄵􎴑񟸖𻷯𱇵􅀲󁞟𐽟󐏶񬒯񱇹𯵀򱸣􌶰򒊨𚁂󝫠􈲭򿷧񊿮𱖻󖋯񲼨􅿃򝸑􉃒󂐔𑺐𾯑𓊑򽧕􆃭󞛐񂭭𱔬󑅀򰠱󿹴񜐴񊓏򀴏󫷫󃰱􀀭𝏤󞒝񫔨𤗰񲬅􃲃񯜷𫀏󉇢󽻯󏘏󈩣򳟮􂦒󽫑򊸜𥐚󡻧񣄺򵂼񇍂𕿑򊇕󽠐𤹅񶼬򅒺􉁟񒠌𛒍􁰀");
static const Tensor<32,8> out404(U"񏦿񓴟𮍳󢲺򧏁񖀝󍽴𰲽󪥆񛸀𐀀𐀀𐀍𓾳񋹕󙸻𺠢𓬵􆢓󏈐񬎷򼩻񋗷𘤰񯜈򣃾񾂞򑿫𐀏𢐉񎀝󀀀𥾙𘟬𕀀𑃏󲐗􎬀𐵞󋏋󠫰𐀱􆽔򮔕𐀊񍑍􉅯󐀀󻓃򟐯񋀀🇄񝽔𻌀𐼬󱹿񚁀𐀓󞍽󯀪𐀎򎀗𝷡𐀀𱼩󽣾􉀀𒓳𡲰򧼀𐁼󊸤󎾀𐃠􄊮񉙎𐀍󖄾𕘽󐀀󛉠󞯀𜀀𘆁󌴼󬬀𐉀󿰕񃉀𐀺󼺾𚆹𐀌򮕓𬸡񰀀𱿮􁯣􆀀𐛇񕭣򭸀𐇯󁄔񾌐𐀦󴻼򍬷𐀏񎡿󪲵𰀀𽹗򒊴􎀀𜠛򞼒😀𐲏񨯒𩁰𐀂𽴳񴫧𐀎򣃕񍙡𰀀");
struct Param{
    float mu[D],sd[D],config[64];
    Param(){
        TensorBytes r{U"򕂭񃾆𼓋󻄔򣏠𐀀𐠔񲠽𐀀𐃣𭎣􄕾񭏶􉌥񎅷𱨾󊑛񣻸󁩓􍠧򨏶񀽱񏫞󋠾񄲱򃾿񔸣󚛹򛯐𐀀𐃷򒄾𐀀𐀀𐀀𝛮񾏲񝣄񍪇󀆿𐀀𐁑񤄳󰀀𐀇񢆃񍑸󮬿🛁󣸷󰛣􀀀𐀁񚉘񌀀𐀀𩜠򣫞񛻳􏞼񝏊􇜆񍀀𐀀𾣰񳴀𐀀𛿶򂎾𾾵񏚻󚘽񍲫񳷥򇬃󀀀𐀏󭀝񎓍󰨽𐀀𐂏񦭳󪚲񽏔𑄛񍒢𵨽􃡜򃟳򕱳񴊃󙏍󼐐񏰅񀴿󉫍򃹅񜹃󴝎񿏰𐸤񎶙󸜾𻄩󣸠񚱓󷫇򞏕𷚇񎒸󁰽򩌍󓶅񵤳󰟫󿏞񾇅񎌭󣈿򔷛𳿵󟹳􇏟𡏶򻡮񏈨󵜿􊽌򓸀𐀀𛤌𹏷󔴁񎀀𐀀򨩿󳤍񙟳󤿴򥏐𐀀𐼚򠸿󯧗󓸀𐀀𖷠󄏠𐀀𐑢񐁀󉔲󤂌񑇤𒵲𥐎𝡀񍤯𞈽򄔷󣿋񂚓󱖈􃏳񪂸񏉣𨜾񟧙񃷧񡮓󙷜򷏴𐪓񎧉񣜾򇔷󃸭󈔳􂲢󜏭󼐐񏰅񀴿𖞺󓿧𰡣􋭦񅏼𷾢񏍽𝜾𕎍𳸫󎶓󹸵񳯩񃀼񏖓𔴿𻄩󣸿󵫳򐲕󫎼񫸍񐰃󢤾𚤓􃺤󥷓󱁸򎏬򑟟񏎏󰩀󲯯򃾦󂛓󯦣󈏤󪂿񎙳򳔼񒠼򣱱􌥃󟸉𘏔𱗁񌤡񹔽񢆿񋶥𗹃󷀥񬏪񙷅񌋸󺠽𗹩򃳚񕆃󪑛򐏧򺄌񐂍򩌼𩬰񣲴󚸣󑔥􏏊𹜴񌚎􊸿󆤃􃶡񽭃󕐶񠏛􁱽񍮚𲈽򗎣񃻅󩱻󤍎􆏭򾱷񏂼󘈿󔔛򫺧𒰳󾟫򒏺񠕐񏽱󩤿񏟖󓼝񉃣󳖴񸏩𐚱񎡎񌀿𷺺򳿗򣰣󴗥򑏢󫡓񏏟𻌼𠘮񣼶򚤣􁋾񎏻򯀗񏖧󨔾򕀼򃸭󹏓􎣪񯏹񖹈񎻃󋜾󌶟񓹒𣝳􌑮񚏹󩏋񎍎􏔾󓢟󃸍󡉳󳚙󋏘𖣙񍧄򽘾񨌊񣺚򩦓󯐌񷏰򕟞񎋮𤐿𜦷򣽅񸱓󶌿򔏨󧐞񎂣󈤿񾘭󃺃󕂣􇗣𜏸󺎁񎓺󄠾򪦙򣴫򷟳􌮐󗏯񚴠񏌵񣸿򼆛񃺉󹢳󹪙򩏒󳡰񏠯󌠾򌜪𳺡􅳓󻂘󌏬򩆵񎅸󟈾󝁾𣸺𼤣󲡪񿏠􆽃񎩔𛜾򪦙򣶚򩦓󬢝𮏢󌯽񎳩󏸾󄮍󣸑𞹓󽎵񫏴񌶻񎔎󾄾󔇎󓹃𽾓󾡣򒏫񍣡񎓥񄐾󁦙󳹚󢹳󳪨򴏪񆴈񏋋󌬾񜏙󳿏󣣃􁁚𹏶𺢌񏢹󫌿𙜆񓾉񳌃􃹴󜏯􁅋񏪕󓘿򪦙򣴹򜝳󵗼󉏪񵠎񏄌񫰾򳱑񳽒𥇓􋶝𰏱񤈏񏥵򞜿򼠿󳿃񢽓􈖊𛐋󾕘񎹾󀸿𙍽𓴆򱴓󱱝𭐏񿨛񐒜򚰾񡚘񓺗񓆃󱃆򁏹򺄓񏹊񶼾󡓊􃹖򶰓󳃋􊏢󌯽񎳩󏸾񯂇󳾶򮋃􄈢𰏱򉨩񐂩򌼾󄀞𳸐󋌣􇴫򖏵𞻡񎸳񼰾󔇎󓺚򩦓󮨥󁏝򄃊񏵲󋸾򞪬򃻑򵤣􅬬񅏩򱾸񏣛򌬿󆗺󳼨񺛳󶿚􅏢󜛷񎼳𽘽󘧑󳹝󥂃󿝽񇏥󅠛񎀌𻀽󘷻񣾩򇿣󱙖󢏠󁴝񎶻񨰾󀈰򳸈󫦳󺟨󭏧󟫝񏰥𠠾򪦙򣷶󶗃󱗗󊏬𝏕񍥵󛤿􊍕򓸞𹺳󡌩򍏤񠻩񎍟񔜾񿨈󓹂񾢳󶣟󱏭󳸺񏇧󣤿𠒦􃼢򴸳󼋽򔏷𛨠񏺀򖬿𭥢󃽀񽼓󫇥𙏸𢰧񏺿򜈿𤩌󣾎󪷓󴏉󮏥񺛁񎵷򢜾𐀀𐀩񬃳󠀀򰐀𐀐񒳜󐰿󓽚򓹻𤋣󸿂􅏚󴝡񎻅𫠽𐀀𓺤򀏓󰀀𐀀𐀀𐀀𐀀𐀀𐁜򟐣󳌳󣏰𐁞񓀀𘀿𐀈𔀀𐆄𰀀򐏰𐂀񏀀𘀿𐀈𓼀𐡄񐀀󰐀𐂀񏀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐏐򽜽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀈𓼀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𝱃𐀄𔀀𐠃􀀀𐀊񹯄񌀀𝉂𐀈𓾼򄄳󠃀񇑀𐀀𐀀"};
        for(auto a:{mu,sd})for(int i=0;i<D;i++)if(i<104||(i>=191&&i<208)||i>=256)a[i]=r.real();
        for(float&v:config)v=r.real();
    }
};
struct Model{const Param*p;const float*cfg;};
inline Model trained(){static const Param p;return Model{&p,p.config};}
inline void activation235(float*x,int k){
    for(int j=0;j<k;j++)x[j]/=1.f+std::exp(-std::clamp(x[j],-35.f,35.f));
}

inline float prob(float v){return 1.f/(1.f+std::exp(-std::clamp(v,-28.f,28.f)));}
namespace clearance {
inline V friction(V v){return {double(int(v.x)*9/10),double(int(v.y)*9/10)};}
inline double dot(V a,V b){return a.x*b.x+a.y*b.y;}
struct Track {
    V path[34]{},cross[34]{};
    int ticks=0;
    bool forecast(const Frame&s,int remaining){
        if(remaining<2||remaining>32)return false;
        Ball f=s.b;path[0]=f.pos();
        for(int j=1;j<=remaining;j++){
            cross[j]=f.pos()+V{double(f.vx),double(f.vy)};
            int score=ballStep(f);path[j]=f.pos();
            if(score){ticks=j;return score==1&&j==remaining;}
        }
        return false;
    }
    double risk(const Player&p,const Player&d,V impulse,V step,V initial,int strategy)const{
        V mover=p.p,vel=p.v,enemy=d.p,dv=d.v;
        int limit=std::min(7,ticks-1);
        for(int h=1;h<=limit;h++){
            V aim=path[ticks-1];
            V turn=strategy==0?V{}:strategy==1?initial:strategy==2?V{40,0}:
                   strategy==3?unit(aim-enemy)*40.:
                   strategy==4?unit(mover+vel-enemy-dv)*40.:
                   strategy==5?unit(path[std::min(ticks,h+3)]-enemy-dv*2.)*40.:
                   roundedAccel(limited((aim-enemy-dv*tab.drift[ticks-h+1])*(1./tab.act[ticks-h+1]),40.));
            dv=dv+roundedAccel(turn);
            vel=vel+(h<=3?impulse:step);
            enemy=enemy+dv;mover=mover+vel;
            V normal=enemy-mover;
            double rr=sq(normal);
            if(rr<360000.&&rr>1.){
                double inward=dot(vel-dv,normal);
                if(inward<=0.)return 0.;
                // Use the same mass ratio, restitution and integer friction as Game.
                double distance=std::floor(std::sqrt(rr));
                V kick=normal*(3.*inward/(4.*rr));
                V bonus{double(int(kick.x)),double(int(kick.y))};
                V after=friction(dv+bonus),before=friction(dv);
                V gap=normal*((600.-distance)/(2.*std::max(1.,distance)));
                double threat=0.;
                for(int j=h+1;j<=ticks;j++){
                    V q=path[j],end=enemy+gap+after*tab.drift[j-h];
                    V prior=enemy+before*tab.drift[j-h];
                    double range=tab.radius[j-h]+(j==ticks||d.cd>j?450.:500.);
                    double room=norm(q-end)-range,help=norm(q-prior)-range-room;
                    if(room<100.&&help>36.)threat=std::max(threat,clip(100.-room,0.,320.)*clip(help/220.,0.,1.));
                }
                return threat;
            }
            if(mover.x<300||mover.x>11700||mover.y<300||mover.y>7700)break;
            dv=friction(dv);vel=friction(vel);
        }
        return 0.;
    }
    V choice(const Frame&s,int who,V base,int mode)const{
        auto&p=s.p[who];

        double danger=0;int marker=-1;
        const int turns=7;
        for(int j=2;j<4;j++){
            auto&d=s.p[j];
            int h=std::min(ticks-1,7);
            if(norm(p.p-d.p)>(norm(p.v-d.v)*tab.drift[h]+2.*tab.radius[h]+650.))continue;
            for(int k=0;k<turns;k++){
                double value=risk(p,d,base,base,s.acc[j-2],k);
                if(value>danger){danger=value;marker=j;}
            }
        }
        if(danger<18||marker<0)return base;

        V away=unit(p.p-s.p[marker].p)*40.;
        V best=base;double cost=1e12;
        for(V alt:{base,V{-40.,0.},V{},V{0.,40.},V{0.,-40.},away,unit(away-base)*40.,limited(p.v*(-.3),40.)}){
            alt=roundedAccel(alt);
            double loss=0.,peak=0.;
            for(int j=2;j<4;j++)for(int k=0;k<turns;k++){
                double z=risk(p,s.p[j],alt,base,s.acc[j-2],k);
                loss+=z;peak=std::max(peak,z);
            }
            double near=norm(p.p+p.v+alt-cross[1]);
            if(near<458.)loss+=4000.+12.*(458.-near);
            double score=peak+.26*loss+.15*norm(alt-base);
            if(score<cost){cost=score;best=alt;}
        }
        return best;
    }
};
inline int act(const Frame&s,Motion&m,int shooter,int remaining,int mode){
    Track tr;
    if(!tr.forecast(s,remaining))return 0;
    int changed=0;
    for(int id:{shooter}){
        auto&a=m.team.a[id];V old{double(a.ax),double(a.ay)};
        V want=tr.choice(s,id,old,mode);
        if(sq(want-old)>.01){assign(a,want);++changed;}
    }
    if(changed)m.next=previewBall(s,m.team,m.goal);
    return changed;
}
}

inline int flight(V p);
// The first three layers are also evaluated on raw, not yet ranked, pass vectors.
inline void route235(const Param&p,const float*x,float*out){
    alignas(32)float f[168],h[32];
    int pos=0;for(int j=0;j<104;j++)if(!omit(j))f[pos++]=std::clamp((x[j]-p.mu[j])/p.sd[j],-5.f,5.f);
    relation(x,f+91);
    piece235_0.run<false>(f,h);activation235(h,32);
    piece235_1.run<false>(h,out);activation235(out,16);
    piece235_2.run<false>(out,out+16);
}
inline float priority(const Model&net,const float*x,bool late){
    alignas(32)float z[32];
    route235(*net.p,x,z);
    auto p=z+16;
    return .86f*std::tanh(p[15])+.38f*prob(p[0])-.70f*prob(p[1])-.39f*prob(p[12])
        +.12f*prob(p[13])-.26f*prob(p[5])+.11f*prob(p[4])+.18f*prob(p[late?9:7]);
}
// Query multiple imposed clocks. The first six limits are relative to this
// decision. The last two are measured from the next exclusive chance to kick.

// Active channels in order: by the whistle, in its last eight ticks,
// opponent first, still able to act, in target interval and residual time.
struct Forecast404 {float goal,late,first;};
inline Forecast404 ask404(const float*base,float eta,float d,float k,int order){
    const float w=k-d,s=k-eta;
    alignas(32) float x[11]={w/24,k/36,(w-16)/8,(w-24)/12,
        (s-8)/8,(s-16)/12,std::clamp((s-7)/4,-1.f,1.f),std::clamp((d-eta)/6,-1.f,1.f),
        std::max(0.f,d-eta)/16,float(order==2),float(order==4)};
    for(float&v:x)v=std::clamp(v,-4.f,4.f);
    alignas(32)float a[64],c[32],v[8];
    time404.run<false>(x,a);
    for(int j=0;j<64;j++)a[j]+=base[j];
    activation235(a,64);tail404.run<false>(a,c);activation235(c,32);out404.run<false>(c,v);
    float p=prob(v[0]);
    return {p,p*prob(v[1]),(1.f-p)*prob(v[2])};
}
inline float control404(float left,float pace,bool behind,bool kite){
    if(!kite)return 0.f;
    float spread=11.f+pace+7.f*behind;
    float room=std::max(0.f,left-8.f);
    return room*room/(room*room+spread*spread);
}
// All forecasts use absolute elapsed ticks. An event index requests a
// counterfactual. It cannot modify the actor's view of remaining time.
inline float strategy404(const float*t,const float*x,int real,bool kite,float eta,float current){
    alignas(32)float u[32],base[64];
    situation404.run<false>(t,u);context404.run<false>(t,base);
    float p[24];for(int i=0;i<24;i++)p[i]=prob(u[i]);
    float pace=std::clamp(.5f*(24.f*x[11]+32.f*x[12]),12.f,26.f);
    float control=control404(real,pace,x[1]<0,kite);
    float horizon=std::min(float(real),18.f+pace);
    float quickBudget=std::min(float(real),10.f+.5f*pace);
    auto fast=ask404(base,eta,0.f,quickBudget,1);
    auto first=ask404(base,eta,0.f,horizon,1);
    float release=first.goal;
    if(kite&&real>=24){
        auto second=ask404(base,eta,0.f,horizon,2);
        auto fourth=ask404(base,eta,0.f,horizon,4);
        float far=std::clamp((horizon-24.f)/18.f,0.f,1.f);
        auto worth=[](const Forecast404&p){return .62f*p.goal+.38f*p.late-.15f*p.first;};
        float hold=worth(second)+.52f*far*(worth(fourth)-worth(second));
        release=worth(first)+control*(hold-worth(first));
    }
    float stable=.25f*p[0]+.27f*p[1]+.21f*p[2]+.17f*p[3]+.10f*p[5];
    float keep=.47f*p[6]+.075f*p[10]-.36f*p[7]-.18f*p[8]-.24f*p[9]+.31f*stable
        +.245f*release+.095f*fast.goal-.075f*p[18]-.11f*p[17];
    float pay=.90f*p[6]+.19f*p[10]*kite-.26f*p[7]-(.30f+.19f*(x[1]<0))*p[8]-.21f*p[9]
        +.14f*fast.goal+.075f*p[16]*kite-.065f*p[19];
    keep=.31f*keep+.24f*1.8f*std::tanh(u[12])+.45f*1.8f*std::tanh(u[14]);
    pay=.31f*pay+.24f*1.8f*std::tanh(u[13])+.45f*1.8f*std::tanh(u[15]);
    float gate=kite*std::clamp((198.f-real)/96.f,0.f,1.f);
    float price=pay+control*(keep-pay)+gate*(.36f*(p[20]-p[21])+.135f*p[10]+.085f*p[16]-.08f*p[23])-.043f*p[22];
    return current+(kite?.45f:.06f)*(price-current);
}

namespace whistle437 {
constexpr int S=1160,N=40,B=64,M=9;
struct Menu{int n,best,solo;int x[B][12];float h[B][144];};
static Menu menu;
struct Answer { Menu menu; int n,pick[M]; };
static bool different(const Menu&m,int j,int k){
    if(k<0)return true;
    auto p=m.x[j],q=m.x[k];
    return p[2]!=q[2]||p[5]!=q[5]||p[6]!=q[6]||p[1]!=q[1];
}
static void select(Answer&r,int cap){
    auto&m=r.menu;r.pick[r.n++]=m.best;
    for(int pass=0;pass<2;pass++){
        while(r.n<cap&&r.n<m.n){
            int k=-1;double high=-1.e25;
            for(int i=0;i<m.n;i++){
                int seen=0,dup=0,kind=0;
                for(int j=0;j<r.n;j++){
                    int h=r.pick[j];seen|=h==i;dup|=!different(m,h,i);kind|=m.x[h][1]==m.x[i][1];
                }
                if(seen||(!pass&&dup))continue;
                auto b=m.x[i];double v=b[0]*1.e-6+.38*!kind+.05*!dup;
                if(b[1]==3)v+=1.4-.03*b[4];
                if(v>high){high=v;k=i;}
            }
            if(k<0)break;
            r.pick[r.n++]=k;
        }
    }
}
static const Tensor<176,32> ends0(U"󈩼񃶺򏖳󧜟򟏐󖂺󎘤񋜽񉑲󋴪􄥋󪤌󑯀􇦕󎀚󦀽񱼾򳱳񡾋󫚔𔏬󫮬񎬄𯔼󌺰𓻕󿼫󘕽񝏚򥐾󎭬񍨽򞼚󫴠󔞫󱌀􅯙񜬘񎡲𾸼񣚅𓹥𦇳󲝥󊯘􆫱񍓑򔢾񇘉򻷓􇉃󶓘󉎭𢴞񋿔򑌻󗴠񳭾񷇣󊵰𵎴𻇖񊒸򼌺𵱂񃬋򼽣򿢃𬎼𢻧񊽔􍘺񶶐𓬧󱻳򺃐󉎮򻘑񋚋򒄻𵄿󓨓񙲣򵧘񒎰񏏭񊅷𜠺𨆐񓭸񠀣󅚲𚎽󬆊񋳯𰔻𽾣𓯌􋡓󅊷𰎻󬏄񊴏󞯠𑀏񞓴􀁿󲄍󖀱񏬂𛾯􀨓􏁡𞘏􅼒򭘋􍻠􁬟􊀾򀾯􈊑񿯉𠈎𿇘󍃐󯰋󹼮򾘐𨃲󟜍󯔿񎸍𤉺𓳡󔈐󐔜󹶂񲻢󴉞񂜢𚰟򀬑𣾽򒴆𓀰󣛐󉋮󁐟󹁁󢃑󮽱󮷯󪄁𡰭𘻱𱇡􎐟񢷥󽁯񂀄󸍟󀼐𐲏󯏑􋾫򰨘􌹁􎋗𤴳􊈀𪁲񐘱󚁮󃋪𝽟񰅓􈽀󠁄􆹟􏜅𼾌򲒁𧌭򽣩􇮣񣔜𕾰񱇛𳽑򤃚𣪭򐺠󺎏񐞾𛽽񢊿􈉰𱇰򼍏󲇄𦄥򣓯󻻎􂬎𑩞񐿨󝾽򁇥𩄁񮻷􃹟󠠢󨄏󝻗􁽾򀐇𧿂𰤰𦴐򏻍𾃍𳓋󰼾󠻸􆇿𲘚𑀎񱗐𖷝񀫾󽺐򿼗􅾅󭛻󻌳򎠝𓾀񀫼𨁏󁤱𭅰𯑉􋷎򣣪􂉎󣳏񃄠񝠋𴭅𒻵🃟򠗬𵸢򡷖񒻭󞳂𕁐𠿠𓊲𠟑􀿯󂤛򤋎񾬀􀱅𮸈𲻜񁘄􈃃򡗒􈁢󁸒𓺱𡟗􃌼󁀎𩿀𑜑􈄐𮸅󻂟񝤆􃃐򿸢󗉰𫓇𘆋񤔎𚇲򡄂󸿾򞬐󷁛򀄬󮄐񔈎󳀟𢛟𓷑𠡄󢼀𑇜􂄾񰃆𻲯򀘅􍄁򼸘𔁿򰔮󙻟򂤵󶁭򾓹𚽒𞸓񗌰𣏾󳍐񏳠􂆮򾐈𷖑򏿕󵌾󑯺􀅑򲐍􄴢򰗸𛂝󠤇𗺁𐨛𞃝󑻼󱽢򕗾󾺛򱃶𔲿𿝒𡀾򑃩𵂲񯀀𘹠𡣐􇽐򒛸󿄀󰰕𳁽򓼊􇳞򿇃􄂏񟯰𚲟򾧜􀿞񽯩􀾝񐠼󩷯𿿳񁹠򀇼󮹲򝨜􍻳񯔍𕯰򿌻𕿍򏰋󝈱񰫬𑅽򰘐񊄍򢨆􅵀󓗧􊁏􀫾󴇡񀀡􃋎󉰓􈾁󾸾𗀀򠀧𮹒񞄅𵽯🣚􁶬񳇦󿆚򫴛񔸓񌨬􄑰򜟘󜍋񁻩󿻿򠻺𯿒𐗠𧂰󟼘𪍡􋳁𢁏򮋜𷉀󫗕𿵃𠘂𘶝𾀢𛳟򞧔𫧍򰪼𾏌󀟧񈆋􍂱񇳐󏇥􂸔𞘚󨺐󱰶󱃞󑬍󻆟񎷶󩽟򀏺񂌍񀠝󘌾󁋭𸄢򀰈󹃠𞀛􅹿􋘙󸸱𐗿𝿲񐤆󵻒񼳻𶵭𱏋𡁻򣄒􇸶񐐚񖨏򏘅􃱿񑴉񆰪𢔛򏅽򟸕􍁜󟔃􉻯󐀃󶃒𬐔􋁡򽃽𛿐񎳸𯻱󰧠𬴰򡃫𯶦򋷳𖎀򌁈󠨂󐐂񀽜󒸜🃱󞁅𔇰񾤈󲹰򁘣􈾞􏠮󛻁񿄝󿁠񟏳􌈎򀄌󣾐񀠇󯊠񱫪󐋫󱣚􃇠𴞍򺄏󱠙󦅍􄧐󣍏𷀑𱻲񻯨􃇚񎅈󳒽񘇫񀫴𚀘򑐍󌋍󮃜󢞏󟼐񵏷𡂢𞃧𩂰𠟢􃿞񴷷󷀞񐬞𯇢򞸞􋹢򲌦󇅛􂣝𽸳򿷆񆉝񯬔𳋋򔟦񜇈򏛭𺻏󼗬􅾣򣻬󛳠񲷻𘺡󮳆𷸴𓔡񆓄򁾼𘸳󬗼򪷛򯸥񄳿𝸫𬻾񍛼򼭫񪡞񓲁󀌮𞻭𬘧󳽀󌧭􄐓󑧦𡂼󠿬󤷮򋜉󦀾𓠌󮄎򔿨󶄍𡐶𛀑𮐓󼹜򟳗𦘰񲯤󌮎𡇿󞐁򁫸󔷯𱋖𝠞򞨆񚃿񌻱񊹠𣂔𞄱򁃫󙽙񃻺󥀎𾓉𢿀򯤋𕶡񪤟󺁉󞌷􀀏𫥛𼽏񩴣􃓎񎌢񧐍󎬃𝿑񟂍󁂯󐜽񸎬񕓰􂊱􎝆𛘒񓓪󼈭󡏸􀿓󐗩􁱯𢯜𿱯򟳲􎶟𱬪𔸎𶚼𔦞򂝒񆠓𿈤񄂞򫐙󤬠񢙉􆰯򿬝󑄏𢇸𞷰󙳦񕵐􃔠􎑞𾬝󻻰󐗪󭫑𮯫𢼐􀣤򰿼񝧻󺻯򠀀󪪳󰸙􍁒򠜍􊽒󁗮󨅮򠣷𡴡󱀣󝷍򏄈񤇏𔘇􀃀񱧸񑿎򿼎󠺔񀌣󎵎𒘨񎿣򎄞𰏝󀨛򼄁𿜀𕿟񿔂󫽝񋌤𘈂򌜎𪾑񮸞󑅲𮯝󔁎𰗢񍽽񢻸𶹑񁃯𯷲󰞽𠸭򏻠􎼽𑿭𖆀򿷖𕱢󍷤􀾂򎋵􀈰򊼡𔳆󁣐🺣񰈷󧶣𵜭𦼟󡐄𫂚𱯯𒿞򿟟񗴢𾼡𳏐󀄀𭯾𳃮󼸢󞣞򰊏񢈬󰺌􍿠􁿣𯬼󑱐񝬯𠉱񑩑𠾛次󩁲𜧳𚆿􏞮𩀄𡻝𤼯󒌃󞍮󖻰𿦟󔋤󠅙򔭷􋹏󏆻𾻲򊼅􍲰򼐌󕑭𱣴𪽡񐃴􍒀𽽚󽼱󞠎󅁞󐋙󧶞􃗭􂆠򯠞􉹼򣗚󷉟󞇺𢅎𚔄􎻞򞻭񋄯񝐔𤽳򒻿𓈯񮏯𺒐􁞕􌸀񐟌󒂿񰯩𖃠𠜇🖃򾋝𸂀𮏾𓀯🬃𐋗𿧻𷀭󏸎𻸢򲼚𲌌񾁈𪑌򡗼񑿭󣈔󸈑􏹸񆀫󠟵𪽑𒤅𧈿󰧚󶉐󐷉𗈏񮳍𙽰򟐂󷉢򭄙󰻑򐰸򬵑򠯵󛿏𡔒􄹀𼽍𕵜󯜋􅿎񲐛𘋍󩧴𓿼􋐏𓽏򰼷􎿎𰘹𰳿򰄍󽃌񿊼𽑼󠤆󦂐򠋰𭁠򏏾󀁱􌈏𴽎𥿝𰷡򻔖񆰿󰋹𺷛󑨍􌂅񏗭󭇬􌰀􊐰􅆼𼯿󐰍𐻐򮸃󝄮𑲣𾺏񳌴󽅝򯓴𭇟񲴀󮾣󮏕􃉽𠐑󄮪򐟴󻯡򿋺𵥡󁼞򿇽񾽿󆽰󯿵򯭄񾨏󅴁󮿟󀅽񴰃𢰝񮈉𚪯񘇚򏮴𡋍𙑰󲶮񥲦𒴂򶃐򠧜󏆏𼰝񪺪񰰃𭵵𱴽󛮐􍡓񯄾󀫪𚼀𱸁𜾝󎗤𦁭𡫣𦿢򊬬𭮂𐸷𡽱𿤢􇪯򑽉𢦓򟠑񇂀񀬇󰀮񁸉󌷂󟋹􍅍𽸤󩬂𡼆񚻳񐌟𡒯󯇳𡻿󁼒𠼜󠌢󾈣񞻴򛎠򮀫􅅭򡾺󳆰󔌄􃀍񎤶󜇑񟸅󪏣􎨖󢺲񂑠󘂱񮠕𩟰𒴃𘻿򁿖󳾣򑏻󮅃󽘡𣶐򦾶𐀁񻬕𚷡󮧫􈶑󀜀󰃱󑌃𭀁򬨒󳀣򠷅􇐫񑌝𒎯󠑔󮻿󠴅𣽾򌣢𝈿񎬜󕎐򠨉𝉱񠇵󾅟󍤗𔷾񲌎󼂯𰄌󸈮򡳮󷺟񿜂􃺾񑟂󠶫󞧔󑽓𘎷񌬑󿋿𑴲󁃣􆵏񡐥􌼓򽛧󏽐򒪂𫇔򠳠򑴆𜳷󈱏򍀩𠁱􀛸񑷚󃫯񔀠򏓿𤆎𐣓󾞩񝫯𶺑󮐂􎳐𯈈񙄳򢮰󨲮򛌦󢇠񢃥󈺠𒹁􆅯񁤥󼀐󀌹󸀍򱈵󹳐󡳹𤻏򳋷񭄅񘸉􅹎򿯴􈺋򿨳􉖟򂎽񊍬񲎹𮸚񪺻򀕛񣃓𸄸񼿭񅅮󺮺󖉴󲋘񼷍􅌐񱄍􊴛򑬧􁠮𤌱򄷵𗅵󗿄󳭎񇾁𝃟𣐦𚼛񂰹􄁰󬠣𙶾􌸚𗓻󑴰𡂡񎇻􆴒򛴅󛱬򀻮􅉝󢣗𗶿󫳮𙾐򏘰𱆟򯿢􄅯򆄌󼷀􏰁𐻏򯘚𦇮󛅇𬻴𑼄𫷍𯈂𜈽𯳰𜋫򞳎󅵰񍣤𲷡񱁂󑄛񏛿󽁻󱨠񀵿󍻻𐽄򮷡􅑿🻹𵄁񀃰󲼜󝆺󿅓򑐒𞇎򮼎󽸯򀛫󸚑𱨙󽷅񱬤􂷯񀤙񞃏鋘𢀬󓛚󻿠𡗾𾸠򝫵𦸒𱶮𝥯􎼜󷎎򏐄𭼀򱬇󝼡𰤫󮅞󑼈􅁿񰌧񍀿􎄢𠿀򿸄󭀄󭏲𞍰򯬺􏁑𡰜󟄎򏚳󿀞񱨑񋆀񐳿񪅍򢒤􇄢򭃮𥶈𯈘󿼢񑿡󴋢􁫳򹋊󟷜𫶱𲣌𛷫󏄇󠾁󞔇𠿰򝐂𘺱򿄪𤿰򰇺𓌁𠄒𠃿񮨛󪁃򠇥􋼿𱐙􋸼󐠽𦱑󢗬𔭣𕻙𡁻𯈆𜼯򢤢󈈣񿘯𐃣񝧐𤀞𪏜󌀽𤠫󱁓󪻂􍂲񣰈򑂯򱀤􂨁󏨗𨽅𪬣𷲎𴬌𺰑򟼇󴚑񀏻𔎋񴈯󬼁񰬇󯾟򮠑󋼍󒄉𘎀􎐺𐆿񾣍󷹬񿨡𯉡𞷳񌷂񼼆𒌰򐈪𻌳󰟞􅷿􁤢𤃐򃞰𦹐󰿢􅃀񠻴񆏾򯼆𓺐󱬮𰵁򑸹󼂐󱠤􋉐򍀒􌹀򿰡󾁎󬧶􆂌𑿑􈶰𵠒󀀍򮙏򿽠񂈝􊬝􁀈𔼍񏣐󷽀񞴁𕋀򎃭𯲿񽁓󟃮􎳼􎃮񟏮񂼀򭿹􋹭񀧵𙺐􍃥𓂂򀏖🼭򁮺󴽯󏸅󺽿񑈌𪳾󎜀󨻾󿏪􈿌󲋢󽄟񔛮𗸮򠃔󴸿􂤉𣀀򑃺󤄼󑋮𛎁𛧡𯺲󏌳󠌏󤀌󣾮򗿨𠻒󯙝𦅠򭏦𕹰򞛳񎃰򀃭񏁾󠛯𖿠򾄔󯻿򡋪𒎛󰄑𕿐洖􅽑񾻵󫃂𐤄𴺯񯣿𘻾򐰎𚄯񠰐𑴐􂏲􉈠񱤅󩼰񿆻󙼀󯛘􊲛󯋨􍺠􎘔󠰮󐰢􍽀񐤐􈂂񿼗𘀑𿟺𬲟񍛓󿪟򟏪𠿮􎓿􆹾󁳞􇾠񜜑􈽂񏈕𓄐񮵅􉋠🜊󥎍𰞸𒾎󡧨󮸘𮂥𕆪󂓞󶺯󑡁󠊼󇼎󩀠񢘊𚼎񿯸񐵿򠼍󎼙𣥑򑓤􄆵󝲀󾧠󨺐򠱜󚌀𵄷𤻝򓰙𬓠󐬔󦀞򾋻𱊰񽿶􌶊􁏢𩄯򰫨𨼿񁨉󇽰􎨙􏁂򂋊򑻴򂫢򑲃򀳚󎙥򰬱󅵽򕪁󔥱󿰢𲾯􏈦󧾑񠋾􊄑𾨦𝲀􎈖𙲠􎛫𐼀󞨒𝃒򎃩򼓂񃄉𛐎򒀅󾋏󰠄󰹡󜿵􆁟󐰬󽱴򽀐󥈤󢗤󸁬񲧸𸱱󌨜󧼤󴈧󬂟􃴁𙿚𼋸𢃠񟰥𗃞󣼉􅄿񍶶𫸴󠰝󗽳󡏭󳇠񭋠𕻝񜰃􂽀񌣨𜻡򾺹𸻯􂻬󱆏𽄎𿆰𠋴󔸭󠯭󬿀𮄞𗅡򏰚🷃􇼃𧔀񑳦󗸲񯴦􋷬𬲁󽋓򫟤񐇡󛩂񈍕􈲇𲓦򻏝򃮴򠛱򾲽񢅅򮷑񂫰󥎬󬝱󬄤𱀈󷯯򏟊󶆵񋟙𜉎􅛝𞻛􌏮󹻁𽰊𴾱񯜊󬻟𠣡𼂼򰢻󉽟􎬎󶻿򞠕𶿰򽟦𜾡򰟪𓇎󑼦󱱏􀟄𻽢󁛾𜸠񾰃🹰򻻸򽁯򛍯󿐽򣃒󥅵񜰶𜂱񼧌􂵎򑯊򙻰󰘴𡃰򀐁􌴀񡯶󣽰󯼩𶺞󺔓𘅐򿳽𓺰𰃼𼑠󏼖󳷱󍰅󕂾򂈊𶾒񿗡􈾾𲄴𧁏𑄋𙋀񎻮𒂑񠐅󰺯񑃭𕴡򰤏𘹰񀀏𐱁򏟿𒿠򏨋󐹱񼤋񆿟󰧮𫶰𲌘􎀀򏈳󼎝󞳸𦀽򭧭󘷭𮏫󯺡򣘂𱵱𱸹􌀬򬌃𵶯򮰬𢅀򯧿􁈟󰵁󪂭􍴎󿵎񺔒𤂰𯫝𸷟󁓧🀍𿓭󼼮򱗴􆉰􀏦𪿻󋳲󯂽󡫸󦽐󀬡󞽡򟋮􅽀񂳻􊼀󐙃𨍞󠀰񅊍񱮹𬺢򻔜􅀑𰃾𚽂󱫨󷄠𿫫􇾿󟼥𑋍𒘨􋳰𝉰􅈁𰫪󹇯𑔰󸁱򯫸􍁞􌄁􇺑򑤣𤷣󏷡𠺞򫣱𚺎򢛮󲍁󁃱󺂀񯘓𻄌𾃧𜶌󭌓𣼟𱷂󸾀󑌁𢆽􃧴􉾱𠿪𴎊󡶐𙅿񠧭𕂂􀯤𲿽򐳳𖀁󬒄񊿿񲋆􏵑𛌵󖆬򒳀𲍑𽘍󤇎􍔃󩱿򡄅𦀎󏧽𹃱𞼁𛉎󓯵󽏐󍌓􏯾񃴏􆶏𳇘𦷢򿜐󴁟􁟟񍄴򪩃𘴐񯌊􄂐򱓷𥻡𹴴􅸒󫯜􂆝򏒻󛃮󕯨𼂳󝸈󕖟񱄓􎸀󞤝𰽳󥘔󋿻񯄍󵄯򁃻𑄐򡗵𮸮󢎲񌻿򬄡𢸎𰼍󸊰𓣬𲸯󞴐𚃵򺞁𜻯󣞻􈃬𞶺𻹿򻫲򑴜񀥹񜅮񴄥񬉀򒞾𴼟󐼀𤼻󿐃􄾼񂤀󻀎򜗶􈄂񏴡󧂼󛿞𓄟򰯶𻄠񛴤􀂭󿂻𨾛󽘖𯎀񾻧𴀏񑇵􆁠򑢹񕻿񰯬𾌱򭧱􋺀󯴔𚅱񿧴𘿣􏬐󼾢🸏𭅛𣷕󆇌񹮴𣉾򝨏󳼊򐟽𜾯񯾃𘁏󩯈𒲲󍶦𑸠󮀔񟇔򞄋𣳐򅏜񓃔𱢧􆎎򮀊󇹟󾫯񾆟񃄚󽓾󙸩󗬒񰰫𬁞󡈂𸾃𽼧󧀟𢋽𡹑򑛮񒁐򏫢𝽁񌱂󰿄񂇹􍎏󭘔𫸠򿬕񐽟󍻛󽿴󯐯󿷐󫸟𗀿񐃡𬿂𝯤𹎐𾀒𣄟򐠔􅇽𿗱󜲑򁼍𢳑񮜾󥾝򮗯􂽝󂨑􈷰򫨝𗿲򎣍􂯜񌐈𑶲𬼂󹍎􁛌󔂒󁂻𶂐򽄉󁅡򟼻𑵾𝃰󉅞򰣢󣋝󡰇𗮌󾗛􅻢􀀛󵃊󱳽󷎯􋿗󟱜󟇨𖄪񒯴𲷮󟇵􇂀𝼡𡼍񀓕𦃠򵚫󶹽􏜫𘾞񭓸􊽠󄣈𭆰񞯓󻔿򓔗𡴾򿈃􃲐󲔍󵸟󾟖𙈱򁨓𓀝𮓆񅻲񢐬𙅎򱀝𬃰𷓩𖁂󑎓󱹢􂋖􍹿񃟢𤻲𿴕𠁀󏜒𚷮󝵷󖎯񔼘𔴽򔶖𱔂򝏠󖋽򓾅󨑝񥼌𴀶󁈒𦳯󝧒󬲽񂏍󝆽􀧡􌽞󝿐𵼿򌐬􄇏󱏣𡀯񤘱󗁜򼊮𣼮􎶿󿺄𽈌󸻀𡈛􌍲󑣴􌬟򠇻􌇼򝃥󨶃򁃰𛱢񽐉𖼭񽋻􍆜񠠖𙷰򪼔𗀢󎓦􂀫󬘆𚁞𜛚󼂏󒻫󔼲񟫪񊄿񟼂򬺠򾹄𗵿񬃏󥏝񟄦󤽱󣫗󛴾򀛾🭒𳨂􊄺󿠑󷿹򢤟𤴡󴯡񀮍𲄙􃊉􂓷𮲀򏬓𛶏򯗇𓀐񚮔󲂿򙠤􂻿󮛐𵺐񮞕𚲰𜫘𴅰󑫖𗾫񾣵󍫝򽔀󵊰򎃳𛅏񮣩𶹏򲳫󠳂񶏶𳼡񯗗􀊻񎰊򑺗􂌳򿋟񃫤󔠞򑇰𥒸񸇁𦸍󐟯󔀐񽾼𤺀񯈖𔊡􀯽󲶲󑈠􇀞󏈉󼂟򟓺􈃏󮷹􉅳񞏸󝴭񲐜􏃞򠷔𡁀򌟠󫺟󜄾􀽠𿟄𧅏񃯱󯋛󞫰𫈿􏠙𬶠􀈩󯹾򢸘󞅃񡓐𤽑🤒򂩐򍰁󯸿󓏷􍾱𑐴𩪞򏷚󺽰񱏫𗆯𿀜􌼍𼨅󋁅񃻨򯼐񄋵󹱔񮜄𭈭𭧞򎽁񱌏󝸿񍪨󤼒񁤈𦏛󿓪􏑼񰄠󜀏󑅁􏈴󿨚󰀠󑀀𲸞󟤅🽐򓧮􆆏򱋹􂾺񿸗𲃠񁐭𜅑󯛡𢽠󡏏𤿏󽄂𫻒򞰞󯺰󯠋𐅮񂴕𛲿񁌏􏄿򏏸􌓎񃧯􂁰󀨇󠀰􎔉𿿉𡯽򼍺񾿑𝀏𜓩𑄓󐀀");
static const Tensor<32,24> ends1(U"񬊼򻵳򏣫󡸈𵯪򎒔󌾳񘈽󊿢񃹊󢨃󲫀𘯯􋺎󍑻򞈼𽛐󳱮򒞫󥁔򢏛󐓯񍜅񚈾󶐱𣺱𮆛󹘶🯔񄵋񎼰񔎽򕺽𓶎򘳣󦐖񕯢񘴤񎔦񁌻𑦂򣮟򺈃󅣮񯎿򖏳񊹇򂔻󵆨𓮿󀀣󏡎􋎧𐸙񋷊򣐻󠷕󣬹󑑓󁦴𓎽󇜦񋪐򳀻򘄇򣮀🄣󎝜𣎽󹌯񋤷󳘻󽂠󓮞񅛣󈪬𡎳񁶬𪖒󱴡򠙰򋬘󶈳𼬌𾸰򟷾􍺻񑃹񣴏󑿍𴇝򝱂󸋁񌶬򔗄󾛜𶐲򿧞󓀆󿙥𘄏񜨜񟹱򷼴󼷑򡫁󋱀񫗅􂱃񽗰𠀕򸇸󮾑򜸸𥾝󥃓𱟽񵵿󠝎􀜫󏽿򐫬򑡃񰐞𢊁󟎉􇺶񱖛󋾨𩤈򣻁󘇳󞑙𱒁󑹡񓷞𯈿󰽔󈾏󭑃𲰱򽜖𙈲񟓧񌙙󟯒𙀤󈇭𪂑򃌾􍸢𠼍𲲾񢪯󱹱𘆁󪩝𭫩󐶯񩐮򻼌񍠭񖐹񢀶𚅑򤿳􋶝񐧨􎄴񏳨񕉅󀈟󘪅􎶩𦈁󳐗󎹅𽼏񑉎񬺠𕎝񫣘𘁏񝻤򤷾󐍆𫇿𳍋򨷐񵣧󜃇􌺥񓶍􌦢󮉼񚦻񉳜󎛽󨹺󳊫𹺝𿷙񵄍󂸁󪀳򁠈񊠔򒖜􏨒󢻹𪻏񕐇󚋄󒻻򃸴󪿚𦰾񑳪􁢄񑀙􉎛🿕𺋢󑃷򷴎򌠄𩓢򰌺􁺡𔣥􍣮򝻸󗣍򨸾󶍎𞗨򯊐𰲻󠗤񏒁󥾍򥟯񒊡𾸜𨠒𮝄𢀢񟴪򮅀򟂡򽞏񜞮󥠓򺔄𛻊𝬉𵂊󾘻򃱌񏼟󐊋򞀞􍩃򡛦󷁆񓛵𿌿􍓆󕏲򶟥󓮎򭼴󃾱󐠻𐈲󽄛𞉣񞻪󠸿򁰢򷪯󯟦󰌠򻳵򟁮󀮮𜆏󼺜󴄌񮚖󇵬󽳼𽷁𶪄𽴻𓳝𴹛𡴌𬄌񥄼𕂾󐔼􍅑񡸿󩳿򒽇񔺆񔔤󳁭򁬌𛎿񽯮𳂁񲂫󣻵񻏤􍵟񳓺􊗀񐨊𽽸򾴃󽗔򟃝𩺤򤧹𗨒򚄰󻐣𝖎󝌏𚿵𠵻񘜏򏯌𿨢򑱿򑙧󳁬󠫃񄺐񐺺𳯎􋒇𷏀􎈧󯃲򾻲􎎻󭠯󼷷􂒁󣦽򃍿􍸑񋶁𻼾󩨇🿍򆸀󮆁𿘎󚸼𥬂𑯃󅕿𝆣񁅑񎟾򿟼󎻐󯭀􄉭󭤂𪰡񩳒񙉱򂢶󉏏𯾰񅸬򜀻𔵪񌼥");
static const Tensor<24,8> ends2(U"񠿷񛵑񹌛󑰤𺏫񑡗񍪟󩸽򷒘񫲣򄈛󽋯󜏬񊤳񋀇𑄻򺾮򣨢󏊓󉐆𡎲𺀈񋧊򗴻򬻐󃰬󴄲򷽸򍅠𰂰󼃞􇿛󊧈𯓤𧈝􍯆󡂏񲏪򏕕󄵜𴊰󯨔𢔽𱜱񣌒񴐠􍾛󀱐󙂴򵵑򏀍񨺥򩎃񓓛󤄂󯝠񂒥񭴄􁺈𨮡󭀊򛖦𑇞󵯶𳇟򦍄񺹐񀄉𯮚񚟒􋒗𦝂𽁥񝴎􉂔󄽼󩾘𨄢𣏽񵇻󽹁󔱠񉹝񱳲񛪺󽨴󄼍󭙄𨎇򿘁􍽽𾺓򵽯򀓦󺶿󫘘󐢸򒜡󍓎𤬰񭌤󔸘𮀀");
static const Tensor<176,16> timing0(U"򱏀𫻜𛥓󢮱򖯅򢕸󍽗񰮹򍄦𻻇񨱃󞇙󬯗𵆛󍀎𯸽󿗯񓶐񩃋󺿃򐯡󉘪񍳳󺐽󓟉󳴯𯩳󍦃򎎹򥉆񋶗򘨻𳕊󃬡񛈃󀤑𾎳񉽸񋾣󸈻񣬆󳮠򴕳󈵼򼎸񍁽񋯄򐴻󌫱򳬸󸏓󎸖𢀟򟸮𓾏󁠉🺝񏳹𳻰򑃋󜹟񾟡𓀢𐇻𦂟򏰉󱅞񁄛𱾾񯓰𙾞򡯽𐁑񾸁𖀀򞸃񅺿񐄙𛿼🸏𘃐򿜂󪄾񏫾񄃰󍳼𝿐򰜕𼃿𝼏􉽱򠀓𛊰𽿯𗅑󡄠𳀏󰨁񯾰󣓌󶂃򯧙󫽠񀬋𓵀򮳾􂃐􀰁􊾠򏄼𐻑􀀅􆷎􀣿󖈮򿿴𘁯򡨼𣇍󠄔𥾯󀯻󑁐񯐢𘃡򐬣𑋠򱈆𘮝򏤇𶿯񯳭󘺰𹇩􆸟񻋫􎱿񍧫􏶯󀚦󹮯𽃨󽁲򞻳󠹾󰌞󜾞󯄕󿹿񰇞󗰁󐇧󱼓򢌁􍻁󁠩𳿰񯄟𑁏򾸑𠃳󎄗𺐠𑐇𫽰󰰗𚅟𡛻𙎐󟠂🃯򱛭𗺿򯠉𢁎򁰊􎼐󀀕񄋏񏨒𰁏𰴇􎂞􏬄􉾞󯀇𗁎񐔋𘾰󡇹􍿾񾔋􂸰򯟺𙅏󀬌𚀐񐀎𓽮󏷼􀆜񏣾󮰠󠯃􋆑𱝀𘾟򡬭񔽾󁔲󧻽開𢄐񢫵𔄉󌠃𮶞򎴌􌀯򠬬񁂲򀠅􈁑񟻼𙵝򯨁󻸮򠓯𕾰𞰦󿀱񀫸𕀢񂈹󾆰󁧞󿾁񁐨􆽑􀃶𤂀񏼑󥹰󟏧􉂀򮄦󹆡𲧬𐶍󾬂󵅿򠍁𨁐񠨎󾅽򟛯𑽒𰃲񟀮򯸖𧾐򰳞󶳿󭿢󹥟󏛦􉾏񞛎󟂱򮧰𱊏򤄜🲽􁌞􊅿􀻰񅈀񦈆𣁝񰐊𨒒񰀒􋇎򟥈􁄓󚫐𦔜񟟏􉵀򏣾󚴞􏛞󬿎􊳰𙿐𰋧󹱎򰠅󢺱򾖸􀼡𰐗𧁔𚤱𙲟򠘏񐅰󰀌𑃿󱀫𤽾󒘆𔙞򡠖􃶐񟅥𛂠񯓙𑎒񱏱𛺁󡄌𮼡𑇤󘆒󻯜󗆮򱣭􂚝񱴕􊽑𑚻󩲡񞀙𣻱🼚𒾿𰴅󊮻󱿩𨀿򓃻𙆐𮈕𗳫󾸎󭁱򯴶񚅁𑌧󺊎𰤌󻃎󟳹󈫯󿣲󻾐󿇞𢼿񱯽𣽌򠏸𑀿򾗯𔅠񮼄􌂠𿬌􎃮񰔎򞴮򠋹󯿠󠘠𐂓󐼒𞶞򠈁𡾏􁆗𡁾󱠌𙂵񑈜𕼰񿸈𭋱򰬀󸾑񳔢󿻍󿫱󴅛󡛿󦻡񀾊󭲰񏌊𛽄򢏹𝽿񟄾􄹾񝗴򴸰񬻙󯳀󭯕󼵛򐧽𪁟𡢻񅷯򿰨􃺄󃀟𤼎񏌅󜉀𿓭􂀏􎼋𖇠򢨬𢃢󳌶󠉱𲠰񉀣𜜱𧉵󡨰𰸟󀝂𘸎򀈑󻁑񰬶󲁮򰏸󹞂񃀅󬀂𐙚񇎢񰌅𥓝󝋿🁿񱫸𕇏󯗴𣁞󶐪𯄠𡯾􉺯򿏸󸄡𥁄𘀐􀀖𬇂󮴕􌷏󿜋𽽟􁃧𬆐󤌀𨇏𯟳񁂜񜋮𚽠񡃱𢁠󎔱􁃵󱠦𖴒󞻢𠻠򯗍𸽒𰬗󸾀𠀩𛾮򡷰􂌁󏫠󉳁򞜵񇅝񠨳𖻮򢤢񐰾􀈮󀄀􁘝𱾯󯜍񀐁𠏯𗂁𰗌󬽞󕴒􌵨񟇝𔼰􂈀򧈁🌐𐾰𥔮𨾯񋼛𠸡󰸀󓾯񱔮񛃰𠔟𴂭𑄃􋼏񏼃񒄁򍫶𣻾񉃚󻿏񍣾􉦽𾧷𔆠򟃼󖇀𼓅𣁻񍃑𑀢򟐔󦏠񰼧𶂿󎻎𘽱󏗵󻂻񑔁𤾀󏯆󗲀򭿦𖄲򑐇𾀐򟨝𱵢񰔏񑽞󐃗𔄭򎛾𜎐󰧸󟽯󿜥𧈐󭷫𗂀󟗳𪇂򐟿񔼰񢃽𲀀񡌫𨱟󛷀󮯎񚖿񊿽򚫖񌎟󠓑𢼠򰃼𞺝󑐎񉴾􌓻򷯭򻷝򦫓󱟋󏿲򵃽􍽰񟣧𽻯򡠚􋀒𿏼􊃱򟿮𛭰🠁􀿿󳐙𮹑󽫨𔄃􏃽𔉏𐌆𹃿􎴕𩄱򱬂󺿠􏤁𤵱􏤂񍻿𼔂􏈯刜𲇟󿌑󲊡𿨳𣈢𭯶🈍򼯧􊄑𝼑𺯍󟴘𬾾󞃝􏻐򭌆𐳟𽿈𷃎󛶘󼿐𢃖𙀋􁛮𢼱񐔃񾈱񀇳񻁜󂂭𨅍񼀇𲺯񯟚𢿽򀒕󢺼󵴿􄫯򲄩𐃒򏈀𺅠񞤞𒁎󗽒񇃰򁤑􌃼􀋶􀂰𿐮𶄯􀨐𘼱񳐖𞁟򠄂󣂟򑄆󹿡󭤮󽅀򍃻󰵡󣠖𔈟򑺼𨼡󒠐􊻬񮳳􁾝𯀟󎷞򮰖󵁏񮂹􊀡񐴎𔂟𐤃񙎀򏰐󶀀𭐇𑁎󰯶𯁛񀰙󕿯󯓾􎃿񭛤𖽏򟼌𒈯𢇶𙊟񯗽𑾎􀶮􃁯򛝁󨲫򯛮󩙐򲰢󲂐𮋞𶅟򏜡􌐂󡼬򼹱񤤛󜶰𡏌󮂐񠫡𔺃𡈔󶭮񯧙𻿯𯳾􆻏񿟻􍻜򀔈󦯀󐻇𔼟򑠁󿀿񱔓𵴀󱠗񮅓𲟻󠁓𜐁󏋏񟠔𖑁󢨮󴳁󂰴󵴍󠤑󔃜󯠒􍈐򯐄󿽏󡌕𣿿򵋽𛾢򒛽𠇐񽨇𗉐𐔋🼰𒓽􈼽򫼧􍂐񑼒󦴟󰣬🁟򒰆𔃰򦀌𞃝򾧰𫉟󟰝󽻡󝼠𦿥󮼗𳸎񡌯􎸜󎯽󐃠򝀏􉀐򿓸􉽐󏟡𡇠񐋺󸀐񟃟𢃔󀧭𒾐𞐜􁃯𯼏󧼏𑋏𤿟򎴁􉼍𞿲𒺰𿯯𧺰򠓷𳂌􀳴􅼠󐻽󽋿𲈃𐿱񢸊󞿯𱣸𕐭𓣵𨁑񀗠󎁀򾴀􏺰󱃬𠐞򰀞𘽐󯣶𱿠􅻴𥻾𯼎𗃁񰈀􈀿󱬇󪀯񡷪󝀯󂋿󴃃𿳼𮾀򰔚󾿠𐟕󹂝󭄀𜑏𜘏􍃡򞼢󵅒񎋮􋃯񌃭𔹟񰘅𖽿񡌁􏿰񿋠𔸱򹣣𜶾𾿧𸊀񺖔𖿀򯇵𛻂􁬂󺺰񀗨󩼯󁐁񉾡񽔊𕃰򑋴􍵀򿿅𾶮򯞬󮹝􄠦󶲂򤈟𛾯򁃲𛃝񏫾􃿾򶬬𤀠򿫴󷽾񯷫𔾠𭿈󤷍􂃭𗼾􁿩󶽑󮧽񐎒񀛿𖿀󏳴󽿿󾐆􀈀򟣞𕻟󜧷􇿮󟿮𐽔񮘟𖀰򞳢񕄀򒏿󮿑󡀁𘀁򟣶𗻐򎷥𣀟󏅆𦼮󯧽󽹰򾯲􇶮􀧹񈀰𡔎𘃀񑁿𨆭󳀢񖔝󠇜𭷠𯚰􁁁񀧙􋿍𼈈􆄖😍󚭐򏨅󳂽󾴰𗄀𡠂𗂢򯻭𔇠𣨏𤁏񐣦􋿐򭿾󺁱󏻻󪺋򬀋򾳾񪻪󂱳񰫋򾾳򴒰𘪻񮆪󰩪򃸌󕫿񄽒򮄹񊫭򑵘𪰤𻭹񍅮񴧠񘲩󩥛􈆪񍂋񹳖񞕰􏿨𫀤􎈤𜠞񟤡𲇍󾏼𥾑𺄡􁹲򰷻󱽮󡔌򑲧􃔀񔮹𒍿𕣰򃽢𗆳󞃯𲴯󰗷󵃐􃋿󣮀󹛉󱲟𹞦񅀌󪻌񠌌񠖺󌸉𾞠󄈠𛺮𐎄󪘌򒬾񊇫򠧳򒆵򟰧񅮖蜨𽚏󜣚󒈡򫦜𖭹󛂻񌫫󮀊󜸡􅵝򿀧𩺱􎟬𦁠󮟙󫽟󐳙􂲂󠈹񈠕󹟈񭭜񨅍󻢨򰿸󪋏򥃡𪅙󿧸𫀰𮳹𰾯󿻊􏾑𯸨𕁆󂼳𖼐񟤊𔆠󐟾󺼱񁄙􋳱󬪽󰶽񻯒𺽼󫧑񡋨𢖁򳻛𢢎򑓖󻦁𨟷􏫜񩎀𢓯񓃛񍔄𴿬򻜲􏃂򀔻𫊓󌘶𡅥𒐩𓿒􏤄􍂠񱌉􃀏󿫷𣿏𯷩𘆡󀘋🿰񡴮𢁯򾸁𨻞󥔡𮶯󐨓𽊰􀈮􂺏򏧴􍽾񿓿󨯠򍄀");
static const Tensor<16,16> timing1(U"񓹊񃸐𓉳󱸕𼏬𱣛󍍓󼦽񂡆󛹗󱷻󚞻򕯠򲌆񉎕󙈾𫨝󃴦򲉋󻨸򇏦񢗤󋙿򦊾񌫺򛻷񐐣󉁜񉎴񗅻񋽻񣔻񅟷󓭪񆟃󄒾񑎴󅭗񋠨𩜻񕭸򣯡񋓳󃪳񸎳񍹁񋭀󗰻򁛹𣬞󐘣󎼵􌲞񁜐󤫫𶱟񅛴򷔯󉿄򮗏񱇟𵏚𠳌񏳌􉺲񾜁󹪞𡧻񬏽󖐿𓆒򤊡󷝁􊼀𣊎󣙝𔜲򗿧񈖒𡘵􉅧󼃃񊴏򻦇𛩰򼧎򑫈󲍷𹋰񗬯񝐴󰸕󮚓󟳬𗇿󽇔򷐚񿧥񽳠𑲯񋓌󇿵񖎐򾰊󏁻񢗂󔬗򃡮񌗋󘒁򑠘𨄊􂨮󟸈󁑜𔤥𫈇𲛝𛍟񒂩򏣍󪖰񭭝𫍯󏓁󹽿񃅃񝁆򑮻񎖘󋽬󨆁󥟰򲵀򄀰𔅂𤃧𓈐𕾲󿫯𛹶󵤥򃍍𞸰􂔮򿪖󊺞󴠫𭖡󯭥񖍯򛪜𐣈𨄀");
static const Tensor<16,16> timing2(U"򿖉򻷠񍫋󟌈񧯐󤢲񍬩񱰾񭧔󃸲񉺻󯅁򏯙򣡂񍀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐃼𵦃󌏞򈎶򁱮񋭦𨌻򶱆󣮠􅮓󋶤򫎲񃹈񋂄񨬻񯜈򣁟򀢓𕽰򙌅􇂉񀗷𘤰񯜈򣁟򀢓🶮𘵁󮠔𡎠𐀀𐀀𐂄򜻏󓔷􄻞𐀀𐀀𐀀򑌯􎓆𜀷񅬀𐀀𐀀𐵭󛋻󭁑򎨩𐀀𐀀𐀃񂶹򼆎򱀴񥀀𐀀𐀀𝠄񑔂󢘷󳯠𐀀𐀀𐃖󠷀𮗰󪓱󐀀𐀀𐀀󐪘𠐢󼂏񿸀𐀀𐀀𐐘𩆮򚃣𷼌𐀀𐀀𐀏񁼣󿢺󝣁򅀀𐀀𐀀🙁􈄣񠹅🦐𐀀𐀀𐁮𓒯򏗹𓬨𠀀𐀀𐀀𕁕𪷶󥀒󯰀𐀀𐀀𐖵񳁨񪂺򘟰𐀀𐀀𐀃󕣪򑂭󎄌󿀀𐀀𐀀𒝑񃽸𨆁󴆀𐀀𐀀𐀀");
struct Param520{float mu[176],sd[176],amount,curve[9];Param520(){TensorBytes r{U"󮉌󋵂󳏓󹜅򗯖􄖮󍑌񌨻󄗌򓷩񎀳􅛢򅏷񉇱񎰄𰼾񓣊󳶅񓸣󵶊𶯧󬊫󍝄𥊼򏧳󣸫􌍓󰓬񘏝𧓗񍴥񄜿𖱜􋴺󳍣󨬓򫏜􍢉񍢔򖴿􄺬󳷰򤘃󼔺򢯌򽚫񏄪򞮽󽝪󓴞𮳋󇀨󗏴򒢇񐟇𭠾𜂀񔁕𶄤𜳑񀐏󫊉񐀄􅄿񟩍񓿢𠠓􁒎󐏵𰑬񐗆񃙀󶾨򃽂񍯛󬹠𮐈򤯄񏙳򢅀􉄺󔀭󴰳󵮝񆐀󫢽񏵠􂅀󙄈򃺚𬺣󿮜󽯟𢢫񐦳򦜿󈝛򳽔󼡄𚻜񭐄󷜝񐃮򬬾𯻤򳾰򷴃󥫝򯏙񣸖񐤴󣨾򄤜𣰓􈲳󶂝򓏤󗙪񎇬񃨾񾛻򃽣񆠳􏊵󡏔򬑘󍟇򎲽񧲘񳸋𓻋󶪆𓏳񅰯񏃿🰾󇤺򳿉󟄳󻰳𔯢𴽄񎜆񣨾􋐼򣨒񳂳􆒯񔏫񵇮񍩑񩼽񠈘󳷅򼅣􉎋𙯱𽪐񍚬򲜾򍨥򣿱𪖓􀴹𠏣􍘝񏿔􃀾񅩺𳼘򦤃􂦱򙏿𵕀񏲛𬜾񸕞󓵐񠐛󥲮󊍴񏊲񏫹󠮽򨤬󛸟󱄃􇦧򯏔򫭩󌵭񟈺󂠟򓿛󪲳󨅋󼏉񚋒񍁏񡲽򯉴𳴞󀊃󦎯󌏇𖔺񎈤􌐾􆯡򃽕󸰣􎃛󿏶򌎵񎴶󇠿񌔹򳿗𫓃􏖗󔯤󇴮񏠓􈀾񲵢􃺀򔘳򴯃󏏜򬼓񎯃񀒾񡠱󓽜󶉣󰰚򯏞󬃜񎖂򎶽򛷟􃺙򌊣􂺫𽏽񉉳񎆱󨨾󃾥󓹹󹖳􊢨򁏤򠨗󏝒𵂿򯇻𓽾򍰃󲶵𳏳𡴈񎇌󷔾𫇘򳸟󙇓󠀀𐀉𬼗񏨲𳭀𝃎񳵶𓫳󿰠􌏂󒊭񌉽񔸿񆙒򛻃򵴃󩇈𡏺򧾭񎡨򇈾񡴔򣻋򭟣󵺦򄏻𔇧񏹽񒨿򒙾񃹯𖫃󵷊𬏻𷓧񍞠𧠾󈜆񓺿񮆓􅩋𜏷򾿳񎜉򁜿򽖃򣼩򹾣󥉽򤏩򽊽񎾐񉸾𹯨񳼇񯻃󺕴𮏳񭁣񎞛𚜿󂙾􃷑񓂃􅻹󃏪񬏢񏀜񿴿򤃋򃽹򝨓􏬒𞐂𗀠񐹨𡱀󡳹񓼯򆻣􁰳𕐋򈛊񏤥𐅀򷳿𣼹򼭓􌷌󜏖󡛧񏞴񼰿𙃠󤀪򓥴🴰𮐉󗰖񐨓󋀿𲆅𴀽񎓣􈍼𒐏򀑧񎎮򎨿󻲡񄂥󺋔𔘁򱐂񮸭񐎫􀝀𥣂󣿈󠸳􌺇񇏿𩜆񏛋𝐿񊟢򣽩󎃓􉎶񐏾񻾉񏱓򱬿񊩄𣼦񾧳􇢿򩏱򨓢񎻕򺔾񤥣𳹀𪆃􁤲􏏦󾟿񎏱񚘾󱀦󳹹񴕣􇃈󒏯􎴖񏡝򈄾󳥌񣸗򽑓󼻺􎏭򻏉񎉒򊐾񪁸򣻏𧠣󽬑𶏻𴲱񎤾󷰾󘯭򣹤񷁳􍝦𐏱򩨿񎅿񏠾󋑬𣹄񼯃󽽓􁏛򚤑񎎽🀾񦺪񃹠򌡃󲌂𳏬󬳌񍎘𴼿𿅺𓺴󊘃􎧸񜏿񲒟񎝍񉠾󝳌󓴾𠦣􀹨򾏤򓖛񎊩𽼾򰣛򣻏𴢃󶱘󾏠򜧷񎸹񜔾򕵰𣽿󛣣󻄦󇏹򱾫񏙝񺜿󃶩𳿪񒴳􆬺񌏵򩐗񏩾񜰾􁫃򃼐򡇳􌷌󜏗󲮕񎜌򜈾􏻑񳾿񐲣󼆊𲏷󁴗񏜠񠨿򬊑񣾪󛨃󷥤񦏼򪠢񏈞𥠿󅎮񃻉󷇣􇜧󂏯􉻌񎦖􅴿򺲲𓼊򂨣􀭲򲏰􃖪񏢬󊴾󿫽򳺵񊸳󷌍񕏬󬳌񍯛񍈾󙌂򓼧򾨓󶋔􂏯񮌰񎷗🬽󪬼򣻐񙃣􀀀򐏰񋙀񏷜􄈿񥪔򓼛󗕃􆛑񶏽񗩸񏀀𘀿󤞧򓽦󡙣􀀀"};for(auto&x:mu)x=r.real();for(auto&x:sd)x=r.real();amount=r.real();for(auto&x:curve)x=r.real();}};static const Param520 model;
static inline void input437(int j,int t,int diff,float*x){
    auto p=menu.x[j];std::copy_n(menu.h[j],80,x);auto z=menu.h[j]+80;
    int T=1200-t,remain=T-p[4];bool shot=p[1]==3;
    float a[16]={p[0]*1.e-6f,float(diff),float(menu.solo),T/32.f,p[4]/12.f,remain/12.f,
        p[5]/800.f,p[6]/800.f,p[8]*.5f,float(p[9]),p[10]*.5f};
    for(int k=0;k<5;k++)a[11+k]=float(p[1]==k);
    for(int k=0;k<16;k++)x[80+k]=std::clamp(a[k],-5.f,5.f);
    std::copy_n(z,64,x+96);
    float y=std::max(std::abs(z[41]*2800.f)-950.f,0.f);
    float margin=remain-(shot?0.f:std::hypot(6000.f-3000.f*z[40],y)/780.f);
    float reply=std::hypot(6000.f+3000.f*z[40],y)/780.f;
    float b[16]={margin/8,(margin-8)/8,(remain-reply)/8,float(margin<0),float(margin<3),float(remain<=8),
                 float(shot&&remain<=8),float(shot&&remain<0),std::max(0.f,float(T-8))/24.f,std::log(float(std::max(1,T))),
                 float(T<=8),float(T<=16),float(p[7]>0),float(p[7])/8.f,float(p[2]==p[3]),(std::abs(z[41])*2800.f-2000.f)/1800.f};
    for(int k=0;k<16;k++)x[160+k]=std::clamp(b[k],-5.f,5.f);
    for(int k=0;k<176;k++)x[k]=std::clamp((x[k]-model.mu[k])/model.sd[k],-6.f,6.f);
}

struct Row520 {float parent[3],grade[3],hit,late,bell;};
static Row520 run520(const float*x,int kind,int proof,int left,int diff,bool full){
    Row520 r{};alignas(32)float u[32],v[24],a[8],t[16];
    ends0.run<false>(x,u);activation235(u,32);
    ends1.run<false>(u,v);activation235(v,24);ends2.run<false>(v,a);
    for(int j=0;j<3;j++){r.parent[j]=a[j];r.grade[j]=std::tanh(a[j+3])-diff;}
    if(!full)return r;
    r.hit=prob(a[6]);r.late=r.hit*prob(a[7]);
    if(kind==3&&proof>0){
        if(left>=0&&left<=8){r.late=r.hit;r.bell=model.curve[left];}
        else r.late=0.f;
    }else{
        timing0.run<false>(x,u);activation235(u,16);
        timing1.run<false>(u,v);activation235(v,16);timing2.run<false>(v,t);
        float mx=*std::max_element(t,t+9),z=0;
        for(int j=0;j<9;j++){float p=std::exp(t[j]-mx);z+=p;r.bell+=p*model.curve[j];}
        r.bell/=z;
    }
    return r;
}
static int choose437(int t,int diff){
    if(diff>0||diff< -1||menu.n==1)return menu.best;
    Answer block{};block.menu=menu;select(block,M);
    bool sure=false,dribble=false;
    for(int i=0;i<block.n;i++){
        auto m=menu.x[block.pick[i]];
        sure|=m[1]==3&&m[10]>0&&1200-t-m[4]>8;
        dribble|=m[1]==0;
    }
    const bool revise=sure&&dribble;
    float top=0.f;int best=0;float base[9]{},ref[3]{};Row520 estimated[9];
    for(int i=0;i<block.n;i++){
        int j=block.pick[i];float x[176];input437(j,t,diff,x);auto m=menu.x[j];
        estimated[i]=run520(x,m[1],m[10],1200-t-m[4],diff,revise);
        float u=0,v=0;
        for(int k=0;k<3;k++){
            float p=estimated[i].parent[k];
            if(!i)ref[k]=p;
            float gap=p-ref[k];u+=gap/3;v+=gap*gap/3;
        }
        if(!i)continue;
        float fee=.016f+.55f*std::sqrt(std::max(0.f,v-u*u));
        base[i]=(menu.x[j][0]-menu.x[menu.best][0])*1.e-6f+model.amount*(u-fee);
        if(base[i]>top){best=i;top=base[i];}
    }
    int winner=best;
    if(revise){
        top=-1.e30f;
        for(int i=0;i<block.n;i++){
            float score=0,u=0,v=0;
            for(int j=0;j<3;j++){
                float a=estimated[i].grade[j];float d=a-estimated[best].grade[j];
                score+=a/3;u+=d/3;v+=d*d/3;
            }
            const auto &z=estimated[i];
            float price=base[i]+4.f*(score-.35f*std::sqrt(std::max(0.f,v-u*u)))+.8f*z.late*z.bell;
            if(price>top){top=price;winner=i;}
        }
    }
    return block.pick[winner];
}
}
namespace reach567{static float shared[64][80];}
struct Estimates{float avg=0;};
static float margin212[N];static int evaluated235=0;
inline void infer(const Model&net,const Frame&s,const Act*a,int&n,Estimates*rs){
    auto&p=*net.p;auto c=net.cfg;
    alignas(32)static float h[N][48],risk[N][8],early[N][32];
    alignas(32)static float motion404[N][72];
    bool robust=false;
    static float fees[N];static bool can235[N];
    for(int i=evaluated235;i<n;i++){
        if(i&&!(i%2)&&allowance::used(7090)){n=i;break;}
        fees[i]=0.f;can235[i]=false;
        auto x=a[i].f;
        alignas(32)float f[496]{},hidden[48];
        route235(p,x,early[i]);
        for(int j=0;j<320;j++)if(j<104||(j>=191&&j<208)||j>=256)f[j]=std::clamp((x[j]-p.mu[j])/p.sd[j],-5.f,5.f);
        std::fill(f+104,f+191,0.f);std::fill(f+208,f+256,0.f);std::copy_n(early[i],32,f+320);
        approach210::orientation=a[i].meet;
        Space360*part360=nullptr;
        if(true){
            part360=lake360[i];std::fill_n(part360,3,Space360{});
        }
        horizons(x,f+352,a[i].plan.r.soft,part360);
        if(part360)join360(x,1200-s.t,part360,f+352,water360[i]);
        approach210::orientation=0;
        if(a[i].meet)f[479+a[i].meet]=1.f;
        motion404[i][0]=f[383];
        std::copy_n(f+416,64,motion404[i]+1);
        std::copy_n(f+256,3,motion404[i]+65);
        int actual=1200-s.t,post=actual-a[i].plan.r.ball.t;
        motion404[i][68]=std::min(5.f,actual/64.f);
        motion404[i][69]=std::clamp((actual-s.left)/8.f,-5.f,5.f);
        motion404[i][70]=std::clamp((post-8)/8.f,-5.f,5.f);
        motion404[i][71]=std::clamp((post-std::max(8.f,24.f*x[11]))/14.f,-5.f,5.f);
        auto w=water360[i];
        std::copy_n(w+32,16,f+104);
        for(int k=0;k<7;k++)f[120+k]=w[39+k]-w[32+k];
        f[127]=w[46]-potential360(lake360[i][0]);
        std::copy_n(motion404[i]+68,4,f+128);
        std::copy_n(w+60,4,f+132);
        alignas(32)float compact[350];
        std::copy_n(f+0,136,compact+0);
        std::copy_n(f+191,17,compact+136);
        std::copy_n(f+256,104,compact+153);
        std::copy_n(f+368,6,compact+257);
        std::copy_n(f+383,9,compact+263);
        std::copy_n(f+400,6,compact+272);
        std::copy_n(f+416,72,compact+278);
        layer404_3.run<false>(compact,hidden);activation235(hidden,48);
        layer404_4.run<false>(hidden,h[i]);activation235(h[i],48);
        layer404_risk.run<false>(h[i],risk[i]);
        f[383]=0;std::fill_n(f+416,64,0.f);
        auto&r=a[i].plan.r;
        if(a[i].proof>=2)can235[i]=true;
        if(r.intent==Intent::Pass&&r.kicks()&&a[i].source!=31){
            float reach=0;bool late=false,hit=false,thin=false;
            for(int j=352;j<480;j+=32){
                reach+=f[j+1]>.5f;hit|=f[j+2]>.5f;
                late|=f[j]>.5f&&f[j+5]>.01f;
                thin|=(f[j]>.5f||f[j+1]>.5f)&&f[j+4]<.15f;
            }
            can235[i]|=!reach&&r.ball.full>=26.f&&r.slack>=7.f&&!late;
            float threat=flight({12000.-r.ball.q.x,r.ball.q.y});
            float scale=std::clamp((s.left-r.ball.t-threat+5.f)/12.f,0.f,1.f)*std::clamp((s.left-16.f)/55.f,0.f,1.f);
            fees[i]=scale*(.18f*(reach>0)+.0375f*reach+.06f*(thin&&r.ball.full<26)+.058f*(r.slack<16&&hit)+.115f*late+.035f*(late&&hit));
        }
    }
    evaluated235=n;
    for(int i=0;i<n;i++){
        if(!a[i].plan.r.soft)robust|=can235[i];
    }
    for(int i=0;i<n;i++){
        alignas(32)float f[64],code[120],t[80],y[8];
        std::copy_n(h[i],48,f);std::copy_n(early[i]+16,16,f+48);
        layer404_6.run<false>(f,code);activation235(code,48);
        std::copy_n(motion404[i],72,code+48);
        layer404_7.run<false>(code,t);activation235(t,80);
        std::copy_n(t,80,reach567::shared[i]);layer404_8.run<false>(t,y);
        auto z=risk[i];
        if(s.t>=1160){auto w=whistle437::menu.h[i];std::copy_n(t,80,w);std::copy_n(a[i].f+2,12,w+80);std::copy_n(a[i].f+31,20,w+92);std::copy_n(a[i].f+72,32,w+112);}
        float first=2.f*std::tanh(y[0]),adv=2.f*std::tanh(y[1]);
        float value=prob(y[2])-prob(y[3]);
        float score=c[4]*first+c[5]*adv+c[6]*value+c[7]*prob(y[4])-c[8]*prob(y[5])-c[9]*prob(y[6]);
        float window=std::clamp((s.left-9.f)/32.f,0.f,1.f);
        score-=window*(c[10]*prob(z[0])+c[11]*prob(z[1]));
        if(a[i].f[65]>.5f)score+=c[39]*(prob(z[2])-prob(z[3])-prob(y[4])+prob(y[5]));
        int real=1200-s.t;
        if(real<235&&s.scoreDiff>=-1&&s.scoreDiff<=0){
            float live=strategy404(t,a[i].f,real,business(s),float(a[i].plan.r.ball.t),score);
            score+=(live-score)*std::min(1.f,(235.f-real)/72.f);
        }
        margin212[i]=std::tanh(z[4]);
        rs[i].avg=score-(robust?fees[i]*c[28]:0.f);
        // DIAGNOSTIC
    }
}

struct Bin{
    Route r{};float v=-1e8f;
    bool any()const{return v>-1e7f;}
    void put(const Route&x,float score){
        if(score>v){r=x;v=score;}
    }
};
inline int flight(V p){
    int t=1;while(t<27&&!closing::flight.possible(p,t))++t;
    return t;
}
inline bool compatible(const Frame&s,const Route&r){
    return unsigned(r.kicker)<2&&unsigned(r.ball.who)<2&&r.ball.t>=1&&r.ball.t<=std::min(30,s.left)&&
        r.intent!=Intent::InFlight&&available(s.p[r.kicker],s.b);
}
// Geometry comes from the same integer sampler as the actor. No prior shortlist, phase
// decision, or membership in the old attack top-k is needed to participate.
// Integer defender reach for an otherwise clear teammate pass. The caller's
// own catch radius remains conservative. A negative result is a free-run
// witness, not a proof against intervening bodies.
namespace edge599 {
inline V push(V d){
    if(sq(d)<1600.)return roundedAccel(d);
    double x=std::abs(d.x),y=std::abs(d.y);bool swap=x<y;
    if(swap)std::swap(x,y);
    static const auto rim=[](){
        std::array<int,30> r{};for(int i=0;i<30;i++)r[i]=int(std::sqrt(1680-i*i));return r;
    }();
    double top=-1.;int u=0,v=0;
    for(int i=0;i<30;i++){
        double p=x*rim[i]+y*i;
        if(p>top){top=p;u=rim[i];v=i;}
    }
    if(swap)std::swap(u,v);
    return {double(d.x<0?-u:u),double(d.y<0?-v:v)};
}
inline double bound(int k){return 1.55*tab.act[k]+1.42*tab.act[std::max(0,k-1)]+.01;}
inline double endpoint(const Player&p,V q,int k,V*first=nullptr){
    V a=p.p,v=p.v;
    static const auto walls=[](){
        std::array<soccer::Wall,8>h{};soccer::make_walls(soccer::Config(),h.data());return h;
    }();
    for(int i=k;i>0;i--){
        auto step=push(q-a-v*tab.drift[i]);if(first&&i==k)*first=step;
        v=v+step;a=a+v;
        if(a.x<300.||a.x>11700.||a.y<300.||a.y>7700.||
           std::min(a.x,12000.-a.x)+std::min(a.y,8000.-a.y)<1426.){
            soccer::i64 x=a.x,y=a.y,vx=v.x,vy=v.y;
            soccer::wall_collide(walls.data(),8,3000,5000,false,300,0,1,x,y,vx,vy);
            a={double(x),double(y)};v={double(vx),double(vy)};
        }
        v={double(int(9*v.x)/10),double(int(9*v.y)/10)};
    }
    return norm(a-q);
}
inline double gap(const Frame&s,const Path&path,const Route&r){
    auto&b=r.ball;double margin=b.full;
    if(r.intent!=Intent::Pass||b.who==r.kicker||margin<0||margin>bound(b.t))return margin;
    arc::Track tr(s,r);
    for(int h=1;h<=tr.end;++h){
        auto q=tr.q[h];
        for(int j=2;j<4;j++){
            double rad=s.p[j].cd<=h?500.:449.;
            double maxd=tab.radius[h]+rad+bound(h);
            if(sq(q-path.center[j][h])>maxd*maxd)continue;
            double cut=endpoint(s.p[j],q,h)-rad;
            if(cut<=0.)margin=std::min(margin,std::min(-.01,cut));
        }
    }
    return margin;
}
}


struct Discovery{
    Bin beat577[2];Bin options601[24];
    Bin race[4],width[4],advance,stall,shift,loose,hold,attack,move,quick,late,secure,carry,wall,spin;
    
    Bin old[4],body[5],gate[4],latePush[4];
    
    
    void test(const Frame&s,const Memory&m,const Model&net,const Route&r){
        
        if(!compatible(s,r))return;
        auto&b=r.ball;int rest=s.left-b.t;
        if(r.intent==Intent::Shot){
            float quality=std::clamp(b.full,-600.,500.)-.75*b.t;
            if(rest<=8)late.put(r,quality);
            if(b.full>=0)quick.put(r,90-8*b.t+.28*clip(b.full,0.,220.));
            secure.put(r,quality+(rest<=8&&b.full>=26?330:0));
            if(r.contact)spin.put(r,quality);
            return;
        }
        if(r.intent==Intent::Coast){move.put(r,r.slack+clip(b.full,-500.,500.));return;}
        if(rest<1||!r.kicks()||r.slack<-.01||r.own<-40.||b.t>24)return;
        bool lateShot=s.left<=30;

        if(b.who==r.kicker&&b.t>=6&&b.t<=14&&s.left>=20&&s.left<=175&&r.slack>=2&&r.own>=-10&&b.full>=-95&&r.gap>=-245){
            auto&run=s.p[r.kicker];int near=norm(s.p[2].p-run.p)<norm(s.p[3].p-run.p)?2:3;
            auto&opp=s.p[near];V dr=opp.p+opp.v*tab.drift[b.t];
            double gain=b.q.x-run.p.x;
            double gap=norm(b.q-dr)-tab.radius[b.t]-500.;
            double side=std::abs(b.q.y-dr.y),edge=std::max(0.,std::abs(b.q.y-4000.)-2250.);
            double space=.45*clip(b.full,-160.,240.)+.28*clip(r.gap,-180.,420.)+.22*clip(r.slack,0.,350.);
            double speed=gain/std::max(1,b.t),margin=clip(b.q.x-dr.x,-1200.,900.);
            if(gain>120.&&r.ball.lag>-160.){
                beat577[0].put(r,.49*gain+.29*margin+1.25*speed+space+.16*clip(gap,-500.,300.)-.20*edge);
                beat577[1].put(r,.29*gain+.17*margin+.59*speed+space+.24*clip(side,0.,2100.)-.34*edge+95.*(r.banks>0));
            }
        }
        if(b.full<(lateShot?-675:-190)||r.gap<(lateShot?-750:-470))return;
        bool plausible=closing::flight.possible(b.q,rest);
        if(!plausible&&s.left>6)return;
        
        int kind=2*(b.who!=r.kicker)+(r.banks>0);
        bool bank=r.banks>0,self=b.who==r.kicker;
        double dx=b.q.x-s.b.x,dy=std::abs(b.q.y-4000.);
        double risk=clip(b.full,-360.,560.)+.64*std::min(300.,r.slack)+.47*clip(r.gap,-420.,370.)
                   +.45*clip(r.own,-160.,115.)-.12*std::max(0.,dy-2000.);
        double tight=.0009*risk+.00014*dx-.009*b.t-.22*(r.own< -5.)-.08*(r.gap<0.);
        bool good=b.full>=36&&r.slack>7&&r.own>=-6&&r.gap>=-65;
        float value=tight;
        {
            Act a{};a.plan={r,0,0,0,0};
            if(r.contact)assign(a.action.team.a[r.kicker],r.required);
            describe(s,a,m,true);
            value=priority(net,a.f,business(s))+.26*tight;
            
        }
        if(!self&&b.full>=-60.&&r.slack>=1&&r.gap>=-320.){
            int sector=(b.k.x>=0?0:1)+2*(b.k.y>=0?0:1)+4*(std::abs(b.k.x)>std::abs(b.k.y));
            int zone=(b.t<=5?0:b.t<=10?1:2);
            double merit=.51*value+.00038*clip(b.full,-60.,310.)+.00038*std::min(240.,r.slack)
                +.00027*clip(r.gap,-320.,240.)+.000079*dx-.016*b.t-.00012*std::max(0.,dy-1500.);
            options601[sector+8*zone].put(r,merit);
        }
        
        
        race[kind].put(r,value);
        if(good){
            old[kind].put(r,value+.14*std::min(1.,(b.full-85.)/240.)+.17*std::min(1.,(r.slack-30.)/165.)+
                .14*std::min(1.,(r.gap-50.)/320.)-.016*b.t);
            gate[kind].put(r,.35*value+.00011*dx-.00014*dy+.00075*risk+
                .05*std::min(5,std::max(0,rest-flight(b.q)))-.02*std::abs(rest-flight(b.q)-7));
        }
        if(good){
            V goal{12000.,4000.},v=unit(goal-b.q);
            double proximity=4000.,course=4000.;
            for(int i:{2,3}){
                V a=s.p[i].p+s.p[i].v*tab.drift[b.t]-b.q;
                V lateral=a-v*std::clamp(a.x*v.x+a.y*v.y,0.,norm(goal-b.q));
                course=std::min(course,norm(lateral)-tab.radius[b.t]);
                proximity=std::min(proximity,norm(a)-tab.radius[b.t]);
            }
            double shot=.00043*std::clamp(course,-1200.,1200.)+.00023*std::clamp(proximity,-600.,1600.);
            double timing=flight(b.q)+b.t;
            latePush[kind].put(r,.52*value+shot-.07*timing+.00021*dx-.00017*dy+.00023*risk);
        }
        if(good){
            double center=std::max(0.,dy-1280.);
            double fwd=.00026*dx-.00014*center-.021*b.t;
            advance.put(r,.28*value+fwd+.00042*risk);
            stall.put(r,.20*value+.00096*risk+.027*b.t-.00013*std::abs(dx));
            hold.put(r,.22*value+.00115*risk-.00012*center);
            attack.put(r,value+.12*fwd);
            if(!self)shift.put(r,.50*value+.00024*dx-.00023*center+.00030*risk);
            if(self&&!bank)carry.put(r,.37*value+fwd+.00047*risk);
            if(self&&bank)wall.put(r,.36*value+.00035*risk-.00019*std::abs(dy-1540.)-.00018*std::abs(b.q.x-8220.)
                                                -.006*b.t+.00005*std::abs(b.k.y));
            width[kind].put(r,.00048*risk+.0003*dx-.00024*center+.17*value-.017*b.t);
        }else if(lateShot)loose.put(r,.38*value+.00043*dx-.00024*dy+.00058*risk-.023*b.t);
    }
    void collect(const Frame&s,Path&path,const Memory&m,const Model&net){
        kite::orbit=false;kite::selected=false;
        bool old=finale::live;finale::live=false;
        danger::Map reach(s,path);path.preview=&reach;
        auto offer=[&](const Route&v){
            if(v.intent==Intent::Pass&&v.ball.who!=v.kicker&&v.ball.full>=0.&&v.ball.full<=edge599::bound(v.ball.t)){
                Route r=v;r.ball.full=edge599::gap(s,path,v);test(s,m,net,r);
            }else test(s,m,net,v);
        };
        auto shot=[&](int u,Kick k,bool contact,V lock,Ball b,int t,double full,double lag,
unsigned firstWall=0){
if(!t)
return;
Route r;
r.intent=Intent::Shot;
r.kicker=u;
r.contact=contact;
r.walls=firstWall;
r.banks=int(firstWall!=0);
r.required=lock;
r.ball.k=k;
r.ball.who=u;
r.ball.t=t;
r.ball.full=full;
r.ball.lag=lag;
if(!contact){
b=s.b;
if(k.x||k.y){
b.vx=k.x;
b.vy=k.y;
}
}
danger::Review safety;
for(int h=1;h<=t;++h){
unsigned hit=0;
V pre=(h==1&&contact)?s.b.pos()+V{double(k.x),double(k.y)}:b.pos()+V{double(b.vx),double(b.vy)};
if(h>1||!contact)
ballStep(b,&hit);
if(h!=t)safety.visit(reach,h,b.pos(),true);
if(h==t||sq(b.pos()-pre)>.1)safety.visit(reach,h,pre,false);
if(h==1)
r.next=b;
if(hit){
r.walls|=hit;
++r.banks;
}
}
r.ball.q=b.pos();
safety.apply(reach,r);
offer(r);
};

        auto direct=shots(s,path);
        for(int u=0;u<2;u++)if(available(s.p[u],s.b)){
            Route r{};r.kicker=r.ball.who=u;r.intent=Intent::Coast;r.ball.t=1;r.next=s.b;
            int natural=ballStep(r.next,&r.walls);r.ball.q=r.next.pos();
            r.banks=r.walls!=0;r.slack=500.+tab.radius[1]-norm(r.ball.q-path.center[u][1]);
            r.ball.full=enemyGap(s,path,r.ball.q,1,false,0);r.ball.lag=enemyGap(s,path,r.ball.q,1,false,2);
            offer(r);
            if(natural>0||s.b.vx||s.b.vy){
                Shot drift;rateShot(s,path,{s.b.vx,s.b.vy},drift);
                shot(u,{},false,{},{},drift.t,drift.guaranteed,drift.reactive);
            }
            shot(u,direct.k,false,{},{},direct.t,direct.guaranteed,direct.reactive);
            auto push=tc::search(s,path,u);
            shot(u,push.k,true,{double(push.ax),double(push.ay)},push.nb,push.t,push.guaranteed,push.re,push.firstWall);
            passRoutes(s,path,u,offer);
            if(solo(s)&&s.left>=8&&s.left<=105){
                turnGrid=true;passRoutes(s,path,u,offer);turnGrid=false;
            }
            if(s.left>7&&s.left<=38){
                enrich137=true;passRoutes(s,path,u,offer);enrich137=false;
            }
            // Preserve shots timed for the final whistle.
            if(s.left>=6&&s.left<=42){
                int d=12001-s.b.x;
                if(d>0&&d<=12001){
                    for(int h=std::max(1,s.left-17);h<=std::min(s.left,27)&&!allowance::used(4200);h++){
                        int lo=exactTravel.first[h][d],hi=h==1?800:exactTravel.first[h-1][d]-1;
                        if(hi<lo||lo>800)continue;
                        Shot z;
                        for(int v:{hi,lo,(lo+hi)/2}){
                            int y=int(std::sqrt(641600-v*v));
                            for(int dir:{-1,1})for(int w=y;w>=0;w-=11){
                                int a=dir*w;int py=VerticalFlight(s.b.y,a,h).at(h);
                                if(py>=3000&&py<=5000)rateShot(s,path,{v,a},z);
                            }
                            if(z.guaranteed>=110.)break;
                        }
                        if(z.t)shot(u,z.k,false,{},{},z.t,z.guaranteed,z.reactive);
                    }
                }
            }
        }
        path.preview=nullptr;finale::live=old;
        for(auto&b:relay82)b.complete=false;
    }
};
// Budget means the amount of time to allow on first receipt. It affects the
// next proposal and the common policy, never the game clock or the opponent.
inline bool materialize(Act&v,const Frame&s,Path&path,const Memory&m,Trained&pol,Route r,
        int kind,int style){
    if(!compatible(s,r))return false;
    bool fire=r.intent==Intent::Shot;
    bool wind=style==1;
    int phase=style==1?1:style==2?3:style>=3?2:0,run=style==1?1:style==2?2:0;
    v.phase=m.control;
    {
        if(fire){wind=false;phase=2;run=0;style=3;}
        if(phase==1||phase==3){
            v.phase.clean=false;v.phase.press=29;v.phase.safe=12;
        }
        v.phase.phase=phase;v.phase.run=run;
    }
    int arrival=s.t+r.ball.t;
    v.plan={r,kind,phase,run,int(wind)};v.style=style;v.source=kind;
    Frame after=s;
    if(r.kicks()){after.b.vx=r.ball.k.x;after.b.vy=r.ball.k.y;after.p[r.kicker].cd=6;}
    kite::orbit=wind;kite::runAt=-100;
    auto f=targetFor(after,path,r,m);
    v.action=chooseMotion(s,after,r,f,pol);v.follow=m.follow;
    if(wind)v.follow=SupportRun{};else joint::commit(s,v.follow,r,f,v.action.team);
    v.action.next=previewBall(s,v.action.team,v.action.goal);
    v.receiver=m.receiver;v.due=m.due;
    if(r.kicks()){v.receiver=r.intent==Intent::Pass?f.who:-1;v.due=v.receiver<0?-1:arrival;}
    kite::orbit=false;
    return true;
}
inline void describeAll(const Frame&s,Act&v,const Memory&m,int direct,int safe,int count){
    auto&r=v.plan.r;auto&b=r.ball;
    kite::orbit=v.plan.wind;kite::runAt=-100;
    describe(s,v,m,false);extend(s,v,m);
    float*x=v.f;int h=256;
    auto put=[&](double a){if(h>=D)std::abort();x[h++]=float(clip(a,-4.,4.));};
    int left=s.left-b.t,carry=left;
    put(s.left/440.);put(s.scoreDiff);put(s.left<=100);put(business(s));
    put(solo(s));put(available(s.p[0],s.b)&&available(s.p[1],s.b));
    put(std::max(0,flight(b.q)-left)/8.);put((left-flight(b.q))/15.);
    put(safe>0);put(direct>0);put(safe>0?(s.left-safe-8)/16.:0);put(count/12.);
    put(carry/32.);put((carry-flight(b.q))/15.);put(s.left/32.);
    put(v.style==1);put(v.style==2);put(v.style==3);put(v.style==4);put(v.tap>=s.t);
    put(v.follow.mode==1);put(v.follow.mode==2);put(v.follow.mode==3);put(v.follow.count/16.);
    auto a=v.action.team.a;put((v.due-s.t)/15.);put(v.receiver==r.kicker);
    put(v.receiver==1-r.kicker);put(m.style200==1);put(m.style200==2);put(m.style200>=3);
    put(v.proof);put(r.banks>0&&b.who==r.kicker);
    // Trace a cohort of possible defenders up to the *earliest* loss at this impulse.
    arc::Track tr(s,r);
    int g=norm(s.p[2].p-V{12000.,4000.})<norm(s.p[3].p-V{12000.,4000.})?2:3;
    for(int j:{g,5-g}){
        V p=s.p[j].p,l=s.p[j].v;
        int first=0,back=0;double gap=5000.;V q{};
        for(int k=1;k<=tr.end&&k<=s.left;k++){
            V c=p+l*tab.drift[k];
            double margin=norm(c-tr.q[k])-tab.radius[k]-500.;
            if(s.p[j].cd<=k&&margin<gap)gap=margin;
            if(!first&&margin<=0&&s.p[j].cd<=k){first=k;q=tr.q[k];back=flight({12000.-q.x,q.y});}
        }
        put(gap/490.);put(first>0);put(first/16.);put(q.x/6000.);
        put(first?(s.left-first-back)/15.:0.);put(first&&s.left-first>=back);
    }
    int sup=1-b.who;
    for(int j:{b.who,sup}){
        auto&p=s.p[j];V acc{double(a[j].ax),double(a[j].ay)};
        int k=std::clamp(b.t,1,20);V coast=p.p+p.v*tab.drift[k]+acc*tab.act[k];
        put(norm(coast-b.q)/3000.);put((coast.x-b.q.x)/3000.);
        put(std::abs(coast.y-4000.)/2500.);
        auto e=s.p[g],c=s.p[5-g];
        put(std::min(norm(coast-e.p-e.v*tab.drift[k]),norm(coast-c.p-c.v*tab.drift[k]))/1800.);
    }
    put(m.control.own.q(.1,20)/24.);put(m.control.opp.q(.80,38)/38.);
    put(m.control.own.q(.80,38)/38.);put(m.opposition.mass/80.);
    put(m.follow.span[0]/24.);put(m.follow.span[1]/24.);
    put((s.left-b.t-8)/36.);put((s.left-b.t-16)/36.);
    put(std::abs(s.p[sup].p.y-4000.)/2500.);put(s.age==0);put(m.control.ours);put(v.source==31?-1.:v.source==21);
    if(h!=D)std::abort();
    kite::orbit=false;
}

inline void rebounds(const Frame&s,Path&path,int u,Route r,Trained&pol,Discovery&d,const Model&net){
    if(s.left<12)return;
    bool clear=false;V mate=s.p[1-u].p;turnCount=-1;
    double high=-1e10;Route chosen;bool collect=turnCount<0;
    if(collect)turnCount=0;
    auto test=[&](const Route&v){
        auto b=v.ball;
        if(b.who!=u||b.t<6||b.t>16||b.t+5>=s.left||b.full<80.||v.slack<6.||v.own<-5.)return;
        if(b.q.x<6100||b.q.x>9870||std::abs(b.q.y-4000.)>3320.)return;
        if(!v.banks||allowance::used(4450))return;
        ++turnCount;
        Frame f=s;f.b.vx=b.k.x;f.b.vy=b.k.y;f.p[u].cd=6;
        auto m=chooseMotion(s,f,v,Catch{u,b.t,b.q,0.},pol);
        arc::Track tr(s,v);int budget=55;
        auto x=arc::straight(s,v,m,tr,0,budget,&f);
        if(x.actor!=u||x.steps!=b.t||x.ready||x.goal||x.deflected)return;
        Route o;double flip=turn::changeSide(f,u,o);
        if(flip<320)return;
        V q=o.ball.q;
        int slack=s.left-b.t-1;
        if(!closing::flight.possible(q,slack))return;
        double delta=std::abs(b.q.y-4000.);
        double side=std::abs(q.y-4000.);
        double value=1.35*flip-.36*std::abs(q.x-8040)-.35*std::abs(delta-1420)
           +.27*clip(q.x-b.q.x,-300.,300.)-.23*std::abs(f.b.vx)+.11*std::min(b.full,820.)-6.*b.t
           -.9*std::abs(side-680.);
                alignas(32)float row[80];int m0=0;
        auto put=[&](double v){row[m0++]=clip(v,-3.,3.);};
        double sy=b.q.y>=4000.?1.:-1.;
        int g=s.p[2].p.x>s.p[3].p.x?2:3;
        auto a=s.p[g];auto p=f.p[u];
        put((s.left-b.t-14.)/14.);put(b.t/10.);put((s.b.x-8000.)/2000.);
        put(sy*(s.b.y-4000.)/2400.);
        for(int j:{u,g}){
            auto h=s.p[j];
            put((h.p.x-8500.)/2100.);put(sy*(h.p.y-4000.)/2000.);
            put(h.v.x/240.);put(sy*h.v.y/240.);
        }
        put(s.acc[g-2].x/40.);put(sy*s.acc[g-2].y/40.);
        put((b.q.x-8000.)/1500.);put(delta/1600.);
        put(f.b.vx/180.);put(sy*f.b.vy/500.);
        put((p.p.x-b.q.x)/460.);put(sy*(p.p.y-b.q.y)/480.);
        put(p.v.x/240.);put(sy*p.v.y/240.);
        put((q.x-8000.)/1550.);put(sy*(q.y-4000.)/1400.);
        put((q.x-b.q.x)/460.);put(sy*(q.y-b.q.y)/650.);
        put(flip/900.);put(v.slack/380.);put(b.full/720.);
        put(b.k.x/240.);put(b.k.y*sy/800.);put(v.banks);put(v.contact);
        V lag=a.p+a.v*tab.drift[b.t]-q;
        put(lag.x/1800.);put(lag.y*sy/1500.);
        put((s.b.x-b.q.x)/1300.);
        put(sy*(p.p.y+p.v.y-q.y)/470.);put((p.p.x+p.v.x-q.x)/470.);
        put(sy*(b.q.y-s.b.y)/2000.);put((s.left-b.t-(12000-q.x)/760.)/12.);

        
        if(m0!=40)std::abort();
        // Use the same integer-friction clock on the far side of the body.
        int travel=1;
        while(travel<21&&!closing::flight.possible(q,travel))++travel;
        int room=slack-travel;
        put((s.left-32.)/20.);put(s.scoreDiff);put((travel-7.)/4.);put((room-8.)/8.);
        put(std::max(0,room-8)/10.);put(clip(9.-room,0.,1.));
        put((room-b.t-1.)/10.);put((room-16.)/10.);
        put((f.p[g].p.x-q.x)/1800.);put(sy*(f.p[g].p.y-q.y)/1300.);
        put(f.p[g].v.x/200.);put(sy*f.p[g].v.y/200.);

        {
        put(r.intent==Intent::Shot);put(r.intent==Intent::Coast);
        put(r.ball.who==1-u);put(r.ball.t/11.);
        put(r.ball.full/380.);put(r.slack/400.);
        put((r.ball.q.x-q.x)/2000.);put(sy*(r.ball.q.y-q.y)/1700.);
        V near=s.p[g].p+s.p[g].v*tab.drift[b.t+1]-q;
        put(near.x/1600.);put(sy*near.y/1400.);
        put((norm(near)-tab.radius[b.t+1]-500.)/1200.);
        put((s.p[g].p.x-s.b.x)/2500.);
        put(sy*(s.p[g].p.y-s.b.y)/1800.);
        put(s.b.vx/500.);put(sy*s.b.vy/500.);
        put((f.p[g].p.x-b.q.x)/1500.);put(sy*(f.p[g].p.y-b.q.y)/1100.);
        put((s.p[5-g].p.x-q.x)/4500.);put(sy*(s.p[5-g].p.y-q.y)/3500.);
        put((norm(s.p[5-g].p-mate)-600.)/600.);


        if(m0!=72)std::abort();
        // Five nominations for the main evaluator. Same inertial geometry,
        // no staged MLP or goalkeeper-specific veto.
        static const Table788<360> tablebids(U"򬎿򫿃򚽋􄀓𘯾񒜔󎾁󟪿𧃎򣽌𯍤𓷩𲰆񛪗񋡎񳅀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀񒜢𣻅󑡃󾩏𒏬𳿾󍩊􀔾𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򑣐򓿵􏵓󶞏򸏥򯬯񏙲􁼿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀񷪷񳼶򽣓􌋲񳏭􁺧񎿼𹈿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐪥񃹕񦬃󰹿𭏢𜡜񎜂𪌽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򑰘򓸏󋱻󕛯򚏻񃚐񏗖𜲾𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󏧙񋴁򱮻󧲁򥏐𖊚󍋦󵦾񻸝񛹅򖊫󲵆󹯣򸌰󎰼򛚾󲠡𫿛𓾫󱃛󼯡󲝇󏤃񯞾񏛻𳸡񛩳󷧯񀯤񏦎󍨅򙼾򅍉𛿛𩧋󤃉𽰈𰞕󏳨񔐿󥯠򫽤𸅻􁙶򓯬򉔋󌕡𓊿񱓣񫾙񔐫􎴔񺯼𞜮󏎟񢲿񃖑𓺃󨮓󾓺񝯢󬤩󎄃񙌾񛛷󛴆𙮓󯮎􍏨󣄾󍼎򜀾󂨃񛽰𯶋󾇝񀯾򣡍󎜷𲚿𽒷򛼄񏕛􍻳򋯺򶦦列򓎿򨱨𻽅𫘛􅮠񧯽񝛧󍂆󈎿򩦣𛽔򦅻􄸧򋯽񺉢󏮼𚚾󚧙򓸊񣙣󺦰󬯤򕐾񐕋򀬿񁒽򻵼󺸫󢞾񎏮𼟶񌺖󝪽󦎠𳻧򂱃󩐎󙏒𥞯񌄨𕀾񈰄񳿭󝈓􃻙󭏦񎀣񍃚𠈿󏢿򳯴𿒃􆶖򔯹􋬩󏜥𜈿򻟯𻻒񒸛󵨓𪯡󉆃󍴝󽊾􍗡񛴓򎞋󩫪󀏎񓗣󋕶񶾽􂄛򼀖􄣌𒄦򼰌񅼆󐢇󻫀򉕲󬁅񳄼𜳖򋰎󣤀󐷎󃓀󡨟񣹠󒑃󱚕𖏳􊭋񎋾򝈾󐅄󓸋񼮃󤬄𽏴𫰀񏿃𤆽񮦐󃾣򶻳󹯒􀏤񋦑񌀱󏄾򋵲񛾦򸌻􇓕𕯾񥷲󎸟󐪿񥈑򫼡񤀬𖺊󯯶񴤤񎜬񱟀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󁃭񃸵񴤃􆫇򹏗𕝖󍩾򬐿񯼌󳴃򄕳􄼜񗯨򈦊󍈸񰡀񣫀򫺭񥉛󵸋񤏺󙋵񋞬𱒿󳃩􃺭򃥳󶊮𸏨򬊘񌷅𰐿񞝚󣾀󥶓􉰶񝏠򳢗󎔎𨬿𰷦󃽇򋹃􁌗󸏫󙅊񏟏󮄿񞖽𣾳񉴓􉛯󁏼񘓗񎾁𭀿񨑱𔃖򅁴𕄪򪏱񭐵񏕄󐍀󳶥𬃳񠋌𙼤񻰌񏞘󏊋򄛀򵬱󬃮𠽻􎴋񅰊󱮡󏂦🶿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򚿀󃾘򎩳󵜒𙏾򠬟񎀟􀀿񎥺񋷭􃛋󪧒򚯝󹕶񌨯񙢽򉗮򫸊򐂻􄁿򏯽򙻼󍧴𯂾𶅚򋹠󍥫󶴗𤏸񕲸񎹣󛔾󛝩󋼪󓦫􈁞𾯲񷨉󏜱򈮿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󢖩􃰳񮅳󫋂򯎠𦣏񎝣󪾽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򹤁򳻙𝹣󮲄򉏛󀸁񍖭𬄽𼓰񄁯򕀴𑐹򠏺󢓺񎣱𠭀񸑾󻸺򻂋􁛢󢏪򞫹󍕈􆚾񘷗򓹎󲅃󳲮򃏭񅾍񍤥񆔾𒎘𣷺󴬃󥨲񈯓󨅁󌪓񪸽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀");
static const auto&bids=tablebids.a;
        float score[5]{};
        for(int i=0;i<72;i++)for(int j=0;j<5;j++)score[j]+=bids[i*5+j]*row[i];
        score[3]=flip-.25*side-12*b.t-.1*std::abs(q.x-8800.);
        for(int j=0;j<5;j++)d.body[j].put(v,score[j]);
        }
        };
    turnGrid=true;passRoutes(s,path,u,test);turnGrid=false;turnCount=-1;
}
// The proposed ball, both accelerations, support contract and receipt budget are atomic.
struct Pool {
    Act a[N];int n=0,limit=24,raw=0,repeat=0;
    int cleanShot=0,confirmed=0,choices=0,forward=0;
    bool root=false;
    void offer(Act&v){
        ++raw;
        for(int i=0;i<n;i++)if(v.same(a[i])){
            
            ++repeat;return;
        }
        if(n>=limit)return;
        
        a[n++]=v;
    }
    void inspect(const Frame&s){
        V directions[N];int receivers[N];
        for(int i=0;i<n;i++){
            auto&v=a[i];auto&r=v.plan.r;auto&b=r.ball;
            kite::orbit=v.plan.wind;kite::runAt=-100;
            if(r.intent==Intent::Shot){
                if(allowance::used(5100)){v.proof=-1;continue;}
                bool ok=true;
                arc::Track tr(s,r);
                for(int j:{0,1,2,-32}){
                    int budget=64;auto state=arc::trial(s,r,v.action,tr,j,budget,nullptr,true);
                    if(state.goal!=1||state.steps!=b.t){ok=false;break;}
                }
                if(ok&&allowance::used(5300))ok=false;
                if(ok&&r.kicks()&&b.t>=2&&b.t<=30){
                    auto joint=pair242::look(s,r,v.action,0,32,48,11);
                    if(joint.hits){v.pairCut=true;ok=false;}
                }
                if(ok){v.proof=b.full>=26?2:1;
                    if(!confirmed||b.t<confirmed)confirmed=b.t;
                    if(v.proof==2&&(!cleanShot||b.t<cleanShot))cleanShot=b.t;
                }else v.proof=-1;
            }else if(r.kicks()&&r.intent==Intent::Pass&&b.full>=45&&r.slack>=2&&r.own>=-15&&r.gap>=-90){
                V dir=unit(V{double(b.k.x),double(b.k.y)});
                bool same=false;
                for(int j=0;j<choices;j++)if(receivers[j]==b.who&&sq(directions[j]-dir)<.1523)same=true;
                if(!same){directions[choices]=dir;receivers[choices++]=b.who;forward+=b.q.x>=s.b.x+100.;}
            }
        }
        kite::orbit=false;
    }
    void encode(const Frame&s,const Memory&m,const Discovery&d){
        for(int i=evaluated235;i<n;++i){
            if(i&&!(i%4)&&allowance::used(6560)){n=i;break;}
            describeAll(s,a[i],m,confirmed,cleanShot,choices);
        }
    }
    Team use(int i,const Frame&s,Memory&m){
        auto&v=a[i];m.follow=v.follow;m.control=v.phase;m.style200=v.plan.kind?v.style:0;
        m.receiver=v.receiver;m.due=v.due;m.expected=v.action.next;m.valid=true;m.flip=s.flip;
        m.tap200=v.tap;
        m.meet=v.meet;
        if(v.plan.r.kicks())++m.exchanges;
        
        return v.action.team;
    }
};
// Compare only continuing choices. Preserve the old best score to keep
// current shot timing independent of the preference within this menu.
namespace zone735{
inline float sat(double z){return float(std::clamp(z,0.,1.));}
// In both directions the side lines point toward the two goalposts. The end
// cut is soft. It never discards the last available pass or changes shots.
inline float cost(V a){
    double dx=std::abs(a.x-6000.);
    double h=1000.+3000.*std::max(0.,1.-dx/6000.);
    return std::max(sat((std::abs(a.y-4000.)/h-.74)/.60),sat((dx-4000.)/1500.));
}
inline float pressure(V a,V b){
    double dy=a.y-4000.,other=b.y-4000.;
    if(dy*other<=0.)return 0.f;
    float lateral=sat((std::min(std::abs(dy),std::abs(other))-390.)/1400.);
    float forward=sat((std::abs((a.x+b.x)*.5-6000.)-900.)/3400.);
    float pinch=sat((5600.-norm(a-b))/3600.);
    float f=std::max(cost(a),cost(b));
    return lateral*(.28f+.72f*forward)*(.34f+.66f*pinch)*(.4f+.60f*f);
}
inline float penalty(const Frame&s,const Act&v,int left){
    auto&r=v.plan.r;auto&b=r.ball;
    double in=std::clamp((left-17)/30.,0.,1.);
    float w=std::min(float(in),sat((236-left)/18.));
    if(w<=0.f)return 0.f;
    float outside=cost(b.q);
    int mate=1-b.who;
    V u=s.p[mate].p;auto cmd=v.action.team.a[mate];
    V vel=s.p[mate].v+V{double(cmd.ax),double(cmd.ay)};
    V proj=u+vel*tab.drift[std::clamp(b.t,1,16)];
    proj.x=clip(proj.x,300.,11700.);proj.y=clip(proj.y,300.,7700.);
    return w*(outside*outside+1.3f*pressure(b.q,proj));
}
}
inline float geometry329(const Frame&s,const Act&v,int mode){
    auto&r=v.plan.r;auto&b=r.ball;
    int left=1200-s.t;
    if(!mode||left>235||left<=17||!business(s)||r.intent==Intent::Shot||b.t<1||b.who<0||b.who>1)return 0.f;
    float w=std::max(0.f,std::min(1.f,(left-44)/52.f)*std::min(1.f,(236-left)/18.f));
    float length=std::clamp((b.t-6)/6.f,-.85f,1.f);
    return w*(.087f*length+0.f)-.115f*zone735::penalty(s,v,left);
}
static float proposedScore[N];
inline int choose(const Frame&s,const Model&net,Pool&g){
    Estimates est[N]{};infer(net,s,g.a,g.n,est);
    float best=-1e7f;int slot=0;
    const auto*c=net.cfg;
    bool clock=business(s);
    for(int i=0;i<g.n;i++){
        auto&e=est[i];auto&v=g.a[i];auto&r=v.plan.r;auto&b=r.ball;
        float q=e.avg-c[1]*(v.f[190]-g.a[0].f[190]);
        if(r.intent==Intent::Shot){
            if(v.proof<0)q-=c[16];
            if(v.proof>=2&&(s.left-b.t<=8||!clock))q+=c[17];
        }
        if(v.meet)q-=c[58];
        proposedScore[i]=q;
        if(q>best){best=q;slot=i;}
    }
    constexpr int mode329=3;
    if(mode329&&g.a[slot].plan.r.intent!=Intent::Shot&&business(s)&&1200-s.t>17&&1200-s.t<=235){
        float z[N]{},hi=-1.e7f;int pick=slot;
        for(int j=0;j<g.n;j++)if(g.a[j].plan.r.intent!=Intent::Shot){
            z[j]=proposedScore[j]+geometry329(s,g.a[j],mode329);
            if(z[j]>hi){hi=z[j];pick=j;}
        }
        for(int j=0;j<g.n;j++)if(g.a[j].plan.r.intent!=Intent::Shot)proposedScore[j]=best+(z[j]-hi);
        slot=pick;
    }
    return slot;
}
// Change the partner's path while preserving the contact point, kick and receipt.
// A variant keeps the same attack phase.
inline void partner(Pool&p,const Frame&s,Path&path,const Memory&m,int i){
    auto v=p.a[i];auto&r=v.plan.r;
    int t=r.ball.t,u=r.kicker,w=1-u;
    if(!r.kicks()||r.intent!=Intent::Pass||u!=r.ball.who||t<4||v.plan.wind||norm(s.p[w].p-s.b.pos())<1050.)return;
    int marker=norm(s.p[w].p-s.p[2].p)<norm(s.p[w].p-s.p[3].p)?2:3;
    V tangent=joint::tangent(s,w,marker);
    auto command=[&](V direction,int mode,int id){
        Act c=v;c.source=id;c.plan.r.run=mode;c.plan.r.dir=direction;
        c.follow=m.follow;
        joint::commit(s,c.follow,c.plan.r,Catch{r.ball.who,t,r.ball.q,0.},c.action.team);
        c.action.next=previewBall(s,c.action.team,c.action.goal);
        const auto&b=c.action.next;const auto&u=c.plan.r.next;
        if(!c.plan.r.soft||(b.x==u.x&&b.y==u.y&&b.vx==u.vx&&b.vy==u.vy))p.offer(c);
    };
    V central{std::min(11200.,std::max(7600.,r.ball.q.x+900.)),r.ball.q.y>4000.?3020.:4980.};
    V aim=central-path.center[w][std::min(16,t+2)];
    command(unit(aim),2,29);
    command(tangent,3,28);
}
// The whistle itself can terminate a ball's flight. Such a path is neither
// a shot nor an instruction to meet a pass. Avoid inventing a reception.
inline int outlet220(Pool&p,const Frame&s,Path&path,const Memory&m,Trained&pol){
    if(s.left<2||s.left>18||s.t+s.left!=1200)return 0;
    Bin lanes[3];
    int u=available(s.p[0],s.b)?0:1;
    const double half=4000.;
    for(int j=0;j<128;j++){
        V d=tab.dir[j];if(d.x<-.25)continue;
        for(int power:{800,715,558,410}){
            Kick k{int(power*d.x),int(power*d.y)};
            if(!k.x&&!k.y)continue;
            Ball b=s.b;b.vx=k.x;b.vy=k.y;
            Route r{};r.kicker=u;r.intent=Intent::Pass;
            r.ball.k=k;r.ball.t=s.left;
            double full=5000.,first=5000.,body=5000.,expose=-50.;
            int at=s.left+1;bool eligible=true;
            for(int t=1;t<=s.left;t++){
                V pre=b.pos()+V{double(b.vx),double(b.vy)};
                unsigned hit=0;
                if(ballStep(b,&hit)){eligible=false;break;}
                if(t==1)r.next=b;
                r.walls|=hit;r.banks+=hit!=0;
                auto point=b.pos();
                double gap=std::min(enemyGap(s,path,point,t,false,0),enemyGap(s,path,pre,t,true,0));
                if(t<4)first=std::min(first,gap);
                if(t<=3)for(int i:{0,1}){
                    auto q=path.center[i][t];
                    body=std::min(body,norm(q-point)-450.-tab.radius[t]);
                }
                if(t<=2&&body< -130.){eligible=false;break;}
                if(gap<65.){
                    at=std::min(at,t);
                    // If met here, the faster of a reflected direct reply and
                    // a shot from the pre-bounce point is the early risk.
                    int clock=s.left-t;
                    if(clock>0){
                        V back{12000.-std::max(0.,std::min(point.x,pre.x)-125.),point.y};
                        expose=std::max(expose,double(clock-flight(back)));
                    }
                }
                full=std::min(full,gap);
            }
            if(!eligible)continue;
            V q=b.pos();
            if(q.x<1000&&q.x<s.b.x)continue;
            int w=norm(path.center[0][s.left]-q)<norm(path.center[1][s.left]-q)?0:1;
            r.ball.q=q;r.ball.who=w;r.ball.full=full;r.ball.lag=first;
            r.slack=500.+tab.radius[s.left]-norm(path.center[w][s.left]-q);
            r.own=body;r.gap=runnerGap(s,path,w,q,s.left);
            double safe=std::min(650.,first)*.43+at*105.-450.*clip(expose+1.,0.,8.)
                      +.25*clip(body,-450.,550.)+.12*clip(full,-900.,600.);
            double forward=q.x*.094-std::abs(q.y-half)*.04;
            double wide=std::abs(q.y-half)*.11-.125*std::abs(q.x-8500.);
            lanes[0].put(r,safe+.72*forward);
            int i=q.y<half?1:2;
            lanes[i].put(r,safe+.22*forward+wide);
        }
    }
    int before=p.n;
    for(auto&bin:lanes)if(bin.any()){
        Act v{};
        if(!materialize(v,s,path,m,pol,bin.r,31,3))continue;
        v.receiver=-1;v.due=-1;
        p.offer(v);
    }
    return p.n-before;
}

inline int compete(const Frame&s,Path&path,const Memory&m,Trained&pol,const Model&net,Pool&p,Discovery&d){
    int win=choose(s,net,p);
    if(allowance::used(5650))return win;
    int n=p.n,me=-1,other=-1;
    auto better=[&](int i,int j){return j<0||proposedScore[i]>proposedScore[j];};
    for(int i=0;i<n;i++){
        auto&v=p.a[i];auto&r=v.plan.r;
        if(!r.kicks()||r.intent!=Intent::Pass)continue;
        if(r.kicker==r.ball.who){
            if(!v.plan.wind&&better(i,me))me=i;
        }else if(better(i,other))other=i;
    }
    int best=me>=0&&better(me,other)?me:other;
    if(best<0)return win;
    if(me>=0&&s.left>=10&&s.left<=105)partner(p,s,path,m,me);
    if(business(s)&&s.left>=16){
        auto change=[&](int i,int style){
            if(i<0||p.n>=p.limit)return;
            Act z{};
            if(materialize(z,s,path,m,pol,p.a[i].plan.r,style==1?16:17,style)){
                const auto&b=z.action.next;const auto&u=z.plan.r.next;
                if(!z.plan.r.soft||(b.x==u.x&&b.y==u.y&&b.vx==u.vx&&b.vy==u.vy))p.offer(z);
            }
        };
        for(int i:{me,other}){change(i,1);change(i,3);}
    }
    if(p.n==n)return win;

    p.encode(s,m,d);
    return choose(s,net,p);
}

// Physical options only. No role, game phase, field zone or tactical target.
inline void softPool(const Frame&s,Path&path,const Memory&m,Trained&pol,Pool&p,int style){
    if(s.left<=6)return;
    for(int u=0;u<2;u++){
        if(!available(s.p[u],s.b))continue;
        Bin bins[4];
        V radial=unit(s.b.pos()-s.p[u].p),tangent{-radial.y,radial.x};
        auto start=arc::initial(s);
        auto tryOne=[&](V acc,V kick){
            V a=roundedAccel(acc);
            int x=int(std::round(kick.x)),y=int(std::round(kick.y));
            if(!x&&!y)return;
            V rel=V{double(x),double(y)}-s.p[u].v-a;
            V sep=s.b.pos()-s.p[u].p+rel;
            if(sq(sep)>=202500.||sep.x*rel.x+sep.y*rel.y>=0.)return;
            auto g=start;
            soccer::Action cmd[4]{};
            cmd[u]={int(a.x),int(a.y),x,y};
            double full=4500.,lag=4500.,runner=4000.,mate=4000.;
            Route r{};V q,d;
            for(int h=1;h<=6;h++){
                V pre{double(g.bx+(h==1?x:g.bvx)),double(g.by+(h==1?y:g.bvy))};
                if(g.step(cmd)!=-1)return;
                cmd[u].kx=cmd[u].ky=0;
                if(h==1)r.next={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
                V b{double(g.px[u]),double(g.py[u])};
                q={double(g.bx),double(g.by)};d=q-b;
                if(sq(d)>250000.)return;
                enemyGaps(s,path,q,h,false,full,lag,true);
                for(int j=2;j<4;j++){
                    full=std::min(full,norm(pre-path.center[j][h])-tab.radius[h]-450.);
                    runner=std::min(runner,norm(b-path.center[j][h])-tab.radius[h]-600.);
                }
                mate=std::min(mate,std::min(norm(q-path.center[1-u][h])-450.,norm(b-path.center[1-u][h])-600.));
                if(full<8.||runner<0.||mate<0.)return;
            }
            double side=d.x*tangent.x+d.y*tangent.y;
            double angle=std::atan2(side,d.x*radial.x+d.y*radial.y);
            if(std::abs(angle)<.18)return;
            r.soft=r.contact=true;r.intent=Intent::Pass;r.kicker=u;r.required=a;
            r.ball={{x,y},u,6,q,full,lag};r.gap=runner;r.own=mate;r.slack=500.-norm(d);
            int index=(side>0)*2+(std::abs(angle)>1.0);
            double quality=std::min(full,500.)+.35*std::min(runner,500.)+.6*r.slack+55.*std::abs(angle);
            bins[index].put(r,quality);
        };
        for(int j=0;j<16;++j){
            V a=tab.dir[j*8]*40.;
            for(int k:{-70,-45,-20,0,20,45,70}){
                tryOne(a,radial*(-20.)+tangent*k);
                tryOne(a,radial*(-60.)+tangent*k);
            }
            tryOne(a,radial*(-1.));
        }
        for(auto&b:bins)if(b.any()&&p.n<N){
            Act v{};
            if(materialize(v,s,path,m,pol,b.r,3,style)){
                auto&z=v.action.next;auto&n=b.r.next;
                if(z.x==n.x&&z.y==n.y&&z.vx==n.vx&&z.vy==n.vy)p.offer(v);
            }
        }
    }
}

inline void safer274(const Frame&s,Path&path,Memory&mem,Trained&pol,Pool&p){
    int old=-1;
    for(int i=0;i<p.n;i++){
        auto&v=p.a[i];if(!v.pairCut)continue;
        if(old<0||v.plan.r.ball.t<p.a[old].plan.r.ball.t)old=i;
    }
    if(old<0||allowance::used(4200))return;
    auto&r=p.a[old].plan.r;int due=r.ball.t,remaining=s.left-due;
    auto keep=[&](int t){return t>=1&&t<=s.left&&t<=28&&(remaining>8||s.left-t<=8);};
    Pool shortlist;shortlist.limit=8;
    if(s.b.x<11995){
        Shot proposals[36]{};
        for(int h=std::max(1,due-6);h<=std::min({due+2,s.left,27});h++)if(keep(h)){
            int gap=12001-s.b.x;
            int low=exactTravel.first[h][gap],high=h==1?800:exactTravel.first[h-1][gap]-1;
            if(low>high||low>800)continue;
            for(int vx:{high,low,(low+high)/2}){
                if(vx<1||vx>800)continue;
                int maxY=int(std::sqrt(641600-vx*vx));
                for(int sign:{-1,1})for(int a=maxY;a>=0;a-=7){
                    int vy=sign*a,y=VerticalFlight(s.b.y,vy,h).at(h);
                    if(y<3000||y>5000||(std::abs(vy-r.ball.k.y)<9&&std::abs(vx-r.ball.k.x)<10))continue;
                    int bank=std::abs(vy)>150&&VerticalFlight(s.b.y,vy,h).count>1;
                    int ix=int(h!=due)*18+(bank?(sign>0?6:12):0)+std::min(5,(y-3000)/334);
                    rateShot(s,path,{vx,vy},proposals[ix]);
                }
            }
        }
        std::sort(proposals,proposals+36,[&](const Shot&a,const Shot&b){return a.score-7*std::abs(a.t-due)>b.score-7*std::abs(b.t-due);});
        danger::Map reach(s,path);int checks=0;
        for(auto&q:proposals){
            if(allowance::used(4850))break;
            if(!q.t||!keep(q.t)||q.guaranteed<8.)continue;
            Route a{};a.kicker=a.ball.who=r.kicker;a.intent=Intent::Shot;
            a.ball.k=q.k;a.ball.t=q.t;a.ball.full=q.guaranteed;a.ball.lag=q.reactive;
            Ball f=s.b;f.vx=q.k.x;f.vy=q.k.y;danger::Review risk{};
            for(int j=1;j<=q.t;j++){
                V hit=f.pos()+V{double(f.vx),double(f.vy)};
                unsigned bits=0;ballStep(f,&bits);
                if(j<q.t)risk.visit(reach,j,f.pos(),true);
                if(j==q.t||bits)risk.visit(reach,j,hit,false);
                if(j==1)a.next=f;
                if(bits){a.walls|=bits;++a.banks;}
            }
            a.ball.q=f.pos();risk.apply(reach,a);
            if(a.ball.full<0.)continue;
            Act alt{};
            if(!materialize(alt,s,path,mem,pol,a,1,3))continue;
            if(++checks>13)break;

            shortlist.offer(alt);
            if(shortlist.n>=8)break;
        }
    }

    shortlist.inspect(s);
    int n=p.n,cap=p.limit;p.limit=N;
    for(int j=0;j<shortlist.n;j++){
        auto&v=shortlist.a[j];if(v.proof<1)continue;
        p.offer(v);if(p.n-n>=3)break;
    }
    p.limit=std::min(N,cap+p.n-n);
    if(p.n>n){
        if(shortlist.confirmed&&(!p.confirmed||shortlist.confirmed<p.confirmed))p.confirmed=shortlist.confirmed;
        if(shortlist.cleanShot&&(!p.cleanShot||shortlist.cleanShot<p.cleanShot))p.cleanShot=shortlist.cleanShot;
    }
}

// Per-choice observation, before any outcome or opponent action.
namespace reach567 {

struct List{int n=0,id[7]{};};
static int kind(const Act&v){
    auto&r=v.plan.r;return r.intent==Intent::Shot?3:r.soft?4:!r.kicks()?2:r.kicker==r.ball.who?0:1;
}
static List choices(const Pool&p,int winner){
    List l{};l.id[l.n++]=winner;
    for(int target:{-1,0,1,5,6,-1}){
        int best=-1;float high=-1.e20f;
        for(int j=0;j<p.n;j++){
            auto&r=p.a[j].plan.r;int k=kind(p.a[j]);
            if((target==5&&(k||!r.banks))||(target==6&&(k||r.banks))||(target>=0&&target<=4&&target!=k))continue;
            bool same=false;
            for(int t=0;t<l.n;t++){
                auto&u=p.a[l.id[t]].plan.r;
                if(u.kicker==r.kicker&&u.ball.k.x==r.ball.k.x&&u.ball.k.y==r.ball.k.y)same=true;
            }
            if(same)continue;
            float v=proposedScore[j];
            if(target==6||target==5)v+=.000047f*r.ball.q.x+.000035f*r.ball.full;
            if(v>high){high=v;best=j;}
        }
        if(best>=0&&l.n<7)l.id[l.n++]=best;
    }
    return l;
}
static void inputs(const Frame&s,const Act&v,int i,float*z){
    auto&r=v.plan.r;auto&b=r.ball;auto q=b.q;int u=r.kicker,m=1-u;auto x=v.f;
    std::copy_n(shared[i],80,z);std::copy_n(x,104,z+80);
    int n=184;
    auto put=[&](double a){z[n++]=float(std::clamp(a,-5.,5.));};
    int h=std::clamp(b.t,1,20);
    V dest[4],pos[4];
    for(int j=0;j<4;j++){
        auto&a=s.p[j];pos[j]=a.p;
        V accel=j<2?V{double(v.action.team.a[j].ax),double(v.action.team.a[j].ay)}:s.acc[j-2]*.6;
        dest[j]=a.p+a.v*tab.drift[h]+accel*tab.act[h];
        dest[j].x=clip(dest[j].x,300.,11700.);dest[j].y=clip(dest[j].y,300.,7700.);
    }
    auto dist=[](V a,V b){return norm(a-b);};
    put((1200-s.t)/50.);put((1200-s.t-b.t)/20.);put(s.scoreDiff);put(v.proof);put(v.meet);put(r.soft);
    put((12000.-std::min(pos[2].x,pos[3].x))/2400.);
    put(std::max(std::abs(pos[2].y-4000.),std::abs(pos[3].y-4000.))/1800.);
    put(std::abs(pos[2].y-pos[3].y)/1500.);put((pos[2].y-4000.)*(pos[3].y-4000.)/1.e6);
    put(std::max(pos[u].x,pos[m].x)/2400.);put(std::max(q.x,dest[1-b.who].x)/2400.);
    put(std::min(dist(q,dest[2]),dist(q,dest[3]))/1500.);
    put(std::min(dist(pos[m],pos[2]),dist(pos[m],pos[3]))/1200.);
    put(std::min(dist(dest[m],dest[2]),dist(dest[m],dest[3]))/1200.);
    put((dist(q,V{12000,4000})-dist(s.b.pos(),V{12000,4000}))/2000.);
    int a=dist(pos[u],pos[2])<dist(pos[u],pos[3])?2:3;
    for(int j:{a,5-a}){
        put((pos[j].x-pos[u].x)/1700.);put((q.x-dest[j].x)/1700.);
        put((q.y-dest[j].y)/1700.);put((q.x-pos[u].x-(dest[j].x-pos[j].x))/1400.);
        put((dist(q,dest[j])-dist(pos[u],pos[j]))/1600.);
        put((dist(q,dest[j])-500-tab.radius[h])/1000.);
        put(dist(dest[m],dest[j])/1500.);put(dist(pos[m],pos[j])/1500.);
    }
    if(n!=216)std::abort();
}
}


namespace release571{
static const Tensor<216,16> layer0(U"󕬗󤁹𩬜𕞡񟰆𫻲񎙪𘆿𓵢򄁴􈯫󯃹􎯧򫹽󏅎􉏀𒔃󴁗󊣻󺷼𶯰򔝏󎧛󭔿񙈇򼀀򹌃󓇞𓏍񏭹񌥣񁌼񻆢󃱖𿄳󛼿𯏉𲌋񌠍𡌼򴎥򓲧􂻳󀞛􆎻󧥎񌹞𲄼񃮒򃱾𥄓󑏼𕒀򡀈󞯗𘥖񋲒򲟻󽁏󁘆🿠򀀏􇾯򐓶🭝𰗫󮂌󌴟􇴋񮣭𶿞虐􏆀񯈎򪌹󝐄𖼝񎤈󤾑񞟍𹹿񑐤񎹮񿀏𗟎󼇐􀑁󢤐𯿡𲈉󹿟񀛼󾁾󼸕󓆱𐇿𮷏򠳯𐺏􎋱󧸱򯬚􃼠󰫿𖀯󁜒󿄰񯷸􅽮𮘎󴁀񏇹􂽐𿴄𛼀󆧪󶀿򪪣򤿭󭔅𩅖񁗳𣾎󿼈􋿰񮀑󷼱򐀉􊆿򌿟󹀪󮏼󧃡󅡦񃾞󰫰􆈭򱨏󟇛𰤥𔹎􍛬򰀑񀴑񠩒񪷰𲈝򾐠𣾀򁓴􈻀󏰈𬽿󯸚􆻿󯏏𒺌򿇜󪀝񓀃𢨝𐇾󽶢𿓬𬲮񎘚󳁏񾟺􊂟񯗋𘳝񞛩𜷐󿀍𸃬􀏺􉽲򍸙𙅯񏰡􉟽󭏎󳫇􈱡񏬿򒌘󬾋󮃚🈌񿈹􈮽񿂶􉆯󏫷𓀀񐏜􍱎񡬃𫸡򑗼𝽰󾧤𢹒𱀊󸂠򰤁𡿟򿨎𛄮󁏽􌀀𿓵􋶐󠔄𓻿􀓷􏁏􀴎󇶠񮛽􊀀𲂴󫉏򡓮􂺾󭧾𡂂򁛅𰯍󲌀𚀿򰈅􏂀򏬂𛽡𐋼􋾯򴧸򉾠񛯂򑜘𢽗󻵢񠇹󰂁񠃾󮷰󱴐󱾱򿗸􄷀񿄇𿅛𯇴󲀟񠊶𗿠񯿼𑻾󀀄󭀀񾐆𦽡𠄁𓿠𿬀𜀠񀐂𐿠󿯷􆃬򏄟󶺐񿈢𕉟􏳮􍽡𮸐𙻿𠛩􃾠򀏽𝀟􏟾􉺯󟼂􊀰𑈄􍁿􏨀􎀀🣿􌿯󐇿𐿠񠌊𒁏򿸀𖾐󏸀𒿟򀌁􎂯󯰃􈽠񿧼𙿐񀔇􏁀񯣺􍁰𠨅􏾰𠐗􎅯󱟩􂂜􀛜𭇟񰜌􋿀򟼃𐿿򮳼􏽠񟸁𔿐򐈇􆾟󏳹𚿿򁏹𝁯􏌀𕿰񐇼􇿯򐣽𔿠񐌆𕃏􏯸𖂀󁠚𐀐𠈸򷀱󘳣󰯳𝹍򺆬󔬊􈁠񠐄􎾠񀛻𒾿󠌂􎾐񐇺𛾿刜𕁐񀛽􎂯񿼄𔿀𠃻𔿾򐠇𐁯􀐈􌀟򟗺𔼰𯴆􎾐񰐃􇽿󱘃𯿰󯣮􁌌󁳋𛃀񠔈𝁐򀋽𓅐񟻷􉀀񀋸􏽿󟷯𓼀󯳿􇿟󟇼􀀰𰫺𑀀񟌋𖿏򐃽􇿯򀗸𑄀🏮𑀰񀬆􌀞󐘄𕂿񀳤𛾯򟟷󵮌򁫕􉂿󾼰𱄢󭝊󅿀񐄗􋽏򯳽𖁏񠐈𜿠𐃫𞇡𰼊𑀰񌰍􃄑𐘓􂼯򮰈󼽯󀨀𑂀🳿􇀠񿫾􏀿򠄀􅁯򰨅􏿠𐬃􋿠񏳿𑀟󯼃􍿰󐐍𔿟򏫿𔿯򠗼𔁠򟄈􈇰򏔉􁀎򎷳􉾠򁇦􌁏򰨀𐽟󿇽𠾐򰿰𠂞񿈝􍿀񏬏􌿐񠟷󩆰񠻛󼌠󱗤𸦁񑸘󯀟󀀋𛃠󱌋𓾯𰷿𖁐񯰈𗿐񯛣𕀢񟀄􃂀𰗘􃃟򒧫𦺀񝀢󽽾󰍄󐶰񟳈𧓲񽿗𪅱󑗼񅂰🌩􇀁񼤍􈠐🋷🃞񑓾𜄰𼗮𢿢𯸌𡂰🌋􍿂񼴄󢃀󑬀􎺑䯎𒼀񠜈𖀠𿄋𒿟򀄋𚿰񀐊􎀏󏴁🿠񠌄𹘾𭻅󡀋󁤆󷁠񞰉𗀮󑜙𥀱򑃹𗂯󀓴𣻽󲮬𭅋󹝆򊾠򌈯𗽡񌐅𒱁𴄓𺹐񻘮􌽼󱣾􌿽󰬈􈅏򍠢󪾡񰿩􅃏󮣬󳂀😍􀸿󮼆𐸯􁻴󳅫񾿡𑓾󐄘𴶫􀴄􀈾򿌋􇀠𶀍􋌟򯯖󮁿񑈛􉾿񽼶􅿠􁠚𳈝򰺭񞀳򬨵𠀁񾺮􊅲𮌉𔊝򁿵񉹀􏀇󡳁򝐆󰽀򒀋𶃿𡻛𙐿𰓼𓀿򟸍𞂠󀛿􊾿󐠇􄵞󀠰🁯𝩁󩇿󏳦𦅮󏰝𜵱񱇸􃀡𒇺󷼁󰛟󧿾򅄎򺉿󲸉񡈯񯩇󜻏򁯐􌱲򣈇𘍱𮤍𶁠𠘣󾿒򯃰𓽏񐣑􇈯𮗵𢁁󯀙􁓻󾀬𳔾򬋳􇫜񀧮򭴀𠕂𸻡񌜃🇰򁛉򱙨𡈨󝾺񳼟󙲸𪫗󏚁󏑐򏠐􏷻􃁝𓟷󰿾􂘏􅽑򃿥𞯭򎻑􉼾򒧵󫿒𢏣󂷮𐀘🱁򮴎򺵿񯐋𬽿󀜕􊁐񁨆𠀀󏣚􁺀󎻼󵅍񎠌􅂬񁀲𖼰񏯰󶃠򂠭􌁏񑋷􃶎񟠒𝻱񎇭􍽀𠇦􌽯󯫅𫁀𱴌󘭾𠌞󷁏󐋇󰑯󰴰􅂣𢌜󼶟񐏣𺸟󑟆󠐜󾤝𬐾񮰄􋾰񠜁𝿿򰟰𔂐󁈉𔂐𿗸􏽁󟷭􋻏󝤍𔂯񞫰𐿯󐬈􎹱򿐕𮂱򏳿𵺿񢈓󲌣񑧴􊀁򯣥񀟾񏷸𭲲𧼂𐸌򁄓󷋑󨄙𛈚𪳣𯳾񝕠򏖃𲢡𼁱𮋺𫭰񀋒􎸳򟬀󵽰󰜒􏿑򀌅􎂏刚𕼮􄤅􌻄򂌴򣊒񡈂􉻂򂀀󙿏󜟰􊄍񞷶𥍝򰘊󻈀񡈔𝇜񠧾𒺁񖌔􏊳𘇳􃂀񜺲𹸍𔻳񪊍񴌎𯲎򢑇𫿮򁸅󮳮򯡍򸑱􁄪񦃮𶳮󦃀򐳵􌿯򁜎𛽡󐿿𗻭󏯵𳿀򜻻񆻜򮨊􋀝󠘅𗈱󎴒𙀲񁨮󼹯򋜊𩻠󟌀𪇢𑳲􍂯󽤈🭠񢬈𗼠񟫩󽴱򒗵񎅍񟜰􄄿󥯺𚽆󯤛􆱰򡏹𙈽󞬃𫃁񾨇􇂃𠀈𛀢􀰖󠼿󭄩􉽟𠓸𥆎򿴯󤉢󾤤󪽐񠯿񁸿󀈜󴿍򯿜􏏠򑳾𨈭񱄯𻁼򒇉󺃟򡏏󜸳𫿔󧌱󑵎񫂩򦌁𓽭񑬵𐭰𑚯󎼀󊽊𜆱򠔪󙲒󰃋󫅱򡐁󯷳񒌩󺉢򃯝󵡫𡛒򼹏򬜼񙃫񲸖􈼯󿏾󷭬𑗴􃽰󯌋𣷳򮓣􉅯🿽󼊁򒀷󺱀𑐕񟽑󽘛𦷳𣓖􍈣񀪶􋌢􄷺𤕂𿤹󴊐񊿶񫉃򁈩󆌿򒟃𖺢򑸍󼮐򾔷𜖘񎨛𫂛󽴛𮹊󠏋󜼄󲀛󱅳𡫪􊻏򯀚𣷏򫰸𘆻񟨌􍂐񠣈𘅿񰃻󵾯𐌌𖀏𢐃􁸾󏇗𙋡񒌞􋷿󐛵𘉀𠃳🻯󿻷󹿾񻘋󴂟򴸤򹴽򥏑􀹋󑡃􍀠񞟼񍀐񍘫󙾑򀐂𣂰􀟻􆹟񟤟􅁏󁓼𝂟󠰏𕅁򑫼󲹠󱋪󾄮򿟴􍄏񎧨􃾱񀴂𴼱򾇼󨸱𱸅𑁢𳘗󿼟򐣼𓀀𐋾􌀐񐀃􎁠񿯽􏀏򰓻𙀿򰛺𐁟􀧽􆁟򠫳􄀟򀧹􊺯򀨜𶀏򀗷􍿟􀃰􉼠򯠉𕾀񯰃𘁀𿫼􇀀񀀆􎿰񿜉􍼿񎯷𛃠󏯠􄾟񀨎𑿯򿤘󺹏򯫿􇾰󁃸󲻞󲤀󺰡򟤌𪅠򟻗󻾡𯗿𔻯񰧺𚽱򎸇􁄀𰐀􇀠񏳾􌾿񰓵􎾯􋴈𽿽􄔡𣼰𤶮􏄯񺰦󦻑𮬾𠊁򠔊𙼠򰄡𚹯񱓸𙼠񰗱󓀰󠗣􀽐󏷼𘄟󿟧𕀡򯰊􇁐󝿵𩍒򠀇𨿓󟣺𐌯񠃽􎸐򰜋􍻰񐬅𒾿󎋸𠿐񟠑􋸐񿧵󸾐򿸧𗂏󮗶󸶠򠿽󻹿򡋴􇇏󞨈􈾎񿛼􇹞􎼂􁇝򠫯󺾐񠐕􍄍􏏻𥹯򎼏􌺐𠘊􌀐🠉𐁟𰋦𪾞𐔄𚁟𐻨𒁟򾸇󿂿󮬆𓂐񏘁󷁠𠣰􌀀񠏣𓂢򏯟🏊󿣵𙴰񐰁🿯󿰎𡀮󢀆􃿯􍻾􄏰󎷾󱀑􎥰򶋝󥋵􉽞󏠂󼆳􀃳𐅞򬠕􁀿󎬁𒀰𠄅󻁰𐗴􊻰󟷯𓁿􏯾􍸿񿸂􀽼򒤄󟽢􁜚􅈫񣣨􋲁򟄈𐷰𰘏􊂠󍸅􊿞񀓽󲽾񠜉􊃯󽌝󕿱񑓽󽷀򱯿󁹮򊋢𨏾󯌰򯂟򐇾􈀐򠴎􇁯󟻷𗀠񲼔񣾮􂈎󽾡񿴢󹀯񀫬􁆲󰠕🄀񎰤􏆯򮬢𶠐򷼛󴜴򞢺񋈃񚴟􅔑򬜃󨄿󮴎񎩐񏴗񏇞𽔙􎃝𯀐􇯣𲈝󡯀񠛵􈾏󟨁􌂀򿨂􀃰󀘞􍷯𞸆𡾱𐳰􊼯񿜐𔿾󰤂𖀠𠋪𝿐񀣱𒄠𐯺􍾯󞷺􇻟򰃽𨀏󿼌􎿏󐏸􋁐𿨅􋁏򯓴􆾿󿰊𦀟󑄃𑿰񟘟𠼾򐇳󹼯򲛝􅻰񰿴󾼿󀈍𖄱񠃴𚿐񿧵􆃠򟟱􍁠񯰇􍀯󯨊􌾰󠃺􍂿򀰄􉀐򿜄􇀐񟛾􈁰򿼌𣂏𐟿𓂮󏤍𕾰𠏵􊾯􏛲𓿟󐇽𔁀򀜅𘅰􏯺󾾰淹𖂿󰨄𔽠🸁􉹟򿼀𗿀󿬈􃂿􏳱􌀿􀤂𓀰񐃹􏁯󯬐𜿟󀃺𒾐򀀁𔾟񠃺􎾀񀯿􋁿󯯹𢿠𐀅􆁟񐀇𕀠򯻵􁀀𿗺􅻰𐐎𒃀񰃴􅿯󐄂𘿰𠬅𕂐򠓿𐿰󏛼𜿏򏯽𤀟񀼀𖿠󐈀􇁯󟿴𑃯򝷸𐿰񐔀");
static const Tensor<16,16> layer1(U"񁴤򣼹򿔓􍋡򢏪񄡶񎊱󁖿󏾜񻻽򄨃􄠫𒐄󓨤󍵉񈤿򡞷񳻮󇖳󶞗񛏈󙷫񎤪𨔾𝂳󓽾򙛳󌕸󫎬񁇙񊈑񒬻𘲔󃮹򰁣󊍣񔎴󪽺񋬠񡘻􎱀򣭩񄏃󈵮𥎺󻂒񋣞󥔻𣘵󓭔󊍃󂱏񉯗􁴉򶟱򒇌𑈢򾼀􏐁􋔫􁑮󞻢𫊜񏢹𹍇🳾󺷦񻔊󮟱񀆁𖟶񭔠𰠓򗽛򏯔򒘳𣎝󈄙󘹧񧽄󯼕񿣖񐋝󏟳󼗛񢀪񑃲򴮙񀰢𐌒򬾞􍤛񆾟񠴙򺋒󡎁𖩯󏻇񍏒𻰛𾨑𱕖𡺜񯐓󓚳󡜶󘊜򒫋𝵔𖧴􆧺󰭫􂒽􍶁󨿒𳽠񬸝𧄝񇷌񴄨񏿚񾏸𻨷􎻸󥇀𔌩𚻂򄤀𳒓񿅱򳍐򺗫󖯁񜧢󌂎􁹠򷋄𒣂󙆽𖇏󂷂񰰻󬽢񏬪󪰨𡙏򑰩򵲻򑂯󊧨񈁱񐕑𳯂𾴀");
static const Tensor<16,8> layer2(U"󤋪󳺷񎎳󣊌򪯦𡻍󎈭򻂾򟧙􋻯󃖓󽀩󠯂󉣉񊑼󖨻򿦹񓬮󥔣󂕨򡎲𓖂񋲐󝠻񙗋򃯷󙾕󟶖𸪺񊳦񡪘򾲌󺴂𯓝󭽯󢵂󴰢𬑁𤀉񍼨򑋙𮁐𷿬񑯫𡎢󵟡򿌌񰌳󭄬🔂󉘪򨊪򁻞򞴀󟕓󱪁񀟼󣼆𛷻񑇀񾑫񌰨񆳑񯋥𕬝󔋖򴒕񥅿􅥧󭼡򏠞򰤄󂅟򈕟򍠙򧖠򏾰");

static float value(const Frame&s,const Act&v,int j){
    alignas(32)float x[216],a[48],b[24],out[8];
    reach567::inputs(s,v,j,x);layer0.run<false>(x,a);activation235(a,16);
    layer1.run<false>(a,b);activation235(b,16);layer2.run<false>(b,out);
    return out[0];
}
static int rank(const Frame&s,Pool&p,int chosen){
    int left=1200-s.t;
    if(s.scoreDiff>0||s.scoreDiff< -1||p.n<2)return chosen;
    int k=reach567::kind(p.a[chosen]);if(k==3||k==2)return chosen;
    float margin=.09f,prior=.65f;
    if(left<8||left>64)return chosen;
    auto l=reach567::choices(p,chosen);
    if(l.n<2)return chosen;
    float base=value(s,p.a[chosen],chosen),high=margin;
    int best=chosen;
    for(int i=1;i<l.n;i++){
        int j=l.id[i];auto&v=p.a[j];int kind=reach567::kind(v);
        if(kind==3||kind==2)continue;
        float diff=value(s,v,j)-base+prior*std::min(0.f,proposedScore[j]-proposedScore[chosen]);
        if(diff>high){best=j;high=diff;}
    }
    return best;
}
}


namespace run577 {
static int start;
static reach567::List choices(const Pool&p,int winner){
    auto l=reach567::choices(p,winner);
    int end=7;
    for(int j=start;j<p.n;j++){
        auto&r=p.a[j].plan.r;bool seen=false;
        for(int i=0;i<l.n;i++){
            auto&q=p.a[l.id[i]].plan.r;
            if(q.kicker==r.kicker&&q.ball.k.x==r.ball.k.x&&q.ball.k.y==r.ball.k.y)seen=true;
        }
        if(!seen&&end>2){if(l.n<end)l.id[l.n++]=j;else l.id[--end]=j;}
    }
    return l;
}
}


namespace carry571{
static const Tensor<216,16> layer0(U"󄾍𻿔򦶫􂙴􀰎򏸴󏻣񭪿󿦘󼂅𜪓􇖚񜰁򙙰󐨰񐯀👙󛸷񪯫􃋨񝰉􆈝󏙄󉹀󗣨𔂀򶉣󓼴񌏅򇌬񌷷𡴼𕝈򳲫󄡃󛬹𡏅򩽠񌂽񦬼񍀅񓰮󺢃󒹛񰏁󬁇񌁄񴄼𼔲􃲊𡖓󒷋񠎏󝙂𴾡񔈱󍋘𯘞𜼐񏗫񅻞󀄄𧻰񎬅󩀭򿌁󳵯񰧲󹿰􏛓􌹢򰀭󟿠񐃯𖂽򢷠񟺌񡝖􍂢񬘴󿿯􏀄󿓏􃻲򑤭𝎹𢈫𱏮򕽫􍳅𙂂􀌚𔾽񡋷𜃯󲬊󯰾񤇾𞾠𡿁􅵡󽨂󮁯򑙃󛄏򿯫􌀮􏌒𑾾񑈫𕄂񍠈􍾠󿀋􁄟󺧡𮴮򓿈𪝼򐂅𘵝􎿱𨁯򠈉𚿿𿻵𘽠񱫶𵀿𢇈𜁾𰐏󶁢񯓌𣻀󭸳󩅏񰓥󳸿𿣶񉃭򃀘󽴞񐔝󭆿🋵󘐿򯳫𳿮򰟲𚆾𢃕𘄑󮛏󥬾􎳤𭁑񭣮𦂿􎷺𒺞􁣳󳆏򀏷󵁿򰬥􃁏𞳞𒽞򑀆􅾁򟤑󾁐񼼂𠀡񎤀𖼐񮜋𡄀𳰄𯏡􂈴󽈒򵀤󵓫񞋭󤻀򱃚𡀀󐯹🺰򒤅􃄱𿇰𜽿򞻹󶁱򰔭𕽃𑻕🈟🐒𝉐񿘐󓹒𞷲𜽠𿴊𐃀񐰒𔷟򟄇𜽁򱀁𐁏󐤐󷁏񿁼󱫲򝴎񟈑󀏦񊩳񼨖󒊂򳏶􇯿񽃿󯻏񜥧𾃏󠋺𖿀𠀄􈀐𰘅󮁓󞯉񔾞󐫡𼅣􀋁🪰򰼉􁹏򾯧𓇞򟠋𕽡𿷚󝲭􏯪􉻑𾟧𡼠򑏸􊽿󰈀𓾰򀏸􃾱񰫪􈀿񰫾𕀰𠌂𒁀򟸆𑂐񀳴􍁐𰠀𚁏񟳼𖀯󀘉𘼠𰘁𕁰񐈌𖁠󐌀𕿿󠈆𔿰𐈂𔁟􏯿𘁀񟼃𔿠𐀃􎀠𯰀𒁐񀧼𐁟􏻾􏁀𰌂􆾠񠴂􃾐𐘄􊀯󰿽𙿰𐯿􌁟􏨅𙿠񠄇𑿿󐄌𧄰򐧸𔃰򾴗􀃠󞨓𖁰𠛺𑾰🻾􍁟󟫵􌀐򀈃􏁀𠌆𕾰𿼀􉿟󠨇􋿐񟰆􍀯󐓽𑾿󀓼𗀯􀏺𑂀𐠅𙀿󰏚𳲺򓜼񇽻񔚁󁉢񊔺􌾐򡄅𔁯󏫽𙿟󀘊𐁀򐳿𖀰𠌅𐁏󰀉􋂀񯸃𔂏󯘁𙂠򀀀􋂐􀯵􉀟󀏼𔁯􏘄𛿿󀓯􎄢󎴒􍁿񑷶𲌡򾯼𑂠񿌀𙀟򀀅𒂱𐈐𓁯󠄍𑀏򟸃􎀟󰃼􇿐񰃾𕀠𠌃𑁏󏴂𑾠𠔂𜂏􀈐𐁀𯿴𞂿󏫹􊾯󠀂􏾠񏻺􊿐𰟿򹽝񦇙𭑎󾬗𫤳𯬰󭀀񠃿𕀯񀐁􌁀򐔁􎾐򐯯􋽞򠗧󻺟𐷹𚁰򀛴􂆏󐈛􅂿􏫶􏁏򠘐􋻟泍𓁀񯫹􈃀񎿺𘿿򠛱􍽠򐇾𖿯󰘉􌂏򰠅𕿰𠔇𗂀𰓿𚂱𐯢𡁀񑻷􋄰񠃩𚿁􀌆􅀏򿷸􉾯򎤃𙂟񏘆𒻯󟼇􈀏򟨃𒀐񁬎􁮌󎻏𛘤𼫿󴅫󜛿񂂿򯈑􄿿󐌇𙽯򑜂􌁡𰬀𮂀񎼀􍿯󠐈􋾠񐸋􄋿񯻩􀹏򏃹󿿐𡲼󠿮񮴠􋷏􂧖󹉿򟳾򏯐󤊈񝂏񮖂󞿝𠰴􏿰򠐂􋁿𯼁􍺠񏳿󹾽񞔗𩁎󡴗󪅁񡱂􉹡𰼆𛂐򀨇􊂰󀫵􊀀𿯼𚿰󐌊𜾟񿴂𘼯􀗺𘳏򁨉𞗰󬅂󫟴󳃨󻷭񒬦𗰆𭾧𠇠򁔜󋊱𞏯񏄎􎯿񍖿𝫺񖍒񀈂􂄏󡷹𗂰񎯬􏂏񿧭𞾑񏫼𑿎􏿵􈀮󂸊𖂠󟸕𔈁񁳻𫼱􀄖􏾞񰿵𢾎򏰓󲺱𰤀𫿐󱗰󞁑񞼎𞽏𭏾󻌮򰨅𾂱󐠒􄄑񱀋𜃠􁜁􂏵񏈋𠃠𲻺􎊱򽓄𞃃򃋽𦋾񮠪􂂁𢷉󞂯񀶺󖄿򠯅񞆟򲈂𱸏􁣷𮽑򀠀󼇏񠌉𘼏񡇻𒍎񐀶􆼰򱘫𳋑񠿡𗍢󠛞󻉰򞛷𥺞𿸉𣅤񇼩󼰄򂬕󑸂򍟶􄀟􃆝􃅤򿬑񈇃񁠖𶇎𜧰𬼌񲯸󼿾𰨊􄰟񿓙𚂏󿫠􄾿􂃽𖂡򱮮􄊰󾌍𹷮󰧎𴄱򯁈񽎫񝨉򜓫𡫢񍝅򎾯򂤎񈳻􉀘𣙿򙕮񘄦񤊯򿸂󇻏𐤌󯃎񰧦񃻏񿜅󱷿򱳤􎺠󏼊􇂁񱤍󫹞𮃸􎸻񲈇􊰬󝐙𮂰𱓫󽺯򠘀󿀠񏗻𔾟򀿒𜁰🿳󼾎򍼖𓸀񢇫𠻯󟏜󾂿񲗰𡻠󯻫𑂯򟰃􊿯񰛷􁁿󟧸𰵎𮗘𙻟𡓹񅅠򠬑𔂻򏧨𗉏򎴈𫼯􏗸󺿮򞞼𢺯􀣹𫁯𲄂󠇯񿜂􉁠񠘁𒼐񟻸𖀯񀃽󴽿𾼅􊁞􏯯󹀭󾏮􅿰򏏡􃻀򲗫񔾿񏋺􋿱𠜖􌺐󡠃􆃐󁃶󶴏񓯞􀾪􁠖􄵿󡟥􏂀𐉤󋆓򭝝􏇾𯐓󦓜񑷞𰏭󮴌𮈏􏴈𠻿򾀊🃠𾿱􀽰󠃽𭅠񿌈𘾑񀷯􈺐񡋋𕃐𿼠𚀂񞼗󾁞󌫯𚼡򟀂􎼀󟠓𙿏򠯾􌻰󏀄𓿀𽻞󴀏񯛐𨺶򁤗󵃐󾷒󼶰𿯋򬹽񯔖􉱏򎄃𻵏񣏰󿪭񀿥󱹣򚫒􈿰񠔔􎾿󿸀𐀯𯯾𓾯򠟴𗻟󑛻􍂁򀴈𨄿𑧨􅀀𮼜􆅯񀿘𜅾𠤈𑒿𿷺􉂭􏿳𦺀񿔂󻁄󯌇𥺿𡋛𝻀򾟦𛈑񿥆󼅑𿐏𗼒𑄚𒻿򞠏𒼯󠔝󸅐󏯜􌾟񿧵󹉑𰳜󿂀񡌐𖿱񀸉🆬𽸆𪼎񀓦𢈐򐋭󵀏򟸟𱄟󱷴𦽀񏧫􅼏𑠔􀼟󍀐󭆜񍣾𾃡󝟹𳇐񱳭𚂡🕓󷶽񎊶󺂯򟊁􌁒񝻱񃹱𢷨񆖲򰗘𘈢󐌦򴂾󒸛𫊓񯴀󳿋𾯥􃑍񰸝񍮟󏦦񋄣󤤆𥿰𿴤񍃣󐔗𮿁𢛶𖈑򽨠𸶠򰩜𧾒󄗪𥹁񂠔󉺾𮐦𳕭򣤊񱉑񰸖񉾃񱏦𨾰򞼀񊅏򢈌󢾁󀲿󪉎􀯈𒹜󾜜󨾑󰣿񔀿󱣞𕽓󝠁𩁽󯫢󳱀񏿇𨃀󑄑󸆰󀓔𙿰򿫩󷁿򯻣󪺾򰀊􃁠🜒󷾯򑘙𜅐𐌎𦁯𮌎􇅑񠴊𔅰􀨀􉽠񠘆𜹰󱯈󨽀𢺁󟶂򹿺𢋦󡓗𞁠򲧠𡈱󎶣􈺡򌍓񇆕򌾩󉻢󗿣􀌙񰌿𩃯򱴋𙎱🳸𙂮񀫥𙺀򟔁𐃀𮻸𨽿󐳼􈼀񁷬𜾏򟘂𥸯񀄎􍽏񰇱􋽐񰔆𓼿󠟰󿃿􏬃󽂾򯫴󻁀🬈󿂏􀘍􎄯󁧾𝁠𐠎󾂁󟰈󾀏􀣷𚂿񀟷𛀠򟬃𓾿󠀇𔿟򯴃􍽰񰄂􉽠𯯻𒼐󰘕𔁠񁃴􍂠󯋼𚀀𿻱􏿐񐄋􄿐򯴂𦺱񰍐􁮐󏜀󹸮񏌈𔹮󏷲𖁟򿟳𙿏󮜂􁹟󐐂𔿟񟈎𔁀򟷵𔾰񾐛𣼯𿳩񉆀󬴓𮀟󾼟󫸻񑜐󼇾򁃩󌀟򰃵𐇠򠛾𗆠񁘙󶻏󐟨󥅟􏬓𙼏񟟳􎂟򀘪􄁟𯰔􋻽񩯣􏰾򂸒󪿲򿏰􏵿𞰡􏀮󠏲󲅎􏫶􇇿󿸊􇀰񟴛𝀱򏜂𛿯󯼄𓆯򠴑𚆮򯣷𚾐񞰌􌂏򏯨􎁰񐳹𕿯󿯿𓿱🳿𓂟񟓿𒾟󰔋𓿰񠘄􎀐򏸃𒀿󟯽𗿟󠈅𖀐𰓺􇀰񟷺􌁀𰈅𒂀񀌈􎾐񐏹􏁫񞞴򑃢򤈰񒰏𮲣󋱿󿯰𕅠󑛹󼈏񏳩𨵽󞿤𵰱򿯇𤐘󒛕񝠐𝼈􁀯񒣾󮁯򏟷󭾐򟷿𖁿󠔃𓁠񀐄􋾿􀏾􍿐𿨀􏁐񐈀𕾯򿼃􌿰󐘂𣾁󐃼𜁯🤆􎺿񐈄􊁠񀘅􎀀񯣼𓁟񀋜𘽐򎷹𕀟񟿭􌄾򢤈𲺿񟄏𐀏򑣍󰄛󲣞󽁯񿣱􅁟󠇵𚿏󐘈𜾅󷾒򎰈𡻖𶐫󰼘򑥇􎧖𣿟󏯻𦼿򟛻􀾎򐔇𛼡򏘍􇾰𐓯🹿񐐃𔾐򿰄𜼏򐠇􌀀񏼆𔂀򿘆􏿏􀛾􋀐🤁󽀠񑀅􁂟󱼂𧀑𱬟𗂠񯼗𒸀򟨔𙂿􀤚􏃠򯃻􀿏󀬈􍿿󿬃𛄟󾼈𣾟𡯹𛺿񮴒􈅑򠇺𔂀񟌰􎽡𯄁𜃰򿤓𧄁𠤇𦂐𰫻𗽀񀀉𓂑𰰗󥄎򯴖򚄀򯸒󭀿󭫻𓼿𰔃𜿟񿗾􎿰񏻹􉁀򏸀􍃐򀐈𑿏򿻼𒿀񞧳𒁡𞳶􆿐񟤍𔾯󐣷􊀠򠘋􇼯󟸂𐽯󟟻􊂀𐓧𛀀򏠁􋻟󀌆𖄠󿸄𣁀񯸇􈿠򠨆𙾠򟼄𑄐񀔇𔾀񠀂𐀐񀜅刟񠗸𑾰򀀅􉁟񿼃􉿰𐄂𐀀񏫻􉂿󟠀󾁯󿻶􎾯󠋿􋿠񠏴􏁏򀔁􌁟򠯽􌽏􏯽𘁰𰠂􈽀󀇿𙼟𯜆􉀟򯸃𑀁󎿻𢀐򯸄􏾀񏳸􄂰񠴅𖾀𯯶𘂏󏇫𖁀󯻥𩿰񿤈𔀀򐔀");
static const Tensor<16,16> layer1(U"󖪼񣿶񶨓󽹞𛐊󱌋񎊎􈨿񓐂􃾚񒥃􌯵򪏺񔯕񎇕󡴿񮓭򳼵󀀃􊚰𭏷񙲍񏼐񁬿򑥻񣸚򯤃󏍔񾎲𵕤񋩁򉔻񵇨򳬻򸟃󍻢󉎹񝙐񋗥񈀻󩻺𳯖򈣓󁝵񺎾𰬤񋼔󫤻񅂚󃬝񓑃󀿞󵛄񰉁񒉡󄙰񦃾𭸀񑶳󂴨𝽡򿸞񙟱򐝠񘷇񏰄񀇂𱍆񢇅𒀷򏏾񙫰󪰜򯉒𸍔𷧫򪺀󣌏󡌥󒖮󺼣𳁛􅽂򐇴򹤳🴂󕮏񼫬􀳽󤆱񚃟򛔳𩸏񎓶󟓟򟫊򏃃𫫆񁿪𬭳𞊰򶅆􏼎􏌮󟺏􂠯𸃥񍌈𱋃𭈊򏦀񐱌𵓵𴌶𥔔񻨴𭞐𗽿򣍲񀉽򌏇􁠏񃒤񃬛𽋘𬀁𚄰򼧡󇸕𒢁󕺱񲘐󢓥󡵙󫺳𾷉񧕏󮇆𔨸𭷦󶋽󇼒񤂥𥟪𴉢񅁸񀎂󲻀򏝍򽸇򏟷􇽮𤟵𵔀");
static const Tensor<16,8> layer2(U"񎫅󓹜𷺻󵱤𚯺񮯑󍯚򁖿𾡎򳳆򱽋󽟺򓏨𖞒񊀃񃴻𶎨򓯰񞶳󋟜򟎷񧊭񋽟🰻󈇲󓬢󚺇􆰳󲉔򟄏󑋪񀘃󖑡򜌡򑰙󿋯🁬񌦹𛻜򈸡𮁂񲦄𯽍󷏢񀴓󸆜􄋋𱡿󿖇𖓄񬷽򲻌𪁃񒣸񆦲򽒎󢂸𮰡󣹀򪇗󋄊󱷫󁤠󽃞𴃋񬞁􃿾򦆷󠂱𝓲𱅢򗿊󷀟򟹿󘦣򅓮𙗀");

static float value(const Frame&s,const Act&v,int j){
    alignas(32)float x[216],a[48],b[24],out[8];
    reach567::inputs(s,v,j,x);layer0.run<false>(x,a);activation235(a,16);
    layer1.run<false>(a,b);activation235(b,16);layer2.run<false>(b,out);
    return .18f*out[0]+.68f*prob(out[6])+.105f*prob(out[4])+.15f*prob(out[3])-.41f*prob(out[5])-.135f*prob(out[1])-.265f*prob(out[2])+.075f*prob(out[7]);
}

static bool retain(const Frame&s,const Act&v,int level){
    auto&r=v.plan.r;if(!r.kicks()||r.intent!=Intent::Pass)return false;
    arc::Track path(s,r);int old=approach210::orientation;approach210::orientation=v.meet;
    int missed=0;double worst=1.e6;
    for(int mode:{-32,2,-9}){
        int budget=40;Frame end{};auto q=arc::trial(s,r,v.action,path,mode,budget,&end);
        worst=std::min(worst,q.room);
        if(q.actor<0||q.ready||q.steps>r.ball.t+1)missed++;
    }
    approach210::orientation=old;
    return missed==0&&worst>=22.;
}
static int rank(const Frame&s,Pool&p,int chosen){
    int left=1200-s.t;
    if(s.scoreDiff>0||s.scoreDiff< -1||p.n<2)return chosen;
    int k=reach567::kind(p.a[chosen]);if(k==3||k==2)return chosen;
    float minBack=std::min(s.p[2].p.x,s.p[3].p.x);
    float margin=.025f,prior=.25f;int gate=7;
    if(left<20||left>175)return chosen;
    int u=p.a[chosen].plan.r.kicker;
    auto ball=s.b.pos();auto mate=s.p[1-u].p;
    float gap=std::min(norm(s.p[2].p-ball),norm(s.p[3].p-ball));
    float marking=std::min(norm(s.p[2].p-mate),norm(s.p[3].p-mate));
    bool boxed=std::max(s.p[0].p.x,s.p[1].p.x)<3550.;
    if(minBack>8310.&&left<=64)return chosen;
    bool pinned=norm(mate-ball)>2350.&&marking<1500.&&gap<2450.;
    bool nearGoal=std::max(s.p[0].p.x,s.p[1].p.x)<2900.;
    if(!nearGoal&&!pinned)return chosen;
    auto l=run577::choices(p,chosen);
    if(l.n<2)return chosen;
    float base=value(s,p.a[chosen],chosen),high=margin;
    int best=chosen;
    for(int i=1;i<l.n;i++){
        int j=l.id[i];auto&v=p.a[j];int kind=reach567::kind(v);
        if(kind==3||kind==2)continue;
        float diff=value(s,v,j)-base+prior*std::min(0.f,proposedScore[j]-proposedScore[chosen]);
        if(diff<=high)continue;
        if(!boxed&&kind!=0)continue;
        if(!boxed&&v.plan.r.ball.q.x<s.p[u].p.x+100.)continue;
        if(!retain(s,v,2))continue;
        best=j;high=diff;
    }
    return best;
}
}

// Directional shot witnesses at the prospective reception. The scorer uses
// the same lattice as training, without access to the actual next frame.
namespace look627 {
struct Arc {
    unsigned sectors=0;int best=99;double clear=-1200.,soft=-1200.;
    void put(int idx,double full,double lag,int eta){
        clear=std::max(clear,full);soft=std::max(soft,lag);
        if(full>=14.){sectors|=1u<<idx;best=std::min(best,eta);}
    }
    int count()const{return __builtin_popcount(sectors);}
};
inline Arc scan(const Frame&s,bool rich){
    Arc out{};
    if(s.left<=0||!closing::flight.possible(s.b.pos(),s.left))return out;
    Path path(s);
    for(int rail:{0,1,2})for(int u=0;u<5;u++){
        double y=3100.+450.*u,dy=y-s.b.y;
        if(rail==1)dy=150.-s.b.y-1.25*(y-150.);
        if(rail==2)dy=7850.-s.b.y+1.25*(7850.-y);
        V aim={12135.-s.b.x,dy};
        if(norm(aim)>s.left*802.+390.)continue;
        for(int mode=0;mode<=(rich?2:0);mode++){
            Kick k=impulse({aim.x+mode*135.,aim.y},mode==2?660.:800.);
            Shot z{};rateShot(s,path,k,z);
            if(!z.t||z.t>s.left)continue;
            out.put(rail*5+u,z.guaranteed,z.reactive,z.t);
            if(z.guaranteed>=64)break;
        }
    }
    return out;
}
inline void forecast(const Frame&s,const Frame&leaf,const arc::Race&a,const Route&r,float*x){
    std::fill_n(x,16,0.f);
    if(a.actor<0||a.ready||a.goal||leaf.left<=0)return;
    auto z=scan(leaf,false);
    auto q=leaf.b.pos();auto w=scan360(leaf,a.actor,true);
    int n=0;auto put=[&](double v){x[n++]=float(clip(v,-4.,4.));};
    put(1);put(z.count()/5.);put(z.best<99);put(z.clear/260.);put(z.soft/260.);
    put(z.best<99?(leaf.left-z.best)/14.:-1.);
    put((q.x-s.b.x)/2200.);put((q.x-7200.)/4000.);put(std::abs(q.y-4000.)/2500.);
    put((leaf.left-flight(q))/16.);put(w.f[2]);put(w.f[3]);put(potential360(w));
    put(w.f[8]);put(w.f[10]);put(w.f[11]);
}
}

namespace choice601 {
// Separate alternatives from different physical trajectories. Restore the
// original menu scores so that its preferred pass remains an exact fallback.
struct Menu{
    int n=0,start=0,id[7]{};
    bool known(const Pool&p,const Route&r,int count)const{
        for(int i=0;i<count;i++){
            auto&a=p.a[i].plan.r;
            if(a.kicker==r.kicker&&a.ball.k.x==r.ball.k.x&&a.ball.k.y==r.ball.k.y)return true;
        }
        return false;
    }
    void expand(const Frame&s,Path&path,const Memory&m,Trained&pol,const Model&net,Pool&p,Discovery&d,int winner){
        auto&root=p.a[winner];int kind=reach567::kind(root);start=p.n;
        if((kind!=0&&kind!=1)||root.source==31||s.left<5||s.left>205||s.scoreDiff>0||s.scoreDiff< -1)return;
        auto&base=root.plan.r;int u=base.kicker;
        if(kind==0&&s.left>65&&base.ball.full>=55&&base.gap>0&&base.slack>18)return;
        auto&r=base.ball;id[n++]=winner;
        p.limit=N;
        for(int group=0;group<3&&p.n<N;group++){
            int best=-1;double high=-1.e10;
            for(int t=0;t<24;t++){
                auto&b=d.options601[t];if(!b.any())continue;
                auto&v=b.r;auto&q=v.ball;if(v.kicker!=u||known(p,v,p.n))continue;
                double ds=std::hypot(double(q.k.x-r.k.x),double(q.k.y-r.k.y));
                double goal=std::min(320.,q.full)*.00073+.00048*std::min(320.,v.slack)+.00033*clip(v.gap,-470.,300.);
                double adv=.00016*(q.q.x-s.b.x)-.019*q.t-.00008*std::abs(q.q.y-4000.);
                double value=group==0?b.v+.38*goal+.44*adv:
                             group==1?goal+.24*b.v-.00045*ds+.28*adv:
                             .29*b.v+adv+.34*goal+.00016*ds;
                if(value>high){high=value;best=t;}
            }
            if(best<0)break;
            Act v{};auto option=d.options601[best].r;
            if(materialize(v,s,path,m,pol,option,8,3))p.offer(v);
        }
        if(p.n>start){
            float old[N];std::copy_n(proposedScore,start,old);
            p.encode(s,m,d);choose(s,net,p);std::copy_n(old,start,proposedScore);
        }
        for(int k:{1,2,0}){
            int best=-1;double high=-1e30;
            for(int j=0;j<start;j++){
                auto&v=p.a[j];auto&a=v.plan.r;int mode=reach567::kind(v);
                if(a.kicker!=u||v.source==31||mode!=(k==0?0:1)||j==winner)continue;
                bool duplicate=false;
                for(int l=0;l<n;l++){
                    auto&b=p.a[id[l]].plan.r.ball;
                    if(b.k.x==a.ball.k.x&&b.k.y==a.ball.k.y)duplicate=true;
                }
                if(duplicate)continue;
                double y=proposedScore[j];
                if(k==2)y+=.00041*clip(a.ball.full,-260.,245.)+.0003*std::min(225.,a.slack)+.00017*clip(a.gap,-350.,200.);
                if(y>high){best=j;high=y;}
            }
            if(best>=0)id[n++]=best;
        }
        for(int j=start;j<p.n&&n<7;j++)id[n++]=j;
    }
    void input(const Frame&s,const Pool&p,int pos,float*x)const{
        int k=id[pos];auto&v=p.a[k];auto&r=v.plan.r;auto&b=r.ball;
        reach567::inputs(s,v,k,x);int n=216;auto put=[&](double u){x[n++]=float(clip(u,-5.,5.));};
        put(proposedScore[k]);put((s.left-b.t-flight(b.q))*.10);
        put(k>=start);put(reach567::kind(v)==1);put(b.full/90.);put(r.slack/85.);
        put(r.gap/220.);put(r.own/220.);
        arc::Track tr(s,r);int old=approach210::orientation;approach210::orientation=v.meet;
        bool orbit=kite::orbit;kite::orbit=v.plan.wind;
        int lane=0;
        for(int mode:{-35,2,-11,-9}){
            int budget=42;Frame leaf{};
            auto a=arc::straight(s,r,v.action,tr,mode,budget,&leaf,true);
            put(a.actor==b.who&&!a.ready);put(a.ready);put(a.deflected);put(a.miss/100.);
            put(a.room/190.);put(a.contact/200.);put(a.steps-b.t);put(a.drift/300.);
            look627::forecast(s,leaf,a,r,x+256+16*lane++);
        }
        kite::orbit=orbit;approach210::orientation=old;
    }
};
}

namespace choice601 {
static const Tensor<320,64> layer0(U"􀽲񄂃񫐼𕮋򑏱񳄜񐧒񌃀򏵵񣼓򖐬𤦠򓏳𦇟󏝡󏜿󵾁󬃶񟏼𔭖򑰎󹪪󐷥𶯀񈆳񴁕򉕴𜧭󔐎񽆑񐲡򮇀񿮰򌂋󔘌𛠐񲯫𥒗񏬉񄠾󓠬񬀏򛷼𙏫񥰅񯼩񐊬񀷀񜪅􌁌򻊬𩩆򵰁񱨑񏋡󦁀󐺺􌀜󫩜𞢐􋯭𕐹󎁝񠿀󈙈𣿳򐄴𝁻񫏱񰩲󐌙󱼿򡕨򜂽󉃬𮒎񴏣𾘍񐲪󔵀󝦙񋾘󆟳􍸂𲏷󾝺񐶞񠃀񽥋􃿵򉲤𙃘𼰎󮱣󐕂󐳀󚪆󋽒񥒤🠣󊰈𴺈󐋒񧐼𹌂􃳆𸚓󐃕򥏂󙙘񌧟󃰼𙵆򳲙󀇣󓩹񒏃󸸽񌟦󅀼󉏗󣲂񱃃󓢡񓏏󊲁񌖂򵬼𨕒𳲢񺇣󓔧򍏊𸥚񌻧𳔼񇶤򓱺󛅃󘡫𶏊񡦔񌊻񛤼󎧘񣰹򻋣󔙎𼏂򇔬񌖭􅴼򙚃񳰀󮉳󜑀𿏊󙦉񌎮𘀼󢰚𣲭𦖣󞉠񞏀󶘒񌳍󲀼򸰃񣱐󳍃󙍄񳏍񏔸񌓨󆬼򇥸󣲟󞖓󛍕𲏋𞨞񌌔񳄼𚉘􃲧􏧓󗙺򪏊򏔛񌰤񔜼𥰕󣲷򀍃󙄑򒏃񫅒񌁙򓨼񈦶󓰏򔢃󞃦񺏍񝈛󮶪󑷑򁰯󯥉󺴛򲍹𲒞󑣽􍕲򍯺󨔎𦪦󆄢򝈑𵍌򍜢𯀎𣗕󙳾𳔘𗌢󢺞􀲭𣽞󸁀򠗹𓿑𞿼􆀟󿷷𐼐󀔀𓾯󟯿𐂐񰈚𑾁𯷻𖅀򏫱𚺿󰔋𐾰𑓮𨅠򀋿􂿯󯗸𑂠񐀌􆁏񿰄􎼝󀯲𔾮󁗷􄼟񯄁𞻠񁛿󾼏񠇷𠿟􁇨𒀰񠔄􏼠󱀑􋺐񐔕𕼏򟋤󵿮򀷤󽼾򠼀񄄐🜥􊾼򢄀𤷐󐥑𸇽򛼕󣾍󞏽𶳠􍜛󩍀񐸋𦅮򐨞􊅼􎳹򸌅󣀨𘽁𿻅􃈰󁜞𐸱򢻰󿾂񀧡𝺢𐀏𴵿󲼒󲼎񎬑󽶾򠨣󾽮򐿼񈁞񡬆𪴲󟸐󢾰𯯯𐵡򔟥􍂝󟧻𸻿򯸟𚇂󏈜󤔯𞓾󮃮𱕄𱾐𾰟󼽰𱌚𖄿𱄏󸔃򓟾𛹂񎛳𚄍󁋲󉆍򏣋𝺐򞷽󸻔𐟶󪻀򰋶𱆐򏨚󨶒󑷮𙆾򯇿𜽁񏠡󴃼󝨏􍄏򐄂󦼍򎧚𲽠󾴁🺲񍗢𔊎򠬤🿠񐠡񓌐򮳽🅱򀣯𗂰񀳸􌂀𠀉𓁟􀐐􇂰򰨂𔃝􀛼􆽠󟿼􊀏񠜀􃿑񀌋🾑🏿𒾮󱃲󾁀󠐝𞁯刊􉀐𿬂𞁯򏴂􈁏󟰄𒅏󰘆𘃿򰃸𑀮򿔂𓾱🴑􋅀𯼄􎿟񑋳􏀀񿛺󿄏𐰕𑾀🫹𐾠𐘅𗾐􀬑􌁡񎼂􁄿񡏹𢽐􁈏𐼰񀬀𩻎󰬄􋁞򠼆𙿏􁈑𐾿􁴂􁃿󐘁🽀􀼅􅀏񟃺𖿟򁜄􈇎򰈒𝷴񠡟𠒍򡏕𪆂𾐚󏁏󀒳󢵭󌹎􀳰񫘨񙾎򠤋􈾁񤀠􁈔񀌇󰢚񀓷𣈁󁴚󻇫򢸧􅀀𠔋􇸱𱓥𞃯򠓸𘀐򟜓󵃞򾻽􌂀񞻼󫾯𰟽𙀀󿇽𞂑񮧮𗂾򠨁𧿯󟼄𤂐򰈍𙀿󏗾𼼐🈖𭁠񐇼𗂍󍿱𤸻𿐗􊋀𿃨𗂂󀋴𙻀󑈂􆀰󐣲󽀎񿿮􎻀񁏱􊀱򐀄𕾲񿧤𧃡𐋸𗆡򮻜􌅽񒬬󾺐󐺸𬼒򞉂󼽿𯔍𗿂򜌉󃇾􂼥𓁀򂄩𸵌􀨶󰐏򱜝𕹀򀔁𖄰󎃪󵸡򏔞𺅝󜜣􋸌򴓈󤃮򀨔󟌭񯿔𦉿􁣺󬃫󯃘򬳡󀔅󰃺𠜆󐸠񒣋𸓵񟴏􍄐򐿹𣁾񰳫􏿢𯸀􍄿󯋺𪸰򠄘􏻯󀸀􆂠񠛱𐻀񰗶𓃿򰈂𔽡😀𖸾򿣛𧾿󟷿𤼠񐷸𤄯󞼿􋿎򀈔􋽮񠔋𑂿񡓼𡿐򯻮𝺯򠗿𛽱񍰃𐸿𰇾􁻀򟸂𕼟󀘏󳅰񱗬􇂿󎸞󨹟𐤀𫂟򀀃𘺏񯣻􍃏򿿻􅁰󐃺􌂏𐇹􈄰񠛷􉁿򱋺󽀯󐴈𐾰򯧴𐾐𐘋𓹯󐬁𕾐򯸋􊾰񀏸􏿯󯗺󾻰𠔁𞃀񏜑𖽠𐧷𘃯󀿫􈼯󐛸𔁰𩒖􄃟𯀊𗀰񾬃􋄀򿌋󰃟񠇿􎀠󯫰􎿐𡟾𑼿󐈁𑿏􀓿􊀀򯟯𝿰񀋾𛁏񰀄𘽠򰣽𒀎󠔂𑃏򰄉𬽠󀋼𗽀𐰂􆀏򰰀𔿟󠈅􀿯򠐈󸂠󰬁􋾱򯛛󻑃󝿉򏮺􂸨𩷎񞼶󩍐𰔅񕈿񐗿𤜝𷤊񌯒񽃴󼩟󎄟򏱮􃋊􎯛񱔙󻂎󯃴🿍򞿨𕿀򠜂􀀟򏻷𖽐𐼅􄾡𐨎􀿀🜊𖽟񠄋𙁠񾸁𐀏􀗴􋁞񐠅􌾟󏴈𫽿񟴉𓼏򿫺􊻏󰟶𖂏򠇵􃃑󯄕􊃿󿴢𘽟򯷭𔷝󞛟𗂏򀟡𣸀􀀊𒅐🌌𭅿򎇣𖹱򟐋𚿯򐳡􍁀򀌇𗀏𰔅𘂏񑐈𒽑򿤈􄃿񰃿𖹿󰀇􊂿󀔎𙂁𡧽𦀰񯼛𠿟񿋷􉽁񰤃𒃰󞜇𡀯򰟽𔂏񟨉𖁁򟗮􌾀񰜁􌂀󯰈𕿰񯯺𘽐񿰍􆀐񟻿𛼁򟨓𕂯񿿹𘿐񠸃𙀏񏨋􇽞򟬀􍾿񐌀􌁯􏳺􏀀񏓴􏃀𐛧𥾠񟤇􊀿󟿪􊁠񀘘􈀠򠐏􆿀񠄎𛁁𠐀􌂀񰇸𙿠򀸄􄼀𐜁􅽏򯻱􉾰򟴀𞾮􏜋𥄮􂋻𩼑򮫹𚼾󏸄𘽠񜜂𛻏􀟠𞄰򎰇􅿾󁳾􌾰򑟥􄿀򰳨󺵱𰀅􊇯􏈀󽾟󐋽󳈎󱻬󐆀󌴂𙶠𐸰𣾲􁶴𜳌𡳽𡽼󞲝𣯞񬌖󹌯񑣶􎼌򌜆𢹡󁠽𖁞򰰦􇻐񱸆𘂞򀟼􉿐𐨉􇁠򠣽𖀀🸂􆂏󀨅𗿰򐋼刟󰓿𗿐򏤄􍁏􀌀􈂟󿿽𚽐񯣸刟򟷼𓾟󿻹𓀠񠧎󒻓򎗻򡕎𼿾􈈽𐺴􂿷񜠋􁅀󭳢𢺷􀀾𑘭򒋑󥫩񉗢󱐌򋤧󛱫󩧿𠶽󭋸󣂬򞏽𑷿󀏻𙀯󰟼𤽾󰏷🀐𰯾􌁯򠌄𢀿񏬋𠾀񁛶𖽀𐘈𔽱𾈋􏽐񠛳𝼮򏼂𗻿򿛺𛽎󿷶𙀠𠄉𒁿󠋻𕾿򯬇𛺀𰄂𖾐򑀇􉀏򯼌𔼏󐨋􃿠𰨂􇿽󰬌𖾏􀄈􊸏񰃺𑁎􀐋𓼿񟸂𔾠񟬇𚿐񀔍􍀿󯯿􋾏񯸄𑿰񯛽𓿠񟸄􈿠򁇻𕾀򀈄𕀰򏷻𑀿򐗲􍁏󟜎𔂀𰄆󿀀򏴀𓀐𠇾𐿐񿸁𑀠𠃾𗂯󐄅𒿐񏸁𐀀񠌂𕿰𠀀𒿯刚𓀀񀄀𒀏􏰄𓀐𿳿􎀯􀄀􍀐񠯴𒀮𑇳𨼯􀫰􎁐🴀𕅏񯀃􈿟򏘂𞁾񿳶𕀐򠷰𐂐򏤈𙽰󀛾𘿐𿼄𒀡񁠗𖻎񯌐𐿰𠇾𒽿󐌉𒁀𿳿􏁰񐠀􎁐𠗾􋿯󯴅𖿯􏬉􉁯󠜀𛃡🰂𐾰𯻿􅿠𠘁𐀟󐗨􎾐񯏹𓿯󐀀𐾰𿼄􍀟󯸃𒿰🟿𑀯􀇽𔀀񟻾􏁀𠋻􏀀񐄁􎀯􀋿𑀐񐀀𑀠𠋼𓿯󿿽𐁏􏸂𐀀𐀁􏀐𐃿𑿠𰃿𐀿󏼂𔀐𿸀𑀠𰈀𐀀𯻿𐀟􀌀𐀯􀀁𑿰𐃿𔀏􀀀􏀀刁𑿰𠋿𑿿󰋾𒀀𐋿𑀠𐇽𒀰𐈄𑀿􀈂𑀯􀇿𗀰𐀄𒿰𐔃𓿠𠋽𒁏󏴆􏿟󠃽𑀀𠋾􎁀񰀃𓁀񀄁𔁯󐛼𔀿󟨈𘿀񐰄􍿿򰀁𐁠񀐀􍀀򏼀𒀰𠃿𐀯󀃸𑀯󠼆𒀰񯿽𓀏󐇺𑂯􀃾𐿿󰇾𐀐𠀂𑿀𠘂􌿠񐏱𒿰𠈀𗀐𰘃􍀀🴃𑀯򠃽􌾀🳾􌁀򀃽𒀏󟰃􎿏󯰃􏁐𯯼􆄐񐐆𣽏󿷴𕂿򾬊􂻐񟫦󺀏󐘃􌁰𿠕𐿿񰻥􋽯񠛾𙽯򀤁𐀞󐣬𐁠򐏹𥁁𐇮𑿐񀌂􏀰񐌀𓿐𿴁􏁏刖􏀀򏴀𑀯􏷺𒿐🸀𐀰𰋿𘿀񟼃𔁀񐈀𓀟󰀆𓀀𠃿􏿠𐋿􌀏􏼂𑀐𿷿𑽯󰔂􋽰𠔁𒀟󀈃􏁏󐌂𒿰𯸀𑀿󐘃􏀐񀀂𔁏򿰂𐀟󀘃􎀀🼀􋀠🻾𐿿􏼃𐿐𰇿𑿀񀀃􆀐𿴁𗀀񀌀𑿟􀈀𖾰𐈃𒿀񐣿𒀐𐄃𑾠𿷿𐿯󠄃􋿰𯻾􏀟􀇿􍁯󿷷􏿯󰃾𕀏􏸃􋁠𠐌𒁰𠐃􌂟󠜂𑿀𿻾𒀐񐄄𐿰񀓼􊿿򠀄􊾿󠋻𒿿􏣽𐁨贛󵯑򢔁𥇽󨇞𚆸򽨦󴋡򭟌𨼡󁠏􋹯󂄬𣌼񒟓􈈳󮚛󇌑𠇇𞸄𞪿𖊑󬘒񃬫󕏚􏁠🼁􏀿򰏾𐿠刉𑁐򏻽𔿰񰄁𔀠𰔁𓀯􀋿𓁏󯨃􋀟󰄆𐿰񠈅𔿠🿼􍿟󠀅𐿿󠌂𔀠𐀄𐀠񯼅􏿰񀄂𒀏􀏿𒿯󿸁􌁀񟸂𓿿󏷿𔀐򏯽􌀀񀄀􏀀𐌉𕀀񀜀􍀠刂􌀰🴁􏀀񐀀􏂀򀛾􌿐𠋹􎿟􀃾𝀠񐌃𚀏􀄁𕁐񀈄𑿐񿰈𒿠𠜅𕾠🣿𒾿򰨄􅀐򯫿𐁠𯻿􏿰𯼁􏀿󀈁𑀏􏻿𐿟初𐀏󿼂􌿯󯼀𒿯󿼁􏀠𰀂􌀀𠌀𑀟򯼂􍀰񀏽𒀐𐀀􏾠񮿿􉺟򱌓󾂟􂇬􃂿󐿺􁻱񠜈󼿯򱼂𤃐󂸝𥁍󿗻􂶯򾋵󽃍󀼢𧀰򾈊󰅿񁰀󺸐󠰀􊾯񏼂􋁠򟬈􊀐񀈉􎀐񠈂􌿰񟫿𕁀񯨂𖁀󐀂𖁀򏼋𜀰𐋸𓁯󯯽􊿿󯳲𒁟񠔇𙀿󀐀𐀏󠗹􎿰𿰁􌀀𯸁􎽰𠇿􋃏󠌁􏿯󿸄𐁟󏫿𔀏򿰁􏀀񀈂𔁏󰇽􎿿󠃹􌀀𐀀𐿠𠓽􍿯􀌁𒀀񰃾􉿀𰃾􊁯󿸁􊿏󿼁𖾿󿳿􎀠𠀁𓀀𯼁𓿏󟷿𐿿󟨀𒿀񠌀𔿠𠀃𓿠🔄􏾠򐄃𕿠񰏺􏿟􏿪􋀰񀈀􉿟󏼊𗁿󿣹𑀏󰌂𑿯􀛽𐾟􏨃𓾠񠌂𔁠񏤌􎿰񠀇𗀯򯷽𑿟刊􈾠🸅􈁏񯸁𖿠񟴄􌿏󿬁𔿏󟟽􋿯󟨆􇻰𠄆􈾯񟓻􍾀𐌃𕿟򐃽􅀏󿿺񋊯𰦿􃁮񁈃𖱠򁨶򸞃򟻋󗓻񑃪𾇿򯛱􉿾񁬃􌱐𵇈󴠓񠩓𻀀񤉔󕈂򟘑󺴌𯋄𴵎󱣿􏀠𰄀𑀯􏼂􏁀𿷼𖁿󰀃𐿰𰀀􎀀𯸀𐀀񀈃􎀯󿿼𕾿󐀁􏀀񿰀𐀀🸁𒀀𰋽􏀰𠘀𐂀񠈄🿰򏼄􍁐𿤅𔁟򰈅󶂯򿯽􌽟􏰃􈀰򿷺𛁀񟬅𘀀󏷿􏃟􏳾𒁀󰬂𗀐𿰁𐾿􏃾𑾠񀇹􊀟󠔀􏿐񟻷𚾟񟷼􌽟򰌌𑁯􏠂𣿟򠌀􋾟󐌇􋁟󏔃𕀏􏬇𑂟󯧿􈼰񀤃􌁿󀌄􍀰𠗿𓿰񏨂𔿟򰄃􍀐𮼃􍾿󠛿􎾯󿨊𔀏󀄃𓿐񿻺𒀏󯤂􈾠𰄀𑁐񐇿􌿀񐋾𑀯󰀂𐿰񀄂𐀀𐄀􏀐񿼁𐀿󏻼𑿠𠄂𒀠񐄂𒿐񟼄􎀟􏻿𑿠𰃾𒀠𯿻𒀯󠀃𐿰𐀁𔾯󰓻􏿠񏻼􏀐񟻼𓂟󰌂𓾏󰀂𒿯􀈃𙿰񏴇𐿐🴀􋿰🫿𐿟􀄁𒀏󟘀􏿠🿽􍿰񀐊𐿀󀧷􉀏񱃾𫄰򐴇🿐񰐄􏁿􀈉􁃑򰘎𔁐𠓹􋾰򁇾𒄐򐀄𗁡񀼀􍀐񿜂𑀀񯨁𓁀񏨁𑿀񰈅𑂏􀛵􎁟󠋸𘀀򀔅􊿰񯼊􏾯򿬀𗁟򯼇􍁠򰄄𐀠𐗺􋽏󰃿𑂀򠄁𑀏񀟿𓂏󠨈𑿏󐏩􍿰𰠊􃁁񀳶𑀰񏇸󵽰𿨏𐁟򏻲𐾯񀔚𜻐񾳸󯾾󰈌􄃰󠌋𖾯򠋹󽿟󀈄𜈍񱟥󯿯󢌌􉴰􍄅􄁰󡠛󨺎򢸈󾿞󝿦𧆫􎛣󸀎񮧳𬂀󠐞􍌀񲟰󨾡񱀣𹹡󯼁󵾠񍌃𑀐𯴌􋃏񠴀𔁠𿻹𐁀𯫽𝺐𿳽􏁏󰃹𔀠򐀂􋂏󟛾􊿟񿳼􍀀𯰁􍀰񀜈𔁰𐇸𑀏󟛾𓁏󯴃𗀿􀏿􍿐񯷽𔀠񠇿𐿠񐟼刟󰃼􂾰󀄀𐁯􀫽𑁏󠘇􌾏𠄈􋀠񰛿𖁟󯻻􍁠񠔅𔁐񰐅􈃐񿷴𘀿󏤀𒾏󠋿𘿰𐌁𖀏󏏶𐾯󿰍𒄐򐈊􄂀𰔁𑿠񰋼􎂰򏨋𙿿󿴃𓀎񏏹􉆟򎻸𻁁󍲋􁊯󌬡􋄰󿿽𝻯򳜌󢊐𑰕񍻯􁇚𭉡񡷡𪂐𳠤󺌯񰧣􍁢𼜎𤷁򱤀𖼲􂈎􍻀𐳯􈂱񣐈􄃰񐔅𻄌󠃟􍹮񿰘􊱐𭨀󵺢𑗊󀂼󎳌𧼎𞘌􌇐񑷞𛹾󏯍􈁀񀠆􌃠𐼋􃿠󀤈𒀿󰄒𓽟񀤈𖃯񟸆𖃀񀃽􌄱񏨃𙀐򰷮􆽏􁋿󾿱𞸒𗁯򐏭􍽿𮬄𠀯򐸈󽺟򯔅󥾟񮀈𘃏񁘕𞂀򌻲𵁏󑈂􎾠񿼦𤂀𰈓󿼠򭶾𔆑񌳝𘂂򠓺𕾯򛐅󤷿𐠛󔁠🳾𓁀𐏽𒾐񏻿𔀠񀃹􌀐𯼃𒀰𐇺𙂀𰗼􆿀𠗻𖿀񠈃𙀠򀔄􍀀𐇼𐀟󟬃𑀐𯰁𖽰򯨁𚾰񿯻𔿠𰬆􏿰򏸃􏾿󠈆𔀐񟸆𓿀󠳺􏿠򐟰𘀿򠔁􏁠󐷹🁯󀋺􉁐񯬃𞁀񏰀𑹯򝴌𧸏􎬥󵿟󿄆𐿏󯨈󕈞󾇴􂽑󐘖􂀡򢔍𒽐󯳿󹺿񀓉󿽠񟓘󭽰𯓾𬁀򏘍𛺂𝫿󻀰񱌍𑉠򑔌𐂏񟃻󻽑򐓭􎀾򀰌󹅮񱗭𡀁񑄅􄅟𰌌𜹟񱛜􍽎񐈒􄾟󠠙𡈀򡧼𔀏򟧂􏳟񟏐𬀁𯋴󽹾򎸘󙋎񻋵𖷿𞶳􈵟󐫁􃷾󾫳𢸝򻗤𥉍򢖕󻈀𭷫􏺐򒗿𡺒𐤪𠶠򟘃􋁀񏜏𐽠򀇼􆼰򮟦𒁯󰨙󹿟򡋴􆽯򏫻𜾿􀣵􏾞񏜋𚿯􏌀𧹏󏴇􂀠𯀇􇾰򏼄􎿠󡨕󿹑𠫩𑇎򾫿𡿱𯘠󽂞󏔒􇃿󞗹󠁾🋤𭾰󯘄𔂟󝿙𜆞󱬡𰆏󯼐􏀏򿼅𒄐񿸂𐁟񟸄􏿠񿻽𑁀𿔄􍁟󠘀􅀰񀏽􋾏󑌄𔀠򏔆𘂐𰇯􌀐󰗻𠀀򯠊􏀐񐣯𛁾󐜈􋿿򠫾󽽭򰟴𝏟𐻩𣉰򀴇𸆑򮯣􋈭𰃺􇈣𡔯󠀱񰜥𐃯񑨨𣿁򢃒𒃞񿬭􃿏񤤊🸰󰿐󴀎󱿻󼽿󌤢􂼽𣇪󭱟򡙈􆼯񿣝󝍂󏜈󠻀򭋿𒯟򾷮󱹃􂿳𨈀󢄓󷀑󻤡󮃀򑃱𡼑򁺧𤷐񁬆𜽑򍿻𒁾󯯯𝃀󰨉󽁡󟸝󿷐񀤒𗅲񾰐􆿌􏗱𝆟𰐶􅽒񰴣􂿐򞯭𗻐񐠏𡄂𠠅𦁟򾓭􉿰򏟾􃁏󠏲􊹭󜟾󸷐񽤉𮺾񑟻􄁑򐓨𐽯򏷛󶿯򞔊󣇰򡬎񋺟􀐇𧆿񁰍𰊮󯿩𕇾񿯸𮃠񏘃􋃞򯣻󲷞񰫻󮄌򮨃􆺁󏷮𛅿񀀂􅂐󎋬󾺠񠣖𠄁񏭅􋾰󀀪𷾁󠬘𺾿𿐇󔅏񃞺𒿎𬟶󱉜󭛔󶽠󞤪󱹢𲛮𔬮𢮢􀇌󀧨𬅡񱫧𥬏􁶼􈾾󼿝􌳐񌬄𙒁񁻴􂃜󿤑󳀿񟈞𴺀񟸁􄻠𽳵𮽯󯀟󴿱𠇴𪇿󀓻􌻡򿳺𐺱𢌁𠂽򀨆𙼓񯻺􃂁񒤌󰅀񏣭􇿏򏿣􀼢𐤑𱁞򰃦􁀞򰗉𚂰񰘏􈾟󮧼󽂐𐏧󸀎򠷵󳿯具𕸯򡔀𕸠񯸀􇄀򿬨􃅲󐀋𗂓񋣬𲅁񠭃𔄱򿰦𓀏񎻓󷯀򄄝󾼑󮿂𸈾񞄉𐽿򝤓􁀿𪳑񃌏򞆻𺅰򐗵󿍀򁏶󧉱𰫶󴈌򡏲𳂏񠰥𨂐򿰅󽚳󍯗􈄱򀫝𕐒󍿚񙂋򡴽󨵻󑣦󥏊𿐟񆃯򓡡𻽟󢣄𡺀򿶶񥂰𱫍𭶝󣌋򏊝񎰊𨌥󓓚𞻰򪠲𪼐񲙿𙍽󣅿񆪞򾷤񲆞񮘜𖳶𒠎񸍒񳀁򑶰𤻌󬰌󍘟𛰞𐤡𐂀𿼊􋼀򀫹𢄟𮨑𼄿𞜋󷇿󯟵𣁟򿨃𝁲𐃮𜃠󠓤󹻿🟬𣀒󎣷𘿯򏸎󡁏񯓽𒿞𲟭𔿏𑤐𡄎􏰎𐊏󀔼􌺯􀇰𱼰󀻷􈺰񡄏􈻯󯬂􄃡񏰚𑃰񁿳􍊟񿿨𫺏󀰉𦄁񰫶𔸫𣿛󷗞󑼍񦁓񿠉𓄘󠇪𕇿򡪟􏅄򥗩𥷻󂨔󕉝񐧺􍈳󁒖󱼽񁇤򑂱򿋚𨁲񀔛􎄢򮇱򑉇􍘃𧚅󮹷񉅘򔝿򞲘𨄌􋑥񒯪򸷎󞹐󰸁񿸙򑈀񜏨񤿼􅸭򤹜𪨆𤦮򔢂󷴭񟀴񣅚񎛻񞴮񘪟򠍟󞲇􄶷􀼬򑍾𧿘𴰈𨤊񊱓󐦷򏺃󉹜🶲󉂙􍺱򪁿􋈯񬄭􌠛񻓍󗀡𞼵🾑󮠚󯼎򂷬󺺀򀧹􏅞򠬰𾿀񟀙󺀟󠀝𠹒򰈑􁾠󰣼􌂡🐖𷂌󠰃𗅠󠠃􌼛񀇻􅿿󡓮𓀀񿼬🀢񰟺􇒀򰔉􂄓󽴗􌺌󐘀󫼟򒨴𐻣򠄞𯂑󀬍􌈟󌬩󮺮򞸦𩿿򀨥𱺿𱻠𮾑􁫺􂇳򮧟񋽭񛹥󿺟󮏓󜷑󏃪􎊒񱐢𻶑󾫲𣻬񭻹𑁟򀇛󡾿񏶑󆽮񒟤􀊎򯼠󉀬񱰗󌎎󬸤􋽯򯳸𔂟􏠇𒿿񯸀𒿯򰟼𔀾󟛿𑀀񟐋􄾟󀨄􍽏򰌍𖿐񟻶􌿏􏻳𑀟󯰈𗁰󿸄􊀐𰌊𔄐𠟴􎁀󠟿􎂟򯰀𔅰񿳫􄃐񰗴􇀀򟷿􂼏񰛳􊾟񠓴𕿠񀃲􏀀񮀂𪂐󿿼𔼠𿀊𐽯򐨒𣀟󐐉𑁏򐳹􋾯񯧻􉿏󿜊𘿐򐈅𕾟􏼊𑁠𿯻𓿐񿋾􃿏󏼅􍁰򐬀􋀡𰏱𞀐𠘁𖼯򁧿𛺰񀜆𒀀򟬅𜀏򁤓󿿠򿧯𢿏񐈁𩽏􀨇􎀠𿧮􃄰𿻼􋁠򟿵𞄰񀇷􍻀𿼕􋀠񿤇􎺠񎯦􀆑𓇚𤼰󮷪𗾟󂤌𛾡􂧩􁿰񐃻𴈠񠬑𣃀񿯶𪁡󀘚􉷽𰛪𑁯𾛳󑃠󠷰􃃾󯸠􉅏􏗙󽿰񮛱󸽱𒿙󵈑𱳺𾆞󲄔􏺮󾜟𞄮񫼂𴿎𰲼𯷱􏛷𒾾󀔪󷄯􎼕􈼝񾳆􆻁񎃋񊅟󱘢􀄮񣳫𲇝򂩑򿀾𿫲𥉋𝸖򏻫󾳷񚏢𲽃𙎭󋧅򲃀򒘊􋉚򡈪󸸯󈏅􋷲􎳚𕸍򯛽􃀐𠋾𕁟󠏿𗿐🻻𒾑𿧻𦀰🴁􏃐񿨁🽐񐏼􉀯󐏻􊂏򠛾𓽰񯠇􌿀񐀀𐾀򀀁𑀞󟻱󲀱򟧲󻽞󟷮𩾀􎳹𛼁񁄓𤀿𿷯𞊟𲄒􎾍󯗞𖇏󱓬𨶎񯟨􂼏򮫴􇹯𐌁􇄯󰸤𕾢񿇻𓀐򑄉𥾰򁐝𤼰𾬎𝼑񢣞𚄯􁤉𐁰􏴁􌿀𐣨𣉟󐸋􎼠󀘅𲿎򟻲𜁰񟸀𒿯󟐈𖿐𩈚􃇀񡛨𤾭󾤂󬶏򀔥󵽿򲈉􎾟󾼙􃊿󯟺􅂟񭬀𗽀𡛩𦃟򎼒󾀿󏄀𲻁你𢻐񰛱󬵐𭋵󶂾󎳪􎶾𰧺􇳏󟃪𲇀𑈊􏀞񏠑𓀽񝸈𒻿񀌀𨅰񝛿𘿮򑀍􏇟򍼖𣀯򠐐􃅱񟞼􎆀򀛢򩀏񂓳񺛼񓤋󢄍𿮶󢋃􁓷􄠐󓝋񙴞󄸁􋂩򼩞󷼒򡐘𳅑󛣻𨿟󌘉󳼽󔳤𕾪񟔸𘁎񳫙򆎗􎯳򵊐񁏾󰺦򭉇󕵰񳐅􋅥󳥅򑿿󴃢󅄞􍸪󥉿𑠉򝾮򠫴𢠟󝎠𗅣𸄨󫾯󿫹􌀿󠗽𓿰𿬃𕀿󯜃􉀏􏯺𐀀񠠀𔿰񟴄𒀯񰗼𙀿򠯸􊾿򿤆𒿐切􏀰񯳼􎿏󰀃𚃀񀜍󿾾󀋱𛿮􀯵𥄐󰃯𕻿򐀓􆄾򟰗𞂠󀐊􇽽􎫬𣁯𰘗𓿠񐠒𝽞񱋾􁾿򰛭􍁀🰆𒃐񠯹𧿟򰐅􏺏󯻳􊼠𿷲𕃎󰘂𖃯񞳿𔁀切𗂐𲄁𓿿򿴀𖾮􀳸􆀿󁄒􇀐🸈􍀎󯼘𗃞󠴅􎀿򀀂􂀐󏰇􄾟𠌈󪆯󟛿𘃿񮄌𐾠񏿼􁽐󏈅𑂿􀼇󲂐򮼀􍿾򟿵𐁀󰯿𖀟񠿴𖿠񁏳􉽐􏣬󴿮򀫜𤀡򐯥􏇮𿣣𕀐񰃣𖂀󡯷􂆁𱴆𹀯𑃷󴉟󡏾󹽐񑃺𗇁򟰄󱿐񑯾󺶁񱗞𔷰󲈐󳃳񠛬𕟰񼴨𘄱𛳘𝼣񱄒𠄁񽬬󂼏󱻫񓿡򍺾󾄐󀧪􄻏󲇴󙽑򞄁𒆃󄛳򱄏􂶄𧩰񪀀򑥢𾱷񫇘󓸛𣄍󳈈򻋇󻼑񊬀𯯟󒊻𬠵󫵹񬁬񢿏򂰜񝔁񯲼򓥂򤇹𐿿􏼅𔁐𯬁𙾿󿿻􌽯󠼀𞿯󿌂𐃀񿛳􍁿󐔁􏀀󯏶􈾱񏣿𔿿񿋺𕿐񐠀􌇀𰨆𔁐🈊𚽟󟬋𞃎񾷬𛸐🔓𗾾󁔅𡈀󰔌􇇿񞿴󢼠򯟧􋺑𐋾􏃝🋹󻂯񂬏􋃐򿼁𦀯񞸑􋆿򡈕󾼰򟰑𝷰􍴃󿼍󁻲𭿰󰔄􂻰𠈇𹋮󍒿􏅠𽫦󿻟􂣛𑼮󰸁񘽟򁻢𗃑񎫹𣅞󰄝󾼿򎤎􊿱򐯹󳀠𾫤􎺮󾷻𧃡񮌏􋁯󝃽􈂀𡣶󸂑񟠒󧹞󏳬𠀀𯗮𡄠񁀓󰺟󑃥󺁰󀰅𢲠񀳳󼀏𠓹󞿰񿳻𝺱𯯦􃀀򑐍􄼏򭘂􌂰񯓽􁀎󑇟󩅐𰿣󴈾񲫿𶼐򰤧􊀒򏼠𲽯󐔊􌆟񯴢􃀯󯌓𚅁򱸘󹌠􏇵󾂰򿬓􌃢𠃹󾈀􀠙󢁟񠜍𔁀🇲𕸑򟌓𓸿󱨘􏋲𣴞🇑𯯵􂽿𰤒𧃰򐤁􉹯򠨜𑀿󲬘𦼡𞣳􃹀󁋫󵁀󟰏𑶡󿰠𡁀򏀈𐺏􃠍􋻞󑄘󸅏􀷾𛿀񰫼􆂯򯠫𘃞񏸓𢾁𱟴󾃐󏷸𘾡󁟯𙂾󿳷􁾿񀷼𔬀𾨌􈄽󑓞󷵱򱓼􍾏򀸄󼻏򰃰􃉁󏓹𗈟󎐀𱆡򑘎𬁼􏜍𤹽𽷋𑀏󎇫󵋠󁤠􈀐򑳿𦉾󯯺󳅎񒴦𖁀񑄀𘂠񀤛𐿿󾸕𫿠񐴃𔄱򟰎𣉍󏈓𣸠󏏽󹁰󎟸􎸑🏒𓻰򡼇🁿򯓓𕾏򀣷𜺀󿐫􍃑𐐙󸻟򀤄󹁞󯱒𚳮𡳴􁭠􁷊󵇐񿴟󖋏򿄕􊅰򾠉􀿱󅜶󎇔󞋾𺁞򢇳񣁟𭰄񂻯򱃫􅻱󔛔󬿟󑹸🄠󱏡𒀮󝣤𡒮򾼮􏩏򿧺𦸠򰘃񎘓񃟎􏊍򀇒󓲐𮳒󫶬󬌵󶟛󰨕󫀮򓇱𘇅𔄜񁄭󁨟󫀂𰋩𤃽񳓼񔉯򽨲𴿘󡌹󣏾򁐉񤹯񰷜󊍑򡂼󡴐􏔔񆵗𵳨򊇍󣯏𓏸𢷷𡀳𽘍󯇠񫗣𨈉󎃆𙶪󯑋󳿰򂛜𓿜𳋣񁯂񝏿𛻒󁂠𢫺񠯴󤂝󾠏󬳟񟓘򴸻󻫮󓥲𿋚󡙜򤸨󺀽򎓸🻑𞻌󉄭򐳌𻾼󁎺򸁞񛔚񆰮񢐤𰺾󐴲󞋟򰟲􄆍𿔜󘁚򄏳𮉁𥎧𛃞󡃵󮶲򟃨𨶼􁓒𙼱𝻤􂺛󬳰𞬢󁷾𺼌򏴒󝊏򀬜𴶯􍅈󱻃񁛙𩵒𲏩󝵀񂄄𞸁󄱂񘹟񝣬􋄏󾼊𗁠򎍂𝺀𮈓𚭎𐰆𫵠򏇳𸄡􏗰󜊠󿰒󽾏󯩟󌋏񡳕𡲼򟌡󫍍򎧴𑶀򩿷𧽡􁇺𛾏𱔅𓁐󽧵􋵂򁪯񏼼𰣒󾸭򓰅󡇐󒾆󫲞񐠾򳿞񮘑񜻠񽳈򨉻𿜢􁴍􃃤󳸛󠸛􁺡🌐􀾑񠛾𓁒򂣩󩆿򒰔𯻰󺛏􌹄󿋼󱾒񯮲􎅏𣤙󲈁𡨺񆁟󏏀􈅃𭨰􇸀󳜍𜑏󎴈񂀟󿿼󶅏󀄌🻐񯬘𜾿񿫝𠽯󿗱𵸻󮴞𓽱򰃻𖈯񟋲􍾐𠟲𘃎򁧽􄻀󲈍𬺡󂻢𑃀򎬥󲵰򮳬𘂰񿸴󤾡󿟦𢠜𮻞󤱟𬏘򄷜󎁕𫩕򾫒􌴿򓳫𥏾􊼍󏳐󁰲򎮭𒬽🷢񕷋󣭯𙰲𺋾󞯵𨊼񰇱𡽠񁳮𚼰񱟴􁁝󐓍󐽁󯸏𜻿򏬓𚺁򱓧󴃐󎳾􆻏񍸅󵀰򎛒􃿫򁓩𲽐򠃣􊺝򰜃􎁏𐟡𗿀𿜆􅼑񏛼𞻡񑌐􂼀񁄀𖿀󾈕󻀱𰴆𘂟򟋲􊽁򱣺𜻀󀋼𠼯񿣧𔻎􀐘𕿯񞸗𙀠򠋮󹺏􏏼􃀎􂌖􎼀𯬒󷂰󀀕𙀐򀼊􍻡𑋼􎿟񟫸𸀁🌊􄀿󏘚􊾏􏧿􁅀򐄂􆅏󐫾𫃰񐓻𰿲񮤀𒎀𠌞􎹲𞿺􁾟򽛶􇵿񯟧𝃟񰌇􎃿󏯸􇻐󰏶𓼁𭨂𑾀󁌖􋺰󀨌󨿿򐘂􏁁𠸆􍁡񀻾􇸾󯜈􎀯򀣼󷁯󿋼𑾯󐰑𒺏񟟱𙂠𝧫􎂏󠠆𙿎򮰓𐁟󑋧􁿞󀷫𖾠򝃮񻐍񞐵󴊌񶋑񟅰񩔔􄎃񂓂򏈓񃚹󀎜􁦿󜯴񮧢󜔬񽿶󕺒񳝜🍤򞽗𷇭򟧜󎼾𬜅􎔒򀴭􈲑􋿼𯊡𴌟𥇢񀫱󡬟󯣹񗷠񒄷𫿮󽯯񋄟󎔒􅓂𡐎𛋓𲔳𗒡𡟿🴒񍓢󙼼󟯼􁽿󠋴𖿱🳳𣿿􏸛􈃏򿌏􋾠󌏵􉃀󠈈𡄀򟠆􋿿􀃷𐹿𡗻󱾠𿨇𚂯񐘄𐹿򀀁󿄐򯼂􉲟򿴈𗅰𯟷𑿐󀀅𙲾񏳮𜁀񎬎𗀿񐋭󶻰񿰉􎁟򱠆􎎀򟸃􊂟񿫗𖁠񎷧𣿱𯸎𚻿󾫪􊂠󀼏𓂾񑄇𖂰񑳶󿃯򐯿𐽯󀛷🆀􁀇􎿱񀌈􇂱򠰘󻿐󿴋𑅟󠠁􊼯򰣮􆁯󯼕𘽐𞗦􋾞󟴉􊹰񰰃󾺐򐣪􉀰򮰆􊼀𡄉𭿾󟘆􌃁񀨆󿃰񏻆𕁏𰨈𔶎򝰊􍼿󯤐􀻿񒐂􁾠𰀆𓀿򰘁𔾯򯷿𒾰񠓻𒀏􀇿􍽰𐋿􍁏则􎿿󀄄𒿏󐣽𒀏󰋾􎀟󿼁𑿰񏠇𑀐񐄁𐀏󰘂𑁐񯰁􎿠𯯹􈀯󟻾𒿀𰏻􌀠񰐃𐿯􀐀𐀀𠗸𒾠򯧾𓿠񏷺􋾯󠌂􊁯󰐂𕂿󿳻𗀰򯤖􅀎􁗴􎀡򠨆􀻀񮛿􏿟񿓼𑿐񀟻􇂡𐰋𜁐𰼃𒂏󰤏􏀿󀓺􈿰򠓫𗽠򐔄􆽀򏄁𔀿󯸀𐂀񏿺𐾰񠄂􌽠𠫻𒄏򿸆􌾠񿿽𓾐𯴁𑁐𠇿𑾰𿯾𑾿󟳹𑀀刁􎁀񠐃􍿟󿿼𕀐񟸄􌀐𠃾𖁠𰇻𐾿󐇿𐿀𐄂􏀟󿷽𓿐𠄃􋁯󀌋􋿀񠄂􎀯󀠀𑿿򏼁𑀐𰃽􎀟󐛺𐀟󏻽𑾠𠜁𑀯󏤃𘀏󯼅𐿿󿫺𝀰𰄃𑀟󰇾𘻿􀛼𚿠񀈄􉀯򐈂𒽐񯷿𓿠񰓽𒽏򰇿􁾀󐏼􍀿󯤏􎀀򐐈􋂠񟌉𕀐񿰓𔼀񟴃𘁏򯠅𨁎󯸀􉁐򟿻􌂠򐄃𖽠𠐆􋿿򠛾􏾯򾛿𔁀񰻼󹂟󀘈𗇰󏨊􈀟󟟽󷃯󍤊𞃡𰟼𗻠󯳲􌼟񱓛󽂠񟫹󿁟󠘐󷺀𰨐􃀐񠄂𒀀񯛺􏀠𿯻𔽀񟳽𕁐𰟺􌀠𿳽𒀿󐃼𓿀񀃽􍀐񰇺𐿀񟫻􌀏􀋼𗀀𰐀􅀀🬄𑿿󯫺􎁿񠐉􅁐򀠀􊂯󿔂􇿿󠨅󺁐񐔁𒀀򟘀􄾀򏻾􌀰󏧰𗾯󐐁𑾐𠔄𕁀𐃽𒾰𐟸𒁠󮤙𷋯􏽽𑉱󁫷𓃾򎜶𜄠􃓡󄼿񍭿󉌎􀗸񁅍񒥿񺟾􁘍񂠟𑄸򲱟򰷭𤉐񒏡𔘯𿜢􅸯񀿼󳹬򲸵􍌐񰿈𱸽󰧩񌿳񴟣󓁐񠣜𮳕񄖻𣃿󳏙󵇿𑴠𙁟򽎺󜺓𯴩󔎏񿌗𖄮򌾬􆂰󠛹􀽏𱇳𕾿򑗳􄀐𠄏􊀲𐌊𐽠兔🀟񞘔󿽯𰫼􄆏򠏲𡽑򟜁𡃏𑃲􇼐𿻳􇼏򀐈𐿿􀏵𠽰􀈄𐁐󿸇􈿯򰤂􏿐𿨆􆻐񡃳𓁯򯜆𚾡񑯨􋾰󠋮􇾟󯷺𘀀򐇼􎀐𿨀􌿠𮿽𣿲𿻰􊵣򁜊񎏀򯟿𡿡󱜊󃻢񀤆񑄁򱐊󮌐􁟻𵂀򰗤򽅫򢯾􌋰񱨃􁹽󮴁𞿐𢼚􂈐񐳺􍾏򰻱𨼐🸍𠾑🟺𜾱𰿺𚃰񐓺􋇏񒄍𛿀򯿲󼅞楂􅄟򯻼󻾯󯜉𙂮󟛲󸿏򀌃𐽿򰨅􉄠񑈍𚂏󎳫􂆮󎄐𬸯򏸌𘾀񾯤𗁁𾟵𜼠񟗰𔻯򁧹􎀀򰧫􆺠𿼉􅿯򑔄𗁿򟻴𔽏񿿽𑺿񀛶􌀿񠄂𞿡𰘃𐽡𰣰𔀟󠬇􆿐񁤁𗁟􀄁􇉐𯄅􂼯󐓸𑀐󐇷􆾾񟓷𚄮󠐌𛽠񏴑𔼐󀟷𙃏𿬅𝿏󠯺𑁯򿸋𙁠򟿹􊻱򀜎󸃾򿜂𑾯񟗽𐁏𿄑𕂠񱰍𛁠򟣽𚿠󐛶𕿠𰓸􉿟󰛾􊀿󀟿􁀀𐔈𠽰񏴂􌀀𰈀􍾿􏰂𑀿𯘀𑀠񰏾𕁟񐛼𔾰򯿸𒾿󏴅𒿐񟴀𐁐𐇼𐾐񀃾􏿐𿯲􍀐񠄌􍁐𰓻𒀠𐇿􌿰񀋾𑿟򰀂𔿰𯼆𕀀𐀁􏂏򯬂𐿟󰀀𔂀𐔁𓀟󟼃􉀯󯴂􍁟򞸀𓀠𰯼𓀀𯯾𓀯󿿼􎀠𿷿􈾀񟰂𒁏􀔇𐀀𠋾𔿏򐗾􌿰𠇾𔿰𯸁𐿏򰗺𓀟󿿼𑾿𯸄𑿠񏸂𑀿󐈀𕀏󰃽𐀯󰇼􌀐𠓾𑿐񰠀𒀠🸁􋾰񏿽􍀐𐏧󶀲򯜎𔁡󀬙󺵮򡯋󊄾󿜁𞱀𼿦𻕐􎰢󱼰򥇅󻃳🗍􅺛񑿹󴄯󾨫𯀿󿸪🲾򞓨𐅯𠴁𕀏󀫲􋾏󏨁􁁟񰔁𜿯󏤎􉾟򟬀𦀰򠏺𑃯󐃻􇾠𿸗􉂿񯧺𖿟񀔀􌀟󯐀𗾟򰈃𘿘𼤐򑺺𢺃񲵕򗽄񑈍򿉢󷐦񈅐񹿡򮓛􏖘򠄋򮠞򞘡􀩇􍉿򁜿񇒁󬢾񑻾򏔸𨄽򏟾񏮁􌹾񀋿𘃀򠄋􍾏𭼁𝼑󯨎󱁟󁀚𑼠𭛠𔆟򐨂𤻀🌅󵅯🐒􃺡𑼎𪾰򏬎𹼾򐿱𙷏󞼃𔿠🰁𑀐𐏹𕿟󰇾𔿏񠄃𔀀񯸃𑀰𠏿𓀐🻿𐀠𐓽􍿰𰗾𔿠񀛼𐀀𯰅􋿐񏷽𑀯􀈄􌀟󠇿􌿿󯬄𐿐🰄􉼯󿼆𒂯󀇿𕀟󯼄􍿠𐀁𑀏󰃽𐿰𐋿􏀠򯨃􏀿􀃽􍁏刘𑀐𐗿𐾰򟷿􋾟񀀃𐿟򰣵󪀐󠤌𛻟󿴋􇿯򯻱𒂐𯰃􎂟󿋺𒂐񀏼𒂟𯻼𜽠󟓲𕿏򐔃𑿐񟴂􎀠񯯺𑿀񟿼𓾰𯻰􎀰𠄉􌀰𐗺􍀠🴃𐀏󰇽𓾿򏳿𒀠𯬂𕿰🼄􍁏򯠈􋿀𠀃𐼀񐨏󮸑󁇲𕉟񏈃𗁡񀌟󵄎󏼍􋂏󟌆󮁾𯛣𫿱🤌𖄿󍿝𞄎򁰗𩂿󿸐𓃰񐀇􌄿󿌃􅇎𰞁򏴿򎘋󸾻󑴓󸼍򼇜𺸯𭏄󼆰𮜍𩬾񂜣𙋿򂄌񠇧󨅧𘸞󽓿􏼍񽪷񉀂򰯰󾀯򏏼𒀟󠐃󿂟􀛸𕽟􏴆􌿏󰏲􎻯򿀁􏀿򐈇􏁰𐄄𑁐򠈁𚁠񮴀􍿰🧾𕿯􀈀𐾐𠧶𕀐𴖹򴫳𤔗𮫷􊴨󻧀𤛒󞀟𹠘󃧭򮱃򅬡򙾥򑚮􋧍𕂽󄴌񩀊𸗧󧲾󑓪𐶏񼭇𩎠󞉀𦃀𐈁􎽠𿌁𒀏󯸊𜀐󰴇􇁐󟻲𙿐𐗼􍁟󿜇𓀿󟣽􏿏񰄀􏀰🳼𜽠󀗼􍀟򏴆􌾯򐌂𗀏򀴕𖻰𐈁􍀀񀔍󾃱񐫮𛃠򮋻􇽯򮿶󿄀򿼄𓂯񿰋𧄮򞄊󰁾񝼧󷽐򯀉􃿠𱬂𙾟񏠔𐁀򰟿􅿯񟓿􇾿􁇹𣃠򾣷𑂏񀳹􄁠󯻳􇀠򐔄𛿯𠐙𚽏񠼅𛿍󡇤􇀾󿣲􌁯󐘀𞽏󿴃􋿰𰗾􏀠񐌁𐿟󐃸􊿐񰌀𓀯󟸄􈾿򰈉𓾀񐃽𐁟򿤂𒀟󟧻􎁏刟􏁀񠤂􌂿󰋺𖿀򏳿􊀀🰉𑀟򠛽𕽐𿃸􇂠🨂𐽀𰃷􆃠񟰍𛾀𐀆𐀯򯸆􌁿򠠆𞿰򿋼𖀯󰤅􊁠򿼂􏾿򯳷刟􀰉􄁟򰏹􈀟󮻷𔿟򠣽􍿟󏧼𑃐񠰇𓿠𰠂􎿿􀘆𚿰𠌇􇀿𿨈𐼐񰓸𒃀󰫺􋾿󿷺􎿐񟳱𙾠񿻸􏾿򿬃𗼰򀏹􅿰񐫻􈾯􀈁𘀀𠔆𤃿󰘁􍂏򿧭􊽰񟫹𖂰𠋼􌀏򟷻𙿿򯬀𒁯󟷻􋀀񏌂􆿰󀐁􅀱򀐂𑀀񰨀𒀏򿣶𔁀𿸋𓂀􏼁􃿰𾼂𐿐𿼃𕿏򏻼􍾏􏧿􎿿󠗺𐀀𯻼􍀯󠓺􊀰𐏴𑁟󿼁𔿰𠔄􌀠񯰅􎿀📻􄀿􀓾􎀟򠬁𑿠𠜃􋁯󯣽􊀰𠀁𐿠񐐂𔀀򏳻𕾠𰈅𐀐𐈃􎀰𰈃􍀟󠇸􌿀𠌀𓿏󰯽𙀰񰐂𔀐𐓻𐿰𐌄𓿰🜁􎀏򐔄𙾐񀸅􁀿󰳭􎁞󿣯𘻿󠀃􅿰񠄓󼻐񰃳𠿟򠯾􊇠򠔁􎽐񰏵􄀞󿨊􇀐򿷻𙁐񰟲􏀿􀏿𒀏󀌄𐿠𠘂􌁠񀛾𒿟󠈄􋿿󰀃𒿏􀄂𑿯󟰆􊀟󿼁􏿟󠀆􏀀𿤆𑿯󰇿􊀏􀓽􊀠򐗼􎁿𰈁𖀟􀈀􌀠𯻾𒀏󠗾𑁏􀔁􌾯󠀄􏿟򠌊􅾰𯫾𒿠𐏸􎀟􀏺􏀀񀋷𐾟󯼀􎁀𿰀􍿰🴂𓀠񏼂𑀯󰈁􏀰𿴁𐀐𯼂􎀠刂􍿠񿻿􏀏􏳿𑿐񏳽𔿐𰏿􎀏􏻽𔿠🳼􍿠𐏿𐿀𐇿􎿰刀𑿐󀋿𐀠𐃾􊁀񯻾􌀐򐓺􎁰𿳸􎀠𰋼𐀯񐀃􎿠񠄁𒿰🳽𕀯󟬄􎀐񠗿𔀐񏴂𖿟􀏿􏀰𰌀𗿯初􊁿󀄀􏀿󿼀𔀿󐛾􍁐刀􏿠𠌁􋾐򏸇􏀐񟸃𒽿󿫼𐀿󰋽𖿰𯻽𕁏󟟽𐀏󠐈􏀠𠋿𓿟󠀄􏀰𠌂􎁿󰏼𑿰𰋹𐿿󏿼􍀰񠐃𗀿󀛽𐿯򠔁􎿟󿻿􏀀򐈄𓁠򏴄𓀐񀧼𑿰𰐃𑿯􏸁𒁯󐓾𑾀񐔅􏀟󿿽􍿠🷸𐀏򠀇􍀐𐘅𕀀𠏽𕀐𠇿􏿯􀇿􍿰񀋼𒂯󀐃𑁰𐇿𑿠𰃿􏀐𐠃􏀯󯷽𒀐𐟿􎿿􀌄􌀟􏸂􍀟󟻿𑿿򿿻􍿟󰐂􍁏􀄄􎿰𐋾􆀿则􌀀񀃹􏁐𯸀􏁟񿨁􋀐񟿼􎿯󿼂𑀯󟳾􏿠𰀂𑁏򿷺𑀟󰳿𐁀񿿸𖿠𿧺𘀐𯳶􋀠񀐁𙁏񿳻𔂀񏷽􎁠񏸂􏾰𿼄􌿀񐄂𒀿󀈂􏿐򿸀𕀀𰈁􍿰񀇿􊀐🬁􍀯󯼁𐀟󿸀𐀀𠀂𔀐񀄀𐿟󿼂􏀐񿧿􏀐𐋾𒿀𿰀􍿯󯿽􍿰𠈁𒿿󯼇􏿠򏠀􏁯񯜀􋿏򿳾􃀿򯳻𒀯󿳹𖾠񯫺𑀐񀃺𜀠񿷸􎀟􏼇􍿿󀔔𕀐򿯼􌿠񿰅𖿯􏳻𐀰񏻻𒀐𠋺𕀟󿳹𔿿󯴀𒿯󯸃􎿿󯯾􍀐𰇾𑀟󯼃𐿰񀟿􎿐𐐆𓂰𠃶􎁰刂􌾿􀌃𗿰񟰀􎀠񰃹􌂀𯐃𗽠𐌁𗿐񿸃􎁯􀄁𓀐񐏻🂏򰀅􌀐🼀𒿠񐠃􋿠🣾𐿀񠓼􉀰𿼂𒿿󠔁𖀠𠏿𒿿򟴎􉀀񠈄𙁀𰌁􉿀񀌄􍁀񰐉𐀟󀋽􌁏󿨀𒀠򀇺􍿿󯷾𑀁򯤇􍾀󠨈𕃯񐀆𓿀񠃹􈁯􏳸𖂠񞬌􆄏򠯾𙂐󯸊🁐󯰅𔀐𑇰𡈠󿨊􂾀񐀁􏁰򏸈𓿠񟼃𐿯󠗶𕿯󰇼𕿟񟸁𕀀򀄅􏿯򠔅𕿠𠃾𑀿􀋹􏿯􀘀𒀀򀠁𑁐🸇􎾐𯻼􌿰񀋭󱄟􏿽𘿮򎜗󾾟󿤈󵿠񐀄𑼁𰼆𔃏򐈄𗿾򰠀𜾐񑈕􁆐򱬊􎃯􏔘𑼟񑛿􌿏󏐌􈁏𿻿􌼐󠄊􏼰񯜁𓅏򐛸􏄟𱋽󛼏󀤄𙾰󁏸􃃯刟𖿟񝯧𐂏񰗼􇿏󐯻𚀯🃭𕽏𠴏􃃿󿴅𖁏󰄁𕿐𿸅􎀏󰀂𐁟󀄄𐿟󰇹𔁀𐐀􌀀刀𑿯󰌃𒀐𠐁􎾿󰌁𑀰񏰄𑀰🸅􌀟􀐀􎾠񐀇􍿯󿿻𑿏򀗽𒾠🼃􎿰𯴅􉿠𿴁𒁠𿷿𓾠񏳾𓀀񀓽𑀐𰌂􆁐𐔂􏀿󐇻􏀠𰄃􏿰񠀂􌀯󐇿𑾿􀀇􋀀򀃾𒿟󐀃􍀠刃􏀀𯼁􏿠𰇾𑀯􏻾􎀀🼀𒀀𠐃􏿐𯷿𔁠𰇼𒀠񐄂􍿰񠈁􌁿򏸄􎿿􀄃𔾰񐌃𔿯󰌀𓾠򟴃𖾯󠀃􏿠𰄇􏀟􏧽𐀠񀈃𐿠𠄁􂿀򐈏𻆀򿬋𰃏􎿫􉿐񒀄􌀿񠈕􏀰𠸇􈃠򱛷𐄯񞷻􍺱󠄌𪃰񒬊󷽡􂫾񉅁󎇽𫁑񐛮󿃀򯯧󲁑񐔉􊂡񏟓􊿰򿏘𔆟󰓿󻿾򐈔𣺯󟃼󢃠󂜏𒂑󐃉􏌝񽰇󾾽񂫳𔾍󲗵󠾍󱫨􉂾񎯔𡾐󞧯𔃞󎸓𠼞򱛩𔾁𠏃𞾠񑄆􄀏񑓵󻼑󠇽􋻾񾰂􌻿񰼆󼽠񾤉󷆡󏷵𘀏򟨀􋀟񏰂􏀐񯧾𗀟񠋻􅾟󯴃𑀟򿻻􆀀𠃻𓾿󯀉𒁟󐇮𗀏񯜅􌀀񟯿􉿯󯿷􇀏󀄀􎿰🸃􍀠񐃻𑁏󿰀𐾠𰏾𓿀🬃􏀰񏸀𔁏􀈁𒿠𯻿􍀟󐜁􍁰񏰃𐿰𰜀􍀐񏼉􏾰𐌂𓀀𯼃𔿯􏼀􌀠𐌀𑿰񐀀𓿟󐃿𑀐𿸃𒿟󿸂𒿰𰄂􎿰𐃾𐿿󿴀𓿰𐃿𐀀𿿽𐿯󟼀𑿏󏬀𝿯󿳷􉂀򐄉􋀯򀠍𐾿󐘀𗿀񏰁𓀏􏸅𙀟󰟾𖽏񟷿𔽿󰓸𓂀񀛽􋁟󟷺􉾯񰘀󺄮𮿱𢹠𿜂𚃰򭸉𑻾񁋴󼽠򱋑𒃎񯫿􉾯򟰑󰀟񑇿𛽾򟯸􍽯󿰎󿻏󏗴󺂁🔁𣊿􀴧𝐒񿀔𛀱𑄗􀹯𯄎񀾰񀔍𤾯󑀚𗁐򠤌𾼀𯔎𝊟򐇳𼌠񣋶𼾏󟀜𪃤󱴞򻁤񟌓􇯯󏠁󒂞񒰍󨹏󰜋𫇀񏦣𱊑󠯷􍆿􏟬􇾏󀣮󚁯󑇐𑉲񿞙󭵐񰯧𢂿𤫻󾼁􁶠􄭞򯫤𗃀񾧦󼷰񡴌𗃿󎤙𙃑󀄆𰊯􏌂𨹑󿀦􉼐񮃲𣆎񐜀󺾂񰳸𚺡񾴃􅁰󁫾􊆞򰣾􄃯򯳻􋿠𿧺𕿰򏿵𐁏󰄂􎁿𾴅𖿏󀋶𓾰򐓸􎀯򟤄􋾏򯠁𖸯󿸁􈀠󰠀𐿐񐃺𑁟򿣿𔿰𿼁𒁀񀋽􍾰񰇿􏿠񯬁𔀀刊􏀰𰣿􏀟󰗽􏀀𰄀𖿿󠋻𓁀񀄁􎁀񀈂𘀏󰀁􍁰񏬁𑿠𿼂􍀯􏼀𐀀𐋿𑿰𿰂􏿰🷽𑿠𿸀𒀠𯳿􍀐𿼂􍀟󰀀􎀀🳿𑀐񀀁𑀏󿼄􏿐𯿺􍾯􏻿􅾰񟧽𑽏񟴍𒀟󰗺𚿯󿧽𚃏􏬀􅃠󿸂𐀯񟰎𠀀𯷿􉿰񯟾􍾯󏜃𘾟󯣿𘼯򿋹􈁿򠧣𝽑𿬋𛀐񠌌𑂏󀟺􎄮󿀍𩀠󏻮􌺠􍼄𓄯񰈆𔺯󿫺􇃠񎷹􌁮񀴉𝁿𐣾􆿑󱤓𰇯󓐣􍃰򏘟𩿟𯸉󲉃񠜗𤀐𐄍􇆏񿤍𢃣񿬍𜺭𿷳󻷓񣐏𿂲򐰅􏂲𯄟񄀩񑄬𑄃𾟠􍐞񸸣𫆂󰌇𢽏󡋢򨫎𞂼𰱑򅻾󡃏񐐧󈻌󁇨􏽜󠬞񤫿󭟾𮨾󿐄񖹡𥛵𵅿󭛋􁁱󐔀󻼏񾫸𣿭󐛬󲄰􁌛𠅯󡟦􅃠񎨌𑇿򾸀􀽡񢏥𬇏􏜩𠿀󏔘󨀿􀔋𫽐󰿮􆿟񰳾􎽿򟬃𝾀򀤀􎽟󰈁𗿰񿷸􁽿򿳿𒁀𐔅􍽐񀃸􏀯򰈀𕀰𞫹𔀏򟯮𔿿񠌇􍂏󀜉􌀏􏴁𓀠񐄄𗿿󰀁􏀯􏸅𒀠񐄃􊿰𠏿𔿿󐈃𘾐񏼂刟󯷻𔿐񀔂𒾿󀀃𓁀񯷿𕀯󰛿􊁐🸁􏿰𐄀􏀏󠃿𑿠𰀁􍀏󠀃𑿏􀀂􎀟􀏿􌿯󰄀􏁐𠃾􏿯􀃾􏿟󿼀􏁀🸀𐀠𿼁􏾿󯧼􋾏񏳿􇽠🷵􌃐𠏾𔽠򐓾􎿰󟸀𓿐𠘈􎀯􏫽𗁠񟧿􇾏򟫾𜿯󟯽􊾠򏨀􃾀🋺􋿠𠻷􏷯򯏹􇁏􀔈𓄞󰯵𐾑𰋻󾀁𾌑𛾰𾠐󰁰𐓷𦀠🈈􃽠򿜊􁀯򠳦𐾿󐓣􆾿󯰊񘀿󤗜񥂀񽇿􉆲񱣐􀃟񡧭𚆔𳗶𢸞𣃷񌆏𮔬􋻐𰣼􉳁󟯿񪀡򤄍𨻯󴰷􍖄򀆺󭔏򃰞𧐫󔈑𒐳򨷦񑏋򏻄𽹑𯖞􋺈𬄌󰃄񝼌􆒝򞆁􀞯򚟹􆋯𠒁󥟵𝿵𥳠򓧪򑷝󰤠󮠐𮏵􅹎񯇚󹼟񿟦󹀿􀳽𥅝󠸐􊹟􁓽󽿯󒗲𐿰񿛷𜹿󡟦󺃐򯌆𗄟򿳼𗾐􀗲𓼂񠯼𓁰񏣹𖿐𠠏𛃏􀠁􉁐𠻽𓃯񰓻𓁰򟼇􅾿󠔄𙀯򀳻􌿰񠋻􆾰񠛼􂅟󀓻􄾠񿸈􆁠򯨍􌾿􀄀𓂀񏯻𑀟򿣼􎿟󠈀􌀿󟴄𔁀񟫿􏁀󏸀𓀿󿨁􎀠🸆􏁀🯺􎿰𐄅􎿰𠈂𝁀𐃾𒀠𐃾𐀏􀀁𐿯󿸂𐀟󠌀𐀯􏼁𐀀񟼁𓿿􏼁𒀯􀛾􎀯􏸀𑀏󀄂𑀟􀐁𑀐𐇿􍀟󟫾􊾀𠋸𐿰𯷿􄹰򠗶􏿀񯘚𤺯񯸉𤿠𐫰𠃀򠘁􏻐񰰑𓂰𿿷𚾯򟸀􆾐򠼌􈀠򯴀􇀏򮻴𕺱򎏶󸃞󱋸􊁑񭿠􈽾󟷸󷽏񰤖󵂠󎠂󶿎򯿸𖼏􏳿􉀀𞟸􃼏􏇻𑺠󐘌𖼑𯻴􀁏󠈂𔀀򠀓􋾠𰬑𒾞񮰏􇂟򎛿􏀱񏧷􅆠󰋿𒄀󰇹􂿎򯣴𓻠񑄁􋄟󏻿𕽎򰬂𘂏􀬢􏿰񠓻𐽀񟬁􎿟󀌉𒿐𠌁𐿏򏻺𒁀񏿹𒿠񠏶􍀯􏧾🀟󯟲􂀠񿫮􎿿򠗼􇿿󐐅𜀐𯓾􋃐񰣵🾀񟓽􊂡򠋿𝿰𐄏􄀀󟴆􍽰򠸈𠀿񟴇𒻑򠐅􊽰񰐄𕁡򯜅𔾀񟳲􊻰🬍􈀠򐋿􍀀𠀁𑿿􀀁𐀐𠌆𓿠𠇽􌀏􀀀𑿿􀄁𓿐𠃾𐀠𠔀𓀏򰋿𑁿󠌃􏀠𐀀􎀐𐏼𓀀𰃽𒀐𐗼𐿰𿸀􎀐𐜄􏀀刉􎿿􀈂𐿠񠈆􍀠𿼁𑁰񠌄𑿐񟼅𙿀𠐀𑿰𠐃􎿀񿤅𓀟􀀃􏀠𠀀􏀐񀄃𑁐🤀𒀐𿿽􏀀𠘀𑿯󠀃􏀐𯻿𒂀񀀁𑀏󿼂􊿠𠀂􍀏򰇾􏁟􀃾𒁀𰇹𐁀񟫾𑀯󰄀􏀿󠌀􏁏򿴁𒾿򿸊􊿠񐃾􊀀񏳾􈿟󀇾􋿯󰀁𔀠񐇽𓿰򏻾􊁟􏬀𒾿􀃿𖁯󟨅𘀿󯿼􎾐򠘁𘿯󰌄􄿟󰘃𒀿刕𔀏󏈅􇿐򠄅𕁿􀓾𓀠𯬇𙾰򀏹𑾰򏫶𐼏󟐄𝄿󯬃𠂀򟗷󹀰􀓱􍿟򿌉􈺿󠄌𓀿󁏹𒽞𾳳󿀎򰀂𗾰򯤂􎿀򾴀𞀐󢇽𛇐𿻿𒀰🻿𕿐𠃿𓿰񏿸𑀠𐄁􎿿􀘄􍿀𰀃􏀐𠄀𐿀񀃿𐀏󿼁𑀀𠀂𑀟󯤅𑾿􀈁𗁰򐌒𝀁񠈆𜿠򀴊𕀯𠘅𦃐󎣹􏂿󡘈󾾱򰳾𛃀󠰏𤂟𰧴𨀠񀋮󹁿󰟳𔁠𾴅𘈿򰼃𙀐񐌃􈂯򰃺𕾯󐫺𕃟򰇾􏿯󀏼𓽏􀓮𙿠񟠂𒂠񐤈𗁟🔉𒾰𠫾𖾐񿬆􅾀󟷷𜿏𿸈𦀎󯻰􋀀󰋹𕀁󰌏􇽿􏈆𘹐𯳷𜅠𼠑𙁯󯿺𕀠񀳢􏽯𿟭𒾰񯬃􌀯򁨍𑹁🠱󹃱𯸓𠽏󟨈􁇿󠫻𷅐񐣲􁿁񐻾🿀񠬇𡃍󑔱𤽐󁜁𕿱𮟨􌼲𯬀🹾󡄁􍼯򐇽󦂐򂫠𱃡񏟦􊿀󬜓𘿰񠧹󦆱󭻥󹶱🉆𑀟򐄄󱶠𑔧􂽮󠯩򚅤򿔗󵇏񟜇򙌒򟗻𩅲􁗾􂆮򩄜􂾏򌘮􆺲򞔥􎌏𮔓􋿐񟔠􅵿񎣯󺼳򚗑󽃟򠀁񃈰󎗑򹃛򯟮𣏡󤓮𩽝􂿥𜳋򑛧𯱡𠈷𤅠󱠍𛍎馧𛂱򞨊𑸍񱛮􊽎򟫾𞃎󯀂􏽡𲗯🅐􎐆􈿠򮻺𞾏𐟫􉻀󟜕󰀱򿰉󕉃򀗾􎀠񟔆􆀟񀌃􎽟􀓾􎾀򐌅􏽟񐄄𐿟򿻹􍃀򏛸𑀿𐈌𓀏􏃾𑾯𿋽𐿀𯟷𝻟򠫼𙀠𐋼𡁠񯴍𐀏񰇾𕃐񠔂􈁰򀇾𓿯󠟵􇀀󠄈𕀏󟰄􉂠󀜄􍃯󠔄􌂿񿼅􎀿󏧷􂿰򀔃𓾀𰃽𐀟􏼀􎿯􀀀𑀐񀌂􎀏󿷼􎿰𐃾􍿰𠄂􎀏􏸀􏿰𠈂𒾠𰇾𔿰𠈀𑿯􀐀𐀯󿰁𐀠🨁𑀀񟯾􏀏󰏻𐁀񐈀𐿠🻽􏀀𿻼𐀠񐛿𑀟󰇽𗀠񀔃􌀰𐄇𒿰񀈁􋀀򟼂𐀿􀀀𒿰𰋾𓿰񏸀𑀰𠈂𓿯򀄁𓀠🴀𒿠𰀁􍿐𐋿𑀐𯴁𓁏􀔃刟󯿸􍀐𠃾𑿟󠀀𑀀🴃𑀐񏯾􏀿󯴁𐾐🸃􏿠🼀𐿠𠃿􏿟󠋾􎀠𠃽􍿿􀇺𒾀񏻼𑀰𠐃𐿠𯷿􏁠𯸀𐀟􀈂􉀟󰃿𕿏󯬊𐿠𠟻􊀏􏰃𓀟󏻽𒿐񀔄𑀟󰈃􌿿𰃽𐁠񏸂𘀐𯼀􏀟񰄂𗀏󏼄􉁏󰈇􊀿􀤉𔿏󀠏𔃿󐇰􌄟򏇸􇿟񐛶󽁿򠀎𝽰󏐊􉷾򯿴𔸰񯿺𗾟򐀄􌀟🐉𙃟󡓿𣁟󰈁𓀟󿸀􌀐𿴄􏀿󟠁𒀐𿼀𒀀𰀀􎿰𠌂􍀠𐀀􍀐𯸄􎿿󿸂𑿰𐌁𑿟󠋿􌀀򀌁𗃯󰴋􎇿򏴄𐀱𿬀𕺟򰰛𖂎󯜂𜾡𿫯􇅐󠈆𚃐󀀝𙀰񿠟𜿿񟋳􊾰򾫻𕃮򠋾𨾐󿜆􊂀񯳽𝻟򯠂􍼰񯘅𣿠𯯻􎀐񏼅􇿀򏠈􋄟󰌂𙁐񁌂𖽯򀟿􋀐󿰋􌁯񰛺􂁎󏜄􋼰򑐜𖾯򀫾􌾀󏐎𙃿􁄅􊀾􀼉󩁯󏤊𯿜񠐅𥅟򟄆𞿰󽏿𒻐🳺󿄏񰟹𝽐󰜆󾽿𐃼𑄰𡔍􈼰򠿚𘂀􀐳𙀑򏫰􉆰򯿼󹁠󰜒𘶠𲸬𖁀󟬒􈉮具􇉰򾻹󸻰񿨇󳺞􁳕􇽢𾴧𭋀񽣽𐅾񡧧􂄠򾧄𑈾􏓫󛽀􁫾􆁟򞿘󴼐񒜄􋻱򰂁𹕯򢛟𪀠󟚎񎂞񏜓𼎀󐼆𖰬􀷵󱁠񒟡󦉍󳓮𘹝󤐅􈽲񾴖􁷯򠸄󰇪򎜁󰺠𑀍🾞򝶊󸵿􁘊𮇰𠓸󥽏򯈒󱫡󝰢󝅰𰠌𛊢𠏷𯾿𯸓𒎮󿿼󪽁񁘑𑈟񟔉𘻮󀈣𳄐󠔎𧅀󯿰􂃎􏀐􂁠񟐺􍁰񠓤󰷐򰂲𧊁𿸂𖁯󏻺􊼟򰗺􉿐񏻽𒁠𰐁􄾠𠈁􍿰񏤂𘿿󟘄𑽐𠬅𐾿𰈂􌾏򏨃􌀿󯰉󹿠򟋻𓿿󠄒𖁟󐧼𕾰񯸇𙂐񰈋𐂰𿤆􍽰򏳼🃰񀟿𑿯􏷵𝂀󐀇𗾰񠃺𔼀󐛽𔿯󏫩􈃀𐀀𖀐𿼂𐿿󯻿􏀟􀀀𑀰򀣽𑀏󯷾􏀏􏸀𐀠𰏾𑀏󯼁𑀠𐏿􍀰𠄆𐀰񐀁􎀀񏻿􍀏󀋾𐀯󰌂􎀿򯿽𒿀񟻿𓁠񰀁𐿠刃𐀏󿼀𓁀񿰁𑀏􀄆𒀠񐋽𕀀񀠅𑁐𠇼𐀯󰃼𓾠񠄀􏀠𿼄𑀐𐀁𒿰𐌄􎾠𐈁𐿿󠀁􏀰𰋻􍀐񟸁𐀏󀌅𔀐𰏿􍿏󿛽𑀀𯼁􎿏􏼅𑀀𐌁𓀿󯳿𓿟򰌀􊀿󯼂𐀀𠀃𐀠𿿽􋀐刅𒀀𿻽􎀟􏴀􈀯󿸁𒀐򀌃􎀀𠃺𘀏󰌁𒀀񀋹𐿠𯸈􍾠𐠀􍿠🻹𒀟󐔀𔀏󿰀􍀀񐌂􎿰𰏻𒻯􏯼𖿰𰌇𐂐𯿽𑽿􏬁𑁐𠇽𑀐񰳿𖾐󐘂􉀐񡘅𚽐򿷺𣽿򠜀􈼰🇯𛁀񁔃􎃏񰤍󵺿󯛿󱁏󀌊𘀠򀐄􌼏򰀆𩽀񯰐𖀀񀌄𑿿󠋼𒀀𐗾𑿿򟼃𐀠🼀𐀿􀀀𑀐񏿽𒀟􀋻𑀯󰌀􏿯􀐁􎀐񐈀􍿀񿿻􌀐𰐌𖁡𰛾𫾠𐰂𖅰𐀍󸾠𢈑𕿟񏬉𓄏򏯻𯄰򀘌𞂀􂓿􈂯󁨎𐾟𞸃􏃎򠄆𧵱𰔄𓆏񐘃𡂠🠋󾾏𠻷􋃿򿴟𞿏󀇾𖃯󐟸􋄿򐴀𞺠񏼏􎆐񐄈􅽠򠓺𗄠𡈀𔀠򯏸𦹰𑇻􄃐򂐍􌾯󮧰𛀿򠔜񀼡򠌖􇀁򐃣𘾏󠼝𜶠򱈑𓼟񟸅𱂬񏴇󴀟򏏰𞻠񰌆􋁟򠋣𙼏򯜍𛾒򒜀􃽰򭬕𔇟򴔠􏄿򑋧񁈿򱻴𑃀󀴗󯄃󲫯𓄟􁈢𲵮󡟭𫂾󰳪󷆀󠗵󽻰񬈆􂄾󃜡𴽏򁋶𚵑𿳼𻁽򜌂𐼐򎛴𪃥🏬􍹯򎃉􍻑󎌐􇅑𛤩񕀒󍤘𢾀񺌣𸽾򲀧񔈞􀰄󚴐񟳴𐂲񮟗𘵂񝰹󷻱򐛯𣄯󏫨󬃁򡃫𩨯🄂󽄰󁬐􏻮𘔂󐽁󒔙𰄱򣃫􄁀𱯍󆃽񃾁􎵟􁔀𞼁󟐠􃀿򞈄𬼑򿟇󦁎󌃺󺂢񽤎𘲒𐼹𤂍񠠂􄽑򿣳󽻠𻸦󴼟𩿺􆀒񞏳񆈐񬟹𲳿񿸍𔻯򿰄􋀰󯣺􌁯򿳷𕀰񟸆􌁀񿫵𖾟󏠎􉿟񿯿􊁠󀷳𓽯񰃼􆽠𐛶𙁏򟻲􈂟򯟿􋿏󡗿􊾐𰄀𑀟򐤃𜁐񐃾𒺯񠔂􉀀򟄃𗂰𠀃􈼏񏘃𓁠񟤅􀼐񿴁􅂠򯐌𝽟򯏻𙾰񀃼􎀠𠀀􍿟󯻿𐿠𐄂𓀠񏴁􌿀𐀀𐀏󐄀𒀐𿳿􍿯󠏽𐀐𠏹􍀟􀌁𓁟󰌀􎀯󏳿𓿀񟻾𑿰𿿼𒾠🸁􌀏󰌃𓀯󰃽􍀟初𒿐𐀃𑁟󐃿􍿠𠐂𑀐𯯿𐿰񠀂𕀀𿻿𖿟󿸇􍀐𐃿𔀏󰄀𒀐𠓿𐀀𰈂􊿰𯸁𒀀𐀀𐀠𠃼𑀯刜􏿐𠐅􎀰🳿刟󀄃􎁀񏿼𐿟󰃽𑿐𿼂𓿀𰀂𐿏􀋺𔿠𯸁􍀟􀈁𑀏刞𐁏􀄁𔀟󯷿𑿏󀓸𑿯󰈁𐁐𠏿𑿯󯰆􎿯󰌂􍿰񏬂􎁟󰛼􍀐󏻾𑁯򏷾𑿐񐋽􌿿󀏽𓀐𰐀􍀐񏴀󾿏󰄄􏀀𰀁􍿰𐀁􄿯򯨉𕾰񯠂􇿰򯜅􆁠󀃹􆁠􀀏􇁏󯜋􄽠񏏾􀁯󞌍􎂁񰇹𛼀𐟫󿾟񐃫􌿰𐇼􇀐񯸂􆾿󰐖𖂠񀈄􏀿􀐀􍿀񏬁􏿠񟼂𐾀𐈀𑿐񀏿𓿰𠄃𒀯󯰁𐿠🰀𑿐񯻾􍿠𰋼𑀐𰏽􉂏􏯽􍀟􀌈􎁐󯌘􍂰刑𝾰𰫤􃾱󐠆󶿠󐌁𠹯񯘡𜾯򰨋𓿒󠨅𓽁󟬇􁸾񿋻􎹏򀬝󲂏񱧺𮼰𐀊𒀠򐬃􋃿󿿰􏂁񀗾􈿮󯸀􃻏󰐅𖾰𐐔𜀐𐘆𗅰񿿻󿾯򟳾􅼟󏠄𐾟򿣿􍄠񟬇􍁑򰇹𚻟󟐎􎂠򀰟􉁠򏏱􈉿򾌔𒾠񱠇󢂲񡇹􆽀򠌋𫵟񟏰􋀰🳤𑀏򐯶􌾠󫸅󽅾򀜃󼅡񿃺􄀍󱤋𛿣񁘊𸸮󍔠𨻏򟠅􎅢𐛢𘕓𯟽𜿠񏼷󧽀􎨌􅽰񌿛􌾿􎷗󹅘򟜁𵵔񡨜𜼰􀻹󢂒񟜏􏅿񏓥􋈭񐌺𞉂􀈅󎵁񮷗𻻼𠋿𩿝񎅊󿀰򓀃𫾈򢘧𢀃󢝈􅃠🆹󈀏󾯿𒀎򯼊𷁑𠈍󁼒𿗖󻁯𫗺𨼯𽼧󠩬𭾹󴐿󍣚󺧘􂼜􎾢򍤖􂽿𼣛𚼢𿛹򁂿򍔵󽻰");
static const Tensor<64,32> layer1(U"󬵓󛺁𚃃󠊩񧏜񆼤񎊨񓤽򬍎𳰇𓥃󩘾𢏡𑇽񌹦񢢾𢧳󳹎𴏋󿧯𻏫񤵃񍮰󓴼򲭺𻷻򩀻󾯂񓯑񲨎󍙴񲒾񚃱񻸱󪹋򢘓򹏨󻭵񎞎񦸾񫄁򻵋𧉳󱹍񈏄𿰙񍳮񐖾񋷿󛶇򷖳󮺦𛎻𦯛񊀯񀌻򣚟󓫱𿁓󁄊􆎫򷘏񋈼򿌺󥕡𓭻񬿓򰯊𝎲󙸜񋓋􀠻󊃌󳪵𘆃󉜉𳎾󌕄񋡲𝘺𼘀󓮚򩆃󇷒𘎸􉨃񋜦𾬺򋹒񣬭􄾳򼞸𹎲񲈐񋮷񿔺𽤝򳨰𑸣򱄗󊎦򦧶񊌥󽓴󰸸𮟅𩔡򘤖𡽲񎎲𔲓𽣋􎴀󑋐𿟃񄀯𮉴򰄮𧵞󿏽𧰝𜈃𷍫𣛴􎒴򬳹񩗢󋧻􀉮񒹂򦃳𥯤󲽡𵇭򳵦󾒵𧆃󡇃񍴴󾑉􉠟򵩞񥇬򡥫𷔲󾠬𑬢󰄐򨻼񻣏򃽑󯵿𡄜񺀔􍟳𬿳񲎋𫦿𕄃򂌔󬈛󌻣𣕡􏗑򵄂󠴜𶀍𻛬𛄾򢳵󒰱𽵣󚈳򽋶񊁀𐔣􉺳򃛬󹒣󢥀𻐏󽏷󍈽󥐜󬈘𡳵𞈤񼈇􌆮񲆒󅛙󌸬􄟰񿄼𮿱򃋧򁅟񒌈𾇫󙿈񃮞񑸍􊭝󐸴񊐐񀓻񅖠򼭍󂸌󩷂􈺬򺫸󏫐򡄋𻎒𯔮񏆅򂧢񢰓񜨀󯹍󄨹𜇽򭼺𾅐𼸖𛱀󥇨񑁿󒸉񡋫󟃅񭷽򯕄󲺬󞁕󱾬򝤂􃴋𽌺𰆑񓰨􉂂𫪪🚐򁟒𔶾󄴧񓷁򓐮𣰯󔀎𯓤􁀭􅁵𹘷𧁂𒭚񰀱򬯖󋌝󱯓󺉳𮈝󨂑񯼔𝄳񃫧􉍩󏨕𼕏􅐨󩅞󠵧񌱙򹔾񁬖񱰤𵏟񐻵󹇊񍳴𴀑󒀓𔿱􁩰𜑱􎜒񗮁񒊡𮋡򦛺𯰵񫝅񔏑򎗣􎰪򘩄󶿧𪰜𞐕𒩼󚣳񎻉񅆠񯲫􈏓򏇙󫓀􃜳򏆡󫈊񗔛󟗽񽰊򍟔𮐒󎩠񓌴񎰧󻽰򇍣𶾆򏀷󕿣󑙃񃀯󣠏󾷰𦫀󩋤𣶨񁄾񔋡󧳰𤣜񱮂򮻶󲮼󐲷󠁭𞸡🈑𕪵􎮝􅄃􂅏񄥅󷄉񾓐𬽵𑾷󧻛򙙆򳏦򞔉󿔭󿾾𙾍󔤔񉆽򣈫󞫎񔴐򹬜򏃯󒵪𔍵𚂮󓓣󤯽󢴹𤒛𶇦􏠕󁄢󧑒𰠜􎻼𔇏𤼋𑃉􎻀򳤼񑹅󞠱񂋵󂒍򵫥򐞻򑠒𹌹𗾃󶐹𺆁򔮙𧲝𭓲񄌏𒅵񌔐񑠂𳳐󝱝󚪲񙗖񊇏􏴥񛶞򒶁􀘳𱬏𶖴󬻊򑁢󹋔򼄱򚿧򑏷𰄳󷐃􊷼𤏚󮰆𫸢񐋺򻉚𞎒󧭻󃮍󚇁󂙾󿃔񎝄󽵳𳨟􍠛󌔆𙿎𼽚󢒿󥫽􄟰򈄩񚯢𾳱𛏄񳨎󢉬󌮴𽲨񿜉𪶊򫸲񚅜򒳥𯻐𯈩𨊟𲀞𢃐𯄼񖙒񃅔񌇍󜐦𛼟򜇼󢽻𵓟񳇁񐬺􋔽񫷏𰑳񅱿𠑨񾛠񞋅𮬉󵉐򭥃󄽥󿃧񃊱𼹕񀁑􂕗񌸢򅅲񕶚󅠇𝫩񛤈򑈞􀰳񎿭𐔔󹩽􌷞񗜢󆧵񕵠񾫈󲘃򭄀𢈯򂦫񠜒񑼭🖐􍡞񫒟󂰇񢊝񣓨򲈭𞰗􉌮􂿸񆊟񞡈𡇯򟏚󸔀񯎇󭿀񿤟󤬰񭋍𻅿򃇘󟂀򎣜󆿑򕻿󧿖𥅤𔈬򥄳𬽔󗿐󽵘􂨧𺹀󾮮𬫂󟳵󻊦򫣭󵍝𝳻𬇔򓧨󊭐𞳺𷰿񻩓󘭄񓭋󽻪󿵍󝁬󓐘񁼏򄋺󗹨󣧥󯧂񛋰󹫀􋔱񩇵𢄞󔑩񭥢𱰺󂋜𿴮𯴎񞏱󋇖𒎐񼧖𝀥🗧𨿽򲲥𽒽򢜷𪑉򡼟𕒙󘅿񶲈񺀉𵯫𚿘𳌏𢨚򿵌񾴡񕍾񂨬񆥳򠰘𴾿򚼣񅕓񿇣𴄽󎐤􁋤򡜖𖱝􂤕󅇥𐰴򝒿򣜝𒏏󱀆𰷞􁁁񁿌𝔷𑮏󌼸󗈃󀳅󣋡󃐄𼈌󂇾󅙭𻔙󂀪􏠄󶋾򇼀󝨰󐨣􄼍񭪛􈊀󂎷𨇀򓵇􁦖𳱛󷄭򓫉󸔎󩀡𽔳򡸨𔲤򓳚񮆻􀲈󡿉򋉈𰏒𯰸𓈲񾛽󳃓󥇶𱃓򎒽򫊱񮯕򲔊򋯋񈍆𾓹񈆰򭶤󾏑𓵘񨋍󤣷󋺉󔀎󶬛󡂬򴽼򠡿𲑻󳀹𧍎󫪄񦑑򖷙򅹻󳗥򾽭󡻖󸹐񿎔򂍣򑎽𗟻󰕪󯂏򐤤񀍥򥪋𐄣򿊝򬴈𮒡󭵳󔱨󴲐󆟹󥊀񰫲󕏚𯉉󙪑񎘁򞁚򡶋𶴎񭄥𹇞򖸒󚚕񽒚𾊲򴉅𖹡򠸉𯊀񉢳󦊋򯜱󍘒𔋺𒶄򮔝𿵣󏍳򏾲󁤬򁀮򓙃󫲾񱛎𮌄񑕎𻳏󳵆񬒊󭒡񟄥򼛬񐀰󠂶󗺢񝓈򩆼򁓌󲅝󟐬񖆀􃧗񋉠񟖸􇫪򝻋򧿙񑷪󋊠񞘬󷳧􏷮􇓱񀎁𒑻󼧾񳉮󐄿񘒧􃈈𧶒򠈑򾬎󫓓񙮐񅅩󧏋񯳓𬇋󡗇󧹃򠀫􍲗􉫰𯹘򁃁򪔠󻟦󴐭󃠪󶂥􋿹𫎮󐈼񥔯󞓫󸂱𐍞󸍾𮉵󄇘򜰽􃙵򮠮󡁏𯬥􉇰񍄂𑲾𰌥𭉿򡓢􍿄񁛻𡜚󰬸񂽎󪘋򮁁𱺼𧄟𯫈񕈍񠰥󣄳􏶲󚸼󂵘򍷠𯗞񌄲񁟺󿷟򒗯󑂠򿯨𰀡񎨶𧉽󸇜񾣹򎤋􉿡🵄𐹟󿤂𠭭􎸃🷲𳬏󸓰󵂽󵾣򌽂񖂑󍃬󒇊񈠧󥄡󝹂𸆡󤴲󭱬􀌖򉟿񽴘񚈀󫿝󻼰󞠊󿍛󎘨𬷍􀘥􆁐򋮦𡳧􁄼󋀟𥐅𿊭񶜬󜻎򟐑󥭼򅯬𒅱򢲱󼸟򑺩󸡲򛨸𳉠򼔯𮅠򡜋񬫮򾛁𖾎򭵞󧂾􏏷𥚡񓈛񰈑򛀀");
static const Tensor<32,16> layer2(U"򎼁𓷑󠧋󬴪򅯗𔼄񌄵񩰻򎸗񃲮𣨓󚽻򬯑񎟢񌲙񸈺񸥂󃻈𺜻󳡗񔯤񽠕󎢥􀬽󡾕𫺘򵈳󄭄𧎱󴡄񋋲󀴻񩞰񳬽𠄃󆊷𵎻𨚆񋳛񲰻󳳱񃮷𰏃󇻲𪎰񁄀񋟆𠸻񤳗󳯖񬇃󂸹􏻱󯄄񅉲𣯁𛂂🕊󢹏􊕗󪉟򌄿􍂐񌤣󨅓𮺸󽣐򃃆󜵸񉜁󶹱𰛪󸼈򂈳񔌔󳐈򺚡񯜒􌬙􎔽񏹟񵘓𾳐򽔞𚂱􁶁􄹠򏊙󦹛򣟽𻉂􍿂𗉢򭿵󋏼󬰕𣚐󐶹𕾲󄟭󠾠򲌎𾘯󿯜􁽚󍼕𩷠󁬗𢻯𒌗񆍝򿔈򲠝񲛚򷿳񼣚󲫁𡼄𲀂񯌀򪦞񼪷򑼬򱠪񴵏񰆜􏱋򐧬񧏁򃿎𙿐󎝄󹉑𑜛񊵡𯐵刟񾩜񏀣󃕠𒤔򣓺󪓬𾛛𮅟􀫖􃅣񘚋󸭁񧿙󻽻񯋈򑠞񘋖򼠘𠤖񹼛񜘇󨤭󏾁􌒢򃐊󩄻񝫷𣇕󅉿񉠜򜖪񨑆𨿅򼆩񩻉󹱞􇐃񩄑򱬡󵄑􇓠򂀣󄠰񀘍𽛺𱀜򢑙񺆀󯬰𒆎񏧙񨸽󫏳󑼁򎵙󲂠𽧾󖁃𧽟𧡭󫴔󚃥򟄋󍂼󒸻􇃍𡤦󦶀񠌏􅏊󯳒𔃠򸇉󃪬񑤗𘿸𯃯򬼐𷼪򧣽􀛶𭈑򄮑𬠙󚢠𣻞󞨧𧿕򎓴򨵰񀽊񬞓󾛞󟍝񒹒􁆎󔔾𹅉􋏩󝁜򞛊󮔓򲠺𩲎󁍜񥓑񝻒󮴟񞟁񂱬򩟾񆄀򬫕򥴼򏋷󍁿􌼊󏺬􎛜");


struct Phase629{
    float w[16],control,attack,finish;
    explicit Phase629(const float*x){
        static constexpr float coeff[3][16]={{1.24f,.22f,.13f,.106f,-.15f,-.095f,-.125f,.06f,.175f,.12f,.11f,.043f,.083f,.066f,-.086f,.008f},{1.24f,.43f,.15f,.129f,-.115f,-.17f,-.105f,.038f,.087f,.078f,.063f,.151f,.102f,.046f,-.05f,.031f},{1.24f,.68f,.085f,.055f,-.044f,-.26f,-.029f,.012f,.018f,.014f,.009f,.188f,.042f,.009f,-.008f,.087f}};
        auto smooth=[](float v){v=std::clamp(v,0.f,1.f);return v*v*(3.f-2.f*v);};
        float remain=x[80]*60.f;
        float low=std::hypot(std::max(0.f,6000.f-3000.f*x[82]),std::max(0.f,std::abs(x[83])*2800.f-995.f))/720.f;
        auto d=[&](int i){return std::hypot(x[i]*3500.f,x[i+1]*2500.f);};
        float press=smooth((2550.f-std::min(d(111),d(118)))/1710.f);
        bool behind=x[81]<-.5f;
        float spare=remain-low-5.f-7.f*press-4.f*behind;
        float urge=1.f-smooth((spare-10.f)/64.f);
        finish=1.f-smooth((spare+2.f)/23.f);attack=urge*(1.f-finish);control=(1.f-urge)*(1.f-finish);
        
        for(int i=0;i<16;++i)w[i]=control*coeff[0][i]+attack*coeff[1][i]+finish*coeff[2][i];
        if(behind)w[5]-=.04f+.07f*finish;
    }
    float value(const float*z)const{
        float v=0;for(int j=0;j<16;j++)v+=w[j]*prob(z[j]);
        return v;
    }
};

namespace cost660{
static const Tensor<320,16> layer0(U"󦄐򌆰񺹌𔲧𯰂󄐓󑣜򱣁𠘙񳿺􌨼𘐒𺰃󠯢󐽤񩦿󜌽񃿖𳢜🲾󨰇󾶲󐐎򅕀󘏞򛾍󃗣󐱒򃏌𯔣񌓺񋐼􁙕񳰉򑠣󓌃򺏁񖙥񌰥򨰼򣟡󣱺񖨣󞬑򅏌􇍎񌰩񑸼񆴥񳱗񎛓󟱛𓊽𰟝󠎚񑰮𡥭񢿸𐾐򐜆𖾐񏜅􎿿򠤆􊀿󞻲󳀏󟏱􀺎񾗴󷂜򾟹񐂑򯆢񲁮񐸱𫻁󞟫𛍎󐳿󿻾򿯴𿾱􆏳𺿐􏇮󩀐􏐕󩷟򞋝󴶡񏼞𦊞򢬁𙍎񡀝􎁝򿠃􆾿񿜅𡿐򟔃𦽀𐇾𐁰𿣨𑀟񠴆𐀠󐔗𘁀𱈃􉀀񮰀𝅰𞐈󎶼󐜍񉃜󠋳􍁜𲛲󴺰򰬅𢃮󰧹􊄐𐋼𮆰󐔎𘁟󾔣𒊰򲴏𜶮𯘑𜍠񳯝🀭񐨖􁻞񝗺𠁁񀔗󗓰񎰙𼃐򢄛𑂀򠜋𑾒󐰊𢐭񱃽𛵾派􄁐񁗳􎃠񎯲􇾏򞴇󾽏􏷲􎿯𯫳𙽰񰳽􄺟򿰈􎀞򐿱􄼱򀷣𔄐򰳹𝆠򎈃􊽯񃨮𳾾󬃒􆏏𑰲󸷭􌳬􃼿񏛷􊼠🷷􂿯򯐎􁹽󀨔𗆐򞣽􈽞򠏾􉅠񱜒􌀱񰔄𫂡𐬏􏾐򀋶􈿟񿣻𘻿򿛼𗾯񐔄𦂏􀔂𕃯򰗾𐽰򀐝𙸯🻻􄁐󠠘𡼎򞻬􉮪򐰆𗋠𝸎􊴓𱤇􄂀򀋸􈾏󯴋􂿏󏻺􊿲󖌉󱱽򽋁񄪰񒇈󉺞󏨅􏼿􎴄𐃯󰇶󽿏📹𜁏󐓬􋺰񠇶􇾠񿓻𛂀󐔁􎿐񿼅𓁀񟻩𗀐分􎀐񏴄􍀿􀈃𑀎􏇿􈀐𿠁􉽰񡔌𔺏򿨄􋿯򐐅𒀟񀗾𕹀񿣽𑀏􀐀𒀐𰐁𒁰񀓾𐀠𠄂𐀐𯼃𑿰񀀁𒀐𰌂􏀐𯴂􌿿󐌃􎁐񠛿􏀰򠓿􊀰񠘈𑿰𰣿􇿰񀄂􉀏򰄀𓁟򰏾􃻟󐇴􄺏􎫬𖾐򀋼𑀀񰄂𑀠񿼄𑿀񠄁𔿠񐌄􋿠𐈄􍀐𠜁𐀿󠌆𓿰𐀃𑿏󯸀􌀏􀐄𜀐𯳹𒀿򿸅􏿰🫎󿶞򲀓󘌐􉨸󣂹󫥅􌾰𐌂􎁏󟼅􎿐𰈁𒁐񰈁􈿀򀀂𐁰𰠃􏀐񯔃𔁐򿸅𔾏򯬀𐿰񏣺􋀠𯳾􏿀𿻹𓀰񯰆􆾏񟌎󷀾񱌍󼵁򾘅􎿠񀋾𑿟􀗽􌼿򿠌􌁀𐨁𒾠𰋽􏿟󠄄𓀠𰃾𑀐刊􏀿􀔇𗀀񏰇𒾏󿼆𑿰񐐄𙂠񠜅𗿯󐃻􌾿񟷾𔁠🷺󤴋󒔤􇳢񰈝𪍀󋤑󿃀🋼􈿰𿬃󺀯񯐇𐿠񠃬􇀐󠋼𓃿󰧽𐼿򿟹􋾀񏠂􇽰𿬆𘀀𐘅𒿀🿽𑂟󟛻􎁠񯟿𕄎򀌊􍿯𰃲􇽐񠸈𐁠񯤀􏿏􏜆􋀏󯰃􎾢𐰃𚀀𯿯𘃐󡟶􆽀🳾𑁯􀟽𐿀𯷿𖀿🷼𓿟񟻺􋼏𠜈􊅐񰃾󼃾𞄕󷀰𲰥􌋑󁋪􍾯󾻼􏁏􀃼𗀀򐔂􉀀𰄅𜾠󐌉􍀐񐗿𖽿󀣼􊀰򟼂𗿿󰘀𒁯򰔕􈁿𰩆􋽯𰛿󿻭򍤳𕾌񠏢𐷱򽿤𛽏񯳴𤃀󱌈𠀐򿿩𧂁𿯬􏂑𰘚𕽏򰇃󴻟񰓹󶿭𐈄𘀏󿸈𘁠񐓽𓁐𐀐􋿟􀇺𔁑𮿺􋿿󐇾􈿮󾯠𕻯򏟏􆺀󰜍񆈰򯘑􈄠𜔆󜾮𯨰󺂀󾓳󹫝񎼚򡾞𞻿𰄡𠌆𥽱󟠅􉼡񿬋𔃏󰏯󾻠󰄛𝅎󒓻􇁠񁀄𑿐񏛸𐁱𐋾𑀠🋿􄾮󡧸󻀟񽘆󿼎􃓥󴃐񐯠󻂀򟰴𢆂𭠇𭁐󀟽𯀡񐓼𭃐󏣱􉅁𱘊󿵞񾠂􉅰򱃺𠃢𒓱𙀬񯃮𒂰򠿹􆅡򲌤󱇟򏻪𙄂𜓭𐀋񭨸󵂐񠿛􏽡󏷺𘀟򏼏󺺾󟌊𑿿񐸆􇂑񟘑𛊁󐀷􁎯𳀅􁋐񪷽🂁󑨇𜺱𐩡񦳣񁬴󼅾򀍈𓐌񍹿𝿴󐝶𠠝񥂴𸱿𿳯𒻱􎴋󷽏񠬊󕂀󏛥𖃀򮷻𒈎󠓟󷀠󮻣𐈀󵣃󦾽򌰖󮃟򁇚􋉷􋛘𵉙󞆪󈻸𩭥򺲧􍌑񌤁󗜎𛁘𮤂񋺟𠏡􊇡񏘟𢁰🷚􂃏𞷭􌾃񀨇􇸂󠸜󺷒󐬿𗇽񢤏􋿞򯏹𑶡򣟂􋾮󠃸𔽟󀋵𐾰𰣷􎀿򀋫􎿀𯏶𓄟􀏺𚻀񠘈𙃐󀌂􏄐񀔈𫃟􏀆󿾏􀟸𓁁񐟷􍇿򰇶𦉏򯬓􌻎𞣶󿵿󠰀󲽾󿗱𑺱񏠀𗾑􎧾𺀏񐸘򏅀򟯷򑼛𫯪􈶀񱈕􉀠🬄𐼰񯤄􏽯򀫽𬺟񯋱󡂏񏣰󺽏񂗽𚈑񏣼􊻠򐧫􋁯󐋴􉉯򐇿𒂐􁇰𗀰񑐍𓳾󡌅𚷯󠀍􇂒򐈄𢃟􍓏𓂎񯬧𣉏𰗻󽐀􀧥𶿴򐀳󷅙𠏮󇫂𔇽􆿀𰀂􆿿񯻾􌀏򿴀𚾯􏘕𢿐󐤏􈶎󾿴𐁿󰴄𘾐򠇽􈽐𡘑𞀯򏧠􋿀𠌉𚂰񀓸𗾯󠀌󹹏񀰓􋆎񱋼𝿑󏷛𚶐򠨌𔀰􋨄𐀳𠟻󱝨񐜫񀯽𝟨𛷁󡚁񆀁𰠅􍂀񀈁􏂐𰌞􍁏񏈏𗂐󏏳􇿡𯼇𤀠𐰇𕀐򑷣󱆴𑛣𗾎򑃳𨸏󟷠𜀠𿘌𥀀󿼈𒸱򾛴􁀠񁬧󿃁򃐞𛂯񰬚𛅾🌉񀁯𠘦􈅏񰬉󶽰󠗳🷀𿐃󸁟򐈍􉃡򯟻󱁮򠫸𛄠󀰎𢻐򏇼𞇮􁸅𤾠𐿲𠾱񟫥𗄀򾳹𗅡🫲󯇟𠴆􁷁􀐼􃼾񓷰򉅯𑉑񇬱𭰚𩁿􁁎𹃌򱝒🽡򝓴󲐐򲿾𛁯𞘌𾽞򃋚󹺛񾴟󼵕𰿚󙃍򂃟󾅁𑕔􎹿񣜌󚺠񒐟񅈡񀄒𬏎򮤎𔂀󢏑􍇯󽓥􈶏񒨞𙃐񮄠򡹑𯟚󬍎񀠰􆃰󠃦󻾱񿕃􇷁𰷸􃋟󀴃𪆠󰄽󺀠󾐣𓂢񱣴𙿎򊟎􏪼񃌊񌶚򋱈􅊰𱬑􍇀󿷭󣾾􃀂􇁟􀇰𖀽񐓰𛃰񯟜󴄞񰻵􁻟򡏻󾁟󰿾􊻠򰫿𘾐񯏚𖆀📟􅄀󡇣󽾐񡀄􂾰򰜃􄀠𱟲􅁼󃅻񍨕󎽇񮐅񳷝󄴯񼞻􌂂򁣯񉉡𱌃󻸼󿰎􊲀󰟸􈽰񯿹𘿐𑈃𘾐򰜋𞿾󿜓𕃀񂏼𛃱񀏽𝃟󁋼𚀿񿷻𮾎󐣾𣁱򐌑𗷐򟷻󸆞􏴂𐿰񀐀􏀐𰛾𑂰񰏺𕀏󰨁􍿐🻾􎀐󀳺𤁀񠄁𝃿􏴎􏃐𰿼𛾰󡀇􋿿󯳿􎀏󠔊𓀀񟼅𒿰刂􋀟󠐀𒀰򐈃𖾿񿨄𓁟󠌄􌿐󟧽􋹿󰄈􅁑🌈𑿀󐀃􉃀񮠇􊽞󰧨𖿟󯏾𜿀򰗽􏿐񏷿􎂀񯿸𖿀𯯣𔀀򟴁𕽐񰫾𘿿􂴖󰺭򑀥󺆚񰳫𣷯񢓚𺋠𑋵􏼿񋌦󳴰𐛐􊃠󿋦𖾠񟯫𜸯󠓾􂀠򮼅􄾀򞟺􈀿󟠉𗾒򂗆𥽁􀘪􋐀򿿢𘊞􎷾􋿿󀃺􈂎󟸆𔹾󠓸𞀠񀸚𜁠𐀆􏿢𠤁􇾰򰏶􍿏𯛶􋂿񭬀󹾰򀤍𛃞􀤄󾂰􀇵𒀰𰀎􋁯󰀁􍁟󐘈𔾀𠴅𭀰򟼊𓁏󯼆􎽐򏴂𓃀𐟽𓀿󰌀𓀀񠀁𑁐򀄉􌁠🼀𑀟󀇿􏿏󼣤񄔿񠫡𓇐𐣁􉊏򀘁􆀐𰃵􌄰򯻽􋾠񎜵񅅎󘇣󷞜򡏸𾐾𨄄󵆏񏤐𜻠򟰊􎃠𮣸𑀰񐀈􍀐𯳾􌀟󠇿􎀐𠯿𙀐刁𙀀񠀄􍀐򀰈􋄿􀃾􋂏󁀋𘿟􀈄𙀀󀀁𑾠񏼇𒂯􀏠󸽠񰄙𠂮񱫻􆂐񱇷򑺟󞤐𲌑򎂸󸲌󑣸􃃯󟔄􎿏򠃾􋀐𠛾􂿲򯗁󹕞󌪁􁭾򰓤𚽑򯬆􂀀򀛹􏿠򀗿􋿯񐌌𝻿񿤅􎂾𲄌􁼑񏟶𒀟񿜈𖿰󿠖𕺟󟸋􏁿񰯿􈀀񏸁􌀀𿼍􋁟刞􎽯󠜉𖁟󐠃􍀟􀇼􈽿񿠇􏁟񏤆􌿀󿛿𕁐𠔉􎂿񯘄􋁀񟯹􋿡𠀀􂀟𠇲􌿰򯯼􏁐񀐁𓾟󿯿􎀟󀠊􎿿󐃿𔀐񰀈𒁯󯯽𔾀񏋴𑀟􏜈𖿏🔅𗁀󏐉􋿠刂𓿟󰜃􋿯󟸃􎀯򠄄𘿀񠈅𖿟򰛻􈿯󿰀𐾰񰇽𘀯󀃽𐿏􀜅𒀰󏠅􍀠񟴁􍼰񀃿𐿠𰗹𑿟򰈀􏃀𰐀𐁀𠈀􎿀𯫼􌀠񯸂􏀯󟻿􎀯初􍿀🳺𐁰𐜃𑀟󿯿𔿠𰈄𑿯􀇹􍿿󠇿𐽯􏻾􌿀𰗽􂿟󰧽􍁐𐔁􇿀򟰂𔀟刟􎀠񏼁􊾿󏣿𞿐𐣽􇂰򟘃􏿑𑏸􎁏򠀃􌾐𐔀𐀯󀐌􉁯󰄊𕾯󰈃𕀰𐌂􇾠𐇿𛁟􏷿􈁐🳽𓾏󟼁􉾰򰌏𢀯򟼋𒀠򀗻𓂀󟬊􍂐񰫼􏁏󯬁𑽐𾈇𛄠򑜁𣃎󠣹𙿡񯋐𚾿󟠂􏽏􀷱𕃯񰀇𗀀𰇿􌀰򀐂𖂐𰛿𔁏􀘁𕿠𯰂𒀰󐘃𓂀򐐀𐿿󿼂􏿰񠟽𒀠𐈂𕁐񐇻􏿠񀄁𖁀􀰅􎅡𯟾🆑𞔦񒹱񀃧󔁱򍿮𪾾񽠉󱹮񠏹𑄠𲟤􇺾🫹𚹾󰴁􏼟򟼈􋽯􏯿􎀏􏧷􉀀𿨁􌀀𠏽𔀏􀘃𕿟􀌄𕿯􀀁􍁀𠀅𔿰𰈇𝾀𰈄􄀏󰣵𚽐🬃􃁟񐫮􈹾󾸀􀼎򰗫𻃐񑣺𠼢򓐹􏀂񕪺񑽟񐯭𖃼󉷙𓅯򃄁򿱀󱘦􈃟򿜊􊼠󞰃𖿏򯰅𐽟󰛽𒿿󐧼𓽿󀠅𑿀𠃺𒁐𠀀𓁠񀏾𐀰𰗽􏀐🼁𓿠񠋿𕀰񐃹𘾠񟳻􍿿򏳯𒼱𿓱󼃠񠏫𖂟󿋪𗁎󑨕𠁐񑓻񁍃񐬈𣈺񲐃󋹛񂢲󑪀򞤀󥊗񁓥𚅐򟤚􃾐󯷻𙿀񑿮􌾿􏣸𑀰湮􉂏󀜆𕀠񠇸𒿀𐈅𑾰𠌄𗀯󟴁𔀯󿳿𑀏󰇼𘁀𰓽𒁏󐯺𒽯򿗽􆿏🯲𡻠񞣽𖁞񠇳𕻮󯋴􄎡񑣼𠻐🭧𸈾􄑜󒓍󀗼󎌜󸇶򑗾򑄉򑂟񯠊𛀒򞿴𐻐򿷴𓃁𣴞􍾐𠬇􉾏􏟹𑽿刎刟򰌄􍀯󰇽􍿰񠔉𐿰񐐄𑀀刂𒀿󰠆􎀟󠘖􊀰󐘂􌽠񟌆󺀟򰟯󺼐򯃽󾼾󯗲􁂀󎨏𒽠𑤋𝼠񁇾𜄀􀈂𔁿򯼇􅀿🸆𐾠𯴆􈄐򀐄􏿀𰀆𶁯󐓲𒾠񰓼􎾠𿸁𔁠񿬄𐀯􀗿􎿟󰋽𔀠򰏾𔁰񀈀𖿠𐄀𑿰𠜄􏀀񀏾􌀯󀏾􌀏򐃾𖀯󠗽􉿀𿨂􆾐𰀇𑀯刚𐾏󡌇􂁟󯴆𓿐񟼇𘉑񀔆𕿠򐌂𑀀񰈅𔁟􀀒𠸐򠌇𕾏􏻼𖅠𑼋𗾟󀛮􎀐򏔍􊀀􁨆􈁏𞧼𚿰𾸂𦁟󲃱𷄰𠼍𝁰󏳺􍽰񟜈󲈢񀟷񵼰󐈛𗀜򀠊𰀝󑿝􆷮󲔮𓑑𞏟𿀐𭿿𧻿𡐘􃆑𿔕󾈑󲋉񄾰𯈃𔼰񟧾􉿯󯣬􊿀􀏾𙽿򠗿𔅀񐈀􇿟󠓿􋀏󠃿𒁀𠏽􎿿󿴄􌿀𐀀􍀰𰘁𑿠𠋿𐀟󠈀􏀟󟼂𑀯󿴀􎿐🻽𔿐𯰂𒀏􏴃𒿟򰃿􊿿򰏼𕂀𿫽𛀿񯸑􌽀񏗹𛿟󿴅􋀀񠔅𓀠𰛾𑀟󰔀𙀰𠀂𝄾򐼂𔁠񿰄􋃀􏬖𜀏񐀊􀿐𰓶𡿀𐼏𐾟񾧝𔁿򰏿􍈐񀬘􊿐񯈑􉅠򠓷𛻏򯼁𐸑󒴀󰋰󰈅𽇡򼇷􏌡򋼔󜅯񎌁𙾒򱗯􁺰򐗨𗁰񱰒𤃁򡏭𢽱򀿞󊈐🿱𒁟򰛿𑀀🯻󹼟􀰃􏂠񏻿𑿑𠘁𑻟򯨃􎾟􏰂􎀠񠐄􋀀🷿𔾿则𐿠񐀈𑀐𐌀𔀀𿰁𒀀𯻽𔁀𯿼𕀐𐈀􍀿􀇽𓀠񏸀𕁯􏨂􍾿󿨄𐁰񰇷􎁀򏤀𠂯񟷾􊂯򀌄𕽿񯼁𔀐𐈇􎀠🴇𑂐𠗾𑁱򏌌𝁀򀟽𑿐󑏨𕆀񟌁𙼯󐘉􅄯󟴑𵃏򿧴󮁡🇻􉽂𐠁𡼏򑇱𰄁񁀂􋂾󏨍􋀬󑀾􇀵򐗮𬉒󐗗𔻂󎻄𗲿󀛬􊇏󂈖𛼿򀯴򷴑񞣱󴅭􀾾񀃀񠜧񖰡򏀃𔂏򏨂󿀏󠇳􎻟򿤂􎿰񐳶􊺰򁀌􃁿򯓷𐀿􀃼刟򰐆𔾐🨂𑿿󯷿𐀟󏴂𛀿󐃿𔿏󰌀𓀏󠋻􎁠񟰁𑀟󯼂𒾰񀀀􎀐𰓿􏀰𿻻𓀯򿯹𓀀񠠄􍿟󠓴􎂰򏀂􊽠𿷻𒁿򟐎𛀠𰀂𗿠𿼀𘁀񰌉􌿰󡋞𗂟򐓴𖽿󟬐􇅂𐋻𐀰𿻿􋽿􏧾𘃀𐬉􁸀񐋳𗀀񟠀𔄌򰸊􈅟𰘛􌾿񏣦𒽟񸼜񟃀􃼎󄃢󡨧󓉐򢤙󇂝󏸔󯄏򞃣𦹝󠬂񩻎򰀀");
static const Tensor<16,16> layer1(U"󛍉𳴍򤚣􈼮򩏽󰄜񏘤󌄿񮜁񄀹🜓􌚋󿏠򙝄񏳟𝼿󅌰񤁆𮨳􁧕񩐏󼌍񐬬򆰿񝉱󔂳񬉳󁂻񧎱𱉂񋐒􃐻񇞣񓯼󤠣󋌈𪎾󓉂񋶗񖈻񣃩񣮱񒐃󀵥𩎲󱯍񊉼󠸻򺥒񳬜񑁳󂩡𣰟󜞬񐋂𰟖󨄠񆀲𛵟񕖁𒼲񒬮񓸱󽩃񑎿󀤴𢽐񁌳𲅂󓁫󔿐󂀾􄅳󥠟񥂐􇿪򅻵䏕򵷯󉏣𩳍𰃒𑾀򇼗󐒑𲀌􀷁󑌆󷅖􂈩𼈤󃼝񼳳򒽆𛺏𗈦񘇑򐥙𘅏󿱊𯖭𑑞񁱗􅌲򏶑󏽿򏒲񉼑򏟴󟚿񋭰󖲁𛃣򮰿𽿌󏁏񕗿񢔭󫽒򏃩񱟡򽘻𛆊󿇫򑁂񏸁􏐑󀨥󚃍񑪻񈈟񕐏󡵈󣛻󞉑򾨤󁂣򑱂𜪝񀃬𯷽񿘜󧆐񀙈𫉧􇿟򿒟񟨧򆟰񑚘񪊷񾳌򰟴񝼀");
static const Tensor<16,8> layer2(U"󶄚󻿘𭥋󭆁󧯩󦣦󌌔􀸾󊏱򛿻󃳛󽓣󃯏󄠕񋸛􋰺𿫼򳫶󃀣󁓈󛎣􏠺񋸛🜺󑝞𳩙𣱛󍬉🍣󈓔󝵯񒪁󟔛󎧥񅁺񏪭󇄰񐰕򨫧􏟭󊌋󑯉񭘒򲕘񘻇򦘥񌀢񑀃񶇋񀯼񩫘𥫝􃻻𣻇𶓴𳠭񉿾󡳮񪈑󨇷󻭰󔆿򏇠𼄛𑌣󪦺񉮐𧼱󈮈򤖴𔟓󱷼𜋘𢀦𕟰󻅿򻾰");

inline void estimate(const float*x,float*y){
    alignas(32) float a[64],b[32];
    layer0.run<false>(x,a);activation235(a,16);
    layer1.run<false>(a,b);activation235(b,16);
    layer2.run<false>(b,y);
    auto norm=[&](int i){
        float m=std::max({y[i],y[i+1],y[i+2]}),v=0.f;
        for(int j=i;j<i+3;j++)v+=(y[j]=std::exp(y[j]-m));
        for(int j=i;j<i+3;j++)y[j]/=v;
    };
    float p=prob(y[0]);norm(1);norm(4);

    for(int i=0;i<3;i++)y[i]=p*y[1+i]+(1.f-p)*y[4+i];
}
}
inline float forecast631(const float*x,const Phase629&stage){
    alignas(32)float a[64],b[32],z[16];
    layer0.run<false>(x,a);activation235(a,64);
    layer1.run<false>(a,b);activation235(b,32);
    layer2.run<false>(b,z);
    float base=stage.value(z);
    if(x[80]*60.f<64.5f)return base;
    float t=std::clamp((x[80]*60.f-64.f)/16.f,0.f,1.f);
    float fade=t*t*(3.f-2.f*t),delta=0.f;
    alignas(32)float u[24];cost660::estimate(x,u);
    delta=stage.w[1]*(u[0]-prob(z[1]))+stage.w[4]*(u[1]-prob(z[4]))+stage.w[5]*(u[2]-prob(z[5]));
    return base+fade*delta;
}
inline int rank631(const Frame&s,Path&path,const Memory&m,Trained&pol,const Model&net,Pool&p,Discovery&d,int winner){
    float margin=.065f,prior=.45f,retention=.52f;
    auto&root=p.a[winner];auto&b=root.plan.r;
    if(s.left<=4||s.left>205||root.source==31||reach567::kind(root)>1)return winner;
    if(reach567::kind(root)==0){
        auto q=s.p[b.kicker].p;
        for(int h:{2,3}){
            V rel=s.p[h].p-q;
            if(rel.x>=0.&&rel.x<=2600.&&std::abs(rel.y)<=1600.)return winner;
        }
    }
    Menu l;l.expand(s,path,m,pol,net,p,d,winner);
    if(l.n<2||allowance::used(6900))return winner;
    alignas(32)float original[320]{};l.input(s,p,0,original);Phase629 phase(original);
    float base=forecast631(original,phase);
    int best=winner;float high=margin;
    for(int i=1;i<l.n;i++){
        if(allowance::used(7200))break;
        int j=l.id[i];auto&v=p.a[j];auto&r=v.plan.r;bool extra=j>=l.start;
        if(proposedScore[j]+.40f<proposedScore[winner]||r.ball.t>=s.left||r.ball.full<0.||r.slack<3.)continue;
        if(s.left<=16&&s.left-r.ball.t<flight(r.ball.q))continue;
        alignas(32)float x[320]{};l.input(s,p,i,x);
        bool safe=true;
        for(int n=224;n<256;n+=8)if(x[n]<.5f||x[n+1]>.5f||x[n+6]>0.)safe=false;
        if(!safe)continue;
        float diff=forecast631(x,phase)-base;
        // The learned comparison is primary. Keep opportunity cost charged by
        // the existing specialists; a safer touch earns no separate override.
        float gain=diff+prior*std::min(0.f,proposedScore[j]-proposedScore[winner]);
        if(s.left>=8&&s.left<=64){
            float cost=release571::value(s,root,winner)-release571::value(s,v,j);
            gain-=retention*std::clamp(cost,0.f,.38f);
        }
        if(!extra)gain-=.15f*phase.control*phase.control;
        if(gain>high){best=j;high=gain;}
    }
    return best;
}
}

namespace angle683 {
static float* capture732=nullptr;
constexpr int count=13,width=176;
inline bool qualifies(const Frame&s,const Act&v){
    auto&b=v.plan.r.ball;
    return s.scoreDiff>=-1&&s.scoreDiff<=0&&s.left<=120&&s.left>=8&&reach567::kind(v)<=1
        &&v.source!=31&&b.t>=3&&b.t<=23&&b.t+3<=s.left;
}
inline int second(const Frame&s,const Pool&p,int k,int flavor){
    int key=-1;float high=-1.e20f;
    auto&v=p.a[k];auto&b=v.plan.r.ball;
    for(int j=0;j<p.n;j++){
        auto&w=p.a[j];auto&r=w.plan.r;auto&q=r.ball;
        if(j==k||!qualifies(s,w)||r.kicker!=v.plan.r.kicker||q.full<0||r.slack<3)continue;
        if(q.k.x==b.k.x&&q.k.y==b.k.y)continue;
        float z=proposedScore[j]+(flavor==1&&q.who!=b.who?.18f:0.f);
        if(z>high){key=j;high=z;}
    }
    return key;
}
inline void calculate800(const Frame&s,const Pool&p,int j,int id,float*x){
    auto&v=p.a[j];auto&r=v.plan.r;auto&b=r.ball;int u=b.who;V q=b.q;
    int n=0;std::fill_n(x,width,0.f);
    auto put=[&](double z){x[n++]=float(clip(z,-4.,4.));};
    put(s.left/64.);put(s.scoreDiff);put(s.left<=24);put(s.left<=48);put((s.left-b.t)/30.);
    put((s.left-b.t-flight(q))/24.);put(1200-s.t==s.left);put(solo(s));
    put((s.b.x-6000.)/3200.);put((s.b.y-4000.)/2600.);put(s.b.vx/700.);put(s.b.vy/700.);
    put(b.k.x/700.);put(b.k.y/700.);put((q.x-6000.)/3200.);put((q.y-4000.)/2600.);
    put((q.x-s.b.x)/3000.);put((q.y-s.b.y)/2500.);put(b.t/12.);put(b.full/180.);
    put(r.slack/180.);put(r.gap/340.);put(r.own/250.);put(r.contact);put(r.banks);
    put(u==r.kicker);put(v.plan.wind);put(proposedScore[j]);
    for(int a:{u,1-u,2,3}){
        auto&z=s.p[a];put((z.p.x-q.x)/3000.);put((z.p.y-q.y)/2200.);put(z.v.x/280.);put(z.v.y/280.);put(z.cd/6.);
    }
    for(int k=0;k<count;k++)put(id==k);
    put(id==v.meet);put(s.exchanges/10.);put(v.meet/8.);
    if(n!=64)std::abort();
    arc::Track track(s,r);bool orbit=kite::orbit;kite::orbit=v.plan.wind;
    int old=approach210::orientation;approach210::orientation=id;
    for(int mode:{-35,-11}){
        int offset=n;int budget=42;Frame leaf{};
        auto a=arc::straight(s,r,v.action,track,mode,budget,&leaf,true);
        if(capture732){
            auto out=capture732+(mode==-35?0:8);
            for(int who:{u,1-u}){
                auto&z=leaf.p[who];*out++=(z.p.x-6000.)/6000.;*out++=(z.p.y-4000.)/4000.;
                *out++=z.v.x/320.;*out++=z.v.y/320.;
            }
        }
        put(a.actor==u);put(a.ready);put(a.deflected);put(a.steps-b.t);put(a.room/250.);
        put(a.contact/250.);put(a.miss/100.);put(a.drift/300.);
        V target=leaf.b.pos(),vel{double(leaf.b.vx),double(leaf.b.vy)};
        auto& recv=leaf.p[u];V g=unit(V{12000,4000}-target),lat={-g.y,g.x};
        V sep=recv.p-target,dv=recv.v-vel;
        auto dot=[](V a,V b){return a.x*b.x+a.y*b.y;};
        auto project=[&](V z,double scale){put(dot(z,g)/scale);put(dot(z,lat)/scale);};
        project(sep,500.);project(recv.v,250.);project(vel,500.);project(dv,450.);
        put((norm(sep)-475.)/45.);put(dot(unit(sep),dv)/420.);
        put(dot(unit(sep),unit(vel)));put(dot(unit(sep),unit(recv.v)));
        for(int h:{1-u,2,3}){
            auto&z=leaf.p[h];project(z.p-target,2300.);project(z.v-recv.v,250.);
            put((norm(z.p-recv.p)-600.)/1200.);
        }
        // The release geometry on the next step. Positive clearance is outside
        // contact range. Test both sides, goal-facing and back-facing impulses.
        V coast=sep+recv.v;
        for(int t=0;t<8;t++){
            V kick=(g*tab.dir[16*t].x+lat*tab.dir[16*t].y)*720.;
            put((norm(coast-kick)-450.)/150.);
        }
        put((leaf.left-flight(target))/20.);put(dot(unit(sep),g));
        auto free=scan360(leaf,u,true);
        put(potential360(free));put(free.f[8]);put(free.f[9]);put(free.f[10]);put(free.f[11]);
        auto line=look627::scan(leaf,false);
        put(line.count()/4.);put(line.clear/260.);put(line.soft/260.);
        put(line.best<99?(leaf.left-line.best)/16.:-1.);
        put((norm(coast)-450.)/140.);put(dot(unit(coast),g));
        if(n-offset!=56)std::abort();
    }
    approach210::orientation=old;kite::orbit=orbit;
}

static int epoch800;
inline void input(const Frame&s,const Pool&p,int j,int id,float*x,int run=0){
    if(run||unsigned(id)>=13){calculate800(s,p,j,id,x);return;}
    struct Saved{int tick;float row[192];};
    static Saved table[N][13];auto&v=table[j][id];
    auto orig=capture732;
    if(v.tick!=epoch800){
        v.tick=epoch800;
        capture732=v.row+176;
        calculate800(s,p,j,id,v.row);
        capture732=orig;
    }
    std::copy_n(v.row,176,x);
    if(orig)std::copy_n(v.row+176,16,orig);
}
}

namespace method686 {
static const Tensor<176,32> layer0(U"󩖻񃽡𱓤𙊒󇯪𽔚񍣆񍶾񿾂񼃬󧐬𔋶򩏰𗤟񏑇񔫀󟾦󓿢𡫋􉪸񄰄𭖃󏿮򟚿򸷟򓷃򍼋󹋖𩰌򫁪񏄆񌺿򛇜󛼧􍉜𚺣󪯽򓣓񋿺񵌿󧇞󛺹􈠓􉋆􎯷񺊂󍠡򄲿󮝧񳹯񣟬𔖴𕏊򥔉񌜋󬀻񓬟󃬢򿬓󎥔󗎴򅈠񌟂󥼼𝄀𓰗򩲓󍙮𙏇򻈎񌟋󰔼񼃑󳲛񗄳󑏎񤏍񕫭񋹣񏌻򣒼򣭩𼺣󆀔񆏆𹰊񌬦󱘼򞱭򳬤򝯣󄺼🏏𥠊񌖣𮸻򿟺𳬭𽹣󀲡򾎴󉘶񌶎𐳴𫺃򌸘𨾏񁨄󵸞󏋫𚃀󞡄𥽯񯻭𡆡󂌝񀁠𱂭􎇲𒤇𚱢򑤭𘸿򠃡𙳲󢃸𛉿򟛳𣐐񮮽􈮁󁋧𤺿򎏪𞺫𰨚󳻯𻳦󿄿𺻓󳺡󿏟𜍠􁬍􊾾򀬜𮆱񐄘𑉱򀐗𕻀򐘚𤀱񟿰󥁀򢈚𝹠񀄁𒀀󿀀𓃿񿨀􉿀򎛲󲀡󐛤𝻽򠤄𢿠󏃱𠼰񀐄􍀁񱀋𙽰🠇𐾾񀴡𠾰򍫶𵍱񢘗𔄄󢓷𿆢𭔕𠗱𲘱󳓰󏰴𱟲񹬿󶿟򂓢񇾏󏷧􉃡򀜃𛈁򱰒󵇐灊􇿰𯀔󶾯󀇼𒿱𰃿􃀏򠬓𣾠󿐘𫁀򟬏𱾠񠣼𬾁񐓷𴌞񰊺󶀑􀸈񆵏󯿭𮁎🴏𡃾򒏡􊾲򏐕􌀟𽐀󣼄𢨁󊺡󰗳󮇠󱷔𲾱򟙆𱾟󱙄󯐰񰛾󮽣񟷽󽅰􀄕󻸟􏧚􍃽􀠇𣻃󎤒􀂢󯯶󼽐񾠋𘁀𿤘𕽎򰃿􍈎򁸧𑂮󞳟󶾿񟓯􋀎󾟹􇁟𯛾𕿯􀬌𞀏󠷯𱅏󐣰􄾟񀗶𔀟񿰁𑺏󿘉􎃟󁜁􋂏󾬍𐅱󡔈􅃐򐃿𖽞󠈗􈁿򮷳􈹾򠠗𜽡񀬈􋂰𰃬𯽀𿯹𙻏󎇳𙆟􀄀𘺯񾤁𗼐𱣰􆀟򐔄􎀠󐷰􊀟󀫨𔷠𝯮𒾮񿯲􁺰򀜂𢁁񰸅𜄏󝸖󽀞󏿱􁽮􏻶􉾬󐀧􇁒🋻󩋒򐏨𔽾󟏵󗿍򲴕󲅾񲤓𯰐󐻻􏂿􀴐𖀯􀓶𑿠񀇿􋿿񯸃𕾰񎬃􎁯񏨈𘼠󑫺𕅿󐘐𐾏󡀃𡁏񏟾𔾠򯸈􊀠򐇺𑺐񰗿􍁰󏰃𙁰񿧽𑀀𯴅𙽠򏴉􉂀🼂𘁟󐈂𐿐𰄂𔾠񠓾𐾡񏻾𑾠񝫿􋀿򏘌𐁀𯯽􁁮񞷦𘹞󞯽􂆐򟜤󽿀񽬎󡇠򿼘􆌠𱀒𕃀񀷺𥆱󁬇􉃍󢀉𓻿󏷰󳽞􏴇🀟󡸗𔀀􀏴𑺰򿸐𙄀񟯜􅇠򎇩𝾿񢀥󷂡󀄓𲁁򂔓󵅰򫷶񙄯􂌅𖄁󰀈􇿏𯴓􏼼󁳳𒾲񮠃􅁒𡳷񞠗󶅱򏠒􄩿󟑤񨄻𯌣󁸨𶡓򨩞𱠒𵽚񭅟󐘃𘋾򂋶󾽎򐀮􌁯򳀁𴀠󎫾🽟󰠉񁃟􁓺􍾯񰸅𞽮𯋺􈂏󀿲􏿡򀈍𕅏𞤁𔇿󿓄𕿮򑷳󑁏𐌗󜂎󯄏􃾁𰜫􏄞򀣯񦺀𠈯𹀞񡌊𞇒󰧱􎅡񀴕𧃯𲋷󶀒󮛬󻅿𞷴𒽀򐫷󇫢򸇲𑾒򓺡􈂢􆙈󳗨򏉧􋀎񝊮񢁘𣺇󢆰󯰃𖂐񰔅𕽟򐈋􌾠򰣻𓁯񯈃􍁯󏻷𙾠񐇽􌃟󏰒𘿿񯿴􇽿򠣿𚀐𿀃􎄏􀠂𔄑𿰀𔂯𑗤󕽀񎸃𑽯󠐗𜃏󎐞𕃾𰳱𲽿𽪵𣾿󰬈󨄭򟗭􊼞𾓮𤽿񀐏􃃭𰰏𢾝󯠄􍽭񼠡𪻷􊘜𰾔𯃱󘧑􁋩󞽢𓱏𘫮𾟸򘷛󜀐񫌠񠔎𘄀𐯸􂾐񐟴𑀟񡔈􅿰򀰆𛁿󀘒𜽀𠤇𖁯󿜃𙀯򐃵􉿟󁋾𥃠󯬀􎂰򐀁𙁿򠋯𖿀𿸃󱇲𞜣𕄿񀴌𢁿󡠄􌄢򟌔󾀑𢿻󸁱󟀂󴎌􏬚𰾮󭬢𭇾󟸍󱀳󾜄𕇮񏓦󾻂򄋬􃍄𞦠󈙾񮇀𡰴𯰑󳽁򈄊󼖾񓵀󀳣򒜋􊉰񑋺𙆰񰛵􃂰𡇾𝽿󐴎󾁯񠈂𗁏򑄊𕁀񐛻𑅐񟸎𝽿𿛸􆽏򰘂􇀠󿤃􈁟󀤃𐄞񿻝𣿰󡸥󮈢򞛷🇀񠰔𦾼򁌝𢄲򎌶񀀡󰺞𑅠󂧮񎒎󰋣󮆿𒀉􊂮󞣢󵫛󑟯󘸄𽬆􃪠􎗿􏾣󠉘󴳲𐡊󘴮󔯀󰫁󱣅􏓝󲌺𬺥򲀋񃹱򟬅𣳁􁈑􎽑𮠜𜃠󎘖􅃡򟸍𥾰􀛔󨺐񢴃𖸱򎧓􀄺󡔇􏻯񰘎𽹮񡄁􌁲򒇺􏃁񯏘􆅠񽬛󻂎󐀀𭀯𢔆𢄏󰼹𡺀񮸓󫾏񑈳􌴏񰐈𨿯󝠈𡼌򀓼􃿏󰄆𪅮񮧿󬅠󑯫𲶲򍴗𕿀󡣮󳀡򏴓􎽱𰧱𙇯򒋯􄁠󠻟󿃁򁧮􎿀򱏱𖃝𰰆󱼯𯘁􊹿󒛵𯽯򰀏􃼑򠄄󺃯𰧲󜸱󾀢􍂠򾴔󳃁𱐈􎂐󀓱𩃠󀠘􅴲򐻿􉁟󏜇󹀠𰋹𜿿򍏱𕽂򿨉𪀰򀜜󁁀򀬌🶿󏄗󕺐􀏷𞾢🤋󱾠􏸖𗈠񑌎🇰񞋲􊆿􌘗𣀡򰀈􊅟򎟴𛄠򐠣𜋐𐻮󢿟𾳛􃹟󾏯􏷮𐔆󮶫򮟳󼽟𱫓󸾐򔿣𦹯򯰓𱼀򰜴𒊾󿜊󵹿󿿯𧂢􍠣􁅱󱨁󪀂𐣬𞿮񭤛􃅭󡌛􈂐񏧞𴱁𐿤􇿠񠃰🾒𠏾𐇀𮸩𴂯𯳳𣵏񐻦𡻠񏓺𝁎񂃭𤃽𯫲􊀿񀸇𪄯𐻺󽇱񱤟􎋝򄄑𜅽𿻦𘆓򀋕𛾷􀀨𐃒񢬤𤗱򎣔򿅍򒎷񃭲𯻸􉲀򀫮󫱭󿋫򺽜򣟭󱼁񾼁󠿟򞠕𹎂󩯉𔸯󽎮𵎓𞤡𰇠񮌣񅏽򼤓􁌐󁔕񘩰񖝦󰪝񬑛𚟸𯐠󉠝򢔽񒩲񛉿񑠒𞲗򑕚󿟩񌻌򯇳􁁣񁯛𶾏󿈍𔁮󾬜𩉿򑤓𵃌𴛼􉿱𠬧𨿠𐃭􄀰򏰀􏃿򟐃𖀏򿜇􊂰򀧴󾁀𿸁􅀀򠠁􍀐񏴌𔀀񟣼􋾯󿸅􊿠񟳾𑁠󐌇𓽿󠈆𔀰񀯴𓁏󿬀𙀯򠠁𖿀񏔀𕂏􀏻𘂮󿈀𩁏򮯉󡃞􏄚𛂿񝸅󨃿򰸺🼾𱏙􏴰񡸏𓊋󛸆𢃃𰄓󿼡󀏊𠈞򏇥􈻁󏴍𕿠😂𐀡񏷻􊀀񠓷𑻁𯻵𘽀𰃿𑼏󐼕􃿀򠄏𣾏򀗶􆃐󰘉𫃏򰐊􊾠𠄅𠀯🈌􌿠􀣰𒿞󐇾􏂏򽷽𚂰𐔀􉀠񀟼𜿠򁏳𝻠𰸐􆀞𿸍󾀏󀓹􍁿񿸕𗂐񿰇􏀯􀫭𡿱񿻵𪺠񿣷𧆰𯀇𫻁󏨐􎄡󏃩􌽠󿇥𞼁𠈋󽀁𐘍𢸎򠋼􄿞󰤝󼾀𡈁􉽀򐃰𙿐𠌌􁁐񿄙𠁟񏻳𗁿򿃯􊹿󟔂􇁰񯻽𕻐񁓼𛀟򟸇𠼰𰀄𰃁򐈍􇆠񮨏􅿰񀘄𑿠񿸂􊽡𾴅𙽠🫴𘀀񐐈􊁟󰄄󿾏򀴁􍈯🇰􉼯򱤋󻄐𿣷𘁟񀸟􌻞󐏺󻾡𮴆􎾁񟫻􇀟󰻽𗆮󯤎􄂢𿸀𢀑𿜃𜾱𡄒𦂿󰫷𒃐𠬅􉽟􏧾𐻀󑇠𛾏򎛺𡁐󐃶𖿐񡓲𞁯񏜈𢆐񑋩󶹎􏓷􍾎񟼁𧻀󏸉􅁀𮟴􌀰񀓿𙃠󯨂􏽰򰇸􀂏񡄉􌼰򟫿􎾀񯜃􋄀򟳲􎽿򯨅𒿀𰌅􇁏򀟺􏁿􀃽𖼐񟬈􌿢󾀇􊀞󿸀􉿿󰈙𘀠𡋸𔄑򯷹𤇏􀤈􆽿󏫯󺇠򟟹𡂁𐇽𙅯򰤜􇁑񏤃𚁰򟧶󸂯􎼇𑀠󿬂􊅯􏸏𖁟􏿯𩼰򟤅􈂏򯴁𖃿򰀌􋀟󮟽𛼰򏬄𕾠𾼂🾐񏌁􎻠􎧾𤽱🇾𕀀򮰁􇄠򟣱􍀿򯏿𙿐򯋺􇁿󠗸𖂐񠨄𩹯񾐘􏻟𾻺𔿍񎧬𗾟񡈂󹄀򐗮􀾞𰈂󶃠򾿴󷂑񀜎󵿰򎟓𶀿󀗰􍄏񀔟􏼑񯏫🁿󎻪􊀯򿣻𑼐񀣾𖿀񿸅𜾟󰫼􄾠񰔂􉾰򏣯𝾀󯴉𑿐󐗻􏾿򯜊𞾑䧦􊂿򏃿𒾯󐳲𜂁𐗷𔼠󟓾􁆰🳧􁆾􏼁𘀏󯣫𑿰񐀐𚀯񿫺𝄀򟠄𑸟򎇬􅂮󎓱𝁟󰛭󷆯򠋯𐾰񀫳𓾯򎗽𜁐󯨝􉆀򑏪𗀰󟫫􊇐󠏱𗃀𯷪𠅏󠷰󴄐򠏳􇁰򐓾𚁠񰗶𔾿􏤈􍾀񟿻􋄿񀀄𗁟󰘄𔀯󀇷𒿿􀬉𑿠𰐀𒁯󠄄𛿀򏌅𕂠񏘂􌂐𿼇􈽿󠔆𠁰򿫼𐀐񀛻􏁠刊􃿐𰌏𔄯󠛹􃁏󿋻𔾀򰨄􊁯􏳺𔁿󰠄􎀐🿺𖁐𐨀𓀠🿷𓿐񿘉𒾟󀛼𒿐𰇾𑿠韠􌀯󐫽􏀐򟴍􏾐󐐀𕿐񯰉𕁀񠌂𐿯󏨅𖁿򿼂􋁿󰔁􏀰𐘂𒿰񯨈􎂀𐤁𚀿󐇾𔀀񐤀𐀏򟤀𐽰𿛻𖀐𯳿𖂠𐃾𒀐🰆𕾰𠐉􏂀𯷵􉼀𿴋􁿀🸀􏀀򀜆􈾐򟳾𖁿󏠁𔿟󠣾𐺏񿀄􆻐󯨁𦆞􀌆󽂐񟿹􆿡󟿼𗾠󀣸􍽀󁴌􏁏򏳺􉁠򰤈𗸰񯜅𡀐򐟴􅀀񏘌𣅐𠯿𜾱򏴟􅁞򟳺𔀟󒼛𖃐𣣱񌄼򵀌󯶎𾳑󽽟񾬟􍄣󲨋󑊂𡴔񯷳󲸁񍆡󒆳𔷴󀙭󁉟򂳔񆿰򜎿󷵓􏰚󖺞𮷋򆷶򁨀𣸱𓳳򏙯󝌂󡾴𳜋񊱺񚖈𸻾􀰤󁈍𼨬🭳򓇅𡬿󃟥𮼮񔝋󸾜𠜑󀸡􇂁򑣠򝴀𜳅𘇣񶁜􄳨򤫟󂥁􈾌񞛵􄀯񰗵􍿟򠘁􊽐𰈀􆸯󐋹𙀠񟈊􃸠񟓶􁀯󰗽􂂐𯻻𚀐񟿼􌁏󟤁𖿠򠀈􆁿􏻽􌁟󀋿𒁎󰤀􍾿󯸁𖿐𐋳􍃟󐏿􎁿󐫷𐃀񟳺􉿀𰗾𛂀𐀇𐁐𰋸𐀟󏣽𓀟򐓳𗾏򐃿𙽰񯷳􍾏􏤆𗿰񯜀􈁏򠏿𕼰񿳼𚼿򿓿𣀞򏼀􍄰󀌍􍂀􏔀􃄠󰛽𒾾􏳸􇀏񠏿𔼒𠣺𞅬􏯩񲲶񯔈󒩁𷼤񎋑󭋊񮍃􄿒𪲏𢟖𤟡󁘡𹭸򒌏𥟬񭲔𡩑򞑁󅺧󈇡􇉧􍋠񳊚򗮁𗂰𾇠𒸀򣤮𖶎򑷺𐵿򢿝𔻡򯬕𣀑񁪞𽁏𠄚􍉑񰳴􁵿򮼊𕂐񿿵􄸯󁏵𔼎󡄆𔁿򐨅􏄟􀤃𔁐𐈅𔀯󐐂𕁯򰈅􋁐󀠆􌽿𿸆𓀐񯬁𕁏󰔀𙾿󀋾𐾠󐓰􏿐𠀋􆁀򠌅𐽠𡜉𛁾𿘖𤽏򿌖񁆟𑘪󵼭򁬠𐄰򲃜𼄠􍋨𥆎񟨀򳯰󝴑𮷀񀴅󲺢𿺴􉁮𯞶󥂢󟗳𻾿𯼗􊼠򠧾𑿰😁􆿐󀯲􉂏򯘅􇽯󐓰𖅏񀯷􎄏󑐊𕂁󁐈𜁯󰨆🀰󁗴􏁐򀰓􎿾󐌂𚁾򾜑󻊰򀗵􎆐򎬁𕿎󿛶𣾰򠏣󶄟򱋵􇇀񟧸𗄐󞧻𜉑򠏴𓂀򟯨𗁏󟬌𒁠󟏵􁆠񟘀𐃱𡀝𯀰򯸃𐻐􏠝􁽰񰬂􏿎򎴙􍿐󝳾🽏򠳱𑁟馧􇁠񏰑𜿐󐜂􁇿󏟵􋀠򰧶𙁾󀟿􃁰🐈􀿰򏷾𘽠񯬀􋾰񯫴𚄿󯧿􇁏󟤅𒂏񁛿􁾏񿜊𐂐񀤅􌾰񀔓􏿰򟨈􂿯򿠏􈂿򀤆󶿿򏘂𤻑𲧼𖺐򀈌𢄟򰇺􉼀󏐈􈆟󱟮􍼯򱇯􏀏򿌙󼂟򏬊𑿯򠟶𖿟񰰆􃽑𿿽􃽯񠤟𘃀󀀃𓻰𠈒􊾟򠏿󽀿򟗽𑿿󿗯󾿀󀨉𣾰𱰈𚿐񀷴󿁏򑟵𫹾񾿼􉹁񞻷󿿁􏸑𗁮󯿶􄾠🿽􃀟򠔁􎁠񟷼𓾎󀻫𜿯񿸁𘀐򏷽𑀟󰤂􋼠切􌿰򏼁𓿯򐔀𒀀񀬁𜀿󯷿𒃯򟤗󹀐񑓵􇿯󐐑􋇡󀌇𢁠𯴜􎂐򟻽𛀞󐏽𙁭񰻾𑀑𠬍􌁿񑗵𩄰󞬈𕄟󟣹𠻐刓􀻿򟻸􍿏󠇲􋀠󯴂𕀠𯇿􋿾󰣵𓼰𠧽􇄀𰓷󯀿󟷼􆀡𯘆􅁀󐰄󲂿򯴍𔾀񀈞𒾟󀄆􅾾􀧺𐽿򐘀𒾠򯨆𒽿󐃺􍾏򟬇􆼁񠏲󼂱񿗞𑁏􀏎󲹰񿧹𠻎󠇻𕽮􏿷􇼾񐴄𔾟🸗󵆮񐬐𒽰􀤌􏽿󠧳𾀠𰌇􍸁𮸎󿽀𠳵𓾯򏀒𘀟򯬂􅁐򟻽𔿎󰜂𒾐򏇻𔿐񰛾𔂀񯧾𢾯󯫽􋀱𯰄􉽐򰰂􄁏򟴅􄿱񀸆􍀀򟟺𝂾󱣺􇼠􏷪􁀠񀐑􀁿򰓹􏃰򿠅𐂠𯌊󾃀󯣻􈾐񠋤󶼰񀌁𓿞񁜈𕻿󀋺𑽮򀃢󽿰񰸍𠃿񑃾𕻐𡀌􄂠򐴟𡂁񏬆󹺁񯣷𭽍򀇾𗽟󏣾􏿀浩􋾰𿴀􆃏򞬃􍀟󠿳𗀟󠟯𑾰🠄􆿐񯷽𚁰𠄁􍿯򰧷𐀐𿤁􅁯󰟺􊁀𐃽𑀿񿠃𐿰󀜌􉀐񐇿𛿐𰌈􌿿򐄂𖃏󐤁𐿏񯷿􃁀𯯻𕁿􀓽􊿿󰋹𖀿򰓽􍿐񠸀𚾰򠈇􈿯򟼁􊾀򯧼𑿐𯔁􊾐񏼃􎿿󟫾𖁀𠐁𖂟򏨉􊿰𯈉􊁀񟼃𑁟򏧼𖁠򟿸􌀟󀏽𗿐񿻹𠁀񠄅􈁠𰳽𖀀󀜃𕾿􀌁𙿯󯻼􅿐񏗾𐿀򐰄𑁠󐈁𓀠򠈂𑂟􏳺𑀐򰗺𓾠𿨂􉀟򯳾𘁐𿴒𑁿󿼈𖁰򏼃𑀀񀟶𞾿􎻺􌀟𮻿𝂱񐻱𐾏𿨄𒀿񰼇𑂏󟣼𪁠𯟹𞿠󠠂􏄯𿇽𛀀򮧺󼃰󞼁𛺀򮿶􅃑𑛯􄾲𡤔𖹲󻷕󡾯󟣿󵈯𿇼񋺔򎫋𳁠򡣠󜸾򾴅󱻂𯼋𿁀󓐑󽵲򲴓𱻓򀡌񄵀򮔹󪈀𞏱𿁮󰔵񌣆񟫷𧺾򛻶𼓁񐥿􋱻򰔬󷟲񎿩𘾼󫑏򭻓򐳋󫠟򮒫𙇱򭤀𚈏󌀹𽭱𰐨񒴲񭃘󁍸𭆁󎊑򪧅𴵹󕯏𡁡𑡓򴄤𗼧󣃚򡃰𑚎񡥮𩼯󾗱􎿏󀗶𗽯򏰁𐾰񍤎𘀿󯟳󼀿򮓹􉀏󏨅𔾠𯸁𒀯򿠀􏽿𠛵􃿰񀇾𒀏񠓻􊁰𠏺􈀐񰌃𘿠񠀉􉀏􏿽𐼠𿼆𚁀򀏷𐿐򿼅􍾟򯤓𓿰񠬁􌁏󏴄􎾰𰫽𖁐𯳿𖿰񯳽𑁯􏼁􈻏󀀀𒁑𠄢𐂏􀣾𩿟򏳾𒾰񿤄􈽯񯷪􍿐򀯼󽀟󠤌􁿟񱃽𑀟󐏬𕻰񀻸𒻰󎨐􉀐񀀀");
static const Tensor<32,24> layer1(U"󮿿򳻓򸗃􇢾󃏸򲸎񏑿򘦾񍫀򳽮񥸓󽴞񽯳󁚁񏮹򰶿򩋰󛹑򖭻󲆔󢏝򔔺񏡫򳤿񼕍󃻚񻄳󬮿󴏻񾼓񏘠򏸾򧴼􃷢񈿫󼦓񫏺𿶂񏯥𑘻񺑁𣮇򼊓󌳤𲎲𳠦񋗕󖨻񤲠񳮱򇘳󋹿𕎲􈶨񋁀𱤻񢍑󳮣񥵣򾧤񂎶𫤏񋡱𣀻󯱀󃬨򕎣󌎕򕎰񓧊񊇰󎌺񢓥񃬛􀅓󉄙􅎣𒋔񰿰򟐗񘀲𱦬𨏑􂟯𰈽𱍡񖱎񈧐𺊝򗾕񲸒𪊑󋶖򭇫𘑗𛲶􈃁𔂽􇵌󍯶񈲿󥝕𴽰񂧉񾴡񰩿񖍕󫓵𙷢𾱌𳅿񧼫񱨃򥐪󓚁󿀋񇈺򀛅𱿮󡉜𙑶򴣧𢟀񷾭񑼵𥍋𿄞􋶿𾄴񂓡񍉲􀼎𲂐񼻕󕂟􏳵󵒎򎪆􃴒󞧜󶽮󇽚󠘎󛮁􎟲򎝸󐞁󣌐𭺈򠤦𹤏󻄳󚀔򁫙񐇽񒃾𬿑񀹎񌕓𒴞󞎐󤬕󷉝񎛧𫻬󡄥󜁰𖷼󯋴𕫯𳉂􎏌𼋟𫆁􁂿󓠧򑟳󟄑󈳽󳾮󫾿􁸖󘕐󀘗􀇀񿴵𒉒󔌙𿀅񕭴𺎮򗿗􅅁𠯏񑭿𬋭𹐝󂗏󯸀򴍖񰺱𥎺񑍫񁵿𜃈򮾧񊺚󍏦􎓲򟟻𚼙𰃓󿐣򰀖𘊀򇽇񧈳񑸚񠎾򴗵񅋂𧰜𽑝𓼃񷼾򅼻􌅢󞛭񒞒񮋺򍧒򏬗🶝􎋆𣅴𱤓𕍁𯈭𮍍򱘵🸎𱜥𖓎󫈕𾇹񽇐𗈺򄀠􊫑򻌽񣖔𼯹𨲢򂃃񒾮󄜟􌊾󡬸󤊑􎐾񲌴󞸤󮁟񂨻񴎱񢯖񮿆𽻒򄚒񴙂𱏑񏢻񦲌󒜝𕌷􃜘𲽯񮑞𥏠򉻳𢙾󟻲𹺃򴏀󝽧􆱝񒊧󋪲񎘐򮱂𙫎򥸂􀃼򤃴󬲯󄡾񤶁򕇼򰫿򾩘𧈹򒢣𝉉󼷺񠺱񾸱𠩙񢵉𥂏󟷕􍍐󢸭񑋯􎫪󞇞􁧬𠕠񂬵񚿁󁄙𫿵𡏀񼎔𢀡𰋳񿜡񋅱򌀼𼔹𒶓񄮗􁊁󀩶򣨤񹗷􊮛񄭮󶰗🰏󃓩􍅗􂡞𫊳𗠸󪈃𬢚𴰳򭬘𞽪򠹒􌐀򀵃񌫂򄽙󊹔򱁔񁑍󢎁󞃿򤽄񻺔󣧖􂟷􆚻񥼥򦼡񉈃󠿦񀀳񡥄𦈔񓑐񲆜򎝆𲾓􃝿򑶬񎴪󮾂􌸳𻌒򱡰𠎬򟌉");
static const Tensor<24,16> layer2(U"򟫂󳾠񉦓󖕂🏾򽿜񎸞󃐽񐖲𻾱󷚋󻤥񧯼񅡉񏰸񅰿򊭰񫼍󸕓󣕷񗏷񪠻񏓁񵆾󏃤򋿹󥅣󉛆񸎰󑃆񋻙񊸻󒧤򳬇𗀳󅍯𪎽򲍛񋖷򦈻𪴹񃯒󏟳󌦽񴎾񘦅񋍺󪼻򓿤𓭓󔏣󂓽𮂟񊎲򕕁񌇥𵿓򎘝􏂒🺠򧨖񒜬𴼏𲶁󢸯𝊚񩱱񱴒񻘝񏫐𛇒񐄆𲨋󟀞񊷡𳛬􊨀򡀐𛐭𑣸󧉂񃓪󟕼􏧂􄽬񱏾󖗑𬃓񗇊򹻳󻿡񢞲򒇘𭍿򎩌󠸿򩲜򬦺񶓯򮪼󏮬𛮚􀋴񁰊𕧊𙼭𩔷򠫑𮸱񏇮󻷱󯂹󘹨򨆭󑸜񑥑𥁎򋛤𣸠񬳖􏃏𽀙𒁠𒚲𱱴񢮝󺐡𤇴񒇠𿋩󪷎򐠌𯷂񣮁󡌴􀠔񃰜𫭧񛖁􄴱􈹤񥬑𮅩󁺵𠻡񼨙񂺻򢴵𻊭󩾃򑏦򓇬񏐎󋃲󯵝󭧦񫋍򭯢򹸿񻯴𛳿󡜊򿴛񄰽񐑢񡌔󺼱񐬀𢶝񪙠𾣺󢭁󾫐򀤌𔈾󏒹󦌏򏨁𕖍􂻱𬇬񻻢󆎂󎯢𑄊󘢁򑠘𨅿򏙬􈄂􎠘𫳯𸏂򁴶󺁊𧡀𧌡𾸀󬌡󰴅􎨼󎻵𥈔򑘎󷶠");

struct Option{
    int j=-1,id=0;float value=0.f,pick=0.f,clean=0.f;
};
static float forecast(const float*x,float&receipt){
    alignas(32)float a[80],b[40],z[16];
    layer0.run<false>(x,a);activation235(a,32);
    layer1.run<false>(a,b);activation235(b,24);
    layer2.run<false>(b,z);
    static constexpr float coef[3][15]={{1.28f,.27f,.17f,.135f,-.145f,-.135f,-.095f,.105f,.11f,.025f,.083f,.066f,.02f,.008f,-.057f},{1.28f,.49f,.14f,.157f,-.11f,-.205f,-.067f,.064f,.069f,.08f,.097f,.049f,.014f,.034f,-.035f},{1.28f,.69f,.09f,.067f,-.065f,-.29f,-.055f,.06f,.031f,.108f,.047f,.006f,.002f,.082f,-.012f}};
    float spare=x[0]*64.f-x[18]*12.f-std::max(0.f,6000.f-x[14]*3200.f)/720.f-(x[1]<-.5f?4.f:0.f);
    auto smooth=[](float q){q=std::clamp(q,0.f,1.f);return q*q*(3.f-2.f*q);};
    float last=1.f-smooth((spare-1.f)/19.f),slow=smooth((spare-16.f)/41.f);
    float value=0;receipt=prob(z[8]);
    for(int i=0;i<15;i++){
        float w=(1.f-last)*(slow*coef[0][i]+(1.f-slow)*coef[1][i])+last*coef[2][i];
        if(i==5&&x[1]<-.5f)w-=.045f+.05f*last;
        value+=w*prob(z[i+1]);
    }
    return z[0]*.45f+(1.f-.45f)*value;
}
static Option assess(const Frame&s,const Pool&p,int j){
    const auto &v=p.a[j];int base=v.meet;
    Option choice;float top=-100.f;int coverage=0;
    for(int a=-1;a<13;++a){
        if(a>=0&&allowance::used(7560))break;
        int id=a<0?base:a;if(a==base)continue;
        alignas(32)float x[176];angle683::input(s,p,j,id,x);
        int safe=0;for(int i:{64,120})safe+=x[i]>.5f&&x[i+1]<.5f&&x[i+3]<=0;
        float receipt=0.f;
        float val=forecast(x,receipt);
        float key=val+.30f*receipt;
        if(a<0)coverage=safe;
        else key-=.18f*std::max(0,coverage-safe)+.18f;
        if(key>top){top=key;choice={j,id,val,key,receipt};}
    }
    return choice;
}
static bool feasible(const Frame&s,Pool&p,int j,int id){
    auto&v=p.a[j];auto&r=v.plan.r;auto&b=r.ball;
    if(b.full<0.||r.slack<3.||b.t+3>s.left)return false;
    arc::Track path(s,r);int old=approach210::orientation;approach210::orientation=id;
    bool orbit=kite::orbit;kite::orbit=v.plan.wind;
    bool ok=true;
    for(int style:{-35,-11,2,-9}){
        int budget=42;
        auto x=arc::straight(s,r,v.action,path,style,budget,nullptr,true);
        if(x.actor!=b.who||x.ready||x.steps>b.t){ok=false;break;}
    }
    approach210::orientation=old;kite::orbit=orbit;return ok;
}
static Option choose(const Frame&s,Pool&p,int k){
    Option result{k,p.a[k].meet};
    if(!angle683::qualifies(s,p.a[k])||s.left>64||s.left<10||p.a[k].plan.r.ball.t<3)return result;
    result=assess(s,p,k);

    int alt=angle683::second(s,p,k,1);
    if(allowance::used(7270)||alt<0||proposedScore[alt]+.38f<proposedScore[k])return result;
    auto other=assess(s,p,alt);
    float gain=other.value-result.value+.42f*std::min(0.f,proposedScore[alt]-proposedScore[k])+.22f*(other.clean-result.clean);
    if(s.left>=8&&s.left<=64)
        gain-=.52f*std::clamp(release571::value(s,p.a[k],k)-release571::value(s,p.a[alt],alt),0.f,.38f);
    if(gain>.105f&&feasible(s,p,alt,other.id))return other;
    return result;
}
}

namespace pair709{
struct Option{int j=0,id=0,run=0,kind=0;};
struct Menu{
    Option a[12];int n=0;
    void add(int j,int id,int run,int kind){a[n++]={j,id,run,kind};}
};
inline double near(const Frame&s,int i){return std::min(norm(s.p[i].p-s.p[2].p),norm(s.p[i].p-s.p[3].p));}
inline int mark(const Frame&s,int w){return sq(s.p[w].p-s.p[2].p)<sq(s.p[w].p-s.p[3].p)?2:3;}
inline void apply(const Frame&s,Act&v,int run){
    if(!run)return;
    auto&r=v.plan.r;int u=r.kicker,w=1-u,k=mark(s,w);auto&z=s.p[w];auto&d=s.p[k];
    V sep=z.p-d.p,rel=z.v-d.v;
    V escape=unit(sep+rel*4.),up=unit(V{10800,4000}-z.p);
    V side={-escape.y,escape.x};
    if(side.x*up.x+side.y*up.y<0.)side=side*(-1.);
    V dir=run==1?escape:run==2?unit(up*.85+side*.60+escape*.24):run==3?unit(d.v*(-1.)+escape*95.):unit(escape*.38+side*.87);
    if(sq(dir)<.5)dir=up;
    if((z.p.y+4*z.v.y-4000.)*dir.y>0&&std::abs(z.p.y+4*z.v.y-4000.)>3000.)dir.y=-dir.y;
    r.dir=dir;r.run=run==4?13:12;
    auto&h=v.follow;h.actor=u;h.mode=r.run;h.at=s.t;h.until=s.t+std::min(10,r.ball.t);h.dx=dir.x;h.dy=s.flip?-dir.y:dir.y;
    assign(v.action.team.a[w],joint::acceleration(h.mode,0,h.until-h.at,dir));
    v.action.next=previewBall(s,v.action.team,v.action.goal);
}
inline bool eligible(const Frame&s,const Act&v){
    return s.left>=10&&s.left<=120&&s.scoreDiff<=0&&s.scoreDiff>=-1&&v.source!=31&&reach567::kind(v)<=1&&v.plan.r.ball.t+2<=s.left;
}
inline Menu make(const Frame&s,const Pool&p,int k,int id){
    Menu m{};auto&root=p.a[k];if(!eligible(s,root))return m;
    int kind=reach567::kind(root),u=root.plan.r.kicker,w=1-u;
    m.add(k,id,0,kind);
    int best[5]={-1,-1,-1,-1,-1};
    for(int j=0;j<p.n;++j){
        auto&v=p.a[j];auto&r=v.plan.r;auto&b=r.ball;
        int type=reach567::kind(v);
        if(j==k||type==3||type==kind||r.kicker!=u||b.t+3>s.left||b.t<1||b.t>23)continue;
        if(b.full<0||r.slack<0||v.source==31)continue;
        if(type==2&&(b.t!=1||b.who!=u))continue;
        if(best[type]<0||proposedScore[best[type]]<proposedScore[j])best[type]=j;
    }
    for(int t:{0,1,2,4})if(best[t]>=0){
        int j=best[t];auto&v=p.a[j];int alt=v.meet;
        if(kind&&t<2&&s.left<=64&&v.plan.r.ball.t>=3&&!allowance::used(7420)){
            alt=method686::assess(s,p,j).id;
        }
        m.add(j,alt,0,t);
    }
    int a=kind?best[0]:k;
    if(a>=0&&near(s,w)<2150.&&norm(s.p[w].p-s.b.pos())>=1200.&&p.a[a].plan.r.ball.t>=4){
        int pose=m.a[kind?1:0].id;
        for(int t=1;t<=4;t++)m.add(a,pose,t,0);
    }
    return m;
}
inline void encode(const Frame&s,Pool&p,Option opt,float*x){
    auto&v=p.a[opt.j];auto old=v;
    apply(s,v,opt.run);angle683::input(s,p,opt.j,opt.id,x,opt.run);
    int u=v.plan.r.kicker,w=1-u,k=mark(s,w);auto&z=s.p[w];auto&d=s.p[k];
    V sep=z.p-d.p,rel=z.v-d.v;
    auto&b=v.action.team.a[w];
    x[48]=opt.kind==2;x[49]=opt.kind==4;x[50]=opt.kind==1;x[51]=opt.id/12.f;
    for(int i=0;i<4;i++)x[52+i]=opt.run==1+i;
    x[56]=std::min(3.,near(s,u)/1200.);x[57]=std::min(3.,norm(sep)/1200.);
    x[58]=rel.x/300.;x[59]=rel.y/300.;x[60]=unit(sep).x;x[61]=unit(sep).y;
    x[62]=b.ax/40.f;x[63]=b.ay/40.f;
    v=old;
}
}

namespace head715 {
static const Tensor<224,80> layer0(U"򛭘񃼻󡶃􀫙󯏲𨖾󎙻𛴿󺫁򣿍󄦓󼼊􈏿𼓐񏝀𶼿􀱲𻿔󞗓󿸨򅯰񳭂񏻦򥟀񾸱􋼤񱰛􌪹񈰊򾡂񏼂򉔿󿊨𻻣𣲳􆝕𸏺󲘁󎏡񲫀񲘖񃴆򖇜𘳙󁏤𩤅󐰁򐩀𨟟𣾂򒵻􁢄򆯥򅃦񏖋𐤿􂅰񛼎𣱛󻜾󂯶񕒺񏑳񞆿񋘆𼂹򭄳􆺓񈏿񿃃񏔉󱰾񂣀󴁦򪬫󷣪񒰍𤪲󏴺󪈿𵀫񻿐򺈴𒢢𒰀򜡣񏡆󆊾񶦋񻾱򢤳􄅇򠯶򀁅󐬶򔊾󙜒𜀄􄍓􇜦󻏫񍍪󐻆򀛀򞟆񃾃񅍬𞅗񟏷񛽐󏳌񩞿񐛤󻱋񋢤𘆱𠏾𣇤󏽚󙜾򜓣󔀞򮼛󼊮󃰀󼿇񎪻񐦿񧥛򣯥􀽓󆣊􄎰򫻓񋢳􂜼󠥀񃳂򘑣󖄕𔏀󮿌񋞍򰜼񸐟񓬅򨑣󘒷𕏆񟃯񋊴򂤼𯭑󓱄󢾳󂩊𱏎񹼄񌔧𠀼󂵁򳰝򇉳󛸌񢏋򔃞񋺎󒴼򗷒􃲘󚀓󙎍񖏉񸌅񌨥򐀼󸯽򓮕𵇣󒗅𶏂􌬦񌋌𑄼𻻟𣬦򱃳󗡧𑏎񯤨񌤮򢄼󾃲𓳪🂓󔶥𒏉񿴂񌼒򽨻򍤏򣭡򍷣󀳂𡏍򺰋񌟤򂨼󄤐󣰺򒁃󜇉􁎳񭃲񋦸𯔻򣹾󓭇񍊓󟤱𬏆𑰳񌰓🐻򚶐𣱈􂄣󑅼𐏃󸜳񌡰􁔼񲪐󃲐񙑳󓘹󾎹񥠏񌉵񠨼􎋣𣱘𜶣󆦤𣏇󖇉񋳀􁄼󮓝򣬽񹇃󘳏񜏁𕼄񌛧󡠼􇵼򱧵􌼀𯇱􉶑𲀀󶷿򠴃𠀽򑌍􄽍򯗩󶻿񟫻􅵎󀋮𑇮򿿝󴶟󐏶􄉡񾠀􍺐󡄎􂾿󱬇󗽎񁸦󵿐񠴒􅻰󞘏񤮰􋻦𺂯𷤉𘓔𮤇𫄭񩬜𤶲򋼕𾌭󎨬𩅱򒙦􈎯󪴪𛶞򲙆𛮁񒤙𿠠𳗧𩏂񾐧󫮡󯿓𻶌󒨝𦐶񲫢󂋿󾐪󪀄𑯺𑿃󐗦񪃋񿷦𴶜򏇗🆱򝷧󻶢򱜨񍴡򿟺󰽝𰃳𑋓𞐷񟾭󍏥􋷬򲋷󿃍󍏑􈿮񫿰𤄢򮻮􌫛𫓨􃌮򂚰󲊑򽈒𚿯󡃭𔁂񮳽􇋀񠤎􄀐􎫴𑄱򀓸𝂑𢋯𢃐󠃲􎹠񟀛𚆒񀐓􃸝󠫷𠃑񀃎𗼁񏌃𛾠򟰁𦷎񡄃𝃿򠰃􃻎󏻮𖀏񏓻􉽠󀰄􉿠򐟸𘾯𐓽􏿮􀏺󳽏񠃼􂻀𐄁𘿮󀋼󶼐񐓸􊃐򾨋𘾐󠌋􌾿􀯺󸾿󰐅􄄿􀘃􆿀򎼌𚻿񠳼􄾰🏹󼽿򰀁􅀰𰛺𔾿񀟾𖿏𐗷􂽿񿠊􂿀񀐃􏀾󿯶󽼯􀣸􊄀򿔆𙿠򰈅𖀟񠗼􂀿񀋿􆃠򐏿􍽠󎜋󺈂𻰣󡁫󊌮􍄀𠈡𩀿𛀥󟅮𸄍𮷰򐏧򾳜𾿗􀼽򏧶󸶭񿰥򑹗􎃜󵂔񔀕󞡡􀮹񕺾򳸛񉉻򚻱𧉿򇐦𾹲󮜱󞺠𠋶𕃠򒔛􆂑𢓿𜽰񑿯􈸟򀼖􇊯󟋮􎊟򏘌𷌑򠃵𯾠񏇻𓶯򠇸􁻿򐌀𧃱񀃥󩁢𞣙𫁀񯏻𜵯񮷤󾅰񑯼𗺡𠓳􅿡񰄐􁀯򠈅𒽿񀌀􍂏􏬑􆂠򿼋󽇠򏇻𠆐򟼈𚁿񐓴􇁰󡐉𐿠񰬉􉂾񀄉𙽟🐁𖀐𿫸𒼿𰜈􊄿󿌏񢁁􀠃􆂢󕛩𥇞򿏄𝺏񞯰󽂡𐇺􏵐񱻵𬶱񾧤􈵰򐃵􇃃󁰋􉉝񰫿𜮣񟸱𐾟򮈏񎿑󁴥󼸱󱗥𬉁𛯩𪂞𴃻󯯱񱓵𣺠𝘔𕅾􀃡𝽀󮳚𺃿󏄊𙍀󑠔𝿐񭋿𶅿򠬐􍊰􎧼𒃞񬔡􆂐󓘖󵆎񑀁􁹮񯓾񂆠󱟨􃫑𳈜󰄯񮷆󴂮򏔢𳀾󞜗𔾰񟼥𗀠򿀗󴽞򐄗𒅰𯫹􌊯􀠍𧆠𿧹󵽿񾷵􉽁𠧰𵷞󠛦􂂯񯬆𒆐񀏵𤄀𾣨􀁁񱋳󟼢𿀖𧅟𰬆󿽿󰐤𴁯𾨂𲂑򽴢𱿿󞻾𫂡񐼒𨀡𰃾󦼁𿛢𝁰򯰙􌇀󽐍􂹠𯃭𤽐񐘝𜻑򏏽𘃱񎳷𙵁򠨆󬾁󑃿󾽰󠐒𗁀𮛵􊀞󟗶𜇟󿓷𙿟󟛮𔺰񀇾󿿟򠟪􍻠񐜎􏿟񠜏􌂑𯬇󸄏򠃴初񟀃󴽟񏋽𞂯󟬈􋅟󾼓􇿟񰌂󸽡񯏸􍁠𪄅􊿿󯐊𒾏󿫮𚀯򰓿􉾐񏨅􇄀📹𐂏󠓴𧿠񰟸𙽟󟘆􇀟򏿴􈾿󐏽𔾰𯸈𞂏򠃺𒿟񰜌􄂟󀔈𕼿󀀈𕂏󯤅􌂞󠟧𗼿􏳧𙿐񿣸􆽯񟤅𖹟󀤅􏁀𿠈𓿠𾿺􋿯􀜏􂁯𾻸􂁽󿼀􅿏񀟷𔾯򠌀𕅠񟐑𦁮󟴄𕇏󞧸󹀿񟟸𕾿򐘂🽀񮬁􋁯򏿲𛾿󑀌𛹐򱏷󲀐񐻬𕼿񟗶𨽟񝿾󿂎񏛜𗾱򁏲􍻠𿧾𗿿𿤊𕽿􀘙􈿀򠇾􍿟𾴑􏿰𭳼􊾾󐗶𔽏񏫯𖀟򿐁􈻐𿸋􅾐񯧾𘁏񰻼􏾀🯵􎻠𿸏􁀯𿟼􁽎񀬐󸿐𯳰􋃟񏼇𐆠𯼂𣀟󐣾􈵮󢗿󕾲󀷙􊻭񠟅󻪭󠧊𧆍󲄋󦴰󀌘񚻡񍠦𣆮𰛶􎆡󞊜𵴽𠇲󟳎򎪸򴷝󠜆𒻀򿗨󪁣𰓴󹮠񯯣𔽯񑬋􌾿򯨀𓿯󏨇𗿐񿸀𐿐񰔂𔿏󰬀𑀰򀜅􇂯󀗽𓀰刉𗀟󿴁􌂰󀧼􌿐񏯿𔾰󠇽𙾟򐜍𐿿󀇼𗼟󡈅􄿐򯤁􌾏󰫶𝂐񐌃𛾿󟳷􉽠򟰈􏾠𯸋𖀯󠐇􇁀򏷹􎀰򟰀𑀠𠫹􌿾󀓾𗾾󐌀􎿟󠈋𖾀𐠄𢂀񐓴􎁀𰸅􃀠𿜁􊁟󀘆􍀿󟴄𘿰񿸀􌽰񠌅𒿯󠔄𕂐񠟽𙁯􏼅𒂠񐘁𓀿󯰀𙀰񐔀𑾐򠏸𓿟󠠂𙁐񐈆􍀀𠜁𓾯󠠀𐀀򐛾􁀿󿧽􍀰񏔀􇀠𠄆𒿏򐛹𔿀𠌃𐀏򀏼𐾏򰓹𕀏󯳾𝿟򯼂􎿿򰗽𐀿󠻶𐾟󀠇􌁏񰇼𓀰𰋿𔃟􏿻􊀀򏼂󪻾񟼄𔂑󁈒𑽰񀇿𛀭񯿯𠿠񠰈􃽰𐈓𞾡𡛪𮄑𯀍𞼐񯳗􉅏񰣮𗂁񰻫𤽰񰸃󍻮𰷺󟇏񰄨𓂁𿃮󿁞򎨐􇁀󀃪􃂱񰷼𑀠𠗹􏹯🨋􆁏󰓼􊂰񢇻𙿐𰠂𢀎򰏭𯁿􎃙􎳮󿛧􊁟򾿿􀺀򁌃𑄰򐴅􎾱󠠃􊲰񒻾𜾑񐿯󙾿񑧿􋀿򾳘􋅡񽼣􆁐񐣻􁂁񏌊𕻐񀈎𜁡񞼅􃿮񿌀𶅐񾧺󭀐񞟧𤵝󭋤🿐񮧒񔿰󂡌󵄿􃄄􇶏𒟛􋅱񾏔󲴀󭻼􅁐򡤀𙽀񰗱􄀰򿼌𤃏􍟴󺺰񿨛􆄠𿛿􌂯򰔝𙼐𐿠𕁯󐻵𗆭񞌃􇼏󁳳𤀐􀐍𡅏𳜖𒷰񐰆󢼁𯗥񂺢򸇙񴏚􃤨򪓆𚉂񐗐򨅁𮠒񬠿򏛝󞷗򭁏𲐙󻂴򭭁񈪈𤜾󖬃򕸼򏩐򓿜򅂴󑅜󡠓𥌉𰹨𢴫񖓇􇏪򺟲󩐭𓀿𐫹𧀀󑈦󺿡𾻿󪇎󰘒􀀠򏨐𑿀򟼃🅱񟛯􄾡󀌨􉀀𢐗󺺾򁷹𭾐🼝􌽀񯿴𢁰񑬏􃻰󯼈􉌰󏛽􄽐񐌃𒃯󿷼𢃟𰸟􀽰󀨎􊼑򎼅􊂰𞐃􍅠򯏻𒺐򠫼𑁐󏯻􁼏񐠐𕃀񰰀𒾒𐜜𢿱񠴔𢾐𮧼𔼰󀧾𓀀􀿿􊀐󰧷𒁠񿯳􉅏򱿲􎾁󀌂𶀿򐘆𑀐򾋯𹻰񡋹􎽰򁔌󽄑󮫱􉻰󟧾𛼀􀐈􃸀󿛢𘂁𠇱𞾒𾓽𰁀𮻺𚶰𡈏􊀠򰠈𵅐󯠅𨄰򟐗􅂠򐳫𢄎󱘘𓂐򾨃􍃯񰔈􆼟򰃵𔁑󀌚𖁯󀈽𔼿񾄚𡿰󀳥𥼏𰼍𨻾򯔌𷾀󁟷𓀞񞿹񉆮򀈣񒉃񒨮󢾐񥼯󻵓󵾁􌍭򣳿񄶚𳿱􏹯󋼋񕸼򀫐񊈒󱫴򑾀󏏷󳪉򵬧󵎮򔈀𱼧􁼏󍫂󸆂􇮣𼨍񊉑󪇷𯷫񝐎𠿟󿛹􍾀𿤂􏽿򐈌􇁏󟼑􎾰𰳿􍽰𯼂􆽀𠌇𓀐𰜄􇁿򰄏􀀐񐴂􎃏󏸍𐾰򠐍􍁐񐌄􌿰񐏹􎃯􏗷𖿀򐈁􍀟󀠀􍿠񟸁𐿀󯤄𒁀񿰌􎾰𠜀𖿐𐀅𑁯􀔄􍿐񠔂𐿀򏸃𕾀񰗿𒀰򠐁𕀐򟫷𒀏򰤇􋀿􀈂𒿯򏼅􋁰򟳽󪾟󿴏􌿿𠘐𒾯򟯸𗸎񡃑󹿡𿼎𝼿󐰙􌰰񾴆󽸎򠇺𓆰𮓥󿿟󡼏𲽽򟧽𧿀🨞𞁁򀋢󯃏򯌈𑷡񎰒𜂯󰳹󾼾񱫿󽁏򿬀𢁞񁔑𐷱𠏥􃁠򞇿𓶮􁋷𛾱򐤢󽃀𝟾󮁠󞐩􇇠󯬂𝲏򢧶𗉐񞴝󿺲񱯼𔾑󀿴􆴿񬄎􏂀🟭􌇓񑆯󚾑򎚁𷸲񼫧𫈍򲉍񓹢𲧛𡠟򮘖𗠑󓷬󪻛󽜖񨋲𿛳󶂹󁣓򾴯򡱊񠸢񒘅𰲟񠼟󥼢񴙟􉶐񻗓𷅱񱂁􏿞񯘅𐼿񿈇𖽟򠈈󽾰񯰅􋂯򰈁􇼰򿳼􌾰𠏿𓾠򀨃􉁰󀔁􊂀𡋲𕀰𞰋􅽿󀄇𜁟񀨌󿁠񟳲􌀟󑏬𒾀񰨄􅀿򟟸𒽿󏨊􁿰񾸇𙁁𠌓􎿐񏷽𖀰񿟹􆿰𠋷􍁐򠈃𜽰𯰈􋁠񟫺𛾀􏔄𛽰􀣼𑀐🻿𐾠򐇿𑽐񀏺󽀐􀄀􋀑񯨟𢄀🴟🹽񠌌𢳿񂇙󽋟󍀓􄅲𱬀𞾐🧻􆸰򐳶𒾲񁧼𵀐򟄊􄹁񁏺𭻎񟜤񊺡򯟻𝄡񠇕􉳯񲇭󿂐󂃻𹆝𯔓𻆁򡟼𔹍򣐁񉰑𑗟󹼡򱇵𵆯􀟳𡾑򯨈󽀰󢔙󼿰񟸧󿆏𞤌񂿁𯀂􍅱񍨑􌱲򽣭𚿱񠧆􌽽򎃻𝊭󱛵󱚏񼸑񗼍󵓓󫄱򎏽􊏊𭸊񨫁𯷥𳌲𝯹󽸑񆟧𛭂񏤻𕫞񢈝󉤤𳅅񈯴򑄼񳆀򳗽󍱮󜔉𣾬򒌚􇈷𼫦󮐓񚷨𓽟𐀇􏽰򟯺𖀯򠌅􂀰񰻷􆂟򰤀𒀐񏼉𚀐𿔈𖀐񏬄􋁀󯫻𓃰𰠁𑾠󞠌󻿯򰌈𕃠𐀅𒁱񠓮􅁀򑗫𗀠𐠉󾾯򠃾𗿿􀇺􍿰􀄌𔼀񿨐􏀀񟜇𕂀򿠆􎾐𿼅𒿰򯻵􈀯󐟸𕃰𐿱􏁐󐤌􊁑𠫴𜁠𠘍𕁐񀌄𗻰𠼆􅿀񠋶𔁮𼔟𝽰򟰝𲻮󐀞󾾀𢫶􄆾򼴅􎇠򰄕𴃰񏌚𛾑󟓾󰸡𾇚𡊀򟇪􇼞󐋉𴿀򰸿񁂐񁠗񃇒򞯚􄶠𴯛𸀲𮴠󳂽🏫󊀎􎀷𩂰󺷶󽃫󠝑􈿼񼷠𜼾񾌙􃼲𮼀𪅱󠣽󣂿𿼹􇔏𐈀󉴞󐰐󬃀򲫷񏸬󿜲𶃠𡰆󃶁𥇗񈁁󏁕񍌤𽖚򏼭񳔵򿙗􎻔񒕇􅔺򏇍򱅿󽟌񄇷򒏁򲤺򱲖󼡧񰻝􇾭𢆀𫉿􇿁󆔽𣀾򧽺򂹄󤰂񺿐򎵿󻡓򡃽򭄟񎡥񝵓󮌄𣼯󁛿󱺏󮌒𮇰󠇟􂈭򮼐󙱿𜷾󨸭󰓝􂵑󭌕󜼯󐘺󸇢𣌌󬃡󐈺󢉢󏋬򗄝𻮔𫽀񬼁𓽒󭸦􋂽𿨢𰇕򁬓􊻿򟔋󱁰󡅀󼎱񰷝󋋀򫰆󵎀󀸤𴵐򿫪񢺁񀧪󠇐󟑁𧕒񔻓􋐦󁴌󇄲􏘚򭃟򬚑򑇯򝀩􏙡񻦭󧿬󁠭𲼠򟐇𗾰󐸝􇻭񰋱𥾁󏣧𘿏𐨍􇼎󠨆𙸎󰄀𒀢🯽󼻱𠠌𝆮󱄖󼆳𒌅󯁿򐬯󍃞󼞿𼷿󮰁􎇟񏴚𫂎󀴤񢌳󬁸󝂍󟻰񣄏򡣤󵱍򟛟󋃏񏽆󳲠򬓦񁆝򭃎󝔉󄏌􏲎􎆯񣅚󞦬𚼠󘇼𔱯򠳺󎺠񝰅񂃰𶳿𕃀񞽂񍬠􃏾󜼾𾀔󹂲𓞬񂈮򂲵𛸿񾛼󹸒𴟲􉋢򒴰𪆂򞇭󶇬񡇙𥆰򠒸񎶭򬛸􉰮񾶹𨳬򽧆𼃂򀠀􉀱򿔵𑫿𭄉󻂁񡿠󪂝󜋅󻽞򣿸󹁯򾓺􆌐򁧷􇀑𱷘𝆹𝅥𝅯򏠁󯻢񡓑􈸝􀣬𐁟󮣹󧱰򮟻􄂝򞄉􈶱󱟿􁆮🐁𼃿򾨓􁪞򤗤𛃞󐛰󥻞􂀆􏂲򑷖񖈰􃂻􌫯󍀋󸸠񰓸󭄢񣬷񛅂񍧺󑆞򏓡𤇱󯞻𺅻􍷳𠱬򎯁𬃽󠳻󵺡񑔅􃾟򱰑􎂏򐣳󨽠𑧹󶿏𡋽𲁿󐧊𲃱񐿦􆶟􀔝󸺐𢧬􇊁󂔓𿂂񎧮󯿝򐜋􂅑񾷦𜿮𾿰􊴝򿼏𦇐𑟶󻽣񯼌𘾡򑄇𗸏𐏶󰂟󐻶𒾞𿘃𕿿񯜋𭿾􏷿󾽰󰏰􀿯𠐏󻆁񰛷𔄠󿨂𖅱𐣹𗻐󯜄🉯񯟼𐸯񟏧􉀯򀜑𡻟󀏻􎄑𐛲󾷐𲇙󽽠󐳻󶆾񝸌󸀞󝓛𝻿򯌅𘻞󯋨🀠󿿺𨳯󿿺􁸾󱓿󴹟𰋴𛂟򰯻󹿐􏳾𙸮򎃹𽻭􏏾񫁿򃁅󆂟򢻲𞿾󑗬𩿡񟓮񠾱򢰉񇅿󱧮􄃯􂟚𖂐󐸌󿅂󐔀𰻎􀤣𵲀񠇹𩼐󟇢􉂲𰡜󱁰񰸢𞽀𞤬򸊿񞧰󧿒𰇂󵹱򼼅𡹱򿴍𣾾𒈕𣸐񝰳􏃾𿷝𰾄򂌋􉏿󞬧𕄰󟼅񆼮򞬂𛋏򟰢񥈍󟳡􈷞󎫼𛌰󞐚𲽋򏐌􊉞𫣲𤌱򕗏󾼂򼸣􋙁򚘯󒽱󀵅􉿁󝯩𕾿󠬛󪁟򰰈􈆰񐋥𙽰󑟷𛃠񯻷􉼰񁇳󸾡򁏻𗿯𞧴󿿂񡐁􇆀𑧪𘿰􁴎􄻰򞏑𵼠𞧹𐺮򰜂𕄰🯭𫿿􁣮􂂰򁄔􍃾󰔄𑀱𠫬􆼢񀗬𝅿󐷫𑾐񀠊󼅠󠬔𛼟򰜭𛀁𑤖𢃑򡀋􎅀񀈢𖻡𠋬𩽐񯄃􄾞󯋻𮆏􀟶𱃟񎨅刟􏼄𒂠򀤑􍅁𐯾𗀰𯫲𓻯󟗳􅽐𠟼𜀏󐇿𚻱𞫽􃃁󾤅􅂐𠰄𐄁򠣼𔃟󠟫𙂏򾣮􌻠򀟻𩼿񰷽𛆎򰿮􎀐񟓷􊁠򿜄􆀟򯔓􍿰񟯮𚃀񯫷𑆐􀨌􄾏󏬀𨁠򀷧􌁠𯜐􍿟񀃳𒀾􀻼𰺐򏫛𛀐󟿲􂾰𐋻􍂯􀨈򇼅󯻔􇉜򭵍𝻐𱡊􇛕󺋴𠷣򁵍􀅭񄮹󆎡𝿉𤳧􋵠𷸽𱉓򝟰񧈘𮼑󴝿򏏬󖈱🿡񓐰񁾰񁴕𚀡򝴯񉂡􄣝󺇍󩯵𞲂񐔰񳄗񏖼򕻼򁃱𱉼󍿺𪃿򐉔񨸽󑲹𭠝򻠰󫅰򅆋􏸱󟐄𗍂󱨍􀿎򛚁󔷸𡌈󍆿񯌅󸨺󡷖󨰜􍏺󪆏𐸅𢂀򿷰𡿿󿔀󿁑𱃪􈾑􀜄􂽯􎛾􂾰񡄏󽶿󿼑󬈱񰀘𗽏󎨄󼻡󰬗𰃟񡃶􇁠򀳿𠁀񑏿𙄱񑴐􋾿򟀔􂽯󐛹𜽐𑨁􊽰񐿿󿾯󯠀󸀯􁜄𙀯󿏯󹇯𾷸𸿠񏗰𐅿򐏮󵽰󰟰𖽿𯰜󯁱𿓰𐾰򐌅􌼱񏻻􊼐򀨔􀂯󯿻𐀯񟧾􍾿󟈁􍾀񀋾􋀰񠧹𕀿󰋽𒁏􏳼𔀐񐀄𔁏󐀄𘀿󟛻􏀀񠣹𑁐򯸆𖿐𐄀𓿯󟻹𖁀򰠆𘽿򠔁𑾿󿷻􍿟󏠆𐿯刞𔿿󐌄𓁠򠄈􍀯󰐃𑁀񐘄􌁰񯼂𗀐񯴀􎁏󠔈𑂀񰤂􍀠󰇾𗀀񐜀𑀐򠋾􏀠𠇿𔿯􀜃􂿰򀐂𢾎񯴉􈼢𑬖𒻐򰣵􀼠񠈌􋁟󡨍󼾎𿐖𚿿񿤅􈻯󏔒󵃯񐋳𣁀𡗳🂿𰬰𢽀󯼄𔽎񟨒􅃐񐌈􊭿󟈆􇿿󏻒򻈬򝫳􇾄򮄃𩃰񎋻𜾡񢄂􊊟𞧦𚾁񼴛󕿯􁄊􂵡􍴂󏎏򝜍󭱾󠏒󤻀𬼉𰽑𠤜󦈞𮸏𹽐􌷛󿂰񤃵𘃡򭌔𣺿򟫳𜀐񱈖𕀠򯿶􋽏񰷭󿽠𯀉􍾠򏿼𛀰򐌅𓁀𐇵􊿯󟼋𗺯򠳵𐀯󯨒􍽿󐋷𖿰򟄉􍿯񐏼𞇟󠤄􌿀񏠁𚃰𯷱𝃀򯄀􊿯򯌀𚽏󀈂􈂏󯰃􎆀𿿶􀻯󏻳󿿯򯫿􍂰𿠁𔀿񏣻𜿱𿳽𑼠񏤁􅿿𯻸𑿿򏧴𕿯󀌃􄾀񯣼𤃡񠨇􌿿򰃴𒿿򯨆𦃑𿏻𨀠󀟿􊀮󏗾􇾯򟔄􄿀򿌁🽿󿈁􀅡񾰄󹀐𾿷􋃿󡏾􈁿󀏴􉾞󀃬􇻐򠈄󯾏󏔍󾀟󀋼𐀰󰃶􎀟𠟴󼄮󐫶𙾀󏿺􀾐񯼂𚆟􏜂𬃯𿨑𜀟󿼆𞽎񟼒󼀮󎿱𕃮󠼋􂾀񀻼𛿀󰃰􊉐񀔊𜿮󀟵􅼿󀤇𑿠򀔍􆀰󏬀􈄐󠻱𐽰򐓴􅇰𰠑𐄐񯟶􄿟򏣹𢁠򏃴𥼾񾟸􄿠󏠗󿁟򂛮􃿯񐐒𦀐𱌀𘀰񡌁󷁠򿷼􇾀񰟱􎄟񏄂󺿯񐫶𓀰񑏽𑽠񰬂􏆏𐻲󷀟򠠉􉾟𡋿𔹐򟘀𔾏𠀄􊃟򿏷🁞񀗮🃰񟇷𔾿𠻷􊾀򀔇𠂐򀏽􀿠􏣾󽽿󮓩􃾰񐌁𜀐񐇶􉿐񠨀𐾟𠈁􄁀񏫷𛿠򿼏􅺯񀬔󻅡񰄉𖄏񠋶􈿐񎠏􄽰򐄆􃽟󿀃􌻿񿤔𣼿񰔄󸿀񁘂𐽁𰟿𧁐沿􌄠񟻵𑁐𰘇􇽰񞴈𗁠򀧽􎂐🔊􊄐󐣾𜀏󰔆􄿠🐉􉄟󯨃󼼿񰄆􆿡🠂𑁠𠳹􏽟򐀅􆾀𿣼𔁐񞴏𜁠񮓹􅾎󿘎􄿐񑏾𑾠򏘒𓁐񀨙𓃐𿣯􋁯򀘌􌿀𠃺􏀎񿻷󾀐򿯬𡂀򐘄𑂏􎿲􈼀󿼋􋂯򀓾􁽯􀜈􉾠񏿺𛁟򠀆􎇐񯜚𔁿󐓵􌼀𱔄𖾐򀸀􉾠򏴅􆁯􏬔𖄀񐿹􍁏󰈄􇃐󀏼🻡񀋶𕿯󟘋𗽰񟗿󷾀񯬄𘿠񰓺𓃰񰴏􇀟񯏬𒻿󿫹􏀠񠐍𘂟󟼅􌾠񟤄􎂐񏯺𡿐񿸂𗀟򰷿𔾐𠄏􎾿刊􎃏񐗰𣿰𠐂𕂰񏳾𖀟􀟺🻿񟯸󾀠񎠎􍿏񐗳􃃰򑈕􀀿񀤄𘿏󿐁󿼠𡇬𕂐񰈉󾾑񀔇󼁭󠤌􄃎𞬄𝿀󐧼􅿟񏣸󽁯󁏴􅆯򀠊󼾰󟗾𒿯򯏸𓾿󠜀􊀏󰈆𐾰𿬁𕽰򐠀􎾠񟻹􄽐񐘉􅽟􀬅􍾿򏼄󾽐򐷿􏁿򠠊􋾰󀌏􇀐򠃵􏀰🬁𐀟󐇾𔿰𿯹𒿟󰻼𒀀񰗾𔀀񿳾􌿟󠈃𑁏􀏽𕿐🴆𒁐𐃼𑁟󿻼𖿀𰃽𐽰񟟽􍿰򿫻􊀐󐇳𗿟󰤂􎿟򿰊𑾰𯳿􍿠񏸆󿁯񎻹𞾯􀨚􌀏􏓽􋿟󏿨􈀐𯔇𠁿󯿳􄿰񰏭𐀟󠬁􋀰񀔀􁺰󏜊𠂀𡀃􏀑𯼉𦽠񀀀􆀰򯣽􈂏􏣸𢂿𠘄𫿟󁃼􈀐򏧶􎿀񀜏􇺀򀘆􍀠𿨀􄂟򁘄𤀿󟷽􍽡𐼁􊾀󀀓𝄏񰨀𠾐򡌆􎃀󀐂𚽰򮿽𛽰񀔆𓀿򯤂􄼰򠀇􁽯􀟲􍁀󑀃𚄀𿗷𖁠񿗶𗼟󀬅􎂠򑏺𓄐񏏾􎃠񰤃𙿀񰇰𖽏󿋶𚼟󟫽刟󯓷𕾰񀐁􉿟򿤎􅺐񎰅􆂀񰜄􈁿򎤎𑾮󯯽𓼠򿜌􁼯󀠈􏃏򠏾󺼰󏰁𕁠𰐇􆾟񠼅􅼟򀇲𐅟􀿾􌾀😃􆀠򟸋𡼟󐠎􌁐𠔁􈁐𑓰🾀󰏿𡀟󯛮􅀀򀀅󻁀󟬈𑁀󰗾􄿟󟬁􌁐򀳻􏿠𰳸􏂏󠧹𗀰𿏼𝼠🷴􊃱򏛸𓀑𠧹􋿯󏷼𘾏񿿽􇸟򯄇󳽰򟴆󿽱񟫹𛀠🰏􁀏񯻻𜾞򁋥􈿀񰸇𢿀񰓼􌼟󯫵􃾯򰟼𔾟򯘑􅸏򏐆􆂰񟔜𡃟򾷯󻁡𮫺𘿯󏿷􆁟򎴊𢿟񐬀𝆯򠤀🁿񰠇􋿎𰄉𙽮󀔇𔾿頋𓼀𠀄􀷯񯄃􁺿󿠄󼽾򠷶󺿠􀻹𓿱𐰗󽽯񽼇𚾟𠠀􁿮􏠅􁀐񎬓􇼟񮰏􇽯򯛻􉿯񟤀􍁀񀓻𓀰񠓱𓿯󯰀􊀠𯫵𐂿󀌁𖂯󐫸𗽏􏫾𑾀刀􋀿򿷵􇾀𰓻􊁿񯔃𕃀𰔃𑼟󠀇􉀠񯫺𡁎򠤈􊽰𾰃𖾯􀌋􇾀𐣴􆁟򟜀𚀀򏫺𚾐񏨋𜾡񰓼􅁰񰈍𔅟򏸄𝾰񯬇􃾯򀔐𜀟󐔀𙁡🧳􂀀򀯯𔀠񀴊󿽟򁬍􋾯󱀃𮽰񟫰𜼰𿬌𖿿󯓸𓂐񀄕􎁐񏘋𒃐񯳶􇃠󯳾𣀎󠓮𐽰𰸏􍂱񟤇𓀿󏏳𒁯󰀖􉸿򽻺󿁿󑗺刟򟗿𕂯񱄎􊿿򏿹􍁞󟰉𕼯􀴉𑼰񎼄􊀟򠓹󷼀򿨄󾁰񠿸􏼟􏳹􎃠🸝𡁟񏌀􈿠򟴆􍁟񿄐𔀏򯄇􍁏򯳿𬅑𰯪􌿀􀀂􊂯򠬉𓿠񐣷􆃟􎣬𣽏􀈄􄴰󯫽󺀐🬅􉽐񐨝􍾁򏐊𠾂񾯺􇽰񏳥𦿠󿿷𖾿󯋶𛵐󠷫􀿰񿤈􍁏򟤂𖀟󐏯𓿿󟿻􉽟򿻿𑁏򰇽𘁟󯬃􎾰򏤉􇿠󟻹􊿠񏷸𐂐񯻻􎾐򠌊􎀯򯓺􋀯󐘀𔁏󟫺􏿏󿫼𒁠񠈅􏁐񐀊􊾠񟫹𔀯󠘂𒀏􏼆𕿯􀏽􏀐𰈁𖀿􀐉𒀐񏼅􋿰񏘀𒁐񿻿􌾰񀋽𓁀𯼆刟򠛺𓿐򏯴􉽀񀈂􊿐񯴂􈀯󟜊􏿀𿷽𓀰񀘄􍁀𯰄𔀿󯯻𓿰𿿽􊁏􀄄􍿰🰅𔀯􏰃𐾠󀈃􊿏󀛼􊀀񠀅􏀰𰐃􉿠񏫼􎿀񀋼􊿠𠌂􍀏򿼉􇾿􏳵􎿿􀌄𒃏􀌄𗀯󿳺𐾐𐗻𑀰𠀀􉿏󀀄𓾿󰋽􍽠򐋾􌿿񐛼􇿠𐋶𓿰񰠅􊿟􏤀𓀟󯸁𑀯󯰆􎽀餩􈿠񀄅􉾿󰗿𔁏󟻻𔿿󠓽𖿏刘􍿯󠃼􎿠𐈃𑀏󰜁𒾯􀛾􋀿󀀀􋀿󏿶𕁀񏴁􌀿󏨄𕂯򿻾𔀿򰐆􊽠𰗼𒁐񐠂𐀐񠛿𐀏󯳾􎀠񟸃𑀀𯿽𔿐𿻽𑁏󀃽􌿠𰌂𓿟򰌂􏾏򟰆𓁏󠋺􎿰򯬀𐿰𐈄𒂠񠧿􎀀𐔄􌀠𠣸𙁀𐐀􎿰刉􌿰🿹􋿠񯬈𑁀𐋿􍁏󰃿𒁟􏼁􏀐𠐀𐿯򰋾𐿀񟴇􌿠𐏿𖀯􏤀𒿐񰘃𓿿􏻻􌿰񏻼𛀰𠛷𗀀🜀􌀀🴂𐽏󏸁􋿰𠤅􊿠𿧾􌀏󠄃𔿟󐃾􋿰𿨃􎂟󿠁𗿰󟤆𒾰񀃾𕿏󏸆𕀏򰓽𑽯􀔅􉀟􀓼𗂏󐗽𗿿󿰄􋿯򀌄𔼰񀏿􉀐𿳾􎁿򿻿􋿠𠌃􏁰񠛿􋀯󿸇𒁠񟤃𘁱🳽𑿐򯤅􏀟列𙀯󯳸𐾯􀇼􈀰񠀃􉻮􀯲􇾟򏇷􈾀񏸃􉀐🿻𔽏񀔉􏾿𰀅󿀟󿴇􋾯󰠆𗁿򟟲􄼰񀧽􎆐񟀄𓽐򀤋𕿿󠤃󼿯󀸆􈄟󰸌􎿰񞸆􊿀񀧵𙂀𐄇􍾐񯣰􈿠𿳬􂾿󟀊􋾠󀈀𚁀󟯴􁁠񀃵𓿀𐌃𜹮񰋽􏀯񰌔𗾿񯳲𔁰򯇻􏿐򰘎𗃠𮳵􎁿󐃽􃸀􍳹􊀼򭷽󴿽󝘁𦎯򁨈󾽎򱘣􁁟񜧯𘼐񐀑󩻒😛𱄰𲴒𒅱񢋳󿺡򎰻􀽜򟻶󸀁򏇢𨁍􁬁𓿠񱃱𑁰򝨡񒦍𿨗􂂠򎔓􃂱𝬓󦔱򑇜􅄐򳘃𚉰򢤌𪅲񏛾𼊁񐗯􉉲󲷥􂔃񅌀𕴄򟸏󬃛󐴝𧌲𾸗􏃒񏸑𹿱񞛵󚈐𯈶𹭯򾇸􆽋򢈡󬸕𙘦󒃟󍿙󖰕򾜅𧼡􈘍󙋰񳋫󻶞󋤫𾰾򒮤𕸧񢃎񯃕񜣜򯐎򽦉𭽚󃑆󔓚񀼿𬹬򱚦񋽬󛼱􉴝𽠗󚷁󟼂𑾟󼠃󾈃􂛝񄁯򛇡􍺠򮤄󹂱񒟥󯷮𾌠􍿏󍛀􊻢򑌄𫌒򒃭󒹢𜦧𵅟񑘛󼊯񮀻󷽒񋔀󴾿򞌒񁍷􀃌񇩐򶴘􋹱򿠧󳕙􁿳𥈀񑚦𠀳󀷅􊴲򀾏񆀮򵹎𕵎󘶭󫀒񔴘򩋑𜜊󩃣𲀂񓹦񾋭𲽍񜤑𡠛󀚁󅸂𲨻􅄰񐇷𗿯󟧯􃾟󠳯𡽟󰤋𔁏󠘄􎽿񐣻􄻏򐯴􂽯򏄃􏿏󯐅􎼏𞳿􏁮򰣶🼯󠃿􊁀𠃿𔀀𿘕𓁟򯜎𒾯򯣸􎁠򰧽􍀟󰠅􈀯󀃻𕁀𠈄𖿠𐀃􎀟󠟿𒾰񀗽𚿠񏸅𕀀񏸉􊿐𯜆􌀟򰯾𓀰񠌃𒂐䬳𘾰𐄋𖁏􏬆𒀿򐃻𕁰񯳶𖀰𠀃􄀯󏼂𜿯􀗽𕿠񀌄𕁐刀􁁠񀛻𛿠񿴀𓀐🼅􂾰󿬆􏁟󰬇𞾰񀓿𕁏刞𛀟򰀄𗽟󟴄𑀟󟷺𖀿󐯷𖀀񟳼𓾟󀧸𖾿󿸁􍁀𐘄􊁏󀨅𒿠𠈀𑀏󏸂𔁐񯻿􌾿󏴃𕿠𠗾𖾐𐜂􉂠🻿􌾐𐘈𗂏󿸋􌿯󯷸􉀐񠘄𕂐󐰌𖾠񀃺􅂐񏬆𓀀𐤄𒀯􏨆𔿰𐘇􈂏򰋺􏂏򯤄𕾯𰬂􊾯򀈄􇿐򏻵𖀠𠃼􈾰񐀅􌂐𠐄􇀀񏼃𕾐󠓻𛂯󠤑𞀀񿷻􃾯󰔁􃀰🠋􅿏󟣴𜾠񿛵􃁰񰧺𕿏򰸉􏾎􁄃􍁏󟼃𒀏󟻴􎼱𯐂𜾀񯼎𡄯򰈉𪽯򿼁𓇄򥛭񕂮񷠳񗄐󠅕𑔕󽰘𒌓󛜵󥗑򡲥𡇟񪞁𰿑󼍿񰍃񐹿􉾞􆍥񵫯󒑏򊟱󖵏񁪏󰔣󳼎𥘡񌙟󛬾𡫴񳢭𚧰𭢱󀠗􈛼򦽵󡪭򑺍󥆁󌹀󩺑񰫬򎉧񘍫󁝏񩶩𽶶󢟻󾮋𠁌𨻯򥄃򍀖󧵼󊞈𝇜񀸻񂷚񰔛򑧬򡷼򞎞󜫘󏃰󯟳𯃠򿓧𣀿􀳳𥄰򠷯􅂡񡗶𐿏󎘋󳽠򯼌󽺟󯓰󩉿󟏼󻁎񮏿󸄐񐠗𲾰󂄤󻂟󏠆𭀀󎠒􇋠񓗶󼽠򠀖􋸰򂃼𝾁򰨇𸿠󃀊􍻿󠟳󯃀񏨂􍼐񰏹􃆏򏏹𵼀񟋢􎆑𐳿󺻡𐛮𛹯𮨡󳽠󯋯𜻟򰇸󻽡򀟶𕺰􏨋􎄏󿳹􋀿񯳻􎿰𿧺𐿰󟨆𔾰𐃾􎾰𐇿􊁏􀔃𑀠🸇􏂠񠐅𒀯󰈁𔁰𰃾􏽿󠌃𖀐񐓻𔾿􏻻􌀿󯻿𕽏󏻺􌁐𰀆𔀀𯴁􍀟󯳾􎿿󠈀𐁀򐄆􍿟󯷾􎀀񿸀􏁀񀈃𗁏􏴀𑿐𿸃𖂠񠘂𒾠򯻿𑀀񐐃􏁀𰀂𒀯󿼂𒿐𯼅􇾰𰄃􎷟򎷗𙾂񏠝󰿂񯔍􎈑񡗪􇿾򾗠𗾾𯟺􇻿񏔎󿄀𽴔􀃎񠸗𩀒񀫱𕽐𠨢𒿀海𸽠򠠜𒿞󠴋𗰎􎠉􉀠􏿜􊅬𞠃󧁱񱣮񂀾򍗰􅇑򯃧𸁿򠯼􋼐򜻺󅽂𡸔􍱾򰠍󎈡򍠜󮽍񯓴󥺮򡘗𥹒򐿮󉆞񰄐񈁎󛌌􁿁񔜐󘼰򍜇􌾀򟛰𑃟󯔕􍀠񿓹𓽠𐻫􈁀񏏿􊼠򿸎𒀰𐄎􁂏񀟻􍾠𯿶𒿟񟿼𗿟򠐎􊀟򏗪􆿰򿴋􉁐򿸇𖅏򱃹𚀯򠨇𢿐񏷪𖂱𐨎𔽏🣾𜹯􀛰󾾰񿴉𐅰𐗼􂾀񐛻􏿏󟧼􉂠񏬍𘀠񏛼𠿀񿐏􋼐򟠋𔾰򏃼𜀠򀴈𔺀񠬂𒀰򯧶𰄠񿼃􁽰𝯩􈂀񡀇𢀡򐘂𦀀񯋲𙂟󿬃𗂮󏸓𠾯򏳹𑾯𿷽󾅰񾨒𓾀񐓛𤀀򐳲𘀠󐬂𘁎򯤃􅹰򡠛󱽀𿰈󸿟󁋼󾁐򟰁􎀮󿫧󼅏񟯬􋀰󁜅􆾰򿣿􍇀𰔗𦀿󏔐𠁠񐰍𓽞񏄔󷻮𿏷􇀽򯴃󻾯񰰅𝁑񁣬𙄀󐏵𒾾򿯺𦁮򯣷𖀀􏘍􂾡𞰆𑃟󠠅𞼰􏃵𛃐򰌈𔿀򀼇𖾐򟣹𷁠𿋰𓽟󏛿􆾿󏄄𣀠򡃴𒽾󀬇🁞򐯴𐽀󁻱󲄐󏔃􆁟𠐂𘃏񰏵􊾏򰧯󾹿󠀆􀁐񯳷􍃟󰷼􄻐󐤁􊃠𐻹𕿐𿘐􉃯𯐈𙃀󟇨𡾮򿟻􊄯򠇵𘁐񠷳󿂮􀋽𞃿󡃾󾾁񀔋􁼿񮸀𔂯󰬃􊾠񰇼􌿠𰓻𓾟𰣺𗿟򀋼𞃰󐄍󻂀򠤒􃿁󀠄􌀿󀗪𗃐񯐁𐀟򟫾􇾟򾸄􂂰񿐍𔼿񀬂󽾰򀼅𖿐𐛾𙿠񐀅􋄟򠌉𙾟򿜄𙻀񾬅􋃟󿬊􎂀񏨉𜃿󏷵𚼏󐏻􊿿񯔁𐄟󠋿􁿿񰋼𔾰򰨏𝄠񡌆𓾿򟐑󶽯񟏿𘁀𮸍􄀠򟫵𓃟񯇼󽽯򱃷𞽀򏛼𙿯񁈍􈿏󀟻􁀟󯤂𛽐󞜂󾂮󐠂󺂟󟨄𐀟򐌍𒿏򯨉􈼀򟟾􄀏󟜈󷀿󀇽𕿱🻾𒀟􀰇𓇰󟔗𜂟󏧶𐼐𠃾􉿠󡇻𓿟􀀉􇂠󀄒􆁑𠗶􊀿󑇶󾃰񠳾𡼐󿜂􇾠񠈏𒿀񠌋􄾐񟬔𨄐񀃲𑂿񏿺􌿠񟿲𜻿󠟷𔂟󠐎􏄿񯌂𔁠񯳻𑁑𰐁𒿰򀔀𗺟񏰂𐁠󟐎𕽿񰈑󿁯񟷴𥾯􀬂𚃿򠌂𜂏󰐅󾀯񏈁𔀯񟔔􅽀𾰃􁿀񐠓􁀿🿼􏾿󏬊󽽿򀣞𒄀񠏹𓾿򿫺􈂎𰨈􁄯񾨑􍁐􀣱𘃾񀧿􍂯񁔀􎅮󐀍􃿰󿫶𚿐🗱􏾯󀈃􌾀򀌄􍿐񏤅𐾐򀗼𓾰𠌃􅾰񰳿􆽰𰬆𐽿񿤈􆿠𰔇𔃿󰐅􋿠񟸐􈾟󠃷􍿟󿨃􎿟􏤀𖀠🧻􆾿򠈁𐿀𿻿𕀰󰓼𒀰񟴆􋿀񐟾𐿟􏴁𐀿󠘁􏂟򰐃𒁟􀓹𑽠🳾𔀀򰋽􋀰󟻴𒁯󠜅𓾰񐛿􌽏󿨀􆿿􏷿􇾎󿓻􍿏򯬕󾀀񿰃𔾟􁃺􊁏򰌆𜿰𐇱𞾠򏣺􋽠񱔆􆂏󯣾􈁏󿬉􋂟󐨚󼿐򿨎𫽏򠏿𔁿𿻹𑇟򾣶𧿟򐄎𚀟𱇺𓾟􀌊𑁀𰼏𖾯򏼌􊿯򠀄􊽐𐛻𝿰刅􌼰򿳿􋾟󯬅🅿򰛿𛁱󟿶𜂡򯻷𕻀󯐀𞽏񿧼𘽯񐳺󶀰🣻􅿰𐯸􌁠󡐇𘃟󟟬𘿀𠌀􍾐𠴁𙄀񐿾𒄠󟋷􊄐񐳹𖾠򀗼𚺿󏃷𐺿򟋱􌿯򟓽𐀿󀯽􋽠򿘁􇹟󮘈󾀀𐻾􊃎򞠉􈽮󯨇􏽐𠌉􇻐𠤍􏿯񯔅􆼰񿛱􉁯󀀍𐁟𰴃􂾯􏔁𕅠𑏳𔁐𿐂􈿏􀜌𠼾􀌇󿃠䩶􋽰𑏼𞽁𰜁𭀿񿿵􇽰𐯺􋿟􀋼􎄡񿷵󾀟󯬁𔁠񐇼𘿏󐟳􃀯󐈀𑀯򯗷𖼟򿷽𕅑򮿼𛁡𰃱􀿠򏧸􍿠򏤅􇷐񯨃󶀠򿴎󺁡򟗹𝁿󀈡𕀎􀟲𨾾򐏯􄿀񀘀𖽯򐜌𚀀񿣸􍀀󏛻􉀰󏬒􋷞󾐌𣼞񐈇𫃠🟩󻁀򟇸𠾟񏠀𑆀򍘈𒁯񏿷𰀏񏯲𕿞񾴁𗽝󠈍􎶾􏷽􀿀𐣽𛺯󐏵𙹿򟃵𖽏񰻽󽀐𯻪𗁡񑯷􈁰򰳼󱺿𽸊􍺯񏤐􄿿󎤂􃀏򯨁𥽰🰆刟🼂􈀏𰜄𗿠򏸁𐽠𠟵𑿿󯸄􇁿󏫶𒃏󠜅𔁠𐛾𑼠𯟹􇿏󏠀􃂏򟌃􌀐򠄀𕁿󟌂𖃏󠐆􋺯򯬇􀁐򏿺𜿯񠤄􎿟򯧼𚿟񰐀􊀠񀠀􍾯򀔃𙁠𐗿𓼰񏐄𝽰󏧻𐂐򐄎􉁯󐟸𘂀򏰉󸿰𠀑𡂀𰫷􏀰󯫫􃼀񱗭𕀯􀈊󬿎򰘂􇾐򡀍𕀐🇴𚽀񾬞􌂏񿴋􍾰񏼂􈄐𿰉𜿿󟐀𔽰𠳬𛆏􏯯𡽿񂀒𣁁󏐉􅁯򿳵𢀐󠌓􇽰񏓭𒾐񠓻􊿠񟓹􊀐򐘍􋾐🛵𒾯𿟻𚿠񟐀􇻀񏔏􅽏󏤆􅽏󠇿􋄯򰯩𓻯񰘁𔂯󀬘𦾿񟠁󴽰񏣺𝾰𯻽𙅠𭘏􊾯󐛵𯁿񀟫􋁱񀻾􈁀䵖􉃠򿧹􌿯󾳾𔂟󠋳𜴐󿫾􌼐򯿻𐿰񎼏􌻁򟏴𓿲𮘋􅼏􏳜𧀐󞸍􉁏󿨑𖵿󟧼󹿑𠌇𖁟񟴄𔀀񀃶􉿰񐀃􊿿򠟽𕿟򟣽𘿀🧽𖿀😅􎿐򯠁􋾰񿯺􏃀򟫺𐿐򯼉􇿯򟌃􈿀𠏿𖀰𿫶􊻰򀃻𕁐𠄈𒂐򀜋􌾠𯷿􏁏󯸃􎿰񠄂𒿿􏫽𑀐񏸀𘀀񠔈􎀀𿴄𐿯󐈄𓂰񟛾𔿟󠗻𓿐񠈌􍿰񀐁􎿐䩮􊾿󀇿􊀰𰘉􎀏􏼇􉾿󯿹𓀟􀀅􏀿󠌃𘿰🷺􎁏󰈃􍀯󰘂𑿯󏨆𓀿󿳾𑁀򠈁􋀏󐔁𓀀𠄈􌀀𰜀􋀏􀄃􍀐🸁􉁏􏸂􇾏󿬇􍾰𿣺􋀠񯼄𐂰𐏿𖀏󠋷𒀀𰀁􏿯􀌄􏿟󿿽𕾰𠋾􎽀񀔂􊿯󀣺𑿀𯿽􌿿􀠃􆀿󰀇𓂀񏘂𐁏󠈅􎽯􀄄􇀐񀋾􎀠񟻾􏂿刘𕿿􏸀𒾟􀔃􎀰𠀂􋿰𰈁𕀠𯻹𐾟󠗽􉀟򠈃􊀿􀓷􎁏󀇽𐿰񐋽𗂿󿰁𓿯󯴈𐿀񐯿𑁰񰄃􎀏󠗽𑀟󐇶􋁀𿼂􏿟󰔀􋀟󯨃𓀿󿷽𓀰񠇻􏀟񰈁𑀏򯼃􈁏󐃹􊀰񟴀􎀏󰔃𑃟􀘁𖾯򰌂𕿠񠛻𗁟􀌃𓀯󠐀𔿀𠏻􎀐񏴆􋿟󰄃𓀀񟴄𐿯򿷽􏀠񏬁𕿿򟿽𕿰򏔉𓀟󯿼􏿏󠀁𓀀񰌆􏁀񟼁􍿰𐏻𛿰񏻶𙀰񰈅􌀰🬂𒽐🻿􌀀񐜃􊁏󠃽𔾿󿴆𓀀񀗻􍁐𐃿􏀯򟣻𘀀򯠁𓀐񀄃𐀟󏤁𔁏􏸃􍾏󿯽𑀿􏷷𐁿󐟼𗀠񀏽𕿿򏨃𕾀刀􈀏󠐃􎿯󟤂𕾠🻼􏿠𐃼􆀐񏨇𑁰𯴃𗁱🴀𘀰𯸇􎀿򠋽𓁟󟫶􋽰񏳿􍁐🿽􍽏򠟸􋾯򮯿󽾯򿬆􋿯󰌁𔼿񐈈􍽿򀏹󻿯󟯾􌾰񠔆𔁮󿯳􃽀🿻𓃠񟼅􎾰򐜌𙀏󀧹􈁏򠠉􌄯􀤊􊾠򿀆𠹐񿣳􆂰𰠒𑁟򿇴𒽯󰫴󿁀񰀄􊾏󏘀􊾐𯯼𑿯𰋹𓀀򀧬􍻮󱏷􍽿󠈆􁿿񟯴𝁀񯔄􍂐􀴊𐂯󿳵𓽯󰄀󪵠񑓲𒽰򮰃𻁮𡷾􋎀񀀀󺀟󎤜􏾯󟘓𫺟󯔑𙾀򽄍𑽐𒸚𗿟󀄆𞺃󯀒􅾍􏯷󡸰󞬄🄮􏼟𑴠񏓭󑇿󑻽𓦾𣔱𨁎񳰄񍆢𿷾􋍱򿻻󾃮󃸫𝎏𯨱󹈟󭴼񎿓𽈋𝀱񰳰𝊑󔿵𾼣𝑄󍇿𠋭𭈯񾔢󩀳󲸝􇾠񎛴𡁿򳬻𠶭󠅄𫻑񾤥𒵂񸅗󘟏񐴲𡁀򍗦𙷒񈄕󼒢򁛺󜅊򾼃󚶱󝨘􈂗𧼇𬑿𯃙򠑟󍇈񪉃񂥿򪗛񒿱𞳝񒫮􅽿񝏽󯂛󯼐󫼐򌃡𯂓򺸛𙎓󏗬𴿰򮟣񀅡󏴏󣈑𒛍􄃐񱰗󦲽򽠁􋁄񰌊𳁮󮫏󲼲񽾵󻺾񢈨􃅏񌹄󻱿񽛟𛄯񟘖񕚦󳗉󨪡𷿮𳆆񬥇񂟿󻌃𺿂𥏡𜽠󞛕𮱬򇿺񬅱񄝠𜉑𻋻𢴲򃷹򺼣𒷕񄲿󕰛􊊓󳓬𰭣󝫖􋦯򵞙򑲶􍹑𖁰򰏺𐀐񟗽􇀎󰳯𣁏󠄍𔾰񿬄􉽿񐣹󼺠𰧯􈽟򏏾𑽯򰐁􌻿򿌃𕁟򁗿𞾰򟯸􆀏􏜈𖽿񿤍𑾀񾰔􈁿󿛹􎁠񰏹􍀐𠄂􊀿󟳻𖀏󰐀𘿐񠠅𐿿󐇼􎀀񀋼𓀰񏬃𖀐𰔆􊽰駂􎀏󠟽𗀀񯼀𑀐切𘿰񯼊𔀿򿼈􈀏󯻾𓀠񀇻𐀐𿸈􁿿􏤄𖂐񐓺𙿰𠬃𒁐𯰄􊁯򠫻刁󿰄𔁯񰈄􇾀򯘆𐁏򰯼𞿠񐗿𕁰𠈂𗀏􀀊𐿿󯼃𔁐汎𖀏򰋸􎀐񟿽􌾏󰋼𙿏󿼈𗀏󠏿𒿿󀋼𓾟󐗿𓾏󿸄𓀿􀘆𑽟󯰀𓀰𠴂𘿠𠈂􍀠🷿􍾟򐐉𖂏󿬇􊿰𿧼󾀀򀓽𗁠񿰋􄀏򯓽􉀠񿨊􇁿򠈁𘂯󐀅􄾯󀈃𗂿󠃻􅀏򐜃𕾿󠳽𕿟򯔅𚀰󀓳𗿠򐔁𓀠𿷼𒃐񐈀􃁟򰐊𡻟򟛸𕁀󠼘􊀀𿻾􃽿񠷰􆿯󀬅𓿠𠷻􎀠񯛽𖿟񟰁𑁰􏣸𑼏񱏷􄿿񎸓􆀟󐣱􇽿󏴅𝁏񰰃𞂰񰯺𞽟򠯴𾟿򾗿𨆟񊇊󩱲򑓴󼛽񀧓𛽰𢗥𘁸𠶓򪈨𤢵򑨄𒫧󞂫򡩇󁏥󓸠󴕟󼜌񝻣򋯿𒽪󮤾񍾹򽠇񠘯󰅄񟽂򸇩򏐏󠠆𜿝򹗰𾇌𲃯􂄠𠯆󐽾򀟐𽃎𾏑󰍛򠻥󺩲򓯛󇎯󁋾𥑣򏬯󾗎𛜐𖈏򙤁󲀬󏐩𬃍󂟪𘈚򰁣𭂲󟨮𢀾󑛮󺿀񀳶􏁮򿿩􀂁񜼉􌃏󾤀𘿐𠯹𣀡🻳􁁀󰠁􉿀񿬐𕃾󮻺􉼀􀋰􁈟򟳳󵂟񑓽􅺰񞸍󽆿𮼉𓄠򰨓𐀟񰔏𘀿󠨌􍿿򰏾􍁀򰫹􎀟򎫾􌁐🤆𒂰𠔃􉂠񿻺𖀰񀈉𕀰󏷾𚽠򿷯􋽀𠌂􉼏𠈇𓀀򿓺􍀐񐨄󸾐𐐒𨻠󀇾􉁀󿠃𜁯󠏸𒁟󯐇𗁟𞫹𞹏򟘁􇽟󏏱󽃠𯰆􅻯󰌃􌉟񟯾􏼰󯣸􄇎򯨁󣀠𿰈􉀏􏟶􋆰񐟱𒄏𠼛􆁏󮼐𗁐򰤁􏂀񟿸𙾑򟤈𕁯򿤈􇁠񿤅𞂿󟛵🁰󀃹𕿐򏀉𗂏󟛼𝼠󐛶􏼯򐔀􅀠𰜆􌽀򀇼􊾐󿨈𒁏󰠉𨻟򐫹􉽠򞷷𕀿󟴁􉾀𞓹𕁟𞰅𚾠򀋷𓀟􏳵󾀠􀯵𕾠񠇳𛉿󯬋􅼏򏟱𛄮󰔑󸽑𿇰𔀏񠰊󾆐񠫻𝂰𡌆𔂿񿘎􇀏󟬎𝿏󰏹𘿑𯴊􌿏񏴉􍀯􏬃􋀏􀀇𛿏򰟻􎃯򯫿𛄟􏀃􏀐񐇱􃽀񀓽􊿰񐤒𖿀𠟽𕁀񰟽𐽟񿼎𡳾򿧷􈼠􂜣𦇰𮃬𛾐򟿺􃽰􏤖􌃂򿀭𳻳񝬐𷈏񐼋𬀁񏣴𦷾𞃫􌺟󰧦󬃯𓇷𢅯򠄅𛾰񱄙󪁒󞏩􅃮񡤎􀾠𠀄􎀟􀀃𑀀񿸂􍁠🿶􋁟󰓿􎀀񀃸􏾰𰀅𖂿򰏽􍀏󐣽𗀀𠜅􊁯󐈄𓁐񟿷􍀟󟷿𡁯򿻾𓿿򠐂􉿯󠟺𓼠񑇼𘾟񏏸𙾐𰌀􌀿􏜁𖃏򿇸𐿯򿴆􁁟󯷵𡀠𐀄􊽯􏳶𕃿񰓽􎽮󰏺􆀿󿷻􇁿񀛹𙁯򯯷𐀐𰋾󻼰񿧻􉿠򰜂􍿏󰛺𗀀񀣺􆾏򟨁􍾠𯫿􎿰𰤄𔾐񯬄𖂟󰃿𐀰񏻾𑾟񀋾􉀏򐄁􊁰񀜆􅀀󟫽🁀񿳼􏿐𰗹􇀰𰗼𳽱񳋺􇷠򔤵􅁏򀴗􎅟񰘐𖁾󎗵𒸀􁔁𨼁𠇰𤆾󿨆𖀟򿻨𰀁𠇲󭁁񱘀􍿠򀔡􏺏򯤋󮂟񯳾󼀮򜇲𬽏𑏶􆽰򰓮𒽁𠇹􃂐𠄀􉼿򾸂𚀰򏛭􆺿򯷷𖼱򑈈𔁀𯬍𔾀𠐄󽸎󿯼􇾮󐴌􆀐󁬆𒾿𿿫𐃡𐀇􉼀󢧺𙄀򀧯󼺰󟓝𤿏򍿥🀿󀈉􈀝򾷱􌼱񟧳􏹏󟜀􇵁刀󬽾󿛾􃿏񿳪󹹏񐀂𖼬󰬃𒄏𿟪𫁿񐔅􌉞󠐈󿹐򿋥󸿁񿗞󖕍񍼗񺐙򊧧𳠔𘷧񜻢򯬸񏔸𮑛񓗞􉢁󫅚𑧰򠭱򗼣򆴞񔺲񂓿󿤷񢟽񕇂𰴎󓘰񒺽󳛬𡖣𵑃󱎫󞔉𾛟񼀫𵸱򰌘񈿎𮰨􁾯򑈝񀉑🟑􁅍󽔂󟱞𯃼󷾾򁗯􉸲񟐃󗸱🕄􁄲󁇿󻈄򯸦󥉂򎷴򑁽􊂆𱿠󌘎𣊑󌰩􍽼󡇹񁄄񯸇𭽂򢤔󴹯񏴺𣖮🜇󆀯򭔅󤃰􁈃𐷞񡈃񠉿󽈏󵋏򭴢񀊡󅈄󱄧􂋮򳄂򠣤򬁾񛮒򹉀򍰧𐏐󯷅󯂍򟈧𥃰񐀚􇂐񐔓􁽿󠣺𚃂򱬛𛄏🤒𖈀󀃵𪉏򟠏𣆀󑧱𝃰򐜆𔈐𿘇𛂂𐴍𛺿󰬄󴾀𠋻𞴿􀀄🅟󯔔𵾏򰄙𨷜󑛠󲇿򽐅􂻐򁔑🁏񟕽󚼢򅰪󤹠񎌇򑂐򿐕󯇝򐴟󼱻󀯑𚾞􂘦󹷭񏢫𑶱󂜗𙊬𱈒򕶪𧼲󠒶􋥘󖮍󠄀󸁡𲃚𑱠𽟰𺮛󰭊𛹏𝫒𽟞󿆿𿻮𼏗𯺐󻪳򇺯񿨆􇶠􃲬󭲀򀀱󡂎򭧰𨄞󱛗𺿼򀫢𸓳𣼅󨴂񾨖󪺥񔛵񩂿񽿝񳃄󶿛򑑶򤇡𒴟󊋹𙄔񺨞􌇰􂘜󀀣򱻅𓱮󟔭𴮌򰐶󛗢𕀇𨷖󲐽󘷒󎉙󁸶𤅏󫠐󰴡𸌝𥏺𴽈𤟢𒽰񎯵󾀐񱀔􆄀򐨍󾆯𠯰􂿰񐛻𖀟𯸁􏾯򰳵𤼿򟃾􄀿󀘇􃺀󀗷􌀏󯫻𗀀󯧹𑾰񿛽𓁠𯼃􇽐𐴁􊂏󠏹􈽠񯔅𗁏򀧶𒿟򟳾𜿿󐓹𐀠𿫿􊾐򏻹𓾰񰈉𒂯􀘆􇀰𐔉𓻰🬄𘀏󟠃𐀀񿴀􍿰🳽𛿰񰔇𙺰񯷿􂿏󿷺􇾠򐓻𓾯󿻷𖀯󐠀􌁯󿯿􍀿󟧽𐾯􀐂𒿿􏻺𓀀🻼􋀀񏬅𑿯􀟾􌀟򐐉􍂐𰓽􅿠񏛸𜀠񟻺𓾰񐛽􇿿󠗹􊾿𰛵𕂀𞰅􉀏􏐄𗆐󰬃𜾰𐯷𚻰𡇯𕿐𠇾􇿀񰌄􌽯򀜏􊂡𯼅􋿐򰿼􀾯󿜃􋁿񡌈􈀠򟷻􌇯􏀍􇃯򯳼􄄱򡨕𞀀򯨈𤿿𐃻􇻏򏐃􄽯񯤉􂄏񐄊󿂿🛼􈆟󯳻𝼠򠜏𒂮򰤊􇃞󯧴𔂿򐴕􌼡𠔆𦂠򐇰􏃏󟨏􎁠񐏭􄀰񟃺􍿯𐄊𒿿񰬁𖂿򐗼𗿠񏿸𖁯󿫸􍿐𐄇𓁰񰀈􉽀𯬅𓽟򀃽􊀯𿬎􇀐𿯶􎀯􏟿𔃟󯸃𒀀򏣷􊀟󰈃𜁐򀛽􎁰🯶􄿟􀧽𔽏󏿷􌿯󀇽𒂿򏛾􆽿􏯺􎀀򏷸𔀏򟛲𒽯󯬃𕂟𐨀􉿟򠀂􍁿􏧼𕀟񠋹𒻀񏷾𖁰񯧼󖀱񽻹𶃍򑋷􈾎񮨊􁂿򟛯𕹎𰻶𦾾󞃹󱂮򟴃󯺢󎳥􇾐𡛻󸭞󯨉𷅰򱯬󉁀𮏞󱂱𠫸𙀑𑧵𰷮󯸷𢼀񏸍𠾾󯇻󿾠򏈂𓁯򏤀􁿀򀿸􃄾􏈄􆂟󀄋𑾯󀇻𖻿򟬈𘿰򀗸􂻿󯨁􎾠󐇿𔿿򀬍􉾾򿸀𓿿򯧹􋽿󢐏𕁿󀘆􋁯󠘆􊿯󿜂𔿠񯛺􋾀𯷽􈂏򐀂𐁐𯛻􍀯󟸁𓿟򰈃􈿀𯸆𕁠𿿼􍀠񰘆𑿀🼅􍁟򿰃𖀀񐀇𐿀񐄌𐿟󟸂􉁏𰤄𒿠🌆􊿰򏟼􉿯󀄁􎁏򀟽𔾿󟴁􇾿󏼃𞿐𠋼􋁏󿣺􋾟󰇾𐀟򠋺􆿏􏻻𐂟󏠀􎁀𠃽􋿠𠈉􉀰𿳽𐀿󐔁𘀿􏯿𓁀𿳸􃿯򠔅𒀏󿟻􉿐񀠋𕿠򀗶􌾯󯻾𐁐񿫿􏿯󰏻𐿐񟸇𕀟􀬄􍂯􏯽𘀏򰟾𕾟󠀇􏁏󠛻񩰰𔌅𭀴񄸄񩻑𲈜󐭯󿋠𾊓𼸄󑭏󓾷񂻁򨢯񹳿󎐸􋈶򡅂󁑾򴴁𤱿󯿶𷖌񐭃󲼁󎗁󘎄񱑂𺀒򳐞𢵠󕳯𳦌񱚁򲰄򓬢򪍅򖫍󂂫󃗷󳅲󐻭񛯱󯕐󔿉󟸃񑾜򅗩𲒑𽶶򾛴𫫢򮘤򠐿򰀟򐃥󿻎𵐋񰄡򞐕󹷞񷾯󹄫󬶷􎽀􀏪􏽠񠬒𓃡񏰁􅁿򀏿􌃀򀛶🁟񁃼𕻟򰄀𜼞󾜂󽁀򯿲􄼠𐏭𕽟🿵𒀀񟛵􇻑񯷼𕁠򏫸𔻰𠯱𜾿򟷹􋽰򰄂𗿠񰫺􋾿񰐀𑁠񏸃􌿰񀃻􏀰򏸁𙿠򐇽𚃏􀋼􋿟󰀍𐽏򿰆􎀟򟰃􃀐򐇽􃾐󐈄𖀐󰟾𘽀񿜇􏾯󠃹􏿰񠣾𒀏󿿼𔿿󐋾􎁯󐋹􈀏󰋾􍾏󯳽𓾏􏻼𙁐񟷽􊾰񏨁𕿏󐣾􉿿󐔂𒂠𐐅􃀠񿧹𖀐򏴂𑾐񠓾􃀐𯿼𔺐𯛸􉾿󠈍𕃿񀓴𝿿􁃲𔁀򐏴𗾐򰗵𖽰򏰁𗾀򰃻􏾐󰋼􊿿􀘃𗃰􀰐𐿐𿄈🀿򡄃􏿐󟠈􎀠񰠋𒾟񠷹􌅀񰤉􀁠󟜋􍾟󑗷􆼏󀘚􋿯󎴍𓿟񎻲􆈏󠓹󾃠󐨇𘿟񐸎𓾾󿜈􈃮򟨌𪁐񀈊𒀁񯰍𐽿🻻𓻏𐣹𐾯򿫰􁿠𠃵𕿟񠀃𑀯򟨁𑃏󐌀𖾀𠃾􍀀񏷷􎿠𰜆􋿐𐈃𒿏󠠏𖼿󠈃𒀏񰈏􆁀𯯾𔿟󿧾𓃀񟯻𕾯򰛷󾿿󰗺𗀟󏐅𗀐򏗿𑿠򰟿𙿏𰇷𓀏󏷾𗀟򟯾􃿟򰟵􏿏󿯺🀿󯣳􇿀񿸀􏂯򀴄􌾰񟿷𓿯󏫻𕂟𯰅𔼰𰏼􈁀񯛷󈷳򒐖󼁎񏬕𧂾󞄃𦿠󢔑􀁰񟿯􁃿󁳺􎀰玥𣄒򏟫𚇠򀈟𧻐𰷢𷿠򡋴󖿀𝻵󮆾򟋶𽇡񟸒􋱭򯜠𞀐󮈃𞽭􎠂𐾀񿇷􌿿󏴈󻾰򠫺𕀯򐋾𒁏򯄄􄾰򯛫𐽰񠄅􇀐򠄀󱹯񯴆􇀐󐟷􎀏𠴋🀎񰴍𔀞􀻶󽼠񲴏􅂐刈𓂏󠌇𖁏􏬄𑾠䬳􈀠🼀𒁿򟴀𓁏􏴃𐾿򰗺𙀿󰌁􎾟􀃾􎾿󿬃𔀏󠗽𒿠񐐆𓂯󯤂𑀀񿼂􏿰𿼉􇀟􀄅𓂏򠐀􊀯􏔀􅾠򟨆􇿯􏼀􌁏򏻼𒿯󯐂􅿀𠏸𘾰񐠃𐀯󟷿􊿠𐌂𒿰񐓺𒿰🸇𖃏򏸀𓀯􏳽𑂀𱀍􊁠𠄃𔂯󏷾𑿠񿴀􈀠海􋿐𰓹􊿿󟘀𐀐𿳺𔀿󰟸􇀟􀋿𔿏󐐈􋻯򰏾𔿟󀓼𑿠𐜀𓁰񰓿𚿿󠘃𒂐񡌋􉀰򏧹");
static const Tensor<80,40> layer1(U"򄟲𫸁񜃋󛵿𪯂򊾆󍀧񄄾񴢬󳱃󞋫󹓴򩯞𢈠󍥖󀎾񎗔񣸒𕊣󡔗񁏤󛇣󍆨񻸽󊑀󫻃򆔃󾹇𾯩􁢓󍢯򂆾򝾘񫵷񋵃󢌌􂯜󅌤󎰵񄐽򖊞𫴍򳼻󮅎񏏍򠸞񎇍򳮽󸦪𛵉񍹓󡇅󿏙󺺫񍅨񼴼󨞃񣶜𯀛󼦮󙯛񍬞󎟌􆒽򩬠𣮸􁱳򵒖󀎤򃨱񋤵󠬻񝼜𣫼󀦓򴹊󜎧𗧬񊬒𢌻񟴰𳬪򭲣򰎲󅎨򏯧񊱣󓈻򶄝򃪯𵂃󋛎󠎠򖷏񊃠𽸺󵩺􃪙𢲳򹸾򻎭􊓉񊜃𞄺򹏋󣫙𗨓򹤖󍎬򴀜񋮞𾰺󦧭򣨵򀫓򶂫󭎩󩜬񋺒񪐺🪜򣩠񯮳򰦷𝎺𠯱񊞾𻐺𦵒󳤓𽷀󼛸񊺟󅘐󂁠󽃨𗵁𯕀򲃞𿼎󠘒󳡥𝅮󼶡󵬮򑘠񨁮􍷨𔘯򯣍󲚳񲄇󖆜򺔌򱠘􄷵󇸳󂩚񬳎󯠌􉇣󣠣򊠜󞗝񀈃𐨒󋊪󎏴󞛎񄏠󦆌𒷎􏎱񭨥񥽯񱀓񉎂𒊿󕇘􍬽𲄓񁪬񇊼󲔏񞐴񔷆者񡏗򖳀񠋙񌧾𡠀񃻾𢋩󽦫򱃟񾋮􉃫𕏠󹗁񏺜򣘸񇫱񓰦򶍅񂧼񵁂򾓮􂂲󀔨񴬻𑧠𕴤򬨢󰅌񱺡󂅎󑫯񏁜󂤊􂊳񡻱󞵍񿳯􄵔򴌅񞨟񞓼𔊃񑔜󝜲񱚺𞑑󮜾𣮉𦼬󃿎񟙾󃭠򮾡􇋋񔬪󧃡𞤟󊊺󁣃󸅲󯠙񃰠󒫵򟿞󒗤󕌰𜛜񑶂󭿞𘵇􂃮񗅒򏈬󋂠󃘴񄳀𼗹𥶨𣔜񋾛󓛃𪙁𾼥񌫰񹾮󳉔󲣈𜳜񌟷񠱓񾀚𣉬񋳹􉌍򣼿󫇟򠷾󹝏󔛏􂾫󂒮𼆚񞔎򵹌񡰬󧚁񮿓󻸕񑖲󴷪򴮪𞡰񁄮􇸳򚴨񙻼򖇟񧾊񮉂񕢢󪄬򟹏񂘿𝴼񠀎񘦊󗵃𸺯󃞼󦉭򞘹󫥥𜴆򵺖𡼼񭭏󐗛𢺔򚠬󩻏񱮩𝹳򟬒󐪯󟷱󙻁󁩇󧸳񈄌󱍚򱊻󐵾򭔰𩋀󰿨𩽍𫁍򰀐򃋄񩾂񛏅𜏂𲤵񪬀󒶹򱺀󯍔󻬼󠎱򀻲񺜇𤅍􍣢򒄱񯏦𿶹𯋶󢗢𱻊󓅬𰯘􊄣󢿰񴭾􋷜𗎃򬔖󬈋𫾻󣘥𜅜󗙊󇋝󷹌񭨰𽱴򭔰󢏱󑜡񨽉񌧿􊼳񻴍򯇜򟏚󷅃򌘅􀅡𲳗󬎥򃙐󎷮񞊗􄾅󥄈𐅌𞈆𸐑񐰀􅒈񭎵􌁵𼷳􆄝󧾨𦿒󧠬􁨞🢊􅈼𔚤򢁌񴀺󽵿𐚁󔏱񰜉󿰣􀒨񤂑𢬌󼓣󏮚𕃳􂖰󲺶򢃯󤩑򊻂􇌴󻘼𺐽񬇡󝓌򢥒󭱚𒿫𗌠󰁖񘹝󽝇򿾦򠰋񜫸𫗆𜌭򼴙𘃮𭯐𔝻󚝡𵨘􃔒󌽡񀷱𤤲󮞴󔾂񕆺󅿃𐄚𷹳𣓂𮺅򂌤񈆔񳖏󉊁󮁘𱯇􍞈񕯂񢷛𹺷򎐿𵼻񻸭񕎲𵫚򑌋񌘠𩍱򱁀󗲪􂎿􏔫󜀑𐽩󛪗󧊆󟻓󋈜񾳧􊑻񼯎𪕞𰟅򾻐󜼎򷀚𳘕򽁽󱕇𺃒𰏔󀂖􏰡󪺐򏮫𪾲󿟝𢔠򱋻𢶾񃥇󻡊񠨑󿁐󢸅􄫲𡓎󊮡񊀾񌨛󞠗𮾓񊽝񡅴񡛒𓵰񫱿󮁭򤫎𞩝󼋭򒮔𢺤󒳎󔬼𫦍񐸀𴱒񛨫󋌱򢣸󦳏򡰛􌮮񳋥𝀾򆧚󕂕􀖧􁯡񱜇𸄐󽏻񕐪򽲬󞑟񰔈𻴫򯇉󱣊𲨽󓙃🩚񞩠󬺮񍍟󳐅󼲝񞸉󹓞񳷗󫔱񜸖񔒬򃜤󪦔𲋶𼴌󢙕􎺋񺯝􁉫񒃫􆿎󉫡𷵚񠸘𽀁򾣃󇡰򀰟􌆯򂿜󧉽𼔵񟪥񝔻𪌾񓴔󞺠򰭄󑕢񯃈񂮕󃋬𲷏𳐂󍸾񞍃𐒣񞫂񣿱󴩊󼎠񔵠񈹮򿓖񚂎𼬚𵐹󋗲𰰏򿏠𥆬񕬛𲺲󇿿񎼤򠤢𝋩󿀚󑇠񁜓񒀣񄜊𗽪򮎮򲫝𶒶􂂿𠮭𝗿󌭉🇟򎔥𣷮𰷺񓮠󐞵󥃔𬸪󛐠𺆠𚈤񚜍򫵼򾬈򱲍񾑿𵴓󟏦𻊝򀸽󨆛󌤒𔋮򎜦񉶁󙟄󛬮󻹕𥀾򪐕𬗬🺻񠻷􎞍󃖭򡤒𐰡򼏠񖪢𓣶󍿿󋠓𑭁󔻩𹄎񜛁󠌔񴼞񍇲󐴒𖶳󓔠󭶉􀃔𗼣𞤖򤉲󻏁􌰫񅗥򑴎񄧑󨗿򴟭񠲣𻛓󷙡󢀅𚴲򏀚񛫂𒜌𩿎񍧤𩇔񮑇󂰫󯔓򸽒􆣻󠰂𫫬󪬳󣣒󊫬񑞲𺹻򞫸𣚯􍓲𱇍򹷛􏵝𴃸􅈁񡛵󽿂򾲜󁯇􍬨𑻿󿟚񤎄򘤣􋹟󮲚󡌳󋘯󸑿􀻽􌊳󡡤󨬭򉜓󱻡򢑛𹦋󒂶񈎐񿽁𨗰󀷃񟋞󻼭􇹋󷠨􈀐󡳲򦼞񎨉𞑩񟷥򲂌񞤚􃃑󭶶񂑿񂌠􊁎󛿚󫊐񞹍􆹍񌜈񪮱󬿗𚇌񐧆􈸀󂭙󄄒􁖸󍸤򂝳𔶀񖂦𡄎󰨛󾲔񮎢𚇮򦽉𙎦󀀡𐂊񁇯𗐔򜁈𘔀𑧔🾏󏩆󈽠𡬧󭅃񃗴󞅍񒤹𭔓󾌔򏿽𐬰𩹞񂤢񀁑񌻘󭟲𠭞󼵰󯛔󢚃󁼒󧪻󯽀𙃡򢿐񘀍񛈈򰕍񪓨󟽁󃟇򉻽񮪷􈇞󞌪𤋴񲌺񏽅󠈋𖐒򣗮󰩪󝤍򎖥􉐊󍐎򜇁𰂄󑳸􋺉񠸛󑽓񀰋𑪿򡶽󄸏󁸹𖢉􌆫𸸲򽷳𖋡𠔆󣍵𱄙󇥺񀜝󑑑𱤐􇥯󑷀􎿆񞜀󴦫򼛟񾶦󟔪󟃘𯾪򯼅񭴰􍠺𞏒򑐣󃷢󉠞򡸹󆹐󏫤񰅍񟳤𧂂񺨐󀎺񬀌𼃆򚸰򧧜򃻍𒼎񃻳􃼎􎓀􃭦𜔾󳺹󌤚𭄄󎔔𫐀񺛝񁂛𑩣𧂼󕐝􁂮󱋣𨤯򱶁󭿤򇾁𚎟򾄎󜘼󝏌𠾺󜯻򥑇󛳙񤆎𑏔󻙕𱯨𓴱󋄐𠿂􅜕􅢭򛜇𶈃󠤀􇔬󭨬󠻔򟹈򽀎󠃟𑕓񦀰𱇅񜏅󔃃򀳣񱄬󾧙𺵂򂄢𗈋󼲤񥜃𒍖􊣋񍷦򽎤򎱲𱠿𯫰𤗑𢇙񕵉򮨋񢏒𾘉򸿽󑖔𕌳󏸐𑽺𢣾􌺐񳼵񎫌𞳲󱲀񍝋󯷺􎏒􏜄򼜭󷑚񎿧򳇴񭤳򿼉񡜍򩵜􍅐𛂬󢘣񉕼򾿸񜨽񋨗򆫢񝌆󗳀򞗻󍽜򵄰𐍙􎋵󶵢񴑢𭶍򲖷򲻳񓓭񪹫󬚻􂁴􌨅𩷩񚻳󂙲򒭅𞋀򁫁󪘟󰘡󵇐򟤖򧇕򑃳𝸊󾊼򏱕񾌛󬂞񬯷󝒣𬔈򓸸􁈆󉼂󕋹򑸎􌜟􃱰򠷴􉀞񛃧񂽔󫔞􌑯񝫴򨍮󑙞𶭯𑸟󩖁񔳭􂺟񫧜󇻊🩊󱤩𐔉񏿀񁗏􃙝󺸉򿷛󡇾򙏙󕡿󤺡񈷪􅫠󋵈󊐿񡚢򴸝󐼝󿵨𠂷󒅾𿡆񃻶𼲕񉀡𑼛𯁑򿤋󿍳󯄥𵽝󾳸񀃯𝔯𺄂񢰌񋄻𚷒򺌈󰨉򺱜𓦾𩷯񁻘񢽂𚛳𔠒🡑򫄝򾳋𻏎𰸈󸞎򏆰򻂉𨅈񆀬󴽌𮯪񿄴󁌎󭻟󏦜񼵄򿣞񏬋𜎊𽿨􇟳󫗲󒻹𽴑򭂰􅡀𑨚򞋨􀏝𽬐𦄬󴗰񦥊󭗕𬉅􌌔𩳏񋋓𿉵񥏬󠔎󑓮򿐠󳏂󥥾🨌𚉈𿔓򾦬򡧩񜠛𚗊􈨃𑶁𫰎󛦡󰍭񉥀󈯝񌈍򴰀򃇅󥒟򱗛󞰝󟘼𩹢𱖵𕁒򁈅𡮽񽣈𖰳򁄶󈾔򡘖񅾎񤚥󁸕򯉆󷿹𚟝񑑲󎄎󾋊񋋼􇲠𒫫򰚫񱄐󦳌󝍦󒃌򠤫􉾰򿈁𐣽𜏐󕕡񉅔󲹺󭮵𭞴򿵂񘐚󔚾󉯳񏯝𳳮񁚔򮂄󡨠񺳪𚠊􈾒􀈥􄏑򉶮󒏶񮹀󌪍􁗒󐾿𝷕񵅾𽝒򰹖񱘘🫺񋂺𕕑󯰈󒋽񈇖󀊴􋨤󡷈𯇸󗕡򃙏󪴳򋬋񎈳򿋾󩀻𸇱𺧱󑵳󴭠򁀖󇲐𥁅񩸭򪷎󸀬񂙚𢶖𬶸򑿋򠭄𱳿𝢮񳥡󯳾󹅛󭧵􂣰𠨥󚙞𞜂􋱍󡻀󯾲򍟂󛳂󓏊𖃩􏧛򝼺􋳽󍹌򽛋񉗷𝜾𳟍񤆠󉲡񰹳񏥮񱯺􅼳𓰃􁥐񝐟񚅜󮳉𒉾𿗒󨉾𿘾􁲎򳌶򼖍񒻡󽪌򏧬󽰙򬠇򏦱񝌧𡀃𡌥񟮡𒈥񲮣򁡁𥾃󎏐𩻎򌘞򭄂𰦦򙌎𽥋󬦋𝂁𢀳󘄡𧏊󙦆𡆮񡗡󱋜𔈸򤧳񽕓􇯚򢄇𳁃򑓼𥃰򾼿𚁭󒧐􀿄𞻣󜋬󂞾󿀿𞔣󗘃򡣁𫶪􁮲󕶏󕓦𑺛􁀃𲹄򠜒􍅍򿿦򑴿􄥏񗺺񠎙󔟲𓏞󟴇򀷢");
static const Tensor<40,16> layer2(U"񃚕񓫧󚢃󓝖𑏡򚟘񌵸𐸽򶐌񻶳􈏛󲼦𝯫󩤗񍼌󗔾񍙱𛺟𲡃󢯦򜮡򪜾񌥼򅆾񺆇𣳋񶯳򷔍􇎨𒀰񋯃񡬻󝪰򣯮𵃳󍄊𧎺򸱍񋌊𸰻󬓡󣬻񠘓󁥼񌎸򂉆񋅮򶘻񁤨󓯎񝐳󊗧󳨭񇁝񩻬𰼒􅳒𑳁󢁬𐓴󱂡󌏜򸓟򙹡𳈀񏧥󮀯󣁑𮊒􂓡򿃪񰧍󍐏򡗢󅅝󋞝򑤡󇼝𔳪󞆁񤛊󼡒􇕒񒥚𣔗􎗹򸉐񥝔󋶫򿐜􅅝񯍴򏈾򉌈𗯪󑙊𷨜󽫟񬍒𽒨񓊮􋜮񪾴񿒂𽞕򅖿򑎢𚻒𗏮򩶁󊢗򇉔󭫝󬆄󴿒񏇺𦋣󺷘򼕦򸇗񉘏󁀕󲳼񯸝𦃏򚭦񑰾򳾁𿔱򳼁􃭙򤑱󻿆񓫤𗫻𽃨􁎦񔨄򿋜񛺮𭊮񧑆󳹾𞃷𭖂􏬞󵸀󕀶󼿵򄕟𭳬󒱁󩪳𒗬󥋐󳓪􈣠󤏬󑎃􃂚񚬮󈇂񻈂󜧏𽃉򙯾𘶁񍋔񵓕𤗋󎍱򌇠𳐍􎧳򦵅󰐭󥥓󡮧򳃕񂓧􂿁򯯦𮲹󃼏􊠝򤈏󤈣􀻪󎰂򔁡򏂣󮧛󗽁񏳧󷰣󿳼򏚲𲪥𰮱񛳅󣼵򜅘𭢼󜂣󇍑򶠳􋿋󑫊𢛒􁈌𷃛􄉦󮿥􁰆񣱼򐸆򯱯򒚾𱮬򾨑𖋋󮉤𰰌򂌋񍪟񈸓򅎰򞂌􎇚򉼕񉼟񰙃􌨪񞜽񱼓񓛌𶩂񌣃󴼌򦄀𮳌򼳴󿗓󐣨󅃕𳯴𓿋񳝃󢷯󴪽𵽏򁻢𓭁񒺡🽰񉿇񌲭񾏢󘔨󥁅􏳖𒚆𔀡񠀜􁻎𿔕򀲼󕼞򵴬񓨕􍲿󛿡𱐔󢓶𬃏򺢫󼥹񟬌󾹐𝻮󊱼񈨖􉫠񡱿񒇼󙄔𰪋񏅎𡌮􄌢𛵲򈆡򺬈𩳌󯓎񋃢󠒄󄷪􄾍񫻬󫕇􀣞񇌃񴜅󹵓񁳢󟉒𰀀");

struct Estimate{float value=0,pt=0,goal=0,receipt=0,window=0,avoid=0,room=0,door=0,prior=0,exit=0;bool clean=true;};
static Estimate infer(float *x,const float*ref){
    static constexpr int use[48]={4,5,12,13,14,15,16,17,18,19,20,21,23,24,25,27,48,49,50,51,64,65,67,68,69,72,74,93,98,109,114,115,116,117,120,121,123,124,125,128,130,149,154,165,170,171,172,173};
    for(int i=0;i<48;i++)x[176+i]=x[use[i]]-ref[use[i]];
    alignas(32)float a[80],b[40],z[16];layer0.run<false>(x,a);activation235(a,80);
    layer1.run<false>(a,b);activation235(b,40);layer2.run<false>(b,z);
    static constexpr float w[3][15]={{1.35f,.29f,.16f,.14f,-.18f,-.15f,-.095f,.11f,.11f,.022f,.075f,.065f,.042f,.026f,0.f},{1.35f,.51f,.13f,.16f,-.13f,-.21f,-.073f,.078f,.073f,.07f,.09f,.046f,.022f,.01f,0.f},{1.35f,.7f,.09f,.06f,-.08f,-.29f,-.06f,.062f,.04f,.11f,.047f,.007f,.005f,0.f,0.f}};
    float spare=x[0]*64.f-std::max(0.f,6000.f-x[8]*3200.f)/720.f-(x[1]<-.5f?4.f:0.f);
    auto smooth=[](float u){u=std::clamp(u,0.f,1.f);return u*u*(3.f-2.f*u);};
    float late=1.f-smooth((spare-4.f)/21.f),early=smooth((spare-18.f)/40.f);
    Estimate e;float expected=0.f;
    for(int i=0;i<15;i++){
        float c=(1.f-late)*(early*w[0][i]+(1.f-early)*w[1][i])+late*w[2][i];
        if(i==5&&x[1]<-.5f)c-=.045f+.05f*late;
        z[i+1]=prob(z[i+1]);expected+=c*z[i+1];
    }
    e.value=.44f*z[0]+.56f*expected;e.pt=z[1];e.goal=z[2];e.receipt=z[8];e.exit=z[12];e.window=z[14];e.avoid=z[15];
    e.door=std::max(x[114],x[170]);e.room=std::min({x[93],x[98],x[149],x[154]});
    for(int i:{64,120})e.clean&=x[i]>.5f&&x[i+1]<.5f&&x[i+3]<=0;
    return e;
}
static int choose(const Frame&s,Pool&p,int&k,int&id,Memory&mem ){
    using namespace pair709;
    if(!eligible(s,p.a[k]))return 0;
    bool give=reach567::kind(p.a[k])==1;
    if(!give&&near(s,1-p.a[k].plan.r.kicker)>=2150.)return 0;
    auto menu=make(s,p,k,id);if(menu.n<2)return 0;
    alignas(32)float ref[224],x[224];
    encode(s,p,menu.a[0],ref);auto base=infer(ref,ref);int pick=0;float top=0;
    for(int i=1;i<menu.n;i++){
        auto o=menu.a[i];int type=o.kind;
        if(type==1||(!give&&!o.run))continue;
        if(type==2&&mem.wait715+1==s.t)continue;
        if(allowance::used(8100))break;
        encode(s,p,o,x);auto next=infer(x,ref);if(!next.clean)continue;
        bool worse=next.room-base.room>.105f&&base.room<.60f&&base.door<=next.door&&next.goal+.015f>=base.goal;
        if(give&&base.clean&&!worse)continue;
        float val=next.value-base.value+.2f*std::min(0.f,proposedScore[o.j]-proposedScore[k])+.24f*(next.receipt-base.receipt);
        if(give&&(worse||!base.clean))val+=.16f*next.avoid;
        val-=give?.03f+(type==2?.038f:0.f):.11f;
        if(val>top){
            auto&v=p.a[o.j];auto old=v;apply(s,v,o.run);
            bool ok=method686::feasible(s,p,o.j,o.id);v=old;
            if(ok){top=val;pick=i;}
        }
    }
    if(!pick)return 0;
    auto o=menu.a[pick];k=o.j;id=o.id;apply(s,p.a[k],o.run);
    if(o.kind==2)mem.wait715=s.t;
    return give?1+o.kind+10*o.run:100+o.run;
}
}

namespace control732{
using Pick=pair709::Option;
using Menu=pair709::Menu;
static bool available732(const Frame&s,const Act&v){
    return pair709::eligible(s,v)&&reach567::kind(v)==1;
}
static Menu shortlist(const Frame&s,Pool&p,int k,int id,const Memory&mem){
    Menu a{};
    if(!available732(s,p.a[k]))return a;
    auto b=pair709::make(s,p,k,id);
    int best=-1;
    for(int i=0;i<b.n;i++){
        auto o=b.a[i];if(o.run||(o.kind==2&&mem.wait715+1==s.t))continue;
        if(o.kind==0)best=o.j;
        a.a[a.n++]=o;
    }
    int j=-1;float quality=-1.e6f;
    for(int l=0;l<p.n;l++){
        auto&v=p.a[l];auto&r=v.plan.r;auto&c=r.ball;
        if(l==best||v.source==31||r.kicker!=p.a[k].plan.r.kicker||reach567::kind(v)!=0
            ||c.full<1||r.slack<3||c.t<3||c.t>20||c.t+3>s.left)continue;
        if(best>=0){
            auto&d=p.a[best].plan.r.ball;
            if(norm(d.q-c.q)<680.&&std::abs(d.t-c.t)<3)continue;
        }
        float q=proposedScore[l]+.065f*std::clamp(float((c.q.x-s.b.x)/2500.),-1.f,1.f)
            -.055f*std::clamp(float((std::abs(c.q.y-4000.)-1200.)/2100.),0.f,1.f)
            +.045f*std::clamp(float(c.full/220.),0.f,1.f);
        if(q>quality){quality=q;j=l;}
    }
    if(j>=0){
        int pose=p.a[j].meet;
        if(s.left<=64&&!allowance::used(7420))pose=method686::assess(s,p,j).id;
        a.add(j,pose,0,0);
    }
    return a;
}
static bool valid(const Frame&s,Pool&p,Pick o){
    if(!method686::feasible(s,p,o.j,o.id))return false;
    return true;
}
static void inputs(const Frame&s,Pool&p,Pick o,float*x,const float*root){
    alignas(32)float u[224]{};
    angle683::capture732=x+176;
    pair709::encode(s,p,o,u);
    angle683::capture732=nullptr;
    std::copy_n(u,176,x);
    auto e=head715::infer(u,root?root:u);
    float aux[]={e.value,e.pt,e.goal,e.receipt,e.window,e.avoid,e.room,e.door,e.exit,float(e.clean),float(o.j),float(o.kind)};
    std::copy_n(aux,12,x+192);
}
}

namespace adv740{
static const Tensor<271,16> linear(U"𪣲򃴒󈏳󡚗󲏊𔢇񍹲񼼽񎁞󃭅򻯃󒁤񪏫󍌫񎨪򥤾򻋉󣤡񋞓󹈽򵏑񌵲񎎰􈄽𨑄򳷲񳐣󎲩򄎡򂹢񊈯𼈺񣧭󣫜񢫓򱠕󒎭󃂎񊝅󴰺󴫊󓩩󒢳򭹣󰎭󭨯񋡷𔜻󵑆𣩽򰠣򰐅𒀿􀴄𔁿􀈄􏀠񐃽𖂰򀯹􌁐򠋾𖿠𠜊𓀰𠈀𗀠񀐀𐀐𐄃𐀰񀄃𐂀񀌄𐀀񀀁𓀀𰇽􏿐򐗿𑀠𠌎𑀟􀀁𑀠𠀁𐀟􏴁𓿰𠄁􌾯󏳾􏀏񰀅𘾯􏳻𓀰𐓿􌀠𠨁𚀏󟨂􏾿􀏼𓀀𐃹􏁠𐏿􍀰𠈁𓀠𰀆𑿰🴀𐀠𯸁𒿰񀀃𑿀🿻􏿠𐋿𑀠𰈂𓀐𰃾𔀯􀄂𑀟􀀀𒀐𐀀𔀐𠀀𐿰𐈁𒀰𰄂𑀐񟼀𑀠𐈀𑀐𰄀𒀀𿸂𑀐𯻺􌾏󯬂􇀟󡀏􊀯򿰁􏿯􏻾􍿯󿿽𐿐刀𔀟󐇽𕿏􏼀𐿟􏼁􍀐𯼂𐿿􀀀􏿐𿼁𑀀𐀀𑀀𐈃𑀀𰈀􏀐𐐄𐁠𐧽𒿐𠈈𑀠񠃾𑁀𰘁􋀟􀐄􊀰𰈄𘁿􀣽𚾀񀏾􎼟򯼆􍁰񟸃𒂯򿟮𓿑𯀃𖿯󏨁􊀏񠈂􎀯󀏿𒾠🷽𑿀🻾𑿀𐇹􋿿󠀅𑿐𯸄􌿀𰈁𤿯􀋽𐀀𐀁􏾯􏸁𐿐𠈀𐿿􀃿𐿟􀄀𐿰𠀁􏀏􏼀􏀀🼀􎀀𠃽𐿰𐌀􍀏󰇽􌀐𰄒􎿠🴁𑀀𠀂􋿠𐄀􏀐𠄀𕁰𠷾􌁯󑧿𚽡𯴈𒿀񐘃𘁀򐈄𑾟򐰂𔁰𐀀𐀀𠀀𑀏􀃿􏀀🯹𐾯􏟿𕽟􀏹􌁏򰀁𖁰򀈊𘿐򰇽𕿿󐘄𖀏򰃹𓽿󿸀𔼿初􊀏󯳻􌾿󀀄􏿠𰀃􌿟󏴂􌀿򿸅􏀀🴃􍿐񀛾􈀏򟻾􍀠𐇿􋀟􏧰􃂟񀘁𗂏🏻𚀰𿐆􏿀񰇾𑾯󑜒𑿏󯻿𐿠𠄀𓿰񐄅𑃀񿬅𐀐𠄀𒀀𠃿𐿰𐇿𑀟􀃿刟󿴀􎀀𠄀􎀟刟刟􏼀𑀏􀀀􏀐🼀􅽏󯈉𗀠𱧾􉁀򟿶𒿏󰇼𒀀񀏽𐀏󰋾􎀠𠄀𐀐𿸁𒀐𰄁𐀐𐗾􉿯򟯼􊾰𠄁􍀿󿧾𐀠𐈀𑀰𠇿􏀟􀀂𐀏􀃿􎿿刟𒿟󰃿􏿠𐈀𑀀𠀁𑀟􀀀𐀠🼂𒀐𰄁𔂏󠀀𕀐𰃿𐿿􀄀刟󰄁𑿿􀀁𐀀𿼅𒿠񰇿𒀐𠈀𑀀𠈀𒀀𐌀𐀀񀀁𐿿􀄀𑀐𐄁𐀀𰄁􏀐𰃾𐿠𯻾􏀀𯳾𒀏󰤁􇀯򠛸􌁀𯿽𕀀僧􌽏󟔃𖻟󰔀𫻰򿿶􏁰𰔊󿻠򿐉𙹠𰼅𕼿񀋶􎻀󏿶𐇐󠜀􃀠񠘄𠁎󰘀𖁐󱃺𙂐񀇿􏀏􀇿􏀐𯼀􏿰🼀𐿰🼀􎀀𐀀􍀰𐃿𑿿刞𑿿􀄁􎀠𐇿􎀐𠀂𐀐𠀁𐀀𠇿𑀏󐄀􍀰􏼀󾹟򟴉􌿐𰓺􇾟򿧼􋈀󰌂􋀏󟤆𔀀򐀋􏀐󠀊𕿀񐟿𑀏􀇿𐀏􀄁𐀯󰄁􏀠🸀􎿟􏸀􏀀𿴀𐿯􏼀􏀀𐀀𐀀𯼂𐿰𞻷𗽰󀜋𜸽􀄆𕻏񐣾􏀟󠈀𒀿􀄀􏀯􏼁􏀀🼁𑿠刅𒀀𯼀𐁏󿫽􉾿󟯻𑀐𿴃􎾯􀀂𐀟􀄂𑀏􏸁􏀀𰄀􏀏􏻿􏿯􀋽􎀀刀𐀠𐄁𒀀𐀁􏿰𐀂􌿰򐔄􊂰񐸉𐀠𠈂𖀟􏼀􎀿􏼁𑀐𰇿𐿿􀀁𑀐𰏾𒿟􀀁􏀀𠀀𐀐𐈀𑀠𐀀𓀀𠃿􏀀𐄁𐀐𐀁𐀀𠀀𒀟󰇿𑿯􏼀𑿏󰈀􏁐񏰄􎁏򀄃𐿿󐈂𓿐񿳺􌾐𐃰􉀐񠳬𛿿򠔋𑃐񾿧𓾰򐷞𖃰򠌄𐾰񟟻􍼯󰄣𘂠𠃼􃀱񠰐􀃀󰇺𔄏򠀄𡿰𐃿𐿠𐇾𐀐🻿􏀀𐃿􏀀𯼁􏀏􏴂𐀀𐃿􎿯󰇿𐿠🴁𐀟􏸀𑀀𠄁𐀀𠀀𐀯􀄁􎀐񐌃𒁀𰌀􎁐񐀂𔿯󯻼𐀠𯿽𐁠񐀀􍿰𐃿𑿿򰋽𑿿􏼃𐀀🻿𑿐𠏾𑾿􀐈𒿿󰄁𑀀𿼃𕀐񠄀𚀠𠈀􋾏󯟿􊀯󿻾𒺯򐃸􎿏󐃻􏿟򀏹􏀞󯻾􊿰𯳷􊿯򟘂􃿰𩒖𐿏󏸁𔀰񀈄𒀰🸅𔿰𰓾􍿯󐀂𑿿󠀆𔀀🷿􏀀𐀀􊀯󰇿􏿰񐃿𑿿􀃾𐀿󯿻􎁀񰇿􏀀刃𑿰񀔀𕀐𐬁𑀐🯸􎾟󯨃􋁟􀇰􉿿򟻿􋿟򏬀􅿯񿼂􁿟󿧼𖿿򠋻𐽰𯯾􎿟󯼀􊀎𝣚󥺝򠇦􅀪򟳭󧷟񐌖𛄮𐰙𷂎󢠑𞁱𿴘𬂱󖑿򬽀𔴡𫻡񁏔󯂎𯷸󠏌񛼐򑃏񽌅󸰽𛷜𕆍󪃼񭳡񀳄󴲏򳷷񐽔𠛱􌷃󿄖􊌯򠌈𐂀𠄋𑀐𞨀􎀐򏻾𑿠🬄􋀯󰃽􊾿󰀚񒋵𢉏񞠝𾫠񌅮򤠥􅾐񏨄􍁐񾻙𑾰񿇷𔀐刁􏀠𐀀𑿠񠈁𐿰刃􏿰𠀀𑀟󰔁𑀏􁀈􄁯򁃮𜿟􏜅􁽀񿗬􄅟򰛹𭾏𐋰𵾰񿠌􋿠񟬃𑿀򟴃𓁿󿻾𓀠𰀀􏁯􏸀𑀰𿸂𑿰𰈀𒀐🸂𑀀񀇿𑀠🳼𑿐𯴃𑿀𐈆刟󠄂𒀀𰄀􎀠𠀃𑿰𠈀􌿀𯴁􍀰𯰀𒁯􏿽𑻟򀻹𚻡񯌄𒂯򱄎􉃏􀀁𐀏󰏿𑀟󀈁𑀀𠌂􎀯󰓼𒀠🸀𒿠𿻽􏀯󰇾𐀠𠇽􌀀🸁𑀏􀃿􎿿􀀀𑀟􀄀􏿠񀘃𖁰𠟼𐁯􀓾𓁟󟼄􏀰𰔀𓿟󯰄􏿰񀋿􎿟󠛾𒁰𯜅􍀟􏹊𖭠񚵀󩼿񀏸􁅀򠒺𖁟󠋼𘽿󠏽𐿐򏼃􍂠񿸈􌂏󟠄𐀠󏬁𗿏󿳿􍿯򰇾􎀀𯼁􎿏􀈃𑀯􀛻􍀰🼁𒀀񀃿􎀟􀃿𒿿􀃿𐀀🼀𑀐𐀀𐿰𠄀􏾰𠀁𐀠񐄃𒁯􀈂𐿰𯼂𔀟󿷿􎀟򰔃􍀀刂𐿐𐣼􇿟򎗡𒁰񏌆󺽯󯘄𐿀񏼄􆾿􏻭𱀏򐋾𚀏򟿳􉼿񰀁𤁟򐃿􆿯󰇾􏿐񐇿􏿰񐓿􎀏󰄂𑀰񀌀𑀀񯫿𒀐񄈲󭍎򟳥󰐓񑓘􅾒󾜂🺏󐧾𦄚񫫾🂠򠐁𒀰񀘂𐀏󐠀𚿐𯸅𒿯󠇿𑿀𿼄𔿐𠄂􏀐𰃾𐿿􏳾􏿠𠓽􎀏󰀀𑀐𐈀𐀀🸁𑀀𠀄􍽐񐏸􇂝󟳾􍁟򟿻𓀟󰇿𑿰񀀂𒀠𠄁􏿯􀃽𑀀𠃼􏀯刟􎀟􏸀􎿯󠃽􌿰񠏽𑿯􀌅𒁐𠈀􍀯􀄀𑀰񐄁𑀀𯼀􏀏􀀀􏿰𐇿𑀀𐃿𑀟􀃿𐿿󰀀𐾀𐤁𗁀򰫾􊽐򠃼𐂀񰏼𒾰񟳿𑀿􀈁𒀿󟸁𒀀񏷿􎿟􏿻𑀐𐋾􏀠𐈁𓀐𐀁𒀠𐀂􎀀𰀂𐀠𰃿𒀯󿼀𒀀𠄁𑀏􀈂𐀐𯴀𑀟󀄈𔂰🴄𚿯󀗻􎀰򎷺𛾠󟧿𐿟􀓨𣁿򠴁􄼿𮻲󾼯񿼆󺾏񯋲𓀯􀓿𐻟򁓾𗼰󿸂􏁰񠐎􉂠󀈇􈽏󟓷𗿿󠄅𐁀𐟿𒿠񐏾􏀐񀃿􏿰🸀􏿰🼁􎀏􀀂𐿟􏸁􏿠🼁𒀠𐃾𐀐𰄁𐀠𠄀𐁯󠄁𑄏󯸌􅰰񐁉񼇰򽰑𚾟𑜦𫆑򰼓򑲟񯤕𐄁󯯿𓀀񯬄𓾠𰀇􎀯􀓼􏀯􀌁𒀏򿳽􋀯󿸂􏿠🼀􏀀🸁𒀀𐃿𐀐🸀􏀐𐀀𐿠𐀀𐿰񟏭􃿮󯫴𾇰򿄅𜾏刊􏿯󰀁𑿏󰈀𑿿󿼂𑿰🼁𑿠𰈂𑿰𠇿𓀏󰋻刟󀋾𒁏󠄀􍁠񯼆􏁟󟴄𐿰𰀄𖿰刃𐿿􀃾𒿿刞𐿿􀀀𑀀🼀􍀠𐇿􏀀𐃻𐁯󏼆𔀏񟤀􏿀🴂𐀀刁􎿿􏷾􏿠𐇿𐁀𿸂􎀯󟸂𓿟􀀃𒿯󟴂􍀯󠏿􏀏􀄀𐿐𿷿𒿰񀀁𒀐𐄅刟􀈀𐀀𐀁𐀀𠀁𑿐𐀀􏿏󯷼􋁀𿴁𙁰򠃼􎾿󏻺𐿀򯧽𗿀򁈋􋀐񟣱􄽰򑀀󪀠򀫩𐾟񿠂𘀠򏤍𖀰𿟽𞂀𠣳𐂟󀳫􆃠񠛻􆉿󯴊𓁀𐔀𓀿􀐁􎿰𐄄𑀏􏼀􏿯󰃿𐿰𿴁􏿰𰇿𑿰񏸀𐀐𠄃𐀟􀄁𐀟􏼀𐀐🼃𐀀𠀇𑾰𿬈􌀐񯷼𧽿󐇺𐀰𐄃􏀰񟼁𘾰񠀂𒀀𰀁𒀏򰓿𒿿􀄂𑀐𯻽􎿯󠄂􋀐񠛾􌿯󠄁􍿟󯿸𓿏􀠆𘿏􏻺􆿿򯷶𓿿񐄉𗿿󿟾􎾯󿟻􏿟󟨂𓀿򿿺􌂐񏬆􈀿򠌋􏾯􏫿𓾠򐇺𓾠򏰀𖿟󑟷􍀯򰄄𐀐񀀃𓀀𠣻𖀐񀈃𑿀分􋀠񀇽𒀀𠋾𔿯󀃼𐀀𰈂𑂿󯷿􌁀򏼅􏿯񠣾􍂀𰧼𔿿򟟾􆀏򐌃󻀐󏻿􏽰𯳾𔀐񏤂𖀰𿧾􌿿󰏾􎿏񰏽􆿟򰃽􉀀🳿򏌋񣂲񎯿񢇹𨅘𡔴򿾏🷳􄶌񾋘𚲤𣋮􁾷𞖁􉠐󚮸􌽂񦟉󽻨𥙿𩟱󷼮􌿓󸇫𩒗􁠃𖁰󐔄𔿐򿿺𴾿𠤅𓶮򞧘󖾼󝳻𧿭󧿟󱁐𿰀􌂯创𐿿󠄑𑿟򟬅􉀰񀔆􏀿󿠅𐾰񑻨󅳋񎦩󯶟򰒙񔃝򬀥𧽑񟈊􁻓󗿽𢻃𡷴􎿠𯸁􏀠𐀀𒀰𠃾𑀀𠄁𐀟􀇾𐀠񀈀𑀜􏈫􅇝𢰎𩿡򀠐􄻲񀗾𕂏򱛫𔮰𐃺􀄐🳿􎿟󯼆􌿯󏼎􀁀񯷿𓀏񟏼𜾰񮬀􈾠񀃾􋂰񟤄􆾿󏜂𒃀񠤈𓾎󏔆􀂞󂈉𙀀􀰅􁽠󠏺􏁏󁻲𧮀韠􊄏􏷾􍿏󟼅􌿟󀀏􁁀񯳾𚂐񰻷􉀯񒈁􌂐򐐈􍿟󯯽􋻐􀋾􏀐𐠆􊿠𠈁𑀀𿼁𑀐𿰁𕀠𠄀􏀏􀋿𐀀𐃿𐁀🼁𒁀򐔁𑀐񟬨􇾏𐐂󬽑􏬓󹉀򏜅𵅰􀣴𪽯򟯫𒁯򱃪𐾰񐨈􃿰𰘄𗀰𰣼𖿠𰓼􏁠񏻿𑿰𠄁𑀀刂𑀏􀄆𖀀򟸌𜀠𯸃𓿯󰛿𧀞󠻨󾼁򀳽𚹐􁀃󻵏񑛱𘮦򟈀􍿊𴇺󼆸񏑛󒙮󆜰󧁾񺫢𝸦𺄊񵾦􀭄𩷏򡭅𘁀򦛁󾐠𓌒񾃱񏷴𗘮􏐴􃁑񀔐𨈰𰓾􈁰󀌄𠀠򐌁𓂐󯼋𑿍򠏼𖀰򟯰􈼿򞫾􀀀𐯷𔾟𰬇􊀏􀋢𓁐𐟮󿿰񯨄𑿐񯳮𖿰򀃾𘿿󰇽𠁿򐟻𲺠񀜅􏹐𰨇􇑀𻣵󎄫򍘔񄿐𼼛𓯲񠳩𡺁󎧳𮄞􏸄𓄎򠀀𑀀𐐁𐁐🰀􊿠𐀀");

struct Value {float net,goal,bell,dom;};
static void engineered(const float*x,float*o){
    int n=0;
    auto put=[&](float v){o[n++]=v;};
    auto clamp=[](float a){return std::clamp(a,0.f,1.f);};
    float t=clamp((x[0]*64.f-14.f+5.f*x[1])/45.f);
    float w=std::min(x[93],x[98]),v=std::min(x[149],x[154]);
    for(int i:{176,184}){
        float ax=x[i],ay=x[i+1],bx=x[i+4],by=x[i+5];
        float joined=std::max(0.f,ay*by);
        put(joined);put(joined*std::max(std::abs(ax),std::abs(bx)));put(std::abs(ay));put(std::abs(ay-by));put(std::abs(ax-bx));
    }
    float access=std::min(x[114],x[170]),time=x[0]*64.f-x[18]*12.f-std::max(0.f,6000.f-x[14]*3200.f)/720.f;
    float race=std::min(x[68],x[124]),gap=std::min(w,v),open=std::min(x[109],x[165]);
    put(std::max(w,v));put(gap);put(std::clamp(gap,0.f,.55f));put(std::max(0.f,.3f-gap));
    put(std::clamp(race,0.f,.8f));put(access);put(std::max(x[114],x[170]));put(open);put(std::clamp(time/12.f,-1.f,1.f));
    put(clamp((time-6.f)/18.f));put(x[192]*t);put(x[194]*t);put(x[193]*t);put(t*x[48]);put(t*x[49]);put(access*t);
    put(open*t);put(gap*t);put(x[18]*t);put(x[192]*(1.f-x[201]));put(x[195]*x[194]);put(x[57]*x[25]);
}
static Value estimate(const float*x,const float*ref,int left,int behind){
    static constexpr int index[128]={0,1,4,5,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,33,34,35,36,48,49,51,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,72,73,74,75,78,79,80,81,82,83,93,98,109,110,111,112,113,114,115,116,117,120,121,122,123,124,125,126,128,129,130,131,134,135,136,137,138,139,149,154,165,166,167,168,169,170,171,172,173,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,76,132};
    alignas(32)float d[288],v[16],a[32],b[32];
    for(int i=0;i<128;i++){d[i]=ref[index[i]];d[128+i]=x[index[i]]-d[i];}
    engineered(x,a);engineered(ref,b);
    for(int i=0;i<32;i++)d[256+i]=a[i]-b[i];
    int to=0;
    for(int j=0;j<288;j++)if(j!=22&&j!=33&&j!=34&&(j<128||j==130||j==131||j>136)&&j!=150&&(j<164||j>169))d[to++]=d[j];
    linear.run<false>(d,v);

    float m=std::clamp((left-14.f-behind*5.f)/45.f,0.f,1.f);m=m*m*(3.f-2.f*m);
    float a0=v[1]-v[2],a1=v[3]-v[4],a2=v[5]-v[6];
    float sum=1.32f*a0+(.75f-.39f*m)*a1+(.10f+.085f*m)*a2-(.085f+.10f*m)*(v[7]-v[8])
              +(.08f+.05f*m)*(v[9]-v[10])+(.09f-.025f*m)*(v[11]-v[12]);
    return {.21f*v[0]+.49f*sum+.9f*(v[14]-v[15]),a1,a2,v[13]};
}
static int decide(const Frame&s,Pool&p,int&k,int&id,Memory&mem ){
    if(!control732::available732(s,p.a[k]))return 0;
    auto m=control732::shortlist(s,p,k,id,mem);
    if(m.n<=1)return 0;
    alignas(32)float ref[204],x[204];
    control732::inputs(s,p,m.a[0],ref,nullptr);
    int chosen=0;float best=0;
    for(int i=1;i<m.n;i++){
        auto o=m.a[i];
        if(allowance::used(8540))break;
        control732::inputs(s,p,o,x,ref);
        if(x[201]<=.5f)continue;
        bool relief=ref[201]<.5f||(x[198]-ref[198]>.105f&&ref[198]<.75f&&x[199]>=ref[199]&&x[194]-ref[194]>=-.06f);

        auto r=estimate(x,ref,1200-s.t,s.scoreDiff<0);
        if(r.goal< -.04f)continue;
        if(s.scoreDiff!=-1&&r.bell<-.015f)continue;
        float v=r.net+.1f*std::min(0.f,x[192]-ref[192])+.075f*std::min(0.f,x[27]-ref[27])+(relief?.1f*r.dom:0.f)-.035f;
        if(v>best&&control732::valid(s,p,o)){best=v;chosen=i;}
    }
    if(!chosen)return 0;
    auto o=m.a[chosen];k=o.j;id=o.id;
    if(o.kind==2)mem.wait715=s.t;
    return o.kind==0?(chosen==1?1:2):o.kind==2?3:5;
}
}

inline Team solve(const Frame&truth,Path&path,Memory&mem,Trained&pol){
    Frame s=truth;evaluated235=0;
    Model net=trained();

    phaseEnd=440;
    bool requestWave=false;
    if(s.scoreDiff>=-1&&s.scoreDiff<=0&&s.left>100&&s.left<=735){
        requestWave=s.left>=112&&!mem.wavePlan;
        phaseEnd=requestWave||mem.wavePlan==2?1200:mem.wavePlan==1?100:phaseEnd;
    }
    if(s.scoreDiff>=-1&&s.scoreDiff<=0&&s.t+s.left==1200&&s.left>100&&s.left<=222){
        phaseEnd=1200;requestWave=false;
    }

    Discovery d;Pool p;
    cold137=false;turnCount=-1;enrich137=turnGrid=false;arc::attack147=true;
    p.limit=36;
    bool timed=business(s),late=timed&&s.left<=100;
    // A mode selects a receipt contract. An ordinary pass may go to a runner or to the same player.
    int plan=timed?(s.left<=29?3:2):0;
    d.collect(s,path,mem,net);
    auto add=[&](Route r,int kind,int mode){
        if(p.n>=p.limit)return;
        Act v{};
        if(materialize(v,s,path,mem,pol,r,kind,mode))p.offer(v);
    };
    auto emit=[&](Bin bin,int kind,int mode){if(bin.any())add(bin.r,kind,mode);};
    // The full-size actor has independent slots for immediate, maximum-margin and later shots.
    if(d.late.any()&&d.late.r.ball.full>=-120)emit(d.late,1,3);
    if(d.secure.any()&&(s.left<22||d.secure.r.ball.full>=-40))emit(d.secure,1,3);
    if(d.quick.any())emit(d.quick,1,3);
    if(d.spin.any()&&(d.spin.r.ball.full>=0||s.left<=19))emit(d.spin,2,3);
    // Turn and goalkeeper policy nominate routes regardless of the legacy wind vote.
    if(solo(s)&&s.left>=6&&s.left<=76&&s.scoreDiff<=0&&s.scoreDiff>=-1){
        int who=available(s.p[0],s.b)?0:1;
        Route r=d.wall.any()?d.wall.r:d.move.r,sw{};
        turnCount=-1;
        if(turn::changeSide(s,who,sw)>300)add(sw,4,plan);
        emit(d.wall,5,plan);
    }
    if(solo(s)&&s.left>=12&&s.left<=105){
        int who=available(s.p[0],s.b)?0:1;
        auto base=d.wall.any()?d.wall.r:d.move.r;
        rebounds(s,path,who,base,pol,d,net);
        for(int i=0;i<5;i++)emit(d.body[i],5,plan);
    }
    // Opening repertoire from the short-window study. Running with the ball has a real acceleration.
    if(s.left>=5&&s.left+s.age<=32&&s.age<5&&mem.control.ours&&available(s.p[0],s.b)){
        int favorite=s.age?8:opening54(s);
        int dir=s.b.y>s.p[2].p.y?1:-1;
        auto shortPlay=[&](int arm){
            if(arm==8){
                Act v{};
                if(!d.move.any()||d.move.r.kicker||!materialize(v,s,path,mem,pol,d.move.r,21,3))return;
                auto&a=v.action.team.a;a[0]={35,20*dir,0,0};
                assign(a[1],roundedAccel(unit(V{9200.,4000.-dir*1250.}-s.p[1].p)*40.));
                v.action.next=previewBall(s,v.action.team,v.action.goal);v.tap=s.t+1;
                v.follow=SupportRun{};v.receiver=-1;v.due=-1;
                p.offer(v);return;
            }
            if(arm<10)return;
            int num=arm/2-5,h=num<5?6:num<10?8:10;if(h>=s.left-3)return;
            double angle=(num%5)*.29+.06,rad=tab.radius[h]+385.;
            V aim=s.p[0].p+V{std::cos(angle)*rad,dir*std::sin(angle)*rad};
            auto k=targeted(s.b,aim,h,num>=10?(dir>0?2:1):0);
            if(!k.x&&!k.y)return;
            Route r{};r.kicker=0;r.intent=Intent::Pass;r.ball.who=0;r.ball.k=k;r.ball.t=h;
            Ball u=s.b;u.vx=k.x;u.vy=k.y;
            double room=4500,react=4500;
            for(int j=1;j<=h;j++){unsigned w=0;if(ballStep(u,&w))return;
                r.banks+=w!=0;r.walls|=w;if(j==1)r.next=u;
                enemyGaps(s,path,u.pos(),j,false,room,react,true);
            }
            r.ball.q=u.pos();r.ball.full=room;r.ball.lag=react;
            r.slack=500.+tab.radius[h]-norm(u.pos()-path.center[0][h]);r.gap=runnerGap(s,path,0,u.pos(),h);
            if(closing::flight.possible(r.ball.q,s.left-h))add(r,20,3);
        };
        shortPlay(favorite);shortPlay(8);
        if(!s.age)for(int arm:{14,18,24,26,36})shortPlay(arm);
    }
    for(int j:{2,0,3,1})emit(d.race[j],6+j,plan);
    emit(d.advance,10,plan);emit(d.shift,11,plan);
    if(timed&&s.left>=22){emit(d.hold,12,1);emit(d.stall,12,1);}
    emit(d.attack,13,plan);emit(d.carry,13,plan);
    if(d.move.any()&&(d.move.r.ball.full>0||s.left<16))emit(d.move,14,plan);
    if(s.left<=30)emit(d.loose,15,3);
    for(int j:{3,1,2,0})emit(d.width[j],22+j,plan);
    for(int i:{2,1,0,3}){
        emit(d.old[i],22+i,plan);
        emit(d.latePush[i],10,plan);
        emit(d.gate[i],6+i,plan);
    }
    if(!p.n)emit(d.move,14,plan);
    if(!p.n)std::abort();
    p.inspect(s);
    if(!allowance::used(4150))safer274(s,path,mem,pol,p);
    // A committed ball turn competes in the regular pass, support and
    // deadline tournament. It owns its acceleration until release.
    int before=p.n,capacity=p.limit;p.limit=N;
    if(1200-s.t<=235&&!allowance::used(4750))softPool(s,path,mem,pol,p,plan);
    p.limit=std::min(N,capacity+p.n-before);
    p.encode(s,mem,d);
    int winner=compete(s,path,mem,pol,net,p,d);
    if(!allowance::used(5470)&&s.left<=105&&s.left>=8){
        int best[2]={-1,-1};int initial=p.n;
        for(int j=0;j<initial;j++){
            auto&v=p.a[j];auto&r=v.plan.r;
            if(r.intent!=Intent::Pass||r.ball.t<3||r.ball.t>=s.left||v.receiver!=r.ball.who||v.due!=s.t+r.ball.t)continue;
            int f=r.kicker==r.ball.who?0:1;
            if(best[f]<0||proposedScore[j]>proposedScore[best[f]])best[f]=j;
        }
        p.limit=N;
        for(int j:best)if(j>=0&&!p.a[j].plan.r.soft&&j==winner){
            for(int k=1;k<=8;k++){
                Act alternate=p.a[j];alternate.meet=k;p.offer(alternate);
            }
        }
        if(p.n>initial){
            p.encode(s,mem,d);
            winner=choose(s,net,p);
        }
    }
    if(s.left>=2&&s.left<=18&&s.scoreDiff>=0&&s.t+s.left==1200&&!allowance::used(6600)){
        p.limit=N;
            if(outlet220(p,s,path,mem,pol)){
                
                p.encode(s,mem,d);
                winner=choose(s,net,p);
            }
    }
    if(s.t>=whistle437::S){
        auto &m=whistle437::menu;
        if(p.n>64||winner<0||winner>=p.n)std::abort();
        m.n=p.n;m.best=winner;m.solo=solo(s);
        for(int j=0;j<p.n;j++){
            auto&v=p.a[j];auto&r=v.plan.r;auto b=r.ball;int x[12]={
                int(proposedScore[j]*1.e6f),r.soft?4:r.intent==Intent::Shot?3:!r.kicks()?2:r.kicker==b.who?0:1,
                r.kicker,b.who,b.t,b.k.x,b.k.y,v.meet,r.banks,int(r.contact),v.proof,v.source};
            std::copy_n(x,12,m.x[j]);
        }
        winner=whistle437::choose437(s.t,s.scoreDiff);
    }

    winner=release571::rank(s,p,winner);

    run577::start=p.n;
    if(!allowance::used(6260)&&s.left>=20&&s.left<=175&&s.scoreDiff<=0&&s.scoreDiff>=-1&&reach567::kind(p.a[winner])!=3){
        p.limit=N;
        for(int q=0;q<2;q++)if(d.beat577[q].any()){
            bool duplicate=false;
            auto&r=d.beat577[q].r;
            for(int j=0;j<p.n;j++){
                auto&v=p.a[j].plan.r;
                if(v.kicker==r.kicker&&v.ball.k.x==r.ball.k.x&&v.ball.k.y==r.ball.k.y)duplicate=true;
            }
            if(!duplicate)add(r,27+q,plan);
        }
        if(p.n>run577::start){
            float saved[N];std::copy_n(proposedScore,run577::start,saved);
            p.encode(s,mem,d);choose(s,net,p);
            std::copy_n(saved,run577::start,proposedScore);
        }
    }
    winner=carry571::rank(s,p,winner);
    if(!allowance::used(6260))winner=choice601::rank631(s,path,mem,pol,net,p,d,winner);
    ++angle683::epoch800;
    int new686=p.a[winner].meet;
    if(!allowance::used(7360)){auto m=method686::choose(s,p,winner);winner=m.j;new686=m.id;}
    if(!allowance::used(7870))head715::choose(s,p,winner,new686,mem);
    if(!allowance::used(8200))adv740::decide(s,p,winner,new686,mem);
    auto result=p.use(winner,s,mem);
    mem.meet=new686;
    auto&chosen=p.a[winner].plan.r;
    if(chosen.soft){
        mem.softEnd=s.t+6;mem.softA=chosen.required;
        if(s.flip)mem.softA.y=-mem.softA.y;
    }else mem.softEnd=-1;
    if(requestWave)mem.wavePlan=margin212[winner]>0.f?1:2;
    auto&finish=p.a[winner];
    
    if(finish.proof>=2&&finish.plan.r.intent==Intent::Shot&&finish.plan.r.ball.t>=3){
        mem.shotEnd=s.t+finish.plan.r.ball.t;mem.shotPlayer=finish.plan.r.kicker;mem.shotMode=3;
    }
    return result;
}

}
// Predict the next holder with two opponent responses. Evaluate the off-ball
// player's options at the predicted release, not at the present ball.
namespace lead602 {
struct Menu{
    int n=0,u=0,w=0,eta=0;
    V move[7]{};float x[7][128]{};
    struct Lane{
        int n=0,free=0;
        double best=-8.,room=-1.e6,speed=-100.,progress=-3.,wide=-8.;
        void see(const Frame&s,const Route&r){
            auto&b=r.ball;int left=s.left-b.t;
            if(left<1||!r.kicks()||r.own< -36||r.slack<0||b.t>24)return;
            int need=unified::flight(b.q);
            bool real=left>=need;
            bool safe=b.full>=28&&r.gap>=-45&&r.slack>=8&&r.own>=-10;
            double margin=std::min({b.full,r.gap+85.,r.slack*2.3,r.own+130.});
            n++;free+=real&&safe;room=std::max(room,margin);
            double adv=(b.q.x-s.b.x)/3000.,cost=std::max(0.,std::abs(4000.-b.q.y)-1900.)/2100.;
            double value=.0013*clip(b.full,-480.,410.)+.001*clip(r.gap,-460.,250.)+.001*clip(r.slack,0.,210.)
                +.18*adv-.20*cost-.024*b.t-.56*!real-.31*!safe;
            if(safe){
                speed=std::max(speed,double(left-need));progress=std::max(progress,adv);
            }
            best=std::max(best,value);wide=std::max(wide,value-.25*cost+.6*adv);
        }
    };
    Frame project(const Frame&s,const Team&t,V a,int mode)const{
        auto g=arc::initial(s);Frame f=s;
        for(int step=0;step<eta;step++){
            soccer::Action y[4]{};
            y[u]={t.a[u].ax,t.a[u].ay};y[w]={int(a.x),int(a.y)};
            for(int j=2;j<4;j++){
                auto&b=f.p[j];auto d=s.acc[j-2];
                V target=f.p[w].p+f.p[w].v;
                if(norm(b.p-f.b.pos())+220.<norm(b.p-f.p[w].p))target=f.b.pos()+V{double(f.b.vx),double(f.b.vy)};
                auto v=roundedAccel(mode?unit(target-b.p-b.v)*40.:d);
                y[j]={-int(v.x),int(v.y)};
            }
            if(g.step(y)>=0)break;
            Frame next=arc::nextFrame(g,f);next.scoreDiff=s.scoreDiff;next.adaptive=s.adaptive;next.flip=s.flip;f=next;
        }
        return f;
    }
    void features(const Frame&s,const Memory&m,const Motion&act,const Catch&catchAt,int i){
        auto a=move[i];auto&b=s.p[w];auto&h=s.p[u];auto q=catchAt.q;
        // Use the attacking direction and the side of the next ball as the axes.
        double sign=q.y==4000?(b.p.y>4000?-1.:1.):q.y>4000?-1.:1.;
        int j=norm(b.p-s.p[2].p)<norm(b.p-s.p[3].p)?2:3;
        float*f=x[i];int l=0;
        auto put=[&](double y){if(l>=128)std::abort();f[l++]=float(clip(y,-5.,5.));};
        auto vec=[&](V v,double mag){put(v.x/mag);put(v.y*sign/mag);};
        put(s.left/60.);put(s.scoreDiff);put(eta);put(m.control.run);put(m.follow.actor==u);
        put(m.follow.mode);put(s.exchanges*.09);put(b.cd/6.);
        vec(a,40.);vec(move[0],40.);vec(a-move[0],40.);
        vec(q-V{6000.,4000.},3000.);vec(b.p-q,2600.);vec(h.p-q,1000.);vec(b.v,225.);vec(h.v,225.);
        vec(s.b.pos()-q,1100.);vec(V{double(s.b.vx),double(s.b.vy)},800.);
        for(int c:{j,5-j}){
            auto&r=s.p[c];vec(r.p-b.p,1800.);vec(r.v-b.v,250.);vec(s.acc[c-2],40.);
            vec(r.p-q,2200.);put(norm(r.p-b.p)/1200.);put(norm(r.p-q)/1500.);
        }
        // Project both lines, including integer friction and body collisions.
        Frame base{};
        for(int m0=0;m0<2;m0++){
            Frame v=project(s,act.team,a,m0);
            if(!m0)base=v;
            auto&z=v.p[w];auto&ball=v.b;
            vec(z.p-q,2400.);vec(z.v,200.);
            put(available(v.p[u],ball));put(available(v.p[2],ball)||available(v.p[3],ball));
            put(norm(ball.pos()-q)/120.);put(norm(z.p-(b.p+b.v*tab.drift[eta]+a*tab.act[eta]))/45.);
            put((norm(v.p[u].p-ball.pos())-475.)/85.);
            put((std::abs(z.p.y-4000.)-1950.)/1400.);
            for(int e:{j,5-j}){
                V rel=z.p-v.p[e].p,dv=z.v-v.p[e].v;
                double d=std::max(1.,norm(rel));
                put((d-600.)/550.);put((dv.x*rel.x+dv.y*rel.y)/(230.*d));
                put((norm(rel+dv*tab.drift[3])-600.-tab.radius[3])/650.);
            }
        }
        Lane lanes[4];
        if(base.left>1){
            Path path(base);bool old=finale::live;finale::live=false;
            auto see=[&](const Route&r){
                if(r.intent!=Intent::Pass)return;
                bool other=r.ball.who==w;
                lanes[other?1:0].see(base,r);
                if(other)lanes[r.banks?3:2].see(base,r);
            };
            passRoutes(base,path,u,see);
            finale::live=old;relay82[u].complete=false;
        }
        for(auto&t:lanes){
            put(std::log1p(t.n)*.45);put(std::log1p(t.free)*.55);put(t.best);put(t.wide);
            put(t.room/210.);put(t.speed/14.);put(t.progress);
        }
        for(int k:{3,6,9,13}){
            auto&z=base.p[w];auto c=z.p+z.v*tab.drift[k];
            double near=1.e7;
            for(int e:{2,3})near=std::min(near,norm(c-base.p[e].p-base.p[e].v*tab.drift[k]));
            put((near-600.-tab.radius[k])/1100.);put(c.x/4000.);put((c.y-4000.)*sign/2600.);
            put((norm(c-q)-tab.radius[k])/3000.);
        }
        put(available(base.p[w],base.b));put(std::min(b.p.x,h.p.x)/2400.);
        put(std::max(b.p.x,h.p.x)/2400.);put(std::abs(b.p.y-4000.)/3000.);
        if(l!=128)std::abort();
    }
    void generate(const Frame&s,const Memory&m,const Motion&act,const Catch&f){
        u=f.who;w=1-u;eta=f.t;
        if(s.left<eta+4||s.left>205||s.scoreDiff>0||s.scoreDiff< -1||!m.valid||m.receiver!=u||m.due!=s.t+eta||
           (eta!=1&&eta!=3)||available(s.p[2],s.b)||available(s.p[3],s.b)||act.goal)return;
        auto&b=s.p[w];
        if(norm(b.p-s.b.pos())<830.)return;
        auto cmd=act.team.a[w];move[n++]={double(cmd.ax),double(cmd.ay)};
        int j=norm(b.p-s.p[2].p)<norm(b.p-s.p[3].p)?2:3;
        auto&d=s.p[j];auto rel=b.p+b.v*2.-d.p-d.v*2.;
        V wing=unit(V{-rel.y,rel.x});
        if(wing.x<0.)wing=wing*(-1.);
        auto add=[&](V a){
            auto v=roundedAccel(limited(a,40.));
            for(int l=0;l<n;l++)if(sq(v-move[l])<130.)return;
            if(n>=7)return;
            auto team=act.team;assign(team.a[w],v);int end=0;auto nb=previewBall(s,team,end);
            if(end||nb.x!=act.next.x||nb.y!=act.next.y||nb.vx!=act.next.vx||nb.vy!=act.next.vy)return;
            move[n++]=v;
        };
        V aim=unit(V{11100.,4000.}-b.p-b.v*5.);
        add(aim*40.);add(wing*40.);add(wing*(-40.));add(unit(rel)*40.);
        add(b.v*(-.43));add(unit(f.q-b.p-b.v*4.)*40.);
        add(V{28.,b.p.y>4000.?-28.:28.});
        for(int i=0;i<n;i++)features(s,m,act,f,i);
    }
    void apply(int j,const Frame&s,Motion&act)const{
        if(j<=0)return;
        if(j>=n)std::abort();
        assign(act.team.a[w],move[j]);act.next=previewBall(s,act.team,act.goal);
    }
};
}

namespace lead602{using unified::activation235;using unified::prob;}
namespace lead602 {
static const Tensor<128,24> layer0(U"𥈚󛼎񆮄𕁓󖰇򂱟񐺐򊈿򆡽𛼓𛜫󽃾򢯯󙌊񐄂󷛀򥃋򃸏􁓼𜹦󒰀򆕻󏢙𹓀󢰲񛽈󎬋􆘱򱏪񌍀񐕜󬨿񎸠􄂊􅂔𔄠󊏻񻪚󐅾𯜻򭸿󓮪񯰃󉿳򀏈񒆼񋷻󙰻򘕳󓱂𘹣󁵄񍏊񎙎񌈥򔈼𤰫򓮂򎁳󔄠񃏄𪄶񌡟󡠼𴘝󳭙򞮃󉭍񹏀򢔫񌬰𑴼񻞳󃰺󒷳󏧋𲏁򯋶󽸠􏏒􃼯񀴊𠽎󐇴􆿲񟓛𢀁󂯥񮝣𱘓𖺦󠄇󔎥򶄘󈬱񓛰𖻐񀌂􏿱𿻼𞁠򯫷􎺐񰄁􄾰󯬈􃋟򏬘𖼿񟟾􋆀򡃸𚄐򟤅􆻑𮸖𐿀򎼁𢺠󀬨􊂏󾴁󿁱񟓶􅄰𠔓𕾏𠋿􈀐򟼁𙿀񠐀𑀯򿳵𒴓𱫲𸄍񚷔􆺃򑓪𯼄𮠎󲃭󟏨􀽨򲈓𲁡󠗕𩨊󬴈񐧳񟥘󲄬𝨁􁀯񏷰􎂀𠛿𗁏󏸁𤁀򟀇􁽰񰟴𚿞򢗿𙿐𯰀𛿠񐔁𣾰𰨂􆾯󑋺𜅡𿓻𦾡🇶􌿁񿌑􅆟򿻸𓽏󲠉𷁠񯈅󮾰򭸐𗿮􏬈𪂞򯬁𝁠𯯬􇁀򟸐􊁿󐨆􊇏񠫯𜿁𰈋􌾟򞴄􏁏󠠉􎀯򿯷𖽿򏟽𔂀🋾􇽰򂻸𠁠򰔤󼁀򀟼𐂿刖􅀽򾫮𷌄񾘢𱷿𤏺􍅠𽸅𨿍񒷙󧁐񠃺􇽯󯨊𔀏񀣼􈿾󯌅𛾠𰔁𢽠񀔈𠾰񰐀𑄏𞿸􍀾󿜈􏁱🷬􌾟󿸜􌶠􀰄𝾠򿄄􅿟𯬒𔁯󀛿𒂎🣼𕼰𿷥􏼏򐰑󨀰񿴁𮀎򟐇𚆍򯯼𖿠򟏛􄿀𰴓􏂐󠬕𭺮󣜈𪷿򐤭𠂣𽨔𖄀󏰃𝸰򏧰𬿠𠀭󛄒򟇸𙾞🜑𚾰󀨖􎿐򀣳􃺰𭶿𑹁􎸇𫾰􏬂󰈞򟐋𒻞􎘐􇽾󐣷󳷁񯷼𠾯񟀇󻿮򏓱𪸟񏀄􉿟󁋺􍀰󿌃􉀑𿨞𗃠򠀇􏽮􌠐􊅟񑘋󰶰򭛫􌅮󲗷𳅿󼗭􂄏󠸊𣁎󀤂󻑀񁃴􀀜󐇯􊀲𱛦𢅀񟟵𓿯󠄌󳄀𰣫𦼟򿯩􎽀򐘅󹿍󀯰󬿠򏸟𪂟񑜤􈆱򡇬􏿒񭻌𑂾򾼀􃿝󢼜𷅿󀟞𮾎󯘅󼘡𐟴󇰽􎛷󡶬󣬋󸅯򣤀󮼁􎠄􆹿򟰄󰿢򿟾𯲎󿀍𬃎󠌏𘁐𰗰􍌀򟇥􀀂񯫝𵽯񰨘󸼟񝛼􉃮󿜃𑀀𿼁􉀐񀌂𙿿򿬅􂀐񟷼𜿁򏰀􋀏򏨔􉀏󯔀𒁯𱐉􍿿󀜘􅻱򏈃􈼏󏘀𑁿񎬀𔀀򎣾𜻿򎤇🾾󀐂󹾿󿜃􏽰򯸄𔂐򏛯𒀐𐏻𓂐𰐂𐿯󏻽􍁐𰇶𓿏򏗿􆿠񏴍􂀎􁌂􃀀񿛿𕁰𐌆󿂰𰃳􍀰񰿥𒽣𮴊􃸎򠈆𘁟񀠇𦀐򿳱􅿿򏟰􇸐󁗪󳃢􀧾𛼿򣐊𥼲񞬄𦽏񱌛𑃐🏕􍹏򀌑󿹁󀼃󦃎🷶󟁠𞷹󷊯󏸜񃊮󠓵𒕟񁷎𲃮󟀎𗀎񐼉󼽿󿿻𤾿🀃􁾀𰋹􅁢񏷴􍹒𠰒󾄠󀟜𐿞󠇚𗁁𯴛𢀀󰴀􌻿񰇽𒀐󀀄􍿀񰓺􇾿򿤋𘃏􏿧􏂯󿟾𕾰󀃴􁽾񯠈􄻠𯻿𐾠𿷹𒿀񠛾􎀯򠃶𑽰𰳽𘁏􀷹𛿠򏔇𥾀򠀏􇼟򐘈􇼀𯘍𪁐𠛙𔼝󏟰􎽠򠳱􌾐񏸋􎼯񯴑𚁮򯌈􁁏𿨚𫾾񾀓󼿰񾇯𚿎󞈗񗡾񁙻򯻾󼰝󝟷􅜠򏯈󎩸󫻦򗾭񮍛󹔾󔢘𭜔󓸘𫛨򏠘𪸍󲃻𠸷󪂂򺀜󪃿򞏮󹿒򑘆􊂏򎟸񓯀񏿰𖀂𿯽􏿯󏐇𓾐񀘇𐻀򟗿𖊰򓷶󰂮򐃰𴻼񱿯𖀽󴃿󭆾򎓈𔀟𠃳𗿿񏈃􎃯󯰅𔿀񠏱𓼿񟬀𑀰𯼃𖾯􀈆􌽐𠔅􏼀𐓿𗽠𞟳𴂯𒠄􎁏񞴵𩆟􏯢𕆏񠈄􆼀𐟸𒀰󠇺𑀰𰃼𓿰񐃾𑂀𠓵􏁏񠳽𓀀𠳾𓂐򿔃𐂐򐃸􇂰񀔂𤂱񯤁𰂟򯻯󾀟󿐄𖂯򰃻􏀟󟌂􏅠🨈􋁏򐔈𒀐𐐆𙂏󏧽􇿀񀜅𒾠񠄄𘁐򠛷𒀏󿻹􏀠񰘀􆁱񯠗􍄠񠔏􏀠𰧯􅂯񿫿􇿐𠌊􋁰񯰅􆽐𐳮𖃯񿬄𓀏󰟺𗂐򑘖𛼀򑏼󽾁񀀡􊁐򿰂𥈀򏣼􉁏𿠨򑢜򾖪󿀯󓼄𪘳󁴪󿉓񶒁񀮑󈇶򊠘𧾁󜁔񇼉񉤗񌆛􏶈𧨺𡊑􁠗𫋚󑤻􉲝󱈲𛈁򉈂𕈌񫫜󉿿􀈃𐾐񰃷􀿠𰣶𓀾􏧻󶿏򀈃𕀃򏟙𚂒𞏻𚱃񾷶􃶃򿦻𶼰񬧽􎿀󀈌􍿯󏟾𾿰򯰍􄀐󟄓􆺿󯼀𑀿򰜅􏾐񟿲􌿟􀌆􇁀񏨂􆾰񟬍􇻣񠫺𥿾򤣦􌁎񽫸𦅀󏯳󻿠񰏾􍁐򏣿􍁠𯈀􏀿󯔇𑿰񯋻􇿁񟼍𑿐􏯾𜀀񐈈𐂀񯧴𑀿󿤁🅰𞴆𠸟򏷵𬃀􀿴𚾏񮐖𖁿򏬂𡀯񯛻􋽰񠈋𑁀򀘇𐾯򰃸𘀿񎅿󿸇󡓩𦀾󕀿􍇎𾳿􏸎񎠠񁅯򒨄𝅯򀬎𐁀􁰇𛁰􀟺𖹰󠨅𚻢𐏵𱼿񑏾􁍰󯯾􏽀🳬󻃟󐰗􂄠򀇻𕂡񯫾𯃠󐌇􅼟􎷰𠿀󠌁􈀐񀛽􍀯󿴋𔀠𯿵􆿯􏸀𓿰𠏹𐽐򟻿𕾿󠤆􍀯󯜁􏀏򠇽􏃟򡼄𐻏𱌆𑾰𰼃􎃏򠧺𘻰􏫽􎷧񿸢񬉲󰄀󿿳򏬊􀿱󮧬􆸝𒣽􍃏󏇸􏀟򐘀𐂯󯨁𛁯󑇿􊁐񎫠𜿏󡼎𝾠􏬁𢾐𠤏𑼠󰄍􄁐򐀌􍀿򀧶𝂀𯐂􂼠𿻺𓃐򀬎􍽯󠋼􊿰𿛿𓀠𐈀𓀿􀻼𙀰񏣽􏀠񏸀􉀟󯷿􍀀񐃿𐀠񟸁𓿠񀇹𒂏򠋿𐁰𐀂􌀟󠀅􏽏󠤆𒂟􁄀񌁯񲨀𦅰󿌛𷆱󂄖񦄑𯻷򬽮󮰒􁂀򠛬􍂟򟘂𐾠󮷥󾂰񐋽𒀟򿻼􇄐🤉𛂯򐗼􀀿􏻹𙿰𠐊􈾱港􅁏񐧼𒼐񏷺𘾿񏸌𕂠񀓷􍀿󠈄𑾿򿷽􉀟󰇽􋃯󐄁𒾠𰋽𒿀𰌀𐿿󿸂𐀀𐈄𒿰𰈂𒀏󀐁􊿿򠋼𒀿󯠂􆀟󟯿􉂠򰈆􍀮󵗭𦋡𮗵𯽡󂜃𑁒򝼅𙆿󠀧𒺁𯃨􁁟򐸒􋿰󏳿𗀏򏬈𐾿򟣽󸁿󀯱🁠𰐃􃆟􀐀𔺿򀀀􋃀𰗳􉀟􏸆𐀠򀈃𙿯򯧳𐿀󠫽𑁐񐀆􏁿񰋹𘀐񰀁􋿠𠟿􌀰񐌆𓿰𯻼𒀟􏳾𒿿󠄀􏀠񐄁􏀿󠄁𑾏󯳼𔀯򰃿􌽿󐇹𒽯򠄃𔁠򟫲𔾟󿧾𗀿󏻼󿽿򯻻􇽰񠘉𒽿򐀃󸿑𐜃𤁀󀠏􅺠򏼌𠂏􀈐𓽰󀤌𞆂𯜋𗀠󏨂􉂮󏨒􎀞󐈊𕽿񡌃󾸰򰃨𑽰󀿹𩼐󟟮󩁏񏏯󽀀󠋯􎀿󐋹𓺀񀓸𗻿񠘋􍿾􏟮􀽿󏈎􆂠􀷸󿾏񐬁𘾀󐣸𞀀񱐅𜂏򯷾𞁿󟰍󾾟󰃱􍽟񏠅🼠󀈜􊿁񰻩􂁏󒀃𣃯򐠃𑻐񟜀𚻀򐄅􉄠񐏹􏿎󯛺𑂞󎸀𜄀𾿹􏽮񏟵𙁰򰗾𑼿󿐄𒂰𠫽􆂱🠄𕂐򟌃􊅐🰄󻺰𠳪𕻟񀃺🀏󡛾𔂮򟼄􍻰𾼇𚂀􀌉𝿜􏼆􍀟񰈊𗀐𯬋􏀏󯃷𔾠񏓺𚁏󠜅􆼏𿛼󿀟󿸃𝁟𯏷􋀰󀴍𔿐򠨄𤼰󰬁𢀑򀴃𑽯񿛻􊂯󟤄􋁐󯸑𕿠󿨌􈿿񎿰𡅠𰜒𖁟󝠔􇼐񭮋񣮊񟐛򏗘𥴅󣰈𯉛􈂎򃺁򏹏򿗶􇂯􏴑𕀿󰇽􍂐񯴉𗁏󠈁􈁟񟓸𐃯򰌃𑾠🴀𞿀򿴊􂀰񟿵󿱯𲇢󒼞􁌎􌔿񐌠𤂾񰿓𨺰󎘀");
static const Tensor<24,16> layer1(U"𾁱󣼖򊌫󜎅񨏠򄈝񏂙򳬾򗜭򳵋򽂃󴡭񙏞򺦵񍷝󂔿􊾘񣹲񹲳󡖿򍏠񡮻񎭘󗔾򒄛򛪼򊇃󀪏𷎹񏵇񋝌󨌻򻎡򳯤󡉣󊺜𬎰򨕢񋑛󯸺𧄠𳯦򷇓󊓲񠎸􍵼񋷸񶴻򽒱𳯰񭍓󅘘𒾱򫄙󤈢򆭇򬈒󔾑𚷘𼒼󖁇􊶰󾟸󼩈񫉳󕰑󶑠񚩿񸒊𣝜񓋲󲫧󟶾񿌪񄈓񎼁񢔐𿤋񶑧􃰡򠻖񒛉𵻢󜭿𞺔򍋛񂵁𳹿󤐢򄻸򌊄󧑐񻟽񋐥񢵤𖰧𢊃𳱒󾍔񽡶󸊞󱙮񌀤󢬞𦉂󮞅񝋐򍼤񉒃🼂񄄲񔿑򰾱񢛜𦑐򾟐􀕁󱜘󦏳􎰢𼄳󱀠𩕳񭐍𷻝򠜮񊫐󱥿񼇖򑘜󅷠󻠚򎊝󗽿񨋁𗼵񒩍򿷢򁟡󬥕𼿃򮈖󫮭񪸛󩘱󳇟񵟬񬙟񓉆񣽿񬡵𶔵󌓁򯎁󲃼󮬜񕇡􉇾􅾬󯀚𚘏𰍫󳐽񍰃򏊰𑸕񳼅񲠗񙊰񠏎񵽳󐅉𞵟󳌤𠗡򭫽􍛿񐤎񆖭򁈅򩋚󒴐󩘒򩑋󰒫񾔀𨁳񦙋𐿨񵬡􌷟􄀞𰔁󲻵񸙳𹬨񂌟𴬗𫝯񴽿򏯠󯎱񞖃򛭥񝈠");
static const Tensor<16,8> layer2(U"􊱶򣷌񢠋󮵘񻯬𿩘󎵣𭲽󿫀􋾀򏹓򾬬򩏦􎋊񊔫𩤻򏍄𳮕򭤳󏼵򉎾𲭭񋷀󗸻򲲫􃮛𧃐񠗮􃂂󮷔󗀉򎠓񍆮󠤼𺠓󂸞򸹢񼀏𶑠𺨐􃨡򣬄􇐃񔤑򂸥𒆽󡏭󄼽򉕻􏣹󩓮󘇓𦎸𡊪󨭢𼗜𽦿󑡂𙈍񽯑󒑲񠋾󩵻񍘣򹠑𷾛񜌨𬜜󯲼񊏶񕲱񨇾􂪯󣁙𷦽󑆁󊁀");

inline void predict(const float*x,float*z){
    alignas(32)float a[48],b[24];
    layer0.run<false>(x,a);activation235(a,24);
    layer1.run<false>(a,b);activation235(b,16);layer2.run<false>(b,z);
}
inline float value(const float*z,int mix){
    return prob(z[6])+.37f*prob(z[7])-.58f*prob(z[5])+.13f*z[0];
}
}
namespace lead602{
inline void select604(const Frame&s,Memory&m,Motion&act,const Catch&f){
    float gap=.05f,prior=.02f;int mix=2;
    if(f.who<0||f.who>1)return;
    if(s.left-f.t<8||s.left-f.t>64)return;
    if(f.t!=1)return;
    Menu l;l.generate(s,m,act,f);if(l.n<2)return;
    float start=0,high=gap;int best=0;
    for(int i=0;i<l.n;i++){
        float*x=l.x[i];alignas(32)float z[8];
        if(i&&((l.x[0][52]>.5&&x[52]<.5)||(l.x[0][53]<.5&&x[53]>.5)||
            (l.x[0][68]>.5&&x[68]<.5)||(l.x[0][69]<.5&&x[69]>.5)))continue;
        predict(x,z);float q=value(z,mix);
        if(!i){start=q;continue;}
        float gain=q-start-prior*norm(l.move[i]-l.move[0])/80.;
        if(gain>high){best=i;high=gain;}
    }
    if(best)l.apply(best,s,act);
}
}
namespace d40 {
struct MovePair {int x[4]{};};
struct State {
    int age,left,lead,b[4],p[4][5];
    float a[2][3];
    MovePair base;
};
struct History {
    int prev=-99,age=0; V v[2]{},acc[2]{}; double press[2]{};
    void update(const Frame&f){
        bool fresh=prev+1!=f.t||restarting(f);
        age=fresh?0:age+1;prev=f.t;
        for(int i=0;i<2;i++){
            auto&p=f.p[i+2];V dv=p.v*(10./9.)-v[i];v[i]=p.v;
            if(fresh){acc[i]={};press[i]=0;}
            else if(sq(dv)<2401){
                acc[i]=acc[i]*.68+dv*.32;
                V dir=unit(f.b.pos()+V{double(f.b.vx),double(f.b.vy)}*2.-p.p-p.v*3.);
                press[i]=.74*press[i]+.26*(dir.x*dv.x+dir.y*dv.y)/40.;
            }
        }
    }
    State snap(const Frame&f,const Team&ref)const{
        State s{age,f.left,f.scoreDiff,{f.b.x,f.b.y,f.b.vx,f.b.vy}};
        for(int i=0;i<4;i++){
            auto&p=f.p[i];int*r=s.p[i];r[0]=int(p.p.x);r[1]=int(p.p.y);r[2]=int(p.v.x);r[3]=int(p.v.y);r[4]=p.cd;
            if(i<2){s.a[i][0]=acc[i].x;s.a[i][1]=acc[i].y;s.a[i][2]=press[i];s.base.x[i*2]=ref.a[i].ax;s.base.x[i*2+1]=ref.a[i].ay;}
        }
        return s;
    }
};
inline pin::Pos position40(const State&s){
    pin::Pos z;z.age=s.age;z.b={double(s.b[0]),double(s.b[1])};z.u={double(s.b[2]),double(s.b[3])};
    for(int j=0;j<4;j++){auto p=s.p[j];z.p[j]={{double(p[0]),double(p[1])},{double(p[2]),double(p[3])},p[4]};}
    return z;
}
inline Team team(const MovePair&m){
    Team t{};for(int i=0;i<2;i++){t.a[i].ax=m.x[2*i];t.a[i].ay=m.x[2*i+1];}return t;
}
inline bool same(const MovePair&m,const MovePair&n){return std::memcmp(m.x,n.x,sizeof(m.x))==0;}
struct Options {
    pin::Pos z;pin::Track path;
    explicit Options(const State&s):z(position40(s)),path(z){}
};
inline bool emergency(const State&s,const pin::Track&t){return t.goal==1||s.left<2;}
constexpr int CHUNK=3;
}
namespace d40 {
using P=pin::Q;
inline double dot(P a,P b){return a.x*b.x+a.y*b.y;}
inline double cross(P a,P b){return a.x*b.y-a.y*b.x;}
struct Writer {
    float*f;int n=0;
    void operator()(double x){f[n++]=float(std::clamp(x,-4.,4.));}
    void vec(P p,double d){(*this)(p.x/d);(*this)(p.y/d);}
};
inline double ray(P p,P b,double y){
    P u=P{0,y}-b,d=p-b;
    return (d-u*clip(dot(u,d)/std::max(1.,u.d2()),0.,1.)).len();
}
inline P move(const MovePair&m,int i){return {double(m.x[2*i]),double(m.x[2*i+1])};}
struct Context {
    const State&s; const pin::Pos&z; const pin::Track&t; int c,k;P q,g;
    Context(const State&ss,const Options&o):s(ss),z(o.z),t(o.path),c(t.carrier),k(t.control[c]),q(t.q[k]),g((P{0,4000}-q).scale(1.)){}
    // Signed reach gaps at 4x8 locations around the predicted carrier and gate.
    double space(P p,int h,P a,P b)const{
        double d=1e6,e=1e6;
        for(int j=0;j<4;j++){
            P u=z.p[j].at(h);
            if(j<2)u=u+(j?b:a)*(pin::tab.reach[h]-pin::tab.reach[std::max(0,h-CHUNK)]);
            double gap=(p-u).len()-40.*pin::tab.reach[j<2?std::max(0,h-CHUNK):h]+std::max(z.p[j].cd-h,0)*180.;
            if(j<2)d=std::min(d,gap);else e=std::min(e,gap);
        }
        return (e-d)/1800.;
    }
    void state(float*x)const{
        pin::see(z,t,x);Writer w{x,192};
        w(s.left/90.);w(s.left/440.);w(s.lead);w(s.left<=72);w(s.left<=36);
        w(s.left<=440);w(s.age==0);w(k/10.);w((s.left-k-q.x/760.)/24.);
        w((s.left-k-8)/36.);
        for(int i=0;i<2;i++){w(s.a[i][0]/40.);w(s.a[i][1]/40.);w(s.a[i][2]);}
        for(auto&p:z.p){
            P v=p.v,dir=(q-p.p).scale(1.); double a=dot(v,dir);
            w(v.len()/330.);w(a/280.);w(cross(v,dir)/280.);w((q-p.at(4)).len()/2600.);
        }
        for(int h:{4,8,12,16})for(int i=0;i<8;i++){
            P p=q+P{(i/2-2)*1100.,(i%2?1.:-1.)*(h*70.+260.)};
            p.x=clip(p.x,300.,11700.);p.y=clip(p.y,300.,7700.);
            w(space(p,h,{},{}));
        }
        if(w.n!=256)std::abort();
    }
    void action(const MovePair&m,float*x)const{
        Writer w{x};P a=move(m,0),b=move(m,1);
        w.vec(a,40);w.vec(b,40);
        for(int i=0;i<2;i++){
            auto&p=z.p[i];P u=i?b:a,v=p.v+u,r=(q-p.p).scale(1.);
            auto vel=v*.90;
            w.vec(vel,300);w(dot(v,r)/300);w(cross(v,r)/300);
            w(dot(u,r)/40);w(cross(u,r)/40);w(dot(u,g)/40);w(dot(u,p.v)/12000.);
            w((v.len()-p.v.len())/40.);w(v.len()/300.);
            P stop=p.p+v;for(int j=0;j<10&&vel.len()>1;j++){vel=vel-vel.cap(40.);stop=stop+vel;vel=vel*.9;}
            w.vec(stop-q,2500.);w((stop-q).len()/2400.);
            w((stop-P{300,4000}).len()/3500.);w(dot(u,(z.p[5-c].at(2)-p.at(2)).scale(1.))/40.);
            w((u-move(s.base,i)).len()/80.);
        }
        for(int h:{1,4,8}){
            double dr=pin::tab.reach[h]-pin::tab.reach[std::max(0,h-CHUNK)];
            auto x=z.p[0].at(h)+a*dr,y=z.p[1].at(h)+b*dr;
            auto r=z.p[c].at(h),v=z.p[5-c].at(h),ball=t.q[std::min(h,t.n)];
            for(auto p:{x,y}){
                w((p-q).len()/2400.);w(((p-ball).len()-500.)/1400.);
                w(((p-r).len()-600.)/1400.);w(((p-v).len()-600.)/2000.);
                w((p.x-q.x)/2100.);w(std::abs(p.y-4000.)/2200.);
            }
            w(((x-y).len()-600.)/1800.);
            for(double aim:{3150.,4000.,4850.})w((std::min(ray(x,q,aim),ray(y,q,aim))-470.)/1000.);
        }
        P normal=(z.p[1].p-z.p[0].p).scale(1.),dv=z.p[0].v+a-z.p[1].v-b;
        w(dot(dv,normal)/400.);w(cross(dv,normal)/400.);
        w(dot(a,b)/1600.);w((a+b).len()/80.);
        for(int h:{4,8})for(P p:{q,q+g*1400.,z.p[5-c].at(h),t.q[std::min(h,t.n)]})
            w(space(p,h,a,b)-space(p,h,{},{}));
        if(w.n!=96)std::abort();
    }
    // Public counterfactuals only. Four opponent plans, identical for every candidate.
    void reaction(const MovePair&m,int arm,float*x)const{
        using namespace soccer;
        Writer w{x};
        static const Game zero(Config{},0,0,false);
        Game f=zero; f.bx=s.b[0];f.by=s.b[1];f.bvx=s.b[2];f.bvy=s.b[3];
        for(int i=0;i<4;i++){auto a=s.p[i];f.px[i]=a[0];f.py[i]=a[1];f.pvx[i]=a[2];f.pvy[i]=a[3];f.cd[i]=a[4];}
        auto pos=[&](int j){return P{double(f.px[j]),double(f.py[j])};};
        auto vel=[&](int j){return P{double(f.pvx[j]),double(f.pvy[j])};};
        auto ball=[&](){return P{double(f.bx),double(f.by)};};
        auto ok=[&](int j){return !f.cd[j]&&(pos(j)-ball()).d2()<=250000.;};
        int score=0;double impulse=0,press=0;bool kicked=false,control=false,enemy=false;
        for(int h=1;h<=10;h++){
            if(!score){
                Action cmd[4]{}; P b=ball(),bv={double(f.bvx),double(f.bvy)};
                P before[2];
                for(int j=0;j<2;j++){
                    P u=move(m,j);
                    if(h>CHUNK){
                        P target=b+bv*2.-pos(j)-vel(j)*2.;
                        u=target.scale(40.);
                    }
                    cmd[j]={int(u.x),int(u.y)};before[j]=vel(j)+u;
                }
                for(int j=2;j<4;j++){
                    P target=j==c?(b+bv*2.):P{std::max(800.,b.x-1600.),b.y>4000?2250.:5750.};
                    P u=(target-pos(j)-vel(j)*2.).scale(40.);
                    if(!arm)u=P{double(s.a[j-2][0]),double(s.a[j-2][1])};
                    cmd[j]={-int(u.x),int(u.y)};
                    if(!kicked&&ok(j)&&arm){
                        P to=arm==1?P{-5.,b.y>4000.?3200.:4800.}:arm==2?pos(j)+vel(j)*4.+P{-1000.,b.y>4000.?-650.:650.}:pos(5-j)+vel(5-j)*4.;
                        P v=(to-b).scale(arm==1?800.:arm==2?std::clamp((to-b).len()/6.,80.,500.):std::clamp((to-b).len()/6.,220.,760.));
                        cmd[j].kx=-int(v.x);cmd[j].ky=int(v.y);kicked=true;
                    }
                }
                auto res=f.step(cmd);if(res>=0)score=res==0?1:-1;
                if(!score){
                    control|=(ok(0)||ok(1))&&!ok(2)&&!ok(3);enemy|=ok(2)||ok(3);
                    for(int j=0;j<2;j++){
                        auto dv=vel(j)-before[j]*.9;double delta=dot(dv,(ball()-pos(j)).scale(1.));
                        if(std::abs(delta)>std::abs(impulse))impulse=delta;
                        press=std::max(press,(1000.-(pos(j)-pos(c)).len())/400.);
                    }
                }
            }
            if(h==2||h==4||h==7||h==10){
                P b=ball();w(score);w(control);w(enemy);w(kicked);
                w(b.x/6000.);w((b.y-4000.)/3300.);w(f.bvx/800.);w(f.bvy/800.);
                for(int j=0;j<2;j++){w(((pos(j)-b).len()-500.)/1300.);w((pos(j).x-b.x)/2200.);w(((pos(j)-pos(5-c)).len()-600.)/1800.);}
                w(impulse/160.);w(press);
            }
        }
        if(w.n!=64)std::abort();
    }
};

}
namespace d40 {

template<int I,int O>inline void activate(const Tensor<I,O>&m,const float*x,float*y){
    m.template run<false>(x,y);unified::activation235(y,O);
}
static const Tensor<256,64> guard_s0(U"𺓰𫱊󶤳󒛬󇮥򦯔󋟨𱼽𓌭򳰑󐜻󠓰򩏎󢉁񌎤󉘽󵷃򋲂񖩳󔠫󾏈򔧪񋡢𣘽򠍊􋲮񭡛󪝢𣮺󁩉󍷨񤐼򈁣񻴳򑠳󖟶󔯄򯍭񍸧󆴼󹭯󣭼񾮛󟳏𖏖󯹷񌢙𷪽򡪑𻱠􄯋󝜧񔯖񳑙󍅼󠾼􈓐񓴶񩦃󧞜󢯌󹅐񌏾𛒼񼍞󛰣󱉓󢝅񅯊󅋨񍚳񘴽𰳐𫲉򮊳󪶾󸎠򥼬󍟤񇬽𰊫񛰣񬉛󨨤񡯞򚾛񌓢󿸼񴍫󓵼񻦳󄛝򘏆𩅴󋜙򢈽𦩰񻴍񾋣󬉢񗯝󩊉󌁉򌰺򁗨􃯣󩀳󅤔򢎳򰍈񋲚񶐻󕓣󣮣񄃳󆚒򫎴򋐰񋞗𴤻򑘠򣯤𛊓󉓮𻎿񚬝񋜤񉐻󿗤񳮈󸫳󃕆𥎽𿂴񋙥򨰻񁊇󣬑򬐃󈔍󤎲񙰚񋌦􁬻񖀥󣬝񳌓󅑱򷎽񣮭񋍬񥰻􇲡𳭚𬗃󄥡񴎴򴥭񋠍񂸻𷲤򳭘󃗣󌕾󎎸񶾋񋪭񰸻󥡱󃬼񄝓󅝮򸎱񎖆񋋪𴈻񈴅򓮜𹾓򵏁򧎷􃤫񋭋򙈻󉓪𓯎󵑳󀮶񅎷􊗓񊲋򳈻򑋥󓮤󒞃󌪗𻎲􈕛񋪝򭘻𹈡򃮰𝅓󂛕򈎰񿤸􊰂򓃐𕀀𼳷􋃰󱠃􍽀򎐅􍷎󲋨󵃠򟸀𗀮񮈟𥾿𯷥󶄎񝦸𗷠𰋷󲇯򿷪􋴰򜋹𐿯󢀉𭽂𱃻􄳿󟤩🼯򿻢􉾿񐄟󪼾􏌁􉾀󺷶𒳯񠜒󸃟󼬅􈀏򾬍𮍒񑈗𧽀🐔𩀞񀋋𾋤𐿯𡖤𡺵𕪾󲄲𞆯𱓯􈷿󠌭񋑋񐃭󿸮𕔣򻶓󟟱󟵑󲋙𵳶򀋬󅍙򬬀𒪙󻘏𠊟񭻲𔅁𠗦𗆿񱜷𱉾󿴋󳀟񠔃𐅯򠯚𓅰𿼓󸍂🼗𠁏񱤰󭍠񂐃𫒝񬯥󸁎󐏞𼁜󽴁𑂃󑕄񌆏񥛍񂇒𮠮𛁭󡄛𝅍񐦴𽈏񀝿􏹰򐴂󡈿𡐒񓾿򜤷𰐳󐏩𓁽𐓩𰃈𠸡񀃡🜧𑻯􀏷𚉐𬴜𛉟񡌓𬍟񯰅󸿟󟼊𖼿󠼌󽽯􏠊􁽢񢏩𓂀񡜖𱁐󱰔􃂐񾸁𮃱𐰑🅏򳟳𖯔𺳰𦱠򢬍񴄢򎃖񩼢𐽒𠓽𢻛򑄳𣛶񥺡񝰁􈐾𑻥􇙲󂏜􌵮򖜪򹒭󮨃𤱡𾭖𑇯񡿽󲇽𿜋􄼃𐜪􍄏󎴻􅿐򏼌𭹀󟛣𛀡򀀚𖿾󾿽𾀠򏋹𸉐򰔏􏁒񰗶𔽿􀐡𓀡𣀇𛁯񿔇󽔀򌬲🷏𿛬󱃯󿫿𺿲𯈅󢇐񌯰𳾮󁘇𗿱󟛡𕍱򏧵𡽭󑳸󡳯󾇸𬷎𱤇􁹟񝀊󎄠򿏲𙈑𿄣𪽟򍐟𙁑🠈􍸠񏷵𘈎🇼𜂰򞴍󖿟􎃴􍁿񿻯󹀏񀰋𷆀𒠂𗅡󿄀􊀑𠃘𓹰󾄑􇁣𠇒𠫎񐋆󻊟򽓶􏽯𠔋𐻿󽷑􆋟񑴉񀅳📹𭇌񞸎󕒢򟠊𗇲򰘌􁓝񕃴𢏑𫯿𔃯󏨖𑀐𮗷􉽿𠀌󶀯򠁄􊀮􀐁􍇢񢟸􅃰󞯨􈾭򿔘𣈿򾸋􅈿򲤅𪂠󐬐𮄠򯣿𚃏𐣹󊇼󓤛􅮠𢄘󼍎񑃥󺉽򛌮𞀌򿮰󛍍𠃽󳨮􃴞򧇡󁀊𑽿񑳳򼄱򑇧𪋜𬴇񅳍􏃭𢾰𠃺𡺞󿇰񂼱򰼠󬷿􂼔󴿬򰄄𪷯񡠁𓹟򏘀􌀾󁄑󗷟󏿺󰹰􏃥𝵠򿔏󱈿󐛯𤀑񰋾𜷿𠰊𦺀󰈂􅁏􏷞􁉯󯧴𑿿񿷾􊿿򏻳󶾏񐼁󴾐𾨂𙂯𐨑󰁀񟏰󘽑򰴞𚀟򰀂􋄐򀈈􏸶񡛾𚏱򃯖𠲳𪫌𐁒󽬄󉾰𳏿𓎳🐅𘿐󑟩􂏱򀧳􈁍􁓜􌴽􁛮𰾀𞬉􉽛󞴂𵾰𯟠𓃱񿫕󼀯􂃴𫄑񰐺􉁰񿫽𓽠񀇺􏁾񽛿𓅑𽔏𕹑򐓿𗀐𮟻􊂞󾛾𦿱񰇷󺁯󰄗𹀾𰛤󓃰𿧇𙷿򟿢󸁾񝐉􇷰򠈐𔽿𾧑􋁽𿴐􈄾񮼂󮶱񏸍𜽿󠋽󭭢񏐐𡾱𭸟𙼐􁇝𝹰򿜟󼺿񽳲򌑎򁨟𦼐񑈓􊿟🨁󹃰򁃱󺻏󏧬󵁯񑠗󷀟𠯮𬄎󡌢𢉳񋼓􄀑򤤋𦀿𲈀󒾿𑇵񑾜󂤡󮿁񐇢󽾟򐨡􍄿𐫥𦿭򎐝󵼀򰴅􉃠🇩𯃐񎠎􍼰򍇗󛂝󀠈𒺐񮧰􄼝𰻊𚃎𯴖􌉏󠔩􈼭񒇱𖌿񟗼􀿏󾬈𭺯򟓺𗀠񐫀𐀽󯨊𞺰񟷀𛿾􀃛𓶢򢜐𐆮򟯮𠃏󾟹󣚒𢈩񤏛󇐅󋵜𠰜𛀒򏃸𖖡󟷢󿘡󟳍󹉠󢤞🱒򡇏󬪰򭜢󵊌򅬒𭅯􎊼񆁌򮀓󽇁񠋩󮆡򚫻􋽽򀎾󣶁𣏝􂀰񰴇𑹯𠋿𠺻񟠈𼻒󠏹🕟񀬬𻆞􏓯􄻾򑯑򿁭򰼲𚾠񯰏𒷑񁭌󺖞򍣷񊑝񠐁񀸏󿬏𡆐򍰚𖉀򂸚􇿱𐧴񂈾𾷲󬆎񿃨𐀯􁴆󿐁򟘎𤄞󚤆𰉣󄻰𐻯񠌌󽀏󠠏󸃝󏗠𜿂󠣭􍹐񟗼󵀀󀤇𔼠񟫺𑽰𾷹􉃟򐿵󠻀򁌖󹾱𿯷􈀂񁤔􄃀󏜅󱻑򿴋𝿿񑳭𕀯򍰇𰸟󀜁󼀏򿷺𓻟󿫵􇽿𰟤􅿯񠀂𓁀񰇿􋽰􏰉𛊠󟴅𣃐񐘀𔄠񏐊􆄀󠌏𜁀񟐃󴽐򂐐𑾟󰏽𘁠񰧸􏾿􁗪𒿠󿐉󳄠􏐅􁀏񏇧􂀑򠔂𤿠򯼖𓿿𮼉􉁠􀧫􄿰󁀐𒈮𰣹󷀟񿼈􌾯󰰈􌻮􀧲𖇏񰈄𨻍񟫽󬀟񱃵􈿾󰰆󻁏񠔏𭃠񠫻𕀰񿟰􋽟򎴚􏷰񐘄𕶿󰯯󰀱𯼇󮁀𠌂𑾰񯸓􈆟񿿳𑽐񿴈𣀟󏤜󸴿񠬚􎸏񁛳󽾑󀐷𔾰𐼁𗀾򊌏𞀁🼇󮂝񟻽𧹅򀇽𒼠󐰨𘂏򓨍񊀟󐗩󌁐𠁁𷾭𚜨򻁑񒫄񱾭󾐕𛋪򯬊𱂰󐜋𐻯󯡂𕯓𡫑𔽏򞄂􎺠񡼆𸻰𽈜𑵽񲯼􅄁񐇼𣼮򰈬𧺾󡷶󺁾󼓍𐶯󒃝󾊟🏬󣱐񻘑𖽾󰘜𛿁𲇺󿶱𯸃𧽯󟳨􌿮󏼠󶺐񏰈𕼰񉿷𐲎򰐋󼃏򭿿􈄿󏐗􈋐򐨌𠽟򯴆🀍񐟠𢁯񡟺𶩰򂚁򲪚􃰙󲿿񢐃󻯀𡞾󺆊񞸙􉽁󣛍󷶟󥐐󺁱󿜨񠰿򞴝𝇃񠡊󜆿􌃙􌃯󑻵𙽯򱣹𐹏󢟐𒆠򠗴𛁃򠃽􄄿񟧯𑉁󎸉𛲏󯔳𔀀􂀠𭋟򿳼𡇒󾃇􈶿󰀐𡅄𐼁􌁡񇷵𶅤𾙕򏅤𤬃񁑰𱖣𑲯񿁿󸃂􏲹𻐬򬄲𚉱񀰈󩃡🈨𪆍񱝿񡇿񝠘򪘠􃫉􎉣񍵋𔊐򀇵􁁯𢋾𒄡𝳱𑐀󏋼󎁰򱛞􊁒򯗡󿿎􀄈􅆟󜯭􎄐񍋨􊃯񡯓𖿰򭜞󾻑𑃶񓄠񐯟􆁰􁟭𦾑𿈀𓾞򿨨􇿐𐇽􌿐򰋿􅁮􏣼􆂐󂋿𑀐򠈇􊀀񮰆𐻟􏫷𵂁󠜋𘿠򏜎𙀠􏯬񤊮񂙭􏁲򏏪𝲏򏭟𠵏󍜂𰕏󎐰򏂍󂌉𡊬󱨧𖼰񀀛𝍠򲈒𖃁񢳷𦼰񾈣􄄍򦅄𨏝󠗸𢾯𯸈𖷯񑠇𪇢𠈆􋀯򰋲𥿟𿻹􉲰𐌭𛹏񿿱𮁰𠯮􏇀𰇾􁾟򂧼􄿿񁏳􉻒򐘌󲁿󍜥󫁋񮲬󼾰򬼓𐺳򞤎𞀡򐷤􍼻󯴫󞽑󿇾𒄾򯗇𳁰񢴅󶃠󭳈𵻿𐃼𛺏򟴑􍽿򁛲𪾜񀼎񏜡󌫺𜎼🜢󪃽🷿񑀑󪋣􌸰􏨽󫸱񒣴𤵔󴻵􉽮󀤭񩆣𻟯򩍑󰳜𬼂𫣳󸽐󓟾𨼮򤓸󙈢񛷼􁿌󮧬􉁒񏨂􉀎񀼃󤺰󞳷𢽠񮰄𐳞󢸏􎺏􎗘𞳛򋀆󤿰񯃙􂸽󾣴󍃫򐬄􍾠򞜕􍌀􏇳󥇯󁰦􃀿򾤄𓻠𡷭􋾎񰇾𘂌񐋻󑅰𰻬𒼝𐗿􋆐󑰋񆊟񰴛􁿟񐤉􌺐񜧰𱻑򎰅𗏰􎿋󫽂󢻜󧼠񁈅󏃐󝻟񛺍􁻟𜁳󾬰􆀱񍻊𶆣򂐫􍋟񠟦􎮬򮜇𕴮󓰎􉋍񭂿𣎡񡃑󨂞򰻄􅫫󀗷𓂀񰛱􅅏򿸭𩼟񐛻𱀿𳗈􃁌󡯬𔀎􎄪󏳮􁃷񸁲󿴇𜷱񟊽𗻢􍣵𐘯𿓏􉁏󄨸􋆾򼃧󵰀𡰐􉍾񟸶􊁳𯇜󔾶򔗱􏈿񐗟񀍤񕚁𧈡񫈌𝃝񳨨񴂿𚟠񍇁󎸂􊂰􂈑𦀐򡘙𳃞򰋻􈁰🃶𝀲𿣛􉆿񱬉􏎯𞤉􎃰𰄖𒈣񡄂𢁀𐜏񏉳𠔎𯾁󮓹𓀡򂈈􇼟򠬀􉶿󠿪􌾐񏗷􉿰𠇮􋾀󏳻󿁾𯌅𞹀򐏽𙂯𠃸𑺍򾨍𐿁󀧾􎀿󠴓𔽿󰄇𱁁񮯷𐎁𰋤𞂐򰃾󼂱񀼛󛂿񞔁𻻾󀿲􀁡񿀨𐾠󯄽𜂰󑔨𜎟􏿹𣸠򲴫񄾰򁼏𫄿󠯱𚖑񟛦񐄞󱇣󦸀򠓺􉃟򠟹􂄞󠀛񕻟򁏰󭽞󑶯􆀾󮏶𜿏򍴑𰰲񓃯񆉍񱐂𙹱𯗷􅾬򰏝󼻮􍴇𜁮𿣥󵁿򐀊𢄠󝌁𕶰򁣰􈃐𮛥𘺝򏰊𒼐􌳠󹉯񬿹􇿎񟳲𐄑𐰓𑀰񿈚󽉢򂈅򰀍񬋼񏁿󐼢󠁋􀠎𙰑򺟣񉺾򯌙󾷱񎰒􋰮𽬃𧶚􂀡򑶰򔃩𝂝󐀲񴹼󀫼𼷇􎬓󮂾󿛉𡷽󿃳󱺭󝷹􇂏󱀑𗹐񿟖􇆍𯜍𓻍􏧮􊲠򰘈𞻱񏘏􀶀🧸𦂀𞌬󲂐򞓣𚸿𯿒𗸏􏠗󤌿󼠦𑧚񔐀𜀸𭃸񋾟򭠝𒹣񑘀󫸯򑟑󏀯􃄃󆂞󀋁󆙲򮤬𥎮񐤁󵏡󡔐􎸱󠃭𭹋󑈕󉿁􏫩𹾟𰋒􌅱𿃻󽽮󝬗󡺟򯠔𒹿󰫑𝾭򰐝􂀯򏻭򣼮񞇱􂸬􎨋󵴫񯓺󵿃񱛼􁻍󒀋𭸢򬣓𴏁򏬅󸾰򾼂􁊰򱿬󸄎󁠙􎾁𬻬𛸰򎏵𓁍񐼄􏃝󟬀𭵽𳳥𼁰򏄅󭶡🟇󾁿򮗶𚻐𰼚𧂭򏼆􏂿񿫻󹀮󋫻𕄾򋿻􇅲󏐄􉿠󝨆𔄾񠐓񓽡󟳹𡂿񰬉􇂮񐫪񖂡򁀭󿉾􀦽𨯏񲐫𣹀󮨁𮼲񠐥𜿃񎠓􍍯𐜣𹌟򿯣󺏎𮿹󺋠񀈗􄾮𤌙󤐮񲴅𗀿񭜀𦄬񿯻𜉾񠼎𜀓򿘉𖿐𠇿􈄯򠃵󹳿󟴊𯳠󿓨𴂿󏼕􋷰񟠕􁿐񲘇𴻿򿟻􌀱񱀁󸅞򯏻𕿯񡋲󡀞󯷺𒿠𰫮𜀀𿷮􆿾󾸙𐽡𿟢􌾿򞛴𙅏𰏳􋻢񱫽󲽰􎛡􅀒񡔊􁸱񯳛𗺾򞗘𙩏􁼈𢽎򭘧𥟰󐓶𪂐񯟮𼺐񞛟􅃠񡲰󵊽󠔁𘲒򝻊󣁿򓳳𔌞🇦󵾖򠐈􍀞󜫱󲷿󲏤𺀾򭴍𙼀󿀊󷀾󠐇𞀭􏗷󾶱𠏱𑸎󑄊􂀯񠠍𤽿񎯷􌁰𯳰􉂏򟴖𽺁򟛢𓁟󟫮󿆑񟳻𦿻󐿎􀄡񠗦𗿏󏠁󻾟𯴊𐅐񾴀󤾀򑇴􍼰󰣷𜻼񿋴𧿽񯔉􇻿𰄃𐃯𭸌𒂿󮤡𓾠񐼈𐺮􏏽𐻟􎘄𢀱򿋬𘃐񐈇􇾱񟈇𗬝􏯂􈾯򾻸𩹿􏘍󰊳򷫩𞴠󀐔𲾎󡠐󰀟𲗾𼄀񟰐󚁾򐴌񇽯𐰒𗁀😗𖁰򰓹𢽯󯇾􏽎򱴋􆿮󐛭󴺽򀈐􃁐򠗸𑃠󀟫𒀮񰜃𢿯򯯿􆄯𱟽􆹾򐧰􌂟󰻽𣾮󐤍𜁞𠷬􋿒񀯛󿼼򽏾􌻠񐳜𔀮񰄊𦐡𢯣🽰򀟹󠁟􏛳󪽑𾫻󤃝򾻶􈼰񿓾􉽑󰘎𡃏򰣺󷻁󞠇𞼿󎜈􁾭𡐎𗿟򁃽𣺀񠷻󶃐򞰅񈁲𯴎𐂯𰰃𦆝𿻥𝺳􏃛𧁛񛹎𞀏󺣤🇰􀯵𤋼񒈑󡾿񡈖󦳑򿀨󰫯𰘕󘳅󱟛𦀒񎷌𵼲𴠘𗹏󂫙𕺿񭸎󭰑񠓫𓁂𾃵𯿑󑓨𛽟񽳵𝽀񐘟𧃏󮻪󭿱😃𺼀򠌁𭣀񮳭􂁎񱏕𵂝򎼆𮼾􏀁𢼟򀈳󥀐񑇠𙄣񑷦𐹀񐛿󨼲𓔇􁸠򟜳𒀒򐓧􅁞񿗁󲼱򼬉󴾯񾳤􄼼󀤏󏈑񠇾󶻠󀼉󚄰񏋔𗈏󀧻񓆐𞛼𒾰񐟸􊻲🳑􏁠󟰖􊼢𓠄􌁠􀫑􉾠󏔪􏊟𱗻􌽿🋱𓽀𿻱𜊑􏌠񸺡񁗯󵻫򒌒񡁟𾻡𜂁񭻞𤔡񀤇􌂣𼐕𤿐򿴄𒉁􏠚𬷐󏬉𮻎򍋗􋾁򼭇񌄄񬷪𓂲񭳵􆀁򰈟𔆢񁬘𖀯󮧺󽄰󿠠󻀬󿛿𻂍􀈉𢅠𿠉􊿑񠘃𐷰􀌱􆀐𮘡󵃯򓠞𞵑򡘒􂃏󠀀󳳰𯈀􏺝򏜅𑀏򟌕󴃏󿐈𑾟󐜅􎼯􀓋𐅏󞬅󪷠񂯼󳇀񎋫󷅿𯟤𥾯󀨔󮃮󼿬󼂀񮯺𧹃򎜙󦺃𬖾􏶟򿧳􊹏况𧂠󏗫𐌾󳋲𐿯􃄇􈀆𞸗𔅯󽛇󹿮򓠦󴃴𡛩𚼟𿿺􍽰𯃄𤼮刞󧽲𢔄񂀁󾷻𞂡󏫦󕅐񀃨󦄚􏸐󼁍𼃰𐾱𝳤󝵂񑠡󴾩󯸍𖶐󎔎􎋰󡔃􀀒𓠒􇄰𡰦𞅾󿛰󸿡󁇰𸆠񐫼􈻰񡛽􌌎󝴃􋾑򑼡􊍤򖴉𻼐𮀳񕖓󯐌񀼁󐃟󹹎񳇶𕻍􀃱𛿯󜼏􍷏񾗶􂼯򠛢󻿀𰘆𞿮񠇴𠀐𰃻𚻮󏬀􃁯􍯨𣼱􏈟𮇿󱄆𑁠򀟬𪼰􍓵𕔱񼧰􍹱򃈀􍿾󟠲󞾏򿐋𦹞󀛹𙆓򠰋􇾿򭈐󴃀򟄫🕯򏃗𮹐񲄽𴵐󡠓𼌭󞳞􆗏򏧣𼆭򳐐󝭡񱛭𕺯󐜅􉁰𱠚񢽿񁧳𑿰񴖨􎁂񝔁𬁯򯼒𒭿𯷯𲇟󐨃𕸐𯓰𕌾򑛭􇹯򱗹𬄁򏯥􌸀󟤇𛾟򰌀􋆌򡋼𥽱򯤀􃽑󯣪􌸿񐴁𭵮򮸅𖽐򠴊𢈜򠘐󦺟򐈁􊁟󀇶􉃎𠼇􆁾򞳶𙿟🼄􇀎󿠁𔻐򾘁􋀿񼇷𔸯񠰆􇄑𾿿𘂮󜇿󼂀򀣭􊿯򐌊􎀟񰻷􏉞򒃷􉫂񑓐󗤞򓣭󽉯􃄍􍰿𡗐󼋝񮳱􇶐􁒾򽻟􂷮𦃐򣃤𵴞񾔀󪅲󡯺𓳑󋆓󼐰񱷢𜿽󱻸􈿠򣛖𰈑򲫹𘀝󠏺𚄏񠇏󳿲򯫽􊹀򠀯𯂿򠜆𴍟񠟍𣀡󍋉󹷞񝏾𛇃􀓶🿱􁏲󾁏񰠆󰄼󡛩󌿏񯯶𙾰򾼙𐾀񞟑󠈀򟰇􃿑񿟏𒃎񐸢􂻮󰓌󮿱派𞷁𫳴🁾󐀀𕿲񿓼🾯󁗪􌾮򿿼󼻐񯯿􁁯􏯶􍿯𑃿𐂯񐂿𒺍󑃽𐿟󟏦𓁣𰣚𵿰򁟼􁃐𐔕𒁰񐃨󹾁񎫬󔂂𢀈𬀑򡻕󲀏񯻲􄄮񐻹􆶂񐛽𞀏񀋗􇽿󐛬𢋝񠴌󹠝𡘃𜃁񼳖􄼁󁱁𕁎򠄍𥅡󂨴񈺠򯿺􀲄񿗥󳽯󰄃􏽠񡜬𯼰󏗮𲼞𞻡񔈐򟗦󹍁񱥘𫺝򯘏󼻞􂼺𼵾􀐠􎑏𾍻🈯􏻾󁎱񢯯𤺥򬫢𜾑񀗪􁀠􂬎󸶯񮳾𧑠񭯦󟵑񣛹򶂀񎈑𞆏󞐄𩍾󯷯󩿘𯫴𯿟񐟵󻁯񀐅󳄼󁃩󂿏󟷼𘁀󟀔􊿏󾗘󗈠򀇿􃾱񏣊𓂾򑠧󼽞󰒿󥀰󏫾𜴰𫗫𞁮򀄃􎁂񿣲🿟򡗬􏾎񟤀􀽀𰀁􄂀𿻸𐀞􀣿𒂏񠏇􍺾𠿼𐿐񏫦𖁢򠛙𸿀򁧸󺁰𰈒𒁐񏷫󾄑񯣭󉁠󲘏𳿠󱇱󛿏򿿩󿂞񠷽𘷒𐇴𕀐𠣝􅻯𯳳𢌻򰼒󲡝򁧾𚂑󝋗󽼁񁜜𖿏󰄍󳺰󰔁𤽜򁋓𔹺𰬄𔀐𢐋󴀟񀣽󭴫񡔊𜽮󞴅󼵟򱏦𧍎􏫭􎮜𿰁􆿡򛻿򱸑񰧏𓄯򑈢𒹡𯬂𭼐񾟖􃃠򠜀𚁑𠠄𑾠񐿲􌼠񏻵𔶟𯗬𡽟􏄁𕹀񐜎𜶲򎼃𪼍񿤂􂾰򀸂􂁎󒬘𒹺񰈁𹅂򀄌𚀊󏷺𔶮񐃦𞿑􍬗􊺰𿰐𛵿򎿧􁿁񓲌𣄍󸛜𢾱𐴚󴷟🈔𡿰򟌈𔃡򯄏􉯁򂋗𲡑򠊁􇀀󯴁𕿼񑗸𝺞򯎁𤀠🯽󖂋𸄇𶾢񁳛􍻢𙟝𤄐󀤡󇅹󝜜󣲎󁏱𙼟񯀆𝂿󏯺𒹀􏓹𠾐󐛹􍀟󯈇𔁟򱬕􅺰󝼉󻀀񰌅􊾁񟜄􋽲𻸤󺿡򎛨𒁟🌅𓾟򯇫𦅎󮯑􆸣𠰣􌾟񟲋󶄰񏏧𧺁𿌦􏾟􏠍󶇱󾣩􊹞񐈐񋣐󟷔򴷟񟔇𘃰򌛲󟄏򟠡􎺏􀣪􇂠􍴊􂸱񛧳󣣏񱄂𑿡񠯴􇺠񽿟󾤂򠌅󳼰𠟥󆁁򾌜񇹏𾄄򼳰𿗭􍄫񎞳󧃿󌻾𐼟󂴁󷃏􏘒􃿏񍓯􇽐𯬓􎺠󿻿𐂏񞻾𐄀򞰋󡿯򾜆𕀏򑌏󻁏􁣸󚌟𠬟􈹐􀠁𥽰𰏵􎺝򮷶󺽾񒯀𗻲񽣄󵄐򏫹󛂏󢃧􍃑𭟢𠾾𠓤󪆝򍗫󿁞򍫝􄹺􍒽𜵀󽰤󯭻򽰃𛶰򟏯􁄐󯺷𔂡򏯹𓁏􏄥𠿏󟴈𒁯񿟼𚀿򬫷􈉯򀈇􎵂󟼈󹁀񝰃🼠񍿿𩄳𾫶𐀯󿴆󽿐󰋕󴍾𡳯󭂆򯽂󴷱򳼄󴂟󰜔𢱀񠣷󶗠򮫴󷽿󐳛𑾰󿧇𕋐󖋣𖀁􏋮󐾋󍖳𷰞񝬅􍊲𭫆󞅁􀬌󪿐󟀒󪾋񭠄􌀬򐬄𑼱🳨𖾿󐃬􀋡񿨳􄿮􌋸􅃟񯧌𷩍򭸁􀓿񰫰𐄭󀛪󞀏򏟟􌸱񑣻򺾻򀊬󻵿􀤄𕱀򿨧􆿡򀖿􁂐򏈊󪸁󯔘􊼰񽼆󿶿򬳪󗀏񑄇񆿟󽳩𦉜򠧸󩺿򑋿󩀮򟤊􈄁𿈉𵼯񠣿𖽿񐀍􎾏𾳟𔀑󐔎𤽐󲄉􍂑򒘑􆀱񀃺􉀞󀋶𓀐񰘊𛾀𾏿􌸐󟬃🾐񼿽􊀎񏧾􊂐𠛸𓃰🣾􂀁񰄆𓺁򯜌𙽏򀻷􏂯𮴅󼻿󰿶􇽠𮐉􀄀񏯼𞁿󠄄񁉟􀌓񤶐󣂤򝠽󞖄󛌰񱻛𮲠𰋝󝒭򞨫񋸡𮤇𓹡󢚺󧢐򑘌󙲹򽮁􋅀򿊶󉠔򭾲𑒍󬼥󤆽􎦹𐯏𒐊𫼐񠻭𱽏󞯕𗽏􀏾􂳢󿈔𷔐񝃜󿷿򂨀󢄀򪞹𔻑򬼼𘉝򱿮􉐮򎛼𗁤􀛠􉹑𱔈󆿋򠒫󵴰񰬇𑱰󟬡􄿑򰧀󾂠񯐌󮸁󏈋􎽐𭼊󾷏𬣫󙀎󁄈񈼮󭛣𣉬􀣷󩺟񁀁󩀎󯠍􈂱񏄅𮽏򀛽𘽿򐄈􎀏񿃞𓁁񐈏𢾀󒄌􍁡񂄌􆀁𰃯􊀾򰋵𑁀񐀉𓾀𽼀􎷀󰔁𕼐󬋺𚁮򯓹􏁠𰗴𗂟􏻽󽁐񰐈􏼱񿜌𗺏񠯴刟𿈃󶹟𿷺󿾯򍿾􃅟󟷾􎂟󿴅𱸯񮜍𞆜󿲿𙫭򬰍🀿󜨏􉅿񏴝𠱾򐬁􇄍􍸚􀽠殻󱂮󞇨󒹬񰃞𞁳𾃏󛵰󒫝𕽭򎗯𛁭򯯳􋃯򰐔􂿡򟗽􏾠󏛾𓿿􁋻􆷀񀔈𐄰󟨋𱂐𐈄𥁏򯬑􌵿򠗧𐼀𠨁􄂎󿘁󮿠𭼎𜿿𮤔󊼡񰗬􅿠񠘃𓻐򯻴𖁎񁌂􍀯󰀎􀃯󭟧𖼿򏻫􀀭򝯦􈾭󠇵󬽏񱏯𓿮򰤊􍽥𾷹􃅿𰣺􁲏󬟔󾽀刔󊅏񠤓􍃁󽻯𘾐󱃗󲃾򾰀􂷯񒋷􇴫򏋐􎹐򿰖󭥌򜼈񆁀򮣒󴺰󒓖􀼰񿼅􌄐🤬󹁐񏔘􏁀񠇸𩺏󝟵𐀾󡘅󿀒񯠉􏹑󰳿󿃯󬧳𣸿򮳺𛄎󯻑􀿮򰜄󢾁𮿕󱂈񍸈𑿞􀔎􎇠񀳽𔻐򐗱󺆌󯬌𚾞򿻥󢱐򯈊􏯐񠛄󉵞󐦺𡅟򠀢􄁰𞧗𓀡󑀯􅸿񏴀𱹯󭏼򩮭󑘊󳽍񁯺𓻐񀔐󻯐򏧱􉻞񱏗󪾀񍫴󯿰𭺿󛮿󭓻􊀻򉳰󀀢󍷾𗴞𿃸􍸟񟸃𢾠򢐎𗆰󐟿𕅿򠬄𐀱𠷰󺿰񟨂𝄿򑠛𚽐򟨃𝽟󱔈􂻒𾏺𓾏񰐂𓿏󏧩􀿾򑋽𜽱򮣧𚰭󰔬􉵯򀴈𽿎󎌊𖁌򡴚􏂠򎸅𑸯𢨕𢸱𑓲󿿂󏰝􆉎򒓖𥒱򐇹󓼯𿜌􂅮򎬩󸿀򐈃􋿏񰻥􂿐򠃸𒾯񟘇􇽑𐏿𐶿󬧵􊼾󠏽𝂿󑻳􄋯򑈛𒀽򟴈𕂐𠳱🀮񁈍󃺭򟚱􀻚񡳊󥸚􁸆󵸐񁰀򶬀𒿔򧿪󱜥󧺿򁓉𪯟𧌫񏀣󭴺𳻛񝸃􌇄񃼕󤒂𫫱󶀿򓀗􂹤񁟾𙂿󥯽𲂍򲇾𗿲򟫽𗇯񏷤𣖑򾫤𩪟򿸝󊂰񯧼𐏐񐳾𪊠󰘓􀀯𝴄𤃄󀈀𯽟򠋴󾁑񰬂􈂎𯘅𚼀񠄁𑽠򰔆􉿠𰟪𣁰򐄌􆿞􏴐􍀾񰴋􀿏񱘡𴼠񏘇􊾱񁇽􍂰񀛼𑾾򠏰𙽀𱗽𢼯󁳾􇁀񯬄𒾰滇􎽰񰏩􍀿񿳙🾭󀤆𗁟󟧵􎁀񮴒𡼯􏷶􆃏򟗻󵃰𠐋􅁰򟬆􅀿󟐅𤂟󡄛􉿰𠟧􉀡񯋼𚀿񰓽𓻯񰘋𞼿򟃻𐁽󾼀􅻿򱇽𥂏󯼈􋾏🣜󩀱񁃵𛼭񐈖𴌀񞳠󍣿񯴧󤋎񏄥𣱾󿔒𩆏𿷼񼷡򮣅􆄠𑨏󷾱򢀞󭷿򯿐󾌏򬄄󹻐􏷫𲽯򰖮󇊞񘄗𫢏򫯉󴪿𽟘󱁵􍾁󄾑򼪭󰢁󤗜𘃾򬚭򧁷􁯿󷿼񁈳󐩞񽷘𘖁󡛜𴟸𾟟󔼀񯷴󺂁񐗼􃂞񟨇𠽐𰄀𓽠򠌇􉀀𐏨𩁐򟰍􄿯𠔖􍀮򁀍􄾿򡨦𶻰򟜄􌁁񁔀􌃠𰌁𔀞򀏯𜾠񁗽𣾏񱳿􇁀񟬃𑿀鬒􏼰򐗭􏀯񏳕🾝󠠅𘀿󏧶􏀠񏄑𡼟􏿵􃃿򟋷󶃠𠜊􃾰駂􉿏򿀂𚂯򁀔􋀀𠗨􈀀󟟹𕀟򀌂𓻟񰘊𖺟򿠄𕁮򮿾􊼯񁏿𢀯󏼀𔿟𿿝󪁀񰧸􋽞򐬏􍽞򀫩𐁑򟬂𑿠񿘇􏂟򠋿𐺡󠈉􂃟𯻳𣇏󠋩𥅿󯨃𮋂񮴐􃿠𠴌𫂏󠼄􎂀񠯢𓻑🼄𦾱񿷮𩀿񰘂􎀯􏴀􋁟􎴉𝽀𿿯􌴐󿛢𘀠󐃺􉾠𠇽􇂡🃿􏽎󱏶󽼎򐰂𜁿𯗽􆁿􏳲󼿏񀳵𛁀𠬃􎸯񐄊􆾠񠟶􉁠񏗷𘁀򽐆􎂀򀟻󻽯򟗪𧂏􀓺􍽰󐗯􌴭󀗬𐿐򟃤🁯򯏛𚸰񯬙𕀿􏨈􃁟󰗹𒀰𯘘􍃟񐷯􏼡􂃿𖺱򢔐􄅡񓀚󿇞󟜇𝾁􁘄𗾯󀟼𤾏򯄗𙀑𡜌􋻁񐗱􉀠𯿳𓿠񟻼􃀱🰉𒹠𬨊􁻏󿴋􍾏𠓼􏾏􏬎􅂏􏋦𨽯񏗳𠁀񀃫󯀠󟣥𑾝󀳦𐸱񁇣𜁏񠫳󹂟󠫬󺾏񯼅𝽠񞯶󒿿󱜃𑺎𭷜𓻿😓󾿐𠤢󻿰𚏡􉶰󟣱􈸀򡃳􁺱񮋾􊇐򠿺􊀏󰠅􎀰񀓴􅅿􀤀𥺰񿈥𿀰򎴑𘃯򑀞񂉞򡳽𓀱򡀕𭼁򏯾𤂡򏣾􋅀񐌔􌄿󏘣𞾟򠛽􌼏󯔌􋀎򠈎𒂰𮀇󝁰񾧹􉂐🰂􇾿򀇸􆃎󀼁􆹱񿃭􁷠񐄌𙼎𮧶􋁏󏺲􆭏񮀎󱁏򠗹􃂾󿯰𚾰򍸑𓂽򯟣󼂛򠠐𗿯􎿈󘁞󏓗􋀎􏣵󶸟򍯰􇻟􎗯󻈿󞿣􀿤𾓹𑀰񑌗󹿡񏷭𜁏򿣿𔁰񎓵􌀯􀓾􄸂򟫿𚾯񱓻𒂲𳸧𹄠񞀕𖁀𰋱𒿟󀻱򩀭񿶩󣐽􀠰󽂯򱌞󳯐𿰇󎬰􂋧򥋎񠈭󑀮񡟣񭶏󳟼𨅔񑈭􇆮󎷵󭿽򀋂􍍯󎉋􄹲󟋶󉀗􁤏󫿰𲼶󥷘𮨑􈿯󿸂𡀀󿳪񊕿񮻕𙾐𿨜򔿿󪃯󢇐񠇱񅳫򱹖􆟿񏳼𜀝󰛲󷼍񱏿􇁑񐟶􁾞񿫹𡂡򏗾𐼰󐈁𞁟򁄉𬽯󮴊𔂰񑈟𒾾򾔺𑾯󰬍𖾒🫹𕃠񱗦𒁟󰐎𦺞򰃻󸿏󓌉󳂏򐯸𵿯򰸄󿁀񏳯𙽮򠏮𝂯񐈀􆀯󠠁𥸀􌿶𗾐𠜪𤻢񠯶𝆀򏐅󿾯󞟾󭁀󐟻𝄿񠣿􃽍񰸄􏿀𯿱􍃟􀔂𞃀🨈􌀐񐟯𓵑񐄀𓻊🃵󸄟󾓿𒾐𰬖𤀞񡌛𒀡񎛳񙬗􌾻𿟸򣐩򃃺𜤇𶲝򊷝󧘾񒕫􂺎󁷲𸅎􋝁󦶝򰨧򝏠󏁕󙭜𓟴𨁕򈅉𡔓򾪁󹄺󒇦𔷀𼟢𵶰񔇲𩾂𤿒󕿏𱃉󈄁􍮇𩵯󲧱󳻠󭡿󶿒򀇲𳂁􂿭𒸮򾯢󵶝󎏺𵆞񂓸􍂿􀧿􄁡񠋵􊾝󟫾𣂁𯃿𐼠󠓿𢀿󁘊𬽠𮨋𕃟􁨞𒿮򞬿𑾏󱀑🾒𩒖𔃰𱛪􎀰񐘋𧸯乁􄿟􃘍󶃀𰧵𬾿󑀃󼀰򿳲𘿞󀧵𠂏𰠄􅀿󿼁𣶰򬧼𘾠񐄱𞽂򐴅𗇐񏔇􁽟󾰁󪽐򯛿𛅟񠏽􄼾񀄀􍾠򐛸𑁟򐌆𓿐𿨅𒁯򀃴􊺐󠠀𔽩󿇵󿂏󎔁􁽐𠠌𘽾󐴔𐿱񿓶󸀯󰘒􇽑𰋗􊁠򟴈󾁿􏨉􎿑򿰀𯾠󏰋􃂠𐇷𷁠򀃢󾒀񟄀𢅰󰀕𕀀󠋪𧼯򟤍𖾑񝓨󺅠􏔆񂆞򱌓𘽰𯘄𥿮󰈔􆾐򀛯𢿑򐓫𣀟񐄀󳂁𬸁󏂠񿸆􆍯󿬯𝉟񂄅􄀿򞻿􅁍򯰆𓁐󀷯􂾮󟰃􄼀𯰄𚼠𿣳󿁿񠄁𗀯󠧽𗽏򾘂􋂀𞶘󺼿󀯴􈾾󯈁𗄑񞓯𑀯򏬓􆾏򿠈𗁟򀔫𕱾𢨕𒇏񀘊􏄀󐔖𔾰􏴧𕾞򿸉𜾢𑷽𕹀򄄆􋂂󠬳􊆎񞴆𙼂񮿨󻄟󠠱󑻯񟰧􃂰񑸅𩆀񞳭􁀢𯳘𓃏򐀊􏺡󱜔𒺀񰯹𑂬󟜄󍇌򐼊𓅠𢧴􉍀񂣾𐀎󠓱􅾟󯷣󼆀󯻲𜸼𿿨􆽯򀣳𓀟󐨉􂻏񐗱󼾰󿨀􏃾𾐎󸇰򰳳􂭍򠄛𦄛򐇽󿿰󟓜󛻞򟓱􍻞🏠􈺰򡛸𕁏󼋻𜆱𿟩󼿮󱋾􀆠񱄤🊟򰋪𛃡𯬯𹀰񽿸񙼮򀀖𩈟򢿡𘻁񠴠􅸾򱀆𬃜🗙􂍠򠘞𭽐򡬐𘸠񯠏𕸐񀻼󾆠񝌗𬀀񞏱𤿯򟿖􁁜񠃇𙁐🔉񉸁񔌈񓅁򀛹𜵿󯿲𞱽򲄟𜉬񁋿𚅞񣓳󟔏񽔄𤊐𾀇􀅾󐜋􃀞󟗄𨺿𿿤𖄲󟷙󸪾񽳻􎆟񮛉𦂾񣏕𑀁񣄈󑺟󐸨󼁬񡿩𣌱򞳹􀀝󯸳𒂀🿰􌃞󁈂􊎟򝷶𔈞򀌑󻃀󚏵𗶏򮣐󸆤𐘇󴽰񠂿󺁢򠗿𗿾񰏨󹂐𯗩𐀟񞠄𒻏􁻸󿿀󀋸󶿝􏗿𪸠􏄆𱶁𿨊𢀿񁗰𞴞򀓦󻸰𿰂󾂀򭼅􍾯󀤅𐀎󿨐𔀐󿀤󼀿򐈂𧂾򡄆􄃿󠜁𕸏𯌴􅎟󞱒𢄟񟣭𣄠󱯓𑷾񏋽𐺝򝬄􇁞󟤁𧽁􀴉𐀏𠌁𜿀󀯳󾆞񏻴􉃠𐏷🂀񯀉􇾰񡛾𐾠񠻲𓾰󟋻􍁿􏏫󫂿򀛿𕁀򞬉𐼾󀌃􊄿񏸒􃇠𽘔􅆑񿴀𤁠򎬀𧀀򏴈􌃠󑀋𗽲򿻷􅃟񑋿𐹏󐓉􉁟򀻩󮂏󳃹􌻰򏠇𥾰񠧷􀆐󰼆񈀣𞜓󪅌򾀊𗆰𐓁𖽢񀀃񈊿񎸇󻇱񾰉񂃠񯔅𜷢򞬁󙹐􌄓𔀞󠓸󶯎􀟿🾏󏟶🄐𽯽􎸣񏈢刁񓯿𒂰񀀄􅾿󿛽󱹞󰜀𮂎򯠋󹂀󯨇𘽞򏜅𒻞𿐝𖉠𰐄􋃀󁔍𒁏􎔕𦈯񐻓񏾡𝀤󐮍𢐦𞁐񠻕𙾠󤌟𯲐􏼫𡼮󲇳󡃐􀸄􎄟󬻍󴸠򽇭􉹽𱫔􃽞倂􊿝󑀊𱽏󟔎𥾁򢗡󾀯󟏵􅅠󏸊𜿏򐣭𓾰𣷶𒁀󄴠􄾟򾸖􊾀𯘋𲾱𿨫󻄁󿏾󷽎򀨄𜀽󂰟􉂮󄘔𥱟𬛳𨌀򟴃𯇞򍬄𖉟񲿌􋽀􎻱𩾊򝈔𨹱󈄖𡯉󞯃𚂭򮮳􂸟󌗋򧷟򰻼󊁟󐻱󣿟񠣸𖇝𑼆𒾞刐𖀀򐰀𖅟󍟯􊋰𡔍󿍡𿰋󿁾򿤃􆀡󁧡󠃢􀌀𵿀󞿆𜾃򯬕󈄝񢐷𦲲񯐤󟿱񴠬󼃯󰳧𢰟񀃢󶈲󎤋􍷢򁷋𼇰󑏦󱻟󯸘𿌜𮨆𐼞򂰇𩅫􎬪𖾿򌷳􂅯󰼁􆁰𾇻􋿿񀐏􌾁񟈋󷻰𲐄󾀱🴀􀿞񏛲𴼾񞷌󷄁񰟼􏻎􍠆𚲯򂇛􇾱򟐈􎻠򢜏𦄓񿸨󸅍򰓀󒽲񑷲𔹁𯜑󼀂􃣭􀀯񑸓󭅢񣐒󻂰񀌡󫽍𯜒󮀟󐏸􌀞𫰋𜇠򀋺𕽁񠣾󿀯񯔆𓍰󟗼𛾐𠈆􎁐😆􎼿񎫲𖼑𐟉􍂎􁯻􍂀󑯝𔀟􏴀􍂟󱬃􋈏񟻷𺃠𯬁􁅟󱟽𗹏󌌆󮾁񣣱𫄀򐜠𙹯񱜈𚃯񑼋􈵃𮨑𛈤񯓾󾿨𮣗𒶱򽯽𯶿򎀃􆄝󝼙󯼏􂜍󵸳󳤜𨮠񿄎񫺏󪔁🸿򝿷𗽰󐄒𒁱񁏫񥼐򟴅󂶎󠷉􁁫𾤕􁁁򺂲􋏰𿏭󼅠򐤝􁺾򼏔󙂀񟛈񢨠𡔪򊏌󟀟􅿀򚶼𹿎󡳲󁁓񡻹𚻋𱻿񇃟󢨍󠃌𯄄𱼑𕘛𥅀󢻲𰅜𲿱򚺂񍟠􈟟𠻒􀌢󷠴􎭰󀀮𔶰񱄈􎂞󠠧𮁞􈇲𚂟􂧁𒺒񐫀򏼏􁣵񣫀򮦁񷷠𒗹𝰐򿉕𜔯񏜀𐃿󯿴𔽟񠴒󷇐𰰇􂀏󠧱􈾱🜉𕾾򰈀𖾿𰻽𕽀󰔃􉀐󡔥􅂟򰇻􌾁񯜀𝅘𝅥󯴆󽃐𾸍󲿢򾰋󷺠񀃬􊾑񠃩𐾐񏠄􂽏🗹𙵠𰤋􃃎󰄀𬁏󓜇􋂟𱜢􈀭𐜄𡾐򟧫𕾿򀤐􉃀񡄗𑃟񰯢􌿲񀤓𐁯󐄅𗿰𩅅􉂿򿏼𖾯񏻱𠅯򠇵𜴏񎧢𚀿򟸙􋄐𐈌𗸎󀗲􍃀𮳷􈈁󁄆𸾰򏯿𠀞󠐃󻿠񐔅􌀰򿳴𧾐񐬙􂹠񯻞􈿐񿃲𚀠򁃳𒀐򏀬𣂐𽼅𝂿𮻻󺁏𮈒🁿򿄎󸃺򠜊𿿀򰇴􍃡񮻲􉂯񀜍󼀯򏨊𖾿񁠏􈁾𡃁𔿞􂷧􋾒񯴍󺇏󡳽󶷯􏐢𛳀𿄕𘂁𐼐𡅱񼜙󖼏񟰇󫁰𯰇𒅯󐷼􂃂𰸊🿯򾫺𘵒󿬈𜼰򰨻󼬿󯼊𳽯򑐘󓂰򠯥􃻠󢘋𝺏񰤂򞆵𴛩𐿍򠠧𘻎񂀌𠉿򡨆􄵱🈘􃅡򡔀󝽎󯫝𱊂𔇶𫲠𽬬􁌁𜿬𨼱󀶠𫃒𾻿𒁤򏄅񐴏􎓒𛻯󮼁𙃰򐄈𿅞񟤃񓃯󿨃􀅀􀸇𨺎򐓽𚁴󀋔󟈫񮰈󿁠񿛾𢁎򐉆􅈽򼿰𯺡񿰮𥿫򽜑󢿍󑯥񕀀򣀡󥷡򮠅𫲝𲫠􉺎󡔚𻆱򯏐󤋰󠘁𔄮񱸋󽐑񞋵𷻒󠜒󷀐񰟵𚀓󠈊🂰󞯸𙶑𮰚𖁾𿴋𖽯񰀈𒂰򱯱𕇐󂠴􁀀񠄔𢁃󿯮𴄏𴬊𕹡󯈖􊾀􁄒𣅠𿻹𛵿🤳𧿀𠄂􉂠񰜃􈽟󀀈􈁯񰿸𖻡򁧹𚸱񞿧󻼀󠤍􊆏񟷰𥂠񏫵𕽠𠌈󹆮񀸠􄁓󮘄􍁡󑋼􎁠񀛸𒾯񐧿󿼱񟈈𖃞񬜒𒱰񿜃󼽿򏰅𒼰󑳶􉍐󢈎􆽰񀓫󼿿񠟻򋽶􁄞𭊒򚬋􍾭󂫀󾄲󕏟𽅂򝱆𾇡񑠮􍛿󣧷𞂲򱄅򧧑񾳤𴊄𰻕𓅁񑃦􋄐󲨕𠸗􁁾𖙡񡸳𸻜񾯵􂶒񌛲𸀰󾰲𩶝򥈠𕇱𑠉񦿢󟯴𣋁񯲕򝾜󬱀𷑀󍳻𜋀򎄁𜄢𞘙󧓐򍉿𾃿񷼅􌉤󮳊𺣏򦰾𝶈𩋙𮟻𖕍񜇘𯿁򑠗􂌬򏆽𽟷􎟰󮛯𼁎󝷳򾧜񥆥򼣜򸄠󹻙򏷝􉄁򯢫𑈟򸅜𺂐񎛴򧀿򏎆𰲀𮿽𕂠􌏻󐽿󕃯􉽠򟬉𜄎񌫚􊑏𰸎񄁇􍐨𾾀𐳛𽼰󮞸𙇌򮈡𖷘𿨉􆾏񮚒􊸞񎏽񀄁񿠷󿿛𞛭􇴱񁐑󿠐𭛤􈄄󑟠𛶰򮓲񆁋􃿰󿀀󿴨󌃞𯿩󲯿𐸡􉌣􏈜𚷠𐐇򱻮򱫋󧀒󿣠􎻀񜻶𴂐𠔉񄋠󔑍󹋻񯠵𩾼񱰩񁁏񾘠󪉮󟜝𣼲󽣳󕋀𯘉򗮀𽛇󬼐񀴯󯃍󞓸򍈀󀸜𢅄򭐩󷻿񁋷𭀐󂬬򿻱𜰋􌈵򱳰𵽀񲼥񏊲𴃤󿀡󜇈𷶀񐋰􇿥󾆻𬇁𲜀񅁠񠔏𵄠󫈱󮔿򳷰񅁿󔐹󣼥򓝈𻿏򾫑󩉈󄽕󰅳󱛟񜿵󏤽𛁮񿸸򑻒􄸥􊼢񎙿񟻠򑝿🎒򏀤􍽐񷿡𠅓񲜟􂄳𢜕񆑒񰧴🂢񿴗񨀲򄳞􍐿񡙕𙟰𳨖𦼢򂾎𖈄󱋽𔇀񖰶󺂰򦴇񓋐񁔁𙁔􏔊𑇠񳃻𞽐󒀔񃅡𰜈󷂿󡬣󫆃񟘎𾼏󳜉󯈱񑟭񐺁􀲢𖿬񮱑񂵏􀓣􁿑񰲯󵆨󞜂𦶒𰀖󻸎񼼔񣋡򡌔𲣢򐳜񃃢󫴼󒹾񜃍𐕿񱌓𑄌񠣺􅪾󟀁󱀱񿐔𑾂𠰉𜇮񯜐􂊏󰍅󽄞򠗜󺀯񤛵􈏟󑘈􊺂𬢶𕷱񟰑񄇴􀿾󗼴񖭗񇼙󳩞𷇯𶷖𿖌􇽿𘀘񁕏𔒥󢩃󺰿񡘕𼁕􌗰𔩈𭴲𑾞򐣹𺂐񸄓󀆲񑊪򬢊񐃡𙩮𓻋𯻮𐌱𧸫򋿸񞑝􎿺􁄯𜇳𝴏񳏵􂁑񝴃𼶓𿓺𴲏򒴏𪿓򑩁󰄎񁆶󙽢󀃜󰐟򳘁􅷬򯕁󸾭򯇤􄐫񾗓󩃯􏬒𤂎󰠖􃽲𔗰󽃿􄧯􏗍񰜄󿼀𒼇󿻒󼾯󹺞󔄎􊈱󰸚𯻝񿜖𘽟𰏌󮌌񿗗𝿐񽎡𭃀񜸑🿡􁫕󶾢𾻺󸿽򍼣𑀱𭻞𪕼񰑊𝂁򁏿󢹽󝰎𰅎𭣂􋯯񿏐𒺰򜌁󡽰􁿌𷍠󐷾󼿱󿼏󓅐󾻀񁄭򐏾󨄏򮫶𦄿񰐣􏽀𠴪􂎝񰰁􅶰󕐖𝹑𠋻𮼏򾐜𔄬񔃬􁼱󼻱𲌲󰸳𖺿󃗐󿄠𝕡𯺂󠮰򾄿𢋭𨺎񐌆󉅄񲿱񓽁񽔊󌀯򃘡󘓀󲣫􋶞򎬠􊆾󡐈󳈞󐈇𼈐򝰁𹽟􏯽𔏒򯬤𐂏򁃁𗅿󒏻󲴁񙗩𒽎𿔁􄸃󑬓𙆀򐗨𤮀򑗓󛃀񟫾󋽀󍳵󱀐򍟢􂁾𠄚􈼐񀫳󵾁𮐀𛽰𐄅𜾽򿻾𠆿񁟵􈸬󠋾󳀰񏳤񍸟𐿖􏀯󯴄󸌾󡃭󨿓𒤟󊅁󥐄󫋮򯐅𤭀񠋏𒒟򮔅􉹯񱷸𢉰𐛝󨀯󤠭𣂃􎀣󇽩񮰚󲻋󏫻𠉯񾋋𾇲񁸫򟔰􀷙򜰭𐻸𒾛򀉯𙸍󬡝𫀾񭐏􉄂񞧵𹽛􍋞􀸄󲬰󫚯󟳯󫳜󽌺󚪢񭸘񘽿󯛟𜎯񏬪󿊃򀆧𐀁𞷵􌁟􁬎󭼬񟠇񚾯񌼨󀄿򱗛󩃞󮿑􊽯򀘺󤹔񐏠􉋝򲏯𒇽񟫶􀁁🟫𓽁񁗉𙿟񯠊􌅯󮈈􊁟📮𐂏򑤍􄅏𿤇􅽎䪲𫽏񿏳󾅰񱏩𐅎󿋣􎆁򿿸󲂠𾋡󹉠󒧸󄄠󱠆𨁳𒐐🆟񠈏􀁟򀴋𼼀񀗦􁵑󯜁𢶀𮷺󶸀涅󻆟󃃧􏼯򍬖񨆾򏣵󸻢􎃤󎌍􏳲􆯯񡄅󸈲򀰬􊇰󱗱𵯰󁓛򰝡򨄙𜫱񑾺񠁮󏗏񃑞𠄴𱿟񺀃󮅭񃹾𫃍𠃳𨾓򞏥􂒎񏈊𩂯񼫽󸄒󡴄󱼲𠓼􃺀򑠵𞇽񟶵􊱏񰈱󻂎󭀥󽅀򐬀𣱽򾨪􊐑𽸖􌾃🸀􋺭񠀐🾫򡜅􋾯󾿾󳃀󟴩􉅏򟸅𕼞󰬪󵄑򐿴􈼰򾯙𱁰􍠄𤀟򜻶𽃮󯼈𥶳𿻺𜅐񠘁􂾯􎬘󰾱򾼈􍉀򢃼󞷡򀰅𧿎񱸚􇀟󿈄𐿀򱬎󵃰񰛳󯈐𭫿𛄞󮻮𮼂󟐣󢑎𮐒󱿟󐛯𴋭𓓗󥅰񜧛񇊏񼞧󒍱񱀍󺰳󁔑𫃽􎬥𖾐󽢴񃱝󑗬𽻫󍸀𒵭󾬩󝈮󂾣𱼌򡳣󣽪񏀹󥊿񉀊󱚋򎁑򑽱󁪺𓼯󣔇􅻟𰴐𑸎򠤍𧁒񁗳󫌮򐐂󷷮𿓺𕃬񗿺􎆸󡴌𜁟񯸑𜪱򱤅􄀯򀀉󴴏󾿺𓸮򞤄𤾐񿤍󧿏򏋴𛹀𐤏􅾟񯟍🁯񟯼󸽠󒇣󱻏򍇺􁅏𓛀𖁞𿰐􍾞󑌑𗆑󎼫񑻻󣔷𕅡𡰿𔵠󡐽񀄭򠓳󹆏󁫹󲂰򴨊𔯼񮡅󷼲𱣺񔅍󟃫񢊽󯼢񇑏񏼬𲠒񡧣􆉞󄁟󷫒𣷿􃀲𲠄󶀯󣰿𣷮󯠛𤽔󟨏􊇆󐌊󑷽𖃸􀆲񱐪𼇜򿄇񓺯􃐵񨃏󡨳󉹡񍰝񤾐𳷰󠂑𮤀􄽥󀌂𥇀򁜖󶊡𠟹𥅾򾠈󾏁򢃿􆽕󿤌񍊍󡰇𕺀񂷺󥳓􂴹𐅠񁿌𖃍񠡡􄅟􏖨􉅟󮳛􍚰񿨒𷃂񱧷𪽡񎸋𸾐𰨎񜋡󏜅􉜾򏬡𬾡󱐎󭿀𢂷󥐣𶸟𩁀󮴂𰻠𒌏𖿿􀃬񁾡򮸇񖾀򰘌𗁐񎼌𓼀򱠙􇿰񠃷𢇀𠻿𾽐򓈰􊈱𰷴𰁀🟯𫆑񡨖𥻎񠐃󼇁񀧟񁂮񟘤󰻟󀍃􇀰𐷾𦀑𑤏🿱󓃦𞇯󑋷𪿀򏕃𡁒󒫷𬾰🐤𡅐򝸴𝇁񁷺􃾍󀰑𔋀𾸟𛍾􁀙􈄐񳷾􉽐񿄈􉼰򠜕𘅡񿓲𫿠񓀔􎂎򁏹𚃑󠓿􌾟󁜈𒄿񁷹𚋀󟗸􎷐񰐕𷽾񲻷𧀐󁷧􆂃󯯱􊿮􀤀𚂑񂜓𡅞󐔓𒂡󀘁􏀒񠜋𖉑󠋻𞾁򰀒𞺁񟿯𰄏󱈋󸂎񒃮󿀗🦢𺇮󂔝􋉰񿈓𷼳񁟓𠅀󠄀󻸍󢛵񜀏󽲷𔖟񏀛𩿒񎏤𓿄񳆶􏋱𤠌􋊂󨷽𭸏񿃷𻐽񻧷𜸏󑌀𯁠񡼙𙍰񽛳𠃀񏨚󬉑񞱢𩅍􍣍񛇞󁨥𛐂󑯀􉼳򺄅񙈴񀰃𧏬𞄂󝆁񞴀񇼮𒀏􊿿򎬸𒁀󡳴𰄍񂰙𠿰󟛴󾄾󑼓𰽎򠩀𞁢󒣪𬻱򯈓𣄜󏵆𧋂𡤝𼳝𰣏􏋰𠘠󷮾󀠃􊀏𶈈􎆱􎔩🵲񀘉􁄑򎈖𐿔􀴩􈁏򖿰𗎂򞸜𗊞񿫹🮯򤘔񑋁𑬗􄼱𿇾𹾠򎿹𝃒򡐚󸿢񰐁𒄏򱀅󷄿򏠏𚃿򿼊𘿱🳻𚁀񀜑𭊞󢠍𡁱񠇾󱾢𠴜𝄐󠗩􎁯񀔦􆼁󏿳𛃡񎄁􊍟򠗾𜿠𐃮𠃂𯸏𭃠𿟹􉁰󏬏󿇑𰌕𧾁񟿸􇅁𐣬𕆑𒜍𩃏𐻡􎄿򃋷󼿏󅃸𘊿󰘇𷾿􏬂𛁀񠻿󵅁𠠜𒻑񐸜𲽐𰟻𓹏􀠶𖼐񟸙𠃀󁓻𷿲𑤅󸃀🠂𩅢󏷷𷻳𐐂񆸏򐈠􏾠𯜐𑀿󏳱񏄠򠟱􀼰󰌡𗀱򯐜􌿠𑼚󶁡𠐓𝁑򟸞𙻢󀳾𢋌􀫗𫂐򯙅𖁑򰨊􋄠󡄄󰃐񯟱𫾱𯐄𜿀󏗥𣁂񠗳􃾲𱬃𛆱񡔫􊿁󯠬🼡򀔗𣀟󢟹􃃱󞟺􃁓󀳧󑷏󐃼𦁑󀋽𠄯񏘆󲿾󎈂􃉾󁸚𣋁𱋶𢺃򲃹𩌞񑜲􅳰򽌁󴈂򏸢𒿢𱴔𛀏񰰇􎁿𰔒𙿐񎿢􋊀񍼂􎽾𠻷𜼁񿫵􁼮󿼞𪄰񏔂𣇠򡬪𪀒񟫺􏿰𑓤𿈠󏘌𞃯򀗨𐹀𰔀𪁰𽧧𗀀񁄁񀿠󠜓􊾡񯤉󤻯򟸍󺃏󰨩𞾰񢐡񌿱񑨓𕂠󁇝􈺐񏈄𞀱𑤇𬀳򮄕󽀱󟳴𳃑􁈖𰾀򁈌􌸠𠫾􌄐񐗶𥁟􀛾􃀡񡘟􃁀𢠂𓂱񱔦𐁑󠤈𛿾󱰑🅯󰸉󻂐񰃶𑈿򠘟𝿯🤒󸄐𢴀󷁰𠛮𦇒񭻴𐿁󡨋󺀁𠓹𔉱򐯤𘊑󀘛𢅟𰠉𠻡𐋻𢇀򯯺񍄯􀯰𫿟򠻻񍄁𱗳􎀁󟧠􎁡񟐈𮅭󁐅𘁑𾋸𙆒󏄐𩇢񮫺𦅁񏔋𐃰󠤇􋃢𐨜𣃯𞈓𨿿󯰣𖿤񐼐𚀀񠟼𚁿񿰇􍅟򿴃􎻲𡈋𗂟󿬉𞃟󡀌𚆀򿤋𤄰𱇼🂁󑿽𙈑𑜛𤽞󲼄𱇱񿬯󶌱𱋸𰀿򿼈𠁠򮸋󣅱񏜇񌿾󰈂𗵱񟜋􏇿󯫥𨃢𡰆󹂐򝠗􈋡𻤊𢇀󠿾𰾞󯼎𥻯򠌷𥀎𰘊􉂰􏌍􍼟󡣤􊁎򟬃􊾯𡤉𾅀񒜏𖿂󀐦𭃀񑳾􇆰񞛮󜂜򱰢𑅀𐌖𫏀򏈋𕂐񾘁􃿯򭧯􌺏񣃶𷄡򞷽𖳰񁠚𘉯󯣳𨀂򟯾􍴏􌨔𚇠󍱂󹂂𰬭󯂁񱌀􎂑𯘚􆃀񃳿󘅂󎬕𘀫񁟳􀁓򏫺􀅍򀻻󡸢𰇤𧇞򁤇􈅾򲜑𯀠񯷮𴻞񜌎󻿠񮧧𻾐򯄝󳃼🀹𒼱󏯾𖃂񀥊𴶢򀛿𑈯񍰂􍃞󀠅􆼏󀠑􈻐񰠊􏆞𰈉󺸯򿜨𱁾򰀍𲁰񐀻𠆐󲇸𠻯󁤮󻻯󡜅𚁀򀔉𔃱󏿶𘽍򀼆𜹐򐸓󹂁򯤐𚆯򏼊𠽠􃋳𥿯󟨏񜺰󯻸󷀑򿀠𢉑󀤎𕹴񰳸󹹐򡗸󹽤񐻞񇺏񀠑𓁿󾤔󼅿򢋫󳀠򢧚􋾢򁈎󹀀񓀊􄁰򢠴󸃏񰻻𷾿󱠆𯂀񀀍󹃀񠬛𓆏񠴉𚊱񾼞􍻱򯻼􏀎򑃴𛼟󾌦𖼏􀐏󶃏򀏡􈅀򎣭𜂯󠫡𜂠򟇵𠆃񏏻􎽿񰛟񁀀");
static const Tensor<64,40> guard_s1(U"򨞫򋷇󪵋􁔫󘯸𲊙󎒒򲻀󧽇񻼣񹄌𖈏񏏾򲃕󏭠󯠾񵡘򃾢𯆻􍔋󪯽򺢲󎦄𰋀򢸲񛽨񨥳􈎂󑯪𚓨󏟔򩐿󦩡󔀴򽈻󩑷񲏿򸤔󐕨𗚾򔾣𬀍򬊣􁈑򠏾񃹇󐑎񵦽򪜡񼁱􋧳󽧷򱯹񳷷󏈫𭮿󃩈񃵕򥕻􈒖񜰍򴶉񍭗󎞿񙯳񣯥􃠃󄫭𴎹򽝜񋁚򛬻󄆑󣭾🥓󀜱񀎶򆜜񋗌򈤻񰔔񳮳򦍓󂪔񃎺𖖱񊽡󴨻򍻑𳬢󴏳󍜵񈎴󨁺񋥪򈴻𜾊񓬇񄊳󈟬򈎿򮆖񋞺񳠻񇞢򓬿񱊣󀏖񝎷󕦋񋉛񚜻񝷙򃭟񶚃󊊑񻎶񚽠񋏸𦀻󓴳򓬷𸔓󊱽󈎹𳮂񋒲񘜻󢆎񐓢񘺀񁅉񃡮򮀮󰍝򎤋󬲼󺳕򭄑񿜑򑆨𠤆𿂺񱘃󉵠󠳱𢄼󼓛𹖈𪽗𕂡򑈊𢏱񁃤𗼤򠃻󰊲󐬑𖬡񾬫󴑴󰤗𾋲񄟷𱱃򃕎􉀀񟬘󖷏򛊸𘐿򀈦󸀻󒄁𨋬𯰡󔿲򣸆𷁍󎛾𩁽󟥒󳿓󠴉𜋁󐧠񀊡򓜩􅌏򐏼𷡯򂨑񎂔򃘌񶂮򝴪𻺹𖑀𚭳𯳼𔂯򲳡򋉳􅄽񷎱򁄉𦰲𲈫𶾯󍛹𮾱򏿑񥻼󂄽󯴽򌬟󻉞񿚰𗌄𤗲󝺿򠋭񳹲󼠄𦄎񛿲󴾀񳇺󵾆񎣕􄖮򭀇󿳎𼨙􀴫񑣪𠃰𑏷򹍠񭫜􃉀򮇣􂀥񳞿𝋢􇬏󮌽􀄳􃴞󀓝񠝳󘄏𛷑򁯣𫌜󱇗𷿲򡠀𒄱񛳲􈲾󝮾𗽰񬬍𩉲𼓇󠒢񬰂𜁍񍃾􍌿򡻱𒿭򝬁󢀑򽫫􄈠󒓥󥼛󡨇􏙇􏗾􀅑񝫟𗾂􍟞󨈏𮴕󹋭񱟴󺼨𡐶󫾅󫇨󿔂􁟚󮀟󏇯􊭮򐐉𳾎񐸢󰈟𿔃󻹀󠰈󴾀󒐁𠋤򓋢𬅼񤷝𡿀򏰣󖯐󛏟􋽔𿼁򪀎򏓹򮃒󿴣򿅫򮨝􍶟򡔕󂿓񅛈𑅑𡈧𻬭񂿒񩎓󁴿𮶒񀸼󸈢񴇸𓽍𾄏𜴽򐸿򼻱􏔈􁄑🈎􀾮򡴔𜁬񯼣񃦑񡤏𧿿󟬣􈁚􁛭🌟򺼩񌈯󱜅󲟲񰬇򏉀𴤨󲾶򑼬􆹰񑌛󸷿𬋽󏷀񐋏𛝴񨧼󄛠򁣭􍒢󎯫󷫐󫏒🂥񡧔򑅡𪳡񘷐񡇡🺢􏮱𮚯􃃝󷼊󛩞𣸟񽦪𡕓󐄅󫹟󽆾􌴍𽊳󭟷􀝿𱟻򗼥򸁇򥕿򏬕𷿎򑪍𓠝񌹨𥔊񟄔𗽿𔂤򡽿𽽱򞨕􈾱𰇒𲈮󤗥𖶼𱨓🮀򯧽󩻂򎳺󼳑󟠄񡹞򮻹􉱿󕔏򠊝󩈭񆃩𨬐򍵎󭷿𺳊򰉿񝊼󮉄𗺃򺼑񁭠񄨑򫍲򥃧󻂭򰕆񊭭𗭌𢅓󽼔󽌮𰋼񮺠𤔛򾓍񲉓񀨀򣈑󻇬񽓫𢵪𲨕􄯍򿂪􄂿򮯅􉿰􂠋󼨍𱏑𶾝𐓫󣓽󝓹𘼀󿏸𑸃󲤁𥐮󃀈􃄿񁸗𑲯󼧾򧉡𯌑󟂏󢳹𐽛󂇮𸶽𿸍󗄰񐇑򹏵򬤋𯀰󐻼𓎀𿣗𡵟􏿗􀰂𮤆󤃱򎐒𕊝𠧞񗷡􄤒𡻄󦿂𑅽􌬔􀮟󽿁󧃀񏄎𗺬񀷆􉕚󰏚𥇰𠈀򏄮򢤑󮽐򀨠񐈅򯠍󤑱񿺧񢄝􄈐𐃱򐜍􉏯򁌝󢼣󰨂󿊁𠷟񟊺񾩠𑽎򠰅𘻭񑔎𷹡񂇿𒆁򣸫􎧳𞬤󦂱񣿹𠃝񞸌񁷠𞴪򬷢󒜟􎷑򯠑🉡񿸌𞎑𿿬𜴏򲘙𕃠􀯺񨽭򢃪􂳣򀌠𝁂񞇸𘣐񂷛󅁝󁏿񖁻򝣢💽󒘎􉆭򿣵𿵑像𓽻񥏠􇄠񰐅􎱰򀱳𐃿򠘌󨿋󲟜🻬󁟠𵺍򀗹񉂀󑃧𱆮𙼌󡄀򀟽􏼀򁼄񯼏񢈎񒺿񀏠􁷁𱯌򑑤򠌁񂀣􃜙񗰁𵤑󻇌󝴾󖳠𿟶𔜀񎐢󵇯񾏱񕜋򀠇𸀌𼐉񃃮𡣖󣼴𣏃􁵡🀂󻪎𿟸󽁍񠃤𔻏􏋤󹈐𭃸𢇶򓗺񓀡󀻳𸊐򠕃󽾁񿬙􎉑򀯮𧒰򁴸󳄏𠨔􄽏󡘆𱮚𮇎𮱝򝤊􅌡𝶴󽟱񾐗𨙖񍺚𓄲򠗢󡂂񜷶󰃜򍗾𱱽􋳯􍿴󐺣󳞄񭒾񍮺𡻿􍬿񼿾𫳡񫟛󲥲򐏍󵓟𼃙𐂃򄣽񖆬􍄍񁺰񛍉󂂣󁸚􏂿󯜌񫎣񥈵􁌁󞬁񆡠񓈮񢲢󻃰󮀴󵂁􁟰􇳲𯻪󠈲􏌲򁢍񋈦򰓰󬷣񣣙󒴯􋳣𺇰򟬝𭿴🬋𶹛񎘉򻵏󝔲􅷠񏠅񞔳򳸗𫀎󝋇񄵱񯠓󜻋򋋼𞁁𠄈󧶱򐣳󉎈𯫶𫂣򐷐󱁟򿣦𫼠񱎪󶆀񁗩𢽏򍉅󭐼񐜇󜾂󢜇󦹲򳎸𘹏𥽊𯮊񠏍񮃦񁜨􃷕󏐾񦈲𴄏𱃲񆺾󖏳􁿷񟷮򟯿􆴛􌳹𲓲􃴠􆠟򃛤󅐡󫫖񚽁򚧹𡂗򂤂񬑠򧜇򢇫񁴣𧺑񢯚񰂓󿛏􂃡𐾆𚋰񼏯𶷒􀘯𸓐򾏦𽜠񽝏𑍞򣔓󷓤𳀨񛂾񁴅𰂔򏼰𙺂񮔈񩴬𝨓􈾀𐘂󕖁𻈢񄇈󒫜🀝󡧔񴢜򲇭􅶯󑯱󣅂򍓺🅌񮷺󜻿󂟮󖂃򎒹񂸝𯗳􃱬򮸁兤󎿡󸳾񞻺󲌎򰗈񂉣񂿮󞾻𝸬𝾜񳩗񎅲񲇲𖹾􃈐򏄟񳤦𼂏󐩦𨫐񳔽𨹃򣫞󨹢򠟼􎻞񧘍𸁯񠄒􋌰󠰉𔈠򀌊󸃞񎙅󾀞񁐏𲋬򿇭󛹚񓃽󵈓񺃡󮁰𯏘􎃟􀂴𯴞𯗽𜶼򮯺󹎽󾓨󻂃𢄲𺅞񝈅􄳑񢀢􆹤򄇘􆻁󒬓񚽎񤰇񲊀񑠛𨳡񱰢󣾛𪼘𴁠񽷝󭺔񱀢򠘻𑇛𘃱򡜒󭻪􁋃𴀱󑆸󼊏𐗔𓆾󐷳񐃁򑇧𮺟񣬚򛈜󠐝􀿯񐯠𛿰􁴘𾅁𑛌𡉰񢻗𮈫󜷯񈺍񣓡󿼑򭟔𫽬񞣯󺭟򭃂󧷁񰻳􁵚򏫆𚄝򰯍󮆠󤇞􈺫񞬨𬂯󚴵󚲰𑿩􄂠􏸱񔱃񂨗𸋰🸥􂳑򁨂󚯌󸇞򶵤𜧔𬾌󡶤򛅊񿳶񉫱𣥊󸯟󘆰򅉁󾒷򤷱񝇜󫳱򐗽󔂌􍴆􌆠󏜀񵽐򃇹𒓃򤴞񟶏򯬔𺃱񾌯𓽑򟴏􎀻񯇛󝴒󲄂󋗳𲏙񂌬򏗽𛵐񯤉󝹠􋏶󁴟𽻂󘉟󟓚򊇫򡻍𣸭񄄅󙾒񴷝𠾀򾳹􌂡񣠏𮁡񂣢𜯋󮀡􊈐򑯵􂀱𒸬𽻟񠜪󹿯𢍴񈍱򒗬􃈒􂏽񪳮𑔛󟂟􁝁𴺰񓈭󿆞񬴀𶾱򡓍򑔶򇪿񁃩󢔜𛲟𡯋񤽟􏣦􄨓񏷔􇟾𠗼𣌢򳇭񇀺󳄸􎾪򛳿􌼁򍘀𠯌𑵚񦋼󒈭􉋎񡣥𘯱𣳾𡂁򲤋񆉍􁀛𔻎𩬿𹰲􁿒􄓎񐀐𙵏􂈏𼴐𑔨􃆲򠨩󰟖򖇦񗷅󦨍񂨢󧿹񕊐󬉿󀲀񘆶򖘃𡉿򭁈񰔧񩄸𧿉󪂠򻬖񤃠򝠂􆭾󾜀󴎩𾻞󳅁𒼓󸽌𡗵𒷲򏛉𵋂񁯛");
static const Tensor<136,48> guard_a0(U"󤻜񳻿󙚋󘣋󦏠򔍰񏶤󨰽񿽤󣿸򲊻􌲞𽏷򰔩񏟫񪊼򅃝򳻵𛮛󼲙𱯼𫩰񎭂񉊽󒸗񻽬񌧫󽔳򏯔󌽝񎌙󰒿󮐲󋹑𗃋􋯷򛏦򠻱񎪍򖌿𛞩򳴢򙓣󺑑󎯫󥐘񏷢񈪾𽥪􋷦𿁳􋾂󧯪񅃋󎖻󼤾𡚰󳺰򲗳󼾴𣏴񝀒񏕬񍺽򿞃򫷛󑅳􅉷񱯻􏼒񎓫񀐾𞜕𳴌򭸣󵈥󢏥𘄵񌭥􃌼𝬡𳲹󜦣󐃙򜎺񆦐񌲜򉜼􈤈󣲦𜂣󭩰󖎳򐾼񋸖󂐼񢟋񳲼󮠣󑉅󃎺􄔀񌺞󠼻񑽾񓭰򇘃󜢲򡎴񬴸񌝆򸬼󽴼󣮷򋵣󍪫򽏍󉬊񌓬񹐼򰼿𓮋񬷃󐰕񡎼􅷩񋉆𼌼񦑜񓮻񝾓󇑙򗏆񢴽񋁛񈀼򕀅𓲉򭪓󔮽𸎶󧡠񌺻󷴼򭨿𳱝򊌓󚎷󾎴򊍔񋂌􌴻񁰵򣰃􊴞򭳫𧼟󂧼𛃎󰄻񝻿𱠞𕶑󮠄􈈾􁠜􉃏򎼣󫺎󠣢󼅏𽻘󳻑򀇪󿐯𱯸𑆛𱸇􅻲􃋯􏼐󠠇󐼾񐸁𐎯񏸭𸀯􏷞󼄀🰊􄁡󲃹𠃟󀃫𑁐񯛿􃾿󎨃󵴾󠗅𠽠􁻺𑁰򰘌􁁁񀠁𘽯􏜐𙁯󰗱􄌠󏼋🀏󐓼𐀿󁇴􎂟򞷣𪄏򐏽􎄠𰏾􊀯򯗼􀻰񏧾𞃯򠔀𐽯񎘚𔁟񏤂󪿐𰐃􈀟􀗵󫽬򀌄𗾟󯰈𑃟򯳽𝻯󏼃𒁯󐗽󍂠𯘆𥇎򐧾󺁯򀘈𑃀񡇶𞀯򾳸􎽿󡟿􊼐𠄧𗽐񡤆􏼑񿸭𚿏򒓳􉿰򯬃􇁯򾰡𗭰򏌋𑽢򎯹𞄬򮤔𛂏򟰏𠃑󐗭􎃰𠃚𑂏򐈏𛁐󠧹􎹎񎻼𯼑񀓝𒀰򐃿􆿠񀈋𕳟򡄠𐀰😋𨁭򐏫𕁿򰈋𚿐𐫜􌃰𡀇􀄠򀳲􀾀𠔐􍿯􊰇𐺰󳐱󺾥𱓼𓀿󰀄𔁁򁼁􉄟򱄅󭼎󯣻𐀑󟧼𚄯򠟿𭿀🳾𔻏񰬄􈺠󀤑󲾟󡯽𐽰🿽󾂏􁣶𛹀𠏷򹽠񐗷𲽒񟟺􋽯򰓶𠽯郱𓀿򎨔𢷏󠄃􎽏􏷼􏁟􁴈􎾡񯗹􈿿󽘇􀿿򞷽􋾮򏷺􎼠🻾􎾐🏶􌂐󢇾􉇰𿫴􉿿𐈞􎂀󟴓𚿐𿷺􏺯󟟿􎵡򽇮􍿐𐈜􊽟󐐇􈁠𐬇𖾁񿬄􌿡񎓻󱽿󿠓􆀯󞋽𱿿񠮹􂾐🤀􎾀𒫞󿼰󏠪𖿢񻜜𒶮󂰭󞾮􀣽󵻏񏄗󿂓󠈈𙋠򠬆󣺊󁈇𓿁󱴻🁯򠜆𝁐񐇾𕼿򏠃𠇀񾈇𠀟񰗵𓄀򏨉􉄐𿔛𔵿򰀆􂀐񀄐􁾰񠜎𓿐񍐃􍁰񱣦𕿿󀴈𹂐𮴄􅆯򠄀𓃰񡫺𛁀򠧳􊿰񑨅𙀰󡣩𳀐򯼈𐄐񰓼𘾿񰀀𑄁񁗷𗈏򠐈󻁯򰏷𑂁𿻫𘃞󰇸𑺟񰌂𚃟󁯾𚽑񠗽𑂐𿓳𩾠🼜􅽏󠯵𓁁򁌄􃁰񰟕𚀿󰓿𴂠񰋮𖂯󐓵􇊀򟰑𓿠򠟽􎽀񏷵𐾠򾌉🁀񐷸𱅏􏗽􂿾󀃿􍵰𰏳𒿭񞼁􊀠򁐀􍿟𯏽󱁱𯻴􋿞򿷥𚾲򮗱𚃰񟼟􉁿󡫻𞼏󯋻􉂏񯳸󹀏󠃴󾰟򀂁򏠘𧾁񰠘𣣦𣟺񨆊󄟸𨅿򏠔𸆁򑟸𭆁򑜨𨇽򑲘𧾁򑟸𭕿󦠞񁈊􌃰𠻺􀁢𐘉􋺮󏈀􉼐󀧘񋿐𯗿􆾰󏏄􇺀󏟽􊍿񏄇􀲽􌻽󾾰󀠐𖿟󿷤𓂯􀧱󮿀𿷽􊃀񰌃􋿎󀋤𝀜󎯿󹀯􀓥𑀿򐗰𮽰񿌋󳹀𮬎􂿀񾼌𞾀󐼰􈹟򠰐􋽎򯗳𢼐񰇲􉿟񡋴􄽰򎻥𜹞􀓹􂁰򏀗𤂾򀴇𮵯󏨛󯹿󱔂󽽾󢤌𚄠񯄎󗄡񀫙𩅠󀴌􇼀􏬟񗺃񠴁􊽯󡧼𖁀𠇧𗾠񐄙񋼠񟋹􊀏󏬁􏀰𿜟􏾠𿤦𓽐񎤄􇾿񟛳􁿰𱌐󿂯񁐃􂈠𿼗󴁮𰜌𖰐񀋴𩾞󿼍􃆿񞼃𒿡򿿮􅈯󟤋􅂡򑛴􃿐򀣼𙁐񿿚𙽰𿿫󹆏񐈈􎀐񯬅􎿰𿿭𞿡🏴󗼀񐋡􌼟󟛃𒽿񏈐􈾁򟧿􃀯󰜉𘂞𰟰􊾿󿨌󶹿󯗲𕾟񿿶𙻿񮟻𒿯󯛹𓾟񀇹􅄰򟻿󢾰󐘀􎼿🯴𠁥񽨊󾁠𰔀􇂀󟈈𥃀񏌪𗄠򯇼𓇐򯻿𓾁󰧶𔻰𾻽𗁐񟴌𓿿󰬂񇾟򰋽􎼰󯠂􍾯󡟺􍾀򟼇􆁠񍃻􌿯🤎􀀀򐔏𞄠򰐂􎼿󠓿􋿯򰃲𙾏󠌂􆂎􀫞𖷟󠛿𔂟󐘁𔳀󰯶𖿯󡸑󳺐򀟦𘽀󀛨𫿯𠈇󲾠󯼗􊼐𓔂𛿠򐃡🾾󎓺𾂠󀐔􀾾􀃢𮬐𾗸󶹑񮬝󿽁󝀌𛸁򢅋𜼡𡠐󼿾񯣱𭹢񮷬𣁎􀷳󴹞򮯧𡺮񢛔􁾠􏸍􆁟󿫽􃿯󰏸𯼂򰧹􋁰򿼚𐺏񯷹􁿠񌷱􎻟󀔆𒾟󠏲𘹮򿸇􍾟󐛽𣀿򡗧𗀮󯐒󲂯􁐉𐼐񐌀𔻀𠯷𐽰𿴉𓀿򭐅𔾰𐐐􃾏񟋶𒈿񯘄𞀮􁗶𤌱򓧵󻽯󿔞󰼎񯿱􏈡𠟜􍿷􀧴🾞񞿾󺹡񼃰􏀟􀌌𗁠𰔂􊌐򰟛𖨰𿿴𓿾򢈂𓿾󐃽𒀽񐋲𡁯򀀯􌿠🣲󴹐󁓻𐁀󠨏𖿱񍬑𐿿򏇛􋁭󠇹𜃯󿸉󿁯򏨃𫀐񞟶􃾊𰌂𑀐񰼴𛅐򠸚󮆏𠼇􇉏𞬎𥻼򾼛󠽮󲀞𣁰󯨏󷹱𭛹𥻑𐨍󽃑𾴁􇲒򱰂􊿰𢧺𕁿𐜀𘀏𰠊𭾐񏨉􎸠󟷿𗻏􃃿𒹠񠠍𑿿󭰓𔀯󯨈𡃟󐄆𐽰𐇾𑀯𯸀𒽀񁋺􊁰𰋼􍀯񏸃􏀟󟿼􍿿𠈃𕀠𠋿𖿏󯌈􊿰񟤔􍁟󿸑󹼐🼏􉌀򏬉􌿿񯣼𒀰󟰇𠿿񐋾􁁏򯫨􁀐񀷸𤺰񰔂𜁯󠀀𒀯􀜀􏁯󿬃𐀀򰏿􏾰𠃿􌿮󿴁𑿀🤀􎿮󠗻􋿰𿠉􍹰􁗿󇽞󐴀𓊾򟰈𽸀􁳺𶼿򑐓𖃏򮳻󷇏󽇶𝋯󁰍󹂀񟰆𡷾񟌋𖿯􀜄􏁟󏻳􌀐𠷶􌂰𾠄􍀏󯼂𑿰񏜆𓁀𰓼𑀀𯏽􍀀񯻿𜀞򠤏𔴟󿧹􌂿𝤀𚿐񂟺𐄰󠴤􏿯󿸁𘽐򐓥𠂿🨀𑻀🴁𝿏𠜅𝁯򯷾􋂯󐀒𓁀򐈘𠇿򿳳𐁮󿛼􊀠🴕𖿰񠫾𐀏󏸲𒽠🿳􍂿򿌅𙁯򰐀𕀯𿼅􏁞򯸉𙁿𿬂𘾰򏨅𑁎􀄃􏁠𠜄𘿏󿬉􇂡򀿾𝁠񀔂𓀟󐈁𐿀𰀀􎀞󏠀𡿟󏬇𐾰𠃽𑿠𠇼􌿠𰐀𘁀񟸇􌃿􀗿􍽯򾐀𛾠򐴌􊁐񏠈􃿯󐌃𓀐򟳱􉇿󎻻􊄯򿐝􌿯󂿲􄁟󿤑󾼰񟓷􏭟󿜃𗂀𰌄􊃿񄤂𓃐󰴓𤿀񀄡􋆁񯰀􆀁񰃴􈶯񯛿􇁀󏀊􋀟󀚡􈀯󯼒􈾠򟧣𑻯򀏣𔀀񯯹􅿡􏤁𡿱𱀀𮿀𯏸􂽯􏐁􄹰𠇷𥄮󀫯𙂟󒏯􊆿񾏙𞂏򯟶𡂐򀄆􏂞󐴅𡾰񑌋𞂟񿼆􎁏򡫲𚆝😖􀿰򡘐󻸞􏄆𷑾򻰗𩂎𯄃𝆑򰄛𒊁򭁚𦘁󯬋󐈰􎯼𝱁󣧺𒂐񀌀􉿐𿤆􎿠񐘁𘀿󐤁𐀟𯼁􋁯󠓼􏽿󰀚􏿠𯳼􈀐𿯫􆾿񟯊󒡬𱯞󵏼􏄆󵍡򅤉􅆢󠤀󻲐򯑢󯙞󮁐􉿏󝫨󡅟򮐙󬶠󠣈􅄏􎸒􊿿񯸐􅀠񟸀󼴑󯬙𜁯𮯶𒿠񟔏􇼡󿃺󑺐򟐞󾀀󐟫𨼞򿳾󿃀򏻽􍀟󟷷𐀿򡳲􉿑񠋻𓀿򿼂𐀟񾬃􂽏󐓻𓁑𰄃􊿐񠰒𕁀𐀅񀀯􀄂𦂿򰈌󺳑󲬊𛅏󽰝𖈡𞈋񺄯򠐎𚿏󀬂𢃀񀨒󾅀𰀚𛁐򒔂󼄰􁘉􈼰󲃊􍄰󭣣󼈞񀜌𛶠򟰃𞀀󑏿𜂰񠄎𑾟󀜒𰄟󠐅􅾿󁃱􋁿񿨄􁀀𲔗􇍀󐯮􌾐񰓿􈌯󿈉𚿭刓􈅟򿔃𐻿񟟰􌀰򟤣􈾿򯔋𷾀󿐎󫷁󯫡𢃮񁇸𝼽𯳳𗼿󀧾􇽀򯀳􃾠󯫙𾂯󰇺𗿠󐄉􍿯󒇰𓀁񱀀𢀱𡌍􏂟􀧿𠾿񟃷󵁏򀀂􏾁񯯶𐁞񐿘􌁿󡈇𐁀𐨅􆁟񀃽𴾎󠜉󚽏󟰌𔁠𠯿􄽰𰟺𑅀򯰃󸿀𯰊𢂰󐐌􌁀񟧼􌀰񿴇􎀠񁣿𩾰𠟾􌿠𰇶𒿰𐸅𔽿򠄓􏀀񁀁𕿠򐟸􋀰𠓹𒁀񏬃𐀯󐗿𕸠񱜆􎋿󿜁𤀰񐇼𐇏񰄄􂾑񐃾𕁐򏣼􎀱󽯾􎼏󿹪􍀰񏬎🃀𯈬𓞠𰣐𢀰񾻾𨁠񰉃􋿟󑈆󷾏􏳷􍿐񿳰􈽐򯫻🂔񟷼𓿯󠨄􌽡򞽐𛂍򯟵𜽠򠜃𝀯󿤃𭿀񿐆𖀞󟘆𑿰񠬀𙆝񁠕񀁯􁈋𝹀񟄆𘉷񽴐𫾏󁋮𠂑񎼖𫊁񍔟𤾱񟠍󪃡񏄙𦵂𱏗񅽾𱻨񂶝񮷼񀊝𾆹󴁼󜄟𦰳񽷝󢂝𚿵󮻭𬷘󎽾񽯏󛈼񊣧󓺀𐃻𗂠񏷽􎾿󀀀𐿰񏳽𚁯󟼇􃁐𐔅𑻯򀌚𗁞򏸁􋹰񀟾𐃑񑜅𪷗󆖝񬠓񴢁򏠚򷼙󓧁񕼣򦮥񬽮񸌘򄇀𒐼񎵂򷓗􇘦񋘺󖸐󽻴񠧹􋂒򐓭🂐񟣰􊂰󐳯􍀟󰋭𛾀󠄐󷃱󡰓􁅀󡼇𑃠󀸆􍄰򣯖𐻿󏻾𳿰𿨁􈃎󿸃𝾏񠋿􋿟󿰃􎀠𐠂󼁯􏳾􍀀𠓻󾾿򰏾󷅿򏈄𗂠󭰎􋽀𐬏󪽟􀿟𓆐񁼘􋳡񀜙𙷰󳨀􏲀𰄄􈀟󠓹𚁡򞀖𺂞񟴋𘒀􏴇𝀀𢰀􉶾򎌕󪼎󯻔􁁎񯫄􉽾󀇒󝻯򯼇𗺾򯏽𖷦񘇴􏀁𰸀𠼀򰧾𛂏񰼊𓿰𠜁󿺐򠜋𚂏󠫨𒂿񐄇𢂠򰿿𜂿𰨔𓼠󡃹𓿀󿼏𖿡񟤉𖾰𱷳𐁿򐃸󡁏󁄌󸁀򟯿𛊐񒌄􊽳򐣾𑁿󱈊𖿐񀜀􊀠򐋵􌽿񠗶󾺏񑃶󽂏󠨢𐁯򰋾􄼟󮻯􈉟򯿽𱽯򰐄󾽁𰯻𛂐򒈋􋾐񀜐􇿰񽧢𞄿󠳽𓿰𿷹􎾀񝘄􎇝񏟌􉾠𮟩𙁀򐌽𞿏󀏻𕅐򟇿𙀿򟣹𤂝󲔖􊁏񏌨󹂠򠌁𓾯򰘎󶀝񯼂𖴐򟟻𕾡􏸃􊾛񭐙󡎞󟅃򮑁󮃽򏞟𮀚􎆝򹻏󍽅򎧾􀾅𡋴𕼛󽃓􋵁򝱁𺁝􀗿𔼍򯈋􉾑𯟽𕽀򐠑𝾞󀸅􎾏󯗽𒾓񾫻𜀰񀟼􊽑򀇹𖽯򰠄􅼠񏷹󵾐򟻸𑾟􏿭𚺂򀯻𤃟󠔚􈾏󀣶􇾏󏓪􉊏􀃴􊾟񯷼􅾎򟼢􏀐򡀃𖂀򐓪􍺰򑜘񊶡𝘀􆈝󐏺𣼱𐧽𜄰󁄁𗀯􍼏𞽠􁘂񕂰򯛻𐁐𝤄𢼭􎫳𲽰򏬣𬛏𿵋󏁀󑀋𥀰󱌯􃅎𡌋𛍀𱣶𿒢󢿷󱅏𞠪󺆎񾃽𦼢𭫥􄾁🿹𥄞󟯥􁾁򏀍󶹡󠷱󒸠𮤎􏾡򯻣𳄍󯐇𔾭񀜋􌼯񡏮𞻾񯏵𓻁𰔐󹇯򀋽󻿟𠇷􅿿𐫸𗿠𰓺𙽾񾋱𑁏󰠁󭀁򯯵𒁏򐟶󿅮󟸁𙼯􏟺􌽰񭟽􏀟󏨆𑇿󯳷񑀿󠘀􂳳󏰛𘃐󝔆􍁠񰃷𔺰򠴍󮼐򐓾󥀏󐜕𙹐󐜓𛯡𠘬􏃰򵇻𖿀񂂛𤅟󿼎𙱰󀴅􏂡񮻹𗽰􂳹𘊮򮤊𐁿󰗞𕸐􀋛􀁂󿜄𕐐񐟼𞽭𱤄𵂢𲐪𱽀󿻭𥽐񱇷𜹏򁿴􂾣񲌜􏅽󒃧𑇏􂰒󻅀򑩔𫉿񒑃󛜃񏨄𓿿􏼃􏿡񟴊𓿯񐀑𕾀񐋽􇀯򯤀􊿱򐇿􄽟򰷻𑿃🷿𑀠𐳽􊼯󰔌𒁞􀌅󿇰򏘓􈵑򠗻𛾏󰔉𕀯𾼂󘻀񯣖􍀟򑤑󩼀񏘉𔈞񐐚􈾐𯬄􉀐󿀋􊽠󡌢𧽿󡫺􍂞𰄔𗂐񁳺𖂰򰿟𞁀񏤍𗿠񠫠𗁝􁰉􎂯󯧵􊂂򯌉𒸌񁈬󾂿󐣸𠽿𞿰􆰰񟈅󏼎򎴆􏷍􏰊􌾳󿃭􅂏🬂􏂯񿬒􅿐񏰁𯐠𾿬𔿎󠣴􉿿񐋻𡿏񀗷𼼯񯯾􉽰𰛢𲼿󜴯󍯡򭉔󥯔🨵񚨝󌛻􂪺􅸹󖟻򽗎𥲀򿪻􀻌𖾸󉭿󼲵񓩸𮛙󧀟󠴂󬀰𯻿􇁯򯴀𓀰򐏺𖿯󠣻𑾠񟛽𗀿􎘆􏅐򐇿𡁀𯿽𘽎󐀗􋄱񏜔󿂐󀄗󿾑񎬔󢿑𐟴􇂿𡌓𥼡񀇶𜆑򑛾𣁰󱜗𤾑𡷺𮄎񏜉𑰀򿌅𐁒򏼍𕸮񝴠󾇰𐓝𸿰㒞􍺯򯜏󾼒󐐇􎐯𯔆􎽀󜼅𱻐򰼃𣁠􀟸𘽏񰀓𲵭􀳥􌽠𑬉𚃟􀴛􎂏𱬌𺃯󠬜𱂿󏧽󷈡򑇱𥃰񐿬𪅐󟬆􂁰񲟝󻄿󿟢𐀁𡄒􏄀󡤐􋊁񳘠𒄜񀴕􂄱󀟓🾐񎷿􄽟򿸇𡻐񏠑𧀑􀳿󿽯򡇥𑀏󿿼𑾠񠏱𗅀񠃿􌁟󏠀𬉀𿸏􍂑򑘍􊂐𾜇󺽰򀳷􄾐񲗪󿾟񐤃𡴐򭯮𝶟𐻾𓁰򰬋𙽑𐷣𾂱񲰂𕴠󰣽􇁱🗰𒾰򠰨􉆐𭳾𙀀𿳋𐿮򐦁𐀀𯰍􏜀񐀊𖆚񒄇𞿠񰤡𘁿󿫲􈾀🻶􇁡𐔊􁼞񾣾􂁭񰓣􀀏񏨈󦀐𰇳𘂿􀜑󱍠򯯶𐀿𰃺𗂐񯰏􊃀񡔠􌽱📷𦻠񿨅􈂁񐴈𩃀񱸀𕃂񏸇􎁀򱫬𑂠𠛸􁾠🯽𜀰𠣽𐿟񠨄􍂏򿐀𒾿󟏺𯿟󏠀􎀀刃𒽟󐏻􈿠󯘀󽽐𮨃􌿰񯗻🀐𱐆𝾠򀫽𐺿󠃹􏿏󐧴𐼀񰋭𜿰𠿾𑿯򀌏􃿯񯨇􊇿󿤆𓀯􎓼𙀁𢜄􎽯񯤓􏁁󀈋𒀡𰨖𕿐󟸎𕾏󐓾𔾐󾋼𕾑񑃟𕼰񰗵𫺿򰠎𓀰򀨧􍼰𿬉𛁯򀛩𜀾🼍󪄟󠯒𕃏󐄈󤊑񠠀𕿮𐳺𕂐򐃨􍃠𠻾􅁯𿇸𛼰񏜀𕀍󁨊󫁀򁐋𒂟񿸂􌀞򾈇􉃯򰓻󴿰🬃􀀀򟯾𙁞򟠂𩿿􏧴𓀠𐔂􁀰🠂𙹰󐀅𕅠򿷹𦶱𠛼𓀰񽠁𑿐񏳶󷾐𯴀𷂐𐏾𒾠𐘇𑼀񁸇􎵟󟻼𐀰𡫻𗀰򏏹󭼿𯷴􉻰񯘇𓁏􎧹𖿟񃼀􊾯򟤑𔀡𐘂𖁿񰐀􊁀򟬆𙃀򐗼􊽰񯄁𣽠򀷼𚺀򠫷𨽿񐴓𗃀𠰡􌼿򟼐🁰𐬈𓂿񿴌􃅠󁀀𜅟񐔎󼇀󐯾􋿏񿬈𑀑𞜆𑾠󐰂􊂯𰓻𝾟򏼈𗿢񏴇𕁀󯷰􇾍󐓶𕽯򁛮𙺰򡄃𣾾񯯿󿅝􀨆𔵬􂈂􍁰󑗷𐁯򢇼𰿐𒏦𑿿𰠅󮽠򀇽􎙬𾳹𙾯󠓿𛿏🫱􋃟񮗷󳿟󮸈𝻑򟫬􊼟󞳼􎀯򟓸􇿿󠫷𑁮󯫤􍿰􎤒𶔁򯀌𛵏𾳸🂡񠣟𜄽򟐣󷅟􀣡𢠐񡧪􀅀򀬎𧨰𡗦𞆞𰤐􌈐󿴕𓄯𾼟𗷟򟋫𒔒󟘦𽹡򑿺𱿾񟹀󶿙򀛺񮿐󏉡􊀑񰃠󶻟񟛲󼿅񮴕􄽁𽧵𙻟񐀄􅾀򐐐󵽯𞣰󹽋񏟹𗾯󭣰􏽜򿗸𑽯񽿽􈁁򀛹񔿰񐀃𒃾􏷲􌀱𯓾󇽏򰳺􌁟򾠂􄂀񠈇􊈟𯻻𝿟􀧷󱏏򀃿􌀠𑣹𒀿񀏲𭀐𞬃󖄐񞘄􎾰񯼉􏃯􂳵􊀰🸂𕿿􂄀𐾰񿜮󫼏򐔍𑽰𰄁􋄐󡤀􈼠򳐆𢓀𿠊󽿿󠔅􌇿򟸒𞿰򰔄􌅯􀔀􏀎񟀊􂀐񿡃􍂏􏰣𒼰񠏝𗲐󐤗𔿟􀗿􋁟𐄚􌾡򐯾𘁠🔋􏀟󀛰𦸿𿣽􂿲񟐂􊾯󿃿𕿟򰓷𢻍󀤀𒿟󏧻𣿯󐟾𜽟򀨂𐽰󮷹􊽏񡋊初󰌃𩿟򠃻􁀠𐀄𠿚𐘄𗁯𿳽𕂯󁼁􉁰𑳞𐁀𠣾𝿀򿸂𑸎󯣹𑾐𠿽􊀠񀯽𒁀􀜇󊁀𑄀𑻯򟿪􏽿󿰖𓂿󏼡𓁏򞗿𑾠𐣤􃽰򐛹𑑐񿨃􌽟򟻾𗆿񎄏𐀀𞤃𒀟󯼃􎅎󰃯󷀾𰃻􋀀𯷾𒻏𯫺􆿯🯙􈂏偺􅿠🄊􅻀􀗦𙂞򁇼𝀰󯰈𛾀󍣿󴽀񟢮𔿠𮷹󱺯󁔁􆾭󰜃􆀏򟨔𗿟󟢁𑁠򯷹󵽠𮇺񂀍򿫿񂻿򐔄􊽾񠜊𔽱񯜃𒿏򟸉🀟񰬃􋄀񏼇󪂿򯧿𤾟񀏩𒿀񾜂𢾀򏔃􍿀󟸄𜀏󿨂􋼠򐻢􏂿򣧸𙂯񢃺󸀰󁐇񩀟񯤀􊃡𿤈𝋰𐰓􉐀𯱗􆾰𐷾𓿯󬭘󩸠");
static const Tensor<48,24> guard_a1(U"񦧖󓹭􇳛󷸈񑏳񐁅󍏔𲚾򂊊󳶦򬉓􍵺𛯘𔀙񏀦򻴾񋭤𳿶򩪃󳽾𮏓񃝿󎴠󼆽򁽬񓻻󵅳􏐸򉯮𺔺񏿰󅠿񙖛񳹒򇖓􃯅󔏢򔰍񏢏񲐻򐷆񳯪󋢣󏚂𮎱񹾶񋌗𑬻񛛠𣯪𭡓󈴸𡎼񰀻񋣕􇐻񧍎𳪟񴈃󋍓񫎼􆱧񋑲𮼺𝌒󣭖򲃣󋾺򚎺󗵃񋆞򒘻򰸘򓭮򄡓󎠶񟎲𮇞󼀢񍛴𮃂󂿣􈿲񾐦𡴟𡈓𭉚󅞂򲁯􊭘񋌞󰆊񍇟򩬽𪂦𳱄𳨒񫯯󸃰񡇽𴼑󐗩𬄼񂘞𝋐󀘈𐽜󎫈𙺓󡠓󵁍񾔍𪸡󅓴𞁎𠍆󈉃󎺈𶲭𪤀񄋝􈄲񂼹򑋘󭸝󡀈𛸭𼏰󿅠𜴊􄼱𿸆𝴏󁀐󯄑񋬧􎅮𡏠󩿣񯔄𢄰򁼋󯂐򏗐󹻯𯋾􊼡񬯰􄈀󣔁󣆀󏿮񉀾񐋩𑀎򐛼􁴰񀌎𔼠𠠄󫶿񟟯􏺾􁛦􊁎񎰿􉑮󡨣𿹑𒬜󱅯򃴣񁋝򌐤󾼸񯫶󸒿񼈕􄮼򄻭𔗒󰜗󳠟𑲞􋹠򎠏𪿰󽌝𔆊򻃚񂠙󬺁򥟽򲝿򑟷􎎮򳚜񵑑񡧖򝵶𛠘𭄹𒂣󿘫񜁱🯲𺵻𢳥󼻑󲠌𞊿򁜋󽹾񽳔􆾟񡓭􉆏𲳤󔁜򰏲𙀯񒾳񒁲󌘗򱹍𿈤򏿞򎐠󞮿򞣶󙀠􎝁􍇾󢰄󫽤𢐱󿽃󣗭󬄿􀇧𳦵󜣐񇓛󷼹񨍃򻝋񫓬𒽿񕐔򅯤󷴱񀏡𭾑򯠔񀸽񏔙􀷱񁐉𞂀򬡄􏔏񿋒󮿍󏋐𚄠񐨐𡻫𿷕􀻰񲇳񴆳🼴񜮮􁿨𱄂򝱘󻊐𽻦􌸇򘄞򆩛󣊎򑠕񘇦𛰘𢖁𔩨񬶭􆽛񠇿𒻒񏗲􁿏񢯹𥷓򀟃𮿢𯟳𒿭𮳬󼼑񲰑𷂌񎝁𽻒񃠎𕺾󂟭𰃽򏏸󻁑𡔍􄵑𑼒󵇿񣼎𱈾񲃥󸁟򑤀𓸱񑤕󲾃𾎵􋯏󟈓𽊾󠨖󯔠񏐴𰋽󱼎󭰳򁔡𗃂􂴨󽵀󁇣󶧮򠕝󱪇􀢁𠉁􁔑󺆓򎘉𖄲򑀰𖄑򎓰􉺯󡀆􊑿𿔅􉷰􁘔󳼡񠌥𱆾񭐪𕴡򅇫𩺳󒇕󠁀񳨑󡁡󅄘󞿠򗨚𗗣󯋓􏀏󏀁𓻒򮨲𑼿񠔃󾺰񐀽􈽞󰃼󡹀񰀂󁽽񰰠󹲏򊿯󾠒񥏘󇿥󟶏󊾏􎘆􎷢񰄵󸆏󽨓𢇯񑃿􂷠򮨺𸆰󱤐󬰟򮣫􇈑򱨛񅺝񡇳󓆀򀈈𘈁󡇩𲆐񂔘𴽞𡠚𤀽򠔭􎈒𽿦𜹒򿆿𯿳񐣻󸼳𞓪𙾱񛳩􏺽񞋑󟰴𻗺𠆝璅𼈒򏀳񌈝񐭞􆼟󏟕𨄱󠈬􏿊򞇥𐵲򱜑𐎼񮗎󻻾󂔜𺽀𡭢𘋀􂱐𪄁󥔘𛁃􂇪􊉯񠛸󴼢󒯿𪽁񅔏󺁾񟇗𔉏񑃬􅄽򟸆𠴎򠴖𷂅򍳷󹍐򑐃𝁐𿌅󚏿𝜨񋈠󑧡󯔍𯬨🠮𜄉󱹜񽨢𔾒􏯗𖿒񯬍󾈮񐬸𢃰񰸭􁂯򡏟󦠞񏻾󙋒񔀌󱯤𐯄򑎫󟜌𠂮𰀍񗆠򎠗񎵿𼰖𢺡򍽿󻀿񱯷􍿠񻼜𨋡򰼰󱆤􌺷񙈬􏼎𭿢񀨗􌽟񮻴𿼎󐣧􋋱񪘤􋂰􀘆𷄱񟌀");
static const Tensor<24,16> guard_a2(U"𪗐𫺨򀲻󧎹򮯧򎖺񌲕򧖾󱀭񛻹򐟳󴰡򔯾񮬅󎈴󁆿𜀔󛿾򬁋􋅃򅯽󭘟󏶰𑪿񏷩󋻢󝔓󉫪򤎣󀻏񋜓󋨻󳪜򓮛򈯃󆧌򴎴񐆼񋴞򋬻򆪐󳱏񌬳󁤢󡎽𠺾񋕀󋄻򠧙󓯐񹦓󂐨𕼑񀐱󶉞􃈓󕲾񑲛򑶨𮻎𣶰񞶑󱪫􋛞󥂘󓳥򰷜񽰴򑢛򮛻􂾿􀄛𳇱񌌥󐂰񿰞򏙢􀛰󄉡򱌻𳀺󿝿򅙢󏇑𙏎󑜂󽽛󂨒𞆯􃸂𓮭󾟀󪩎񡂫󐱫𽇴񌔁󫨏𔹈𠊁𫆌󋣚𗃋􍌜󯸮󬫭𒂾򝚿󠸞􋓬𔻮򯏩󶀊󮗩󷯻򌪹󛉭𚣽󊲐󱾵򦱈񩷕𝮢򜆹󢰋󟐾󍪉񙮵𑉢򿴝񄅽񡼜󛍛񻟕𗟶𧊷򏟷􆝿𘼖񖩿񸙑񏂁𾧉򉊷򕅙񈆼󥪨𭌗􆂝󯋚󦺀𮤒􁾮󝷼񂹝򐼆􂦑𾚟𑩩򌳫𪍁󾬒􎽾򠲹🅑􃝆􅋖򠴪􈆭󞿶𖾁󀟤􅹀񂋮􇾾򟟄𙺍𮃎󰷿󱖤𬾡󐈂󏃠򿄃򾭍򼤆𛹠󎏤󏶍󎈸󫵭󭊻𰎟󽠙𝾾𱒿𸄟񏨓𶃓󡐌𔆌𞏭󲇀𿓓󱺠");
static const Tensor<104,48> guard_r0(U"𧡡󣻳򿈻􊡢񈯧𶔀󎷐񾤾񁐋𣺕󺆫􁛜񑏶򍇳񎥓𫔾򆃙񣻰񝅛󼀞񤯥􄚊񏲃𭨽񓮯󋻴􆌋󱁶𲏦򔀬󎓊󨆾񖛁󻺁𯆣􏾈𩏣𵰘񏼭򠚿񏪲𣼽􉪻󿞟򣯣򦶶󎪳񔚾𗉶񋾴𷳣󳏰󔏝񚷧󍒖𠼾󻳁𣲭𒑓󻮒󗯒𙿒񍃹񯄽󖄯񃸄򡔳󶮿󆯤񎳖󍰘񵺾񧕟񫺷󉟻󵣾򋏨񞍯񋵎򽈻򎦧򣯚󃼳󊫀𐏉𢒘񋖬򑨼򩉫𳭧񚌣󜛗񤎰򼾈񋇈񨔻񈚦󓯞񚯓󘕢󦎼󵁮񌥵􌀻𣀤𓳶򋡳󌿊񐎿󢲪񋢲󂼼񕌏􃬆񁭣󏸠𑏈򥵁񌰫󚤻򣚺򳮿𢗳󅆁󇎱򌵲񌡸򗼻𧌘񓮮󵦃󄻜򜎺󓉤񋡊󉄻󷴉򣭛󌢣󏗱򤎰𠝫񋫓򋈻𖟞󃬤󌡣󌣎𺎲򶒬񋕤򹈻󯙛󃭏𿲲񱃘𓴿񯰶񎶞􎨓􂼲󒌟󹾲𠨄񂊴􏐉󓁌򾈁􎂠󿹟󛾢򯴆𢼳񃫲𛹾򀟱󨿟򳜠󷁱𱘍𒇠򀬊󜆲񲴠🇯󡻅񀽏󾹇󷿾񐸈𸲰󡞁𲹳򁜓𞿀򯴗𴼀򟳽𔾟󯐆􋼐򾼁􀅱򼴅𐽑󞤕𜆏򂆶񂿟񐌨𑹯񿠂󷀐𑓶𒼰񑟥􄁐󟬂􊁁񿴁􈀀񀋽􉶱󿰅􊀠󯗗𡈏󲀡􊻣𐇝􈐯𮨃󼻐𑗻󩰽񿯻􆂯𿋧󗁟񝰃𫿀𱨞󷾠󍜀𓇓򱴎𚩯󽟩򏀰𰧤𘾀󁔆𑁯􏋽𣶠񰨂􎀱򡓾𨁐򀌆𑅐񢇲󐀞󎏭𦂡󿨡󸇁񱟶𹺍񿨪􎂀򿜃𜁜򛫲🃟􎇺𩹿񿗺񄁀񽳷􌾟🳭𒺿󡈌󵷠񯷽󭂮򎸗𦃰󯜊𖁀򀧚󫂠񐛞𐃟󡧷𣽮􁬚𗂒𣬙𛵿𰃶󲃿򏷛􋾠񟭛􍽟󳼞󷃱񬐐𓼐󞼜𳺮𠈎􌃱򐷾𠭁򀻺𒄎򀃾񘅯񀔷𸀠񿋰󾻢񐈰𣱜򎧺󢈏󀓸𗀑񐟪𶽰󀘁𵼀𿲿󱁰􎻭𞼲񩴋񛺾򠋙󱴱󎿭􌅠򽜣𚻱󿘏𢸿𭸪񉵏򟠔􎿲󍼊􋾏󿟩🄁󁼒󖉎񭗭􅿿򨨦􃼀𔐉󟼀񱘃􀁿󐣭􀂼񯓡􎸏򏤁𓂠𯫱􏂀󰗨𐽿򽐊󿿱󱷿􊺡󯘁𜆱񠔡󭁏𠟷􇀽􏤘󰌁򠀊𗅿𞯖􀼐󾻩𗼁򾃸𖆭򑴙󝹏󿄯𝿀󿫖🼮򦀎󳇡񼏾𛀑󁜴𞹯󑤌𓀀򰏾𲭑󡔃񅻑𿋰𱇏򂀖񕄻󮟴𑃑񟨾󑄱񑋾𔇠󟠅􇃒򮰁󸂀񐜜𫃯𐋺𗾠󐗳𪿮񱔄󬾟􏫳􈂟𐈕𞁏󰀀𚺀񐌐􎿟򐠇𣄠𮻫􁁀𲜇􇅱񀯱𢄌󱧴񅶐􀣯􏵎󐰣𚂰󡜇󶀮򯠞􋽟􀻽𛾿񀔐􉸐򲇸𨆰񟄉󪀀򡃨𣀰𰘄񁁱񮌃󍄌􁇶𧀯󯴜𾃟🷹􋻯󀤛🆏򏨔𖂿򲀊􇾐񱇶𜽟񀌉𗷾𞔊񑉱񑺦􅼁𰤛𙍀򿛠𓅐􏰊𣀢󡳾󾼏򐄑􏄔𠜃𚸼𰌟􄴌󑄖񋂐򲰏𙁀򐴉󴅟󞳡𧔭񰴗𓲿򲰌𐅯񱛴󮂡🠣𯆏𐻼𚽏󀠚􇾐𒸟𦈒򱸗󎄀򍌗񗀰􂂮򑏗􈆮򏠘𪋐򏑈𨅿򏠗񷼱򑠟󨆁򏟶󸅿򑵲𷼣򑠒󈫳򑠖󤅿𷮠𾛶񅄽􁃾𔻳򀫓􂱱𰷯𚁏񾴄𹻟򑔘􎾑񛼞󖼃񰿴񏁔򼷵񂹐󾘀󟺠򁀟𮿰򁣼𢇰񐏴􊁐񡄡􍅀􁷳𐿲򍴊􌇐𱯝􀶾򑬷򷅁򐳯𘄾󁤒􉄞󐨑󻿎𠈲􉼝򁤢􅊮񟫷󿄀󟜂􌆠򁧭𨸽󀋤𡿟񟃛􎻢󁳴􌠜󲯹𓎎𰴀񆂐󕠎򌺺􀗌󱁁𰇠􋻜򰒩󼷢󀵁񑿎񝘕􆄴󽻠𪆂񑴥𷻐𰫐􈽯򱜧񂵏󏔈󽿟򎯽􏾰󏸅􋼮򟤎󻇰󯨅𵿂󠜯󨀿󝰄􅀡򿛥𡿎🏝􅷰𒋘􃃁񞧻𡽍🃳󮈏򐘬𢆐򻏆󈾿򏌭𦱰򫼏𴸠󳋬񂻿􀤒􀿠𿣻𐁯󟯒􈾠𐀂𧹿񰷦􈍏񏗢𧱀󑷿􋇮򡏄𙁬򍻼􂮀򎻻󳄐򡏿𐀎򂀧􈿟𐏿􋅔󏬅􏿟񟔌𨊰󀧶𦵠񯬇􁆰񡜍𤅰𰨀􊅢󐀝􋷿񮿭󩈯򠘀𙀯𠴖񉄀𠼏𻽑񡫎𶂟񽧵󸽯񐬟󰆮󐯡𘁟󋤎𓻀􏼠􏃁򏼐􈼐񟈓𩁠𒗴𠿠񎻶𤉒񰻿󼼰񟏽𗾓򠃼􄿟񀓳󸁽򏈚𗀓𾤁🀡𭰥􎅏󀐄𑉠🸆􈼀񏼀􃂏򠏡𡃾𬣭􇽾񑰈􇿟󾓫󨻑񟤤󰁑񡄬𙳝󀇕􆁐𰸓􊽿򢷴𐻍󏛦􈻒񀫤𺾰𢔐𴶞񀗧󼾃򥀉𬆐𹰎𑿰񬰪񑷮񑤏􇀯󱷶𑭁򯨔􌄿𐋪񛂱𴔬𹄝񾛕􃊱􁜶𶴝񰐀𡷐򟜆𝈭􁫽􏽁򀛷𦀐񰻝󳻯񞌆󿂾􂌴𞹞𾷹􆸀򮤏󧻮󱐕󹷐󠳞𔂟􏓯􇾟󐈌􆽏𭈊𔿠򾄁􄂮򮷹󹈰򰔩񄈐򼣤𞺞򠷘𗺬񳕂󹿿򂏹󳽑󱋫𐼐𠌕󊣐񁄔𢼰𡜯󇿟󾪁񇀾󿔍𛂏𰨚𙳂򲋪󥁀򠤜𧼐񏨀􍉰󠄣􊷏𰏁􋀰񃣡𗹁򏨓􅷾𾤀󓼽򳇽𾿲🧴󶺭񠛦􈂠񁻼𝿐􀴏𭽠򐈘􎂑󀻵𙶿򿬙𠺐󰄕􋏏󝲷􋅽򍬛𖅞􏫼󅀼򏣫􏈾󂠚񂅮񾌇𓽁𠳶󶾠񁳥󪁏󜧺􉽓񯨃𫀭􎋙󨿡􏧺󪻫𰰦􌄐󁘨􈽏󛿨𽆀񀟷𑾰򿫽𒽟񏰀𻼢񡳹𬎮󯍐𥽿򏠖𔾃򃼇𗂮􏍄󩺕𽷳􉊀񢡃𑾟󟠍𢵡񭈢􁽎􍠎򟾟􏷮􅏳񞇹򜽯󍨘񃌤򂸾𪄼񿘒󼼾󀾟𗼑𠨣􈈞򿕈󾷀󿘡󭃝񏷫􅅢񁗯򝄠򎠻񨽰񭿸󫴿𐷛𶾯􋷒𥂯񛫈􈿳񟜂𮿽򰓰𐿒񯷫􊹑󐀊󯇁𱛬𯾳򵰄񀼩󏐢󶋞񰻳􎲝򏻱𬭐񗿵񅀿񰇊𨂑񿾁𢉼𡯌𦸰񰠜𲋽񗸎󪠔񿓮􈅷􌔯𣻱𯿨𑿟񎄞𵼟󞼈𖂁񏼈𔀑񁠆𞽀򢴅󹾞񞓺𭊁򮈠􌅂𾳷𫵌󱨐𤇒🫭𓅜󿏑𗼎򐜁𮃎󯏹𔿿񽰔󜃀񊼇𦩼򾮹𗴣𮬼󿇡񎌗𘂡𰬋󴁾򏧽𺅒🤆𘼿󀟬𜁀􎸀􍾏򮴄𚃁񠯱􂁟𯫬􁁏򞿹𘾾􏸇𓾐󟔈𒀯󮔑𘿰🻹𔁮򏰃􊅠𿬋𔽐򏰆𱼐񡬒𓂎𰳿𔇝򯰂𖎏𭨯𠷿𠷪󲃢󀳲𮄀񟟦񓋏󮿇𔁑󰨇𓀍𔟮𠅝񲬷􋄠🸯􂄄򟇓􁺞𯘠􌃑򲻗󍑱𠿭󸿎򬠌𐇂󾜈󨴝򿣲񗾲𣏌􂸍񱲷񃂾𐛯󥉾𯳳𙽯𿤆􇼿򡟫􉂟󏳺􏆏򐛳􋂯򐰂𲁰𰐅􂽏􃣢𗷏󁗵󝿱񝳮𐻮𯘆􍾰󀘓􊈑񀐓􊽰񍔨􏀠򽷺𢆮󾸁􀉱򡷾𹁁􍐍󳈰򡋥𜉡򡔓􈁟򰣺󲼿񟬆􍀡񐀎𙀱􀄂􅹀󿰎𕀁󏷻𖸎񾿧𗂎򑓴𝽰󐴏󩗺󧿿𘃰󔔁􀆳󭤊𢄁𯀖򺄀񞿹󪅰𻺁򵻈󱷄𣐑򤫲𓈟󭀰򟧿󲢿󔴂􍜄𪵯󲷳񜌍񏬟𡼓􁈤󰇌񯗕􊏥򲤩񜄡񎄳󑮠󀪺󘾰򴱀𪄨򞝊𚆇󾴲𞇱􃟢𗧎򱠄𸵠🣦𷵞󱈆󙶡󝽶𑃀򔓫񇆷𾗇𳉑𽽹󲵕򌻪񡰡𐵳𝅔񰴠󶆑񣿖𳴲𮳼􋦑򻌯𘻒򀡘񇱰𘇧𳷟󮁣񰎄𠃿󥻎򀛿󨁼򎋇𕀑󟰬􍿰􎃪𝽂򝐺󝆐񿐛󻿯󘇲󱳁𴈄󴽢񰾚􃒿񟿻󲱯󮻶󟯌򯋷𙄐󀸍󯾞򰻿𳿐򏜰𝀢򋬧𓻭𢟗𱏯񯴙󳿟򾞧𝃐󟙾𳵏򛰿𳴑񰗱󽾱𱃥𞴦񿓉𓄥󠌖󸷛󾛓􌨏𷽺󷿠󄈛򢑼􎨆󻼀󏴆𓀋򾀸􌄟𰣳󧻎󰌂􋺟󞗵󖿿𳣸𶀟􎔀󱈻󱰕􀸰򰈥󏇡񱸻񀾎񁳵󼈜񑃝𚄏񟰘󰼎󡛦𚺒򩻲𗩕󏧌󭺞󖬕񁺒𿫅𑻣򀠉󼂯󟫽􅽱𿤈󼿡𰘈𝼠󐬀􍺐񏫾􍿁刅󠄠򠟸𓆬󏼘􄿒񡈏􁁰𾫺􎿰񑜌𩃠񭬂𑂍򰔌󵄡🐜􄂀󰓢􈀮󀋕󭆐򀣹󬹾󏴯󀻒𐿮󧺿󠐾𐉡򯜑󵀱񢸀󾿍򏬕𔺿񾋸𧺍򬻺񆋯𓗺􋼾񵜄𭼿𼓦􅒄񢃡𩷎񑋔􇽓򢐀􄸑򑨃󮅱𐘑󵃿󳸉񖄰󟋅𦃑򾜍􈽽񿀑𼂡󀧏􊁐񠀑󹂠񐀀󺻟򰃪􌅯󐬊𕁯󡏺􏾞󐗼𓅁𡀁󰂭򑴐􊽿򜄃󻸠񟸉􅁰𿜔𔁰􃨴𮾟󠟶􊾁򁫶𕉠𤘈𦁠򠫵𞅐􂰃𬃮򏰅􅎿󀐦􍷯􀏴𗁟􁌅𚰝򑔅􏼟󯬐󛽰򞜙􀿞򎳲􂼏􁟸􌁠򽰆𣻯󯰇𨼟󃄗򻋠󿷺𜌠󎡿񨈟󠀆񃶶򭽎󳹰􌫴𞮫􋘋󥑯󏉃𦻤񿄆𓶢󊦺󖉿𐣮􏃯𡈔𓽞𞧫𓋟𾐖󶲁𯰡󠾀􎳪󭿯񱻱𣵰򑃶󻽻𒃶􌼐򯏬򗏗􌼼񑶠񰻴󏼖񂔓󘆑󠉜􈋁򐄢񜳡􏼇𑇄󯃦𓐟󂽙𚻑󮀭𞻑񭋹񟳾󃗐􉾆𡤋񌂟󮴣𘗞󿳬𣱡󠿵𒃀񯿔󷇔񵖭𝱏򂓧𑀥񴨷𮀯􍳱􇇠򽜋󢵮𜃾􋿢󏼄𛵯򐟺􍁲𭼡𓾟󁃙𑫮󟣖􀊠𰔤񎀊򑈝󽄍󾗞𡷯󎮸󗷏󏰃𖄁𼘋󸂏󠴍󾽒󱣻𸸀񒛽󤅜򐘐𡁢󣬂󳺱󰬪󬂀򀼓𝊌󭿳𞹯𱼙󰄀󰠈󶾂򱇄󩿯𑳿𷼁񑈣󮾏񮔀󱰍񎠪𰄎񑇷󾿾򟳞􂅽󏳯𛂿􏏬𡻏󡼌𒄀󯨍🿰򎧳𖇁󑓐𝺯񰔒􉻯񋼸󜁤󇿶𤈐򽷹􃂞𯘑􎸇󲗴𭺞𐅂𠵑🬾񠎡񼏷󚈥򐴠񨹭󟓄񏄱񍻽𑀯򎳶􍽿󮿻󾿠񀐏𲀀񰃲𘀱󰀏󼾞񝯹𩅯򠼁󰺟󠄔񛀯񏇩𔃠󀜌𣁀𱀐󼼰񁘎󥀝󐋹𝿱򮳻𜁺򠷻𨺭񎸘󯿏񑋪𔾑􉼁𞹠󮀉􎼏򐐆􋾀񰌒𐊀𜫾󱳐󐏼􌊯󯟝󮺟񲴄𓋡󑼋𕈀䧦􊅏񂐇𙆠񎣴􌃁𠤭𓴱󐿴􃻏􍓡𥁁񰘃𛿾𑧹􊉯𠯷􉾎􎘏󙆿󮀜󷽁򡛱􋀰󞰀􎁞񡃹󃀀𿳾􇻲񿇾􅿏򿐑𐁐񠇨𓅁𰌃󲈡򀬃𗫠򯀊􋂾𰿱􈷰򰨏񎌀𲓵􆀐򀻘􈀀񡛺󽁑󾿦󳀒󠷹𭕀񲴀󺀮񽤫󮼡򡰄𔁠𰨊􄃠🿫𠿠񏯿🽱񍴉𘼯𠛻􉄠𱘄􌁞🣷􍼀򎴂󼂏󒤊𝀡򍳟𒾐򯅃􋺣𣿳𚄟񲨂񱭷􏻠𗶑񱒝򮫠𠠕򏎏󔬖񆃿󢃧񀼋񜨠򥸒򀤄􃃟򐨝􃆠󯤝􈼑𰶿𣂱󌘇𔴠򁴈􎁐󑓭􇨜򝠷􄂿􏘏𨈟񌸗񀎒񂫲󩾏󺠁􀾐𡌜󾈥򞻿󶿠򐰃񴺲񁗊񩼡򀛥􆙐򅋧𕾏󒷡𛲮񔞿󳂌򲛯򏾯󷸁􏶢񀉏򯄍򡿤񆽝򟐭𑿾򬧪񄕰󯆥󻐟𞯝񿔒􁔂𦸎􀏽𠳰􌺵󕮿󠸆𰾠󁫜初󠜎𪶁򒗷𚄜󎺧󵽿򎴍𕀡񢛶󀁡𭻬󿼿򐏣􆁝񼿑􌄀🐞􌷱𯬉𞁀򿏺𥉏򢿍𯅝񬬃𕂑񐴅񎅰򌷓𔾎񂼍󼽮򿄡󿁯󎳪𠿮􁫸􏽿񰓯󰄐􏤂𥁑𿀜𒻠񲣺𪁿󞌋􍿰򎃽􆽏󱔂􆂐򼿻􄃐񿋺𑾞񐀂􇂿񰋨󾹠񏘁􁂀񠬑􃽯񝸘𜽟𯳷𵧃򾄡񓎼􀤢񔂡򱸇𯺯򯃮񨐞򀃛􆼳򣃕𓀲𳘓󪦽󜰣񹁮񖂁򠀞𡋼􀻀򏛰􏀿񏬦𠂠񯇽􎿮󱣾􉿐񀗸𔃠󐋽􎷿򯸅𭂠򮰅󮀎􏨅𕺠𠜥𡆒𠠑􎃡𰤀𘃯􍟺􄈎򀟪𙽏򐴐򫿯򝫚󳽠񋃜𗊐񡐑􇫟󡃼𴰡򰧈󢃏򏏔𔾎񏰛𘺀𱆝󹄽񍤓𕷬󱣡􉩎񯇾񁀁󞓢𡀌򒠨􁆏򿟳𤾰񀴈𠄂򠿩𩂟󟸊𓺮􀟿𣾐񏫶󭿮񐌜􈹍󟰄􉻒򞠑󵺯𯯰𕻠񝤂𘻰􏜅󹼟󞴅𝾿𐧬𩾏򿤍􆽰򠄁󻁏򏜔􈷟󯬙𫻀񐗒󪻠𞤙󾂐򎳜𫂟򾼭𛾯򀄌􀀒񞓬𡾰򀸈􃻑񯟻󾾏򁠿𰃏򞤒𡽆􀔁𥁎󰬛𐃏􏰂𑆽򁌜𔿿򯯻𭼰򰄃𝀟󎌔􋁿􂋳􂹎򎛲𢀰󿸒􁉑񀋽󴼃󿳳𕁳񿈙𢊍񐟶𐈯󧾿񖂭󀋯􁼬󞧆𑿫񁼱񂅂񧘂󕋎򴸔󦼠􉌎𷷿󽰃􃀲󝓻𰽰󾷶𥉭𢋫𝸐񯧕􊅐󏤏󳃻񐟔󭳣𐴗𥿒񁌄􅀀");
static const Tensor<48,24> guard_r1(U"𐰸򋸤񸆫󵻋񙏪󞚈񎉡􂜾񻒩𫸧𕸳󿞇򗏠󑺟񎘺򊘾𢳈񳺤򊻻󩳳򚯓򿓾񍓐򭔼򄑹󻭑򔣃󨞜󽯮󳮭󎯨𰚿񲉄񛸄𷶃󵍤񓯚󢦆񎕖򔈻􅩩񃬇򞎳󂨑𨎾򟂊񋈌󱼻󼦨򓬲󺏃󋺷񭎱񫑪񋗵򥤻􀈣񳭈񯑓󋱘𿎿򙁌񋶫񄀻󱾅񃬗񍡣󊖤󙎷򫪨񋟤򃜻򡹓򃭉𧜃󏒣򈎳𒌚񌼢𑮧󲸐􃛶𶼝􁐃𪅽𢼒􊇑񟬆𒛞𕋺󹻮򐫍󳺾򀔅𫜒򼻦􅵋򱠏󏀍󐄊􊴲򞿥􇋛􏏊𗢱򑫙𙻰򍘟󴀛􎷄𖉐񾃬󻄏񁄎􍬰񞋏􏋀򑃚𶺰򿲽𬇀򀄲󤻁𒐻󵽡𛤏񥉟󝶢󛆏򮝩𣍋񒧈𔼠􀤡􇬇􇾹򟠐򷱶󦺑򼷫𛙊򷼷𰶇􈦂􅈠񌟯񭆀􀸓󕑂򬼆񘳑񰰷󘻾򯸏􇵿񑎫􇌾󂌰􇀅񲜆󱾾򎷥􁁱󁯼𗿑񚓮𫲻󳳀󼌓𣛽􇷏󡏣𨌍򰘐𯔄񭼭􌂠󌸖𝾡󡵄🅱󀤋󞼀𮰣􇮝񽬔󻃁򲻐𔗌􁘏𻧎􏄴𤥞񞤎򕼯񮏪󞇟𔄙򷆌񟠐򾼳󅧨􋰴󔗝󺿯򱠸􃓟𝟴񥻰򽿑󧺏󏴒󝠐򱀝𔇯󾬪󵿾񡋅􀽟񃺷􏸠𠐊񵼍󱡛􅽜𓯸𙻱񡌙𺇏򐳾󻷐񭢮𔍮񛓵𶺑򍺖󷺯󟫵􁺒󽯩𬅔󩣗􆃽񲳑𓽾򳼉𐹲򂃫𳿂𭀌󲨭𿣽󮬎𢛿􍄾򀷼𪽰󏈇򼎠󞷸񙼐􁈋𯀁𱇌𪾰񌟤𓼟𳱅󛰟򿍦󰺾񯖳񑹣𑯼𥕝󏤌𘽯󔐦𩶱񐫪𵺑󱬋􅇞󳫽𴀻󠣿𝀯񌋢񑰒򮜉󏾳󾼍򏴮񃠙󫄮򟗸𬆯򂒠𶊒󟕼𦿻𼰺𬺍򝞫񃀐񿬢𭯊𓗘􉁞󣠈󁻑𱈜󼉮󞜟𔅁𱳩񎿎򤤕􀯏👈󄾒🐅󀵂񻜰𓄁򬻹𗵍򲱠𵆠񞏹󸴠񴌰󫻬𐰖􉸄􋓲󺃪򛷿񀸧􍧅􋽮􂓹󣺰񀘣𿨱𞰋􇯜򏭠𣵁񂃽𪁫𮫩𒶰򯗫󮸱񂃹􏃠򓫽􌋁򯻒𦸒󭜧𢿁𴳞𱹶𖺙󑠑􌛳󴠑𗽿򮠐򘅹򏟾񉚾􂃭􂢡𜃑􏐇𪌿󾨓𵦮󍟬𗔣󐜦󱱝󒨂􍲏󍴺󶁲򦠢𶅏񮐀𲂮򟧕𖆝🍋󷲎򁐡񊰀󟴏󲂞󠤋𒽑򾪈󹂃󻗲󤌬񾉉񆆡󋠀𝃐󨄃񅑏򑗖𖁼񽝤󷭁񤉏𠀗􁟹𠅀񚹖𰆝𰏨񢹐򝏼𹑿񏁫𨅳񼣨󢌜񱰺𴇒򒬀񨍏񙛤񌸐򲣹𒼠􀧶􋃂𞲤𐱡򡌞󽁊󟣮󑋔󯀽􍿏򱬣󨲼𮧈񃎏󇴠􄠔𽆅󔥟󨴓󆵽񰌡󾽝󏛻𡽯󐧢󏽏񡜀𜄜𒗳𖄝񑃦󄾡􂏢􊼀󣀞𮼁򐃘󟽜񐏭􅺎𠌬𘿍򜈒񯫣𑇳󯼳򒙁󻁮󑨻򄷎񠔭𯬹𱨌􏃜󟅃𮄿񙹵򴆑񑛶𕔍񒈋􋸠򁇞󁉱񾸥𤹟򮨹𓃑󛼂𜃷􋏄􊑀𸇷󸼥󽄴򏛞񕃡󵾕򬙿򏏒򫉎𕢬򦃔򻊆󆈳𘒀񠼧񘲨󳷶􈿫򲸀󎭐򰼄𝒕򡤐𦄯񯛰󵿱񡬀");
static const Tensor<280,80> guard_v0(U"󦧔󋾖􅏋󿓲𷯦򨘒񏒼𸤿𿳒񣿱𽲋􌸌񑯲􃓎񎎢󳤿𾴑򃻋򉗓􏯋򟏡񘷨񎼛򲈿򗞚񓹭𠤳􅛏򌯽󥁎󏁓𶔿𽚓񣴤𓮃󬔖󅏦𞔻󋟸󡄽񷾠󣸰𣠓򳀚񥯼򾰹󏤺󧚾󢀄󣵔򙁣􈷲􀏚𳾒񎞑󯔿򰷎𻷪򷣛􃆉󱏦񶷾󍛃󡔿󊟲𣾝𐔓􈦡񊯱񞔤󎔧񿘾񭋆𛽕󻏃󲰘񈏤񒂄󎿹󓺿󿮽󫸴𾐋󶐨􁏯񈮶󏘐򬲾򎋝𛺉􈘻􂢢񮯰􇠂󍘌򍤽󭱔򓿔񛁻􁘯񲯕򟈚񎌽󽄾񯢳󻿴򳶃󸚔򧏫󯆑󎌯𤬿𖚊𳸪󪻣󮉓򎯵񢎡񎊛󴬽򰂙𓻦񮡋􏄉򼯤񤚈󍌪򰌿󪅦񣳪񶗣󘖼󾎴󶸄񌗒񘘼𶀎񓯸񹦣󐎼񁏉󋇼񋖍󆈼򪜜𓳳󑙃󐜲𼏋򼎛񌚗􅤼񪟴򓳵񄝓󘤐񦏂񴈹񌜝󳨼𥌑󃲭񺑃󗙋𪏉򃤣񌲾񎜻򨿻񣯹񰎳󛏞𭏂򁅧񌺆񃼼򀟂􃰯𪈣󐹖𪏉󄊆񌒅󛐼𒊊󣬚򽆣󘰋񶏎󓒯񋏿𾀼򝅁󓱮􊢃󔥒񕏎󠅂񌬬𕄼𯉳򃲧񮓣󛾼󡎵򈿩񋋺񹐼𶽶򓱺𙉳󕶸򩏏𰖝񌚍𸔼𬇈𣱠𫕓󝮩𨏂񞈃񌪤񙌼񌯱󓰮󭁳󟶫򔏆򏈢񌊥󇔼򬴨򃱸򉎣󘬢񁏃𭞯񋨥򶘼򳉁𓲱񈄃󗰊񾏆𻉜񌡽񌴻񎍑􃱮񡢓󖵄򕏏񃴰񍼬𲤼󯁱񑷹󿿰񮌀𙾟󾻨󿺁񠿿𒀞𰷿󊉟󎷾񅾐󁀄𑅭󞧼刜󰓬󻿱󏀅𚸰񯟵𙽿󐬇󴻰򿣾𕸿򱧾𑼟񐜪𙼰󟗷𗋂򲔄󱽱𑴅𗇐򯴊󨿞񟰃𺺀𯫄􇿰􎼆🁟󡄍􏷠󰏻𧅿񂄆􅿃񽼌􃿁񏠀🃏󰔉𵄑𱧞󧂠🬀𑂯𠋳𥂁󠐝􋵭򞌅􏼐󞫽􌄁񐄄𙽀𿋾𐇡󞼇𙀽􏄕󸼠󀓿𗺀𞴃𢀑𰜋𣁠󀤂􉈿񠃽􄼟񮣼􌀰𮘎𜀎򰘔𒾿򑰴􏽭򏷆𗀾񿣿𩽿񟤍􉀑񱯼🂏󱄄𑄀񿣾𡿀򯬌󬀯􏗻􈺐󿫽𒀟񏰇𠁠򯏰􇆰򰧻𑾀🤀􆀿񏛷𑁐򎸂𑿠򀌕􆃟񰐂󾂏󯤔𧿀񐄟􍀐𿬄𔼯󐌙􎂰񀤐𙄀򟨆􋅑򁈐􇾮򮈇𦄐񿧶𣿰𡳾𚿰󾬑𓾲򰜈󱼎󰠈􄇠򀌍𷃮򾤇􍾀🼀𜁁𿐄𔁡򟴙􏿒𯳫𗽠񁜊𤄏󡌓􆺏򰀏􈽏󯷹󧾐𿗺􎅀񯰌𫻒񀔁𕆿򠐊𔇰򯻿𝀯򎰏􂺰򟘄􇅑𮼃󻂿񰀔𡄯񟏻𰃯򰜀􏻀򀗶𐾠󀈂󮄟򰀠𕿑𰷾􁀏𿿲𑁀򏜃􆽰􀃳𪂏񀠃𕃟򀸐􎁡𾏼󹁏󐔃𒁐򑧰􎂐󯈝𑁠𰗴𝿾򾏿󹄑򮠃􋀰񀘁𓾰􀣰𒀯󟴖𻀰򿸏􊾰󿋼󺁏񽫶𥺢𯳴𦾏򞬆𔇿󐤆𕃢񰋺𒁯򏠇𕃀𞴄𕁠򟴧𖂏󰇫􎃱🏵󜂠􀃴𔿞򏓸󵴰񰓭𢼿񏯿󣾁񑄈𠾯򐓵𞉮񎫴􋿟󰌂􎽓🬍􇼟򐘁𡅯񠄍𖿠򟬋󾺐񑜄𘂯󝷪􊀰񯣾󽼭򰔇􍀎񏗴𑿰󐴒𷄡􎬁𐂑𐃹𞺯򠓬􉀿񯬃󲷿􀸀􄿿򐨊􀽏󟋼􇁐񟳳􀹌􏿽𖷐񯸓𣿀󀀕􂻎򱔇􍼽󟰅𨿰񠇴󺅐󐋴􎃐󰇲󹼯󀳱𐿯񏛰𜁠󀌗􌺾󿧸𖼀𱟵𔁐𰀍𝻱𾛼􃄟󑣺𑃰󏗻𑄠񯏿􅺿󯓷􊃀񿣻􊁐񐘃𕄠󐧺􉁠􏿶𐁎􏀈󸽀񟯹𞽾󯓴𣄠򏏳𤼎󠯽𦆀񀫿􉂰𑃹󽁀򰔏𘹏􀴊𜃐񯴇󲀰򟛹󹻠񠟹𐁏󠃺􍁡𰗽􏀑𠀊𘁁򞳾𔀮󿠃𘾿񞫶𖽠𑳳󱾯𰋺𢀰򠔅𥁀󀨆𗼐󐟽󸂟񯐉𛹰񎰁𒼀񏣹🀠𿿻𛁟󂘊􃿏󯼁𒻰󏴘􈀃񁸍􋾡򲐘𞋑𐨍󴵞􏄑𻿑󰯞􀆿񎸨𯂰󱌙𮴀񀰁𵅿󁬎𗿃򠰊𛉱񎠊𗿟񰈊񈄁񠴋󣀟򎴨𰇯🴑𮀏􏻚𖿯򏛹󷂁𐗱􋁿񟿼􊽁񀛬􌿯򮀀𞂏󯰁𣾟񯳷𨄏󿟷􆾠𰋺𚂀񟜅􎁟񐣵𘂐𰐀𘀠򯘍𛻐𠛿􌁠𠼍􎀿󯿪🀎🼍􇀀𐀀𓂯󁀍𑿠𰘃𪿠󿻻𛅞򯬑𛂟󠄁𠻠𮓻𗁠𰌍􎽱򎴂􏇀񀃹𚿿񀴆𚄰򟴃􎁟󮈇𝁯񐌙𐁯󠃪􈂟󾻽󰁀򰟵𓽍􏔍𐽁📮𗽎󰀇􆄯񀣰𡂰𰇽𼇯𮀂􀼐򐗩󶂠𰌑𠷿򟤄𙁟򿈅𠂐󟰎𓼯􂓵𕁯񰄉𗽰󏷱􅻰񯨆􏽿񀈅𓾱񐷶􍽟򯌄􀂯󏜕󦀎񐐆􄀰𐐇𔼠󑌈􉁯񏻼𚿏񯿸􋂿򯨂􎾟񎼄𘼿򯰌􎾰򀷿𙀠񱔃𜼟񏷦􉼀򠐒𐼯󰈀𓁿🬗􌂯񟀈𒽠񟸎𖀿󀋺􏂠񠇿𠀰𰜇𕀯򿼉󿾯񯜄𐾀񏫼􈼮􎿿𛁐񰬍𕂏􏼆𙽟󀰊𚽯󰏴𓀯򏈀󳀮򱬁𐽾񯬍󺼯􏧺𑼟󟜇󳄰􀨅𘁞񯸄𬅿🟽􇾞󾿻􏽰򐿺􌀏򠛽𘁐🸉􁆯􀸀􆼰򐀀𔃟󾣰􉿐󠇵򑲎󢼬󸨼𞟷𕴛􍼛񳊱𻘦𞵔񅐔󴺛󞛥􊁒󱘔󖋯񴌪󱅁󟔖򾃨𡘈񓳐񋻭󳰹񍷰󽠠󰳼񦶝򤭉𑪮񧼀񂷟𾨀󾀮𰿺􂽾𯟯􍿠򿣬󾀟󾏰􆄞򏜆􄀍󐐊𖼎󏬀󷃠𐯹􈀯񏰊𕀮󏇺𒁯󿷵󼀝򮜄󴷰򝴍𒵡񯳸􆾠򀛹􊼿󟳶𐁏𾷰𖂮򀸁􊼯򀓳􅾐񟟶𓿯𿌐𖽟󱈋􆹞􏃶􏾏򰃹􈿏􏣭𛿎󠧴􇁏򏰀􉆰󿫷􎾾􀜕𒽯󯣰􏃑񯋯󮃏󐋼󿀡𑸂𑿟񑣿𚀿􏛻𛅁𠀂𛾿󰓦𜿠򀣿𜿱𐘉𜿿󐼁𓁎񰤂􈾿򮿾𜻠򠟺𚾿󎸇𛽰񿣼􎿏󯼈􌿀񰛮𒀀󰔆🸭򯀊񁃿񭀊􈼰𠣩񵈣𱋷󹈣񟓸񈻝󰿵󵂑񎻼󡶰񏧿􈾲򏬣􇼎򱷻󳄯󠛷􇼀󟏦𐀿򌴣񅀞󾨞􁾠񏸦󺿽򿛮𮿠񿰀􋂏􏯿􏃟򀀄􈼏񿫾𩿏󏛭􋄮󯘏𔿐𐈁𰼠򡯼𛂯󏨍􇿰󾧹𠾯􀈂𗿐񯋸𢄐񟋶􅽟򯘃𙀯򿳲􂽿󠟿𓽿󱘓𷼐򀤏𐅲񐀐𕿟򾠛𓁀򱤁𡽏􎔊𜂂󀼏󫻑𞷸𢇰񠰌𞂀񟧼𜃰󟰏􈽯󿟽🸐󏧽􈄐𿈓𦽟𑀹𐿯򠏸󷁎񠧾􄼿򠗰􇽍𞋾󾂿򎜆𓿟󏐗􅀠򠓢𛺭󀛻𹊿񲘁󵄎򿻹􅾿𱀌𘹿󀳴𒁍𾄆􅻠􏸇󾴿󂯵􅾿򠯵𔽠𯳼􈀎󿣸𛁟🫵􋾏򯄍𒄐򰛷􄾿􁘀𲾰򀛳􏾐𯛻󶃟󀻽􄽯񿫹󽁯𐟺􏻀𠏴􌁾򰋽􂾯󟳻𙿐𰏵􃾐򀏵􈂀񰈦𝁱񑌀􆀀񑜒𓆡󡠅􌾀𠿿𫀞󯏧􍃿򏸒𙃀𐠇𧷁𰳼𠂯񰐂🁡򞿱􉃀򿬆𖀰󟸇𔆟󏬂􆁐󿄃𞂐񿿺􏂐𐛣􃺰󠔁􈅠򟣯􏂯𿯿𝀁𐯱􈿀𾻤𙀿񐈆𖁿󏼈􈀀򡻸􇿿󐻼󿀠𐠂𑿯󐛷􄿿񐋺𠾠𯟿𙀠򀜂􏿠񰷧𑀏🳦􍽀𠴇𕿟򰰈􎂠򑄆𞿞򰄈𞿐򿇭𚀿񿰋𛁿򏴓𮹐󁜇𕁟󠈆𑽐𐷺􁅀򿗿𓀎󯟻𞀀򀴗􎿀𠜒𗀠𑋾𖀟񠃻🁁񏫾𡾯𐀐𑽎󿰁󶺾󿜎􅽎󐌈󲂀🸂􎀯񟧺𘀏񱈁􏂟񏘅𕀏򱣲𙽮󰐊𒅁񮨀􊃟񟘆󷾐󠯾𘃰󎟘􉽐򐓷􌄱򐓳󹁀򐻨𑁾𞯿󴶿񿛯􂻟󿧲󲄒🳫𡁏񐷵𬉏𰏽􉀟򰳷󻃱𯈒𒵯󰰊𡀠󁌍􉂑񯳴􀼿񡷷𕽿𝟤𚾑򯴃􅿏󿰂𖾐𰧽􌿎򿯽􆁮󟘁􄾏򰼖𡁐𐋹𖁟򞳺𢃿􀴃􂾟􏈅󾀏𰌁𗾿򀫷􎿞𐛹𡃐񀘊𚾀𐫸􎿯􀌃􀿀򟯼𡼱񟛶𕂀񐻷􋄀񐓷􇽿񏓴􂂑񠯶𯁏󟣿𔀏󏴄𑹯񱇷𗿰񰌏𐿱𿘄𓂰𠀄􋽑𱇺𩿠񀈄􄀏񠈁􆂀𿫹𘀟񠄅𕋑𰓶󪂞𠯺𕾾򏯭􊀞񁏽𙾎𠺻󛀰򰟨𜽜􏏸𱾏򟨁󫿯𰃮󲻁􏷷󽶐񠃲𕿞󰈈𨋿󐻵𐻀񡋸󨁀򿏅𓄱򿜚𑾐𿣽𕃰򟼖􋿐󀣩𡼟򰔐𤅯򡔃􅾯󀄜𐼿򯌇󬹐𠈃􏁐񞜏𛸐򏻱􎅟󠏵􄂀򎨀𓻏󟌌􆻀󎘏󩄀𿌕􈾟򠇽󹼀𐤌𩽰򐔆𗅏󿸖𩀰򾸊𖁀󀐁𦂝󿄀𜁑񀴍𯷟򀠋𤃀𐔄󿀀𮴂𘿠򟔅𐽞񿗻𤿐󠔓􅀏𒼌𧁟񑰵𚽾񐇟􍺿󟸕𖾯򏰐𓁠򠰝𐀟񏈉􃀀񐐉🅮򏨈𗃁򐐌𝽠򿘋𕁿󏣾􌁮񑃾𜁀侮􉸿𞧼􉂿򐓿􎂏򯔄𔂟󰜇𚽟񀛷𹾮򎓱􎁀򮷹𑽐󠫦𒼰򐫷𐂐򀤏󯽰򐄋􅿐󞼀󿁀🻴􇄯򿜄𘺟󟔀􋄿𱛿𓿁󁛵𞁟􏘒𖾿򾴏𔃰򀈂􏁯󿛽𔽰򟯺􎂟􏳾􏾰𐐁𑀀򐟹􁂐𰗿𗀯󟼁􍾟󯿷􈀯򀀀􎀏􀈈𐿐𠐁𒀯󯰄􏀏󿴂􍾿󟧾􏾀񀈀𒽠𰓾𚿯󏼂󺂠񯣷󾿰󠇽𑾿𿋱𠼀𯯿𖾯󰐃𝀢򠠇𗿐򏧱􃆿񂟸􇁀󰤀𤿿􁠇􍿀񀘈𑂑񲿺􇽏􏰅𖁐𱤇􈽐򿟮𔃰🧾􋿰򀨃􋀟󀐍𐀐񀗿𚀞􏰃𙀟󯗹􈿿򰋻𜀿󠔄􂀐񐜅𘀀🷿􇿟󀯹𓾰񏸂𔀀𿐄􇁟􏼁􈃿􏿹𒀠𐈇𑀯󐐀𭺏󞔊𙃏􀸎𡿱񡈉𞆐󱤃𙂯򏔟𗃀񐻲󭅯򠏾𘸱򍘐󵽏󯯾􉽏􏔁𘿀򐬔𨁁󐳼󿅟񏳵𯅁򟜄𯾱𠜎𘅟󐜁􇃟󟸁𒁀󿷻𕀏󀀅􈁯󠋾𡁠🰀𔂞􏳾𔾰񠤄𥂏󿈅𙁠򐫷𒀀񠰂𑽏􏨄􌀰𰄀􈂐𠜀𘾏񰇿🁰𰇿𓀿󿻻􅺰􀌌􇂰񾤅􋼟򟷷𸼢𰨁􁿿񿤕󿽎󿄃􁃁󏯲𒿮𞧻𓽑񟜃󱄎󾨆𖼏󿣾􎿿񀏱󠼁񐼑𙼿𡌅􆼐򱐭𛿯𯫼𔃟󰣶󽀀󁗵􎀠󠗹􄿟󠯶􌾯󟰁𒽡󀛿􆁯𠋽􇾰񠯾𔿀񁄐𛀡𾬁􇂐񟼅𕃡🰁𛁯󠬌𖼰𿃭𚽐񿗾􁃀󀇱𔀾󟔌𖿟񀐃𓁏򀐄𗁰񾨍􀂀򏈈𥀯𯫹􃁏🤃𩿿򒏸𐂿󯗾󼀿񯧼􊿀򠣳􋻐񑀂𛿀񯠀􌿠񠇴􄾿󠰘􋀟򐈆𒀿򟴃𗿠򟏾𐀯󠏾𓀰򠛽􇀿󰄀􇿟󿻾􇾰󀋽𐂯󐠃􍿐刉􍿯򟣿𒀐𠀆􏿀󠃿𑽯󠄀𗀠񰈄􌿐񀌁􇾰񐃼󳁁򏧿􅂯򐈁􊾟󿀎􊿯򰰀􋀿򏘃𛁟񐃿𞾮􀌂𐁮􏰃􆼐񟷸𑂐񱇳𑼟򠀇􉄐񞼇􉁟񰏵􌽀񀫰􆽰򏴅􆁏󰇿𠼡񠨁󦂐󿀈𐂏󐷼󽿾񠗶􎾿􎳝󷂰󯴘􈾟񯷺􃽐򞷱𬽠񀴅𑾐񿘇􅄟򏣽􋂐󱰄𪅠򞳷󺄐򭷼󲾐򞳪􆼱򏿸𓻯󾜃􂁐񟘂𐿀񀌆􉿰񀛻󹀀򿰋􏿀󿼑􋀐򀧽󷂟򯛼𚻯󯯺􏿟񑀁𛁿򠃽􏾁𑨁𙿀󞳭􊀠🇹𘿀񟠃󽿀𠓶􂼟򐬗𧽀񿜋𓿰񐼂𱁠򟸊􈃯􀴘𓻯򟰃􃃠񠔄􎿀񮨎𙼀󰤁𡂠񱸇􌃀􏏻􏾎􁴄􋼰򏬅𓃐󏼕𙿏󰰭𚾎򿳻􃃾󒓄󤅎񻧲􅴟𭿂􆹠󓼡𜇾􀘄򑻣򟀡󻹚񏗢🆽򑣨󡾮󀧣𘷃񁀔󹁟𑓫􏅃򞐊󁻀󀴉𑱭󠠊󢉾򿢲𢽯􎤃𙄠𠟾🿰񐣶􎿐🧹𒀯񿠁􆾟񏸆𓀐񟻻􊀐򀀀󾀀𰫿􌿟󀃼𒿰𿰃􍿯􀏿𓁀򀇿𑿀🻹􌂏󐇾􇿠𯯱􊿐񠀌󷷡􁓓󘁢򽆃𣈞𜗱񤉃򞾟󢺶󑳄􅰴񎷥𡽣񢇯󗈝󫛩𮶳񕈣󕅡򉩂􏯱𐟼􇼫󿨅󻬴񞧫𫀼򴼥􏴮𡇲񠼱񞠃􎼑􋃪𗁒󮗚􇴌򾷞􈸒򞇙󐃎򢍗􁼿󁋊󼻒򰇖󺍌񡀈󸸂򝏓􄋎󂘖𹹽򐰏𓿰𾿭􉿿񟔑𤽎򢣛󻼡򎄫󬺟󯓦🿏񯤀𔁏򐏿𘾱񐯿􆁟󏛼𔾏򞸊􂻡򟻺􊁀񰄀􄁏񮜊􋀟򟣬􉾟󞟾􍽯􀜃𗿠󑇾𚁐񟣾𑁠󟯻𠼰񏼕􅄀𐯻𔽑𰐃􁻱񟼁󱿏򮿤𤀰񠳪􍈏􁠁𚺍􏜝􆀡񏬀󩵱𞏵𑀱񑼛𛽰򞘏𐇿򿃥󨂐񏋱􄾐刃𑽎􎜉󶿰񰀘𛹯󮛹󴾒󤀸𑼢򢈭𤄠񱔤𦄭󮘹𦷠𲇣𯋎𞏪􂌃󒐡񁸱񣰡𭄁􀌉󪀾񟄝𧁱󭰙􄰡񀓮󸃱򒧪􊄾񡼓𣄮򲄤𷽏񁌓󴂞򾫥􅾐񮧤􎼟󞫯􎼱󀻧𐄯􀤝􆻐򱃾𐽯񯷮󸊭񿷵󴀟𠛦𛃐󡀋𔼏񠳿𗄾󱐁𑻰􎌍𒻀񰼅𔿐𮻾𛾏󎳻󴷯牐󾷮򰻞𕁮򠄛𛄯򍄃󽁣𾰇񑿾󾋛󿁡򐴌󺿰񓼓󯀯󿘋􈇐򾗼𔾟򠃷􌲋񏣸𮺑򮄃􃻠􎬈𒲾󑼰𗷽򐛿󴿠򠓮󸀰𾿞􅺭􎟲𗻑򎛦󩃏𱠖􂹠􁣭𥹠񠏫󿍍򝻱󽿏򿓽􎃰򡬓𕻿񰯳𗃮񐨈􉽠󞼏𜽀򱧵􊿱🗩􉽯󿇽󾾏񱃽􋾟򠣷􊂮󟣽􎾞󞳼𡻁򟐂𤀠浸􋽱🟹􈂐󢃵𗀀󀠍𙼰񎣼􎂏򀣵󽾟񡇺🻰󁘁𚾯􀤁󶼏񀼅𨽿򯬈𗽰𿬃𘿰🬃𓁿󀧽𕿠񐄀􆿀񟠋􉀠𰓺𔀟􏯿𑀀񀘃𒀰򯜈􉿀𱛼𑿏􀟿𓾐􏤄𚂯󰓹𚃿󠃵􊂰񠃿𗀿򠗲𣽑𿼀𝁰󏔈𑀿󐯿􏽟򀿿􉀠񡜄󣽟򿼊𦽠񠘊􅿠𞨄𧃀񀐊𘺯񐀅𕄀𐄁􇾀򟀄􊽐𰄉􋿟񞤃𦂿􏴉𒀯􀀅􍻠񏓹􍀂🷶􉀯󯋯􇶰󏫳𨾏񟛷𜾀򏸣𘿡𯗾𛽀󁗱𛿱񿸌􆿁񿘍􄅏𡄀􁀰򂿻𲽱𠼉𑿞􀤌󸾐󠘃𕼯󿐅󻿏񿔅𛿯򀰄𘿯񯐂𒀠𯀇𛿐񎳷󻂐􀏶􏽿󐏹𪀀򢈂􋿯򠌂󷿠񟣾􈸰񠔆􎻰򰤃𙿐򐋻𓀯򁃺􆽯􀻹𖁏񀗻􉁯񀯩􌆠𱧻𗀡𑇵􂸲𑧹􌀽󏛹󻾡𑤨􌀾񿏰􅾏𯫶󽹿񿋲𴾂󎧸􀉟󱈈􎆀󢤆􄆮󰤉󹾀񯗶􈆁𭗤󴃿󀋹󜀽󌇑󔈎𞷖􃦪򽏡󯭵򒗓󧁻򯥢򯁟񵸂𥽮𾛌𑞻񂇯󍻿񾋅񀾊񷰅𚂌󓨀􂐢𠳸𐉰񞬤𵭯񕧊𑈴𯓕􂾿򮞴󽁟򐄃􂿏򟸅􏿯󯴈🿐񠸆𞀿􀛼􁀮󿿶𒂐𐔅𘀰񁐀􃁀񀃿􋿠𰼅􊀀񿳻􏀟🰃􅀰򐌇𘀟򠛿𞾟򀷫𑀿󟷱򦀺􀫻񚀈𣴇񝽳󣠖􎒟񢔠󄆏󍠹􊁅񴮩󤶬򰫛󥎜򲉓򲴉􎢁𺋢񣖣󟦴񠰪񖾌򴁗򣂫󫇟󯆗􈢽񬮢𜿝󥕼񒶹𬂠񲔁􇃯򁨎𙉢񡈏𕺿񲀉𹾠󍚪𠃠񯄴𝁮򠘑𧹢򟿶𛄰񂰙𛻃󀀃󳅁󏫵𢀑򢐕󼂑𮫨󴿐򜀜𲃰𰻣𲈯򐴊𔿯󠈉􀾠🗼􇿏󎬅𖽯򞤈􏾮񯻷􍽰󏓽􈂐򀇾󨃠򂇹𗄐򀴃𖾮􏰃􌁯򿳻􊁐򯣶𐹰񐈎𕿿񞷼􊽿󀷴𑿀𯬄􌽑񮟻󢸀󏫱󦽭􍋡𯻐𯃡󵄂򁤚􌳾𞤂𚄢󯇿󦼎񀧝𕁒򰀗􅹿񿬗𓅯𿟑󟀯𰫧𵯡񰌫𲹾򣘓󷂿򠷷𡹯󝠔𬇟򾏩𞂭𱸇󼺛񮳭󁶝񟨒𗀭󍤙󾄒񂏧𐴺󍳪𱁠󕇰󣀎񞛳𢺑𢃦􄾞󱇬􈀲󓀅𷊽󰀋􂾰󭃷􀆑񜒚󥂠󯬡􌾀𰟿𔿟򯼁𐾯򟳷𔽀򐛾𐂀刅􅃏󯼇𙃀򀋻𙾟򐛾􌀠񠫼𜂀򠨉􎿰𐘂􍽀񠇼􌀀񰈅􍾠𡔈𜀟󐔉𝀯򯳷𣄁𯿴􌁰𿜃􌿱󐧮󳻏􀬄🃯𾿷󴿀𐬝􊺾󠏵􆽰񡣺𔂏򠛻񉽱񒇷􂉏󀤁𔆑󰨂􍄯🯶􀂀󭓻𗃠󿄄󺃠𰏭󼾞󝬇𖼏󞤍󳼟􎳰𝀏򾼋𞇡󐰷𐼮񏈙𐻀񾻽􏁞󞫶𛃱񎔊𘼯𰫹𑊎򟟵󺁟򍗱𢸯􏜐𧼞􏜑󽽏񁈍𒸯񎛱󵁰𱌣𥻯􂠕𒈑񱈲􍄞򾐊𨻐󀣡𼅭񞬀𢂑􀸛𖸱򀌋񄃟򰈀􆂽󠏱􂁡񎄀􈼝𠬁񋻰򠈋󷄡𮔌𰿏򁔬􉿿󠧲󴂐񲄄􍼏󠫷𚆞􏬅刟򮰇𡻿󿗫󯀐񿫱𝁀񱌄𫿏􁄀𗄟򑈀􁀱𭐌􇼁𯇷𑼭􏄐􌹡񠋶󵀏򲃿𗼞򐠄𝀐􏷿𱗧􁐉􃊧򸄥󙄠񾓢󸺃򡿷򆀛򄦳󝌏󬵁񓉄􁨺񣫒󜷜񽋥񃐚􀅋􁩿𯊐򛨘󪉇􃎮󰍀򄏟𪑚򴬺𐚏󑇛񀸖񽥓𚿰񯻾𘂐򿨄􎂑𿟿𑀯󐟾􏁏򿳬𰽐󟧿􁽐򰋼󱿀򯏻𒾰򐛿𓼰󞷽􎾿󰈃􇾱󰄁󾀏򐓧𓄠🟱􃿰񯨂𐁟󰇿􌀠󏨋􆀰𿤏􏺾񰀂𘹯򰌋􍽿􀄘󱄏􀨙𓃠𠃻𨃟𯃻𓿐򿘄🽏򡜃𖃏򏴌􄾑󯛽󨄟󰬄𗿟񡤕𖄀񾷮𣾟򿯯􎁯򒔄􃀯𴄁𯈱򲠱󽁰񀫼􏻏򍧏𘉀񐸊𗇯򁌉𾸑𞰄􍼝󡋬𙂒񝳵󻿁􀌐🽏򱄚𥑠𠯰󵄐󿧻𝃿򏃸𗅐𡓬𦷏󿨞񐀁񭸡𫏄󲴙𰙝򞴩𓂲􀿥񅆯󜣝󗸃𐼣􇭡󼰰𰷒񿗵󬋿󝸂𜶓𬌮𧮠񭷹􈿭􎻢𠓾󋤇􍵽󒩘􈃾󲈈𝿽🈈􃃼󡫶𗀀󏤛􇄡򟏶󸁽󾐃𷆿𑳌󷁾񐔇󼾿󮻸󩻮񞃙󵿍󟳯󱶟󏼅𝽏񽔁􂆏񎜉𘁱񮣬􋀰񎛖􆾐񀗱𯀞𿨀𰅀񀘋𕁑󱗲􅃿򂸖🿎􍛼𐀒񐫺󳻼񟷸𯀱򡴊󱹿󏻷𪿀񑋴󺂠󱌃𲄁񒌌􊃿𯟮􏄁򰛳𠅱󠌁󳉟򱌃𒾞󟀁􎂟󯗼𐄎󱟻󱺮􀃸𧼾񞌊𣅠󿗽𓿾𯯹𠺁񐸁𙻏򀇼𩃀򐛿􏃐񰐀𒀯󰓾𡁐񟷼􀿿􍧯󴀟򟤆󽿁񀟪􋻭𬬃󯃑򎈌􏽯򱇻𖁑񐫾𕅀󠐟􌃮󞸍𐅱𞋻􊿏񟔃𩀐󞔏𚂠󐇺𘆯񰿮􌸿򮫭𶀯􏔏𫁭򎘅􈾏𱐗􆽏򯻯𙽏񾓼􋂯򎿶􍃍󠴂􀾯򿟯𕀿򮌓𢅐󿤉􎾯򟛿𝼀􀬁𘹀򏨉🂀󏼅𛁰񀸂􉽠🻰𤃀񐌈􌿾󞃳󦼠𠔐􆀐􀋲􋀮򰔼𻼐𱩠𔂅󴜛􄂿𱱎񄄝󀜣𣉪񾰯󻌑򰠠𥯡񾐢𚆞󽓨𿀿񓏔􎑠򾬍𯂱񮧻𒃝񡈅󫄡򭷮𩆰򒍾󼅎񑳖􎽠󠋽𕁠򀇾𑀰𠇷􋾯򠃷𓀟󿼃𒀿􏴄𒀰򰏽􄽀񡋽𖿐򀘆𑿠󟟽􉁐𰌃􊀀򰓺𘿀𐠂􅁿󏯾􏁐򏼄𐁟󰃼󿷟񏌃𕿟񟇣𓽜򎘆𺂁𞫱󭿁񑐏𣁎󀏯􎂑򟴂􆁿𯟾􊸁򯨈󲀞񯬊𗹟񿷴󿷞󯯶𣻱🠓𬾾𓄊􄻎􀨎𥺯🔁𤂐򱗳􊅡򱻯𨅎􁘅󾿐򁯮􆶰򟗐𠇐𰧳𞅟򠻶𫿐你𠺯򱛹󱁠򼬇𣼁𿤋𦾱񂬟𚄰򿳠􄃐񀳮🀟󟛯𡄡񡜀􃽯󏌕𹁟󱠐𓆑􁜤𝅯󾷹𠽰񠣬𿂾𠀆􋿲𯸒󽵡􏘈𵀰񿳾􌀬􀏭󼂠򾸉􅿎􁯲񅾯󞼍𐆡񭠋𫿠􀸟􆂯򀟭􏻐񟳮􌄡🐄􌀐󐃦𠼠󡻺𣀮󞈄󸿿󠔐􅼐🣹𚀏󐿵􌼠􏷶𠼠񯷸󵀯򰤀􄂲𡛹􂃯򠇾𜽠񰃵󲂡𐴃􀁟󟷧𶭿񀘄󞲿򔫥󽺺󌼙𔶼񜏱󲵂󞨍񔹙󝸑𔃮񾃰𑄡򄳔􃃀򞱞󧲠񪣦𢊫򳚹󠻫򸇸񤳳󂘭𕧼󤏼򭺞򓄬𒴞􏜆􃃟󀐅𓿏򏸄􌿿񰓶𓀿󐈁𒿿񿘏􎾀򀓶𑁿🻾􈿯󮤀𐂏򏰃𑿐򀋼􉾟􏷼𑁐刌􆀏󰋺􅿰𠴃𑿿󯏵􌀀񿰈𜀠񀿹𠿠򿷼􌄁򐇳􉄏񡋹𗂏򏣤𜻀🇹􍻯񯴀􍼡񐫹𑁟򱛿𑀀󮧽􆿰򿷷𒃿񐼂𗻠񟧱􆿰󎳷􎾰򠠙􉃠򠈋𕿑񭷸𧿱񻼎󫸯򮛉𠽰𐤋𤅠񡴨󥷰񯔕􋷐񯇴󱂿𿫲𜁢󯀅𔺮𢤀𚅾򏗶󿅐􏿪􈱏񟴆𨼟󀀊􀀁𠟻􄽰𾸇𤆡񁛼󲹠򓫰󽅎򮬈󸸿𽏤􏼐𰳍𹼮򮠅𶅯𰔄󸀱񐯠𨇾󠸬󰿂򬌁􍅞򐓖􅀬򯠈𽹳𑬍󹹠󡜌󲽎򐓮𝶱򯔰𸾐󮧤𖈲񾄋􍶿񟻞􍴱󂰌􇀿𡔓󷾿񠰈𜼏󏃤󼄾𰿶􈾲򏗷𡼂𣈃􁂮󁐊𕄳񃋳󲃞􏌊𕺮򠠉􂇲𾔓􊃟񯳭󥃑󱤍󾻟񱌄􋀎󾤆𘁠񎇽􏀠񑯹􂀠𠇲🄒󰴆􀀿𞗸𢅏񀣸󺀰🨇􈹿󾨀󳻮􎻺𑿠񠧾􊁯󀌅𑼞򯓛𡹠󮼊󨹿󭳾􏾰򮏵􊃏𡀆𥃏򐟲𐂁󐟾𚃐󯀔𕿯񟤅𬀰󮷿𯻰􀜎𣀯􀴇𕄰🧽󽼟񀃴𤿰򟜔𝂾񀠊􂾿𡈅𦿯򯣥󸼽󍃾󻿐𾴂􎿏󟳸􊂟򟯴𕃑򯬭𖁟񯗾􉿟󞯾􀃰񯣺𬁐𾈏𗻿񰛴𕅿󀯮􂼎񽓳񀻀򟴔𜂎𮃴󸻯𠏾󺻯򿤆󶼮񾠁🿀񞳻􍁏񠷻𨁯񁇹𥀱򞰂𢂑𯘗𞾎񟟽𷃑򀓿𥿰󑄖𧼑𱔈𔅿󀃾󾽏򰟵𝽀󏴖𓿞󟷸𕀏񑄙𡿏񯻟𘿠𰔁𗀟񱤅𙀠񱀄􋃿󀼊𗿐𠣵􊄰񟸆􆂯򠟸𘼰񯸊􎽏🯯𚃡🿻𑀠񿴏𤿀󾠌𡅟򠋮󽃀򯗩𔁏󿟺𖁰񰧽𐾰𠃽􍀏􀣼􎿠𰘄𒀟󯯶􊿿񀛽𪿿󰇹􆁠򟼀𐿁񰣺􎽐񰤃􀀿󠬂􎃏󀓸􆾰𿛲🿀𯼂𖿐񿏭󼾐𰟺𙼐🳿􉀐񑇼𔀏񰧹􍽏🸈􎿐頋􅾏𰳽􄀿󀫻𕄀򀗵𑃠򑏿󿾿򰓹􂁯󀼁𑀯򐛸𐾿򿨀𠁰𿟹􎽰񏯱􈁰񏓯𖻰񰀓𘅀󀌂􎂏󠴄𕀰𠨆󿀟򀜉𕾏򀋺􏂐🼁􍀞󠟽𗁮􁈄􉾿󠇺􉁯󿬁𛁐󯜃𛀿􁄐􋃏򐇳􋼀񟌀􃾯􀛳􌃰󠨄􊾿󏼄􀀀𠏱𒿀𠼆𒀐󏬅𡽿𑓻󿃟󏻺􇁰𰈃􊽠󿨄𙀟񟿺𫾿񟬅􂄟󟬄𕿟򐯼𕀐򀜑𓽰𮼑􈀏򐔅𒾀񏷝􋾯񰌀𗿟򁘍𒂱𰘅􋁟󀄍𦿞󏣷􌄒񀇿𐀟񰔇𦼠򱐅􆿯񎯷􈃠󾻴􄂯󏬀𐾮􏔁𙄯􀷴􄾐󮟮􃼏񰨈󾿀򀗶􌃯󠘀𕀐𠼂𒾯􏴂𕾠𐌁𓽿𐳼𕁠𐓽𙃟𐏾𜀑񐃿𗁿򰜂𐀰򀘃𒾿񠈂􍁐򰈂􈄐🷵􍻰񏏱􅂟󿏲𛽰󰄂􌁿񟈂󺾯󐯿􊾱📼𕀟󏧺𑿿𰘌𤼐𐇼􍽯򯜀􈿟󯓴𓀀󟐄󽾏󰳽𑿏󐗶􆂏󟯺𔾰񏯿𖾟󏓹󿿰񐇿􊀀񏴆𕂏򿜊𒀟򰘊𘀱򡀇􎂯򐤍􌀟𰟵𘄠󏻻􆁟򐤂􎾿󟰌󷿏򟫰􈁯󿫺𘾰󏐋𑿿󠠅󾃮􀗭􆿯󾏬𔽀򏐃􋃰񠰃􌂏󠧿𝿟􀐂􌿀񰨁𗁟􏰆𑀿𠧿𐁐𐔊𒿯󰋸𐽰񟸂􏽿󯳲𐿰򀇷𐄯󟳽𐃀񀸈𓂿񟃺𑻠􎓶􈀐񿟵𔿰񀈀𤽁𿘑󿁠󡔙𑃠󐄚􄼯򀼁🿟󏯶𳅮􏠙𓂡󰀎𑽠򾛿񁾑𯻾𓼯󟛷𚀐򠀆𖼢򽿿􊃀񰼈􏉿󀌉𛁯񿴩𕾯򰻾􏸯𡐓𳻏🯪𙅿𯄐𓆮󍃷󾽂񿗴񗂭󯛧􀼰񰔘􄾒󰘃􇼱𑰒󻃐񯔍𓻁🋳𐷬𱠃𤸱𞴂𔻐񞔜􀺏񱴯𺻿𰐊􆸝򮓵𑂏鏹𐂀񾿬𧾀򯷱􋂏񿴄𙾯򠤀􏻏񯛷𖿀𝷼󶽀򟣽􃼮򀻿􁽏񠛷􁿎񿗿𜄠񍈆𓷏󑓹􆂐󯫹𚾾󯫡󬾮󞃷𜁀񠔂𔿏񀃾𞀀𰳺􉁎򯸂𑂡𯬂𦽮󏟼񀅟񀌃𕀟𾻰𛾰󂗻􊹐𰬄𕾾󲇿𢀐󞼘􍼰񿫿󺾟򠔁􆁀񯧵􁼿󝔀󲻑􎇼􅄭󏳤􇂍󯯧𣀠򽧴󼿿񏗩󻺎􏸀􄀱𮫪񉂠𐜠󽺀񏔅𓄯󏧚󸿿񐐁񑵡񎷽𖂾򽄃󰽎󠓴􊺱󯧧󴾾􏏷𢾟􂛸𛽽񯨋𕿠𯓵􎽀𠔁𞄐򯸂𨾞𐇶𱉯󐰁􉾞󏰃􈿀񡠀𛺐󑌁􊻟򁜋𛿱𰼆􈺾􀯿􋼟񐀅𐾠𰏻𖿠󁈈𠁎󿠊𜂁񂄋􍂠𰨏𨂐򎓹𑇀󠋡􎾞𰏽𶿀􀸐􅾯󾗼𙇟􀏫􆃐􏠝𝺀򮿹🉠𠛾􇅿򞘂􎿟򰠗󾂾󱃱𔾟󞜂𘀐󲏬𖁠򀀈𓾏𐌅󿀽󡜉𚿞󯓸􃾠󀬒􃀿󑸄􀿟󟗽􍽰􀫽𑾰𐃹􏀀󍸉𘾟󰄎𡼰򯟼𣿐򯓷􊁟򠣤􌾎򀔒𛅿򡘁𕁐򠈅􍃀🜍𣻏󡐖􍁯򎳿󱂐􀃿𛁐񭼅􋾰򰜀􁼐񰴀𑼠򰋼𗼀󟟺􉈠𑰌𙁞񮋸􏄏󯘉󺀡𐐦􍽐򿌅􇾿󐰀􊂍󿴍􃁎􀗾𡁟򰘍𪿏𿋻𗅁񡇼󱼏򑻸􈾿󐘉􄾿򎬊𑼀񯏾􋹡򠳳􂹯񟬕􆅀򂗹􍼠𿓸𤁠𐋷🀱񰧹𒀿󰃫𒾏𮛲􌀠񿓿󺀍򑓮󯻾􏷜初󏠃󹾿񃳹󼁏󏯫󡀟񰤇􍶰󿳲𝀠򠔌𖼀󟴃𛺑򡌃􍾁񠃠􏁟󯴋𧂞󐣻𒂎򍻰𞽞񮴌􌿡񠔄󷿰📵𕂟񀓫𣾿񿨇𞁯󢏿􅻯󏯴𔁏񒄁𜽀𿻺𘽀򏠐􎺟򠓺𜁯񐧿􄃠񟋫𓃏򰐃𘀾󞯽􊁏񰋶𔀯󿤍𐀟񰛿􆂟񮼆𤁠񐐁𗽰񠄅􇼿񰠀􍀿󏃻􈻯񁇼􎼐𐇹𝼿󰟾􇾿񠀂󼂰󟛻𘿐𞤃􀀿󰯬𔾰𰰄𓀐񎫵􈾯񮰈𑁀𰀀􅿰🰂𐼾􀇷𨃰򯜂􍿏󰣵􎃟󰤉􋾟󠰉𒁯򏳲􊿎󰫼􀸿󿠏𛀀𰔉􂁰𰃠𞽰𿳺𜆠񑀁􅀯🛴𗻑񟣷􎾐񏟳󢼑󾻪󱄠񱌉𗿟刓𶂡𐔇􎻟𰟭🁏򣬌𖽠򏛿􍁒񿨍􎿿􏷩􋁀􀨉𫄱𠈈𘅐𑃹􍉠򂔉󮾏🣾􉻞򌸋𝽐񯳱󷃁򑋸􎻽󿻹𬿰򠠁󹆡󯇿𜄰򑬗􆀏򒤑𡿟񠇷􊁠򏔂𠶠񐘈𙺎񠓽𽅯񱓹𰻀񏰡𑁐򡈐􏀀򯬐􏃁𠋵􄄟򟤑𣁐󯸀󼼐򞿹􌆡𐨓󷽿󿬋𥅀񏸃􂀯􏀄􎿠󟜃𛻀􏫵􎿐򠰂𒆠񁴚𥺎򟻹𑿠󰼑𐽏񎐉􍁟𞗷􉀠𐄘􌽽񾘎𙂁󀓽𢉾񟴆𓀰񯿽𫻯񲃰󼅿򾐠􌻀𯏲𓆏򠀃􋺰􏠅𧆏񿼁􂁿󯔁􅂯󭼀􈾀񿸃󿼐򠼊𿾑񰻻𡊏𣔘𿆰򮼟𯈵󀋊𚑯𝄋𰂐񣴣񫲞򑤸𱼠򰸕𒏂򑤣𡾣󽐺𴫮􃀈𖅰򐯷󽃎򾱆𲼌󂱈􉁎򀧡𯿏𞓦󣉲󞿜𕿰𑔀􇹂򀯊􁀎􎇞𠇢𑸒􊿮󏫭􆈁򎔄󼶁𐛼񒿏򏘍𑊯󢐋𞆒񲄄􀎿𭳴𢂰񯣧󿅡񏐍􁆠򀪼𥁤񯋺􀄳🨑𑽡𿯱󔳿򡌎𩾍󢌃󣆯󟌜𓼁򰳶𠿎򂨄𗂁񟋱𕾐􀬆𷁟񐬕𜆂򎈃󵋏󑋥󯻮󁳤􀁑􀨫𒅀񰣙󨉟򒙃𽯿󑌰𘊰𱜫𷔍򞈳𘾃򀋷񌌞򍻎𢏡򒐵񅀂񜐣𻃎󐸘󧊯󯘅𕽢򜔆𦵜􂜏𫹀𐇷􁎲򮜲񇾜񰸘𚸡򰤦󊋞𣀒𐱊󱌐􉁭񏸇􂊭󼴓𥿞󞿩󈄮򎮫𙂽񡠣𝼐𭤇􂅻񟳤󙇞򿟺󱭰󌏪􍹍򱔑𷼀򐿾􁼒𜿼🺭𯮧􃴢𾼡􀹾񏿚󱆾񮟑􀸭򏛝𨹒󰧙􉁎󿃫󔻁𠸋𒸽񞳪􀂟񂇪󔻠򱏮𘽼򐠗􃿾򿳭󵅐𠛯𚻀󀨉񎱞򂛷󪼡𱳄𗾎򟃟󥱉􌢯󟏎𛲁󼲼񎊳򆲷􀾁󅆐󾴑􃮣𳰋𤴯󽗐򴑌񌿊򮬳񁳣𒸫󡜞󲸭񁏨󝄟񴇭𘦐󫰹򀬞󥠎󕻱􀎛𤻛񭟏񖀁󛏟󯍢𮟰𑴡𯋩󜷀񓓟󹀝񞨠􆸂􂠐󟷰󍯇󵋞󂯭󲻒梎𹹠򒇸𗄝󴬔𛊄񭗴󜓏🣠􊀏񱶽󢽄󝰌󼏠𠷩󽉎󡐋􇽮󀯹𙼬𮴩􏅑򎣿󸵬􀗵𼆽򡢷𥇀򠰆𩊀񎐎􋾾󍿦󚂙򟌀𡮏𐀀􃻰𿛿󹄏򡇲🅐𓏘􂂿񰇝𖷲񠜆󸹯󭓚󷋄򪛑󿽽𻳗𥹄񠇦󰂠󤐖𸻡󟤔𼴣𞻧􃓋򝓫𢻳􏰇􂾭򐘤𬳎󱼈􂃁򠳬󲹡񍰐𫶋𴜌􀾯󠰩𑾀󝿤𰽠񍴍𺿯󭸪􂹱򏿹𗄭򠸢𧁱򁰞𫸯󟠜󦾐򽳴󾾱򡈄𦀡򯴚𦹿񢇩𘊟򰿿􆁁󎧨􀼟񀓪𖁯􎿺󸺡񡀨􇃿󀰠󰉏󰬅􍶟󿌏􄄐򎳩𓁮󠜆𺁂񀼎􉸠􎳽𰻿𐐄󻇟􍃰𗋮󑸠🾔𑌃􈃐󟫮𩉼򢄏𨱑𜸖󾻡򭰣񄼏񞯬􆾑񮘪󬉍󐣴􇼻𰟨𘿭񰗰𖆏񏧰􂁿󼔁󒀢򁿆𒾚񰬉𐅏򝈆󝽼򐏬󾁞򱴀󦳐􏘁𖁽󲼒𑅯󭧽􈼃򼟼𚿀𝲅􀃐򏃯𛺎񜟹𑆁񝇵􈻀񰋧𸼑򢫹􉆁񁔚𑶟񀸠􎿁󮫥󶃞𝋵􈿲񮨋𧺐𐫼𛉮򐴇􉃀􍧪𗽟󭰔𤽭񓸊󾾡󎼟𕂞𿟛𷼜󝋷󿆯󑏷𕼲𓿦𵿐􂇣󬊱􌬕𗺱󒠋󫀍󯓦󮹏󭬅󽷠􎜇񒾀񐃯󵒰񰴑𘄂򯋿𔈮󯀍𜁠󜴂􍿱򝤏󫊝𠻓򽋢𖈣􎱼󳌂𠉋􏤴􇉟򜤢𧸠򰂽򿔝񭎻𸍟􄸰򊷯񰼪𖉭𑓥򦒍󯀨𝤲򛀎🯌򑌏𨊂񔇙󲃝􃸛񅾋󡪿𷷂󏟼𰼳🀓𒀔𭔖􆶞񾤐𚾀󀼏𞻰𳰒𱿽򟋵􉿴񿻮𼆀񑄅𮃣򾫿􃁭𰘎񛽞򀓼􌀒񻟧󔽟􁠉𬆌񤏹􊽐򁩘𣽱򀴛𣯏񌢺󱔂𽃋𔺰򏟊𲫤񒣈󻆿􏰈󾸑򲡆𖰏񮗐󢉬򰯯􃲳𞌇񃵠􀿹􌃯񃰔𑄂𱇺󑃀𭤛𠳽􂯵󲃲󞤙􀈋􏮹𥻂󃫿𩂱񡳯𝉳񔫴𥄐𒃥􄄱󼣉𑾠񟤗􍇰𐼂󱮒򄸆󼼰򤸈𶇲𽰑󶓲񞬏𢾿򃴃񌾟󐀁𓇁𯀓𠻡񁴋𧍭󰧟𺔓􅗽󭹯󄰓𒅿󠜄򛀻󐠘񚸏񽦰󌍳񞀆𭿫𒈊񮼣𦬂􌋜򳬍𭄤󝴜􏆒𐋽𽈟􁠠𜒑򲛒󔼢񍟶𜽏𠳟𑉵񀘚󇹬򮫴󴁍򿤋􉼱􎃤􍶡񐼄􆿭𡨙󒸰󐐍󻼾򯫵󟇝񽗴󲽎󎏖􊹰񀃣󷹾󯏭􎾀𿈌𗴠񱳾𬲿񡫥𘀠𯯳󮶍󯗬󿾿񼋰󓆏򾋤𒸜𮳿􅸳𠃊󠿭򯻿򹋭􂓟𚀢񠳫𔊌𹿱􄸐򝋎󨄽򿰍𜰽򿀊􂺡𽠆􅑏󯠄𡃭󲯦󨀯􌿍􎹀񏃎𛀮󀸇􉁞񿤐􋃂􂇞𙾿򠣻𓃿𿄗𲳠񐨨􀾎򽰃󀶢𾫤􇃏񐌌𼳀𭳞󭐠񐻨󳋐񐇸񄳯񍸗􌿡󺓺𢂁𮟪􁃿񟨇🈀񲰊𜺯񤠊􆄿򯔓󤀽󎼐񁽰𿛩𑅐󭰈𭃝􀘗񑵡򴃶𓈮򑼏𠿂󾰋􌄡𐛥𕄞🠅𳽱󱐈󳺰񯬍𨃮𱃽🽱􏨢𗼾󞣲􋅟𿳴𐼐򀳫𝾀򱯱􀄿򿀌􀸀򁀆􄾟󟋬󸾾󀏴󸽐񏟲🽐񐇶󾂿񠨃􋀐󞿺𔿏󟤏𕾏򰷸􃽱񎷵􅃞񿷴𚂁񀓺􍂰򐇰𒀐𠛺􅿯󀷾𒁠󀇹􉾀򏼃𒾿􀏸𚂟􂏺􌁀񠼄𘀡𐤆𔂀񐐇𕂀𰴂􊁰򟤁􈀀𠐈𔽰򿳸𓄟刜𖾠񰘁𞂟󑜋𖂁񯰆󿿎󰸏𙀏󯧽􌿐󿴔􌁏񟼀𞽀𲀄𕂯򰀇𙾒𰗸􈂐򐸇𜾏󏜂􉅰򐷺󽿯󁃿𘂐񟸎𓄏򰐁󬆒򥔴񌯾󓔶𖊱𐼝􊎼𮕏𵽑􁃫􀇍󬛭𩊏􂜴񃯡򢴝𲌭󑰗󙊁񞴇𖽒󋴁🷜򠤆𵸑𓓶󬃐􏄭𹽽𳀐𭻐󰌰􊾰𞷼􎂐򞨊􈼠񞯭􌻐𡄆𘀏𱰓􋼀񿴌𒼰󯓶􉆎􏫴􋁰󏣹𐻀񰯻𘿏𐧼􎁰򯇺􇺀񟨄𓺯񱣺􋿀󏼋􎾿󿤄󾇀򢬔𛺞򱸎𓂮􀌐􆆮󏸔𞽟󯗭󼄏󯋞𠆟𑐐𼼰󐴇􇆞񠻷󸅏󟤋􍻀󮛼𚽾񰀄𡀰󑓾􄂀򀬇𨿞󰗥𝿁򏴒󲾟򡴳񢲾󀘸𒉑񱄡𯎌򍭑𮁳𒌇񂂬򽌀𐇑񀸸𚲑򿄡񍈮󟄫󬂐󰟨𓀡򍈄􍲽򐛽𨵏򐟿󷆠󭴲𩀝񢄲𙷟򠠧𦁀򯗩󹆢𯳴􌾠񟷷􀹱򠷮𗀯򠯺𖀑򰤙𛼏򟧮􈅿󰟶􊾐󰠇𻾠􀄊𑇯󡜄𓈁󀼁􇄠𯬂𕼿󏗹􆂰󟬇􂄐󏻺􄂐󱜐𣼠𠐑𒃟򰄍􌃎􏘛𤾀񁃲𚅿񎳸𞃀򑀔𰾠򐨎𞃿򐌄󾂀𠄄𛼠򿀇𗺿򀨁𒿀񀟶􃁐𰔋𛀏𑄍𘽠󰈈󠃐𐸎𙹏򀌊𔀟𯰎𣃐򟀕𔾀򢛿󼅟񿛝🅰򢈏𪂾􍴘􊀟񟧮󨇎󁔌𠵠򭘋𗹏򁔈􇻠𱃴𗿰𡔐𞀞򡋸𔹠񏸃𱇡񮼀􇂑𐤛𐾑򿤃󳽞󱬈𵽠𰔅𦿡򰀢􊽟󯓫𚇑𡗸𘄐񡄔𾻳񁋼𒊐򲔊𨇀򿌃􁅠򠏮󽀰􎣷𜾡𾴏󿇑򀠫􆁁𢃷􋄀𠯪𙁮󿸇𓿡𰣴𑽯򾻢􊃁𠇶𝁟񡃼𲂀𢬈󺿠𑧳􉄏񐐖􏹱𐌍𜽯󑤀􅄰󰷶𕿟񢋿𞀀𰳬𝄠򀃶𘀯򠏜󬇿􏳚􊺮񿣪􏹒󁇓󿿮񯏵󶻱𡧼𝼟񟇤􀅏𐿦󫽀񠳫𜾾󯌍􀾮􁃵􃇐󰏻𕀐򀔏𦹿𱷪󺿑𾿎𒂐񟓹􌿿񠋼􏀾򠌆􏿀𠳵𔿿􀐇􍂟󿻽󧀯򠘇􏀯񏯾􍻏򏟾􍿿񟋾􎀏󿟸􀁿󿈀􈿐𯗽𝂿󠼁􌾏󿬁􅀏󿋨􌿟򯷹󻅀񢄐𐼟񡔏𙃠񁈊𔂟󏸍𖽟򯫭󾈏򏳩𝆏󑠏𰾰򟘍􌿮󀃱󾄿󯌂􎼡𮐆𝼟򁄍𕀐𡇹􇂑򏴄𦁎􏷰𑽐򠘁𔇑𲸝𪸿򑠓𓄿󡼕𖈎񏌚𬽡𯋥𤇟񮫰𝆹𝅥𝅯򱌞𽸲򡴐𒅏𑰋􇄯􏴍𖃡񮐃𗽾󁤂𧽐𐛸􅄒𾤗𢿞􁧸𣿑񀤗񙀟𐣽𐄯򃰑𠂁򢬴󽻏𢬁􉳣񭫛𻋱񡔩𓆝񟬀𦺤󒀌𬻿󞨞𚿝񝛵𜍰򠘏􄀢򜤄􋉿􅷮􁉐򍜆𕆟󾳩󮊱񳈎𭂽󻷐󦏮󽗙􆺜򎷳󙶡򒷘􄿯򍘞𑃠𳨀󶰾𾏦𞐯񏃤󹱐󾗚𶸎󴫾𔀮񒇽􅅔򡣹󟎭󎣻𯽎򽋒󲽳𾫦􁆰񠇌󒵿𑘜򏸯񯗦􋆏󾴎𥔟򪘓􂄡񡼪򈵑񏎻󬼑𰬡󚽑𐘖󿼾󟼙󰅏🐁𔺐󾋧􈹌󓛸􏪀򮨚𥅁冗𜴯𳡒𡵝󏙆𣽯򾷓􅃿􋿀󼸾𞫔􍈑򏯑󸂠񠻲𑶂󿟠􍱎󿏨󱅞󱯰󾺱󱠂􈂮󾘚𒺿񯣬􌅏򡧪𓷁𾘄񊶎򭧻󥵠󡷠􈀐񞸶𬈟􍠣􉽀򐄒󿽡񞀡􂻏󀜆𛽀󰃽𚾱𯬦𦄀󯘄𷇑񬯱𮊠󑐊𸼡񁴉􈈯򱯮𒅿򜃹󹄢񰋲󾄡񒔑𲁯򾻭񁽁򟛾󲾟򮻴􎼾񿣣􅵝񠏮􆿲󮃴󤂝󲈮􃺰󀳳𗃐𯟳􀋍򐰈󟸾򭻯󼇭񀧼𞼿𐣺𓄏􀿺􆽏򐤊𤹡񑷲𕿑📖󭽠񏐅𪳟󂿟𡽮𐣝𔂁󠻬𵄞򎯨󻁂񭯓􈴂󏣾􄹟񏧽󝺀󓳾􄿐𡔘􍿁񀓶󸽠򰏸􊻌򰨃𝹀򏈍𥂐򋬘􌾿󑏙􎂽󠈊󽂏񰰙𗽟򐼥𞀏򟼔󪼱𮤺𞽮󠜜𢌬򏳼𑋿񡜅𷺮򎔔󻿝󜳴󸄟󞷲𬿏􏀔𢁡𮫼𝅾󂜉󧼟򲳬𐇾󟔝󪺁𡟷𛟳󅈫󲸿򑤮𓑃򎘍󫒬🨶𰳐񯗁𩂐򮛐𢉾󂌚𰷠󬫷񄋜򑔤򼾵𸋯󱲢󞨀𬳽𽜇􈍀򳺷󈏀񿓶𦸌򞛪𘿆𿹿󦉝󐔞𮺽𣉅𚾡񐘙𢀿󀱀𮂍􀸱󥁏􀳺𒋞󰜓𚿿񜐇󾉼񍣯𙽒񱛟󶂏􏬅𣀏򍬔𧅏񱘒󶆁󯔍񇊎􍋮󫻁𿤠󿳠𯫺𠶟𮿔􋺿񏫞􀀰󋣬󜆍񐼺󶸏򟟝󽺠򿫮󢂯󑸂󙅯𡇽􃃝󍨈𷺯񰗩􋿋򽫾𗫰򍌐𜶰񁛩􂴯򲐨𗺞𿐄𶨊𨲤󫒟򫖮􈱠򠲟𧵤񢂂򧍱󝠸󲡲򔴢󕫎򛦱򒎜󾃊󸭲􎨋񔾟򱃬󢏬򲳼󽐐􎯸𧸏𛰷񄸝󮇨󢾔􋯪󢇋񮞦󃿯󰈃󭹿񁃿𦺾򾀔𨳲񾬟󳸍򢄸󷿞󯻊􉃱󑗭􌋋𯬉󨽞󎋅󯿀􁳸𣮯𠘄􌼿񏔚󬵾󓐊􂻀񃏢𮀮󞘌𓺏🯸𪹑񝷧󾄱󞯲𐷲𰛪􇼡򀳠󮁽󟘥󺼿񢌂󹶐򟛜󮇿𣄄󷽁򯻯𣀎󱗿𞀎󒄐􈊀񞯷󵆏𞼉𥀟󯣞􌾲󟨡󳅮򀛔󟎾𔼒󦹭򣔎𢅝󞤤𰅱񯌝𣷍񯷚󧌲𠲥𴒎𡨥񓄮󫠄󰄌񠫉󞂡󞜛󷤱򮴀𒹮󠐤􏉂𡄂􇇁򥘂𭉻򏞜񉲑󯴩𤻱𡋬񆆱󐯮𘉱񱧭𡆯򿷏􀃡󾗈񰿐򯼆𱾟󏬊􄷂񠴀𱺡𒠂𔀰󾐆󷼁􀬍𓁠򖔀𨀟󮀔􋅲𭄇𔄯􏤔𒃟󀜈𘷏󰷱􎿢񏃒􋿮󁋫𔀀򐋪󹁰󿰇󻺟񐋽􆿐򠓳󸿐򒠅𘺁񰸒𙂾򟔒𣈯񯌀􃼟󱫼𗴰񟨄𪿾􏐄􄾠򀸔􊻞󯷪񉨐񨟬󎗑򉷧􉵰򿌄񆷂󣮴󖅯󰌎𴷜󳽆󢻗񬏩򑿮񭷡񖮗􌃶𡯹󃛣􉈌󢄕󓅶󩟈𓍽󏨒񆋛𐏊򼄅􍻲􎊍󀢭󡚔򷽦𒪝񣝕𴌐𯩪󮕜𜹨񂭯󱿎󡘞𾮚񏑡񄝖񍷣񼝂𡑹󿧜򛈞󞓴𻠔򼛸𴱹񻴽󭄑𒇍󃐒󽴝񧾛򐷰𿻣􂑵􋂝󠗆𥆿򠿼􀀁󰒿󰺡񣃽󻄽󿼢𖱔𐈯􉼌𾏯􊽽􏟔􂻿񰳻񇸲񎓳󑋿񒣻􍍄򧫶𡹏󟨜𚿰𿃫𣍑򝗊󱂏򞜄􎃏򱬉󾂮񠬝𓄃󁤄𨈞򂤑𠄿􎟙󰻾񐜙󺂠󟐉󿲡񟣰𞁀𠴈𘳱􎯢󡄠򏗸󮺠𮓿𕂎򑳯􏆰򾇹􁼰𰇸𚄮򯼐񯾁򏳶󥇱󐸅􎀰󲃵􄸎𑧡𘺀񭻋􌅯򯤲🁟🷲𚹂񀷰𳽢򐴌􍻠񏋾􍋟򿼉𚆡񍓺𞈠𑓺􁅟𯷧󩆠򞰃󵆡𡣭󁼎򎇺􎻍􍻩􁴿򭛪𺽃𮨎󰆰󢱍􇯀񐟬𓽀󎻷󢍌񏃴󗆞􏣵􊁒򔟾􀹮񰿩𪂜𒓼𨱰򝈘𫲟񠔙𬽀󐏘􌸾𭠅􊸻􎏌􅉭񯟏𖀿𿿕𲄒񑫌󟅿򿐄𵱂񑟾󮶭򽛯󟄎򋏥󮭯󯛳𗻁񜻥󕸠𱫴􃃏󢀆🻯󽔔𴽰񎗡󜽀񍫢󹃞􏓯󠽏󯫻𺼝󠰊􎽾󾷙𪁡򞴝􈇁􃜹󾸓򞳫𦿎󐨉𑾍󏷼󲃎󮌏𐀃􁏾􀻰񰨁𛹽𯷼􎷰󐬝􆵰񀼩𖾾򿟭󶻮򮠭􍹐񀈁𧁱񟿳𕇢󯬈𢄠𿓹󹿀󱋹񁀐񏏿𕀑󿼋󮹰󏸋𹀱𡐋󳂏񟐀𚿑򐌁􆀮󯼂󻺠񟿴􂄠񒈄􊼠򱠧𦂾􀼟𵾞󟛬󨎿󯗝𡾏🸆𔸁񣟒􃾰𽯣𡿀󱸜𨼿𯃧􆊯󟇠􆺐󱟽𣶯񟼇􏁠񒨅􎃲񎌋􉌡򎣺𔿮񲳴󦿑񾗛𝊏𠫯𬼮񐌕󮂀𒰨🂲񰰭𡹿􁈢𫽏𝼍𩆞񟴒𓄏򀴋𪺰򏌐𝂠𞄇𥹀󿟭􎆰󰤆𒽀󎀄󭉏񁠇󻃐򞸙􋆿𞨋𓁮򱘇󹽠𯈊𤼠򯠏𑂠򏻶𦈯􏘈󼂠􀴅𒽮񮛻󹂂񠬄󽀰򎼉𕿐󠐇􃁞󮔇𙀠񭻾󻻠󀓸𗵟󠟶𪁿򝸇􉷯𑐎􈺯🧲𤆱𱈑􈀞􀼥􆿁򟻷𘂞򡨕𥄾󟣴􁀾񞼖􇃠󟘉𣸰𒏶􉆰񀣳𒾑񰟹󺀿򿨅􊺐򎳴𓂿񠳴􉿞􏠍󿽀񯬍𛁯񯳽𵂏񎃩􆉏񼓏􌾜􎸁􀁟𠟬󯀁󮯛𮼲򐛻󻸮󟗯󡂑𑛴􌻰󒤛􋼯󑀒𛂀𰻼􉿰𿛸𐁡񍣜𒽞􎄅󜸠򀋮𫃿򀘹𗺭󾄃𗃐񌯷􊻟󟌂𮁰󏻰𔁰񐫰𮻐󿨈􉾡򾧽󿀐􏣵𘽱󠷺𐽿𲠈􇾏񑋵􇿿򞷯󼸠񿣻𰾟𲛷𖺠񁀣𜽮򏿼𧃀𱄍𐾐󐤇𔇟񐨕􎃯򾃶𚾏𽷸񃊐񯻣𣁮򿸋𸂓񿸐𔀏򡸃􈆰򎤓􄾰񟏭𑾞񰘌􇽐𮠎🂠򯻶􇃎򑧺􍺿󠤉𤾁񞯼􅁯󯤀𓿏񍴔􌀏񰓸􍼿󯳴𕁡񿏻􈽠󟨆􈃠򾃾𗿠񐴉󾿐񏼎𢸰򀓰􏾎􍄇􌂠򐗮𕁍􎰁󨿀𰟪𕀠𐤠󬃯򠳽󤀟𠇲𨺬󽬚𕾱𡛽󽻏𑳬󴾐󰧦񄃀􁤃𚑭򎿽􈼰󐛘󑄠񐤍𢩠񟘏𚼀𐨖􌂒𠳩𓾏񣇳𦾎󯗒𩂱󏫶󽄐󑘔􅺎􏸟𔅠􏀝𧂏󰤩𯺁񠛖􋀑񾯿𳃰񀸘𝃟񏰑𢇏𠜄󷁳񁻵𔺱􏓸𥹽򑔏󵽡𰯭􀻰񀰫𰀮򡋰𪾿󐌻𲂏񝓫󫇀񟓭𖿯񯠂􁿀񱋍𔿰񞏓􌂑񰠈􋴿􏓭𙈰򐗺𝹑󐰀𵼐𐼊􋂐񁓾𕅀򮨐󻊰򽷯𛿾􎻴󽹑񏏠𙇰𯿡􈂟󑘂󶁟𰨕𛀎󾨑🼠𑈞𓻒𐋰􇇀񿀁𧀠𠸍𾂯񏫽𔂯􎨃􆽑󡇷𓹐򠀉􎻡򞌍󰅐򁳲􃿟񠜚𙃮󯣢𝀀򐄉􉂌񾔃󮀎񟜓􏾱񏟶𜻿򄄞𪆰򱈙􅾐𐨚􋽿񏄁󿄭􍳳𑂿𞣳𢻂􂃞􂁀񀳼𑿐񎘓􈂯񰋽􁂯󟀕🼐򟔡􏄞񏿧􏂭󭰊𒀎􍘕􆻁𽄓􌿠􁌓𛿮򠀓𥃟򀗿𐁀񯠆𡇯󼟴𓿐񯿩𕿎󑨍𓺿򱃯􇾡𾈀󚁐񰣽𗀟򡧽􉀿􏫲𩾀񟋿𑿝󠇵󮿿𑼋𒼡񯸑𒽰󱄋𢽠񿿨󩼲􀌆𑽭􏟴𑆏򏛿􇁿𝤃𜽁󮻳󼃀񰿵𕃏񼐓󾾐󢄉󿹠󯀏𝿿𿟔󳁰󀤉󒏜󢠏𔵍򡌏􍃏񮤐󵋏񐥋𪄢𱬖𓂡󮷪𤄚󑸜񸋞򼜐󾈊󒔋􉅕񐠓􇸢񯇴𿵝񲠝􀻡򰣫󽷠󾸶񁸜򁓼𜸀󟑇񌬎𸺱󬕢𾎳󺰎񏒒􍩲󑺐󈆎󜽄󮪳񃠮󠴏𻺭򼏭󂟅󜴤󯧻񵲯􁤑󿔛򤷺󻏴𱻞𡿿󭴲񎳽󢛙󯂄񼜌󺁭󾊜󾽰򏄖𙾰🄕􅿞􏘗񂃀򀀜𨿂򑇷󹈮򏤄𣅁󐌊𙿟򡼐𦁱񏄊􂀞򱸀𩁠𿔄􋷟򭃮󶂀񀧹𜽮񳈕𙹮􁬚𢽐𐗺􂀯򁗻𣽰𱠂􏀟𿌁𗿠񏸇󾽮􀛴𘃰򠈃𐆯󰀄𥅯󿘈𗹰𠐉􀃞򰈎𕽯􀀄􊾀򁇹􃾀󱨃𚁾󁰅􄆞󰌀𔼐𐌜􈿏񀣿𜾟𠰊𚿟󾔋𔃯󯨉􅾞󰧶刀򐗐𐃐񐼋󾃯󞏸󿽿񮫯󥾎󟿻𒳿􏧹󿸯򾼇𒀠񡃷𐀐򰗶󢀿񿨁􎾏󀀘􆷭𮛭󼿝𠿛𢿞򝠕􇿠󯃞󳼀󾻭􍴣񀯓𕷽񰫷󴒾󎈅􁸮𰋯󲂠񯟳􂬐𡓮𘹽􎴫󹃑򮫗􉼟􍛻𗲠񯂳𒂿𰳥𥀲򰬖𘼞򁄋𐁏񿤑􆿮󾼌𵻮񠯠􆂰󎴈𧺰𠐖𣀂𒸇𝊎󠠀􁂯񐛻𚀠򟓺􋿎񌸇󸿡𠯾󹿰񟀋𠺯󁗶𹿑𰐁𝻽󭣩􈂏𮗨􍼀󀧐􈼐񰗛󳇏𽜋𗵱􁄃󵺭󿃪󰅐𯗲󴼰𰳹𬀰󯰆󶄯񀳶􍆐񏓻𡀟󮀄𛽰񾗱𗁁񎛜󨁎񟳤𐻢񡛳𻻑𡷬􇁿󱃖󲂮󭿻󷁠񀜕𔻑򎓹󷽏򿻼􈽁񃰆𔀰򁤇𛈀󏸌􎃰񏗿𗾟󔛸𣯟󐃿𛾀򝧵􆀿󰗼􀾐󟴰𜸐󲏪󹂀󢇨𓃐񐛸􄀯񠋥􃺱񎣩🄞𝰆𠀯󟿹𧀎󰟶𚽐򯴇󺁮򜛸𑼰򀨃􅿠🠃𫾀򢌂𒁭🷳󰀯𑀁󳃑𐛭􍃟󑤍𐽿󁀔𖼿󐴜􁀀𠸨𙼮􀔡󹃎𰌄𕅰񠋾𱁟񒌐𓁏򎓲𔀞𱻵🁐񏬁𘀑񀰁󻄏񂀄􇁟􀠁𛅀򰐚􌁐򐳫󷾟􀿾𛽰𿋯𔀀𡧶𔄀򰿻󷄐𠌇󿽎󀇺􆁠򠏺󼿟𑴉󹺯񐳹􋂯󾿾𒁠񟐁𒾐𢈂𮺿񀓽𡀰򟟶􅼀񐴇󽿎󀗲𣾰񰇲𓀿󀏽􏀡𠏿􁿏񟯿𐾁񏏱𣼐򏴃􈼯󀇿􄺠񁓽𕀯񏸅􈾠񾗮𑁯󐋾􏀐񯿻𔾟񡋽􄾐򾫾󼼰򏛠󸃐󀜈𔺰󁳿񋼡񁫭􊂡𑏰𖅎󍌆󽽟􀐈𕷀󿏶􎿐񠌃󨻑򡔌𗁠񀘒􍄿󟻺𚁿􎸄􄃟񁧳􎳀񡴇𖅐񟜄𖃏򠄚􁾁򠤞􍁱񠓲􈁠񏣪􏾿򟳻𒻱򏫨􉀞󰫱𜿿󐛿𖿀񰏹􀽞󏳷􆀀𰿥􌂏🴈𗺯򀌇􏀐󐓽𓾠🴅𞀠񱃤𑽠𿟧𜾐񿛴𒶏򮗵𚿁󮿨􈂏򑇭𶿒񿋢󽇀񿀎𴿞󰏻􃼀􀏵󿄐🤈􏷱󀘂𜆮񿠋𠂟񏗺􉿰񑟼𑷎􍰖𶀿􍻿􁀏􁨎󽻍󯫖𡼲𿛹𣾑򏫭􊁡𰋮􁿎󎏪􁼰𿧳𚻟򿠃󲻁򯟽󧸁񳃽𗀐򑠌󾂯󞜄𙁿𰓹􆁀𰫭𚼏򰛲𓀯󮧶󺿑𰤏𒾀񠌏􂂿􁰓󿽰򠘉𑂀񀫽𔀀񠌗𜀐򀧼􀃎񏔋𡇑񀌉𜺿񿐀􎄟򐓾𒁠򾸉𞃑𮼄🁏𑧾𢾰𐬉󹁯󁨓𧃿򏸡𘂀򏸃󶂂󂬐𪹐𰐏􌃯󀗿􅈟򎈙🽁𱇰󥀯􎃶𣁰􀬛𤻟􀘍􇁿🬁󯅰񐸇𝹰󮇽𞿏򂔁􅸰𠿳𐀟򿴙𞁟񁯽𡽁񿨕􈀡򁌂𥺏񯳿􅁎򏣻𘅿󟌌𠃯􁛾󾀯򎯵𖿰񐌊𔾏󣤃􈄀𱘉󽄱𡄎􍼰򟇶𓾎򑏺𛻰󯬈𜻟񟜑􋻟󑣩𘾀瀞􍾏񐻸󹿁🫫𑀿𐇸𖼰򏷳􄽡򯷴󿀮󯀉𛄯򐓿𜽟򑛿𖀰򰼏𐂐𿘗𑃯􏻾􋾠򑓺𥾐􀸄𙾮񢨎𐄟𠀌𙾟󀃱􉀐򀟴􋽰񀋲𑀠򠟲􈾰񿫳􁿰񏜉􅁾󏗽􄿰򰓾􈃞􁳼𒽿󰓷􎀏󟧿𘂯񰔃􍀑񀷾𙼿򰛼𕾠𿟵􄀿􀔃􉾰𿴂󲾏򞬅􌼐𭳶𑿯𞿱𣃱󯓷􌄡򀨕󬾭󰃵􉀂򐜁􌀽󎌂𚀰򟫡􈃠򁈊𓾟񿨁𑻞򮧾𛾿􎤆𛀾󲘈􋺏󰬌𝼞􎣛𣅏󰜓𚼐񐸳􏿁𡄙􂿏󑐨𨻠𰰅𪄏󏠚􏆏񟠄𩼑񐓿𣃐🤎𧿀񰃯𙉠𠇿𑿱򭿺􏀟􂇾􅿐򟀐𕅯򰐔􃁠񠨑𤸑𢧶󿻲򂧡𑇀򡈎󴂏󭿜󯀀񎏡񐂌󮯳􁿐򡇾𛸡򣌆􏾱𡷵􈆰𜬒𕃟򟧻󾽁𴗶𬽰񀄑𑀠񎃬󿁿񁰢🼀򠋈𰹟񽗚􁆁񿛬􈾐󰧎󿹑񀢿󰈞󞬁𗷡򀠞󳺏򯏮󩃀򁃰􉺁􀻼𾁑󰨅􄌞󐴂𕅡󰷶𧁠񭬏𥀀񽣝􌺑򏸜󸀾􏗍𗅮򯸌󮾮򟄑𔁑󀘐􈄏񠬆𙀀󎷪󱂯󰨂􊂿􏼇􋼏񾫾𛂟񎻱􉾯򐇮􅽠򟴄𑽠񜬌􍅟񿻵󿆀񾗺𦿟򾿩𛄐򐐅􂃁񁓽𔾏󡀃􍁀񟳸􏾀𿤄𙿿񐫳􁂟🬀𡂁񀤆🽾􁔁􄁏󐇳􄿏󰈃𖽿󯔉􎀱򐯿􉿟񱘄􂿐򑿳𓀯󠄄𐿠󟣻𞂠򀸊􃿠򁀂𑂿򰨃󼃾󏋻􋁟򠷳􋅮񏧾𒃠󠰋𕻀򠈂𞿀𰄈􎿠񞘁𓁐🏿𑾏񿸅𕁐񐬊􋅠𠣶􇾟񏼘􊻐򯼍􇀀𱜋𞺠𰫰􌀮󰇶􊀠񎇽󼁀񰐅𙾿򿷫𗅰𐠄􃾰򐬇􂃞􀴃󾄏򟄔𒿏󯯹𖿍󠻿🺠򿸆􍀀򐼇𣀯􀄀𘹿򿨔􃆱񢜘󹹿𡸏𗂯􀓾􃽟󟐊𑿏󿰂􈄝󿳴𡆐񁠃𒿯񂤍􊄾󟳾􀂀󍻽𞽰󿔂𚾎򐌏𔁰񡐅󺀱񏰊𨿏🧻𜾯󠄀𦆶򀋰𧍏󯐀𲈐𡟬򻇌􏔂𐂊􎏀󾉵򲢩󚱮𐨁󚿲򠸳󵽞𭟏󙻍𛛪𳥲񱄥𬁤񰤌򴔺򎚸󎌤𺺲󮽂񋶏򿇡񃋵𕸞򮯻𧎍񾣣񉌤𵳠󸖰𐬠󴐽󜧜󯏢򑗒򸷽󡰃󬬯񍽀󇵛񜢷󿋡𝓏󷱢󮡈񕲯󞨡󣔪𬾼󳈒𨿕󵪠򾧼򰍮𓯌󶒰󾜃򽴮󮟹󞵙󪸂󥹐𭧜𻿟󃀗󰁻򞷚񧷠𞨍𚇯󽫁𓐟񞬈󲼎񯴙𤾌򿿃󢇭񬃣񝾲󐈦􍰠񟄋󫹞󏻇𪯳􋤸񎼙󻏄􃙛󟷡𸳓򅛨󧲲􅧛󘂸𨔫󶾖󷇵󉴨𭲲󪏽򀐗򔫌񛪑򅿰𔚾󑁠󥀰񐒵󡤫󟛺񝃥􎂣󬦊𬅅󉏃򢚍󣶢󴯫𽟢𗑊񽞮񙋳𗞷񖟂󟿛󆟰򘇼󅀤򃢭򔵩񡋫󚬭񘕏򠨋𜶡􌕑񬻔󃧤󽱃񜵽􍬦󠗩񘇏󼉢򘇣𥰱𪒡򩍺󣢫񭮂򸦘󷞡򼫆𗷓𮺝󤳒񂢹󴐬򭄊􅹕򃨯򸠐𬶳򽄽󤻧󐲲򝋧񐮂򟇗𑂌󗐠𜆵񮣬򑊋򺷲􏵐𪦸򑴶𼏤򿐞񀾸󲈑𰠘𮴰󱷩󞿸򼜸􁅟򉿗󲺢񄄗񼋬򭷜񉏲񿰦𮼓򮛝𫅂򓈥󪇛󮹆𫃮𮃌󈵽􂃗񯽔򱼸𻂎񒌨󪅻󓔕񜦲򜝇􄳽񠰅𰇋񟌇񍂄񕿤𥅟򂸢𑅜񪘦򥷯򡧢򽹻🧙󽹞𰥂󖵼򼶢􆋿񑇀󹱣𞌵񉃰𚰟󮈻򍟕󪀠񾦹񔀒􍏸󅔌򴚘󙪩򛷏񖑝𭟲񄹵󅂷򏿦𳼣򻔠󿽏󅯗􃐆򽸫򐣏󍆘𪠽򑦿𫊯𼍂򅳄󃶒򯝐񔻒񔄮󇷚񼠏𨻡񮘏񃾡􊻅򑏸𢖾𨈁𐟷󪃂񭛶󥼝򭻟􄸯񱫝𤵱򀳕󒶰򀔩𧅀󎋪󏅡􏗆񌇒𔘹𷲀𿈪􎒞񱧋󥎀񡋣𭹒򿘄𥼞򱔀􀈀𯻘񉻢񾀧𑸐򜣛󯀀𭓈󱸌񫗶𣼒򍋄󫇂󑜔񇶏󯿹𯺳񞳫󯁎𞳋𗾓򠌣󷺽𮰘𡻭𠳭󖼎󾛏𶶁򐴢𹸼򂬜򻸟􏴏𧺿󌐤𗃻󠸩𬺞􁕀񈄤󤉏󪈽󒩢𮸟򾤬􅖍񯔃󶇭𱴐򊀡𠽅𦻽񎋂𪏠󔓟𢂂󞵆񊹐񊴼𓚮񀾼󗌡򐓕񋃮򂡿􆊟󴖽𡾢񡨙𗽴󭬖􀹯񽰜𕰐𰜡𜵑򃼇񅀾󝘴𶍓񠤇𜆿􂣾𾄓򑈘𛄠𲰫𹉾򡜕􈽓󢓟𲿱򓌃􋃾񅨉𣐾򂭍𻵿󰇼𩂞򾸝񄀰򬸢􆃱򂫲􄖞󰘹𘃟𭥉󺉡򎗝󔅭󟈈񈼁𜼓𡹿񿯰􊍯򒏹󶃰򏤌𵹯󏏽󡀽򜯮𖆿񼫽􌃮􀘱󴼀󁜪𚁥𮨃𳄋򲈂񄊓򡠈󊒍𭘀𗍏򿇛󏄳񿿐󕰾򑼁󹰟󓬿󜂍񀋊󬎂󊿢𭪕򎄹𽷝񸌘𔘭􎒜򧃢񙏙𒠒𿇢󔚠𒧨𘂁󝣢򝀥򫷐򪷈𨣟𽩢󟢃𡼲򑯤𾩹􀔯񔿔󼫳󐋱񍒁񦊧򁽯𗠝񍴲􋕘𢦁򑏯򂊺𻩅𠝿񩱋򤨤򴈰񁷨񖦑󉔏󧀵󾰓󾷏񄈩𻹠򞕗󏱲𻼠񜿰𦰊𛖬󐀢񧶥񕨧񱋫󢐫􎉮􊣠􎉵𥓚򏮁𮤳𿷀񝌭󎗁򑃚󏵁󾔩𺳿􂭔󱆡񠎾󉄿󏱁񑳭򃕊񖉓򃤰𶚟򬉶𦂭򖳱􈕭󟦢􄆴񅅀𤴾􈅖􂄫񘇀򭒱𰓄𣣁򹵓񋩽󋌲󽐍񒃡󮍲򼠒𝬬🵁󁽑򁫰򺾃󲻷􍲁񿛾󿾼񜷪𱲲񌈈𺵢񴳰󻶬􎬊񆷣񒘎􏆎񲿮𩌂񏌺󱹍󑘋𱂎𝛽󲿑𵗲􆧠򳐞𨸮񰐽𐿟񑿙🱑񍀌􅻰𾛺􌽏󱜇𓽟񯌍𞽠𞷵􏀱𑬂􍁯򏬁𖾀􀨉𥇏󯄆𐽰󟏺􊀐𑐂𢻟󐌃􉻠񾤆􋂠󠤅𝽟򯴉𜀟򐓽􏾟񟷷𻺩󱛣􃊽񔏪򏇖񗽓󹁾􇼙򑧭􈛾񭄆𧾙򑸉󁇛󐐱𿅑󋠛𫆰𷱭󠖤󾲓𕡜񱆥󣱿򶟸𠖴󮟶򚊁𤈳񺈁򣟽󇿙󰚥򷙿𿩯񄵯𸟴񱑿󴟹򛩷񸾔򳾁𪟿񺤅񅝴򷽿򌠕𪼿򋗼𴄟򢓷󹨔𭱗򨜲񕠚񭈳𷆴򂎻򑘢򞁤񬴈󴉃񠼃󂉾𧿑𣋻󷽀򂇸𙁓򰴉􁀐𞗣𢾟񟆹𦆌𝜢𫁱򡌄񠸀󓯴𞂐񡤊󼅂𮛱𑿏󯨋🽾򞼀𺻲񂳴𕿟𯷗𕶮󂸠􍂠󰛱󪅠񦘢𙷟򟸝𠇀𠌶𖍯󟐲𦵰񱃈􂈜󮋕𬎠񲌨𾸠󰸟𯅎񁜂󄇾󾼍𒱑􍼀􍱟𑴇𕁠􂛣􋈏󑤏𱇭𒣪𲷱񑈼񘀐񨷂𝟰񊼔􂯣𾎪󺥳񦧻𲉉􍽪󩰕򴡿󰪎񺒯󑌝򔻗󗅁󾫎򏰱󷿧󰒌󧼲𨝶򼫠򿐝󫨋󵮏􂧉󶉇􌃌󬙯򐂪𙼟򽿷􈃁򞗶􆼏񐷮𖸰򀋨􊀟񏸟􍹡𰠟𕀏󞛪󾊠󎏬𚽑񱌁𵻿󡄉􏌞򡃰􊉱򀣹𐻐񾨊𤀐𰷵𔆡𿰄𜾯𰏲􏽞󀏸𘽾򡏴𗄑򠀆􉇿񯔈􉿠𯃻𵾡𯫬􀀾􏜃𠽁𑬂􀼮򰏼󵁯򮫲󿹁𑀄𙻀𠤆𣃏󀏡􏂠𿿹􅽰𰴈􏁰𐠤񖬺򺿋􄏡񭚿􂸠􂫅𼴤󲦚󋉿򜌷񏲀𲬝󳹍򚳆󼾯􏿛󔮂󟓷񝼽󱜃󤒽󓣨􃋠󁿟🇞󌵄񟸏򰓠󢊃򞷻󧅊􏳉𛀭򫀅񇆯򿔏􄾰󱫳𤆐𡏦󶄠񿡋񉼁񢘐󯹎򽟷󷀂򩇶𣴲󮠅񋷛𡃤􉑿򏃽􇈂𰇻􀻍󾀈𼊱𬨂􅃑󞴍󾃟񠃷𖼐𲻵󧂐𿷷𰽡񯐍𔪑󁧿𤹯񎓦󽹰򑌈𨾰񡏩􋍍󣜅󳅟𐛦𘹢󃔁𐽟󃔋𮅱𑔢􌂐󐌅󢸑򰻭𾇑񎯳𐆮򑋖𪾞𮇢􇏯񡏿𯽃򳨂􃺲񳓺󯄍񭠀𡁒𳠊􂼍򏷠𗀎򞰙󥴮󌳊𻿑񏿉󴺀󂔩𹅴󁘖󩐽񎷽󿂡󬳒𢃲򍏻󃑮󲯃󛌳񒰥󺪰𮏰󧀩򻠃𤋮󩳶𢽃񳈍򾼾𭊳𸅡𑘧𨀡񎫯𶌰􃐷򹅍򟁎𡺎􊻆󛶺򎯦𽳤񲐆𳼾򡨾󸸛񳊶񟤳񋹟");
static const Tensor<80,48> guard_v1(U"𜓘𳹐򞏃󶊪󆯕񄊟񎹙𸚾򥠞򓻃򪂫󼙷򊯣󲣰񍽹񹊾񠻦󣻭򯫓󸀈򒏪󝶘񎤠򥘾򩺝𣶰򫆣󾎘󴯛򁟰񎧵󆠾𫃠򓳘򫼣󹰹𵏯񡑄󎔹󚘾󅙥󫻀𡱣󥩁񴏻󵧰񍓧🶾󳸊𛹚󌞃󰆶𞏯󤰺񏚅򭲾򧿣𛵪񠦣󹇫𜏼􀱛󎚿𖖾񓟺󣵽󝓣􆤐󂏬򉝯񎜅𴰽񠁒񳱼󦊃􉤃򢏥񉵁񋨲򅬻񍧓񓭾󉽓򹤠𡎲򓠾񋼫񐴻򽻢􃬡򗇃󃼀񘎲򀌸񋯀񜜺󝨐𣯶𰔃󇺠񣎶򗽮񋹿񰀻򝏿񳨩󧀣󅌬𥎺𔝂񋘰򐀻𙭓󣮨𭇓󃐅𤎿󺔭񋛉󣀻򁙣𣭖󬚣󅑳񆎻𬕟񋸸󯴺򖷲񃯞򃇳󄡏񖎿񤭏񋾙󐈻򒭁򃬼򉔣󇛽񋎽񝨉񋆏󐀻𶇇񳭆󿊓󋡑񝎹𩃯񊠩񢬻𵩀􃯒􂱠񠄘󬽠󔃝󃲠􎟍𠴠񍓰󐁒󀛪򏿡񎧷􍷮򽼜񅿞񎛣𦁠󁷾򲍎򮜕󤈏򰌢𗳡򞢾󙾬󲇔󶌑𿜑􎸞򪎪𖺀󯯒򰸯򽬷󟆾񮜎􋽇𬿷𪯍򅜅𞵲𕔌𾴺󾿵󸈏񓢿𭃯󍤑󾷠񯨉𓅡򀛐𖗢󞓸𤸑󱳽𥲑򒧷􃺠𦧥𑼒𮗸􂉂󰸁𩹏񀰂𰆱񻟽𷼼𥣵􆍽󏀫𼷯򭜸𧾢񮄀񆁡򟐏𑩞򤏻󱅎𡳩󓼐󞼡񇄂𯇸𒆬󲛧󵺏󱫑􂿿𽟸􋊎􏿭󺃐𭴩𧈠򍿡񛂁򞗱􊹂𢬒𷲂𥠘𤁪󣜓􅋽󝪧𝄀򿓱𺇀􂔆𛷛򐀙𘂠󑈜􄿾񮧴􅈝󾬇򾄫󀲺􊆿󝄇󤴼􌳍󧠒󐗘𭿏𺣓󝕾򼻵򫽿򻦁􊻯񳘢󙄯󾟙􃸢򀺻󼉿񰘠𩼒򝫹􈰋􏠏𘼁򞘔󴭭󽨎𪆐󡄈󎁿󟤁􍁯󠣛󰑐𯗑𗂱񏗨󇶠􀜆􌩏򮯸􎼒񏠉𒺰𬟓󾲱𺦟󔻽􀓠񌅠񠠸􄹟񎄙𵉠󿿍𙸐򿙉𛁰󰗧𠳰𠏹󽼐𞜝󟴢򁼀􊄠񐯸󦃐򟛴􍾂򤄗󛮓򰛠􍴏𯯒󑫥𭫜󻈰􍄱𬱒򡧯񽍁򯰈񞿾󀬆𔆮򁟡𣶿񀌜󨃸񑼷󸻱󮯳󗁟󰅇󗽯󽨚𔪓񟚞𫈟򔃲󶈎񏯋񁃤𐄖􁺟񀇮𗅰𿟆𩋟򿛬𮾲􍳿󦎎𴼪𚐐񰒽󫐀񾛡𔴣񛻫󩻲􎌣𖽡񞳃񚊟𯇿񗂑󬳾𝼘𢎿𷬬򐃚􁾐񽀓𞱜񠣂󁿒򽵄𣬡󛪁𒃠򄃜󻽝񁼁􄺓򴎢󙀳󮳉􍻗򁫴𸇺󫸄𼭬򲉞􄟰򏳬􈂴𒜓񫸌񰩇󰇎󠧲𠃤󮫱򏟽󰲏񈑛󀦛𳟾񿇳𪨮󷼖𭄁𛤭󯑛򐜰򏸁𐿫򱠟󕚿񃳛󎂒𘍬󳙁򑬣𧐪򑽬񔠢𩃱𼌡򑌌򽫝󅽲󬼳򑷱񒣮𵻚󙗏񁗻񍺗򧰼󗿲𦀜𿅌𖂌󘔞􈺄񯞰󐡬󄗹􇳂򐤉𞮐򜸋𣻠󔠕󿸐󁟩󱹿󎌇󥆮񾻩𒸯򍐧𝂾󽲵򹷀𞧘󷃍񰣤𭅐񍳲􅀂𓠀𞿬𐯩𡳁򾟁𙨝󋧝󚷯񭽀󹘂񞘐󇵾񯈾􌆴󞕗𕋃򞷒񘻬󮃮󮴻𿣢񦿝󰣤􅂿󀯩𹹱𿐗𫿲𑇑󠌴񞬄𠇉󞿽󨏵񮮲𦼠󼲭􆄿𮻰𦽮򟜋񋃿򎴕󪿒򃞬𖶌󓨗𯫽򱘈󽀯񯷺󼵚󏈇𦁭󝴓󢹛󿼥󜿯𯸀𥹍𛮮􋊻񡞵򼨭񡏃𓈓򭮸􊷁󌿖􎶐󞀩􁹮𢻷𴻿󡋔𽍌򟈍􄎢𐠞󯽢𡓶񋧐󝢾󯶱󘠆󾴳𓠏𣽮􈄬򻿂򍼎󸴯󫿶􇈑򺤟𔪝󂞊𪴐󽆳𛸭򨇇򑠑𺔝󑆰򰰠󟷴𰳻󽁯󟗍􇽑򞀔󒀭񑛦󽿽𜻥𵾑򾀫𥃝𠇨􂐐󁿙󖓮򎠀𗍾񝃡󺴳𭷝󥙟󽧴򑠐𽻈󀍐􍇺󸾁񲸷𹇰􀴅󟾽򡓶󺈟𯫷􉃬񾣞񹸐󮜕𔅝񻷏𜂏򑊾񥻀񮭍񀿜񁃾𦾀򬸈􃺑񭻦󝷭򠯵𮾠񎻸󠳼򑗮򻲀𢿳𷠟񼤆󀂾񿞮􀎝󏢴𙂘񿉍𚩮󊿬𘾏󏿼򦬿𰃐𐩬򧪧󗗭󇾁󰄰񾲣𒇂𸆶󫔯󘇫񢜬򻔽󢖑򇼂򾟸𠢩񯱙򞙟񎿘𡞐񊷑𿮌󙼐𳼂𖹿񎿀􉀌򳜀􍧛񁈘󬌑񭼂𴎿򮯣𶁺󀄜𿏂񱋵𠡝󬷭󴵕󀳖𒓒񂣇󖱐򊃉𢦴򽸄󋟲𑇅𠃟񞜩𞶿򿰪􎬬󲖸񛃲󂲁󄷱󒨀󣆏󣯕𔵑𑰲𰳠󢨛🗕𰿱𐈠񞇏󧃐񝸖𳁬󬛱𥻱𭷳􃼐񁠾𚺝􁓮󹬏𡴱𑺿𠜑󪅠򢤙𺁡󙴝𜁰󟔤􂄾򟿝􊼰񡓷󵁢񏳿񥹒򱀑𲀟񏰀𒁐򑈳􏺯򾧑񈀰򟼂𝂀򰰬󠃐񃈯𶅢񿯰𪾒񁓾𠳍󲜖􄂮񐛝𷢏󀧶𣾌򿃴󳃛󓆼􎴻󿷑󥎢󀐨𷶃򜣺𦼕𡴖􊋄􀳸󴒞򍼘󳺄񢔁􌁣󢓵󖼀񑯸󻽕򀌡󹈲󰐈𘳢񿈄𑆮򝰮񓻊𻗣􎁀񱷸󨋼𽘟󆗏𐕿󯐌򉳚󭠛󺣁󏮿񨅄񙠞󃦻󬳒򠤅򷄧􎉀񩊁򳼣􌁟󛞅𰄡󝌉󔛐𬀡𙌱𒿸􆂰񯬴񄅃𒠱󤄠󞧒𨪲󬛯𢸭𰃽􃰮󱼥𱅀񞧺􂴑򻌐􎼜񀛺򦺲򯿦𪷮񜟼󼀾󝫠𔴯񜳪𕾪󏣌󾹞󏗋𑆿󕫎𡄠𰤈񆸠󓨛󄐝򻿜󰉋󲦶󨸋򱘪􀌌󾨽񓾒򢸏󩉟񒟩𢆒񡀬𘄜򍐘𚄟򕋋𩷏񾫾񆎾񟐛𙂀󒴚𭬋𡯩󏾁񰻯󧴡󑟭𥵡򰏸𫂁򢠍𘍀񰟺𕸞🃆􌺡򀣤𞂮𳇩񂃀󴣪🾍󠛶󮶡󜌢񁀬􏘜🈠𞘣𳾐򰿜𛼟򎣧𙀁򯳧𪏍󡋱󬶳𬸅𞺂󠠆𐴮򞨍􇄽򝋶󲤤򭿤𑀠󞃳𒇱񏄄񂧍񰽈񎳺𲨤󻹽􏠗󜿒󰼬𖮿􌲺𬲎󭏀󸬮𭿲𒂑󰠍󸄓񠰨󹿡򲇌𴹒򣛬񄽏󑧀󷆏񾼕𫯐󱗥󊀏󱿶󱺐򟗎􂺃򾨞񄑽􏠥𣽐񍖼𽊿񍶘񅁭񎬒񛉾򞜐󼱿𳗟𢾌𪈘𓃬󑀒񡁝𒓧󯲂򓬸𒋍񞇊񁶽򎳢􊸐𯛸󥦎󢷨𩤠񡠌󧳠𬾤򺼽𚄎􏁜򚰧􉆮񘮙󜲮𑃧󺇴𠜻󉼞񲯵􍃑򃽃𣻍󯸾𽼒򐺳󡀀𠛑𩍼񓐟𓁀𸋹񉟟򿘗𞋯񢰕󉾼󞇋󮒼򮤦󼎑񿠱󁃀􀰻􉎬񱧣𬀣񿟞󴽢󟦅𱎰񀿧𿽰񏀐𥬬򝀎𥶿񱌘󜿠󝿑󏃔󟨞򶁱񆏺𣍵񪿣𦮪򯫍𑹟🻤🽭􎌈󨁢򠄍𺒲񖓬𘪔󜌻􇨀򂷋󲢢񂻳񙂦񟈭񍽏󳓧𓄏𯯶󅷰𫣤􎈮񈦰󅸯󿉏󫽞𡨨󩾽򐰁󓮢𵬺󵉂𯫯󟋎𮟨󒳀𿫇𚈜򰀇󧅌󮃰𡃒򽻿􁼿󔃑𐰜񄜝𑶭򑿹􈾍𐄮󷂗𒦬𻶃𝰝􋁏򒨯𢰠􁇵🈒󽄏𒃐󎧜𪳀񝀎󨈠󩤣𠶀򐋓􃺎𰈃𓅿𮳮􈀟󰃋񃸞򰌀𑶱񭫍򚁁򠴁񆮾񐧴𡂮󔔲􄱂򱋨𒈰󺣒𜷂򟯭񄼀񼻻𩄎򁟵𩎒𡄙󲺬􍛘񔋊񿯊󐒌𬞩𨲣񙿹􌻎􏿠𿉟󿈍򶏄𐗔󪿀𮸃𭽳򐻷𿏭𿌰􁽰𻫶򏊞򱘴𡵟󿯻󈳜򢴥􉼐򴧽򶿐򝰶󹂹󏔯񙬜􌾁𢲤򙏸􄁾󉳿􋾀񁘖񥁱󎚍𼉑򭀖󋉍򱏓𞆓񎣹􆽎򱝑𚂼򝰣􌺡򏜁𘌰𒜠􃶁𐸽񇎓񞻯񅂂󏫃󻼈􁈚𢾒󡷩󚀟񟯮𝽜򌫂􋅻򎣭򭸢𑣣𹀁񒌪񉹰񯱇񒻓𼋽􏻟󛏘򏂛𰷲𶺾򙏷󊼞񐫾􅷠𐕞󟶂􌀓􋁱񮬍𛆳򲗕󊻢𐔴𤷲󖇽񊂰򎗌􆴜񀃒𲙀򂐴𿼟󑈎󻸭񞡀𵀠𱛎񬭁󲦶𿻱򾋰󳱭󞇅񅽏𐸞𖆼𱼍𮯟󢳯󶺱𼜙􇻯𐯬󷾁𽓨􎄟𦌟􆻎񐇏􆶳񽃰􉃢򲩀𮂁򄜨󕆏󟄼𡒏􎪫🁐򮔃𸈾󏫶𒸐󋏺𯍟򮣞𪏾󀘑𛹮󱔄𑇂󭫶𩯢򜯚񅿡񲺪󦶀󏫥񏹰󽋦𡴫򄄇𗂡򻁏󋱀񮷗𞍑󲷩󲻟񠠅󮳬󺈅𒲭񀤃𗼚񑰏􇼪𿘘𧁾󞄋𪽢󐴀𐻿󾗙𕆑򣗺󏼏󐜧𒎰󀁢񠏹񮰥𙱪󽒽𔓈𢹪𾉀󄱍𩹁񠋳󳾏񟃵𺠕󎣁󂩜򈆴🤰󎈊򛑀񾓾􀉋񮤓𽉑𠯴󹍿򿔭􊼀󯰃􈽑򯼼󻃟񢜎𺃿􂴣𕄠󽴻􅳐򮘏𵬈󧯬􉶓򤔈𫣽󿚭򜌍󳃝􏅦򧾴򪊌򀤎񐳂񸶄񟄧􈄰𽾢󀺻𷆠𢃳󯊒󞏭󩃏򲀱񐍐󰜋񯊯񔉀󈁓􁣆󬌝𬌻𥃑񲥧􇼰񰤩𴌡򟼡𽂐򿸂󔸽𐴢􋆐󾖶􏼠􋄯𭄒򭿵󌅱𿣹𘃢񞣌󳷟󭓲􌇏󟼏􎐝򱜋􍋟󡫘􊀣󞼧񛉍򀘀􈃑񣠩𡶞𽟽𔼿񲣎󳃏𒃛𠄰󏟦󲀱򡱄􌆀󰌜󲂼񡄐􂹢񿐔𐾣𰻊𥜠󐘁񍂠𽻳𠸮񝛮𮾳񎓔𥂮󡟽񕐝򌸯𢴝󰯡񨾏󳣙􆊛񲙅󶾫󣬙􈋮񯌧󂅳򃷫􃧡񏿞𕍂򰗔􉄁񁴐𦀰񸇮􈩻󑼠󾂏󛴫󥅣󀷻󨹻񮮦𔵑󐣥񅲿𫻤󨂱񾢽𐳰񽃊󱬟󭐰􋻰򰌧񃽏򿌚󠅡񣬴󿄐򾈞𲄡𠷵𴾽􅜦󺴯󁈔𑄎񒛸􃾁󠃚􅌒򴳠􏃟򿏋󴄟󰳬𠻀񰴩𜁬󰣥󭾂򏧡𑿍󀐈󸫐񚐇𕱑􎟪􂸡񱫄󬽫𠄈𓌭🬇􍄞򼶺󦐎񟿤𚹾𝼄􉰟򢣢𦆃𯴌􆁱񏟸𗇏򿣿󗳎򟃕󶻝🰐𘇰𠬭󫆤񐐰𣀁򜣥𙉽񱌜󚶀񳟟𱡯򟜻𲾱􏋰󆓠񓐽񐻱򯴤𓺚𭵂󖵌󰕚𫁿򲴗񆶴򒙮󸎲󠗳􆷍󳛐𙎂𾋼𫏞򟸕𧆲󑄻𶉣򄷻󥾄򡚛󝿦𠰊󰁱񛨓񘴴񆃶󼅽𐫺􀒯𳰁񅵍򠄁񠊫􁘆󫿡🰀");
static const Tensor<48,32> guard_v2(U"𐨗񃿏򄾓󸀳𯏰𸈟񏓢𚤾󩬀񳽥󘓃􁡺􆏭󃍯񏍀𗠾񌓜񣻴󘈣󽂟񐏽򝖊񎙟񫘾񙞜𳸥󨀃􋗲򥏾𺩸񎻊񮘾񲃚񳺦󽹃󬇸񋏹󯧅񎿳򔀿𔄣򃽣񭍳󪥈񗯛󥐓񏤝򠘿􅅝򳹹󝚃󸹈񄎾񬞣񋟜򖈻򐌗񃬧𹠣󁡗񕎲񠴡񋋗񡴻򭯊𳮪򿘃󍙧𸎷𠨙񋿒󱔻򖞤𳮉󢏓󅼰򘎻򅨂񋶗􅤻󢱶𓭑󿖃󍬱𩎴󶱼񋣬𡰻󯭲𓯲򫣃󈬺󁎺򾈄񋶻𨀻𨩘𣭸񄾳򲭵𿎶񇵪񋹿񰯱񎓤񃨇𾱽󁒁󓳴󃿳𧌭򵀓񄉰񺟆񞝂𐧝󨼌񁼊򦆕񲣏􎺏񍔱𦄎󐣾󹀾󏕿󉹡򰿁𭀍𿓝󿉿򐄭𖓐􁪫􎷞􏘤󲸝򩼶𑛎񠜔𣶡򑴪🂟򠄭𙊐󯋻𥾲𑐥𙼱󑨡􉻠򯬩􈹲񮆛󺀸𯿠򺦏򴮬󒶹󛬟𳮁񚞼𑲿񼜷񃀟򘇒󥲈𡷱񾟷􌒁􉂱𣎦󔠚𡯫򋑌󏸿񹐙񸺁𫚳񭫭󏇬񠼧􍈀򅓿𫇁𻰃􉄢񣇙񍏐𱰀󹸣򽧃𻾒𚯵󽾿񡃵𖻵񿒘𨰑󑏞𗂭񻴀𤾐񰄎𪾲󰌗󠿞򟠥𵂠򝤬󴰾𿙇𨴿󠄂󣻠򡋽𱘃􏀕𘑜󑛆𕉁񁖳󯺋𫅆𗿽󋴝󲁌􍁿𞑂򀇽􄅰󏏈󵴎򟤅􊎟󁜖򾼼򑔞𒊲򭎂𖁐󡐅񍹠𡓭󛇝񓘡𨽯񡜇񗈯񫄳𫂵󁃋󳹡񎸇󜷋􀏺񍸛򱇝􆸠𰼝󭞂󅯼󠍾󏍪󎶞𫥐󒚹󯃍􏴒򚛘󧦤񶲥𜽅򇰗𨊍𧼝񑚧򈄻񂈡􌳈򴈰𼷚𔺔𐬍񌏏򏋴񁸐򽯩󓷎󂘘𠬠񾼐󫺲󞊧􉽰𘄭󪂝񋗯𚁃򔈶񓆋򚼍񕳌󒬤𤶏󚓺򳸬󿾺󊿼񤵺󺄝󆲸񴳀򼌩񉎀񤧌𭑳𰪹򑲤󂓘򑂠򏋹􈩡󜗯󐳏񋴆󜫠󟏉󚄌󙃍󡯿𯊘𫁻򏓦󪹝񛰅􉷓񟖚󱽯􁔙𠹐󿸭𕿰񝫾󵅑𞼬𛷺񎐖􂾑󒀔𨆀񐐐񮺐򠇾􀉾󑓭񜽁𳼥􍷟򮫚󋶼򲰆􏿜򑗦𭄠󡬨󧲭󄤅𶷁򼯧󧐙𯌥󾀾񎋦𤅀󀛫󨽰񠠝񀿭򰔜󿸽󯛸󷆱󒀌𳋿􂐌𙁱򂃰𚆼󃗯𜙡󯭔񷅢𢨆􏃾񟬚􁏢񽈔󎍰􆼠󩒉󓧴󴮐󡿗󀿽􈸉𤑮񒞾󪏇􏋚򴅠󑑤𾇾񟈦󓙾󲏨𧌒񮌷󤇷𠬒󏂊󅱀񀎏񾇓󴼫񓌷󯱠󏼈󷹌񮛔𚥐񐲚􌾡𽤃󴼮񭌀𜫰󋢱񢷠􈆘򑯙񤒭򒠘𨄻򑻈𢰥򃏡􏈛񣶺𝲁𩂟񣄟𹋠󢟖󏆨𮑊󕴿򯄫󦘩𭿞󮵳􂑒񇏐񂇋𖂫򱜎🂴𽷻󞺟񒔜񕾐񏭉𙱠򯉎󰀸𼻆󨹟󎢿񡼒󊯌󤷞𱆙󹻚𯇷񆀓񪧥󦷟񏛂񄆟񄏍𾶀􋿵򑱼񿲰󫿏񽷷󓄀󿐆𵐡󒃺񛂣󝈡刅𬠝񵾭𒟬𳀯󾠇𨨠񰋣񃈎񑿪򷽾󾶾𑽼񰗯𜂍􀼎󤆢󏻻󳺞󂋥𒼡񌧺𣳠򭋵𷁲񑸴􉅌񃈉􈅿񦏖󢓁򫴞𬋐񅿚󿽂򱀂󳱰򎏱𝴱񀣋򏴓񁏝𥶬󑌑󨏁𲇆󼭀񾏸󵇰򃎬􊿴򈬁򏺰􌯱􈒀𺗍𑌋񟸆􁒯𠳰󳌺񼓾󾹑𱖻𵂊🫥🵍򏨆񄾮󼸍𜬎񂓻𹄳򿀘𠷀𝘢𬌿񀨦󷲰󭞮󾴰򑋝𒼢򢗥𦹰𮍇𳼯򱈙󔅸󼳭􈲎򢟵𰱏󼜄𞾀񟓵󾆠󯻹􃰍󠰣􇽂񞳷𴇱𭄚𞾿򿣺𜐒󡼽􃅰򰇶󺼏񅨦𜉑𭏳􉫿𠀁󰉤񏄠󟵠񰇾񅈱򌺁🸀񌣻􅲲򂠑𥀲񟼓𬿲򟏚󶼳򐣯񏆯󅀕𫏿􀄒𞄠򏤇񏽀𾛱󽑱𱀮􇇳󰣴𥃀񱛭𠾿󽘜􏉞򠠤𦸌򜳱󢈒񍂪󔂓􎁢󍁑󭇱񧃼𽄎񑋝񛋡󯅤򈇯𐸎򟴌𔠝􁌏𶋏񢌱󡾕𑰨󔋌񰴞򧼐𠫜󷀀򔋰􎽦󓿸𕁛󯰁𛾁𠷡󔇀🄕𤾫򲏲󭂯򤐞𡆟𰗾𝈀򴈍𶋾񐣟𣇠􀌦𬀢􎏉󸅂󁧝󅄽򀓑󨯽񰟯𗶙񬼚󱂰򠋳󢃰𮇣􎈎󯿍􀏀");
static const Tensor<32,48> guard_v3(U"𴕣򻶣򋯣󖳨񘯹񹝄󋀡񍮾􃉳􋼼󜰻󽧠𨰈򯾔󎘭𾎿𹞒󻸁󫋛􉟘󤯷𬭞󏽼􇊾򴧠𫺧󡊬𙋻󐯽򖚶󎵬𜈼񳡑񛽁򈢫󻥷󭯚󙊧󎘍𡆿󉶎󫳝𘢃󱡨󂯐񣰒󏷾񰍀󅌻򋽝󶶛􄄑򕯽􅑯󏸼󧲿񹆅𻾳񟗋􏔽񼯶󖎄񍠏􈞿񹇡𳲺󵢛󨤸򇯺񍘹󏼈󇚿񺇲𛾽󲨛􏴚𰏐񂇇񊠻򘰺󝌯񓯏񘷳󉝳򍎶񺪡񋉎򨬻󝐞򣭉񧘃󁷿𨏃񳤵񌐗󟌻𵬞􃮲򗳳󋢪򷎷񖪲񋅜򍰻񔦰𣲞󛩓󈘣󊎿񄒶񋪦񚌻񈼈􃯇򍩳󄳉􄎱򻏐񋩰󝬻󭑝񃮱𣞓󀿳󒎾𣢡񋼨򸼻򗰚񳮧񲘓󃖆򡎿񜩒񋵋󰌼𢟬򃬑􎯃󀥵󱎽򑷊񋄣󺔻񋼟񓮷􁶳󍁞􊎱񙖝񋮵򟰻󎱮󳯙𛿱𯏳􌷟󼴢𗭻󮄑󅷏񱗧𐆱򎘄𡆽񢛙󘼺󯂜􌸏󝫾󀂏􎴚𜂑󰔕􄿀􀐒􊺒񁧎󛻰񙺘󤆏󐄟􉸿򡜊񇂓򱧸񪴜𮂭􇾑𔧓𙱵𢫼𞎡𾘪𷄠񤔑󵃐򑰐𗆡򜒿𼈰󡏹󿷬󃀡𹇿򌜃􇃎񼸟񎳺󎟨򸁮󛤂󑋰򻃻󡀲󼟇𜁐񡴤񗟇􁜗𠄷񗽿񷶵򹢏􎠜񊳋񠟟𝼈􋫕񋺧𿚮򡆁𵉢𭄴򑸁򅥖򀐪򌓾򫒥򅐵󵳫򘄻𕠒𨇕󾉂򯯇񓒍򊸫򑣟󸇑𗠐򬊔󁩋󂎁򑮙񨆯򼵎🖁򜣋󬷎󦆎𼒨󠽑𾊠򑴬򢖼􈈸􁗇򖀰򟯻𙾰𐘈􍇿򀇰󹀰񾒿󜅞񀇹𝻯󠈓􉁂򰝁󄄚񾯔𛿢򐛶󯀠񿐃􎁟񭼊󽈏򀧻󧾠𯯹𓠜򛯙𓿠􀟈󐲻򰼧󫹰񨋱򹹬񌼚𝅽󽤀󂿍򠜊𕆐񠧫󮷯󀷿󇨩𛯃󾱽񚎢򬱾򍳙󼽳𑗝𤳿󙗊󡶞󯧔𫁟񄃢𫻎󯯜🂑񀰓𔸐񂠚𣂾񭏱􍈑󑈔𧃠򟀣󣄳񺪞􈾐򟠀𾾋񰇞􆷰񾗕𧺡򭓧󻹽󟐏􇢙򉯙󳶌򠗀󌳏𛟕󾀝򜇹򻉱񍿺󞬯񌯧󽃠򑔌󯅯𰇼􆷎򟃴󴷾󎸘𱇠񱨘𼊠񯼐􏿠򐴒󿦬𿣘󊴻􁤥𠶞𑜆󻼰𠟺𠀎񒧘󫸛񍯲󼸬򝃡󟈑󃈹򺳋򼼆𢆣񭌇󸫼񱃮񛻒񢫆󻱀񯠋𛱳𐄊󷐩𛞁򔠜򥟬򑠘𸇦􏵯𸎣򑠐򱜉𹠒򝢂􈠽𙟕󺼺󯢢𭺌𧿲񓠝󍼓򑯪񞎅𢼭󫾵򠩭򜪚󍯺񙒯􅺭󽎼𕌰􍻟󨹛󌆲𡵎󡮶𵱯𑌋󪌂񢌿𶵀􏴝𲽁򒌶􀴬𰕋񘑄񠄃𜄰񴣣򑯽򸆣𵯎􈄂𚅒򡼷𝄐񀳾𕈯󡸉𤈍򟳨󺷬󎇳򳪮򿃟󸻽򽟕􍟱𫔏󘸜򮿉򢼜󯰖􉊀𿜏𣄟񁣵󽺬𿟻𞾬򻓔󺩼񌷴󚹎򿃭𓾠򮹢󞷽񱿭󸷽𮟘􌆞󮌀🺡񒛇𹽓񲴩🇿󁘙󱸿񰟣󈠜򭻰􃆽򼧚􈂣󱐆񁘞󗧻򔭍󱜞􃎠򯸡􂽰𪬓󚱭𨆫𑼻򎳼􍿿񐹌񲽯󟳳񈒵񅖻󼦉󜄺򵩫򳝧󽬒󁞷𧽈𡇞𤽰𼟜󞯺󬻸󵷭񼧾򶫼󂋥󴹟򏓩􏄽󽯇𙪸򭿄󤱠񏇴𜾬򞜈𡂗򳵄򾟷􆟵񧵽󕑦񵑶􎲿󑴵𢡄򃷻򻗴𮂊󑇳𜈶󢋍󑳲򄯤򏃟𯗁𛺁汧𸁟󁤓󩂢񁣮󮁠󙲊𢽎􀃼󪱭񒍢𦎟󓜇󇁾𘄧􁆿󐤃󻅏𩤁󳃯򛫪􈵐󎿙󦹞򭗱󽲞򟷮􈻽򭫮𤱍񫋝𣂞򠳳󭵀񮡕󼲥𘇭𤅎󞄖󛴝򝿌𧾍񯴄􇸁𰹉𬁾򍛔𐀀𿃑󴼮򙗖󫓾􃜺􄿰󟣃𒶞󰬃􈇌󖔼񲀗񿣃𴿀򳑊򜠹􎉅񑕄󊪷󞾃𰃝󤁝𝂴𥠜󎜳𠱀𠂘𕶳󐄁􂹰󟘊󳀰񿴚𙀿񡬓𱼿󯏠􄆱𰴌𺱀􀬩󈹹󠄮􉅾񛹊𽱇򟇽񹟵񎕕񴙅򆘐􅎇𕌵񇜃񀧶𽌔𤄀󻴎𴎘񯒣𞨶𢓡򯋵񏷂𕘅𸇽򳧡􈆎򯷥󍶪򠛲𥂰󽐡񗋐񝟼󪷢񁸕𝰁񺾏񍤏𸄌񕄙󮋯𯈽򅧨𠆎𾼀󫿭󰓴𝿞􌓄򱀪񘆉𚥸𩗰򑣫􏻴􊽱􏟭𱻻򘏣𾀮򁛳􎂏𯳖𯵏𽎻󪹜󟗵󣵎񬦸󞀮󫷙󝱊򐓴󮲭􍯿􅺝􏨕󥀌󂃴󽃼􍳿􇿀񁟐𶪞񜼬򘆐󽤞𴹾𦙤񮑐񾏛󩛆򖥅󾪢󡜿򮺼𭭿񢊨𧽿𞆖𝬠");
struct Pre {float v[96],a[24],p[16],score;int id;};
inline float price(const float*p){return .42f*p[0]+.58f*p[1];}
inline void stateCode(const float*x,float*h){
    float tmp[192];activate(guard_s0,x,tmp);activate(guard_s1,tmp,h);
}
inline void preliminary(const float*h,Pre&p){
    float q[136],v[96];std::copy_n(h,40,q);std::copy_n(p.v,96,q+40);
    activate(guard_a0,q,v);activate(guard_a1,v,p.a);guard_a2.run<false>(p.a,p.p);
    p.score=price(p.p);
}
inline void evaluate(const float*h,const Pre&p,const float*r,const float*mean,const float*peak,float*out){
    float in[280]{},a[256],b[128],c[64],z[104],v[128],u[24];
    std::copy_n(h,40,in);std::copy_n(p.v,96,in+40);std::copy_n(p.a,24,in+136);std::copy_n(p.p,16,in+160);
    std::copy_n(h,40,z);
    for(int i=0;i<4;i++){
        std::copy_n(r+64*i,64,z+40);activate(guard_r0,z,v);activate(guard_r1,v,u);
        for(int j=0;j<24;j++){
            in[176+j]+=.25f*u[j];in[200+j]=i?std::min(in[200+j],u[j]):u[j];in[224+j]=i?std::max(in[224+j],u[j]):u[j];
        }
    }
    for(int j=0;j<16;j++){in[248+j]=p.p[j]-mean[j];in[264+j]=p.p[j]-peak[j];}
    activate(guard_v0,in,a);activate(guard_v1,a,b);activate(guard_v2,b,c);guard_v3.run<false>(c,out);
}
inline void pool(const Pre*pre,const int*idx,int n,float*m,float*v){
    std::fill_n(m,16,0.f);std::fill_n(v,16,-1.e5f);
    for(int i=0;i<n;i++)for(int j=0;j<16;j++){
        float a=pre[idx[i]].p[j];m[j]+=a;v[j]=std::max(v[j],a);
    }
    for(int j=0;j<16;j++)m[j]/=n;
}
static History hist;
}
// A joint action is a short feedback law. Neither the ball nor player assignments are frozen.
namespace d40 {
constexpr int SPAN=8;
inline MovePair steer(const State&s,const Options&o,int j){
    using namespace pin;
    auto&z=o.z;auto&t=o.path;
    if(j==0||emergency(s,t))return s.base;
    int c=t.carrier,h=std::clamp(t.control[c],0,16),mate=5-c;
    auto drift=[&](int i,int e){return z.p[i].at(e);};
    Q q=t.q[h],goal={0.,4000.},g=(goal-q).scale(1.);
    int f=t.pressed;
    // At a genuine intercept, preserve both integer acceleration searches.
    if(t.time[f]<=t.time[c]&&t.time[f]<=t.n&&t.time[c]>0)return s.base;
    auto gap=[&](int i,int k){return (drift(i,5)-drift(k,5)).len();};
    if(j>=4&&j<=7)f=gap(0,c)+gap(1,mate)<gap(1,c)+gap(0,mate)?0:1;
    int rear=z.p[0].p.x<z.p[1].p.x?0:1;
    MovePair m=s.base;
    for(int i=0;i<2;i++){
        auto&p=z.p[i];Q v=move(s.base,i);
        auto aim=[&](Q a,int k){return(a-p.at(k)).scale(40.);};
        auto front=drift(c,std::min(18,h+4))+(q-drift(c,h))*.62;
        auto outlet=drift(mate,7);
        auto attack=aim(front+g*360.,std::min(18,h+5));
        auto shadow=aim(outlet+(q-outlet).scale(390.)+(goal-outlet).scale(290.),7);
        auto strike=push(p,z.p[c],0,1);
        auto lock=push(p,z.p[mate],0,1);
        auto race=attackBall(z,t,i);
        if(j==1&&i==f)v=attack;
        if(j==2&&i!=f)v=shadow;
        if(j==3&&i==f)v=race;
        if(j==4)v=i==f?attack:shadow;
        if(j==5)v=i==f?strike:lock;
        if(j==6)v=i==f?race:shadow;
        if(j==7)v=i==f?attack:keeper(z,t,i,1150);
        if(j==8)v=i==rear?keeper(z,t,i,750):lock;
        if(j==9){
            double frac=i==rear?.32:.64;
            int sign=(((z.p[0].at(5)-goal).y*(q.x+1.)-(z.p[0].at(5)-goal).x*(q.y-4000.))>
                      ((z.p[1].at(5)-goal).y*(q.x+1.)-(z.p[1].at(5)-goal).x*(q.y-4000.)))?0:1;
            Q screen={clip(q.x*frac+160.,330.,3650.),4000.+clip((q.y-4000.)*frac+(sign==i?1:-1)*980.*(1.-frac),-1560.,1560.)};
            v=aim(screen,std::min(h+6,16));
        }
        auto a=roundedAccel({v.x,v.y});m.x[2*i]=int(a.x);m.x[2*i+1]=int(a.y);
    }
    return m;
}
inline void mark(float*x,int j){for(int i=0;i<10;i++)x[84+i]=float(i==j);}
}
namespace d41 {
struct Tempo {
    int last=-2,begin=0,score=0,opener=0,exchanges=0,prevKick=-1,startX=0;
    bool us=false,clean=true;
    kite::Pace pace[2];
    double zone=0.,movement=0.,ownPressure=0.;
    V lastBall{};
    void tick(const Frame&f){
        if(f.t!=last+1)*this=Tempo{};
        bool reset=restarting(f),them=f.p[2].cd==5||f.p[3].cd==5,ours=f.p[0].cd==5||f.p[1].cd==5;
        if(reset){
            if(last>=0&&clean&&f.scoreDiff-score==(opener?1:-1))pace[opener].add(f.t-begin);
            begin=f.t;score=f.scoreDiff;opener=f.p[0].p.x==5500;us=opener;clean=true;
            exchanges=0;prevKick=-1;startX=f.b.x;zone=movement=ownPressure=0.;
        }else{
            if(them){us=false;exchanges++;prevKick=f.t;if(opener)clean=false;}
            if(ours&&!opener)clean=false;
            zone=.94*zone+.06*double(f.b.x>5400);
            movement=.94*movement+.06*norm(f.b.pos()-lastBall)/400.;
            ownPressure=.94*ownPressure+.06*std::min(norm(f.b.pos()-f.p[0].p),norm(f.b.pos()-f.p[1].p))/2000.;
        }
        if(available(f.p[0],f.b)||available(f.p[1],f.b))us=true;
        last=f.t;lastBall=f.b.pos();
    }
    void encode(const Frame&f,float*x)const{
        int n=0;auto put=[&](double a){x[n++]=float(clip(a,-4.,4.));};
        for(auto&p:pace){put(std::min(1.,p.n/5.));put(p.q(.1,18)/24.);put(p.q(.25,24)/32.);put(p.q(.5,30)/40.);}
        put((f.t-begin)/80.);put(std::log1p(exchanges/4.));put(prevKick<0?-1.:(f.t-prevKick)/10.);
        put((f.b.x-startX)/4000.);put(zone);put(movement);put(ownPressure);put(clean);
    }
};
static Tempo tempo;
}
namespace value {
static const Tensor<40,16> layer0(U"󗪮񣲎򂍣󵴦𕏭󇷈󍘗󶪽𲇭𛵧󐛳󲸔񨯣󣆁񎄽𛈾󾽱򣳕򯪣󾉀𢏯󊨭񎷅𙎽񕒑󓷡񺴃󆞝򔏋󙠂񌥍񰠼󠊎󓭚􊹳󁪸􏎲𭎚񌗸򰼼󝀦񃳻􃺳򶴂򄏄񺳎񋅽𱬼񇎆󣩓񘞓򰀈𐽠񯠒􈇁𠘑􇄨󿂾𕽽􀐉𦴰􁼁󳏰𢞓񏀿𒔚􃺡𿜌􊹫󞲒𪁟򰘃𕄯򿗬𔹣񎣪󄷏񞬉𺾑񢗷󓀐𳌦𩡞񐄔􊿠򯔜𚼀񠫽𒹔󒴜󺷂󲤃􋀡񒣛𷩟򍃣􏀝򯣰𜷠򀇽󽁠𽴹􅉏𬼼󳾳򠈁𚬽􀀥𜷠𧽮𛆠󕴀򑂩򐨅񝅯󴛻󷉲🣸𢀐󒯭󼾌󡑁𔺱󳇛􎂰񰔩􉄰󁨌󕷡📽𰊝򍗚󱽵񰖇󤰟􂓹󊟽񐛍󯳘񖧴󴺍򑔤񂴭󑗶󻍽𭄢𝉞򐓵𖿐񱇬𒿿􎃿𐾝򒋰󾁟𾸪󳾎󠫓󣁝񱇯􎽟񀃸􌂟󠷾𕀟􏰦􋴟𗼫򑞇􏭃򭠖󿵿󚃟􍦥􆻎󣬁𯾼򏘀򥸁𲋸󸟸󜻭򏯸𭶁󮄍񚳷𞀐𯜆𠽁񱛿𬉀󓎗􊁐󀋱🁠񑼄󒇠󐦴򬿏󰀌𘼿񀄁𖁯𯫶𮎏򯤏𤻎񑠂󶁚󽰙𞰭𰌡􆻐򀰀􆋮򓼔𠀄𞌁􁺯󯨁􌀐񰃷􍀟🨹𚍽󿀁𢽿󄐌󒼐񱲁򨄡򮿿𱿱򯌟󾳠𰘊򛢿󁐇󪂲񁿱𳺝񂄐𥳭󰇸񟁐󒨼􏽯󽀄𓐳񴗱􈀟𯜏􏿯񐀈𡹟񋺘𭇱񿓱􅊟󱰌𛼞𒶆򾺑􏰚󹅡󏀈􂽞񲈝𾈞󐷳􆺰󿳺􂃿󎰚𜉬򡇩񅅏󠠐􆸱𽄅󴀠󸄃𑿞􂗹𞁳񠪱𒻠񞸆􎄏𽤷𡌀񁔙􊆂񢄉󄟰𭜼񠴏󁔕􄈿􈄂𥂖񐗥񇎝򯤃𐽎󯎨𖍋񀀀");
static const Tensor<16,6> layer1(U"􌬱򋵖񟧋󫼴񍯣򭽤󎔄񤬽򯫊𔃢򧇣󙰍򒏆򐙘񌉲񤨼򿓷򳰿򛔣󎮁򑠘𨄅􆸾𿏛𦅳򃜍𽙔􆝞񙚊󳹟񵏦𰏞󱹾񭟹􇻮󯴛񯸹􊻪􈽝󌻎󪶨񭔊𙵀񐛿𖁟󲚁󽂠񮧷󵳝򍗋􉂯񞏧􁁯򠘄􉁠𠐅􅿰񏰀");
inline void infer(const float*x,float*y){
alignas(32) float q0[16];
layer0.run<false>(x,q0);
layer1.run<true>(q0,y);
}
}
namespace compactDef::lean {
struct Option {
 Team a; float f[40]; int who=0;
};
inline Option assess(const Frame&s,Team a){
    Option o{};o.a=a;
    Frame q=s;q.scoreDiff=-q.scoreDiff;
    // Forecast the next eligible kick from the other side's perspective.
    ballStep(q.b);q.b.x=12000-q.b.x;q.b.vx=-q.b.vx;
    for(int j=0;j<4;j++){
        int k=j^2;
        auto&p=q.p[j];p=s.p[k];
        V u=k<2?V{double(a.a[k].ax),double(a.a[k].ay)}:roundedAccel(s.acc[j]);
        p.v=p.v+u;p.p=p.p+p.v;
        p.p.x=clip(12000.-p.p.x,300.,11700.);p.p.y=clip(p.p.y,300.,7700.);
        p.v={double(-int(p.v.x)*9/10),double(int(p.v.y)*9/10)};
        if(p.cd)--p.cd;
    }
    if(!available(q.p[0],q.b)&&!available(q.p[1],q.b))return o;
    Path path(q);danger::Map map(q,path);path.preview=&map;
    Shot b=shots(q,path);
    int n=0;
    auto add=[&](double x){o.f[n++]=float(clip(x,-4.,4.));};
    add(b.t);add(b.t*.1);add(b.guaranteed/120);add(b.reactive/200);
    add(b.k.x/800.);add(b.k.y/800.);
    add((q.b.x-8000.)/4000.);add((q.b.y-4000.)/4000.);
    add((q.b.vx)/800.);add(q.b.vy/800.);
    double closest=1e6,real=1e6;
    int eta=0;V loc{},delta{};
    auto r=q.b;r.vx=b.k.x;r.vy=b.k.y;
    for(int j=1;j<=std::min(b.t,18);j++){

        ballStep(r);
        for(int i=2;i<4;i++){
           auto&p=q.p[i];V u=r.pos()-path.center[i][j];
           double rad=j==b.t||p.cd>j?449:500;
           double d=norm(u)-tab.radius[j]-rad;
           if(d<closest){
              closest=d;eta=j;o.who=i-2;loc=r.pos();delta=u;
           }
           if(d>90||d<-240)continue;
           Q x{p.p.x,p.p.y},v{p.v.x,p.v.y},t{double(r.x),double(r.y)};
           for(int h=j;h>0;--h){
              auto z=rescue::drive(t-x-v*pin::tab.drift[h]);
              v=v+z;x=x+v;v={double(int(v.x)*9/10),double(int(v.y)*9/10)};
           }
           real=std::min(real,(t-x).len()-rad);
        }
    }
    add(closest/80);add(real/24);add(eta*.15);add(eta==b.t);add((12000-loc.x)/3000.);add((loc.y-4000.)/1200.);
    auto&p=q.p[2+o.who];
    add(delta.x/700);add(delta.y/700);add(p.v.x/300);add(p.v.y/300);
    add(available(q.p[0],q.b)||available(q.p[1],q.b));
    add(std::min(norm(q.b.pos()-q.p[0].p),norm(q.b.pos()-q.p[1].p))/500.);
    add(std::min(norm(q.b.pos()-q.p[2].p),norm(q.b.pos()-q.p[3].p))/1200.);
    add((q.p[2].p.x-q.p[3].p.x)/4000.);
    for(int j=2;j<4;j++){
        add(norm(q.b.pos()-q.p[j].p)/2500.);
        add((q.p[j].p.x-q.b.x)/2000.);
        add((q.p[j].p.y-q.b.y)/2000.);
        add(std::min(norm(q.p[j].p-q.p[0].p),norm(q.p[j].p-q.p[1].p))/900.);
    }
    add(s.age/50.);add(burst::drive.passed/6.);
    add(s.press[0]);add(s.press[1]);add(norm(s.acc[0])/40.);add(norm(s.acc[1])/40.);
    add(closest/12);add(b.guaranteed/15);
    return o;
}
inline Team change(const Frame&s,Team a,int id,int who){
    if(!id)return a;
    if(id==9||id==10){
        int i=1-who;
        V m=s.b.pos()+V{double(s.b.vx),double(s.b.vy)}-s.p[i].p-s.p[i].v*4.;
        if(id==10)m=V{-s.p[i].p.x,4000.-s.p[i].p.y};
        assign(a.a[i],roundedAccel(unit(m)*40.));
    }else{
        int k=(id-1)*16;auto v=tab.dir[k];assign(a.a[who],roundedAccel(v*40.));
    }
    return a;
}
inline Team tune(const Option&o,int k){
    int j=o.who,h=std::clamp(int(std::round(o.f[12]/.15)),1,18);
    Q d=Q{-o.f[16],o.f[17]}.scale(1.),p{-d.y,d.x};
    Team a=o.a;
    Q w{double(a.a[j].ax),double(a.a[j].ay)};
    double eta=pin::tab.drift[h+1];
    double gap=o.f[10]*80;
    double desire=pin::tab.reach[h]*(k==3?.93:.54);
    double m=clip(w.x*d.x+w.y*d.y+(gap-desire)/eta,-40.,40.);
    double turn=std::sqrt(1600.-m*m);
    double n=k==1?turn:k==2?-turn:clip(w.x*p.x+w.y*p.y,-turn,turn);
    Q u=d*m+p*n;
    assign(a.a[j],roundedAccel({u.x,u.y}));
    return a;
}

}
// One role commitment and one bank. Only the selected entry can change team state.
namespace d41 {
using namespace compactDef;
using d40::MovePair;
struct Offer {
    Team team{};
    int role=0;
    float prior=0,meta[28]{};
};
struct Bank {
    Offer item[10]{};
    int n=0;
    void add(const Offer&v){
        int at=0;
        while(at<n&&item[at].prior>=v.prior)++at;
        if(at>=10)return;
        for(int i=std::min(n,9);i>at;--i)item[i]=item[i-1];
        item[at]=v;n=std::min(10,n+1);
    }
    void close(){
        for(int i=0;i<n;i++)item[i].meta[27]=std::clamp(item[i].prior-item[0].prior,-2.f,0.f);
        for(int i=n;i<10;i++)item[i]=item[0];
    }
};
struct Commitment {
    int last=-2,role=0,next=0;
    void enter(const Frame&f){
        if(last+1!=f.t||f.age==0){*this=Commitment{};next=9;seq=Sequence{};}
        last=f.t;
    }
};
static Commitment plan;
inline Team flipTeam(Team t,bool flip){
    if(flip)for(auto&a:t.a){a.ay=-a.ay;a.ky=-a.ky;}
    return t;
}
inline MovePair moveOf(Team t,bool flip){
    MovePair v;for(int i=0;i<2;i++){v.x[2*i]=t.a[i].ax;v.x[2*i+1]=flip?-t.a[i].ay:t.a[i].ay;}return v;
}
// Walls and trapped balls have a different contact model from open play.
inline bool locked(const Frame&s,Team&out){
    if(corner.accept(s)){seq.railCount=seq.pins=0;seq.slide=seq.ram=false;out=corner.play(s);return true;}
    if(s.b.y<=260&&s.age>=12&&std::abs(s.b.vx)<=360&&norm(s.p[2].p-s.b.pos())<=680&&norm(s.p[3].p-s.b.pos())<=680){
        ++seq.railCount;seq.slide|=std::abs(s.b.vx)>65;
        if(seq.railCount>=5&&seq.slide){out=sideline(s);return true;}
    }else{seq.railCount=0;seq.slide=false;}
    auto w=pinChk(s);if(w.ok)++seq.pins;else{seq.pins=0;seq.ram=false;}
    if(seq.pins>=12){out=wedge(s,w,seq.ram);return true;}
    return false;
}
struct Formation {
    const Frame&f;const Pos&z;const Track&t;
    alignas(32)float x[192],read[64]{};
    Formation(const Frame&s,const Pos&p,const Track&r,bool vote):f(s),z(p),t(r){
        pin::see(z,t,x);if(vote)readNet::infer(x,read);
    }
    Offer body(int k,bool vote){
        Offer o;o.role=k;o.meta[k]=1;
        if(k==8||k==9)o.team=command(z,t,x,k==8?18:11);
        else if(k>=1&&k<=4)o.team=intercept::cover(f,z,t,k-1);
        else if(k==5||k==6)o.team=command(z,t,x,k==5?10:3);
        else{
            o.team=command(z,t,x,2);
            if(k==7){
                int rear=z.p[0].p.x<z.p[1].p.x?0:1;
                o.team.a[rear]=intercept::cover(f,z,t,0).a[rear];
            }
        }
        if(vote){
            int group=k<8?k:0;
            auto p=o.meta+10;
            for(int j=0;j<7;j++)p[j]=unified::prob(read[group*8+j]);
            p[7]=read[group*8+7];
            o.prior=.48f*p[0]+.09f*p[1]+.17f*p[2]+.17f*(.054f*p[3]+.23f*p[6])
                -1.55f*(.094f*p[4]+.047f*p[5])+.15f*p[7]+(k==plan.role?.005f:0.f)+(k==0?1.55f*p[0]:0.f);
            if(k>=8)o.prior-=.09f;
        }
        return o;
    }
};
inline float trapQuality(const compactDef::lean::Option&o){
    alignas(32)float z[6];value::infer(o.f,z);
    return .19f*unified::prob(z[1])+.49f*unified::prob(z[2])+.19f*unified::prob(z[3])+.13f*unified::prob(z[4])+.6f*z[5];
}
inline bool invitation(const Frame&s,const Pos&z,const Track&t){
    if(s.age<5||t.q[1].x>6900||t.goal==1||available(s.p[2],s.b)||available(s.p[3],s.b))return false;
    auto close=[&](int i){return(t.q[1]-z.p[i].at(1)).len();};
    return std::min(close(2),close(3))<=541&&std::min(close(0),close(1))>=550;
}
// These entries change only an acceleration. They compete with the ordinary route in the same bank.
inline void invite(const Frame&s,Offer origin,Bank&b){
    using namespace compactDef::lean;
    auto ref=assess(s,origin.team);if(!ref.f[0]||!ref.f[20])return;
    float reference=trapQuality(ref);auto focus=ref;double dist=1e10;
    for(int j=1;j<=16;j++){
        auto o=assess(s,j<=8?change(s,origin.team,j,ref.who):tune(j<13?ref:focus,(j-9)%4));
        if(j<=8&&o.f[0]&&std::abs(o.f[10])<dist){dist=std::abs(o.f[10]);focus=o;}
        if(!o.f[0]||o.f[11]>0||o.f[2]<=0)continue;
        Offer v=origin;v.team=o.a;float fit=trapQuality(o);
        v.meta[21]=1;v.meta[22]=fit;v.meta[23]=reference;v.meta[24]=o.f[10];v.meta[25]=o.f[11];
        v.prior+=fit-reference-.10f;
        if(!d40::same(moveOf(origin.team,false),moveOf(v.team,false)))b.add(v);
    }
}
static Bank bank;
static bool voting=false;

inline void compose(const Frame&s,const Pos&z,const Track&t){
    bool eligible=!burst::drive.closed&&s.age>=9&&s.age<37;
    if(!eligible)plan.role=0;
    voting=eligible&&s.age>=plan.next;
    if(voting)plan.next=s.age+(s.age<14?8:9);
    Formation h(s,z,t,voting);
    auto track=burst::forecast(s,z,t);
    auto possible=invitation(s,z,t);

    bank.n=0;
    for(int j=0;j<(voting?10:1);j++){
        Offer v=h.body(voting?j:plan.role,voting);
        v.meta[18]=track.weight[0];v.meta[19]=track.weight[1];v.meta[20]=burst::drive.index;
        v.meta[26]=voting;
        auto align=[&](int mask){
            Offer u=v;
            for(int k=0;k<2;k++)if(mask&(1<<k)){
                auto&m=u.team.a[k];double w=track.weight[k];
                if(w==1.)assign(m,roundedAccel(track.target[k]));
                else if(w>0.)assign(m,roundedAccel(unit(V{double(m.ax),double(m.ay)}*(1.-w)+track.target[k]*w)*40.));
            }
            u.team=rescue::tryCut(s,z,t,u.team);
            return u;
        };
        Offer normal=align(3);
        bank.add(normal);
        if(!voting&&(track.weight[0]||track.weight[1])){
            for(int mask:{0,1,2}){
                auto alt=align(mask);
                if(d40::same(moveOf(alt.team,false),moveOf(normal.team,false)))continue;
                bool duplicate=false;
                for(int i=0;i<bank.n;i++)duplicate|=d40::same(moveOf(alt.team,false),moveOf(bank.item[i].team,false));
                if(duplicate)continue;
                for(int p=0;p<2;p++)if(!(mask&(1<<p))){
                    alt.prior-=track.weight[p]>=1.? .34f:float(track.weight[p]*.12);
                    alt.meta[18+p]=0;
                }
                bank.add(alt);
            }
        }
    }
    // Evaluate the two best distinct stance proposals at a possible shot window.
    if(possible){
        Offer best=bank.item[0],second=bank.item[1];int n=bank.n;
        invite(s,best,bank);
        if(n>1&&!d40::same(moveOf(best.team,false),moveOf(second.team,false)))invite(s,second,bank);
    }
    bank.close();
}
}
namespace d41 {
using namespace d40;
static Frame observed;
static float threshold=0.025f;
static float frontThreshold=0.055f;
constexpr int control=7;



static int selected=0,keepUntil=-1;
struct Node42{
    int tick,age,left,diff,choice,action[10][4],remaining[3];
    float x[256],h[128],data[10][160];
};
// Project from the current defensive decision and public physics alone.
struct Search42{
    int id[3]{};
    float row[3][4][16]{};
    static float q(const Node42&n,int j){return .42f*n.data[j][112]+.58f*n.data[j][113];}
    static State state(const Node42&n){
        auto a=n.x;State s{};s.left=n.left;s.age=n.age;s.lead=n.diff;
        auto rounded=[](double z){return int(std::round(z));};
        s.b[0]=rounded((1.+a[0])*6000);s.b[1]=rounded((1.+a[1])*4000);
        s.b[2]=rounded(a[2]*800);s.b[3]=rounded(a[3]*800);
        for(int j=0;j<4;j++){
            auto p=s.p[j];auto u=a+8+11*j;
            p[0]=rounded((1.+u[0])*6000);p[1]=rounded((1.+u[1])*4000);
            p[2]=rounded(u[2]*340);p[3]=rounded(u[3]*340);p[4]=rounded(u[4]*5);
            if(j<2){s.a[j][0]=40*a[202+3*j];s.a[j][1]=40*a[203+3*j];s.a[j][2]=a[204+3*j];}
        }
        std::copy_n(n.action[0],4,s.base.x);
        return s;
    }
    // Each player can alter the next action after three ticks. Keep the projected reference
    // blended toward the current chase, without calling the stateful outer controller.
    static void forecast(State s,const Node42&n,int j,int arm,float*d){
        using namespace soccer;
        static const Game empty(Config{},0,0,false);
        Game g=empty;g.bx=s.b[0];g.by=s.b[1];g.bvx=s.b[2];g.bvy=s.b[3];
        for(int k=0;k<4;k++){
            auto p=s.p[k];g.px[k]=p[0];g.py[k]=p[1];g.pvx[k]=p[2];g.pvy[k]=p[3];g.cd[k]=p[4];
        }
        auto pos=[&](int k){return P{double(g.px[k]),double(g.py[k])};};
        auto vel=[&](int k){return P{double(g.pvx[k]),double(g.pvy[k])};};
        auto ball=[&](){return P{double(g.bx),double(g.by)};};
        auto hit=[&](int k){return !g.cd[k]&&(pos(k)-ball()).d2()<=250000.;};
        bool kicked=false;float capture=0;
        for(int h=0;h<3&&s.left>0;h++){
            Options o(s);Action a[4]{};MovePair m{};
            if(!h)std::copy_n(n.action[j],4,m.x);
            else m=steer(s,o,j);
            for(int i=0;i<2;i++)a[i]={m.x[2*i],m.x[2*i+1]};
            P b=ball(),v{double(g.bvx),double(g.bvy)};
            for(int k=2;k<4;k++){
                auto target=k==o.path.carrier?b+v*2.:P{std::max(450.,b.x-1800.),b.y>4000.?2350.:5650.};
                auto u=(target-pos(k)-vel(k)*2.).scale(40.);
                if(!arm)u=P{double(s.a[k-2][0]),double(s.a[k-2][1])}.cap(40.);
                a[k]={-int(u.x),int(u.y)};
                if(!kicked&&arm&&hit(k)){
                    P to=arm==1?P{-30.,b.y>4000.?3180.:4820.}:arm==2?pos(k)+vel(k)*4.+P{-1100.,b.y>4000.?-690.:690.}:pos(5-k)+vel(5-k)*4.;
                    auto z=(to-b).scale(arm==1?800.:std::clamp((to-b).len()/6.,arm==2?120.:220.,arm==2?480.:760.));
                    a[k].kx=-int(z.x);a[k].ky=int(z.y);kicked=true;
                }
            }
            int goal=g.step(a);--s.left;++s.age;
            if(goal>=0){d[0]=goal==1?-1:1;d[3]=d[4]=d[5]=d[0];return;}
            if((hit(0)||hit(1))&&!hit(2)&&!hit(3)){capture=1.;break;}
            s.b[0]=int(g.bx);s.b[1]=int(g.by);s.b[2]=int(g.bvx);s.b[3]=int(g.bvy);
            for(int k=0;k<4;k++){
                auto p=s.p[k];p[0]=g.px[k];p[1]=g.py[k];p[2]=g.pvx[k];p[3]=g.pvy[k];p[4]=g.cd[k];
            }
        }
        d[1]=capture;d[2]=float(kicked);
        if(capture||s.left<2){d[3]=d[4]=d[5]=capture*.24f;return;}
        Options o(s);
        if(o.path.goal==1){d[0]=-.65f;d[3]=d[4]=d[5]=-.65f;return;}
        Context ctx(s,o);float x[256],h[128];ctx.state(x);std::copy_n(n.x+240,16,x+240);
        x[248]+=.0375f;stateCode(x,h);
        Pre pre[10];int ids[10];MovePair list[10];
        for(int k=0;k<10;k++){
            list[k]=steer(s,o,k);ctx.action(list[k],pre[k].v);mark(pre[k].v,k);preliminary(h,pre[k]);ids[k]=k;
        }
        // All ten continuation programs compete, with the same payoff scale as the root.
        float avg[16],peak[16];pool(pre,ids,10,avg,peak);
        float best=-1e6f,sum=0,lo=1e6f;int which=0;
        for(int k=0;k<10;k++){
            float r[256],y[48];
            for(int l=0;l<4;l++)ctx.reaction(list[k],l,r+64*l);
            evaluate(h,pre[k],r,avg,peak,y);float u=price(y);
            if(k==0)d[3]=u;
            if(k==j)d[4]=u;
            if(u>best){
                which=k;best=u;
                d[11]=unified::prob(y[4]);d[12]=unified::prob(y[9]);
                d[13]=unified::prob(y[40])-unified::prob(y[42]);
            }
            sum+=u;lo=std::min(lo,u);
        }
        d[5]=best;d[6]=sum*.1f;d[7]=lo;d[8]=best-d[3];d[9]=best-d[4];d[10]=float(which==j);
        d[14]=std::min<double>(2.,o.path.time[o.path.pressed]*.1f);d[15]=std::min<double>(2.,o.path.time[o.path.carrier]*.1f);
    }
    void scan(const Node42&n){
        id[0]=n.choice;id[1]=0;int alt=-1;
        for(int k=1;k<10;k++)if(k!=n.choice&&std::memcmp(n.action[k],n.action[n.choice],16)
            &&std::memcmp(n.action[k],n.action[0],16)&&(alt<0||q(n,k)>q(n,alt)))alt=k;
        id[2]=alt<0?(n.choice==1?2:1):alt;
        auto s=state(n);
        for(int k=0;k<3;k++)for(int a=0;a<4;a++){if(allowance::used(7370))return;forecast(s,n,id[k],a,row[k][a]);}
    }
};

// Fit action advantages within a node. All branch features are public forecasts.
struct Advantage42 {
    const float* weights;
    int count=0;
    double score=0;
    void add(double v){score+=v*weights[count++];}
    void action(const float*u){
        for(int j=0;j<160;j++){
            bool logistic=(j>=98&&j<112)||j>=114;
            add(logistic?1./(1.+std::exp(-std::clamp(double(u[j]),-26.,26.))):u[j]);
        }
    }
    double finish(int width)const{if(count!=width)std::abort();return score;}
};
static const Table788<216> tablerootRead42(U"󪂈𛫐󥅻󊦞򀮳򂻦󊬽󚆻񦀫򋬗򛭋󌹒𛯈󢲘󊅈񃖻󫱼𓨔򐞋󇯃𵮾􀀝󌭔򭆻󓆐𳲷𫍃󒟇򤮫𿤯󉥩򔬻󻬈򻳃񄨻󆵜򅎾𭲗󌈁𕠺񎼼􋯱󇮛򿹝𷏏󅷿󊇩񎺻𱁕󫲑򪗋󚲫񌯋𧶣񋯭󷐹𞌏򫭚󶱣򶪓򂮤򨀔󋹗󀬻򪳐𛮢󏂓򦬻򮎦񂯆񋷆񴴼񦢨򛮚􉭫󃨚􅮼򫘡󌉄󫦻򫾟񻳭񆭃󅣋񧎳󑅥񌸻򺴺􌥘񻲂򘦻󎒥󑮦󐊣󋟜򕚼󕥐󓵭𞿫󊲦򺯍𾾏񋔄󫊻򛿧񛷝񔖫󠷮􎎭𐶪񋮲򰎻񛦉󳬥񉋛󛊺񛮿򫐰񋩙𩂻􋦀󓱖򹯳󝄯񊮔󈞄󌜃󮼺񙸿򻤺򹿛󀐬𫏁򂰍񋓏򤖻󝜐񛳍򠡣󔤻񰯁򭥼󋿮𼸻󒖿񃲛򮘓󛛜󊯎񤿱񈪢񂾻񖶂򻲤𹈃󢾁񶏃𸱯󌄅󱾽򃒉񓳄񄅻󂫻𯏀󪦮󌒴𚤼񒨰󋷲򨠋󥡦񢮿𒷬󋤛𓦻񷌛𓱜𷄓󠮰􎏄򰞅󌖮򷺼𻧗󻶹򉠓󟪢𲯀񟪦񌢽󸞸񍜤𓲈𝅻󘆒򄯏󶖉󌦿񴔽񌯦򃶝󟅃󧰦𸎰򽖘񈻲𝖻𔿛󳫢񺌛󞜉󎏃󩌓񌞹񆴻󑬤𛬦󥓛󅗚򨏏򑳖񌉯񻢽򰬺󓱫򟶋󓔍򥏋🄾񌓋򮐻󬚑񓵟󯥳󜬕􅏀񨨂񍧘񊖼󞰣񓶎󉗣󡱹󼎸򮧡󌈠󣪼𠋼񛯕񘋫󪽁񄯍􍡧񌨂𖲽񨞨򫭌􉑛󏹶󼎻򝭤󌋵󱾽𝪕񓶴񎏓󜞁󰏌𱙆񌈌󡴽𶋹򣷨𷛃򣫻򶯌󠍦󋔡򧈽򢞩񓷚򛖋󍫢򜎤𛺠񌶔𱞽񅩰򻰀𐀀𚪼񭯂􎎯񌃩󢆽􍻙񳳎򍃣󬷴򙮱򹰌񌰧󂸼𦝤􃶺򭩃󔩁󥏏󡈍󌔠󐌼𐀀𐂹򚄣󭷊򙏒𺐳񋊹󢘽𨜬𳲝򯈳󬙫񕏙󿌧񌆀􇒽􋓍񳭮򍀓󩎵󒏜򨫛󋓽𗄼􊽙򣮅򷗋󙆨𮏋𽧣񌣾񰌼񙗟񫬀");
static const auto&rootRead42=tablerootRead42.a;
static const Table788<246> tableleafRead42(U"򠐃򋦴𛩣󅢩𨎷񍔤񋲷𕢺񸊘򳰛󈵫򽈹񕏇񜣅󉝷򤬻𥣅𛪇𙥳󎎄𹮥򇴲󋂞󠜻𒆉􃱼񵙣󃑔򒎾􊇏󊯇󐠻󼔔񳰰򵼣󆒯񰏀􎾊񌧫񓘻󰉊񓯳񁀋󇽃򐎦򵜑񋉥𢐼𑃅񓲢񼇳󔶂󓯃󺊳񋶱𵺻򻷶󛰑񤍳򾈇󜮣𢤆񌓑󖄻򒷀񫨜󉻳󁕽󩮵𤄣󌡋񲎼󲰋𣮅򦄃󜹞򗮰󠚮񌁢񮄺񖷃񫲱򦊫󓋻󃎴𺒳󋲔𔨼􎠏񃮓𡭛򹞤򉏇𚆛󌍌򧴻򱰖񻲞󮈳󚩉򱏅󻲮󌡦򫸼򳖴𓩽򆧋󛙪𙯃򝓔񋸈񺼻𣸍򳯹񋄓󒬟񼮫򃮫󋖼򸒼򫍇𓲑񋈋󆒑󿎾𪍉񌗹󪖼𝹲󣱻񦶻󄲪񖯉񿲎󋯃󌊺󃮏󓪵񰐓󀤞򄮾񀠟񌩿󚞻𑺙񳦓𫧓󄿖򜮸򀦥󋙍񓔼򉙚򃦸𿉓󤰈𼏕󩂜񌙈󕮽񂋈򓰅񛲃󅔍󡏋𘨑󌙴񚠼􂈯񫰰󊳓󟱖𑏏򅱮󌣐򊂼󦆻𫲆򔓛󖱹񉯏򱘖󌠦󭎻𾎐𛰋򓊋󘬹񀯊񓔆󌚼򟚺򨜴𫲿񟯻󔰍􉮹񍇢󋼉𸎻􎹁󃯪󵢳󒆫򇏍𒽻󋺅𤶼󖵰򻵳򐙃򱤤𒏁􆊆񌍅񇸼񅈕񓱉𴯫󜀔󣮫򺔲񌘊􋴼򆟁𻱞򅡓󞯬򛯀􄞻󋌸𪶼򮿄򋵢𬘋󓃕𒯗󊬇񌣶򢮽󉕑􋱊󀢓󀝿񦏋򁈞󍮛󈎼򲄑󫬧򯵋󙆂𪎳󉑗󌤈󑚼𪔙񣦤󿍣󏊑𠮿󃨅񌦻𹆸񏗛񫧻񎴻򸡏񵮹񟌹󋯃󌊺񚸍𳭉񎡫󝤅󜎚򡍑󋪸󞎻𛥵򫭥򿣳󌨟񈯇񢫊񋲐󅆼򻖧𣰁󮽣󎟳򳎽񻔓󍱖󫦺🏠󓮺򦢃󆐍򖎾󣲐󊵠񤢼򾣴򋰦𴨳󝨈𨏋񐪂񌭄󬜻񉗒𻤿򢞃򷤏񼮰񙮕󋇄󤒻𷍯򣮟󒈛󝿔󛎦󎲸󋎞򃮻񉹳󋮥𔟛򦊍𿏌󌺇񋮠󝮻𤼝򣮥𐺻򼞑񸏊󟞌񌠘񞒻󃎝󃭦񟭃򤚭󑮩񔞋󋒀򋊻񢊪񓮼𿉛󂜐􍮰󪱓󋌸񇢻󙬽𓯒󌟓󝷕򈯇򬙡񋆡󼜻􏅲񋮓񌥋򽲻󆎷𴘘󊈐𡪼𹶏򻬩𬡛󍀜񉏆𩇸񋾅򜞻񓂶󋯳񩗛󆷦񮮽񺁜񌤋򱘼񴒯𻬀");
static const auto&leafRead42=tableleafRead42.a;
static Node42 parent42;
static int open42(const Node42&n){
    Search42 s{};s.scan(n);if(allowance::used(7370))return n.choice;double best=-1e10;int chosen=0;
    for(int i=0;i<3;i++){
        int k=s.id[i];auto& r=s.row[i];
        double floor=1e6,mean=0.;
        for(auto&z:r){
            double val=std::max(double(z[3]),double(z[5])-.025);
            mean+=.25*val;floor=std::min(floor,val);
        }
        double proxy=.75*mean+.25*floor;
        Advantage42 head{rootRead42};head.action(n.data[k]);
        for(int a=0;a<3;a++)head.add(a==i);
        for(int agg=0;agg<3;agg++)for(int q=0;q<16;q++){
            double v=agg==0?0.:agg==1?1e8:-1e8;
            for(auto&z:r)v=agg==0?v+.25*z[q]:agg==1?std::min(v,double(z[q])):std::max(v,double(z[q]));
            head.add(v);
        }
        for(auto&z:r)head.add(z[5]);
        head.add(proxy);
        double v=head.finish(216)+(i==0?.02:0.);
        if(v>best){best=v;chosen=k;}
    }
    return chosen;
}
static int continue42(const Node42&n,int prev){
    auto original=parent42.data[prev];
    double hi=-1e8,lo=1e8;
    for(int k=0;k<10;k++){
        double u=Search42::q(n,k);
        hi=std::max(u,hi);lo=std::min(u,lo);
    }
    double cond[]={std::clamp(double(n.x[192]),0.,1.),n.x[194],n.x[196],std::clamp(double(n.x[199]),0.,1.),
        std::clamp(double(n.x[200]),-1.,1.),double(prev==0),double(prev==9),Search42::q(parent42,prev),
        hi,lo,Search42::q(n,0),Search42::q(n,prev)};
    double best=-1e10;int chosen=0;
    for(int k=0;k<10;k++){
        Advantage42 head{leafRead42};auto u=n.data[k];head.action(u);
        double rot=0.,change=0.,peak=0.;
        for(int p=0;p<4;p++){double v=u[p]*original[p];rot+=v;head.add(v);}
        for(int p=0;p<4;p++){double v=std::abs(u[p]-original[p]);change+=v;peak=std::max(peak,v);head.add(v);}
        double flags[]={double(k==prev),double(k==0),double(peak<.012),std::abs(Search42::q(n,k)-Search42::q(n,0)),rot*.5,change*.25};
        for(auto y:flags)head.add(y);
        for(auto c:cond)for(auto y:flags)head.add(c*y);
        double v=head.finish(246)+(k==0?.025:0.);
        if(v>best){best=v;chosen=k;}
    }
    return chosen;
}

static Node42 node42;
static int start42=-1;
static bool spent42=false;
static int first42=-1;


static bool historyEnabled=true;
static float value41(const float*y,bool late){
    if(late){
        return price(y);
    }
    return .55f*price(y)+.45f*(unified::prob(y[11])+.25f*unified::prob(y[4])+.10f*unified::prob(y[5])-.13f*unified::prob(y[9]));
}
inline void start(const Frame&f){
    if(f.t!=tempo.last+1){start42=first42=-1;spent42=false;}
    observed=f;tempo.tick(f);hist.update(f);
    if(!tempo.us&&hist.age==0)keepUntil=-1;
    
}
static State root;
static MovePair menu[10];
inline int rank(const State&s,const Options&o,bool late){
    Context ctx(s,o);float x[256],h[128];ctx.state(x);
    if(historyEnabled)tempo.encode(observed,x+240);
    stateCode(x,h);
    if(late){
        node42.tick=observed.t;node42.age=s.age;node42.left=s.left;node42.diff=s.lead;
        std::copy_n(x,256,node42.x);std::copy_n(h,40,node42.h);
    }
    Pre pre[10];int ids[10];
    for(int i=0;i<10;i++){
        ids[i]=i;ctx.action(menu[i],pre[i].v);
        if(late)mark(pre[i].v,i);
        else std::copy_n(bank.item[i].meta,28,pre[i].v+68);
        preliminary(h,pre[i]);
    }
    float mean[16],peak[16];pool(pre,ids,10,mean,peak);
    float best=0;int win=0;
    for(int j=0;j<(late?10:bank.n);j++){
        float r[256],y[48];
        for(int k=0;k<4;k++)ctx.reaction(menu[j],k,r+64*k);
        evaluate(h,pre[j],r,mean,peak,y);
        if(late){
            std::copy_n(menu[j].x,4,node42.action[j]);
            auto p=node42.data[j];
            std::copy_n(pre[j].v,96,p);std::copy_n(pre[j].p,16,p+96);std::copy_n(y,48,p+112);
        }
        float v=value41(y,late);
        if(!late)v+=.52f*bank.item[j].meta[27];
        if(!j)best=v+(late?threshold:frontThreshold);
        else if(v>best){best=v;win=j;}
    }

    return win;
}
inline Team finish(const Frame&f,Team ref){
    if(!(control&1)||f.left>105||f.left<2||std::abs(f.scoreDiff)>1){keepUntil=-1;return ref;}
    auto state=hist.snap(observed,flipTeam(ref,f.flip));
    Options o(state);
    if(emergency(state,o.path)){keepUntil=-1;return ref;}
    if(f.t>=keepUntil){
        if(spent42||(start42>=0&&(f.t!=start42+3||state.age<3)))return ref;
        for(int j=0;j<10;j++)menu[j]=steer(state,o,j);
        selected=rank(state,o,true);keepUntil=f.t+3;
        node42.choice=selected;
        if(start42<0){
            if(selected){
                start42=f.t;
                parent42=node42;if(!allowance::used(4800))selected=open42(node42);
                first42=selected;
            }
        }else{
            spent42=true;
            selected=continue42(node42,first42);
        }
    }
    return flipTeam(team(steer(state,o,selected)),f.flip);
}
inline Team defend(const Frame&f){
    auto z=compactDef::position(f);Track t(z);
    if(f.t!=plan.last+1||!f.age)keepUntil=-1;
    plan.enter(f);
    Team lock{};
    if(locked(f,lock)){keepUntil=-1;return lock;}
    if(f.age>=9&&f.left<=72&&f.scoreDiff>=0&&(seq.seated||!contain(f,z,t,50,7400,1350,2,0))){
        seq.seated=true;return finish(f,intercept::cover(f,z,t,4));
    }
    if(hunt::state.active())return finish(f,rescue::tryCut(f,z,t,hunt::rush(f,z,t)));
    compose(f,z,t);
    int chosen=0;
    if(bank.n>1&&!emergency(hist.snap(observed,bank.item[0].team),t)){
        root=hist.snap(observed,flipTeam(bank.item[0].team,f.flip));
        for(int j=0;j<10;j++)menu[j]=moveOf(bank.item[j].team,f.flip);

        if((control&(f.left>440?4:2))&&f.left>105){
            Options o(root);chosen=rank(root,o,false);
        }
    }
    if(voting)plan.role=bank.item[chosen].role;
    return finish(f,bank.item[chosen].team);
}
}

// One offer per flight. Coordinates are expressed in the direction of attack.
// The plan stores its vertical direction before the canonical reflection.
namespace support822 {
constexpr int K=3,D=96;
struct Menu {float x[K][D]{};V a[K]{};bool valid[K]{};};
inline V accel(int mode,const Frame&s,int w,V q,double sign,int t){
    auto &u=s.p[w];
    if(mode==1){
        // Open a diagonal ahead of the receiver, including on the weak side.
        double ax=clip(24.+.004*(q.x-u.p.x)-.078*u.v.x,4.,34.);
        double y=-sign*32.;
        if((u.p.y+u.v.y*tab.drift[std::min(6,t)]-4000.)*sign< -1900.)y=sign*10.;
        return roundedAccel(unit({ax,y})*40.);
    }
    // Reverse the drift early enough to come through the inside channel.
    double x=clip(std::max(q.x+1300.,u.p.x+750.),3200.,10000.);
    V aim={x,4000.-sign*430.};
    V z=aim-u.p-u.v*tab.drift[std::min(12,t+4)];
    return roundedAccel(unit(z)*40.);
}
inline bool safe(const Frame&s,const Motion&a,int w,V z){
    Team c=a.team;assign(c.a[w],z);
    int goal=0;auto b=previewBall(s,c,goal);
    return !goal&&b.x==a.next.x&&b.y==a.next.y&&b.vx==a.next.vx&&b.vy==a.next.vy;
}
inline void encode(const Frame&s,const Motion&a,const Catch&f,int w,double sign,int k,Menu&m){
    V q=f.q;int t=f.t;auto &b=s.p[w];auto &r=s.p[1-w];V v=m.a[k];
    int n=0;auto put=[&](double z){m.x[k][n++]=float(clip(z,-3.,3.));};
    auto vec=[&](V z,double d){put(z.x/d);put(z.y*sign/d);};
    auto pos=[&](V z){put((z.x-6000.)/4200.);put((z.y-4000.)*sign/2700.);};
    auto rim=[](V z){return std::max(std::abs(z.x-6000.)/4000.,std::abs(z.y-4000.)/(4000.-std::abs(z.x-6000.)*.5));};
    auto coast=[](V z){return V{clip(z.x,300.,11700.),clip(z.y,300.,7700.)};};
    double left=s.left-t;
    put(left/160.);put(std::min(1.,left/60.));put(s.scoreDiff);put(t/9.);
    pos(q);pos(b.p);vec(b.v,230.);vec(r.v,230.);vec(r.p-q,2000.);vec(b.p-q,3000.);
    vec(s.b.pos()-q,3000.);vec({double(s.b.vx),double(s.b.vy)},650.);
    put(rim(q));put(rim(b.p));put(b.cd/5.);put(s.adaptive);
    int j=sq(s.p[2].p-b.p)<sq(s.p[3].p-b.p)?2:3;
    for(int e:{j,5-j}){
        auto&d=s.p[e];vec(d.p-b.p,2600.);vec(d.v-b.v,260.);vec(s.acc[e-2],32.);
        put(norm(d.p-b.p)/1700.);put(norm(d.p-q)/2400.);
    }
    vec(v,40.);vec(v-m.a[0],60.);put(k==0);put(k==1);put(k==2);
    // Short geometric sketches only. Targets use real downstream menus.
    Frame u=s;
    for(int h=1;h<=t;h++){
        int d=t+1-h;auto &z=u.p[w];V move=h==1||!k?v:accel(k,u,w,q,sign,d);
        z.v=z.v+move;z.p=coast(z.p+z.v);z.v=z.v*.9;
        if(h==std::max(1,t/2)||h==t){
            pos(z.p);vec(z.v,260.);vec(z.p-q,3600.);put(rim(z.p));put(norm(z.p-q)/4200.);
            put(std::max(0.,(z.p.y-4000.)*(q.y-4000.)/5500000.));
            put((std::max(z.p.x,q.x)-3400.)/3200.);
            put((z.p.x+z.v.x*tab.drift[4]-q.x)/2900.);
            for(int e:{j,5-j}){
                auto&d0=s.p[e];V def=coast(d0.p+d0.v*tab.drift[h]+s.acc[e-2]*(tab.act[h]*.42));
                V diff=z.p-def;V future=coast(z.p+z.v*tab.drift[4]);
                V line=future-q;
                double frac=clip(((def.x-q.x)*line.x+(def.y-q.y)*line.y)/(1.+sq(line)),0.,1.);
                put((norm(diff)-900.)/1250.);put((norm(future-def)-900.)/1700.);
                put((norm(q+line*frac-def)-550.)/1150.);put(frac);
                put(norm(def-q)/2100.);put(norm(diff+(z.v-d0.v)*2.)/1600.);
            }
        }
    }
    put(clip((left-12)/45.,0.,1.));put(rim(q)*rim(b.p));put((b.p.y-4000.)*sign/2600.);
}
static const Tensor<128,48> head0(U"𑮾󓽜󶇄𔂆𹏼𺝁󐃨󆬿𬄉񌃑󂽳􃉩𥐇򑝤񏙘󵃀𲡪󫿐𰂃􆋧򘏾򏏉󏫔𧴿񭴛􋺱򩓴𘂪򩏱􄡔񏑂񐠿𱧠򴁩󀯣􅆭󬐅򿽘󐣚󰍀𸱝򣽫򆻋􅒲񂰏𵒩񏦩􉵀𧡚𴂸𵥛󸌗􃏹񃼞󐬍𔖿󙔻񋾃񆦴𘅷񅏧󣲁񐇉󺧀򋎀󔃭􋕜𚫬𠐉󥙽񐫐􆙀򡻘𔁅𕁔𒅠󠏰󄍊񌂀򌬻𸞹󣯳񝽳󆃡򿎲􄤂񌘁􃄼񈮯񓬉񣉃󑨟𳏅𿫲񋺪򰰼󬜡񃱿󧁣󙊊𕏀𽸥񌳊󽀻񴒍𣬜𷼣󄑾𩏄񷌡񌹀򂀼󲪁󣳨󾌓󜍆𑏌򯼈񌄐󀐼󛮝򳯐􄍃󙧢󵎲𶜑񌍭􀀼𴍌󳬇𔼃󃑣񅏁򳟨񋪄񝠻𸟽񓮶򩴃󃞃񪏉󋓗񋣫򜌻󦤇򓳪򪇳󘎚󥎷󴺰񋞑򬼻򚾯􃭷򑵏򬂰򏬎󾦖󻺨𮘓󣃹󀎕𴸂򎣊򑰱𬺍򵥐򈇲򚅹𔿨󴹐󈆻󃠗􍼮𽲒񔓛𤟰𡮁𾟰񺑇󼔈򠴡򏼵𔌗򏍜񍚤󩸤󧁿󹟶🶁󭇍𴆮󙉛𬡙󝣮􁘨򏟹󟈲򑕲򧽐񮟾򠞁􅟈󍵩񇟳񣏲𑙅󧿲𻀜򸄷𝐗򰾏𚽈𡿭􁿰򂤈󿯎򯀒󻀿󡏬󴄝򎋜󊸻񮠥񖌏󀿝񃲂򂤿󫸼񛲊򭀏𒫏򮻝񠄗􇾿񝔄񏼯󝨶􍅏𡗹󜇢𰨎󰅰񃼨𗍑񞋦𢓢񱏢𚵾񎸆񄱐𮥽𑴽󔤅𸶤򅉃𵒏򑫝󡋤𛁍񂊒󎌇󉸮󮼽񄺀𲔬󺺮󣔅񅉟򳿎􇌐񿘆􃸿򟘒􆽱󍌇𔾮񰠍􌂠󟷨𓿀򏟜󺺎񐔌𰾮󰗾𰈃򳫠􏃯񟠨󪽾𠛻𘁟󏠙𑂏􏀀􅿑🬑􄽰񏣾􄂠󠤃𡃿򮬇􎷏󯳙𓂱򏛬󮅑󰫞󯂎󿔕􉺮𢷡􎼞𠋔󾺢񠌑񆀐򐻰󄴮򮯥􂂰󎃘􍼱񿔅𳁟񟄯𐵐򎧲𓻃𯼗󯂀󟗢󦿢𑠏𿾮󮷽񗃞􂐄󯆒򞃖󱂽񯬏󡃎򃌄􁌍󏨇󹹁񿧼󦽏𞗶񏃀󡔍􅹿𠈍𑀾򃧦􍂿󠰙𕻮򁛷񠁡𾐛󿇐񏓸􍅥񐣟􌼜񿜊􀌐񞣢􆻀񰄧􄁡򂈏􁇁􏳀󔰯𣜶񍾠򫨎􅷏򎤗􉿲񟠌𕂠񡫻𯿏󡏶󿁎󾨄􍼿􎬂􎆰𡷿𐁟񏳼𓂑󁘊𑷿񐼍𙷞񐸪𞽢񏌃󾀾񰌋󮋿𮏅𜆠𠴇𖻑񲌜󽀑󰰀𗅠񰴥󡻠󯇲𙄤񁴕𞀁񝼋𻁀򀟷􀿠񐜄􍃍󰛺􈻰􏜈𯿟񿧸𑀰𾷩􊼏􁨙􋷾󯜌𝉑󰘆􈾎򰯌󼿡򟤄𚄮􏸆􀹎򯜋𔅾𱧢􀿯񁳧𨄱򠘡𠾯򟓾􉁠񭣷󷿐񎘔𛑡󐰍􎼀🐄𹄎񛿚󫀯󿣪󷁯񐃙𧊮󀔚󦺰𾌙𣇟򿸇𥁏󐌃􎋂򠀮𔼮񝯭𑆑򤃵𙦌񿔖𠅿󎸜𥷐򡔴󯀟񐨪񓂽񎸊󈽡񠌝񇎰􀠑󭰚񟟙􌽯򎙖𠵐󁌊𱂿󏔃𷿮󂌕󿾟🸇𗼃򢀒󇱭󒩘𒴟񫧵𙹱𰈢𜴀򣯩𞉠󠬑󽉃􀜀𡉲򏤤𑀝򠄔󞃟󗨯𨂀󂏫􄈀𿛽𐹿񿃢󮥁􀎽𐽈𭪄򴫾򂷨󉅏򀎹󮌁񏷰󛠐񑛎󓴂񽉄󛰽𮜫𞁟򿟕򳪿􍃳􅽝񀨖􏂾򱐎􋵾򮣘󻽐󮓍󵂽򒟶􁲭񮜝𽾁󭳩󣽭󌯹󷮫𞏯􁵚򣄄󿊱񚿌󬮽򰳔𖗛񡓴󾭐𸛔􇀻򏁿𗄣񽔃􄴀񱮸𚀭򂏸󴧰􁓽򑷩󓴝𲱬񌓤󧿭󰁅𼲸𪔽򏀚򮣽񔫣򾷃򧠑񠅭񌉌󞵽𔽋󎗈񉻰𲏠𘶾񾘍􏸡𒼌􃄪񯫯􏈐𿜌𣄂񢌌󌹑򤨏󳽞󁧡􎿯𡊻􉲣􎴞󠧗􋼦񀼽󭖢񇹠񭏭򏞶񶫀𴃡򼬝󦷮񪄮󈫬󋶝򧍅򼗐󩷴𣙋򳏑𔠽󎃢񿈨𯈐󡰊𯄟񬶯󞶢񴠔󗊯򃬆𷲭񃥅񏇰򃛯󣃏𝤞󹷓򐋲𫋜񢩂򫿏񼻡𶻰󭈝𠸆󮈳𖿂񐓴𰿎󜯦𮻉񌿡󶼇򟛴򶲏񡛏򑬖򯗞󜅞򟛮𞸠񿬢𗼝񲨳𝿽򟐅𫼑𐧨𩼡󯔋𢆀򰬌􊀎󮫹􋀰󀘓𯿏򁇼󻳯򯴁􋿾򿃿󼽱򟓴􉅲󑛰󸸎󁈈𲅎񑠱􃋟󒏹󾂎򐴖󥇬𮗲􎀱򏏊􉈏🷛𞂠񰘐󹀀񐧸🁀򲈑𔄯􎫿􎼯𞷾􂈏񯔌则񟔁𯃟󐈍􋌁󿋸􃽡󡃾󼶰𐇪𕸯񁛛􌈎󮴃􅁞𰠁𙀟򝷫𔁮󒓼􋹎񯜂􆂡󐷮􇺾񱈗𚂱𐴑🸐𯀂𔼯󠯻􅅒񰷥􇼎󯤐𛾏󾸁􊼠󮻦􊆐󠜡𘄡򡬉🽯򏛼𞁎񏳨𥁁򐄍󫁿󀌋󹂏򐯻􀿟󾿛􈂰񽰖􏾒󂀕􊂄𮴘󳅎񮀈𕳟󢄵𸾘󮛜𛾠򮯼𕂰񮠇󱾮򿧽􏀞󒛰􈼐𠧶􆈂򿻷󳹱򴈨𝀿򠀈𒂾󟻸􋺾򠤀􅽏󐄍􉺠񿜡𠃞򎷓𑍁򠠢񅁒񱧫󶀎󑏟𒵿𭰒􄀰򯐒𣿿񠳴􆁏𯗷󿄑񁬬􎕟󑜗𚄁𠠐􃀂𐳻𜈟򏴓􎁾񑓨􍂠񟃻􀿿񠈉𛿒󟋽󱻰𠣱􅼁𰜧𔀍𐟒𖳏󂏶𬃠񰏏𝴰񿯸𚆎𱓾𒆀󁃯󻅡򠀆􃽡񡧯󬿎򏼊𠾐𿜋􋄰󰿔𘻡򯀈􉂠񎯳𪿾񝰂􈄀򮇵􇄞􀗞󸻰񠗻􋾐飢𒼝񞿢󺾱𰋶􁻯񐴄𒈡񯧬𜂽򍋵􉲁􏯯𛽿񿷢𔀿󑌍𻏏𐷱􋂁𠳼􉀏󠳯􄁰򱻬󮿿𯯫𜂰󀇡󦌰𿰑􁿟󀀍𧿀󯯻󿽠󏓱𖾀󐛮𕽟񡨃􏶱𰨒􆻰󀟟𫽿𾄃𖻂𩅅𚈏򿀌𲃡򾳹𢁀󂤺􍿟𿜌􀽑񑫸􈀿󠳖󼺰􏓴󳏯񐼐󵻐񎬮𛹱񏛦𓇏󾛼𿿟󏘑􍺐򑴕󬀮􁐑󮀐􀬀𢄯򢨍􃺀򁗧𲾐񑗾𞼿񠓮𠃠󞃶󾀟򡿛𛄮𠫼􃁯񠇾􀀾񞜁􋂰򢄓􆉡򮗽𗸠񒌢𞆿򟿷𳴰򠏦𗾯𲣞𕻰򐟾𒇂򟴍􍇀񰄉𧄏󑓜𓽰򥗧􁾏󞤄𙼠🿵𙄀􂌠𲺾񰄍􏄮񀠄𫿲򡯽􋇿󿨣􃾀񑰯𫅢𡷸􉷏򠨤𷆿򐬊󠽠񐨇𡷣񎧫􇉭󿄬𕹱𯏥􈾰𿀇𬴎򠟴󷁠󰀦𭁞񰀆𧂍򮃳􊽡𲔈󫄏𱀡𿋮񠨑𖀡򞫿󽾠񀸒􇿐󠗯𒷰񏧯𙁑󐗼𑾱񽻶𶿿򡔚􂺿񰳹􎾝񞄐𕹭򩝃󾀎󰗔𞂢󏃰𨈠򄳰󽼰𰔟𗃁􃛵𶼝򝊸𚾫򟋴𖴲􏰀􁮡򣣿𤄯􂠀𱀑񰛳𷀿򠠏􉳏򾘨𨿡򯗿󸵿󽓶𤽂񾴳𡾂񿟳𢃟񊳻𗃯򱇧𘐐򏬈􀽎󀠑􇻁񭸏󵀞󰄂𕅰򏧬􍾀򠛩󵻯𿈌𯿭􀓹𣂱𡨁𝺀󀄦󏽯񏿸𓁿󟔓􃹝󽗨🀀󿐪􈷽򾜤󢅳񁿭񆃏򐧮𖴰񿿋󺃯򿋰􋼂򮘡𡅞񝸒𨅋𿛪򯺀🫮󔺀󏨁󩿍𐐌𞁏𡳠󜰮󽊩𚼾򬳠􌁚󾨃􎓯򮷲𱃾򝌟􏽑򽼄𐀞񭀢󫾞򓠑󺀰򐜫􃉛𝇵񈷣𐃞򸴍򐏻𛄝𲗻􏷀񀤩𘅡􏇸𶰝󏸦𐀽󏟩𞇏񑣮𔃁񯸳󡭼􏇢󔈯񌲟𤷏񁯯􏉏򼻲􆻮򡣻𓉐𾫞𒁰𰯿􏿱󰟧􍸠򯼟𱀒𞫼𘂁񯼕􎃀𠣹􈅾󐸻𑀠񯳱􊁐񿗬𜹰𾛹􇀟󯸔􊾏󏐉􌂎󯏽􄾑򑗹󩿯򠰈𶄠򟴕􌂯󝐄𠾿񾼅𣃀񰧫𐿯󰐇􈂑񁄕𑿎󟧻􂿎󏋭𚾰🳫𑀏𠬛𛽿񟏽𖱟󰣰􅶱򁰏𔂀򱜀󾃿򠏼𔂐򢀈󷽐󮟤󧀭󰨍𕂭𠏻􇻲𡋺𪹁􁫟􏆞󟧩𴄡🬑󽅎􏄀𛾟򡸛􆁿󡷯𗁏󽿫󼈟􏛲􅺁𮜡𹋠򾡃𛋧􎖩𩂔󱀌󒰁򥏇𺶠򲇲􄃰𭛝󲃡񰘱𨕠󕋪񃱾񳏽𽁁𒀘𒸯𯈯𽽿򟴁𪂠񮟨􎂮򱋫􍄮񿌁󽃠񟓬󾄑𒀕🹐𿳸󺌀񟛻󼻐󿜂󬀏򭜄𧽐񿬋𞆟񰓭𲽯񀜐𗀠𠨊𡀟񟬇􍿮񿫙𓼀🳠􉽞󡄏𞿯󰔕􈾿񠨐𠁿򯧺𓁐񰗽𓂯񏄀􊾱񰏵𠀯񐨒𥄏🸎𙀒񏜊𐽏򱫸󿄐𞯺􌾡𠼋􌿠򐳷󾿯񠼁􀹰񮿴𖄿򎷻􋂱񀬖𒾾𡏽𛿿󟧷􀂟򒄚𐃡󏋮𣂑񰈉𶂀򍣾􉿡񏏷𜄀𒐝𐼯󁏺󶂿񟰈󼀾󾷼􏀿򐷻𤻁񛧣𭼽􍰃󹾂񝧷󯇬󮷃𬂠񀟬􄀬󿫶󹅬􎯈򾅯񡤇𞁠𿰫𿁻𯗾𢽯󡃺󯾐􁟲𖽐𿣻𝀏󟯹􇆀󟣻𰺍󎐛􅹞󞏰𴀁😍􈹠򏴕􆻟󀘢􇿿򡀀𕀯񯌎􊿾򟘊𣁟򾳸􉼁񲔀𞻐򰀒𣁾󀧷𗷢񯸆􇻡𐻬񂻎򢀇󾂏󾛿𥂯򐔍󜻞򐓩􎽯򐬘􂷯𰀘􇹝򿓩􌃢񏻑𢻀񑐊𭽰𐤉􏏍񟻯􋃠񑸃𓄠򐏞󶀠񀌝􊁞󞻿𒄝򏴕𧼳񁛴􃁑𽋺􊵟󰈀􆻉􄯶􊿑򎔒􄉐󽬊𞊢𡸅󸽡򁬌􋽁𮠅𛶍𿈑𡲐򱜁􈌏񮏸􁿡򠘋𴻒󯳼𤂿𿬏󹼐𰇊󠀞򱬅􋆑𿜦󭂞🠅𹺏𱃲󺁠񐳂𕁌􏰕󰽡񽃺񤀠𿯿􅀀򠣪󶅎𯷞𖺰𠇻𾃞􎃰𗂿񟇲􌺿󁔉􅸀𯀖𧉁򰘁􀆮󢋀󽴱󿰂𖁮󱀒􂸯𭔍􀂎򒃚󺻏𒣪􏏑󏌻𥲠񟟹󻂡񪷿􀀰򍗼󗆀󰈙𦺏򝛻𘬾򯆢􌺀񽗣󓷝񱖹𤀮򁟳󾽼𠮽򪼭򜘍󿾛򜺦󼱬🏯𶺁𐇱󹺞򾓑󱾽󿇤󼸭򯳖󜹾򿸃󽃝򲄑𵹌򍬆󗾡񾟞󠳎𯟻񘾢򀏬󜿑򡐅𬾾򯠖󻬐𱗙𒾠򮇷𖂑󭷵􋍎󢨕󙪎𯆯𡸚󌀔􅿁󰇫𰶭􀏭󶾑🷫𹃟𮨖􏀏󠯷􆇀򝈆󯃁򁀔􋅰񞨏􎄠󠻱󼇑򟷵𩸠󳰉𒾯🋶𖂏򮸌󥅯𐃸𗀠񁸈󹽎􀨃𐸾򿛬􀇑򏳐􌾐򡨟𮿐񀧼𔽞󀋼𐿯󯻹𛿠󏘂􈾰󠫿􊽀񠔏􋿟𐛵𗼿򞛽􃀠򠏻𒻮󁔎𘂾񿓧􇁞񐃼𣸟󠯿𐄏󿗧𝃏󿳼􊾿󐈝󼂀񟏧𗹯󐄌𞅏􏿻􆼏򠌑󱇁򱇽􇼠򠻽𐅯򑫸􈽟𞼉􃿀󀫶􊾐󾯴􂻎󿟮𞽰򰰂󾂽󱐚𣃁𺼲񊔢󀈓𹈠򲿽𔸜񮔤󺅰󐇺񂺡񑧞󔆍򄱣񦇗𐌬󫻄񟤄󸋮􁗶􉁰򳜩󵻀򏐤𫅟𞈄𔿑򮨆𢹏򠋨󽀮򾿿🁑󡜃󽿑򀃲𢁮𾛳𓀰򐳝􆻏񠟹󽀠󟣿𦿐󀴌􊀟󁠐𖾠󯣿􆄐🴂􍻐𭠑𣀁󐯽𚺐񐬕􅆯󱛹􉀰󠬆𝾿􁋵𕿿􀄆􁀏򠣺𔁱򐀍𑂟򁈎𖼀񯌅􃁿󠫶􉁠🛿𧂯񏗳𝂀𐠊𓅿򿧢􊼰񠓺􁿯񯛺𜂎󰌎󹀏􀀁𓹱񎿳𚁏񏿽􂼲򱌖𙄏󾸐🄠򰜢𑂬򯷷𓀿􎰐🃡򂋾𒿱𽇣􌼏򿿹𚺟󠘀𘃐󠛼􍽾𑍖􊿯񐳼󲊌򍘖𮆐󀈜󴋞􂓾􏁌􀟳𥽞𝾫󙉓񍿦𪁟𢼞𺂾🷶𥍡񟇖𝆯󰔚𗃀񻴪刟񰯱𯅟񡤺􌶞񠫊󧽽򟠕𭀍񿏻󲁢񰷻􋅑򠤋􃻰󐈆𢀟𡿱𑼮􏘂𐁾򟻸𔼱󠗵􏅰񰼃𪀎􏰄𒈏򰃺􊽠񅄆򍊮󴄽󤃳󏐩󁅥􀓤񡱐󘄕𲕎󳩒𰘔𽋤򫵍񡼲񩽕񆠀򽸞򬰯󟽩򙧗󴸰򿪻󟭎򝧗􇸽󍃵􊳏񮓚󿻟󋃬􄸝򎸅󨄿񾣈󻵀򰏚󷰫򾨃𖄿򂳮􁺀󀋱𜀟􂃽􎹾򯏻󼆏򐠉󳀰𐛤𤅐򏐝🹾򏬏󵁏𮇚𲾿󟷽𘅰񀓳󿾮󟔋𦈾􀷰𐼞󿌍𠂏󿯸􎽰𯃴𐂟𠨃𐁮򏇷𒆱𾘃􈾀󀧫𑁑􏸏𞀯񮧶𖃀񎟶􇀏򐏿𡂠󰳰𒁡򠜅􍽁񀀁𚁰𿘈𕁏򀴊󺺿򂈈𳸰񑌃𙊒󯳶􇄏𮔀𝀮󱤠󵻮򾣭󺀰񯀰𦷰𰀘􍃲򲫹𕺞󿴁󼂯𡋪𡼠🋺􆁱󞛵𖁰򞗽𡁐򠰍􀊾🤀󾄎򟴥􄾟󿸓􃃍󁏪󪱊򸣥𓵭󝤏􄍛󀛿􋇞𮉠󔿽󬌄𥀠򝣮𤌑񋞖𳂼򏄩􀸝􍠃򼧻󆽈𮰳𓨒𙽪󮸕𻉾򯌹󥸰󜥜𹾯򀬱𷑥󰤉󑂐𠃜񍃿􄫜𬚝񞦺􃳑􍤝𽃏󝴞𵹐󳔙󲉲򲨩𳆟𐼇󥻡򟇚󗵜򻐗􏆂񟟸𜄮񱛫󛳏􀈿񛅝󏬊񘺯𿈩􍃭󏀕𞷀񡨝𯉝򑫡𓀂𔨔󡴎𮼏􌃡񯧳𔺏򾃝􍼫򭟓󏲂𺤇􊎠񑀌񈹂򿴋𯞐󜨟󐭲򺧯🲯񏗩󺂽🋺𪁃򿸍𻽻󩗢񊑝󨠌𻹽𢔌􅷢򮓜𾹡񒌵􂒏󎼜𖂯􄀴򺫐􂵬𐹒򓓪󶾌𦔤񇀲񲤺􆙁𾔢􀆒􌼞񡓾󅤑𐹴𐻰󼆷𼇞𷂃񠀺󲄒𱉃󤁅󀗛󖪰򓫴􇗫󂥉􉴔򚯕󢇎𡏧񥄷򣔯𳂜􂘍򆠳􎭔񄈨󙓑󾪟𡃘𾭡󄨪󻛱񢸲򹈟𰿫񱇿🧗𱄉򂬝򷰍򱓕󣫲𥃇񠌿񗾧󵃳􂊳󽤢🶁𪾴󾖡󖃬򁆺󉆢򫫺𞺫򣌐󫸀𝤟󹕯𽛬𠮠񑤟󮸋򮆫􈸊񍿚𴂮򿓳🅨𯗳𝮃񠯑𐱽򰋤󨈰򾣱􎐀񣴙􈻑𮫵𓢬񮳺𢓻򽂉𽴽🌢󻺬𝂲󫬎󃲛𿓑󮊁󈰞򋟪󯻯򞭿𥌯򮟌󿳴񼁒𡉮򕯩􍘎󈄓􃼣􌛘𵽐🤪󼅄􌯥񎻋𑳺𱵰𒄎𗃋񒷷𱽭򟫹𹿲󐗢􁈣𿈉𥲞򂌘󵶾󿌴𢽿񠇽􅽊񡜑𖼢󎤻󦃻𰝈󩈬􌻃􋶱󴯨󙾒𱤓󠕒󼔇𛶮𫕖􏆳󮌐򩼛񭿾򛂟񟈉𚌰𑿿𢯑񓚸𖍯𠋟󘯅񬓗򵭾򼯗󐣱𒠿𭂱󭿪𕩨񞷰񋁰򄄯𖋮򡋋𜄾󟳪𰸑􀴗𖾯󏝊􊀂𠐷󷼿󀄞𷉠򠨙𴁟󒬖􊇎󑿗𙁳𑔙𙼾񾬗𨋟񀬋𨂾􁈜𝺿􀋺𔶏񁄛􅁿򏀥𒅿񱳫𝇯򠣞􉿀򁴄𙿐򾟱󺆠񎛬󿆾񁔚􅺾󀤎𷻾󡠗𺹯򏄋🀑񏰉𸼐𰃶󻂐󬤖🸯񲿤𡵠񀓐󹸝𬜡񅾀󁜚󴈿򻧵󆿝󽸝񇀀񹨖󆰡񻞮􌃾𒾕󾵲􅟼𺄱󣨄󽹿񾛎󢇏􀼅𼾏񢨃􂔮𲈌𷗿󞇱𨙲񅓢𫐯򞿦𕄟􂋹򎴱𥀱󕲐񃘊𣱶򃬬񊐑񿨴󢀡􌅿󹆡𠘘𷋽򢧰󙊒񃟻𒈐򢇮񉍞񵓒𣊐򮡅򫍮򒇖񁑔򆅇𰄲󤜕񊉴󙅃𙀜􏂿򠮬򑩜𛽻󣨼񲉂󵉭𘉃𒉙󿴆󍛱𽍑򃢶󠁓􋯱񃂡􎫘򁷅󯫼񬪡񯩃򏪀󴠅𞩐󰫠🃰󍬗󠉵𱣜𚧡􁐥𽴣𾔭𯿑򿘒􆾤𜬲󢶚󬳾򑤜𫿌󹛡𨄐􀆱񎷽𥺡򝠍􌂠󽿣􃹐񟷥􏾭󀔊􀇱񟄊󰄯𾻸𑵡􁤐󸹁𠛵𝁝󞴁􄄬񽗿񆶱򯬀􀵰񎘔󩹱𲜋𒾢񱼙􊾰󝬂󸈠󱯵𒴂򡫽󫺏🳚𵁏󏬂𪃿񞧨𣈐񟳾􏁿񟣶􊿿𽟭𧅯򿃪􇻀򠈊𩃯򾬊𞈡񍷱𑀏𽻺􋀰𮠂􏿲𿣑󼀑򿇳𒾐𠋕􌊯󒃧󫼏􁛻𔹳󠱔🂿󡘪𮸯񡔑📯񞈉󸺟򀀀");
static const Tensor<48,24> head1(U"𯰲󳹂񩻫󤯐𞯪𐊮񍐉󨐾󈵆񳺴򷘛󖋢񩏝􎋠󍵬􁮾􄟴󫻀󈙋󳪨򸯔򨉄񎱯𫦽𩐰򳸨󲂃󶸶𽏙𱙮񎼦𚘽򰛲􃻖𷼛󢏻񟏤󾛎񍝺𖰻󗗴𳯠񿌣󆶏򑎱𷐦񋩥񲜻𭻐񃮭󫔳󅛣𶎱𸨑񋶭󞨺񫻐򳭶𥄓󍁀𮎲򌼑񋺹󣄻򄜲񃯞򽅣󋰐𩎻򦨲񋑞񁈻𥔱𓮎񚼣򰝕򽎢򱯻𶒻𛰔񃇁򜙀󷱿󪷃򒟱󋳀򷒈󑴑󼑎򀿮𻱭񓠨󎌡񼴟󲹲􃍈𥄝򔜲􈶮򀋶𾊀𛣏𝶃񦎳🄪򯍡򬾌򼘯񇹏򪌟􅂖󰃜񋲌󏯚󲍴񤂁󔠚𣸤􁆋򽡏𺅎𲌦󯜀񂌧𸌡󱻽񚒽󔇰񑏚𳔎񋁖򯀾񇾳𳀥󀗄󤠴󭯀򬴠𽴓񻗻𣠐򌦁񸕛𭶇𼍱𢳭󺳂𰃵򰸮󃲾񕌓񀀘񀵒􋴑𠀲񅰃񼂡򀋅󹛞󏕙􍔵􌄿𡁴󒓩󮃔񴛏򙻛𭐵󇘰󆐑񇏣󲋎󨊁𳈙𗎲񨧣𚲐񝻽񴃵򲽝񧄵򾣛𫼽򊾰󸘑󐶞􉿻𮼍𩒡򠯱􌑕򀴍𣵢򟃗󶟳򢀱󱀔󀌝񇺺򪚛򔘏𞁄򹎃򱘼􀂘𮂲󅿄񠤟񇺖񲐮񙌤񑂹󎍅򓗱󞣼񯗳󍀝򣰆񪕠𹢱񸬖󼌩􉏛򢷦󿃰񘨮򏿓𰚱󽇙󥽐󯺵𠘂𒌪򞄂󱀻𭭕󧱷􂚝򀔋𠳊𜱿󽴗􊋍񫷈󷥀𓲝𤊢򎙏𙿡󁛝񫆟򤑠󋿱󀖁󼻃𽤜񕒔𔰲􂒹󢴏􃶐񷾿􁄭񝴽𣀎򲙟𤅡򂋣񈈽􇰨􎐒󄭉𦵲򴕿󲾰򛝬񈃅𲚉򯸆𿇏󎑪򭠕󠂊󂈚󧒃񑎫񄊃򂡟𡿝󳀽𗄜򚀁򾳪򓋼𽐤򒘥􁇍򎜩󲤡񀐓𩱭󺶵󮳃󺽑𾇐𠷰󏈭󥪧􆥸𯙑󯸡󰘐𺌬򏌧򢯯񉧶󿋂򢳫񞇳򰯵𢎜󞿓񱴀󟼲𽔚󳡒񕯍򡤇񀚣󂋸󟴯􋌥􌝡񂉪򵎅򍉎𧲰󲴝􂕡񻚧󂴏񢞤𥘃󣤅󬌱𣐀󢳤񖨬󣡐񼾔𲺒򮠲𠇦𿫸𷸉𡈩򑿟􄶌󽫟󈧣󤇪񠁄񄁃񄏵𰬠򰬣🇒𒇴󻦍򫴓𫹿󕅣𯊐󒧼򀬣󠃚􆎻󠢐򥈻􏷜👿𣤠𞟲񂖁󺍭򔭛𭷀𠣡𚻚󍢵󮻕񞙚񠲽𹄀􏻳񵄳󢮣􌆦󰿾𽨲𖔞񏀞򾅃𢕂𨋲򟑡󗁟򠦺򮙟򢹓𳉏򀴓󑋡򭋡𳖟󜦭􃸻񊪫󸃁񑛟񌍲򩡬󑁔򍌧𷐰󰢚򑫞񌃶󈇾񾱛𡽾甤𐬝򏃫񘎜󑗑򜅏󴏯񮄄󏇶𥂏𝃳󾱾񁴴󐺐𼸐𙏡􋩖񰌃򁋒󸜂񢪝򕍰󬾩򑖱񰀌򳸎񥛧𦂐񏎟􁽊󴎒񚕒􀓝𩉐񑋇񀧀񯽿󮔭񽼯󒊏󪭍𱃮􌤝􃸉𛰰򴈠󴠏𣍰񤟯󛿅󥭍򚞴󳖣𹠔򨾁󶣰򣇉󚼸𫩿󸃯󰆹󙭴񼃣󥸒󌋆𭺲񅬈򑐦񠱙򽑲𓔨𩿌񱓺𱖡򀹋𲑡󔼖𐍳􎇵􌸱󒴏󻢼񽌂񳅠򒸆񎊀𒡇񂾯𢷽𸋄򿯯󳴜𯵆󍓠󛀾􀹗󃴬𤳔񘶍񱓵򻳏󘾴𑬜𰋰󐴒󀁴񭬀");
static const Tensor<24,16> head2(U"𪞮򣰺򝿓󭟡񤯖󅏢󌄳𪶽񠕡󳴼󼃋󩦋񛏥𕈑񌝠󡦾􈑴񣲤󛢛󹤩󬯏񩧓󋤱󜞽񺢦񣴻񶲳򿉊񐎹򨵉񋎾񶈻𕍿𳪯𪏓󅜾񓎾񢸭񋄉󕌻񫫇𣮻𼠓󃜶񟎺򟭉񋎥󶰻񊡶򓬒𦔓󁃈𶆯𐣇񫝭񑐱𬸬󀼠񗅡𡠊􊲍򥑿򰪬򬤴򑠛򛳁񖕏񻯏󹵾񘄇򏀪󲨘𕾟򑼐𳺈𨄉𞀞񏀃𡀾񽜁񤳐򹫆󸾊񝭾𳆱򰄞𱉿󟘰􄍜򚣲򲼝񡧵𶡨𨇉󴵄򬲱񻭨𨆤𛟽򌗴󷿁𬔺󴬌񚳓󎏢𽾋𰉊򺛝􆉝򜚶󈊗􁦭󶎂󮀡򻾴􆀷򮱿򕬄򥪭󻼏񴑅򕶡󧼺񛭬򀭟󌴋𡄣󄁔򗲻󭒧񄔨𪞯󛾓󌃼򯰟񄨷𬭞􃅢󳷣󿰒򑭱𾂹󜱴򯒾󄾂񝠙𛑢󁔪󤿚򎿨񀐮𬓝𞼊𹈟𞅢𢊬󢈔򰰈񃙠𪯎𸏁򐤯𘴢񀨣񆶌񾋗򛼡󱴇􃭐𖠌򣵎򛫆󫩞򰃑􅨌񎉎𽗔񑯾𖈁򑡆񗊮󚻟𛄔񲻝󓧠򑬬𙬭􀫋𹲟􉂣󱷵󏦆񞆓򯝿𡹦򴛺𶑤󥏿򳵿𮃰򌁾󃄈򥸒􃿮񆮐");

inline float rating(const float*x,const float*ref, float*pred){
    float v[128];std::copy_n(x,96,v);
    static constexpr int ids[]={40,41,42,43,47,48,49,50,51,52,53,54,55,56,57,58,60,66,70,71,72,73,74,75,76,77,78,79,80,81,83,89};
    for(int i=0;i<32;i++)v[96+i]=x[ids[i]]-ref[ids[i]];
    alignas(32) float a[48],b[24],y[16];
    head0.run<false>(v,a);unified::activation235(a,48);
    head1.run<false>(a,b);unified::activation235(b,24);
    head2.run<false>(b,y);
    static constexpr float w[3][15]={{1.15f,.34f,.18f,.13f,-.28f,-.16f,.11f,.18f,.02f,.1f,.12f,.085f,.055f,-.025f,-.057f},{1.15f,.47f,.19f,.16f,-.18f,-.21f,.1f,.14f,.05f,.12f,.11f,.075f,.048f,-.016f,-.043f},{1.15f,.64f,.23f,.09f,-.095f,-.26f,.07f,.04f,.14f,.12f,.06f,.042f,.016f,-.003f,-.012f}};
    auto ease=[](float t){t=std::clamp(t,0.f,1.f);return t*t*(3.f-2.f*t);};
    float spare=x[0]*160.f-(6000.f-x[4]*4200.f)/735.f-(x[2]<-.5f?4.f:0.f);
    float early=ease((spare-21.f)/60.f),late=1.f-ease((spare-4.f)/23.f),val=0.f;
    for(int i=0;i<15;i++){
        float c=(1.f-late)*(early*w[0][i]+(1.f-early)*w[1][i])+late*w[2][i];
        pred[i]=unified::prob(y[i+1]);val+=c*pred[i];
    }
    pred[15]=y[0];
    return val;
}
inline int choose(const Frame&s,const Catch&f,const Menu&m){
    int best=0;float high=.065f;
    float pred[3][16]{},base=0.f;
    for(int k=0;k<K;k++){
        if(!m.valid[k])continue;
        float*p=pred[k];float val=rating(m.x[k],m.x[0],p);
        float total=.3f*p[15]+.7f*val;
        total+=.13f*p[10]+.095f*p[11]+.065f*p[12]-.11f*p[14]+.08f*p[7];
        if(!k){base=total;continue;}
        float* r=pred[0];float gain=total-base;
        if((p[1]<r[1]-.023f||p[6]<r[6]-.032f))continue;
        if(gain>high){high=gain;best=k;}
    }
    
    return best;
}

inline void run(const Frame&s,Memory&mem,Motion&a,const Catch&f){
    int w=1-f.who;if(w<0||w>1||f.t<1||f.t>16)return;
    auto &p=mem.off822;
    double orient=s.flip?-1.:1.;
    if(p.due!=mem.due||p.who!=w||p.last+1!=s.t){
        p={mem.due,w,s.t,0,0.};
        if(f.t<3||s.left-f.t<8||s.left>235||s.scoreDiff>0||s.scoreDiff< -1||
           sq(s.p[w].p-s.b.pos())<950.*950.)return;
        double sign=f.q.y>4000.?1.:f.q.y<4000.?-1.:(s.p[w].p.y>=4000.?1.:-1.);
        Menu m{};auto &b=a.team.a[w];m.a[0]={double(b.ax),double(b.ay)};m.valid[0]=true;
        for(int k=1;k<K;k++){
            m.a[k]=accel(k,s,w,f.q,sign,f.t);
            m.valid[k]=safe(s,a,w,m.a[k]);
        }
        if(!m.valid[1]&&!m.valid[2])return;
        for(int k=0;k<K;k++)encode(s,a,f,w,sign,k,m);
        p.sign=sign*orient;
        p.mode=choose(s,f,m);
        if(p.mode&&m.valid[p.mode])assign(b,m.a[p.mode]);else p.mode=0;
        return;
    }
    p.last=s.t;
    if(!p.mode||f.t==1)return;
    if(sq(s.p[w].p-s.b.pos())<970.*970.){p.mode=0;return;}
    V z=accel(p.mode,s,w,f.q,p.sign*orient,f.t);
    if(safe(s,a,w,z))assign(a.team.a[w],z);else p.mode=0;
}
}

template<class Policy>inline Team canonical(Frame s,Memory&mem,Policy&policy){
const bool reset=restarting(s);
const bool stolen=s.p[2].cd==5||s.p[3].cd==5;
if(mem.shotMode&&(reset||stolen||mem.shotEnd<=s.t||!matchesPlan(s,mem)||available(s.p[0],s.b)||available(s.p[1],s.b)))mem.shotMode=0;
if(reset||stolen||!matchesPlan(s,mem)||mem.due<=s.t){
mem.softEnd=-1;
mem.meet=0;
mem.receiver=-1;
mem.due=-1;
mem.valid=false;
}
if(reset||stolen){
mem.attack=reset&&!stolen&&s.p[0].p.x==5500;
mem.exchanges=0;mem.style200=0;mem.tap200=-1;
}
s.exchanges=mem.exchanges;
const bool canKick=available(s.p[0],s.b)||available(s.p[1],s.b);
if(canKick){
mem.attack=true;
}
kite::orbit=false;kite::selected=false;
if(!mem.valid)mem.control.run=0;
mem.control.watch(s,reset,stolen);
joint::enter(s,mem.follow,reset||stolen||!mem.attack);
Path path(s);
finale::live=mem.attack&&s.left<=100&&s.scoreDiff<=0;

if(!mem.attack){mem.tap200=-1;mem.style200=0;return d41::defend(s);}
if(canKick&&!available(s.p[2],s.b)&&!available(s.p[3],s.b)){
    auto result=unified::solve(s,path,mem,policy);
    arc::attack147=kite::selected=kite::orbit=false;
    return result;
}
Route r;
cold137=false;turnCount=-1; bool contested=available(s.p[2],s.b)||available(s.p[3],s.b);
arc::attack147=canKick&&!contested;
if(canKick&&contested){
mem.control.run=0;r=chooseRoute(s,path,policy);
}else if(!canKick&&mem.style200){
    kite::orbit=mem.valid&&mem.control.run==1;kite::runAt=-100;
}else if(!canKick&&mem.control.phase&&mem.control.phase!=2&&s.scoreDiff>=-1&&s.scoreDiff<=0){
        kite::orbit=mem.control.run?mem.control.run==1:mem.control.phase!=3;
        if(finale::live){mem.control.press=29;mem.control.safe=12;}
    }
Frame after=s;
if(r.kicks()){
after.b.vx=r.ball.k.x;
after.b.vy=r.ball.k.y;
after.p[r.kicker].cd=6;
}
Catch f=targetFor(after,path,r,mem);
if(r.intent==Intent::InFlight){
r.next=s.b;
ballStep(r.next,&r.walls);
r.banks=int(r.walls!=0);
r.ball.who=f.who;
r.ball.q=f.q;
r.ball.t=f.t;
}
Motion action=chooseMotion(s,after,r,f,policy);
if(r.intent==Intent::InFlight&&mem.receiver==f.who&&f.t==2&&mem.due==s.t+2&&s.p[f.who].cd==2){
    auto&p=s.p[f.who];auto&u=action.team.a[f.who];
    V aim=s.b.pos()+V{double(s.b.vx),double(s.b.vy)};
    V v=p.v+V{double(u.ax),double(u.ay)};
    auto coast=[](V v){return v+V{double(int(9*v.x)/10),double(int(9*v.y)/10)};};
    Ball z=action.next;
    if(sq(p.p+v-aim)<202500&&(ballStep(z)||sq(p.p+coast(v)-z.pos())>292681)){
        double best=1e8;
        for(int a=-40;a<=40;a++)for(int b=-40;b<=40;b++){
            if(a*a+b*b>1600)continue;
            V h{p.v.x+a,p.v.y+b},q=p.p+h;
            if(q.x<300||q.x>11700||q.y<300||q.y>7700||sq(q-aim)<202500)continue;
            double d=sq(p.p+coast(h)-f.q);
            if(d>290521||d<202500||sq(h-v)>=best)continue;
            bool clear=true;
            for(int j=0;j<4;j++)if(j!=f.who&&sq(q-s.p[j].p-s.p[j].v)<411000)clear=false;
            if(clear){best=sq(h-v);u.ax=a;u.ay=b;}
        }
        if(best<1e8){
            
            action.next=previewBall(s,action.team,action.goal);
        }
    }
}

if(canKick){mem.softEnd=-1;mem.meet=0;mem.style200=0;mem.tap200=-1;}
if(kite::orbit&&mem.follow.mode<10)mem.follow=SupportRun{};else joint::commit(s,mem.follow,r,f,action.team);
if(mem.shotMode&&!canKick){
    int moved=unified::clearance::act(s,action,mem.shotPlayer,mem.shotEnd-s.t,mem.shotMode);
    (void)moved;
}
if(!canKick&&mem.meet&&mem.receiver==f.who&&mem.valid&&mem.due==s.t+f.t){
    auto&command=action.team.a[f.who];
    V before{double(command.ax),double(command.ay)};
    V move=approach210::reception(s,f.who,f.t,f.q,r.next,before,mem.meet);
    assign(command,move);
    action.next=previewBall(s,action.team,action.goal);
}

if(!canKick&&r.intent==Intent::InFlight&&mem.valid&&f.who==mem.receiver&&f.t>=1&&f.t<=5&&mem.due==s.t+f.t
    &&!available(s.p[2],s.b)&&!available(s.p[3],s.b)){
    {int mode=14;
        if(protect216::protect(s,f.who,f.t,action.team,mode)){
            action.next=previewBall(s,action.team,action.goal);
        }
        
    }
}
if(r.kicks()){
++mem.exchanges;
mem.receiver=r.intent==Intent::Pass?f.who:-1;
mem.due=mem.receiver<0?-1:s.t+f.t;
}
if(mem.softEnd>s.t&&mem.softEnd==mem.due&&mem.valid&&!canKick&&!contested&&mem.receiver>=0){
    V a=mem.softA;if(s.flip)a.y=-a.y;
    assign(action.team.a[mem.receiver],a);
    action.next=previewBall(s,action.team,action.goal);
 }else mem.softEnd=-1;
if(!canKick&&!contested&&mem.valid&&mem.receiver==f.who&&(f.t==1||f.t==3))
    lead602::select604(s,mem,action,f);
if(!canKick&&!contested&&mem.valid&&mem.receiver==f.who&&mem.due==s.t+f.t&&mem.receiver>=0&&!mem.shotMode)
    support822::run(s,mem,action,f);
mem.valid=true;
mem.expected=action.next;
mem.flip=s.flip;
return action.team;
}
inline double verticalBasis(const Frame&s,int i){
double cues[]={s.b.y-s.p[i].p.y,
-s.p[i].v.y,
double(s.b.vy),
s.p[5-i].p.y-s.p[i].p.y,
s.p[0].p.y-s.p[i].p.y,
s.p[1].p.y-s.p[i].p.y,
s.p[5-i].v.y,
s.p[0].v.y,
s.p[1].v.y,
s.b.y-4000.};
for(double z:cues)
if(z!=0.)
return z>0.?1.:-1.;
return 0.;
}
constexpr int NDyn=54;
using DynRow=std::array<float,NDyn>;
inline DynRow dynState(const Frame&s,int actor,int receiver,V target,int eta,bool observedKick){
int mate=5-actor;
const auto&d=s.p[actor];
const auto&other=s.p[mate];
V b=s.b.pos();
double sign=verticalBasis(s,actor);
int nearest=sq(s.p[0].p-b)<=sq(s.p[1].p-b)?0:1;
DynRow f{};
int n=0;
auto put=[&](double v){f[n++]=float(clip(v,-4.,4.));};
put((b.x-8000.)/3000.);
put(sign*(b.y-4000.)/2300.);
put(s.b.vx/810.);
put(sign*s.b.vy/810.);
put((d.p.x-b.x)/2400.);
put(sign*(d.p.y-b.y)/2000.);
put(d.v.x/340.);
put(sign*d.v.y/340.);
put(s.acc[actor-2].x/40.);
put(sign*s.acc[actor-2].y/40.);
put(s.press[actor-2]);
put(d.cd/6.);
put((other.p.x-d.p.x)/3300.);
put(sign*(other.p.y-d.p.y)/2500.);
put(other.v.x/340.);
put(sign*other.v.y/340.);
put(s.acc[mate-2].x/40.);
put(sign*s.acc[mate-2].y/40.);
put(s.press[mate-2]);
put(other.cd/6.);
for(int i:{nearest,1-nearest}){
auto p=s.p[i];
put((p.p.x-d.p.x)/2900.);
put(sign*(p.p.y-d.p.y)/2300.);
put(p.v.x/340.);
put(sign*p.v.y/340.);
put(p.cd/6.);
put(i==receiver);
put(norm(p.p-b)/3100.);
}
put((target.x-b.x)/2200.);
put(sign*(target.y-b.y)/2000.);
put(eta/17.);
put(observedKick);
const auto&r=s.p[std::clamp(receiver,0,1)];
int t=std::clamp(eta,1,H);
V coast=d.p+d.v*tab.drift[t],own=r.p+r.v*tab.drift[t];
V goal={11550.,clip(4000.+.35*(target.y-4000.),3000.,5000.)};
for(V v:{target-coast,own-coast,goal-coast,b-d.p-d.v*3.}){
V u=unit(v);
put(u.x);
put(sign*u.y);
put(norm(v)/2400.);
}
put((norm(target-coast)-tab.radius[t])/900.);
put((norm(own-coast)-tab.radius[t])/900.);
put((norm(b-d.p)-norm(b-other.p))/2100.);
put(s.age/32.);
return f;
}
DR(modeW0, 1944, U"򬶩󙸑󊮦񈞭򙩥򠭴򕻜񛒮𓾟󿝯򔦖󢑾񨣲𱺤򷬄񎓣򿤉񒤁򔘧𕝳򦮎򶧌𛴯񲶧򆄖󁱹򚴊󁬃񦠸񠕯𴣓𗜕𵟝󇕤󜕜񘠎𬒐󀄧򶠞񲪧𕮽񜣣󉧋򚾍񖏺𙡡󰁐񃩹񦧅􈁓󧈰𷍘򱸆𧀰򅶾򹦜󝠼򫟹󄋗򼵘򠖄󾗜󒏝򥿜󁼘𙷗􀘯񰝌𾐦􄍰񚳍񊅿񫥯󴑠󎭳𭝛𰶴򱕄󉁥񭽆񔎚􅦟񔺷񐙺򘶯𞢑󤥔񀬒󺻭򾠡񠌎𾣡𐽒󞨧󼝮򡬝𮌟𺛒󑈢򑉏𛓀򀻰񗍡򹮅򻳣􇓣𭭋􎣪񬅬򳧂󵙥󆏾𨜰򙣠񌌫󾓱򺌘󔞶𛪻񶤩󜨕􁣠󄓥󈩕󶳄񸑕󪱄򔠔񥲨󻡞򿮓𨈥򫀬󭺂򔿌񜭐􃊁𚚿񉷧򐚑󌓹򾏨򇛭󿙸񈲡񰁘򶧐𛘕򋔼𣃩𸹮񹺙򶶎󩰣𫂮󰸽󭉾𣪔򽬟󞯸񎌂􈆲򋏌󧷯󒭓𫡩򗴶𖠑􃟤񣄳򧵉󵦮󵕳񤀑󝲎򬷰󌮠􆥭򇡜񫘀񙸼񽴌󆋨򨊾񥳞񚢬񫽆󀯃􆣾񏺹򛂩񿘨򦖰󩩷񝮅񏱂𼴑򝾶𨴩􌪲񥿸񏁿󹭣񷀌򰖛񽮦󛔠󤘨𧨠򆋣򃚗򨮶񑏴񊸄򁊯򬴰􎔩򱻴򘪬󱣯񴃋򸭧򓏿򭒼𛜸󷲷򎌛󩾜򪄇񷖨􀭽󻋧񺡏󌑼󺛷򤑸񲔜򉛳񜹇򞜈򕶵𗞀𝨏񨱂򥧷򺥻󑘳󖗜񱱛􉰳򍺭󭷁򓅴􂙥𸌨򹍣񄈈򦙹򺘠񚯚񜓉󛴑񩲇𳺑􇼜󡲸󳆱𚷣𔞅𐀵򶝢󹅗󓖂𰙊󮕑󇱁򬋯񡂏򋤀󁓓򹴒󗛠񹊇𞁃򿞈򖏞󌏹񐎫󘪸󙘳󨱌󳴓񴅘񚝚􉚙򯨴󠌐񉤔񓰀󦣱񢖁򘅅󓳁򜋊🣆𼮥𰊷򌔣򔺢򊏈󳿸𲽫𓠴򡾋񨉾񍄯񇛑񥧁򴘁񍱝󐟩󋝠󩀶𽏊򁴛𨹙󜲬𷒤󱤬󓲩򉻽𴩜𢈐􅄵𹱮򂋊򖈰𠴞𛂌񔄨􃱻󛥐𜍾򫌐񼈚񵳰󀁊󘍑񒏶󗔫񸉭𶠭򛣅򡴅򓞶򐲡󎐽񯸱񫸹󀉢􅨍󬱥򗳉𧞳𸒨񙃘򙴗񢭊򵈫🔜󫑂𖡓󃲨𱬒񷍵𥕦򿨨򽪥𡆛󒍦󿤵󞲐򕨴𻉳󌨍򜠷򹼄󠄘󱼂񤹻񉔚򈧂򂍳𺌺󇸧񁦺𹙀󡕼򿼍𰻤󩚞񒪢񩅂񱓪󓀐𼣨𰀋򳛣𼣄򸕲𣦆򝃢󍅏𦶍񨼚񭆗􈀲񥰰𚬄򹚛򇡰𸒺󘠅򥇴򡇣񵅈򞄌󼣽񆨤񜌾񸘂򻈨𳰈󂋹􃠕󰰂󗅭򜾢򡈛򕭃󴣭𧴃򬂼󣽘򸬨񟋵􃘰󖰹򞋰񁭒񤧐󑃗񫠀񐃪񉽑𚉧񫋧󨜻󀳈󑏟򜕑𶌡񆾳􆁤򫨁􄉛𕶇󎎘𻆺󲄐񾉀򥕩񭦋񿗼𚓦򗒑򾠁񶖢🬄𭁊򶭈񓯨𸨊񧒹󞥏𲏗𛃥񙜍񲒕񟓂򗡀񛎁𯐹󄐊󷔰󑲍􂮫򰴗򫓸􇲉񭺋򒼔񉝖񼆹񰝃򋁸𜠜񰗀󭁣񏄮󢐼󁔻󹒬򹱸񓊜񠭏𼎃򋫚񎏸󣳉򾏜򑿨򶏛񼽇𔒛𕉣򺯭𶷪񋶤򁣔򈛔󰂲򾙵񈕰󼎎󉲂񕰩򀂎𱈑𥂨򞵛󼁦򳜏񱉈󨬘񼜃𴠥𩍖񛊞򅔑𔵐񜫤񱴡򺢯񝔃񘮡򖳑𚅭򨳂񢽳񎤊󲩪񃰜𪗈򠝗􆂵񰊁򵾜󏠝򠁖󾙛򥾘𴋟򻜂󒨱󤰁򐴄𚸫񮃺𹕆񫛬𣞘󞎂򕆌򕮐󁢍񇓣򂨱𬳟򫙙𸞶󧟬󄵖𤐘􃍓􎼌𻦣𩣅󃋰𣗉򩝈񲾦󰸎󢸀𐰘򎖒򘩻𠤇󋛿򏮧𠹁򀅬𹟄󗢲𤓱򭁘􂖇󏈡𑆆򼫅𬹙񈠣򦴕󷉈𿳢󥁻󪐷򔭳𙫲򃊂񁍼🚷􇻢􀨅󙠠𸱵񂴍񆂳񒐒񠜣򼟹򖑬򗨣𶪺򵂔𻅦𾚡󕈀񵜱𙐁󪬭򖇅󃭌򞋟𭈏􊳝򪏂󅥫𼥵񌤂󝋩񤂆򦁸𜐃򉺯񤋰񍳹񠯹𬓝󻱙򓗀򢔒򞃼򵸳񆅆󗮭򌕻򸗃񜲀񅦥򴍊𣨓򻦶󨨤񩐐򗉋􃱹󴄱𔴔𜅾򗋅󗭎񮱤򸥮񵨆𐀝🛨񫆲򔋩󱒀󏧨򿭎𪐣򅎞񙴦򝱥󔆢򺍻񙦒񤡸񝰎𖣜󣋴􌣩񳧼򽕒񶑊𗶆󛔑󲋎𭍨󳣴񖣵񙭞󄒩򶎳񏗞򗔓𑨠񧳢󈚠򻸣󠻽򘔠񐼺󰠶򅂮𖋉􃰗򀭤򡹭򉴪󨲨񓖺񼬒󯩩򴈙󖣀򥬟𷪒򄓉򑨨򱱯񳰐󒠀󱙛񤃼񒕫󣘄񑍍𧮨𴡚𜢸򴵯񞪰󻝨󙱖𠢴󵞇󹘞󓈀󾢱򐃬򷿚𣽝񄞃񜴒򻫎򷄾񒊴򬭺􆿽󡚴󝔧񴄔󑝘򼲳򿦢󌮦񋃡󶖶𚛣񝐈񝞓򣾼𔿽𐙀򂰹𲃡񓕐򷌌󷍹𤲦򽍊󦠒􈑢񲆞𙗦򵫘񛮵򍑞󖯓󬥅򣍮􉮘󵳀𴈢𑏐𥐁󁹤񜺱󘫆󐌷󉸅𻕢󍜙𖚀􀿱򹇰񘲏񔮲򙦡𝜯𜍈𘨡񇢱򢧠򞓦󇛘񘋃񍢭𼀼񝄁󙃝򃶿󪶚󏱠􁴛󐙒􈁩󮾍􄭑󱥔𘌘𔠝𯎾򰖥񹲅𸫐񈎚񕐝𭴥򾃿󔉆󗍚􀎘򗅢𴔸𙠡򷧂򅐊󚬕𪙯񱑸𹀏󝪆񗒩򴒩𻂼񴟡𞙣񒀉󕔀򰥺񒩲󗺵𜠌򋹢𳒑򷾳󟕴􆟏򕞳򊇧󏰑񁵟󝾒򄜁🢳񈨗񁯥񖰷񩊱󐅴񷍵򀰮򬎔􏾃񋫛􌞟𭟷򤽡󤸝􌟦𽯟򩱜򥷚𮼲򬷧򘟴𱰪򁓃񿘥򵮟󚫰󞸀򝼰򿾉𽉝򍒂񹁐񾟾򤻪򖊷򛟿􀂜󳫎󎈞񐹗򮥅𩽜񠊝󙙹񦄩򖈈󰼞󩖎񾶜򾙽󠁤𨙑󦙤򄰌󽀄󤑂󐅬󮥞󪏦󤿉򼰨򊄋𰑶𬤵񟍏𳝓񢚎򈾡򍷌񧦗󑫑󞹻򢇀򔾌󣙬􁫤𵮭𥚲􁇨򶝣󗛠񱴜𱆀񼘾󸧉󔠤𺗈󦮑񝏍񁓒𜰏󩯠𭠄񨼙𯷋򑔵򰵴򶤛򟸏򼩊񆻅򆰭𰹘򶦣񱁚򎭸𓽂􂍿󞍼𒝍򪋦򤠀񡛼󰔝󱣡򴌖𔔫𱰯򅩐𗠽𷊂󫳒󴱈򴩴򔍂󝍹𥰩󑚇󀥖񸀠𙍢򞕱󃺔􅾬񄴅𺬔򬃃𰚄񿛟񕎰򙀇󡶞󇽪󲓴𛸷𺯟򞥢󫚀󴡥󰮲𰀋󃢂񘀴򹣶򐭐𠆑𾁓𴛂򑐋񁑰򒈠𑑭󵻋򪣊򈭼񮋡󨾠𭼪󚀗򂪥񌷓񄢣󛄉򯈛󿡔󱐰􁧗񄜠򼼏򖤾򞞓󽏻󾤖񘭺󗭋𛀊𜘦򁏹񦗋𰨪򨍩󫡽򢘲򐩒𜺻𔈇𹄾񐰸򜠤񜞩󩘦񒠚󤉝򛞗󭉉󀝦򈗽򚲞󶽂𠣕󒶰󢜕򑅙񜲌򚗈񄦄񢆘򝠚򧄧򑀒󐂤𢴍󝗰󍶬򠖘󢎃񼈬񰡞񥼔􆮤򀬀𔍩􉰈򆸎񨒌򔵛𐵌􁲝򀗝𰪀𪣼􈫓񱡾񂘲򵶖񾋁󦓺񍍏񤧨𝘫􊷕𡶗􇋻𾭷򉠐󢰼󵨐򈟦񁂃󴆢񻁙񈈰򤐯񈷝󈻷򡭑󄸳󅞐𐖙񜛉𫈁󣪌񏡜򠯤򕹖񐡭񁡗񦰪󐣼󩡅𕩴𢳙󆽏󤛝򞏃𬶧򭮬򈎃񁧙𩄒񬟡𿛅𣫐񖩉򷮒񚢢𷿩񋣕򘓲󷋥򣍳󡍍󚛐񅴐򉵴󪀐󀟪𹉮񛐻𛥢𐒚򴎪󠟭󖹐򮥭󒩙󼶆񿄕𮱵񷼑􉦊󳮀󋅰񥩩𔅀񤙎򑊩񿌡񙎮񜩧񠰝񐐖򆳻󃸊򥌟񫛼𽪫𒅑񒶔󐰁񢅺򜎇󰀿򫨅򘆨򗪋񌋫𕄗񥾪򹼒񑯸򝑂򂥣򳲜򑨗򴅥򓤤𺍀򤨅򰛏񕠜𨝖񬐟򓟩򏠌򦾁𢰏񝌆𒩝󛲆󩁩󐷠󸠪񒸌𢃅𣵒󴌨𼜑򝀂󠼡󉗝􁑎򦗹󔖗񻁒󀥝󯓔򸂽󘪷񷢥𪤀񽜸򦐝𜤨򝻸񃤻𹘒򞒻򲩺򪠩򹨁𲡧󤿼򚴖𱊬󋁒󕾤򕤄񖓄󡱞𛮱󇵤󰣸𖉢񃮰􊭣򹉄񛡌􈒖񌆡󟧰񵽲񢝁󏲨񸄙񾨯𖘆򸊪𦐩󌍽򥿏񷠡򐀀", 12, 0x1p-13f)
DR(modeB0, 36, U"񠙞🩒񆼓󜾩𽼎󤆰󳣑򏮰򃅖􁓟𛿨񑅻󉗁񕰽򮏊𝦐񻼓󮧌󖏅󴻏򓌢򰸘𰩭򯫘􋾴􂴙񘀿𻃀𐀀𐀀", 13, 0x1p-15f)
DR(modeW1, 864, U"󳡹񚊃𰴀򬕈𐙣򆡵񓌦񫑸𒒪󇬨󥚐𓕝𲙴򑆘򉵊񙨥򖢬󧌦򩘦󋉅󒼣󑠌󓚆񌷚𤁈𸠩򋓇񟙶􅑄񊙋𞆜򐌖𬾏񞖎𐁂𢦕򆦓󪋃򉨠񏾁󛷙𐻂𺀪򆣾򍙟𶰹􎧋𜩭񨁲𴭈񑷬񬘖񷑇򰈬񝰕𚢑񗐠񌘕򢰹򯬰񞓅󴨼𫤮󗷆񞂨𰊪𠼙񲩁󞗟𺡿񒤵򀵹񹳮򑸃򦛶𝡙򽳴򉨣򌪟񫘦𩄞񬁗򺛆𓠾𙧒󭵩򪩳󝟰򣹅񬽝񲕄򏶺񰀲󱴽񶆒񘠥󢯕𥑡𼵫𤧙𲼰񭫸򻲇񓇠񶦢󩰚󣊇񅙶󐫒𥄛񹮎񗙴򲨂񿊊󴼯񧀞󠝂󃿑񎥬𱬅򦱐򗭁󭗏񕮌򋧁𐺣򞪌򀌠󛸕󿽓򰞶񊨄񀫣𦁸񯱓󳄛򤃪򟦌򁾯􏾲򸬗򞢌𻿫𻞐򨒭򉍁𘦊򚰳𚍐𫏜񰊔񹤦󜞄򟾚󼏨򴟸𣸘󳓠󴞨򃂧򉌍󋁢󱌀򏩸󑐿􏿺󉦏񂱖򑠻򝾻򦬼򓁤𯵫󴥔󙦏󆟔򠴄򰷉򹧤􁃖󜽤􎭤񦾘􅙟󪑱󛰓󁼳􂙢󗵦󦛠񸊫𿲅󛩟򮐇􃉵􆚒񨞽򆣨򞑟򴡔𪼃󦄃󿈸򝳫񨻜򤳶񉂣򭂧𯲠򺱮򧄋񬐗􊒜󙵼񨀨򎮐򫔍𓄿刟􉢬񯉚򘤠񠒈򘱨񕳄󆭐񟐮񈆐󬧛𡕆򄞀𐕐񉝉񽗣񙠓󉺄񈄖񟜚𹵸򚃰󤐏񮈝𼘑򟴘󬁔򰬹󷢐񸩭󼉴񴾷񛃤򤰷񢦂󴉀󤒒𗦙󲝎񰻦򥫜𣱝񬘣􃈟񦜌𒫛󸂔󑥃񥑬񶡊򤭨򲍧񦼯񉶼񙡘񲰦򫧭𣫙󦄗򽈹󩡚񗟩򿆎򲍰􍟤󮍺񫹦󑳖𞑤󨖑򹔣􂷝𞂃񯤥𥕨񍚍񑨇􀿼򭠠񿳳򳠹󌌏򿆊􏠒􎥺򩔝񪐼񊸸󨌙򐥃򩳯񻃟󏜏񯾐򯱀󪬉򙂬񉵎󋅭񤶧󤑞򳉛󵊳𙽘􈵪󩍢󨝿𗴇󀌆򀀇񊒙󜌅񣹏򠀲򱨢򼑜򍩪𨔛𺊁񒇳񒑥𨻗񊵳𶤂󠗆񋣎󧸠􈇔􁈏񩴜򵅩󿍊򶘬𰜒󒅠𕥞󜈫򰙊𛆆񭝑󜡦򁍜񁠫󇹨􇴿񄹫󃸡𖥦񬩋󶸈񙋢򑱻𥚆󣉎𤇂򾙔󼟷𡾄򆼃򀔿񳙳𹶇𘕢𴝑𿓮󚙯󩥻󟱳𻫀񪎝񇗜𼩙񴭯󳙳󅬏𹻙񤣲𻰨񀍥󘚬𜥈񯙙񅼱񂂥񻰝򊮫񘠥򷋿𽤝񬿠􋦈򨦋𻀵򃖖򌑽󠬏𖻈𕇨󴟰򄩈񡂘񋤯򒐃򗷧񵄸𢃛󜌠񴢼𱜢󔖵򱝃񰈅񨕲򑄴󊲙󝛱󓶈񽊁󾏆򡲧򜮭𾵒񙴉򼬮􅑳񥘤񟐔񍤿񴬳򒝦𤱉𘺌𩜸񎧃𙔉󄾴򭧲󞆥򺤛񕄶򚵈󏩑󟳦񓘺𥉫񨴔򦣬񑅌􍲥򪠼󐟊򀵍󝃸𕋼󝔩𺓢􂜆󩤆򴣢񱤠󄠕󣕉򶪖񸇳򝻷🔀󙤐󞩨󯟙󞑀񤕪򪣮𩺟򞸕򘽠􊬼󯾿􏲕񢴀𬝜𢊂𴇂󾧃󝗘񼄙򄍅󺾰򂬅񏑈򿬀󄭈򯇷񢊡󲐄🯿򷧬􀕦󵑊󡒂򞟂𮴼𗶵򬂫񴁈񨒅񐵡𘙟􈠩򝃺񜰳򨐯󩵦󬽸񩡂򧇓􏋍𯀛򓋔񀗐󌋇򤽱򿯞򥦫񩌩𾐫􃞹򡬸󒉗󲆦󢛕𰨣󌖇򜩕򦑅񐃠񦋒󙳕򞙠𐀀𐀀", 11, 0x1p-12f)
DR(modeB1, 24, U"򞄁󖫼𒊢𐜓񸎛󖕣󕮟󅤔󢆣󒈎񑯨񭃒󘉓󮡚񍪺򙒗󪟄𔝹񐀀𐀀", 13, 0x1p-14f)
DR(modeW2, 384, U"򣞲𶥩𼌛򚋕𥅅񚟁𞿔󻠘񹦮󵬀𺋢􄄮񟯑򋉐􄉎񝿢𗮺򎷣𼽴󇰂񊯟𙃩򽱋􅩐󏢮󛍘𷢱򕙤񞷬󪩑񁤸󔘭򶴋򕚺򎞔򑅾󷲅򿫺𲋞񪲛񿴲񒋾򧹨󟃏𤀤󢉡𶡫򑦰􏯴󽈟򦅪򭿹򯓅󏾶򔫃󛼩𸋱񛒋򓔯􃾢򎽛󤭯󔱑𓹨񓧂󀓉򘠛򙦼򸘔񊨩򞩈򈤆򭓑񒖕򡦴󀇙𝞵򂚧򛙎🹐񁼁􅛫򛃏򗶓𭁏񚜸󄦟񁤎򩍀򰟘􅻦􀛜񢌾򱎥󷳽󪛐򫔈򐎧򻀦𸱅򞌛𘨲򹠀񋖐􅵧󡥶𤚪󁶷𧗜񑴨󼐮𭶜򈧪󉂙񇣡󹲮󟧀򭠁񣸘󇶭񣧾񁢴򎪐񼄶󢆺񨔠𖱁񔦻񙬙𗎠򺗀򡄲򛈲񂤷󥵳񵟃􋨊󋩄񜯡󛂒􆅸𽮣򜐡󐢫񖴼򸆊񟕪򣮻򴌴󐄽󳥘󄥶򰤆򈗇􏤓󏽶򿡅𹬿􄾮󂌑􌲯򚘌𵛢񊆱􇊌򾊨󓪡󺰾򽡅􍭡񜈣򊔐򅣢񔍓󼾨񤼏򔋿򖎑񒨔𝧋򧻌򋯣󀍰𞂓򡛂񊊩񁹒𼙵𲑉󲀯򬩘񁸼񦞷򗵖򝀈򅫠󧎉򺯸󣇆􎳡󤧁򜕵􂲀󞶥񅃻򚳡􁢑񓞡񚜃󆎫򽺤󚤟🉈󧳥𧲄񐴐򆘪񆑠󽁒󽣘𬗂􅢍򏎖󇸌󍗛󾹽񝶀򟇮򀪛𹍓񹿂񮍌񆖭𭭉񒼚󪕧򀦞񶥮𺔺𶔟󛍾𩖡񞺛󳘽󳾨򭼣󧓪򡰕񳁼񺥫󍲤򏥴󾬲𕻳񌨜􁶡𑭦򌝞𤉞󖣗󛊁𯝚󬫳񑤵􍍭򯉱򘥹񄗣󀜣񽯏𢷌󮡲򪏽񎶉󄀀𐀀", 12, 0x1p-14f)
DR(modeB2, 16, U"򭶉񡝱򉐥򩭈󕝐񑨯񯾶🎊󘁊񐍃򠿑񞒕󐀀𐀀", 13, 0x1p-15f)
inline std::array<float,16>modeAction(const DynRow&f){
std::array<float,36>a;
std::copy_n(modeB0,36,a.begin());
gemvAdd<54,36,false>(&f[0],modeW0,&a[0]);
for(float&x:a)
x=std::max(0.f,x);
std::array<float,24>b;
std::copy_n(modeB1,24,b.begin());
gemvAdd<36,24,false>(&a[0],modeW1,&b[0]);
for(float&x:b)
x=std::max(0.f,x);
std::array<float,16>o;
std::copy_n(modeB2,16,o.begin());
gemvAdd<24,16,false>(&b[0],modeW2,&o[0]);
return o;
}
inline void observeResponse(const Frame&f,Memory&m,bool fresh){
auto&h=m.opposition;
if(!fresh&&h.pending){
for(int j=0;j<2;++j){
const auto&p=f.p[j+2];
V a=p.v*(10./9.)-m.lastVel[j];
bool clean=sq(a)<43.5*43.5&&p.p.x>302&&p.p.x<11698&&p.p.y>302&&p.p.y<7698;
for(int i=0;i<4;++i)
if(i!=j+2&&sq(p.p-f.p[i].p)<632. *632.)
clean=false;
if(!clean)
continue;
h.mass=.948*h.mass+1.;
for(int k=0;k<4;++k){
double e=std::min(3.4,sq(a-h.forecast[j][k])/1600.);
h.loss[k]=.948*h.loss[k]+e;
}
}
}
h.pending=false;
}
inline void predictResponse(Frame s,Memory&m,const Team&a){
if(!m.attack)
return;
bool kick=false;
for(int i=0;i<2;++i)
if(a.a[i].kx||a.a[i].ky){
kick=true;
s.b.vx=a.a[i].kx;
s.b.vy=a.a[i].ky;
s.p[i].cd=6;
}
Path path(s);
auto catchAt=flight(s,path,m.receiver);
for(int j=0;j<2;++j){
double sign=verticalBasis(s,j+2);
auto features=dynState(s,j+2,catchAt.who,catchAt.q,catchAt.t,kick);
auto pred=modeAction(features);
for(int k=0;k<4;++k)
m.opposition.forecast[j][k]={pred[k*4]*40.,sign*pred[k*4+1]*40.};
}
m.opposition.pending=true;
}
inline double responseWeight(const ResponseMemory&h){
constexpr double prior[4]={.29,.17,.28,.26};
double prob[4],total=0.;
double lo=*std::min_element(h.loss,h.loss+4);
for(int k=0;k<4;++k){
prob[k]=prior[k]*std::exp(-1.65*(h.loss[k]-lo));
total+=prob[k];
}
double confidence=clip((1.35-lo/(h.mass+1.))/.8,.30,1.);
return confidence*prob[3]/total+(1.-confidence)*prior[3];
}
template<class Policy>inline Team decideWith(Frame s,Memory&mem,Policy&policy){
d41::start(s);
bool reset=restarting(s);
bool fresh=reset||s.t!=mem.lastTick+1;
compactDef::hunt::state.feed(s,reset);
compactDef::burst::drive.sync(s,reset);
observeResponse(s,mem,fresh);
s.adaptive=responseWeight(mem.opposition);
mem.age=fresh?0:mem.age+1;
s.age=mem.age;
for(int j=0;j<2;++j){
const Player&p=s.p[j+2];
V a=p.v*(10./9.)-mem.lastVel[j];
if(fresh){
mem.smooth[j]={};
mem.pressure[j]=0.;
}else if(sq(a)<49. *49.){
mem.smooth[j]=mem.smooth[j]*.48+a*.52;
V toBall=unit(s.b.pos()+V{double(s.b.vx),double(s.b.vy)}*2.-p.p-p.v*3.);
double press=(toBall.x*a.x+toBall.y*a.y)/40.;
mem.pressure[j]=.74*mem.pressure[j]+.26*press;
}
s.acc[j]=mem.smooth[j];
s.press[j]=mem.pressure[j];
mem.lastVel[j]=p.v;
}
mem.lastTick=s.t;
Frame observed=s;
double sign=0;
const double cues[]={s.b.y-4000.,double(s.b.vy),s.p[2].p.y-4000.,s.p[3].p.y-4000.,
s.p[0].p.y-4000.,s.p[1].p.y-4000.,s.p[2].v.y,s.p[3].v.y,
s.p[0].v.y,s.p[1].v.y};
for(double cue:cues)
if(cue!=0){
sign=cue;
break;
}
if(sign>0){
s.flip=true;
s.b.y=8000-s.b.y;
s.b.vy=-s.b.vy;
for(auto&a:s.acc)
a.y=-a.y;
for(auto&p:s.p){
p.p.y=8000-p.p.y;
p.v.y=-p.v.y;
}
}
Team result=canonical(s,mem,policy);
if(sign>0)
for(auto&m:result.a){
m.ay=-m.ay;
m.ky=-m.ky;
}
if(sign==0&&!mem.attack)
for(auto&m:result.a){
m.ay=0;
if(m.ky&&!m.kx)
m.kx=235;
m.ky=0;
}
predictResponse(observed,mem,result);
return result;
}
namespace compactDef::burst{
inline KickGuess guess(const Frame&s){
Frame q=s;q.scoreDiff=-s.scoreDiff;q.adaptive=.26;q.exchanges=drive.passed;
q.b.x=12000-s.b.x;q.b.vx=-s.b.vx;
for(int i=0;i<4;i++){
auto&z=q.p[i];z=s.p[i^2];z.p.x=12000-z.p.x;z.v.x=-z.v.x;
}
for(int i=0;i<2;i++){
V a=drive.smooth[i];a.x=-a.x;if(s.flip)a.y=-a.y;
q.acc[i]=a;V dir=unit(q.b.pos()+V{double(q.b.vx),double(q.b.vy)}*2.-q.p[2+i].p-q.p[2+i].v*3.);
q.press[i]=(dir.x*a.x+dir.y*a.y)/40.;
}
Path path(q);Trained policy;
SupportRun predicted{};auto*saved=joint::state;
joint::enter(q,predicted,true);
auto r=chooseRoute(q,path,policy);
joint::state=saved;
if(!r.kicks())return{};
r.next.x=12000-r.next.x;r.next.vx=-r.next.vx;
return{-r.ball.k.x,r.ball.k.y,r.ball.t,2+r.ball.who,r.next,r.contact,r.intent==Intent::Shot};
}
}

// The three windows describe remaining ticks at the decision, not time to a future event.
namespace d40 {
inline int band45(int left){return left<=8?0:left<=17?1:2;}
inline bool opportunity45(const State&s,bool mine){
    if(s.left<1||s.left>32||s.lead<0||s.lead>1||mine||s.age<2||s.b[0]>7000)return false;
    auto ready=[&](int i){
        auto p=s.p[i];int dx=s.b[0]-p[0],dy=s.b[1]-p[1];return p[4]==0&&dx*dx+dy*dy<=250000;
    };
    if(ready(0)||ready(1))return false;
    Options o(s);auto&t=o.path;
    if(emergency(s,t))return false;
    if(!ready(2)&&!ready(3)&&t.time[t.carrier]>3.9)return false;
    for(int k=1;k<10;k++)if(!same(steer(s,o,k),s.base))return true;
    return false;
}
}

namespace d41 {
}
// Only defense and movement state persists between calls. Scratch banks are rebuilt by defend.
namespace d41 {
struct Echo46 {
    Memory mem{};
    History history{};
    Tempo clock{};
    Commitment assignment{};
    compactDef::Sequence sequence{};
    compactDef::CornerBreak bevel{};
    compactDef::Rail46 rail{};
    compactDef::hunt::State pursuit{};
    compactDef::burst::Drive drive{};
    int start=-1,first=-1,stay=-1,choice=0;
    bool spent=false;
    Node42 parent{};
    void capture(const Memory&m){
        mem=m;history=hist;clock=tempo;assignment=plan;
        sequence=compactDef::seq;bevel=compactDef::corner;rail=compactDef::rail46;
        pursuit=compactDef::hunt::state;drive=compactDef::burst::drive;
        start=start42;first=first42;spent=spent42;stay=keepUntil;choice=selected;
        parent=parent42;
    }
    void restore() const{
        hist=history;tempo=clock;plan=assignment;
        compactDef::seq=sequence;compactDef::corner=bevel;compactDef::rail46=rail;
        compactDef::hunt::state=pursuit;compactDef::burst::drive=drive;
        start42=start;first42=first;spent42=spent;keepUntil=stay;selected=choice;
        parent42=parent;
    }
};
}

namespace d41 {
inline Team advance46(Frame s,Memory&mem){
d41::start(s);
bool reset=restarting(s);
bool fresh=reset||s.t!=mem.lastTick+1;
compactDef::hunt::state.feed(s,reset);
compactDef::burst::drive.sync(s,reset);


mem.age=fresh?0:mem.age+1;
s.age=mem.age;
for(int j=0;j<2;++j){
const Player&p=s.p[j+2];
V a=p.v*(10./9.)-mem.lastVel[j];
if(fresh){
mem.smooth[j]={};
mem.pressure[j]=0.;
}else if(sq(a)<49. *49.){
mem.smooth[j]=mem.smooth[j]*.48+a*.52;
V toBall=unit(s.b.pos()+V{double(s.b.vx),double(s.b.vy)}*2.-p.p-p.v*3.);
double press=(toBall.x*a.x+toBall.y*a.y)/40.;
mem.pressure[j]=.74*mem.pressure[j]+.26*press;
}
s.acc[j]=mem.smooth[j];
s.press[j]=mem.pressure[j];
mem.lastVel[j]=p.v;
}
mem.lastTick=s.t;

double sign=0;
const double cues[]={s.b.y-4000.,double(s.b.vy),s.p[2].p.y-4000.,s.p[3].p.y-4000.,
s.p[0].p.y-4000.,s.p[1].p.y-4000.,s.p[2].v.y,s.p[3].v.y,
s.p[0].v.y,s.p[1].v.y};
for(double cue:cues)
if(cue!=0){
sign=cue;
break;
}
if(sign>0){
s.flip=true;
s.b.y=8000-s.b.y;
s.b.vy=-s.b.vy;
for(auto&a:s.acc)
a.y=-a.y;
for(auto&p:s.p){
p.p.y=8000-p.p.y;
p.v.y=-p.v.y;
}
}

    // A burst guess can call the attack route enumerator. Each simulated frame gets fresh caches.
    if(!compactDef::burst::drive.closed){
        ++arc::round82;for(auto&v:relay82)v.complete=false;
    }
    auto result=defend(s);
    if(sign>0)result=flipTeam(result,true);
    if(sign==0)for(auto&m:result.a)m.ay=m.ky=0;
    return result;
}
// Three-step continuation. Roll forward the base defender without re-entering the outer picker.
// A real possession ends a defensive branch. The old four attacking hypotheses remain fixed.
struct Branch46 {
    const Echo46& root;
    Memory mem;
    bool active=true;
    bool mirror=false;
    Branch46(const Echo46&r,bool reflected):root(r),mem(r.mem),mirror(reflected){
        root.restore();
    }
    static void reflect(Frame&f){
        f.b.y=8000-f.b.y;f.b.vy=-f.b.vy;
        for(auto&p:f.p){p.p.y=8000-p.p.y;p.v.y=-p.v.y;}
    }
    MovePair next(const soccer::Game&g,int left,int lead,int program){
        Frame f{};f.t=1200-left;f.left=left;f.scoreDiff=lead;
        f.b={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
        for(int i=0;i<4;i++)f.p[i]={{double(g.px[i]),double(g.py[i])},{double(g.pvx[i]),double(g.pvy[i])},int(g.cd[i])};
        // Reflected observations share the original commitment, pursuit, and velocity estimates.
        if(mirror)reflect(f);
        // Only the defensive branch is permitted to run below. Skip the global attack planner and avoid recursive selection.
        Team ref=advance46(f,mem);
        if(mirror){reflect(f);ref=flipTeam(ref,true);}
        auto cursor=hist.snap(f,ref);
        if(mirror)for(auto&r:cursor.a)r[1]*=-1;
        if(!program||!active)return cursor.base;
        Options o(cursor);
        if(emergency(cursor,o.path)||restarting(f)){active=false;return cursor.base;}
        return steer(cursor,o,program);
    }
};
// Restore the live policy even on early exits from a projection.
struct Restore46 {
    const Echo46& saved;
    Frame frame=observed;
    Node42 node=node42;
    Bank menuBank=bank;
    bool vote=voting;
    State base=root;
    MovePair items[10]{};
    Restore46(const Echo46&r):saved(r){std::copy_n(menu,10,items);}
    ~Restore46(){
        saved.restore();observed=frame;node42=node;bank=menuBank;voting=vote;root=base;
        std::copy_n(items,10,menu);
    }
};

}

namespace d41 {
}
namespace d41 {
inline bool complete47(const Echo46&seed){
    // A committed late cover bypasses the burst forecast. A spent or committed tree
    // cannot start a new two-layer search during either simulated response.
    return seed.sequence.seated && seed.assignment.last==seed.clock.last &&
           (seed.spent||seed.start>=0||seed.stay>seed.clock.last+2);
}
}

namespace d41 {
struct Gate43 {
    float shots=0,shotGap=-1,passes=0,passGap=-1;
    static double margin(const pin::Pos&z,P delta,int horizon,bool shot,int mate){
        long long x=std::llround(z.b.x),y=std::llround(z.b.y);
        long long vx=std::llround(delta.x),vy=std::llround(delta.y);
        soccer::clamp_len(vx,vy,800);
        double low=1600.;
        for(int k=1;k<=horizon;k++){
            x+=vx;y+=vy;P b{double(x),double(y)};
            bool gate=x<0&&y>=3000&&y<=5000;
            for(int p=0;p<2;p++){
                double r=z.p[p].cd<=k&&!gate?500.:450.;
                double gap=(b-z.p[p].at(k)).len()-r-39.6*pin::tab.reach[k];
                low=std::min(low,gap);
            }
            if(gate)return shot?low:-1400.;
            if(low<=-1100.||x<130||y<145||y>7855||x>11860)return -1100.;
            if(!shot&&k==horizon)return std::min(low,500.+39.6*pin::tab.reach[k]-(b-z.p[mate].at(k)).len());
            vx=vx*97/100;vy=vy*97/100;
        }
        return -1100.;
    }
    Gate43(const pin::Pos&z,int c,int left){
        int possible=0,through=0;
        for(int q=0;q<7;q++){
            auto u=(P{-1.,3190.+270.*q}-z.b).scale(800.);
            double r=margin(z,u,std::min(left,23),true,5-c);
            shotGap=std::max(shotGap,float(std::min(1.,r/800.)));possible+=r>0.;
        }
        shots=possible/7.f;
        int mate=5-c;
        for(int k:{4,7,10,13}){
            if(k>=left||z.p[mate].cd>k)continue;
            double drift=(1.-std::pow(.97,k))/.03;
            for(int side:{-1,0,1}){
                P target=z.p[mate].at(k)+P{-k*52.,side*std::min(1200.,k*78.)};
                P v=(target-z.b)*(1./drift);
                double r=margin(z,v,k,false,mate);
                passGap=std::max(passGap,float(std::min(1.,r/800.)));through+=r>0.;
            }
        }
        passes=through/12.f;
    }
};
inline pin::Pos position43(const soccer::Game&g){
    pin::Pos z{};z.b={double(g.bx),double(g.by)};z.u={double(g.bvx),double(g.bvy)};
    for(int i=0;i<4;i++)z.p[i]={{double(g.px[i]),double(g.py[i])},{double(g.pvx[i]),double(g.pvy[i])},int(g.cd[i])};
    return z;
}
inline bool ready43(const pin::Pos&z,int i){
    return z.p[i].cd==0&&(z.p[i].p-z.b).d2()<=250000.;
}
// For a proposed three-tick feedback program, physically play four possible attacks.
// Store a fresh response if the opponent can actually act; always describe the geometry at 3 and 7.
inline void inspect43(const State&s,int program,int arm,float*out){
    using namespace soccer;
    static const Game blank(Config{},0,0,false);
    Game g=blank;g.bx=s.b[0];g.by=s.b[1];g.bvx=s.b[2];g.bvy=s.b[3];
    for(int i=0;i<4;i++){auto p=s.p[i];g.px[i]=p[0];g.py[i]=p[1];g.pvx[i]=p[2];g.pvy[i]=p[3];g.cd[i]=p[4];}
    State cursor=s;bool sent=false,found=false;int goal=0;
    double bump=0,block=0,nearest=9999.,available=0,free=0;
    std::fill_n(out,40,0.f);
    for(int h=1;h<=std::min(s.left,9);h++){
        auto z=position43(g);Action command[4]{};
        int c=(z.p[2].p-z.b).d2()<(z.p[3].p-z.b).d2()?2:3;
        MovePair m=s.base;
        if(h<=3){
            if(program){
                cursor.age=s.age+h-1;cursor.left=s.left-h+1;
                cursor.b[0]=g.bx;cursor.b[1]=g.by;cursor.b[2]=g.bvx;cursor.b[3]=g.bvy;
                for(int i=0;i<4;i++){
                    auto p=cursor.p[i];p[0]=g.px[i];p[1]=g.py[i];p[2]=g.pvx[i];p[3]=g.pvy[i];p[4]=g.cd[i];
                }
                Options o(cursor);m=steer(cursor,o,program);
            }
            for(int i=0;i<2;i++)command[i]={m.x[2*i],m.x[2*i+1]};
        }else{
            for(int i=0;i<2;i++){
                auto v=(z.b+z.u*2.-z.p[i].at(2)).scale(40.);command[i]={int(v.x),int(v.y)};
            }
        }
        for(int i=2;i<4;i++){
            auto p=z.p[i];
            P aim=i==c?z.b+z.u*2.:P{std::max(550.,z.b.x-1700.),z.b.y<4000.?5850.:2150.};
            auto u=arm?(aim-p.at(2)).scale(40.):P{double(s.a[i-2][0]),double(s.a[i-2][1])}.cap(40.);
            command[i]={-int(u.x),int(u.y)};
            if(arm&&!sent&&ready43(z,i)){
                P target=arm==1?P{-1.,z.b.y<4000.?4760.:3240.}:arm==2?p.at(5)+P{-900.,z.b.y>4000.?-650.:650.}:z.p[5-i].at(6);
                P d=target-z.b;auto kick=d.scale(arm==1?800.:std::clamp(d.len()/5.6,130.,arm==2?490.:780.));
                command[i].kx=-int(kick.x);command[i].ky=int(kick.y);sent=true;
            }
        }
        auto r=g.step(command);
        if(r>=0){goal=r==0?1:-1;break;}
        auto now=position43(g);
        bool own=ready43(now,0)||ready43(now,1),them=ready43(now,2)||ready43(now,3);
        int p=ready43(now,2)?2:ready43(now,3)?3:(now.p[2].p-now.b).d2()<(now.p[3].p-now.b).d2()?2:3;
        double gap=1e6,contact=1e6;
        for(int i=0;i<2;i++){
            gap=std::min(gap,(now.b-now.p[i].p).len());
            contact=std::min(contact,(now.p[5-p].p-now.p[i].p).len());
            auto change=now.p[i].v-(z.p[i].v+P{double(command[i].ax),double(command[i].ay)})*.9;
            double x=dot(change,(now.b-now.p[i].p).scale(1.));
            if(std::abs(x)>std::abs(bump))bump=x;
        }
        nearest=std::min(nearest,gap);
        available+=them&&!own;free+=own&&!them;block+=contact<670.;
        if((them&&!found)||h==3||h==7){
            Gate43 g0(now,p,s.left-h);
            auto put=[&](float*d){
                d[0]=1;d[1]=float(h)*.1f;d[2]=g0.shots;d[3]=g0.shotGap;d[4]=g0.passes;d[5]=g0.passGap;
                d[6]=std::min(3.,gap/1200.);d[7]=std::min(3.,contact/1200.);
                d[8]=now.b.x/6000.;d[9]=own;
            };
            if(them&&!found){put(out);found=true;}
            if(h==3)put(out+10);
            if(h==7)put(out+20);
        }
        if(own&&!them)break;
    }
    out[30]=goal;out[31]=sent;out[32]=available/9.;out[33]=free;out[34]=block/9.;
    out[35]=std::clamp(bump/180.,-3.,3.);out[36]=std::min(3.,nearest/1200.);
    out[37]=(program==0);out[38]=float(arm)/3;out[39]=found;
}

// The second-step readout shares the contact simulation and ten actions.
// A projection starts after this turn's defensive action, before the ball has moved.
inline bool available47(const State&s){
    for(int i=2;i<4;i++){
        auto p=s.p[i];int x=p[0]-s.b[0],y=p[1]-s.b[1];
        if(!p[4]&&x*x+y*y<=250000)return true;
    }
    return false;
}
inline Frame frame47(const soccer::Game&g,int left,int lead,int age){
    Frame f{};f.t=1200-left;f.left=left;f.age=age;f.scoreDiff=lead;
    f.b={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
    for(int i=0;i<4;i++)f.p[i]={{double(g.px[i]),double(g.py[i])},{double(g.pvx[i]),double(g.pvy[i])},int(g.cd[i])};
    return f;
}
inline compactDef::burst::KickGuess guess47(const State&s){
    Frame f{};f.t=1200-s.left;f.left=s.left;f.age=s.age;f.scoreDiff=s.lead;
    f.b={s.b[0],s.b[1],s.b[2],s.b[3]};
    for(int i=0;i<4;i++){auto p=s.p[i];f.p[i]={{double(p[0]),double(p[1])},{double(p[2]),double(p[3])},p[4]};}
    f.flip=f.b.y>4000;if(f.flip)Branch46::reflect(f);
    ++arc::round82;for(auto&v:relay82)v.complete=false;
    auto guess=compactDef::burst::guess(f);
    if(f.flip)guess.y=-guess.y;
    return guess;
}
// Reuse a defensive reply only when the path to it, all players, cooldowns and ball coincide.
struct Memo47 {
    struct Entry { Frame f;int parent;Team answer; };
    Entry item[80];Echo46 child[40];int next[80];int count=0,used=0;
    void clear(){count=used=0;}
    int get(const Echo46&seed,int parent,const Frame&f,bool needsNext){
        for(int i=0;i<count;i++){
            const auto&v=item[i];
            if(v.parent!=parent||f.t!=v.f.t||f.b.x!=v.f.b.x||f.b.y!=v.f.b.y||f.b.vx!=v.f.b.vx||f.b.vy!=v.f.b.vy)continue;
            bool same=true;
            for(int j=0;j<4&&same;j++){
                auto&a=f.p[j];auto&b=v.f.p[j];
                same=a.p.x==b.p.x&&a.p.y==b.p.y&&a.v.x==b.v.x&&a.v.y==b.v.y&&a.cd==b.cd;
            }
            if(same)return i;
        }
        int id=count++;
        auto&base=parent<0?seed:child[next[parent]];
        base.restore();Memory mem=base.mem;
        item[id]={f,parent,advance46(f,mem)};
        if(needsNext){next[id]=used++;child[next[id]].capture(mem);}
        return id;
    }
};
static Memo47 cache47;
inline MovePair light47(const Frame&f,const Options&o){
    using namespace compactDef;
    Team a=intercept::cover(f,o.z,o.path,3);
    if(o.path.goal==1||o.path.time[o.path.pressed]<3.)a=rescue::tryCut(f,o.z,o.path,a);
    return moveOf(a,false);
}
struct Path47 {
    const Echo46&seed;
    bool active=true;
    Frame earlier{};
    int parent=-1;
    template<bool light>
    MovePair step(const soccer::Game&g,int h,const State&s,int program){
        auto f=frame47(g,s.left+1-h,s.lead,s.age+h-1);
        State cursor=seed.history.snap(f,Team{});cursor.age=f.age;
        Options o(cursor);
        const auto&t=o.path;
        if(active&&(emergency(cursor,t)||restarting(f)))active=false;
        bool both=active&&program>=4&&!(t.time[t.pressed]<=t.time[t.carrier]&&t.time[t.pressed]<=t.n&&t.time[t.carrier]>0);
        if constexpr(!light){
            if(h==2)earlier=f;
            if(!both){
                if(h==3&&parent<0)parent=cache47.get(seed,-1,earlier,true);
                int id=cache47.get(seed,parent,f,h==2);
                if(h==2)parent=id;
                cursor.base=moveOf(cache47.item[id].answer,false);
            }
        }else if(!both)cursor.base=light47(f,o);
        return !active||!program?cursor.base:steer(cursor,o,program);
    }
};

template<bool light,bool approach>inline void inspect47(const State&s,int program,int arm,float*out,const Echo46&seed,const compactDef::burst::KickGuess&guess){
    Path47 branch{seed};int reception=-1;
    using namespace soccer;
    static const Game blank(Config{},0,0,false);
    Game g=blank;g.bx=s.b[0];g.by=s.b[1];g.bvx=s.b[2];g.bvy=s.b[3];
    for(int i=0;i<4;i++){auto p=s.p[i];g.px[i]=p[0];g.py[i]=p[1];g.pvx[i]=p[2];g.pvy[i]=p[3];g.cd[i]=p[4];}
    State cursor=s;bool sent=false,found=false;int goal=0;
    double bump=0,block=0,nearest=9999.,available=0,free=0;
    std::fill_n(out,40,0.f);
    for(int h=1;h<=std::min(s.left,approach?12:9);h++){
        auto z=position43(g);Action command[4]{};
        int c=(z.p[2].p-z.b).d2()<(z.p[3].p-z.b).d2()?2:3;
        if(h<=3){
            MovePair m=s.base;
            if(h==1){
                if(program){Options o(cursor);m=steer(cursor,o,program);}
            }else m=branch.step<light>(g,h,s,program);
            for(int i=0;i<2;i++)command[i]={m.x[2*i],m.x[2*i+1]};
        }else if constexpr(approach){
            auto m=branch.step<true>(g,h,s,0);
            for(int i=0;i<2;i++)command[i]={m.x[2*i],m.x[2*i+1]};
        }else{
            for(int i=0;i<2;i++){
                auto v=(z.b+z.u*2.-z.p[i].at(2)).scale(40.);command[i]={int(v.x),int(v.y)};
            }
        }
        for(int i=2;i<4;i++){
            auto p=z.p[i];
            P aim=i==c?z.b+z.u*2.:P{std::max(550.,z.b.x-1700.),z.b.y<4000.?5850.:2150.};
            auto u=arm?(aim-p.at(2)).scale(40.):P{double(s.a[i-2][0]),double(s.a[i-2][1])}.cap(40.);
            if constexpr(approach){
                if(arm&&i==c&&!found){
                    pin::Track contact(z);
                    u=pin::attackBall(z,contact,i);
                }
            }
            command[i]={-int(u.x),int(u.y)};
            if(arm&&!sent&&ready43(z,i)){
                P target=arm==1?P{-1.,z.b.y<4000.?4760.:3240.}:arm==2?p.at(5)+P{-900.,z.b.y>4000.?-650.:650.}:z.p[5-i].at(6);
                P d=target-z.b;auto kick=d.scale(arm==1?800.:std::clamp(d.len()/5.6,130.,arm==2?490.:780.));
                command[i].kx=-int(kick.x);command[i].ky=int(kick.y);sent=true;
                if(!approach&&arm==2&&h==1&&guess.k){command[i].kx=-guess.x;command[i].ky=guess.y;}
            }
        }
        auto r=g.step(command);
        if(r>=0){goal=r==0?1:-1;break;}
        auto now=position43(g);
        bool own=ready43(now,0)||ready43(now,1),them=ready43(now,2)||ready43(now,3);
        int p=ready43(now,2)?2:ready43(now,3)?3:(now.p[2].p-now.b).d2()<(now.p[3].p-now.b).d2()?2:3;
        double gap=1e6,contact=1e6;
        for(int i=0;i<2;i++){
            gap=std::min(gap,(now.b-now.p[i].p).len());
            contact=std::min(contact,(now.p[5-p].p-now.p[i].p).len());
            auto change=now.p[i].v-(z.p[i].v+P{double(command[i].ax),double(command[i].ay)})*.9;
            double x=dot(change,(now.b-now.p[i].p).scale(1.));
            if(std::abs(x)>std::abs(bump))bump=x;
        }
        nearest=std::min(nearest,gap);
        available+=them&&!own;free+=own&&!them;block+=contact<670.;
        if(them&&!found)reception=h;
        int second=approach?(reception<0?8:reception+1):3;
        int third=approach?(reception<0?12:reception+3):7;
        if((them&&!found)||h==second||h==third){
            Gate43 g0(now,p,s.left-h);
            auto put=[&](float*d){
                d[0]=1;d[1]=float(h)*.1f;d[2]=g0.shots;d[3]=g0.shotGap;d[4]=g0.passes;d[5]=g0.passGap;
                d[6]=std::min(3.,gap/1200.);d[7]=std::min(3.,contact/1200.);
                d[8]=now.b.x/6000.;d[9]=own;
            };
            if(them&&!found){put(out);found=true;}
            if(h==second)put(out+10);
            if(h==third)put(out+20);
        }
        if(own||(approach&&found&&h>=third))break;
    }
    out[30]=goal;out[31]=sent;out[32]=available/9.;out[33]=free;out[34]=block/9.;
    out[35]=std::clamp(bump/180.,-3.,3.);out[36]=std::min(3.,nearest/1200.);
    out[37]=(program==0);out[38]=float(arm)/3;out[39]=found;
}

static const Tensor<256,24> D45_context(U"򦶪񣲣򾮃󖚅񄏑􀮹񌉖󻀼𛚕𣶷𽗻󇟊򛏋򴈅񊂳򃌽󯐐𣷍𸔃󠈾񳏋󢞤񌨯򞨺𥤎𳱍󧢓󓹚𨏕򯹲󋦀񭴻🝹󓰝􉂛󦆡𫯄򉀓񍃤󢰻񍅲󳯻󬋓󏤑𬎲񎵚񋟒󐈻𨘥񓭋򹎓󏁚𼎴𪏷񊲎󔴻򙰣򣭼𽘳󀩓𭎴򺴝񋔾󷨻􇱳𳯘򺍣󅛐񆎵󼨜񋋲󓈻𬬂򳬵󱿣򼆥񶎲𠻤󼆭􎬆􎿾𮣷𢅯󂛰󳾾󏐺󼼀񿈅􌁟򏟩󭁐𠬁󫿐񿰌󻃾󲟽𧸏򞨁𚹾򰷽𒁡󏇠􌿮󰐔𞹾򎗰󾀏򑐞󾁞𰸄𗁞򞯵􍃏􀰃𕿱󏸈𞅟񮨇􃄏򠌍􅂀󑴄𓿏仌􅂀𱐣𞀟󠜐🇑񠧰􎃱򐸌𠼀󠬒𚁿񬳮𸆃􏣆􉹫򱸲𖺿󎓺𪲽򭧿􏃐񀃾𙾀񡄐𗅟򀋽𗁱񐘏𢿰󿰰𥷽򡣣󳀀𰻗󹂀􀋳𰹞򑃲󥍮񾋷󹁯򀨁􊺞򰤆􇂰刅󿃿𰃵𮿮򿔂🺞𾤂🶑򀐅󫅰񑄆𙿍󬿣󾹏𿜉🽝򰏲􏃟񁧺􅄟𠴕󩀮򞴋𳊭󍛾󡁲򟨪𸃾󭨁𫃒󰇻񉹢񂋥􄁑𰏺𓁿􎨏𐺐𑼊𘃰𮇷񀀠򀌎𗀐񐗶􌀏򏳼𤽽󏸋𛾿򠿷𗿮𑀌𙽒𠋵􅶰𿣾𛽰򁧸􏾮𒄏𚁠🣿􉃞򟳲󠾞􁋧󵾏򯤔󮁯򟫳𠄯񠛹􂂡𠤑􌃰📰𒂰󀯭􁿑񰨀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𓀓󱸀򰏻𘼰򎣳􏺐􀄝􆸟󾔀𺺿󟳮𓀿􏃶󻼰򏸒𘹯󟳸󻂯󯐶􌽟󀰝󱇑򠬇􌂟𽢹𐾡򀟼󼼟򯋫󙸏񰧹󭾞􀰑􁄐􏿲𑀰򀿟􅈯񠄀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀🃹𝂐񽳭𐃏򠓷􍋐󟳿􈽿󐃮𓁮󠯼􎻠𰘃􉸿􀋷𔽟򰘅𪻐󯯱􎻿򐄝𑊯򯿷󥂀𞯩𤀿𱣺􊄐𰿿󶾏񐣪𢀟򏬆􋽯𱧩􄆏􁴖𚂍􏔉𠂰񠓮􂃀􎷳𛁁󰰐􌅟􏈌𛈀󠀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀂񁟨󸆏𭼓𑁍򟗰􉃿󢓸󶀾󟈽􀂠𮬀𖀿󟧧󾂠󀇺󭁏􏛹𨅟𓘃𒿟󰯬󋀀𡸫𡂏򍠎𞆯󿼃𔀡󝻗󿀏􀫰󻽠󒇵􎿰󁄄𔅏󮴈𭮠󝼈𒽯񿳸􌆌𯄍􊼿񀘎𜏝󯃼𡀿𿏾𑀞񏻮𐻠󎬄𱁿󟿶𒼀򀃱􋹐񰜆􄂟򯼃􀿯򀤇􍾀񰜐󥾠𞿻󻾯򱏦󽅏񐆿𖽰𐔄𕿟򀻯󻂝󀃫􆻎򞰠􆂏􎋶𑾀𞻾􏂠󝫢􎃟򁳰􎿠󡄓􅃡󿷵􃁿񠀔𧁠򐼄𗁠𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐅲𞃤𩽏𠐂􌺏𿷿𣀒񏫭􆼀񤧭􄀏𐴋𝿏񮐛𙀠򠜁𑽯򰏚𑼲𰋾𒁒񍬀𗀑𯫳􎼜𐤚𨂡񏃶񁷞󮗹􅅯򀗶􃼣񯟸𢹀𠜁𞿿𐫿𕽾󱨟􉁂񒜔𞻒򱃰􇆁񀄟𒂡򎝂𯀮񠔄𑹏򰏾􆾟򯠕𔾀𯏾􉁞󎣿􆁠𯫰􉾀𠏅􌀐𯯝􍃠񀰒𜿐񟫪󻇏􎸅𞽁𭿷𑿮󰔊𠃟򭐅󡴠񎰌􁁟񏌀󹀜򾷪󱼟񐌍𧅑񍳵􅾱󯗿󷼿񠰑􄂀򟘊𨂠񿋰􄃯󟔠𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀􃂯󟯾􁂟򏸛􈀠򮟸𠃐󏋶􉁎񠌓􃄱񾴑𧁠󋿿𴻭􀸑𗋀󎓨𗯠򿔎𪇠񯔔𞄡򿈗􏂀􀴓𡃠🛶𡀯򠫝🅏󿋳􈺰󟌊𜇯򿓩𑽯𣘙􊾁񾼐𢈐𰐏𓽑𰸆󯼑𠨀􀂟󀷹󤁞𿣹􏈟󠿿𒺏񰻸􏂟󑔚􎿟񯯱𕿐󯜓󾼯🳰􉃾򮘀𒄿𝬓􌿯񟼄􌂯󐴅𞆏񠛱󼄿񀻲🁟񟴆󪀞򯘢􈿱򿣭𞼡񐧔􎅁𾤄􊸿𡿞𠿡🤛𞀐󠔈𬁑𿸇𚃟񞼍󿁀󲄂󳃎􏔎𔻟􁣯𡻰򑗼􋼐󟘙𝼠󠇲𖾟𮿦𚃁櫛𙻲􏛶𑂁򠜄𚱿𣻑𴋐󒤀􏂟񀓰􇼐𠔄􆾁񏣿󿁏󟰈󹻯񿌁󺅯󞻢𭄎󀷿񂇡򏯱􍼀󰋿􈃿􏐘􇾀񏏶􍀠󠬅􍿿󌀅𲿟󐘅􃄿򟶵􂽮󯧾𓁐􁿲􈹞򠔋󿁱񟸒𣽱򲀥𝿠󾫶𠽍􁄌􋺠󟫷󺀐򝨌󷼽𱻳􋃠𞳯𕁏🤑󺁐񏣩􈂏󟄈󾹠􁈈𜁐𯷳🱱񐗒𓾞򞯲􃷢񾔅󎿿򟌈𣽐򡔨𒿱򼣬󿄿񯿳𛄐񏓈􆅿򞼍𚀟􀷫𐽱󏸇𔂁񟿼𝀰𰳱𤂟󾰎𔂰򰳯𐁀񰐎𓼯𞈰􃃝񾸙󷁯󰈋􆄠񎗀󝃠𣢧􈿠򿤏𜿀񲔅􊺰򰄌􌀀􀴚𐿏񿜉𤽞󐐧󮼟🈈𡿱񠄌󹽜򏧪󼁀󠏲𒂿󐟘𕄯񱃷𓺠򀰞􅀐􏧠􄃯󭷻𝾐𝫷𩾮􏤎􃁡󏋼􋲿󞐉𕻞򰃻􊅻򰄊􇂟񯓽𗾂򎷦􃁾󀄍𨀑󠐡𑽠񱷝󢇡񐨢𐻾󣐕𠊰󠃸𢿏分𛀠򐻪󛁠𐟡񂇏񱸆𮂏󐋽󨅰𰽊􌁯񞧸𜃟󯋿𹋳񏛲􌂏񯻴𪽑󡻫𙹠󱫶𢁮󀸅񄵰𑌇􊄟񀯻𗂠󏨙𝿁񰐏𨿠򟘎𼾱򏷱𗀍򾿸􌽡񯿬􈾿󏤈􃊡񮤗𐂒𠘕􈂭󡈅𝾿񠤇󿃐󟟵􈾿񼼋􈄱𐳽􋻏󲓎𞁾󍀢𦄠󠋱􍂲򡡇􎿞󰜅󼄿򅜢􁃁𯄇𢂿󢨝𡘏򰨌􌂟񰫻𜂐󟬓𚾁񐤍𧾰򟜉񁀑񿳷𒿾񎻺􈿁𯳬􉾏򟠊􇉡𮼌􍂡񿼆𐇮𡌆𜀯􀘂􊁠𰈁𕁠𞠌􊅠🯹𘾁񐘍􋂐񿄑𡂁񯘉􈀓򠨚􍀿񯻽􀀎󑀊􄼏󞿱􅂏󁸄􃽿򰴇􅾠򲿪𦂀򠴊𔼀󐋳𘃁񀸕􎄑򏼉𐹂𿄉🼿򠋼󫄑򡔝􂽠򡴷𖅐񯌀􇽟🬀𙁏򯧡𔿮󡏾𳂮󾿰􁃰𱠍𧻑󀸊𓀏󮏺𣹯񾼗􋆌󱌃𨽞󿿪𖁱󲣺𑾟򿤓𮁾󑻹𑉠𐨅𝿠𿋯𘼁񿸏󻼰򿇭𞾳򁌃󿼞𑐂𢀢𠜅𒼱󰟴󶈑񠜥𓺯𔜠𚄐򠤉𫄏󏟿񗿿򱯻􈀏򰧭󯁏򠔄𙁠򁻭𨇿򰘢󬿏𾏴𥁐񀣼𨔿󟴃𖿰󮰐𦼰𣋯𕾾󐯷𝀮󱌊𧄿📽􌀟򠠍􍽰𐠔𞽯󀠋𑽰󐬌𱾁񏠆􏄡񠃯󾉟򁄢󴅯󿤄𐵱𰜏𞀀񟘅𒃀񀃻􎁀񠴔𡀡񿼍𔺠򣀏􌁢𐗫󻽏󿃼􊈀𿛜𖾯󯜁𗻏🸞𜅟񁫥񂾱򯳸󽼎󰸁𓁱󀈑𮸿񟔅􌿯󀠇􏼿񰠑𙽠𠔅𓽐𠠏𭿑񠌇𑄰􏧴􀊟򐸠󹅿󿼁􊳰󰄌𛀀򀓸𚃰𐔂􈂟􏰚􏂰􏨋􁻐򢌇􃄏򏯼𛁀񏇨𘅟󿄉𓽐􏣲𕅁򠜝𠂠񡌍􁿯򃗸𛆯񁛾𗀏񌔇􌀀򏯹𪼀󁈉𠄎񰬏􃂿󁃺𒂾򞸗􋀮񐯤𕾯򠼌􇻏􁯽􉿰򯠙𚾮󑈥􋍰򯏲𤈏񐄏񰿀񒇶𵽀𠧼󠃀󟨔􎃒𠔍𥀡򀗢􇾰𯈅􍄯򀻯󥆿󐿤𠁯񞴫𞁎񽔉𝾾򀠄𛇏򐌁𬿰󒔖🂁𰫬􏹴􏓾𭻂𿐑􈸛􀔈􍾐𰜑𝂯򯀖𝃏񱇵𦂠񀄄􀄏񮔝𝂠򏃴􇾁𠛴󼀰􎛺􆀰𯼉𵆯򰐅𛁏񟄆򺹟󁔯𚄱񁀋𠁿󐀕𩀢򟤇𛂯򐼌􄁐𡀂􁼀򡜄𑃞󠤉􋳀򡔆𖾟󠓰𨿁𰓼𔁿󏐂𝾿򏯪𤀡🷳􎼐󿰊󽼀𐛭𮀏򟤌􈎂𠴒𘾠񁗼𞼏򯨁𪾐񏬃𙿰󁧮􏅏􏔈񇁿񾴚󒃂𲐑𲽾񐠔􉇏񀐌󾿠􏔡𦁎򞻩𨇑񲄗𫀟󓨞𢋡񍯩𠃿􁔇𕾐𰟳𣿱񰏻𑂟󯘅𙾯򿯫𧀱񟿴􎽀򿰋󿼏󰇫𭿯򏬋􈎒񁄎𗽏󠴉𒁰񏼎𠀀񀀍𒂯􁟶􋄀񏸆𥀠涅🾀򐜜𖀟󁀀􏄰𞫻􃺐󰐜𑼿󿠅􉂿񏓼􋺑򿻹𒂞􃜣𦁠񾧷𕄯񡯺􎄟񰐆𓄟򱇷𢂾򰣺􏂁𐋻􈄁򀓼𔇀🻷𧼿󁋲󹀮󾟻􏉐񮫺𓾿񰣸􎿟𮠔𐽐󐫣񄈑𡄀􄄰󐗺𙼡𡷧𠼏򯌈𙄱򀈉􋼠𰔃𤄯􀬖􎃟󑬅􉽱񰛾𗽿󏔂􉈏󡴐􋁰򠸁𩿾󯣸󷾏󎿿𢽃􂈂𠁏𑬏𚁿򎳼𠂐󿴅𲂠񯸉􃂯񠜠𚼠򏤇􏃰󀇱𻁀񟈊𴿿񰐘󠀯󾠅􍂟󰳶󴹿򠿽􁂐򿨈𮁀񰰆𔋿𐐖𥀡🰩􅀮񲌈󺁮򰤄􌂎󠬏󱂟򏼇𥃿򠇽􈼠򟨂𙿯󠐀􋻰񁈊𤀒󐓤􋃣򏃾􌘠􏠉𤄯􀤇𖶁񾏶𒂐򰏼􆽞򠓱􍁟󀷺𙂯򰘂𝀰󐀅🽮򾈁󰿏𳌬𦄟󒈀𛆁𠈚􎄾󁌆𛷯󏻙񐈁񰣺𢿾񓸂𶅢򰀠􌌐񿸇𥃏󀓽􊽰񯤃𕁏󠌂􌼐𠨇𞀢󀧩􇄓𾿼􋙰򯴍𢄰𠜆𘷁򞓷𐾟􀫾􌿟𐫶􋁠񠋶𢂟󀄆𗽐򯨋􉁡񰟽𜾏󿿻􉂀𠳿􍁀𿯺􉁏򐈩𞽏𱘫󸽯򆰀𗅁𡜄𑁰󎄚󻽏󯗷𓂀󯟳𞁏񁄄􊼑𰯺𖄐񟏽􄄿񐨕𗾱󿨍𕻰񐯻𜽯򐘏𒾎򟯣𑋡򀟫𬆾򯃻򇽱𱌓𰃏򐸆􀇟򯷽󽾐񠨋𒷠󮻝𗃐񀿻𡀡򡗰􈆡󰴏𞅿􏰉𕀰🏼􌿐񏷻𐾾󑗸􅂠񣫺􎼁򓿰􏿇󯼅𪇟󰃿𖹾􁟵􊽐񱋦󷾒𢟶𢀯򑐍𓈐𡯱𞄯󏴉󾷠󏓲𕁾𯿶󰺯񁋶󼿯򯨖󽽏񱓴󣺠񠟳󵾝󯗩𜀀񯟺􆼑𱗮🇝🠡𙅠𱈖𼼱񱜌𗿿󠗸􉂠񱟻𰺏񟫯􏾰𞿾􎂾𿳿󼺯􀬓𓁟򮀘􃂓򱀃𒁟񐔈𘊟𯰌󴂯򯳺􁽯󏸦𔺁𯰖􍄀񠃱󩄮󾰌􏁱񟀚𐹒🰋􉄯󮛸𑾯󏿻𐼡񝫰􁾾􁟕􅼏𰳩􇁑򀤊𜃑񎈓􈿏󑀆𣀁򠘄𫺏𐄎𒺐񁧵􁿐򰃮𙹐𰗹𝂠򟀉󽾭𮗴􉀀􀻭􎂰󐴋𓾿󯈀𫁑󱄢𚷀𒋵𕅏󠄈𜾮󟼐􋿿򰜀𷃑񱈂􏀟򿏾𕂯󿫶􉀠񡈅𒾟󀼑𕁞򀸛𤿀񟨑󾀰𠯷𦀐񰬏𙁟򠐆𘂯􏇳󻆐𡸓𓿾򰃵𔅀󐬑𐅠񾌘􎁿𯻹􆁳񏈎𒷐󏸑󯀿󀸎􋽯𡌩𓮾􁸣􌽰񐳽󾃂𰣷𧂰󀸕􎃎򯜉󲃰򎜂𝃰𯫹􄄁󱓭𘆯𡐡🺰𰫩􀆠򀣦𓂀񫯿𗺭򟌋󵅡󭀒𪷐񱏭𠺐🨙𘃑𰔉𗁯󿋺󼺿𞗭􂀰񱄁𕀁𠈂􅇠񐄔𦀟񮷽􋁲𞠍􇱯🷾􋃏󏣸󧃰񟐜􆁰񐘏𚁐𽫼󻻰𠯻𸀟󰇛𒿎􀜍𔿁񠰈🺠󰷰􅽀򟌢𒾐񿋿􏾁𮫴𦃁񑬇􋹏󮈄𦆐𑏹􇂯񠼖􁄞򿷧𚂑𠿗󺅿󐴋𢽐🋸􀷰󿫮𴽟񟔎𗇒񟸗􇸐񑔇󽆀𐓿󴃁𿼀𛽟򠀚􆄝𬻻󹀀𿓹􋅞󏷥𙽿򁓠􎀐򂰛𩅀񐐇𙅱񰔖𒂐񲀒𣿟񟬆𜄞󯌂󬄿󞻴𦁠򐨑𔀀󁓽􏀿񯣼𗁠𐇨􁂾򯐒𦃲񯘋􁻐򠣼𐾠𐯽𞼏󮤏𕺿򰤀󫂐򟃱󚾡𿛶􉾑򱀘񀃐􁜋𖽀񰳷󰂞򠓾󫽠򐇰􍁿򿨑󼂂񍨃􉀠񯧷𕽰𠃷􋂐񏴀𒾏􀻲𓁯񨅿򑠘𨅿򏟸𢮁򑠗􈅿򑟸𨆁󣍠򐠑𙁡򿼆𐅰򱈄𘀐򀘍􏀰򏏻𚂀򑄉𖆯􀘀𧂡𰐈𑁰񰷿𓁿񏬊𘂁𠤆𪿰񰀗𚄠񐠁𗁠󯼃𗼿󀨀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀🨁𔄏􏬛􀆍󏴚󾁏󰘍𠄱򏨍󸿯󍰖𶸩𑲷𙽨𭠌􆯮󰗷􁇽򁽿򑂮𰨗󽫐򼬄􎨭󱇾󨼰󞻭𭴡񖂡𝈭󠳯󲂿򱘢􉼎򽇿𛄰򀘅􎽑󟏽𖆀񰇱𢾠񳋺𢀠򡓸𢽎𞟰𳻠񰧶󶿯񽈔𘽼𮸃􌂀𡈊𘿾󿫰𯾿𯷵􊴰򲄓𧸎𱯥򯆐񁄆𗹟𑞽󽷐閷􁀰򏷬𼿯󡷭𚾐򐳽󟾯񰴂􌂏򞐕󲵰󱄃𞇏񐬌🆰󿿻􉁠󐣸􇀰󟗲𥼑򏀌𞺑𐄅𔽯񰠂󧉐񑸃󿹯򚯱􋈡󾃼𕇑񐜫􊷰𞇏񏂒񏌂􎆎󐗹𡆀񁨄􇋐񏈉􌁐􁃞􎿀󡌗󺂰񠬚𢁠𰀂𙃠𰋿󿿠񍼍𘈽󼓻󷂏򰸛􉁐򿼄􅋎󀘉𙶄󀤵𖷏󝏑𘽱򢼗𔄁񋯰𦿽򠴯󿘀𑘀𒻏𰄙𙼮󟻶􋾐𮳷􀇿򎰉󷿯򟼗𣀏񎸑𐃏񿏷𓆑񠣿􋁿󠣭𝹰򰠆𖹡𿐇􅂐􏤆𠿟󿤂𫇮𠔋󼁎𰛿󣽏􀳏􌁀򠇪􇂞󿨅􋀐򲏰􏾀𯳒𒼑󯷫􅾠񳻿𔂡𯿱𢲮󏠆𬁟񀨍𘆏򰔀􅄐򟘅𛁰󐯩󧂿󾸝𖼀򟓷𚀰򑈁􂀱😚􏃀𱐓𡃡󎧤𜵏񠃴𼂾󁔪𨿰򮏳𱿞񢏾􋄀򀀂􏃾􏤍􂅠񢃽𚿁񠣽𠾟󰈓􆾰񞯽𝽡񾷭𩄞󟴈􃆠󠿯𜹐􁷹𣅿󓧷󥲒񀏻𢀾򎫯󳺰񟸉󰽠󮬊𮹱򿻖󓌾󯈈􌵟󯇦󽇟󰀉􄉞󿤔𓍿􎏟񍁞󁏮􈾯󯣩𓽞򾗯񁼿򱧲𩁯􍹘󿀁󀧴󿾯򿘙􈻰󟀬󿸾򰋶𐻏񓨅󼁑򰛹𥻮򟷫𝺯񒟾󯺟򁄄󺼁􀃰𑇰𯸅􉁐󐋹𠽒󎳧󼾠󠋽􄅿𰣺𞾠𑀅𙿏𰠀􀇞󎧤􂽟󿀉𝻾󠴁𜽐򀿺􎻿񟇷𲼏򑗰񄁏󍈨􆁁򟣰󾼟𾳰𞂞񟯢𓁑􎤛𨷜񑛹𐅽򿌇􊁎񀌂𕷏񃣯􉁏򱳻􇶳򏃯𜁏🻻𗺰𞯯􁺡󠀍𝽟񐓵󹐮󏴗􉵿󯷲𐃯񟌂􅋰򿧱􈀰񏫻񂻏󠧸􊼿򠟶𔾐󞣰𷽰𮋿󼃏򯔚􆸱򑻡􈀰博𗂡𿐥𚽿񏌃􉃮򯷯󿁏񏐇𞂀񯘄𜺏󰨂􏸐򯳫􃼐񀫨𣁞򠗾𛼐𯇰𜁿󐨇𔾱🼅􌁱𐷽􍂰󠬕𗂯򟔓𝉱񱬛􉂰񟜋𗀡𰤎􌁿񠠃𢄏𲣽𙂀󑏿𡂯򡈌𒅀􏻷𕽰򿠋􏼰􏯿𓁏򯘊𦂑🸍􎂀𯰁􌂠󀳺􋄠󯰉𘁏󁃿𕿀򁀌􎿐򰴋𥁠򿟵𣃏񏷽𖽒𐀑𢄰󀐂𙾿򰀌􆿐󟃾􎂐򑌋𔆀򐈇𛂐􀔋𐁐󰠃􊿯񀨄𦁱񐌄𕄿򏬂𙃠򰻸𔃰𠯼𘽱򟼎𖃡򀀈􉁱񡈁𲄱񟼅𣽿󟼞󻶠򏀠􉽟𮜐􍆰🬓󷸰򰠠􄂿񀃴󺄎󒄙𬂝񿠃𗽐􂃏󩆀񱄛𷱯󾫦𷑱򾣞𧽏񁐀𤹏񐠏𰾲󞏇􈹮𢷪𝋯𮸎󭽀񒴄𓹿􁔗􌋰򮰄󺾀󰰙𐇱𐀡􅾿򓨎􌁢񯃽􆾟򠄒󿁠򠨘𲆯򞔄𞆾𐈡􃻠𐬈𛂏򐠝𙀟򱘎𑂑򁋿􎂟򱐁𗄏􀨋􋺯򎿱𠀀");
static const Tensor<24,16> D45_state(U"𩕡󻴪󸰫󣧹򘏚򮐒󌵰򺨽󄒀񓴯򻂻󱔈󇯝􍁪񎫋񃘼򪯃󛾺񶍻󰣎򱏣󕶆󋃀𜒾񜇳󓶩𛌣󃹻򛎶񙌦񋩴񠀻󝈳􃯅𷎣󌢭𽎼񤩋񋩓􂘻󮹀󓭗󽯳󈎯򓎵󷐲񋪷񖄻󲛓󣬪򗆃󎟾𓮫񿜐󬮕󟫤񒴾𥕮𹟰𛁘򏵿򴴪񕊷􄴭􉍚󳉿󳮆𓮪𮇝𫘇󱵱𜅏𯬋򴩇󢻾񏎸񝠼򮓰󠰱𿤐򯆐򀠑􅯵􏘝񇶡򾤘𫍺󑉅󣌓񿌣𧶎򀉦🰿𣸞󹋲򎘰򏌧🛃񌞼񼝨񄍰󤹞𕼢򜠋􆍡򠌍𾃭򆗦􌘍𞫌󧿡񾣅󋍱𠃪􎃕𗕿񥻏𷼭󶽬򗽿򑌲𑛭􇹔𗐗􍇐񞄠󟱾񿣥􊺬񻮻󟬽󐍿󫾓򿤛񝄟󫾔󊮢򫚐󶺟󾳹񜀀񄙟󠸱󒪻򺗂𯈝𿆃𾪴𚖣򐟌򏟻􏻻󆾘𣿯󴊫񹘰𬊉󃻴􆏱󮕿𤄶𡡄𨾎򤓛񏄱񢯫𑈑򽘦󍶣򎢷󸿝񤬭𷴜򍠄򕨼󾇭󜓝󿕝𓃒򞸱񍶮󔩄󝽿򓗶󯊮􎣱󧿧􇏣󢒓򻗮󖃎򋠓𦅐񜳠񑌼󝥡􂷳񡋽􋚁󡬢𮓳󟧨򂎡񿌩񯷰");
static const Tensor<80,16> D45_flight(U"򠿱𫸮򷤣󯿗􇏞󸶄󋚔𐰻􂩑𓯭󄇣󸛤󼏘𑤲񍳳򮈽𯚜򋮰𼷓󛽿񹏖񂿦񍌛󥸾􌎚􃶁𺄓󎿒񆎺󄚱񊯱򟬺󙭣񣬃𢈃󋂛𕎹񪷵񊌹񒔻𪻁򃭭󇆣󇎌񉎲𒨈񋀅񢤻𬎥򃮔𪊳󀛼𿆟􏈯񗹿𑌘􋽞󲬧􄔃򒐟𐹰񿔈񈻿󞫸񡌗􇿗򵂥󸅚򏟼򬧡𑆇􅉤򔰍𧾪񄌄񚚼󕀂񰬂􌈑𺜐𙇿󀠟󠴌𔃘񘶰𠦶󓷏򃣮􋭩򛬠󳌢򲤸𵒜𱓮𲒯󱴊񃄲򒘞𲂀𑈻𰅿񲬕𺄿󔃻񂆀𾷥񁅀򔤑󯶟򮧳𷓡󃾡􃥃󠠝󶹨𯄆񗁴񱑯񔇐򁬙󮇴򂨄𕇰򡄃𸇀񐠏𝼐񡌇𒆤򧴁򻇥򭵘𥍰𼜚𧊦񗙲󁯍񣾿𲁄󀇲󬂿󽿑𖆾􏌝􈻓􃧷󵻌񃨎󞀼󿚁􅯿񮀂􎥌󻸟􍑓󎬤񏓮󣠆񀐱򰝇𧃶򠗸􉽣𡠠𼈁򲠎񖃠𭴍񚂦𽟢󻃯񣴡𛅂򁖻󪃾񃠗𮊱󀻐񅇬𓔚𶆁򿤴𓹤񳘍𝇟򒘪𠆱𱋼𸀮󓈧𘂑񟠚𷇄󅠅󂄂𽬙񤑐𾼜𥉰򱹫󮰁𢎡񍅃򟸆𐺤򲀪񭊼񹬏󎾳𒳡򺶜񔎿𝉟򝖪􈲼􄓴𣦫򨰸󼿃󾠶󾃼򳈇𡿿򯐔񫼳󤗨􃉳𯻹񔊢񿷧񖋍򣨥𤽲񡳘􂃑򵔴􌾍򯴿𙃾񰖰𨀢򲬅𤻫񾮶򢧴𳉖󆂽򭚔𜆰򁿤񇸒񠠢𥼼󁽅𺆡񿓈𤁷򎧣𻋲󀈗𓃎񡯱񙩁񉷼𫸒񋸇󹂰𯷼񷴒񞨽􁌂񴧝𰋾񱫳𜅑򳇺򸨀򃠗𦼀𾊲𬿝󂇸𪀞󲌬󻂯𐨏𝌮󱘴􆾀񁘀𘈀𐈋𙂀􁄎𣺢񍼓񌿃򡨨󱾏򌫖񔇀񿰯𩿿𲽇󷼁񁣻􅻢󂔈𜸛򽾥󸆮򁀏𒹟򞠐󿪯􎟫󱯤򌔊𲁼𞇿󵊆𞇷󁸑󐆣𑿠񼰚󰺥𵅂􋭩𲗓󲾝󁋴𐲯񡇾𠠔󍼘𮶭󽏙󢽭󠬄🉰񣜘𖂰𭼍𫻑󲅍𓉻🿽󧍾򇈹󲌑𛵆񇃯񣮨󲴃񐴅􃻿􈛞􆊯󰓿󩏮󜼮󡊐򵗮󙆡򬦳󳅟𦇦𡈂􁭃󱷽􀼗𒼒񧿣𘊎􀗺򏎌🠊􍉰報󿄏󞠃𒓂򜬎󤆤𰿍𦵲𻷻𩃒𜫬󰎔񴨛󚼭𱫃񞍠󮌑𡀞󡇻􃹑񍸟􈠝򀘥􀻃󿬉𿷏񓞒񎈛򌓤󾽟񮩀𹽏󾱑󢾽󅠠𕈒񿜨𚆀򀘱𛂯󱌒𢁾򿪁🟳򥈼𑊻󂀟𣁎𲵅󌾿򡟛🀎񏄒󹹞󟃊񊻠􃥁򚽢񡐎𝀟񋲧􀄢񐔰񂨯񑜏𘂀𯓑󌼠􁰈𣐌򯃤󍵢󿌌󾹠󅁕𛁢񸫇𺐓𫘕񰵼񐵀𴹣󀵛󻵰򫤫􂣯񫋮򑄭򎏕𸽐񓏤𛁾񺻘񥲟𭭏𩓿󀬸󣻮򏛭󺼃򀄮𮽲񟀖𕁍񟨒𚶃󭛫󳷁򟬇𣳒򠄙󺁏򕱀𬽂🶞𤆒񲃻􅊯𣠙𨸀򮻖󷀂󲈱􅻒򑜒􅎏񯌎𐏂󰴹𗊤񟣨󴻴򑋿󣾣󍣫􏺲񬧜𾻱󛟮􈻼󾬚󸴠񁘈𓋑򠏁󸺰򁰉󔄒򂬂𦁐򀀉􅆢񏀉􎺞񰛣𽲳󓟵􌄡󀩍𛟾񻴙󔈽𲛺󆭲𓐡󿼟򒏺𓍾󿴍𖃡󑤚𴀀𐀀𐀀𐀀𐀀𐀀𐀂񠠌󱮭􊗨𪹱𐼂󵾎򐀀");
static const Tensor<16,8> D45_response(U"𿖠񓷹񅵃󠱦󶏚򛧌񌖫𡨾󯵭򃶦򑧣󣨩򏏮􇔆񌧄񄬻󶀓񣮞񗥣󌐟򆎽񁲕񋝷򹴻񡹤򳯧򯺏񎋿򒸢񞯪񝃈𪕛󡘏𓓼􅭖񬀸𳿢𝲞񴉨𥾫󦊒񄋸󉤞񞀶𙰟󧡌􈐣𰯵󟚒񷽌򾭧􇿙򘶈𣁿򤵵􅨾񵿽񟏬𗒑񾸇󭑏񳍿𘆞􁱜𚀋򞲿𶊙񟿓𡊝𳈝󩈜񎈡򼄅񀤜񉫠򢑷񠯀");
static const Tensor<152,32> D45_motion(U"󱤨􋳠񖐓󤼁󃎸񚋙󍂢󡌾򇞢򳺑𪴃󣹟𴏫󆉯񎹫󈺽񦘢򳺩񷡓󴜗񵯓𕮫񎇲𮐼򘠼񳶍򄺃󫻌𺯜򪚶󋣈񏾽󃫏󳵦𳀃󑌭𬏠񞵭񎗦􇲾򗈤򣻔𯿃󫊤򢏜󪷝񌋰􇊽񋻺󳱢𞈣󔿚󐎾𲽔񋷮󩸻򖈑󓯶򼖃󇝩󚎾𤞦񋾤񅴻󑂺򣮷𖴓󉭃򹎽󅳦񋎓򄌻󜊣󣮽𬥓󅘒񨎺񷱓񋸖󙈻񒳁󣬥񕘳󅒗􅎺򞭩񋕇𬀻𡙰􃮜񀮓󉫋󀎿򮇱񋦓򐘻󗛑򃬀𾱳󀦑􋎩󩳷񊅒򟘆𤁰󽤘𝈐𮰘􄀛򏴆򹻂𭱋𡽯􃌴𝕑򏗵𚅡𯬀􄻿󎳴𕁮󽼇􏷰􏏺􅀀󰋵󗶰񯸞𣃰񟳼𗆯󁇾𚼿򂜐𛾐򰣾􄅮󒷺𑿠񒘇𽊰񾯮󟑎񣜪󟼡𠐘𡀹󸧣󝴯𿫥񮽞󯊴𽼡񴐆󼾮򲋽𬈾𮰄𐆑󰋫󱹽􍳳󹼶𞨂􍵍򰐋񢿐񠋩􃁯󡛺􍿰𿷣􏿢񟴵𠃍󀏷􅿐􏸥𗂽􀸓󿕰𰠛󣄱𐰄󮂐𳏽􉌎򾽏󽊱󟻽񡇐󶜡𖁏񡀧𘂯󟟸𫁮򲧼󗵾񎳳󷃾񱜊𙼞򯀂𿖾򟐆𖅟򏬢􈾟󀫻𕺝򱗤󽁟󎄅𯽠񐇬𑃌􁰁𦃒󯇾􇾀󐫾𓽮򟼻𮂰󡟾𫂞񑌗􎇏򰟺󮈳򿅤𖆢񼨍𗌟򽑣􀹛񾘍򑵕𭠱𷻯󵨺𡘷􏋽􌼿􏇭𓂐񀄊𜾰񳀄􍻱񐼕𬼏򯿽𙳀򾴭􇇀򢷡𓷍񱄆𯀍񑿽񟾁􀻷􉐠򜬗𙿿𾔅𩁠𰛲􊁿򰤄􅁐񰠃􉁎񏿲𓿏򟯹𕿟򏸢𐿁􁈆󿁝񡷿𪈍󟳼􄂱𿷢􇹜񁯼􉼾󀤁􄺾󟷝𵀿򰰄󾾿𾀆🼿󟫲􀇱񡄛𛂁󏻶𥾯񲀔𖈎񀯯𐊠􎸑𖃯򱸀󣇯𢣣𡂟󡀢𖾠𮿶𵳀󯀣􍺿򟬊􋂟󿴀𠽀񾼋𗽯򯷼􌁰󠰊𓁯񯴁𾃁򠨈𬺿󯗢𐃐򠟩􎽾󟃪𘼿񀛼𔿏򟐕󻿯񍏸𞅟󀃿􄂯󯯻𑽰󏯠𙼱𰼁􉁿򏋽􉂟򿿵󟀱󰌑􅁟󮼈𝁐򀘔𗋀􂕈󿁮񐯴𕺀𤿬􍵐򟌌􌼏󯏫􇁟􏐅𝺑🜝􂅡񰗪􍷏󯈋󲁿򼓐􏻑󫸕𨄯򟐀󤼢𝠍󺋮󢔊􆰿󁏝𙾐𽐏𝻿񞫶𣾯񠛰𒃿󟸇𤂱񐯿𣀯󟇻𒁠󀜅󺁐𮸉󻿑򠈁𯁱𠨅􄂀񡄚𙁏򟫽􈾲𯇯􊉝𑁗𼀯􀬊􎿰𐛶􏀏󏐝𛽾󀛯𴃐񟻽𒀠񠰌𑺒򍼔𤽐񀷊𒀏򟘃𞁠𝰑󺹰󿴍􏁿񂨃􃑟󮣴􅾏󏈈𒼟򐠀􈿿򟬈𙽟𞿟𖽰򑏷𐾿󲰁􊴀򠟶𙿀񿬁􍻰𠈖𥁑񟤃􀂐񏟾􎿀𠤁𯽟𠔄𑄿󾰉􄼠􀛼𜄎񑐁𸃰򠰃𙁮򿐋𕀮󐬑󣹝󑃾𽾯𯸎􎺐򿫫󲊲񰋛𖂾𱷜󽂟􋏑􂽹󀧢𑻯􀛿𔀐񟗽󽀿񀨅𚁏𠨅􉹀𐀁󳀠𐠒􋼐񭰙𕿡򟔆󦿠󞌇󽊏򟜦𘹰򢓨𚽝󿋭􆸯󠔳󨶑򞳙𖆽򐈖󨁒𕤎𮗐񟐉󙁿􏘫𞂏󽀑𠻠򎳸𬄀󿸄􊿢󏨏𤾿󑘊𐀞𐐔𖆏񐡂񩶮􎃼􏼬񁋻􇂐򠣞􋁮񿳦􄁞򡈟􎂯򌳯𛬽񏻈𩸐򯤀𡿿𿜅􌶡򁴔𦷴󀫌𫀀𿻱𙼞󺲅𛾯𞬎􊁯򿷻𢃱𯌈𙺯򡃞𜅰󂐅󽂠🸆𘹏󡄖󢽟򎌃𞃟􏰛􀁑􃫽􁂰𾻾􎽀𐄊󥀱􌿾􃾲𿀁𖾀񀯳𙈮󠃮𑾁򯘀󽼡񐠊􏄰𐯙󶿰󁈁􎽏򀸎𗀠񰜖􆾞󏬝𔃍񯜞󹁀򱷱𐋏񠔏𐅏򠛼𙁯򿧽𓃰󀔉􋽠񟰐𗀟󐟽𑇯񰃦􈁽󯗢𚃰𰌃􁀮󯘄􊽀񞔌􏃿𮀏􊀯󭸃􏒰󏬟𓽠򿌇𔽟򟐞󴀀􏧸𝆺𝅥𝅯񿜇􂿏񏨋􆂠򮰍􋃒񀘀𙼱񿤙􋃁󐜢􊼐􏘈𤼡󟨁𒏠𯼏🽯񠛈􎁿󑃽𚷰󂫞𴺢𐷴񇁭򁜉􁂠񟓎􃼝򏃕􌹐𰀅𳾯񟏼󬸟򰗲󫱍񞻫𒆿񱇶󠵐񐰏􋾰󢗿𝂏򐜁𐁱𑯺􉼟򲈇􊸯򯈀𤿀𾨏𲋱񡐎𛈰񳋨󪁾񟌰󾂪򾣉󳄭􎿟򏁟񯓩񆿤𔴄𨊑備􇀐󀐍𙄱򡯻𩾢𡤇􋿏󯀘𔇀󰸗𯁍􏋾󽽟򐰁𓁰򰀈𒶠𠳴𔁯􏼡󻁐𑋬􅺻𰿬𝸯𑛴􅃀𐌌󪿎񱼘𙻠񯸑𓍟񯟬𭾯󼶹􌿡𡯞𙶠񀤆󸾍񮟭𭍱򀴳𓹀񋜀􄽏󭴘󷥎󿠊𢄏󿏴􊀟񰐋𑁮𮰄􃁰񟼇􈀯򠗯𐁯򫧺􇿂񯳹􎂿󏈅𔻾򐤃􅀏񏫾󿾮𰃷𓵀񰫜󒁡񿐙󻀟󿌄𣿰𾔙􂊽𿰐󼿠񞨋􈼿𢨤𧋱򏯶􂊢𠻱􍊰񢰗󦋮𡇮􉀛򠠻𢾯򐜍𙈐񢯘􋂠󁨒􎺯񀌁𓀰򐠎𞁱𾼯𕾑𯿹𖾯󯧴􃿱񟯼􄻠񡄙󵿎񟴓󞀏򡜊𐆐󽼏󻽟񐯐􍽎󚬁󾃀􏄀󺆰񿟽𗾐򟸖𞂀􃌌􁃽򟓾􋃯񏼄󍀠񿴷􀿯򮬅𧁐𠧬􀉀򠘙𗁱󞷂𸻰񒔮𖈎􀸫􌆏𐤕󪅁򒴅𕇱𡘄𛂟񿴴􀁐񎘇񽓁򣔌𐅡򁯯𝀑𡤄𗁭󀓿𯊀󠫞􌁀񯏽𣂁󯨛𫿿𐬤􈾡𐗩𑆞󿠙𩂀򓘉𒋀񯜊𓻐򿯵𡀑𞻼󷺯𿈄􄅠򐇪𕄜񿄚􍁟􁤋󴅟󿻾􉀎𠘔󁹾򂘅􎁍񿗿𕼱𒫺𤀤񀘄􊀾򀘇􋋀񾓊􇍽𬲰𶱐򏲶𨀯󭼙𲵱󐈴𖸒򑿉𚆝󂤌򦪟񜻧􂾒񍏼𑶯󑌈􍂏󯤀🎀񞟺𖃐򡧽𫂬􌸇🲠񡗣𤈀𡗡𒾁󐃯𳾫񬻠𭧾󂻧񠅽򿜉񐀄񳷮𗁞񟬍󵁿󟯾𑁐𐧱􏄁󠄅𗁞󐟳𓺞򠛿󈺮󞘎𢁾󠄛􆅁񠐡𘄟𱠜󞃡񰫺􅾰󳄨􃂽񑈊𢴏󾸔񋽏򠄃񀆢𮜍𩅲򀛞𘅎􀈎􂓀񰔗􌀏𳐚𣻯񂼆񀆝𓟣𳼀򢊴𚎑񟗺􊃒󡌄𬵰򠔐􇃯􀷿􇀯򿫸𫿏򁷻𪋠𞛱𩿏𿄇𚂀𰓤𜼡򾌃󙱓􀬕𤹒񀝟󺈎򰌠񤄾𐨜𛊎򿛼󄁏𰸤󽃏󟬋𗽰󏧵􍅐򡋲𖾰񠗯𞿯󱏯𛃞򯣕󫰱񯗸𼿟𰜈񄿠񋻡􂈎񠋖𒕮񯼋󐺽󍈠𑸾󋼉􊁁򎫮󭿒񿛾𞽞󮴗🶐񑟩󼾾񐣰󜅞󿜚󽁀񟌡𘿐𠟺􉅾𢃿𐾏򾀂􏻡򟿩󭄟񜻐􋿛򑟶󣄮􀏝𔑯񀜄񉃀􁼇򵄢󎌒􎲐񿐅󳾱𯜂𡿱񠈐𐀀𞏿􋾎񐘨󩿀񿜜􈼐𲬏𒏾񮟱𫲰󰟞𭾰󐳼𱸠񭬚􋹠򐏾􎅏󀤆󘺟򱣟󼸳񠓫𬰮󠤄􄃯􎷧𣌿񝐕𘼏򔳮󺼭𽀅󷄟򟘎󹃠񎨋􎁡򰨊􍽯񀠃𜿀󃃾𩁁𐛛󹀢񍫨󷀾󁄅󚈐񏣸𜂿󀬝𺅏󂜌󸇜󮸅𕮝񿫳򜽑򀀇𙿾󀳹𓁠򐰇􏻀󰐜𜀿򏫶𓁀񎓭􌿼􀣸􇃐񐜂𙾐񀔂󻹿򐈔􋿁򏓹𔶀򯋿󫅰󢂼􅅀񞌂𙶐🸂𝀏󐓪𧽟񑟾𓻰𒳹𖾢񿐈𚆒򟘼󕉁񅔗󉊋򍸩󜽌񣾾󛏝򉋝񘀬򌾲󘄂󒘄􊿯󁼊􎼑𐧷􇂰񐇸𯁰𰗷󼽑򟨁􃾞󿸞􄾟񀧮𑿠򰣰𙾯򐫳𔹎򀗴𡀯񿛾􄿐񟸕􉿁񿻹𐻐񏿼𘁰񯼂𚹟󰔆𜀑𰗽􇇀񟷺𨺀𰰐𚃁񑻡𑁞󁄆𕼰񎴆𣃱򱼌𒆯򬐔􆿁񑘋𘺱𠻴􆽿􀘋𒽰󀌗𲄁𞧸𿼯󡠄𖽮򀌔𸿂񡷸󿂾򟴂􅂡񟧰􇻎󯤃𐷝򟋽󨂿󿟺󷶏𰋭􃻃󏤐𝂟򮜈𭻯򠸫𓇠𐠞𓾬󟤝𕂟󱌲𡌰񏳭􈹰󐘉𤿰񽰂𩷀𿰀􋁑🛗𚺐񿋺󴀰򾘇󺺠񿋶𛺎򿴎𐀑񼬁􎿾򿧺𑿏򱻹🾾񮰆𘴞𮬝󫻰􋧿􉁾󏤂󱽱𒬉􆈿񭗾𤼐𯖬𗂽򫛣𓿮󾴄􃺠𐔀𑀮𐛱𦾐񏏸𚾡𰘑􍽏򡛦󠀐񏜂􏂏󁐈􆾯񐸓𒻐򰀎𐁮񿳱􍇯􁧰􍈂򟻾𝄟򏼟􇾠񟻾𵂁񟴑􊿱󏷳􍀱𐤃𔾿󓀚𘽲򝘋􆄟󀳻𩂐𐛾𔈡񔟺􏆰𑈄􊂐􎨙􏣁𐬐𙲿󒃶𓼱񐏽􌿿󡈃󭊯󲯮𛃐񐷭􁺱񴣸𞄰𑣸𔿰񏤆𝀁򿜡𰄝󁀆𑾢򏗯𕆁򰬆󻆎񐈂𒂱𿯾𞃀󮬙𔃁򏈆󺁎󠠓𝻟񁯖𪹾򿫵𒸀𐤁𙅟𰌄𗃿򠐅𒸟񐬕𙷟󁠆󰃎񬹉𚿡𯌣􌀏򏠆𕀁򢓽𗆟򑷒𙴿􂯰􅃞𐸊񐴿󾏘󴻡🄒𙁯񑛏𙸾󠗸􊼠񁈄𝃑𮰁􄄜𡿌𫆝򂀎󚽠􀏺𝃡􁸇􎾝󐏵􈈂󾜋𗾃񐆌􅇲򽧡𬂡󟤈􏁰󏰙􀸐򟐬󹽯񰣻𚿟򱏦𗌔󐟴𥾡󯀞𺂎򰌈𙄟󐤧𝉮򀤆𡾟󯨑𚽏񢤿􏼟𡬔󺊠􎣱􂁂󠌔󡂏󎋷􍀯򐌕􃁻򾷲󵇀񠤗󽾑𞿵𑃯󿠐󴂏򐠈􄁿󞠁𕁏󐇷􊂟񯨃􅀐􁈋𤂐𰘌𗁏򰴎𮀀󀬁􌂢򯨑􅉑񰛿󿻍񾀑𐼫􁐣󲆢𯐳󨑮󲫞􁆃򁲯􍉀󿆩󺠝􏰔􉓠񠿾􇇯󡼈󂊏򥃺𛀯򐙄𓫡􀟷񏃀󱓢𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐄃􇀯􀣻𤂏񿫴𞄰𾴊𐃠𐛦􌼟󡻿𩼏󢀨𡀠򀼈􏁀󐃻􌁐𰷷􄅏񞛵􃁰񟫴𔾱񑜍􊅰􏤈𢹯򱋰􇁏򟨗􇁯󐗯󸇏򑓺􄁀𰔆𛃀񐃻󼅎񮣹𙄠񐟼𞸀񠈊𐀀󏳼🃠򯻾􎺏󟯍󶂮􀧵𖀠򯻷􏽠𰄉𕹐􏨅󿿠򐤜􆽠񍳭𑁲򰧹􅃠󯔒𑃯򟤂𲇀𯀚𝇟񀓸􎁞򐠄𜅯򢣦𘿢񟧼𗼟򀬇𔂯𯟸􈿍󡤓􆃰򱇹𚾏󎜈𒹇􇽿򏠗􇾁򑟸𨆁򑠜򷾁򲙨𨆁󜟸𨅿􆟴򷴃𕳰򱳲𕅡􎐧𨽳򡘕󦆠񛸙񓇱󾘓𦼱󞃮􍺾񟃅𨽏񲋬󻃏𲜐𢉝򲐌𣃎򂆬󽽏󨎻􍱀𰓳󘳀󱇦􈇎򮀖󛈾𑯾􈷾񿿶𖀾񒷻􀿮󍠄𙋁񡟶𘿭󎌞􏶑󜧮􂇾򿔨󸺽󎴏󙺟󑈛𑁣𒜐𤅾󦈟􋁯𐐾񫉬𰰙𳅐򁐃𯼀􂘣򏀃󃨤𮂞󢇡񳅟𰗱􆇢󲯒𞁡򰯯𤄀񏟲𗀤󐹳񯹀򍰜􂼝񀠰󿍲𠜫􎖽񁸗󘋳򓟸󵅰􀟑󵰊𯝦𶺯񃌈󅳥񯣘𦵂𨄴󍚒􌎷򯌑󮫟񷌅򂯆􎈂𐀤󶄠򯰂𩻲󠄐󥆠񠌹𖅏󟿰󾃍򱛻𤾿􀛢󜏐񡠆𤀀󀫻𢾐򼬇𨷠󑼒􍻠񀗡󔂏򒛶𔷝󀘎􈀐񎰄𙺁񐗬🄮󍴂󳽏𮀲𞽡񎸙􁸯򏟬𡾬󟠔􋿁򀣰𜀰򰴔𗅞򀬀󪆡𿧲􆂊񡘠𩃟򏉆𓹠󮟶񇈲󍄯𐑡񟟼󼶰򯘊􃜱򕴯񎏑򱃼􊖾򝌌󾸁񡌬󐌟񲔡󸁎󏐙􃀢񦈕񧌯򭄊􄄰򎀖􋾏󐛷󭻯񞏲󫁠󟰑𓾿񟿡󅺻񑔤󗹀򐬉𨿑񎣭􎮟󌡳󧺸𭤇𝇎􁈒󱿛򎇉񊻝񜗞𰽯󁬦󯁁񯘦􁓫򠯲󍈓𡼒􁂰󾃼󦼟񏏻󵄁🛟𓃯򀿾𯄟󁧉𦃯𐨆𤽏𿨖󦂏򭘁􁽻󮀈𗺑񑟲𒆮񁯤𻲠񎋘𩈁󢻬🂿🯭󴼯񞳠󱆟𐌘𝻀󐴌𫅑􎐕󿺑󑠛𚻐򡧜􍵮󮀔𭿏򡯿񎂮󏯬􇽒񰟵𐄰𐋿󵿏󀋾𓺁񰁅񀇿񑟼𪀃􀳼􏂏󏓹𑆰򯓧𗼁󡗗𒿏󁳞𗅴򮳤󙶠𯛞𓆿𑌎𚁞񳖲􎸝󀛿𠂯񠛽􏹞󎿝");
static const Tensor<32,24> D45_code(U"󫮧񣶶􀃳󴟁򰏣􀣏񍭗󥂿񭊐󫴄񬵓󬰥𮏰𱱀񎟄𜼾񫝩򣴙壷󰊷򓏡󅓍񎼵󃀾󚒆񓸻𐍃􄋖񺏭񛬒񍕓񋔾𔢡𣾟򓧣󽳚򿯑񦟲񌁮𒬻򳩣񣮙􈖓󇢱𶎿𒎫񋖐󄄻񀼤󣯑􅌓󊖼񝎽򶶃񋢘񣤻󾶉񃮽𫙓󁚷𾎹𭔊񋇭𖄻􋊦򳮰𕚣󍊏􆎡򶈄񋳴󸴻𥜡񣮔󾈳󄽌򂎸󺬽񦊵􎳉񇅁𿩢򫃩🄃򙎿򔸍𬶰񀡝󯊒񴌫𨋌􎧶󑅀𝯦𪅖󶍌򫹰򶫛𞍑򓐬󧸿𚗕𨘟񼄕󱻷􁸠󍯲񝤅𓀳𑿡󘴏񩨄󽮚򥐆􃾰󁧱񄵥񛇰򼲽󢄹󬅍񫗊𳄊𛴳󦱨򿄧𔁂񾬆𧐝󐄹𥔞񥙌󚴁򑜝𮫚񢏼񗀜񩨘𝆡𱗭􄲰򛋼􂵍𔏻񕽒􈡹򮲉򨆁񑟺󣘖󋠟󐯍򒷸󈅷񢽛񘄀󯟼򣈥󏺗􇌿𓳍񷹿􈹲򁇌🐿𯬑𢍁򎧘𜳾򳄦󗬱񂄔񪐻󠏦󄍡󯠂󭿿𡈅򴋝󊸷𖶿񿐈󩅴򀦳𘾡򯫶󶉲󡤸񢈎󢬯󣸌񞓝𮒰𺔭􌂭􀋪􁐫󂣺񌀛󥂊򻹽𭳌󿊎𖿗􋶜𮜬𴀽񄟪􅍕󐊽𮶎󯄐񎊞𣄫𳅿򓿺𡺭񀔛󋁷񐝰𺐢𔾦󦷮𝜃𤆼𝧘𪈱𻇒󓹣򩣤𕽁𱵬򳔢𞥀񁢱𒣐󏅒񽣫񮾍򃁉𐓐񻢕🏵𴐅񗸏𭖺񝷸𡑸񁅯񓳧󔘲򉁆񳋤󿅊󖏽𺘙𳹻򧼣񰉧񺾸𥚾󳠸􀔣򚟧𺰊񁟬𝾡񰗀𰆀󷎟󂇯󟼵𕁒򟀈󲑁𘋴󗌾󈾺𤵭򍏟𢄽񎟮𓬾򿫗󽸂󯔏򽁮򬗌𪒛򪷔󩆞򏠪󥁏񳸚𮸍򭭦𪠝󟰕󙉿񴬩񃳍􁨩𼊏󄣩󒓶񌏜󡏭𿨫󧃂󳆾󍶠񟐯𤷱񏀎񗑎􌦸􁱡󎏣󰌟󎶳󋊼􂘇󓂫󟴜𚩋񮀗􄁠񭳝𔶾񆛗𙑀򯌁󣾌􋌇򁁒󡜄򑠕󷽟򏀼𤵠𛶧􊀃򑅄񹹪𝃅𔔫򒟾󝤍򏈑񿱿󼈍𸇭𐗧􀗚񶘱򮿀𮆁򿇾󡇬򓀈􆰛򍳥𯖞񼨞񕿳񾀙𼯯򞼾󲅤󝤕𮾮򯆘􉀣򰨠𽳍򢌇𤶑󡼼󬀌򏗣󚽾񝄑􀸓􁼚");
static const Tensor<72,24> D45_compare(U"𧋜󋰨񤆳󶚺󠏑󼘝󎢱򷶽𙅔󛱬󏏳󻺛򐎸񷧅񌙞񈰽񁩠𓻯񡈳󱣺񨏍󺶬񍀞􍀽󡤀􋻱𺚛󠘖􉏔񨄂񎁩󡠽񭊋󛲡򘖣󹏎򂯚󼬈󌬯󸔻󙨒񃯕򜓳󊖂򗎾򤽸񋔉񫄻򬸕񣯇󧞣󎅶򜎷򧣃񊫾񫬻󲾄򳮦򞘳󈟤򐎱𳍱񋮫򈈻򘝛񣮝𿦃󍯁򜎻񴄾񋟮𦘻򎌃􃮣򇌣󀐈𦎽񁏩󏷾󑗾󬵁󑓕󳽚򱘳𺻀򵏫􈯐𴨍󛈳󏯓񏽀񛠲𔯿󬼭񅍒񻔉񟍪򣅋󌯢񡳖􅐣򺤒𼸄𻒸󍲤󆤔󸷯񡗦󬋑𸻑𖈏񱽇󭆮𬃑󙈳񒓊𩇱󁯻􇿂񞛙􊌾󒷬􉁐𰳍𢙳󰫧􍍎񫰫􎸑񎀷󚋤𿠿󉼌𮁄󲾤􁋝󎍐񰃿𛀣򁴯🼞򰳺􀁐򎹂􄄡𰌦󘽱🫻𬺑󿷹󯄁𱃼󵎠򽄡𶿯󂀝􋂀򋈓󤿟񠼦🅹򏟯􂾞򟿠𚀢􏟾􍁒񰮹𔾲񡴔󹹀񑗓􎶏𲐄󴸐񠼅􂳢𐟡𞀎񑜤𝉀򄠈􄋠󂔈򱀦󟏾𣠕򮌸򿶘𠐢󥺽󾹿𖋡􀃛􈓯󽫪𞍭𲳩󕾱󓄒󭜜򱷁󌗬􍹁𦱞𖀏󭻷􌟹𡱧􆔍񯵺𞫳𴽊񢕩𡸮򎴔󕕜𫃹􈌏򒽚򫑍󅤩󗵇􂴦󿿁񮋑𵉡򂜊𕹇􃧭񈄰򡀒𙾀􂏹򼻾𰴁𬒝󰒾𐸍󂐷𒼡𠣿𲁱𠎪􈳮񽇔𰽍򿜌𙱡󐼘𚻣𿮷𖼡񤇞𺶠򞃪󫉿򮗝󾃥򠠬𜿁򢗭𳿽󰋴􅂏󑄑𢼞񀸦􇿝򮳿󨄁񟧟􇄅򜟼𮿠𓇐𪊀󰠉󳉌𮃖𾼏𡰒󫼭񁣝􂑡𐳧󷸡𡪴𵽿򝼧􉵒򞟓􄸁񰌈񌽢񀏚󨅡񍌢񓹛􂜭󤉾񰔶𖊟󢌌𱊽򰫽𧈐򑐌𮈯󿴃󾼞𮰡󵿯򂋎𷄡𠫠񀈃󒠎󫆟􎼓􁊀񿠮􈄱񀈫􂵝򰼌􂵎𐺪󞊁𝔋񸿟𼬫󛱱񟋦󵁏򽬑𗶲򼘆𝶮򑘧𦱒񏄚􇉁򞣚󩸓𻤐𳵮򒟵􌄯񱣽𦍯񰈁𓃯󐗡𤈏򨆁򏎸𭕿򑲣󰸃򑅸𮫾򑈆񁴕򑁏𰸌𛅞񼏼𨾀🬧󭸐󳀋񄶀󞸒󒋃򐳚𔆏񏠤𷁀񱣶𨳝󱯾􁹐򐰤𭅠򀘉𒂱𱵉􄂡򡌅󘽂񌳡􆽯󥸋󱵀𫷦𰺟򰫫񎸀񞜃𖂠󰠐𙿂𿬬􀵯񲠋𚄠󞸇􄈐񡤁󼻍񏤌􈻠񐨊𳄯񎓚󫨲󀤑󹉪󏈋𪔃񧿓򦄃񼰔񚿏󵈙𙂞󓳾񙇐񿧨󳄽񳠛񌏍􄇿󬃄򱈉􅉀񾄹𘺂󎛳𖷽󰯮򾕇􏃏񎽸𬜞𰻂󫨙󸨔􇼂񁪊񆄗􄍔𼋌􂉦񽀻񨀳𾳟񚈍񽇑𷐝󟸛𼼟򒟠󯚰󮻈𞶮𑟁󻖂𑓂󣽏񂰴𛳣󎨅򺆡򁻨𡾎򾭀񦈰񰔁𛆮򑫾𖀐򐥇󹈞񐐤𖽂򀧒񆄐񿔒𑿁񑐜󮄟񾓨󼄯񏯘󾄝򮮽󸄟𠜅􁆯󟌥𑁢𐌊󺂡򒧵􂀰𰣜􄁡򟣞􌄀񜸏𑄏􂬝𓄯񐼮􁲏򟬾𭁰󡘙𑿯📦򏽟󎈌𱅿򑳤𜅟󾤋󼃯󐇸􄊮󰽕􎃾𯶼􅄎򯸁𓾞򀫌󃎰𒫽󲻀򡴈󁄐񏸱􍳔󀛿󧀻🧱􋾯򁏲􏽡󐋁􏄰򀷼󱀏🗔􁷐񰫦󞈱󭡀􊹯򭘮󸇃򲤘󷼁󱀜򣲑򁸌󟈡򍔙􇽿􍸣󽰠񾘇𞊟𽴡󳬠򠄝󽹎󱌞𘯰񏇾𖅝򯣇􆱰򮅆𚷞𤛋󮌐񞈓󞋬򠱛𣉞򀳠𕌼򠊽𾾟񟐆󼃏󏿲􇄿򎬄󯇲񟿧𰂏󍸌𚈀󭬌𪺿񫜁󨻓鐕𖶏񼼑􋀛򀿫𴺍􁈞񛀎񰷕𢈰񿜄󴷮󂋉󵅀򠟞𑅿𞰱𬃠򐣺󼄾󐤟𻅿󞘒𪀿󀐛󨆏𽇫􆇾񑀧𕃮񝟮𒀱񿓇􁄃򡇣𦹾􎚆𖷯񱳱󳺮񱎩𕳝󚰰𥷰󰻒󸃎󯓞𶺭򯺿𦁑񜗤󧾽􀼟𤾁򾿜𘁯򿐓󩑠𿠏􍈯򱇲񆷝񀹞󥵳񬛊􁿁򼌱򏂡񍿓􅾿𮄃򯹟󳗩򵾢󏄛򑀍񯩖𑾁񎣌󅖏𡨥􄊱󠃼𬼛򀬓𵶿󀔋𮽟򠫘􁽮񺠽𡽐󃗞𠿏򾯮𴼐𯳈񚃢񭠁󃆜󠧄񂈝񰐉𐊊򠣲𜌒񟈋𘂑𓫄󥵿񾬖𱳏𞛓𶵯򟀚􌊯򯤄𞾞󽰭🺀񐳲𒅀𜿥𯋟񁐒􇉞𞐒󹼮󿛣𙂾󂻽􈀄󌇻􊆮󟠆󐸽򓺗󶊲򮰎𬁰󎰀󷄍񁴈􂀎󯠇󰸑񎇨𮆐񐼇􊁐󀷿𪶰􏣽􁿟񀫨󱅞󠏵");
static const Tensor<24,8> D45_heads(U"󴘞󳱞򟵛󁊈񋯥􍂯󎽜􇖽񂶧𫸁򈛋󷤤򀏓𺠊񋩲򴘺𰲹򣬴񽞳󁇆񶎱򅬹񋰪򇠻򰲷󓬝󴏛􏐆󴫡񲛯򛳬񺪺󖸒򞘍𦈔򑖞􃗍󣐜𜹱򴉝𕼑𺟴󩾑𐏲𢉙𹮪񳾊񻍆𦰵󮈱𕍼󎅿𵀀򧌳󮦳􉤕򑷉򇼝󴇈񿼉𙆞𮖜񓷘򫗏򏵕𚴢񋏍󱑱󼁠󹓕𲒳񏶁󃻌󼄯􌇠󑫻񐨯򐋻򚀏򏤰􆂡򍐵󹴬򏻾􀄝򝣇𣱺𻴃򠮻񄴵𿆭󍯕󾏏󱟆󝬈𨄥󩇤򁸵𚐮򭸪򑛸񠧻󹀀");
static const Tensor<256,24> D46_context(U"𳛶񳱷񠱣󓐐񏏙򙊲񌀃򘤼񭏔􃵥񞆣󑶐񀏏񹠺󌂖𒜽𺼿񣳪򵍓󡽼񾏇򯢮񌙙򘶻𭮳񓲡򏼣󑡴𲮳𮦴񌱂󌦼񩵼񓰯񊸛󃏫򝏌򟌆񍄮񾜺󥡲󳬼𦋓󅲰񱎶񠸢񋩓󐄻󩸂򣬟􌎃󊀹𴎹򥰔񋒤񔘻򇃃񣭦򙐃󁅞񂎶󛄟񋅭򳼻򻻳򓯆󾊓󌐮񙎹􈗫񊯹򞬺􄨐󓯘񷊓󂇹񯎲񡃨􇻏񎜊𑿮󟔃􍉑򏫜􊾮򢓴􂷰򯓼𞀾󟧰󱂠񐗺󮂯󠬄􊃡򱘀񰺎󐫦𞆿𐿷𚀱񏳟𘼠򏠇񋹠򞣄󽿰𯄕𚿮𮬇𒁎󎨇𜹀򾴨󾽱񐀉𞿱𞄄􇄐򯰎􃃀󐄅𖆲󟳮􈂐󑐚􏁯򐰍🉁𠛰𗄡񐜕𥂞𱠟𘽎򾟲𨿣񮷵𷵍𱌋􅸞􋄂򯊯򯨁􍃯􀣻𕾀𰬋𑄏񐓻𗄐򏤂􇄏󿥄𧺟򾓳󰁟󟿢􉅠򡀖􄸎򽫶𱼮􍋸󻾐򿇼􍼍󡀇􊽀򏻸𖁱🠘𤾰󿴄󿾮򀰉🼢񯬆󿉱񐨝􇁯񎏟􁻯񟰉𒿡񰛴􅂏𱃹􈻑𢈂𖭞󯔑𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐃓􇀏󐯿𐂐񿐏􌺿򢈄𞿱򲿮𓃠򀬐𖀰񀿰􌀠񯳽𠿽󐸇𑀏𡤂𚀾􀣿𖃡󰗾􎼰񯗿𓀱𐌁🉰𠋾𛃏󏣺𓈎󠏼󽀟񑋩󶂿󰃱𙼀򰻺𝅏򟼄􋁱񀔏􌄀𿣲𙃡𠐇􎄟𐰀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𓨒󺿾򐣸𘻏󾧸𓹠󱛻󫿟󟔝􄻀󟫱𖿰𾻱􀾰񀌆𒺟􏧯𝻐󒐝􌺟󑇻𤉞󐴞󶂯󍫑𧃰󡟺񞳯򯇭󊸾󰸄󩺯񠋨􂂢󏻬􍀑񠘒󵽌򟸀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𞟹𗽰򝯣𑅿󰛹𑈀􀃻􊀏򯨈􄁽𰷿􇂿󿴇􎹀񠋻􊽠󀔚􋃀󎿽𑰟񰴄𪈾򰏸󲂀𯏺𕾀򰤎𔽰列󘾯󯐈𕿏🋸􉿟𐟭𧿑򀀘𡽲񐀑𠃀򰗬󿃀󿋲𛃁󀷻𥀏񐨚𮾀󰀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀃𱓫𑹐񽴓􂂾𐔍𗉡󀓔󻺮򒴑􂆿󮯻􍽟񿧨󽃐񐋳󵂏򟏻􀄢󳜁𥿰𯴃󣃿􀰤𧂯𿄞𝁑񀘝􇆀􍳆􀁯󏣽􋽠󲻴𐀑𑬎🺯򱷟󊼑񋬉𝼾󏭿𕂞󀐘𗼯񀀐񅼾񻛲􋂾🛼􁀾𿏲🻀󮷾𚂟󿨋𝇿򏇾􏱐󀠀𞄏򀄉􅀏󠤇􊀰񡜈𚿾󭜀󆾟񐈌󲁿񐇅𙾰𠔉𕀀􏹆𜸟𐀀􋼟񟈤𐁀񎳳𗾯󾻾𕅰񀗟𘹿򢯰𐀏򱔋􅃁򏷲􃃯񱈗𗽁𰬊𜁑𑗺𐿱𠐇􋃰񁄈𑂟􏳿𑺱񿰆𙊱􎔇󺀮𠗲􁺿񰯮𩅠𾀄􏺢󐏮󽁎󯴏𚾯񿄋𘁰񠃼􆾿𯫸󻇱󿼜𕁿􁼉🁀􀇹􎹽򐨚𞆀󴒻󰽾󮏷􂃲񏧾􇿟򏫵𦶐䳸􆿁𜐌􍽎𑸠􍾂񠀖𑊢򱧖󻅞򱠈𚼀󒸹𰽎򐓭𑺏󰜐􉿟􏤏𝀿񰏿􂾯񏼂􃁀񟼀􉼠𿿖𐿰񯫡𤀱񰰃𷾿󏿖󽆿񏼆󻽠󽗸𞿞󰘋𞀏񽿛󩃰񽀋􁁠򿈊󿁭󾿦󷾯񱈐𤀟􁛿𕿢󯘆𔺿󁤑󹿀򏠈𙀮򿏭𧼁񐴆𑿯񁬇𖂐򟰀𒂏􏰆􄁀󯼆𝽠𐈁􊃏󐛼󿃯򠈗􅿠񟠁🁯񠈒󵻞󠌼􌅱񀴤󻂠󭰃𴼮񡠈𹆐𱃗󊀐󟔑𦂱򏘦🄑񏌔􍃠􁌑𢁀򮜕􌀿𰻝􇄀𯇶𒻀󯔍𒉟񟃺🈞񁏾􍾑񞰀🈟񿼒𮻡𑄉󮅠񠇦􍀠򑻻󩁾򟤂􊅯󡐋𖹾􀟼􎀐򰌀𝼾򯫳𖿏󠴑􉽟𰋲􇄯𝼌𙼀𰏷􊂯򐠂􋂀򐷻🄟󐗰􁅏񿘊𑂰𿇦𔀀񟰞𩾒󍷱􇹑򠛝􎃾򠷨􏋭򝬑🺑񏬌𩁠􀜍𩁑򯜅𛼟𡈁𫻁󐈃􅂾򿇻􍸿􂏯𡺱񁇼􇂿񞿭􊄎򯿝𙽮򯿨􊄑󏋬𓼒𿴇𘃐񑨝󚄯𭠋𲃲󲣷𐄎󠏯􌽯􀏹􊄟󐋵𛁎񿨉󶼿񾈀􁁯򾣓𧃠󟨣􆁰򞬖􎺀󰘈􋃐𯘜󿾀񿀇𓄀򠴊𗵝񞴅𴀰󐰆𑺰𠲬􍀏򏴔𗅣񀄓󧻯񀴖􀁀񰸘𴽱򱬦𦼡񞬏􅶠򰟾􅂀󮿷󸹠򍌂󶿝𑳱􄿿󮼅𘿢򞳩󺁮񿻫􅿟󞌈􏼐󡼈𕁿󏘕􊅰𼼈𜳮򞿿􊶁򞏿󝾯򟐆𝂡񑷹񉀼򮳫𑅏🧻𡅀񏿪􃆏󟀄􎀑󠃸􀄽򐀞𒂠󱏼𠀰񀣲𢀿򎸃🂱𿸃𒁠򤌈𝾿󟨚􂁿􎬒󿁿򀓳􇹮󀺼𓂿󯟭𞽐򐀎𔾀񑻿􆹿􀳾􌀞󱗻􎅯򏓹𝾟񐐵󶼯𿨇𤅰𠷽󃽀񏇫󳁐󎨂􊿀𠋦𗄯򀯳󿂑󠜌􃀞󏶽􃄀𿻺󴽰𝷵𧿟񟯹𔄠񟯳󧿟󌘇𗃀刅􈃼󿻽󷂯󐌅􈀯񲣺󿁞𯸅🂢񡄝􁄀񁓥󽇐򁧪🈿񁠔𘜀򏴃󿁏𯯳𤿟󠫹󦄐𾏴󯈡򳰆𛁿􀼄􃀟󟔬􈅞􏴂􈀠񀰘𖋲󏏋􊂟񏣹󯼁񓧭𙻱񲄨􋰟򡐚󣽐𢴀􍀑𡃿􍿰󯔚𛾡񐬛􁂁񐌨𞽲𯫵􎃍󞯶􌻱񟷡􉾀񐗟􈽁𑌸𓁲𠈏𡁭􁈁𜾟𰐉􀄯񿈔􇻽񐔊􊄱󁔈𖾿󡯣𝀯𮘠𜂠󎨇󱈿񡙔􇃀񀴘􍅏򴸝􋆑򞿰𙀎󬅇񷂰񂀃𓁐򰼃𓀐򿔓𖽠󐨖󼂱񰄦𛾲򏯸􌀎񾧺􈽱𯟢􋾰񰟤􊿁񀬵􏀡򟴆𔇎񑘀𞀟򰄉􊁠𯼊𒁮󐔋􉆠򁟶𣼰󾜏􇃰񞸔􆇯񐃻𥎡󐤿􋁿񎼁󼀾󀨇󿺿􏌄𑹟򠔓􊋏󠠅􂿯򂻪𦀁𠬉𓾐󯔇𚀢񁨄􏄒󏴋𣽲󏘂􇽯񰓻󯃠󂃬𚊞򂤈𒓀񏏫􎾏🰁𒀿񯓦𞿠􎄁􆇿񄛴󚄯󡄗𯺢𑀍𔀏𮼁􁾎󑔫􈵐򡜎𣿀񿋳𝿡𑿶𓺿򏌖𙸀񰐘𪅯󂴂𠁰🫤𘼁򏬊󴾠󿴉󷺱񁟳񀼭򁇿𤃑􀈀􆾡󟳴󲆀񁻺𬓯򑐖𔈐󠔇𗇐🜆񌾯󁠇􆿀񞗲󺺰򐴅𜂐񰴞𰃟􀐙󭀮򟏳𙁐񡈽󪿱񟿷𔾐񑯽􀽐񠋵𓀾񀤊𒶯򱈇𨂮򟈀𒂐񠗳𐻿򠰏𞽟򰘁􃂢🰎𙽳񏴇􋀡򯳮􂇟񁐢󽄟񐗯􌀼򀤗𝿀񿤊𕄠󏿹􌀰򁄎🄏􀼇𕺂󰠑󺁡􁼀󴄀񎏷􆄿򠟙􌿏񠟸􋹡񠁌𚃟򯷥𙿢񠻸􊻟󐼄🏟񓃖􅅟񿀆􍂀𐗴𐻟񠰍𙽐𠔅􃃢𠄌𓿣񐔈􌁱񯛴􄈏񑄡􀄏򀇨􋿬򠘛𚽠񰠏􇆀󐐅􄂐🨒􍃟󐼑𛽱󯼆󻄏񐧻𓼰𾯬𙃟󟔈􍂿𡌣𓂯󀜺𡂿󰸑󽿯󂧵𝇏򰿼􎷟󯟑􎈐񏟹𮄿𡴒🄞󐬑􂁿򯠅🄒𯷾󽀬􀷥𚁏񀈎󺸰𱟷􉿏󡫿𫈭򑐔􇖠񿓸􎊯🼒񝾠񲛹𳾐򞃺𚺏򱬒𖃲𰬃𮄑񰿱􆿐񿘇𡾁񰴖󼀾򑇘𣀏򾬧𗁾󎬌𕾞󠸗𩾱񣌌􏽰󤸝𗀐򰟦𓼤񏇼𲽡󑃶󠾠񜈁񄾐󐜌𚂯򮴖𝄏񡋻𧃀𰏰􂸠𢃵𜂰񟃳􅺠󠟱󻁠񾗵􊂏􀏱𒈠񒐂𽁿񀫫󏇏򞡏𞅑𱘏􎀐򐿨𵇰𿔎𚅟𿜛𝀐񳤁􆺁𢐍𚶟񰛲󛆑𡼄􎂟񯻫𥀰􀋸𛃿󠔌􌁭󀀗𤀁񏗴􃁰𯔆󷀐🷵𥁟􀻳𙿳򰬵𒽰񑌋􉻯򏤂𤽰𯬄𝂱񿇯𑃟򀄈󯃞󭷪􄌲򱔎𳀾𱼥𝾠񞣤𕄀󟴾𣂂򽼅𶆮򴰞𴅟󲣢񊉑󄋣𐂟󁬆𐁯񰗭𢁡𠏼𗃠𰤉􈀞𐘗𡀡󏛵􅁐😆󼀿󯧮𣀰𰯰𙀃򰔻𔺿󠨊𗂐򐀍𜀀𠄏𑀁񯟿𗃯󿴅𡂀񀇸𠽠󐠔𓀏󠼆🀯𿫥𞅀􀌤􉽟򠇼􇂏񐗺􁸱𠄉𖺠򀄼􍑐񮃶𑀠􁷽􍄯򠐆𘄯򿠑𢃿򀼄􊂀򏿵𒼱񑏺𕆏󯯷𫼑🋪􇴠😗􍉀񞗺􆽞󰧰𥀮񮔓𗄰򽿱𓕀򔳽􉅐񐷿𙽡𢃳𢻿󟤍𢅀򰏞𔁑𐗾𢅟􏼙𔃯󑈉􊽡񰬆􈾿򿀜𭆿󂐅􏽰󠯼𤿿󯛰󰾏󀨍󽾾󳜉񕀏𑤌𝂟񭛺𝂐󯬇𪁿󠫳􉄠𡷲𙳠󟛵𞂐񰛿𥁐񾼃𬽀񏿪𞹟񀄂𸂿󠔋󼍿󏬖􄁏󰛿𛁀򁐙􀼐󠌠𡀰𡴛𠁏򐜊󼾝󡋺𝸯򀛟𣍯񭰇𨀑񐓶􉼏󏠅𜀟򿫽󾂠򰐎𕀤󰏡􃾳򟟹𘑀󟜋𞅰𐓡􆻬򟠗􏀠󀄖􋽝󠗯􎂏󠷹𜿀򀇹𨿠񯀆􌾟򀻨􀁿񒈞𗅯򲣴🅀󯰊𜸲򁠥𖺑󰫿񚆮󀻺𤽯񢘘𣇒񯈗𰊠񎀆𧀀􀓷􊽟򯜅𖁯󯳽􂂠򯼉𓀤򀟧􃾓򏛹𔑐򯬍𝅿󠏡􃻼򯠗􌻀𐜐𐾞񠯷􋁐򀃶𡿠𰟻𢁟󏘋󶁡򏼇𙽿󯿷􆂏󠼃􎿟򐘈􇿏􀌻𜽏𯔲􆾏􄘄𓄠󡟸𑸞󯋋􈆟򞛹𑀐񿣪𞿿򑌆􈼑񏬇𢂰𑇶𑄾󐤐𑂱򞴍𓺠𰣿𞻀򀸄􂺁𾐁􍋑񰏩󼄯򎰇񓽀󠰖𳼐򾣟􍴐𲗼󪾠𱤉𙵠󮇨𘄐񐯻𐆡񐔣􅅾󐻼🆠񰀈𖀠𞳻􏾀񐃼􉺰򮿨𓾀񵣸􌾯𣰅𑂅򟴀𪆰洖󘽀񽳽𨼏􁗬􂹡򐫵𢽿󁔇􎇀󿔖𜺑󠘙󿻰󏓷􉄿򐇽󷸏򰯵𒾟򁨄􈀱񍧹󜻠𱄄󱾾🃲𣿰򟣹􅅑񰌉𜴟󯬼𜄟򠄨𤼐񲼉𚂰󰇾𘀎􃋨􁹯񰓮𐀟򿛺􌀯𯷾󸺏󁈅􎂑󞯰𗂔򰸃𗿑🼅􍅮󐐈􋾐񯛺􆷟񒃿𚻡񿤊𤂐𐗿󹆎󎤁𔄟񡐔𽂯򐐊𕄀🣨􏂏򟼉𑽁񮇦𔻱򠏯􅻏󑗽􌿠󑠋𣃀󞈖󿾿򐘑􍄐𱤓󾻎􁄏𓃾򱇱􃂐󀃰𖺀񐐆𦄾󾿦𭿽򮷮𢾀􀏰󿾱񀠋𓻟𠌘􌀏󡨇𚹯􁬂󾉏󏸃𑽾󿜐𕿰𐨁𖉐򟔆𗁏񿳭𒼟󿃽􉀐񱄇􊽰󐟶𵻯󀸐𥾠🼑𔁿󀼃𡂀𠧿􌿰𮬖􌁠򮼈􏁠󱸅􎿯񀗵􏀰񁀃𑃲򀄂􎂰󟯸􊀲𞴃􌻐𯐒󹹠󏸀􁂟𐨎􊥯𡧻𭾁𐳻􊂑򁈁𢁐򡯱􃼏򏄅󧄐񀳢􏼐𠫷􃃁򀳫𪻠񮷶𵀂󠧨󾆏􀛡𚂀󎘀􌻎􏃬𞆑𠻣󲇰񐛱𢾟򽘬𔈡𰬏􊾿󐟬􂸾􎧮󊁿󑈀􏁠򰘄􎃰񀈘𨁞󿬂􇹁񡃹􇭯𿷹𓼀𯬃󺅏󟠅𗾰򰘊𳃎𐇶󙼐𿰋𶁀𠧡𐿏𠜏􋅐􀇭🂐񁇘󽼎򱌢􄽰󟃾􇻀􎘘𙂏񯌑󴈰񏀅𡾁򠷷􈄯󐴓􅄎򾨉𜾭𡟲𝅘𝅥𱀄𚇯񮗹𘼁📦𪽠𰧶󼂣򁌒􈸀򁃷𒅁񀗿􅂠󟤅𘾿󱷻󡷭񠗹󡂀𑇲􀁯𠿰𘼏􀳥𙁁󿀰𺿢񀌂𕇀򱜘𦁠򑐑🀟񿘊𢼯󯧮𝂿󟻳𫁰񰤈􌀀𰣿􌁯񐐍􏁠󯘀𒀜𯘍𔆢񎨃􈸠򐇳􊁟򐨉𞁏򀯿􏲏򿷴𘁟󟃲􈾟󯀇󽅿󡜀𨄟򂐀􉾠󐀆󲉿𐏸󯽰𠇲𑿐𐴅𝈟񽷸􍂐񠋺𱾯􏷻􎀠𯳽􍁀󀈕𓼯򈅿򑠘𨅱򏟸𣂁򑠗􇾁򏠘𨇓򑎀򐤒𖁱򰐄􋄠򱀅𘿠񐫿𗼠󯴇𚂀򡈆𗆠񐓻𢂡𐔈􎁀򿼇􂃟󠜊𘂑𰘇𪁀񟬒𚄀񠣾𔂯􀟲𝿐򀨀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀎󎤙􃆸򴻆𧸘𭷾𐱐򟬁𪅯򇼂򑼿𡃼𠫕𽠐󺪎񠈀󮁿򯴛𞁵򾾦􊇭񐜆󾽿𠄥􇺿𿐃𝁠󰳶𺊡𞼓𚆀򟳮𚾱񲃽𭁐󲌛􃷐񴿬􁀐󿻴󬂿󬼏𔿋󾯷𐾐򁰅󴿠񱴡􊽡𯳬𑽠𒠐𴺮񁧘󏇡󐄐𨎋𽟹󻱏󏗲􎁀񐃰𔀟󡛡𚿐򿣵􏺀󰧾𥁟򏣪󼹐󡈌𠆏󀘊𨃟󀄘𑃟򀘕􊽡򐛳𤼡󯰑𛼀򐐋􈼑񍀧𻾰񮸆󲀝􌛼􋄁񎓾𖾑򂇿󳁽򰈣󮃅󟄅𣿾񀇹𙼐򁤂𗊞󀜃𖐲񾏏􊀰󰼉🂰󠤔𠁐𯸅𘀰񐌍𣺾𠄌𣈮򯷈𙇯򐬜􈄠󎜂𫼀𮿑𔋿񀭛𒹀񟷩𙼑𑄍𗂟􌜞𘶟𡈏񚇏􍿻𦾟󯨥𗻊󀔀􀻐񟏺𶁏򏟨𛀀𐈒𑃿򞼑􏂟򏇷𚆀񠇾𢿯򞳵𝿠򀰏𖻁񯈈𐁰󟬂𞾿򐏸􁂯󁘉󏁽󿸅󿲠𰧕𑁱򎏦𔾟񑌲􆽮񲣹􊿯󞻗𑼑򟏮􌸁򃘌𕆐𑹘󮽟𿬊𵀠񱔏𘆀𐠆󾆀󀘌𛃟񮳜􁃐򎴙𢀿󾧶𔃀񀤒􇀏򡗾𚆁򡟾𞀑񾧺󽷞񏫼𫂿𑸖𧁮񎴎𗄱󞃻􅄏񐳿􃈏𮯷􁄂񐋯􊅰񏏔􀁀🴸􄀁񠛸𩽱🣧𤄞􏓵𨂠񁐀󯄀󡷸𲽢󢯟󦵾􁋲𣽾🇧󳃂󒻞􉽰񮤏􊉱򮏝󟂮􎴎󽴾򾳩𞆒򀟦􃈾󯰀𫍁𞓨𬁮򀻩􅿏񮟽𘊎򐏯񄽏򾼜𬂏􎘾􁀡򀗷􇿟񀈁𤃮󟀳􁷿󎫱𜻟󃄅󾿐󐜖􀷿񑰯󿀏񓛾󬿞򠴊󻾁󠋵􉄰𠧽𐀰𒬗𠽳򾫠􅺠񡃺􄈮􀓹𚽱񏼂􋂟򀐐󾈞󎇯󯻐󞴉𧼞򡀂𜃀򿈆󺃏򰏶񈼀𮼠񃹯󭏹􋁑𿇪􃽮򁝇𺸰񯷣𓂠񲈢􈷋󟯼􍈭򏃰𜷀􂴐󩿟𔳮􈽰򁫺􆸒𯃱𝀏𯰊󵾁񡃷𡺲􀈋􏃟𯳵󾋞򿴔􅵿󯓾􏀏򠓯􇑐򟟼􅿠򿜀𸻟􀣰􈿰򎴁𳅾󠳯񂽯󀟥󹂯򯬕􇹁򑋡𓀯񯬖𞅐𯐰𖽟񯗼𓂾񠏬󻂏𿀎𖾐󑛸󸀿򿳾􋀎🣭􀼠򀫧𦀮򟼈󼾾򾰍􌁟󠬍􌁁񾰇􎂐󐷸􋂐𱔏􎅠󐔁𜍁򁸅𩄀򯜊𕀑񠜋􋽀򠐇􇇒𰻾𜂠􀘒𦃏򠸋𒅀󯿶􈂟񰫱􏂠񟷻𓁠兤𫂠󯬍􌀰𿻻𜃯򯳲𝿀􏴋𝿀񑛬𗿠򠰍􈾰򠈕🿡񰰅𑃎󐇻􎀒𰠕𢄰󰟾𗿐𠻴𥺂򏠖􏂐򡔆𙆐򏼄𕁰􀐌𐃀򐠇􌄀󠄂𯂑򀼃𖅏򏘁𙃰򀷻𠀀󠫻𩅟򯼒𘃠󡌊􍁱𰼁𴅑𯸓􆿐󮃺󱃠򎔠􉿮􍸍􍇐񟔔󺻐󂃱𥃮񭛬􁄀󒔖𑃞𒐅𜀐󁧚󭅱򁔬􊺭󾠒𷓱򮻹󷾟񁓻𐹯򠿾𰈾󌇼󮻂𿃬􅊯򟫸󴹐𒄅𒾀򟠖𱄎򏇙󹁟𐴦𓅠񐬛󲿏󢰐􋂢𿟼􉿂񞫹𠁀򡸖𮀡񾔎𜆿򯴜􏾰𠜆𞽡񮠇𰿿􁘏􋿱򡈁􏂟󁌃𘃀򠬀􋻰򏘊𡀀");
static const Tensor<24,16> D46_state(U"򨇧𳲗󿸣󥍒󩏜񊘶񍷡񓨻򔥭񻲳񼒛󱯄񱏧𹑠񍢙򢆿򫐂򻹙񷑻󚤹񢏬􍋫񋹶񂖾򝖦򫷙򦍣󀦞򚎾𺨣񋘂􃌻񬣳𳯫򲍣󄉑𢎱󩤬񋨮𱄻򩍪𓯔񓣓󋭶􍎥񵴘񋌰󕐻򕁒򳭞󼃣󍗽𑧠򐏔򳌀񀞲񖺰𵥵𳟼󥹫󼉁􃀺𬁗􃬧𧔙􇧯󪓃񋄨𭍽񪤭󏾍󡙍􂬖󢃾󭿲񻤗󔋝𰷡􎪼𧔲󭽾􂘁󞒉򟸑񂊐𑌠񏪒񓬀󗎃񠐵𛴯󇫽򑱴񲣡󲏄󐃾򏏷񚭄򏹏𴑌񅶯񥍤󻻲𽧗񔊟򿵄𨹑򇷺􉟾𽫞󷈐񋂼𣇯󏃗𝃕񇥿񣶇􂧅𓷇􇾺򑋣󰷭􀼕򱘊𹆫񒿩𐱞󮟫󻳜򘇋󀾽𷏦􂦕񠃱񽀠𛿒󃄜􉳢󵽓񝣻񐽞򢍅󷇱񩦧񦇝𡑑𻻆𯯦𹦢𡰡򨒝򟊵񚋀󦰘𐚔󑿣𻟻򤤗򏼃򎐊񊇍򎳫񋀝򾼂󨱓񳰹󺰋񹑅󤶧𣏨󰭓󞒨򑂏񌴮񄺮􄄘󓿎􍈱𭹓🯨𺥀򁢬󺁞󡞁򀃭򡷼𓾬񴈷󂴅󮧚󺖰򭸅􉅀󯴱𝿭𞠨󿪎󏯆󼕱򒗬񹔌򋍿񦆜򂄶񨾠");
static const Tensor<80,16> D46_flight(U"򏟀񫹉𬑳󧙍򬏕􃹺񋓕򳐼򃥕󣷥󾯣󥐜򱮰󻬛񎷃󾔽򴪝󻬢񋧃󚓿򈏖򼔀񎠄򵀾򔝜󓷈񿯳򰢩񈎷񤔨񋴾񤈻񼚡𓭕󦷳򸹇𳎽󾯣񊤨􏌺򓷲򃭓񍆃󉮋񏎸󀳼񊖤򡜻򢿒񣮥𪏓󏨏􆁿񮸰󫇾󠼎􏾎󒬄𽻱󒬇𳭔𜳢𸿀񯣶񅫣󮶮򽑘𯉫򏟼񭛩􆇚𧾇󧣶𨫆񍇳򻛊󏿑󔤑𦇮𲯱򮾏񰘦󓹜󕰇󹀡𜧧􂱾􃷲𐫨𬤏􇸢񃯪𳮲𑣰𰒯򑴇򀆡򱴟𽂁򟴭𽄎򱴗񀇐񏤹𨎏򍓱𽈰񤰇󝹞򤏸񌋃񟫧񞭕򠠏􇽘񝸠𖒱󭬟󭜀𡤓󱊵􃃹𙀱򠧴𛼲񀈍𗽐󡰑󤳢𠦘􆘛򔁉𗌐𼘤񁕬󗇀򹭳󹪼𼂥𯯸󠃽񢫤𧾼򀫙𝺄񃓷𖃝񵧹🳠򼏪󛡟򞐀𓦛򻨥󱁎󢜈𩬴𳌈𿑱򠄸𳋁򏧻󹋑󀠕𺆑򢼗񙈳𐁑𥌀񟵗󿄮􄨪𘄐񑼆􄶞󮗶񖇐򯫗񄌽򓔙𱇿򯔨󾌃򣠋𡇟򱰥𣅑򟳸𫼲񒜩𘃁񏨒񤵓𰾯󀇌򞄡񾔿򮬓𓅟𠳩󖥕򨧮񛌅񞠇􌾇􅔰񍳹򑂎󆄤󳛔򦨪򃬮򼾯󻀞󎮌󤇯𶪚񘅕󥻎񄐡𨯮󲨅🃏𾤌񾽟􎳴𗉟񲛸񏊒񠛤񃏱􌼟􎼠󾘒󷃁񆜵􊼝񲧾񐶲񟃄𴻳񁿴𵂻􎽖򑒇􄲁򉞭򌆨񘉿􎪵𪏁񓀐𵼡󲑋𾇑󿟥𑬟󭜭􂀳򓨐􍀮𱟩񇬱󏰒󻒌򴸊􉅠流񻳁񥫲𼈂󐱀񰌎񱿱𛅁󀣪𞿢񮓢󩋐󏗔𢽎򁴃𻊂򣸱🆍󰈏𙏮󁐭􆽀𯴃𛃟򂔅𒄀򑌟𨮀񲵁􊻡󔥂󶿯󻫎񧇿򰿶𗽞󳃛𯻐􀻿􈻂󁟸􃷿򭈄񏴏񏋧𖅡󀐧𣺏𐈥󵐀𮇱􏅼𽀏򒾁󿋋󅉯􀓏𚿑󭼡􀀏󥳪򿳲󌢃𑄟􀧔󿴚󈄭򑑽𡤞󋸮󽏣󲾠򀳾🽢򅐢𛅿𜿼𹲠󲑮󬃁򾃜𢻪󔐽󨄑񎍇񡀿􍣀򧄄򍄘𣺽󸛂󻀡񰳸𩽀񲛧󖅎􂧈󰿵񱧃𻁱򍸨񈋕𞽋𚿯񏠣𹇴򬃴񳹒񰳧񧓜󝯬𒃏񱣐𑇏󡰌􈇳񝧻󒪑􍜁󋁝򼓸􏁡󜠅󰙱𥣏󹦣򊢱񃎐򽼄𛻢𝌕󼁂󿃿󎰭󿠖𰂤󼟹𰃒񎄄𦢻񉓕󪃁񮼞𠁟񵳬𞳞򢴁󥓵񰘞𒁠򱤌򲻖򃈜𳿞󒚞𣚀􀰦𢿿󥉃𮽬󔕬󔽰򑼓􆸰󰈶􇸞🋄񂺿񅬝񃅲񎟳𶇰񋺳􅀱񮑋𥉀򱷭􂅱򰏔󘾐𠯪𦊔𬓃󶌭𬠱􅼡񶀼􍊯񰬇񨗀𯐔򍳜񢘼𡼲󁀌󦅉񃐓󌠞𚳭򑄞🇋󴃓𭿱𳱽󫻏񒲏񿩽𘂑𴷩󰌻󠐀󼽥򭨪𼽡򰈄򟹢𯄂􉹒󝻹󹿑𰔮󴑽򬝿󽾮񗽢𧀒󱔁𘉓𐤗񷆼򂘹🂟񜴂󋉣񗿼󲕴񎌆𲘂򎜀𐀀𐀀𐀀𐀀𐀀𐀀󨰀񽃷🀪𫻫𵿡򚏣󲽿򾋮󕶰𻜐𗈂򽢿𔻟򿐫􌋓񀼅񟄮񾴚􅊂򟋰􈺀𾰧򵺣򣣰􋂂𯜽󏂭󁊵𘤊񐈌󏪁򡸡󶷟􏣸𒄮򣠈𓇐󱠰𸀀𐀀𐀀𐀀𐀀𐀀𐀁򏣳󯾝𰐿󠼿𾜆𦆰񐀀");
static const Tensor<16,8> D46_response(U"𖯐􃺖񐩣󥓟󬏔𯵕񍬂򳞽󵮿񫴋󆉛󼽏򗏠򴉽񋩬𦌻𣺷󃬭񲧃󆩬󢎺񋂡񋇋󪜻򖌙󓯈􆽎񨖒󙾨󑚶𽊅􄫨󾵔򈇏󩚓􏹀󷃀𯇱񋨛񜸲􊷏󍇘􍠳􅱤񀧗􅁿󆠘󨉿󋣻񔄩򏟺󱵂󤉀󱼟􅉓󢸕􁭡𾐎𰃱󏟤󘄵񧼡󢻜𩅬􂳼􂨘𝈬𜗬񉌐󮐶󞷽𑠜񞔥󯥞󔐦򂸕󧾐");
static const Tensor<152,32> D46_motion(U"󃥿򣶙򌮳󫟒󾏙񼥴󍷲񋰼󰇣񳹊񛽋󕚇𦏗򅡫񍽻󓜾򸏞񳵷𦓳󡝡𑏬򏋐񍿋򫊼񌗔󣶼򧽓󮝑􃏗𶍰񎍝󬼺򌰸񣵛𼯓󗊱񋯝񸒋񍽯񠤾󆬃򣵓񥴓󒬶󟏞󒷹񌮷󈐽󝫸𓷸󯾣󀑀􆎣򆌠񋢓󅬻󹜛򃨭􁈓󁂏񩎳󚕈񋉳𿤺񲝁򓭞񿔳󅙀򄎼󲘦񋞃󙌻򯿷򃭐𫐓󂚎򸎲󩀍񋏄򃨻𕷄󳬼󊄣󎅒񚎺򇞛񋇯􁘻󩄈񣭆􎆓󅷦򾎶🤫񋗅𓨻񱄈񣭆񸺃򱺚񃎽󸟵񊊣򁼃󫻰򄜜􉊮󠤉񥂑􎒁󹢽󔃃񹺳󑼂񜁒񜳟􌼿󠸠𸽟򟓢􊽠񏜢􅾝󯓰𳼐򀛖𕿰򽸤𝇏񐗐􏸑􏿶񆉟񮟷􄉬򽫱􌻟񾅖𕆐􎴛󿍌򀋠􅩯𻭧󳳢򶧁󧺠򑲸󊳮򎊸􀟰񽛠􄍐񗔕𠁮􎌁􈻮򠴉𮽟򯴀󵿒𒬆𞰀򀋻𯺰򐛮􉛀􁐐񠻤񝤾𬀋򡰣𧁞򄤔񣽮󶯫𔾱񳀢񮋟񜈔􏡭񛿵򏾯󁔰󿵴񑁗򳣝񫫚𖷣񐫮𠾣𮭿󒬞񚧣𖸲򻲺􆖞񿊻𝷍򐋋񊁜𑘋🽬󏟈󬁑򠰚𜉰󢧣刁񽼑𙃰񰅄𜀿󯭅𔾡񯔑𔾐𿨪񢋰𾏥񝁳򂨲󍃰򴣹򆷛򱢁󙞬󢏲񃖱𖼛񼋏󁏄𛂠񭨙𗹽󑠑𪁢󔄇𜽑񂤕󽷮𠨘🄲񃔤𶂁􎅁􈎒𱪽𳈣󿜨𽹰򌐀񻸜򮜞𯉱𐻪𔵰󏴋󴆝󍌋󁰱𐄨𐾒󯤥􇿔󀯌𮻮𰗡𪷠󡄔𯏿񑟤񎁐򍔐𬄠򠀒𯆐񯰦􍺯򟴯􌑐􁲔󲳽􋐊󓏜񝰈񕲾󾃹󶶟񪬶🳠򏐋󫰽򛗃􂀿񟀻𫄿򎻖􄷿񏠓󷀬𡴙𬈑񰀆𛂁🐌􊂛򁘷󹫾𯴥𡂝󱰏􌁀鱀𤻁񁬊𧁯򾣕𫇟񎬲󾼮𡗾􌉰𐻷𦿯󐜑􀽑񏨀􉾀󠨋􊁾􏰵𖄎񒳿𧻀󠓨􋾯𝸀𪂐󎓝𐂮񾴆􋿯򎴝􅀾􍿲􉃰􍨖􇃿򿛳𧀿󠔀𒹁򠌊𒺠󟣽􀀠𡏳󟿰񡗩𮅠𽄍􆹽󍘔󗾿񁀣񌐯􊇶􍵭񑬅󑷰􀧚𞉠󯧼𚿟򎗴𚁏򀟵􃄠񡠄󍾮񿀍󧽻򟯔􂆯򠘆𽫔󀼯𸅞󯶙󾶾𳜛𧻈𯸰𗶏󂀪󼷏󮬄󒅀񀷦𑽏򾌁𯀀𡜔𖃰𩖶𒽏􏄚𗾲񝸟񆁞򂏹𢁰󀔺𡄠򟟱𪆠𮼋􅸀򁿱󤃁񵨙񀷀񐏴𑊏󿈖􎀡񿧾𧽂𿳮􊇠󡀁􊂰򢓴𗽱񟊽𲎝󰏲𜸠󝌗𕼠𿨘󭉞󠔄𙽐񂥇􌾐𾯻󤿮󟰍𝷑򟈐𘾰򐇱􊻑񱣕󷿿򁐛𕉿򿗳𔲭񡬒񀁎񿈌𕄿􏫽󲾠𑈒𝿡𠓱𖾐𲤆􁽠𱋱𝁴𿬡󵼍򠿳􄄐񟰔󶼲񠘄𓂐򿘉􊾰󤫾󸾒򟻓􁊁򒄁􊌾񞼒󧼮񯨬󷺾򝛯􍾱𐌄𳱭񎀢󣄀𐻣􅾠񑄋􋼭󿘃𗁏󿠄𖽯򠛲􎿐򿘞􃽀󯐋󹃢񝸎􇀰𰨊􋇮񐜣􋁓𰈍𔁐򟈫𥀲򮜋𶌄񎗗󻇮𽿾𮸠򎷶񔊅򠇲𔷏󡔓𡿍򍠆񃁠󾓭􄷑󏄪𭄀񯫸𻈯󀘉𛾰􍴐􈇀󄘍񔄜򯿕𛳱𿋶􈫱񰣲𭃮򢗮󹺰򞨞𦁏򟐛󙅬򐬗󣈝񰓮𜽀񠸗􉄍򀇖􍀿򤠉󇆱񟻾􈸞񋾙󱌯󿛑􆿏󰬁𙹰񟔖𣼰񝸃󗀂󀤳󹆟򐔛𦺳󂘕𼂒𝇠􉾟񯔑𥻯󜰍񁽀򏯀􋂯󾨏𑊏󛈮􈺯𰏺𜿠񐤁􀾡𠜎󬺀񡋸𘶾󠠍􈽐􍏪󩿠򠈋󰋿񰐡󰃑񰴍𕂐󟃻𦽱𜗶𴂏񏇹񐃮򀈔𥾲𰠄𒿱򐀊𙀠🴏𖁏򯓹𠁏􀸜🼀񀫮𳼡𿐎󿽭🼐𒄀󏳻𓈐򯣭𷿱򟋲􊸰򰇵𨔮򂣿񂹢񰼌𙀀𠤌􂾿񽈑􇽐񀳝𜼏󏳫𒾠򌌆𽀑􏘖𚊱񠔖􂆿𢸃𦋠𿫵𘂯񑼆􏇏󢃹𜌰򠥐𘄜󑤂𰄐󀄐󧃾𿜢󺋀񫬜𦽞񏯼𚻿򢈥𮄁񁝀󡏁񃏖𦅳򏌫𬋒򻫛񤻝󐐺񫏧􂜒𒽠񏈘𙌞𽼤􂻠򐬋𛁿􏙂𨿾񯷮𤷑򑤳󸄁񔼔𢻱񲀦𫅄񝻤𜸿񐿕󭷯񭸠󳌏󲜰􌏟򄝋𖂥򁸼􇸎񑳭𖂰򯌉𗃓𑰶𤵀񀘛𒄡񀇠𚼀񝨜􊵎񽴑󴻠󐘈𘂏񝸆𖿠򐟿𗀯𱇷𞂫𱸉󳁭􏛫􄽢𾓮𡼠񱐆𫃏􎐄񀂳񯤁𦻍񯎽󽴟𢛮󻾐򞋻󡍐􎣪𝹿𯰏𝇍𱫻􆻼􏗏𠪃񝠀󹆰𑨗󼀾󮿾𘀀򏣰󹽀󐰕𚾯񠗧𠀿򺻮󣽮􁫳𮼮򟓠𖂞򱄍󠉿򏔇𠾀򍷽􇼠򬫡򲉢􁜟󝹑򮀙􋉯񟄡󽿴𐒹􏵮󀫏𱻒󳴥񪹕𭫟󽲱𿐇𥸡𽈉𲂲𑣺𻅿򽠙𛉞񁋺󖃯򏮑𮁀򂠉🁱󝈈󼾯􀧽􏽁񀏡񏁎򡘐􋽮󯄑󱀿򝋟𙽟񼳣󎀍𓏡􀭀󘇟𳂔򂒲𹁀񍲱󶬠𺌉𱾱񟼍𰸀󰻳𜄯󡀊𭈰񱨙𚅐􎏼𑻰𱼛󘿞񏄔𵺱񾤢󿶿򀬔𕃽𲰏𺁱󳄀󟾑𿓶𒃞򿔫𛆐󠘊􊐀򂋹𑅡򠄒𪃍񑛺𚽐񾰠𵇀󝰎􇸟򮳨𛹐🔂𨉀񟓡𓀝󱋤󝼾𐀝𞹟𠼉𝆁􌐇񋆢񟰁󨇿🟽𯷏򁀆񂀤񠳍𨾰𠋱􏿡񜿩𐹎𿃏􄁏񏻺𶁿𿔎󌀞򏘄𠹁􀷼󵶯󠴀󊂼󾱄𛎏🣑𛸏򯛿􌆏󠈹𑺀󌔏𫇽򽟮𳊞򭂉󁾿񣦺𝬟򻘧􇀋򁷍􄐍򳄰򛃒𲫄򑀽𐈄󭳿󴀜𷯟󍳽󺄠򯰆𜹟􂳣󿄯𑐞𝴬𠇟𛹑񣰖񑷱񑠖𿁃󝗢𪺞󜿇𨾠򭣼󥇮򡸉𧕿𠃤󣂁󀼈󸁍􂋡𣾟񐜁𓺰񑰋𛄐򿣸󹸐􏰒󘋁򟴼󸺲񱔇𶅐񯻺𱀲񝿪𥮮􀛣𐸔𣘆𾽰󁤁􎊡򡣝󦿿񭔪𠂞􀨍𼌲𓨝󒊽񰼙󧅼򁣇𜄰򍘀𠇂𠰜𘻑񂈅𗅡󁰄󱿱򐣭􌾏񱔠󳴁𑈍𯻡򀰖𪁠􏣽𗽰𣫨𷌑񐃘󾆯󰀐𡈏󯯴􂂾􄟷𙺯󀇩󪉠񑤇𬊏𝼁𨐑𯘑𔻿󞼐󇆰󾬅𣃡񽜋𢾿󠨈󼃾𑀃󾁏񠬈􅾮󿼉𕃮򢴫􍃠𯔉𪃠򱰆􋅁㒞󱹀񞋩􃸢򞴍􌾞񮀫񝁡󗿿󫶭򐜍􋻰򟸁𖇀񟙆𒅀򎼰󾐀򏴧𺌬򚷢󦀀񌤈󛻽󳘜󱀡񯟻𠷮򡟓𻀁󜳂􆴐񼈓󔆟񿌈􃌞󀋼􊽑𾣿𭾢񐸉􈫿󡨂𱼟򳯶𴄏򠹀𑀠򰔒𕅯󀴏󹽾񰏸𰺯󀟴🹐򏰍𮀬񼧇󿋞򢧟🷱𞀧􄀡򟛖󸆞񿜍𕃯􀳡򴽑􀳚󾪝􎫡񂼿𚤖򺼐󟛸𦷱򂃣𘆎򠈿􊳜񑃽􌂠񎜅𾻑򟀂󑇎򐼃𔉠򐄑􇅟򁍉𒁑񎿀𒈟𼓢󓷡򁣯󴌪󠪹𾁾򟰔􍃠󰄌𥵢򞨊󭶾򠀏򠾮񡬱𧁟󠻝𙹠󟬇𣃀񎼑𭂰񀯴𙁯𯘇𩁜򿯩󻽰򮟿𦼟򾤓𑾑񱋠𜃟򡰂𡅭󀐄󰿡󰂻񄁡񞻢􌿑򑌀𔄞􏰢􏌟󭸉󺾱񟴪𚁲󰰗􃐞𳇫󳵁𯍀􍿴󁓺𫹟򟏨𜴞󞿲𛌮񭫸󴁭񿨗𒼂򞤅􃐰򏴇􎅀􎣳𛂁󮔊􋹿񑠁󻁀񑻻􀽟󯨖𐆿󏳳𗅟񏄦󷽯򟇲􉆿􁇬𑿡򿤂𢾢񁗾􌾡򀏲𑻿򿌀𕂰𐛒􎂐򁴉𞻱򟧬𕁟񯜞𸽾􅘱𔼭󎓭􃂰󯄉􉹏񟴪𚄀󰟝􅀁񰇰􈼝󲤀󿺯򯫼𨽠򡏻􀾯󢌪󴃟򯼖𞼾􁀛􈄰򢇀􏼋򭴡𖾏򱃴􊀯󝷳󫁢򽠂󺪰񮔄󫻒򿏏󱈊𲰛􎺀򡗡𕹟񰈘󬿳𑋿𩃰񉬂𧀱󠘉𲉎󿗷󽻁򟏼𜴠򠐔𔃜򀗅𓂱𐷴󯄾񏇿􇅌􀗱􂴞򁻸𦁀񫜔󵹰𰿱􆷿󐓷􉀏𐌘𝺼󰘟󴺠񼳫𷈱􎻌򽊚󞣹🴏򮰇𷼢𮷒􆀰񐺼𯶏𼫾󛁎󐣻󪻮񑯲󵽐🿹󾷑𰰇􇄠𰌓􀹂𭓰󣺁򰐡𝅘𝅥𝅮𿣾𘆰򐗬𑿀𮘆𗂟󾷰𛄏󯬍𨂓󑰥𡼀񠘵􈽀𱄔􎅎𿌕𓁿󡷺𐿯󯣹􂾣򯬐𸃟򿣶𾵀󡏿𢿐񠬐􍻀񰡋𘂡󠫼􆸯򁌃𢥿񢔭𕆰򁯄󾾀󰟽􄁀񯷸󿸁􀁒󵄠𯇱󮒏𒃺𙃟󀠠𘋐򞣵𓽐𠐐񗀢𿜓𔻟򯻦𷁰񂴗󸆒򞣅󶃀򐌥𝄰񯸠𕁑񀨷𚺏󮴄🻝򑼢󺻏򁃹􁼰𿌍𑺐񰇽🾑񿬊􈿎􏬕🁭򱨚𗳎򀁑󣾟񐯪𢻢󡇲􅂮󡐂􎇐󃈤󯄪󐤉󿅀񑍓𲺞雃􇺾𿗬􈍮򐐔𙳠󯜒󫻰𐈦𕂱򟀇𵯮𑽗򑊃󑴃󤈟󱂶󿄟񏬋𮃠񮔌􂵱򱌃񀂏𬐗𪾳󑓏󫽎󲴕𚎞󟼙󿂰򼧹𽻾񰃽􍂎󤌈񔾶񢠣􉽰򏛸𳽍򴀟􈷏𑀱􂊒󞐒􈂠򟤆𘼄򐼳󾵾󾜣󹇠𿛪􅿠🷻🸡򡇪􏄐􀯡􋵎򞻉𠳿󰨆𛅢󎳪􅃏񞨔𛾯󯔂𧹐򏻎𑁯󟜔𞄁񠸐𖽽񿴈􌊲򀰉𢿰񀜋𛁡񐈔􎷰򲘌𧇠򐋰􀬮󾧳𸰀񰢭󳵢򱇘𢇲򡛗􈺱򤠛󟄎𜷙򲅿𠼒𪄢󠕈𓉢񰯤𦀄󐜻񓀿󎼂񣽍򟜛𮄲𰋝𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀹𬃎𿼨󱅡󂄜𳂀򎜅𺂒򏫾𙁠󢫶𥄰񱤔􀁠󡗱𗅱𰃹𱀯񁘔𖂁𢀪𕆿󮌄𨄟񰼄𥁁򎠚𔈐󡘂􈿠򑬈𕻀𯰁󶁠򀧾󽼀󁃽􋃑򐤼𒉰񾇜􏄠򟋰𕈯󿛴𙁾򡫥􃼟񐟱𓅏􁓺􊽀󱿹𻿠񁇭𕼱򿇯􋻯򏳮􏸲𯀏􆿏򠟨𜄞񞿫􊼀򐤘􀴯򏰅𖀠󮸋􃃁𱇭􃅰󟃽􍺟󽛭󻀰򮨀𚄰񀰒𠃟󟏼󯿁򽼛𛿟򯘆𜀏񠠄𦂓𓠘􇾠󝃽󱼯󒌂𚀟𯰪󳽢򮬆󬻀󿤔𢂤񱛡􎂿򐜡𬅁󭼕󸁠򰈙𚃀񏼀󾻰𐻿𚺎񠐗󹻱򴘒򩁎􏴞𪺳򿯸􋾎񰀡􊴮󰋤𔂮󂜞􈻠𱻁򸺟󁓊󐇍𬗨𬃎𣼁񁌞񴃪𳅣񻸇󠷾󀹨𗀛𽲤𗩜񑓋𓨒󕆵񆑔񣚺𕭲󵔿𘏎󮺻󜆍񴱳񃘏򳀜𚉎񷼜󻈽󟥟󁄒񒟻𢼐󯕲񢂖󥉞󶖠𚜌𬾴򒟉򎊟𿏋􏑱𠿅𙼞򢌆󿉠󐈸𩗬􇱿񚦇􇾐򏙅񸆁򏸨𪎄񌌤󘄔򸱨𢴠򏔊򅩋񮈡󘄥񃹕򇽎򾴵񸇜񾪟􎓲򱦈󓔈𖑵񲦁𛃾򯆾𝸐񯞣󳻁󁟤𸈀򳿻󢻂􁄵𕈛򽏗󞽪񀃳𩓂񑳛񚽞򠤇𑃰򏌁󹝠󆬌󫿏򏬑󟆳𱤉󿀟򏸑󂵧𻃽𻈑񮼮𨄏𝠐󸆵󒐐􅨬򿳽񗏒𙤃􊇌񻿾󏁝󑬒󧎁󢛕󡆫󑷼􍼲􁼃󣉣𜹃񉉴𑘳𦺰󞭳🶁󏫪񃰱򥘑􁁽񏯢򏂱󔰢񢋷􄩔󣉲򞹇𠚫𻼝􅵰𸬤𻈻󏂧𝺶񆀫򎽄񡋸񧞻𷈈󤅴򂊵󏝯񊷊򑙵󔢞򠠐򍌴𮜣󛂰񕍥𔟡񡋮򱠰񇷼󤧪󨃹񇀵𿮼񊜟􂑂񅼢󖽾򟋨𙴿򾤗󕄜򐬅􎁐񬋹񈽲󱰅𥹰󬣙󿳿򡟰󕵞𢻡󥍞񟃺𽊜󲀜𽖼􎯇񇍲򑐐􎿋򐀕󰹌􎱇𙀮򢏇󛶲񀛭𠿀񡗺𔄱򾼨󵁿󮛡󻎏󝷋󭵠󭣕𷶀𝰵𩷠򂨝񔭼𽤲𞎲񱛰󝴼𞗅𘈁򒣺𛾂󒐁񟅞󏓚􉌟𐓽𓁝򿰈􇂒񯩎𫋑񵳿􃃢𱠮񀃦𑇽𑀰򁐓𠺿􎝅𗂿󿨘𜍠񵺁񔿊򎘨񔿞򀬔𓇿񂗯󗚯򹀇𔗲񰧳󒶯󋢩񐻕򍚪󱸁򒰋𳈞򠯭򡁒󦓕򑳞򻣴𕁬󂬍󏭡󞧔󹰢򝛢􏺟𽏸񆻃􁻸񤵍󽴑𼈁񀿲󦸑񎪦");
static const Tensor<32,24> D46_code(U"𢴸󋮒󿅳󽙫󪏬򭨔󍺌񾢾𨿒󫹍𩉣󬶩𝏼󞬟񎣒򏴾򝡇񳺩󤣃󴗷򖏢𑾪񎇾󮌾𿢶񣺴񣗳󽄚𒏱󠄖񎄁𦄾􇭮󓹣򑂫󩐎󅯑񋋽󌬬𐐻󹕷񣯝񆋃󊲊𳎺𢾸񋬭򾌺񘻂𣭮󆇣󅏣𚎵𺾵񊠈򅌻𱝓򃭫񢎳󆅱󴎬󡨔񋕝󁔻󪱲񃭩򩞳󋽵񛎶򴐿񋷹񸈻򇵗򃮊󽋃󆍙򱎾򐌩񓩶𔨗򏚳󟫝񧽎񣜣󚏓򴹃𵠚񕕑񇟌򉉃񕈎󦫋򺄈򯟢󳹯󯔌󋶱񖔔񥎱󢫁𭂟񃣤󲃁򑇌𙄵񢎪􎃽򬭄񁊐񰿩𢁿񪾬𰊐󯬀􂃀򠱀󴭛🄿񞎑񂔣𚿐򰕐􎠓󄣾󢉜򮧽񼽢񕷯𣺒𝓠󅦜񱈳𐅞񯝒𩽿򚔜𧄯󭃱󕄝򍞼󜪎󀨂􂸽𽷪𪻶𭠣򑿩򏎲󯆍򰴅󳨮񡂽󙽭󾳧󤊆𰡐􇍆󆝸󴍆򟭥򶼏􇽏񎗓򙘋𻇮򒗍𕽯򂫫񎔱򳫙񆔭񢰘񎄺򌠎󨉏𽊶𓃟񲏻󆶭􎫺򤾌󝠹􆅎󒂁򏣍򸆿􏠒𝪨𳂜𚡄󠠘𨆁񺊮񎓍􇩄򉟰𾅑򀽿򏆰𢌱񶄞􏟤󀏤񡜠𺹄󽼂􎎟񫛕𧇏󰃽𻔢󹏽􁱰󣀋𶬐􀇶𔢪򰗇󗅰􁷯𪽑񃌊򽵞񁨒􃛟𤰴󿓔񃏝𪆯󱇜􉺠񰻨𿥐𞢾󲷑󭣰󴒿𯄒𘷾𿟼𳊊𮓬󬵏􃣔񘭞񧼜񇽍󞘃񕿟𰧕𘊶򛉵񁷆𓤻򔎁𾟜𨊾񲓪񉇣󮯌񺿌󴑙𢒞򝵍񡺍𼀒𑹤񐸾𱏉򍐧𦂂򷿀񡁁򻈙􊫫񒻕􂀜򡏻𒕦𘆥󼯐򣘙򏆢󼱔𩓣󸆣񝹏𫨅򹴭󍔺𰮝񟏐􊯐򱶷𓳂񁣕􈲫󭍔񗧌󊮛𑱜􉐡󫸔𤴈񂶍򳠥𧼀𴌅𬶇򴄛󅪁򿸡𨲀󥇶󞒉󋫊𮳲񽧤󰉃񜓁򱼁򼼇󱨾𸗥𙴻򿄏𠄋򗪿𐵧񒰄󬻗􁪏􈫞򝼴􁱑򤃻󓠖񄥄򊇠򢈳􍕷􎆬򹠟󧄽󰘃򑰁󥅱𐗙𰶳񚯓񊆍󌫗󏺀򀧭񉓑𱿦񄑽򿇫񤺬򣕗񋋴򱳀󱬑񣨃𮈓񎨐󉳚􍑉󐰉𷣲󸺉𲫎򛆀򓐥𡱮򤟭𸴠󯀣􃰰󍯅󹳠𞶩󹱟񀬐");
static const Tensor<72,24> D46_compare(U"􌬙󻴠𳾫󖽓𪏫򒂾󍄈񘞾􀩘󛶰􇈓󳷽󈏡񊻆󍸦󵤽􇯚򫲵󦤃󹿋񯏠𒆌󎨭𳎾񾔠󃹛񿨃󠾜󄯅󷉚񎲤򀊽򤲧򳸮󂅫󰷓򜮹򭟨󍚠􆐻𦸧򓬁󣊣󆷬񴎰𾝫񋬤򅈻󮗴񃬽򃑓󎰼𶎸𣴾񋽄􈀻񙙂򓬲󟞣󀻻򊎱򔔨񋗬𡘻񛙆𳯹򯃣󅨳򞎻򭔜񋐤񣸻𨍒𓯸񻁳󊩼𵎰򠈐󑽽񬜘𝸀񰯒󰅴񴬑􉁔𠇾􂸫󱀍󚕅򤄗󔿎󣐂𩽝𪼲񰎝𯒫񈕑򑍡򞱉󳈻󶏩󲻛񗖓񫲑󘖅𔬆𞲂𠿩󎵑󒲁􈽔𛗄𐉞򬶁𳑰􏸳󩎲􄣑󦁰򍻙𽐯󾴘𶼁򭠦򍅂򳪼􏅚󎻤𺻞򮓐񡷀󓴽󦰮򣺵񄊱𕳹󵘰򽴕𥺳򯰓󍅡􎣁󽱠򷀮𡽲񽡇򰶎򃬇񥶍𠁘񳏎򿫛񗎻󲠟􏓟𝥄𰏯󭐬󺈎􀜻𦇯񁬜󫻿𮣺𿾏􀸖񁸐𱀓񉺁򯀣󞈓񠿘𫇂񁯿󾍰񁇜񃻢򪳭񃐯񱫲󺅯𡗞񂼏򲯧󤼱򂌒󵈐󰟧𚸴򡴏󭗠񰀂𨂔񯴅񩺁򱋢񊆐񽌭񅂁򟰃񂷡򬗸󮋾񱼿󶱡𠅍󮶱􇼱󭰎񣬚𜰒򬮰󖴭򧽏𭥛􂛘򏻒𚻑򽟲򆧗󈪌򛇞𝧠󓱿󐳍𢝡򶶬󝏯񠑅񸅍󂃛򒟛򶞣󐻡󞿐򡟤񀋎𮘔񯋍󒧉񉀝󯅅󔮟򥫩𧡭򇼯𗃾󭟗󒐌𖗶𭴂󏻱𮊑𰃜󨺁񜣄󱼯񰻘𴋢񒃴𫹂򵜀󧉟󂫩􎂳򤿾󾾒񡠀󧄏񝓮􃀒򀸈򮀖񼘤󿐞򚺁𴉎򏛶󱇡󀎸񌿭𚱃󵇞񝝋𳍃󑟰󂉢񝔸񖌤󍔍񕹾󤎲񉄁򰬋񤔯󿻚񚅎񣋻𲼿񁔠󷃞񠗴𱊟􁧒􋻏񁟖𔄰򏟫𶊎񼃹𿃍񏰪𛁍񑜟𚂓𯓶􀽰𲃲𓁯𾳫􅷠󱃱𠄱𑸄􉸯񀇠𹂮󢆛󝕄񞨀񁽰󓫐񈊡󓏩􋃯񲛯𝅏򩼌􇽋􎌥𴸏󯼼󹕬𾟯󜓜򢴘𷅭򂣨𬻀򠜃񄃟􁘊𑲯󹧕𥼱􊦁𖿈𠍿񻦍򅼈𷲀󱊥򭿱󓦈𡷰򿷹󿺏󱇒󰈟􎫺􏓮񣕐𰄞񡋓􋅳񢴚𦎍򽐄񏴠򾏉򵿳򦌃􈂄𣨇𭉌򴜨򺻯񞡅󳄏򞓂󶋑򮃱󰆔򏛌𩰎򢆣􁁴򭗛𤯲򮆭􃚍󱲚󶃐𼛍󤹊򞐩񨥬󿴳𷿲򭖻󓉟򒃎󹫀󟄍󯻁􂇭􃈎􂈛􊺠𿄏󹱡񯿬􊷏󎈚𪲏󰌹􌹑𯴟𗩬򯟻󿪲󞻿񏗿񜤘𭋿򥄶󧼓񠌎󝆆򎣥󧒟󁼍𴹗򟾔󥈄񽯯𨯒𽃺𦐾𿷒󙻂򺫾𡟱񞬃𰒨𡨗𺁪􃣌򕊝󂎿󇖧𥵗񅏼󽛤􎉬󲌁􎁴񷼪𶺡򵍔񎠞񜙐󪴆򕶁󀃐󒿤󤠘򍧴󛸺򿊪􉺯󄀌󚵃򽠂𬈎𿋢􋵟򓭭󽾑򟘪𙋯񲸹񈴍󃓩󸀮򿰙𤈊򨆟𩃓򯼂𑇟򜓵𹺑󐜂􅈏𡜅𭾐򭧪񄆭򬴜􈶐񀵂𗾁񑸚󵈟򽎺񈊃񯓻󦀠󏈠𗀣𐇟𜰏񐸓󠮐񵟗􇲮􃯑𠿃񮜧𦻝򄛢񆿭󠜳񄆟󿣯𼺮񴌁󟦽􂰝𘲀󝘎򑂶񢞳󙯲񂋦𫦢񰋳􍂽򐄈𰱿񀋚𸀯򌷠󽆟󿨁󰼰񟇬󞃤𠣫𺾯񭄖𪑮𞟂𓑟􀖒𾺜󐀒󿿀󰃜𬻿򯳎𮺽򿛼񅳎񑛱𚷫󏠚󜆝񟤕􄯿𡄶󄴜򮯣󐃟𡤔񕳡񂪡󫾓񐗔󾯴𿷌𱐭󾷸𳭳𯼘󈵱𯋸󳹂𠣗􉼡񼷍󁃮򌨳𡁟򟃜𑂡򠯵󦈯򩳾𷺋񻳝𮂽򁰆􋉯񍣚𭾼󞄔𦉼񬜓񗾟󀧩󵄢򋨊󱼣񡏤󿊄󏣹𘏱󺳵𩅢򱑄𶳑󞗳𐹲񞗄􇼽򞻽𱿀򎯡󻂰𭧻𥆯𲇺𐼠򆗺󔐞󽫁󷏲񽋩󤷂𿔁󾑞򾏎𔽡򲰂󮸿󎔑􇄛򼳐𨆍񏣃󳄀񅀢󼰡󠑃𖿆񿓕󁍄񔫱󷼟𖀎󱺽򳈈󲆁񭓞󬅰򡿾󑻒󑤭󞀾󠼆𶳏𦃞󍭴򌨄󛯦򓰔𙽭󀠃𑶧􀏼򑺔󰂺򙲕򂶇󢖃򚏌􆁝񈹕󃈰𡘸񋂒󏨇𾬲򑋷􆆏򓌫􄐠󞜬񅺾񫋨𞁏񂏉𑅛󀰏𼰌򽨯񆺁򸄅𥁏򟴗𻺊򁻬𙸞񁨕𐃾󌫴󙆂񒠪𳄏򠘉𢅡񮇨􎿱񰰙𮾀򲠄􆴣󾬄􀉮󟤪􁆞󺴘󿿛򭻛𯺡󋣪񗹡􂼀􄇀󁂿𭼎􏳒𦅓󢰘󪿐񐏨𸷾򿜣󇾆򕯡𓥳񄳏򰺮𐠞񁾍򲓙");
static const Tensor<24,8> D46_heads(U"񴃉񣴻󬚛󓿷𮯣𜮶󎗢񏢼򒐱񫸄񩺻󨸺𖏔􎃗񊖮񓴺󧶉𣭫𭜣󅧣򇎸򾑓񋤛񄰻򲨘𓯼𩃋񽗟󉼔򭹦􂃡񡲋񓕯񙗡󻳝񀦳󠓽򑌏𚽒񢝩󳽎󭷰󯾞񾻫􌆨𠮝񱴍򪡴򗥌󓿳򽨃󐷞񧰂򰌹󫽇􂯹𲘃򛰍󝄨𮴈𗊜𬪒񥬨𨏧𫕏𜴂򻼳𤜉𜸎󭼨󍈒𡺆𝀐񁰶􉀺󎷵󟸿򁘯󚎟򾃎󗺝񅗿􉾭򭘎󼂋񽞎񅎐𲘄𘀲󒳾𚳏򎎏򕃽𱌰𶏠򶤆󉆘𥾟𨼀񷶩񥁗􃝿򑀀");
static int choose47(const Node42&n,const Memory&mem){
    float a[64],h[32],probes[10][4][40],common[4][40]{};
    float b[10][64],mean[64]{},high[64];
    std::fill_n(high,64,-1e9f);
    auto s=Search42::state(n);bool ready=available47(s);
    
    activate((ready?D46_context:D45_context),n.x,a);activate((ready?D46_state:D45_state),a,h);
    if(ready){
        Echo46 seed;seed.capture(mem);Restore46 guard(seed);cache47.clear();
        auto guess=ready?guess47(s):compactDef::burst::KickGuess{};
        for(int k=0;k<10;k++)for(int j=0;j<4;j++){
            if(allowance::used(7890))return 0;
            if(complete47(seed))inspect47<false,false>(s,k,j,probes[k][j],seed,guess);
            else inspect47<true,false>(s,k,j,probes[k][j],seed,guess);
        }
    }else{
        for(int k=0;k<10;k++)for(int j=0;j<4;j++)inspect43(s,k,j,probes[k][j]);
    }
    for(int k=0;k<10;k++)for(int j=0;j<4;j++)
        for(int p=0;p<40;p++)common[j][p]+=.1f*probes[k][j][p];
    for(int k=0;k<10;k++){
        float x[192]{};
        std::copy_n(h,16,x);std::copy_n(n.data[k],96,x+16);
        x[112]=n.left/32.f;x[113]=n.left<=8;x[114]=n.left<=17;
        x[115]=std::clamp(float((n.left-(1.+n.x[0])*7.5)/16.),-1.f,1.f);
        x[116]=n.x[194];x[117]=n.x[18];x[118]=n.x[29];x[119]=n.x[40];x[120]=n.x[51];
        x[121]=k==0;
        for(int j=0;j<4;j++)x[122+j]=std::abs(n.data[k][j]-n.data[0][j]);
        x[126]=x[127]=probes[k][0][35];
        for(int j=1;j<4;j++){
            x[126]=std::max(x[126],probes[k][j][35]);x[127]=std::min(x[127],probes[k][j][35]);
        }
        for(int j=0;j<4;j++){
            float r[80],u[48],w[16];
            for(int p=0;p<40;p++){
                r[p]=probes[k][j][p];r[p+40]=2.f*(r[p]-common[j][p]);
            }
            activate((ready?D46_flight:D45_flight),r,u);activate((ready?D46_response:D45_response),u,w);
            for(int p=0;p<8;p++){
                x[128+p]+=.25f*w[p];
                x[136+p]=j?std::min(x[136+p],w[p]):w[p];
                x[144+p]=j?std::max(x[144+p],w[p]):w[p];
            }
        }
        float u[96];
        activate((ready?D46_motion:D45_motion),x,u);activate((ready?D46_code:D45_code),u,b[k]);
        for(int p=0;p<24;p++){
            mean[p]+=.1f*b[k][p];high[p]=std::max(high[p],b[k][p]);
        }
    }
    int win=0;float best=-1.e9f;
    for(int k=0;k<10;k++){
        float z[192],mix[64],y[48];
        for(int p=0;p<24;p++){z[p]=b[k][p];z[p+24]=2.f*(z[p]-mean[p]);z[p+48]=z[p]-high[p];}
        activate((ready?D46_compare:D45_compare),z,mix);(ready?D46_heads:D45_heads).run<false>(mix,y);
        float q=.65f*y[1]-.35f*unified::prob(y[7]);
        if(!k)q+=.020f;
        if(q>best){best=q;win=k;}

    }
    return win;
}


}
// Select at most one three-tick feedback program per endgame.
// First eligible point per window, identical to the full-prefix measurement contract.
namespace d41 {
struct End45State {
    int last=-2,seen=0,chosen=0,until=-1;
    bool spent=false;
};
static End45State endgame45;
inline Team keeper47(const Frame&f,Team ref,const Memory&mem){
    auto&p=endgame45;
    if(f.t!=p.last+1)p=End45State{};
    p.last=f.t;
    if(f.left>32||allowance::used(6650))return ref;
    auto s=hist.snap(f,ref);int band=band45(f.left);
    if(p.spent){
        if(f.t>=p.until)return ref;
        if(restarting(f)||available(f.p[0],f.b)||available(f.p[1],f.b)){p.until=-1;return ref;}
        Options o(s);
        if(emergency(s,o.path)){p.until=-1;return ref;}
        return team(steer(s,o,p.chosen));
    }
    if((p.seen&(1<<band))||!opportunity45(s,tempo.us))return ref;
    p.seen|=1<<band;
    Options o(s);Context ctx(s,o);
    Node42 n{};n.age=s.age;n.left=s.left;n.diff=s.lead;n.tick=f.t;
    ctx.state(n.x);tempo.encode(f,n.x+240);
    for(int k=0;k<10;k++){
        MovePair v=steer(s,o,k);
        std::copy_n(v.x,4,n.action[k]);ctx.action(v,n.data[k]);mark(n.data[k],k);
    }
    int chosen=choose47(n,mem);
    if(!chosen)return ref;
    p.chosen=chosen;p.spent=true;p.until=f.t+3;
    return team(steer(s,o,chosen));
}
}

inline Team decide(Frame s,Memory&mem){
    if(restarting(s)||s.p[2].cd==5||s.p[3].cd==5||s.left<=100||mem.lastTick+1!=s.t)
        mem.wavePlan=0;
    int realClock=s.left;
    ++arc::round82;for(auto&b:relay82)b.complete=false;allowance::begin(s.t);
Trained policy;
auto v=decideWith(s,mem,policy);
return d41::keeper47(s,v,mem);
}
}

int main(){
char line[512];
int idx;
for(int i=0;i<6;++i)
if(!std::fgets(line,sizeof(line),stdin))
return 0;
if (!std::fgets(line, sizeof(line), stdin) || std::sscanf(line, "%d", &idx) != 1 || idx < 0 || idx > 1)
return 0;
attack::Memory memory;
int left,score,other,msg;
attack::Frame state;
while (std::scanf("%d%d%d%d%d%d%d%d%d", &state.t, &left, &score, &other, &msg, &state.b.x, &state.b.y,
&state.b.vx,&state.b.vy)==9){
state.left=left;
state.scoreDiff=score-other;
for(int j=0;j<4;++j){
auto&p=state.p[j<2?(j ^ idx):j];
int x,y,vx,vy;
if (std::scanf("%d%d%d%d%d", &x, &y, &vx, &vy, &p.cd) != 5)
return 0;
p.p={double(x),double(y)};
p.v={double(vx),double(vy)};
}
auto action=attack::decide(state,memory).a[idx];
std::printf("%d %d %d %d 0\n", action.ax, action.ay, action.kx, action.ky);
std::fflush(stdout);
}
return 0;
}
