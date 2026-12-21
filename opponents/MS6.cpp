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
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <limits>
#include <utility>
#include <cstdint>
#include <cstring>
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
#include <immintrin.h>
#endif
namespace attack{
struct Frame;namespace arc{inline soccer::Game initial(const Frame&);inline Frame nextFrame(const soccer::Game&,const Frame&);}
namespace allowance{
static std::clock_t start;
static bool enabled;
inline void begin(int tick){
enabled=false;
if(enabled){start=std::clock();enabled=start!=std::clock_t(-1);}
}
inline bool used(int us){
if(!enabled)return false;
auto now=std::clock();
return now>=start&&1000000LL*(now-start)>=1LL*(us*4/5)*CLOCKS_PER_SEC;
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
static bool quiet=false;
constexpr double par[32]={5,440,33,440,30,28,20,-1,28,-6,1,28,-10,0.17400000000000002,1.4000000000000001,0.6000000000000001,0.2,0.2,6,8,4,9,0.25,3.5,1,0.07,0.06,46,0.3,-69,0.65,1.0};
}
struct SupportRun{
int actor=-1,count=0,pinned=100,span[2]{},at=-1,mode=0,turn=0,until=0;
double dx=0.,dy=0.;
};
struct Memory{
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
for(int vx=295;vx<=800;vx+=13){if(allowance::used(4600))return;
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
inline V secureCatch(const Frame&s,int who,int k,V q,Ball initial){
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
namespace mode1{
static const Tensor<192,128> layer0(U"񪁹򻴃󗕓󫺅򚏙񖅕񍑺𱸽򓟞򓴊🷫󥜴񱏟򡧞󌅼􀊽🚶􃷁񘓣󢧻􂯌򇷤󌞊􈾽񶗤񫶣򷶋󉻚򈏔𵒕񍹼򘴽󙞘򣬹􁧃󄂍񀯘󉓎󍗴񺌼𗚋򃯞󢃳󭞈󜯕󼨰󍌛𛨽򃃉򣷧򒇋󭄁񃯛􂌬񍺘򩾼󙵣񛲟󀄣󦸫򏏟𓊏󍕓򙠽󻾦򳴀񷨣󢢛򜏙񚝷񍍶򕾽󑿇𫬯𩂃󬺦򊯐񵤇񍚆𷒹𧎲񣳧񳗫򩧰𴏆󃁤񍜁򢄺򸱁𻶨󒇳󥁤𩯖򔐛񍵙򆌼񕕚񛲰𤒣󃘷󏮸󟥙󍚇𕲽򪅁񓵺󮊫󒩘󢯏𽹑󍠷򘬽󾀞󓰯􅃫󔌷󚏓􂥁񍼮󯨼𻆄󛷃򫌛󝳦񽯔𪁀󍦖𴰽񵉳񣷙񟄳󒡁𐏝󩦖󍔍󹶻򼼴󫱁𯄋󨅁󶯂􊂯󍈌𿊻𗏳򻶗􁝓󡉖񫏟񷮢󍳏򙐼򯤹񻷗񐘋󠘿򖯁𙴚󌆷򴄽񐖸񛵯񸲳󘲫𔯑𒎁󋖱񈸽򷾹򃳣􇶛󗶖🏔򗡘󍽨򹄼󫠁򳵱󟍳󩅿򲏜򦦏󍖦󼤼񌅠𣰥󸛳󣜇􆮱򷰎󍫐򀴼񃔴򋳉񛉃󮸆򛯘򹀟񍍽򪄻􅺔󓷪𩠓󨡴񑏖􃌦񌵠򗸼򖺃𳲾򈿣󈩗𣏇󰐟񌠲򠤼򒗑𣳑򣉓󜜎𝏊򭯥񋌛򂰼򬖅򳱆󐐓󟸛𛏈𾕍񌹉󃔼􆻏򓬀򉺃󉐨𖏏𒅁񌗆𤤼𗮡򳱯𿀓󖤺񝏊𘬘񌚎󃌼󭭴񃳃􉘳󖏼𓏃򣯿񋝗񥀼򚄢𓯰򓉣󞶞𦏇񮼃񌹏󁜼񰌃񃳨󖙣󕀿𛏊񝠱񌼡󑔼󷵣򣰊򧸃󆋐񘏄􎘺񌴫򅠼񇾃񃰴􁀃󞢒񓏂򩭣񌈂𱸼򻬲󓰷𽐓󕈏𑏅񅆧񋶫򋼻󼆁󓰨𛆣󔝧񮏍󎼟񌀵񮨻򨭂󣰕󡞳󞰠𘏄򥇩񊁣򐈼𚕯𳫙󦓃󙘽𿏍􏼙񌑬󴈼򲫯󳭀򼺃󎺰𳏋󙽓񋅮򠀼򜗴򳰮򕇃󓓗𢏇򁄊񌏰𰘼񙯤򣲣󁌓󑏈𯏆񻴞񌈜𡬼񜭐𓮚򎼃󅫨𹏄񈒠񋖴򳔼𑾟󓬦񇅃󛁥񀏌󄨴񌂗󳸼󚫣𣲪󲷓򼮲𚏇񄔛񌊼񃼼󄴐񳰄򩀓󞼔𾏂󳠗񌱷񮸻򎘑𳰇𽐳󓅞񗏎񳆋񌶶񳨼󗪰񃳆񙈃󑙹񏏋𧡰񌋋񄰼򗹍񃬏񷅳󕮱𬏅񁘍񌟚󲌼񀠣𓳳𑏳󒶆𷏃򉘿񌥧󡈼𫭑򓰀𕆑򿗿􎺿󐐟𔾟򐬌􁅠🟹𓂠񟯹𐿐𞸌𒅐𯫡𗿐𐀅􏾠񰗫𚽑𿠄𒾏󿼇𚼡𯴅𯁰􁌑󾇞󠃷𚁐🯾􁾐򯳻𙀀😋􃼮򮛱𔆠􀘀􈻮𠇱􎁁񠧺􆂁񠃻􃼐𰨎𒹐񏛺󿿯𰓱󿁿󀈄􎀠𠿻𞿰񀻻𗂯򀈆𘁿򀃹􃾟񞬎􍁰񯳼􅽿󞯷𓾯񏯾􄾰𠈇􊁀񏄅􎾿򰓾􌂯򯗻𔼿𑃾𜂰𠇻𛾾󱀇𚾠𐻾􃀯􏴀𔀏󟤈􋾟񿻨𘽿󯷸𓿯񿻮􉀠𠜔􍁿󠄅𖾀󿟼𓅐򐟻𦸯򍷽􎀟󿷻􆂠𰜖􆽏𐿺􋻀󠨍􁃯󯌇􌿰򾳬󳵀񀛬􌅀򞤁🿰𾄇􉄿󰃱󳇾򿌂𓼏󏘙󹵂󟗽𓇮󀬇𔾰􀈒𔽟񱿬𘀁󀣸𪷾󿠃􌄎􃃺𢸏񱓴󶄏󿏶􏼏󰗰𩻁񠫺􏽐󮻻􄀀񿼆􁉟󮼟􂽰񎯶𗀀🸀𚀱𐷼􅽐򠓬𗿟𮤇𦀑𐯮􌀿򁓾􌊯󠏽􂂀𠬄􁿀󯀌􈺿󱣼𗾰򐨋󿿟𰓹􊿀򀔌􎁑򎛵􇻏󏸇􂀰򠌂󹿏󀇼􍾿🬄𫃟񐏻􈂠𐐃􉁿󰄖𔀏𽰉𔂠񀳺𗿰񏛾􅿯󿸂𕾐񀔁𛿯󀃽𒀯󐄁𑁐񏫺𒁰񝘉􊼿򐈂􎁟􀀊􍾯󿿽𓀐񿼁􋀰𐏺􎽠󐃸𘂀𰷾𑂯􏰊𓻯󀋸𙀠𿬅􏀀񮻼􌾟󠈀􊀟󀏖𒾠񀈄𐁠𐘀𗿯󐜂𒿠𠔆𑿟󯣾𐿿󰏼􎾯򱀃􅾠񐔁𙾯󏴅𗿠򟰅𑾏󯿼􉽿󯓽𘻐򠋽𞀟򿿼􋀠񿨂𒁏􀗾𑿏󰐊𖁰𰣱􎾟󿰚𕀀𿯽􇂏󠔊􉾿󏷽􆀀񟧮𒵏󏧿𓀯󏴃􄂾󿷼𕾐򰠅𑁏󠐀𓀯򟷿􍂯􏘀𘼏򟴇𐃏򰇷􁻲򲜑􆼿𭈯𣀡񟔔𲿳𯻽󳼿򯘇𚾑򠟸󱀟𲜔󲆑񀛫𖾾󐋪𣿡񠿯𠄀򱀈𫁑񮋺𬁿򰼊𸼿😋􄾠򿃶𠿮󁈄󿈱𑓪𓵡󿰃􉹿񮗱𜻑󰓳󸼿񭴁𕁞󿷳𢂏􀴋󼁐𡓭􂿀𠃲𐀿􀤃𔽠򐜁􌿾󏻺𐀿􀰇􁁐񏳾􋾿򀈋􍀞󀘆𘂀񐀊􎀀񐄃𗀀񠐆􍾐񯻽􈾯󿷽􋃀񰈀󳂾𿃻𘿀󟻻􂁀񀄄𘿿󯧾􎾝򟤇𝿐🬂𕿠񑴂􄁀񏘅􏀯􏻾𒀰񰔅􋀰񯘁􏿏󠋾􍂀󀨎𚄏򐈓􅁟𐼁𗾠򑋲𘅿🟼𞃿󐈁􄀰𱛻🾰🄀𒀟򿘌􏾠港􆇟𰬁􍁞󏠉𐅰񰜑𒃑񂻵𻽐񠌃𖿏򱗮􈅯񏠇􏁟򀈂𶼿񎸁𩿐򟿶􃉀󠃿𞂰򿿴􋅀񠓶􅇀򁘃􉿰򟻷𙾀񏯵𓿰𯯪𝂯򾧼𬇡󰗳𛻠񡜔𡾐󐌀󻽝򠟱𝄀𠛼􁹾򎸒𗾀򿌌𒿯𠤈𔾎𯴆󹹱𯐀𤽿󟸃󻂀󡗹𳀠򞰙𒾿󠴌󺾂𿯧𕽮򏸈𙁿𒃳􅹞󎄝􄿟񞬈􌷎򬿼𙁠󒬊𕿿񁤌󼆟𿤄𰉿󞳱𢄐򏄁󯃟򠨇􋹏𐬚󴻠􀰘󾆰𰃽􉀎򡠐􆸣𞣹􀃲񍣩𯻮🣿𱁑񮤛󫼰򍜏𪀲񀷶𝴿󞋨𚈡򏀀􋿭񰋽󵻽󠛰􉽀𿜐󷈿𠌢𨉿󠀀𲶎󂃸􎃡򣃿􇁏􏘅𢶀􀈪𐀯򰛿🾠򐧬𖻠󀓨􀾏򟧟􆻰󏰐󽂾𐬂􁀭󀻭𬃲򀬍􋼿􏴏􅃠𰈀𒻡񑇼󽆐񿐛𖽡𿷿𙁑󯻽􀂯󀫤𓅏񟀀𬾐𐟶𦃟􀋶􊁟󎴐􁄯󟻰𛀐򟃸􉀏󀗱𠿲򟳺𪿯񒌐𦾰򐤄􍀰𿯪􄀾񯿹𝅯󠀃𔀰𠘆􍿠𿬅𙀐𠗾􍾰𰈄𒿐𰛼𗾯󀐂􋀿񰋹􌾰񐌁𐿟򰤅𒀟󀐃𓿏򰈇𐃀𠌄􏾰񠌅𧂂𐗾􌀐򏧹􊿿󿼄𔀟󿼀𓿾𠛹𘀯󀛿𐁟򿷸𒾿󀟽𔀏􏿻𓿰򐐅𔾰򰏼𘁠񐄂𐁀򏠀𔃿𿏳􁾱򀌄􅾠򐔂􉻀򟘃􍿠񯤀𕾟󠈃􍀿󿫼𑀰𰐀􎅏󠋿𔂏􏏾𔼰􀇳􍁿񀐈𛿿􀰁󽾰񏬁􄾯󠤘􏽀󐗶𘿀𿣹󽿠򀐂􊃰򏴀􏿟󯣻𒁀񠗽􎿏󀀇𚽏󯫽􀀿񏐁􄾏򟗵𒾠🻾􊿁񿴈􇿿􏤈𗿐񿿶𒽯󿗺􍾰🴄𓀏󿌂􇿟򀜀𔀏񰗾􋿐񿜂𒀯􀗿􄂐򐈀𐀯񟬂𗸠򿐈􏀐𠐋𑂡񠇾􊀀򯬁𘽐𒏹􏁰񯬇􍀐🻦􂽠𠰆􎿏򰗸􏁐񠛵􏀀񰨃𘂐񰔆𔿠򀃺􍀀򠟯𛀟󡐊𐾀񰃴𒀟񟻬𑀯񏗰􍃿󟧶􏄿󿷻𓾟󯸇􋿟󰟻𕂟󀔀𖿐𐨁􋿿󰃹🀿򯨫􋂟񐛹𒾯񠌌𙀐𐔀􊀀񏴅𐻏󯴐𒀀󠄁𗾲󟛾􏂐𠈅𚁟򯻼􏅯󰄅􌀯􏼆􌼐🯵𘁰򀌂􊂀񀳻􍃰򀔂𒾿󟼁􎁟񠇹𕿟򐐂𐁐񰌜􊁐򿗼𑀟󿛽􈾏󰓽𕿏󿴇𑻿𐤃𖾟󿈀􌂐󀠛𝾐𠐂𐁯🧻𐿠𐠁􌀠𰀅𗁐񿠓𗀿󰋱􉿐𠣴𕀯𿿺􍾠𠀌􋿰񏯾􋂠򟨁𔂐񏳷􏀿󿷶𕿰񏫿𘁿󿸆􏁀񿣻𑿠𯜁𓀠𰄀𘀭򿴄􍿰򀗾􇁰𰰁𔿯󯸂􋾀𐗸𝽐𿻾𙀟򰇾󨀰򯨌𓿐򀬅𐾀񏳻􂁯󏫾􍀟񿫽𖀿򠇽𐀀侮𒂏򠫿􍀰񐜃𓀿񿻽􌀀񏼄𘁀𰘃􍁐𠸆󠹀𞋬􁹾򏤔􇌑󞐌󶹞񰏐􅄎󰀗𛄱򝃫􇴟󞻐𒌟󁬋􍽢񡳽𖂟򏯧􈆝󽏦󯳿񞻶񀺽򾳧𛾠𲼓󳼯󡀄𕆲󏿳󽂁񡘊𓌌􂻏񀽡񁧼󫇯浩𒸿򍴈󵸜􀓚􄼍𞛏񁷠񐛰󷴠𲤙󸀐򰤑𖃟󯌅􎀐񟟻􊀿󀘕𒁰𠔃􍀐𿼂􊂠𡸄􍾠󀇿𗿐񿨃𔾟􀄏𕁿򰏾𓁐𰰀𕀰񠄆𓋿򐻼􏀀񠜀􉁐𿘂􍿯򰄅𑀿򂐀􉼟󰜃𒾿󯫪𒿀񀘈􎾿񰐉𒿰񠈌􎁐񀀈􇿏󐏵􋀀𐻶𒾯򎰌𘷡󀰦𥾐񑏢􎊟􁃰𜾿򭛸󠂿򀛻𙾏񽇏􈄱򿟻󟴿𱌗𐃟𠬍󬅎󮈎񁺐򒴃􇾟󟘊𳻰󒷹􉀰񯴊𘊯򽃳𻿮𓇣󾽰􂟥󾋏𯋑􋶳𝀏󟳱𯷐􎸐𐸑𿊰򠳸󼋲򏜕󬂠𣄙󼸍𡇖𩊾󞗳􈴠񯿦𒽒򬼂󺾁󑼒𙆐񏗾𘃐󁋹𼼀񎤁𙽐򁋯󷼲󒳩𨋑𠃬𠸝􍀧𳾌􂿾𜳲𓀩𯁐𭷲􆄿񀫏󱾽󞐘󲼎񿘤󳅡󠠠𰾮񭣐𽿝򑔪𸇮򠟑𛀮򮫑🹃🜀񁵏񐗏𖈐񯯏󰀍򟸟𐸞𿗰𛽏󏬈𘾐󰓣󥅐𯴂􊁰𰇱𛾾󀧣􄂏򟬍🊞򳀗􈾑򾸋􎅏񟬰󰋯󯌦𜃞򑌔󬴡󓃷􆸰񏻫𔺂򿃾𧆳𐰧􅃰񏜄󺽎󟸌󟋐򎳛𽀿񲻾􁾱󰯽𚅱񒓼𕽐򠨛𔾟򐐙񁃐􀓿􍿯󯬀􈾰🸃􍁀𿼃𓽯󰈁𔂏􏰀𒿏򟬄􂀀񐔆􎀀񀃼𒿏󏬁𓀏󠈀􋿯􏠁𖾟󿴀𕿯􎰈􈁀񠌆𐀏􀿼􌀿􀈃刟󏬆󳾐𯟼𘁟󏯽𕼏򿯻𕿐񿫻􌾿􀋾􋿏󀋽􊿏􀟻􍀀𰋹𔂠🜀󿽯񠔁􏂠򀬁𑾟󀇳𑿟󟴃􊿯󯷽􋾯򿄁𔾏򰌄𔅟򟯿􋀐񀇸􍾠񐇹𗁰󟣼𔁀򏤀􈼯򡋱􉾐򏛶𑿟󰤍𒁐򐓽􋁐򎴉􎄿󰄊𒀠𿣛𛀿󯤀􋀟󯸂􌁀𰋽𒿯󀌃􋂯􀘋𒾰񯐃􉂟񐀄𝀀񠏳𖿰򯯻𐿐򏟼􍾠񠏵𐀿󟠈􋅠𐤁􂾀𐃵𜃟򟫱􊀟󰃺𑿟󾿹􈀰𿻸􏾀򀏚𓄠𠔆𖿀􏸔𜾀򏠂􌁀񏜂𒺀𞰔􎀯󏨃􊾎󐟵𝂐𯿶􉀏󀃾𐀿󠋾􎿟򐋼𔀠򯷷􎾀𠃼𔿯񰬂􋀯󯷺􍀯󰌅𓿟󐄅𐿐򟿷􌁐𠏧􎂿򰟿刟󏯼􌾠𿸅𖀰񰃺𐾯򯻺𒿿򠄂𕿑򠜊𖿰🻳𙿠𰇿􋿐񏫻􎿐򠃕𑀱𰜃􇀯􏟾󥀿􀃻𒿐𠟶􍁀𰛼𒁯󰏻𒀀刂􉾰񟷾􇀠񰳼𗄯󠃮􌼀򿬒􌀰񰏸􆽟􀐃𙀯󀜀󼀑񐐊􄀟󰠍􆀐񟋷𖾐񏛻􍿏󀔈𜾰񏨂􉾿󀐌𽀀񠇺􃁀򿤄􌇟񿧺􉼿󟰅􎿐񰓾𜀏񐌂􎁰𞜆𝀐𿻽􉄐򠓹􏁰𠈃𐿐񯬇􋿀𐈙􌀟򰈁𘀠򰀀𕀯󿻻󼿐🠈𙂯󿰆􋾯􏬂􎀯󏸀󨿯󰜀􎾐񀗼􎁯􏰆𐂠𠄉􊾰񯈃􋀠񀌈𐀏󞀃󤾏򰌄􉁿􀃻􌁐🠊𒾰񀄃󤁠񀔅𑁐𰋽􌼐񯬁􍽯󰧶𑀰񀗼𐁠񟴁􊁠𰃹􋿠񐇽􅿰򟷞𶾿󠟮󴃀𬿤񀺞񀠪󼉬􃇓𚂐󭳰󟿳𯨪󧹍󀜈𞴞􀻶󴊝򰛼󟀭🣏􈷭񿗰񁸞𐇏𑇭􏴒􊼯򜼌񁆍򞣓𕀟󯠅𧿑🠑𯅠򓄁𢆏𓀒𧉟􏸀󺃃𮨂󳳱񏈍󰀯񡯝󸵲󱗐􁆍𡈁𣃂񟈋𙼠򿼍𒀯񰤕􈀱𐗼􍁰刈𕾿󐄑𓀠🷳𒀰򟫸𙀰򯷬𗿑񿴅􋿐󞠊𚃑񠈎𨿠󑳿󾃏򠄄𓀿󯴐􄿠󟔈𔁯󟯺󾁿𾿯􋅐󠤋􇽰񰋺􋀁𐇰󸀑𿬄􉻡𠀎𓺿򏼃􂂯󠇱􊀀񀈃􆁰񠯶𝃑񡜂􉀏򟐍🂏􀨅𑼎􎜅𐿐򿬀􌾿򀗽𙀏񟷯𔁀𿘉𖁐𮸑􅽎􁋶🂀𐃹𑽀򠌠􊂯􀏰𡿞𐔉𙼠񱛾􇀯󞫛𔁰🔌󾽾򟛤𺼿􏓲􌿟𯻱􉀐𱀛𙀿󯤚𠀰򯜁𙅐򿧬𐂿񒀀𝻯󠗼🺯򠯻𘻏򯘆􌿡񐘇􃽾򟣴𰿠􂃻􆀠󁋵􈄯󎫾𢅠𡃳𓾟񿻬𔁀񐫽󡄐𠇥􊀠󠋸󼽯򯄇󿀿򏐅󽾰򏯻𕀎򟠆𚁡򯋲𓹾󟘑𜿠򂀔􍽾󐨊􋿟􀿱𚀀񰳸𔼮𠬙􇁐򟨈󺽟󐄡󲻎󢻻𥀀𐔁𝁟񾜗􅾐񏌎𨽎󿻽􀿯🯾􉿯񀴏􎆠􏧻𥿠򠨆𖂀􎿪􉾑񏬦􄁀񢃤󽆮󞻺􍾏𮯵𘽐򁌇𺿐󟈐󻃁𯃺󺄏󟐅􃽏񡴈󺿯󠄌𚂟󐌃􏅰򐋪𐽁򯟭𒂑񡴊𥄎򍜚𗴰򁃴𓆍𯬅𹸿񾓒󴵐󰴪𘳰񒸖􉷯󎻻󲼟󐀃􃌞􎷯􀺱􎓚󶆐񯀗𺂀􁸌󸾱񢇿𯶟򰓴󮽌􎸱𑂐𾴱𠅯񯈞𫸟򠴖􄋯󐏠󠁐񿿢􊿿򝴬𤹐🗺𑻱񯧯𚄏󟴞󽿡𮠩🃾󾿶􋂠񯓵􍾿􀐆􌿟􏸁𚿿🈀𕀿󰛼􍁿󿳵𑹿򟻹𕁐񀜍􎀀𠠇􈀀𯿴􈀏񰸇󺼟󟫷􏿀雃𓸯󰜄􍁏𐃳𙀯󰗿􊿠𐀇􏆀🨑𕿠񐏾𐿭󿿹𓀟󀄐𜀰񏯽𑂿󯳼𒺰񟣷𑽐񰏼𓀏󰀄􅿐񐠉􎾟񰈀𔀯򏿻𗿯򀋾􌁀𯼀􎀯󿰌𐀐𯔀𓾐񀤂􃀏񀋶𓀠񠘅𒼯󿣺􇀐𰓶𗁀񰰑𚂀򰜁𗀡󠣷􎾟󐔀􎀯򟸈􏁏򯯽􎀐񟳹𠿯󏸏𔀟򿣾􌾿󿧻􆿰🴈􏽐񐓽𕂏󐛹􍀏𾛷􈄰󟏸􅿯񟄊𕃀򲃰􌿠񏇸􆿠𿷩􍾾󿿻󸼏񐄂􁀟󱀀𐀿򰘀􊾟򯫹􆂑𠴅􉃏󀠐𝀢񐇾𐄏𿴇􍀐𐣵􈀐񏳹􎃑򐟫􏃠󠤉􏀯򾜈𙾠򁈅􋿿󠛽􉿐񏜂𘿠𐐁𛽰񠛸󻁿􏬃𔂰󱘌􌽐񏄉􆻯󠌀􋽿񀈇𒂐򟌌󹿀𰷻󼁏􀜃􆿯􀈊𔁯􏴌􏀯򰴋🂠𱇻􆿀񠈇𠿠𿄀𨿏󏳻𐀠𐼗𞁏􏷶𓂰򏴀𠿀򟤈󸿐𐋶􌀠񮸊𒿏󯨃􍁯񟨄􉅐񠫵𓿐񯠂􉀯󀨇􁾟󠔁􇂏󿴄𑃟򯤆􏀐񟨂𖀰񀀃𓀏󯜆􈂠𾰀􍾠񀘅𖁐񰋽􍀠🟽𖾰񀫾𐂟𿐄􎾿񿤀􋃐񿼃􎿿󠴆􈽿񿨄𒂐񏣽𒿐𾣹𖺰𰬊􄀯򯧝􋀐𿴅􆀠򰜅𓿏󠋻𔀠򟫼􋀐𯰈𓀠𠐉𙼑󞓖􀼐񾼕󻃍􍇽􄻍񍈛𩽠򞳾􈾠󟟾􅁐򡬃󪂯󯗘𩀿񠜔𒀰󍷰𗸏񡨀𡆯𾻩𛽰򍫣󢸠󿿯𜺱󑯫𖂟𡐎𿀐𲄓𘽠򂐮􈹾󡜈􌃏򠰔􌽟񀠗𥽎𡀑󰁾󠇨􅽢񂸭󱇐񞤘𐴀󠠒𐿯󠳲𓼠򠧶􅽰󿐀𑾐񐌐𙀀񐣽􉾐򯴛𕽾󯴃𑼟󀜅𚂏򐇹𣼰񯠆𕾾򯳿𝀐񱇿𜁰󞧰􇁿􀗿𖿁񏛸𚼠񀻼𓽐򯸛󼻾󟸢􎿠񿷺󳀿򯷿𔾏򟀀𛿟􏧿𖁰󰳬𖾯󰀊􍀏򯈃𚿠򟘀𘅏򑈏𢄠񰀇􈂐񯈇􌃏򏻪𓺟󀀃𝀢򏿯􂼰񰔂􋿏𠌆􎿠򏘃𘺰󯷣􂅏󀌒􏂐𠠂􉂿󯸚𓃏򐤃𝂠򰗧􈄯󿸈􍼏𠏾􇼐񐧺􂼾򾇷􅼟󰃿󻁿𿤀𑂱򟼃􊿐򱗷𒽰𰜒𡽿𯴁􈃀񏯻𒿟󿐊􉾯󐳵􉃀𐈅𖾯򠧲􄽠򠨇􇀰񏟿𖄠񟼄􈀯񰏾􎂰򑷼􍽞󯐔􀃏󯄃􎾯𰬀􊀿񠠂􉽯򾘜𕻰񯴂􎿿󮸀𹽟򐷹𑿿𐔂􌈠񏛹􎆀򟸃􏀰񟨄󽽰󐜆󹿯򏋹󽾠񏛹􃾿􍯣🽮񎛻𛈯򏬚𐾟􀓱🷁򏌐𓀮􏇰􏋀񍠊􋾰񯨂𜀿񟿷𑾟󀇤􊿿򐯱𬻒򏤍𣻮󞸔􈽯🬑󼿎򯬊𝿠񰗿󶀾󐠌𧃐򁤐􄁠񭳵𧹠򮓫󺁯󀈚􇽏񯳽𚿱𐋰􏁟󠯻𢾎򞜁🃯򟠯𙺑󽄊󪀯󞨫󱁯񑳓𮴌􀋜𒅣𑃦􋅑񯼛𕂎򿨂𤸱󂐈󢹽񟻱񁆐񢌀󡳿󏳒𞳰􏿠𩌞򡣱𠇞󮻮󬀠򐯮𜻲񁴱𓾣𡀗𫼒𐠡􍊐𾌒􆿾򀷏󿃀􁜀𬻝🟾𗽒񬼈󱈑񐧞𣼡񐄊󳼟񠓹𛾿򿔀𒁀񠀈􇀏󠐂􆿯񰟴􅀏򿔄𐾰𠋙􁀿􀛻􎂐򰀅􊀏򏼆𒽠񐗹􎀁󯤅𒿟򑇾𒀾񠄋􂀯􀗺􄂏󟻷𒁐񏠄􏾯󠌈𜿯󀫲𫄏󯤃𥀏󯻿􏅟􏻿𔁿򐓾􋀟􀇧𒼏򰃭􅀀𐄇􈾟򰏸𕀿􀔂􎁟񠛻􆿟􀈅􈿟򿻾􍀐񐌂􌀯𿣻􋽀𯿻𚿠񟫹𖿐𠛹􍿠򰀉􆿯򰈂𑼀𯿹󽿮󰟾𔁐򐯷􄁟󀈆𖿐񏘍𐀏𿳹􆀀񏐄𓾰𾃺𗁏򰿽􏾐񯻼𐿰𐏶􍿯󀜂􎀿󿼂􍁀🧿􎿿󎯺𕽯󐃺􈽀󀐆𦾟𠀂𚿐񯸁𝿐񎰁􇁠򾿾􆿐𐜅􍂀񮜌𐁟󠀀􋂟󿰌􋅠򿬅􈀏󠣹𢿯󡀊􉼿􏤋􍿯􀿿􆁀𐈌𠀏󿘃􁇀􀃸􏀿򟟻􎀿򿬙𒿠񠇸􌀟􀌀􈀏󯼁𔂀𞼁󻾿򠜌􍁎򠠅𗻿򟬅􉀏񯬊􋿠🫷𘂀񠰅􎂯󿯿􉀰򀘂𖃐򿿤􄀰򰫭𐾰򐇹􅇏򀟳𔁎󐼄𐇿򭠄𝂐񁏯𛾞󠔃🺏򏣹􍂠󡜄􍼀񞬅𒃟򐀁𑀀񿳽𒀐񀠃􎾰񏫵􋁐񏄅􌾀🟼􌁐洖􍂀𰄆𔀠𰯽𕾰򠈆􎾐򯣾􊁐񯸉𒀰񀣵𔶐񏫻􍁏􏻽􌾠򟴁􍿀񏸌􎂐񀄀𕾏󀈈𗀯􀏗􏼰󟫽𓁀񐛴𞾠񿳿𑀀򟷹􎺐󏔌𑀟󏗾𕽾򏧾􎁐򰧸𠁠䪲􋿯򟼅𒀟󿨀𗁀𿸄􈁱󯃐􌀝𰨕𑀎𮯶󸸯񐋰󸳱🷬𞹐򀗐􋿎󯬑󬀏񏘚􉀡򱀎􏿑󏨇𖹱񐻲𚆮򿐇𧺭򯗹𖿮񭸚􏂎򁓶𪀀󞔟𘀿𠧼􀼃🐒𬄱򍿹𚂿򝬐𑂿󭸚𤂮􀘎􄿐󡟙񁽭󿄝􃂞򠄚𚽢񐃫􊾏󐛴􌃟󠗾􋁠򏴃􋿏񾳷􋿿󰏾􊾏󯻴􎀀򐘁􃿰񟼆􌾰𑃾𓽰񟿳𐾿􀋶􎿿󀀂􏂐𰈆󭃐􏬄𑿏񀈉𓽿󀓼􌿿󯴃􎁰𐈋􊀰񀔂𓀿󡼃􎁟񰷼􌂯󀇸𒀏򟜀􊾀􀃼𛿿󏻸𐾟󀌂𒁞󰈪𔁐񿤃􊀠󟿲􍽀򿇼􆽏񰟫􅀿򿴂𓀐𿐀􉀰򎷿𔿠񠯼􈀟򀋯𒾰𐏾𖾏򠌈􊀰𰈆𥽯򿬇𐿰󏏿𓂱𰜇􌽯󀔑𕽱򠄁𗀀񀐍􍾐򏸎󾂿󀤆𑁠񰋶𔽏󏼉𙽏󐗺􈀠񰨋􇁟򿻺􊁐񿤁􎾯󟨂𔿿󰓼𒾟򰀋􎾐񀓽􋾀𽧺􇽟񀓻𖿐񿬂𖿀𯿸􍿿􀀄𖃠񐀇􋽿󐐆𑇯󰧺􋁿􀤅𐂟􀀃𐿰𠏿𕀀򽼄𗿠𯿽􍁐𿳜􋁟􀈆􉾠񿷺𓿀𐄀𒀀񏫽𗿠𰌆􏿠𠳽𓀡𐗽𘽰򀀄􂿏񠇾𖿟񀟳𒿿󯳤􍃀𰋾𓻠🿳𒽿󰠀􋾿􀏽𖽐𐷹􋿏󠘀🀟󏷸𗃀񯿫􍹿򀄅𓁰򰐈𣀯󀀈􅀿򠌂􏼐񰏳𑾰񏴄􋿎😄􍿀񏠂􍽏򰔃𕽿󠃾􋼐񰌁𐾿󯟵𕀯򰄂􅽠񡯿𒀟򐃽𒿯󠃵􏁟󰋿􁾰򏿻𖁯󏴃𒽰𠋻𕄰𯳽󿁰񐇷𞀀񏨇􉂀򰷾􆿀🣻𓁯񠌔𛂏󟫿􉿏𐣼𕀯󰇿𜁰򯴪𐂀󰜈𓀟󏷼󴾠񠟽􆀿𿼇􎿯􏴇􊁐🧹𒁀񿨀􎃐分􇁐󀧶􆀠򟼀􎼏󀇺𐂀󀏽𕂏񾫶󷁑𯛼􏿱𠬈𕄯򏧿􁀐𠀀𒀰񡌅𖀀󟴑𓾐򯸀𑁏󐏴󾃾򠈉𝁰󏗺𘻀🤅𓿿󯐅𗂐𰈂􎀀񀘈􉀠񾓾𑀠򰐂􏾀򐐇􍁐򠬃𐀟򯼍𑀟󠗸􌂿񠄀􎾯􀈉􉀠򿰊𝿯󿸁𕿠򏤂𜁟𿬅􇀰񏨂𠀐񿌁􋿰򏰀􊾯񰄂𕀐򏔌􍂀𯿶𒿟򿫳𑾟󂈈󯁐񠃶𝀐񯗸􍂀񏻿􎀯󟸄𞾰􏛻𧁰𿠂􆅯򐣽􌾏󯯰􋀿󯬂𜿟񿯸𘽰򯫳𕁠󀐅􋁿󏰂𓽿򀏼􍂀𾫾􍾿󠀁𓿿󐄃􇾯󰃾􇿯򀫻𓁯𰛾􃿯򰃹𒿏󿯺𚿐񠐂􈾿󯈁􌀯򠏹𕇏󿟿𒾐񀟸􍿏𐠈􊁟򠇽􇀿򾀃􊽐򏸁􎿐𰃟􍀠񿳽𖁟񯨃𐁀𯏹𖁰𠗹􌁠񰐂𐁏򿛺𗂠񎴃𓄀񀤂󿸠򏘅𦀯򠋵𖽏𰋴𑀟󟃾􍽿򠤇􊾟񯸖𜿟􏰆𒁠򟿺𥼟󰸪󷽰򟯷𙿯򞗝𰷯󠔒𓁰񟫯􇂰󏻳𐾟󠈂𓹀𿀇􎿯󐯺􍾞򠬇𤁯𱷺􌄠󟷾𐿏󱃷𖾀񐤅𘼠𿸀􏄿󰐂􈀟󯼃𕀟􏤁𐿐𠌇𐁟󟼃𔀏󀋺􍂀񏷞􎂀򟨁􍂀𰀀𑿠񟻻𖿀񀋾􍿠򰐂􉿰񐌄􌂮򐃔􌁿󀀅𐾾򐃾𐾠񿠄􍁯􏿨𔿯򐄂􎀠񯼀𨾠񀔆𐾰🯶𓿠𐓽𓿟󀈃􊽿󿷽𔁰🴆􌿏򰃻􌂰񠓴􊃏򿳽𕀠𰟻𐁐򀯿𚁠񀇺􉀀򰄅􉾐񀋺𚀯􀠅􍾿󯠀􌿐񿻼𑿰𐏺􊿰񟸀󴀟🳽􎁿򿻽􄸐򏼅􎁀𐄃􎾰󿻸𔁯򯼆𒀿򝷿􋾿񰇼􌿿񿨁𑀟󐋻𗀀򟯴𐁀𐐃􉀰𰛹􌾯􀟼𒁠񐤉𖀐񯰀􅀿󰌇􍼐񯣻𒾰񰘂𸾏刌􌿟򐈍𖼰򰋻􍾏󯏽𚿯򯳩􌾟󯋾􌾀򾀊󥀟󏟷􎁏󰷵𐀟򐋹𔿯򰛴󿁀𐔇󽃠򟳵􅈯􏫾􌂟򿣲􎿰񀄆𗁀🼅󾽯󠟺𑿠񀄅􇾀𿰅𑿏򿘄􍀀𰏸􏁀񐠏𙁀𐋷􏃐񯴃􉂐񀛺𗿰򿴂𓾠𠣶𗀀𰘂𘀯󏿼􊿿󠀀𖾯򯸂𐂏󯜀􎀟󐀋𔀠󯸅𕀰򯳾𒂏񽸃􎀯󯳿􍁿򠛾𑿠𰜅𗿟󀛽𗿯󯐋𔿏􏌉􍀯򰀂𑾿򯧻𑀠񯰇􈃏򯻹􅁿󡫾𛀰򏟵􃁞􀄑􎀯󠟸𓿀񐷿𑼰𯿼𙁐񀈉𒿿򀐀􍾐😇󹁐𰏱􊿯󁏩󻹠񿛳𓁯򏏽𗿯񀈄􉀿󿣾𓁰񐟴𛁰􀏽𔾿󀠕􉽟󿋺𔿀䪲􏅟󟧻􎿿󐨄𓂏򁐅𖂀񏼃𔿿񿨃𒁐🇼𘃯󿷽􀀰󟤃𗂞󠌀𐿞󏻽𝾿󀸂𛽏󰈀􉿏󏻻󽀐𣲼𘽟󀗹𕿠򯜀𓂠񀳶𒾿󟫻𐀟񯯽𓀠񠔁𚿞􏧞𙁐󟠈𐾐򏷸􏿟󠃴𐽰𠐅𒀯󠀅􆿠񰏿𘼿򀏾􌁯􏳼􈽰𱄒􁿏􏴍𢼎򠀋􉁐񟤄􏁿󐜈󼿰񠋽󺂯󯯮𝁯𠈂𐁰𯷸􃀏򟘑𖁐񀨍𡹠򰫻𗂀􀣾󹆿򠧾􈼏􁀁𘼿񑏾𘿰񀀅􅿡񯷼􄾏򰯰𑂀񢏻𒁿񯣹𔁰􀜃􌀐򟈑𓂟󱗧􎀿񟸈𝼿𐏶􏁯𯰊𗿰񀫳􊿰񯴅􆽯󿼂𚿠𞻽􌀟󠃺𓂏򀔅𖀎􀰉𔽿刖􋾀񟨋􏀠𿴋𗁟󐟾𒂰𰄅󫾿󯟺􍽟󎋹􍂟󠗺􍁠𿋶󯾏򯗾􍃏󀇿􍀀𠠄􂁰񏯸𕂰𯬁𓾀󐌁𞃿󏬃􏁰񠈁𓾿󿠉􏾀񏘁􁿿󾼂􋿰񐌏𐀠𐠈􏿟󠼅𙀿󰯸𔾰򏸀𓃯󿬅𔀯󏓾𕀰񐤉􎀏􀋺𐽱񟴁𘁿􏓷𒿠򐘎𜂀񠣼􉂐񟀈􋿏󏷵􋁟󠜇􎾰񀔧𒾐񮟼𑽠𯰃𐿀񟷼𗿰𰋼𔀠󐔃􆿯󰜅􎀀񯸀𗁐񠷼􈁀𰛴𕿯󠛺𑀏󯳿􈾿󏳯𑂰𰓵𚿟򟜊𐾟򯘃𚾟󀈀𒀀𿌊􋀿􏸇􆀟򿻶𗿐񐔁􋀯񰈀𛀠񀌃􃾯󏴊𑻿񰄐𚀏󠈀􇾲󟟽􌅰򠏵𘿠𿔄􍾯󐇾𒁐򿟲􏿰𐏸𓿿񰃶󶿀񰛶􋄎󏛧􀁠򀧼𯂯󿨋󼿿􏫼􈻿򐓹􎻏򠓯𖀮󞰄𦂏󿬄􎿰򿠅󾽐𿜁􆂏𿯼𒃱񠇶􎾰𰗺􊂠򀴊􋿠򏬇𘽠𐼔𖻏򰣼𗾏􀰌𣂰󞼀🼀񐐈􉾯񟳼􇿐񐜊𗿿󏜇𖁯񿴀𐁠񠈖𥈀񟰇𚆿󯃹𐁿򐟻𕿯򏴆󾁎򏧸𘀰񯄃𒁯򠋬𕾰𢔂𔁰󐀂𠃟󰣼𒄏􀐃𝀐𿣹󰽞𿜀𗿾󠔅𚃰򀔊􍾏󯴇􇾞󐔂𗀎򏏽𑼿󯘀󼀰򰳶􈀏𠓿􍀀񠠂𓼰򐛷􍀟򰏵𕀰𐃿𓂟򰌄𖾠񠘆𜀱񀌀󼀟󀟷𝃀񐰃𓀠𐸉􋾟񟔁𓁯󠨃􇀰𰌁𒽠򿓷􋾐񀜅󹀯􏯶𑿡𑰉𭁰񏟷𑾟󠜁􈀠󀰂􎂰򏟼𬀿򰘂𓽿񀐆􈺟󐜀𒁠񐈏𙽿󯫿󻁯񀔅𓿯񯬂􍂟󠏼􋀏󟬢𗃟񐈈𚿀򡜇􉀐􎿶𜁿򠌐𗽿򱬌􆇐򽓱􇸐𿼃􏂰򎳨𗀰񯠑𣼿򏐆𙁟򯀆􋾁񟸀𕆑𑄒𒼏𠿾􍂐򟛾􎂠񠀁􎀯󠨂󽾰򠴋􊁠𿨠𚽏󯘆🀁񐿶􄼀񰣼󴁠񠔇􏾟􎼅􏿯񠠃𒿯󰜂𡾏􀜄􏂏󰋾𔿀𐛽􋂐񐔄𕁯􏴊𓵏刕𗀰𐄊􋿠򿻸𚁟񠫹𕿯򯌀􃸰򐋼𑀿􀤟𕸟􀋼􉀿򐏻𓾰񏬇𚿐񟴊𓶯󟸋𒀿񯨀􍽡񠏾𒿰񀏺􋂟󟻾𓺰񟠃𐀀򠋵𕾟􀋿􈿐񀗽􁿰񯠆𖿰򯣼􈂠򟬃𓿟󏴃𓁎󰬀𕽰񯟢􄁯񮿼􌀐𿤂􄁿􀏳􎁏󰧻􎂏򿇷𐁏򠄁􏂰򟷪􇀠񰜆􏂿񠣻𒀿󰄂𐾁񏛯𡿐򠜂󽄏󏛽󭾰𿧹􌾿􏳽􋿀𠀘𕽰𿨉𑀐򯻿􆁐񏜐􎿏􀳶𔼰񀃶􉂰񏯸􈿐񐈅􌀟󿤂􁂀񟬀􂿠񀓻𒀐𠋶𠀿󏧻𕀿󿟾𥽿󟬂𚀀񯴂𒼏刐𿂯󟼆𙾯򏠃􀄟󠤋𕿐񿤂􋀿􏬃􍿟󡐃􎿯􁋾𖿯𰧹􂀀򐯽𒁯񟸀𐀰𿷿𗀀񯸍􋿠🣿𠿎󠏿𒾯񟏲󽿀򏟺𐻿񟨂𕿀󮫻𐾰𞷽󹃠񮘁􍀀𐏶􈹟󏘃𘀿🌃𕽑𐄃􆿐򏧸𖀿𱷾􀀐򁇼􆾐򮟹𑀀񿿷􍾿󐌐𩁰򰫼🄰🴂𐉰򀛳𕀞􁐄􇀯󠀃𳁠񐗴𙀏󐣴𒿿󿟷􋿀🳽𓁏򐨈刞󯼅𓃰🻻􈾰򀇾𒁟󰼅𚄐🧿􎁟󏳷𞃏󏿺􌿠􀷾𒻠🻺􉻐𐃷𘽿󰜊􊶟񡋾𚾐򰘈𔾐𐴉𞀀𠏴􎂀򲋺􉀿񯜉𑀠𐬩𑹟򠀉𕿏񐷾𕾐𠯱􈁠🛹􎾿󯜀􄃐񏧾𒾁📹󾻠򠸒𒿏񱌆􎽯󠏺𗾯򰇾𐿟򠠋𔃠򠃽􏀿󰋸𛿀𰗼􎁿򯤃𑿿󐄇􎿐񯬀􌃏󱈛􃂟󰋽𚼀񰸊􏀯񀀍􋁯󀣷􇀐񀰁𔼀񠘀𑂟󞰂􎾿󏓳􌀰񰃻𖾏򠣿􇁀񞳼􊽏󐏽􇾰𯿽𐼰򑘀𝀟񰓳𗁯󯋽􍀐򠈇𔾟󠯾𒿠𿻨􌿟򐴂􎀏󯣿􀂠􀇽􌂀񐌐􆁿򟰆􍀰🤅􋀞󰜟􊼿񠄄􊁎󠀃𕽠񏴀􌾰񿼇􅾀򐋹𗁐𐣾􃽰񯰀􅿰񀜅􊀯󀋹𔿐𿷽𐃏򐔀𖀏󏫸𓽎򱴒🅟򠸃𝽒𑋳𐾟󯘀󸁿𐴅􉿮򱏣𓀱𿀐􁀀𯐑𝾐󮰉𥼯󀘊􁇏󟤛𧽐񏧱󪅂𰰅𜿠򎤅􈼞򡟺𙇿򡇺􆃁𠘺􄄱񠈁󰼀񏷶𑳱񏇳𘂯򐟵𜾮󠤌􈽁񟳲󻀏󱓷𕻏򀄏𖂡񯧿𩁠񠠞𕽰򑌍𗄠𣇵𕆮󡃾𞺾󍈂𓾀𰈉󼂾񿷮􊀀񿈃𗉿󯋿𜀰񿜇􌽰𭏴􁁰𿠚𤁯𲌀󯽎󯷴􍽎񯫸𤀯󠜮𫁯𞻾􂀱򟴃󶁯􏰅􋺟򟄊󾼠񰻩􎾏󏟿𐂀񿳧𛁐󱣽𗿀𡸓𛿠񀐃𐽟󿯾𥃯󠃾􄽰򏰗􈀀𰄁𐺿󠨃𗽐𐠅􇿠𠇾𘁿󠛳𗿿򱀇𗀐򏠂􌁿󀀃𐀰𐣿𐇟񠴆𔽰򰰊􎃏𠐀𕅏󀐈􌁠򀔄𔁀򏈏􈀯󯰂􈂯򠻿􇿟󿻽􎾿󠛼􋿐𿟸𗽐𐬂􌀠𯸂𔀀🻿𨁰񐗷𖀰𿷸𖾰񟬀􎀠𐇷𗀟󠟻𔾯󿿻𗀐򀐁𖿠󟔇𗃯󠗸𔾿򠈂𒿏󠇿𔾏󿯻𖈯񐏷𒃏󐜏𖀟򐗷𑂯󐌈𓴀𐘌𘂠󐛾􍾀󏸏􏽏󠬅􎾯󠇻𚁐񰟾􌂀𐠄􍿿򠀆􌽰񀏹𐾐򠄇𕿐刈𖾿󀃶􈀐🷾􍿯󯳵􎿰򰃿􎾰񠔁􍿟򐄀􌀀񀗹𗀿󿼅􏿀񟼀􈀿󀟽􍀭𰏒􍾐񯨄𗀏񏷽𒁯󿯾􆁏􏴑𖿐󏷾𑾯创􅿯򐇸􎿿􏤈􌁀𐐄𕾰񰔀􍀟򰃿𔾐🼅𓂐񞰔󵀠򟫏𑴀򏯫􆂠𮷹𛃀񮫯􆿿򟰌𡺯򒌑󿂠򠰆􃁯񞿸𤃟񾰒𘽟񐟲𷂑򠜊󴋀𑋲󫺿򀤝𡼏򏄇􁾐𿤎󵁯󞤌􎉮񀔒𫀀􎰂𘼐󞤃񁀢񟜞􋁎󱄃𘽐򰰌󺼁𞿶􍄟񀀉🼠򠰊𙃠𠟷󼄿󾸑𒀠񠐍𫼐񀔙𐽐򑏷𛿯𞨇󺾟򠰛𢀢􏌆𔉰򏈂𢀑򿰇󼂀𠄁𤆠񱼄𡽿񟠊𧿢񀄆𴂐򯐐􂾀񯘎􃆑𑃸𪾰񡴀𕾟񠷬𕻟𿿸􃸐򐜄􈽰𐃸𗻿񟏳󯁡𰛵􍾠񿗬􊿯󰀂𚾟򠠅𪂿򐋻􍿠򯬍􊀟󰗽𓻀񰨃𘿐😋􍿰񰈄𒂯򠓴𜾿󀻻𖀯󰄁𓾟񠋼􉀡𐠂􀼿򱳿𐿀󰐁𘃐񠓹􍁿󀜀􌾟󿈀𖁿􎬊􋂀𯳼􈁏򐔇􇾰𰃶􏿐񀫽􉿿򠣹𒾰󐬀􎾰񏐄𒀰𐬃𕽰𠫲𖿐𿫹􎁟񐃾𗿠󯿵𖀰򀟷􍀏󰜅𖿠񐷿𝾀󟨈𑂠󏻻𑀟󀜉𕀐񰄀􆿟􏬉𒷿򏫶􉂀򠰅􌾿񐛸􋃏󀀀𐾀񯴆𙾐𐌃􇾠󯬈􊿯񯼐𛽿󿧽𖿀򰣾𒀏󠸀􅽏󿠃𒀿􀈀𕼠򐋻􎁏󰤀􏀿򯨇􎀰𠈄𓁟󀓾𓁯󐀉􏁠񿫾𕿿󰈀􅁟􏳸𗀯􀔀𑀰󰔇𑀯󏷺𑽑񿯵􎁏󿳸𗁟󠋽􆁀🧼􌀿󯰓刟🿽𒿿􏸁𝿏󟷽𕀀񿣿􎀀𠀁𖿯󠘈􉿠𰓹􎀏􀘃􎿠񠤇􈿯󐌕𓾠𰟲􉾐𰣼𓾀񯿽􈿠𿼅􇀒𑇰􉂠񀔅𝿀񿈌𕾀󟴂􏾐򀏾𘾯󯧶𕄠𐟵􄿏񀀆􆁿􏬀􂁯󏜀𐾯󟴃􎀠󐌃𘾞󀗷􋀠򰟳𢾐򿫴𘁟򰃼􆿀󯴀􇀿󯿶􂿿󰐀𒾐🴈􍁐𰋻𐾀񟈋𖿏򿬃𐁯񏳽𖿟󟜎􉁐񏓹󮽠🰋𖁐񟴐𒾯򀈃𘿟򐀋􉂀򑘀𗿰񿼁𚾀񾈀𜀟􏟿𙿐򰏽􈼰𿟿𞀟󿸉󹂀򟰆􎃐򠧿􃊯򠰂􀻏􁏾𗁯񏻽􊂀𰋷􁿀󏧱􆿠𯼋𐀿󟷾󹀯󀛻𖀰𿷼𗀟򰌅𘾯󀟵􎁐𿫾􎿰🃾𓾟󟴀𓾟󟤅𒿏󿴂𐾟􀌀𘾐𐘁􌀰𠗽􉵀񠬂𐿟򐔂𑂀𰔀􍀰򏫾𕿿򡤅𑁐𠐇􍿿󿻙􊿠񯻷𙿀񯼂𒀐񏰁𓀀񟓽􏿰𩒖𕁟󐋺􌁿󱔈𖾠򱀋􄿠􏴉􆀰򐧱𐂿񐃱􍾰𿠍𓽡񟛶𢿐񰠎𖀮򀀌􇿯񠏺𖁟񰔒􇼿𯴂𜼠򞧶𔵯񰃵􄽯򰋷𧾮󿻸􊿯򠗶𓽏򡌑􈽿𰌈𒅐𿴟􌁐񯜒𒁰𿻶􂇰𐃾􍃐🃟􇼯򀈄􍂟󠈂𢿰򀛺𑿿󑀅𕿠𐄍𘼯􀃾𜾯񀳿𒁿򯳷􍁏󰘆𗀯򐛾􌿀񐜒􎿠񿰀𓀀򟤂􄁀򠘈􎄰󰰇𑿟󟸅𙃏𠋾􉀟򯤍𕿟󀗴􎂯󰜀𠾰񯷫􊁀󠟨􃀁🜊𔼠񟻳𐿏󿜁􈁯󿇽𒿐𑄎𙁏􏧠𜿿󿰀𐁿󏌅𓿐𞷽𒁿󯸂𚿰񠇴􂿞󀀅𘿟􀃿􋁐𰀃􎿀򰀂􎁐񏣺𒂀🛽􍁀񀀀𥀀𿬅𐁿󿨀􅿠񏴁􇿟󀀏𒀏򟿶𝀀񏰃􍀠𓄋󿀿𮻹𘾏𯻼􎁏󯻶􋿏󏼉𐿯󏸃𑀟󏯻𕀀򀬏𛀠􀟹𗀟񠇷􊁀񏳹􈀰򞿽􇁐񏴇􆂟򠌙􏀯􁀁𘼐򡓳𗾯󿸈𐾠򰟿􄽯󰄃􎁟𐸆󴾟􏃷󾀐𿸟𓼟򠃵􏽰𮷽􊻰񰣶􇽟񐋻𣆯򁫺𐁏򰄁𜁏򎼀𱿐񯬆􈿏򞜅􌾠񰓹𒾀𿴋𖀐񀈀𑼰򏻼𓁐񏸀󹿰𰟿􈼰򟠊𒼯󠗼𒿐򀀀𒽠񏰁􎁏󐨁􋁀󀘇𤁯򀋸𕁿􀗹𙼡𡨉􆽏󑏳𜃏󰏱𛾐𐨆􁽠񡏸𓿠񯠈𙀏򏏵𕄠񾯯𒁰񀀊􇀿򿌌􏿟􏏹𡽯񏴅𒁰񠏹􎀐𐏷󾾯􀨆𓼟򟻾𔼏򠀄𐀟󀋺𑂟󠗺𖾀𠇽𔀯􏧣𗿰􏸈􏁯򰋶􋀟󟳲𗿰🨀𗿰𿷱􋅰򠃲􎁀🰅𧾿񠃹􋀏􀣾𐆏􀤍𑁰򏫺𔿝󯸂𒁠𞬍𓂀𿧿􌃿򯴀𓁐𠈅𘾰񏳳􍽠񯬅𝿏󱗼𑾟񿧹𗀿򐃺􈀀𰃹𕾀𐧷𔁿򐌉􉽰򐬄􋁿񟳵𔿐🷸􉀐򿌅􆾐񠋻𗁐𐀅􏃟򰀛􏀟򿴄𑁾󐧻􊽿򿨁𕁟󰌣􇁰񀐁𣀰񠜅𴀯󟜋𖀿󠰎𑀟󠃸𔀿󏻴𜿏󏐉𓽠񀜂𔿏񀘒𑇯󰋿󺄁򀌈𐿠񀏾󿃟򐣸𛻯𠜃􄀍󿟾􇂟򿰍𨾠񁏻𐻟󀠗𞂰󟗾𓃎󐣾􇁱𠀎𵁟򏓿𜀏󏷾󳊐𠣼𗁠򏤀󽁱񠋼𠾟񀋸𕾁񠳲􌁐񀿬𖃯𰘄􌿐񾸄􆃿񐣵􈻿񟫽􎽰򏧺𘾀󰣶𢃑󯠂󽇏󲏹􆆐񁔀𥺯񭻭􁼐򡌇􉁟􀗾􅿁󿃪𚀿🠇􇹠𿃼𓼰󬼓􂅀📱𠁮񏏻󸼯󯣧🀏񯄊𝁯򰠑􈄯򰯼󿄐𐘕󺻑񟠁􂶞򎰁𖀰🯤􀼀򯜆𗼠񯧺🃀򑗶􎀯󿻹􎿀𐐃􏽠𐗽𙾀󏻽􏽠񀘄􍀠񐔁𒀐󀋼􉂐򐏻􌼀𯴂𜾿򐗭𗾐򿻴𗁏󯯶𚁀񏴆􎀏򐔁􋾟󟻹𒿀񰟻􋾯𿷻𛿯򿠅􋁟񟴇􂽰񐃼𑾠񀃧𑿟򏘆􌿯󠨃𒿯󱟼𓿰񯼀􌽏󠬆𔽯􀈆𒁐񏳿𢀀򰨊􊿠񠜁􋃑򀀈𑾿򿧺𖿟󿴃𐿟󐏹𐿀񟓽𔀯򟷻𒀐񀴉􇾟󟰏􃿠󯬅􊾯󰠐𒺟򯼃􎼰񐏳𡀯󐐂𕾐𿰅𐇐񁃵𒂠񀃺𐾯󿟷𓁏󟣾𓼿󠀀𐀐񐀂􌄀𠀅􇿀򀌅􍁟󠐄􋾀񀇷𓁟󟰁𕼿􏼃𖁟󠌅𖀏󟴂𐂏󠓜𓀠񀛽􎁯򰘂𚁟󀈇􏀿󠣽𕀟󐨇𓀯󿧾􎿯񰛻􉀠𿼂𘾿񐠆𑾰񠛾􊾟􀗰􈁿𯻽𓁟󐋺󠀿󏴇𓀏􏳻􏀀𐓴𐀏󰛹𑁿󰗽􌀐𠐀􍿐񯠘􋀱󼼬󟇐񯤉􃻀򰃷𘂞󞿸􈇰𼼗󶆞񾏺𝇐򲀒𔁟𐜜𒁟򿸁𜿯񾃔􆷮򠈓󪄀񮿻𰀞񀌍󺀀񑘀𒉡򮨘󥼀􏄅󺄾򠌀𧂟󰿻󽀑𽼆󪀯𞿩𚷾򎰏􈃞򯏩𓃀󾇺󱾞񰻻󯶠󯘂􋃯򀤀𞾰𐬆𦾯󟐐𧀟򏰇𘹟򞣿𗽰񠟽𱿰𯬋􉾯􀤆𔻐񟷾𛁐񯳽𑾰󰌌𐃏󿻽𔾀🸕𯀠񰣵𜁞󱃏􌾿񠋵𐁠񯘏𶾯󟷽𓃰򟯴𩃯񐄖𐽐􎷾􈾀򿛼􏁠񾸊𘀐􍠎􏁎񰗽𦁏􀈅𕼟񰛻𙁐󯿳􉽟򰬆𙀰򠈉𕀐򟫾􁂰򲘂􊼰򰇽🁏􀛷𒀠񏣻𚁯򀋵𞾿𰛽𐿐𯼃􏅀𞫴𒽏󀗱􏄏񟷾𓿟󐀂􉂿򾈆􉃐𐨊𕀐񰄌𖀏򟀊𐀏󰠄𒾏󡇿𘿐񏻻􆽿񀯺𒾿󿿼𑀰𠐈𩀠񐛽􇿟󟴃𓁡񐐀􏾐񿣽𓿟򰜍􌾠🷳𒁀𰋸𓿯򿼀𗾿򰌅𓿠𐌖𑿐񀈆􊀯󟼊𔀯򿧺􊀿刟𘀀𰋾𙀀𿠆𒉏󑋲𕀰򰈀𓿀𿸂𕀟򯛻􉼠򀈁􍁏󠏽􉁏񐬀􊀠񠔆𖀀򀓻𛿀𰀂𓿏񐔆𕽟󀓵𖀠𿫺𖀠𿯻􏁠𐇾􍀀񰜀𗿿򰄁𖿀𰀇􋀏􀌇􋿿򀔅􌿠𐛼􏁁񟷮𒿟󠏸𚀐򯜄􌾿󯨇𓿯󟧾𔿠󠓽􍿠🸃􈁟󰏽𓾿򠌂􍁐񏻾􈁀𯰄𓂐򀏾𐿯󿧻􏿰񠄄􉾰𯰈􋄠𿈁𒾐󠼁𒿠񏿽𒀯񿷾􎃀񏫽􊀀𠀇􎾐񿜆𕿿򟸇𢿟򟄆𑼿򐷽𒿟󿸃􎀯𯇵󿀰񞼇􅺿􏴈􊿿򏸃􍿠󐗾𑿯󐗾􎀰󐸀􅀯򯻺𖃐񐀂􆀁񿜇􊿠񰃽󼽀񟫼𕿿򿬁𒽰󟸙𐽯󏘀𒀡𠌅𕁯𯯹𜂰𰤇􇀐򠷼𒀠񞴋𛀀𰀅􎽏󰔈􋻯󀐇𖾿󠟽𚀐򀗻𘀰𾠂𖀟񿟴𜽀󡜍𐿯򏷺􊀏򀔇𦀀򰏿􈃠򿬀󹂀򟬃𚿟򰬃􌀰🯸􈾟󰄁𗽰񰗰𔀿󀷽𖁀𠇽𔀐򀏼􌁯򐌂􅀐𯔅􏀟򰋻􌽟􀋿􍁠𽻻􆿐񯼂𘽰񐏾􍀿󠌁􎿠𯸃𔂰򰔅𐁏򰔁􏶐񮻾􍿰𐘃𐹿򠀂𖾿󯸆𕽀򯌅􏾏􀌃􎁐񏨇𑿯󯸂𒀠򐜂􎾿򰏻𕀀𰐅𔿰񏧶􋿰񠃺􏃀󑏱􀀯󠣳𠿾󀧾􋁡𠣵𓿟򿠏𒼿󯼃刁󟠊􊁠𑋴𔁀񐌉􇾿󀤎􊀯򟴊􊾠񏯹𐿰񯼦􊇏𯋾􍼟򯷸𙿯򠯾􊽰𰏷􉾰𰛹􊿰񏬃𔄐򏳺􊾐𯰆𓀟󏻲􏂰񀏺􉂏󯯹􄾿򠏻􆀿󟻾􃃿򡛶􎼟񿨃􆂟󏯽𐽀𰨂𘀟󰏶􊁁񟳦􇀏󰄌𐄠򰳸󾀠𩅅󻾿󰬍􉁿󾴇𒀐𿴉𔃀򡬉𑽟򯘍􌃁𑀅􍿯󟓷𑁰򰛻𙿯񰓭𜂐򀏤􉂏󰈎􋀠񠨂𚀯󀇽𒾯򐈆􉁯󾿺􉾟󠏷􏿠𰌁􊁿󠃾𓾿󀟽􈾐򯇿𒿠򏧾􆿯󀐂𑾿𐏾􌾟􀟹􈿯򠃼𗾟󀧻􏿀󏻼􍿟񏣽􎀰🫾𩾟􀗻􄿯򐤅𖸐𠀄𘽯󐔇􅁰󰐀𛿐𰏿𓿐񱌅𖂟󰛸􊀀񀓿􏾠񿤀􇁰󏧽􉁏񟯸𓿏󰛽𐁁񐃹􍀰򏐐𔽰񀇻𔁯󿣺𒃟󐼆󸀀񰔃􆿯򠨃𗀐񟼂􋁏󰣹𑾰񡌄𐿟񯛼􃁟򯈅𓿀𱴄􃽿򰗺􁿟󯓿𖾠򰟾𐀀񏿴𢀐񀗷𛂐𿼂𝀯򯧻􆂰𠘋𒿟򯘆𞿐򀃻􏿏򿟯􊿀񯻹􎽠񿫻𣀁򯧵􍼟򿬁𝀯󏳿󺀀𐜊􌀠񿻺𕄟󿛽𗀰󠠀𞽰𿳰𕀏􏓭􊀰򀛸𐆟򰜊𓁏𰼁𑂠򟋽􀀯𰔀𠅑񀣵􍿟򿌅􍁯󱼈𑾐󟈌🀀񾳩𝾯󠣱􈿿򿌄􎾟񐃱􉿐񐣪𙀏󏳸􊃟󰔁􌿏󿟳𓿿򯴃𔃟󀣾􊀐𯟹𔾀񯧻𓿐񐌃􆅐𰔀􄁯󿤄𔿏򰃿􉀏󯈂𒾿󿸃𒿐񐏽𐀯򠣽􇼏򟷺𑽀🴎􋁐􀤈𖿰񟴆𗼐𿬈􍀀򏻿􋁡򯫿􌾿􀘆􊀀🴃􋾀𿴀𒀏󿼓𐁠񠋽𕼰򿰁􆂠𐐄􍂯𱄅􎀐򟓾𣀡𯼅𜀿򰃿𒂐𯴌𘂰򏷳􍂿򐜈𞿏򿘄􍿟󀐂𑿝󾯽𐼯񿌊𗼮񟯦󿾟󠗸𤿯𐏼𘁐𠄂􎼐򏻴􂻐򀧳􌀠󟔃󵄀񐼄􉀀񯛹𔀏򿠂𔁟󿯺􆁐𐣿𒿏􏳹𨿐󱟷𨿠򐘗𤻐󠠀􈾿󡀓󿾀񐧻􃿞󟛳𞽎󰌇󺅀񑌁􃀠򞰅􅾐򯯤􈀏󟈀𺄯𮻿󷻯򟰉􉼁𾯭󸀏򀓸𘾀󠈃𔅰𠈑𦂽񠤁􅿰򞗻𣀀󽸋𮿯򱀓𝻀󠜃𘃁󐜃󻃟򮬍􌾐𿻽􍂡򰸃𚸯󟠰􋿯󱘎𗽏򿘋𓾠񡘃􁀀񯘇𜾿󯠇𧾀򟣳􉀾𯗳𡺠񠄀𚅏󠗬𢁿򀗐􎁯𞼓𗿞𾼕󵷿򿼑󹃐𼼇􀁯󯗻𖻎񯫽󻆐򀔀􀃟򲃰󵸱􎰁􂹐򐴊􀂀񏛼􍼰񿯬􃽯󯈅􌃀𿐉𘀀񀃶􏿮񯳿𓂏󿗻𑀠񰯾𒀠񏸆􊾐𰄁𓂐񯈈􍀰𠘁􉾟󐣸􏁏򠜈􍾿󐔃𓀯󠈂𖀟񿟻𕆯󡘄𐁯󯸂􋺯񰜅𗁏󯷺𓂐񎼃􈿐𰏼𒿐𠀏𓀿󠃶􊂯򟷽􋀀𿼄𒀀񏼄𒂰񀔅􎽏􀣿􋿠񑛺🾐򰇹􋾿󠰃𓿟򰌀􊿿򰏾􆿐񠔀𔂏󰠄􋾏󐟸𐀀󀌅𔿠򀗶𕂏󿼀􈀠𰌄𐁟󰯷𕋠񏃶􊽠𰀄𐀰𯗹􊿐񀗼􍁀򏻿􍿀񏴀𑾐󠈂𒽏򀔃𒂏򯬂𒀟󐈅􏂠񏷸􆁐🸇𒁐񠀄𗁰𮏿𕁐򟯾𐀀񯘁􏁐𿼁􊀯󠌁𐀿񠇹􊀰𐗿􋾐🸄􋁐񀋻𒿿󀛺𒀐𐨂􉿠🫹𒁽𿳜𓿰𐗹𖁏􀋿𐿟󏫽𒁐񟫙𕿐󐈃􎀿󀈆𐿐🻸􍁯􀋽𒾰𯰅􈾰𠏾𐿠𿤀􋁰𰛷𘳱𠼒󷂱񮻼𜀰񟧳𰃞󰣼𤂎󠘀􋁢󏋽󦀠񎤑󨀒򀇶𤹑𑧏􉄜􌿬񁽑񀨉􋁽󐈌🄯𨯺𢂟񀧽󺀐󁜀󿷠򿤐󼃿𝸓󫸀񠫷𧿠𰏣􎀯򰔝𶿾򽜎􀀾󐣾􄼎򎛮𒁠󐿭𚃠𡷫𖂠񿨄𒂱񟿫𕂱򱳯𯁐񏰇􅾀񾼃𠻑񯀅𒾟񰴀𨂀󾤔􎾰񎳸𝽎󒐁􋾎󏸊􇿞􀃧􊸑🫘􏾢䪲󷼞񐇻𒁯󯇲𚆯􏷻􃃠򿗴󸀰󠛫𒳾󰌂𝅱𒟱󼆐򞈇􉄐񠴂􏁰𿬒𕾐񰌁𓾎馧𖿠񏼃􈾭󯯻𚿏򏨃􊀰񐈃􊁏󠋽𔀟󯸁𓿯󎜃𙁀𐀁𕽰𠀅𑁏󏻹􋾀񯴀𑽏򀟽𔾯񏰂􊽯󁸃𐀀򐏻𓻮󀜃𜽰񯯽􌀏󎯹𑼟􏛾𓁯󐛔𘀟􀷷􌀏񯻾􍁟󏴀𑿿󿧶𐁯󀇿𑾐򏸄𒿏􀨄𦀀󁃶􇾰𰌈􍿠𠀇􌂏󏻽􈀀񟳼𐻀𐛾􅾰񐯶𑾀􀘀􎁠𐗻𗾿񐄁􉿠񟼅􄂀񐣼􍻀𯛺𕽀񠧹𓀿򟘃𒁀𰈄􄇰􏣹􍀀򠋻𖾡𿜁𗽀񏻸𘀟򿫻𕁿􀋽𐿰񿳵􈿯󠘉𗀏󀏾􌂀򎼂􎁿󯻼𒀠񏤀𖀰𠏿􌀠𿴂𐀯󿷴𓁐񀐀𐿿񟤂􌁐𰏹𕾰𠃽𗀰𠬀𓿐򠓼𐀾􏴄􎾀𐀃􏁞򰐃𐀟󯿽𕿰񀜁𖀠򀀃􈀿󏻼󦿠𿬂𑀰𐣾􋁐𰓹􋀿󿯾􎁀𿬄􊿠򐏺𓁏򟰃􉼠𰇸𓿯󀀀􋀠󀌇􎿰𯬀𗀯򰈈􌿰񀏿𓽠𰗻􇀀񐔇𐿯󠌆􈿠񀃵𓽠󟨂𒼿򀃼󮿞󐈄􎿏򟴂􊼀񟬀􌁏󏸂𗀰񐠀𑂟󯤂𕀰򀈉𕾀󠇽𕾟򠏺𔾰񀋺􎾠󏣿𓿿󀐁􋁠񠘂𒀀𯼝􋂁🐀􎿀򠳼􃁯򐔂𓿰񟷽𓿐񀨇𝿐񰓺􀿟󯤂𑂯󠐈􏽐𐃼􈽏󐐃𒀏󯯶𖀰񿏽󼀾󀌅􀀠򎳽𓿯򰔃𒀯󐇵𷂏򠗸𑂟򰛿􃷀񀨍􎾀𐃷𗀏򠄃𐀟󿫽𕾿񐇹𖀿򐛽􍿐𐌀𝁎𰃾􋽠𠀀𐀏򟧷𕿠񏯻𒿐񐏿􍁐񎻽𓾰𰔂􍼟󰇽􎿀𐏺𓾿󯳽𕀏󐛹𓿀򀐀𓂰񯿼𐁰񀟹𖽯󿸆􍀰񠛽𕀠񞻴𓁟󏧳􏀟򿳹𒀰🬀􊾰񐌂𓿠񐀂𑁏󏳻𔀠𯼃𓀀񏰂􍾯􀟾􅾠𯰄𐽠𐃽𔀏􀃽􍁰则𒽿􀌇􎳿󟳽􍿀񀟾𘀏󏻸􍂀񀐃􈾿󟛲􈀀𠓻􇁀򀄖𔼀𰏻𓿐𐀀􂁠𐠈𘀯򐤈𓿿󰀈刟󀔊􌁱򐯻􌀏񿫿􈀀񠈀􏽠񯼀􏽠𐌆􈀐🳶􍂀󀀀𗽠򂄄􍀯𠘃􌿰񠏷𤀰򿘄𐀿󰟽􍁐𰈊􎄠򿫰􋾞􀌉𐿀𐤅􂀰񯓹􎿠󮔁􏿀𠌊𔾿󏴈􋻯󰜅􍿡𱓽􌽿񰄀𒼠𯴆𜽟񰋧𥿀󯻸𪁐򠯸􇂐󯸁􎾰😂􃁟󟰏􉽯򿼃􍾰🼎𔀏򿻻􎸐𿷻𔽠򠔆􍾰𯻾􇀐𠣾𔿟􀌄𓀎𯸄􋿯򿻻󾀿󿷾𑿐񟧸𐀟󠇶𖾏񰇿𕿐𐇾󼾞񯘃𖁟󯛹𓁟󐗸􌁐񀇸𑾢𰓽𘀀񯘊􎁯󁼄𖀯󰏾􏿯󰀃𒾿󰓾𒀠򐗽􎾰򐈀𓂯󀇻􍿐񟷴𖿏󿻾􋀰񯠂𕁠񯷾𖁰𐔃􋿐򐃻󨿰򀈁􉁐򀐁􋾐򏤅𙾿󐇽􊿐񿫽𕿀򯸀􍀿􀄁𚀏􏟻𕂀頩𖀠𐏽𒀯󰌆󴿰𿼈𚿰񀣹􍄰򀀂𔾿󐈆􎁐񏻿􅁿󐃿􋀀񀋿𑿠񏄀𕁐񐤊􎂑񰏼𠽯򠗾𖁠񏼍𑾯󰛾𐿯󀔁􍀐򏼅𗀿󿏽𚿟󰈈𘿰񰏺𐀏򿣽􏽟󠓿􈿏󠈁𘂐🸃󾿐򮫻􋿠𰐀􅀿󰇺􏾰𑌉􎃏򿠍􈀯󮼂𓁀򀓺𘀏񐋾􄿠򠏿􏀟󐄌􃿟񀃽􆾠𠤂􋀀񎿳𕂀𿼈𐀠񟯻􍀏񯧾􋾰􀈄􎀿󠣹􍁯󿿽􌁰𿴄􍿀񟼆𑀏򯧿𒁐񠄀𚽀񠏺𐿟򿷼𒺿􀏿􋿟򠗰􆂠𿼆𜀯󰔂𕼿󰀈𑀏󐈈𒿾򀫸𒿏󏼈𓁟󰌂𑿠񯴆𓂿򐨉𕿠򯷽𔼠򰀐𒂠񀄊􌿟򟰅𓂐񠐀􋀰𿨈􌿠𿳴𕃀򯬤􏁰򏏴􎿟󠼄𙾿򟤂􍁟򯟹􎻰󏃾𕽟󿘃𓀑򟳫􍾀𰤂𝃞򰇵𘀿刞𗼐𿠩􈾟󠗶𜾁𯴈󤄯𱌅􃿀󀄀𑀏󟴅􋿠񟷴􎾯󐛻𕽯򰬅𛿀񏴄𞂿󀜆􀃠򏜇𓿀񠨁𐿐񰛱𡾮򿰏𑀏󯳷􀁰𡇽􋿐𐻼􃼰򐃷𪀐󟏶𨅯񏯾􉼐🤈𷻐򿏸𓂟񟻾𛃀󿴄𐁏򯸂􉀎󏯵𑽯񏋽𙁱񲤊𛾟񠣸𙾰󯤂􎁰󮼔􊂎󮸍􄼏󏿻􆁀򡧿𐹟󯐉𜅑𐌅𒅏񟐅󽹡󡔇􋃯󯯶􍽁񰴃𝽱򰧾􌁿򏗟𦵞󰠉􂼟񀏳𡽟񿤎􌆮󮻩􇁝򀨓􏷟򐜀􎄑񞜕󸿿򮻨󶾞󰿸𐆮󰰌􄼠򁣭󸅐󾄁𕾠񏣹󼾱񟧼􃶯󟜅􎿿𯳸􉀟񍻭󻁏󯟿𐀐𯻽𑾏󿤂𐿠񯼆𔿠򟻻􋀏󐗾􌽀𐫿𚀿󠏻𓿠񀐂𐁀񠈁􊀠䬳􊿐򐘁􍁟󐌁𑂿􀟾𑀏󿣹𐽁𠗿𗾿󰃾􇂰򟌁􏃏􀰅𓿿򏼉􎾿󯫾􏿠񐃺𔁀񐤂𑾠𿜅􌁯󠀃􇾀切􍁐񿯺𡿰򏸄𚿿󯬂􍽁𿬅𓾠򏬇􋁯󠟺􆂠🧽􈿠𐟭𔀰򠛹􉿿󰐃􈿰򀯾􌀯򏼊􌀀𰳸𜈐񟷿􎿠🳫𓂏򐈃􍾟󐋹􎼯󀠀􋀀󰄂􍾡򟼃􉂟𐌃􉄰𐌁𙿰𠏿􎽐񐔀􌿿񐈁𙿰𿸀􊿀🇻𐿀🼀𑀠🰆𕾿󀇹􍾰𠃻𑀿򰃬𐁯􏫼􍀟򠐆􈀯􏻾􍁰񏯼􏂐񀓽𒿏󰄀𒀮𠛣𓿐𿴄􆿎󯬃𖾰𿴃􋿀𰛟𙿠򐃻􎀟󏷾󦀟󠈅𐁯򐟿𐾰🷼𑀠񏷹𒁟󠛻𔀟󰄆𘀏🈂𘹟󯗰𢸯񾘅𭃿􀄀𛺱򠓏󷻏񟯔𑾾󱃮󴀲􏏯􋆁󡠁񁼒񀘏𳁢򿷮󥋐𰫯󺹡󐘅𘻠󰯐𭿮󰳥󶸠񐏸􎻯񠨌𧌟𐔊𯊎󿳗􋃰񐳶𣸮򢘕𘀯򰄃􁿰񰃫󩾏􍠜𳅿򞷻􄁁񐫵􄼱񐼤𗁁𯬉𢾐𿐗􁽠򀣽𝿀𑇴􉼿𠋺􁼰񏀎𞄟򡄍􈃟񞐂􏀀񯸄𘿟򁠘󹃏󏳸𑽡𠌎􃁿󰧶􃿟􂔕𐁀􀳾􏃀🸇𙿯󀃸𓻏󰼌𤄐𠠁􇂀򀧻𢀀𰗽𓀐󟘄􈽰󿧱𕁀󟻹𧁀🯶􏽰𠋹􄁏񿛼𖁐񰜃􍿐򟸅𐀀񐔃𔾏􀘂􏀿󀌀𓾐𠈆𒀏󠈇􈿠𿼇𔽟򐐁𖁀񐏾𐾿񾏽􎿿󏀁𕻠򠏾𓁀񀇺𐀰𠐃􊼰񀀈𓀀𐀌𗿠𠃼􎀰񯴀􍿠񀌃𑿐𿯻􎾠񠜅􊾟󿸊𓿰񏜅𝿏󟤁𕀀𰜃𗾐𯸊𕀀😈􇀯􀏸𐇠𰜉𔁐𐓬􋀐󏻳􏿠🬊𓾟􏤈𖁰𐀀􎁰񀌦𑉯􏸅𕾰񯤍𖂏󯸌􎿯󀇶􋀐򰃼􎿀󐌆𔁑󿟻𔁿񐜆􎃿򀏾𛀿󯷽􈽯󟷾􉿯󠃿𜂐򏼁𖀏󯛻𘀰򐌃􍀯򰋽􈿀񠏾􊾿󠛻􌁐򏳢􌿟򐓽𒿰񀗼𐾿󀃺􎁠𿻾𒾰񰐈𘀿󯷿􏿎🫑𐀠򟸄􍿞򏏽􌀏󐈃𐾰𿰐𗁠񠄄􌾀𰀁𜿯󟨂􌿟󠣻𐀀񠗼􍿰𿻿𗁀򟴅􋾠🿽􏀯󯓿􋿐𯯶􍀏񀄂𒿰󯻺􌁯󀔀􏀏򀈏􃁟򐈃𚀀񟧺𐀀򏳹𒀀🷶𒿀𰌂􆂟󠔀𔁐𰐁󸾾񿻼𝀿󠌃􅂀񏴂􍿏򿫻􌿿󠗻􄀐𯼊􌀀񎰃𖀠򐃿𑁰𯬅𐾿󠈇􋿿򿤉𕀿􀗾􎃏򠜃􌁿񠘖𖂏񰘉𕿠񠐁􏃀񀔆􉂟򐏹𒀯􏸀􆂯󠏾􊿰񮼈𑃿󏫷􈿀񐫽􉀯󐟲𒿟􏻷𐀏򰿼𞿟򐗽􍃏󿐊𗿠🼋􊁟񐇽𬀯󰯽􍆏􀣽􍼯򯴂𖻐񰳾𚿟􀈈𒾏󠋻􋾯􀇽􉽰񠓾𞀐񰇴􍀟񟤃􌿏󏻺𓀿򯸊􍿠񏤇􎀐𿳼􌾰񮨂𔁰񿰀𐿀񀘆𐿐𐈀𐿐𯴅􍂠𰯿􎿏󐌃𕆰𑋸𗀏󰐇􎹰𿬀𔀀𠄂𔿠񮈂􋂀𿬃𒀏􏫨􉁏󏴃𕾟񿴃􏀐񯤅𕀀𰜅𔾟󐗹𗁠𠟺􎀾􀃸𖀐🣶􎾀񏻾𕀠򐟵􏀀򠃻􍿀񀣷􍺀𯼃􆾿󏷾𗂀򯯽􉾠𯛿𘿐񀛱𔿠𰋸􇿯󿿘𑽯󰔄𕼀򟫷􎿿󠀀􏿐𐜂𗵿򿫵𑁟󰄄􉀮񰄄􆃯󠈊𚼿󀌂􌂀񰏼􌿠𿨂􎿠𿷺𐾐򠌃𘾠𑔊𒿐𠓹𑀠񰠄𥀠񰐁𙽰🫽𓼠񀈀𡃠🻴𑁏򐔈𚿟򏻱􌂠񟷺􉾯񰇾𗀐𮌈𕼞򐟮􍽠񰓶𡿀񟷹􆿠񀇾􏻿򯼞𓿠򠏻𞀀򟬀𥀰򀌀􅀠򎰉􅁰𐘀􇀀𿯺􍼰󯳴􆾠񠜃𒿰񿣺􉿐񯯾𗀰🷵𓾰𰟽􊿰𰐃𕾯󰋻􋾽򏫼𒾿󰗻􉀟󿯹􈿰񀣸􌿀񰃻🁐񏰃𓿐񯤀󰽐񿣺𒁠🴀🽿􀛽𖾐🿻𛁮򐀁􋾏򐔁𗁀𝓽𐀯􀗺𖽟󰌅𕿰𰔀􍾰򐋽𛾠򐄁􏂏󯣺􎀟򟯹𑿠񟘀􂾿󿴂𙄐𿟾𗀠񏧺􃁀𿼄󿁐򀣽􎿯􏯾􏁀𠗾􌾯𠫺𒀯򏣸􊾰񐌃􋀿򎗻𓿐񠨀􍽯󠋵𓿀🬃􉀠񿬈𨾀𯳻􎾰񏷼𔄀򯳾𚀿󠠇𑁐񯴁𙾠𿬁𔿟􀄄𕿟􏤀􍄠񯻽𔀰󀌃􊀏􀘅􇁰򏠉𒁰𿣹􌾟񀋹􄃯󀐄𝂐񟣽𓻠𰠌􏽏󿧸𒃏󏫾􃼏𰄀􋿿񠀉􍄟򾗵􇀐񞸙𑺠򿼈􍁀🫼􁿠񿸊􆃟򿠉􍃏񟳞𘀠򱇭𖂾󡃱􏿠񯳸􉀯򯌂􄀏񯐀􌁐𐐀𓃾񏨃𓂰񀈁􊿎򡴋𨿐󿐁􌄟񐫦𝀟񯓡𘂠񯧭𘁐񮣽󾾠񯴅󹂏򎸃󽂏񯿢󰼎򰼛󻁿𰜖󥅏󠳦𙿀񐈈𕁟󠬚󮿠򀧷􏼡񰀜􁾠󑄀𘁎򰨋𛼀󾤊𑻟􏬅𝂮򿰆􆆐򎛫𖃿􀳴󿅏񐫲𪈟񰗰󿽎򯻶􋁎􁐊󮽟񯐈𚃀񰋵𖃟𰏰𚃯򿰋𑂐񐷸𙃰󠤀􁼰侻𠆢񿐀󽃠򀬈􏂏򱻷𡽯𱐙󥂿󑠃􆃟򞣴𨄯񏴢𠽞򟯙􅀰񁜃𐆟򠸁􈻿𰘎𔀠𿔔𞀐򠏷􇀐񰸁􉿐𰔔􋾟򟻿𒂯񯧿𖂯󠄈𒺿󿇸􅀐𐗺𗁠𩒖􋾂򯟿󼀏􏳳𞾠𠯽𔀀🴍􋀰񀐇𚀟󰈂𕂟󏯼􅾡󿳶􌀯𰓼𕅰񿬂􀀐򐗻􎀯򿣼􄁟񰟹􋀰򃀀􌿿󰐂􏾏򟷹􎾰񏳽𖾯򟸄􋁏󀔄𜾯񿓻𐂏񿀖𙽠򮟾𐄐򡼊𗄯򟻮𔂰󞠌􂾐󠗾󷄿񑤌􆁰𮋢􍂟󿰐􁀠򁄓𚁡𠷧𠀯󀳴𥽯󽿖𸂮􏫮𹺟򰫰𒺠񏜍𒅿񐰑􉼏󾼗􋈁𐴦𛅠𿸐𢹟󀯼𞼿􏗼󟽯򀔎􍂰򐴈𝿏􁣽𝀏󠘎􌾏񿸄𙀐𐈃𑿟􏃻􅀯󰌂􋾐𿷾􅿯򀓺􏼠🼃􊂀𿧿􎀏󰏸𰿠𿬄𒽿󟴉􌂠𐜃􏾰񱷺𑾰𐇷􏽠򰌅􉁏򰈃𖾐򟘈􊀰񠓽􌁐񏼕􇽐𩖶􉾟򀓿𑿰🠂􋿠𯔂􏀀񏴄𒂀񾸀𒿾񞓸󽀡򟯾𓂐񰷴𑂮򰔂𐾰󿰇􌀯򟳷𕈀𿧾𦀐𾴔󹾮򯼉𔿯󠴗􎂯򟻸𱾀𰜉󻾏򯼈􃾐򡀂􉂟񏠎󱅿󿧿𞀏򟷸𔸏󀏣𔁰󐏶𔿠󿫹􋽀󿿻𮽿򿔅𗁟􏯷𖂡񿨊􎄏򰠁󾾠🸊𙃮󀘊􊃰򐣷􆀯󠫸􅀏󯰅􀿰񟰘􌽏񠜃𚾿􁗹􈿿񏠉𑀠񯼇𛁐򏰃􄄐򏐃􎀰񀬃􆾮🌀􎁿󰃴󽁟򞏿􋂿󏧻𖿯򐌛𐀰󰈐𚁀𐈐𱿠𿠍𐀀򐃽𑀟򐤘𔿰񯐂𒿟󯿷𑽰🰉𔀟󰠉𙁏򰈑𐾰𰠇􀂑𠧵􄀯󰏿𑀿􏯹𒿡񯤊𘿯򯨈􍀠𿛸𔁠򏧹𘃠𠳾􋿿󿣿􏾰򟬎󸁿򰫹􋽰󯬇􀾯􏟽􋁰𿰈𕾟𠟻􁀀񠗿𑿟𱼇􈁟񯗷𑾏󠔂𒀐🼀𒿟𿬎􂾟􏬇𕀯򿧼𗾰𠠖𙀯󠯴􊀀󏼆􇁐󐨃􌽐񟃹𓿾󀘉󮂿􀀋𖿯񿏺𑾰𐇫𙿠𰃺𝼐􏻸𖾠񀣽𗾟򁈆􆂐򠔆𐁿󰓲𖼰򟤂􍀠𿨈𛀀𱈁𐂀󐈌􏿐񯬅𐻮񀣷􋁟󟸄𤁟򟣻𓽟󠏾𖀏󠏽𪾯󀄊𘾰󟻽𚁀𰨆𔿯󱏶􆇏򠈉𓿰򐄀􌽐𑟿𓆯񐛸􁿰񯨄􉀏󟻸􄃯󏬊𓿟򀃺𗃀𡈇𘻰󮣳𐁐񀣸𔅂񠀍𕀠񯈈𚾠򏴋􉼐𿄇𑁿󠄁􉾁🜇􌂠񯼀􇿏񰘌𓀰𿈁𑼰񀻶󿽐񰐂􍂏򾬈𨾀񯛽􁿯󁃲𛽑🋶􎂀𐷸𛁀󏛪𗸟򏷪𗿀򐐄􂀐𠇼􃂿󾷽􅁯򐷴􀿯򯬉𔂿񐀈󩂏󰷹𚃟󰫴􇁟򑈊𑿰򯸆􋺐󐀗𖀰𰔉𓿎𿈀𗼐󯈇􇀯򀗾𛁀🃾􍄀􏳺􋁐򰻼􆃯󐀀𓂿🬈𖂏򯴃𕂟󀄊􆼰񿰂􈿯򀣸𗾿򀔝𔁰񿯽􋿟󯛸𯂏񿻸𖀰򏟷𐀀𿯸􈃠񠐍𖼂񀟴􁁟󰸍􊀮󑈄𒽐򿗰𠂯񿫮􄁟𰃶􉿯󰀌􂀯󠜉𔀿򯬀𓿰񯨆𗁠񀗸𒿐𩒖𕽀񏴈􇁐񏬊􌻐񀧽𛿿𰃵􎀠🯺􅁿󠀃􌿯󀋿𙁞򀌆𐁐𯸌𝂐𯛼􉀯󠀁𓾰񀈀􍀯󠘄𒂟򯸃󽾿𿜀𗿐񠣵􃃰𰋺􍂿󿴃􈾁󏻷􍿠򟿼􉀐𭯽𐁠𿤈􈀰󀄅𑁯󯯼𐁀𰄃􉀿󏠅𓀀𿸃𖁠󀗡𐀏򿏿𞁏򯿱􅄐𠤂􎼟󠈂𒾿򯸇󾀰񯸅𘿠򰔈􌿯󀛾𝃯𰐃􊀯򠏲𒾿󟴇􆿟򯸄􉀿󯼂𜾀񐗮𐿏󐌀𕀀𰘀󯾏󿗽􏿏󰘀𖾿􏔆𕾰󏸆𒿠𐈁􄂟􀔁􍿠񐃶􉾐𰇾𐼏󰈆􉿏􁇾􇾟󿐂𕽯󟫼𒾠𯸈􈿰񠨂𕿯􏰈􊿐󟻾𑼯􀈂𗀠𰛶𒀐𰌂𛀾󐜌𐀰󰃺􄁏򒗹𑾀򠔊𔹮񰫺𙂏刉􄿰񰤃𒃯󐄓𗾠򏌔􉿟򿜄􇄿󏬀􎾏󡜃𒂀𯯺𑾠񏸋􏺿󐧽𖁐񱓾𓀏񰯵􉂏􀣹𖃯򟯻𐂠󐋽𒾐𿳻􈄿򁐇𚿐𯟶􎾐񰌈𒀿󿰊𙀐񏨌初򀘋􊀟󀌀𣸐񏤆􁁏󀜏𐿟񀗺𓾠򀌉􄁐񐻯𙀀񠌀𔻾񐳹𐿞󯄀𚽰򯻽𑿠򿳾􌼐񀣱𕁐𐋾𚀀񏳽􋃟𮘔􈻀򿧢􃁏􀳶𗀏󠘌𤁀򀈀𚿮𐓱𓽰򏷶𘾾񟰁𐁀𩒖􁁿󟧹𐁠𿼁𓃐𮠉𑀠񏏽􉀯󿯮􈁞򠷾𓃠񐷽𕂿󏬡𠀱򀓳𝾠򠋽󶃟󿧹􋾠򰋸𕿐𿻷􆽐񯘒𗽐󰋺𔀏󟈁𓀟𓀎󿆃𯓠􌁯򰸉𜄁񠠀􏻱񟘃𐀰𠏹𕀾􁬆𐈯򰃰􃆎󱨂􌆑𞨑𥷯򏏱􂷰𯌘􅺀񁛣󺶰񠣷𑂰񏈀􍿑򰻦􍽐𰸂𔄁𯷽􈿰󿸕􅆯򏀈𖿀󟋵􇹱񟨃􋾑󐗽𒀰󏫵𼹀򞸈𛁠󟟴𐀏𞬁􎾯󠐂𙁏𐜈𞽀󿬆􈾠𠛾𓾁𯟾𑼠򀟽􄀯􏄁􄾯􏬀𝻐򀓽􈀠񿈊􃾯􀳧𔽯򏰎𩾀🟻𔃟󑗺􆿯󏐇𓿑񏯾𺃏󰜃􅃀𐛻𒼰𑃱𔾐𰤔􃽏򠈃𜿐𯟾􄀟񀫽􆀯񠈆𒃟񑤉󼽯򯀋􏿀𰗱󷄰󟯨𦿟񀃳𖾞󾸇𜽰󏳵𑃾󀄂􉶯򠬆󿺟򯗮􄽠𰏻𕁟򯸋􀻱񯣲𠈠񏈓􆂯􏻫𪂠𠌂𜾾𯰃󰃐񱏴􇿐񒃶𗃞󏈊􌻀򀤍􊀀򡷷􆀰򀗲􆿡񿠞􋼐򟜂󴼯񯋿𐿮󿻼𘁯󿳹􎿠񰗼􏃐񠏽􋿠񐏿𒀐񠈂𚸐𰘌􊀐񀿽􍁿󟯿𒁟󎈀􈾰𰔃􄀯󰛼􆿀𰃙𖄠򐈄𑁰񯸉􅿟󠣾刟򠀆𔂐񿨉𕁯􀇼𐀎󏸈𕀿򐘂𕀐刂𑂀🻻􎁰񰌀𐁀𰐁𐂀񿤊𪆟􁈀󺀀񀟶􁻐񀃰𥾏󿴇􄿯󀣺𗀐񿸄𐃏󮤀􎅮򲌌𯾏򿷺𓼞󰣴𛀠򍛾􋿏񠬑𘁏򀠑𑾯򀓽𜿐񢓩􈁯󎷸𘀁𠓾𖾁񯫺󼀐񿰈󭁐򰨂􇾠󎐐𘃟񰄁𞁀񠋯󴄐𿧹􌾿򱐃𓿠񠏿􏾯󠗼􊀞􀀅𖂐򠌈𐀐𐣾𕾿򐋽𐀠􀐄􆿯󠈁󺿟􏗽𓀠񀓾𓁐񀀊𜀰򀘁𐽿󠐃􁁢󿸄𓀠񐐉𛿐𰀆𓿀𐣽𒀝򐠅𘀰񟫾𕾐񁄂􆾐񀇺𘃏󟯻𒀐𠌂􋿐𿷿𐿿󠈃𐀏󰠀𐂏񿰍𓽿𰗺𕿐񏿽𒃎󠋸􍿀񰔈􇾿󞰃􂁠󰇳󻿿򿰃𠿟񿷾􍿠񠗸􆿏󿛦𗿿򟻩􍁠񏛯􊁐𿤁𐀯򠤔􀀰񿿮􍾟񰌊􀾟򟰊􋄀񐤃𒸑𐠒𔿟󰤇𚀟򿧸𕀰𯻽􍼏󰇿􉀁𠃽𒀰𰃱􏾎󀧾􆿠򏬅􌿐񀤇𜾯󿟺𔁯󟌅𕁀񟨃𔃏򿓿𔻟򰫲􊀏򟜎𔿀񀃽􍿏󿴃𘿯񯰅𖷯󲋵𕁏󰄃𘼟𐌀𕽯󯴊􏀠𢈄𓁐🧶𔀿􀐐𕀐񰜀􍁐񏐃􎀐񀴉􎾰򀯺𗁠𐘁􅿠򟤊𓁱󀗽𡃯󏿬𓀀񏣼𘆑򀀏􁂰𠴄𛽐📯𑈠􁔚􂼏󾐅𥁰󞫹𝽠𠸑𒻀𮛶􅂎􏯴󹅀𾯩𝃟򟬀􊂀𰨌𝺟󰤅􅽯󾗺𞺐񞨁🽑񰠇􆀏񁣻𤀿􏀅􀽏󿛻初򏓼􍁏𯛵𘃀񏷺𜃠𿸁􋿿򟬌𕾏󟻱􍀰𐌄𖿿񟴊𐁰򟸊𘁠򐃔𒿰󯳽􍽑海𒿯򐀁𘾟򀌇𑾐񀏷𐁐🳼𕿁򟴬󾂐񐈄𓀰𰔅𐾰򏣺𗿟󰋪􊾐񏫺􄁯󏳽󲂀𠓿𘂀󐋼𘾰񰏺𗀐񟴍𘂰𠐈𖀏򠈂𞁯򰬙􊄡𿸎􃂏􀻷􅾱򑐀𬾡𿧻𔿠𰣥󽀒󏨋𝁞󰟭􎂰𠧺􉁐𿿼𠾿񏋪􋁰󯈅􎿰񀣤𭀁𞓵𒾟򐨅󹿀𠸒🀞󀋦𖀿񟻾􅀯󟜅𕃮󝬌􉀠󐫸􏿟󠛾􎽒򟣷􊀟󟧭🁰򰟻𘁐󟳺󾅎󡗻𐁠񟋾𚁯򐃵𙄀􀬌􈻟󮳹𗾏񐯵󼂀󿬒􆼐𯫸𜄐󁀇􎃡𐗵𜄏󑜙􍂠𰴌􃁏󭰜󶄡񰛻𚽠񁟪􉿐𐃬􋾟񰄂󬼲𠧨𓾁󟴀􋵟򯣷􈁟򐐀𕽐񟻴󺃐򱈊𚽰􀬂􍃿𠏿𕽐񟷺󼿑񠄇𛂠񏠃􋀰򑇶𔀠񏴅𜿰𯟿𠾏􀤎𔂠󯻸𐿟󟿻𚻠񏜀𚀀𰠆􋁀񠀊􎀟񰌂𓻟󭰁􎾟󟐊􏁡𠄄􄿰񏳷􎹯񮯮𖺯򯐂􎀟󀀙𑁰񞟿􈁟񐴉𑀯󐳶𓀠򟋿􉀰󠴁􍽰򀧺􏾠󏿹󰿀򟘇􆷰🸂𐁰𰛳𑀐󠫽𓾀𠠇𖻀񐌑𐀿򰧶􈀏𐃾𑿐򏬁𖀠𿸁􈾰𰠃􍀯󰀂𔾮򰔇𐾰򟨌𡿟󐄈𐀠񰈀􎂏󰇿𓂿󿷽􊁀񐣽􍀠񏴆𝽏􏰇􍂿󿷾𑂐񰣽􏀏󰏴𙾰򠔂𓽰򐨈􈁟󡄆𕀏󠔍𘂟󯷽𘾟񿧾􍽠򀇽𓂠񯷬𗽏𰔋𵾿󿴈􊂀򏋷􈀮򐔌􊁀򏸁𖾠񮸐􎂯򯣹􏾠𱃼􍾠򀀀􆼀򀇩􂾰񀄈𜁠𠇰񁀰󐣹􍿯񰯰􊀿򠨃􏀟򠛹𖃀򯘄𖂰󟛽");
static const Tensor<128,96> layer1(U"񇶷򃵀񘟓󑻜򳎰󽛞񋰈󄾽󽝈񫷚񏂻󫆢󇏝𽪞񈢀򨜼񘌺򓲝򰋳󒳠𛏈􂏦񍣆󢬾񻩅򛷞󈞛󠷞򙏒𙀽󍨾򷈼񲟉򓷜󽤣󢧗񐏒󫯄񌎦𳾼𶻕򛶪񛊳󔒪񌏚󢦶󍇇󉾽񦖱󣶒򫲣󓓠򐯆񊆎󍱺񴖽󮅕򳶺􇨣󝨥򇮣񻂞񌒀򅄽򲛙󳰃󈰃󦐜񗏝򹹀󌗗𲲽𺇔򳱇񅒓󟪷񳯆𘥝󍵫񌐽򩼊𣴹𸱻󝤂󕏑򨿓񍓱񙰼򂶛󃵱򢑓󠄉򜏘󽬙񍲄􍐽򼆊򻷛𣭋󭾪𭏑񤜁󍀩򮐼󺠐񻷠𬛋󥫒󍯗󥼜񍗾􌮽򩴨򓴺􂢋󢱘󸯔󓎏񋭵𛄽𗵱񳲩󧸓󕊶󐏘򓕈񍞵򷊽󯷚𣱽򚑃󠃠񭯕𻲦񌗶􊶼𯾳􋵲𫫓󥎐𔏣񕐜󍯯񂞽񬆩򫳅񙔛󧹄񳏖􌹱񌓆𝠽𛟆𳶾𪶓󇍳𕏂񴨗񋼭𐐼򲺁򳲀𭀳󕡂𣏊󻣬񋒠𭀻󶓷񣯆񶰳󆔘񇏅𕗓񋨡񮄻񊢞𳮺򈰳󈫱򿎻𭷿񋼛󝈻󯘒񓳭󵎳󑅀󄎳􊾪񋙪򱄼񟭪򳯓􄿣󌿝􏎸򃊎񋞉𤠼󲛢񳲤𝅘𝅥𝅱󕍀󿎱󀶜񋠱𰸼򬾰󣯢𻭓󅳴󼎷𚆰񋱕򋄻󪶟􃭻𬭓󍻗󊎿򐆟񋆫񠈼𺏃󃬎򳅓󑐢򯎲򮑄񋦚𩴻񚬊񣮰򝭣󈷯􏎷񞁰񋭅𾠻󱌰𣳳𞻃󌎂򻎸򸺣񋯠򰐼򃆙𳯍񨩃󇋜󴎷􋾱񋡾򐤼񃗬󓯋򱟓󟺘򛎽򎤒񋸷򬠻򯐡󓮮𔦃󆬩𵏂򰬍񌌝󩬻󌴂񓲠񠾣󆁗󳎼񑡷񋏏󝰻򻖂𓳫𕁳󚱔󤎵𠺊񋥴򦈼󁾻𳭫󹼓󋕿󻎵򟪽񋱲󜄻񬜉󃭢𢤣󁸡𯏊򶺤񋸭򕘻󜝒񓰮񟪃󀟹󬁰񮼅𐁿󠘅󽾏򐫶􈁐𿫿􎾰򯌐𡀰𰃹𣾑񿧯􂄰𯌇􊂡񠛮𑼿𿛿𠽰񯈁􌂀򑠃𙼯󠃵𚼠𱔋𐿰𯷷𳁰񏣳𤀏󐌎􌄁򀃼🽠񐟶􃽮󏄙􈂮𿴐𞺀󰬄􂺞󝻾􁾿󎘇󯹏􎴉𗂏𠟺𑾐𑬀𔇿򮄎𓹁򀏾􌇏񮰑𘁀󏘃􌻐𰓭𻽡𑘌𝿒𩒖􊃀󀗺􊽐𐷾􎀿󟈋𖼠񯜀𖿿򰰅􍻠󁈍𧀯񮓸🅐󟔂􌷿򟰂🁟򰗼􃀎󐔛𢃿🔦􌄰񐀕𚀯𠠋𓿱󿜏𐀰󏜀􊿀󀋷􁇰򐻛𕁠𯗼􌻐񯷽􃽰🧽󶼯􀨓𜻰񮻺􆿱񑃝􉄰󰘙𜁭🜈􀴮🗲𥀑񑯡󪺽񞨎𙽎󞛮𛾏󱳥󫅿񯴎𸽱񿔃􊀟򍿙􉼑򠇽𘷎򟟿𥀱򱇪𚁞񐄏󽹡񑤦􍿯򀌃𞽠󱜈𤿑񮻴𑾏򰘘􆾱𐟑󿅭𡣢𠀎󿤋𠼟󲸕􊻏𠔖􌀿򏯱𰿭񏳔􇿰梅𧄐񰀇𞸏𐻱􌻿󟿰𣅰󁰄𞽞󐻣􈺽󐸡􇾮񠨗󣾰񽠀𚁣頋􈻯🸂𝾞󟛺􆿿񎳯𖷱򀠀􏀯􏰗􄁯󟣩𘁟𰏸𡁽󰇳𔻱񯼈𜾡񿤁𱃍󯸣𓀀򱈁􍾐𠐐𗃁𽷡󶺭𠀕𭿁񯠇􇆀񡇴𨂰󎤉𙾾󞯸𗾰򀋹󺼿􏷽𢀰𾘊𤾟麻𢾠𭨉񀂯󮨊󰹟󟟭𤆟򢼚𦀐𝔰𸾎𯛑󼁑𮫭𓺿񠰂𜀍🐇𝁍򼿛𪸾𿳰𤹠𐃧󻾞򬿩𧊞𠜈𷂍𱔀󬋱򀈰𽳿񟃷𥁠񏰋𘂐򠧦􇀯𾬎􂻀򠔈􎂿𿐂𖂏񠌉􏁑񀣘🾯򰃶𘄞𰈅𛿀򾼎𩾰󰔀𓻑𰸄􉀱󏬀𐄽򏷦􏀯󟄂𣂏񀋹𘀰񀔇􉃐񰈄􍿡񯣾𡾟􏀉𠿟𑃾􎿏󯗿𣿠𰏼􏾞򟠃􌂠񐫿􎿟񿘁󲃠󑌋𛿡𱀁𠀠𯋳􍺾󠀄𜾐򠠀𕅐򟣼𘽡񁤌𛁯򿷽𔄐𠐆𔀟􏌀𒀿󁘂𘄟󐻤􉁏𾿲𤃯񏐆𑾀򱀌􋻠񿘈𗂟󎗠𒄿񐀌􊼟𿬂􁂠󀛦𘻮򐗹𙂠󀘌󹆾􏸊𢂿񯓸􍄯񠫰􎅏󑯮𨷒𠟼𤿰𐈉􎿮󮤨􆾰𯔅𠼞󐜅􎿰򟷸𪂯𰛵􅁯򐓸􆿯򡗻𙿟󯔏􃂠𿰋𪀀󠌂𐽱𡇺𗿐񯔍𒾱𿴆𤽯𾳺󾂟󰫺󽾀򏓿𞁯񠃞􃁰󡇤􄂀񠛸󼾿񰔃𑽰񀸆𕃀􁋴􋃰򐳷󽸰􁷘𢉮񍌅􋇮𝼎􍀡𐗲󺷎󀧴𐃯󁛾𘼡򀛭𖿰𿳷𭽿󿧫􂀯򐫾𓅢񠸆􇀿񁷹𼀟񞸂𑼰󁨦􌀠񰼃􄉿󀃹𑃮􏓒𡂡񀟼𖊠􀯱𡅮𑋺󠄁𬼆󾄀󿬀𢃏􏃪􂼍𜿲󯁯񐛳􈶐򠟫􁾏󿧨𨀡򏘇𜂿𰯯􃻎򎨕𼃡򐳰󸶾񽔂󟅠􏃰󭻱𑛱󹂠󽫼󩴢񯌐􁽯򮬎𯈎󀬏󧃏󞔡𕻀𯘀󺾠🻯𝀿𰓥𑁮񮿼𫆿󟬃𔂎񓃻𕿀𾨁𠿁𓃾􍀁𑣲𖀯󂌍𗂠򁓴𚷏𐯥󼁰񽟼𠃏򯴋𐅠񐏼𖾏񡇹􈼐🴄􆄏񀷰􇿯򯧶􊹏񏜉𜆮󯛰𐿯򠴄𪽯񱇾􍻀񀨖𐂯򰿦𝁐񀟬􍀏􎧮𐀰🏩􆂠񁃥󼃀󏓹𗅰󱼊𛅀𯸏􁆰􎫺󩂟󠼈𑽀񰷟𛅐𐷺𕼎񰄒𓀏󾃱󰅁񁀗𖻢🸆𐸢𠣵𫹀񐀉󰿟񏴰󾳿󾿴󿅟󐗚󶀁򾈇𒁡񰠎𧵱񡈂𡂁񝗤󳴞󯛶󶃀񏰏󪃮󑛷󡿀򽣏􄅞𠋧􌽎󠔍𚽁󠣷𠿏󎯩𕴀򏻳𥂑󢳥􀼰񠧼􏅁𠜅𕺀񁌄𠅰򎻾𓽑𝼍􉆏𯳲𚵠񟫰𘽀񞧺􊼞𿗽𔽟󟬘𝻱񏐁𑁮󾌘󻿾񐓹󸹿󯨋􉽠򰼌􏆠򟤈􊿮󐟺􅂁刕𥃏򯐅󺀞񟬓𝿏򁀌𑄯󀜚𜼏񿟲􋽀򏬀􄁑񏠎𑾡񿘋􏀁𑃨􄀂򱄆𘾁𯸝􀽠񯷤𘄮𐃰𢃏񡨊𔿠񠰈𔅏󰔄𛂁𯐎􈀞󱜃􊻟򝿾𚀏󀟰󾾰𾗴􏾠𯰃󵁿򀻸𨃏󠻻𗂰򐈄𡄐񰄁􌁠𑸃𖿠𞃻𛁿򰰎𐃁🴁𜂯󐈂𕾑񞴅𐃐󟀋𓽠򁌂𒾡𞧽𝾑𰄍𞾐񐇫𙀟򿯛𓿠󯐇􄄱🴉􍿠𰷸𔻏򏴂𖃠񰀐𑄏󯬑􇂞􀼀𜿰򠜋𝵠񰬠􏿱񀐂􋽠񀗭􈅀񐣸􊂟򱀍𞂁񀼒𞁎󏰊𒂀򯴂𓾐󏔉𞀏󯬓🾁򀏩𓅞󿏵􍳰󞧣𪄞𠷿𰴟􀓨􅄢񁔅􈂿򐧿󨂰񯼋𖅠󡄈񁴏􏟠􉵎𝰗𜀠󮇨𕵁􎯬􉻏򟿘󪾾񲓺󼄁񿛧𓷑񐴇𶻟𾗢𑽯𑛿􎂀𳇻𔽰򿏷􁽎󠄇􎄠񏓺􊂏󀸄􄿐񐃶𝽞󏠁􉂰񿘓𥾐򿄇􊿏񯴕𒸐򠃺􅁿󠀛􂀏򑫦𒼟򏨅𠼠󟸌𖀐𰗯𕀞󰀄𕃿򰨂􅂱𰤌􆾟򏧿􊀀񟨁𗂐򐷹🀽𯴂􄾿󠿾𘀠񏐀𛁿񀤈􉀟񠰎𑼎򯛴􎀿񠌄􎽀󏴎􋁟󠔉􋽀񡀡𞾰𰛺􅄭򟤍𜿐񰫶􇂐񿷪􊁑񀇾𖾟􁃼􁿠󾬈􍅟򟿽𒀰𰀀􎾟񿔂􎁑񯘃󽀐󠬉􉽁𱀅􌀠𰯺􀻰񮤙􂀟🗸𔼐񮤈𐽠𰫯􍼿񱇽𗀐򑓽󽀏𰫺󽁏󎫩𔽠񞤄𓽀񞼅􃿑𠤄🻀񐏺􍿟𣚣󿀾󁈗𪀏񏬋𣂟񰏸𐂠񐋺󾺿򠣽𜀠𰇾𢾀򀈊𐂞񰃳𓀀򱌝󻃒🐊􅀯򐧾􅿯򐘋𜿰򀣟􋾠𾼐𜂢🛸𓿿􀗷𒾠򯰂𒿯󠰈𒃿񏨏𙻐񱸈𖅰󡄅􉁏򰌀󰿡𰘕𲽯򠣨􍂯򡐘􄀐򿣽𺽾􀘉󳀏􏈁󣉁𱯬𣾰񯀕􂾮󀤖𗀟򰬊􇂑󏇺𚽟𾴆􆾠񱬖􁅀󐃾􌁮𠛿𓀟𐜇𒸏𠈉􋼿򿄂𔿟򰀁􄿀񏛼􏄎􎿸𗽡🼇􌼠𝸃􅈞􍟥𛻀򰀃𖄏񿫱𖾎󟗮𣂏󿬁𠿏񰏺𔅿𡳳􌻑🬆􋁀򿿴𐷠񿼅𝽐򏀅𙽮񠧩􈴎󡓯𠅟󏀗󳾀𭣿􎀁񯫻􏀽񁐆𚃰󀐌􀀏𯯠􆻏񐳠𘅎򾓢􄾟󾗱󭴁𡐉󹷽𮏯󿁯􀷮􋺀󏿸𤴠󮜀􅆟񑸖󠽰􎯧􊄯񿯔𓂀򿫵𘃟򟐉􁀑𯬕𡂀𞣴𐁟󐌎󽾿󰴉􊁐𐣺􏀀𰬇󯆐򀇽󴁀񯯺𖀀󞌂􃀟􀯹𑽿򡄇􊅐򀔆𐀐񟘁𑿮򀠀􄸰򏫽􎿠󑈆𥂯󟴐𙂀򰨍􋁐򯻸􃾠򯰄𤂰򯫶𘄱򀯱􀻠𰘓𤾀󯣽𒼠񠘚􂅀򰣮󾼀󯧳𒾠𱟤𓂰񱐍𖿰󯴚𗾟󠜆𑂟󏳯􏅰񯃩􄀏򀤃𕁿𐧮𔃏򟛼𔀀􀗶󹽀𿫼𝂰󰠎􋃯񿜍􌽀󰧪𕁎𐗢󶂰󁈉􃁞𐣦𕾭󰀅󲁎𠰋𰽁񰔢􎀰򒗺𨁠􏃮􉄟񽿳𒃏򯸰𣻡򟬌􂅐🟾󯀰𞋲𬃞􏇾􉁠􎏪􏁞𿋾􇶀񐄍􂁿򁤉𒽐񐟼􄂀򿘆􃽿􁜄𕃯񀘃𛼠񾬍􎽰񠟿𜷀񿼄􍸱𰤌􋂏󿤂􅃯񡓺𕿐򠟽𗹰񏐖􊂿􀣐𓇰􀃿𒽀𯈉􌀰񀧼𓅐򠈄𓁟򐰅𕽐𐐌􍾯󰨀􄃿𿤀􍃐򟘀􈽿󰄆􌂰𰓻􆀀𿟫𑿑񀓽􎀠񡈋􈂞񰏺𜿱🿮􌁾󿸊𐿲𿯰􉂟󰗹􁄐񏨂􀿮󐏲𚀎󯀏𜀡𰯿􇾯󽼁𐁯񿨇𚿀򍄅􍿏󯳭𓁯󞜂􆂠󀛽𖽡񰌁􈁐𿻹𖄿񢠆𦾏򎷸𚁏򡘁𐂏򀟚􉿀󟠂𛁿􏐂󻁿񮼏𙅀񠨇􌆁𰠀􏀰󏼍𓅁🟣􆾯򐔗􉾀񰟴𒷿󱀄𗅠𯗺𝁰񰴕󾻀񯋸𠽯򯤔󾂯󾐍􎽠񞤝𛶿򰫞𙄐􀔟𒾮󱌉􍁒𿜌𚾀𑇺𑺑񠈓𡿡񏐓𤿰񾰎𐾯񟳷𕀏󠋷󼿯񰨄􉃀񰨁􌄾𿨆󳂿򑐄𒿟󠈋𛂿󿔎𒿿򯤊𥾽􁟽􄂐񐌊􄾮񀔂𒿐􁬍𫽰󏯲􌽰􀏯𞁰󀘅𗀮🧱𖃐񐃴𖁠򰧿𥁰󟇽🆞󟫶𛿐򟟲􋅿𿋹𙄐򡘐􏂯򀨑􁾠񰧸𕄠򟋿𚀀򀷭𐾀􎰉􀃿󏘑􉻀񎗫􅽰񐤇􂅟󿨁𕻰򡇱𑽀𯷻𢶯񞧬􋽰񏯬𞺐񿸀𓀀򟤈𝼯򐓶𖂮񟫽𗁱񏓲􈄀󯬠𑿑󀸈𗁏񠸍􊼰񀬐𙀟𠇼􋁾񰜎􏁰򐫶𙄡𰏨􂀎􎷥󺀏򰇪􃁯󐳼􇁯򐏰􍾯􏓶􊀐𠘀𒾟񟠂𕁮󀟽𢁑񏤐􌁏򝴂𕾿󡀃􊼍󰈀􁀎󯋬􆄐𐔉󵿠򏔇𙁡🈊𓼱𿔅󬺐󯗷􉾿𐟯󼼭𞸁󼸟񟿫𢻯񟋭𛃰򯤎􋄞񠋺􍿍􍘄􍼁񎯫󿻯񐄍𓁠򿧹􁁰🜂𛿐򯸛𙿰񐰏􆃑񐐙𐀯󟬁𜽁𮫿𝄐񯨃􊽠𑃪􍷠򀨕🽐򀋻𒿐񏣸𞿐𰫤𣁟􀘙𙈿𠄐𞾐𾟵􇿏󏐅𔾎򐫿𙀀򯤔𒾯񿓻𓻿𾳬󵾁󏿑𨇐񾀍𪶒񞧺􊹑𠄂𿾱񝌀󫀡򀰆𞃭𠌂𰴟򠈦􃾀󠣮𓿐󯘄󧾿󍋲𥾳𒫵𛽠񀫏􎂯󭷸𩽠򯈜􄀯󐛩𞄰󿬠𓼁򍳓􏳿񒤂󸁯񎤊𘹟󀋾𞁀򞧹𙃡𠤁􇂀󟐉𑄯󯌉􇃠􏀃𣂎󽄅􆀎󿬇􁅐򟟬𑻡򐃿􇽰񟬀𝀠򞘋𕽏󯤀𫽠𝤂􇂰󠀅𗻰򰣫􍂠򀯹𔼰𑟵𒄝򐫷𑀭򯸌􏽟󟫦􆁏🷸𔽰򯷫𓾾􏯴𐁯򰜅𖀰񰣥𥾁򏼆􄾿񰌐𛀎􀼐𗾰󑇽𐼐򿇺𢽐󟻩􏄟񰿙𒁠򱌀𣀀􀀁𣼱򟻵𐿏󰸗􍁱򭻼𕄿😙𕁀򾌂􂾑𐛵𔂿򰇷𔻟򟜐𯁀񑻾𒽿񠌃󶀟󏤊𓀏𐳼󻿑򟛞𥅯򰰒𤀮򐿿􍹏򿰂󹂀򟠏󢃿󁐇􋿟󯷺􂿠񀓰􄾐񮯹􋄠򰫼𓂐󰋢􃾟󏠀􆾑򯻾􊂀󀷺􊼐񏬃𔅟󞻾𒁱𠛺󹶏񯣻𨿑𐓸󿃐򯯮𙀀񠤞𑺠󠻶􇸟񏯵􄅏񱸁񁁏񰸃𻀯𿌌𙃯񐠀𒸮򐇱󬃐򿨄􂽿󏤈󪾯󠛱􏽯򀏳𨃀󏄌􌾡񐔃𝾰򁫻𞿐񟰟󰀑򠣾𬁐򱗶􆀎𾏸𝁮򟌞􌂰𐴀𚿿􀓮𛁎򟴑􀻡񏳳𴼠񯗱􇁠󢄍𒂿􏏮𠾞򰬏𝽿𡐐𩆮󎛩𚿱񏌛􊂟󠬙󰸿񰫻𝿯񿋺􀵠􁔅𤃎󾯵󸁝󒐯󿉰󮟲𚈑񱨁􂼐񿐂𜅞󿳵󷆯򯀓𢁰񠗧󲵑򿠍𐃒񯻘􏀟򯟰𐽠􀐎􉼟򀋶􍾀􁐅𑾐񰟿𓻿󿨀􆂀򏤁􍁾󀌞􂿁󏇷𞀀𐌅𪅾󐫫󻀯򟻰𦾎򎧵𑀢򏴎𜶏򠟾􍂏󠟳􇂐𑋙🁑𠀌𐁐񠀊󧃡󏳱𗼑򿻘􎁰񽿯𡿀𞟾𙂿򏣦󵀠𰓻𚄿𐧺󬁮􀤀𒸏򿛸󺀰񀨁𧇏򑈆𜀰󐿯𥅀򯘉𕅮􁃸􊂰򟸀􍷏𯳱􆂁𱈃𲀰􏟮𐹐񯤃𖼐򀤀𩾿𿓾􊿐񞿲𔼾󏠀𛃯􏯹𵅠󭻿􍽑𰈏󴄰🏾𐸯󰜋𡃾򞨃𜄰򯇏𷂠򰴆􍺯󰯤󶽞󏜇􃺾򐌊􏈁󟄢󟂀🐃󴃱𱓲􏾮󀸞𮿀𭼏󿼁򟿒󾉿󑻼𒾀񰗿𐂐񮄂𢀡󽏢󤃠񠠃􇿰򿜄󺂟󯣑󩃮񭋲􀽡񮜌𑿿􀟘𣉀򐰕􇃡򑓯󤇏󱘯􈼐󭨊𗁟񠠗𑆽󿨈𙷀􀗬𠋀󰸃𿿀򯫿𑀁󰟺􏀯򱌉𔽏򑛩􈁐򰜊𕿿򿈊𓿐𯔈𓅀񰇹𘀠𐃴􍁿󞈅􍀀񝄅󺿯󿛲𝳿𡬍𗇰򏷰𤅰󑜃􋃎󠧾𞼀򟔄𜃿񟘂𒃏񟫾𑅐񀌄𙹏򯸑􎼾򿫱𡂝󿳱𢃠񞄐𚿀󰔆𞿐🴈𐿀􏨆𐼿񎐈𝽏🜆𛅿󰠈𤀢󀗹𓆀󯏫𣄯񟫻𚅲𐤕􀾿󎫬𓆟򟗫󻁿񀐁󾅓𮤇􂿏󠏶􇺀񯋿𥼰񎏽𠀰򟧾󵼠󟟻𒅀񎨉􎀯󽣳􊁐󀟸􊃎󮼅􏁿񡛲􏼯񿿽􎾯񏰐𒾏򿧺𖀟󏫽􎂟񠗻􇿀𰬄𗀀􀼂𪺾򰸗􉿰񏏽𠿑񯨃🀟𐈇􎁐񿛜𗽐􏻢􈾯򰘆􈈯򟼉𛾿𐼋𑿟򾰅𕽾󿴖𖁐𐯱􊁐𐐕𚸠󰗱󿿎􏫕􈄀񰷶𘼐𠻽􈆀򏬓𘂟󏄖􉺿򠫰􏀯󐫭󻽯󐈀𕁠𠛺􎂀󿨅􎀐򏟾􈺟󠋯𓽿􏛻󰁀򟜃􏽰񏰉𞁮􏻽􍾿򏜆𒾾󿟼𜾯󰀅􉿐򀔆󺿯𱀊􈁯򏰌􉁀󰜂𕁯񐀌󪂝󐈂🅟󐰅𡼯󠧿𒁰򠰇𗀱񏯽𒹐񀌃􍺐󯗸𑼏񀜌𗄠񀀄𤽐򀓼􎾰񀸀𐂀𯓲􅄀񿓻𒿰󯈃􍆠񏐀􂷮􏨃􎂿򏜈𣾐򐨏𡾿񞘂𗼏򮔇􃾐󀋜𗃎󀓰𝀯򿓻􃽯򿨒􌀯񏼚𖂭򿌛𙾰􀏩􅅀򀣶𚿟🋨􁹰󑃲􅻎𠃯𞁀񎠁􌿿򞼅􀾐󟴏𫂾򑠪𠂐񐘜𴅒𯷰󡶝󠜄𐆎񐴈󼂱򀓺􊁟󿔋𛄿𐃼󯁀񏐙𢀾󾫰󥼀𝰃􌁠񏿨𗿿󯌌𐂁񰇵𕿯𿀀􇄰𑛱􌽿􏌆󴁠񏨗􏼏򁃹􍿎򠣹𗃯򎠎𡶏𾧪𫾟󀀍􃿠񁬇󿅍򰨀􍿎󡋺𕼠򡧻𚾏𠓰󱿟񟐎􍾀򟸖􈻟󯷳󻆾󮀨𩽀򐯲𤹀𑀅𓁟񐃤󼃐󰜁𔷐󑌇􍀀򟌕𕶏󏓫􍽝򑀑𥽰񮬔𡈯񐸂𙁐𯛪󼶁񀃬􉿏񱏴𐂿󠻹𗅰󠔅𐺿񿳬𒿀򎼊󦿞򽟬􅁞󁏹𲾾󢴋􏁰󠄂𛿀󏷲𘾿􀧺𩁎𑠉𩻯񿀊󿂀񰰑󶆒񿳿𥽐򐠎𫽐򎓰𑽟󀈒𠃁򾧸𚄏񟬋𭽑𠬋󰿏󾯼𐹿𾷸􍿟󭴆𓇐񝬀𘼎𡯽𝃰򎸘𱃐񐻴􍃿󰻶𕼿󟤀𐿯󞠇𐃰򾤎􎂾􍇮𚺎򎗣𐄰🫿􉂀񱬃𒾟󯳸􍺠񲏱􍾱񏳸𠿯򀳰􏿐򀨂􅁾𠔕􉼝򠗿􄄟𝬚󹿠𡤒􋀽񑻡𒁯񠨐𗼱򮰁𓂿𡀆􅄎𪈎󶾟􍻼󳷭򠬉􊿰򰤅𣅎񡋿􍅎򱫻􎃿򠄕􎂱🛪􉂠񟿻󿼮򏷰󷼍򑇶𤁏򠣾󨾾󐯽􅾰񡸑𒃐󠏺󹆀񰣼🅏󐧵󶀍򯻾𒃾󐀂󺄎򠰃𬂿񏤜𚀯󰰁𔃐󀘈𔂿񏰎􀿟󯗥􏁟򠘏􃁂񠤖🁟񰰐𐼏𠄉􁁯򿿼􎾿󏓫𬂿󒄂􈄏򟐂􌀏򠌏󹈰󾫯𔀰𡀓𜁟򿬂𐀎󱛸􍀀𐀁𗅑񐏱􄼏򏟹􉾯򀠁􎿏򐔏󵾿𡳭𒀠󰌆􉸰朗􆺰򐇹􂿐񀏶􍾯񠓱􋽠󀤋𞽀񀘁󴿿򐠆󮿠𐧸𙁀󟰃􆀟񐳺𘁿򰛳􌀀񏣿􂀰𿗶𘾯񀣽􉁟򏰆𡽱񐔀𞀠𠌅𚃯򠋱􁂐𰋶󿁿򰇿𯁁󰓸􏾟󐘋𛀟󰌇􃁏򐠀𐾯􀏺𡂀񰔕𗼟򏸐𖁰򢯾󲂱𾳶𱽀󀼊􎃀򞷼󸿯󾇻𒁿􍰉𭿑񎨕𧿯􎗠𝿐󾛯􌷟󏐍􉃰򁜂󷻰񰈈􎆿򞻩𙀐񏬈􎄏򐷷𠀰񁄃􋇀򟈊􂁐󏬊𖿮񠀆𒀟񿷺🾠󏧵𙾯򀇽𖼟􀃺􉀁𐣺𐂮􏼁􏂯󟫸𓂀󐏸𚃏񿸍𗁁񐀇𑁐𯳾􉂎󰀉􏼞󯴘􉿐񏯼𕂟񟯷𙂯󟻺􍀰󯰐􈿠򱘇𕄀򟟼󟽟򏧻󶶐𽴤󺻭񎟦𩿐󏣬󠿞󎰟𗾰󮘁𕷍𐃠􍹼􀬩􎵰񟐌𿇏񭓼󹻁󍫭𓽞􁀈􆂯򎬌􏄑񠃻𨅭􀀌󟄍򽣼􃉿󞴆𵼟󱋱󤆠򟻨𔂐񀘆󽻠񿼌󶁏𐗿𥻐𯄒󾽮򰀉𘅯􍤇𕇾󯣵𚁮򡌇􏃱񑀉𠼐𐴝𗄮􀇪𒾝󰗞𓺐񠤍𕁿񯌘𞁿𰸗𗀑񑇦􌺐򮰔𪾟𐜇􋿏󀛴󶂀𿏳𓁯񿠇𚀀󐗺𚂞𐐅𑾿򐗻𞾯󯤅𪽑򀜈𚼀𐘈🁟􏬘𓁐񀈌􆁟󠈅􍀞󟷸𣼰񀌊𗃽󟀄𖁏󿓶􉄀󏧹𤀐🇬􌀏𱠛🽏󞷾𔾰򏠌󵀐𾃼􎺯󯯝𚃮򁨀􍸾񀋬󷈁𰔁󶉰𭀃𖴑򀯺􎄰񿌌𝹠񮸅􉈰񁋴􍆮򾯶􈋯󠛻𐆟򟨘𙼀񟸡􏊟󰀎𑆟𰷮𐀰򰏽􊼠󯿸𛀐򭿹􈿑𐣼𙂏񐔎𕾮󐃽𒂑򿠁𚼭𿷴𒃯🏓𝂰񿜂􏀠𐫣􍅾򡛻􉿟󏇴𚄀󠃺󴁐񠗰􍆰􀫼𜁎򱗶𐁏񠄀𓾐󟼎𚼟򰣻􊁯򮴆󼻏񀠁􀿰𐇽􍀀򀧻􊁿󱈄󷂐󿴄𓿯󡈁􈁟򀈆𙆀񯀆􊂟󠠈󰾯􏌏𔼾񰸄􏂯񯷷􏁐񿇺𔿏𡐅􍀟󎟺􌿏𿐂􇹎􎰅𞂀𯸗𒃐򿤃􍀏󟏗􍁰񎻸𚃀豕𓽀񐿰𙁏󟴊􋂯󰈈𒿠𐃵𛹿򿬁𖾐򯳹𛹐񯋧𧽟򀣭𓼏񀷼𔀀񿬀𜅿񁄂𘇑񏌃𓀐񐷶􎂟󿷢𒻠󀯺𜽯󠧰􇁠񀜈🾿񐤆𚄯𿄅􅀀򟠀𔃰𠈁𒁐󿗵󽾿􏴁􈀰򏴃𞿯󰷷􉁡𐓹𘂯򠳺􍂠𿿬𞁮󠷹􆾿󐌗𪀾򰌄􎼠򑃶􊀀򐌁𚀿񏤆𒿐􀜆􎾀򏏛𕻟󁃶𚺎󃀭𦁠񯠊𢶢󀗱􍃐񎇏􍿟󯨈󠻰𰴌𙺍🤪𑃠򀯐𤵯󱛲𕂠򡄥󼄰󞫮􃺰󑈃󿾍򞯹󯂏𾧪𗽏񰃴󤽟󰳻𛆐𐼗𦸯򞫮𳿯🗱𒻯󟿷𖹂􏨔􈅟󟄌􋾐򱈇𝸟󿈋􋽠񟧚􇂏󑀗𖄞񿨆𒸝򐫦󼀯𞄃􋄁򰿨󿽟򿸋􋺑􁋰􇀠򿟻𕂡񞛾𓂠󰄂𒾐򎘆𣿯򟸄𛽰󍨐􆿏󿼂􏿰𞼅􌽱𰈄􍾯􏤀𙼿􀄆𒾿񰤉󶺯񿷱􊄐򟟾󭀀򮔐󾀞󎻯🽏󟧺𝃰򠏶􄾠􍸉󰂽󰤏𒺏񏏹􎻿󑗻🃐񰳽𙂐񿯷𚂟񯰋􉾰򏗽􍄿򀃐􇿞󾴊𕁐񰬃𙀐򀛻𛀟􀰁𛴰񀏬􊄞󿓬𕸰򟣶𚼱򟷹􁿯򯘔􍾱򠳿𐿰𐏤𡁑񯌓󿁰򰔣􃀯𐗳𒿏򟫽𢂐󿷯󽂞􀜊𓿰񏜍𘂿󠔄􁼐󐄀􉁞󯬂􀀟󟴃𙽠񟬀􃁁𡄋𖁿󯷸󴁮񏠄󪂾񯃾𨃀􀷧𝁏󏰇𚾰򟻵𢁿򀳹􉂏󯯽􋂏𞗿𚾰򰘉𑂰񱜅􏻰򏜎􅄑𿌄􂃟󟀐􈿿𐈋􏀰񾿿󽼿󰧲𗄁𞻷􁀏򑠂􍵡𾸉𜼏񎜃𐿯񯳪𗿏󿤍􅼿󀏷𔂏󀈁𓁏򭗵􈵱򯳵𘃟𠛵𑄿񀿴𑃯񀀏󼿿􏰑𐾰򰤉􍃡🯲𞿢𯸌𓀏򠋞𒼰󏘇􂁠񿬀𑶟󿫭𦾽񐷹𨿁򏯫🁡񎴘󱿠򏜆􋻠񿈇󷀰򟟧𠆿𠟽𢂾󟿹𷁞󰷼􌁟󿤂𛀟񿗳𗼮􎟥􇁑𑏳􈿑񯴟𡸿񍻾𔺿򟼜󮿲񲋼𐸰򞌍𠾁𞓿𫹝򰟮𕼐􏰄􊀾񰿸𛽀󐛭𖅮񿸋􆄰𱛶󶿯򮷳󴻝𠇫􌄁𭣽􇾐񏔍𗈀󎇼𤼰򏫴𛺐򰐘𚀾􀏽𚁠񿔌𝀠𠐕𥾿񿟯𛃏󠠈􋼿󏳽𕻿󠼓􀿰񿷥𕁟󿯰𚻎󠛳𒼐񐗿𐂠𐿻𠃠򾃛𑃿󀿺􈾯󯜍󼾿􀛷􏃐🔎􂿟򟴄􁁑򠼋􃼠򿣪𐀟򑀀􆿡𡻴􅴐󏳳𬾠񎯪󯽯񠫵𭻀󎋱􎆠󐟧𦽠𰠗󦂑𿰖􎁐񿘍𓃿󰗡𒿰󰣲􏆎򀐒󹆰𭬗􍃐󐗲𓾰򎘂𙾯𐫭􇺟󟓽􎽯򿇾􂽿􏤄𐀎󰈃𘃰񀤃𒁿򏜃𕹯󟷷𔾀𠠂􋿏󎣰󿄯􎗵􍼀󿠎𚹿򀇺🄀𑴕𐾐񏔄􋀿𯌀􀀿󐘂𚄀󟻰𞄿󐻸𐽟󏤒𑂮񀐐𘁱󠔂􈂠𯻱𝿏񿳼􆽰񟿼􏃯𿯷𘂏󟯺􌂟𿣝𖀀򏌅􌀠󿷷􉂐񏜂𑂟񿻼𒽟񀜃𡁏󏷵􍃟𐀀􁁠򏜀􇀰󏯻𒿰񏿺𔁐󿷶􌁐񏤀􄁀񽟾𔽏򏔃𢾯󮼀𕽐󐌇𛁏򿧻𢼐񠰅􎁠𿼂󱾰񿠄𓽐𞬉󹀿󠐉𕻠򟛸𗂟򏤄𤅰򯰋𒁯񭘆𐅀񟧺􋽐򂄅􈀟񁀃􄁰񟧹𘽰𠻾𗀐򿐎𑁒􏸅󱊀𯔒󶾯𠟾𑀐񟛸𜃎󰐀􄀿򁏶𠁐󱄓𓀯󁓧𓄐񮛾􊿟󑓵𞹰𰛾􍇾󟷩𘽾󟃧􁷡󏟟󿿡𱄄􋾰󰷼𔁑𐐌𠽏򟼣󶾑󿟽𙁐𿻺􊂡𯐆􍿐񰐃𚾐𐠑􎁿򠤃𝿿󿬃𕁾򡃸𜀏󿼊󴁏򀛨󷿀𐃵􃽀񿯰􄿱񠗿𤂿󰋴󸽽𐔑􇿐򎈉𕿀𿣴􊀐񟨎𐾀🨉𧀯󑇼𐃯𿰌􆁀񏰅􂺟󮴌󼿯񠗾𡃠񟈉𕽰񏰃􊿰򍜉􍁟񿼌􅁰򐳿𣀂𰛶􆄱🏺𨾠򮻮🂀񰸆𑂀􏈃􇹯򏸇𝿐🸃􊺯򠳵𐄀󰓳􋽯򠬈􄀡󠳲𕾾𠛸𓀠򮫻𖼿򿷫󾃏𯘔𜂱𿜃􊃐􀬃𒁿򏈍􁿿󏯧􊼱񀻳􎼀󿿽􂽟񎨕􂂏񀏹𓆝򰟳𚼿񰰃􉀟򯓾𓁰𯰒􃻐􏛡􋽐񠨄􋄿󏻳􉄎󏫭󽾐󮤅􋀾񞜀𜃐􁴄󷂠𐠋𚀰񞯻󦼮򑯦𤃞󡋶󬁏򀔚𖆀󐠆􀁱􀈋󸆏񏜍􀀎􀄊𪼿󰛓􈿀񡫱􍀟򞣾􀀀󎌓𲺀򿓥𛈟􎼟󾈰򏈁􀽁𡟨𐀀𿯪󯽯󟰍𚼠񞫭𓹱񰠅󿆀𐤟󺀞񟼃𝂀􁃳𮄿󀜆󷹁񱈜𖀭󟃳􍂯񐀘𨸮󁷳𓽁𡄍𝄰񰛧刞󿴈𗃱󟟱󸀮񐜀􌿿󏯳𕂰򠬁􋄯񰰆􂿠񀌇􅼞󰏾􍄏󐀀􇁢񰇫𙂾򟻩𦿯𿸂𒾀񁔂𜿏򿀔𓿰𑰀𑾯󀇽𲽯񠈇𛿰𡷳𴂯󰣡𢁿򟐆󿂡򎣲𗿐񮸖𠿎򏗺􊾯􁈇􏃟񮜛𔻁񀟿𓅯🄀􀻟󾴈🁏򁯥􅅟󞐁𕽰񾻲𕄁𮸔𓸭򭔔𳾮󾜕𞾰񰯺󳻯🨀𖄰򏼐🹰񁈞𧾐򑃮𛽽򂧠𙿐򀏽􋻱𑀏𯃰񡠙󵼑򾸰󯿀򍜆􏾍򏳾𙄠񿛿󰊎񁣮􆻱𡣱󰿀񯯩𗷟􍀖𰺠𲈙󶺟𰫳𸆏􎸜𒃾󰣲𥿁𐘏𹿮񿋾􊽯򰏳􏁯򡟢󮈠󞃑􄁏񿣺𑂟񰧶𝁠𿷽􍁠򏳳𕀠󠷻􄂀񁘁𓂰󐜈󹃰񿬏􋂐分𣀰𱃴𐿏󯣸𘾰󏬅􉼐򀏴􃿐􀫸􁼰𯷵𖀠򐃾􌽿򿰂𒂏򏐃􃿠񿓿𕀀򐏝𓼀񀬋􋾏񰇮𜼯󯃸𐿯󁔋􈺀񿯴𚽰🌏𖀿󟧷􄿿񮫽𕹐󏯨𕄰򐼋𐀟򯯶𔾑𯄑𝺐𿗮􋂀񀃱󽿠􏨏𗽠𿈆𒃿󠀁𝃎􎿴󠂟󯰑󵽿򠣐􇻯𰘀𐁠񱄊􌀝󯨐𣀏񮛾𕼰񰌐􂽭򮗸𰿏񡣼􍀯󞿱􋅟􁧷󸄀񠤡󰿯󞏹𢾯񟧹􂁁򿫾𩂯󿣼𳳿򠈔􅂏񀴆􂿲󿬆􃀞󀟰𒄠񰫡􎾱񝌇𐀠򐧸𒂟󰼀𐾀򎼂󿼐򿀏􎁿򟀒􊼾󡌂𬁐񮼑𠂯򱜜􊂯򠏵𓀟🇹𝻟󿜀𧺠刅􃿱򐌘􎺀𐿷􂁠񟰆𓅀񀛶𔃟𰗝󺁑𯴏𦂑𿄁𖁿􀠣􅸯􏘁𙀰񟓿𑿾񀓲𠀱񰈂𪷐򐋽𠿿񟳫𑿞򰤔𡼠􏛭􍂡𯓭􈿀🿬𓁍򁛴𤹰򀳾𞄠򁃭󢁀񿤆󻂾󟋿𤽁􏄊􃀠🬌􆂞󰣯𐽿󿠅􄂿󀔁𕾱𯀈𑀠𰏴🼯󀈎𜂐󰰄􎅁𐴄󲾮󞸓􁾀𾻩𛿿𯔅𒁿󿸅􌾿𾄐􆀎󞠊𑽏󿯰𓾠򿓻𚀿󀿴🂠􀓺𛺯򯣦𖅐񀟻􀊠򿠁𕀠񑔑󴺟􏳢𐾰񰀙􋹯񠀋𚻑𱌊𣁏󿰏𓹟򠗕􂺝򿛤󽿾򏳬󱾏񮔐􇺏񟃿𒶯𞤌􉂁񿐏𛿐񠜍􆂏𐀅𘹿󱃶􄄰񟜏󵼐񭸀􋿯򿴉􎾱񍏬􆁿𿼈𠀽󟘅󻂀􀀒𘂾򐧡𮿟󠻪󲂯𰗵𘃑򰤄𓀿򠤋􈀐𑠉𢁡񰀋𐽑񯸋𓺰𯻿𝼟񀜂𚂿󠠌󿃀򎟽󿸰򏳹𒷿񿌃𑀰񠨎􍽿󠌇𔾐򿨀🂿󠸎𡽰񐇶𜿐񮜈𛃰򐨃𒻐🤇𒹠񏻺𒾿򰓻𙽏񿇹𖅐򀳾󺸯󭻶󺃮󐗭𙿐򏧯𖄠𯸀􄾐񏬔􌂎񰜅𝃎󽈏􏿠󯳿𠿀󐫹􏂯𰤆𖀒🫼􊺝𐷥𢻮𿘝􎀁򿳛􈃮󏯺𕁭􀧾𢽾𐨇𱇠򐗵󻻐𿻴􍽞󠐉󶀠𯟺􊀠𡋾𞂟󠌏𓀀񰀤􆿿󏏹𕿀􁋛􆻟񠟱􃽠򀋺􁀐򯰔󵁰򀔂􂁯𾓭𘁐񀏺𗿐򿣹􉁟󠛽󸾁񑄅􍻠񁨎􇂱𡐉󽀏򏬆𐼰򝠌󰽐󀧲𑃀󀿦𜹑𯼋􋾀񠤀󹿠򀈎􋃏􀠐􏿀🔔􁾀񠠌󺂰𰘇􅁐񰬋𖂿🣶􏁀󀔅􌁑𠔆𦿠򐨁􋃐𐰕􅾏󀓿𞾿󏤉𑽏󐣼𐀯򿗻𠸿󿘃𞀞򠈏𝿠򀄔􎿠󏴆􉅐𯗵𞀀򠘃􃿯󿄅􆸞񀤁􁿰񠃲𚺱񠜊􌂀𿯾󳹰𐛛􎁎򿄆󼂎򏋲𞀾򯯹󹀿􎠄𭹀񐐆𗁟󑧯􎹎𐋪􅿎􀄄󥾟𞷸􉹟󠃻󼽡𱇭𗽭󱯽󶻠񠀊􊵠𠨐􇾿񰷭􅂿𑣸𒿰𠯷𒺀񱏦𕀯򐀂􏾏򮀌􍼐󐃵𓉏񮓸󯅱񐇼𔉠򰜔􂽰񐯩𞿐񀘃󳴑𡌅𔂟􏯧􃾏򿰒􌼿񿈈𘁮󿛺􌄟񯳽󠾐񡿼𙶱𰜗𴿠󠄄𨀡򠈂􅷍񁔢𲃿󿬉𐹍􏤓􋾠񀬔𚆡𐫵𣴮󟋟𓽒𑀄𝸑򐔅𓾾򰬊𓁐󲟫𿾠򱔄𸺢񎼌𝁠󏻏𘾒򏀓􇃀򿛿𥂰򟔅𔋏񑻵񁄾􁼟𐽱󎷨󢾯򰬒𥴟򟧰􊃮򠏽󨁁𰬆𛄿􀻹􂾐򀔕𞽐󀟾󩿐񏘌􉺟򰯾𑁿󎘀󮻡񮷲􇿯󀴕𚂐􏯽𞃯񟓲􅃮􍯞􉽀𰗺􈼠񿀃󭾱𐧾𐿏񐳹􊻏󿫹𗁐񟣯􆼠󠈝󿵟𿨃􁀁𰈏𤂰򡳞𜿑𰤠𓿰񠐌􄂾󾰀􊻯򱫻𘽠𰗨🀮󰄧􀄑𱗼􈀿󞫽󹀎󿟷𓿿󯯾𠀰񰧮􃂑񮧲󭌀񎠄𖇀񰼃􄻏񐌛𸆱𞨆󩅠񏻽𬄠񰳫𥾠󎛧𡽟󮋭󾁁򿃪󵿀񰿹󵆐󿻣𥹠񏋿􅾰񀸎𢀐􁌈𣀰󑈆𝽠󰬙􄼠񰜑􍾯򿴃􍃁𰰍􉃱𡌀𒿾𐃼󿂏􁀂􊽀񟜉􍂏񟤄􉁰񾸓􌃿򏬃𠹀𱧽𙇟񏬂𡂯򏃺􁁾󟜈𪿁𝷾𐁱񯷽𜺰󯷽𝿿񠤃􋀏󀈌􇼀🧨𚁿󰐆𐀟񟯲􄾾􀬃􇀠񀷻􎄰񿤍𜁐񞤈𚀯𿼝𤾎򰔃𒂏񿷒𖂟󏠊𖁀񰇺􍿏򰌜𙃀𰏵􎽱򀧬𞁝󠠈󿽯󰇻􍂰󏬋􎂏񰻯𔾑𞫺𣿟󑐁􎿀󟋼𜀰񀨄𝿐󏸇􏁯񿧺􍻀򱃸𝽟񐔉𬅱𰤊𝀰󾯵𝂀򀟿𞺏򐷻􇼿񰨇𓾀󎰇􃿰񱬔󦿟򎿭􄺏󑋳􉼟󟏼𢃰񐣻𐿮񯧵􈾀􏻡􅽀򰷺𛀠𐛿􄾑򀯵𗁠𐌂𕻿򯏴𑾀򱀋􏂐򟷼􇷏񀜂􊼿𱏳𡁠𿔙􏾿򀜆🄡񯬍􌹰񏋘􍹯󰛙𘁞􀳴𖂀񰋽𐀏򿋭􎿠򰌏𒽡򰣽􊂞􏧼󹀯𞸊􁻰򀇤𓽐📵𔁐𞔎𞽀🿬𜀎񯜂󮿎󿤈􊀿􏜋􄼿򠈎𠿠𿘍􅂀񿘂𣼟񰋶󳾁񱈇󽀀󯠂󺻟󿓲􄽰󮬈𔾀󯋿𗀐񱔌𚿀🤊𨀱񡔄𒀀󰻭𓁰𐏻𜽯򯨇􈄠󏼁􅽰񿬊𝂠󏗯󿂟񱐆􈽀򐟷􎿀򡤅􆽟򡸈􇁟󯴁󻂯򍠊􍿿󠜁􃀑𐼉􌂀񐐌𜀀󯋾𐾐򐛸𮀰񀠎󳴯򍷻􏃠𠜗􌾏󟄚𔀰󯯹􇷎񟀘𫸃🀒􃄠񱐀􈾢򿴕𝅘𝅥𝅮򐯷􋀰󱜖𑂱󡧰􊵐򍯺􊹞🻾􀁱󐰃󻅟񐤏𛂂񀄆􃾐򏻸􆁞󯫺􀀰󾠇𕼟󿨎􃁰𱐀􈁟󟏸􏿑񏼅􋃿󱃽􎾮󑄎󡄠򏠏𘽿񟟻𒾯򁀀󾿎􎜃􊼯񏿽𞀟򡇹􀁐𱋻󩁎򰐃􌃡񡧭􃾟󿫽𓾀򀜗𞄿󡜄􌽯򰬓𐿾󰟷􄅀򞐋􄀏𰿾􏾀򏻺𗀀񠜕󶁿􏐐􈼏󀸃𕂯򿼂𕶟񏔊𙻟򟬆𒿐󯗯𒾿󐟭𘷰񀀍𐂠􀓭􅀠񀷿𗿀򰈋𕄰󀀓𛄰򐄆􋀐򿳸󤁯񮧽􄃰󮳞􎻞󯓼􉽰󰧸󶽁􀰍񀿰򯄈􂁀󞿧􁹡󞿹􌾰񟗥𖹞󐫽􋅑𰄃𜃲𯋵𚿿𿿻􆽯󣄆󸺁𰏹􎁟򰣣󻿿🴎􄂑𠣮𣄀𐨍𛼏𰏻𒀠񀠃𖿐򁐇􋁏񰏿𢂿񀐃􇸰𐀄𐾟󯰌𛾿󀜉𜽰񟛸𞷐𑗷𚃐񏏸🅀񀀘􄅟򾧾𝀿򞔐􎹰􏳿𢁠񰤍􊻰񐏸𗾏򰜙𔂠󠐎󾿎򟰊󿃯􀸒𧃱𮰋󺽠񠳻􂃏򰏱󽀏񠃾𓃠򯜄𔂠󟨂􈄡򏻲𓁿𑐊𝃣𯬅𫾰򿃪󴿾󠣷𜇟􀤎𪁏󢄈𒹠𠘁􀄁򿻲󺀯򯤈􄀯𮐇󹀀");
static const Tensor<96,64> layer2(U"󳺳󃷌񧾣󧙈𡯃򗖂񍹙񺬼򍩰򳺬󝂣󦈱𝏑􅔲󍻵󿰽񪸋󓷺񽖋󨵼󣏖𐓜񍏤󴆽𲪼󫳄􊪃󭖀򜏆񾳥񍴘񵐽𴘜򳴨􂞓󮜘񌏚󗲩񍹟񛼼𫓡𻵚񋭛󭾆󘏝򲎿񌰁򸆼񢶴򳵜􃫃󯓢򙯓𙳻񌿏󈢽򑠀􃺭󰭫󩎷򮏙󸮵񍾝񙔽󰁰󫶷񮎃󞱻򬯘񾭼󌎚񃶽񱌫򓲘󴧛󩐥񄏑𪘿󍳦𡌽𕬣󻵢񎿣󞾕񊏓񦑙󍥁𥀽򶨲񛵳𘥃󡇋񅏒􇄄񎜐𖨽󁏢󋶗񭎻󾉕򯏉󼛚󌼣񬬻󽽰򃱺񫅣󘹡󥎰򆕥񌷹񒄼񥧞󃯌񝔓󜲧񟎽𰴘񌜳󡈼󔤡󓯣񛿣󌠘􏎽󋀭񋶕󀐼򭼮򓮎񙎳󜺱򦎹􌌀񌷓𠄼򾌂󃬔򊦳󆫈񊎷􃀜񋫕򒴻𞚵󳳐󏶣󃘺𝏆𣠟񌸫󠸼򋘀𣳰𩌓󎵀󄎹𐲏񋟄򮴻𦦥𣮙񹢣󁷋𹏌󎀞񌻶𳐼􎹜񣭦𧭳󇏹𘏈󉤄񌙿񝐻񞼌񓯄𹂣󑝷􉎿򋬜񋡢򱐼𝨢󓲈󋸣󇘠򥎹𜻗񋻈󐰼󧻭񳯇񏹳󂏵󫎻񓴋񌽑񟬻򥭤􃰴񪲓󏤣񵏀𿯼𘾀򱛹𗽠𝘍𗁿󠈀𮿿򭐇􌿰񠯽􎿏􏨟𙼑𞴓􃀀򯔀𢽱𐌌𩾠򐏼󿻏󿘏𡾯󀿳􏹯򟜐𐿿򟃱𗿰𡴋𘽠򿣵𒾀𾫥􋴏󯐄􆂰񾄃󮄎񐃺𓁑🷶𐀰𠓹󦾿󏘑󷾱𾫭󶺯񠔀𕾰𰻻􋽏􁇽𙽟󐄑𙽀𞤂􈼟𠰞𝿿񐛺𐁽󯰁􅁀󰛴􇀐𯴇􉿯󐗮􈁀򱣻𔁏󟯸􋿰򿻪󸾁񠔀􂾠񐗾𦽮򀓳􅀳𠃶𩁏򐐋𖾯򯣴􁃂󱨟􍌏󿠏𦄟𐟵󪂏򱣢􂻝󝌂𰽏𞗩𔸠𠌂􈺿񠐥􇃟󐷮𳅿󮌇🁜􍄄𧄑񡠑􁺡򂔘𣇓𮜟𫷟򑟬𰁏񞌚𜆁򰋺𼅡񝇣𬵾𰋪􋃑𒴌󱿮󾰆𯿯𯗪󧅀󞰃𕃿񢫪󱂡𠔗𭀏󑐞􌂝𠳸𖷿񞷽𥿑񠗳􂻡𠘇𶁱򾔏𡅐󯗸􎻯􀏸𓄭򰔆󿴠󯗒􏈐󀷻𘇮򱜐𯂏𰇶󸴐𰈃𕀿􀘙􈾰񏘍𘿎󀄧􈽡󎧴󠄑𯰎𚂰𮿺𤃰𑄒𛼡񟷳𐼿򿬙𛂀񯔃𡺿󏘜󣽯𠷫𑀡򰤌󪅾񀴒􎁏񟤇𐸯󱇸𖾰󐏽𧽏🌇􋽏󯣡􋅎󮧵󶄀𑐈𫸐󟗺􎷱򿿘󨸡񾃜𖳰󎸇𦾐񯨐𜀍򠜉􁷼􀗴𖽾񀧸𔹿󎔀􁹾󐿸𡹿񁇽𐿰򯤂􋀰󯬋🿽񟫱𔽿񯨋􀿾񾗽𙀐🠄󸁀򐸖𛁠򠄃🿟󿳵𞿞񟸆􉿰񿇳􅼯򿘂𘁎󿜌𥁠񯈂􃺯񁄋󻿠򰗿􈿠񠏻𗇯􏗸𢂿󿐀𘂯򝰕𙂏􀜁𔾡񰗽𔷯󟼃𫾀񰣻􈼿􀏿𙾏󰜀􉀟𿿻𗺰򍏩󭄐򎧸𨾾򟠒𳃏𐀆󠾁𯸇󶿯􏼉󵷿󟬍𢂯𬿳􎂀򞿹􂃐􀏸🄏򿓛􅾢󱀎𕸏򠈒󻃾󏃜𓹯򯸄𙂮򮧻𣿾򢫬󪾠􂈗􊻢𠔉󰄾𰀱󫹿񏓩󹅀񢗱󼂝򁰈𧿠󿷬𚀰򏯪􌽮󠀍𫻿񏠟󰀁𐔄󵽍񡷹𙽟񀄆􏂐񡨂􃁟󰤉󽄠򀰃𣂠񽿐󶶯󽬃𔴎񿇑􎴀🨀𙂀󿼓􎻐󏠀􋿀􏬏􋇯󀣓􄻀񽷿𠿏󰧻𑄰󯸆􄁐񰐂🅏󿀑􋁞𐴆𛾁𰘇􋁀򠟲􍾮񿈈􊻰򿗏􇾟𭛺𡿐򠀈𞾰򾜃󪅑񏰆𒿠򎟬􇿿󯫸𚿠񐐕𖀱􀼎𝃏󠠌󫺰󱋲𖽏񠄉􈿏򿌒􊃐􎻹􎿱󑌁󽾯񰌑􍽭򰣶􆵐񐣸𚿯򡨁𣾍𠋺𒾯󀨉𒀁񐔋󸾿󀤓􍺰󿯿􋀁𿸀𞾀񞟳􍀏򿯯𑻏󿷘􍀠񀼉􍷿𠓨𥀏􀔋𔀎񰔛𓽎􏯑󣻠𰳶𓅐񿳦􉁠󠫽􃽏򯰃𛿰񠟽𗁟򁫬􏂾𐨈󭁰𿜋󭂁򠻱𑂮򍬓𚾠𠄂􋅏󡋹𓂀󐳼󻁏󰤑􁾿𑋨􇺑򱀋􁹎񀏵􉷐񁈦􇃿󏫻𗸱𠀇𠼍􍣥􌊟󡟠𖺢𲃐𽺰񰰛𜄂񝸍𚊱𝣲􎼰􂻒󺻍𾧑󭁰񱴥󫀰񮓹􏾰񏐋𥅐񟄆󼄀􎳦𐾀򏇶𗽀񑇜𠺯𐗜𗿀񰇬𜇰򁜍􋂰򀏸􈁿𯏰󱆟🫥􉺠񰟻󿻯򯧬􍁰򐨆󳂯򏣴𑂭󟃴󬿐󰌅􃾀񱃗󾾯󠐉𒁡𐿰􃀞𮳷𚂀򱋺𝽀򏷐𩁀𰴍􏽰򟤅􁽏񐃹󿼿򠼒𐾟󯧷𒺞󾻵𚾀񏳮􏅑񟃜𡀏󯨇􈁠񠰔𓷑𰸆􎽰𠃾􉃟󯀎󸾾𰫟􎅮𞋰󿼏񐓳􏵟󠨇𘷐񞣺𙁯𽧧𚁐𐘈󵀾񏣚􍾾𐟵󰽠񿳓𕺠򏨍󹆡𾼐𦾯󮔌𗁯񀛽𙃿􏴊𡃰򰛼􅽟󟨎􆅟񰷕􃀱񀤅𘿐𐀟𛄍󎤇𢁀񏐆𫾀🇻􆁾򏬁𞃯񁌅𝼐򿰇𓀯󯓼𘄰󀬐􎁱򰋽󰆯􁈃􅁰􀇩𩸞󁇲𣿯򑔍𒵑󠷵􌀡󰋥􇃱񰜂󵵿򾏭󷄏񁠄􆆀󀠟𔂎󎰗𭃒򟠍􍾰򏗏𝾏򰋒􆾠𑘅󹾠򿗥𑾐󏿷􎽀𯟻𖀏񏸃􃻑􏏳󥴽𡘃􍽰򰇽󭂰񀔧􉽭󰼔􄃡𠀈􌂠񯳾􍂐򾴁𐾀󿧴𐁿񿜂𔿾򟓭󧀰񏤂􏂡󟗧🾐󯯦󼹾􀓮𐻿󏼂􎃠󁸉􄽠𠈈𝂁𐣸􌶏𠳽𽹍񾀒󾆽񿿮𛻞󱀀􄳰𭻵𙂍򡏛􅹾󰃶𐸰򟀁􋉠񎯲𾃁𯫒􏾀󏯾󼷽𿷣𶼁񎧳􊅱򾘋􅁠񟘅􈁿򏈃󠃏񽰌𳿀񠯽􅷿򟷼󺈏󀘕𑴁򱃹𤀀񰜆𗅰󏏧󬻟񟟒󹹏񍬒󿾭𜼐𡽐󰗷𦸐𠌆􉂎񰬂𐼐󐓮󡃐񿇹􉽎󽟤􆻏󀇾𚀰𑓸𕿮󰃸􄴀𐘌𛺟􀬆𣺠򏸀𕃐򐇲􊳰󑛰刀򱐂𖀬􀈊𛵾񿷺󮄐񟜉􋾰򑰄𻃿򀈋𖽽󰠕𚁰𠔍󫵍􍴘𘿍񍓧𔸰󝀆󽺰򰳬𒀮򽯩𕴐򁟭􆀀񯤁􉻀𐃵􇁐񐔀𑽏򡛰𑿁򀘄􆃟󰀌􁂀񏯸𜃀󾷶􈃰񡃰𚿰󿼍𕁽𯛳􂁮񏤋󺁰𽻮󽻿𿟲􏾏𡐌􌾮󠘁𚽎􀴅𛽏񮛲󱽿񿯩𙀁󎔆𖾱򑗵󺿠􀜇􍄠򀋼􊽰񿣾𐽐񀤃𞃟򯫽􎽐󐏥𖀾򟳺𐂠𰇹􎀐񠏲𚁠񐓰𘿐񿤉􉁿󏠀𙼟򿔉􊂟󠣸􋀁񀠄𜾐򯷾󹀰򭼎􎽐򐨄􈿐󝓦􂹏򐗾􎾰󀈀𛿏󟄍𝂐𰴆𓀀𐘈􄸠򿧼􌅠󱐃𞿰󯳽𗼯񎣼􎁐򠫶􌀍񠌁𘻏򑈌𓿭򰏜􇿯󑋓𠻟𾄏􋼮󠸎󿀎󑰍􀽿򑓭󣼯񿔊𛀀🯺𙁱񟠀𪁐򞴁󶿰򾜌𑁟򡀓𦹰򡈆𒄠󭗥󾾏󐈃𓾿򿜂􊽠񀨍􋼯󠬍𘅟󱤒󰸮󣀔􌻝򾏴󰁎񏸇􉾰𠤐𒾿𮸊󦂰𿯽𓽯񠘊􎴯󭴜𗾿󠧺􍷀𱋹𖅏􀀎􍁰񏼂􄂀􎘇𜃮􁃯𒾯󯨏􍂠򀤉􉷠򰟱𢺍󠇦𘁮󏸚􅁁􀏡󽀐򁸦𤆐󏳩􃸢񎰏􂄽𞰘𤅀񀈓󰼝򟸜𢋿󑏹𭊁󑼏񁄾󮛺𤂐񯔅𑼠񮛻􌴟󐟻󶽰󝗗􂺁𠔂𠻰𮗡𗾰򁋭𙁯󏳿𙀀𠯿𖇐𠣺𥺏󐼇􏾟򐨌𒿰򿛿𑾐𐇞􄁏󀐆󴁠󀌆𐃍򿟩𠾿􀿾􌾟򟠂󻺭󠤐􍾿򰤊𖀏􏳿󥾏򏫫𢂰򠠄􍁐򠻿􆂐񎯴󿽟񮬆􍷯𾟹󺽯􀸈􄁐󐫙𞾏󀋴􀁽󿗻󳃱󀛼󻾿󠼙𠀐𐬕􅁏󯓚𐼎򐘔𓀟󰠏𜂐񯬈􄁞󏳻𥼠𱋼􋀏􀇶𠼾񑈕􈼀􀫻𒺱𐬄󻂰𰈅𗻏񀯾􆿽򭈈𘿟񐃺􊃯󠳺󻿯󯤁􆀏󟷽􎆯񐛼􎽝򠧽􊁀񰛿𛻡𡏻🿟򀧽􁀏𰈝􀁀𰗯𐿀񀌋𗂁񰔂𞼠󠋴􋿏񯠉􄀯󎜁𫻐󰔍􉴝𮣲󭾱𐗽􋃰󾔂𚼯𿔁𖼾񾐒􅇟񁨆􎿀񱇲􋂱򟃷𦆯􀤈􌽡򰴕𑃀󾜊𔵭򠄎􄁞󎴊􌾽򐇳󠽰󿜌􀀠򰟩󮻿󏠄􎿎򌼈􍿀󰿾𐽯񎳺𔽯󿧹􈾰򐐞󹀀􏜋󺾿򏔃􇽿󰫻𛁯󠯹𔻰𐤀𗽠󐬀𓾀񠟝𤿏󏧾𖀿񏣷𑺀񀣹􌅀𰷹􋿯򿠘􊾯򐄄𔾐񠇰􈾀󐏸𔿐󮼀󼁯򐇵𖼐򡜀􃀀񟠃􊂯𮃯􅁰𰃶𑄿򐸁𡾠񐟼􋽀򐠀􈁮񏀄𘻐󞴑𗻿򟸊􋁟󁠌𖾾񟫿𕺀🴚󮀱򡗱󾁐🧚󢇍𰿹󱄯򠜇􂿑򞠀𥼐񐌄󹿠󟤑󱿝创󽇠󏼃􆼏󠗓􄸞􀤂𔻠𾰁􀁮󐿫󹹐򿯬􆂟𞫞𩻿􀋢𕴐񿯜𗂐󟸞􄃰򡏮􅄿򠣝𹅀󟨊𝾀򯳹􇽿񐀂󳾠򎛼𛁢񀄛􊼢𮗽􍀒𐯰𒂱󏇚󻄟򰓳𐾏󞓡󾵞񏨁𐻾󠼆􎻟󑠗󼃐񰴈󶼠񒀅􎂐򁔌􆿠򏤈𙁐𞋻🿏𠫿𝃐񠗽𞅁񠯣󤂠򐨉􌂿񏿹􁸀򀐆􈁁񀴆𕄯񟬀􋁑🌄𚿰񰸇􈾀򟴘𭀭򰓭𜂑񀸆𣂡𿈀􊾡򑋶󿀁򿟬𓂐񐌍􋺾񐳺𚸟󮟮􀁑𠰖𠁱󝀇􏀀򟤀􂾐򠰏􌁰𰸄􋾰𐏷𝸎󿇑𗀽󡤔𑁱𰄉󿺎򍠀􋄐🌁𘽾󰯶𕁾𝬈𗽿񞣭􀺝󁈂􈂏򰳪𢆠񿿺𓀰񯇮𮿠򎀙󨿮񠓹󮄑򰴏􋂀󎫟𪺟򮠍􈀽𾤟􃀀𿷦𘁐򀨈𖀱🗺󯼠򿸋𝿐򐐀􇼯󯬁𐻏񰼄𓽿􏣗􉽟🜅𗿰򯬞􏀡񏌕󡿿򿠉􇀐񞄌𘀾򟓻􆼰񮸅𝁰񀻷𑹿🐈󷀿󯻧􁸿󽳻􄼠񠘀𢂏񏤂𛻟𠗔𔆐󟛺𡻀𯌄􀂿󯤎􌽯񿛶𗁏󿴁𘃐򿼇𠂰񟷜􄁀􀿩􍃐򠻺􊿰񀣠􆾱񀜅𘽁𰔀𫺠𱓝􏁐𾧹󹄏򮟾􏼯񠜄􏽏󀈀𣽿򠨏𛃐񀇭􈀱𭈀󾀠󍷪􉀎񮛧𘹀񟸊𖾟񟴊􊄰򠋱𜂏🿳𚁰򰧔𠅡򾣾𙂀񟴊􊂐𯛽􎁀󀬁𤾏󀟲🀍󠰅􊽐񯤅𘅐򀨂𔿐񿬃𗾿񐨂􃿿󐘓𣽀򏟫𬻮򯻸𣀁𰋟􀾀򏤢𜾁𾤌󩀏򰓼󪀰𑘂󧃏򟠋𓆮󯤊􆿀𐯦𔅑𿿡𑽮󿷧𜁢𐳹󵾟𐜄𞺞󑸆􆄐𐿯􍁰󐣼𘾎򰨈􅻞󏤓􎇟񏯞𱁀𿀈𖂏񠘍􎃀񟨀􂿐󟳸𚃠񠸇𒽟򐴔𙃠񠷻􎺞󎈗𘀿񰴀𕁯𐗳🸠󏔁𙃑𯫺𞅐󿿒􏀏򏓺􃄰󐐈𓽀󐨅􎀮򮗨􎁰򰯹􎾏񾤁󶀏񰫭𥾏󑈉􎂞􏣺𘽟𾯷􏀠񯷴󻄐󐄇𓀰􎳺󾁠񯤘󾻾򀄃􄾀񿜅𭀀񯄀􂻿𑏯󿆟󀣬𛿠󀄞𐺑񞏴󹺿񁧿􈿏󀴚𓾏󰌓󟾒񀔋󽿐񎫽􁂿󐈑􍽰𠘄􊹾󮰃􎁰򡻫󽼀򱄖𡶮𲃶𐺯򐛯󻀯񠟤𜁑􎼅𣁒𑤢􉾰񱠒􎼀𐻿𡿰􀻽𳻮𐠉𜼀󿛹𓅐𠌔𠁿񐌆􇼍󾻩𔾿􏻻􎿍򽣯󢵐𰔁􆽏󟴇󯾿򎻾𓾠򞬅𛃯򏐎󸀐񯴏𐅐󠯼𜀿򐷱􉾯􀃽𒾏󎠆𔄀󯰚𖿀𰠂𕈟򒄛󯀯󏻹􌁞򀄊𒂐񏬇𕂠󀠀􆁟򿧚􊀿􁃺𔽀񁄇􎾀򀐒􎁰񯫼􉽿󟘀󼾏󽔇𜿱򐠎󺀾񁻜𖁿󀃺𑅀􀜀󯃀񀤌𐃐񠜇𠽎󮤌􉂐󐌐􇃏􀗹􎄰𰔇􉀟􀐄􉸠򟼊􎂁𐄃𑽀񀓥𠻰򰯽󿁐𰈍𐀏񠠔􉿠𰐄𚿀򟳶𓀲򟨁𛿀򟰉􉀰𰠄󿁯򐠇𘽯󰰅󶃏񽯻𘹐񐌂𤂰𾿲􁆞󐘐𙃀򰌂􄿰򞤉𑁐񐋻𐽿󠀈󻆯󐔓􁁐󟤌􍃑񏼗𐇠񁣾􋷯󏋜𦀽򀿏󧷾񠈜󴺡𱃩􈁞󏷢󵽀񏸋𐅿񁗧􍀯󎨋𞵰󿘙𠹽򭃣𰃾󱋥󟽱񽌈𕺽󯠊𔂯𰼃􍈣𡰃󡃾񯇧𫸐񐻿𢇏򾈑􁹂񟔰񁺿񑯸𫁎󱛝𫅭򡃫𥁁𢓭󼁀񀣣𑂡𰐂􇀟򠋾􂾿󟬃𤾯򠏺𗁠𐰂𜷿򑷤􋁯򯬊􆺟󭣵󺄠𰧾🀀􀈐𢼠􀀌𙃟򾼈𞂀򠨊𑅠򀫷􎼠󟴈𚀏󯯲􋁀󀛺𒅠򏯿󸸰񁗿𓂀񀬍󶁐򠣵𣀯񿯲􄿠򟼂𙷯󰠊𝅿󀏲🿟󱋺𐁍􁓳𡁞𞇿𫀰񰳭􂆟􍘊𤽿񐰃𜁏񾔌􎃾𠇫𓁝񢌜󼁭􏨞𕀁𰣪𩃾򾛕󼾠󟻤󰁟񀫫񁀐򠴊􏀿񟧵􏁽🰋󬿰򀛵𖿝񡋳󩺀񱏰𕂀񏏵󯂠󰗺􌂀󠠎􉻏𠀁𖀀󐣻􇃠󿐁􇀡𯰁􈂟􀸆𐁿񾌈􏶯򰨍􌽟􁠎𛂰򐇑󨾀򿴉􋿏𠳬􎃀􏰌𙅀򿰁𝾿󏰉𒂏󯄏𑾡񐔆𛿠􀗱􎃠𰜁󳁾򯟖􍵞󝔊𝀀󀟻􋼎􍏗􇼠󮟴􁃠洴𞁠񰋷􌹟񰟿􍺰򱜐􍿟򽼔𑁰񡀆𐁽񱀌􅻰󯗷𐁠񟠏𔽠󰀅𗅰񯃷􅷯򏨄𠺐񰇾󱾀󝻦󻁾􏏲𢃰򐼟􉅑񐧺𔿁𐃻􊁐򀐚􋀐򱷲󰾾󯰂󵊱򾷵𤹭򝷫𠃾񁤉󽸯񰷟𖶱򒼊𰅳𐴑󤁀񿈈􁅁𑳶𤼯񏫱􎆏񟔕􏼰񡧡􇄐򟄈𖁰򟷘𐽿򐓶􋂐򠟹􅃍󑗜󯆟򁓽𑺰􁓭𜷾𠀏𗽡񀈕􈂁𐸁􉁿󠌆𖂐𐯷𕽠󰔈𘿐𠻺𗾠򽗼𝇰󐳡𘂐򟣻𓺏􀛑𘿟򯬈𜼡񯘏𚹁򀓵𖽯񰤅𓀰򑀌𓂡𰧲𐂀󰈇𛀰򐌎􉃰𰛮􋃝󠐋􍼟񞌆󳾱񯧶𮃟𝌔𚾠􀔅𘄀𑰓􆁿𯷸􂻏򏴀􉾀񮫧󷶠򯄄􎳽򟓒󪷯񠸁􈃝󠰆􁹠񯴋𕼟񏌌𔄏󰏨􃽮񰣿𜂀𐜋𧁟𰷵􈀰񐀌𝀏󟌁𘽁𿸁􇼀󀤎𗀿󀄈􈾰񠜁󿀎󐌄𣃀򠴉刟񟣼𒀟𐄄􆸾񐃺􆂠򁇕𤿐󎏾𕀐򞘆𑁯𰻳􎷟𾻺𩿯򮿿󽂏񰻶􋿰򱀀􎾿󿘋𠁑񐣺𒿞󽴉􈸎󯳜􂽠񏄃𒁰򮬇󷿟򯓳􋁐񀋮𔂰󿯺𩃏񿴕𘻮󠠅􏿀𿛾𝂯𿔆𓀯󏜎􉆰񠠏􅾰򑈅􇶿𯟏𢾰󟔍􌁯𯷼𖻠򀼀𗻏񰜉󿽰񮯪𙿐򟰕􉂀򱐅𐁐򏷼𚿐򝃻􉃁񏰆󧂀񭤌𕀁񐴋󬽮񞣨􍽏􀘇𘼁𐠌􃅟򯨄𗽏󠫰󸁽𾠍􉿰񁌉𘃏􀔂􄂰򀃾𗀿𠛼􅁐񿰀𗼝🼌􈃐󰌒󦾢𑀀󾁿񟐀􈀏𰣟𞀰󠔒􎾐􁌋􅀾󰀈􋼀𰐂𓼯򰧳􁁠󯛴𕁀񠸂𜽰𐀆􎺏󠨂􍽐򟣵󯻟􏜍􀁰񿏦𣽀󝬆􍁰𑀌𛾿򠘍󲃠𰋳󾃰򀟻𞁟񠯹𕸾󠇳𖁞񀏦𕁡𯼊󭽀󯛹􈀏󯧡󡶿󟘍􁄿󡤘󡇾򱬂􊁁𭻹🾞􏨃𑄠󑘉􁽀󐫭􆅟𰛳𞂏􏤆𗂏󾧽𘵟󠯷𞿟󱫵􅆍􁔊𔂑𐌁𛀝񀯿􍻀񰘃𕿠😌𜼐񟻗𛿁񟃽𚀟򱀉🾰򏰅􄁰𰣿🾑􀟻󬿏󁜅𠁰𐰏𫂠򞓬𐼰򏣿𐸎󀿽􁂰򟜅􏽰񠐏𣁐𲃷􌃀򰏷􎁠𯛻𓾟󯴊𕽟򟷶􉀐􀬈󾂽󀯴􄆠􏰒𩀾񮐀􉿰򰰈􁀞󀈎𦺟󐓴󽾁𮣻􉽟创𖻿󰣷􌽐򯴀􉿀򀧽𐽟񑀈𒅯󀀐𒷠򠤇𪄯򿏹􌾿󰈁𔂐󑘀𥹁򡜗􏼐򟻼𚀱𡘈􎃯󯬇􃽿𾜋􇄁𐿹𒀀");
static const Tensor<64,4> layer3(U"󵯉񫷘𮥳󭗯񈮬􊿙񍩑򢘼񙡳񳳑󰟣󓘰𷏁𿏻􉆯󠋻𗀐𡓫𗿠𼼌𬺞񟘀􍀿󐷵󾀝𑔉􌁯􀬏𗂠􏴓􌂏󯤆𒼐񞤊􈅀񐟼􉀱񠛯𜽯𠏿􊁏񮴈𚁀񐻷􇂮󯿷􌁟򿯾𪺿􁷽􉿠𿸁𓁿󏜆𐁀󰫱𚿿󾷿􈽁񠘄𘻐򯰔𗅠򐔁􎂟򰧻𚁐򁜋􍀯􀈏𥁀񀘆𒂀𰐁𖻏񎼛􄃞񱨑􎻀񯴊􋂐𿀑𒽟𐜇𐄡𰫺􉄏󠷶􍁠󮻩󡿝򏤁𕾟򏀂𓽞󿬅􁻠󏟮􁀀𑋮􎽰򠣲𒺠񟫾􈼀񰀀󿽰𡏳􇁟󮻽𗿮󐐱􁼏󟈁􍃎񰀀");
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
using Eval=void(*)(const float*,float*);
static const Eval bank[]={mode0::infer,mode1::infer};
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
bank[m](x,y);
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
if(style==4&&i==marker&&d.p.x>1400)v=pin::push(d,z.p[carrier],0,1);
if(style==8&&i!=marker&&d.p.x<4300&&z.b.x>2400)v=post(z,t,i,carrier,1550.,.31);
if(style==9&&i==marker)v=pin::push(d,z.p[5-carrier],1,1);
bool win=a[i].when<=enemy&&a[i].when<=t.n;
bool chase=a[i].when<=t.n&&enemy>0&&a[i].when<=enemy+1;
if(style<=1){
if(t.pressed==i&&(t.goal==1||t.time[i]<t.time[t.carrier]))v=pin::attackBall(z,t,i);
}else if((win&&(fast==i||a[i].when<=2))||(t.goal==1&&a[i].when<=t.n&&enemy>0)){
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
inline Q guardLine(const pin::Body&d,Q source,double depth,double skew){
double xx=std::clamp(std::min(source.x-475.,depth),315.,3500.);
double w=(xx+270.)/std::max(800.,source.x+270.);
double yy=4000.+std::clamp(w*(source.y-4000.)+skew,-1210.,1210.);
return pin::arrive(d,{xx,yy},24.);
}
inline Team command(const Pos&z,const Track&t,float*x,int style){
if(style<12)return coreCommand(z,t,x,style);
Race a[4];for(int i=0;i<4;i++)a[i]=meet(z,t,i);
int c=a[2].when==a[3].when?t.carrier:(a[2].when<a[3].when?2:3),b=5-c;
int ct=std::clamp(t.control[c],0,t.n),left=a[c].when;
int fast=a[0].when==a[1].when?t.pressed:int(a[0].when>a[1].when);
Q q=t.q[ct],origin=q*.76+z.p[c].at(std::min(6,ct+1))*.24;
auto work=[&](int i){
Q v=z.p[i].at(std::min(ct+2,9));
return(v-origin).len()-.20*v.x;
};
int h=work(0)<work(1)?0:1;
if(style==12||style==15||style==18)h=z.p[0].p.x>z.p[1].p.x?0:1;
int k=style==20?1:0;
float y[4]{};bank[k](x,y);Team out;
for(int i=0;i<2;i++){
const auto&d=z.p[i];
Q net=Q{y[i*2],y[i*2+1]}.scale(40.);
Q s=guardLine(d,origin,std::clamp(.31*origin.x+170.,550.,2100.),0.);
Q v=net;
switch(style){
case 12:v=i==h?net:guardLine(d,origin,530.,0.);break;
case 15:v=i==h?pin::push(d,z.p[b],0,1):net;break;
case 18:v=i==h?net:post(z,t,i,c,1380.,.19);break;
case 20:v=i==h?net:s;break;
case 23:{
Q support=pin::arrive(d,z.p[b].at(std::clamp(ct+3,2,8))+Q{-555.,0.},0.);
v=i==h?net:(support*.42+net*.58).scale(40.);break;
}
}
if(left>0&&a[i].when<=t.n){
if((a[i].when<=left&&(i==fast||a[i].when<=2))||t.goal==1)
v=a[i].accel;
else if(i==fast&&a[i].when<=left+1&&style!=12&&style!=18)v=(v*.35+a[i].accel*.65).scale(40.);
}
assign(out.a[i],roundedAccel({v.x,v.y}));
}
return out;
}
}
namespace judgeFlight{
static const Tensor<192,96> layer0(U"񑬣󻷅񍌣󛫉񡯝񻸐񍠗󕊽񇷄񋴾򛮳󕐛򸏌􏽖󍮑񓮽򹪇󣷎򔒳󔽦򳏖𠖈󍝷􅦽񾋯𣱟􂞣󝠾񮯆󂸻󍪆򭴽񬠈󃴰𾅣󠇬򸏇񣄗񍛐󪄼󄲽򓵭𛜣󭫯򶯞򏐰󍑂򠢽𩧡󳱸򦊃󩺌󄏔򲤇񍚄󜪽򙟘󳶖󛴓󛬛􊏅񞊞񍠳񽦼𴘈򻶴񴤃󦄈𤯒򎿁񌸿񷀻񧣎𻭄򘢣󈍧񐎪􅵕񌮕񺺼𭹚񋷼𣨻󭋺񿏑򛅆񍧤򨌽򦯧򃶐𞽻󅟄𘏗񳎿񌏺󻪺񄞭𳶻򨾫󗔡񑏍󤜺񍰎򹄼򻚥򣶬󸓓󬴏𢯟𮀍󍙌򛨻󪛎󣰎򷁋󹷜󨏄񥤛񌇝򿠼񺑓򳳯񑾫󑿬򂏍𲏒󌕞󂖽򺧸󫷊🬻󤲻򇯒񙂶񌤥񅚼󀂱򫶉󁿋󓮍󝏀򑅛񋎙򻈼򆒆񓷋𹜣󠨃񮏗򴔙󌅽򽞼򀑓󣶐򒉳󑿫𛏎򭴂񌎋🌻𼺳􃳔񯴳󄟒􎎾𶏇񋯯򲌼򓮍󃯋󊶓󋥓񇏎򋬷񌉫񔴼򓳡񣱾򔶣󃞿𴏉󂏧񊝡񂬼񕕏񳮴𽻃󂤐𾏆󺂳񋆣𝄻𮻼񣯔𵿓󄃨󘎰񮟼񋡫򲬼󏟛󣯑򍵃򼚾𙏋򩳶񋬐󬌻󚣓򳰃󰴓󌐻𷏂񱟪񋗶򿌻񙙱𳲰􁄳󒬲􎎾񳋮񋘠񰬼󦼓𓲐􅺓󅶩𒏊󘱽񌂞򄰼񮾡򣱔򪄳󖽟󹎲󨳪񋙪𝈻񴊝򣯃򝵣󀝋󏎿񇔈񌊭񂐼񊗑󃲠󽄣󐯼𝏀󍯢񊱓𞄻󗩡񳰯񏂳󛎎󤎭􆿗񊉁𞔻𡢽𣨒򾹃󊟢򌏂𩇼񋡱񓤼򼐜򳬾𦉣󝳬󭎫𽒕񋬆󍀺򫷑𣲠𿆣󞄐񋏁𺤜񌐛󱴼򅴲𳲒򓄓󛙓󎎺񍐂񌮀񭬻𩔲񳱑𲫳󊄓𩏆򊛞񋻲򻈻򢵎񳩞󢌃󐃫𰾠񾗺𨽾𠏳󵂏򟓯񀂰𮰂󬾟󾠆𘿯򎟺󮹰򯐂􋾾󞼄􄾏𠧿𞃰񿐇󽽠񞓨󮀠񾿳𦼠񡯟𞀁𞬥𜾡󯟼􄈐񁣹󯂐🀇􄾯𠛩󵽠񏼀􏾯󿸂􍃏󿜅􌂯󀔇𔻏􏼈𔂟񟷺𔀰𯴰𓂠󀓿􆁯􀿻𕀿󀔈􈿯󯤁􍽀丽𧿟񐗽􍃐󯸅󽅱񯀁𐃀𰇵𡂡󿬄𓃐񠇽𞂀񟿽􈀠󞼁𑺏󿷹𨶟򀷰𡀰󯬅𒂢򏟳􈼀󯧭𝿐󟧬󾀁𐌁𦂐򁯶𗂀񮤔󿃯󏷧𞁟򿯷𥺿򀈄􏾂󿴁𱈯󯣴𤁾񯴃𐺯󰔉󺻱򏛶𦃟򾬍􉀰􏤣􌂐򎧸𘿽񠼐𠉰񠣹􋁐𮼫𛁿󣄃􇉏񿠊𐷿񠸒𔼟񯛸𖁿񐐄𖃯񞰂􉻰𰤏𵄯򑀊􉀀򏌌􌃮򮀄󯅟󾰁𛃁􁫚󽿐𰈀𧼝􁈁𐀏󠛱􋿰񀈣𯸐𿌯𑽏𰧥𔄍񠏷𛆏󯨕𠁡򡃢􅁯򡟺􂿯𓃯刅𯐌𙻟􏰑𛄯񀤓𽾽򐫐􄆡𐣰􂼑񐜖􍇭󣃮􈌏󰴂󩁑񏗧𠂿񀣫𿿰񿰑􍽰򟬈𑂏󯯻🾰򟬁􉀰򿧼󨂀󰐀𔾐񑇿􊁐򎬎􈻟򐀒𐂐򿳸𙾿򐋾𘁀󎼆𚃰񟣷𔀐𐳿𕀯򰗪󺿟񟴊􋿱񰳒𢵏󀇼􍀿򯸁󿀯󰠃􎀎􀐱𱻿𳇐񁄭񀴁𓀁󯴗􊶏󡫽𸺁󰄝󿂂􀯳𘁁𒳜􈾮񱘆𛇂񁄢𠀁񑗒𿁿񐘁𣆢𮷸🇠򭫯󢾂񲈭􌹽󍬠􈽒𞰃󱳱򟸥𛃏򽇧􃸞󞀀􌿯񏫷𖻿񰬓􅀰񏟻𘿱􏼔􅁏򰈃􈁿󿈃󧁏󮏵􌾟𿰃􈿏򯻸𖀠񠋻􋀀𐗳􍾰񿧸𖾯񯗸𖶾󎻙􊾟񀃷􎺐򂈄􎁰񯟾􊃿􏯾􄁯􀐘𒀿򒓾𔻟󰴂􇼯򞜏􋼟񲛺𢻟򞜀􅴰񯓹󽾐񾃡𓾀񏤁󲼯􁈀􅃿󠤔𒼐򾳿󼴮񭸈𕼟󠷡𒁡򀯫𶸢򟇺𫼁𮜕𑀁񽤒𗼠񏌂􄼮􏓢𰁠񎸀􎿡󞰖𘼟򿨚𓿡𰋨𗽱񰔏𡀏񐨈􂃱񡈕𑀰񰈊𔃠󰀌𑾏󡄄􃿀񞧲𩆁򁗺􋃀񰬰𤃀󐛽𖆠󰴁𐁿󲘀􄻱𡈒𘻀񀰂􊂑򏬂𻽠󡛙𕻏񾈣𻴟񰠗𠀾󏯮𚽯󾋷󶃟񠣤𚽐󏨀󻀐򁫾􍿟􏄚𦆟򯠞𗂟񏔞𑀭󿧿𓄱򟌅𱹮󀣧𲋢񂨁𒺾򟘥𖷟񢗱󶄱򰔁󼃞󰜀𙼞𿟾𭻠򞣵𙁯󡼡􉼏򮸕𑹎󰣰􏷾򽛷𙶞򾠤󱿮񮻮𒷏𿯾󽺰󾰇󻻿񿏿􏻞򐐂𗂟😂🇾򯻾𐆾򒟨𓂐񿴅􉂟󀻲𸀞򯻾󰹰򏃫𛽯򏳨􌿏򠄃􅿠񰏹𕿠𐈂􈁐񀛾􌁟񿧻􎿏򰔂󸿐񰨄􇿐𿨂𑾠񠟿𐾏󰏺𗁠񟛽􆀀񟳼𖀡𿟼􈶠򰗶􈀰񠄇𒃐򲈄𑿟󰋼􏂰🻽􈿏򏐚􊁾󁜅􏃿񐫹󮀟󠰀𕃏򾰅󹂯󰠈𤃯󠻾𛆟󐤏𓃟񡌐𕀠󎿷𚿿󯣽𙿰񀳭𡂀󞴀􋾑🴅𠂿񁰎𶿐򡳾􊿲򱋨􆂯𐨆􆃯񀋾𘄯򐰗𔿿򐫽𜿠񠌆􋁀󀄁𑀟󠌅𘾟𐛮𐿰𿣳𖽟𠃶𬾐򏬃􎂯󀛻𖁠񎿼𑀠򀫬􆽯񯤈􌿀򟘐􊾏󡯺𝷏񏰌𙃀񂐆󮄏򿓾𐂿񿨅𖽿񐟸􏺟􏇮𔿿󰇹􌻎󿷸􎽰񠰄𖀰񰰁𦽏􏠊𘾏񁳼𕂟􀫳􉁰񟘎􀼱򠇶𔼠򂀀􉼟󐴄𐾀񱀄󦃰񐧾𥃀󯇪𥾀񰌟𐃯𠇸𗿟񞟽𠿡񐸀𔈀󞿺𜾰󏻷𗁑𯯴𛂯󀰈􊀿򯰂🃿󿿹𔾿󿀊􆀯󿻹􏁟񰗽𚿠񀘅􋾿󐻿𒾱𯟮𜀟񿸀𓀟򀄆𘀰񒔍𖄀򿰂􄽯􀄄􋿟󯿱􄿐𠐏􍁱𱿸𗀁򏨆𚀏򀋸𖽯󠇸𑀎󀫿𛾡𐰉􈀰񯸏𮁯󾀀𤀐𰣮𓽰񿫿𔁠񠘄􁿑𱀎􏀰􏠊􆀽򠰎𙹱񟌤𡀐😐􋀿𭤁𑀐𰫳𛾿񟴎􏾟􏛝𑁠🻽􊿀񯟻􆀠𠄅􋾿󞋽𒾯􀀂𕀀򿴀𚾏󀧵𕽰𰋽􊀀𐠂􋁏򟼂𖀠𐄇𐿿򟻿􉁿󱗷􎁏󍴉󸾏􏷺𘀰󟘙𒿟󀃻􏁠𿠈𑁯󏴆𧁏󀗽𑂯󠐌𑁰񿳯𒀟񿰤𓀯򟷿𐁟񏧽𔁏򀋰󺿰𐀆􏾯򟸀𐁏󿴁􏂟􏨇􈿐🣳􏀏򿻴􎁰񀸌􍾿񑌋𒃏񾰂𬿠󰧶􍾿򏳾􉾯񯫽𒂐񱗳𞂰𲘏𖃎𮌀𱿀򡤎𫁼􂃽𱇒񐀔񀀃𠣫𰾀𢴂𱃐񁸈􆾁🀇􋂏󱣱􂃲񁠞􍽯󽈌󽈑󰋞􍃂򒴊𡆠󟰟🆏𠏷𶆿򲰈𝾀򲀌𒋮󑠀𞀰򑈝𘂐󑜎􄃏򏤎󻻿򿤎􋆟󮼐𱂀񯌉𙅿񏣿𙿐🫾𕺟󾫺𐂠񏬆𠾀󑧼􍾏󐄇􇾀𑤑𯻠𾗺􋃡񰰉𡈽򎻬􆃰񁣸𧃏󠻿􁼱񁴊󪿟񟳼𲄽򯔠􅁑𠌄􅀱🄝𞽎󮷧􎹍򯜃𙴏񲋲󻂽򠻪󽹠򞟷𸼞񮬑𤄢􂛑🶑񏈐󳼍󰈊􄷾󍸗󷾲򰠅𘸭󯌅󠆠𾴧󳴮􂘋𗄠򮤕󸾯򿠃􏽰𿨆􆁠񯸅𖀟󰟾􈾏󀋽􊂀񯿽􄿠𿤁􎁐𐗻􈿿򐟿􎁟􀏻𐀏􀄇𒾠󏳾𗀿򠃶𑿯򱿺󧂀🳻𖁑񿏙𐾐񐘀􉁐򯤂􋿰񏠇􎀰𿔂𛿀🀀􍾏񿟽𔿀𿣒𓃏񏷸𙁎󀗾􉽭򀘂􆀟򟸄𗀀񀃼𒾯󯼂𑽿󟓿𒂿򿃽𒿠򀋮􌾰𞬢􍷐񰼀􎀏󀻹􁿟󟫾𘁯򀨃𒀯󐀈𙽀񯳾𓀰𠄃𒿟󠟷𕾯򯴁𔿿󿰍𖀿𿿶􈁎󏴁􆅠񰃳􆽐󟤐𖿀𯷲𐼿򀛸􏿯𿔔𙿐񀯸􅁿󐘀𺃟󯴀𒿿󟘃𗋰󀬌𓀰񟼍􈾏򯿹􆂎񿼂􌀠񏣷􍂟򟜉𑀟󯜄𘅯򰫷􊂏󠷯𐁿󿫞􇂐򿻻𔂰򏿽􍺿򠀌􉿟󿗿􂿟󰔁􉂰񐘈􏴠🳿􁾰񏌉𓀟󀏼𪂯󠋰􃁀𠐆𓀯󠈇𖁐𞫿𐁐󀈆󿁁𿛽𔽟󿻾􍿂󠬀􋃟򯧹􉾿򿯱􄾰񁗽𔾿󏧿􏂠񿰃𐿏􏼁𒃏𿘅􏁏򿤅𑂱򟟾𐻽󠔤𒄰񠏻𔻠𡌀𧿐񠠃𓿀󯟹􏀏󠴎􋿏󐌇𔽰🧸𘽏񠛻􎿿󾬂𚾏󯴀𜾰🻼𙸟􏫶𐁯󯬆𖀀𿴈𓀯󠀀𓀐񠈊𐽿򐷾𒁯󾼀𖿁𑻺󾿯򰀃𚀝񐷔􋾿򐌄𒁐񏴉􏁏󐀎𖿏󯫽􉁟󯠅𐁏󀗼𐿠񀏙􌾟򏷵􍀰񿬇𓀲򐗻𖀯󿬂𑾠񏸂𒾯󰣿𓀀򀋸𘁐񏜆𑾠񟷿𔀟󠠄􊅟񿿽􊀠񽸏𜿿򠏹􋁠񠣻􍿿񿴈𗸿󠯷𭾠񾃻𓁯򟯿󼁿򾣹󶾠񯟻󶀯􍯴𑼿𓀀󧴐򞬆􊼎񿘉𓿯󱄉𓃯􀈃󶾟򾫸󬁐򏳴󼻏򯫴𵽠󯄦𖽠򿐫󭾠𿸔󶄟󯛷􀿾󯏱󼷯𰗼􋁏󀀌𒀰󯳶􏃐𰋿𓂿󿤓𒁠𿿸𐁠🣡𗄀񰄉􉿿󿸎𖽟󰷾􍀟򯠈􌼠񐌒􌀯񐼌𓈀🻻􃸐򐴄𕀿󏿼󵅑𰌆𘂀🬉𤃏򠈈𐅠򿳼𙁟󀻾𔂟󏧽𞾠񯗿􍺲🯱󹼀񟷺𤀎򯴁𮂏򾯶𒂎񟛰􉺯򐷡𑆠񀈊󵿏􎰈𒷮󯗽𝁞󯌃𩊀󯘔𚃾󰈅🄁󢻰𧸿򟰍󿇏󐇺𑿏򀴬􅾿򀜔󪺒񐀂𝺯񏨌􆆀񑣯􅀏󏌆􃿐󮿯󼃀𰇴􍂠򟈆𑾿򟇽􆂀𿫹􋼏󟈋𚅎󮻹𚄱񟟵􃽑򰘊𐽁🀚𔾁񏌕𧷁򀏺𖀾񞰄􊀰򰻼􅀟􏬕𖄂󱗹𒾡𞌏􈅡񠀎􂂐󠼗𖇢񣇼𝄢򑘞𴀠򑰇𤂠󰴌𮻀񏯽𝄐􁔕󼅠񐬐𚂱𱣠𯄁򁴙𯈐򯓻󣆒򎠆󫃽򞌘𘽟󎰈🆒񀐊𾃿󯿟𙁐鋘𯽭򿏶🁠񠯾󣃎򠤀𘀠𰠇􍿐񱻷𠄿󰳺𧁠򐧸󿼏򏻴𒿀񯬂𙾁􏻹􃁯򀠖𖄱򑌆󢾿񠔅𥾰𐼛𨁿󱇭𠿐󰓻𘁐󀴉𝅀񿜈􈂀򐄀􌁰񟫿𓾀𰠁􌆀򠓹🼟􏯽􍀰󟴘􈾐󏜇􈀏󑋼𖂟񿸃􍿐𠈁𗼿󐣽𪿟򰀇􋀯󿰊𛃡𐈃𒀐򟷺􏾾򰈂􆁀򀐂󾂏򟤆􊿰񯇼𚼱􁋹𕿁𯿧􎿐􀨅𞽽񰨀🀡𡘎􊄀򐠐𦀀񟴁𝁠񐓺𞾰𿔓𒼀񐈑􊾐񿨢𒀿򐃻􎃎󱀂𦻮𰐞𞿀򏓵𜄠򟟹𘽰󐜊􌿟󱈄𩀠񂨛􊾑񠌇􎿿󠠅𔀯񐳹𑂰񮷵􋹀𰛶􀼠񠟳􃃿򿗸􌿀𯴀𧽱񰄐􄂯񀄀􂀿񮸖􏂁񰌀􅀯󿤀𖂲𞘍󳾀򏠇𘿟􀋟𕀐򏜃𙾯󿈊𒂠𿤇󳿀򏸂𕀿🴆𘼿𠋹𒽰񐘞𓃀𿜏􇂰񯻽𐁁􏇼初򰗶􉿟򾧸􍀰񰸃𐾯􀌗𠂯񰫾𐿀𰘌𕿐򏌇𒴀񏷿𔀟󐄈󿿯󠐃􏁯򐟵𠀰񐇺🸐񂗯𹃝񱿐𹊍󽈥𿄡򮼑􎿍󡰟𠋢󮸔𷆢򮄦𽋁񒃱񁄡񡤟𩹎񮘕񀂃𠯷󷵃𐗻󲆑𐃹𪌂󀴎󪈟񣀚𚴎󾠝񁻠󿨉𨌞􏣳񀺲𢿿􍇏󂼃􈅟񁃩󺃿󟟶􊹐񯧵􇈠𠷱􌺐񯗝􅿏𯐇􈹾򰓬𐾟򿓴𓂯󀘃􄿰񿬉􏺟񐟢􈻠𐟴𓸏𠜀𨼏򠧸𹀿􁯳𙀎󯴑𖼀󾷶􄽠񿈏􄽰🸁𗽏􏔁𐃿򐏽􏾑𿴍􊁏🣪𠁀𿸚󽁂񯌆󴿑񐬈𠂑𰗻𠄿󟨓󭃐𿫻𩿿񰼉𤄀🐀􀼟񐔔􋇰󟼐𧀀𠬋􉾐𾓷𖽁񀳺𡃐􎣼𫀯􂈞𖂀񐨄􎾯󀣢􄁑򟼈𔼯󂯹􉼟󐃾􋄿󰓽􀻐񿣩𓁠󐀈􄽏󁄆􆁐򀬃􏁯󐬈􉿏󟀂𛿯󱣹𔁞𳃸𘁐󀤂𗿁򰫢𕺠񿈇𢽀򮻺𒂐񟸀𕀟򡋺𚂂򏓻𛈐򏳼􎾯󠔀𼇯🴚􈀀󟠋􇼎򰯹󼁠򰔁􆃐􏣴𚃱񭇫􅆏𿠅􁁯񠴝􀀿􏌜􍽯𐋻􈂑񐇻𧂏󲟟󾀰򎿺􊼿񽓤􍂰򿷾󹂏𱓵𝀏𿷬𐀝񐌇𐾁􀨅𬹱󠔬𗅐񀤌󻃠򏋽􇆀񎫺􊾣𠣺󾀠󑏮𑀠󞄏𕀡󯐱􌄮󿔈󦾏򿸙𖋁񠘈𞸮򂃙𢅿󁏱󽇯򾠍􂂟󏸏𓽞􎴉􉃀𿴈𓀟񞜓􆿐񀈂􋊰𯓴􏿏􀓭𛽰𰻽􈽟𠈌𚽏󟧻􋻐𿣶𗁐􀧻𓃎󿿵􋹐򟸆􍿀𠐄𣂯򀗻𞃐񠈑𸿠󐯲􌼰𠸂𠾯󯯻􎀐𰜄􉂐񀋻𑁠򠄃􈀿󀃻𐁐𐈀􅂏􏻬𑿏񐃵𞿠񁀄􋽟򐈁𔀏򯴆𔀐🳻􊿿󀜀􋃐񿷽𓀱󯯸𠊂򰟽􇁐󠈈􎁡򾐉🂟򐋻􍂐𰘆𓀀𐏽􎂏𐌄𑀠𡳷󶅰𠌇􍽟󏸆􁾿󠐋𙿟񐣳𗿟󿻨𑀑񐄇󿁯󰋾𐻱󠰓𑀰󡯵􄂐𮬉𗾯𰫿𘿟𯷳󻾀󰃻􍄞󯴖􍺿򀈄𛿟򏿼𓿐􀈊𴂐񐠂􏁟򀐀𦼐񀜀𗾯􏰒𑾯񟯼𗻟򟗻𛸀󐗵𕀞󀇼􏀠񟠋𓿰󯜉􅀿򯓸􌽞񿧵􉿐󏘏􎾀񑔩𗁟󰴃𓁏󟗰𝃏𰜁𘄟󏐂􏀐𯀃􎇿􏰃􆿏򠀀𑀁🗷􍁀🷻𚀰񠇺𓾿􏷹􃿀򠫾􎀰񐧹𓁐𯛽􍾯򰛺𖾐𠨆􈀐𰌂𞽯󰠇𣁰񐓴󾁯𯿺􍾯􏫞𗅐򝯾􉀠񿻜𒂠򠀈􌃐󏟴󿇱񟬢𛽟񮷱𱃠󣇭𥽐󐈇𾊢𿻸􈉏􂤋𗃮󢼱􋅰򐷳񀅮񱌚𸄃𠀉󰇰񠃼𒇓𡋯󟶢򟷐􄆏񱳴𘃮򁨇󪊝򟈃󼄁򿋾𭅑򒜩𐀿񟄈𚀠𰇴𓿯򀈃􌾏󯻼􈾮򠄊􉽠󀗹󵃯򏛸𙀟򭫾𚀿􏣵􉿰􏿴𗀰򟣾􈁀񡋿􅼏󏏾𔀽򏓻𒷎󮬈􊁿󿰄􎆟򡓺𒁯򯷴􈀎󀌃𐿟𯰉刟񿓸􆀿󯸌􉾯𐰃🼿񱸃􍄀򱟮𰼯򡛰𸿰񰻔𕃀񱀂𣁝򐨇󬼱񏫿𜺏𰌁􌀂򠤍𖾰󞧺𖅡􀐂􃁐񟗭𓼂񞄢􄿰󏯸𔆯󟛶􎀰񀧸󴁀򀘙𘁐򏃷􎼰񿠄𕁐𐯸𑄁񏻱𖼠򀣷𙾯򏳷𥿰𐤉􉽠򰌃􀃠񟧽𐃐𰘉􎀐򟜉󿁯𿯝𞁀𒏥􍴰򀋺􏽿󾌀𘿀񏌃𛻿򯰊􋁿򠠂𦂏򐟰􈀏򐣾🽍򠏶𐿀𰸂􇿀𰗻𜁰𱇶􎾿󮈃𗁿􏳺𔂀򠐌󼾀𐇰􏿏򠸁𗹰󰧻􈁟󰼃𠿠񀜘𵾀󀄄𪀿􀀃𜆯󡏸𕁏񏸅􎿁𰣾𓅏𿟸𑿠򰗷𔿠񰀋􌄟񿬁􌾐򐏹𤼏𰯲􅃐򡄞􎾮򐀍􋁰򑀁􉁯񿤀𡿀𰃵􀿐󿏲𒃯񰘆􈾐񀘐𒆐񏰍􁁑𿯷𸼐򀃶􈁰𡌑󾿡𯿺𐁟񎋿􉻐𰜂􅾀𿋾􍾏󯘀𖀯󏈊􏀞󟣣􁿯񟛱𕄞򮨀𜾏񀣾𐀏񟬎𙁐򞣻𛼏𐨂󽁰󞸀𲿟򀈉𥈢񯴣󸻱汧􎊀𒳼􎀐򟓮󻈏󠜏𙀿򑋰􀾐򿰉􇿐򯤊􋾐񀠀𐀿󓃼𐽰󏴇􂼀񐣽􏂯􏇽𓃀𿫺𘁐󐋽𐀀𐏺􎁯󯀎𒼠󐟶𕀟򐔀𒁽󾀃􊂐񠜈𠀾𐟯𙁯􏳽􊽐𯸆𐂀򠈓𺾠🐐𗾰򯗿𔿯񯧾𐿐񏷸􍁀𠘈𡿿򰄃􍄑𐟸󽀀򐰈𓿐񰗹􎾀𐄂𖾿񏸉􎿟󀏼𘂟󰈂􍁰񡜣𔼀񀸂􅃠򠸀𓁀񠄃𖀐񠄇𘾰󰈇𘾐񠄄𪽐𐰀𸿰򯧼𪄏󿗿󺃰򰼂𬀑򐐑𕁀󞸋𘺠񿤜􆀿󿈏􏂟󰓺𐃠򰳾𵾁򡫽􇂁𿻹𜄐򿻶𰾢򀼑􊽐񠳱𖻐🇫􇀯𿄕𐾟󠳹𗇮򯨌󽼀汎􉀀񞋻𓽮󁈈𐹏񠃱𝂱񁘏􎿿񀨊􎁀񟬉􈃰􀸌𒾰򰛶􈀰𞸂𓺿񿬀𥾐򰘂𓺟󿴆󩸐񯫸􊀟󰤐𭾒𿸕𜁰𰀒𙾠񟴑􊿀𿌇𕽿󀛶𒼿񿻧𑾐𰌀𓁐󟴂􍂰񀯻􆂯󿗼􈿏􏫾􎿠𐈇𙂰񟣺𚀐𐯱􊽟󏄆𚁿󀐉𑂀𐀅􊺲񏻣􊁀🯺𘶰򟃽􎾯󟸁𜻟󯷿🀀􏄠􎿐𑫸𘀿񁿨􍄿󠔒􎿰𮼎􎂀𡓽􇼰𯌋􊈐񐨟􋿰󯟿𓿁𿼠𖿐󯧽𑿠󢜈𖃀񏤃􇁰񱳾􄀰򟼋𰂟򿠀󼁟󠀋􎂟󿯿󺹰𠯸𑁯񯼌𾽿󀃼􈽰񯯹􍁿񠌁􏽀󀔁􋀟򿠀􉼏𯗻􂁑򀔀􆽏񿣳􌀰𿣻􈾰򀜁􉻿󮻻𐾏񿬒􍀐񏬑􅾯󁰠󺽠򿬀𕂀񍼋𚿟🤋𒾯󯧼􍁿󏳺􃅟򠄄𕼟򠻺𡽑𿳾🀞󯟽󵄐񏬆𧾏񰈄􈻿񾯲𞇿𠈋􉿿󐬂𗈐󠔌􉂎񯨍𛅰񿯳𗂰񠌏𗽮􏧹𹁏𯬆􀁾󡇥󱾏󱣽𛁾򎿲􌁀񀷻􉽑񏫿𡽟򿯻􌽏􀈂􍂯󟜀𑾏񰳻􉽏񏓲𐼟󿇥􎽠򿷹𚽯񿓾􁂰𰈃𑀿󏰆􍀱𿤉􆃿򀘓􍼟𯿹𓸡𐠎􉽏򿰀𯁿򀃳𓾏󁇸􍀏񿜈𘀠񀯶􌿏󀋹􅿿񿧿􃺱󿔕􄽐󿸒󺂀񍿸󢺯񯜄𖀀򾔇􈁏򏈁􁀰񠿵🃐󯋴􌾠𑼏𐅠򠇻𕼽𿠊𢿾󟏖􉿟򎯟𔻽򰻯􃃠𿳨􇻏򀠎􏆏󠟧􆂁񐃻𓼠򯧽𒽰򏻿􀂏󡗿𘁟󞫿󶈰􎬌􆸯󿬓􉀰𮻿􍁟󰸃􊁯󯻸𑿰񱀄􄂟򐣺􉂱񍰁􆿽󿨕𢂿񰜄􎀠􀫮𓀏𿷺𜾡򟤆􈁀򰜋𮿟񽼄𙿰󾴀𗸟􏸘𓿠󐏘􊽯򐃿𐺏򯨅􁂏𐘋􈀐񟠂𓀠𠧵􂿟󿀋􋿰🳲𦃰󞯷𑁐񀐐🃰򟛕􄅀񰴌𐂀򞈅𛼰򏨅𖂿򀏼𠂁񯸇𕈿򰓹𝿏󐌊􍿿󀟳𛾀󏘃𢂏񏜑𘿰𮳻𓀠񾟿􇀀𠘄𞃁񯨒𗂎󏨌𕂟򿧳𜅠󀘙􊁟􀏴􃾰򀔢􈄾򿷸􍁰񀐣𐁿񰛾𗂏𠓹􊾀頋􏁟𐤌󶆰󿰎􅿠󮇳􈄀񐄋􏄰𿤇𓇡򠿥𫁀𐏿𛂏򏜀𝃠􏴐𕿏򑇾􆂏񀐄􉂐􁣿𖼯񀓿𙇁񑔡􄇿󭼑􋃿񀌋𙅮󀐆􈃑񀳼𗁐񱄎𘁳𯇻􏂟󀔀􈀠񠸂𝽁񏐃𧿟򠰂󺁟򟋲󺂏󿴆󫾿򏈅𐂯򐌚􆄏򑟶𒽟􀫻􉁐񡿾𥄐򏻾𖻞󟣹🸞򀸔𕾯򟤎𕿯𐷼𔿯𰤌􈽮񟫼𛾟򐟸𖀰󏤀􈾠𐀄𡼿򯠇𑿟򯌁🾰😄􉾯󟸅𔴀𿿹􊁿􏤀𔿯񠓶􉀟􀛶􍁟󯠊𐽏򏫿􊿟򯴀􍂐򝟿𡿐񐃽𚾞񐈒􏹯򟷾􋾾󐃻􊿠򐋾􎿐񯨃􊹀𱌍𐾟򡄗􋾿􀘉􋂀󐘍􇁁񟷾󟉍𠘑𗀀𐄀𡁟񾓻𗾐󱌌􆄯򯄇𹽁񀌗􍄟񯷵􈾀𾰒􋂡𰋵𐄯󑣳𤀞񾘆􏿰󿓷𣀱񰴅􍇯򯤊􍾰𮯸𙁰󠗻􆿰񠣿􋿰񏣻􁼏񟿳􌄿𿈁󽃐񮻻􏿀󏣻􈽏𿣛􎾐򏳿𓀐𿴃𔀠𑌃󪀰񯸑𮂝􏫵𒁑𨜮󷾯񮤉𚾁🛛𐀀򯼆􊾁󀀅􏀠󟸄𘀿󯤈𒁿󿯺𑇟󏸃𗂿򟻶𓾏񐬖𚾾񟨍𘾀񿤆𐾏򯫻𮁰󀏲􊿯󐔂􀼯􏨀􃂯򐈃􂹿񝳼𠁐🴍𣀱񐋺􅾟󰧶𐼏񐘅􏁟󎴂􉿟񀻺􋾀󠇶𕃱🨂𡀂󰠉􎁀𠏻𡁰񠐍𬿡򱬀􉽰񰬎􍾯򯴃𞂠🨂𤼿񀷼𕂡񠈄􌂰򱌂𣅁񐗸𞾐󟴀􌉠󀣲𯄠򰇼􊆐񡐖𔁏򒇐𓀯𰴋𑾏󰫹􁿠󯻿􌾏󂯽􅿟󏔌𛃯򿧾􍂿񯟳𐀡򟈄􎀏񿻼􏾱󐜊𛿰𠜅𖽿򾰂𑿠𢷽􌿢񏋯󶽀󀗷􇂟􁌧𐺯򏴃𞁞򿓽𒽰񠰇􋁿󏷽𚀀󀐌𡼯𐯼𓁟񯘖􍿯򿣪𖁠񱳼𕿐򠴆􏀟򏏻􁀯􀌋􏼠񏬏􄼿𿗱𠂮󠛹􋁠򀏴𖀡򱳴𐸀𠌗𓅿񏘇󩁐򀛿𓂐🷲􇃰񮳰𣴐𠷿􍻀򀬓􋼿򡐀􆾀񞏹󨽰𡄂𚃡񀘇𛾠󱳾􋀿􏳽𒂠🐖󸃐򯜖􆂀񱐒􇸀𯴑𔽠񏷵󷼟􏌉𳅑􀜆𦂯񏏸𝃡򯸈𐂾򀻳􎺠򐣴𛿲󀓬𜀯򿻵𓽟󿻶𜀯󏴂𓂏󀈅􈺟񟰁󷿀񟬐􃁮􏫷𔻿󟌂󻻐𡿹󻽐񠨇􉀀𾐄􃀏􀀃􇾮󯗳𪼿򰇰𑀐񾜃􋃎򐧿􇼟򰈆𗁰񏯺𞆯񐃺􊅏󐔇𗺾󓀋𗼎󟄅􃼢򏿽𗼱򏯩𛄎򰓹𤂰񯗯􊁞񿏼􍶯🏦𔄯󏐎􁻰񮬙􋹯𾯭𥂀𠘇𚷁񽃷󯅟𡄐🆏󿟯􏿐񏣸􁋏򮠉󱿾𠗶􊂽񒌃􉂁𿰂󸸐񠤜􌃠񐜈󯌀𡄜𯀾򁐎𔄢񟼨🅐򐌘𓾑󠋤𘁱󀸋𩿀񁜟󼄼􎘊𢁠󑋻􄾞򮄱𧀁񞸙𖽏񿛢𔸯񯨎𜅱𱏳􌈿󑏑𬃿󟔀􋾡򏤊􈁰񀠀􂿑𰘍􌄰𯰐􈽀𠜄􈼎񀐅𠀀𰯴􊾿󀃷𢃠𰧱𒻑񐸌󱿀󠔏􉁀򐛗􇽀𯸞􏆡🐊􅻠񮘘􃂏􏴎􃻿𰠄􄀀񐠇𧸯🬃􌾏򮣵󾁿򟬈𠽿𰸀󶀀𰃻􇾏𿤇􁀿򰠅􍿟󐃻􎿿񠋹􄀟󠷾𐁀𰓱初󏻹𐾐򁌈󹁐񟴁𡽮󏷻󿀯􏿼𠉠𿔆𑿟󏴑𖂰𐠀𗂀􏻺􉄀󿴏􇽰󏘀􎽀򀌍𓶯󑏾􌅟󠀀􊁏󿓼􌾰񐜆􎁰𰤃􋿮􀘄𚀯󰜌􉁠򐄀󾿟󰜄􍿿󿷸𨽏񎛬𡄮򠏽󱀰𐓪󼾠𠗵􆃀򐘀􉿟󟟿𜂾򽳻􋃁񀀈󿽢񀃯𑿍𰏰􈾿𯛳􇸐📹􍾰򝀆󩁮󰓴􃾰𱃱󴀯򐯩󬼯󐇟􋿠񐿪􏺍񭏏󾁡򀰔𾸼􀷽𛉭񾇷𔁮𿟶𗆍𱟫􂈟𞄚􈿒񼿐🂏󏃩𕄐򓇏𒌏􎗩󲿠񎛞󺂏򾻿🵐񡋥󪽿𾋱􁂍𐬋󻽞򟰅􄷾󽀈􉌟󠛶󮄯󠷵𖀿󂧩𭁽񍇨󾃏󎛨𒺐򠗯𡃐􎻥󲽒󎐓𐾯򠻾􉾱񀀇𒂰󰟹󾻐񐐞𑄰񏔅󿹀񀗮􍻡𡧹𣺰󐛠􍿏򯷹𕃡򱓶􈾀󏬎󦃿򠘌󽁢񟣮􇀰񿼥󸃟񟸕􉿐񎤡󫁏򯜄􉺞򠬉𓃮󿴈𩸞󐀅𕿿􏃾􇃠񯌅𓿯󁀁𞾀󐗿󿂞󿨀􆿟񿄉􍁿񰜂􉾯񀛽𓽿򁃷𘿰񐫰󿂯򀣫𘿀󡏿󶀏󐌒𠼰񐈀􄁰񏧾𗼠𾰆𖿠𠨘𙂯򿰁􍀁󏣹􊁐򐈐􃾐򎠍𑾐𿫾𕆠𰔃𑀠𿳶𘀏󯠂􍿠󟴃𕾰𠟺𔁟🨆𙁏󐄅􌄟󐃾􁁯򀘃􊹰񿿷󢁟󮻦𞂎󟯿𙽭򟻙􇀠񀋸􍂏񠔀𒀏񀔄􃅠𐛽𩺞󠀓🁮񮷸𔁀󰜡𖾒񎏴𣅭󯣴𜃀򿏝􌄽򀓷􅹏񰼎𧇏񿟺𣿏򽔎𔂐󞧻𺿭򰠈𚉑򍻾󮀀󰈌𜊑󰌎􋽐򞧬􅁐󟄃󰿮󡘮󼀏󐘇􊻿񏄈􁿠񿻾􎁀򾷶𓃟󿐄􈼐򏷸􄆏󟔀􇄏􀌆􍿐񿿳𐁿􀘃𔄎󟔓𖀏񯐅𚀀񀴃􎀡􀧼𖂏󀰂𐾡򰛽􋺀򐄇􊃠𰜀𘂰󰋾􋀯󠐆𓁑𿠇𖹱𐗿𒂐𰓝􅀏򡀈􎄟񠜇𔄞񟼃􊿐񠇿𑁐񿷻􈿀񐘁􎀏󿫾𗂯􏜂􍀠𐀂𓀰񎿖􉼞󐘉󶀿򠼃􂀽󟨅𓁀🸆𕾿󰀈􎄿󯬎𙁟􂿦𑄀𐨃󴻏刘𝃯򑧶𨾠󀴦󻽐񟀀𧁎𰴙󯂟񏫜􃁑𿬠􎀿񠃻􍶑򑛺󿹿񁣶󵂰󑯬􁷾񾈀𑂁𠿝𭷠񀗻𧼎􏰤𓾠󯐍􄉾񐄂􋃟󿻲𗺀𿏺𔂐𿀂𗼯򏠎􉻠򠏲𝁯񯠅􍾠򯬍𒁀񯤀𖀟𯀁𝂀󏴃󸿑񟔁􁾠𰨋􌺯􀔂󩻠󀋻𑄠􀓽𒻭𿿬𕁰󟠄𚀰󰴆𐃐񎠆𕾏𾨀𛺿򟻟𒿰򿴀𩾡򟄀􅂏񐈅􅀐󯐎􎁏􀈆􎾐𯰇𛽿򀋴􍀰񰏽􅀏񑓺𐀮󠠁𝁎򠌄𒺑򰣯􌂯󞛿􆸯🌇󲾠񏰅𘀠񏛻􋃐񯗛𒾏򀇶􉅟񾘃𭆠𰜄󶆟񽸆𮄞񟻩􁼀󞳺󼷓🯱􈼰󝜇󼺟񿄁𓅢򏗺􈼐񒧟𠺯𐗠􌌀𝛰􆃡񝛭󦿏􎻹󾂂󐳟𓁏򀃾􉷠򯋳􆸮򏫾𺼟󐌇􎿾򯣶𕽐𰌁􅻿󏿺􊁿򐟩𙼏󏧵􄼱𐇿􉽠𯿸􎿠񯳺􄼠񠔇𗿠񞫵𖽰򾸂􋂡𰋨𐾿󠗰𕃟񰌂𖄿񿬆𕀎󀔃􌾰򑋾𔾠񐈏􉅏򀓸𖿰򐃹𚽏򯻺𙁐񀿺𔁐񁔁𕂏񒗽🂀񾇽𝆰񿿮𗀀𰘈󿽀􏯦􌼰񐤇􁽯󰟽𛁐🸊󥀀󟿟𠃀󀻷𕿏􏨕𜀀𠻮𝁍󠻮𓿀񁓸􏀯񰏽𐂐𐓰𢀐𐼏􌀿󐓶􏇟򰟻􋻀𐠀􋂏󠠪􊀠𐄅𕿟󯏸􏽐򀫩􊿯󐜔🁯񏬅𑿯󰏮􄺞􏣽󫉯󀃵􇾀򿗾𻾝􀫸􃀏󀳾􋁿񯬆􍾟򑌃􌄰𰜀𕻏𐳶𛂮󰟽􄀰􏣷𑀏򯿶𓾟򿻨󭃿􏬃􄁠񀛻𓾏󏗼􊽠󀄈𕀰𰿷󽼞񟳸🽯񠔂􎺱󮔔󿄠򑐂􊼏󏔕󶂿󟤏􇁰𿘉􀀿򠇻􎀏򐴆𢈟񏐈􋸑𐜎𝺯􍘣𞅠򡠂🆿񁸏𯃁𿴌🃠𡧽𡂱򁷽𣿐򠀇𧂀񁜄𓻑𰤅𢾿𾈗􎿱򽼕𬇰񐌌􇿯𾓫󿂝󰌔𒂏󑃺🅯󐃽􅂯򠟼􀀿𐋶󟿟񀤂􍀠򟳤􄂐򯸄􍹱򟈈􊀂🻼𪀏󿨄􎁀𯯻􊃠𞏿󾿀񿷭󼁐򿄒􇿿򿧚𛂏򑋺𡈠񏜇􎀯𰨃𓼰󏈀􇸠񐠍􍿟򰗿𠺀𐄈􄾠񏠂𕁀򰔂𑀠򟯼􈀀􏌈󽿯󐟾􈿀񑗺􈼿􀜀􏽿󯰃􈃀󏬌􏿠󐰄􈁞􏜇𙁐🧷󨻿󎼍𴽍򰄄􋁎󐷽󶸏󿨅􁀏󿷴􌿟򟨆􁾡󏧽𚂀𠋵𑁰𯿸􍿠񐃺􌼟􀗿􏾿󠇷𗁟󿓙𚿿􏨈􍁀񀈇􊽀񏷸𑁏􏛻𑿐񀠌􂀰񀤉􏃿󠟼󾻟󠟺𗿰𰃷𴄂򏸅􍿐򏬃􈾯󟰈􏂏󎠃𕅾􎣫𛿠󑐊󥈿񾗿𤂑񯼚􍽰򟌃𛽮񞷶𦃯񾯬𙄎󏿶􋷡𠔖񀻀񁃵𼾁񑰑𱽑񁃷𨵞񟫜􀄠󝜊􇿠򟨛𒴿񱀎􁴎󎴊􄽭񏳿󼈿𾫒󾅀񯛹𠿏򟿬􊀠򰠃𗃠򒄎󽂐𰈔𤅐򠐦􍃏񐓯􊽟󯳰𘃎􀯻􇀐񰤏𞽯󠧥𥿐򾰃󽀿󎈇􌼝􁋷𲁾򀌉󹃟󞻽𐹡𐌅𽄀􀏤𔽠񾧱󳃰𐰇􄀏𯯾󡿿񑋼𔀠𿳿􈀀󏷾􃾱𿨆􊻟𐄌𗿟󯰍􌿠𠘄􀄐򍻿􃀰󿘃􁾱𯌅􈿿󯣭𗀀𠰌🄿𿜆􌃏򍨏𙼠񯨄􊹰񰰉𐿰󿸇𔻿򿴁􋿯󠄆󾀀􀔈𓀰򯐃𕿑𰀅􉽰刁􇾐񯫯􋽀񿤅􃾯󟠆􏁁񐄇􏾰񁀊𐀏𰀈𕾟󿣹𝻯𿛯󲾱񿻽𒿯𐏜􌺯󟸀􆿐񿔈𗁿󮨅􊿞򿘂𛂀𐈁􏄐𠠄􉿯刟𐂀񀏾𕽰󯫸𖁠񟄉𓀐𰌀𖀠𿬋𔽀🧺𒀏󀌈𔿟󏤁𑁿󠓺𜿰񰜆󩶏󍷽𘂐񀔀󦃰󯓻𔀀򐄅􄀯󠄃𘁰􎃾􉃟󠏾􊽯󭗺𔂿򐠀𗀱򿄍𖽟󐇧𝽀򀟱󹃠𐨄􉿠򰼈􉿟󿨑𕺰𾨇𘀿󟗽𙁿򿠆𘾀򀠍􎊒񯷪􇿰񰐓􃿟􀛲􍾐🫺􋂰񯠃𔀯񰫙􏿟􎿵􍀐򯸅𖿰񀌁𖿠𡛾𓽿󿯱𔽞󯌀𗆟𿻾𕂏󯛶􋿯􏼀𜀰񏻸𔅠񰷾󼽠򀸃􌽾󀟿􅼡􁗿𳾠🬂􂂰񾨗􌽟򿇲𒼏𿳾􅽰🣽󿽰񀰍𓿿􏫺􍂟񿻸􎀟򏫲􌿐󰀌𚿟򀐃𖀠𠐊𜁏򟳾􌀀񐗻􌾯񯰅􌿿􀇼𓂐򏐁𐀯򰰑𛿀򞟥𛴀𠤉𘀯󝟹󫿐𰌊𚽰𰌊𐀀𠔌𢷿􀀏􏀀򟷻􍹯𡄅􃂀񀐃𩼟󯰀𔂏񰼉􍂍󮌕𙂰򿯸𘀠򰋶𕻠󿻢𕻠򱘇𓸰򰼊􍽿󐃶𫀰􀘠𚃏󾻿𛀠񾰇𜺟󯣽𚾿򟔏𒀰􏰁𑀠񏷸𞼞󟷱𕻿󠛵𗂐𯻯𔃯󀫹𗼮󰻹󾀐𯴙􇼟𠟶𐁐🳼𚃿󱜃𞾰𑄆􌃠򯇷􌁐🛻􄸠🷵𞉿󏻿􎼠򏐃􀾞񰋺􊾿􀛽𛂐񿋷𔼮󠸀𐿀󠰉􃾰񿜌􁾿񰔇􅾭򰀃􍿟񑃹􉾰򿸃􀿯󀿹𝽯􀃸𘿿󏣺􏽠񯻵𓿏󰀀􊀐𿨃𑃞󟬁𚃁򠜖𘂠𰟷􌄀򞣼𑀏򰫽𘿀򟐂𞀯󏗽𕿑񱄋􍽏𰟡􃃑񎸁𛀐𝧽􏁠𒟶󭅀󠄄󲅑󐠅𑽰򑌒􎀟򐃨𘃭󠳭𐅯🳡𛄐񾫧𑂟󏌈𮾾󰿬󠹠𱬍𚾭𰀚􈾏󰤁󻻠󐣹𤿠򯤞𚿟󀟴𑁟􏯲𐂯񰔏𐁿󀠚𒃯󯳴􂂏𿠊􎾡󏠆􁁏􏧶𓿠𠻹𛆐𐇲􆃑𰬂􇻿󰈒􎽿񎛕􍿟򏓬􍿰🫰𘺠򯇰􀀏򏟷􌿿񀔆􎿞󰫷􏂟򏰇𖾟󯠃𐀐󠏷􏿰𐃿𘾀񿤁𕃀򾸇􌀀񝐁􍿀񠠉𖾏򏴆􋀯򯼑􍀟󯛼󾀀🯶􊁐𠐃􆽰𐗳󤽠󀔐􍀀򟼗𒻐񞼆􎀠𐐉𔂰𯟽𙁝򰗹𔾿񠃱􄁏󏿽􍁰񟘌𓺀񠴊􍀟󾿻􊿟񿓬𗿟򐟸􇀀񠄀􆾿򰋾󻿯󟴄􏾰󐀄􃀟񰄘􊁟򯛺󸹟񿟲𓾟󏟹󷂡𰗾𜀠𿳵𘂏󟬉􋄟󱟹𜼿𐇶􃂟񟏿􎁯񐇿􆾞󏧼󮿾򐗻􌼞󰈁􏀞󏇽􍁮󿫱􀺰􀣻􍇟󏴃󳾠󾗮􈺿𿻼𝀁󎿦𗃟򏘔𚃮󟯪𒹏򍷱𶽞󿀄􊅎񏧰􎀀𿯩􃄏򰴉󾸀􁸇𒿏𮼓􁃰󏠄󼿏󐔔𐀐􀏺󺈑𰠀𑆏󠀈􏀠񏨎􆀐𐴋󷼯񾇱𬅐󞷾􍇱𾇪􆾯􂀍󵀡񮐎􈼁󐣭🽿񟔃󦅰𯷹􂂐𠻬𥀯󀓼𜀰񐄁􍿀񠌈􍀠򀏗􎃐񀄎􋂯󀈊􍁯𠔋􊿿􏸅𖿐򏫼𓾰😁𕁯񰈋𓾰򿰇􋿰򀄃𓀿󞻒𒻐򟠃􆃀𰤂𩂿𿸊􎿠𐈉𑂯󐗽􎄀🨀𐀀񯇵􍁟󯀊􌀠񏠈𒁀񀏺𜁿򀤃𠀯񟷽𢀯򿷽𒁯򐃾􍿠𿫮􋿟񀄈𘼐󠧹􉂠🻹􄾀🫺􃃎𰤂𝀏􏨟𜴟򰌆𙿠񠨇𒿐򱟻𘁠󏯾𕁐𿷸𓿯򀟺𓀯󿨄𖼐𐋿􌾠򀤄􆿏򏣐𖀟񰌃􍽿󠌄􎿏󰈀𓀀񠄃𔿠񠄉𓃏󏸃𓿠񏳻𐂏򁓼𐿏򠏾󦼐񟯼𓀿󐄂􉾠🴆𖁰𿄁􋃞󯈃󶾏񿻸󭼎󿘅􄴝󡴍󻼾񮣵󵾱𡓘𸈿滋􄾮󟓬󟼱񟿡𞽠󱤇􂄯󑓨􅼏򞓪𥴭򟋾𲈭򏴄󪾯򯼑𖹮򲠰𔾐񿸉󠊞򞰃󵹼􍄓􀁮󏏵𒽐򮸁􀅟򀛽􈼟򾇳𘽯񮗵􃅞󯘋𔀮􎬃𐅐𮓶󼾍򰌄𒁟􏐅𙹠󑻩􉿾򯧿𕻯򒿱󿾏󏣵񁅀󞃳󭀏񿈤􁷿󟛶󽀲񯃴󷽰񾼀𬽐𿼇𓾯󐔀𔾏񠔁􍀿򿴁𐃀𯼇􍂯󐸂􍁽򰠂𘀠𰏾𚁟􀫹􈀠򯣹𑀯󯰃􋿐񏨆􍁿󀋩🿟􀳱𛂀򏴆𐂐񑰍󮀟刕􎾯󟨁􎁀򐗺􊼀񿣳􇀟󟃸𚀏򟘋𗿯󯴁􎀐񐇿􃾯󰰉𠀎󽈂𜃟􀓺𚿯󐇺𕿏򯿴𐁟򠴃􇾠򐇵􋁐񟴇􎿐򀛲􀂍񰌁𙀏󀋞𙷿󠃾𕾿󀨂𔿰𑋽􎄰𿷻𒿏󏨄􉃏򠏾􋁰𿰈𐺿󁀅􌂿񿳾𔾯􏠒􆽿􏷾􎁯󏬁𔾠𰟿􏀠𿫽􌾐񏻻𛀠🫾􍾯󐈁􅴐𿨋𐿐񏻻󢂎𠘃𕀿󯟻􈀠󠏸𗁐󝐅􎂐򟻹𘿯󀌄𖿐𠈅􎿭񏜂􎀐񀴓𓀐񟤅󣀰󀀀𕂀𰌊𑿏󯰀􏀟򰠉𔁰񎿽􏀰󿸀𕀍􀣼𓹀򿴒𕿐𿧾𗀟򭄉􊁐򰌂𙽟󠬆𔿟󰷸𔁟򯰂􌺿򰧹󽀐𰃼􉁏󒈊󾾿󰫶􅀐񠔂󿴟󰀖𖂠񰗿𒁐񏜂􎀾󟴀􅂀򏿹𙁐𞼂􌂟󐀆𐀟񟠈󿿏󀈃𛾲𯌛􄿐򀌅𒂡񰘅𐄟򀰇𬿀𿤉􆿠򯣾􈾯󰄂􍀠񿿯􊂯󀃾􌁿򰴆𐁐򟷼𕿀𰐃􍀏󐀄𕁠󠓽𓀠𠠃𚀠񀓾𖁰񠛿􊾯򎌣𙿐󐘂𔂀򂔍􍿏􏿽𙾀𯏿􋿏􀧾􌴯􀧺􋄟󁈈𚃰񿰊𓿀򟰅󦿠򐄃𑃀􁈅􍾐􍿻𠻰𰜃𑿐񀄆􀾿򰯺􉁟󠜄𕾐󠜃𘁠𿻾𞄏󰫮󻀭󿣺𔀁𠗙𓻰񏻿𐀟򐃶𓀀𠓴𗁮򿴂􏾀񿧼􋾯񯐆𓿏󟸉𖾐򟘋𖂯򯨄𡃟񿤃􊁁񯴏􍂀󐃾𑀰񿨋󹀟󎻼𔿯򏴚𝿿򰀆􍇏񯸈𒹰𯄌􇿀򐈄󨄂񐇳𗂰𰜈𧽟󐌉􉂰򏏻𝿯󿠁𕀰󠃾􀿐򯤂􇿿󰇾𑀿󠌎𕂀񟐊󣾏󀛿𑂠񠏾􍂟񐤆􍁀𰗿􍂠󠗽𜿏󟬆􅀱񀠃𐿝󠸋𢂟󯰄𓾠𮌅𚀯󰃵𑿟򐟽􍁰󯷒𛃠񟴏􉄟󠌈􎁟󰗸𞿐𑋼􌀰𑠌𩀐񯯺🶀𰋹􋀠񠐇𝀰󯼊􍀿󀈎𒾐𐧥𠁀򰘉􌂯󠓼𐁮򞇽𒁟􏳼􍁝􁌬𘿟󐜀􈁰򏣸􏾏򐏹𜀐񿣽𖾾􎸄􌿏󿼁􄿯󠀞𙾐񯨂􏿰񯷹󾿭񠔌𜿀󰀇𒁏򿳽􋼐𿔄􍽟󟧶􆁱񐃳𐀱񠃼􅾰񑀍􉸀񿌁𗀟󎬀􂽯󀀇𐃰񰏵􅀰񐀅􌵰𰈆􎂐𯗲􉾏򟗼𕀿󠏺𛿐󯳽􋁟򟴆𘀀򢗺􏽐񰟽􎀏򯧾𛿀񐬃􎿟󠃾􈁀򠬉𔀀򀜈󹀠򀤐󴾭󟜆􎿰􀋦􍵿򀏷􊁰𯸄􎀠𐓽𖽭򰇽𗾞󟯨𙁯򡌊􉀰🯴􏽯񀗸𖿮󀯸𙁿󯷻𝀡򀛹􏾐򯷽𘂟򰏫𚁏𿬉𛿠򎸌𝀿󠘌󶁯𯯰𲽰񟷺􊽰񿐂􁻐􀃺𑀐񏧻𙁿򿛸􃀠򞬃𗼯󰃹󷀠򾻩𣉿򠬁􃀟񿌂󱿾󏳺𗻯񟿹𛂞񞴎𛀐򏧼􌾠򀓿􇿰󰔃􈀡񏓢􀾿🰊􍀠𿟪􉊱𿐭􄂠🴁􈂿򠄎􆁮񰜐􍀮򯳮𐂠򏧴􍃀򠨂𘀮򡬍􉂯򾼅𛼰񀸯𕾀󢐍𙂱𑌇􋺒񿗙𜂏󱫰𦆰󯈱𧀮񐀈􃼯񾳡𢻒򰨇􌄿􎤋󷿞򯬙󪊰𞤔􏼡􎠥􈇮𿼔󥅟񿇳􅽿񟀂𣁐𐄅𚽐𐃶􏀟󰀂𐿠򠛻􁿀񐇺􋾰񟣾𘿞𰇻𕾰񐃹𘁠񐗵𓂠󾸁􍀠򏬋𔀰򐐂𕁐𯰁𜁐񞫸𑁏󿨅􊀿􁣹𘿟񀨀􍿀𿸈𔀏򐘈𚻰񟼐𐾟󿠋􂂑񑛪𒾀񟜃󤀠󐇿􉽐󟐎􉀀􃄉𑄰𑃶𓿠𿔂􎾿󯀔𝽀񀧻􏂏󯻾𒀠𡟳𶽀񐀡󦼍􀓻𜃏񟴝􄉿󡃷􎾿𿈈􄾯󯠄𥿮󯨄􏿰𰈂𗁟񰸇􌀰𣴞𔈀񡀈𕁐򿫹􍿀񠐏􌂯󟬆𐾰򏣹𑿯򿸃􋿠𿴃􃾀󐗼𖂠񏸋􊂯󟿽󮀐񮜂𑽯󿤃󤿭򟸉󻿰𿧸𖾀񀀎􍁿񮈁󴌍򀳡󤹏񾸪􆽠󁓦𽽮򞠏󧽾񝳣􃷌􎫭𢺽􏇠􂶽󎸑􀅬􏯪𣆁񮗱󵀾񑿔𩁑򯿑𾁍􍿗𦾱񞄗󦺾󟇩󿃭󲰗󹈞򍠟􁅿󍧴󨌞󿏮󼀰霣𗸯󠨓􎌂򯐈􂺠𿘒􏶰𿘄󴆮񾻹󭻀񮀟𝾐񞿮􏽯󀰊􋀏󠘇􋻟򠷿󲿮􏐀𜂯􏄂󰼁񡐀𐀀񐏽󼽞󞘝𠂯񮜉􉻀񎠁󿿀򀐔𧽀񿷻𒿠󿰁􍁯򏨂𑀠򐠊􉂰󠘄𘁏󟯸𒃯󿸁𗿰񰀊𗿠񐏴𐀐𿓻𓀰𠄃􏾠򟠌𑂀򟳩𛂯󟜙􎽀󏠁𐁠򰠈󮿟󰇸𓁐񠋼𕀀󿿹𒵠🤆𒁀񮬃􋀰󑗱𒽯򠐂󡃠𰬂𚽯󟈈􈀟򮌍𓆯󰳽􆿰󀏾𕂿󎐒𗾀𰯽𗂀򰜄𑾐񠳽􂂏󏯵󯀀񰔂𢂿󠄍󻁠𑃭𒀞򿷳􍾠🿼𥾎𰀁􋾟󐀃𒽟򐔇􋂐񏬍􋹀𠜅􋂯򯟸𐁏􏫢𑀿󀈃𔽰񀃸𔁯󰄍􊀀𰏺􇾰򏬌􏂰𐔊𐻠񟜀󟂠𯿷𐀠񀳹󡀍󿔊󽾯򰓺􊿠򟻼􋁐񠇹𖿀򐳶𡀠򞳴􂾰򠈃􎀏􏏽𜁰򐔅􇂯󀔑󤾏􀈅𑀠𐛻𐿠𿗿𓻰𯴈𐿠𐃿𐀐󿻿𓀑𿴉􎺍🣲􎾰񟔊𐇰򽌂􊀀񠠁𕽿򠘃􎀰񯫭𗀰򐈄𓻱𿰃𣄏񰗹𓻰򏰒􌾰𱗲𐀱𿗸􌹱𐤄𒀀򠃻𔿀򐄓𖺱񐣹𓄀𠫽𝂏󀓶𔅏󮏽𘁮򠿾󨁏􀐈􍂱򟟚𓀮󐨇󰽯󯛯𛂠𰔐󻁠𠧺𕂀𠌍􋁀򰌂𓿐𰃴𖂯򐛾𐽰񰔄𑾰񠟽𐀠񰗹𑿠頋􎀐򟤁𗾿􀓸𓁏󏜃𐾯󿧸􈾿󿯺𜶀񐄇𓾏񽄍󿿰󞀂𓀏󿴆􌿁🸀􍵠𰣺𗁠𡋾􆻐񏬀𕿠򀴊󱽐򠸁􌁐񠀏𘾠񱴃𘁏􏯿𘃏󰋽𒾠𠷤􉁐񀃸𔿠򐔅𞿿􀄄󦁐񠧘􄁁򀏽􉿐󏷥𑾀񟳯􎁐񐬁𖃏􏼂􎁡𐋻􎁐񠃾𛃰񐘃􂾯󰓸𔃠􀓹􏆯򰰌𝾐🰍𢀰􀐅𚁰򰨄𒀱𰫲𙂟򠔉𡂿𰯳𙽐𰀔􎶯򐧺󧃟󾈁𔂠𐈋󹿰󠈉􀾠񎗸􈁯񐬇􊅏󁌊𐿐򐠁􈿰󰟶𚀐񰈇𔾠𐧾􋿟󠏷􊽯󏷰􄁠𱇽􊽿󯨅𘿐𯸆𕿀𐗸􎽮򿔃𓂐񟼂𕿁򟳻𕇍󠋳􁂏򰀋􈀯񏏸𙹿򠈆􎻰򞿷􆽠񀋞􎿐𐌇􈂯򟛨􁻏󐏺􍀰򮷰􎁰򏬊𒀿򠧿𕇿󠗸𓃐񀰅𗀰񠗾𗀍򀃿𞂐񰜅􉁠񠛽𛽐𑇾𘀎򞄎󩁐񏗺𚀁󟳗𕀐񀄃𖁠𿨅􎂀񀗽𠀰𰠂𚁯󠘌􋀐󯓳𕀯𿫸𕽯󐄙􋄏򱇽𓂯𠸉􃿐𰌊𞃿󠨇𡃮󱤂􋀀񐤈􀃰񁇻𐿀򿸓𐂯򭠌𚀯򠄂𓻁񀇶𐿐򎻽𒶟򿓼󳀯򯰑􌹠𰋪𦄿򑇱𥂮򟰅􂀐򏐔𕽠𱄀𕅾󯔗𗀠𰼅􇆠򂄈𓂀򐘋𘺱򯸍🽰򢿸􉾁𯏼𚽠􏔅󻁡𰔣𑀾󐘐񀿑𐧣𩅀񿫹𚀿🯶𢈡񁠊𣂯󏻵􈂏𿟒􋅾󑀃𬃐򾿴󵸏񡋪𕻀󍷳􂾁񏜂𞼝򰌗􍻯𮈂𓀐񀼈󺽰򐗶𚃀𞳧󣆐𱟿􏾮򀔓􀁐󟸜𘃿򏔓􋺱𯯫􉽰򮓐􆾁򑈁􌽾򀇲𐿏󯼃􇂯􏿺􈁀񠈃􈿑򯘁􊁏򿤆𐀀񯷵𢾿򿌆𓾠🫿𔾯󯠃𐁐🸀𖁯󰤃􃾿񏷸􍾾􏐄􈿢񯿳𐃟󠓻􊂿񲠇𚂯󀛺𘀯򏣽𖂀񏏹𐽠󯯩𚽀𮿵𓻑򟈄􆽮򑻺𙾠𮻷󶽯𿬐􁾱𞔆􍹟🇩􌽟򀛨𞼐􀣻􂾰🣻􂽍󿠇􈀏󍋺􈿯񾏺𯶏󏠍􋾞󀈃𝿎󿓶𰻡𠃭𒺟򏣞𡾐𐇹􈁐򠬆􏁑𐜁𗾰񠛰𐽰򯧻􉿀򠈀􋿏򠓻󾀠𰈁𖀏􀛷􍿿󏴃􏿐򀧶􂿐𰏱𕁯񿴖􂀏򮯾􏽏򠧷𖁏󡧲𪿐񠈅􎾿󰐀􏿟󐟴􏁯󏰃􋾿򾴑􌁠񾬟󷾏󮧻🽐󐗾􀿐𠏹𓿯𑏴􀸟񟜉􉼏񟳲􈁡🰇𕿯򠸅􆂿򟧶􉿐񏃴󼼰򟛷󰾝󟜉𓄏򐐃􊾀沿𒾠󟘀𙄀🈇􏽁񏯼󸃀񯘋𐼿𾸋􈀀🼉𘼐򐔘𗃟񀧸􆿟񿨑􈃠񯰌􋀠🨂􌼟򲔅􇀟򐌞𔀏򯼒𙀯򠐋𑇐򀤑􁾰񭳷􇇐񞿹󮅾󯐀􊄏񿛰𐀀򱌀𢂱򑗺𗂰𠏺􁼰񠳿􂁐刐􍿟򏟻􂄏列􆁟􏿻𹽏񰤀𓾯󏓻𚂀򰐆𘀟򰇽𓾐𱳿𑂟􀀁𕾿򰛺𛅎񰤕𤀠𠴁𓉯󱀇􍀯󐠆􈿀𐳾𓾿񑠓􊿎򀐂􎆐񟘂󿾠񐛸𒀠򍻹𑁟򯨅􁄰󿿷􉆑󿄃􅆐𰀀􇀐񯯳𤂰𠯱𒄿󠠆𔀟󐻫𠀟󎋾𙅲񀫮󽁯􁗸􋾰󑏤𚀯񰨃󻼞񿠙𣀟􀔟𖿀򰯺𐿮󿐙􆼏󁘃􊄟򐔡􅃟󰤐􏹐򟃫𔼯􎓽𩃰𿫷𐀀򀬅𘉀񿟸􉿠񀜇𤂟򟠇𛁟򀼌𓽠𾨎𤺱񠋸􊾁񏠖𧿟󠃴𖆯򿜖𑾐򠓲󲿟󟣰𚃏򡄅􆃮􎳽􋼐񀔄𫼯񠀄􍂯󯼗𐿟񽬍􄿟򡔃𗃰򠈌𐻠𠻳𚽠񁄃􌃿󀬉􋼰򠠏󾿐􁘅󬿁󰜈𨀁򐟲𞽰𐃰𛿐񯣤􄅂𰜍􊀟񯿺𢄟򐛬􈀟񀠌𑹰񟻮󷀰󁓬𜂏򞣞󺿐󮸊󼹿򐇸𕺟󟧹󸃀񁈔𺾰𠨀􌀠􏿼􋃁𿟱𒌏񐀀󼸐򁬍𖃿񢸂􌼰񎳷𔻯񡃣􆄏󐇹􂺭󠫺𕿟񯻻􅼐󁏸􈀠򏸀𛁡񯰂􊀀񯯾𓾟󯯾􄁐񏷽􍁯󏨅𔿿񏯹􊁐𠗹􊾯򯧸🀰󀌄𐿝𐀃𘾏󯔍􊽏󰌋𖅯򾤈􇾏󟯺􎄏񠴄𘂐񐏝𕾰򟯷􊀯􁃺𜁯򰔀𙿏򿠁🽐򠌅𔆿􀘀𜻐𰐂𕁯󐈆𐀀񐌃􊾰񀘀𜽐𯷼𕀏󰯻𒿀򰟿􋀑𽸀𓃀𯛿􎁱񏘛𔺠񐇼𒾐񏿼𑃀񿼀𤿿󮠌􍀐񯓰󼺀񰘃􊿡𰠎􍁱󀐒􋻿񠼈􌽿𿜂𚽡湮🿯򟯿󾉠򟟾󿃢𰋺􋃀񠠊󼁱񏧫🁱𲌍𘅾􏔟􊁿򾜅𝀏򿄖􆽏񏘈􊅁񡄎𬊯򰔏𓿏􀀁𒂟򀘍𞿠󠃼𛽰🰏𢃐񐄐𓁰񏋵𒅀򀔇𛀀𐬋􍂐򰗻􉀰򐄋􌃐𰔔􅂐𐄀􈃏򠋜􄅐򀗽𓁯󠫭􏅿򯠁𑂐񯫺􍀐񰼁􇃿󏷷𞻠񟿵􅹯󡜆􋅰🌑􌷟񀷹󶹟񟌃􈻾򯬗􏾰񏬊􆾀𮟸􆾝򮼑𤽾􏈆󶻢񟬄󴄎󿨈󿁿񰔊𓄟𐯼􅁀򐿧􂽠򠫴󳃟򁗯􏾰򰏵𝁟򯯮𪺠🣸𠻃𯻱󺂡📶𒀎񁰄𡃂󲔒􋉐򞸪􋴂𿻠𩈿񀸃𮶟򒼰󽉿󁋟􌅡򏄥𳂱񐰉󾊂򿏹􀉝񰋜𼾰򏌁񁾏񏟯􊽁𐃩𗼱򏫿𧆀󰃻𑂾󯴄􍃐𰏯󿄾󀣳𞽀󏈐􅻱񠤄𘷁񰣪𡹰󀜛􎂠󡈉𤁱򟐌𓽟𐧽󻁯񟷮𙾑񏬋𜁟񠌊􂽟󿬀󾃿񿴂𦿰񿓝𛁏񠜐􎼠񿔐𥀟򯷾􋁟򯠏𩃽񁔅𐽂񓇺𘿐򟤎􍾎󠌅𒻂􎷬𝺮񢛥𪁀򰇸􆽿󀼍𕺯󰴄􋁞󱘛𔹯𞫳𐁂񎿮𢀟󠠪𒸿𐠁󺺿򰘊󰅠򎧷􎻮󱠁􄿠򐸃𐇰񀌉􋾰𠛻𙾿򿬀𓀯󠬇𐿀񀣼𚁀񀌇𘂀𮟾𐃰񟳽𑾠򰔆􍀿󀻼􎀰🨂􈁏󠃿𚿏􀋾𪂠򀏫𓿱򐃰􉿐󯫯􇿟򿋺𗀐🯽􉃠񟴃􉀭󠈅􅿰򠐉􆂏򐌖󻆐򐈔𑇠󟬆𙂰𠘋𑀀𐤫𞁡򰸇􆄐񀸁𞁰񟃿􌿐𐿭􉀰򀴏𦂏󠄑𝊠񿤂󩼟󲘊􏾏𐌀􃿠󏫽𜂰󟀓𐼿񿴑􉃏󠰋𑿏󠣶𝿏󠀇􊀠򟰂𘀽󀋽􍀏󰄋􍂠񿏸𦿠򯐁􎀰򰯽𗁯󏧻𖽯󰃵􈁟󠔎􌽰񀈇𚀐񿣽𒹞񯧧𞾿򯸅𖶡𽼁󾽀񰃿􋿿󿨀􉿐񠠍𕁯󰋽􎼏𱷹􂼿􀌊􍁠𠬌𐽑𠰃􄿏𠰆􉈿󰤧𑾏񰫻𠁐򰨄𙁰󐀀􊂠🋶𜁁𿳾𑂀񂤄􊿎󂌈󨿠󐌀􎀿󐨎􍄿󰇽𔾯򐿵𐁿򿠄􎾯򐓷􊻀񯴇𙁏􏰈􇿰𐏲𓃏񿔋𑼯򿟻󽾂񏣽􃿐򯫿𝾀񟗹𒿐񏯻𐿐𐔂􋿠󐀃𐀐𠓕𓀟򿓱󼁰񯜀􏁏􀤃𩃿񮼆𒿠񠇼𗀯򿣽􆅟󀤄𒃟󠏪𱾾򰔎𔀠󯛸󮄿󀀐𭃟񠸇𗀯򱟮🋀🠍𞃡򀿻𗄰󿴕􇀯𐏿𠃑𡐕𓃀🸍𮃏󀨌𩂏򏔊􈿡󀟶𚁏󁤁𠁞󯯿𜾠񁓻􎂯󀤅􎽠򟐃􆼀򰗡𕂿򯌈􏼿󠟿􇀏􏬈𜽞򠬡𓀞򯜎𑿐񿐅𖃀𿓾𗿐󟧹􁁐򯸈󿂀񰠂𑹏򏬀󧶞󐼒􊿰𰈌􈼏񱋲󧁿󯸀􁽐򀇺𛀯󁀀􁉿򀧮𜻁𿄱𠅁񟏭𓿝𱠙􇼢񽷠𡂭󾛩􁶲񰫛𜁞󏫭􄴲򀐖𫃎󿳜􉁰򢀨𷼂𿃸􏄮񿋹𞿮󞇰󷻟􀠛􎿐󏇴􆽱񞧜􅹀󱜗􋄀򀐔􈽀񯧾􏉐񿯯𤄏򑣽🽏󑄄𭿟𠓸🁰𾴆🾱𠸀𓃐󠌃󾾎򿿯𜃿򏿵𣀱􁘱𚂎񑿱𞊠𝫭􎀮򐸃􎿰𽧪􌼞񑤂􈂰򟇻𓹐𐨁𑿰񏇧𠁏󑇴𖁑𮏮𚼟󀀄􌻰򐓠𛄡𯘂􌼠𠛰󾺰񯰊𤾯󰠇𚿿򟳻􂾰򠃼􋾐󯤔𗾠񐜏􉁀񟣝𕃀򡏠𘺿򯌁𛀯򏘏𗀠򿸇𗽀򠟼𖁀𠇽𓀯󀛶􊾏𿫶𑿐񟗾𖾠񟜉𥾠𠘃𜀀𯔀𐾠񑯷𘼰𿨄𓿐𯿸􃾏󐳲􍀟񏬁𔀯􏰃𚀰񟸀󹾐𐌕󶾲򀫽𒿀򏻫𓻏󾿱𕿐񟬀𔿯󏟷􏁍􏴈􏁯󏻷𔅟󾬄􊃐񰀂𖿰񿇼𣁿􀇽􎁰򟷳􈾲󐟹􊄏󱐇𙀟󠄁𠿐񐜄𗁯𠼅𔿠򟴁𕼱𐌇𤄡򱧻𘾠񀈃󷽢𠀠𔿠󐠄𓄀🴖􊀐򮼈");
static const Tensor<96,64> layer1(U"󒬁򻶕󤫳󙁾񿯊򬮄񌅬񻮽񔓁𳳳󃮛󯼌򛯄񻈠񍥓󻤽𐗽𳴕𛡣󕨢𠏬𭊔񍦙󲺽󤇛𛴃𨪃󫼭񾯚򾫢񍫚񫎻𦊅󓥬𯵃򥸤򕯒򄼢󍏁񓈽󵐐򓴂󖩻󭶌𴏚􀠒󍑶󀆾򊕬򛴔󄈳󱯻򹯗򆨅󌵱􅺽󮠎񛬢󅞻󌄑󂯟􅊕񍋴񥬺򴝔򣸢󹯋󠳰򺯂󺇘󍥇񡀾𚅠񋷹񃢓󤧳󡯟򾣏񍏬񪀼򬋊󫶗󑠋󣸡𓏤𱺏󍘸󣮽򤼙󳵆򼡋󩠩򅯐񉡌󌌩򥜽󍅎򳰨򗅫󧍠􎯎𗳦񍽫􁼻𛍸􃳵𰃓󗊀򗏎󱀩񌷇񑀼򃜖򓱋񰐣󓪤񄏀󘉈񌯊򼌻򿗑􃰈𿎓󞵄񗏎򥀟񌩨󆄼🭿󃮁𶌳󔏐󫎸󵽇񌷔񠈼􋔒򳱒𫃣󑩩𨏉򪀍񌩪𱄻񯯣󃭎񈗃󒢋𪎽򺽜񌔳񑼻󈻹𣳪𶆓󂔯𷎾򰰵񌲫򲀼񽪃󳳏𴇃󍙁𵏌򷠊񌾙𴀼𸙁򃭟񽂓󟫸𰎷󌱪񌱿󒐼򵀒𣲂𚔃󚒠󞎻񘄦񋏷𑄼򐂢񓭀󽑃󑵱𓏇򕄎񌟻񴬼󿃒񣰄򸑃󛩉񛏀򷬕񋍙񢤼񶆢𓭙󏈃󓱈񍏍򠨀􏀐𯰈𓿏󰃮𒿐񀈀􃀰򏠅􁾠🰁􂂽򮿡􎿐򟤊𗀾󎏳󫽰񯸀􉽯񟿱􋀀񿰓󶺟򡼆􏹿󯧺􆀿򿰋𕺿𡌇􍿟񀛡𗾠𯫿􊆾󟗡􏾀򰄌𚆀𾛸𒃍􏫞𛂯󿟵󳺮񰟵􏃟𯼏󳾠󟘎󹼿񰀋􊾰񟠎󽃝񠐆􌅿򟔋𦂰􁄐𕽏򏗶󳼏𞜈𖁰󐗾󣽁𑛠𕿰񰳛𕵭􏏴􈼐󜿖𖹰򠟥􋂟󐛽𐿐򀐐󵻀񀘉𑀰󯤋𜀿󰫻󲾮򯟟􎺍󐓵􍺐񯫿􈾰򯼋􅽐񞷷󹁟󏜀􄿏񞫵𦁀𭐀𠃰򀐐𙄐󡠂󶈏󰼀󻊾񮴢𐄃𑄎𣾐􎗧󢹐򾷾𚄡𿯞𯾯򞘗𕀯񲼇􊂠󏄱𽹝򿔞􄄿🠏𦄐񐿳𗂠򮳘󺀀񠟿󻄀򐣻􍄾𿴐𫂮񟋯􌂮򟓻𚉟񯛺􆀟򟔂􊁟󮏴􈂟񡯽􈅏򿸄􏺟🠜𔂂󟠃􉿟󠛿𣄠򑰏𐽯򀟒􅹀񡧛񀶿򮣙𐀏򝛾𕁐񯬚𙿱🸆󻀮󟴈𞅾󾗾𗊟򐣸𝂠񐠉𖀰񀛸𐄟򀌁𕂏󏯼􈂒񿔇󧹠󎘏􃻠񍇿􇄎􀟸􆅿󯣾𦁯񀨆𔁿򡏸􈀞򏫣𓷠󠯘𛈠򑗯𔅲𲼣󯹂񿔐𫄁񐈙𧴲􁠍𠅽򏯹􋾰󲿮𨼃𠿬𩌁򯠌𐽱󍤤􎽐򰷸𯂯򱧯󽈂󿠁􆿟򑇴􃿿󟳲𢾯񯷱󿺿񟟺𘿠񝿙􇿯򁌌󪹏󏻾󿀯򠿠󻵐􀋶􍿝󀗯𙾰񀰃􅄝񰐇󿾿𯸀𹿎󱘋𣂐𐈄𘾱􏸆𛿯󑓹𾀾󰤮𭃑􏧲𕁀񐈂𒂠𮨛𧃁򏤀􊻀􍫸𤀏󟠃𒁞󽨑𛵯󐔱𘾂󀬂𝀮𞣺𺌐򢻹񀊏򰼬𡊟񂴘𛆿󽷽􏾟𰰉𯷱񱸓󮇲񐀰𝁿򾰠𶽟󿫩𨿒𲸏𓽰򐰅𐃐󏇰𖀰񿤆𡾰񎸅􈀀󟜊🽀򀬌𩹞󾟼󼾮򾸆𙶯􍌆𑿐񑛴􌄰󰬇𘄑󐻲𤽯𯗭𝿡񠧳𩅯񀿽𑼟󠠒𙆑𰬅􂀑󐇤𧆎񑈗𖾿􀌅𕹀󎓛󮄢𭌪𯁠𝈁𛻲󾳦󱽯򞼑𧂯􎐌󷁰򎸈𝾠򏸐􋾱񰔄􎄱񱃫𫃠𑴏𗹰𯼓􉿰𱐓𡿡𯀗𞺮􁘈􀈾𐐆􃃿򿃵􊻞󐏨𗁠򟛹􍁀􀣽𑿱🀈𓃠񿛼𘀏󿰀􇁁𑈃󫂱򀟔􁁀󯳑𓀱𮘇􀀿󀨆𑺯򝈀𔽐󠰋🼟򿰉𗄿󠠂𘽠򐏽􋃎𠘎􉾟󠔉􍃀񟤉𑾰𯼔􇽭񱷵𘼞󟌊􏁱򯳚𗄐򏯻󭁐󰘠𖀯򰇽󺻾󀳺󩀯򟬁􍁠𠜁􏿯򯳻𑾐🷽􊁿񐨃󰺏󢋺𒁏󑧽􋀽􏯹􉆐🰀􈁏󰐒􈅟󀌇􊀏򿻥􉻐񯫺􌽐񍼉𚷁򂌋𕻐􂳲􋂑񟧪𥹟󱓕󭽲򏸟󽸝񰟞𙅀𯋽󣄍󯻽󽁮񠬗𲿑𠋜𚀏򒄤𚉠򀄌𜿟􀗵􎀐򀳵𠀟󯤁𐽀🨈􎀿򾰒􌹯񮄄󴅯􀷽𡁯񐧪􍹰􏰁𛿮񰰔𗃏󀬍𗂭򐟘𖾿􎸏𙂟󀰈𐂏󿓤𒿠򯳿􏂠🷶𢀝񯐘􍀾󀀡􀂀񍿚𞀎򽬁𝽏𰸆𥁡񯣫𭼠񰟾𐆿􎬊𔂠񱌍𫺡𑜗𙆣𞠎𠃁𠰁𔅱󑈋𦺐𱓹𦁟򑸘𨿽󭄍𠻐𱧦􁁱񏔏𪆍󟜨􌼑񟧸𙀡𡔐󶂟􀏽𕂿󰌉𜀎񿨀􍀏󯯽􏁟󯧻󧺐򏗽𠾏󿟾𘿍􏤉􀹐񿿽𒿠񟻕􇁏򀧽􇾍񟤣􅽰񏰎𔂿󰈀􍁐񏷿𕿿򠇼􍿟󀠄𚾏󠤑󺾽񠛽𑺽򠛽𒻏󠧵󻿝󯜅𒀏򱔇󰽐𯴆𗂏𝟹󯁐񡟴𡂐񞐌𤾟󠏥􃿀񠘁𛀐𡀎𪂟􁔐𒀰𱨏𣷰񯧿󩁰񏀐𡸮􀼏𐿟򐜋􈂯𮿿𜹿𠗨𘁞򮴱𭋏񑨂񁅱󭷚􈃀񒠔􇃰򒐍𪇽񰐤𪃁񟈘􀇝򾐈𳇽񀀓𭹱񁄇𳾱򠧣𭋯򡼓󿅏񰘧𖁟񠃾􏿠🻽𔂿𞷻􍀠򠔆𖂟򿴋􊀯󟴙􌺯󠔋𖃞򽟽􈻍𿬜󸿟󐟾󲀞󞻷􇾰򯫱𩁠񀄉􊺐򁀑󻂠񯨈𠽯񏿺𗅯򑌒􈀞񁄔󦂠񀸁􈻑񱣿􉅏𯰕󶼐􀇰􎃏򐜎𡾮󐀋􅄑𯓑🽾󐠓𕈡𑻕𨃯􁨌𠴐󠜚𦄑󀸓𪾲򱟲󳇀񱼊􀾐𑏵􋹂񀫣󦉠񽤇𲄂񞘢𰸲𱷯𱄎򞇾􏄑񁇴𝿀򏔈𙄟򀣷􂀯񠀇𚁏񠗾𚀠򡧸𞺯򀐇𯴐具🾠󿸉𖻠𿯿𐾠𯯣𑄰񞸛𪺰򯨓􎂐𠏹𑁟󰓻𗿟􀛺𖂿򿛼􍿐𰌉𓁾𞣻𒁡񠇤🿟񰓳𑽰񯜀󩁀𰄇𓄐񑔂𒀟򿼁􋼠񍐈􍃿򀨅𞅏򮼃𒿯񠟩𑽐󏸉𖼠󑃾𓵐򟼖𕉟򟫕􀼟򏯸𛂂𯜘𓾯𰻸􂁎򐫩𓿑򠐌󧀝򿗳󱼐񰬁􆄐񐐆𓽮𰜄𠃐򐀀𔃏񱏺𝁁񍬌󻂍𮜃󼷎󯻹󮁀򐣯􍂂񐋬𝿞򢟲𓂾򾜢􎂰󰌏􋂰󟿑𤉟򰔧􍀲󡤓𖇲򏠘𕾀󠘉􀂾󑛐􌃍񠫥𛃰򐳫𮋱񎴔𝴁󀼌󸻒򀷲𘁮񟳶𧆰𿋲􎃠𮜁𔿁𠈖􋂐󁀃𨃑񏫻􀌏󍇶𘇑𿓡􈁰򯔂􉁲񎌄𫽎񿐇𙄏𱰓􂽿򯄦󼼭𡛙􋄎𠐂􎂟򰄈𔁠󿧼􊁐񠋸􄁰򐃹􉾡񠈃􇿞򏣕󥁮􏇶􉅀𿐋𓁰򀌀𐆯󠔄􃃏󰈉􍹯󠟾􏷮󯠉𛿟􏴇𑁏􎣱𓿑񡓿𣀐򃄒𕸞򿼓𖶿􍋽𒼿􍜅𑹞򰗸󭂮􏨝󨂎􎏺𝹠񽟮􍆎񱈂􁻐򀤇󰿀񟄁𔄞򠠂􏃐񐜂𒾿󑀌𢺯󒀀􈼰􀷽􊄽󿐏󺿰򎳣𒿀𰌂𚸭򟄐􊀏􏗦𜽏󠛖𘼐𠔆􍀏󠛲𝿟񯼀𛿀𐔊𔆱𐫞𗁭򟻰𢵱󠟯􀴟򀤈𐃯򯨂𖁰򽔈𖀐񿣹𘽠𐨍󳁀򎯺􄃏󞈁𢁰󐘕􉄁󀰁𔇠󱃾􁆑𠄊𒹐𑐅􀻠򢘃𠂠󟀚𧼞򑄌𕈮󏿺􃂀𮣹󱼮𑣶𢄍򯴃𗽾􀐃𝂁񑛷􌂠🔄𝀰򀓵􊂞𠄇𨂒𯋑𤁏񠛾𚁮񾇼􊻏󀐋􋾟򏓮𕽠􏷾􉺿󡈉𔂟򀬍𘻰򿸇𒇰󿧿𐄀򰨁𓀟􎜙𪹝񀌟𝹮򏛦􆼰𮃸𯁟򠫬𐿟󁬜󴀿󟏬􉾱򿷹𞇞򯄉𯾟񮷼􄾟򰬃𓀠񿷿􂀾򰋽𢿏󐜋󳀟𿣵􅂑󐸇𦂏󿗹𝂮󞯹𚾯򿻝􋅰􏸆𐾁󰤈𛆟򯻾􌀑󠣩𱂁򐠁𕹐񑜡𤈐񑔌􏿱󠋢𐆒𑴛𓵾򱀃􇹠󢻒𳊑󝐠𦂰򰧽󷼐󑛐𠴟𱴤𡈐򞼒𜁏󠌚􊿱񰌍􇺀򐔇𑺟󐌌󱽡񾘈𚀯󽗼𜻰󐫟𚇰𠟼􅃿󰈛􋼞򠓴𛋠񰴀󻾽󁋗𼽞􀌇􈾟󰄁􈁠󞠈􋁟򠘀􋀿򐓼􈀯񯣷󾿢𰣩󼀀񏻯𘽁񠨃𜃟󰄂𐺀󿬈􅀐򰏳𜾾򮀁􉁯𯋱󼂞񮳡􄶰􁛶󺺽񏿤􎷮𰫙󴻾򮛤𛺠󎻖􀃏󏛲󳀿𝯼𙷍򐣜𨶿󑏞󶀿񯌓󻼐𿣪󩀀򯄅𗼐򟻴𘃐򯗾􄁟򰀂𒁡񮸆𡹾􀏼𢂍򀳼󺿭𯓼𠇿󏴎𚽯󰛾􌿀󍨌􉿮󁃵𘃏򟣚󷉐􂻪🃒򏸯􂼑񯈅񀁳𠘙𰀡񲏨𑅎𰧴󱽐񐛾𜅀󱳪󺆱󟄔𗿢𮘉𔽀򠧮𬅞򡷵􀃁𱴂𢁠󭀖𗋑𰻹󷂯󡟿🂱𐘒𓅑񁳥𫃁𠻰󻺑񟈃𠇰򮤂𪇭򲌑􄄍򡃺󴊀񞐂𖺞򞏩𵂏򏷾𓁿𱘋𓀐󟘁𪀐򑀞𛾡򟴏𙾎򟀇󷴠򯗥󱃏򿻚𙿿􏌕􍁀󁟽𒃱𑴂𫃏񠬒𑹯񱌄𒸐򐼇􉻰󰄁𔾏󿜆𜄯򐴃􌿰󠧿𘂠󡗥𜇠񏇨𝻯󁈋􊽟𐃾󿅀򏧽󧂐䵖𛻐񀏻𵿠󁤀􄄱񱀎󭂐󀌀𬁯򁗴𢾲򡘑𜿐񡃴󷁀򯠉󰿝򮌗𣂯񱸅󰁂𐟟𨈎􁻮𣻟𰿮󴃟🃐𙶱񠗢􏀏󐤒􋽠󿓳𝅏􀧶𛿏󯫽𝇟򐣸𧿎𰀆􌸽􏗯𚷟򀀖􀼏񁘆􊂿򏰉𘄾󟴇𗂰󟴀􍾯򟸅𐿞􀴈𙁐󟧽󬿟󀔀𕿰򐘀􁁐𑠌𐈿󿷼𦆟󀐇󦀿񿀋𐻾󟨀𑾀󯤞􀀠񐌁􁺐񯏐𐾽󀃷𓀐񐨋􈁰𿼉𘿰򀀄􉂀򏗻􎿏񰄀𧂑􀯦󩾡𾨀𑄯􀸀𐂰󰴃􊶠𮄄𐿀򐗽𐽀󍳸𖿐󎴇􋂀񯟻𦁡𿤂𗁑𠐍𓄠🜈🁐򀋴𒺏􏧺𤅿򽜋𐾞񡏿􋁠򐐇𝄏🬊􊻐𞧾􉅱񱴒󡁠񯸃🁐򀈂𛀡𠠂𐾏򱳺􊾿𠐉󿻰𾋾󯀰񾔇𙀰򐌓𞿰󍸌􍁠񏣖𘼐󠠕𝆺𝅥𝅯󠰙𐼀񿼣󾁱榣𦆁򡬔𗹂񐼗𔂱𑜘𨶒򂛖􆆰񠴊󽉐𢄈𸼀󱷠􇋁󞌋𜀡𯀢􄺁􏷯𘆾񑴒𖃢𝔇𘀠򿿼𔀿򀄈𔾠𯬌􏀀񀠀𛂀󝷜􉶰𾳶𗻀񿏼𦂐񠏔􍃯󟴈𓃝񑇻𔀿򿨇􀾎񿧮􏁮񏋺𔾰򯯻𐽿񮐛􃂯򠘅𠿿󟤀􎽽򯇵􂁭󀬈𘼰󏛫􈀁󽿲󺃐𰈇𐆟󞌑􀾯󿣱𢶏򿇼𓸰򀘂􅃿󀈊𜀰𠌁𚁯𰬍𒀰򏧾􅶱񠓚𝿰񾰐𖂀񮈉􍺁򿣬􈿯󯜄󨾀򰃿𐿏򯛳􈴟񑀄󯀀𠄈􆀰򠔃𠂏򐟼𔿐򐈄􉿟񐟺󧿟򽟿𥀞񐼇􆁐񐯽􋴯򰳿􊁏󯤈􈼰𿐀􇂰𠇪𕆠🴜󳾟􀟴𔾟󠐅󶾐󐘅𔀱񿷴􋽠񯔍𡀝󟷤󸹀󏿺𗷏򀓩𦀐󾷽􈼀񑀁󫹐򏴂􎁯򯻢𡁏򏿫𑀁𐣿𔿯򏼂󭾠񡀆􆄐񿋿🁠򞻣𖶟񾋹𨄀𽷻𓾠񭘊𙅍򿗽􄄁򀏴􇽏򏬅􏼝󟄕􌂯󝷬􎽐񿫷􉁀񠗽􄄠򰈇𝿰󟴑𘀞𞓿𰽿򀈗𓁠򰟕􂿏񰯽􉽠򿏳𛂐񐷾󳾰𯇽𐽾򱜇𔀐񀋼􋀰𐇺𔽠񰃼􍿯򠃾􍀐🿺𔄟󰈘𐽟􎀑􉀠𭤊􏂏󿻛𖿟󟤁𖁡񐀋􎀰򀄃𐾿󐤆󻿯򿻻􎀟󐀁𗿠🴀𐂰񯌀𖁀򀀊𒻀񱛾𐾿󟐁􈁰򀤂􈆟򱌄𒾐🟷𛷰񠇼􊁟󰓘𖹰🨓􊃐򏯮𘁱񠜢𫀑򡄋𓆒򯰬𥿑򠈧𗁯򱔆󷽐񰓾􎴰󡟼󩆿𠄐𜀰򠈠󾻀񠿶𬁟􀰎󩁰􏤁􋀿󯰀𖀯򯟻􍀟󯯼􏿠񏤁𙁿󑗢􍸀񠄅󲉯󠐅𸂠𐏴𑺐񯰉􊁎󰐣𓽀𣲼𑀟򠓹𚂍񠈍𐿐򠫹𒿀򐃾􉿰񀜈􇂀򀃥𔂝򝤈󡂍􍀆󼿠𯟺𕅀񡜀󬀰𠃻􂄟󀋽􌃐󐨙􋽿򁴊􉀿󏓮􍄍󮤡𧽰󾇦𢶀📢𦈂󒴗󽻰򯛝󪄀𞻭𩼀򑜐󟻎򏛜􂈽󰠘􂈁𿣪𓷍򿇾𨃲𡬐􍽐񏟽󼽟󠘃􈾯񰔅𙁯󑄀􇂎򰌊𦿯񞻠𧻁񞐆􍁿𠤄󽉠󭟺􇁏󀨜𗻟򟸉𗀰򐌎󸃠񠟹𕂞򯌕󻻰󠗵􏄟󟗫𐾏򟟾𖀝􏗲󳻾񾧴􊇽󏠊􎶏󠤖𢵡󁫯􆽮󽋬𞁯󁄘􁅀𮌁𤀯󾜃􅿐𐧵𓀐򀨅𖂏󏨅𙃰򠬊𙄀򮇠􊶠𾬉󼄐𐟸󟿀򐈤𜄰񐳸􈿑񀄏􈻟󟯸􂀝𐛽𖂑򿠈𞁯򐘅􋿿󲟜𐁰󐜉𥂿򯸃𦾾򮰇𦿒񀃹𦾾󝀁𗂎𞨉󮶿񟴒𕃁򡿐􎀽󲇶󰴱􁃷𔂠񀈅𕁀񠋻𗁯򐀀􍁠񠄂􏽿򰤋􋶠񯷽𓁟󠫞𛀿򽨅􆀰񰏖􊾯򯬏􅾐𯷳􋀐񀘃󦾝񏿼𬿠򐐄􈁏󰔄𢿯󯼁𘂠😂𜿿󿴊𢷐𑣹𶂐𱓺𢀞󀟷􈂟󠯻𗿿򀰆􇀐𱌉𕽮򯛣􂼠򰓷􋾏󀗽𓀿􏠂􈾐񐔀􉾀򀋴𔿐򿯥󲁾򿰡𒀱🸈􊁰🬆𹿮𐗼𕿠񁃺𱾯񿴇𘿐񾋼󹾿󞧽𚆠򞠗𖾠󏫸󺾯󰤀𠿐󁗿􈇐򭜅🁡򮰀󭃠񟀄𚁡🼊𿽏񁘎􎀐󁏺􉂐🰒􉾀񀈙𙀞򮻢󹼒󽋒𣽮񱌁𖾎􎋢􄃝𞏯𪷮󒇬𢵠󐨡󳷲􏻱󯹁𭿐􎁝𝃸󟶏񂌁󣶒𠠣𚷾򱃟𙃯󞯷􅄿󟗰󼹞񱳮󽼮񏯚󷹮񱓣􃾀򟔅􂂀򑫤􀂀𰗱󲹠􏋮𢺏񀫪𘺟𑈀𐄿񾈕􅽭󟛪𜼠񐧾󺁀򰓽𖸮𐗺𛀐򐨂𖿏󠓿𖽀򟄇𘸰𞀂􁻀񏘃󶅀񟛪􉀎󰓐􆷏񰜄􉃏񿘈󿺏򰏨𐂰񠔂􊾀񐇼𚼐𰣹𜽿󟠄𜂏񯷧􆾞𐔟󹸡򰇵𘷏򠿳󦿑󟟺􅂰󾤆􄼮􀴃􎀞󀔏􊼯󍷵󼄞󡜁󽺰𿸌𣿑󐋬𦁰𾃒𑺮񁓲𜹠򒌑􏵟񱐆𡾎򑫗󷅐񿀀􈺱񝴠𝆞񑟞󭄡󐫲𛁀򟓽𘿿󱀄󾂟󠔃􏆁񱄏𧂲𯐇𖀐􁈏🄍󡃨􄂡񀿡􎃮񾌆󼹱󁜁𬵯𭓰𨁟󿟾󻃀󏔇𑁰񀳬𩁏񿷹􏹞񟔂󰼐󟷸𙻟򏨒𖃿򟬦󫄏󯟨𑃐򂓵𓀏𿐙𕻿򏬂𒄐񿰃𓂡񀀁􌼡񏏸🁱𐏹󯀱񀘅􇹏𡌂𜿏󐫼𛁟󿗿󺹀򽛼􊅑򿨆􏼟󀸈󻂿􍛮𝁟󯿲􇅯񃀄􍿮󯠍󷆐󐠏􍁯󀠇􌿀𠘔𐁠򠣽􋀯󰀂𛃰󠧬𒾲񏷭􀁮󐗲𚽠󟧽𵃠𰣿􋀠󝸊𐂯󠸃􍃐𮳿𙿐򱛢𗿯򮷼𝁿򠿹󺂏󠃾􌁐򠘉􍅐𒘓𑅮񞓰􊁠񮿾󲼠𾧱𕼏񯳯󦄟񐇑󰸐󯠇𗼟󮧭􈾠󠏿􋁠򠏼𒿱𿸃𒂐󀰇􍿟󰬂𕁀􎘂𠀮򏸋𔀮󿻰􆁠𯸎𯿏󠤃𞀠󍳺𓂟򿬄􃈏򮳻𑁰񰗻𗾠򐣾􏿑𐼆𗁠򐠀􌂀򡠄𖷯񠯐𒵯􀓯􍼰𿨉𓀜􏣓𕃐񾄁𨽯񀬓𘂯󡰍􄽡񐀁󰀐񿷽􇀿󟿽𞾰񐈈𓁰򠌁𘾠񯫿𤹿􀠉󶁁󐻼􋾰򀋿𕽰󰃺􋂀򡀖𢸠򐬃􍾀𠏩𛵟򀈘󟁀򀌁𗀿𯬍𗺿򠸊􍂏󐏾􏀠򏛬󴀿񯿪󿶏🧵𙄟𿳧􉀟𾜅𙻀񭳸𝹐򿛽􎃎򐠁𢀠𑜃􏀀񐀁𘀀🐄􍾿󏻸􏁯󀗻𐁠𑇰𕃐𲴁􏇀񰠆󺂠򰇙􌀏󯿻􈀾𠰚𒂐󐔇􋁏򀟷􊁎🛻𑁯󿳽𕾡𯓱􉂏􏿷􅿯񯼒􊁭𐿽󹽾󐛦𛿀񰐐𖀾򞛲􁻿򀈀𛾾󱫵󱽿񏟹􂵯򭻾􍀀");
static const Tensor<64,32> layer2(U"󕸻򫱶񌶛󦮄𲏟󤤿󍉊𘢼񸢛򳩺𳋣󶵪𢮹󃕸񌆞𥚽򢚟󋲔󵭫󝃭𓯔􇜾񌻐񂰾񭠜񫶇𵖻󎦛𗯡󎂦񍌗񂠽􍣵򣶏􈖳󭫃񈏨񅃟񌽤󮲽𺭏򋶾󝀓󿀋򨯝񵗬󌬩𜂼󖶱󣸓򰔻󣭟񗏏𭼙񌰦񢤼𐟯򓮧򭋃󘺪񒏁􈍁񌰞󯐻𩖲󓱏򦂣󑖘񕏂򳆾񋂪񃠼􍂲󳱐񰑳󓞇󠎷򻙜񌑇󷐼􄞲𳳎򝰓󋭷򀏁򈌩񌎊񄐼𵠱򳲍򉅣󟚑𢏅񧝈񌙲󟰻󘔗󓱁񁖃󑷙񱏊񈨁񌁯򿘅𙁠򏻽􁿏𿴆􇿿󯿸􁾠񐨉𛾟󠄆𒾿󽷘󢽰񰓵󿈢󁣣󣴎񐔐𝂏򟿳󿼒񁤒􅂠𰛪􊂯󰇷􄀯񏻰􍻿򐗸󼽐𠏺􉿰񏼍𚁟🤀􌽾󞸍􇺎󐻲󱴁𯇶󺀮񾻯𫀟𽷽􋵭񰻿􈼀򏌆𖂏񮳵􊾠񏼆𒿯󀏺􂼰񰯽󻁐񐗷𐽯򿯺􏅱񁐞𬇡򀈘𠅀򁌋𧌀򐤄􍿏󀬭𥂐򀜄𓁳𞓕𥺏񮸑􌼞񑃣󳹠񎓫󴅏񠃻𗺮󿌌􊺾򰧾􎀿򿃪󽿞󿳲􂾏񮳴􂽯󟗧🀰𯗭󼁏󀗽􎀯𯓶𢿐򏼐𐁿򡸍􇀲頋􆀟󎻴𐂟򰔒􁽟򀋵󾿏􀗼𛀠񏃽𢽏󯬖𙂀򰏲󷽠񎫴􊀿򿻸𢾏򿰄𐂀񏷶􅿀񐋸𕿟򟘋󹿯񠗽􆀿򠫺􈀏󾼂𚀾񏘐􎼏򡷽󪶰🼰𷅟񀋸𜿢𑐑𓸜􀯽𦉒𞬙𤆿𑤒𧼲򁘎󻅑𒟼𨅑𮴩𦉏򐼊𠾀񏻦􇽐񎯰𒺞𮫴􈼟𰰂󦷀򰃾􋺏򽯵􀽟񟗷􇁡𰸁𑂏񏬇𗿰򠀂􍀀񐨀𕾐򎷱𐅀򟻹𥹍򰧪󮶠񞧟󠁽󟷹𞼏𾴉󻿿򱛪󣵀񾐅𐁽򠛶𜁟򟬀𝿮󰃹𐽏󏿷􅾰霣𐾯񟠊𛾯񰔏􆼐𿛷􍀀􎫨𗂯񟴋𜂰򟔈𓀀񟸆𑿮󠈇𕂏󏐅􈀿񟯻􇼯񞤉􎂏񟬇󿺀🼎𐼮󟏦􍂀򟀉𚂟󯌀􉀟󏈉𬀟򟬖𘿰򐏶􄾠􎷩𗅟󟰄𝿯󟨔􈁰񁇸𛁀󯏶𓄀𠃸𞀰񟨑􀼿񰛵􆀿󏗿􆂠񯛶􍿐񠌡􋁿󏟷𓂁󰃿􄂠󿫷𔽿񿔕𘁐򃃺􈁣𐘇􍋿󠔃𾾟񏴯𡆐󒄖𧀂􀰍𘋰񀛷𮼞񿨖󺹿񐌆𒾐󰋼􌄿񾷱𜷮񎴑􃽏񰰁􌿟𐀄􌀠𠣾𖿟򟳾􁽠򱃼􉿐񟔂𛼏򟰇󿽿򿫲𚁀򰃻􅀮󀠅􍿐񿤆􆁰򠇽􂁀񀀆􊂟񰟳􈁐򟰈􁀿񰐊􄀰򐬃𖂯򠄁𗿟񐬀𛀿󀄋󪷟򀟕󪀿🇫𘄮󎘉𓸞𠋵􁹟򟳩󸿟􎣤􏽿򿨉􌿿򏨅𘃀𐟷􈾿򟼄􆻿󏧻𙾀򯰀􍽰򟿨󫉞󽯒𯽞񍌯􃶝򱗸󡴒󿻞󟁿񍃏񀿞󯔔􃾿󰈐𐾟󰫸𜁀򰛴􇅀򏻻􍾀򀇾􇂠񐘄𗾐𠟬𴼠𞜊􅂎񡫰𔹱򏄃􂉟򂼁𾼞󾏽􀌂򓇧𘽀󠬂􌂰𰣿􏼐𯼊􇾐🼈􏾠򠛷􍾁𠓶􋾠𠋽􄿠𰨍𕿐𯫽􊿡駂𘽠񐜉𚂏񏴈􉁠𿛺􋿯󟧼􈂰񏜂􎽏񏏵𓾯𰷹􋾰񯓱𒄿󯓺𝅐🿱𡂰󯄛𢂿񰔀𒺢񁼓󷁏򯻶󲹞􎬖𠁿𐨃􉺡𐬔􄇱񢓪􃼿񟈌𚄿񞷮􊼰񐨡􅂱𠫮􉾐򠋼𑿟򯔅􈂿󯳹􌀠񿿳𒃀𯫾􆀟􏧻􈿿񞻹𛾿񏤁􏁿󯷯􏿏𿻾􏻿񟧾𔂿񐀋􋀰񀜅𕾏򏄁𘹯򰠍󵁑𐓧󿾠𭷷𗄏񏟶𕹮󯀆􄉲񲣺񀇣犀𰈾󒘝𸀡񁈈􆅡򁠁𸈑󿴇𚀐񰧸􄀯򀋸𙾠򀛪𖽟󯋸𔀰󰇴𘁰򰋺𚀏󟜀􋹰🟸􃼰𾻛󼃯𿃿󼾯𿗻𐾯򀛢󪼿🟱𒾠񏫻􅀰񐐆𐼀𡟽𗾱𰘁𛂏󠇺𛁏򰐍􎁐񀤧𥋐򢌊𲇓𑔨𗈑󲨃𜃠񐘚𰊐񓀠𬿟񏣺𐽏𰀏􀻿󰨋𕂀򿯾𕈟􏬃𣁰󀬐󻾰𑘃􉾐򞿼𓀮􀐅􂿟󯳼󼾀󏓷􎀞򟰊𙽀𿟸󰃐򰯷𐾟󐈝𣾰𮟬󷿰󰰉􏿠񞜁􂽰𐼝𫻰񰸎􎿠񿫶𙽰𰘉􈽿󠯻􆁡󏘀􎃟􏛽􍽏񰘑𒀿󏠀𗀿򏧸􋾠񏬁󼁟򐟿􏿠񀧿􊂀񿤀𔁐𰀂􅁐𯓾𓁟𠧱󾺐󿓮􄅏𿟬🽎󟠊𒂞󱏷􊀡𰃻􈀠񐇸􋁠򠘃􍿐񿀂􉽯񏠂𚃐񀃸󾾀𠃼𡃁񀠯𨉟򲤨𺂲񑌢𛄠𰜍𩄑𰜩𱉿򰰅􌽝򼿮𝽐򟐠􉁿񡋏󟺠󿫺􆈏􀇹𝀀󠀛𛁟򑌄􎆟򟗽𑾐񐛻𑾏􁄇􋀟𿇽𐆐󟸂𙿯𿠊􇀠𑏪𣂐򎜑𫂞󡄑𘹁𐌗󼂟􀯬𳆰󯀃𖂮񀨆𖽐򟛷􄼏󟧣𔀰񯿶􁽞󟟺𑻰򯷹􁽞󟯬􈁽𿃲𡵿򱼨󵼟񰃐􀼿󮋾𠇭񿌐𜶿􎛞󴀂󠼱󽊿𲇰𣹱𤜵􏈽񑬍𿻰󐐘󹉠񢌁𖁱🬉􆾟𐧶􊾿򰬈􉿠񯣮􇾠𮸆𖂟򏐇􋽠񠗾􅀠󀬚𛃀򑇤􅀒򰤐𙅠𰜑𳻟򟠓󺁐򱘅􌁁󀗽𔿐𯷺𖁿𰋶􅿠򿌅𐃏񏳵􉂠򰈈𙀀񿰍􂼿󠷿𐂀𰇿𐀟񾴀𝂐󐐔􌀀󀻶𑃐񟣳𕀟𠃾𔿏򟜍􍂏򯜃𗽐񀓺􆅏򀣻􌺞󯨁􍾿񁄀");
inline void infer(const float*x,float*y){
alignas(32)float q0[96];
layer0.run<false>(x,q0);
alignas(32)float q1[64];
layer1.run<true>(q0,q1);
layer2.run<true>(q1,y);
}
}
namespace judge3{
static const Tensor<192,96> layer0(U"򶄑󛷷𣂋󪽋𧯐󽠊񍵣񷚼񬶕󫵛򉴃󫹬󳏂򦁶󍎭󘒽𛌆󓷗򷏣󋤇𽏜񠽲󍆕񢎽󷔈𳲍𨽣󔦍𷯈񹓬󌨫𩜽񇓦򓷣򿫣󔏵𘯉򂍘񍼞󼼻򐏥󣶮𩣓󤁤򗯘󵉯󍠲񳊽򳀪񃳞󪼳󘈼򜏖𱣗󋅚򪖽𺻈򳴰񼶳󍎽񎏗򌭷񍛊󩆽򆭓򫴀􊡃󪕵󦯈𥚟񌀖𔤼𜩞𻳠񏜣󒪈񡏊񪓈񌆐𒎽󜃏󻲛򥣛󨸍󑎷󧿆񌜭􅼽𹗨񳵅𣅫󂀿򖯖򵧢񌈠򨄼󰢺񣶭𷭋󛴞򀏉񜟡񌃛𓴽󻢃񃵸񑜣󢳗𣯙󹢚󍍣𖌼󒩩󣰝񟨳󖀋򡏟𷮨񌌤򎌼𩁴󻰓򉮻󕷈𳏅򟚒󌫉󽾼񋑹򛵕󵦋󫸘򒯓𢱊񍙀􂒼󜐡񻷂󠔋󠲾񰏚󣼓񋄙𸌼𷿸񓵽󱌳󬁭񶏟𕌵󌐇󲲼𫸚𓷄񥯓򼕹󭎠񐪿񊖳񁰼򤲾񃨝򇰳򱡱򑏂󶖄񌹜򬼺𧗻𳰍󨄃󄚴󥎠񇞅񌿍𿘺򛎇򣰛󐅃󖛈𸏋󸓗񊩗𸘼󀚦󣱥񱲃򹥓󌎩󚛘񊪦򆔼򄝛󃫺񓳓򿯐򖏍񓷏񊲙𾘺􎴻󣫏񁯃򹥆🏁񟲺񊈣񻰺󖒽򳪏񷑓󔩥󌎨򊾽񊮒󋼺𵖮󃫌򻐳󘜾󢎦򐶾񊀝󝬺󵢋󃫖󉅓󞓧󪎢􆻨񋣀𫸺󗖮񃪅󮕓󜋀񟏀𩻚񊑹𶌼򤓾񓩠񭘳󙺌񰏈􃛖񊴓򭈺𴱏񃭇򧈓󙥱𬏃򶫾񊡶󬠺򁒂񳱝󧔳󕠅󏎥􇋙񊊮󽠺𸝋󓪹󩚳󝈀񌏂𵌥񌀈󟬺􇹣􃰖񱻣򾧃󎎢𩘢񌖨􋰺𧤽򓪒񹵃򽅼󫎮񳦻񊬟󔤼𧌎𓨶󶳣򾭴󤎨󼳻񋾩𞤻𑴛󓩎󃿃󃞾𾏇񵃗񋜮񳼼񘨛󳪛񩣃󞯮𑸱􏫭󱸎񐣬󲃯󏣲񀼯󏴯󫂯񢜂𸋏񝳭􍆒􀋹􉽝󏸘􈸽𰃱􅊡񞃭󿽟򡟧󿹏󏋝𭁝񮻕􏈰󞌊􈀯򿏵􉇰𠧝󴾒󮌔󬷠򯟡󬾏򮐍􍴿􏻼🅽򠴕􋅞󰜇𞺀򟐧􄇠𑃿𕁏󰬰𘇽򒐂󯀿򂟵􂃿򀤄󭁐󭼉𝁀򝫷𞼽󠐋􊂁􀀇󵅢􎠂􅅎󰏦𞂱󞇵𺌀󡋡𷃀񯠈𐄠򮃾𓼢􎳬󴸮𯯥𛀾񑟿􈼃𮳽󧵒򁃒󬀁􁧓󳻱񱸆𘄠󲋏𒻀𞄍􊼯񁳐󬼟󮬠𦹠󿌂􇷱󟋏􂊟𐷬󵄎󾛶􁸯򐟢𯸢󯧞𱌍󭘕󻶾󮰟󲋏񟿽𑸐󡤯𝉟򡬯𓿐󏰏􀷍񠘉𰉐񝬮󵶐񍰄𯀮򽫗𕽯񝓯𡿯󿬥󪃠󞈑𷽠󢧷􆃿󀄫𐂮񎃰󱃏񱄙𖸲򐿑󭻞򿼍𽁾𰐄󨃐򰤏𓾐񮟷𘼎񯼅􉿾򿀄󻁯򰟹􎀲󝋼𔻮󀇢󢋿􏬣𾃯򳀉𸶿󀋲𠽏򱻽𷄠񠏞𖷏󰋢󥁰񠃳󦾿󠼖𖉿󰃿󮿝񱓻󪀡􀰄𓆏񯄇𜹀񏬋􏀀񟇿􂀡󭰁𔶰𿃾𐃐񰃿󨁐񑯺󽿯񱿾𠃡򞼃󳵎񐀦𻾁󀋠𽹁󯻽𔇰󿸃󳀠򐃾𭅯󠌅𖂯󠃮󻽟򠐇𓁀񢋐𗵞󰏭𩀽򠫱􋿝󰤃􎀟񰏿􍻳𐴧🅾򐳲󩆯񏤪𧶁󠔀𽅏񟻳􏉀򞷺񁈟񝯰𣶏򂨁𒆱􍛟󶾎򑤠𬅲񠣮𷆀𰗴𢄠󑠣󤁮񢘨󻅀󰬈􋈲񟴏𘅯󀨦􋈢񐤰𬋂󾐤􄷎󟴆𵾿󑴃󯆏􍜀𕀂񀀇󽌎󠈝𛀱񿐟󩀟򽋒􎷍󟘕􍼎򰏔􏁐񢰆𑀡򯻗𓀎󽻹𑾯򞃼𔶾󍿚􎀯򿯺􁺠񒬙􂀒򟰈𖇠嶲􋀰𠐨𔂏𢣺󶋏󯷢􍂿󟸍𐾠𒟻𔈮𢏾󭁀񎨜𙻰񁤟􆀝񑰫𚾱󰼃𼀽􏤮𮿀񀷸󼿏󠀤􉽰񡗚𒀁񐧦𵾿󏜍𑺰󿰒𖺾󭰃􍈯󠃻𺽿󟿹𫀍𞟢𱆒򢐱𞄁񢀧􊅲󑻗񁴢񲓯𢻏𲏥󲉱𑟹󦁑񀻡󺊀𞌨𗺯󁀂󮃢򂧡𲁝󂻺𵸡񒤥🅂񟼊􋈱򍴰𰇡򂜪􇀂񁿛𸺾🠮􀹒󢈤񁺁𢀋𝾐򿋲􄶯󑤔􁷏򏫱􍽐􏇯𦿞򟏽􄴲𞿿𷽍񏯠󿽠󐋿󷺰󠈕􍴭򏏴𝾟𐿵𔶠򿬁𢾠𐃡𤀲򏐉􋾿򽘦􉶽󲄢󪿠񰄁􋃽􏏺􍾝𯰭𸸿𯰗󸴀񾜘𯴢򏠂󴸍󑔭𳹯򽤟􈷑򢄣􌃰񠷽󼶎򐠆𝻠𮐍𪃝󁣥󨁮򰼩󪉐򁛸󶇎🗵􋅱󒛔𪺓🴗􀺏񠌮𸉿򰬙􏺡񞛪󫾝󿇤󶺽󀀖󡿰𱃾𞽐𐼁􊁐񀓿󾉮𯷭􅿮𡴈󵿑󲜝􋺐򞔊𑸡򒇻𐶿󑧟𕀱🯳􋀁񞗻𖀡𝟼􋵠򱛵􌁐񐔃𛃰񢘔𖻏񐋩􌊐🻫􊿏򏨠􌃐񢼀􉊟󏠣𑸱🴉𔀯򟧽􌽮󞈈𺿿􏟳󫅠𾼍𙁮󰔛󸀱󁳠𢀰򏓝𐾟򁼂󮂟󮗩𑾿􏧗􍿾򑨟񀽰򠗭𒷒󠏣󣻿񿜂𙉭󟇾􅀟𰐄􋽰񟿰𑺂󠔃󱃒𝼈𸀿󰤃𑾍򎧴𔌀󯻜󲁾򠳨񀽀񠼠𘆟򠿸𨹯󽸄𓾰񐋟𑄀𿘧􏀁񮴎󼿯􁳺𛴿񯰈󽁰񒛾󥊞񞌄𕅭򿘁𖻯􀈃􎶯򽫻󫾐𱇺􋂰𾇨􈵐񟳵𤿀🼆𰀀񱠅𷃟񱧴𗂁򐓗󬽰🨦󭴑󯧷􎿠𐏽󬿝򀿹􆉀񟳹󥃏򯳵𤈑񯟾􉶠𑸠􅃝𯼅󢁎򭇝􋾂󰏱􋀠񟛣🵀𡟡𕿢򀻭𴀟򰜆􋀏򿬮𕉰𱴝􏽀񿌇𓊏򰐀􎆝󀿸𚸀򐀃􂀟򲛽􋄠񽼃􈃾񯴌􋿽񟰀𕀾󂏷𒂁񰈃󽾟򯈇󬀏󱏙󺀏󰠋􇃠񁯱𛅲񏠢𝀟󞳽𞁯񽛼𔿮󀓽􈹡󠓺󿀏񍈔𹀿򝿮𖶞񱃑𓺁򱨗𕸠񒣤􌿱񠔗𓁂񏘄􊁭󱈀𓺱񝈮𔀟󭀈𜂟󝨠󻾟󠋵𯽏򏐜􋾯򟯠􎊟󯟾󨻠𿷤􍁠񠀥􍿏󞃾𑹏򠀁𤀀񏀀𷽿󂻐𰾱𐟯󲀏󢜊󭀽󏸒𱀐𐔃𐀏󯓼􈁯󱏙􎀿򽴥󵿏􏻝𔄀󿬜𙼍󰋼􌈐򏠈𕁟󟴃𬀽􂯑𑋀񯼃􏀰񾫻𙿿󟴤􏀞󏠖𐇎񟷺𸆾󰋕󫼀𰀤𐀏򰈃𐉰🣻􃈏󟬨􋀐𿴊𐿏󟻵𚀰𐬌𚀏􏨅𕁍󾌂𪺱񁫙􋽮򾯽􆷟򏯽𑀀𽿰󱇂𠄨𺶢󑇯񀷁񑸘𞋝񐰧𶅟󲠣𬃰񰜐󼴀𲣰󭅃𐋺𤻁򒣓𩸞򲌯𤅱󎈱𠵭􏠟󨇁򢏔󿀲򁇧𽃢𱠛񁇭󂈐𹌝񱼝𯼿򲌤𴊽󰼙𯾠񱸉𒁂񐘥􎁮􏼄􋼏󿻺🄰𝈗𓉂󮴑𗃾񰌀𞃏𐇼𞀮򠌆󻿱􀀁𘉟󑛶𗂟񀃺􏁁󟼂𼻱󾄃􊁲􏻸𧂭򏜮􄿟􂫫𽀯񏰂􌾠񒈂􆺒򮼜𭹍񀷖𣅍񢗷􃾡𭘞𳂂񟓤󺺏𰳵𕂎󱣮󺁝򠧦𓀠񐴇󼽯񍧸󼶑󿯠𭵮󒘓𢹮򱋳󺵮򯤔􅂞򂓶􌵽񮷶􏂿󮤣𑶾𱟼􄹎󝰎􁵞𭌃􋶰𯸥􍄒񿼢𓀏󰣾􌶭򀛿󶊀𿷫󡿠𽨃􂀠񁛨󩿽򢇺􃁏󠗑􍀏􀌃𕿐񮳶𙀯򠃔𑿿򱻦󢁀🷦𓇁򿫕𑵡򢜀󧆲乁󫿰񏜃􎀟󽛞𖺰󿳼𪿿񟃼𤀟􏯐𒁭򮯩𖁮󐋧􂴽򐜖􋀿󎤐𨄠񟴐𜹏󞜃󤷠🜚𔅀񟨁􉀀񿻱󽾟󾬡􊴰𐜁𞿾𑳽􄾐𯔏𕃬􂌂𓆯󠄉𕾠𑯦𱿠󒄌𓂯󟷣𖺐🸉𒿿񱴙𷁱񑃾􊁰𿛿󺽂󰋙󫴐󟠪𔽿򏏢𔴭󰧽𹀽󯸃𼄰򁇰􂉀𐏻𹅀𿷼𘼯󮏾𒋢򁄫𱂑򂬛􉾮񀣻𓀽񿬀󺄐𽧓𓁎󏸎𖿟񯸁𘆠𠓘󥃿􂿤𑈏􎓡􋄳𐓽𰌁񿧾􁴟駾󧿮񝸂􋀰𯸂􎄁򀨇􌶏𿸀􂾱򮰂𖁞򀋞𹁀𰻱􊂠𿬟􈀰𱀆𖂀𞻿𛋂򿴑󪂀𰟾𧹟󎤂𐀂󠇻𕆀𿼃𔀍􎗰󽀂񯯰𖂽𞟵􊁟򰃴􉷰񏼎𑀏񰀊𚾑󝸋𜾑񍳼𐺍󟈮􇀐񡗽𮹯􀼄􋻒򐜋𻾀񯧻𒿀񰈆􃹮󱠅𧷀񟳨𓹞𠋟𐿿󾰀𕵝󾜀𪁀𞷼𜸿􍃱𓀾𮌙𢀏󐠣𦿿𯳭𠀠𰌄􅿿󡳪𕁿󯋸𕿑򑻟􂿟􀈔𕼭𠗔􅶽򑈃𭅰􏰇􄀯󀀆𢿞󮃬􊈟񯰂𑀟𲋽􏿰𰏖􍿝񮧝􏃑􏸢𤃂󰓦𧃿􍰈𔸠񏠉𘵯󲗽𰀠񠇜𔅀𿰟𔾐񏷿𡀟󰤄󵆏刖󭀒𝤇𝾽򑋑􌈱󱳻􍾟򯴈𓷟󱷑𧁞񽗷𑃀𾐍𒀀🴁󤿠𲏶􌀎󎠀󷸯𒿾󯴀𿯻𑴎򰜝𼵂󀫱􋀯𰃼􉾱򁇾󤄠𯴇󷀯󿻭𥶠򐀆𑴟󿼬􎽎񞫜𫀁🳑􋿾󟠂􉾞񐏬􇈡󰰥𧆒񑯳􃅡󱄕𢂁񮤠𹂐򰧮𜄂񞻣𵅑򑀋󩷝󰌅𲻠󒛽𦉿򞤑𪹁񟟺𥆝󀄒𦇾𿤒󼸢񁐃􄆯𑴃󴉑򢜋𚽀􁐊􍊏󿀑𣈁𠘅𭋱򯴥𳴾桒􍂾򮿪𚴂𮐗󸷢򏰡𢾍󐈨𬻏󏜐􆷾񿗸𮺝򡼎𙸑񑬖󤶾񭄌𸵮󯔟󢾾􁏱􆊐󱼜󸋬􂛮𗃐𒻰𰷝򞰝󱄞񠏑󵺮󝴫􈶎🃵󵴞󾌯󹻲򞤎𖂮𐿬𓽠򮼅􆉐񡀘𭂟򰫷𭂞􀴀𱃍􍠘􌅀󡛦𒹾񽷫𵉾𿈚𬿎򿤔󼾂𡀠􋷑󎨝𓇡񯄓󽄀𱐅􆸱񞬔𡼾🟪󹺾񀸉􆄒򟗧𴼟򞋪󳿰񾴑󼄐򁛲􎊯𿻑󨹣🣰􈷿󡟦𑹠󏇣􌻠𱌍󮀾􎻔󾼑񮟵𐃐𿋥􍿿񢠘𴉎񐳫󮀁򾟮󧈑󽗶􏷽𿧿🀿򿋺􀆯򀛵􂹡󮛴􀸟򮛜󾂐𯏶󮾟򒏻􍃐򐣿􅹽򢧶𗆯󰐃𿾀刁􅼯🸨􀺠񏟲􁾱򠯵𤷿򀗬𤄮򿘆󯼟򾻿𐂿򠨜􋃁󿣲𽿒󑘈󱼁񯧭􋾰򾈩󱆟򐓾𙃲󟯺𷂲󀣺𒊰򯤋𥸠𡟻𐃑󁬕􄼮𿈅􍀯󲻶􌆞򐧻􂼠򑘌𛾰𢣻𗀡𰔓􀀞񀔄𙃢񯰃􎁐򯜀􊾾𰄆󵆠󀘟󪁟򍼑􋄐񮓷𐊂񟛟􄿟񞧾󳄟񢷺𖾞🤁𮁮󑀠𙿑򢘊刃𐐩𒿠񞼃𙀢🳿𒽏񱬐􋽝򠀦𔾠򂧵􀼏򐣩􇼏𒐧􈿏󮧼􉄏򟨎𕇑񯼃􊶮󿧡𑼎󏸘􀷲󁄀𭂠󐿷𑂾󰸕􎾠󯨃􈼍𢧾󸄠𢟺􂂿󟇜􈿭񯘅𿾒󀠰𧀎󟰕󸃀񝴂𡽀񑜣􆁠򏨡𛿡􎜑󪁟􀀟􎹯򠋗𑾂𾀂𮆑񐘂𗂀򟤅󢀁󝘅𞅮􏯾𳂎𠷸𧾀󀰢𓃐𝬢􈋐󯳽󽇂򰟳󣿯񰃜󳄰񍫦𣿀򡨑𡼏󰔣𚅿򀣡𝾯󱠌𥀠𯐈􂴀󏿹𘂏񰜆􂁭񱰢􈂍𰀍𧺏򠯭𙹑񂀂􇀾򲃽􌄐񁤙􎽰𐏿𕿀𲠬󽀑򂧿􇶮񝷺𢀰򟷭􌄾𰇲􎉎񯬦𗂱刏󲀢񿻻𧊏󯳽𣇠񿴔󮃏񐗿􊸿󯈢𔻂𞤪􈀲񱫙𘿂󠠃𙿰𐈙􆂿󀻺𐁞𐀎𘿯񠃻𘇠𰗭𠻀𽿪􏵭𾫿􌼟񾿻𷵮󀫼𛺑񂐂󥾁񾰃􎾏󱳿𑿏𐜁𓹮򐏽𥻞𰐄𗀱񰔞𖁾񾧴𫻐񽯣󼾠񭈈𕀀񯈂􇹍񑠗󳈢򠜩𠂂󭀊𖄟𢏦𡃞󿰗󶄢𠇣󩽰󍀕𝈯񭄃􍿾񏨮𧻠󀸌𡊟󠬎󶊲𝇫􏇎񯠡𭈐򞈌𤻂𮌏🼂󍳦𰷏򑳘𯈢򿷖𧈱񢜚𥃢󱈂𹿏񠃜􌺍󐌩𒀏򲰀􋼠󑸅𠉰񂳺󼸿󲏔􈀠򡈢􌿠󢴤𹁒󐗵𜀏򒃼𫃿󡨔𖻐𑔆𐿽󃃶𓿠𰈓𓻑򠯤󲷒򠐁𢼂𿗴𪂏򯟿􌿂𿸊𡈀񾓱𓺳🇽󤳽򡌃󮌝󿐡󟉐򜼊𜵞𯘢𪇌􀘖󧃯𽷹𧾭򑛟󹋭𾣣󼈟𮈢󲄡񾼋󱊬􀧯󸄁🫝𠳲񲏑󸄲򾳩󢷞񝰝𵋍𑷐󻿢񏬁𸿭󡻽𑻏󡯷􎶰񯬄𹿟󲣚󷀰񁴄󳷠𿠃𣸢񿷳𳉱񰋺󨇾񰔎􋇲򟯽􏀁񀇻󸈟򯷾󵶐񯴛𝂱򟻽𒽠𐟙𐆢𰰑󧀡񱴝𑾑󰘆𖀏񿸠𙄟򠠕􉾮􏴖􁾁󿼂􇋿򿯦󸻿􎇼𒸒񡻵􆴠򒐄𱹎󏃻􈺏񠗷󮿁󁜁􌄏򮷾􍺂򯴀􋾰􀃿🂰󰃽􎀲򐌌𺾱񁷝􆳿󯘢𘽿󎟼􊿰𯻽􂊁򏟴𘃠񏇾󺻏󱔃􎂿󠃷󸈐񠛠𐀮򾇻𛁑󐼩𒵽񲓫𐼍󯄰􅈰򭻚𕀁𐨁𗀒񀌀𞼁򍷸𘊒򐌂􄿐󰰆􉂐򝰝𒾝񰣯􍉀𰄫𜾰󠀇􆿮򎃽𯀟򰄥􏄮󏼯􋿟򟴀􏽾򠐄󰇏󂋦􎽠𿗧􍾲󒀘󷀠𡗬󰾲򠤞󳿐𲗻󬀰𠸣𔾿򠯾𒿮򯻸󲀀񏟴𔉞񟬞􅅯𑳿𨂿񏸃𐽠񟤃𲀓𒜆􍊭󐨂𸾑󱬃𫀠𰠐𒾎𿸩𖹍󯴏𫵐򐃶󪃟򢷷𵄯􍤒𮆰𮨋󮈐񿨔𓽟󟰈􉿱񞸋􋿀𑐧𡃏󐀉𖀑🋸𙆾󒄨𙋭򾸎𖅀󯤑𐋯򟃬󻀎񁜁𑿠𾀍𐆀切𝀠𡓨𤀏󿰀󡹲򡋺􄾁󐓟𾅠󟷽􉸟񰟻𘽰񀔅󪿁󀈃𥴟󰐊𥊐򀏹󾆞򰄇𒸟􎯝𗇑󍀌󠁟􏣘𖃂󐌃􎁑򯼥􄈠񞸆𒿾򯿧𯿮𐀅􌿐񐇵𱾏􍰓𐄰񢬒𔅝󑸄𣆽񑳻𢊱󎣽𕀲򟠄𑹐𝣾􎇾򟸅􌸡𿫼􃇠󂗾𔀰񯿚󬁽񎴕𥶯󡻟󾿟󢔅𒾟􏗿𹻭𠃖𧿯󀏻𙇏󎜀􍾾򠏾󰸂񐋷󣁏󞤞𡾑򟈍𕺂𭴏􎅱򠻣𓂠񭳩𐀰񐋰𑿭󟃺􎁝󮏵𐷾󭐏𐿠🔀𦈐𑳳󵻑񯳶𐺿񿳴𓿟𠄖𑊡󏀃􄼟􁏿􌀽􀟒𠌞񢤅𗉯򾄈􈻰𒤍𞁒󁣽𘿰󳃕𯌝󯬎𑅀󲰥󶿀𽧼󠻐񟗽𷊑󎫽𱄢񀜧􇁡𯗤𯸂󟠫𕉢񮓶𮆂񁄝󱿱🧽󴂀􁴖𗁠𩈚𘾱𾯻􈀯򠳹𒀢򐷠􎸱񐏨􃄏􏻥𴼠𓀥󲂰𿐓󨾏󱗰𦆟󯴀􏾠򰌙󢀯🻢𢽰𲻤󫴰񐇼󼾮󮐃𔻿򝘂𖴿򾌆􃆏󰀀𔅟󡠋󥽭򀇾􍸿󟗳􆼐񀓽𔾰񏏚𘁲𲛾󧁽򝛹􍊮𿰆󨊀򠄌􈻟񐋟􊾍򰋸𫾿󐿹􎈰񐣷𚶟𐀐𴸡𿜀𒂰𽳿𒆞󲏿󱀝򀰋󾼐񿻳𒀾񯐎󲋀𑿝𖁱񰴔􉃎񰄈𒽟󀇝𶸐𲗛􌇑񂈜𓷮񑰃🄢󁨂󭈿𝨀𢂑񾀀􊈰򑇽􅊝󰰗􁽰򠤇􏆞񀇽􍁂򠋡𺾀𿣡𧃐񁌤󲀱𯿽􎃿򽃶𥸀򐀚𼿟󰨃𑺏󍄄􋿀򟣾𫇮󰋙𭀞󿸗􎼽񽐡𒈞񲟱𕽎􁜪􎽟𞋔􊽠򐀡𕿠󡨀𖼯𑇿𒇂񟀭􄂯򝿷𯊟󂷬􅇁󟸈𯉏𠀟𕽯򰃣􉷿󝣿󱀰񏤉𞽐􏴙􏀿􃇻􎾞񏨇󩀿󲜁𬁠񭨩𼁀􎇦𵀁򏏪󷿰򐻞󫀿򝰁𫀿򑷳𗂿𐄃􍿍񾇥􏽀񟼈𚃝񠇧𼉯򏫽𚺑񐔃󧀿􀤁𹼮𾠘𑀂󯯹𫀯򏷽󫿰𿳹􊁏􂔐𖵿򀃳𜉁򐗛󦽐𱜚􃽠񐗼󦵠🋽󲷏򯤝𑺀񠄊𩁰🸃󸀰𲀣􍽏󰈀󴁑񑗿𘈽񑼢𐼠𠨅𖷀񠄂𓀟􎟹𩃎󂄐𠾯򠘥𝄠񀨕󻂰򡨏𙁱󽐆𩃲𯈜󪉡򠌚󶵢񰤡𽴠𡐟𬽀󑈊𣃟򯐃𢅁򰠘𣇱񠗵𷵲󑘄𢿑񐋷𣼎񱔣󩃁𾴙񁈽𑌛𥁞󡤙󪴟󯫱𐿮񏷩𪀍򠔄􏸿󠛕𤄐񒠠􎶞󐠒􊉭򍼃󭄢󀄄􉺱񒛺󪾑񍰃􎴟󏬆𔸲񀫿􋺟𿸂󫸟刊𖿯񰈗𶿒񱄆𡆟󐰥𰾀񎔈􉾠𿯾𘿭񐇗𐾿򱫽𠼿󰤁𐀰󿼃􊋱񠗑𝁍𮟛􍾿򾧦􋺽󞨙𔉒򮏝𗵯󢻲􌽱󿬜𜀮򰀊𐀰🜂􊻂𾣚􉀯󾳺𪸀񟏼󱷽󟯙𤶿򿳲𖿠󏨯􊻯񲿻𪻐򀟠􉄱򠈯𕿠򾳾􆁯񏘃􈷀𽤇􂇰򾠮󽁑򝷷􈾂𞰏󱾁񿻘𞁀𲨈󺁀𝷵􋄯񑜁􍀠刈𹿯򠬚􊻿򀄈𐋁񭀃􏶁􀠈𗃏򠰅𽽮񎬋􉁁񠋾𓿾𡧼𜀀򀔂􏿯򞏾􏴎񿷸󭇂𐗥􃵟󍗑󺈐𾨢􂹐𾐉󡾠🤅􎶟􀄣􉁀兤󦿯󢈠󤼀񀀄𧀰񾈅𠽞򐨰𔹠񝣽􎉯󿷼􋈯󯘤󱼮򁌃􉄿󿠕􋻠𿯻󱾟򯈫𙿑𿈁󺽝𮏶󧅟򠈉􌁑󟼍𤋲🿮􇀞𯯽𔀾𐫺𞊐񡃴𕅿񟷴𸇏񮿻􊀿򱷛􄼠𢼆𳁎񡼁󽀱󠛰􍾠󏏳𛽐𝼜󾽁駾𙾏򮿹􍾟𱈉󧺟񯣒􉺎򐗨􇸢񿣱𻁎񽰈󧋾󐴄􀀱񿛳􀷯󠄌􃅎򁈀􍽞󰋱𛸠򠸀𝻏󿷣𹾿󀓙󴽿񲇵󧁰󍗱􎼟򑤆𜾠󠠆𡼿𭷽􈆟񞏶𐻱😘󪴝򏇖󶽟𰓚𝿳𐌏􄽲򽣽𡷂󰬍𢀠򿸒􃾿􏜠𖾏󢌑􍁭򑠅􎁎󞃗􆃮򾳾𜻞􁗞󡽀󟏓𩵀󑣻󷀿🇪𐅏􀗹󾷏󎳻􇺐󯠓􃽠󡧽𓇁󭘁󮁰񭐞𬹟񏔅𓿎󽌅𘾂򁼘󠿏򿏙𑺯󰧭󻀰񎘉󾼠򎀑󻼝󿬣𪂏򐰑􃸁򀛫𘃍󑃼􈹲𾟻󮽟󟠌𿃽𯘚󽉂󯓧𫾐򢟫𡿟򏯣􀾞񯠎🸍󏰟󺋏񞸐􆄠𝣩󻷿򑧛􏳿󢯳𨆯򏃛𒈑񞴒󰾯󞠝𺷏𯋢􁆾󠏼𯾾򽫸𢹟򢔠𒂏🗚󼂠𮋵􈈾񑄂񀿰񰈗𤁀񐟥𢼰󀄐𴄎󞼮􋁾󟨂󼿎𭸊󭺐򀧻𶋃𯬟𣈭񏸤𠋯󁬏𼆒🌑􉋏􁘁􄵡񠨣􉌎󠯯𝋠󡰤𚀭򱈛𗂽􁀚𨀞𱄒𠃎𯻯󻄞򠈄􂹒񏠏󽺒򏄁􇈟𐤆𙋰􂟠􋁱󭬅􇿟򮿶𻈒򀐇𧼒󯨂󺻝𐣪󺅟󀄒󽿾𐇪󱈱񾯳􅋏򾇭𖽞󯯼𖼾󲐤􈻠񀠄󿹮󠳫󻺿񞓫􊽠󠨕󿃡🴄𰹁𾼀𓂠򐻺𙶏򐃪􊁐񂠥󠀀𮈕𒅝򢈤􈅟𢔦􍅀񢫾𠃡󰼏􁁱񾈂𘿮󰨆𙶞򑀜𞼰򮠊􊾀񀧠𐽝񠜧󯽀𯴏𞂯񰿫𖄁򍌇󪇀񀈑𔻿󰘙𒀰𯐅𘻱􏬁󩀀🼖𱴐񑯔󟁐񏏵𯀝񯃜􍁠󐇔􎁐񎴀𬾐𞬀􎿏􀄖𕁰􍟸𣂀񐋘𒀞񐜙𓴟񐀁󣸏򀴃󟀠򰌂𙁓🄘􋴰󯯰􏻟𢣯󪂀򰀎􊁑񁜕𕵰󠛙󽋍𾸤􊵠򾔠󴂠򍓧𪹂򿌂𢆎󿈙𐼐􎴀𫃞򲓴󨻠򮤕􂂾򒿿𒅠򂏵𬽿𿼰𥆁𯇶𭁰򮤊𐋿󎻺𓀀򍳾𓅀𰤞􏺰񠈃􋀿􏫩󺿯񿴀𨇠򏠅󤿱󿰀𣀁󯻕󺴿𯟫𐾱񿸁𝿡𿼁􎅰򐯼󲆰򠐙𭃍񰏿𒄰񾗥􎽮񏈝𪿮􍿡𑀂򠔅􉾒󐌎𷁀𡻸􌿎𐀚𾾀򏷻􌈏󠀬𾇯󮇷􏸿򡔒𐹎󏸃𠁡𯼃𫀎񞷽𤾠󱋻􊂟󡄆􋄰🣷􇁿򏻽󻺁񍏹𓀁𐌑𡾱󀠋󻸿󾟜󺼏񓀂􅁟􍻽󱀍򰌝󷂀񐧻🊰񏴅𘀲􀏻𐹏􀌃𪀢򂤥𮿒򁈗􎾐󲨥􈽭󯄱􊺯󟛸𝾯𐓲𙿢񢏾𝾰񂧽𐄡񏋽􊿰񰬁􁌏󐏟𰊠󐗱󲈰𐴪𓿀𰣐􊸎󑘄𯼿򿻽𐼒򯷩􊿟򂿻𒅭򞬀𕊯󟋹𒁿񮸎􅿢󽸈𲾽򟬄𞀮񟬓𦾿󮌁𵀏􁨆􏾠񢫾􉿢𯓧󭿠🯯􏂯򰌱𘇐򠓽𐋯󏘂𑽟󰔂󿀽򞷻𑅂񐰅𒾾󰰄🁏񠠕𒾿򭗢𓋑򐏳𩂰񠄨𐂠𝿕󡂯񒄔􉻿򿔌󧶰񟸊𗉏󏸒𐂡򞳱􈿏󁳲󻸯󿘇𘀾򯌀󠇐򏻮𐇁򏐀􋃀񿳹􎴟򁻠󤁲𡄅𔻰𿿩𑂐񯬀󧿰𒔔𒁒񠀃󵺡󡤂􅂾򠀂𒉟🸕󯿭𯯫𕅮󐌃𤀾󿿽𯵟󰘂󶷐񠈉𰈢򐐈𘂀񭫭𙂡󱸖􆁏󂋗􏾂𰘂𙀲󀏷󷈠󾜏􁹮򒧥𱽀𐄓𜁞󠳷󻼀񰃼􆋐𱄙𷌎𯄁𿺟񎠆󤶎󣀀𞈱󒏯󼇰􎬓􀽯𰜌􌀭󏘃𪼀𠟰𖿏󑃩𐁞󀈢􅴏󿬒􁃀􁿻𖅯򐬀𝼲𿠛󣼀🿻󺋯󎯾𐻂󟷾𚷑򐗐𠀀򰸊𢿝󑨑𗶮񎴡𘺽􎣝𔄀򑯻􋾞򿄋𥾢󀴇󽁟􂓴􏴱򯧼􇂟񞠁􀇠🇮𿀝򠇻􌊮󮸠􄿎􏋳􎅯񁟾𫅀򑐖􁼀񰴌𠈎񰴒󷅒򟼔􌺱𡐄󦆯򀛷󳅿􍴅𰆮񎇟󶉭󒼓𛂠򟳮􂇰񞧧𨻐􁨫𒄞򾴍𯼒𰠎𡅏󡣣𠶮󐬍𰁱򰇾𷄮􏷾𾽮𭋳𓽢󟴁􈿾󟧼󧀰򐐏􎂀񱨏𑼠𰀟􃵭򐌏𛇿󑘁󦾐𮿿🿰𞤃𣸰𰀆𓸀񿴛𓁠𐛚󮾰🬝𓈰񏷾󹀯󍨃󼸟󐘖􋽮򠨂𒷀𰗾𓴯󰜑󴁯𝳴󵺢򯫰􅻠񠴆󱼰򽫳􏁏򞷾󲋢񡄚󹾓𠇟𪃿򀀂󰋱󰜦𱇀򟛲􀂯𐯴􉄐񠼃􀂟񰏽𞽎󾸁􆅑򑬀𗌀󲸘󹀟󭨄𙅰򠧻𛿱󯻻􂇀򭜤𖁱񐏫󬁠󠜆𕶐𯼌󟆰𿌜𒅮󽴂􉹟𡸃󫊠󱰅󦀏󂓼𕿰􁄇𘵰񝼃𓼂𐣼𒿮򯷾𴽍򮤄𐂍󀈆󲁰񡀥󥹠񁓗󾂐򀐈𐿐񐀂𾁱韠􊀯󲟽𘹀񐧼𓁝򏷽𜂁򐈝𥿞򰓠𒀎񍰣􋋾􂛴􌿮򐤜􉇰🼏𔿁𿻺𐀲򞯸𑀾򝋺􍁡󢨖𐿏򰇽𰋟򭸉󫾞󯰡𘄀🸩𑁏󿰥􎃱󭳺𪽏𿷥􆁒񏻫􌁿𮋹􌆰񿣻􍽿󠀢𷵟򞛪𠁝𐟾󲃎񁌗𷀢󠗑𨿟󎳪􇅟󮟟𔹯󱻤􉾿񒠚𶿐񿌪􅾠𿷫󱼠񮈀𼷮󾳯󲀟򿓽𙂁񲃰􍼱𰈂𮿐񿷽󸿟󀔢𐀡󐏞𓶿򿷺𡿠󠧘񀸀񝧦􁅰񑤃󡇰򠐋􃅏󟨐􏃰𠋷𘂠򿯭󳁠🰣󳅏󰌅􅁭󝸅󢵭󮣕𔴯𠴄𛋟󀀇𔴟􂰕𤂡󯷹󻈒򞋢􀉠󁀃𜼀󯌐󴃎񟷼𑆑񏘠󾋀󐘎𖼾󀔗𽁮񰰂񀺱򟣳􂂮򑃮𹈡𐿽󿽿𐜑𡹰򿄆􇇡񿰃𔽑🼏𠁁򱰡🄭򰃸𒿂󏧯󰻰񿬣𓂏󏼕󻁰񀃺𕇠򏤨󹹐񭿣𗂎򎈉􉺑򯜂𘾐񱃾𮉯𝨀𒀾󟌃𚆿󭨂𓈮򰣸􏺀򏷾󧁠񯄁𓀯󏴋𣀭򯇥𦄐񠟐𓁏񡀉𕿿􁄆𓃐񠇾𛾿󎠀𐀏󰈂􍀡𐄈𰊁򏼓𰿾󟔑𖀣𝷝􋂯򲐄𐾾󰫮𒻐𞬙𑿝񿷢𖀡򡸇𔿽򒬆􎉡񿤃􋿯󡄇𖊟󿸕󽺽񯻠𱽀𿯔􊾿򐄮􎁯􎔐𚾏𾰎𨀿𯋶𛃐񾧲𘀀𿘈󰶀𐌖󴈱󌼎󹂽򰴝𥿲𑗵𖃃𢧕𠿎􎔇𶃏𮐮🁐𱈈􄁒𐷩𝼿󰓩𢀂񐠂󪾡򏈊􂅝󁈇𯁐𐇻𖾾񐼊𕆒𠈏􋀁򐠈𢁯󠃜𓾟򒘋𔈾񐤗𯉾򏯪󥽀񯈃𔿠򐫮􏿀񏗼󴼠𰟧􌁐񐐢󷁮􀔀􊿠򏧗󭽐𰀄􂀞𡨌􆂡񑌔𕃽񯨀𓹀񯴃𒈠𮠆𰁰􏛽𒈰𞟸􍷰𐈀𠿠𱬓𒁂򞿿󱂰󮜁𾈽🸄󣿎򿻗󪸒񰃤𗈟󟫺󾾰󀫹󱸏󠋾󭈰𠃥􀸞򯤅􎁰򁛐𓵝񀔞󺿯󯨑􎂡𰈃𐿽񐄧􎁠򒯶􌼒񀟴􃽿򀔊𓻯󏸏󣹐򒄌𕈮󿠌𖹠􍼋󹽑󁀃󽈏򍴊𐉡񎳹􂂯󀐔􅀐󀨇𘼿򯰅󦽑󀟬𖁂񀴅𚁽𿐁󳃐򞄣󼄰󂟽􋂟󾷽􀾍񯣹𝺱𝳻󯿐񱳷𝹒򀯳􍺠󀷵𧅂򏤛𔹽񐨝𜶟񿔛𪴭񒷻𕽠𠜔𒂮􎣬𞃽󐀊󠂿󁛶𘸡󁏳𗅏򏟲󧹱񟜊󶇑󿷺𒿞󭴜􎾞󏛞𜁝񭷻󽋯􏧾𐅠򐋾𑂐񽰁𒅝򾃾𬵐񏤅􋴠򂗫𮿐𝘩𤀮󍯒𬿑𐘚􍾿󠃿𯀰𭗟􋂯󝗶𑁑𽔗󧿟􏣗𓺲󿷖􄅮򱠂𡷯񯰂󵿟󠇻𹁀󐀜𖈟𯓳􈂀󾟴􈁀򏫶􈀾򃃥𝹲򯼃􂃡򰴤􌂀񿗹𝄀򿬅󹺰򂠦𝀏򟌢􌾱򎼘𛄐򐏱𚽀񀏶𱅎󀛽𜅾򟼊𛺯𡈯𓻡𱠄𓵐񟌏􈈿񢛟𣁑񏸅𖽰𐳚𖆠񐣾𔁀񂄜􎁞󁠁𫽯􎘁𧆡𐃤󴹎󠔕󶸂񟻻𘾀񰄃󮀽򰋼󼆰񐌅󨵠񯿟🻡𰔆𒵰𡼞𖾱񀿰𩁝񲋚𐀎󀣼􍿯􀓸󱋐𑟟󿀀󡜭󾄭򏓩𐈮򢓭󪸿򟸜󾅮񠸩􌅏𐏼𬀎򞯸󽴒𰘔󬃝򢛢􌈏𑸇󿽍󡯱􏸭򡃹󫇎󏯻𝺐𯃯𾼽򁳮󼿯񯻰􋂡񑋱𘽏򐴒󿋏𐌅􍀀񟴀􀺀񲷽𒁐󰓴𕅽󰣯􁀁񿣔󢁐􁰝𒺂񱸆𔉎񏰩􊄀񂐬𖂞񀗨􊀞򱻶𐿟񑓹􏸱󮤑𗿐򣀀󯹰򏠘𨻠🴞𑈐򟌩刟󐋵􍁠񂼙𕁠򡳹𓻱򡰉󾻁򍔆𞄁󿧣󱿎􀟠🄿񐳸􀻀󡋔𨾢񂸍𕷲񎔪􍂁񐰃𨷑򠇙􍃱񾄫𮾒𽗾𵊏񀠈󶀏򟣮𒿝􁧰𨇠𲌂𯿂󞴒􍊎列􊆝񰗾󼿞񞘂󲁐񯯣􎁀𱘀𐴯𿸕󶇢󐃗𶽀𑃭󯄐񞫟𧆟󿌈􆿀🿒􍂰𿬒󮀯󟷞𸀿󱟹𱊰񀌅󺀝󡌀􎸱򍧤􎷡򟴋𒵿󀐁𕻰񒤂󨾀󯋩𑁑񑏺𞀿񾧹􋻒񞤩󦽿𑟰􈹰򱇻􈼿𠃵𱸐񏻽󡇿󡰒𡄑𽫷󫼮񠛭𘉑󟤂󦷱򟀓𲸭🸘󽾾󲗸󹵾򯨮󟾿𒗟􍅯񎰏􀾁񰿗𨂟󰟙𕀢𿻰𛿱񠋽􎼠𠋫􆸏󰯦𒂮񾇚𙻭򍠃􀄠񰼄󩴁􎧽𤂐𽯽𓀰񂄆􋼱񰬊􌃾񠛼􁻍񰻽𖀟񀃨𿁳𠬝󫵰񯼊󿾯󭐃􎁯󮸂𒹟򟯩󳿀𡴂􆺐𐈀𕀁󠋽𖈞𿷬𙀀𒘒𳁒񞸊𐊰򟻦𒆐򀰂𖹟򟘖𔁂𿷾𒀟𽟺􌾟𠓺􍇀򀰋􏁀򎛽􃵏򱈇󶅯򰛼𥹀𯯕𓁀񏷔𔊯󱇻􃴿󐨯𒂲򠠀􎀰񢔆􇇽􏴉𺆠𱨢󠂀񱗞󶀁𽏽𶿮򠛴𚁑񰸤𗀐񢣼𸀀򮠥􈿰𞘤􊿾𑐭𱀀𐈔𕼯𰃸􊉐񲸅𽆁񯻹𺁰𯗽󣀁򡄬􍃭󀄁󷿭󱌀𙁀𯴀𐀀򡃟􌊞񀀊󯹟񰀬󧶐𠴖󢽀񒀈󹉰񮄆𶆐񟬣𒷰񯳫󻀯󯯮𢿀񐼋𪆯󟸃󪁐񭬅𕶐𐜂𐴢񠸇𘹀򯸉􏽰𑃝𛀮𱿭𐹁񑐠𣃏񞐅𙼂񂜝𓼀񏯱󽵱🏱𙾁򯔗󲼯󟤄􆿢󡗺𛿽󎇿􉼿򀃴󹶡񯬉𔶱񿓱󯿁񀘊􅶞󯃑􅸽󑐐􊽡󿼣🇒񞌕􈿭󁏹𮁟󠄆𓁑󠄖􅀏𰀀𒂠񐋤𲴀񮏠𑃰𭌑𓽾𱫿𹀐𾠇𙴠򭃿𥀍󢈆𔀿􎐁𒃞򰗽𘀐򠘂󩵽𽿿𗁿󐈘󤁡񝋨𙻐񱤐󱀯􏃾𖁀񮏾󴂭󰟽𚀀𞣾𒻰𱔁𘁁󟴇􎵍񀏛􋿡񱸗󱂟󞐀𐁐񂴠􎾾𢄧𓆰񞈟􏀯񰗩𒀾🌋𗾰񡌆𑋢񍏭𒀀𣴞􇀿󰋗󾼾􀀌􎂀񯿼𓀟򠃜𑄽񝔃󶉏񐿮🂾󑟸󾻐򑳶𨽏𠧩𠴾򽇷𰅯񡼞𕾮򮟦􄾾𝷪󧂮򐛬󰻐񂃶󽼟󱔖𠿀񏼢𭼢򁄆𲃠򏓫󺇠𿀔󰹎򭳫􏶭򠠒􉻱򟐅󱇏򒄗􏻯󠃽􍀮󒃾󵀏󏯳􎿢󏬔𓻝𠃾𛅐򐘫𞇟󎓰󹀠𐷲􄶏󟠊󫂰𐏿𓆰񟯺􏀯󰜑𴿀񎧤𬴀𠘆𣀟󭗼󬾁񟸱𗴟󱴋𓶿󰐊𗸯󰰅󫀱򍴃𐃏󰏷􎀰𐌄𪿐𝈈󩁒񡬅󣶭𽨆𹷐󠃏󵹱񀏒𫹱𯿢𕸠𐈄𝿠򠔀𠽟􏷽𧸀𐔢𙃠񟼀𐵿󽤎𔸐򐃸񁿡􏈣𔂢򿯾𘾱🻳𲻰񾣑􈃍󐷾𐆾󎣤𞄯򑣶𹷮񣀌󻀟񟜖􆳽􏷯􍉐󞷹𥋍󁤀𭾡󡷬𒆰🿪𐸟񐄃𢷡󢗷𤈎񰌖􉽀򞧷󹾝󱈍󼊏𰤝𳆑񾷱𱺰𰘥󡳰􀘢󱀠񾌃󼾰񏸄􋿽򠈀󵸝𠛡󪿑򝐗󷂏򂣒𗴯򁛭𒾭󞗤𖷰󮯚𘀱񀌃􎁠󾐃𗂏𯐄𗄁򑸞𗿐񀧿􍆀񾯰𑴾򐛨𧄰򯬂𛀿򏻷𒁞񁌇𜴠񀃾􎅐󀇧𔁿󭘂𒽑񱷿󶊐񢄜𘄠񡫚𥿰󡜛􄁒𽇚􄂏𠛹𢿿󭫽󵂀񎳡𕿰𿋧𖿎򠻔󡁏􀔂􌇍𯰗􄅞󀔅󵀯󠜁𢿯􀘄𨿐񰈀𤆎􏘑󬃎󑸜󷻎󁀟𐆏򭧝󶄭򯀢󮸡򟰥󨺎􍿓𽼯󒗢𬆟򾋰󰀟񠯧􊻾򠔒󻀿󠗓𐈟򏟤󸁑򏿰𙹢𮫳󹼟𭿥󿸞𡈔𠉎󂗭𙀂𭐒𛿏𮰅𑂀񁣛𓾠񀄃𚀀𯔋𪁒񁌃󰈑󭐂🊒𰐬𷵞󐀑􅀝򏴟􊶰񿷿󯀯󰋽󲅰𠐇􊹐񀗸󤷰񰌉𑅠񀀟𓼀򝿻𬀟񁼠𘃒񏰃𝁝󀐌𢅀􀷫􍻾􏫟󿼂󐌚𞸯󰄥􎃠񯓚􍈞𡟯𨽭󲿹󦇀򑈄󬺾󎃭󷄢𰷿􊼱𰴄􄃽󿼓􏃯𮼁󰹾񟳷􌀰򐷯󷂡򡇙𮉐񂏢󮅐񽠉􏃿󲟽𰸭􏟿𵸾򝷬󧇮񰛷𔸽󮴎󲉟𐏾󥿟򀐞􉽟񾐒􈀰󁗣𜾓𐳿𐈠񞗩󷺐񍻧𰺎󡔕󺼐񮣯􋂯񠠛󻆮񠓱􅶯񽓗𱹠񏄛𙿭􀤌􁺿󾧚􉾰񽛳𙷯򰛣􍹂񠘠𖂎𮬀􉵍򯬍󿈰󒏬􇊏𒔡𙅍𯸔󬃮򑤀󳊍󒐀󮾯򎏫𷊟򢃱𥻿񞛝􊀠񒳙󸷒𿜞𕿒򐛰𫃞񭀎󶷾򿸔𞿞򠗬𶻍𐗔𘅿򐐁󲿠􁘃󵀠񠏖𐁿𰄘􍀾񠀣󹾿񰜧󹺯󽤍𘶀񽠃𙻏󾐈𔂯󀄣𔷐񯷩󪿠򐌅󻀿󯋒􌹐𿴃󡁟󑀁𰈾񎨰􎁯𠬊𑌏󐟽􏇐𞰩􋅁񞃾󹉏󮔟󺅰󁀒𐾠𿟒񀁯󱫽𴄎򰌛𽵍󯛬􁃝񰋸𕼡򞻿𣸾󏷺𲂢𰗵𜊯󠣾􏶏𰇴􀇎񟳺𜉰󾸩𛴠𱴧𙾲󢇴𘁡󑀁𜿡򟯲𘈠񞧡𕀍󀇿𚿯񠀂𖼠񀃮󲺠񁼟􍺝򭿑𙁞򒌃󯵞􁈄󿿮򯟾𞁒󱔄𓾐𰌆𒅮񰀆𓀀󏻿𕁽𑳼𓀽𠏱󤾠򾇓𢆟󱬎󻾰侻𕂀乁𚅯󰄓󮀏󯷾􌇀񑌄𓿍򿻿󣵯󠈅𧀝񠗾𶀎񞬎𔆁󎿿𐻿򰤤􊷰񡘦􌁡򀃳𒿏󽛿􊿮񱄄􍋝򀬄𔿰񁟾𮸐񢰪󳾠򰈛􄄠𐜜𔀯򏨒𐂍񍿻󱆮񾜦󺸁򾴉􅿞񭗫𣁏􎷼󽃏󠄏󽿎󾇗𨿯򝈂􁄽𠏷𱿝񐬝󴺞󰣡𣈞󌼯𨷯񁓘􆾿񾴇񁻁򾇪􅸏󟘬􋵒񑏳𜅟񮬂󪻾󎿯𭾿󮸑𐸍񐘁𜿝􁫿󴀯󏰃𑁾򮸀􍀞򀗿󸿭󐫶𹀐🫪𬀟􂃶󢆠񮯷󭼐🸀𑸐𿳪󲂏󠏭𱿯󱓱𴀰𰌅𘀰񢘆󯺡🇩􎼍򮴂􏀐񠟺􌽠񝇬󤄝􎓽󿁯󏀤􃀠򁄅􋽰񏏷󬀁󢠀𸃽𽈛𢁏􏷟𯺮󐓟𻸮𿠜𮌀󀓶󫂐󐟱𧃰򀌇𘽏򠣫󽃭򏐀𗉀󁯞𙸑𱯫􁿎񑳠𚂭󐫾𑀠󯧖􍼏󽴎𐁞򠀌󡀡񠀅𑺰𐜉󴈏󞓽𒷐󝬜􋴀񿨀󮈎񞔂𛼯􁳽􈂐񿈀􏷐𯓿𕸀񿨂􎿎󐐂􀴐🼃𓀰򰃗󡁎񁷻𳄿󾓦󷁀󢋼𕁠񭐄󬈂𯯜𔀯􎨁𡵟􀜃􏿝𿸂󰾾􀔤𚀁𞃵󣂂𡟽𒇿󀀔𐶡𾌏􎁏򱌗𔁀񿷠𑀂𾬀𖀎񠇽𑷐򾸎𑀠𽻿𠁯󝄎𗈂󰌢𳷿󠰒𒀟󰔀𓇐󟔍􆴟󯃤􈁾􎿽𔅏򲇹􊴮󒏿󼻰𞴭󡴑𝀩𼀢񰃥𑂠򾠀𺀯򱜄刟򀄂𚃟񍰃𐁿򰤬􃀾󯔑􃺐𰀬𡻂󟼣󨃢򍨆􎅱򐸒󭁯񠿸𼽎􎀰􊿰刘󩿰򿷿􈀐񠃰􏁝񾻥􎀎򰐍𱿐􀏤𧺰𿈀󯼟󮰩􎂰򠷾𑄀񀓴𖾠񀃟𯂠󀘁󰿏󍬢𡀰񀘇𤁠򳀆𓸞򏟧𗻏񝄂􍺰𐟿􍴿􁏟󩁰񲄆𓃀񎨝𑹰񀀃󤿐򎯻󧀰𲃾󼼑򮄃𺶐򰏔􁷎񰀁󧴞򠧬􎼍󀔂􃁀򠗿𭆐񐋽𞇿󰓩󻂽񟯼𓻰򎛗𐻞򐴉󦀏𯯠𔀭񐃼𖿾󿻹𩂠򒈑􈻞񯨅𒻐󰜓􊽯񿼝𱃀𿣢𕊡򏌊𗶒񏼇󬇢򝸆𔈑𱌍󵈯񎇴􆾟򽬚􆉎󀷺􆈏񿌇𗺏󿗬𙾲󰨛󦃂󱣛𼁀򯴏𢿰󐛽󾃟񟯱𴅮񯴔􂁀񐀃󺸠𾏾􉿿􀐂󻼾𐃺𧀮󮳬󤀮񡓮􏃟򾫢􌁟𰜟􎂰򯃜􏀿􀗧𕾾򍄅𒁁񁠂𒽽󑜒𓀰𠌅󷿠𮔅𧃾򏻥󰾟󠧧􋁐󯳓𔋁𾴇𭅐𐀊𐅜􀋑𖀟󱗽𑂜􂌃𹸿󾔑𮶐񞬃󤀍𐌄𙀡󑼑𚁎𰤪𑿠𑇽𮀰𢐠􌂏󐗒𑀎󮇪􌀐🻰􍷝󠜬􇁿򡼀􁅁񯳿󦾐𐏻𧀁񟄯𘅾𿋴􃾿􎓰􀂐񯌝􉀑򝔎𖅟󐃚􄄍񠬨𩂠򡈠𩁀񿜅󱹀򿰣𘅿񯇭􄄑󯋟𢅐񏜃􎼰񠰑󹸮򀣽𻂯񮴇􆵱񰔂𙋯򽰁𕆿򿀇􁶟񑀘󳂀𭼀􎹟󯸀𕃰𰇾𝀠񿏵􅀮򁸃𨂒򓃼􍵁􀏰󽾾򟳲𻼡񐜓𐶰񠈀𘁁򠠅󿽐󀠇󽀀򀘖󴴽񏬃𒂀򁯨𐴎𱳣󱁐񿌜𐁀񀌁𘿝󠈆𤹠󎷓􍈀񀼓𯇾񽿦𛾏񑻮𕁝򲤋󺄀󡗴󷄠𐏞􂽐🻸􂿭󮟹𕼎󐓩𔼟򍯱𙇿񱠌𓿞񲟨𹼱🜕􎽀𽜩󹻰󀋛􊽯🄒𚉂򍏝𧽠򝰪󽶾🌇󬴮󱃏𒆏񡟱𫼮񽨊󥀿񁈀𚿾𾼌𕄟񝐡𗵓𝳽𩃾򑈊􍂂󐤈󥶁󮗣𪵐󝸫󦸞􏣚󼋀񽘬󴄾񟘅󴂀󐛿󭄑󐐛𜅭󯟤􇺎򾯧󻾯󐔔𚺯󢋨𜿍󲓽󷹠󰿿𨃀򎫣󾄎򍄒􂷿񿇓𔷡󱯙󹾞󿐇𹽞󎸁󶼀򡻽󲺰򱈘𝂠󍸌𲺾󟈕󫇏񯠀󴁂򮬮􍀏񒣯𯁿񑼡󱷒󞜍𲊀𿼙𗹞򠗾𴀐󡐀􌿰񰛽􏿠🛟􎷂񟷳𱶮񠋗𣷀𯏕𤂠񡃡𣊰򭰃󺽠񯼘𒿰񠋘𪁠񏸂𻀰񎯸􇿿󰌇󼀝󒇽𖻞𐸇􎻰🄊𕺿󀜊𕽰񀠜𪂐񱷾𪈰􂓡𮻞񾄌󤽢𰟷󣷲􀫪🆓𓇨󻆰񮣔𻻠񯏯󦵠򿟹􋽢򮬁𗾟󎸃󼆱񠤂𦶒󞨨󪹝񱟼􄅍򿴝󽉮򡤎󧺑󟘗𦈍𽤞􉀽􂐧󴼠𰿾𖀾𰌎􊀠󏼃𖉀񐘤𻂠񮗫􏻑񑀘􌈽󮘄􊼁񍓽𖀾󾘁󵿰򿄅􊻀񐬀𔾱🸉􋂮򀏾󱀀𮤂􍾿򟰗󢿽򰤑󤾐𽻗𪾰񐜉􎁿󞘂󯾞񠟨𵀏󭿽󳺰񂗼𑁞񰏿𥷱򐌝𶀾󁋥𤾁𽃸􏽲󿣹𓂾𮬡𕽟󀜝𔁑򏼤􍀡󎣽􌁞򂏽𑾠􂜚𑿠񡏿𣃿󓄇𕊟􀈥𯉀񠠥􍁀򟳪􌷑򽓱🁭𞴎󤾑🈉󻄿񾛝𘺒򰄖󤷯󍣠󫹀򍐨𯿐𮛩𑄲񁌗󼂟􁴖𥶍񑟬󩈍𿐑񁶮񍼫󲻀󰣻𖹱򎟚􎁞񀔛𫄠󯘅󯶲𽰄𯽞󎯰𢺲񾳢𑈲񐌂𵀿򮸀𕀠񠠍𔁒򡰀𔿏򿻑􈆠񠃷𯾐𾸤𘹠񠓚𖹠𐟷𰿀𠋶􏷐񯴔􏂠򯿭𲂏󯨘󺻀񯼄𧀡񐼄󫺑񭳒𓆀󰃽𕻠򰃺𒶐𝫰𬄲񭷺𭻠󢐂𱶝􎰍󡿑󢬌􇷮𭷧𐅭򝣮󷊟𾛶󵽂򯳞𒄮򾻱󿂱􎸂𭿁􏀇􃸑򏼋󸉲𾣷󳇐󑤃􋂾𠴊󹀟񒛬󴻏򲏖𮈞񝸛􉀍𒠒󟵏󯤇𕿞񠀎󶁑򰀈􎹀𐄖󸆿󽻝𐅯򎷥𑀍򑜃𬶠񠃼𧊰񟨉󯀠񡫿􍀀𾜇𑿀񐜉𑼐󯰁󠂟񀗽􍁁𠛪󠀎𝤙􋶏󒃡􄀠򯿽􍁐񀳾𳻑󰣪𻁠񭏽􀹠񠰂􏿰刂𳊐􀋽󬀽󰰤󥾮򰴟􏻯񏻚𒻁􍃒𐀐񍴑𐀎񏿯𒀂𾧽𗀱𾀇􎺝𝇫􎀐򍜄󫋠񭋺􂺒󠛴𠷟󀔁􏁀񿷳𕄰񀸔𬹠𑳦𠆀􂛗󴸁分𩶐𰻜󹂮󎗕󬷟𠇑𙷳𡋛􎽀󟰝𯼯󿌍𦼰񑷺𮼀񁛓𢁰򽯶𽼞򱈇󩆯󯏽󱌑򞿑𔶮󡯰󥺀񡜙𿹲񮠌󬊰򑫠𕈯򠘅󯀁񠼀𤀠𐏵𒀽󓃫𐷡𐈏𖽰󐣘󼅐񂏢􋽐𽴆􅾀򎜇𱽀񀓻𓁟󿻗􌾟󿫺󨀐𐃹𯶐񀀈𡿝񽄆􀂒񍜎𓆿𠤈𐽰󏼀𐶀񂳫𞁁󢔆􍽠񁋸𒻠񠠈󰿐񢏾󯀯󾤅𨵐𲘇𜂏񯯕𥄎󰏣𢻽󠧘􈀿󿿽􀀐󀄂𪻿󐘄󬿀񐗔􃾱񟼅􎾠񍿩􏿟񟨌󸁎򲐕𘃎򏸂􎀑󰋕󢄱񑌕􌈎𰷶󮉎􎏫𣄟󡳙󪅭󱠤󹹯􍜈􀼣𐻣𯊂񐻸󰆀𐯷󨽐񁇯𜈏񰷨𘹡𰰈𜵎򒷫󦄐𮐛􉾽𾌙󱽀򠃤􋴾󀫪􈉱󲯨𴾠񠰭􌷒𠣛󸁠񮿽𚼠񠄆􏿠𠄀􆷮󠋑󷿭󏣤􉂐𲧡􏴎񝼊𖺱򿬦𕄀𑟴𑿍𠄆𐁏򮤇𓿑񾔂𕉍󟃷􍁟󯸆𚃟󎳙􉂍𠈟󭻠򿯢􊾰񀋠𐷐󞴄􈿠񏷚􎹭򠋘􍀰򞻾𐁒򞐄󶻯󢏬󹊠𐣠🁎򲓦𢁐򂇼𦿭򀋐𥁐񞬁󦀰🿚𛿠𱃜𕿭󎀠󟀐񿯿𑷒񿷘􉆒𑀂􍁱񟰂󮁐񀛽𮀟򡨌𩉿󏠟󠃁󍼢𥸞򠧺􊅭􍈆󭆭􎯝𐁮򮼏󳴞𭐥𼈿𰄬􂹿񱛬􋹞󠔐􈆞󰬍􉂀𰴇𣋎󝜏𲂁򏧺󾶲򟳰􋹎󟟽󻻝􎐛𣾍􂛹𖵢򐔟𴄞󯔉𦼡󟨜𣅰󐘖𤅮󿷳󱄜􏰐󺀯򠰏󰈱󱈂󴺮󟗼𥹐󯐰􆹟󑬒󭅁񮴒𠸽󯸙󧻿򠴩𐺿𐻬𪃀󢃙𪄢𞔥󶁁󯏓𜹏񁴐𚇟🫢󯶠񿋗𚂏𠜑𿁁򰠎𗺐򾻬󹀠󝻸𚃲񐋾𡉿􀈑󳾿񐔅𯽐񝘃󳅒󰼐𗼐򎈀𙉏򟸂𢁀񐄌󺁠𰐉􏄟󀨙􅄐󯌭󫈰򠠅󭁯󒤆𘽠񏨁􈽠🸀󣿰🳾􇈰񀠀􊾱򯴁󸉮񯰥𴀑񿗕𞾮򯔞𔷐񎬗𐺿񞃸𑿀𐌗𓀱񐈑􉿮󿧶􍾎􍸅􌾂񲧷􏿐🋿󹂏󒜬𺉞򀏡𸃿񿟿𔀰񟯭𐀀𠼗􋊡򡳦𡻱􂌅𕿁󒼚􂄑󞬃󢶰𿼬𨁁󾬇􇃏񐛕𯼽󭻝𵽂򠜅󨉲󀠡𣳲򎧬􈅃𭸥𳄏󍛭𭌎񱏽𠽮񰿾𤄞񂏵󿺱񱟻񀋣𑈟𮆎􁳙􌊢򀈁􅀲𲜂𶾰񠗭𐿒򭟲􋼂򰀁󽻏𠟱󬄀𱄉𽅏󢋝󸻟󰔆􆸐𰓝􊼯󰋶𴁿򿨒󥿿󮓿𥾏󯫹𩀾󱟹𨹾󑌡􌹟񑫾𐿯󠛲𐿏󟻏󽻡񐗬󽵡񲐭𑷿󞣲🺑􂴣􊂂𒏴𴹞򱤂󮸏𐜪𶴰󐛠􅃯𒴎𻂱󽯵􄾡𡫪𘹡󾿲󸾰򟟸󣼭񏜡󻀐𡀅􄼯򞔘𽿮򡋧􇇀𾰃𒻢𯻺󷽯󝴒􍾑񰔇󲾐򐃹􇿠𐀜񀻯􂫣􎷀񯬍􊉿񀬃𕿝񍗾󯷑񝳽􁾲󎬃􏾐𮌌􋽲򰄆􆄞򯨅􂾡񽷵𘁁򏧧󤀎򮃾𪀰𑿡􅺰𳃺􇁠𑃸񀿏򯸀󡀰򂘎󾻠񡬀􍁿󐃶􀉮񀔤􉀐󠘟𺀾󐜖𗶮󞛪𑂱𯸞𔃟󱣢𙿢񰷼𒀐󑨅𝽯򢋻𑄮񿨒𐽠򂠄𐉰𠴟󫄐򐤟􏃀򰟠𘾿󠨎􆼎􎜁𶆀󐌇𚸿򐏺𝿠򾤇􁽎򽘊󽂀񮯻󷅠򏀦󬃰􀛧􁾐󀀖􆿱񏿔􎄐񲄉𘀠򑿫𐀟󭧞􄁲󀣠􁀏񠧜𓸀򠻟𪻱񎤈􆼝񀃶𴂯󀰌􍽲񢀣𕆮􀬏󱁰񒜌􇂀𠬯𕽮󾏡𕶠𰏜󴺯󀗱𫋠󍄈𬺏󳀋󼋏󲤅󾷀򐛦🁏𠘌𨀠󐴈𮿠󎐎􂻰񿔈􊀡󏈏𤿞񟣚𚺒򮰊􌂱𐟺𔾏󭀁𢃯𝔏𓇠󭧳𐶐󠜋𻃾󏀝󬄀𾜎􎇞񜼎󢴯𑋰𣇀𿠢𡷭񠏱􍼠񡌓􊆍󯐖󶺞󰌙󰶿򱀉󬁒񰿭𞄁𾧫𨼮🏨𔁲񎛧𛹲󑘐􊃞򟤝𮂡𐋰𠁢񐓺󶀮򁄄🄡𞿭𵁐󯇩𗇯򞸔𜴑򡌍𤶂𒧼󶋂񀰈󸁱󂔗𝀐􁏨𥁲𯃷𡋐񀌋󶸮󢐕􅅟񁗿􆄿󿈀𸼐򞻚󵅮􂈚𠿐򑐂𯷽񏿦󲿠񐣾𖻰񯴂𖁡򐀁󧽠𯻭𘿞󎷾􉂀򯷹𐋎󝨄𓼍󍳝􋅐񀇦𐿾򏿜𗀑񠀊𓿭񾰅𔿏󭄔􌀐𐸆🈟󮘕󢀝񟻮󣇿򠰘𕂀𠃠𕷁􎟹􏃿󐛭𓆀򀇺𕀏򏨄𕵲򿬈􋽠񑟔𜼟󠄜𰁞󁨜󫁐񡿰󢾁𰳸𳿰񞗷𤁏􏛚𖼰𰫴𒀡򝿷𓁀񟴘􋃑󠐞𪼲񟫿󳺱񐋴𗂠刎𳿑򍗺􍊠󯷸󵀯񢋾󳀰𤉣􍿲򂰞𑴝𠔠𷽮󏧭􎻐򮰪𥻟򮰣󯊠𾳵󺈀񠇞𔄰񏸙􅀠򯟥𗽰򁸌𹇿򟼃󵁾󝷹𜅾򭴒𑷏򝫷􅉰󏴆𒊟󐈥􋿠󏈇𓆐󱴃𙀰򟴅𤀟󠘏𞁡񑈅𞃡𮰅𤈲󰜣𱄿🸊󩀡򐘈􏾿󠜆󳃯񯼅󯊠𰬅􆉯򠇔􅅰𿫸𖈀򁇥𑅍󎀅𣁰󞤁𓁰󑄁𐂎􏤏𯷰𱟧􋀎󰌒􃿿􀔄𑷟󯷪󬾰񒈀𔻝򑨡􌻢󿠅􋇠񾻾󺶮򐼃󱼾𞀃􌀀𒐄𐻎񏘆􌂏𰈅𖄁𰟹􍁾𰘎󽿱🼖𴅠𡋤𫿿򿫼𐀯󯫺􃺝񀼒󿀯񝤂􂶿󠳿𓀮򰧽𮽮򏨠𐀿󁰰𓿽󠧦𘁽񑈜􎷟񲓢􂼯𑯡𕂮󡃷󳂎򰯚􏆂񀟾𓉎𾷞𜼿󎤒𣼟󟇢🶁񯓷𝼁𿣬𐄞􀟰𛃯􏗾𩉿󱛜𧅭󡫩􄾠𿼋􉸁􀓽󼼐񑿧𿻎󡄬󶾢󐴛𙿢񀌎𦾭󯳐𐀰򱏺𰼰򯔨𑻯򡐅􉽀𠟦󷃯񿣳􄾠񠣔𴈑򠈁𡸑񎛹񀽰񟇾􀂝󮿭𜉯񀧽󽾂𢟾󼁰򀼞􎽟򍨤𗽀񰇞𩄍󁛽񀼰𒌄𛸟񲏳􅈟񠈆󵺠򐘨𣸿񐈆󺿠󐯵𑀰񀸪􏹐񟈒􅁐𰐉󨉐󎟔􎀿𐠢𐽡񰯽🇠򂔕󷾠𡸁𔸏󯸃𑅰𐜇𒿠𒫖𰀰󑌃𵇠򮯼􄅑󯷤􏴱󀘘󶆾󀧜􋇑𿸃󥀟񰏿􃸟􏼁𨆠򀇭𓹁񠃽􋾠񽻲􌀮򎋓𼀿򮋬􋃀񿸃􉀞𐈍𖼡񾏑𨅑󞳟𤿲𠌖𚈡򮔃𤽯򏼤𚺡񏜭𐻀򡯸󥃎󐇸𯀲𱓏𐶮򐴢𚻐󿿪𫾯񞠒🊾񏤄󢿾򃀊󺄏􏴈􀂑𾳝𰊐򏸥𫁞򮘕􍂐󀔅􋼀𰛠𿀰𐐂󲁰񏄅𕀭򠏽􋃾󀈩𣁁򽯢𯀱𾸞􏈒󢫺𖇑񟋒𒵠񞧥􍁐𠘞􏿮򠠋𛿠򍣾𒹞񐃞𔿏􏬂𝴠򎄆󭆰򰏳󴺯󿻻􍿠򀐒𓊐𰃷􇵐𰜗􏻁𐈮𐁐񠤁􉷠󑴄󼷯󢠌🈠𢜥𓀍򠷙𵿐񟨜𳿱𐔀󷂯󍸀𬁰𒃦𓃿񂈊􈿞񒋧󩽿󐘆􌃏񰐊􈸯񿷾𖻿𐋴𬁯򿸀􃼭󑣻􊵠𐀂𵀀𽐀󡁿􀈀􎀮󍘞𕴎🻿􄻲󿫝𡃠񽄉𽼐񝫰𯼀𐗽󸈐񰐟􎼠񠋪𐀠𠏛𱀟󯛰􋀠𿼃𙿞񐜂𱇏򀸃𕻲񯛽𒁿󿫼􍄏󑜕󰂎񀴉𚼐𾜏𙃐󠀅󴃮􏷢􅂾󐤃􇁏𱔀𮈐򠐬𠽲𰃿􍊑𿨨􇽮򱔆𬄯񟔋𐃯񰔂𦅯򰘉𩹯󀋲𕄀󟣰𗿰󂤫𷁾񞈗𖽎𡈆􋃞􏴗𧾀񎣟􌾍󠋠𳾀􀀂􌀐𐏻󻂰𮼏𓸞𐈫𑸎򎈅󰿟򾘂𧅂񍿿𱿀󀃽􉇿􏔆􊽁񐜄􎺞󏧿󦶞𠯻𖀀󿴛􃾏󏛕󼿯󀏵𖾯󏣸𒿯󠫿𕇱񡋦􍃐򾘈𜸐񡄏𘄝󡗨󥁏򰟭𫃍򰼌󽃒󓃠𢀡󮸌􇾁򠸞𓽠󒏱𧅏񱌞󺅀񽫫􏇎򟳹𤾮󮧴𞺐󏠑󸾀􎬉󾄯񰠠𷺑𿣶𥄿󡐓𖻰񟧻𯅿󐋫𑽏򠇛𒾿􁴀􏺾󟔀𰹰񍤣󷀿򱗾𕾱򱿟󱀽󮋗𐀠󠄭𵿀񡜀𵁏󟼣𖀠𾣚𕀮󡐕􎀏󟧮􋸎񠘈𡄁񎓽󪀱򯷽󲁿󀃼𮿾򾿮𜀱󰿨𻻭󿻭􅀏𡟡􎃑󮿹􇾡󯇯󶃀󠘧󽽿񰤍𣿎򒋟🴐󱯨󺿐􎸕𪷾􀄠𝿒񑓢􏾏󁳠󻻯񟸊󬃞򯫦𝅏󍼧𘶟򿋿񁿐🄎𩃐񢟔󻾭񝼀𑸀𽻫𓹰򏨈𩿠𒐠𪀏󏈀𓂁񂗺𢿑󿴜𛸠󐇗󹹽󰧚𐽍񿼃𲁎񐀂𧄰򀃿󽷀𰈚󶃲񰏿𕽐񎫯𐻿𮐙𛀏񞋯𘁍򏯽𑀭󯸩𠅟􀏯𜁀񯴔󬿰򠌀𘿀񯛴𥁟򰏸􏀐򿏬𐴓𡟿􂄎𢋿􂴟񡘁𹂏󁼈𒋐񒟾􋆠񟸍𔼒򰄉𢄑򢇴􎿢򰤐󭾲𐸝𮳰򂤅𞄀󰠏􍁰񞃻");
static const Tensor<96,64> layer1(U"񠮌񋲥󒝛󞞯򅏈򗲀񋸀󦆽򸖈󋱒􈨫󫵔𰯝񳎇񍊽򭰽󑧝򓵘񣓃󛄉򨏀񀰂񎲢񈮽𷌝󋵠󪮳󧋯򬯝񜯬񍬿􈮼򫖷򓯿񄰓󝖯񿯝񟡹󍺠񃤽𬇳򓴓򇬻󧁋񧏘𳶇󌭓󽦽񌛹񋵜󋣣󤫛򳯚񫇇󊿝􇂽񧤲􋵠󓷫󒿵󄯔򚪮񍑗񝐺򧾺󓶟򉮻󬓫󮯎񝷒󍡥󠀼󠍙󛵶󪁣󡊆󤯖󄃆񍁟󭘼𲜸򛶋򀯋󠥱󹏛󧻜󍺳񠖼󫓄󳠛򲲻󦐒򟯞󷶀󍨫򘠽񦸪󫳩񗅫󧝁󤯆񡛏񍐎󠠻󽋱񃯛򃁃󜠬𕎷𴋜񋉍𡐻񘭠򃭑񕉣󊩢𽏀񓵟񌇑򵘻򦵰󳭏񔣓󑾩󱎶񄦲񋌩󚔼󕊉󓭠񌢣󞜐󏎻񧵤񋪋񹬻👀󃲤񺀳󔩻𔎳񋬦񋥺𰌻򡓡񳯓󑜳󗦀𖎽𭴚񋰦񂰼𔁽򣯴󸂳󍇻𬎾򢾆񋮆򐼻񇕠󃯑򒈃󄹨𛏇𹻡񋲤񐜻񟁡񓭰𳁳󄿖𨎳򬈘񋲌𣤼󫵡򣯬񃋓󀾶򯎾𜌠񋇐򋈻𻭘񣰆󐢣󞛔𥎴򂕝񋮼𔀼񋣑򣯏󼃓󁽦𢎻𠄇񋹎񱨻􎮁󳬪򨼳󀡣󏎽򡘁𐀀𽘌𙿯󾃾𓿀𐨀􃂀􏔇󩽀񰜁􃅟򟓨𖾞󀀐𚿭𞣒󱆯􏔚𑀏򠇼󴻠򁋡󥻰𲠇􌺯񐗠𒸰𿌋𐼭񀄎𙀯򰟵𰾰򟯢􄉏🷦𢿯򀀑𪃽󮻸𠁝􎣛𗀿􁇿󰼟󟻴􊀭􀄍󸺰󏠊󿵟񾸉𬺱򏤁󵋯󯈇􏅏󠏻𥀀񒐘𖾿󏯰􊽯񞸃󳆱𰔊󲾲򱼚􍻲񟳢􉿐񞨂􌻽􎫘𕻰󐓩𝃞򀸍􊷠򠌠󠿐𰨈𑁡𾜔𠁿򒀁󪾾󏟴􃺝󠘑􆺀򿴎􉵐󀘉󩶰񿃱𑁍򯇳󥿽􎿼𧃟􍈊􉋿򢀀󲾯􏓰𕼰􀋶𐂮򟼈􍃢񁜗𒾂򯣴󣺠򠬪𡾯򱟟𑿀󟬎𖁿򐘁𑄡􀋥𱸍󮰡􌀿򞴋񁃡򾳣𒀡𮷾􌿰🯻􆀡񀘇󢇎񠓼𹾯򯏷𖄯󝨂𔂱🟥􎽀򎰏􄄟񏴀􀃿򢫲𻇑𠟻􋹝򟌑􋅱𠻯􏁰򀘱񁅂𰨪񁂯񟷏􏸐󐧖􉳽𾛕𻃞󽗪𣴰񡘜𨾭󠌚󻊯򿏦𼂾𡟳𞂿򀀅𦾂񡼰𳷾񏏑𰃀򐼇𳌁򠬅𗇌􏃵󨹀󮈔􃻀񝋽󻺯򁸱󧆿񟨓𕀞򒼎񀆝𿬜􆈽󱳩􆷿󂳗🂿𠬧􍹯򰓷󥀀񟨅􉿠񾟭𘂒񢄖𪁝񡼀􈿱񐰆𺼀񐜢𬾡򡀄𞃯򝧺𑾰󠘁󼹱󲯣󿾿󏟤𫂱􁟠󬴀򢿰𼷐󳇵񁼾򀰮󠂝𭳙􏀾𠠑󦸠󮗜􆌏򡻟󣵂񃇠󮋝򿏒󤺠𯇵󬅝񾼈񁂯񟤁𻿍򽴕􏀰𮳿𝽀񯻼🾏򁃺𮀿𱀀𱻰򟣱𘾝򯬈􎄝򞨏𩊠񭨐􇻁񯫻􍂠򏴈🃎򝤇𡴿񰐚􄼯󮐁􌾾򯼐􉀏󀓺𜃯򰘍􆋟񐄜􉁿𝬃󿺰􁐄𐺱򎼖􍀡򐤓🂰🼄𞿠𮫣𲻒񠔒𓼂󲤞󱇑󏋝𿀯􀀀𯁑󎰌􍅞񾘂𥽯􁋱𐵎󞟹􄁞󀬘􏶯𝋜􌸰񲣸𠄮򎠰󾉐󑗷𷽿򏫯𤾠𠫱𯼐񀟼𥀿󠿿𛁐􀤃􈀾򀿧𳿞񀰅􏾰𯋮𛻀񟗣󭺢񞐉𑈟򭈀𑾡򎤅󱇀𯐛𧀟񞠥􂅰򝘞𠽰񾯻𑃑񰔀𐅒򁧶𘃮𢀜𔺂񏸔􈀰󑠤𙿑񞀘𦺐􀬍󠈞𑿬􊉁󁌅𔼎􍧧𑁑𞷹󠂂񡳦𔀁􏛿𖆀𯏾𞀐񏰐󥃱򡐀󯃐򰟑􂃒򏷑𕿲񮘑􁶠𡌑𙻞󟗿󮷰󢄏𹽰񟰒𞇎𡌦𧹢񰏷􁇮󀤔􆁰𠠚󶂐񯈓𱀟􏬡󨷞󒋶𙼝񾬓🿱򾓚𛁢񡣹󯃐򯨡𭿯𿃘󿾞󑇯󣆟򍌁􇈯󰜁􍿏󟧶𒽐🷵􃁯񂘊󭸯󢟟𐃏󑳹󾃮🫷󭆯򯰃􊃏񠐓󿀿󠰑􊾾񟏧󶻠񟓹𙀿񿄗􄵟󟤋𦀡񃀟𧃣𒰔𣹭򒋐󩆂󠓶􋷝񑫐􀇾󲇹󢂽󍬚󦄡􀬉𠹞򮷏􀆟𒯱𙻓𡈡𠽀񏋚󼂐򑃑𒿾󏛹􏹾󮤋𠀍􏈞􄺭򟳹󲇎󁿜𡂾󠃩􀺁􏣩𣻎򐐇𙆏󏴢𞂾󯷘𥷰򟰌􁂠􎠠𓿯򎣼𓾏􏓻𕀯򏠁𛄽񿘇𗀟򰰭􈂾𭧢𛿽󾓯𨀿򑃼𠄐󐃼𤹐񿧯𰉞񟐉𗃀񏴟𙿑򁘄𔿂񿯿𓀏󀏯􄃀񿧸􈹡񠗽𩀠񒀛𦉏񝨀􏸠񡓩􊾀񾓲𮂯󀐪󻾒𽔈𰆁񠳽󻊠񾬈𒿟񰘆𦂿󐋹􌀿󿳭𑁐𯏵󧺀🯩𓽠񏻷𡁮򏰅󵹡򀈞𗂀󠏚􉀟󑌆􊶽򡈮󵾯󯠞󼂯򿿼􃁿󐃼𓀰𐏽𐿯󂜊𘻮򑐘󻿭񁤋𱺭򡣳𑺿񠟪󻻽󮜅𑾯􁤐󶽐񿜒𨿎񝫤󯁑𒐏𙇐𝠎𴾿􎳔􎀠𐀈􎾀񐰁𜆭󑰦􊃒򀠉𭹟󲇜󪿟򎠘𕺏򠐟𤽿򠬄𕸮򀔓󭺯򲏱𐽮򽠌𠼾񞘟𖀀𝐅􎀿󠏼􎹯𰠆􀀍򐧺𶾰񿘝􄅐𮀐􊿽򰃾𵸯󁋦𡿟𠏼𚁏򞤪􃈽󰤋􆃠🷴􊼀󯏽𒆏𿔂􌁡񀀐🇏򎰚􆂏򑔦󽂒𠨏𪇍񭃶􃹭񎬠󠁞󏌀󵂞􏟹󪀁𠯾𳇀񯨞􏶰𢜍𗇾󠐇𦄯􀏳􌄟󐤛󽁏򡐨󨅿󱃢􍁱󡿲􇄯駾𓼀󀔟􌇎񟴕𝀀񿀚􌇂񡿓𖾿񰨝󺀎𰳴𞀏򰓹𐿏򀓿􍀿󡨔𚁂󰣷󱿱𡨃􁾰񞳯𲻀𿘝󥾰򮴂󹄰􎟵𕾱􁐃􃉀󎤕𐁏񁫚𘶟􀀆🂟􀈛􎽿򟸔𕽎򰓵𜁐򲈅𖻍󰈌𸵰򲈣𦽰𢨏􈽁🬎𩽀򿋽𕈿🸨𹶁𑼛􎂠𡗸𗁯󁗦𘿏򱿽𙄟󞷾􊼠𠔋𝄽󮗻𒉀񰏥𤽝򁳳𐼲񯨃󫅐𠀥𑅠񠐁𜀏󏜈󸽑𽠊􊇏󑀫𥉮󾛻𕁽񀬈𢀡򠘘𯽱񁇽𝴀򟜣𚿐󿯕􅄑񟏿𜸢𿼚󴃝򱌆􅽟򠀗𚄁􁐜󨼽򠿶󯷐򑘋􎆰𐀀􊉀𠏼𓄰񟯶𗁿󂟫𣂀񝸖􌀽񮿹􉺎󯻸󻃯󑐃􎉑󰓶𘀟􀗫𘄒󏜭𔅐򿰙𺀁󰇫􎁿򰈆󯀠󟴀𔿠󎗯􅽟򒐐刜󡟷􁅽󏗢󵅠򠯨𷋒񭻽󻷀񁜊􎀮򑏺𯉟󰸠𱃏𯗜􈶰󟟨󺽰񟴀𑁿󐏼𒿟񿄁𕊞󝇻𓉰򏷶􈂐򾛫􊿐󾄅􊽏񏧺𠂿𱈃𔇎򿼤𙹭𯋘􎄮򰻾󼀾񟬑𐂲𽃾𐃐񠫼􈉂🿱󬸑󰀀􅹠򐣒󦉏񮓵􂃐񏔞𕽠󐌄𕇰񯓹󦄰鐕𒺐񀠀𚸠󏘇􏊮𰜈𓅍󀓲𚀑񠀈𔼠񐤉𳷞󟨞𰾟򍌅􃻱򎀂􍻾񿳻󼁿񟈑󬀯􏼒𨀱򽈝𙃮􀴄􆵰󁠆󯵠񏜀𒃏򰜁􋂰񐫭􄾯򢈡𩼏󲫰􎂡򱟳𧈍􏜌𳁐🏥􉄁􀌍𠿟󝨓𕿱󢫫􉿯􁃙𵽟󰸅󹽯󐟧𤀟񏏽𣿟󀠊𕁂򢇞𩀽󀫿𕷂򑇗𵶯򐔢𔊠񞯽𺂐򍸈𓀒🇿𲽠󱄋󻀠󞷖􋊰𝟞􏀰𯇴􏂀󀃵􍄀󐇿􆇁􀘗􍹮󐜅󿼀𒜓𨃠򯨚𕼎𿰩𭅮򯻿𔅁򏳠𴸾𲛴𔂍󍴂𩽽🄌𝁱󐿺􇂯򮸀𛃁🼈󹅾񰐄𱿁򁫐𩂽񢃶𜿭򮏩􌶿􀴖􍿏𿳿􂻀񯏸𗽜􁌉𑂲򰔀𘻿󎌀𖉏󿬈􂀿󰏸􈾟򯌕𽸭򯴤𥾠򯯧􂂲񞇻𗋏󀟫𠀝򐀈󸽀𐋏𞿐􏬂𤿎򿬏𹺟򐫸󦾰񀧿𙇯󿛱𑁏󠛬𝀀𐟿󵁿󟜡􎂲񡘉𤹰񐇺󴃽󞿰𔇐򿏡𛁀񮰘􎾢󢈏𤇯򟐂𡿱񯫠񀇏򿯩󨀏󰄀𥿯񁯼𑂭􏫟𕿒򾸈𝵮󑠓𓻠򐼉𵋑􎬄𢄟𠳸􌀱𰟹􈺱򲘕𣁟󯐜􊂟򏸐􄾰񿬘􋼿󰌍􋀎􀀉􌂐󎌏􊀯🜇𤽿񲳻𚁿򠐂􀅽󟬚󵻏𠄁𔇯񰔦𙷝󠫡𖾯򁀈󟼭񲷺􈃑򿣼𖁟󠿿􈅀𐐁󯀏򿓹󿿱𐣩󼄾񮿮𚽒񐜋🅀񞿜𒺡󯼀󫅟󟿷𘀽𾀈􉃎񿼖𓸾񭸂􍽱򯳽􀀎󯴄𩃿󠬌𞼾򟳠𵾯񮿗󾅿񯘁􆿏񝻽󳁟𞿳𫼀𐐕𚿂𭧰󾿀񠓵󩈐󭨇𰴰󟸁𨷟􏸈􎄐𐌜𠂱𬼪𩷯𐣽𚁽񑀋󧽝𯛸􄈞񿻾𠻀񱘁𓾐爨𒂍񒛺𝃀󟟚𜿯񰈏󤿐񏼋􀀿񞿽𠀠򀼏𚀏񿯬𛿮𢣾􏾠󏃰􁇏񿏻󾇢񍟸􋂯𾫹𒀾򱈇𗸏󲣘􅀟򂨛𛴀񭼜􍂟􁋻𔃰𠗰𒾠񏘄􄵁󢗨𔄱񰌈󻺱𱈅𨂟򲴁𿈟񀫣󶾽򐓿􍷮󠀥刀󯓪𞽐🛳􏽯򁷞󸿂򎨈𳆑񢐐𴈣𯻧󤽮񯀣󳴮򿫢󱋰𮿛􀇞󯏳􍻰򑌎𑄒򰳬􂾀𰨫𪺏񡏡𳸭񐿠􇵍𭳹􍽍򿼇𫅟󀤋􉀐񯟬𱄑񠿢𬽞󟃩𮴐򡄅𕄏𞃿􋂮馧󧄡𞼀𥸑􎧤񀂀󀬂􌇐𡷸􎾎񠣹𬶰񠫾𐽏􀌂􂁐񏇾󴃿󰀔􈽭򮠑𴿟󰧸𚁒𰨌𙊎󏟯𜿐񟼉􏅠򟳔𹷟򟳢􃄝𐸖󴼞񿘋𣆁򲨋𻃒񯼗𥺞񢔀𴽮𿧣󾷽􀇚𣷯򁈓􁷟񏐓𕅀򠀘􇻯񑈚𞀞񐔛􋾰񀠟𚹿򒈠𰂠򟧰􊿯񀈌𔀂𱀄􆊁񁬓𐋟􀃮𪇯󎴏󫂿򀘌𐼍򠌁𓀑𯬅􊾲񀗻󩺰󞓐􎾽󞷱􎂐񁤖𚃝𐰃𙶏𿷮󺇡򟣻󡂿򿷒𱃒񂗨󩽿󠗸𓿎󠿷𓇀񀼀󯷱򟌊󱺐򿣔􆿀􍿪𖀠򿼣𞅐򭃹􇃎𯼂𓆁󀼗􁂠󮷹𕂱𱓷􌶮񿣽𫿽򭜌𰵮񒗾𬂁򡌊𝃠򾳿󾷐𿄅􎆁񠔞󡿰񎀆𭈀񐘀𤅐񀠃􋽟󑇰􆀯򞣾􃀐𾟱􈿰򾬆𨾐􀀊𲀀񽸓􊺿󯧗􏿠񀼝𗈲򐸣󩼐񿔮󯿎󟔡𨂐𐐂𠾰𿌀􈀰󱳴𓀑􁯔􎁐񾐁𐋠򁠄𶾏򯷳􆊑󽰀𔁿򟀅􎀡񰘇󾉎􂤕𗀁𝜋𗂰󠏵􆁯󯴉𔽯󏨑􍾠񀯾𝂒򍿓􈷠󰜂𚻑񏳱𥃟􂋓󳄎𯰐􎂝񱛽𗅾󿼉󪸾򽫮𔃎񼿿𴀰𿯮𑿏񏀈𐄏󱜃𥃠𿴃𚽭󏓮􈂽󜼋𜺑󎻫􊁱𭻐󻾰𐈃𔇐񿀁􀆠𽯱𚷎򯄄𗹞􀸔􆆝󁈇𘁑😂𤂟𠰍𤿐󀓤󺷡񰛙𥿀򾬓𩾁󮌏𑴱󭯬󵀾񍔎󪻠򐇮𑵝󭧕􏶯񡤁󯂐𭐌󪂲𰌃𬉿󀻸𓾰񠄌􂿏񒃬󣀟󝇵𔀾񁈓󩆰񐳼󼴍󰻻􋁿𿜌􂿠𽐃􇈰󠣮𫆿􏤨󼿮񐫦𕸿󠘇𦀠򰷿𛀡𮳲􌽠󮠔𪀾𞣻𕻁񡗷𠹟􀀩𱂡򠀀󺾡𱬍􌿲򟈀󹿂󀛢𫃟񐧽𑹠󂘂𡀿󐗺􉼱𠜂𐃱𿐁𩹑𞳜𑶞򎫜𬄰􏃩􋀿򿤊𦅝🛝󲄁򰐇𙿏𮟨𩺭󽰕𨃠񠋶􍾐􏣝􉁁񰋿􆆰򠼇𨁱􀈋𴇝􍰈𵶰񀼚𖉟񍳖􇁏񀳯􉶐􍟲𪃑𠃾󲀑𝠜𜾽򑠍𠀡񰇠􈃏󀋹𔻁򰃹􉿯񀃽􂀀🿡𜄿󠄛􏿟󭴕󼂠򝨋􎋏󿟙𶿞󝼀𔂐񀀦􊀱󀜖𐺟󐬋󷼿򯟷􊁮򟸁𜾰🬀𑄀񏇾𘁀򟴡𒺀񡧹􏽏󯤃󮊐򀨂󨆽󱐞𑶐𯏷𠾰񀏴􊃟򱣙𮺏􏌖󰀑󀇩𽸠񀐀𮀀𿷿􅁀𞤕𗿱񐴬𩀿󲐂𗼐򟈚󻷀򀨕󩆏񂈇􈿯񏨉􍿱𱀁𩶠󡠞󪀯񿜄􌅯󯐂𬀿򾿬􏀟򟷸􏿀򯌀𛈞􁟚􍶲𠀎󯊟򡐠𷃀𐿸𔺱󯴨󯁏𠔅𑶠񿣩𕂯򐿽𜄍񟀟􃁰𑻬𑺱򟟰􀀑𐔘􍹞󐣶􏇍򽔍󢼝񍰉󾽑񽻲𭉢򑠁󫹀񐏵󿅮򑇹󶉾󠣦󿿯򡼕󷃞񯳦􄄾򮌉𖄝󏣶𙽮򿟭🁐򐸋󟼰󰇛󰆁򎷲𝸱򑔆􆴮󏿗􊿽󐠆􁄠𠬉🽾󒣸𲄢𐻹𖀠񭤀󢹮󿣼􂼏􀜋𜄀𑨁􆂎󾤫𬾯󾳷􆼁񾔓􊁮򠠊󡉲󍛲􉀾򐸡𜽯򎌧𝂟񒔗󱃰񀳾󴃍󟐨󧈐򠟲𛿟刞𘀰񟐂𔿭󞃶󱁎𾋽󿈽򿌈󤶟􀣷𢺁󠿽􊼯񽋽𒀂𢀀󦊭𾛴𤁯󎴙􃹟󁯗𕿀󑬍𙅠🸉𙆒􁰐𜋢񞓚􄶀񯤎󼅐񀋐󠽰򰨥𳅡󐿙󭃁򐏲􆷯𐧕􃿭𱳾𢅑󾠋𾃮󞫵𓁏𲘅𗾿󑇿𒃯򏿴􉊞񾻿𮺠򰣻𪻠󭘁𘿱򾏔󮁐򀷞𕄁𰗻󪄰񡧿󪵑󡋾􇃁񯼩𕄲𰗺𕁝򰃽􈁀񀃾􈻯򀰪󷵠񿳽𣀯򁇣𧅾򭬃􂄰󀛛󨾍򮬐􋼐𯿗󾀐򢈜󧹭󏯵𹺰󑄋󵃾󀔁𴻟󐤀𚅀񏨁𧀟񮰩𪳰𒃠🇀񑣶𰿮󀫸󷂮󰷯𘺾򁄊􅀏󑨘𓶎񮋨󸼠򰿵󥽭򐟳𨃠🤂󭾰򀠀􃾰񰟬𖿒󾷢󪁾򎼇𖁁񯠦󳁠🬣𻾞𱿼𣾀񑓷𕿞🔈𲻲񎏱󼾏򞳩𓁏󝤈󸿀񎯨􊼰񐏷􊾀򱐃􏊏󭠌􏁰󿷽󰅿񟸚𠽰󀼌𧽭󠟹𕼀􀋿􋺎𠀣󽹐򡰜􊾞񮴇𓂰󟟞𓾯򱸁􈀀𯓾􈂁🣻𧄾򢤄𥻀𿴨󷀟񝟱𐾐񝼠􏃏򝴈𜵰𰗼󻹟򭘤𨸐󱇾𝅗𝅥򀧗􇂲󡴆􉾏𰗲𓀏򯸏󾽏򏿧󮿀􀐊󳀿򒋨𣿑򐗾􄷱𒏯𛿮󁌎𙿟󿼃􁾰󰐠􇂍󠟸𥇠񑓾󻹲𰋺𒻏󠃯􏀐񀛶𘾐򝴎𜽯󯔎𒼐򾜍𻷐񏣲𙆰񏻜􋿏󠗙􃿀񿬎􈆞񁨐𗼏򀃬󠂒󿸌󲶀𐣸𚿁󑌃𨾐🌓𜾽򯋫􇀽󒀇𛸑󱿫𩵏񱋱󥀒𝯻󢅑򞬜􉾰𒠍󼶭𐰎􋽀𭳖􎅰򂘠𠀯󡔜𐃠𿬂𒁡񞻷𘴮𡿴𕸡𰠉𓵠򮛤𨽿񿟖󪆁񟿹􀾑򀌅􎈰򠘏󯇲񿯴𚂀򠋽􄾲񁃨􊁿🬄𘄠񑌀𖅱񐌅􍽑򒘅𫁯򐷟􌄰󮇢􊁐󎓩􀻠򂔑𠵯馧𴁐刎􌈁🠀􁂀󰠫𞃂򽫺𗹭񏯹􍿠񐔃􄼰򠃜🅟񰀰󧀰𿛨𒊁񢏼𔄟𯨟𡾏𿈇𓃐𯸍󸂏􂐐𒿑񐗷𨆡🰁󥵡򀤇􃸐𑈊𕀠𱀃𩂑򭐧󽶯󭀏󻼑􏰅󭶏򱀗󱃍򽛥𜹝򀫵􁂯󐜦􅃏򐸗󱆡򠴗󧁭󰤕􇷏󐠡􀁁𐫾􈀯󿧼𘆁􂯯𐼣𞻶􃂎󠟦𳽠󯣐𶉐񐏸󱃰򾄆𓂽􂟺󷇎򿀌𙀰򢓮𚾏𰴇𳿯򱧾𕀟񯷳𐁐򐰉􈊐񂼟𓈞🠅𔄁𭼛󳾏񱻶􍾂򿷬󱅏󰋺􏵑򟠛𡊠򞛵􊼱񰰀󢂰􏿘􏿒𾐆𗄰򑬆𒿠𰳷𜅡򍴅𬷿򐜎𗄟񑇯􂂂􏸫𳿟􁷽𩁑񏣺𜅱񞈔󦋀𾳸𚄱󀿑🶲𑠂􌂂񯬀𣃁񀰉󷂀󱓻𰷿󠓒󬶝򰛱󿴠򯤓𕻬􍏓􀂐񍜇𬺰󐐂🻠񑰘􍷁񰻷󲽠񮋺󨇾𰟿𫂀񐰊𒄀񀫾𠽠񭓾𫷿􀴣􋁒𡋷󿾏󿼀𝽲􀇔􊂱񀼚𫾀򁈓𓴒󀷯𜵟񰜧󿃡𰀟􀃿򏘫𰁏󱨍􍁰򠋹𘻒򍫩󳀿󠋡󢶿񟐋󮃿񠃲􉂏񭬃𫿐򎌀𚾰򟛼􌄡󐸡𧂠򲄚􍀐񐌂𱀟􎔕􏽏񟻯􎁎򀓺𑅏򑧯𓃰󐤅𕉀󂬨󻂰򰧞󸁮󟻥󬀞񑀅𒈱򰘘󷇟󂗼􆁮𯜆𚅎򞃽𝾁󿻮􇃐󏨁󼻎񠈓𗅭𑄂󿴿򰟦𞾀񎴇𧿮󮛖􂼯򁣵𠿮򱄇󢽽򍯝􁶟󍸋󼀀");
static const Tensor<64,32> layer2(U"󻇌𫲫򔀻󲼿򺯀󗽷󌮐񝲼򗻈󋭼񼴓󥬣򛏔🣌񌨳򤦽󲒊򣲗𱹋󖳸񶯛󢏫󌭈񝬽󍪪􋷞񁂋󑆞􅯟򞸾󍏴򲤻󢚅򃷛򊕓󥓌񃏩󤂎󋠡򯖽񱓀񻺫𜤓󧳓󊯕񻒏󍬘򵂽򧀓򻬽򽰻󣹂򆏉򠜚񌂿񷰼񵳠򓰾򃜣󟎎񞏉񃎚񌛏󐈼𚡕󓰄𴗳󙨚򛏏񔸁񌺐񛠻񝷚􃯛񇋓󗉬򛎶򒰱񌂳󄐼򽢇񃰠󘰳󁂢򧎸񎪤񋹅񚄼񃁯򃯎񻗓󔖉񽏆𦞒񌞶񔀼񋠼򓯿񎍓󛜥򑏅򆌐񌁯󏠆𗁰切􈿟򏴎􅀯󰃺􃻰򰔌𙿟󠈐𓾠🠂𗿐𠔆𝿿򠃳𢼟󀸃𚿀𿓵𔾰򀌅𙄏列􊀰𠋸􃀯񿻵𒻮򿫸󸼰񀇵󷾰񏤌𚁟񎯿􎾏󰘇𘾰񯻾𔁰🜐􋽞󟴊𓿟𿫽𞾰𠐆𛿀򏴃𒀯񯗸􏾐𰀅􏾏𯷽􄽀𰋺󴂀򰜀𔾞򯧻𓁠񐐋𕂀𰌆􉾿𐷷􉻠񰃿󾂰򀘏𐿯󟫻􉂏􏯷𔿰񏜄𚁯􀇲􆽏򿏺𐀠񐠗􌽿󰌄𙻀𰜋𑂿󏛼􌀿񰇿􋀟򎿶􊾰򯯺𜼿󯳾𕀰󐛻􏃠𐄃𡃁𐔊𜄟󰨓󸄲򟼉􍿯񌼂𙂐𐟹󽽯󰘀􋂟𰰄𙼠򯴁𑼀𯜫🃀񯏞󫾏󎓧􃾾񿳽𐾟򏸈􏁰񀓹􊀐𿳡𙀯򿘊󻽞𐇹􌁟򰟮􃿯􀏼𗀟󐫽𝾯󰗸𘄰󮨆𔾏𠨂𕀯􏸄􊁰񟣴󶸿񀇯󿾀🋶􃿁򐣲󳼏𠃿􇂟򮻚󠻠񡈁𐾰񐛽󽿠𐇩􎼯􎻹𖿭󯿺𔹐𞇾󹺿񏷳󮻯󏗹􅃀󐛻𓀯񟤆􋽰𰏭􌾰򿿽􈾯󯋴􎁐򿏹𛴭🐅󟳿񯿏󡻐񮛗􃃽𭇴􋽾󯤂󼼯󀠄􉿏򐓴𖿿󏬀𓿟񟿹𑹿򯓵􄾿󞟮𑽏񏜇𕺿𰐊󷶐򿓢󶀱𽧛𗃍񍀍𚽮𰌒𕻯󟘊𝀏򠬄𕃿򿠈􉀟񐏿􉾠𿤑􅂾󏐄𔼟򏔃􌼎򯷵󼁀򏔈𚁿󿰃刟󯜆🾞񟤜𙿐񏣫􇀑𯋭𒂮􏐅𘀟󿴓􎁰񠧹𖁀򎣮𝅀񀃻𣀯󯸒􂼏򐃤􁁟򏣼𐿰񏗾􂾠𠘉󼁠񾣹𖃀󠈀􍀀򿻺􇽏򟤊𡁡񠘏𠄐򁀎𫿯񏘕𬁰񱳴􈿀񏠅𚂐񰛼𔂠񰌂𛿟񿸊􉁯󏄍🾠𰟼𐾏񿜀𒽿􏨅󾿟󏸀􊿯🼃𐁠𠘃􏾮󐌋􁾀򐷴􃿐𿬂𘽞󯰅􁾯󏯵𘁐񰇽􊀟𡈌􋿐򟤃􇆁񠃽􇀰𰀑􊁿򐗳􋁰񯴆􄀟򠌊󹁠򑘄𘁿󠌄𕿿򐜀𙂏󀈌􈿬􀃷􆴏񐘇󟿯􏗑𲾏󝃫􊂌􀘀𔳿󰃽󟾯󟨆􍀏򏰅𗂏􀗰􂾯񿼅􉼏񏏽𜾰񯴀􊽐򀀆􌁿񠌂𒼰񏣾𗺾򐃦􎂀𠏵𡁯􀌇𔽿𯰃􃽟󟈱􀹿񒷭􁽲󰋿󻌏𿯸񀵿򯐱󮺏򒳶𐼓🛨􍄞󏓼🻞򿨖􂽀񲧧󺁁򡌂𑋑񐸌𵿿򟼬𗽐򐘂􍁿􀜀􎼀񀀌󺾀🼂􏽀򀏺􎾰򐫴􌽰𠋽􃀀񀜉𔿠𿧻􅿱򟤈𕼠󐸅𚁯򟸃󾁰𯗽𑀯󀃿􎁰馧􇺮󿓵𓽿򀟬􋀠𯛳𒀿􏓿𛀟񠟽􍀏򰔆𗿠򡐋􏹰򐌀𓄯𐃼􍽿󿤃􍀏󀐋𒽯󰔄𗁿򿧴󽀿򁔂𓿟󮣽𔂟򐘅𕽀񰃷􉽰񿻾𓿿򏤄􋁯񿗶􄀰򯻱𓅐🔀􈀟󾯺􈿟򿃿𗿿񰀃𒁠򏛤𐁮򟷹􍹾𿘂𒄀𠋿󾀰񐏿􇽠򿏸􏽏𿫽􌃱񿛺󻿯󟃯𝃐񟛫𗾞񯄇𔁀򐘃𑀰񯸅𖀿򐘆𑇀񀛿𙿐񠋷􉿀𠘑􌿠𰟸􉀯򠋼𗾰񐗱𜺿󾯶𕀰󰏧𔂠򀇼𗀏󟠀𑽐񿜁􎾰񟻻􉃯🰄󵿏񿷿𒂯򰻺􉿟󯇹𔀠񏯽􆀰񐐄𑽠𠷻🾱󀠂𙁟򐋼𜀿󠌇􋁰𰠆􇀠񟻶𐂠𿧻􈽰򟜘􌁿򰣼𚀠򟸁􌾯񯤂􂽎󐌀􃼐񟰃􏁀𞟹𞋟󯜍𛃀𐈂󾽿󀔐􈾯򿤅􎂯󀨁􉀟󿰎󽿐󟧹𓀏򞼐􎼰򟫼􉄐򠇿􌿠񟜆𓀑浸𓀀󿨊𣿠򟴋􁿟󰸈􌿠𐸃𑂐񯫾𖾠𰜆􉾯󰃮󶂱󯘀𓂟򮫽􉾟󀐉􍀏󯔀𘀯񿯹􌾐񏸃􁂯𰧽􏿠𰯾􄁐񏰁𓁀񠄂􄂐񿯸𙀯򰋴􇽀𾷨􍿿񯫶𔹾򐐊􉾟򟻞􄁀򟯷􊺡񑨀􁈑󰓶𒿿񭴁􄾀𽃩􎼽򾃸𑴟𰋱𠅠񾬟𯁞𲠨􌻲𐿴􋆱𞼅󭴏򾼀𖽿򍟑𓽟󟋾􈀠򟰎􎿟򿣷􁁏𿗿𐁁𰸆𓁀񠔃𠾟򿤄􌂞󏯺𐼰𐇹􏺯򰇷􌀟󾯰􌂡🬁𙿎񯤈󾾯򐄊􎿏󰬊🀿񠸎𔴿򟳿𓺽򠋳񁊐򾤞𦿾󀔁𑀠񿟺𓾐򀏴𒿐𡯹𑾏򎴍􍼐񏳾􎻿񿯸𓽏򰓾𗁯򐌆𒼞󯔁󽿀򿠂𥼏󰰇􏁐񰼂􌂠򀧿𒁏񿸂𘁐񠘁󾾿񰗼􊿟񱋿􉾿󟷸􈾠񰘈􈾯𠟸􋿏󠜅􌿠󏗤􆾠𞼕🁟񿤅􌾠􀟾􇁀񐐌𔽿󰫽􏾰񏻽𒽿􀨅􌿐򏰍􋾿򠐁𑿯󠓽𒾠𯷼𖁟򀇹󹾰󞸇𐂏񏏪􌂠򀄅𖿰򏰍􉽠򀔀𐂟򰈀𗽎󝤋𜁰򀜆󽾰򀌀𙂏󏧲𖽯񠏿𛿯򟼌􍁟󯰇𡿀򠇳􉅮򠻿􌻞󿰀􃾏򡀀");
inline void infer(const float*x,float*y){
alignas(32)float q0[96];
layer0.run<false>(x,q0);
alignas(32)float q1[64];
layer1.run<true>(q0,q1);
layer2.run<true>(q1,y);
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

inline Team sideline(const Frame&s){
    static int last=-1,f=0,slow,mode,attempt,press;
    static double bias;
    static bool launched;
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
namespace horizon{
struct History{
int pick=-1;
int last=-1,goal=0,age=0,fast=0,low=12000,back=0,wait=0,kicks=0,us=0,foe=0,side=0;
double own=0.,their=0.,delay=0.,retreat=0.,fake=0.;
int prev[3]={};
void feed(const Frame&s,bool reset){
if(!s.t||last+1!=s.t)*this=History{};
if(reset){
if(age){
int delta=s.scoreDiff-goal;
if(!side&&delta>0){
own+=clip(double(age),0.,180.);
prev[us%3]=age;++us;
}
if(side){
their+=clip(double(age),0.,180.);delay+=std::min(fast?fast:age,80);
retreat+=double(back)/age;
fake+=double(wait)/std::max(1,kicks+wait);
++foe;
}
}
side=s.p[0].p.x==4500;age=fast=back=wait=kicks=0;low=12000;pick=-1;
}
last=s.t;goal=s.scoreDiff;
++age;
if(side){
low=std::min(low,s.b.x);back+=s.b.x>6000;
if(!fast&&s.b.x<=4200)fast=age;
for(int i=2;i<4;++i){
kicks+=s.p[i].cd==5;
wait+=!s.p[i].cd&&sq(s.p[i].p-s.b.pos())<=250000.;
}
}
}
};
static History state;
}
namespace horizon{
inline int plan(const Frame&s,int normal,int press,int direct){
auto&h=state;
int k=h.pick;
if(s.age>=18&&!(s.scoreDiff>0&&s.left<=67)){
bool now=h.back>=.68*h.age&&h.low>=3000;
bool history=h.foe>0&&h.retreat>.72*h.foe&&h.delay>31.*h.foe;
if(now||history)k=-3;
if(s.age>=75)k=2;
}
return k==-1?normal:k==-2?press:k==-3?direct:k;
}
}

namespace rescue {
// Check a possible cut against the game's stepwise integer friction. Use only the current in-flight ball.
inline Q drive(Q v){
    Q best{};double score=-1e30;
    if(v.len()<40.)return {std::round(v.x),std::round(v.y)};
    Q d=v.scale(40.);
    for(int x=int(d.x)-5;x<=int(d.x)+5;++x)
    for(int y=int(d.y)-5;y<=int(d.y)+5;++y){
        if(x*x+y*y>1680)continue;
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
inline void pursue(const Frame&s,const Pos&z,const Track&track,Team&out){
if(drive.closed||s.age>=110)return;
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
if(!pred.k){drive.deadline=-1;return;}
drive.goal=pred.shot;drive.deadline=s.t+pred.k;drive.target=pred.who;
p.u={double(pred.x),double(pred.y)};
if(pred.contact){
p.u={double(pred.first.vx*100/97),double(pred.first.vy*100/97)};
p.b={pred.first.x-p.u.x,pred.first.y-p.u.y};
}
}
if(s.t>=drive.deadline)return;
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
assign(out.a[i],roundedAccel({v.x,v.y}));
continue;
}
if(!drive.index||drive.goal||best>7500||!kick)continue;
auto&r=z.p[who];
Q delta=t.q[k]-r.at(k);
Q accel=delta.scale(std::min(39.7,std::max(0.,delta.len()-315.)/pin::tab.reach[k]));
Q q=r.at(k)+accel*pin::tab.reach[k];
Q u=(i==lead?q+(t.q[k]-q).scale(290.):t.q[k])-d.at(k);
Q orig{double(out.a[i].ax),double(out.a[i].ay)};
Q result=(orig*(1.-.01*pct)+u.scale(40.)*(.01*pct)).scale(40.);
assign(out.a[i],roundedAccel({result.x,result.y}));
}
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
static constexpr int acts[]={2,10,3,8,0,5,4,1};
static constexpr int availableCount=int(sizeof(acts)/sizeof(int));
template<class Apply>
inline int prefer(float*x,Apply infer){
float logits[availableCount*4];infer(x,logits);
int best=0;double high=-1e9;
for(int j=0;j<availableCount;j++){
auto p=[&](int i){return 1./(1.+std::exp(-clip(double(logits[4*j+i]),-22.,22.)));};
double q=p(0)+.12*p(1)+.065*p(2)+.07*p(3);
if(q>high){best=j;high=q;}
}
return acts[best];
}
namespace returns{
static const Tensor<192,128> layer0(U"񓴕񛶶򹶳󞍰񤯒񟇻񋉫񺎽𽔻􃵠𣙻󎳥󖏉򺶟񍴵𰎽񋰆򋷂􅕫󡄛󒯚񛋭󌙞󼬼񉎗򫶿󝩋󠃅򔯕󷰖󌚄񖈽򤭨񫶚𚵣󘞺򤯋񫆺󋝩򢈼𵊔󋶑󵚻󤉾𩯟񛋱󌢈񄦽𲈘򻬵򾺋󞩣𓯅򭲔󋳠𒊽𩴗󃷞򂋫󠉀񣏑𡵭񋆰𝢽񑦚󋱴򩎓󨦝򷏗񈏁󍮢򺞽񀫭𛴯򑷛󂝦򙯜򦸞񍙱󖰽𤑩򋷒𒹻󓞭􇏍񮣖񍣻򽒽𕳪񓮶󵕋󢎔񍯆𺂫󍉲򐪻𲅡􃶋衠󮔼󅯐񥆫񍢼󉚼񌍛򣲯󉥋󛎅򙯃򬬆󍾙򼸼𞷹𛵟񺭋󒀩򼯖񆻧󌜞𚞽򧭑𳷗󐼫󡭹񓯉𹕰񌸱򛞽񹋼􋵧󒇻󥏕򽯚󬥢󍻱􂺽𐖌񳮥񸫣󨓬򇏘򈆈񌚐񚄼񜄠񣶲򺑻󫩃񧏕򴣨󌽷􉞼񮹂񫴨󓬃󔃆󻯖􏫷󌙤򭲽󉤙񫶻𨪃󬮑󿮹𙅀񍊎󿒼񑌃󛰡󮓣󏒗𯯞󰬒󍦯𝂼񌷟򛰙񡩫򹎮𵯉𞙹񍪛󽦼򊒱򛷄򫕋󿻎񔏝𿸣󌍾񺒽񂥆򻱠񪤳󗧇񾯂𝉖󌄰󳲽񎢃􃴁󋛫󠏎𜯜񁋚񋊀󁸼󕒎񣪥񁈣󓧡񏏊򗄦񌙒􋤻񲣀򳱱񺂃󔙾򿎹񸚮񋸾򠨼򇄸𓲷񴓓󖕓􃎸󦿦񋞈񾴻񊡓򳰲񭶓򳳷򯎳􏟩񊧾򩘻򡂡򳳍󵾃󉜃𵏌𢄍񌳳󰐻󨑁󃰑󭉳󖙷􌎡𷉬񋡊󟬻󸉿򃨋𴼃󍋊𜏋𾇌񋌶􀔼𧫛򣭇򱲃󆡎􅎴񚓭񊳧󂴼𣄓񳰋󩽳󆴯󦎶񕼝񌫯􀀼􅲁񓰂򪶳󍠵𒏌󿸕񌌭򡰼񦣏𳫖󗼃󍒂񏏀󤰌񌔗󑔼񸐟򣩗𜄃󑢓񛏄𼬀񌋆𲌼󌅡󓳏󎸣󍳲𣎾𽄒񌇪𳸼󚵲򓳱򳋓󞠶󺎲򒣗񊞿𥐼񩐙𓮄򛆣󞻢𠏋򌣣񊷜𐈼򆴐򳰑𐱣󀋜󴎱𣒂񌡭􅔻󶌳󓱦𕄓󞻇𵏁񮢇񋔸󂀼񠂖𣰔򰁣󔥇󦎽񚪈񋅣򲤼󋳠󓲂򛺓󍉠𷏄󉼉񌽮󫼻񣒝󃭍𾭳󄂁🏈𐊁񋣽򕨼󥲏𣭾򏻣󏧿􂎨󿨋񌽻񔸼𵰓񳲫񰰣󍤖񞏉𤔑񋺍񽰻󕯀𣬟𨂳󚉙𦏎񒀙񌪺􆀼򇜁򃳊򻶣󍥗󣎶񰞑񋘣񡀼󞡢󳲢񂿣󀘡󋎴󥔐񌵮񏤺񌫮󳯐󳃿󎻠𔃟񲓨􅋠򿨋𦁝󾜭𳾎򞜢𷻞󰃠󷾍𲳔󹵬􎈛𢽀򝟳󺾍􎻳󺷿󐏚󵄡󃇽󮄿򿯺𔁁񰄇􂂡󠼡𛉞𱧮𒷏󾯳􆾏󞐀􃾾🌆󤻡􎻐󯹾򰗓􅻞񎯷󺁾󟄃􍸱򐫶𛆿𐃬󽁿񯿜􏃟􎏴𓼐򀋽􊁿􀋬󷁠󰔃􎂡񎌄𐊏򠀄𖁯񿿺𝹑򰜄𕿿🠆𚁯󮗸󾿿񠇜𘀀򯧽𕺿򱠉􁀾񟛲􍃰󐬐𐀀􀰀𣂐򯻹􂂾󟔔𖀰🯾𖃑򿨄􌂿򾸍􎁏󏐒𐿯𯼇􍀀󐈁󻃐񍣫𑺰􎫷󡼁󏜐𿿐򰫯𡄰񲌥􄻾񿿨𴁏񰀀󾼿󽤤􋃎󾧲𷄏񐧟𙺾󮻿􏀢󞓸󣺟󡜠􁳳𯐞􋾠󂻻󻾠򜼢󶺏򿬜𔃽𿴂𕂿󯧗𕿐𿬍𤺯򞌈󿳿𡳤󠾀񞗫𒁐󰜇􏷽𮳶󯶠𿃵𓃱𐛱𡻿􀀖𔁱򐸇𓾰񾻺􉊯𱌌􆁰󯜋𒃾󠣺󼃟񰇼𘺏􎬀􍀿񱨈􉂿󠗸𝾎񑇽𗿟󾏻􋀒𞷽𕄐􏬆󤽏󏗱􅀰񿯧􃊿󯣨􆄀󢬂𣀰𠇾􊀍𞸄𕁎񯴈🁰𮛸󹃐񐜇􌿟񞜂􏉏󏔇󭾯󍃩󽵁񑿲𴁯󁼚􍼃𞻝󹂟񀨁􆉾𞯶𖳿𾟬𷾐򽸆𙼑񿯸􊹮򯯶󠁯󁐓􊀽𑌗𢽰񑗽𜁮񿘃􋴏󀇼𖄾󒣒񁾯򿠂􂻀񯧼􉻟񰓶𘋢󯃹󺺾򮸐󫺿𿣦􂄀𽟛􅿯𞿪􉸢󀏭􊽐񰣲𙺏񮼀𓁿򾠄𐁀󿰂𥼡򿈁𕁠𐼍󧼏񰣣𓻿񀫶􉿞󯣵𒃠🗺􂻿򯃬􀺱򏠃􀺿󏗭𜾟􏔁􁾿񏯞􂻐🇰􊅟𑇮󷼿󏗯𕀯󟬅􋀎󿗴𡼎󟳠􈻀򽴊􋽮𿫹󻶿򀠁􀁽󟛑🁎򯰀𑀱򁓺𒄁󏨁𒻱𰨌󻃞󟰄󢇡𐟰𦃐󞯽𖹐񑟠􍼁񠔥𛃱񎟮􆈿󰐟􊀒񑀀𫁱𐟧𤃁𰋫𰄀򰫹󲁽򠳱𝾍󀠂􁆐󏋡𣽐𒔄􈇐󠰓𒿂󀜢􂀁񀿏𩷑򠜒𩼠񯫗𕾐򢐅𻸱򏫱𩌐凵􊿠🧬𐀠𐷽􈽯󀷶𕂟𽋺󫽟򰐇𒃿򿯛􍀿򯓽󿾿󮟯󸁑𐣰􈾮񰨈󟽏􀯵􈼮󠃹󵂏򿿥𙽏󏳵󨾰󀏺🾠񏟹􎹐񯨃󵾏󏬄􎿠򏀁􎁞񯏷刁󿻗𕽟􎴃𗼱󏯿𓳿􌿰󫁟󝻲𐂟󟓻𫾿򾷵𜿁󟋸𨂀𯼍􎉮󁈍𔾯򀣾􈾁􏛷𳿁񀃮󿽟񾐈𘀿򀋴􋽰📷𥾐񟯻𾃡񞿷𝽠󠜄𗂿򞯶􍀀򾐌𜻱򿸂𓿟􏻳􍀏󰏾𓼠򐜏󻂏􎳵􈿂🫹􊽏󯃻󻼟򐘂󾁑🸇𕼯􏣨𑽐𑐏𷀭󿇽𔼱🯽􏀏񭛞􁇯𯓵𴂾𐿣􋂏󎈐𚼢򑀍󥾀􀗼􅹯𣾎􌁭򳇏𙾯󠴃􋅯񟸈𴼡󡻘􄾽𞳺񁁿񁤇􅊱񯠙𴼏󮛬𚾞򁷵􋾀𱼀𜆐񏬂􁿎񲈄𘺯񰰒𕻰𠬒𖅿􀧡𙆐󭄘􈃏񐟳𐹏񰣢𑂟񀷝𖾞𯃯􃾰񠗳󴿟򱛦󰄰񾟭𞹐򰃚􍴀򐬀􁌐𰨌􎷑񐬒𔂿󱄨􄁽􎼪􇂿󿠐𞂁􏣯𞽮𮻾􃀟񠴚􊀿񟳹􉂠򯳿􁂰𯃩􈄎󐟹􏁟𐟽􎷯򀘁􁿐🤣󭾐򾯺𣿯񡧼𔴟󞰐𕼎󾀂􍸟𾈱𳁁򍌃𒂀󱄆󺆞򰓹𘿏򿰂𔌐򑃾𡼭􀄐𤃀𒜠𭺳煅𑾱𿴁􈁐󞗨􊀑􂼓𕵱񽴃􎻮򞳸𞺰򿀰𧃮􀼈𭁏񿔄𒊟򀔁𖂀򑃗𔀿𐠇󟂡𿣶𔀀򐗾𝄑򰜋𔿒򀜂𖁰񠃴𗾠񀄀􏾰񎸉𧼰𰘁𓅠򀈐𝀮󿴀􏾠򏛼𲀿󐤆􏀠򀓾􏾠򀐁𕿀򐌁𖀀𰗾𔾯󯴃𡿠􀐇􂂀񯬅𑁿󐌄􄀟󏴀𔀰刌𕁟􏿹􋿯򀣰􍁀񐠃󾁎󀄈𑀯󐘈􁾿󠄂𖂟򿻴󧀠񏟾𑿠򰃽𓾠𠳮􍶰󯌁􍁾󠧪𐿁𞳾󱺰񏗼􌹿񏃾󲿏񿳿𠿏򿟲𠁐񏃸𠿠򱛫𑁮󮫾𓾿𿷽𓁐񁀎𑀰񯫭􃀀񯐅𔾯򰛸𛽟􏻴𜁐񯇹􈁏󿏺𐀀𞃭󰀰🔂􎂏򟴄𚁿񯤓𙁀𰫹􍀰🼀𕂿󟼄𢾀񀈟􊶠񐋾􈀏􀈍𰄠򍼀𕼞􏤑󿀟󰐇􊂀񰣹𘀿񠛶􋾐𞔀𖀰򀟾􎼐󀌃𗻀򰸂􋃰􏷾𒾱𐈃𑾯󰫴􅿟󰟼𓿁𞻾𗻰𐀃󦿐鬒𐽠𰇽𓿀𐓾𐃿򿯲𚾱򐋾𕽡𿸋󹂠𐤇𓾏􀐄𓁏򐐛𔿿󀇽𩁀񂈏𒾰񿴗𖿿󠨂𓸏𠌄𜻑򏬀𕀰񰀈𒽟󀇾𓁠򏜅𒁏򟗕𓺁𐈅𞽱򏘁󿂏刌𑁯򯨃𜂑𐓾𢀏񠋺𘁯򟴎𑁐񠷰𓶿󰀀𐂐񡈎𒁰󾐌󷾠𐼝􉺠𿬁􇽠򟴂􏾾󰐍􋃱󰠁􈁠񾳴𕺑񟣢𑿟񟈀𐄁򟬂𠽡񑰀􇁯󁃺􃻐񏳤𔀏񐜈𑶟򏣸􌿑񡐜𗼍󐬇𑂟񞨄𡿐󎼒𖽞󀈔𧽿򿫻𓀯🸈􋄯򐋲􏀀񰨖􃿏􀈄𘃟󀀃𞀿󯧼𞿱𠗿􈽟󟬇𖁐𠘀𔀟󱘃􈼠𠗿􎂀񐟩􄿟񰧿𕃰󠄄󤁾􀐋􍁐𐀆􅁟󯳺𕂎򰈅􋀐򟳮􋿰򀄀󹀟񐛾󿻀򰴌􏺯󿤎𥽯󯻻𒂏񰔉𚿰𐠃􋿠􀠎􈁐𠟽𒁍󰰌􎽿򿬀𐃟󀇷𣴠񿿺󻁯򰌆􈾏񐇸𐀿򠟽􌸠󏸈𗾯󟣮𕀯񯴃𳿰𰐀𗿏򑃺􎿰򠈅􋾿􀌀𢾀䬳𤀿󰐂􎾱󟠄𒀏򯼁􋿏􀳼𘾠𐌆𖁿󠀂𓾟􀋾􊀠𰓼𙾀𯻽𑾿𠠃𕽠񡘂𱀰񀘃􏽿󿷽􌂀𐈣􇀯򒗹􍺟󐷷🿟򡠑􍁡􀇤󹋐󏛡􋃱񏷻􁽯򁓼𤽯􎔀􉄠񰄃󾿟򟈂􉿯򒈂𓿎󱤐𤼰𐰋􉁰񠄅𗀿򰼂𘽑򰣴𞿏򰓽􇽏񿰂􌁯򐏿𑂟򟬖􈽏񟈃𭼐𯻾􍃿󂓴􉂀񟈀𗽐󐟺𕾲􀏵􇅐󱌇󼼏􀰊𠁏򢧷􍹐񠬃󼿟򲔐􌂾񰟢𔀱񐳤𿀁򭃟𕽯󿇭􈽟󠜆󥄭񯛿𐻡🬟􉀀򯯤𿌜􀨕󩃀񂸦𯄁񏸱🾁𓀉󿼮𿘀󮆀󯻺𡇠񀸝􋾿򐏶󤉐󿴍􅼐񿛸𒿠򿤮􇿽򀐔󱴰􏣫􆿟񾻷􃿝񿴎􅺁󀄆𤀟򐯶𮸿񲋷𗾍󱬔𪼏񟸰𡼎񟴖𪂀񏐋𗀑򏻲󩿰񟠣𘄯𿀄󯀏򿛽􌃯󯼝𱁟񿳣󼻀𿌄􃂰򐛺􇿯򐼀𥀏򟫿𙽭򠋱𒉟񯸁􅁟򮛲􁂢򏟭񀿞󯿷󿷯🤉􍾍󏫡𑺠󀫵􆸀🤪􍸿󀰋󴵟󁄍🻮󾬝􉀟񑓻񁾟󡬩𢂰𾷿󹻀􍜇􆌟򱤃񁀞񏣼𧀠𰓻𑴝񒷵󹇯񀳘󲿿񐟻󴻯񁛭𛽡󑀃󩌐򡘌􉾀򠤚𗾰򿘕𐌌􁄀𪄯󞗿𵿿򡈄􌀀🃽𚆐󀘁𝀿󟼉􌾿􀄂􏿠񿨈𑄰񀇻􎀯󀏯𑀀񐫺􏂀򏣽𙀯󀸀𕿏󟼃𔾰񟷾𰽰𐔅𮀀񐔀􊁡򐇿􏁐񂠁􄁿􁰀𐿰򠏷𒿿򰤃𓀀򿷻􊀿󏿽𚿿󏐄𓀟񀈅𒿟󾟻􈀀񠀃𖁰򀗽𒀟򯷠𐼏򝘇􈼠𐈁🁰򠓵􎃯򯿹𓿀󠜈􀁾񠋼􍼟󏗪𐿿󿷯􆅏󟛴􁀀𑓽󻀯󎀇􍼟򰛼𚂟񀏮𖻯󟼆􍺯򯸁􆿾󰋸𓽰񞨈􋻀񐃿􈾀񀣴􋀟򐜋􇀟򠏿𚽯􏿻􍵿񀰃𓽐򟴓􆂟󐳿􈀐񠠈𖀟󯼆􉀠񟓲𖀠񯐔􋽒󟀕𞂀򯤂􊾰󿟵􌅐񀀁􀀡񯯟􏀰񠧼􊀠󀌇􏹯񐟼􏸯򐄇𒾯򾠇𑿐󏐝𚂟󿧯􇀟𐟷􂀠🻷􋁟򰿮🂠𠀁𑼾􁄌𓽿󱘊𕾟󀌒𗶯󠗰􎿟񐄂􎁟񀣼󴂿󐰏𜂀􎸀𙃏󱃼􊾮򟷽􏿎򀔇𥼿񞘁𖸠󠗐􋀐𰼍𕃑򿟿􇀐𠈀𓁰𰗩󴽰񰓰􇿐𠘅𒃟򠔌𒃐򠤏𜀐🫻𢁐񍼃􉁠򠛿􆂱񰼎􏀟򑗽􎿁񿼍𖺠򰰄𝃞򐘞𞾡󐔇􁁱𿤎𒾀񱨉𐀾񯓾􊂰򐘄𙾟󟳺𡿯񿟿􂀀񠘌𓿏󱇱􀁐󏛹🼐🠈𥿟󟛽𘀠񀘅𖆁򯘌𘿯򏸃𚀠𿠗𐼏𐯺󾂾񰗴𘿟󏯽􇁰𡃷􈽠󁃴𪆱񐗽􎽏𿠈􎿀򐇵𕅞󀻻󸂮񿐂􏀟􏧸󮿿󏔅󾁿򱃾󫁟򯛳𑾰񀤃𐁠񿸍􊻱񟨁􊿯򐃛𓂎𠃶􂃀𿸉𣿠񿈃􏂀򀀂𘾟󟴅􉿀𯼍􆁟󿤀𐁮񿗷𘿏򽣾􍀐򍔇􍁠񀋟𒿰󱌀𓁰𯷿􌂀󀴀𘿰񐠀𢁎􏸅􎁀񮘂𕂐򟓺􊀀򟈊􏽾󐷺𓿟󟌅𑾿򰄀𘂰񰐄􉀐񰌔􂼟𯳸𕀠󏼂􎾐򞋽􋾟􀠆𔂟󯴆􉿟󰃽􎿠񠃽𓿟󽴇􍾐񠃾𠾐񟯾𙅐𠨆􍅐刁𕀎󟬈𒃀𯯸𗽯󟷸􉂀𿼆􎀯󟠀𪁟󠗷𔸐侮􋾐񀓾𐼯󯬁􊾯𐟞󳅟򟧩󴁏󲓠􀉰󏯷𶂀󍇽𖾭񟸟𢿮󢷛󻁞񳇚󻴎񮰆𞂏񎛾􁿾𿜂󹂯󰋳󱋡󲷭􅅏𐼎𕿀򿨈􀾁𡰥𫆎򁓹𚾮󟛣󯿐񿃤􄸿򀀃􁹑􏗣󷼾򎫢􄿎󿔢􊄎󎤌𑽀򰻮𧅿󿷺𩂯󏴡𔄟򭷽􎿰򱗽􊃯􀗩󱀲񏠍𖂑񯄋􎁠񏧻𓂮򀘄𒽯󯤅􎿞񟌀𕀐𞫣􋿠𠃠𔾰𰃾𒿰񁠕󴿰𞸉𖃲򯨎𨀡󏃶􊃐񟷺􆂟񯠎𖿐񟼏􏿡𿻻􏅟󞼏𚾾󯤣𞿏󀄅𝿰򟴉􁽡򐛭𠁰󏃾󻻠񏠗𖃢𠨄􉇀񂟜𶅾򂏧𗁾񿴟󸿱󐐂􆀰򱄀𲹾󀟶𑻑񐗰𷾏𐻾𗾀񀜅𔀀񟴏􅾞󀌇𤾟󁋸󲽂𞀙𑁠🧹􉿟򿐃􇼯򠳽𘻿󰃺󧁠񠘘􀽰񮿸􄻀򾬁􂀮󱓲󼶀򰗫󾻲򟠆􏾾𰃢𖁐󀣮𓽠󠛞🇯𡋺􉿐𰬖𐸾񯷺󦂀򀰚𒆰󝀃􏼏󑨊􌾐򟄇𴆏􁳿􉿟󱟼𓂎򯳱󺃏񍠊𔁞𑷳􊾐歲􈅏󯿴🿐𿘟𦃀񿨀񁀂򐣾􉿲񏴐󿽿󐤂󼼀𱏼𑁑𐄅􇁑𞨋𔻯󭨏􌈎򟔥􌆱򁐈􎈐𰋱𙹰򁃳󼹠􎰍󴀑񯷱􎿰󲀒􊸐򎼆󽄂򑬧𜉟򯜈𗻑񯈞𧇀򠰣󨴏񐓻𞆟񟼘󳼏󑜌𒼞򱐌𓻏񐀕񁃿􎓳􆾢񁫬𹀐􏓪𮅐񯣳􁹞𮌄􍻡𢄝󺃁𲼙𡇞񠃱􏹡򿛼􉁞􀜖𗀯򟠑󾂎򠰭🀡𾬆🿡𯓴𝉏򠄋𬿯򏤗􆹰򐇹􍂿󏘀􈻀𐏹􍃏򟴖􀁀󁋼􋁿򰨥􎿟󿐍􅃠󏧽𝻱🿹𮁠񏌆𒇏𠋴􎇏󁏳􄿡񏬀􍀟򐋳􋸐򱋼𗾠򀇱􏿟򏳽𥿐򐗚􏀀𐼆𓀿񯣽𓾐񯣽􆿿򀠆􀁯󞬊􊄐󟴕􏀰񰈋𡺞񟴆􉿰󠨆𓾐񏴐󻀿🫦􌀰񀟹𙇟񐘃􎿑򏸊􍀿𰔍𐿠𐌅𦿏󯠄􊂀􀄆􏀀🰄𐁯򿻿𓅀𐌃􎿾􀗻􍀰𯸇𐾟򟬀􃁏񍘃𐀒󳃶􇂱񿰃𬂀񐀂􊂯򯤝𡂟񰃤𒉎򠻣􋁂򏐃𚇟󀳾𻾎􀜁􈂠󮬎𤾞󀈀􌿮󿋽𦾠񡈒􈿿􀄆𿃁񯳼𭼟􀀀𑌎򐀅􃂠񟫮𢾀󟋽􃂑񠠎󾽐󡤏􋂏􀼈𒽿򠼏􇃀𐔈󾀟򀈀𓈱𰜃𭾯򿿵􍾯񯻩􏿏򑀁􏅟𝻶𖂀񰳽𑄡𐟸𣼠🷷􍅿𱓱𕀰񰨆𛿐𰋵󭾯󯧿􌿟򰐃􎀐🨉􍾎󠔊𒾡񮌒𢁐񠃴𖅿󾿶􍽠𯬃𕽐𐣺󶿟𮜀􉁀񀣼􇁀𰨂𬁀򀇺𓁯󏘃􊂀󿿖󶿏򁧵􋿠񯤋􏁠񿯷𔿿񿘒􎀰𿃱𓾽􏏺󦁐񐬃𒾐񐗷􇵯󠄅􍀏󯷶𣾯򡈌􍿏򰼉𐁠🴆𔿟򠋾𖶟󯛲􋁯񰋴􄿍󰈂􍀐󟯽􏂟󀋹􉽎􀋻􊹠񰐐􍂏󏧽􌅏񰿴𗾰񏐀􌽟򀓴𑾐𰳺񀀁񐫽𙾍𲸟􎽝流󵃎򯬆󯾾󍣵󺁳𒈅𒀽𯔈񁊞󱠗𑷁𒈌𘆯񜿾􍿝򿯫𥶳𢐯󪁮𞫦􏾟񰈒𛂐񁫸󸽱򟐀𝷮󯬟󦁒򎄚𚵿󭋾󠄎򯻙󻺮򑓨𘸑򭈇󠂐𾋦󻽡򿘬𫈠􀈂󷾾𾠖􂽮񀀍𐈽􏄩𘀏񢌃𡵰񡰅󭾁􀟿󾻮󞬕󴌎󿟐󩺁󀘂𐼎򎟷􂽯􎻕𕀿𾈋𱉟🜒􇾑𰨁𠻒򿛶𜅁􂘗󼈯󡇷􀼾𞇹𝾮񎻫󼿰񟇾𥽎𯇶󺁎򿓿􍽲񞯽󴹁񿧧􉂮򡌕􌺾񯋺􃀽񐠈𓹮󏷹𔃏󯬋􍽾򾜋𶁿󟜇𡼀𾯻􁽡򟼆􁇰񐇪𓿠𐠇􂁯󰐃􏸱񮤃𔿐񠗺𔾿􏣯􆆡𾘄󿹟𐀒𤀰󏨂𤾟򏸎􏁏򿴅𕾐󐬅􍀡񐠋𖀟󀟗􏽰򏴀􈼁񐛾􃀏􀯳􍿠🃲􎽏򑈅􊻏󾧯𗼱𯴌𰁯󿨘􏂯𯈀𣈞򰜇𝼿񮀇𹼰񟟭𖃐􁸅􀀿򿫩𣿟򲗶􂾰𠣱􋿠󐠂􎽀򾯳􄾠񞯲􎃑񿯸𧳰񯰔𐿏񏣹􏹰𓃽𒂯󰨁𗂯򭿿􉾐𿗺􊺏򏜆𳻏󏐂􅁰󏟐𚽏򟓩𞽀𿷳􋁏𰨄𐀟򀟾𢁟𑋳𤺿𿴐𔂏򰈘𘽿󠰈𒄭򟼓𤾣𯼊󾳾򠯹𜿐󡜋􋅟󠼂𔃠񿰊𥂏🗽􌋁󎷾𛶟򏨃􆽀򏜒􊻟𐴇𗸯񑌇𗿐񮸄𐃰񀃹􈿰򎿺𓀟񾿲𒆀񀀃􇃏󏨀𑃱򮟴𠾢򏰠􆾁󰌦𩅰񏼧𢻮񟟖𢾱򮻧󬄑񿇵𜾍򏠁𠅿񰔉𛻑񎨜𒆲򡜤𐷟󀫩𧾡􁔠𝂣𭿒􅀏񰤟𒺁󯤗󿈀򟯵𓄿􀇹􈀏򲬣𝽎󮻰𒇯򿫫𡹮󟜚􄻮񯗦𘽰􏟓𣋂񾜗𤌟􎈜󬅏򐃣𗁯𠈅􉀀󰃾􌾠󯄃󾆡񑃺𙹰񀋽𐉟񰤊􂿟򟴋􄾂󐛪𖁱𱠃􃼐񏠙􈿯񠃳􆿐򾰅𝅿񟰃𐂯󟨁𔁑񏤃𜀯󯇫𦁿󑬅𕻑󀨨􌁏񀛮🿯󏄄𣇿񀟸􋿐񟳞𜁿򠷹𛁿󠇾􇄡򞨋􍿭񟐈􍀀🰓􎿟􀔅𛂏󠣴𪼀񐛿􈀰𐴃􇁱🧽𐺰𰳳󰿟󯨋𕿯󐔀𑾟򮸂􀿠󐏼𜿐𐗾􀂠񿣸𚀡񐈁󱁐򀼀􎁏󠬇􇾐񏤊𕿡🧿𑂞󯸃󿀠񿬄􍿯󐓼󸾽󐜀􋿯󯰌🾐🴄𐃯󀴅󿁠񿧺𩿾󱀉𔿯򯼉􆊲𿔕􍃯𰌞𛀟񀔂􎾏񿨍􊿠񢨆󹃰򁀡𚀁񰿺􌿠񯓽𢿯񰛶𑂡񮷽𔾰􁫻𨾐񞯸𔃏󠄀􅁟󠨒𕽿񀬇𒽀򠀙𘁯򽿽𚆁󰄊􎅀𿀐𝃑🨍􇃑򏇾􃀀𒀨𓁐񡬀􉀟􀔀􋀂🻻􌀿򟸪􍺀񀓻𜃮򰜇􅃰򾻼𔿎򠜃􁶟󠀋𘄲𐏽􌿠򞯰􏽏򰯿𐂐񏸃􌿠񀀂𑀟󱈂􈀐󠣲𚿱򐐇𓿟񠇳􃿠񱇸𐂯􏐀𝺠🬇󶾐🴄𒾐򑛾􇁰𠌀𑀿􀃻􍺍񟀄𖂿򀇾􍁀󏬄􁿏򀟲􋽿𑀛𕾰𰟻󻾯񽧴􎃏򟣴􇁏𿫫􈀐𐋸􂾯􁋸􉃐򟯾􎻠󰐅𓀀󰳷􈀯󀃚􎁾򿣢􉿏򯟽󼿿򿟳𕾿򠇼􏂯񟯹􊿀𰇞𗀠򏏿𐿿񰌒𔶯񠀀𕿠񟼀􉂐𠣳𦁞򓇯𓂿򁗤󥊂򳇴󣀀񞀐𔃾򭗽𖴞񍣏𖇀🸀󤼁􏸭𕇟򰗤𓋠򓄚󼶯𿸆󫂎񒤌𿋲󭸉󻂍󿸅􎂡🬒􎻡򿃾𧾐񾷟􊾑󼼈𺺟𐟏􄴀񿀊󹄾󮬀󣻞򱃷𥳰򍟨􎳽􏀊𚾠􂌤𻼡򞴆𛿽🧳􈾀𯫽􏺠򐃫𞁐𝻯𔂀󯟾𔶠🏠􎾎󯧽󿽯𾯬󦀯🨉􅾯񠯽􉀾񟧺􋾿򐈁󿿟􏃸􎿿󯿻􄽏򐈁󼻰򟤇􋺰🨇𗾯󏔅􀾯򿷾𘀞󰛺𒿐󯸇􍾠🗾󼼮𰠄􋽏󐏼󹂯󮻻𐄰񟧴󠃯򯗴􉼿𯫰􅀐𰸆􎆀񱛦𪶐򠼎𒀡򞯜󷽠򀀎󹄾񾬅􂾍򿬆􆽟𞟿􄃰򞳺𕁾􏇹𔼠񯓽𞄞𝐋󵻐񯋺𕹿񿯴𓿡𾳭𗾾񁤉󷽠󀫷􊃠򏘁􉃞񿫽𓾏񾌍􌂀𾯮󹼏🐛􉽡򐰉􅄰𝈂𑾐򀸀𩿿󠐅󻃐񀋟𙆠񎨄􂂎󏯺𙃀𰀅𕁿򰤂𓹰𯜋𜁟󯯷􍅏򰣮󾁠񠼆𐿠𐟬󺂯򿻽𠷿󐌃􍶿򀬛􎿐󯫯𔃏񀌆𖾏󿨇𑁀󠰂𐾏򐄁󸀏󏼏𔼠񟈌𒃠򰘉𐿠𿯿󸿝񰃾􋶠񏰂􋿀򠫹􆾯󀔓󴀍񯻣𡀑𞷸􏿠𞈊𣂿𰓲􄿾󎻣􌾏񰀅𕾀򏫮􄂠򏗸􍵯󐈅􄾿򿣳􏿠񮸡􇿐񿷷􏿐􏧼𐽰񏸈𒁐񰛥􈅏򟋯󴼯󐔆􍿯󿴃􌽿􏳾􇾏񯣺􎁀🄇􁃯󮋷󳽠񿬔𞿿􎌂𒻏󠘀𐀰򟬀󴽎򾣿𐿰򀄅􊻁𿻴𕂏𐋻𪽞𞼁𐂟󯔀􂾯󟜃􈼐🸘􍀀񠌃𒄀򰠊𓽽􀔛􏀮񾧲􎿯􁛺􍿟򠈃􊾿𿃶𐀀򀻴􍾰󐋽􎷠🃵𙾟𠃵𚁏􏬇􊂱񐔁􀁐󠼙􋁁񀻹𨻠񐏱􅀟򐄔􈀐𞳼𮅐򡀇𐄀𐔃󺃑񏷶🁐分𐽞񮳾􈃝󐸄􌾡򠈂𒀏񾓯󼅏򐿬𤾏򯷮𰀐񠫽􈃯񁗶𖃐󟋽􀀟􏣾􋂀󰀃􅂮󎸀􌁰󐋣𥀿󏐑􆿾񯤁𕼰񮜉􂽯󿛧𕽐𐀌𛿾𰋵􌽾򁏷𐾟񎇺𣸠񰛶𐀰򁤓􏾀񡋾𑽰🣵􉻡󡣴􎿿𰈏𘼿󟴇󪽭𿼁𞂐🛺𗁾󰗶𐿐񾀚𠿯񡧮𔀯󟐐𐃟󯳻𨆏񠠂𞈟󯗼􅀯񠿼𒾑򿛽􃀠𐬀🽏󰘅𘃿󞓾􎄀𑀓􍂿󁣷􇼟񐔃􋾞򰏽􌾠󟸣𕽀𐜋􌀽򿛿􂿟򍤀𝻟򀋴􄶿󠐌𑾏󿟾􎽯񁐍􉾿򑌇𗾐𐧺󵾟󟨆􌶟񏰂􍴀򠈇𓾮򯣾􉂯񰇻𘹯󰋻𔿾򿴀􅼯􀓺𥽯򿧴𒼀񡟼𗽟񟧲󽿐𠋯􈼱𿴅􁵰񏗷􂽯򐯸􉁏󏿶𖂮󯬚󬹀򏜏󿂯􏯷󺀾󀟺􇽀򏘡𖄟󞋴𧾝򎣰􆺠𐨂􂅰󯴀􊿿𮣽𒄐𰠗𗾿񐣿􌁡󱀂𝽏󑏳􌁀򯳽𗁯򰠉󯿁󿫘􏄀񡫭𐂯󟏻𝸠𠛨􁺠󐃠𶀍󯨀𥁀𰋽􏁏󠘈􊄿򯘇𚾯򀓸𤂯𠴋𓽀񐀂􇴡🫞𑀠𿸀𗁀񯷰𪄠𿨁𗁁𰋞𓿰񀌋𘁐񟤃􂺏󟤅𒻭򏸂𘼠𰯹􇁿󠟱􅁱򯌃􋾐𰃾􎂀񠴂𖿿򐈀􏵀🰄𗀯򏟛𣀠񀬀𑁡򏠀𘹀𭯿􁽰𠃼𓀀񰄁𓽟򿌇𣺠񎓻󥅀􏣸􈼰🷻􆼰󏴂􁼟𞧴𤾏񏛽𗿏󰋽􀀁𿻿􎁟򯰆𗾐𰌂󾀰񠈇􌿟򟻿𣻀𐃳􈹯򐯼􊁀🧺𠾁🇱􁺠𐗹􊾿񟟵􌀏󟃾𣾏𠣲𐿀򰇻𤼰󠇫𐀿󯸄󥄐򠏵􊀞򐤅􍀿򟨃􁅠񞧾𙾏򠴉𕀎򮰀𜁏󟐂𒃿𭯱𐀠񿳸􎄿􏧹󧁯󠗿𗿠𿼁𕁠𰌀𐃟􀫾𚾯󡛵𜿿򠃵􌼰񯜅􍂟󿸌􊾿󟯼𕀠񐈀𒿾󏿻􂿯󀃵𫁟󿳽􌽯􀠃􌽯􀘓𗿿󑰒􏅠񀬀󼀐񏌉𓹿򿴣􇆠񿸆􆽑🬂𞆟򟋼􈀠𠜏􎶿򀫲𛀠򟘊🼰򞫫􉂰򞟳􈽐󟜋𝀀𐟽𳻀񰸈􍴐񏯹𑿐򐳻􎿀񟷨𗀿󠣸􍿀􎣸􌀐򐴅􁃟􏴋🼿򠬂𓈏򁋗𚀟񰛷󲂞񰟾􉂏􏿼􏀀𝸁􁀯򰀆􊼀񐃨𘀠𰐕𯿠򮛻𖿠񀐋􇾏𠼝􀿿𠠀􀀀򿴅𭃀𐐉𐃿󏴅􎀰𡋺󵻁󐃓𕹠񞸘􎿠򰋶𚀰󯔀􍁒𯸑𬄁𠌀𘽠𠤇𓁟󀏽🺰򯣨􃀰🴇𐀰𐫕􇀠🿷𢽰󿷑󽿰񏫿𐻟񏷽􉀟񏨄􉽠򯷸􈾠𞣩􀅯򠃫𖽏𞿴𚿿񯜈𒁿󏠃􁁀󏿜𖾐񐄕𖾠񠟻􈀿󿟴𓻝򏛴􄼽🔆􁼟󠄄􎽐𰳽􄀯񿀊􄾿񀠋𖀏񀓸􌄠򟼂􈀮􏠐􄁟񀣽𒽑񯳻𚿐𑔀𫿯𐋳𕶲𠏽􇹏􏃸􄿎󾸍󭼀񞸃𜅰񏣡􍂿򏴅􂼿񮳧󪺿󰀀󾻎񮸇􃽿򐛰𔀡򢈁󹽑𰰃𓾿󰌈𲁿􎻴𐺀񰤊𖽿𰷸󵁟󮤂􅿑󞿷𞽐󒬆󳂁󂐚𓼏񠫶􉾯򯟸󼾞񾴗𯽐򟜇𑼠𰋹𕀟򰐇𒃿񏸌𓁿򯯼𕄀󍼅􏿠󟴏󴾏򠈃󨼠򯫷𑀏񽛻𔁠𐏺𜾀󡟻󦅠🻾𝁀񠔇𘁐󠤃􃀿񐴀􆽞󮔌􌿟󐏻􇽟񯘏􍀯򞓳𔽟򾠌𞹰򱋻􄂏򐰂𒽰򟏥󼽯󀸏􀄮򯏭𑃠𐃖𒻯񒴗􃼀󀿵𗆠򐛷􋄏􏧺𣺰񠌅􆀁񾸎􄷀𒛠𗼱񯧚󻁯󯛸󺻏򏟳􊹟𑬂􎻐񁻺𛀏𰏾𥾯󠈃𐄰𐛼􇺯󑋹􏀀񮈊􍿡񐘁󺂏𡃧􊾯񀣯𦿮󯼔𡼿󏟵􅅞󑌌𐀯򟤃􏽀󏻮𘻞򰄈􈅐񿷼􏽠񏰆𓁀🧺􍿾𿐜𛽿󀘆􈂐򀄙𓃠𠓻𓾠𰃾􅾰𐈅𚿀𐟽𒼿𯳱𐷟󯴉􌿐񞴅𐀟󠛞􈾿󠼟𙀀𿨀𓀀󯼀𤿰򠴏𚽀𿰇􊀯򿜉𑀿򐳽􈿐𐄂􃻰򀗿𐿐񯿼𓂏򠋷𜀯񿌗𱼯򁐒􇁐󐔊𝿏􀋵𘀲񱣾􆻰򠫥𔁯򠀡󺃀𑋵􀾠🇷𗼯󟜃􅂀󏟰𝁿򟴠􇀐򀤂𞁯󯫺􌂐񠋿𙼡񿈈􊂏򡟱􎼮􀌃􇽯🌃󴿏򐤃􅁍󯛪𑃿򿻻􍂯󭌣􈀯󰫿𢽿񀇿􅿟񰘝􈂁🗿𖻐񀛳􊼰𐀄𞾟􎛰𔽰𐄁𚿀𱇲𣽠񏌇􄼰򰷰𪺰🌀𗾿󠋻𓾐񏃸𔿍󰄂𗁐񏰍𑂐񏣭􊾿􏼖􂂰񠇽𕶀𡐂􈽯󾴇􇀰򯴂􎁯񠀃𓿐𐫙􌾏򟄅𠀡𐌂􋀏󿫼𐾟󿿻𖁮􀨈𚾠𯳹􊂎򯷵􎾿񏓷􋁯񝧰𒃐񿨗􏿡𠫼􁽿񟼁􆾟񁧽𕀠򯟭𓽐󰰀󲆿򰃷󱁿򟠋􌁞󠃺􅽿󎓴􉽯򟻻􉼟𿷤𕿯򟌓􋾐񠋷𘽿񿏻􏀏🨃𒂱򠣺𒁠𯰄𕻿󐀉􍿰𿛭􈿟󏗪􇄯󭳼􉁮򱬈􏂯񟿵𝂯󞷟𘶏󁔁𘃏𭷺􅺐򭣵𐽠񟐁󽼏򟫻󿿰򿓿𢺯񭴣􂼠𠴞𐸾򀷹𗄿򀀆􋺰𯟨􉅎󐗯􌀀󟌔􍽱񟷬𕾏󮃺􈀞󽸧𕻐񀬣󩀏򰌋􌂏𞃳􊾏󮧶􏀯𐟸𷿎𐜇𕵟򰄃𒁠􎧹􇀰񰗸􉾿󏨕𕻐𰻼󹃠񟨌𖼿𐫹𕀎񏫩𕂀񏘃􈂯򠨙𐂠󿻻󻵠𐐀𓾰󐌊𑾠🼂􋾏𠣥𐀏🄀󯿎􏋪𓾿򠄇𒅀🟫􃆟񞷭􊺐󱄍􊼿򰨅􊿟󏠊𠼱𯄋󼀟󽓹󨾿𿸠𑿏𠀊􄃑󯼃􊿠󯳶𡂿򯫾􈽯󿓱󿇮򿫨󳃯􏟰󤺒𰷳􋻱𒓲󿼎򯛸𓁟񟼒𓂐񟀂􏅟󐀃􋃀򏌕𗿢񏐎𒿟򰛡𞾎󡤅𑻐򀜙󸽠𿟢􅻏𞳰🉎󠃹􇿟򮏻𔀏󟣺􇀎񰠀􋀑󿐄𘀡󿀈𓹀񀀅𘀀񀔂𗂿󁣺𬀯󰈂􌿠񠌂𘾁󿴋􍂏􀿸􃾟󟿽𐾿򐀀􍾁𿟵􅀲򰀂􍾿󐌃􉿐񠌂𬀿󟛹󫂠󐓾􏺟󏐂􌿠񏼀𗾀𠀀􉀀𐇻􆀏󏨉􈽠𐛿𓿮󰯾􉀰🴁𢁟󠇾𗅏􏻹𽁰񏘀𯿰񐗾𞂟򿨁􄂠𠔣􊀯򠨁𐻰􏣻𦸀󐗶𐸞󯜋􂿿򐸡􍁰󀣯𶃐񏛰𢿀𐼀􊄒𣫺𕾀𳇵🾯򐔅𝀟򟠣󹁯𞌅􊽟򡼂𑺏򾴟􌾎􎟵􂁠񯯺􍀠򡋺􍽠򏨈􉁟񎣾􍹟󠯷𚁐󑫻𘀏񟰆􎽁񯷹𜀯񟐍􌇠򯷷𚂑򐀈󴇠񎼇𛾟🌊􈸿򏼂􋂠󰋶𓀏􍯤􍀠񏷽􍁠𰏾󭀐󰏶𜹯󏐇𒅀񀓹𗂡𐈅𗂟󏷶􈅀򁛺𖿠񯿹𗾿󯷼􍀯󠃹􏹯􏼊𐀟򠀅𕻠񀋪􉺞񎯲􆃏򠧻􏀿󱇼􈀏󠟾􆀱񮳰𘽯󠌊󤾿𮧰􋹠𰳴󻻐񏠜􏿟󯸅𕁏򠋹􊸠𿯽􏀀򠜃􋿿󾯵𔀿󮓶􎼰񐌚𓾯񯿻𙽰🯲􂁏󰛾􎻠񯴀󾀐񟇸𒽿񎘄􍾯􏷱􇷏󿟴􌂀􀄁𑃀🗿􁾠󀗕􋿠򏓽𔿁𠜂𒂯󐈋􏼁𞜈𗻐𾷾𘸯񏷷􆿯񾰉􀂠񏈀𐀿󏰁𐿯򰸉𨿐񯻶𓀀𠘈𔶟󟷷𕾯򡄔𛽁󁃴𗂟𿇾󻿏􀀍𕀠񀗵𞿏󀃰𗁯񠋾􆄐🻾𜽿񐄜􈀠򐇹𗁏񀌀𘽠𡬅􈂏󯗺󼼠󟜄𝅑򰛾𠆀򁯛󿃎𱯣𜼿🣽􀁏􏐑𙿡𰛹𻻱򐋽􈾿󿯭𱾀󯤂󾼑􀀈􆁐񀌰󩿎򰈐󼼡򀷶󳽂𮰚𐹿󑃭􁀏󟠍𜼯򠰃𕁿򠐋󨿯󏴥󿿯󿋷𒺏𝿻􄁿𱇳󧼐򏀇􉇢𐇮󼿱🴌􈾰󐠐􎿒𰜌󭀏󰈉􈾿󟜈𗽏񠏽󻾐򠔒􃇭񯗲𒸰򒸏􏻯󐇢􈽀󞣻󹾏󿬀𘀠󏤍𙂐񭃞󺁀󟜛􌾐􀸆􈻡񀨀󼻏񞼎𝼏󰘆𯾟􏏾􏁎𯬅𥾏󯏵󹄿𰏿𐾠󠠅􊻠𝇦􇾐񰈈𐃮򿴎𔼐򯠃𔂿󟻬􉁠򏤋𑿏񿯽𕄀񎌈𒾰򀣽𒼯񰓨􋂀󞻸𝁏񟘁𕾏󠟾􍼠򏿽􈾟󐇿󭻀򝘆𔵀🴅􇀐񟼂􍂏򠃺𓿯򿌀􋀏򟣻𓿐𐓷󲀐𿸇𖶐񎘄𐾰𰠏𑺰򀌍🃝򠃿𑄐򞯼󸀏󯣳𜿿󰿱𐃀𠻣𛾰󰐊􌾏𠰆􎅏󿴅𘼟󐨔𔀿􀨁𞁿򠋸𘹀򯘋􊈀񀗺𓂏󾌂𒾀🻟𜀀񏳢𚾏񿷸󼁎󿰂𒁠󀓰𘾡󐣼􊿯󠴍􍾐񮸉𖽠򯻵𚈿񐋹𐁟􀃻𒀏󟏳𜾠𠓦􉀰𰨈𕁰󏘃𑽠𠜁󿂭𰟼􃿰񑛼𒺟󰧛􍀀򏬁􄁿񀋻􎁯󯰀􆽯􏧤􊀏􏧿𚁐񰓽𒃐𐀁􍽠񿯱􉿮򿻻􈀿󟻼􊿮򯸃𒾀񿻾􄀏򿿸𖿐񀀃􏁟󰃿𐾾𰛏𒿯񰄀􏀾󐈂􈽏񱨇𐷿𯿣𔿭󀇛𓺞𰟸𘻠򞧸􇷏𰀃􍂯򰄂𓀀󁷯􉂯򀃼􍂀󂇦󻹏򱓲􊄯򐯹𫅍򎧸􂅿󟘎𒾠񀓘􋾑𱋟󳾠򿫴􅀁񐈍𿁿󰋷󻼑񞐐𗷱𮸙􊂯󽧲𠼯򍿽󨽾𡀟󾿠󾫑􁅀𯫿󽽯𐴇𯻏񏬎􇽞􏘚􏿰𐈆𙿯񏿹􎊞񏳰󽁂񿏾􊀮󰄊𣁀񰧧𛿏򯯳𑾰𰤅𩻯򡄅🼟򀈃􁿱񭤂􉾲򎘀􄁠𠯭𝺐񐃾􊁟򟨤𒿠񯧳𨂏􀳻𙺰𞣾𘽰򏯽𕾏򟳜􎼐󞸄􍿯񿿥􎀀󠀟𞽟􍰆􏁯񯔃𚀀񯷻􍂯󿸣𘆿󿨎􌀰򟤃𗿐򰯾􋿐𰼎𐷏󰷢𑿰󏀍𙿟򡄌𘀠񯨃􋼠򿨊𓼏򟜃󭁀𽈌𑆟􏴅􎁿𐛸𓾀🸀𛿏򿇺𕼿󏨇𐾐񯧹󿂠򐔍𒻰𐌄􎽰񀨔𒽏򰫾𐁍񯗼𗽠𞿽󹾠񏰂𜿟󰟿𖂱򏧪𙿀򟤂󹿿򁜀􏸏򐏸𔽯󀀂􍀿򰌄🀏󠋾𖽁񏠐𓺠񿰅􈁐񰜅𐀯󿼙𙀰񠀚􎿏񿴀𛿏򠏽𜂯󠋻􎽁򿻻􏁀󠸍􍀀𱟿𒾿򐔉􍹯򏛼𐁀򿳬􌿯񯳷󷁏򿻦􍿰𰟿𑄏󟤄𐀯󀧾􃿞􏼈󽿯󡬇􇷟󠛾𐀏󿬈𘿿񰗺􁀀😁􉿟򠓗𗿰㮝𓀠򿣽𒁐򟰁𐿁🷬􍿯񠌇􍾿󎜁𖁐񟳼􇀐򏧼􆿿󠳸𝾿𿼆𕵀񯬁𗿯򰓱􈿏񟷷𑂟񰨁􍷯󟟽𓀰󠰀𜽯􀇹􉀿􀃾𒾰򀨅𣁯󀼅𒃟𿠘󾿿󐈉􆿐򀣿󽾀򎔇𓄮򯸍􎽯򐄇𐾀􏣸􈄏󐏽󾿟󯫘𞂮󠷷􂾰𡔈𕾠򀇾􂽯󀈌𛾿񠗻􃁿򏜊𕀿򰛜𔂟󯴃𒽞񀀀𐀰򐨈󾁀𐟾𛼟󀈆􆀿񠋾𓿠𠌉𑾠񿠁􍿯򠰃􉂠𠌃𓼠񎳺􏀏􏨇𒂠򐷾𓀿񰌊𖿀򟠅𷃏󐬂󹿏󯴂􏀀򯰉𔾐򮳽􌿐𾃺𒽰𿸁􏽐𐬋𒁟󀤂􂄟􏼃𓃐򐸀􏿟𯴁𕁐񠈃􍀀𿻽􈂿󐗽𕿿񿻤𑃐񀋻𔀀𠘁􊃐𰀁􎀠񟧫􈀏󐣺𔁽󰣾􁻰򟧸􍿟򟣽􉼏󟯵􉀀𿼃𑿀񾃸𐁐񿓼􎀯򠜉𝀿􏴁𑂯󿫾𒃀񀣳𚀮􏨀􋀯󯴄𗾐񀏻𑂿򏋵􏁰𐀅󬿐🿻𒹿򮴀𓽏󰈂𓽠񟴉󰀀򠏳𘸱𐠌􀀀򟠉𛁀𐠋𖀿񠏬􉀐󟟷􀾰𰼋𘅠򯜃𘃑񐌎􄄾񠌊𤽀񰤊􂃿򏻳𕼿󟧳𞁐󾋨􍽯󮔒𔷐򀨎􎁱𠜄􄄀񏯵􈾿󠜘􋸠𐧽𡾏𡃶𗾐򐈈𜀰򠛣𘁏󀠆𡂡􀈁𐿀񎼖𣿰𰟳𕽠񏟽𑀿𐰂􏂰񟷿𱀀𐳿􋽐񀼂􇼠𰈔􉿀񀫻𒽾𯼃𑽰􀟺𕂠𰈊𢿠󟸆􏀠򟯾􎄠򐓼􃁡􀋿􋀏󠇼􉽐񑀇􊀏򐌇􈀠򐃱𡀰𐄈𖅀򿸂𒺠𰈋𛀞򿠎􊿠򯸁𕁿񀄂􅾟򟋺𔿾񰄁􊾰񰈁𓿐򐘊𚁠𮈄󨽀񏿽𖼟󯓿𙿍󐄌􎽀𐷾󬿟򰏺𗁰򀀀𐀁񯏾𕁎󐌇􎿰񏰂􇁀򰗿󧿎򯴅𰀐򀔅𒽿􏨀𛿯󿷹􊀠𑀍𤁮򏻳𭿐󏯧􉁠𰣾􃁟𠓹􅾰𠃿𛿐񀏨𐺿򿐆󭃯􀧮􈁁񟌆𓃏󠤈𐴏󭠉􍂯񯿑󿀿𿰎󯄠🼂𘂿󞷿𣺟􀈌󿄐򀟷󯀏󐋽󪼯󮈓𕂭􍻺􁾞񐬄󧈏򀃸𖆰󐓱𣾰𯻳􎿐󰃾󶁀򠀇𐁑񑌊𕾀󐃿𕁀𰏼𠽠񏌉𠃏󞏾𚀟󠷫􍀀񐘇􌀿󿠄􈀀񐏾𑁠񰌁𜸰򯸃􍂠󠯳􉀐񠳼𑼑𰘁􍺯󏰅􈃀򐏾𐀰񲌌􏀰񾐀𔾿򐇻󼾠񠃽􆈏󡀂𓊿􏫸􌿯􀇶𓽠򯿸􎼠𿐐𑿿򡏷𣅰񀃽􃁟󰋻􍻀🌀𐀐񠓾􏁰𰈃𐼡󟳳􎆠񏤂􅿠񐃿𚁏򟻽𔿟򯋹𛿏򰀁􍁟󱗮􈂏󠀂􈼯𐄌􍁟𰇽􈁟򟛼𐆀𐗿𒅀򀃽􋁟񠋵𑾰񎧝𐂏󰟲𣁯🫾􍿰񟼃􁀀󏿸􆾐🗽􉀐򟻱􏼠𾄁􍀟򟫨􅆟񏠍􏿟󯤉𑁏󎗵𞿏󏷑𒼿󰌄𑼐𯿼𒁯򟨍󼾯򐔊􏾀􁛺􌿯񀏰𑾰򐃿􂀽򏀃􋁐𰸀󺁠𐫝𗽰󠛽𖀏󐇼𓃐񏫻𖿟񀤁𙼿𐣺􉀯񯨁􁾠򰌉𙼠򀯰𞿿򠼁𔁏𠌅𐅰񠟵𗾱񀃭􆀀󀗽刟񯤁𐿏𑤎𕀿򎜀􉼁𯴓𣂁򐇼𗄰𐿮󹆠󡗪𡆀򟤃󬃡𿔈𘽐󟠍𔿑󎿹􄸾󮫶𬀒򏿹􃹟𐘋󺀠񰻸󩾯񟴛𞽡񟠌𭻲񾨓􋇏򐗦󼁟󠀅𷀠񐬂𕿐񐯶󫁎󰤌􃿯񿋳𤄏񎫱􅂏𐌃􍹁🜜􊄑󟗫𬾢񐠒𕁠󐜔𑁁󰴃󶻿񞠈􌁐񏣾􎉐󰤅􈁰𐛧􈄮𢠚𓽠𞰂𐽐𿯯𲻀񾓹𜾿򯳺􌂑򰐎𙃠򮛸󪽡󯠜􁁐󀬒􎻐󀀆󺼿񟛱􎼯󿸆􀻭򯰃𙾠򿧹𢀰񂇽𖅯􀄄𑿠񯻼𕽏𰈯󵽐񑀋𕃏򟤁𔿿򏛻𕿿򐛬𜅯򰋯􍿀򰈁󾾿􁟷􃁠򐫴􊽿󰗪𕀀򿀈𚿏󎐊𔾰𠴂𐻰󯴏􂾠𿨀󡿐򏴀𗀯󿘑󽀎񰀀𒁟񐏽𐂐񯋽𑽯񠜍𐻀򟳻􂁿󯬋𚻠񮟻𒀀񠌒𗂿񰏻􄀀󯴀𓄠𐄀􉀯򐈊􋿯􀯹􋁡𐃻𜀿󟄌🾿󾐒𓼀񟻵𑀿񁏰𓾿򟣸􂁠񟷸𞅀񏤋􎆰񐃼𓿠񭴋􏿠𰓵🾏󮟣𞾀򠋹𕾿򀈉𗁠񯌅􌾐󰟵􏀰󯸊􎁏񽨅􏻯񐌀𘂯􏻻􌾐򐃽𘿐򯬌𧂀񯨐𓾰񐣻􆀿󀔅􎀀𠃻􀀟󿻠𛿿󾗷􉃎󏿤􋿠𐗺􏾝򟯻􆀟򯨀􆀏򟧯𙀟򿧤𔀰🨇𔁐󏴁􌿾񐌂𑀡𠃾􈃯󏫶𖿯󀈄􍿀𯯺􇀐񀜄𖀀􀄂𕾏򰏽𕀎𿗞𓀯𿯽𘀟𰌁𔿯򞘊􌽝򮇵𗾎𰧞𡀮񐓹𒹏󑰃􍹡𮛼􃅲𮬐𕂠󿛭􃼀򰟠𩃠󀏨𙀟򃇺􂁾󀋹𜃏􎗴􍅯󏗻􌼀򰃲􎸐󿸈𗿟􀿢􆃏򟠉𕂎󿈫􊀿񰀆𔻭񟋯𕃀𮸀𠾿􍀃󳊏󐰔󿾱𽿖􆂰🳲𑃝񱄗𝻠𯻼􇽟𮻴𖾿𿐂𖿯񿛻􉌍󿻮𢿟󿔂􃀎򀷰𬽐󯔀𝀿򀏷𒻏񠰔󷺏񰫾𬽟񯸊􆁲𝻿􇻀􀫶𴀠󀋮𤷯𐃡􁿿򏰘􏻐𱐏𣾯󠯾𗻀񾘀𐿂񰓽􆺟򱘏󮿰󏐁􊁠񰫤􈁯򯠧𕽟򠐀𓄏񐈊𐼏򯴀𕀀񰤑𘽟󠫳􇿠󀤍󷃠񟯹􌾰򏻸𓂀񠳦𓿿󾨍🿐𑤁𘾠񯗽􌺠񀐂􃿠𮻺󧸠򟴌𔶠𿠕􃿯𿻽𐂏𯼀𗽀񐀀𔽰񠤊𐼀񠃽𝃯򟸃𔾀󀬃𕾀𐐇􍄀𰏰󽿎􏿻𚾠񿼃􎿠񿠇􊀐񠓺𛀭󯠕𓁯򿈂𪀐򡫹𐾰񰜃􈀯򠬓𗁐򠃷𐿠𠌀􍃀󯸋􉵀򐋻􉀟󏔌􋿿󯴄𝾀򏟥𑾐򀔀𢽯𐐎𙁯󠀃􌽰󐃶􏽯񿨎𕿿󞈄􉽰񿳭𚻿󯸀𐀰󠛾􎁐񐈏󰁿򐋑􉀠񯬇􋁠򿤆􏾐刊󲁭🯖𚀀𮗸𒶏𯬈𒀰񰄁𚁑󿧽󾀏􏯿􋀀񐏦𙿯􏰂𐁀򟸄􌾰򐌃𕾮񏰃𕾽𿼈􆂐𿸁𒿐𠌁􍽐󏯽􊿠񀛹𘁀𠋹𓅠𠏻􈿞𰇦𓀯򏨃𕀰𰀇􈂏􁳽􃀐򰐇𗽐񰋾𑿯󐄆𑿠򿗸𣂁𿫹􏅠򐤓𐁮񠏺𞄀󯬂􎁰񍇺􌀞􀴉𒿡񐘅𐿯􏠂󷃯󠿤􏾞󿿡􌁞􀌈𒁀񱯶𖿰񏰄􊼰񀈏𙀏򰀃􂃀🼇𔀯󠗻𝿀򀄇􃄍􀃺􏁏󡟻􋀠򏓤􉿰񯨈󷾰񐋦𑁐򠯶𕿠򟘃𓼰𾐑􊁿􏳼𕃟󱓷𘀀񏣰𒾏󐄅􎀰񮻴𓿐򏸃􃂠𠔅𧁰񟯾𖽮𠀆𗾀򞬆􌁯󽷾􌆟󀄀􌼐🜉􎿯򿃾𑄰𠀃𐀰𠼂􈀐򯷽􉂐𞼃􈿠𰄂􎃰򁘁𑀞􀫹𑀏󡏾􊾠𐜇􏁿򠈀􋽰񠏚𖾀򽀆𒀠𐌇𡃐󁧿𔾀򀷸𒽐𿟵􎽯󀗴􋾯󡫿􎀰񍰃􏁠🤅𤿯򰏽𐁏󿼄􎹟󀏾􌿟󏴀𕀟򯯹􋀯󯫸𒂰󏳽𒽰𯸅􁿐🨇𒶐񡇻􍽐𿿼𓿰񠇿𛀿񿯳􏼁𐐉􆂀𿠏𜀰񏴅􋂿󿰁𖃿󏈂𮂐󡜖𡸠񿜒𗅠򐗮𑂝𰐀𘼀𐔖𖃯􀃻𗃠𿧰𢿡𰋮􊼯񾇨𕿯􏸑􌀱񟔇𖃟󰃵󸁰𐨋𝹠򠣺𘃏󰄀𕼐񭬎􍀠񐐞𛾿󠃺𠿱񰈊􀿟󟇿󫁐񀔏𑂏󾣸􈀐🻾􏂯񠰀󱿑񠻷􍿟󐏽𘹯򟜫𑿯󟧵𗿟񐔈􎀮󟋽𐀐񏯹􍾠𰌂𕀰򿴈𐹀񠔁􈿾󠈄𒀂𠜃𤀀🯸􉂏򐏾𒽿󯷾𜀯󰗾􌿯򟳸􊂀񿛻􊿟񯼀𐾠𠌅𒃐󠋾𐿐򒈎􏾎󯤀􇂟󠐌𔾐񀘇𘄰񐬈𤃞𐫺𝿠󀋥𝂿򰰅𕾯񏴆𔿟򐋼􄾐𯔈􎀮󿐂𛁾򀀄􍀀򏣟􍂐񀛻𖾿񟯿𗿰񰀄𐻐𠔂􈀏󰣶􋿐񀈆𕾰󀬁𠾰򰌂􉿰𯫹𒄑򠗺􊿀🨈𔿿󐤕􀀀󠌄􊂰𰟷𘀱𐔇𖂠𰤖𔇟򀠌𰽿񀜋𜂟򟸊􆃰𐠍𤁏󱬌𢳿󠘍󲆐򁃾𜁟󰃽󸾐𝸖𒁿󟟼󺿎򏌂􉄠򯗽𓃠񐗸𜾏󟋱􍀁🤆􀀠򐈐𚀟򠴈􅻭󀷻􎾠񠼔􃀯󯐇𢄠🇼𘺟򟴃𓀐񮷽𐀏򠀄􌾐򐏼𗀐𰈱􈸀񏷿􊂠񐜊𓽏󮧷𕼿𐜏􉹐񯻻𐻿񐔀􈀀񁻽􋃐𿟾􏾯󟬊𛂀񐇴􈀯􏜃𐃏󿸐𓿱񐇱􋂀𐃾𕽟񏼋􍀯󿬃􌿠񠜂𛾯򰈋𕁿􁬃􉿿󿰁􉄐񐗽𖄎󿷶𓄯𰜃􄀟󟿱􌁿򯻷􆾭񯈒𚁯򐌄𞿟񀇹􉾟򰷹󿾟򟬌𑁿𩖶𝀿󏛽􇽐𿠁􅽰𐧻𑀏񿐀𖁠񏼝􄿠񿴗􃀯񐟾􋾐𯫴􇁀񟴈􏹿񐇹󾻯􏜇𑀯󭻾𑾟񠃶􁷯􏴁􎁰󏳶􎀏򰠁𭁰𐇲􇿠𿿽𖾠򏷾􏻠񐤃󠿿򟼈𖺟󱻻𛾿􏣜􏀡𾸊􋀢񿰁􅂟󿀅𤾰򰫤𯂐󿴅􋀟򰔂𓾱𾷿𚼱𰫰𗽠𾴂𜁿񐣻􆽐򀬁𤿯𰟶𓁠񟻶𑾿򏸇𑽿󠧹𒿏򟳼􉿿􀓹𔀟󀠃􍀀򎜐􎃠😄􆄠󏨘𚁁򠴔􆉯񢏒𯄯󀿼𜉯𿇾󼾟󎬒􃾿񰔐􄻮񮻶􇾁𿋷𥀲󢜅􏺲󀌁🂰򰤘􈿎󰔍􋀎򰳴𥿃𭰜􍂀𐃨􀾏󐄁􄻯󰈀𚾟񏐇􃾿򟼩􂿀𿗵𗸱󯇰󴁏󟃶𒹀󰫾􇺑񏬇𥀿󰈉􇼰󟌕􍿾񏿼𛇯񱀌􍼯𿤓𛿁񟻺󶁐𾴐𖿾򱳽𓃯󲜜𐅯򯧚𒀰𞻼󵾿򯜃𐃍􏨔𣻠𱫩􆽠𱈂𜿯󐸂𐽀򾜁􈻠񰳭􍽿󰤈𪁀𰈂𓃮󠃥𣼯󠻲􇁀󎻿􎽰񟸇𐃐􎜨𚼰𰨃􊃰򏼐􍽐񿯾𐀰񟫬􊁠𰧼𜾰򟳿󴂰𯜉𐼟򟨉􍸏󟛮􉂱𡈅𗁰󱤀􉿟󁜂𓀱🷺󱿐񐄉𗼿󟈏􃼯񀈀􋿠󰠄􎿏󏳾𘂐񯛻􉀀󀋺􈁠𐷹󻄀𠠉𙻮󎻼􊿐𰫩𒃰𐔉𘁀򠓿􄅰񯨀􈾰񏠃𗀀𰄃􏾎񠷟𑁐🄊􄾏󟃹􋂰򏰌􊾏󟿯𒀿񿠂􎾯򿸃𜿰񟬑𐃰򟼁􍿏󯔃􋼠񿫛𑾿󏨥𘼰񀗹𛾯򠋺𙀐򐄔𛿠󯬄𓀐񠐍𐂀🄄𞼰𠈌𐼏򐄀􏁐󀃺𓀠🿭􇀿󀀛􋁀𿬄􏂏􏠃𔽯򐔃𥾮򏘁􊀠񟜄􆺐򟓗􉁯󯧻􇿾򏰆􀁯󟣺𒀀񏯘􈽿󯰃𒁀䬳􎷠񯟿􈿐򿿳􉁝򿸄􏀏󯏼􊁯񰌂𕀟𠛹𔀿󟓹𚿯𯫳𙿀𿳿𐀑񟷤􎀀񯿺􌀟𐔃􎹰𠓷𘹽󏧩𕿍𠧟􌹞𠘍𬼯󯣨𥵿𮬃􍅿𐛢􆄭󂳰󺂏󀇻􂾡𰣴􃹞򿇭􉾰񐰄🄞󽳷􍈯򎰆󺼞𯻽𱾡񡋢􉀟򯗯􆀿􏤃𢄏򰐒󥹀󏼂𛿱󮔙󺃀𽸋𤽏󎘆󳼟򐤕𐾰򏏕󟂐񎐀󻽎񰷼𛽀񏫽􅻯򏄍𖿀𰴎􍄯򢋱􌋏򀈄󺂿󭷾󵻿𯐉𧂀󀛩󶿎􏿼𧾰񀗸󾌀󑌂􂽟򐔃􍀏🃳󵀀񯗸𕀯𒟾🃿򰄈􁀟󐰡􈽿񱏴🽀񑋨𘽀򟀅􉾾󿿺𑻏򿳨󳽰񾰂􈁎􀃗􌾠󟨑𢾀񀸁𐃟򯘎𙀏󿷿𚼟򿿚𐆰򐣵𜁝򟤀𫼠𐸁𒼰񯌕𖀏󿷲􍁰􁀅𒾐򯸌􅾀𮓷􊂀񠔂𣿠񐔄𝆰񞴊􁹮󰋸𕁟򿼁􍁏񟻽𒁀𯀁􍿰񐀆𐾐񠛳󬂠𰜂𐿯򿼃𓿠𰧡􇃀񐧾𜄱𠃴􊋐󏷺􍾏􏴋𕀯󀇼􊿑񯘅􄀰𯴈𸿯򯇬𕵿򠈐𘃟񠬟􎀏󐌆𓀀򀓸􏆡񏴐𔂏򰌂􋀿򱘉􊼐񰏰􏿐񟈍􏀀򟣿𨿟󠈄𕀀񰄙𚼀񠌇􍃟򱄝􎿿򠋾𙾿򰌆𞅯񟻼􎾠🠊􍀏󏟲𲿯󀟫𒿟󿸇􉾰列􏿯𐜁󩀟򿫵𓾐𐻾􌺏󏸖􄿠򏷺𛿭򀜂􀾟􀏿𕾿򯤗􊀏򠄗𚀀🸃𔺿󯼂𓀐񯯫𒁮񯰂𓀯󟓽𖾠󟸁𗿠񀏶𓾠򐧶􇿠𿳳𔼯򿫻𕀁񐃠􊁿򿴆􎀠𐀇􈹯򽣸𒿽񠣾𘾏󑄀􍁰𐋽󽿟󰃿󿾏󮰏􍻯񰋮𚀎򐏻𑁿񁟷󣀰𝗿𓁰񿤈𕁰򀳶􊀽񏻽🃀򀘋􌂐󟰒󵿯񀧻󸾠񀯹𔂐𰏽𦽠𐄃􀃎򠀁􇀏󯴁􏀿󏼚𓀠򀘄𦽐򿨂􊁀򮄃􉾰𰜇𔃰𠋻􏃐𯳴􌾿򐈎刟󿷾􋵐񯸅𚾿􀗶𓼱􀈈󩀐𠰆𙂀򞤀𒀰𐨊𑁿󰗻􁂠񐫻󾿯󟻹𑂿򰫽􊾟򑼀􎁐𮠂􂀿񐌘𐽐񐃼􌀠񰌏􄁯􀐊𘿱𐨀𑿑򀗽𓀠񟧼𫀀񏤁􌿿򰗽𗾰򎿭􏁰𰫿􍁯􏷻􋂟󰀄𑼟󿿓𕶿򏧺􌁟𐟵󷽯񀸀􍃏򀇺𖇏󰗻􋀰򀌀𒀿󰓳𐁰񽔂􌀿󠐈􀿰𯴂􈅰🏾𔾿򀏺𕁎񿷿𐿟󏻻􌼿󠀃􎀿򟯹􁂿󰌇󳂟󀈉𐼠񰜃𑁏󯤉𚂀񀈁􃾭򠓺𓺰󰨉𑾑🜂𜀠𐇠𘿭򐏠􆺮󰌁󸽿򮸆𔸠񿨂𕽐񰏩􊽞𿸀𢄠󠜈𤂰􏌀𘃏񿜏𨿰񠛺𙂠𰴇𓺐刚󽀐񀘅𔃰򀄋󷿏󠟲𞹿񏸇𘾿󠌅𒂯򾐋𛀟󠫰􊹏򐇷𣂮𠘑􆁀󾜊󯂠𰘑𗀀񯻾􍺰񀠁𒿠🻶𠁁򏼂􋽯󾧽􅆠濆𑁐񠧿𣿞倂􌿠󀬁􊀿󿨘𝀐󐓥𒁀񀐇𜿀󠇺􉀰񯰂𒿿񐏳𔀐𐣿􇿞󠔄􎿱񠣵𛀐񏈈􏂐򰀄𐹏􏫹𕀟󿸕􏀐🴃􌁯𿳽󽼟񏴃𝿿󿰆􉀰񏸏🾀򰓷􉃀񡻷𪂯󏷵𙺰𿷬𞽿𰨊𓽠򐛼𩀀񐣼𐂀񀠇􋀽򠃹􎀮񟼃𕾀𠤊𒁀𰛳󮀟𿨋󴽀𰄎𓿀򐈁𐀀𐋿􍿏􀠋𜁞󐇸𘿰󯸘􈁠𰃺󻾰򿴂􎿐𐜀𕿰񟿷𒹟􏴄󺂯􀷱􄃐򀠅𐂏󾄅􍂯񝘌𓹐񿿰􊿮𱨃􆃏򰐄􆅐𱄀􈵰󏰐𡃰񰠊𬀯󠏿󸾏󰰖𔃠󟐈𓂁󠜆󶇯𭫴𠽀𐘅𦂏򑓭􎾀򿜊󾀏󰐢󺿐񐸊𚼮򠬊𘂐򍿺𬾰򏤄𣶀󀣺𝁐𐤄𓁯󞌉􍁐🠂􏀰󀏼𑿟󯏘􇀠򀳿􈁰񏳳󲼐🨆𑁀󿴓􀈟򐃹𒁐󏻾􎁰🐌􎁏󾼃𓂰񯫾􃂿􏣽􉸰𑛺􆽀񰋽𓿟󰇼𐺠񯸉􎃐򟯾􋾐򠸊𖾯󯨁𝿀𰗽𐅿񮀀𘾠𰏶𗽿򿳳􈽀򐃿􍂐𐇺􇽠񑋳𓀰😃𔀯򐀈􄁟󯴈󻿐𭨊𒿟򀫸􅾏󏐀􉀯񐓻􂁐񟛻􉇏󿸀􎂐򰔅􍿯񿓿􏀀🫐𐽀𯬡𓂏洖󴿏򟿷󺀰񏬄𒼿򿨀􋁏􀨄𐿏򮸅􊁐񿸃𑺏񿏾􊿠񰀅􋿿󞋹𡽠񟬕𕽰񏯹𑿏򠏽𐼠򰧾𓼑񐼃􎼠𐃽􍄀𠀃𐀑񐄅􈀰󏋾􍀠𠐃𒀏򰇺𔁀󯴋𒀀𰏻􍀠􏓴🀂𐓦𖾍󞴇􌽏𿘆􁾯񀣾𖀿󰷷𕀯󰟾𖁏񏻿𕾟󰯮𕀯򠋩􆁯𠏻􎿰𯰃􏀯򁀎􏃢򾿿󺃱񿴄𚅁󠄅󼇏򿛗󹃱򐧶𛽐󯓾󹼰󏔉􆽮򀜍𒁞򎿲􆷐񟧴𤿑򁜇􉻑󠌌􎂐񠯸􋿏󯤏𺾯𿸓𗾢񎌖􎁿񰗳󳾟򟀐𽾐𯋾𢁐󯫮󶿿󀔣􀿯񞯷𮀾󎻫󶂯󞨌𦸠󐤇􊈠󠌍𑾱𯼅􍀐󯨐𓿾򟔀𦆀񎤋𑼏򿫣𠈽󰠂󽁰񎳩𐺟񀠞𖆿􍰌􊉐󐣠􀾟󯇽𝿯󿬆􋿑򀤑𠸠񎰆𑾑􁳺𕂯񠰣􎽀󐇿􊼠򟣙􌾐𰏺󴾾󁋾􈂮򐣦𤀀񎷶󿃀񏣾􆽏􀛽􌃐𰐧􃼠𱔀􊃯󯸅𝽀񯳸𖺯🬇𖾀񐔑𘁝󰔇𐀿򐿺􏽐􎫾𒵿󯳶􉿯񰼍𚀟󮈂􅾀𰐁𒀰񏰂󪿐򟯽𐸐񏐈􈿯𰇮􅁞󰈃􈿯񐗼𐁯󿗹􍼟󰳸𐿰񠿾𬃐𿳺𗿠񰈊􎀟󠛬𝿰𠘆􂿰򿼌𔻯󠇼􂾟􀀉􊀿󰤌􎾱𠳣􃿟󀜅󩿠򐧶􋼀񰜅􅽿򰌌𓁐𯫶􂀠🼀𡀿󰄒􌾀񏸆􎾯򯠌􇿐􀌰𕾰򏀛𔽯􀫷􎿞󀋵𒁀󟳨𗾰分􊀰󿠒𑀿򾻼𙽀񯿶􌃟󀃷𕾿򰃾􍿟󯬉𩁏񯿙𓿰🼆𐀐򰘃𓾯򐠃𨼝񠨀󰿠𝸀􋷟𯘌􍁰󀃸􈁑󟬋􄾯򐛾􆽀񐏢𕾐𿷕𕿠򿠈𕽏󿷻􍿰𰗶􍀽🗺𚂠頋𒀠򐗾𘁯򏴂𖀀񯼀􉾿𿳹𚻯󏰃􈀯󰄙􉁐𯬄􎿐򐧾􋄯񰘇𘂁򾔉𡆽󡏕𖁞򠇿𣽟񐏺𬸟􂯽􎽂𞯴󹃮𿫹󶻯񿧣󫁱򓃴𒃎󂛶􎶠󯧸𓀾󟃸􉆏𮻬􊾐񰃻󭹐򟴋𕾎󮋦􀋐🤃󯂏󐀕𢾰󐬀𓾮🇳𜄞򎣝𚾿󾧺𚂑🴄🿠󯏗󶾿󎣽𔆎𠤕󸽐󐀍𐼎󐀅𘾐򏐌𒹐𞣣𚇯񿴈𝿯󝤋𛀞󀇻𭿐򐠁󹾟𰟴𛻏󏬃􉅐񀠃𢻠🼇􆿿򿠀𒾠񭿷𜾿􎄅𞀞򯻴󽂯񠨞􍼀񯸅𥄏󀳭𕼁񎰅𙻾򐈁􏼯򟨬󭾰󟀀􂁿􏣠􋿠񰌩𠿐𐔈􉂾󯈈𕿿󏸁􍽐񯗦𖴠򐌓𕀎񠼍𐆐򐏴􇿀񮛸􏶯󰃲􉁿𱄏🁀🀁􊽟󰃼􊃀򿯹𖿐򠔄𚽰񐐎􈻟󐓬􈁟󀓽𑿿򀃾𝄏􏟸􋿯󐠅􊼿󰷼󮂐򿷾𑿀񏠅𓿀񐷜􋽟󐌍􊀾󟤉𑅯򀌀𓾠🼐𐀯󠳸􎽲򿘥􈀐򯸄𔽐򐃺􎿰򀐃􁂰򀔢􌁀򟷰􄾰򟳿🶐󟬋𔼰򟰉𐾿򡜃􉾐򟼀􏻐򀋰𗿀򀋺𦿎󰐀𒁰𰏬𜿀񠘇􇾐𯸋􌾰󀧺𒾿򯸛𕃏󀏴􌁏󰨄𓀀𿐏󪁟򿫕𓿐𠋼𐿐󀔁􏾟󏼃󬃎󿏾󰁐񿘁𓿑񏳠􎁯􀠊𕁯򯴁􏁿򀋻刟󀈏𑿏򐈎𕀯󏤅𔁐񏿽𒿁񟷸𕀑񿳽􌿠𮐀􍾮󐐂􋾏򟯻􋿰𠋷𘀟񏴀􏵏󰋽𔾯񿿽𔿰񏯿𕿟􏼄􌃯刑􍽾񠌁𕽿􀰂􏂟󯴁󻀿򠋺󴾐񠷿𓁰򰴋𗾰򐗷𒃟򟴀𘁟򮳻𚽠򰜐􌁎𯛳􎁡򀏼𔃟󯷨𘁠񯸌󶁏󠏼󴿟󾟷􏂯󰃻􆽯󿠍𮁿󏼃􏽠󟣶𜁯􀋳𣁯󠤊󱂞򀓾􉁰򭴐🁠𐋬􊸠𰔀󯾠𿳮𑾯򏷷𑀐񰐂􄄏𰫵􍾟󀋝𒁾󿸀󽀯󐣺𛂏򠈈􍿠񯟷𒼰񏴉𬂟󠣻􌾿􀘆𓂑󀜉𙀟󮸄𑿯􀣿􂂠񏻵􎻏󰘃􏁀𮴄𔂀🴃􃿏򏷼􎿎􏼃􍀯󑇼􋀰񠋿􋀀򰷹􋼿򐰗􌂐𰣻􈀟򟴄𔃿󰔇􇻠򰗖𗄠񀛝𓁑򯯻𮀏󐤆􎿟򟰈􊿟򐌀􌾟󀘆𐿏򍨁􎀯􀼁􏀏򿴊􎾠𿴁􏄿󐌃􌻏񐔃􉿠𐀃𕿐񐔁𗺿󏠃􏁰󐯺􍀟󟬆󸿯􏷾􏷯􏇽𘿐𰐀𖻿󐄈𚁍򟼆𖶰􏸒􊀑񯟸𚿰𠣞􋾿񏗠􅀰򟿷𑁁𐤗𘷯򰋾𥺐󁀘􆾝􀤂𔅐򠠌𛀀񯧾𗶯򠀋𡿰𐼉𖂯󡼇𒼀񀘢􊁞󟔃󿂿􏐉󷀯񀘱𓼟񏯿𒅠򟷾𖿯񠰋𘀀𠇾𚺰򰛼𞀾󐴂􉂐򏐇󭽯󠏜􇀠񯃼􎽰񏠀􏀀򟻽􈼿𐘂􉾿󿰃𠿟󀘅􆿀󟛸􈼭򀄅􉽎򿐁􍁐񰨔𚀐𰌜𕿠𠇻􏺰񰄂􍾟󀋰𐃑𯄀𙁀񑏼󸀏􀇻􌾍򠃾𘀐򯳾𘾟󠀃𒷯󀋼􍿟񿨆􍽰𠈂𓁡򯯿􋀱𮐄𗾾𯬄􉁠񰔑𖼠𰇱􂄐򁟷󶀀񭫳𚽏󰣠𦼀󀴅𞁟󯬂𡀰񀇾􉼟󏈇􍁮񟯽𒁮𐀄𓿀񀏥􆀠𠏽􂿠񿸌𡿠򟰍􎀠𠈆𦁏󰛾􅀟󐰉𓿐𐬂𚀏󰋱􈿯󠣸󭀐󐈀􂾿񀜇𙀀🬇􄼀񰜂􀂏򠣫􊃠􀌈𓂠񍈂􁷏񾀊𐆿󟯭𝅐󠇹􂂠񿜌󺃀󠈁􉺠񏿲𛄠󯸀𑾏򐓾𕼀𰬑􎃁𯬊𘀠򡼀􋄐񯻯𔼿󰋯𣼟󠿣􌿑񐷿􅿯򿼄􍂯򡘍𘾞򠜈𐀰񏠊𓃀񰈅🶀󱃵𝃏򠯿𑀏򿣿𐁯񰄃􃀠𯿽􉿐񿛻𖹯􀫿􊁮󟰈􁽠񟌄𘂎󠧼􆽠򏰇􌻟񟠉􇀰򏸅𖃀𿈃𒂟󠄈𔁐𰄁􋉟󿐂𕇯󏨃􍀏򠓲􎂯󿰃􆁟󀜇𓿰񟧼𑂿󰗾𓾟󯠌𒿯񾔁𓾐𐋸𑀀򠋸􌄮􀔕𪃯𐋱󴂯󀸅􏻯򡫪􆁯󏣶𘁲󑄊􆀰񐳽𢻐򿳽􏿡򱇘􍹟򑇹󼼞񰇺𜽐򯣾􇆏󿟬󹃏🌞𜼠򿨚𕃞򰌋𔽿󰰏𛽀𿄌􋿯𞌀􏂠􀌓𐺲񯔆􎈱򀿺𒂑𐴛𑇏񟴀􈹎񒯺󹼏󟷺􌁏󀿲𖸯󭰉𚿿򠯹􌳽𯄔󼅑򼼆􎀱񟴀󹷀􀫲𐂿𠣿󾉁񾔁􍽿𯈈󩿯򢀅󾳱򰗳𓁿򰄇􎃟򎿶󹀲񐿴🽎􍜆𖁏򯬁𲿡񝤆𢾰󠈩𠂐𐘗𓻀򐇾􉇐񿫴􏾮򁔒􁁡񿿼𪽿􀔂𬂑󐄭𣀲󱈀􉃐󿬎󯽟򰤐􁆯󿏫𜸰󒇸𪿰󐀏󿂒񰘝􊂍􀌖𾿐𮰔􍀞򯧫􉃲񡋹𥺿𠻬􂃟򯌩􎃰󀯭􋁟𠄆󩀀񡤟𗆟𠬉𮁐񠣮􍀠𯸎𫀎򠬂𲾐󁓽􎁰𱔋𞃡􁔂𗻯񮴂𡃟񟓳𖽯򠸉𙼮򟰗𗾲񠗷𒁢񾜌𽄑𢀋𕀮󬼖󿆰񲐄􅿯񀏢𐷁􀬍𓁰񢌜𘾠񿘃󻽮󍨁󲾰𽀌𓁮𰃯󽇐򁠙𔀿󠼛􈾾󞨄𕁮󠃽𖇏󏗼􊶐򀄁􁽮񭧾􍁮񀔔𐀀𾬕𐿏򠘈􎀿𿐃􎋏󾟵𗿰񮛽𐀠󯿻􍂠񠐃𖂰񟴥􊁟𰗳𔀠񿠁𓁠򿜌𐂏򰀊𜾯󠗲𓁐񠄈𓀀񎣽𔿐򱰃𑃟󠔌𔾿󰔅󻹿􎔀􏾐񀐁𖿿򰄈𙂀񠓽􎽟󠃽𐿏􀃳􊀟󿜅𑁟󠓿􋼟򲏿𐁰𿿻􌀠򯸇𚾰򟳾􍀐񮸀𔽀򿼊􎿯􂓬􊇠󰌠󴃐񰄇󵀯򱄍􏃐򰋤𐀐򟼆􆾏򿌉𞿭󰄄𒻏󏸄𕃏󠋶𗿁񏛭𢀮򠏤𙄀򏫩𰾑🧹𙽯򐳻􌁮􎴁􁿀񟬄􌁟𐌈􏽟񐋻􃀯󟧷􎃯𠈏𐿰𿠊􌀰󠈍𜀐𐨟𛿐󏰂􅾟􀫼𔀐򏬂󵀐򐛽𕿀𭤃𖷏񠰁𓀰󀋻𙃎🟜􀾟򐛴􌾀𠏘𔀀񠛓􍿯󐋽𘁰񿷾􆼰򐈅𚾟󀣶𤾀񁈆􋀾􏜅𓾡򠀊𝁿򯯾𙾯􀋾􆼟󠈃𛃑񠼜􎁀񠠃􅄟󿣽𒽯󮐊𕁯񿣮𐽟򿷬𖽯􏬇󾼰򮛽𘃀񯬇𖃟򑄤𬂀馧𓻎􎬉𧾰񡛾𠄰񯿸􏂿򟛮𓿑񏸂􈿯󏯨􂿟񿐂󽃰񐏹𥁀񐄉􀾀񐧺􏻠񿿳􂂀򡘀𔂯򠰂􎾠𠔀𒁿񀓼􉿭󞿹𓀠񠏿󲿠𡃸􁅯򠰅􀁏򀟭𘀯刈􃄰󏜗𕂰񟸕􋃠񠌌􌀏􏌋𘃐񠬇􈁰򟸃󷼿󏷼󮆠𾜍󻀏󱗼󿺟񮠐􍁍󐻽𒃀򿬌􊄠󯋸𑀠󐣽𣿟򰋹𘾏𡼂󽄀󠤖󲆟󠨇𢄾🼀𛾁𒈕󽂡𰳧𗽡򎋵􈺮󠔒𧿀񀰀􊿾𠨃􃁠𠇻𓺟񰤖🻿𰈁𔄏󠜃󾄀򾤀𑾏򰜄􉻞󰀍𗁰􏸃􌿰񟷼󩀐񡠆𑼏󠀅𦀰🷴𝂀󝰁𖹞񰫼􍿏򐤎􍽯𐘁􍼰񐤂𔿟󀏽􍂠切𬾯󿣾􋽐𰇾􋆏􀜂􉂯􀗽􍿱򏠣𕻟􏷹󶃯󐌙􅽰񀰄𛁢󡀜𠿑񟸁󮃐񟀞𬂱񿰉𓄡𐫭􏸿򑨇􃸰󠧵𝹿򟨑𕾰🣪􍀰𞬀𘁱񑀔𣿯󀿲􏿡𱀒􃃏󀜏􏁯򟤕𖽱򱀘𬼡򐌫𚆲򁇾𛃡󐸔𚺀򱴃􂿏򁷽􅽏񠸂𒅰񐋔𒽟􍗽𕾱񠃿􋺽򀌍󹃾򾸇𔼠򿘂􀻁󰋪􊁞󠌋􈀱񯈁􈁏򯜆􆿏񐠋𒷠󐓲𒀟񐀅􎻰򟬀􊁍􀟰􎾐򍃿𐼿􏯲𐁿񟠃𕾐񯸅𕿟󯰏􍹑񀜂􇵐񯷻􊀐󀗾􊀁𯷽𘀰񐄅𜼀󎼜􎾯󿴀𐿐𐃷􎾿󯯽󸽯񽸇󮺿󀴄𕂟򠌖𒁑򟼀􏀐򐟿󵁀򟠀𐿰򿋿􁀯򀓰􎂏𠈀𘀀𯷝𓀀񿷰􋿀򟿵𖃟񯟻𒾏񯣾􍁟󏧼󽁠򿛸􋼰𿜁􎀰򟯫𒿿򯸄󟽮􀈅󲽟򿄅􎿠𐋽𓿠򟸃𙺠򰨁􍾯򐟿􌀯񠀁􅴟􏴀𖃐𿻧𗾡𯳺􏽏󏛰𕽯񐬃𖀿󠬗𐃠𿌃󳂯򐋾􈽟󏠀􏀯𯯻𛿐򀣷𥀿󝘆􊃏𰃯􇾿󏠆􍿯󐼅𕂏󿏵󹀯򐼅𑃏󀋽􋁠񰫾􀿰򏳶𘾿𿤃􎾐񰤏𖂠𽌅𐂏񯷻􃽏󟬃🿟󰜈􋷠񰰈𐾡񀇽𠂠􍠉􎄀𠸇𘅰񎇬􏀐򾰊𔿏􁜇𐂀񽳰􌻠񠋽𠂰񐏶􀀠򯸍𓆰񯸛𖁀󰜀𐁀󐄆􊿯󀴄𘾐񏄈􊀰򀠇󪁀𠌂𞸐󑜄􉀠񠃵𞻟󐇷􀿾󀏽𙃎󮧺􁀏򏓻𐀿󠻦􅃱􁟟𖀏񠸇𘾠󞨅𓷯򿿽󼁭󢏣􉿟󠤗𬁐🸁𥇟񾌂𑂰򏳩𕀿򟏴􆽟򀬈𠀏󏘉𝀯􀋲󵁀񯣹􍃠󏧳𖀁刁𑽀񎴆􉀿򰸂𒾀񀀚𔂿𠠅𔿟󟣚𔿐󰗷𪽡򑬁􀀿𭬗𒁐񏯴􊿮񯘌􂀍󰴇􃿰񀃾􈅱񍀆𗿐򟬄𲅐񯼍􅅿񎳧􀁿𠜗󺽐񯃕𗽞񮜋􂽏󰯴𕆒𰏹󹂞򐏲𛅁𐈅􏼰򏸂󷿏􏣿𚃁񠳱𿿏󿜡𴁏𐔊𲃮𱌉􈀢󟏴􀈰򮷺􎾟򾜂􉺐򠣾􌷀󟿜􌀏󟛡𭼿򰏿􇹐𠏺𬀞􎰞𮿿𿔈𣃟󝴖􎸯򠐄󶸟񑀂𕅑󐰄𩀲𰈀𓿐񯬩􎼏󡼇𗁭󱋤󥸰񰃿􄺠񃃲𞺏󳀈𯈒񿜅􊀠񠃸𚀰񟗵􍄯𯴁𤾀񀀆𥿀𮿻􇀰񏠃𩽲񑔁𨃏𠀓𝾏󝛼􋃡񐐏𘅯󠫺𩀯򁼢𓾿󟿳􋃑򁌅𐼰򑌃􊻡󐜃􆾞򎴔𿃯􁷩􁀞򞐏􏼟像𒃠󢀄󹾐񮄄𝂑𰤧􆂰񠼃𕀏񲠄𘂀󑜟󱂱𢧼𡄠򰧾𜀐󱤕󴃟򐃭𓻾􀄓􆾏񰣳𖄏𐗸􉀱𠜁𾽰𠐃󽀠󐠤𔼁򀏸􈵯򮘠􅾰񀇿󺉝􀣙𪺰􏿸􀉐󠔘𘂡𰷻𜸰񁧶𑶠񠄀􁅭񿀠􃾑򟛽󿾞􏗭􄻡򐀀󶄀򏘮􊀡򟯐𒁠򮟿󹵰𯬃󺀡􀋾𓾡񀸊𗺀🷷󽹐𰀰𔶁񿼄􍅀🟾􎿏􀬁􋀟󟓻􎁑򀘟𦀰🼁𝁀񱼀𖽟󿴂􋿯󮸜𓿠󀀂𗁿􏈅􋇿󿛾􇼿򟿲𓀐𰠁𒿿󱧳𓅯󿬢􁂏򠛿𓀀񯸋𕾯􏬃𐿟󯗹𖽐񠃯𔀀󡻿􎁐񏳰􈅠񯷿𔀀򟌀􎾏󯛶𙁐񰏭𖂏򱀆􇃾󟷾􎷀񟳦􄻟󐧴􊿠𞿸𒸠򏣷􈿢󐋹𒿑򠗾𗃐񎼂𫁰🰏𘀐𐌗𑿐򯳻󾈡򏠂𜁯󏫮𓂏󝼍􍀀񰨂􍾏󟻺𨄀򁈆􊿐󐄀𒂏򀄃𝺰񐻹𙀀󟌈𖿞򠐀𗂎񯨃􊿏򿯷􈀑󑄁𚺰򏣻􌂏򰏻󸿠񡠌𦃿󏯶𑇠򐜎𞿝󰜃𒃿񐔈𒾰𿤂𒿏􀌇𖃝򯏶𚿞𯘃𙂀򰤅􈁠񀔓󿁐񠯿􆿟󐣻𒾯􏌁𗾀𠄀𘂀񯨇􏁟򠃿𫾠󠄍􏁐𰜆𝁰󐨀𡀐𮰋􋀀𰛶𜼠񐄁󶽟񿰅𗿎󯿸𑁏򐴄􇾰𠗵𕁰󠜚􃄯🻷𩀯󲇪𖼐􍟵𖼟󁀀􍾀򐔓󿀐򠠄󸾐񀳽𐾿󐃴󹃀䳭􉾿󝛷􉀏󏏻𔂿򏳲𕂏􁜔𓂐񟴇􉽠𠸁􌾿򰘒􊀰񁄉􎿏󯘁𕾐𞠀𔁟򾷢􉃯򡌉􈾯󁄇􆿿󿈖𓸑񯷸𤹲񏧺􄂁󀘂􀁿򟄚𕿐󀌌𝻐񠣾𛁟𯈕𖺀󟇳􈃟򐛪􎹡𠜇􆂐򠣾𛸐񀀓𖇀񏘅𜀿􁛹􎇿󰋲𗂰񀄇𙁲񭬞𒋏󑰐􃀠񐰂🺱󁰔𘁎򠟑𥿏󿓴􉿑񠈈􅃟󠏾󱁟󾰅􅾿􏰏󽽁򏀆􍂯󠤗𦀿󰄠􍾀񐠆𐀰󯓝􄀎򟰃𔾯󏜎𑅯񟃽𕀀񟻵𒿠򑫿􄀀󿐕𔵰񯨇􍀰񐫹􄀿􏷺􆿀󠜆𧄠񟸉𘀀򟸑𒾿񿀆𕾠򐈚𑹰񀌀𐀟􏳰􌀯򟼁𦿒򁃑𖿿򮜍𙾡󮳹𔃾󐘁󶅮􀰈󾼏󠄍𔹒󾘗𬽿󰌂𣄿򐗾􊄟󟟯𒄏𰳫􃿐󠠉􉽞􀠊􎸯򀌈𚅾𰫸􋄠򐌂𰃰󠈔􎀑󯬉􂿯𯸆𤄑󑟵𩂲񏰨𽽯󠬊𧁠󡷧🄑𿔁󧇱🟵􌄀񯤇􌾎򐛿𓴏򰃳𞼰񀏧𚀿𯼃𞹰񠃺𓸿󯰚𹀰𐈆🁯󯠉𕻐𐇻􅼿򯤃𗀡𰃳𓀏򀏽􎾀񿛼􍺰𱨁󽿟𐯳􏻯𠇼􏽠刂𙾯󂈅𳃠򀀈𕼰򡇷𝿰𰇸􉂟򠗸󾾠󠃿𢿿󿨀􌾰🟶𑵱󿸃󸁟󠀀􈾯󀗸􍾏􀻵𑻯󏓶􋾀𐌗􎾏򑀆󠽰𯬉𕀀🿽􇁐𠋺􉂟󿘁󵽟󯬅󿁟򯟼􎿐𐧾􉀡𞛾􃾏򾗨𗁟򯫶𖁐񠄅𕿠񡇶𔂀񯤌􆽏􎴃𒀏񠏺􌽰𿻵󲂐񁇽𓃏񞬃𔿟󰛬𖿿񱨗􀂟򀐅􇀀𿯿𒿯󀌓𔅀򟧱𕾝򞴊􌄀𿈋􆿐𿧻􎂏򠗾𑼏񐃶􌼯󯜈𑿐󁟻𑿠󀗾􈿟񰃿􈅰򯗼􋽯򟯴𗿞򠌆􏁿󰗿􈁎󰇻􏀯򿴁𙼏󰌆󠀰🷲𔵞򐀊𐿯񀯶􆅏󀏺􌼰偺􍶀򠘍􊿿󟷰􎾰񀛡𒀁򰰑𓁰򏜀󺂀񽻾􇼐󯷽􏽐󐜞𕾾󠛼𗾀󠫶𓻮򯐀𖃟󰓽𑀠񯈂𗁀񰐉𙽑򟷑𓁠󐰂𓃀𠔔𓿟󿳮𒁰񀃽𡽱𰈍𔂠򾀅𗿰񡋛𑺀񠜙􎀮򑃼𓿯􎤄󾿿󟛤􃾿󾨊𐼀񟘃􍼀󟐅􎁏򿌌𐂰򎧸𡂂𐣼𒁢𞸃󰃡򿫾􁃀􀳾􈂀􀷬􇀠򀤂􋾟󠃸𐼀񞷴𞿁񱃶𘽠񯌂􏂯𯸅𔼱🤃𧽀󁠏𒁐򠓸𖀁񰔁𓇠򁛲𒿾񿯨𐿿򀏽􍁭󠏹𚂾􁛺");
static const Tensor<128,96> layer1(U"񻒶򫵊񷷋󔈼򲏋𻞜󍢡𲴽󝫾􃲅򭢫󡦵󌏟𒣃󌁗𮶽𾮙񣲬񠋃󮽗򔏛󴶂񍛌󒐼󊯴󓷤񺃫󧒁󒏝𜷎󍽨𹘽𗾾򳱙񓗫󑂷򭯘􆐡񍫳򀆾󽿆򃵥򤈳󣥹󽏗𮑔󍦾󟞽𛬌󃵷𵼣󢹉򥏗򄱍󍆷𔤽򭤹󋵗񀦓򺗖󟯍򾙋񎷁󣴽򈊿񣶙𜙳󘠉𑯀𑧛񌍏󖴾򸡮񫱝󕊻󨄁󠯆󐾸񍠰񓆼򏧅񫶷򥆛󮧴󇏕񃷧񌸥𳰽𶪪򻴨򲶃򣙺𯎷󑲬󍑨񦐽󷓜񃵜𹦓󁑄𬏜󘋴񌉠򼤼􀜢󓻥񾐃󓡔󿏃𑨑񍼢󃼺񼔩񋵕򥍳󣼊𥏮򁹡󌅭󙬽񑑀򻴪􉷓󃅚񳯜󙱾񍓽򮢽󁮃󓷮񳽳󘋕񉯉𸺱󍔮󭠼𸑰򓸱񾘳󀁨񕯔񖯮󌂰𡀽򱲮󛯧򔚛󥸂񜯋񕶦񉍼򀈾񤴋𣷐򻄓󂹏𓏍񑇆񋺭򫼻򼃼𓬫󳪣󉂲󧎾񰪍񋻖򼴻򞧝񓭏񠔃󙑋򂎰񔄟񌶓𛌻񠎻󣭃󦼃󄧩򙎻󹂑񋯬򳌼󪥪󳮺𠡓󂦻𕎴򲔿񌠟􀸻񎲒񳬓񸴳󅤁𓎲򣔷񌀁󍨻񦇿󃭛񸸳󍄢􈎳􊘘񌶨󠜻񱻣𓲇𺓣󙈚🏉𴄏񋃥𵰼񴱜򳮳󵒓󟱐󪎻񗟨񋻿񪘻󠗂𳱋򕾳󁧠𯎳𭒺񋆾񭤻򐇐񓮧󝵳󆉎󘎸󕦥񋮟񃌼󠇯􃯃𹙣󝝛򜎵𲀓񌶰񑐼񶗀򳯱𔶓󁻸𜎺򯝡񋙨򹐻󡊋󃬂񍝳󒙊𭏍𔬅񌒂􉸻󣇣񓭂񶎓󅫬􀎸񚋊񋼊񫨻𐕻󓮞󍯃󊆺񭎻񩟓񋂸󠐼񂾼󳬸󼌓󊒼𭏉󻣗񋄢񙌼񡧺򣯦񞁳󕭺𖏋𰀋񋧯򚼻񅔀񓯆󯰓󋝪񃏉񜜊񋻼񰼼􅟀󓱃򌑃󐘂𘽀񰫾𣃿򟳺􊾠󀐄𦻏򰸒􇀯󯣐𜀿񟳤𘂟򟷒󩀐򿓸𝄠𐀄𜀯􀰄𐀿󟘃𔂠􎻯􆽿񿠍𘿟𮯰𔾏􀟯􊾿󞜇􇿐򀄍􋼏򐔖󲀯񏴕𝃠𡜍𒅠򏸀􃁠񟳳𝿿򮛴􈹿󮠂􉼐񰔉􂀀󱫱􎶏򰫳𖃀󿻣󯂐񲐀􆀰𠠌􅾰򭯸󫾐󠃵𒀿򱓮𒾐󠸌􉾠򎌎􃻱𠣰𙆿򱜏𝃐򲇶󥾰𿛶􉂯󰔊􍄯󀇴􍿿󀌀𖈿󀴕􎄏􀨇􏂐𭇺𒁎𯻼􍿐񿯼􇅟𐏿𞿏򐧾􎅰🸏𑅠󟗺𔾰𯛥􄾠񀘉􅹯񿨉初򐇹􋁾󏠟𐾑򀔆𓹁򐰟𑷑𰌊𦾂񐘦𦼀򱄜𤁲񞋨𜿝󎀠𖁀𑏛𐶮񰿼𡷑𰨀􉵾񎐕󭅝򮫥𤽠򱄭󺋭򠨨𘷁󀼅𢽐𯀁𤁿𠇡􊺝󿜂𧹰򞀛𤄯򱤖􈹏򂄀𭁟򠔍𐈿򟴆󻿟𰜃𣄽򾟭𣸡񞃝𫄏󞰍󱄿򠿥􀂭񰴒𐼯򟜇􏃐󿣲􅁡񱼄𩻑𞄈𱅮񁴊􋹁𠇺𢃟􎼇𑿀󯳼𠁰񐤑􈄏󯌇𧁾󭘋􃾐񯠑􅄠񯈊􎁀񯃹𗃏𿸊􉵝򡃖🁐򞼘𑴠𮤒󯂰𡇽􊻑񯗬𖂀򰟺󸾐򠋭𔀐𰳭􆀏󐸃𞼁񾐕􆾰𠄇𐆏𑇣􀿟󯠄󹃮󰟑󤀠󐛡􃷟󽯸𠽰񠐇𐁰񮰀𒽰񟘔𘾟򯳩󦽞򟏪􍽍򯈆𕺮󿗹􊃏󠇷󽀎󮔀󽾐𠋶𖿯򑔇󮴑󿷾𗼿򑜊􂽟򿷐󳀿󠨐𐁏򟿸􄀿󟯿􂸯򏏼􋃰򱏾𛽟񀟬𓃯񐣱􅀀񿗸𙻁𡏽􅹏󰃱􀂿󍸃𙹿񞻽􆿰򀳮𓺟𿸑𓹰񰯸􅽟󠟨􍹑񎰌􁾟񏧣𤿏򐯶𗺿񰣾􉃐􏬅𔀝򰠃𖾱񿋽󰁐񀨆𒁀𯄌𑀠𠨂􊁁򀰊𡁠𞷜􏄯􀘅𜀀򀛷𔁠𐈍􉁰򠯤𛃮󰌇𔂠񢃽𖁡𐧲𠁏𐌅􏃏󠐅󳵰񐴎🿑񰛴𜅿󐗼𑃀򞣱𝾿󠧾󿃐頋􏁠􏯽𗾰𿻲􂀑񮿿􏂠񮔈󽄐򮗳􅿐󿳲􉾠󱧚󼂏󾴅𙀟𑓹􂹏񀈈􏁰𞿽󵄐񱰏􊀟򯓿𞂰򞿴𕿯󯃽𛄏􀘌𐀰񏌀𔄠󏘙􇁯񟰌𝂯󁈄𩂿🸇􈃿򠤕𜽰𡄝𐾀񿋶𔂀񠘄􉼀󰣹􂂀􀏽𐅏󟳼𖃡򀐋􇁠𰤗𗂏󐏥􈽐󿻸𕄯򮼏􎃰񿠔🿐򝬈𔁯񐟿𕁍򰣳󼁑򀌆𫅱󳀑𬆢𞸎􌂿󡗴𗾯󮗕󴽐󯘀𧼰򰨎􋾐񑼛𙃀򀏮𛿱乁􉺐󞜌􈼐񠜖𕿁𢓽𲷰񂿴𙆎󎧱𒆀𡸒􉽯󾟳𚁀򲃼𙷑🨌􃶱𱻸𗶍򏛐𞵐񰓗𓾏󯯶𜼯򽰂􄂢𽠃󶷠񭟣􁅮𡏵𤸽񐛸𓸟񁋱󱷯򮴈󺅿񠟥􀾾򏨆󟵭󜿸𔷍󞷰󯷟󿇬🀏򢨉󺃑񿷺󲹐􏟢􇀎𾇑𐅏񯴂􁅟􀃸􎂁🼉􌄠󀃼𠆠󠧝𜽝񟳼𗀠𰐝󽂞􀸁􍁰汧􈽏𰿻󪀀򑄍𕼀򏼀𠃮􀬈􉁀򏰋🽐򰔌𓾐𰣽𡹐򑗱𛼱𱬊􆃡𮗷􇀭򟳼􄄿󯴍𐼠𐛼𘃐𿬂󴸑񑐍𒁀􂔈𓀡񀇾𕶿󾼀𐀟􀌁𕽰񑟾𖃯􁀌𔁾􀠁𥄠𱼐𜂯󿌄􋀿󐤏􆀀򰯾􈁐򰏶􋀠𠟸𞵰𰼎􆃐񮼐𦁒򀴔𢅞𰀜󻾁𡤜𛁒񿐊􃹮󰗮󺄀󡴘𢃯󯠒󳼰󞨠𖅿򰴒𤂾󲄩𝻲𡔁𙀳𢤐𹇡񏌋🅡浩𦄑󑓳𐁿򿳮𔿡򒸗󲃾򀫹󤃀񟓡􊽏󠀅􊄐򏼅𥼰򯯹𡄯񡃵󠃡񀣻𕿏򐘆𚾠𿀑􁶟򿷿𓾯򟃑􉄏򮈊𝿀򀧬􏽾􎻻󲂟󐀂􌁁𐷯𖂟򐀌𓀰񰷿𘾯񐷬􇃐񞔀𥄟􏰆𔃠𐼀𑁱񏜛􎀠󀿼𕆡񑬉𗵏󮓹𝄾𡧾𕂀񿨀􌀽񟐏󟇐􀗨􆂀򯟤𞁐򏤙𠈑𲜝𯄀񁄍󲈡񡟶󟁱󰼅𖇲񯴠󹽟񠤃𛃯򰼡𜁏񑰚􇁏􀜅𝿰򿷵𚀯󏳾𐽰󐸇􎼠񿤐󵂝󏻻𙁰񰛜𑾰𰇾􅀠򠳽􉂁󯰍𕂿򏠃𕀯󐬂􊽡򠨆🿰🤋𞸿񟷳􎾏󰰂􅅐𠫻􎀿󟀁𱃀񢌂𑾿򠬌𠂠񠴏𕿿󡘍􋂀񯇵􎁟󎠁􉺟񯔋𛾀񏜇𔀯󏠗𖂿􀐁𞁰󏠅𝄰񿛶􍿐񱘆𙷁𮀅𘂰𰘆𝿏񿗽𒾯󑏿􍂯򟴈𑄰󿟧𖵰򟬁􎾠񯏶𐿠󟛾􇂏񠄒􌂁𠀍􈿠🇲􉹞𰃖􊾟򠓸􋅰񿤁󽾿􏰃􏽠񟓚􍀱󏼍􍁿􀋴𔾝󏛫𫃟򿯶􍁞񟳻􈀟򰔂􉽏󀿼𞿟񰗻󼾀򐃿􄀐𐐙𒂀񯐈𔼐𠣸􍀠񰈑𐁯󏜆󶿑󝷹𓾠񯋶􍿠𐀀􏸿򟜀􆿐󯧩􌀀򞫿􆾐򠣰𝾰򑛻􎂯񯔂𐿀󿨈𓁐򿬆𔀏󀓥🁿򞯿𖿟򰿹􊄿𯋻󧸯󞧵𠼞󏗱𘽱񠷳𩾞񎜚𝹏򿗹𘼀򯃸𛀿􏿞􌿲񠗰𘼮󐴋󣹀򿌃󿁑򟓴􌼟󀐍󺀡򏧲𚽟񐗶𚁀򮿴𓿟󟤊􍿰򿷻󿁠􎿕􋃡󿟱𕿎󟿨𔻐򿃺𩿡𐨜𚃰󠗢𮀿𮌜􎿏󀳾𗅀𑌃󾻟񯏶􅾰󀄜𙸀񑨃󩄏􀷫𓺏󁓿𨀞񡄕􈿠񰀍󱁡񰐃𜿟񠫯􊇎񏯱􍹱򎳿𮂑񐬃􊿮𮳒󰸮󎯦󼵰񿨒􉸟󮓭𕁼􎜁􀶎񀰝󟺏󠷨󶾿󠟚𦻱𿛱𜉟󮓼󩸎񮟧􍸟􎛯􇶟򾏐􎿀󾧬󽿿󰯻󷹞󐇵🼏񐫻𑺠򮓭󲿽󞘃󭿡񮯲󿀏󀋯𚀿򠘊𐾿񰬏􎀱񐀀𛂎򯇐􇽯򀤃􌂮󰰋􌼠򏣸􉽯򠋳􀺽󏴅𞁯󏬑𒾮󀬋𡽯񯜆􆅀񠀀􌂎󠧻𚁐򞤃𝻱𐓱𧼿󠨉􉼏󿨗𚿐󯿶𜼟󰬂𪁠񟧺􁄐񟔄𣁯󰛵󢾿񐀃􈿰񏿽􉾟󀛿􋿀󏯾𑾯񿷽𔾏򯬃𑾯󏨇𱁠񠤄𓾀󟇴𐁐𐿸𛿿򯧠𖁟󀇸􈅏򏬉􍸏򠘅􃀁𿌔󻉒񀷻𖈿󑠮𛼐𠼠𱈞󍣧𞉞󡈙𼼠񌿩􆅏򎄍􄇀򿛺􅷿񟼊𗅏򮬩𓄑𑯰𣀀𰳿󽅁񐴗􋿀񯼕𒾲󯠑𠺯񀔍􁁡񀷾𦽢𠀖󲄑󂄝𰽱򑨓􉺠񠄜𺾐􂤌𥊡🳳𧆑𭼟𶌏񁰃🽀򾯬𿺂񒿼󺂏򀀑󺊑𑛵𧂲򒸚󾇞򱤱𮹢𲌀󧃰󐜘𭊠񡰂𦾐𱬌𼾂򡼗󟅰񱤜𢷠񰇸𓁏񰀏𓿿򯬅𠀰🼃𗽡񱌄􍂐𰠇􄀠󏛺𨁰𠟱𕂟󟳹􏀠򱤈𕻏􀼔􊂏󎿹𓼀􏧰􄀰񠐈𝀞񐤅𑁿󑐆𔁞󐘇𓀯󯰅𣁿򐀇𑀏󽼄𚃯󠘃󺾰񯬔􊄰󑃿𘂏󰄓󽻭񠗳􏂠񐀁􍅰𯳺𣿐𠈁𝁀󑀈􆃍𐼆􊀐򟼑􌽾𐓠𭅎󰐅𚿏򏏰𘾀񠗸􍺯󎧹􏀯􀔊𧃀򿸁󪃿񰏜𑃀𐔇𐂏􎿳𠀐󡀋􄽀񰃿􃻁񠠈𔃠򀜎𨿭򰿙𠅠񰜌𕽀񀿸󱂰𽸈􍂿󐌈𝿿󿛸𫇟򀔉𐂀򍴙𒄐󀜏􊀎􎴀􅀏𐠑𛹀󟈀𝷏򰨎󼾯򿤈􃁯𿨁𔀰𯗹𚄐򏴍􇿯󁓶􌆰🸃􈂟򽔆𑁏򏴌􏾠󯗼𘆰򠃼􋂀󯷾􎾏󿜣􎁑󯔃􋀐򏌜𒁁韠􋻟򿔀𖿏􀃻􍿰󟴡𕀞􀗷􍼏򀳯𚀰𠏾𠿐󯼕𑇀𠨅𞅞𾘚𗂎𠔂🂾𐫤󪸟𰓹𔾡񐋱𚽱򀋽𨂁򐓱𡻰򑌊𶁽򏰒􍿠񠟺󵃎񐨍𠽐𠿠􄹾񮟺𜷑񀴈𬃠󂀌􈽯񯇶𒿐򯸅􈾠󯛸𖽀󏨎𖁏󭰆𒂰洖󾀰󠨂􁿱񐤅􉽏􀀉󻿀񮿮􅄟񯴔𔿟􏷼􇹿񀈐𚃿󏯳𨃏񰧽􎺠񠼉𖆐𐬒􅂀𿣙􌸏񰣗􃺀🄔𒄀򐘓𩂠𐄔􈃀󟠟􈿯𠯰􇻏򀗩􍇠񿤄𚿐񰋳𝁠󟄕𙁐𮿡􂁿򟴀􄀀𰈘􏄒𐣻󻂠񏤏𤁎􏀒𠁠򏯢􎀡񁀀􈁰򀤀𤄠􀴉􋅂񠘝𚅱񡜃𥈀󁯸🿰񡫾􏃐񑄡󦼟􀠜𥹁򡴔􆄁񡐄􇄾􂫧𭇐󾻷𐈡񭘗𦉐𰸊𿇀󡀒󼅀򑓮𞃡𱃼􎁡𡠫𖆏񁜁𝅰򂜂𫂠򡌗𗶑񠣧𑃱🔔􏃡񰈃􈄠򏄂𓀠񞻶􋇮򾏮􌉐񱀆􎁰񾔍󺾯󿸋􈃟󠤇󸀟򰬙𔼾󿸎𖾠𐗒𘼀󏓹𘁰򿛦󴿠񐔖􍻟򠫷𢀏󀔂𣿝򠏼𝿰🴌􋺀󁨆𱁂􂄱𒾡򮄘𹁐򐘗𑋀񎟑𐁀󟔣𮂰񠏸􅷠𡓤𧾱􀼇􈽞򀨚𧊠򏗫𷂱󡜄󱂲򒨑𫾑񱔔󠇎󀬡𱅞򂣽𐵎񯐏𺼠􏐢􏋁󀬈𓻿񡇻𪃀򑌃𥃐𑟻􎂎󀬁𐽐򝯹𬁎󽿯🃀񐄁𗂰𰜕󼂮񠯽􄺯󑨃𙸀񾧵􍄠򡀋𯅱🧨𜁎򡔁𔅯𰼊𢂏񀌌𒃀򟴏𚆟󿷩𖂠񰇜𨄎󑠇􂿟󡃵􋿏󏸃􋃠񐴗𞿯󞸚𐁟󟣦𓀰򟴉𗁰򏤂𠾰򿰀􈽠𿿲𝽑񰄅𢾿򟫼𑂟󰃾𑁰񿯽𓿯󐐁𓀀񰔔𜿠񁇷􍿀􀧶󳁎󯳻𠀐򐗢󾿟􀬃􅉀򐔃𙂀󑄇𠀟򡠟𴂿򍰍􀸮􁐦𖿀鱀𡿯򐋽𙃯󏄅􃂯󯀅𲈀𰟼𛂟򱷻𛋏󏫸𔿟󰻿𞅠񠌗󪊐𑫰𖁯󡋾𡹯󐴖𡽏󏛣􉷽􎣒󸴭򭓢𗽯󯷩𓷽񰈅󬶠𯗧󪾂𭗧𒇮񡋶𓅞򱃦𣹞𿐡󻹾񽐂󬻟󀓮􏳾񠏟􆿾񞯴𥹾󍻽󶂿󽧏􂿯𠛩􊃿󏻬𜹮𭿤󟽝򽼊𮇡􂔩𸹂򰴃𚾾𿣛􅺰󿌨𜀰򀈍󰽮🯶񁀾򓇰􊼟򱟴𷂲󒨂󷀱󀄱󡃰𮋨𐄑򁋐𝀠󟇨󾂒􀷹𥁯򬼑𗈿𰨂󹂯򁀐𫅲󒇰𗁯򑀰󴿏򯸍􎂰񏴍𒀯󰻾􆿀𑗻􇀿󍟤𦶀򑏽􃾏󎀅𔂎󯇿􎿏󿸊𕄠򞧱􎷠򏬑􉾿󀘇𗁠𯃩􂿯󠄇𙸯񍃹􌃀񡔁􉿠𞸁𖄞򐏭􇹀񠐎𒁰񎼉𲋱򞜎𬾿񯀅𒃡󟷽𫄱󢫹󽆠򂃥󼆢󢳽𪅀򏨉󸾒󾴙𝁞򀨖𞂞􁜙𿾀󐤤𱄠󡠚𚃿򯔚𮾿󲄏𞃠񡸀𳀐􎔂𡃂񿼯󺀟󡃺󸄿󎟭𤀠󰓫🀱𐛮𡁁󰷷𓃀𱌜𡹯򠘂𖹁󀤄󵂿򰃗𜅮󁳣𜇿󰈅󢽀񡤑󭺿𑨅𗄒𮤤𘂲򱓩𱄐񯘉􎽁񁐉􉿏次󪿿󑄅𚀑󒸍􇾑󐣩󺅑򑴣􋈁񡛩􅅞𱄘􇄏󰜚𑹮򽴖𚷎􁬦𪁱𝸃􂃞󮼦􃅠񐟷􍾀򁓪𗂠🸙𣀰򐋙𬿂𡰎􃅣𯻴􆃡񀼎𤺰𰓵􋽰񰜢𱆽򁰞𦁯𱄕􌄿󁋮𕿁🧹𝀱񿤓𤂞󐈀𐃰󏛜󳃱󠟿🄾󠐓󧸐񭓴𗁠򯓫􌸡𿬉􍃐񏳷𗾑𠸋𮽑񁐋𖂰🳻􍾰񠷸􏾀񠄁𔅞󏧻🼠򎃺􄃀􎰂🾮򐬏𢿐󠘔𠄏񯰆𕽁🴌􍾠󎿰󥺀򟐆𒂏󏠈𠁐𮷷𚂐񠀏󿂠򭯲𚴑񀌚𓾯󿨆󸼰󝔚􊽐򀀍𒁎🃻𓂑񰠉󸀎󐸍􌿠򀏰𓹁𯬑𛷠򰐬𿊒񟘩񁈿񌿦𘶡񭀡􍂭🃯󳴁񢘃􌌒񽼃𛂲𽜆𒾒񰔨𭿏𮬒𤈿򡛭􄴠񢄡􈁭󯯸󧀢𯘙𭷝󿈖󿄂򒄫󳹭󡯡𒇂򀼡𢇞񁈢𒇀򏬓𥽱󯫲𚂰񰤀𪿁𯻯🃀󑳽󹹾󎫶􌺡񰨃􂂿򐏪𘸯򀃡𨆎򿘈𝂀𝜔􂽯𡐁𠂢􏘓𪁲񁇨𱃡򠼏𤂱􁃽􅆿󠴓􀾀𑨂𐻑񾤎𢵡򯳬󬀐󰧴􌿯񯼂􍆀򀌑𔄡񐘊􅅟󭋱􍂏􀋾𕀟󱨃􋾍򏿺𒽿󠰅􍆟󰏧𘂯򯰍𑀏󏰢𙀱򠛾􍿰󏟾󹾐񟿸𢾯򿛼𐿟􀈐􎃁𠣚𙿮󏷶􍹿򯯻􇾞򿿳𒁿𐴀􃀠񿧹𓺍󀜨𙼎񱣰􂃲槪􏂀𯈓􅄯򏿲𣻠𿷰𒾏򁄁󾿯󟔂𒻟𰣶𓃏󮷽󲁠񠗾󻂒񿸁􈁯󰿽􄁐𞃳󷻀򀇬𜅿򡫭𬄑񐠄𭼠򏯮𩄟򁴔𪅞󭠁𞺿򑻛𖉁򰛶󰺠􁼞󡅽󁈓🻯󰿱𗁠񰈏𛄁񑃿𝷂󐫽𣆮𒘣𕷱🬃𑿰󰐯𕆮𠰆𙋂󁀐𛾏󯈄𕂝󐟽􉽏󯇺􄽑񏫳𒅐󰘇𖾿󠗡𑸾򠇥𕿀󐗧𘅮񾘂􋿀򞻿𑁏􎷜􎽠򀳮􁽑򎘕𓅿򏨉𖄟🰅𚿑񏗻𗂯󯜇􏺀񠋾􍼟񾐆󵃠􀔍󩂐񏯳𠿟𡟧𩂱񀃸􋁰񯼃󵼏󐔖󪻐󠸌𒀠󁘌􁿿􏃤𛼠𱈇𞿯󀟼󳾀𮐎𙺿򡠋󷀟򿐀𑁡𿼁􎆟𭷾􋁟𯿰􍂰𝷲󺹐񐿿𖇏𞘊󹁀񰫹􉽠񰣳􅄀򐌅􌀐򐻽𑽑񰠏𤷿󍻻🁰𰟻􎽿󮇺𓿏񠈌𕂰񯓿􅿰򰘚􍾟񠣾𑽟򰠃􊻑񠟿𓿿򿜊􌀯򏟾􏀯񰗻𪀿񯻼𙁰󁀋􌿾􏨂􉼠񀄑􍁯򾴇𓃟󯛦􃀠􀏾𗿞􀄌𝂭񠃯􊁐𿟛𠄠񟈄􄿿刖􎄮󰄃󪽀󿤅􀁠󿟥􍺀󞻮􉿯򿫵󿷾򀰇􍄏򏜎𢆀񟴃𜄿򞷰󤂏󽻵󵀰񟇹𙂡񟰈𘸠򀏻􎂡𞸂𓼰񎼑󹸯󱿺􈽱򏯳󠂑𑃘􈽐񎯸􄽰󮧰􄵏򑄏𚻀󀿹󯸯🜓󰂰𯟳𐁰󯋱􋺰񠏶𕀞󡈈𙽰󐀇𘃁𰀞􋵟򍔗𕄐􏸌𠅏󐜏􌄐󿈐𖂿񀋬􈄟񏫫󿅐򁔂𔆰򰴓󮻰񮤈􏾮򿻟𖄀򰐎􉀿󱨙􍄭􏿤𯂰􏘊𩿎󀐎𝁡𑄇𙄀󮧿𤂀򱴁󧀐𠃵󫇑񯬑􍄐񡌒𑀠򿄁􊁿򠟾𥁟󠻯󮽠򟨌󬃟񡃵𠿱򭳗󹿀󠰑𠅿񠗦􍽟񾬍𛁞󐟹𐁐󍳳􎽁𰴌𨿏󏀍􊿐󿻿􀀎󠋮󲼯󱓸𗿏򿇽𡄰񐰎􁿐򐷱𕽑񀓳𓃠񁐈𡾑򀃹𕀐𡳒𗻰񏠅􌀏򭈊𠿍󀈇􌾠򠷹𘼯񟬆􄅁񐓻𐁰𾯤􇴱򀌊􍾟󐏷󻁠󠘆􊽰𠠈󱄐󰀇𓂯򐨑𗿱𯛩􉵠󟛽𒅠󐰇𔁁񀃽𞁁𿴆􊁑𐟭𒂁􀜉􋀁𰇵𒂏񐔅𙂿􏻷𚽽󯘏󨂰򯼈𖿱񯷼𫾑󰸈𦀯򰘉􁺑𐬊𒿾󰌆𚺠񁀀􈁀𮐖􊃀𝼆𝂎򠧻𥾱𿷻􋼯򯯻􈃀񐣳𓽡񁔅󷸏󎿹􉁏򿴈󿾰𿯳􉄟󰫻𒾰򟠂􇺰🠂𑀀񠫹􉺠󏤛𔂐񐘉􊁐򟼅𓾐󰈂𗂯󀀈𒾏򐛿􅆠񠐊𘿿󐛸󟷜􀃙󺺟򀈈𝂭񰗪󡽰🀉𜻑􌼀𥵾򟈂󶼿򰯼󧅮󰿙󿿐󮻽󼶑𞓺󿂮񟇝󱁭𮴑󬾐𱛪􀽞􍤀􅷭񯐱󼇮󰈒􇾞񰋢󫹿󍳩󸸯򡌂𤽣𮨄􉂯򡓻𬿠񯋺𺂂򑷼𵻱񮈄󸶡򰏵󼂱𐀂𥃞򿫙𪃿񮠉󵂏򮰃󷃀򐠑𶃢󝸙𲇰򑗝𵂁􎃰𓆑󯫽𮆿񒗼𔁀򠘏􀶑𾇴􀼲񮿥􏅠𰻿𚂠𐀙𐆠񐻸􈃏򰴃󹿿񾿭􍁟򰿽􏀀򮜉􍁿󰐍󲁀񀟿􁃏𯬞􉽮󯣾𚂯􁜞𝀀𰨒􂁰𑃡󰿠򀟵𢻿󀄊𝾀􀄑𰻯򰫯𑿀􀟼􋹯󿰔􃀎􀗸𜁠𰓽𐾠򀔐𣿭􏷕􅅽񽷾𓁟򯻢𜁯󐃱𖺏󠷬􁇎􀌆󵾀򠇻􉁠󟷽𮂮󁐍𕹀򟴔𣸠􀌌􃃲󱀃𗃠𠌋𠈐򱰀󷿯򿬈󩺝򐨜􍁑򰴞𝆯𢏽𞈏󿻿􉃏􍬈􆂐􍠍𪿑𰸈􅿯󰿼𓂰󡔂𽀟񏜛𯻁񰷽𑁐𐄂􌾠󯷺􎄀򰬐􆹞򱸔𛈠𢻾𥁠񎻳􍀑񟷭𭁀򟳸𡈠󐷽􏾯󐀏🽟󿤇𒀿􏛵􊀁𿘢𕻏🨐􊾐򀓻𚺿򠀆􌀟򟼀𜾯󰄉𚂟񀋳𢁰🨐𐾟򐠐𥀰🬃𗾿򟘇􉽿􏛱𙽟󟻿􊾰𐄇𑂑񯧻󯁠𰔋𧽲󠌙𚾁񿀅𦃎󟫫񀇱󱷱􄻯󞄓󽴡򠟵󢆏򡓪🺮󿋔𢄏󯐐𕁐𐌈󿄮򮼌𙄲𞐠󦄠󰏜𵁱򎔕𑁑󁬍𪿏𢀎󴀰󑷿𞷀񎄊􆻲񿧐􋄡𡳷􉅀󟸒𒀏򀄃􊅿򀰒𕵎󡿟􎄿񠈉𒿰񟿺𝀯򿜉𐃀󀫸􋶑𐯢𙿐🴀𕿐􏠣𠺰񀈖􊇀񿰗󴂰󟨎𫅀󯨉𞁀񰔗𘀑򁟳𐾡𐈎􍵟񐯦𜾀𮷽𑿑񿐌𣃯󰃼𕾱񿰋𕾭🠅𞆮刃󠽠񟣭􊂟񰓴􏽱󏌂󬾿򟳶𕼎􏸆􃾍󁄊􍁟󀄇󳾞󿄋𝂐🧻􎅿󟻴􇶀򀓰𒃿򀻹􉻾󠧹𚼿򯈌󾀠𱃸􉿯󿷹𚁯󍜌𑅠񍗴􏿱𐇽󡾐󰧰􆃎񰇾􄻀𮼀􉴏󰔋􋿐𐏼𡇐񠧹𔂎񐇾􊷟𠨁𗺰𾰄𛆎񐔉𚅀񐀔􊺯󰇧𐅞􏗽􌽀񟤐􌁠𰃹􊄐򠤐𗀁񑇮􍶾򀋐𕼟󀃳􎷿󏨂􃿰򰇹𖽯򰧭𜁱񰇸𠁰🻺􌁑񀯫󾽟󿬇𘼰𞜈𒀏񯯨𚾀񎔇􉀯񠜅𲂭󿰄􉾯󰗣􋸝񾤂𐼟򬼁􊿯򯟶󻳾򝿹𝀁򡃳󥂟񯏸􋺎􏬅􅿑񾨏󲸐󐣹􎳰򍇙初󾳴󲺟󰳩󺵞󾸎󹽬􏯴𩿝񎋤󿼱𠈒𖀟󎇴󱾯𱳾􊽏𑄇󦽐򟫺𗽰󟟽𕁯񏼃𢺠򟀈􏅱񠋘􌂐𿧱𜅿𠯯𢼱𰓴𕾏񏷸󳿟󿠋𖁀𐐅󽺟🼀􆼂񯴄𒼯򟻫𑂰򯫵􈺯󀰎󶅀񏧶󳽮󀨕𘂠󾼑𝸱񡠗𘶲𐿴𪾁􁄰𤽐񠜑𩃾򜼂𠀍򿸟𘀮󡀒𜳰󽿺𛾠򠌖🃐򟔟󺁍񾳬𢀰񐬜󧃭򏨝𛀡𑜍􇂯񯠂𦾢񿯏􈸽򀤃𔾐􍴎𣂏񏔗􋽮󿫯𗽐󠰀􏼰򑳲𖿰񱔎􎃠򟜕𝶯򾇶􄀐򠘂󭹱񠗝􄀏򟯲𧾭򾇽􋹐򠰂𘾟񟯹𒂿򠓱􅾯򏸂􈂍󠔋𠀰𰀊𥄮򠄋𓼿񀈡􌇿􀯜􃂯񭸑􆉏𣇼𞇒𐨑􆼟󯜫𴈠𽴃󻸯𒤇󧇏󍻓𝃒򟳴󰻾󝈎𬄎򰀃𕂠󱃻𑾯󀬕𘊁񀗖𐂠𝌟𓄏񱘒𕇠򰀅𜼁􍃳𑄲𮻷󬃯񱄆󬊿򽃩𓂀򐈃𧃟򠰆𩾁񀌇𨄁񯈁𚿲𰄋𸀰󀷾𕁰򏳻􍆀𠈆𜀯򯷿𯂡𑄍𙀰񠠃􍂀𑼃𰺿󰘀􈿿󐃧𓆟򰨉􊾐𑈘􉽠񁐅𑇀򍈔𓃀񰓸𮼰񰈙𜈀𲌅󽾟򱜁🽠򀣵𵺟󮏦𪀐򰌞􅿀񭫧󯾾񰏯𚃏󿨁󾽁𠫨𨄁𾌔􊼑򯔞􌺢󠨀𗃠񡿤𝻰򯸡􉴡񯿯𣴝𿨀󰅿󱳽𯁁𰟭𐃏🯷􄾿򮔃􁾯񡋼𗁮󿣳𕷮򟻢𙀀𱃿􌾠𰯞𞻿𠨖􇿿򀄆𪀮񐏾𐿐򐛵􁺠񟳹􍽡񏫲􋁎􎸕𓈯󀇻𥾾󏟼􃾯򰗳􁶟򮛽𱿐񎷺􉄀򐗲𖀡򿿲𘅿򯧽𖾐򟠁𑅠򍛸󪹞󿣰𘿯󾨋󷿏񯋹􌁾񰏿󸂞򀿸𒅠񿳵􈽐🰄🹠󽰓𐂟񡌁􆾐򯸁𙾀򰫿𚃍󏏿𓆑񟼠󽅯􏏳🻟򡧵🽐􎼈𚀰򟴅𖃡🯴𠽀򿻺􀄰񠳞􋃀򰏳𗅿򾿿𪿀󟬋𖾠񟿘𛁢𠗿𞾯󏴈􏁀򿸒􍄐󏴅𑽀𑃵𗾠񯣻𓽯񮨁𘾿񰘀􂀀󯠀􏾏񯷲󿁎󏇡􅺾򁃫􏇾󯜆󶁮񯄀󾂀򭐀𫊏𞣴𔁭󟳜􅷡򏓴􁾐𲤆󻇏󿯪󿀯𮓪󿄐􍋻𘀯𽟽􋻏𞳸􄼞􏧬𳿟񍤎󱺞󿇠𕹎󮻰􌆯񿼈𐄯񟬊𑾏󠋺􏀿󠬂􄂀󏸋󴴏񝿵𒴟𐇰𐾐𿘆􃁞򯯸􅿠򀴍𐀏򰟑􆻾򏨋𘃏򑗠𕷡򏸀􆁯󡋴𕼏򠘈𑄿󟧵􈾿򰠌𗼾򿘉􄁁򀠆􋾰𿔍󿃟񿸈𙂟򯘋𘾾󰄑􏾁򯸘󮃁򎨂𘄿󏐘􊄡􀋪𠼯󠫹􇿠𯸂􉽰񰬆𕅑🰑𱾐򿧻􉻠񠏺🵰🫽󽃞􁤌𭽏򀼋𢃏𾟱𤂏𱃽􂹮򏫹𘃰𱇶𥾯򿴄𐿀󱈀𗽰􍨀𥃠񁌐􉃐󰐅󣻎󟻓𑃀񀴃􉂟񾇼𙄠󰌇􆂀򀬃􆅏􀠑􆽠򏤉𔀮󟗹𔁠󎿿􎻑񟯰𒃟󠓶𚶐󰄉􌄯􀔊𚄡򎬆𧅿𯿮􎿀򏿮𖀀𐏟𖹂𿣭􈃐󑃵􋽿򯬃󪻀􏏿􋃠𝀌𐿏𑀊𗽰𠼖𑄀󀈚𛿑𞰄𙿟󠰂􉄠񰫵𑾰񿃹􌂡񡈐󳁮񠰁󨂑􎰟𖾱󑀉𝂱🇽𨀁𠀅🄑𒃯𮾠򍜄󺶱𠜟󻃽򰳺𠀯𐳟𨇟򿔆󯁀𾟾𕀮􀤊🄱𱈙􂂒񐻧𢅠񁄆􎁏󡠜󲅯񁻱𐂀󒰊􊁏󁐋􊽱򀃦󺻯󎳰󹻾򯏫􀾲󟧳𘻐񿈂𙴐𮯯􍾱􏏣􁾠󐧹󶿀񁗬􌻐򀤠􊁽񮰘􅹏󟗸󼾑򀴀𝆟򿓦𒁎𐏪𑹀񯜁󰇐𮻤􌹾򞷯󵃍󯈙􇀎󟷻𛹰󠠋𛽡򱜋𞿁𠌎𧿐𐀐𢂠󠟡􇾯𞠊𡂞􁀀󷹰򮏰𚺑󠼀􌸡󀣶󴆟􎯵𤿰񐜌󭃡𯈒􍼁󁌈󻿿󀔒𜂠򑫽𕃯񮫹𴀀򿼘𰃟󾤍𚺰򀘇􌼱񰘃􇾟󱳴𕂡񐼐􆀿􎳷𙼯񡃷𚿯򞴂󴺐򽛖􌁯򠘇𙾯󾴄􅷐򐰄􌄎􀐍𐴁𭀤🾏󠧻𤸞󐸓𞁟󑔅􄆮󐏱􁀯򀇯𝇟󠯡𝾀񰸀𝼏󀏶􈂿󐓵􌼯򰀃𓸰񀜋𓴏򎿱󾽰𑇮𖺝󱗝󳿯񎇺𗄟񎰘𠼍񐀁𛁟񎴐𙀽񿨀􍿰򾸁𖂁񽇧􎂠򀇠𓅀󰠄𒽠򠫼󯿍񯤒󴀿𯰇𛂯󏸃𒃯󀠊𛿠񠛷𭼟󀐏𤀿󀳽󯁏󯯿􊿏񠀊􃅯򯳾𐁯򿫯􋾐𰜊􊀰񏧫𘀰򝟻󧀠𑐄𒾠񟣦𜀿򰠋🿯󠠔􋿰𡓣𘆠󿄒𗹠񡗶􄆀􁠐􍆀򰌗􍿐򁏿󼁐𑨂􄾿󾷿𞺿𡤢𔄀񝿻󿄭򿀚󼆁񀓳𒹐󰃳𚽾򎬐𣇰􀣾𬺟󲀃󼇡򿐆􀀐𰀍𢻁🴈🁐󠸍𚁡񯼤􏾏󀼂􃾿򟻺􂃟󠨃􋿏􏨅𑃰󱇾𕀽񯷧󳃭񟣶􎻿󏿻𐁟򠤁􃽟󠓷𗄮򟨌𔾰񀘈􆾯󐋱􇿑򱴂􊾿񰀖󶸯🸌𓼿󿠅􌽐𰋹􎽀񮄁󨂠񑈅􏾾𐴛𦇿񰄦𒾰񁛿􇂟􏸗􎾠󒋴󬀱𽣯𥅑􎴁󫽟󿴂󿄞񠸐𗻟񟤆𐵰󑈔􊄀񰄆𤽯򾧵𝂎񐨘􀀱􀸄𥼱񯰂𤁁𠀃𝈐񡔘𙃐򰌋𘁿𰗺𒼟󐀏𧀰򟛴𐀡𐣹𜅀󑰆􉿞򠰤􍂟󠧥𐴿󯠔𨽯𐄑􉹠𞤘􇿢𐜇𐀁𿜔𗈟򐯤􍄯򰈊𐂿􏇴𜽰󟜐𝽰󿜃𕼟񏈃𝂭򟧭􋂑򟯮􍂞󑰃𣀢񀣸𣀀񠄏􃂀񮿴󻀍􏀉󡂰򰓺𐁿򞟘𕆰𯐅𓾬􁟮𞀰𮴓𠽮󯸁󶀐񁜅𧅰󿘂𚁟򰛼􏄠󑋷𙽿􎬒󹶠񠇴𔂯􍘇􅶐󐰄𘾀񿬄𜂠󠔏􈅿􁈎􏁑𿣸􁆞񟓭𓶟򀳽􋻀񮸈􀺑򯷹󺾐𠌃𖆠󠰀􊿐򐛻􈼰𯯝𓂱򱓶󾁰򰻞󭁯󡄍𐀿󟯾𦿟󐇽􄂭񠫭􎂁򐋿􀿏򠬌𔃏󯳷𚀰񠄊𔁁򡧸𔆟𰏠󤾍󐬊􀂏􀗭𝃎򮜆𝾏󀀌𘂀򀧺󮀿򐰋􋿑񟠈󦀁􀬂𔿟󀓾𗼰𡄑𖁟𿷶𕹀󯜄􆁯󮤏󽂀񭜉𓂽󐟴🁰򰜃𛾐񁀉􋽐򯷹􊄏򐇼𬁟󡿽􂀐󰄆𳁟󏛲􍁿򰤆􅀠𿤁􍷟򰈍𗿠𑋹􎂀񠨈𜿠𯸃􃼮򐀆􎽟򟓼𒂏򟠉􍿿򏟟𛂏􀃔􏂀𯰊𡁱򀃴𡿐򏜇𓁯󰋻𬀿񿠅􂷿􀌒𦂰񯔒𓶯󎈌􅂀򁌊􎵱񐻙𒄐򐇷􊽯󰔎𔾮𯴓􁃏􀠅𓿱񎄃𒃡𠳵􉿯򀳧􈾰򿤅󼾏󯿳󾂐򡇙𩾲𿠇𣃏󱄂􌀏󿏬𹿑𰏱𞽁򯳵𙺐􀃱𐄍񱛰􊶏򿟤𡄏񏼒𕽠󿸍󷿿򠤉𳂂󯠗󰿐򡟩𧁑󎫽𕁱𠳴𤂞󠋫􅀐򿟶𑼁񀔊􉻲򐻷𨁯񰓹𗀰𠈍􏄠🤃𕅐񠐏𘁯󰬉􋄞򏻻𖹰𽔂􈃞𮤃󼀐𯐅􀿑𿳺𐂟񿨌𒺠𠯭𜵱񱛷󼄿򐷱󼾿򠄀􋷐򿇷𐽞󠌓𔽰򯈌𘂑󐳸󽵐🬇􅂟򰨊𕀐񏻱𔂱𐴄􂾱򮸉􌃑𿴃􆽍񿴐𔿎򾜈𒀀򠧺𖂱𰓽󬂿󯔇􈿏港􆁠򾠔𓿐𯯮𤻿񯨆𖁰򎯮𔀯򟔄􊻯𠷸𛂏򞴄𔿰𠜊􊼰󟗴􄃟򿘓𡂁𡐙𕃐􍛪𚼿򏐉𘾯󮼂󶁟󍣻𙽰𠘏􁄏򯔉🵰򐰔𑾎򰘄𝷠򀃾􌽐𿼃𦄞򞰃􉾰񱷶󶿏𐐀􀼾񐬑𑷟񀐃𛷠󟈂􎾀󟓸􋿠🤄𙃯򠔈𧁀􀴑𑈞𯻿􎿀񀓻􊺐𰇵󦀀󠃿𜼏󀋚𜁿󠇼􉾿󿻳􋀀񠰉􆂀򯸇𒿁񑷾􋁰𿔍𗁯󮓺𙿡񀗷𗀱󰓺𛾰򏨀􊁟򯬄𕁐𱈅𒿠󰯾𞅠񠜌𐾡򲀂􍻐󐔇𕀡𿇷𑆞򰯶𜂯򯣫𠽰󀌐𠁿󀣱𛂀󱄑󺅢𡗳𠀠𡟡𐂡񰤍𔅿񐄙𐾰𐯵𙂁񑘋𔾀󏟫􈾿򠿺􏁟󟨈􏽐𿨁􇁐񟬉𛶿󀘏𙹟򰠁􍽯򿤂􏾭󿰊􌾀󀰆𕻐񐜨􈁀񏯾􊁰𠜢𘆠򯛹􎂏񿨇󲂟򑄐𒻐񟨉􌽰𰄋𒁀󐷡􇀡򟣻􊷡󿷽𨹰󱫷􈾠􀜚𘾰򾜁𪽞􎈃𢹽򟘖𐂏򀷭􍴿󁬂𠺡򀬊𝼰򎘊󽅝󽳨񁁏󑔰􎊯򮔡𒾁񱄅󷀠񿃼𪼑򰏪󾼝󎼀𧿯􎷼𱂯𱄈𛀀󿬅𗁱𐈚𚾯󑿿𡾠􀿺􀆏򝤀󦹟񾈁𛿁񏬊󢀯𞄟𖁯󰸀𜁟𰰍𕾯󏣺𐿿󐔐𦷑񎈙𕂠񀀉􍽮򐬅𑂠򏈈􇾯󏷻𐄰󀬙𥶐񀠟𛁯󏻫󨸞󮛰􁽿񏧳𠾞񟯕󤹮򽸑􎂾񾜩𧶮󐈃󵿿񯳬󨆎򱓑󭾁𯃿󰹡񍏰󾁎𮻒󵃐󿓳𖺞􀫛􅷐𮜈𝸽񿈣󩅭𑳸󹽝򿇦𖴐󟫳􄷿󑈚𶁣𑐅𥇐򟫶􍾾􀿲🼃𮫶𯀞󿔙􇴂򢗻􌿟򂻬𞼮񁯢𓀞􍓵󶿱񮴐􊿿􏘰𦾱󡷴󡷮񁣏𦅿򐧨𠼿򁋿𞽿򯟲𔾓𡜱𠈐񯛸𷅢򑗕󿁠񿠖🂠𱀊􎀯󰘁􊂯󐛻󻃏󐧹𚂏󠠇𒾟򱫬󥆁򯧸𝀟񿜆󸄀򀃗𞻞񎸎𕼐񯼌𘻯򑔅𜂟󠐐󼀰񿔍􈿯򿷸􅼾󯫱􆿐󯣝𚿁󯨐􍵓𢔮𵁢񑜟󾿣𮼓𩺐󐄙𥿾񮈆󪂾򏔢𶈀񑇵𚀠􏫭𷼑򡐀􀀾񠄔􆃐󰌊𫇡񡜓󯋁𲈤𷾁󲬋󹼠􁐂𨅠򠨃􄀏򐘏𶋱򽼒𗁿򯸞𡼰𰯭𛿀󠠄𡾿󰴀𣀟򡐆𗁐𰬂𣵿񏷵𓿟𮣹𛅠𮏶􎿯򀀁􉁠򠫺𡵿򿴆𙂯򯛹􁷡𝨍𒀟򏔅􊀰񿸇𡃟󯫻􆿮򠠀𒾎򰓣𛾐񏯮􏿮򭼄𚃁󏇹𝃟򟨃􊿠󠣰𙄏󟤕𐽾񡃺􌁠񐔁𗈀󞐙𖿯򏻻𔀠򯳶􇀾񁋼𐿯򰼆𔁀򀄉𫿐񏼆𢿎󾠑􈼠񁌔𗁾򱟭󿀠󰿽𔻟򰜀􆁀󏻑󻸠񏘭􀽑􏼘𓂀󎬋􌾟񿬚󻁰򀫺𘽮򯘋𓿞󯬮𓿟󿋨􃀟󯫻𗾯򝷯񀊱񎿸𛾟򟳡𱾏𯷸󽺀𱄍𛃀񮴐𐅠񡫳𣃟򰴄󸶯󂃻󿄏𣪍𨿠񰈇𥂠񀿻𖄏񏬇𡀱󐓳􋴠񽓐🵟󠔂𒆿􁸌𜄟𐀇𘀏򯰄𔻰𰐔􌀰򟬃𜾏򎓦􄺱􎠂𓽯򑛚󲃀򿿺𒺿󰋾􋁠񐃾𛾏󀏠􇽭򟌆𕾱𱘓𖀰񒻿𒁡򠃾𞽀𠘓𬂍󏋷𨃮󾬖𠀿󠟜𡽑񭗳𜻠򠿿󾃡񏗾𯄯􁋷𜄢񠘣󦃑􀌆𕽁񁀌󭻑񟔓𑃐򀐄𜂟󁄈𩂿󭇿𳂏󮠔𦽁󯀅􀾮󿐃􆾏򍼋􀾏񾣮𑾍󑼈𤄐񯴖􍂀񏣶𛁟񎸛𛽯񞣰𖿐񱫷􏃿񮔁𐁿𿟰𙊯񽣤󮼏򏫶󸃀񭻦󷹏󲧳🼀񾼉􏾞󰃭𢺿𠷲􋿀𠈓𬉡󎴗𲃒񯄇𒄱􏔅𝄡񁏬󳁀󰴈󭈱򡛵𤄠񾌈󦼂󞄝𬾟񞏴𕄯𱻪􌽁󀴪𳆱𒗩𙋡򎰚𮅮𐜃􉁲񁫫𩺿򰧴𚂣刻󫅰񱗶𖅡𞟶𚽏򿼓􈄯󟸂􀂟󠨈𖿀򏬈𬿡𞀈󱁠񏬌􆂏󐇹􎄠񠯿𔀰򀌁󿿟򾨅𔾀񰏻􈿏򐃹􄅑񏤂􎿐󞛩􊾐𯟺󷀏󠏱􉂏󿓹𒄟󝋾􇃏󯣿󹂏񯠅􍂁񰯩𒅟󠈂􎁯򎘄𓇰󡧶􁆰𯳭𔀯󞳾𗵝򏼄􂾿󀷴􁃎󟸡􃃿򯸁􆼏򀜢𘾐񏸇􉾟򐤀󪀠򰨈𙻟򠴈𙄀🴈􉽝󿫺𝿍🠓􊀀");
static const Tensor<96,80> layer2(U"򂜻𛳣񂫃󦡙􈮱𺿱񌢺򰂾𼡊𳶲􍁳󺚯򅯠󁞎񍟠򦈽񤁣񫷱򊰛󯉤󜯑󖿏񍃄򾠽񃥵󛸊񌖳󓢸񷯙򪱫󍾙𱎽󪖡𫸂𥄓󳄂󸏋񭍀󎒰񘰽򻖦􃱽󋾻󗴋𚯋𒊄󍲍򱔾􎖑񃺂񰎫󪹶󠏁򃆽󍺐𞒼󕗳򋱋񌻋󢟣󠏜񚔻񎂼󳊾𓑏𫲐񹮣󑽋􊯀񍉘󍨙􁞼񈼏񃷆򁾣󧵝𤯢񵊪񍘹򨆽񟜽񃳿󸞓󤃥򟯒񲻓񍧏񱄾󕚦􋷕𸫛󓥃𦯓񄺴񍦓𹔽񵵄󋶤𴫃󢇠󄏟𝼪󍖞򆶼򰽚񣷽񴭃󐪟򨯗򞻈󌓴𡐾񧍨񳷀񅃛󾷪𾯝󎠟񍁋󗎽񘈸𓴀􂧛󔲅򐏖񧱿񍠾𠶾򞴗󣰎󇜓󚓎򑏈󶺅񌖱򸜼񙕙𓳾񜇃󕢘񨏇񅖀񌔆𘬼񉾸񃲹􏣳󞅫򀏊󕎌񌭦􂘼🴔򳰫򥟳󖿭򔏇򬲍񌚼󇄼󰁨𓳪򔬳󘙿𾏌񿲉񌟱𑤼򇢓𓲫󄡣󟀔񩏉󷽭񌋌󚤼󃏱󣳣𶤓󑛡񆏁򿹀񌳣󘜼􁝧񃲂𸢓󑴆򳏌񈑄񌟛󈼼􆥵񳰊񄒓󓠎򂏁򻾊񌐚񨬼𠦩󃱑򨆓󗰜򝏅𤅫񌉫𨔼򬾈򣱟񦦣󗈣񼏈򶂯񌻢󢈼񃞵𓰩򥅓󗗇𨏌􌵇񌾟󄐼񐨘󳱀򳯣󕏬񛏀򰆅񌜩󳀼􀑄񃰋񪜃󙀗񟏎񎽕񌯋񸘼񌡀򳲺񫞣󟤣򛏋𬆝񌅸𹘼󓞪򣲇𗐣󛪔򠏋򠜍񌔌񥸼𕿐𐃾𓂟򠋹􌾿󏸇􎀠񐓹𒀀񀌄𗁏򐄅􊀏򰓺𐀿󿫿𐁀񯼃𐂰𐌅􌾰񠌇𑀿򐘀𓀠𰋾􊿐񟻻𚿿󰃻𒿟󯟼􉽟󏗹􄀟󯏶􄽯󟃻􀼯񿯲𑿯񯟼􆾮󰏽𖿏􏿼􈾿򠏽𕀀񯿹􊁯񿇸􋽏򯛾􃁟򀣶𔿿􏨂𐀟񏧴􋽯򿋺󿽟񏧯􉀯󿣻𐾟󠓿􏀀🸂𖀟򀋷􇿏򟷰􅾟񿴁𘿿񿛻􃿠𠗽􍀰𿫸𕀀𰈂􋾯򰏻𐽯򿃰􉾟󰈂𑾯󯣻􎁿󀄃𒾠𰬃􈽯񿣽􉀟󟳽𒀀𯳷􋿟󟣷𑿟𠃼􇽿󏧻􅾰񟨀𑀯򰣿𒀐刄𐀿􏳸􋾀浩􍼏򿷺􎾿𿻵𑿀𠋽􇀮􏇲􆾟񞬀􎿟󠄂􊾐𰃸􈀟򿯿𐀟򏧺􍾰򐋾𓿿񰏼􊿞󿻶𐀀𐟾􁽟񏟾􊾐汧𑿟󐈇𒀏򟿽􈾰𰋼𐾿󠓾𒀐񠄆􌾰𯴁􉿰𰌀𓂏򠋻􏀿􀘀􊁟󐐁𐁠𐈉𔁐󏬆𗀯􏠀𕾀🷽􉀏򠃾𐂐񏣾􍀯󠀃􌼯򠈃􏁰𯯴𒿰🯾𕁏󟷼𑿀񰌃􎿯󯛼􎃀񏛺􄾏򟠆𗾏󟗵𒾠󐏹􌿿񀀂𚀯򯧹𐿯󀄀􌽏󟠅􍀰񿟿𑿯􏬉𑻟🯴􏀰񿷱􃾏򯻽􉀠񠌂􎿏󱈄𐿯󏨂􍃀𰃽􌀰🨈𕾯򿨂􋀠򐓱􆾏򯧽𕿏񿳷𓀐𰌂􎿿􏻻􌿯􏣹􍀠񀀊𓀰񏫿𐀐𐋼𐿠񟰆􌁟󯷺􏀰񠳼𐾿󯷼􋾐񿴃𑀀񯼊􏀿󀔀􊀠񰈆􎁠򀈃𙀏򟐁􌀀🬀􋼟󟣼􍿏󯻻􈿏󿻸𑾏񏫸𒀰񐟳􆽏󏧼𛀀𠀂刟􀸄􏿏󿬃𚽰򏣸􉾠񰗲𑿟򏯸𖂮񯸆􎀟􀋿󹿰񀌀􎀰񿸁𒀏󯸄𗾠🫼􊾐𐣻𑽟𯓴𓁞󏷿􍾿󀐇𓀞󯋴􆿟󾜀𕀰𑐂𓂑򿨀􎂀񰀏𯿏󯬉𐿰򁏶􅿐񿫻𓆿󿧻𠂀򐌛􉾯􁀅𖃂𠜅𔅐򀨈𩽯𯓿􌀏򁇹𓀡򐨂𕆐𐐂𘀯򐔌𒀿󠈅𕃿󠃻𓀯󠠃􉾿󏷿𑁠򯫺𖿿򿤅𛿯򟤁􌿐𐀃􏾰񐌃𓿟󿻺𒀯􀌂𖾐䬳􉀠򀐃􇿯񿣾𘿟򠀀𐿐񯧺𕂀񐔍𘃀􀐂𓀀󠷽𖿠🯿𔀀𐀁􎿠򰠄𓁀򀘄𔂀򐜄𔁐񀐌𜃠򐌈􎀐􀤇𙿀𠈂𖀰񀀆𖀰򐴉􏂠񀐀𑅰󀏿𐾠񯻽𘀀𿤁􋾠𰔃𔿯󿷼𑁐𿻸􆾯􀔃𛿯򰓼􎿠򐌄𔀐񟼀𑁰񀈂􏀏򠔈𗽿󏯾􌁠򟷷􊿏󏴅􊁐񯼃𓾠񠠄􍿯󠌀𒀠񏸄𔾟󀐊𖾠🣸􏿠𰃱􈿿󿴅𗿯򿘃􈾯󿻽𑾟󰇻𐂐𐜂􌀠񠄁𐼯󯻷𓁀񀓹𐿠𐐁𑿠𐏽􏁏󿷻𓾿󐃻𚀐񯬂𗂏􀴉𖁠񏰊𑁀򰏻𒿿󿴅𓿟򯧼𕀠񰔂􉽰🳾𛾠𿰂􌿐𰔉􎀟񏤃𑂏󠄂𖁀򠈉𙀀񐀁𕁱𐰇􍾯󠀂𐀏󿧿􉿯󰏽􌀏󠃼􋀐򟼂𖿏󰏿􎿟򐄄𒿀񰧿􎿠񟻺𐾠񟣹􈀏󠏻􋀯񏷺􌀟􀗺􇀐񐔅􎀟򏯺􏀟󠏻􉀯򟬅𘀀񐈀􏿐񀔊𘀿󟻼􎁟󠈁􉀀𿴄􊀟򀓷􇾰򐜆􌿿򐃹𒃠񟤂􎀀𰌊􏀏񟷶􎁀𯰁􊿏񿸂𕿟򯳻􍾰񰤃󵺎򯜃􎹿󾟪󰽰񠗯𕴍𜿗𐽿𠃞󴻏𯳹􄀟󯻽𞀯󿘂𒁠񀰅􋾐񞧭󺾀𰇲𓷍򞃪􌾯񀇣󹺟򯻶󯾍󾃞󻽿񾓹𔁯􀌂𙀐񀋾􋁏󰔀􊿯򿯼􎀯􀋸􅿟򰈇𖾯􀏼􎀀񿻻𒽯򐌂𙽏󿯼􎀰򀘀𒾟󏠆𕁏򯴀𔀐򐔊𒁯򯧽􍿠񐟹􍾯󀃽𕿐򏼃􌿟󠈀𘿰𿸇𒁐񀓯􎿟󏴃􆁠񏸁𑀰񀇿􋿏􏰄􎃏󿻹􎀠𐟸𙻐🧷𐁟󠈂􍾟򿧿𑿰񀋽𔿏󿬅𓿟􀓺􍂿򯼅𓾯򠐀𒿏򰋾𓀀񯸆𔀀񟧽􌿀񀏽􍾯󯤄𒀠񿫻􌀿󿻿􋀿󐌀􌁿񠐆􏿯󐄆𖀀񟧼􋿀񀈀𐾟󯜅𕁰񾗷􎂝򰜈𗺿򰄇󮃐󐯢􈀀񍬓𗃬􏛷𓶟򏻽󟽯󐋞𓀐񍏹􈿭򰠃𔸯򀀊󰀀𿻜􈀏󍴆𕁍򿟾𓸀𰀃󹽰𠣝𔀀񐓾𑾏򠐂􊿯򠛺􈿟򿳿􎀠񰗸􇀠񐏽𓿯򠘃𓿐񟳾𖿐𰋺𔾿􏬅𒁀𐌅𓀏󏸁𐀐𰈅􎿐񿬆􎾿󀏾􏾿󐏹𒾏󠏽𑾯򠋽𓿀𰔅􎁐񀏼𒿀򀌈􍀐򏨃􏁐򟿼􏿐񀇽􏽯󟰄􋿟󠗽􉿏󿻷𕁯󯧺􋀿󀏺􍿏􀌂𜾰𯯾𔿯󯔅􎿐🫽𐃿󰈅𘿿󰐉𗿐𠇽􌿐򀌁𘿯󏛺𖿿񏧼􇀐𐨄􊼯񟯻𐂐𿻹􍾐𿴑􉻎󟛲􉾰𰀇􊀟񿸃𜿯󏯻􊀏󠘇𓾐񏨀𑀏򯼄𐿰𿴃𗁀𯫿𐀿󀈅𐾰🸅𓀿򐔂􍁟󐐅𓿟󏼂􎿿󠛿𐿟󰏽𐿀流􋿠𰗻􇿐🼆􎿐𰃿􋁐񏷼𳋒񢔕􏉾񂸩񁉡🈟󪈒𢠣𩿱򿤔🁀󠷹𚾢󢌛𬄀񁋸𵊲񡨒𐅯򂤧𶇱񀀍󺋂󒌢𢀀񟬯𽉲򱤄𯼒񲐧𭅐𑷭􉿟󎻽􎅠𰃷􇼏򐃽􊽏򟷧􏾰򟳵􇿾󿫼𖀀񟣾󾀐񀫿𑀀😁􋂿󟣾􌽿󏨂刟𿷤𐿐𿷹􈿮򠄀𝾯􏳻􁽿󀃼𒀰𐓽𑽰𐃹􈀠񏬃𚽿򿛶􍽿󏻨􈿏򯛷􍁟򟟿􋀠🸅􉼟򯧾􉾟󰃺􆿿󯿴𓺟򯓳􎾟򟻳􉾯򟳻􉀯󰇹𕀿󀜅𔁀񰌄􏀟򠋽𐀠񰏻􃼯🫾􍀟򿷢󹼟򿷿􆿯񟃽𐀰񀓾􀽎􀃿𐿠𐘇𗀰𰐂􆾮􏴃􊿟􏰇𐿰򿴆􎿠񐐅𑁐񏓹􏿏򿀉􌃀񿓷􄼐񯼅𖽏񯛬𗁀񰔛𫂰𰸆𥀑񠰆􎁿󀿽𣄐򿼅􎅯􀌆𑾀򟸎𓂰񀓶𕀱🼀𑾾󰏷𣿿񿟳􃁯򠄀􌿐🯼𖽯󏧻􅽰𰏴􏼿򏷻𐁮򰄃􅿟񰐅󿀯򯣹􊀀🳺􎿰𯰃𕀟󿣷􌿠񠟹𕽿󿛴𓁟󀄄𒁟󀏿􋿿򿳸􋿿󿏿𕁀񟿺􏾰񀃹𑿯󏷸􏿯󐈀􍀯񰐈􎿀𯷼𖿐򀃾𑀿􀧿𒾏󐈃􏂰񟯽𒁏󠃽􌿀𩐊􏁏򰐂𐀟󏠂􋁰𰓿𓁯󟤀𭆱񡴂􍅰򎿫󽼿񞇷􅻮󾳹􇼟񐀆𙀡񞻰𓿠򠌁𝀿󐸊🄐􁔁􌃠򠸈𕃰𿴎𔶍񾃳􊿏򠌀􍿠􏻺𘁟󰇼𓶝򿛷􅾏򲈃𓽓𯫹􈇟􏨃񁽟򏘟𒀐񣇪􄽲󀘅𘌟򐇼𿀰񯌮􆾿󂸅𕽃𯟸􆆠񟷹񁿠𿤢𕿐󃇰􈽢񰌆􅌟󿳾𩀟򰠮􎾟򯨈𔄱𯻻􈾐􀤒𖼎򞯦􍂰񰟨󵼾򯬍𦀮򎟮󹾠񰠋󸹮򾳹𛃐􏷻􌾠􀌔𞴍𭫞􉂠񐜇􎿟󱄄𬄟򏗶􆄰󁄊􌀰񐄄𕂯􀀀𑁀񟷻𑾰𯫺𕿐𠔆𐀀񐐃𔾯􀈃𒀿󿧼𐁐񀀃𔁠🴀􊿀𯻿􉽐򀈄􊿰񠀆􈿠񯣾􆁀񠃿􋿯󏻼𛂡󀼏𠉐򯼃𣂡񰸜𝄀􁤘𦁒󿬭񀋢󑔅񀽢􂰮𼆐򓇾𩇂񱰔𜌏򯴁𝁱񐜞􎋂󓄯𣁓𣻑𛆱󱔒𷿰𠌐𕆰򲛺􎀀𰌃􋿏󟰂􋾯󟳻􇾀񏣸𔀟򰃰􃾏󰔃􅿠🿹􋾠𐄃􋽿򏿺𑿀𰇾𐀿󿯼􊀯󀋹􋀏򀀀𖿏򐛿𐀀🳻𑿟󀋻𹋲􂬀𚁯򒸨𻉀𐓱􄉒񒌭𓀮󿴑🀑񀜁󫀐𯿼􏾿􏀂𡃠󐬃𑾠񣀪𷉠𐋽􈆑񀰓􏀞🸮𿈲򰔃𜾳𢨱𼿠򏳶􉽿󯧽􍂀񿛻􆾐𐃻𒿟񯣶𓀟􀋮􀽏󏴂􇿐𩐊𐿯󿫿􈿯󟰂𓀀񏗽􏀠🻻􍿏􏗽𕁀𰃱􉾏󐐃􍂏򿣼􏿠𰀁􌽿󯛾𓿐񐓾􍀀򏳻𗀿򰃾𘀿񯻮􍀟򐋾􋀯򏿽􋁐刅􋀟򐀆𐿿􏫽􈾿刘𚽏󏋴𒀟񰃶􊾰𐃿𔿿񟗹􊁯󯌈𒿯󯬃􌿟󀀄𒁰󐔂𕁐񀀀𔾟򟷿𙀯󠓻􋿠𰌀𓁟񰏻𓿰񠀅􈂏񯣷􉾰𿟾􁁯󐃽𐾏򏸃𔿰𰛱𐻯󀃻𐄀𰛾𞃐󐘃𥇿󠸊𝁠񱜜􇄡𱐎𔄱񯨝𪅠򐘔𰾠򠨄𒁡𡫻𙂐񐀂𥇏󰠂𘿰𡌟􌄡򑋹𑄁🴓𡃀񐜙𽿐󰼋𗀰󁿶𝃀󐠆𐅏󿸁􎾟󮳨󼀯󯻸𜁼􏷭󵽞󐄁􎀿󿷼􏁐񠄂𔀀🴃𑀀𐌈𓀐𠀋𐾿󏫳𛁽🼊𖀿󠛹𕾟𯟶􇴟𝋵𕾟󠀁􎿀񀔄􌾿󐄂􊀀𰃹𕿐𠄄𑁏󟼂􈀿󏬂𕾠𠈁𑿿􀐄𑀏򿧹刟􏴃𔁯򿣾𒿟򰈂􋀏򯳼􇁏򰏽􍀟刘𐾏􏳽𑽿񏷽􍾟󐣵􆽿󯯹􉁯󿸀􅿯򰌈𨿰񏬀􋀠񠃾􎿐𰋾𗃏󠐀􎿯󠐅𔁐𰏺𐀰􀇿𐾠񏛿􊽯󿴁􏿠򀋼𒾏򟧸􍁀🯻􋿯󟰉𐀰𠋿􊀐򰋹𓿟񟨂𝿿򟠀􊿏󯻽𒿰𰀁𐀰🳾􍾏󰃽􍻿𿋫􋿠𿯶􇀟󏛻𒀐𐇻􉽿󀃾􏀰񠄁𕂿󠋼􍀯󰏻𑁏󟯾􎿠򀋹𒾯򯴃􎁀𠌃􏀠񠔀􋀯󏼃𓾠𐋿𑀀񟰋𔁠򟸃𕀯󠃻𔁠񯤃𝀏󯷾􌀐🜀􊿏􏜁𓂏󯫹􎿏򐛽𑀠𠈀𑀠񯿺􁽯𰀂𔿿􏻼􊀯󰈀􉿏񿟼𐀏󰃹𐾐🸅􏼏󟏸􉿐񿿵􆾏񟸂𔁿򟧻􏀠𐃾􋾿󀛺𒿐򐐆􏁿󠟼􏀰𐌊􋾰󯻺􉿠򐈅𒀿󯯸􎿿󿜁􃽟񏼀􎽐𿷾􏁟󏿷𖿯󏠅􍀐񠄅􆾰򐔍􉂠𐀄𙁁𠴊􊿰񀌂𝁰󐇾𓀯󠬅𜿠񐈆𐁟󐇺𐀀񿳿􆀯򟓸􍽰񟷿􎾏󟻻𙿰𿣺𒿿󠨁𓾰🌆􊀟򟸅􎀀񿸍𔀐𯳻􍾀񯯽􇽿򀌂􍾁🇷􂁯􀇸𛿰𯸂􌿠𐇵􃿰󠀅𔁿񿴀𜁟󿬀𐿟񰗾𕿐񏓳􊂰𰏳𝀀񀄊􌀠𠟯􀿀󯻽􍂠𠋻𚾏󯴎􊀿󟴂𕂯򯛷􌿐🴉􉽿󏧺􎀰򰏣󷼟򀜁𔀠򀘁􏁏󰨁􋿯򯼂􎿟󀔅𑿰񿸀􊽯󟯾𕀰󐏹􆾟򰜀􉾐𰈀𒂐񠿾󷹎񟋨󷹏󾯬󼽮𮣭􏼯򿔄󷼏􀟙󫹟򞳱󿂽𽛞󿺞󎷾󟴍𾯫󹻿󾓩󳽾񎷫𕸞񾣿󷻠񀣟󲺯񎃭􃁏𯋱􍹯􏠉􌾿󰏼𗾟󯫾􌀏󯷼􌾿󏴂𐀏𿷯𐿏򠃼𐿏󐀁􍿟󠃽􌿯󠄂𑂯􏤃􋿐𰓽􎽠񏓹􏀏񯸄􏾠񿼅𘿏򏻸𑿿򿘁􏿐𿴄𚿀򏯺􊀀񠫳𘽯󯛿􎀿򿻲𐽟򰛾􇿯󟴃􎀠񠜄𐽿񯠅𓿏󰏿􊿀𠣾𐺮􏇲𓿿𿻹􋿟񰀆𓀯󏬁􎁰򟠇􉿏򰗻􈽟񱄏𠅏󰨌𑇁򑘞􌿒񰌛𧄱󰌐𧁯󏫽𛾯󏃻􋾯󀣶􊀏󠰈𗂯񿤆􌀐񀜗􅿑񐌆𑀠񿟺𔾲𡠙𨃑󢘌􍀀񰐅𕂯󐓼𔾿󰔃𒿟򠃽􌀰𰋼𐾠𐓾􇾠𿴂􏿯󯯼􍿰𠋻𓽿󠀃𑾰𰌇𕀰𯼁𓀯򰓾􍿐𿣼􉿟󏫾􍁟󰧾􋾯򿜀𙿿򟋽􍼠񠜅􋿯񟣰􎂯󰋮􃾎󏸆􍀯󟰆􎁀򐏿𕁐񿨆𕀿󿬀􋽰𰔅􎀐񏿷𕁯󟷸􋾎󠀃𐽿򟷺􊁠񰃽𒀏󠋿𐂯󰓾𒁀񐄂𒀠񀐅􍿯򿼇𒾠񏴅􅿠񰏾𕀠𰘀􊀠񀌂𓿀񯬀𓀰񿻾𓽰򏟺𑀿򰈇𑾯򯣽􉿯󿼂􎿏󠔃􉿐񏳺𙁐񐐃􏾿򰋻𔾀𠈂𐀏􏤈􍿯򯬅􏀰𯗿􈿠򏸄􌾿򿴂𙂟󿻿􎀟򰜈􏾯􀇼􌁏󀔃􇿏󀈉𒿰🰂􌀀󠄂􋾿󟴅𗁀𐃸􋾏􀈈𒿐𿳸𕁟򠋰𐾯񐄀𒀠񯛽􋀰𰛽􊾠񏻽𖀿󿧼􍾰򐠆􊁏񿿹𔁐𿻵􇾯񀔉𔾿󠀀􏾐񟷾􉿏򰏻􍁿򯣾􍿠񟤂􌾿򯰃􊿏󰃹𒿟򟰂􈿯򰇾𒿐𐟼􏾠𐋿𑾠񐇽𕁀🬄􊾀񏣾􍀀𐃶􊾟󏻻𒿯󯻾𑾯󯴀񁋲󣄏𗆟𣄱𾌑𐠤󾈲𡼬𕁀𿜃􎾠󠀃󹾐𠴄𞀐񿣻𝅐򱔃𔂰񓄱񁋠󠘨􄇂𑈡𗀮􏤱񀋃𠸌𙿢󲸰𺄀󂷪􄺾󟠇􌻟󎣩󸻐򟯪􌸮񞃩𘀮󏳪󱺟𰛽􂿠𯸀𔁿󯋾􉾯򿬅􎻀𯃯􀿀򀃳􊺎򏇿𘀯񰃯󵻯񐗽󹾾򮷦󿁿򾟶􎿟󿧾􊀯򿳽􌼟󏰂􅽯󰇫􎀠򏧳􄾞򏣿􊾟󯷹󼿏򯳸􌾯򿃾𑀏򏷽􍽯򯻹􃀏𿗣𑀐𿗻􊿞򯣺𙾯󠌃􃿯򀯵􉾟򯬃𔂰򟧻𑾿󠴁𒾯󿧼􉀰񀐇􋁠򏸂􊀠񰋹􍁀򠘆􉾏󀄀𙁀񀓻􌿰񀜁􍾏񐐁􍁐򏻾􏾏󟬋𐀿󀀀􍀰𰄁𒁏󿬃􎾏򀌅􍁟􏼁􈿐񏳿𐿀񐇾􋁀𠄀𒁟󰏺𖿯󐀀𐀠切𐽠𐄀􌿿󰋽𕾏񠈂􍀿󠓽𗿀𰋽𖁟󠏼􏀰񏠁𐀀𐔈𗀿󐌀􋿰𰛹􊁀񀔄􌿐񠓹𑀟󐗻𓁏򿰃􋁐𰛿􋾏󟬅𐽰񰏾􎀐𯻹􍾏󯠄𒀠񰈅𐀐🼀𐾯󟯻𔾯󿳾􈽰𿷰􍅯򿗷𐿮󿼜􈀏􏳻􆀁󿴈􏂐񏠂𨾠񀌁􋽏󑟺􊿐񏻴􏅿󯷶􏿏񐀍􌽯􏷼􌀁򯻯􄾿񏐃𩀟󯤀􍺿󡿺𓾟󐃾𗃯󟷻􏿠𐠃𔾰񟸁𐀠񟼂􆀰񏧽􍿿󐌁𐿀񠟾􉾏󐋽𖃯󟣽􊀀𐔁𓁠𐌇􊀟􏻷𐾰𠌄𑿰񏳾𐿀𱃼􈾯򯻽𓾟󯿻􍀿򰛽𓾀𠋽𐿰񀇹𓀿󿬂𓿏󏿺􈀐𿿼􍾿􏰀𖀀🳺􎾯򰛾𓿯󿸀𐿰🫹􊿿􀏾𙀿򟧹􋁀񯨂𐿐𠄃􍀏󿘀􏾏󠈊􏀀🫾𐀰񏴃􏾿􀈃𖿰𿛺􇿿󟴃􇁏󏼀𒀏󟰂􌿠𯼉𖼯󏛮􊀐򯳾􆽟󏯿𐾠𯳼􉾰𠓼􍾯򰏾𑾯󟼁𕀏󏨀􊀠🿼􉀏򟼂􈿟󏳻􋁏񏗿􊾠񏤃􅾯󟰀􏽯􀋿􏿰𠏼𔼯􏸈𕀿񟬂𐁀񏬇𐂏򿧽𑽠񟛽𕁀򠔀𗂀񐔁𒿰񀠔𔀰𰇼􍀡𠛴􋿯򿣼􆿐񿴅𔿰𐌀􍿟󠌀𑀯󰠀𒁰𠓾𒂿󯸀􏀐𠈃𑂐󰌊𜂀𰈅𔿐𱤂𒀟򯸄𑁠񐀂􋁐񠌃𘽿󯰅𒿐񐋰􆼠񟬂􈿐񠗺􎁠򀔂􋽰🼀􏁏󯿺𓿯󐐂𕻏🐅𓀀򐗳􌿠񀌀𙁟󿿹􏿠񰳽𘁀񟤈𐂮󰨆𜾐𯼊􉂐򰧹𘾀𯀀𑿮󟳯􋺰򐘉􌀿󁋵𘃀񿰅􏅎󰌇𕿰񠈈󹹿񟷧􎾯񯄋𘁿񠠀𦻏򯸀􇀿򀏰􋀀𐗿𗽀𰇿𐀠񏿼􋀟󠀈𓁿󏻵􋾰󀐂􍿯󯯽𛁐𰘂𒀀𰓿𔾏󐀁􊿯󐔄􏽟󠐎𐀿򯻶􊿿􏴈𑾯񟷻𐿐񯰀􍾿󟨁𕁟󀌂􍾠񏸆𓀯󯼄􎀀𯸀𐀐𠗾􎀀򐔅􋿠񀋽𑁟󐌁𑿏󀏼􏁀񠈇𒂏񿷺𕀀󀏶􏀟󐀀𒾿󀏺􏾠񰌂􊿯󐯿􌼐򿓸􆂀𰏭𚽏򟜐𑀯𐯴𔾑򠘉􀃐񏠀🾰񯠌􊾯󐯻𓻐򿓿􍂏󯻪𝀠񀨟𒁠𠯻􊽱񯴀󽀿􏼂𞀰񏀌𖿏􀋽𗀟󏧻􉁿󐋳𓾀🸇𐁿񟷹󽼠𰌂􄀏󀏾𘁠𠃿𑀀񐘀𗂀𰓽𓁯󀋹􏾯򏘏𔿯󠔅􉁐󀋾􈿟󿿸𑀯󾻻󽻎󎳏󟀿󏋸􆼜􍇽􅀿􀌄󟳿򟏞󻽎󬿏󾼝󍻧󳳼􏣸󭵭򮟏󣽯򞓪󽻌􌿲􅷝򮗮󟳿𯏤󹹮񼿐􏾿񿣹􉴍🳹􋁠𿨁𑾏򏴂𕾐񀃿􇀐񏻿𒀯򯳯􍾏󰗽􈿯񟷻􏿟󯣻􅀟󟨁􌀿󟰂􋀀𰃸𔾯󟧽𒿀𿷵􈿰🼅􆿏򯯽􉂏򿐁󲹿𝿨􋹾󮯩􀻞𯿨􊾯򟻲󺾟񿋫󻾎󾰁􁼽󾓱󬻯󮻰󽹿򞗬􆸯𞧫􄹾񿷻󴿟󠋰􀾿񾻛󫻭󎃮󤹏񿟻􈷟󞋳𐀟򏫻𔾠񯳽􋿐𰬄𕿯󯷲􉿀𰏵􅿮󯛹􅿿򟧸􇿠𿼆􏾐𯴁𑀠򐋽𐾯򠌀𔻎򯇭􊾯󀗿􏾿󟴉𗁟󠀁􉿐񯸋􎿟󯯺𓀏󐌄􏀏󰏷𔿯󐐄􋿰𰔇𓿿򠔂􈀀񯯽􏾿󟴁𓽰񏤀􏁠񠗽𕀠񐗺𘀏񯧼􋀀񟫽𖿟󰐅𜿠𐐂􏁰🷽􊿏󰇹􎿏􏯻􍀏򐌃𘾿󯻽􈀀򰃼􆿟򠐁􏀏󠔀𑁀񟰁𓀿󏬂𑁐𠏹􎿯󠌃􋾯򯗸𑿰񠇷􈿟򰀄􍁟󿬂􏿠𰿿􎿀񀀄𕂿򀀀𒾯򯻿𐀏󰀆􎀐񿨈𒀟􀘅􉀠񐜃𒀿󐠁𔁐񠀄𓂏󯬁𔀟򯻾􎂀񠌃𔀯󐌇􏾟󐛽􍾿򿴀𔀠𿷻𒿟􏸂𐀠񀋼􊿐𠐀􎾐𐇽𔿐򐏼􉾰𰐀𜁟񟫽􏾰𰏾􊀟󯳽􎁀񯟹𒾿󰐃𗿟򿛹𓿐򐗵􎀟򐀄𗿰𐏺𑾠񟰄􈽿򿏻𙻿򮛫󼹟򟫥󺼿𯓥􎁮򿏼􇾎񯸉􄽰𿸁󽿐񀋼𘀀🗺𒂏򯧺􋾟񰫳𒾯񰃡􏁟򯃻􋿏򏘂􆾿󏳾󿼏񽻩𐿀𠈄􌃀𐔀􎿟󏳾􋾰𰈆􋀐񐋾􎁏򟤂􆀰򀔃􌀠𯸂𑾰񐗹𕂰𰔃𑾰񀈀𗁐񿿸𕀟򯿽𖿟󯸃𜿯󏼂􏀠𐴁􁽯𿄂􌾰𾳭􁽏󯣺𒺞򾳩𐿟񀀀􆾿񏻶􇿀𠜄􉀀𐃾𒀏󿤁􍼿󾻲􆻀񏻶􎽮󿟤𒀟󐃧􀻿𰋺􊀎򞳭􂾿򎷺􄼯񟫸􋋯🯽􌀏򏄰􀁐񀀊􋽁󞸐𙀰􏟰𿼽󮃧󹾿򑻴􃻟🣼􌊟񎿲󼽿񿐱󸄠󰜕􍽑񮯯󾼿󟟸񁻾󟏰􍼟𓇯𒀐󐀍􎁟𰀁𒿑𠈄􊿠񰫾𜁰󟌮𻈱󱨊𺽲󲸨𰅐񱋰𵈒񁠐𒆎򀨅𛀱񀄌􂈂񁸔𤂒򿌕𜅀󁇺𜺰🴂􌆰񠬃");
inline void infer(const float*x,float*y){
alignas(32)float q0[128];
layer0.run<false>(x,q0);
alignas(32)float q1[96];
layer1.run<true>(q0,q1);
layer2.run<true>(q1,y);
}
}
static constexpr int alternatives[10]={2,10,3,4,5,20,12,15,18,23};
static constexpr double params[10]={2,1,1,0,0.01,0.01,0,100,10,12};
inline int choose(const float*x,int fallback,int last,int age){
float v[80];returns::infer(x,v);
int pick=0;double high=-1e9;
for(int j=0;j<10;j++){
auto p=[&](int k){return 1./(1.+std::exp(-clip(double(v[j*8+k]),-19.,19.)));};
double score=p(0)+.22*p(1)+.10*p(2);
double terrain=.14*p(4)+.06*p(5)+.04*p(6);
score+=params[1]*terrain+params[2]*(.09*p(3)+.03*p(7));
int k=alternatives[j];
if(k==last&&age>3)score+=params[4];
if(k==fallback)score+=params[5];
if(score>high){pick=k;high=score;}
}
return pick;
}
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
namespace regain {
static const Tensor<80,36> layer0(U"𼍩𫵂𛉳󮭝򣯐񍗀󌺎𨬼򄢅􋷨񕊻󡝷𗯜񙞄󍊚򾼻򤀌񻱬񈤋󢈫𩏎񥷩󌑛򇖽񓤖񛲌򀠳󟍉𾯝󜟴񌋀𭐻򸯊𫵋󠡻󣴜𰯚񓲯󍉛񾘼󎢌𛶍󵁃󨹛􋯒𻰷󍠠񔜽򻊶󻵷𭱛󝈱񚯑񪉩󍣜񸒼𔿘񛻡򛔣򶋇򐎶𥒐񊘌𔈺𜶈񓬙򃡣󌫉񉎯󹅅񊛗󴌺𼢆񳬳񴋃򰙸𼎷󐽗񊬟𲤻🟆񃬳񧎓򵉳𿎲񺤉񋈊򃐺󸤳𓨆񝊣򶌋񄎴񮈹񊗕򄄺򮨣󓩩򿜳󀣽𼎡🽎񋙻𚼻𙼥𣯓򜢣󏈸񖎲񻠨񋇪򃌺񣻢򣨤񶸓󍜭񞱀򾿢􋞤򚗲󹅠𔵄𲎠󴩀񌽲򐌫𭾱򓼋𒃳𐃵𙉓𯫧񮎴󡃷􏑢񡃮𼊏󵁀󸿞󾟩􁻰𰨊𡄽󅨁𰴦𴐑𜸂𿠛󗟺󙿌𡅍󜘑󡳃󾠪󨲎𰏵􊷀𠎢󜅢񄈚􆁠𛰐𡐽𝡀𣿟񜌆󚃟💟𨽫󭷰𛄟񲆁󄺡򝳦󽼿񝈊򑻋𰃬󉺾􎗣𘿘𠟰𥿞򋚹􏸝򎪬񘯼𨻥󄠝򠻒󺢠񸼃􈻌򈟠𤃌񺣺󎺨󟓅󥀞񽄈󞹋񿜦𴥾񿲠񗵁󋛿򪄽񀹾񉺲󾛼񃅪񩪾𴸲񍳙󩀽񰲁𺽻򯫪􎫜𪸀􁼚񰔃򑄮󑓈򠾁󎋖𝪡𰗷𑾏򭷮󶃏󾝐􋴍񦯫𾐱󀠅󹈲󳉩򋺳򤙘􅻴򿣿𺀏𛑅𝵒𑚴𒿱󯩩􉁡🨩􆅀󟄵񂁜𹃪􀀭򁒳񈂎󥓻򮇑𯩖򏯿򏗇󪏳񘇯𥲯󈹆𺔭𱭂󿻗󥙗𜂆𷿡刔񯾮𷰳󰃈𓿏񠴌񋁗󠹕󑘿𥟺󊋠򀾁󡦇􎫯򹇝󟜴󓃏𞛵𗳲򽔋􀼱񟬏󄺐󢣲󟂐񰩙𡧏𠠆􎀯󓥓􊃯񿝈𢇥񿩌󱔏񘰕𪳡񐰄򗄾򲔹􎂆󏫿󷌿򵒠𑉮🀳𵂭􁂳񃼛󿛍𴻗𣻳𩵚򑵀􏆏򓋻󬾰񮔓񇺯󯔜󄧳𐗬􃆜򒛉򕑾􃇶􁴝򞋤񖄊󌿈񜾐𠳀񆾌􁲰𔉬򐃡񌀿򟣕􈁑򰜚𐑕򰧜𑥼󯻖󞿟񀨒󸂂񒨅𶵀򺯦𓩮􂂶򤶙򏻩򲂫򨆽򒽚񹏝󳳰񏗡􅴳򾚔𩲠򞨲􎼕𞷕􉍀񀔅󿯿󟄄󐓏񀤰𬾟󿰊𜿰𡇢󎂖󾼁󞾯󎀒𩀢񏜬𓄽𱳯𝞣𐧙񛖟򤌂􇁑񏰐𪊡𯛿򼈰񞃓𤇟󍋱𠲒𽑣𓺫𛪁𚯀􎴳􂊎𿼥󓆋𱿝􍇎򿦁󔿰󥱳󩟰󾛌򑒗𲱡򩸕򐠞𘷠𚼑󗜡񧐵󢿖𮣶󳶂򟇓񐷿񲓣󤰀񍇬􂑅򯨈󝁱񱸂𱀜񰑸𳉰󞅂􉿬򽸹𕎑𯔑􎗯񠺷󠻾􊹃􏁟񞳹𡿑𯭈򴽱򰒳𢀭󝢢񁄭𿿫􍽜񀤢񎱪𯝂򱤀󍫞𒂏𿏑󊑎󎼒󷇎򰁄𜻟󒌅󌌯􍐦􏃴󪰄𢵐򟋔􋽁𡔟𲷴􏄤𓊛񠃦󓥜󟧁𒊰񀐸󟃿𠿓𕥲򐯿򮁿𠧿􁈝򫜂􄂭𮓾󬊎񴇶򮃰򞜅𖄰􀛇񇿌񼬒𧞢񀧾𪆡🗦􎠐􀪮𘸒𰼨𘨐󂐈􄾀񀢝𕹀󝊏󃹿񏷼𣂭񏓄򑁄򁄐𲾯񅄊𻼎񀄟􁀍񠷨󺓳񮫡􇓠򾳼𛁰󱇰𴼿򣌗󔊯񞛈񱋤򃈊񡃎󝅮񱮮󕠡񼟳𠛣񀷢򭳛󩲰򾫭􄥐􀐏񀸝󿏣󫰝𰗼􉿫񎸸𼼯򕻦񀽯򮫼󽨞󜼉􆩿񿊲񖏏󆵶𡋒򫟤𲚧􏄭񺇑𳉃𰻩񾱧󵂁󳭗𛺜򑑖𠉁󞗺􇠮񿚋󊛫򽴽󼀇󫍓𛩭򄓬􊂎񬖤󌌍𱚱󥻁􎟩󓷯𐯎􂁜𬈰򢂫񏇀𜈃𚌧󃶮񏜘􏳼󴌇􌑡򠷝󇶮󕗫𐺱򐫻􇾟􁈗񃓿򮘙􀇑𴤚񇓾񠠥𫺅񟯢󎭌𯓆𑹳񐃑𣽲󐐎󩆮𻈚𻆠򏀄𯍏𜻸񚳣󓟰󽶫򡳅󄲽񎏰񎇍񯠆𢅯󦽼󰟛􀻾𴆣񡗩𡭏򳰤􏺼󡯓𩪲񽓃𛷡󬯄󕺏󐰍􁼁󀘀𕄁󻐝񏁎򯷞򳽯𪆜󐮚񯯁􆂘񞳓􎽒񏷧񁿍񝤵𘂠򏻽򳲠󰾁𘻈𭃙𕰑񂪛񁠝򀰥󙎭򎜚𷃨𽊤򑹷􏯧𓷉󼽒𫷞󏓲𘸯𰚻󽶐򭼼񃹢򾿂𛁬񼴃󾽟򯠦􇽠򱻻򷀻񭯲󿪦񡣭󂻶񴧹󵗑󮅜񗳛򝄧𒱟񰓼􎉁򐀼𡿏񔌪󮅟󓸫󰳠󓿾򮇮򿬴􀁜󮠝񾂾𾐂󭄠󨇙󛶓􍇴𪀐񐐠򀁞􏕙򇼍󼰱򹅲𣥘􏼽𦓙𔁾󈅐󝻌𺻿𭓭􂞁𬂒󎠹󠸈𬀴𒨜󎌂𾴜󠷟󔻆򞃫𫏟񠶸𕈏𯄎󫾠󀳈𧍱񐷄𔊴񏌪􊷷񁓰𪼀򰸆𯋏󞌈񜾣󢣳𒻼󓤏𻻢񞘆񸿯󂾉𩽠򳸧􄝮󏰄𚂀𜛇󴕟󓛇󵷀𓰾󿵂񠨌񓃏񀁫񫰰􎣬򁽤󏯕􂼞󟃵񮀅𐜃𝀱񛿀𬀁󿴆𝿄񞓭񊈚򀓡𼁑𶼃𧅏󒍏򲬟𮜈󱹾󟪸󅵐򯇜򳁣𢋮󗤾񝰈򧁓🲇𘳿󞏐󜻑򿨜󼧪񡞨񂋮𯗬􋲢󏼧󱵱󰢱􍇁󊱈𞌠񭁌𧇀𞀑򪱟󩻙𚈟󝊮󹴚򞓼𘂽󒶘󚃾󋞕󬬼󠏕󹷽񭮩󿸪𝗀󯂝󬷲򾲎󾦶󈦟򟖶𵊭񸳰񋸛񿠪󯐭󢀼󎼙򞧣𠿿񌆒󔶂󟫵􅃎򿷹򲮉򡨐𕃯󍓪􍻾񞣵󡊟𠀒󼬿򱔗񄱿𥃽𱉀𲿺𪽂􏫰󽮳񱈹𷿏񿻶􍅄򁈨𰋴򟟺󃄳󏫔𡆲񾝚񆋌𹅂𥎱񯇧󌴠󠻸󠻓򋿿󞆑𛠯𫪏򮏛󩳍򢓚򮋂𝘀󜂮񮐯󦂢򠛱𯳮򊖑󯍏󽌄􂿢񀞾􈹾󱼾𝵞򣫐򯆿󁩮􁵷󯗼𓺝󲻑򄾊󰏴񋀿򼨳򽽙󰓮󪼨򂤒𚠑󀪗򢵰𯃛𕅰򿿭򙀽򯇰𳓭񰜎𤡕𳣣𔄨򡯔𓪭񚳊򱆳𽨄񋂮񡘃񗀝񞢺􎸯򀤂򞳑񽌨󾁟򀠵𒼹󼔪𙵍󘇸𙺯誠󫁯󉨂𖄞󮰉􎬬𭃝񊼝񞷸򞅟𺦓󦀩򑐝􏨎󏜀󻾟𞴼􀺀򱽥𥹄񓨽𙪑񰛭𡂳񋊷򴩪򕻆󤵌񍘘󷻑򽈥󓃽𯸅񄂏󺗉􃁙󿜜𨅮󬳳򿳒񿄱󜁠򠔘􊹏󽌘𼩁𬈍􁵐򾐦񓸐󕫿𹺡񠸭􏛐󸾷􃃻򀐞𔽮󟜺񣪇񎓡􎬋񟛼񂈱򟆓󶥏򡃄󦻊򒈅𑅚򺗦󿁰򽳫􀹋򝓢􏏉񓻱􇎝􏶝𔹾񐱨𖎀򟚣𕇘𬊂𛹒􂯸𷐱􈈈󪈋񊫋𙹞򈇫𒑞񊓺𫦿󍜴􀷎񡤤򤼎󞓰𗿍򰚨򕀾𒏽󨀟񮘧𥱑􃗫🈍𾓳𯊏򐤗󊰐򍴭𫼁𠸉󉓿񏌚𳅠󏔺񀱠𲘙􎅠󂘒󴎤򴯓𹳞񞡠󢈢🤅𜺽裗󼅃󭻴󛵍񽩌􀽽򂙒񞪑𴵅𻉝󾗥𸀲𱴠􂶁𰳉󸺢񾸄󸬝񈛹񗵯򰔆񞶿𓆙򾿙񢤰𑷁򰫼󷃏񑏱􈳏󭔑󹾻􉧙𔴾󟐇𝦜򐯇񊪞򣼝󏾽񾓓𗶫󬂥󑼻𕠓󡼀󌋶𵟼𮦦􀌨󮑓򣬎񤃠񅈰􎷱󙶽𜿿󾷐𛇪󟱏򎄵𔍾򨨍𥅱񺣱󪽐𒣺󳿋򰊁􏺱򟓛󑯪񿔇􀶁󟨰𗃄򱘎𼋒񢥭􈽂󭘅𔎾򒓽󱹀󁬘􈿟󾈇񚹯񭠃􏭷񵏿񗃠򏧲𫁝󐘮񍌯󃏖󾎢𡓿𒽡򰈿󶟠𞧻󳬇󐛉󢟁􀰔𭲍򲴜𹹿򣵘󱁌󍳝􃽞󋫛񙷕񭛬󘾱񠐂𛼤񰢡𢸯򊣸񍦂󶃩󉽑񀀥𽀱򓟝󿍑𠀀");
static const Tensor<36,6> layer1(U"􃱶𫴦𨧻󮀪𫯕󖨟񍈥𲾽񽸨򳱤񀫃򱚬􌎧򘼒񋻙󰠻񵬒񃮤񧧣򿻻𠾁󁽹񏁪󭦁󩹏򿏭􊉁𓈢􋂒𞏒󪁓񬯫󽺲󫜑󯹿򑫏𧳮𡣺𬂀󎌞𮶨񛢥󘒷񽈆𙸰𯔀󹺆򘆟󷾂𠨀򷋳𝤍󲄿𰧯򹻘񰴧􇁰󰋿𶅽񑛑􄽟𨅁񣯰󿗚󹳭򌌗𰸠𿤂𶾏񿬌𩄝񐓏𻀎󮟦󻀀򰐘􄀮󏋽󳈲𝇺𕃃񘗇󻿟򡘓񹖀񠧴󵴵񲋈𴴬񌼫􈄧񛻌񃱄򋦻󀟿򎃨񘭟𢷴󾷎󒨈𣆍򡘏𺃳񷾁򽓛򌌀");
inline void infer(const float*x,float*y){
alignas(32) float q0[36];
layer0.run<false>(x,q0);
layer1.run<true>(q0,y);
}
}

namespace turnPlan{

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
inline int pick(const float*x,int last){
alignas(32)float z[64];
readNet::infer(x,z);
int action=0;double maximum=-1.e100;
for(int k=0;k<8;k++){
auto p=[&](int j){return 1./(1.+std::exp(-clip(z[8*k+j],-18.,18.)));};
double recovery=.48*p(0)+.09*p(1)+.17*p(2);
double hold=.054*p(3)+.23*p(6);
double leak=.094*p(4)+.047*p(5);
double value=recovery+.17*hold-1.55*leak+.15*z[8*k+7];
if(k==last)value+=.005;
if(!k)value+=1.55*p(0);
if(value>maximum){maximum=value;action=k;}
}
return action;
}
struct Tempo{
int t=-2;bool defending=false,broken=false;
void read(const Frame&s,bool reset){
 if(t+1!=s.t)*this=Tempo{};
 t=s.t;
 if(reset){defending=s.p[0].p.x==4500;broken=false;}
 else if((s.p[0].cd==5||s.p[1].cd==5)&&s.p[2].cd!=5&&s.p[3].cd!=5)broken=true;
}
};
static Tempo tempo;
inline bool eligible(const Frame&s){
return tempo.defending&&!tempo.broken;
}
static int now=0,last=-1,next=0;
}

inline bool terminalCover(const Frame&s){
    return s.age>=9&&s.left<=72&&s.scoreDiff>=0;
}
static constexpr int screen[][8]={{40,29,320,200,485,0,5,85},{73,33,0,160,921,43,10,100},{62,34,258,388,1114,143,10,85},{64,30,253,324,1084,131,9,78},{47,47,90,90,560,100,4,80},{79,38,302,389,905,688,11,71},{74,37,404,386,960,690,10,68},{64,40,-407,262,769,123,12,79},{73,42,453,226,989,622,11,74},{86,41,194,369,981,690,13,75}};
// Divide the live shooting cone. Advance both ends toward the next touch.
inline Team pairGuard(const Pos&z,const Track&t,const int*w){
    Race r[4];for(int i=0;i<4;++i)r[i]=meet(z,t,i);
    const int c=r[2].when==r[3].when?t.carrier:r[2].when<r[3].when?2:3;
    const int k=std::clamp(r[c].when==30?t.control[c]:r[c].when,0,t.n);
    Q ball=t.q[k],home{0.,4000.};
    int h=std::clamp(k+w[6],2,15);
    int lead=(z.p[0].at(4).x>z.p[1].at(4).x)?0:1;
    Q a=ball-home;
    auto side=[&](int i){auto b=z.p[i].at(4)-home;return a.x*b.y-a.y*b.x;};
    int up=side(0)>side(1)?0:1;
    int fast=r[0].when==r[1].when?t.pressed:int(r[1].when<r[0].when);
    Team out;
    for(int i=0;i<2;i++){
        auto&d=z.p[i];
        bool f=i==lead;
        double fx=std::min(.82,w[f?0:1]*.01);
        double x=std::clamp(ball.x*fx+w[f?2:3],315.,std::max(320.,std::min(4000.,ball.x-375.)));
        double s=(i==up?1.:-1.)*w[4];
        double slope=std::clamp((x+w[5])/std::max(450.,ball.x+w[5]),0.,1.);
        Q target{x,4000.+std::clamp((ball.y-4000.)*slope+s*(1.-slope),-1960.,1960.)};
        Q raw=(target-d.at(h)).scale(40.);
        Q brake=pin::arrive(d,target,0.);
        Q v=(raw*w[7]+brake*(100-w[7])).cap(4000.)*.01;
        if(r[i].when<=t.n&&r[c].when>0&&(t.goal==1||((i==fast||r[i].when<=2)&&r[i].when<=r[c].when)))v=r[i].accel;
        assign(out.a[i],roundedAccel({v.x,v.y}));
    }
    return out;
}
inline Team bump(const Frame&s,const Pos&z,const Track&t,Team base){
 if(t.goal!=1||t.n<2||available(s.p[2],s.b)||available(s.p[3],s.b))return base;
 if(meet(z,t,0).when<=t.n||meet(z,t,1).when<=t.n)return base;
 double best=1250.;
 Team out=base;
 const auto zero=arc::initial(s);
 for(int i=0;i<2;i++){
   const auto&d=z.p[i];
   int at=1;
   double margin=1.e9;
   for(int j=1;j<=t.n;j++){
      double p=(t.q[j]-d.at(j)).len()-(j==t.n?450.:500.)-40*pin::tab.reach[j];
      if(margin>p){margin=p;at=j;}
   }
   if(at<2||margin>1150.)continue;
   if(margin<10.)return base;
   int h=std::min(at,6);
   Q end=t.q[at],e=(end-d.at(at)).scale(1.),v{-e.y,e.x};
   for(int l=0;l<60;l++){
      auto g=zero;
      double cost=0.;Team cmd=base;
      int p=l%5,gap=l/5;
      Q main=(e+v*((p-2)*.38)).scale(40.);
      int k=(gap%3)*2+1;
      Q mark=d.at(k)+main*pin::tab.reach[k]-e*492.+v*((gap/3-1.5)*176.);
      Q partner=(mark-z.p[1-i].at(k)).scale(40.);
      soccer::Action u[4]{};
      for(int j=0;j<h;j++){
         Q now{double(g.px[i]),double(g.py[i])},speed{double(g.pvx[i]),double(g.pvy[i])};
         Q steer=j<std::min(3,k)?main:(end-now-speed*pin::tab.drift[at-j]).scale(40.);
         for(int o=0;o<2;o++){
            Q q=o==i?steer:partner;
            auto a=roundedAccel({q.x,q.y});
            if(!j)assign(cmd.a[o],a);
            u[o]={int(a.x),int(a.y),0,0};
         }
         auto score=g.step(u);
         if(score>=0)break;
         int b=at-j-1;
         double r=b>0&&at<t.n?500.:447.;
         Q x{double(g.px[i]),double(g.py[i])},dx{double(g.pvx[i]),double(g.pvy[i])};
         double gap=(end-x-dx*pin::tab.drift[b]).len()-r-39.8*pin::tab.reach[b];
         if((x-Q{double(g.bx),double(g.by)}).len()<=498.)gap=std::min(gap,-220.);
         double w=gap+j*2.;
         if(w<best){best=w;out=cmd;}
         if(gap<=-220.)break;
      }
   }
 }
 return best<68.?out:base;
}

namespace pivot {
static const Tensor<14,44> layer0(U"񨔨𣷥򮵫󳔌򩯝𵺃󍻨񦪼󓚋󛷿򹾳󁺹򙏅򯾦󍀢򋐽􁋟󋹞𞠣󷶎񟯭񟐖񎎚򃼼񵉠򣻧򂉛󦬚󣏛󯨳󎭉𶆾󀥬򓶩񺖋󽶵򤯽򛠅󎳳󴼾󗐸󫺧򛇋󾧦񂯫񦫕񎤛񭮽򌄃񃻥𹚛󿅶𗏵򍮏󍓓􃘽񀜲󫶋𽲃󥒫􈏝񣯌󎶾򀶽𳷰򓸻𨤻󳃊󢯃񨪚󎫿􈔼񫆩􃲅􋮃󘊎򳏂󆰪񌮍󀜽񀬠𳰈󖑓󞳐𻏒󁑓񌤮󰜽򮈀񣴝򟌃󑷊𓏝񃮸񌅳򂼽󰆔󓱾􈧳󗿦𚏐񷯳񋿥󣼼򝗭𣫅񉄓󞙎𕎸񪵴񌹮𽠺򎕫񃳞𞩃󘛍򒏄򅀂񍓊򁤼󑨉𳲊򔿓󌙺򡏎򿒡񌽋񯴼􋮪񓲽𻳣󅉤𷏋𭿖񌾇򶠼𣚺򣩱𡙃󝵗󣎿𮣪󽪮򽜻𒀰𰍣𚼠𕃾􌪤󵠽񀾶򟇯󸾽󭐚󙉒񽄵𴾌􄓅򴽍𯬑󲄍񔈖󠀯󱰥𐾳򢫳􆆢񫗑𖫾𰳸􅲀𓫼񃽭򠳲󸧏񱸢🾱񁞨𝆡󠌒𘼶񏃶𛵱󟀫𼄙򾐩򅃟򡌒𞳬􎷭󶹁񁛴𠏎𓷻𙁿𝯯󷁏򢸆𖊮󾫽􌼰񾤢򺇭񰆶𞻿󠌝󷻞󎤖󹅳񐘗󡻾𐧯󭷯󠢳𤁐񰃲𓂠񰈮𵀙𑕯񆊿򑷫󾀰𩣾􉾢𿟖𸎟󝩜󹪞񱠛𰽯񄻨􋁟񠯷􏸟󎗘􈞮񶗭𣈍򑘓􆀄󰷫𔷡񂃣󂀁󁘊񄷟󁤟򧳶𢋿󽁁𗼐󦁢񫿮𲟼𤷵􌴱񰗩􌏼𥷔𜋿񤛖󺽾󋔁􂽟𞢥󵶔񐣬𚂥󰿹􏏯񿊘񜕔𱟴󞾏򟫿󗲐󜼦𩷥򣳫󍅫􋠐𨀯򐳻󮽠𰌎𕿐🸆􇂟󡤑򏟴񟥿􏀮󠈊􎳟򿿶􍾂🼊򏃂񶭿򏠜󖒁𤟷􇽿󔙴򘅿򑠚򼴴𔴇􆞛򑟸񗽿򏟸𨆁򏟹𘄬𝢿􏋞󹸰񙨡􎾠內𛃀񓠚𖠑򏄭𤸾󟛶𓾺🐪󶋟򍔮񚀭񣄂򨅡𿯿􁿱񀫼𔄀񏌄􍿐񯷾𝽦򧽿􀔟򰃠􋂏񬸄􌁿𡰮𑀌𯘝򑩑򯑪򑼗􇀳𔺮񇾁򻌴󻘍𫲗񦍨񣠝񮪁􍕌𑂘򏪝񣮁󽻗􈇢􈉢𘇏񻍐񯜄𧝑𾄄𧮿𲅷򉏋򟟖𥂽򟹡󠖌򐨵󾚾󟧮򋫡𐀀");
static const Tensor<44,10> layer1(U"𞎴򛴦񩽛󾛙򐯯񸋻󍿩񬀽򽀲񋻹󚠻󭬀𜯥򄦰󍐢󃒾񚔣󳳸󰏓󚐒򽏄񷾪񌚢򫘼񈽙񳱫񾙳󘭋󆏄򺾣񌐧񫄼𦕡󯔊𜊀𿰒񐈜񟶤򸣌󬋄𕵏🴀󡰎𭟕𧍱񰌊𪊰򡘍􎼯񟄌󶳀񏛲󼉢򱳽𸒑񲨠󼀲񀨐𞆿񑔋󅁠򀿜􁷰񾧹󩳮񾗄󻹝󭷧𕆐𮀑𞾱񱀅񱃌񉄈󗧝󌷐𰵜󯫼󪫎񭷡𡹮󎣿󹹾򾓩򵲟񮪪󺽟򟃳𓀁񰸇𞄁򡐐𿠙𚃷򑠘󘆃󘋀񢋰􁇮򐃲󯶌򯟰󹯝󍻡򑥿󡲁󌰺𭟛􀍐񱐇𚆯􁈅􊶿񏓱􃼮񿛴􋽟󟰁􎀐񏸀􇄘𨇲󹸸𪺁􍿠🫻𐀰𿻽𘷿񏘂􌾎󿯶􋿐沿􌁏􀃻󳺏񮏵􅼰󿸁𯍐𿓼𮁁󀨙𛱏򏤄􈽿񯇸􀬞򟛮􊼟𮳫􇩽􎻹󰴏򎓮𙶞󮼁󼾮􎧭𘯟񏨀􈽏񟴃􀳿񞯰􇿮񏧶񶃡󎹅𴂳񢸟󮉒򒣺񃒢񒼫󹊀򑴂𞁢񀘖󨄰𯬅􌹠󟼁𓍑𠴌𥈁􁈘󒹿󏣈𐁠򏸁􂂡򟻪𳊱򁼙𒿰🛻𗀠񿻺𔂞򿐈󼶏񮯭􈐰𠠂𙃐𰋽");
inline void infer(const float*x,float*y){
alignas(32) float q0[44];
layer0.run<false>(x,q0);
layer1.run<true>(q0,y);
}
}
namespace followUp {
static const Tensor<52,16> layer0(U"𱏩򋷉񍬣󄥲򙯝񇲬󍶜񼔽򚳟񳲼𺐃󩳒󆏋󕵻񍉋󭚽󰬳񻵗󁓫󠅞򾏄񅊛󌤹򞘼򚢢򳷠񌲓򶫸񬎡󒣉񊼃𳬻񢙕󣪿󸊓󈴫󇎮򔑴񊥰𑔻򽢟򃪇􆇃󉅹𕎺񜓸񊗋񦈺􉴊񃨴񝖣򽨀𣀫򀬨𸂤񁓷􌔬򠛠򪍀󲷻󥆡󠬤𚅰󁱈򑮐󀓗􏃝󆮁󳞖񋄯𢅼񁄧󰲀󙿼􈴑󭌙򸾑򨫆󘐎񑄁󶆀񁴦񫨞󎟠򯹧􂋏񀀍󮿝𲏎󞠒𭽺񙛃𣌃𿠈򵡥󬏊𮧯󏏫􆯲񒇣𨉯񳫩񙻫򁜗󒾴񖯚􇇑𬥐𙄀󃜬󹵂𢜙􋹻􁨧󿁎𰼼𕠝򫃾񿂽򒘙򸍲򁸞񜎩򒨺𭴟󂌌𻩼񯃕𠼁󮤖𖍤󍯪􃃽󕧒񅆎򲇼􃄛􁄬𰀠񰘿󹍾򂗞􍰮򳲪􈸁򁷍𭅔򾝂􌼕򟜨𰼁򠷎񋬭񇼠􅺁􀈋󭉿񀻾􁇟𡠓𴹑󰜛􂊓🳭󺾜𮔒􂿏򱻵񢽓򃣴󩄮󽳈𱾡񴳬𧂲󒑐􋁿𯬠򑑀򾏾𿻑𯋱𖾡񯷼𓾣񰓓󪃟􎇅𯻧􏇡𦾬𴜼󳊝􋏨󼾳𿜠𖕩𐙇񔉥񲃹񬷟𔻥𪅁񁳬𜑻󙤎􅐿򂊡􏅡𮗒񏄌񠏠􀌽𾬢󢃎􎀠󽇎򟻥󷹿񻿰𝼀󐿿󮼵򟋙􇻲򿔘𩀐񀔄𓎌򼌎􍯀񿿩󸀯򹏹􌹎󽴮󮡽􉿩𛌾񽮳𰁠񱐑򨆌򼽪󷁬󏰴𴉢񱗇𜹞󼔬񆿿񓛠􄽿򏤁򹚂񫿂򠙂򽀆􀉮𽬺𻺵󽨁󝻄񗾈𥠐񛋿𤠗􈄅򿺾񅇦􁈞𻠿􉾍񑻸󬈺򬀺🄐𑸺𓀟󟀓󻏮𠄞񼿁򳌞𶃟􀴔񍮲򂊎󭩰򟪕𳁂򏀃󮁿񢇫󲄬󎔖𨈮񣼁􀼾󏫰𕍰򻓵𐈭󛛤🈀񠼼󝾾𤌗󔵩񙛰򚆍󏝅􌟰󐋲󺉑񜜋󹟲򟷯󵻇𽉉􅳣􀧮󯈝򎴩󧼱񯭦𤄌񰏢𑂳񒃻󜅰񟄃𝏡񋹡𓸯񱗭𛲞𱗖𿠑򎚁󥉼򎫮󣾼񏫖򸮐𭿓񀈀𩫸󤙿󢬋𖔿𢖸🶱󁣞𫀰󯌚􈰿󱞺񓂅󰤒󨆝𐣾񄻁󃓲𨴯􂳑𑽏󱗗􋀏񟫾􋄨񏓙󬂾򡯘󆃯󡇹󳅐𫧼󽂞𜸃򏡠􀻩󰲈󊴖");
static const Tensor<16,6> layer1(U"󀸳񣵉𪢣󄹉򮏁𩦡󌵡񂒼򑙦񫱰򝨓򵎈򠎫񍖚񊴛򊌺🃺򣪶󼡓򿸳𸌽򇊜󌆺򜆶􈱷򚂮򶋘𮖽񡠞𠓟𙕬󙣷񽥨󛋤󍉝񩹁򁻞򹙿򕌱󭠊𹙭𝣃񲻧򍫪񐟴󻊁򮾍򩾳𮑷􆀚򅥽򜟾󌹴򤠕𠱧򕃰󤈒񻸀");
inline void infer(const float*x,float*y){
alignas(32) float q0[16];
layer0.run<false>(x,q0);
layer1.run<true>(q0,y);
}
}

static int swapLane=0,swapStart=-99;
struct Trial{
    int last=-2,flights=0;
    bool seen=false,cut=false;
    void feed(const Frame&s,bool reset){
        if(last+1!=s.t)*this=Trial{};
        last=s.t;
        if(reset){seen=false;swapLane=0;}
        else if(seen&&(s.p[0].cd==5||s.p[1].cd==5)&&s.p[2].cd!=5&&s.p[3].cd!=5)cut=true;
    }
};
static Trial trial;
inline Team backline(const Frame&s,const Pos&z,const Track&t,float*x){
if(!s.age||seq.step+1!=s.t||seq.age>=s.age)seq=Sequence{};
if(s.age==3)seq.expert=prefer(x,judge3::infer);
if(s.age==18||s.age==61)seq.expert=prefer(x,judgeFlight::infer);
bool kicked=s.p[2].cd==5||s.p[3].cd==5;
bool locked=s.scoreDiff>0&&s.left<=params[7];
int span=int(params[8]);
bool change=s.age==3||s.age==18||s.age==61||
(span>0&&s.age>=seq.since+span&&(kicked||s.age>=seq.since+span+4));
if(s.age<18)seq.plan=seq.expert;
else if(change||seq.step<0){
seq.plan=choose(x,seq.expert,seq.plan,s.age);
seq.since=s.age;
}
seq.age=s.age;seq.step=s.t;
seq.railActive=false;
if(corner.accept(s)){
    seq.railActive=true;seq.railCount=0;seq.slide=false;seq.pins=0;seq.ram=false;
    return corner.play(s);
}
if(s.b.y<=260&&s.age>=12&&std::abs(s.b.vx)<=360&&norm(s.p[2].p-s.b.pos())<=680&&norm(s.p[3].p-s.b.pos())<=680){
    ++seq.railCount;
    if(std::abs(s.b.vx)>65)seq.slide=true;
    if(seq.railCount>=5&&seq.slide){seq.railActive=true;return sideline(s);}
 }else{seq.railCount=0;seq.slide=false;}
 auto clamp=pinChk(s);
if(clamp.ok)++seq.pins;
else{seq.pins=0;seq.ram=false;}
if(seq.pins>=12)return wedge(s,clamp,seq.ram);
if(terminalCover(s)&&(seq.seated||!contain(s,z,t,50,7400,1350,2,0))){
    seq.seated=true;
    return intercept::cover(s,z,t,4);
}
if(hunt::state.active())return hunt::rush(s,z,t);
int style=locked?int(params[9]):seq.plan;
style=horizon::plan(s,style,seq.plan,seq.expert);

 using namespace turnPlan;
 if(!burst::drive.closed&&s.age<115){
    int action=0;
 if(eligible(s)&&s.age>=9&&s.age<37){
    if(last+1!=s.t||!s.age||s.age==9){next=s.age;now=0;}
    if(s.age>=next){
        now=pick(x,now);
        next=s.age+(s.age<14?8:9);
    }
    last=s.t;action=now;
 }

    // The early selector only sees the public pitch and overrides the existing call when confident.
    if(eligible(s)&&s.age>=3&&s.age<59){
        static int lastTick=-2,choice=0,until=0;
        if(lastTick+1!=s.t||s.age>=until||s.age==3){
            alignas(32)float logits[6];
            regain::infer(x,logits);
            logits[0]+=55*.001;
            choice=int(std::max_element(logits,logits+6)-logits);
            until=s.age+8;
        }
        lastTick=s.t;
        if(choice){
            static constexpr int plan[]={0,0,5,3,0,1};
            action=plan[choice];if(choice==4)style=18;
        }
    }
    if(eligible(s)){
        if(s.age<=1||s.t-s.age!=swapStart)swapLane=0;
        if(s.age==1&&z.u.d2()==0.&&std::abs(s.p[3].v.y)<=2&&!trial.cut){
            swapStart=s.t-s.age;
            static constexpr int index[]={1,9,11,16,20,22,27,31,32,33,42,43,44,49};
            alignas(32)float inputV[14],valueV[10];
            for(int i=0;i<14;i++)inputV[i]=10*x[index[i]];
            pivot::infer(inputV,valueV);
            int k=int(std::max_element(valueV,valueV+10)-valueV);
            if(valueV[k]>(trial.flights>=2?-1.:0*.001))swapLane=k+1;
    
        }
        if(swapLane&&s.age<=14){
            auto u=pairGuard(z,t,screen[swapLane-1]);
            burst::pursue(s,z,t,u);
            return u;
        }
    }
    if(!trial.cut&&!swapLane&&eligible(s)&&s.age>=3&&s.age<87){
        static int stamp=-2,which=0,expires=0;
        if(stamp+1!=s.t||s.age>=expires||s.age==3){
            alignas(32)float q[6];
            followUp::infer(x,q);q[0]+=10*.001;
            which=int(std::max_element(q,q+6)-q);expires=s.age+6;
        }
        stamp=s.t;
        if(which==3){
            int old=hunt::state.swap;
            auto u=hunt::rush(s,z,t);
            hunt::state.swap=old;
            int rear=int(z.p[0].p.x>z.p[1].p.x);
            u.a[rear]=command(z,t,x,style).a[rear];
            burst::pursue(s,z,t,u);
            return u;
        }
        if(which){
            action=which==4?3:0;
            style=which==1?18:which==2?11:12;
        }
    }
    if(action){
        Team a;
        if(action<=4)a=intercept::cover(s,z,t,action-1);
        else if(action<=6)a=command(z,t,x,action==5?10:3);
        else{
            a=command(z,t,x,style);
            auto b=intercept::cover(s,z,t,0);
            int rear=s.p[0].p.x<s.p[1].p.x?0:1;
            a.a[rear]=b.a[rear];
        }
        burst::pursue(s,z,t,a);
        return a;
    }
 }
 Team out=command(z,t,x,style);burst::pursue(s,z,t,out);return out;
}
namespace lean{inline Team decide(const Frame&,const Pos&,const Track&,Team);}
inline Team guard(const Frame&s){
auto z=position(s);pin::Track t(z);
alignas(32)float x[192];pin::see(z,t,x);
Team normal=backline(s,z,t,x);if(seq.railActive)return normal;
if(terminalCover(s)&&(seq.seated||seq.pins>=12))return normal;
 if(!swapLane&&turnPlan::eligible(s)&&t.goal==1&&!trial.seen){trial.seen=true;trial.flights++;}
 if(swapLane&&s.t-s.age==swapStart&&s.age<=35&&t.goal==1&&turnPlan::eligible(s)&&seq.pins<12&&!hunt::state.active())normal=bump(s,z,t,normal);
return lean::decide(s,z,t,rescue::tryCut(s,z,t,normal));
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
inline bool opening(const Frame&s){
    return s.left>=15&&s.left<=31&&s.b.x==6000&&!s.b.vx&&!s.b.vy&&s.p[0].p.x==5500&&s.p[1].p.x==2000&&!sq(s.p[0].v)&&!sq(s.p[1].v);
}
struct Extra {
    Route a[16];
    double z[16]{};
    bool live=false;
    void offer(const Route&r,double v){
        if(!live||r.intent!=Intent::Pass||r.ball.full<0||r.gap< -160||r.slack<8||r.own< -20)return;
        const auto&b=r.ball;
        auto save=[&](int k,double price){
            if(a[k].kicker<0||price>z[k]){a[k]=r;z[k]=price;}
        };
        int side=(b.q.y>4000)+2*(b.who!=r.kicker);
        double safe=.015*clip(b.full,0.,500.)+.015*clip(r.slack,0.,280.)+.012*clip(r.gap,-150.,200.);
        save(3*side+(b.t>6)+(b.t>9),v+safe);
        save(12+side,.18*v+safe+.006*b.q.x-.85*b.t);
    }
};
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
            if(j%12==0&&allowance::used(4600))return;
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
        if(!(j&7)&&allowance::used(8300))return;
        for(double v:{225.,342.,492.,578.,707.,800.})trace(impulse(tab.dir[j],v),false,{});
    }
    for(int t:{2,4,6,7,8,10,12,15,19}){
        if(allowance::used(8300))return;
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
for(Kick k:grid){tried[n++]=k;trace(k,false,{});if(n%12==0&&allowance::used(4600)){return;}}
if(s.b.x>6100&&std::min(sq(s.p[1-u].p-s.p[2].p),sq(s.p[1-u].p-s.p[3].p))<1850.*1850.)
for(int j=2;j<128;j+=8){if(j%32==2&&allowance::used(4600)){return;}for(double speed:{136.,224.,340.})trace(impulse(tab.dir[j],speed),false,{});}
for(int w=0;w<2;++w)
for(int t:{3,6,9,12,16,21})
if(t<=horizon)
for(int wall=0;wall<3;++wall)
ordinary(targeted(s.b,path.center[w][t],t,wall));
const V lock[]={{0,0},{40,0},{-40,0},{0,40},{0,-40}};
for(V a:lock){if(allowance::used(4600)){return;}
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
joint::Shelf shelf;closing::Extra more;
Route r[8]{};double score[8]{};int n=0;
static bool same(const Route&a,const Route&b){
return a.kicker==b.kicker&&a.ball.k.x==b.ball.k.x&&a.ball.k.y==b.ball.k.y&&a.run==b.run&&
a.ball.who==b.ball.who&&a.ball.t==b.ball.t&&sq(a.required-b.required)==0;
}
void offer(const Route&u,double value){
shelf.offer(u,value);more.offer(u,value);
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
namespace delivery{
static int stop,hand;
struct Pool{
Route r[5];
double z[5]={-1e10,-1e10,-1e10,-1e10,-1e10};
void offer(const Frame&s,const Route&x){
if(x.intent!=Intent::Pass||x.ball.full<45||x.gap<0||x.slack<20||x.own<0||x.ball.t>18)return;
bool peer=x.kicker!=x.ball.who;
V q=x.ball.q,d=q-s.b.pos();
double merit=.003*std::min(300.,x.ball.full)+.002*std::min(300.,x.slack)+.001*std::min(500.,x.gap);
double gain=norm(V{12000,4000}-s.b.pos())-norm(V{12000,4000}-q);
auto take=[&](int j,double a){if(a>z[j]){z[j]=a;r[j]=x;}};
take(int(peer),merit+.001*gain-.09*x.ball.t);
take(2+int(peer),merit+.0006*std::abs(d.y)+.00028*gain-.045*x.ball.t);
take(4,merit+.6*x.contact-.13*x.ball.t+.0004*gain);
}
};
template<class P>Route rank(const Frame&,Route,Shortlist&,Pool&,P&);
}
struct SkipFeed{};template<class Policy,class F=SkipFeed>inline Route chooseRoute(const Frame&s,const Path&path,Policy&policy,F feed={}){
Shortlist top;delivery::Pool alt;

top.more.live=closing::active(s)&&!kite::quiet;
top.shelf.ball=s.b.pos();
top.shelf.u=available(s.p[0],s.b)?0:1;
danger::Map reach(s,path);
path.preview=&reach;
int count=0;
int seen86[2]{};
auto offer=[&](const Route&r){if(kite::quiet&&r.intent==Intent::Shot&&s.left>r.ball.t)return;
if constexpr(!std::is_same_v<F,SkipFeed>)if(r.intent==Intent::Pass)feed(r);
if(kite::quiet)alt.offer(s,r);
if(r.intent==Intent::Pass&&!turnGrid){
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
const bool mute=kite::quiet&&s.left>35;const Shot direct=mute?Shot{}:shots(s,path);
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
if(!mute&&(s.b.vx||s.b.vy))
rateShot(s,path,{s.b.vx,s.b.vy},natural);
shot(u,{},false,{},{},natural.t,natural.guaranteed,natural.reactive);
}
passRoutes(s,path,u,offer);
if(mute)continue;
shot(u,direct.k,false,{},{},direct.t,direct.guaranteed,direct.reactive);
if(kite::quiet&&s.left>22)continue;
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
    auto test=[&](V accelerator){
        V step=roundedAccel(limited(accelerator,40.));
        V dst=catchPoint(coast+step*tab.act[k],k);
        V diff=dst-q;double d=norm(diff);
        double penalty=std::max({0.,454.-d,d-496.});
        double cost=penalty*18.+std::abs(d-475.)*.57;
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
    int epoch,style,horizon,wind,phase;Route route;Team team;Frame end;Race result;
};
static int round82=1;
static Work82 pool82[512];
static Frame original82;
inline Race straight(const Frame&s,const Route&r,const Motion&m,const Track&b,int style,int&budget,Frame*leaf=nullptr,bool extended=false){
   int cap=std::min({s.left,b.end+2,extended?32:22});
   if(approach210::orientation||budget<cap)return calculate82(s,r,m,b,style,budget,leaf,extended);
   if(std::memcmp(&s,&original82,sizeof s)){
       std::memcpy(&original82,&s,sizeof s);++round82;
   }
   unsigned h=unsigned(style+8)*131+unsigned(r.ball.t)*313+unsigned(r.run)*53;
   for(auto&a:m.team.a)h=h*73u+unsigned(a.kx)*43u+unsigned(a.ky)*997u+unsigned(a.ax)*109u+unsigned(a.ay)*3u;
   auto&z=pool82[(h^(h>>11))&511];
   if(z.epoch==round82&&z.style==style&&z.horizon==cap&&z.wind==kite::orbit&&z.phase==kite::runAt
      &&!std::memcmp(&z.team,&m.team,sizeof z.team)&&!std::memcmp(&z.route,&r,sizeof r)){
        budget-=z.result.steps;
   }else{
       z.epoch=round82;z.style=style;z.horizon=cap;z.wind=kite::orbit;z.phase=kite::runAt;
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
            if(j%8==0&&allowance::used(decisive?9175:6200)){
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
static const Tensor<256,192> layer0(U"򥤱󋷙򆰋󞔍󁯁𦷜󌵐񎊺򤑹󋴤񿩳󪍡򱏝󿡦񍭾𷖼򾘶񓮨𠧃󭱚󀏉򍙅񍿹򴜽􋁺󓮈򽆃󯎌񝯒􋾘񍵫󞆺񤠑򳵐􉛣󟒮𡏙򘎗󍻣򩖼򙒾񳲪񼃋󪭬򢮂򇙽󍙉񥸽􋧪𻷆󜺃󟈋񊮾􌂹񌷩𨤽󗐇𓶨򌮃󚩻󵎉󻮴󌸻󈺼󏧰񛵴𦽃󔇵󿎒󴎩񌢶󠂽򵳌񻱐򅊻󕝸𭏑񻔳񍸯󍜻𷋮򫰐􄤋󆆻񢏈򗐑񍷎􄢽󎔒򫲭𮥃󯉅񍏁񜓡񌳎𚨽𼇿󓲼򽃛󚝁𻏟򚮃󍝟𷶽񛎯􃲝񱖣󡑧򗏟񛍋󌞱򤬻𮛹񋱐򭿓󗉚򣯅񢊞񍘗󕨽񖓛򃯞󛮣󫩍𜯒򄞬񍮊󢘻𒕉򓶞󮡋򺁬򩏖𷖏񍷀񣈼􍶒󃶧򴐣󩈉𚏛򯰨󍱐񃐽񂺞񣭞񋕋󦯖񹯝򟘑񍠗􁔽𔿵𻲓󫅋󤎻󁏊󘚜󋷲򝞼󮛵󳴴󪓻򳖄򮏝𤸍󋂬񱀼􃅥󓴇𙐳󦦔򊏗𦊍󌡆񧐻񘒳򫴃򫿋󘇡𦏘򢂬񌚗򊨼󆇕򫳯񨳳󜗯򜏞󻝩󋘟𹈽𳜇񃶨󃣓󓡫򞯑򬱑񌠅򀜽񟋁𫴓񣠣󢬔񩯏󌉤񍋼򝀼򇶚󃵷򒗣󠴮𠏔𹹦󋈓󤠻󠯖򃲚񊨋󞕻񜯄񌲈󍴨򲈽􃽍󳲮󮫋󚷘񐏝󫺭󌍲󸴽󣰗򃷕񻾃󓉭𧯝򫌋񍬳󠈽򪂡𓮨񑯓󛼵򲎵󀭑񍔴򙨽򙳋󋰒򵕣󨠐􀯏󰞛񍜁𗦽񴰄𣲯򁛣󡒲𡏏񾌟󍪨񼆼𽨐񃷜񡍳󤎁򎯇𹫊񍭵󤶼򄴙󣶌􆦓󭏵򸏟󶭅񍋷󉜽򳘒􃰼󖹳󝳚𥏞򱆁󌚲󇀽𼲹򣷻򖼓󢆵񠯞򷑒񍫊𱼼𚮲󓰪𢱫󀕜󞏀󆪭񍃧򌊼𫫰󃵁񱷓󌲍𧎦󒭞񋣙𑄻򆳉􃭡򀱳󊛖򺎷򧼼񋮍󮨻𥽥󓯌򳌳󌻿󗎷𭝈񋿾󲸻򩜶󓯁𘘃󋞁󇎼󤓤񋇡񱈺򲀣򓯇𥝳󈆍񘎾񀾯񋎶򅨻񉬡򓨥򋨳󆛠𡎫򊼓񊯄󨌻񁭱𳩐񧵣󆽷󊎲𥰖񊈤򪨻𓠥񣯲񅪓󈵲񉎸񤓣񋎱𺘻𪋎򃮼󽈓󉎄𦎩𐾞񋡎򶤻򖥗񓮫󟠃󊉠򶎳򁄖񊤮𖰺򒩛𣭃򹜃󋚕򓎹򋀗񊎒󅈻𝯡򣪲󆃣򸌓򗎾񤑊񋷘􆈻𬡔򣯝𴩓󋵔󭎵񓳋񋀰񙈻򃐰􃩾󩃃򾢏𦎬󞖑񋢱񨌻񥦵󓭟򷬃󃱣񯎵𜪌񋶘񂴻񱊍񳭐󏿓򾂤񻎸򱦻񋋿󐼺񁠅𳯼𜡃󃷢򜎴񆂜񋔥󤤻󲼦𳯅򟄣򽬉򜎾􌵳񋿍𫤻򉴈򣯟񦧃󋟮򒎳􍊅񋢍𺐻񍖖񃭕􅢳󂧈𰎰𱖠񋒖񖈻򸄱񃫚􍳃󊻹򓎲𨫛񋜆􄼻󄙴񳬟􆄣򱒵𴎹𿒥񋅏򻘻󀅛𳯫񗈓󁬅𨎬򦩰񋦟􆬻􀧚𓮻񚷣󅦗򐎽󄭇񋿠򪐻򘵒󃯳󎧓󄩧𜏊𬘷񋿪򁌺􃿨񃯁񴣃󎭝󂎱񬄲񋆋𚄻􎝧񓬟񨚣󃁮񨎾󜢥񋹯񀰺񍭩򳭝򻯣󍎌򷎺󳞍񋀃􀤻򊓊􃬹󉕃󋁱󧎹򚔱񋣅񉀻񚾪󣭳񳓳󍝿󙎳󡇀񋒓򨐻񘹦򣬀󷄣򸼰񗎷򿐒񌁲󘴻󄞩󳮟񵲃󍿍𝎬񀸟񋱄񁤻򁯢𣱚󛄃򶺖󟎱󉙣񋚩􅠻𖘆򣭾񠂣򱓙򨎰󓘒񊧈𖬻𖉁񳮍򝟣󈨖򂎿򜺫񋧟𗨻󹰓󃬢󱡳󄣅󂎲󰸥񋰳𑘺𙞏󳬕􅒃󁾖򤎱󡛷񋖁񰰺򠣦𳭫񝥳󇕭󇎽򔔂񌞐𘀻񵩹񓮒򯮳󄦑󞎱󻠗񊭰󟏿󿽡𑍍𕆑𾏉񇂯񯈼𴂑񒈧𗾐󿗙𙿚󡦵􄆿󠘃񌷽񟔺񕊽򎗸􂀐񴢱񄽐񃰉􏿀񠐢𬶰򢰸􎉱򤰜󰽠򍐕𩋳򌸞𿃢𠀷𽁳򠜦􁇃𓼑𖔰򁏸󾈱񡼋񑱜򤗥􃿽𢌓𚃴򘄙􍹿󡴎󽻡򛛺󩅿󿀑񈄑󿤂𡅞򢇷󏉡🄫񁻯򑴇󵆯򼌄񀄱𱐟𿎟򮐳𬼲򓟻𖀓񎜉𜉑𢈚𣆀󃃼𡾐񯰈𓀐񿿵𖁰󟠁񉁰򿷺􎓟􏛢𔾰񀗯􋁯򟬃𐁟򤃻𘃀𠁦򨀠򰀒􋅾𐇾􆀏󀐁􎽰󍌄𕀰񐃿􊁏򰇿𓾟򿸄𛿀󐤂𑾯򯤃􎿠𠓹􋙟󠄆􆃎䬳𖀯򢟽􊿰🻽􎅀񰇾󏿏򏻹𔀠򀄀𻁐𐐅􅿏򟻼𘾟򠃻𐀕򟫿􊀯􁿸􀿏􏷼􇿐񠘀􊾟򯫻𔼰񠧽𺀏󠔄󢂏򯳽𔁰񯿇򔯞򎷈𹉀񬦸􅁢򬿿𓿊򱥿񠻐甾󞿿􀠃𝀡𤻰󊳏򰨲𛒯򽣅𖼍񤣞􌬑񫿝񌆿𯟭𛁐󚴃𼵮󿶸򩸮򡫴𛹮򈬐𝇻󞌱𗃲񲄁𑄧𢹥𣀰񙬜𰾼𴆛􄂑󽶌񐼾񡸑󳋍񬐎󲗒񍰜𝘝򡨔𔈌󀁢󩿼𮓪􆮎򁞱𛁿󰮖򾿒񡤔򺟰􏵌𤱡󱚻𘮴򞀃񣽰󁬤񩆪󡕨񋄁󐵤𸎀񠗓𒲄򯬃𐀟󿷿𒁏􀇴𔀿􀆷􋀀𿴁򾿳򰄀򾀀𮬁𗀟񀀀􏀂񠄃𐀠𒤡𑀟󯔂򻉟󯠀􏀠𐀂񄃏󰃿𐀐𯰆􏂀𐄧􍿯􀋾𗉠𠇼􏿰񀇾𑀐𐀀򧿰🻿􎯏򟻿𐀍𠏿􍿐񀋾􌀀𿾼􏾰񠬁􏁿󐇸𐀏􏸆𐀠𯼂𐾀𐃿𒳏󐀀𑀾􁈀𐼐𐏼𑨐𝈃􇀏󰋾𚿰𯵂𐀰𰃁􎀏󰀀􍀏􏡍􍀯𿀣􈁠󐳸𖂰󱧼􋒠򰀡􌾿󲓭򃿷𐣾󜼁򠻸𝾿󰳨𖻿񠔄󷋁񐇩񕀒𒻿𡼟󡌉􎀊󶃖􆋟󐧶𜸮􁈘􅈀􁈀􁀎󒫴􊀐𿸏􁈀򁼐𘇌񀔒􋇟󄏐􆀯򏳺𜼐񀣷𗾯􏨅􏔱𯿸􏀯񠛨􈍯򐿻𒁀񯗹􌄠󢗲𞁱𿗪𒾿󐛂𬺯􅷱󺽯񰗹󹹠񐏻􄾏񏰏󴏎󯬇􄑑𑌃􇀿󿠏󉩿󐠂􎀠🼁𚀟򯴁􌿰𯘂𐂯󏷧𑫭񰌩􏿑󯿻𑁏􀀁𔀐𐐋𖀋󕨁􏀲򏮾𸀰񠃹􏀰𠐿𿔟󠃽𑾯󠌃􎀿􁗸𙿰񯼉󮿰񐛹𔀯󿜉𑀿򰂆􏁰񯷳𪾐𐃾􋑰񏰅􍁐񿫴􌀟󎈃𗿐򀈅􌿏󎣺𑾯􏳼𛿿󰠂𗿐🼁󒁠🰄􎀿򿳾󗀏򟜁񄁅􏯺𚁯􏬄􏀐񻌄􋀯󣔅𐿟󠇿􋿓𸰍􋿏񰷳𘼾𠋖񁽍􀓼񢎲󏴅𢍮񔕎𐶯򏴕𒾰񟯥󹀯𣿇𴅐󱂥𮋱񀷲𑿛󱃭𼆟󱋼𐔘𬿘􎃭󐓼󵄞򯨗󻃡񟿽􃼴򏸬𞉠󾰍𬂑󏐥𤿀󿫲󳻹󀋫𞼫񺯪󹁡𯫺󻄯󰜩𠽮󏤩􊿮𰓾񠃞𰴔󷾯𿤟𕆀򯐔𙄁񏰑𢃐􂌐𜂡򐄨𔁟󝿒𣄟񱇯􌅰󟿫𢁁񯫺򑼠񿼑𸃯󰲚󍁟𯰂􎀿􀀆􏿀񐗿刟🯾􌾰񋳾󚹿󎫾𓴰🜂􌀟􀃴􌀠𿬅𐆋󀏿􈭀𬰖𐀯􀌀𐿿󔾉𧀰𰗿􎁠񟰓􍀛򟷼𐿀𠰧􎿀𐗾𒿐񐌁􌀟􃼁𐿠𠌢𓾿􏼀󺿠񐣼𕿐𐌆𑁄󯿽𕿯򯼉􎿙𰟿𑀐񠄅𑾯󠃷𐀟󿰟𐀏󠛺񿀠򠈻􎀏󠊿􍬐򟫽􎿟󰇶𐽿򐋿􍀍򯳿𐿰񟻾􎂂񱐬𖺢񋠛񻌠󮕂񂉏񠗋􇇢򑔫𠎼򾆭􁼾󬿹𨁥򁤳󵀺򀉘𫕑𺪦𐃝򉋽𱬒𿷮𳹀𲰶񔚢𻸞𜙢򮫴󶹰󾛖𺽤񀘂󆽟񑌪𓺟򰅎􊴃񽙎񒼽񟪽󪀭􁰀󳌤󂷶𥀠񀯺𔾑񁬲􊈡󑩜𥻂𑆓􂕤񓼯𫃳𪬑𯀐񼻿􋆏𝘒񉁏𲨜𘊟񲝉􉮳񮧈󽐒𾼦􀽀󀒃𷉿񁑓𖈐󡤷󲴐򱓣􎂏𿐢󹂀󱋸𦆠󱗽􋐰󀈜𗀿𢐧𻿱󰠀𢼰򐷹𝾿󁉩𘼞󐘃𫻁񐏫񦁼𴈅𣽿􁠉􏀿񦃾􅉟򐧬𗽟𠤒􃚐򀰃􄾎󛓳𐿰򐈐󸈀𲀒𙇖񰤙􍈏񲧕􈿟񟬜𨺰󀟯𞿯󟨃􉯐󟷷􇀏𰯱􄚯𱃻𗀰򏛹𒄐򲃷𠂁󎓫𓁏󟩳𯻀𓓯󷻎􉻸󑺿󰟶􊽿򐄕󸲾󟰃􅨰󡈃􊀿󏤉񚂯󀠃􏀿򯸁𘀯򿸁􊿰𵀂􏂯򰀩𑰋󠏙𐿐򟷺𑀀𠀁𕫠𐐄𗀞𣔂􎀭񿷻񟀠𯿸􎀰𐚯󎻟󠃿𑽠𐨂𕀯􅿶𘿰𰈈􀿐񠓺𒀟􏜊𐁏󐅕𐁠򏻴􆿰𐇾􋱰񟨇􍁠𿣴􋿿󠄃𓿯񐌇􊾟󃘃𑾟󯟻𝿿򠠂𔿟􏼁񙁠🰃􎼟􏧾󶀟򟠅򻁏󯻺𚁟󿣹𓀀𴈅􉀿󦴄𐿟󰌀􊿜󾰚𠁯񠯮𗾮󟯣𦽝򐈂򪎂𯿺𞯾񒁈􌢟񿨶𒇏󰃥󸿮񹓊𯄱𱐖󨌡𐳇𔲛󑳳𹆰𑗿𓿱񻟝𓿭󑏷􀃟񯠗󷁁􀓿􄾩񀔭🇰󿄓𬁱򾠣𞵡򟿷󺸸󰇲𕼫񯿢󾁰󟳸􅂏󰐤񈺞򮸒􀂯􀷼󞃾𰸌󻀯𿨙􊅰󟜙𡂒􀄑𡂰󫷼🂰񐈝􌅝𞞫𦿯􁳵𗂑󿯦𶿱󿣶𜽀򏬏𾁠񁎘񄀟🯾􏀰𠀊𐁿󰔆𑿸󟤁􌿟󰳿𣏿󔧽𔗐𯬃𘿰🿸􈀟􀗿􏰐񰀁􍾠𹔃􎀠𠤀􎿿󒾲񍀠񐈂刟󏷿􎀞񠋺𐀏󰒭𒾿󠏽𐿐񠀁􆿿􀼀𑾐𐋄􋿏􏼃𘿀񰏺𖁐񐄅𕿱񯸁𑃏򟸀𔀊𿬁𓁁𐀄𐁰𠋾𒁏󿽊􌀏򰐀􍀰󠋳􍁏󟰜􎏐񟳻𓀀𐫽𑿪󠈅􏿴񐏾􏿠𰇿􌑼𡠐􌹂򌔒񲋑𾁗񌋿񠓥􀆢󱤛󔎘􃂮𣼾򻋫🿵򱰹󸀅🭦𶔑򓨢𑀝񾬁񄦓𡗦𡻀񒬤򘓎󋴘𭚣󀇪󷶑񮥚𼀓򯸞󅒐𐀧𖺿򰍚𙴣𽔺􇽌񟦸󧪭􁐅󼎤񂛶𗀐􁏶𓻡񒢙􉊢񑭟𡺡򀵊󽖔󳌮𱂣񙔋𸃠𭏺𙨏񍌌񉄁񒴏𘢏򒕄𒇣𑓊󷍓񎸙􀼐񏜡𬅯󑎼𢇰񁈶󽳑𺸠􃿱񏨙􌀟󱐋𞄱󿣩刁񯏼󫶯𐪑󅺎򏘓𿸢𞠪𦃀󟄢􇷮򟋷򻄭􀻤󠾣򤀓􌮠󒃤􌀥𐒉𓍰񲀝𓄮򁣴󔗐󮷬􍂯򳫺􋿁򿛧􊊰񟛻􉾮򏤑𬀜󾸊􍻰𞓁񖼱𰛞𺿟񑔀􍈠󠼃񀆞𯷰􊪀򡼑𢇑򝧤󺁀񡸄􍅏򜰋􆋞򏪡𝁾󟏷𷎐󎿷𾀜󎛿𦁎󯼊򛁰򲄚󰬎󁠍􏸾򑏹񳖀򰫾𓿀󀏽􆿰𰬁𘀏􀰁𐾠򏰥􍱣񀀷􏁜󐏺􍿏􏼂𑗀𯰃􃀒󀀀𖾁񟫳򣀀򯴊𓿐𯯔򇄀񀈈𐂟󐈀􌾿􉼁􍁐𿿶󊿯􏷿􇿠񀛿𐁀񟢝􎾯􏤈򬀀🨀𖈐𠃽𒾯󯴏𐀰󃟽􋿿򟧻􎀀𔌅􍁰񐘄􉀰򏳺𖁏󰇽򹽰𿧽𒆐񟴂󘿐򰋼񪀏񯤀􆿿򿻿􆀯򑛺􏿀𸘃𑀰𿸈𔀮򊴧󬁀􁰭񂋏𲵉𥰳󯓽񇆽🃲􍦲􎎆󸻐񱚡𚆽񱯽𔋲󼎟𶃁񠶪􌯐򨪦񁰐𒄍𨇰󀓽𑍈󟓶􄁤𮯳􃁲񀴇󽻱񒜞𒼰򯤷􉛑􏀐񹋞򽴖񔄒񡜈񃀓򌇾񇈡񫉐񍍿񏔌𸓐򰯻󰌒􂤣񃳱󮳾􍺠򠜒񖒁𠌄𭏒𑓫𖿴񱬄𱲰𐅰󆹄񱋓𬿎򠄙􆌑􅋭𘓏񎿎򫾣󰟱𴅛񳓩𪸂򲄣񕽐𯼆𑿏􏴂􎿰򰟿􏀃񿰃􎿠񒧿󐭰𽈃􉳀𐗾􍀯􏸐򰀰򏠌􎀠󯤆𚥿󤫓􏂰򀓼𐀏򔜏󜽿󿔀𞿰🴁𒀩񰘌􇀿񿼺𑂰🧾𘀿󟰀􍀰񡏺􉀐󮴔𜁐򯴄􃂐𐏽􌁰𞯿􏿕󰄀𕽰򿿵􏁃񐄈𔾾򯸃𑿠𐨂􍾠𿍋􋿟򿰁򼅏󿼏𔂀򰋻𑃀󏇻𗀿󰔀𔽢򯿺𔁂󯯿𓁟󯛺𓓋򠏧􌾀񟏻𓿐🴈𐽠򠀈􊾯񀠁񰾁󐐃𮿯󃇷𕾿򀃺􏃲񟰁𓿐󉨭􎃐󼨃𿽟󯻰􃀏򐣺񜦲𰛽􆁟򰳮𘾀𠇀𝽯򟳾𙍀𠋻􇿿񏫽􎀡񿗿󭁏񟷮𘗰򰋻􏀊񐼐􅿰𱋺𔁐򏭆􆃟􏼋􉽐򀆗𕂟򯨋𔃰񡏺􇼏򿠄􍻰򠄉􇂐𡀓􌋟󐀍􇹿󞀐􄀏󀏼􃾏򡙂􍂟򐅜􇀰𐇾𐿿󛔈􃿐􏤚􇀟􁀊𝀱󿟩𠸟񿗼󩶀򐦘󮺍𯘓𬸡󾠦𦂰󮶏􈷮򿇷𸹎𑃧񖿀򔘔𑮠􂃣􍀏􋎯𔍠򁼟𓄞򁫵󔙀󞯬􌂯򬋸􉾱򿟧􊊯􏛽􉾋󯤑𰀜󩐊􎻿􎛷񔽑񐏟𿿏𱘂􊯑𰸄𹆞𯷯􈭠򡼓𢆁򍟤󹁐񡼃􍅏򛬊􆋞򟰽𦂎󑗶𷎰󒿷􌀬󾛾𥁏𐌉򙱀򲐚󰯎󑠍􎸮򑓹󣗀񟣽𔿰򠀀􎿠󏤄𕀏􏴁𕽯􀬊𓈾󀌕􏁯񟼒􍾀刃􊂀𯼃􎀓󦫿𓿛󰈦󎀯񰓻􏿐𿨼󀋏󰀇𔁰񏧽𡿰𡌃􇀟􏧻򅁐𿴁􏿰񀛿𑁀񿳙𒾿򰌉񙂟󰣽𘍠񀏻𒿀񠔍𑿿󼣼􋿿󀓾􎀰򂗿𑁿󯼃􂀐񟧾􃀠𠇼񋾐𐛾􏴯󿤁񜿀񰗶􆿟󿴅􆾟󰯷𐿯򫓼𒿠񓌅􎀠񏴂𔿼𫜝󶂱񑜮񄋏󲨹𧱃񟛼񔅜󿃮􃆣򉇪󷋐𱘜𜅽񠬀𖊳𮚣𳈐񡇿𭯠񈄒𵶒񒌡𥅀󰫻𘩅񽗳󻀤򮏸󹂓🸆􉽐񂄣𞸬󯸻𓛁󞸑񱈮򭨗񙉂󁯾񄂴𛳵񊉰򲩗񓋯󎫽񁋰񀤊󇍂򂘓񌵐󾨁򼻰񰘒񶑠􀔁𨍑񱋨𜃢􁬂𩲠񼑢󕹣𡓚𮻩񏤓󼏡󄓡𠔿󾫞򾾤󐛱􏅋񳓭𦸣񁸫𼽱􀏽􏁐񠄄𓼯󿏼𒀚񿷺𛁏󞗿𣈰񙰇􋺐𿫾𗀀𐐏󬀯󠧼𐆲󯤁𖔟񱩇􌀏򟸀𒿟󼨵񵂐񐏾􍽐򯸔𘿑𿼎􍂀𐬙􌿯􏯾𔁯򰌃𗾠񹣾􆀯򰀙􂀟򠃹򡃯򯬈􌽰񯜂􌁳󀤃𛃐򿰃􇀍󿫻􎿏󯼑𑿿򰇹𒿀񿟥𓀏񿰄𠁀󟼅𖿿򰝚𖊠񐟹􃁏󰋾􏻰񏰍􏿝􏈇𒀐𿴂𒓢򟧾𑁐𯷹𔄟󡋷𙃯򐏯𗀁𠏱𔽬񣗿󴿿򵫶􀀯󠌂𓽔󀯰𖀏󁘙􉽀򩿸𷐐񠟿𒿟􀜁񍓞򐜃􀾿񐛶𗼯𿮦􅾀󰠊𙂏󯇹􏁿򐘇𙃟🯹񌾯񏠍􈹐󟧺𘿔򯯿􋁀򠯽􉂿󠀖􏽀񿜆􄂯񠯗𐿿򿏮􊾟򞿳􉾠𩖶𓿟𯯳𗂉󎣺􎬰򯿰𘤿񢴃􄂀񏣶𖃠򟀋􌄯􀋖🁐𿳸𘀐🜨𮠽񒠐􂊮򡘉󞊭򤃹󫌂񜃞􅺝󢖦󗅿󐓡󖳞򑿾𠺒󂮦𮼮󬳤󯌐𿋮🲁󒼩󽒎󎴍񐁫󳧩𣴑𠳠􏴟񬮳𷆏󐀎𛢍񁛪𝼠𑿡􄺞򯒤𨼡񰷱􌿻񨲻󶅞񀫏󾺑󏋬􁃴򽛴􋸎𯜮􂊁󠔈𢐌񜣢𵔯򀷦𞅡𐔒𴉁󄤿𛾿􀮈𲺟󪣥򺴱򜄟󤲷󁶶𒁟󞗫򀪐򑨣󋳿󍏝𐅮󏰡󈳠񠄁􏀟􀄂𐀐񏓾􍀟􈤆􏀠񿦦𑯍򠀪𐀝刁𐁿󰀁􌑯􏰃􊀝񠬁􍀎񰌥􌀰𯳽𑀀𐒩󻱀񀄂𐾀𐄃􊿯􌿻􍁟󰏽󤀏󠈂𑿟􀋿𑁟󿶘𓁀🨉񬿯􏴂􏌀刃𕿿󠀈􎿿󾳾𔿀𠄁𒀏󽛾􍿠𠘁􍿰񀇽𖀀𠀆􈀰𯸀𓱏򟰀𧀏󟸁񗀂򯰆𓿯󀛾𑿰񛔀𒿿􀤂𑿿􀄅𑿼𜡌􉿰񯇏𰻼󮘇𧓠񣨓󅊒󅠇𨁿񄺜􃒏񞤓󧌱𣋮𦽙󊃑󜅛򁟺􃊒񽡈􂯤󏨑󹹾󑈙󵱑򬈹𰼠񐋗󰆏􏰀񞽒񁃭𘀜𐈫𤄮󾚮􆄳𰟐𕦒񊣳􌟳𡤨𢁴𐯦􌌀򰸋𒑮򐔒󻅿򯻻􌺯𰗥񘰠򢓲󵴂𭯤𔎮􀐖󠃫񝌋𭌡򪔵𼁟𝾸􄊜􀯢𱇑񣻧𓅾򠖹󃾟󿻫𧾞򰟽𔋑򰖜􄉘𬼧𣼲򾠑𛴃𝹅􉶻􂯁󮽾󊸡󇦑񿼄󲰜󮠡𚃾򒴬񑇏񞣖󳧼󰋶􆀼򤓻𻺴򟏬𛐏􏉀򲄽񑈈󵀝񟏨󎉾󿜈𠂘𭤾󸂾󠄡󳼮󮯴򹅾􏤊󻿿󻇒󎺡񝼍񑺮򒋫􁼐󕧖􇼢񍿼񀿂񡬈𚄔򌋊󳉣󿜋󶃠򁐊𢉒𑣂񏂿󠀈󑉮🳘󴩭񑻟𲡬􇐠󈁏􏟡󻙡𠐔𳮰򏫒󬿑򎫹𳀌񰓸􏀐𠋽􎿠𐌇𔀀🽐𘀟󯻿󮀣𞏿񂿰𔷿􏀟􀀁􏿋󏼁􋀠𓗣𒀀𑠅𰬠𿼃𐀀𐄄򣃢󿳾􍀐𐋿𑻿󰆲𑿠𿴀􈹀𠈀𐀿󿼁𗀀𠏻󤀀񀀂𐵐򠄄𐀿󏨃𓿰𠓾𔾿􏲴􎿯򿳿𑾐񯻶𑀠𠏾𑾯􀀊􏀏􀋿𓸰𠀆𑿪򏷵𐱯􏸄𐋿􂛿𐁀񟼅􉀰𰟼𑾿􀊻𕿠𐃿𓿠𾂕񚼯񰓲󠈏𼣥𖈥񀀺𣿢󂥙𔃱󿎅񄼼🋩𲵣𑄬󾅯񩶜󢳁󛔘𦽒򢣟򺽨򫿸𢺿𾬑𪷻񭧞񇇟𰔀󩷱񮰁𐵿񑼏󼁟􉨁𷅑򎿩󀽑𓌃󡁟򲎣􅿇􀨖𵄰򳿨󰀳𠌊𦿤򞸋𝒱󟧾𐾎򞔅󶋬𠘦􀸼􂋜󰿳򾴁𦳱񬋒𛅓񁣄񈋐񚻞󋽲򺴋򔈱󱜺󺀁𿈃󆮯򠋼󺺿򎨆􍁂󑰅񎣿񮼂􇌿򰰵󪿀󯛔𰃱򸌃𦽯󐓎𙳓𰻄􎃻򀛧󫂑𐟶𜒐񿘏𭍲󛘊󟵚󓆣󂸰󢣞𕾏󿪕񑂒񴜁􍈀񂯽􁺀򿕃𽁐񌻏򝄣𿬦𰹑񡴌󴈡򏪸𕂮􁛿򝱿𿛺𱢂򐸐󲀮񰐇𬿡򝓻𦺑򯼍􁾟􋷶𻆀񡐗𶿯򿈈𼿍򞜌󬄠򟟾𖩮񮌈񏁯􎷱񦅒񰼭𗇾򞼷𓀅񰓻󞻰󻤁𻆎󃏶𓃄񰘣񳀐󼣣󼾐𰠀𤎏򐸷󄹿󡔔𺦎򌈞𫅡󝼥󦺢񱫬𜿾😵𣀟𮲰󸻡󃳳𻀏񢌂򏋡𯰊𹰡򋄃𢵿񯧉𐶡򂙉󕍟󐸌𽾤񯣡𭸾񠘃𓀏􎬛𙰟񿒻􄔈󏛗󾅴򻴄𶼯𐼢󷁭󀖻󥼿󟤜񅆟򡼡󶅓񂨿🻒񯃹􃳏󭜏𐃲񫤗􏁐򜣥󶂄󠇘󯟰󠣴𽺿󿬧𻁮򞬮𲁋󁔒𔀴𠗤󦾾񠷾򠼟󠠃󹁑񂟾􇃮𠴁󺁪򏷷𣅄𮷴𳽠𴨓􉂠񐌑𒾐󐜃󲿏򠔈􏾫򀨇𦁁󺇭𦄐񰴇𠁀񛬤󛿿󰬁𞼿򐔌𦁏󡔂𞆯󱯇𝀑񰰊𔀰񡸄𨿠񜯾𣁑񰾟𢿀򯤊򨀐󏠋𥾯󰜈􎀰𑛽𙁠󂀃𞃉򐘇𞽁󯿨􅆯󰋿𐽯􂦲𒿰񠠀񘄡򰳾􄽟򯙅𨯐򠄥􋀀𠤘𕀂𐃽𢁁𢄒􂂏񰓷𷀼񰜓􋁐񏏿𚁰񡠙𖆱򟺖􈁟񀜉󑁠󺫽񾿰񪤀𦀁􀏰􌾴𠌅𛾟󛦺􃿀񕏆򺯏󐜢𔃯򎗴󁖵񐰂􌁐򑻯􋁿򀧯󵁯񯬖󼽯𠧺󷾐󐟋𗼰𰰂󑀰񡌉𔉠𡗱󷇞󠼑𓁠󐈏󨃀򾔯𐼯򀷿􊽞􀎧𘼟񀋱󾾯󞄜􂆏󠼊􅌿򀐒􏁬񏄈𘅐򑜂𘮌󨛷𯂰𰀆𙿀󾳳𔽱𰸞𕃟򀃼𙂐𮣫􊍁򟑅򦟸󓍓򏑀󴤌򿔔񽬻𶦞򅓙񚠔򌲾𵼐񲼪􅈥񠤸񈤰󝘁񄌣𒇃񚊄񹅍𞈷򝥢򏟰񯝁𮟰𢤱𥭉󽸫𞕭􃕿􈐀𑂁𓃟𐠍򽋆򊻛󝏿򽑭􈸮𮀄󴔡𢐧𓖛𑵘񥆳򊼁󉹳񭀈򮌨𫉇󿉏򰊁󷐀񏵿􊹷󑘭󒿔𿃥򌯊󇾪󾟿𾧜󻓎񈟞񗓶𯁊􀆵򔞦򎎨𢰄񄯴򖁮󡹡򗾁򿱯􁔋𗾏񿬃𕿏𯗰𔂠򁟵𙃐񰏫􈑺򀸆􍾅򏻹􈾐񏰄𞽿򀫺􄿂󼜅􎀿𐵕𨽟𿄄𙿀򯔡𡌠򏯾𒁯󟰄𘀰񓄇􍀟󐋾򭾏􀐋􉽀򯜆􇁟򿗩􈿏򡋭󛀟󯨃􅄯򠏸𔃠򟷻𖾡񪗼𗁀󰗲𘻰񅸂􎂏񾜀󾁁񯓿􂽰񯌇𳁀񯸀􌔯𐄂񸾏񐨎򶁋򀰌𖼏󠸒􈿾󾤆􋁀񁋻𗀀𯸉𗀚񚏭󾁐񯬙􏅀񰌕𝄿󿨄񝿠񿤀𛎀𑗕􎣐򏼾􉾰𱨁𑀑򀃶􌿟󏳜🂏􀌮𝫑𐐌𝂰󠗵𑨒񨘊𖀏󀬐𡿿𿰈󹅠𠘌𔅠򀴂𗃏򐗻􋄯󠣽􎳐󑠃𕂼񏰂􊿐򟀋🾀򐈈𛾀𰇰𛁀񟴏𛽡񯼋󢃠򟜉􈿐񐐈𘾏󰓽𗁌򏴆𙂰򋌠􋀺🔂􊾜򐽇𝃰󯻾𛅰񰜉𔀀🸊󣿰󏼀􎀯󰒖󞽏񀐁􌇯󱄂𓆁񁐈􊀿񟤀􍀱𒴀󇫯􁠆􍏟򐄂𧀀𠔎􂾿󐏹􋱝𠜂𑥰񭵆􏆰񐨇𑽯򘧱󚃀󠛾􏅰𠈘􏂰򐰈𖂀򰾰🾿􀳻𔁟󠣾𙾯򬸊𠀰𰿑􄀯󟼉󋁱򟐅𘄐򯬂𒾡򀜅𐆀󏠐􊁞󀤇􉀟󯷴𐿿󟼅𑿀򀜲𠁐𐨎𻆟񰀵􇂿􏴸🁑𡨆𛿀𐸍𐁠󿯺𒂀󠔌􏿀𐋾𚾻򯷳􍿟򠴊𗂟󱜎𙀿򠘁𘾠񀈋󤿳򾃾󉀾􏓿􉀰򯸍𛅏򠄃𖁰򻺹𝁯󞣻𨨠򐻷𖂀𐇸󄴳󠴌🁿򐨐🈯󰦹􉂯󰬒𐄯󠈂􌂐򏠂𢿁񟸒𿁰􀠌𖽁򡃻𓂞𰐏􎿰񐠎􂃀𠎈🁿󿬋􉃰򀠣𗀟򰜃􇿟󠷶𕂯󠀌𤡱񠘉𔂚󏸎𒽿񯸁𙺰󬄉𾃠򠐌𘄀񐕈􈂐񠳪𔂐𿴇𚀰񤪲􅺯􏷻𠂠󀬀𝂐򟷹𖓰򿴂􊿨󀃼򶿈𠓰򨿯򰐉􎃠򡫄􊀰񠜋𯴠󰃻󼿮񊰇𒿐򐨄𐿾𑛾𛃀󠌈𗅀󟻽𙺐񠣻𚄰񡇼𕂯򐄅􈀁󿰕𑅒𰘒𙂰񛀜𝾠񐤆𐃏􀐅􊃟񀰂􏸐􀟽􊃟򀨂🫱𐇹𚀯񰨁𢀏􀯼𑃀󢘀𖂐񠯽𓄠񑏴􇀠򵨌񀀢򱇾𑄰򰰇𘼿󠰅𝈯􀠃􏁐󐄄򷾠񰤇􋽐𠘇󼂀𱄃𘀰󢸤𬅀򑔽𛑑𡄢􍁑􏛳􍆑񀌅𙘐򎠙𜁀𫼉𛃎󀷖𴿮񐤉𤂿񏣂򽹯󢷹􆾐򟧺𥿝󢘠񁽰񞯨𩿀𰘧𛽰󡨀񀿐񑘝𞀏񞼔𘾡𐋑𠙀𮤋􍅀󿓢𠁏񃔊􈷠񠀜𛇟𔌁􎂀񫿦𞁏󡨚𝀁🯽򺽏󱟲𔂝򞘂񎂟񯃺𶹱񠐜􊊀𯄁󺃑򢛹𛀟񰘅􊾏򰳾𔁡񼗽􎀀񟸌􎀟򀀇󽂀񐈅򆂰񯐇􎽰򔼔􎁀𠈚𔽿󁃹􌿰🸃􏾀򀟘󤀟񰴥􌹥𰤄𔃠🼂𖷚󠠋𕁐򠳼𤁎񐓿𯼀󠠀􎀣󏨁𒾿􏼁􍁐𠬄𖐏󯄅􏃡󰛻𗿐𓘀𙿰񠧼􎼿򯳵􋿠分􉂐򐛾𰂯򿰁􍀠񰐄􊀏񯠁𐿝񟰁􍿏򁼃􏿮􀏿􆂀􏶠𒾿󟯵􊽰񟯶󬿐񠌂󴼀󀃼𒂯󯺫򿌟񝏩𻄠򺛷𶸱󌛧󾼐򀻟𜀿􌜗𕍠񄃽𖪯𡟽𖃑񍨬򒃨𡋡􈮰򯲠𦆀󐔀񁃮𐋱􄎎򘑂􃸝񟿘𶃎񟰟刞򍼗𧅢򝴓󜁜𠳬󺃿񎤓􊎝𹌃󮻳𤬡󄄓𐋱􁄎𭻺𬾟󺰝􁫴󎜀􅳾􌸟𣅄򰫷𗕠򠜵𔅿𒳕􇛕𵨯񝾟񮧺𻴋𐛱𔺯󴶫𔿟󲑛󡅄񯨥􌌌􀗕𧻡񢳴󾍀񾿬􌋄󿴯􉀀򏯽􊀟󰫵𓁯􀉖􊀀𠌈􉀀𤇿󾀠𡇾􂿟󀄁𐁁󰈂􋿀𲄆𑿁񃳾񇹯􀰂𗀏刟񮥞񿼄􎿠򰃯𑾠𐄛􊀐𠃿􎓀𐄃􎿠𠃽𘾰񠌂󱀯󀐃𑭠𐈀𔀁򀘐􏿠𿼁𤀐𐸇𕁿󡃾􏀰𐂳􇀠𠄄􎀀𰛾𐽰񠇿􎈟񠃿𐀏刌􎏯􀀁󺱿򰌆􍿯򯤇􆁯󠇠𒂰񟻴􋿿􀄀𐁟􎯈𤓿󯙅󘁞􃰞󼃐󠘈􁪍𐯥􆀽𱲭򾁉󰄒󿼐󂈅𠃏𻸎󹊱񳌀𴩟򍿷𧇢󉬍􄆁񑸡𪷠򱐡󫾯𣜅𘲱󴋕񄱎󯻪􅻾񼃵􇹁񟋥𪁏񬯧𞮃󱄡􆊎񉋑󽾡󏊡󬁐𝼆􀽱󑐄𐾢􀿽􋇏𠔙𑴰󮵎񁎏󱧻񈿿󲗯𐏐򬄷󼃭񟻡𧣀𫤘𜿴񝟯򰿓񯴌􊂒𠐅𾮏򏘎𑑢񝴟𰾰򀀒񒄎򯘊􉁁񐓼𛼱󿻷𔽱򲏖𓿏󟋛􅷑󾮕𙾘񠧬􅀎󰫿𛁠򐛽󹿱𫿧􎽏񰣏񂻂𿼄𖽟􏄕􀤠򯰏𐀏񢨃𬄿󡠪𖾟񰄁󼇀񰷴𒻐􁄐𕂠𰡅𙂐񯫵򱂟򰏺𑉁򀣾􆺟򠼒𙿰򟼃𥾲򁐅𒿁򤄅𚀑񡠠𐼯񯃱𱃰𡟾𾇿𐷺𐁡𠷼񜁐󡼩񝇛򯨇𓿐򯏯𩀰󘸓􉀟򅏷􍼐񝳩􅿬򼣷𩂟򐇷𓂽󐧾􅿡𠬈򨈁󿯵𜆁񋓑􍷰򠗹􅂀򱇽􍁐򌌔􏽟񠧳󹂑𑒒􄡜񟷱𗀰򠔈􋐑񔛵𨼰񑀈􍿏󿿲󓄡󏘄𡻨𠔛𔈀񿔢𒿱󲃵􌨀򀻼𑀫􎧴􉱝󏛶􆿏󐷾􁽰򀟨򧼰𮠎𘀰򠧴𛽿󁟦򿻯𿛱𑆠򰈉𐿪𞰃𜻀𲿭􅁄򀈔􂺫𝓠𣃟򠴁󾃯𠟪󍿿󝿯󍹏򏿲𥁏񟤫𪀏򟰁􏁠񯴆􎻠򰈇􋿱򐄇􋾯󳏽񐑿󢜆􍴿󀇿𗁐𿿸񀾰񠔂􌆍񯼅𒮯󵵑𒿞􀃺𔿏󲿒􀁰񟛼􊁟󀃭𔀫񰃽􈁁𠀲𚾐񀠂􉀰𐐄􏿀򜇺𑀿󰡋􄂀񐏷򱼿􀃼􍾐򐸈􍿯򟫸𔀀񟯾􎀜򠀀𔂏򯳳􌾀󏷾􍿯􀋭𔾿󐀁󧿐򏽹𓿏􀨓𖘰򟟾􌁐񿼉𔿉󰗾𚀢󟳼􎿠򐌄𓼀󱗠𔀏񰯿􃿏󱘂􃾑򯪘🀒򯧙񬁤񹠋򭉟󲿯𙁠󀠡􏅓𞻚𓼟󱨩𗽀󼐊󙐿򐔓󙿀񠃵򗢍򠷰􏿐𰟶𩃰򿓏󽄏󯄇􍥟󁄐𝾏􀏳𝄿􁄃񫁯񏫾𼳞񀤋𘾭񞜁􀾂񽻺󪽐󐴨􌿯󯣽𧿰󯚶􍼟򯌁󺼟󲀀􌃠򀳶􀐿񟰂󾿚򱐐􌐿򀋟􂫾󏣾􈸀񠿳􉁿󡐪􌺟􏯸𮀏𠀋􍿟𡗑𖲠𐈁𘃮򞓾􃃯򝼃𗈀󀄕󁶞𐜃񏅯񳈇񇾿񯻸􌃯򎯰􀀏𾴆𮮟񀧮󰾣񔧬𡀠􀛺𚂱􎛕𗼁򿫾􂿑򟴀􈡎󀤇􂽏𪈉􍀀򐋣𑂠󰼈𡁣򀇳𐄐񌋯􇅯󱫤󾀀񠈋􏂟󠴂𞃀𰗽𛀀񠋹􃿀񿀋􎿿🛵􊁏򡈇𑄏򸰂􍿰񏢣𐽯񀃴𑂾󻿮󵂞񯼋􌻠񯟸𥤰񠘆􊯡󱃾􏀟󮿔􍆞󐠊􎾑𑋉𝻁񏴌󨽿󽇡􆂰񍓀𓻭򀋬🁌񰸎􏽯󿫨􁃀󂀏􎿘񬬌􌂡򞏍𑄰􀈼𛾿󎭇򔆮􏗪𬾡񏠢𦾰񡘡􎁝򰧼򕃿񏠂𔂐򏧠􆅞󎮸𣻰𢣷򭁿񁬙􇐯񟛮􏅽󰄙𔿾󹐇􍽮􎸂𝊐񲷿𖄐𲔅𣹑󐐏𐿰񠔉󭽰񡣷􄮀𮏳񜄡𱠞𡼹󐔨𣸱񑰜𘾾򮬀􁅏򋈛􍿠񀘅􇻒񤯳𰁯􃻰𮵜񯀉𜻱񰀅񞇐񌰰󹃿񋖉𚁁򀖴􊂞򍼅𓀁𫄋󪄠򰶴򿽾򝾐𝲐񑣭􎹐𡣤𧏂󄧧𯏑񰗹𤃿󾌋򢿟򞻼𡽛󎃱𕅀񯨉𓅠񾘋𠁐򁣶􆋳񞋶𠅒𒸉󫅐𵀑􌀟򰀒򡅏𰇾􃄏󡿹񋿯򀸃𐻀񡋬𣀐񾜢󯽭򟜕𔻠񨷾󓻐򀟟􈷤񏟈𰆐񰀁󾁐󀳾󭀟񠛳󱆰񽬂𬀠񠖑򒼠􏬀􆻠񮸊􆇀򏴖𕄔񢠦𑾯􄸡񎈠󑗶𔦟񿧵𓅐񠤗􂿿񡜛𘫜򏠑𖇰򛌆𬿱󏬀𚿰񋡕𤿐󠜅𝁏𿸚􊼢􀤳􇿰𮬹􎀿򡸓􈈡򠤨󣅐򜬘𡾠𠿮󸅀񼿶􀾏񿻵􊂯򏐈𠿈񏠄󩂿񡋼𢿚󠐅𠽭🀠𐼁񠬟󿄏󠕈􄿑򟌒􂂝򰠬𢼏򠆒󳦟򯜁𷁠𑣸🀊𿓺􋽯𐿿𑻱󞯰𒂓𠃾􇾏󯨀􎁯󿤕𓾏󯷗𕾱񟿸𜾒񽓿𹁠𽃼𔀿񰌁𑽝񯳼𐿟򝜉􎃯񾴅𣀿񰨅􆾐𠀀񃭯񏼋􇿟󐧰𔄯󯻦𖾿񰛻􄨯򰈃𐽿򯄉􌀿𰓯󘀰󏸉󽅐񿿻𑿀򠜆𒾯󰯿𜂀𐔶𖁯򐀆𕽠򀖒𐀏󐌊𓿯󟴄𐾰򀌄𒗐򟻼𑂑򯼋􎀠刈􅙏􄣹􅂠𰔈𒾐񰅚𑀿󐗪𙿏󐌂􄂀𳺄𑽠񟗳𞿟􀫵𞁀񡈁𣽳𑜋􇄝󁰣􈂒򰜒󎀐񀓿𜁿􁁐𐸏􀰒򳈀򡐔񖅜􏌂􇀰󠣾􈁟񳝅􍅯󿫹𐺟򑬃󫧑񣄈𕽏󙗸𤾰􏸋𪇰񲋷𥿠𑘈𒂏􁇫𨿌𮽜𒺐𠐊𑾼󰘐𚯠򿋨󿼠񾼉􃆏򟼃𑲏񡟾󳂐񀧳𚃰󒛗􋂿񠰎󲹯􍰀􅻐񸟖􋅐򠬬􌺀󞔈𕦏򏘆􄦐󯠁󰈏󯣿󚽯򡀀𔿿𿼇𕁠񏳳𖿰𑛮𐾯󐌸𐡎􀊝􉿛𰄁􎾀񀌅𛊰񀛹𕀠񂤂􎀔󠮿󼿟񏼂𖀯󿤘򷾟򟌈􌿿񯟸𓾠𥰌􉁏򠔍𾂿󟔄𐂐󏫯􎾟񐨽𑁏󏠐􄼠𿴃𑍟󟛿𔀿򰇾􎁠񜋽􈁰񀃴𞿰𜏹𗁯󯧻𒀯󏯿𔀿򿴂􂼰𰠆􎄀򟐀򽾐𠤄󃿝󠜓􆁐񟸆𒁠󈼀􏿯򫔆􆀰洖􌿲򝔴󺹎𑭤𞺼󡏍򑭻򴗺􌟿񢤱򵭾򣳘𑼡򠥥󫁠򎋽𨲎򃰘򣩁󍪿򇊩󜌲􎰟򞶼󿯇􈄱􈯄𵊴񽊸𯔄𑳲𼔹򿉈𢇷󡆓񿟲𼻁򼉋񑅂𳝿􏤇􎛲󥷳𛼋𙪱󚛵𰿸𮯔񃂘𮑨𚰸𯟑񨾎􍧢𼨲𭬞􆂑񚀰𓏝򋑈򻒺򿈆𗠟񾙕􉎺􀐠󿦐􍌈􎋫󎇑򓕤𖝊񙲯􍽜񌆜󠣺𘰏񒧘򒇑󲼫򑃍󭤓󃋎󌳨󰽀󍠏񙺝񡈴󎓒򓸈𽦰񻘣𵓥󟔮󉿝􀬎𗢚󌌺𠛓򢋝𺿛񢯗󳱽󺍞򸮤񳁀🼒񤴌󾆯򞴋𓺙򜷪𸎮󰿿򻅁󎛺𨅂񤴝𶇻𝊙񅅒𠹨𨃌􀯫󲺌􈣓𫁲𿔬𤑻󷸟􀀸𠫐񎽺񠴬𡲞󑰩󫄃򏠛󌷰𛟔󛳆񮋚𷦰񽥃𕇂󚬊󜀒󿗣򳾜񑀿񙅻򰳌򤆩񀨾󗧈𯔢󯻠󯌞𼱠򰴈𳈀򿠨󘽳򬼀󥾮򜰝𖽀򚇴𜵟𝗳􃹠񰯣󵿐񬋑𔿯󔧛􉃯񒴆񖽀流􅭜󠣑򿀰𰃻󿃔󀡬󾃡򏯿􍯢𐄃𣺹󰜈􂇾󟘠𺿰񱗻𫣏󾨚🿂񀣡𒂡𰘊􊀞𿤚𜁀𝗰󳀠򿎘𐿑򎔓􋿡񰳾􍹟򯠪𺏌𐨊𡀃󞤚􅲀򏃑🭿󙨩󝁏򠏵𕀎󑨫𡿎󝭊󽁀񯟲􉃍󏨟􎁾򮴔􆇒򬔇𥺓𑨎􄃽񟜹󝁪񯣬󊇣𿘅񱼰𝳰󩼾󞜟𜸾󿤁񂯠񐟲񘳎񂼃𭽴󿐀􊿁󰙁𕴊󯳸𖽯𒩅𚦮󰜙􉀐񵈤􎁑򏚡𝁠𱫿􍉍򏼆𥽀󻨂􇈀򠈪𔸀𰜋𕃀򀃠𒋐򀔅󤾎🨅􃎿󏨕󵄏󟔚𣁯􎳸􎊡󰯍𙿐򐆯􄇯򬈄􊵁𝌉󳈜𠟳𜻠򎫥𭮑񿗬󭅮􀘈􈾟󐷜򭊑𑸑𦕣񝶜񇹛􀶁񧰑𫐳󥧠󭰐󂻮󐌾򧸣𿫱򠛒􎯴򇇫󮸌𤈜򏴁􃾑𗽉󋊍🟜񶹒𞭺󨆀𳜺󘛐񠸃򧿑񽨵􆵁񿂁󊩯񟃰򏸭򥼋񐿶򈛃𒏠󑼷񚇄񯟛񒶁󱫸󝢍񝧩񶽷󌚹􍾣񫧕򖱯򰸕𖺀񙤥񭁑􍤡𻁿񗾃񄍞󏈱𬲠񉃊𔼧􎣆󴁸򮚲𕸞񉽦򈅤󱣕񢿞󰘑𠆎𰪵񃂼󳿕󎂋񎏛󮑡񰳏🮃񭚼񒴀򍀀󹽫􏂉󩏡𒟻𙶏􃀝𵅰󝤁𜇱񢢩򏀚򜃖𰎌𡧿󀬯񿰬􌉥򝔦𕵟򑗹𾭍򮣫񶌿󰃚򠺃𢋡􍀀𠄂󾶏󟀎𓴞򱐡􎪉𞜓𚋏񽿝𠼮𽎟𕾓񢐁󩁝󱯿𖼡򛈋񏴯􀕃𦼲󎐌󰎲𿷪󔿐𮫪𕉠򳃼􌺒󟴸𨳒򣂮􉖰񞏸󷅻򲘇𙄟󂜼򷍰󁤉𕼍󀶏󌿡󁄔񄄭󙜚󪳏𸘨󍂵񲦴򰂾񚯉󐤿󛖚󿅯􎶆򅎮򿥬󁴯𐛼𳧄𯫸𖀧𲔉𿲏񍝩󭅿򥑐𙄳􁮶񚁢򀂁𔈖񳳿󓄽򘡖򰻟񾥾󷶥𰴷󻚘𵛺񏂑򣲾𤔿񮙎񃈁񯏉򑯼򞝶𒟛𛻽􇔛򮎁󯾔󁯿􄅉󒥥􃎝񡐣𙾇򈄚𺺎󢔝𖁉񼿹󿛝󜋂𡵮񻤒𠴹򧡿𬐼򝕗􏸿󲌎𙹁𻨧🴱𬮽𠭞𽿡񔊠󍌖󃏍񛯀󣂜򯧳󴯡񾗏򔅢򥌂󫀡󡸜𥃮񰐋𹅂򴌢𑩋󌼩􀆡򰚨󊼏񲬁򥌝􁸇󥾁򏌤󈷞󾶹񖽿󮮨􊀢񝿸𕂐񐗪󪼝򠰄𳼁񂗴򯁏󀌊𼼻󝸎􁷭𹸋􊎂𡮆🵑򀨂𑃻𱬅󜿰󄟽󿋍󐃞񌌿󿎾𓏎񮰀𱂛񠫹󸳯󳤟󘷳𨏾񱂽󿋞𪯲𰒓𡀂񳰟񇂁󰜋􄸀󱒱􆻟񏃺􉄔񜟵𪺟򒸅󵋼𰥐󠽳󯕍󉂞🼏򻽿򞳸󭉯񐧝􋺮򰈌󖄟򟗢󽹚𓴋𮶥򾟨􏿑𪱁𔵚𠔁󾎎󱴾𛵮򰴢􊺏􏠷𘂡񟒍􏈏񐬈􊍯򿴅𳻀󭸮􂇡񀤼𗹯򠗭􁀏􏯭󸮁񏜏󰻰򐋵􊲎񿬟􁾟󞸐𶿐򽏰􏊁󓻛􍁀􏡍􆍯𩄁󷯱𙘏񗍽򲓟𙺠􏓢𷮡򏫸􈹟󿤈𙽀򱓌𸡟񹓰𠷿􀼺𴀃刈𹂐򥧼𦻃􆛢􇮢􏘪򑂿񯏔󴓠񚇺𢹠📾𐃨񝇾𦆩󏚅򚄐𯼽𒸎񟺨𼶰􁯮񂽀𑃜󴏐𱨢􌆲񀴖򾵎󁏰𜡀񏯭󾇯𰌒􍂒🗢񙐁󟸁󗦱򁌈􎸯򡯼𓾠󛠐􉂎񑲞􈼰󘰋𗸡􁠈􌿿󿯪􎂐򐷰򾅰񰠟𵀟󞬐􏿵𲜑񈹚𰼪𹂀􏌜𠀰𣧿𶄀󫫑𞁀񐰈󼈫󧴫𚺰񮿣󻩣􀮰𾮑󓃬񨛓򍿬󣷡󲍡􋰍򑡨􍉏񓈟󱹽񴼆􈼳򱠃􇿱򟟃𲘎򁣀񘩯𯋳󙕶󗐧􌸰󲘜󺏩𮀃𽹡𜻑󀷡󽈔󢃳򎌉𶩟򰔗󬂲󿰄􈹎󎥕􈁟򫿜󖋟񿣙󵿏󞽓񠲮𡘼󫹋𽗡𘺡򏋿󩾣󿘆𙈍󟐫􃶭񽼈𚃟񦺦򻽰񱨉􇀇򮱋󍩭򀛦󥃼󂄊󗾣𯃽󚹁򯐂𶺑𞟄򟿠󠗼􃿠񏐦􉇁𡃽􌁸起󳿀񓧭𹔐󓼅􊵟򡀗𫀰𰔗󢅐󟫳􀴞񀘎􄸾􍃽𓉞񀨌􍾿񚯃򬅀򟯽􆃑򏸆󸁨􏯰􆁠󱊹𚀀񠃶󽶏񁣫􁺾󊳹🄟􏺜𱅟򰤀򨇀񀜍􈇐𐣺􃼹𐨑𥽐񰐑􇄓񐓸􂆣󰫳𒅠򿔅𘿟􀚱𣀰󟋸񎋑򿼔󻂑񒃙𦬁𱫹󸅡򀬈𖻝󰗾𕂏񡈂𖿏𐼍𘲣𐔀􏹿򯸆𚿠󱛻󪊠򟄲񌊑񀯼𣀝𮿱󭾀񤴓󸽐𐟽􌁢򾫯𹊲𪶮𓾰􍜤򯇏󰌮𖃐󑌅𪯹𠼟𗾢񠰜🼐񠊜𸈡𐏴𗓏󲬀񓄏󡼃𞂣󁸌􉅣񯰘􊿱򯸏􃇀󭼖􇽯񾤋𧆠򒖝􊽽򡨑𝻯񿺯𓼠􏏷󼅐𰜆🇐񰜕𢐏򀨉𯃒򠏡𐶁𡻷󼦠𨗻𙾑󟯥𼅠񂔱󽾿󑋵􂄡񱀑𙽰򭤆𘀠򀄁𓿰𯟾𗀯򿬇𐕏󏨃𜂀񀋺𓁁丸񜁠򐗹􍿿􀤯𕾠򏠃󍾐䪲󨿣󎿻􏃟񐛻𔁅򆓪􉽰񰋾􎂯󠠄􏐯󠔅𐽏󢇸𘀯򰐈􏀐򿸄𗾫򰏿􌁟񚸁􋿏󰹇𘿀𐀀𚾯😃𓗀󠓼𔾀𿛹􏄏󠄀􈂐񠤂𗿀񀠂𔀐񝰂𔁯􀀪􆽠𱟾𕁯򼳻𫾀󀈈􊿠񿻸𔄿󯟼􎔠𰘂𓽰𿯾󛃀󾴆𒿁񀌋􍻱𱘎𦁀񀨋𖃐򲆃􌩋󯘀􆾢􏀃􍉐񿀇𰰐񁜜𝾡򍰎𠅒񀔚󞾁􀔃𖀿򰊐򣃡𠏵𚇀񰔓𕺿󊼉𥀠򠼕𫁁󟛾􋽰򯤌󼍿򀾱𠅠򾔋򽀐𐜁󮩯𠧽𓿯򏨍𚀯򺔍𨀱𒇫𗽐𝤅􆅀𠏵𙁐𡏼𚂐񰯺󎇯򁌝𖤟򰸆󝀐񰔗򞀜𠤈𢃐򟨖􅀂񸣵􌁿򯳸𣾀򀐁􇃞򾰉󶀐񰃮􏿎򏀌􌹿󡋸𜅏󯣻󿁯񬽡􋵐񰐃􋃯񡼐𑿁򏛮󭼏򿚇􌾱񟊴􅲔󀜙􋩐򟯶𐴰􋠀𖅁𰀒𤅿􀇮𫾏񯀅􈅼󍟻􇾿󿄌􈀡󰼙𒎰򐼄󴐙𯔛𢅡򻷰󭁟󒃫𙰯𐻺𜿾󿗶􋾰򞸅𩁏򾬀􌼰򠌍𡺯󰀣󽷣󾔁􏽠񴯻󯿡񰣦󳀀􏃥󼇿񟘑𔄐𠗿󑿐񁛳󀺯𭼐𜃠𾬛񑇭󏔍𛺿󰐖􌾁򐟚𗼣򿌑𙃮󭬂󰶁𐬋􍷿񐤁𐂐󯷰𙁼򏫿􉃏򠐃𤯮󾈯𛼮󞷴𤁐󟂞򝃀񰷿󾽯𞳪𯽳𞤒􂀀𰳻􀿯񟿯􃾀򐋲𕿾򚫹󳀎򏰫󃃠󑐔𵂑𐼀𤾰𿯻𕄣񟸊𓄰򰐓􎿙𐻼􉂯𯀥𓻰𠀌𐽮򮰘𣾀񏰁󌾡񟾩􋸏󎺸􅳟󡜎󦾐񏬈􍂏򿛫􅁐򁌆󫀱󯬏􃪌𡯰􍄎񈄓𨏲𞐝񖻐򞰫𚂃𾴑󡉓򕋩󾃯􆓣🼐񐻤󿠜󜀻𖀰񂶤􍿜񾃼𘔀򀰏󖼠󰌇󽸎𽳯𜃁񁋃𧾀򁠔󌲢󠔉󨸟񲠃𣽳🟡󧌂𝰚𱴿򿠩𠭟󡧾𔢮󎤓􁂐􏓿󇀡򂜯𔽰𿌓𐻏񰼶􈈒𱧦􊊰󼔔𑼐򌳵𶳞򀀏𐃯𱝀𕸏󏟽𬚝򢴫𱀑𱘏񇼟򹯦𑅾𐺵󠽡򮬾𱅿󼋏𒾐􎸑􂁰񽀋􊁡򏏿􂃟򿠋𖻐񠛁󛼔򀷽􊁐񀧬􍆰򟰵􏁁󀰌񯿎򭿺񛸰󏷱􁀎􏸆􌂂񚻻🻯񿔏𘿡𢠄𑂯𿷾􋀮􌈋􋂐񎼎􈸐񏓨𥼛򐋼𑾀󧇬󻻿񠃼􄄠񠛾𓃾󡌆􅳰󁌉𓽡𑀀󵄯🏹􄵿𐓾􀃀򟸆𜃠𳘍􏿭򰏽𩄠򐘒󼿟񬠅𻀏󿷻􇾀򮜄􀑟򟣱𐋯򐧰󺼀𰔆󝬯󐟵􂽱񯟲󼼀🯶𐀀􉗠􆼐񿞁𗈱󯹍𘾺񰬕𝀿񀧿􋵯򑇺𑀀򒳡𕿒񯴟𶁿􎴇𔿀󏖣𳬏򰀈􉁀򰸄𱿯񍤛􄿯𐿳󞀟򏿫𘂐񠈚𖃯󟰤𓅐򠷴򞈏񀧫􇭑󰔎𔁱𠰎𙿀򋰂𝀡𐜀􇽰󚸇𖾐򟴙󻼾񯛾𲾰🴊򛉏򀣲􉤒񎤂􊁀򡘄􅂸󀃣􈻏񏿧𣁞󠜋𗁏𤘆􁿐񾼁𘿝󏯱񂂐🴈􈷑𯔃􎼡򯫻𧃯񟼇𚨏򠫱𐹐񿳬􈹿󏛽𰀰𛿿󱻯򠌒𷽱򰺵󽯯🇭𣽐񐇫𛠓򺛻􊁟󁓺🂓򐰋󼂏򟤁􈄿񏷭𓿐񎜕𗼰񒜖𫄀𱻵􀾿𭯸𝾲𻓶􏀠𐇹􌿏񟨂򗄀󿣾􅻡𠠅򪅟🴒𣀐񿿫􍻏󿴀𝂐𐓴󿼿󓌅󩾑򟷮􆁁􁎡􋁐򀜊𚃑󏜓󝀟𠷲󪂯񱌉􍀯𿢔𪽠񐀔􁅿󏠋􍂿𐌃𐂀􏈊𜾠򂟲􈣰򌓿􎫰󟟬𥾐󰐍򮁿򟋸𐠑𯗽􉑰򄎸􊼎󞯷􎄯񤮒󲿍󰛳𛻑𯼏𔿚񏷻􋾁򟰻􀷟񟘃􁀾󯯨󿼏󏯽􅁏𱂷𑁐񯠄򿽾󐄆𒾟񟬄􉀞𰈉𚁀󐯱𗁍񐯾𑽢񑤈􍁠񎰑􆾿򎘂𞾿񿧾򢁞󀂜􏄰󿶕𕋀𮜃𝁀񿧽􂅳𰓴𛀉򍿯𤿟򯿼􃒗󏠏𑼠󿌆􄂐𿌎𛽀𡐮𖾐𐴐񆃋𽨁񘀏񜟩𕾰򀓽􋿴񎻽􃂟򳓘𕁿񬈑󛄯򟟷𠁠󟓹򤿜򿤙􏾏𠇭𝸯򮵢𻁠𯛶󩕯򁀈𙁿󏐠𝇠񑈓񠿀񰄔𚈟򏰋𚄰򱛫𡁿󁀊􎺠򒗧􈽐󑃲􂁿򏽆􁀟󠏺𺀟񾸁􈆀𠳸􏻡𰋱𐿯𰟷𑖟򰓹𑺠񆸀𞼎񯘑𨃠񯜘􄄡𐕷𙅀𯸄󽁐𻣝󤀀􏳻𒀐󿠃𧉮󞠇􊢐󡔉􄽪􀯷󂉹򯼂󽼿󟘡𔾯񿶝𛇁󾯾􇼱򮬐񉄩򡈕𨵢𾬜󳾝񊊾𥂁񾄆􈅞񱸏􏱰󿬐𖄠󸻲􌁿󲋽󲿯򟷱𐼄󑐉𑺏󋀓𞇎󬎖𒺰󐫿󿽿񠨀𫁠򭨄𨀎󠘕􈤁񐇮􉷟򯷲𨄟򮿫􇀱􈓆􂄯􂔌􏅐𞃷񒊾𚃜􂏁񮳽𜼢񡰕𚃎򔛾𭆽򐌊􆆿񏿶󷆰򢃶󪿾򿸗𐆮𴻵𡇐򟠵񔃞󠠞𥦉􎤁𛈽򁠊􏄰񀣵󺶩򏛿񆏬󊤍󿰢󲆬𫄀򰃺󿁓򿼜񂀮񁸄󱈁񰔆󑿾󤀒𤀭򽂻񏻓異񆃟󰴛􊺤𢇵𦃰񮃰󪃎򲏥󫷒𝰢𥼽񏞵􀅥򃇠􏁢򡋲󿾐򛯹􄐑񽄉𷽎򠼓𺸀񡴐𫵰񁧛𡾁񭸏򒂅񼫺󆰴򰜈󿐭򮏳𿅹󠧻񋁰𹳲󡌠𧰂𲄀󡣲𔄀𿛩𐾍𮏮𒃮񎼅񖻟񐨅􅑯􊘴󾾰󏢏𔅠򟗿􀿡𹸓𠾿򎶾𩅠򐲵𩼼𡨒𢄯􀰌𑷘񘨗􄁏򟿸𓸂𰴄󻼏񟳶𡼼񠇴􏼯񿳠𚅀𯐃󭋟􍈋𡂺񰘈􎾄󘼒𑂟󯿺𖺮󀄗󏽟񟓾𝽟󰋱񦁱񯫹􋹑𰈇𕀐񯸈󨻤򎸅𪼀񅐎𭁀򿀃𓿣񂄾𝈞󍟿𐻟򿛴򬁑򏴀򯿰􍫴􍽠𿒊󊉡𽿽𑲁󎃦𚴎󐇳𜾒񮠗𵃡􀏵􋹐𘰞󽩾󱫭󬾢𞯄򾇐󀴋𡥎񠨜󔷐󸿯𣃧𡇻𤺰򞌔󝍂𑨊𮻠󯫰𬉘򡜋𠽿񛤲񀉁򐐒𳈏񁠆񧆑󓄈󻽾򁯎󽹮𱯝򓁠򐋺𑅏𒓹𙱚􍐑􉾯񢳿𝽢􎀀𤄮򞅄𩷀򟫽􉂰񯡂񇻟򯋧𷿞􀀕𐭽󏼙𖁮󲄆𓹠񑜚𫕉񁂹𞺭񠘘􃿱𾀅􌇳񂜬𦄯񔨞󏃠񰄱𗈁󞻡񘅍󯘓𠅔񻼴񗄏񴴕𽂟󿴟􇄪򑷫𣄯󝴪𛄐𭇶𭿃󞯻𽼡򯐛񎕮򮨀񌇯󞫗􄻡󰷙􄅒񟔠𜑀𞬙􍻲򀇣𬾐󡈩󶃌񐃑񲋠󲜡𜂄􍃮𑅡𑃫􎾟􂶞𢼑򟋸󾄂򾣤𙁁񯐳󰃐񟜈𖽟򀜖􍑀󂌛𗄳񀻸􌂡񰓬𖿜󾀻𬆀󯸅𢾠򮜆󺇠񡂄𯵾𐓶󷿐񭫽􂸐󠘆񁹱򃴉𯾯󞫭𧃒񰀏􀾜򰠎񠡪񞠇񋴏񯳘𝊏򲻀𚅟󂔑򧽽򠘁󉅾󔀨􁷥𯬛󲉀󞓽𥃑𞤢􉿀𮈖𒷓򠟫𩸯󏳶𮾰񰫹󷄠򑻼󰆓󯼌􊿿􏨍𕁀􀷚𑽯򀗴􈅑󯴠𗮾𮄀𩹮𱣦𕬯򑇿􍾿񤓺󪽡𠓣𪃠򅘨𓇐򡍎󹁰򤋥􆌎񟛲򗊤򐀴󲅓񑬙𳊠𔈃𖎂􂀔𤋢𝯳󲎭󝠗󶅿񰿶𤀐򐛷󨻰񢘖𥇭򿉂𚨒󎀟𞈞󾷾󦁁𯔔􌮏󢇲􃿌󢄬󈻋񐧡񣴁񀬭󿃒󾽋񑭫񏸏󊄿󐯹󫽍񕘡𲀯񐫔󵌰􍴒􈶢𑄌𪻎󾫆󾁟󁓔𜅎򠏚􅽿􎫳𔼋𽒾􃅢󒧲𞾥🌎𑉿󤤇𚉿񬋵󾺏򞇲󼀮󑈆􁀡񐸗𛧎񣃿򣼃򂟶򚾃𱈃󩿡􎳣𯁬󝼉󞿞񩺼𹀟򰀆󲁍󢬄𳃢󟣾􈯴򞔱𙋭񱸣𱜟򭈎𠳐򔿖𚲾񿕀􎿱񟜅􁅣𻰭𺄰񠗄󶀠񡘐񄕍𲣴𬿐򰟹𘳽󐗟𺏡񠛗󹉢🜆񀍰󿟳𬏢񠛪􈫿񰰌󲈌󵔍𕻒򍳽󷽋񣤖􁾰򅇰󵽑񏰰􄄰񰄠𾃡񯴇𐀁𑼍󫊟𑔌󌹿󏟿𴼂󯀇󲁓󢿫𿆠𬨽􁾻񿬑𘃚񢘧𒁟񃟥𽋰񿇦󆺰񏯟𴾯򮻷𧻐񁃐򘂎򏐆􁂀򑋫􎼲񡠄􋻩񒔝𜂰򒀏򑉿󚨄𐼏𰸔𑀐𿨊󋀏񡘓𢏫󰋯𠾮󩮩𯽱򠣻𛶐𠎙󼿯󎨃󿅾񟧿𣃭񾤘𘼠򟎻𕁀񐇮𗽟𐔕􅽯򭼒󽿀𲊈󳅿򀷿򕻰򑈀𡃰󀯺𜼜𯫬𒽿񠘂𝽤𿠊􋽿򟌓𑿁򑃦􈂱񁊱󤂠󀜙󆿾𰟔𛻿񐎁󿸐𓀁𐁁𐟵𕽌񯌐𓇕񀴌􊼒򏸈𓍨𾻽𐽐򟟾󸀰򏳼𝿏򠒝󼁏񀧶􌀈򂟼򷾐󚻻𤾯񟔊𐻈𿻹􃀀􋚴􄆟􌔅򴁐򟳯􃾟򀋼򝔊񯔍𖀠򏜆􌂁𿳆𐃏񯠎󪅀񾔄􎂰򑔀𢀮򿣹􀂐򿧼𒆰󟷶􉹽񑿮𒽠𐨀􌿏򠼵󾄯񰯿𥽟񐄥𙂰𰸇𧄏񿯻􇄿򠈆􋀯򏨂􅾎􀈂𑆐񠫷􋓠񿣭󧀀򠀇􅀟򐘟𜃀򟂇􇽿󿗭􄀀񐢜􃽿􀰇􂁯􏈌􈽯򠴄𗥁𿤏𗂛񐬨򒻰񏰎􋂠𰯻𒄀𱨴𣽐񀨐􂉀򀼊񑿐񉔊𗂁𐐋􋃊􌲥𐿏𠧩𗼿򱸑󹳢򐧹􄄾򾋿𛾰󰠋𤃰𤴣𙃾򰟰􈋱󱜅􈿾󟟦􈾿󟼍𙁀򑘁󽶰񀼃󷁡𐄖󽙿󰠇􂹟񏣺󶀡𲃰𖀠񺻽𐃯󿤾󵼠𲠂𦂰𪣦񙂡𯌃􀿰󽴎󲯿𠄇􊭿󿠀𕽮󏋻𭁿𮳼𾼰𿨈󺻠󰨄𖀾񄫲􏿯󯚲󯯘𯉭􄄂򯷲𒿐񠋿𢴢񒀑􋀓򰛱𘇟򰐚󠿠񮧫🀞󏦸􃁡񝠅𓽰񯏺𷂠񡓎􈀠򑀡򪽿🿖􅽑񍯸󻁝􎠀𓀀񢄥􀋟򿸆􍾀񰧼􌅑򠧸𥀝𬏺􇾿򏼙𑆰񿐎𠁎􏓧𣿯􀇦𜃟󏏧󧺿򿷴􋡰񾫷񞃐񱻺󻿡🠠􄇠󏳸󸀴򮘈󴼑𽯤􂻏񯬊𐼼񈸌􄄱񟬎𕁍򰋽𦅠򿯾򥿟󮰐𦃏󣺞󨄯􎯣󼁰񟜊􌿲򀯲􂃐򡃵󠽿񰚟𐁔򑜙𮃰󠇓𑈞򈔀𫂀󾴖􌅓𐣽񦾀󰨓𞂬𡬔𗺾򰐉𑀰󁫸𗷰񟤈􋁩񡃽􏀢񉋷𭁐𰈖𤈑񐛿򿽐񀐑𧼀񡠍󹅰򠐈񄻞𐟙𧀟񰛷𣾩󀈃𐽐򙜗󧂃򯬏𩄍𯷭󼃠𡛿𛀏򡗪󜁏𠤘𙆱򮷷􊁏򯷐񄈮𑜌􂾐𰇩𡄐򀌌𒃘򱣱󻾡󏧲򠨡󼫾􄆀𯄒𴃐񀗼򮷿񰴂􉀯𿬄𩿏򟍓𚀀󐀀􏁑𔢚򨀰𱘍􋃟񰧸􃇔񱄓𑇮𠼤􎄠𱓬𜁏񐬎𺿿󳠉𘁮򱊜󶂐񐃪񋂁򐈆𑅠󠤈𙿔刎𐼠󟳸􋁭񏜄􃆮򮴃🂀󑘃𙀰򀇷𨂁򱀗󙂍󰏜􊽏򐙁𙣠񀀚𯁯󰇞􄾤𿻶􌀰󀠈𠁮򱔆𖨙񿫣𠀀񁠒𡾯򐏝􉼎񡋐𧂀􏓼󣄩𡘜񗄿󫜎𚹰𰇸􋃪󡘎􋂠𳾯󽄝񏸘񐅯🗿𴾿򀔌􇪱򟐎𧂁󮼆𒼐񰍑𖀐򑄇􌀀󑌂𑂾󂜙𦾢𠤉򚀟򐠍𜪯򞸆𔼍󁜂𜾞󁄀􄆐𠎝􌇰𠸍􆂎󿞽􆻒񀟺􉹯󯸀𓆠򞜴􍬮󯰅𚁘󎄛𑤰𠬡𑣰񫠇𝄒𐣪􏀠򏾺𢁞󯜌􆃠򰋻󿽿򽤶𦽯񠄇𑿎򁯺𤆯󰔕𔭁񐰫󵹴񀝀󔁃񟼌󱀰񏄘𑃿򑐱𒷮򿿶񆅐񐸙𜿲񊴠􏅌񏴂􃁭󋀥𕼿򐤅𠾀𰳰􋥞򟳫􊽟򴃥𘿰񰧶􉃿򿯪𬾡򿿴𕽿􉄕𗿠󠄻􄽰񠐇󾿞􏠈𩫠򯸓􎾀񿳪𒄰򯴆𑽿񱐃􃁀񎸆𜾾񬘖𙽿򐌱𞄟򭼅􃂰򾋹󢻾򿏭􌿱񀸄𒽟򡨋􍐏􏫸𗾰򱇤񑴏󮴂􏄁񱟲𩼠󀨌􄿐򊏴𚽊􌿝𘮮𱳑𡽛񐫽𒄠򑌁🋐񐇻𓁝񝌂𰿣򏨼󆆰񰰒􍻰󀻰񐐠򁃽𚃰򡘉𐴟󠫱𐾀񾄛򶿿󠄃𘷟򰷽􃿠𿳤􇅿󑫷񛁀񟨋𓵏𐰒𛿾򀔕𙽂򿔐􉂰󰗸𘹰󎐊􉃯򲼁􅽑񏠀􈀏񿸌󆸠󀣻🏯򁏧𱁏󟸂񖼃󯻯𑈀𐘔𒁐񳷻𖂰񼃪𛾐򏌁􉴭񱨀󻀟񀧻𒼑𡄓𶅁󱆬󼆁񟌎𡉟򝧠󽴟򑋱𐼠𑰈􋀯򟀆󥇐𑊜󟿟񰪰󌰙򠳷𸀠𐣔𜽢𳤍󣾰𐌗󺀲🿸򏰐򰌌􉁞󯻷𛄡򰧹󷁾񐔛𛸐򏄋󚇴񯸪𓺠􎼕𞼐󁟴􍽐󰯻󥂎򰛵𐽱𐳩󨅁𠠚􍇐񰤔𶌯򮬝𙽬󁨂􍱡񮋥𣁏𡏼􍽭􍞙􃆐񁷿𙀿󀃝􋺰񲣼񁁯񟐄𒅁󀝞򝻝󠃴󸼐򁔢􉾎򱌈􌿹񿤀𶅀􈴉󽰎󍟰􀥀󟴓𨀯񰌂􈀱򀔏𛹮󀓷𣉀󉒧𛄁󞼅𣂿񬴞𦾐򑓾𣁒󀧰𔀟򐨃𲃑𐰼𣀿󟳳🂐򐯺𜽐񺐇𑂑򁏟𑁁񀠥򒀀𰳼𑾰󟿼􈼟񡠏𕁱🏼𨃣񟬂𗁑򀟭󎉀🨉𝃰򿣦𡁑񱄅󑽡񱫐􅄡򀬗𫣏󯠊𡄏󠃻􋽒񐌃𚁑𰐓𚆎򡐈𝲳򜄮𭿮󁗶󠣯󙀔󋊼🟋󩩄򮳁򼒄󺅷񦐏𒎹󭼞𔏿񅔍񳭑􊈀򐾴󜭓񞤿󎔞𴈏󖆒񏧷񖼟񁼽󢱻􊀵𨶱󡒟񯭂򂡏󓋣󃷶񧍧򬘉񼺯򾋆𾀆𠤙𗿛򬊁򰐩񐛮􋽎󄣔񦙟󁚧򦁈򯟵𪈫󁝦򑾯򞜑𙮌񞒰𹚵񋪸𹴾𚗭𿷕𰘠𵂂򿪤𔯀򯜲󼾚𘇓𩄭򟟒􋈏򏼶𖻨𤚁򮁁𿛕𖾱󀜎􄿁򬣰􁾑񌜀󣄡􀨮􌁼󝞟򗅎򿼈򝀼󠋠𙅠󯬞𼈂􏃺󜁏򾈃񓁐򤧘𑳑󱘇𖅭򪖡𖁃𞧎󽁍􏤖􂖿🐑𥅀񋘥𠇟𼰴񉸑🬘󩃁𮏸𥆰􄷡󺾐񮛯󼉾󐈄𹄠񐀅􂹁𐣠󴿐򱤚𓥮󼸛󴼭򎟶𠃩򯼊􅫠󙛷󻽿󡓺𛃟􅏴𑀝󏳹򗈔𡰂𡾠𱃳𱠐񰮻𕿢󎘒􎂰𜔍𝕟𡰙𐀀򿳱𻁿󯗪􃼮󐋧󾀮󟕁󛇔񏭎񆆒󀀍􊋟񗠊𢗰򼰘󦼶񌣲󻹖򏇙򃻐񳷷󸁏򠞡𜵯󽋵𐀌󏹍𐼀𽸍𔾱񟜟󖍡𮸋𥼿󾰆􇳞򬽿􎸏򡛥񫑯𠄑󿋞󡄍󹁯񯴏􀄼􂀒񟄓𡌙𝾐񅣧󽊣򲛍󞀰񍐎𲁯𡇲񖈐򠤚􎉲񏸅󾿍󰉇񘀒򿴇󲁀򿔌󶼫򠘊󘂏񴐄􃾀􎯱𧀽񀤉𢀐񞛧𐽏򿠄𢽿𰬄񔅀򠟲󭣰񊊲􃧡񰋲𡆰󯐈𑽿🐌🻀🜕󓽑𐮾𕮈򐜄􊭿󞇶󱉝򋴁􎃀🬈󴂰􏋽󮄑򟗵󹀢񎟺􍀿𿣴􍃰𡔈󶑰􀌉􀆑􎗿𓾑󙟫󦻯󞋭􌇠𯼌򷽯򿿯𓂠󻷶񒄟󐗲􁁀񯿱𖿑󏤕𠿛󠓴𓃿󿼄􏶪񐤀􉽔򟧁􏇎򑬂𚀐񿤡򾿯𾳷񒺯򎧸𗿰񎄛􍺟򯣲󿅟򰃷𒂯𿬘􄼚񀸃􎽐򝷰󂯀𐷼􊍿񾴂󿀐򟟸󲀏󿬔𓇫򟣿🮐񝐤𒿟􏰂𔼿򡝉𕼿󀧶𕆿򀌄􂀠򿀄􆂁􀪚󻼰𿔎􄿏񐠇𜁁򝜉𙽱𰐡􃽰򟃽򠁮򰄂𡃀񽇼􍅤𯸎𐿮􀬒􆾤򀃲􅽐󟏺𚹟򰛹􏀀󠧏􄀐𐨂󣺾񯯱􈿰񽳃𐓰􀧹󼅀򟨋𙂍󠔖􆁺򐴈𑼟󠻮𐪃󱄓𐸯𡄃􍂐򀘢𦹐򀒰󽀓򾛤𚺮򲻽򫿏󾄃􌿿🯲􁸾󏟨𦁿󯌱𔄯𺃸򕈑🻧𱂏󀄆𡊙􏏷􆿀񏿲󷆿󾧍𓹱񎻼𱾿񠘋􂺎𐐘𔸟񿸀򯾏󁘓𒈏󏋸𙾒󑿬𗾿􀤇􁿿󮢽􉼠󰓸󽁎񠆖󡂀򿯼􏾁𝨌󳂰󿃵𙂡𠀄𗁎󎠘􈯰𠤏􏿠󯤔𖃟𡄇𰷀􁮵𤀠񯚄󾽠󀐂󾃞󏴚􈂐🻲𑽿󭿫󼺠񬘞𓸽󝸖􈆍򰫚񅼫󢇪𚽿񐇠󼅠񠂼𕺿򑋛􋽮񾐒󺁛󲇐􍻏򏰈󽀉𱺳𒵞󯯜󹁀󟜙𓂡󿐇𘾐򋄠􉂮􎇽󴶐𰣦󵂀򯓽𔎑􍺷󠁮𐅁􅽀𯈊􆂋򝿻󪨠󏗫􋹡􀋼􂫟񏘈􀀟𑈊𓽍򏰁􊴡𤗽􇺟𰃲𢽏󃷱󫺭𢬁􃀮󟯼󻂡𝛨𪊏񏟥􎍓𡃱􍃯𾧶򦥀򀻷𚻡񯿭𡀿􎤆󼽀􏿻󣹁🣢󶂚񿮢􍻜𮨘𣇿󏴊𙁏􏫶󵼨񿰉𘅟𰆺񐂡񿃭𥁿󎧅񃠰򎻴􊻠񮻺𴼠򬔄󰼎򀴈󢀟󟻾􁁜󰏾􋽎󽮞􏀐񟻲򗄰🜇󻱀󟀁𖼰񯬗􇽟󱈇🃀򀤔𩁐򋔉􇽀򱌑􎼠񠤂𯿯񏇾򲂯񟀊􉥢𑠑𮺑򁜌󥅒򿟸􈼐𐣷𠽭󂼅𜃟󸈀𛽟򍴑𕄙򛘋󺿀󱯉𓀰򀏥􊉿􀤃򠿀𢏪󷺐񈺑󥉀򏾟􏅏􁃾𓁾𢳵𧀎򠊆𞿟񠸉𡺡󯋿𢁐𿨅􃐫󰓼􀀟󏧳󴿰󿄅𨃏򀧽𓀙񰇽􏾭󁗾𝼱󿻫󰲏򠘄􈵋򀼇􉃿򠀄𐃀𠀈𗁿򏤈򝃏󀗞𞼏󯷾󐻟򁳴􇽟󟯪𛾯󟿫𦃰񯐀𞀏󋃹􆾑򐘀󷂫񱋰􌼐𐿿𘿏󿈒󜀂񐨀􅺂🿳𐼰🤢򲼯򿰕󭀟񏼋󽿮􀓵􏽵񞼅󗋞񝼄󝋞򾼂𐄐񟏽𓀠񠠗򤽏񯜋􉡢󯫱𙰀񔋴𑽯󾘌􍀏𣺅𥸰򞔀𘽿􀐍𦿀񟼚𒽎𿟪𘺏򠈆𖾠󎰋􊼽񃰂𩿼򟰴􊽀򏨓𗅜񿣾󷹟󏋲𓾉󟜉􄿯򑳵􆾊򏯭􉿐򁈍󲀀𿯹􎅽󟲈𠼯􏻷𼼮󁄶􍹯𠌃𣏠𿋓󽄐󿐏􌁍񀇹􏿚񲿥󱾿󏴌􏌚𞐲𤃀򯈙󨈒𑻞􉂒򿛞𽂟򍣨񘀢𹣐𮄝򍤠􀃡𞸧𓀹񎵉𢃂𱃍􍉑󌌆򑉑𭐭򾼱򀏇󼻼󝴛􍃟񟋩񐭳𱣐􉇿񏉘𔆟񝻢󵿲􁣪𛃠𽲿򤅂򀴓󮶳󑴞󭪨񟌷􏸇񼨓󻺿򝢡𝾱󢟓񔅐󀅋􌋡󿤥􌁞򐤀𩂠𑷺󻓀񱰚󱇎򏧡𣿏󁘟𶸠󎷹󞌐򮏿󪿀񽨒𓇠𐔄񏁀򿌢𤈎򉿵󾍡񏰂􆃔󰬜𣀀𠛵𔔒񯸪􌻾🫷񂀔񁯷򡺂񾬊􀀏󏲨𑏐񡠝򿰟򿯾򿅯򒼋𗂭𐸏🵬󵀮🀑󠨏󺿒񟘏𔆯󀃼􋅿󿻶󸺁񡤀𡄰􎧢􇳁󱤅􎼯󹤃􇅞񌾤􄋰󎑒􃾰𐓵󲳱𰜑񏻒񠄞𞹮𑨞𤄏񰿭𧁁󂌙𤋭󔈟𘇰򀖉𘳢𛰇𤈯󹀘򼃐񡴑󴄮򿃷􇷟􏸁􈸑󢰊𒁞򰟽𶇐刉𙁿򯷼𔀰񿠀𑿰󕓿􀄐𯀿𝝬򀕻𑼄󐐆𙻯󏜃𙅟􁗩󹽮񁨇🂪󠃖񮾏񟷥𗂐򠌬񑃾󰏶𘽟򰳽𤅀𒤁𛽯򯯷𣾰򏣺𒄠򯳩𤽰񀹤𒿯񁬓􋄰񠏳𖍿򯇷􆄠𠰊𐾯򋜃􅿐񏯺􋽟󒐉𜃾󢟵𖽒򠘂𞿰򁛯򈺐񿬆𔉯򟼃򅽐򁃴񸻕񏰔𓽏򿤆󿁯򧈁𔁐񗗴𑿀𐛹􍁷򔇻𮀠񿫮􆾠􀿻𑀐򰨏󙁠񀘂𔯰𷂶􌹐񟼦𜆯򾳾􄿿󯴁􃻐𠭥񅾯񰌚󿼎񠇸𑾯󯸉𗍯򱘄􎽿󰓵𜀑񿷿󗂯󿋾􊽳󀬁􊾾󱟱𔀀򿬅􇸠򾻰𨀣񐬁􏾀򞔌􎄰񟓣𖿿򯛮󴀯𿛽􊀏򠌁𝁱񀇮􎄡㔕𚾑񰷾𙿼򰬇𘼯󫔗𭁑󯠄𓼄񏃨􃁏򟼀􉼎񠘏򊀎󰄎𜁠񿔅􅼰񏫣􄄐🻫󻻀򀰑𫈏򐼪𥠒󯔁󧃿򢼔󌒝󐋾􊕏󠐀𔀯󯌓󷾀񡇬􄇁󮬞󽯭𡦞𹾏𠄘𔴿󁷖󩁬󭬗󟂋񯧰􂿖󍼖𦅿󰒊􎻐🧼􂶝󑫿󖃢󩗿󵀌񰫓󋆏򭘔󙄏󎈈􇅟򌬍𚄤񰃭𥂾󟘞𡹿𡌅𩂵𠨫𦂑󀇤󞇡𰫏𛂀󯌛󢀝񰨀𑄿򀌐𼌐𐨀񌻢񰳤󺾑󏿧𱽰𰓻󬓎󰴔𑌌𿻜󿺰򐰜𦃯򏇯􍊏𯨨𘀐񒣀𳿢񴌉𿸿򠯿𞾿񠘓𗀾򿳵𐁟󴷰𘄰𱐓򷋑񯧸🂏񰛾񤔏🟺𮀠󑈃𓾟󏼙𧄃𠼝𐇀𐤂𒀠򠰑𥀑񐔩󱽑𿼭􏪁𰤞𓅮󀼄𑿞񑴍𭂯񱂖𠿏򐈃𒾰򐙊􎻐𿬅𑽏􂘌􍁀񐧷𖰠󠗾􋾔񿌉𷵯񂈅𕲿򴇶𤋀񰄊𙄰񯸻𔁟򐟸󶅠􁫩𙀀򫉅򼅠򮶈񣾙񸄈󰰽񒿋󴦘򋭰򯥫񡈳󂱣􄧋񦠜􌣍񓁢񇧬򂾻򞔐𩿝񫸋𠈹򭧿򏾟􁀰𨃑񿴒𚓠󌋂򡋠񢄼󳤶󼜛𺘜𤉖񙿷􀱕󤂷􁘽󵷊򾩿􆊰򤳈򧡉񖌦𡠝󐂡񅩠񕮹󞑸𯆪􁸒󱗨𣪫󭏁𪕴𪧢󸠟򱉇𗀣󀃄򿶎󽺞󹐢񗓛򺼜󡕃󨘻񁃕򚲐󏗜󗰰񌗵􋶑􍢋􆦪𼯻󞮯󡘈𶂢🬇󯼟򿴒󨾽𔨚􎂰򠟊􆣜󁎊􃅉󢀃􏹎󡈔𤁏󯄚𳁪򲘛􉍋󾚬󎺰𬔋􌁀𱀊󐍐򟐏􄾀񲔌𥃏𑏣󹽠𯐇񗉁󡋮􈄤񟬕􉓽򾸔􋻀󥴌􋉒𰗪󯺝𱨄𒄱󑀮𖁮򳧾𓵾񐔀𙃀󔗻󧀟𑻆􃼮񱗲𮃰򮠙򵻯񏰡𢈁󞼄󊂠񀫔󅾝򏳦𤹐𿗹𠁝􃄄𝯐󓌍󡃱𱌂󺀊󌨆􂀞󏷱𝸴񳜃𬻑򿏺𻁟񿳳󾙝񰱇󦿒򐰟􈇐󿬋񙾽󍇴󝿎񏢱🶿𿵅󭌪򮸍񏶟򠃺𞂇񮌔󨁟󿬀󝕞򏼏󱆱𑟰𕼐𱰀􉾿񏷭󃁟񪀏𐋏󍯴񆻧𰿌𒈿񕷞𐃿򟗵𗶏򰷗򒁣򯘲𙿡󑇶𑾎𱜂𣰮󰻻󩄳򯟦𘼡􁷯𠅟󻓮𔽢󰛸󽏎󞱖𩸿񣀍􍄞𿳖󓄽󿸄󎺞򯸙􈼮𠂭󶀀򏷽􃽀񱧹􄅀𿿶𓀲񀐁󪶡􂇻񚰯􍬆𗬏􁌇🀰񿠒􅁠񯯬􄺀𰠚􋵟򐗆􆽡򮠁󭾠񅉀񔿐񀤃􅁏🌗󼀛򐛼𵀐𰞞􄂀𿣼󡀿󱄇𞂟򎴄􈅭񀒸𤿯󠣫򛿝󠄅󩽀󅣪𕾡󐟱􏽱񱤆󖾠򀰄𔃟񀘊𩻐򟨌𒀞񰱓􎁿󿧴􃹲𻿍𓁠򰫿🲯򠐢􎄯񟳸𙽚𐳥􅾤󞇬􌼀񀣻􌬩񿧼􎽯󿗷𑽀򐷾🁏񯻼𠼞񰏶񖺞񳿣񅀀򴇴𑿞􏤄𔄌򠌇􉾠򡒯􅺿󸿾򧢐𐈆𔾿򏧹𨋣𰌉𠀑񐏵𑾞򟲧󸻰񠠄􂋿󯌇𝀏񰨊🁡񰟾🃞񯨐𔷞𿯹𑼔񿯥𠁿󰻰􁿏򰖢􏀀򯻿􇀠𐣣𒃿򾿲􊂐񰘂𒾰󿔙𓀏񠋺󷽂󰋽􋪯󞬓󻣮􍨄􁽏𿣸􂅐𿘇􎆾󿸓𢂠򯐌󿁏󨦺𒃐񟈎𫾾򱇸􍂁񿔐𖪏򀜨􎀟󮲶􎿿򐈏󲂁򿿽𗽀򠓷􁽿򠔂􆿡񞬎𩶲󥐖𠅠􏃻𖁱򌄙􎅰񿰇𚆏󎛹􍹾󏓷􄿑򹓥𗂰񟯴𱃟񯇼􇼍񠿿𣼲񍈙𜾟񟙅𐂀󏘆􍄞򿘃􃺀􏛼𔽿􏤅􏀯򱈎𙆏򟿼󽁰󟔌𐂰񴻯􌻿󀍅󯈐𞜎𙁐񶋩𒄁򯯫𠀟򯌇𐐰򿋡􊼯𐈕􅂿򟷺򳋯󀰀󿁠𿳷􇭾󎗳󑃏򼓸󮍐𡌵𕿩򑢒𚻰񠈃􌶮񁴄𜑰򰘅􂹬򠀉󵾽񮶞󾲠󱜘􄁰𰭞󴀏򯋽󴷞󀋵𠅿񨿬󾃀񱔔󃀿𠫴󩀎􁜀𚀰𐈪󼼰򒰐򼄐𠣛󿰀󱐓􎆟񰣌󸁝􈰄􍽾🜏𜁀񲌄𕾠󞧺𔾰񯋫󸁿񝼎󲄰𯓭􉵁󐸂񑽝󐻶𦼞񏄖𒴏󾳼󿁁񮫵󼼀򯘑𡿿񯴅􉁑񟇵𗂏󐌍􇹣備󾇀񏐐򸵾񾬉􋇎񎢠𐋯󟢹􌅠󿬃􉄑񢀗𒽾󮏱􈁠󠒽􉈩򰼐􀼀򠌐󸃊񚌉􄻿󟣰􌿀񞸐􏀎񞔁𢀐􀰃􉼟🷚􎄏󠟺󲇯򏴍𔃒𳔙𗂠񰐉􍽱𯼓􌂐𯴎󦄰񀴉􋾐񏰗򠅀򎠓𽁀򮳷𙾱󠟳􃾼󱼃𖁏󁐛𭃱񟌛𢁰󑌽󺻠񝄈𤀀򿓲򡁑𡜃󿀯􎷷󺃀𐶶򺽾򟘈􇽀򍜖􍺠𡐊􎽜󱈒𔽏򬃿𻅭򱃰􍸯󀿽􈼀􁃷􄻏􏈃􋴾񰄃𥲠𹆊󾃍򟃹􇁯򎸶򵽏🏽𙽁񱈞󾂟󠋮􅿞򱀺􅀟򰜆𚁎󿄞𛺾󓰅𓃑𯛒񆾟񀠊򧼏򰈄𛅯񁋶􅂬󰓽𤾰񀟮􋀂𿷾𣂞𿳵􎽠𠇼𛿟񎲳𞻱𑏲򝃏񿘞𛆠򠨏𤦀􍓼󱂏򟸀􊹴񀔩􏁼񽤈􏽞񰋽􈢚𱳦􃃿򐰈􎀿󀋾􂻀򿃫𐂞𑠃󓾉򱘅󍃟󍳿🁁􀠆􊿔𿨏􊃠𲇭􎻠𣷽𸃏񯷾􄁀𯫽򺪂񟌇󙿮񿷫􀸠🪔𤅒𯃩𐢟򯷾􍼯󿰊􀃞򏬃󅿑򐳐𞍐𰄊𗻞򰧖𡿭򯛿𺸰񰪸𖽏򏠉𗿯𠋈􌁾󑔕𝄐𿏺𑃿􀟣𓹎󰯰􏁏񰨝􋨠򀇿𝆐󵋫𙾮񟣰􆿰򑈺􏀿񀪓񊽎񾨄􌃰󌞷𩃞񿐵𶿘𦘟񂃬񕐃𝈂򄲭񣦏𛒡𼂄񱧠𙽯򁇷󶃯󱔔󶲢򮙂𢉮񑃾񣃲𜈕󘺐𐋞󰀽򪊝𛹞􁜑􁾟򞋰𣸝󂇿󪇐󠐄𹊰񱯻󹠟򢐸􌾎󠼍󹓬򊔃𢺰񽞄􊾟󞫤󔾒򯐆󰒯󿤒󩻀󀼏􃹏񀩁𧃀𓤼𑺐󎷷𺇑𜏭𘅀󒢪򵪀􁰭􋼒󟓷񐦏񐫐󳁯񱴛񔶯󰨘𦨕񿈕𯾏𳟬󾯾򎼙􊎠򡷼𜆱򏼖𶽀򼰟󼈅󞯱󊥵񏋫𡻴󾣧𡿏󟧹񁸡󝤝󻆪𑄎􍂰򰷢񝻡򡥀𥾁򯤄򷬰󟘬􎾐🴄𞲐󤯦󿋿󱘬􏁾򣘀􆻎󛨋𐂏􏾢𕸾񢟯򥃯񠧲𳫏󑻢𗀯𾨡􇄮񞌏𞃾񏬕𡑀𼔂𑌰󀯽𦎲񯴒🄢􏸵򥁐􀰏􍏎񱤫󛋎𞨝󈁤򯌅𛹿𰜕𚻭􊜍󹀟𠔸󼐀򿏚𯀓򏔄􁽠񟿞𓽳🷾􅽯򰨌􎃏🟺􋅰򮑒𝚿򏭟𛼀񁃼𖁟𖳶􇺟򏯳󹿏󿬭􂜴䩮􂂠𠀀𑓽񼿯󿿀򁄏􈁒𞠃𞹱𾼆􊂫𰫺􆼾󟨅󫾳񠌋󿵀񟴃𶁧򑸆􇁓󔘀𗼰𯸎􊋰񿠀𘀏򏣶𙾯񏟼󜀱𐳹􉾿񯘓𓾐򠔇𣻭񟤎𕿯򕿬𗀗󯠌𝀿󿔭󻂀򠨒𔽯񰘕𒾟󯰇𝾏󀘁􋾯󠕓󴄟𠌊􊹟񠬖𦀱󯤇􎃽𑓿􎁏刂򉴏򍓷𓚏󏯫􄿟􀣻𥽿񿧺􎏅𿼔􍒀񣧄􊽿𠘃􎽿񫉬󘽟񐳻𯂠飢𚿒󯟽𖽑𯽙􊾠񰳶􀃐񞰰󳅟򢰉􁽱󠉪𪀯󀌝𴿀򁌃󿄐𢼀􅻛񐸌􊺀򮳵󼿄󯴒🀰𿼍􉄰𰠇𒀁򠀛𕂰󞳹񱃱󟽥𓁠󀼶𒋞𿈌􍿀񿳾􎃧􏿳􌿐򯃷𗿰🸅􈳿򎓔􋨢𲟾񃇁򕤕񁊤񺶽󄄠𱌈𨁽󴞾󚅎𠣨󥂿𾞁𙿊񡌐󪹿󯿉򑾡񚃄󟴃򓰙𒸠󟗿𺱢򐟚򚸋󯚎󷆁񲙕𩹾񑘌􎑎񌐉𠀡𘆭􂃐򰗨𮃀󞎁𗵢񄌂򰎭򝈹󲂠򝰒􉼯󀮺𘾱󽻹􄁁𸄺𕉭򯳹򑅟񼈭𞂸𤿿󹒌𮸉󠄓𯟚𣩞󀻩󶷱񱤜𿺄𰰛𰼀񏐲󒀒􏚛􉍍񠼖𤺀򲘜􅻯񐐄𙼏󿼃􍃏򢟴𒱮󠷺󫇊󯠲򨂳󾫺􉂟򿯹􌻀񐼻𩺏񁀅󿲐򯴃󇂼󛋷𥀒򐓹𡾯􊇻𖅿򀗵􍉟󾫶𘄒񑃖𪽡񚰋𧄀􁗬𧿀󞸦􈁞񐛿􍐯򃬌􍾯􁼦𙀯򰟉𑁑񰣻𴊰󏓾􎀞򠋵􌬐񠏷􎈿򀟐􉼯󯧫􊿢񏸃𐂿󰛲𒴠󼃸𸁏򘜇𓿐󰨂𘂠񱀆𨮟񰤅𗸮󐰌􄁠񯠫𧊀񯬃􊼐󭋺􌁁񯨍𷽐𘫹􎲐󡪓𖰼􁛧󶀲񐄑󽀐񮴃􃰑򎌔􈁙􍄎𖿃񁛴󍅯񱿮𑺀󞡂򾅱򠛶􎂱𠴈𱸀򊄋𝰐񎷾󻂑𰏴𝽰򐛲􁐟򐃾𙃀󒗹򙀡񏨆𓨰񟰏𚳀󰨠𗾱󲜊􎾁񯏢𗷐񘼊􍻠񡌁𠰁򱐒𒹐🣸󣃀򁤍𘏡𜔉𱁳򑈃񕃿򎗰􌽰򰸘􏁒򼃸𧂠񢳕𬃏򡇸􆅪􋤠𣄠򮨚𘀯󞘄􎾑񜜦񐺽𑇸𒷿񙧄𙎰𱠛𡀠񑀈񀀀񫬓󧈮􎓬􌋞򝿳󮍬򀤦󝃱򠈂𡭏񢬅󼒏򾼆񗺡񠓼󔳑򢘔𻆭𡐱𖀞🸼󝆐􍗢𨿞򯴝𑆰򔷖𐄣򘠰𡀀򟜗𥄰񡊭𨇠󾳹𘅂𱐩򛂼󠴒􄽬򐭌󧿏󓯕󺁘򟸔𒵠򻄁񬾾򠯫𨽃𿘾𗅒𮌉􂼏򰘁𖅑𫸄󾀝𐐔󩁁񏻙񂁍瀛􃽞󯻵𐀑𯰆𓂢򡐀󝲘𩔏󲋑𚟨𐾰񠋫𵿞񟿴򫀯󠟽𢡻񏣮􆰰𸠋􏼀𻻽󙁎󳸄񀆏򎳸𜂞󰿾󞽑񁄁󃄎񑌉󨁯󟐋󶂐񟟽𔂯𝬎𛁾򿼅𓿾򠄈𑻟񎴄󊀠񭇽𓀄🛾􄉐򱃻򑾿񟤂􁂏򯤚󫺠򟘅􇀯𽲨􁾐񠟽󰁿񟆦􋁟񐗟𗁝񯿔􆀀𱜁𓾼񠜄𙽄򍄊􈂠򏿹󰏡𡈙𙃏󁜊𐀀򑨘𙿏񠆬􊂀󯬑𒾕𑰅𣁀򽏺𩿀򠔈􃂫򿜈𙾿񸫱𑿰񌷯𶺿󠀁𒾯򯄂򀵝𰳳􍂰𡈓𙇯񰑢󣅠򯔕𙸿𡗷􈾰𿼁𠻙􀸏󛾎𱏉𔻡󀗷𡃓򡈎􎀁򑈆𚂐𰟶𦼎򮸌󹽟񐟾􆿿󏣛􏀑𑀘􎿐񐔄􋴠򀃿򫀮𠰋􎗑񯟯𑮍񝠇𾁠𿼛𨹐󿣍􍆡򱈨󲿠𯌒𛃯󳙃𚹟󏧺􊿯󀳼𦁑񯯼􋶐򀠊𛿌򯖔󇂯򯯷󳿿󰟵𐼠򑈴𠷰󰛿𯭏󐬒󧄄𞐆𑁀򎸄􃃾𻃽􂻰򰗶𙂿󒇹􎏿򿼃􇾠򐯼􎾯󰌌🾀򐐊𒁹𰐈􊿟𻄃𓿠򾜟𙾏󰔇𕿠򯷿💰󀠂􍼐𱏳􋿠򐀀􀿐󱄃􂁯􏈆𔇮򿿪𐿐񐦜󾶠𑳼𖽮𛤎񐽠󟐀𖃞􏼄𙬐񢔈𕻟򡌁𕁱𞨌󙺞󢨋􁯐𐐣𯈺󲣮𦉢򲸁𫎠򷛋𠪐򍧂􍺄󞬔􇽄𳿴񇎀󠄖𚿿𜧝򯱹􁶂񒯀򢜵𗍯󱻹𭎞󾐅󷂛񻐈󪈟󤌸󟁠򱤞𖐏󏈵𘉁򃀻􂏬􀞻󲊁󎣹𢉸򰰄󕈠򂟺𝿁𯌕󻿠򹫱񩣰𯃿🙰񍌑𫍞񱐃𒅀򝳲𵄬􍐛𱈒򝣆󿍁򱋶񡰀󓏒񡉛񒛙񁅎󎳍𧂻𒸔󻁲񊷖򹺝󠐄𬀸󄋶󼂏񠼜󼷃􄓻􁴀𲀁􈻟󟯙󙏎󙔮򱧲򏋆􌆏􎻯򊿀񫇬񔻁򯼐𨵛󾯦𠂥􊤕𧼮񽯷󷎼𸐜󪹭񠨈󸟿𞰌󍿾񏄃󶋬󑈐􁾒񾣢󇿒򮨝󧈯􍳹񄵣󒯵𐪎򬛝󺈾𝮿􊁲𰘡򖁔󭨢􎈰󏇾󞼀򠤇񻴐🊾򪿗􀄈𚾐𣟾𞺮񺘓󲻾񟃴󭇖򟸱􄳌𰷬󿀟򠒂𱀿񋋱򈻡򎨊󟺱📶𚀑򏼘𔂏򯡏􀷞򎇿󭂫􀈅󿁡󮓊􀧰𼔀􆧯򠔂􉃠􏔗𶽽𱨊𧎀󮓰𓱃󫛶􊾾򱔁𛁐򭲭򑾠𯐂𣹐򀇙󿀍􁃦􏶡𥃲𑅏򡀐𣉢񠓢𲲏񍃺􊁀𣀟𡿯򠛹􍿀󠻩𐺟󳻳𕃫𿼠􏍿󠌅𒾥𡫵𝿋򏮮𖅠񌼖𝺿񠤳󨄟󢧽󵿐𰎜󹆟򀕎𲽟𯀡𑺯󍷻𔇱񐔚𪁎􀌘𜆿󿓻􏾕򏯛􀁯󞠎󷽏򠓿𐂿񡈛󳀍򰣹񂁱𻷯𴽏𵌌𓃡󯨎𗾂򀘕𩼟󯴢𙿿󿴊𮖑񏘣󷽡􍼅𤾃񐛶󳻟􏬀􌿟򯴣󶿟񾜁􃗰򀟺􇀾󮌛􅉑󯗠񋀁򟯧𞰯󰫯𠿓𳃰𐿁񀜪񰽿𑬶󲿐򎓷𤀐󟿷􎾯󀳧𓆠񰏵􉀾󀇐󲞟򐻲󹁍􀛬🂠񁬍􎕠𭳱󪽀󟨉􊽮􎓠􏾿󰥦𖆀🳼𜀾󓀮𠬿󿷿𒹡򾸈􎃿򠧾􆍁􀷘􌲻򰺱󶁋򯟾󔽀񐓽􌿠󡾖𐀁񏟾񝻰񐛱𰇱􂸁𣂰󰟬􅀰𣙆𔃟񯴄𜅁𞟧𑪢񠗙𗿱𔸆𬀐񏟲􍄐򯄊𖅑󀌌𕏏񽫨𒾠򯧂𝇐񐯷𝾟𰋽𤹟󀣵􂾏򿣽𑒰򐏺􊉟󎳼󼿐򰰂􍀿󳬅􎂰𠓈𣶏򠠈𠆀🴁򒼠񠼆􍾡񰋾𷢯򠷹𛺀񟸎􂁏󿤍񕺀򌼀𒂱𬃹󻾠𞋶􋂏򑈃𩹁񌏊𔡣򰸿􏂍򟻳􉻟󯔆𪽎􀯰􃂬􍧷𢿻򁀣򜂀򱈀𝻠􀣋񍻞󰿵𐁟󱜆󼃿󼓽𧱑񞴋𻁐􀀋𜾑󡃫𚄯򰈦𓄿𐳼򰀀򀐌􏥀􁛿􎃏򀛫𑁰򝨑𛿠򟃶􍽐𭌁􊿏򯀏𣶰򟷽􄀟𿓪񝿯񿘐𕤀𻬁񠂑𾰐𐿺𯸑󺀀󯗽􏾮򹄇󸿿񿨛􊀾򏫾􀁿󲨨𠽿󱫒󣿯𐣝𪾱񐣿񅾠󑟚󜹡󛳥󼥠󿒚𚀰󀄀􍾮󬀂󜸠񀒇󊿰򁎶􈂱􏇥𡁎󮋶󹶎򲟗􎷡񀋖󮄏򏛽򩂎񟐆􀼡򟴈𞀿򡓽𞺰𑓻🱠򯈇񈴌򞤃􅃿񬌖􉆰񾔆𕿿𐈅󲀀󠿨𘿐򏋷񦾂𲻷𝂾󀏯􌃯𠧱𣄎񟣮𘄏򚫲􇀣󀈂􂊱񿃤􋂢񮻳𕁮􏌊󥿀񐿾򛳐򰣪􆼱𐧩񩹠󐧤󬽎󏓤􊂑򰃼󿉜񠼝𭍛󬸀񬰾򏠓􉉮𾃼󬿐񏣻󯾯󾿟𑔽󒄋󜴰󝎼􀿰񎰅𗺞񏃓􍁑򭫎󼂮𑠗𡿭𲌇󷽡򞅼󻋲󃳽񟾠񁀷𘂎𿻦󵺽񂕑󷼱񏫷񛳮򯬈𯼑񠻷􍹥𿿸󰽏󽳶򬀫񯟙􃷟𑜁󸆱󲠗􋃟󒑏󺄐󯈙󽽑񢰻􈇮򝪿󷔑􁫕𺁠򏬍􆳝𞟵􁺶񳔔􈼏񿣛𗅝򟢞􆂏󿻪𔿯󱜚𦂟񰦚󿻎𠯁𐽈𫔐􏿏񬟵𭁾򏧯🅫򀴔𒸯򑣳𖃟򬜄󠄰򰳠􄂮򿧶񕓋󰓹󦾎񠄛􊁾󰛂􏾭򯬃𓌿򿜃􊼠󎻲􇽀񟣠󲿏򐜝𛦰񱋲􍿬񀌀𑂐𰃱𖽏󯲍𔂐񏔅𛉏񠺄𥅮󠀮𓼯𐠀􋃟󯸃𖋠󟫵􊾑𐳰𡉾􏼍𫦿􌟧𙹯򁀕􆂀񞰯𔁰􀓍𐀏񿧘𒽁񩥂񅔩􃖯􋄭𡐏񆃨򀑿𩫳񟫰𠼖񌊴𧄫󞳦񘱵񰄕𫌖󓸲𦒖񐯝󅪰񱇾𩿦𠀅򯸠򲟽񁷰𼡚񷹸񴇑󩋯񺼮򅒻򎘔󟮁񼐫􌿫𐻠𰹟󡝾𑹫񴚾򉽾󞛧񗼈𨇛񬾗񝫊򪳢󀱧򏠭󃄴𴟱򡇆򺖞󶝆𕹞󀇣񈊩󄷦򏀺򞰂򏃣𰁐𜼒񲨋󟇟󑵫󤨚񣍿󿠖񃜒򏧪򇩒𹧼󇼩򏷉󂨏򺦿򃟿𐅰򠤈􊂿򾷦𢾐🠜􈁚󀜚𖈁󰻵𓾰񰓥🾯򁀃𛷯󾯷𧀤񢌋𐿺𯿚󎂑𯬧𔅰򀴇򸁀🻵􋃏񱤇􏄟񲠤𜼢𰣷񂅟󡈇𙁠𠨘􅎟񁏗𓁿򳨊򤃠􏷵𞍯򡯱􋽿񯧳𚾓񸜆􉀐𠤊􈹀񩄋󼁯􂃶􎿐󟰉𓾯󿔷򥅏򰠖𚎢𠠚򸁲󱷝𺾫񟜌𖿐󟘕􋿠򼋺􄂠􌀅𙀯򮷴􋆍򻳾񁁠󱀍𛁟򰔂􇾢񟿽򻀰񠯰🤀񂬇𖭯񰒡􅷐񰻽𑾯򰷽󳾱񯿟󒂟򀂶𓲐𐤊𢾿󡋷􅅀򏐐𓻠񱛿𱄟󰈊򬃑𿜆􏀞񠈑𔾑򀸃𠿏󃐅𘆿􀴂𦈄􂐕􂾍󟼄𠀀𿷳𚀏򠁁􆿯񏨕􉹾򼜌񃁰򠓻􊽠𐃼𐂁񟈁􄆭🌋𙄱񁼆􁆺󟜜𙹃񰺲􌅿񰀌󽀟򰀉򩀱🨇򟺟􏯻𡼟񠘉𛶢񁤉𘌀𱛱􀿽񠤁􋈴񛣰𥄲񻰎򮅯𿐎􏴀𻰍􂼠񯸭󖂯󠏺􄏭񁳙𓆫򰖋󭅍󂐏𓾐򈬶􏻝򁷹󮺒򏠪𡂣򯨘𕄲𑂐𿽡򟫠𛄋󰯫𠹿󹓜󲂂󱮫𗹰񐃲򛻁򞨊􎄐񲟼𖱱󁗽𔶰񢀥𡇁򯷫􂽑񀛩􌽌񽰅𩾏𲔾􍾎𰌓󤷠󠐮􂹎򎗐𴦑񑈐󳅠򽴅󽋈󁃬󤃞򡏺󬃏󁏴𠒴𡛊􆂮󠇽𫈟񁃺􁿰񐺴􅿀񞯃􆁀񙄉󂷰񎘎𔼱𿳷𐿟񱌔􈻀񚬚􋀏񁳫񇯿򯔑󶾞򠄉񙈂󡐌𕀐󰏷􌺟򿔧𙅯򿫴𜨏𱐉𜽿򐤄􉄠񐄔𜃀򡏐𩊀񐟪𞻼򀛿󸀍񮤌򾀐񀻦𢂯񐜑𛿌񯛈刁󏴜𓅟򡘎𛿰𯏰󩇟񀏵𑀟񿈜󬵿󐄖􆨀񂛗𓀰򱀃􁿯񿸳𓼰󏆕󻾿򰟻􄾟񪸊𤼟򿜈🽠񰤄𞄰򏀈𡓱񀋶𓀿󠯋􆃠񐜋𒽢񠔏𘽮􎤑􀽱𡣳󗇿񯸌󱲨򭏦󿀏򀟶󾿒򵢹􋻟𠏴𢃁𞘄𞨭󿷰􏼿𔓠𤁿񿗽􂀟𾫟𛀤𰗷𘲮󠟷􆁁𮴅􊁯󀗹𡂡򰤉󼉰󐋹𒁟򀟽􎴐񠃵𐀠򿸀񂀠򀫼𦀿󯿺𜀌񰅏􉄯󰘅󾼿򝯤𞂀񰧴𔾟򞬃󸃐🳟𓼀𰋸􇄏󁏼𧰏򮳻􆀀󠨅𐁰񡈆𡁐𝴆􁀐񟣀𓤱񯤄􆂹򯀁􄂰񟔈𤶏󎘐𜀿򯫹􊀒񾜍񇄏󐀄􊂏󀞚󁐿󯣼􎄠􁯷𲿰񯫲􊿁񀧯𡻿𿘂𙀯󐋬𡀰𱪨𑿏󀣿򩺐񟯿󽺰򿸗􍁀񀓡􃁁񏠁𑂡񟿵􈀟򾧷𠾐򟄃𮁱𠘁𡀰𰳨򲼀񞳯𐩠񍣽𐀞𐤍񝾙󠗧􄀑𐷳𓀁򂘀𤀏򔼕􈀯񿷾􂿎򟇕𵿿𒨁𜇮󞣡􄇑􁴕􌲁󑴈񜿜󍳼󟄯񟷁𓅎𐰬􁸀񟀎𫉟򯘠𧷍𝏞󶍄񸿺𪍮󃈩𢄽򲳖󦂽𞫟󐾠񲣥𢍝򐤊񀉿󃃢𔌞𢄒𦄏𲶭𞒍񢀊󤉤󰮆𔅌񀬝𧼰񰗸𐇎󠛏񞁑􈄆󺺯񵏬🀿􃈀􂼱󠸑􎾾򐣚󹄝󒰀󸲎󄀄􉼻򽗹񋰍󠘝𦄢𡟨𙶮񏚙򨃊􀔊𱸌󟳘𛀟񠧫󔁞񰠐󿻐𿌴𳺐󞜘󻾾񔋲𑹿򤫘𧁐󃐞􎚟񡼇𫀕񏼛񛿥𮔇𚛮񾷯𖘣􂕥󒄔񮻲􉺟󩬽󦽿𐻪􊁁񣼁󱼡󣇿􎁿󮜴𫃿򟴎󲅏򲗾󟅿񞤂󶿲񀇋񗹟򽬣􆃏󱫥󻵏򴌌🃱𐘲󦈰򡣾􆽍𿷸𬾒𞴄􊸼𾔵🿡󰋟𱂱𐫳𲈠󟣀􍄮񟽹𱲮򀫲𾻮򀴛𡼼󱐖󶁌񿔎𦐽򾣿􁂘󞗹𐿏󀀁𕽡򀇓􃁏񐮭𑼍󟰧󉄒񝳵𝿟󽴓􇾾𯻤􄅸𠐋𲃟񔌏󼃁𐀍񈬰󯴀􅁏󞬖󗂒񏫺􉂽󿯟󹄿񐌺𺷱񯼄𬻟򮛼𞿯񂌖𜃁󟴑񕼰𿻳𒆿񽸃􌁓􏜄𘼯𢄇񈺠𽶠𚽝􏟯𓀐򝠇􅽿󐷦􄺯󟔉𑅟񯄔􉌞񐟽𢀫󿳾􏳎񟏻𗶐󙣨𞁾򾨅􍾏󞰵𒿿󰧎􄂐򑜆𘼟󸠲󵘏򰌑󶂿񞰃􌁯򐗺📮𑧢򪁼􀀦𸻔򿫻󉃟񠐗𕁰񮇅𙋐򾨃󄑐򯔗𙿭򟴀𒂿򏘑󫀐񶰭𡁞񏇴􊆏򽛣𐊞󐃢􁆿󼐠􍀟򿳆􉇀𑱏󾺾񯛼􄊠򼐋􃺟􏻥𪀞󯫕􅇴򾿸󭿿𿼄􉁁񾼙􋃾󐬆􁻏񿌄􊸠򀇽􈼏򣓫𔼞󠌒𘫟󮷺􏷾򽌆󒂿􁠆􊾐񿟼󰾰򾯽𒁯󱄊𓼏󏧠􏽠󪗼􌼞󽫻􌀡񢏿𙾟󍃾𙿮򬻯𝡮󠶏󿀃񏘃􎁏򏰄𧯿􏄎𔿼🸂𣾢󲯨𸄏򑣍􈺐񏪇𛅀򀛺􏃰򑐐󷹰󓈘􊁠󏰉󬻑񯠃𤁿󠏲𓷁𿴀𑆐𿃩򙿀򟨘𒫁񁼖𖆏򠫾𑾒𳗹𗁑񀣳󵶰񠬇􎀐򯠄𛾿󱈄𑿏󀧧􍿏􁠁𜅠򡮗𳁑󑬋􎽯񿗿󿇀𠯻􈽠󮷿𡁀򅏤𔃯򠀉􉹣𐨄󘽀𐸅󥽿𠓾𠾐򀯶񨃱󞫞󚮑񄚹𓉞򠓩𜽐𐌅􎾰񉛪刟򑂏󐁀񟣾𔲏򀜋𐺀󪤐􍔝𿳴𩻰𠏫􏾯񰸃󾀑򮼆󶻯𯫽𗃠񀄊𙽀򯨉􌑰񀃶􂃑򯤊󴂿󄔑𕃰𑟽􃂏򰘩󇽰򿜅􇽾򾈃򘁏󀠇𥃑𿀏􏂠򐟵􌴍󿰄􋾟򂋫􊢨񠄃􆄙񎶹􏷠񐄂􂸟󿬗𩂠𯿸򣂎󯗬𜁀𞾕󶀛𾼆𚶫󱓾􇽰򐄁𑽥🯶𩿽􁠑󕮯򄸅􋥰𑀛𒾑򀠂𶽾񾌐𓂁񎈒𤇑𚟭𒼟󫣬󺾿𮯈񖴯󎄍𬴠񐻡􍽎񿧳𝼠񾻦󽺠񟰔𒂑󏰂󶂏󑰂𢂠𽿡𓃮򱋪󒇑𡈂𡅀􂗷􌉻󏠔𖀰󯋯󥾽񿤇𴀏񐀅𡿿􀻸𪻁𾇨􆀁񰿷񆇱򪆏𗁟󑆥𖀞􍷻𘾀󏗫􉿑񐰌𒾪𽨃𤶐򰨈󾰎򰛥𡼍򐰄󿁏񒔉🻟񒡉𯃒𠠎󝺅񾳭򑀎󂇣𒼝񿨎𒂴񏓫󾴰󟃲𚄝򀇰񑈰𰸋𨃟𾫵񕇋󟈡𐹾𡃺𠀐񮴞񅂠󐣴󲏒􁬡𭻀𿬙𴍁􀼁𸽞􏳔񚬟🤛𠀳񫓏󾆀񯈇𛀯򭀨𑹿󏠍󲅞򰖻󺶮󭯹𱹟򰴄𩂠񯿻򃖍񐼆󲎦󠷼񀋏񀿬󶊏񯜵𨂒򟣩􋽠񫅺󽿟񏥐𘾠񯐀􊸢򕘛𤧐񐼇𗵮򠠉𗂠􏫨􋪿󎃩󽯨򮣛󃇌󐗼󸾡𑄂􎀰󏒨𑿟􍿫𐉰񐧲𭿄𫸓􏽎򀳔􃿔󉃢𗂭󐬈󸅀񠛪􏏏󿗴𗺰񼏭􉁏󐃶󪁀󮧱𕵸񿧸𔻡𞌠𞻀򮙃𪿐񰄢𗀱񰸀𤁠󠐆􇁰𯿧𘎡𰳷𕂯􎋧􋃯󟴗𑿍󉠇􏿰󟾾𠅘𪷻𒉁󌟽򑷞򿓵𜂏񟷸󰈟򲨈􆎮𿌂􌵀󿯡𦕃𛚦𶳻򠛜𓌅񰺩𤑐񽥖咢򰘳󘗐񰰕􂀱򹕰􆌠󤽿𳜳򄩿􀺼󌤟𷀻򴏛󪾬󍧯𢷳󾯷󗁷򰲲𹳏񓿺󈽧􁾼𖆭𮇃𴉱򐧗𻶐򻐯񀟱񯄌񌷧􁲵񓽄򌲠򲎗􀝿󠲘𭢁𦟴􈷜񈒇􇄑񐽋򠳯񂄁􋂷𜺗􂺁񻸇𠢋𗾗񲿌𚰒󐨤󃆡𕈉𚟳񻋕񇝾򹅡򋆅𓪋򏟴𚾁񻑓񿦮𸄟򁷲𣼐򠤌𧀡𐛻𤾱򿌄󷆀񯺻𱐀𭷎𧓿񏎼􄻟󯬁􎿯󎷸𔃿󰰘󜁯󐣤𖨢󿰛𚼯󡓹􅁐􎫮𘀟򐐇𭀍󮸈󂂟򝼚􉃸󰬐𗾠󯬇𔁯򣐏𬋰𱨁𶃄𠰃􏃑󳌁𓽟󿀁𒼟􀐒𕾏󟌗􍂿󐠈󿾠񠌂𪾀󀷕𝂏󟇫𙄕𠄇𜀐򝤋𘂃󠄨𡿮񯻠󾼀󱏻𓆀񀘙󝁐󀀑𧿐򿳱𔼯󁣲򽅠򟷷𣁟򰴩🾠񐐷􉂙𠰄󯻟񠜅󞥐󜣥𐧟􀓾𙾟򀟺󝂠𑤌𒌌󐰎􆤑𾄮𗽠􎻿𙽮񛝏򥽟󯔄𕂡򀋬􀀴򡤄􃈀򀦥𖆯򿰄𝿏񐸉񇂁򐟿𕂰󐍊𺄏󠤒򽁿󐈈􃇐񿨊􎌀󏰂􈄰𯳲􌁸񏬘􂅁񟬀𓴁𠈄􎼱𯄦􍃐񀴍󅁿𿨧𙎒򏘇𡍾񁷱􅂿󁘀𕁝񠐖𛄕񯤆􍼁𯇿􍷚󠌖𖾠񑬄𳸾񠛋􈾏򱛁󚹀𡜗󉇚𿯥򻃿򢬊󕂟𯜁𖎄󱫲􏁯񨧒󪼠󺊻񉆭􀏚𽅐򯈘􁕦󐟤𘾞􏠞𒎠𲓋𡃠󱄗𠸢򠬟𑺱󠯠𓆔󰐂𧺰𠈋𦑡𠨉􌹂򏄚􂀿󿃿𧀀𐅠𭿐򼻽𩽑𠨕𚼿󯸋󭽠񠳘􂶰񿟭𷤑񰛩𓄲򏗶𒃏򯷰󵷲󐐇𞄎󰷬􁄾󁄠𚸭񀟐𬾽􀴊𯻑񓾒𖅟񀿓􅹐񱰂🾀􀘅􋹎󯰑󯮀𰯿𱾚񑇾󀂯򰈅􏿐𑢎􌆀񾰄󂰱񎬊򟿚𞣭𛃎񟿽𐻽󉗫𐿞񿰂􃺠𐀏􊯟󁋿𥷿􎘈􀁯󞴂🃠񰔘􅾩刄􌾯񒴄􏁐򎨤𝹏󏻹􀿫󰐍󤇰󠐈𤿱󰟕𜱿򮛽𑆯򰯦🀟𠼀􍽞򙼑􃾁𮴘􉸠󎰀󻂠􀰍𒿮󮗠𑿰򀸄􅯰𿛼􆴡🟼􊼰񯇴򑆠󀘊𕂀󏴋󶽏󎼒􊿏񼤁𣽰񏌠􍂪󯛘𔁬񯠕𓀰򟿰􊔎򝴄􁾚𒔀􆄟񯆮񎻿񏇳􁾯󀸟򽆯򯄓􄷀􎸌􉀯􍻝𛃀󁰈􏽯􏰞𖂾􏛼󼱀𿂑𓼀񽠄󂽿󀗤󬠟򁋻􃁀򰃵𗁯񿀈􆽿񯟲􇁏􍨌􍀯𐷾􄃃񀓫󻂠󿓯񜻰񠃊􉼏𽯾􃂎񏌁𬺰񀘏􋼏򰐄𛀎󣯹􃿿󢧲󺿏䳸𑿮𮃹􂂟򰜓𔅀򑃽􇂡🠀󅽟󎛸𔌰𼶍􇬏󐝍𓾏󟧹􍽲񞿾􏄰󟣵󞀀𿳯𘣬񿤐𙾏𰛹􎽚𹧸𓁏󐀎􏽯􏘀񇸰񐨌𙁴󠏹𓀯񮼅𓾠򰌂􊥠򾏻􏾉񰨈𕾞񘸇󸃐򐴊􋼯򰀡򮁯򐔇󿻯񀬉򱂐񐠎𝃠𐘔􌾯񟣱𘹹🌀𘽏񃀄󶾬񀓰𤁛󯲸󽻰𯗹􈸿񏓸𗿲񏴁𰀐󠛴𔁟򀂓󂴲򠗴𸾀󠨅󻱯𿴑𿃆𽬊𮾥𣋀󍫍񟓴𓽰񠓤𔋏񾈚򬁿𢌁􃠽񫿐󒩽󑇎򑀲󂷯𿈰򤆹򬼾񏧀􂹻񏠗𯺏񃫘𕁱󁋖𸷰񲏭𲈠򡧥񉮏򘇘𙄼񑧻𣠐𱟣𙃡򯈈𝽏􁧬𐳲񮨧򩾮𝨔񧸁𿰁𲿞󮤆𒁿󐳮𤹏򠘀𴁎򜣱򭻮򏊣󟅣񼦪𭣀𑐡𙸠򝇶􌬈񠢻􍀹񎖯𒴡🻻𐩤󮤈􎇯򰻺􋆱򾸆󳿎񡳿𬾂񮳵񾸲󬷼󨅰𴳽𧁁򟑝𐅀󯄹󽾰𑘡𒴾󡠗𨖋𿽃󶻞􏓯󣏁񰿣􊸀򐈍񑵿񰮉𾺐𯴁󽽟򯛹󰄞󡃸𢀍𑟵󹄭񾿟􋗵󞯹󲂳􀣲𵻟𽔂𴂰󠴃𗉞񒰍𡀞󰌪󺻠򯬷󤻟󭮶󵕰𿘝󿊒񐜏𖻳󱈔􍺎􀯴𙏁򕘅𕿢󟿶􂼱񞠮𜇭󀱧𙂱𒗉󿾿񴋭󻉀򯻳𨾢񯘑𒿏񿟿𑩮񰛘𞈈𠢞󤷾񯿰􊂐𡈉􏶮񠆄􍂡𰋳򷆏򂘈񉆂󕐴󺀟󀗺􇄢󙐽􊃟󯛯􈺎𿓭𛇑𿰓􄆁򱗼􇿠𿳱𩃐򐄮𑃀򿠝𒾒򢫮󽿡񡋬󼿟󿣷𺁲򿘂󝷱񯻹􌼐񰀔󬀿񮟳𘳞􏨂􁅟򿄂𒀀򜘂𘾂򠡁󽂠𢣠󵻀򯔖򴀞򟛭􈃾󠈉𫺠񟘈𧕠񁀊𨃀񟛾󷏝􁟾𕂞򰟸󳄞򿌆􆼠񓫚􈈟󟵏𜰫󭝡󾿖􁓰𚺀򠠄𑽀𐤁􀁓𣈅􁀍𮨒񢾐񁨈𕓮򀩼􌎰򰣩􃺮񰋵􁄾򽜉􀾟񡿼򈁀񐤃𛾞򱴂𩏞򾚫􉁟𱐰񘹯񀀇𧵐򑐃􆄞􁄛𒽯󐏫􄀞񿠒󾐏󋛹󽀟񀐀􌁑󮸊󷁟𮫸񪾟󾋵􇂞񿀐𠿾񏫳񨆶🛙𡾟𰋨􂽍񭸃󯻯󲛷𔁏򏳹􅷰󪘈𒀰񎤈𚃀𠠄𪆲򯗻󍉀񠓮􋏏򻆎𢧠🞣􊂀🤁􏁐􀰉􏄏󟨤𖿱򏢝𭮋󡤔𭻀󍳾𐮸򁿰𫿰󏨈𗀑󿴄󝇠𰘏􉽠􏴘𗂰񯔃𖾰𿜃𛄰񰓽𛯝񟘌􂁀󜣽𒿀򟘓𓿰󏸖𦿠򮼝𐺟𠤌󡅐򏼔𫿯󞏫🂟򯟸𛂐򿀄𐅀򎴐􆄒񰔦𥂙􀆓󷁿𐬂𛄏󰜅󊿑򏐄󠺀񠷲􋂯󠜍񅅾񿴀􆾎󾸄𒀠󐰙𑻑񡌉𘸬󭌋𽲰𲘋𘿰񟫴󿿯񏻬򺺰󀓨𝦍󐤀􁿰󍷴𖽐򾤌󈀟񭳼󏽰򝄌􃾟𰟵𣃁󏴆󱾾񟊴𨁯󟳮󽄏񿠊􅂯󵈅􉿏񼻚􆃎󠼐󋂠𐘇󶂟򿋽𠃒𰈍􆄀񿴏󮿸񐜈􋀯𰘋󤄰􀠌􋀀􎴚𠂀􏏿󌿟򰴃𐼡򏟏􏴾󰷹𔿰񏧱􉄫󀌚􎀂򱠇􊻐򟃿𐇳񐤝􊿟񼘁􋂏𐐔𙆠񯸮𣃁𞈄𱂛񭃾񞂠򝇷􆃮󏨏𘺋񰣤𔿟𿫺󺃠󱰓򨶟󀬃𚺜􏟸򞳃񭟻𚿱򞛴𖺏󯻩􇿯󀃡􌿐򟨍󿽰񏈌󾃮񠀌񋀡𐌍򫁑񐫵𢴝󒃺𡽏񱓻􌀰򏬸𛃿񾴎𚀰󯸊𓇢𐨉𖼾򝤕🽐󟠔􌌐񠔌𓾛󐛸𵊐𱯪𝡏󺀉􈉟𯿴𔼏𐨞􎄯󏥐󽃁򟬌􈁑񚻳𔈑󎿯𢶱𐯾𬆰񮫺𯁒𑬊𗯻񝡅󬺒󯗽󙺯򯫦𑾟򯠙󹼎󮜊󑅁񿿌󫹳𜻱𶇒񐸕󺴢󻣠􎇂񜷛𑸐􎫣􅴳򠳩𝀽򽯾𫋃򰈝𗄒񓔱𓽭𿋮􁹣􎤇𑄏򱼔󰶯󱔗􅾀󟓺󾛀𮓲􀾌󀶹􉺎򽓬󭹢𿌇𜁒񠿽𑀁􏫈􁂯񂬣󸾯񰋻𸼾󖸄񯋢𿄔􂾯򁛽򽇾𡫸󺑐򿸅𜾟򾔑󡧿򏐎𖾠󰏾𡽑󑬅𜻀񋳺󼺾񍧚󾷿􀼢􎀊󟤍🂿󀀅𐑁񁏽󪻯򫨇𢼊󮟣𼿑񮻰􏵀𞳐󽉰򏏤𐹏󏫼𫺐򻄎󶃟󿴌򷁟􁃼􏻝򏨂􅹿򯞄􈂠񀏓󱋁󯴎􇎐󯸐𚄱󯌁𒿑񁐉𡾟󿨊𝾰𢬆𤽡򂧿󳶯󯰂𧿟񿟨󶻿񯯿𑭲񠈑򼀒򂜅񚀔󮌂󰾀򏯹􏽟𹈆𨿏󝃻􆀏󼼕􈅂򛐀񣈏𐟢󧮯𑸚𣄣񑳤񀍡𡇮󷿿򀾊󷿠􍗰𣲐򛧶𱃠𾓦񀈬񁜠𬄏򕶖𹁿􂣿𢃽񰧶𥳼󴛧𜾠𽴮򧋽񟸧򖸴񮋹𲂁🐟𗼮񰫁򼀡󀗢􄦰򏏮񞻑񏸀𗼩󘿜񄂿򏓠𦽞񡣵򷾑񯷡󷅑򔳴𺁰𡣘󤸍󱀑𡅮򹤑󜆙󯄞񈼑򹴄򗿭񑃎򬽬񯨷𶂠򒷺􎃿򯯷刞򾰳􊒰򰘋𷻠򮂣򧶳񡜁𐀼򯟐𭾀񢔅􋄍𱜃𰽺񟗱񚽂񂣺󽤿𑐈󳽠񰤄󌁡𐣦𐦝􏸏𰄀𲜗𳼯񐳹􀇀𙂙򤼟𯐓󨁼򑇫󷂴󎜆󕾐򯝐􌂟򰻳󾸞󏧬𕾍񬏿𘷰󁈠󺀠𰓒󞂒񱛻󤃞󮋧𐼓😍𩀿𡳵񆂞򟠃𫹠󱗲𡿠󐟽󧅮򮘘𔄑򞼀󬼫򿂕🮝򏾳𣆯𾀊𵂑𾬀󸁜󰯎􎅣񢠔𘽠𯔕󦭦𠝝𷁎󂯾𚽁񢯋𜽀񀘅񘂠󔿸󓀆󁠐󟃎򏜅󳈜򏘛󾅔񰷞𚾐𜤵𱀒𻘍𝙿󰻳𤂰򎄉󋊓𰋺𬾾񡗺𵁤𢴁󰁰򯠎𢺰񏰧𘼅򞿅𮃱𿗴󄿱󿯬𰑳񐇾𛅎񝼭󠿮󡘋󿸠򌯴􌅁𭇬񅅲󿌆🁠񞜳𖸀󁧵󻼏񡼍􎴟򔧼𷄰󜴁􌍮񀯮󸚐𒿬𷾾򁔘󴀾񃟱𕻯񰵗񽇁񟀉𠁐񞏅񀈃񟻩𰿱񡡄𐾟􏀆𮳆񟝜񇹜񐿽󉄩𐠗󻃃񾗛𙸑𠴀𧴰󾰙󯹀񿐕򷼀󏘌󽷱񱜆􀹔񘨛𐋁𡜏𲷠󎥕𖉂󼻺􂶾󱨗􂅲󠕑􄆀􍻯𺻥󁟾󲼳􋼘􈿰􎠇􆂡𿻥𷾏񽐝𳅀򡰗𩃰񎿷󮳞󁴑𗗓򾋿𰂑􀠂𯕱󱼗𩆒򰋷󸏀򚔨􅻠𪘓󜃀🄢𑄡򰠇𭃡𠿱𓽆򠨊􂿍񂠦󐬠򛟷𙆏𲘑𠺿񱟵𵼟󂋴􅾞󮾷𞐀񑔇􌿢𠣫𤵐񯻻𮸠񠻹𜁊󺯵𛂞󿏀񅻠󀀍􆽠𱦹𖲰󏌍􇄾󞼇𙻰𰰉􏀰􏘄𔁡𠏻􉽯񏠄𓁠𡶡𚿠񁣽𬀱𰬀𦏠񝴁􎿐􀟳𗾁󀳺𖽮񰓱𤷐𘼅􏁿򏐂𓇾򀤄𐂏󡌞󅿝򰠈􍆑񾧲𛿏񀓹񗀃𯐅𒿿󞤄􌽑񋛴𕿐񌃗􊁎󿧻󺂣򴰥𼁠򑠎𓼃󞫷󹻰󯗱񊹠󜠨󄀟􂼝􂢠򠣝𧻿𠐒𖁝󽫿􄾏󀗢򵽯򐰯𓢟򠤊𚁠񱇭𐱜𚨄𛵐񐟺􌿞񒈅𲿐񾐈󿁱󡔄𤽍󲜈𙃰🻿𤴟򠐀􌌏񟷾􇄒𝈋󿹯󍄃𤽯𐌕񅂏񠳾􇼲񣏽󄾎󡃳􃁏򰐍􄿟󀋦󿷁𐔂𒁐򝬃𕅍􀗻􆄾򟿽󲂠򏸊􊼯󏇲񉃝􀀊򶼏򟫰𩿀򎤻󛅰񠬙𰿢𱄂􈈭򿷶𑂫󯜇􇿱񒣯󎌟󳿹𗃎𠀇𔀾󐔕󂽝񏿪􎁎󱃮􆵠򳺢􃃂𠤄󶾟򳉍𲁮𯷱󮈐󎿛𠺳􏠂􂻽󁼿𓃐􀃾񒻟򏤀󢿯񬟯􆽮󻒍𯾾򟟼󶂱򮓭󜼯𠗺𚉰򂼂􂿿򠌖񪿲򀠍𘻠𰜂𒾾𿄉󻹡񁂿𑅏򎸄🻍🈺􏁀󿣂􎱡󢌋񂿾󟀂􁻮򰐋􉀠񠟶􀼒𑿾󲝿􄣫𨅏񑠍𛇌򀏧󩶀񯘐𕁏񝟜𩾲󝫵󪃏񑜀𖀿񐛾𑭿𰓵􂿿􂐑𕁐񡌥󶀠򠰌􏃁򠌀򴍡񁜅𑁐𰣻􆻑񠊩𛃰򠯠󩀀񡋽𦾲򂄌𔋏񟠀񃽿򯻼𵷐󰏼𝾱󢌇󿾾𞔘􌿎󀷎𡄀񱣧􌇜󀧍󽾞񰫹􌽏򡨀𞁯󰟕􊔰򏜅􆁨𠨅𩦿󰜂𕯠𜠀𠉾񿄂󲅟񎔲𛀠񟨫󚻏񏓷𐃯򞯄𬿁𐣴􉃮򠼄􀽯󠷳􆐠񿏠񅹭󐋇򉁋󞤃񗂀񟣩𵽐𡐾𖈿񲓷򪪏􎐊𗵐񲇶􀿱􀋚􊃄񣐄󹁐򿛚𧿟򿀙𑂱񀟽𧽡򬄈󼀰񐬍𗅡󠀨𤲓򰰇𚻟򲜘𝺰򲓤󴎀񿋲𤀱򞜐𻳠򐏿􌄟󏘭􂍯󱤆􀉀󞫮󪀐񡘅󺄞񾬂􌁾󿬇󼉏򍼉􀿢𢃽𿻢󯠒𑾓󀘧󎵀𐓬􉻏򀃱􇾝󯟶󍭠󞣯􌼐󮇶񡷑񯐡𕁑󁯽𜺱򁷷𞃫񎋦􄁀򟣱𙹰򀋽􎅰񏣶𖿄󠔅󻄃򣆡񇿽󮴍􈅏򓲒󥫀񞋼𓂑򒓫𥿰񎟭𙹠𢻵񔃁𑔆🆯🠖𖼱񁙥𠄞󠿺󎁯􀄃𷉁𵟺􅺐🃃􍃐󀟹𥼝򟤊𘏿򏋬𩿠𯷶𒽐򏤀𼿞🼆󛴠򀸀𽭿𼋺󷄁򡐢𑺠񲇱𺇯򝓤𑃼󾟹𤻟򤫅􅼯򏄍􆃑򉄗􄃿𰬌𗯲󡏲𳾭󱓺𫀝򎨨𙥐򻴽𐵎򏦱𕊟񭘉󻂠󝔍񒈏񟺇󥾰񀲑􁇚󁛯􄸿򀢿𩨐󰤓𔺀𝐟󦀿󱐖󲽯򮻵􈸔򁈗𕿾󁃻𓿿񠸇􅢑🸕󮾔􏗺􆅢񨈌񊉿󿄆񍴠󏜃򽀰򰼟􆼂񳜇󞂏򾤄􍀽󠏵𲄯󯀎𝾴𞬇𩸿񂠇󮄢󰠃𳽰𠅎󯁏󾿻𝀞󰿯񒁰󟼜񅶮򯬋𗺰𰖆󺇮򰳷𔽑񻀟𧺲򯧕🀓󮟮𘈶󙸟󪬡𙋶𐭱󑬐󞁾󀇾񑃑򲓃𑃁񿜕𤄼򽼴𩿑񑯭𳯁򾯽󺾀򭌊󊈫󰫴񄂰𮰃񄼮𮺤𴈀􏟓𫷐񠨅󴾬𺈅󨁺񽧚󴿰񁬋𐃄񁔍􎈤񾫵􍂨󾬄𡈝󀸓񍁾򰨊󥿱󡣯𣹁󠰆􄀐񞚉𢁰󏇶񒆾񠜸𡺱񰑈𘪬󠏻󲁑򞘄𖲯􀋿𑄞􎻗󵃑򯌁􏰓񐃄􎽑򂻽򹈯񍻣󸷂򐪞􎌂򸄍󶾘󯐷𢂎񬀙􎂍򠄹𣱌򲐧󽶞􍣽𩄿򔋾󣩂磌󭄯􍻵𧆔񂈗󯾠𯯵􍴕󰎲􉈝򡯋󒮢𲐱􅽯񀸙𞐝󯿨󓽑򐫭򳯮📖󿇓򄄅􌀙󑸕󺼎󣊘󸃐񿋱𳆟򐄿𗅛񠨎񅸮򡤑𦀾𜯬􁮽􎣰𨅲𐧞􉦰𰏹𢀑󈗕󅆁򯳤򲾾󤟋𞵟򰌏󙃮󂌡􍴀񟌺􄾲񞧿𥷲񁘓󷱬񬐒𝙏𠷭𴄄󁌣񑶿􂀆􍆝󿃪􌃠𠚆󺃟𑓳񞃡󐳰񀽙򟛛𕹠􀓈𔀃򨟮𓀮🨌􀀰𭤃􂴿򏚲𞵞󫌙𼌁򡜍𘊀𲫠𗽼񿌍􅂏񳇰􆆝󠈬󵎿񯣠󬴊򏻿񌼀񐳪𐀀񾯝𖃐𠯻󱉑񿻒󿺑󏃾𯹲󿯲𬾾󯎼𻽿򫃼󸹎񏃱🇋󱨚􊾝򂿿򼨀𐗸􁀍􎿹􌁿󀀮򸚀򥗹𚀞􁣈𝿞񿳮􊁿󽸐󻶀󄌠󼛇񾼱񒀣򐈐𚆀񲗱𐛡󏬏𙾬񿀇𒀒򮹚𠰐򠧥􀆮񎚵򌜂󠃩𕸿󎸠󹁑񾛛􋅯󮼚􃆟󑔀𓋟񞏴𗆏󍂳􋳱𱗟񂾡򍬂𩲎򽠈􍼎򲗬𓼑󶤌𐀭𐠄𢸰򐇴󲽟򐛪􊶯񯃵􎃟򏰍󦿑򐯮󾷁򢷿􈁿󽬄𺾚􏛔𑽾򰄤󺾡𕷶񁺱𯵁𦸏񡈌󽹌󴫜󹺟𞜙𒄑󀤋𝂱􀛻􋆞󓐑𘭯򀾗𢢠󟳛𚁠򰗷󾿁󁟶􏂮򏑅𞄠򿃢𯿰🬝𖀐򟈑𠮞񣼃𕾟񂛺🽏񱔕𐆰𐐍𓼼򑧷󳁰򮓺󶌐򮴄􎥐񡴓񐀉򑘈𡾟񞓷𕃑🰦𔷏􏨤𿂑񟧸𖿠𳗺򿂱򿣴􍂐𱌁𛁱𠸑𭇫񾳦𔅐򤟻𚿫򯳲𔿀򐄠𶉀𣻑𖋰򾸛𼽱󱓺𞷟񡿵􎿯򱞸𜂞򰈅􏒀󱐷𦾟𜃽󿿁񒆾􃁠򌔬񘯡򜿼􋦃𞧚􈁰򠋾𹲽󁏻𓅡𽫮񉄏򱻕󺀏򞠉𑁀񺿥񛼲🷦𦈑򠸇𫂑𲧺􀀝𲗮𙇿򠰅􈿞󀏴𞀝󹜊􇃯􏬄􆄰󱧺񉻱􏴄􋴱򱯿󹉒󱳥𐾽󡰏𘄂𰻩𗂅🔋𓎟󏯳􈼿􀪑𰾾򱴓򢿏󰭒􆖟񂀾𫿟𯼂󴄐󑳰󻿽񟸍𗅈򿯭𛺀𐨕𑩾񰻝𒀮򏏻𓄏󏫺𕂐񏿏🾏刍󍿂񣣰󇁠񮆡􊂱󿳵𓾲񜣨𞼐񝛈􇿟󪗾𸌑𰫔􌀐𠌍𬨉񮐓𧃿𯐗􍺠򀋗𧃏򿀎𙵟󠏽􏿱𾇿𔁡򐯿񜀀򐀋􁒢񏟽􃾪򟛲𔁠󠠐󴁀񓇆􅂿󠛶𦃑񠈘𚾐􀳠􎾎󡧽𓹏󰘋𢓟􀌍􁂞񟔳𑰯󟨀𧺞󺐎𙽰󟤅󪿠󮃉𖾀󟠖𕁰󿤆𡀠񉘬𙆿󭴘􆂰򞰈􉂯򑄀𙬿񟇨􇆙􂷢􇇮󀼃󙉝󐨨􂽏󱮉򤺯񰴎󜅏򾳺󕈮򩐁󪼟񮔊𔆽𞯣󲈒򏰉𨇠񁇴𒻠򑐑𐿺򲘃🂿󑫷􄆱񏓢𥿿󱌈𓽜􍓿𔿀򏗃𒾰񏔈𥂠𰸁𡃯󰻢𖾀񰘉𓏟񡠐𤽳𑄎𚀯󿴂󻂡񏜑𔁯򯜺𕽿󤫻𰿿󜏳𳀀򮌇󿁒򽔄󼱀𿨏𚉑󏯷􃆿򀀍򦏰𝼆𖉄񏨩񄾓𭓝𓺠󈸍𞾿󱟦𣶫񌈫􆻐󓳂􇉠񐐂񫍜𭀌𻄎񑫾𙀨𠔆󞷿񭋿𥿁򀟫򭒯𢀡𙽿򅀏𑀛񂸊󮁁󬼪򹃿🷰􌃭󡔋􈄀񁟜󹐑񑄌󤁃񲔈􎱡񐷢􏽌񠛴􅾓򝨨􏄠񰈝𥴰󳌙𑺠򣰕􉁞񝯻𑺿󏰖򷁰񏠫𸥑򐘀񓷠𱋴񎿋󎈀𪂟󡷣𹁍򼧴𩉱񰷿󯎰񂈰𑄌󣔆𑀟򰟼𑀮򰴚𖃀𐐁񊄰󠨃𛴟󝽂𢽰򯀶􂽯􀻿𓀯񰇺𐃰򿺒󺇑𰨀􊁭󀠏𢂯􀛿􌧿󭀒𔁯򿼒𤁐򰬆򾃏󠠘🀡𱴅𘃿񐓴𛁀񑳻𢷯􀔍𓄟𱄎􍁁󏠋𥁐򯈠𚾟򠗲󙃟򮰍𝀯򿟿򲄟򎸍𹿿򐟨𙁰񀈃𓀤񰔈𠁐󱨆󮁄񯠥𛄫򠷖𠈀󠬁􋅀􀓾󧿯󐈈𥁯񀏺􋿟򿳻񀆡𱋽󱽟𔿸򑇐󫽿󽇕򌗗󆽣𮡿򽎮񌣮𞕐򂤃𥽢򏨱𖃏򢻃􉷒򑤃񏀿󰒢􋀼񒏟󫼞􊿜𲃿𳸙𭼟𡍕󯄑򟌚􉠐󓌕󁹎򬈌򽊟󟾔𥰀򊴌𰻮򮫳􌈁򂣽󪿓񿇺𩃑󏠈𗰺򱨍𭬑󲴑񇻒򐷯𭻀񏍂􎖑򽋼𻺏񌥍񉄏򀛝𢺲󊚑󻢘󑑒󱉋򃓽󌃠򁏦󦖛󏷖𔏁򯜌󹀎񑴌񖡏󱲗🇐🬀𥒼􄗳񈵻𾙀𣹇􎿰󣄚𳗟󎆑򪤅􂂯󑯴𥀞򡐙𝐾󐮗󒼁񋜙󄰐󕐩𻭁󡇢򽷰򑳘󘅡񤸎𱅘𠐰򾹿󭠇𼌛򐯓󽌟󠫣񂯏󎀈􈁑񲤥󐢲󏰂𝍘򍄛𗀞򀛾𳾿󃷥񉀠󽛻􍈏񰃜􄴱񮤉𙇢򟳡􃉒򀌶𫲾𭯩𩀉񌵡𜴲򽈗􃼞򚌼󷲞򮧳񨍎򼋒􇕞󀦇󞖂𒳓𻂑񭯉񋔽􀃻𥿁񰗫𥕬󵓬𖨌򻔥􆹿򎐝󶈀򲀠󽷃򏥮􋺼󟋒􆺀򭯙񂿌񟬢🐁򴐪𙨾􁀘𘹰𤐬󯊅򣘯𨼑󃉊𗿀󾿖􂏠񚂮􆼯򐢁󿴐񘬄𚽅𡇥𭆊򮧼𞿟򜘲򺋃𯀆󗂱𡸢񩾄󝼶􂇾򍠫𛥢𿿛𳙡𲿽󺂿񡤜􍎐񠫬񍁝񠄭񴺽󨳲󌼠󐏱󠳍򽸛𵁳񭴋𓈎򣌆񋡼񃷢𶶾򟬉𖉩򑞁򑵬򉇾񕵜򼒧󡅼󡗓󱑟𴀉񰈣󢦒𦽥𱯔󟁨𮸌󢪟񀛓򕴞󒨲𙰛򄊡󻦍򼊁􌶔򛶒􆼝󀞁󏟸蚩񤁁񋴤𐂫󞸋񀄀𨄞񐆟񬐚󕽰񝴄󺌛򡼁򵊿󣖴𦐭񛞠𧇟𸄙󦨱񠐯􌫨񹄐󗹯𠠜󋅈𫉔񞽁󩃼񒂡򩸩𭮼𨅳󈅪􄣩󓸈󘇌󩻈򃏑󧾒񼳘񃠓򿨏󰀈𨦳􆋰򟄜󶅞񟨇󥂏򱔈𖇀񮔖􈿾󿬅񄁞򯴊񎄮񾯸𮸏񯅑􍻮𰄀𖿱𐀅𡼀򠣝􆂑򡋯𓧹𐠁􏿠𰧵󾶄򯄉󾁡𱻾􍆲𿳵򘂁𐸕􌅱𐨐󪃯򎜎𐀽򂤅𒷠󀬀􎄮󐧼𦀎𘣛𓅐򰧶􇼱𠀣򪃑􀬄𩃯󁣻򘿭񒿽𒹍󟔉𚼰򰀇𚈺񏿨𣆟􉃽𓀸򯗢􎾏󑟿𮃂󠃼𙌀倂𚾐𰇬󤴁󀄋𙁞󳐱𑰴񠜉󵆂󽟣𶯠𿬉򜀹󁛲𙈾󸔠򹺾񐌤󵰐􂐺󤽢񱀌𘭝𠳻􆶉󱛺󲲑񺈥𲂰𴬓𱆂򑓁󫠔򳣩󸹁򽼂𶌬󒣙𫀁񍺺𝲴󏨠𴸁􁜷󱷱𺣵􅽁𝳧𦂮󠈈󕎯󍀊𳈐񿓃󽶠񍋛󹂬򢘲񄇩􁁁򮃳񁤣􊾞󠀂􏹿񀗽𗆜򛴧𼏁𰭄𘄐󀖽𥼱􃟟󴆐򬬪𞯭񰈡𣈑𥻛𓺞𝌕𥺋󡊓𑃝򌸙𤁋󒒹񀧎񳔗󵙴񝷸񈶳򤏌󸼛󑏋񊂷􌏩󪨵𜰗󓸌𽫊𤟾򊿧񹋞񠗞󳂱򽯥𓒎􎧶񎔎󭉿􎰜񯷴򬿑񂆛񎭠𱜯򪺙󿇲򻟲󻈏𭄝񟸵􋦕񄿜𩄟񏣩𻃰񊗟𭮟򄤶𶸴􏳲󾁍􏼫𰟽񀸷󫢫󽚧򽯏񚟏􄝸𡗷󠁁󮽝􍽙񷁹𫳜򝰝򺈞𠓖򫃡򛻾𺆂𠤡𣾎򾡵𹳌򠾐򑦎񀏨󼀁󪛘󼶉񠌊𜷝򏃙𔇤򢞻񎬖򎇦󗻀󱅌􁂀𮔺􆌡򟐌󅸲򑄕󗾎򰄬󚾝򠟪󯀾􊲮𾹒𭻴𡏰𠼈𪲯򑸉𞄌𓌊𨼲𰗾􊍽􁷶𶆅򼈛𐎲𽤃󵃡񁄤𤾾󰦥񎊾󾰂󮫲񑇤𮼎򭗩𬰞𱇠󐵀󟈁𽾠􃓾􌁳񛩒󼴰󲛃󌠟􎠊􋵰򓫴񌏚񳤒𣃟𾸥𴏏󍜗􂁰򮜖󳺑񎌇󏣠񐴘󦲑􂗝󳁡񑗖󨁡񛠢𑻐񎳬󹺛񂓩𫆼򃟿򻽠񯄌𡃨𯰄𢇐􂳢󝯁𡮼񜱀𮨋􌀲󿝑񗬟󒐓󞼰񟛲􆼎􏑊𮀯􎛢􁈄𮡀𞃐𐨄𕈎󟃤𭲿􂬃񑋿򠯿􍼐񏼓󪻬󀷬􏄜򙠁𚀢𿘅􏂞񲧋𤼀񰗰􎅾󢀾𯅀󀛤𵁎󠠀󾈯򭫱򡿢񿓲󣿎𐤻𡎝󾼟󰀜󍯾󺾡򾨠󾄣񑃗񘀟񐾰􊸠񯀨󼋰򟸛􆲁󐘅𸄜󛷨󭃮򟏒򫫮𠛍񅅂򵇺􌶟򐟜𲄰󱫞𡸮񀣨񈉞𯷪󸺂򠬖󵖾𳘁􄄌񮂸񃂿񾻻󨸂񟰒􁌏򟛙󫆞󡇨𼂒󾏿󨒮򐤊𱅬򗽄𫽤񭠥𙆟𐟛𙃠󞫿򩿡񏄑񈾀󾣶񏉑򞋈𨻸𠜠􋸏𣾎𤻟򲳺󾐿󸜢򬻌񟩞𤰴񏊄𫰎󝣪􎯟𿔋󖺤򢤗󓻝񰐑󻆎󠾪󬄿򰔃􇷟𐏦𓂾񠰌󼀉󏯾󰂰򒘇󎺯򞸀􎥾񐈌𭾐񰄏񙺀󐌎𖄿𯘂𕤀򓲑𗾏񯿳􄽰񌪾񄾿񿰉𚻠󑗾𡽠󱛵󿄟򠨉􉀐񀓹􏽰񠌓𒂟񀋫𣂰򏃰𓃐񿸍𲀿􏟿𙽐񾬅􊿒󰘂𓁯􀿬󾃚🴂𖀠𐃩􏂟񱇶􃾿򏟐􌁐󡐊󂸿񀃻􈆁񱯍􎵐󰘀􌅐󏠁󿰺򠟨􁿓񟏭𞂏󐰏𛇑񒋑􌃱򠤋󲄁𬔌􏄲򯈊𐸎򐳳󕽝򴧥󕺿𣄤󿆎𿜌􃈏󝘊󼄱񛫴𚃎󺛰𲴑򀁙🿟񜤓󦨻򿤦𫇮񰛑𔅿󾑯񒹁󎰔𔷑𭠄􌄐񂈈𑉲򴨪􆁱򿧨𡇏򾷼𶍽󮠐􀼟򞧽񻆏񝸑󳂯񍫭𝆟򰿆􉼏𰴦𭾿󏛵𕹀𰑅󬳮𰗝𙽵򠋠􊮀򡇪􃋢𳐀󙁒󿠏󣁏󰌄𚴲􏦲񍼠񱔖𛀯󒛂󿼐𮬀􄀂򲴆􏈠񟻾􈁿􎸠􇿱􀡉󢄀򰗻𾁀󟘌𐀰򞼐𐂿󟗸𗬡󏗪󿃁󙟺𧿯񀌀🿬򏏀𪃏򮼨𑂠𱌉𔽰񿴉𘃠󀔂𜽁𡻬󿿑򟇩􂽫󟼏𖇿𫴕𦆟󀟐􏻐𠃾􇽏󿤀𧱡󏣾𞀡𯰊𝻰󿯰𒃀􀼄𻼟󢤍􊂏󊴕􋁑򁋖􁂯󣯮􌿡󩼉􋆃𾬆𐽳򡻾𲯏󑴊􋈞󡜌𓀿󠿽􂳎򢀉􌾒𠤔𫽡󁬞􃼰񏛦󣁎󿃾󽋐񁏢𓼒𞨏𞆟򯈀𛴐􀻬󸹪򲃾􌁲񯦎𖀁𿨈􉿀򿓒򙺐񀃴􌼟򰨇𞁐󞄅󹽏񱜉𦂮򠋷􆀝򰌞𑻾򾎵􅄁𐗭󲉁򐔀𛱡򯛿𖽢𿯽􋀀𫨐𤂠🻻𴿁񞐁􆼁𒟿􉾐󐣱🁿󟃿𮆟󯣲𗊢󓄃􈽰񱼋򖅺򐨓𜿐󠯿𞁮􋀁􊆀򜷹𐿯󭠀𕂰􃟬𔾠󁌌𙿾񀘑𞂰𐰄򼄠󁬌𣼰񿞡𚜀񐪧􍿀򞧺𗃏󡼈󾂰񿠯𜀲𐄙􋉢򀯾􄆁񐋳𝁬򺰃𨽠󎔁􍼯򠓝󑀐򀯻𤼻򐓵􉅏󐜐𳆣󱔂𓏀򯛿𤿏𮇽𘸰􎟴𝿠񐐌𘇐󠯯񎃰􏿭𓁠񠋴󶁯򠯷𓻟󐌎𡂀󏴆𜂺񎐅𨀰򝐍󭁳򀋶𛼿𝧙𞻐񁨁𐅏𰛥񖼰񀏵󘃯𰫶󽿏򐙍򦀢񿟬𐺏􀬓􊼯򠗦󚺀󟔃􋀀񓗲𴐀𬗽􇶑𐀈󺿰󞰇𺿀򁯦􆅱󿐠𑉁񞬾󱀟𮷹􉻎󔬚񇾯󟼈𨆠𲀄􁋌򊿧󭿠󡓇𚾟򠌚􈷜𠇨􉲮󴃳𜁱𯶱𙿿񀗥񇃏򏈀􌿀񁌋𔾯𮳼𔄞󯯯􏀲🻴󰄑򯧾􋃎󏼝𢁰󎲧𡿏𠔋󬁟󠑊𔁱񐧬􈇏򀐅󦾐񽘙𫀩򠀆􅈏򟴗􈿮󟌅􍍡򯠉𙼰򑀀𜂀󏜍𝆏񀖽𞄰񰛹􂂊𨼐󄾐򭋻𰾏񠈉𘅽񏿜𒃏􃲾􄁏򔌃󆲰򮫾𐿿刉󩿼􏠎𝻿􀔗𑄀񯐤􏾿򐈂󢄀񮸅𠅾󡓽𕻭󠿧򯀰󀌐󽊏񯷳󸹒𐸀𙾀𐧽𣃏򿯑󽿞񠴈𧂰𐂌𐀠󐃭𤀎􎠉􋿠򿬅􋩮󯔐󼿰򞼚􏭏󐯻𘧿񁫮𕺿󿻿𐀰󏨄𖁁𿞇𙂀񠫨󶁯󋼑󿂡񯳭𡸰񔧸𥾏󞻨𜱳𐤒􁀊󎣥󨧄𾇽𶻯󠣫𒇎򽺅􊿟󣜎𨀏󂌔󧄂򃉈󾵂𐘒󯀞򱯯􀅲򽠑󨃁򍿾󹼤񃟽񋲰􃏏𙾯򏷰􉐐🨥󱀢񮋼􋾣򍘒􂾲򎗫𒻾񐄂󽿎򏀍𱷾𩖶𧾟򐰗􋋰𿬌𐸽򓃳𮁐񐛧𬄯񑸘􇂑𠨾􍨯󺻠󤂽񰫤򞈲򽝆󵆑󡏥𳲀񱏼􂤀􀴫𫍒񞇶򱾀𱀉􎇐𰣬𨻟󠿲󤁎󪘦𭼾򐃧󨒳󟪌𘃁󱤻𘀯𠸁𳮡򐏹􎼯񮫸􋄀񀨜򽃏񝄟􋿁򠊤󉼮󎋞􋆐򐠍󼺞񼏴􊾾񿋻򻉿񏼇𓼯񟔙𐂟󀵉𮿁񰋮𽌐򐼊󷆿󐌃𔾞󿟶𞂔񀻻󼀢񐨒􍼀󑬐𐾑海𔾂񟏵𗀑񏜅󃾞𱴅􍸢񓏼򿃠򲫸񖼉󰳿𓀟󯬅𗁏񓛾𦄱𚐂𞁾󀌀􃿌𠮩򷾿񑥦􇃁񵗧񥮷𥪸󮈻󰛴󳄱򛇖󊃰􇿪𔟸𩛞𡊗󙐻󣌦񧼶󳡾񼔛񓷮򡋻򲊰񁌋𚧣󹯓򃑏󯨩󇉿򥺏󖟿򏏣񑦴󿲁󽌱𯌱𓍑񲌔𚀂򮫵񼌿񀈒񌆴򱧏󈅀󰴜𵸐􀠋􉁡󀤆𱶯񯫇򧷰󒬆𖻕􎴊񑯢𳰔󔷥񳗶󾷮𣓽򭆯򧾵𶰠𠤦󚦺򿪻𙟲򡪔񁷖񮨇𵖫󁤌󙠐񾼷𜻕񒋨񁂿񰨘􏇯󝌴􎽈𾟄󝿞󍛴񚩀󳛿𤮠򭨤􍅡򯐤󱊣򒃭􏊪򼰱󚁏򼰻𨆮񑠇󷃏򟔒𼋱񱤢󭶒𯋥𔿤󁤂􀀓񓐇𦹐񒘔🁑򠨜𽅐𴔈𣼢񰚱󧁰򠈋󒇀󯯮󼹠񐬏𔸞󡘆􎇿񽠩𴅋񀄚󻃞򁡗􅊟򑄓𐀿󠙇𖀯𞿷򔂰󮪰𡰮􋠢􍋀񱏾𔺀𿠉󪂣򮏧𕸋􀀠𠃌񡧪􌮈󁃮𞁞񀌄𒺰򿻼󸆡򏿞𑻣񿄋򞁓􋏭򠀡򸇰𒽑󐯽𝸟🳥􀀁񉸉􅹯򱓫𶳠񐃸𓁀򡏾􌐨򐀊􋽟󯫪󮸲򟐏𨂱󾴌􊋟򀘘𚻯򐘈𥻠𱜂󊀯񰗭􅡮󰘇􄇛񰜉𜿱󀗰􄄟󐣚􆂿𰀌󽂡񠖞􏼀򟻼􅀰󀄈𚁟󏈚𙆠󯄄𔿩󠸈􏄠򱫻􏾀󌸧󺀯󐇽𧿰𑎡􎻰񏷘􌾟󰌂󷆿򲂴𚺯󝓦󰽿𰰜󴅠񱰓𔷡򓋡𑹢񰨐􀃔󟔟󗹡򾈤𑀏򽦮𢳰􀈡𧭟󏟨񊄚񹴞󮀠񰗶𐀺󮘲󿆟򞜠𲄰񯓳􌃢򒛼󻾻񟸄􏽓񒃠񊿟𽫔𧽨󀷻𘾏񮴎󹽞𼃶𪻀򏣹𚺀󐯽𖲟󀇘񂿠𮷹􅓏􀰍𚽁𱯪􅾿󢠋𙈟򪰉􁆞󿚨􈺠𡨢𶃱󊓭򬹬􎄐󿷠𿈒𸧐񠗱􉼟񯯲𬂋󟳻򟊡򍃕򃁕𣵮𳪮𐝾􊪌𢑲󦃞󭾠𔍿򆧟󯱢𲋜󹼬󭐋񕁑񋜩򏴭򿽂󙊛𫰌󯻬𽌺򡀮񲀻󩮎󙱢􏋯򀸮󑶎󣇛󶰣𫜵𘹏䘵󉳛𼂸𙵮𨄐󮰠𧚶񞄢񜤽󣺫񜇱񉼪󟻛󾶅𾁄󐇾񶕱򴅟򞏵񀀟󆀃􆩁򁶍󰈽񼃠򏎎󋬺𗢩񿌶򣧽󇠿󕾳񨅿򑶂𣸰𡳞󒸙󓮾𒤺󸿼󑜕􈿡񳤖񧾁󰽤𫳣󲤈񇀄𣃠򺇄𾇿􃭲񪒈𒰏󿗷𗇰򏴁񇆐𒾶𤋁𡼹󥅯󁇹񕤣򱔘𮴱񠼄𠭹𼨯񃻡󾃰󡻯񵓔󭉲🧿񂁪𞬾𛎂􃰅񔅒𐘘񇡐񱠁𛃤񬨆𢅋񡈆𛆠󂤥𥽲󟠦𝂏󀄴􂱑󀗱􅉟𑳹𹉳򿯞𢌽􏘅𳹛󡬆􋀰󄌲󯿚򠪱󄰪󬫎𑉐󑇬𔋓󒧿𪼑𓀑𦌡񢃰񊺰󏵂𖽝񯄇𔿀󣤏𭹮񟘏𫅏󌌊𘽞󟸽񗒿򼜏􅁃񀇥󵅎􀤟􌃯􍇗𐅎񁼅󙏌򃽇󬇟񰴓𫅏𷉘𕾎󼟶󷳜񽜖􍀑􏀈𩉯󭧭􌻰𞏽􄾁򀤉󩿣񦐊𕾮󓱑􊾢򰄩󎅡񱧰󣴎򂣲􏹠𯄖🱡𾜤𢾎򟭀􌄿🈔󶰠򏧫􁂍󱨲󻿀񞻼񀎍󠠸󽴝񯍻𺔾򰼒󱽟򠄑􌃭񰌺𘿕􎀈󴄰󮯻􃯯򃫕𩹮􏤗󻷡𿴴𓀱񒓃񂏓򐠇񔀠􃅷򩄡𻛔𵬞򮿤𠉟򏬂􈈀􀷲𠈋󒗘󾲞򀡑𥻑򢼄𚒍󑤟󶺒󳄑𧽲񞧑𪽿󯠆󔽂񤄘𸌯򃔑𝃽𠧵𡈿䩮𒡭􌷬􉿝򭿲𞼮󟨀𡃐򡴄􂼏󲼉𑹯򀘀󔿯󱤘𸍰񾄃𷈀𡨭𫊁󞔔􂂾􁳣􉫲󾣰񎲠𯋿􈀴򜿛򌁁󮗊􍀿󱊈𤽁􃐣󅆰󺱃𓽿󀏼􃽯𑄃􂽠􁇾𒇐󯏵𔁃𰦙򮺌𯳸󰺰򿀍􋾰񎿍􂂏񑠃󁁟󟃩򙼼񟃪􌻟󐳮󺀎𚊿􌁠񠨐􆁱𿌅􂯟񯷲𑿰𠘀􊿏񯸅𕁠񁛜􄿒󿀒𑾿񜔂􋿀򡳉𖹠񟇯𘽁򿔂𤭐򀼎𣃠𿣮𒁟񀴑𔹑񏜆󿾁𠸃􁺮󈰒𗁁񐉌𗿏򮌆􎆁𪐉󋂐򿇰𞾾󾤁󰬰񠗮􁭏󟃿𠀁𰫿󠩀񮿵𐾝򐏿󽂀󾰑􅀰񢀃󹺐𑆖􉼩񮊝􍀊򽟳𑅀𡔉󶿞𿃻𗁃󂷼𚸫頋򛿀𽓶􌿿񰦥󻡿󯟸𛆮򝰇𬅯񍟾𖽐𰏨󦿏򿣸􊁞򰠆𡵟𿚠󻁯򰛼󦾏󀨆𹥟񀜇􈃐񀫻􆀰򈰀𓀐򀓺󼁐򸼅𜃠󰐐􈃎򐠏􆀟󟠍󠽿򯤊􇄾󐧽𨿰񟨕󌀿󢄃􆽰𱄑􅽼󟐊􉽏𝋿󰀀򏠃𣀜򒄁􈿰𐀎􅁮򯔁󾄀񿬁򸂠񯗳𓫏󨈯􉡠񏹇𚺾󀟸𞿮򹜄𘾟􀜁𞽑񐔮󳫝󾳲󶀏򿠍󾍹򏐊󨿟𱋯𦀱򿀅򡽰󟛽𠆀𿜃􉼐󏔅􀽍󿳽󽹰󠬅󾻨𠤈𚾞􊧿􌁯򯟴𖹯󟬋𶾡񯼔𚂯𑐆񥂿񑧮𝂀򀗲𗼐񀫲􉿺𡛾𘀏򈟽𛿚𰧷𜼳󟺗𔃏󁤅🀀񐔄𭂿􏛿򓽮􁇽𣃟򐆗򣼲񏃷𬿐񟿰󷈱𾈐𣁭󏥂􏽑𴔕𓱮𞗵􎽠𢳮󼾰񏼪󑌟򒈂𮺝򢤩󺯒񈶂󿇂񟼞𜺞󽁑󀇲󀃴𳈠򿨺􊻡򱀜𗹡񮺒􅀟󝄜􅽱򑟟􈇁󿼓𢿞󿡄󿅟󀃌𩃠򿳽􁂱📼𕀨񒃴𕼏󾌍􉽁񠔁󸸀򟔜󹷐𯄢𕼯𰒖󥿎󎸃􍅂񐮌𞷿񟥆󿐁񳓸􈿏򲈩𨜽󮳕􊄞􌿿𗻣򎻝􋋞򑧳􁁀󏃻􆽀󡔔􁆑򏭒𞂰򰠇􈁮򰫭򨁠񩿻􉽟𯳳􏻊𞰍𠀐񑣟𔼮񈫾񌡏𰘉󲃿󯴆󬴚􎿾󱁠񐏔𠂑򠏫󻅯󿣼􋲰𡤋𒀑򡧲􇅝󠣾󎿡񀜊𭍰񰯳􍆠𮿺𕀰򞷾𯀐񠢿𕀰􁇶􄁐󐃭𐂀󁋥𘁿򰠐𘂐𰓪𜪱񟻼𚂳󱇤𕉿󟏡𧦿󝈀󹻐񯸁𑂠򁸵􎃠򐗆􇸿򰀀𐄐🊔𯿠𠤆󪂯󐌆𐋐򱼑􎥱򁄗𔆉𐏨򬿔𰋻򷶱򯳘𔂟򾛝󝀰񯨐򴹐򯳙񅿭񊟸􎄏𯸑􋀺򘆳􍁟𠜑󵱰󡔝􍡱򂄇𓿽򚰇𯂡󐰠𥿰𰨅􏆱򀜋𐁠򲣹􃿐򏦵𑿐􀰃􎿡񠐁𔰰񿠉􁀟􏼅𙪟񯤜𢹠󁫾𔄰񿼁􈾀񓘎􉃯񰃿𛾀񒬀󳷱󬰎񈁀񀔙􋂐񠫿𢬏򟿯􍰠񏗺􃄏𑈅􄫏򰳱𗾀🄉𓼱𠄁􊃟󔋿􍹠򎿕􇅊𮨓􇁙񐳮􀁿􀨆𧭠𠤅󼿜𑿾𕃝򾚤򔹐𾣩𙽁򯿕𺲐񎯾􉀯𾸂􈁿𯗲𙿏񱄙󅾮󟻟𖿡񞋯􀺿򾰻𜂀𞣰򻇰򠯯􁇯񀗷􊄰򀏚􎿏򳌅􍀱񐐆􃾀򉣿􆅞󐃸𢀮󐧾􌾐𾼆𢁯򏣿􊪾򿟾𑿯󀈃󳼯󑧹􄂰󯿸𘿂񃬃􎾏򼋧󼅟򀤍𓽢𺧰𥸿𱀒􏂡񏃽󥹟󏰀􀼲򱃽𜩑񁞰󈩏򐊜𷸠񰿸􇁓񭬆􌁡򰹋𒆡𐊯􃢾󜯫􇿡󡋲󹕫𐣿𜿏񁜑𓿑򯓦󀁿򑫶𗇳󟃽􅲱𰈈𠀬񠼎𧧠񒣽󢿽򑔊🼭򮋼𒸟󯟑𑹾񿿲󌃐🗺􆿐􀗷𤅱🷞􀹀󐛰󾻡🿮􊃛򽗿󛇟󳣷𡀰񏻯𔹜򯯕𡂠󎳼𖃂񱨕𜿍򐠌򠷿󰟼𞂞򠒒𥂽󟔏𕺠񍤑􍂱񏸊𙁀񿴋𴄠򜏷򴧰򤬃􅬟󰀇𕽮񿛻𕿏򀓿􈃞򐃽􁺏򪪏􃿡򰏹𣀀𨖴𚻟󯓾𗺿󠄗𰾅𿧷𓿾򮢓𛽠🸎𝀿򿧪􃀀񭓾𦿠󁤓󭀀𱔒󵾎󯐌􈂏񯫳𖀉𮿳𩾏􀔍􌂱򀟫𒿭󰨍𐾟񿓾󿿯񰴀𕻯𐳻𦽎󰯭􎿎񯾙𖣿񏻿􃿀󮬇􌃍󰌙𖿋򿧷󻿠􏰄􍉙񠏅􋿰񜘇󱼠񠴆𤀰򀘔􅃃𐌉󩁜򸛿񉃟񮳝𠻮򯷧􃷿󑜂􃀏󞼖𠀽򮟰𩐀򟠒𒾂𐳳񍺘󞜋􆀠󽿱𦻢񠛏𣿐񟇰򿄱㒞𝂑򐄈􇺱𰀓󘾰𰏮􄽿󿣸𤂁񞴂𐀯􀷯𛾀𿜭􉁑񑯸􅂱񀅒􃿠󀣫𝿐񐀃𘂟򏣷𑉡𞰑􌀯񠰌𙋿󰗹𐧰􄷾𷻿𿰂􊄯󡀞𓃏򟎦􆿾􏬉􂂠񒸍􍄰𡇵􎽰򮳲𨹐򠌁􄿁𐜋𔽏󿞷𑼪񯨂񆁎𾸋􏀠񡓩𜂿􏐈򴾯󠨆󧼝𽋾𕸏򠟴𫼘񫖎𝷟񀈊𘂿􀰅􄑞񿏺􇅀򨗯󾀽󐓿𑼯𞧿𐿉򯸇􍾡񡘝𛁯򀔜􃃏񏸎􃾎󟯺󵴏𯓹􉾿񿀆􇩁񯬇󺂀񯫻󾂟񀋸𓹾󼛬􋼯􀒋󹆯򫇾􅽞󴐄񍂿񠷺𠃐򿴀𵽐𿗱􈅮񾸔􋿐󏐁󩵎򡫱􅃰𿬈𕻠񿣧𩽿󓷷񂄿󀊬𾀛򽌣󼁽󂟢󸆟򀣻񔯟󿸖𛃘򱌧􉽞𐋔󍴿򟃰𡂞񏈂󆫠󁨎󷁢𓓿𰾮󽐝􅃎󱤙󺾏🫛𗂐𡰃󏁠񁾳􅄟򞓶񂈡𯷮􃻿󡇯󸁮򏣊􎂀󭤒𑿠񮇬𩃟򙨂𜽍􎫞𰿐񎋧􊽟𐿠󽽏󍼐𒏞󁿿򘀐򑤃󩁝𡄓𚾯񯘁𷅡𘐃􂃐񳋔􉃯򡔈󸿼󟔁􋄀🫵􍼰񐻫𖹟򠔀򪿯򠳬󽦟𭌇󺯏􁽂􏃏񏐅𐁍񞟸󻾏􁑍𙿯󿖰􊉤𠤏󶃯󰇺􄋞򠟱𙈰򱼄𘿡򯐁򘂯󿣰𖻠򀗰𞇀󏐂𝅯񞔊􄽏󐈂𕁃󑀆𓺟𨟼􎿯󿨏􅅰񯜊񇀏󠀊𞾿򯜉󦿞򠠂󽽠򿧰􈁰񰄏𯁡󰟶􊾰𙐗􇀜򁓿𙀑󠐲𭼯򞸈􅃑𯘃򝀭󏿸𯁐󠋻􊺑񰨠𣾱򠐂𛆠𠗦􉁰󿴁󸄫򮟮􅾠򚴏󟂏󓈉󴷀񿠇𢾠𿼆􇅁󾿼󹿢񐓸􃏡񬊮󽃐􁫸𐃠񞊝􃿐󱏷󱻐񰀆𓻛򰷷𙁑🳌􅸠𭣲󿿐򟘇􀾾𿷿􊀱󟷾󻁠🼆𶃰񰧳􈾠𰻼𒿢󠏽𜼐񱔈􆿠𐬕󿃱񠏸􂾯񿸉􃼬󯶽󺂿򯋵󟅁🳮􃆀􁖸𞪠𑇹󥿠񎨉󻁼𰯫􅻈󰷴􊽏󿼅𐀩򟸕𙼏񠓾󾾀󞤁󱀠󰟢󰀠򟘋񄼹𭓱񊄑񻔐𝀐򯼈𒻍󟻿𕁠𨸕󾾮񋃹𠼟󰧧𤾏򰋸󈑌򀔝𐼰󿼂􅂁󎣁𷾀𯐅􉢁𐘆𧿯򐤎𩼞𐛵󍀯򟟬𞌿󰐇􂾃򑃽𑁀򰈈𭾐𠏓􂃠𠐄􇂐򟴅𐁱𐏻𛿟򀀀𚂀񿴊𢷿򐄀􄼽󱯼𕱐񁛹𚫏󞰑􅂿𿳫􂾿񰶰􍿐򏻈𡂀񟷻􄂠񊻍􃭐󀘟􆿰􎣨𦾱𰧰􄆒𭷾𒀍񮔙񕊛񟿢􀾱􁇸𖼍󡈝𣇡񟳖𻫱򿷢𙂈󄔈𰼡𰬃􄿪𹤚𳺀򠌆𙄠񁔄𝲂񡄏󾉢𑗹􍀞􀟵󮼂󰤏􃹊񿻽𓇀򢤓𞾮󢘟􄻟𯛻􄄰򿫷􌂲򏗻󤹿񡳷􎢯򡓁𘀐󐰁𰺿𒗿􉿐󉈁𥻠񠦇􏁏񬿢􅆞𹨔􃈏𾼏􅼱󐛹𺌟񐼐􉋑񁃰􍼱𰄁򲵯򰐋􁿎󿫲󨻿󠿿𙿏󮗶𠁿򿢭􇾂򠫢􏽬󁐁𞸿򯗿𵍑񑜃󻀳󍟰􏃮󁗿󻿞󀛺𑁁󟮵𧶡򰇸􋀯𿫼𩾐𐃜𜀀󐼉𝂐􏿬󹾮󱴄􍄠񿻯􉼯􁘂񆿮򑛳󵱐򐣽𕽾򐈏𙀀󗃰𢹾󐣶𕁐񯸈𚂏𼇱􏽟򯗾𞽮񼓴󀹡𰻦􍜱𯐀󶿯𠜀򉃧򿴂􊻿񎯴𜺡󓷿󩹞򝈅􉳿󯤌𑾞򾬂𪀂𠰎􎿾𯜒𡂟󿔖񌾟󠨂􆱰󫄁󳩯󞯧𑁡𞟽􂀁򍸓𑿮􎬆𩻁𰠹𞿊򠐍𘄠𰔈𝫓󑄂𑾠򾷶󞀑􀴌𘵿􀠄𙎻𰴈𞹯񯃕􎅐򟷦􆰿􎗮𸁁󽿿𖊂񚴛􂽟􏬌𙁮󠃯򿃿񏻴𘃿󡛯򻁱󯟸𫾐񐐂𒶑񏘓󱃩񯔇𣶿󞃸􄁊󞟰􆂙󠁀󹅀󮧼𙹯󏇢􈿯񀃼󍽡󍛶􅀀񐃽𖅁𐿿􏄐𡌂𡁀򞷱𞾍󐋲𐻾󲤄񏹎󤧿𢿐򿻾𡂠񰓛𠂽񐷱􉫏𿸁􄮰𻨙􃃏󰤆𞽏򛦐򖾀𰐅𑄟󟸔􍽾󐗵􁾀𿟞𑺐򐛴𔀰񿳢􏅿򺈆􌾾􏾉𚀰򿇫򲀿𰔉􏆯򟈆􈆞򏻸𔊀񯟳􍀔󀛲􅀟򯴆𖅏󰻾􈿁𾫱􏾰񰤂𔀡򠛣𗁐󿲸􇢠󀃳􁁠󏘄􋺮🿺𒁘𿯳𑿟񰔑􉂠񀠗􈼐󀸄𞯐񟸍𮽱񐂨𔽟𑛽󝄼򊯲򬅏𬳽􆆰󁄋𘿍󰨵𙂰򡋝𔹰񻜞􇶞󠷾𗺰𱟺𣅤򡔧𦺰񰈌𙀟󮱐𺄰󁈓󿺯𠠃􄾑򠻴𞾭򱇶񎹿򎸕𣓞򏰔𕂄񰼑􉿁񿬑𚾐𮺍𝷟򾌇𑼿󠌟𖆰񀧃𞈟񰜋􅾟񞫃􂽐򐤂󦃍򮘰􍾠񑌂􆧐򙯷𭅍񏏫󺼎񑄱􏼿󐊩𘻯𽘈𒄰򏂝􇽀򿠇𙂏򞼕󸀟𯀐𔧏󮿻􌁼𿄔󡽰󐌂𒃿򠛮𗁿󝳟􋺯󰤊𘶟񿰇𥁃𘇿􎻠򐀇𔼬񼺫𔂿򐛽𗃟񰔇􆷰󞸊􏼟򢋲􊁟􀘇𚀰򮗝𔽏񰔀􏀒񏰅𔀏󽻖𒻠񠐏𘽑򀌅𝃏򠘋𦀀񾬈𒎯򯛱􉻏􏓿𫾰󿬂𒾀񈫹𗀏🪔𝿐𨄋𤃐򽈁𥁮򑛾􏿯򐟽󸠟򿐉𘱏򯤀󿃿𐸀󍊮󜧷􊻿򯠁񊼀󑰪𙼠򿜕󢽲񢟮󺐫􁷪𐺼󟄣𩿟񮔅󾫠𢷹󴷌𛣹􃄃𿞦󚼑𮟘􋃀𞝃󏣁񎃿􄃟󀟹􂄠򓀏𡂞񁌄𹽞󮇨􏄞𭸠𢿿𯍆𝿰񿴐𿂲𡠔񈥠🜊𣅱򰌐􊻠򰠧􇾾🠓𚆐򓨚𖷿𐔎􍀒󟿯𦃠󎬏󦿰񿜀􌵒𾌈񂻀󟤅򿄀󡇸𘼰𰧹𚼰􋿻𙃏򑳼𐾐򐀏􍁳𝠓𘽿񀓓􌺰󿧴𘅐𐯼𫾐򠀜𢌯񄛺𥹏򯤆􎻒񐿾􅂠򝨣𩀎󿹫󜂐򡈛𠎄𰃺􃸏񰸘􉚺󀼔󿼀𑏰𥄾򁿺𘂑􀬗󿽶󎼏􁾾􁘘𭂿򠀂𰰯򠳽􍽁񐗰𶿏󀜅𗿰񐫣𠇏𰄂󢀿󟯉𙾀􏜈񟂀󑛶󉃁𿇺􏾏𿫲󘿠򟏿𝿿󶓾𙃽񟄌𕺖񠃗󶆐򮠄􋷟󾈌񆿾󏋧􅄮󮯸𓄯򟥣񔈡򟤄𭸀𰷑𫾂𑀄񒄣񲔠𫅟񴓰󕽿񆤁􎁾򟈍󱂿򑀃󸈴򱨕𕉊􀿧𧳔򕰓𔁲򯣶𢼰򕷨󾄱񀗿𜅭򱳵􊈺󢜩􆃑񐠈󱊿򐟾𞀟𠳵𙅀񳘊󫾡𠪠󫃏􀸓񒉯𯜈𐼠𱼅𙂂󟰃𜾏󞫽𤿏𰠤􉃫򲨕𙻒􎌲􎂮񠤵𲃱󋀂򓺿󰠐𣄐𠃜𪤯򑠅𐻡𑃳󼻬󿧫󵅐𑸜󶸡񟜑𔹅🫮􋴰򯗵𛀟𰏹􏽎򠃙󤼑򐠃󧁄􉼈𣂠򍓷󺾀󀴖𑾯󿫽􃽏򾣶𪊁񮰇󒑟𐣱𝿰򏋶󂄵𯻲𔁁𐓷𑁎󰄆𭾟򱌄🷯󯣲𥁠򏠙𔀢񾠂𦀠󐬥𠋭񱌀􉬮󃓯􂿰򟈇󼿰򞊿􈇀򁄄𙼰󯷬􀁀񰚁𐈏򠗿𐀰򠏵􀭡􏳵􋾀󿀄𞯟񀈓􅺁󰗩𐂑񠋷𑁐󟴜𚻰🔶󽃀󰈏𛾀񣬆𧅏򀋹🀿񣈀􃀰񿨄􏇠󐿯𗁰􏼪񚽲򐐉𸁰🈍𒽐𡓮􇾱򠰆𚮿򯌁򝺠󁋯𘿟򯿹𙀬𩯚𖿰𰛱𰄀򁏳􁫁򰈄𕀀󟷭𞾯􏴂􄸟񮳳𩃨󟟽𕃏񙜂􋀏􏰅𔃠񯨇􃃐񠫿𦁠񰷿􈁟𰧹􄤯􏨃𤀠򐿼󸽮򱧺𔄰񮄠𖃟񟪑𘿰𛄆𡀱񹓺򻽑񟣻􇅰񿨉𒶐𐤀𗪎񰀍𐼰𐐄򜲁򂜍𙹰𰫉񦅾񣋢𵆟񒐩𑁟󟅞𒔶񠢑𚆓󂌅􁅰󲷾󳈿󮄑𜸺𭼤𻁒󑄟񁏏􃰇𖂏󐪪𦵞󣨫𘾞𿀅򿻑󢐨𥆍􂜁񃅜񯤏􃂣󎌞𲁀󡍯𳹀񝰽񻅐󁤊𒇽򼷳􆿾񜀎𗁒𑄐🁟𯛹􏁮񮌁􏋐񒿱𬺾󰏷𧼀񑿚𻅿󑇡𨻝𡇷󤆏􀨚񭄮򒃈􍆮򯟐􄾭󻇭􉁐񥈁󮳝􋿸𜀁򯛸􃁠𮘂𕼞򟷼𝄰󠌆󯆀𰸈🭮򜬢􇬁񰞬􇆟򱰋􈀏񣇶𑂰𰊿𯁾򯲣𥶜𿷯􋾀𿰀􁒌󐄐𐆰򀌎𔄀򏫸򿽐򐳸􍄉񏿺􈅞󀻿𕁞𝜉𔭐򾼑𦾡񠤙𚄏󒟱𔄟󞷼𕻐󀬪񂁟򐷻𕇎󯣲󚀐򡀉𡽠󏻻𜃑𐿸􈅢򿀆𘸠񄜚𜿫󿄊􋅡򟨏􅾑񱇽􆅞𿐃򾿠󟧸򵽁񯘎􆾰򰣉񅿽򰘂𓏞񱍆𖇀󿻦󽄑񁷺𥽯򜌄󶊘󯫫𙾝򟏱􍄱󟬕𖁁򯈵𧾠􍌈𥂡񳺔𼄮򣛴𣹱󈘺񈄑񐇙𳁁󰷤𶿤򢠘󫊏𮣴􈅠򯻿􈿡󠸢𠵰񾘃𖀾򱏟𬽿񰠋񉂎񯀄𑿀󲇹𫿚򞧣􎈾񟈘󮂒󎼙􁃏򮡇􈹠򡛸󳃡񐝶񂀰􀐊􁽎𠄑󿷱󎉉󼣲𤣭񄹀򱤕𙏏𿬷𙃼󓐗𚇃𱻡􎆣󠼗𢼂𠈍󴁿򐀭󸴟󏛯񆊭󮧽򰸎𨔇𿾐𯏿𨼀󿧵􋃄񰸆🆀󾊪􈁠򯛼𲡑򐟟𧾯񠻿𧽍򾧼𐾲󐏸𙾎𿴪􃁯򟼗𧓠󑏵𖄮񠔐🁀󿧿𛆿󰳾󸒂򏧾􍺘頋􎁭󞓬𛅑𳸫􅾟󑴋􀺰񠹈􊁰󑣷􌅯񁷸􍃏񡄀𝬿񮐐𖁍򁐭􃰠𑘷𤎎󻠗𝀠𿗦𲾑񠟭𘊟򱃺󻄐򞘂𖀏񼗺𒄠򯜂󹁞􏨁􍁐񀔄𙫿򯔊𚄮𐈇􊺪򠃽򛿯󱘎𜁠񝷥𓿿𞻾󤲀韠󰁼񫃳􈾏򐐊𝽝􀤠􌄯򀄀󻽟󁰋􅀡񀇶􎀎򬤏􏀰󀄔􇃠󞟶𔀿񿤋􅽑򬈂􍀯򎼿𕽏򿰑􋽱򐨅𝿏𠤆𨾰򐘎𞷿􏸂𕄐񁃿󴀰񰷲𘿰򙰌􌽎􏒄𪻯󺬈𚁀𨋷􂿞򠼁􏂐򰴁𥍰򝰆􂲯򠴉􃾀🸃򞑿𞐀􋼒𠋥𫿀򐫶𖂿􉈇𨂀򏖉𓒔𱀃𐀮򀴓􎁐𰐀􌵟򱜆𑾒򐠌𞿹񟟕񥁀󁛷𙁐𰛢􁣿󯛼􊂁񰤅􋅠򛰒𝀏󱄄󛁏񐋤𪾠😍􀀏򰌖𔾯󎰌񔂰󀯳𝾮򀌁𔁑򏛻𜁞󢈇𖽰󏤁𐾿󁤒󷽯󞏫𜾯񿻵𤽁񟜀𖾿񯼄􋼒𑈈󀁿𿨃󭂂򿘖𓁰𰌂𯄁󩯺􏁐񫯸󿹠򰿲􉾼񰀀");
static const Tensor<192,128> layer1(U"򀚴𣵷񌀋󫷐􌯋𓟌񍺜񉊼񏒼󓴬񠝃󛼦𚯚񾮦񍍷򬜼𭒲񓱰􉠓󋲼𡏑󻿾󌋉󏀼􅒽󛳾󊂓󭹺򢯛𕵺󍲠򦂽𱯒󣶊􀍃󭄠󢮮󔴡󍙰񽴺򛋲􋵩򺑛󪸽񺏕򣹑󈈏󈆻󞬥򓷴𒲛󗩼򲏃񒶀񍹺𴌽󸽎󃵾𓴣󉻽񶯏񞿚񍴊񄐽󠵇󣷄𪬳󪇊𺏏􎒣󌫺򹐽򒿕򓶖𞠓󆦭񃏂򢎪񍃅󯔼𚯘򳷾󸣋󩈖󱯉󋉻󍻮𻘽𛊛󓷅򇖣󥌳񒏒󣶇񍍲󯰻򫎤󳵗񇂛󤼳򭯌􃭨󋰦򝢼񯳸򫱐񊳳󟻯񫏃𻍯񍉱񫴻񁼠񳷖󐉣󩚥򒏊򞘕󍶥𽐼񁈑󛶫󓎃󑂁𝯕򘰿󍡹𱈾񸪛𳴏򠲃󭝭󟮷𡲳󍃇򸾻񸻈󓳐񣀫󧮸򆏋񡆍󍧠𩦽󮶒􃶘󰧳򶞝𕯗󚝚񍋫򌸽𾖖𳷩񍷃󬚃򏏚񠀤񍇑񞘼򑝓􋵮򌢣󢂭񌏒󁊉󌽣򄖽񘁙񣰪񍊳󨮾򡏍񾚛񍟗𹈼𦣇󛶿񃣳󙠑񺯗𼐜񍗌󵨽𿂉󓴗󡔫󔍇񃏖𷄅񎏞񀾺󼖍򋰐𪶫󝎆򬏙򆾜󍎃𛐼􊵊𳶓񏌳󮳯򬏕񡬦񊼟򂬺󈟽񣯏򿦃󌹩򸎶񓴐񋖬򲌺򎏨𣮧𝈓󂒔🎰󀨌񋌳񴼻𓕑𓭗𻌓󊊕𣎹󌑀񋃡󵴻𘻢񃨘󏊣򱜇񀎡𰮏񊖝󾜻򘅹󓭎񅉣򽷫񁎲񛸯񊁔򄜺񯢚󃭎򅋳򸆯󘎵󌜟񊦾󢀺󔍂񣮼󭐃󀺒􍎭󃪽񋍄𥨻񣴢󳨳񖗓󏧷𱎠𺥂񋇈򇰻𠈲򣫈󍇳򳚢񱎵󸥻񋌰𦈻񏻟񃫋񻽳򷓿򞎴񷌚񋶞򨤻򹒣񓭐񹈣򻥩򕎼񾞣񋩒򣀻𦛩󃮉􇗳󎸺񁎠󖭗񋫥򢀻򿨐𣭄󎝃󃱀𖎱򊬯񊴖򺨻󏵇𳮱𔅃󀣓𒎾򦬣񋠬񢰺񄳤񃯾󹇣򺍮𷎣񫺥񋤤􉈻󆕖𓮤񖉣򴙫񰎵󯹆񋥅񻀻𦾢񳫪򰍣򹨟𲎩𶘪񊺼𒀻򲵔󃫞𱋳򶨇󖎮񗤑񋢁󋸻󷐇󳮖򆆣󄹐򻎳򧀺񋴨󇄻񮈠󃬍񙗣󁱨𷎽󸌇񌏳񕄻𷖡􃭊󄱓򾿝𳎯򟘷񋞳𒬻𷺕𣩠򁝃󌌀񱎸󋼯񊋌󃔻􄳢񃩳𑊳򶈛񱎾񛛼񊣿򲸺򐓃񃨁򒘓󋯺񠎳􀜦񊳍򒼻񞳔񣬐𻬣󍟎򑎾򡐓񋹒񡰺󨳵𓬽󘁯󐓸󎽠󎯨􅂏𐷷𑰮􈜏􌾰񁄖𘾔𰵎􁁡񡷷􍀱񬼀𚾓򰈏􎆎򯬕󿽁󟜋𜿡𣄘󶀟򞽆𐾠󯌃񅾀𬻼𞾕񟛭􋰐񠉓󿻜𓔚𞿯򀨘𙅎󯯷𝺾𯛵𨻯𠸷􊂽򞫸􎲟񯤇🁰򯔀򴄲񝷿𩁱󔐃𒽢򐘂𕀠󰿭𞸑􎧾󠂟񢴋񞹲򉸙󹇐򿳿􃡰򎋰𾉟􎜀𲼼򮴎񜀏񰫵􊐁𳰼𕸠󏣷𗸣𡐇󘮑𰋣򯂟򰧈󰺚򟾱򻲒񐋛𶿲󑫼𜽏񟨄񉢓𞳚𷿎󏦹񔲎󌋿󮵂񀘑􌄿򨧯𰷮󏈈򦔳󑭎􏊵񏓫󿤂򌰤𩅠򛾁񟣝󠸓󤄸񲼎󮭉󼾁𣁝񹟷𡎓󻤔󫈍򤂽󵠒󭜎󒶓󱰉򲰐󾪟􋉫𵪞􂹀𤛊󨻚񛔐𪱱񡈌򏀞򙣯򻀲񰏃􃉱󡪓𣑞񞛴񴴢򪇮򑯰񾻘󧹽𢣌𓢟󍋧𳄁𮃽𦽎􍼐󢿰򭨂𜶂񝻸𴃲񳊻󾦠򀰍󬼓񯌉򳆑󏈍򳄑򁜦􃇠񋿿􃡒𡐉􎲪񰓯񄼞𞓮􎾁򲏿𩖪𠜒𖍰󜻎𯼄󾟴󃾟񄿵󹿟󏯓𯄀󯐤𙐚𯜅􉾿񩫽𲓱𱧖󴿀󢳼𑁟򟿱🁿󏟼󼁍󿔧􊾲󁸚􂾣𬰟󿈒󞺬􏄹򐠅𳩃񾟶𥂏񏛿󖴟򩳣𻁭󓋂𠿐󲸑󹺮𤈉򟼁򡄗􎒠񰼄𰇬󠀄􀁟񢺔񔸐񌔙򳠒􁣘󜻏󍬀󵂏񓼋𴠞򡈜񒀠񼧰𕤿򡈜𡊪򃧲𰄭􋬆󽾳𬖆􍄯񏨞𦍜𽃺󿾟񰬤󱉾󉔈󻋞󲳐򩊎򝍐𑐮򰸈𹩲򚬛𠉅򁋟𬻔𯗨󻓕񱋫񎵳𹬦󬹏񱻂𦺝񟟀󂏟񄐒𬀹񐐗󚃐󡫋󺑜􎷵𓸎񳐛𕿱򀴉􄹿񴃸󭳚󫤻񐓭􎂅𪹳𒑓󿃨򰀟񡄩𞇱󺵿񑬮𣇾򒠘󰮯񮳟󫐮񞧣󱻒󿋻󴿢򄳨𓄿񁲌󹸿􀂁𮵀𒌈𼂏򠯙򑀠􍴓𥇰󡨫𰌓󰔛𡌎𮏔󗫰󟻵񙼑򯏏𛑑򞦢󱾊񑫶𒃯򐼋􇩰򂻱􁏡󲨝𒊍󒌒𼃍򲪶󽳫񰟪𕀮񫬊򗫑𝗬󉻋󲝋񚍁񲗗􁂣󡷲􆈰򞛣𛍞󛘦𴍏󓓲󮴍󌕖􏉏󴫌𮱑𠌥𴊼🟿𮄡󭷇󸺑򢄗񊿲𣿥󏌍򍐏𶺑򤿸𮮺񾖐𯽍𱗦󐼟򻗵󧃤񑮪𴌐󝛭𓔁𛤟򾂓𰜯􇎞򠈠󧭙󢏘񅈁󽳜𲸐񓊹󐽍󲤆􆈾󽤡񆺝󏧲💐񚆺􇫎򞎸󮁝🌏􈂉򣐡𸼡󐳾𺊐𿋶𗋢􏨴󸸲􁇨󅃤󒸃􋄀򾶵𙾟󠋾𪍐󯃇񁷳󲣘򶧮򾷴󳭰󿶹𦴠񰤲𙷘򑈉󓪿񑸥󳧐򠂱󹇝􃆩􃳱򱻺􍫲󀜖𚈭򏫪󭇌🳵􅃠󩣯񒺍󟏕󿈋𿼟󩋺򑏗𪃡𫤉󰺠󟼮􃶜𢀎􅺮𠰓𐀑󿌘񔇡򂠁󳈐󽇼𗇻􂓦󆃟񼸴􃀁򛄄𛔒񳏤􈊁🀜𜀐󩸓􌄀󁛩󞯟򀐎􉤏󯼂𛀠򿣼𤵑񐼑𣵜󐼞󯾮󑸂񜁽󒛩󸂰􍣴󔣝󬳑󶈜𰏅󁂮򭁔𺇛𓠁𡵁󴀞𮑽𡈕񘁏񀽓󊼯𢔵𬮏򋴪𕳯󬟟𛆌񜋬􌿫𺫙𔅺􎒽󵬎񌣋𠱾񀄩󨳑񐰒󲉜󢬙󽃌𪈬𜦐񿣕𢤝󱏢𞍢󰪃𘾏􀔉򝊫󻤏𝁾򉨆𿇞𠼦𛮐񱰓􄴀󟏶󵿽󛰋򿀤򤠠􀼠񢋁𡷰𱬡󼈿󀔎񒿏񏼂򰀯򯿲𧬟񝟞𙶐򏨁􉈏񓜄򗅿󱌌𬂡񰜾򭻍򡲧񖿞񠻥𒻠򱔛􉸯󱐏𔠾𳎣𢁺񒆡򘉱􌼢𞆿𮤧𑀀󎼙񞧐򠬄𓒯򰈅𨁁򱃰𓻤񬖚󰂰𹌄򮇟󬷾񁧠򎴪􍃛񏸭􌿈򽤈􊽀𠯾𹃏񻋺𛂀󯛎􁊂𐎒𩃏򒘥𲿠򩵍𝂟򯔌􆄣󭰘񇻽𬻕𯿽󁷿𑇑񡐖􏾁󞺫󫼺򡠕󴺲񂫼𤫘񰓶􋇱񐤌𤇁񂎘􁐠񣞜󷅬󲄏𨁁𯻨󋸰𜗿􂿮󿷶𨺀񏀚󻺿󑗺􅆏񟏪󢱑󟧬􋋰񟠏󼭟󁈄𛽫󮬐񀄢󐘆𗌰򲃂𯵒񀬛􇒐򐈗󲎩򘬪𽏍􏀇󺇐񐤌􎺐򠃴𫷮𞀐􆀑񬟿򣉿򃓿񑽐󣃛𐸡񢑌􊫻𰔋𒸻󱃨𰿠󣛺󽽡󑁊􋭝𑈘󲠻򠕆󨫯򁤏𕀏񹯵󵺱񁐬𒸟򲿾󷇭󐋘🁰𞯴򧷠񘇵󟃿򾣹􀾜𿧸򘾿򬛰𷁡𮜝󭀿򢯗𧃯𿬑􈄱𮴛􆂞񐜕󧵂񹼘𐷑񌜑󴸬񭸝󾂞򰯴𚷱󯄏􇸤󃒿𛭪򔹋􋄡󀅘𪫣󓼝󭲃򯹄񅌠󯌮󧉽𲙈𴆰󞇤􋶥𦫶󦩿򾾼􂃪󿍄󵷒𜴰񘽩󋖳𙽋񐵞󏓥𪆯𝻯󄔍𮓀򾘕𪆟񑐔󆵍􀨱񀷀󃈁􊬯񒕛󇸓𿆴󚳎񠬤򣅠񘆠񛸏𰣀􄸁򣀬󺾒񰘴𠌜𤎫󧶁𞁗𫴀󭜌󨆛򱨔󌵼񊣶򽖍󻼸𢈒👂򬹼􍼇􄳍򝜇򙁭򁪠𕋙򟏰􆲡򿺱𤅞𺃡󬸟𽛣񖺏񀘎򸪅񠀍𻂅񎋨񂿮𽃃󯋰񄜞𸷁򏄉𗂮􁘷񊱓񌇛𪅪򃐕𜁰񴈦򻎠񏻼􏃠𰴁󹀐񁇤󾼞󜔒𿿰􂈓򵮏񅰈񔏟󯠜􉄡񏫼𚿱񁫰􆂿𠯷􂿡𯷱􇽰򟵆𜄑򿇰򽾠񞧡𖿿񎦔􋁀󀏿𣿫񠌓󓄬򴠩󶽐𐻿𒾁񮸏􏼱🴖𕅄񿳵󌆫򏣱󽯾򰛭򸾟𯼐􍯏򲆝𗂱򮬮𧅡򒔳𕴿򱐇򱢎򫀊𨅮򲿗𤮱򎠣𲁢󁌌񕻳򡧺񝺎񰘘𴃠󽈇󼾏󰯽𤻋􀬐􏿝򉋯𣰑񲈟𧕺򁠎𔲰𞰂򫰀󨴢󴎐𳨇􍻿񀐏𹵏򿐕𐁽򑛸𾅰񭜉񥔬񞱂󳆂󝀏󺁀󀚻󪹾񳀈񍹌𼼕񆇡󣃴󬇮󟛾񖾱񣻶􌕑󡈪􏕹󢟧𸂢򚘍󗇃𳻢񙿟󬰛𓁀𽊬𚄑򀫴򦇎󁧂𶊾񰧩𨂞򑠉񡾁򡇫𚹻򊘵𭐑󓐈󼋸𮧶𡁰򰻒񃸿􏂿𑳿񯄢󝔽򐨜𩁁𫨯󌋣񐔥󸹰󰜈򧽯𪮺󠉂򡠁񀻡󡢾􊬴󮐬𚹪򭵋򼸭񀗉󒫠򪓦󖯝򥏺𗠞􏄌􎋭񀈐🰔򾼉􋁻𤀐򑊡򐇉󹃑𭻔񙹝񓸖󱼵𯻾𣄠􉴪򞯏􂚻𝹱𽲿󷉾󞄎𸉋󤄎񆽮򠿔󾻢󓜩𗏟񓷍𪅁𞻳񕀲󄷝𘵿𜛗𑁏񁜚𧃟𾆠򻇾򐒲󲶪󼼘󛿭􂬆𽳟𮼓􄼿򮜵𤇀󯰍𲿽򀟫𥺾񮤑𔹑򎴆𡱚򑠋񔵝򹿕󲇁񾄔𡺒󿾘􋌼񾼪񈄸򰣥𡹯󟰥󼺍򾼎򯄰򯢯󻅝򱂣򰾎🁯󚻽𰀴󴂢򹴌򸯪󐷪󳌂򢈝􋃬򢔔󫂌󴜮򲁻𤈐󪂯󐄉󐥞𒒵𑼛򯞓𯁱򹬂𑀀󒰉󭽡񯋸𑆯􎮒𖼀򱟏񑷟񴋲󲩭󅫹𙾡򌻸𐷞񻣷󗾱򄴀󜄿􀣷􈹢򡫽󨽠򷸸𴿝񌸍񎄍𽴇􎼒򎚽񚾑򠌁𻡀򌧸􍂐񮥗􂻐񟌈󺀏󿇼򲱼𝫻𕭟𾾻􊥰𱀔􃀰򐔅񂾻򿗼𭔀󿜕󻂁𿨉𛔰🻭𙽁񠟨󱀯􂯼𐾯󿚖󹯫𐛼􀢰񾧹򯻙󩋷󍒰񀨃󼁿􀴃𤾡񠈆􁼡񠬁𔽏򣴍􋷮󁈵𷀰񚇧􆁠򏡍􁼰񽨰󲏾򸇟􁔯󟿯񘒽򒟴𶃠򝩕𱼻񑛥򲅯򢟌񡊕󉔞󒮮򪠧񤵌􏘉𓡎󁲶󪄞󀟵󋍵򞋝񲵃􉤓񒑴󮉍𿷰󏧍񉼃󲫿򭧣𝠬󷍐򬼝𤘵𯋆𜅮򟌰𒸨󲐼􏽑􄴁𡆜񣼃񌴓򁴁񇷞񹴚𔿰󯳰񊂁򢄊𛁎󿋷𚰭򲗩􌂄򀿃񘾟󟭃󬿰򱗸𤯰𘔎􋥉𠘂􍅁򟏲𙻣򿀆𚂠򔘀􄀟𿃢𐻮󾤖󾺜󙸀𠁌񏓨𗾒񙈄􃰍𠛭􎂞󟬐𖺰𰋽𐽏񐀚􏪰񟣹􆇽󟄡󹌏󟶔􍽏򏸎񙽻򝷸𐽎󴼇𘃿񯛿􏾟󐘅𧶻󰓷󻆙𔗺􊂴񚔍𩽯򿑁🮁򯭒򧽿𿔥𰁁𿠏򱀯󮬂🦁𾟧󾅛򯨏𬿁񾳹񞣿򏯬񖀰򐡁񌏄𿏂󲼟񟠈𨽰󀗫􌄟򏼒𑌱𰥍🾑񞷱󪀮񭏀𜿳񎻱􋃀񲴂󼅁񓀐𧑏򮸨󱠔󬦱񐊥񍸪󾧯􂼣󽧰󁊁􂊔񽅣𧊛𱂨􃂰󝌴򑶮󃾁􋢺󩛸𙼨󠦳򇅍򼏹𥈚𓡃񨆤󓔅𒋘𩧪󛄨򏾂󀜟񞠌򀾯󐨱񌉌񁋩𪳏󲓾𨱰󑋵󜿏􂛀𨕣񂝁􁃧􍰛􈳫󏥍􍿀򐏭􋂑񝼌𭃎󠏴񧏫𾟷𝔟񍫾􌬟󐲳𔃀𯫻󱁹󱐄𤾏񡇳𻆯󮯰𚐠򰟳􉿢򏔔𝁞򜳶􆄾񡺣𐟜󐸁􃹀􁈈񢀪󴃴𳧂󟈇􇆿򑄇𳃿񏧱𚆃􏟻􉃱򄌁񌇿񾠴󡁰򐘐􃾏򀋄􇅬򙓧𩮛򢠎𫈁󭜄􀶲򝭕󅎰𜰺𧩫󮋱􆣅󏜊󥿑𭗰񊄒𑣰󭄰񭀰𡻰򎬐𡆏򐷫󳄍򣫿񆮭񯠨𨿵񡣅󀻎򯫧𣽚񼪡󠐪󮮗􆾽󠋼􏿽񁤣󲃢򭹔𡻒񜯐𑄭󐟣񋄝󂛹񕅀򱠖􍻴򱽏񠃀򁤤𾳭򄘟􎏏𰰧󪭤𪘄𓺉򯠊񴊎񠏚򶍾𣈐𽌏󑐡􁡠򳃸𞱟󰇜𗅫󮿱󵁁򼭄񯼽񒃔􏿑🜰򤁸񰿙𪄠󯲵󪒍𴎣𩀬񰛨󤄀񯠉􉆓򀿼󴴘𠌁󫨂𯂎𒓞񠋩𾈍󐪛񮁏񟳠𚲀􌈅􁀟򄛳𐁎񑔊𕾿􁊱𿹎򀐆𧿖񴫶򵿤󛐐􌃿󀏧􇡯󠐃󄀯򏋱𖿞򰧮򯂏󎬃𑶐𰜇𐃂󿤉𭄞􍣮򲻰򿐋𕽠󠿡󶔵𰓿򺊟𠟱𛃀󿇿􂂟󁏮𣵰󱈆𢼢𱡧𩿑󰻺􏾰󰓽𐿱𩟸򤩡󮻧󚀦񁳬􎼟󠐃򲱞󾪝󲀰󔨢𜮍򢰅򳎴󔦃󤰒𽮃򏐓񟯤񥻁􏨍񏂓򰚞󈕢󃫺𝻒󳋷􁂑𣒕󆦪󻗧𷮰􍓂󱉝󔎦򬯐𢀂𡉐𮓠󗽰𜂹𒋡󏦛􃝫󭰣𮉚󜐉󬭲𿆥󨥟𿓗󧠛𯸄􃇐򢾯􂅟󱧯󱾎󀤄񉋞򎀃􀡒🧒𘩰򮹕󾀱󡇴􎼱򿷲򺌰􁋗󻅯󂀢􆬟𐌕𔃠򏌥𩃟񅄋𑈁󡞴𒨀񽼁󶯰񐬇򯀝򈠧𕥝򿤂𜄀񲌋󰅟󟻼𛼬󾓰󣁱𙈋𭎡𠌞󜷠񐼟􈄡񎔦󾔐𸛫􄫨񴐪􎾲򞇷𣯎񼔠󈐓󍪻󚻲򮘣𪠥򠘦󨻬񯏉󧁀򩯪󪂿񑰰𢰁𫫖󥹭񳴅󭶪򁽃𱹲񟽤􃶍񉏉򖈍򑿉󬯡󂈇𝩨􍜣􍁱񾤉𕾁󑴞򽼠򂴑𓅃򎠳📏󩌾𬷢󯫲󷯨򾟑󹁲񑈐𗃿󰏩𼿀󞠅𙂠󏌘𦿔􂧠􀼒򀵄󀄢󿤀󂇮󠨃󼌐󚠢𒩴𐼓󦈍󮯮󴂽󏛹𖻡򯗷𶹏󏊬𡻁𐜗􈿃򚫶􎿿𾯬𡄮񭚼𯻀𽃲🁰񱌅􂹡񠻿𛺀𣏦𝸠򠦐􍫡񮰌𺎲񿞳𘽀򐋗󳀾񍬊󮻐򹧩򙂢򰔒򑊲񛀥󰤞󎐗󶂍񿏗𙷫𾷪󩒟𱻕𞢡𚡂򢎻􃇤󋶱򐋱񠻐򮻫𒑱󤒵􉭞󟣲􉵯󮤂򤁭𒣶񖇍󟏳𻇢񅻿򞸐󏔋񄀂󞯰􀂲򮧻񫹿񾿗𷼳🺑𸿀𤐽󮂯򲈆򳻍𰋪󍣨𨄅򤯦𑝟󾿈𢗠󩚲𣏧𪄉򋓞񴵈𢈳󎈍􃆚󯰏𘅍񤎸򿶁񋇬󝌘󾊁񁔄𱽲򯒷񌿿񑨔󤼒򣤍󿡃򜎲衣񒍕󳠓򎻒󂯓򝀒􃀯񬤏򶠒񑻓𪏱򿰫󞑤􂫞򸅅𚌥󱌤񞑝񋀭񡓙𙰲򔩻􃿎򡊣𑀧􀴚𧉰󑳱𧇈󞴬𝰾󜐑𛽒񽳨󫀜񮸂󺃣񿄏򰒍𒏥𻈡󬨡𯿁󒀏𬃕𡗛򼻬󔧾񓯱󿋇󦴁𡻣񌭟󰐧񈊫񀀑󫒎􎤇󎂀񽄋񈾭𽰟𣮬𡔚󢀐󲜐𓻰򑈲󧇅񩀡𓱀򕯘𵁾򿃟󣽻𲌶􊀒𯛺𣿀󎾁𭹎󌟊􆎩𮾍𐡹󯐊󮀯򺨀󔆱󳘐󱁠򒤓􎄿󱔜𐾽􏈣񚈑󫤕󰹏󯐫􇹽򍷴󨂿𠳃􁃠񉨜󁱐𚃳􏧯󠼗􈁀񠘆󒂁򀣱򿂁򲏷𜫡󊗾􌹸􍨔󵽏򮷯𐀺󾲗񓿀򿰡񩃎􎿯𒺿򮴉𞍭򣠟􍾓𰌝𫀙𠋆񟇱򯋷𘓿􅰋􌇬񟰊𝹮򠯮􂽥𿸉􂿰򟻸󼾰񑒠􇽰󾷫𡻂󟗹𞂓𡄅𙬀񒳂𛑌󟸞𗾀򐨚𓀐𰜅􄽂򟜀􏶯𠏄𧴞󿨀򶁁񟓶􏻯󐟲𘿘򍇫􈁸󢓉򘃲񚄨󲂗􏣇󗼌򚓋󒈃󍟨񡮁򠂩򽑑򂾲𤪍󞴳񘑫򥻎󅳗򉨚񍅞򌾑󻌒񰘃󚇭󞧥򒸳󮥊𾥨𣖜𫉑񽎎𞉄󝀆򾹗󻐖󵊔𬾢􅒍񲊝񦢂񬂔􎺹򝔌󍦌񿘻񢴐󓣽󜿺󎣎󎹝󱀝𳧪񻸅𑾿𯛟񟂐􋟛𣴭𳃰񀥠򤧞񦄏󛘨񇈸󢮋󺿣󺠠󑋨򎾚󶯲𒠔󖈮򣶽񧿐񉻇񀂝􏫗񩃧􃠂󯵮񼏶򡅌򮱍𖅞􋷹𳁡򒄢񨲚󳽅𗈚􀊒򿡁񢯢󠏾𼻹𹊺𞰎󊔃񽏷󠬊򹠂𔉠𾯂􏿮󱐣𞿍󑈍񃹽򑷿𠻮󑪼𜅐𜶦𢾟򁼞򑿚򐏿􋨀󟯹􂂐󰣶􍢟𠨋􉁰򀤏𛁌󼤄𣁢󑦗𢣣󟬘𬄑󎛹򢫈򡜒󝣀񐔊𠾏󑳾𚺑󮷫𘾻󐘜򰃀𭋴󠆟򿜼𵄱󾔐𘺠󒳿􆼑򲇝𛼱𲴋񖄱󃘓󴹡񞫔򫮯🺹􉾸􀶚𒴠𠫩񂻾򿴄󑍀򌁑󼀁񿻞𘀟򱊺󾾟󑈇󠿑𭻼􏑏򠛚𡂠𰽺􇀯񠰄􌆎𱄠򼈲񀐏󭈿󯛪𠂌򲟬𦼐󂦵񎁱򂯣𔎿󽮹󽸐􃴡𧃐刟𔵡􍾴􂋎􁷧󞺠򔛹𬉑𰿶󲓼񈰎􍽪񱛩򣀟󿿽򙍝򱗺𤓰񥜠𜇛𱼀󸈜򏠹𜆽򱧿󽃯񰸇󪻏𠔬􇾿󮘑𥇯񰋋𝅝򂃻􈲙󯏗𕌜񝰽򦷿𯯼󾂏𡣭𐺮󩳙𔷀񼇆󮊺𑏻󪉢򒓙𦁠񎗭򜸣󒫻𝂯󝣲𠈮򱏾􉽰󐮮򝎐񯰏𞄵񽯿󅂻񰃭󾉏񰴝𖼀󟐜󢄟󟇫𰃯򀨋񄀐񑋺􏤀񠘓𞼁񀈊􊾏􂼁򽄏􀋽󚅎􏠀򪹐󾰐򚸀񀟷𓃿󟿪􇻀񑜆𭭱񏘚𞅛񯐴񂻐󤜚􄿫񿔐𔾑񲄁񞿐𯗼𧷐񐄀𜿏𐇰󷾭𤰽󪂐񽘅󙱰𽤂󇄎󰧣􋂫񿪮􄀴󵗻𐂯񟓷􂁐񬇛𓽏񯏉𓁿񐻪𬂠𞬒􋫟󺚔􌽠󸰒𑿐񰧓񣻎󔀓𙿐𡗿󩅑𐰀􉿟񲩉􇻜򐋿󫂀򄯯𲸾򠐉􌅀񯴑𔍑񝻱𯐓򾢪󁴼󀯁񊴾𴴡𘹉𠞁񉅳򽰚𕍾𩡕񜻃򂼝񗈾󯝍񣬑𓿢򶂏񴠍󽣑򣿿𘺊󄞣󶥀񹤘𴪿􃲔񕹒򫽿󬾣񞘉򾨾𽫈񎣰󣯢𓮡񡼒󄢢󿘑󣩑񂛵򻇜󒴗񦍐𰮬󞗄󣘈𛆀󍔓𢭸󱔀𜃾🿷𢻟񒳭󫹮󜟾􆁳𢛣󿓽󠼺񇇾񑨚𦿏󏻰򾼀󜰎󵇝򑨇𝃂񏈬􁼱𱼐񋺰񁐢󗍱򁸛𖄉񟋭󣽰񀊁󷇱񿙉󣅱񚻾𭈀󟔎􁁡򟧵𠽯񱫇󝉁𡴟𡒯󲎇􂅽񡨳𦯯𙄕𚺤􏊶񞀎񽟋񐿰󐔏𥐐򀟯󓋟𩜀𪺅𾗀񒀬𑵀󢰣󿻪􇌿򴃱􈅌񿐁𐏐󡗕􆺢𬬀󲋿򚧸􇹂󿚸􃄱𫷜𒮬𾐊􎄒󍷪􌦁𮜲󲃱𐰏𞃠򯣴􂑭􏃸󹄠񼠅𺺱𿳦𑁝𿒱𜰟𒚝󲵰󎰑򨷡𜰃􇂾򒌋𨼮􎿧󹾿񟷹񓪼𯰄񔁼򥛵󼀫񽰌𠃠𑎨🦏𠪴𐼰𐧴𬃟񠬊󏃐񯣿󻲁񀌜𡷋򠘍󽆟򂼐𬧟􀐏󃽯񠘹󻶢󰰛𱇎󰔄𗿟𮿷𞃏򏬑𱸾󰟳🼠󱀶󁽡𰒝󾂜􀘏􂁀򠄂󜰯򾬘𾆟󡣽󮃏񐠈𛀞򓏯􄅀󉏑󐭰񈳴򥅐󽸠𡈡򀔧𷁻􎧮󼈐󏰑𣀰󬤈􋂰񟫎􍽠򞿓򷀯𞸭𞈁񃸻󳻯󏈃􈂹򨨣񚄟󻐍𡁘𯔗𝻰񐛿􋸟𳰪󯄓򀼀񅼐񘜩􃋣񓀐򩃟󎠕𯷍򛛧𑁿񏏇􏂀򱜗􅃡𰸂񠁪񾤃𚨟򚬿𔍀𼣱𩽟򯼒􂂃󰄆򤕰🗻􁻟򀔉􈤠򠗯􏿽򀯧󫾠񳔂􉻐򯷀𞹐񿟵𛵀🷼񏼃󴈠򾂰򠠉􋻿򏗶𙃱󰇰􈵕𡇵󺾁񜏿񂂐򟧄􀾰󕃨𕿏󠦘􀩽𐗶􊁿􎸆󽼰𰌜󷃿򒓸񈺰򀥖􋯭𠰆𕪳񡘍𛿠󼛳򱿀󴒭𐽟𯐩􎾀𡞐𘽀󀤂󪁰򠌏𩁐򀛶􇻀񾭝񇂏򐷩􇀰񯣆𒲠򀮏𜾟򐸖􆁀󢃼𤿰􁫽񐁰񟃿􊵐󁧳􃇴򼳮𝼎󰨍􆻀󏑅𮆰󠠀𳻽󯇠𝊏􄔄󱳅𸆢􍆐򁏅󗉃𠚥󷈼򢷻𕾁񈛯􆲬򀈂񐉿򿰲𔃳󟿶􃀰򟓦𞹀󾯪𛿑񐐁􃷭𘨎􅈏񰓝𞌭󏟘瘐񮀈􏾡򰬠🆽𯸪󧆽􀸛𷀁񯘂𘕈􂘖򥾂󾴗𮭞󐤶񇂪󑻰􇻰񐿼𕺽󏗠𦼀𡚵􀏱񏻱󅂟􌐋󨾌񈳥􅾟􀴖𓑟󑜟񄀯󮬢𮁓𰛻򘅑񐤎􍸠򮤤􌀀򰸔𷃟𱘖𭧠񰨉𶅠񀒁󷆭񽲟󤄡󀠄𞂡򏳩􇼐񡸒󠵾󑿭𚅁􁃌󊿢񸇉𳃚󯧺􎃰𐠪򥈀􏩇󭄯񪴔񐆏𛽣𝺡󛎩󢻱񔨜🰾􉳴򣴏󞝂🿜񠜿𱽤񅌒󶰊󝛳񟿐󏀍𐉎򐖙𪆟򋧬񊿞𸳔𘨁񮞖򶃝񨸫󝸏񻰼񦆪𵗡񒰭󿸏񄊏񟜫􏹰򶔺🿰񐃤𖵁𰨃󠯮𔶉򾆍󿄐󏄠񎰥󦂍񟒪𰅮򏻺󆄟񿰐󢬏򁋿󯾡񠮚󲦟󤰚􁽾󀜅󲿎򀠐򕁿񐘗􁌯󏻿𒮁󐴮􃶳󁛘𧄑񠯃🅱񍈉𖣾🷻􅅠󠶩񜧙񴿍󔴾𭃳􃯀𮻞𰯑𯘐𓀊󱄔񐢀𴌄𝧣𯈸񆿬􅚽􎾰񐠨𶉯񁛵􂄲󑠯𚆰񳟲󳼍򀌦񈺱𑵍𐰛񐆘𙐑򱜃𩼟󱃼󉉒􊓴􍽂𤟵𙰢𞀌𑼮񠘡򻺿𭸜󻪀򲓾𚽴󛜉􏾾򡫧󽓟񾿜󚆿𒏊𥄀򰷷𠻎𠤆򶹀񑢜􊅤𿛤𯋂򽪣𗱋󁠌񍶎󯨅󶼏򰄀󋪠𘆦񩿁󢣭𾴎􀞮􀄳𺞷𻱐𜳩󌹝񢄗󖰂󺳠󐧾𒣛𜻢񼼊🿡񢏪𵄱񟛭󺌯𒿴󁆲𴃸󾇂򍣞񐷩򿘣󷿪󰔒󭿣󪟚򑹬󲊽􏺽񮻚󵑨𮔊𣎢򜠨𧂮񡇦􁻛𿏳𢏍􂀝󥅯𯐦󎈔𴌤󕃐𐐗󨎯󒔌񝓋򉯅𙺎𤣶򓮔􁻷񏑨󍮽񔴬𬻘🰏񐦰󍸖𾿴󚎿󳚋󠁿򀽈󳮎󭷳􍵊򐜧􏫛򅣥򴰌󺀲􏩀񟚁󦺭򋬯󸉃🤚􋀙򋉕󮨀𤐕񊃐򕴓󬽳񑏢𲸰󋏌񂄜򐔇􃼃󐼤񖸮󀣪󿼁򒌨􂇞񒀕󮽄󈴲𮿮򈷽񀈐𑔂󕯰􁋹􏾺򐦦🆱󓄍𣿲񯼃򗼰򋰌𛼀񌪢𣺐򟨐񇾐󐨙󞮿򕈘𓀯򪫻𕾿񨸟𓿡𒃤󓄐𯀃𗵂񮷸𖀰󂫳𢆢󪌎򞈤󎘋𥾔񐨀𭳠񰫱񁿟񳱛𗾿񞸟􅁀򭷺􋁡񀸌󑄩򳓹𗯯󐔊𐊠񡨆𑄁򟷺񂂓􀤌𼅟󐠔𤾟􀛸𚽯򿜐𓿣񰌕󻁰򉓷􆿱󿋽􆻟񀰆􉢀񯬇𿣙󉼝󓛀󡈌𞂏򞴀􎺐󿣰𰇜񡗩񂾏𜜂𽶏򰢻񊅿􂤌󻁀𡾬􂵰򿨎􄾝񱀌𭿰󯄇􍅠򬁄􃸀򠔩𘙐򏵧􋫺񐌏􃁏𨳾󉆀񂅴𐁐򱼉𑆯󑁡􁂏🤄򩃐𿸏󰦯󿬅􄄁񱏳񃃀񯁕𠾠񉫽𲇏𞓤􍂯􏐟􌂿󯬄𞁑򁰙񍽯򑯳𝐾󣿡𔸒񂈖𛹾򐔉􂻚򿱁𴀟򀛷򙻱񏻞􊻐󮯷󹷊򀣔􆾡𱀜𝂎𠠿񡼀򾣺𝋿􄈒􃓲𡄁􌇰񿫱􁂉򰛸󿿡𭣻𢶰󐬔𑽿񞨟񁼖󸛻𚾮􏜇𗏝𯾕􉽼񠄕𗃞򐨅𠅎󑃼𑼾򯇾󱃁𯟜𝽍񐘕𹣁񯌈𘁯򿠋󞿍𻛵𗉓񾷪󬃲􀑋􇧣􁑦򧨮񭃶󊅠𱜣􈶣򸬨󲒓򥊶񀼎󽫌󦎞󒋠󴿔𝌮󴻮򝯪񗉲򵇥󢷉󏋉򽟵񲌯񝔾𐗑􂈞򎳰􄕮򵎕󪠑񮇣𚈣󢾋񚀎𒋉􊧮󝳜𷁔􎃯󅪱񒚰􉆭󅿚𢾝񀷅񛎐񿌌𣔟󎍘󾃟񐩋􃵬򎴸󿿒󳃹𬌠񞰄󥌂񮠸􌃞񐧀􂽑򼈓𙀢𐨓󵊿񪜄𵄀𿴻𔈟􁏻󒄱𯷶𶃮􀋤􉿟󸘙􉁝񛜯򩆬򂬐􊭯򯄚􎽟󏻲􎽎󼨺񂆿񰻪󤺰𪀔􄃓񒫶򓇑򠇵𕮱𺺶񆹴񋍅󶄱𡐚􊁏􎼝񃼻񏏸򀧲𼋶󾫰󽐍󿄟󏐃󇃽𑴛񄠑񱟸󫇀𿣸𔯳񁜕󳷣🟣񛸐񎳲󷅀󌼃񕳼򀼚𩩁񀮴𦽥򍏷󘩐𱐉𥢱򐃐𚃃񁟲󨶺𱼟𜊟𨇜󋹎򞳍󍏏𩸀𪽡򲻳𞪉𡫯􎼽򰛘񔳂󴓪𯻐񅋹󔷡𿔖󞺨󟇮𼺕򎐑𢀛򉓧񢆒𳫄𚿮񓟣🁐𞬁󺶭􂇩򲸠􋬏𔪠򒊁󜳮񎥈󁽀𡾲󲊐𬳫𔰿𹬚󚅿񎀧󻼾񮼱󍸽󁬞𖊑򊷲𣪡򻢾󮁤󎠹𘋝􌃹𔀟􍮯񍂏󠳤񄾀􏿖𔄁򟛿􌪍񤴎𐿡󞶅􁃬􀫓񡀿񢋸𝫰򈴙𹻴򏟨𡋾񯻞􇿯񯓺𫇐󀏵𢾏𾼔𔁰񿀁󄂿򿇿󻼢􍻳𡔈󘐶􉻮򾔞􁿎󟏝􊀐񀿨𮂲󲘜𕈀󿻱𓂂󐀆𒩑󀛙𐱡򰣍󮽿򮯡𞿑񿧞𶃂򠜐𚪐󿣟󹰎󞷶񦀿𲬍𦁨󪨤􉋑񣐚𚪐󏫂󦆠򠈗𲿰󯰌𐽁󿰖𗨔󃯦𞠓􀗬𱅱񟘆󵐲𐿻򾅯򱗨󸶿𒧎񁁮򀴚𤁓𡸛󬻞򍳻󰺯񱛂🀼󱃕򠿡񺶍􍀏򁳾𙁎𨓻󬈐􎄃𸢁򠰗󞺀񏬄𥁩𙳍󾹾񾜃󖱑񊯫𱦡𮌂􌄮󮙖𫅌󚯝􇽠񟟮󧷀􍏲󾁽򐢌􅾮񰀙񌀀󎴛󩺭󀡍􆁰󹐈􋽢򰿪󺆻򳔨񅁁󿤃𓁏🏪􇆰􋫂􌀐񑄖𶂓񄏶􃄁󓗵񍾾𑋾𚺐񙷦𝸢񃕄𥀢𱀐󽩟🔚򴒽󽀖𧩿񺚴􇷱𨒽𕿰󰯥򹺨󲀔𾰀󾓌􂀯񱤊𞶞󾣽𵽢󏬗􊀝򃇳󳿯󒟾𨊹򁔃󎽂񎿼󠮯󄤩񅳐𣈎𖇯񱫼􆏠񿠱𓇠𺨠𨄏󌇺󉻠𡠋󇂑𫸁􁾿󊄥󳸫򀀎􋈔񐘨𞾐󡔘𚀿󒯩􍼰񐗺󼣊󀌋𓌋򮨁󲁢𑌈𯂿󮐉𣁑񂐼𜆏󱩄𡽲𐜘󓁿򭰓𒱯򠀵𗾭𿽆󍿀󁆺􇾿򡴿󿴞񏌹󯹟𱣤􏄠򱤖𣿁򠯑􆀡󀧮􋤰򽆦𞄙񏔏󔭍󡈂􋀸󯘲𞾎􋓼􎎏򀋹𐊡򟯡􈔀񪇄𗻤󏶲𝀜𿾂󞄐󍟥󫉮򈓽􇽝􍀇󾹟񡐃𔸺񾟸𙂮󯛷󼉐򁔿𦃀𽻕񗲋򞋾􂅐𿼚􊥤𯅚󋯒􍫠󥃀򰷐󶻮𞌀􈈞𔜍􁖍򑏻𸩤񠸡𩾯󿰣𗃱񯷼򪼉񉃲񅈊􀳚󊀟򓘍󻠒򒟕񦧍󮵌󒃟󙳟󔵌񡨲󈃳􂢔𖪭񰤅򫕼󼻋𗴏򻄞𨻁󞿝󢧁񿣵󊍞򿧙󜡅񋥢􋃌񃿪𾔀򱜟񍲠񜴹𫴤󊋵󈼳񰒾𹇟󟷏񛇱󊈡𜴞򋧑򩠝􁤢􁍺򲏹񄼏򌯿󗲟󿴂𨑏󀄐𕄟򀟝𑃿󽏤񄽯􃸓󈔟򱰇򶧯򿀚􏿓񏄀􊃰󰠁󿀎򏣱𑽡񞰆􉺐򟻷󼺠𠨈󁁮􀰝𜬁񖞴􆃰􎤁􊾼򅛣򟃿񕓌𠁯򟷵𡃭󠰘𕿰򐌤󿃲𠳽񋾻򮯭󱧰󟼏򣽯󿐎􍹐𩅋𦸱󞦾𞨲󀇣𭀱񡜅󙦉򮋱𳃱𿂖𐌍􂘇𔮢𐔭򣃈򯇾򣨡򌛾󭽮򠣺𐦡󁼎󎿊򠛶𛶞􃨊􄇑𑿷𐥬񝸃󪀂񿸆񑯍򩟵􅀀񑃛󷿁񰬐󙻱󀌁󮵲􁜐󀆯򨯴򕥿򲰵񔊡󽼢񄽐􌯄󲵏񀘑𮷝􍔇񀃰𵐋󸂀𪔓􁯐񐀕𜱺𱜣𒢣򓤛𺇣򝬒򯻰𕆐񁿀񞬡𭺟󏗎𒾾򠻔𖋏󮬅󏈏󱄌􂄉񁞄󋽱🧟𭻐󐓣򖓏򂦠󺽯󏎯𔆏󯔀󫆏򠨢𧽂񪌊󶱎𿻕𣵔󉔗󓆢񑬅􋀀񞄷󣆐󎇠򲿒򾼑𫩱򒧗𞶐򼻇􉈤񐸗􊀺󏦳󟸁󩛯𚬑𭈆􈔢񏸪󫇁󀢁𘉐򯫖񃿴𳼉𖇑򾬻𣂣򁊸𝸡𩸁𞉟🛟񏓮񻿪􏰛󡣈񎼐񾳱򻄮񰴖𕄏񚧶􋽙򱚱𴡋𑱆𥭞񫎼󀉿󰐠򘻐󲟹𐀯󻤓󸽍񱴠𔀍󠯰󥽾򾠥𯾢򲐒𾼪𐜂𢎾󝜢𘐰򱜛򖾟󲜚󝃏񾳹󷆐񮫬󪵠񏟉󿻝񯗿𣾿􄠧𞿠𰈈񣇎򞜦񌦍󎛭􈄃񰛯𮁟󎰅􆅲񲼠󺩰𐤦󜿊󀪥𤄱󫉀񏿺󟘙󅼐󭔗󓰟񂫺𒭫񀌌􉁠򠬥􏾤𿜥򸿟󺰝󹫁󽘃𤷲򡋰𭊿󢌜𝁭󌬌𒃍񓼏𡀏򑸞􉋐񱂇𡼒󟶠򦼐󟼥𦿁𓻅􍂐󌜖𚺄󌳴󎄂򾼀󸻟󞟸􇄿󯜫𔹎󭼛𑆋񏀍􏾁󬸀𼊯󯟷򝽟𽰓𬋀񌗿􈺏󎈵𩃯򡄒􎻟𯛸򕴡񐧺󫴐񜧬󿂑󐦉𽏭󰓿󴶩𒀤󀹮򣃷𹀑𡔈𝄞򟃲𪇭󰰩󤉽򄔍𲂎􏒐󕃰󁠉𧐿񐤘􃌑񱜇󆄟񿌚𜺾񿔖𢾘𯜗􌏚񁄜󮄠󪤨𜱠򽳽󐇮󣷮𘁰𜬴𬅞󰟷𑀁󮰝􍿏񮷰𢀰󧊌򬲠񯴷􉮽򯵂􅏎󀳱􃀠񂷱򦾮󴚡􆃰󠳶𑾏񿇚𜿡🄄𡅱񡫳󫿰񯸚𳽃󟃞󉃀񟼥􌼠񏐾򿪑󄃏𰽰𐀒𒅰򮰎𚾀󁈂񦾐󂬎𔎟󓄃𓽯񽠀􋆿𠀀𞂾򯞄寧񼀭򠈭🷹𝭡𣀧𶡂𲈆𐪸񲫉􆶯󿀹𒱑𑸕𤸿񝒗󶨀򭴄􀇿󮻵󹼛􂠦𜿟󻬏􏁀񁀺󴿳𐴶󏾎񏴀􆻮􃳒𙶼񤺱𧾫򐘞𗈀󟯦𲁀򂈉𲽂𸼒􅶪􏨹󻧡񿼦񖰬󯂎󉉏򱄎򵿹򂇰􌈎򽣰􍉁󢼒􏉁񯯋󩮯󿗸󗻫򯫸󣀛󟼗󲋁򂚱𐒁󡄸򓆮􋴉􀀮򡃉򣃱􍯹􎃁󡛽󛺢򮸌󪅣󁈫󭊍𑧽񢏈𯂽󖿈󯃁𛵱󼫗𞀿򐗗𣇯񑓙񔍰󱓃𑳲񟔽󈷂􃋑𹄙󁌍󗂽񻸗󎧽񿏡􆇑󐘀𳼜󿼘󮸌򏐔󕀲򮴻􊹮󱛼𧀎󱛭󺂑􀇍󝅋򣰙𢹞񲿽𒾾򣀕𤿿𮏏󷃾򡼚򶃯򑓺󨈠🎿𝿑🼦𐶼񌂋󴳊򽬉􎼀񲏻􆼱𱜓􄀠󀶫𦁤𽫹󔽂񴛽󱁭򠶺򵾂񡜉𜌑𝠓􎽳񰁇󸴂򠗵󷅯🫩򷒚񐛹𸃀񛲹󼊐򋶛𗾔񏠡𠃪􀀠𢉰񰔍􎵐񯀛􂤂񠠟𛴸𯷚􇻬򢳽𘁯󁓹𥷌򯄌𣭞򭷻𘳒񬟲󓊮򤎱𬼐𾄆𮃰󿼫󳅽󐔝󿵾񝛵򞪐󁗣򴉿򸔉􃻿񞗫􍵪𿫻𙿪𑓒񂆍񰯟󭽭򬫼򜿟󱗄󰢮󀢬𘑋𒓞􆿏󒃹󋅟󯣝􃂞􏋪𠽡򯘻𘿡򀰥󤇀𐻱󿋰򯛒󸅉󞫐󊹎򾬿𐿿􏣲򑱀󐤆𝋏񭷻𛃿􁋧􂾠𐋧𤵂𝨏󽦎򡾟𛷼𒜜󘋱𛷹𝰸񏗎󝭐󮃆󙏠񲳻𱼲𱯮󠍘򩳺𦪓񌤾𪁹򁔷򘿲򯀀􇢝󯐁􈍱󟄊󵐲𡛘𴷯򝘛򹉎򭛽𬷲򯌃󾆂񍣯󃶪񁼖𓈋𰇧𘾫𬸔󋋳򞟔󫁑𯇳􆎎󍫞𘈱򙄭𷓯񂇨󻬿󻟐񀗾񼃚𤾐񮰮󅼲򪠡􄋽򐃪𐑡󿜻󺎐򏘤򳉿񠵿􊈖򕗬𰁊񍘋􀁀񁧄𖦄񡒫򵔞𰟋󰹰𮸜󉂾􁬀𖳳򐄅󞇠𰓺󱁝򖐚򲷝򰗥󷇠򽬔𣌂𑷈󉲷𝈝󚾲񰇰󍏏􏗟𦄱𐨣󜽸󱁅𲽮񱼠񉯅򟬹󻄐񚏛𞼁󮯻𩊐򼽋𖋠񑁋𿯮𙄂󖅀򳧙󳍠󭼒𝶮򣌮󰳻𾶨𩹤󨟽𮑯񭼒񌒟􏌂🺱󎎭󅁌󞼪򰂢󚳰􆂎𢴪󃿑񄛴􊾵񨟱󻃰򋻜𛸁𡜀󵼲𒄌󽊢𾣾񆈢󡤅𧅠􈧪𑒭𑣣󸌫󞯿󬇿񴗎󾂲𡄂𪃓󢈙􆊯𰬋񈬉󁤏𚀂񟮮􌃰򂅗􃆟񁨣󜇠򱔋񍸿򐸇󬇰𡼆𤒒𡰬𙇲񐷮񋸒𠜉𐊤𡪞􈆅𡗼􊎒񏻻󔺌򍌔􍰁񲧷𑿢🰆𑽟􀬤󼺡􎸐񙸏󺌃򑹀𰘋󻇓𿯢𹄑򓮿𛭎􏼁𺷌򶫝򬙼򂖰񑭏񾅋󊁎񢠈񧀛󠤔󣾉򒓓𑃢򳄀򹶠񒏛𘷾񭘱󪖾򭌚𼟲𛬥򾏿򐺊󷉀񎗻񉻤󴜦񞴔򌷗񬃭􏔔󆴰򛂨󴈟񭸨򏃡􍏤𠼨𮇎󏭗񛀒𕴍󱡇𻫏𙀫󕔑𔅿􏹈󰊪𪾌񑟳𩂟򪡌𚇚򃌓񔩽󿀟𢀣񴅃񈶝򏲱򩅽󲠉􋑠󊘛򈋙󊦯󳘿󎀩󺽢񧽔񎺯󡘈󨩻𣐆𚹁󢷺򰇢󄸐􃵌񦌣􅓍񊢓𐫻򒩶𗉝񒷽󲁟󭴃񧂡󂜃񖌟򝕇𑉛󍧁򙱧􂋁𤋰𑀏񌟺🸑𝍟𻃽򬕑󟠂󫴱󏽖􃯬񍔇𚈌𽀕󈴹󬀍󊉿󁽀𦑀򯚦򤄍󿳯󴺌󟘋𽄠󯇓𡃓򁚹􄶑񏫯􆇿𚼆򫍜󏷡򵽠󏋃󷩙񑯓򡇃󞔑􄂀󮫙𙏛󡓤󌴝񞓘󵂿򏽌򸺿𠂁󿪑񯿛􉿜𜷍𢾁񾿐􅄠󬸵񭇐򒭬􇁼񬨖󽃳󜋓󗮀񃌎󳖰𲤎󩲂🋁𖈕񃎰𱈔𞛾𝃞񊘄󸅐񯼐󐽐򠼎󂇱񿷛󣰌񲿂𓹑򬗞􎀫𲤤𩻋🋝񷄠򲻰󚶒󏻴𚂒񀃪񨆳򎈏򚀪󂷠󥶹𢁎񌼮򾿞𖄟󃓿􋿿󯗠𛼞󟗼􁅞𡧮򼲓󜴋𓸿񼰟𖾏򟶩𐻡􏤃𤿅񑄂󙩏󟳱𪀠񰃻􎢏𠐆􎂼򰋡𛅐򰔅𔻏򟔵􅌲򠃷󾉡񀻻񍨃񻸊𭐮򯼊􊀠󞿴𔾡󿨋𥽓񿐘򿽁񎻵󧤾򲔱􌃮󸰂𡁏򐅝𘋜򏸅􉹹򀧷񔅡񱻵𜉞𴴨򣻢𮔒𡏭𱌿𦢏󂐕𙃱򠴆𒽠򺗵𚀐🨧𞺲𢏊󼅰񲣿𝃠󞧼𾡟󁃹􆄲񮮁􃾟񿒕𚾰󝺆󊈂𩌛󨺏򯇻􂿡󀗼􂻏􎨅񞾿󂬥􎢯𨞊􇅏񎃸𖣁򛘛􏺫󼥁񜇎񠼎𰄐󢿪𒕐񿄗􌷛񐆧􌀓񞼳󃆫򠊫󆏐󰣯􈍱𣬴񁺹񰄃𠌟򯳸𑀒񯘏𩿁񝠆𝽀󁟴𪾑񾷗񒹚󒟹𒀋󿷽𘂒񍂚𽤔𿌩􎇿񠰁􉄯𭴆􉅮󾠇񋤟󾠼𸤬󏋔󉸃񡏯𲺿񁇯򧀴񹃽🹱󪌀􏊒񱌳𹂟󡸚򗋺񟷠󴃼񽰛𻁎󽈌󺆒𑝊𗢒🔗󢄏򯔝󱺲𿤉􀻰򡓴𵑠󀷶􌉻񐏢󿕢󢈘񙻠򀻹񅈑񀻒򜓽󢼃󲼏񲄐𡃡󱇫𞂯򯴨󫅐𾋇𞅙򱲒󞀣򽺍𙼸񁔇𠇰񙐈󈋍󞴜񎀧󢓰𕄱🐙𼼤򴋴󷺐𼄯󺱏󳬄񘂎󾴷𱔽𠘣􏟰򠦹𢄒򤳺􈈡𘱞񼶁򁯉𦪎󋶹򼈰񾕉𷻂𡛞􎼱񋠺𛺴񻣚򧳢񳤈񏂀󽼞𙆰񄫃𭆟󝯎𒔔𞘂𐀪򁷴󹣾𖏾񓋲𠼮𓁠󸊰󵄘񤧈񀅒򟸛𺁮򡟺򲀭񫼈򟑾񱐈𯪠𫺳𞆝񀀐𼃫󟏰򮾰񯄍𕲐󢓼𠂎𿧧🐪󿔈𣀁񀣷𘇑򐻼􉍨񀘄􀪞󮔩􆽴󲀙􆴎񋀎􆋰򟣿􈼀𰘓𶃋񁻽󦁰𜜤𷎀񏋸񫹁󔸀𧈰󁃄󱄐񠤁𓾨󟓺𘻁򐜏􇂏􋿋񛮯򯞊󽑐򏛝𐌘𿐊𪁐򪛷󔃟򪦑􌿟񲨙󾅐񁸍􉽰򿓾󷼑򏸋🬐󟳩𡃿󿩃񦁀􏈁􎃯􏴷򝍐򭀌𯁰򯳯𝀿򑠊𦿟􁓽󴻾񐠒􄆱𲔕𚼹򯿷􉷐􁇽􍃰򾪋򻿱𿰒𦁁򭼆󼂾񁐔𭀮򀓓󺽞򰸆󗽬𾃟񎇟񿐃􈀮󸜡🄅񠷺򧂱򝓜󾂄󰓾𡹁󀘓󺆯򿴡𡃏򢌆󉃊񒧾𗽈񐃷𕰛񮑍𬵬󞜈𛻑򰘊𘣏􂇾𵺏𣬝𣳀󯲥􅵭🤋󖨲񁄨􉅑񡄊󧾱񃜊𗾠򫓺𗷀񾳲󺺁󱌾􉧛񻀄󚻓񬠔򽷜򺨦𡊰󎻋􇷀򰻋󠁐񎜵󸂿񠛷󒽟񠌥􄮎󿧳𣆰񑀍󊽿􅃩򧫑񀋕􁀓񑳶򞨻󂓌𽳡񐳠􌀰񁗙𗻿󠈀􃅿񿒎𙂝𿡇󇦟𪊩𕸋򯧈𝄉󟗷󒻢𮯙􎴯󌜄􍈄𑗡󺸵􊘩𔀀󭏓󥉐򓳳񏧽􂣯󺹔򿞜󻃽􉛆𰃐񽜏񓄡򌯱𐊀󰏳𛮟󱣮󙽠򁿐󷻼񓁓􌴐𘷭𪾓󢪐󷵋񂟜􊉀󭼕󙀰񠞚𫉃񀷚𐈾􏈔𠈅񞌡󬔂񐰨񊹠󐯿𗣱񹄾𷄏𳜍󯍯񎨤𴽂򰄇󯐉𱈛󵏐򄤛𳀱󿨪𱂁󠟨𴆞󟯔𻫒򲰄񋷰󑐲􏾐񭇧𙀳򎰍𿉟󃬇􇘮󤊥𔪮󯨒񀺂𑌕𘐒󫩥𥌁𐋶𥾞򲠒𬉢󮗊񂕽󐏶򑉑򈏾񆶯𒒈񄷂񀏪󚄰󱆎􀐓򡌔𮍣񘵁󀈭񎯪𘑡񵃆󠍏󃏘񶂣򿿱􉋟𰊁𓉦𨙕𯇏󬏡𥬍񻰤󭒛򄂮񼅓򛴊𼈼𕊴𔉒򈅝򀀋񠛢󢹀󍻒񕲯񺞷􆤲򿮘𿌱񎗖񪘐򭧾񫿿󝆻񘪰󎠉𛋮񄗀󧉠񌭗񥤏󣟋򏵪󀟛񊁿򯗵򫽞򿈚𝼯򍸛􄃓򞤟𗂔򯈎󖾼𿥊󾄏󟧺􋂰󒛰􃇯򟼌􃾏📿􌼨񐣿𖂯򮃴􃷿󀐪􉿂𿯼𰹯򌐉𛀥񏔑􊰀򛙌𤻾򮤁𓿡🫭𣇮󱳼𤿿󔿲👠򟋏𪆂󿯴򚌿󐀮𕼏󯠚񀅩󛄊𠶶񭏺𯶌򞋾𙄏򏒒򰍼󠤛󦆣󯈍򽹀򋧪󲿯񎗓𮵠𰃑𙀎򠼟𣀐򼨲󉁎󂮽𡆿񰻵𓂉򡣫𩐑񡳪񍸮񟜓򲃡򐃉􇤒񤋀󟼲򽸜𠆐󏷦􂃿򾴢𐪿񀖺𐅳􁴧􄆠򿤗􍼢󞣫𑉂򍷾𫹍󀴑󶫣󂴋􌄿𒗦𗇙򴴺􏁌񍘄񂻐񁳵􌌐󀿌𡆴򑐄𵉉񢼜𠂒񴘒󏿀򽤆𞁯񏂴𝽏񠣺󌳱򤌗􏹡򳀕𔄁񞨤𒹻𻜞񔄨󋬊󪀟󂻿𧿠󁯶󴈀𤊽𢃏񿼖񠅚򿓶􂼝򮣪𝅘𝅥𝅮𿧲𕋲񩒉𐁾󲶼𤿠󼄖𮂀🼈򨥰􋤉􀐰𸏧𠄏󕫲􄾢򀜁𔺿𿃻񀼿󐓞􇶯򏀖𯨯󯷨𐼙󾨏􎿌񾼆𓃢񀖺𨂞󯀌𘭑𞷸󹵙򾃹𔅯𡻴󾄿񠬍􁆠򱠖􈲮𮻢򝅠󾠔𘢰񒶺𑺠𱴌󽂀򍭎􇶣󟰡􁂢򿴎󦉝򰀗󳼠𬏗󤰱򑊑􄴓񠅀𬣫𮠐𕾞󰯲𜽠񳳎𠿼񱃧𡾱󮿮𐄒񑛺𣂟󎬢󈅠􁔘𤁞𰿟𾌑􀘏􉾑󐏊󵅠􊷷󾉐񾰀󻽡񒫷𖀐򁧓𴍰𼬘𣌀񌜆󭀙𰬄󹒰󝿷🼼񡻛󚃡󏋦󿸐󟌁𛆱򎰛󵯩񼿎𖌟󮗋􀇚򏬻󤁁򀀀𩏰񙘛􊰾󁼑󾷣𯼀𒆻𮟰𛅝񯐍𖋰񲲭􇀿񰣼𑂽󯠎𱿘򿀐󧉲򛀢󲆚򑃁󯄟􏛯󱼾򿻸􊁝􍃭𗽱񡧇􂉉򟫘񑭿񓷵󻽾􀧽𺂜󯓹𨾱󯇰𐺿򐀂􆃐򮳄𾢈𠃽򱄔𘨠򘃉򳗮𖇰󰗫􋸿𾲨􎈐󰰣𪼀񏰎񨀠𒈅􏐰򓋳𫻨𠐃𡎐𺳤𘃰󁜘򟿎𰁂򘯙𠷝𺷀򏃵􏂀𡌀􎿡񽬇󗧱򡒭󺽭􀬍𜽑􃖠􌁔򾷼􋆐򈿸򝁾𰳾􌫯񁐖󴇟􀸐𘆺𾈲󓿬򪠝𢬲𨸇򑦟򑏽𣆄𑸛𓿣񋐴𞀰񴀍𛾃󐰀𔳯󼬺𡂯󯀽𚽠𥵄񇕀򻰟𘃿􎰬󪻡𘰄􍆍񚔡𒄿𠇹𺂞󀿽􂂑󱀐𢅝򰀋󎺭򛼄𑇳򍗼􀄐񐜘𸢀񣃖􏷮񯀓󹹃􂙌񹸍𯖾󻮿񀳥񉪎𹤯𜩰􃓓󳆂򯜍𲀂񻞲󷸫􀠞񒲡𼬄󆏬󀃟𷯐󋴔􋈯񀄅𕌌𑌿򼼯񁻮􉥻񠴠𨃎񣋸񍿏󭰺􈴟񌧲𴌐𞧲𳸐򜓹󘅟򟤤𝉏򎌫򦻯󏧠󒆿󾠅𔮀𰔋𴉜򢄖𴾰򲨡􌁟󛪔𪻿󁘺𣳻񱼌􏾌񱜄𢁢𕈈񎇱􊏙𳾡𑜤𝁠񯂤𞄁𰧹𩅡򁃚𧦾􁀍𜇙򢤟𓽀󏐶𿂽򯏪񃤂􎊾􌿀񑏩𠌐𰘫󺺾𿟋񛵟󪠁􄼏񑇞𜋄򿴫󾒱󑃌􎆕򠘿󾺐򿻷񂁡򓄰𬹏󼷰𛽒򬓴􏹿󑜮𠄊𿠕𚁰𑀝𰻐𥐆𩁫󂄑󿷠򠷊𔇬𿼏􆿿􁼛񂽟񏨶𗁱񳐦򶉌򭠃􌃯񓟖􋬲򸓑𣠐󏘀􈀂򯤏𠻰𢓸𯻓򭇵􏰂񱡒𑷬󁼖󉷞񟴅𯅿񟜩򯼔𬰈𚃑󒰔𔄰󏤬󸈱󑗝򾺍󠏳󕴬𹸏𡆐򞄀𔼐򯖫𘖠򀪪𨹮󡄰􋾯򁏴􄾐󁄉􁥠𱣬􅁏񐨅𒻱󬿭񅏠𿋷󓂏󏽅𹡴󑊣񎴑󰷹􃃀񟧵􍄐񒌚𣈑񯧀𰾌񿃌󨲏񎇋𦳞𠊬𝀫𥄢񕳀񀗽𥻟򑃿󵁑򏯟􄽷􍁍􂿿򔼋񦰰񑸃񪍡񡏱𕽙􏬚􎿤󢠖𚄯𑀆𨽁򟓽𓁿򿫠𑅿񀓝󿽿󏻼𚻿󾊤𞁏򱓺𙁭󋨃󉿕򪈍𖂿󏠌􀾐󐬍𓃟򑘘􉂣󠤐𓄛󲄂􋥍󏛬󤂐󏳼𧊐𲒸𕈀򠰈􄅯󡨆󪃯񱌴񪶓񡫴󻷎񝤀𞷏򢦒􎿀񱄡󡄏󐜛񃢿񑠃𩉟󮘇􈊠򟧾􄽳񁇠􂁞󿈍𢊲񏨗􎬌򀬇𧾟񰜧󔊃񊐓󨉟񯀒󳼞󠌄🍏𯸨􌏉󎿱𚸑񭜡􏂾󑀃󎿱𹇥󻾠𮺏𱪥񠋾🆿񰌁𻸎𞘖󵄒񴇤𙸱𞴖𣥴􀇹􉕌󮛰𕀾򂨆񀋰򄳜𒻮󀄛󹼰񂛨𠺡񿤈􂂮򭧵􈥰𱃰󼄯򯝋򶼰񁓉𞀟󋏆􄎰񲧞𗑯򀨎􈼿򱔘𕃢񰍁򛿞󼣸𘹑󠛕𣍚󌫽􂳿񝧁􍿮𾪎󬃒򎸤𻽐񝪁󬾯𮣾𑁭򄚱󓀔񣄄󜈓𯇥󤁬򰼓􍴐򸣰􃍁􀿅񎉠񎰎󶁑񿷸󻱏𴏐𰽁򒘅𚲁򓼔񖈎򫿬􌸩󑰌𔒯󑦎𰸄񟐁𚾑򀨑𲰯򂨙𛇬񯞯󿹢򞦮𩪔𓄠󣽟򱧕𐎟󀾁󊁛󒨎􁀂񯤈󽇾𞜈􄺰񐢝򭴟񀜍񓃚񛷿𑁵񬫯󾉯񀶷𝹠򯺍𧁀󠤃𗻾񯌊󦃯󐏷𬾁𒌪𙵁🸔󿅡󴟾󃶎􀣽򕃏񿼦򵎊𑪣󧀲򰻳𹿐򯨉𕆯􀄔𰅎򐛇𡻫𿰅𥄿􁌛𒾽󡏡𗃜􍫩񜩠򟐍𺩀𿗿𜻑󯫇𔋉񚴚򬂏񿋧𲽀򎗷𳆍򏬍􍲜𠷧𲈠󿼕􏼴񿃳󐀐򽋶𑽏򞮧󢽾񠣝󤼀񰘋􆃀򔯗􊼿򤔑𼀍񂣜􂌓𑬚𒻿򢓨󹽏򁰇󿋡􃐚󮀝󱌆񝄞󿟳񅨲񰟽󥾰𱘋𡪣𝤐󿺀񠖰񑉏񮻳󎽋𽸗󼽉󟸁𾀁󭃵󩍑𕰸𔊟󏋌󝽞󣀫򺫼􀠀󱻐🏨𑡰򾰢􊃄򁻰𜃟󫼠𗭽񍕄󲷏󐿒􋬿񟟰󦅠󏷻􈮽򗠞􇺐񮚪𑻱𯷻􏒀񮼜󨳀󰰪􈹝򐧡𶈄􎃠𼂏񱋠𖱛򏀁􅽓򰯳󳃟󰐗􀀐󬛵𿇠񐇓𦄽򀎼𐱮𞴂􅂀󘤄󦶀򀯙𗽯􎘽𠃐񱛀𩀏񟄉𩄝󠜛𧵠􏑞𲹋񿴫󼀟󰦪𪻠򬈡񦪯򠼻􊄐񰗱𞇱󡛯􉄯󑤘򓁿󃌊𛴏򔀨𥀜󞛮𱅯򑳿􎋔󀓤󇽁𮧽𮩾񟳾𯿯󂻴󸾣􋬀𙋫󿫉𖃪񰇻𺷰󎛸𷈁󎧬􋄯𑤇􅾀򰣵􅾎󒔑𲃜󋈒󬆰򌉉󯁱󏈣򼃎􄄈𘾞􂧭􃁝𢠑􉋁򑻕󺂭𿇯𛇝񟿹𞿔񫼎𦏞򀻿󵶍𯨬򜸀𡟪󶽎񿼵򖆯񚔎􌿑򠈔󧳯򎻽𹆏񂬰𑱞𿈒𔂾򟰋󎹂𬳠󴈏󽴋𖂯񒍇󛁠򽰵󰺯𝫿󤄰𱟦𣑰冗𥄭𐿳𳄿𰈆𿺏󐋾򒈎򟿮􏳂󮨊򑅐𰤍𔁀񿇟𨄏󀰤󦡿𰊶𓿲򠾮𝁠򽟕𻆣򮬋􆅢󹌟𹃐񰛽󶹿𡀀𒽮򏛿𜼐󁨳󕁏򄘖𠍐𒜇𽷿󐈣𚽛񁂣􂼼񏷽􂁮񁰊􈽐󂬄𘅏񰹍􂿭󿫿𴂮􏳴𘥟󭯹􊿟򤈂􅃢񊐗񕾔𑧭􀾏񀔋𣂱򮨞𖀐񟈛𒸲󠳳𜿓󯃿𫶂󠐍􋂰򿈃𘐐􁛐𢂠󱆳􎾏󯧵𞃯񟜆􅭉󠠯𕆝󼚹𒅀񨋾󴇟򿷽󥂼񁨖񁹟򱋴𷇀򯔃𧐟򏨜𶄼󿰎󿉪򛴘𵅀񝧗􉬬𐻷𼪐𱈙􍠟𳯸󽍯񏄑󱆁񡣹𤾝󁇺𒃙󎌭𳆀󺋰򑍐򰜧񔃙􁓦󼷑񏻮􉔿񿀠􇏽򰅙󜸬󢺰𮇀񯒳񉊞񠖼𪁳򀰥򸓬𡂶񁂯󀛽󘸟󌏊󵯬􁃣􄱫󾯄𐀡򌨍󪾱򁐂𩪿𹢏𖈋񭦃󝹁𬰿𜼱󋃊􄕯󻒤𸆁󯄧𴿰񾰜󻃎򠐪𓶽𯔛𖥏򼯓󼉠𹼔󽇱񌌁􅵱𯶘󍈐򑣶󋾁󄬶𛋰񲔅𴥐񝔌􊺩󝚼󝃜򐄽󲶁􍣻󆎾񢸝𓩞𿗼􍌚򐘍𬼍񟗚𤁞󄇖󯈟􁧍􎁽𪄅󁇂񳈄󲾝𞷷𡎼񫓏𕷩󑜦􉽯񬛄􃃎񄈗𰄯􀸏𑥰󯊸󬦱񎰐󃈞􏎨􀸮򠴍񠺛񠓯𕽢񢫼󴵭🔄􉀠𐧓񄇝󞻶򞉃򯜎򩷹񎧺󽿰𞙏𑾟򰺗򥁮񏤡󩼮󾌁󟀱𰇖𧈱򁈃𚂠𠟙𶋢񞛾𜪾􀓭򘏎󐆎𮬳򡛯򣇠򀇺𼂃򁗺𙅯򮌒􉥑񯀕􇁏󱩂򚼑󂖰𣽠򡈠𑽑򈸌󅐠򠷸𤨑񀤙𠇀򐃴󽃳𮈬󔄾𫈇󘁠𥰟񤖍򑈊𐄴񏂮𔼑󾫮񆳱򁈥􍋯򀘅􂀂󑗑𙇑񂘡𳽂󠿸􁷯򤎧𗾀􃣿𜄐𓡔򪾳𝏯󴁡񒓸󼇑򀿛𙎃𒌔񎂄񐘡𷽹񱷜𨲼󿧽󗾾𯼔򭮡󓢐𣶜􁶣𙣔𞷑𞰡򯛉󗐭􋯃񏮾񜌌𒍮􋫅􈳯񼺸𼽭򟗝󻑭񜬊𭶯򣫋󬡟󮰵􂇻񙇣𤁲󁄂򾨬󰋷򿸙񏿗􄻭𢜜󹺐𱶤󣰾񳼢𬄁򙿵􆁟󀛑𧿙񏻷󋷎󚐣􇐰𿋷𚂿󋯚􉇁𜎿􎸢󰠣𐄽𨵷𜅾򰫞󸿁򊬄𴿮񡇅􏷌񀶨󸴻񲇠𙾰򂋾𵽐򫣀𐼒񎻿􎄾򿾋𖾏򀌍𜁯򀣿𴍰󭢽󸅰񲏜򑶿󜂈􍄡󈌦𳷯򢁃󚃟񟤕𢃯񍗫𒻮󎇮򑂀񽤀􊏮񭶪󴹟󫜠󬸡򁘗𘲬𰺕𣾰󛞁񃿠𲪻𩏱򡃔􆅞𤋋𜵯򎋿񐂎򒀱𒭄𹏓󛲿𚻫􌌬𯈽󽀾𓘜񂺪񮴖󖎩󣗸󅄢󞐦󘊿򽪬󠦞𬗴󱋅𞢮󳼿򻹑򯷀񀚗󗅎󞺄󛍐󊔔𭋑񰜘񎞐񟿈𜈎񏠀󟾬򏈤󸽿󿱁𜍩󃠂𸅱񝏰򑭯󬦥񐁡񂈄򶐁𞋕񆊽􌸐򲵕󡜊򔾢𥶜񑴞𿛑񭇱򑧄񾴓񍵏񝆱󃂳󷄄𜯟􉐜􂢟񕒂򟬢󔴀󃻬𜊎󎕃񒲞􏀜𐄟󐄗􈐰􂢨񑨰񠓖񷐯􎲮𚼛򬾼򸖢󯴝𻵳𠼚󹕳󴃳𝡱򁇽𣺏󠴖󻂲򐇹􈻐񎷌󫾢񋛲󋦡󛔋򓬡񐨆𔂼󑫊𘂛𪄭􇿁񢏻𘄯򌓵𘾰􏲍𒁛򁌸򞾡𲇶𕔰􏛞􋆐𴔣𧅈񿢹󧽁򯗻𥾠򁯱𦁁񱔝􈀰𿊙𪿪𲀔󛂨񌧮𚌼񰃨񌀟󏐊𱬠򩪋􇿐􀲆􍽐򿰗𹊞󰊽񙾰󭏸𦀱򟪤󿇒񯲭󰎐򏟸򯻺󝳴𛤟򱄽󻳰󮉙󱽯󒿫񖺭񽼃򫽀𿇻􋀠𑜇𞭿򎄙𙻎񞇱򽫕񢛬󼭁󞻤󯂿򽸉𑿞󾌥􅈽𒟲󴀮󿀀𧒿𐋪󒾿򂄡󀈿􋀓𕊑񮯼𦈽򏤔𰋾񯋨􇼱񛛳􄹰񀊫𓹚🎏𐶃􏏭𭄁󯰏񀁐󋛚􆁰󏸗􃶰󯾤􏾡򰬘𕉀􁈄󻺟􏈝𼋙𿁒𤻿𿏓𭻑𔼼𸢿񟜨󣊰񟃶􉺰𾈝𢻑񾯠󶽿󮻷𬐠򋇴𦅻񪈃񄳾򰻿􎀽󠳚񐌐󂰄񉫰񱫟󹰲𜰆𶁛񐸘􀓻󐯬󤂎򯷧󼰯񟀆𜪒񽬻𜨭󣣷𘹂󀐍󰎊󱿰񝶯񟴛􄕎󌥃􉃁󲷠𚇥𻣯𚃨򐠕󊮒񍑁񆃱􍸮󱊛񯸑󛃐񢐅𣂐񼋴􅶬񐯓𧼋񚔤󙲡󃒊􎾀𑰢񣂊򞠍𪴿򢷮𹈤򒭏󽴒򝍄󳽉󀊯󳃿󠰋󌃉򫤌𩈰󁒅􉳀򾰺􊻿󟘘􊄃򱫯򢷑󌼢񛄁񴀪𙾿𰘖􄾠􍣍󙾱󟐎񎿁󑄓􀏀𰾬𔿐􃏼񽂡󃸘𥽿􁠄𑉀󮳛񊆰򞴶򸈠񎰱󦤤􂴄𒶏񻳣󫬀🤋𬳁𼐟󭹁󌠏𾻿񊴔󽵞󿤗󴁁𹗜𺀁򺔽𚈋󐀫􋼼񻠇󣾿􁋟󰷱𿔉𚺫񐧥􄆋󐌣򺽍󠷦󵁠󔖾󽃿񔿵􈼩󭶸𷌍򽨝𱁀󓛻𨿞󽌦􀀱񫭍򑽌󑇯򖁲񎣬􋍈񐐌󛃈򾳷󞴠𪔺󡸯𝟞𷅰򱼥𫁁򾗾󷦔񯀃􃌿󡷠󿎐𻛦􌀰񿓢򕿙􎴧󘎎񿄎𭼿򞰅𖂐񿣢𓾋󿛨󣇜򓯰𖄝񎈒􊀵𡏳􇡯􌔂󂲪𢳪𧬾򐠆𦧯򏗘􋀬𯬓􅿩񂈦󶱠񔗺󙷝򻗁󇁀󤇻🻿𰝞𕂢􏗷𗻳𿨋𚅏񑈑􊹠񴕒񎅿󟰼􉊣󀸏􈷬􀌃𡿱𤰉񖾀򏦴􂃯񞷩𞆠𥐝􆾾򰔉񊃮𞴂𪂠񐀃𖂬𮦿󉀯󡘑􉃀󺐊󱋿󽈽𬇀򯃯𛁡񑈍󽾁𿜁󑅏󲏿􅔏򾐸𕂤񯏵􎽏󿸂𗀻𱁅󷾰񐤥󎁝󰗙󩵰󌰇𾆨񫨚󱅔󓖛򨽪򼛅񔺰𯬋𮸏򀔌𘍒󠋠󵸰󍇽󜅋򿗯🸿󍛼🏰󱊎𗹂𲴄󦊉󐈃󾴣􂴠𕀘񘯂𥊒򎨨􏂱񏰨􅺀񒓨𣅍􀯶𐱐񠆩𠓱񰨵񂏱𑗀𨂏񱘞􏼘򢿜񲾋񾡜𒆰񽱏󝿅󇾧񕻬𜢸󼐾􉀏󩫏񈅿򓏧􇼁󸌻𡫹𖯉񫓨񆱌򚡔𡾃񿪨𿏂𢛪򑁥񮺠󋚇􅅨􈓮𒆩񋟼𵘮𫖜𔬋𽊬񺐃𬍦󒖸񊁿󢊁񊸞󊶑𲹮򘅉񜆰򿲋󵸛𲀯񆽭󀓾򱉠񀴐𹈿򱷫􍂒󐄄󾅸򰪲󴃁񯜚𵫡򛧾𿼲𞛯𢀂󁧽𞂻𵈠􄷿𞰄􅅏𒜀𘾰󰛛𚄱񿀀󐼮󢄫􀩑񝦕󪃐󊜞􊄉󐎪𼉉򂜗𤃝񐗯𤅎􎘈𙂁򡲞󤹫󰼄𘻳򯘝񈣌󠬇򵃑🛶󺥏򼆩𥿳񮣯𕻩󫇷𼂳񰈙􌄿𿯙𜑀󟣹􏩜𜫍񄉁򁃯󛁂󢈤􌬰󹿆􃹙󊧘𗊰𞘆󦽳󡻒󩀞񣌐󬳽򡗴񃹋􀈘󓦿𱠜𔴭𫨕𒶿񣜘𜲀򠴍򑴀󿈖􆏂𲀘􇆏򯻺񧲿𭞻󎋕󟳪𨴏󘮍󡓳򐴍𖹝𱘤󢿑񒯝󺻠􊌞󍃰񡮄􊄽򡐜􉦌󒜏𽾑򈬎󳅱򬻼󼆯򁠘𚀿󏐓𒅏󿟱󝾎󀳵𘳯󐐐𢸡񎺧𦁁򟿫𙀏򃸮򟭂񿦓𙈠󟧜􉃠񱇢󵿟񁣮󳿲𐛽󽊮񝾛󱇨򮌶𲤰󯤍􄋐𱗀󛾠񰬀񛽀𐟫𛻯🬌􍦵񘸛􏾍󠏂񝿂🷀񓃯򑘄􋬁𪀁􅁠񏘍𙻞􏃽􄀴򟏹𔂡񜜓𝹯񮞤𓽐󟤇􏄖󘳻􄁂򏄀􉴒󏰽󹺧𰿵𛃎򿟻𙈀󟯼𣼰񭜍􈿰󟷘𒨯񎬚󒰐🕒􁁐򀼍񇺓􈇭􎽒􏀒󽁞򏣚􉴡𠳫򸣍𑐂򙾘󳋷𱁄󫇹􈹡🆔𞖐񯢣򵾀𠈘􉀏󑏶󞀁񐬑􋂢񀓪𜿤𰼤𲍢񊄌򧭟񟤍𫋿􏮫񅹛󎶻󯇏򐜐𻃡󑓩񑇠𒌓󟤰򂓿𠁙𑒟򑿿􈶊𑸛󡈓𑀁񓄊󜅞󐧲󼺲󲣢􈇜󢃭󲈚󈰲󤿟񍸒򮊍󃓺񍣮󲣛􁻡󡝍𷈌󹐁𕆒򵴆󫀹򺌢􊐯򾅕󬧺򐀶򘻠𽧿𑪁󽈫𝉀󈧜𙼸񸣟󈸁񾫜􂆞񀳰󰨠񍈴𣆓𿨼𞐥񸄐񇁯󃟧𳶔𒄡󅹀󣿫񋥂񠗠󄸼󫶚󥏃󽰖񵽮󜃪򆪀󏠆򻀍𭉿󥾡󿈡󤏋񜻓𧳿􏄨󚖻򒓺񲻡񏜩􀠿򑒡𿰛񱒸󹆋񠶁𽏀􍋴󖉰󣣃𪺏󔇞򻮿򄊼񚊰󩐗𺠜򉢩𠻋𜸴𺺣󿴥󦩡񛓴󔍱𭎩򷵈򨴀񡅝񱂩𱊰􏴁􉂞򰫪𥸐𒄛􋀠󊬅󆰠񀌧𒧡􏧩𚏏񠼎􍽿󪘊𹀿񮛇𙃟󟠈􀿿􁆯𠾠𿿵𰀠񞓭𜒟󯘡𩽵񿄋󒀟󟉂􇹰󛒎𖧑򕃖󫃰򀠉𞻠󡘋􄁯𾨥𢽮󻴎􋭯񹔧􌇹𴬈􍪿򯇽􉺼򏯂󺈏򓃉󳼞󕷨𩐀񙐢𙄹򽿶𐼐𡕃󵈉󰑃󧍞𲤛񉥡񄷻𗂡󡘃𔄏񐉎𭈤򰼒󦂠󍑎𡨎𳾥󾽝񡀕􀻌𼳋𡃰򡐒󚬒򓺼𬫴􎠼򗂎󯰰󷆒󟃳􇾰񵋱󽴂񏔂􌆳󏇗𖥀񞋗񒽐񏬄𔸜𣼖󾂢񙴕􈰾򫈣𔒁򿓵󮻽񜼕𖿤񉸁󲲋񢌣󇁯􏈇𠮠𡞓𼈝󸄑󳸜򯫯򥾟􏣘􏬱򰫼􃆩􀗰𡊐񁠔𪼟󀣈񎋍󐧟𧪢񐠔󤳡򠰇𣁠𰮙򮿏򟘝𡮾𞨤𞺤񀶻򪶱𛿕𶺨𠩉􋁍񥐉􋴐󑇴񆊰񿏧󧲀򮀪𫼾𳒣󗼏񰈍󡉡񮿲󚼮󜈯􇾠񁄺𘿬򯠓󶺢񠷯󌶰𢯽󼀎𰷷𕈒𐣢򮁿𠌫𑽠󠠭𔅞򞗰󩁪𼐡񕍏𭠊󿂁󲠌𞽬󱐅𳂟𝚰󰅙𿿹󱈯񂌠𸏰򏔦𠃡流𕶐𴺑𑂏󀾡􊀽񑣥󴅑򰐩񪈒񬻸𓰒򮻳𕣮򢘩󽽡󠻿􊽁𿳼󜎯򏀕􆄞񿳘𣓏򯸔󧾊󾠆󷃾񍀁󰵱񏚗󺻫󎌃􄱰򿴔򡰂󀄌󅪾򲐃򨿟򁀗󱋒񎼅𦎸򡇿󹄐򍃴𞡟𓄹󲃀󭬐𖿠񟘧􉁵􏧸􈂈󠯷𥀐󟛽𦄰􄃻􃸏󿼂𧙤򠣯𕣄񠤉󾃯󫠅򠽯󋃊𓽞􀘛𒺰󐋀􇿠𯌁𐼐􎔆􈀠򟻵􀂂􁆻𨾿󯢛𓄏򾠔򻂀򴄠󞉏򮴞𔃀򐛪􍾀񱨧􇁿󂃿􂮁񻣭􉇰𹨂𓲾􀰄􈅊򞸟󨃏󰔁񍽭񾾴𜻎򮨁񔭳󽞫𠃵񳟨􃿃󭾎𘃟𡤆􉂡𚔒𐇄񰮞󘿒򌄿򑆾󒛥𲯡񉋯𘃞򮲻􅭜𾘾󰻊򩻿𝱄񤈨􌯐򄒛𴳩򑝉􅇏򐀛𫿰􃄄󴿃󏰂󝬠򏟐𞭚󽘘𕀲󂽐󷹾򏟏󽾏🿷𛁎򸯯􄅯􀃮􉅯񐠀򽊒󏴆񦄞񫧿𐁛򤜟􎀀򰯐􉿯򰛰󌂯􀋾􂁁򯰗𬂟􏷾𛹠񏬋𒁴𠨕𐁐򩛶𐦟򰤏󩂠򐶝𓶩򡐎𪃏򰃱􍀿􏛪𑾐񐓱񀌯򠗏𡿋󱤕󈿎򐘷􍂺𑘖𗁿􅣵򡃁𰸓󍾏񿳼􌆐񡠑󵅽򔆢􊂲𭬍󽌟񁐈򠀰򡧠􇁂򀋼􁈃񔐎𛼜󐸍􈽍򹤡𠄏󍼇𖮞􎌦󀺞􎳶󢳰򯳄󺃰𣫷𡼝񲂹󧳔𠗷󯹏񌗻􇸑🷧􍂽󬜛󴂱򽄃󯵾񢼜𦉏򡸻𠁐򁐂𭦲𘆙􀈀󡷧􄼐🰡𖄱񾘅􈭎򝟼𠿏򋆸𢑀񒐿􎾲񱀧󋄃򡰍𷹑󡠌𬇠񿳼𓎀􁈄𡾄񠣫𸀾𮤇𙈒񠏳􏤓󎸑𖵢򒌃󟋘񰿻𛮾󭷝󸼠󯼗𤯠𿀐𯹌𑏻򪃱𠏷𾡏򐢠𘽟󱻦𩾁󢗍𙄒𰃖򼩤󀃪𚹲򒳹𢀱񏱓󕳟󾪿􆐙򏈲􎸄󽼷򑹾񉳮􋆠𺉁󫂎󂋋􊉏󟓦𓼱𰻵򦽘򯗷󚦎񏸑𔫍󎱟𳿿򢔉𔅠𽏧񜈬򓢭🬿󟘎𑶎𱄇󺁓𢰮𻄒񓯫􉮠򰇚󶂭񢔕𷿾򂘔𔐾񱳷򑈟򂀂󐈁񑰝𻀱𰯣𵳊􂊺𷈁񏞚󗀱𒏃񥎁񮟻􂪁񋘥𿤭󮰁𒎞􁫉𸅌􁧹􅅟󺟫󪰠񍓿􈈌𐫴񥻤񹟹󻅻𞌕𗮤󝋭𔍃󭄊𝷟񐿭􇂽򞛻𻾟𺯊𡬠򮄾􌧄𲜛𭤓񰔩𠺿􏰡񢃽򾰎􆻑񤇯𞶍񡘄􏃎񐋟򯡌󀳫󵽻򡘆󈁴񵈀􉁎򀨟􂷰󐴦𪁡򐸣􇅠󟋷􈃾􁌅􌸞󟓆𯋀󠜀𝶜󋃚󃧯𱇸򱶯񑬀𲨎󟒾󀸑􀜖𩺰🼋𖻯󀬊󶴜񳃪𑃩󯎷񎹐񀘪􋺨󮧖𝽾񫈰󤑰󡬀𮢯𐻼󪀞񞞾􄇃󨔌􉿑񢔚󎷒𹸀􈇏󿇫𕽬󰚴􆹉񭘌􍀀􏫽񚽀󾧷􆿰󿋕􄀂𲏘󟄏􀜚𣻿򳈄𖃑򏸄𖃨𫸅𠄌񟤓𛃯򰇽𶀑񞨒𒿡񀙇󿇠񠨏󣅮򻔬񂷟𐓹󅸏򮄊𬨾󏧞􌂡🿗􋃒󑰟𙁯󯔧򜇨􋯳𐌠𣞒𡾀򫕝𮻒򠸛򸀈򎴌򛳠𑈬񈁿򐀑𭼑򱟲𘾌񱄖󅽿򞧵􈾳򀱉𒦭󰸈󼂰񡘂򵅿𛗷񊩡񑸀󤅠򀜐󿿂񟈭󾺴񟠦󭅞󱰂򷐂񣜶􅈾𜰝𾁐􍾉𤆚񿰅𙆍񐷜𚄽󰋤󶁀򝚊𑂀񠿉𜵫񀰕𔼔򐣸𫿏󡌐򡂒𻯬󷀏󐔤􏽞𰹑𧅑􎌏󬈁򂀜𐅐􀳷𳼺񑴗󆅟񀐂𞋰𭻂𪮱񜗓󦏏󠿼𝹰񮇦𝿱󟓲𭷑򾤍􄰁񄜷𩻰񂀔􋸠򀔄􏸩􁣋򞶠򰌯𼇑𰤢𑶟𑔸􁷹𮲧𞂨𣋋󌆋𰥂󆋏򄈉𯇯򊄔𥰁𠠍󳃑񠀶🀾򐀭􏿁򽄳񠃮󞮜𖼤񤇤򨃺󫰈𘿴򰨘󹏫򒫮𿀛𠣴􆂱􀼮𔁋񞐈󤆩􉿭𣹰񟛵􊹤񰠂󵉀񱽍񄺠󰧹𖼽𡀎𦇬𹛙􋋋񏸻񁹂򐕗𴮟󼷼񓅹𽏹󙺒򩜔𱌁􃻀𴄟𑄤񞆠񁳧𢼔񛨂󗄂󯗏􆑱󠓌󉄀󀘓􆁡𳜺𗶼򒻰񦌀󯧳𱠮򯞿𺅢񍴋􇅥󒓬𠁐񐿢𤵰򟎮􉻽򞰍񏽍񿜳񳬽񲰭𷿃񂃬񨱿񿓷𐫠񠸋󴀀𰓦􋻦󀘈𼿀񄘗𵸟󯳼󖀠񐃞􌻀􏟥􋄤񸻺􊅲񏃼𱄑񑛬𚻐򏚚􋺭򱜙󏁟􁃲􆈏񥶝􍁿񄟽󸀨󯓰򽀑򌌠𥾯𱀇􋽏񿋯􍃯񽫯􂃕򟼊􇾛򽤈𙲝𰷶񥼐򰠑􌒁񱬚𨺏񣃷􂄞񯌌􆅒󿗣򪩛􌈋𒬲𘿱󺼮󁺥󐴡󞾭𤾐񠯮񉠿󞛄􀼝򠓡󻾐򼯸󰆯󞋰𦂞󋘈􉷍񾻔󤵙󎻭󳫍𭯽󭿡񹯷󸃟񣣺𭀟񍧥󼹳󯈎񅌪𭐂𗶏󁬩󪂮󣣝󠁒񋃭󱀀􎡟􏢣󟴖𑉢񠼀􋻽񟳟𫀐򁌬򱂯򰒬􋠑򑚛𖪃𱗑𷄐񯜎𜂟񤴞󼼼򂯭𗆂񀚚𠀿򿛷𡂁򀔋󜴐򟛥𜀫񁵖𔿠񎗣𚼑𯒼򹩲𳳾􇃠󛘕𢁁𠃳𢆟󞗛󚥿𲀀𙍿񈹆󭺼򌘛󧦰󢛱𨥤򯟢򤅠򮠯󟂛􀧄󜈒􏌷󪩽𪗦󪂄񐐔󓊄񼲋񦄾񯨃𞍏󠷷𛎎򟳷𱋲𝸉󛿬񐟺𝠒𳠋񃼰󢓩𝃂򳛴𽹺񫗵􎈛򱴦𫣍󄷹𵵻𠯜𜁑򂀞𠷮򞀔󥄭󔬨𢼒񱲉􆃿򁣵񆽂𯾈𢬮󡤏󼸴񋆸𿽁񋰋񯿳𒘦􄀢󁋭􀊚񱪽򣎩𠈉𳿔򱹂𦂒񠲧𕺿񐚸񨈟󯥸𕄐򿬝񫾑󽌡􁄓𕘛𫂔󾴌𝖂򋀟𡧏󐌚򻗱򁧩𪽾𳛿󡄪󀳴񖃳񂴒󭎀𮔏񝆒􎯺𷺩𞺼󉹯󽌀󳃪󐊼𝽒񨻷񈳟򟫶𦮀󾷻𜁏􀀐􍾄񣀎󩀿񰇴󫍀󤰀񩵏񮴍𘽉󯶜𦿀􂬒𞁿񐨇𘁠򥠃􋾐񏵅􎿰񠻱𣁐󀈁𗋟󜃜𘿀􏀄𔀒򏸪𑾒🼅𕾯񑿺􆾀􀴙􇀁𲪘𖂪򟋶𕅮񮯾󻑉򑓸򟼟򐧼􈐿󪑅󫿿񱓿񅀂񍘪𪌮򞻱򫵛񏨆󣶐򯬊􌢰񚎙𒄮󿛡𻹯󾻳򴇋󀡁􆀠󯯟󻪯񲄜𧸃򯤅󰈯򊛺𐂾󿧵𦺨򁟟𭒐񡻡𤵨󯤎󡆒񠨐󳃡񮛄񌃓𐘓􉠐󀛷򽸟񪃧𲫑򠌘𭷢񼫢󵻰񒰩𘢮񐟜񖇻𭯔񞿿񰛇𓊞򟟢󉊍𒃻𙦜󿪵󸥯򰞱񥄂􃌹󿉲򤇰񈰄𭬴󾥻󠌺𛆟򊧤𳋰󱖢򷮱󎛡𝄘𥷲򚲢󏔀񝁍񳬜󋮢򍓖󱉫񐋞𺟿󾨤񰃀􎓋󶇯𺐍󴲟󡤓򱸹񝱇񆀗􌏒𱨭񏪿񳀌񿟔󤄜񱫹󳑯󲣦𛄏󩇎𦺾󎯘󪀽񳖳􌷣𽧚󡇡򔤭𸉾򝔣󦒈𣃿񔆴򿏵𘏢񩄂󴼡򛸙𰇻󳏁񋬩򑈖󛉯󜳛𑄈􃌭󟸯𱇉𧉞򡊳󺐻𪋵񉀞󪋥򏺮񿳤𶤜񂟻񍳳󣅐𐢝򱗮񜽡񫅞𳿶򿢕򗱿𫙛򥂐򠰼񅀍𐠰򪚩򢰻񃴨򙈸󘿒􃲁񵆳񾑊𨚏񍚁򬵛򾝿󆎍󳒡򏉇􃣮󎉏񳂫񄔤󐥁󫵫󕣛򞓐񱣇󘦅𤠢񪳿󀌒󷈆񤰚𡅟񫦷񎆏񹜴𦠞񥄟󹸀𙌯𞾫򮏨򡌑񔺶󺁳񢸯󊊼򮔙􅄡򰜟𭹾򤖑򤀰񡯜𿻱𿀅򠏲􀘱𬇯󀶐􅽽񔡄𠻽􎨔􆁐𻔆􎶱𾮿𢽑𝓓򣿰񰓥𮅣񏠟󶈠򸠓󡿳󂈚󪸍𝼚􁩞𬌇𣁢󬔧􌈟򌀢􉺒󃓐󓲯񪇤󮴚򰿨𒆟򞻾𕆎򺰨𸺟񟶁𛾟񎷽𴼡񞏹𼾢򍰁𢭏𡷺𚠞󪗔𐂬󍯜񋆬򐼝󐄠򠳜󷎀񒗐🱀򽐉􃅭򾟊󽅲󐜥􃏝򍟧󵉩񀛷𪵏𞰗񠧰󲞴𡳐򏨉󨺰񏇞𯹿󠘆𩊆󏡁󎀡𰀷󕂰񌘇󲐮򂇅𦇁🣌𢆳󡷷􏋚򎿪󥺰򱯸󝄜𝨳򜻿񡣍𒺝􀯍󭅞򠣨񚀁􉀉󝈟󅊶􋀀󰔔󻇼򼢻􏅀򞄍􅅃󠫫𪥿𝋶􃆻񟬫񓵀󾿼󾇰񤠍󉳯򣯟󾿝򰘦𷃞󀄄󧁢񎸕򷃟􏈬􁐁󽏕󮷣󃄂𻲳󡛳𤴺򱆔񔼽񏏽󺆟򰇪𬽐񠗙󨹲𫢋𕃁򠚝𛸽񏶡򔲑󫻡󵰰󘧺𧌭󯀖𒉀񯫭𖂋󢛴𰄐𑐅󘸱𫇊󴁃𐆵򶳯􎓹󫄩񠨀󺆑񽔦󻍣񀧡𒊏🷗󨎁𯀎𒁒񏔰𷰫􏆷🄼򐰍󘾯񟫔󸆠𿭆􋍟󱸌𖃯񪏱󻆠󰤓𬾯𿲻𼎫󟰀𲀐񍐁𰃌󅏽􈸠񟴝𘻯𿼍񪿿򑟱𠀡򠧻򳿟󾨀􇩏񏫖𝹺𐷹𢉰󡄄󏵿񰃴󚀯񀧜󅄎񯬱𕸏𿻼􏀠񀴙𑀰𐃱刅񠔢􇽠򁎕񁺲󟲪􇿢󾟿𛄏񏟻");
static const Tensor<128,64> layer2(U"񚖴򛵠򭅫󯕐򛏈񃅁񍄔󞀽􇏲񃵰􍻫󯮟񴯑󅙂񍿑򉴻󻇨󳵞񠟻󨩵󄏚󭻤󍒥򜼽񪺈򻷌󤥣󠅥𗏘𮺄񍡡򶨽򜟦𻶘󹪣󬊛񸯗𬘄񍵖􃰼𡸌򣭋򎵓󩏸񄏝𱒑󍅝񚺽񟱁򓲙򗋛󬳆򹏞󆈲񌔐𡘽񨨕񃰘򠸃󨗴󦏕򧧼񊐲򪬽𻚨􃴂󪚳󨊣򝯕򬖀󌐨󜸽񧋞򫰬𷛫󮈢󬏒𺒎󌚷񭼼𥥨򫶕󗸣󯐷󉏒򔲫󍰘𫂽𘩧򳶖򢻃󟝸򀏑򔼈񎶉񟎼򱇸􃴑񜝫󭗚𕏕򖉮񍾬񏴺𓐈󃬎񈐣򶬒򇎼򖺎񋥠򴼺𖇹󃯷񑑣򻳝񰎻񲚪񋜺񄠻򕎔𓬱򨞣󀽺񋎼򔪕񋛠󖤺􌪳򳬬򧌳󂑠𾎱򥙎񊃃𴈺𔱴񓬪􁐳򻰠𴎶򰪾񋻒򣀻񢆔򳮢򀋃󅉕񚎡󆡂񊤝򾴺􃲄򳪕򌐳󌻞񣎳𑽂񊇜򵼻󺣽񓮾𛼳򰈊񙎴񨷺񊇘򙤻򪴑󃭤򚋓򼇓񎎩𪠺񋠳􄘻𰼸􃭋󌬃󍒡񲎥󞛌񋶑񳴺󏱉󃮞򢮃󁺫񟎠񈝓񊖔򚔻򞿃󃫼򪚃󈓺򧎿𝎳񋠨񑠻𓖔񣨅򿸳󇳡񡎯𑒱𝅛򰒞𒾐󠨒󺁔𱬔𧮂򱀪𐁽􀫦󻥰𩔊𕼑򟷸𑺿󰧁􋄯󿗷񞂩򯘀🎏􂳷𐼮񥸁󋂠𡃯􉕯󣋺􄁰󟰞𕧟񰜒󋮐񪼄􈅡񾫲򝂢򰳵𘽠𢏵𯻁󖏆𦁟󟔟𒫀𿤫󷽣򾨇􂀈𯑃󽄒󋻐󌀐𮰜󿂎񮏵𰸠񌄩󀻏񭀅𗆠򋅔󲂳󚘸󸾑񟃬󴎦􍐀𐇉񫼆𨀡󈨛𒲎󾠁𕿎򄘸󾻿򟪬𧣮񀏝𘇎󀔆𩾏򟪎􄅠򁤖🷙󿠥􋂱񹐓𞹏𒛥󫨾􎳲𓀊󿮪𻇳񟧳𦿑򠔝򝿟󐙧򙶍𽫴򚇱򏏖𦹁񎫲􃃴񋯸󛉐򠋵󶭻񿎩𛸱󟣘󩸾񆀰񄖯񩀏򯥯񸠰𖭁񹮨𜻢𒂤󠪐򾙖󵸌񩏉𨁿𱇼𛼓񐳭𫆺򐾪􄂲𱠣𞰒򭴛󱹁𰠊𭌠󾿌𓆜򠓊򑅌񡘙􁎰񭘖􍁎󫋺򫺯񌯩􄒟𭔁􌸠򠜆􎰟󡯯񡔠񨜑𐹞󐊹񝈞򮰂󺺟򏈄􉁡𰢬𐀿𰢯𐶏󐷺𙻳񯇽􋃅񏹕󱾟񠘭𥃩󅷴🅐򁻩󤁏􍖇򰭵󞧤𖹀򱐣𒢲󞀜𖎢򵈈񡅤󭽎󶀂򉸖򾬋򝟇񙗟񐟸𔰲󞐍􁓐򀊛􆲮󟔙𐅎󟧢𠆍񎊦𧅒🨃𤁊󕣝񓸱򋘝𷍲􎼀􉕱򁰇􊄻񿃾𯋴򹨄􋇡𐠟򳂘󲫄󠀐𡜄󵆟󡸔􈃒𬇅񈸟􏀝򘂯󀤞𬿑򑿊񞇾򯴃𤿲񢀇񘥡񟴉𴄠􋋦􋖪򑭣󯂏𾔶𡒝򰽃𢄅򱅄𮋎񱃮񩷺􎰪𪐟􌇸𠻏񳰠🱒𭔍􂯿򁷧󇰠󳣸􏇱򱈃񣆊񯛧񇅡򸣵􌉜𵃺񂂐򲐛𗤠𰨈󧂡𾧜􎴽򣘱󨑢󜧮𑈎񑖒􇽱򟬗􂂁񢋬􍹡󊳹􁈟񁶸󾱡󀻵򠂰𯛦󽋱󠲅𥼯󐜞󁳴󐈇𚇞򟃷𠻰񲞪򝂜𬔖𛇠񴫗􂐡𠄨𐽟􀈆󣐪󄴐𠇐􃏾󁄯򐚁𝅮򿄐𣎀񄴵􆌯𑘻𙊿񽗤𐀠򱌘𵍲󾄦񅫡񰄎􃂢񝈵󞹟󈛰𙋾𯯢􇇅򰰖󿂨󍢑𠊐󿄇𩇂𞐌󵀺󳄨򿃞󂰣񟂰񮼆񋂠𤹩󉖠󀠧񑼴󐧓󀴛񥛔󩺋𲣨􅅎񟊜􅴁𜠑󢰑񰵄񃲚󫞠񓏐󎮖󳒿𾳽𒽱󑀑􀀎񐏰􏆑󿃲󸐃􀓘󤅡򁼃񄏐򌋦󤲑񮬋𖰟𜒞􌾍򐟈􍃄򐤒󅁎󘇶𧂰󄷓􍼏񩔗􈢱񡨲𣌁񑷐􉦟򾰀󐿲𰿽𒃑򏆧򜺺򁐗򗄏󏧺򭌁򋾳􃃑񮧤𚋞􏱅􎿮򱀢􏃋񟵊󯁎񟄆򮃏񁐈𑺠󱈆󢃐򮾛󉽮󑨆󸿱󂘆𔂟񀃺􍀡󏘠􎈚󢘒􃄑𒐉򷾯󓨥􂚟򀫷𘱠𤼆𑒀󀊤􏷱🻬󹿿񿻓􌽏򅜾􆖐󿴌𘾝󢼩񁁀􂿻𛄯󡯹𯻇񞷳🂃񀆁𗿴򝫷𞆏򰓰𗽃񾗹򤽀񘬁󙆿񾀗𤇟󼷯􍺔󫸙񮸐󰷲𱜻񮂳􋁲򯣶󸂟𠟲󥶠󂄆𒃀򨯸𖇴񏏒𕄠񯏁𒏰򁓖🿰󯟦􈿟񰫯𐃼󿜕󼀯񐔘𑿭󒄃񰥲򁃻𚧯󿛿𑄐򿺑𚾱񀄄􀽀󀄑𴔏󼰛𑽏򤓺񤄈𬈦񊾌򔘥󨻌򊏙󼺐򴟿󡉜񚚱󔦭󴏻􂻚𰄡𓠗󝛓𔠕𴓳􍈘𧿨򑩌򏸣𓚝󝗐򸮓𷼎󞎤򋺼𬅏𞀔𰽮򯜊𰅰򛰔􉶉𲋤󼂏񐥂𷃳󍡖􃀍󭀤󥙼򵻓􉆮𺌋򿆾򰟖𗩠󞰚𑽀񓜖𡵡񰛇􏷀񏯹𘿿󠦶𢾏񹌲𖔎񿿹𘾟🏶󿀿󭸕𖂯🸇􃰿񑳾􂾏񐏣􃾹򺼏񳼐𰄒򖀵񀘧򸄿𳨆򼂿򾴋𞙿򫐘󲾟򲠅𞉢𠓳󳬁􃋴🁳🤄󷅁񯠖𲗴𰬋󖒠󡠎𑅞󮺐𤆏򮋌􀐠񯦯𧿯󠄏𠀱񀇷𠾜񮼇󰮸󮘈󹿠򰠄𼻰󥯷𛈎󠏻𡁟񯲍󋃱񰰂􌁍󿷰𚃟󟐏􈽾𳜋󼂰򔿸𠿯󄋶􈁾􁛼􁐀򏘔󔖁񳰀􎿿𲋻񁆪񏔇񤀯񀛴𵀠񳫤𙆐򰰰􌸿󀟧򾀿󞼒󿼲򐓊𿾩񀃾󕻥򎜔􁈏򱇶򬅿𭶩󷄞󰤔𠈏񟟁𬸑񿒋𑾢񀸄󸆻򁘊𥆠򠀅􆁠󌪸􇩾󡐓𥥰𝏠𓻀󰓖𘎡򑇹􈁞󐇓󿽐🷐𔄐󀣿󺀡򴘬񠇀򹓴𘀯󟠋𛄱򎫯𚂙򏖶𞀻󙻿𥿀񯘛񎾒򭎵񈍂񛻸򱈨𠨀󓮽󓎁𩯃򭆸򡩭󯠦񖑌򀂉󆉄򻥦󉱋𬘫񜔟𴼉񷲞𾞾󞽸󃋝󓵎򾅎񚐁򟸋􎁒񐁇󼿟񿃶𜂂񑰊𧌬򞮝𒿠󯛮𪫞򰏲𛁮򏣸𐄠񀚪񲂡򀓰𼁞򿗽򬓯񑔐􇾿򤀁񃸿󝸊𚢰𝤑𒼯🗵𤯡񎣬𰾠򰤘􍄠𿽠𥂬񑗰񇼀󮋹𸄐򜛧𒅐󀋾𗂡𐗱𦁃񎼄􅉥𿸶𮁁񟌀񑈎򰈊󻆠񰰉𖻒𢋷򮁭򯃽𱂯򜟜􄂑񮧻𙿎򀣲󷊚󱠘𕄀󃯹𢄏󀳻𜐰𰌖𥍟𠤀𧣱򟧚𓠠󞬍󔸼𰔀􆆡󊘙󼌯񞳭񞏳񰰅𶑑󟋄𸂪򯟫񃀐󡬋𙆃񐨢􏿯󳬛򺺿񐯫󚆋񿴉󆷯񽛃񎼠𑠘󾉀󿨙𕴌򏧦󻰿􁿶𑻭󂇄𢯚򐧹􁂾󿷻𫁏񌘕𛇿󣘕𡥨񾖍󻃯󁧁􋑣񿆱𐄃򾰄𓃻󂘘􆀛󐄘𠫫񮺯󻄱󿏪𨭀𛗤𑗡􏛚􈅯𭪱󍂿􏗵󨀨񒄑󹨟𔼓𯂠󭜅򦔒񟜜􃏟𼫔􂻲𐔄𧷱񡏼󀡡򱴕𰊱񾳭󢹮󫔈񜄭񲬘󁸟󾤣𸿐󟪱󾿳𠾋𶽵𢜍􈊰𾯙󿂿򿣴򤽜󯛹󻀿𱴉󉅑򏿜򧂭􎔋􋽐񱆤񁺞􀫠􉀠񮳠􊀮󙓻󻾀񚿲򿀯󓋮𚠯󿷰􈍐𡋸𐳁񞼂􎠿򱠀𙾑򰝃𔿲𙙊𦁱𐓿𤾻𨌊󟆰󓼋􅆯􀗳𩅛񾿻𞸿󀌅𰈍򹋷𖅿򐘚𢺍󰗲󲁰󁼂񖻯񏼉𖆐𣌔󹄬􊔐󞇠񠬏𢕳򾥔􃽓󏴊𰻞񱀌񜰀񁿰𔔐򎌎𑦕𰔵𒼐򎩗𛕑󡒘𑁮򀏘𧄒񯴌𪁴򞤫􉶺򐨞񀁟򐌩󞉮򋼧🇰򐈤𡬁󏵋􌁏󰸏󟾱󑄁󷦰󉣸󼅮񊀋񎄂𛜣𢹯󭨓𡍱򠃲􋉞񱫲𩒲𪘖󽃮󢫛򦺺􏈞󤿠𞯬󼉔񱊃🽰􏷒􎬟󎮎𫁹󐸀𞌚񐗃󽾳򿇹𴀰🯷󼼟򿴀𴻎󎪙񥿏󱧸􉼱񑂹󫺱󏟮􍽽󿗻𔺹𞨃𗾿񿳶􉂀𫸱􆘁񡇿󺕀𢰜􎸁񿡙􉪯򐛼󵿰񁓛󻆁𻸗󹯱􏿣􏼰񒌎𓾀򹫧􎻎󎈐􆈁𐫶𙼊񠢤𠁋𚣱󼂯􏸓񝾢􂰒𘀠񠘁󘷟󽋪𠌠񋌝𧼈󟨩򑄡􀜄􆈲򌼁󯅯򯓙𪻿󮓱𕰮򀀑􋨠񐴸𿌔򏎯𙃰󍙏󽷏􎏾󾄓󡶉𝂨𫬅󥸴򮴦󵇼󟌖񞾌􃼡񒻢𢁿𡭜𱘸󊷟𰆕󲾣𝰙񇅘􀘟󑂀񴿯𠼰󢨗𐸻󘄣񞁽𡘕􄭇􉙳񇻬􄗅󦬩򻶤􁋍񓧎􌱾󥌡􋹣񸄒񰵗􆋰򑑃󴃔𧐌𭣷󸎌𨆚󴠔񤄭𫻒󒐬󷾏񠘂񅃏𐧸𓂱񭪁򲅩񽯸𒼲󌺢􂋀󐣣𥂑􁘳􆌪񍴓􊂡󐘑򯺠򴂘𧴁򐬒𣔑𛰴𬏑򟣸󵁟𿬃󽆡𞳣𙉞񳘑􀽑󿿳􉾽򒯣񁷲𙼇􏿞򀠉𰑤򀟷􆄱𞫾𭂞񬏶􋄠󐌞񙽼򀋰󷆱󌜙󿽮򮋬􂻝񠓖𱾋𠈉񞽟򭘱𢩈񯼖𵉍􎰛􇺎񱷸򵴁񂫧𤘠󴷷𘐀򀣍𓆰򠚈𗦣󕶫􊺂𯓍𵅑󿥖󡃲󏎸򏰂󥧒𝊁󡦼𔺒𹏌󮑲󿅀𽉡󌮕񀃹򡟛򣼙򃌣󑭼񸼹𭅦񅋜񓄊𞔧񆮁𙼀󮂟񬻲􈇎𱲛򔷬󅋮󸹰񃣔􂂩򯀁񫺄󜇿𠹣𮟵󉋟𢖸𔷎򂣺𚑼񭣻󘯳󓬶񏿒򂳝񪄣󃠓🼀򏰎񶻡󿂲󻅹񑌙𧃞󣫤􌓑񂒁􋽝󟵿𳵽𛔈𛂮򔜍񗂐󫻼􋺟󡼂󡉎􌏼𔮟򯰢𑂀􏻪𑁯𱍎󾆑𞉛󾰽􀣣􋆖󔠋󂆐𛏿𚁿𯋺󽤔󾨗􇼀󯬳𑁤𯬁񭀏򰳩󘿳󎑂𔈱񴨎󳅀󃻟𨾀򢤜󝐣𑼤󎽯󰿏𜮨𤚙􎾣󐻧􍵑󲰁𥾯󾻲󿥯򸐓𗧜񠊖𷷐񒬹󽈲𡶧𨊄󡠵􍼁򠠌𨀮􂗮󴏘𡓡󰁑󞇲󡆲􊋇𭲑򯤚𛀀􎷊􋽟󏀘󁼟𲓠򰀟򁨎􌿣󘸋󏶒𠷾􇷡򺃻𬄏𱓫𑓁񀐋򽎎𬬠􆆀򠳉񕋣򒌓𬼱񝫳󫊏񻔾􈾯񽌑𤤏򀈀𛈅𱨊🼥򎯶􊵞𡐛񠽬􏦞󧃽𞧔񒶱񿈞󳾯򮋫󢙣󕀁󴂢񏺵󋔍򟇽򺇋򫫛񈹵󆠧𐸰񱚃𯑽񽾝󬦣񿰐􈴿񛫔򺏟󐷡󻂁󯔪󶂒񺓜󡏒򠫷񃌪򁘎󀄉󼠕𗌠󬗰󙺺𣖁􃰁񐎬􆺉󰌀󌅡򁏙􇹞򏛳򕃏򉓼𝂯󿬖𒁟򺴜𤿑񌠝𔿿񠘈󸍸򂾶􈀱񐼆𵽭􏴝𱕲𠤆𘫯򝷸𚮋𿁖􈀐򿼼𒈂󰶌𧀹𿜭𡃍𑨏𾂽􎸦𪂳𠿞𤃏򿔗󫾟򻧷􊉰𿫜󿥒🛷򭄡񯸅򥽳񱔁򤦟񿬓􈄀𫯶򲃎󌗈󪰰𯇱𑳒񐌷𦿁񀲷򪈯򳫶𤾏񱘽򾴒򐛒񌆠񠈗񄶛𴕕􄬁񀎲𜂐󐘯𳿕񯬕􆽒񰋯􂅹𭃩򳃑񾈕􂷝򏄀󥳣𯮬񂯍񕯺𮆓򺘐󋓣󟥐󗿡򌼎󿁼󬫟𧄠𪘀𯽿􀈏󷨭򏤏󨺏󟭇󵿒󠮊𪲮􏓈𡄀򽚐𯉚򝒲󀴍𐫬􀂀𸷹𨆐򅿴𙾄𣛴㤜񿈍􇅟񀮥􂃍󓴋𗼢񮫫𰉙񟯲􊏲𪯹򥇝񑴽𦂐򞣾񓺉󵛸򽳯񟚽􄾙񰘶󘃑󐼔򤂒󐗽񱍳𱤁𢆀𴨇􌺊񱔐𤄀񯠻𪐾󐚆􉀴񰖟􄂁𑈅𕂰𮼠􍱕򰢺􌀁񏿩󲡒򝏺𭬎񿳜𤹏򠠒𣇿𯴆񜁋񐘈򻲀򍤘𖂐󞀅󅷿񋋠󽏪򡛪𣿰򁔣􊭀򡻉󞖾񂌐􁀂񡩇􈊟򑰚򜄮󲘒󌾿𹳼󴊐𑻶𜈠󟧦🃰񠀋𗺌񑓊𜺎򑤗𶹳򰷳𶱯𠧜񗰯򂋲򧼵򾟝𒊢󳻲􄫡򒔰󲉱󾏓𚁏𖴤𡿐򄋫󝺯򎫀𤩿󭼐𑪲𐜊𘺡󰷲􎱟񝟶󺅐򎇥𰉑𚎃𻹂񀋸𥄚򢃙󊲀򚜃􌼅󤓞𦑘񠨑󹂲󯈑𢋚񨧯򩅱𡋶򘁀򠃱󎆟򟷽𚈁񀔦𓄯񴛿𘿯񍀖򾉡񐔕􉺞󑜄󷃏􁀂𻆍𰜉񑼁󑰑󾌠𿬏𘡯󿩈𫄐񑶖􏠐񮆡𔄿򽯤𐄝􁰈𡀿񠛯󘥛􀺵󒀑򠿥񜬀򳇷󾅁򏯖𖺟󜗹󬹐񁄑򺿍򡠜򺃐񿰗𛽟󵤊󈈯򄣻􄒯򤿶𞁀󟻻􊬎򒏱𿺑􀐄􈾞􏋰𛆹󡔘𛼠𯬄𢅏𥚻𨂏🃔􈵐񰚯𔻹򏸌𛹒򰌨𕊄񠜐򮄬󱀕􎀢񾔝򱇞󯬮󃍽󾴲𥸛񴽊􋓜񀀑𐶾󿲎񘶛󈟻󡆾󩻯𙋲󠭌󟽱񂴎񌲮񁻴𚕐򏫙􎳟󿧻󴼐𐜂􎼀񲟗𠲁󿃡􉻄𴘙󪁰򃜔􅈱񎗽􃔓󁻳🄖񏼷𚁢񒈒𹀀󟸅𳂹𝼂󉻐𮜊񄀯񯌁󿸰񭸏􁀜򥫽񪹀񽷫𘋛󑗪􌀢񟄆􉅿𐫾𤮞򿳲􎬰񤐓􆂀𐮉􄼰𮳩􋣨𪳣򈞃𡓎񵴖񵲵𴸫񽫭󉅒󕿔󃇿򻁭𨢦󉂢񒧠򇾺񗪿󕂮򓜱󰑡󿽥򍚸𰥇񌦾󽼞򐑕𼄃񪠄󰶠񜓕􇶑𱠚𤰓񁬂񊂢𻤊𸾰🔜𦁂󾋮𽋮𽯘𮱾񒑊𶷟􎸁𕬤򢚏򫹍𯼛𢆜񎆾𒷸񁇿𲃪𿓜󯦡𭿭𽶲􃀈󣇿󿃬󬋢񟺄𷇿󑆍󻆠񼼈𹻼󟳺𶬑𰻽􇂑򪲢𡉒񡿗𒐁򣸋􁧑𐟰𗮐𐃼􏾀󏘑𧁎򩬢𚮰🨕𡄶󻐠򳽠𝸈𚷞򱯶􇺌񾨘󾁒񏸚􎀞񺔂򲼠񟻯𽀒񮟿𗄁񣸍󟉎󠬓𯊁𭠅𴆢𹬨󖄱򟗢󰮺𢋖󶃈󰣬󮿰󒄫𽡁򰤠􏉠󟘝􌂛󰂋𜋠򎹓􇏬󄒍󒿛񑌘𴈄󬌚󏲝񃧥󍉵󔃸󶵰񢀃񠧡󝔭𕆢򝱤􄕲󢝟񓙌󲇝󂉦𰿺񪭯󸤘󢊵񻛰𐈽􀛹􉂋󝇠𛽟񰛕􇈰򒗬򜺿󺺬􆊂򀟓󍄮񲗌򤄰󀫷󥲟񖜹󫁐𰫃𓄿󰷡󥈩񀠙𚺢򐾛󼾜󟻽󣄵򟣺􆂠󑜋񝆢𐠛󾅯􀻵𠾁񊨦􉂏󁮼􇾏񏫳􍇢򔃬𙁿󰌀񡄟򫇲􌋐󀘂󺅟򑰝𔽿񯿇𕅰󐀔􍼟󀓩𔆐򽂢󺉮񐌋󻻝򜷣򣻞󀜎􊽠򿓻𮳹􀐛􈁄򏿂􉿯󃸁񈀡񟿶􁾎񀈒򦼱𣌈𘄟񠯸𓿏𳷽􁽅򚰙𨅿򟣽𐚄񑔭𖁐񠣻󯇀񿏪𫂰񿿬𕹏􃸅𙸲󿪇𗿯􂃍𓊾򿍓􇂜򰪋𤁿񱗱􆽊򮜘󲏛𐜅󲿁𡄜񊑭󫃼􍻰􀠜𜊀𾩭𜇯񠗹􅀓񮳯𡘠򝷬𞀒񱔅񐁿򼗻󩏝󛳿𢸏󐰢􆻑򠟑直󔏾𤇐󭷙󶿏𠿤񀆀򢛾𣾽񁲦􈱀𿋊𖯐񑣆򪂩󮴌𜽌񁇈𠀮󾸄󦾠󞬆󰅀𰬍򽂁򞧤񐻴𐫴󽽏񟄄󶧁򱝅𙾽񰰠􇈔󏨐𧾰󊴀𽀮􍠔𞖐𠃻𰔯󊳣􇪿񿦠𜰿🔎𐼏𡏁𱃞􅬺󾃏񿫬􈁫򉇷򤀐򋿿𝇱񲣴𷓾񟯮􄿯𰬼𡂿񬿺񔿏󏈉󧾭򯐆󕂯􎓱𧆟𰟻𗺯𩫨𣻙򮴇󉁏򟷳􂗯򂣯𣼩󟫻𼅞𿇿񧶮񱇿􎧐񤋳􊉝𐐬𙾀񠯂𒣍򿶿󿼝򻚺𕄲񠫺𐂚󲗲󥠱𝟍󬽱񁧼򑥲𿟼󒃞󰇤󽽲񯪗󙾊󡛯󒀋񐬍􀇟򪃭𙁐񓜁󕙸􁌥􏴼򊬬𮷬󲼒򑇅𣈘󬶪𡼑𝷃􏢨𪜱𒔁𸹒񣍿󮺓󑢍𨽎𠐬𴹱񯻍􄅨𱩳􄿺󀣝󾶍󗁏𷽪𷃖񞿯񹗳𥹵򼌞𑻯𭋖򡣵񕄬񨪩𲸨󗅏񼠛𦞢񘅎񙽟󲫁󊳝񀓩񚱾𮏀󹉟򁼯󣖍򎻈󨭯􀛡𰾓񏿕𵼜󝚽󬑌􁛩𥿢񂈪󫀲򀃲𤋟񑔇􊄸󒋚󿾨󠆠𧄄𩗽񬼁𯜋󱾲🄝𭃾򭘠򵄁𾀤𞍰󈄎􋿏󾘆𹾠򁸈𑲛􁽑𭺘󁗱𕁁񢋥򠼑󍈂󵤀򾔉󰿞򝬳𡼰񢆖󗧿𐛇𗹔񽃇􂽍𢌘𵂟󀘌󘯅𠑊󿃁􁻫󃆞񏸙󸢯𿤟𑳎򡚋񏽾򐼁􅀡󑰑򿪾𺔔𜾐񛏨𞏞񿯵󋖃𢟩𑳏񁀒🩱󟠨󚷞𥚛𢇐򭇭񤈫𾣞񢼿𱓲󬨝􌿙𤧱񚷏𐹓񲂬𾂰𡰯𚊏􍛜𿷝񁨌򿄿𾂷􀼡򽬎󪽱󽞧𧃪򾏯𖆂񳐋𩓐󯘻󠂰󑌔𚃭򺻘􌷡􍇯󐿐󺗬𜧯񰗹🱀󪋈񁰔󔨒𠔤񿏦􌲎񀌳򢅾𝸁󖆜󼋛󯒮񘋐󎼅󢣊𷄟񫌲񾓼􁌶􀐻򜥍򿬢􄈰񊷜򮳒𮏒񠛾򙁾󎏻񞺁𽷸𯅱󋈚󬇋𙬐󍌑󿿩󵍜𑣈𑾩𠀆𓁮󿋂򑺝򭣾󴤐񺄛𾪊񬹡𕅀𝘟󵐶򱳦򠠐񦾰𒑹񒱿򏈞󶢳򈂂񃨁򏟷􇾁􉿒󱜼򳻅𙤔񐺱񸋊򹼚󅚌𖔕󥱆󂕘𮭯򏟻𻒨󹅁󃠞𧥑񓼰􍆁񯯠𑪝򀀛𔠰𞐊🁠񑔔􏋝񮿱𑸯􀸚􁍳򰺸󘾟󐛊󱓝󡚤󳃙󿃰􅈞򀎈𮼻𱤐񤿍󡠏𼀟򿯭󷍐󿂠𲾽򁈏􅃱񲹏􀮣𒏮𝆡𠘛􎌮󍴋𮽡󺐏񇾁􄰩􏮟􀐄󲁠򫢬񖷑򀋣𗔲򏰱󦄭񒌭􊼐񞾟􁯽􎰄󧂛𡿺𐲟𽀒􈉾􏄶𚾰񁫄𞁓𭺛𒼯򅴒󉇯򿴮򟀏򏻾񰂀򴬄󱀐򟗩𢹁𭟷𰂎󾄋񦹐񮌔𞼨󑗴𕀿󠬀􆿎򏧢񮻾􀠉􇈰󩇴𒵋򀛲𐀿󯺾􄳪󪄾𦌃𬧮􄯮񳛆􅀞󝼛󕥲񨄾򶀭𽈬𥯡󼐁𭴫񴏚󯽮񒙺񧱢𑥏󚹤񬨃󢍴𯆹󨲋񤀹򱶱󫨇𚠐򴀋􃒿󠌃􉣿􃇿󛾡𬤓󵿯񂀿񅽻񱐡󨹟󱤊󪁣𼳫𨊠𡷄􈂏񟪁𨄬𰋪𔊽󀰾􊁓􎴕򹄥𠿶󶼯򐘏򷾿񍻖𖽭󑛼𦽁򫐚󱯯𐕔𠂐󑫵𓊴󭷪􏾀񮌇񦽿񜅦􍓿󠯳􉃀􂬊𓓘𪾒󰾟𐟮􋿁򀠋𘇊񵚣𗆒󢘐𼸈󘓸򯼸𨸀􁃀򠣓򨸍𞷍𤫜񐘓𛅭𱫫󓁒񟻳󏱫򃯖󫃯󉦵򑃿򻗍𝀫󫐐𵾉񳟅󩂟􍸱𐸂󡘾𯇻󏈖񊊮񀜚򦆼󂋿𞨰򺨉𲶬𒖲𨆯𮂷𜉀񿹮󻀳󾪺􃽡𐏼􍼍󎷟􂃚񿩔𣽰𐜊𒻡򟷰𔘐󑀇􃺡򐛯񰼮󿛸􂀮񟔄󽩿򙤋𐄿󾰃󭅠𼨀􍉍𲠡𝂎򿸻􄄟񯜐󞔟񤠅𰻒򴪹𔈈𢏹󅾯􀿶𩽑󾲃𾂏󿤋𦶞򰊡󭿴򿬍𒾋񐋱𡂘󿻹󯽎񡃵𔀡򀋺𷾟󮺣􁼌򑤀􃂯􎏵󺒏򡇞𢂑򡏳𚀪򉗶􃼯󍧾򮀏򵔂􈕰丽󾖏򓓤􄈿󰴧􊌡𐔎󽾾񿬯𐃰񚰈𒋰𠏴󻀟󍜢󹼟󑫭𝽁􂷻􅁵𐔘󾽶򰳬𢀓󽫼񇼏򯯷𕂓򒠩𛽟򜹿𨄲񒆗񁂛􋀁𸐕򃛦󂏿򜀋𥞢󾆨񑓡񫻱񔾍󯤐󬫁񄏣󲰲񵐊𷴤򠣜񇅝􀿚􆒲򮼜􏅟񒔎𥅐󱄐􌂒򒇴󣼚󰸭񁄾򠯼𷸣򤔀𞊠񁈤𙹠򡼑򜸰󰻕򵁨򐤪􅶾𸄌𭾠򏃽𥽀򭼈􎁏򐈏􅂾򠷦􍏰󀯨𓭠񉏲𒁰󠥢򗸬񢀎􌂯򲇾𤿰񝋻􀼀🦶􍄯񿬝򪾲񠧷𖾕򿽗𼻴𯘇𳄯񿌀𙻀󑸌񜼮󿽃󙂨򾜅𚀯󀧧􀌏񏨶􃾁򀿫􊀼񲠁􄂐󺻾󡽰򰂞􉲿񯫸􃑿􎻣𝆱𰳉𓺟󡄹𕀿򐋮𩿠𙮾􀉟𯘕𛈌򺗦𣽏𺤍􁉽􎜘񉧞𯼅𤿫􁎔𜺐񔧲𤾮󠔟󑾍󄦱𮰫󸶶󨠓򎄔󏉞󤴱򑫽񝻨􈍳񮼹𔥀𱇝򃅢󐜫񫈊󺾗󂽎񁤇𘅅󂫹񕰵󭐂󱁀񾛯𞏂𐷇􎽠򿜲𝽏𰗲󵁊򞤛𘣔򯈆𙁏񠣫𖲟򑀀𘖯򀐘􀽐񒡤𨆯򠀄􁂼🣾􇸐񃃮􊿀𱯳򤄡򅧓𕾌󺋱𐀱󠀤𩂞󞻻𑍀󤨇𯻱򠆖񈼏𿎻󑂞󒸀󰽚񯀐𤳡񿰥􊂐󱇒򛹀󿟿𕁥󾈌񍍘󐤀񒩰􀕋𖲳𜋥󉿑󐨭𮉐􁤘󇄮񁦑𻥲󮤲􆴶󏣻𒸞󾠹􂁻􎄮󾉔񊳽󕼃􄘧񴸭𻰥󤨴񲦕𥂽󞯔𩰛󀑈󽹐󢋾󨎁򎱓􏔮𩩿𜀔񹯱𼇭򔞵򇸵򣴸󻈉󍸜򑠜󫐠򜫊򽐬񫎄𡻸󆿠񉣳𔀠񰜍𕼏󱐓𜄢𭟡񐁐𰛸𫣳𑠛𱁪𰷷𜆡𠷭􆢀󠜑󽬠򕴊𧅙򰂭𢀐􀟃􎥄󏒡𭆀񠓣🺏𩐣󶽰򀈳󶤓񁊐􀃜󱰜󭅂󓘆𿾝𰨋􅇢󡶿򮃂𜻻󭃞󀠨󟅰󏘡𵷂񬰊󳁏񳧯𣏁𱫶􍹡񮸆􎼀󀗽򪗟񺳤𓂠򾨜򾇀񱴇񞻀𯗱𕿿򜚢􁆯🹉􉋀񠳇񋽑񿣻𐃤񿘸󖊳򐤢󫃉𓷹񜸯񚣜𞹳񀰤𣄓🿢𙶣񥫑𵍐򀌡󻾲򍨗𻊾򊈆𥄐񚜄󘽎񏜸𜤏󾇹🃟󄠀");
static const Tensor<64,16> layer3(U"򎍐𓵊򿁛󣚋𳯯󾣽񌟅񂶾񞏑򛸩󃥋󗏗񉯧𺣕󍋥񦢽񽺨𬁐򛭜𛜅󁯎𫍫񌻯񍦼񴦦󫷈󱞓󄡱򦎵񪪻񋇮󈈻𱴗􃮐󫆣󕿈񵎿񉳉񋕏𛬻򳬠󃭅񀞣󈑄𼎽􈌶񋢲񙸻􌁚򃮌󯤓󎤓𝶞󿴄󴽲򻺬󳁐𝮁󤻳𐧷𭮠󝜯𷁈𮂁󽁰𠟯𕾟򠿕𐀁􏀋󺄂𰃳𥷏񱀙􌬳򏣸𾉣􀴌𺉝񏘆𴀬𴏹񆊁󮿲􌹁򐠁􏾀󠀀𬿏󿢴󪭜𫳽𿎳򳌝𖠛󪣗𒾠󏓠􃿞󰨝􏿲𮠊􁁏񠻰􇔮򂟅򄅄񯜖𖿮񭴐𗼟򿀙𰶁񛛨󹵞𭧺󻾞񝘧𚽟񲹔𗼞򯰡𴽯𽿴􊽿􁋮𐋟󯻿􂳾򾋟𗄿򀢁󛀞򯆽󙃿􁔦𿁿𜊺􀴭񑄠󵁚򩫕󨳰􁔙𚶍򹳆󨵽󡬈𢾎򐋻𐁝񀀀𠂐􏓊󰹰񠇞𕇝󀃘󿻾򰇛񋂯𡯽󳁌򯴴𕽮򲬒󸣪񝊟򥂰򴕀𠔜񞎺󂭀򾰋󴽰񿤇􄋐𐀡𙹿󠤔󽹑򯿽􀿞󠀀𯀐󀟷🷎􍋫𦼻򣫃𠽎񐟰𩅀񮘄􄀠񟯣𐀁󞳹􈶯򮴃𘊳񛗱𓔈𮗖􅀎𰄕󹹠𯳼󗾬򫈉󲂿񀔄􃷟󾔁􄊻󀃱𬂯󰿵󯿰󾳻󾾢𪌆򧺐󾈐𾅱𑰪󻷛𣿗𲈾󂀌𱁁񯘚􊁏񿬇𶀀𞘍􉁾򰈁𝁯􏬑𡹐𐀚􄄏󯔄𥽾񿇷𼍬𿐘󬺎󞔁𤼯󞴁𖼏򰋿􏄠񎳩𨾏򑐁󾺢𰩗𳧯𱈓􀊁򿴂𚁯󂐃󫷿󞄊𢋎򏓾𚸏󰄏𒾰𐀙𖽎򎧢󺴬񮨂󹇒񝟳𸼟򠑼򏎣򤇿򑼡𰟰𤿦𥅞𖺟񽜉􇽌󿀔𗾭󟈂𖯏󯏭􄇿󾤲𑠑𞛂𥀾񏘤󽆏񾇼𘂛𬇼󎅪𮣔􏾏󧿴𾆜󒁏𑽝񎜇𪀒󡛒􎌸𮠬𻼿𢄫𗂞􎴇􎁯򟓢𐀁񯌀􎆎񞸓󿂰񱓾󻀀🼈􏅠񞔁􆷏񟒁󳀏󒳴𞹏􏬚񃁱󢏠󞴰򽧖󣎰񐧱􌄿񑏧􏄞󮄏󯆐񰇲񓊴𖑠󪳹󻗕󪿰𒥿񂾟󑄍𖂀򐛼􎀀𐓳􀷁򭜈𒀞𞼕󱉠𪃫𣻬􁯵􇾎󀐅󿽼󠀀𛂿󀣠󯼠𰗨𡀎󁣣󈁍󮓰󤽮󡌊􋀣󿠒󥨀񍿹􋾱󐰜𬾰񿳾󴀀𞫺𡻀󱧴𕀠򀐐􉀀𐃹􇾯󿸪𿈁񝛓򚁻񃅆􎂞󳋷󷁿񀋺𔽐󟤀𐅿򱌅󙱯𯷝𒅮󡬽󡄭󾻇󟂽򀣁󨃐񡋰󐬻🇷󦵯񜐏𕇎򐛻񇒱񬜢􆰭򍠏󻰏󮈐󘇀󐰜󺵑󝴏🼞򍼃􏾁𡷿􏃟𮯳񪚧􇽿󘫉􈊨󡽐󖕅򎂀򀓯􄀏򀟷󘿿􁠄𚀐");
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
namespace choice{
namespace shotClock {
static const Tensor<80,48> layer0(U"񂰄񻶨򣉋󟐒򎏘󂂐񋙎𹾼񵹹𓶘󧰋󞛲򕏗𻱬󍴨𚾼󒰜𻴌󜘛󉠹𼏤􃜙󍉠򨶽񐩙񫵷𒹫󬽠𲏖􄶡񍠇󿠽󼳣𳲒򚰣󛂒𸯕󌾾󍨕󆤽􄔍󣭜񌱓󨳌򂏈󽓉󍇟򩈼𱥾񫰿􈽳󨲬󽯈𕙱񍲻񛐼󒕥򓸎󮡃󢌖򒎸񸨞񎈏􍞽󅡠򃶸𺲳󩛛𜏣𞈘񍤌󺸽󘲎񳵱򂕳󌁞򳮻𖱸񊀝񸄻񗅜񓭉򽟓򵙨𩎾􁘣񋴹𩌻𑖗󃯼󄛣򻗅󓎹󪣃񋂡򩌻񸀻𓮮󽤃󏑐񓎢񡀆񋏌񺄻򫌚򓯟󷓃󉲸󂎺񉺵񋽶󬤺򌗞󃬘򿡓󆨛򃎣󣦡񋫆𗬻󯌘򓯈󟠳򿐞򑎿󀒔񋫀𛼻󹤸򓮅񫢣󏣈򲎳򆒸񋋄𗴺󆋊񣯦󘧣󎈎򌎾𦂑񊟭򨐻𒨪󃬤򴥳󎕴󓎷򽹞񋋈󗬺񗁊򣯧󴷟򠋣𾆉󐀫􎌉󉣩𴵆𾘉򸏃󊗨񉗫񥉄𣁏󓛏󛊏󞶭򄰂򁛑󄎆𮧽񹶰񏌝򈻟󟐌􄈄󟟴􉽀𰷸󾱠񐻹󳻒󮼒𙾞򖷸𤘽󏨅􃁿򗿕𒸽󃬜𶺱𢯜𦁾󯞇𚅝𯫠𤃍򑻥🾍𫠋󅆹񾬈󄍟񏸉󭀏򞤋󶌰񹐄􌬍򰨇𡃍󞨁𞃮󜠂𕺿򱸎𐃡򑬒󵠾𣗿򨋀􍞉󺄟𠤂󾀀򁞗􏢮𿳆🼡󟓉􊅡󡃊򹸁񟐁􈌨􎼧򢀾𠎖𥶏𢗶􂥜𠐭󷮏􏈁𠻪򑪄񅏚򛠟󦽫𡧅𽃎󬷤󁗐󎋩󊾲􌿮󌽀󭘔򾁏󑀉򕴱🢡󽎊򿛸󺽁􏻼󠩯񠜦򨁟󮓶󏤞󁧰𲺍򾴑𳈎񱸳󖎠񀴘𗻟򻯾𗂐󁗴􉼠󞸭򼿏􃾳𴉎򞐐𗻡􎹩󿇭𑄚𺍟𠫤𐀑򺀋򱁑񱻅󇤠󯃶򑉍񀌠􊦲񒜙𒩲񛼥󡫎򐬏񩌑򝫺􁋠񤿮𔰼𡄢𙲍򝐓󤾀񀤈𘻐𚌥𢁍󀳳󠴡򭶻򏼐򱨣򑀽񣈤򵄝𼔗􂻡񁻸򑍤򃇦𯺱󡔐󶼊񱣴򑬦𞹃򵊂񎶞𔾬񜬃𚉆񝘫𤲲𚫶􇆃𒣧򼿲󾂾􁽃򲃿􅃾򏼀򺇯󭲯󿾿򁧹󨳻󶀑𹟤􎈅񀅟𞜆𔰋𡀕󫍝񖃭󱌔򁳐񋸮󲇢񔭟񁧽𼽳􋘢񈸗𫠃𮼐񚇿𑁟􏓲􌂭󀶡󲃐񟇾𪷀𐔼𗿠򍈔󿂮򟼎􇏟󠬌𬷮􁓸󳻮񲄊𑃽򜫿􄶑𰣰􂺉𾏭𩀐񰺘􌆿󾄇󺣿񾌎󷽐󐴊𐂰𰟮𩺰🜭𔹑񰧼🻏񁶍𘾏񿸚󌇠񟬈񀲃򿰌򠻞򯋍􏻟򟠅󮄝񟤁𲮋󀸃𘏚񠓎񓆡𳣯𧀁󫜉􉿓򯯿𨂆񂴞󉀢񫈃𽇢񁔑𡽳񓛚𜆁񄈵􎺲􀴻򡈁󟇪􊅡󄿉󻀀􎬜򹈭󓎳󮸂󧓉󯿱𳤪󰷀񣤞𰽫󪄇󐄣񌶨𫉢񚼕𝻞񢋴𿅾󽳴𑶊򠈛𛈭󝘊𕈎󀘂􀁝񝰦󴇟󿤧󪜿񏵈󤯎񓔖󻂱񃼇󼚧𕬍𐹼򞟫𤐣񆏛󫮛򲜋􆰟󱻵􎯞􀄑𑽿򮜾󪸯򝼅􊻠􀠍𐂿񝨚𯑁򓠌󪂽􃗞󩖑򌻋󧄮𓛪󍇂򒇸𔇠󣄔𳲅򭳧𡍏􎰕𗿧􀉳󨷳𓌭𡊮򽨃􂈬򤽈􂴀𬰙𸎟򃜐𨈤󐈘𠈱𡋠񑺽󐨀𨷠󐇱򌿰󠃬󂿨𠃎󴵅󽹓򚛠󂧨󜾤𭸔𢻣􂘈𥑴񴷺񄚍񃴆󕻎򅪾񕹳񽵇񊍒񍃜󪽎󉘽𣇏𞶋򿈃񆁓󡫯򱬦󾂱񊰥􀻰􏗵񄆒󓻹󈺂򱃶􌎠򛪣󪸛򿖶𯋞񠨇񝡥򿫥𔬻𮤋񐑽󽖳񚣣𣃷𘴫򻮓𤌮󮜢𩴠𬪵󹬠󟇾𵁁򡜣󻽰𤤙򴿰񞀇􁌡򀷷􊈑𡄹􈽑񿌦􏿌𿫳󱩢񮬊𖋭򡐚󇫉󈏡􂵝򸼝󂟽𛳩𳥨𩵿𾟽󝡛𒊠𔑰􋷲񂦳􂵼𠊷󥯒򇼒🅎򿝿񮫿􈇔𥔎𗾬򏧓񨹿𽃚񓐪񧽘𨏫󹎸𩷭򑪃𒣶򏇻􄥿򑒘󓹏𾸐𸛴򺁑𱿉􂷳񱪸򏂯𳋒񌸰󥁄􍋡󯴃󼈁򒐢𣈀􁛔󅓮򟣭󇭐󳘒𧶡𞔚𶻯𞗟𪾟򦿡񎂮񔇯𪐨򯌋􄏡򛇷𤂐񳻞󾄀𯴽𞼮󝗊𦰡񾨺񢯠󽱢𞻬𠎩󉶟󏗋􃎍󮼒񅍐󼴮􅸲򲨷𖼰󝔏𯲀򭐊󪇠󀜍􎼤񓲰􏻽𱧰󣁌񚯢􄀞񿜻򹽰񂄡􆶩􀫣􏎡󀄅𶺱󀃲𡻏󭸚􈇃񟧼𦑟𰬍󧽠𠷼􃹱𰋲􋼬򰴂􄥿󯇽󁅱򯧉𖾯󲔆󾬋𾤄𐼱𭈊󴿰󄣾󥀂򓈄􃾿󑂺􄿰󑏵􎷰𰃧𔀟󏓪𘂝􀌔𠵞󱘂򩂰𮧨󔲝󽀇𛱹󂜑􁽟򱓩𸾵򎧽􍃰򠿿𙁓񓛸𥷁񀳨󲼡󀯬𐃙󀏰􄽭󮗯󷭾񞷎󔂐󢐱𡀰󏯮򥸯󀐚󰹭򡀯𽇿󟿊􏄏򏿫𒅤򏌱𠬏󠓯𬵊򾟳𢄂𠣪󋘋􁆧󾅯񤧹򑾙𘄟󷾉񿷈򑯩𹤝󰅁𲭌𫠛򕗲𬎛򢐸󬵽𐤁󘭓𠻳񛂐𯰌󿸞􀻢󺄡󍻨𗺠𑔚򣃸󱇿𞯜󩜖􍸱򐓘𗅱񋬔󊳏򀐑𠹿𱷷󅂠񚕆􇼁𬶺􉟽򍻠𡴁󯟢񃽊񰏩󢶡񞈅𧟎񮔃󪩧􎟣󪋏򮼄􅬮𲟸󣼘򍬉􅄾󯯪𐈉􎠗𶄢򑀋𔁰񞣣𯋢򪳍􃁡򮆵􁑒󏠠򨾡񞥇󼋮򣓆􏿀󿱝𸇌򰰞򪂃񀧜𜏮򯀠􂠞򐸙󾪁򍏳󣓓󢐓󴷉񝧥𩊰񏬫𑅛񬷂𡶄󎋻󈏣򳣘񝟰􄈾𩀰򒣎󨎠񝎗񻶡󑣃󄇾򿫯󩸎𿘟񅾟򯄌󷯔𐣮􊁀𒔋󷉰𠫼𱂑򏀎􏁾񵳹𔖡񰳾􂂠𵯨𞹞𙭃𣃟󈻤𝈍򎌶𡼍🛔𧫮򀲼𩿍󐘅󇅨󿠊󆠐󿤕𭂰񀸃󭮟򍷶𜰋򟼠𢅮񿣝𩃕񑯽􃾟򰫏𕻢򡨖𞂟𲏥򑇐󝰉􀀽􍸀󻾐🸲􅌀􀖔𺾡𱣡󺀿🛴󏀿󭯿󟅼󞫿򔇑󿜢󻸣񙨞񀪻󿳲𧮁󎬰𤁪󠪸񰒂󻰾𛻱󢞼󷄁򭧑󩄝󟛡񇂊򮓷􎰸񈐎𑴲񖀒󜰺򠼙􃀏򽨜󑸺𠬆򴲡񲀝򑋐򮓱􉻀񿃲𩸾􀃶􌤡񠨅𷂃𰀠𝼿򲔍𔹟󡄊𤹱𛧿𻺟򤏭𗅬򑃸𘘀󻹎􋿁񥇏􈯮򳐺𣇄𴨰􈅻𞜚󈢰􃪝󦼱񝸖򩴰򴯽𨭎􍛝󳶠󲠴𲈱򱇥𒅟𱙠𣈐򟄄񄄃񸛾򿴫񾛓𞊒𝈺𹻴􋽔𓻰򏠬󎁁􃔤񧸏󕐨񅼀񅋢񘻚􂛳𵈠󎞖󌄱񎀥󠸁􌼋󑯌󰤀󴔿􍟚𤽪򝣽𬎑󮘓𓸲񰟕𒂡􁧻󁁁𣧿󰁁󿳠𔶰򂟰𶼀񂏲𺺀񌿗􄌮񿇷󣳡𑨌󎿳򠗜𢊳񢜷񁃝񻈝𱯎񡐬󺓀󐓜󽽐򾼗񆖿򞴙𤽯򱟷􈁐򡟲󠀝􋗥𔃟񏴅𕃞􀨑𑁟񐊖𤻀񉼋𕿐񑓮􎀡𮜋𧻏󰸕𙩱󈄋􌴾󝴂𑾯񐋾𑾯񼈆𜷀񏏶𕽨򡈐󽱠򞏶𫾐𐘄󾾐𜀏𙾿𑙇𞹠󯜅󠄯򠏜󈂽𾔘򾼀󱃤񂼙򿃺󝾯󮨡􇇀𲘄󢁞񏼈󠇝򠔇𛌃򎩏􌆩󍼏􏼋񢸔𫉒򠃳󻊒󀤇󏿡򤤉𜺍􏗋􃈎󿟩󴈡򀏊𦇑򠨖𚁪𬫐򮽑򠱿񪂣񱘖򜨡𮃖𩡯󎥂񆨑򾕽󿟰񐈃󡹽񠬚𔌮𴴃󷰞񹸝񲴮򓤝𴄍􍰂𬀼񿜩񇊝򟣯􃃟𠴾𕂭󳸔􆽐񿃼󻞯򿴗񚾎󿸗󐵀򮋞􄒢𢃌𽆱񯤍𤓐򢷇𚼬񿋚𞇤􀂿𩎀𯟭󴱍򀃪󽅟󂔞񃶢󎻋𧎝򾭖񆐾􅻰􌆁򳋵𩉎𿸵󵿱򔹏𳺞󳻓񓿎򎛓𞻄򲈖𒋓񟻮𺶡򄇏󿀱򂤡􌘴􀌖𝈀񀸞𐺰񾓵𾐳󢃭𦓮󡨗𒳿󱻶󱈂񀃏񚺎󂘄󢎺񢈷󤭀𜔫󑀎􂰓󍱐󺉙􏷭񁤀񗻡񛄌񜆱񈇞󢠟󴟥񂎞􏁟󉶀񝟲򘆀򲻈𡋽񫗾𪁝񝎃𖌀񥅅𜷿򏶇􅌀񃜂𔈲𔀦𜢡򟃔򺁞񢗪𨢮𡿵𚌽񡻀󲱀󍃱􇴯󎃉𓠛󽷠𯽃𡞾𣳞𐷲󧄯𛀅󯿁񡏌𘽰𰄷󧢭􀼶𩆏񢩈𨿀𲬮󿷽򁴎󦅡𠨐󄿏񃪝𢽿𮧱􀀯𠜭𝄲񢧔𥼋򡘔򑶼򯇶󁶤𡫰𭎭󷂧󁽪󈐀󤙤򐣚򶑘򶋦󺯼򍪩򶾓𠪥񖃻񢪝􊉻񔏗񃋰􏯂𻲯󙿼𓖜򢓖򒵠񤌗󓽣󔺽󉵃𣱲񹏎󏇋򭄋𸆰񧾷􍫓񋆠񱶹􀊣򘠌􎺆𼓳󻃀󃄀𬽏󳊅󡏲󼏷񟾠󏓹𢅴񱖣󟏟𒯲򽋓񻡃𽉚򿐘𸦑󮃱񝬥󏧲񅳰񯐋􍶜󭗵󿇫򆷱񚇐򥣟󺸋򑸏𡂡󠳢𹊿򑇧󜅐򐿐𴽾󾻝񰐏񡌓󟀐񾔈򸀀𿱕󺄀򔬊񊄣𠀨󼋰񟘓𔼻򂆧𥃏󋠪󮍠𒨋󞃝𾤘􋃯𾧼􉀱󃧠𧅤𿰀􆏰󐼅󪁴󾠣𣼐𰇼􍆁򾼅𥅭񏯤򺶿򏬊𧬞񿻻𓻀񎄒𗶡񯴀񐁟􏛃􂿀񎤈𘽿󟴏𖮀򽳼򣺏񾃆𬼱󟇩􌿐󯾁󇀭􍧳𛽐𮇛󩀝󘇐𕹠󿻫𶌿񞜂􅄱򾷲󟿰󾻨􎓲𻏰𳌟򰗷𢃴򞛰􋻏󀖨􄻂򏴐𫌟𫔒􉃿􀇢􍻭󓀅𐐼󁧕𠀞󐺨􀾯󃢭󼻟󱿴񪀠񀜌𮸟񠯫򛸟򠸫􌁞𠿮󱂔󱄄𥬂񑏨𤿰󏒏𭆬񡗊󏈬򐒁󾊰𓼂򡼙񋠒󚆸𪣥򡭂󨗱󺳏򋡒𑣽𐅇􂎹𳄭𔵎񱠣򑺤𲒐󾅿󂏽󿭮񱈗𽻟񂫝񓃠򱘵𶈡󠒽󳄌󉬖𘬁򯠏𝂜񾌈󈾎򻏭󹴤񅂯𘽞󍯳󻶰񋞇󻭊􀶻񁻒񑠱𰼐񏛵􄕝􁊻󂴟򟫯𢎑􊜇􇌒񱇴𓈮󿬂􋃇򁔙󳾀񞾵𓿝񟘀𞼰󾀑𜆭󎳔𤽑􀠊𕄰񍎸🪲񲟞󛅮󢇓𶴏󤟡񐮿񰘘𯃔򲳟𴹟񮃖򷉞򚌂𳨮󎫧𣳡󰐀󵉬񤄀");
static const Tensor<48,24> layer1(U"񀸿򫴭󧴋󪄱󚯞򨨩񎶜􃮻􀘲򳷋󣕋󺏈󴏙򮘧󌨑󢆽񹼅􃱋𨛋󙏅󸯁𺑞󍳀󮪽󿎓󓻕򌕣󕎔򓏜򵶠񍩅񐘾򄶂󃸸򂥫󯖣򹯐񞤠񎩇𩼺򍴋񓨇򠶳󄠝񵎷򎯎񋄹򳨻񾛹񓫉񅨳󄦕𮎾𝲀񋂮򭈺񳚼󣫎󨗣󄷚񰎿򗞬񊠪󑠻􄠜񣮄𨨣򲻻𺎰򒦜񋀆񕄻񄝸𓭛򤸳򹅽򇎱򭼍􁀎󻓷񈀓񥟚𐄍𿜕󳂿𠠸𠁠󂄉𛿑󠜍𻨀􃫴򩵠򌻭𚄞򞄐򑲀񰈜󢥿򀈩򼠒򠨃𭄋򞌪󾻬򰨳𔀟򏿟󱃽񽿭󅿾񹴟🊠󰇹󯃿񜿷󼠐򤲽𜿞򡣛󢊭󌨜󸨾񠗪𴃖񟳯񝺵񋋮󽼭򌔣𜒁󡃶񠇄򟛙𦦺󁜎𐍊򱃗𑴿𿳷🆀󼄍𘿳𠔀󱣼񲘅𐄟񋖰񋻙򽺨𛺿𑿠򜲢񮻇򺃟񀷤򿼒𯓇󏹟򎼬𖡠𠀎󽎟󂠗򑧗􇼻򑶞񘄻򘖊𤉿𱠘󃪝󳭈񾐝𥂃󯀃󛸛񟳘𙅮󞐟𶷀񠷜󩮍񀌃🈾񯟹􀅋𯯶􌪐򠐄𢬭􃴔󢺠𤐀񥀏򭈅񎤸󤆉􈼸𦫾𱍰򭤁𤍭􀻌򤁭󤇜􆖾񒏴𩂾𔋍𚋄񽰁􌸰񎌟󽿟󯜐𑃽𡋻񡶡𝳶󙹳􅐒񇽢󏿵󽳀𵣓𾪰򯫀񂻰󿬱󦼨򃼷𘍹󐋷􀶫񏈯򯊏򚹋𒄲𼻊󂰒𝬬𣬮񠜠򾽢𮈖􆂔𬄫𥻯𰯺򵊀񱁍򦅪񂓛𙂢𡘁𛤒𯟞𣠐𪤇񗊐򑗎􈶰􋓀񃘫󱘊𠐒𲏥𙽬񭈆񕱴𺓹􈄹򣎁𛶤󫈈񗺁󕠴󵽑񏤕𐽡򾳈𰭝𦏸󉀠񢓸𕽎𑄒􀯮󄿲񗅟񮪡󨇘񒄋𻴄񕖊􋀞󉿘󌾯󑄫򜈝𽓛𝼑򮏛𠼒򀊚󼶾󞻴𚻰󾷫󸹰򲬕􋹤򮼍􊽁𮓬􄂝𑫓􊷏򠰗𔈹򞋻􈩷􎄧𨈗𢬗񅎀󱄉𑓛𰯲𢧻񽨔󮄏򑨭𨀱򽣦󳃍󠌈񢁠󻧸􇭻𴃔𿺽𢿒󠂑񛏦󡽒񟟺󐀎񾟡󾹀򣓣𙯎󑬩󻆰󣺛􈆿򄯘􎾭񬏠󒌓𿯽𸏌񬈈󪸰𰫜񓮰򅙌󽉕􀗄􃕵񏄸񦲄󇿲󥨛񎼢􇊊򐲾庶򛗠𣑏𬐶􇆰񼳖󋐃󄻣򺿓𔅿􄱬󸆣򈶳񳽿򏒃󝎭򧄐󏓻𤀎󲢲󉅯󣽌􏥂񐬬𯨲𛘞𬹞󡣃𸯕𞣿󲻚𻋿󮼵񠤅󖺴񜰤󗄍򽧯􂊍񌁄󨉺򀼮󇈪󯚼򏬃𯷴󿂂𿇨𚭣𿧻󯉰󠷨𙁰񑨙󩳁𒛿񲰯𭰋􃷐񱻝𩺽򓫻󴼻򝉠􍸾󑹝󒿭񼊢򵈡󋚧𧰯𬷃𒿐򞣶𩗾򊳪𸟶󓨘𐵳򐳧𒎅򆵌󯮍򾗶􎾏񂘅󵄋񻠎𩓡񐧰𙅎🋰󼒝񰇾𔙘𠐦󆽰𮠬򵫏𭠕󽮂򬟂񑠟𞘗󝆮𮰊𗂁𐦚𬅉󌸉𒲬󴐛𑊡򟌫𝾰񲃟𦷱򺧤󻾀󰰺𠻼𰵍􏘋򲄉𩼄󁻄󏃸𨷇񊜧񕐲󤑏􉌁􊿌󛋼𺊨󻐵􈋁򲓝󽄣񱊸􏌠󟈟𘶋𐋉􅏾񱠉񁈀􁳻􁼠󽄌󋱀񏈍񠆱𯖸򧱣񀻋󑊒򠓆󋏰󱨀");
static const Tensor<24,8> layer2(U"񹋰򃸁򏅃󰗔򏯓񄭶񍔚򴾽𼙳󃵸򀸻󒛇񜏘򂻺񋘾򱔼𭩻󳯙񽷓󌉺󸎻򣴎񌘾𿸺񟧌􃨄𖸰򐷵𔴰󰐍󾾡񜕭𖼫񼣴󴀿󔄗򿻔񡄘򪲡𢇚󃃂𔨑񃲻󒈹񉂏񯟮𘼐򜏟𠴞󎓺󾭚񟋩𗀀򏟌󎽋𺗹󴫸𫫕􍄏󞔍񄿯𠀎􅁟񏾢򠩼𚦭󅇤󠐝򯠑󵔕𔅏񎤋𦾀񮉃𣈁󄻫𔴝🈍􅱞𵕇𦾰򐣽􌑯򂤥󦲃𒃀񰳽󎳙󺶞󛅴󡾵򖢴򖠑𞞁􋘐񞗴𚼁򟤏􏏮񈆁𝾨𨄓󴀀");
inline void infer(const float*x,float*y){
alignas(32) float q0[48];
layer0.run<false>(x,q0);
alignas(32) float q1[24];
layer1.run<true>(q0,q1);
layer2.run<true>(q1,y);
}
}
inline bool revise(float*x){
   if(allowance::used(7250))return false;
   alignas(32)float z[8];
   shotClock::infer(x,z);
   auto p=[&](int i){return 1./(1.+std::exp(-clip(z[i],-20.,20.)));};
   double d=.50*z[6]+.22*z[7]+.23*(p(1)-p(0))-.22*(p(3)-p(2))+.10*(p(5)-p(4));
   return d>.015;
 }
 
}
namespace finishNet {
static const Tensor<80,48> layer0(U"򫧟򛶌󊗓󭠹򕯕􇈝󎂘𺼻󑶹񣰣񁯛󨕒򮏒񫐇񎂌󶾽𹼔􋴣񍐣󮷕񅏔𷞧󍬚𥦾򫧗𓴉񒔓󣽀򵏫𘶱󌹮󷪾򺾯󣴵𰤣󃲽𐯗󣸍񎙐򮬽󵷀򣺭𬡻󬉞𺏑𺬫񎪇񒀽󋎸􋴤󝭫󜑔𯏒𮰦񋾜𨎽𓖡󻹣񅦓󮶕򞯏󃑐󍺾񢠾񺺡󃶄񩅳󳗓򑏛񆮉󍛉񁀾𛚻򃶩񜼣󫃜򿯊𼹨񋲝񭜻󙗨񳮢󏡳󂋓񂎲񰖓񋫗󄘻򔜨󃬊󭸓󅍍򟎱󤌚񋟘􊼻񕹸􃮦򆮃󎃈𕎾𔇦񋓬򨤻򅊬򃮆𡯃󇂻𸎵򎒚񋥞򨸻򲭢􃯦􋞃󀝓򷎳􏎶񋙐񘰺񥺺񓭠󌢃󀃠򗎷󽎇񋷘􊈺񍙫񣮚􃧳󁡹򒎼󑒓񋹸򜤻򔮾𳮚󀕣󍣾򎎻񿳸񊈫񈰻𣎩󃮣񯯳󁥇򕎰󔚠񋟃񛀻񆟾􃫗􂔁񏭁񍮫󟸓􋷼𭯌𦷓򧤁񒑃􂋃򒒼󲏺󹀳𑉈󴎧𮬋𐆮񰴒𲨰򝮧􎉃񠜖􏹣𽿜𗕀񨋻𺉎򾼘𷃑򽤞󥀐񦳷󵃞𐜎𖅳𠴝𝅭󮍿񚮥򞋛𒎋𾣇󒉟񂷬𣁾򞙕񫁃񏗼𚊿󠌓񃹮򮷧󁒎򒠚󬄯񰻧􀵻󀨍􉮟񿤋󎂝񫰙󮸸򰸕􏿟󑯸󗆑򰘯𠾱󾏭􂁟󿠞􊉟񀬇𧾞󞸋󻇽𴊱𞿤󫯣󾺀󯛼󑃲򏋸𤓠𣰃𳁛򁠁𣉐􏼔񄲂𠸯𺈿󁏻𖓞􋻘󳼭򿬉񈅂򀳇󶽎󽔩𭄓򪠡󤸀򾺿񑻐󞧚󛄯򡀍􆿯򡿪󸿾𑻵􆂯󯫖𱼡򢞹󺹠󟣝𵥟𽗲𜈼󱰭𽇾򳜩􌉽񑨢𼑣𿸛󾺎񲴭􎉯󒯺𓽑񱛤󼸑򐤊𲻏𐇞􊁀򀸚𖁾򿇳𞬠𐘆􅕠񡔏𕀀񁴉𷀰󠘁𢾂񣬔􇹂𴯥𼂑򚄨𖯮񟏚󻆊󓦥󭾎󯋪􋉂񏇘𮂡򎇨𐇏򜳐􇺐󎴘𙈟𽔗󮅃󯼏󅁡𐻼񂿛󯬇𿆝񞨓􄼝򏔡𥼛𡻨𦀏򿗸𸻞򠸡􏳰񻷞𒰽񟴋𢾐󞬋𩄿󀟾񌃞󙤄􄇀񯄉𨂢񡓎󼽯񞓞󥿿󟺫𚾂򯀋𐈂􏷉𘺎򮇹𕴝񐄧􃁏𝨏󿌰󡇟𝽞󳻹󽽁􎫮🹭󱘌𱽠񿗷󢼝񎸐􆽎𯇈𔼰󯫨󆽑𾞼𘽯󠤄􃼾񏃲󻣿􁧭􊁯𮻸󺾰𭐦󝁟󡓩𜾱񾬄𗷍󱈤􆿿𞣸𞁞󐀁𙀟񿰐𩃐򐂇􅋀󏺫𚽱򞗸𔀡򱳨𡽰񮿺󍄿񯸒󯿁񎬍󝁼󿜁𖿍񎻳󈿠񱣭𑆫𐸝􆻌򱠑􏷏󠗰𳽀􀄭𣃑񞒮􅄿􀳻󓄡𲿶𕆯𬇼𫿮񎙈󦼏􀈮󜻱𑃯𚺠𿿊􊾁𺼛󬹯񀌒󶭵񇿤𿾗􃃟􅲇􀉞򑆑򬋲􋆴򁱺񇓶𤁿𴊲󶭶𽛂󢨼򻉻򅁗􆚢񵏵𫸄񲘰󢆾򯯴񓺎󱭖𧍐񎨇𚁠􌧘􋳞񮄄񆓮𭟥󨿠񁋵񗅞󁺺𓸶𱤡𓸂񃸧󺹏񱓾𵂂񏜂󿃕󢛤𭺿󳘜𝺱𡘳𬁡񯈓𔂭󯌆𛈠񒐐񧉂򱤙񡒓𞣕󽻐񳻹𼸯𝠘򌑡񂡈񆊾𓗁𠅶𱠫񞆰𒻧󯈏𣨉񆄡񐼔񅌟򄍆񙻞򭸥􆎞򯷰𩼀򕥈𨒢𒐢􏋭񠴪񹅁򓣷𤂾񏣥󯆢𑼑𤿻󲳐򏵳􌷉򞙓󖇐􁄈𩬍񟿏򧽙򏛑􎩓󻊀򯠿񮜂𲌪𪫸󷍿򑙖򤧂􋼮􁷈󜱰󡀈𚿯򮦡􏁠󮟎󻄫󁟵󸹠󡷦󱳐򐼊𭾎󰔫󒄟󭴳𞅊򁧧𘉝󠩍􀸠𽸯󽽿򐆼􄐩򿧹񍂁𛲙𓽀􍿼𞃂񣇲𬶡񀌫𤯴򑰞󖇃򎃡󖊁󟳡𗶒􃻵򵽍򑜒󸋰󀀻񅏢񀽁􅿛񢤟𯼳򿦵𱾲󴣦񰎃像󤭤𽡅𒭬񓓖񥹀􎷛󒠖񌰿񤟵󅢁􃞨𧿥󣉔𴽿𜟰𹘅񁙯񓀳񤋽򵲁󽸥􀿒򑒏𷿤񅹙󈇡򏿳򁥽񭟱񭹟𠕐񻕿򏟷􀕐򠳭񗽵򨟷􇿣󳈎񬬆𕯑񰡌𦂯򟏏󓀱🐋󫺞󿄐𨱿𠓬󩠐򟟧􄄎󟣉󦺰񯧋􃂡󭔘𢽾򁃃𶌜񁛶𲻁񁓯𳃛􍣶󼃰򑢹􌎎񜬛􏼀񟈆􍽏𻏷𐺰򎸆򵽠򯿞􃀱𿛻𧎱󐠵񆋲󏤃𱻝􁟼􈄛򯠎􁋉󯧻󫸡򮬈񂅏򡁁󻿿򡋱𳷍񀔎𞽮񡴐𐿢򢈠󽽡𐛚𛁲򑋽󺃍􁛽􋼀󑘬𒽰񏿡𜁒񎜊􎂡񟠞󵲔𠳶󪽜󾛶󥽭󿧽𤔟󡀧𚊮򙜭𙊯򎿶𪆑򿐥񈮐󿰉󦆁𰰋񂁾񯳏󼻲򯫹󍻟𡞥􍽯󿠷􈆀󮳿􌳿𱈄󻹐󏇪𙃏󐫺𴀯򏐁􀾐񽟾𜃐򯜀󸼁🯹𠋝󰣿􍁒𡴃𪻠񐗬𣂱𰓱𝽟񠫽𚉠󝷼𓸰񟋹󌺏񢓿󛼠𠳭𯿐񑀐򷹓󐼁󹾞򁠂𡻍󀄉𙵹󁄋􈹰򰰘󥸡񏳄𓄀󰨎󲿾󠓪𹽐򐎻􅸅󎟧𬺎􏬒󓼝񽷪󎹳󎿏𰂽𐬧􊀀񐪻􃾭􁻩󸶿󑣋𿌠𐃪􂂀󏫾𔏾񮐑󩴝󟌏𼁁󄌑𦁼򶌐𝿮񞌄󊵑󱀌􆇾󲈯򄉲񶣨𔌀󱹇󧾁񭬼􋎌󭕂󤂞𜫙񁸏󐣲𷸡򞛍󙽰󱞁󕴭򟸄򲸰񞼇󭂼􂈑𠻞񭛵󟃐󀃪󽿡󭰋𪾏󐞂𖾱򎇈􏅑𾔄𒼎󛫿🁿􀣽𰶼򘦎􁂏񏷻񉿍𸛂򹸒򞴛𢀍􎇣󹺏񟛺𘼏𯟧󱭋󠜠񊸾򏤡􍆾󼗅󷛣򯝔𧷛񱢼􊽌𭿒񢷤𗼄񑏔𓖼󁓎񔏑𕹢򰵀󤎇􌷲𰇎󱛰𫾾񾜠񦽣𴫾􀹰󰗰󽾞񣧸𭔠򂜌񃌮󰐩󟉝򳋹𫂡񟌢񍙯󎸡𝸿󁐥􊽡󳜻􌅲񐤔𹹲񱘝􁷀𯼉󽄐𯟼󮗐񯋵𫃀󿠟𜸐򝻼𠼾񯳼􊽥󁬖𙋏򐄐𤺯򱤇𪇂󽫭􅿬󐈘􎂐񟄵𲹐񡃘𗄁񀛻𤂀󝌄𗌐򍸂𚺰򄟔🺣𼤎𻷾򰣷􄄣򎋠󬂁򰌚𫀴򃀉􁄍🔋𩷊􁑝󒰟򡻮𥓀𰓧􉉌򡬟𷅐🧧󵅯𣋴𖾲𦨂󓻢񐸍򔻰􁧿󴅀񟧾󤿎􁆁𬀱󯿮𦿏򐋏𨃯򬷣𜱞󡈡𝬟󎳺󿉑𠫕􊂮񽠁𝀱򐋯􆂍򠯺𠾝񰀊􉹠񯓅󑴝򰗶􁹽򠏒򷿬󰲟𛉝🗒𱁾󁄅󁁂🸑􅶏򞨕󴇁󿼛󯁡򰏲󵾞󲓩󴼐򂦶𺷯𠈜􉽍򰀐󱆮򢠎𨁱򱇲𶲔񃑘𽊑𒗯𐄟񓨵􍽀񰌰󹁰𒛰񀻉􂴓𴺂񳧅󸊊󠀘𦌏􀠁􊷕񏗧𢯝񀤆𪋟𑓠􅈀󰿡𞃡񛴁𾳀󟈶𩼀𳈊𳺑󮋾󝀟񽆩􋅯񞻸񍸀𠶱󔽀𲰑󼼁򮸰󭺎񐷲𕀏𐓸𭁐𥗯􇳵𲗒񴖀򟇻𨸻񯴲􄆞󄈂𑀟񑠏􍋱񁸅󥈢򀏾񌀢򏯻񄊞󱜖񄱋񭜸󵅝񏀷󽎍򓸑􄾑󢠠𢁑󭨯𕁿򯨛񏁁񡘄𦃢񞠔􏄲򮈛􊅠򎔪󯼒󱷱󎾰򿳵󱅌򝧻􂈑񏿉􋂁򒷛𥅑񂃶􊇂󜷼􎀰򱘀􀋠𪼘􀊽񽫣񅉱󒕅𘀰󝸭𕉎񼜧󺂀򾏥􏮑򎨌􇌼񏐌񔻜󀳕𔵾񱓙󽊍􁋛𝅘𝅥񰜲𓴅򟰅𦿡񞴆𢿠󰬈𑹞򐫸𶁰򲧶𚀯𰌯􏾐򯳲𹆁񛳵񛵮󘙁𨄮򞐀񘽾򀗏𻌁򬺽􄵈󆧟󽴰򟧭󘿳򜇨􀷞􍳗𝄉󫨒󜿲󾫟􇀯𰨚𘄜򯳘𼈱𠬦󤻏󯤏􊺐􍼒𜶐𰏵𯽀񣴥󪶰􏌂𗂾񀚽񐸣򳱂򑺰􏓽􋏤󮵏􃑰򳚴𒂏򰃟𘾞𘇙􈺡񁏊𨌰񮌆𠫠񌳓񇿎񀮡𠷅𽴓󵉢󎸍𘀮󒣧𴃒񰏦􁒓󝃟􃼬􏸚󭴧􎸮񈷯򽏸󚾞󯏲𜤐򯿮򶐐򝻮𖀀𬋢󷅐򍃨𦆯񀘝𮾳􁓥󯎠򱫰𢀭񎸕𳂝񲫨􏹮󾿠𐁀񐤞𜈯򰛅􃱱𐗱􄍍󯈏𜁰񲣵𕸯񱛸􇈻󐜊󺱍򠛺􄄲󐴜𼿭񟻿𮟵񱮬򗳨𡶤󩐎󒤫򑴟򿫣𠴡򐀐񍢅񐨍񨽟🈎󄀽򲄾󖿌񌮺󸑒𱓽𖺞𣜖񊹗􀃳𛃛򢟟𾅟򪲵🂯󼱽𩽠򋬚󾃊򠌕􉚐𜧰𺻑򁜅􋽱񒈅𘿢򠬇󟽰󢧧󴁀񡐀𒂌񐥔􄷍񑔙􈹡񏿓𯶰󢛼𻽯󍋟􏀭򿰂󺈰򿏲🂏񉤆𐇮򪻿𔼁񑔕񂹓򰈀󍅐򁀄𒽟𾿉𫆎򢼂􇃠񐠍𠑁񃴀𛂅􍟛𗓱𐼈󿅭􁀫󺾿񒏯𓾑󗤈󿻠񠳬󨍢󞟵󺼾񾸸𢴣𒕿􅛮򡇜񚻑򌵯󤀰򁘉󤻭򝸑񌥠󿳹𫎜􏋪󥽀󒻸𧷠󡏠󓺅󗿔󐹱󡐃􏹨𠬌􏺲󏀑􆵑𢳳񂷞󿁶𬉰򞼾𑾑􋛧𯹴󏤌󹿡򀏵𱸡񑓩󟾐𐃽󻲐񿬌󡽀򁜆󍅏򀄞𞈡򿀼󩶺𠰛𩾀󞛰𑁀񡣴𩅿򹼖𒼀򌯵🁠􎳜󹾐񛀂󾾿󏻬􅄠򏀪􌃑󰇴򜁰񟟸􌿿𯼖󵻎󠳾𣵿򏋕򷿿𡜺𤹿񽀠񅰬򻯽𡆁𰯋􋁝򠀈𸁞򱏴󹁯􁜎󦸮񮼂񂁲󡲮󳂰󰓕󵂰󀤆󠇯򯎢􎽂򟷂𥁱񁣰𶠞𢿵􍇰񿔏􍁎󟠖󝁁򎁄𢄚󿜤􁅴𑠶󺸱󄠁󹅂򱄋󳆏򏼂𒼰򀐝𚾑🸉𝄂􃘌𢵲󣸗􉷟󟘙񎌼򱠙񆃕󁀛򿝡򒏛񦾼򰀠򹻏󁬅􉋠񯔘𒂛򏤗𓯡󁋭󱊭򠤟􉯯𯋮𞁯󫳱𜈁񾯅𬀟󫤀󾋠󝐋𔹑񀸎򶼒󞯾󥄑򯄄𭻭󁣎􋈮𡿻𣸰𰴡𶑂𣗵𡅥񰧸𤔁𾣤􂑰򐟴􂻎󿄍󠻏󂰎󸼑𠬌𓅒񯘄󹸾𾿚󪳢򲝈񐉰񏫜񦁃󬬢􊾏򑷯𙶿𰠐𸭯񯼊𰎐𡌋󖄱𮨄񖼑󂿷􋿥򾠇􅼓񿬳􋾲򡏟𞍰𠈘𞆁򂗭􉾟򿇏𩁯񑇠􉾰󢣯𖃀𡻲􅶰򂫿󴸀򰼤𴆽񒤒􉃞󏈝𢂰񿸂󸼏񽀗𙁏󰬆󾆺󏐔𥄀𐈨𐱟󯳞􎃡𐀀");
static const Tensor<48,24> layer1(U"𫟭񃵈󀳓󮗬򌏬񜲶󌦭𣸾񢝔𫷺񴢋󢁙񎯑򎀝񍴁􈄽񯳡񣻴󋮻󯯁􃯑􈳪񎧝󑞾񻏌񓵛񋫋󮳁󵏔󆘤󎻩󼊽񮏑󳹗𩻣󰕎𧏥󝓠񍼼񣴻𾼻󣭪󏢃󊅇󀎧񛜄񋇑󚠺򸧉󃫷񨪓򸷎𞎻񖩸񋃔𵠻𶇇𓮎𴪳򵎕𵎳󅌯񋑽򢬻񅺆𳮋򇖃󂮆򺎢񎎛񊂯񗈻򰯦󣭪񪉓󈯹򤎭󎳛򹺕򎸍󒈼󽷖󔾀𐀜󁗏򭬇􃄖򮇗񲐫񲶲󪄂󮗲񾒷􌣑𳆀򑼼𙵟򭫓򢾃񛍭𭶿򠯋󎬏󟸧󼁠𜐆🮴򀨺󿃒󜀈𔪳􀴲񋸲򯰙󩍏􁤈𮃼񄈐󃅰񎇩񫹴󃀮󰻹󝻥𩇒󍌦󷱞򔺪󯢔𑞨󤋞񂞪񗢏񠠻񤍮󠋿󡷓𛧇񐁳񾺿񒀑񋨻󷇰񠬜򵉍򼯺񦥲񌱥󪂘󱏐󲿅🛨񅋽󤿒󵟹񫲮󵠐󓲓򚲝񑲁򷜳󡾁򏡒񟛪𙳃򞣁蔖򱀘򅍥򞘌􅾔󀾾𠼏󠬠􈱒񣡕󇎿򿽆󟉳񂏨󫲎𝈡󪿀򑺫񝸒򱳦󿋱򄌃𪅠󜲏𝍁󂍇𘎐񥴖򚐺󛚲𨆟􂸀𸑬􉢷񆷳񀳡󭻮񆸙򢴼􇀁󽪤򟨆󺟹񑃱󳱈򏻯􍿿󃗔򮄄𡤢󥴦􀴙󹎋𐿼𦖮򓽍􁤢󞋝󔗸𨇸𓈾񩫕𜵪򗚁󕮼󐤯󻢡񈟔𻻞󼜚󔰫񍛖􄺑򬃚𜊱󛠉󋯩𮬒󞹺򔰎񑺰󂲒󩒟򾰔􂌣񑻍󾩞򋠞񀣀󏻬𛄓𜻳􀇔񿒻􃺿𝔠𣬊󐻃𓠐𼟛󊵘𮧾𚠶򯛬񧿣񟘤򾰴𑥐𡋓󔺠򜱯􌹁򓇿􃲞𖥌󺛾󏺯񻴊𯎮򀄏򛷂򁲰𧺲󝄤󎩈􍬊񀺁󹵁𓀏񛴃𚳲󫫝􄆌񱷃𝯽񮐙𰋱򁈷𜵛񂃹𡈾񳔚𠑢󣐒򫁼🼛𕾣󳨧󦄍󂳬𽬷􇿪𘕔󾁖򻦢򅟂𦟵𖧬򹉡𜤁򇹡󒫑􁰬󑰐𴄮󣴒󭀯񡻾􉺂񀑩񁆑񔌍󣬰􉢋𤅡𺌵𞊠񀐗𣻠􈇯𥎩􇾮򒶼񢿾􂁳񟱍􍽛򈳯𣷺񤀘𪅽񑊵򕬯򏘕􏦀򍫮򿲮󢄊𺴱󰠁񴅿􎧱󭀡󂛐񤹢򠯵񡔣񡸂􊇠󱼂񒠱򟯸𖈀𯐉󿆀𠭊񨆱􎷆𪿟񴗛򦴺󺜛𺅸󢈔񁋠񪌁󼂏🴻𯇭񽹍󽤺𞼙𶂏򔬤𿶒񿣱𵄫𿻊𔩢󢀏󋷰񢴧󉾐󬴤󷰢󏛗𩼢񣿩🺯𰼕򑥡󟚁𣑮񒿉󴠒𽔨񤒓򱂁􅐰򽒳󦀂񡈙񄘤񞞲󝇮򁲘񕂐򽠒򑋊񏖁𼾐􏁎񆆋򽒣󸺮󓋻󝂋􋏻󹊰󛈞󷎜󐘄􎱂󋗺񇂾񿼠􀮒𨯌򾈥񏴁񒍏󭳯𞠘񁨮󸨯򀴇󘁂񍚖𵼯򣅩𐒟񒫸񑿟󠰱𻈮򴨫𦸡𮿗𛂭􁔂񄌰𿦡񁇠𾛟􅺍𻛻􁳝񐋷𢁸󓈬𨺬򏇪𴺁󈚘󘴌􍦭󐡠󙎼󧅩󫾿򺆛𫓢𼯳񏃳𤼿񑵀󊀢􀠦󴓀񁳳􏃝󁰗𻋒񒰋󥇑𸨞󀱱󢀞𯇁󂃬𜏁򎔗🿣񎷰􉨼򾻄𙄀𣿬񮅣񽽀󁅯񂕈񆼏񿠫𐠘􀈎񂾝󾸚𴆰򚛲􂿏񊤀");
static const Tensor<24,8> layer2(U"󘠇񳺏󙋻󭡇𒯫𬐝󎥲𹐽񦼥󫷚󾞋󪌏🯑򚱅񋍍􏼻򕪌򣯱𐀣󞑡󲎻񅌀񌒧􄈼񒱸򣬉𕄀񢗰󶦐񡨗󾄑򁲈𚽏􍰀𓹾񑠉𔃁𐈊𦆱񀧙𚿑򒿕󺾞񐌙􊀠𰇹𠽠񏐛􃽡𐫴􍃝񮨒𨁟󰸌𡠘𨄭򑠘𥬙𬉐󱤋󷁁񣕃𛌒􀜁𤾑𠫽𪁱򒣷󴠟刃񨾐󑇡𩆞󽔔𪇽򀘞𞹐񢄼𘒒󠪁𿸌񿃔󶷐𿋺𓼁񑃰𲻞󁗸􋃠󏌤𞍞󂬡𬂁񞟛󙶭򰖎𴀑򿿻𑿻򑬂􆾏󀇺𐀀");
inline void infer(const float*x,float*y){
alignas(32) float q0[48];
layer0.run<false>(x,q0);
alignas(32) float q1[24];
layer1.run<true>(q0,q1);
layer2.run<true>(q1,y);
}
}
namespace startNet {
static const Tensor<80,48> layer0(U"󎶬𻷗񅡃󙟀򝯊񁰤񋫎񨴽񹶺񣵼񳟛󣪍𡏓򠴜񎧱򴶽񎅛𛱇򍘻󥕩򩮻񤌏󎋇򟶽󃈾򣵛󨆳󾈁𹏬򄍷񍍂􋮽񋠈񣴶𜐣󞶶񖏚󒇘񍕝𳰽􈲱򻵺򄬓󫹞򮏑򷃔󍺱𣼽񧳁󣵑򕚓󢃤򦯖򫴂󍥙򰞾򢤍󛷿񳝻󩪣􈏏𶃣񍓬񨔽򋒻𳶇򄊓󿇇񁯔𹪈񍕆𬶽𫍐󃺱󟢣󥂒𜏛󛉘񊶨񕄻󱝭򃭺󊝃󈔰򶎬򃙮񋌁򚨻򄹂񓬶򋣓󄚷򲎼񗵿񊬝򞄻򯁩񳮙󴁳󕌓򗎩𪠳񋄼򘈻񷗈񓮫񝷳󁉿򸎱󗁱񊺬񓘻񣎪񳮌󶭳󎻳𪎹􌎉񊗄񚰻򟍚򳭇񼴃󉿌򒎶񇦪񋜞󰔼󷌓񳭒򬕃󊃁󒎸󵵩񋧹󈨺󋦩񃫹􍜳󂱛򛎤𳫿񋫷󶈻񠘪񃪥򿯃󁭳򜎺򿊿񋍤󚼻򁾆󳪚񺰚񓔻𗠚󫙎𐤑񰊁򭤱򭯹𝶤񞶻򺎬򎏆𐟆𣭭󌂻򞓙򣪯񻻢񘤝󄰅􈟾򴅠𤈤󽍽􌜱🳖𾠕𜻻𘟲򟀉󀧏󠠦󞄣򻔅󞒲򡍅񒟿𾥳񱼟򱛡𠿠񠿵󤃞􏴘𪹾󟔂𺁀򐯲񘃟񰯶𘀱𾷶􍬎򟞵􊁝󡀔􁻙󠀊􊏁󺃄󠂜𛫽󊿈𽟵􄂁򿜙󽆐򘄂񪀯򰇽󿋁񫘳󜁎􎰃𪳁󀄃𯄿󎧸񷁴󏗦󿁯񯛭󆂯󏧪􏈡񒨆񃆏򏠐𰿟񢤧􊋥󕜁񚽟񰸈󴿰󫪔񛹞򑉃񂰾𿳥𵾁򁣶󙴠񾓢󼺲􍈳􃽭򌫩򑘳񒘏𨲎򨓥󂵭񁷝𡖍𲃪𑀱𐇟𖽒򑣺𧠝񾗸􏀨􏻱𼹞𱋹􇀽󟨺𺆿󨆞󲣝򰨰󻾿󒜽𝺠󱧄󷻢򀸉񢼟𐂾􀁀󀰍𯂯񯛣񛼀𐐆􇃐򱼊𖀡񑤟𙁂􀘀🾄򧼥󺉤󀬂󱮞򌣤𭽑󭜇𻀒򶄑𣅁񊧳𚈿󎔆񅇝򦕢󥂎򿠈󐉡񾤏󆇲򐈌󮺍󞷪𨇁򏃺񝹎񯯴𑈠򠈚󱙀𾔈𖃌󒏩𝁝󜇲򳻮𴄉򾾢𜶘𨼑򣀂𔈑񐌹𜄿󿣢𧁰򮾻𦃀󞿰𚂠󁐄𓺾􏬗򻐟񌯵􉂰򟘒𜸄𠀆󷵿򟬏𔆫𾼋􇆢򎳸󿿐𮠆𕿋򁯭􈻐񿠊𰃀𴼃􌏰󮏯􉻏񀡬𲺿󰓀􁷱𯓱򝿃𞪥𪄰򏬝򳺾󏷗󣼏󡧩𚄽􎷬𘑎񯤌􃇿𑀎𔽯鼻𗼏񱤄􊀐󝔀𙽂򐌂𗄀񼴊𕄐񀿷􇄰􀨁𡿠񿗖􄆾񀛵񃾀񯛸򤉐󏯝󨿎򐟿𥄀򿤉󲾏𮬄􋤱򟠉󽈞𯬐􄹯󒐩􋽙򽼄񘹀𝟬𼼲񿒬󵄏󀢁򸃑󃎠󬇽􈯊𛣰󠏺򑫰򰾗𔔌󓈍𡭣𓏀󯇢𺨩󝡮񲐢𗨞򇔌򕥔򭢾􋎝𜣩񩮠𒇔񮥵𲧱𥹲򬬪𙼟񁝲򏌵󖓨򒂰򎝪𧽒򱷴񬹱𑍀󲾯𯘃򌺾󿡓񃾯󿛬񰾐𽻶񗺯󟰲𦁿򎄄󝋧􀂿𢆔򎯷𚿇󯳧𔻏𰷩􆷰𒋻𐽯󀛶􆿱񫧪􃹠𥣱𐁑󾴃𨿿򑔈𘅬񟔌𸁱𰘇񠗒𽯣񾄾򰟏󱃎򬬅𬮛󫴋􏾾󜘕񈕬񑋜􁸀󑼞𺔽򕯒󍾋󕌗􈼰񌴔񎸼񴴟􍀽񭩴󷲯򛳊󨲰򮴿🸠򓨌󛈍󠃮𞈡򒤲񖾜󞿪򿇲󟟻🮀󷿙󍀶𕖋򯷑󐇱񐼎𙾚􏭨𢠞񒀭𜜙𝵝𫽻񢌱񣦕򑺞𫐗􅮬񃾡񋅟󁟕􄂡񱤃𬀑𿢛𚈏𿌎𻀿󐳏򘄱𿛚𑿰򠔍𕱚𐡃􇂻󮼉𣃩򥜔𞇰񿨎𐺞򯀓󵃄񲨌𑆯񛷡􀁽𸻦𔹾񑣱𥅁𞗡󦶬񿻮򹹿񠨡򪚑𿼥򶄏򐴅􏮟󑋥򠉐񠬉𣮀􏼈𞾂񯐅󴁰𐘃󲄀򙰋񃿤𣌇𖅠􁥼񠾽󾥓􅦜򨄜􁦷􁿙􁢴񃈁񟩲򯫏򑝽񀀐󍟶𵪊􀄬򉫚򑏞񈓢𶆮򼕿򏾑񝼃򏬎񘄁񫏲򧼡򏷳򜊛򑃙񭹿򑆗􁣘󴟽򺸸𔰴򔬽􊺷􈇰񞼃򳌶񎽃񥌇񍔓򝻟󨗣򳐋𡿔񽼵󄖰󃔥𺉰󽷳󱺁󑐉𽙏񟠃񅹥󬀃𢏐񱧢􆉎𤸏𒅂񟄉𷈟񫛱񛂒򞼐𘃨񟣋􊽰򚷨𶾮󽬤󀋂񲗶򑹑𐈎󼉷􁰡𝇏񣏸𼀡򏄏󾳌󯋾𤻮󏈆𺁡򂤇󿽂񝳱𵽏𓙿𼁯󵻼𴀀􃈢񡊐򰃎󷄰񏙔𓁎􎶛􎸀󃒳󺷞򲟲󙂟򯵁𩳎񿏬𓭦𮓳󻖳𒗖󌧴񡓳󖺺𯇒𢌺󜯱𞵘󎻺𥇰򭰥󸀭􏼷񋊒󾘢󞹠𫺗刟񒅔񸄿􎪳􈺰񠏥򚸟󡚒󘃁񿴇󬍟􏬆󲂮򯣟𙷁򏳴𧎙󯧔𜂌񐣶𤼤񊓪𒻀􀃣򿁐򟷪􆇩󑯳􋼰򃬇𞽏󡳛􋃏񐧟𧻞򀻨𮃃񿏻􂂯񿛰󋨀󰫦󆁾󐫰𬓎򲳹򻼂𑄗󪼍򐘊𓅟󎳠𳽿󓀦𐂰𭃪򹾁񫋼𩀰󤜥􆇤𒻠󜈂󾚒󶮱񣃵𼼢󠄜󿫞񍂆󸆠𰬖񍱍𠣜򲼐𛻹𔃿𡘘󩰎󠛹𣷟󏃜󺂾𐀀𖒮򿐚􆾊𽯾𠸒񠸂􋿟𰨈𐽰𻧧󴬿󑓞􈅿򠵍񶃿񾷎𔂽򁟾򯀀􏭣󶃿󟠑򵀯򟳻􂿯󀰙𓿮򰿱􀀓􎚬𕺫񠸌􁻢󱜌𡆝𐿧񎿟򯳣􍂂񅨝𠄀򠬃􏾍󞯮𙿠󠀋􉅰򀘹󨾈󏴡񀁡󱗤𡱏􀠆񟁰򯿭𕘀񟠁󈷁򟯸𜾠𮷶󻌀𰯴𨿠񏛲􆅽򂈊񂿏񠬅𐄀񌆃񹭻򃍖􅥩󋂆󽠓🾕󊠑󼣆𓳄򁶿򱒌􀂗𗙖󄵿򳾉􉟑򺪀򫲹񞏰𱣡􇒢󯛦􅤝򯇀𗮼𭎫􏃲񡃏𤒳􌈟󽂍򰸃𢈢󆝞󬕍𬥁􅦾󁘺𣿑񛉊񤓿󡌬𘀴򠃐𶿀󏓩𿽏񯈦󼆫󏈚􍀡񌿾񟱳󿿓𫽝򒧏󻿶󇰏𓸏🤭𛺡𱰄􋅒􋘌􆿮򂈊󿾠𾠅𘾠񰌅􏀀󟌞񩁒󿃩𣇟񿗿􋫃򏏛𜂦􋿙󰥀񐰍󡲞𮷮􎓳󠴛𥷠񏨀𘀭𑠨𕂼󂌂󅵯󵘋𐽑񖪔𡻐󦨤𑸿򏆭􎈯񡾰𥌱񁎯􀉠󳠉󴺀򀿼􏊟񟄒󑇀񛃭𮰰򤜉𞾋𠘅𣼐𡋣𕄟󏷳􈯱𝯘𐿋𝫷􇿍𐗺𕻠󼛱􊇰񝾧󺩏󎰕󾮀󀣮𣵱󐘒򓽐򏍃򧆪𱺺𧹹󎌭򚲉𡯪򭾳񰛼𞲬񮼏􃌲򿗰􆽷򰗁𕿢󞋮𢸺򏟞񬆭񲃝𩉋򴸝󐋾򻏈򑵡𞃛񝤲𣀸𣁑󠏩󢻫򗿛󥿆󳫙򡏢񟣹𰂎𿳶𓰠򱿩𕇍󐷧𗼮񒈀󔲲𭟿􌺾􀟲􉊼񠴡𓀑𰋩􄵐󜸮𪽠񰤙𗽟񰕁𞿠񤐠𣆏􏦖󻂏󎑤𞾀򏫲􋽾󀠙􁫱󃘍𑳞󱧺𣆷򿋶𘔮󐟪𙿖񀫿𐔡󑧶􍽪򀔆􄋊򰰄􌼿򟿩􀀁񡱍𝘐󎫜𖻁🲫𵻟𯕃󿶽񯰛󄇎𠱋𙷝򯛨󺸿𐬞􊻱񐸎𠽍􍴛𫾎󽓗𑺵򏴀𛂞󸬣􋾂򭳺􅻿󤸓􊂓򳟧󪇟򽐚󣄲󮿮𶁜񡢿𛇐񭷏󂂓􁄃󜅓񰇫󢑡񿟯󦀯󟃩𥾠󀘅񱈱򟼇􃌾󯜑󤄀򟓽𜁐󀨝􈂩󽠐񌁟󓏲𤼿𥽆󷾏𼷰􁼟򎱡𖺠򬨠𗻰󠨖𤂐𾿎􋿀󀼓𒄞𰨓󥔎󻨋𔮐򯋺𢶭🼎🰏󍤲𦄨񿌄𐄯򯴅𮄥򡏷𜁍𑸏󶃡񀀄𪆐򒳛𝱰򠃇𘅀򮛄򞀯󯶼𭼐򐘃𢇭󿇢𷽂𐟰󣻑𰋬𱿰񀍿􍀡󁋴𸣂񁚺󸹂򟀅󰅜󏤁𘻑􏸁󪿯񾧻𑿵􎐊𡁀򏣴𝀽񥟳􄄏𞸀𥿰񀦬󮂎񿰓󒂟򀃼򁉟򟓷𶺀򰿫􅑿󟼈󙼀񱌂𛐟򡃿𔩠򠟼𨾿񲔘􄿓񕈕󪾐󍤎􏽀𪎵􍿱򲣨󾉰𿾜𜃏󎌂𶂡󏟔𲀏񠠧𮁟󟰋𒄏􀣭􅿡򜘔𫂾󟤔󷼻񎯵𙾏􎛳􊂞󢋶𐩥񯣱𖆻󡧹𩌍𰘝𑣏򬏞𗄌􏔺􆣟􀓒𦍐񠩁󄸠񮛳𔄰򀸃􄁯񐬍􍅿󏤒𜽞󰘃𡽁񟋫𗾁󰏺𨉱𰕂􈁜񿌂𚽽􋇯􂾭󰰅𬺡𚃳􊿆𰷨􋁞󶿚𕁟񪟬􅂮󿸌𰂟󟰈󳼽򟳬󨄏򟓰􊳲𱔱𷁡𲸐𕑑刀󻀒򁫶🵰򡫺󷢁𡀎􅾀񀠚󿺎󂈁𽿑񳌔􄿯𮚓􃂏􂬔􉍑򯌨􎿎􈤥𧁯񿖾𔂀򁇑𷻟󠐕𐂟󠀌򣸑󈇹𶿀🠈󾗞򃇴󱍒򑏝󮌗􏻧􌒐򞋰􇷍󀤃𞊓񞋭𞂏𰌠𢂱񥇋󕽯򫵣𞇾󐽍𔑠򎸵󿅯񠘻󹺠񲙌󀗣𣬙򦜑񠜐􉃢򂃟􊅰򴈈񐨻𠈁𑏒򐵒𭄅󒯞󾸐𢗸􀶛󕿿𠋄󐣧󩀟󴬃󯾞󾏫𨸰𾘋󾻲𱧔𲮕􏷞񃻴񐇢󿨡󡌐󚂰񿠃󻰿񮼀󾿁􏰐􋋏𱀎𑄒𿣽󪽿󏠜𖿜𘸗󉁰򿸐󴆟𸉡􂂀󼟸􃄁󠀈􂁐𪔏𩃰򟧠󽁁𜬉𘅯􀄍􍂡𰌎𞰟򮤐󼦞􀨆𜸀񎌜𣂲𠐭𶵡󞤫􈸐񱰔𧄌𱄈󸺞񒛷􌃡𱋝󨾏𿔒𢴡𲺁𣁢𐒈򴆀󳃖􂃀򑈆󨂞􏂚𢂡񠳾񄄡򰷌𺀾󟗹𢃮􎨂𚦼񲄈􊃠󿘐𩃉󞄯󯴳򢀁󬵂򓼅󻽿𳛬󖿾񁋙󶿏𗋟􋃐򌻲𒄢𢟺񜱭𯳚󴻰񭰜񽜃񟛎󛿀𒌑𿓿𰐩𶸓𢍇􁪇򣔢󢫁󀰢󯹠񔁻🏱󪻩򮁁򟐡񩆰󺓐𢂲򊈀𝋢󎦼𖽯񽀘𖇡񐜁𗀠򀆩𛾟񞴓𓀑򮬊𸯀򁃺𐉏򞠁𛁰򓟹󥎒󁷆􀋖񱇲𞖲󋯃󼾁񍷬𘺏󝇹􉻌󟐡􃁂󾍙󠟏𼁤𑁭󐪪򣇯򟋾𴁑𿙍􏶒򢎨󺕲񳛸񾑂󡧢򬅏󲷝􄅴󶄈񁕊𮗂𓓁񂕔𴆓󼼉𑍳𑄌􃁏󱣥𢄑񾈞􍂑򭳣􎻯􌻹𕀾􁫪􋁑򱒯󪽼󠇳򺽑񰨋󬶾򯬕𷼞񏠐􇋯􁐉񉃯򰃚𚁮񏰌􋴯󾄘󦁯𭌙󾂡􁜠򖼐񛷯𓀁𰈀");
static const Tensor<48,24> layer1(U"򥄔𓷌򛣓󫖟񐏧󍬜󍹔𿨼򋰲򻵸󢔋󩱭񀯒𵂯񍤥򠖾􏷿񃰄򅆫󰊢񔯬󈽪񎟏𯒽񸥒񋴉񩾛󖿔򗏩󘅖󍚏򈈼𻱯񳲮񗧣󻠆򴏞񒻍񍱐󙤺𼜫𓩎񱠓󂣋򬎬񰼟񋿋󉸺􃄂򣮚򺩣򼇏򵎡󶎎񋻪񛤺񎅹򓮰𺭳󊑴􆎯󌷚񊏖𩤻򨀅񳯕𘒳󆖰񫎲򩹳񋹒𙠺󽖩𳬩񾉓󏰘񺎱𩴑򠀥󐬇􁇡񠛿󟅰􁼔󭈕􎤬𘯢𠋊񞓎𒪆𬰑򝫂𤃳򡬈𞃡𼴗𬋡򜷌򠅣𹯛𺠑򡟃󿭄𳥃󅄱𞶟򕇣􎵃󼇃󝟹󉁥󰨙􏔂𑟰𐌰񡡙𣑍󴧼󕋐򜇸𦀀󂨶󴽍򺀉𮃭󸤯󖸾󂪦󮍃񀮁򑄡񓃪񙺊񮇻𤐊𘄚񸸰󜷤񃺱𾰐𸖣񨇣󄚸𡙤󈐱𼟱񭷲𚣞򖾏󢐕󺂕񱴫񤅟򅄘󚏸𮂱𷱁󝚧󁆍󑧜󦝃󴿞񥃢񽇊􂥳񠷙񃦌𺳅񐖟򾷢𥅲󊊺󔉰񅰖􈷂򲕩򦄐󠈍󰰱񱫫􄽘􎼦􇩚󡊧񄿐򂄝𳓿𞯓󑓝󊲭󷕳򶩄򠓕𴪮򾟺򾃧􊯠󝶲򏧯𽴒񭞧􃛞򳸾񃄝󖳾񿰭𵺟񣳫󯊝򐒿􏲪񁆋􂾮󔯿󛿰􃘒􈴓𿠂󱈿񀻻𗄲󓽀𐨴񡥇󉨈𮔼𧼛񼉛񾓫񮲮󝽛󴘘𥣁񋊷󾼾󯹔󏀜񒠔𰂂𞈓񟋁򚗷󉽚񠯮󉶎𲞸𯰢󃤃򑆢񂇡󧌳񁛍􉨞񏐄𪻠𹃯📣򐢘𔽐󫊈𽺿򍜊𣧏񓧍𢰫򀳟𳿋򯉡񨬤􍠊񈼆񑬹􌄂󯄖𻉑񑔂󹽫􎜠󬼨𢶡𭥾󋸴󬥐񮤰򭈞𳤣􇪡򁯫󍻱񬩢󎺨󽏱񑷞񬌒񐼱🸑𨳂𡞡󌅋𒳈􊮮򐃶𾀱򏄱񂂭󠗜𲌏񳭍𶔑񳬄򩓟򋘌􎃃󁐰𩇯􅓰𠽴񻳸󟍕񿍔󚺾򰫩𥽐򏏧󱄉򟇬𼧤񥚺𖵍򲀋􃾈򂄼򽀛񧜔𬪥􁜶󸀀򕌋󥶐󹛮󷇑񚷶􏊑󲘖𽻮񊦴񏉹𒪫󨁌򒋢󣈿򠌤󫿯򮊓􌻾𵘽񅆼󱟾򑪧􋋧󲢝񝗗􂊴򅨋𙵰󛐓񢶠🻉󕼍󛔟𳹮󌤳񇋳󃓶󹿱񗐭𚠲󑳹񲄩𕻱󌭽򧩣񗒲򹛌􅴟񤿬򢽺󽰛𲇋󓮿𨉲🸂򴆍󏸤𙇜󐕷􁩉񐿠𵀓򢨗񃂲򯢴𶂮𨫠󹥁򲘆󌼲󳅅󾴟򭵿󻂡󌗂󔠘󑶤𯓟򐼘򑆳񒢣񬾢𒯈󲠕󙿾𼀁򒆄󜓐󭇵𡰠󐨐𡃲󲋰􊆱񒃧𰅟􍨟򑋚󒳫𵼐򐈺𦅏񠗷򹻞򡘐򯊋򭣾􌌂򌷰󫆜򢤝𜾢𯛚񔋠􇏖􄻁𸯭􁓏񯳳𣁲󾻡󸴍󤸈􌾙󟑦򯱂񯆖񏤚󼀷󣅼񀍗򏗛򓷻󰾾𳜻𦹁򟓺󢶝񀄔􄍼󂧯񅔲򰼧󮪎󋰃􈀝򄏓𤿞󄩌🁂𠬄񤺁􎾾󱄽񷾽󺪅񠄎𞼳򝈯􋒊󉠳𶍧񉯐𴲌󲀢󉎯񻰹𐍌􂆺𤇐􁽃񍄻񟴞󘿡򌘚󅷀󏼐񢠞󟘹𧈲񲼌􆣎𿟩𺩭𾳞𰁁򐰩𵈕񡨍󖓞񒤌򏦮󮄎𩴈򡠕򊺯񪨫𘅐򝣻󑻿򾤀");
static const Tensor<24,8> layer2(U"򩙺𣵙񶍋󲜟􂯞񒠘󋊏򕬼򜄪𫵏󏓻󳶓󅯞񏊌񋠡񓔼𣽳𳳂񺉳󔮨𱏌񭸟񌜚􂀼𦚐𳰌𒂰𠿫􉹯󠐁𓺰􀟦􏻏𞗯󽸯򀔀􌂰񟬎𤅀񠟮𒼰􂓢󼾎󏴏􉀯򐃱𕼿񟐎􈽰񀛱􇃮򝤂𒁟񏼋𙱮򭢭󶷜񻈇𘿰񠋧􍁇􇽿򒟷􇿀𵈒񃜎𝄧􁗯󼃏񞏦𮿀🿭􏂿񰄂𮈘𡼱𵼒􁼣򮈲񢶬𕻞񟏝􂺐򞗭󹼾􎧡𫲾𮤍󧸎񐀙􀂯򐛵𡄰򿃱󼻾🧍𢀠񾧻􄂌񒼥𮯲𑠗𧀀");
inline void infer(const float*x,float*y){
alignas(32) float q0[48];
layer0.run<false>(x,q0);
alignas(32) float q1[24];
layer1.run<true>(q0,q1);
layer2.run<true>(q1,y);
}
}
namespace attackPolicy {
struct Candidate {Route r;double score;int id;float info[40];};
struct Menu {
    int n=0;
    Candidate v[8];
    static bool pass(const Route&r){
        return r.intent==Intent::Pass&&r.kicks()&&r.ball.t>=1&&r.ball.t<=30&&r.ball.who>=0&&r.ball.who<2;
    }
    static bool same(const Route&a,const Route&b){
        return a.ball.k.x==b.ball.k.x&&a.ball.k.y==b.ball.k.y;
    }
    void add(const Route&r,double score,int id,const float *info){
        if(!pass(r)||n>=8)return;
        for(int k=0;k<n;k++)if(same(v[k].r,r))return;
        auto &j=v[n++];j.r=r;j.score=score;j.id=id;
        std::copy_n(info,40,j.info);
    }

};
static Menu direct;
inline void capture(const Frame&s,const Route*r,int n,int win,const double*score,const double*toll,const float cards[][80]){
    auto&d=direct;
    d.n=0;
    if(!Menu::pass(r[win])||r[win].ball.t>=s.left)return;
    d.add(r[win],score[win],win,cards[win]);
    int order[32];for(int i=0;i<n;i++)order[i]=i;
    std::stable_sort(order,order+n,[&](int i,int j){return score[i]>score[j];});
    for(int k=0;k<n&&d.n<8;k++){
        int i=order[k];auto&a=r[i];
        if(i==win||toll[i]>toll[win]+8.||a.ball.full<0.||a.slack<0.||a.ball.t>=s.left)continue;
        d.add(a,score[i],i,cards[i]);
    }
}
}
namespace finishGuard{inline void secure(const Frame&,const Path&,Route&);}
namespace attackPolicy {
static bool active;
static bool enable(const Frame&s){
    return s.scoreDiff<=0&&s.scoreDiff>=-1&&((s.left>=10&&s.left<=48)||s.left>440);
}
static const Tensor<112,80> passLayer0(U"񸀲𫺪򕥻󱮶򨯜󢠜󍭼𭒽𼉽񻮠񷣳󮣆𭯐񣒌񌸁򥮾񴥕󳸔򐾫󟚁𦯥󷪠󍙲򝚼񍍩򛶑񹲣󪮈𵯢򉎀񍙯񵲾𑣙𫸼򔏛󾼿🯣򈏈󍰨񲢽􎠿򛵥򣒣󡳈󎯝󝽝󎹏𿞻򤎹𛶡򺚻󸌧񯯢𭅦񌹷񒖾񊿊񛺀𛡛󑷀񂏞󢤮󎀷󋎽򕭥򃴌􇲛󮴑𝯣򍘨󎠒󹚾𛸡󫷟򫠛󅤪񸯂񯋕󍷤󒶽񩚊񛶧𭯋󖟒𣯧󴨇󎾜􀄾񇔶򻺊󵿫󴺂򣯕󍬬󎏦򁂽𼣁򃳇񝌛󩽛􇯞󠌊󍆹񐲽􅁁󃸭󛈃󡂛󚯝󃩳󍦳򻶼󦁽󛵳󚉛󮒙󅯤񶥾󎯓􍮽񻜻𛹛򻽫󘐣𛯫򺞸󎕶񺚽񰊢򓮝𽌓󄅷񖎽񮀪񋲿񆘻󞬵𣯦𐁣󁗷𤎽򱱖񋀸񅸻񨲝񳯏򸇃󉛒񟎲𥄯񋒝𠴻𧴇񣮚򂯣󁐒񰎼񪨛񋩟񔜻񬅃􃯜􇅓󌤬􎎤񌱹񋭧񥸻󁹐񣯬󚌣󊲗񺎵򾜧񋚑񖨻򲜔񳬇򅇳󆡧񵎸󢵶񋾣𸠻󥨣񃯶󽛣󅀏񱎷񸑅񋌧򰔻󠴆𣬂𛆃󍰳𙎲𛽲񋴆򹰻󁆶񳮚񂃓󍧓𥎴򜵥񋵡򶰻󭄣󓯨𣝃󈘾𾎾𪠥񋸙𡰻󉍤񳬳񦠃󋁭񃎿􊈫񋺹򒰻񈔴𓭞򢐃󈱹񉎼򽈘񋽵񨬻􃝢􃮴񴍃󊚬𠎸񁴫񋎥𷀻𓮓󃬔񜞣󈼫񉎱򑬰񋁐񣬻񌫃򳬳򳎃󏦘񩎻򮅗񋁟񴘻􄸑󒌃𣏐󯛫􎇠􃆽􎿱򏘌𡱪񀯴𝁐򭗴󾽽󜻼𓺐񡄜􃺝󜯺𕺠񱌈𜌑𽵈𦻡򍛫󴊿񁬗𰿟򂗦󭅎󠌳󹉝󑛵󴾐򌟽𛾠􎘚𠳮󮄙𐁮󮔘󴅴󰠐󻃑򓨂􉸒󒓤𖅂񠏝󷇢􂰉􂿰򾓦􈱾񲳺󦄑𯀘􇂱񮋶􉂤󰐁𝼠𒏺𗹂񟻬󰾡񀼤񁳐򮓭𭷿񒃙􆄐򐨮𕀍🣽􋷯󐈙􃼑𝣐𖻮򀧊𘸑𾳷󣆽򏄉􋺒󓨐􇽯􂇱󯷯񡴄󻂑𒆯𕭰񀣣𓶐𡫣󻴁񏈂𔈗𝘶󫆃󤵊𖳮󌌙𹉽󍤩𶾯𒯮󳄁򮜰𸼑𠘾𪋀󎸅𖇄񟟰󭾜𝛶𗇴󱟤𯾑󽼄󱸞𴌃𑃿򾼓𒆿🟹󚉰񮯣𚉞񗼎򏈒򠡗𗠐󽠨𥃅񨆿𱙮𽸾𴜑􇿩󭘑󞨦𡀞񊣱󓵚򀗘󻀾󄣲𦁠󁓮󺄱򯱟򏂮󡃙󎶞򭈚򤂫񲗣𺁱򽬓𣴮􎠞𯊑󾤝𘂬󎠓􈈏󟫱􄸾򎼜󶲰򱟶𞃱𢔥񍴁񠼊󲊟𯀕󺼐󱠊􎈌򃨡𯅰󒯗𣆢󁯺󸂟𴇎𤿀񏫞𧽞􀿦󽾂򐔀𖮰򟯱󸃁򟣊𞀽𳧩􇺂򯗭𘎂񐗷񁀡󮷘󮊎󒀐􇶂򐃳󺿎񐧙󴄮򟴜𢽒𽀟󞁐󬌞𱻱򯈖𳺱󱔥󤏾򜓿𕾝𿏺𑈂񾠆𑁀򲧷𜉃񿌇𝽾񳀒񏇀񀧝􇀁񁻣􁄜򢈣𛉣񎏬󣶱񂓝󻃲򖟨󺶎򠠆􃀒򿟸􉅟򋷺􅿐󮋦󹻰󎠝𪌻񿴑􀠝򱓰􄿟󱬰𬆡񯼙􆂏񁤩𗽓񁇿󵅑򏇦􅇐񒸍􁈟񌬗􏼽򡛛󳉮񜔯𿻰򯯟󽻴񡤌󻽱🻜񎹭󱠌󖷡񭜐􇴖򻌊󸉢򓟥󒱭񰏾𦹼𪘸𻀐󳣚󢉃񠛢񅼑󾨽𝸢𮐮󵈓󐃏𵽡򯢼􆆣󁴄񭇻𬋖󩿱􄓻󵄠񎓷񄄭񟔔𥼏􍀕𐷓󎔚󪼰򔘺𩸮𮧓𩀩򏭂􌷯򥓎𡂏𭔲󾷿򮐛󿀃󟇸󽇀񏃑􌳜􌄖󫄱𐬙󯂏󾼓󒾍󂈎󜅜񏛴𗅡𞧘𩕀򀜄󥻯񮓄􏒀𹘢𑽃𰮴󱋐򯤃񗽄󼯶󱍎񽈭򄀲񿏙𠭖󱣵𠑗񠇮𔊭񢋐񓆁󮇋󭃟򇓒𘿽򁈄𜃲𮊁󏫮򁈋񀋑󀬉𧃁𮦧𒶞񑏟񃂯𯨥􏅭󑼍󥁟𤟴𲗯񏈂𱆁󍝐󻋿󿟫𷑐򐘫𹿐󱭁􃸱񃌛𯌄􀳴󘼋񬤚󚆯񏘟񚲟󰫇󕱯󎸢𨲷􊬙󳖑󓴍򖴜󠰂󹀠񚔷񊴐𲛭󴂳񀪬􀿢󎘞𧸜򌵤𒅂󱳕𹆳𮶖𑊄򑐧򎁸𨇡𗶒񥇻𽄝󻼚񊀬򞣹򑠞򶘱􋮕򽒣𐸠񀈉􁐟򔂱𰔕򎩆񃌴񌁽󶺨𮐆񈓓􎔙𲰨𪀘󐌇𖍿򏕴򀻄򏿞򼁒򏙍򳢵𮁲򳰻񈋯󟙲𛮗􏋷󡳎🬆𚫬󏁄𒁏󟈓󧺟󂓠󾁤񏗽𛋂񱷱􌾐󔓏󶍑􏨜𙵀􀐩󯯬򿟻󮺳񃯚󬿡񃔜𙿞򼸂𴅔񯷾񌵁񯈈𘆞𰸊𩺲􀷥𐆒􀔢􎊱򿣧􂺂񾌤𝲥򯧧𞉏񃡂񄮁􄓜󋃠󒃥𚇭󌨆􆰓񟘗􁵱􎥋󞆾𣷰􃆠񺟩𒅱󌨑󻴴𶭑𤂭󴜆󴲽񝃨󶺰򂼼󽵒񾜦󺀀񏻞􇻒󰠂𭻯󍀤󫵁񑏢𴄟򑦭􍅃󃀜󮧽񀄋󨵯𝏉􅃐򭿥🶏򟓴񌀡񂏲񈿎񐗮󝂁񭠊󼀀񡃽􎿐񰛰􁆐񯴀􁻏񞠋􃅾𐷵󬊯󒜆𰽂񀛸𰺮񁢳􇱱󀓱􅴿󐟷􊽿񏟴󨼠񂘉𫀢񏯦𠅠󑌡𫁮󡳳𛃀󁔁𭊬󐋙򆷰򏿓􊺢𮰫󬆀𒍕񣭁󐷌𢂢󒴓󘊂𓀀󽭰񋅂󼑣񰬆󼽿𛯣񏼂򅬂󋽂򟫶񀁤񍨈󞤌𰓾󪄱򜏾𥎼򻼐񳴭񒇥񟓺󡖁􎹎򃯪𜂫𰤞𾲍󰛦񐠟񏌁𫸻󰼊􍆲󨄂􂹰󯠯񱰡񱌴􈂃󁈺󢄥𞫉񍁲󢏢􎡉񭠉󺏚򟷸𹃞𳬗𫼠򍌊󾺌󑰩􃴠񫗱𘃂𦋧𠀒񠻧񉄮򠷞񝶟񁌍𞿎𰨼𨁎󿠟󾹞𮜝󜼾󑀱􈀠񎟷𣃐񓃜􌾂򿣼󨼏𐜶􎄯󡟸􁻡񂀙𹺒򎔁𕙞񞯟􇼮򞈐𔃂󑀄𾉱򎨇𞃁􀀅𔃯𿇞􍻀󯿹􊽯󐄊􄼱𢘞󟄀刔􆄐򟗺󹂰󑋰􇾎󂌊􏋰򯏭𙽬󠌍𿃞𑟳𢴟򭳨􋁡􀘥󶽀𰰕𲷞񵐙񔷍򿷽󩂌񞝉𝽮󁔊𩉭刋􄽀򢨊𫈲󳳤𼄯󀿹󤊋񢔠󮀓𽿮𦀰񾃶􇻮񽀒𩼁𮧣𖺟􎐐􄃞􎳰􊃂𐌃􎊏𣌏𧊿󑔑񂿽򠳡󳱡𓔞𠉍򏄔󾼐󓷱񃃡񃓻𪼱𽧟󡐏󱄫𫿀􍸁􏄠򭫺𕷀󣓮󢔞񿠑􉎎򏣨𰾎󌃰𤼪򱜛񽰯󂻱񁬐򂻿񑿞򿌣󚸤𠤡𰊒񯯔􍃾𠠖񏹌󟞝𜿐𼯤𤅡񞬀􁄾𾉀󳟿񞨆𢃒󾃼𝻁𾹞𛆯񮫪𺻎򠀒󾿦򢏡󜽁𢃷𦅟񑈐񅻌󲈤󻍔𐇡𚶿򝔝󟂔􌧷󰄠􃃗𒁠􂸋򪅣򑤺񎽎򱛕󽁒𝊹𼎜􂀗𘲯󮟎𓼢󑜈𑅡򞣃󫷱񯣮񒍠󟇺󮷰𠈉𝆮򿛝󷾐𾰉𰃬󮃧󱾏𒋦􁽟񽌆𔴟򞛨񎇾𰋭𪈏󐇻𑈠򁘵􏶼󮲺𗉏🟠󻁑󮔠𗿎񞚰󧁡񿯺𜺒𞴀󉆁󐯱𥅴򒯵󰾲󀔕􊻮򞋮􎅀񠇫󻼍𞯿󞇎󴣶𣾂󟧉􁄱𮿣󀻐򒋠󶌰񳓿񅈞𱿾𐊿񱻦􋂏𩇟𔅭􀣪𝅀񠨃𻁀񀟜􎂿񡒵𓁞񑫽𑃑󿈭𴇮񁋯𬵴񰣰􏄱񁧸󥆰󠏛􊂝򐬼􉃟􁀲𘯡󒠈🔮𐧻𔃁󁣮􄸠񴏳󼹯􏓫󸇏􁠵񠹡򎓤󺶽🷠𸲐𞳴􉉮񻇴󿻡򡗙󢄐🵜𬁄򡣺󙄵𯓶𙾞򰌅𬼐񁛫􁼡񓀗𦹍񞘃𜄽󟨌􋽼񏘱𮂍🸚󫱼񀔝􇆯𮼙󥵬󿀤􏺾􀧸𘁟󰀃􎻾򞸈󸲁񱘟🿏󟸆󬎮󠌏󴻠𱌌𗽏򭏦𝋿起󾌰󑀜󼱑􏤅󾀠񫣛𳁀🏰𠓮򿇮󤀡򒏤󦳣󄣧􄼾🐞𒉽񾜇󣹮􏯙󺴠𐧊𒺽󎏩󼿏􀣂𐇢𞐹󿻣񮬩𲽀򎈏𰎁򟨮𔾯󰮪𒀯󝋱𭾠󯻳𯾏𰟪𑂿󏇯𞶟󭔄󼼀򟧥􏾀򒀙𖿯􌠡𔀍􀇅󺆐𑼃𻺮񞨊𰅭򯨣􅇰󑀔􇹔󳿪𝅬𞿎􁻎򠛭􃽳󒣠񔁧􏟬𬽫󛼐󲵒𿋑󘈡湮󿿐򯟠𥽍𢏴󜆂񏯑򪉠𾷖󵴏󊜦􇵤𡷴𴻞󾐈􃻀񤗑󲅡񡄒􆹁𝬦􆃏𰟢𺺝󑀴𒶔󠬑񋁄񱞾󤕒񰘇󢄊􀬜𚲳􀗮󧅑򰇤󲬍󽔑󦿎񋵷𬅠󻠑𚼑󢌢󴹑󰂪󫚀𿃦󫆟򁜎􊀰񑯼𘍜򢌟𚂡򓌳󿺒񎿬󧁜󁨣𹴟񏤃𙬀򯱰󶵒𞬍𠏒𽔅𴒏󁌜󪌓񓔟􎂽󱧻𐁭󎤬𫆘𠧧󕏐􌠤񓃯󠓪𤹡𞨩􇃯򮻴𘂑򁈡󱃴𯬮򑉐󿤣󹸰򡯺𛀟󂝦𒇁󏬑󪊌񰬅𣄏񚄗󡓭􏈖𝋐𠀕󍿿򞯠􁆿󎰕󭺐򐃯󯲽𝿣󫭣󓀌𘈟󒍤󝂀𙋨􁔌󎧥󬹠󨬿򝱳򏿔𫋂򣚛􁒇󢼑󲡟󿻺𑃑򝶼𑅝􍠂􃸯󯐮񂳳񐄑񒴑򒖭󏌏􏈃𪪟󿣮򨂱񒠐􅹀񁠲󵀐򑣑󓘙񮴅󦊰𲬥󵂕𝀧􂻠򲛗󲶏򠌋󻀒󍪩𻉋򯄇𶾮򐸆򵷼𤟥𫃠򡤍󬋲򓚾󦤓񏯳󾳣󼀮􍢏󁯜􉀰򟬅𕾰𿑂𘳾󟷞􇖰򂼙󳦁󟐁󓌾򏯍𤴞󎳳󼓫񝫤󮼡񰩌􊷃񲗺𫅠󔫙􃯚󁿙򥓍󏼼𫊟𺏘󼴣򻔚󾸣򑗯𷌎󰥀𔽮򍠒󿠝򡲁󒳠𓘋𩴐򎳧󼅢𒫞󪟁𝿨󞟿򌚽𲷿󥃀𤬱򴰰􇥾򝳯󋶵𲛤񈴪𐿝񉊣𭨖􃊠󢬥􃷮񞧽𭔾򂫔󽼠񫔁󫉬񠄟󦻢񁘇󶁏󞻲𚊂􁷈𣱲𠌋𛉐󂓙𨊢򲗑􀿞񾿿𜆟򭌗𞿛󠀏𯅰򿘆􉹠򏏭󴼰򡔕󥂟󐌔𐳓𠛩𑿁򡼅𪄍񟰘𞳰𯏸𚻞񏠃󭂢񀤝𦃍󰣷𔸠򡠃󵾍󾔎񖺡񁳖𘁎󀨎󾷐򟧲􊃀𿘂🺮򐬎𩹉򷿊󧲕򢣸􂇔󀥃󕻞𯬮񏅍򂧡򟸍󯋡𣿁񱞻𗊮񲋪𞑆󟣴𒺎󌸚𯴿𱖁󭁫񽀫󘊽𳀋񀄗𳈕񀸯񜛩𺺥𝼢򆌴􌣭񒆟󭤅𢥍󚾾𛂣𾴤󾤄񿏠񞗁󢐈𘨯󯋾􇵼𼬅𗠑󀠪񫗍􏠥󷋱𷹽𛅶󇲁𻋡󈺁𗓼񎙣󗓿򾠑󬈯🟜𜹐𾐀􍇏𿇯𙷯񑻷𚀏񠌂󷿮􀜃𚀰񡣶󿂐򾰑󵄿򡏧􉃾𞼐𔿱񞰇􏅮񀷬􊂯𑄎𤾡󞘄𩀭󏴍􌂞񁠇𧄑🀂񃸻𕯜𙽂󭋣󬆠󟕁󩀞󢻭󵆃🧟𠳻򏈎𙃯𡓿𚵼񣛀𴷳񞓤󨭿񟤓𔵽󑇜񤺑񎏈󴿭􁻛󫲐񌋿𥀐􋗞󛵁񟜳𚃟񃟢𙳒񯋍𕑠򿔾𮿬򣼏𥄋󰿭󚮿􍤂􎟿񲫢􌲮𢤖􀓲򀏭􍆾󭬔􊴼𯃜𭷯򼰤󥂬𰀄􎰔𲳴𑽓񀴓𛾳􏷯󉌞􍏹𳭐𞏴􋩎򮓶󏼃𒳯󣹩󐿭񋺿󲿯򑔠򁇅򏋰򢘀񘫥󑠈󆆀󡫑𴹢򷶙􆳁𬤔𩳻𾿳𪧠򡊸񜭯򘆳󴊟󻳛󨊏򿏳𳇀𐫾􈸀򝀗𐽡򒠚𙽟򏨩𮁾򑛚󛃏񡧽􀈍񏘜󺃰󢰄𔁠򁇬􉽝󱟆􊿀󾬇𝈡򭜛𰂠񜇹􆿭򐨊󺁁󎓺𚂡󠉿􌖋󣗎󼵸򞡢󴆱򠣠󻦣񠴉򇯞򁃮񝐳󓌜񯐏􈴗𷇰󝨔𤞁򑗈𘻴򱳫񴹰𵞩񚈎񼷹񅷒򈇴򅄭򹱓󎛊񻱫񂉤񤓺𩸒򂃸𦳿򎐆󨁍򍨠󣺮򰗐򘐿􋛽𭑁񽸁󝻐𐜕󯼁񱈅𑃒񰻸𠊁򗀆󋉯񓑑􃾺𴓯󽺐󎨚𠅕𳟫𽤒󚰥񿈙򕾝􀝏𱟣𔹸𭣖𺿲񜫃𚺭򒟤񰢿󚻛𸉡񒟨𸅁󑠧񞔴򎧽𞌂󃇫􌄀󟓱񽟾󐀂𱸑􎜑񜌂񡍿񰹻󿄔򹏡񑡿𜃬񫘃􍮺򯓌𕅠򼃭􁿇􍼸🷽󮐐𥾞񀈙􊂎𾜕􌅽󭜢󯳠􀫠𾐟򀌎𤂌񯛱𩆯򾳱􀍲󀔒𐏍𱬟󨻐𐨨𩺰򲸂󿇾񊘁󸓑󾀚𜳰𵨩𠆀􂣑𜆐򿼚򊹍𱃉𑈣𐄃􆟿򯗬񂴭񾐥󲻽񍒧𴿀񻸒𮊀𼷓񆗁􎫼񄬋򾧫󡆁𠛵􄃾򁰇񐕍򪈊𔲃򎀑𩲿􌷏𰂀񑿶󥄽􂷧󢃟򍀘􂽳󁘞񳊏𯐰󾷐𻴙󣔲𝏱󴽾򬳝𝃎򁴒𣈢𣟹􄎐񯤱𛁑󡏗񮆁󰧚􋃎񭼒𬉮񟻘𖸿󞇈𜿱󒳰𛈟󑻭𘴟񟏾􃆿񰓭𸄰󀔫𚆚󾼵􈿿񢄝𜸏󟿼𴁮񎼕􆾠󀤚󘻿󏯪𤶮󠏤𑺟򯧬񘀾𾗜򾟿󾓦󾉫򭾹𜂆򶰪񺇮􀮼󖏈𯻮񿐰򎣼󴀼󯁏􌾽񭔫𳇟󎷧𣀰󋜟𢶲󥯥𣟵󍰨񘒼𲇿󙃋󕴢󁊞󷿬񷶿󜻇󟣖𠛻􆉰񟃥𮁂񔁑𚩻𝊖󰂖𯉿𥹴򤤄󫈓󢀖󭆬󐃰􃹝򙄅􃟽񼄴񲽴񧽎󭶰𵛲󅽵񃇈󮂂񊏲𰰀򂙊񊐁󬧵󽄽򠛾󵿿󏜼𷺅񬴐񧆴󀤁𽉑𢷾𐈡󏘥󿂎󠧑󷔲􄁋𩉌򮐄󪷱򌓽񊋂񄻰􏸃񢿱􊴀񽼈𘆦񵈣󜼑𴀆񆷪󽿤񃄡󝬈𖬐󿋠𘀏򣈄󰀂𠐍𦰱񮈂򫔒򰨀񌐰񮝐󲍉񨄑󱿞񿿪𚺎񮓅󲄍󁄨𗷐𿇣󼾏񾸪𻾐󑛏񮸑򒯗󞙒񬜆񊵎𯂭􆀍󽕏𦄎򽯜򬧾񑔼񽁠󂯩򼅏󡤍񍲱򮐰󭰐󳇰󸫰𗼦񚿣󒁚􎈿񾗏𞪾򢧴󤇐񣐛𙸡򋬄񂨠򐛮󿁐񬧮𻷐񃢉󻧄񃰥񐃭򮠙􈋬󡗡𨶟󤜌󺐵򠛚􎄢🳙󶉤򀘍󆶼󽏇􀯥񲸠񍂱􍿿󩸑𜓲󙠞񰫳􄸵󇘕񧃑񾻈󹀎񝫷𚄭􏟷􏾐󏸲𦽀񽸝𜅽񏷻𑇟𐔄􈃠񽴄󂋝򰗰𘌡𐟵𬼱𭨁􁷬󿸑󼃀򠸍𕿀𬤃𚂾󯜚􅃠󁈉𕵰𿣆󴓾𑉥􌋋򰫋󿈅񏪘𚾊񵏛𫎎𯱀򘼠􏣛􅃱򾋥𿄝򒜣񈡂󾈾󤊺󚻷󝮬򵃪𬃏򁰗󼭰󉷎󗸵󾧫񎇹󱐩󢆎򛋎񂹔𹏞𒈴򠼐𗁿󃄿𯺞𘯲􍊯򂊬󨴛𴀑񝍑󝨈􎸘𢟔򑀒𯘇񞄫𝂿󶽾򆷞𣱼󇫼􍭿𧶶򹒂󰀤񁟱𿃷𕧣򟴖􃼣򞰘󾾯񠯧󸆱󠘞𱾐񮸤򈇁󝿭𞈮򵃯󻻳𯌤𬼟󲅍󪿠򑍿𸉛𼷰𠴲񰤷񔖥򳴯𖂡󂀏󿈀򟓏𚀲𻫪𩀿󣰃𖆭񭤦𹶯󏠒𑾭󟧯󸅒񌀱𚦿򿜍􍾎󐠋󷉭𽿜󮁞󿼢󒸢񂈊𮽄򍄓󫾻󹇙񍲴󝠊󋐅󓌏󮓁񁧰􀀽򈸕􏱱𝓭󪂎񦡋𶆮񼠗􈁎󝿫󵽐򽫒𬬝󏜒񴉟𽼚󽴁󁨣𐈥񿈑🢐򂷿򑊰󓟙񌹈𨐗𬂐𙘝𛽰󼴵񥈠򮇫􂷢𿐋𑺍󏋧󻱡񽠂𓀦򾐩󱆰󒻱𐷝񡷲𮄌𬔸𴳰񣇝󱁁󟜝񓺠񟀣𴇰􋴔󽏔񐈇􆄾򫷱𹃣󮧪𴊫󰬃󽻝񦗭󗆾󮘘𦇟󁜉􅐟򋳵󹀮󵔚񒎠򍐊𐮱𱨥􏀲񺋰񐌎򀧳􃛰򓞽𤙎򀟸󾹠򿴍󰫹񟈁󣽡󀴃󿂽󐗍󕴏󍸊𣹿󑳬󷷠򑠄󴾰򰟰􎁭󽧆󔱤񒘝𗽰󂹈󥁰󌃣󵙯󿨂󮾡񊩍򵱓𱟛𚋳𤞎𢍕𣋹󜡽󱫼󫽡񭋍􊿪񾠇𘷐񼀄𲹒􍠈𩺢񱆱󦈱𬴱󷹱𒰈򏇐󬈅𛵎𬴀𑼽򝤸𭧭󂣧𙽰𯆾𡀝񐷾􁼟񿰱𠉠󾐍𫕟򀼜󻆱󭀚󧾒񏢿񜇠񎔜󔆺񠟮􅵯𛴫𓛏񂷒󂯀񟃵󦵃򲌣􄂑򰋫򑃝򑌌𚃄𠛮𐹯򛄪󐮡𱪁𒁀򣇍𬽃𯴪󾠟𞏰󣷄𻿻򸅾򮸊񄳎𙻓񎿃󞗜񑼠񎐆􉅐𫜸𕼾񁋭񔄂񠳜􉇰󱻜򶂌𑄡񊮍𐄂񛷣򡔑󟽀󡇌𮵁񍌥𝶀𑈝󾶠񀨃񟉔󎝊󘺠􂠁񜂀𽏭􋶫򮟸🾒񸬖􊊝򮠶𔿏󑨙󶽡枅񊻄񽴶𓺲𠷘󾄱񰳿򈇔񮜢𻈂򀔉􄄡򐠀𯀲򟟵𨈥򿷚𠎡񡟟񆽯򠳙𙇞񔧾𻎋󢣪􄁍󨤍򑾊􂌝𘾍򯗢󵴿􎨤𗹡򬤠𔄍󽈛􃋵򿟰𝀱𳬂𧅯􃓰𯆡񑬉𖆿󣈅𒹰􍤒󜻭󱷵󨆯󯋱󻷓򞠍𠼔􍘖𚷁񂋶񃸑򎸘󩶐򿠦󦵮񟯯𘆎􃍐󧿾𒐛𧸦󬟴􇀠񖛒񴏞򌓤􌿯󃸊󮀏򏤠𙁽񿨐𙮰񐟟򴑗􎰐󎬯🐭𙿿򙃬򏰑𿗯󯃞󀧧𣌞𞫰𡋭󰧻􂎰𮷒󦿽󏘢𘵯󟨘𶽿񓼪𓾍󿸃𖍯𿧣𡸽񀼄􁶞򑌓𚀬󃸆𴴣󝻰󸴲𡠄󬆿󞯬􁁜򒘽𖼏񟰫𭄮􏌚󲻱򎷟𔽀𡏿􃽿􀰔𲏢𳛠𕍼𑋴󊳰󲟷󾄍򂯲󪆟񐿫󾼍𱏱􋽿򈇇𠯾񀼑󶾏𣬡𿵰򀤕􅻟񜗴󷯼󭿍􅃾󒬉𫉮򟃶􏄡򾇷􀿍􊜀񅵜󏗶𖃯󡟯𥊟󞠄𤈡󀀜󢄿􁈨񀼡񠣬􁶭򞗿𩃝󜟠𡾱򐠒񐾰󢿭􋁝𜀒􈼯򯠜𛽞𒋦𡺻򁠌􌎁𡴇𪽁񭈃􉸱𯄟𭌾󀏴𘈯񰏼􆻭𐋖􆇰񞣩󾹏񀔉󸁌􍃝󀺰򰗻􍽎󞳪􍼒󿃼𒂀𮓛􈄢󑷪񎅰񮄆󟀝򎴖􀇰𮀕󯾞򝣠𚾐򿐂󄊞𯓴𝂀󮄂󏂰󁧖𖵠󀌓􃲠򐃑𦾫򼿃󁁿𞓵𡿿򤋞𼽀񀿼񖾮󼐔󲸀𶤏𓃃󏐖󶾏򠰶􃶾󯋰𜶍󃗿𔀇󠳘󼳰򟣼񌏲񯯨𞀭𠰑􄖤񏇶𼵬񞈎󌼱񿿝󦆱𢧌𫹠򯳴󆆤󿬠𭼀𱓶󾊿􎗂􀃁󀋯󠘽󠨖􎄎󑧬𪃏򰇂𗈜󠼘񄶀񂫹񊵰󠬕󶽠񍀐󩆁򠌡𝉯񀫈𧃟󏘅񍹽񑎧𔺝򾃐􇂱񰨇􃿜񟘪󰑏󾸁󿎐񡏰󻲀򫔰􎓏󃘫𝀀񠄩󥇒󠼈𛋽򽬐󰆯򐔌񊰲񠿽󹻎𑣿􅅺󬏚𒁟񒆊􈃐򐠥􃨪󰼧𢋲􀠝󶂁񿣭𲭑󟠐󬋝񐈈󫬀𳀝𖯰𞄏𝄯񁴊󺒢񐫴򦅾􎣢𧶿󟄁􀾡򐾏󼂏󱸎󼃞󝏧󗸮񡀇󼌠񁼫𖁒񏧼🲵􁷻𖻯򠧐𩇓񐄂𿺯񄼐𘬠񌬧󻻣򁴝􁺑󰻔󩌸𯗨𡷞󽲿󡾐𰇶𓄃򠗼񅸂򑣭󡳈𡓲𯜣򀧂𡼒񤛕𵼚򛔡𧊡𮃮𵉎􀌻󽶢𰀦𯲼󦬑𽢟󍬠𗶔񮣗𚾾񳶁𗒽񠇼񠄃󮋦󷽎񡠝󷌣񠮖񜮑𯷶󱷮󲼃𳚯󢗤񀺑񢄈񅾎😓􅃤󋌚񂼯񟴸𕇾򝄠󷺭􃀄𨴌􀷮🤡򬐛󧻾󓪸𜄱񍣬񊂓񿇛󴽑񮈁𡓓󢗋𯭿򲌚􏼽򣷸𑍁󄀁􍅄󶧫󹷡󯌧񙾗􌛮񜺅򰈃񏉾򮗤𖷏򏿫𒵃󓻩𔽀񱤹􅁑򰘆򏁓򟤌􅉝򐸛􁸫󿜒󙂿􀓰𒖞񀄉𜏟񝤒󑶑𑳜􋁰󾜇􂢟򡠁𐸓񌗼􊽋򱿞񄺭󿳮𒊁󝔓󹜑󔇦𚶼񫵋󹿯򥬹󽆲󫀥𦑄񒄚𡿡􏋾𧇎𮍿󈯯􏄌𳸃󭘠񓰾󮠣𡈭񤕱𣂣񪼀𮸄𓓸𒿂򳋩񸿐򏻘𬽮񿿓󍃠򯤉𖌟򢝂𔁑򰗤𫉡𠀚𔀰􍃠󵴜󿸕􃅑󀆎𛉌򱄀􎁎򟰤𦻔򝮾𕍠󝬪𕿜򓴇񘹁󻔉􁼠򟣣񋂟𐸪󹋞񴛯𱃍񎄏𙹀󡿨􎾽󯃨󢒏󏰡񈴰󭯜􀼐񁈔󬂃򿬨𴯐񱼁􌾪򂟷񆅱󢓯񏿒􀟴􉾯򿠂񓅮󀟿󹾌󮹘󮻐񻤴𯲞򐓗𢽭𞯥􈾠񴕿𒀡𔃹󚍱𮨀󰵝󲼃𵵃󁀋󵼑󟜌󸮉🠇󼵀󎛢􇹎򂒎𔾱􏃰󴚍񒇛􇱠􌘔𤁏󀵆􋿑𽸙𡊝򠣼𐳠򼤁𕷒𘠏􅿣𥼟𭐱𓇰󍂠񢨆󃊝񿯿𛇰񰆌󠍮󒄒󹑝󟗴󶶀󠰁󹀿󮟞􋾏𬘅􈰒񼈊𗿟󔏖󨶱󁗆􎍱򱫈񇂡񭵔𝥐񷾉󓂭󈆺򸌡󀉁𵨢𽷸􊵀򐰈𱄯񒜋􏼓񲷡󼺄󾨊󳂙񍫫𬒒􎑮󜆛󢏫񀸯񏠁􏃀񋒑󴷎𑟵𙈇􁓩񭌭򟨑𔷁򲬹𒆱񛌣􈤿񠔦񹼲񷼄𓳠򠳼𴅝򪵊𝧾𿣤񃂵󕄈񄒊􉸳𭶒񄀷󲎐񞤖𤆘򝿩􁅨󻛫󅄎𪒯󋼂󐇨􁸐񡴖􉽱򕽤𗾏򭱁􏮂􏐲󅺢𿯒񍱰𰀛󢀝񂍛𙭁𯋫𵖣񧰛􇉐򽍯󷥁򼼳􂎌򭳷󡅬򌗜􎶾𢘎񁍠🛖󗸓񾳣󿇑𾋞𖀑𔐫𗄾󑜢󮴠񽜙򛭠􀟱񃽀񟄌𥄠񝑬𬵯𐃷񘓬󕄂𖆰򃈫󏷍򐽧𧃽🛫󩅘𰋾󪺟􄾫񗗓𱏢󼽄󠔸􄄩𞃠􉑍󭐱񌀿𡜎񳕜🞻󁈍񒿹󎏁󮓾񇾜򾛐󩺽𠜑𮐾񲤖􀿠񓀛򬾍򶅪𻂽񐔘󓃍􎨖󚏿񦵌񇷟󒌵󾫜𰦹􍴳򠌨􌺰󯃃𖻂󐨣􉀅𞿞񢾷󎧤𺺿򁬏󾆬񎿳𧂡񿀇󳭐𫠚󶒐򁫍񚇲󏌁􏹁򍼱򓲝󎯢𙸖𴘯񁒞󿔵񓅫󄟑񂐞󟳯􎁮􏿹􈼡񱸷󨔽􎋿𷂔𝸔𪼠񟔒󾈑򐫐􈂂򮣿󀫰򝄭󮍼􁺽񜽁󋛠􁌮񐌄󦼡󰳟󴻱񭜝􉊢򐌳𢋞񟨢𦶯󡛍𢎤񱸘󮄏񀀱𑏡𞿻򓑂􋓛󷏏󎔔􉱞񒟩𓀽𐐊󣁌񀜙񃦀󢂈󵺑򾷞󼳲𑓹󃿃󡳺𯂠񊸡󢬰𳟯𠊏񰔏󊿐򃔧􈰠񞀎󿽏󟯆𸊑򢨖󿾂𾨇󩺐򀻲􃰰򐔧𛲐򃄕𮆱򌜃🄠𡌆𳾵𤰶𒆍󿰈𨾥񯘜󷅠򣕌󤮿򔜄󾊿𞇧𥰞𰓱􈁾􂷭𚁭񜛸󫼮󯇬󛅎򠬕󷿌򢄆𫿱𠣌𕺡񿄇􈆂𑜔􈳀󒫡􌁮򡰌􇅱񎴂𕹒񯬅􏁎򠻣󿺏񽠳󽈟󡗬𒂿𡫏􆹠񓩇󯀼򍧩􇋀𞳫󡄱𢏺𒶝󯃸𦿱񽰭􃊠򯐔𘋜񮼅󴻱𞶬􊃡󢀔𷄟󐨁􊁱􎋹􌼠󏣢𒿑󐓽𾿀񝐚𰃢񏗳𛀞􃛼𫼿򡀅󅀡񱴠񝂎񒘨𰂀𮬐𻽛󍜌𑾰񀴚𞊱򞫺󣿡򀖲𛆒򄛶􈹠𽿲􎁬󀐠􉉢󰿘𵌠󬧝񆶣򾧮🶝𿽄􂁯򁃑􊃣𯗫󯴏򐜎񢫿󏓻󾁒񑟺􄶁𞵊􊺒󱳨𛫑󮗤󶇰𢤆􈅟󜝀𥼡򀐞𷸈򀌦􄼒🈫𨧞𷤀􉄯󎏳󺅽򾴓𐺑򏤧􄂿񑟨𩅏󐣮􍹱񏀁􆂞󡋬󻅮򿴇􎀞󀇳󽅱󁟨𛂂𞨚􎽀𞧳𐁾򐓻𮆠򎫯󳼿𱈊􄺾󠔎􌇁򰘃􎹞𐌇􄅱𱀓𓾟􁋨𮄂򾰍𐿾򾇺􁇟󿟾󽅡򮔧􋹽󑈉􀷎󡠌􍁰󿴕􆂀󡤏􍀎򏔍𙂐򰣰𚅟󎠈􏇯񎴀");
static const Tensor<80,32> passLayer1(U"򤥚󛷲񿶫󮎆򂯤𝖗󌬃􈤽񐓺󃸽򡊃󧾺񰎴󒅟񍣵񼆽򪗯򫷽𗚳󽶫󆯖񃌦񍬡𝦽񹑅򃻮𸀳󴌮򲯑񯔱󎷋􏄽󭡕򳵹񿅫󫫴񤮰𡶈񎵮򕄼𐀄𛺚􏈓󵴫𗯟󱼨񍱮񏬽񀽂򓴨􁢛󲑴񈎾񘇾񊭾󡔻򈶱򓯍񔅃󌦯𲎾󁀋񋽗󏸺񔢤򣭄򬃓󅈳񨎰𹜖񋅫򰐻􃪂򃮼󛙓󆺑𙎹񆘞񋄹򲰻􌐑󣮼󉅣󋀿􁎥󵨯񋌇󞸺󤦰󓬬󈽣򳳕𤎼򥃲񊣿𳐻󋈁򃮠󌑣󂋠󶎯񼗺񊂆󏤟󜰏󒣡𱈣񵇖𒶭񮐝񙽑񽄂􂿭񿗟􉮃񵓎򂋯򠊱񃁳򜏏𭬿󎓺󖂔𑸂󖿂𾚋𦰍𮉄󳱞򓁇󕦀񓺓󽼞򃧹𞁱󑷨𔳡󇿖𨽏󝜾򤰟򎋅󺈓򣨖𾸀󴶖󂀖𒅂󡳮󎓓󰫝򑉋𷲞𐴓󫾤𣸯󮾶񣐶񄮠񀌢񏅂񯨗𜎀򯧺񊌟򰧴󠀐𠈕񿶠񾍎𒄎󼯾񄊒𡨥󳀍󂬯󦉳󡀐𩺬񾇈𳇲􂌡󄇓򀺳󧼀󲻨󕋠𮻯􇭎𹰑𣊐񲯒񈌐򯃧🱻𝰳𚳌򢶳𤌰񂈹󩁞󢨕𞀞񽩄񍅃󝙄􀇳񪰀𕁐𑤑󀻿򽆼𯹱񯩶򲻝󠳻󡼐󒏉󰂊􃡀񨴔񈤒󭲷􎅆񒏩􎳰𙲃񿿏󙉑򓧥􃟿򒧩񀸿𰸃򑠜󯗭􈛎򪤋𩖀񄻕󈤁򾀥񐻬񰣿󛹃񀅩񮸝򮈌󪀾񿻵󥯯񀌛󻒀񍄙􊼀󮔮􄫟񞏻𲀁򽿤󶽼􄓕𘍰󭷵𠁫󂏕󈺾򐍅񃱬􉩕󰰐𖨨𑅳🣠񓷐񞏙򿇟𒤁󨷍񀴹􅁒𛈭󎀜󿄊􆦠󊿋𑊛󍸖𐸓򡼞𓀑򁯜𵺴񑬺􉌕𱍑卉󻈔𹻻𳿫𪈀񞍚񀉂󌦍󄜄񏿻󺋑񌭒🇛򻶹񭵠󑰫񪲑􈯰򋁇𴼳񒺕󔯙🌨𢬄𤊯𣬱񊃢򞬼𜟿󼼚󇲰񈸍𙿱򷔘󱗄𛳼󖻽񁘘󺻾򬕀􇺡򐷓񕁃򳝂󲺬󠚑𴳞􀀂􃇝󪴵􁴓􀼘񖵄񯴑𵇠󭌯󿰡󁫿𝹚򚌳󲅢𾏭񚐒򑌆􊭼􍇮𑷱𠗯󹿿򯍁𝹱񩻡𽂰򐂣𲍱󒵌󽂍󔻲򶅋󞷰񉉾񂏕􁓒􂁊󾽠񾋣󷶀񌿠􈽏񷜚􇗎񃤴􍁮󁔑񃀏񯈓񢶌񭿇􇖕𞨈󑼯𷾌񥉑󐀯初󶱗󹒋񜠬󢘴󭍪𗈁󳃯𿬓𠋰󆏱🆁𑾣󰄈𞨐𭴲񣂱𿋘񂷠󝽣񥈮񱫾󑼍񂜧𚀔󎭉񎆡󎛻𺎕񟛿󵾪򺛙󀎱𰳍𷵔󮀘󥉁񿤭󳑌񮋊􍿒󧇛􌑿󐰼􆿺񭚫񄌰􀯖𲂑𗿽𓳯񔔍񀛯󚨓񈿰󡃬񪒮򁬣񤨤􏣰󫶒񠘂񵇞򂔠𺅔𛢵𝼁󮣵󾽍󑷵󼂲񠨽󓽭𤱋󇻲򱈌𨇀󓆝񺑽􎕊􂼰񚑲𱇟񵃭𖇡𼸮󲉍󝙼񜂱󯕁񴄝򒳃񆍮򯁇񭟰󺗅󐉴󁨖􊾤􎎊񕩮򾈆𛀠󎼬𤋏򰍑󰺰𿊾񃄜򛐒󫍃񑧥𩻭𬷲󀲀𐠞󽹒𱪰񤹣󳐙𠫰𬋩󦹎񎉐񫾑󈩒󛆫񄙄📌󢈞󋀰񾯒𕁔򭞹𩻠󤤖𢉁𪯨򀒙񪳻򩃀򟸉󷄮򱚁󵼰𲱂󷬋򿫋򪩤𾕞􇸀󮷣󝰬𙄏􍼣򼫚𐂃񏸰􆯎򷟿񧾓񛿚𑋢򍛋𜄺򃿟𹹣󟉰񮠟󡻜󿴲򒌉􋈄񽞢𢔭򐌫󺵞𡩄𔻜󗼝𙿎񑀑𽸡𠸗𨇫񁪛𻽏󰏰󲹭񰿼􇶏𣩃󞆯򞜼󌽮򟘆󐄿󑵩󴻫򬰈􅃋𐳜󚺞󢼌𖊱񐋧󭁏󰠝𥴸𬷪🫑󎸃𳎐򡣡󡅳𱕩𕌍򜄫𭊃󽛝𠈎񎨋􄼔񱃐􁵐򁿡𤸁񭜡񕻀񂠑򸽁񒐒𘈞􀁁󸉥𯋍񝮱򳳵󓋏􆐫񊾓񽯠𭅎󿓜􁼒󽐃𶇲𳏠𪰁𿻼𹈌򠸜򏔓𱬍𨶐𢬌𒮟򣬡􀹈򍅠𨻧򾡍􉋳􎛷𡽰񣮷󎳑򣏢񅔑𰬌􋷎򠼣񆊪񝟆󍲵򔷿񉎜𡢓􇇼񯭝񄋢򎅬𕃂񯟳􏿣񂘁󭈽򑧻󭊯񢯮񅋬򎤏􁌞򛟠󗍬򰫽􏀒𰌎􇽞񂷳󫿪𮨳󴌤񰱓𶃑򢚻􈀟񡨾󿼞𑊫𶾲򢟯􆸛󵽟񢅜󏌇񌈒񃻑򇂎񝨴񐔱𵮓򥃔󮣽󎃲񱄝􃔵𥩿􄷜󻼈󷅯򯟏𦻂񲾵󙽆􁏝𤻥󵸋􍉐󓍋𐲰񞱘󮻾󊏴񀋂񿫽󖄱򭒹𑉱򞷳􎦰󞸩𙴂򑭭􍭜󰏲󤍴𛛋𗎫󞻽󥋎𕄳񡿣񴨌񈉓򮰻񋺃򚈪𪮢𲨎򗭓񀓨󢴞󑋩󸊴󽟔󄺹𤔑󼻳𾤎󏮭񼛺󰞀􃼌𭷞򆤇󷑢󲝀􋑥򉽋𶠟򾔡𿈲򚼋񕟿񣇮𷐲򅔀󴕬񱇣󐠔򧽌𓔝򪠊󴹎𽴙𾵯𒘴񩵡𝵵🄽󮁉񓜂󀁄󶹺񡨳򦘂򮦩񘺱򑴝񊊜𛈞􁹁𯃈󥭨忹􇌳󉩕񼻁𚾁𳰿񨵿󾾟񁯲𛼁󂰩񉼪󍘈𻾿􋤒󄀯򿓷𚇳􎇶󖫚񡧛𰈱񡷘񆴯􀟎𡽐󲫼񄀣񾄭󕋿򝔋🄣򳳉󯀎񲫶󭃲񉘖􄵀󣏻񥓜󁠤􌽂򬜥񎁑񑌩󚺛򘠸𑆣󑤇󴅃󌧊󜕁󼼒􍼢󭜝񏶲󑼪񀤌𔤽􅃰򠊭򑍬󏣏𙻺􀻙񔼜󳼯𛸧𑃞􃾡𿴘𵓾𮤀󖸜󁊵󯩓񮬐󦵡񰽑𑂝򛐰񐙎򧿤򎁀󵈥𘂠򘇫􄃎🤿򣆮󭘍􊗢𡱖󓑼񟿶𔃒򾯴򴃟𗼓񵼣󔏉𚲀󒼌󵽂𫉆􄒎򺼔񀾾𡰴𮃛𿷸𻿠􂵅󊰰򍌺𠋀񁩀𺐾򥻣󷂑􀗿𜃁򭧭򳾏󏥛󲋖񒤞󰱳𠬥󛳭򽣝󜈋􀥞𰊰󾮿􎴿󟤇򺷵𜿞􏙁򉋪󚮿󎥍𒿞󽬜󷱣񒣜󖅞񿋏󪂟񄈂󮽲󁂿𧹐򂾷󱼉񲗡񑇋󁯭󧍎󠈋𲐎󻙚𖃌򐠦󱉍𡛥󟃿񄟾򅀒񮋟󘇟𮏢𮴀󒋪󅺲򽓼𩏭𾖴􊷓򿤷񲹐񱏋𧋯󠭔􁅂񿏷🉦񱣯򻔌򟐁𯐞󖬇񙆐򑣸񑁏􀔷𪷃􎬣𤃃𭨨𓈐📃𮶃󓇱🽁򟽅𿾁󁔾𸹼򌌀𜞀񝽜񳳠񡿛󰍯󟡿󎁠򮋪𞐕󱷓𣗢𠴢񎩲򥸤񺹄񾘅򳿀񭻿𵇬󁐅󷁀򂅞𑶐񔨉𤇼񵟣󍾑􎑐󆝑􏄀𜓎񞛩􂂠𰳣񔴤򾌛𳇝󡞨𧃵𿰛𗮲𽊑񎰏󍌲񯸾󰺌𬂴𲘲򏂦񈇠􃶬󀛑𫴃񠇎󫆆񐭶󨕶󿓼󅆓󱄊􎶟󂃃𮃼򀻷񥈟񰄤𴶏𐥃󙶭󤹀󂻎󨇎󤉬𗾧򳅹񛧦񊴜𲘀􀹕񔟳󻿐򑧦񉴮򾯟󽃌𺉩󬳿򔠿򂐻񡘑𢀀");
static const Tensor<96,32> passLayer2(U"񌜾󣬺򉐻󢲨񦏌󋿂󌴧󋀾񸚄񣺄񦯓󛜏񴏧򝗶񍜆򽰽񭹲񣻶󫠳󢛵񤏆򡪩񎅥񗜾򴢨𓸢򻡳󶼳񎏍􃐐񎿳񗌹󶅦򳷫󵦫󪉧󶏄󜽃󎹳񰲽𳋤񛵐𨁛󆰳󄯎񋙩󍌛񦺾񱅰𛻭򚅫󿊧󦎧񒍍񋷶񑜻򹓧򳮒򭅳󀙎󭎥󴔐񋣸𜠺򀣐񳮶𓉓󁒪󙎯򇏧񊆑򰄻񍦰𳯣𤺣򽃳󬎢𹗥񊺌񠘻񻒰񓬘򶑳󉿺𪎿񵤑񋍏򐼻󽪰񳬠򈀃󏊩򋎳𔕽񋜤󇸻󡒖𓯹󬋳󏥴𲎰󙔭񋫠𥸁󳀯򔗘󩸎򝵿񑰑񠨦􍺢󧰷𜁿󎷥𗅂󛌅𚀰򍉌򰆂򒫲󝲼񯆯񒸢󢜖􅐀𰋻𳉢󕯥􏾎񁂒򶏀򼗦򘈻𢟱󌊑򜨂󓻳񮪢𺾁񻻘𝊳񻄙󛾑򱆺𣪏򯯾󔀡𬨚𫃣򼈒􏁼󪏄𤆰񮦁򑆑򲴅𫋡񐯲𖸃򍻙񒅢򟸀󋋿񠛌𦵟򓿴񆼀𯬉񬁮𷲫𧳣󀬐򏍒񭵜𐽧񭻋󰃅󠔎󩺯󑈊󯅅񭮁𹴴񍇇򮈟𦇰𓆫󠳙𩷒🔘𕾝򯄪󼳝򆉆󸪒򿟨󬇞󠓹􌄬򓟜𑵎𿘖𞆠򞏾􆍼𘘎󝻁򐀖𙷡򞨧񀷁񟰧􄀀򮬓𠀈򌢁􉌑𽿣𦍐񾨕𫼣񟃩𐊝񽌙󝎎􇼘󥄐񸯰􄽾󾄌𳸀򱴂󮎍𜴫􇊜򂺦󻅺񳛓𗋀񎟡􆂀񟰠𱂞񔣙󒂳󑷲𴫠񯨍󯼃񅌤󿑟񲻐􂱮񏇲󦷌􌿨񾾍󀳥򗍎󉨂󂫛򁰆􈼻򏁁𽆭󧧆𘁁񋳍񀃢􀬉𳼁󮛐𸛵񣥕򪪼򟤝􁐞񂋖𗶴򠀼􍋿񂓓󟋏󽚉񧶫񮮝􃤭𺫁󡷿󏽌𝹄񀈁񘺯񰱿𣵾󒾨񊊽򵄯󾔽򠌗𡘤𒠉𬪫󴚽󉶾𼘂🹸𫠇􈹐򴗫󰏃𗿧𐆄𑛪𿱞󞼧򱱝󰔨𜿱񜦽񏭫򿘣󁲉񛔎󽼓𩃶𒠞񃋦񨏚󍻪𡫠򡼕󧃛󀔜󖬱򴈉󡅿󝓢𚀬򓇭򑖡񜨣񒯏򍔃􅧀񁤲󯴻􁚰𫅂󯟷􍼄󰓖􍱌󒉄󤊿􍟿󬼌󨏾󆓛񋴀𧵀򡾋󼰫񹓺􁹄𠄰𞽁􀔼񃶞𞂰󧷡򯄭󶵟𰏱𔿨𣌡󳻾򐋭𸈋𢳧񁁌񯦆󹾰𠦚򩿀󑓩𘇣𪸎􆲾񞶮􅆨𡠾𱷾󮈩🄞󋿚𫍰񭲶󧟰􌰵򏱷򠝿󗁧􏜺񊻠󟷛򓢑𿘋󻀿󯦷𣼾󂐹􈳰򡜠𼼭񟔚𙈐򒔯𷫬󁠋󫆏񲊳𖸽򙻤󌱃򨇶𦌺񾆨𝴚򰿴𚟲􀼺񶼮󀳺𷃡𚷟󹸢񴐱🌰򆿛𖅣󁰝񐄾򑢻󼾏󾳧󩿑񭟺𵫴󯏼􁦍򰆐󻂬􍔈🷰򅻁𼹃󺀼󟱭󒘟󿼓񱞶󪉈𡈓󳊩􏿉𖀓񐒦󊿱򒏺񂐟򲣨󶮂񻜏󷄽󃱴􂞤󂽺𘛕󓨸򎐏򮆈𑽽𾳰󥽲򃏢󹽱򍇺󙺤𾗹򎿰󤵈񹏞񮊬𯁟􍭐􀁽񯫆򥺁󳰰󲉭򛔪󆮂񀶿󁸮󛿔􀮁򍈒󢄑򁋪􁾽𞨹񂔽񁇊󭐏󁴞𓆁󾔗󐶱򛘃󨹻󡠢􍓎󝛄񤏃򲽗𞶭𭍓󩵔񬻚𓾐񲰰󽲽򠠶󹶂񠔧񪄰񾜩󰽂𾏺𗾲򏠰󫇍󂨏󢍻􁃝񙻮􊇲󑀂򎳲𠹱𕅍󼮒􏄁􂹰󍇧􉄣𬬂𣵎󲟴𤵄򝐑󹽶𐴆􎶑򑬐󬈒񒈘𜿒𿬈󪑮񰗝󥻵🈹󿵎򽏝􉻿񜗕򧄝񽧈򦎏𾶭𒻟񮹏🄿𮰦󢎾𿢪󻶰񋨚󱊟񞦺󘽛󐷗󟇎񼚭󺋟􋬌󴸌𱊴񃾀񯄻𼈀񑀂󊿏򟳥𱏁񎧷𕆱򰷨󿊎󠀓𰎑𿜑𨇫񾜄􆈄񏬘𻴮󀗪􆳯󒏙󿽲򠹥󫭒򛟮𞆞򁻜󱊢򀪪􏱏򮬇󴇏񀐯󻇁𾟚󼾰񍿦󩐮򭠇򹴷􀧪󣰀𯟸򳴭󞣖􀼰􄣨𲃇򏆠󨈝񑤫𰳧󔓍󛵄򤯝𳔓򐣪􇹐󼧳𠈿󼤑񪿑񠔓󄸵𑙐𦈢􁨟􁂒𯀲𺼟𣄪𥋭񮨔󃎟򲴼󡐐񿼂𔊨𡸄𲆉򁐞𱝭󿳲󎍰󢌞𢄏𖇥􂴮𝫰񇭒𱒬󢶕𿮧񢿢򆐸񗍄񰨗𹌽񭯺󓠑򱏹𸈲񱟔𬵍񃣼􋹿𬨀󇁟񍟯𤽯򟨁𳇻򴽓󦍝󯓸𣌌񨧬󩎤򃑍󼂱󻌻񁵎􂓳󎃎𔃇񊺭󺶾󦉌򑮶𙐿󮁓𽐄򒤁󄍣򱿄𴒝󕋛𑻰𨄫򦉯򚴾󖄮𲧢🌁𞣉􊶞񰗓𻃑󟟇󻆃󄇴󤀒󠰳𽚡𣇳񴃠񼐋󘷎􏰞󯀑򍫤󔲬򌷺񯸍󳠉𵟳򾠘𾉭􀋖𜅛񏤴񒎰󲅆􀳴񍈋􉷁񯼞𠃢񁇒󡵰񒨭𿾭𡠙󰽝񲯌󟷐񞟋𗎀󚝿󪈝󀋻񏁏򴐨𠿸𠷍񡽟􍑩󼖌󾶬𐊌𰻝𧉮򬀪󣿑񑌕򝸭𭮾𛁕򁠹󶵂󎘐􆂒󔃒񇃜󽁔񶆾󀣥񕇁𠠷𒽮񜍒𶵎񽙐󈌓𝔇󵱦󫡆𓐂􃏔񈻏򿼀󛳡񰈥񏍔󞛫𞋬񏜳𚈂񐹅󱾓򓸴󚇬𲘊󷃫𐊽󟵀򭟡󬺂󐣞󺁯򿬤𖽑𹎞𒒮𭋑󅄟󞛩𮆑򯏘􅂠󁎿󜂽𰰑𻁡򒟬𪸎񵗠𱴯󬳗𓳣𮗆𻍀񯤇𙅠𖜵񵇬🇨𝈲𜣄󀃾򏳮􋼀􅆷􅼭𢀡𩺽𽈋𑷽񪟀󣹭𴌔󫑞񯾯􍵤𞜚􏺮󍻩􅺼񏔂󷅴󭠚󢀿񽟰𓉭󜄛􀬒񏈊𒽟񍅺񍈀񒳤󊫼󱟪𗿀󑓑𾹟񋥒𤼯񷿜񩄂󔖼􍧂󠀳􍭑🠐񢸠􍔌󕄾񍃺򑂲𔫔󃺢󟐎񘷣򝳅􄀑󐣖􄷌󽿻󽁠󓄬􅀝񐔍󁮉𬟐󔃮򑓪𨌿򰌒􂔰񒳩𻇾𾜮𾅯􀬷񄆯񐴜􊂡񬻯𯖢񃈮󕱟󋧙𗂌󮰫𰻋񐄎󮵾𾦶􁰎򾻐𝉞񼼖󔻏򞄣󺶀򬸬󐺂𑠃󑄟򏃮𛉿􁧫𭈐򎱘񙦯򞋳𬹠򡇐񴷱򯓆𻫐񤇼󽲠򐲟𦠾򨇗󝌾󎳦𱺽򏋺󑻼񽻃𵌎񿳹𕃪򂗳񒌐𴸠󲻐󶈝𣈭􂐤󶆳򮙃𞷑󽴔🉠򠛾􇼏󔿾񺁁򄤙𶶱𢴂󭄒򒔋𥀣򲃰󸑿󮏪𬉿𾛖󳀬󀛾􇁵򇄖𨶛󡐑𮮏𲎬𤷿򾻀𵼡򒌌󠽄􀵱񁂭𱯹񮺢񯔕񍻫򀗭𬴓򽀎𨵠񑫝𨸤񚤅񕄜񪈗󕊄􂄀󳶻𱔂𢀀𴇣𑳞󞤅𵀫󱗾󲐑򃐢𕴏񂃗𩆁󾻞𪂜򽾺󻀬񣐑􊏟񏰓񑅎񞜬􈊎񮈉󘨎񯨆𺂲􂀡񂊎򠸥𶇅񀛪󮫝􏝛򑉩򼴥󬉄򅐃􄻠񝫬𶄚񰘶𒋲򞰓𴄍󏓪󍬢󭠧􄦏󯭣󑿾󭮽𜷞򁃺𗅽򡿁􂃰񑴈𣼟𿫮󷾁򀼋􇽢𴬴𹽱󢀠𳴂򑧵𝂾󢳲󥾄🜬𥎀󢜅𵁏򊃷𓆾𮠛󟒲𞟖󿃒󁸦𺽼󍨅𘇽򏯣𖀳񒼏򯳀𠤛𡶿򼨗𿷝󿀈󽅎񎗳󾃡󏃩󏵻򲡉𷀿𽧶𒴐󴷅󝾑𑇯􇯟󐻊󍃽񱗸𲃟𡯶󺳼󁘉󡭲󾈤𗧀𝙄񏉁󯠓𺲁𽣈𢄰󌃫󒽡򎇷񅂯𝳳󿈟򍔔񁫠󽗲𳺱𮼈񜮀𾓾𠬏󻟡󍳁𡗤񚾛􀔑󣀂𐽿𱉍򭃢񆌾򝒹񜁿󾌣󞐃󌗶􊾊񐜷󲇰󏏞󟆂򱔚􀽟󍔖󼯝򋵩𿌡󜣲𨸘󡰤𑺲򞼒𜶂󐌟񇏒򯈽󦉐񮬃󥅞𑓎𕁩􀮾񤈰􏌍󸉐􏔦񇻳󃧷󺈝󏳏􊃭󜴠󩊞􏿷𰂡񠻘󻀓𱏬󠌍𒀞𱂱􎯑󪷊񱰤󑍌󣋽𙯁񿭐󰄐򮃥𾿁􌜄󶿱𮓱􂅰񯫠􌇳󱬕񌀽񱷴󲸐𽈜񣹢򾠝𞭓򲼨񝄎𰓲󼂏񱷪𢽑𾋷𖁓󼏥𭽢񯟄𥸀򒠔𛮞򢏼󯹥🼀񑩞󎔖𖐏񐢫󽁟񞸮𛃒򟰠𷼰󯧌󞆱🣤񒌱񎟺􌺒󢶾𪵋󕇩􃉣񾬅򧷲򻠁󢀯񢃤𛻽򃄑󥿬􍘜󵌭򐀀");
static const Tensor<32,1> passLayer3(U"𣉍񣵃񨋳󎦅𡯑󱫠𙆤򲔎𬅑𐜎𨈎񮯔𮴮򸅄򗊽񎋀");
inline void localFeatures(const float*r,const float*card,int source,int route,bool incumbent,float*values){
    int at=0;auto w=[&](double x){values[at++]=float(x);};
    int left=int(r[0]),leg=int(r[26]);bool open=left>100;
    double x=card[2],y=card[3],dx=12000.-x,dy=std::abs(y-4000.);
    double flight=std::hypot(dx,std::max(0.,dy-940.))/760.;
    double slack=left-leg-flight;
    w(source==1);w(source==2);w(incumbent);w(open);w(r[1]);
    for(int i=0;i<4;i++)w(source==2&&route==i);
    w(std::min(80,left)/40.);w(std::min(left,1200)/1200.);w(leg/10.);w(flight/14.);
    w(clip(slack,-10,45)/20.);w(clip(slack,-4,9)/9.);
    w(card[0]/50.);w(card[1]/35.);
    w((x-6000.)/3000.);w((y-4000.)/2400.);w(dy/2400.);w(std::max(0.,dy-2000.)/1200.);
    w((x-r[2])/3000.);w((y-r[3])/3000.);
    for(int i=4;i<=8;i++)w(card[i]/550.);
    w(card[9]);w(r[27]);w(r[28]/800.);w(r[29]/800.);w(std::hypot(r[28],r[29])/800.);w(r[30]);
    for(int j=31;j<35;j++)w(r[j]/40.);
    w((r[2]-6000.)/3000.);w((r[3]-4000.)/2800.);w(r[4]/800.);w(r[5]/800.);
    for(int j:{6,11,16,21}){
        w((r[j]-x)/4000.);w((r[j+1]-y)/3000.);w(r[j+2]/240.);w(r[j+3]/240.);w(r[j+4]/5.);
        w((std::hypot(x-r[j],y-r[j+1])-500.)/2400.);
        w(((x-r[j])*r[j+2]+(y-r[j+1])*r[j+3])/750000.);
    }
    std::copy_n(card+10,40,values+at);
    TensorBytes stats{U"򼯔񳽎𙙓󶌾񥏢󻣁񎴛󯢾򸹧󣷛󄢳󣈃񂏚󽅌񍄊􉜿􅰘󣻛񤉣􍩉𓏳򌶤񏦀󖔿󾎉񣳳򱆻󶩳򋏯򘒒󎉉󲰿򧝦򣻮񤤣󽎩򨏡򃿜񏩴𠩀񻫬𣹃􅺓􃜡򥏰񵦙񎕚🨾󉩃򓸛󃷳󨀋𺏷񅭫񎃥􄔾񍦁𻻳𐂃􏞱򧯌𽤤󍽹񁂿򍆙򓶹𢍻󜼂򗯭񍱲󎹶񋀾򕕲󛸀𐀀𝂦񙏺񫐮񎊸𹚾󕼿󓹽𐮃󱕠񽎱𺬨񍔿󷔿𢼆𳸰󭚳􌠣𣏩󟺘񍅰򝾽򒢿򣟿򬲓􇹇򾯙󒒌񍝙񹠾􌒋􃶣򾶛󤦪𦏉񵶃񏞐򼜽󇃿񳼲򐠻󳥨򓏃񲯁񎯍򾈽򕬜󣵈򧶣󴸉񵏬󺽱󋞶𐜿𱾨򃷁񚠣󱯟󵏶򔠦񐛓񺰿񃶐󣾗󄊳󴙙򻯥򫛈󎥡􏒾󽐽񛸝𔁳󶐣򶏯󢴫񎄞򴜿󨲷󃻫򏌃󫘙񀏤󓬆񎹁󺪾񎍭󣺀𴂔𜒸󯏴񍮨񏆱󓨿𞙸󓻼󬁃󼪕󲏝󻺼񏋲󰀾𐀀𐀀𐀀𔉚󥏤𵫕񎠎񼼾񘓿򓻴󵿳󽣫򆏨򡖁񎹜򕀾󍋵􃸇񎊓􀨔򾏦𗺄񎚨󓘾𧛅񓿶󙝣󽅅򒏰󫒎񎕁􃀿󖰃󳼿󁶣󰇐󙏧󟈆񏑒󡜿񿆩񓿽𒢳􃍢򹏩򣶭񏷢󛔿񑊏񣻝􁿳󲊒󌏭󙸗񏡤󹤾񎚭򃻤򸆣􃾃𝏹󤈋񏮬򀰿󛮃𳽻󕨃󷕳򦏤򩖴񎚡񌤾󟒑񳿣􏽣󱱾󑏢򥰏񍏷􀄿󨂭󣻻񋿃󺩊𴏺񐣬񎋎𪠾󿐐񣹮񜐓􄧟󷏪𮿾񎍧񑤿񱋚񳺭򳤣󲥜🏓񘨭񏩦󰌿򢵠󣽏󝎓􊳜󳏧򫇅񎣄𺤽񱭰󓽍􊶳󻃏󣏹𕠧񏩝򿸾𥁊𣸤񵽃󾍋񘏽𕘘񏐥򽔾񣐛񣹯󯻃󶄣򾏯񓻈񎩃󫘿񬌹񓾅񄡃􎅡𐏳򫺭񎽔􏈾𳹎񃸚󊴓󴞩𱏺񍂕񎮵񪀾򿥇򓹯򢙃􍔗𛏳򫈦񎽅𙄾񄴡񃿘򎡳􂏌򳏻󔾐񏲒󊠿򼀌񣿵󃖣􂇠󫏮򿖐񎂅𸈾񷆩󓼍򸖣󲥜🏒򥰏񍀀"};
    for(int j=0;j<112;j++)values[j]=std::clamp(values[j],-4.f,4.f)-stats.real();
    for(int j=0;j<112;j++)values[j]=std::clamp(values[j]/stats.real(),-4.f,4.f);
}
inline int distilled(const float r[][35],const float cards[][50],int source,const int*id,int site,int n){
    alignas(32)float h[8][32],avg[32]{};
    for(int i=0;i<n;i++){
        alignas(32)float f[112]{},z[80];
        localFeatures(r[i],cards[i],source,id[i],i==0,f);
        passLayer0.run<false>(f,z);
        passLayer1.run<true>(z,h[i]);
        for(int j=0;j<32;j++)avg[j]+=h[i][j];
    }
    for(auto&u:avg)u/=n;
    static constexpr double allowanceM[]={0.095,0.055,0.15};
    int pick=0;double best=-1e9;
    for(int i=0;i<n;i++){
        alignas(32)float packed[3*32],buf[32],q[1];
        for(int j=0;j<32;j++){
            packed[j]=h[i][j];packed[j+32]=h[i][j]-avg[j];packed[j+2*32]=h[i][j]-h[0][j];
        }
        passLayer2.run<false>(packed,buf);
        passLayer3.run<true>(buf,q);
        double v=q[0]+(i==0?allowanceM[site]:0.);
        if(v>best){best=v;pick=i;}
    }
    return pick;
}
inline void snapshot(const Frame&s,const Route&r,const Motion&m,float*p){
    int j=0;auto put=[&](double v){p[j++]=float(v);};
    put(s.left);put(s.scoreDiff);put(s.b.x);put(s.b.y);put(s.b.vx);put(s.b.vy);
    V goal{12000.,4000.};
    int home=norm(s.p[2].p-goal)<norm(s.p[3].p-goal)?2:3;
    for(int k:{r.kicker,1-r.kicker,home,5-home}){
        auto&u=s.p[k];put(u.p.x);put(u.p.y);put(u.v.x);put(u.v.y);put(u.cd);
    }
    auto&b=r.ball;
    put(b.t);put(r.kicker!=b.who);put(b.k.x);put(b.k.y);put(r.contact);
    for(int k:{b.who,1-b.who}){put(m.team.a[k].ax);put(m.team.a[k].ay);}

}
template<class Policy>
int route(const Menu&menu,int source,const Frame&s,const Path&path,Policy&policy){
    int site=s.left>100?2:source-1,n=menu.n;
    const bool orbit=kite::orbit;
    float r[8][35],x[8][50];int id[8]{};
    for(int i=0;i<n;i++){
        auto&u=menu.v[i];auto a=u.r;id[i]=u.id;
        if(source==2)kite::orbit=u.id==0;
        auto&b=a.ball;
        int j=0;
        for(double d:{u.score,u.score-menu.v[0].score,b.q.x,b.q.y,b.full,b.lag,a.slack,a.gap,a.own,double(a.banks)})x[i][j++]=float(clip(d,-100000.,100000.));
        std::copy_n(u.info,40,x[i]+10);
        finishGuard::secure(s,path,a);
        Frame after=s;after.b.vx=b.k.x;after.b.vy=b.k.y;after.p[a.kicker].cd=6;
        Motion action=chooseMotion(s,after,a,Catch{b.who,b.t,b.q,0.},policy);
        snapshot(s,a,action,r[i]);
    }
    kite::orbit=orbit;
    return distilled(r,x,source,id,site,n);
}
}

// A pass can be useful for its new finishing line even if its immediate value is low.
namespace option38 {
struct Frontier{
    Route a[4];double merit[4];int offered=0;
    inline void reset(){offered=0;std::fill_n(merit,4,-1.e9);}
    inline void add(const Frame&s,const Route&r,const arc::Door&d,const float*f,double score){
        if(r.intent!=Intent::Pass||r.ball.t<=0||r.ball.t>=s.left||r.ball.full<0||r.slack<0.||r.own< -15.||d.valid<2)return;
        auto&b=r.ball;V q=b.q;
        auto put=[&](int k,double v){if(v>merit[k]){a[k]=r;merit[k]=v;offered=1;}};
        double room=.12*std::min(r.ball.full,300.)+.08*clip(d.room,-120.,220.)+.1*clip(r.slack,-30.,160.);
        double angle=30.*d.safe+4.*d.count+.09*clip(d.floor,-400.,300.)+.035*clip(d.avg,-1000.,600.);
        double clock=clip(d.budget,-5.,16.)*4.;
        double steady=room+clip(score,-280.,65.)*.18+24.*d.valid-10.*(f[9]+f[25]+f[41]);
        if(d.safe>0&&d.earliest<=s.left)put(0,steady+.88*angle-.9*d.earliest);
        double advance=(q.x-s.b.x)/95.-std::max(0.,std::abs(q.y-4000.)-1450.)/53.;
        put(1,steady+.44*angle+clock+advance-1.6*b.t);
        put(2,steady+2.8*std::min(8,d.budget)+.085*std::min(600.,b.lag)+.18*angle);
        if(d.safe>0&&d.earliest<=s.left)put(3,steady+.45*angle+clip((s.left-d.earliest),0.,9.)*3.-8.*std::max(0,s.left-d.earliest-8));
    }
};
static Frontier plan;
static bool live=false;
}

namespace shot166{
using namespace arc;
inline Route seek(const Frame&s,const Route&r,Trained&pol,bool peer){
    auto&b=r.ball;Path path(s);danger::Map map(s,path);Route win;double best=-1e8;
    auto offer=[&](Kick k){
        if(k.x<1||(k.x==b.k.x&&k.y==b.k.y)||k.x*k.x+k.y*k.y>=801*801)return;
        Shot t;rateShot(s,path,k,t);
        if(!t.t||t.t>std::min(22,b.t+1)||t.guaranteed< -57.||t.score-5.*t.t<best)return;
        Route a;a.intent=Intent::Shot;auto&c=a.ball;
        int u=a.kicker=c.who=r.kicker;
        c.t=t.t;c.k=k;c.full=t.guaranteed;c.lag=t.reactive;
        Frame f=s;f.b.vx=k.x;f.b.vy=k.y;f.p[u].cd=6;
        auto z=f.b;danger::Review guard;
        for(int h=1;h<=t.t;h++){
            V pre=z.pos()+V{double(z.vx),double(z.vy)};
            unsigned hit=0;ballStep(z,&hit);if(hit){a.banks++;a.walls|=hit;}
            if(h==1)a.next=z;
            if(peer){
                if(h<t.t)guard.visit(map,h,z.pos(),true);
                if(h==t.t||hit)guard.visit(map,h,pre,false);
                if(guard.hard<=0)return;
            }
        }
        c.q=z.pos();
        auto m=chooseMotion(s,f,a,Catch{u,c.t,c.q,0.},pol);Track tr(s,a);double room=600.;
        for(int j:{-32,1,0,2,-33}){
            int n=40;auto p=j==1?trial(s,a,m,tr,j,n):straight(s,a,m,tr,j,n);
            if(p.goal!=1||p.steps!=c.t)return;
            room=std::min(room,p.room);
        }
        if(t.guaranteed<0&&room<1.)return;
        double v=t.score-5.*c.t+.35*clip(room,-100.,180.);
        if(v>best){win=a;best=v;}
    };
    for(int R:{2,5,9}){
        for(int x=-R;x<=R;x++){
            if(allowance::used(7900))return win;
            for(int y=-R;y<=R;y++)if(std::max(std::abs(x),std::abs(y))>(R==2?-1:R==5?2:5))
                offer({b.k.x+x,b.k.y+y});
        }
        if(win.kicks()&&win.ball.full>0.)return win;
    }
    for(int y=3001;y<=4999&&!allowance::used(8380);y+=37)for(int x:{12001,12120,12360}){
        auto h=impulse(V{double(x-s.b.x),double(y-s.b.y)});
        int q=int(std::sqrt(641600.-h.y*h.y));
        offer({q,h.y});if(h.x!=q)offer(h);
    }
    return win;
}
inline bool judge(const Frame&s,Route&v,Trained&pol,Shortlist&top){
    if(!attack147||angles150::again||s.left<=440||v.clearance>0.||v.intent!=Intent::Shot||
       !v.kicks()||v.ball.t>22||allowance::used(6250))return false;
    auto&b=v.ball;Frame a=s;a.b.vx=b.k.x;a.b.vy=b.k.y;a.p[v.kicker].cd=6;
    auto m=chooseMotion(s,a,v,Catch{b.who,b.t,b.q,0.},pol);Track t(s,v);int n=104;
    if(straight(s,v,m,t,1,n).goal!=1)return false;
    angles150::again=true;
    bool peer=straight(s,v,m,t,-32,n).goal==1;
    if(trial(s,v,m,t,1,n).goal==1||(b.full>=0&&peer)){
        angles150::again=false;return false;
    }
    auto q=seek(s,v,pol,peer);
    if(q.kicks())v=q;
    else v=pol.pick(s,top);
    angles150::again=false;
    return true;
}
}

inline Route Trained::pick(const Frame&s,Shortlist&top){
Route menu[32];int n=top.assemble(s,menu);
if(available(s.p[2],s.b)||available(s.p[3],s.b))
return contest::choose(s,menu,n,*this);
double scores[32],toll[32],reg[32];int original=n;bool outlet=false;
alignas(32) float cards[32][80];
int evaluated=0;double sustain[32];int fallback=0;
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
arc::Door observed;
bool expand=option38::live&&!kite::quiet&&r.intent==Intent::Pass&&r.ball.t<s.left&&r.ball.full>=0&&r.slack>=0&&r.own>=-15.;
arc::project(s,r,m,y+128,bias,biasCount,expand?&observed:nullptr);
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
if(finale::live&&s.left<=finale::c[0]){
const double*cfg=finale::c;
double rush=clip((34.-s.left)/21.,0.,1.);
double cost=0.;
if(r.intent==Intent::Shot){
   double clean=y[128]+y[144]+y[160];
   cost+=cfg[4]*((clean*.23+.32*clip(r.ball.full/230.,-.8,1.))*(.32+.68*rush));
   
}else{
   V q=r.ball.q;
   double near=norm(V{12000.-q.x,std::max(0.,std::abs(q.y-4000.)-940.)});
   double free=s.left-r.ball.t-near/765.;
   double open=clip(y[176]*2.+y[177]*.35+.36*clip(y[178],-1.,1.),-.36,1.);
   cost-=cfg[4]*(free<0.?2.8:clip((8.-free)/9.,0.,1.)*.85);
   cost+=cfg[6]*(.50+.50*rush)*(open+.00031*(q.x-s.b.x)-.00013*std::abs(q.y-4000.));
   if(r.intent==Intent::Coast)cost-=cfg[5]*(.5+.5*rush);
}
scores[j]+=cost;base+=cost;
}
if(expand)option38::plan.add(s,r,observed,y+128,scores[j]);
if(base>bestBase){fallback=j;bestBase=base;}
if(scores[j]>scores[win])win=j;
sustain[j]=-1.e10;evaluated=j+1;
if((finale::live&&!kite::quiet)||attackPolicy::active){
 auto*dst=cards[j];
 auto put=[&](double d){*dst++=float(clip(d,-4.,4.));};
 put(s.left/25.);put(s.scoreDiff);put((s.b.x-6000.)/4000.);
 put(std::abs(s.b.y-4000.)/3200.);put((r.ball.q.x-6000.)/4000.);
 put(std::abs(r.ball.q.y-4000.)/3200.);put(r.ball.t/9.);put(r.intent==Intent::Shot);
 put(r.intent==Intent::Coast);put(r.kicker!=r.ball.who);put(r.run);put(r.contact);
 put(r.ball.full/350.);put(r.ball.lag/350.);put(r.gap/800.);put(r.slack/400.);
 put(toll[j]/40.);put(prior/40.);put(v/40.);put(base/40.);put(scores[j]/40.);
 put(p(1));put(p(2));put(p(3));put(p(6));put(p(10));put(p(11));
 for(int k:{48,49,50,51,52,53,54,58,60})put(y[128+k]);
 put(y[128]+y[144]+y[160]);put(y[131]+y[147]+y[163]);
 put(std::min({y[132],y[148],y[164]}));put(reg[j]);
 if(top.more.live){
    auto &b=r.ball;
    int left=s.left-b.t;
    put(left/16.);put((left-y[180]*12.)/8.);
    put((s.b.y-4000.)/1600.);put((b.q.y-4000.)/1600.);
    put(b.k.x/500.);put(b.k.y/500.);put(r.own/300.);put(r.banks);
    for(int k:{b.who,1-b.who,2,3}){
        auto&p=s.p[k];
        put((p.p.x-b.q.x)/3000.);put((p.p.y-b.q.y)/1600.);
        put(p.v.x/200.);put(p.v.y/200.);
    }
    for(int k:{1,2,5,9,10,11,12,13,17,21,25,33,37,41,55,56})put(y[128+k]);
    
 }
 
}

if(finale::live&&r.intent!=Intent::Shot&&toll[j]<.01&&y[176]>0.&&s.left-r.ball.t-12.*y[180]>=2.)
   sustain[j]=.26*base+14.*y[178]+y[176]*5.+.75*r.ball.t+3.*(r.intent==Intent::Pass);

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
if(top.more.live)for(auto&a:top.more.a)if(a.kicker>=0){
    bool dup=false;
    for(int h=0;h<n;h++)if(Shortlist::same(menu[h],a))dup=true;
    if(!dup)menu[n++]=a;
}

}
}
if(!outlet){cold137=true;win=fallback;}
if(finale::live&&!kite::quiet&&finale::c[13]>0&&menu[win].intent==Intent::Shot&&
   s.left-menu[win].ball.t>finale::c[13]&&s.left<=46){
    int alternative=-1;
    double high=-1e10;
    for(int j=0;j<evaluated;++j)if(sustain[j]>high){high=sustain[j];alternative=j;}
    if(alternative>=0&&high>-1e6&&!allowance::used(6050)){
       auto&a=menu[alternative];Frame f=s;
       if(a.kicks()){f.b.vx=a.ball.k.x;f.b.vy=a.ball.k.y;f.p[a.kicker].cd=6;}
       auto z=chooseMotion(s,f,a,Catch{a.ball.who,a.ball.t,a.ball.q,0.},*this);
       arc::Track tr(s,a);int budget=75;
       bool ok=true;
       for(int h=0;h<3&&ok;++h){
          Frame leaf{};auto q=arc::trial(s,a,z,tr,h,budget,&leaf);
          if(q.actor<0||q.goal||q.ready||q.room<finale::c[14]||allowance::used(6600)){ok=false;break;}
          Path path(leaf);Shot next;
          for(int gy=3100;gy<=4900;gy+=300)
             rateShot(leaf,path,impulse(V{12000.,double(gy)}-leaf.b.pos()),next);
          if(!next.t||next.guaranteed<finale::c[14]||leaf.left-next.t<2)ok=false;
       }
       if(ok)win=alternative;
    }
}

if(finale::live&&!kite::quiet&&evaluated>=2&&s.left>=5){
 int alt=-1;double best=-1e20;
 for(int j=0;j<evaluated;j++)if(j!=win&&!Shortlist::same(menu[j],menu[win])){
    auto&r=menu[j];if(r.ball.t>s.left)continue;
    if(r.ball.k.x==menu[win].ball.k.x&&r.ball.k.y==menu[win].ball.k.y&&r.run==menu[win].run)continue;
    double price=scores[j]+(r.intent==Intent::Shot?18.:0.)+(r.intent==Intent::Pass?6.:0.);
    if(price>best){best=price;alt=j;}
 }
 if(alt>=0){
    alignas(32)float row[80];std::copy_n(cards[win],40,row);std::copy_n(cards[alt],40,row+40);
    if(choice::revise(row))win=alt;
 }
}
if(top.more.live&&evaluated>1&&menu[win].intent!=Intent::Shot){
    bool ko=closing::opening(s);
    
    int weight=ko?180:115;
    if(weight>0){
        double best=-1.e10;
        int take=win;
        for(int j=0;j<evaluated;j++){
            auto &a=menu[j];
            if(j!=win&&(a.intent==Intent::Shot||toll[j]>toll[win]+8.||a.ball.full<0.||a.slack<0.))continue;
            alignas(32)float pred[8];
            if(ko)startNet::infer(cards[j],pred);else finishNet::infer(cards[j],pred);
            double merit=pred[0]*weight+.35*clip(scores[j]-scores[win],-80.,15.);
            if(j==win)merit+=ko?12:3;
            if(merit>best){best=merit;take=j;}
        }
        win=take;
    }

}
if(shot166::judge(s,menu[win],*this,top))return menu[win];
if(attackPolicy::active&&!kite::orbit)attackPolicy::capture(s,menu,evaluated,win,scores,toll,cards);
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
namespace finishGuard{
// Re-evaluate a planned clearance or coast through the end of the match.
// Prefer a clean path to the whistle, then maximize uncontested travel.
inline void secure(const Frame&s,const Path&path,Route&r){
    if(s.scoreDiff<0||s.left>H||s.b.x+trajectory.distance[800][s.left]>12000||r.intent==Intent::Shot)return;
    Ball b=s.b;
    if(r.kicks()){b.vx=r.ball.k.x;b.vy=r.ball.k.y;}
    if(b.vx>=0)return;
    bool own=false;
    for(int h=1;h<=s.left;h++){int end=ballStep(b);if(end){own=end<0;break;}}
    if(!own||allowance::used(6840))return;
    int u=available(s.p[0],s.b)?0:1;
    danger::Map map(s,path);
    for(int j=0;j<=28;j+=2)for(int sign:{-1,1}){
        auto k=impulse(tab.dir[(128+j*sign)%128],800.);
        Ball z{s.b.x,s.b.y,k.x,k.y},next{};
        danger::Review test;bool safe=true;
        for(int h=1;h<=s.left;h++){
            V pre=z.pos()+V{double(z.vx),double(z.vy)};
            unsigned wall=0;
            if(ballStep(z,&wall)||wall){safe=false;break;}
            if(h==1)next=z;
            test.visit(map,h,pre,true);
            if(test.hard<=30.){safe=false;break;}
            for(int p=0;p<2;p++)if(norm(path.center[p][h]-pre)<tab.radius[h]+540.)safe=false;
            if(!safe)break;
        }
        if(!safe)continue;
        Route a;a.intent=Intent::Pass;a.kicker=u;a.ball.k=k;a.ball.who=u;
        a.ball.t=s.left;a.ball.full=a.ball.lag=test.hard;a.ball.q=z.pos();a.next=next;
        r=a;return;
    }
    // A shot is already travelling into our goal. If no path is safe to the whistle,
    // buy the longest uncontested flight away from goal without hitting our own player.
    double best=-1.e9;
    for(int j=-31;j<=31;j++){
        auto k=impulse(tab.dir[(128+j)%128],800.);
        Ball z{s.b.x,s.b.y,k.x,k.y},next{};
        double score=0.;int h=1;
        for(;h<=std::min(s.left,7);h++){
            unsigned wall=0;
            if(ballStep(z,&wall)||wall)break;
            if(h==1)next=z;
            double gap=1.e5;
            for(int p=0;p<4;p++)
                gap=std::min(gap,norm(path.center[p][h]-z.pos())-tab.radius[h]-(p<2?451.:501.));
            if(gap<0)break;
            score+=1000.+std::min(300.,gap);
        }
        if(h<=1)continue;
        score+=.25*k.x;
        if(score>best){
            best=score;
            Route a;a.intent=Intent::Pass;a.kicker=a.ball.who=u;a.ball.k=k;
            a.ball.t=1;a.ball.q=next.pos();a.next=next;r=a;
        }
    }
}
}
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
    int sources=0,protectedShot=0;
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
inline void relation(const float*x,float*out,bool early=false){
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
    if(early)return;
}
inline bool omit(int j){return (j>=52&&j<55)||j==57||(j>=66&&j<69)||j==85||j==86||(j>=90&&j<94);}
static const Tensor<168,32> piece235_0(U"򳤙􋷐󧉋󩇖󀮼𽫞󍧂򀂽񥖞𫴚󏨳󫗃𫏨񀝝񍼵􃬼򇽇􋵩񾾛󦅢𧏗񲼊󍁹𳆾𡲺󻷪򖧋󡔆񥏝񽱒󎠖񆖽󜏉󫵸󎈛󨰁񄯖􍄬񍞿񷬼󠘟󻴺񉳻󯲩𔯕򒜑󍛠񼮽󗶖󛶗򭅓󽍣򘎲򁮽񋯫󉰻􂟖򃭻󔢳󄐻򟎴󍍰񋭈򎜻􈔘𓬿򐜳󂍡򜎴񇂕񋑻󏬻󪠘󃬉􃝳󖭈𛏌󽦍񌵁􈐻󝻘򃲤󆪣󆞲񗏌񁚤񋂏򲴻񔒘𓬃󱜃󇩇򣏁󩛊񋭪𩐻󹞥󣯪򶤳󌷰􉎰񐥕񋻽󠬼󷂁󜍚󯇰􁇭𑁏𮨅􊁍񰷵􁀰򢷰𠄪򐢫𯳃񑔾򑄎󸄓𜖱񀦁𒿞𨄗󜟰󰠆𦟻񈅿𷃰󬘉󹺡򀔋󩠑󿔆􇀽񟫽𐈡񻳭􏏜󲞱𒃟񰏽𕿿򿛼𓀟򰠂􏁏􀀀􏿯刞𘂀🿸􅂯󿛁𥊏񒘇􃼁𞳵🾐󠄜𐺟􏳼􍃜򂓶𖊀𒔇𒿐񀃼􊁠򿫭􅃟󰀈𐀐📿􊀠𱀓􏿰🻫𛿰򿗴􈏯󿋸𓷟𠈘􈽏򰷾𪿯򠀂𱃿񰈈􃇏󰄋󹽀񄟷󾂐񏯪󿀐𠗺𔿱򀌁𒃡񰻯􎁿򁤅𓆮𡠉񀼀򼈄𐁌񀋼𢀐򐀚𑼠𐼰􀄏󠘥󮋠񁄁󽽾򠛲𘉮𑴛󶻏刉𐇯󍴁𴴍󰈇􂩾񏘏𘿱񋴜􁻟񠋛𴅡򿛵􊻐񜼀𓀂󑣸𲿮󠀨󸃒󟰣𔄾􎇑􌾱򁗵𘆠񰛸󷀮񁇱𠽣񏸏𬹀𐼌􉁎򿤈𗵏򎻹𘀿򿯿𜿟񰌂𡼎򯣮􎼁񠌌𛿱򁫛񃂮񯰕𥾑򟠘􈃰񿬯􋺀󂑤󡉯􀠟𰼞󰻼󴄒𑏫􊈐񏀉􅾟𿯾􏶠𞻼􍻟󞰂𖬮󮏹𧆿𯌣𞁁秫􆼲󿗷𚻐𿘀🁀𒰘𦂯񿫢񅁳򂗡𞶰񃜭􍯾󐳶𢇟󾜃􅁯󀇍􍉝񀰉󕼀󰠤󜾮򯜒𣆟󰯶􏁰𿴃🿯򿤁𓾮񁤐𐿰󱗃𔾯򰃼𜁯񱀄𒾟𿠅􏀠񰃹刟􀜐𘿿􏸀𘼠񏌢󶸢󡄅𡀎򞷘􁁐񠤍𒀏򾨀𐻾򎴄𔽮𐄁󬃯򰌍􊂐𠋭𕿐𯸈𐁀🰁𐿿􏃾􌀀񐨅􂀀𰛻􋿟􏠀􎾯􏣾􋁐𠏾􏀐񠃼􆾠򰄄􇾯򰋻𜈀󎳹􃶠𰋖𔆐􎤄􉀠𰄋𑁏󐔐􏄰𯘔􎹭򞷟𫿐񎗽􆁿𰯺𮿲򏼂􋿐񏴎𳇯󰃾𳃀񿗖􆁯񾓄𵿁񿇿󣼀񿧻􎄠𾟽󿹱񱃼􄺝򝛫􋁀🧻􉀏򿿶𗿐𐄎􎀰𐬀𙀏򠄀􂿰𠌅𚾐𐧟𗮠𾴟𔼫򬜉𔧀񐸀􌿿򯴔񡳤񐋏󫊞󠇕􌾿򿜏􏽟􀓱􌿀𯴁􎀏􏼁𐀐􀬆𑿿񠯻􏁍񠃴𐂾򁧵󩉍򞷳𻁿򰈐􌽟􀤤󗁟󟻨󾷯󟐑𚽣򎠅󥿏𿬉􂀿󀠔􏿐𐷿􎎾􍰄􊀏񐴑𐁠򐗝􋼢񿳏􅸐񿏻𔽐𐏽􋀰󳋘񳁯񯈐󵿡󐓸󫃁򲣦􀷿򱕋􂶠񠨁󜁯󏴂🇐򰋼񩿁񰢾𔿐𠫾𒽿򠀆􉿿󯘃𐀏󠈀􎾿󡀅􏿯򿛽𒾟򱋲𙵯񁓿𠾯𲴏􇿰🴊𒿰򿧵𓿰񀴊􏉯񀘄𓿠񰋻𔀀𩐊𔿀򯷿𐿰𐄀􎽐򿓾𐿑𿔃􏸞𽏷𮺠􍰐𬫠󬠛􊅿򞏘󢼝򏧸􎿮􀿞󢵴񏰚􌂀񑻍𓺿򏸬𒃠򮴃𒁠򯻶𖅞񯸃𵃱󀧻􌂠򡜆𩹰򿯻𗇯𢤂􎀏󠔊𐁭󏛳𛄰󏫥􉂎񿧞􁃏󰴉𢄏􀛸􆼀񏼏𒽀🳠𶷟󾜐󯀟󁀆𕂏󐋹􍁏󏈆𓿀򠇾𐾐𰐁𐄰󏘁􎿀􀧿􉱟𱄎𙇟􏋸𣲿󿣑􏺿󿬃􍿑𰐟󴁀󳐕𙿝򠜁𐁠𰣱􏿯񾿹􏿀𐀀􋀐𐇿𡿯󀀀𔽠񯬇󄌁񠌫𪅬󯂊󻶑󎟵𱿑򞻎󼵳򴍰𔦸󎲱􋔰򠤆𯁏􍀃𝿭󠄂𘂏𐀠􎄯󁓵𓾟񐃼𚅀񠧫􈀢🗿𻽡􂒱𝁑򰋻𒁐𡯿󻿁󓻾􍿰𳨌􂵀񲈋󥁎񀨔󋉰􀐺𐹰𑛽𔀏􊯻􎿍񿡐󿀡񭣺𗽏󰋰􎂝򾄨𘿠𿠁𤀀񯳳󭻼刟𛿌򿯶􎁐񏯼𐁀🼆􍀟󰃾𒀏򀄁𐽠󿧷𒿟򏇷􍿿򁘍󢈮󾯷𜱰󠻴𠽰𰀯𓷠𢾿􅽐𠀆󡱰񁌊𝅘𝅥𝅰𐃭𴃠𢔉􁁱񿼁𐿠𐳿󬍑򰃼󸁮􀼃𛁯􏣻𖀿򏼆𛁯󯤇􎿠𐤁􍿠񀯲􉀰񏧲􊿰󞨐󸁮򑛍𲷠򿪸􈓯󠈂󿿟񠔄􂌯𿫬𝁭󐠞􉀯󿠄􇁐𯯾􍿿􀇾𔿠򏸆𐿠񰟵𒿿刘𓀏󐛻𘀐񠇻𕿐񏴁𐀏􀋺𒀯􏨇􊽠𠌆𚀀񠨇􏁟򯜄𔿀򯜄𙀰񯴃𑀀𠐀𗽿󐨂𔾐󐘅􊀡󞰦𫄼󡳒񌃁󀋪𒇐𽐅𓀠򣓤󥁿𡣭󷀂񰨔󶇲𒃋𮵓󠰚􌺰𱜀󤁠񯳿񊹝񀏶𭸾􀀥􌀏󰬃𗁀񿘋𘀰刃𓿯􀄅𐁯󀀄􏁀𐃷􍁬𯄖􀉂򑄔񄈠𱤌𑿀󀘕􊃞󯯋𑻟􏜗𕀞񰋖𝻑󀴔􂁱򁛹􂽠񠄏𐂿󟨈󿹠򎻿􊁟򽸊􋲡񯠉󹻍񰧰񇁿􎨤􎀿񐣿󴃀󍴄󾿐𿤉󢋟󎠎􈽟𐇨𧂣񡄋􉃐𾷿􈀯򀧴􄾿񠌗𑾽񒟬􃯓򁳦𖕜򇿫􂄑𯀃𗼰𐋳󫼾񮜃𐁴񲀈󨽼򞤦񎂀󣻓񆸋𐛿􏁐񝼐𒂟𬤂󸍟􁸃🄮򼳻𐅣򰌌􁼓𮸷񈂾򟄄􄺏󠘅󰉂𯜀􊽍𡬑󘼡𱠋􋾝񱏲񄌰𰠘􅀠𮄂𤀁򀗟󾁰𮸔󰾟󰟺𑂏򯴀􏀟󀘇𔁟󰌂􏀯􀄂􇂠򟿺􌂏򏬉𖾯򟼅𕽿󏘀𗾿󿫾􍿯􏻽𑁏󀓽􎁟󀄂𕽏򠏾􅿰񏛿􆿐񠀃􋿰񯸇𐁏􏰂𗽠𰋹􏀏󀰇𹔐񱓗󶶐񭬰𭊀򠯿𓈐񮟽򑾰񬄀𭹻􀤂𺻠򒩇󡷭򀗤𤐮򲨝􇈟󾣵񁿀󆯄𤄱󭋝󬼃񀷾󳺯󟣻🈬𱷰􋸰𽸀􊿟򏸡𜿁򐃽𠅟󯨌􀾱󋸑𧺐񽠑󇂠򏔃􇀀🳦𓂞񑨱󺽿􀘦􊺾񮰐񇸭󮓚󚇑󑇧󰀡󠏛􋻯󏼌􇭏򯤎󸂀󛡉𠺞󻿲􏀀󞯶𝽯򰗬𐀀񿜁􎄳𿧺𒂓𡠂􉅃󐨧𗁯򀷧𕀯󢴏󳂿󒃔𖀑򫜍𴀁󀳶𕼐񣀵󳂏񿬏􌼁𰳾𹈮𰰁𼲰󀠟󗋯򐘍𷺱򟃿󟱀󼈉𡊏󟥿𠄭𡗴󐀍񏿭􎾚񲏋󥾱󋠻𓀭𰿟􀆠󐇸󸷟󄃾󼺠򀋠𑃰𿮰񥆟󰜑󟏏􀋹􈾯𮻮􉽡񯖽󪀃񀬌􏁠񏤆𓌿򁋿􂃂򠣽􈀟򰫟𹷟򏰔􀺫򐋙𖾰𯟸󸿰󰣳󼿳񠌈󡀏𯋷𑿯󿸀􊿏񯴄􋿯􀀀𑀏󐄀􇾰𠀀𐿏󰐂󵹝󞴴󾌰򟛲𣻯𭷼𦿳򯈞􋿃񁏆𓯑򈫬􋶎󏔉𛈍󰧴𞻯󿣸󹿰󀈃􊻠𿿵𡻠𐨑𐹰𮳵􌁠񐜎𐾿󰌆𝀎􏸃􏽐🸀𛽏򠈂𒂏񿰂𒿀򏣷􌾀񠈅􏁠񏷾𒾰𰨂𐀯򠨄𙿰𰏽􏿟󟼀𘂏򰃹􏂐򀜀􌿠𿼁𑀀𰀄􁾏􀀁􍀐񀓾󫺀󾤊𐂠𿿻𲄠򿻿𙀡𯷼􏀱񟨜􌁏󯘇𒃐򰈆𒿐𐀉𛀀󏳼🿰񐃺𐀰🛿􏾟􏻶􍿟򠏹𺎐򟧠󥻏󎰢𠅠󠌄𐶰򎸄🮿򠧺𪈞򞐄󣾯󠈂􈁀򠏹􎾠𯼉𓿠🟿􋀟󠏷𓀀𐔄𗀟򿠂𐂠𠇸𑂟񠘀𕁠𐃿𓀯󏴂𜽯򰇺􍂀񀀇􊾰򟗽􎂀𰣸𓀐🴀𔀀񟼄􏀰񟬄𑿟򐇼􋽠刅􍽿󟳻𘁯󰗾􇿰🸀𐾯󯸈𘿀𐏼𕾰𐛽󸂕𮗱𣱕񞥁𡁿𐔂􏽠񾤍󨎞𯄃𒐞𐀢򭻢󾇴󟵯󰷠񞻯󟬁𗾠򑰈󞀴𰷔𞿿񧼿󓁏󿰕􋆭𮋿𕼒󁇭􍾐񿬂𘁝𐈱𥵏򀏹񝌽񰫯􍅮񑃗󪁿󿸴𘺐񟀌􊁰󰣏𖋢񼸁𔀖򔋅𜼎󡇭􎆁񻜎󤾠󛐆􋻱󿷁􍅐񍱢𪇠𰬉󃅞󭣽􅆍򰛶􊼯󝌈𘿿󀨹𑉐𮤃𐾱񟷹􎼿󟫱􋁐󤼮󐫧𡪲񞼵񐡇𤸿󎠂𔁡񅷙񹾒󎜟𱻽𸄆􂻁󀋱𡼰򓠉󳌏󐠂𲀢񿓿𿇻󯦁􉨰򯰄𐉯򠓒󮂀򮄵𕂀񏈂􌀡񐓑𑌰񎼄𑾤򣇖𒼎󰧻񁵾񰣳𝂲򀄇􁁐񏸁𖹰򐼥󾽐🐲𜼀󛳟󷻟񀨖𫽟򞋱󹻮󐳹􏌀񿫽󵋽󑫺󼻢񀨛󹈟􍪼󴈾􀤊𑇲񮴸󿷯󢔍𐿏󿘡񩀏󠄒𩽀󠨂򀶏񽈒𽙏񃈎𱑑𻇹􀃎񿨇𷆂򯤐𪘍􏩝󀾭񡐂𓺀󯿖񗇎񞗛򌀎黹𙅏𛸱𓼼򩷴􂈁󤋧񖁂򱨕񒶾񜄳𗂝񠏭𒷀񁁝񊊰󐋶񀺾򄓮󹾌𑼄􉁡𨔏󪻞􀫩𑍐񽠀𜅓򁐆𔇠񛰂𽲏𫰫𡍰󟛡𝄃󿓾􌿠񟈂𭁞𲇿󨀉񠧠𻃍򳜅𧠞𰠫𿆝񢌏𕆏􌰀񒂒򿰙􌀮񏣚𴨠񮷼𜊒񰘰󪾯𢆝𔂑󾼅𢀢󐠄𑳟򠗹𛂽񜻱􎃞񿐐𱉁𠏳􆂐򠫿􉁡󀓷𖃰🧽󤽠󁀄􀿰󍥔􇆝𾫎񒆤𲂸󭅑󠯔𐅀𫳼𸿟󧼇񎂭񰘁񞷬󁴽𞸀𿼃󓽐𝓵𝹏􎈃𯾝󴰗󾿟𐭆􅄮򎏈𤽞󮐰􌌌󽫮󶾏􊘃𚀎󏼌𨆠𞛞𰊮刈􉁏񓟫𨀯􍵬󹊐򡠁𣀽𐌷􊸏󽯶􇾮􀕂𑯺񽇪񅿍񒐋𝀮󺛥󸀁򏴘􌺰򏇘𸌯󝃆􁱐𡘩񌁻򲕆􆃑𓰛𽏂򿧼𒈰񠄅𒧏򮌂𬇻󲧱񚻑𠷻𖼱𐜌𥽎򐴁􈿟󡟽􄁯񌧳𪿟𿿑􅿐􍻳𛾏󏫼􇀭󞳯􌂠񀏾􍀿򟻸􇹯󀇻󶾮򰇶񆇐񲻕󭍁򯏖󼯽󀯲𨿢񐇨𓋽𓈩𑷬󾛔𐄯򀇿󏏡򾧳󻆁񣴀𡿿󐄃􏽰򠐎󴾟󰸄􃆿󲴺󵿟򑏣󠿽񬛀􅹡󑀥􎶰񮧽𚉭򁋾𤴃򟃲󷿯򁐉󛺲񟠚󲀯󰈃𒀏􁔃􋀟򏤄𨀀񟋼􅾠򍃲󿷲񀣦󱀜􎧹𢼏񎴂󬿡󯯧󲱜𿟭􁉟񡏑𙃡𑯹𑿀󮏰􍄀򍷾𤀏򿨚𐁞𑛳􉴯񰐀𒽻񠈟󺾟󢓾𳁟񁌊𝿾󐄈𐼿󿯕􏽟󀌗𑿀󱟮􍵮񰘒𞀎􍬆𮀛񿘉𐃟󠇻𓮑򁰀𔁝񐓼𞆁񭠄󳷲񐷻𔿡󮯺􍽯􏴏􂿱񮐮񻀃񁛾𬀠񏌪󺹄𔀋𛼴򲓤𢊿񏸀𶽲񐟱󶺍􏻭𒩞󞯳󬃜􋜨񞃰󴔾𘺟󡓱󪁁򯰒𔅹󠋤􅵣􏷩𑊁𐫠𚵰򲄐𗂏𡴋󵽯󏿣􍿯򰃲𡄯󾼘󼂏򠦰󯿃󰋴󺀑򍻃󰺁񏳽𐈀񐌊󻳤񮐄󣲿􏻶𵿞򽜝󫳐򟨃󎃯񯗒𕁀𭰃𒃀􃄌𥾮򾸬🈀򰠉𕂐󏋸𤅟𞛩𛾟󎻾𛿐񟻾𔽐񟣺󿁍򟠡󻁏􏫿𐈰񏨓􀼟󠄁𕀏񠌀𒿍񿳿􏀮󏋢􏁽񰈝𓼢񁧺𞱭񡳻􇁏󀌉𙾟􏼅񧺠񢿯󿷾󐀆𕉠􁰄𣾎񓰟񇂀񯰒􏋏򰌃􉪡񁈇𙵛񳋵󰾠򝐋􋳟񿟝𨮞􎻪􈇰𪓹􌀿􋘍󹿑񿗂𗽻󮳿󿃯󲄕􌃠򏜞𓃿򰀁𘿑𐓳􁆌󰏯􆀡󠐀󳽟񟻧󤭑򱃜𩵐𾼅𗀿񠠂􋻢񽄖􈸫񒳅𪽠񟰈􈹀񬫯󬲃𠳶󬁿󀇊𔁿󠉄󬳿򐯺񊶰󰛭􈾐񲠒󺂐񰿙𿀯󟸈􎸟󐴁󻼰񎫾􆈮󿗿𜼐񿟆󯂼󰜤󎭿򮸘𠈿􁯶󻂢򼄆󵁠󠱅𣀢󐇻􍽢񱃠𕆐󭬪􌃀񰐀󛿰𠇿󴿞򠋵𴻞񀐇󜉬󽳱𥯏󟇼􅈿󃐆𘀝󏼎𖂯򏶴𒀿𢀾󿀏񡱿𭸫󾳵𐼎񽼃򏾐򿽿𖴰𑖁𣐐񲣣􋼰󱬨𢹝󟰁󵂍󯗰𕇌󠯯𓱯򟟸𕾯񏯺񚆑󮴊󱂯񯋅󰁞򐨔􈂀𯷫􋺿􁤁󼀠󐗽󲿟󠯱𘾡򢠈􊻌🨅𛹚􀓣𛶿󡄀񆾠򀈍󿈐񀐂􌂠󯬉􄀀𜿯𬻀󯇩􈃠񏌀􋿲򀋷𖅀򮇖𓀠񟜊𐆽󠀀񉶭𰠂􌮞󛳸󗄯򿼌𗼿󏵖𐻐𡧳𥿏󟀓𗇑󒇳󓾠𞿽𐂀󐀊𒼰𐴀􌿮򀟾𨿎󞬂󿻰󌼇𜁰򾼜􇺞򿯴𓾠񏿽􉁑񎠇󔿠𐼑􉁞𐤔􎺘𩤰𖏲󾨘𛁐𞘃𧿍񯰞󱃣󀀕𺇍򟙌􊂰񡘁󹽁𮷷􆼐񰔅􀀑򏻡𖇍󰔌􏁲􂷸𛄏񐬀𹀾󀌉􀽟󀌂􎁀񟳽􍺰𱠅􂼠🤚􉽏󿧪𜼞𼏶𧿿򢇶􊁠񟬇𑁀𞴁𖽠󠜂􆄡񯈀𥸟􏳜􏼡𑴂𝂟񿷺􎻿󰷻􍀀󐜍􎿏񏴚􊼲𯟵𚯯󰬓𒽏򟫞􊃯󿷽𕿐刁󄅿🰃􄾐򰄙󨄎􀺑򑄑񀠝􋲠𯀀􇿰𯶁𐆑񞇷􎾂򱆁𒃳󰨒󤱻񿜈𸻮򋳾􏀮򯤂􍳰񁧶𻃿򃋹񌵏򰴼󼶰󯨢󿀰񒐠𑺱𰄆𒀯􏼀􌋏򝐆􄁂󏼇𜇷􄃃𮸷􂭢񅻲򇼑򑠐𷾁􅿁񸓤񺠓񣾗𺶅򎀜񪑡󐳎𓼼󑌢𦸠򐗾𜃠𐀅󺺵򯘪􄿏󰋾􂸐󴛙󽇼򆃗𹃡𝳾𒽮󐃙𙴱󿷮𐁂򍇴𥫐");
static const Tensor<32,16> piece235_1(U"򝷰򓹭񤼋󣁵񭏣󨮌񎊍򞶽𹢫򃺱𦨓󤅾򇏫󇝧񎸹򴜾󷼲𛴲񺫣򰚷򬏫𘺥󍚒񴈾󧹟𫷏񟀣󒲀򮎲򖒐񋺨𪘻񉎰򓯴򪞳󎲲񕎹𖖚񋗅𛐻񷫩󣮝𮚣󍯎򦎽󭶱񋴏񙄻󭼈󃯁񡦳󀟃𚄀򬀇𞽿򏈴𞄓𝠀򿻏򐟻􋊝𯻡🃠񯄇𗆑񁘵򑸮򱓿􈉑񄃿󑶡񁇻񍱳󬤂𸕜􍿤𗏐𢀐򷩟𫏾𙄦𤳲𤀒񀼅􂥢🨒󄱂󅛩󳲐󒼄󳄐􅀭𐹑𱗥󴾞򐳎𜄯𾏼𭎢򀳿𒈀󏸟𪺡񐐬𽄀𾄗𥸏𢣳𨼰𚫾𒠑򡜖􋿝󏤄󙾀񟳾𥁿򎈜󋱰🧓􁄀󐯽𚾾𽕁󟄝񂈹𸂜󌴸􇫂𢈎𘂿񐠇𥄲򳻟𛼮񁰦𯶝񰨎󺵂󐌒𭆟􂫽􈘎򞗉󤿒񚧂𜠞򱊔򼠔󘠽󵽸𤎽󑾍󑒁𭠒򕀠򏶿󺐔񂐣񲧱􅲱𢸰󲽠󿫫􄈏󃄎󕀷􌞯𒵲򍪯󔉈𪎤󁧐񿣾󕼋󯂻𙆯􏿵𓌓񌳹򢂒򟍧􌻛󢬭𤉒󞻮𜃯🿲𥉯🼉󻁘󒇜🋞􀬸󫼬󭨕񞷼󌗋񉂾񿷴󆈮򀈈󿍁󱻳𜇠𻸄𳃿󣄣𮹾󱤈󱂝򰺣󌽷񾤪򑠒󷿰򑠝񐰓􇿱񔾙􎸐򻮿􄀄𔞺𜁰𲿋𤾯򯼕򽀠𾧾򑀃򁄧𣾞򑗼𝀁󏗯𗳠񫳳󉉽󓳚󗏑𜻚󏻔𽜌󢋟󂜌𐲱񑈟􊃀𽣼𕅁񕤗𦇁򰰓􈉟򏤑");
static const Tensor<16,16> piece235_2(U"􈧰򣹳񋦫󱽨񸯾󷀲󏐶󻈾󽖞𫻖󹋣󰷀𧯸𥆕񎡗򃞾𷟾𛸝󿹃󕚣𴯦򔡎񎢦񭂼񐷱񣻝󢣣󉥶򽎱𶦁񋆹񈴻􋵰𓲮𾴳󄊺󍎹򴂕񋮹񻠻𿶉򣮓􌁓󗓄򨎴񃚠񋪗􊬻󅹚𓮉󆸳򳊁𺫯򾌤🻖𠱐􏻇𗾁񜯃󝕢򲫸𫗂򭟸𫂒񆳼󘨁󧷯񢟤𤉎񰯳򋒻󘟩𕷢󟘡򑁺󝔖򑀛󓳙񒭐󫸎󺧀󮴍𛬍񱇣󲳲񻛻󶇝󨄟󴆏󯗽𒦡񡠆􇳐🷍𑾿񁒵𰶼􌔵󝉻򓝘򯟻򒑱񠟺񪆌񲲒򇼯􃈒򌠯🎯𐾎󛖡򐟋􏱝񬏣𗯲𻷲𷮝񾦷󈰫򻺬񇬻𾘈􏿨񢈣𸾐򖴩񗂲󶣘񗭯𨑃򑿢􄈂􎁪򂜉𥒍񫂩򑽘񂨱􎏑󌬵𢅂𺯙򑚯𴳫􇻰񂷢󷁠񸼆򏶢򒮁󩰻񯶢񔮪񼀀");
static const Tensor<350,48> layer404_3(U"񹯳󫴲󙑓󣽤򝯕񿆿󉹲򕒽򋫒󓹴򊟃󣖄򗯟򴴐񎭝񞶽󒅹𳶰󚸣󡧸󜮬񉕝񌺟񌦽𬁀򃺍󕆃󸸾󴏘𼲬󍢋󉮽򹞬󫰟𠱃󯻭𓯂񃴣󍄯𖂼񩎹𻴼񥞳󩙐񳮍񡖑󌄳󕬾񦎔𳸀󘮃󕎏򟮳񆌯󎆽򛰽𗘻􃴿򏢃󮺄𼏪󬖐񎃄򌰽𑡲󓹿񡭓󯈗󂏛𒷂񌖏𑴻򎶈񓧩񀠫󯡠񥏩񬒐񋋺𑠼򘓨񳮯򦰳󁚳𡏍򡲂񋁻󝄻񀣏󳯛򺑳󏎨􊎻𻦼񋃧񩄻󡽛򓬼񛾃󏊇򖎳𩇑񋛤򀰼򠏂􃯚󩬃󏥢󲎶񂜚񌾓򮈻񍡓񳭫򩂓󛵥󐎴񠏞񋥜󋀻񨮡󓮇򈀳󖧰񭎹𫄡񋁀򲌻򥯙򃬌󂹓󊶵񩎱􊛚񋆀񹌻򥼧򳭞򚎃󊟡񫎻󓛅񋋻𴤻񏨂􃯖򨐳󊓼񂎺󏿺񋝔򛸻򿉄󣳍􎌀񎷍𚅾񏻦􌃿󡔊𙠟󀻨󱷟򐧰􅆯󮫟􄈰􁯫󷸝񮨂𿻠򜌎𜼾🨏󽡎􏷷󱅠񠯹􃿰񀂠𤸈򀯸𔽈񐧣􅀢񟌅􇾐򰘝󚾁𭗾𩚿򱨋􊿻𢣧󰻠򡴅𘫡􍋜𕺎􏗻𒷫򱓝􋍼򰻥񁍁񁤤𓽝𲃨𖆀󯼊󽉏򐧾􉾏󀓻𛾟񯬄􏿟󐗸𔁟􀇾𓀐𐫹󿾯󜻗􅁟򀇸𕼭򞿜󵅡𐤀􌁟𲌖𗶏򏄇􄅟򀋶𗇰𰋶𓀰򐔌􈻏󁰉𐄀򟳰𦂀𿻹􈄏򯔯󢻐󐤃􎁿󿼏􉿟󰃼􎀠𿫻𐂠𠏾􊁠𿬄𑂰🳸𐿀𠌃􊽿򠀃􉾠𐀂􊀐􏠊􈾠􏷰󍾯񐈈􂄎񁈮􌁏􏗶􉿑񏠟𗶺󭈇𖌠񿓲󡅐򏃮𗹯񰟿󭼾񡗼􈼏򎌍𓻀󠨇󚿀򀗼􏼏󰈃􃃓𱃼𿼯򡈕𜉐🨎􅌟򡓽𐷀񐗻𲾯񯬉𣍏򿨅𕀟񟼅󽁏󰃽󼾐𯳹𣀠󯫟𙁟񠈗𒽀𯼌􏅏񟇿𑇟󠷩𒍁򰼅􇃐񯼋󾽀򯟱𓀑𒧽􍽏򮗽𓼰𮫸󸃑򭧱𬻡󱫻𘼰𞼑􎾯🈤𕀑򰐒𔁠󠬋􋊏󿿹𐐯󀷵󾽯򮋻𢻿􎟰𠇏򰘄󵉏񀳽􉿯񟼚􈁞񮜄􉾞񎀆􏂿򠜅􌀟󰛧􄾠񀿯𐂏󀋾􎅰򟧳𤀿󏯹🶿򯴆􊀱🨃􊃿󝰂􈿐󟜁􍁑𠜁𕿰󟬁𑽯񏻷𜺀󐃱𘂑𠓾𞄁𐗫􈾯􀼇􏁟򰯨􌽠񐇿𞀰򐧻𬻯򯰋𥾟񰌈􎿯󐌨𑼿󠗴𚾯􁃤𤾠񰧼𖿿󽷵􎂱񠿹􎁭򰣹􊀐򑗗􉁐򋳺􈂿􎜄𛅾󰘁􊿱󞜋񄀳𬐝󲁠𿔋􏉞􏼚􍼰񐸂𼇠񲀎𡅱𿳺𧼀񟻺􆀐𑇮𘿏򮗭􉽞󃻺󽆄򎨕𖿮񏸌𝿯򐯭𻿝򀌈􌺏󏧨􀃟󠓷􅁯򿬛􏄟󿀐􈂐򰯾𘁿􏰂𚷿򿰁􃿟󐴂🽞񱴋󨀑􏫬􎀁񏨇𔀞򯻻􍂁񯼐𨾠𯼁𗃮󟯴􊉐🔧􋾐𠄂𐀏􏟼𗿿󰠀􍿟򰗼􌿟刔􎀯􀀄􉀏🧱􍿿󯻿𐽟򟯸􈄠🫿􏁟􍀙𑹎󯿴𞻿򏇯􏃿򝋦𕿿򏳶􎾀񞈌𛉡򏗷𓃡򏸠𔼯򰫮󝃀󀃺􍁠񐃯𒀀󿼂􊀰𿷿􏂟󿻿𔀐𰄂𓀠񏛽􍿏󠘁𓿏񿰁𒿟򰛾𐿟󐈄􍀠刃􍀠𠃽􎀏刚􌿠𰃽􎿯󿼩􎺾󎟽􄆠񯰋􋃠󯸑󼾏񟼉􎀿򏤁󝾐񰗸𖻿󠀁􅀲󐬀𓽐򠛶𒺰񠓿񞹱󠸅􆶯򢏖󻍏񭔨𔿠𿤀􊻰񭫮𔁑海𔁮󯷷􂂏󰓯􏾰𰐃𗿁𠓬𗀰򿼍􊼯򯔉𚺝򐃻􏀀􍌟𓅀񍗄𚋬򱘁􊻟󠻠󽾾񝠃󺂞񳈋𣷏򏔙𪎠𱋺𘿯🻃󫀯󐔈𒃏􏸏𗿟񐌄􎀏󰋽𕃯󯸅􋃀񟳶𔿠񎼉􇂐񐤎𕂓🳿􍄯󯬂􉀐񐣭󽽭󏨄􂄁􍟽􉽑🨛󻼿󠈙𕁠񠣰𓃠𿛻𘻑򮐈𚀎񟧿󾹟𐴁𒿿򠀁􍿿򰃿􏀀𰓺𒀀刎𑀰🼁𑀑𠌄𓾿󿷻𓀀󏸄𖀀񐘇􏿏􀯻󦋏󁓰􄵿򯷾󰼠񟔃􅁀𐈓𐁀𠋺𰁰񮤊􁀠󐔂􌼀􀌈􌼭򠗼𑻏򠫣𑿒񿘛𖷐𾨆􆿠􎋰􉿠𮻻𒄏򐨁𛁡򿣨🹞𿤋𢅐󡷚񅾡񠘃𖽠򯤑𣽾򞻽𘾿񯨋􏄏򏬈𠃠񐗻􎼰𑟼􈽠򾐇􂹿󮗹𛻁𡣽􍿑򏬭󫽲𡘃󭃐󂘝𛽑𑀶𨄀𽼦𖀯񰧙𝾿󢯻𝶿𿏯𜵿򰃭𾂟󐫮𓁀𠇿𔿿􀌉􎁠񿻯𚀞򀗾􎿁𯴂𒾰󀔐󹿯󏸅𚿟󐋵𕀰🤄𑂐𠳴𓅰𱃷𗄏򰃳𕿀򾠋𚆀򟻾𐁠򐐉𙀟񰄐􊀰񮷿􅼰򿴄󷆐񑈗􇁀񏫲􎿠񠋳𓁰񐜅𒁰🸀𐀟刚􋀐𯸀𑼯򯿻􌀰򰏴􂿯񰃺􌀯󠈥􉻀񰄱𤾌󟸚󧂀򐧩􊽏򐿤󺙰󏨘󵂑𡰰𓀀󱤀󪿯󮠀񈶵󴗽𦽡󑇷𘀐򠰕𚿱񀤈􍂰🣴􂂐򂍂􏁏򯜅􍷁𭿅󹹏􏠋󲀞񀃾𤅿񝳺𙁑򯟲𧿠󿬕𖿰󀟵󽀡󿈀𐻎󿰆􈼝𐐏󸁁򐛦𖿟񾟜𕄞󡻌􉀀𠜂󳂿󎔈𕅏񒣦𜽯󯳽􀂿󀯸󾁐񀣬􁃟򡻑󽽯𿇕𨆭􀰊󰹏𰇮𒾯􀗿𑼯󯷮􏾐򟸁𔿠񎜀𕾰𐣿𔀟󟛾𠻿󐀀􍾏񏿬􌀯򿣥􈾰򰈂𔆡򟯛🁒񱘀􁁰🜂􈃀򰈂􇹡𞬄􍶯󎜮񅃀񿏫􊁟󠔙𬻡𞰍𢿰񐋽𗁠𯿸􋿿򯿻􏾏򠇸􌿠𿤗􏀯󯸂𒾿􏼃􏁀𯳹𐁀𐀇􉽰𠋿󷁮󠰕󋋮󑻋𝂒󡴙􄿒򑃹𐽲󐜓𐸜𰋱󩀾񟣉𾮾򰣣𐈏󡭣𖀏򿸈􈄿󾠐􌺱󑀁𣂁򏋺񃾐𰓱𦿯􏨕𹂏񰃩󿁰򑠵𠱯󮼂􇁠𠣮𒼏󭿰𐃠􀬉󼃟򀬐𞂐񐔊􍀎󮷼􉿟󠟷𜿿򠛻𝀾񟠑𯾰򑏅𐅠𰀊𛿠𿼌𜄮𰐈􉺏񱳵􇹿󀈄𛄯󟴃𓹰򞳣􅼐𑘑􌀰򮣥𖿀􀸃􉿐񯫸𗁀򠼇𐾠򿇹󾃟򠋗􋾯󮷱􉿀񀈁􏼐󐇥𘀏󀗿𜁿􁓰􎽰򀋺􍿯󀓿􌁟󏴃𒿐񯴊􋿯􏨂􍁐񯜂𓀀𰌁𓁐𯸇􎿠񐔀𓿯򠧿􌀀𱏹􊅟򢏻𖾎𐀑𝿾󠯾􊅰򐜋𚂰󠀊𡁯󯃴􍿀𐓹𜽠𐛾􌳎󐣶𓃯󱬝􏁞𠏛󹄠񏐍􁻠򀰉𕀀𡔋𞀟􏀅𜁯󁋼𑀯󟻽𡾏򐃨􍽰🻼􍁯􏴆􋿯󟰌𔀿􀈄􎁀𐓽𕾠𿯽𒄐𠤂𒁟󠠄􇁰頋𕀠󐇾𓁠񀇼􄿐󞈀󨅐󀧷󿺟𰏻􅂏򰏿􌂠񿰂􊀏񟧻􊁰񊧳􊺏򎸩𞿮򰇿𒽬󏄇􌁏􀯶𕀀򯳸􌾠􀧽𔁠򏤄𘿐񠐆􊼟򏧷𜾏󏠐􎀾󎧪𝀰𭸎󗆟򿈁𦁯𞧮󲄍򾴷󲾠𐴍𐽀󃣼󌀏󟼘𔼱񏗧󷽎򑣙𕂒𰈐􉌏񓟚𒌱𿄩𗍂󑠄𭴜􁋓􃽝񁐜𜶟񕓿𗂞򡴏󣆲񀳻񖹲􀷰􂃎󠇹𜍎󐧕𴻏򐔟𦾁𳠗󿶏򱨎𤮠򐋸󾹯򒏣𥼟󼏷𜹀𭫯𕽴񠴄󸼐򐰭󼃎𲯫􆂑󑿶𤑱񿣨􈆰󑒴𖁟򏟯𙆞񑣭􇰯򏷸𞄯񾃲񎽐􏇻𙀏򮄦󿾿򳜄􋺿񀄐𢻌𿈌􎾑􀷼𑀟򁌉󦵰󰆭𧌿󲌋󫸁񻴈𗃠򏠃󿁀񿻺􎃯󰏾𐃑񯷽􃂰񯸅𞁿򱇻􉁞󟟠􌿠򑔃𒹀򿳨𼿾򟷲􅁀񀌈𐀰񠠌􆀏󏟿𗿐𿴃𒿯󿟽􎂀󼷿􎁠𠈂􂁑򰣸􉁎𐃬􍾀􀐂􉿠𿯺􍀞򠠈􇀏񰤂􌾠񯟾𖁯򀋸􇾐𯇾􋼿󰧼𢽟󟧷𔿿󡐅􎿐򏠄􍀰󠏼󻸏􏜍􎂰񰈙󶾟򠧿􁁠񯿋􌆽򏤂􊃠񠟳𩿐񟟽󸆐𰗾󹁒𿣸󾿁𰗾􏇀󐔢𓁭𯸀󽻰𐫽󽂌󐇵󻸰򱇫𑃱񮰃𜂁𱯗𖄏󋳻𪀑񽤂𛄯񰃺𒿡𿜁𶃰󑔆𘀏𒰀􄿯􍯨𘁯𯰬􁻟񰇚󢽮𐐏􆻿󡨍􏽠𰘄𔿀𠐀𜀠􍰀𒿀𭻹𘂮򟸅𫆱󡟪􏺀𞨴􈿂󎬅򤀏󀇺𑷻􀈏􃽰🠗𓾿􏐉𐶟򀛻􌁿󟬏𝽯򎻜󿁏𑇭𗊂𿨃󿁡𯫼􊿐򁃺􇀢򠈈𕀁򠓷𡂞񐐧􁿠򰇢󽿐򿠔􌀀􃏶􌁿󞋻􋿰񀬃􄿟򀰉𗽻󑏿􏂀𾟿􌃀󰻾􈼮񁀆𒁑󿷷𛻀򐤀𐁱𿋿𛅠𾈋𗺢򲓼𠀰򀣬􁼀󡘌􆌿񮓲𜀑򑜆𗀿򟳻􈺾󠬃􏾀񾛽󸾏񐇹󾁱񿷿􂁡򟫷􋯲𥏌􊠐񠼲󶆐򱐴𯹾򛷽𕂮󒇺𪼱񢰝𜽾񡼑񛵜񻙺򏂠򈅊𿀠󀏵󻅐𰀑􂾡򍳽􀁮􀠋𨄮􏏻𰹯󞸆𖇁𝸃𘃰􀇪𳄞񿠑𑂁񟰘󶂠𰁈􊂀񀤅󝾂𞈔󸻱𱀗􍾰🛶􌁀򎯌􋼎󰸇𡴯󎠣􇂰􁛌𿁀񠳹􄿯𯌌𞂀򮄓𕁿򰘖􅀡򠄁􎿠񏟳􏽞󟰄𖼰󁟮𗼐򐻲􆆾󿛸𝀿򯧿􂃟􀃣􍁱򏫫􇼫򣬁󷀯󠜅􌂞󾟷󭀟𠤈􁽑򏣞􉆯񐸘󷰼򠈋𐻏񲃛𒽐𿸴🿕𠀪𖆀𳔆􏽰񃼁𑼋󹧲󱑱𽟑󡶯󀴇񵻱򱎯󭃎򟷾𖶀񿫪𒂻󿜇􍾟񿈂𕄿񟣿𮼐񏧺𑾐򽷷󞾰񎫼󺺰񮄉􏹰𲳾𒂐􏼌󾀽󿤂􂽠񟷨𔀰񀋼𫂿󮧮𚽠򐀾􆅿󞧙󽂯𰃫􈀯􏣮󼈰񿫻𘿱󐻽􎀀񴻮􉾰󀿳󸿝򠟶𑽁𐰅𘀟񯼄󠾟򿓧􋄠򯇳𘳠򲇓􇽰𐿿𱈿򭐎𛹐𱘃𞄟󎼆𴇿񰃾􍁀🰁􁀮󠤙𧀠🴀𧵞򱃸𗼯񱘇􉃀𒿿􏅠񀤋𓀠𿻽𕀀򯏺􋿐񠷺𕂰󍴃𒻑󀋷􏼡🄏𣾝􀄎𛿯󏻺🸡󀇓󻾿󟫼󾅟򿜀􄿞󯼅􊭰񐇹𦴑𜩄𩃑񕿧𒶑𲛰􋂞񏄒𬾰򏻼􅿁𿬋𒾯򰐀􋽰񯣱𖀀񠄂𐁠򯰌𓺭񿸅􍼯󏋶󾽿󯄐󹸏󠫹𦃟𠋱󎹰󔈛𣀏󐟣𖽡񒓾𛳱󠧷𙽃񏜄𼄁𾻵𪿡򁋢􁻳򡀜􄃐񿔆𛀰󞄂􍹏񿐀𜂏󯯿􈀏򮴌󝾐񀓫󥀝󓣸𞻞򭼜󿿑񿔐𕵍󰧷𚀰񿤀𗆟󟸀𘀠𐌀􋿐򟴀𕿀񐈀􋿐񏏼𭃠򿧼􌁱🠐𤃏򯬦𛁿𰜈𕳿񀎶󯄐򐿽􄴱򟌑􂀀󏸅𰦯񡸆𷿱󕃡񵹯񲧨􈀳𥃙𴦏򾘖󵇀򿋲𜂡򑷾􊀐򱋤𑅼񠜧󾀿󭷧􋿐񐣢𕁱񐌘𝽯󠧮􊶞󢓚𵄰󑃺􌿎򿬅󽃟󲷺𜽏򯨒󴿁󀏸𑼞󠋵𞃂򠣻𕽀𠬡􇀁񞟴𝅁񞈋𕾟󏧿𗾠𮰃𒃀𿳼𓀀񠇾􍿟󐏼􍀐𯸃𒿀򐜃􏁐򟸀𚾰🰄𘿰󐓼𐀯󒰄𒻌򯺿𚀽򏻦𗄿􎤍𙁏󑠃𝼱󯼄󷎑񴃻𥼿󀣰􈁎񏗼𱀿񰫱𐊐񟟛𮽽𠜘𖾿񐗼𒺞񿨄􃁏񱋻𤺀򡀤󺻠񯫽𒾰𿀀􍄡򀯪𝀟􏼀𑿯򰃹𒀿󰠃𑽐񀓾𒾰𐃾􎁀𿿬􏽏򿓿𑿏򀃹𗽯󠓱𓀏󟻽𢄓󟜏𡻑𾘓𖄱񏷭𗾰򎃬􎸞񟔈􄂝󰄆􊼮򏟱𗃯񏟲􆹰򆈚𓀀񟫿𕿯󰄁􊂰𰃺𐀠񐄀􌿟􀋽𓿐海𙀿󠋷􎀀𠐂𕂰񀌂𔽏󠈁𑺠񠟿􍺿󱏴􊽯󰣼𒁱󫓩􍽠򾳵𒆠𮷿🯞󰤃𞾎򾻷󬀒𰟟󂽏񰉚𗻠𠔸𔃭􎬁󴀠󠤝𗈽𞋵󼘀𾠄􏼀󝗃􎼀󁌐􆀠򰫣󽄯刋𐀂𠣜􍾑񏤅􂽏󝰅􌃀򐿽󢺯󟜝𖿿񡇽𓳂񠷧𛾀𝀈𓃟񐘔󭁀𾨂𩂜󿌆𚀀󟏶􃴀򀘆𡆝񬓡􊼳𰣰𑀏򰯱񂃾򟬩𓹞򽀖󿴀𐜀􎽏򠒶􍽀񿠓􌼐񞻸𗾍򎯱𦿀񠘇🽠򀫺􆂮񓿸𤂀󮄜𬺟񿄟𶐟󯇷􌻿񠻴𖷿𯰍𑽐𿧩𣍿󼴊𓾏򳫷𜾢󍸀󶻣򟨄𬆞󯬔󑾺򲄶𤵣𑋲􋸍𿴧󷺳񾧯􈄿𭛤󨄡󀋰󲏿刋𑁿󢛯􃷁򿴍􊉒򡗸󅅞򟰑􁀐𐫡󺽱𠓾񚽱򿻴󿸡񟗲𚂀񮌁􃽐󝬏􍿾🗰􀾁𐀅󷂰񯤓􏽿񟣿񋿠񯬂񅁠򟏹𖿏𠌇𓿱󍧠𕸄񠓳􏼁􏗑󾾠𠈆􊽱񅐗󿽲񿼆𐽰񀠅󶿟𱰊𞻟򟻡𐻠񠨎󻷞󟤄𡀐𐀈𑁞󏿯􇁞󐧵􇾂󟋩󮀞󀟾􎀠񐈄􌄐𯜉𐂟󰈂𕁰򀳾􌀐򀀄𓾐񞠊􈺐𰘆𤁠񠀂􌀐񰻽𢁠򠃿􌁐🬋􎾯󟰅𖿠򰧷􌿠🔂𝹀񿬀􋿠򿸬𘂏󲏺𥻱󏤃𽂱󟤀󾀰𰓩𒿠񠘂𒿐𐇾𐿟񀃯𔿟􀜂􏁠񏸕𘀯𑓾𒂰𠓸𖂿񯜉𜄠𠗽􌿟󰄀􄀟򿬇􏁏􏸁𔁏𠏾􎿿󰄁􋂠񠏺􉿿󰐍􎁾󁓮𐿠􀜏𑁿󐈂𖿀🨃􏀯󰔁𒿐𰄁􋁟􀄋􎿀𯻹𩁿󱄍𑿯🳸􊅐򿨄𝁰𐃽􋀀𐟿𓾰🰅𐿐򏨊𘁟󿻷􎿯󐼃𐀐񱼌𓽠􏳿𖾠󀠚𣁠𡸇𒁀񟼃𑿯󐀆𐀟򀃿􏀀刄􏿯󰄁𓿐🸃𓀰񀈍􏿯󿟼𞿰򰜄􊅠󰌀􎾠𠌇𔿠󰇶𔀀򀄃𕁀񐠋􍀀𠣻𓿿񰯠𛼞񏀄𖄰񰼂􋻰𠸏󳃀򰔀𑾐򟿼𙿟򿧺𘁟􀴈􆽿򿳶𔃍􀛼􏽯򡇷񂅱🼔􀇏򀤀𔉁񓴅􍻠񰌈󬀯򯬈𖁏🼃􊀏󭷽󽂏򏼎􍿀󠟷𩂰񜔰󿂏󿳾󿹏󯋱􈀁򏰇􈿐𱃼􋿯󏿹𗀐𐏽􌃏󟛿𒿐🗽􎾰󏟿􍅠򏨅􎽰𯀄􉂀󀨁𕿰𠀂𒀏򰇸𔾰񏴈𔀟󠇼𕿀򐄀𜁏󠋼􆊠􏘉𾀟􍿵􉀠񐫽􅁐񰟼𔀐𐈚􍁟󏿸􉽯􀤀𖿰򿯼􁿯􏐋􏁀𰗽𥾯򢠁𐼏􀐜𨂏򾨩𠾰񁘄𐿿񟴁𜁀𰌂􌁯􀤂𐿿🳽􎁯󟷽𖂟󐘈𝅯򐏬􏃰􀈂𛻡񠠊􍿏􀐀𓾯􎷼􎽱񯰆􍿯􏤂􉂟󏴀𑀀񀄈𑾰򰯵𐀯𯌅𕁎󠨀𫅠򏼇􏿀񁏾𐂰𿰁􁁐𰐂􎄏󟣳𔀀🷼􎿀𰔕􂂳񯬂􂀀𐀍𢿏򀳾𓿰񰌃􎄿󀟳𙾿󰘂𡄐󀬋𓾿򀛿𙾰𯃰𐹠󎗷󦿰𮼂𛾿󝯳𣽽󿈄􆀀򟤅􊁏󏴃𐀐󯠂𗽰򯷮𔀀񟰁􍀀𞼌𢾯𑤊𑶯𯐐󝾿򭰅𢈀𠗿􌀠񰏻󸿠񀏵􏀿󀀅􄿰󠋴𑀿򟤅𔾠򏷻󻆞􀇦􌼏򽃝𔾭󞼆􌿯󠐈𤾯򱣺𚁿򠓶𕀏򰛷𤾀񠄄􅾯󐛷𒿰򡸔􌾮򀇱𡷁񰔒􁿿񀏴𕀟󟄂𐀠𿨅𑀰񟰂𒾰񐜂𔿏󐼇𐿟􀤍􅹓🴅􉀠񐣗󺁍򿈇𪁑𰣾𑁰𠀄𑿿񏨅􋂿񏄃𐀠񐄂􆺿򰌁􈸀񟄋𤂏򞠊􁁮񮇶󺾀񰐂𝀿򿿶𖀟􀔀𤀏􀣽𕁐񀇴𑾿󐀂􌀯􀔎𔀏𲇾𑾐񿜋􀼟􏏳􌄠𰈈𖀏󯷽􆿀񟴈􍿰🯻􇿰񰯽刟󏼂𕿟򿐋𖾀񯷮𑽰󭿨𔀿򠘅𒀠񀴀𛂠𑄄𐅾󐓽𔿠񰔁𙀿𿰅􏿟󟬁􌿒񢰑𢽱󠀂𞉱󱈨𣅌刖𒂯􁤎􈆀񬣧𕼟𠴑􀂠𜯩𞂐𶏶􉀐񃤝🳏񑬌𕿀򐧮𢁾󃯧􎂀󐈋𓽠𰠊􋿯򿯿𘀀񠌂𘇀󰄂𔀀🸂𔂏򿄗𦼯󁤘𒅂󒔁𬊐󁗾𒃠񐄂𔿰𠋿𕀀𐇾𓀐񀈍𘀠𰫽􎿠𐋤𓾰񰷻􏁰𿇻𡀀󑈅􎾯򐄇􋾮󁌇󿀟񿴄􎾯󟣹𖀢􀇼􈾀󠋽𗁾𰤖𼃠񰤈𡀠񂛿𗄯󿬈𑂀𰠆𐿏󒟹𑿀𠧱􈃰􏜈𥿰󠜎󮿯󿴅🿐𱳿𝀟򟟼𨁓񠠉𪻮񯧵􍁰򟬆𓂰񀈃􎀰𐋹􆾠𠄁􏀀񀋽𗀏򟜅󵷰򯜅𧃏񱐂𛃎𯛓󶀿񐄆􎀰𐇸􁄠򠛯𐀟򟤃􋈏󟻼􍺯󿘂𕀯󲈉𡁟󿿯󿾐􃛸􌼏񿜀🿐🬡􊀟🻾󺽟􀤆􊸞񑔤􌂿󐔗𓽿󐓠􂁡򿰀􈹞􀃾𤇰𯘄𘼀𑇿𗁍𑔁􈁀𡗴􂀐򡌐󲾯򰔅𗃀򀋱𐀱񐌌𓼠򯯠􌽟𯷮􍈀򏌫𙿯􏸂󦄀𩬰𑹿󟘀􍿱𞛹􋽰򐈂󻾀񯯶􋿏󑔈𒃠񰏷􏽠𰀈􄆠创􎃯󲠄𘾮󰟫󼀡񐇩𔄠񮄇𙀀𲻸𓂐񏘉󺼾󿧾𚄮򰼛󽽞򍺙𽈿񿘃𒂲򏻰󸂣񯛨𖃽򾈋􈋿𾸉𞂟󐇵𒲐񟷶󽿐񜬃􇿯򭇳󴻟󿷶􃿠󰴒𘽀󿣶󫁏򟻽􋹾󐰝𦁠񠼘􋁰󮜧􎁏􀨑𑆠򾿸󶷏􎨖𭄰𿸀𕀠񀨀𒼯򰳺􅺡򏸠􇂭񾐄􏽢𰈃􍀏𿟳􈌀𯯞𓻐򒠐􎿿򟷓􇆯󟣾󸂰񑣽􉀟󀯶􏅡𯫽𐼐󟸄𛾯󯯹𙁠򐀦𐾂𠏽𣄑󑟼􌿯󀌅􍹠򲬌𜿱񁸚𤻏򐟾􂁿𿤋􇂐󋈂􋁡񏔂𳿽򾛿󭻰󐿛𸂝񱛿􈿐󰻶𐹰񐓸𑿐򏸃􌿐󡫻􏿠򐔀𖆐򟠍􏁰𿓧􈁟򞿿􋁠򑣻𘾡󟜀𑾀񰋾𘀯󠌉𗾟􀃻􎿿󐛺􍀀🤄􏿐񠀱𒀽󿇾𗂁𾇷𦂏󀬋𛿯򟟺𝿲𮻹􂻰򯯾𐿐򐟴􉾾󾸆𔿰򏼈𕻯񀏸𱹏󠧼􅅐񯏹𖾟𯼟𑀯󯬃𥃏􀳾􅷏􀘚󾁏񐰎𕀰򏿷𜁰񟔊􏀀򏧼𕾯򠀂𡁒𿳿𣂟󟼅􏾐񜀂􍷠񾜌􏄯𰃵𘿟񣿺􎁏򏘉󸿏󑜆𓽐񐀄𞆁񠷦󬽑𠷥􍁰񠏲𔄿񀰄􌃞񏿽󾀠񝻺𑯾򏴂􇾏񰄊𒴿󯯰􂿠𰻸𩀰򰇹􄽟򲔊𓀮󏤎𐀐򐄇􂂿򿰈􇷯򁄟􍼠񞻣􃁠𰗵􈼯󞻯􇄏󽿲􇁿񀠃𲀏񰳿􋂁񰬋􌻿𼣨󲄟󠜆𞂒񯷮􁿐񟸉𐃰𐀊􀀰񟻻𜾏񏨒􏻐򢜈𚾀񍄄𥾮򀤎𓈐񱘷𤄃񰐇󭂡𮘏󴅟𞗷󛀱񌷬𐼮񯰔􊱃𐳣􏊏𿔐􏶠𒓯򑼎󏐋𕀁񏤂𡿿򹀌󰠟򍠏𥠟󾏻󽏽𿃾󺽡󠃡𨽍󮘗򏁑򰜎𐷿𐌎􌾯󐃿􇀟󟏺􂉰񯼃􋋀򯧻􆇟󎧲𡺠𿔔𫁏󀓺󪾟󅟺󿀵󎿮𠘱񐌖󺂾񉯾𕻟򰋎󮆤򽩛򑰗𯟹􄲰򄳉󑒟󋷘񇄾򿠀󷣠񜨄􌀞񻼀𗽿񿻽𤀿򰓸𞿭򏰉􏿟󟯾𡾟󿷰𬇠񯴇𗃏򠔟􏺑𒠏𛀐𭿼􊶯𙻱񎻱񝯕𓉠򾬀񔠒񎔥񦼟􃇳𭼾󠧻񁻐🺁􄴑􏻦􄼚񌠙𕅿򄈔𗸓񑌍𠈢򀨆𷺲򐫬􀅣󌔖󺁫񉫧񼎖𗼃󮴮򡇩񉆱󫼒𓁐󎸴􆻿񰻽󱃠𯫼󹂱𱘅𤾌󎋬󼏐𾴊𜄐򹻪𽸿󐌀󢾟𡋬󿉀򾷺𘀀🛵𯼟򾀕􅁿􎗷𧸠𯿭𒅟󮃺𙿎󢤃𐸀򓫠􏅀􀘠󳏾󏌗󽲀𮄒􍀟񡋾𯽡𮬆􏁾󟌍𕿮󀘃𑼭򏰆􍀟󟸆󥿞򠠓􅃠𞜁𖶏󁷫𖀀񱤍𨽰󢈌􆳏󱄁􎼰򐃹񈺍󿐫󾾯󠻣񇁡􎏚𦿟󯓜􉂏򠌄𖹤󰼘􎇟񁣺􎀱񐇴󵃰򁫢𡹯􂣴􎀁񏄃􈼮􎷼􌿿񑠗🼯򏼒𡀽󀈗𞄟򯔨𓃾󐤠𢃰󟐋𙄏򂏷𝇭񾈃🅀񐛖𦂞񟥀𞅏𓐌􏿡󲄎񇂯𮘆󠼷􏀸󸄓𠌍𿽁󑬝🍠𠕆򻴏𯁯𦾻󠽪􈳏󃃶🅱󏤺􊍑񞘸󾄠𭜃􁁐񏤃🀀󞋾􋾟򏨆􋆽󮏰𗽟󿷾𧿎󏟲􆂐󐋼􏶰󳃴𑊡񏻂𙀟󟻵󙽰񿬂𐀿򰔀𙿯刊𚁿򐘄𔾰񠣾𚾰񿬙􎿐󏫭𠄯򐀅􅄐𐀀𔆞󠜐𡆠󿬻􅽏򢣽𫋯񐃱󺃟󒏼𐁽񭘅𑃯񾷻󾸐𿔳𠀐𾣽􇽀򰤄𞾯𐘆𕂟󠔓𖾱񑧠𐈿𠀍𑸯񯰉􈻰󟯰󨂐🰇𓼰񲟯𘄠򐈓𦿑򯔁񉿅񠀀󇽠󐬅􄣏󱕉󿀮񏼢􆁑񐇌􅹓󠇵𒷘𩫔󢳐򯃱􂗟𠤅𠀀𞀢󼾿󓨃􎼏𰌐𩻌򎸊􋽢񠳾􏀜󐣢󍰑􀟊𺁭󳀍󗵒򜧱𔁠񟟻󞂑򏟭𝌀𮤄𢂠򠫿󳃐𠴉𔁟󁛾󨿐󮷵𞀏񟜚􃼟񯧷󻁏󐨂𐀐🔍􈺰񯠓􈁰񿴈􎶰񏓷𖾰📿𐿠񟘂􁅏􀄂􎁏󐛧􋻠񠏵􏁐򐌄𓶐􀟻𖾟殻𖿐𐫨􌃠𰌁𓽿񿧽𛾐𰌀􊀐🣾𐂟󠠃𚀠򞸂𖿯򀘅󵀐𑯸􅂯򠫱􍀎󯌚𤁀񰻙𐁱丽𔅑򏼒𐁮􀼘𡼠񰗫󴀞󿴂􆀟񀀀𖄟񀈔𢼀𐠆􏁑򠻲𒾟񠗰􉿽򯷱􋉂𰟔𒅠􀷛􁾍􌬟𓁀񰸄𖅠󿔘𜂡񯼇􆆒񿠂󔶑򟣨𓽑𑐒񋂿󐿜􌽱𡤎𦽾򯸟𴯐򱀥􋂏󰿼􆊁𯫮𜆞񏾺󿇀󂳴𘿰򁠁􍂏񮨍󼇭􂀊󿾭򱼕󟁾򑄟𵃢󐜎􌶁񀄵𔼂􁠁􇆱𿤏􌇠󏼆𙍱򐓮􋁏󑄐𜁡򮟻񆾰􃣹𛾠򯈇􍁟񎇢𰿃򁷹󪿲򠀦𐼲񠂮󴾠񏌉𙃞򏼙􊽲􁔊􅀏🏬𨏮󒧖𠺱𯘌􌀠🟽𒆏𱼄🿱󟯰𢼍􏴂𗽡򠔒𓼠񯷿𖿀񀘃󿿱񯸆􊀿񐠉􄻰񯬣𣼟򋻒𝺱򏴒󾀣񰼅󇳮􁈅񸄴🀍򷅏򮴡𠌯󽻂򙆒򾨍󦿰񁧷􋄯󰸆𙾯񀃸𙁠򀬆𚊀񯷲𛿟򑻲🀮򲰄􍁎񠳠󿁱򿳦𸁱𡇫𥅯󠃴􏁿򟬉􄿝񀫶󿂠𝌬𘹞񠄃𐀿󰛹𴂠񎴃󰉐񾛿𓹟󐣼𧹂񁬎󽀀񟘃􏀐򁄌𐺠򟯤􍹰򯗥𖼰񏠀􋽀𱧘𑅀󾔃􋷀󡌀􌿾󟋺𕀏𯟴􅻞𾿮𪆿񁇪󲄠􎣳𔼁󀃷󿾯򁸣􅼒𯰗󤁮󁈚𛄞򕤁󫂁􎯩􁿐𮷼󿽐򱄎􌂝򿼂􎾯򍳷󻋱􀜃􁺞򟼉񇿞򑋾󽼮񯼂􀱡򭜡󷻲򟳫𚃡򁏿𛌿򰬑𥿠󡈉󱶰񬇧􍁏󰋩􅿏󣀀𡶽󟟪𢈑񰷃񈄟𿏧󼁎񠟽𐃮𠸦𕀁񬴁𣻁򎇣𕸮񀬕󿀏񯷺𯽠񯿡󦰬񰇴󓂮񠓫𔋿𫐍󦾏󰆽􎀞󠛱󤂏񟗼𒄐򐋅􉀿󿠗𘾰򯤤􉽟򿓼􈅠𱯵𕆀󿰆𓼀󿗼􉾎񎻿𠀏򝤐􎸾󐟻𗽱𢋮𐻡򾫐􉁾򠜠𭹼򞏪􌾿󎋿󸽀򱌤󻼐󀸄󽺐񀫭󤅰񡂺𐹰񰻫󜀰񀔍𘅡𿘈񀻿񽣊􅂰󰃲𕉲𑳉󺴌𯘋𕸀񋇸􏹑󿇢󸷁񰰣𢸐򏛯𚿎򍳰􊺰򯳾󴅾񰿳𩂂𼿚𬴢􌼌񔂎񟀚𢁐𰌔󼁟񁈃󴺢🠀𛀻􁗴󟽏񮛯󿽱𠧰𲳞􀠑󲄳򏏸𐼟󿧴󢿎󞻬󷿠󯼀񀀏󱴆𒃾𐷣􇁡񠄏􋆠󰬍󸳯󎴊󵱏𯇾󜈯񒰞񜦡𮣮􇁂򾣾𪃀𛴍󢼟󠫘􉽮𿰌𜀢򰄏􏀽򯨀𜻟󿔀􀸰𡰗􆄰򯾱󬀯󏳼󣈀񂰁𖖒񳨄𖄢𜯺𫁰򯃷𑾿𡇹񣀿𞠭􇁰񰴆𺻲𡇾𾸎񠜄𕻏򄧮𑿿򞏦𞽰𯷱􃂐򁌁􌾀񯣼𑾰񌋿𖸾󏰂􃻐󾯰󨆟򎩂􊼐򏿸􄊎󏜇􁀁𯔅񆾂񝼊􆙀񰟵󾈰𠟱𓁀򰄪𪻀񜛽󶅞򰴊𬃎񰘃𣁯򿿼𛾰𰔃𥀐𮗴􁹍􀫩􌂠񐄘􅄀񐐠𗶮𞫽𔿱񟟷𚾀򀷓󊅏󿛻𚀟󯸀𯿠񯷸𞶁𯃍􌀁񰋤𓽀񟸁𙺟񯫥󻸱𿿺􊻠򑔜􄹮󱰑󾸟􏫶􃿯򯋺𗀿󮘙󨁏񟔁􏈰𐜇󩂟󟷵􈀑񰔎􌾐􎼊􎽞󀈛􇊏򿨋𔅏𠫿𕀮󰴐󿼎𰯡󰇀🄂󷾐񣇾𒼐񜋼􈂟򏋶􁽽򯠌𦺍򒃶󽃿𰀖𑹐󐘃𒾰󟳱𜿏􏐂􌼏񱀍𕈠򰈅𓂰𠘈􎂏񿇿󻀰򐗱𑾰򎨋􈿠󟰎􏿯򡜌𧃐򯬍𣃀󟧸􄽟󏀂􈼰󯫫􉷱񑛰𑃏𯀓𬾯󟫡󻸠󐠂󶂑𿴆𣿏󼘄𕄯񀏠𐃰󏘂𔿽󟧹𦁿󐓸𕿀񾌏􊽰󐔋􍽀󀈃􇿀𿯸𭿏򏧱􍱮󑛟𐀯􏼆𬾰񯠆񂆐𯘎𕂮󰸄𓁢𢄠𓻡󰔢񀄕񎫣𑿐𱏦𐼟󯌁𖂟󱌀􌷐𝿽􏀠󮘄􇿏󞷽󸻾󏯬􀺰򏿣􍁝󮔈𦃏󠈊􋼰򿿫􆀱򎯨󽾏򱘘􌁟󰃼􄸟󏛼􊷏򁤆𣁱񟛷𙀿󮐁􁿱񞧰𝁏𐈃𑿏񀐒󼾿򟸊􌁀򱳆󾽿򀣮􅀑򐃛𖅯򁷽􊈀񜴊𐾏􂯷𛹠󰳽󺁀򟯾􀀁🛽􁁐󯷿𝇻𾻻􆁿񏟽𨃯󠌇𖂰洖􌷿𒃞𙒿򒿁𞁯򯄄󢄏򾰆𘈏򀏲􂃯󀓹𽃏򠜊􂿐񏠃𸀱𿬇𞿰𠯭𝼟􏇯𪹏򟠁𓅿󣐄􋑀񢨁􏆾󒀔󜾿񀋩􌂠󟸃𦀁򐗻󰁀򱨀󡳭򐴒𻃐󂇩񏃯񐃽𑻠򰐎𓼿󟴊􀾑򀳺􋾟񐠁𖂏򯯹􇂟򏛾󳅿󰧴𖸱𑼃𲁁񢃳􈀟񿺶𞺯񡜞𙁿𯳴𓀣򏭡𘃾񱐞󶀠𱠇󪑮󐷗󼽏🯴򙱾򒸣󴭏򽻦𭼴򞋤󳅏񭰄󡻞󞟖𣉜𿬠󲄁򯟻󨂺𠄢񳉠􂌢𪃑񴬦𛆬𒇿􇻏񜻰𠼯􋸦󩫒񫗼󵷛񾼟󊐝򑄎𑁿󞨏𱺎񶏇🽜󐫷󩈯󞙏􆄎𐘬􎇿󁀕𡇠𮧥𕂏񐜁𜺏󛛾𕂀𢄇􉿞񒴗􌷲󐧫󵀿񰵉󨽪󂴊󄂝󰓶𑻟񿻹􈁎𯻻􏀐🿻􏄫󮨀􇽐񟼀𔍰򿜦𺁀򀀋􊺟󑐇󳼟󿀆𓿽񿿴􍂀󀷻󯹿􍫺󷻮󑄈􌶐󰯎􃇯󾆨􆆗􃿮𢿑󂔍𼻾񠑈󌎀񠈑🁞򿗵𠆯􁇟𣂯񁐒􉀂򏐂􍅏򿫾􋹀񱀃𙿫򟤓𘾽󽸔􇆟񛼤𒃯򯤂󽽑𬳱𓽿󞰊𤾾񐃸𪀎󐳾󿀯񰧢𫾿󴤘𢻠󯯣󷿏𱘖𐷝󏳥􌿯𢈂𜾎򏤍􌽀񎫪𕂏𒗵𓀎򠀐𕻟򞸄􂶰𐨃󷀰򠺨󲿾򾯴󾁑𐗽𕍑񟰃𓼎󯧻𞿞񯴌𠆯񠟯󻽰񱋯𞂰𞠺􉆠񰳳𔺣򾴡𹾏򎏮􉃍󐷯􁹞򀀔𪇯򐇳𐼯𞾯𮉾􏤭􍸟󏙗􋾋󫇤󵿁𽸦񘅯𖆯򲽐󏳵𽹭􀨌󵁰񢐌􏸯񫋉𘷩򯈁𓃳񏷏𝄯񯠎󫼐󀨜󾹀󃛧􊐋󑖻􏆐𱻱􂹀𿣮𑽿񎘊􁃟𮜀􏀿𐧷󫶱򁌁񏁺󦩤􏾠򠧴𝖢񮐐􅀟🫷􊾏􀸂𘅰򀈚􈿁򀄇􌁠𰴍􉃑𑌂𑃟򟓷󦹯󯣰󾾲񑠄𐃡🫘󩁰򿼟􌾝񟐖􍁮𾷑􀃑𽣧􃲏񰗴􌏿򀗹􉉑񇿈𱂮򳗺󉁘𮔋𬰏󶫺󪁐񿓬󻁡󿿶𑽟񾬋􏲱󿒼􅃏󏪾󶄏󡓺𨋾򝐅𘄾󞗲󅃿􂗬𻀟񿓼󚼬󎻴𧀟򳄄􀁝󯒣􀅶򒟼𕂐񀏴􎁝򀫁𽁐򿐅􁽟𾘅𝱛𡄄􋾐𰓿𑾰𐓻􍻯򿿼𔀐񿻿􈺟󿼅􃀀񠄄𕁡񎣸𔁿񟻸𕾐𐜚𮄿󟧶􎀰񐰁𐀿󰜆𚁯󰄅𙿰𯼏􏀟򯗼􌁀𞰃󳊝󐜏􋀿󰃴􇽡񰨠􍁀󟴆􎃐򠈄𒀰񐨃􋀀𰻿􏿐󐰁􋿰🰁𗯠񞫊𤿠🯯􅀜😃󢻞񰬂𐀰𐀆􏀯𐌄􀂿󿬁𔂿󐔃𒀰𯷱𒀀𿿸􍿝򠜉􍹠򠬕􎸰𽼃𬹰𯳸􋿰𯷾𜀯􁓺𐁏󟫾𘀐𰄊􋾯򰈂𑿠򏘆󶻟󎜍𓾯񏘅𘼓󍇲𓂯􏳿􎾯󟘃𓻀󟯽𔀏󰄀􁂀𿻷􌿠🻽𬁏񡔈󽀯񠠇􈅱򿰉􋁯򀌂􋁀𠣽𒂏󠇺𕀠򠐁𫂀񏓵𜀠𝷿𑁟􁓺󟇑𑯽󼾯􂐂񀀀󀼒𜻠𐈌𙆐񰀃􆀭򐈃􎁀󑴉􎽀𐌃𔃐񑨊𥹰񎴖𑄐󮣷𯻌󡫾􃀁񯷻􌽠𠌃􊀰󯟿𖼀񰠂𗃀𐄓􇀐𰘂􍀰𠘌􌁠򠧿𓻰𱜥󰾐򟜨􀹟󾼀𙿲񠐀𔀰񑇺𑁰񀠒𗀏󂬎𓀠򟷿𑽿򟇍󚿿􀛘􄾐񰟨􈀎񱙌􃃐򠀁𘀏󐧯𓷀񟿽𛀰𠬀󿁯󟻽􋀀󯼑󻀡򝔏𠁾򮸂𐹝򿫊􉾏󏃪𕃏󀼅𖂟񿔂􅀏󯿼𡃟󰜍𐀀񭿽𞽰񎠖𥼏󑟼󻾯򞃣􂅝󠨄𢀏񠄊􏁰񿼂𖀠𠠂𑀯􏸃𔿰򀋽􍁟􏨁􅄾􎀏𱁰򝧯𐀂𐫼󰿁򲣷𓿀𐛽􌀀򏘆􏻐񰘃𙄯󐀠􎾐񀋾􌁰𰇳𓈑򟿸𐵠񱋶𺆀󍄥􈅏󐃾𗿑񏼅􊿟򱗲􌁿󰀉𒿍􁀃𐿏𰋾􍀂񀀕񅸀󟻸𓅰񝿥𫵑𑼞𒀐🳽𴂿򑷾􄅀𐏼􉿡𯳼󷻒𮘋𲁎􏏲𗃑񋻑󿀯񯴪𴒿󠀣𲀝󀓼𚁠󰤯􏅎󠴳󽌑󲤉񂾐𒓸🽼􀼑𳂟򾜓𠳢󡠇󼀂񁨗𼅢𰜖𮁁񀖸󭃸񡼉􇳀򮢁󤲠򋀦񇾎𛫱󨹬􋟧𣃯󅽔򢷙򟃖󥃍𵴍𻌡󠬳𐺀𿬖𚃡򰜆󤃮􀏛󩲢񁋂􂾏񱏧󻂎󠘄􏺞񎣦󻅏񠋟𚃟𑟥𺿡񮳹𔟵򄌖󁠷􃫈񌊧􇽳𑠐󞹿󼸺񤁿𝅖򷿡񜩕򷼒𻲓򴬽򒠛𘄨򑙧􏼊􀇯򠿳𱋰𰯼𘃏󎓥🃡𠤅𓁮󰣷𹁠󁤛𘁏񀐈𦂁𠬗𽅐򎛺𕿀󮓢󱳮񁍘񙿱񋤞󚇏𤅹񀄷􄄄􋂫𺓠𘸊𼒺򝻒񷼾􏻮󀓥𹷃񯯅􏷐𱚹􎄸𡗨򸂌󮠤𗢲􍨇𺖰󌧒𻄎󙱁󩁯򞌉󓅞􎌕𠱽򔜜􂿀􀐗񃾑񝬂𻻡󁀧𕆯񯡃󻀯񻸅𣀠񐤤𠊐𴔠𡀠󃘉񄍠񱡁𨿞򿨎𘀡󐯻􎀟񟃵𪁑򏇺󳾑󍰄𑼠󰈎􆃰󰻳𨹰񐟲􎽡🰏􋽁򾸂􋀐򯳿􁃐󏴕􎾮􀿻􋿯򎇺󺽐򿼓𺽿𿬂𲃾񑌯𒾡𡃶𹇿󐛼𒻐𯐅𒿠􎼂𒻞򰰄𰿿񏼂𚼯񰋸𔀟򐤁𓿠𠇼𔂯򞐌􇃐󠏱􂿱񁄊󵿐𿫹𘽱񟷽􍅠𠧸𑁰򢓡𓾐񀟽󿄿򿐆𑰿𱐊𥀯󰄆􄾿󿇖􎈬󯿻𐾱򀜉𧀯񞿷🅁򏏮𓃍󰀋𢾎􎉋𝲯󰄗𖃜񳋴𡼏򡟬񁉐󱐲􊂯󡀅􋿀󡯼󬂰񐯿󙼿󍿳𗁑𱛽𖁿𠰈𙺢􏤇𙾽󏤄𔀡򿯡𗅑񾷩􌿀񐃫󛈠򏷲𓻠󞌙􉆞򐔓󶾿򰇉񒁱𿐋󶂾񵫕𫄀򿷶󴵴􂐏𤅿𯜈􍀐󱴷􎃞򠴸􈆁󢸏񋼿񑛲🿜񿰓𥁟񏯿𡽑𞼌𞀠񲰋🁢󱷚𗽿󐲬󆾨𡃭󻶐𜾖󧫞𩄯񪅱􍋩𬆝󎏞􂾀񰼼􁲎𯷎𴺬񉴵񗄒򮠒𠹁򏨞􄂕񽄂󸺐𯓝􁹠򏰥𖾟󟰖󽁍򰳨􉊟񁫠􍂠󏛫𿐰򿄘􃽀򯟽𭕇򇋺􄠑򰮁􉟱𧉊𓦪򣵙󿽘𠼅􌟷􃵆񅠓󆙿󰰕򔴫򑧬򍟿򲟴𰋺󸃐𰐏🀐񱃣𐾡𝇨🽰󀃶𝾀񀠒𧾑񠴄𠃿􏼑𿇁򯐎𤆎󏓷𑶞󎏳􏬟򑋋񖷿󍟬󑈱򛭛𔀶𵃪􌵝򭗰𠼯򩆽󕸛󓴄𿵭񝆰󥽟𰗝󿵾񀨌𓻛󁛟󂷝񾸰𢶁􏿼𝏎񛣓𙅐𑇷𖿯򏌉󹈲򱀛𓌎򔸙𢀀𠠋񁾿󞌎𤿡򡌳𒊞򾸛󿂟񜰏𨄏󟗩𗄰񲷵𩻱𑘗𧈿񞋰􎀮󑈉𓿁񱇸􌂏󐃵𓀠󯇷󲀱󮸄𕀟󰈄𐿑򟳧􇻑񰗵􈼾󰷻𐂡󑰍􍃐𯰁􌆀􎰇𔂿򠔂􇿯󝳾􀿠񿬄𙀀񀈐󸃿󂜝􇀀󰫾𚿎󠧦𧈏𐃺􎀐񿈇𗆿󮿤𖾐񿤅𓻯􀣽􌀯𰃶𞀐󀋿𑾀󝗼􆿐🄀𔹀󯴏􎿏򯳽􏾑񠓧𙁾􀓣𒽠򲏦𑿟򐄀􀂏󮸂􊀯򠠓􈾯򰴀􏃏󐃩𩿍򯨆𜾾񰗾𲿟򯤇􏍐񏗴􍽮🫜𰁀򭥈𗯀񀐈𖇮򳃷𣂐򑃼𖂠򿸁󵂯򰸀𨼠񿷾𬁠𱯩𗃯򰟺𤀒񏯶󽅞󀬍𓾑󿷺󽽯󏐎𒄲򭔈𫷟󍟢󿀏󏠁􎁠򿛾𑂟󠈃𒁀󏜈􄾠򯿸𠀠𠛸􉄡񫼡𘁠򠈚𒿑󀤌𢿀򿈎𕿠񡐈􌃐񰛸𒀏􏷽𐀿󀀀𔀀🐁􍿠𰼅🅀󟨅􊁰񿴈𓀡򏰎𒀠𠐁𐁀񠜋􍀱𠧿𔁀񐔀𓂠񏼅􍀏󿰅􎴐򠛶󱾿󟸃􇽎񿨄􃺠񯘆𘿠𯰋𗀯񏸀𚼰񠔃𔃏񟫿􆂿򯟽𓂐𿨀𜃍򒌋𛀐󡀊􋇠򠘛󱄏𠬀𜾑񠈃􋽠𐔆𒽟򠜇􉀍🴇𔽠񁇸􎁡𰘃𸉟󠧼𕀀򠸧𒼀𿳵𘿀񞰇󽁠𭗰􌳟򞬄􍼐🼉𚹰򠓷𤁟󯓵𗂿󑟺􏼯󀇿𑼿󞷻𞆏󀣩𛀐񟬀􍅯󐿢𒿿򰓺𑿿􍤉𗁿򟴀􏿠󀌃􅂠󠗿𔃰񞫛𕁿򏴒𧿿󯿷􊾏򿻋🾡񀇾𞿀󀈘𐉀🣻𜂐𐸀􍿿􏸟𚸐󐛿󶋰򜟲󹵫􀌂𡿠𠇿刟󐃾𓿟􀄁􎿰𠀂𐀟􏼃𑿰🸍𔁟󠼁𑁰񠐃𚀿􀘌􅿯󠠄𕀰򀃾𔾿򠿿𓿰𐋾𔿀򿴀𑿀􀋷𐼰𠄋􈾿򏤎𓂿󠬋􂆑󏔆􇄠𰓼𫀀𲠃􀆏󯰇􉂱񯧸𙿀񏨀𒂰򀋧󳀑󀐔𦻮󟸊󲴡𡰮𨿯񟀅𐼠𲏼􂽾󰟞𓾯󿻽𒀯񏨈𘿐򲷸􍁠󯈖𣃱󿳿🾯𱇰𬼱񑋧𘁿򀇼􋃯򯐓􋿠񰼄􏀀𯸂􏄐𐐁𓽐򐟸𔄠򏰧􏃟󯬉𐽁񀫪𩂎򏳽𥾰𰐎􍀐󀿸𗂀򏰄􍾀𠓶𒀏󿸅􌁠񰨭􉾯񁀍􋃯􀈁􅃀񯫽𖿯󠸁􈿿񏧸𨾰𠈅𐁠𐐁𕀑󐔋𕁯򀌄􎁀򏰇􇼀򟨒􋀀𰬚𗆠𭓯𓁐񟣿􇿿󏫼𖂀򰄀𓁠頋𐁯󯸅𜿏􏿼𥀠򏜆𒿰񠋽􈾠𰤌𕸟󯬀􏀟􀄀𒿏󟴂𑀏򿻿𖿀𯜂𕀐𠌁𐀰刁𙀱𐻻𗀿󿐂􏿐񟻸🿠𰈇𐄀񟿶𙿯񑘉􅁿񏼀𕼀򿿼𒻠𿳽􏍠𞠂󺻰𐧽𫺠򝤆󷿢򢛺𙃀𿿻􍿿􏸀􏿠🳿𑿯򀏶𓀿󰤀􌿐𰄛􍁐񰗼􏿏󯫽􇀰𰃾刟􀋿􌀰𠌁󽁐򏜆𓀏󟰁𐿟򠌀𓿠񿴁𓿱񏴑󸁯􏿳􋽱𰈎𔂏􀃹𐁟󠔁􌿿򏼁􍿟򏻻𒾿򀋽𒁟󯸀􅁐𿰁𾁟񱸚􎁠򀳳𘃿󿨅𔺀񯬀𐀰𰓺􋅐𐇻􈿠􀀅􍁐𲛺𒿯󰇼􌿿򀬀􆃮󰃽𐁁񿷥􋁑󠧩󿀟񐄅𑼟󰛹𕁯󐔐􆾐𠟽𑵠𠌀􊿀𠷾𜸰򾔄􋂏󐨄􈁰􀫽󼾱򠳼􋿀𠇿刟󐃾𒿟􀄁􍿠𠀂𐀏􀀂𑿿􏸎𔁏􀸁𑁰񠐃𚀿􀘌􅿯󠜃􏀐򀋾􇿰򏨅𐿠𠛿􇀀𰄅𑿯񀏻𓾏𠯶𖿠񀜑𖄯𽧴􆽀񰃼𗾠񿼃𑁿󬿼􄃀񰋼􍼠󐟺󖀯򐀄𧾟􏴒􋾟򀴝􂁮񟻩񀉮򡇣󹂾󐈍𒿯󠃾𐿠𯻿𖿠񯻽𕁀𐋽􏀟󰟾􊿯򯣼𡼰򯷼𖀰񿼅𔂀󡄈􆀀򐔄􌂠𯬔𑁟󿔀𐿰򯓾𑇿󐗿􏼿󯻾𒀐󀀀􊾐򁄂𛽾𰟲𠂐𿣻􊀀𠃺𛂟􏿳𠁏𰔐􇿰򐇵𜿐𿣨𒿐񟧴􋳐񎄐􋵿񟔀𪄏򀏉𐾀𮿼􎿿󯴁􈾯􏣸𓾰񯷺𑾟򯿽􏿎򐄄􍁢𰛿𶄏󠣺𔃀𡤒𚾁𐋷𒁯󟼁􌿯󠷻𒄏􀓻𒀐𠠀􊀐𐋼𒿿􀓿󮁯񠈗􊿐򯷿𜃱񠐐𜽿񰈃𓁐񯴀𒁰򯣹初󟸎𑾠𿸃􌀠󠬃𑁏񰐉𫺟𰃺𞾐𐓥𞿀𱗣􏽿𰃶𑁐񰣹􍀀򠀂𑀀򀛸𘽯򠘂􊅐𰄄􍿰󀿘𩀰򰌄𠀰𱌆𘃾񿿶𠀠񏿴􏿰𿧺𖿿󰌂𜿏󀗧𒾠񀋽􍁏󿠆𑁏󐘈􊀿󟣱𣅐򀘈􊀟󐣼􇁿󠀉𧿯󿬁𘂀𐬊𑾠񯸀𒿠񟘀𓿜򠓽󷵰丽􉄎󝗰􅂏񱻻𗁟󏷽🁠񏟼􏂟󐈃𐁰񿧻􈽰򏿹𘀰񰋽󿁰񞰟𒃯􀴃𑽱񰠄𤸠𯔎􎼰񿷵􊼐񁃪􍿀𐛽𐁯󂣼𚾰򀣺𑿀񤟹𒆡𯜄􃁑󿨡󲽲򲤋􍾯񏯭𐳎󐯬󲿾񿬃􏀯򏰄𖸾󠈃􉈿󿫳𓷡񯇮􊄿򮤇🂏󱐏󯃾򐣺󼿰分􍿰󏷼􉀿󯠁𑀿򯸁􎁀🷯􋀯󯸅𘽱򏴇􋃰򠧰􄄎􀔓𪁿󟘂𕁏󀘂󫀯򱇽𕿯򐳰𫿢𐬁􎀁𐀍𐾁𰋴􇽭򐻩𐺰󑃡𒇞𮋢𖄿󏼀𕿰刀􏿠𠇿􏀏󠀂􊿏󰄀𖀟󿼁𙀐򠀂􎀟󰌉􏂰񟼅𝾏󐀄𒿰𐛿􌾏򰌃𒿟񟿺􃀰򟫼􊀯􀴅􋿐񐘁𩄞􏈂􉂰񟄜􏀑򱗲􊀰𰈘􉈀񯸙𯽐񱗽𑀞󠈁􋾯󰃾􍿠񰜃􏏀񠉈󼀿򎏹󞻟񌤔𼃀񍿷𒾞􀘭𖾿🴃󭀰񀋼􇂞󟴔𔂰񠰷􇁠򰫔𥆬􀜃􏃰🔌󲈬򱤇󩾁𱇹􈽰񟸊𡀯󟠋􎿠񯼇𕁟𰈅􎁀𠋿𖽮󟻽󲂱🷻􏽞𾻳􁅯󁷯􏅿󐟻􈀏󟬅􊂿򠣻􌿏򐐂􋀿󯨎􁿐񀜒𺾿񱐧􏁏񿬇𡅐𰷿𤇏򠈉𑾯󀀂𝆏󰓱􅾿󠧽𕀿򰨅𗾿󎠂􏀏󤇲󺂟򡇼𡿯񯨖𡂿򟠕𝾐𯬁􏽐𠃶𑁀񀃾𓀀񿷹􍂐򏻼𕁏󰈁𘄟󯴀𣿐񠣽𗾟򯔉𚀀񟠄􇀟󯰂𓀟񀋿􌁟󯣻􎁰񏬄𓀠𿫿𓁟􏬁𐁀򱐑􍁀򏋻𩿯󐐂􉃏󠓿𐀀𐀃􌂯񟰈𜽏􏤃􋂟󰌁􍃯򀇿􎂡𯫦𗀿񀧻𖃀󀓱􄽰򀬏𓅀򯻿𐀟􏬂𔀠刊􍀰𰋾􏀠𠃿𒿐𯿹𫀀򐄄𑿰𯻳𗄠񐈆􌀿󟴅􏁿􏬀􎽏󰈆𖀀񟬄􈽠򏜂􉿠򐏺𖀀𲿺𗃏丽󸿀񀀋𛆐񀇮􊁠񿬂𒿐𯫿𐿟򰀁􊀏􏠃𑾀񏴂𑀐񏸀𐉐򀄈𤾐񰌅􊾠󯳼𔂏𐃽􏀀񰣾􌿿󠇹􌂠񰐂􋾐򐀩􏀠𐇟􊀠🯵𘀂񰐊𘃠񁈐􍀐𡣽􍾠񟔅𔽟񠜃𥀰򀏸􉿰񠈀􄂯񰻳𐄏󰄅􎀏󐓬󢳐丽􎿾񯗢􆾏򱀝𔹯򿼀𕿰刀􏿠𠇿􏀏󠄂􊿏󰀀𕀟󿼁𙀐򐄂􍀟󰌉􏂰񟼅𝾟󐀄𒿐񐯽𑼠𐗻𐁟󐐃𑀏󟔁𗀀🌃𐿰𬴉􈂱򀄀𨁯󀳥􄻑𠗯􊀰𐛾􊃠򰛲𔀁򟋵𒾯􀀀􇲿񠟽􅉯󟈂𦇿󎇙􈹰𾷷󺀀񠋸󕿟򯇵􊀟󿰉􏿀🴂􋀠𠇽􍀟􀃸􈾰🴀𐿯򰈈􆄁刁𑾀򀬄𙂐񐔐𗾀𠈂𖿯򯼁􌀠񟐂𙿰𿷿􎁁𯰁􍿾􏷿𑂏򀌎𜃿􀬈􏃠򿜄𛅟􏛷𑁯󠄃􂂟򱛽􋁰򟘉􋀐񟼀🿯򿿴𕀟󿣶􀽾󡆻𔽎󏧴󲽿󯿮󩽡񠗠􏿟􀛾𑾰𯿵􍀐񐓾􈀟󿳻𑿿􎴁𖾿󰓽𑇠𠀅𔿰󯈅􍿏򠌑𒀀񀀀𒁯􏰊𕀠񰀁𒀯󰀄𓿐𐀀𑀰𠈀􋲐🰀𐿯󀻹􈾿񟿹𡿐󰇿􎀰🷿􍾡񯬈𜁠𿯹𘾰򀃺􊀰𿗵􍀰񏻰𓂯󟨁𐄿󾻷𓃏񰄜𠽐򯏹󯾝􏷓󬁞񯸚𻺎􂆴󡲀󳯭􇱍𐴕󮼴𠣻󰬬򁟷𣺠򯃅󞓛𫄌󋃟򽃽􏊟𾂶󫽯򭴞󮂿񅛥󛀀򯬆󶂡򞀟񞅡󞟗󌹃𢸃𗿮󞼇𕄜𠓩𞶿󏼕􍅽򍘸􃹁󟠞񖷞󮛿𓁠񟈒𜇠􁀊𕴬񟔜𒾯󾿙󏼁󟿯𳀮񿸇󭰀𿳋𶷀􀼢󕿢󽧗󗹣񍃼􀪁󱏹𑓐򎗇󎱿􀈐𩇝𾀃𗧞񯋠󾁞򽊁󩺛󰫠󕁒𬿚🰀򬤷񅺠񐃋𢈾񾸼𒽎𫏁𦹠󯤝󡱾򓖙󱲍񿛹󩽺󞼉󵍿𰶲􀊂򝩿􅾰񙘎𝎓𑀦󼈠񮤦𘼇񍻍𩀢󬴓𔳆򤄞􊀱🸐󊽎񯰚󳑁򓷆𦋌񸆼𯃾򏫆󾂰󠛯񆂿򭣧󲇐󁻿񀺱򎴔󞷞򛏧􍷞󿜓󿽎򞤈𝼞񁭊􂤏𑸿􅃏񞘐𜈀񵐐􃶪󭴩𦃝򠫝󙹆񽊳𴀞󏜀");
static const Tensor<48,48> layer404_4(U"򨡒񻽄𷘻󷇇򠯠󕔧󏒜񘊿񴷨񣴘򀺛󴜆񇏴򛼹񎐿񌖾񵈰𳼜𶆃󹍹򔏞𰣇񎈶򳠾􍫎񳻬񧹳󴲤𙏹𷲯󎣣񢴽񨟚𣹒򇓓󽑼󚯯񐓎񏮳򾆾򕛉򣹑󼃄𞟄􄯦򺞘󏃋𸈿򔭋񃽷𙄓󱝼򏏯񡘛񏦪󬞾🌺񓻧򴎋󼶲񏯲𦡊񏽸󉨿󎦒񋿴󾱻󺇳񨯴򼈗񏅹𹼾𘷯􋶮񀎫󺕤񦯰󑺹񋃉󔴻򮕕􃭱𧠃󂷙󵎸񵊤񋧣򶀻𭤹󣯟󀣳󇡮񸎸񸸾񋰳򣨻󗿚􃬫򋗣󊴛򅎼򶦌񋲀򤌻𤲉󳮄𲏳󃢼򕎲􆁘񋱣򄤻򊬥򃯌񺣳󌰭𻎱󲌚񋗰򊐻򟅔񣮮򢪣󂻂򃎴񂺲񋣸񩔻񘷦󳯚򭔃󉟨񀎰񽄨񋏣󩤻󒥉񓮣󺫓󆰜񄎴򉐼񋜈𛤻𙟔𣮽􉊳󋽶񴎿󭉣񋉂𨜻􈣇񓬿🄥򏚁򪫴𙂼󗀞񔛸񱵐򢇨󶋲򾫤𓀣񿘏𸆘󋃉􋱁򁳤󁄑𔤂𳻊򤋢󸂔򐔜򾴡򢰊𿳀񞐐򽌐󻸠🝮򏋗󧂾򢏻󽅃𼗡􃑽󀓽􍁿򱀣𮀵𓬅𔃜􁤍󻀞񴛣𺯁󂣅󻱋򌻊񃂳򡙎󯄑񲸐󭋮򲛃𤷞𡓺𐾡񀘏񏈀񯳰𡂞𐄖󙎝򎰏𐻟􏗒𮿒𭛑񉈃񾣿𰇔򳯺𲃾񴈭󫺞󐧠𵃽񍿴񟽅𰈉𱬼򁝒𜅏򮧷𩼾󱐔𒭀񭏾󱋭󼗤󵀠򿓯𧼍񯣫󗂃󱓶𷿟𯫬𒃮󮿫񉾽𯿭𣼈󽈵𢋐󒜼𔾯󁠅𕁏񛌈󞉟𠷏𧃂􋫊󳇺𐤆𚺟󃌾𜼞񪼨𷄛󎟮􅸑🈁𮊟򞔈򳃐񑃣🾪􋜗󙃫􎘬𰃌񢓾󥆴󾫽𙾾񭼗𐐮􂓆􌿟򂠌󽽟򀗇󶶁𕰘󿀀񮄮𒽒󐠁񈀏🴵𳀁񐩜񋂠񐤄𑾱󮘦􀋮򱔚􁃝󾫻񆄲󳓵񷻰񽐲𰺰󳰋𼀾򢌛􀱊󾈣𓰣󾯤𔀁󓠄󳃎󞕃𲹛𐀣𮎂򵤱񣖿󌪧𒽏󯐂𖁉򱖝񬌯񡤪􎰀𱰐𥍲񐣰𥸰󎛘𖺝򭘃􋇁𠨚𡌐񌬋􊉲𿇤􍅢𳕗󍂁򱀊𶼞񏌧𝄢򕿨񞾐𧣻󖋮򀟸󬻟󳿺𴑲򏜂󻌯񂀢𤌀󀼈󰎖𑿺􅄤񐻟𹺱󒨚􆻦󒠐􇄫󜾶𛎽𬧪􂐰񿰻󞺐𚿡󵂄񢫼􄃠󢄒𜹠𱎿🿡򤣛񆆏򏴮򑿞󯀓􉆟񐜞󶼎𭗤󺽡򡧵𹊕񌴈𵺻󞧸𚯽񽫰𵇏񼼄𴈊󟰼􀃁򐬓𚆍񬿪𰩄𬾾󄍇􀇌𶼢🰞𩏑𮇺󾷒󣒥𪃑򀈡🐝򎌏𤈢񯏠􂲍𐷳񃇀񀫄􇶣񒪼󴻀񫬞𥌁󄔾󼷊񀤤𔭏󁖭󳇮󏓁󯾠𾶝􉿸𯴊򑅳񃀅􊐂𖌼𢊌󮈮𦇂󍔒𝂮򯒘󡺂񢄟𘉅񻠺󷺎񯴜􅇎񯝕𷃴𡤩󼈝󐸀󱽝񡏵𳵑𑠁𼂁񰫨񀉭󳔦󬃏𱨐𙿿񰄷􁊁񺫐󧋝󚕋𥳯򢜑𨃻󨤊𤇟񜺛󽑱򇯍񁷲𣛭𻠓􍿬􂔍񭾁񍨴񢜊􎰌􈗌𹾲󽨇􎽁򲯱󚰝𿯴󲆟󒬚𾁼󟯦𲉿񤺵𑿭󴤪󽸲󁿒󷊴𞷔󡐞򠔊򑂼򗿺󱂿󜸔󸅡򿓷󣅾򠅘񂂅򶠋𯍍񅻢𰶂򞐉􏼞󕿮𚂔񚰢񂸝򵌀𮹀񠵟󕹚󠋬􌐉𰬚򞪟󎼙𵓵񂿝󿼐򽫤􊾫𘼄󹑬򓜇򏷚򏷢􄺎󞻿󱅏󯴈𐊐𓌢󧋀󥜇񇵲򃕝𜇽󡔖𜇎𬀎𞶐򟡆󤷽񀫚󥁑󝬯񊚜𒶁􂴡򌠪􆆾𢟪􅜀񯈒󘧨𭤂𑸍񡏬𢊩򱀖򑃏􄣏𛀃񀫑󧒏򵧿𔈑񘆁򕿏󈅝񼆾𗿯􄾑񪮁򁮇􁀤𻷅󽨺񆒒񈭿򑟼򢧴󃅲񑸈򳉌𴰄𝃠󏴼󽽭򟟷𻸿􏟜򑃒򆼁𒘾񢯲􏍬򠾾􈌁򞠥𠻁򲐚􃅜󎧹󩁓𫯛󧔵􀌗񌾔󯴝󚠒󴫍𛋌𬓦􃎰􇿳󲯠󁐌𧓂񨇝􆌀򮚋􂂾󐬎􅁿񑔺򑹯󾬅𬊀񻭝񈊎񁠙򧿲񯐋󜼝񯭝񬄟􏊹񄿇򗷣􀿌󯏦𶼠𒰫𞻡򟮯𧫍򣓔𑞰򝱚𐮟򷿼𸻀򎙯󝃇󾫬𼹎󂷲􆱃񟻳􆼱򮃝𜼎򀐊􍶑򂇿󘸱򣃵🐑𱃛򦸿𖛥򑾏񱸶𶚟󀟚􎁁󂩂𦍐񱗴񆅟򀧞񕄯򛸂򏈱󨆷󌉿𱖫𴉌󰖥󿌍󿛴𧹆򏼌󽄀񽤓󷾝򟟰􍺰𮣪𓃿񭓝𷟽󔳲󖌔񯣡򏌓򴡿󬯻𑬍󹎟򞋨󃸞񁄒󻮂򁇘񱬁𓔂􎮑񁔊𝰾򏣒󄰌􁓥񥎰񠴀󝅚𜿥𪂠񀏬󞵣󑪗󉊌􁢢𾿭𱈠񄪃񿖕𬇏󢮂󤐠񄰫󡔁򗿷𗿱񠗢򭺞񷜀󆶀򐈖󿅟񟍝򵇊򼎻𑶤򰗥񛁱񿨂𗽿񳌌򺏠񮉩𡴃񐣥𙄾񄛴񴻎𒟍𓿂󄯿򮪠󯄦񛀾􄑒󉸾񯀋𫐀򟌆𨷢󭸁󘃗􌻹󸻒򽫯𼁛𜛻󵺀􀻪󳇄𞽅𙂀󯛑􅦰񯘴𒚏񑲳𑂯򡬀󼃭󛣲𲄡񟳊󏍏񮻭󳍎񟟭󼿟񍈴񳈟򁷭􉹅󁽐󹵏󱝁􆎡񰻭𥼲󍨡󤄠󐕗𔓟򂷑𨺪򯻄񌋲𣸊󦵳􂤛󙅜򎆬󷹴񿓜󤼤񏓻𪉠񠴑󶂡󁄆􃑢򂣪􌀂򯈶󫿠𦓢🋔🈆𶎕򒐀񗊀򑬯񉊰🽿󶄀򰷿􎃢򌸪񁻍򀼐􏃂򭌣𚅒򏓯𘈁񜜄󲀡𯯽򏺑񞔇𑻌󱲠󯋡𯈋󸃡򰴅𴃢𰭀𯻟񮳸𔅻񍼭󖊾񏀊􍅐􀅿󠽌󜐕𳻎󱚻𚙡򄐋􈳠񮇼􅃠񡿨𠓬󄜦󻙐󳿾􂧯𣝆𸽱𐓁񚺿􏤁򰗝􏜃𬔏򎳅񋐝񱅊𦄑񑋸􆻯󣄼񿴍𜓾󪻠񧩓򑹂𡟏𜹰񲃭􅀾󝄗󢂼񱴄𪂌󎝌𣊽󰫳󳽁𐌆𲾼𴃷񃶏󬨖񑀮򵐬𧽔򀘁𥽰􄌊󲴯󹇺󪹀󼫋󇎣񯇞󱆧񲗲𑶍񠬀󯼭󍑄񗈽򰈱󷃰𮏎𮇯󧿉􊷏򲥿󼾣񾇩򧅱񿗷򑾀񏊧󿺐򟳣񧆰񡬤𓆜򱲉𙵉򻩏𤓎񱩭󲽞󎬨𲠞󳞁󞽊񏳙𞄀񵊁𩼠񓬦𗼟񒈽󊊡򬯬񎁀𑗰󋺡􉧇𣏳󑍺􃽌񼠑𖇰𿠄󦭭󿮜󗭻󰿋🵟󀐎𚀝򴏵񄰰񠐾𤇿򒏻𥄏򲹉𭈾𾴢𚋁񾷳𢀲򢏺󎸗􄌘𨁗􀀀");
static const Tensor<64,48> layer404_6(U"󧿵򃻲󢀳󶛒򲰊򯌨񏠫񳽀𨗽󋼦򕄼𘴠󰏙񝑄󎑟󟸾򒳠􄁁񒤻󯍣򃯷񪴞񐾰󲟀󨆪󻸆𔐌𓬩󌏽𻁿󍆙𦘾򴫤򼁅􏩓􄟳񲏼􋴼񐯑𘆿􁆬𳽄򊞳󷮑򋐆󇗕񏟾󛌿򥸫򔀠󩙓􋻥󼏸񤫂񐡾񪎿񗇅򋺅󛉃󹇙񾐊񣾡񐥺𔄿񈟦򳾧𱔜𒕨󇯦𳇝񏕊􋘾󐗚󃼊󙕴𒏆򔏺𹡀񎄮󈀽񵾴񓸂􄅃󺵦𲏗򵗣񍤂󑜾𾊃𣵋򀀳󻒒򒏖򕅌񍇔𺰽򒐖񣲈󋐳󗈢󜏒򚇊񍡥󁄾򷅾󳶚򛧃󤨾񇏧󉌬񎕾𦤽򟭽򓲉𷀃󵲽򣏜񲀛񎚟󆴽񔌤𣸚򓘃󸹳򆏚𔃾񍱱񎠽񞸘򓶎򮡓󾪫󧏚􄯖񌼸򮬼󫄵񃺟𣔓󸗉򗏏𜭹񍛭񣼽򬟡򓴛󕧣󦤹𝏂񃐗񌽂򋐽󀔸󃴂𒿿􀀁􎀀𿼁􍻱򀀅􏀀𐋿𔿟󿻿𒀯􏷿𒀐𰀏𛀐𐜄􊀠𞔄􍿀餩􎀐𠘄𔾿􀇙𢀰𐃾􍿠𠀍𐀿󟼁𐿰🼂𐀐򰰀􏄀򐜀𒅠񠄃𑀐𐇷𓀟񐄁􏿀𐧽𐀀𠗿􏿏󠀃􏀏󰃾𐀯󯼁􆀠🸆𓿿􏼍𩀰𐃿􎿿𠀁􍀐𠏼􅂠𐈀𓿰𠀂􊀏󏼀𐿰񐇾􏀯􀜄􏀟򠏾𖿽󿐂𑀐򠈁􏿰𐋽𕿰𾰎􏀠𐀁𐀀刃𒿰𠀀𓀠𐋿𑀰򏼀􇀀񀄃󽂀𿸂􋁐񀈃𑁰񯧴𗇿󿼁􏀏󯻿􉾀񀄀𝀟󿨀𐀿􀌃󽿠𠈀𛽐𓴍􍁐𠄀􍀐𯸂𑀠𯴋𗀐𠇾􍿿􀃷𐀐𠰀𐾰𯻼𐿰𿨀𑀿􀄂𖆀򯴂􋿟􏴌􉀯󟼃𓀡򐸀􏿯􀘀􍁰񀄁𑿰񟳿𐀐𐇾􏁀𠇺􉂯󯸉􃁠񀇾𒿿󠄂𒀟󯼁􄿠刅𐿰𐃿􍀀𐋾􏀏󿰃􌀏􀗿𐀐񿼃𑀏񁔀􎀀𐇿􏀀𠌀𒿐🴒􎿿󿼃􎀀񐐀𒀀𠀁𐀐🼁𒿰񐄁𑿐𐈀󨺿󰃽􏀀𠫾𐀟􀄀𔈾󀌂𐾰𐃿𔿰𯴃𓿰🼃𐀯󰃿􋿰🸁􋁏󮨅𖿰𿨂𐿀񀇿𑿟󯳺􁀀𰀁􋿰🳿𑀿󿠁􏀟󰃻𑀀򀜁𐾰񐌀𒿟刟𐿐𯼄􍿿刑􊀣񬯼􎿿􏷿𑂀分𑿯􏼇𕿠𯼃𐾐𯿼𓁏񿻵𛀏􏼁𐀀𿼀𓀀🸅𞽰𐀁􎿠𐇿𘀟􀄀𑀏󰃾􊿰🣼𐀟󠇿􎀏󑟾𐀏􀈂𓀀𐄂𐀀򀯵𔀀𐃺𐀠𠣿􍀰𯸀𒿰𠌀􏁰񐈁􃀟󟸀𖿀𰌁𓀠𿘀􎿐𐀀𚃟刘𑀿󐇾􏿀刃𑀐𯼁􏿯刟􆿯􀐃𔾿󲏰𔿿􀃿􎿐🸁𐀐񯻽􏀠🸀𐀀𠀋𑀠𐇿􏿰𠇻𐀏󐐁𐾟􀘊𑻟𯸀𑿐𰄄𐀏󠇽𓀯񡰀􍿰🼀􏿯򠃾𓀐刂𒀯󠄃𐽀𠀈􍁯刕𚀏􀀂𐀀򀃿􍀀𰔀𙄰𠈀􏀐𐇽𔀐刃𐀟􀄀𒀐𠄃𑀏󐔃𘁏󎜁􏀀𠀀􌀏􀈁𑾯󯘌𐀐𐋿𒿿􀈁𑀐򀀁􏀐𠌀􏽯􀀀𓿰海󿂀𐋾𐿰𐇿𐿰𐈊𑁁򠀀𐀟􀄁𕁟󿻿𓿰🰁􏾏􀋰𛀟󾸀𐿐𾠈􎀠𐀀𐁠🿽𑀀🼒𠿰𠄀𐀯󿿸𐿠𠗿𑀠𠄂􏿠򏧿􏂀🳾𐿡创􏀿􀄃􏀏􏼀𐿏񞴁𒀿􏴁𐿐𠄀􏿠𰀆𐀀񠀁􋀯󠃬𔀐񠋦󻀏􀀄𐿿󀃾􌿠񟷽𙾠𠈃􏀟􀀅𑀐🼁𐀏󯴀􌀀𐈂𒿿񐄂􎀟󀬀𒀀𯼁𐀀🼀𐀐񁨏𐀏􏼃𑿰𿏿𔿠𐃿􍀠𰌀𑾿󀀁𦀏󟬃񈸐🴀􋀏􀛿𑾠𯳾𑇀򰇿𐀐𐈁􎂀𐋿𑿰𰈀􎀯􀀁􉀐🼀𐿯󠼔𔿰𐈀􎿠𐄃𐀐񰇹􊁏􀏽𒿰🸀􏀠刁􎀏򿴀􏀐񰀀𑅐𠐆𑿏򯨂𐀰𐄇􎀏󿼁􌀁񿟾􎀠𠃿𐀠񀄀𓁠𐀀𐿰刁𕿿刟􋿯󀇽𠾰𠀀𐀏򠄁𒀟􏸂􉀀刃􏿠𐄁𙀀🴂􏀏󿼁𐀀𐌅𑀀刂𐀟񠰀𑀀𿷿􌀏􀋿𑁟󿬋𒿯􀇾𐿰𰋽𒀏󏼀𑿰𠀂𐂐򠄀𞿐񏴃𛾰𰇽􍀏󐻺􍽏󀄄𓋯🿽􎿯󿸂𑁠䬳𕀟􀌃􎀐𐋽􅀐𞿿􅀠񟃯𑀠𐃿􏽠𐀃𐀟򰃵􂀐𠇿􎀏􏸀𑿯刟􏀐𐃿𑿐񰐀𐾀𠄇􏄯򟼁𑿰𰃼𑀀񠈂􊾞󠘁𑀐𯴁􏀿𯴂􎁀𠀀􏀏󟼁􋿰𐃽𕁰𿿫􍿰𰋿􏀯򀄁􋀿􏯽󱅰𯼁𐀀𐇽𜀀񯴀􎀏󠀂𖿿􀛿𐿿񠤃𒿰򒤁􎀏􀄀𚀀𯼀􎿀𑃺𔀐𯼁𐿰𠣿𒿿󰈀𓿟󰇿􎀰𠀀𜀠񿠃𩻟􀈁𑀀🠀𐿿􀄂𑼿􏸁𓀿􀄂𔁐𯼀􍿰🿽􎀰𐄀𓿯􀐂𓾟󮬃􎀐𿬀𐿐𠄉𒿐񀌄𺀐𰇿𔀐🷺𐿯󰋿􎾿󰀁􏀀񯣿𐿠񟫽𔂱򏼂􏀟􀀁􎿯󿼃𑀀򯳾𓀐𠈀𐀐𐈂𒀀𐀅𑀀𰇾𒁏􀄁􌿏󰀓􆀐𠄁刟𰄀𑀐𯴂􋽀𐄀𑿐𐃾􍿠刃􏀀𠀂𐿰🠂𐀀񟻼𑀀򟘂𐿰񐃿𛿠𯫿𓀰񁐋𑿿􏸀􎀟󐌁𑀯􀇿􍀏􀃿􏾿􀈀𓁯󀫿𬀀𿸀𓀀𯳿􏁰𐀀𑿾𯼅𒿯󿼁􊻰𯼁𒀐🬀𑀏󿿼𒿠🜀􏂟󾈙􏾰𐄀𐂟􀃽􏿠񐈞􏀟󰀁𑀐🴃𐀠𠀀𑿐刁􏀟􏫿􏃐𠏻𐂏󠄂􎀏󠀌􎿿󯸁􍿐󟌁刟󰋿𐀐򠄂𐿠𐀂𓿰𠀀𑿰𠃿􍿀𰈄􉀠𠇾刟󠋿𑀏􏴆𗃟􀇿𒀟􀐀𚀀𿼄𑀠𯸁𓿰𯬂􏀀𰀃􌀿񟨁刟􀇾𞀟􀈁􍀰𰳵𑿐𐏹𐀀𐜁􏁯󯸀𒿿􀌁􏀀𿼁􊿠򿷽󪿠𐔀𕀀񏌁𐀀𠈊𓀎򠄁𐀏򰈁𓀰𿻾𐿠🴀𓁀🴊𘿰🸊𛾯󟐷𑿠𐇿􏽐𯿼𐀰񏻶􊿿󰀃𑀀𐄉􏀐🷽𒀟􏼁𒀟򰈂𐾰𯴄􎃐󰄁􏀟刞𑀀🸄𐾰񾔀𑀠𠓿𑁟򀄀􎿀🴄􏀐񠀃𛾠𠃪􎾐򯳴𘿰𺱬򵦳󊾜󋥷𷽗𘶺󨆡򵧉򺩫򑕛񴰑񯖶􅡙򲕺񂺊񺙾𹬹󃚿򳡟󈽒򿃨𒽞󰇥𨈟򉤧􇶞񮛭󶻱򎰖􌂭󱜑𰅑򎐑󸋏𢀛𧶠𮨭򪊡񎿻𴼯𮃽􂁿𡨕𘺤𯫥􅽠🋵𜽠󏸅􅃐󡐈𜻐󏀇󸅑𢓩𒺠󱑂𖿾𠛦󵌭􎟞󴄁󲸾󎸮󎣩󰺎򂓧𦸡󒈙𪇑񁋬𫹿񮸕𦲞򱋴𤂻𲇨󺂮󾬨󹻞򎨌𯆡𞋮􀻞􎫮󿇯𱇭𣃱񑌚𝃿𱏭𡾡𡇙󷃿򱛧󟅿񒌄𩈛𒐘𷈯򝗛󿈡󱰦𵋂𑳔𫹂𾇬󮹭󾟨𭸲🀑󳸴𒗬𢷦񣋛𹉟𲄣󞉲𢔠󳵽𭬪𴉂𡸥𱈭򂗣𲷭􍷝󬸞𱿟𰾳𞇟𩇾񑫟􀏽򡰹󤍓󫌻񅋃󽎭󏸣򒭁񍏣󳨱򼎭𲻏􂰍𫣚󠏌󳧣𬰜򔹊󶉜𑡍󓊧􊡿򏠗􇽿򏠘𸇡󣟷󗽿򏟷􈅴򑟸𬦁򑠘𨅿򑟳񇦁򑔷􉩿򑟴󸅿󨤞򾭠󭸉󠐂󮌷𛞮𓻎󛿚󣵺񣓅񎜑񣗹񝊠񂯲򡧯򱖢񭗰򐫌𜊪񟀇􅼒񞻶􅻰񁄑𒶟򯏰󿻏񏘘􍂯񐬅𡂁𰔉􁂿𑃿𞃎𾣿𑄾񛼐􆷽󮏦񁸎񌧱𛽣񴃔󢹮񾧖󫷠󌘦󦉣󑤨𠋢𞐡󹲌򁄗󶅳񟐗󅶂򼫽󡄠񅣵𢻠񍀘𩓺򀸋𑁀񐘔𹼮򏓲𣿞󏃢󶂞󐽎𭼮󈇹􋊾󾿙􊅫񂂽󋜺󜂯󇍅𕽶󧰌񛮼󔰌񆓌񉩔񳁅񍍓񳦸񎯾󍩀񋡊󃛊񄾨𤇎񄟱󱾙𹊷𐇳𺮘𧽤𛇁󴼻񊉧񫩋󅠝􋯻򰲠󌠖򏟿򽽝򪠐𮱑󸲦󠾆𤂞󁌛𥋚𰣶󁕐󱗽􊇀􀤋𬻐󯟩􋼰𯇸􎼠򢜮􈽲񯓰􌿙􎷳𠀀");
static const Tensor<120,80> layer404_7(U"𢟘򛿜񘕃󵤀𞯢񈦻󌪄񳼾󬂸񃰇󝻣󿵱󪏨򧕺񎢒򐢿񨆣󻺯򩂣􂪟􎯭𣄦󏏟񜨾𘇺󻻟򷹳󭱬򼏚󶐵󎱾򹨾򛨉󫿇𢪃󵠤򨏯򲆞󌄻񇶾񰼱󫺙򾗛󷿡򪏠񱸃󍗭񇚿𭾄𛹭󀚫󎭝򊯗񚔹󎇡򑖽𥎗󃼞񞎻􀫪񙯿𩳁񍨪񻒾󞝼󃿴󥓓􄔝򡯹񯫴󌔣󿨿𹂈𣿩򽫋􈡯􂯂򉌷󏍘􊎿󁜠󄀈𗁃􎉬󏏪󕕵񏑎򹼾􂱩󋴵󅆄𒓂󊯴򁹻񏝷󗞾󍇾򃿚🥓􏢕򮏾𙕖󏢿𙚾񓄊𳹆򽜋󻉛񪯾󬣏񎻌𧔿𻒸򻻀󵑓􈢪󕏥󥬛񏓫󂐿𫕎󳴵𤠣󤳬񥏠𪮭󏙿񑞼򌑡񃳟𿀣󘈕򄎼񊜷񋮕󁨻򁾩󓬀𵌃󊘅򭎿𾄭񋨚󧬻򬞴򳭟󚠳󋶆󝎸򆛖񋜻𽐻󟗎񃯨񐡣󊣗򡎸񥼹񋃣󕜻񧩠򣱣󗞓󋓷𷎱󃥑񋘫󫈻󗽶򣭋򡎳󆽄񝎴񶿖񋜞󡔼򧍧򳬙򳞓󎒏󕎸򞣖񋫯񲔼󅜛񣯩𜩳󜹄򚏍򾮌񌀪󞐻񆭥񓲭󎣣󐓀𜏌󶖨񌎳󑈽𶩵󣲌񏆳󜶒󙎽񦒆񌟙񉸼򷓘򃳯󌠃󙘷󕏍񽗧񌞎񍠼񊏣𳳞򚣳󜭒򝏇𢷲񋫳񡀼񉪛􃭡񷐳󞉃񘏌򆏙񋉛񚈻񙉛􃬡򺦳󇯂񟏂򷞓񋅩𺸻󖊮󣭊򊵳󂞦򹎻񍘞񌎗򙸻􏵕󓰛򦡓󏪬򶎵󭄐񌍗󴔼􃀮􁿵𕷰󒬪􉃟񀇶𑷜򮌇󶸡󡛺𩱀򰏼󢺱򐸎𩿠𱘈𒀑񐨃𔾣󠈋􀾠𐄁𒹿󿋩􆄯􏸒🼟𯇧𕿞𠌞𛽾𐈎󤁰󛤅𔠟򯿭􌠟󝿏𑿿􂀄󄁹𱨘𗂸󁯖𘿲𒇩􇿿񰠃𠿏񀏽🾿񠋻􎾯􏨄􌂟􁣽􆀟󡯽𖿟󠫽𕼟򯸀𑂀󀇻󼀁񠐊􎄠󁬛𠀲󯐘󿿂񢀁𛃡𰯗𓬢򎜟𜻠񰄃􂀯󰧸􄿐󟤁􉀾𰛽𕁐򏴀􎾀􀔈􇀐򯌈󶿠񳰊􀽀򀳻𓼞򠫳􋄀񿿶𑂫󳳋󱼰􏬋𮼬𮀆󽿁񍟳򑽯􀣽󱺮𾓝𤹾򰗾𛾽󀨇𛻃𱿸󻀯񟼁𚃐򡼡𑹳񰰌򑍯򶇆󽹕񮼂󺸠𿇶󧿲𾣒􁄡񼫦􌾞񏇽􃅒򣟹󥋞򭛺􌃟񐧛𾌯󿗸𝿎􏇨𔂟򀄀􈹐񟠆𝾯򰌅􅽮򿠍𲄿󐳫𕀠򠧾𧅟𯯼𒹱򽣾𔿽􀄙𐃐񯿻𞂑󰘓𢾮􀓧􊴑򀧭𔋿򯘂􅻿󐐍󱿐񰸛𓂢񐐅𛽿󐗵􌁟𰀀𥂐򰔏𣁏󡘌𗽿򐓸𑺡󒰆􎼮󿟱𜃫򮯛􊊾𭻳󼾠󲼊𙽭񎛸𓹍𳀁𗼯󏠊󟽠󳴘󫿰𿬂􃂑񐘆􏌌𐓵􎁯󟼄􎾯򾨜𯿐򯫥𷵀񡸝𘽝򐨊􇉿𰠗𘱝󑠎􍇱󾴔񄽎򰌅𺀏󂅎􎄏򟯰􅽠􀬀𳸠񱗺𰿠񯻡􇻟󀳰󸻎𰜈􎀟򏿵􆃱𱀉󻼁񟨕󛄏󝋫𓄤񐸎𙽰񭟜􇁛󿔛􋆰񱐊𗁏򰿾􅼾򬔌𙽀򏗢􍻎񎘏󶀞󿠁𐀠󿼌𜿟񐃾𓻐򠈅𡾐񟰆􌁀󰨅􅿀򀣸𦀿󯨆􉁑񯨏𑿐򐋱󲽐򞓥𑻰󏤈𲾠󿷶𔅏򟯰󣹛𮌋􌄾󐯛𡁎􏰣󿿯򠏽􊀰󀛿𠽯􀤇𗀯󰏾􁽐񮘝𙾀󢼎𘄠𞜊𕀲󠫷𔲟񠷾􆀿񠌒𑀠򐌈􏁿򠨀􎿐񰓶􈿰򏠅𖂟򯿵􌂁򟈅𝾟򟻰􏁁񿴂𤿀􀄂𥺏򟿼󻽿󝼌󭿐󯃯𗼏􀳳𕿟󟼂𐿐󠋽􎁡🸛𑃱򐟵𙁠񐓿𗾁񟤓􎁟򎘏􊇀򠛻𡂡󾣬𧀯񎻧𐽮񯰀􌀜􏷷􏉠򏻺󵆀򯣦񆽑󢟻𯀰𯳺𛃡򯼅𒾠񟸄􅿱񿧏􃻯󾀋􁽯󎧻􍁟󏣝󧄿񟇫􍺾򏻰𒂏󟯷􈾿󟨂𓽯򐐂𥾏񏳺𕂀񰄂􄂐𱯨𾂀󠀋𣽯󿯮􆿏򀀈􁾯򍿶􅾀򟯻𕊟򰌉𤾰񿯶􇄡󠜨􄁀򟜖𑈀𠳵𠃎񁜉􇁠򐫘𙾁񠈁􋽠󰔃𚿐򠗻𑿟򁫨󰀿󱛲􏃿󀌂𓽡򿟻􏽁𠔇􆿎􏫽􈀐𐜍􆃟𐗴􃻠𮄙􎁑񎠆􇿰񐈓󽻳𭧸𑀐񰈌𢾯􏘄􃃽򡇷𕆑𰀅𞀟􀣨􏀀򏼆􃂿򟛥􃾏󐟷𝻀򐬃􈿿򏷶􆁏򯳽􍀰𠜃𖂏󐓸󿃟񰈊𑃀񐏞𔁀𢯿󧿟󀋷󿿰󟧾󷅁浩󵃿󐃸𦿰𐋺􄿿򞣪𛾐򠻻🿟󏟰􄀁񠯻𙀯񾏪􃅟򟼅󨾟􀋽􅾠󟣽􉂮𠇺🼱񏯬𑁁𡀇𾂱󑈅𓽑񐼈􊽼򿧻𓽰󀈍𜁟󐗯󿀾􍏺􍽏􁗼𒀞󐀕𗾰򠀃𙀟򀗼􌅰񠋽􌃏򐣽􊻯򿄔𢀿󿠋𘀀򐀕􈻒򢃖󮄲𐔒𠹟𯛹􀈰񀸗𔾠򠨍𛁐񁀅􍽰𯃵􋿰𐇽𐾐򰳽𖁟򀳹󞽞񌟺𜄴򞸌𨅽󑄂􍁮򑳥󄸞򯈢󐍐𡳸󳸐򀼪񉃿󟆿􄃟󑛽𚠱󭤞𘃯񮴊󸺯󂤫󼋀𣇘𫬠񲋆󵼯񰏵󿶟񰬋􌂁𯔅𔹟鱀𒽡🄂𑄁𯗮􍁏񑧶𱻯󿧳􍄟򰳳𕾯򿰎􉀱񠯿􊾠񠇵􎁯󐇻𓾿񏟴𘁠𒄏𚁰򐸔𘁞򯌏􇃏򟬃𛿐񐛬𓾞􏰇𡿀񏸁𔃐𠣳􀽏󀐂𘾟򠏲𚃀򿼫򑂟򠤤񀈁񿧹󼻀󟟿􎆟𑀏󩾐򱠰𝀞򐄃🀯󰀅𝃯񏣿􍿯򰃹𘽿󑔆𐅀򰼏𱿿󀈇𜾟󿴤𕺑񏷹󽀿󐓿𓼂򰔗𯁡򑌉􊃲򏧾󺿏🼄𞂯󰟾𒼐򁬎󥁯󍌋􌀟򎟤􉂯󐴌𒻯񏻾􀀯񟳥􉾐򿫾􁄏򿼂􎿀򠋪𙂰񀐂𗂐󯳿𓿾򁛯󶃐𑬄󯀀󁀋𥾡򎸌󼹠򀈁􇁿󏰀𥁾󬷶􊻐񁃾􈀯𰌂𑁐򰔀𦃏󐨨𦿭󒨅𔀰񠬂􎽿򾰦𒻠񡻴𽽯򾰔󿿟󽟬𕻾󟫠𓁐񏻺𵾳񿰅𬽀񿏶𑼐򒯽𙀡򒻴􏈿󐗺𝿼򠀔𔼟𰫲􎿰򍨃􏿐􎋮󽽯򰗻􂃱򰫶𐀾򽼋􂀞􀋯𕈰򍷾󷁯񰃴𓿿𿬃𢸾򮳱𝾰𰄅󢀏󀠤𐄿򯛰🻠𠜑𔃯󾣜􊍂𑃹󡼇􌲼𫮐󨓽𠨿󛳯󧔥򷾛򴟼򎂪󞭘𠇣񟟷􈄸𗵞󏌁􍆒𞳼󺿳񡷷𴸿񀳺󿃮򯠜🐎򍫭󩂿𾸗𗅋󻷙􂢲򿔔𦺞󂛯􊂰򠨗𢽟􀿹􀽟򜨣􀺟񡘅􌵠􀈔􎮳򲴊񃀿򰠕󸽾񀌈𝿡󾰟􉻱񿫷􁽱񑛓𙀀򾳷𶽮򾋦𞁞𠇨𒂠𯴆􍿏𑧻𙿠𰯼𖁰𯴀􊿞򿀍𗺠񯰆􍿐𠐌󻻡𠘺􄽿􀓽􍂰󀗿􍽯򐔆𞼯󏼈􋼯򯿻𑅀𝻽􌀏򀛯󻿀񰨉𗺞񰌂𐿐𯴄𔼯󐈂𙀏󰋼􌁝򿤍𔾀𐄁𑽰𰇺􌀞򏇩𮃑񟜄𕂐𯬆𚉲𿄙􀂐򀘎𐿀򠻱𓺡􏤋􋀟󟧷􏾯򟸌𖺰🸂𒿑󟜍𒼐񞼃𣼐頋􋂡񐷤󾀯󿿼󽀿񰄆𣃍􀟶񎀏󾸙𞿭󿣺􋃲񐨋𚃰򟨀𥽰򞷨𕿱򂜆􍂐񏇲𒂐𯗻􊽰򟼃􎻯򾤇􋀐򟄈𒽟󏓺􉿰􀛸𚃐񟼂􁁏󐇤🇏򟟷🽰򞃹𝁏񎿶􉁮󿰁𺿐񯛳𛃿𽿮𑆠񞟾𗽐񞻲􍃁񐌀𒀀񡔄𕁯􀔦𤂏󑇾𳾿򏻷􇿎򱔘􏽐󰘀𕁯󟿵𒄿𱜤𩁰񿰩𸃍򠓽􌇽󁓺󺽿󿌈𧿯󎨓𨽠񱧾􀁿򰇶𕿏򀇸𕳿񰄊𑾐𰏷􃾐􏗼󿿐𰀂𒽐򟐍𓅿񀓽󽽐󀃿𘿐𴀁𿿡􀸼🺭򟳿𝃰󡬄􀼠🫼𘃿󃠕󝁠󀌊𗾯󿌄􉿱񰘁􏇠񟜁􄿿򠰊􎁟󰗼􉁟򰏾􉿠🸔𕾰𐃺𓼐񰇽󹽯򏸒񑂡򐳰𤹰񑄃􋾾􁇷𒿀񟸉􁃏򞣶􃿐򁘆𛀏󏄄􍁎򟳼𒁯𠌀𐀐񱠛𡽱񰟴𨾰󏧾􍁟񏸊𠺠򱿽􅼯𐇹􁽯򯓈󯿱񀫀󯾯󯟸𞂔񯌋􌼱񟸄𒁏󁓡􄿭򾨊𔁀񏧾􊼞󏳹􅵞򡌋􌂿󟤕𧄾󠧿𙃟󠋷𘃟􀰐􄼠𐣼𭿟򯿸𖾞򾄞𬿑𠐇𧽱𐛽𗁌𠓵􃻠񏨅󜅐🸻𿁣𯃴􌁀񱤓𘁿󀔆𐷽􀳼𒂯􏟻􎿎𱌅󶂀򠃼𙾎󠛺􏀀񐟿𠀟󟴆􍿐򾇲􂿠𰓢𓀐񐰇𧼡𠸊𕿠𐃿𘿯򏗱􍷯񑼑󾂀񰠑􏸟򀄘𝾿󏈁𢿠򰏸􎺐🿻􊽰񟬆􍾰𿧰􎄟򁃼𗺠񏿵𑿒󯃣􍀰򏰚􁿰󐤄􎀾󿿵􁿿􀜄𥂯򏀃𒼾򎟿𗾐分𕁟󐜄􎁐泍𐿱򯳹􆂿򐐇􆿠󏿼𘁱񠜋􏅏񠔊𝀟󐏻𤁎򱌅𓄀򟛴􂂐󯷾􏿐񐐈𒿠𰠃𡁿򰻫𨾿󀟻􂀰􁄚𒼟󟜄􋃑񏠅𝁟󐄃􏄞񏄁􁁀󀔈𢅟򁟿􁁀񀘂𕈏􀛽𫆟񏟿󦀾􀗼󷂎󮼉􂽒𽻳􊅀󐟸􃹿񓳧𕁐񴄍􆾐񯈊𐾐񿼊𑸐𯓷𓿠񐛒􁽐󰏺𓁐񿨄𒽰󠷰𗅯򐌇􏁰񰓻􎿯򞄘𔀯񯳽􉂠󀌅𔽾򀟴𐁰񟴄𔿟󞘕𵻟󐘃𑻐򠈉􊿾񀃰􉅰򮤁󺼐󿫻􅃁󏄕󵁐񿤌𓼑񿤆􍅠񽟼󷼰񰗯𬾀񀘤󾂏􀍃𗀏󯧵􀯾󁤁𘺟򠏿󵃐򞬿񂆯􏤌𜿠񱇽🾓񀸐􏈟񠇻𑿰񐸂𞂀𠯻𨿿󠌂𙂜󀜎𗴰򏰃𐿏󠔋􆻑𽘌𺾟񿋩􆽬􏿳𑂰򞴄􂅏񰀓𙂟𽔄􇅾􍨆􆁿򏗿􊀡񠈏𓼮󰳾𛿏󠌄𚁡񀤁𫀰🴆𒻿񏌅𣸰񠗺􍿐򏬌􆻠󀓵􍾏󿣾𒁯񏴁𖿀򰘇𭂠񰐁𚁀𢋢𣅠􂐅𠁏񿛿􋄐𠘍􋀾񠓽𐁮򐛾𦿿𑃺𡅠񀄉𞾽󁗾𩹐󠰈🀐񟴆󽼑󀻼󒅿𱄏𖁾񏟴𕂃񿌘󲊡򏴍𚅐񣼡񇀱򳰂󺂀񂄝𖺐𠀃􈿟񲌃􏁰򐐖𠼞󁣼􈂾􀌀􋿾񐌙𙺏򐻼𛾰󰀋􋻎𡷣􄀎􎘍𖽝􏣵󹃂򭼂𔆠󏷺􊾿񱓃𑂒𤐋􌃿󐔊􃼟򠀐𒾽󯴂􏀮󠧦􉁟󐨋󷁐񠨄𓽿􀓪􊂐򠐂𙂀󐌀𒻮𳨌󾄁񁀁🿱𠧾􁿡􀨃􊿀𰀋𣿀򰐆𵂯𑀈􊿿󟿣􈽟򰔆𡵿󰋻􎀠󰃺𘻟󀃺𘼰񯤅𕃯󱯧𕁠𠔅𓁰񠗿𒂟򐸜񖿠񟸐􌾁󠼅􌾏񐟯􉁯򏤀􈾏󐴓󦽀𣗹􏁰󀘎𘾯󎻩􇁀𰀊􂂑割𙼰񁯿󼿿񟟶𑸾񏧾𐅞󮃰𖾿󯟾􁄟󣋵􍂱񱈨𗻿򟴀𛽱򀌓𐺰񠈂􎀰򓈏􇃟􎧧򶨢󂳴񕍎򁳼𩐵񌋡򏿛򅕿󼾝󗽪𛕔񲅃🥨𨤼򏦷􃟷𐌔𬭿򯤜𓯣𜉑񳍶󿺃𑤃􊆠𑋪򑿍􀏻𹶖񒅿򝣏𜙕󌜢𗿌󂫲򇼊🌋󗿏􎀀𠏺𔿐𰋼𔿰𐄁𒁐𰃻􋿟󏨁𑀏󰓸𔿀򟗼􈿯󏷴􋁀񀀀𒽯󯷼𒁰𠈀𑀯󯗶􌿟󿳖󯼀󐳠𔎮󠷰𕊟󎫶𠾂𣨸𡽼󦬠񘹂󍓶𔾎񾌫󿿰󑷛𨳎󏤎𔺃󖏾񸅲𡁶𘵳򀿫󕍾򡇱􆌡򱣲𖉯󣊹􀿴񴘉񃋎𭟼𮃝򿻻􀪜󮷨󇇐򩎞𢻱򪖺󯽻󠯦󼇱𕊵󼍬򬸣􎊞񑟚􍈝󿠞󎽡􀻅񒼼󾘎𥾴􁠙񀵀󮔔𨽾􌨭񧌾󀇊󟼱𴰇􄼼񭣈𤄡񐈖􄿿𭻭𔂑󼣳󺂿𑌂􏀁𐷱𓾰𭰓􉇠򐫶􍿾𮼀󢿏𰗟􊅭󀐊𦹀񏸊􁹟𿔆􎹡🐧𙁭𾠦󹊑񠏧􀻱𰯥􍟼𑐅􌂀𠷷𓿐𿷷􆿏񠃽𑃏𠇯􆀟𐛻􏹠󀓵􌂠򐏽􌾰𯫸𓂟򿫺􋂯􀄂􎾀🴂􇀟󿓳􈀰񾘤􊷏𰯩󾁑񰔔󾽠򀜡􏀿򐏸𑿯򠗼𓂟󐌃𑀞򐿾𑾐𠌂􏁐𰀁􊿏󀔅𕁀𠏿𑽯󐐂􏀏򐈁􇿰񀄄𐁟􏜆𞁰𰗫􇁯񰣴􁄰𾼃􊹱򎰂𓿀򠌋𓀀񟰁􌾠刂𐀑򟜈􍁏󟻾𑾿󀋼𐿰򠴂􀿀𯷾𔃐񯫻􏂰򟴄𝁀𐃿􉾰񐫼􆿠񯴐󖓰򟗚𠀰򰇣𕆠񾻽󋔬󘆨򁦍򟪁󓬈𤦂򝝴򀀮񉂰񩕲򯍙󷠁󏀫񁿙𿟇𗿜󚠸𧽳򅔓񘙣󫤦񗽿󄟨𫉍󥼻𨲣𪠘񞂴􈲃󺣂򏇔󯱿𗼲𑘧𙿮󒜖𷷱񾏰𗅑򎬟󺁯񁋪🵏𰀂𭿡򃷴񚁐󐈽𓺑񰣱󥇟󐜄𖇐􀳰𑇯󂃊􊂣𒹃󤋠𰋔𥂮󟻯𕷻򏻥𠀏񿯾􌼟󐔉𥂟򟨂𔂀񟗻𞀡񟷻􎁟󏼁𙾾񀴀󽀟򠣿𑂿񐈃􌂂񠄍􎼟刟𯽿򿷲𤂿񁐌򙼀󢮉򑈃񾃊𦻁󒇱󱿀𯏗𒽰񝼂𢽐񿯿􏼠򠗩󖾍򯜈𒾟𐏢􊂡𐌉􄿯󠇰􈿀򟻼󻿯𯼆𜄟􀇶􁼯󮯽𣀯𠣣󰴯𿨂𖸟󠘡𐸀򯓾󹼀󑬙𜄰􍻿𳺏󯫸􏈁󰀘󬂎񀧸𚺮򠯬𮅣񠌈𣿐񯷶󷀑񠿽𙻍򐈁𩻯򀧻󹀏򯻳󩃮񾻻𭾏􋱌𝎝򍒩𞓏󞟵𖀯򟬆􆾠񀬂󼀐񠔄𐼏󟧽𖂐򠟺􄿀𰈇􉿰񡈀𤀿󏸍􍺯򀧿􉂐𠏽􃀠񿴂𙁟򟏰𚂀񑌆𵸿𿕴󢁏񀇺𕼿󮛸𣃏򟫹􁺟򑘃􇅀񠔄𑺎񎫽𫄑󏌃􄾀񟰇󲹎񡇬􆂐򐜅𪽾頩􇂓񐴉󵀰񿴊𲀰򰨁񂼐񑗱󼅐𮗽􂼀🗀𞏞󰗾𓿟󰤊𘂯󰔁🿯􀃿𐁯񿸏􏿀𰋿𕂟󀈆𐁀񟬅𘁀񏼃𒿐򠋿􏿠𐀃𐁀𠈄􍀐𰛾􍿰񰿢𶃏򝌍􃾾񯻉𖃿򮧧𞄀󑄩𪾝򁓹𢿀𰫶𑅏񡛰𗾐𐤅𕅎󠄃𖆎򯛺󲁯򰃬󰾑򀌁𗽠􍿲𘉰󠯽􇿏󏘀󐾀󒷳􍿠𠰝𘾀񾠀􌀀󐼁􍀏􏀏􆁑🰆􉿟󿼁𓿐񯗾􄃐񠛼􊽐񯸅𘿿􎔅𔽏񟻰􃂠񠐆𦺠𿴄𕺰𯫺󽀐𿠁􉀐𾗟񸯏򟉿󐽼󮴹􅄁🜉􂀟򏏦􍀁񏛼􆁏󟤄􍿐𿯺􈼠𯔀𓼰򏿼􏻐󠌄𤿠񐄓𥂎󯴁􌼿󱌒􎼯󯨁𑁟󠼁𺂰񀏻🻰񯻺􉀞󿌃𒄞򠔀𒿐񀐅𘂏󠔀𖀀𿿼𐀯򟼉𓼏􏳾𑁟则􉿿󐄆𛀟󟻸􍂏򿷾𑿀񿼁𒿠񀄀􏿰𰛫𒿰򰳝𳃿􏻾🂏󮯞𕆟󾫴󾽁񾤏􋄠򾳿𑹀򏘂𜆢񀘜󵁽򿀓󼅐򀫵𼂮󐿴𐽿򾳵𛃲򯗻􍻽󠟺𲺟🣫󩽁󱔓󴹠򐛵󳍡򁳸􎃠🿕􅀡񟷯􎿰򀃶𑀏󯸀􃿿󟸂𔾠񯣸􎂏󯴂􍿀򿿹􎀠򰜃𢀠򯯺𐽐𰌀􏅏񐠃􎀀񠄀𐁟򰃻􎀀󀜲𔏐򡌉𜻰񁣧􌰏򟛿􌀟򰐀􎾰񏤂􉿯􀄁𒾠򠐉𒁏󠔂􍾿򰌄􌼯󀬂𙿠񀤋𒀐𯴃𑻑򰇼􉻏󯯾􌀰򐫽𔃟򮬵󳍟򂔉󻺢򯒵𛩍񎯹񥮁𧰠򑑄󬑰𥝖򍵿񧠝𑦁􁁑󷾁򂫕󘇷𶂤򬵈󠠘򉠋𫟱򈲠򵬡󶮲𙟺򘎡򏠔񣖳񭐁𕁅󟑧􂕃𗌘𤻹򩿜񯶂𖀀𠔃􏀰񟸃𕀐񀌀􎿠𠔂􊀟􀐅𔂯􀄉𓂠񏜁𑀰񯼈𐁐𿼀𕽰􀜀𐾟󰀂􎿀򠀉􎀏􏛘𓅿󿧷􇁝򐼀𗻰񏧿𘁏􀔇􍼿󠓵𦀀刈􋀟򠧾𓿞􏻾𓿟򯼁􏂀􀼆𔿿󠌕𠼏񰓽􄇽󏷺𒅐񏸀𢂯򀐁􊀀𑎲􉀮󍏭􎀀򾟌𨻀񍼃􅿁🰡𥆞򂌃𢻠𾻵𧅏🨬󾻎򾤅􎁟󠠀𛽿򯃳󶿠🗿𙀲󀃶􉾍񰏸𠿏񰋱󴂂𩅅󵺡񠘖󢌰󢇰𙽒򯷣𕺝󰋱􌿯􀣽𓾀𰓽𖀯󀄁𓿀񠌈𖿿򐃽􍾠񀇿𐀠򀗹𞀐򀇿􎾐񐈀𐀏򐗺􎾠𐋾􉁯󠓿􈾠𠏾󷙠򮣾𔿀񒋆􍴱󮳳𓿿􏷿􊁀򏸄󸿰񿸀􎀰򏛾𜀠򟻽𐿯󏴁𒿯󀬊􉿯󰀋􌾟񐀁𖁐񏼃􎀀𯜀􏿟󀘌𑂏񞻺󠒏򲧹􂹓󞪁𓱐򿇶􉻰񐤄𓀡񯨁𰺯𿛾𜁐𞸭􀾟򮜆󱇟򀻹𢾒󼼘𭀰󰇺𑀡󰗾󺷸𢜀𭁎󐌃𓇡𭘸𭿮񼜳󩈀𿳕􏆵򁏟𥱑􀷯𘁯򿫯󽁯򏸁󰄁𰔆􅽰񐟫𘅠񁧽𥶑񏈈􃀎񃻢󤾯񐄄􏾞񿤁𠍷𮇽󶺠󿳼𒸯񢻃􆀰􁜎􆻀𡘛𠁋𯿽􅒁񎤍􎁿󠄁􏁟򐋼􋁰񯯼􍿿򐳮𔾠🣾𙿠񯴅𓃠𐷹𖁀𯬇𒾟𯳽𐆒񿧼􉿰񟳿𐾠񠻝𔂐򒈆󠲱򒨊🂾񿇬􏀁𿳲񉶾򥱚􍈡򮨦񳂑򟤋􏄠򍠴🵃񢬏󣒎򀌳𛂜򬜆񲿞󾺁󳺬񀏮󱉀𰰧𛹎򟗻𕼠򪬃𹅞򄨓󹄾󝞶󧺡󐧗𝷟񄿱刟󠐉𐀀𰄃􍀟󯼀𑿠𰣽𕿠𰀂𒀟󠀆𓿠򟔁􊿿󠇼𒀰󐀀􎿏刌𖿯􏼁􎀀񯜎􊀟󐃐􆹰󑯥𐎏󰸆𙂏󐿷𛁊󮒺󣅃񼻿󥑮󳌜􄴝󝿴񒃃󏌠􊔒󯤜󤾊󏴜󘁮򟎜􊽭񀔋𸹯刕􆼟򮬝𥼰򬘯񈂭𾃃𒵠󂄒󚸣򒘭𤖯񥫻󴁣򭟿𱮍񑇮􎳰🛣𗀞𒷗􅅙򟛥𸪼󿛭𕽓𥘓󩄁󡽺􊿔𯬄𦹔񮘆􊃱󡧨󜊎򇿙󲄕🼭􏇐񯸔𺌺🤅􅒯򜘆𑀲򰼳𩽮񱨁𴷟􎛱𗉯󱓿󵼿𡓮􎷞𰇮𜃂񿯺𺽟󏬯𑇀򏟻󽃀򏐁𘀐񀃬􈂏󁗪𓃒􀠎񄎏򎣤𥁞󯌤󴾽񡰄𛀎󯗽􉾟񀌆􄀠󠠆􌁿𢯸𔽐𰴊𓀰񏤐𙿠򁌋𤁰󐌘𑂰򀇿􈄯𠤂􆀰𯼁𘀰򏟿􉿯󯩂􇿠򏴂𕲿󀐀𑄐𒌛􋿰𯘀𑽠𯴃􋾰򟸀􍁰򀫽􎀏刟𘾀𿳿𘿱𿬇𝀀񐗿􋄐󿼃𕾟򿤀𚀐𠐀􁀿󰴃𒿿򎣖𑾿􀨈󸆌󏠖􎵐𿴈𒀟󠨉𓁿󠈄𘀏󀗾𐀏󟘈𓀏列􋁯󰋿􌀎򁏿􉿏򟧼𘿎󏿻􋃠򐜄􎿠🯾𛿠𯛽𖂀󱟝󷑡𮷸🇎􁐀𘻐򐈄󴟺𹸃񶲘𧮡򠯺򕲑򲐡󽘱񕺲󻩽򪟺񶔥򑶬𿞁򫜷􆣏󌢭􆅯񸟴򘅝󓣇􆕤󿎌󬕆򑠝𹾘󟾺򦶑󻠖񚫕񮂃򄙽􅂌򞇤󽃁󽿻󨊟𱨌􈸎󞬀𰃲񞘘􎈡󠓻󲽝򾰄󦿯𯖽𖁟𠌉𪹟򐇲𑾏󏈓🽀񝸜𛁎󯠍󉾀􆧌󮱂񁷊𢌰򡏥𓀀񱀁𑾿򿷻𕿯󏻼􏃀񏘍𓾰򯯻􇾮󀏪𢾯𿨀􏾯񿧯􄀮刌𖂐򀄅𑾐𯫼𫿯򰗫𙄿􏔍򛶰񑆜򑈅𝇎🷠򐏤𥂏󏸶𚂟򢄆𕂿󐠂𘀠𠨐𦾲𐯺𔂠򿬤􉼯񲣼􌁏󐐟𣁿򏻼􌿯􏯶􌿠񐌀𧿠񿷟󰻐󰀗󳴯𠰥􌀟򁴙􆂏򠰊𙅟𮯭􈾞􂨇󠅠𐓾𕸿򀏤𥀱򞐇􂅁񿴔􄺽񐻜󞂠򟼕𸺞񏯿􏇀󱏳󲀀񿴈𪿑𐈍􄷡򳏸𕄿񂜇󸶯񯟳𕄱󐐂􅀿󰋹􍿰񏏻􁿯󐀂𕀰󰣴􇃯𿿽𗿐򀃲𖄰񾳻󾾏󟷼𕽠񏴂􌾮󐋼𒁯􏸀𗿟񠐈𝀏񟧚𶶿𾥓󮼜񏛯𚷰𞧹􆼠򿰄𗃀򮧿𧼏󟴁𐄰󑌋󻻾򡇾𠂏󰃸𢃰򎨍𸽏􏷱󹅁񀈃𐹍󏀅𞿟򐃻󻿯򿀊􄃯񌻰𩆠𽄑􃆞񞫴􏶃񯨀􎀰𯜅𓀟󠀃􇀟􀀁𑁀񯻺􎾐񏰀􏾰񠃶𒀠񠌂𕀐񀄏􏀠򐄂𐀯󟿽𕁀刂􉀐񏰏𔿏󏟵𵂠濆􂀿򐛴􋾠񟿳􄹿򿟥󵃒򮄐􃾠🨈􌽿󎈔􎿿򿳼􄷀򏸀𙻱󀨓𢾰򐀛𬾿􏰀􈁞𑘃𗺏𯗿􊿠􀸍𠁏𽬄𑴯򏇫󿁯󁓹𑉞󐓺􏂐𰃹􏁏񠛽􍁏󰄁𓁠𐫨􎀐𯳼𔄀񏻺𐂟򟋴􃀏򯻫𒽟򠏿􌽰򐘃􍁠򏰅𫿟󐜀𜿯󡟮񏵐𑕌󟽽񾸚𑽰𐄇𗂠󀀍𓾮򀿹􁁠𰄀𒁿󠧲𙿠􀘂𘃰𯼀􎃎󏯮𓿯󏻫􄁯󰈁𔿠󏛳􉃐񠄂𞿟󯏷􋀏􀳪􁂰񰳶𐁯򯨇𓾏􏻾􏁿󰔅𑽰񯼃􎀿󠃾𑀰򐻳􌀟􏧿𒿀񀋻𖁰򏨀𒀀𠀅𒀠𠀂𔿀򀈅𒀟􏴂􍿐񏬏𙿟񯳎𼃟􁓽𰀀򿳰􏄠󏃱􋿏􀫻𒼁񽔗𖁏񀛻􃿰󰿟𘀯󀿯𼷏󏛿𡃡󞜦𤁟񠰄󳂿𠬃𖀞򟬈􌄯􀔍𒁞򞿾𾇝󞸘𙽰򏄁𜊜񰰖𝻿򀫷􍿏򰈁𑽰񟰁𖀐🼄􍿿󠏿𙿰񐈂𑿟󠇸𑾠񠄈𗀀𰃻𐿯􀋿􍀞󟷺􍾯󠄀􍀏􀐀􇀿󏝀𠿯󠔷𧻠򐨣􎺎󏳻𖾯򯓾𗃏󐀂𜀀𰛾𕾀𠈙𒼐񀓿􆁐𐔁􎁀𿈎􈀿󿳿􌀐񿳾𑾰󿿼􏀠񐀂􊁰浩𖁀󡜲𻅮􀈾𗺓𾬪􀦯󀋤𮣶󥥉󉗣𐍇򏊦󨅡򏳜񠜱򮁼􂚔񁦅򻏒򀀄񀼾𱡙򈥅򏚖𨾁򑢼򗪁񥜈󩶉𗴶񴢝𪏇􇽿󠟵򎬹𿜬󄰟򝵸𬒄𔿐񐏼􍁯򏼂𠿐񐋼􎀿􏴏𓿟󰐃􍁿󐈅􎀯򰫺􊁠򀄍􍿀񠈁􇁟󐏽𔀠񐔀𔀯󟿽􄿰򰗾𚃯󎌍􇻭򠨇𚆯󎿼􂁠򰋷􍿐򀛹󷁐🬇􍽠󐏮􈿏󟯾𗾐󯳹󿁠񰃾𥽯򰌆𝁟𿴂𑁀򯼁􌁐𿛾𛿐𡛼𝀯󏯬󾇏󯠌󬹝󾈕􆾯󞧧􂿀񿯚􀹂򋘃󲀏򠨇󼾑󱯁􇅟󰧷🺯󟯱𑄀񰨓𹾟򠐄􂄎򏸊𘽀󰰏𐿏򏰂􌼞򡐔𻉮󀤎𖻠􀗪􋂏򠳣𘇰򏸆𐀯򐇺𑽠刃􎀿򿰂𒿀񀷼𓀰🸃𖀀򐀀𙾠򿴊𑿐𿳽𒾠𯻿𒁏𠟷􎿯󰃿􈁏󐘆𔁐𠋪𐊠𯯴𠀟񢫐𕸁򰃮𔽰𠨀𙁠󀈇𝾠𰛽𒀀𯯸􃀀𰄃􈀏򐐄􌻰󯸐𡀠񏼚𒃠刂􌼀񿸁𓂐񯼁𗀐񿘅􄀠𐤊𯂿𢸀󽀒񟇶􎱀󿰅𒍡򯬋𷺍򲋦󟅠𐟾􅂀񃺟𠼿󀈄𞆀񟠁󾁮󯿮󝿞󰄉􈄭񿟿𫅕𭃷󳂰󏨄󾸞򡄋􊇁񒋼󹼑񥈘𩾽𭻸󾾀򢀛𕴮򀴄󺄡󾐗񚻟򿷺𜿐𼡙􁅠񟷺􂀎󠬁𨿑𰌎𲂱𰟽􌹳񠬂󸶌𢌔𱿟󐷻𓆁𯳾􂷿񞰬􍾎򫏢𖈃𡧺𘀀󞧯𖼀񟤆􄀀􎠍𝾠𿼃𑾐񞈞􌃐񠀃􋁿𠓿𞀐򀈒𠀰򐄄􎾡񀄁􋽯𠠃🀯󰟿􈂐񯴋􇼯򟌗𷳰𞘌󽑒󁸾𔬃򮨁𐀡𿨄􅿏􀌃􃀐򝛻𑾞򏀑𑿿򏓫􉁯󟫸𗿂򐻼􃁠𡀋􇽁𰌁𑂀񰔋󿿰񀐆𚾯󰫰􍼯񯗦𙵿򐈘𯹎񏫘𨆬򝣿􊀁򏬀􀂐񀔌󽁿􀇽􎹯􎧶􉁯󾫫𙵀𽰃􎺡򰣺𒀐񰔂𚿐󠄂󾽀󐜃􎄠񠔌𥿟􀫟􅽿򞟬𳽀򫗦𫅰𿼇􀊝󡏼􉀐񟋱􇿀򯳽󸀀񀄀𑽀󀏨􍄯񯛼𐽠󠔇𘀏񁯼𚀐񰄂𜁏񯯼􄀯򰜅􋿰񐈂𞿰񲄀􇂿󰈋𳯿󺧺󿄬🛼􏖐򠰆𐿐󑫻𚆎􏫽𔾠򮬁𒇁󡈃𖽀𑋶􉄀󟣼𖈞񠬋𮿀򠌌𕾿񐈀𘿠𰀂𕿯󟷽󾁐򀔕𓁐񰯦􂂏񒫼􌶭񰸛𧳎🌃􌀿񰜃𑁐񒫯𐄏񯇼𓸎󏘅𓿁🯻􏿰񯴔󪺿򾣷􉾐𠋽𕂿𿧿𘀟󟯻𐾏󟫼􅾐񏸏󾁱򀤬󨆁󬨨􉰐򏓵􊍉򯬔𕁯󏬃􎾟񭜈􈽠򠛾𔃏􀧲􏁮󀷵𞀯󟷹𨈟󁴈􋁠󀄒􈀡𠛿􃂞񰌂􈼯󐐀𛀠󯈁􌿟񽓠𮸿󋧺𷸱򿔁𪐯񎴋𑀠𰏿𔀟󀋿􌿰𰃾𑿏󏳿𑁠🿽𓀏󟸀􋀐𐃽􆿿󰄀􍿰𠈁𓀏􏬃􍿯􀇿􍿰𰃽𔀰𯛭𔼰񃧪󦿝􏛤􈼞򞬙");
static const Tensor<48,8> layer404_risk(U"𹥼􋽡󘽻􍦉򧏓󫻵󎄪񨄼𐀀𐀀𐀀𐀀𐀄򮚴񋒫򭠻𠪷񣯳󉰳󉣗󱎕􇂉񀗷𘤰񯜈򣂫󢟼񪘀𐀎𽦴𲼠𐀀򳯭񡣶𐀀𜇛񝆠󰀀𐾾򿀑𩀀𐃠󣽀򫤀𐀎󎼰󲈰𐀀𐶪򢇪𐀀𐗾񛸬񠀀𐇱􀠌񄀀𐀦𭵁󑠀𐀏񠰆𒕠𐀀񣌒򰈔𐀀𔄫𚂽󀀀𐿯񣗹𔀀𐃢󫑽񌨀𐀋􌒻𶦠𐀀𥾄񫗧𐀀🛳󢾁𐀀𐵎򑴌𝀀𐀉𒂝󢤀𐀂򣋲𕾠𐀀󱸽􀓝𐀀𝏭􊹾򠀀𐹭񴃒󯀀𐀯𰀼󱘀𐀀򿧱𣸀𐀀𦆀򐝃𐀀🋔񅻀𠀀𐀡𼜊􌀀𐁁񍃯󾸀𐀀񾨛𠿰𐀀򾳿񀜴𐀀𝖿􌻼𠀀𐽐󍌐񆀀𐃑󤾿򯼀𐀍񾁱򑟰𐀀󴵞񟧰𐀀🳶𭻵󀀀𐂡򬄈񀀀𐂺󗊯򋤀𐀋𭚱􉿠𐀀񘎊󁼋𐀀𐋿𠀴򰀀𐼡󃈏󠀀𐂁򑑼󯘀𐀀󀇲𐥰𐀀𕇀򀤌𐀀𐀀");
static const Tensor<80,8> layer404_8(U"򠭓񳸦񵜻󓖓򉯯𿞊󏝿𠠿򸦕󫿼󭬋􀀀𐀄񺂅񊷎󣜺񽨅򣲹𵐣󗨭􇎴􉻥񋠵􀜼񯜈򣂖󿃣𼁝񷀁񀈃󷆭񮈀󗶱𯀌𱡰𔤢𿄡񟰇𐕥􂛟𡽀𠃗򏿎򏈉󻀀󿴓򬶎񁸀􅾮񱲟𘅐𑄆𗴴񺪦𐆐𡋓𾴼􀃝񹽢񞥑󱀁򯼣򑷞򢜀𙀟򁅏󒡀🰆񲃬񝹞𐄟񯯙𒄻𐀃𓿟󷾁򑀍񐗶􎷿򰀀󩬐􀓥􌏀𝗳󹅎񡷦𐁠􀇝𵰎􀂁𛼥󝼥񪀏򉀁􊁟񍜀񚄓񳐋􏇐𑜑󝻣󛖻𐼀𨨆𓳲𰀂􈁎󒗑󯀌󠣭񁴾𔈀񲻂򒰈𴅰🠆򑂰򎷿𐣯𿽛󙑇򠃖󠾑򀜖󘀍򚤈󼻐󿀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀");
static const Tensor<80,32> situation404(U"􌘫𳿫𲚳􃚁𫏷󒡂󎡟񫊿񬊃򣿛񏡓􏔷򓯷󪬎󐚊򽲿񙏽񫼀򱎻􀮭򩏦𗖩񎈅𻚽𞉪񋵳񼸻󪖖𠯵򶡔󎣷񠒿񮚐𻸃񀧫󯴂񤏕򛫛񍺾񼈼󹤎󋻍񊸫󶭾򼯠𐀀𐀀𐀀𐀀𐀀𐀀𐮢𧏃󗣼񋬛񃄼𽭰𣰺򤂓󑩩􆎼񿾺񋏑󻈻󋙜󳬥񩍳󛃡󼎳񹕷񋚗򨰺򑆬𣪲򄦓򷨥򸎥񫫳񋬒𰤼񾭜󃬜񺯃󈢅󌎺𝕵񋵤󓘻𭠄󣬣󩮓󍣠󧎶󵇬񋗮𾸻񯜈򣁟򀢓𕽰򙌅􇂉񀂁񡀑𐇂񝨕􅂲񘢻󟺰񱄠񦈢𢗅󔙔򲐀𐀀𐩂􂄟񡴖􈹞󠫶񈈐򐜗󩲿򰏰􊱿𽠀𯀀𐀀􆾀򿠕𚁁𙀍􉼏򏳷􁅏򠘄󷄞𒀂𭀾򀀀𐀂򒷿𘂲񑣅𨼎𲘆􂀏񽈰󮺀򀈬𺙀𽗧𐀀𐀝𷺡񁰷𤺯󟳯񌀰𐄎􊉿򀇼𗽒󣠀󵴰𐀀𐸞𿫱󷴮򢧧𤉽򟠇񙔝񯤤𿿰򀄇򶺰򓸀𐀀𞫐󭳯򌏢󱃎𽿡𓿰󑛓􈺯񿬁𪠑񨇹󩀀𐀀󵹮󍓑󫮮𓗤󑢾񮯴􃯚񾜂􀼣򌞷􍆈𠀀𐀁󂷷󠂲񱧙󷶑𤸻񋁿󒋂󦶡𑴅󵃿񭰆𐀀𐀒𸋤𮭓𠱰򎧹󧕃󟐇𚲬󝫗󢻽򡟜󃲠𐀀𐸎𿤇􄶜񗿄𵼾󞇣񞕟𠅎񦄳񃈨􉄢𝀀𐀀𞷃𥶯𞿅𔊮򡟎𓁐񐸐󑸞󮛼𭀱󺇪􍀀𐀀𛊟򀟷𳗊󩳵򢍀󱯲􇠗󽃃𡊰𢸅𢶰𠀀𐀏򮰑𧿿𜯄񵺀𭃞󼽯򃻶󱄁󼷷󵅰𱌗𐀀𐀂𱾏񯸙𼀸𯆘񀶮񮷡򙖐񰐕𛀂󃳪🺰𐀀𐭜󠃸𓽄󸧎󽠓񐀔􄼾񆦁򑂞󔣛󾃻𿜀𐀀𐃠󴰟󽗠𫿯񽃙󫹓𳗍󽅐󱯿􆶏򱴭󞀀𐀀􂂯񿼇􈀎󲗼􁊿󠃌󗁮򟃶𫁐񿬣𴄝񐀀𐀏󠼊𕿲🤑􅅮򫧣󺸍򾬌𥂯񭗭񋽱񿟡𐀀𐀁󥷪𰃟𐷡𨄣񒅐򲜗𦠞𫔏𧅳򾓝󴯐𐀀𐹿𠀕𑅒򙸑􅹳񟤝󣾀񢨊񦄀򰄓󅙃󣴀𐀀𞧸􃸿󟜅𞶠򡅅󷽨𪐀􋄯𑩐񥯠𮋡􊀀𐀀𽆠𮋻𰁯񂟻𤍿􏘍𓾾🏦􌾀𞉛𖺟򰀀𐀁񂤒񀁐񳎷󙀜񏑃񂀰𮠸򴹬򰄒𒲾󞓻𐀀𐀟􌂽􍴍􅰳񜈉𤅿󠫷􌰬񛛫􈼞򨄋󈶰𐀀𐺁󟕿🃱𽿯􌀹񰠒􍀁𯎱򸠘𮈍󵀼񀤀𐀀𐣭󵃞򍫟󋗽񰦛󛰂𠳳𻳰񢸍󑷍񄛹𨀀𐀀𬍀󎬊𳄰󐔗𤎟󯷒󋃎򰰕𓏣񌙭􁁛񐀀𐀀󐌇󤼰󿷾𗽠򀸏𙿏󯻆􀴿󿓶󭦀򭏮𐀀𐃠󺀑򟀑𺪑󯫳񗴯𝳵𤍰󤿽󵽐𼍟񓍐𐀀𐻞󎐀􁹀񡯌🼠󮳻󜺾򑘌􋽞𐻰󳃿򯬀𐀀🗺􂿿񯓷𙹠󏺻󶻞𜯤󷀀𮘇🻁񿟱󪀀𐀀𑀐𐀁𐀀𠀀􏀐𠄁𑿰𐄀󞷭􏘀􏀏􀀀𐀀𐀁𐀀𐃿𐀀𐀀𐿿􀀁𐀀񢈱𪀏􀀀𐀀𐀂𑀠񀀂𑀀𐀁𑀐🳼𑀟󯨐𧃑𐏿􋀐𐀀𐀐𯼀𐀐𐀀𐀀𐀀􏿰𐀀𑹍􍬘𐀀𯼀𐀀𐀀𐀏􀀁𐀀𐀀𐀏􏼀𐀀𞿛􊂰🼀𐀀𐀀𐀀𐀀𐀀𐀀𐀐𐀀𐀀𐀀󹽍򀘀𐀀𐀀𐀀𐀁𑀐𐄀𐀀🼁𐀐𠀀刞󯐗􆀐🼁𐀀𐀀􏀏􀀀𐿰𐀀𐀀𐄁𑀏􏿤𔉅󯼀􏀀𐀀𐀐𯼁𒀏􀄀𐀏􀃿𑀏󰀁𐈡󯄃𐀟􀀀𐀀刁𐀀刀𑿰刃𐀀𐄀𑿿󽊾󽷯󰃾􏀀𐀀𐀀𐇾𐀏􀃿𐀀𐀁𑀀刁󳰾𡜀􏿰𐀀𐀀𠄀𐀀𐃿𐀀𐀁𐀀𐀀𐀀󯷛𵀀𐃿𐀀𐀀𑀀𯼁𐀀𠀀􏀏刟𐀀𐃌󦱰񐇿𐀀𐀀𐀐𐃿𐀀𐄀𐀀𰄁𒀟􀄀𐼾򾔖𑀐🼀𐀀𐄂𑁟􀄁𒿠𿿼𑀟󿸀𑀀𐼡􈽀񿴀𓀀𐀀𑀐🼀𑿰𠀀𐀐𐃿􏀀🼀􊂯􏯾𑀀𐀀𐀀𐃿𑀟􀃿𐀀𯼁𑿿􀄀刟􎫓􍀀🼁𐀀𐀁𒀟􏸁𑀏􀀀𓀐𠀀𐀀𐄚𐷿󠏿𐀀𐀀𐿿􏼀𐿿󰌀𑿿刟𐀀🼁𑵽󌎭􏀀𠀀𐀀𐀀𐀀𐀁􏀀𐀀𐀏􏼀𐀀𐅁򏧐𐀀𐀀𐀀𐀀𐄀𐀟􏼀𑀐𠇿𐀐刁󱷢􍘀𐿰𠀀𐀀𐀀𑀀𐃿𑿰𠀁𑀀𐄀𐿽񭯧𑀀𯼁𐀀𐀀􏀀𐃿􏀐𐀀􎿿􀃿𐿰𐇖󨹰򀀀𐀀𐀀𐀀🼀𑿰𐃿􏀀𐄀𓀰𐀀𑿭񌠷𐀐𠀀𐀀𐀀􏿰𯼀𑿰🼀𐀀𰋿𐀀𒤘󾿿􀄀𐀀𐀀􌿏􀇾􌿰𠄁𑿏󟴆𖀐𐄀𫁀󬋾𐀐𰀀𐀀刁􏀏􀇿􏀀𐃾􏀰񏼁𐀏򢭯𞀀𐀁𐀀𐀀𑿰𿸁𐿰𐀀􎀠𠈃𐀯󯼐𻆁𰃾􏀠𐀀𐀀𐀀𐀀𐀀𐀀𐄁􎿠𐃿􏁀򎣴𐀏􀀀𐀀𐃿􏿰🼁􏿰𐀁𑀐𐀀𑿰𐓭󪀯􀈀𐀀𐀀𐀀𐀀𑀟􀄀𐀐𠇾􎀀𐀀񆊢򐸁𐀀𐀀𐀏􀀀𐀀𐀀􏀀𐀁𑀠𰀀𐀟𰝋󧀀𠄀𐀀𐁢񓅍񡤸𧼝󽴌𳛕񲘬𴪎򛓴𜅯󁿯󂄠𐀀𐼏󫀖𖀝󁘒𗽜🃬𑽮󞜐􋂝񝻹􄿎􎠀𐀀𐤵󩹧񐐧󴳏𡍃񔐰󡠦󾷮󰗻𑉡󱄃􅀀𐀀𝃰񏷫𣑛󍓬𒅒󲰽񖷕򫊷􎽿򿸻􀲠򐀀𐀂򐃹󥾟󾐃𢼐񐀇𒀐𮿬󹲰𐏿𖲎󻪠𐀀𐀍𥸱򿸙𡼿񿜄𗄱𠜇𔂍󌳗􁂰𰛵󟀠𐀀𐇀򥠛󡾯򐀔𘽰𝧧􅽯󠋵𛾞󰀋𕷿𑀀𐀀𑎯􊶛󿂓𹐯󝢁򑦌𻚸򹊑򀿿𓀬𐌜󓀀𐀀򣭘𫯕򫏽𬫱􅔰򂀉𯀲򭗹𚀾򟃳𒁁󠀀𐀀񀌗󪖬𯸜󯄰𐗾􍂠򟨚𲓟񰀉􏺵𦐀𐀀𐂁򑱊򨆁󘑽񑠊􅭾򼯮𙴒𓧻􅾎򝓇󭼀𐀀𐋑󡐴𠈟񐀊􏀍񱜈𕾰򾋔򡁐񠔂󠀈𭸀𐀀𗜿񀄫񕈔󿻾񰸜񉋰񠸓󵮩󟼉𕿠񾂌􃀀𐀀􊭡򒋃􉨿󗨀󺥸񨆥򑱮󐦦𔽠🧘𴪮󠀀𐀀񼧗􆷬򈅆񵍝򊎗򲽎񋘳񑛰𠠂𗦀򒛜𐀀𐃗󖱎񰇝󀆲𐏟򶲭񏻰󼷱󀋻𔁏󋄓𡱠𐀀𐀀");
static const Tensor<80,64> context404(U"򲡄򫶡񳸳󚦧񨏒􈺧񌭰𢲽񽸈񋴯򐏋󢦱𭏤򴸀󍄔󂠾󙈄󻴦􁀛󐚑򉯘𨆘󍷨򄌾񎵆𳶮򠇓󰚍𿯗􋰦񎤣񟎽󾗘򳴡򝎃󭫔񟏘񔫿񍖶񊊽򇧂񫶜𯭫󡲜󯯁񜟈󍺴𚌽񖤂񫵱𠽫򶈥򶯛󰥺󌌓𲸽򴐁򣸉򓸳󬰴󎯛𴼒󍴦𑤽񱵣􃴀𔲣󐛷򒏖󔬮󎞧򙚼񇮿􃴚򍂫󽡋򄯞񄸢󌸠󚚽񤰳􃹴􄺃󗡫𞏧򯮐󍣅򘰼񓩣򓱕񭌳󖕛𞏛󲒡󍬬󲐾򨺘󳶛򥈳󟛒󍏌򬀯񎧙𒬻򿖝񳨑򮀓󌴡󩎡􁎿񊴽𝄺򄐼򃫮񿴳򶔈󈎬񆈷񋰶󮈺򥱹񳩈򧱣򰙺󍎤􌧬񊞊񻄺𾙍񓪬󛽃򴝉󦎨𢚊񊞩𠈻򡑊󓪢󟻣򱛍􍎨򸸏񋒖񩄺󿼂񓭫󍁣󍹴𥎺񨿭񊿨񔈻񮰼񃪰𵲣򼝞󗎩󔯃񊓆𼬺񷂞󃨒򼱳򸴇󝎥󍯍񊱇񏰺񤸍𓪎󪁃󁯡򾎦𗰉񋐽򫐺񼋟𳪂󈺓򿻚󴎩󻯵񊡏󭰺񉫂򓭈𱇣󎨝󍎧𨮟񊠶𐜻񠮏𓨸󊵳򽗟򷎢󾫃񊵙񚠺򗭼񳫖𵊓󎷾󋎠򬫢􀁓󨦽𡩁񔵐򝅾򃏁󚕩󎯞𝈾𡄌􂚐𥐂󀳮񭦲𙥳򁾺🃮󠜔󘽰󮞦𼀄𜋾󶽠󮌦򙃢񛿖󮱰􂱸𜂣􃮶􁠛󻋣𙀡󞠉􆺢򎊷󋿑򊐝𵼤𰖧󥸄񚅦򑹯򬄣򯆎񲗭𩑓𯆌󾷑񲰩󵋁󡸛񒇿񽰇󴭭򋮵󱅏󳡝𽺝󿯃񻂯񪫟𱰂񙖟󣄒򾌩򏉞󨅀񓲤򐽏󱹼񚿇󵺇􌈱󲀃󼸳𸵓񀂟󘎤󒔝򦕉󣰉󚇒򃷐󾽱񏷂󧍟󯄎򾽏򠸄􏾎򇐌𕻭𲛧􌮓񎸬󲅘𫛏񌻯񔗋򏂞񱌢󛲐񜦪󺭱񯂰񏻶𥧰𾳒򐛰񈃞󶓸󿼼󑻷􄀢񓁟󲱄𭒷􋅒􏤽󦊟񍈖𶺱󻯂󷱯񀰥𦳀񛋥򰫈𢋕򸈯󢞮𰃽󍟽󞛝󣫘𥉥񄖼󼳯񬰻􀯠􁔵􍁮􀐱򿺣󮢸󭋍􏵓󸭰򒗪󭒉񥖿񱾟􌰐𙭟󛭆􅻀񂬉񣂝򪙨󷿲񐽅𜟲񞐢􃀯󳬭𥺄񀌯𾇀񑤾𘌔񠣕󉹟񱑉򇴽󈰂𡻍򾑖󶓰򟰱񦴍𩇟󶕎򇟝􌟾񥶛󭑭󄋽󵏀񁇺📅𗾹󧇐󭟵񟰑񏴀󏋯󑶓񘾌󯈤􈎧򒐒􂅠򳘔𛽢󞐀󞆐𢬤󾐡𐯘𾐌񁨞񐃣񤓓󦊀󝇹򯆙󴥄𕿤󠰨󬅆󌍢󹃒󛬀𰖊򜄕񑮩򟊔󉿓󤼀󂶭􁸪񎏓𞤭𤥰񱋠񇸜󭲫􀷞󟮫󱅞򱌩󘂅󜠨󺄎𿀶򿇢񃛲󥆕𣃺𑤗􀯸񈥼򟗂󖆡򝓋𰉓𬀈򑌢񍴇󮭐񠇾񀷐򽧌󜧬񠣯𓽔񲐻󝹚􏠟󶮍󐓮𨉟򠨚񜱮򳼴𻂌񐐭􌿈𣏵񜍱񱰌𶓱󧣇󿂁񴇤𫋰󬻴񫒢𳈈󐾞񑐉𮾭󯠱񦾁󝗺󥲼𯈂󾈢𬨳𝺢󟬹񨄌񚙂󦻰𑵙𩲯񉛰𺜿𩧦􅸘𫘊򧉓򾁁󰟰򮏸񄺢𢼶󷰽󾼃🿇􇼃򧊽󎗨󃌚𒩍󊃄󃼳𲑠𒌊𯀿񎋌񏺭𳣹􈾾𐔨􀳅󹌼󳀊񕔷𿆮򭕀􁿝𰠂𼻒𼻫􅳩𝰡󗂃񾷄𒎫󐫰󧩴򭻷򿅯󣋻򩈽􏃥󔃿򎠵񃷻􏿑𥮒񋐰𞀕𖜦𸈠𞿰򏼀񐬆󫎅򁛍𪉆򳘮󵭿񝐺򧶓񄣮􉃰󑜡􀝵𭡙󫋄𣠚񌍍񀓯𐆾𮪸𸅟󱔡𢈓򀩐󹇴򞐣񔵭򒭟𽺦󓱟󲹐󂌲񴈰󳰗𧐽򁠈󡁳񠀄󟐍򐣧􊿱򤂲󳸬󠀾󦄲􁐫󤌲񬭀𪹙𑐍𹶣򡷹􎶚󾷬𭯟񃲭񟕍􌄔􌂚򭔽𰼝򮡄򲁏𐫧𣽣𒿝𜼴󍹓󻶍򀴅𘹤񖈖񔾌󓻼􅍍񳐑񅋛򌟎󬾤󢣗𢹾񁏟񐈿󟍎󢬭󠺖𵼚򯥤󣮅󛓠󾥕񔢿󗟻񁿊򸪯򎪥񉄲񚶾󹆢񄤡񤃠󃳄𙽟󟄝񋆁򼿱𴶾𮝤󾱪𑾺󮖎񮧨򿹪񕗝𑽜񋜇󯁂󳝔􎅚񤩚𸶲󖄕񑋾􌹍􊑔􏃌򏻀򪲐󼟱񈄫𱊄𼬮𰏔𢄁񚽢񍴹񝌟򑄄򏈏􍪺𒖟󡜇𵎟𴛘󥀮񩂡󝱴𾯋𤣲󙣻𓘿󀐋򿆖򏸗􁳌񄼕񗴎񮷘􍦞򃧶񥳢𜥪𠾜񑋍򅆱򹭅򔬿󼚼󆴁󏐜𓋳񌌏􍫰񑬸􈶏󢏸񘉤󿗵񜲃𠻯󱋞񡰇󴺎񭓖𛿵𮉜񟉢񁗌򑿭󁃼񎉍󳇧𦿜󍸪󵅌󬖿󱌍򝼄󆘮𯌉󺮎󞼲񦊱󇿲󈅁򐛤𠅥򮠊𝌎󐓉񜹿𽷚􍁟򱀉񤄀󌵹󘼱󞽌󔄲򝤴𬱪񢮘񩐍𠤜𳀮󓤢󇒞󣓑񻷀񽶠􃀮𠼌𗺄񥐅񓌢𲋟󤩻𠡖󐸬󂙃𕿚񼓩񈃿𳪽􅠗😅𔈢󟀜󽃱񓉢󉱕񀥝􂉝𫮩󳴱𵟀􌒲􊎵󙍣𻹊򙽡򏢻󯄎񾈤𻵑󬀿𠎥򀨌󤀌򑈼𨄯󡐂󷁲򾳬󡌣𑗾󖾠󠰔𱳠򃄯𰴌𭃀񂁰󼜞񐔯󰫝􇀐򤏕􆆻𾘐𣾁򎇭󈱑󑣧񃄑񟟶𽲠񃲁񡬳𡼪󸽄򵴄񥌅򸄐𯀡󒫦򏅿򍏲󗳲򔈺𖌯򠃨𑍾򥼿񆄽🐥򹫱򝗥󞮿𔢜򘮩򆊻𬾜񖲽񓖒񥳠񀻝񄬌􌷢򁼂􋳠򠣦󒎠򯜿𯌗􁸘􉴌󞏾􍷡𣏞󡟲𢀬􅈠򯸶󜽿𰠟󦈼񡤹󥿑𞬻􄋽𓨘󳍝򾫸񉃂򐳚񷏫򑜕􃉁󲇟𗶞󃓛􏉋𮯈𳷓󏬼󒴽񀰱𣗮󒴇𘲡𮍰񂆤􎨥􃸞򽇒󯅾𾭧󷖙񬠀񇭰􌇚𑶑򼴒󸻲󽿾𫊛񍲁𴬈𯔘𭓏󑭅񪼑󛴦󊞪񃿻󥄘𯖊􁱽𽗡񓳀𒦯񏼍󧗗𫷁󽈁󮫒󴻰󪾀􀝐𨎢򻮾󋽥񋉒𛼯񑨑󭼚􊰙𰀟񌗗󀺬󒘗󿀁񰻺񆲬򀘗𹑤𮔽󭵃񍟸󑿦𱪵􏃅񔣤𴬃󜯂󅀣򃌌򺷮󔛨𴎡𮳮񎗪񏏝󗚛𞫿񮸟򶙋󟉾򑳌𹎀񳕤񖑴􄄲񌬲񄬖񐃭󞮾𕂌􏫒󬽟񟀆𠆅򞓠󿰰􁿵񞆮󢳹񱋒𡰖󾊽򀜪󹃐񯸀󣍏񱰮􉁚񋇽񊀢󮻌𲅌񥤼𼈞􀢺񷌳򀥏𪺞󲘀𭻿񏈥񪅁񝔑􋽡󂰉𶉁񾘑𠀉󁈀󍐛􀋧𐴯򏰧񆲣󌤨󡳗􎻲󞈱񳸣񰇩𷿼𿁁򭴧󤂭񶂲򮿃𰢢񃹙􀀑󾱱񮩐􃇉󡬱󿉁񥜿𴗥𿀗񠰏񕸦􅵀𝐁򄶓􂋃𙶶򁫳򏙌􆫡񘶦𰢱𒁎𡟕񌯀񿘑񣗾󑷿􅀌󼟏𧭁󽄔󶜆񡬺󤶵񐇲𱻏񒄩𡍕􄴟󾍍󶀡󹕾󿫼񊁴񟡊󿞁𠸪􁹤񔙅𯍾񓔿񯇯񯀸𻾐𳟴񏚏񞇸񉹿񒓒𧇞󽼇󸋳󿔀􄖞򳯙􄂠򾴈󶂡񠶽󾼅񞷬𰇾򀳩󯌰򎡁񄍒𭝓󬂭𔨱񴈐󓜶􏾡򰔨񅳏񱨙񤋍򽐆񂋀𠏎𒇔𞧛񂅑󔿽𡰍󐳣󎒟񬟛񁈮𯇀𱳱񭰣񻴤􍴙󬽞򝤬􋇭񲜢󧈓򍟡𫀽򟺱󦼞򟝵𳑡󟯦󯘽󽒘󽶾򢯅󯿯𜵭򳾒񤴿񆇚򲌈𺔟򑛌󫼽󳀇򼈟􏔘񌟱򦔜󚆥􄘐񀳴򎤊𘑢񞥑󓸃򳷊󴿜񯸁򾷏󨬗󺈯򥗊𔖲󐈤󦮐򭀫񄶴񀀁񔸥񝗐𾶚񩃙𣼟𲛖󦉣񑷷𓐆񐿔񊠝񁢿󴮷􉣽񄀐򾏔󸁍󴕨󿃂򂿋󓅤񳀦𢔝󀼶򑮎򌰣𚍧􀫋􌬟򓸈𙒋񾰘𖭠񟐜󤗬𳵰󺾲񮔚󔊧􄛣񌣌򝁻𹕐󀕍񨱏󏴂󍇛򍇂𱂧񿛤𻻯񟹯𖏩򎇓𮃜󯯫񠂐𝄌󍺓󲑆󜖌󗼶󦿛󧄁􅹒򀋏󜅡𠁮𓴵𲰌􆇳󁅔𝯿񁋫󤍟񟧿𪯱􄘤󷀪򠷴󦉀򍤡󷼌󆀾𝰳񆜶񇁐󰷀󧍟񛛉𐸿𼕥񴖱򣨉󒔳󬏪𧍌􎯟󻷞󮴋񢒖򞌏󂰲񾅙򷺿򗿊󻽞󱈛𦃅񿀾􆗠񾗍񃑠􍦻𳿊󡸶𳳐󈹒𘏅򟰯񽅬􂽃󽿰􁜗𮽎񳤖񣋞񳈃󝴛򠇚󍍮򢣢񒍀򏴠󾋑򒘀񝌹􌓪󱆼󍏿𭎾򻤊𜆁󴨞򑺰򒔑󯄑🶾𷰊􂤮􉷑񿡚󛲼𬸝󙒳񸄔𐅱򾅄󹾿󼭒󚉐򼷬򧸘􁔝񉁍򥪢𿯌󴸌󧟜򭋣򔄶򓊿𑙰󁧐񋴑𿘈𓋱𴨃񜖿񯍀򯲭󋱆񐔐󃃱𲺤𝧈򥾰󚐵􊩜𼈆񛸟񟛐󳉛󎬸񗵠񂸇𨼯𭿈𑋍򑉢󻾕󚿙󸬄𴖠񃻥򽈟󨹑񓢶򫻲񭓌􇀮򮈋𙊷񶀄𓴾򎗙􊏪𭆷񆾡򌝿󶈤󟌞󏈂񛩜􆛫􀏒𼄜򿓋󴀛􀍇𠷳𹳡󷇳񝄅󶊳񥌛𵴅󸪢􉃄𭇫󥈋񋗘𮡃􀄔􃉯򴺹󦑼𴉍󰦦򲩨𲀍󏨥󭯓𨑝󄄞񄼫󿊬􁐐􍽜󜏅􁵿񌸶򖋝𧼁􅯆󖏞񠽵󔀹󪎽󡡜𵎂򌯰񑭀򳍐񉼬񎟉񃛼򂁘򑸦񡊺񑌍񾷰󕗯񃜠𐺕񕋽􀼇􏘖򞻟󖧡򯳾󱵘𒄑򵮳񣏡󢃭𯟂򿵗🇃󭔻􊓿񾧪񳪱򑈣󖘟􋰺򏍽񃠿𠆃񯡎񙒯𽛔𮂟򢷑񛉒򳾧􄿀򝏛󜿌󴷈󪎆򂌃𠽬󢳑𴵰󝘬𘔡򁾜𥺰𜣹𡗋񝇇񎇟􎸪󰼥𣤣󞽤񁭿𖄑򰧁󠶇􄸶񦏕򐁡􀭱󭭘􀙀󞖳񑌎󤕉󷴆򁯮󶈭񩬬𬈲򑭥󁇟𝌤񞶰󿏩󫺱񼚼󱐆𿳢󶺞񠗅𮔒񶀹𦎓񴯠󛽺𮶌􍿿򥼚􈩽󛗃󠬉𿨳񊳞񎼑񟰏򣂦󶓺񅡱񱀀񯬴򺊺񊛫𭃬񝫧󯹁񑇘񧕄𭰑򫂶𤁣񅽑𾧎񆈿󛿕𣄐𒫴񞿡𤎱󒇳󀃶􆐗􀂱򸾫󳜛𖈂񂢥𙰍񯸹񆃒󾟔󽀷򱈼񬾁񍏽󽱼󹠩􎄞􋏺򑐱􄑃񂹊𠪳򗃳𥝃󝿔𮛸𺁔󎗼񊀒𢖼񂠱󻥏󶂘𮋀󙶿򁸸󦽬󶸉򼭶󤯩񊸏󒑐𯌓񎛚􌔤𲓶􅕭𼗫􈁭򯴞󧼣􋻛𓏢𐴭󣮯𜧮𙃓󔑕𮓭󝕚񦉠񔧄󣲥𓦥󚉾𡓕񃽡𽋚󯆾𓬥񇲏󯵠𧿤񊃬򜉲󥘴𻼏𢌽􂂵񔫢𶕒򟌷򚗮󽼤󢃴񅔈󃀯󷾻񏳭𚬒󛓫񽻵񍹀򱾚𯼜򧐎򏁄𓀛񵀁򦷮󒯆𰼊񠡤񓣕𸫃𸱝񓆤򣋼񢇎񯴴􊱑򱐳񆆪񂭉󯈾򪔫󄺖񑜺򏏐󺔏􉓠񾸯󬽃򲼙򑿯򳴊񀭑𮟮𚊋򼑃򡟠󝼇󺬜󃢽񈫎𿈇򼔏𰜕𰽔򌳤񏿞񞺽󪐁񥣻񝶂򣜁񫚤򤃰񁚯񰥆󩇫𤷭񙁣񠇒𠊐񜾭􎾚􃤜񐁢򳤙𱺎󤠷𧐱𱇦𿬞򙋿󥭰󮀟򏶲𼠝񈴵񿍏񴐓򒯮􉶱􃖴󮰟󿧰򑈃󛲾𵤻򲓷󧹯򃃉𜎀𱬴񣉟𱣫񌅇򱁆􍖍񟈏𣿔񟸗𦂾󟐢􆄰𐃰𝄐𒔓􍋟󁳻􅼿򠛤󲅠򞬖􌂮򁻸𖂿󾰌􍁰󯐍𨂡𠗸􆃐󏓻􍁟𰰌𜂐𰧾𐁠񐜅𛾠𠘉􅄟󱧼󼂯񯟶􂈐𠤆􍾎󏐉𖾿񿯸𖽀初𤾠򠧨𑀀򠳪􃀀𮸂􆁍󟳴𕼟󁏴𪈱𱌖𚽐񀘏􋉎󟀇𤃰󏗴󹿰򀇲􍾠𿴐𕁰񿟹􏂞󰌒󷸠𾸄🿏򀂷𝄠𰣱􍈿􎄯𚿏󰋪𺀯󯯷𒂏򠯫󿿯􎏯𲂰񠌄𑾡􏔅𨇰𒗻𐾀򯨌󫀽􀯫󵀁􀈅𔂿𑧸􍆿򑤇𔁟󐠀􋻐􀀊􆿀🧾􉿠򰋻􇁰񿰅𗾠񐛼𔂏󯼂𖂀򠠉􄿟򰇸􍀀񯤀𚿠򿨁𖀿򿏻𚀐򟋜􋂏󰀇𠂀񡸀𒽏󠗺𒼐󿄤􎽏󏓬􇿂🟻􌂏򞯤􍀀𡌀􎂯򰟿𰆯򀨑𔿯󰄖􂈟󁣽􎽿󿏾􈿿𿄉􃽐񐐘𗃞􎳸󭈏𿿨󚾏󟀂𛊎򠄖󾂏񞄓􎽐򠏹􎀀񿣻𜻢𿼈􂾐񁀉󌼾񀗰𚼏򠣩𛿿񎌐󾅐񟫢􇅰򟌞𙿑񠔗𒃿򐻿󾃿񀠆𔁰󑀚􊇰򐿹𑻿򁤖𖹠򠯼󽻮􀣊􏷡𯴐􃽠󏈁𙁰󁃿𥀠񁀛𚆯􏜀󶀟񿠓𗃀󡀕𞺠񰧷𚇠𯐝𔾟򎨆􉿟󏸄󾁀󮴂𠁰𐐓󺀱񎈏󷻐򯏷􊇏񐐉𕄿򱃳󶿾󒋻𦾯򟜅􍼯󢿱𕇟𐈂󾄯󿴩􉿐🴗𚺠񮄝􋻿􀋽𙸁🱑􊀿󐀁𘹱🬑𑁐𠬀􋁡񯔎􏼿󞯥𒀠񐄁󳾂𐈅􉀮򁏥􁂏󀣪􉿯򐄕𦂯񠇺􊷠𰜂𘁰󁣶𐹮򮃷𚿰🯹𐾯񟻼􉂀񐟶􌾿򟗼􂿟󿤊𔾟󯿻𒿿󟟽􍀿񠤀𒀏󯯹𐁀𯷷􎿟󿰂󳿟󐇾𒂐󰋼􌀠񀳶󿀠񏜁􈻠𯯺𐿠𿟯𒻟􀓻󵿐𰯽𖀏􏬑􊀠񐄈𑿿񀋼𓿏򯜀𓾿󠄌𗻯򰈀𖆐񟻶􅷟󏈊􇀡򟣰𓾏𠸚𑅎񐗬􋼡񲀧󾾯󯬓𡺢񀻸󒆯򟤌􃿎󠋵𭿐󞫺􇺱𮟷𞄞󱋸🀀󐇻􌾏󠓿𑃠򞟼𗄎𰳮𷽟񰏯𢾱񞴆􎿟񀳻𠂮񯼖􎿟𿧡𙶯󀠅𞀟񐔓𓽿򐧥􎁟򠫿􌁡𯗸󶿀𞼓󶃿󎜄􅁞󱃩􎀏󰼄𣀝󿷸𛿀񀴎􍈎𠘋𞀐򯻱󾼯􍛪𡼡񰏯𖳐񟟵􍄠򡤒𠅰");
static const Tensor<14,64> time404(U"𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐸂󭤻򦬑󣬈𳔓󐙭𼏁𜜈񌭸󵐼𥫳󳲥󬰃󄛠𯎺򶾒񌘭𥠼񤘂󓱩󜋃󘮨񳏎񍰯񌷄򲸼󗳟򣭁򞏣󔨴򽎵𤭂񌃗񳘼󑒀񣲂򶉳󋷨򤎶򕪇񌏲󳄼󽅲𓱵񯬳󃚫𺏂򭁷񋏃𨌻򰽛񃩗𼘳󀏂𧏉󢘡񋍇󿄻𤓑󣮰񱶓󂶰񼏂𿭎񌑷񹨻񳠆򳱘񏦣󐲥󐎽󮸰񌩾𲌼򷆞󣭲󩥓󝺰򈏂񍒰񌍺񟤻񹈈󳮦񱉓󗇇󹎰𚎲񋟴𐸼򈣕񳳧򰳳󎻑𷏎󵤏񌉃𸘻𲍀󓰩𱼣󏶗󖎰𿄇𪀲򮧵򚺀􀛟􊶠򾨤򷺀𢯎𲄎󎈥􀮗󙦔􊟿󼨔𝁎󜯏𲿌𒸉􊁾󜛏󯏍򍣺􅼢󱿞𗿝󰛩𫽿󿥸𖅲𱠎𝁭󱑖󿇠􇴼􏿀󊄖𛐒󴟱󄁦򠓵􄄑񰏔𭆾􏄃􈂼򲋁𳽠𠏾􋽁󐤂󲶏򡬓🽠𧌏􋇿􀃛󶿠򎸕􉁏򯬁𗀲񰂳񆇌󯎸󥌀󿛬󑀯򭨜􍇏񎧻􌵁򜌧󧀁򐇿𴼝񬜊񔻐򟗱󭱃󐼑𪃾󏟨𐅃󡬔𛿮򞨙𠢰𛨠񀪞򐼍􅷯𾟑𧋡󟳽𥺟󎻨󢊌󰳈𹅞򼨹󣶞񢺶􀹿𯘌󢉠񰠅𓼿󑋛󰏠򿌤񙹟󰿵󡺂󃽐󐼂󜶧𮁀񡀏𰆾􏯦󺂏񁿇𦼁󮬢𓃼򟼐󸸒򂃰񀻠󡏓󮻟򮐅𛹠􎀴򜁯𠘶򉁐򾈵𭾧􁆭󫚫򾠐𫃠򍷀􎆽򔧿󱂼𑯯􁂭𿐓𺇮𿛞󒹕𮿔𩬮񰥭󜃃򯧁󽴑󺖁𛠞򷽿􌆊􋸊𐵒񹗴󂊡𪛨󴺫򐢁𤼾򾨖𒊀򭣡񝼪󯟂𲅯򪛓𳟾򡧞𓹺򆗺𦈞󏿏󼵯𫜌𚀕񲐆𬵯񑠃񧚌񮽢󸴂🣿󘷾󀘣󐄟􎫱𘇏񈄤󅀲񯄟񅀾󫐭񷵯󯼝𘤎󠇺𧻠򼳤􃄮񱳶񍕴􏌓􍏰񢠹򋠟􂊴󿌰𞢨󭹳򠿔񖼎򾬛􉼍񀗒𞀁񝫬􈸚𡐩􍀀񿣳󙊐𑨖𠉿󐃕𫽯󰜈𫊐󁛲𦾱񡪴󭹇𭸶񍂰󁣵􁗎񝴯􌽯󭑈𑲜򍰆󞁏𰼚𴀁񂣷􍂡󁳉򑄏𮗩􍿀􎯱󓷱򔄇𤃿󡕛𥟼󵀘𷰼𗼢𞿪󠋝񈽀𱠖􁿼񻇣󰹠𝯆𦀗􀸈󰱯򑜌𚾰󮃏󾂝𮳲󔁮񀎼󺀳𣄸􏷮󆰀𐗘𮘎󔬴򎿾𳠟򭸧􆼡򀃤𔀍󭬊󴺍򀔖󰄳𬤋󮀓񴓈񎐳󁎽󙰭􃒸񖬥򬛖󘸱񒼸󪺱񓏻𛔿񢋝򑹢󴐹򟵬񏩁󠙃񋜸󅎻󾓌𝵮𴠸􍊼󣪁𰟷􈅿򏟸󸆁򑠗􈅿򑟸񸆦򑑣񷾁򑟷􌪰󂀇􊒡􉟷􇾗򑠟򧾁򏟸𧾁򏠟񨅿򑠗􇾹򏠗􀀀");
static const Tensor<64,32> tail404(U"𥏝𳷪񅎓󧿥򾏖򇣇񍨞򐎽󹊈񣴊򌰫󜔎󷯜𴯰񌝒󜠽󉟖򃵼򼻋󒏏󺏞󅧦󍂾𘼼𺉨򓵅󀱣󫷬򬏗񮿿񌡏񨊼󣯷󣷽𑀃󳏈􋏖񪛃󍌪񖄼󟀃򳴀򔃻󧠿󒎵񏤕񎳈󗪽𣓤󃲙򓙳󺏩򅎽􄴸񋆛𹌻񍉦񓭳𕌳󀾢񎎲󝜸񋬛񑨻𳗣􃭂񿩃󈊂񠎲񖝶񋝑򆈻򮙾񓩲󹔳󍅤𩎻򪬬񋅦򡬻򆇶񳬎󵕳󅖱񐎳񨐨񋊧򟼺񱡁𳭠󲚓󌊁𱎺򂤒񋢌񳄻񴺰򓭉󥉓󁽪񕎵󽐮񋽰𝈂𑇺󾬜𣴲𝿴𚅌𼾾𝻍󯈕𑆟𡮩𛴐򐻫󱇒𒛋􂸐񰰓𸾑񮈥󓁑󐚻󧅰􎣢𻮁񟋱񚃱񏠳󶾀󭧊𽺟򡋜򳎯󢼚𕾽𭠖𧏱󑍌񲐰􏠇󲉮񎇤񧶄񐘟𜻃򟰪󘂦󭧖񬃅򗴩󩀞񟴑𩹏󯀷𧄰𲣔󷂡𑻺󯽒𢠛𗉀񂣺󨕞󍴿񃅜񍇜𦽑񏸯󳌑󣀮󟎂󠫯𥉿󬌝󽐅􀞍󦰻􁧭𺽢𯹜􉁏򲐚𨱻񎩌񆍝󱻟󓵐񒤤󣗤󱬏񴐣󝋯󦑤𙬋󊵏󠆜󱏁񵓕󟚻󜋖򴯰񱤕𒒏󎣪𻄐񿨨󨽮󀄗𗃯󠜑􅇯򀰪񜆑󹻪􉻃񄷳򑌾򧄐𽊱񪴍𨋮񍅓𤾢񝟛󄴆񠅧񨬡񠦡򭶏󌄗󪋋􀘴𶉲󯋳𠟼󞯠􈄓񒐘􌊒򂇘􆾏𭰆󽏝򮒮𕴢󟈦󻀢񾷌􁫑򟟶񘇠󒛲𙱞񡌑𷑿󳏴񐈯񰘤󼶡󍨱𝁝􃿿𑏓󲔪󔠓󿿖񎂿𮈷𴏰𡋅𮽳𢉒󸁍򏹝𼺢󋴉񪷑񭇵񍒾𫼜񮊡򞘷􌍾񲷥󱶏𣍌𶖔򲟋񝾻񠇜𐇄񊰷񐉀򓇲𾋢󏛺󲀞󲐖󻮐㒹󯁏񠼫􄁲򯵙𵊠񲉈􈄠󁣑󮹣𽀈󠮱񏔡񔃲􀸥񭹠󠫊𾋾񳴿𵳐𱁔򑉴𷧚򏽃󣧅𶀠򻿧𴃪񷋸𣑀򘡁􀪂򬵐𦋟񑻿񗶿񞏿𪯹󠋠𫿯񟔂񟆱𽟭񽇑𿏝𡲣򌜛󔂝񱏔𠊁򮌜󯾟󡴀󹂐𳜐􀑉󽀺𞄚󎯕𡬵򥩆󹍃󏐋𧇵󐨿󗠒򸤬󮿴񎐝𾭎򏧱󿼌񿱂𣵎񡛿󭱾󤏛񄼿󾤈𰸠񽐋񼳛􂔏𕀱𒜒􆷾񏘓󫉿󽨊􏃡񺄪󨊰𡴞𒊎򣈂𴕀򳻹󴴎򽈪􊽺󡄇򺄰𯟴󧿱򁰃󭅯񞰄𢷳򒳮򬁰򽐣󍲎񎄿󬉙𰞴򱅰򠷲𙆃򯭖𿉪𩲴򑸲􍼆𗎏􍠗𴀎󲌒󿿼򻫖𾍍񂓗􊏬񐲵󜆰񃿊󮅁𐹟񍋽󽯛􁏏񿄉񣔂󓋮􌔢򥬦񆯒𳓱𕁯󨅊󩀟򏷏𑊒𷿞񪻄񰯉񐼓󋦪𝊠򐜳󒫱󭿾𫒌󻗵𒿔񲨰󠀮񣂵󥁣󋿫𱂃񀻓􀌟𰏷򰈑𒧦󩭬򏈕􏿲񂺜򻸟󎼞󪳂􏩑𧻬񠧚󛅻񫫞𐶀𰐭󚆰󸇼𡆁􁃺𐃼𳌙􊶃󐤅󯊡󾣮󼽾󂀛𳁠򱻭𢪏򣠜󳸂򠓪𛂲򃓉𸈒󮼨𦏡򼨆𜍏󭼸𥵠󃧋𩋴򴔀𘔂񏨆𐅝𗗖􁊭򪤵󾏽򴏂󖹻􎏾𡼰񋷮𹶏񉸝򵻐󿔓񃔭󌳭󲀏񿌀󄶎󏟳󹽌򯄀󡫜񾗯𝋿󐛳󈇎񜴜񛂓󑬢򧏿񰸎𳸭񟺿񇲓𴬂񘼰􃿙𻈮󞟟󙟱󡬲𧇟󲈇󳸲󜠣󱲝򁘊󥻮򀌤񔂿󜐏󷒎򄌱􌹁󾁌󷽒򔯂񨅭񱾰񐅋񫫏󦸭򵧙񕋐񲵐𤆟񠴊􇋞񁌰󱷅𢐐󜼬򡟐􎃟򜤔񛷓𱧇𔎮񡀎󲑠𯯪𤿲󭏻􍳼򫤃񢾰򬿾𓅤񍏸񅳑󢜧𹁑󡰑󮌰󠫰𑂽񤋃󿁜򵐝񴓽􄜛񀎭𒚁󧄡􄃱񕳳󻡱񃂬򄯐󶋝𻼫񗒞󋄿𖉍𒁏򹟧􎃠󵇲𗢢𵅯󷼤󮇢𮸺󎚄񢍿󃰲󂡿󗒯󎔆𽑝򬜭𗽋􀯡󞃤򑄊󶵀򙇰𨁣񨇄􌹅񸿸𵼌񾌨𷾮󣏙󡽠񏌜􏻩󑪳𡴚􂬟󻇂񲈘󒻓𿬕𮖃󓇋𧱥󦮾𥵿󜰐󏩥𶍋󾡱񺃗󰠞򛵻򂀄𢋐󳲳􈷒򽿮򓓤𫁽򑶁𐱡󶻈󅎿񗏻𤪀񿺶񖼴𰸎󍿒𫣏𘾒󩏀󺈐򡔣񖁢񮟦񡹮󿼇𔂁𲬝񊠓򂛶𔌭񏄉󶔀󰟰𓈂󀅭󱏽𐍳󅤃񂝂󶉝𣫭񊗲񟀑󿼍򸨌񵉃󞎴𖠓𼾨󮂕򃈂𐃎􏀉󎅞󳧾𺴠𭃯􃾱𓜖񅈑򰨷𣼺󃃢𐒂񐤸󷊄񾓶􏾐𑇿𪧯򡀊􄂯􀠪󊆠𴛔𯬞󟟶񗳄񿓶󂭎󴇱𢊭𱛱񁆟󌣸򹅺񴌆񄍏񭿂𘆆𰱿򯗾񷽿򤵈򼃬𱬾񤙿򏺭񿲶򑰔񬮣𿙰򯃵𤀟񾀐􅲫󿪠𧺭򁛃󵼎𢏝󥓭񢄊𠀁𝬲𵟽򂐛󿑥􂄠򑯈𡳧󇻝𷡶𥍿񥖎𙒡񡌏񡀹󑓃􊹣񭱉񰗎􂸏􄒼񑤬𒂞񙫺󠐏󽱵򑛓򟀦𦆎𿓑𛀾􎗻𻅢򯰆񐇎񟴑𔴴󡯼🻣񮈂𫋀𭴬󔀼񰄵􎴑񟸖𻷯𱇵􅀲󁞟𐽟󐏶񬒯񱇹𯵀򱸣􌶰򒊨𚁂󝫠􈲭򿷧񊿮𱖻󖋯񲼨􅿃򝸑􉃒󂐔𑺐𾯑𓊑򽧕􆃭󞛐񂭭𱔬󑅀򰠱󿹴񜐴񊓏򀴏󫷫󃰱􀀭𝏤󞒝񫔨𤗰񲬅􃲃񯜷𫀏󉇢󽻯󏘏󈩣򳟮􂦒󽫑򊸜𥐚󡻧񣄺򵂼񇍂𕿑򊇕󽠐𤹅񶼬򅒺􉁟񒠌𛒍􁰀");
static const Tensor<32,8> out404(U"񏦿񓴟𮍳󢲺򧏁񖀝󍽴𰲽󪥆񛸀𐀀𐀀𐀍𓾳񋹕󙸻𺠢𓬵􆢓󏈐񬎷򼩻񋗷𘤰񯜈򣃾񾂞򑿫𐀏𢐉񎀝󀀀𥾙𘟬𕀀𑃏󲐗􎬀𐵞󋏋󠫰𐀱􆽔򮔕𐀊񍑍􉅯󐀀󻓃򟐯񋀀🇄񝽔𻌀𐼬󱹿񚁀𐀓󞍽󯀪𐀎򎀗𝷡𐀀𱼩󽣾􉀀𒓳𡲰򧼀𐁼󊸤󎾀𐃠􄊮񉙎𐀍󖄾𕘽󐀀󛉠󞯀𜀀𘆁󌴼󬬀𐉀󿰕񃉀𐀺󼺾𚆹𐀌򮕓𬸡񰀀𱿮􁯣􆀀𐛇񕭣򭸀𐇯󁄔񾌐𐀦󴻼򍬷𐀏񎡿󪲵𰀀𽹗򒊴􎀀𜠛򞼒😀𐲏񨯒𩁰𐀂𽴳񴫧𐀎򣃕񍙡𰀀");
struct Param{
    float mu[D],sd[D],config[64];
    Param(){
        TensorBytes r{U"򕂭񃾆𼓋󻄔򣏠𐀀𐠔񲠽𐀀𐃣𭎣􄕾񭏶􉌥񎅷𱨾󊑛񣻸󁩓􍠧򨏶񀽱񏫞󋠾񄲱򃾿񔸣󚛹򛯐𐀀𐃷򒄾𐀀𐀀𐀀𝛮񾏲񝣄񍪇󀆿𐀀𐁑񤄳󰀀𐀇񢆃񍑸󮬿🛁󣸷󰛣􀀀𐀁񚉘񌀀𐀀𩜠򣫞񛻳􏞼񝏊􇜆񍀀𐀀𾣰񳴀𐀀𛿶򂎾𾾵񏚻󚘽񍲫񳷥򇬃󀀀𐀏󭀝񎓍󰨽𐀀𐂏񦭳󪚲񽏔𑄛񍒢𵨽􃡜򃟳򕱳񴊃󙏍󼐐񏰅񀴿󉫍򃹅񜹃󴝎񿏰𐸤񎶙󸜾𻄩󣸠񚱓󷫇򞏕𷚇񎒸󁰽򩌍󓶅񵤳󰟫󿏞񾇅񎌭󣈿򔷛𳿵󟹳􇏟𡏶򻡮񏈨󵜿􊽌򓸀𐀀𛤌𹏷󔴁񎀀𐀀򨩿󳤍񙟳󤿴򥏐𐀀𐼚򠸿󯧗󓸀𐀀𖷠󄏠𐀀𐑢񐁀󉔲󤂌񑇤𒵲𥐎𝡀񍤯𞈽򄔷󣿋񂚓󱖈􃏳񪂸񏾭󄴿񸸀󃻈󢀣󽠇󨏽󺘆񐿐𸂿􌫏􋺇񐾃􊓟𞏷𘆌񏂼񴦿􅇤󣼴𳏃󷮚񉏬𦛒񏥕𰙀󚳶𛿎󢷛󹽒􉏸󲨎񏢀𩔿񞟔񛼨𫁓󮡏񼏸񈕫񏼬󢔽𲧬򃾆򵼳󪂽𜐍𶪽񌟁󿲼񖟮򣶂򇰻󵿒񫏸񧖒񏎠󨰿􅝉򫹉𕨃􀘯􈏀􈽥񏦜񆐿򎖉𓷌𫪃􇟳𦏡񵻸񏞀񽘼󯑢󋷿󀂓󻝡󎯥񐵕񏏖񘄿򺈘򓿮񩤻󺋩򪏽􇇻񌛍򖜿񩂖򃼲𜅓󬆘󄏻񚤅񎇌󮼿򈕻󓰂򮸫󗡫󲏝𨏅󎑩󥨿󌕸򃿱񾢳􋜾򦯫񦾟񏙁򾜽󘈃󣺴𼴻󾳺󀯟򪼃񐙱𺀿󼌂򃾐󋝣󸇝𷏷󝵞񎋠𝴾󕈊󳹥􅆣󻳵񉏠𵫴󎡝򠄿𭻝𣴦񁡳󴾝򣏞򅆹񌧝󚜿񐂩񃺜򥍳󷝓򋏢󫡓񏋊𼰾󮱁𓿀񣃓􀙻򼏾򂂆񏮶񳔿󒟺𳼷󠵳󰔸󢏢񫴻񏋌񝼼𕮈񣵴󓽓󧍔򩏓񣺲󎕾󥌿񴛩򃺡򿰣󠼢񴏠󞻨񍮣􎼽𤀇򓵬󩓃󩝠򤏿򗏧񏴴񤄿򔹾𳳋󍂓󨼈󘏑񙗱񍮇𘦾󸄷𓽭򱀣􃭑𠏢󑲕񎙾񿼽󣤒󓺶𲡓󪃃񢏐񂂘񏺣󾴿򱖤𳼲󆾓󕓍󰏍򇶺񍎚󒐽𳬀񫿗񜢳􀅕𽏲񦙕񎋵𚘾񼓀񣺱񺍣󽿕򓏒񶡎񍫵򉬿󲨮󳼫󎶓󹸵񳯩񃀼񏖓𔴿𻄩󣸿󵫳򐲕󫎼񫸍񐰃󢤾𚤓􃺤󥷓󱁸򎏬򑟟񏎏󰩀󲯯򃾦󂛓󯦣󈏤󪂿񎙳򳔼񒠼򣱱􌥃󟸉𘏔𱗁񌤡񹔽񢆿񋶥𗹃󷀥񬏪񙷅񌋸󺠽𗹩򃳚񕆃󪑛򐏧򺄌񐂍򩌼𩬰񣲴󚸣󑔥􏏊𹜴񌚎􊸿󆤃􃶡񽭃󕐶񠏛􁱽񍮚𲈽򗎣񃻅󩱻󤍎􆏭򾱷񏂼󘈿󔔛򫺧𒰳󾟫򒏺񠕐񏽱󩤿񏟖󓼝񉃣󳖴񸏩𐚱񎡎񌀿𷺺򳿗򣰣󴗥򑏢󫡓񏏟𻌼𠘮񣼶򚤣􁋾񎏻򯀗񏖧󨔾򕀼򃸭󹏓􎣪񯏹񖹈񎻃󋜾󌶟񓹒𣝳􌑮񚏹󩏋񎍎􏔾󓢟󃸍󡉳󳚙󋏘𖣙񍧄򽘾񨌊񣺚򩦓󯐌񷏰򕟞񎋮𤐿𜦷򣽅񸱓󶌿򔏨󧐞񎂣󈤿񾘭󃺃󕂣􇗣𜏸󺎁񎓺󄠾򪦙򣴫򷟳􌮐󗏯񚴠񏌵񣸿򼆛񃺉󹢳󹪙򩏒󳡰񏠯󌠾򌜪𳺡􅳓󻂘󌏬򩆵񎅸󟈾󝁾𣸺𼤣󲡪񿏠􆽃񎩔𛜾򪦙򣶚򩦓󬢝𮏢󌯽񎳩󏸾󄮍󣸑𞹓󽎵񫏴񌶻񎔎󾄾󔇎󓹃𽾓󾡣򒏫񍣡񎓥񄐾󁦙󳹚󢹳󳪨򴏪񆴈񏋋󌬾񜏙󳿏󣣃􁁚𹏶𺢌񏢹󫌿𙜆񓾉񳌃􃹴󜏯􁅋񏪕󓘿򪦙򣴹򜝳󵗼󉏪񵠎񏄌񫰾򳱑񳽒𥇓􋶝𰏱񤈏񏥵򞜿򼠿󳿃񢽓􈖊𛐋󾕘񎹾󀸿𙍽𓴆򱴓󱱝𭐏񿨛񐳯񼐾򳮩𣸲󦮣󵟄𨏰𱳟񏕱񈌿𠝠󃽎󵥓􅃰󤏭񎝀񐨭񪼿񬣼񳻌󤬓󿏺󲏠򣬞񏩃򝼿񢔘󣾅򒆣􁍒򦏵򘗕񎊅񣽀󂖛񓿘񘎓󱁫򘏫󞖊񎪜􄤾񫢈񳿊򱙓􈡓󕏾󇰇񎺴󙨾󟮚𳸢񀅣􂙼򞏧򼜭񏏸񆐿򼨄𳽑񵊣􅅫񃏦𽆛񎓝󹴾󇃈񃸟􃡳􈰵񿏶󨣆񏖊𐨾񝛺򣹅򻫣󾳓𤏷􈊟񎤴񂰿񕓶𓼤򀏣􇔚񀏼񄈴񎂊󉔾񖸹򃻊󏏳󽚾򑏸񙝧񏧍򌨿􄅐򣸐񢨣󽦍򰏡󮘕񏬇񉄾񪂒񳾯򤖣􋱾񑏸񐄬񏞿𗜾𸹸󳺐􉚓􌺘񢏺򸚙񏽴򉀿򺧫𣽋🴳􃖭󌏷𫅻񏚬񙔾񻖸󣹏󪊣󼯐񟏧󴿍񎉯𫔾􄕵󳹉󘫃󵅩򔏩򄌘񎄌񷄿򪨑񃿤򶛳󽅌򿏥񺛁񎌌󏨾𻲿󣻎򫿣󵼈򎏻񹸬񏐢𲀿𧦢򤀊򧳳󻐁󲏫󆣢񎽿𢨾񦾇󓺟񱩣󳍈񥏩𚝃񏯸󘌿􉑉򳼢󛮃􉷞򒏨񚀝񎏷򳜾􉟣򣺈🋃󳮐򥏾򐏶񏥳񽰾󟲢󃻌򨎃󸣿򧏨񌮃񎟬􅌿񭿈𓽧󏦓􅯓󉏰󟖔񎞌򂠾񟊅񓺵􏐃󶆧𾏩󏒒񏨱󿘿󅺭򳺵򠌳󸱉𷏫􄲓񎢛𡰾󙧤󃼧򚢓􅄓򬏴󫺻񏷼󩨾󻴢󃸘򥕣󿂗񎏮򬐫񎠻󩈿𬓿񳼐󋌣􇴫򖏵𞻡񎸳񼰾󔇎󓺚򩦓󮨥󁏝򄃊񏵲󋸾򞪬򃻑򵤣􅬬񅏩򱾸񏣛򌬿󆗺󳼨񺛳󶿚􅏢󜛷񎼳𽘽󘧑󳹝󥂃󿝽񇏥󅠛񎀌𻀽󘷻񣾩򇿣󱙖󢏠󁴝񎶻񨰾󀈰򳸈󫦳󺟨󭏧󟫝񏰥𠠾򪦙򣷶󶗃󱗗󊏬𝏕񍥵󛤿􊍕򓸞𹺳󡌩򍏤񠻩񎍟񔜾񿨈󓹂񾢳󶣟󱏭󳸺񏇧󣤿𠒦􃼢򴸳󼋽򔏷𛨠񏺀򖬿𭥢󃽀񽼓󫇥𙏸𢰧񏺿򜈿𤩌󣾎󪷓󴏉󮏥񺛁񎵷򢜾𐀀𐀩񬃳󠀀򰐀𐀐񒳜󐰿󓽚򓹻𤋣󸿂􅏚󴝡񎻅𫠽𐀀𓺤򀏓󰀀𐀀𐀀𐀀𐀀𐀀𐁜򟐣󳌳󣏰𐁞񓀀𘀿𐀈𔀀𐆄𰀀򐏰𐂀񏀀𘀿𐀈𓼀𐡄񐀀󰐀𐂀񏀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐏐򽜽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀈𓼀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𝱃𐀄𔀀𐠃􀀀𐀊񹯄񌀀𝉂𐀈𓾼򄄳󠃀񇑀𐀀𐀀"};
        for(float&v:mu)v=r.real();
        for(float&v:sd)v=r.real();
        for(float&v:config)v=r.real();
    }
};
struct Model{const Param*p=nullptr;int n=0;const float*cfg=nullptr;};
inline Model trained(){static const Param p;return Model{&p,1,p.config};}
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
        if(mode==1)return V{-40.,0.};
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
        if(mode==2)return V{-40.,0.};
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
    for(int id:{shooter,1-shooter}){
        if(shooter!=id&&mode<4)continue;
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
    for(int j=0;j<104;j++)f[j]=omit(j)?0.f:std::clamp((x[j]-p.mu[j])/p.sd[j],-5.f,5.f);
    relation(x,f+104,true);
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
struct Forecast404 {float goal,late,first,access,window,spare;};
inline Forecast404 ask404(const float*base,float eta,float d,float k,int order){
    const float w=k-d,s=k-eta;
    alignas(32) float x[14]={d/24,w/24,k/36,(w-16)/8,(w-24)/12,std::min(1.f,d/4),0.f,
        (s-8)/8,(s-16)/12,std::clamp((s-7)/4,-1.f,1.f),std::clamp((d-eta)/6,-1.f,1.f),
        std::max(0.f,d-eta)/16,float(order==2),float(order==4)};
    for(float&v:x)v=std::clamp(v,-4.f,4.f);
    alignas(32)float a[64],c[32],v[8];
    time404.run<false>(x,a);
    for(int j=0;j<64;j++)a[j]+=base[j];
    activation235(a,64);tail404.run<false>(a,c);activation235(c,32);out404.run<false>(c,v);
    float p=prob(v[0]);
    return {p,p*prob(v[1]),(1.f-p)*prob(v[2]),prob(v[3]),p*prob(v[4]),prob(v[5])};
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
    float p[28];for(int i=0;i<28;i++)p[i]=prob(u[i]);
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
    float price=pay+control*(keep-pay)+gate*(.36f*(p[24]-p[25])+.135f*p[10]+.085f*p[16]-.08f*p[27])-.043f*p[26];
    return current+(kite?.45f:.06f)*(price-current);
}

namespace whistle437 {
constexpr int S=1160,N=40,B=64,M=9;
struct Menu{int n,best,solo,when;int x[B][12];float h[B][144];};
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
    const bool decision=sure&&dribble;
    const bool revise=decision;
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
struct Estimates{float avg=0,sigma=0,score=0;};
static float margin212[N];static int evaluated235=0;
inline void infer(const Model&net,const Frame&s,const Act*a,int n,Estimates*rs){
    auto&p=*net.p;auto c=net.cfg;
    alignas(32)static float h[N][48],risk[N][8],early[N][32];
    alignas(32)static float motion404[N][72];
    bool robust=false;
    static float fees[N];static bool can235[N];
    for(int i=evaluated235;i<n;i++){
        fees[i]=0.f;can235[i]=false;
        auto x=a[i].f;
        alignas(32)float f[496]{},hidden[48];
        route235(p,x,early[i]);
        for(int j=0;j<320;j++)f[j]=std::clamp((x[j]-p.mu[j])/p.sd[j],-5.f,5.f);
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
    Route r{};float v=-1e8f;int number=0;
    bool any()const{return v>-1e7f;}
    void put(const Route&x,float score,int ord){
        if(score>v){r=x;v=score;number=ord;}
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
    int count=0,legal=0,proposed=0,recovered=0,denied=0;
    Bin old[4],body[5],gate[4],latePush[4];
    int used=0,extended=0;
    float top=-1e8f;
    void test(const Frame&s,const Memory&m,const Model&net,const Route&r){
        ++count;
        if(!compatible(s,r))return;
        auto&b=r.ball;int rest=s.left-b.t;
        if(r.intent==Intent::Shot){
            float quality=std::clamp(b.full,-600.,500.)-.75*b.t;
            if(rest<=8)late.put(r,quality,count);
            if(b.full>=0)quick.put(r,90-8*b.t+.28*clip(b.full,0.,220.),count);
            secure.put(r,quality+(rest<=8&&b.full>=26?330:0),count);
            if(r.contact)spin.put(r,quality,count);
            return;
        }
        if(r.intent==Intent::Coast){move.put(r,r.slack+clip(b.full,-500.,500.),count);return;}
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
                beat577[0].put(r,.49*gain+.29*margin+1.25*speed+space+.16*clip(gap,-500.,300.)-.20*edge,count);
                beat577[1].put(r,.29*gain+.17*margin+.59*speed+space+.24*clip(side,0.,2100.)-.34*edge+95.*(r.banks>0),count);
            }
        }
        if(b.full<(lateShot?-675:-190)||r.gap<(lateShot?-750:-470))return;
        bool plausible=closing::flight.possible(b.q,rest);
        if(!plausible&&s.left>6)return;
        ++legal;
        int kind=2*(b.who!=r.kicker)+(r.banks>0);
        bool bank=r.banks>0,self=b.who==r.kicker;
        double dx=b.q.x-s.b.x,dy=std::abs(b.q.y-4000.);
        double risk=clip(b.full,-360.,560.)+.64*std::min(300.,r.slack)+.47*clip(r.gap,-420.,370.)
                   +.45*clip(r.own,-160.,115.)-.12*std::max(0.,dy-2000.);
        double tight=.0009*risk+.00014*dx-.009*b.t-.22*(r.own< -5.)-.08*(r.gap<0.);
        bool good=b.full>=36&&r.slack>7&&r.own>=-6&&r.gap>=-65;
        float value=tight;
        if(net.n){
            Act a{};a.plan={r,0,0,0,0};
            if(r.contact)assign(a.action.team.a[r.kicker],r.required);
            describe(s,a,m,true);
            value=priority(net,a.f,business(s))+.26*tight;
            ++proposed;
        }
        if(!self&&b.full>=-60.&&r.slack>=1&&r.gap>=-320.){
            int sector=(b.k.x>=0?0:1)+2*(b.k.y>=0?0:1)+4*(std::abs(b.k.x)>std::abs(b.k.y));
            int zone=(b.t<=5?0:b.t<=10?1:2);
            double merit=.51*value+.00038*clip(b.full,-60.,310.)+.00038*std::min(240.,r.slack)
                +.00027*clip(r.gap,-320.,240.)+.000079*dx-.016*b.t-.00012*std::max(0.,dy-1500.);
            options601[sector+8*zone].put(r,merit,count);
        }
        if(good)++recovered;
        top=std::max(top,value);
        race[kind].put(r,value,count);
        if(extended>=4&&good){
            old[kind].put(r,value+.14*std::min(1.,(b.full-85.)/240.)+.17*std::min(1.,(r.slack-30.)/165.)+
                .14*std::min(1.,(r.gap-50.)/320.)-.016*b.t,count);
            gate[kind].put(r,.35*value+.00011*dx-.00014*dy+.00075*risk+
                .05*std::min(5,std::max(0,rest-flight(b.q)))-.02*std::abs(rest-flight(b.q)-7),count);
        }
        if(extended>=2&&good){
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
            latePush[kind].put(r,.52*value+shot-.07*timing+.00021*dx-.00017*dy+.00023*risk,count);
        }
        if(good){
            double center=std::max(0.,dy-1280.);
            double fwd=.00026*dx-.00014*center-.021*b.t;
            advance.put(r,.28*value+fwd+.00042*risk,count);
            stall.put(r,.20*value+.00096*risk+.027*b.t-.00013*std::abs(dx),count);
            hold.put(r,.22*value+.00115*risk-.00012*center,count);
            attack.put(r,value+.12*fwd,count);
            if(!self)shift.put(r,.50*value+.00024*dx-.00023*center+.00030*risk,count);
            if(self&&!bank)carry.put(r,.37*value+fwd+.00047*risk,count);
            if(self&&bank)wall.put(r,.36*value+.00035*risk-.00019*std::abs(dy-1540.)-.00018*std::abs(b.q.x-8220.)
                                                -.006*b.t+.00005*std::abs(b.k.y),count);
            width[kind].put(r,.00048*risk+.0003*dx-.00024*center+.17*value-.017*b.t,count);
        }else if(lateShot)loose.put(r,.38*value+.00043*dx-.00024*dy+.00058*risk-.023*b.t,count);
    }
    void collect(const Frame&s,Path&path,const Memory&m,const Model&net){
        kite::orbit=false;kite::selected=false;kite::quiet=false;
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
            if(net.n&&net.cfg[21]>0&&s.left>7&&s.left<=int(net.cfg[21])){
                enrich137=true;passRoutes(s,path,u,offer);enrich137=false;
            }
            // Preserve shots timed for the final whistle.
            if(s.left>=6&&s.left<=42){
                int d=12001-s.b.x;
                if(d>0&&d<=12001){
                    for(int h=std::max(1,s.left-17);h<=std::min(s.left,27);h++){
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
        if(!v.banks||false||allowance::used(5550))return;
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
        static const float bids[72*5]={-1.947131634e+00f,-1.910484672e+00f,-5.315437317e-01f,-1.446834207e-01f,-1.954009056e+00f,1.820681453e+00f,2.845660210e+00f,-2.545485735e+00f,4.630373791e-03f,2.779694557e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,1.576624215e-01f,2.592908442e-01f,1.272579730e-01f,-1.241450459e-01f,1.305528283e-01f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,5.334091783e-01f,4.179684222e-01f,3.292190731e-01f,6.874290109e-01f,6.218170524e-01f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,9.635528922e-01f,1.106848478e+00f,2.226057351e-01f,3.264074028e-01f,1.146575809e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,2.067031860e-01f,3.444086611e-01f,1.538049877e-01f,2.156071663e-01f,7.965362072e-02f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,2.671013176e-01f,-2.438118868e-02f,1.085428953e+00f,1.126669288e+00f,-3.991726935e-01f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,-7.207822055e-02f,-9.161568433e-02f,7.300087810e-02f,-7.538223267e-02f,-2.123343647e-01f,-4.157823026e-01f,-1.665278226e-01f,-4.556135237e-01f,-1.723755896e-01f,-3.570004404e-01f,-5.684033632e-01f,-4.883106649e-01f,-4.626088142e-01f,-7.779406309e-01f,-4.828305244e-01f,3.485049903e-01f,3.267450631e-01f,-1.727885157e-01f,-6.981136650e-02f,3.112230301e-01f,-1.126600862e+00f,-7.622119039e-02f,-2.715408325e+00f,-1.164291620e+00f,7.676514387e-01f,-5.380681157e-01f,-5.904600620e-01f,-2.567602992e-01f,-8.519596420e-03f,-6.955617666e-01f,-7.082272172e-01f,-7.588592172e-01f,-9.143818021e-01f,-6.832237244e-01f,-6.756168008e-01f,1.409652680e-01f,3.629799783e-01f,-2.011523843e-01f,-1.658064872e-01f,2.875065804e-01f,-6.162957475e-02f,9.034924209e-02f,4.952314794e-01f,-4.643397406e-02f,3.767771721e-01f,-7.055770159e-01f,-4.221148491e-01f,-6.908856034e-01f,-2.004124075e-01f,-6.501838565e-01f,-9.698970914e-01f,-8.329927921e-01f,-9.841898680e-01f,-1.300099611e+00f,-7.030181289e-01f,-1.021685600e+00f,-8.793223500e-01f,-8.422905803e-01f,-1.132027209e-01f,-1.026703835e+00f,-6.898589730e-01f,-5.921375751e-01f,-9.810684919e-01f,-8.852971792e-01f,-3.256891668e-01f,2.980788350e-01f,2.249261439e-01f,-4.310353100e-01f,2.973894119e+00f,5.457661152e-01f,-1.065887287e-01f,-1.107988060e-01f,1.862722486e-01f,3.012460843e-02f,-1.066530421e-01f,1.271775663e-01f,9.592228383e-02f,9.817233682e-02f,2.140385099e-02f,2.036135495e-01f,7.763705254e-01f,6.320484281e-01f,4.332980514e-01f,4.000891373e-02f,5.102699399e-01f,7.646053564e-03f,7.819817066e-01f,-1.035840631e+00f,-6.630191207e-01f,1.518079996e+00f,-4.736226499e-01f,-4.399629235e-01f,-1.504644454e-01f,-6.424161047e-02f,-4.118562043e-01f,-3.622340038e-02f,-6.066710874e-02f,2.159624174e-02f,-6.933914497e-03f,-5.844720826e-02f,-5.814690590e+00f,-4.404795647e+00f,-5.379654408e+00f,-2.099594831e+00f,-5.827945709e+00f,-2.708463907e+00f,-2.302933931e+00f,-3.934985161e+00f,-2.003535509e+00f,-2.826895714e+00f,4.797501862e-01f,1.921477318e-01f,5.257123709e-01f,1.988954395e-01f,4.119276702e-01f,1.992979050e-01f,9.004982561e-02f,6.758467555e-01f,5.028725266e-01f,-4.716680944e-02f,5.453089476e-01f,4.680682123e-01f,4.703567922e-01f,1.778853498e-02f,4.709092081e-01f,-6.439129710e-01f,-7.017921209e-01f,-5.227882862e-01f,-4.733726084e-01f,-5.429211259e-01f,-5.981648564e-01f,-2.036384821e+00f,-1.746412039e+00f,1.604362428e-01f,-2.371487141e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,4.122214615e-01f,1.128058076e+00f,8.289988339e-02f,-5.232948065e-02f,1.538380504e+00f,1.010444090e-01f,8.416139483e-01f,-1.944439262e-01f,-6.764512509e-02f,2.133187056e+00f,-1.344464272e-01f,-1.614596397e-01f,8.282984495e-01f,7.494291291e-03f,-5.810924768e-01f,3.106604517e-01f,2.958044112e-01f,1.647277176e-01f,1.864744909e-02f,5.168893337e-01f,1.355142355e+00f,1.701828003e+00f,2.004036307e-01f,-2.953494191e-01f,1.092813492e+00f,9.213581085e-01f,1.785012126e+00f,4.533010423e-01f,7.912862301e-01f,1.765548229e+00f,1.635598898e+00f,1.634573340e+00f,1.390124083e+00f,4.209347963e-01f,1.625548363e+00f,2.254354477e+00f,2.116567135e+00f,1.204416394e+00f,7.102673650e-01f,2.051533699e+00f,-3.278984785e+00f,-2.692440748e+00f,-3.674110174e+00f,-1.195061088e+00f,-3.104928970e+00f,-2.464089632e+00f,-1.930204153e+00f,-2.828852892e+00f,-1.258657217e+00f,-1.979493380e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,5.468221903e-01f,3.271377087e-01f,5.354360938e-01f,1.553188711e-01f,5.038910508e-01f,-7.987831533e-02f,-5.784981325e-02f,-6.778461486e-02f,1.505037956e-02f,-7.468535006e-02f,-4.557988942e-01f,-5.449224710e-01f,-9.980354309e-01f,-1.233498454e-01f,-4.692506492e-01f,-3.263332248e-01f,-2.944135666e-01f,5.784824491e-01f,3.600808382e-01f,3.539802432e-01f,-1.214562774e+00f,-1.209080935e+00f,-6.811294556e-01f,-5.370200872e-01f,-1.086653113e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,1.945248619e-02f,3.695506975e-02f,1.218876103e-03f,4.050903618e-01f,-8.556644619e-02f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,1.509424597e-01f,1.123310998e-01f,6.091777980e-02f,3.150818869e-02f,9.463758767e-02f,2.051707268e+00f,2.055019140e+00f,1.126741886e+00f,4.885610640e-01f,2.172946692e+00f,-4.653885365e-01f,-5.338627100e-01f,4.118811488e-01f,-1.220296025e-01f,-2.251561284e-01f,2.430316210e-01f,1.453945339e-01f,2.379693389e-01f,6.903042644e-02f,2.239516079e-01f,6.309701502e-02f,8.637423813e-02f,-4.496989399e-02f,-1.181059796e-02f,8.506328613e-02f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f,0.000000000e+00f};
        float score[5]{};
        for(int i=0;i<72;i++)for(int j=0;j<5;j++)score[j]+=bids[i*5+j]*row[i];
        score[3]=flip-.25*side-12*b.t-.1*std::abs(q.x-8800.);
        for(int j=0;j<5;j++)d.body[j].put(v,score[j],turnCount);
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
            a[i].sources|=int(1u<<v.source);
            ++repeat;return;
        }
        if(n>=limit)return;
        v.sources=int(1u<<v.source);
        a[n++]=v;
    }
    void inspect(const Frame&s){
        V directions[N];int receivers[N];
        for(int i=0;i<n;i++){
            auto&v=a[i];auto&r=v.plan.r;auto&b=r.ball;
            kite::orbit=v.plan.wind;kite::runAt=-100;
            if(r.intent==Intent::Shot){
                bool ok=true;
                arc::Track tr(s,r);
                for(int j:{0,1,2,-32}){
                    int budget=64;auto state=arc::trial(s,r,v.action,tr,j,budget,nullptr,true);
                    if(state.goal!=1||state.steps!=b.t){ok=false;break;}
                }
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
        for(int i=evaluated235;i<n;++i)describeAll(s,a[i],m,confirmed,cleanShot,choices);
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
struct Shape {int form,team,low;float scale;};
inline Shape mode(){return Shape{1,1,17,1.30000000f};}
inline float sat(double z){return float(std::clamp(z,0.,1.));}
// In both directions the side lines point toward the two goalposts. The end
// cut is soft. It never discards the last available pass or changes shots.
inline float cost(V a,int form){
    double dx=std::abs(a.x-6000.);
    double h=1000.+(form==1?3000.:1700.)*std::max(0.,1.-dx/6000.);
    return std::max(sat((std::abs(a.y-4000.)/h-.74)/.60),sat((dx-4000.)/1500.));
}
inline float pressure(V a,V b,int form){
    double dy=a.y-4000.,other=b.y-4000.;
    if(dy*other<=0.)return 0.f;
    float lateral=sat((std::min(std::abs(dy),std::abs(other))-390.)/1400.);
    float forward=sat((std::abs((a.x+b.x)*.5-6000.)-900.)/3400.);
    float pinch=sat((5600.-norm(a-b))/3600.);
    float f=std::max(cost(a,form),cost(b,form));
    return lateral*(.28f+.72f*forward)*(.34f+.66f*pinch)*(.4f+.60f*f);
}
inline float penalty(const Frame&s,const Act&v,float old,int left,float prior){
    auto z=mode();
    if(!z.form)return prior*old*old;
    auto&r=v.plan.r;auto&b=r.ball;
    double in=std::clamp((left-z.low)/double(z.low==44?52:30),0.,1.);
    float w=std::min(float(in),sat((236-left)/18.));
    if(w<=0.f)return 0.f;
    float outside=cost(b.q,z.form);
    if(z.team==0)return w*outside*outside*z.scale;
    if(z.team==3)return w*old*old;
    int mate=1-b.who;
    V u=s.p[mate].p;auto cmd=v.action.team.a[mate];
    V vel=s.p[mate].v+V{double(cmd.ax),double(cmd.ay)};
    V proj=u+vel*tab.drift[std::clamp(b.t,1,16)];
    proj.x=clip(proj.x,300.,11700.);proj.y=clip(proj.y,300.,7700.);
    float jam=pressure(b.q,proj,z.form);
    float base=z.team==1?outside*outside:old*old;
    if(z.team==4)return prior*old*old+w*z.scale*jam;
    if(z.team==5)return prior*old*old+w*z.scale*std::max(0.f,jam-pressure(s.p[0].p,s.p[1].p,z.form));
    return w*(base+z.scale*jam);
}
}

inline float geometry329(const Frame&s,const Act&v,int mode){
    auto&r=v.plan.r;auto&b=r.ball;
    int left=1200-s.t;
    if(!mode||left>235||left<=zone735::mode().low||!business(s)||r.intent==Intent::Shot||b.t<1||b.who<0||b.who>1)return 0.f;
    float w=std::max(0.f,std::min(1.f,(left-44)/52.f)*std::min(1.f,(236-left)/18.f));
    float length=std::clamp((b.t-6)/6.f,-.85f,1.f);
    double x=(b.q.x-6000.)/6100.,y=(b.q.y-4000.)/3020.;
    float outside=std::clamp((float(std::sqrt(x*x+y*y))-.74f)/.60f,0.f,1.f);
    outside=std::max(outside,std::clamp(float((2000.-b.q.x)/1500.),0.f,1.f));
    float speed=0;
    if(b.who==r.kicker&&r.kicks()){
        auto p=s.p[b.who];auto cmd=v.action.team.a[b.who];
        V target=b.q-p.p;
        V vel=p.v+V{double(cmd.ax),double(cmd.ay)};
        float move=std::clamp(float(norm(target)/std::max(1,b.t)-100.)/205.f,0.f,1.f);
        float forward=std::clamp(float((target.x*vel.x+target.y*vel.y)/std::max(1.,norm(target)))/240.f,0.f,1.f);
        speed=move*forward;
    }
    if(zone735::mode().form){
        float penalty=zone735::penalty(s,v,outside,left,w);
        return w*((mode&1?.087f*length:0.f)+(mode&4?.100f*speed:0.f))-(mode&2?.115f*penalty:0.f);
    }
    return w*((mode&1?.087f*length:0.f)-(mode&2?.115f*outside*outside:0.f)+(mode&4?.100f*speed:0.f));
}


static float proposedScore[N];
inline int choose(const Frame&s,const Model&net,Pool&g){
    if(!net.n)return 0;
    Estimates est[N]{};infer(net,s,g.a,g.n,est);
    float best=-1e7f;int slot=0;
    const auto*c=net.cfg;
    bool clock=business(s);int context=clock?(s.left<=28?0:s.left<=100?1:2):3;
    for(int i=0;i<g.n;i++){
        auto&e=est[i];auto&v=g.a[i];auto&r=v.plan.r;auto&b=r.ball;
        float q=e.avg-c[0]*e.sigma-c[1]*(v.f[190]-g.a[0].f[190]);
        if(r.intent==Intent::Shot){
            if(v.proof<0)q-=c[16];
            if(v.proof>=2&&(s.left-b.t<=8||!clock))q+=c[17];
        }
        if(v.meet)q-=c[58];
        e.score=q;proposedScore[i]=q;
        if(q>best){best=q;slot=i;}
    }
    constexpr int mode329=3;
    if(mode329&&g.a[slot].plan.r.intent!=Intent::Shot&&business(s)&&1200-s.t>zone735::mode().low&&1200-s.t<=235){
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
inline void partner(Pool&p,const Frame&s,Path&path,const Memory&m,int i,int level){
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
    if(level==2)return;
    command(tangent,3,28);
    if(level<=1)return;
    for(int mode:{1,2})command(tangent,mode,mode+25);
    V escape=path.center[w][std::min(10,t)]-path.center[marker][std::min(10,t)];
    command(unit(escape),2,30);
}
// The whistle itself can terminate a ball's flight. Such a path is neither
// a shot nor an instruction to meet a pass. Avoid inventing a reception.
inline int outlet220(Pool&p,const Frame&s,Path&path,const Memory&m,Trained&pol){
    if(s.left<2||s.left>18||s.t+s.left!=1200)return 0;
    Bin lanes[3];int total=0;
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
            ++total;
            lanes[0].put(r,safe+.72*forward,total);
            int i=q.y<half?1:2;
            lanes[i].put(r,safe+.22*forward+wide,total);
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
    if(!net.n)return win;
    auto c=net.cfg;
    if(!(c[23]||c[25]))return win;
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
    if(c[23]&&me>=0&&s.left>=10&&(s.left<=105||c[23]>3.5f))partner(p,s,path,m,me,int(c[23]));
    if(c[25]&&business(s)&&s.left>=16){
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
            bins[index].put(r,quality,1);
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
    if(old<0)return;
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
static const Tensor<216,48> layer0(U"󊠷󴁯򇂴𐘻񈯵󼾲󐢔񴿀񡆡󼃹𣺳󷅔򣏽񃐡󎤝򈒿񚙹󃾯򣘣􅢾𢐁񤶠񏽥򡏀𝾙𓽶񀈃􆭒򭯺𽮸󏨽򂥀򯌍􋵳򤛳􇚳𛯾򔄱󐢍񛴿𫶀𣼪򬞫􆿢񛐇󁲖󐂢𴆿󦔩󳺄𒳫􉏪񏐂󝷜񎣮򉺾𸠟𻼳󢰓􄂑𴯼񙼖񏏁񼤾🁀񔀳񑈃􁂒񘯥򙽆󍫊򦐽򰢝򓼏򻥄𑍈򍰀󤭀񌤟𑰼򃘳󣲇𒳃󍉚񾏂򲰆񌮏񠸼𲅾󃯓󝇳󙋇𿏃򫓛񋔞󛠻򛻠𓲍򶂓󒊘񲏂򩀖񌑃򀼼򲰡􃳷𦁣󓩍󬎴񀁍񌙻󐸼񺷀򣰥񭐃󓚜𐏌򓨈񌖡񑬼񾆒𳱡򏖳󕥉𜏁񯯆񋫃󲌼􁓯􃮐򌆣󛜢􅎲񖕶񌆡𰴼򚍤󓱳𲐃󓎂􄎳񑋛񋚲󽬻򾛲󃱲򫓓󒄺𝏇󀬸񌴚𲬼🲍󳬍󥿡򐇸񫪱󠋞񮂑󲋼󣸞򡤂򲴜񟇊󄳧򄜈􁠵󵟼󏎀󟨵񨱱񜠦𓏏񟼍􂀰🈗􎃡󯫴􈄠񐿿𡀰󟗽􎁀򀣪𒀰󯜋𞻯򯓽􉅠򟿴𐁀񯣲𤺰𙿏󓁻𽗬󪀱򠿯𓷠񻿘𞱊󛟺􃲝𲃺𻿯񝫋􌫚󡟰𷾞򿢱󿃓𠤚𘲯򯞥񊋐󯌏𠳭򃀋𰻁􁔒󷃬􏜠𜧝񦄶񂪺񏠰󠁭󻶮𝄽򏼜󸲳򍂷𜋜񞣴𕀀𝟨􁹽󠌅𫽟񼿛𧃒򂫠󹏰󯋝𘻐򢇗󿷎󄐌󸶁񜿘󦵰򠿤񸴃򟔀𩼄񐜥󬍁𹷣󾃞𢘼𶐁򒙘󳃒񟳽󲆽󛔳󸄁񊸄𫌱񏔏󣀠򐘙𜽠񿀄󰸠𐋪𖷏񀻹􏿞񠐐󭼎􏄞󻲠򐜚𕂞𠘘󺼀󁋿𫼟򾏮𘀾𑗵󷄡𠧭󼄀񀓶􇂿򀌉􃺡🀂󴾮򰧬􏻡򰀂󳅏󀏧𪅟򯓹𐅀򡛯𗿠򀨎􅀐򡌐􋁏񐋵𣁏􏐓𜼏񰏳𡁟󐤂􌽠򐫯􆿐򏣿􄻿񐟟𣃽򰜈𓾿񀋟􎽯󐜄􋽐󿏺𘃰𯛸𜀰񠗦𘂡񰗵𧾿򀤍􍽿󡉟󼠽𾂉𙠒򯻆𖐳򌷩󭽺𩳀󟥐񝈕􆑍򭄦𭳃򠜎􂄒񞪟񖆀򎑜񉈯򠴏􉿀󮘏𖿠𿷺􄽟􏠆􏾐𡣻𤼯򀸇󶾡𐠛󻸿󰿼􏁯𿔖􌿯󿠁􆷝򢿲󳱬𱧕󂿲񡠀󠄟􌫴􃻌򂊪𪻿󿴨󼍝󏤖𨯡󠾡󀇔񡵍񦏴񿿷𔹠򡟯񁼿󢖺𲹜󎫶󶀰󯔕𝉠򀨥𚴭󐳞𩸋𐬀𙁿򪳍𮿒򐔆󲿢񳟅􉆚򁈐􃂭􁒱󫆑🜚𴼣󰜜󡻄𢮰􀼑􂷀󔀱񀴉𯶑򑇲𼌑񞣭𙼳𠼉􆹑򠇩􄀏🿹𥂯򂣬󷼠󀇹󷾐󟯦􉾠𱌉🆀󠿻􋼿󲜋􋿒𽼘􁽋򰓛𧻻򟏪𐷿񼣥􏳐𐋑􇸾򜸢􅹝󿣕􊸀󰛻𕯀󁗢􏱲󑗺𣹐𸷍򺽑񰣽􌈡񯾾𐷏򽳕󵺡𿰞􀽓򮬊󴊐򐯄𛼿𿬍󳀎򠓇𵂎𰏢𣼎񜗲󰾟󏘤𥄁𢘓𝽁𿴀󴾒󡏗𢁯󑻲󕀍𠿹󯅰𯘁󽾞𐯶󤅀񎛡🂲󮴉𡾍𑫳􇄰󐴉󘁟򏼁𮾏񱧺󽿾𒗨󳃁񑏩𜾞󰳸𒅡󏛶󬀤􏇧򇭿􍬯񞈥𡃟󭺽򝃗󳼭񟧾򴺗􁄴􁣑󆔅󸍝􋩅񃭁󂓱󻎢𑗻󨾪񌄷𙶾򌯪􋼂󾘘󎲀򎀇󬽏𽇥􈻜󰹁𙿟𐯀𙳠􃃝𤱯󽺘𒂠𿼃𞺰􀓽𩸰🻻𞂯򑧹𚆏񡛽𝁿􍿥𨅐󮇄𙄎򏬋􀶑􏼖𒀡񾨎􋋱𡠁𓼠𑷪􇸁󠋪𜻟򟿹󷾞򎳤𔅰򍨡󱸲􀋪𢻱󢗚𐂒󏐣𨁏򰀖𔿱𾣽􋁟򯤌𖻐񀳾􏽟򰏹𢂟񠐎𓂯󞔑𡁟򿸃􇃀򯣻􅿰񠧹𝁏󟼂􆽟󰏸󴽟񏻮􌾰񀣺􊿿񮷹􇼰򀓭􉼏򰇺􋀿񯈑󾀰🬃􇅐򟯨򷷍󠋔𠹏򿐔𬹑򾏯􌀿󐗸𧻱򰀑𭄠򞮲𣷎𠬥𣮏󢟽󾶁񀷣𒇠󭏰𵷓𿔄𹲒󏣶𢃯񀫸𡇡򁿛𣋂󌷋𳻒󟳁𑿾񂃼󚵱􀃽􏽀򟷸􈁯󠌃􋁿󯄏𙃠񏫹􍀏􀃿􇀠󰟳􊁰򠧻󾂡𐋵𒀿򀘏􀾿󯴃𖿍󌵿󿸧􉜕􆇥󢄵𿭻񯰇𙱎񍃚𵳸𮍴𥅿󘅀񊹋󅋖󌒗􎌒񂵂􄇾𔀮󭳰􊅿𱰥񔈰𽬂󜊽𰀉󸳠󑨛󡄀򡋹𪅠򀇹􆸏򰄅𔁱򿴛𪺟󿬇􄷙𐔳󿼁򲠟𚳂񺻠󭾂𲈅󹈀𫟮􃀙󿛩󳷐򏔂𔽍򲯿󳣠򟖚𕼮󏴂𖾾𐨆􀉠񀗽􄄰𮼉􂁮򯘁􎺐򟿶𦾟򰿾𐿀񰸁𒅮񰔍𘁡󟷻􍅠𠌌𒿠𯯷􉀰򟼃𔀯󯻾􊿿󀇺􋃐𿬁􋀀󀌄𓿀𰌁􎀠񏼆𐇰򟫸􄺠򰤖𒺜󝯸󫾯򰗭󖺁𰤕󺹾󠻵􍾏򎧮𡁰󡟺󾷎򐓲󱈠񿰋𚄎򿴆􉂟򐳿􈀿𰀇𑿠򞼍𔁠𠌄􍾿򏤁􄂮󞰃𙽀򡸊􃽰񏨃􃂏򰄃𕀐𿴂𐿐𯳾􉿟򟼃𐀏󐃺􏀰񰀃􏿠刅􌾠𿰁􏾰𯰄𔀀񀘁􎀀񀈁𔿐𐄀𔿯󯯿𑀰𐐂𑿰𯻾𐿿󟿼𐿯󯻿𑀏󰀂𒿰𿸂􍿯󿳻𐂐񀔄𔀐𐃺𐀠񟳻𒿐𿯺𐀿󠃽𐁐񟼂􇿠򠃼􎀐𠐄􏀠򀇿􎿠𰐉𒁟򯫽𜂯󏿹𒀀򰜌𐿰🻿􉾯򯳶􌾰𐇼𐁀񿸃𙽏󐋻𝿏􀀀𐾠񯿽𓿰𰗾􍿐񠘂𖀰𩖶𑿏􀏻𒀿􀈈􎀐🴁􍿟󰐂𓿰𰇿􊀑񏧰􊃠򯳪𔉁𿜏🺯񠗼󻻐𮼄󽻎󽴁𗽏񠏵𒃟󟰐􉂿󁓻􈿰񰗹𓁿򯜀􌿟􀈀􏼠𿗸􈿰𰇹􌀿򯻵􌾯􏻹􎀏򟳹𐾠񏻺𐀟󿻹𐀠򀔁􍄐🰈􌁟񐀄􊂏󿠆𙽟񏫽􌿠𰛸􊂰񀯾􌀯򐗺𞂀𿣺􊀯𐴀𛿰񀃴𑁐𠗿􍀠񐓽􍿏򠈁𒀐𯴂􍁀񏷿􎁯󯼃𒀏󰀄𓿟󰄀􋀟󐛿𒀰򿴁𜽿󿷿𚁰񐏹􌿿󰫿􌾿󰠃􏿠񰐈𓽐񐸀􋿟􏤎𑾠𐔃􋀣𾳧򨁭򒛘󱤸𤬢𥲍󾀤𓻞󡎴󗐡򣈥󴷗򝥌𚨀򰨘𬣑𒗠𛠔򋬒􈿠𐐃𗾟􀐆𖾐񐀇𖿟󰏿𑀀񐃽𗂀𯰀􎁠򏳼𔀿󟴁􋁐񀌄𑀯󯼉􍁿󰇸􌿠񠄇􌾰񠌂􎿯򯻼􌿠񀏺􏀠𐈄𑿯􀓽𒂀򐔂􌿿󀃺𛿿󟬄𒁀󟼇􌀠񏬂𓾠𐇻􃿠𐋶􆀏􀌄𘾰򏋿𡀯󠘀􋾰𠇿𔂐񀬂𐿏􏻾𓿰񏫾𔀠𿯻􌿐𯻿􎿰🷽􏿠𐄂􎀐񠃿𑀀𿧽𒿿󿜅𑀁򀦯􊾮􀐖𸃎􉓤󧷀󂠋𱂰󑏠󞅐󲛝𕄝񍏠󡃏􏰪􄁝𬟈𗳡󐾯𑀐𐤉􏿐񿔌𠂠򀇷􊁐񀬅𙁠򀔂𔁀򯨁𔼠򀐅􉂀񐃿􋀟􀄃􇀟򯷿𓾠񟷷𒾠񀈅𒽿󏬂𔿏󟳻􏾀񏿻􏀏󯸁􏿐񰇹𐾯򐔂𐀐🠆􍀠𡴋􋀟􏜂􎾏󏔁􆿰򰛶𐿀񯣽􉀀𐌁􋿯󏯽􅀯󠐀􆽟򠟽􌿯󠋾􎀟򯛻󻀠򐃿𗿿򟷿􉽠𰷼𘿀񏛶𖾯󟷯𛿰򾸁􏀀🗢𞂯񟼀􏀀񱤁􆾿󎌄􈁮񿴁𑿀󡐄􏇟􏠉𔀿󞨀𕿯򀋣𐼟򟏽􁼀򯗶􅻯񿟻󣹔񪢿󍁤𓏠򸂡𰿮󱬠󊔍𢖰񮻴􁾞񂤬󬹒𝿹𥅒𕔚􆐎󠏋񍷉񏻻𕁀񀌕􊀟󏳿𕂠񰏿􏿮󿤀􋾱𐏻𜁠󀬀𕀯򰘇𕀯򐋺𗁠𰨄􎁡񯓯􌃠󰴀𠀐𿫺󽂀򿬃􃿐򀠇𛁿󟰃􆿀𐷿󶿐򀷼🻿򿫷􃂏󁔄􇿠񟋷􂾐򰃮𚁀𮷵􋿐񎸂𗽰🨂􎀯󏌑𕂡🬃􅁯󐋸𢁠񟫽𜽠𠀃􄀟򀀀𓾯򏳼􏿟󀇼􌼟􀋿𕀰𿰄𐁀𰗽􎾐񏸅􍾯󀈁􌾐񰛼􏀰𯸀􏁟􀄂𓿏􀄁𐀏󰓾𒀐𠈀𒿠𿼄𐿐𰏽𒀟󰈀𑀿􀓼𓿟󯧹􈄐񟴅􊿰񯤇𕀐񏧺𗿏􏳻􌀐򰛺𕁐񰨄􋀏󐗼𔿐𠐂􌀏򐋿𛃠񯤆𒂏񠣾𩈯󏻰𤀐򟴎𢿿𿤊𜀾򿜂􍽰򏟿􌁐򎼉𭄰򿳷􍀰񐜌􊽟򏫹􊽠񰀁􏿟򿓵𖁏񠈅𚽏󠄃􅀟󿯼𕼠򯯿􊄀򐃭􈾟􎴃𗀾󏷾𒃠𾘊􌿟󞛧􊿀򟤔􅿿󠸆𒾰𰌉𕁁🬅󼽀򀓻𕻱񐈏𐾀𡏮􋿒󰰍𠎀𢞾󟬌򝛖𬍀𞋢𛆾𰛳􎈠󯗩󋇱󬇆𧊁򟯲󞱀􍸞𴽽󠔀􎿐𠜍𔁰񠋺𑁠񠐌𔁀񀘃𘁟󿰅𑀀󏧺𓿏򠐅𚀀泍􌀐𐏷􏿠򟻱𔀠􎯳􎽲򐛴𔶿񠓴𢾠󏃶𜾏򱟿􏆎񠴖󵃐񯴖􆿠󟛽􋾰󯷽𗾿󯠆🺟򏈘𱼎􌇱􁂯𑏵𩂡𐋾󹂠񏏑𒶀󰻣􅽠󌼕𨽐񿛬􀁔񍛠󕸳񱨏𔾍𿴐𾫰𠏛󻫀򑘢𙷟򣇕󨶝򑳖𴌮𡬓󷈜򣴕󱃃𭼓𭃜񿋸𩽱󀄣𚃁𿣽𔼎𯷱􋱐󯸉𚵟񟿧𚂯󐲁􆻯􀴑􇇏򏷍􎸱𿬎󨃑񓛤󢈠򳧰􎅐񝰐𰷱󯫽󋻿򰋫𲂡񲷡𚀡🴋𜾍󳴀𜿰󠼕𭀞󠴖􇊮򰟤󾑏򡷥𖾞󐐉𿶰򰈛𣁮򀈆𝿐󾧹𦽁𠧚𮇁򎨋𦻣򑷹􍾀󠄁􌾏􀄆􆽐𯸂𕿐𰬀􊂏󟷼𐽐񯫻𐼐򁃽𑀯򿘂􍿏󠗻􅁰񀀀𠀀򿿻𑁠񿼅𔿯񰜀𑁯󠐃􊁰񀸌􈀠󀏽𖀟󯬂􊁠𰬃𑂀񏴉𳽠񆷑󹴲󠃍󨽐򰂋𰽰񌋃𙲼򾬡𳁡񐗢񤄞𒋹􊻰󂫏񗇟򛟫𙋏󡀏𖹠󁘢􂀰󮻣𝁂򎷭􀂐𑀒󻁟󞨆􎿯򾷭𓀟󀯦𙼱򟏾􆿾𱜐􂼑󾔤󀼢𒛶𧷞򍤙򑌥񜯄󚫛򤋝󧻶򣤂󔖞񟫅󔿾񢀐򑸮􁯾򹻼𑳋𔂀񰏢󐂟𡃊򪯋𼨍󾁯𥨎􁉾󊾿󶱀񪷀𣯎󒷡𩿀񾧦𘽾񣇓󊇠򐘎􅁐􎀈𞃏򜛲􀼐򀨃𑾯󑤒𒼀󐔅󯼀󿔪󪷠𠏾􊄎򞠙􁃰􀳠􈹀񀣹𐺏񟏱󼿿򀤎𒻟򞟣􌽠󀏷󱽿󠰓󻃿󀳫𜁏򠃳􎾟󀃱𚀐𝳖󠁱󟯮󷁝򡼒񙸝􍻠𹿯􍀢􂖱󡋝𿀱🀅񝾾󡬍𘁼󃴟𝊃𲌊󟷰񮫼𣊟󒗸𳐾𬠑󾃏󯨃􂹀𐼏󫾎🨐𩹁񰊿񒂾񠗸􊻰𠘓󿍡𿃰𒂏󎳴𞀞񯳟󯾀򎳾􄹯򢬐􋄐񿻶􌸿󯇬􊹰󑻭𘺀󰗵𗅏󾼋􊈁𣿙𷈁򭃕𓄮򀨣𚶎򑽄󸦣􌠙󧆯򃼖󝽯󽔲􀅒󝋷𑲿񿨛󪄎򎞏􈼟𑴣𵵮󁼏󩳡򎧮􇂂񐏸𮃎􏿵𴊀󏠀𛼄𠿪𫶐󟇞󡷯𿘃􍆜񟃾􊊍󟼩󐸝󛾁󊃄𿷪󊃼𯸓􂔛󽬠􇌿񌴵𤁽򯋿𴅒򚰞󪁬񒿱񞼏􎟿􌄿􏘀􍂞񐏮𙼡򰼔󺁿񰷴􄾑񠄌􅽠񐻪􂾟󠧱𤅿󏰇􎾰񯔋𸅀󏣲󟆱󠀐󬳞󑏪􏽮𱐡󾄝𜣲𘸎񱟘𣰐𥜑􂳯󁇯𨌱򯴅􇼞𭕀𜃴󞜱󂿿򵃂𮺀󎨿󯇰򑿥𣺔󑬑𙃐󍷨󪼱񣘅􆩰𽴃𣿡񏌅󹶍𮜢󝃮򱟡󊇁򍇼󣃠􀃓􍺮𯂻󤕛󠷾󻉫񏌧􆴏󎿺󞻣𠣂𛹦򱷙𕼟𰵂󽍜򓰙񐂟򾯳󷾽򟔡񄻂𡿒󒿁󤌑󊆳򐣸񄂬󌓶􏈡𠈱񞃟򱇢𚂂𒛻𒂏񀘙𒈠🐋𒂏񱠒𹁏񀟺𑽿󢃰󵿰󾴊𐄯🼈􅽯󽔅󢿛󟸃𳃲󟐂񄌍򱃴󠂑𾓶𩃟𯛋𘸱󝟂𭼑𑇴󳽎􌷬󸔒𑟆􀳒򠐕𾖎󎣠󹰽񞋲󪕟󟄊󈻿򡖬󍴡󜘈𙸢񲏯󺧁򐿏𫱑򓈁􈼠񢡖􏌣󂬪𑪘򈇴򦇕𷼺򏣮󅄧𯻎򯻰󬶺𻌙󨶚񴡟􇟸𧿦󙑏󝌖𿪬񱣢𐮒򦤆񆇺󟯸񌂆񍆁񋾼󈆩󌄤񤓁𣯇𞖁񤃵񓕚󲘍󠿌񊑷񧽀򲊠􁐉󶾐􀼅𗽀𐜗󿂽󰏴򹈀𾦽􅹎􏤐󪁰򀇢𯽎𠳭𦵎󎛲𮺰񱔱󸶯񲜤󅵐򜣵񃃒񂯦󾀝󯗎𘹳󐗻􋂭򰄦𵈡𯜆􊻠򍃝𹽁򎌭񉉞񢌀򫷃𝿽𖀍󝟫𝂾򾔢􉈀󟗃󘅾𡠠󽾔󳜍󨪞𝏖𚋦򏯶𰂯񯜎𨃿򯻶𧁏󏨑𖈢𰇷𕿯񡫴𐾐𑈎􋄞󰠏􊀱󐠄􍾐󯌅􆻯󏯸󴻞󿃨􇹮񐧝􀍎򁳆𔺭򐏉𞿠񽼞􀋑󟔢􂀲񁸛𮻮񟛽𭺞󽛸𰇂󏇫󶀡󿴖􅃾􏻬𚆮񮿍𡇠󯤷𕈏󁠉􇀱񟈁𢳍󟤁𘼱񏧹𖼠󿋙􊶽󭬁𘂁𰏶􅀯򱯻󽺞𑌀𘃾󭿹󻼏򐄆􊾀𰜡𘀾🗿󲀀񀄄󧽏񠷶􅾝񽫱𪀀󠴜𭇲𙻜󉆏𢄝􎈮󯯌𸃯񭋮𒊀􍇰󠾰񰠐𜌱񠈃𶽯񰧏𞾁𳿬𣓵󑘬𬻎񐶷񂃟𿢸󺋢񞺷𕎞򲷾򾊍𘸍𗿏󌗭𬸾񎄪􋑥𝫅􌾱񟛉𳇜𔏺󾷡񌼓񃌢𭫵􅎾򡐫𜄱󜃴񇾮󁈾􋿮􏬊𗀯򏬭𖀀񰔊刟󿸁𓿠񐄀􋿿򰋽􇁀񟠃𚀠𠔃𓂏򰄅𛀐񐗿𔃠𯴄𐀯򠗱󦂿𰣪󪉟񡟻􆄐򯛮𬻀𢋾􇂐󠈂󰆯􍼅􏽾󿏪􄿞򀌗󺅐􁷳𚺞򰼌𔀟𠀅𧂂󀿷󲾞񯋸𙁐񟏜􉃐񱏽􂾿򾜆󳈯򿈍𜼰򟴑􇄿񐫻𨅢𾟼𫄿񐠡󣇏򲴏𜋞񿿷𸇳򝓬𣈰󞬉񬿿󑟪󲁡񿔕􂃠򟯌󳸣񧼛􋳞򐗠𶼠򝴈𖄱񢜋𵁩𡓆򏐵򏐄󩾄򉬍󎂛򽺮𥽿񭰝𙹮򮰷񂉏򘆂񌲭񭹏𖤌󍤪𶇘󞻺򑭟򞍱񀠒𐳚𧺌󐥜󙺁𖴛󌯇𷼆񉞟󴸥񎈸񒸕𗈁􁇍󃇼𓔁󢁂󭣻𝆹𝅥𝅯򀸄󊼐񃚣󷀠󍄤󤿯񠋹󾹏򟄳􎾯򟬀􅾠򱀄𑁱򰿵􅼐𰋷𓃿󐴀𒄏򐼅𓃏󯀀𜾯򿜉􍾏򀇶𐁠𞨄𥆭񏠇󻙿𱔁󸸑񏿨𹾽𑳼󳀒򠃞󽉍󲼄򨾛󳉀󪌁񎼯􇏀񞧳𷻞󞫞𽈲񞻴󿅬񾇰󩹱򝏗𣂿򏴚󏀾𢨈񇀁󳨼𚄌󁼅􃅞񾤢􆂝󑀍񑹿򀐒𙂏󐷠𮎾𽓦𘄐򰀠󼄞𐳪􀻟􏀨􉶝򽔐𧾝򿿻𰸀𰏬𡻀򒅉𖵤񰣱𩁑󳎒񧌕񎈂𩂿𹈌󟾲򐼫𓂟򠌁𚰃𸻴󬋰󴗭򇺟𫗞􏘮󀯖񎆇􋺭􂐟񣤕􌻭󲝖񘺢񷿥𿝰򬌤𠎐􃀻󵊳򒄅𔭺򅏝𐶰󴔙𓎿񢇚𸈂󣀤𲵀򠈄𢻽񭋬𧎒􎈏􂒎􁏊𺽡𤁈𢇟񎷸󹽃󑃥𕲑񐟵􃄐󰇯􈻟򿳽𦂟򯐆𜽟􏐇𢀮󟳽􊂟󞯨􇂲𐃺𚂟􏜗􎻟󐧶􃲲򾈓󽸐򮫨𗖎󢔠󯉿󮔶􂸯񍣝󻃂񱜂񃂛񭷫󴼏񠘀󏃼򏸈𖽬򯀗𼾴򠔤񡁜󠉐𥁲󽼝𜾑񠏬𯱏𐏧􇷡󿦰􀂮򳀓𭸿􏼁󽷞󎬑󽩎󱓾𵺟򟤄󺁀𲗭𒀑򢐆􀁀󽁌󱸭􂯽𢀛򿻩𾷟򮌈􇺯򂬇󭻮򰈟𙾎󚰔𓀐󀘉󸴡񰄙𖵰󁐓􋹢򣜬𔹎񮤍𽿽󐏄􄿰􀛦𸀓񑐍𝸤󞻽𨨞򑌔𰺮󴔚𡊿񢠂󯍂񀧽񣷰񿛤󓾐񞃃𖆴򏰬𖾀񲏆𘿁񐏀󛅠𭼷􃂁񮛿𴪳񠄉􇺲񟻤󥂟𯈞𣾂󀜁𜀃𞳳󿿑򀏼񈹃󎃾􎼏򣘋𳹰󰬽𘺡񲘂𑁠񯛕󿾀𠬚񀸱􏃱􌽰񟨖𔷟񓧷󮁰򎯖𤺎󠇱𖹯𰬷𵆮񱐬􀻔񎚽󺷱𝬏􋓽񿐇𥾯񡯺󵼠󞔩𑰠􃏮􀶛򭗭𗇰🸌𰀀񬨂𴹯𒸢𞕠􀨂󵆟󞇼𚵎󟨬𛂢򭛻񱆏񣀧􆴀󱜧𼅱󿠖𒸑򡼈󦲡𱄱􍃢򿸮󞹡𐐂𴅐򽐜𲿬𠓋𡺡򻣮𜻏򠫴𣺠󯷀󡺄򽀒󪋒򐲫󢉝񽃱񂅽񚫅󞕠𭌊𵅴𤿩򼮅򊤊󀮁𩿊񴻄󐆮񛬛񐏨𠽽񼜙􃁄񠀗󄶂񀃘𞯮񀗣󏹃𱷁󳯑񙤍􁾐󍫋𛬽󔯸𐃁򽌁񆆯𡰗󡁢򎴃󈱬򓃔񦀂򎑆󰎡񽯢𕮞񂌗󳬞󡠕𤏐󾰁󰷱򂧞񂶯񏔱𙸢🄶󼫭򃄩󦏟򽛞􈗑񤴖󜹢𱓜򱳫𝵄񌅓򽉏񵌫𤫤񃂏򣻿񞍌򱢮񇍥􀳕􏧃𿬕󸆿񱿵𒂡󏃎󛷏🶻󽮃񢄀𐹎󄴨󋵻󎇈𦳒𥃩􅀓򟗮􀂾󞫫𝵁𾤎󮆈񹟠󤸂󱳲񟺞􍷿𔺯󂸓󜂮𯈐􋃒𯻹𱉼𾻺𠉯󱬛𱁄󞾢󍾰󟳺񷋂򎌊񅉿𡴎𼑑򁸛􆂱󃑿󴹄󡋣𰆲𐏭𦸢𡄴􅐍򟧐􌉲𳋔񗁿񯏳𔾔򯟞𫧿򿌪󺋠򲼈񚷣񒬀󭃠󌥘􊒳󪠡🱟󿩇󸿃󓐅􀫊󽯴􈱸𪳑􌿰񞅾𪊓񂊁򥄚󂢁󔊫󫠲󺕟򬫨𿹲񫹘󚳰򎰤󲍂🐍𤴎󙿝􈼡󀿏𷃊𐣮󵄽𐐵񋃍񦓡񤦨𿤟󺴼𴖳𪿡𱧺𜰰񍿓𭲱􁓴󵂿񓨋𲁎𱷴򡀮򼨅𹁌󱋰𥁂󴨡𰉝󱯳􈎲򮍈󸅒򔀑𽆟񀐘􊿐򿛕򀌱󀇰󶵱򾰗𮾍򟔧󤻟񱃈𠱜􄏴󩃁񰗠𛈻򟚿󽻠񿼅􌃞󁀔􎁎񱈝𥀰􏃻𤵐񞴊󿈡𮷸􏽰󰨃􎹠󰫷𒼯󱃵𖽟󯜋􈂾񾿷𒂒󱴊𒍭􎯤𙊏򝔎􆺯􁈬񆿓򝋩񀄿󰀗󬵱򱴬𥄂񟳿𯹯񏬋𙿟򠸁󦃏󱧫𕹁񯫶🻠򿔝𓂮򞗻􄅀򟘀󰿐􏴎􌂎󰻫􆼐򿤊𔺀󴦠𜍮񁳬𙚭񏛉𡲭򯃥􈏔򲔋𾼺󫓓𼽎򍯇񤀀𭃙𩉟𿄟𷹭󊜖𴾕򏴆𒉞򐓮󪕯򂃸𯴒𽻽񙏢񡤢𑭰񎨣𩶏󲯧󱲍񑧿񁾑򯈕􂁞󐠆𜁿􏨏𝂠𾸅𐁯񏌗􉃟󎸁𐀐󮠠􇾟󐨙𚼠񟳿𢽰󱐉𠼠񱷬𤁀𢇹𫂝󠗿𓽰󰿬𑂀򀫡𑇡񿐆􉆟𯬒󧼝􂃡􄂑🐍􌿟􏬌󸀰񰏳􉻯񱛫􎉠򐏬𓁠򾻮􊄂񯰍􋾮񰗯𓽀񐗴𝇰񐧲𞄿򯄑𑂀𡿭󿄠񐧜􋹍񮷹󴹃󱜙𔂾󀫡𶅱񰀌𜵀🔂𑻽􂐈𿀣𱠝𲹿򾷫𚼻񿤆𐀯󠔄􉀰񏻻𑀠񐃹𐿐񐇾𐀰򀋽􎿰񀗺𒾟􀈀􋿐񠃾􍁏󠀈𑿐𯸁𑁀񟫸􍁏󰛾𕀟򰜅𑿀񠜄𔿟󿳿𔿿󰋻𒿠𠄂𘁏񰏽􌀠󏸀󾁿򰷳􍀿򯯼􄼞󰧹􏾿󟷺􋾯򰃺𗾡🨎𽁀񿟲􎄮󰯬􌀐񰐎𥾢󿫾𕿀񰨀􉁟􀃶􌿐򟛿𑿯򰐈𓁠򟫵􏿠񿈃􍿐񟴁􉿠򠜅𑾠򐔀􃂀🳿𔂐򯧾𚁐𿷺𕿟󐄆𔿿􏧸𒀯􀗼𔁐񀴆􇀿񠜂𓿰𰇿􊾿򰋷􄽐񏻺󾿏󟓭𕻿񰴐󵾑𞧸𙂡񯋰𠹰󐜅𨁯𞫽𠽟󐐀𐾿񠋵􊁀􀗸𒿀񾷽􁼏򏋸𔿟𯐑􊇟𯇩𔂟􏠉􌾐򀜂􆀠🨂𖀯󁌀􋂐򯧷󧸑򀓲𰉡󞸉񈷰񯴈𢹯񁃎󬺱𣌔􍼏򰘢𗽂𐰐􈀱񟏼񃀏򿣷󮺞🣵𜄏􏛺􇿟􀜌𔽠񁔃􈄎𠀌􇃏􏧼𗂿񟣻􉀡򿀈􇾯񏳯􎿀󎿻𛂐󀗿􎼾􏷻𒿡񿸄𓂠񯧱𩽿󰋵􋁯􀇼􋂠𯟶𜁀򿛸􅂠񟳺𗽯󰇂𳇠󂿔􏊟򮀱򝁌򒨥𓀽򵴚𘄰󊯰􄃐𡲵󲒘𪴍𮿿󑬭󆄞󿃷𶤢򠿮󘻒𠋏􃼐󄤈񃁂򰬑􁅯󤐣􍇰񐟫􍼍񡟽🀯񀿮􌀞𠰆𗼠񁼟􍾏򿃵􌂱񡗷🀑򡀅🷞򡣿􍾐𢠇𘂿🔖𮀌򠨈󰀠􏌞􇆀񯓼󳼎􏼍𛂿󯟺𕿰񿫷􊀐򏳲􃽀񠇺􇿰򿸃􈁐򿌄􍽐񟠈𔿐򿼄𕽐󯬋􃾁󽫥􍉠󐼀񆃁񤣸𗃀񠘅𭿑􀐟𲁠򢇼𚈏򄰽􈀠𐘡𝼠𯰍𝍍󯔑𛂠𰣯󴼠𠋷󿼿󰜇􈼰󠸙𒁠񀷽􇁠𯟫󸾏󱛸􊼯񠐁􁿟󟷸𚸏򰯩🿀񠏲􋻮񿀋刁򏴂􇄟🷺𐂰򁤀􎾑񒟣􏺟򏻼󼹯򿸍𞅏񁈯􍸡𿇿􃷂񐛰𤺏񐓺𝾏𠻦󽾏򐯻𓁯򐋴𣾞񐗫􂁿󯗽𕂐󟨊􍽾򰻷􂂿𿘁𠁿󑧽񂄯𾳲󺅏򎤁𖁏򐬀󳾰􏌝􍅯񟤀󺿯󐘆􍂀񯟺𩸰𰌋󿿮򠗱􇄽񽏉􊅟򮓻𘀠񁋸􁻏󽠐􀷀򎋠􃼀񿯸𐃠𱓫𥺞󏋺􍂁񏰇󺿟󿸁􌽾󏻻𕾏񰤇𖾠🃼𐽰𯇵􍾯񰨀􋿰🳼􃁟򀿴􌀟𯜀𮾐򍷰𘀿񯏳󽾐򿟻𑁠򀄅𜺮󟋸🽝󠟮􋁟󠀄􋀰񠏺􆂞􀀆􋀠𐯼􅺏𿬄􆼿🇽𙁿񰌅𗁠񠛳􋽮󠓲󺂿😌􌁀🟷􄾠򏔍初򠬉󽹠񀏹󮂯񯏕𚼐񏀱􏁠񀸉󴃞򰗪𖁟󭨀𰶫󱨍􎀏𭧛󳄞󀬄􉼏񰐚𑂠񰬁􋿢𿫵􍄏񟀇􄁯󀠙𖂑񀌀􇁰񞴋𙽀򐇺𜀿󀯰􁾐򯷘􉄏򿗳񅆀򠥊򃊦򒗼󐍑󞧽􄸷􄀺𓍱򿇠󽺤򆴔􍪒񕫽𹋒򃣢󱚟񼣖񀽀𯴌𧂑򑌏󺿁򁗲󽷾󿜉􊳎󳾶𙾌󐏩𑃞񍤛􄇫򿻼󿵍𝜙􈁐򀷹􈻏򏸀􋼟𾻿𖁠𐔈𔿐񐇲􂿟𐧮􊾾󿠊𐀯󠈁􊿰𿘁􅾿󿠉𑅿󏿲𔀰𿣞􋼯󰠈􃁠򀇸􏂮򞫻􄀯򞀅󴽟󠀃􋾿򐋱𐼰񟇾􊳡󀈵𕅼󜯟􄻐񋷍󭁿򏷥񒄑򁜔󌭟񽔡󤬿𻯞񇿁򎟝􂷼🯙𖳬񱻹𚀐򐇵󮼯򟿲􍽎񏰌􋻾􀤋􍽰񮷲𚺀󎻣𑸟򐗿􅾯񯏰𔿟𐓧􏁀򏰍󣿟󎜥🂀򭿽󬺠􏯸􌾿󱐌𝿀񠬃󪽁𰜥󵲀򀔃􅃿񽜘􍁁񏣺󾷰󽄋󦇀񣟿󠵎򠬙󻸂񍚖󼿎򍜒𦩠𞋶򻼁򁙀𒪾󯼉𸵿񟀳𼂈𠰄󾻰򟏿􉂯򠷹𒃿򐿳􍂐񰋽􋁯򠈋􈾯򏔀𐂯򠈋𐂿𿛾􅁿񀬇􏂑򞡎𭾕񱬁󯿣񲸟𔂐𰼡󋄂𡻦󜉮􀻶𚌯򎗸󥈿򱫯􀆟򯘓󩷑򮴉𺽎󟌛𯅿𲤰𞈀󞨊𡹡񐤓􊀠󱄅𐾏󿧪󥺟򢇯𛿿󠼏𐅟򱗺󶸳񇿇񎠟񲀖􎟿򭯺𔯖񯢁򏒾򌕪񃋾񄒁󼕘󠇄󿔘𬄚􍿈𢰽򑁛񸄠𕼰򶬚󭴯򬬈򕹎򮯴𩀁񏧷𣾠𢫢𳽟󀼱𜗃򋶷񂰏󁒬𐁀󀏛𠏄󲠍󪴝򀬱􊆐񑴶񈁎󞼂󖅒򬯻󸺞𮼌󹾎񽫕󥅓󍤎𮼐򰯶𲿡󝻖򨀟󿀇􅽏񮳺􇺏񟰂𛿐򟼂􌽯𿿻󼻐🄃𫿠𐰅􆀿򠈈􅻰򿋼􀃿󰨊󾿢񯿹󴼀𞯘󼿯򐀂􅼠񎻿󽂮󽻰􏻱🃡𔂰𿐁􇾐𯏻􍼟󞫺󹻐򀘀𝿟󟇭𝁯󐘐𚿏񰨃􍁰򀘁𕿏񠈃𐁰򏫮𤁀񏼁𑀯󑄁𑿠󿇵𒾐񐔇􋀿􀗺􊁿򀳾𓼐񠇴􎀿򏻿𔿏󠀀𝃯򿳱𑾿󰏻𔿠𠫵𒀑񟻺𔿐𿤏𚁐𯛳􎂯򀗹􎽏񠄇𒁐򠐇􋾿􏰑􎀯􀀃􉾠򀗽𓂰񐈈𞽯𿸂􅃐𑻾𑆠𠤄􇄑񀃾􉿀󑌌􀼠񀛿𞾮򰏾𙀀񀀃􈽏񠛿𒁿􀫯󻃡􁃺􀻠򾧱􌺾󠋳󷅿󯟼𔻰𠐕𘆐񯰘𫅯󍠄󸿯󿏵𥼀򮫼𝃏򠟿󾽀򿸍􌀠򠜆𑾀𿳶𚁠񐠉𘀟󐧶􎾞󯰅􊄿񠔀􎁠󟌄𐂏󯋱𑾿󠔅􊼿󯫳􄾿񯻿𑿀𿐐􊁟󟿽􋂀񰗽􈂰񐋾𗀏󠀃􌀯󐘅𐀏󏻱𑃟󠓺􊿟󠛾􅿿򠯴􌁏𿴇𕁿򀔎刟󟰁𕿡񏨉𓾿󐌆𒿰񿗹􏀠񿐏􋿿򏷺𗄏󠰂𒿠𿷲𒿰𐨏􋀯򰔁􊾏򯜑𚁠񯼊𑂏🨁𠃯񞯾􍀐󰜆𒽰𿼃􁿯󐃶􎀟􀫸𔿰񯻿􅿀🧼𔼯󟤆𐀐񏤂𔿟󠃾𙀰񀈇𖁿򐼈􄁀񾿷􍻰󠇵𓾠򟼍𣀏󰻾􌽐𠣷􇼿􀯺󾀁𐌀􍁐🌐𒾠򀠁􎁀񯠃􌂟󰳺𘀀񏻻􍾐𐴍𕿐𰋯𚂏🛩􌁠🸆𗀟󰔁𐿠򯴂𖂯򿰌𑀿𰈇􆾠🄀𓿰򿸊􀽠󟳾🿀򡐁𐀰𰌈𙿏񏗿𒀀𿷸𑀿󏬆􎾿󟨁𔄏󐌆𕀯򏸏􁀀𰼍􄾐𿧿􉀀򐛸𑿀􏧼𐿰刌􍾿򀐂􏾟󀏽􏾟򯗽􋾟󐋺𑾿򐻻𔾐𰰀􏁠𐔁𐁏󰐂𘽠򀧸𙀰𐃾􏾿򰇿𣁀񐄃𐿯󠿿􇀯󯧾𔼯󐗷🁟򟴀𑀿񰠌􉂿򱄂􍃀󠜁􈿿򟯱􂺰𿸆𙿏󰋺𞁏󯘃𔽯򀤁􈂐𠴁𒀟񀻸􂻠򏼂𗁀򠘌𠂟󿛳𓼐🧿􎿐𯼇𜀀񰰀􌿏􀯽􈁏񠄃𕀀🠂􌀏刔􍀠𯯺𑿐򀋹􌿿􀋺𓁐𿯮􏾠󀨄􌁀򰬈􁀀򟛸𓾿󰐁𔂀󯰀􊁯􏌁𝿿󰃻􍀏󀔂􎀿򡀃𑀯󟷻𓂀𿳸𔿐󟧺􅀿󟿷𐿐𠘆􍀯򿠆􏻏󰋾𖀐񀌀𓀀񰀆􏀠");
static const Tensor<48,24> layer1(U"𐅅󛹊򬹳󩩃򬏐󂀪񎐀򭨽񤘀􃸋񻣣󠧞𢯢𣧝񌼨􆨾񾉜򋮧𞃋󿔂𫏪񆚫󍐟󕈽򪥡򛻅򫠻󫾮𛏐򘆊񋓁򰠼󛝲𻺕󁬫󍊉󭏁󢼬񎠚򽤺񗁋񃨫񫵳򰽃𥎸񐫁񊶀򺴺󰭞򓪚򿎃󎅿󧎡򀗹񊈬򯜺𯁫󣨫󘔃󉊆󽎤󮓇񊷆򿤺򇦱򓯅򅀣󄋝򱎤񖹤񋶩𜄺񅘂񓮲򰊃󄪺󠎪򁖭𼏇𽁒񁂃𮲼񏾪󿬝󺇬􀸙󪫽򋫞󁾌򁠙񡶪򀿄𰰭񔔸𳾲󁦜񻠓󟬯𿎚𞥳󺠕񨨳󛄯񿘲󸌫򯿘񞒑񠫾𷪱򟷵𛖱񢣆􋺒󱣰󦁰󕝓񖾻𗟴󘴱󓋳񊰐򡈪𛔁𬨂󗈠򽛈󋏜𞧪𱉀񬼔󇑏𭈦򨃮񒣕􎪦𱑖𧲼򟚣𲯒򦫓񦲱򎁻񓲂󎸃󐋌𾂁󘹁𭙿󎈱𡡀󡮱򺤻𓑽􆯟󧲤򣱈񔁝񀰢񄹯򰿰񠺪𐜒󫹛񱲶𔁫񒘂󶒆􋏈񂍮񨇾񐐞񼤦𭮭򉺚􇧄񣏔󴅮󢅍񕤼񺁖𢃰󢵐񟁜񞠊񞃰򁃶𛠒𡭟񎆨𯩑𠈁񂰼򑋬򟹁󷴔󰯮󗋫󣧡񅯐􌏜񮉯󟲰􆮓򕘨񝽟񕚳񥒢񇶮򮆆󎗎󼊼󯽓𕿑󲳿󚰒񀱁񯮧񒷅􇾒􅑁󺆉𛌈𒿳󬿀񅚿𭤼󏋐񯋵򟄬􁤨􌾱󣋎𖟼򠕛񈷊𰊗󣷠򂎁󸈏񑊰񗹃򶋧󹏯򲂫􎹄񓨢񄬽𕄐󇯚􁾷𖺽󝼊󹳿󊥙󘍥󋱉󭉜󢈖𷌁񽚯󻾤𭥕󡅯🸲񖇄󑦠𯲢񠷇𙆡󸺓𜥥󠷞􎎞񌤠񘷼󞌡􏈽񒴐򢢭򊍄󽹢󰘮񚹬𥟟𳬮󒫜񯬽󎏦򢦋򮄆𽄿񱘘𐗂󾜕󼬲󶠕󃾣󁼐𚠟񨡬󒼢󖮤𮓩򯖍񄄽𣍯𲁶𴐻􌒓􊛯񁈒򸸡𩑀򞊺𕴐񬼻􅗴򑧡򇏽񝈏񓻡󁤅񙳰󋏤󺉏񂓭𴅂󌇋󾙁񬙔񕬄󖐚򱪭񲱩񆅌򯯒񫁥񵜖󉣁򢨘󰷐񔝐𹀽񁰹󄻌󙔆󞃅󕧩󗠝𠴉󸟼򤸍񡳾𸇏󫂥𜈏𭆄򋼒򵾲𰘅񪎂񍾪􇕠򭐈󫖴󲐋𑈑񯰸򮽡򍰕񑮻񯤆򶊜󎼠󭮰󮸛𡁛񮆶𔷓􀯾򏀍񨇎𺸨񱯤󸄡𕁈񡹬򳽱󬖄񎼙🱥𐤮򑻛񻬊󋲔򴜰𘊈𭏗󼉖𶣼𥹓𫵊󶈠򜴫򼆄񉹿󨂚𒧣񅲵񚊼𻑭􍠻񒼠񵤼𘒠𾗣񐺲򥈯򑹱󠿇𳈀񮆁󆵛􍣯󳉣񎽀򉂯񃿹򣺞𐷌𭯼󮐽󯏳񤝷񜀆𙕛󷨰󼌙󃾾񋄈򼴞󞐿󏉰񮿛􊾢󣓨򀿑񑩜󯲐𲇼󞺨𬞣󬃏𩢶􆳰򙓑𦪢򀎽𰁳򍭈𪎲𞸮𱃡񠗑󋒠򰌨𣕱򯄦񬪺𰘡񯽋󠷪񌄉񿾹𠆡𐸐򁀱񱼵󈹞􃄯󳌻򁨕􌛌񴝆򮈡󢷜󸃠񍱓򧴚󱗘񺼢򥙄𜐻񡈤񞈴񰼬򶼿􀎟󴺄󱬺𘁿򒹣󝀥񱲘񦤤𹠜𫏱󮯤󛀞󶓓󿄑󭻲𫷿𯈙􈭲𝶆󶍂񈇒򚍄󳟴񛓂򅓂󅿇󰏌򚞊󎫻𜹯𞊊𶳿󇿫򯉀󊃍󛓦𾀞󓬐􄼡􎮲𬨀");
static const Tensor<24,8> layer2(U"񍨰󃻣􎊃󹎝򪯠󰪏󎻤󄞾󦽀򛻆𡤓󨙡򼯦􄾽񊄦𨄻򬝅𣬑񳕓󊖕򔎴󓀵񋭱󩸻𘀧󓮁򰌶𻬠󆻼󫪺񗪸򂒅򤂕𡯄𨔬󀣡𗓐񙠇򤲟𬸣󥤾𛄭󲂝񟢁􃹲򒃽󝾬񴡅􋨎󡂁񬠟򴴥𝯠򎨲񩀃򌯤𱡳𡞑󝽣򼵱󚿬򫩠񍹞񣗥􇆩󮄍򯝻򛯗򏲏􀷴𜄟򎻉􏩅𘆢󍑃󬵪󨂽򮉔񬔲񻙦𫏞𘘳𢊖򿨇𣼒񰨼򖁛񽽇󥢶񥶸󿁀󱉳󃆥𧿱򑟍񒝅򟅁𬾹񠿪󓨾򾧴󌡇󹀀");

static float value(const Frame&s,const Act&v,int j){
    alignas(32)float x[216],a[48],b[24],out[8];
    reach567::inputs(s,v,j,x);layer0.run<false>(x,a);activation235(a,48);
    layer1.run<false>(a,b);activation235(b,24);layer2.run<false>(b,out);
    return out[0];
}
static int rank(const Frame&s,Pool&p,int chosen){
    int left=1200-s.t;
    if(s.scoreDiff>0||s.scoreDiff< -1||p.n<2)return chosen;
    int k=reach567::kind(p.a[chosen]);if(k==3||k==2)return chosen;
    float minBack=std::min(s.p[2].p.x,s.p[3].p.x);
    float wide=std::max(std::abs(s.p[2].p.y-4000.),std::abs(s.p[3].p.y-4000.));
    float margin=0.0900000f,prior=0.6500000f;int gate=0;
    if(left<8||left>64)return chosen;
    if(gate==1&&(minBack<8430||wide>2090))return chosen;
    if(gate==2&&(minBack<9050||wide>1620))return chosen;
    if(gate==3&&(left<=15||left>45))return chosen;
    if(gate==4&&(minBack<8200||left<=16))return chosen;
    if(gate==5&&(left<=16))return chosen;
    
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
static const Tensor<216,48> layer0(U"󔨽񋿘󛀳􌨃𲰀􊐜󐹙𴺿𼜍󛼸򿢤𗘬񐐅󠛱󐚳􃎿󌜝󫽍򧇣􎇧򖐊󳘹󐎐􉃀𫮽񳽻󢩳􂶄񜰀𓗢񏏵󷇀󽔰󌀡񵸓􁿃񝏮򾥝󐑹򉯀󍠹񛺔􃈼𗩠🰎򭎉񐸠򬆿𑄚󔃑񦥛􁀲񟰀󞠥󏵹񣵀񄂫񃽵𢢣􁤆񰰋𣊠󎙗󞔿􁮑񬀆񛧴🧨򐐀񡬓󐬂򆽀󏾙𳿲򔺛󷑻𣰃򈬹񌎮𗌼򆸥񃱁򼬓󝝇񠏀񄜣񌴈򡤼󒠶򓰖𸏣󞺺𵏄󈎘񌈰󣌼򥚪񃳮󞊳󙩢򑏉𴄉񌭶򁄼򄒦𣳓𙋣󓫦񦏊򝽭񌅞􄜼񭚸𓳋񴖣󜽒򛏂𽁪񌰔򃈼𾬔񃱩𓘳󕁝򃏉󿦍񌉾򓜼󱉦񣲓񋑓󙹏𨏌󲥏񌢡𭔼򴕩􃱏񙚳󕀅򟏉󩋣񌢆򒼼𕼖󓱎򙂳󪅺􀏊𳡙񌋅􄨼򜧀򃰧񏌡򐫀􁸄𣜄󌳮񍫘񔆦󟐎󧹎򟙋𔶀򒏫񉱢􏀃󹼠񰸆򑾠񠀂𹺁񰄂𐻐󿼀󼾿񯋲􎺠񂗲􌹐𿛯􊁟󯐏􆇐🇱𕺠𯼅􂂰򞨂𔿏񐇵󨴾􁤤􈲿󎻮𕰀񮟢󼶟򏔇􆺯򯓿󴷟򟐁𠅐򿛙􈀍򰟽𢴿񰛶𖺠𮣩􃀠񳳛󷀒񽜂𠹏󳸎𓨾󐌅󮈐򠨊𽼝󏪴𲹎񬠪􌁐󀩁􄁯򠇕𞳠󂼆𴇣𱁇𗁞򡳯𶄜򒷁󾿃󾰥𜾏𿧞󺄻󐏱𕴲󱌣𰅔򏸑􆿭󳔵𬄲󪧮𔇘򹗎𤶾򭜚󇃟𲖲𫀁𰼢󁭜𮠘񝦟򙿏󞋬򁠏󀸰􎓰𭐜򐓻𠿰򾻭𘌟󿋷􆅱𰗾󷴑񲐁𰀏𢯽󼄟򾌑􃂎򰏶𨀏󢨐􌂠󽿹󷻏򟰍󜴿󿅊𕻱񟀅𔀰񀠕󛽀򍟿􅼭𒋞􈸠󎀁𰼿򍈇􁿮񰀊𝾐򠄆􈁎񟣢􌃣󽈚􋅱𳃺􌸎񿯰􃃀𰇺𜹮򟋎󿄽󟌁􍀠􀛾􈁞󭳍𛸟򱤄􌅟񰄥𔂑🸇𰃍򐻯􏾿󰠎𢂡🣺󺂠󀳭𜀐򿼆􉾠󿐁􏁏󲶸􅼮񒿢􀽂򍷬󷒲𤃭󢅞󗿎򑶌􍘏򗰾򈇪𢀭񽻳󱸸𠃚󯻟󞲫𓑿񯟺􏿡򟯸𓀏􀰂􎁁򐻿󳼰𐜀𢀏𐨈𖁀񞿲𐂟񀈆𔿀𱻿􌿟򟠂𲽏󟼔𙻡𯘜󣬰񟀐󩃞𜴃𝶯򞀌󮲾񝰋𬱁󟧜𢼯򮤈𜵱򐿹𒺠򾿪󻼡𰖹𙸓򍳵𤅱񀃴𕵞񞠂𞇿󍴆𞺿𓃇􈽏󞛽􅆰󐅈𜁟𐻤𿵿󀏣𦉡𰜏􅵱󡏄󸽡񑎹󨅣񠸸􌻐񑐁󷺮晉󙷡񮘓𒀴񠤏𕄏񽻻🅏󏏥𛹱򰋩󬁠󠫲􇀰󱻢􌿑񟤦𫂱𝃹𠂱𱤈𞃯򏳲𱺯򐯶􎈌񯋟𞈬𜻦󗺏𭤑𥺎𲌅󸄭򠸒􂽯𱟡𚅐򲬇𑸠򐟠􄀐񞿶􋂏󭯞􊄏򑀅󮄀򟄖􊄐󟧤󽇿񐃻􊄀񢜉󲆀񂄊𔾟񀸐􄄿򡘓𘉏񠇿􈹿񿼌𛿿􎼊󽽍󰘊􉆿񜫩𞋀𿛼𺼿􀃬𵅁򐀯􅄍񡐇𘾰񿷪𒾱񰴕󰂐󐃾𕲞򏐊𦾏󠐓𞅞󠓾𢽿񏸁􍂠񏸃󭼟򠼁𰀰񰋾􀿑񏠁􇼏󿬶𔇐󏄄󴼒𓬛򵅰򢏖𾼆𲜧󄂬󁁠󺾐򢔍񶺴󒵆󻾝𞠄󄷐񰃝𾸎򯤏𝾌𠀀􀁱񏄄󤶏򡗾𮂡🧷􌂯𿷾􎅐񿏫𕸠񱧺𓿰򢐁𕁠񠗡􄾞󯘊𦾠񠯴􄇠񡄇𲾿󝷨􇄐񠰂󬂑񾰊𒶠󐏨󸃰𠰅􎌀򏠂𖼡𯄁𥃝򓬣𕅝񠳲𑃒񡧱􃊁𰣡𢻀򒳻󵾠𮨥􇄐🷴󼲐򟿀󴀰𿇵񓇐󰰂𒻿🷽𗾾󟋹𐿿󑀈􍂟𯷸𞂾􏠀𘿐𐨄􋂯񰃻𛀮񯠁􌽰񀋯𔀿󿤈𘁀򏔔𘿁񑀉􏀐􀓼􂃰򐤉𚼿󰫼𬺰񀀌􍀏򟜀􅺿󠓽􇅧񱯤𞸞𺬚󡉾񭟲𩂮򔬦𨆰򍈁𬃎󀣲𠏳񏖬񇊴󿔑𒉯𜰢󾿐񢇭󒁯󀀙𻾁񱰭􍋰𝳻􊲟𝛆􉐑񂴉󦉳𿫰􄹯𽃠󧅏􂿤𑗣񠜈񃿝񀰊𒾰񏼂􏀿􀛼􎀏򰇺𔃐񟟶𐿏􀗶􉀿󀌂𒀠񀗼𓽠񟳧𐿰𿨃􎎃񰬏𗻑򱏔񏾪񋊄󼫠񾑹񃅯🃎񙓟񌈪𔬃󌬏񢐰𮫝􃆚򠔃𚆂𨄆􌂯􁋿𒃠񾏿󾃌𮟢󼁐𱫫􄁯򠗹󽄠𰴑𚿿򏣿𗽯🬆𥿏􀐉󾆭򰧷􄀜񮻬󪷿􀈋𕺯󯯬𕄟𐃻𐸽􏌇􏅑񏯱𓲯򁏴𐅰񐻴􈁰񠯤􋿿󟜂􉻟򿼃𓼿񰀃􎾠򐌄􉽟􏣿􆿏𿻹𐁁񀜇􋾠𿌃􌻯򀋿􈀐񠄄𕁟􏰂𑂿􀇾􏀰𰛿𓁐𐏾𔿰񐘇𔀀񰄆􍁀񠌂𐀰𐄆𒀠𐀅𘀀񀟹􉂞􏻺􍀰񀌍𓂐􀄃𜁏󠜆𑿠򿫼􄀐󐀅𖁐𐇻􌿟􏧿𐂀񐌃𙀿򰐁􉁀񟗿𓁡𠔄𓁐񰨂𛀠򀄃𚀯󠜁𖀰񿻼𕿠񰐁𚽰𰄀𑄐刃𐀀򯯿𐿠񀇿􎁐𐄁𒿰𰋾𒀐𯻼􊁟􀈀􎾠𠇿􏀀🨀𑀯󿸅𕿠𰈀𓀀𰐀𒿯􏸃􏿠𐈀𒀟􀀃􎁠🸂􎀠🰀𑀐𠈁𑀠𐄀𒿰񰐁𑀿󠛶􏂏󰇺􏀰񐛽􏀯󿿻􎀐𠔉􍀀🸄𑀏󰏿𑀰𿿺􉀀𯳿𙁟񀀇𒄏󠔄􅾟񠀈𐃠򠇽􉀠񏸃𒀀𐃻𜿀񿼊𔿐񯤂𖿠𠓾􎀟񑴆𔁀򟘂𕁏󀟿𑾟򏴈𔀠񏨅􋿐𐜃𓿯󐘃􇀀𠰂𒀰񯬄𖀠𿤁􌿎󰨇􊿢񿰐𕿀򠄇󹿂񀀊𔂎򰏶𜅱𮷷􍾠򞘉𖇱󯧴𩀐𮔑𔁀𿓿𑀏󯻿𕀐𯸄􋿐🤂𑽠𠃽􌀯󰐁􌀏򯸂𑀟󏨄𔀀🴂􏾯󠃾􏿐򀇿𐿐𰣺􋀀񿿺􎂀񏸀𓿰򀓾𑀯󯫾􎿀🳼􎿿򠓼𑿐𯿺􊀀𯻿𑿠🯻𖂯򿴅􌀀𠄅𒾿󠛺􍀐񐄁𐾏􀃾𕿿󯰀􋿟󯴁𓿯󏯿𑿟􀐇𕿀𰇽􉁀񐘀􈿏􀏽􎀐󰫿􌿏󠀇𒀀𐌀𖁰񟼂􏿰𐇿􅿿􀋽𘽝󁔓󛕲􏪆󥪃򯾡􄐔𣧻𓪳􊲊򏻨𨄟􈮴񨄟𵉂󬜏𠹀􉸱𤹨𩠯􈀟󠓽𒀿󀔃􎁰🴃𓾰🳻􎾯󰔁𓁰񰣿𒿿󯰅􎀰񐏿𕀠𠋿􉿿󠈃𑿿򠳾𐂠𰔁􎂠񏤁𒂀񰇾𐀐񀐋𕿏󿸂𑂏󰀄𓂏󯸄𑀀𿴂𔿐𐈂𗀯󯸉􌀐𰇸𓀏򐘆𕀠𿳿􋂰񰔆􋀐񯰁𓁟󰀁􍿰񟰁𒿠񀋾𔀠𠓶􌀯􀣾𓀯򏷾􍁏刚􏿐𯿻􊽠𰄁􍀯󀣾􌿿󰐁𐀿􀀀𔀏𾫵𗿿񲀋𡊮􏷨𒅟񏸄􋼁󠫼􇀏󯠋𗇰񿴰𭾞񠇴􀻯􎬅􇻀򟜋􏀐🴃􌾟󠛺𐃠񐘅𓀐𐃾𖿐𐤁𑂐񰀆𐁠򐈆􌁏􏼅􌁿󯼀􎀰󰛺􌀰𠃻𑀠󐈀􋽏􏯵􏁀񏸂􏀀𯻻􍿠🷽𑾐񀨀𑾿󠇷􎀐𠗾􆁀🸁𐀠🿽𔀰񏫽𒿐񀄀􏀿󯼀𑿏󠈀𐿿􀄃􊀏󰃽􏀏򰈀𐀠🬇􊀿򰀊􋿐򰨁􋁡񀃳𞀟򐐃𕾐񰃾𘃯򯛿􊂐򿻷𑀠򐏿􎿏󿴀􎿟󏰅􌀏򟯾􋀏󿐃􏀟񐃺𐁿󰇿􊿏󯜆􎾀𠀀𐽯󀇿􊿿󀀀𑀀𠀀򺍰󣃻󾪢𝑙󭽽󡬣𖑞󊏧𢁎񠬬𫔰񏶙󰰲􀁋􋆺򋨈󲉝󠌏񣧈񯼁𓀐𣲼􏀰𐏿􍀐𠤄𓀏列𑀰𐘂􎀿󰀄𑀐񏸃𑀏󠀁𑀏􏸀𗁾򯀆􁁞򟏼􏾎򿌁󻅠򎓷󸻀𿬊𕀀􎿷𛽯򟬌𒼰𿯳􋿰𐴀𐁿󟔊􃂏񐃱􊀯򡻿󻿮򀇽𫾯򠰄􊽟򰓺󽁯򯌇󱿠𮻹􋀟󏼁􁂰񟨋𑼟󀈁􎀾񯷸􁽯󟼄𗿯򰏿􋿰񏫺𑿟󮓽𐽰𰀇𐼏򐄀􃁏󿛼􎾯󯨈𓀰𰈃􂿠🼄􊀟󠐀𓿀𠌀􍿐𠄂𔁀𠇿􏀠𠄅􎀰񀌀􎁠񐇿𐀯􏸆􏀯򯤉􍀰񀄃𐀠񀈀𓁀񐏽𓁀񠘈𚀐𐐅𑀰𠀂𓀰𿸇𗀀🼁􌃠򐔏􎆞񎳬𚿯󀘂𕂑𮴃𒅍𿈀𨿟񰫼𖾰񯌄𑂁񀋯𔂀񡘄𕽐󐼃􋼯򠀁􊁿񰋺􍿀񏷾􁿯򿳷𗁀𰏩􈽯򐀀􁀠򏣻􅿯󀟽􆽯󏿲􈂠񿰉􊼟򿤉􌾿󠇽𛁀󟼂𐾿󀘁𒂐󰔇𓿐񐘃𑿯򀋼𕁀𐬆𓽯󟤎󷸎󂇞򢏢𜟷󦿼􁸒󗝣𼞽􌆂񑏸󧃐󀄍𹝼󽏹󬿍󢃴𒻱􀌘𸄡򐠌􎀐򟛭􆼠􏣾􀅰񀼂𐼰񐟹𒿀񯬂𛀏򿷽𠁿􏏾𙀯󿿷𗾿刏󳃰𰓻􀀿󀫾𪁰𿸇𕂎􏰉􌿀񠠀𠿑🴄𓾿󀟾𨁟󐠇􍾯󰣺𐀀񟬏􋀏􏨆𕂏򲯷󼼿󏨆󾼎󞏻𙾯񰗲󮻞򠃲􅼯󐜄􇿰񐠉􂆿󯬇𐿋򑏪𤂬򠔊􋹟񲀏󣉾𠓛𐼒𞼀􀸽񾃮􈻏󣀔𑻿󮯽󸃀󐐈𐾟󱅆򄊰򔰒󃾐𰜺򦻽􃉕񋀿񌯢򠁝􍏉󤨢򲋽𞪝򠿇󻃫􋩿􊓀򠟭󡠜񠃼􏀰򀰆􋁐򏯺𘾰򠇱􍀐𿻷𘁠񎫰􉁟􏻿􇿰𰇺𔿀𐇱􏿐񏜃𭷠򎿰𛻠񠔘𕁱񀋏󵇂􁣜󝆞򽿕𘇭񢠛𳁞𓗺􅅟񽔕􋁮򁧹𕄏񯌍􊂠𯄉𓿠򰤇􀁏󠣾𕿐򐬊􏻰𰘋𚁯􏘅𚿏􏷾𔀟􀀄􏿀𿯴􎀟󯿳𖀡𯏿􎀿􀘀𘁰񐋼􉽰🨀𑁠𠤂𕁿󿿺􈿰񀋽􊀰𠃳􍿯񰀌𒇭񝝙󟨸𯰛𝵭򍸓󱙠򽞳񈀝򰖁󯩮񰑸𒭓򓘲𒀘𮬒𮀟򡜆󴳐󞯝󊀞󍎁󝍒򀦾𫇋򰑣󲫚񁐄􎲐񂰄񢌠񰟀𨅫򁋨󥐽𒒻𻻾򸺋񤀐񁯵򪳿񠛨񂂏񲔥􃘍򯷝񠓱󾇹𹻭𼻢󳄬𰔸𦏲𑟚􀹳򁋙􌺒񹸃􌀰𠠄󶿟񡃽󻾰򱻰􋁮󀸃􏿏񯣩􃼏𞳭󻿰򎨋􁀐񀇺􂾯󟫽􀿮󿰃𐁀򰗽􊄿󑰌𖿑񰣷󱻐𑧺𝾿𠈆𚾠񞜂󽀮򠤃𙂀񂨒􍿠񯧿𑂐𯻽𞃠򀏻𠿱𮔆󻆡𒐝􋀏󐧹𫉠򱋱𦂁򀈌􌁿󠟧􄄿󿤁𠁼򯰪󧆮𞈵񊆟򡄑𾈟򏣣𖿡󞛽𸵍󾑔󖔑򜛭𓾒򝸁𖄠󯨝􈂱񽜌𦂂𡋽􊇳󐇥󦃃򏏘𬷏򀀡𨼍򀮯􈹟񲇽󡈔򠧹󥅡񑯐󿂁򀤀𒺎𯿻𗾿󟼁󰼒󐴕𦁏󡌓𦿯򰸅􆁏󀘉𪿠򐣲𔃐󏌅󹆟򰃴𪂯􏧀􍾀𯨫𑻞󰟒񎔟񏼓𵂚𰸏𖀢򐼙􁿟򁅚𖾲𲌤𧃭󯈔󉿐򮃌𚽯񬫢𝵰𐇾𙳬𳠲􌿿󳸔󮋮񭋥𵁟򭴋󽊂񏜄􋁀󲯫󢿿񌤢􍵝񰗸􇰳󐧳󵂁𽐛􉃌񍀇𺆐􀯧𞿌񔘏󻸁𡫟𣺿򁡂𩿾򎸏􎂯򰴭󴀯򝬜󙽡𠜐𧅏🴇𲿏󎀔𦆰򟨃󸆿񯟟𛼠󑸂𡅠󰻺𗵐𿏵𞂐󀏽𕳾𑸓􏁑񿘅𙀯􃟛𭼁򿨁𸾏󯄈􆽿󏠗𮂡򲟰𤆒􁧰𣽰򰴃􋂐񏯴󨃭󢌄𵆏򂇧񅊰򏟟􃷮񎬨􆁾񭬄𕎿洖񁅟󄧥󵋀񿛴𱿱񐔅𜀏𾓕🾰񞬈𣈰󴁹𴑼񫿩󜯴򾘯𣏢𢔯󆲿𡫣󫄲𭛶𗵰񑘍𙽟񀴈􊽿򐃲񊊞􏷤󼋚𿌺􄋡񯡈􍉁񃋋􅇯񂏗𳹢󏤞𥄽񂜇􊊠🠦𫿀🀒𰺀񀧼􀭏񮳰񇺰􏀀󮂑𿃣󹁯󐋻􁹐򑃧𕂞񐣥𗂠񿰗𢂍񿷷􄱀𭓧𢁐񰓐󼹱𐈃𙄀񿴮󹽀󿃽􌾿󟤜􍂡󠈖🾀󁻧𛄠򯼅𯄠񠠍􍿫񾫝􇊏𼫵𷃞񿓰𨃞􂧞𡻀򒔝𜅜񢳝𠈝󡬑𩷏𤎫񁂰򟁂𗆱󁀉񻀒񀁉񍫗򫳖𣢨𩊁򆓺󬨙󹙿񍘂񡹨𨅼񊱄􏕁򏠟򀯿𳱷􀖁𻳳񸅊򻟼󫣙𻠟𯍿􁀡񧪔𸏧󨆼񗦍󆬧󩌎򰡑򑏑󸠑󽻏򰹘𡂭򃄼񉿀𰧩𐃐󎧻󊻟񀭄󼄁𠨅󭂝󰋼𝸛򢳒􏺠󏤦󠼯񮷺􋹭󏀎𤻰􍰀𕂱𢌓󒺎񮨇󯁏󱟛󻿍𾰑󲾟򑋺𢅽򀨄𝾿􎼫𨼎𠛳𴈟􎴀𻊀󞸝􏔍񣘔󷸮񎜟󄾀򿻣󭫡󲰎󨻠򞏚𓾡𣃊󝺴򞇼􏾐򽐗𠵟𐨽𥽡𐠓𒽰񟰎􁽿󏓮􋼏򟼁􎀏󰐖󾿟󰈂𓾐񯳺􌿐󟷻𢻐򠿺𞂎򿤆𜿟񠬄󯃌򰰙􋁰񠸄𒀎򿋞􆽾󿏦𪷏𞐗󸃯򽻸𐼡񟣳󼀁𯫵􎁿񿏽􁉀󀗴𣻯󟸒􅅿򮣽󿃏󰫷𖾎󀟺𵿠򟐈􎁯򰏬𩂟񰸄􍽿򠠁𑃟򀃯𗿏򰳸𕾠😕􏽐𿯹􅿟󏸊𞃞󿌁􊼰󏄃𒀮􀌁𑿿󿼀𒁟𿼇𞽱򢄨󰺎򲠈𒶂򠧻􉺠􀰋󭁯񀳫𪍂󂰎𛺏򞛺𯀐𿰗􈿠򲈈􇀲𡳟𝃏󻋵󯽯󑐉𳆿񱳫􎴀󏘗𳿲📴𔊀񞺾󩸢򑠀􉃏𰓺􉄯󏳵󹭍􎃝𪽋󁗚񏆞񆘒𖃿𢎲􍈑󡏜𳽠򃲹𫾯򢰄􌁠񜯚𨽎󀅝𕽏􏟽𓽀𯷿􊁀񰀊𖁐򀃼𐼠񐫺􋂀񠣻􎾏򯰈𓾟󯳺􏿠𿋹𕿏󏻺􆁰򮛳󺅟𾷻𨄿􎸦𕁠񀏲􄂞󿷴􉺡🐋􈼠񿇵􏽯𠇽󤸿󰏺􎻎򱫩𣇿򯔇􌀏𠟻𙸟𯛮𤂡􍠮􌇾򡌈𘐯􁃻􁻯򱌪󴂠󿳵𓂮򱴢􋽠񟫵𝇏򀸋𢻮𠗻􏹀񀼕𒾐񾣽󺀡𯬆󾼰󱈔𜅯󏣸󼻞򯨀􍻽􍼗𭿒񯈍􊋮󿘢􌌟𽆰𴁑󯠖𽄰𼜁𮆟򠔧𤷀񟿺𘊿󿗳𙿡𠔨􃂁󽧱𴀱𰉜󟆰򱛺񅴍𖟡𚈮񟗟󺵐񦈥􂋔􁃈񠉐񀀄𲀆򌴍􁳮򃰚𥈑񇿙𥇱󣯠𒈏󞰃𜇢򂏿𳆐󴓼󲶔􀟵𒃮􁰳󫈳𞜣􊸰󰜣𲮠񠇵􎂐󠔎𙿟񟻾𑼠🟴􀂏􏣼𖂟󟠎􉇠𮨔𜽐򿬂󼿠󎼌𐻠򿛥𕄿󐏯𓃯񰴈󾽏󰣺󲻐𿨓󟾏𐌀􋿀󟘑􉁐񯼅𛀀񯓶𒇑刁􌁰𿻹󡽞􂰉𓻑񏋫􏁠򁫳󠾎󐜄𬾯򯓧􎿱򟛫󽀯񀿬𚻱󰰂􎀐񮇦𤂐󀟿𒽀񟸇𕾰𿳯􇁀󿬉􆼯𰣾𜄐𠯸􄄀򏸌𕅿󰛯􆁀𠨀𖀡𮷧𯄠򯳤𸼾񰗲𹾀󿇊󝆠򾵢􋂠󟰟􂇁򠯧𴻠򞇽𔿱򮬉𨼀򐠀𐂽󟬣𛻏󡛿󥂿򁬕􄰿󙇨𫶏򮣽𗼲𣼒𙾟򟏍󼻻𿤈𙃿򎜎𓀰򬯲𷇲󮤰󝱿󏘱􁹞󠟮󗪭񁘑󸻁򽣼󬣯򞣨􀻃𪯼𣾱􏟧𣴯򠫩񆇁񏨀􋿿򠀀𔿡𿼁􉀏󰛿􍾟󟸄𐿠𠜃􎽯񟷻􏁏󏴀􍾿󀗾􉁯􀇹󽿰򯬎􂅐􁏮𔻯󏨈􊃀󐄘􎃿򿀄𑄜􀘇𘃁񀰏󺶁𾻬􍁟󟀆􆽯񟈎􄀿񽻞𳿀🈄𔽡񎿀𶽟񱗶󤻱񀀚𣋿򮓷󷁑󿓫𓀞򾣽󟂏򟣮󚱁򠤍𜻁򍯳񗿠񯿺𴽐󿼐􏷯􏫲􀂍􏘄󨆏򠿷􎸒񀣲𵁰򏜑𔿾𿨁󵅠󟋮􊅿󳳸𚈿򿌚󡼏񂼔󨍟󍯯𓁮󾛪􆋐󎌃𬽰񢈜𘺀񐐉𙷎򲌊𞁏񒔫􊿔󿈲󰻱𳠖󿊐󰯹𞀯򝿗󾆑񡸯𠅡񋸀􀸀󀣢􃾏󰳝𡽯󿜉􈾠🬏𓺡񀘕𓼡𱟯󶅿🣻􇀏🈐􎿟󞈃🂿󀈦􄂀񏜉􍹱򎯳􄼯򿔀􋁎󑔑󧿀𠨦󬻮򰀁󢃮򟤗𖁐𠣰🁟󞌘𡽿򎈈𦆠🨍􎀀򝏲􅁐󏇐𣰎񰠆𝂝󒇳󰸐񏯼􆀮򑣾􎁾󏔝𚀽񏠒󾿰󟧫𛽟򯋽󹿱򟓩𥁑񠌅𬂠񾼥󣇟񮰡􆺰𞷳𙀀򒯷􃈐񿘟󴿮򐠃􎷐񠔄􍵑񏈁𧼜𞸱񅅡񏄮􃵏𥣻󠿑𾇪𘻂𱴂􃼜򑓪󭿢𽜍𳍁𠈮𝁀𿋃󲆐𳼌󬴒򠗺𱆬񠬷𖽡󞴎𛂟󡟝🄾󂌢􆍏􄧧󳹱􁯫𕀍󍜜𗾒󁳥𥽟􍮪🂎󐫹𩽟󯋶򑿃𰘠󮊡񾏘𡖲🋹𼋞򀻔𝈔𠔌𡊐񿰔𰄞򴃢󲭳􄔫񣊀񡔨󋵿񰠢󢌀񄅆𧸒󒔋􀪾󐔊󼁁𑔋񔼒򲸙󵁰񢟿𨂂򑧦𿃒񓃽𐭮󟷢򽿋𱫩󸿀򀠮􁓭򱈿𗴽󀸺񛅁񱼂􄇓򟟡󢐎𼃵𘁻󏧥󲾪󃔂󺼁𔘼񚷠񱌆󢻞󐁠𿺠𠠣􍈝𞓻󴌏󮰿𝿑񯏬𝍯񬄊􍁝􀘕𭾺񂫶🾲񯟱𖇡򾟨􊈏񞯼󬄍󡬥񕹐𐳨􍹍󀧳􁁾򠰉􍵯󽍩𗼱񯨦𢼐򄕀󹅠񞄑󶴟򐘰󦳠󑇚𽰞򮄌󲂯򐰎󳹿􎏈𣖲𲫗𕳂򃨉񟷃񀇘𴂂񶀦𺆀󠬋🺑󆢴𫍎󒧸񂍂򱘰񅽟񱗨􈽯󱚬𦺮򏏵􋸾􀧰􏾮񱔻󄅏򬼦𛃐񿘇󛽮󿷸󬀡򐪺𣸠򾸆􄯍󠇽𒃀󲀊񗾏𮰹𚂬󀋠𲯮񟛎󷅡􍳭􎆁𿠍󧄑󓃭𗿲􀬞𕼿𭵄𓽑𑼮􂾏𡧾󿆈󎫧𔾉򾔋񔈮𯳒𪁎񀛚𱷞󝇰􏺋󾧧󧷎𐔆󿹽񐋾𕻞󏧵𒀮􏶼𦻑񀐃𑀯񡇾𒺱𡼇􋽡📿𤇠򬷵󬁏󂈂𠆐𯗵𒾟􀟪𐽯󟼏􎃝򝟚𙻯񿰁𔶯󿃰𒺰񿈊𒂁񒄎󬼐񏜂􊿀𱀈󼂏󾔗𙿁𰷺󻿂䦕𞀱𰌜𧋁򎼏󓈟򏈅𝽐񎛵𙿮󲌇􆇿񾀰󫂞🌆𑀀񰓾𛸾󀷳􆀯򐐖𖀠򐗰􉄁񲇻𡀏󿜃􏿀񟫶􊆀񏠆𓁰𑃯𐄠񀌣󧿟󟤋􈃜򠠞󯇱󁗍󪽒𮳪𑺂󸇊󚷎򼐣󻌒𯼊򶆊񟬒󾵑𞈚𜄂󶓱􆉍򡸒𳄏񰷑􍂠󠘉𬍑󒫄󰄟𲘘𑄂󯃪󧍟񊫻󳾞򽄱𒄱󍻦𧲀󐳰󽺃򌝃𵀲􀘴𞑽񾏳򯬬󋯤񀉖񓛦𠒽􁮅𝼣󞼭򻄂񯠖𨱓򏬿񒷣𒪧𤾞􀿆𕆞󏨛𛃑񲘊𪎡𾤁􉷰񐜎𛅎򟄊􎸎󠬐𝼟񟟽􇼰🗳􋄏򟃻𑂀𡔄􆼿􀇹𔾰򯰀󻹯󡏳􃽀񏃩𐲯􀗽𤽯𲐂󺹰🯰􍾞􀏥𚀠򯯟𵇁񀧫𜾿򠔚􆾿򰄋𦹐򰜌𝻰񱐂𑹟򐨀􏄮󠷽􅿮󿘇􊅐󼠅𑀀𯛷􂼐񯜉𑽿򀈚𙀏񿐁􇿀🰍𔁏񯧺􆽰󟛽𑿀񰟿𑀠𐃶􃂠񀜈􍄟򞷼𞺯󀈂􃼿񯄁𓿿󀌇𙾠󀰊𐽰𯘈􍾿󏤅𜿀𐌔􎿐󟷷􊾮򰤍𙺟򀀌𒀐񾜏𢽰𮠉𝿿󑐌󷼾򝰆􀂑󿤅𙽠񰨄𗼾񿰄􉿯🴈𑀯񐛷󻂏񀤍𕂐󿷻𑿏񠣵𘁿󀌇𘀐󏤂􋂟󏛺𓃐🷾𒿀񯃽𦾰񐄄􄿏򿴈𒀐񀔀􌀐𰔅􍽠𠌅𔀠񿸂𔿿󰋺𓾯󐈄𐀏󏼁􏀰򰗵𘂏򿻺𔿿󮴎𣁀񰤀𬁯󰋿𐾯􏤎𒃯򯈀𑿀􏏾𖀟󿛽𗽐񀈁􊺏󠈊𒼡🌋𑁏󯨈𐼮􏷼𓁰🴏𑁐򑔁𚿟󐗹𚂠񀘆𘿰񟼂􏁟򡬆𣊁񡗍􃐠򑋼񚍏󱏰􁭠򾗲􏸢򎇱󸄿񓓠󨽞񯌶󫽀񏘆󿂀󿤢􄾫򎘋𔾯􎛻􇀟𠤋􎅐񰈆􌺎󰛴𔾯򟫩𐼯􏐅󽁽󏏾􍿐򐛫󻂐񿟶𢿐𑃺􅂞򐛶𓿏󟻻􄾯񏸔𒀿񰐑𘂀񠟷𐁰𯘋􈂰򠛽􌁿󀫾𐁁񟧧𒅾򵘟􏾑𯏳󳿍򯳯󹎓򑨌􅼐󱧄󘴰򁋬񅆠𭥐󰅿򿘃􎼂򾻵񊑠󿐂􄵛򿘅󢭑򄐌𘆰󏸜󦷰򞨂􀍟𰔤􈴑󯰄𛻅𾘃𪽞󏓶𕻌󝧥𖃏󁘀𼐟򱬆􏉁񑨅𘇐󰀛𯹠􁃿󫱀􎓮𠁰𯿵󸼐񍨉𑽝򯼄󨹟򱃺𑁠󀟝󾽰񰏵𗀟𿄀􈁎􏗩𙃐񐬵􍻟򏃝𐌁񟓴𜀡🣳𖽿􀘙􁺰򿋸񖽣𮰋􉼏𿟙󧥉􍴿􌰰񀈝􅷠򀯿񀀠󑃝𩀀􂟦𡿟󒠇💡򎇶𔺯򡓰􋀰򝗫𘄠򾔚𶁟񀛯􍁿򯘀𫄾򏯺𠸠󿘋𝼿򐤄󿼐򀘃󬾯񰈆􈿯󢣪𧿯򰗺􂂏򎫺𶀿򰘁𕽡򏧽𞀯󐇾𮀑𰀃𢃏󰐁𐽠򑨊𖂎񿣽􇀀󯻼𕀟󀄇𣄟􂈎𜿡񿔊𰃠𠤗𢻾񿷽𒁯񰯵𐂐򀏹󷽯񐇿󶽡󀓵𛺐񯯪􀾰󎧸􈄮󏨂􌂠𱟥𙿏􀈓𤾯򭴙􈂟󏜅𒀟𑔂𐀏󏤀𑿮󯨂𓿯󯼃𡾿󯿳𕂏􀇾𑽟󿛵􄿏򟼀􃾯򿷻𐀏񿻽􍼯󠀅􍿰🴍𖁐𯼃𐿐񠗷𒿿󐈆𕀰𠏿𐀿򠇽𒀰𯰇𐿐𠈂􉾠𐀁𒁯󯴁𐀠򟨂􎿐𠃾𒁟񰔂􍀰񀤁􏿟򿯿􊾏򟰃𒾿󯻽􏿀🳺𐿯󐃻􍀀🸁𖀠񠄁𓿯󿸂􌁠񏰄𖂏刟􏿰񏯺􍀀񐇶𔿿󯷽𑽿󰀀𐿏򞯃򑃐𫪧󥹻񸇁𰼱񮔋񐺓򴜍󾅛􌓮󍋾􏉰􄨐󓳗󆼭񝖭󖄍񲇾𗽱򏼈􉁾󟟵􎅱󰔻🈂𰇴󵅾򰋷􁽽󰫟𒁑񾤙󟹰񯗮𑂞񎐎𜾾򁧱󇾁󃏟󓀂𼜗󃍌򏦬󕅘𤞘𰮲񑔮񌪍򭜂󳐸𨆯𢅤򾄪𒸮򞡺񦏠񠏰𧾏򃀊􌺒򑇼🿯𭴅󱻯򀀑󼿏򱏩𣴠󰋺𛎮􍿲􊿏򰨌𖃐񽸆𖀏󿴀𗿰𿴅𒿏󰈃􃁀񏬆𓂀񟿽􋀠🷻􋀀𠋻𕿀𐃿𒾟󐃿𑀯󟻽􏀟󠓹􌿐🻻􍀐񰀄𒿐𰐁􎿰🬁􋾿󟫾𑀯󏻽􎀏󰃹􎿯􏻼𕃏󯓺􎂟񏨄𢾎󟘀𭾰𿯱🁐񿣽𐻿󟷸􈻟򐗽􂂟񯧸􊿾򏔂𐽏򐌂􏿟󿰅􉿿󐘁􎿟􀛼𓿿󠈄𗿿󰃹􎿿򏷹􌁀񏣻􏿟󰄁􃀐𐃼𐀍􏳶􈾐񏸂􆂏𑠃􄾯󐳼󴼠𑜈𧁞򁌆􌿐𮴑󻻮򠷼𜁀𲔐𑿐𿫷𯺞􎬕󸽰🗲𞿀񂀀􀀏򑬚󢹠𯛬󫈲񡄐󱀼񲝈𚼐󠘐􌷮􁐅𥃃𰤀􏾑񐏿𖀯񟸋􎿠񀃾𔿯򐤁􋂯𿄈𠀠𠈅𙀿󰏻𔂀򀔇􍿠򟋩𑒨𡰶𗟻򗆉򏰋󫢁򓠓񜟝𽌄󪜃񏬠𼳸𣟰򡒇󷚶񤅑򦟺󆙿󥊒򹋭􇆀󁛎󬿱񟿻𤼰􏤆􋅿🋹􋻰𰷵󼾏󏳯𓼿񰋵𑾰󟸄󸀰򏰆𜉰񾯼􇽠󀷳󽆯񾌌􉂱񏯳􏿠𐔈𝀏𭔀􁃐򑇩􄺏󟘉𝁐𰔈􎾐񡫴𙿟􏗻𔆏񀗾𔿠񀬇𥼟𠄉𔁠񏳱􎀠𿼁𘿀񏻹𘿠🬅𓁀󏻻𒽟󏻽􏁏󠃴𒽰򯳿􎾰🠅𓀏󯳾𑁠񠋽􎿀񀄂􍿰򐄁𐁯󏻹􎀀𠀃𐀐񰠃𑄠🸅􀁟򰳸􊼁򰜚𩀠🰈􍅡񐴅𧅀񱤂𥁀񀏻􀾀󰏻􋁠񾧹𙿿򰠐𝀏􎀆𕁰􏫲𥂠񀧾𘁀򯬊𖅀񁏾𕀀􏤁𒀯󿛺𕽐🼃𔾟󰗹􆂎򿳼􎾰󰌀𐁟򠃾􇿟󯄄􅿰񟴂𡂯񟰐𑁀򟧽􎿏􎬆𗿀刁𤂟󠬉􎀟󟘚􇾝󯔉𐹯򠋭𣻰𯻯􊷱񏬏󽂑񟷯􉂏𯼄𚿐򀈆􊹰񀤀􎁾󀛴𥽢󯻭􎅏䳎􅁀򀴄𔁠𰬑𕂰󟯥􉄡񠀃𘁀񀘔𞿿󠄈􃅏󯠂􄃯󀤃𥁏񰛬􏾟󏤈𜾀򏨄𖀱򟬐􍀏򐛻𪁀𰀁􏿀򀻸𓿠򯷽􇥞򬔡񙃝🿫󭂯𠘖𮧐󠨂󷟾򮌂􎶓򠣸󩶰򁨜𔏭𑨣􆷟󡆮𔀟󯴆𓀐𮳹𐽐򐗿𞀰󁈀􆼿򏫪􌀀񟜂􂀯󀋻𗽎􀏸􌁿󯟹𓀀🠎􌾠񰐆𔿏򰐂􎀿􀌀􄁠𐜄𔀟󰣿𒾐򐟿𒀏򰏾𓀠񐋽𕿀刋􍂠񏣿􃀯󠗴􈼿𐓻𔂠򀸕􄾯񏛷􌿟󠓵􋿠񯻾􅃿񾼁􏼐򰏹􉀐𿓹𘀿򐘄𘿮򿫽􋁿󯤋𔁠񐟻􆽿򾨃𑁏󰓱𒾰𐈅󿀠😀𑾯𐄃􉃏򯧼􆄀񠧵󹾰񟴅𐂟𠓼􁂏񏴆􌽀𰓾󻁯򐐇𓿟񯛽􌽰𯰆􁃠񯰅􂿐񀓿𓁐񟼀𛂏󐠂𓁎􀰇􊀿󠟼𙿐򰔊𓿟󟤁𜂿􀯾𙿰𰠋􍀟󱀍𖁏󐀂􍀰񰓺𓁿􏤀𑃠𰄃𓁀󠗸𓀿򠯼􌿠񐄋𕁠񠃹𑿰𠀁𑁠🸃𘀐𠧼􍁀񯯾􏀯󰋸𕿏򠃽􋀰񯫻𙿐򿴅𐀏񿷿𐿰񰄁𑀐𰄀𖾀𯿽𓾐񀄄􉀰񰈄𒿐񐐀𐀐𠜃􍀯󐀂􉿰񏴀􌁏󰀂􋀯􏬃𐀟􏣿􏀰𞴁􆁯𰐀􅿠񏻼𑾰🷾􍿰𠐀𔾿򿼀􊿰🋻𓀀񰐀刟􀃿𗿿𰘇􉀿򿼃𔽰񐐃𙀠𐀈􆾠򰀄𔀟󯐄􉿯󠋷𓼐񏸁􏿠񏓷𔀠񏨄𓀯划􌁀񠠆𘁟􏻾𐿐󯻹𐃐򿤁𑁟󠛳􍁟񐈐𚾀𠣼􏁏򠇸𒀟񿿺􀁟񏻶𐀏􏻶􍀠𠴙􆼟򁏼𕾟򰜈􇿐󠇶𒁐񿬀􎽰񀈆􎿯󟓱🁀񡜄􍿯𰃾􇂀𿼂𒃰󰐈𚾏򯌄𐿀򰫸􌁯󯨅􅻰񰏷𖾐񯜄𒀠򐇲𞆐񑏲󽾐񠌇𖾯𯷨󴅰򰈅𓻠򠟻𚄯񐟿𜀟󞣭𒾀刃𛀀𠔌𑀐");
static const Tensor<48,24> layer1(U"󝬚𳴻󮂓󻿶𾏧񿄬󌦒󁆾򿦀𳺨򹸻󬋭򊏬𺉋񎬻󽌽񸼧򣸊𑔳󵯼򞏑򸳑񍅢񏜽񟮱󫺛𴗳󶫭𗏋󪑀񎯂򳮾𩖒򓹋򧃻󨋙񝯜𜴼񎐖򗜻􇝲񳬀󺠳󆦢񑎹󣸵񋋶󕄻򺵂񃬛󫕃󃓷𗎲򓧎񋇛𳠻𓕒􃬃󱩓󋥔𻎲򺚆񋹏񢀻񟓦󓬾󡅓󃲤񨎶񁘑񋸁󘠻򝎃𣬆𓌃󊙰𫎰򮿪󚍴𭠻񶀿󄠮󵁯󢭃񈵢񾣕󩁅񒌄󺇬𣟊𗝁󜻡𓨏󣈆󴺣𣻴񫶢򯼈񡿭񗛩𠀂󿕛󸏣񰷚󷐦𡄖󷄸𠰯󴁇󭔖񛋃󱯧𹌂򍔤𽎟񤗓񙱍􌗞󍁜󝚡󹶑򞻻񻠓󠠞𿿯򇿲󆰂􁬹񕼄򣟻𔻼𑼰񁰔🟚񕿲𢘀󍀿򯹖󧏒𾼲𝎓򴰈򽅮򁌔𦇲򡼯𮷠𤛐𨇓񵰊󪋠񡋶󺾔𞠥􆐠򹴔𐷡򯈦𱃟񂸆񁀰󞨦񅕦󤗨󋼳󐂢󯇞􎆲􀞴񯘸𽏼򕏠򑹲񶐋󧻍򊡈𥂧񄃥󤀜𓬃𷮂񰠡񋍇𳋖󞳼𠬲𕉲𽯷𠳣񾫝󇋀򐸩󦚁򰤅󺮝򫋼𽄡񁫲󃁄𠋟󴴴󿘷𽁋𑷔𶓎𠨸󱄐񲓖􆫩󙞸􌻷𑛮󨴱󪫾𴓒𡘴󳮱􏔘􌈪󡷮󞕲񱫗󢈬􊭂񌇭􆔠𤺛􏷺􊸐𬏖󲲶𐂓󳾱񏬌𼌂񎤒󲵮𢯉򺉏𯆺򏽢񎷝󑿚󽫔𾻭󍅑񛉏򂢽𙛳󯚲𾃱򟘹􉅂񡈺񫆂񁘆𦼱񱈪񡖍򎗞𓰰󒼘󐂭𠣹𛊢𮨑񍒀𞐍񛏡񝧱󩲷􆖁􈰯􏐏𫐿􃐆񇄠𢁈񅿿񲷫󎽁𮉿􄇀󃔱𣿢񀔡𧆦񰼾񞰗􄯧񁏋𓦁􉥀𳅿𽟴򯫻󭟶󇿫𮎑󿧬󹃆󏈵񍀜󠋳𔆟򬬰񡌤𓗙􍌍񔧌𹍾󭌫𳑀򐙕𸐯򾙖𩂻󓇣𦾳𚤶󺆥򅫗񊿙񮄊񒱡󡱃𪯍󮳑𨏬𐡟󱿁󝑝𠷠󇍫𚎲񱔣􇔠򙠂𧾽󁤅񡋽񜤨󺯾񝖔𙆔𢃤󿔑𡘞񀭄𭕆񖃃􃧖񵽀񭰝񒈤񱱎񠺞򷔎񅾝򒑟𤠛󋀒󝺟𲀙򳆪򡄓󽓏򯧁􆅑𲴟𣱽򠽓񌼂򁍆򨁀񒻸򑻻񣉕𥌧􏓬𺆞󢴏𯂓񵜵󮯿𢜫񚽻𞗔򑬀򒧧🮗񓧛𴀔󮓨𘄹񻏻񀏟񀍀𲹀󿧬󭃝򞘙󯺁𲖵𵾐񲔏󹔞򞥉𥾏󁙁񉊑򰘬񀴔񿔵򾉤𡠴񶸁󵇿񝍯𤔙𛌲񱋿񚯥񮣫򵐜򁴳􀏷򐛶𩯼񌿔󽂞󲓫񖴲󏰔񣱝򷓠𬿑󳩤󕌒򀿣󶕔񧝕􂅍񢴬𲐒𰈧󯾑󒔛𿌲􉰋򃊐🋞󺸴񌎴񬥲󜾈􅵚󨆙󸼸򏏆򙫖񍐐􉏱򜖹񼥛𜼠񁈺󗡕񂰏򱻹𐴦񰿼򹍁򂸶𪌥񐘛𕼐󅌼򟄔򔜢𞯢񱜨񫶢󣛉󐸁󦠷󡇠񤳘󷖔𠼰󥈴򣵢𔇇򡺺􄟾򛮵񎟴󿡿𸅨􏕫󯶝񿢋񯯓􃌰𚀑𺰓󧾋񿣇󦖡򱄡𐏠󏳊񼵱𿬔🎏򱔾󰋑򆌲𷁢𳑀𪍟􂩎󭈾񀴆𳴴񒃰󻸕𲜙񌌠󭀇򫠖򊼆󴃞򼓨󫆊󍺁󽶩𑸀");
static const Tensor<24,8> layer2(U"𦓁𳹸񄵫󮽭򎯖򌚕󍷥򍎽􆻣񳴹񟁫󵂚񷯟𓋰񊇑𘰻򗸹񣭘󓩓󀚼򯎼󼕵񋦝󻄻󪄢𓬅󽷦򁌷򧇄񞴘򽌨𢨖󹉁񁈥򑵫񩵿𯀞𣼍򑲃󳫆󒔼򹧴􁁠񎟌󂀲򑄓𹁔񡨝􉰈𤘢󻌴󤗄󊁬󎇖򅁏󮐮񡎇􁋌􈷻𳲵𡽏񽟇󜽹򠴾􂉴򄒁􃺐𑳴𹾎󢒷🶐򭷘񇌊򠏗񲅯񎨾𻅠񮛙𠾯𺰀󏇏󌚿􃹭𠔁􊩚񑣮𚟱񯧷𤙒𨯿𝪼򻷽𕷑򮯺􊁋򻟝𬃄򈇣󜴢񒗻󇁳󎟯񊀀");

static float value(const Frame&s,const Act&v,int j){
    alignas(32)float x[216],a[48],b[24],out[8];
    reach567::inputs(s,v,j,x);layer0.run<false>(x,a);activation235(a,48);
    layer1.run<false>(a,b);activation235(b,24);layer2.run<false>(b,out);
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
    if(level==1)return missed==0;
    if(level==2)return missed==0&&worst>=22.;
    return missed==0&&worst>=45.&&r.ball.full>=10.&&r.slack>=6.;
}

static int rank(const Frame&s,Pool&p,int chosen){
    int left=1200-s.t;
    if(s.scoreDiff>0||s.scoreDiff< -1||p.n<2)return chosen;
    int k=reach567::kind(p.a[chosen]);if(k==3||k==2)return chosen;
    float minBack=std::min(s.p[2].p.x,s.p[3].p.x);
    float wide=std::max(std::abs(s.p[2].p.y-4000.),std::abs(s.p[3].p.y-4000.));
    float margin=0.0250000f,prior=0.2500000f;int gate=7;
    if(left<20||left>175)return chosen;
    int u=p.a[chosen].plan.r.kicker;
    auto ball=s.b.pos();auto mate=s.p[1-u].p;
    float gap=std::min(norm(s.p[2].p-ball),norm(s.p[3].p-ball));
    float marking=std::min(norm(s.p[2].p-mate),norm(s.p[3].p-mate));
    bool boxed=std::max(s.p[0].p.x,s.p[1].p.x)<3550.;
    bool facing=(gap<2460.&&marking<1510.);
    if(minBack>8310.&&left<=64)return chosen;
    if(gate==1&&!boxed&&!facing)return chosen;
    if(gate==2&&!boxed)return chosen;
    if(gate==3&&!boxed&&!(gap<2410.&&mate.x<ball.x-1500.))return chosen;
    if(gate==4&&left<=48)return chosen;
    if(gate==5&&!(boxed||(gap<2280.&&marking<1400.&&mate.x<ball.x-650.)))return chosen;
    
    bool pinned=norm(mate-ball)>2350.&&marking<1500.&&gap<2450.;
    bool nearGoal=std::max(s.p[0].p.x,s.p[1].p.x)<2900.;
    if(gate>=6&&gate<=8&&!nearGoal&&!pinned)return chosen;
    if(gate>=9&&gate<=11&&!boxed&&!facing)return chosen;
    if(gate>=12&&gate<=14&&!pinned)return chosen;
    if(gate>=15&&(!pinned&&!nearGoal))return chosen;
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
        if(gate>=15&&gate<=17&&!nearGoal&&v.plan.r.ball.q.x<s.p[u].p.x+410.)continue;
        if(gate>=6&&!retain(s,v,1+(gate-6)%3))continue;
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
            auto a=arc::calculate82(s,r,v.action,tr,mode,budget,&leaf,true);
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
    explicit Phase629(const float*x,bool fixed){
        static constexpr float coeff[3][16]={{1.24000000f,0.22000000f,0.13000000f,0.10600000f,-0.15000000f,-0.09500000f,-0.12500000f,0.06000000f,0.17500000f,0.12000000f,0.11000000f,0.04300000f,0.08300000f,0.06600000f,-0.08600000f,0.00800000f},{1.24000000f,0.43000000f,0.15000000f,0.12900000f,-0.11500000f,-0.17000000f,-0.10500000f,0.03800000f,0.08700000f,0.07800000f,0.06300000f,0.15100000f,0.10200000f,0.04600000f,-0.05000000f,0.03100000f},{1.24000000f,0.68000000f,0.08500000f,0.05500000f,-0.04400000f,-0.26000000f,-0.02900000f,0.01200000f,0.01800000f,0.01400000f,0.00900000f,0.18800000f,0.04200000f,0.00900000f,-0.00800000f,0.08700000f}};
        auto smooth=[](float v){v=std::clamp(v,0.f,1.f);return v*v*(3.f-2.f*v);};
        float remain=x[80]*60.f;
        float low=std::hypot(std::max(0.f,6000.f-3000.f*x[82]),std::max(0.f,std::abs(x[83])*2800.f-995.f))/720.f;
        auto d=[&](int i){return std::hypot(x[i]*3500.f,x[i+1]*2500.f);};
        float press=smooth((2550.f-std::min(d(111),d(118)))/1710.f);
        bool behind=x[81]<-.5f;
        float spare=remain-low-5.f-7.f*press-4.f*behind;
        float urge=1.f-smooth((spare-10.f)/64.f);
        finish=1.f-smooth((spare+2.f)/23.f);attack=urge*(1.f-finish);control=(1.f-urge)*(1.f-finish);
        if(fixed)control=attack=finish=1.f/3.f;
        for(int i=0;i<16;++i)w[i]=control*coeff[0][i]+attack*coeff[1][i]+finish*coeff[2][i];
        if(behind)w[5]-=.04f+.07f*finish;
    }
    float value(const float*z)const{
        float v=0;for(int j=0;j<16;j++)v+=w[j]*prob(z[j]);
        return v;
    }
};

namespace cost660{
static const Tensor<320,64> layer0(U"󖠏񔂁򃌄𜴥񭐁𜸢񐂸򀟁󵆧񄂼󋄼𪱦𷐈󚼿󐒎󩔿򞍞򻾜񏀌𧱖񟏼𪯽󐫦񎆿񴽀񔄂򗵤𙹯󥐌𤕾񐎭󾓀𼬨𜂞񿙓􁉳𯰎򙌙񏈊󘩀􎛱񌅲򇆜𪗻󜰋􏃀񐎍𵎿򂽻򜃶𫚼𫲍𖰌󬫑񐞉񹘿񕚿􌁶򔩌𗹡򮯲𜸝񏮎󬌾򠮒𳻞󳢄𜭗򧰃󣪄󐬗𛅀􅐲򼂛󶸜𔛗򤰌󸒛󏆧򝸿󩍑񬂆򥴳􌪼򙰏󑧲񐫯򝧀񍄄󤂚񿊔𪪱󃰅򘦊񎽍򨃀󽝵򄃳񈰄𜸂󺯰󳽜󐩥񸐼򎃳𳱢𳘳󐩻򭏎𣕟񌈢򤀼󋗥󣳤󛊃󑎑񖏍󿅟񌝉񄔼񉣇񓰟󟂣󓨅񎏉񐶅񌿲񖐼򐱁򓰞񌅣󚺶򖏁𝶆񌒱񲠼򤴣󳰾򃇳󟁄𷏈𤮕񌏦𫴼󈦧񳰗󫎳󗞡𼏏񷈂񌉯𶀼𤯔𓰫񊋣󐏂𿏏𽺂񌶼򗬼􂫋񓰥𦛃󜤤񠏍󡄍񌡖񡴼𯍄񃳕񴋃󙬻򎏊󵭋񌴇񧜼򎳩򃲂𛛓󘂶𙏉򧠭񌈵𲴼𧆚𓱉򌡣󛝑򤏊񙘵񌬞񵤼󋞖򣳪򒍣󚕟򄏇񊹗񌭯񴴼􍩗񣲗𘛳󕩭򘏎󝴃󞿈𢗭񲮎񠉿􁴪𒱿𞔮󒰂𑔲󍳵󰝜򖚹򚁳񍸠𗎍񺨨𡿭򃛓򬲋򱰫𓄳𓎣󽹍𭄮󮁐󀯹􇀀󿘄􎿯󰌁𑻐򐘄􏽏񿣻𐁰񯰗𚾀󯟿𔃠񟷭𞺰𰸌􎾿􀳶𪈀񿷿􎾠񿳸𒂠񠈍􊁿򟳿􏼎񐧯𖽮򱓷􋽯񎼀𕽟􁨀󾼏𰗶𞀀񡛧𕀀𠜃􌾐򐸏􈻐񏸏𙽯𯓢󹿞񱓨􀾎󐰅񍄯󠜼􊼮񂣺𗵡񠥀𴈽󝄆󭺎𽿷񇲠𮘖󢆢𰰓𤇍𰄡􌇞񎓰򷈶󂈕𑹀􁒿󼋟򯼜􆺑𲣲􄾲񁟛𞀂🸄𬹐𒀈󰼾򾀕󲵮񰔭󴺏򰻮𶄮񁬇𮱢󀤐󮂟򯟧𔸱񴓨􅁯󏏺񅹮񏴚𤆒񎴇󥙝򮣮󨁞񒁭𛿁󌔰󼽢𐈧􅄿􀰟󼖣󴸟􅺢񯏿𱇞򿴒󅈽򿻩🹟𯄒󳳴􁯠󷿀񀇞𳈀󟸗󨻂򑔂𡅝󾬋𕺑🤠󺿍𼤑􋂐𯟶󯻜􍣳𯽠򯋯𝹲󍛰􋇮񀄭𜼿󿸟񞈠򏛯􎄱񡛰𠃠򑀅𝄁񿧹𕾿񏐏𜈐񿸂󸉍󑨀􉀐񀄓􊿰񑫱𒿐򀌁𡄏򿫺􆾿򟫦􃄰𐤉𙀏񱋿𐅑󏐉𠃏򾸄􁁠򠓿􋇑𐛶􌅀𐇰􋿞𯃾𐻀񐨎󺂀񐛻􏁎󑣰􌄐򟋷󺁐񀴙􏽟󱇳𘂏󿰂𒿠󰸔𐁠򟗽􂇟󀻱𢀑𐘉𐽰𠋻𡺞󀘄󾾯𐯸􏁀񀬎𓽯󱣿𐃿򀇷𓀑𠴄󾿠񿇿𠾾󡐁􋆏𠋽𗻔񐭕􌋝򠣏𙅓􎘞󇁯󱦲󺲽󝉂󹭟􋬹񞀯򀯿𑽀𢨏󹆓񀼊󌠘𯻳𡀱򠬈􌆬񃈧􀁀𠠋􂻁𑃭𠃟񟿽𖿀򏜓󻁮󮧽􋁠񾯸󩾞󰀇𙿰󏇶𞂁򞟴𑂞򐔇𧿏󏨃𪁀򀘊𑀿򿣾𳹯󏔟𞁯󰃿𝂜򎇴𛶚󿜕𠊀󞯥𕃢󟛦𣹟򰈈􎀰󀯝󷽮󿻱􎸰󢟵􀀒񿬏𓼂򿧤𝀠􏬁𙉑򽳰􅄾񢤭󴷑򀪳𭻲򞠷􇻯󿔇𛼒𬜇򾄐񃐞􎿏󲘧񀱭󿴰󫌀򑨞𖵀񱟺𖆰񽏯󸹱񯘤𾅎𭔧􉻝򄗀󟅎񀈔󝋾🣖𜊟󡐁󫁫񯃖򤷁򰨃󳁹񰬑󋻿􂏊𵕄򯐉􄄁񀗲𨿝󐯩𘿑󯣭𑈎𿣳𧻀򰌂􊼿泍􇅑򏣺􃸰񰫺󼾏򰜀􂁡󀔊𚳮𞏬🀏󟤈񃼟𠠄𢆰񭹀􆿝򏈎􂾮򠘉􏂯򁳸𗀠񏗩𝽰𐗹𙻑󭸉𒹏񯰃󷺰򰔆𓽿򟼔󮅀򰯩􉁿􏀖󦹿񠌂𝂟𿨌𜻏󀇺𐄰𯷷􋂑𿻴􍁞􀇺􏇀񠇸󹅟񡟺󼁯򁄓􍾰󟿭𔽏󀜅𑼯񀰀􏾰򏈆􍿯󠗴􎿏󯫺􄽠򠌃🃀񏤊𘿿򏿺𗆯񰿶􏼟򐗹𜃐򏷿􃂿򞔋𠃐񞨅􊂐􏈋󲁏𠗾𖀰𿣴𒽐񠜅􎻠𰤂𗿯􀼋󩾱񯓞𓃱񏇽񁁿򏫖𦺠󏰂󯴮𰔓󺾠𮳱𱄐󁔉𧼠񀃨𛀎󏠑󾈮󞠄󹿀񰘗􊁠򯘍􂽁𯟕󽎡򮃙񭮋񣼹𜹿򯤾󧉱񿨟񓊿󟔊𺜝񷸫𤯢񍛰𙩿򌸞񮶏񳣕􄱌򑬮􀹰𿷥𳆽󟣎𖿱񐻿󽁿򰗶􏽟󡄄􆀁򀨉􃻐󟌏𗼿򏴐𢀠򏌇􈀯󀇵􈀾󰀆􋽟󿳿𥾯򏘊􍼏򯧿􋼠񐿶𚃏󰋫􏂡󏸗􇂟򀔟𐽏򿻲􉸝񾟟𓂿𠇧𡶰񠼊𐄟󾰌𬇟񮳝𓹑🬍𙿮󰯳􉀰󯿼𗀏򀗻􌾯򑗪􏿒𐐇􎊐񰛶􂺀򐌦󸅾󯸓􎃀񀴃𨂎󰌕𤂯񟷵󸃐񱄇𓆒񾬊𚄏򀨏𙃏𐧽􆽡􏗭􆾀񟤂𐀐󿸎𝾰򰓷𠽐񐜉􎼰񠇼🽐􏰔𢿿򟻺𛀠󐷸𦾟򟸍􌿮󐈁𕿎򰤆􈃀򿫹􆀐񏏸􏀿󀏭𪀀𿴍𔁏򏧪􏀠𠀕􄿰򯼋􂿰🸉𚁐󀄃􉂠񯸂𗿐񰳿􌽀򠗿􆿯󀓸􉿠񿰁𞼽󞌈𱼿𡣪𨼢𽳶𚿽򰈃𖃮󽯯𚼐𐷥󾅑📬􇁏𱜐󽼾󲷛𓀠򡬃󿲱񁄃􀇿򎴅􍼎󟏹󼈟𡫵󭆐񮤌𒲯򑰪𔽃𡻅􈵪󂇹𚀼񝪚𠭜󾔓󻊯񰃵𐿬񭯺𘷠󡠽􃿝򐠸󻺡𱋮𘁟񐓻􈾠𐘀􇂠𰟾𚁯󠄇􈂟򰘌𕀠򀏾􋀠񏸀𙁟􏨃􍁠񐜁􃂯򠃾𜾀𿯽𐀿򯔁𖽐񐛹𕿀񠋍󊻲󌜁򰍍񭔎𔃭򲒹􂿅򍗿𖅱𾗓𮿧􀍇𱏝󁿖󠳹򙃗󧈽򬔯󥪌𺜅𱸜𞟾󒈎򞘈󾹯􀛼𗿿󰤃𡼯🻵𜀐򡋽􈁞􀰂𧁏񏴅𤽐𡣽𛼐񐌃𗽀􎠃􎽠𠫳𕼎򠏽𚺯󏗸𢾏𰋻𖁠񰘇𑂿􀧹􎿏񯜆𛼀򠇽𕺱𰤌􉿯󟨎𛻏󐸐󾀯󰔄􂾾񰌋𔽀🼀􆸯򯫻􋀮󰌒𔽿򠗾𖾐𿬊𙿠𰈉􏁐丽􏾯񟴅𕀰򯣿𕿐񿸅􈀀򰻽𕾠򀌈𗀰񟷾𑁏򰋵􏁏󯜈𓂏􀐇􀀀񯻾𓀀𠇺𑿰򏸁𒁐𰋾𕂿󐄈𐿰𯸀􏿠񠈄𕀏󿼀𒿿􏷽􏀰𰇿𒀠𯴂𓀐񏰁􏀯􀋿􍿠񠷸􍀮򀳳𥽟󠫮􊀠𯯹𗄯򾼆􇀏񯌃𚁍󏫵𔀀󀿴𑂰񟀂𚽰񠇾𗾯󿠃𖀡𑠒𕺎𞼍􍾰𠌀𓽟󰌊𔀰𯷾􏁠񀣾􏀿󰗼􍿯󯬄𘀟􏨈􋁟󐘀𛄁𰄀𒾐刀􅿐񠟾𑀿􀣩􍾠񟟹𓿟󀄁􎿐𠀄􏀯󿬄𑿐🜀𐀿󠇻𔀀񟻽𐁏􀃺􏿰񀄁􎀠𐐀𑀠𠄄𒁀𠓻𖿟􀋼𑀿􏴂􏿰𠀀𑀀𰄀𒿠𠃿􏀿򰀁𔿰𯴀𑀠𠄂𐿰🻿𐀟􀋿𑀰𐈀𑿠𠈀𔀟􏼃􏀀𯻾𐀀𠋾𐀏􀃽𐀐𐏾𑀠𠇼𒁀𠄆􏀿󠈃𐀯󰈀𕀟􀀃𑿿􀐅𔿰𰏾𑁟󯼉􏿟󠏽𒀰𠓽􏁀񿼄𑁀񰈄𓁿󐟼𔀯󯤇𘿐񠼄􎿿򟼃𐁀񠘀􋿐򠄂𓁏󿿼𓁏򿿸𔀿󰰅𔀠򀃼𓿯򿿸𐂏􀃼𐀿򠇾𑀐𠄉𓿰𐐁􍀀򠋳𑿰𠋽𖀰𰘃􉀠🼃𑀯򟰁􌾟󿷿􎁀񠃿𒀏󯴄􎿏󟨀𑁐񟻽􆅐񰬅𜼏򯯵𕂰𞨅􃺀󿟭󺿿󀄂􎁠񏨚􍀟񠫦􋼯򀃿𕽏򐧹􍁎􀓬􌀰񠏿𥁡񠗮𑿐񠌁𒀠񰌀𔿀𯸀􎁿刘􎀐񿴁𑀠🳻𒿏󿼀􏀐𠄀𙿰𰀄𕀐񐈂𖀟󯼉𑀐刅􎿠𰋿􊀠🴀􏀠刉𔽀𐐀􊽠𰌁𐀯򰈄􍁏󐔂𑿠🻿𐁏󀘅𓀰񏸂𓁏󯸇𑀟󀠃𐀠𐇿􌀠🻽𑀏󠀂𑿠񀇿􏿐𿸄􆀐𿴀𖀀񀌀𑿐𐋿𔿀𐈂𒾰񀤁𒀯􀈁𑾰񀃿􏿠𐀄􍿰𿻿𐀟􏼁􍀿󟳸􎿿󰋽𕿿􏼃􋁀𰌍𒁠𰈃􌂟󠜂􎿀𯷽𒀀񰐄􎿰񀏽􍿿󐄅􊾿󠋼𓀟󿫼𐾈𠇠󜱱𓄏𚊎򈯤􄄹󜸩󿑑󍃸𥹱򑤐𸸢򒝁𦌼򠷄􃊓񜊽򺊰􂊐𚵴𝗀𛀟񪴥񃯎𴻪􏁠𿿼􏀯󐏽􏿀񐏿􍁠򟻼𒿐񀄀𓀠𐐃𒀟󀋽𒀿󟠀􉿿􀀅􏿐񀠅𘿿󠀂􊾰𠄄𐿠𐌀𔀠𠇿𑀰򐀆𒀰񐈁𐿰𠐃𐀏󯼂􊁀񠀃𓀏򯷿𕀠򏳾􉁀񠄀𐀠񀐊𖀠񠘂􎁀𠇽􍀐𯳿𑀀🫽𑁠񀗾􌀠𰃺􎾿󯿼𙀰𠈃𗿠🴀𐀰𰌃𐾠𿨂𔿀𐐃𒿐🳿􎾿򰔀􊁀󏯿𓁀𰀁𐿐𿸄􏀟󀄆𐿰𠃿􏿟󀏾𓀟󿸁􍀏󟼂𕿟󿻿􏁀񀋿􍀏􀏿􎀏򰀀􎀐𠋼𔀐𠌂𐿐񎣼􎹯󀰍􁂯󡳧􄃏񀷻􈼁󐘀󸿟􁿽𠂠򂸛𨂞𯫶󿴏𞏲􂂭󰴢𤾐񞌉󳃮򱣼󲸰񰿼􋾟򀃽􏀰򟬊􈀐𠈅𐀀񠋽􇿀🯾𓀀񟠂𔿰򰜀𓿰򏴍𚂟󐋵𑀯򯷾刟򯳹𑂯򐜉𗂯󠔁􍀏󠗼􌀟󿬂􋿐𿴂𓾀𐃿􎃟󰌂刟󯸂􏁟󏫾𓿯򿸂𒿀𰐄𒀿󀐀􍿿󠃷􋀀𠄁􍀀𠓻􌿐𠋿𐀀򀄁􆿐𿻽􊁰𐄁􍾿󠄀𗾯󿯽􌿠񯻿𕿐𯸀𖿏󟻿𐀯󿯿𔾰刏𖿐𠀀𒿐😄􏾠񠄀𘿠񠓺𒿯󯳨􌁀𰄀􈿏򿼇𖂯󿧸𑀟􀐃𐾿󠈀𐾟󿰁𗾠񐌃𕂀񏠌􍿀񿸆𖀟򟳾𕾿񿸁􉾠𿰂􈀿𿰀𖀀񯸅􌿟󿸂𕿯󯧻􌀏󿬆􅼐𰀇􈾿񿣹􌽐𐐂𓀏񿿽􆿠🻺񀌟𰣉􆁏񑸃𔯰򢀷򵞣󏣗󏔻񁧨𹊏񯐀𐾽򱯿𔲯􄶳󲠔𑡅𳿱𓥓󆇒򟔘󾳬򾻅𯵯𑋽𑀐𰈄𑁯􏼁􍀰𯷺𕂟󏸂𐾰񟷾𒿟󿸃􎿐򠀆􍀏󿧻𖾰🻾􍁀🳼𐿟􀈁􎀰𠋺𔁀𐔀􍂀򐄆𝿰񠀄􌀰񏨄𔁏󠔇󺂏򿳿􍽏󯸃􉀐󟿻𛁐񏴃𚀀󏻿𓃏􏣽𕀰󀬀𕀀𯫿􎾿󿄁𐾀񀃽􉿯󀏻𑿐𰃶𗾞󿻹􏽏򐌈𑂏󿫼𥾯򰋿􊼯򠌃􌀟򯘀𑿀🰄𑁿󏘂􋼰񠬈􋂀𐔄􍁀񀣾𐿰𯬀𕿯󠀁􏿐򏀆􎾯󠌀𐾐🰌𓀟󏸄𑾰񏫺𒿟􏧾􇾠񏼁􏁐𰄂􊿐񰛼𖃟򯼆𒾯󟻲􊾰񿰇𒼰𿤄􎿾򀏷􏂏򟠅𒾏󀘃𗿀🻷􆾠𯫽􋽐𐓽􉿟󿰇􏽐󀷸􇁰񯰀𒾿󰏵􍀀񏻻𑀐򟿻𓂏󰄃𑾟󯴃𐿟􀀂𘿯􏴅𐿠🯾􇀯󿯾𐿐񐄅𑿿󯠀􏀠񀋽􎿐񀰟􃿡񿫺𕀏𱈅𽃰􀻺𞁐򑄀𒾿󠐆􈃂𐐖🽠򟫿𕀠򐧴𢂀񏜈𗇑𰘆𙀟󰘉𔿰򿏾􇁠񯜀𑿀򠀇􎁿󰗰􎀿󠋹𖿠񰔁􎿰񯼊􌽿򟧿𗁯򏴆􌂀󀔁􏀟􀇻􇽐𯿽􏂠񰌃𔀏𠨁𐁟󰜈𓾏󐃯􌀀񠠈􅁁𠷶𑁐𯓷󴽠🠑𒂟򠋱𔾿񠔞𜻐𾿹󮾎􀌍􆂐󠐌𒿯򯿵󺾠𯼃𑋍󡗬󿁀񂰋􎳠򝬅􂂠󑤔󞻎񲄌󷁾󎫱𰇛򿏚󿀎𾯪𭂑𱄜􌋱𑟭󥾱񱌦𬹡񟏶􋽐񽜁𑀀𯴈􍂟򐨁𖀠🷷􍁀𿳽𜺰𯯽𒁿󯳼𗿰񐀇􎂏󟃽􈿿򟫽􋀠񟫾􌁠𠜅􏁯􀇹􎿯󟣽𐁀🴃𔀠𐐀􈾐񏷹𔀠񀐀𑿀񀣻𑿟󟿻􆾠󠀀𒁰𠬁𒀯󰘅􍾿𰀇􍀀񠔀𕁟󿫻􌁀񐘂𔂀񰔃􇂰򯯶𖁿󯤀𒾠𠐃𔿰𰘂𕿿󯏷􎿟􏴍𖅠󐈋􅂠񀌆􌀐񀋿􋂀񏤇𘾿󟤀𔂽󎻺𨁿񠧮𚽠󌪐􊊑𻸍􆊑󐜔𔼠򱧶󞋞󂐚񛾿󟻞𠈰򰗛𝾏񤘏󫏠𿟣󸄁򍤞𮴃𳇷𘽣󡘄𜶀񰛼󿁁򅗿𙼏򿿷𳃌柺𓺟𾰝􇬯񮇽󧸂𯟑󍊬𞯓𧷭󽴛𨂟񡏻󷀿􏷔󿄑񡈅􌂰𑄉􄿠󀜉𒁏󠈑𐽏񐤌𘃿񏸅𗃀𿿽􍅑🰃𛀰󐿯􅽿􁇿􀀡𿀏𕂟񰋱􍽞󾬃𝿿򡘅󵺀񿣿󶽯󝧿𩃏񰨕🁠󜛽𰂏򰳹􌀰󿀲𧂠񏬇􃿁󝯆􅃡򬿜􎂂񏳹􍾏񜤂󰷎񱀏󕿀🯾𓀿󐋾𕿐񀄀𖀠🿹􎀠𿰄𐀠𯿻𘃀𐗻􃿟􀛼𕾰񟴇𘀠񰔃𒀠񐋽𑀿󟴆𐀰🯿𕾀򏴁𕿰񟷻𖿰𐤉􏾰󟼄􎾯򰀃𕀀񟰄𗿀򠟼􎿀񐗮𗁯󠔂𐁠򐷾𡃏󐃺𐀐񟼃𝀰𿼀󶻑𞫸𯳢🼝󼽿󯴊󲄎󞟿󗅾󏏶󺺏􁉌𕁟񲰅􄻏񿣰󵂎𡳋􇽑󽃲􋽮򟬔𞀠򯄏𝾓𾠋󺻯󲜥𫅰򰜇􁁞񟇲󽽀񀏕𞼏󰀏􏃝󣇓𡻣𡌛􋄮򿠂𝵏󰃆􎼻󿋱􄹯򐈑𐌐󱏡𨂮򏲼􍲠𞻐𲿀񾷩􂻞󟌠󖈞򺄂𓹯𮮴󾴿𰗉􅺎𮯮🹝򊻤𙅾𡾙󸅯򽯦􇸿򢳺𡻑󀼪𩶀񿈁􊁀𿜌􌽀񯻳􅼠񝿦􍁟󀬔󼾟򑧴󿻏򏧴𘾀򀓴􍻞🬉𖾿򿌃𦹏񯨉󾁯󾬌􆾰🴆􈀑𑴓􁻱𠟱𒇞񞜃𞾡񯔞􂀮󾼗􇃀𞏵󜁝󾫯𭿀򿟾𒂠𽯣𘅞󑘠𫄯󏤐𙾯򀋾􊄐𰐀𑁟򟸀􍿐刌􍁐𿜂􊁏󀗾􁀐𐛽􋽿򱈆𑀰񏘃𗂐𿷩􊁰󐓹𠀠񟨆𓀠𠧵𗂮􀬈􌀟󀧼󾿽󏳵𗍾􀓧𣉠񰔆𰈐􎷜􊆍𐛸􂇣񑼩󡀱񐈤􈂯𡐪𧾑򑯗𕿿񟤰􀽏񄀊𡺰򱃚󹃮􁛧󻽐򬨨􂽭񳯭󽲿󁁘􇻟󰣭󥏓🈁󜼁򝓶𒰀𞷶󯷴󃋨𧈢𲘓􀾒𛔛󬃯󠳵𢽐󱪫𥹠򁠇𚿐󽛱𔿯𯳼𣃰󰜋􃁱󐀝􇷰񠸔𛊂񾠖󹀽𿛫𥆍󿔽􅽢𠬛􄿐򞻭𞽐𰈊𥅢🸈𦃏󝧫𗽠򞻷􉀯􀟲𑹝򜔁􀷐򽨋𦻮񑟵󶀱񰓝𗾿򠋘󱼎򞠃󥆐󑠖񊶿󀸈𜄿𱤔𧊞񟫦𜇽󏜅𥄏򿀇􈃾󟬀󲶮񠰀󬅜򾷼􈺁󏣝𙅟񏠈􊂐􍻨󱷀򠋗𜄠􏵂󿽱񐀚𭽡򱈎𺼮󯀌󏉟򲯔􏾯񽃴󴏌𭃣󷻐󞼳󻽒񲏪􌮞󥊭􅋽󐏩𱃱𱫡𸨀󢧃􊾮򌋞𑮠񍘂𗎁򱣰𐃝􀜗󡾰񏜜𢷀🴃󯸰񭧫𰽰򮬮󳾠򰛻𰅮󯧵􉺒񐓹𖸁𡛪𡀍𐔄􍂣𾳶𒁡𑷷󹆀🇜􎼟􀗝􁽑񠨆𨂾򐋮􁁟񀃀𠂀󠔊􈾟󮤂󸀐𠗩󸁎򱃻󰿞򏌑􏹟򁗿𝺿􀀄􋂠򀄤􉅂򟸂𙄣񛋯𾂱𠘼􋇱󿘢𞀯񏣘􊰐󴤥󻾂񯗅𵇾𾟳𡀯񭠙󾽾𪿓𺌰񞖯𺃠񡏹􌇠𠳺󞈰𱃭􆈫󁈉𢾯񐄙𵃠򏤍􁚕𾇯􍆡񡏕𜕂󭎰񔿛􏝚󰴛񒗘󍇪󮨔񂆟򔁣𷻡񲳟􅸯􀞩񞼰񠓗𣳝󴃴򎉬񾠔𯋧򣿛𕾀󌘹𣹀򱱿𛍽𑹶𱪛󀋰񙂯񭇾􁸤󁴋񻊡򓬊򑸟󵊺󤮍𭀥􂱭𠜏𡃯𰈕𞿀򱷬𧄏񯘕𨇯󞠙󾇠񰋱𥇏򯰁𔄁􏣮𜄂󰫐󹀏𠫩𝼢𾻵𚿀󀠂󝀐򰣻𛿭𑧷𓽮􁐑𪁯𯬆𞈿򲉃􊺀򯬆𫾠󀣲􎺰󐔊􆻟🬂𛃢񿜤􌇐𱻳󺎯󠓢𯹏􁀂𪄠󱃮🶫񴯢󳘞𱰖񪃣􏌏𠆉󁏤𐊿𢆯𕃔󥣟𧺼񣘘󓉽򐗶􅈳􁾬󶾽򱋄򢅁񾇒🹢񟠜𒄣񝫸򑆗􍐕𺟴􏕞񜊸󲥿󑭘򸄖𙕶󐿲򾺟👮󸸴𿬡򑅰񍣴񟄍𵤳򰹜𨄂𚩟򄲁􃶫󞘲񠅙򾬅񞶯񫖿򝉐򏂛􈷇􁸺򭉟󧿯𺸘󙸛񑷃􃆶򏀂񙽙𫷲󊚠󵾢𛱿𑉲􍸸𔠛󽿊󥾱🹑􉻑󞐕󼽾򂇭󷼀񡃹𛇞򀨵𹀰🠗􃿠񀌜𜺃򠰓󼾰󰘁􋂱򿨏𳂭򡌆𛇀󁄊􊽜𐔃􂀿󱗵􎂐🸳𜿂𠐂𒏰𰐐􇁒󍀚􄺬򀗵󠼯𢘥𚺃􀈘𴀁򰐇𓆏񽴤󵼮󾸠𪀐񐬡𯺿󲓣𱽡򢀁􆆢󾿧񏺌󌥩󽼠𾣘󞵰󿃰𖓱􂀣񁵲񞔈𳻻󽃟🀏󏃯󖼿󁖨󋿞󂻱󰌿򠄫󥾜󑘗󟎞𬈢􏾟򟳹𔂿󿤇𒀯񯣾𘿿򐟼𗁮󟣽𓿐򟔉􄾟󠰇􋽟󐄒𗀠𯻴􌿟󿫳𒀯󯰂𘂐򠄂􇁠𰔇𙂏􀓱􎀰󰗺􎀿󯳺􌆐񟷤󿂠🻯􆾰񮳹􁻯򠋶􌿟򏫰􌀿􏿯􍿐𽻻𣂀󯧿􎼯󎸉􎼿񠬓𞀐񀄍􌁏򑃺𑾏󏻸􌿠🴍𝽰󀐇𘾿򠀊𕀀򏷾𔿐񮷴􇿏󿼆𑂠򰛿􏀠򰓬𚿠𰛼𔽏󑻼𚻰򀨋𒿰󏸂𘁏򡬕􂀐󯷲𝿏񰐄𪻿􀤅𐁐𯻲􀅠𿴁􏁐񠇹𥅐񐓷􏾠𐈘􌁀🴆􍼏󏏨󺃱񢓠🾁񎯦𖾟𢤌𚽒𒗩􃿀𿴁𽈐򐤒𥂠񯯷𥀡𰀚􀸽򠏱􍀯󎏶󢆀􁃭󺃟𰄞􇄠򯟒􊽠𿏮󶾱򢳕󽅱򱛷񂆏𑜒𐹞󏨼𡄏񜰃𲽮򑂹𭺡򟷯𚿟𱴪􆆏󯀋𑽭󏇍􊾑񾷀𾇯󑀷􌊾󡗪𨾭󢑅󜿝󞫹𢇻󞈕򏹬🋺񋌃𢙅𒊞𬃕󑁐󢘋􈋨򡬱󿳟򩻙􁸓򞿚𰷝󿧻􃀰刃𒂏󰘁𔾯􀃸𔾡𯛽𩀟􏷿𓃠񏧿𠾀񰟾􌀏󀋽􆁿򠔁𐾐񟨈􌿰𰀂􎾠򰀂𐀯񐏫󳄀򟫱󽽞󰏬🿠񎳹𞾱񱀞𞀟𯫹𝉟𒐒􅾭󿓤𞆟󀣭𞵽􏯧􄻾򮿹􉺯򐤀􀃟򐈦􏾲򏋻􌁀񡈄𢾰򑌚𦽐𮬏𗻑𲏝𘄿󡨅𑁰󯼀􊿏󀗥𡉏󐼊􍼐򀜉𯁎򯫲𛀟􀃾𕿿󯘇𗿠𿯸􅈐񑇩𨿝򾤉󴷯񐨟󵽏󑠈𐿐𯀡􅊏󿓽􅃯񝴃􎻰򡋩𢂯󯀒󾁟󿌂𧺀􏰊𣻐𰓰󜸀񜳳󮂿🋬􉵾񰛻􈰰𞻧𯇀𡜇􌾮򿨗𐾽򍬇𕻟񐓿𭄠򽠃𘿮򠸔𕇯򿈔𦀿󠔔􈇑񯎺􋃿󏿗򷀠𱣵񰜋󲠃󩁭𞢬󕉓󀿶󼠐󓵀񑵽󴻺𒂈𬍠󵽢𑘖𮌲𬋾𠿏󍨑􁻍򔃮𝾻񟠴𑂞񤫴򏌗񾠀򵌏􀰆󬺅𞄧󚴟􃿻󿑅󳴻򑀏򃃣󅿍𯄹󧃾򡌆򑁏󐏰𡫞󭚷􎃒𨅁󢾰🷺􉀯󐓼𔀀𿤁𒁀🠃􈿯󿫾􏀠񀧿𓿰𯬇𔀏񠓼𚁟󠣸􉿏򟤄𐀠𿷿𑀀򏯽􎾠񀈄𘄿򰐐󻿾󯻱𛀏𠧸𤄡񀃴𕺿󀔓􈆞􏔗𞂠󏸌􇾎񮻧𦿿򐄗𓀐򀔒𘼮񑃸􃾯򠇮􊿿󯰁𐄐񠧺𦿯򰈆􎹿􀋲􍽟󿳲𒃎򐜃𕂿򎟿𑀟󿼂𕁐𲃿􍁟󐀀𔾿𰸀􆀟򱌌􁁏󰀊􋀾󰈞𕂿񁀇𗁏򐌄󺀐􏠇􂾿򀄉󮆟󯠂𛃿𾀏􍿐刅􆼠򿘄𙃠𠰉󸃐󯌄􋀏򀋻𗁠󀈅𔿏򀫻𘾿򡓬𑽀􏧰󻿽􀏕𦀱򠫥􍈎𿟟𘀰򐃖𐂰󁷶󽇡񡈅𳁏񡏸󼇀񁛿󻿰𐻿𜈁򟰅󷾀𒗺󭷱𱛧𑵰󲜜󫀲󡃩𒟰񼬡𓂰󛟝𧽒􀸜𛃐󭸩򮺀󁟴񈿱𝶼􄆐󐏪􎼰𒣹󗽢𞠂𘌃𓿷󗃏󢶝𦪟򪐍򑣂򎕜񟊈񤄏𣆽𢔑򳄧􍼞񈮐򞻙󁇜􌤞󴳩򬅱񤿟񒤍񛖂񟚲򚧒򓏼􌀏􏼂𑀀񏴂𜾏󏻺􊽯󰴀𜀏򟈃􎂰񞿲􉁟󠠂𑿰򾿵􈾡🫾𔿏󯓿𗿠񰧿􋇠񀴃𕁰😐𕽿򯄏𛂮񾻫𗷐񏀕𛾿𡠅𣇐󰈎􉆮𮯱󡼰󿯯􎺑𠋴􏂍򏃹󻀟𒌊􎃠򠇼𢿯🀉􈅰𢌇󹁐𐈇𖺑𾈌󲽝󱷱𯂁󀴊􊺠񰜎𶌮򽣁􄇰򎓮󹼟󑗡􋼮󁜄񨺾򁯧𗀠򞯵𤂞󯜘󿼮򿘒􃿱񰳿󻁯󮗩􋻎󾫼𠃁񮐉𑀯񼼄􊃏􁛻󳂑񟘒󫹿򏏶𚁐𿗩𡆐񰸖􂻐𠿨󺂱𱐉𛰠򐿱󷽏򠰁󘀰򟯶􍷱򯋪󼀀򠰏􁺏𾀉𓂠󏣹􃿟𡫎󪅿󱛪􁈞򓸆񆾠񠠢𚁂󏰜𯾀𐠖𕂿𰸚􅿿򟤗𝆀󒔞󸍡񟤂􆃰􏨕𓅑򯏿􃈰񑀟󮁿𠰃􄁏񿃯𚹢񞰂􏺟󰸓􎊂񿨂𖆀󏳴􄾮􀄖𠄀񀜂􏺿򰔖􌁯󳄖𡽡𞣳󾸰򡋬󪀑🠒𐶢񀄖𞿰񯄈𒻯򳜍􋻏񐸓󼆿󐬃𗿯􀔈􅀐𿈦𣁭􏬝𭼀򀿶󸂐󏿵𕾁񡇧𡆏񟻸􈽯𰟼𔩟􏠃𐄎񐿠󴶲򁗷􌿟򠼈􁺠𐣺􉇡󎷲𝄠񎓿𪆑򡬕𮁍񀄌𣸽񎏘􏁏򝻫󭌰󁠔􍁠񱧽𫈽󐋼󱅎򒬘􏿏󑗾􉁏󯸝􋁟񮔓𪾯󠤋􃆰􏜆𠉝򟬓𠷀򿌀󸁠􎳵𒸰򾲳𑸰򀸌𤂿󟟖𗺏󏻼𚺁🠤􌁁򠀐󱷿񠷿󾾾񏥓􏲽󱷩􊰠񡟃󯉰򠄩󈇰񟈒􇃐􎤆􃀰󆔲󟆔򭰀𭂮񢣴񧂯񽠄񈺟𡣳􃹡󔗚󾼯􂡿𛅡𐫟𢃯𝟭𬗞󟼸𕥿򿿽𩺱𑗼񣗣􃖽𔎜􀗋󘮡𮫞󬸜񌌲􃟽񑠗󵂎󃻿🉥򣠐𴇍񰴗󚁒򟷨𮅿𓌋񢈀󍤺𬽹񁐻󠒠򒐏񞻟񱗙󀕡򑛂󣵁󯔈񀵇􅯣򆉞񓳙𜊨񃃾𜃓𬰅󦁾􊻦𣃻񍻔𜴪񯑀󲃰򡟊𘀛󓇨𺰂𿔁𜺂󐲱𭮪󁇞󪁞򾸘󶴾򯃠󚺻󌗪􀢑􎻣󟙼􄜮􆄌󽫾𤺀򾧉󄄮󟗓𫹻򱆰򳂝񌈋𻮽񱔠𯸾񠀳󔇿𐯮􃄽򯀖󓂹󂯾🄰𶂾𐿮򠷳󴷳𞻺𝷼򰟜𙻀􎧝󼺛򽋵𠬂󁿾𸾌󐐘󛉯򰜞𽷿򫝅󯻢𲋜𢴢򁳜󔶯󡰁𢸱󴨾񍺯񞓤􈂿􎠅􌁿󮭁𗺐󝨎𘬞񁈈𪵀򯋮񃄢🧯󠋐󏸙􁼯🥕󐆿󲇖𚴛󾘒󱊝򮟺𑴀󩟴𶽢𐛷𗾞󀿻𔾱񍧮􋸁􁖳񉼼񠫑󼹝򣰎󥇡񃊎󯱮񰸼򮼎񮌑񋽰򽳇򮈊񞬫󽴽󳋧󭺋񰤫􂼰񯀌􀼡🳿􉂢򂋪󵄯𲜏𨼱𚓌􏹄󿫽󽿒򏲶􋅯񣜒󝇰󑨨񓂟򎻆􀂂𾀥􆷱𳈎🐏򟐉񁾏󏯾󰃿𠈂𙷯􏔛𚿏𞻘𙺾𯏮𦳫󭸗􋽠󰫰𑍟𭷚􎽮󟯪𱀮񁋘󻽐򑔂𝹢𲗜􁀰򞀫󬱡񾯬􅁀򾰮󧽁􏳫𱠼񮻖󝱏𬗛򏸍񾥣𡩅󮓐􏷮􅟠𜑟𪬑󖵠򁬶򎯽񡼯𙹄񥂳󨫾󫌙񐏾򯓵𯊼򏷧𣽠򁯬𕽯􁯱󵁝󀃈󎻱򏸏𝽯񯰛𗻁󱗫󱁠󏛾􂻮򍰃󲁐񮫓􊽛򡓬𹼠񿻛􊺝󀗾􍿿𡓡𖽐񰌇􄼁񟿵𚻑򑤓􂻟󱓹𜿠󮌘󷁀󑐆🁾􏏷􊻡󢗵𘹐󐷹𝽿񿳟𘺟񠴘𙁏񏘖𘁠󰋯󼼿򿗽􋀮􁸍􎼿󿴕󹂐򿨉𜿰󑈊􋻱񁀃􈿏🫾𹾑򯄋􃀿򿨣𐼠񟜁􂃰􀟻􆄏􀿹𫂿󠄃𞁑󎗺􎎟󰰞􌸢𮿾􀾏􍯳􌶟𯃎𛿿񿈋𓄯􏻽􈷡񏫻𑻱񍫾􏼑񁀍􃷐򠸆󮽯𐏿􊂱񀐃􎃱񀣾􇺯򏔅𑀏񀤀󹃐󏃻􊿀𱤒𔻏󏣯𜁯򝋮􈁰񀜇𜽽򾸛𑀟󑏱󾾏𑇲𝾀󭋪򁒌󍨿󫈼𶿄񥄐󩐡􃍢󓏄򏆣󓪭󄑌񢎰󠬅󎋰󓔌񎟲󈼂􄉗𤒔􏩗񈉽򐣑󎿎񭃹􆔲󀨳􉱱󻯻𮊡󔘔𲆱󱃱󤰯򿳼񜸐򒈳𪿮񍋥񗆏򯀜􃓱򀼌𡍣񢌭𥏠󑌃𩺁𬣧󖻬󟇼󾽐񐣲𡃠󰏳𡾰🴚􆂰󎈎􉿐􌐄􍃰򠜆𶅁𯘅􉽏񯤀𕺟󰷻󮿏刜𤁿񰜃􎻠񰈂󼃡𠀀􍮯󿴏𘆀񿗸𕿠󏬊𔴝􏫷𦁠򾐒𛀞󀷬󹼐󟀍􉁟񑃾􍉠󀀎􈁯򀛟𑂰򾫸𢿁񿬏𔻀񾯲􄂰󀼏𒁎򡄌𜀿󱣻􅄏󠸁𕿯񰟸𜇑𐸇􇀠󠜆􊄑󀼗󾿀򐌋𐂰񰈃􍽟󀏴􆀟􀘓𐽀𮫢𓾾󀄊􉺠򠸈󱸰𰿪􌁀񮠌􋾀𡌅𲁞񟔁􏅑򐤃􃂰󐇕􋁎󰸉𑵎򞐋􋼯󯴔󽽟򡴍􃿀🼇𒀟򠌁𔾿򏳽𖾰𠗻𐿿刜􍽯􀋽􋁿󟻽􍿿򿼃𐾯󀘀𒀏󠃾𒀰𰃿𑀰𯘋𑀐񀀃􏿟󐠂􍁀𿴁􎾰🣿􇿟󯷼𑾿􀋻􊀐񰈁𑿟󰄀刟󰓶𐾐򯯾𒿐𯷽􍿿󠀂𐀿󐠃𖂟􏷺𓁰􏴙􀀞󱓹𔀡򀰆󼺐󮜃𖾀𮧿􏿟󀟷􌁀򐈐𗂀𑈉𙀀򐨙𑿠𐳺􍀡𠣹𓻠󀀈􆻀򏐀𒁏󯴁􎂀񀋹𐾠򐇾􍽠𐣻𐃯󏴆􌾀񰇾𒽰🴁𐁏􀀀𑿀𿯾􏿐𯷾𒿰𐓽􌁰񠐃􌿿󰇹𕀐񠀄􎀐𐃿𕁀񀃾􏾿󰌀𑿀𠈁􏁀🷽𔾰񀀃􊁏򰌇􋿐񰄁􎁯󠠁𒿿󟼀𒀀񏿽𐀏󠟻𐿯򯿼𒾿󰤂𓀯򿘂𗀟򟴂𐿯󯣸𝁏􀈁𒿠𐋾𖺟󠇿𙿀𠐀􋀏򠈀𔽰򏰁𕿰򐛾𑽿􏿽􅾠󐟻𒿿􏜊􌀠񰈅􉂰񞸆𓀰򏸘𖻠𯴆𙀏򏨅𬀟񠄀􂀠򰃽􍃀򏼂􏾀񀘈􍾠𐛿𓻯󎛺𓂿󰸈󾂟󯴄𞉀󟸍􌂠񾿽󶂿󽰆𞃑󐟽𘼱𿿱􅺟𰻣󿂟󾷳󷀐񀛽􃹏񰌍􇾠򀔀𓿐񿣸𐀀񏳺𕽐𿻾𓁀𰟹􋀿󿳼𑁏󿳼𓿰刅􏀐򏷷􊿰񯣺􎀀𐋶𖀐񀀅􂿿󯬅𐿟󯷾􋁯򰔋􊁐򰘂􊁯󿠃􁿿󐴆󹀰𠜁𓁀򿛾􄾰򟳾􎀱𯛴𚾿񰄂𓽠𰔅𖁏󐇿𒿠𠇾𐁰󾨆𴋐򠕴􎇱񲃨󿄎󮑅𕅁񂟟󄺮󍵹򻌏򀓭񇄍󂍿񶞯񁠠𴠞󑜹򩲿򐳭𥅠𒯢𒖏񯬤􇸾􀛮󺻻󴔷󹈿񂗐𳸭𐫗𺿒󣛪󓀰󿫊𲱥򤿑𐇠𒃎󬉝򡜖🀏񽂞󕾲򞨥󑉾𿰪􂁿򽎴􈃐򐛺󼽎󡋵􏿏򡃳􃽰𐀎􅀑򯴈􌽏􏤌𚀿򎰎􂾟񰓯󽂯􀓭𘽱🯻𒂾󱇬𐺠񏳴􋼟񏼀􎿏􀗱𥿠󯿽𑁡🸆􈾿񠌇􉽀𿘇􆺠񁣴𒁯󟤆𗾁򂃥𑀐󿳭􊿯🳶𕾰񿟾􋀀򟛺𕾀񟸍🀂򟳪􍶓񁼓񇍐󿨖𔁡󲠇󎽂𱇺񗄡𱄇󬇑󑀃𼂑񠯪򿂬񒋹􋓁𑘈􍺎𿤅𞿐򂈏󸈐𐳷􎽯򠯹𥼟󟨈𞿀󏟷𙽱𠟷𙃠𰓹􉇿񱰈𝾰򿻰􀄭󟏬􇂿򏸀󼿏􏠆𖄏񿋷󶿏񰠀􋽏񠬅􉃐񑌓𛂟󾷫􇆟𝤑𡸿񐈌𜿠򞳪𜁱𮛵𠼰򯓷𠼿򢃼􏀐󐳤􉼀񟸌􀾿𰼃𜀯󯣸􍻿񿿴𔹿򐧸􇁎󠋽𙿁򐈁􈼀򠿬𐾯򐸋􄿠𲓼𖀟󰏸􄉏󯗽󿼯򯻶􏀀򐇷􋿾򏏶𛆞󐈆𗾠񟼉𔽀󰯻𙄞󿘈𗾿󠨀𐂯񿴌𗂀󯿼􈼱𐤎󸂾􏰄𗽿򏔁􏁎򞬌𑂰񰬌𙿠󏨁𝾱𐓳𔿠񀏸􈾿󐗼􅀿򰓻􁿐𐔈𞾐𯰆􋿏󰋿􉾏󰄀𐀮򯐀𐀀񐇽𗀿񀋻𕾐򿷵𕾯󏤃𓾯󾯿𐃐𰗸𔽐񠇸􌿠𿃳􌁀񰐞􄂀𰟻𘀐򡔀􃿠󀧺𓽟򿘂𗾠𰌎􋿏򟸅􌿟񮷷􎾐򟛼𚀿򀐀𓿿󟬂􆀟󟘄􌀯񾻻𒀀𠳿𑀀񯫿􎀰񟯺􌂐񏯿􀽟󿰁􎀯󰜁􋿟􀋻􏾯𰗾􋀏󰃼􏽐🰁􌿟񰗷𓀟򀋻􎾞􏤄􎿰񰀀𐁿󀓻𘂯󏻻𗁟󐇴􉾰𠓸􏿠򯿽𐀀🯻􊼰𿻻􏿏󰇶􀃂𿰟𘇒󐘝󻸮񡛇󒅯񟻼𬱡񼗥𽗒𐄤󽼰󕏆􆃑򿋍􏹜񱬉󳅐񎝀𭀏󠤝𣲞񭯹􈊏􀤂𑀟󰏴􆾯󯨃􂀯򠛷𚿯􏤎􏼯򯫿𧁠񠏼𖂏򰏾􌾟󟠌􍂿񏗾𕀏𯬀􏀟򏯹𕽏򠔁𗾹𼄊򑹩󢒁񤵅𗽅񈇾򏅕󷌅񨄸򏾑񞷓􇝈𠯿򻠞󾐛󱨇􍕲񧘎򧆁󏡼򁏸򏌨𨄹򏟾巡􎻭򐇻𒂡🤊𘾯𞇷𛾑󟸐󼁰񁔒𐼏󽯢􊅿񁈄𦻠𿨅󲄎򯀋􆻀󡔄𣼀񀀎𣾾񰓦𕸿񾼆􏼿􏨂􏀟󐏷𒾿񐏺𓾏񿬂𑀐񐈀𐁠𐇷𔁿󿷼𖀟􀏵􊿏󰓹𐿐򏯵􍿀𯟼􇽠𯿼𐀯󿼂􈀟󠏿􌿏󯨄􎾀𯬁􇼯󀀆𒂯则𘀏󟴄􏾿󠀅𑿿󿫻􎿯􀃾􎁀򟤁􏁏󠃼􉁟󯻽􎀟󠓻􎾐򟴀􊽯𿸀􈿟򠓯󩿐򰠍𗼏󏰑􇾏𿻰􌁯􀌀􌁿񞿽𐁐🿻𔁯🧺𞼰󿏮𙿏򟼁𒾀𯘁􍀰񟯶𑾐񟷵𔾯󿯰􊀰𠈉􎀐𐧹􍿰𠄀􌿰񐇻𓽏񯫿𑀀🨅𑾿󿸆􊀟򏌉􋾰🰂􍽀򀴎󲺱󀻻𖉮󾸇𔀑񰌝󼂞󿠒􋁐🀂󮁝󾻮𫀐󯤅𔅀𭯧𚃎񱜔𥁟󏠏𜁰𐐀􄄯򿜂􁃞񐮁򂵮󎌅󸾼􁨘󴼜񻫫񓽯󝟌󺃠󿛹𫭾󒐢𝋠񑠐񫁇􉅞𥸯𚷶􅺌󭿅𶻡񠇥􈽏񏷹𖾿󰨁󺂀𐓲𔽀刉𑽯􀋷􋻟󞼄􋿏񯰊𐀰𐄂𑀰󠐄𓃰񎯾􌀠򏰀𖿯󠐃􏿀𠯱𙾠񓶻򳬲򤘝𘨧􊸲􈤟󵦿󪁏񸸛󏧽򞩊򏮁򺊧򟚎󊿍𢃾𔨑񜿊򨫲󤫍򏳪𔶾𝤾𙔐𯐸𩂠𠋾􎾠񟌁𑀟􏸊𙀡𐴉􉁠󰃴𘿠𐛾􍁟󿜊𔁏󟫿𒿯򐄀𐀿􏷿𙽰񰓿􌿟󀀂􉾟򐌀𖿯򐜔𞽐񐈂𐿠񀘊􁃱𠧰𚄐󮫺􅽏򯃸󹄐򠌈𓂯󟼒𩆞󎄈󴁎򞜡󺻀򿌈􀀀񡌀𓾏񮴒𐁐򀘄􉀯򯐀􄾿󡇼𡃐󎧻𓂯񠧹􃁰󏻬􆀐񠔄𛀟񠌖𜽟򰸄𗿮𡗧􈁎󏟺􍂰𐟿𚾟򿬂􉿰𰓾􎀐񐌁􏿯󠃸􋿀񠈀𓀯󿴅􇾿򠐉𔾐񐃽􏁏󏨂𑿿󏫼􎁏󯻾􎁐񠐂􋂟󠇻𔿀򏴁􍿿󯨉𑀟򰓾𖽠𯃶􄂯􏘁􍽰𿿶􉃀񯨍𘾟󯼆刟񟨉􊁯򀠇𙀐򟓼𖁀𐘈􌂐򰀃𐿏򿷺􏿏󰴉􅀯򐓹􉿿󎷴𔿏񠛻𐿟󏟻𑄠񠰄𔿀𰠂􌾯󠜄𙿐𠔃􈀯񿬇𑽠񰟺𕃐󰳺􌿏򠃺􍀀𿳱𚾐񿫸􌾿󏰃𔼐񰋼􄀀𰫺􆾯󐄄𙿿󰌃𣄀𰐁􌂏򯣱􊿀񯣹𗂐𰗾􎿯󟻻𗿟󏯼𔁏󿷽􊿰𿔀􃀠󐌀􂀑񐐂𑿰񠤂𒿿򟧵𓀠𯰊𓂠􏼁􄿠𯄃𕿐🼇𒾟򿻻􎾐頩􋀟󠗿􎀐𠃻􍀏󰋹􋀰𐋲􏁀𯸂𓿰𐤄􊀀񿰄􍾿󿏻􈀯􀏾􍀏󠨆𑿐𠤂􌂏󿧽􍁐𐈀𒿠𰔂𖿰񿷺𔿀𐌇𑀟􀈅􍁠񀌄􍀀𐇸􊿀𰋿𓾰𠴂𗀠򀘁𒀀𐧻􏿠𿼇𔀐🜁𐀟񠐉𘽀񐴈􀿿򰯧𕀾򟷮𕼏򯴀􆿀񏼎󺹰񏳰🾿򐟽􇇀񰜅􏼠񠃵􂀿񟠆􇁠񯳿𚁰򐣴􍁀𠃿𕿿󐄅𐿰𰣿􍁰𠟾𓿟󰌂􋿿󰌄𑿀𐐂𑿿󿴇􊿿󀀀􎿏􏼆􎿀𿨆􎀟󟿼􊀏􀏽􍀰񰓿􏂟򀌃𕀯􏼀􏀯󿻾𔀏󠏼𒁐𠘀􌾯󰀅􎿯󀌎􆿠𿯺𐿰𰇹􍀠𐋷𐀀𰏸􍿟󀇿􏀠𿸀􍿠🸂𔀰𠀂𑀯󰈀𐀰🴁􏀠𿰁􎁀刀􍿰򏯽􌀟􏯾𑿐񟳺𓿐𰀁􌿿󟷾𓿟􏿼􎿠𠓿𑿐𠏾􍾯󰏿􏿐򐔁􏀰𐇾􎁀񯻾􍀰򰋺􎁐񿻽􋀐𐋽􏀟񐄄􏿠𰈃􏀿􏤂𕀿󯰅􎿰񰐁𒀐𿳿𖿐𐛽􎀐񀃽𗿟󿻽􇂏򿻽𐁟󟷾𓀯󐣿􍀿􏻾𐿰񀌀􋿀񰀉𑿰𠄄𒾟󯳼􏁿󠋼𗿰𿫽𓁯󯛽𐀏󐐉􎀿􀓾𕿏󏼇𑀯􀈀􍂀𰃽􏿰𰇺𒀿󯻼𑀐򐐇𘀐𐣿𑿿򠓾𒾠񏬁􍀀񐈁𐁰򏴂𐿯􀫺􏿠𠈄􌿟󠋿𐀿󐋼𑿰񀐀􍀟󐃽𐿯󯷾􌁏󠄆􌁐𠐄𔀀𠋽𕀐𐄀刟󰏿􍀀񐇼𒂿򠔄𑁰𐄀𑿠𐀀􏀏􀤃􌀿󿻽𑀠񀜁􎿿󰌃􊀟󿼂􍀯󟴀刟󟻼􍿟󰐃􌀿󰄄􎿠𠋾􆀿󏻾􌀀𿿺􏁠𯸀𐁯񯤀􋀐𿻾􎿏󿬂𑀯󏸀􎿠𰀃𐀯󏻹𑁏󠷿𒁠񟿺𓿀񟧶𘀀񟳴􍀐񐐂𛁯񯳼𔂠𯳽􏂰𰈀􍾠𰀄􉾠𿼃𑿏󀋿􎿠򐋿𖿰񀀁􎿰񀃿􋀀🬀􎀯󟼁𑀯󯻿􏀀𠄃𓀐񀌀􏿯󰀃􌿰񏫿􎀀𠋾𒾐𿰀􋀏󏻻􍀀𠄀𑾰𐄆𐿐񟴁𓂏򏛿􌿟󟴀􄁟󿳼𓀟󐇼𙾠򟫻𑀠𰃽𝀠񟿼𑀟􀐆𒀟󐘒𔿐򟳿􎿠򯼅𕀏􏫻􎀀񐃼𓀐𰇹𕀿􏷹𔀏󏴀𑿯󰄄􎿿󯯾􎀀𐇿􎀟􀀃􏿰򐜂􏿀𰜄𐃀𐋷􍂐𰃼􎿏󐔁𖀀񯬁􌀠񟻺􌂐𯈂𗽰𐏿𘿠󏼃􍁿􀀀𒿰񠗾𞁿󀄃􌁯􀌀𒿠񰘂􌿐丽𒿐񐋽􊀀񏴃𒀟󠔀𖀟󰓿𓿿񿰌􉀀񠈃𙁰񀌀􉿀񀄃􌁀򀐉𑀟󐃾𐀰𿯾𒁐񯷼􌿿󯴀𑿡򏨈𐿠󐌑𚃿񿘊𓼿󰃾􋃏񟫲𒂐𾨆􉄮󰏽𞁱𐌆𢁠񠘊𒀯򁇻𤈐󀀉𒽐񠛻􈁐𯜈􋾿󟨃𐿀𯿰𓂏񀴃􊁾񿘇􈀰󐴊􋂏󐋾𞆯󀓽𡂏򯻮􋼐񐧯𕂐󏫾􄿠񏫻𚹟󟋵𒽰🻶󳄯󯴈𗿾򏀙󿽿񏠏󴿰򟧸𐹀󁈅𚅟򀈅𛿿𰛼𕾐񡘑􎅰򠸋􎂿󟸖𓻏񰿽𗀟񿐊􏂏🰆𒻱򑀈𖼰񯈃𒄿򀘉󿄏𱘁󜿿󰳿𝾡󱜃􂃟󯓵􎁯򽷵􇁿𠛹􌼠򀧼𜀟🛽𗽞󰨗􃃏󟰆𗁟󐀁𖿠𿼄􏀏󐀂𐁟󯼆𐿟󰇹𒁠𠏿􊀐𐃿𐿏󰀅𒀠𠈃𐿏􀌂𑁐񏬆𐁀🴄􍀀𐔁𐾐񯼇􎀟󿿼𒾯񰣽𔿏􀏿􎿠𯬅􈀀𯫽𔁀񏷿𔿀刁𖀐𠛿𒀰񀘃􋀿󠜀𑀯򠇻􏀐񐄄􏿰񠄄􌀯󐋿􏿏􀀆􋿰򀃾𒿟󐀆􎀯􏻾􏀀🼁𑿠񀇿𑀐𐇾𑀐🼃𑿠𰐄􏿐𿸀𒁰𰋽𒁀񀄃􍿠񐈁𐁟򏼆􎿿􀈄𔿀񠔃𒿯󐗾𓾠񿬃𔾟󠄂􍿠񐌆𐀿􏷾𑀠𰌁𑿰海󿀱𞼐𯆀񰐖񃃰𯇢􉀰򳧹𜿟򀀔𜾏򰼄􌿁񀷷𖅏򟋰𚼑􀐊𩇠򂤍󾾲񂫽񄃂򞃳𥃁󠿰󵿢񯯳󳂐򯯸􈀱񐋎􁼞󐒸🇐񀳷􊄎񀠑𼷰򿋵󦄰򓳿𐀱򐏎󹊎𭯺󱼬􂯶𜻎񃐀󡿝򱓢􏆭򿋚𛼰񾛫𔂞򏄎𗸮񰿳𐾱􏳃𥼠򐸒󻁿򠷭󺽑򯷻􍺮񮣾􈼏򠨆󼻀𿘋󭄑󐋷𘀏󏧼􏀟򏰂􍿰񯣽𙁏񠃺󿿏򐀄𑀟򐃺􇀀𰓺𖾿󟀉𒂟򀋮𖀟񯀃􌿰𿫽􉿿󀇶􋁏󠃾􍿿􏴂􋀰񀃹𒀠𯯾𐾠𰋽𑿀🤂􏀠𯸀𓀯󰀀𐿰🳼􎀯󠐀􋁐񿴃𐿐𰣿􍀰񏼇𐾿􀈁𔀀𠀃𔿠𯼀􌁀𐄁𒿰刅𒿯󐇿𐀐񯼂𐿟󿴁𑿰𰌂􏀀𐃽𒀟􏼀𒿰𿿽𒿰𯿽𐿿刕𒿏򯫿𜿏󯳵􌂀񰌉􍀿񰜍􏾿򰐂𖾀񏸁𑀏󟼆𚿿󰔀𔽏񯷾𕾿󐓷𔂀񀣼􉂏􏳸􉿯񠋹􉇽򿣺𤷟򟟽𚃀󝴄􋸎񰬃󻽠󰫏𐃮򿘌󽿯򟠊󰀟񠨀𔼮򟧦𒽟󏔉󿺏󟗹󴂁򯛺𗋯򰼬􋑁򏈒𢃲𡠒􂷏㒞񐻰󀐐𨾰󰠜𙄀􏬒𸼰򟨝𥈠򀋶𼋰򄐁񀿐񾰣𮃄򰼮󁿤񀄤􈯯򞜟󍅮𢜀󚴯񐤘𴇿򎪈񇾡󠫴𙁠𠇣󲼱񐋻󗾠𐷌𸄁􎾕󴴯񏳯𞾮򒫯󹼃񀾢𗭮񠇝􏁁񯟞􀹟󡰅𞁰𮈓𠂑񿰄𳋏򿌋𜹓𮘧􈾏󾛵𞄎𰻰󸽲󠗶𒺐󞰇􀂀򀿳𘇍󯻸􉃟󏷽􋾰񯧾𔿠񯳲􎁀𠌂􌀾􎼀𘾿󀋳𒾐򯿸𒀏󏤁􉽯񿷽𖸯则􁀀󰗼𑾠𰃸𕀯󯰁𓿐🼀𑀰𠓽􍾀񯼂􎾰񿬀𒿠񏻾􎀠𰛾𐀟󠓾􌿰𐇾𕿏􀏼𐀰🼃𐁐𠀁𙿿􀌁􍁐񯬀𐿐񏼂􎀯􀀁􏀏􀓿􏀀𿴁􏿐🷽𑿠🸂𓀐🳾􍀐𠀂􏀐𐄀􎿰𿸀𔀐𠀃􏿠🸃􏿐𰃷􏿏􏷿􅾐񏣽𒼯򏰋𗀀𐗸𛿿󿫻𗃐頩􉃠󯻿𐀿򏬎𝀀🸁􊿠񟯽􎾯󟠅𜽿򿬂𗼏򿟸􄀀򡛝𥿡񯐂🾰򐄎𗀿򿰁􉇾󾼑𡿰󿿱􇽠񞌂􎃏񰈅􍻯򯟹􄀠򞯷􇀞񰜈𝃞򀜇􇽑𲀌𰆾󳘔𐄀񀌯𯽿񿘊󻄴񿨗𤿰񰐝󺅟񀈓𘅣𿬓🿍򯰂󾸓񒼎񎄢󀤍􊄁󿈚𸄹󐬦𠈢􏓞􇒮𺐛𦊱􏈁𧾯󱃖󎡟򽒶𻮒𴤏󫂎񿴴򻼬򐓫󾼿񿈟񕩠񽣦𧫿򮐃񁹠򥘆𫄠񾏁􉿡񯴐􈺏򯃵𢽮𿻱󫃑𰼗𞅠񡛠􄅿򞨙􇈟򯓸􆾀􁫡𳂏󯔱𘾐񟘌󥁯􀘇𠻁󑃢󾽯󐯿𑿏򯨃𞿠񰘃􋽏󠌃𙿠񏿴􆽿󏷾𒀀𠤈􋽠񟿺𐀏򟻽𖿠𾧹𖀏𯫯𕾿򀌅􍁿􀐌􏀿󯰀𓀀𰄂𙿿󿴁􍁟󯰆𒀐𯼁􉀀𐏾𒿟󐄂𖾠𯴀􏿯󏫼𕿐𐌀𐿏󠄂𑁀򏰁𗀿􀐁􊁏􏸃􏿰𠀁𐀟󐃿𓿠𐄂􍀏󟼃𑿏􀀁􏀰𐋾􌿟󠃿􏁀𰃿𐿯刟𑿠𐃿􏁯􏰁􏀐𯼁𐾟󿧼􇾯񟫾􇽀🯸􋃀񰌀𓽀򀏾􎿠򠀁𒿐񀘊􎿿󿳿𖁰񏧽􉾿򯧼𝿏󟧽􈿀򿟽􆾰𾿺􏿟􀘈𝵰𯴀􀾰𰀊𒅏𠗵􅀀󑃻󼀰󝼖𜿯󯐅󴁏󯻷𩀟򟔃􁽐񾠍󾿿񀣩􊾿󀧚􇁏􏔄񒿟􃫐񥽀󎈈𚉒򐯛󲃟􁋸𒇳񃟽𞽮𓳽񍇮񾼦𐽠񑰉􇷂𯴂񮁲􄜗𱽠񄜻𖓃񰾹󧓐󔀳𴏌򵄡𬎒𸇒񑐼𿯒񂵠󾷏􃿸𫬥󣂇񍠇􀔽񾖁󳟾󚠗󪋎􀆁󬞣򎗫𓱿󁷣򑽞򀼭󼠐򝷮󿼿񮟣􁻿񞿮󳁯򐴄𡄽񰼕􏸯󱷴󽃟񒟳𗾐󯣴𖸰𰛤󺅰񟋼𙁿򠇺𘾰򏯽𗹡򐄂𒁠򟫺𕿐񰼌𕂏󀬂􍁰񡃹𑂿󏴁𐁐򯨄􁿿󀔇𖁯򐣹􉿰򏳻􂾐𰓴􁅏򰃹􃾀𿸑􅂐􏸉􊾟􀃽𒁠񿯻􏀟򏯻􋿏󐇿􊀏󏸂𔁀𿠀􏀰򯻾𒀯󿧿􌀰𯸃􏀠🳼𑿯󠄇􍿠񐈃𚁠🿼𑀰𐃾𐀐𐀁𐿠🸀𑀯󠈀􏀿􏼁𐿰񐄂𓿟􏼀𒀟􀘁􎁀𯸁𐀟󐈆𒀏􀘀􎀠𐇿􍀟󯠁􍾯󠏸􍿰𯳿􃺀򐓺􎿠񟘛𣺟񯰅𥀏󰧴𡃰򠐁𑻰򀬏𒂐񀋺𗽿󯻾􅾠񰼏􅿠󀄀􆿿󟃰􎿒񭳾􀄮񐫺􅁱𮓡􄽽󰓳􅼿񠴐󱄀󮯽􃼎󯷸𒼏󯷷􌾿󞣵󱽿󮿷􌻀񰘌𛹰􀟶󹿟󟴊🻐򿐓􉁀󑰓𖽽򾬖𑉎򟣸𐀑񠛬󺆐򠓬𜁐󐟺􂀽󠟶𘼰𱈒􌃟󰬃𞽾򰯹𢀯񀈢􍀠𰐁􍼰𿰀􎀯򰄉𓽰𠈆𔾯󏻸𑁀򟿸𒿰򯷷􌀀񟰁𢿰閷􁁀񿷰􈀏󀗼􋀟󐈈𖀿󯓼􎂀񡋬𣾐񟛼𒁱򀋿𕿰񠐛󿁰󟨅􏀠񁀈𣁎򯰇𒽑򱀊􅿠񠀀𕂢򟯽𕿠񐇸􋼯󰌂􉿀𰄀􍀀񏸂𑀏􏼃𐀐𠌄𓿠𰏼􏀟􀃾𒀏󰌂𔾠𠃾𑁀񀟿𕀏򠄁𒂟󰈃􏀠𐈁􎀐𠏾𒀀𐇼𒀯󰛿𑿰𠃾􍀀𐐄𐀀򏴁刟􀀃􏿠򀐇􉀠𯸂𔂀򐄆𑾰𰄆𜿯􀌀𑀀𰔃􎿠񟬃𓀀🼃𑀀𠄀􏀐񠀂𑁟󿤁𒀰𠃾􎀀𠣿𐿯󰀀􏀠刃𔂐𰄁𐿿􀀄􋿀𠄁􎀟򰋾𐀠🿽𑁯􀋺􎁐񏫿𐁏􏼂𐿿󐌁􏀿򿬀𒾯򿴉􊿰򀃾􋀠𿳻􅾏󐋼􉿿􀄀􏀠񐇺𗾰񿯽􌁏󯬁𕿏󿫾𗁿󯬀𙀿􏷻􏾀򐏹𗽰𠄃􀾟󰠀𓀀🴃𗿿񾬂􄿐򟸂𗀠𿼁𒿀𿰉𘿰򠋾𕿐񯳳𑽟􎬎𖄿󀐈𥀀򏻴󸁱񑇸𘾏򯈆􏺏򀈋𞾠𑃾𘽾𮳩􆿾󠈃𒀠񿔁𖿠񏛺𔾰򲇴𛇐🷾𓁯󟷼𕿐񀌁𓀀𿷷𓁀񿸆􌿿󰜇􋾐𰄃􋀿􀄁𑾠񯴂𐀟􏸂𕀀𐄅𒀿󯜅􏾿初𗀐򠔖𡿑𐤌𚾠򰬏𖿎󰘃𠃠񞏺􎂐𑜇􃾱򰟹𘂀򐬌𡂟񱇸𡿟󰛺󾃠𐗲𡀰򟤊𢇀𐴀𑿰򠄂􋀿󰏼𒾟򑃹􍃯򠃺􎽯򰃺𓼿򠇱𜿏󿣿􎀠𠤄𛂏񿜅𐼰񁨅𢿐🬐􁽱񿿵𗀟切𥁏𐓸󾁱񀏵𗀒񐘂􆽟󿈌􏸰𿫺𝃰𜰖𖀯򟳺􎿰𐣤𕿏򏋫􌁑􀈓𓿟򒘇𓽁񿰤􁃰􏌔𣾠񟧾􊉟󰘀𶆠񿷯󿿀󑓲𙾰񀨊𜂮񁜮𞻠򁋻𓿐󮟪𗽱񿟹𧽯𱬄􉼠򏸄󶄑򁻩𯃀򾛫𓄯󜰎𣀱񐼟󦈰􌟤󽼃򯱜􅂞󡏳󯻐򲐨󻿀񁏧򣆄􎌝􊊿󿰘򳌳󰈁𯋲𐴌􉅞񩘜𐻯󼌴󺹄񽤓􇌯񾐋􆅮􏐦􅲟򾟨󷼢񻗊󩀯򁫯񀄀򟫎󂆝򟋫𕑑򲣘𦀽񳳚􄶬񯫠𦶀򯜨𚆀񑨖􋍭񏰇𡅲񿀅􍵍񑻱𗸯𿠀𣄰𾟽􍀱񡛴𗆁񾠐𒽱󞷻𡽿񱟵􋻱󯄡󷀑󮬒󗆓񐫼𑿠񏠅􅀏񠌁𑼿󰏿􈽰򀌄􎼿򯼅𐀯󟿹􏃰񿛸𑁿񐜎𓁏􎻼𔾿📸𐾿􏛻𞻿񠷹刁􀀂𙁀󿠏𐀯򟤅􏂰𠏻􇂠𿿺𑀿򐧸𓿐󰀎𖾯򿼆𐃑򠰂𕂿򐄅𒅟򿨄𑿿􏿸􇾐􏰉􎽀𐇼𐀟󰀁𐿿󠇿𐿰񐀂􎿿󿳼𑿰𠃿􎿠𰌃􎿰🼂𑀠񀈃𒾐𠋿𔿰𐋿𐿐𠗿􏁏初𐀀𿤁𑿠񯸀􏿐𐃻􎁀𠌀􏿟󯴀􎀐𯿼𐀰򀟿𐀟󰋿𙁀𰠂􊀠𰈈𓿠𰄀􌀠򯼂𒀠񏸀𑀀𐈀𒀀񏸀􏁐𐄁𒿏񰈀𒀯􏻿𒿰񐀁􍿰𐇿𒀐𿸄𔁀𠐂􎿿󰃺􋀀𰃿𒿟󿼁􏀯􏰀𑿠񏳼𐀟󯸁𒾯􏼃􋿀𐀁􏿯󰃾􎿯刚􏁐刃􏿰𯻷􍾠񏳻𓁀𰏾𐿰餩􋁏󿴁𐿿􀌂􋀟刕𖿯󿠌𒀀𐛼􊀐😂􎀯򿳹􎿠񐄅􎁟󐔅􌿎󏳸𑁠🰅𒁿󰄁􋁏򀐁𙀯򰈇􊀠🬈􍀏󑄁𕀐𐨒􌃀񠇯𐄿󟣽􉿏񐏾󻁏򠈙𛾐򿬏􌷮𿣹𐹰򀃷𕾏񯰋􋽿򮿾𐂠𐻾𦀯󠀁𕿟󟨁􍀠񟴅􎀯򿜃𒀿􀇿𒀐񐗾􌀀񰏾􎀀𠈂􍀿􀈃􍀏󯼅𓿰𐟾𔿯򰋻􌿰񐄂𑅀𡄍􌆟󰐅􍂀􀄁􌹏򰴓𐀮򟤄𞿱񯳸􆆀򯸄𗂐򯼜𜃠󯸖𙿏򠇺𖿰򮤌𓅯񰈉𣿰󿗽􆃐񏬀𖼯󏫿􌻰󟓼𣿐🟹􅿰𯼆􅽰񠄋􉂿初𒀠񐼈𙿏򠓽􄀡􀌘𐀏񱇵􂃞򿘀𒽀򀠝𚾿򁏲𓿠򾼒𘅠𠐇􈀮󀼁󤃏󀄋𩿬򐤅𠅟񯈀𚿰󝴑𘽟򯫷􊊰񁨁𘽢𐄏􎾏񯠈𐄏񡠒􌽠򰓥🂠򰬰🀐򿛮􋃠񯓳󻁱𰬏𚹠񢸥𓿰򯜏􉉎񰨝􍆐񾨃􈾡򏼁󱀎󢏦􈁱򏨨𧇿򮀄𚄾􁓵𐇠󀯅􎅮𯏮󬁒𢓻𑁠򾇝𑿁񒤕􏁲񟮋񆘏󂧵𵄱𰢜񛊏𯘑񔊐񑸈􏱭󰼁󮀰񒳚󩏭񲓦𚺍򓻸𜹒񯘒󯺿򠬈󵁻򮌀󥻑󀨉􏿯󽦔􍻯򱌆𸇮󎟹󼺯󮨀󾬠𝀘󱃟󯼄🆲𰟬𰺿񰈎👿𩒖󞽑󐘥󽇯񯀑𠀝󟘛𹅐𰴈𨆠󰿼󿈎󏀒􀂁񏨻􈅏󰿥󲸟󐦷𞈁򿰅𑁟󿻹􊼿󐇾􇾰𯿷𒁐𐐀􁿯󠌂𑿠𿤄𜿿󟘂𕾀񠴆𓾿🼅􎾏򯔁􊀟򿼋󽾰󎼂􏿯󐠊𕃏򠯾𗿯󐔁𖁐񯬌𔀠񏌂𓼐򰈆𙃰𰰀􍿐񏿺🆑𠀎𔾀𠀀🽐򀐀𑀀𯯯􃅏򐟹𑿰񟸂𐿟󠀁􏿠🼀􏀰񐧾􏀏󟰂􏀟󿼁􏀰񐓿𑀏󰀃𓀰𐓿􌀠𰈆𐀐񏼁􍀐񟻿􎿿􀇾􎁏󠌁􍀯󀋾􎿐𯻽𓁀񰃾􏾿􀋾𑿿􏻿𔁰񿰀𑿿􀐇𔀠񰇻𓀐񐨅𐀰𠃼𒁏􀃿𑿠񀀀𐀐𰄄𑀠𠃿𓿠𐈃􌾠𠀁􏿯󿼁𑁐𠇼􏀐񟸂𑀟󀘆𔀠𰋾􎿠🣻𑀐𯼂􎿟󰀃𒿿􀀁𐁏􏨀𑿯󀌂􌀟􀃿􏀀𰄂𐀐𯻽􌀟􏼀𔀀刃􎀯󏫻􊀯󟰃𓀠񿸂􎀏󠓷𖿟󠐁𑿰񐏼𐾐🸈􎾯󠨁􏿯􀃹𒀟񰓻𖿿󯧽􍀐𠐀𒿀񠗻􎹯󟛽𖿀𐜁𔁐񐃸𓾀浩𓁐񐓾𐁀𠬁𒽱񟸄􎁐򁧼𖿠򯻿𢿠𐬂􅽏󿟫𖁀񡼄𑃏󐸐󴹯򟫻󵁯󏸊𓿠𰬃􂾟񟗾𥾐𪈎𓿿􀌅􏿯򰏽𑀰𐛽𑿟򐈀𓿰刁𑁐񟳽𐁐񏳾𑀠𠏻𑀐𰋿􏿐𐜂􎀀򏼂􌾐񿯺􍀀𐘆𛁱񠟿𥀐񰷼𚄰񰈅󴾐𡘋􎼿񿨋𙄯򀛻𱃠񰐊𚁠󒌁𖄯􁀊􍿟󿔏𑂞򑀃𮹑񡀁𛆟񏻿𦁿󿴃􃾯񰧵􆅯򏐠🾿񿻵𐃟򠛷􅃿󱃽𗻟􏰆􋆏􀔍􋽠񠇳𗈰񱸁􍀑񏃷𰹿󐬂􄂿󢔎􋾀򝫸🁾󰘚񈽀󠔗􆽑񿛗𠽀񑈖𚶰󑀋𗻏񯠁𭁼򡄍󸾏񟃹𸾁򀟾􊅯񀳴𝼿𰔍𙻢򢤁􄿏󞘛𚅏󴄧􎂟񡏩𬇮󰯸􍄁𠤔󶄃󒋱􍃯򰼟𮵰񒏰𝁮򡋹􀊀󯳳𒺰󽐋𒂯󃤛𪹟󡠀𘶠􀰈񃂏򼐂􇸐򎣼𿇔􏏳􎾞򍷚𕀁󯤖𠇐󋼶񛂢􏀢𰿱񻘨񖿮񑴼񂆏򱓼󛸠𰟮𔁲󍳟𯲱񎈺󹺀󿌁𓃰𿛘󷂡򁃬𐬞򎏶󺋰񁠀𐀞𨼎󭻑𱴠𮾏􂋼󹂟򀓗󍼼򃊛􉱿񡓭􈼡񎼚󩂐򞬗𪼀򿪴󢄞󌛤􂾒񮔑𭲂򑄺𦾾🸎􏽂󀿬𕼐𬌮󿃏󚤆𖀲򿃾񌂀񛿭𦹿񰀉𓻿󟴂􌁀򿫸􉁟󟟶𔀠񏼂􍀐򏣷𙽿󟨒􋿟򏬄􍂰󰷷𓼟񀓽􄽟򰗴𘿿󠋲􄂯񿻻􊿐𰯽𓾐񰀁𕾟􀓾𖁟󀀂􍹿𰀁􂀰󏤄𗃐񐌁􇼿򟸆𠂰񐈂󺻐򠔌􆁐󟔉𖾿󯣵𣼠󏧹􍀰𐀀􍿯󰀀􏿰𐀀𔀀񟴀􋿏􀋿𑿿󠈀𔀠񏻿􎿿􀔀𓀐𰏸􍀠𐌀𒁏󠏾𐀿򿬀𓀀񏿼𓿠𯻽𔿀񀃾􍿯󰄄𑀯􏿽􋀀🸁𐿠𯼆𓁯􀃿􍿰񐘄𑁀頋𑀀񰀂𔿰𿰁𖿏󠀆𑿰𐀀𒀏􀄁𒀐𰈁􏿰𐄀􉿰🸁𑀏󰄁𑀰𐃽𑀯󰃿𐿐񀔅𐀯󿬀𑀟󟼃􎀰𠇼𐿀🻿􏿀𐃿𔿠𐄁𑿏􀓼𒿰𯴀􍀐𐄂􎀏󯻿𑀿􀄄𔀏刟𒾟򯻺𑿏󐌁𐁏󐏿𒾰你􋿠𐈀􍀀񟸂􊀿􀟾􌿰󠀀𑁏򯻾𒽰𿼀􌿟򀃿𕿠񀄃􋁀񯳽󷾟򀌄􍿰񿬆􋀐𿴄􆀟򏴋𕀀񿤁􌽐򯨀􉃐𰈃􌂁𯜊􏀿󟰍􉿐򎯼􀀰𾐎𐂂𐓽𛾀񰫪󻼯򟳮􎀏󀃹􄿰󯷴𐽯񟨒𘁐񀠃􈿯􀋿􍽠񯸄𔾠񯴁􍽰𰄁􎿿􀌁𕁀𠈄𗀯򿸀𒀐䬳􏀰񯷾􏀐򐏾𓁐𠓿􇂟򯫻􊿠𰀊𐂐󟜒𒄰򿰄𙀀񐃟􂿑񀇿󯾐󐘅𡺐𯘢𗽿򐜇𒾒󀰔𛾡𿤆􆼮󠀁􊹀󀤦􁁰𱋿𲼯򯠑𑿡𠔇􏄿󯿫𖁐򐧽􊿎󟔀󾻀𠈀𘂠񐄎𝀏󐄃𖅁񐈁􅾯򯘂𓽠󟷿𑁿񿤈􍃰𐀉𐿁񰓹𘿏🬕𒁰򰨧􊽰򿇲􄊏𭴒𐀠񡄌󩄂𰫺􄽐񟼈𩸀𿧸􇀟􀛻𚄰𰗷𡽱𼸃􃂿𠜃󳄡󏓺𑽎򂌐𙀲󱰉𨷾򭨓𦸏🄅𔆑󀿵𚔢򯛹𘾰𿴳󰁱󟐂􃽠󞃥𣁏򞻱󹈉󏔔𨸤󁘖􀾱𱓺󧁃𐰝𒍟𯋒󽈽򐥂𶍡󐬇󕲂򡃢񁻬󰬗𴾽򞕐󹁱󣨒𭂩􃁉𱀔򓤺􄇿򾎾󎁀𞴀𑂞򠼢𭿡󐈛󆺀򁆵󹃯󚠈𩶿񽼐󭦪󝛀𒓏񼟤𑩩򓼻􋽲𞌟󩴭􍛒𧻟󠓾񝁮󞔮󱺐");
static const Tensor<64,32> layer1(U"𶇂񫹚𸌃󥯤󍏗򈌮񎢈𙤼󁛈󓶡򩇣󭚍󹏐򷽤񍨽񞚽򿨵񣸪񤐋󷲫𘏥𔁯񌉡񀊼󥧨􋷫񌄋󶄉򓯉򴧬󌓉󱢾󛱳󛸿򰠻󂥞򶏣򰚂񎆛񷘾𾻪򋮬𯐣󰯨𩏝򶎕񍢨󢾾󕧂𛺆𬤃󨜱󶎠󖫽񊄃󁸻򭛯򓩒񰀃󇱏𘎷󀬖񋓾󀜻󎏠񓮴񏂣󄡯🎶򮨢񋷝󿬺򿩬􃪂񰈓󀌄𹎰񚥊񋃻𜰺򳬁𓬶񳅃󏩭𩎸򦛫񊎷򐀻󞧃𓭣󚺓򲺝𲎻񅌫񋈭򎰺񼘽񃨰񀀣󎘵󖎥񏿜񊒵𞷳󣽨𮃈񆖁򨄆𨀒񮾫𖯣񞫕𘶑𑷥𥗴𳔜𦆵򿘲𸶞񾻼𩶍󛿰񆋺󣴇𕑕󫿼񟖓򬻵􄇏򳀼򿿲𶯾󻼀󓷻򿹇􍪺𔅵𑧄񕸥򰀫󴠞􄁙񞉬򠹠𸚳񿸥􎰃򐬉򪹫󹧰񱁁󯭿𵾋񹸷􊟳󌀁񣈻򽏐𓄡󂨋󮎛􍳖𬑒򰇛󐈴񯠁񉄍񍗼􄉟񲄇󩰑񽉖󑊣򎗹񁽑񟌣𕾓򃿱󯎄򒨴𹏀񍛮򾍞񅠢󢃘𠯲𳄤򬼀􎁮񡺬󄖙򽠓􌟿򞘰𨀠󄏦򂉞񁬕񄌋󘧈񂪟𱯱􃱞򀈤񍊑򏜍񋔱񭘳󒁝󊷁󫸭򊔣󖮿󑼒񃒢򐌼񢁣󣓆񞯔𭨐󨿍򓜥𯄯򝀾𯆀򋸨𖬟򶫣𷼝򳴦񐐬򰋅񦿜񾵎􍽬󼹈󼀌𽐂􃰺𮼴𳉁򄩃󳼃񌚩𮘐󑇈􃴐󅔗𼯯􃜟񆲞􂸈𻓆󑈣􆄓𸥋𖻁񂑺񞾑񌻣򼑜􁃂󾇥񟠠󸃡񯸭􊁡󣣿𩌸򞌝񂔀򄠘󱇿𡹥𯲻𩝎𱯴􂤱𴒎􁏻󱂙󽬇񑁁򒈝􅺑򒥯𞎀򮈇񍮐􁦥𝋐񅋱𸱔򛉋񜒡񿧥􂸙󙅓𒁖󚐐𥐥񲵿󤢣񮣏񐉰󐖾󵉄󍻈󪒀񳐻򉄂𪘑񉙭𯸇񿭪򎂿𭎲򾭄񂊄񏼘󗷾􅵿𦁧𽔦󉁄񓁊񂂝񲴖𓹟󥪹󑅢񲧇񛂞𔳨󨳱򴓫񷲢򐋙󺪬򏻊󶽍󾣿􈈁󔢸􉫾򳜝󽉏򃹈󯿙􀗠𛾃𠿆󟄋򊐯򹏶􏄔􏙟񮮩𭀝􄸖񃋼󲘵􀯮􄘀򼭌󮿯󕲙񅉬𣅟񤃻󔪮򔬣𲏙󥋞󺡖򁔒󢉡𠴫𬷌󒟗𬁻󑇞𔀯򁭠񲻵󎨧񎇔𣂯󀪄􏋒򑠓񪔹􇼓񦔽񈇂򆊐􎳋򝃯񑈏򒍳񔎯𲛳񊰠򮍟󞫢񩟉𾈠󏈕񅼀𡲋𓘄򀰠𦍖𞗝򑼰򙳅򻈢󻧙򛌧𿘺􎕵𺇨𳏻򯨁𯺑񟷿󌉛񽒉󜪬񄦈󟆡񂁴󽃃򞝚󭴢򔬛𜠚􍻷􍁯󍹒󗎀񅀂􏛐󨄪񔳢򏛺𨖂򑼔󟅾󛶹𲲈𠀎𞵚𚈒񛀭󲯠𩻀򠀿🈎󑴓􋆀񟍁񒗢𳈿񜉭򽀗􅷟􌔑󉾚󅿨񮈁𱌾𐏜򻷟𥓃􄵿𖊙𿇫񐆳𽸊󳓡𞸬󒼆🻴񉏁󼘹񎂲𲍖񌺱􃝿񤹪󤻲𔨙󍗾򑆎񰡂񊁽򱈥󨦽򋷐񊚳򵨂𱱿󭷐󨎢𭯴񖄯󢮚񩟳񱘢𘗑󾑋񰍰񒐎񗅭򃴊򮌌򽸇􆋯󂷼𻊏𞍚𣅯񎷍󴖡񏾮􀶑򀘕󮲯󽫎𼃰񓏔󜿯񟛓󌁲򵈂󢻥𖅿𯉼𴘪𒼤󗿔󷭹򒔧𪳰𽪠𥴂񎣺􀋷󪟓􌒞󾳽𥈓񲇸󬴯󭃠𦫿񌹁󟬣󣕐󾽬񰭺󳻛񓜗𾻏򤃯󔺻񄏶󛢰򊣹𐩱𻬭񣉅򂤝󘙩񬹟𩲍𡯶𶱿𰴃񑑲𜫤􉊑򛏊𝀳𮷹𨾜𲯀񒒽򁠾𴏫󠴔🔺󈝶񠲙򚠑𫳊򫋝𲐟󒤥󌱫񮼖񆏽򣌠𱫴򁼒񌻾򻄦𿘢򏏨𱆮𭴘􇉵񰄛𘱟􂸘󀍔𞽋򼖀񢏹󿊯󳔍񇵎񟜮𲃍󞹊󻫞񻼲󦈓򁎻󛏢򃳿𩂬𲏽󖘽󛄕󗄹󯬏􀒽󦰂󞮡񑠖𘾜􎧂􀍠🾩𓃢󴼾󿨔򓵠􂈎򃻓󮎿󚘬񄑔𡘏𦺵񃇅񏂼񀢰󯾙񋭂𸐢󰭊𦃀󮻼󲆃򵃼𠃃󯶺򶇑🣒󈓊󻪿񀏆񎏺񁇂񼺕􈒡𳵗񤌬􃄆󞼫񂣻󫪋𢊧򷻌񑝻𩓭񳭙􏇟񝂇񞑒𦟕񗺽󄣟򫳜󑛗𪶀󏂁򏌴𰻐𠞫󯙥󶄠𰜢񊉄𦂲𢄲񞊱򩴙𞺚󣰃󤉫􀴱󇿣󑋁񰤅󖌬𾜶󙴢𮛱򑂻񁆆𴯭򍄹𶈟𶌠󰑃򝾖񄆃򣙃􌶂񐼖𝄾󹚪󚎪񾌞󀗂󲨊𥹅󍄋𸲳񰍴򏁁󰼽򈃏󢔯󵲿𲶻𷈣􂅚𽳰򤥦񏌪򝦦񥄵񝻝𾃒񐶯󋴡񎇁򵂍񀋌􊄾򯴮񥊿򒃣񙇁𿎯𓩫𮓤򭂨󁋡󃆱񎀩󯳖񿳻𑐑򡦁󾓻򽄍񨉮򍸴񔗗􂇮𢹒􏛹󖨭󩷬񍭰񔑨󲇚򑇘𪉻􀳧󝶄򑰶􈯦򊳴𦾨𡆹򜗁򫋮􁕏񡬐󻾕񋯹𼌿򑘽񝐰𿐇󶁑򿵝󻐭𼹟󈅸󻜢𛟵񬄣󎀯􏨘𖇏񼘏􈹭𿼤𱎠𒏯􆼃󰣱𑕼񲔺񩿐𺳽󋽏󲫝𸿭򮓔񖅮򟬤󗆵򀖩󥼭󤨶񪺍󾃊񆂱󢈒󳲭󳘄󿁑𱧐🆁񭜨𝍍񘇁񙬫󝇰􃻰񐰪􍽎􍣲𦬰𞳻𤰳򂸠󲔰򤆥󱹒󞝒񧀑𝯡󒄚𘠰󰅁񝌩🆀󶠚󱲬񠰧򋟿󭬰񄄡񻔄􄁯𯴊󺎼񎄭𜸮񰼧󹅿򻆥􊳷􂐴󋀎𤄀񙈏𖠡󩻽󠐫󸭬򣷡𛄳𡪽󮺡񣊨󼪣򽰟𘏀󝜮𨅐򠗽񽲯񎮠􄹍򝥺󭂾򎣷𲚁󣈣򋂀񚴀");
static const Tensor<32,24> layer2(U"򿱏񫴧򧺳󯛒󑯛󞵶񍏶񱒼󘴠𳵶򷘫󿇧󍏞𙹜񌦫񽢽𮤀𫸨򆏣󯚁󱯇򯏄񍢄򚘼򎟩񓶊󗀓󼂰񑏭󟼠󍀚𵐾򅍏񃮇򬾳󗎙𼏪񨰈󎰤񐄻𞄪󓩚𻫣򿮰󈎡󳣕񊈎񾬺􈆮􃩙񨬣򾯱󣎡𨓕񊰣񜨺𿞝񣨀󎱓򱯍󳎩󩺽񊢞򞐺񗑀𳬣񵽣򳍝𐎲񃋷񊜶񞠺󎌺񳩳񗭃򾡠󃎦󿪩򙪲𮰢𯱾󑫪󐊰񠓐𳑪󫋐𙂶򓨰񗋧򂴜􈙤򚩣𹍓𧃫󨂀󥗚񐣫󨇤𞼘𩱃𺉌󜤐􃜅񔌕󢠝񊓰񛭽𾭞𘡙􌼻􌆹񯿶񉎲򼻣󏏻񰦤󔿫򕗀򝯋񜌩􂒶򕜛𽈰򮥥𰸬񷗻󳰅񻰠󏟲󒐨󵏱񳱅󪳛񾏳򱲨𠻦󡅖򌋗𚑇󂱰􏺊񟛺𞷲򔱐󬺓󕴑񍬬򝍋񧷫񽰋񐻽򍍿􀗨񽇻񓊯򁅗􎭙򴬅򱆤𱨈񇑿򞣦𛬉񃞐𢑭󡅨󳰋򻩏񼕦񉲁𮞵󵷓񍂥𶰑񛂢񣈃󟾣󱽃𺹣񄸍񊾿񾤋󃬾񙊽񪵯􆮴򽬂򋪒𜯨򪇠𙒈򡜳𰨮򓑒󻇛􁞪󐝠򂁬􇐎𚶷󗙟񓛊󐂓󾨒󓄙󡭀󕬒󝱀󯼋򮯐򺸪𪟾𭲠򯣻󞎘򌽘󌟳񕅉򼈻򷼚񢘫󴞜򅳺񭀆󊀴󢖬􇁱񯘃򙳲񮻝񇾝𭪷󑑭󞌸󮄢򔞝􆠐򈄛򙺁񝡂񤈩򏭆񌱩򊝌򯶤񝐺񈮭񽓅𲏽򌒁𺬼𫛨򸼫񉳓󦀙񚰩򲬉񊘄򬌛򱇦𴙓򄠻򎙺󓣾񿉒򒯾󉏱򄁴񐎡򽗺󂎽򯔿񒏠񬋐򁨻𱋰𸿟򵝛񨏘𹽊󇮤󦄍󨼧􇼢𚀌󟌍󝑥𓖈򂯮򭊙񨭂񥃞򶢰𑴩󰇦򎧼񉁻𳱮񂌴󏴡󦼥𔀁󣭩󻷌𰄬󮍁񲱾𮽊񋛸𮘉󇬗񞷶𵆮񀊮𮼢𚴨򽟰򗆩񭻾񉙂󎟦󊿲񇿒󽱔򸀪𭲟򼉓򓞝󞓛󽅘𮟰𣠤󥒢񟄧􋀵󆶰񜞩򊃝𱀢񈆼𡴊񒎧񄑢񥤘𼂇􀙵񞚖񆅅󙑂𗄧𴹷🋸񃇘𡑈񉆵𻴹򏐴񉆼󧬦򋬱󉖤𭹟󎼱󓈭񯎫󯄎􄰀򾢎񊼚󵆻󮠝򢁣𛻛򜈇󴌎󆫡󅟸𯋟􇓏񰟘񀅫򮀞𐈥񑌍");

inline void estimate(const float*x,float*y){
    alignas(32) float a[64],b[32];
    layer0.run<false>(x,a);activation235(a,64);
    layer1.run<false>(a,b);activation235(b,32);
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
    float margin=0.0650000f,prior=0.4500000f,retention=0.5200000f;int gate=11,fixed=0;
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
    if(l.n<2)return winner;
    alignas(32)float original[320]{};l.input(s,p,0,original);Phase629 phase(original,fixed);
    float base=forecast631(original,phase);
    int risk=0,urgent=0;
    for(int n=224;n<256;n+=8)risk+=(original[n]<.5f||original[n+6]>0);
    bool fragile=risk||b.ball.full<0.||(s.left<=64&&(b.ball.full<22.||b.slack<18.||b.gap< -45.));
    int slack=s.left-b.ball.t-flight(b.ball.q);
    for(int n=256;n<320;n+=16)urgent+=original[n+2]<.5f;
    bool dry=slack<13||(s.left<=48&&urgent>=3);
    int best=winner;float high=margin;
    for(int i=1;i<l.n;i++){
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
inline void input(const Frame&s,const Pool&p,int j,int id,float*x){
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
        auto a=arc::calculate82(s,r,v.action,track,mode,budget,&leaf,true);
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
}

namespace method686 {
static const Tensor<176,80> layer0(U"񜜯񫽜𒬳􀩥񃏫񵉎񐇂𻆾񮴑󋾬򫤳󞀎󯯦񫐧󐷮񱓀񺂤񜁒񙴳󹿵򊏱񤮛񏇞𒈿󒄢𻽂󒨛􁮋󳯵󷉍󐹡򧆿򭭹𛼷򢿓󵬈񴏱򘥨񏴳򡮾𴲼򓻫󽤓􃚀𧰀󦂮󏔃𓛀󇣘򋼔󞾻􀩇󜏼򞪖󎥇񛼿󚞛󻿶􃽣󪌜񒏷󟪑󎿃񏚾񣭁󌁆񥭻􀾟𨯷󯱬񏜩󼰿򝅎񋾣🡋􌤀𙯲򥷍󏏦򬲿򾞕񻼁󵲣󼟉񳯾󱰦󐈘𽦿񟷿򋽑򻻫󵂢𪯍򢉖񏀣񾦾񷧘𳼣򨌃􌠜񬯚򭒂񏿓񪢿򞃾򣿴𷴫􅆭𑰁񙓶󏇎򏦾򌵗򻴫񍓫􇏢񾏭󞏗󍛎𧿀򌺚𳾼󽠋􉠥򝯷򸦡񏊮񡌿𿐠𓰲񾄳󚕓󧎵󥄑񌗭󝰻񨌯󳮳󀹃󃃢󰎴񚧁񋭳𒼼񠁱򃲭򾾳󉠙󋎼򍉛񌜮󟄻􆘫򳯺񿅃󝕍󟎸򘇂񋞘󰰼󣝎󓭂󆀳󐽿𤏃񰜇񌑝񺐻񵀎񃭈񩆳󚨻󣎼𮜑񌈚󯼻񦱑𳱬􂇓󗓺𬏁󯷸񋼌򱼼󅍲󳲁򆍣󕻦􉎾🸃񌮱򀐼𷜏񃯈󶽃󎨨󼎸𶪰񋒂󑰼񜭻󃬳򄰓󅏛󵎲򔃨񋸧􁌼𵀍񃭆򀾓󃹩𥏀򍈁񌘉󁀼򘌰򣲷򳵣󄷡􀎲򵺍񋅡􂀼􋢟󣮺𵭳󈭳󬎶񑤃񌑙򜐻󪶰󓲬𪷣󁌰󦎷򡰒񌳷񋀻񇀛򓮎񐃓󚤵򮎵񁳝񋌣򂼼𦕲𣲄󼀳󚸨򽎸𹊐񋼑񮨻􎶁񾈌𣼑񮌖񌿱󬰡𠶲򡓷𔾐𿋔󺆐򏈚􏹌􁘌𗷑񿷪󻇭󾘢𦵂񰸒􊃢󡏨􇄃󲋵􅭿🴤󍻟򒄷󷃡􁸜𜄝󴄞𗆀󁤣􏁠򐠅򹀐󐈢𨹂𡄝𲄀򲘅􏧰򰜒󍅠򐣯𳇿򢼤𣽯񞘃􈽑񿸀󳂿򽠈󨼜􃬘󾅭򡼇🄰򱏍𲿯󑃸􉆲󟿩􏆁񣤀􎺼􎻻󁇑󑬑􇁟𾇵󣄁񠲶󤄰񟈁󦻢򮋹𕃾񏏷󇹠𑏯􅃰𲃞𓃼񎇳󰸋񭳹𣄼󀳟𯄎򐪛󘹮󏧬𜀄󭌬𪇽򿋮𲄂󑨏𦹮󐿰𙇏𿏽􅁟򎳮𦂲񀘑𰆟􁗸𝅯񿫾𨃒󰋝𡇍򒀓􍄠󟼚𩊠𞔉𓏑񯄎􋅒󎸫𰂁򱫽􇄠𭟟􌻐𭤄􍂑󁘇🁟򎐊􂺰񿸍𝿐𯸏𒿀񠇾𚻯򯰉𐀁𠏿𗅯🇾𜾠󯴄􁀑򐃼𞽐򞇴󰵮󰔃󲀟󠠷🁮𰀍𐾎򂏾􂺱񝸉􇀠􏨇𞄠𞻹󽹿󰷸🂏򯈖􈁟򀄁𐾿򯰍𕀀񯘐𖁯򐘂􈿠񐳸󸾠򰧸𜂐򰛼󲹐򯧺􃁐򠼪𣃯󀈈􈄎𰬋󻷒󏘢󛎡𒜯𨮮񰔓򏅀񄫏𓋎񒈖󢸤😰𩇀񌼈𛳑􄰒𝊡񶸿𰲺󡐯񰾝𳗣𨼤񱇽񉺄𝐄󦒂𓋍򁇨􎝁𘯥󯃕𛹂񏗸󿇽󲨕􏽐𰀉𞽰򾳷􈼱𾌠󸻿񀼚𞅠񢛵𖄯𞴬𛺁񐠓󳾏𰫡󱁐񲫸𐻟񑳶𓷏󝸅􂷐𒈆􀄟􀧵􄁾󠰘􎾁򀟽𝾀𡈅􍼐𐇹􈂰􏘇󻂏𠌚󼺐󠋼𫿯򐟥􍂡񟇼𣾰󡔕𒃯񀌄𐽟󀀏𭹢򏜅𘆞򿈍󺀮󠔧𪽀򑬉􊃁񀜔𪾡򒬢𜶐𜠉󱸠򐔧󡆭󱛼𾄠󡬯𘾞񢧇􂄎󜀭𡹲󑐡𓌞󌌏󘴎򯌈􃋿𡀌𨂮񃃝􇽍񎈃𘌏򒌚𜿟񒗽𓼲񠨅󱿳𯫛󾼽񰬶񌀰󂫴𢇎򼐍𤹐񾿑󼂡򱨂􄵏󯤍𒆀񯄋𻶯𫜌𣋞򰿴􀿾󱫵𠇔򡣪􏈽񾜤𘈏𿜉񄻃񒜂󜉃󁔹𛀿􀇫󳾱򯘅𝽁񞸛𑁠񐟾􉾁񏘄𬴝񢇥󳀀򑧹􄂎󰏏􀇏񑐊𪾯𽨆󾸲🬘𝾟􁧻𛴡򠀄𦾾󎫓𡈑򟧪󥃏𣻷􊼎󯈌􎻰󲏲𡿰񠐃𒿾򠬊󦂁񯻢󱆿𯏭􍃰񯰊𜀑𞤘󵻲񡔊󯅰񢫸􇃏𱇳𒂎򾣬􋈐􀬂􂾐򞜀􄻡𿼈􏺱񟳝􏾟񮯽􂽠񏫻􈀏񰈇󼿾󐻷􌾏򰌕𛃑񠨈𞿯󞸏􌾰𯀌􀀀򁗷𒂯񐷲𔿎􀣳􈅟򀻲𓁠򟫶􅁿󯜂𑀯򠃽𓿑𰠋􋿠𰗳􄽟󑋹􎾰𱀅􀁏򰿾􁃿򀛬󾽐򿛷􏽏򯣰𒂰򮴁𞾟󑠍􉅀񡈂􄽏󟤑𚸠󀓿𛃎񏇾􃃏𿸧􄿡𰧼􂁡񾼐􋃁🷵󷼯򿟵󴁀󀠛􄿾򑧥󺼀𰌚𔂐񠰀𗂐򟌌􆂠🨉𐿀𽨋𗁟򁗫􇄟񰋹􏈏񡣥􆂯򟯧𙀎𿗮􂃏򰬀𠿑񡘇𖀰򟴓􋻏󟿱𕂠񰧴𱿠򯻵𔀰󐳮􈂐򿀁􏁐󎰁𑂏󟓻􀀠󐌇󾈟򠨍􃽰񞼄󺿿񰌅󾼁𿇷􋃑򐘆󷿾򟇭𚹭󐗬𕁟󏗿󼀯򿤉󷀟𠔇󫁯򀟴󺾠񐸔􊂡񰠗𥀏򟏹𔃟񞜎􍾰񎇿𧅟󱋮􈿟򰋬􁁏󿣯􀺰󟟸􍁿򏟹𜽰񏿻𗀱򟃾𙴁𯬧󹽐񒈣􂋒򯯣򵃲𲏏𡹯𡳿󥹀񐇨𐽱󍐄􁻾󡛷􅅠􌐂󎀀𐇕𤾞񓄘𯫍󲛝𻬾򺗳𭇰􁢭𯳁񾌏𠻍󝛢􌿏򯴊𖀀򰼇𖂐񀃽𓂀𐬀𛾯󯓿􉿰񰏽𓀟󠘂􍀟󯳼𐃏򏟴􎂠򐈂𓿐򠇼𔀟􎘃􋀰񠤀􌁀󏼌􍿐󀬉􋀀刖𙾯򠬑𔿠񡛿􉂰򠌌𓀯򠤆𠀏򏃱𑿰󰔏𗄯􏰁􉀯񯿺􏂟񰇽󾿐򯯽𗀿񰰀󿁰󟗾𝼀󠘋𛽀󁀀􁾮򏜇𓀿󿀍𑁐񿴀􎁠򐀄𔿠򀘂􎂐񰫿𑀏󟘀􌿠񿰅􏁯􀀃𔀟󐘇𙁀񏰂𐿰񠟼𔾀񰟹􊿀񯻻􏾟󿴃𓁠󐃾𐀀𰠃􎿐😆􄀐񏯾􍀠񿟷􌽿􀜆𖀐񰫿𒾟򿼉𔽠𿴌􎿠񐤁𐀏񟧾𗿏򮏴􋿀񀰂𑿏򐋳􊼯񀼀𒽯򿠋𖀰񐘂𑽟񿤈𒁰𰰇󨻮򏯣󧃮󼫿󷶀򀋪񛸞𒓤𘽎򁬚𚺏񿔓󳀀𡠜󬁟󐃗𙂒𜳸𼌐𒰠𮅀󏔏𙄟򓘑𯾲򡠊􉲑񱸚􋂀🼇􋁞񮜟𤿱򁘘𐅱􀀍􋽮񰯧𑁯򑬐􌂀򰔗󲻠򟣱􌿠򀄅􅹿󐣪󻾠򎐋󩅀􏰈𓸏􁛺𑶏󑤆𙃯򾧯𗇏򑋂🂿󰄃𗀽򠫺󺻰󠨀🃠򱴆𒾱򯳝󾂐򯌗𛂐󑻱󼿟󠃣󶄐񟧯􎾱𐯷𭼿򲌎󬸮򮛿𙷂𑰁𧸱𒰃𬃐򠿻𝂂󯿴􌺡񎘉􊼭󎸎𞲎􏜴󳅏󃷺𚽂񠐃􇺍𳔔𤄏🋕𬿢񑣮𖼐𮨇𗼝󐔞𙆬󰻼󊽳񼰙􆻱򞠑􏀿󳯹􏃿𬸛𑁠򯟼󫇟𳗹󯅱򢻶񸎷􉅠𚗕񧿰򑸈𢥈񗠗󷅊񎚤񝘑񹫲𔉇򑊊񶜧񶆴򗼡񇌥􀸁𵏷􂈠򑉲񨘵񞒩󶰘򑝮􅝿򑕑󃛵񇏔􁨓󄑕󤠖𡀑񱄓􇂡􎄈𱽯򿟫𳂏򟜦󾽏񯤉񃃿񟼠􊁿𯈔􎼱󐈟􋾁򂟶𑷠𰔑𒻰󾛳𠽡񯌄𖺲񲨱􀾏򿈙𹁿􁤓𒆒񳈄󲻮򀋸𝼀󿳶𡻠񟓦𦾿򟠅𥽐𿷳􃅮򿠌􄃏󠰁􏼐񠳻𐅠򑠌󿷯󱀑􅻏򠀚􇽟񽘈𗀀򠘌􍺡𰻬𖾜󞈈𔂝򐣹󽀏󎔍󺽭𠋳󾼭􀠠𽀁񽻴𐅁񑇆󿁂񯏣𞽰򰓞􎼎񰀔𱻎𑼖󵆞󿀙𛺾􎈌󹄟񆋢􍃝𞘑󭆰𡌩񊈰񟿦󲂟򏀩𗃂򁓫󡇁󾿹􇄾󿘂􂼢𱗴𦷎󂘉𛀠𱈠𫼏󿬋􆈀􁇮󽏟񏬓𰐒󲓥𗀀𯗞𒈂𼫣􏆓𯋟󽃐𡴦󴾝񾯭󿄡󲘔󥭯󙼞𺠞񯂾𘁑򒜨񾃓𘇂񏳼􎁊𠆀򠤼򆐑򺴭󯳐򁽑򭌔𑾜󥀒򅬝񊑹񎫭򑕜򹩉􌎪򢺵󓏈𠵖񡧘򠸘񁒋󙳉𕃱񏫸𒂠򠠀𕁯򀈈􉀏񿇺🁯􏴁𚃏򐔊􋿟񰛿􎂠򐈊􈿠񐄁𞾁񏷶𘾿򯛽𖂯󠷿􍀿򯬍􏽿򰜉𒿟🤄𖂠𐠑􋿏󏻿𛾯򱃸𜀟󀃴𝀠򰄌􎀿􏯾𒀐񿧾􉀿򰛼􍿀𐨄𑁿󠀂􎾑🐂􄽠򯨌𖾀𠌃𘂀򏴀􍾠󠟽𕾠𯘁􍀿𠳿𞃭𮬗󽺍🧻𓁾󞫿𦁽񐳾􆁑𯷯􀁰򀋯𥄏񀏟􅃮񐀀󮽟򲏧𢅾򀌔󰂟󝘊𙄮󄇾􀾀񏇽􄄞󀸊󠆏𱴀􈃏򿜖󨅱𐯥󼄞򀸁󸽡󠃹𪃰򍘜𪉁𜻐􃅏􎼐󼾐󝌋󽃏򿌓󷿡񀗹􅀐𝴌𩴮񁈞𓀟𾃹􎿁񱤟𓸮񎠴󽼪񒔩𑼽򾴏񂊒􎽿񂪢𣤂󱈍򤷞񌾠򟌛񒊎򌯰𞟷􉜛𐶞򉹿󜰌𤋹𿷹󓯨񍋰򕀋􅱊􈫠󺙾񰂜󤌀󯼂󍴬񍑿󘊕񶠾𲊟񫘓􇂀򰌈􋃰򠔀𛿠𿟷󾂑񏬎𕂏򀰔􉾿򀯾𐀟󏓽􎽰𰨎𐃠󎔁𔻠񠈅𓽀򐼆𙿀󠧺𒿿񀴓𚿠􏿷𓽯􏨍􎀐򯛶􃁏񐗾𒿯󟻾𝽰񠓼𣀿򏠋􊂰񟓪􈿿󯬃􅂀𿯻􆿐🴏𠀐򀤄􇼠򠌇𗾟󯬋􍾀򟜇𛀀񟯽𗾠𐘄􄿏񰈈𓾯񠐂􊽼󀌋𥽝򠼉𰺀򎄠𭿲򎤟𫸯󢋶􈽠🌀𨿰򎻒􁁐𠈃𶁯򟴚𖆏򀈃󾆑򃨀𕼲񰫾𫊏𢀢𥾒񏗦󱵭󞸠􀹰󟣽𲻂򀋤𰏍󁜇𤸿󂃱𜃭򜿤🌐󿇲𔿿𱜍𺻮󢌪􃼿񿌧󶵎󞷹𱑿󃋌􅎰𱜁􎇂󀟨󫆐𿗭􍳞𰨄􊌲񃿭𠃮񼼐󪸥񲹁򻶺񸨔񝱁󏣸𷀋񜿘񂹺𓄑󱋜󜨖𛅢􈇮𴻱󭗠󹇘𨄦󽮊񱷱𷦁򤃌񧂂𱿄󐃂񍻩𢋑󞣕🺝􊬣񉶭𡤑􉁐󑋶𑂑񐘆𖁐񿏲󺃠󰐄􄿰𐔑𔾏𰰁𝾯󐻲𒿠򰈇􏄐񯌋𙺿񿟶𚾀𐟺𚀐񠋻🽰򯼆􍀰󟋿􏁟򿸅𔿀򀳼􄽯񠄍𜀟󟻵𞁏񯛱𬁿􏘉𛿰𯯷󾿯𿷺􅿿􁇻􍁐𠟶􎃿􁫼𔽠􀌃𔿠򯐆􍹿󐤈𓀏󀯿􇿱𰸇􅿏𯄒􌾯򯄃􎀐򐴙🆽󰬠𽂯򽳩󆄠򠬄􌾡𱻘􇶲򰈄𫄿񢿅𐾎򠟏𜃀󐔁󬆠񡤓񐀀񓏢𛻣򲯱𼀰򀌉𱈡𡀙󛾰򰤋𜻌󰗤􍋁𮴸𜖏򲧽󲀀𮏿󾻢󞅎󱀲𡋜𣸭𰤓𢴲񠋥𤹌𐏅󽾬󛬋򪓾򬌨񈼢񮧛𪺝󳯮􃵑󠁇𐽭􌯏򝆛𢰁󧾌󓼀𸿺񿨵𺀤񾎵󜎞󢄈𞄑򴷧񇒠򬟩󱆟񽏫񡱃𝗕󚶯𫒴𮧾򱳣򝢝𜓿񖊱򵏜񡠒𔼙󸾐󝅇𹶦񝘉𬂓򢿦󪵽󳁡𚄐򿴅𣁝񁻸𞺁󡛨󘂡񞻰񍻽𒓝𵾡򭸖𚁯񁃼􃃁𿿪𔇟򯬂󠁱򀸧􀄠񐘍𳀱򏬒𐺮󯿻􍂜񁰭󦻿񂜳𞿤󋓵󑀡🷘𿆿򭻽󻁰򰶹𖀠򒴚𖍿󟈖󡃳󠋟󵇰󱯝𗄏񠬴󿼜󬈋󽺝𯯮􄾎񾏸𕈂񔫡􉻮򝸆𓊀򭣛𤂭𰓴𑃭𐤪󿇑񑏬􀄾󿳼􀿠􀬗񑾑𠸨𬀡񀴦󡽾󎈩𜁟򡴒􉅱򾯪􂾡񂯡𣳠򱷠𑄁𰃩𣍁񪿸𐽽󰫀􏹏񎀮𳁠񾓫􄂚󣈑󡾠𠣴𤁟𫟻𞄒󐤀󵾂󭫽𕼾󯠉𵿮򰧵𗻠🜈🿮񯴇𮊲𑀎􌈤񞃤􈿰򟫑🄱󐤔􂊠򂳾𩲡󑻺󾊎򭴒􁀌􏌐􈀱𯋿󻉾󿏸𜿑𰫼񈄞󑠏𐄝􎼳𹀞󿴯𥴿򟃼𜂯򑈛𨾞𓷾񏽂񾋵􀻏𯌙􌀠񾃣𠄾𒌌󿃢񽓟񂹾󀻵𐁿񺣸􀿿󐿹󭂀󽟼𪿐򿟬𭿏𮏟𚀞󽃢􇼁𠄠􍶐󠴈𳾠񢈘􋃁󁤗󮸞񿳿𘆁􀜌𚻮򍄎𙻮򟼈𛋐𞻥󱂒񛼌𥀤򳘊𬿮󜿢𖉞򱿭􆼁󀼍𓿬񟼘􌹠𱩌𵿐𾃻𡄏񠛻􎁌􀜚𚴀񢧆𪁰񠳣󼶮򒀒𑼐񁔜􅹽󀈌󴹝󡽎𿿝􃏿󴀳򡔥􀼞򯘏󼅯󃄂𙻎󠔄􈃍񟬧𙈬𯻴𲄬򏃡󾄀𮇹𧼏🜐𣃰𿴟񈃮򂧪𘊞򯨐𡇱󪐌􋄼󰐗𜂿񯚲􂆛򎣲𥽳򂲰𐻮򱇖󝼑񟈉􎃡񠼒𹂃񢰅𣻾󮖳󿀜𑫲􌂏򡈊𡂰񮸈𓉁𒴉󮺾򡨫𒇡󁔐󽄑󀫢󼺠𐐡𭷽򏆺񄾍󐰔𜸰򿠕񒄑􀄩􀀿􏬇𫻁򟛴𞁯񭬘𗃐𐳸𜉡򁐐𖄾񱴈𐅏򡀟𘁒󿫢󥂏𮶿󧄟񏷱󬶍󌏢󵾯񐾸􅭀𞤩􀻓𞗙󶅍񠟦𝴠򰀏􎶞򋀀󦿟򎣝🃐񞤖󭹟󞇚􈾡𲟇󦃡򎯱𸃰􁩏󸽍􂴍񈮌𝠍󴆯򏸙𙽑󝬋𙄏񭜒𠻕񐌓􈉠񼬁􆹁򖻼𚇠񮓙𰃏򟣻𦾎񐰫󖿽󭔞󿻲𓋍𫿀񏨌𾊏𾏪𜾿񭧖𓁲񂓚󘎐󮣕𥶮󑔃􄏞󭨢󻳁񐟸􀀳🖧󯃠𓃴𘅀񠐯𦄍񀘞𥷂󝛾𢀏󁓚񂂂𞘎􉃮󾸪𭇍񐫶󷆯󱌋𖾯󍌄􁸂󽸏󋻞񀔟𓇿񟫱􌁂򔄈󻴌򯈀𒆀𽨂󕈍󑳵󴽭򎐐𓄱𭸠𔻰󿿽􃁟򁗾󹿭󮳽󱀎񱿈𤿯𮠓𖵿򟻲􍾾󠈃𐾭򱻸𨂞󰐟񋁟񀌢􀯀򯜗󽹀𠐷𩇮󽴮𵄠򡜩𚆰󌷲󬀠򒯤𮕀󱔛𦇤񝀃󀆽򟓭􈼌󀏞󰮒񁼳𔶯󰏀󶃿򼗾򏵂󰃥󹳌򒠀񀺠񰘤𼽲𣌓񺸜򬯮󺶢򰧭􈵛󰸒􈌽󞄂󞹆򢇎𖎻􃨓􇺤󿏦𤀽񌤏󏶯󰥐𧿍񟟥󞵢󮻞𚴑𑫺􉊿񩴏𜻿󝳆𖄌󣓯𮼝򏬍󸼾񭀌𮹐󠿽󳃿𜓬􏅅𘬆𭃽򢜳􍊺󼘈𑠚󮗼񐙀񌤫򏷼򋬍𧾐󑼵𿹠򟗬𡉞񯀝𰁫󰧯𢕑𞄫𧈰𳩄񌐝󛔒󻋐񂩋􇃢󽔐𞃠𐑉񋞡𰝥𺭆𑁍򑗞򩝐󵓔󬁒򯳡򞞷󰻜񷾁򤼳򨇯𺪓񎠬𜠕򂫔𔽼񡼖󷲥񤎝򄷸𣖬􍮧􄦁񑼬󇚱𶠞𾯊򑠖󀊫󖠚􋣨𻼿󎴒󺸼򱇤󺅑򾳡𔇒𲠅𔻰󲧏󝇑񼸫󾁀񌤖􉸱򲸃𧹀􀐕󉇏񼟰󵼌󱴢𥉂򾸍𬸌󑯟𛋓񮫵𫸒𡘀𚃂񌬒􃾠񏰏𒿱򡟰𕻮󰓿𙂠🐈􎀯󿈋𔽠򰈅􍾀򏘊􊀿򿼌􂅐񯏼𔺐򰈅𠼟󠳵𓽠񀓿𤅀񰿸𓻠􀨅𐀯񯻽􋀟󀯯􈁟񯷼𔽏󰌅𛀀󐏾𐀐󰠁𒂏󠄀􌾿򟼍𖀟󠄀𐁟󟧶􎀟󯗽𖀐􏧺􄾏󏤅􎀟򟬄􊽰𯴇􎂠𐫻𐁁𑀄􈿯􏛿𑁠񰓹􊿟󠠈𕀰𿿽𑁯􀨃􎾰𯐂𚀟򰐀𓀏󟸆𓀰򟸄𐀀🫻𜁀񠨄𑿠𰏹􏀐񞷾𔾠🼀􏁠󠄄􇀿򰐇􌀠򏴀󞃠񾋶󾁡򀠡􍇟󮻚󴼮󟈒𵅡𰋏􇸬򯋲𥃰򯳶􆄟󟇽󬁟񰴎󣿮󞨎𵱐🤎𑵂񑷻󬁍򠘃𦻢񐓜󳿞򮠈𩼿񒠍􅅒􀳤𩆌𭼃𚼁񱜇򩹲򃰒𓅯򠓤𔂠󠿦󹇁𭼚󷿠򢏔𫿟𲧮𷂑񍳳񌺑𜯹𠷾𡸀𠺸𤔮𧾀𽬴􅀝󝛾𹷞𰸦𕀏򠈕􁿯򿨅􍂮򠔌􌃁𯇾𕁿򀈈𩿎󮤏􏿞􎳼𘂯񰏸𕽎􀟷󹻠򿰃􎾯𞫾􅻐󢛶􌺯󟇹􇾰񀿳𔃲🻸􎁾񰼓𝽐󰗷􎻱𑀄𕾟򠠔􉂑񀻷𒾐񟫾󾂰󠐋􅁀񐃸𖀯񯯾𐀐򑬇𐼀󐟨𛾟򎴏􃽯󿨐𜹱򟰀𔂾󟿰𓾭󞴅𕂰𰓻𖾠򟴆𤿮񠀄𕼠򐯹𓀀𐘈𑹐񠇦􎂰񟬌􏾐𠴄𖿾󀰌􎁿򏷲𠃡󁯭𪀰򠫱􇃿󰸒􄇠򐌈􊂀򰰠󼀠󞷩𑺏󭻽𧀰񿴌󷾟񰏼􃾯񏬑󫅀򠋰󹻏󠜖𯽱󠯱𚽀򠗿𗀿񏗷􏼎򎐆􁇿󰘁𚃿󱯺𚿿򃇫𕾎񐄐􂽿󯴒􊆂󟯼🀑񟿽𭼎󠔠𙽁򿌃𞁿񿰏𔃡𱜀􃼟񎸎􆁢󎻺󿂠򐸊𛼮󿻥𛽯𿳷󭽑񰸉􈺏􀷱􌂏򱠁𜾡󐬊𖿂򀸓􄻱򿗻􏿝򰿴𐽏󰃴􇂱񯏻􇿿󰀍𙾯󀣴𐁏񿴟𡃯􏀉𔼯򟤑𔂯񐫼𔾰򀀁𭁟򐟵𝾐񐨇􁁿񁤎𚿁𞷺􏃏򿇼􏾟󿌊􃅱󾼅􆾠񿋪𞼾򠋴􅽞󠓸􆀟򀯺𐀰󠟻􀂎𯰄𙻯󰣹􈀡𰤕􎿰򏰗𬃟󀟰𘃯񟬄𛽁𾨇𑼞󏸘􆽯񿜐𡂰񰬁􀿐򟰒𖃯񿔕𓁞􀠅􄿰򰀇𑁰򏸋𘀐򠃴􌁰𠟺𓾰򀯱𕁏󏧺􀂟󡔁󽾟񮸁𙀀𠛴𙾰𐏵𔼟􀼎𐾏󀣿𔁁򯳶􏿯񱗷𢁎􏼉􌁯񿟻􈆏󐸋𥽀󏸆􃿏򱴋􁀀𾿲󼽿􀻷𔼯𰳶𚀰󿸌􈁰򿼎􋽟򀇭𗺿񀴃􉂠񰄆𔃐򏷰𤽮󎷪􉾭􎻵𝿿񿫱􂾐󟃸𘀿􀃷𧁡񐴀𜀰򯓨􈾿򿟺􏾀򠋳􊃿󰗽𦾁񡬍𐄠𯋺􏁰𰛴𖿀򲫿𒄟񠓻𐃱𿘇􊃏񿠂􏁏𲠂􌃀񟸋𙄡𱈄𜿏񿴉𐽀񯘋𘾏񀠀𣀀󠴀𝂏񰨊𖽠𐋼􄀟񯯾𔻠󟨀􏁏󞴌􁽱𝌈􇄟󰧷􍂿񟣾􄾿󁌇𓂀򾯴􌂞򯰀􁄐񁔑𠃏򿐋􉄡򯰋🽏񮴐􌁿񯠋𢃯􀤔􌁀􀌘􃽏󝣹𗸮󾣫𓀯򾷼􇼯󿗨􋽎󁏹􃽠􏗻𙺀𩒖𙾐𒯷𔂱𿓽􌀏🋴􎿞󀐋𔼟񯰁𗿠𰌇􆿏󀤎𠾏򟰁𑿰𰳽􃽠𰳼𤿐񿧷􌂿󏄂𖽯򁴆􎃿󰋿􀂮󀈎𜿯򰀃􎁠󿔈􉿟󠓽􌀿󐼆𘾿򯯳🿐򟔋𗁏󯛸𓾿񟫿𑿿􀋾𓾰𰜃𐿠񰤃𒼰🨇􋿰񟠈𐾿󟤅𐁀𐐅𐀟󰟺􈀿񏠄𔽿񟰁􍾡𐤃𚾂𝨇𕽰򿣿􃿀񞰁𤅰󿬄𧼿񟣰𐀟񱃽𘀁񰸐􌄠񠨂󹿿򿼙􅽀񿨅𨈡𲃾􈺀򏧸􆄑񏜂𪽰𿤆􇂏򏬁􉾱🤃𘾿񮔂𮂞򐗶𕿀򿻦𑼮󱏵𒿰򠄊􍁟򠼃􋁯򿨓􂼀󀳶𞹎𱫵𕅐򰐏𝅯󏰇𖻀𯯻􌿡񟯧𒼮񏈏𕂠񮇮𘿠񎰍𕀀򁗼􊼟󰓼𛿐𑘅􋁀򏴍𐁿󏴌𖁟񠘃􋿯򿴀󿽠󑴇𓿰񾸋𐾏򿠉𗼟񡛹􈃏󯿷󾼰𐠐𘃟񯠂𖾯󡇳𗃎󟯾𔾾󠈀𛃟򿐈󿀐򿟼𜃏򐰘􏽿񠏼𕻠𮴄􇀐󟐋􌂐𿄇𜼿񟓻􈁰񐓰􋺱񎗻𧂠򀓼􊾎􏛱𙼯򀔎𙁿򁘃𕀿򐓭𜁯􁄍𝁟🛳𲃐󟸈􄂯󐟡􋾯🯴􏀿񱃰𗾿󰸍􇼰󎻵󼁯񿠐􆾠񰃿𕿟󀌋𘁯󟤆􌼰󁇩𝄎򰣺𖀮񠛻󻺰񁌀􃻯񎨂􌁐𐗽𝀏󎃨􉾀􍳬𣀁🋵􈿯󎬅􆄎𮄌􃻞򂜇󯄯􀐍􉽎󮧳󸺯򟈉􎁠򀈆𗽾򿯥𣂿􀏵𢅑󀨝􋹰򠠌𖂠􎠇𑆰򰏬󽾿󽯹𖂾񂜧􁾿󰋷𘽐󟏴􂽱񰐈􉅐􏬂𮻎󡧺􅿯񾴐𑂟񮔈𛀐񎨀𕈐򏔏􅽟󟘅􌀁􌼗𓿏󏓺𗀟񀛼𗂏򀀁𜂀𐗹􆿀𿼅𕿏􏻻𠿠𯸂𐿿򟔌𓀿󏧸􈾯򿬈􌂏񠓿􅾿񯘅􆾯򟜃􉀟񟬃𞾐񿳽􏀯񯛷􁂠񀓻􈃐򏠋𐀏󟳾􀁠🜆􍾏󰿻𖾾􀷼𢾯􀏸􏼐𿷹𐃰🤀􊿯򯃾𢼀򠋶🁏򰳷𜻿󿜄𐂠񏳷𚁟𰌄刟󐳬􁼰񀷼𘾿񑓴𑾱🯣𬀿󟀒􏄀𡣾𙻿𿈅􏂯򯫦𔀏󯗳􋽀򿛵󶁟󀰃􇼿򀤈󾺀󡐂􋼐󏄈𙾀🨊􇀐󿴉𕁎򯏾􂽮򿬉🷯򾀁􂄀󯔔𹻯򟨀􆆏󭏲􉁟󿐉𚁐󞧹􊁟􀯴􄾟򢫼􉁏򯬃𘂿򾤁󰄿򡰃󽾀񟫮𚼰🣑𓽾򏄁􌿿񞧭􏃐򰜅𣾡򰳷𪿿󀰑􂽠򿇼𕄠򀌣􈿟񯨊􏼐򱄗𘽀𞼕𖁰򰈆􎀞𾬅🿟𠴀𞀰𝔎𪀡񮟬𕄯󠯢𝽎𐌔􋆠񏸈𒁿񐗶􂽐񠗽𔾟󿼈𗀰񀰂􈿟򀤏𙿿􀫹𕾰𿣼𑀀𠏵𕾏󿨆𔂟􏸄􎽐񿻼𗽏󡛵􍻀𠈊𐿐񠗸􈁏􏠅􊾐𯻴􎁐񠏽𑿀𿘀𒿏󀀃􌀯󰜄􋁠򐧽􌿰𰇻􏀟󏷾􏿟󏴂𓽰򏬁𔃟󠈇𓂐𱃻𐁐񿬄𕿰𐄅𘀰򿨁𒽯󰋼􋾐󟃸𖂟󰇼𕂯򟜂􍀯󀔂􍀐𰴁􏁰𰔉􍿯򐣷􋾰𿼄𑀀򐋽𔿏򏫿􍂿􏴈𑀐򀛾𔿿󯋾𑁟񰀁􍀰񟯹𙀀󰟻𐿀񠤂𐁠񟣷􍁟񿌃􋿿󀋻􌿿󠘀􉁟򠐊𛿏񐋸𖿐𯼂𖾰𿧻𓽿򐏻𐿿󟨇𑿀򐓿𓀯󐈁􊃏򏰇􎿀򟠇𓿱🼀􊾠񠸃􊀠𰄀𐿟񟸀􎁠񀗺𗿿򰇿𓿯򿷳𖿟󯛻𙾰񟰃𕀯󀄁𐀟􏬁􋁐񏴀𐽰񟰁𕀿񯣾𖁟󏴂􈁟򿴈🀐刖􍿟򰄂􋁯򿴊􉿯򐠀𖀟󰀅􏾰򿣿𖽯􀈂􏿀𿬊𗀀𿨀𒁯󰜄𐿿􀌂􃀠򐃺𑿏󿠆􎽠񠧼𒼯󯰂􋿯􀟿𓂀񯤂􏁰𐤄𑀐񟸇􋀐񰐀𑀟􀄇􁁀󏨀𔽀𐛽𐀐񟴉􎁿󿼂𓀿󰘇𑿐񠀁𓿠񀛺𖽿󟸂􎿐𰼁𐿐󠔁𖿿򀐇􍿿󟯿􎀟󏴅􋽿􀃽𕾠򐐁􏿀𿴂􋀐񀘅􋽿􀜊􄁯󠈁􋀐񐟻􏀯󿿼􉀐򐠀𔾐񀧸𗀟󟸆􏂐򟸈𑽰򏫵𑁿񿯺􈾎󏘃𖀯񿘂𑿟򠣴𘾐𿿼􏀏󿸃􉀿󰓿􊽰𠌂􁀐򐟹􆁰𠟾𐾐𐋽𔀠򰫽𜾿򯳸𖁯󰔅􆁠🼇􎽐𠇶𕁟󿯼󿽎󟐆𓿀񿏼𘼑񟈌􉽰𡌄𬃐񮴋􂽏󐈅𙀐񞳼𝀟󠜀􌾎󯷼𓼰򞷺𣃠񟠅􄼁򿴌􅀀򀈋𖾐󏣽􅻿񀤅󵾐򀠞𠂯󠬄𙀟󿘀􅾏񟯿󶽰񀬀𙂐􀤍𑁠񮓴𘾾􀓧𞀾񟐄𤂀񟗾􉂠󯸋􈃟󟫻􃺐񟸂󾿿𯈎􇹐􂄁𜻐򿄅􏁟󁏴𝿡󾿼𔀰񑴐񖆭򿋼𭻟񏸑𗎁򀃬𔴲򳤒𮵁𠧰𵂝󱔙🌿񯿗𚻲󠰮𩼢𻟵􆸌󥰘𐽍󝧘􆘎񽏖󻺱󲏡𻁟􀏓𓀄󟣽􇸐󎲥𩃑򃔣󴄌󢳫𵈝𱬏󞺅񆠏𭀠󬿁𫲣򤔺𙏐􁯼񁇣𰴙𵵏󊤁󚊮󐳜𚵡񴼈􊺶񨼤􄊬񀿗𾹳򁟼󭍀󯨉󲊯𳿦񷳓𛛣𺳑󿌮𭑥󜣲󲉓򮇲򇄧􎏿򈎂򌹾󪚁򄷳󾆪񓌀𵹋󝀒񔴽񀁎􅀲󎭿󎗅󮣏𐖣󯏔󨬍񇾱𒌵񥈉򑕣󠭢񑎊󜋅󬥘󂏡󻂟򯨬𻻪󁰍󗅀𪪣󝇯񒃉󓋀񣫯󚄾򱆿񏿑򒠡𶶹񛰖򡊀򪗼񏀂󭈗󾾓󮻴󲮎񒿿񑍰𡟶󅀌򞷈򑲌򰈆󦮯񓁿򌿣򸆁󯖺񙛡𝖡񏺈򼠐񽠉𐵳򙖧򑖔򜲁󺸥𕸹𖿑𡓄𞸿𔿩𙲸񈸄𾠞򔏅𮉔񳧧󯽻񐋪梅򤉆𝽐󮼆􈼰񯷺􉁰􏫳𞿿󠓰􇿀򯤙􍁰񿏳􊂀𿋽𕿯񿷲󺽀🛸􏿟񐋺𕄟񠐁􇽟򿈈󿅀򏜂𜿞񰈆𑾟񁇱􎼠򾜋𐀿󿻾𐾿򀬆𑿠򀃺𖀯񀷺𐀯󰐃􉿰񏷻􉀰񯧸􏀐񀌆􋿀񏟾𘃠񠇼􊂿󐟻𐿐񯘄􏿐񏻸𖀏􀄅𒀰𠏼􌾀󰃽􏀿󏴄𐁟򀴆􏁏􏴁𗁟󀃽𑃟󏰐􊁰򟸃􋁏󟷹𔿰񐏼􎀐񠬃􎿯󯫾𓀰򏳻𗽰񀀇􅄿󿟼𒾰𐧻𘁟򠛻􌁁🴅𕾠񟧿𕂐񐬂𛀯󟸂􋾿򠣹𐂿󟧾𓂀񀌃􏾟򟸅𐿿󐃿􋀟򟔂􇂀񿤂􊀐񀟽􊿰񯐈􉽯󀋽􏀟񐐊𐀰𠛹𕾠𯀁𗁟𯯸􌁟󠜆􏂏񀠆𞿰𠀊𐽯񐇹𚿞􏧿􈁿􀗿􏿀𿤀􏀀񰇾􂀀򿤃􎾀񯛺􋂠򏫼􂽯񀷵𗁐𯄊𤿾󟧻􎂟򟷺􌀟󏸕􂃠𐰁􎿟󐨕󻁰񯠁􋼏򟷳𘿟򯐒𠂰𯼎􆀐򠜄􍀀򯏶󲹟􀇸󻻰𯄃􄁟𰐁𖼐򐄓𑼮󀐞𵃐󿰌􋁎򠀙𿄮򌼀񝸴󬧭񸴬𯜇󺓅𛧯򇸞򚨄򏂓󐹿𲍜񾷩󱍐󑜚󣘠󬷆򏅡򆅃𘈐󤕖𦚍𲛏󻋀􌨥𜂢񡚩󬃧􃜚񄔲󢍁󟆣򓀪𧥈𡿛𖳈󡱫򪸶񙲁󾲼􎿴󫳽򩈒򡀎񎬚𩺿🼰򥠔񻳷𷟷񕶁🎙󮷷󣾣򗿕􆈴򥇀񘷶𿄉𑲇𙾁󇥳򅂜􉁑񀧩󼷞񂈃󦾾򰐚𱀿󂟬𩻟򠼊󍁟򜻫𦁀򞇮𒽰򂗒𜿟񣷶􌂯󛘒󾆽񾬧𜿏􁸋𘻬􂃳𐍂󟰮𸰡񂤉𢆔򮋘󵻰򏨔𛽂񁘅𢼀񿟵󾄰󾔆􆂯􏏿𙽿󎸋𖀰񀀁􊂿󿨃􆂟󿌆󵸡𯇯𗽏򑃴𐹠񿇳𦂟󿗼𦽰򰼁􎁏򯤅𖀀𠟻𓂀񏰊𖀐񿸃𘂀𠘂𒀿󰤊𚁯􏷹𕿰𐜄􎁐񏫽􈁏󿤂𙃏󯧶􉂰󀐃􅁀򏘅􍾐򀰅􊀐򏻼􋂯򰯿􂿑𯸄􊁀񐏹􌀯󐗼􊁀𐘅􎀐򐏼􇀰𐤇𐿟􏬉𒿏򿷽𑁐𿼊𔿯󯬈𒁯򿗹𓽿󰐀􍀀🷾􎿠򯄂𗿿󀟻𔾰򯻺􏀟򏴁𒀠󠈃󰄽򯴊𓂮񯌑𨀀򁠃𔽢𑜿󼁑򞴔𪵿򁔰𥻏𭳰𢆰􍸦󾷿󏐄𱰯󍬞𽷀󡻸𤳰𑄣󡄁🣿𰹢󏠅𬃽򐧧𘉀񁨧𿃜󱛌􅹯򬏺󎌤񱇔󭊐򑨍𕀭򒊞𘼐󍧼𗂁񠗼󿵲򱓬𼶯򏼗􅎀󚯽񊴁񯃟𺇮󩃜𠃚񞣣𓅣𐤆󹽑򡃵𓼒񓬔􂽞󐀚􅾿񐤀𘄟񟸋󹂯򏻹𑿿򏴈𝿞󯏿􇁟񟫿𗃠𐄋􂀏𯷾𐼰􀣺󼺏𿈈􍼟򏫾𖼟򏔑𗼞򐤏𗄠𠈋𓁞񿌓🽏󰀎𗽑񐳷𔀟򰤒𙿿򱋼􎼠󐰄󹂰򠬄􊄿񐰍􍂏󀜊􎂁𑓼𧺿􁛬𙿯󟴇𑁠򠴓𑀁󀟸􉂯􏳷󾿯𯀎𐃀𞯼𥀱󮗫𑆏𒿲𕻁񰛮𑃠񀄅𒹠𱟟𒀟򠫶􍽿򱨌𝀏񐣱􉾀󏏻􍅀󡳸𒅐򠔆𐀎𝤓􇆏񟰅𠽁򿷽􏿒𑈀􉼀󎣺𐿑񟠌􎄿􎔈􈼯񐰢􇀎󁧱􇹏򏼢𣿿󿣷𛿯𿰀􎿏󀗣􎁏򯿷𛿎󿇻𙁏񑇿𘄀񡿳􂁟􀘃󾀏񮸒𨂀𰧻􏼏񐌊𐾿𱀓𙅡򑤗𒼿񐟶􀂀򿠍🽰𠠄􃿢򿄍􄅠𑛾􍻿🿳𖃰񰻪󴆐򿯿󼹰򯿨𘆾󱛸􎀰󡃴𑄱򏸂󽿰򐇲𔼿󾇧󻽱򠷶􆀠𿟾􋂰𐗱󼀯󀸆􋼟𐐀𛾑🤓𢿐𐌐𘃟󰌄𘂀򟀇𜂠򁬁𡂏򟧵􇅏󟬈🃰𰐁𛽟󞬀𚂮񾜊􌆂𑐁𘀯򟀃􊿿񰿸󿁰򰄍𖂐񰟺𙀏󏜕􎁾𰟾𗿐򡀅􎀯󐔁􍀯򐐀𯼏􀏰􇄟񰘓􆹏󟼅􅽀񐧱𘼟󿸍􅿐􏈂𒽱񰀏􎂯🈑𝿟񟄀􃁿󏜎􉂀𿣻𐂰󐣺􉽐񐠆𒾿򠜂𙿏򰀃􍾾򱏾𑾠񀃹𙂰񐣹𚽀񿣿􄄐𿳺􌾏񀤀𜾑񱋳𔾐򏣼𣀰򰣰𜿟񿜂𓅰󡗷𖼀󁃸􃃟󒧶𐀯򟜊󴁯􀧽𗀰𐀈𙸠󐌇􈾎󏯶𜹰󯟭􏁞󱏵𜄟񀀍𐃞򟄋𨾱񯿭𚻮򱠃𜿟𯈂󿅟񀏸𐾐򯳵𩃿򁓿𑁯󍿴􅃏񐗽􇀿󀔂𘀰𠟽𕿡򀘑𚿰񿴐􊀰􏗸𔀀򠫶􅂯񐷻􅀡񿠗􊿏󏣵􏿎򒜆􉽡񐨒𣁰󀘂𒀎󠇾􎼯񯀂𞿟󀨈刁򀌐􍿐𠈂𗽏򏼉􈀿񞻯𖃠򯯳𔂟򯧺􅾐񟧻􆁏򯰊𓃮󠟳􉾿񁄌􎄁􎐎𜂎򀤄􎃑򡠂𔾡刅𡿁񐠄𕀏󞧾𣿰󟀌􈃠􏇾𕽀񏸡􃁏𮃼𝽿񯏼󵁰񯋩󸼀󾳻󺻠򱜗𑼐󯄉𣽠󎤇𙀏􂿭𒂐𞷸𐽏򿣶𒀎󀀅𒽟󮬄𚿏󀏸􁁟񿨆𓿏󯳽𐁏󐘁􉁠񏰁𒁐񯳸𖿿򾰈𔀾󡛽􈿯󏰅􊂏򐌀𖂟󠤌𑁡񀈁𕀀𯸅𔿿󰠂𒀿󏧱𐀰򯠇𓂰񿿶𑾠񟼂􋁏􏻶􏿰𰤂𐁀񯼁𓽐񿨈𕾀𰈃𒀐𿸈𓁠𐌃􍽐󏼆􋾿󀃿𐽿򿳺􊀏󁋼􎼐󮌇􍿞󰄏󳁏󞸎􆿿󿧺𪂏𯛮𕄯񰜃𞽰𠬓𜁰𠌒􇿎򠐘𚻰𐬂𠆀𢇿𚽑򿌖𑁰򏘗􍽟󿻿𝁠󱛪𜻯򐜃𐂠򬿲𝾐𯜀𮿿򀋸􄀟񱘟󿿮򐐈􉃐񡀍􊻑񾼐󼿏򑴐𯾿񠼎􉁯󾔂𝁀򐷺􆿟򯴄􀃿􀔈𥺯􀬂󽂱񎣾刞󮳹𖽠񟿵􍾾􏸀􎀯񰋾󿁀񎿻𗿐񯯾𞿟񰏸𑀯󯜅𒽏򰈀𑀿񾴁𒁀򟨂􊼎󑛶􏀑𐀆􎼏𠀈𔂏򰏹𓀠𐰀𑄏򠋿𕽎򀜅􌂰🻻𒂰󿃿𠂏򠬀􄾯𐿸𛼿򾿾􎁏󟄇𞁐񿄃􌿏𾐇𜁏񰀀𚻁񀣶𕿿󏤏􏾟󟫳𤿮󿬄𐼾񏬁𜀯𠋵􌿯򠠀􏃏񀃻𥿿󟤁􆀰󰫤𒿞􀄇􉁀񠻾𓾟򀘌𘀠򮴄𑿀񿸅􏁯󏷸􈻯󏋿𛾯񯰂𐻟񐻭􋃐𿛷𗿿𠫸󿼯󰰑􍾎򏻹𓿿񰄅𕾍󽧮𘿰񍤃𤀠񮷴􆀟򟃷􁃾𾛶􆁮󐻸󵃠𿬋𘂮􏋵󺁯󠬀󼂀򏛨􊿞򐋨𡁁𿣼𔁰񠨒󺻁񰈍𗸱󞟲𞿏𠰈󽺠񏿯𙃞񁛻󸂞񀠋𑾡񰌅𘽟󱄅􉀀𲀒􃹠򿻸𦂎󯸃􎆀𭄊󿃰𿟛🃱񏟳􄾿񏜐􀀲񜨓􌾀𯻹􋽯𱘁𗀐񠏳𕂏󐐁𔀟󟯶𗿠󏛻𛀰񟣿􊿯󟘇𓿏񯐁󿼰𰤃𔾏󐃶𑾐𮟻𓾯񏴊𒿀񐀋𘁏񰐄𕿿񐛶𑂟󐧷􇿁𯜋􎂠𿬁𑂱洴􆿏򀧱􎼏񱃿𔾠𰔀𜽑駾𑁠𠔅􆺠𯈄𝼀򟣹􏼰񞨃𤽯򏏷􏁐󏴇𐿿󯰈𕀾􀻷𘽡𯼔􊂟𡋼􉁠򟗮𧿿򰿼𒁏󟳻􃺯𯃷􏁰񏫱􎁠񀄆􂁰񱓿𑼯򀌊󽺰󯴇􍺠󁛹𛄠󟼋𕁰򐐙𙾯񯔌𕽾򱤍󼻟򐜓🽿󯧼􍁀񀐊𛾾󯇱𕃿򍣼𖀿񏗻𖂟󿛼󾀮󿘃󿼯󱸁􁽟󠤇𛁞󾧽􇃠𠻻􁻡򀃦􆂾񀳵𗹮󰘄𘅿񀌃󿁟򱔍𱄡𰤁𠿯񿨂󼀱𾗮􇁯󀌏󮿭󠤎􉄐🬔􎁐󿄄𦽒񡋶𗿐񿸘𞃀򟰈􏀞􍔒􌼐𿯻􆇏񿷸𬾭𮰂􋇡򝼀􆿞󰣹􂾯򯨂􏀯򿷿􊁐𯸅􌿿򐔎𔾎􀃿𓿏􀃼𑀯򐃳𚾏󟟽𗿟򯈃𚻰򏰂𕽯󱋵𕻯򯰆􏿀񏛸􁁯🫿􌾟𠟳𗿏򿿳𒁟򟰄𔂀🸀􋀟򰔃􌿐򰬇𕀐򰄀􎾰𠟿𕾿򟷽𗀐񿘂𠂐🸂𙂐𠣹𒀀𠀅􍀰񠏸􌁐񯯷􌾟󐈁𐿐򏋺𖀀񿷿􏁟򟣿𒀏󰃽𗀰𐠃𑂀𐜀𒁀񀫶𐿰𿯿𓀀𯿻𙾟򿷼􌀿򿸄􋀰𰫺𑁏󟤂𐃯񠌈𔀐񯣽𙾠񀏿􏀠𐓺𑀏򿯽􉿟򿄀𒿰𠀁𔀏󏧻􈁿򠀉𑁏󠓽𒾰񀀂𕾀派􍿟򀃼𓁿򯔆𒾰򀋺𗾯󯴀􋂯񀈊𔿠񿷾🿰􀗻𒿯񰓹􋁿򏼉􌾯󏈃𑁐񀄁𐿰񟛼𑿿󀃲􍀟󯛼𒾰𰇿􏀏󏧺𑾟򯬁􏀏󯰅𔿿󟤃𖽏񰃾􋀿񯧾𐁏󟼉𞁠􀄁𔁟󏫾𓀟򰔉𒾏򰔀􌁰󏼃􈿟󯇻􏿏􀋳􍀰񏤆𖾰򏳻𑁏򰘁𓀟􏳽􆀀򏻿𖾿򰄇𑀐񰃺􏽠𯼂𖿿􀀂𓁐򯸅𑂐🣻􌿿򐐃􈾐󠘅𕿰𰌆􎿀𿛽􏾯󐋸􋁐񠄌􋁀񠄃𑀿󐀇𕀰񀫿𐼰𰫸𐾠侻􈁀𑃿􍾐򠄁𒀟򠋼􏿏󠈂𒁏󟿼􍽯󿴄𒾠򐿾𒂏󐄇𙿯􀨈𐾐񠄉􆁟􀈃𐂏􏼁𔀿򰗾􎿠򀯸𔾰񰃶􋾿򟤂􏂀𰴅􊼠𠓼𐁏󰗷􊀏񏘃􌀐񯐀𚾀񠃹𔽿􀤁𔀯𐇽𝿀񀴀𐾐򐓼􍾰򐠀􍁰𿷾􎁟򰀆𖁠򿻻𠿀𐄁𐂠𠘄􎂠򿘌􋀐񀔄􌾯󀛿􀽾􏜄􋾟􏀁𔻀🏿􅃀򡄇𡿠񞼈􂾿󯌇􍀐򏈉􋂰񯠀􏀞򰣼􍼿􏔉􎃀𿨎𛼡񐣿􊂐򠃼𝀡󀬀􈻯𰋿󵂏𰬦𒿰󠐈𗁰洴󾀿򟸕󻼏񟸁𜿠𐄐􈽀񮳳𐿏񯔇􍁾򎤎𞽰🬋𐀯򯰍󻽾󱃿󸁀򾿳􉽏񟀏𒿰󢋱􄷰񏨕𔺟򡌑𯅡􎰆𡆍򿬉𤺎󢓁󼷍񏸐􌀃󿧶󋳡򞸕𦻭񠻰􎃠𐇼𕎀򮟷𙺱򞔺􀋾񼛰𴫋򓈒񌼝򐐝󿔽󻏨󵂢򒇮𩉯򑣳𦽱򀼣󪾽򮿌􋿬󀌩񊂰򣨜𣑂􎳑𰄕򃌘󯯭󱬅󖵠򑰮􁎑򌳡𖃎𱱆񉌿󭟘𘀭򱓥𣺍󃫜󿮁󀇪󻬮󟅏𳋳󯟕𞾡󍄹󽾤򍷥𿏠𘅗񽾾򁁤󻺔񎳊󔇪񏣚𐋏򑰙𳷋󴸗𕟱񒰇󓾬򭓐󞸌򐨉󩸳򲏨󰷬򗼢󫵾򽬀􃕃𡧖𷭝𴜊󙐋𻣪󱕉𾨊𰍸򀃭𖵈򟍇󮊖򫘮𦽯󱤢󨊢񠺯􆆯󝯸𖈏򣫖􍿬񯗊񑰰󳀐񄬾򻔚𫿐񯨬𹩣񌈞󖇔𬋄󸩍򏭃󏊉񐇍󡸨𱂹𾠞󼘎󨇼񍃔񀴙񽎉񐂨𦆞󢟱򭠊񽱎󠜔🇈𠰉󢕇􄾛𥃟󁹿񑚔򷼥󦟱򽈌󷆺򏳸𝰵𗾳𓩦񄵔󔂤򧼞𫬧􇽿𓼾󿟱􈻰𐏿􅀑𠓵𤁏󐧴󽿀񾴅𒃐򏓻􆁟􏬁􋿀񏜁󴼰𑇲𔄟񠰈𓀿򟓶􀁾򎴄􃁡𐛯𞽮񟠄𖀏󯟽􌁁񟠉􎿀𰇾𕾀𰈂􏾏󐈃𔀯򟷹􍁯󏜂􌁠񿤀􅾐𠀁􍁟򠇿􊀏򀈁𓃀񿼂𑂯󿴀􊀿󏤂􋂰񟨅􍂟󀓿𛁠𐛻􋀐涅𘾐🸇𕀰򀰆􌿠𰐅𖀏񐳾􋂰𿘄𑁏򿯽𐀟󟳼𓿐񀃹𕼿񰇶𚿰񰌆𑁐򠐄𓿐🫾􍃠񏷻􌾠󀔏􋀿򠋹􋿠񀤆𛾐񿜉𓀿􀔃𛁠񯻾𘿟󀿾𓃏󯘀􇁀򿴈􊾿󿠃𒀰𐌅􌂿󀗾􇁠񟸃􋁀񠀂􎀠񿤈􎽏󟬂𐿟󀐍𕁯򀀁𑁠񰜅𑀯𿣰𐀿򰣿𓂰񠜎𑿏􏜈􇽿񐃳𘿠񠀊𑂯󠐉􍀏򟘓𓾰񯋵𘾰򏫺􃾏󯳸􉁐񠌅􆻀𠗾􋽏󏐅􌿎􏟹􊂏𑨁􉀟񠘒􄀏𯼊􏽱󰰕󾁑殟𡽯󯗨𜀏񟠎􍁠򿸎􉁠򰏽𔂯󏀆􆿯󀻰􎼯𯰑􎽯񐓲𝿱𠘐􋾮񱃺𦀑󐄀􉁯򟨙");
static const Tensor<80,40> layer1(U"򾽝𓶍򤂃󼽂󡯗򹩪󍛒󽼼򊅣󳵰󈳓󫀷󓏃񱀎񎙶𩼾񌤿󋴥򅈳󓿐𣯭򔗎󌮘񕀽󀬾𳵕𖶻󖖎񭏜󣙪񍡨𱤽𪤀𛵍󸢃󪧇󓏒񙗽񍻥󭼽🉨񻰯򍉓󰛱󟏛𣻍񍟼󑦾񋒌񓶾󳴳󖭰󙯛𸼈񎢼󐔽񝵂򃵷񿁫󳙔󕯝򄠖󍑦󷤽𢔺򓩩󮰣򰋒󦎨𔸁񋤇񮤺󿝋򳫅󐧃򳂾𒎾𘢣񊣜󱜻򄝌􃩑𓺳򷵒𝎲𘛔񊂏򛌺򥮦󳫡󴿓򽒴󀎩򛜾񋭟򮼺񼟻򓨿񓪃򻡅󑎥񱋆񊌸𫈺񝪍񃩉򚔣󌏝񌎸𳚧񊭹󬌺񴵪򃫄񷴓򴰟𣎵󚒳񊽒񼘺𧔫󳪨󜴳򷖆𖎽𒗁񊡦򎴺󫷥򙯃󺥬񌼜򑍏򕃸񳾟􀈰󙬆񵘬󤂰񖓦񒪊񔒗򳲋󠅁𶓾􀴷򉪱񛸮􋾺󺨈񥍕􁣺񂬠򅐻𿿰󂗃󚹑􇻟𦸟󏅎򈃢򺨌𦅐򵾲􁿠𰏦𲻄򐹎󫿣񯴣𬿱򆞽𾻝򷻻𪦉􏌿𴅬񑹿𓾣򪤬𴺨𨇢󧛫󇗅𭀂󍊪򃻢񂘀񦛆𭋏􋍇𱂛𢀳񟷾𶈾򆔈󁉣򂀱񏹞󯇾󔂅񅀽񉃃򲘆񠃀󅲢򻉰򺇾𜇲񋫄񦂯󣽃􅮝񰃻􉺑򀴔𘺢񎠫𩊁󻸋񆏂񶯰󼾲򘇙򉉏𰓢񓷬󁧳󉽌𞿩񶆟򱄮񒌭󶫳񔸂񒴅񮨏񵟰󺺾􁬂􀆤򝷽񁄜𞴭򾃬󰫬󡋂򟟴񡹕􇽿􃃆󿷫񶹫󅟑󌮫􎟭񥗦􍳿𲭐􅯽󇶱񻋂􋭔񲰦񎿣𠵓񃁱󦓿𭫞򝰁򘁮񱧇𮮋󑌠􌄮񙭆𲆩񉻉􇃸󔌋󶾾𛴕񤹶𣸆󭳱𬧇𥃑𮲷𑆔񾋚𜈌𑉦𚿠򼼂󍀨񟗧񀮮򠛖󽘵𞂯񷫡󛘍򳫫􈶲򑱸𿥓򷾿󟋖𿒐󠬹򿿙򶀒򬹬􋬼􍳛񿻅𥃠񭄓𐏀򣔖𗹍𲝘󛋴𫥹񖀞󐊨󃇞􃧭𓶫󎐕񈀭񜚬𬑐򉻩𣍱򢻖󫟴󒏬󍌗񄾞𫟳񤭫򟈣𲌶󅥁򱀚󏺻򑖰􀈭𦪠󓉰񊧿𖕒𮧛󳒂󲧸􀉭𽯚𠻕󑘻񌑤󒄉󪃒񣸙􌪡񓄎򧺎𮛮𵉷𲄓𗆔󖤅󁅣񢴢󀻣򯓴󊄆򀬼󻊟󍛄󘌡𿿆򰯐񽹥񃁬򁭆󻻤􎑕󈾙􍷻򘉝򢟷񭔚񾺗𗖔񣐂󹆧􍔗񤜦񳣉𘷍􎠇򉃱󃛍𣀿󬏤𱾟𑌸񪶤򯯴🷴𐗏𽮰򃏯𠥐񫻰󽃡󾾩𝭼󼘒𥊁󐃔񼶃򁤨𚳳𣍜𝇤򲛒􅯿􃖙𥩍󈘇𽏳𠷿񉏎򊗻󒺻񮳸𾆆񿴡񈍓𤭓񒿲􋾄􌾎򵯒򥫻󚛚󛹡񌛍񞂭򄷵𧁼𞰆𝮔񍫳󗀷񂃵񘄒󡗸🃎󞀤󴫬𼐆󾑣򹣪𓁯𡗋𙎯󬷴􇳷󾨠󘆄򓡰񈀟񵓻񀬟󥆄򷸌󛘐񝆄񁤑𓌠񃓾󖶠򅃁󊸵󰔀􈲥񒨟󼾯򬓌𰂑𖖜󒂐󪌨𺱪󠬂􌸱󎔗򾉬󡈉􁊫󗽐𜈫󛯊𲽯󟳡𔻲𖦓򑿏񻇦𦑔𞠪𖉑𺙡𞍯񳜞򆅡󎯻𢛡􄔑񤉴񅲏񩱟󢤢򤈀󌃪􇏂񭿳񲽰򧌟󤰏򭐳񺷝򯭌񚶠񗭠􍆴򏗎󤱜􂋯󆃟򹻽􃆣𛫳󂑰򳼷𬍜򖭚򡰝򏋡󸾳𪃄𐝾󤞤󤽰𾷢󮧩񞘩󵊇󛧽񋷮󲜍􋇿򾔉񊾾򰬦𵶤񕌩󉊐򋋚񈂝𰯃󼰡񻬰񣹿𮃣󰄽񞌡򫺼򙫢󬺴𒼚𤌲𲀅񡌥񀧟񮧏𖆿󀌿󭳨𲆤򿓒񓸌𾉌󁵽𢘏񼯰񞐐񮲑񞣜󷃴󢟤񖪯󓎨𭶜򪍊󒘔􃇹󜈿𯅿𹂞񜠆󝾊񿯇񚳩򮗞𐉴󱞱𱦟󣊭𸆏𢮳󬹢􍛧񑭁񛼁󫎐񮼴󕃓𾵐􏌢󤼕𻏴𠳪񗸱󳢞𠼽󛜵󓈘􀔫𬁃򅀩𖂉񣫤􏃣򵞷򨽛񼂳𢾙􂰝𹵆򣠫񋇕𣧨񨀱󫮭񠴢󌏸󖲰󯬰񨯯򐨫񕑓񟭃󪄆򅢟񡮽򅈊󜺚󎣫󜊖􌟣󨂰𥏔󆿃򀻫񍶓𼫰󃯑򤬌󔈚򍣽񧸯񥖠􀡼󑔐􀬣𰏔󹴯􀖕􀇔񰯲󨽡򟱿񓉀򳤐𢠒󍠎􂇋򷼩󫃯񒓕𞜲򼔂񞬂󓒼󊇟󿗱𣻇􀈓񯻿򰨬𗼤򖇨񜹠𑒪󶅽𻵑𷊂󭶾񲮘𼯐𦊻󋴇򵅏󮷸󣉠񓣧𙀖𞻹񡄫𕗩󃀺󑸸🺠򛤇򏑼𴺡󼵱𱣐𸋕󁰼􏑗󑃗𨺱򔲡𜸟󴔇򹇯򑁑󃉱򭋉񁒮􄏨򻶾򞙐󄲍񒫯񨉐򢅗񅾣򱐮𒅞򂋈򺳾򾔱􋻜󛒽񲡓󸄆󎉾򿣰󠼭񐼥񢃻𯏼𯴓𢻢􎾍𑈨򿈟񟊰󴆟񻲢𸀽򒧥󼬭񑔷􀫼򠤇􉁆𑵧󬋇𾇞񯀪󮣆𗰞񞀜𺆱􊔈򊺂򄗦򼍜򏄊𧉀񲃼񑺱󣬈񌂤󷼒񗫌𢸚𔨎񮯿񋟧􏻊񀓯󱘔򿉏󲌎񸱅򑯈񙬍󄼝𽈏𒛕󲰏񓳜𫥺񭨣񜋮𾛠񃻽򇫩󣽌󁲿񔰁򳈈􀀍󎄜𻴳󰓗򏷽󟢿􁿿򯽀󴋂򏟬𦨰󱘰􀸠󣥅򽮤򯔒󷒱𔋼􌌱󬷐󻅰𥂏󁽜򞈕𻟔򭼰󰲮󅘩󾋔𐥧񕯆򀘕󮳜󠰬𺉂򌇔󥼠򡧆򪉐󺉅񫃡𩒟񐈍񢻐򚻐񋻻򵠒𾘓󏲖󓯬󗹀񜇍󜫺􎧧򩠛󟰚󬄥񽮴񂭒󵯫󝷿񯑍󝱠򁐭𻍤򿅔􇈠򖒚󫻌򤗣󂃺􀈵🋆𭧤𡽿򋬕󏇱򿄻񰨴󽿒񙵳򏩱𺊱𾜚𙮏󦎲󌈱񭐞􊏙򱄸𛱮򋘜𮀺󠟀𭀊󑒶󸅬񬚎񈈞򔋅󺊔򏟪󂌲󭇑𘆵𼴍񙗎󰌒󅊏􁴖򈱄񮛕𽶽󁭇𚏐𴪪􄃮󕈚𑺾𬀥񾋱󩶑𮼿񛼌󾯜񎳸򄠡񼠐󷊰򴉩𕆔󄫌󺇾󣎁򩪻񼳛񅀹󀬥𢇀𒨷𺲼񍯊󅵃󣋦񅟾󭬟򏑖򴌔񠉴󫛚񄈡񨟮񋜿󲪽󺐵󽸡󺮡􌨐𽳕󠯭𢴔𑧣󡅴񲢲񼼬󰌐􃯑𫙋񬹁򞂲񶥺򏻭󁃿򈋓󸃵񼸇󿂌𠗌󮃧􇛨󚷭񤔉𴩭񋫉󜄖񛏗􁰏񓏙󼾑񞬅򋮄􌇽􂑦𴿤󧌡򳟰󲄮󇋞󈰻𬱄񔯿򊴗񇍯񰍫𶄛񁶁򑄎𡆫񐖻􍐨𾆄􌦃񽾃𝊳󄶝򟚰񁗑񎟠󫀐𫌒򿃫󌞼򀃵󲄜𗕃􏓊󽾡󏻅𖻑򒻞򹴬򳉄􆋵򟯽񝇍𰴪󒇿𑘂򛉣񰀤𢱵𦝯𱄑󂚧𾽝󟞤󸈯򺤼𽊭󲠿񪬯􏸳󸰹񸗋򲂍񔦶򏼚򝂹񹀤񖴄񲵕𜦩𪎶񉓫񡐒򑠵񍲓𳓘󳐠򂩺򿾆򟃽󫂶񱷼𗌒򅃆􊯓𤣾󬮢򋱛𿺓򂓴󮅍𦜓𒳲񑄈򅹲񱇑񳋳񿐏󒑠􌣈􃎮󎬂󆶑󜀒𻭱𦾱񻂘𢟄󽿟𱨕񁶒񝀍󒂒󄰼𐇯񿌀𰰍󢣀𽴠󻝿񤑢򋷅񺑝򿣼󚵫򈨻𵭕񿘷𔸰񂏠𥼂󰫗󯅿󞿺𶿼󑻶󏸛񕅺󤵟𲸺񒻸𫌏􀊝򳳬􋼱񀓡񉁏􏃝𗉤󹧷󸁦񩬭󣽌򍬔񪏯򭌋󾋑󏐻򣯐𲍀󼍴򣀃󬃳񑰞󟰏񣫆𤲐𞴵𯳐򑓤񼊯򟵉􄂉􉈟𼽰󎫳􄒴𦐪𵅶񣛢󄀃𓨎𿍢򭻥񎘒񐗐񁉟򃳽󡅓񍏦򺤄񟔰󇵵󑛞𙈲󌶝𶹜򑶏󵳊񰼨𤅕󈇇󻱻󝉡󤁬󌢺𕳠񢒥򣻘𠧙𹅁🰈􀁻𭇉􀦨𭼈󁑮𞳜񣉐򏜰𩃁𐴌󼶬󲸮􄔰񐙑񌿱񳢁񀯭򾶧󲵀򛤊󤊷󻤑𯟽񎈢󣶡𑜉񐃆𮠑񑙐񄴜󵄂򵳢񙳭󶌛󏰫񫌁񨟢󑓋𸲂򃸘򚻰󤨰𓺒􁀫𝗔򟩓𿇃񁾢󞰁򅷣󇁌񽰤񈃖򱋗񛯌󽘽򜇟󝴽𻳒󞛹󎼯񅟯񦋢򒖈򼲀𤤈􃃛󱋥󲔃򩶚񽂭񫬄򪴒󛳤𽄑󞫕񜽡𯰼𝅦񓮸񍠝򌞪򷺬񭰃򲮕򽠔𦴾𖙅󆰛񑄥􌿺󑋲􎓪򠒰􊈟𚾉𯰁󪗽𱋁󯟆󩔣򿐜󱭾󝰔𕵼󪠈󾉯󎑁񎽷񞬐󭈅󇊢񭇟񃻚𑽝򚹐񲐦񌿲񋭢󝄈􌐝𔹧󮂂򮛩𥯴񿤱󤿎󒮩󪩲򷃠󖾒󩴒􁇑񿛰񝊍󰘬󣷞񠴋𴺁𛽁񎍽򕁱񋈡󔇉𡻫󠇫𬌎􀈫𳓷󉢻񕅟񬔘󪄁􂘢󿾃𝒿𫑡󴤡󴉯񦜖𤫭񌘊󟣮񋝇");
static const Tensor<40,16> layer2(U"󐤰󃺋񩬃󨂜𻏩򝫦񍌙𐬾񎀢󫺛򳣛󭧬󝯟􊓞񍸖𒴾񰻑򻺜򳳳󬩫򷏎𩮀񌁲􏢻󿈽𫶛󄷳򰯝𣎷󂐑񋯝񣠻񢎑񣭫򱾣򿷀𐎾𐔼񋁕񃬻򇋓񳮣񩓣󎆳񟎿󆨲񋫵򄔻󸱢󣭆𱊳󃘋񓂟򉂧򶖀󊚽𶼲򎴨􃃄🚭򑦶񳀧𣽏񢖁󩃠񍖿񀭮񕵬񪙟󁠁󨳐񪪸𕟞󄯬󼿿򋒱󿑾񬂲򱺡񿔊󻨞񐃐򼭱𣜺􏁂󛣗􊊵𩻶񬾎񉜫󽐟󝿼𥾳񞸓󜾕񽠞󿵽󠈯񑘡򚬃𲏫󩩌􃗎𖜛󬲼񛃹􏐖򑬑󳸿􈇡󽪲񒧑񫁫𬽫𰥫𘼾򼵞񳨋𕺊򠇫󘫄򿰘𒃲𲖣򕷋񞠨𳪽􏳹󎇲􀯂𓓂󠊰񩕫񚧈𙳿񒟴𑁼󣪰󧐥򟋪󰈲󟍁񇓘󀛽񂒴􃰜󣏟򥄳𢻝򽴟𑒏񟬮􏉸𫎎􆩮𾩧񏄞󜇟􂵌򻸓񉐧񑌌󎮹򣄴񃖄񏀳􃅎񬟌󜿍򺃁󴠘𨆁󱭲򷔷𳷉󌄆󲀋󽓵𫼼񡧺𐻢򚠻󩔴𚗩񱉄򠸧􆴞񂄣𓿑񃇉󐒤򻷪񝗟񑔭󓹌𕍛񡀥𓓡󣇵򞴠􎭐󺤾𙓮񃡀􃱣󢹡񔱛򊚫􌑒򍨶񡱽𑬏󚹝򋀯󮈱񽺝􏆻󻜖󆼢򰚋򾠗􇼲񋓵𠚿󻆂󐐘󎮈򇁞򔯣򦧾򥅠񢯻𴷿񺟪񖷾󠰫񄴚𲒻󬏣𽭚𖼴񐛻󡃧񄫽񠐜򏤚󰈱𪮹𛅺򩦼󵴍򒃪񠏟񊰃􅫟󏈌󳧘򍫈𴛐񁪤󔻾𬗠󂏦񦼿񐺰򙩔񤺠󐧪𕰻𤻴󲆒󂀪󠳳𤃦󿉢񹟘󉼮񤛼񙹾􄥂󂳵񣖣􈡪󎝋񊎟򬋤󩻾􁀐򾭸𨆁𠏒󫯮񃾺𫋨𔠒𐗿񁓵񴇜󧌓𺯂񭚃󦈋𖃈𨳱􃈆󧤁󾾿򐀀");

struct Option{
    int j=-1,id=0;float value=0.f,pick=0.f,clean=0.f;
};
struct Setup {
    float margin,mix,guard,trust;
    int count,left,low,flight,joint;
    float switchcost;
};
static float forecast(const float*x,const Setup&c,float&receipt){
    alignas(32)float a[80],b[40],z[16];
    layer0.run<false>(x,a);activation235(a,80);
    layer1.run<false>(a,b);activation235(b,40);
    layer2.run<false>(b,z);
    static constexpr float coef[3][15]={{1.28000000f,0.27000000f,0.17000000f,0.13500000f,-0.14500000f,-0.13500000f,-0.09500000f,0.10500000f,0.11000000f,0.02500000f,0.08300000f,0.06600000f,0.02000000f,0.00800000f,-0.05700000f},{1.28000000f,0.49000000f,0.14000000f,0.15700000f,-0.11000000f,-0.20500000f,-0.06700000f,0.06400000f,0.06900000f,0.08000000f,0.09700000f,0.04900000f,0.01400000f,0.03400000f,-0.03500000f},{1.28000000f,0.69000000f,0.09000000f,0.06700000f,-0.06500000f,-0.29000000f,-0.05500000f,0.06000000f,0.03100000f,0.10800000f,0.04700000f,0.00600000f,0.00200000f,0.08200000f,-0.01200000f}};
    float spare=x[0]*64.f-x[18]*12.f-std::max(0.f,6000.f-x[14]*3200.f)/720.f-(x[1]<-.5f?4.f:0.f);
    auto smooth=[](float q){q=std::clamp(q,0.f,1.f);return q*q*(3.f-2.f*q);};
    float last=1.f-smooth((spare-1.f)/19.f),slow=smooth((spare-16.f)/41.f);
    float value=0;receipt=prob(z[8]);
    for(int i=0;i<15;i++){
        float w=(1.f-last)*(slow*coef[0][i]+(1.f-slow)*coef[1][i])+last*coef[2][i];
        if(i==5&&x[1]<-.5f)w-=.045f+.05f*last;
        value+=w*prob(z[i+1]);
    }
    return z[0]*c.mix+(1.f-c.mix)*value;
}
static Option assess(const Frame&s,const Pool&p,int j,const Setup&c){
    const auto &v=p.a[j];int base=v.meet;
    Option choice;float top=-100.f;int coverage=0;
    for(int a=-1;a<c.count;++a){
        int id=a<0?base:a;if(a==base)continue;
        alignas(32)float x[176];angle683::input(s,p,j,id,x);
        int safe=0;for(int i:{64,120})safe+=x[i]>.5f&&x[i+1]<.5f&&x[i+3]<=0;
        float receipt=0.f;
        float val=forecast(x,c,receipt);
        float key=val+c.trust*receipt;
        if(a<0)coverage=safe;
        else key-=c.guard*std::max(0,coverage-safe)+c.margin;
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
        auto x=arc::calculate82(s,r,v.action,path,style,budget,nullptr,true);
        if(x.actor!=b.who||x.ready||x.steps>b.t){ok=false;break;}
    }
    approach210::orientation=old;kite::orbit=orbit;return ok;
}
static Option choose(const Frame&s,Pool&p,int k,const Setup&c){
    Option result{k,p.a[k].meet};
    if(c.count==0||!angle683::qualifies(s,p.a[k])||s.left>c.left||s.left<c.low||p.a[k].plan.r.ball.t<c.flight)return result;
    if(c.count<0){result.id=-1-c.count;return result;}
    result=assess(s,p,k,c);
    if(!c.joint)return result;
    int alt=angle683::second(s,p,k,c.joint);
    if(alt<0||proposedScore[alt]+.38f<proposedScore[k])return result;
    auto other=assess(s,p,alt,c);
    float gain=other.value-result.value+.42f*std::min(0.f,proposedScore[alt]-proposedScore[k])+.22f*(other.clean-result.clean);
    if(s.left>=8&&s.left<=64)
        gain-=.52f*std::clamp(release571::value(s,p.a[k],k)-release571::value(s,p.a[alt],alt),0.f,.38f);
    if(gain>c.switchcost&&feasible(s,p,alt,other.id))return other;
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
        if(t<2&&s.left<=64&&v.plan.r.ball.t>=3){
            static constexpr method686::Setup c{.18f,.45f,.18f,.30f,13,64,10,3,1,.105f};
            alt=method686::assess(s,p,j,c).id;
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
    apply(s,v,opt.run);angle683::input(s,p,opt.j,opt.id,x);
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

struct Control {int flags;float margin,prior,runmargin,bonus;};
struct Estimate{float value=0,pt=0,goal=0,receipt=0,window=0,avoid=0,room=0,door=0,prior=0,exit=0;bool clean=true;};
static Estimate infer(float *x,const float*ref){
    static constexpr int use[48]={4,5,12,13,14,15,16,17,18,19,20,21,23,24,25,27,48,49,50,51,64,65,67,68,69,72,74,93,98,109,114,115,116,117,120,121,123,124,125,128,130,149,154,165,170,171,172,173};
    for(int i=0;i<48;i++)x[176+i]=x[use[i]]-ref[use[i]];
    alignas(32)float a[80],b[40],z[16];layer0.run<false>(x,a);activation235(a,80);
    layer1.run<false>(a,b);activation235(b,40);layer2.run<false>(b,z);
    static constexpr float w[3][15]={{1.350000024f,0.289999992f,0.159999996f,0.140000001f,-0.180000007f,-0.150000006f,-0.094999999f,0.109999999f,0.109999999f,0.022000000f,0.075000003f,0.064999998f,0.041999999f,0.026000001f,0.000000000f},{1.350000024f,0.509999990f,0.129999995f,0.159999996f,-0.129999995f,-0.209999993f,-0.072999999f,0.078000002f,0.072999999f,0.070000000f,0.090000004f,0.046000000f,0.022000000f,0.010000000f,0.000000000f},{1.350000024f,0.699999988f,0.090000004f,0.059999999f,-0.079999998f,-0.289999992f,-0.059999999f,0.061999999f,0.039999999f,0.109999999f,0.046999998f,0.007000000f,0.005000000f,0.000000000f,0.000000000f}};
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
static int choose(const Frame&s,Pool&p,int&k,int&id,Memory&mem,const Control&c){
    using namespace pair709;
    int flags=c.flags;if(!eligible(s,p.a[k]))return 0;
    bool give=reach567::kind(p.a[k])==1;
    if(!give&&(!(flags&8)||near(s,1-p.a[k].plan.r.kicker)>=2150.))return 0;
    auto menu=make(s,p,k,id);if(menu.n<2)return 0;
    alignas(32)float ref[224],x[224];
    encode(s,p,menu.a[0],ref);auto base=infer(ref,ref);int pick=0;float top=0;
    for(int i=1;i<menu.n;i++){
        auto o=menu.a[i];int type=o.kind;
        if(type==1||(o.run&&!(flags&8))||(!give&&!o.run))continue;
        if(give&&!(flags&(type==0?1:type==2?2:4)))continue;
        if(type==2&&mem.wait715+1==s.t)continue;
        encode(s,p,o,x);auto next=infer(x,ref);if(!next.clean)continue;
        bool worse=next.room-base.room>.105f&&base.room<.60f&&base.door<=next.door&&next.goal+.015f>=base.goal;
        if(give&&base.clean&&!worse&&((flags&32)||((flags&16)&&next.goal-base.goal<=.06f)))continue;
        if(give&&(flags&64)&&ref[56]-ref[57]<=.1f&&base.room>=.5f)continue;
        if((flags&128)&&o.run&&next.window-base.window<=.045f)continue;
        float val=next.value-base.value+c.prior*std::min(0.f,proposedScore[o.j]-proposedScore[k])+.24f*(next.receipt-base.receipt);
        if(give&&(worse||!base.clean))val+=c.bonus*next.avoid;
        val-=give?c.margin+(type==2?.038f:0.f):c.runmargin;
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
        if(s.left<=64)pose=method686::assess(s,p,j,method686::Setup{.18f,.45f,.18f,.30f,13,64,10,3,1,.105f}).id;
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
static const Tensor<288,16> linear(U"𪣲򃴒󈏳󡚗󲏊𔢇񍹲񼼽񎁞󃭅򻯃󒁤񪏫󍌫񎨪򥤾򻋉󣤡񋞓󹈽򵏑񌵲񎎰􈄽𨑄򳷲񳐣󎲩򄎡򂹢񊈯𼈺񣧭󣫜񢫓򱠕󒎭󃂎񊝅󴰺󴫊󓩩󒢳򭹣󰎭󭨯񋡷𔜻󵑆𣩽򰠣򰐅𒀿􀴄𔁿􀈄􏀠񐃽𖂰򀯹􌁐򠋾𖿠𠜊𓀰𠈀𗀠񀐀𐀐𐄃𐀰񀄃𐂀񀌄𐀀񀀁𓀀𰇽􏿐򐗿𑀠𠌎𑀟􀀁𑀠𠀁𐀟􏴁𓿰𠄁􌾯󏳾􏀏񰀅𘾯􏳻𓀰𐓿􌀠𠨁𚀏󟨂􏾿􀏼𓀀𐃹􏁠𐏿􍀰𠈁𓀠𰀆𑿰🴀𐀠𯸁𒿰񀀃𑿀🿻􏿠𐋿𑀠𰈂𓀐𰃾𔀯􀄂𑀟􀀀𒀐𐀀𔀐𠀀𐿰𐈁𒀰𰄂𑀐񟼀𑀠𐈀𑀐𰄀𒀀𿸂𑀐𯻺􌾏󯬂􇀟󡀏􊀯򿰁􏿯􏻾􍿯󿿽𐿐刀𔀟󐇽𕿏􏼀𐿟􏼁􍀐𯼂𐿿􀀀􏿐𿼁𑀀𐀀𑀀𐈃𑀀𰈀􏀐𐐄𐁠𐧽𒿐𠈈𑀠񠃾𑁀𰘁􋀟􀐄􊀰𰈄𐀀𐀀𐀀𐀀𐀀𐀀𐂀򏼈􍂯򐌃􎿯頋𖿐򀓾𓀠򿫷󾀿󡇰𓁯󿯺𑾠🔂𒿠𿬃􏀯򰃽􍀟󐃾􎀟󐀁􉾿􏴀𕀟󠇾𔿏󐈂𑅏󿼂􍀀𐀀𑿿刔𑀏󠄂𐀏􏼀􏀏󯼁𐀏􀄀𑿰刁𐿰𐃿𐿠𐄀􍀏􀀃𐿐🸁􍿀𠈁𢿯󰃽𑀐𐄀𒾿󰀁𐿰𠄁𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐔇𑃟󿰆􌆟􀫶𡿐򐋼𔁠񀠄𘀠񐇹􈃀𰐇𐀀𐀀𑀀𐄀􏀏􏼀𐾿򠃺􏽿􀗵􏀿򯰄􊀀𠘇𗀠򰣽𚀟󠗿􌁠񐘀􊀏򠏷􎿠𐓳􎿿􏨀􍿏󏳻􋀀刈𒀀񏳽􋿐𿰃􊿠񯼀𐿐񏷽𓁯󿠀􈿯󿴂𐀟􏬁􏾟🌉􃁠𠜈􀼿󀨃𒽀񿿼𖀟󰇺􌅱𰇼􍿯􀃾𑀐𐏿𔀐񠄌𖾰񠀁𑀐𐈀𑀏􀃿𐀟􀄁􏀏刟􎿐🸀𑀐🸁刟刟􏿰𐄀􏀀🼁𐿰🗴􍼠򠜂𒆟󿤄𘿿񰋼􎀟󐈀𓀿󠀀􎀯󿸂𑀐𐀁𒿠𠈁𒀐𠀁𐁟󿧾􈾿󟫻𑀐𯴃􎾟󰀂𐀠𐄃𑀟􏼁􏀀𰀀􏀏􏻿刟􀋽􎀏刞𐀠𐄀𑀀𠄁􏀀𐀂𐿰𰈁𒀐𠐈􍀀𐔁𒀏􀃿􏀐刁􎀐𠇿􏀀𠀀𒿰񠋾𖀟􀈁𑀠𐄀𑀠𐈀𐀰𐀀𓀀𠃿􏀐𐄁𐀐𠀀𒀐𯼁𒀏󰃾𑿯󿼀𑿏󰈀􎂐𯜂􉁯򟰄𑿿󠔀𑾀򿳴􌽐񀛭􎁐𑯯𚿿񿼇𒁐򾿮𚽀򠧦𒃰񠗳􃀯񿻬𛿿񰀝𝁰🌂𕁠񑀄󾁠𐘅𞄏򰤉𓀟􏼀􏀟􏼁𑿰刁𐿰𐃿𐿰🸀𐀀🴃𐀏􀇿刟󰇿􏀐𯸂𐀟􏸁𑀀𰀁𑀀𠀀𑀟􀄀􌀐🴃🿰𞻥􈿐򯳽𒁏򿟹􊾟󟬠𞀰𿬀􌾐񰐀𘀀󏼁𝀀򰗼𔁿􀄀􏀟􀀀􏀐𠀂􎀐𯼂𐿠🻽􏿠🼀𒿐𐃾􏿰🼀𐀀𐀀𑿰𰃿𐻯򀟷𛁰󀳣󯀐񰗬􄂏󿼁􍀠𐈃􏀐🼂􏿰𯼀𐿰𠇾𒿿􀈀𑿰𐀄􎾯󯧻􌾿󀄁𒿐񏻺􏀀𰀁􏀐𰄀􏿠𯼀𒀐🼀􏿯刞􏀯󯸀𐿿󰀂𐀐𠈀𐀀刃𐀀𿳿𘁐񟨋𔃠򠀂𑀠𰘁􏿰🸃􏿰𠄁𒀟􀃿􏀀𠄁𒀿󰋽􏀀𯼀𑀀𐀁𐀠𐄂𐀀𐌀𑀏􏼀𐀐𠀁𐀀𠀀𑀀𐈁􎀟􀇾􏿰𐇼􎀠🼅𓿀񟸄􇀐񀃿􌀠𰏽𖿏򿳹𐀏🤁𕃎󐯿􉁐󀄍𖻾򀏻𘃝󰘏𙀰񐃻𔽿󏷲􎀒񀠊𑀏󟌃𥃁🀌𞀟򰐐􉀀񑇿𐀏􀃾𐀟󰀁𐿯􏼀𐀏􏼀𑿰𯼀􏿐𰀀𐀏􏻾􎀟􀃾𐿐𠀁􏿠𐄀𑀐𠀀𑀀𐀂􏀐𯸁𔀰񀈄𒀰🸅𔀀𰓾􍿯󐀂𑿿󠀆𔀀🷿𐀏􀇿􊀯󠇿􏿰񀀀𐿯􀇽𑀿󰇻􏁀򐋿􎀐𠄀𒿰񀔁𕀐𐨂𑀠🯸􍽿􏨂􎿯󰋪􈀏򟻼􌀏󏿽􇀿򯼁󽿯󿫿𑿏򏫾􈽠𿏿𑾟󠃼􋿠𠐃𓀠񐈃𐿠񠓿𒁏󿷾􌀀𰇿􍀀񰐀𐿟􏼀𐀀🨂􎀟刟𔀏􀇿􏀏󰀃􍿿󏸄𖀟􏼀𑿿􀇿𓁐𐔁𐂰𠄁𐾿򟻹􍾠񏬅􏀟🧿􈿯􏯽􇾰🗾􆿰𿇽􎾟󐛿􉀯󀃷𑾿󿻽􍿰🨀󰶍򽗩󩀞񿔂򸿎󭟝􄀱񰬒󰃁򢜈󽊁𠸇𢿑򑰋𬙇􉳴𐓒𡯮𣄽񝼈󱿟򝀼󔯱𘄌􆴰񮣃󠯝󐔘󭨏󕷎𣃌񞓈􊏟򄃵񑁯𯳜񎼑񿨲􉀰򐀈𑀐󀄁𐺠🸁𗿯󰇾𐾰񟬂􎀏󯫻􎀁򴈯񡈤􄺁󢺮𓰖󹒂񯗹𓾠񟴅𖻭򠇻𖼟򀐁𐿿􏼂𐀀𐇾𕀠𠃿𑿿刟𑀀𐄁􎁐𠄀􏀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𑀈􄁯򁃮𜿟􏜅􁽀񿗬􄅟򰛹𭾏𐋰𵾰񿠌𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀􋿠񟬃𑿀򟴃𓁿󿻾𓀠𰀀􏁯􏸀𑀰𿸂𑿰𰈀𒀐🸂𑀀񀇿𑀠🳼𑿐𯴃𑿀𐈆刟󠄂𒀀𰄀􎀠𠀃𑿰𠈀􌿀𯴁􍀰𯰀𒁯􏿽𑻟򀻹𚻡񯌄𒂯򱄎􉃏􀀁𐀏󰏿𑀟󀈁𑀀𠌂􎀯󰓼𒀠🸀𒿠𿻽􏀯󰇾𐀠𠇽􌀀🸁𑀏􀃿􎿿􀀀𑀟􀄀􏿠񀘃𖁰𠟼𐁯􀓾𓁟󟼄􏀰𰔀𓿟󯰄􏿰񀀀𐀀𐀀𐀀𐀀𐀀𐀂􏿯󯴆􎀠򀇷𕿐刂񚁫񰒭񐶟񏌃􈼑񐤄󊁠񯴂􌂏򏴃􍀏󠟿𓿐򰛾𘿀򟳸𔀀𰯻𑁿󟻼􏿟󿨁􎿠𐇿𑿯󟼂𓀐𿼆􋿐񀃿𑀠𐌀􏿠𯼀􏀯􏼀􏀀𐃿𐀐𠀀𐀏􀄁𐿿󀄀𑀀𰐁𓀠񿼂𒀏􀇿𒁀𯻽􏿠馧𓿐𐇿􎀏󠀈􌽿󯟥󱀠򀏳𖺯񿷶𔀏󐏿𔽯刖󽈐🠂􎂠🣿􃾟񏘀𑅀񯠀􏽠𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀🻾𑿯􏴄𑿿􏼄𔿿󰃾𑀠𠌃𓀀𠀅􊿰𰄃񒌭󣓨􌹞𔄴𤶏񯤮󷀠􎣼𙿡񱆥󊿠􀨉𔀐𰌃𖀠𐃼𘀀򿴁􎁐𿻽𑿰𯰂􏁀񟴁𑀯􀄂𐿠刁􌿯􏸁𔿟󰃾𐀀𠄀𒀀𐀀􎀐𠀁𐁏󯔄𓾏򀧜􌿯󠗸􏾰񀇾𑿰𯼃𐀠𰈁𑀟􏻿𐿐𠀁𐿏􀋿刟󰇿􎀏󿻽𐿟󟼅𓿐𯻿𓁐𰔁𒀏󠋿𑀀𠌄𑀐𠀁􏀏􀃿𐀏􏼀𑿰𠀀𐿰𠇿𐿰刀𐀀🠀𙀐򀐊𚿯򿔉𐿀𐠆𓿀𿬄􌿰𠏿𒀐𰏼􎀐𰀃􍿿󿷿􏾰𠄀𒿯􀈀𒀐񀄀𐀐𰈀𐀯󰀂𐀠𐈂𐿰𰋾􏀀𰀁𑀐𠃿𒀠𐄁􍀀𠇻𑂀񐬀􍁀򿻻𕾿󰌇󽾠󏨌􉿰🷿𔺁񀟹𝀟񟏱󾼮󿋶􏁮򿣵􂼠񀋿𔿰𞷷𤿠򏌎􎀯􀜅𔃯򠨋𒁿򟓼􄽰򏿽𑁐𐐀𗿰𿸄𓿯􀄃𐿿􏼀􎀏􏼀􏀟󰃿𐀠🷿􎀟􏸀􏀐𰈀𐿠𐄂𑀐𐈁𑀀𐛽𑀐𡃽􎃏񬌄𐒖󑼊󬄐򿧰𧉡󁤚🄸𬧵􉅐𑀝􋿰񀀅􋁀񏨂𐁿󰋿𔿏􀋿𓀐𰃺􌿟󀋾􎀯􏸀􏀏􀀀􎀐𰀀𐿰𐄀􎀏􀄀𐀀🸀𐀀🼄􃻟񏻭􊽂󱼊􁁐󟣵􏿯􏻾𐀐𯳾𒀀刂􏀠𯼀􏀐𯸂𒀠𯼁𑿰񀃾𒾿􏿻𒿠𰓽𑀏󠘅􏁯􀗼􍁀🼂𐁀񿼁􏿰刁𐿠刅􏿠刁𐀀𠀀􏀏󠈀𑿿􀀀𐾰𐛻􏁠񐃴􉀏􏰀􍀠𐀀刟初􍿯􏸀𑿰𐐂􎀯󰋼􎀠񏷿𐀰𿻼􍀯󠋽𓿿􀃿𑀀🴂􍿰𿼃𐀐𰄀𑁟刟𒀀𐀀𐀐𐀁𐀐𯴀𐀏􏳽􍿏󀐂􍀐򠜉𐿏󿯻􎾠🰉􉿐򏰇𢂿󀄄􈼟񟜈𠀍򰈇𚺐🧶􈀠򐈇􉃐񰌂􇿐󰠁𘼰𐧻𜺿񰸅𖾿񲟽􍂠񀐀𕀀񀏿𔀟󿼀𑁀𠃿􏀏􏻾𐿰🼂􍀟􏼂𑿰𯼃􎀀𐄁𑀰𐇿𑀐𐇿􏀀𐄀􏀰𐀁𐁰𯬂􋂏󐄅􍿁򏟼𑾠𐌀𑀿􀌄􏀐򟬅𐀠𰀂𐀐𰃺𔿰刅𑀠𠄁􎿟󿻽𑀯󀄅𖿯󟻽𑀟󯷽􏾀񏳿𘁠򟳿􎾯񿿹􍽠񏿴𑂐刎􇿯󿫾􇾿􏷼􊀠񀏺􏾯󐤃􋁯򐏹𓂿􏫿􊿰񏨈𑾠񏨇􌀀񿷼𧽿󠋺𑁀𐄃𐀰񀀁𘾰񰄃𒀰𯰃􏿯󀈃𑿐𰀁𒿠񟻻𐿀𐀂𒀠𠯽􍿿󐐇􏁟􏻵𘿯󠠂𙿀񟿸􇿯񰃸𓀾󀄋􎿿􏜁􌿠񐄃􉀠񰌂􉿯刘𓿯󿳶𓿟񿷺𐿟򠀀􌿷􃂵񀬣󻿵𱾑򑖁𥍊􏣰􍼿񝣆󲶀򼩁񂻯𯭰󵠟򨄌򻮏󟐥񷲞󮺁񦟱򧼞򏋯󟴾򑺱򤥿𨀰񰜌𕁀񟴊􏾢񟯱𙁐񍫨󹶌񿯌󬾱򏻝򏷾𠔂􌀏󐫽􏿰🿽𑄐𯷸􋁟򠌃𕁯􀏾􈁐🬄𮺋񬲳󹪝􍧺𔦔񐷙󐉑򏔔􂂯𮴼򏿑𾰱𭽏󿸁􎀟􀈀𐀀𰌁𐿠𠀁𑀐𐇿𑿠𐈃𒀀𠇏􂊿񡷑𼃡򯸗𘄏񞼣𕿠񠣺𦺰񛬀𐾯𑄀􌿿󿷽􏁯󟻻􏃯𐐅􍿰񀃴􃿀󟬅󻀏򟨃𐿯󀬄􉁏񿯻􇀠𰰅𙂀񏣫􅁯𐧫𲂐򠀏𜁟𯘍𓾯􀓻𮼡򋠁􉾯򱃿􍿯󯳼􏁟󟷻𐃿𠐅􌿠򰤆𞽿򠋴𲀟󐤈𔂏󯷽􋿟󎴏𒿯􀄀𘁯򿸁𒀐𠀂􏀐𠄂􌀐񠈁𑀏􀃿𒿰𐀀𐿰𐐀􏀐𰐈𕀐𠄄􋊏򏣰𔀭󟔟􋄾򢐇􇁒񡜏𘽁򿛸􋺰𰛺𠺠🬄𚂏񏼂𖁀򀌂𘿀񿸂𔿏􀘃􎿰𯼁𑀐𠀁􏿠𠃿𑁠񰀈􎃀󐈁􎀰񏻾𖿱򀇭𞺎󿀗𜿐򾔏𠀾󍓴𦼐򛩨􂀏󯲢񑾮󑮃􄖼𶛫񷌍򀟦򺸠󮉢򱂦񯩯𛑁򭳹𫑐򐐉񶰞󴈀񃄦󰼓􍽀򆋯􄍏񀔓𕄁򒌂𔿯򐜋𓁁𐈈𓀐񀤍􏂰𯳙𓿀񰌈􋼏򟏸󺿯𐀀𛽰񟧲𛁿򰃿𒸠񀔀𗻮􏼅􊁀𯴅􌻠񿼇𐿠刐𑿑𐟸𗾲𾨃𗁟􎔂𚁿򄐂󈽛󱊷󦅃񟴂󟆰񋼥𜺑𮠛󹼱󱇯􎁀񁃩𐀀𠀀𔀐𐔀􌀏򿸀𐀀");

struct Policy{int flags;float margin,tol,prior,relief;};
struct Value {float net,pt,goal,bell,dom;};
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
    linear.run<false>(d,v);

    float m=std::clamp((left-14.f-behind*5.f)/45.f,0.f,1.f);m=m*m*(3.f-2.f*m);
    float a0=v[1]-v[2],a1=v[3]-v[4],a2=v[5]-v[6];
    float sum=1.32f*a0+(.75f-.39f*m)*a1+(.10f+.085f*m)*a2-(.085f+.10f*m)*(v[7]-v[8])
              +(.08f+.05f*m)*(v[9]-v[10])+(.09f-.025f*m)*(v[11]-v[12]);
    return {.21f*v[0]+.49f*sum+.9f*(v[14]-v[15]),a0,a1,a2,v[13]};
}
static int decide(const Frame&s,Pool&p,int&k,int&id,Memory&mem,const Policy&c){
    if(!control732::available732(s,p.a[k]))return 0;
    auto m=control732::shortlist(s,p,k,id,mem);
    if(m.n<=1)return 0;
    alignas(32)float ref[204],x[204];
    control732::inputs(s,p,m.a[0],ref,nullptr);
    int chosen=0,dribble=0;float best=0;
    for(int i=1;i<m.n;i++){
        auto o=m.a[i];if(o.kind==0)dribble++;
        if(!(c.flags&(o.kind==0?1:o.kind==2?2:4)))continue;
        if(o.kind==0&&dribble>1&&!(c.flags&8))continue;
        if((c.flags&128)&&ref[57]>=.92f&&ref[198]>=.42f)continue;
        control732::inputs(s,p,o,x,ref);
        if(x[201]<=.5f)continue;
        bool relief=ref[201]<.5f||(x[198]-ref[198]>.105f&&ref[198]<.75f&&x[199]>=ref[199]&&x[194]-ref[194]>=-.06f);
        if((c.flags&16)&&!relief)continue;
        auto r=estimate(x,ref,1200-s.t,s.scoreDiff<0);
        if(r.goal< -c.tol)continue;
        if((c.flags&32)&&s.scoreDiff!=-1&&r.bell<-.015f)continue;
        if((c.flags&64)&&r.pt<-.006f)continue;
        if((c.flags&256)&&ref[201]>.5f&&r.dom<=.18f)continue;
        if((c.flags&512)&&o.kind==0&&x[18]<ref[18]-.125f&&r.bell<=.015f)continue;
        float v=r.net+c.prior*std::min(0.f,x[192]-ref[192])+.075f*std::min(0.f,x[27]-ref[27])+(relief?c.relief*r.dom:0.f)-c.margin;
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

    phaseEnd=net.n&&net.cfg[54]>0?int(net.cfg[54]):440;
    bool requestWave=false;
    if(net.n&&net.cfg[62]>0&&s.scoreDiff>=-1&&s.scoreDiff<=0&&s.left>100&&s.left<=int(net.cfg[62])){
        int rhythm=int(net.cfg[45]);
        requestWave=s.left>=112&&(!mem.wavePlan||rhythm==3||(rhythm==2&&mem.wavePlan==2));
        phaseEnd=requestWave||mem.wavePlan==2?1200:mem.wavePlan==1?100:phaseEnd;
    }
    if(net.cfg[18]>0&&s.scoreDiff>=-1&&s.scoreDiff<=0&&s.t+s.left==1200&&s.left>100&&s.left<=int(net.cfg[18])){
        phaseEnd=1200;requestWave=false;
    }
    int flags=net.n?int(net.cfg[2]):0;
    Discovery d;Pool p;
    cold137=false;turnCount=-1;enrich137=turnGrid=false;arc::attack147=true;
    d.extended=net.n?int(net.cfg[20]):0;
    if(net.n&&net.cfg[3]>=4)p.limit=std::min(N,int(net.cfg[3]));
    else p.limit=24;
    bool timed=business(s),late=timed&&s.left<=100;
    // A mode selects a receipt contract. An ordinary pass may go to a runner or to the same player.
    int plan=timed?(s.left<=29?3:2):0;
    d.collect(s,path,mem,(flags&2)?Model{}:net);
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
    if(net.n&&net.cfg[22]&&solo(s)&&s.left>=12&&s.left<=105){
        int who=available(s.p[0],s.b)?0:1;
        auto base=d.wall.any()?d.wall.r:d.move.r;
        rebounds(s,path,who,base,pol,d,net);
        for(int i=0;i<5;i++)emit(d.body[i],5,plan);
    }
    if(net.n&&net.cfg[42]&&s.left>=2&&(s.b.vx||s.b.vy)){
        int u=available(s.p[0],s.b)?0:1;Route side{};
        double gain=turn::changeSide(s,u,side);
        if(gain>=0&&side.kicker>=0){
            Act z{};
            if(materialize(z,s,path,mem,pol,side,4,plan)){
                V target{9200.,s.b.y>4000.?3100.:4900.};
                int j=1-u;
                assign(z.action.team.a[j],roundedAccel(unit(target-s.p[j].p-s.p[j].v)*40.));
                z.action.next=previewBall(s,z.action.team,z.action.goal);
                if(sq(z.action.next.pos()-(s.p[u].p+s.p[u].v+side.required))<=250000.)p.offer(z);
            }
        }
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
    // Couple the ball decision with counterfactual support and timing commands.
    Route base{};
    if(d.attack.any())base=d.attack.r;
    else if(d.race[0].any())base=d.race[0].r;
    if(base.intent==Intent::Pass&&base.kicks()&&!(flags&4)){
        if(timed&&s.left-base.ball.t>=8){
            add(base,16,1);add(base,17,3);
        }
        if(base.kicker==base.ball.who&&base.ball.t>=5){
            int w=1-base.kicker;
            int j=norm(s.p[w].p-s.p[2].p)<norm(s.p[w].p-s.p[3].p)?2:3;
            Route q=base;q.dir=joint::tangent(s,w,j);
            for(int mode:{3,1,2}){q.run=mode;add(q,19,plan==1?2:plan);}
        }
    }
    for(int j:{3,1,2,0})emit(d.width[j],22+j,plan);
    if(d.extended)for(int i:{2,1,0,3}){
        emit(d.old[i],22+i,plan);
        if(d.extended>=2)emit(d.latePush[i],10,plan);
        if(d.extended>=3)emit(d.gate[i],6+i,plan);
    }
    if(!p.n)emit(d.move,14,plan);
    if(!p.n)std::abort();
    p.inspect(s);
    safer274(s,path,mem,pol,p);
    // A committed ball turn competes in the regular pass, support and
    // deadline tournament. It owns its acceleration until release.
    int before=p.n,capacity=p.limit;p.limit=N;
    if(1200-s.t<=235)softPool(s,path,mem,pol,p,plan);
    p.limit=std::min(N,capacity+p.n-before);
    p.encode(s,mem,d);
    int winner=compete(s,path,mem,pol,net,p,d);
    if(net.n&&net.cfg[56]&&s.left<=int(net.cfg[59])&&s.left>=8){
        int best[2]={-1,-1};int initial=p.n;
        for(int j=0;j<initial;j++){
            auto&v=p.a[j];auto&r=v.plan.r;
            if(r.intent!=Intent::Pass||r.ball.t<3||r.ball.t>=s.left||v.receiver!=r.ball.who||v.due!=s.t+r.ball.t)continue;
            int f=r.kicker==r.ball.who?0:1;
            if(best[f]<0||proposedScore[j]>proposedScore[best[f]])best[f]=j;
        }
        p.limit=N;
        if(net.cfg[56])for(int j:best)if(j>=0&&!p.a[j].plan.r.soft&&(j==winner||(net.cfg[56]>=2&&proposedScore[j]+.14f>=proposedScore[winner]))){
            for(int k=1;k<=8;k++){
                Act alternate=p.a[j];alternate.meet=k;p.offer(alternate);
            }
        }
        if(p.n>initial){
            p.encode(s,mem,d);
            winner=choose(s,net,p);
        }
    }
    if(net.n&&(int(net.cfg[26])&1024)&&s.left>=2&&s.left<=18&&s.scoreDiff>=0&&s.t+s.left==1200){
        int kind=int(net.cfg[26]);
        bool free=!(kind&2048)||!p.a[winner].plan.r.kicks();
        bool safe=!(kind&4096)||s.scoreDiff>0||!closing::flight.possible(s.b.pos(),s.left);
        bool idle=!(kind&8192)||(p.n==1&&!p.a[0].plan.r.kicks());
        if(free&&safe&&idle){
            int index=p.n;
            p.limit=N;
            if(outlet220(p,s,path,mem,pol)){
                
                p.encode(s,mem,d);
                winner=choose(s,net,p);
                if(kind&16384)winner=index;
            }
        }
    }
    if(s.t>=whistle437::S){
        auto &m=whistle437::menu;
        if(p.n>64||winner<0||winner>=p.n)std::abort();
        m.n=p.n;m.best=winner;m.solo=solo(s);m.when=s.t;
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
    if(s.left>=20&&s.left<=175&&s.scoreDiff<=0&&s.scoreDiff>=-1&&reach567::kind(p.a[winner])!=3){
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
    winner=choice601::rank631(s,path,mem,pol,net,p,d,winner);
    int new686=p.a[winner].meet;
    {auto m=method686::choose(s,p,winner,method686::Setup{0.18000000f,0.45000000f,0.18000000f,0.30000000f,13,64,10,3,1,0.10500000f});winner=m.j;new686=m.id;}
    head715::choose(s,p,winner,new686,mem,head715::Control{47,0.030000000f,0.200000000f,0.110000000f,0.160000000f});
    adv740::decide(s,p,winner,new686,mem,adv740::Policy{47,0.035000000f,0.040000000f,0.100000000f,0.100000000f});
    int k=winner;
    auto result=p.use(k,s,mem);
    mem.meet=new686;
    auto&chosen=p.a[k].plan.r;
    if(chosen.soft){
        mem.softEnd=s.t+6;mem.softA=chosen.required;
        if(s.flip)mem.softA.y=-mem.softA.y;
    }else mem.softEnd=-1;
    if(requestWave)mem.wavePlan=margin212[k]>net.cfg[43]?1:2;
    auto&finish=p.a[k];
    int clearMode=net.n?int(net.cfg[55]):0;
    if(clearMode&&finish.proof>=2&&finish.plan.r.intent==Intent::Shot&&finish.plan.r.ball.t>=3){
        mem.shotEnd=s.t+finish.plan.r.ball.t;mem.shotPlayer=finish.plan.r.kicker;mem.shotMode=clearMode;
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
    void generate(const Frame&s,const Memory&m,const Motion&act,const Catch&f,bool encode){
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
        if(encode)for(int i=0;i<n;i++)features(s,m,act,f,i);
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
static const Tensor<128,48> layer0(U"󐖭򃱝𰫛􍃘󈐇򴇇󐴂񖁀𨇊𣿈񔳫􎲬򐯫񴖘󎻓󀵀񎼣󴀫񤵓󽖢򇰍򔪶񎵡𬝀񶥴􌂐񼎤𞶓񖰃󎆺󏫨󼏀򀒂𓼹򛡌𑭝􃏳򘽵󏒼񹗀𜍲񛾛𥆄𐬴񨏷󾯪󏐾񋖿𔁪𳺛󩐔𜢐󞏲񅊗󐲒󑅀򉍝󋿅񥆃􁏥񳰃񷵖񐷎򗵀𧺪󣾌󮂤🨯󈏹򛰵󐄍󺀿򕲙󌁃򥨻􄝋񷐍񻐀񌟸󓘼򇷠𓱢򼱓󌭝񴏆𠯚񋞅񍐻񬙢򳱡򽻃󀀤񩏍𒫽񋢝􀰼򷶔􃰵𹆣󐴽𞏂񧾾񋅾򯬻􁧊󳬮󢁳󕎂𘏊򶶴񋮱􈌼𷼭󓬠󍓃󚉷񇏌򆐛񌮫𽠻򜅣󣳊򩇓󓢈􍎽󀖣񋉼򵀼𖽇𳲡󻆳󐥺𫏅󬧳񋘍񠔼񂽣񳰥󍑳󓡼񈏋𻒄񋔵򃰼󮲎𓮘󒈃󕓌󇎺󢨢񌧅󫠻󬒭򳯶𜻠𾣬𡽍򟇘󠽎􀠖󻃾򠬇󼆡𞯮􎿰󀣵􅿐򒟍𪀟򿆲􅸑򑀏󺄌󑐨𷽄𓘭𚅣򐧽󯾣􋶒𱁫򐐺𦱲󅰥󛊥򀧚𧭂򁌠􋷤򰼛󅓟󥲣􏁎󐌃𐀿󱀁􇾯󑈇𙻰𠌈󲿠񟷶􏾰󿫧𗀐𿣵𚿟𐇴􋾰򰜄􊂟񀄂󽌏󐈍𗽏򀷦𐿯񏇷𕁢𐘅󹄁𯏼𔁁񏜇􈀐󀤌􍾿𼗹𕿿󱋾􄀟󡫵􏾿񰌍􇃐󰼖􉊐󁨛􍯀񁌆𙸠𿠑􉺯󠿰􂃠󝰁𔺏񯷪􏇏򯤂𓀑𠣺󾁏񯴇􌁟􀓼𛼡𿴃𔿰񐇹𘀐򐘄𒀰򏔍􇁀𠌅􊁞򮠈􈁲󞀴𮽒򡫓򸷫𠣳󬅳𰫢􅆟񯰼󿆟񽣑𺑞𱣳󪁞󿧮􍹢𞇩󧩞󐳈󰸟򛌫𪅯􁸄񣧽񡻪򽬧􆖧񬴬򯏸񓐯񠢶𲽳񼧣𣥝򀘃򻅌𳝣󇀯𐤄󾁯򏷵􍂐񀻷𕁠񀧻𐀠򎿸𔿿򐏻􋾀򟀆􄾀񏔊𒁐𒫯􋂏􀬍􋄠򯌖𒺒񟛻􌀮󰋱𕾞󰐉𙿏򿘀𕀑񀠂􅄠𰐆𠄿񐻾𑿐򏰁𘿰򟼃􎅠񡐖𖻿󁐅􀿡򀛬􃁟񯓶𛀀🈝𒁿񯯷􅄏􏧶􀽟򀟪􎾱򿬃𔁯󯤌𾄡􀀌󶀐򐟪󻼏􏳡𥸏򠗿𢄟򮻲􈸞򡄎𚄁񿗽􇂎𿀄􉻠񐬁􏂿􏳷󻿀򀨀𚁰󏷷𛿟򐃾􍾰󀬇􂀟󀘍􌂏񟬊􂁟􏬃🾡𰇼𗽀𰴋􂿿󞴎􄿯󿧴𕂐򟯿󾁟󱇻􏾟򟐃􉽿󠓷􏀐𰯷𛀰𐤇𙿟􀓼𔁯򏻳􋃁񟐒𑿿񰨂􃅏򠈘􂁿󡀃𛁿􏰇􊂐󟧲􋀠海􅾏􏧺󾀱󏳶󳺟򲨯𻹒𑯬􋸮󯁌𚮟򏨜󼶿󱀈󪽰򟌇𨀑𭓂𷸠󟏊񀵀󽇓𠋏􀐆􎾟񏧽􇂏󏼂𑁿🸆􂁐𯴀􋾏󿫽𕽿􀘆𓾯􏬇𐁁𐈌𒁰🫼􎃯񠈄𕄟򠤄􍃏􀌅𚾀򟇱􎁏򏃺􊾰򏟻󽽰𿋿𛀯􀃽𨁑񠜉􎃠񐿪􂅿򯔏􎷱𯟴𞁿𱔎𞸏󯗿􀀿󱈍􊾯򁫳􋀑𾤊𗂰򱟸􀼀򯰋􋽟󠔍𓶀񏔖􄽰򰈕𖺿𱌌𑆯𡓶􊄏󐛮𜴀𿳾𚿀񑗻𜅿𡰋𥿽򯰏󹽰󀤗󰀰𰔙󻿰񿓢𬅟򽫒𔀮󿤉𞃠󰸓𐀏񠳽𞽠򠗳🇁𾀗󟿰𞷸񇃠󭷸𢊁🰉𕿒򡟢𧵼󯴀𦄀򿫰󽽐򰐎𢺞񰣞󺼃𠧰𛁞򰓭􋆀񾻼𴷀򱿶𮂏񐓝􃂢𢣬𝁮󿈈􉄐򀟼𐀐񾳸𝁰񯿳𥿑򠸩𝃾򡓾􋷟󞳙𝴱𑄖󼼠򂄃󰼠𓄊􋂯󰓯􈁎񓋪􋀰󏷧󲀠𐘓󹆬𮸙刜񰫫󻺑򀃘􀾰򡛪𣃁򑋹𡅀񠛶󿺾򠔎𡶿󮗶󰾰񎼇𧉟񂋽𓸢𯏹􊽡󏰃𝃯򿴈𕾐𠓨􁁠񠐊􎀏񰌖􆾐򠀒𒂏񠸋󽂟򟔁𓂠񰇸􍾮򰋶󥇏􏷨𰾡󡟟󳁟򎚰𣵑􀄠􂀑򼄐󶹓򏘢𛊿󼷷𧀹𯲼𸊮󏳻􉽀󎘋𒿠򾴉󲃐󟔂񞿬񭜂𡀟򁋲󼹎򯋻󥁿񡓴󼋰󰨌𰀁󮜕𭂲򰟲🅐񿧼𕾠񐬀𓄑񮤒𛾠􀣾𢿰񾸀𘂡𞫶􏿞򠔆𑁱刁󹿿𐜂𜽏􀛤􈺀򿓢􊹎𠘆𗇑򯐗𲺯򏬀󾄠𑈇𥀁񡃿𪹿񿸁𐉯񿟲󧻿𑐙𯵞流󹸯񏠓𕀝񿔾𪃑񲜱󲀢򂃰𒼟🫒𲀎򟯰𦿏󠛧􄁏񡇶񓿀񔜆𯻍𜋘󝹢􎏞󱊍򀿯𫑑🃽𢶡󬴴􌊑󯛘󲽭򰤅𙆈𡳿􄁏򁤼󹾞󯷲􌹎󢏷𤁰񠻦󦿀򰷯𣾾򞤒𬄠󾨙󸂐򮨏𨄟󀄂􋁰󀐏𐶠񠈁𗏀򮟻󴼑񰤌𚽏􂃽󗄿󿔄􆂡󐷑󻽿򝳴󭺠񟇮𒼐򐄅𩿠𿇹󿂏󐀁𑿐𠏳𖀐𰐇𔿿󟏻𖾰🯽􈿰񯨄𖀏􀐈􍼿򐀆𕂯󠫽𖾿򰏻𡿏󿠀𐾑򯧸𛿠𰏯𗁯󠈐𖄯󰟭􀀟򀘎􊾯󏷽𤁯򰌜𘇀񐃲𑀏򯔗􁀟򏧺􄀿񿌁𘂟򀜉𙺞󰀁𑀿􀀃𗁾񯰈􄻠🸃􎀁𯗨􉄀񐏾􏁿򾼀􍼏󏿻􍁐𰃹􋀀󠔉𫾀􏨄𓀰񠈃𗽯򟠀􉄐🷿𢀠🳥𕀰󟿽𓂠𠀅𐿯󟘀𑀰񿸋􌿠񟼅𒀐𿧺􌿰🯷􉁯􀄄𔀐𰛸􇾏򠈁𓀟󠻰𒻰򐋯􏂏󐟴𚿟󏄉𔽿󐄆􏀮􀐃𚸰󯴋𐁟󿤅𖿯񿧺􅁰򠄂𠄍𰏴𩷰񯧶􈸏𐠇􈹠󐌒􌈠𡃩𒽿󯿼𡁰󠣩􍼠򿻛􋼞󡫸𠉟􀈆󼼟򯇽𘺂𠣝𣼁򰏺􃅐񿣟𐂏񀴘𓀁􀜑𐽁򎨉􋻭񲋪𞇏󐜁𔃿𾬏𶹡񟋵𳻍񯳽󭄢󀿿𕾿𯸏󭹀󎟸􅃟񰻢𭉎󟧾󖂟󡐔􀇿󾋻󷃰󾻮󭇯򠌄􀈍󒧚𥺳󮬉󹾠𿔻𘼮򕧾𫸝𯼄𖽰񯔝𔇌򮴟􌾯񰸅􎸁𰫫􈻿󰀅𡾀􏇫𡾠🻸􀼿񿼁𔾏򠄐𒀀񰬄𝿟򿋭􊁞񀳸𫿞􏷡𬂡񏃵􇄁񟗴𕁒𭳛𔈏󠋧󢿐񏛇𚾟򑄐𧄠󀀏􍈠򣀙𠆟򠀍𗀟򿇶𐿟򏰂𓀐򯸇􊿠𠌍𕿿󏛽􌀰񏣺􏿐󠰂􏿏󏯸􄻰󀋻􊀰󏷻󳁠󟷻󾾰𐴁􈄰񟄉𡀠򿷲􃿟򰃶󵾠񠟳􉄠󐤁󽼀𰀅􍺟􀬀𑾀𣲼𔾠񐐈𔿠𯯼𒿏􀳽􋾐😂𒁀򐐂𖁿󐃼􏀯󀜉𛾰󯸄􊀀󏤊􍁏󠘘􉾿󰠂𙂟󀿲􇼏󡋲􊀰󿟻􏽾􏷹􆂏󰐅􏂀󁿹􍁿񠀎􏂭󰛱󷿏𿴙𒽐񿼁𝈏򿓔􃂯󯠉𖽿󏬋􌼐🈒𑿟󟸛􎄰򽬈􃽁񐣳𔃮򿷪􉆠򀨖󿂎𰐂𣷱󏜙𣽏򠣿􎼎򮸍􄀑򿰊􍽲󮻛􊷱򰠈𾌸򎘘񹯮󎻖󞛁󬂚򏢿񬱿򝂨􄼟򏊽񴆽򑹵񴛜􈩱𛺳󏻶𲾼򏮙񷾟񋊌𹉏󛠘𨄐󗽱򪩿򭨌񷯑󆠛󽁿򑟷􊪁򱵀𙏴󤐷􀃑񁠑󸻽󱏀󓇬𠋛񢻖𦸲񠓤𘂀򰦵󺴽󠈂𸉠򐌶񂂐󏜘􋰰򐓢𵁯𡣧𗥭򀟺𐀀񐄇𠾯󠇻􊽠񟻿𔾁𐈏𕿿󿜅𗿐񰔍𓾀򐄃𙀏󟋻􇿟󿨀􎀀򐰌𰼞򯧠􄂝򮤍𐻎񟴥􀄰񠬶􃂟򁔀𘵃񰯿󳂐􂐛𜁱𞣽􈭍𲴐𖂀𞘇􃽠򏗹􏀀𰏴𐂯𑈂𑿏󏬓𔿿󏜇􋁏񿬁􁀰𐗷􏿏񯿠􅹮񠋾𒁀𯻽𗾀𠛸𒁿􏗾𙁿񐃿𑿰񐌀𑀠񎻿𓁏󰔀􎿿􏄅􈿠񰇾􌼿𯔩𛻰􀇳􌆟𿣳󰊯𯜄𺽿𽔛𕾽駾󫼁񯬕🼀򏓵􎺠󞼁𯻒􀏻𐂯򠓿𖀏񀌆􍀰𿳶􌂀򟬁𐾀񐄀𒾯󀇶􏁠񐀅𒿠񟰆𑽯󀐁𜽯􀓵𘿐𯰁𛿯􏴁𛽠󟳽𠾏􀋺𓀐򀐃􍁟󿛺𑂱𰗹􉀁𐌃𒼠񡻸🄀򱃼􎈐󟛿󲼟𾿸􏾝񱏼𪂀򏘌𔁿񠀄𓀯󐏷󾽰󟰅􆿟򯐒󽾏𿬂􍄠🤁􋀯򠐂𓂐𰄉𓁀你􍀀򀓿𘁀񐣹􌾿󯳽𖿠񏻷􌿏𐜂𙀰񠘀􈿰𠘅𔿐񐘈𖽀񐃸􏿰𿧿􎿠򿰆𑃐񀋺𕀟􀘂𕄐🷹𓁯򰄊𠾁񿰎𙁁𿼆𛀐񟘃􏂯򎼆􏄏񠳳􉿰󏌀􇾯󀄒𗂐񐃮𑃰򑃼🃠𠘉𔂏񟴅𝼟󰸄𝄏𰴪􁀝򯬑𖁀񰐆􀾀򯠁𕁁򠐎􉁁򰤗𑃑񾯪􌃟󡤚􃼎󱄁𢄁򮳭􍀽𯴊𨿰🴉𞼏󿐌𨽐񏯽𾷁񿯱𫁎򀿹􊄰򌔞򑣬򎟆󻀐𞇶񏁘𡶔󳶦񉚿򱍱󒯑􈇎򳀽񘟸𫪁𾻟򂐱󃜱򡨊򷓨𭑫򑠗􈇂􅇮򓍿񭻳񔏊𮟰󱾏򋪣񮝵󆎞񈄀񿉝񔑿񝤒򣍖򏂆󇿯𧅂򂔮󑊣񀌃𙵝󋐪𯊭󣏒􆀐󢀦􇽯񜬔𗅀򍢁𘺲𠓺󁬃񂦒򰈐򠐀𔀠𠛽𒿟񰋵𗀠򐛹𐀰񰈇􊁀񟼀𗽰񠃲􎿟􏸄􎁐񯜃𗁏󏃻𻼰񑯲󴾠񡓽𠽞񢃥󱆮񀰪󳅰񏃷󹃀󱗑񀁎񾬔🅀􁠍𹽑􀮼󢉏򀸃􍼑𰃺𕿰𯇻􆀿󁼈𚅠񯃿𘁰򰷧𔀀😎􆃑𰇵𓿟򟗿󽾍򿟾𐿟󰀂𓾠𠛾􍀿񠗾𐻀񐠈􋀯󀋼􏀐🰀𙾀񐌂􉁠񿬄𔻰🣸𐿏󏳷𒾠󿗭𨂯𰷱𜁞󰘭􉇯𾨄𗻠񐧨􃆮󽳵𨄟򱬍𮁾󀞢􏼎񲋧񖼐񯸈𓿿򠄇􂀰𿫾𗂏񐄎𕻿𐄆𒀟􀟺𐀏򐘁𑿯򰛾𔿾󠇵􇁏󟷼􇾿󑃿𚿟󐻼𜀯󐻿𒽯𡄆𙁟񠈉􎽰񿬅𓽿򟘁𘿀񟳹𠀿󠈀􌆏󎤁𠃰𾬍𢸟󎇩􎼿񰨌𞁐󁔀𐂡򟇲􏿰𐓵󿾰󠗹𛁏򀼁𒽡񏈎𣀏󠀌𒽏񏯺􉀠񐌁𘂐򯬈𑂀񟰃𚀿􏸅𒿿򏴄􏁐񯼃􎃏򐣼􇁰󰜁􇸗􎷦񲅾򡋥𝁎񭽑􀈟򳿬𥳯󱫥󾿮󯀂𐺒󞐃󼃿􎣇󹇿󟰯􄻠𑃺𽁀􀳵𘁟񿤁𓼁🏥􎇏񰛷𙂐򯃼𗅐󟤂𢺐􀤎􄾯󐼋􋺠𰻿𞂮򲀄􊆟🐑􉄏󾻿񇾎򠌍􋿿𠃾𒿠񯇹𚁟򐓩𗿰񠓹󷃿򿼇𜂏🼌󼅠񐟹𘃀􏨃􌿯򒈉𞀠󐤉𓂿󰫷𒁰𯄃􅁟𑧹𒽟񽨓𒅟􀯨𘀀𯼀𒀰񿯽𐿀𯿼𓂰񿧾𖁀🼀𓀏󰇾􋾏􀃿􌾯󰄀􍿐𰠃𓿟򀀄𓀟󰇹𒾠𐏽􋾿󟴇𒀐𐧾􏀀𰃽􈿐𰗻􎀟󿫽𕀀𿷴𐿐𿿻𒀟򰻹𤁏򯇲𡂟󯼁􏿯􏯳𑃿󐗶𒀐򠗿􈂯󟬇𐻰򿻹􎀏񱄀𘽿󑔁􃿾𧋽𭒂򲬀􊇰𞟚𒼂񿼶󸉏򯬈􁅑󟜁𷹟𓟷𺸡𞰆𯸌󒓥𵿾𠗾􊃯󏏳􏀏򯟵𘀯􀗷𐄰򰈄𕾿򰄁􎽠刏𜁯􀫹𓀟󯛻𒁐󀇿􄄾󮀎􍿠󑄒𒁏򁇿􃀯񀼃𡁏􀛲􎂟򰷹𛼯𠴏𕂞􏰆􁾀􏗼𤁱򏴏𖿰􀄁􃂟񀧿𑂀񏻭􉀐𠈄𐂟񏌂𗾯񿰋𓂐򐫽𐂰𐀒𛄟񐿾􃂀🣼𓿏󏼂􈀟󠄃𓿰🻺􏁟񿼁􎀠񀔁𐿰񟰇􋀿􏷾𓾯𐏶𑁿􀤂𔿿􀛽􍿰𰃿􏿐𯰀𕀟􀌅􋀏􀃽𓀿􏸃􏿠𐀄􍀏􏼀𒿰񟴀𑀀𠏼􎂏򟨁􎁠𠌄𒀯󿸂􍂐🗿􉾿􀜌𐁠🛾𕾰񐣺𑁀🨀𚿠񐀂𖇀򰈵𕾁􏸕𤀭𠻮󿆱򃻳𴆢򿐗𧈻𯌩𨚁𰤣𐿌󂗦󵥏򙤭񓻲󽟾􄺱񞼉𐁾󏯵𔂿򞳻􍄟󐈃𙂯󯤏𒾀񯇣󾁯󠏹􌁯򰈓𔽿󟟿𜁏刜􍿟򀛿􄃏񱌌𢂟󟏭𠁠򐗬􈻠񟣼􌿮󿘊𓀐𾷽𝼿񐌃𔈐󡇫􎾟󁃹𗽠񟐆𙁟󰠃󷾿󰈃􎁏򟷺𚾿󀓻􄿰򀘊􍿯󀃽󵃀򟬎𕽟􀛺􎁀𠓾𑽿󰓿􍿀񟛷𔀀񟔁􈾰🼁𕀠𠛼𐿠񀣽𓿰😂􊁏򐏾𒀀𿸁􍀐񟿼􏀐𰀂𑿯􏴅𑾠𯼀𐀐𠀁刟􀏾𑀏􀄀􍀐𰏿𓀐񟼇􍁐𯜃􍁟󏷻􏀠񀃵􇿏򐓺𔁏刎􉿀񏬁􊁟󀤂􎀟􏷻𔂏󯰁􁿮󐏲񤺱𲜓󳼮򱸞󾶑󾰉󴉱󒛭𒿰񡋽𝉾𠈂񀇐󑌖𖀏񯯻𚁒񟈎􇁎񑗲󽼰򏐇𕽁񏜂𚼟𑔍𗀠🴁𗼏򀟾󼿐刄𑁰𿳳𖾯򟐋􈾠󟓻󽂯񡃺𨂀񰗻𖁯񀓵𕁁򀬋󽿀񏷵􍿰󞻸𑀀񏫹􏀿򰴀𙾁򀓰𗁰񟘁𐁠𠳹􊀀󀠅􉂏򐌀𘀠𿬀􇾯񟳾􌃏􀜊𜾯󀋼􊀀𠌇𑁟񟷿𒀠󟰇􌁏󐏿𔀐򀄃􎿐𐈂􏁏󯷿𒀏򰟼􋀯󠔃𔿰𠄊𔀀񏴇􎀠🷿􎿀񀀁􎿯󠈂􏿯􏷼𑀐𐄂𐿐񀈀􍀰🼀􍀿󐌁𑀐𯰃𒿟􏰅𓀏񟳻􍁀񏤀􏀏􏬄􋿁𐓾􆀟򯿸𖿐🻷􎀠𿬁𐽯􀈄􌁀򿬈􇾀𐇶𕽿󟣼𘾯󐛽􏿠𮘊𖀏񐋼􃾯󯠂􋁟󞬂𓀠򠠂􌂀񏠀􄽰򿌇𒿠𐋧􎃐񠈒𔾿򰨉􃂿󒄍􄽯񯯮𗀏􏓽𘆀划𒽠񠧶􏁁𐋸𜽐񾯳𘁁򱀙𢽑𐏶􇁁𯳽𐽿󀌔􏽟򠧰𜾠񐄝􊀟򾸋𞀏򏤖𑃐򁀃𘼱򿛵𤀾󞐍𑻏𾰁􉽀򀠐𨃣񐓿􋆎􎜉􊁯񎫧𛁀𐜄𔾟򟓵𙺞􏤁𖽐𐨀􀽰񟜀𕽏󐯿󸁠𰀀􃿠񰓹𒿯󯷶󾀐񿯼𑂿򰀆𙿾󟐀􂁟󟷴􀽟󟐊􄂐󰧹𜽏󾳰𽿯򏇻𚽰󀋸𓾠񟴍𕁏򎬃𔿰🤎􏁁𰗷󷀐󰈛𚿟򏰓𔾐𯻽𗄀񯟶󿻿򿋹􎁏󿓶􇁯𣢧􋽰􀷸􋺰񡈄𤼐򿔘𓀱󿧸𙄮󏐉􍁀𞸛𰷰󰈘􌽡񀷵𘾠󐌂𐽡𐐅𠽏򏷕􈁏򮰋𨀐򏐇𐁏򰘉𑽰𯔅𜿯𐈎􏾐𐄅􋁐񀓶𖽞򟬅􌃟񠗼􏁯򀋰􏃏򀈃𧿿񾋸􆁰񰤅𑂯󰃼󿺠򿻾𛽟𯜄𓂏񠬇𗂿󯿵𒼰񯠄𧂱𐻬􆾿󐤄𔆀󏟻􇆟󰀆􍁿򾻰􆂎󟏽􆀀󞸍𓽐򏗯𒀟󯜒𓀿񾌏𓁏󟰕🁰򿼈𛹯򀨀􁿯󰏲𓀠󿗹𚋐񁤉𝀏􀐂𔃟󞋽􏼿󰧺􁴀򀏶󪁏񮛾􋀰򠠀􋿐򯴋𒀠𰟴𘀀򯯽𒾀񟸀𒾏񟧶𗀏򟯰𒁀񏠐𖁟󿳷𚂀𯗲􅿟𠇽􍀿򠠍𔽎󯀜􍼰񿨀􊾰񐏸𘁱񠸂𖿏񀣸𐿁񠤊􎄐𰛽𕃿񁸏𒁯󱬉􄁀񐌁􉁟񿓶􇿐􏟼􌽟󿬊𖽐񯏿􊀿󠋶𘁐􀄍􎀠񿔄𘁐􏓻𔁏񏣳􁾾񀨌󱀱򀗷𙁀񐬅𚿰𰓻󹃁񎤝􍾠𢇻􎿯񐬒󺏞򈵑󄬏򁹼񡾗􈅶󳁟󊦁󣚷􈇈򑼡󽌢񠽰򮻊񏔏𷾸𥈘𧿗򠹇􀴃􍽯𿠉𑾑𐔆􏀯󏐀􇄰󯷯􍁟󰬆􏽐񯨒𘀯򏰅􏂏򿤕𒿿󐛵𗼿򐋲􆾟􀣹𒁀񟠁􈻿󿸐𠿐񐃿𒃟󟻶􍁟􀯶􆁏󐨀𐿐𐗾𒁏񡗰𓽬򎴦󲲿𾴔𑷐󯳜񝼁𡛵󻀾򰐣𣴰󾜈󯄎𿔙􅄯񐇮񍻠񽻭󭅯򐀀");
static const Tensor<48,24> layer1(U"񲼮񣷙񶌣󶐕𙏧𩌿񎠝񠚾󇠺𻴉󈛣󳨺𹏯󓀄󍖆󒈾񙧙󻴒񕄫󹦈񕏫񹵠񍶚񛮼񤼄񣺌񇣻󔕎񀏬𞯟󍴗󖐾􎂛󫴞􂶣󬕿򆏛򬞵񍡊𮨺򚚡񳮺򃽃򶓶𡎿񢷣񊺴񏔺󴬱񳬗􆀓󈾏𝎷򕻫񊷿񠔻򅾝􃪕򵿳򷸵􂎠𲓸񊥫򐬻𜇝𣩻򅿳򱝐𒎷򜔗񋂉𑸻󩆃򓮵񖂣󄗝􂎭񲿈󔫯񾂴󬯪󽷔𧻐򓃅𳲀󭼍󞆄񲐏󼠟򱚳񐐋󬘚󼔊񖫾񥠟򤉉񠰎򾁘𮣞􎫐񐴲􁐞􊵭𠼂񝬎򔐃񙎂􌾗򄄞󴶵􍼘󟴙󢕹򕂰𶊣񜈞𻍰򍻛󳿠򢟡􌐎񃛁񇬴󀼀񱔆񐐛𗂊󅀣񚊐𳩕򹻿򴅟󂊫򃼓񝈮􇼔󢷐𣿦󪹤񢫾􎂃𑢁򏴔󱉿񇁗񎶻򹘣򓅕𛼗􌽂󭥿񾐶󭍶򒣠𒾒񫐈񠐮񣚮𡓜󋅙󡁼󿬒𪔥𜇨񅈠󹥂𱈳򳯗󤧭𤗫񣧐󌥁𴕀𡉓񞴝󓘷􅅓󭡥񄽴򬤚󩍿󁏷󧕂󌐘򳆵񱉿񜓤񝓭􃑒𐚻𒻿󐜿󵌎񡯱󮗲󿵈󧇻󺮰𐷢򠝈󃉢𰌥󡶯􂤶񾉠󂛋󅱐󽸩􂽪񒬏𣖢򘇟񒳅񵏂󜄀󎊻򼇜𺶴󏫀񅶗󛂔󁠧񯯠񅃻􃄰𮇲􏑱򲘾􁏹𣀠񾊀򁸱󢶞򻢃򪴛򍬷󴔑𡮿󥇲󑸳𴇍󛲥􍝀񱿪󦢽𽢟񽢢􁀒𚐰򛷇󖐮򎦰𭈞󖣱𹒍􎭞󴍾񰋡񯗠񱝕񈟼񚄡𞪿𬻗𩦀򱢗򏷴🍦򏒾򓟇𞧑󞫲󨲝򿊮񝠞񓠒􉸌񓻴󦉄󯬧𨶧􏈌𺑒𡂮󿖞򔆢🿃󂍇񴠝񟰫󣪭󠀃𲁮򎣞򑓭񎘎𭫏􎻆𵽶󍳭񔅭󡔝󷸫򶜚📬򑪗𶅱񜘻󣈽󉏝󚁽񌫦񈵾󕃻𬃤򝩇񍵳🱐񙃽󡭓񘕑򝼽򣳓𬕁󂍫񄧵􃉨񭯓񣻽󗼭񒸗􀀣𪺣𰞨𛺬󯌯󳻤𠛞󅄦𠘲𡵎򲘇􋵆󮨶𣑎󧗫𭦬󳯼𙽾񪓠𠴄񠃥󤂡󽑀񇄍𽟞󯔌󽛬𩄴񭩨񫎗󒲾񓽱񝤈𒌛󯉌󴼁񰥔󖑛󟿆󌾳󃥢󯼑󠇻񳲜򥙈󚡁񤄠𓀡󏗈󱚝🶡񤃤򱃝򗈃񃢇󭅖񢯠󸳎򏷉񭠞󺨀񆐕󝜵񁏦򿖞𢗍󝳓򾑙򣰟𪔯􂣗񈅓🜕𙠜𚅱󏌱񈅊󟆠񀺳򻆃􎝿󁲄񣇮񐡠񥉐񕔽񓣷񑔱󿹠􅀠𠤧󸆐󑔍𛵀򍺦󝵮򱻽􆵠󜶠񇩟񝅪𣃎󐟫󼂮񒼮𹾥񫼎𸬣𬌑򿁓󅰦󿶼󤹅󡴁񿓂𨼥芳𸶑𔈶􅅞񯰦󫼐𰷕𡭻󰧌𙐙񄳛򚬝򅟱󶼱𰯮󶖩񵷵񢟿񡴔𳸜񵯗񁂀󭤲𤹠􁰤򦸔󵽠𩂋񀂴󷘉񲢥􌷀򖍘􉉣񳢁򢍟𢽅󫺓򘄇𜯆񋭃󲘐񾺜𞮰򣒥񺊬񚌣󙴽󻑁󉉁󢪶񮜫򣸖𷌠󊝹򌆤𢨳񦱪򣃣񆼲󮬩𔲢򄫪񁧝񖕡󘇡󌇣󴌑𼐤𤕺􃽓󰃯񷭐󦸿򤛠􃌝􇂮𹄝󶗏񧻡򄻳𡑛󽂡󅄾󸖒򰰾𱟄񇱂󍬎𩋏򣈀");
static const Tensor<24,8> layer2(U"󻝑򣸛򟲋󪟭򕏆󓔙󌰄𺮽񊮨񋻡󥩳󛻭񦯍򙛚񊸩񗌻򫾂󃮋󸉃󃙜񒎱񰉓񋹉󵀻􇋴󃭕񢯁񯻩𜿮񳇭𐆜񭙎񄀞𙿱򠺐򑈖󗺢󟞝񼅏󿕫󵎰󉏯󖟳򽘜𠮿񡖢󡉻񲘱񚾙񡗳򑈗􁏾𯔕򯩾􅝣񌊻񶽥𶽿𪑱𦕡󺆄󒭵󻒒񕎪񩓋򞏟󃓀񋏑𼚨𢢾򺘲񂼫񇏘𢻖񇯜񃮊󿌗񝨽񃀦􏚱𦂡񚗇󏱧򢴄񐒤񦧺򮇟񯆯󖣬򅺫򑶷􊬓𶡍􂏩󁳼𾡷𑍘򡰁󜺣󣬕󂲡򉚛􁀀");

inline void predict(const float*x,float*z){
    alignas(32)float a[48],b[24];
    layer0.run<false>(x,a);activation235(a,48);
    layer1.run<false>(a,b);activation235(b,24);layer2.run<false>(b,z);
}
inline float value(const float*z,int mix){
    if(mix==0)return z[0];
    if(mix==1)return .36f*z[0]+.33f*prob(z[1])-.23f*prob(z[2])-.19f*prob(z[5])+.115f*prob(z[6])+.07f*prob(z[7])+.09f*prob(z[4]);
    if(mix==2)return prob(z[6])+.37f*prob(z[7])-.58f*prob(z[5])+.13f*z[0];
    if(mix==3)return .42f*z[0]+.25f*prob(z[1])-.40f*prob(z[2])-.54f*prob(z[5])+.27f*prob(z[6])+.15f*prob(z[7])+.06f*prob(z[4]);
    return .30f*z[0]+.15f*prob(z[1])-.49f*prob(z[2])-.34f*prob(z[5])+.40f*prob(z[7]);
}
}
namespace lead602{
inline void select604(const Frame&s,Memory&m,Motion&act,const Catch&f){
    float gap=0.0500000f,prior=0.0200000f;int trigger=1,mix=2;
    if(trigger<0||f.who<0||f.who>1)return;
    if(s.left-f.t<8||s.left-f.t>64)return;
    if((trigger==1||trigger==3||trigger==5||trigger==7)&&f.t!=1)return;
    if(trigger==6&&f.t!=3)return;
    if((trigger==4||trigger==5)&&s.left>30)return;
    if(trigger==7&&s.left<=16)return;
    int w=1-f.who;
    double near=std::min(norm(s.p[w].p-s.p[2].p),norm(s.p[w].p-s.p[3].p));
    if((trigger==2||trigger==3)&&near>1660.)return;
    Menu l;l.generate(s,m,act,f,true);if(l.n<2)return;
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
option38::live=false;
if(!mem.attack){mem.tap200=-1;mem.style200=0;return compactDef::guard(s);}
if(canKick&&!available(s.p[2],s.b)&&!available(s.p[3],s.b)){
    auto result=unified::solve(s,path,mem,policy);
    arc::attack147=kite::selected=kite::orbit=false;
    return result;
}
Route r;
cold137=false;turnCount=-1;attackPolicy::direct.n=0;
option38::live=canKick&&!available(s.p[2],s.b)&&!available(s.p[3],s.b)&&s.left>=6&&s.left<=60&&s.scoreDiff>=-1&&s.scoreDiff<=0;
option38::plan.reset();
attackPolicy::active=attackPolicy::enable(s)&&available(s.p[0],s.b)!=available(s.p[1],s.b)
   &&!available(s.p[2],s.b)&&!available(s.p[3],s.b);
 bool contested=available(s.p[2],s.b)||available(s.p[3],s.b);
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
    auto v=unified::trained();
    int mode=v.n?((int(v.cfg[26])&32)?14:0):0;
    if(mode){
        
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
bool reset=restarting(s);
bool fresh=reset||s.t!=mem.lastTick+1;
compactDef::horizon::state.feed(s,reset);
compactDef::trial.feed(s,reset);
compactDef::hunt::state.feed(s,reset);
compactDef::turnPlan::tempo.read(s,reset);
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

inline Team decide(const Frame&s,const Pos&z,const Track&t,Team a){
    if(s.age<5||hunt::state.active()||seq.pins>=12)return a;
    if(available(s.p[2],s.b)||available(s.p[3],s.b))return a;
    if(t.q[1].x>6900||t.goal==1)return a;
    if(std::min((t.q[1]-z.p[2].at(1)).len(),(t.q[1]-z.p[3].at(1)).len())>541)return a;
    if(std::min((t.q[1]-z.p[0].at(1)).len(),(t.q[1]-z.p[1].at(1)).len())<550)return a;
        auto base=assess(s,a);
    if(!base.f[0]||!base.f[20])return a;
    Team pick=a;
    Option focus=base;
    double best=-1e30,dist=1e9;
    for(int j=0;j<=16;j++){
        if(j&&allowance::used(5150))break;
        Option o=base;
        if(j){
            if(j<=8)o=assess(s,change(s,a,j,base.who));
            else o=assess(s,tune(j<13?base:focus,(j-9)%4));
        }
        if(j<=8&&o.f[0]&&std::abs(o.f[10])<dist){
            dist=std::abs(o.f[10]);focus=o;
        }
        if(j&&(!o.f[0]||o.f[11]>0||o.f[2]<=0))continue;
        alignas(32)float b[6];value::infer(o.f,b);
        auto p=[&](int k){return 1./(1.+std::exp(-clip(b[k],-18.,18.)));};
        double v=19*p(1)+49*p(2)+19*p(3)+13*p(4)+60*b[5];
        if(!j)v+=100*.1;
        if(v>best){best=v;pick=o.a;}
    }
    return pick;

}
}

inline Team decide(Frame s,Memory&mem){
    if(restarting(s)||s.p[2].cd==5||s.p[3].cd==5||s.left<=100||mem.lastTick+1!=s.t)
        mem.wavePlan=0;
    int realClock=s.left;
    ++arc::round82;for(auto&b:relay82)b.complete=false;allowance::begin(s.t);
Trained policy;
auto v=decideWith(s,mem,policy);
return v;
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
