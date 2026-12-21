#define ATTACK_HORIZON 1
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize ("O3","no-math-errno")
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
namespace attack {
template <std::size_t N> int expandRice(const char* encoded,float (&out)[N],int k,float scale){
	static const auto digits=[](){std::array<unsigned char,128> map{};const char* abc="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!#$%&()*+-;<=>@^_`{|}~/";
		for(int i=0;i<85;++i)map[static_cast<unsigned char>(abc[i])]=i;return map;}();
	std::uint32_t word=0;unsigned remaining=0;
	auto get=[&](){if(!remaining){word=0;for(int i=0;i<5;++i)word=85*word+digits[static_cast<unsigned char>(*encoded++)];remaining=32;}
		return (word>>--remaining)&1u;};
	for(auto& v:out){unsigned hi=0;while(get())++hi;unsigned u=hi;for(int i=0;i<k;++i)u=(u<<1)|get();
		v=(u&1u?-(int(u)>>1)-1:int(u)>>1)*scale;}return int(N);
}
template <std::size_t N> int decodeByte(const char* in,float (&out)[N],float scale){
	unsigned bits=0,word=0,at=0;
	for(;*in && at<N;++in){
		unsigned char c=*in;unsigned v;
		if(c>='A'&&c<='Z')v=c-'A';else if(c>='a'&&c<='z')v=c-'a'+26;
		else if(c>='0'&&c<='9')v=c-'0'+52;else if(c=='+')v=62;else if(c=='/')v=63;else break;
		word=(word<<6)|v;bits+=6;
		if(bits>=8){bits-=8;int b=(word>>bits)&255u;out[at++]=(b<128?b:b-256)*scale;}
	}
	return int(at);
}
struct WorkLimit {
	bool armed=false,spare=false;
	unsigned work=0,cap=0,maximum=0,stops=0;
};
struct Exhausted {};
thread_local WorkLimit limit;
inline void spend(unsigned amount=1) {
	if(!limit.armed)return;
	limit.work+=amount;
	if(limit.work>limit.cap)throw Exhausted{};
}
#define TACTICAL_COEFFS 1
#define RUN_OPTIONS 1
double tactical[8]={1.,1.,1.,1.,1.,1.,1.,1.};
double knobs[16]={-1,-0.02015257,-0.09520696,0.5090136,-0.1090453,0.6105344,-0.2070732,-0.348136,-0.5749092,-0.400906,-0.07629332,0.2566534,0.044886,-0.3333256,0.2152812,-0.2878832};
double searchControl[12]={0.1752128,0.426452,0.7877255,-0.3771816,-0.07061889,-0.7277168,-0.37765,0.5055136,0.1672637,-0.0197522,-0.01462228,0.1443921};
constexpr int H=48;
constexpr double pi=3.141592653589793;
struct V { double x=0,y=0; };
inline V operator+(V a,V b){return {a.x+b.x,a.y+b.y};}
inline V operator-(V a,V b){return {a.x-b.x,a.y-b.y};}
inline V operator*(V a,double c){return {a.x*c,a.y*c};}
inline double sq(V a){return a.x*a.x+a.y*a.y;}
inline double norm(V a){return std::sqrt(sq(a));}
inline double clip(double v,double lo,double hi){return std::clamp(v,lo,hi);}
inline V unit(V a){double d=norm(a);return d>0.001?a*(1./d):V{};}
inline V limited(V a,double cap){double d=sq(a);return d>cap*cap?a*(cap/std::sqrt(d)):a;}
struct Ball { int x=0,y=0,vx=0,vy=0; V pos()const{return {double(x),double(y)};} };
struct Player { V p,v; int cd=0; };
struct Frame { std::array<float,26> fingerprint{}; int exchanges=0,stagnant=0,previous=-1;double peak=6000.,prevX=6000.; double adaptive=.26;Ball b; Player p[4]; V acc[2]; double press[2]{}; int t=0,age=0,left=1200;bool flip=false,parkThreat=false,unseenOpening=false; };
struct Move { int ax=0,ay=0,kx=0,ky=0; };
struct Team { Move a[2]; };
struct ResponseMemory { V forecast[2][4];double loss[4]{},mass=0.;bool pending=false; };
struct Signatures {
	std::array<float,24> mean{};double weight[2]{};bool pending=false,contact=false;
	V towardsBall[2],towardsFlight[2],towardsMate[2],towardsGoal[2];V oldVelocity[2];
	double depth[2]{},spread[2]{};int afterKick=0;
};
struct Memory { int proofUntil=-1,proofWho=-1; bool proofFlip=false,provisional=false,earlyPass=false,lateMix=true;int retreatReads=0,retreatUntil=-1,recoveryEnd=-1,wingEnd=-1,wingWho=-1,wingMode=0,probeEnd=-1,probeMode=0;bool probeUsed=false,ourStart=false;double retreatYes=0.,retreatMass=0.; V proofTake,proofRun;  Signatures signatures; int setupTick=-9,setupUntil=-9,setupWho=-1,setupX=0,setupY=0;bool setupFlip=false; int joint=0,jointWho=-1,jointEnd=-1; int exchanges=0,stagnant=0,previous=-1;double peak=6000.,prevX=6000.; bool released=false;int lx=0,ly=0,ld=0,la=0,lm=0,controlEnd=-1;int rootCode=-1;bool rootFlip=false; ResponseMemory opposition; bool attack=false; int opening=99, receiver=-1,due=-80; bool finishing=false; Ball expected; V lastVel[2],smooth[2];double pressure[2]{};int lastTick=-99,age=0,runWho=-1,runLeft=0;bool baseRun=true;V runVector; };
struct Kick { int x=0,y=0; };
inline Kick impulse(V direction,double speed=800) {
	V v=unit(direction)*speed;
	int x=int(std::round(v.x)),y=int(std::round(v.y));
	if(x*x+y*y>640000) {
		int d=int(std::sqrt(double(x*x+y*y)));
		x=x*800/d;y=y*800/d;
	}
	return {x,y};
}
struct Tables {
	double drift[H+1]{},act[H+1]{},radius[H+1]{};
	V dir[128]{};
	Tables() {
		for(int t=1;t<=H;++t) {
			drift[t]=1+0.9*drift[t-1];
			act[t]=10*(t-0.9*drift[t]);
			radius[t]=act[t]*39.45;
		}
		for(int i=0;i<128;++i)dir[i]={std::cos(2*pi*i/128),std::sin(2*pi*i/128)};
	}
};
const Tables tab;
struct Path {
	V center[4][H+1];
	explicit Path(const Frame& s) {
		for(int j=0;j<4;++j) for(int k=0;k<=H;++k) center[j][k]=s.p[j].p+s.p[j].v*tab.drift[k];
	}
};
inline int advance(Ball& b) {
	b.x+=b.vx;b.y+=b.vy;
	bool mouth=b.y>=3000 && b.y<=5000;
	if(mouth && b.x>12000)return 1;
	if((!mouth && (b.x<150 || b.x>11850)) || b.x<0)return -1;
	if(b.y<150){b.y=150;if(b.vy<0)b.vy=-b.vy*4/5;}
	if(b.y>7850){b.y=7850;if(b.vy>0)b.vy=-b.vy*4/5;}
	if(std::min(b.x,12000-b.x)+std::min(b.y,8000-b.y)<1212)return -1;
	b.vx=b.vx*97/100;b.vy=b.vy*97/100;
	return 0;
}
inline double enemyGap(const Frame& s,const Path& path,V q,int k,bool goal,int lag) {
	double g=1e8;
	for(int j=2;j<4;++j) {
		const double r=(goal || s.p[j].cd>k)?450:500;
		double m=norm(q-path.center[j][k])-tab.radius[std::max(0,k-lag)]-r;
		if(q.x>11700.) {
			V center=path.center[j][k];
			double rad=tab.radius[std::max(0,k-lag)];
			double dx=11700.-center.x,dy=q.y-center.y,d=norm(q-center);
			if(dx>=0 && dx<=rad && d>1 && center.x+(q.x-center.x)*rad/d>11700.) {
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
inline void enemyGaps(const Frame& s,const Path& path,V q,int k,bool goal,double& full,double& lag) {
	for(int j=2;j<4;++j) {
		const double r=(goal || s.p[j].cd>k)?450:500;
		V c=path.center[j][k],delta=q-c;
		double d=norm(delta),m0=d-tab.radius[k]-r,m2=d-tab.radius[std::max(0,k-2)]-r;
		if(q.x>11700.) {
			double dx=11700.-c.x;
			auto bounded=[&](double rad,double m) {
				if(dx>=0 && dx<=rad && d>.1 && delta.x*rad>dx*d) {
					double v=std::max(0.,std::abs(delta.y)-std::sqrt(std::max(0.,rad*rad-dx*dx)));
					m=std::max(m,std::sqrt((q.x-11700.)*(q.x-11700.)+v*v)-r);
				}
				return std::max(m,q.x-11700.-r);
			};
			m0=bounded(tab.radius[k],m0);m2=bounded(tab.radius[std::max(0,k-2)],m2);
		}
		full=std::min(full,m0);lag=std::min(lag,m2);
	}
}
inline double kickDistance(const Player& p,const Ball& b){return sq(p.p-b.pos());}
inline bool available(const Player& p,const Ball& b){return p.cd==0 && kickDistance(p,b)<=250000;}
inline V roundedAccel(V a) {
	soccer::i64 x=std::lround(a.x),y=std::lround(a.y);
	soccer::clamp_len(x,y,40);return {double(x),double(y)};
}
inline double releaseClearance(const Frame& s,Kick kick,V a0,V a1,int rivalStyle) {
	V center[4],vel[4],adjust[2]{};
	V raw={double(s.b.x+kick.x),double(s.b.y+kick.y)};
	for(int j=0;j<4;++j) {
		V a=j==0?a0:a1;
		if(j>=2) {
			a=s.acc[j-2];
			if(rivalStyle==1) {
				int i=sq(s.p[j].p-s.p[0].p)<sq(s.p[j].p-s.p[1].p)?0:1;
				a=unit(s.p[i].p+s.p[i].v-s.p[j].p-s.p[j].v)*40.;
			} else if(rivalStyle==2)a=unit(raw-s.p[j].p-s.p[j].v)*40.;
		}
		vel[j]=s.p[j].v+roundedAccel(a);center[j]=s.p[j].p+vel[j];
	}
	for(int i=0;i<2;++i)for(int j=i+1;j<4;++j) {
		V delta=center[j]-center[i];int n2=int(sq(delta));
		if(n2>=360000)continue;
		int pen=601;
		if(!n2) {
			delta=vel[i]-vel[j];
			if(sq(delta)==0)delta=j<2?V{0,1}:V{1,0};
		} else pen=601-int(std::sqrt(double(n2)));
		int d=int(std::sqrt(sq(delta)));
		V push={double(int(pen*delta.x/(2*d))),double(int(pen*delta.y/(2*d)))};
		adjust[i]=adjust[i]-push;if(j<2)adjust[j]=adjust[j]+push;
	}
	double gap=1e6;
	for(int i=0;i<2;++i){
		V p=center[i]+adjust[i];
		p.x=clip(p.x,300,11700);p.y=clip(p.y,300,7700);
		for(int sx:{1,-1})for(int sy:{1,-1}) {
			double x=sx>0?p.x:12000.-p.x,y=sy>0?p.y:8000.-p.y;
			if(x+y<1424){int correction=(1425-int(x+y))/2;p.x+=sx*correction;p.y+=sy*correction;}
		}
		gap=std::min(gap,norm(raw-p)-450.);
	}
	return gap;
}
inline bool tightRelease(const Frame& s,V raw) {
	for(int i=0;i<2;++i) {
		V coast=s.p[i].p+s.p[i].v;
		if(sq(raw-coast)<501.*501.)return true;
		if(sq(raw-coast)>850.*850.)continue;
		for(int j=0;j<4;++j)if(i!=j && sq(coast-s.p[j].p-s.p[j].v)<675.*675.)return true;
	}
	return false;
}
inline bool feasibleRelease(const Frame& s,Kick kick) {
	V raw={double(s.b.x+kick.x),double(s.b.y+kick.y)};
	if(!tightRelease(s,raw))return true;
	V away[2];
	for(int i=0;i<2;++i)away[i]=unit(s.p[i].p+s.p[i].v-raw)*40.;
	for(int style=0;style<3;++style)if(releaseClearance(s,kick,away[0],away[1],style)<4.)return false;
	return true;
}
struct Shot { Kick k;double score=-1e9, guaranteed=-1e9, reactive=-1e9;int t=0; };
inline void rateShot(const Frame& s,const Path& path,Kick kick,Shot& best) {
	if(!feasibleRelease(s,kick))return;
	Ball b=s.b;b.vx=kick.x;b.vy=kick.y;
	double worst=4500,react=4500,own=4500;
	for(int k=1;k<=std::min(35,s.left);++k) {
		V pre={double(b.x+b.vx),double(b.y+b.vy)};
		int end=advance(b);
		if(end<0)return;
		V q=b.pos();
		enemyGaps(s,path,q,k,end==1,worst,react);
		if(sq(pre-q)>1)worst=std::min(worst,enemyGap(s,path,pre,k,true,0));
		if(k<=4)for(int j=0;j<2;++j) {
			double gap=norm(pre-path.center[j][k])-450;
			if(k==1)gap-=24;
			own=std::min(own,gap+std::max(0,k-1)*55.);
		}
		if((k&1) && end==0 && best.t) {
			double bound=.80*std::min({700.,worst,own})+.20*std::min({650.,react,own})-3.2*(k+1);
			if(bound<=best.score)return;
		}
		if(end==1) {
			double safe=std::min(worst,own), realistic=std::min(react,own);
			double score=std::min(700.,safe)*0.80+std::min(650.,realistic)*0.2-3.2*k;
			if(score>best.score)best={kick,score,safe,realistic,k};
			return;
		}
	}
}
struct BallisticTable {
	static constexpr int angles=1024;
	int distance[801][H+1]{},velocity[801][H+1]{};
	Kick shot[angles+1]{};
	BallisticTable() {
		for(int v=0;v<=800;++v) {
			velocity[v][0]=v;
			for(int t=1;t<=H;++t){distance[v][t]=distance[v][t-1]+velocity[v][t-1];velocity[v][t]=velocity[v][t-1]*97/100;}
		}
		for(int i=0;i<=angles;++i){
			double a=pi*(i/double(angles)-.5);shot[i]=impulse({std::cos(a),std::sin(a)});
		}
	}
};
const BallisticTable trajectory;
inline int inverseTravel(double distance,int t);
inline double verticalAt(const Ball& b,int vy,int n){
	int sign=vy<0?-1:1,speed=std::abs(vy),origin=b.y;
	for(int hit=0;hit<3 && n>0;++hit){
		int room=sign<0?origin-150:7850-origin;
		int dist=trajectory.distance[speed][n];
		if(dist<=room)return origin+sign*dist;
		int k=int(std::upper_bound(trajectory.distance[speed]+1,trajectory.distance[speed]+n+1,room)-trajectory.distance[speed]);
		n-=k;origin=sign<0?150:7850;sign=-sign;speed=trajectory.velocity[speed][k-1]*4/5*97/100;
	}
	return origin+sign*trajectory.distance[speed][n];
}
inline void spectrum(const Frame& s,const Path& path,Shot& best,const int* times){
	if(best.guaranteed>22. && best.t<=times[800]+2)return;
	struct Slot {double priority=-1e30;Kick k;};Slot cells[4][2][8]{};
	for(int vx=295;vx<=800;vx+=13){
		int t=times[vx];if(!t || t>s.left || t>32)continue;
		int vmax=int(std::sqrt(double(640000-vx*vx)));
		for(int vy=-vmax+((vmax+vx)%16);vy<=vmax;vy+=16){
			double gy=verticalAt(s.b,vy,t);if(gy<3000 || gy>5000)continue;
			double uBound=3300.;
			for(int j=2;j<4;++j){
				int tick=std::clamp(int((path.center[j][std::min(t,7)].x-s.b.x)/std::max(80.,vx*.88)+.5),1,t);
				for(int k=std::max(1,tick-1);k<=std::min(t,tick+1);++k){
					int bx=s.b.x+trajectory.distance[vx][k];double y=verticalAt(s.b,vy,k);
					double r=(k==t || s.p[j].cd>k)?450.:500.;
					V q={double(bx),y};double m=norm(q-path.center[j][k])-tab.radius[k]-r;
					if(bx>11700)m=std::max(m,bx-11700.-r);
					uBound=std::min(uBound,m);
				}
			}
			int branch=trajectory.distance[std::abs(vy)][t]>(vy<0?s.b.y-150:7850-s.b.y)?(vy>0?2:1):0;
			if(branch && trajectory.distance[std::abs(vy)][t]>11300)branch=3;
			double priority=std::min(950.,uBound)-3.3*t+.018*(s.b.x+trajectory.distance[vx][t]-12000);
			auto& slot=cells[branch][t&1][std::clamp(int((gy-3000)/251),0,7)];
			if(priority>slot.priority)slot={priority,{vx,vy}};
		}
	}
	for(auto& branch:cells)for(auto& parity:branch)for(auto& slot:parity){
		if(slot.priority<=-1e29)continue;
		rateShot(s,path,slot.k,best);
		if(best.guaranteed>31. && best.t<=times[800]+3)return;
	}
	if(best.t && best.guaranteed<38. && best.guaranteed> -210.){
		Kick k=best.k;
		for(int x:{-7,0,7})for(int y:{-9,0,9}){
			Kick v={k.x+x,k.y+y};if(v.x<=0 || v.x*v.x+v.y*v.y>640000)continue;
			rateShot(s,path,v,best);
		}
	}
}
inline Shot shots(const Frame& s,const Path& path) {
	Shot best;
	if(limit.spare) {
		for(int wall=0;wall<3;++wall)for(int y:{3030,3280,4000,4720,4970}) {
			double goal=wall==0?double(y):(wall==1?150.-1.25*(y-150.):7850.+1.25*(7850.-y));
			rateShot(s,path,impulse({12280.-s.b.x,goal-s.b.y}),best);
		}
		return best;
	}
	for(int y:{3015,4985,3180,4820,4000}) {
		for(int x:{12125,12490}) {
			rateShot(s,path,impulse({double(x-s.b.x),double(y-s.b.y)}),best);
			if(best.guaranteed>94. && best.t<=12)return best;
		}
	}
	struct Angle {int id=-1;int error=200000;};
	Angle byCell[3][28][2];
	const int dx=12000-s.b.x;
	int times[801];
	int k=36;
	for(int vx=0;vx<=800;++vx) {
		while(k>1 && trajectory.distance[vx][k-1]>dx)--k;
		times[vx]=trajectory.distance[vx][k]>dx?k:0;
	}
	for(int j=1;j<BallisticTable::angles;++j) {
		if((j&63)==0)spend();
		Kick v=trajectory.shot[j];int t=times[v.x];
		if(!t || t>35)continue;
		int sign=v.y<0?-1:1,ay=std::abs(v.y),room=sign<0?s.b.y-150:7850-s.b.y;
		int dist=trajectory.distance[ay][t],y,wall=0;
		if(dist<=room)y=s.b.y+sign*dist;
		else {
			int hit=int(std::upper_bound(trajectory.distance[ay]+1,trajectory.distance[ay]+t+1,room)-trajectory.distance[ay]);
			int refl=trajectory.velocity[ay][hit-1]*4/5*97/100;
			int after=trajectory.distance[refl][t-hit];
			if(after>7700)continue;
			y=(sign<0?150:7850)-sign*after;wall=sign<0?1:2;
		}
		if(y<3000 || y>5000)continue;
		int cell=y<3020?0:(y>4980?27:1+(y-3020)*26/1961);
		int target=cell==0?3001:(cell==27?4999:3020+int((cell-.5)*1961/26));
		int error=std::abs(y-target)*20-(s.b.x+trajectory.distance[v.x][t]-12000)/32;
		Angle& z=byCell[wall][cell][t&1];
		if(error<z.error)z={j,error};
	}
	for(auto& wall:byCell)for(auto& cell:wall)for(auto& choice:cell)if(choice.id>=0) {
		rateShot(s,path,trajectory.shot[choice.id],best);
		if(best.guaranteed>100. && best.t<=times[800]+1)return best;
	}
	if(best.t) {
		V v={double(best.k.x),double(best.k.y)},perp={-v.y,v.x};
		for(double delta:{-.003,-.0015,.0015,.003})rateShot(s,path,impulse(v+perp*delta),best);
	}
	if(best.guaranteed<55 && s.b.x>8200) {
		int fastest=times[800];
		for(int t=std::max(1,fastest);t<=std::min(12,fastest+4);++t) {
			for(int targetX:{12002,12158,12320,12500}) {
				int vx=inverseTravel(targetX-s.b.x,t);
				if(s.b.x+trajectory.distance[vx][t]<=12000 || s.b.x+trajectory.distance[vx][t-1]>12000)continue;
				for(int ty:{3003,3070,3320,4000,4680,4930,4997}) {
					int vy=inverseTravel(ty-s.b.y,t)*(ty<s.b.y?-1:1);
					int speed2=vx*vx+vy*vy;
					if(speed2>640000 || speed2<480*480)continue;
					rateShot(s,path,{vx,vy},best);
				}
			}
		}
	}
	spectrum(s,path,best,times);
	return best;
}
struct Catch { int who=-1,t=H; V q; double error=1e9; };
inline Catch flight(const Frame& s,const Path& path,int fixed=-1) {
	Ball b=s.b;Catch best;
	for(int k=1;k<=H;++k) {
		int end=advance(b);
		if(end!=0)break;
		for(int i=0;i<2;++i) {
			if((fixed>=0 && i!=fixed) || k<s.p[i].cd)continue;
			double d=norm(b.pos()-path.center[i][k])-tab.radius[k]-485;
			if(d<best.error)best={i,k,b.pos(),d};
		}
		if(best.error<=-8)break;
	}
	if(best.who<0) {
		int i=fixed>=0?fixed:(kickDistance(s.p[0],s.b)<kickDistance(s.p[1],s.b)?0:1);
		best={i,3,s.b.pos(),1e6};
	}
	return best;
}
inline V catchAccel(const Frame& s,int i,int k,V q) {
	k=std::clamp(k,1,H);
	const Player& p=s.p[i];
	V c=p.p+p.v*tab.drift[k],best;
	double value=-1e18;
	Ball b=s.b;V before[H+1];before[0]=b.pos();
	for(int t=1;t<=k;++t){advance(b);before[t]=b.pos();}
	V closest=unit(c-q);
	for(int j=-1;j<16;++j) {
		V offset=j<0?closest:tab.dir[j*8];
		V target=q+offset*475;
		V a=limited((target-c)*(1./tab.act[k]),40.);
		V landing=c+a*tab.act[k];
		double distance=norm(landing-q);
		double score=-std::abs(distance-475)*2.0-std::max(0.,distance-497)*6.-std::max(0.,451-distance)*8.;
		score-=0.25*norm(a)+0.023*(landing.x-q.x);
		for(int t=std::max(1,k-4);t<k;++t) {
			V pp=p.p+p.v*tab.drift[t]+a*tab.act[t];
			score-=2.3*std::max(0.,465.-norm(pp-before[t]));
		}
		score-=0.9*std::max(0.,1030.-std::min(landing.y,8000.-landing.y));
		if(score>value){value=score;best=a;}
	}
	return best;
}
inline V secureCatch(const Frame& s,int who,int k,V q) {
	V baseline=catchAccel(s,who,k,q);
	if(limit.spare || k>30)return baseline;
	k=std::clamp(k,1,30);const auto& p=s.p[who];
	V coast[4][31];
	for(int j=0;j<4;++j)for(int n=0;n<=k;++n)coast[j][n]=s.p[j].p+s.p[j].v*tab.drift[n];
	double exposure=1e6;
	for(int n=1;n<=std::min(k,15);++n) {
		V own=coast[who][n]+baseline*tab.act[n];
		for(int j=2;j<4;++j)exposure=std::min(exposure,norm(own-coast[j][n])-tab.radius[n]-610.);
	}
	if(exposure>90.)return baseline;
	bool threat=false;
	for(int n=1;n<=std::min(k,7);++n)for(int j=2;j<4;++j) {
		V running=coast[who][n]+baseline*tab.act[n];
		V rival=coast[j][n]+s.acc[j-2]*std::min(tab.act[n],.55*tab.act[n]+5.);
		if(sq(running-rival)<680.*680. || (n<=3 && norm(running-coast[j][n])-tab.radius[n]<605.))threat=true;
	}
	if(!threat)return baseline;
	V ball[31];Ball b=s.b;
	for(int n=1;n<=k;++n){advance(b);ball[n]=b.pos();}
	int first=std::min(k,std::clamp(k/3,1,4)),remaining=k-first;
	V best=baseline;double bestScore=-1e30;
	V tangent=unit(V{-baseline.y,baseline.x});
	V a1s[9]={baseline,limited(baseline+tangent*17,40),limited(baseline-tangent*17,40),
		limited(baseline+tangent*33,40),limited(baseline-tangent*33,40),{40,0},{0,40},{0,-40},baseline*.52};
	for(V a1:a1s) {
		spend();
		V pos=coast[who][first]+a1*tab.act[first];
		V vel=p.v*(1.-.1*tab.drift[first])+a1*(.9*tab.drift[first]);
		V center=pos+vel*tab.drift[remaining];
		V natural=unit(center-q);
		for(int j=-1;j<12;++j) {
			V offset=j<0?natural:tab.dir[(j*128+6)/12];
			V target=q+offset*475.;
			V a2=remaining?limited((target-center)*(1./tab.act[remaining]),40.):V{};
			V land=center+a2*tab.act[remaining];double ring=norm(land-q);
			double value=-1.10*std::abs(ring-475.)-8.5*std::max(0.,ring-496.)-8.5*std::max(0.,452.-ring)
				  -.22*norm(a1-baseline)-.012*(land.x-q.x);
			if(value+95.<bestScore)continue;
			double worst=1200,likely=1200,early=1200,body=1200;
			for(int n=1;n<=k;++n) {
				if(n>5 && n<k-1 && (n&1))continue;
				V own=n<=first?coast[who][n]+a1*tab.act[n]:pos+vel*tab.drift[n-first]+a2*tab.act[n-first];
				if(n<k)body=std::min(body,norm(own-ball[n])-454.);
				for(int d=2;d<4;++d) {
					V delta=own-coast[d][n];
					double reach=norm(delta)-tab.radius[n]-600.;
					worst=std::min(worst,reach);
					V predicted=coast[d][n]+s.acc[d-2]*std::min(tab.act[n],.30*tab.act[n]+9.);
					double possible=norm(own-predicted)-600.-.30*tab.radius[std::max(0,n-2)];
					likely=std::min(likely,possible);
					if(n<=4)early=std::min(early,reach);
				}
			}
			value+=.19*clip(worst,-780.,240.)+.32*clip(likely,-620.,130.)+.25*std::min(0.,early);
			value+=1.85*std::min(0.,body);
			value-=.7*std::max(0.,1040.-std::min(land.y,8000.-land.y));
			if(value>bestScore){bestScore=value;best=a1;}
		}
	}
	return best;
}
inline V positionAccel(const Player& p,V target) {
	double dist=norm(target-p.p);
	int k=std::clamp(int(4+dist/380),4,16);
	return limited((target-p.p-p.v*tab.drift[k])*(1./tab.act[k]),40);
}
double weights[16]={0.27420254,0.89626686,2.2117297,2.0028413,0.61973035,0.12,0.56286913,1.2484025,0.38684874,1.664081,1.0261094,0.26788347,1.3407868,1.202644,0.93280093,1.5775758};
struct Pass { Kick k; int who=-1,t=0; V q; double score=-1e9,full=0,lag=0;double lane=0; };
inline double laneProjection(const Frame& s,int who,V q,int t) {
	V defenders[2];double dist[2];
	for(int j=0;j<2;++j) {
		defenders[j]=s.p[j+2].p+s.p[j+2].v*tab.drift[t];
		dist[j]=norm(q-defenders[j]);
	}
	int chaser=dist[0]<=dist[1]?0:1;
	for(int j=0;j<2;++j) {
		V dest=q;
		if(j!=chaser)dest={11360.,clip(4000.+(q.y-4000.)*0.38,2900,5100)};
		defenders[j]=defenders[j]+limited(dest-defenders[j],tab.radius[t]*0.72);
	}
	double opening=-3000;
	for(int v=0;v<3;++v) {
		V goal={12240.,v==0?3050.:(v==1?4950.:4000.)};
		V ray=goal-q; double len=sq(ray);
		double clearance=2500;
		for(V d:defenders) {
			V off=d-q;
			double a=clip((off.x*ray.x+off.y*ray.y)/std::max(1.,len),0.,1.);
			double time=a*std::sqrt(len)/720.;
			clearance=std::min(clearance,norm(off-ray*a)-475.-14.*time*time);
		}
		opening=std::max(opening,clearance);
	}
	(void)who;
	return clip(opening/550.,-2.5,2.1);
}
constexpr int NF=54;
constexpr int NS=56, NO=72;
alignas(32) float newOpeningW0[3024];
const int fixed_newOpeningW0=expandRice(
"#OwEKB=PwA3UU)5j;)1vB@t/wx#V)x^tR=q5RF%9qw9Q#;UM489vgz-Bhq5T-VCKv*q;BC29G(GvzzM9fd5lcQ/73K4SfnXntzl6rq8Z}KlguC9u0X#@zgyb_!X>iX8z@z(A;uH{Fv;JXaHpzI>Ak}^c||Dt&d<BA~A30Q53/@sS&j3T-#8#jGaf@Qg>lQyb#4xRACRK|f{7UT;;qUz2fG2&4o2R6SOygOiLKNoiZy7aLGsBR~$$/Q>3>Tlbz_pILgtJAmgCmu!`XlK;}dI)WHT2dyoDzcib4WsCWXKd1H$JgibJ;1J{(TfFQ+BB*v2HpVBC<Cx}SM%3vv7^$b*y#28mI51Og~pT{3Ks=qXmA!`xahnR8rAm#WgII`B=Fd1LQ9wxqJd6N=1=vmAw@j8A^@se4C*qum56Z1X(yIL4w#l&Q^Ab0<YPyhE~d&tZD!f~rBv17uK-0~|/(Zq*EjY-+sl4}zBl|/h{2XD@E8z26W>$Fe6BPz>pFp&j98/zC4<_G`qiFYa5;{GjeBvU*mb/c}{k<34Igg<tWzyr%kTy75ozNwZoapPAwQlwGM0_zRpXXabUS*86)c9gtTD6XQOiLV+gi;8|Ckw|NQdrkf-7TSe7zpsRKRB=EIB<PgIkPaBjwDX=2Sq*^2KvY2CuU9vr#C}MrcNo}1Wr*_ZY)8U^8F1hyX@#ui(7)/5}NbKWl(W@Gox~sTXa}ZvLgOJf4-6dduqz`w7Fq0K2/4IRbMI^Qhy3x!^cso89i>c@K=F>3}69/p|7CX/-k@b|peuBl!SjyA$(KMsaJg7}k~q%t$#`7hVyM)_&0^gm(A)FnTgY#aOjhK=c2Ris*VvG6J~BUAJ/h<|0FNQZ>x!XcE+hxmR/-%xz8!m2n<d+C;`;l>1w<nth6R{hc=Y5*8cIbyxhCtGBj;gfprjgcs&rP#6/+Qjxg}o%Tycmh6*LP8dCeu8)LA&_zl6vfAaBGwrhX*RQ<ruHaZM|B593%T3<CXFHQJ&{QKyg4Q9jw*XiA-hTADJ&Qbv}KRvD|gf)_qH&=xxffRQEyl{A=X!*KkD|J/EsIGy<fJUQ$+67c91SZJSi-*dG9&WS6AzscstMD22T-5<5|&Qw5/pp<cVT^~h~xDszZmpQ%XmNj^shWhC*(IJ7R;;/TNN=4-8*1$mgIM&}59Rz5_l@`TmzepEV4N(P3|&sCfMT/5fO4NwXbdHBKo^JbxXjf8N9@zl{$#)ZUJtlF-ef4X1y0B%RFItVr|Em1Y-mEWi4fYsWazBU*5n#7F#7d8h3y4@/ip(;~iM$`Rf|np2hxln$XpTWRJIAa)hb<{;7}<b5hQYE#twm&^WQ-)Oq~U5VtmNtpgHcx^0`hY3^G&AD3~dneG9Y_;h_0L1<HJp1B}xaF>4TK8tjk~7(`Et+@KAH*C_OHZ98sg{%ru`B>#`uAd@YP>LXTC~E(-JqldOSpoC={Jt07rrHbQC/Xb`u*Y*}LktwUyf^P1vuQfK2wl(j$|+=;FHJ7Q+8b-=146U@M>lY%~Y)`wKSlKWLVB47I<(AMe#jl;*FPa$eWmC{qfPdl2wO3N2q<*GfG{>_z4m_/wmGC|lL|2v=-6vXf&z5qrPUfnQXF*=-eA#hFPyI%wY_Kt%e-@E-G*R{O&3jgk`<@r&%3)!T|{^tvsF^L;S)ZH2ad$V^C{nG-yo&&qm{dw>cC%*VS(PPjFeRshVN7SNh@Mb@t;Fay$>=6+=fxFU)K3$(Wrd~GF6eRsHt3eNHw)PZNIP&I0nh}uLnr$$xOX4Ya9vMf4&{4@g&IZ7$WGRs9NChuUk$=+53+jH$0p{|)-PQg1piq9}Ix)MbFVs<)O|_nV#qzznsE(oJq-rUN2{)kHY!UoNpu~uJK1}3M2_$47lp&OoVdT9K6RtIt0tv)^lOS|!YX3oEW5Wi9q_Jo5dS0T{VU*&Z93GIgGlU&6OSvE9`8AAN=in^<hUhfNCL3(JIwAy_tn){UeSP6Q2<@B(_)RWJtW9X2{fmh8IKc*|Qu^V{jAd1XJ*=YuHdu5uF4F/(TCl3wiVu-jwIcxN|FhrlzLBU&l-49XkYzm)HT0(JD_sAdoHf*epb(k{KOeF>%TbJ&bBg7f-NqU6rZWOIIC!VRfLuyZ$5w<1jaYbTBU!R*6`/vOc`t>%n+*}=q$G0IsfV9sawtMv#$aU`ErR4vfqd41q+XWwgT@n8Hfx%lxtWS*K>co#^E|X|20#Qx;#Nybg032-pRy&BspZL8VF1C+rg%Q_patYGLxhWDVIaVLt/1*vK})2TFgGCyfl~)NNVmeJ`-Mjiu0(W6+pVfbNZ6Thv5=wSb$KabV`-TNr/Eje#-fF2LSwd{`H<>4SUTBVE=WkLY-6Hv30r{)68(}$QHZ!F>>PKKC#KIx05ah#1&qP#fBQ<|T74oy<ZhhCR@l6yrO~xxL-!s&JPt)Polier)I`biE+(KjKunOKj~^rQ#=r(oonl5~FOW!02c{-x7fUWmBf3IGi!dZ{3lcAAK$&hZ#UkWBmVuWUB>}8gs_C-*=#cT~1!5q7OtQ/W1G8-*+klX~0-54j!DjnX!&GCC_APlOgi$Buo6M>Yttz1!$Om#2n&`6&CDiaO%d0;S%BN!I4qhFWS#|XV2h>Dx3a1TaDc+@=J-FGEjHKuHooV^O9E|ci7DAL<G0^p!RDHOZDo`3=C^UJqVMtKKaSL`Lau=-wal!O9fKVOeAl~G4)ZK{ocT-J0L9H11>YG@{t5b;%QqM*dJKJl/6|fYd_%^r)iSta%s$4iF)Rv9Ek9xUETuLAs@ke%WEUSS$A2oXrhrr{c!pdRzfymu6D{L<HS27/B#A$jK`7uZ;7eTl+Q/06Y5+GHAU/a2Ow5WJmYEZ8Zc_>97w5-he`khe_i);t7(wwN<5*wcvo>B_FLM=m6|L-_@Tw~qSq*0hhuV6hAo4!=VDa7&L^)!*etHjVLqyYd1Ia_qwJ1rSWYXUR;1+v/HA$-QUFk@~hSr>`8OTo+$`Lzz)RGpZxNRSDjSq3)^I~jbqrJUl&1-Iq/sW6#>M4KcN<Rcke%8asWQB6yi>2dhBlHC%HTMXf6hrm<ejj(=J%05j^*i}MkRrnxW<_w1lf6bO3hJT`MhiqnRFbrWuVAyJNaC|w3A$L%m$<m4J%pDLTb@IBm!&s&x*/H$0Fqu*9)DXpe3<O*F3dLCXj@R-1#MX)N#;BT84sDikUFI5nw*zviA<Smhh>F-(Z}MbWsrfC=1ZoMA|h9!~x1IoCuZNjYQHDaKCb@2jWyq7{_&4bDw5YN@_p/5<|kYS>Crfr8h(7k(of1Rb6dnS{Xf(/AOcR_Vfd/v$-bOH$UbQu#F*p+3C<)mlMrTK;`4QrT3qS$fU-XA)`z7iZ5zb#fX3wnH^g^Z-AjZh61ZR/Mtf/mTzyccBWgH;~nNlhs;#n1lNEE|tt}7TG2s8yC6xA4-WAABJxn}a#K_C7i*>4@dgTXN+ftWd9E<#1*dLT7bab`H`%zpAvd@{pn-SW;)Dl{CkK&uT*6iXNuSpxzyCOv`B8{IKlGeZG&k+qA$&QAg<3>KZ#;PV*~awFh|auK6ym={&nYle9s9fT2dZ0SW0>Yg2`F&Bwk8qv/<D5<m2n5D>uWFG&~A3*q"
"p5U`nEd*Um~|#7l58uWr5Q68ydhkeBn$t^`OMnaC|l34)cE5^>TFuo~}7dncugv=6g1|~n/jgeMPeFVkQVGvNV|w1TJ<RDhPDg{-x&lbRKYj42Nu;T**#Oc|Tz!tyeq97<C6e_R_8ZUTZ-HFO9U~~(HUWtXyv*gc+t(ZY<7`2{N0n@`vLe_#Nfrv+@vqw8lHRAFPK~aldS{eHrRP2co%#+jv$k9zJ<0/0qb|/Oa4U@%-;`b2F5TJoU6U%fZp=*W7g`*$dhC73r5uCvsD51K7M2fcNlNxYBUI2xgfZP}t*GGL*OQGihC/T#QNM}5h=)5GP_-dBLX=yY}C@>$7VFZw}rXp)mcNXC)dlNQwphHvQEoAnYTw/)!p{{(69VmNrfSi@^vB2u;`Xqe81X}Bv76mG75TlZIDq5b1k|{_d|HhWL5m!Eg`p=o(Hh(ly<<O}D$51pu`XWTN+{l2hESu7|^ioCC3S1NAS6O%s`Bp/s_4Dqiv1o=G&_&H3uh65!m53zaGMg@ys7H8HhuuNr%Hs8e7WhLxfx~JtLaC5kvrj}pP;iq;jr6X3L$PORVz#Iw$O6D>7jFR<@d0A=V@e-cy$<6Qm5{SUtrA1(rVNe0$p%F@Qt_FD5qQtp;(R8D>G#s$_X57QD#LHbh87)/DuTWO+V6=oHinIbIcsC)&qYZaV!T7C{XZ%!9{s#fs-y~@oVvhL7PK)j5w/m-DU5^l4#)YV!lfx7zIC9OL@@n)=(ZZmFEF!uz%mF{FfVg7Qgul`vO6#4Ld)w&mQH!^s+geV*}hl4yz=xv)lB1q7bT5Q`>ju*lqMS1!BH~kW!vc;NG`WZA1;b{O8-az9izgCFlM${(CH&2tn4#$2uFYBv_)ZbVSv}0lp;`66W6FtB#S-FmL2Poo%43@nGNx<sV2cL=>K(V^D0QV!1-m+Nq4Yr!&9~>0mz1U5ZUg7d1!}LB!;k$QQi3SA5#oX0{Niv(^@0%I$fyD^JKK&rnmTt+R5kYy1X}sv9Cb|t4i%xh#byOqc%5-p&c*=^H8>Mcr=@8Wt{&S8uF#Tp)e|aX%Olvlwmgo#M|%hBr3Ta0dE*p|t|K3f}~Qe255$U#`5=f<z+K6}6ZtkV9L1e=G+K%8k;*0>GvE35|ep0jUatyPkLoNaL6S%)FO-M732J12Xp}-Q3DdWK^>;|OpR&Sb5B4s0Ja;7S~&*0DoQ~jLo}8Fdc7`vf6#/u(PV}8MyKmbq*6zN*nSQ9bG$K~C@rjqc;itb0Ln#7lBPUxkpj@2H^6amKdgV/@fMho04$MLtzZ8Ae3O5mY+k/2jd9ieS3l}cq~$j>*6>/$|^{E0Yosp>KL&w8v;U)SwZAZBkE})9bc3+bMEN6e=K!2J{ENN|Fh5{!h0@tx0bm|Au#*GDA2CO>0-V7)XILbSmtZy!4A$aUH}GkGhx/S{B#/2LM!;JMw#_*#8JK8apX!pY36F#Pii4OP-xS7>ILQZi(&B}eFgL;SAjoia$CN2zR2Nn>Cs<safVql1iQh#I&iVUTB4NSi|DSIehc<=fI>y2j+e*yhATp|3Xg_7>R|7^/L)hXxZ`BY*NKmG^8#oj^8Lw60H/QqHytZ11p<uy|m%Ui<im~!PR4w%)AGn3Q1VE(%pz(A(WBo+5AXG4mRtdJsI8T~EyI;o)C<HHS6jqT*$h3H6<cL(}!IrE_hiI1%FPWX;@kXi*7rlz$vwY&deSGu$IuPVJ&uEW%+_$9Pxj*dXtw&%Ps{UB`I>9!iNAQ3At)Z%k&ge6rD5UW|&MvlgDdc(=d$RS*W<ddq18eP_nIbfA^*3jJ5lahCdua(k;+f&E_Wr}Z4Bv+L95=Wh!|6a{xYsoqA%/CZ966Q4@{N6vzfsjD*|=k=Jcgpv8CBym63>HH8lCI!t;;J4nG&jnv}QgDZnTUyLo@;hl!`(oSn/>X3_DTe@Ul;~U_=nLci_>w%nG8AWQ~(3i*=p0U//v6C<UOf<FUx>xJh{PGWt9Hg9x^mr#2a7F<5ZAEx~m9STQkxDADFjG;bt=oe6W@Nrgoa;|X^a3!6$qg77p+4M&S<I*ddHWoFEUsw0ZW1$T<aBy(8+lByK;sU<~M7-4oDLrNux#%BiIqiWI85P`)!B6ws_CDjhmnvYuL^68#;ch5b%l&lgEwF%WKDma_yk62D6AiokH)7^uZsnFu<I_HXCG+!Gs=#Iq72d6#y)&xk2;&tl4uxWMlp/%m6EO5H#;nTSgp2bS`1tWCw1v1!qX1z#H1I>UTcfzUrfh>bB@n98rdNtX0fyEeqZyXpP|Yedg>it1jL=MR$^28+gIy^-T^=iL14QUn{ZQ4{S|o-{!gstAjE*S&c(_O-xMZEMN77ao+iPtKrh}B^L(h`uEbG0P*MTe(^d$L)rqIWEueT04b^x9Ry}3!`#|3@b(Hjz>y8u$2rGr;Z6($TSPcp8%*LP{o9vGJXgQII*Xw`RU=!_O$T-C/{T-/dQW!/lmV$j$%&",newOpeningW0,11,0x1p-12f);
alignas(32) float newOpeningB0[42];
const int fixed_newOpeningB0=expandRice(
"o*m`IEuS<Wtm/M)RUH`{vL>z9}Jo-XH-;1DKt2h{nL@6`-Xwl^>7B7eGS`4fsicl7H1gkO$xw!qtuvDmSHGEFbN/YHB{(L>dYu3O",newOpeningB0,13,0x1p-16f);
alignas(32) float newOpeningW1[840];
const int fixed_newOpeningW1=expandRice(
"h`hBL65ByVIhwq7J~fsklZD$-a=%<f6l{yW5%R+v=qS)dmb6;f0C6TKu-@Gpj5ya)0^ngptAbyj_)bT+`d#^r^dA&;!DVk2TN#&EQ`2h`Q%8@WWK9~$m&P4%$3jQDFLiq)^eFtZ0>L{ocYA@7JcF+bUazj;wMpc+gwRcw4sep}kkr88zXp%s_M@1gunS+0`o70%CNg=Eb93RnL+~Bev})ev+IjO*_KUx)HFE%-g~m2a2<#+*PWCTKB^;d($j}WV-EFp&9H#Fk-ljB|e2jDaPXp63<;pLuk`DFr=31Ml!JVU)KEz~4j9g^A1qD|0qm&&QRP2MX%XWlPBI&@4a)3E;Vy4g`R*3aQfBqPo1I+x-hzDYS3q&|#9>PA%r/S$h&KnN1oE4GR@=k@2H7&%N$G;!t=Yng^x7Qz=8Ne/4{AW(96Y1tC1&NK1B/bNc>rueJ6y9kJB}rRzuIUJxJ1%{8H0cm2pK$UlHjBE3Wi3N`m3plZD9c^3cx*qpMg`J51Z9*_i=GOb&A;oc#HbTB2EyH2OBaGe15_U0;Yp/5vqW/Ei<AT;xhLBV626>N|<OR$@WWM@7o)z$w@#j)C6}aX_t=lY{uteH_oRV$!Tm{+It;7l||%meKft^%PQ!j/&w/T|C-I!p(c{Wthz+_xeqOBH#6JEfe{>tVot1j!^m>NtN)2T5;1Ik+6EI6PmQ9sPD5-gdn#PA<pm4~X$X+GIz>%-ES@efM$LZ&Nj`Lka{n8PeiR0=Xv>Iuk^Z01jrflT/+65I#@qu;=j)rGrhBTjIfyxM6IT%Eu74##Xki*ppksLl>5m}xP+Ns(hq!hC!6^3qwMNp;(ta;J=1kq#R%*QHP5(eHEol-*c@!850b*uT);yjqDr$mRiCV;|+i>HxTt(O=XQ48=Sz(PLokp=OteAFzA455mIZ7ls8fK~TQo#XN`q+w/Q|1-l$^a}*z6Ooq;q8z!VO#fsJQiAZ2rl}Gehv$l(fAXsm|c1H#J^S&1vYbL`XX>)sb>oY4t>Pquu(oF<mnxkwm(>BXV*dt9K!xT/UzRH)NeVGeH>Lo_s9&1)lm2P<`Q`}44@Rxv9!oE^{;0w`pCBnMGUVr#00~GK@pr^t@sr_$hBv+4hWE(I109etL+`sL)EfC%;hz^6o^{hNHBy>F|2gIxif|$CtP7mhRQVJRG0$T7=lbE^nZH}P0&E6lk=|Ga=/~g_q@7+3!Od%+Iz%c!lboQBClfe|XCXRStK5/w0SMkO#5VVgUwPa|d-<2u-i2ex^CK{P+<4XMy6#~~cqg;Wl#V=5j>&K&;nCMSzB_=KW6&i&LMq_j1vucj)a+~om`N1ZU7g9jaLy9y5z|gMOewb/)!`>5+U8+_ZkTFH5*(wp4@}6ktY3^u>-(P7xP!BDO+%ABwdT~ldl;z<wjRTckon)jn!q->{hgSDB6xOT|1SBetq66BJ4Uf>dtW^UG7V*FUB{/TgSG#Y#&y%~n3Vj*!Xi~P!)EdYohZU/*h5g2;SZbwoiGA4r$;PF0gQmRN(NZD>*(_(uz8ceu%bueu|4(k*`c+|o5Ir_l9=&J}7F(nUBBP_OvYt|ZqRQ(ZymeE7zL2U-j9cSA4I)B<Rn*UwU^SEk`E}~Zpdd`#4SJx1kgSpQZW=g5&T5Tn1+mV+mjhuJj5~Xc^804I/pSm$0XhgG<9G~^Q;M$`jnGDxba_5A0QoPub#fXPXO`uJmGV-6QQE;T|2@~tV7ocBb1h90/n0G5_*-D*SZ@+N4DV+_uKKmY{YU-R&iR/^xjPx4S|u(cm=G@F24ibVYm1<9|1(-2`iG1J;H=Y;Y3{Sn%l5#I_o`^v70b7EnT(n`SYydQ_jFiiH15WrY^1V1)d}iOt1g}",newOpeningW1,12,0x1p-13f);
alignas(32) float newOpeningB1[20];
const int fixed_newOpeningB1=expandRice(
"w`%cmoli;&r/m_-TJt5*0xr$6Viq9d7U{dq&/a^t6@|UdAMnE@fB*mh",newOpeningB1,14,0x1p-16f);
alignas(32) float newOpeningW2[20];
const int fixed_newOpeningW2=expandRice(
"OJkL&&M^w+^EmsMMj^2Cw|fXQOFo<zjU*jtDNl*C3AiD~VWOF*$N&HU",newOpeningW2,15,0x1p-14f);
alignas(32) float newOpeningB2[1]={0x1.5e0b7p-1f};
inline double altOpen(const std::array<float,NO>& f) {
	alignas(32) float a[42],b[20];
	std::copy_n(newOpeningB0,42,a);
	for(int j=0;j<72;++j)for(int i=0;i<42;++i)a[i]+=f[j]*newOpeningW0[j*42+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(newOpeningB1,20,b);
	for(int j=0;j<42;++j)for(int i=0;i<20;++i)b[i]+=a[j]*newOpeningW1[j*20+i];
	float z=newOpeningB2[0];for(int i=0;i<20;++i)z+=newOpeningW2[i]*std::max(0.f,b[i]);
	return 2.0000*z;
}
alignas(32) float openingW0[3024];
const int fixed_openingW0=expandRice(
"r}0;mr1})NUFaL2ck((|dnskbO>8Q4=lkh;-;nf`x)XMh>zI4HfdAO|8>aLl%{me4;^5=V(QeY5`{9aE@K*E$4hMj%26q0!ncj7N@$*>lyVR!a0!{olk-MeszM^`DefzHU|pi>NTXVJOmI4`~g5H@5QcxpD<h+>Q`Z!ZuS92})`P)T2`{{JJf_<x/ys$o<kp>ibY|(NQ(R{UERxY/Y;)xV}GBF)Ly1G)<=efeoNhc/BK&40%sIlRKI8W%9LyvIXFfosoTE~hL#I6b#u!#dOMLSqY2_flQe+KN-1g1=m)dwouh8EF-R!ow`iwyjUMe5TjoOZS6bZ@1Vx2-c3q)0{WFe{_4#p}C/w!<`2@tUo$C^z7#CuTSKSMP23RryBr+4OWR4`4htEhYL=}0xc`AA(<ZrH=B||%5-X}L_Z4go_+3UiT*cv7h%ryw_2P8O/8=5&zLY}LN)ea/Mm1^vUP5ulWK0}L>P+NsqU8U$4wQZ`AgH<;jgxq(6yA|%E-eNDV$xPf<&dTpRzYY>}KUC7q>a8{{R#%^$mZvIl@oiH}4$%Cs(d79%b~*dRO}JiPaOMY$QNxKVZjZXLJABNU__*QO6/xyidg7Fdc}YnH<O^cr!W3UALYAY1pv%s<AG>Ke#%FOM)m>P_hCir1<=(^%ls+B<q_geS=BL^V*i2@LHoF&T~opnSDwsE*HtmW!e*Y5AjD)@Bwk(k9rrU7!9gPqnCs-|gK3F7MpIj<cY~$+cGJ}NrI3<J-*Y1RRAwOwv<U-;{m`t*5N5bw9nU+-5LD!VJvIvZO!fe_n2_sr*q<_u52W__f&@Bd7oWteh-Aq+inqY7E<~2{^T*5>MzEkCr%)^yvb6=&YyC8-hYI`J`41Ecb%#Q<ViJ`*BJ$4}I!-b$@xuGQ9R;q#Ylg$|6PwUIGN#^nt{-ya_4cnt`Gb{_BH(v-G1_o*q5@=1uUXv!Jjv%p9$a{N{%0(i8^qPE/xzt5tf@(G-GIFGmG/dxuF<5;T&<lM;T>0Cpehr2#e-fjYez4BmMS!@sF4@2YWZv7!F(eBrBmxfFvBld^3)K2ThpacsCn!stXO%d<VM#BB-/=wFkHO4P6x-|;RdBp9@p3&s<x+zc&_^lLM^pm}H_sf%6qV|KktG>d!BH*D*$tP~~ndWRWY^Y{I_N*Tk2^sbyO+c}WWmHj1^<*KIKV`NA9Kdix};wAc(n=eXU^2g89(*&h*vNYhu`(bGItn{OtcYu_W16L%PHb1dln_d7r(YYb(H<&/e6s&%xwMB()Th-W-hHY4aLourZ44hLA;(YE`fB^B{=FSf*BjZG-#n;aQ-O#hEBq~wRkyAvk7%`X^|<9pBZp(m8vy5JMP@AfqhZ&|KQUpM{q|XHDOA*3RqiPj8JU<Com+T8$kdDh%p2wkl1CA$j)j#d}h$9+pTe31>0U)eRR*=IK(BoYb%nWKb9FheyB8D9mT^U8UA@01!6+4a!l#9p=c^8gPUq)g4%PxA|>/^yh$1r1%lHKc#8|JnznKho!+1*ML}5*AhYDrD*oVG(Xr1Tnm&IC{=c03qV0329&`0/0}BW86u2EbTh3W5s5*<$W>#!B<H%m>NyOP5AYLx}/|d>S#tz+66{hlRb%+u-aS=lt*8r%z&;^<qs%Xt@jFcAs^A{1|Yfg1x@9{qo}T|4DwP5hWO#uf`-J_Y^UotSRyOTmQ)!%@k^;8clX}vFt)K4fn6RAg~V<}Mr_y(}{63v)^f$H6Q=rz9trNmIuf8Z;R*u>QV4|`*j9aCiiswp8s<%||ElqYd7Dsw696;>wEUmWRFj;lir^{L(6Kjo9BDr`E7$(zMdZ$UPCrC$OAL{l0u_!spn|g}GY;+&4Aix%~~i}ul@bAF>qgS&w}DwcUe4K(tW{m6HjU7eSD/)VfqVlpM$WZ|%Ee>=uPCQw/r1@lHw30r8_r*08CvEAeX=)fG_mPk}e/I_%!LQ5OG(OdK1iUjV+Cl+22F`!wArr%;;oeNSAyZsmaY*o^Q==H*p|mh89KU8R(m22p>QRlTi*tP7SOIE<s;~%Lrm!&s%)mi-WA*9OWMIm52zYN0YG4dQvcTQd@$N6U~o_xJZ!g>bNlSFDqPynH~+eGSzK(oOPwKJ`s=TS!^G8d={gWWlu*-&6U^V4/n&D6Zcxmr1J79-W@#B)ynbM_W@ce9(|;__$XLmH1QifDV-F&C2neANXs00|xJ>x>5w&tZ$TW%B$=8Np~0bj_glWr(nkVb(/Q8S4by;Ll7Il552l>pogpT9*FSxe>kEi7LJA1gYB>EB3M}$ruQH<USA3o/}56n#YmYXtW5Xyp;Z$sLvYa}{m(LS$f$R^ftH*I~2fjtCz%z|0FQoMWYB&-$@eJGaS0YA3tC9aCLvde@LOGK;t<Eo7Xex*g+l(`uXH}OkOA}zhg|C%F_gou!BO}jXyjpLEu~z`9aSO+5^DpXONDX)14miML@j8)s<1rlzP^Hm(SW3sCeF82$xJ6|$fcJ/5yI`j1lH0hIPcNr$SRYyy<sHO~OM}%/ePB<LpW)<9UiRm+sNdRO|*d~8)oyDr@C}<|>t_ph|Tb3xB-_}rejAh0!7q*|}Mh!M>UqNAr`;G!Xs`lA#Y531{T%E-ihHo$#^KOHK897!>1{I7M!{vK9805s-Q)UB{F1u>2icV4-x8bv63QgwM0ahQIH)@pI_PK`dYBWX|h46!WYwaqsWm6qSf1aeWX5{W{%=ZB@WMwo<V=-YfBqCk_GB9R`;F&At^#dt$KWe~D|=k6yRD2iloOnhFR2#GyZgpBvypf5p5ue(u@CGaF*l-qnuevh9$htO+UO7r7|L=#7)$Oa)<KmIX#a0{gSc-EeMNv~fK(e)Z)esy#qSt<Q4vHd$HwD<Nz2fAO~z%<{_W>/rz>2u{<nJMSE7Xe|lz@O7$xw*-!r$q2%SUy*bP6dUn/nB@|Bt{4w^hJEz{@qGExx4-)C<Xn=KK+cy8W7-&MaTJ(QBa-#qlJnJW~E$cMpL_r0ss%T/Td4l_eB83La1NhQ+m7=8j5i;/_#VORHQ|Npu~v(_V3rSWYFKZPv=r4>DJKIIIy>(_1f8WITdWS6w*I^iqv|w)(m#@jrH-VxR9tg}c-B7Aa7Wu+wx&4/e8FBE3}+@xO<!MW%w5x&Cev)6<n0^T>o#5ejrA+FS3Rp6Za0XqxO%-gc2XJ-hR3unO(&8^l8&sw6Y*WovcJ&I(5#fed&8dEV7JAD*ivk+dN0;#j+hOu+XG==dK!{00*2*l#|9!o+0Ue49Jl44gTOY;Dr9{C</MVV6O+S{PAgf86|RH@@ITTGd~P_kAi4p+3m54X;4xZDF>B&umaa18UiTIO+^)EprF`HlLZ39ey(MCyK)gV7dW#a~w@JLOXbAlCE3+vH&<+GZPuHZ}3#Xi*R;qg6O)$4Mv4pZ9JbZBAJa`*VUgS0xeo69erX|sVEB>DR>q4za(D>T2icD=z1zgcF@)3}35v)jo{/{-sqrxNCQ!k|Zl%zD=7^48i)QGegmXv^lbD#mh1xP=1|GiFQ5lLT5UN={b$R>dy=9(J0MvPT$SLgYrwt<%ZQy0%=RJb/ZcqW)Fyo@7%zJBJppg__EPt4-m9JM{>cMIVFNpPetl9$1%_q9ZK;5tn)yMJ7B`"
"F^_+lB5C#CxcY$0E=yxuXatzkF*r^d3Uz8OI2b|K^<q4ExlIQKX>RbfW9oq&4SchFWP3X^(zOw49v5@-3M~;Z@(FV6(W$J*`$!0@8EWIj5*pns9Z14Lq;gPqn{~fhS@qqDdaRr~6RI5suoIamoLwtb1{h~;nH~>E*PXNHtS17KXbZtajgc3=~2$l8Mf6C5{Ry%<W!I^x53dMmeGX/C8bQqS~P1ZV18)NSa&Fa^s61AP0h#$hN0EY1fiG+s6BI8u($b>h`BM05WqumOCq;<~KV<uf$15GQB|*a<$gGo|_@13}t^kV3<veSR*y&2Wnd!$nT0sSm=KX`RV^r@D`^oDVk&_=Z7oEt~GM=B0hT$$@ZfBI7Q4U-sK!K>(7jHUhg%HaRpMw>y28GMWU75sxQusy=1E<!ePLs8);hqVfC=G2>mve}v4^{~lEh8`~Z3vp&r7is_p#iVcmP(l4`DkUs^r!43`LS{~fXSsArQ>OtHMTAgl1EUFKVrsU2U/%wotl%EWH6>G7xH_j||)Kx1wr-%HlS$(iCqyO+z%yU/$ARoj*50TrMl(%H|Q(%cB}vtXAWW&dFN1@>!PD*r7bYYgA5t%cxzb6<#idS9{Th-nn#Jf4hfUq&+|(kd6BL`#)xIGB_1fYmPXZbC>;t+ZWp(Cb)v/m=5}OesI|*iA*P+&=zUjwF=`O6So39cNJibGzgSa{;$op@k}5JLO=30FQk<Gp9(vRK4|ITeP+AUK;x6(R#x-z3UEb|l`H}R+l>tBH@yl&AuoF+SeTONnXN9;yfy`zMAjkR;M7tNR8A>dRM!%<P65>e6f5o+d9qJ1wZ4M1vXJ*xylbSimu0iU7CZEA0i*x16v>Aei8Pw2!>svgrV*MSM#H6EE1hJSu`-dOhpE!{^r4t)S_X`SNUdspR1k_+6DrWzJ1^CKXM<y!9rjGiJ~rdD1$(dSB{7Ydh__W+|-HiFAs`YTsO;+G=;E=^~@!rmHo#YZU^ZHY9lNskuIRUaM&SHfORJYYD4bca|wGx-2j|}oPx7|X%Vie{~-R-J7L1b$y!xy2JNO;*jj3ar*om)+tWDu2r=cQG8*V;vp+5`5-v&<zjP{p!Nu{Y@CCH#3=f9;lHXnRk}^OmeFd*O%>&X/j0KE6;3sRL^>M@}vN;WA3q~`<EA(%a`PQmPR}yt|GFSCwbpe)39gKphR>n6CD&k;U{*X@BlsYwfU}{ls|tfaLD2f@@UI@ayS^pKct@{fNe^_#(ttaq{UO;yQjavS+9ESXje{y;8E9SG|e;NeX|M$Nr<KS@+ymD$8E!6%%SL1W0!QwQp(E(zYRK143nwxO&1)~=ON1LZ3RVbf=dI&Z(|Hd|QL!GQ*wTVdh<UBR;eT>ID3z+!eGq->(lIDda!JnHq~ADi!@3_<aKUA5~K%6Di&B14RrQ!W^hF-0LP}_+w{gpX%WZ5KOg5bw80O%p$^^Jzh6A5q<u}8G<nEA&ql>h|fKa`mPRcKGauTQ#8M-n^;=7{x%Uoc=>%liQ}B9mmI0DP<07e#9wcD45>4-7Ohb7(}Lax$`CHN*@lQmh!T<l`9@Bmp5`jR&%kTC6#ow(DaNORnvVC8)589*u$!q-J@sxHy;APYQ>ihir|fN4OMs/|ih54o_kJlTMdBbz>(bCH4fqh`Q7ioD#0biZqu+swKkDR0Qz>}&>lRKcQH%`>0pbFNxEF1fT#99BHu0+ui+ZG!_awheeIu<k7bYEZP9Yszc>syr4SSro/uqul2Z3Bba*t0dz@9*#UWx!m*xHZwreO>R4r!9A4Skk=HX4{5/Zx(xSt%m}{6_6jOiEkCqn4Vw~3a+`QFk3}76bc#/S*_/cjxV#ThRuUm@usVNi*FOdrarKoCg0m|8eaNwqDOqD3Dfc{JRT-p5gC@rvStNbie18S+O(h77hwhhd_&3U5vsckj78|d`VW3Z3$yZs#{q*bqJvB/A49|oL<OP{*QdPz!tqCnTKVT2(RLrJdJ$ioh$d`33V<dx{J+VSjnSU!e;<>5z/lIa*4w_E>wEB<>N&SnlLC|yKW;zt2Fk7zotqAi`f&=&M`#XwcO9sDT$>ZWv|)u3Cs`<LdN>3S{2lYj&*CLVu@I{9ji)=lTAlR&An!5Z7mXjxBk9>BJ9z)Rq_h;{%T##(M@`KjqyL;w+Bq+NQS#BIzIgB_7%sCK75%($O89tpUjM-5VYBS=dzS%||mc8#>1Fc5D6E%1N(^wZ@}nk3C*w-_n`/Sebp-imm+(S!(&M4=S3!(`n)U~4`+g%k-_%^KD&;&}ghWlwX|K4``O@/TE<JLO5}VY%aY%$lPCC{#N1djFGeHJpa}6q^nnwZ1^2W)O6of_YLC/0III&1dgNogSo@>XTPwGe%osCKnjnxVc4#3oJ6J=A0#Pp>{4(b5Vgz;W8kE7Dt>r/sGJ2>G6mBLfeRp&n`J5(PI70)cyND7i%lcxKfkj>|I(@laK-O03l{oZbI>jiy1FaKMx!t`}`!|_bnhXzH);EQDuV4{-Gp1v_fGm0bcSZqn|FkQ_c98ARutoTXzk9wm;t<I$>zlX|BMLEiW=2(5fKzCE6A(^Aem7%j{6G};`+vB`Ds8d#gF&VSEP7-_~H/s`Mw>N(/I_2Jm$kBCi;3qYX*Cm4w!4X_4yOdHiJV2qKSD;P9J%IU^e<|o|A7l0}(_nCKYkdrKEQ0r--=fpEZDMSe}Jj_YKKnMvks88rl%*}y}6LX~)k<|lF;RPjW8Zl}7F18~>-wY!0Hi%PsJ3u;%wioSA$cudr|A~nX{x+at/*$jT*IfjB4Yxfe18B7G&r*EFXUB|KmY&$",openingW0,11,0x1p-13f);
alignas(32) float openingB0[42];
const int fixed_openingB0=expandRice(
"4@CN*MWI1}lH1I*n9n#+JkBu9P9GK2NB<I!_Vz1(HTp{e5x#S-kO^XP5Ccz!3Z22B^Y87pmWj#S%379vmCyYVDIOpI0rv^!75kTE9)JJ<",openingB0,13,0x1p-17f);
alignas(32) float openingW1[840];
const int fixed_openingW1=expandRice(
"G4+Zp0|GR*9hr34T;Ok6J`C6$8_<OHtYz6i*DeoL)GvmLf{G3I)%t!5a34h)z^ZeBYIJ3T@l827>)ndpm!*rC%27jM5JG3JgLrYGSJDXB+NI;H-WR&YdpFfU0h!`my^Mn!lxqn/i6+hB<Kj@WLP_Nv`0HKc=4*k(pk;Uo0en);UI}==PsxJ/s6E5!{kLcbAnZ1u8ysfzAe&IoF{WfN1Ik_}gItV>kU}fz6EXr/Av7Reyv`^9R=#Hl1Ls}((gC!FydfcVdXowXeDlS<;DNOP9TKt=)#%2G+*<pd22g^d5pBj<L&QTzUtZ(!3izMvr*+mqEnKJ^woc7/U{(onLP-nXp;KCoS}waoMa}`^Nx^bj(8&&v%r7-10aUY-YZ($7Ssj##KlEvjEADkr&I&B!Jp3n|h5AHI7_r`u)qK#h(dTr%Q(UROY5j`A+n%$}FaH3Ix$EdP&1z@ZEm^HTCVrF|fU#!AsZVyWx#q/g3umIE3;BE1D;NNLWj2$452YTOYh<3Ha8j$lURO=Jm<5S8!V29_6ZYC*u3d>zr=*D>K91B`*m%iD0`-@oy<mI*t<$G4q+Tl0v~B=z$`U%T{527AL-d_-Vxe0X85f^%*<*gzAM)AL7p){F&Ht+Zi40=g$c*l^0)t-X4SrH!{fheg%fa_9$InyLa(9Yq(/^zQh_z)u+NoJq^jB%EJp=;41s++s1bE|pN#O81v>i^kDc_-Hq4Or-gp6|sFtUPlbF)AqAV|+9F7}_M_Ms}{%GYlsdApg-H-pXW(i6ZTQqLK;jQ8b`hYiBQYdU5Pe+ejW&muAWbPHyG9J~)7TCz5Ba^zRQBE`Bsix-Kt^_mcQ`!K5R&i6q;!5&M>lCHa71F(=aL*POp9nkzif#kE;$uPBuRD)$110+TYW#ADt0g~m~k5oRfh|TcR<<`g++sbO3QRrCBRt3tIf^-cq>NdFZ+tT+}ZcPa_nw8!v0nJG8y_$ori#|7M<E`g@diNu&GS/z6(<McEurwqvt{R0iL1t*WIc2gwCK<&<eercGI}K!1go<OH4*/qgJ=|j+Q$vgOUyxU|hnd%klkfsMhaq=|1&kLAjYMb7@-N2Od~u1gN`g3@&y|V0FYj35&>B$&DC+s4WB!``ZGO}&-VLp+b#%I<uF>3mW%#IJ6)e0uL{}{Vp=lZ9Zy}02Vwui012lCThu=wSQ%NWOL4%stKy-*yfhRdZ9!^5463#+&vsbw*i/<q7Pk{~Fbh}cXt9kLg{7kMG_fHZk7HW=pnt8;$*(2ldAUF<AqgxXd2PWi=z4SnotNTV>6Be|kwjSey8_Mx)7T*fhW#E/_#Tn&s{4+zRu|(yo$BfL=UbLR8%BTWeyJkv+Ge4AM0/631Ph*e^g9aT8jqNZ5qCp_W1k^A@2b}avHaAYcGqoYgtaS;}xHBfSS!jTzl)zsd<Jb!=;`Eo2Yl1EFdbjjhhVMJe7DMhAMIsqt^6l20pE|znrRG$$W(3(<!UT!vdbu_;v|LXmbB05kb~YqO0f/C=nrI*pRdjy&4qIm;y^1f-+gS6RREQS/ClyDrWnG5kV#gnE(_86AN4D&>k/ET#<wG%f2_HEcW$l;bfpTXXvKiL#3s3@<G!KXrj71Mbe-SdKAP3Cx;IoC-mmT1o0f23/jq1lz*e96%me42iz>i{yd1eE)8X7xefj$En52`=1c%g@9L_w%12f%&Np_44Qmo*iAV+~h#qRI&Zy{b9B%Q8Ocq({|BQ4+@&GGf3!zE=2|q>7jT$RrG93i>NbErfMpN0FjPu*(ZuQ$g$;3^V{`Teb=|65u41!$Gx+;G1Lya32j/%w6G#kmhh<QDni`QR-2Tgz5kQ",openingW1,12,0x1p-13f);
alignas(32) float openingB1[20];
const int fixed_openingB1=expandRice(
"Xsy!v0+%j5p$=x+t92#x^R%=-{{$ddz!MZfcJ+m>&^x(PFHkWI",openingB1,14,0x1p-17f);
alignas(32) float openingW2[20];
const int fixed_openingW2=expandRice(
"e8Yy~<^tMb+lrZ`$nsYOI8Tg!%{OiYhUUJ98c`l/Qk^evNfCT<zyJUM",openingW2,14,0x1p-14f);
alignas(32) float openingB2[1]={0x1.18590ap-1f};
inline double openValue(const std::array<float,NO>& f) {
	alignas(32) float a[42],b[20];
	std::copy_n(openingB0,42,a);
	for(int j=0;j<72;++j)for(int i=0;i<42;++i)a[i]+=f[j]*openingW0[j*42+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(openingB1,20,b);
	for(int j=0;j<42;++j)for(int i=0;i<20;++i)b[i]+=a[j]*openingW1[j*20+i];
	float z=openingB2[0];for(int i=0;i<20;++i)z+=openingW2[i]*std::max(0.f,b[i]);
	return 2.0000000*z;
}
struct Leaf { std::array<float,16> z{}; };
alignas(32) float leafW0[1904];
const int fixed_leafW0=expandRice(
"=Eq81k&9uJ%^R`1ABKP(T_)wgO*he4T81Rg{3ZGH93rA=BiCt1jROl>>a66_#6vf2Gq&^5j^vh-%+_#On1hl4F7(x_RfWOj!8RtF}NMOaAuYie8pCDR(&>&|8X152J_0KNo/WAu!RdhCeytc3h-90mfOX}IqWZTgHbBno!;nfpahz+%^jO{#OoL>ugp*fPv/1~gsNG45%HB&gePH$l9DunHZqADU|W#M2mOgy<q/=i=|C7!7FJ=KDU$|I|8A9Yi!5p^Nr&jK(Xvd)-9uM}4Ml+G&E$v4o7Yy;9cmrXgk*<;v`1v_}6*tl&01^AVqGXIp;a)aaz3(by;K|l%yARV-u$io-n;1n+igFsd(QyyjZ_w|R-HIBAXN#alkElg8bEBA`K$9hh3o_CaMN&sAD>vtR>0jQwd2}`$4/to>-!*`QYW#oAnzM>mR3ls|DfXa_vczC=ICe=4V5qC=o!<r`1=z-+A;q;2>$(r5!Xo@*lPhG=kNFp}Ip8nnwep1lyqTgXFU2ORUC}E!L6U<r=w)vaaCm|JWwB_Ak~%niBC{#4RFJtJPzu3-GgT_^BBWk|@ws<}Owot~n!-;5R1~;)^n&`nA9CZ)32aAY0zD-MIQnrkDR+v<lK2@MgUYAk<=ic#zZ!9R{)n)j>r#YjerhxP<uYP2k/*v=eF9i`_DXSaVBUl9qV@SEBAtO>TE2{z!V^rIrx*KiGx%;A20^o515;G$APX^YXbr~Xion^54>5>kx-K30yD^Jb+REmgN*1RdaW$1|TPz{04imbDC>Y|sM9wTlW*!/_G~=o<E99~NHhXZ|hWc~1KemKbV6{k)&qp<;7nC/Wk6eTnZR_~bkGkdH`evAf7s@SCSY>i#v$uoIg)KbI<&9<*{I(meA6{|-bW@npZB/QW;ZycO=HZ>qYM8Z>WZC>}_BA~Wm{Yi(77tuDO)F&a=*2D;=!guxES|zZ@XwqVwk+&B2u(ydlymyUG$oVP4<^gh2BO;vyi+u2S(tSKmmvROuHqGFRV-A+|u/N|=G>oX5sh>Z0fgBgNvJ<S;Fv+x4#2r!Q;j&qDTy/A=oRQhGToZ214Vo>)D(i@2+Q{x)>yca%k&r!>teSIEwUsaihh-0zAX70p+f+3Hb>!z)d6Upf3fgRNg-&jCjSKLA)Gq1HV$KVgGhqJTbN*bH0DH%p{+;;D2@V&F8gGb*h=}NjEt~p(L7LR^D4c~0ay)*m}ZI3Kt>R-DMDI^3==8}pT{zZcpiae8HGSde=Y!)>I4C{E!`/|dMJSmaCYm)hJ^B|O3VutUQ~c872`e@4fjG#=Y>nW00/Euw3HKaBxAu!qk2p5o+l-SB@tKD0JVZOcIEjc$b1)dv%4|jpZR^7C;}r%6;^o3EW7+9=gJ-IH=|qLdl*S65R@E!dDp)LiTK=qix%Gvcg03GpN>Dm3pmQeydDn>yLAqgVT(iN@KLByDrDPZarJPu)6}tM2`e4k+Yn$d*=)F;Rw&!HSn4>y!>sy0uL(>}nKsVPfy3@2irN<0n#c|wUrQ7TUw(f96=ufE<@zLZNdJ/^K<~tavexI)-egMdk<!O|D2prsV*piW>0QAz{83H3A879vzjfoOhqWW)34%=4!oA-m#A#y`Eg>EpvXto!UEKt5QpkshVE<y5Us#h4ew{Sc!6uH<NQwzS<JiS_vD2gk1WYk1q6HXe>kk=k&cghWbMM73b5ls~4!O>Waus^az-bYj@8OkXX!-P(($PxU8~TGh}9gW}OV$y>6RUETDg}C$nusT6cf861YTYz(NgpP7J(Qv;7<JGAmY{v80SK;6L8!<gwdt`IT!F}K0m=+pOks`=DdW~q0Qq$ZdnsiUVHg*Cql0^To/;GDib0T92kfr0fQZ=CH4jm/<%9WCVtE{a_Kq<x91aorQ1ATPH^@<v{QItb1LrLWbfxq;cPq_F5slW-M8j<0nK{DklcR`Lt5*v6Wh)XDJ7nOC(Kh44n1PY7%8m/V%-qd+%cwI+NulbS)PnTG(hI`pgNH}Y^IoZZr5piG7r1^cVatp<nT{T-=^}D%87;Lw2p/^!Yg6HlLPXZSw{BC#a&~|aWTVE;muVlDPlP^9K--v9{nII&@Kef1)RfCpHNRU@D4Iu_)R;=Tjkp!lb%7Tlwn-=R@O)~K}K77I+)>zn-/_Q&s%BPDAyuyLXPL2Amj*xx8G;xieT!s6u84(SBJg@`7P(}7$DRN^9-/*RWw9^g)vW^=UMjJOrYh+qh-RD}Ae9dm`OGL{#xQzp8;%LNj@5ExFM~8x58NAi8&sQ!(8fB9VwC!3M/B@zJyU(UY2ZLho39)gkBv%J63eeOl`f!9^wY`=tP~Q$*p7{CH<&_UC<PXRjL|%R5nAliP86dgFD)V~JQWvuH8DLyr#1e%3}OJ!16s-y(wUCuO$uUSKI1tyd|x~3%74ViMKZEBAz<XagksSQP/fY|J1DROy=(wNdg%8ZECD!Lxe/EoX^yx##tMnC+z9b+(K>;efiuvW(xb={vM;`$F}C;uY(305o=M==EXrfe25UeLJ2g|HHB;JT;b437ggYb!%3&LmA+A-Z&zc;$`7OD#Jwt&9Y_YwQf/Ahdf&4@Xkt5ES12(lzpz0`5OOZ!X<SJFJ7uF#a@~fPzU/Ud0Q-LDv$&TOkp+!3c_k0ausi~n+%E9ur^aup`Ym1dANNF&vz/Jzw3OjQZDmW}V`^b8=Io*V{=nv4BR}OIMlhpl!4qZ&0Nc11JHd-K+4%P%ZIbR*Aftxdoe+(7OV>c|/lQ*%{h`Y<kkRM2-gjk=bPNhd~XCX)!nsNp(;W6>q7~m>;SWZ;9%>!0o|)q9&&D}y`0`=Oya{YA5LVs}!_K7^8bbO<kNwam>D_=>xD&a&uO3>Oz*XCCaj(HU*`yM%D7o((SL5wKuXnb;e<#Izp-AllwY*t3n1~I$yM&y(6HK}}OL(p{/I1MM+Zlp}r4NJm(i2aWIqOwF8riM}TBH8@IxF!`^V}{5k|0N9Hac|FNL%2L@STjRoA};+4KBA7lI9Xwqg&ny9#S$2XVY(&Cr$zKe8^*IWE#4#x|}rg8+4fWat_WQlr#O|LUc`~@7kjsi<9eKt}9Xg/7A@6zAlrLtL!K!B-*/HAY-zMGkt(2+zJ2L7(Ylf77(nHbiFR48P+-V<@$l;&>fVf}bHp1W>ybZ(t1CFYO8(w4n7mQ30g^ZNl)z_)akim8XmJXifNLhH5IM+bj;00)`u)m2P|VwqJTz1(6$h!zx&cSphO7GaVd-~2U4UkrIL7enggA*QJjJgPQP(o-vuYm)kG^le|*i5;4$p>0)MlhX(19_={$=i$kocinxBZj+h&*It1lB`<)<uZwTjXr_Zb`4Eja!Tg;utP5W35@F;3~6P44~&z`!72X9Yh%}eV0`$#g8I;{DCT%2EnX-QfI2honz1%Z7LAvEBW`S_)/=G#(h|M4bmBgOdW#E9Px=|x+Y0t%XA;K7Zxfev%~Q}y%zVHtC!q!K^tJr#zP$!ph5t$MblA<tUL^05Aevt|$H_~fN}!)T^7GUU^S)=ScDQ-YgJKWZMwiyj}4&AV;Zc2OIRap;@1pkjgXM96}9nD@g/#TzD<~2p<IPh<h)+7g15m0qJr+a9<L3%$#a(lp3=$=mPH<<<{_fOKS/p"
"qqB#-^=q`fazEz2Cho3^8wxjvoPLSQZ$v++GrbKYSIzr-Nm%{VIjBdKBAeTpskdB=g#0RqcLfbiNt=K`lI#NoFtbQjgD>^w|L%zh_5P=48c1Y^1Q+kJ@Qd_CMG@V9WVy`5bC5GOhXnK(>00G7&G0(`QkF*e@`%(Tm2o}Cx1HyD>g!;8CqD$2tg!7SC&/&9xHP+rGC=|v~6KH&%gx09;M3-/uBbN(X*o;G{043sh={efqY@RMAmA0tCi7EgtJ5nU(+~-2`DL7swhNO)JnmFXtRS+9s)*+cQK-1XsEC6uy_yok@Q~N<7p}3j~EDUbyC2v1Wxu>_I*`^}>`6ToTuEC+4!k5e(Vri|>G`t0<m~DS|_9~JrxndVa^w!2lID/KK<y6jwD(EJjLkX@`XasE2#zy_`1<#dnq@^z$Ys|B>%S=iOcwF^_DIXc4G6OPkgy>tsqEP%iQpRRE2/h$=JRJ%8BAZq6whfA=d{RX5XX4Vt5c`2RC)rtpw*UYD",leafW0,12,0x1p-13f);
alignas(32) float leafB0[34];
const int fixed_leafB0=expandRice(
"N&;2/Cj6!&59yo0wuwuC=aiYb*s8W@^VyTH7<*WDkivkgZc9iJL+4nBD!ZYvK41==&e$na>69nJJv@8K",leafB0,13,0x1p-15f);
alignas(32) float leafW1[680];
const int fixed_leafW1=expandRice(
"7P#87EU-ErJG#a*RtQ$|70Q8Ix@YQH_I9})bsB1`stVd@&Cx>|(>M_dVA7&B(~8uyzgP;@87KTj4Ir<{&IHtpkIc*fTSC5`9WXF}!R6)q5ag6~%yk2FQ_kiLWw34<;SZ/+Aq!2KSHp&0c+BJ}EKx|M%Wt$^+H`}29=Q1FN<5N1NzJvhx5f<eM^aP|bp;bn{Ly-e%qgC6waY$q{u~1/j%92LO`p*B6x;<WO`xvX<~Bdmp<ZDDLU}8le+x/}1Yb(Z`H<q<l%R#Go0AOWg+_<ASxkrgS^Bt_-XR#3KBd>Cx3@s{i$/Q8HAc9$mF5P-|VKvdt^E{xB%{v20#n51ehWbvN>pD}t6|lfBy@UwdM-TYtoxFNfh=00!MKmfZ=jxys6n|iyo}CsZ(k&-V=^24$u(+~1!3@@;8/WB4cWtw0+1NcOi+oCz<xX%hn<-QdYF*@)EeGmx_f(!Lzf/+igB;lKx=>^kgq&1xwhfeBQ8EQ6$Q^$dA`FV(>Vx2o~FuhP<5)dvyYJdu/h_/O!c)/GZE$1x~!$5$ti@Eo>7toh5}&r*IGIn@2`5=%w@o5Bw~gNjXZMg5;U^9uTTCuw#_XV=dUe@`VAU-VZ;<dNBQ4m;-KITmXobARJyr<Zxml4sXcMqZts}Y4jo{|h*VCi6S@lr6$T~BNzKia6pS}@K3FjCCNh<@od~^2PSBD7C$+gnuWTXDYvpEJ4CYu(Ts-EwAN4ET74lk1IT1J%s13Lhy9|;O|KoV=Xl|YozaH1PRJ@UUu@MHhS4{C$kTZXc-B-8!j%Q!DBkB-k@Xh*`VH&zHibmwXI8(Je8)=/=e-bgMPu6^KQD#Jir%`AE<fK4b%/l7wZHt@28#ki}D4{P_PL_wngQ^uE^;pxQ9TAoQI2*=8(-/&N6Ca/DZ2w{M>)!zoOWfF)GkL|{G(C0qz^7wwAy)</sbpcU>G29j36_X)Sn9_EF(yC8%K3}DwC{^H$O(OS*A|n9yfvs|xMnQ1z%zkcI5&+y<1FAt-khdk$A5)SL3-PiR<uYP>Pdgw4-tTJWR@Z6>4by;>eOkEg-FV$g+x+J9ZplT=2*Sh6W#;_=xXtZA_~=(+6(>d$`^bj#+_{6;%h;j03!-GWw~NL9JF|*x@6i@X-(X+$!wx$skIMf1G6l2v8Ng9u6Q&=Q79&/$6/V_CjWV_+C*Yn-D7MC*mrqSn<-v*wJ%S7hMWt1u$u}3$9;4-iwgSgm&-1V^FI{(Y;hInjisB#KoC0>Ax1M^OyT1@1VQHI86><m*}0{_A8$KrvKhwlL{0m|Walc7OC##{)dI^dSOo6nClB!G6TQ)f3^;QMUxMdb`L)i}wt8_I*!wA^LP;Q>yY$(uzh$C5F5jxh1jgmgF43NlC12;`DsDuN@eW6!gLd$eXp(a@uUaE/me|dcs*qSr40S>Pf_D5O69J0$Kp{s_8`Y8w=vHaHiaxm+-xefiTQJW*+gCL-YAfSx1OFy@wiX|p`US^E5X%M@ANs-#W>!!XfB*mh",leafW1,12,0x1p-13f);
alignas(32) float leafB1[20];
const int fixed_leafB1=expandRice(
"n1GishJF35;>~F0%tt/tjkxRYeHQ2EKXOunmzyDjDWU0Z@uF<8",leafB1,13,0x1p-15f);
alignas(32) float leafW2[20];
const int fixed_leafW2=expandRice(
"Ol4T`OIH{cF>e349}baf4/uTHz8L#9(Ty205A7=^i4yBj{aC~X",leafW2,14,0x1p-14f);
alignas(32) float leafB2[1]={-0x1.2043bcp-2f};
inline double postValue(const std::array<float,NS>& f) {
	alignas(32) float a[34],b[20];
	std::copy_n(leafB0,34,a);
	for(int j=0;j<56;++j)for(int i=0;i<34;++i)a[i]+=f[j]*leafW0[j*34+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(leafB1,20,b);
	for(int j=0;j<34;++j)for(int i=0;i<20;++i)b[i]+=a[j]*leafW1[j*20+i];
	float z=leafB2[0];for(int i=0;i<20;++i)z+=leafW2[i]*std::max(0.f,b[i]);
	return 2.0000000*z;
}
constexpr int NPolicy=80;
alignas(32) float selectorW0[2880];
const int fixed_selectorW0=expandRice(
"BUS!uMaX(5n;L`MCx)etn{0HnA>kZ7(42Y*e~~e70z|sd@w0(JE=&4|5Sje!FjPm_fUcMUrMxPeK}xyK=h$Mb5A1Z-iCwV>iP(0~0f5PR=l804^qp`}4/%j2k!_Q354/s7VuZp7cbq4kKz*WeSP7>A=jF=ZOFcuCQ+)-V_>Cdo7g{K<_u1TQYVp6;tH93B<!#gc&>kk!2jaHL)KpcKS$WsLwCgSIjT<(lbPNmeS*E}U=$LTN9ePDV>sjD}2</Cywc#stT;ZCIb%*7~^GthCOM1L><k_=^_2$KVb1aGw4i6=fQp*V~W<-}p7KHa1{!/pYFG$cMK*Z9@J=F_H6TQl;fV-~Gi8{{w=S#3CYB/G$y^Clql|GcvE1XMQ%f(HS$hpr8B8qip8zQ`c1903uqb{^;mN$q;s$2XXT&2k0%YFLUrN>1=5q#q*W5hLqGU^}u(y8%Q$W1pi3P_/Pz^cLS!+=4#X026hL%|-H+T/1SGqGPy*}e4NJzD+P^hqAzp9msx!/^@tc*RWnaJ3M&=+NZ`qqQanjHi=4v3+>Z`%}_r%jPS}I{&/R)xBU2#o-fdv~*oi3gt)FAhGe3u_kCR5%;gDIPJ%SWty|qz~D|Z*S+l5Fv}&0KZuiPT}pBUmr;/GBJfFG_H)L{dSy@%S`{y@0bO>n9GQd`{bTX8l0miIHD3p>Kd<;<=7wJv%k2cM<_}-{zZBC6IG8)6KSaa`h^4Odv>ciGE{/gFW_`XZ#T7nSVgcIz1%nK7Au&{%e7&}nB=W8SW@Kefiu/ATfjbRU4A>B$l/S$G(U)0P)J&_}F)_$2hr%Z%gpcPTX*IVZ-zG}Tmjpm&)xrbu>-pf^8W~{-_v;r*bLmTe=9C5q#rH/RY2rB)-w1yRl0z^K<Tx7%7&uaRo@ve5m#@yEEHkCyptL8GMwLR6B~0/UTM%+3t{;P#yKFBl|;gcdMR+&VGP9wc9e9%yV820jLH5~fi5pF2&LNZ<@5r#S&I43PCbvOwKj!t_TFPndA&#CclCRR^MoNl}mIyP*!54+XyOK;&r`iXuoikd{5Sd&WYsTrlgY-ik2AenIDysXIXOjO5Bs<k(;L0c$MgM*3X_I|);V^2lBAJn=Ql~c`%cGB%BRaXOOVxVU3}-tIaL+I2qlkg%y3y3LGF/3svZz}74--B!`^kL0ZcM)`#6Wg|Rz&EOW|c%fzlv@FccMzRPIq<17T*+p%I`8yD{!k=U(uMiZ56>ueqR)O02dPVX2j@DxA>h<L328Q<S@Rvg^B5v9ezgI(V4*J1+5U(a>jydYDxI`r0taFPChLq-M9~l%K8hJD+TX/mwb#9aAqa(FFky@o8ibgB)%mYGT`)ubC`ht3/wBKfV`<n`2!F*Di;~gT*qdQER|!ll^>*`;kJ`;ie>th;AH$QUcRx%Y0}-&ayB+r&>f<K&bbPo|<a{KPdufbHC^5*aL@G2w96ms)xrCz|Y4QLgNFQ{iBkZh7N4=X7h*~ZMMoC9J/Mw%4!pcbdy!(l9BZ+HQI^4SmyqE+>P(<Yf6_rAage7st}EEd{U6XY5)VH$F#>b&B#e`%%>Uvp!{VvuKFQ/%JpW-=jI%_0X$(y;MN/sm2FET`$s61_0B!Hi$Ezo8-d}60y-<2(dXfBPY$03L`Bs{z2>E~w5/3>EF-m/>P5YQHhXi=@gN@$j;NGJ4QCmu(v&i-%^rMrz=p#c4MoP)_8t{/MTLM-Opx<*hlZr8-%eXn)@vWi|Uvh{F+tZaAt#}G>TXMg*(+eHIcTNSoz4P83o*yDqV9S{rR!cyb+Ny|qt/*W09dcJJy(#JQ%7GrN^VJ~B(3;7pXhA7b59%b*D-xVT8$_-eVOY79dV|;>Qx(a2EPSiec>{hOFbf18r+hmE+nJR^k<V6s75y1P|(>ynNoz4cVvYd@3USlE!Vu7qJP9z{-FbZDmeyT7@ZrjIYpk`m8|z7eUHwRmnUb`o(w$ve8Z|T>j-cNthO&GxheUw9VyNu9>lxG8#dM|#jj_uDcpyf#OB;UNV~>hC-OYiEv~s8VR+OTnnd<as*+Ck6AM@)$Z51Z^%O_4Vi+6O*1zk</WxIvCWmuLJ0Ytn-cjofQzl#cq&^wFE9e~&l=^sgE>u=`U8F85I9WlHM;5Qyh$^E^6!Dfiv%^L&hAMxWUuWwZ;)(0d+`;^g6MTgct^|Yja1xy#v2LSSPfXLQb&tyVm@_m=@da<SSuri5)^<&u_cPb}`R}Ka4+KObUA7i<x0p>~E&vEI2qr&$)lH8(af;!JOVq+t33@^Zf7wGVYKlnXD-%6rarM{K@Axr3MXeNj4z6^P4ofG)Kp1K0HPS@MVqIdwyT$;^k{8{4gZ99CRrlWHfdo/0viYhHYoe|}F!0H@VHP3f=tu^<VxUr&AjV_Us!;66=5zOWrAhZ+abj5-QYTB{!gDM6G_s1*T@jjv&N0>R&PWrUjr/pe%OPF02k+/uqc}Y}2O^k=0N&-ec-dvIO(=hSXpAE8vM-73d7CI7#TIg9zFVl}Ee*q-Gm/QvKPXwq2|wM!0!l(s>WYVmujMQy2a+P(v^GQdyUFj0Blhf#teaQk1nD45MM&NS!2Nc!kb4W2q^1Pcj#G3)zEa{)-S153H8|$S1%Cb#$Lju>2ayIEst*/33A<W&a<4|bt@KWd(0s+O#=ObvUE__!z*I`dVFJyt(rItDqtOIH*A29X9F)<!>mTZHJSU7W6my1/~Q7eZ)a%L)oXqEtDcQ&-j5d^8(C^Gae$9kpV9mDZx%&w;ktzzbS#3uPM;m)krLmb7)D+)<1@4nN^|lqg{q|{45BC%frG<hJ6lGHm09pu-`;IL8gFVTN$f5xeW<`)U*rARj<r0TuKd{}+R(L<|$VoPB&GQ4p7f/Mtt%TE(qzvJ8($F59_|f6gQs7k%<;Wv3Jk/!EDR-7>F2+rKp$s5CMzp~g~1ds9rDOC=Z<T4e#SpJq{6dIAr;P-dU&;!07cXP*<ch;NI}A~;}^`I`}EKFpF`&<Gfqzx77|Si%krq=X3s=T<YmU*{;eE$@GQA;*#a*)4cq2kR<ieb4tc&+S5C)K0Xw(e)h@pY<e`Ca/rOoOWw&/qM9y}^ksm~v*DPR$c3-Vm;|>Z$e-*F3R249-w!VPPxwiy9rrO2EdoCzHo%CpECtyRQYV6K}ri|+4uT|Gus<ad~I<6K;jcWZ(Ebm-/`;8jWol0I(Fi%-=`-nHr*eYTjGQLu*vf3JKU>=CV*-a{mCGPAeUs4b_aL6bG7c6^pl@7%wdKSakpq_f~K9p$vS8EtFPPh!*X#{!-uCfO=c51EwEC1lw2<<VT5ZC#O-y6uGjv*dsM;b9fVo^)3lb&(#<G9vKjD-5ei@OzwEG@7h(0;O/!`2KacHG>r%b<rBI{q%wQROQb&FYk4HFX>26(%ma4jBGbh9zufkD7!^W)0&>cPkK1(bPe3vh)w8P1Np_8J2|_P#<3<MwySaQ9L<>q^n%-^ZxTo!6v#cP-8/HeL60WB{>mXn!Bt0ahO>hvYx;OVonCN~n8N6OVzKcf#w%BYI6eog~z1=x-9aIy&R&kW^Y4ll0;EdjY;oe{_bO4zIIwY0~<T9TMz*$gUPJCSt_B)G3k+9(;SUr<ESPZ09QAU#0C/`)_PyWtjKq=-V`=YT"
"YK6*-6zLKN3hrvvuBf`#_2C2tF2J%d4SOz&I#T6cH0%)Df`LOFpp@s9eN6-Q%xHztCsqH9BOVxr|=6E7#T~2}LuH~0GU>3=^8B*S2H|WugC2**)9)~deR}GJq`ZcUEZD@bU#8RWdfUhn>Qcv(M(diuRj_)UM1Q`8-wDN_TnLiQwoVfzScZ8s_<x{{ESY0>r}2X|WsUO{9ELR`V%j*Fal/U$/o}qL@e*y9&h@h@B7sfLz3!6&fNEwaJ5hGc~46!6(Y{!cHLMTHivX/Q^OHh9Pm1QETj!2}<O*blFahCns7@YQA4bBNQrN*~LKx*%{Q-VpX9D}s<wADE5Y/kAnZZ5U6VViK`i}9VnR1-0*mG/)n36D2tV$>OGSp<NL-8&3Hn$7hyc_Bd~@0exqLoh/f<HmHVLRr=D`erQo*-s%IsRuqNNVZ1a%O4<)q4`c@GH9|EiW6K5dJ_~6S=RX/s$76#DT}buKEF;fBGs7IVY!L5UR&uwwt2jya@(=O!IC%PT=Zrs3&%B;rijYlpY^iWak$+h)_^X@N9;2VYfwk-WrgN9NR!@smM3#9VmTKaW!UI|4ek*6j^YFMR}lO8I3xF&C`w<C<eV8Atfixqj!5rSNlb4z6y8m`4#onKanG!O_zWnSbO`!91BS(GJ<x3EhFr4&>)cpL1vWbwi#HlBC%%f72uD9%0TK>wM>@%pzaxGjY);VTO<x|!AEC~+6h|%}bnczF4JNyMTZmu+S*xiaf(FPf;giDak;6d|HcZMO<Q|F9lbq5BV2fTbyv;I>zA{9w4Qs|1MNtb36tady7fj`)+k4;8#LWY_mC;vOK9lMt66DCDwl6!{-NVJ>)NV*q10$CwPPBmHpQ+UtEVLc(y2=UdByM}nv$tkCut5b6O7aHdDU5hZ|2)5Kj;XU>ne!{LMgb-z1r$7~IP-DA*-e$~chp1nbW!O5)f@d0)VSKWi!`1{ozz}6u_Zwbd`EghI8h7cyi40CQjgpRC!Kj<o2SYbUxeu<$q6@8&wod|G|v8!dkIK)jKS3T)HiC!D&}voSOLR^%MXP;|!/(NJsQo9eR@)3Ge}/)$8xGU-gTj$k1/eQ#NxNZ4gYQoa&wfxw%~FJ#sN*sjh0XavjfViS2+jT|&/@l>yCe8%w`N6EWyz72r`c5gKGl|Pe&RuK5M4@Ne8BSEjBMuUqHSQn2o7lc2GTMH7{9Z(lCaUSZhxh0KZRvT&5t(&CgEHihzqg9Ltm+Z(f+t$_kOUbaFhx697eLVgj6r38F{>RIJ>Ky*lci*Idm=!sHL_aK-*9UQb;eV91hQcVZY`QouJ8(JWQ9Y=J_7U}JhCc0Wd5BHh/dQt+fz0591=NK0wXh3`EfbMyWJGh@TJ$tii34&BmE$q2K}{#6dd%}Th0E)gL!o`g<-&4S&MQj/DNbTj5at_9T(*7/F/%52T^hV!/mRI&L*qQ2nFvM*tN-mir(7G)p4VJz!DOhd@XQ1W5_T/4eijAm/DLVEdHox`Q%3sjYiw/23%st_y2K*b+u%o**4@8L7mu=F@c0ClGH;Gf3iHY4|-_#-u7)@Po~Da<p`EoiaHvnHM/<-LCqkK{xyCDp6R(ico&yzwK{{4=@-ksA8nvsi+&RC4jB7l6AgI9@#9Dx_Ghu@&wC5!kJ9|UCPKB3@zk%$#zk;=W^j(JpZh+}k3XFK#J*vhi(-Lu_#Sz_s#_JZmp!=B`8P@FI=>>IJ$3mClfy(kh-+|xEOy5FSc@$z)s4I`9iT_}r}f&(qcL)j@1Dn`z=jhlztLei|}#Lfc9d`P>t<eZqiLyUd-ueE_(jzYQKlYpR`mVh4k`^g{<w>ZL$dHGQuC!5%r*ca5v&;FBK9LDJ`$;71{fR{is_x(n!UeHp()50>}BS<O)K_Y/A{$XPnAJ#gQzu=l=eC<e{6PIp&X%Kmq@=g(0LFIXmQxD9Ze+MdSxzw@j>fTWyFCNc&m}3lxBs~)4F6|tycylWM++KlRKL(%^m9#6!)@vsJ@$@Y!oITE)R`d+!8P!nq}5cw9TS/^iOLfSA8`@k%zc^fKAYYNW%o^>3%BI_6896cUMzVaX9C6zqDNg6zMGCO6<!)#mHxSb{k{AhE9@=}$<1zW`$6kQdODou0>+CsMh$CdZ!uR}qvUB2g@1-;AF#s-%NO;U4KOTt=A_QK%J|DPUaZT=tp0ZbNm%aAx;x8#=3562i!d~ie^PCjq&i(p|_*j!t-irbMd-7`90tndZ5^jm&UEC)kABuhZHSMbn4Qj~S!p+ECKQY8>r*vy`C4j`@V*pBT;0se+~N>CSz+jxa@Ud~zznjoOD%if-iVqB2_<0/kY(!k=wiPC!ACeZCwHIb9K2qf_m!dw8_y;`ISGm-0n;w^Vc+kkSA5nz-i#V!rsajwm1b38HtV9lA@*{+rT8o!H22IU^xA%gVpSB/LU26E;0SkT=n|&QFT*ysy<sj&m&bj/83R2eAGx^_%Qw$rc<`=JZ=SP)=sVVt*)YPzYTP-^MB$3n1n7dLH=7(BptH;>-cm*YCu((fY%mVYUt0qvX}9;Pk{G{w<c2!5oa{P/>rYlZI0tHYJToXqK^EK*+$)V6OYB+~C+-=>P&*(hM>+AFUrt=yWw^p1gKole3p1WC%08DYN(e;F{OutI;!i=I&g7/*&`DU$q;YDN{j%Ir3oR+}7D*pp+&o-/;LmfB&)KbkWW`&I*&trU^A!l_24J>USrHjRofEWF|};v(R3HJ;x7T;EY6O!S2O79K2K5x*jT=)sL6-829I",selectorW0,12,0x1p-14f);
alignas(32) float selectorB0[36];
const int fixed_selectorB0=expandRice(
"B(}EUF_@=%B8Jxyg`WF@RWv;>AB&!&l6R&ium8`c!m_~i*5(Px52ctx6}-X-R2d+fmx/fK!Hq6wKAXNuqAcT7I1w~!U;qFB",selectorB0,14,0x1p-17f);
alignas(32) float selectorW1[720];
const int fixed_selectorW1=expandRice(
"ScNiv6KE_1wW~_&3@tBXP$={LR9&Wy$f;dvEvo9>{TcX(3G2HSI;BzJm9R&ql(oQs8$!^dorYyF%Q(6{OQ-xBK#WAT24lbk4+5k<4JJ9f84/$pp41n(ElPZztxGZ}%q0N$vimcu_x$Zgy$ZoHy;v!H#lnXhVNjRWj9eZ=u^&k4N3*$XGHKxG*Smg_t{6=`L4BB2B/-eT6-dI(j4/%)>oe4Z{^V8b%f<s{ySn3n|fuGPCB|~J$W(*&Y~zksti>ml4WEa>;gjI{KsUz7pbn)`>E>W`z|)o~B`so3^y0^mRv2Lk&f^t2l9+}CWXK0tFk=iQc*46B$EG}5<031c8*NK+o)J(i{eo9o>lqMP7||`(CJlpe7^z{o<lEysS0j+Ub*Y6eiYi*6ExsJd@fMrSxjW}bT%E/YdwZ{2HwLM)&=<y7nZIYdbGLhi=Nq@aq;5sKBr9aHoQ>Q*d<~4kWYpk#FhboqOWR&1z0xlM)xnHG6oI*c)f(}S*)}91HuNuaJ6S$/AR3=N`j>YL#b&VBBePd(V3O+M#lgi@wdVo1|m5W9V~<@^^aap7Vp4}4Uo+npoHSM+m4k@a&8e~(Orfs4#/gjTvv{$&ywT++b&#_Gun|5Ufi5~H+xVZ67OUt5vb815suVQ<&<vCIlquL<MKdgH@AeZt(u1qpW/B;7&FWJ)^/q4;L5WF#tWhr}4tC_9mP&wbt1Wf7)l>@X7GXs1LHxrYRx!-Xd{/VN>w_yBu|S{MF%LEqfPilZW$ZLD-4+wRMi>&!LiDU$pK{+{rW3JYA+o8ScY4LmmpDj&6=iXREW|oTD(KR6F/pCO4UPy<LqirOttClF*-zIa5amGr4Q*-ACD}/5mNj/HM4VAi8#oxX*`drI5qg12!XO)8Ae1cJ>X5{yT6laZj54$TkRg6Rf(jcuH_WJW061nqgbW)&blDa0TnG|LHpALOKJS<;vEd@7EA%Zz5w|sd18;*u>#|pBGYh-C=TGzTRp@mpJw@bTAyvZwa^HX(&-(|zs4BkmU7AO8|;%*>0Bpw_C@Gk=SJ)u)gA)=ojb~i4>T`2Lo9+hf1K~(jR}#YfrOFy90)Djy=3GPT7;st|DMi+$hAx(oD9!PpSJeV$J/WonPRZVjmP&JH5DrPDpn~0If7p9xu9Z9*^>Gs_mTNH$p0iEbs0+K0+F3aT6)cLntX*((dnN/9M)n3006MQI6{31lH5X^7hLMbNpD|m0@@irL`E2011@W<)f0o(vr-e/S;-G4bgMiSsPHZF0$@`<Lv&tQrl_@W>{UywGg0/Wb9wyO/62;|#_+S5wNjpfYSs%A9O4(S;93vPI2-Bu%C`rjcC5(%MlxL$ZmoRP0m/aD9(R+3+FPnfjLdYmO(ZH98BAH9U+Erhpq9=jNRS1)%cxyK^fIT&UI&>>hHE7|HfYH}F;YwGPN_CHThU_h6M<jw*LSg9;58HDRn{|DtUR};T#H!3ebi88at0|vNj6=C3`D*I%anexr7o&9GsvV3vtK2y`BgPfYq=KzT1-nsr!=xEVp-ZS!wrAREq6!{s;XzV=pdd~m4~`LiVHX-EqBfD$q5V^qXzb)zuQPt89ickkPHy&`%Ca3@b)}4Rl%&o_1sMKLH>j+uCZULb2$Hf;WCf`$#O)PhI%)h2DOfP#MYs{jnM7z9",selectorW1,13,0x1p-14f);
alignas(32) float selectorB1[20];
const int fixed_selectorB1=expandRice(
"Lbqwfj9!7{>W&D{;-GYC7%pv2wN+7(;iIn-a`>``od<ew3xXG{fB*mh",selectorB1,14,0x1p-17f);
alignas(32) float selectorW2[20];
const int fixed_selectorW2=expandRice(
"_K;ONmm57!*+pk%Fd6vq5%O3ck+07TbHe3@BR~N5$XwCrGk3rM",selectorW2,13,0x1p-14f);
alignas(32) float selectorB2[1]={-0x1.e3ca9p-4f};
inline double policyValue(const std::array<float,NPolicy>& f) {
	alignas(32) float a[36],b[20];
	std::copy_n(selectorB0,36,a);
	for(int j=0;j<80;++j)for(int i=0;i<36;++i)a[i]+=f[j]*selectorW0[j*36+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(selectorB1,20,b);
	for(int j=0;j<36;++j)for(int i=0;i<20;++i)b[i]+=a[j]*selectorW1[j*20+i];
	float z=selectorB2[0];for(int i=0;i<20;++i)z+=selectorW2[i]*std::max(0.f,b[i]);
	return 1.660000*z;
}
constexpr int NCValue=80;using ContinuationRow=std::array<float,NCValue>;
alignas(32) float continuationW0[2720];
const int fixed_continuationW0=expandRice(
"|@#Rm$I)x#(^5WlFdKZ0_BVT`z`GrX_Ue~WfB*dzdeU~#*i+CJDRBGTIu/BX*U$Gtb-&if2{/HQdVx)=xu%Z2T9N/`4sdr4aBWln78OJPU%!T*zpSt^H4Trb9^U<&|Q>`U|xbzwsD6NSsLwaXheB)pO-/<)1Vqa/45u_OHyEx4#e|GL3E`b{llN4<ExsM3Ig(=;t#<`2$@|JG3@N/1iSSaE%v;IDR&l<fPF3{6(B9><G#l=$uK}G<QtBPES3F!Bbwqs-a{XoSTtkACp8wKF>U@}`e@U;Z#iGVOcBA2_T)oM=P3O<~T=5r;rB|3h4GsZ2MZ/%=c{}<}B%1liSVdztv`Pely0-|q25UL=@Vsg8p(0KBH+>MndwpC9jf00AW6gSZDGA0fSGAt<#{>zGYv%T8`8>0PL1$gG3iIQI%+DKZ0rP89(_8NMB#r$AT{@gix|^5(v#z^TM~8mi<wyX4j&~W%MJBIyz~sem4vKv^CYN#BfAVGi5t_Q0$4nAa_2=SGiLjqqVH_4+gIFK_OtrnoGMOD*`5ICgoqMQ)%pxIED5kE^e(jkb`@&qmmBx-7YLRmDm{t6g%g&YGi#DEGE>F@)VuKU!tS(eC@3IVD<vo6$v0eAo>*w&{{vZ~k}2y<pPvub#ybid6}I;^&8hOCstNvXYF!%{V@ansi`EY|/JghJrk7iiGsYH|rSmIT;mgn4AqG1*-g5X#sw7A=m37}hi3{3`0v4t(_Bx<cU(x>5#{rn`I5bXd0wgm}H-avP8LW0k|qVlI-02zf7WC/5(I5{qKGy@49eAe_{5JiZY_Q-i8WDDf$7jI@KZ@qXrKsNDN+Y}2z*{ww01coRTeMsW%3Z(vX52Y)JNL2;t=YwZcYqs=#m-O2<X!yb(S2utENq+R=;yupo0D@UDxy&C7oN6<OEriOv<x#E3^9^HqZyci>X&sm)_DCXUw1nfGWvK}^zy7|v78!uSzTcXSI/YBfvA>|!GDcvdoF/rj|k{#FO9R{a(&ZPE^4^(HNJ7#po_it+EwLJ(Yz*1NfbA/l^o!*ct3YG%yXbN(xR99b5XG1<1WLZ|+Tv^16e8*oR-=h0Iu%AJY}5iNML^G0cs$C^8oMUM3}LD(eX$pK`4Fz9i9v+<3ALx=n&Sg^Qt`A&ETXM62~pwU%YY_j5Ee#56Wnu9P>QG**7GOWbxPYDu-~K*<`TG|$3iANqvwT3!rlK%lRAQcUT#eA3d&ZgpU&+MSYn#D280D|Qy8}+WP&5>8<7@_V>2osXDTw=&H9zhIUz51Cia=Oq!s`1mT7Y(UK5Xvu_pf;jXt7^l`{18gK**d>I@VXQ@AZQU2*sbXQf_2d@M|m$&Q$pF/Hva}NKVleexY/@M#d-F7Zgm#;hD_^rSWRGX*eI}Gw}iS23v7d!sWKwEivKnd*c4+wmX4FC>r0A3Ca~y|^dDDf(_y1TaZ/*OPZN-mcmhcz^D6Gd_h(%lvq0l=)qf@osuU_1oxV1{!YKZ;NFLJ<NHFaT+2XIm<VLhxm~}CI4S<ls~-p&bHF{`vw285#;I8w8+h6v#(*Fg9x3{jwwN7k7Y#=5<{;_EL{1=Oz!_R)x1oasV^0YMf4!/^2wph`-7P#4Z@&g&PKa!B#@&Yh/*_^c10(tFPqtsI#KosF*65noJM`{kvMfDu1|fb+p!yt30k9#wBwN)5<V3Dyeo=Eujsz)jm<;Pw`D9xCd~Iam&7`C6Dyz^>^uYAW}ewLD{xOdtJ5}L-I%pCYpIDd07yU<`{_eJtL6KaS>fwlISkKC-O211H0X=yby%oVSZFn6ie^k=iBM5h*T~kyp|aZ>=)8(NUNX3%H!g30y^e0Eny4=5Z)>!>n@`;mzo$j+c}w<A3T%ky9%*U8dgMj_4D#;2eTbUU4})mF6J-(2hf$B>EAr;Vn26#-H/vervcc!zod8U`1qz58GO6{}-S*Ra4EkNM+/Sh<P=b#PSNeh;G=T3oCN>d/msk0tkk+Pf0f~EUAzIGEcEe^GLy9c*s*4BKFRFB<_SOA`BCDk2kaLUu@#=91}Dm6d9GL&~2`$XaIbVX}-Y(Mj!cVYX|OCCrD%L`D|f2ig{p|v}{<eP~}N6K78e!Sx3l^rIz+(s+JQ(/l<$8<6=U@=Hfg~s;5>AkkT>|CvFqOda8b;+x+15#fE<n*Yn5&1^78nMxJz>$8RG(Y5p3Hh`2xNF09npFu+PpL-6TA_$z%;a-*#~t~o5XKMOe%qhVb90RpOidtU>e#yZiti<Vhf#XkBYfrrs;IZq/>AtUBFgxX/HTXuu*Yw%80RrzIZgZMHXi=`rzW*1H`3Pi_k<%o|)Lb|OZ=9tOpH}CBV~H@sW1%}5Oh8zc+cKs!!u>;<1|~7P!Z;M%Z3E-jkS>`e(Z1kcm@P-Ax!Zu*$O@SRiG!^/@UcaA~p7OjD7uF=PuJ!tK=k+VFP577<e5{dN5^*z9n#5^ljNQ&QB54s`Aix;zY0Ph9edl5%0mcIwWEKivSW-XD6%V0~WcdTM+Ih<Q~ZxGuyISK/`ivS!FPv_3gRJ>WXTVizz+iGfse6=bMKnc@)aSrS4SLS+vYFj$FmJWWr#ERS@-2)diqeaf1l_>(`/4~/*^4H2JNXv6UcPOSJ2`ioi/ir3qdd{!Q2_1gJm!7m<1bL;J@K4^EAcxNnyH+6MUo*5)s7n*f@61~cJpj*4M)Wk_|eF=Qo(0j7S@TNob5ogP=7m@={f8DF^562R5sz6AP>`4uUkqngY<}p0F5EcKCn8Uzj7F5UhnEq<(}3ge(dfIn(5<a5;lGHU8WgPIy;^7^zy`&dc8p!zJi|Jb=U=RC/7x3JC<Mn54RvJyS##CAZEG2/Jb-Wd)gz`s#A/^TbTf#y&b-(`fHS)Dj4sS7x2qAzz0|yt@4)Y48+;/D`t(4Ku*$NE}pc_db3wWfX3q$>-S2qD7m8>;HS+;agi;/o0kix0ccs5jFlO7q0-m)O2ahp{n%T~K>PeClgw3e2/$P/M=jQ0N*l!cI/7p$hMD|aA0iSJ{s0nh8@tlj2g7J3iY}7W-(-=2}>Z_qMA-5Moky)=Ta-IDrbMhi!gERg<=AzLWl(m-PJP=N9TYsW9`r`e_SH^(UQ=jaf=C/n-sKB$NrazWWaXt6PoxiIag*r&fNW8<ma2|kE=&p}D&@ZvFn1}SZ13o<92f0upFLWqRA;C@gl>Cdc(f8cLIT{WJ9X`jbNoSZJK|{xb>KlztfY;5Nm%J0wMr^BUEkyiZF|}0|nKiG8jJ~$9d`^*f7z(*8z(iPT8Eo7lwiH4+iD5`X*x=ZCZxL`j/fM5oau#U)aB!FvLisU+dQjju9g-KPeTWH{EPLy3}}6^E4&rN7RIr)Z82g1ZTM3|u7fTm4!5c5{J^-R^A_}&(m{)J`pBqtglmF+h;e6mbW&dB_&yvR*bwP~FIv#t;l@ScUo3M)$x;s3$ts1dBU^m/SEC&}^Nh=Fdn^J2(34BXE$TwSza*|zfOb1iv/M(+B*dHru_Y3B%jzJ`X7AKBgPW#wU}=G%TyrUx/;%w(R>j!c<T;0O*O6ME@ed08f/kiF`;w+ktk8of`zn%RAKge*tiApB)8*O@2}AcQRlHh+@FMXk~Cz0_;n|n&Jwh$4M)sd/i!elH4xJE<>ugoD7I!HBr"
"$fb9>aU1F%dW>-M=92=Y=^HeuUtd6!D3sHI|XAqgyR4lmzRdVRkJSE`m0T_(v;U55PM0c9U>@Ux)JboxkBOA`|FH|nWQ4cZ_nSm#6iYdsV2u&qk_MsdKpkdd%X3PADK<_z$xVAY>G)Ju)MeUjSg%+=kxKs5>*^kg/X*A5dm9C94e5muEA&{GlmUs1^^mi9`A~LSKKNO2gey)0uc<S!e+g8+=4K3P/+!Lc@4~55N#t1$ge-r%DL;y+P^Ag6MT1P#LB1fWO$2_}SKJHvPOXDN0!2Xjo$J7%5El>J)r@RzhH46xw)7KO4(G^3H$@eeCv!cBd!nc6xkrBkLh6f&KAW>O>5Sq)X_^^&`c{yltQFVwJGI4G(2o@3Z@O4*W4#Pewc(WDoABQ0OnVTU%2qy!g1C!BUaBGUXSPMzvvNK#cbK8nSd5ro3rP4^^2m`5O9m>BhUEx;40fu;!{aZ^NFT4OLtPsb*O!Yqmoeyxa4!yw>5zO=^E|$i*=|%F{H+dwN4P9U#uF170Xv@FJhUZ`NGF-5XRaOoBn9XU<g(C$JCGb%N)wZ/i)kaPM^n~fep1Ux9W36i*M#Q*jY~pBAF}8QP3KV%F`O@2oW1%P;CtyNtxMc`zg~6^Uo#{2VoX_{!CjA6*YUJN0%>8Q(VSp)&8LF|mQi!H_o_LLVWm83%5E)GoIg!B&3|J/K%RkQn&MMQTnma(dtyZxnn*BOp;z!uW%JvHP1}MlRiAk*k4D%Ae{(v<r%<xas21roZeZ$9/F=op(EzPC0(tNybovC7+=E~#F2^8cycfw#P!YC`<d7<HWf+1oiqXUFkP_!7ZgJ47vvI-}lIg|yuqDnTF0HT@Ag$QcDiMbN&54Rj$**0TqI`9R|zr*%(g1}Rr3$)!jcn+_1u*(KoiFkrQU|wq-K;z_<DPm~6KF;6(00000000000000000000000000000000000000000000000000000000000000jW@A$lnR`+a3mGa&pU$7BKO;)x4<z|BoBr-EdHHgCWt9l/~828u~{#8d%7ID(28z{(ST|FniAD+w{I>6/*iH2YL&A4pQ*PAjuVanVIeP|5QE)K>>-p5#}LokYs/rm=Yj4LrvXsYo5HO-K+AjKmShe!!dv&EW0i%u);<>#Nq=BJYplj5osGtzkN=3OLzFGRDA}=qL@whMU$d=}ibqFfh(NdTuk=31CD*p9VFppJ}-^LCefp|J}a=*EVy1Emhwr^bk+>J%jPA4$QvVTOQ2r$;#Pe;fWnfVuUq7UGpXccvEfgaM-(44xx$IHci=Xh@QbMWl-ion=Az)d&0DW-/cZ~B8K$XCInIdgA*o$mkE$@LS++3^VTRGjmu!K@qI>{$27Qb!I<C|<iy@*Rba%|#$+I8oC#-G69$qP<tR^<E(`==Ctz4jprjih-kN0imnJ0fV741aCLpT9T0u4lfV5AFodeKL6199-P|$r(%ub~c7jRoOF-_DbXm`0>1CkX6Bq*RmGC)cS;oBMEsV/CV2YAqc0000000000000000000000000000000000000000000000000000000000000010a^{27%f{scem^D>%9V*8h`jNOh3WQvnbYOrT^K^lXtfW/CuLuesiB=*qaD|yqOza&+5EasFKo=-DjEsN)aNI!VYUtF3D`a1=WE_uEhT&Gb$r*;yMxym>2(3bh#n;M)0VFo6Vn!gb*MgC}4)C4VZ9Ei~{mK*x7^{m%v<R$mL6AYJ8)%U@l}D%;Gf05dI(an<R3V}O67^PI5;%;==0&G0hj;|a@=8uvqiOD<N-Whjy<%@%HRo6pib^1xWi%^j^U2pVbq9p18FE%EVJQiLato7=2Z6KzlU*NBsyy)U1ED7^uux+VLz4Q27s0X;Aqxo+UaDYbg9&*dp(Pe7uF4iZOL!Fsq>e3+qz2sXM_spcu>rv^ST+g_q6&;rk{v4V(g<tdxQXD-!/ik@",continuationW0,11,0x1p-12f);
alignas(32) float continuationB0[34];
const int fixed_continuationB0=expandRice(
"*F>H*)/yKS%!QV6@181!&mEh&NPc~oAX4y+_9Ot*(dMaErnK^<Z|93g2Iv74ujGvPhj3oQhlezzd>Hzp-/a#s",continuationB0,13,0x1p-15f);
alignas(32) float continuationW1[680];
const int fixed_continuationW1=expandRice(
"QD#1wP4e($1+z!;S;*5<_PXzz@jc{{fuYZsal7+Htg8i=<G1k;F0HkFU>~ALSx-HzF~`9^L<zNb#hY!xxO}*bqcMoZ_ky^9eoy!feiD3V_tuP{E+pGyB7)QYYX6*_E*M`-E{Rcc-Z{fV@}wCZO(|OBF*;#l^q)oS=uEoiE~iELFU|NK&NmUOIXif4KUn`IRsAn1;23v4T)zUFqw7TJj{0IfY-7B$_(=KVfKP827Rt3`&}2^i{-~JiJx;|5kFjqMLi4fkiI8r8t1JY+$ft9~1-;YDHJG/wP*j&L;Dl;Wgrv4yB-5V;7O(#>=w4gD#_YX*g&5#L|W=(Pp~/ImUe0NcR+4K3KmBa4M2KI5a;<7LOW7l-f|BQ>iwwS&zyAk6LC8=%fw`sUC$7OanaX|{FqU1x)V=*Rxl*F#h7sfXt;x)|vd)bo*7M@9i+}NphQN8mCuXVygrYOw>^$vX5)3XNF}P~ME*@ZHbU1>8)il/j%puN&|diCpUJe)va&8NvGZTJ)`iTUv3mb_RLCKv%HJQAp{QRmMKrcbA|y9=-!Zc1^S@NoC#<}MB{w(NISj^7r$zHntV@JO;GNk;LA%Xt|*P;r;iH&07)B3T5mIUAxJi!0oLgnln($kcy}N9VkSFnl`K;(YBT&>uiLR!pqx_!>)_^I*F9YQi6Qc){IM=mQr=Me&aX4KK)E9l6=$d^VlNAi#8NA2`~jWjua9Ax58l#h-X8Oe>2->pI~IUy6x>XPPe^w&pW4Ll!i-T+9}mvNEk$k*^c+|o9$^q+sK&G6^G&-Dw0v<&*kX9jojH/>hPU)+Diy!}27}D<1>wTECT<C5*QOt%sK|d#Ln5YxxR4ex}W9!@^*E87XSwAJtm07Pi`bpxYjyPVeMi19>TDBk@^d2e|J--|1p;Ig^LYk<2D0UT3&p~^m(Fd_ixNBmKSx`*P$sb9pOr_IN#^VU2Y2brA3X/n2RCG`6Qy{{^LE<5x>vSXfypE&(siHb9Wrw7)L%nO3C<N;>okJcD`0Wx(nkMnlQLEQ4qnp8Hge1EDsRpmEdrq|uh`}+4jT44`TXMO}sSPj%aVrSg<#yaY$kKC%#r6q`Jz7Ro/N9u{cK%eU|lcpJ>rX7h(vL${~xb(Hj&l6Ap#m9}ck~L!R@aO`o@R`y>UNA$oK`+#+Bi$lwz2~V$UPYVp`kisU#eL4pI5tx}H/bkFtac*6}49%0gtsgh-_ZIMB5iI^^i_0Gf4{Sgq7KH$yZn*f99iH#9ACgH;BVSjvuHFy_UWYX4<dEYe0F`D|B$ow1CFUR4i9`Dg&Wqg$*MD7x/8RCuwEIm=NGN9XO-;b63_2PVI3{P}GZ0>GM/IUSJgCl9P{Y9nmXbi9QxP|!3(#m8+BZK5VU|XC)NOjmRNA1asS/dGdyv`j7lfs*+2drsRn*Bky@Buok_1!!E|kj8q87u|g%5DKNa2+2)_6@al&!4bm#%Zha&=+Z)Cyd0u^x*15k&aszQiCN*F60-WU7Ga&y*`R;`roIngv;;8W;Hxz9fRy%RY4WoK~1b|1p3-+8!iWN|$VT6Kkr=O!R<Y0x47",continuationW1,12,0x1p-13f);
alignas(32) float continuationB1[20];
const int fixed_continuationB1=expandRice(
"N`GX}1ASO*if$H16+r{_2|XX@iUu>T>|oMwX%bO^Ef2i/J^DWF",continuationB1,13,0x1p-14f);
alignas(32) float continuationW2[20];
const int fixed_continuationW2=expandRice(
"MO28zvUI1ZTQN/{5r3-3G__Gqb`#0tdK-hA<T>3k2;_yALMCv6b_rhX",continuationW2,15,0x1p-15f);
alignas(32) float continuationB2[1]={0x1.3b9a3ap-5f};
inline double continuationValue(const ContinuationRow& f) {
	alignas(32) float a[34],b[20];
	std::copy_n(continuationB0,34,a);
	for(int j=0;j<80;++j)for(int i=0;i<34;++i)a[i]+=f[j]*continuationW0[j*34+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(continuationB1,20,b);
	for(int j=0;j<34;++j)for(int i=0;i<20;++i)b[i]+=a[j]*continuationW1[j*20+i];
	float z=continuationB2[0];for(int i=0;i<20;++i)z+=continuationW2[i]*std::max(0.f,b[i]);
	return 2.0000*z;
}
constexpr int NHazard=48;using HazardRow=std::array<float,NHazard>;
alignas(32) float hazW0[1248];
const int fixed_hazW0=expandRice(
"+*sQ9NG/ly1CZ&{(HIqtdotUjPe2+/Xl1!rv)Hwx8m@&T8JWGiYV#sRqR^zIc5uvyjPsMCY+tHoJ)FQGHgqp%OX^}{C7CsqaT#to!pd|auo+N<(&&ald)Uu&3Q/ZxBT/o/<F_7XJB;9eNask_O2k^zD0Pb@3bs*RP{a%{{KQ!WL*0~Mf/Ui9&YM;DVJ>t@xxrXNHCVJM(ftJu|0f<10TjY&^F!a|YvEG3!A=K2_IeQjJ9HJCu)ob~mXJd5%Ftxp4{|7f*m!hZk3G-lPb)a#Vo6N_Tuli^lS>Ffq/f2{=^QLpkTINvd7XM>e!+u)OeX$e-sLoH@_8mLyl9=X$GeAzR<Jv60yl!{z>G1RkrNSyvvj`_3`X|bp)F~}88fVnOqkb3zfLTT+n*Ph=^27+@|9|)LD~5@2N}9baU>z;fqI|`ax*Vva*L-<mfR;Xz8oVZ63H%54Yid/b2$)XlSlUi51C-@=Zjn+TfOfpNm~RA^h>S!q7|jB-~+}Jl`SVAErJnCDN!jLOq(SNAUfa<IzqU^H&ZK=y>>ML9ecsvwb|DmAW!7U=@V=Yc)U@X0X|m8VRuAco$D0i<T$H5eR!ptgC9)Nk39$NhW-;gs_;8-QPkQydR%fh6YGaItvobg^sYEyO_3w~u0f$7^bKw)+WdfO=L4!LG4#d^1xx!OYOF$UMn7>*xBzo=sapkFF46&1Y;s|J*)QIY>quiiYlB1;TxWt4XErn!*4~/&roLXTRGzr^i`WRo-OCH$L`9<^mU3e}nGMpT!R/`-pV5|<7NS$+j)a0m5sTU7p6LC1Fw-+(OZZS$mNc{sr70sTO$-}sGR~){SQW-^PtL>ad(BUsZAt3Iwk}8hr6Hbzt>~liVuu$=Bylg^56DAW6Qt;xsz=(sLc$J4C3`#(sRO+ZHDK`jed{0pRnsrG(j@v{hLxOY63Wqzt=98j3wRse3qm>Y!=cIN406d7`C3nXub/pvEi3%4F963Cgjq)ew}zY`t{jr+3(iAx9ceA|LbucwFRo36ZZ<*Vd6*BCr~V8ANowMRQ-(vLiG-lT|j)whZVb*&WfW90@92GJa-1L=K1/Z&HlhlwMgu>Ep(#^FcM84Dh+iGQs%RNbbVKXYR4DHn^K@an(GHs%Fet@z6FbHq#;M6(!`k+8W)zp(;XTytceyR`t{axSm<Hu1*qZiHvradair;rW4FTAGhx1DK|u(BXvdWcVFe1=2Z=-}(T9Ed9U(F|Lqw&BKVd^/S2-H^bkxa4-C~N2FoA1_D;6{PtJR6yFduy-z#L88ZH;bWS<*P+FE&jKfOBtF-L%=!J`&=9jF/P`J+Yp0zK<gwAmd#!c;z&thBXDrC=_$p(M&T9ZEQ-9mf=FSHVocG=;|lwDKci3bB-8MrB39n3kybCo3c}e{rco;-5/QJ-*YSx`bmW!!uxWmtx1>_$-a&{M6!Wj_tEvgC_#ZKL|Q8UA7gdxpstMPeI19$EXJUzmU-f0)lgpSmDg8a@u2/;-x>iESY@X*ky#1W91JTPG6M2z2r8v;1)$fdgDK2u94swDYTfDt~gx$H0Juui=KNWn}-jl;7N2E3G(E+O4+<fwcQuLmKpKC3y|a/arma2+1(R@28aq$xs22Li6M$0*HQ=i/HU#F5%Xr1T~P*~Ha2/AiWJ@@>Xvlttq^5<7YTyBM1L>GIB%4#fSD7*4GLCE>Kf%0-Dn<a_*ROcc9K>Ty2r/6`PCI&RC)VcmFoE8bQwT5uXU-)l&{bOu5AXFU4vrXBr3zO3G3tK*hM@`)u;j3-iE2T@Tm}F@69pyvs-Nb%En5Vp_KMD/Wcu$hdxVsF-dQ`BO5j4b1#PmkrESOw-Xx>Pq{;r63OEkBi-Q(cm>B3O3v>wAk(k@(U%xQQfYaQv8ByJ-M!zR0LcGHkauc|8gz<S*d;N*d=oN/~/S$j~mYDgc@yu2PCeHIOde6WOw;|lqnzuB-=&b6Vvw+xYJg3(n4fY0AqP_z7`^{P0iPhm<myr=MZkkWl&(%/NTejtTIT#f<o0+v95TQ3b=(vp5ZpJ61JL|_rBfK|6<4I~5<2n5EbUir^Tym%MF1fZ1C{B^/OPy^ww=q;c7xJzB`B-(2AkU<(;8xs>oLM53Ddf*rUQ+0!zwCZ&*_NlvSXi+Hsw}2Qs)fZrT9/_wlx%Lx-BdSZ{FdoT_{>k(ZKX;dhZ5T`583Fr&k4SWuCT47H`$oVm)V43u>&Hij$24KKY~q*DP-(07tP;VCFjW<%GA@u/*IDL{S5v8~g2N8BSrg|ChbljUrk#Zxn%Iwy@w^;Wk8}Rn5N9OHyk)UA5(xr|3#1*Nb%J-#!jlcIGM;u6j}2#OJbZEEEA(t~rw&rcXxw2bHZX~T#_SFe1${oL6mt(H#v0TVvqSh>1XOKo%D972u-ffbl6vIBURqJaE}9$N&qrd@+s6~CUZLfaPEl/OYE@ks$gXSiZ5WQ=4fD__tNG=0L81eWASvGLH=|SMO&GMAe&6T-k`>omwX0%fvad*B)Y^iuEwtc*Xe5+}th)/&Rx2(PzMztu-E-|1lO9tW$)5ltKd6/!G@|n/{f9`6*2z>tiPZ6ty<4y`feFmnGgX<hnNf`2Ob8vBGc{tcM=%)V9}k>*+35+}mMk+GTP+x2Y}1@>Ou0Ukyt08$WL@LR*C0aYF^bz~!UOUd96VMB=Iu#xQC#4AXz6I+U*x_l8tZzk`oe_g6Uh!Rwbdq%U7^Fu#)RPF+KY$(ms3t>WKRe=1%d/r7il|Zvw#7u2r9kGcaA_~&=T{Po-_0)`P6r|c_Wpc<w=)kQjQDkq3t!caLofTh)4XLg%3l#sk!ZjW$`Ex#9-k$s<H){bnyYitUb#/uZpvW|^N#rjfINA4l}HPOFIfA8<add9_M~8XBs4cYf`n;5TSbv8Mhlo@+bC~BA@ar*wFoENR68Cq=2XAk%i#r1+=(@cX%f@b<1!QHyyl!9mTB$jbX~BA0#aWLYa=vvf1d)evUF(n>k+QNB|r;",hazW0,13,0x1p-15f);
alignas(32) float hazB0[26];
const int fixed_hazB0=expandRice(
"o<cAz8zNRtxsUsYsFB/<(pA43;0${>*-`D$I7&)pB(<;^P/+!2#FNvhvG%VkFaQ7m",hazB0,13,0x1p-17f);
alignas(32) float hazW1[416];
const int fixed_hazW1=expandRice(
"MCKkWbIk+8D8+yhS2bfY-9y3tlHn%;B~G2FKx^St3b86fcn$XYPYN1aBU$YjJwz-g(%h}=1DMntBXEHXb+~@2k)sG9_P@v)cB%^bYT+{0L/b3^3Kw)^+PH^2@oJHc0&3;3h+P`rbgXJcgF+RkZ*cM${ofE~0YOwm$!8bx-VsoBlz`Tsk)uXmJ`^#><0PjXBEnnt=;p7c3jPBrG>b`Lh-3UyyfY%x1Y>X%;j|Ie+07uOHJfSBof5vA;#p_|nApV-4Gf^y(;6xkag;p5NrAxsGf;T~>|%*TLJWKqoD^V47iOR!=0*9YNuiNL;izD=yAlyaGX1WnXQ{yHjqniDBt@w0m&fq3b6OKGj_aTeYSD!XrWKaplfj=zIco/m1/nC9QHB!(nZr+^|Dx^xRN3pMA6ICmwoD9=<q`!tq{dev;s)s`lm8P$Kl-6}7+hsWrnE;D%moRsjU~J=2%T6+R^q8{glXqz|An({h>@C<K6gz7T1OBCWy~Olk3yG|-(IAbk23MaAVtixp1h/H=1TLg)fncvvkdg&V|W3#RSimAQ0OLW<1~2qTzA3HqnoK&tfxUSD65u)`/mO-8M/|2rkToI+#xSx5u=JkahPsp#l2$1m&`I=O4Uf`SJ@^Z7b/!0(IJ4<DCCksV*(II#3+Hva=4/$6EOGt52!!13h~H@Ag>k)h7lp!$+!bn{$`9}t)s=Oj5/@-jiLtHfnDA#&euPq-#KK7L;7Ni4rmbQpBEqaX9Or3eQXmi##w%AjBw)9IWrh=sm5O>+;3g``|iu@EKc54;`WXYR#%vdSsm7CQ-P%gy>U4Fqj_5h5NxJhp3qd;u|6GwPV|4P|#Z03Cpa%v<6*%5gK|by#jOM;QVoH>siXyrroYxiT`B}*;aH@Qs>Fdx9V%f()}!L_;t~iKU+gd50PNapjxC)4O4fUx9ShCD=ifKzwov6u_lWpFD%Wz`He3<<>4o>OzyJUM",hazW1,13,0x1p-14f);
alignas(32) float hazB1[16];
const int fixed_hazB1=expandRice(
"Ba|FLvC8izx#gl39<b^7ltBhO=5;-hN&@4b1}R@c",hazB1,13,0x1p-17f);
alignas(32) float hazW2[16];
const int fixed_hazW2=expandRice(
"BOIV{W-T((oc1)TXrLV49a478l2/NQ=B$sveN3MK",hazW2,14,0x1p-14f);
alignas(32) float hazB2[1]={-0x1.2134c6p+2f};
inline double boundaryRisk(const HazardRow& f) {
	alignas(32) float a[26],b[16];
	std::copy_n(hazB0,26,a);
	for(int j=0;j<48;++j)for(int i=0;i<26;++i)a[i]+=f[j]*hazW0[j*26+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(hazB1,16,b);
	for(int j=0;j<26;++j)for(int i=0;i<16;++i)b[i]+=a[j]*hazW1[j*16+i];
	float z=hazB2[0];for(int i=0;i<16;++i)z+=hazW2[i]*std::max(0.f,b[i]);
	return 1.0000*z;
}
constexpr int NArm=24,NDuel=62;
using Arm=std::array<float,NArm>;using DuelRow=std::array<float,NDuel>;
alignas(32) float duelW0[1984];
const int fixed_duelW0=expandRice(
"lK;tKCmz5A%^E=b*zSIM<Z5EshO-#8D;J;iz+y3<2C<rIW+)@37@j1hbMlVE9l^Si_1wO*Tt^YI4=6H^rV@ZxaVc|I$zE+)C^ttqR_>$VzSq{kliY}U9hmRftp1KsytTjZJm6FL-1M/R`oJ5m1Xp8-m$%M}E;*b{J;%k4(F^enpUV_>|^W$Y*qIgZ-6XGxbK+MqE8KX*t/n*!9P3S^7-0_-Ah{PAxj>zc^y=aCGB7bw=>p6UsNdG#st2~<iv04NTW90DB!@Pgs/nw-iDVnAd&ov7dIe3/YriWD@n(Lj1H&1bY9t|US=7HSvIOW~BW3Ka3`J6aJ-5JEBOeFuHFwN>zeB;@^ejYOvlZZ!KXOz$WjAuJP7>zuV)n*W1AisT0|ko-2B;s5P9Ll_LAX!02je)4{CFHh@jV0Ozl)2@Gj#&VOVYahI<j`Qd#bM|=&ocZf26oZpQrx7F-1}m9ZQzW@{jaTGAy/GB/1qxu9B%+$>ya<w&Q29@R~=bZzRbRHqBRqhRhYWk>)<uP-R%#)34hi=RLHRi7D*Ej1C0^S0`bHDW|OCIjcN9*R$=iH`(&W|pEMbS9GGsAM`FgIAPK2#NGM7eyVV84QC|C`ZHH#spp+0c@g$Sp#*Fizip9dZwl$IzXf9$LGUV%TH<HihU)DyRbd@^zD)B+Pqw94M&dAxHps%+71s{2r^);xT^ZlV<ovLUGV/g~I$tS|8xGjFFN8pkx}<vWB0NFecb_Tx=##2XTzJ^w1%!}_*<<dsW~XXLu}17{VY/99(~&1$Gh6%wJJ/Zeh#e(NFO(&GyCvd&DDiqBaQwBph+yZ*!BE$WJnP<n(0CR%sK|(OX1zfiIlMpUu!w2}dc_M>or3|pz*VA0fuOZ8)7#t*LS*SP|;b$h`>=a1usMHAcpCQ;4wg&iXof-A8Q/7uYH*D$L4!=Y5bqg`!EcRb#-V2z`gCz>yn&cd)B_@nL%>^C6tlTS(pZ~Wy;x=sjP3y|byH#Df_y(F5$p_!zU>Rk8$M5TNsuuZzL`7_^f|q&SvdB1%#Ck>J{*P{%7Z81D(pN-Cye+XxWN-aCDGO!)0<<KXOaeM)%e1a;9;^qSdGBoR}`4~RTj9VmtYj^WH#-mu%2t$mg2~X3FVr}EegQHCjmFu#loKg9TaVjVBIe;tHHNYHCOClsQxg>#lihvBtkbgI`@2<&lMq0@_A(l8VXE$y#VfOh9G{E5-U{$<vzf^*`Nzf#-roG<dnu=X6jSF@ykZ!^V^teODKPTrPt1rxw`S{{51>G-Wk6NC6o2=*+PT7iCW=cw-@CK@{A&F<yU%*x=!c0-Qc9YmGe5@g($oQFK${q!2XLBA2Ho#bM!ZtZ7K+&bj*R<_3DSeMv<&|jyeJy{^FJIVR*PYge0T*q/WTX||aKsdv|{<waK!!vQITi4p1m_(m$K0>08W/#k5CEfsq+-lj31}1R5uTN7VrcRL71nUJkzztS-P$cBc&Ncs/Hz2Sd<%{f9B=pkMAWJJ=H}3$nW9jBvw>OrVZPFGcSvJu-oscV7Ic%AH#jp%e=8we4T+Wd2X{I&%ikaI8<R75C8p5|MMGP@8fYh8!{v&BZI&w<z=)0v(Xtz9I&JI_##>2KGGq+$;qOn6xw}XbxoG3)S&)7gJ0fr;<=g^hxtZbYnu~)^=g(C/Zf@wwt)){*Gw}F+{7_q!b9&tVgd@`gwsmssP~tzTNq~-<Vn{TKU1aE6a%hh78GcnAKX9uYTW$-L0u&NrbR44)<$#LuGi}Q>uL}<=(*GOXR^USinvWf!v>>0nK+u`^`(Ki6ANiqZXR`eK|>t23tsGa>p_4lM|u`)3}36rZ86&^_(}vo^bL6=lukI4)A~Lxm>W5N5Xi8800hw42f/Du>y{#_(khkPE2S4S4<$FejY_QPf;D}g2NPSH/nIjLgdeL^tOA4{!Yf`g0iN}w;OIR1nbJdoy}!VHo<20)vH)Pc(DQ;5gB>I%@X+e&Ph61b5zm9EE+jz|26o3|BgHN!lM;Gv<_D(AlXf*9x@Ft^xCk^icU&}c@xG!G>N(x%Pp@W4{NMi5fg2_&!37YGEj!#ZfihVu}VPHC>1lhVISVh>j#k+IVtlhY>QQr&cHtS&!+BfiM3hUjOFb;Y12-m2bw/cfNZIF2Yk~Z1F@<Ok/)idRq%mC`QO|rQNnEu9s(I6yUtAy{{ea9JD-8OCS0Y__Ax2Dj**7mJGfB+Z&fM{7q#9GK{jQge_cnZcR@9<!&g>R<q-%_G*9i!y;3sOi_kV9+>+@5yIp|4fYLU}vkkHJx-^(Fbjwh||z@-IrtqwQk`>IKt|HK%m{BX8$rX2lUyTOkpP1`U7BB>l>q}mkfB_yU=T_NFd{a^a*C/vg%M=QrfktqJ&/AJyNb2iH>XNFP0sFot&k}uYk^aLU88S=DU<u|Q5r7W/JaE*o|I^SXmfH@Vry}P2w/8{HQ/X77z6NG$<~(8sKw+FtL/5*k5a4`9$iEGEE@&7Ir{dVv8D>EL&hosJxXiPNl$Q})5PbcykR@Y|6o!m3<6jHI|W{wGh$T_/M>SB0w;~OpyH$kmF|^->uGV92P/#4n_f^*qhNl>AY%D+4=eTJCTCOX6VF<&/dzyL1`9AP!X_fBIc!`ndJ{ns)cYc{gz*b+B0z&aFha/xf_^$L&ZL}Qft|&zN*-20Z45B=cIDu0OO4|iJ(G=YO88$jClXR>jT!I2K)k6}0Cmg;u63BC1vn1fGeZ6O~Yrs~vrI}u<S/rcYG9#fNN1RB>GeRIbE(Jx(aCpWlbiN4;d*G+cD(~h_R%NG*ozNNditOAei1krulWI6pK7500G&U/bpxNUM(Rl9iX4CM(20()AOOn_7a|>J#4MI9p%o5nUU`+yW5LqE}`5~KR>r_7ws2*=%IVb4m!+}@oR%LHoB({{OV^m8@lmg1hBV1!&r}Js(1F>#cDW}`Df3ykP+gP+xXfo-Uspr()%9((QbCF+qG#bo}jn=tCZdWpG1}5j-^0+Q}*WOe6|U7)MXWooPi4aauFdcjoae25H6(1xCNO1~anPch8vR0!3a%~51T$$SUKMN_9$yW!qX8t+=1ncYK#==p-4Z-}uzt!6@V8i%Bre*HW2JYnog)J{Gz|*zSr8`(EZuzI~;n#s1#%~=>Q;!bF8kb_w;<bedczrSAn#@oTvICIep4-Y#bHCxuA@Pt_dDyk6e1(4M`(|w>XjXd){GD5ph8SVehrSsW*y-ObA>1mZUQ%fx%oI`{^f#AwD;rQFu0-ZS*@Wk6Fo8rIs6+F=w@EU)ntOMIUG0WGIxdk+)-dMEcFw$Zm7uQ0b^viyqlDcoeO1`Nm(glOLip{D7lsy<>+4cq_3pcyolgBIuZ0h;+y}X%+vG`CP&toj#fWsLC`QHLB0T<HXtzJIdy`^TIKg{0q}!l{$NV~7mB5|KK}iFTymksK%+kq0GoIR+0&nj^$WT5`qq|F#qXWbfI=qyB14bm=L<li9;sGfSI1S(&AX`2TWsH!C7jJPSn`xb5*=rP^B>A^uHs{)1z@n65enkrzBQ!9S+0F2x-6xL5dp|O{K)o%B*w%FhWsgjs2pf3MpxOfwuLX(bBsHL2oG7p/+Ni1<iC_gNpQLJpLJz=I+=nI_SfoZA;}aq{J(1L_I4t|b+U2$"
"ZNVJ8Qf_*I$SW@HmOo=~+&!{6T7^u+K6}+s4_`/x!n/MG-jyM{hFFu#vY>US7DUNd^6}H+PI53Rv39302xyNrlQq>DnCZD&Fc<m2jSOR*<h!XyV=Hcj(IwKCj=U0gVDTxfIFFpO<#IPa}Akdc5k/u}~q9mUYw-0dy29PR(7YiYwpAzyB1~xp%NlIutcc~V}>=C&=<3+n<Yow(MH$F0OYP7/_Q/F6PZ2E6NlKx<ma<!U+4bm{&aemQ98jl^eZ5sIne7P`4>P986+t1!*cevN|E0`*3{6l@+K6_@=WQ6^lOfZ#(Dc$Z~^fv~P#=N{(r$dwkzdz5Xj0RX=5jirICjg|fU`%70J0*bVC&$3`j-{DbXedm3uN)/d=2u!Dg2Mh+|%Z4T8~I7YMHgNqd(CQ&lmR$E$/+8e{iI6{!{VZc7_U^*P8C5iDL%S5<lEFQL(LPUm%u)$l-vOZjW{4N%7f4nmQF`p1t|*6k&~41XZf-{TI|iDtr(KNy5#~*fQ9x@QUgcJ21KsGRHAtnFdR_ZgE<O%`(6Fs*xF1B8p@I|K*yIjsg(o@I5h8vdcCn%HRrnCg8=W(2^jxUnQ;sfm7p3TjT`1aT|LQ-_sqAJ5n%ac(d+Wg>yGB6p|EPjVZo(XE+(RKUJ+m/%TgB6kZJht0shePJj~)+s*rWH&/LX{{9K7a-JyYyG2BJsofr%;L%5O`bmYh$sp-WCLaHqbt_wARqGk^Qgeh28DzgYnc38XH=W}>;zyJUM",duelW0,12,0x1p-13f);
alignas(32) float duelB0[32];
const int fixed_duelB0=expandRice(
"R{~uRWiOrN#C#PItlk#W0Bo#8kyCS2^GyDaRLW56#dL$+F!zyWfYmmPG/Zn}7eeoxS~j7~5S%5+9H0OI",duelB0,13,0x1p-15f);
alignas(32) float duelW1[640];
const int fixed_duelW1=expandRice(
"jfaFLtqSOW7cMX4KTt9v8)J!sjs4c+)uk;)kx@W2viy}+<YP_uB@KK0@*ni#N0(tT%kri~XjC}18XfsW^JUPi4EC1biuif)kZ%E%fImxsBE~fn*K{9h$%F74K_9sse5(0!-&HBf^6>xW-dhMHn^(O&(-K@@nk2w3qzQWY0>Rpf05h@<5<qq9;Vf+4St|~9A2^CfYWxmTL^{p3f~Kq*RI^=-r~Xz7By;O&S9}ZTg&*n0@NPw6_J4d=)}E<*Drv!lS7>Q8d)9shxz2H*SVjy$yg!jQ6F<y#So`~+aZ(NE7ARBc5<RmKNY2=_RSGrL`Uz&7o`fik^pDhOXP4}+EfeU~2=CNK(#YSjC;5V7Cx)sd*;S*H2z0GS1VG(MtDOmaP7r=}j^Aq^{$g|d(~V$Nf1Z5)RM;}>iRvV>%FYDX&);{BBnV_WI4eZ#`ed_inDi|o2-;qP@-b*si2uE}n*I~E)&=eA7/Z1VbPLs%SD<Eav(UC#SZ7oWJWtRemHmC!5oMipT/1lw-j5{NG`&7gq||kfEM!2k#`Bx6I<skokctpv@Q4R%)bXUZ8BVk=el(2X_~CW|XgOyX@Z+)}5u$4RrQRY#Y!fmUf_)hh@>~T7}FNeVb%wR|=MIPFcZ7{Hp8m{RvPPS9&o3~!uZa$alrx54^DQF/m+feozWg3F`@q~n5qbu!*)5ahSo$Au6We4uoM5nvOz_i)#oE6sVj>-_KhtxnE|x^aKzLaA((sXHxk8zPG>{BR!C%wTeuy<IH%1)r4K8$ZsXn##iNybMfh)nxmF^/@OtG-4QOX7>E12)wp5*;lI5HNS2#lK7X&G@LM<nxVt_zg!6EN=*4oRFpv0L/_Z%0hX<mYp@aN(qey_PD4-3ZHrQ%gsvw*@{j5oyS#9h1_nN&JpyPktFe9J`/iimsJ<`tlLMT6cPWZDJA0=<)Sjq!@w-M#7j1c2qP75DZ+6J2fLtq1IL`|7HO)-/WQ$hT08f|KsMS!GI#BO=TdNu};9HLT3(%!@GnE!Y}qjrzTT54W>TLHJIXJK`5|T|+~Ai$4KTkfYQvJIoy)!#+K!m7)|o!-~Ml1FV1BZ4kO<FpZiSa#QxV6EqY(}Tg71u0M7gL$hJMFhQ}Zod*`K4S2|S@UY@D8XJj>Ab_QSDn4{vqak29fWxy1iNY_QM<R=D)R`u!JC-PsZ_+63-Gb}x2N<rf0Ih$S#`}1b9X)R_JSpmyE2!31WM7Aw!|L^S(934YLH3IGN5{+t0A!|nHZQ-BEDPpUpIJ+h0WL5lAMkcZVW-H9+tGi`xa5tM}Mp_py}A|8SkYj/woPQNuzJ26bd`TtK37UAVVn!Lk13n8AF|8y<mF!nw8tt*r40_n6XBliur@0=MT@9xgB-&PR6w6Z>05#v>_+P4SaYJ(z5{>^F%Y!51TTi5Di<H/G",duelW1,12,0x1p-13f);
alignas(32) float duelB1[20];
const int fixed_duelB1=expandRice(
"j~~xA;Y{%C$(7_j5v`+J*Ck97N;f(VxuSu-xq1xW!1C1(B^fU5",duelB1,14,0x1p-14f);
alignas(32) float duelW2[20];
const int fixed_duelW2=expandRice(
"z)wj#!X!ryQgmKdOE#vo@r7set&MT}2*fpJ5HK_^vv2h6SGQDppa1|>",duelW2,14,0x1p-16f);
alignas(32) float duelB2[1]={0x1.4c79bap-2f};
inline double duelValue(const DuelRow& f) {
	alignas(32) float a[32],b[20];
	std::copy_n(duelB0,32,a);
	for(int j=0;j<62;++j)for(int i=0;i<32;++i)a[i]+=f[j]*duelW0[j*32+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(duelB1,20,b);
	for(int j=0;j<32;++j)for(int i=0;i<20;++i)b[i]+=a[j]*duelW1[j*20+i];
	float z=duelB2[0];for(int i=0;i<20;++i)z+=duelW2[i]*std::max(0.f,b[i]);
	return 1.0000000*z;
}
inline DuelRow pairRow(const Arm& a,const Arm& b) {
	DuelRow out{};int n=0;for(auto x:a)out[n++]=x;for(auto x:b)out[n++]=x;
	for(int j:{0,1,2,3,4,5,6,7,8,9,13,14,17,21})out[n++]=float(clip(a[j]-b[j],-4.,4.));
	return out;
}
constexpr int NFinishTime=40;using TimeRow=std::array<float,NFinishTime>;
alignas(32) float deadlineW0[1120];
const int fixed_deadlineW0=expandRice(
"d#<Q}=_ygB=|JiY`sUQ_@5~NVv2mXPJaUT$vVTF1zr8m8ka(k4TyT2k;%8Va3bC!14B0sJaRtM*@1vjDQ;OQul7Q;~wGGbpl!@~Y<Oy<o26OvLS22<=gDE@6!iyOCq5>G>tQj4bJRB-41s;hV#$pYa-58*}Se&GRi!k3Y7}2XMG5vCBNp2z`WFx5W;W0s7b2kfkiTHTh@!Y%z!sn6bOV9eSn0N%GQYPmWSF`%FJ-!~r8<~P_a+(#axF8|__yD^45F)ov=<b$K7+&!JQVK*<j=HZ$<@a=e7OcOvd0FuS>}ThulIBx9Y%3c!wK9RP3IuRxQp5jft;;^z#o5X@{v41*r0>@lu3gb9-4}3@^L_b>{3HM%^4BJf#r^7pO=(QZL^Cc7|v<ktNl;W}f6lrx%H~Z7OWg%EF&llvKSeA*#AYX156_m#gh0&4l-*Esm@NZTGXl)x#k*MkqC|Vea}r!9&V1m0bibLGQWrFYFV}oAzzyMQ0oH)/9@rMSJK*j3q)F}vZdnB_VX#}8O2nM_$9Z~!BK/g&9ve3RzeFspxQDE2$))*ld;4Lf_j)+KytJ|9ri3hJVPMV9>Dj(Lyd5n}+MPmLFc{z^#b</k=fF6~0pWb=<0gey;E>hrt&v#D1q8Oo+`ynB&(Th0|RG+D1RNFIW#<ePPWVU>T7^e~hMl{)W~GR$hn=pEKEN!P(-rhJo~^tSFfJq5T7k{o+imi_Gihpkm/%Pibi88)lQ+)+X;cmDe+ie!1Tth9QxM^Nd5Fe{Ai9$_hB&e*x~6RZL*UXBFouqW$$p8|5D~bhIwRN4xsmzt+cmP<f~&p@xF_~UYpxgt`d/8;vZVVNc2|**=|H<U&m(Um_y&0huJ3gYGN{w%g=!KSuda5~lldcznPv6nm~/QFt4nbY#@*T=GNxty|FShp4}HEEE}X%BZ1b~2M>P;OQ|ena%wYvzhKpfI67r)_evu&f#hcb9C2=DXawe%+D_&-KsPyS4%6^kU#*dCJ-_*|oRF$IEk%<_bETV/M@z3(6vkGoz4&Sj}9v+kIzuxrwHz<ju%v^4n{6XX6#a#P+AIO9_Q(6_+^%Bp5Oo8QDqlVjG5_0{Pi<A6Xr)l>%-k&5HFov)MJzTiJ-=w>bK;l|f#R)s^>DS!u1R+YY$iy{yP9Z!r#2xV;$si7w|CsdMt9)U>>~sYg2kTZ5CRDH%Bh>=t@@^h4Z+lJRxLA5QVx/e+SZ/<m2XB~jnr^0U9)bw3tF*({a=4=gUTlT2{RMv`N+LcUIkIZAuiPF^rIdD3Wcc)AJr*63^IKUDq)-{$m4M1@2Gpx#9{^8#{cn1z#37{~E~90c^mwF(s}{2TY-s!8@q2-;JM;r3P7(CX(2j3/a}A|$dBGDfRQ>uhZ+eqh+LepAoUXB$v^qn~tc<zwbA%R<{RoDK7#}~$|o%WrF&b}!iIz6ZwFW(<eiYx~t*iun6_Dp#m<9*21;plxi}eeCNl%CEcUY(2>Z^j;=d!i3M=J*}tbw1arJD%)F1^I7kox^kLSpw5x315j8<nXbk((miOgP0KDBb/95)T#llK7F~#LrTz#*#Jo6a7VD^P7=T1x7r*&S!J_<HTEGkT`7x^#&;@wkvD$$@#Ed-q<OTqrAFD*/g^$mEhkEte!+EHQ66GtIHZmnR!vN@;02w4#(9oa=f97vlh-9ZGVR)Qsl4;GPGn34i5zoF~qWK*ZbaQ9kV`Z^VOt|+BX}mBDCSPD{Fj{N(t$=6kn3re6GGq;CQDT#A!s}929z0EVOqED-)sXkah`xNM`3$%6)>IYvO~}_%i0we)=Mao^nESG{=)*r**N!|(F8@SekJN|4@nz|qp*R|Kz07F_zVz|)C5PKVPX^bDAe=o`/*/%k8&-rwV|-|K|&%%%eNH1mL_ljEyCM#Efv$l5ah;A^T7W%|M_LnY^W(XifOWx%j4IvqN/5AmHp/>@bL86x`@FF{p-EW&T>UKCmOvxD-DiBiq)5(Ryzg|L;+gJq{XFux4Rm0iXm(|*@&-OXmIN#leLuf`pA3pYl-8f(;#/QtN^>W9PhdSZ6uUEXC=RCzGz_5wr9>RyY~M-41#@7T;PdiT6w(4gfq1mmVoA9q+u2&z#A0W2OffmaJvlKjdw_|ShJGZ4BwTy=pqaHRSXU%Nob5pK{)US8/9_XxMp_aa!y~^iB*9V{w%b8{3UKPM$B~ErCkH=4&dd%76d$xz6tGzAOyZFtxJcL/oeh(s0}1yZ`c7isw0%fx<sr699LQu*~V;kZqT>He-(e`Zd)/FU5g9rjBJhb0@n1eG)tzfs`9T+c<x~9=ZO6$x)woE/dx$qGvaSg<r;0I=~k-^;K}uacKHCS#*7&1FNn7yoAU=+w/vmvD/FE^zVeR",deadlineW0,11,0x1p-13f);
alignas(32) float deadlineB0[28];
const int fixed_deadlineB0=expandRice(
"gxwKkUp7bSYuEA%`Qq|!!aYyr%$4w%52Ydmr;}dkY*u*CN;QnI5z-}mla%8)BYU2J",deadlineB0,13,0x1p-15f);
alignas(32) float deadlineW1[560];
const int fixed_deadlineW1=expandRice(
"l-r^iF2s$}Txw7}602nDjOE/4ijZ&NCNQu$GvNB>e>O>$<!y<Z=P>}i82Ie%)gK)#U|zK2{9|=Xh13r!@Dc}N7R_Sua@G6A+@IRWgms$5|zh/Rgacn@D62%!IB)Aq-aZ(_N>+Lj0FJCU>IIijjXT5Qa4V{2*2/<z*l>Y/v(8<m$hbQsE{_Hna0Guq9QW!2m)Qz7t>f`f0l/RVIDt4l8Ymr9fwdfXMDQw&;Z7rIz;Fchy_$X4Dd4=M8Rk<YehA4FXav_hZnqOrS<S7SZ7$8VJ=(8N(-nL}W$r{5L_Qc>h+ZWMC-3IAEu}OuE)P*RtCJByaIYff0C9G^_uf=I7RgoU&S&bW4abrgWAsP<O>~in;Hm|&-&-jU(TLG1c9q!qkLcJ{xKCabMW_71JVKa||ri9Tz~LUUyOM|U4}>TVfB(Cw;9ai+qu=2|xkvx#=hrjeA8vr1hVnF=sN(2i(F4%*B(xZucI@7a%ETRT;wi(lh3q`)G%q0~HkJsv%x6Jdz72&eC%BmJY;GeRQe=aLHm0Jcx{7x4X-$ngu&YGDwu^Dg=MciLSE/`5FSc$~N4JRUwWU~{L+(khkV{2H_Ex#F$fT&$^OD#8Q4oh@539tSZo>JJSB+h#Aw_PL5NKd~)hh|A-h%kTZ0jns%Y@%FJfdwKz#O5ZTQM@>n3K7aB}ttvhd~rWYID1@lOg64Cw(/qyC+MNbc%5dlYURLx^tIJxZ}dmoP4pgqgb{4h`9El3/g@Z>t<xcI0#aqa*1RpA==rj%~x#(F`$P-YRu3$bU=Qw@%/p;XE2$R&WI(rrQT^n@1i#@&rqZ)Qm+JgNja;G)|MHJ$QH~bFT4SAY4d`Xn`Mp{%Xc1|c*M%loH^/k7!hsLF+QTn7fHpbRCiV8HIXHBh~SA34o76R++3it*>|~yLZ75Ny(D0#RbLQB6vyXnn%!r+&%-%UfXLSlzyHfDOp3N+xejataG&bW!WaDA)+gz|X;YMwcVS)`WPK&D@=+W(@!F#kof}+^YAbNXdyEVF((iwqYV*V`OtSPk6f+%*Pwlp42K#|`1*8lXB$p3T^es|2)C!sL4xXtov8_M5xAo7NJTjbp53o2*A-5wtq^v^d`*0<C(E`5`O}Y>uJDjp_6>MJF_<G*KI3z*<",deadlineW1,11,0x1p-12f);
alignas(32) float deadlineB1[20];
const int fixed_deadlineB1=expandRice(
"lJR4t_dA4uxfPh)(k0nSY%Pk;mZQ}+cOU~~ns{F8G0N5#IKZ7i",deadlineB1,14,0x1p-16f);
alignas(32) float deadlineW2[20];
const int fixed_deadlineW2=expandRice(
"tk~a7Qu)BE*@%l_gTZ=d2yZl{*g|klqUxw9yZCfEbHrnIx)Z42",deadlineW2,14,0x1p-14f);
alignas(32) float deadlineB2[1]={-0x1.0fd258p-1f};
inline double remainingValue(const TimeRow& f) {
	alignas(32) float a[28],b[20];
	std::copy_n(deadlineB0,28,a);
	for(int j=0;j<40;++j)for(int i=0;i<28;++i)a[i]+=f[j]*deadlineW0[j*28+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(deadlineB1,20,b);
	for(int j=0;j<28;++j)for(int i=0;i<20;++i)b[i]+=a[j]*deadlineW1[j*20+i];
	float z=deadlineB2[0];for(int i=0;i<20;++i)z+=deadlineW2[i]*std::max(0.f,b[i]);
	return 1.0000000*z;
}
inline int fastestFinish(double x) {
	int distance=std::max(0,12000-int(x));
	return int(std::upper_bound(trajectory.distance[800]+1,trajectory.distance[800]+35,distance)-trajectory.distance[800]);
}
struct Option {TimeRow timeFeatures{};int earliest=0;Arm arm{};double duelRank=-1e18;HazardRow hazard{};int neutralEnd=0,endTick=48;ContinuationRow continuation{};
	Pass pass;
	int kind=0; // 0 pass, 1 shot, 2 opening push
	std::array<float,NF> f{};
	std::array<float,NPolicy> policy{}; double normalMerit=0.,responseMerit=0.,prior=-1e9,score=-1e9,proposal=0.;std::array<float,64> admission{}; std::array<float,80> brief{};double teacher=0.;std::array<float,NS> post{};std::array<float,NO> opening{};bool searched=false;double merit=0,openPrior=0;
};
alignas(32) float modelW0[2376];
const int fixed_modelW0=expandRice(
"_c6${$`N}7=X7YwII(rG|R}u$9#8@m^)/IH+5`Ome5DkWJG5CW*OT+Vz&G~2;%n$^s(Kw@$US3bUTd%8^6mVj2KY+x`Cq-;ugQj1%xDPI<^gEa<ybZUy_8hR1H7g+7l3Z@DjTStx9+rz&lY-hFsHFb9iHb2!WX@m;WX1ct3AV8aibadD|wkcTl^E=N0iwztTK~X`#Cr7v;Jy#{qH0(@qJL<%bF)dedJ!Qm{eYP-Zlk~b3Kd|*rb<9I}<rILtaD}dgH~Gq/Y_Cov%o4P^MbOfS`JlL|8B-RMJW3)A23x^Er!@qG7LsPL4WyV(!kCo`wRuFwYV-H2rq(p^KKX*H;ISNs8x!l4OyZZ8}z#1IVO@$Wrt)tZzCe45~;-VQ=a+|%UVsuuOXIIskPyAn`MCf-bOS4G9WKY_/1V3db8j81d}zazI>gw3$qzbHrggeeT_Jz&}^n7-bXvb|aKO_FSwAGtS};JF`cid<&FLVGjxfgV;ZDOH5ThCGvb8n672W!{7@_|ovUfFktLKSr<A>1%W))(U4O;vJSra;UIR~J!p3r44X!0YhETZH;C89vIEA4c-vAJ*l7u8B>pV8f2W0tE-IWNSf4QgW>D#O`x5<h%vuWR42Y}R4`1JxBA/C8JX~FK#=9AN#+kSF-SA2@qvlXG(egFtm;mHHcofKRE^F<|_)#N0EBkoTE/b-Q99(LxMCyAs^;`ZyJHFK(3vA>KwLAq>SzG7x6z}D7DxM>1s*n*1z@Za@-1>5N2*6#H5h_Zf<R7zn=l*g6W7}I-V8Zl^)in!iw+HKR4WbpXY9|e!mybK<L;kA%tWhUNje)bQ^^cLKCK|6Lp!Z6cIhb5SE{*V{dfww^KxL!jk)Ced%9K%&8zma4jp^X_%1uB0eezoME8kjou}3Pu5<t!Un8R&Xh!o24=KpQ6od&yJAGS_hSX|2rh6wiRp9~mjGMUX>a4%Yq3Zur=lJ!kwxhU}X2+wfn6xDH)FO(`hm6);MQ1SKGNOAe%d78#gD|NwAe0A*GANT7uw/aSVYf1l@=jrO9zk=(}Q/X%DJ{l;JA*vmj+<)nvRPmBBJbTdzDU|_Fyz9P$0r73l;3>gZoK|1BC5mafOv1Tueh-Fex1O0F!E>Jb4N69OCx8DMzZ_iSVzk7QGgAnAymh3-i>UW6q%vwB9$m)M6u_go0~bN(xZIWd$gjG%c{&!G4O)6r)geoUbSFUZX@LsCwf/)-ksLQoMAf/K9}S=~Xv5drBJnD)@&V1a{-4J5P+gPXja}V6+|~{V!7lR(TfIfWQVmRIOw$EzolA4PI1mG7u}EPier-`^MN^`|RjvJp>UP5LB1erSHL^`mZTd/+iky;w{c1Tjv$+KAvX2_TN<PT`kWd`54gngcgJrNro*aWEakA0+3*v6zvQ=kMIeU$uT`PV/`5iIlp<j7fY%tR=Abq3GC0hmr(09gKURY75CzSP9gLr/RS!NAPYD_y`Jw{&NN9y/D7Ul<m6BBQ$aOV^zr4$!$|xmPk`wS&N@#rC0GC59X|t0`!aw2ijY-|riOzY#XPU7{;{gtd{IIe%|ORnp8aj^_M{0%JR|()T4WkW~=N$In`G4hY~fgQt_V{^Lrr8;ut<pmKel9WSG>%_xdmRBR6yil39>Y$r`J~2)<E7Ob46g`M#<dTH7<e%VdQ9|BygYk%P6mnNI1^bs3d|{Ja7PkreE)K!S@ZgVogMSKpO5Gy3022@L(w4VzO)7sFcG@<W5*2&NS}V6Hck6#Yb(OvLUsrEA$kqJmGx=597QXsDb3y|HtDP>F&Y-2I;gZJD2zEz*bFfW1ovs%jzbTH(>;McX;I;~zWKx%Ss$j8RxElW`;E3VY3~F2EzGnP_%{Je^iF$24PkPJCKf2VWkZ_Go2p8ud-Z5e>$uFj`hY3oZHJ%)aT5OusO113aw/e1IfNSnC24rg/htHU*Q=nmWG/yLDOfaJZl/wIH!N~dm8$jc!8dKecrIqCnP}3ty#QL#4I9-(bk4tydHG!fd{ua-lsJXVI%b(UVw#G{wzXYtd<jrj4Rh{8VFfO4dxoGWXQaMy@3_KrUIBO~+I}VERDR|ctq;sHqlw)de_~QA5p3_SPR9WVnXSf{TGgSEjlf@=PVqmv>*Bv(|Zbppu0F~W1+=V86cmk%|CsCcXn5yWWG&!%)mR7j|;oEBFUwGfI0wXBW>Ct2mgl{Gvl|{p4%wnsUoARRLms$P}J|%GmV2}yE%UtskU&X1)|}FtC(DjSre/tl!B*!Vw7!&eO=$/nnJ{Dx~;>oCDHLDfIjB{nL&2FdT^4B2JYSbsoniXDg^l*0y>!{>cezt>D+8LLF;I&K@Zo$bn0cT|HYpAqIh;Qv+G(enxs}lJtx%jJL@a!wINO$5@LZ~bj2@@5c@mGB#`#t@AfRnswdpbIqo}SxH$`J6N7^My+)iaXF-<9Rhh%!^5*Nk8|zV4};|72B8Z$XIwu%*P*Xci=EVb1O;_q$n2{<!HS7@bZ8+VEQDA4AR97!~-fDMp=bJDH#5!P~<(Yo/X`E1My1aCd$46)aw8bqH_J!Llzp*PfH~Epw%/o1VU=zr640ExgnraZCXRwzt*@vEm/xPLC@axQefMk98}qkvpH%=YdvKl25M#L&AV{L+|SSCZif9s&$O$m*1Y4*!!s8M/bshF#PO8($f4tI6<OOjq-@J5n`I=r(RLX{/cowd/C96^tnK_6tZXf0a$lAvktjC9Ea{VGgc$A2*(0F>O-Y>H9=D4o894wj%Y=YTbmtj^(gyH`;9m$0%sVgo-m;QBqJmb^LTN1$_e#yN|(hyO3w0&TQVf$=R@/#M>!E%(J`=fj*J0`J53lSc1cSnCQ0ipr6bYE(TTxIT9(Br`+ZDzUg2g6(GR-fPs5B@96SKCKFU_{X>(&}Kr(_Iiv)rYPER!oeLy~-iR@~B4jXcv3_0}rz;dhUzAM9i;Tt2g8@jK+B~ZD5(u7pO7Y(Tva0S<HPUta6f>+S9>M|DM1})<oerPMeJd5-A5vOxYj4|*x8ePzzhbuzOsiCRJy%p}mpOP@YYqHTT-T=-7N$~<Jx`SWtWi~EVu_=|lDdbC$pfV}&f9s+N;fzfy{e<{|r4bAi6wDx$oNg{>UWf-U<<53CxolA1F>&e~fijEk8!fw%ZMlMxr5ATLY5LB`!*%YLYS$4#m9FUs|@lG/njCx}oGf$sr53l92N*x<J@s=}jXcE-;DEfsi5`tCg_KSOQ}By|=QAS(eF_-3yBsN=BjFMXCb*HX+9<XO1%;Ue`fGg@d-=jrGL$i$9nk;(9R_z1t^Tn6blOp1f6vhXxBVAPJa-3c2u|6Xe~47adXwqV|1ZRu|B!_R%Qff%@dDyj{d9!=mBS$}2*UshSUG%(7myJ-cVGT+ED7AlJi6R#FuwO*hcayp1Dqfj^LwsEr_H_04rBgpFMUZ*JYU/}*Xnr)%z_^hrvoPBlgeepQZzc#!}0kGL%RcORo}%3J@YmfVNcC3_C$h46G~ExXz6BP0`#8I*nLOh1H0Od+s56)<BrSs4FQjZ!R{l+#p)Q@u3eSQQ1o6#Tlc6jGO$afJzAPCOsFS!)V{mseGk1B24SzuD+PuqiiDVfRw/3bXUeHR_HJ-{r(e4hj5iS0T~`Z2WSzJDs4)pX){3q"
"=H+;W/GHTM_4U4xI%ncoKAnXJLbIv4knP28E#c{n<@UuYB|N=KEU<q!x@G#5ZBs<}RE*gEHcoEk7{R^eabqP(;aGF#UR/uPdlLr8){Ab!HaKnb_PlrMr;J0/YM@)pX;H-lEN|DmLJH3n{fJ9I!n6r8gJZf#>;@=L}1ETppv{P5Sj(CWRGlmIWrYp!QgmgY`EY_4`JT}K_F`S)D#vIFm3a(brl1TLH5FlM-YH0CC=q;Rj=RfHaxjcZ%Ob)9J7rGkpmkrv2eB5ggT@3G4PZikRno~1P3n2(Kaa@NW$F@276Ufa|EK1Y>6~(`Fy*7y=(cz6vLZB6lRya{J&IWMzKbeW{%o/eP7!cTp_kK^W-5@zjqt9$La_gYoKUCH$rBn=wP|<s`#%mbBz%2}fUcFV)1hpVgu2pKxF|_UB5*m^+S9IEV8wkXH)qW`<Z6Z;F|Fh}HgKQb8IehTxg=|NORFyFID&I1o@o8/sz{fDNx#!s=B(*5LP9$g(XA+xElMe(o921LTtO)Ks)A&J2&w%)Xy+d{a(cq$t7|u<>KA8YsKI_f%U6`i-rJ~|x*e@!A;7m56v!}XlUyAodqxf2AA~*yf)a#`eEOboOdO)&zaANXya9/Oe3*U&_cg7=w=+a3%pk!vmqlJ8~RC>Xb2t~@Xs~E^q2;K>*GFl)nV^v=w7xC&zf6SIHhe<}qku/S^95SvrYtaU{K!vVPOjftSUUyt5LUV5gj9@U641EVabQngf!R/%e_yp;;c|3iSx9YrDbeLx%n$K|r1H}ZgNWfgu8L9hCD~L$}IE$ZMP1h^n`tNK|^5OTxXa*%Fc_lZe&kRUNU7{k+9~M&aiq8ZmU>w-gPSADAt4wqrGKBGOmGW4y3Pr0GX!w>0U-yhn*_7F5kzj`vENDh)tiX#GO%reVk=J1pH9sedM=fsERa*^m9Wwzf->Z;t>d|(B_(L2%2BD0Wux4h4(I{022u;PRu7)24o*-EGW#k/E{s/!vmmnzo`F`)b|@o4a6LB<ba%o!X{*&}g6iTqtd@ZU=$2D*bo(0y*IZBvky3UUbTVa*uKpy)wcZ`3l(!Hz*(!TM#rU@QWhQEL>8HbkVJ=oQZ4dHCf^Uy8Dp|2n!>IlR+Mlz!Kk$_osepE$4|3|uB8oVAj@8H}LrFrqNw>n3^q$3B4j@}VSbB=jD$SoH<|1Pk744eky>GQ*zw_-=@Xqb8sGYbP#%+ru6(a0&VZdVm3kQa;{ar9Wfdf%~Gk=&`NPqCdMk8J2$j<}Bz1^85w;PlNGQHzH0-}K~Zl+Vh;smP!boZ~|lQUpT>b|Fb)i!;/NPG2FaBU2ec^YJ_~w>>RkRJRX^gkNJS{LnvTw3-bpZwR!9K%jU!43pyh47S-0`Y;Gz6W1N;4M7Z-c>Vv/xsr$eLyz4Keo5R&{Ca{X7t7%@$~F^CZb@VAHQBiLE3S=jm/6mSKPis#CE!Yg%@0mk8V8_7<x<CuBpvM9J&-|6bo8w|K4tQgC&%m4#7Z*MA~bE`ux9/d&rV</PI36N;k2-hhQJ=7aXr8t`W=Md{Z^aiaf5*2F@VNK^PWYXF2(vfQU%u=(Z1}BQ*}4/B9Tc%ci0!rGGGOY*B71gfxs$3IlHis7>9/e&1(=HVuH=#B(B#LMi-}=S-hM2Jf#V`pO5wqniDc8!3-AYD!Y9eb;H#;i6cs|VTb@XmB^/dX`;$AR&{jhV~Jkv",modelW0,12,0x1p-14f);
alignas(32) float modelB0[44];
const int fixed_modelB0=expandRice(
"duE7p4~At5#;c3;`j}igq49po4b{LP!s#LEO;3)-xJ5OY@+24id_nA&xtm-Tb_5h6_r{DmQxxFM9&OLt^2&Uqe^*kD@uXfEIj*4*vBO8#9}QmZ",modelB0,13,0x1p-17f);
alignas(32) float modelW1[880];
const int fixed_modelW1=expandRice(
"Cy*~JmEa9R*/((49^`xZYar2Di4jcsXVU_uvaQZqAG}Z6UII$Db2_`bKhi^3|<4gq!+94fw<R7c)DSpZjhq8lbhYs1K(lF#JMtb2d^FOo|Y-OqXONx1tTXyO`l4pIH2O<vg!d(r@PODbk;4Mgu+(V5sZE^zG4CLMkR=0Ah^&o#GV0~iO~ajb8nIL<Klv98}6&u)9qNslvzqolAT!A*ifl-dc1F2wT3X|`lDN$iVSpr6u`K}lXFdX;P-XTxTy)ogB>vd4D+T0=*V+_2z=ad%k1BPM(oP46L#Gx5q3|i0M2=q7V{Z>~azI{toVoY-xG-kc7wIul^|oE9|SB$Mn^f}W)ut*G5gn;WWdntPPNnz^fc%cg*H)|J_{ptsmXIt`S<n{OaP*FJ)t!bmim5>XxFxRb=O3_RM{Q4kAEw5BM_gjQb9NGqt$Jiys1}Z{cA|i(BxiX^zl-dHL-fMtDH3<SG}6)2i!5Lyj)s)F!_8M#<xhr7_P#~LZR($;I}GF%ilF^8Y&tcjl0^a<9Uelo=n9I|MVwu12_#1u(HgM`;J}JbCIZKU*MrR-H$qlH&n<AZuH2BE{8q{<R7)*!*11IXe&HJ}mG0lY+_}rMlOFSf&^_910ysqjl`L8-a5<$R5bQ;o$ar_mBg`Y{3wi`%6@OsRyCjz~5=vzi@XGT@mFS-gP-&ut)k7xW$p2({q#G)VwvL^=;Mtx^%Yo~QCP;KDX)}kb=e`^/-_w_*5DK4rYebP;Mt))#t)jn#V`bx1JQz9bH+htmY$KPeat*mkHxru*-JFM!yi<~+c#O{%wGBGqC^IYSZ+&x6b6PzMb9HlTD2i5kRUCehr`!!MOyq(jI7hAL$ej;b4y!*TV6Sm25QZzmuL`E~cozaH|1@`Ah+d{(e$mqGLBf=-JGTH}u0KzlxmGU=WDn$k|zKRJOC>f;hn^Yy7rqaGjy<pSROC~wj;z*1TLT@`q_4co1<}5Xnjeu%#is-cL&LtiviML@qV!y*6bKR7hRN%3OfYP)u*;9WMWsqY%%;LHMXLJ71j9PI<p;G&5oGoLJJC1-@NKM=3OD^$cuz5L0>M~6E+3zMzk/dZ{#f8)s5{Hwi$EOv1PaM|0`h+WlBw4(gFh`^B{P115(KP2cg0+LAp3){oXqIR(#4f`;9rq6#E65|(2>M6Y/QZDPeOo-B)WwN7~YxEQfuoDRIGfP7s=*-hdaW`C@$g`f0{V*S;AK18)agzf!bp(t!RfjWW/g*UldgiVr^EB7Ew4=_l3KxH%Ae0w/S*7i>H@Qet6uqkTeb<!HN!mqS3~GJA<_M5gwr$K{>0OT1TP22*6v*^i*2~gSr>OC}IV6jQbS`ktyf%^g9i)<pAcDNwepn<sOmUu4-0~7n5f}@0%-!(jkH*a9/}6VA@dC&7v0&emQbhQzD!490FAOPs_oXvOS{BjlK&)!{UK_(Rm!|`tiM5RA|xxPzWQS5p#6|F;__elZlU2EWxHcToEu~2SWC8RXt$psp>7MRF&sql7!=o<yp@CK$&CCCPngG(Ch{qgWVwC!AmO4MFKk#P%#GSNjW5!VaS|2tjZ9KDHQ=%*j0t#GPPzHa52J!1o9J|99OmUEh<m>fX/JKT|rlfM3`W@9R3e5$FK%MM/v`QnTIn~ppkR8vKRb/aNNC55m0>PL*Pjbbgh!c`7nCigUBlJf4dZ48Ft1m2/ckFUGScn)HxOC@pb=dmtYK8>rB!#$gO3dB%V^&=pSGl8{74UQIgK@rZ3iKF/qbx1<$JYSa$>+lS^EyMWyzKcrH|LEI4P=C~d~sc@5S8MB4-@WKi8*Oq$UQhhm!X^xUyl%Bmx/np|-oMs@SUofGJIVr9j$}70wRF%l%-TffYsF=*Lj7Z%npH<G/q|pT$ziMuTQBb0&yhP#$p1GKeStOpgdd;kCd",modelW1,12,0x1p-13f);
alignas(32) float modelB1[20];
const int fixed_modelB1=expandRice(
"C9h-pB_D^ly_4Z>ovN!Y60xEc@UY}d^QW6NkBAXFjt7Zs-(jyn",modelB1,14,0x1p-16f);
alignas(32) float modelW2[20];
const int fixed_modelW2=expandRice(
"rGC{r&+kGqyXj}`j!/+gi$+g-Rs$4L%k/~1P=CTEr)0*4aG&RLKmY&$",modelW2,14,0x1p-14f);
alignas(32) float modelB2[1]={0x1.43faaap-2f};
inline double learned(const std::array<float,NF>& f) {
	alignas(32) float a[44],b[20];
	std::copy_n(modelB0,44,a);
	for(int j=0;j<54;++j)for(int i=0;i<44;++i)a[i]+=f[j]*modelW0[j*44+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(modelB1,20,b);
	for(int j=0;j<44;++j)for(int i=0;i<20;++i)b[i]+=a[j]*modelW1[j*20+i];
	float z=modelB2[0];for(int i=0;i<20;++i)z+=modelW2[i]*std::max(0.f,b[i]);
	return 1.0000000*z;
}
inline Option describe(const Frame& s,int kicker,const Pass& p,int kind,double own,double congestion) {
	int k=std::max(1,p.t);
	int rec=std::max(0,p.who);
	double side=p.k.y<0?-1.:1.;
	V q=p.q,b=s.b.pos(),dir=unit(q-b);
	const auto& a=s.p[kicker];
	const auto& mate=s.p[1-kicker];
	int first=kickDistance(s.p[2],s.b)<=kickDistance(s.p[3],s.b)?2:3;
	const auto& e=s.p[first];const auto& e2=s.p[5-first];
	std::array<float,NF> f{};int n=0;
	auto put=[&](double x){f[n++]=float(clip(x,-4.,4.));};
	put(kind==1);put(kind==2);put(rec==kicker);
	put((b.x-7500)/3000.);put(side*(b.y-4000)/2000.);
	put((q.x-b.x)/2500.);put(side*(q.y-4000)/2000.);put(k/18.);
	put(p.k.x/800.);put(std::abs(p.k.y)/800.);
	put(p.full/800.);put(p.lag/800.);put(own/600.);put(congestion/650.);
	put(kind?laneProjection(s,rec,q,k):p.lane);put(std::min(q.y,8000.-q.y)/2500.);
	put((a.p.x-b.x)/1200.);put(side*(a.p.y-b.y)/800.);
	put(a.v.x/320.);put(side*a.v.y/300.);
	put((mate.p.x-b.x)/3200.);put(side*(mate.p.y-b.y)/2400.);
	put(mate.v.x/320.);put(side*mate.v.y/300.);
	put((e.p.x-b.x)/2000.);put(side*(e.p.y-b.y)/1600.);
	put(e.v.x/320.);put(side*e.v.y/300.);
	put((e2.p.x-b.x)/2800.);put(side*(e2.p.y-b.y)/2000.);
	put(e2.v.x/320.);put(side*e2.v.y/300.);
	put(norm(q-mate.p-mate.v*tab.drift[k])/3200.);
	put((p.score+1)/6.);put(dir.x);put(side*dir.y);
	put(s.b.vx/650.);put(side*s.b.vy/650.);
	int ej=first-2,ej2=1-ej;
	put(s.acc[ej].x/40.);put(side*s.acc[ej].y/40.);put(s.acc[ej2].x/40.);put(side*s.acc[ej2].y/40.);
	put(s.press[ej]);put(s.press[ej2]);
	V coast=s.p[rec].p+s.p[rec].v*tab.drift[k];
	V mateCoast=s.p[1-rec].p+s.p[1-rec].v*tab.drift[k];
	put((norm(q-coast)-tab.radius[k])/700.);put((mateCoast.x-q.x)/3000.);put(side*(mateCoast.y-q.y)/2500.);
	V reception=q+unit(coast-q)*465.;
	double contact=5000;
	for(int j=2;j<4;++j)contact=std::min(contact,norm(reception-s.p[j].p-s.p[j].v*tab.drift[k])-tab.radius[k]-600.);
	put(contact/780.);
	put((e.p.x+e.v.x*tab.drift[k]+s.acc[ej].x*tab.act[std::min(k,4)]-q.x)/2200.);
	put((e2.p.x+e2.v.x*tab.drift[k]-mateCoast.x)/2600.);
	put((s.p[rec].v.x-p.k.x)/650.);put(side*(s.p[rec].v.y-p.k.y)/650.);
	put(std::min(42,s.age)/24.);put((12000.-q.x)/4000.);
	Option o;o.pass=p;o.kind=kind;o.f=f;o.prior=p.score;o.score=p.score;return o;
}
inline double runnerGap(const Frame& s,const Path& path,int i,V q,int k) {
	V a=limited((q-path.center[i][k])*(1./tab.act[k]),40);
	V towards[2]={unit(q-path.center[2][k]),unit(q-path.center[3][k])};
	double g=2000;
	for(int t=2;t<=std::min(k,9);t+=2) {
		V runner=path.center[i][t]+a*tab.act[t];
		for(int j=2;j<4;++j) {
			V rival=path.center[j][t]+towards[j-2]*tab.radius[t];
			g=std::min(g,norm(runner-rival)-600.);
		}
	}
	return g;
}
inline int inverseTravel(double distance,int t) {
	int lo=0,hi=800;
	distance=std::abs(distance);
	while(lo<hi){int mid=(lo+hi)/2;if(trajectory.distance[mid][t]<distance)lo=mid+1;else hi=mid;}
	if(lo && std::abs(trajectory.distance[lo-1][t]-distance)<std::abs(trajectory.distance[lo][t]-distance))--lo;
	return lo;
}
inline int railLanding(int start,int vy,int t) {
	int sign=vy<0?-1:1,ay=std::abs(vy);
	int room=sign<0?start-150:7850-start;
	if(trajectory.distance[ay][t]<=room)return start+sign*trajectory.distance[ay][t];
	int hit=int(std::upper_bound(trajectory.distance[ay]+1,trajectory.distance[ay]+t+1,room)-trajectory.distance[ay]);
	int post=trajectory.velocity[ay][hit-1]*4/5*97/100;
	return (sign<0?150:7850)-sign*trajectory.distance[post][t-hit];
}
inline Kick targeted(const Ball& b,V q,int t,int wall) {
	double dx=q.x-b.x,dy=q.y-b.y;
	int vx=(dx<0?-1:1)*inverseTravel(dx,t);
	if(wall==0){
		int vy=(dy<0?-1:1)*inverseTravel(dy,t);
		if(vx*vx+vy*vy>640000)return {};
		return {vx,vy};
	}
	int sign=wall==1?-1:1,rail=wall==1?150:7850;
	double unfold=std::abs(b.y-rail)+1.25*std::abs(q.y-rail);
	if(unfold>trajectory.distance[800][t]+590)return {};
	int est=inverseTravel(unfold,t),limit=int(std::sqrt(double(640000-vx*vx)));
	int best=0;double miss=1e9;
	for(int diff:{-36,-16,0,14,28,45,65}) {
		int vy=std::clamp(est+diff,1,std::max(1,limit));
		if(trajectory.distance[vy][t]<=std::abs(b.y-rail))continue;
		double error=std::abs(railLanding(b.y,sign*vy,t)-q.y);
		if(error<miss){miss=error;best=vy;}
	}
	return miss<440 && vx*vx+best*best<=640000?Kick{vx,sign*best}:Kick{};
}
inline double preview(const Frame&,int,const Option&,int,Leaf&);
constexpr int NQ=80;
alignas(32) float studentW0[2560];
const int fixed_studentW0=expandRice(
">TEDlSEhgVz2Y9}a$3`3^-=qhzvv2z^XnmKX--7FU;9zY*Z-JsAM4))-`5Ofx+(OY3i_Li=H~rQuC&h(i{cgt1v<|aSn4f3>-Vl~(>#r5@Al2G`)Y$T8*xN2@tHmYyQy8;HLo;}z$}=EMq0Un6F~&sR/xcC|@;4P#)iduMOBo`Iho9g(kf=>g~GZW@Sr8;Vn2cuJX^!4HxcpRO/(Cz6oBFgkK0B;ZoGk*t2A9$bOBC5nw-N_&&o`oIYRFXIf;IH1m|sYTkLTLlElwWz=WLvvIM7$5^BgqiZloko$&|v(4%5a+J4Uj_HZJrYT@1Oj+s9Mf^RlFo`0^X-VN$Sslv;;>^uP/8p=OpaiOKke1&C%&h$No+-L<|-PXr~EBHhLY*||!)D7)Ja/Bej)}(rc;>@=|vp)B1*PwQs^en!l4/#&`|Z~hjygP5C2vTRJHZZ/ESvu3S;pek}Q0<7beZ)!#_247!Y<|Nl(ggJYxR*)xL}$^}</F$K|A%W7It;HIN&ywe+`DV%<gA8db9|IRa6q6B3ArM_DN1d}(SD|<7/Kdem95`}>g$);sz%!{3v}~26z}06Bm~>k2PHuyB(A_8Hy(XL!1jftFKcYbY|QKKYjb8b9=7Dd1)m4xe4Lh4`_p_BM/t==Vh;>{)p6lHB<R$Qb_j;%v~INOX*e=zaA<tdcrA>c2Z6#^F|Is2o*C58w;/QX&}8A@@!itw9uHWT{e1q*m-L>C!)@cc^}yY0#`S9E%ixlIyM5sE2<+>rEjQRy7lc6Z|)krWI/4>ERB{s$)<23t=F<frcm3>l{%Lx=b~XY+Q=}M^Wfhyymy!mw@g%tLMgXp-7iLMM`dBLdz*=8^0D=9}e|(#C^hRl^#q(11X;srf6s!2ZShnKkik<dus)e~otbfwpp`vzDV99ZsYoWPI%a9~=LysP/niI_o4s=Xx)YDLc(}j-e0F!s0YOzZC8Zes$JF_-42mr01R(#7ls;^r<QDZ&)GW_(hXJHCC+zbS`1#Yv7BabdKn80HTT|&Llb}PDhq}7@!Ju{/+H<USHQ0eu-^;NxJ545+84D>lFPb9H0cEG1L!1~3vD~T=-{OifykBmB1(=A|oQ)T;z#lA5J@(hl73tz%BgnVr7i-zaH{c8RtFrB}M0j01TVxPnjAQ3{fN273U`4vcU3~$l^hGKvY{7;T!8fzdGp({Ih@8If7DPb=%z7()&D{IV8eil@pH~5W8RSc>IpGsz!^H5;GpQznI8>k{n_V;V6i4vLUv(5*{v$2xV!{<<Yu429imSfRQXIfeBN~CzQFL!Z+P$H=6VLl$Bq<uJY#M^V1y+S3yF!1HQ1/qQ+5t~_1sdt5~s&y(7cGG~mSnall(u@aAdlR%4Vc~FLZW{FhAI3=NuoWbY!cs1C@XZ-K@5j9uP^(ut3%>`@7b!Ov{KHTAgXKQ6cVf3;8XX04+DE`kV>j`T|)n9qZD1JyegZ|/%{p@0rDqdAyEqr3ygi%uNq-ZtAJHB_Qt@;qh$uSLN`E$`hBJOv4)gFU$Xg~h|D<|>cr+fK39!|rZ}pC(sc%g4`yPSeW+>%!6)/SseLw6QzjPet7atpL|>qoFo<GM%3067x5>*VEr;PxnxbudpcV<-mmQb3<*%Ta3s70YZN^{B-6wWA$Em2O70aT5`N}XA3R^GegYPewjb-NHB}G5Z!`%wNe}Bn@sdR=/xZtJZbsjlFPKJ%I0Umx%Yrp|F!&XaTJkE+d)}GrlDeBoZsc0XUq@nPnZy^|lku/8d-T2qV2lNun|TfTd(+he{frY+eu2uM^H2(=!Fgw$RHyiX{0tNer^;8Lmq;;a%ej662}cmGxCk4&i}%ytNjUBlDQhT_|e7%)`7Iq1D<9k|!M{0jKiehf@|P|@aaFk`sr<Vz7`durNR9$eZKT-Z#4kz;-&A}$zFlK_y!Spp3Mnmt6suxTBTI{urn#gi<}v/ENog8UOeyiQ&-Y>=JA9!(D)%W)M+VqySpG~t6uX</yg99DEP@Ttwd+`(8YDwp92zGZ7@#lscx(B{TfhVm;#x(4aBTUrwI|)StU2|W>mKDt#;2fm!e}8;OfppO^B%1y$4fc=V+uz1of(BEPMR4pR%03X9)^%_D;JaoQ~@TGNOZ(Gk`8SFSb=+cpn2rx1ueu~7Wi7&3<xOd6)c@5`;gn(%v5(MCEs@O0R0W5XG9J^eEV>`lDm50^8<f3>0{=Tt%)BBH`(52Briozc6!w_fZ+wond`/PLI;jFdFmUY&3u<s>EA_98/oR0C~B%>INl&C~tH{qHvP#/z64%=Hz7B#+~SYCYy^aJgZZu}~X{wn4qAf9{d0Qj`Ztm(Pq9=Tn1c&G%I`_~j*-6}VoyhD7PrbcsaJj}9w;pFtOBj1FIG=JMOhAni^loLh5gQ5~hiJ3~@wdqk|TwWCRnL&5sX)fvGVfE/9OdUaRb2x*Lt;NOXmHKD@m;duDSj(4xlqzp`i2i%M@/K~xA7;*DNK1/9qJIYVivRU#sg%SkO8wcl)Cz1}o9$KQ&Bz;b!kS6s1DJdsGk(u(nJhoD7gD-{cU1a|Qjwy02bXkCa}Pid@yW~de81!}UzHJZxDwPLnH_eDrivrZrW7YFf)2HSXXqB)GyH4|`-CulQLEzQom_V72Oxu47*!EGDQn2DA<$%ZjYh9D>^!`cs0hY}9Ow+Yq9lGHIaeY#!}@;llh*8h9(wIOp2+U_60<rotsIqHF2QPHeL3IB><})`(KLReXkC6XnF3n64@AqbcK/b=w%TRHK2P}c1<+t8#703X1r2Ln__|8pSSs04MJ>%@<vHSZfYx^8mlR6w5l$p4_a$7G2P6-Obp7vP#Plffo0s}W4VsHwO_GN`-onTR|4TC`4}h!lZe/P*&WnuZOE3rK*d!l@f1cU&;ny^9huK;6^pCs_WnjnW7*SQNXgM<!;xrC|;x`R-P{=2-1+T3l&$f(EaZsNTYl|)sDODqg1X*@VL^Y54AC_$e;<-cTKC)z`G~{K|$C0+O(7$|v3^#6Y2pe#~zGjO&c5xtMB^fU>6m%jBm3_QIZ$#I0aZ4e@iH@jGlS/(-T=#MeGB{)c${/1)ym=uJ;/*3Hmsp/$Qo0)O1$c#3Tv-}_)Q6J~ft0t)P-JKvT^l/8^$_3FE<W1qItZ{@N{!F7>DNaKEWPF^$mRf*Tr4gb6UC`i%@}}9!E#J86I_c/D2y$w+z2Eas1Wfs-H(OPqRs6sX;+cMH!KVN(z>+c3%A9Myc@+U%l)PSr=9R99*5Atp0T%AJhXt{Y)/h-|u>h+U<pX#3;T~8$(P!ckEU5GXhDZXGa!PA=*oQfP_ODp%8(F%OdHYwo_8q-axBPNpr$rjNtZw)s(y%^ZYm1Ai1SrrbFb@DxB)%!0q1lzjrOOay!_igIKh3/G85to3rpVCLM_%@Oz~no%B1dr@DQ9eH-=Uk<}A=fLhO@$B7y1&3_|~Dr+_@Klt#CPOk9+WLIPixj-gb9hm0D$ccJyyo3PIQm)Sb$8sZ{7Bx(V>m}MrAedFX0+D6Yw7$cpq5+fb3m&i`FgH4)UFPo/cPue;zDHO/Ae`ql5a_&BzbF+&!6~%9^6BkI8DYl1Zq>7+aMORG&Ns4UBY8oG<e5zacKVeS(P%xCA<e/q8Rm#2w-6Vgj&q/j"
"-@*Px9bof6F!KDBFe*eOARsW#34sLK5uzL=F+%m8P8R4h@i9gH)QvVUZ`&a2N;`>upo51CBhx*2{n3*CQbZvo2g=V)Z-Kh30T%r22Yyfb60mAKAAmPv*e)tT/Kg4&5fV=<yglUH69BwON;Meuu_sD(ArU!m;hhxT(<cc#|h+jE{ev%DY8`xlsV=mYWf8cw>6YzoWUg=xcDrD-Ks|A>BSYeCxM3A0UyWH|d^GjH(Q{vO+GT;i<dIxjy<`8+>Ci-PA_7>7aAYD0Wj|2t6jDm7+MP4>C2FfAE*VCMqMXLpAxjm>7YS)F;mr91762EVlk!X(r-Zl#NPkNKn4O8eFY*H/)*aa&nIQ{yXI}dwESEf;Mi>8zE10)Dk)liUP-Y{RV@gryDYY+>{ylODPmcKH&16@KBCz)@T5Vo#u<*3nwZ=MOvPndTJ4ZR530Ivi$0JkE/maJ;{4A374&_Ztmmp}y!ss<d`ub<#MeHe6uz%}Tnw3ldI1M{yXXsubdUgtzRX(}VWE+#s-6Vp&*h%vEkQ)Vmb3DHkA3|7dk3~x>Ft/)+YR}epkB}477dVa=7=@HeK8Qb|Zfopk@r}^DgoW_5{mB$3}DP{acu4@N@J1d~Tu4vbbRGWiVRD_WoV3s3ht2PK-jBWzc0C8h;AtzrY>GG_e-qjL_feWJ>z&K1F4*anXBC4XEK+jP^Nmx_Dg}(/_oCqLo6gqBAItFK$M6ruf2bwTNwhEvUfINN!kt<ft3JeJh2noHl*2NvJTtX=m<r_XIqpW~6$f&AwDddSAQ<cGb@>zx#=~YblxasGETB>|Q<1;g23L)dG^O*/rb}}FWvj>P1iQsjm#kv{0m)KtoTpSh0r1q2NK!Pw-0eCKx<P+VR3%Kk;GK<3yuGIf~OlX{$UV87GoZBn4AEXKp7&n~%Ti`fE(K0;uDHj;6fKDDI9DUQk*mdSda3b3%!W3lh^js0H9+DzDaydo7C<B>s4rCyJGaO7D-Z{|M$aoFPP=/T&bH`W<XAAW32iPUfDyho;R^WgVhmtvwmlt>_B~IdqjiivKCo@W/cqI)_A=h$2<fyOS8Bw$|$|0rZMIe-56N}i4n-C2!m_s;PbZt^O6%<hr2~*g0uuXWo%J_T<J`n9j=T_FNlQ^^J&%s6krP3hDjdhL4g^h&CN~8WB9*7Xg<zsR`6pXMWG9DqASY(0&)Az!Mczm9uXcSH2}3SM2Id2Vdrz>t9gEqv&HEEY`QQ2osStMad;QL8#{t0t~E5e5XD<qvS3Xu(C@1qv06qg|Y8VZ<uq>6/c*ayWMNIDS^&<+X|<>%8KG*Bz{}E_O#yd>kP+9@7lE#hk(V}`IjK9j{e&4S%Je^tFkCKwt*oq!WCuQAQu$BuBjua`Bz`!My*|ot)TD;-ASw^M%MCiLl`e-fxk`wJDo5!4<PoWdi2E|y&--gw%<#(sz!-_}D9DFN*bb+#d&{Gnw2$urPUIX0Rjo03FI1+^bE+4x`2^o=A@`lrFOxtT*lt-ww-EEKpWL1~k=7M0WCvzisoGrYAbxJJ688eDvC>!a-l94)ccPcUJHs~wCYXxdE3JBmg($4fUPHoPCfVHVYohmos!)brumh>Fc#!!e5t>Ckxdai&Rvn&TxG&=>9gnDk)=@M3<XaO`xAlvv6mMPQK*o|7@M7uJ1*>}8X!o;`o5u%g4VVlx@t*w$q~v^sww)QS|$8E6hwgg<WUGU`Y<",studentW0,11,0x1p-13f);
alignas(32) float studentB0[32];
const int fixed_studentB0=expandRice(
"V;6)=F#FlynxK5<|8sa(IcY{fHDjn%#IJU=^4x/h^q}Sfe$&i+e*zY*R5{3DKPovRo^#`^B>|958C@JX",studentB0,13,0x1p-17f);
alignas(32) float studentW1[640];
const int fixed_studentW1=expandRice(
"Hrr3oW$A6jz2Vp5Nn<wHkwRNx98Tzkht%cfg1g3D32s_zcCKa@5^YG)SwZyLZ=|FBIM>db4LNKDt5P6yNUT<-l{IjzJI;D(A3#dth`ZSEZn9xdkH{^=B6O6@12IW)}C!q`UHCPwVaXH2y@A8uEEcE|<2ljAnS=+SAx|/sUBDEHq+GT5$~OQ{nCBFL8^7}7jzP*wa)h7Cu}HN^_bK^V|N7L$qN-uVKfN)SA(N7QHHNY}r2J!b)agsaoy=ZH{PitQX<Zu|4~2B0lN&q|iuHH`r;Cgn-jfKL+-T=I--kP#2M<#V|LFxm5cgsE6^X-`S3DNZQOM|lu{xU|MD;XXN#7%OwB#(5mZ=NQe>|+D{Oon41{7f`PdsJ#|P>Jk*xL/kUn=T>S#|YyVm07}Cb5Cf9E8gP6x5OuF`*~cQlQgE#DI8`<tcP0V^F7_lZJswrG/ii=Ve5BnQXoWAgDwsVn_<|15v0RJSMsB1rx!qQ~u~E&2brM=UqpzBL(7{Au^8&h2j;sWUrEg-C!2~2OI#pKgYgholbYS<lxRdIa)Cf+pAHVH|39}x1_$9Emd^Y_Vvo>6)n4^QG*mN%~z!mraHtx3S8Cj^H!u6t7SsP{Oo#mS0vfX{joNja3OG23t{3nasTSxrjJs7b^8%nArk39@T|e3+8VjLvTJ`M-ywuk>R0j$k~1l9&Cv1R;oBB8y|jD*BY+yFunr8*HKH+aFrD)5px>#p7NiiW;j3R=-xFt5!0AF-L5Gn&QR*2OpMZ{=*~^bCMIS&frMFp*4V61_!R8wY%z;c42phi*U7hMbx69tbiS@FiVWSB4C/bP9GQ~OD(5V$5$eBk7adpH#Mg8xUQS&J#)4*h;FbjI`6-xyjdDl;ohS*+1dmb<~z@zHMcGgZkc<}(TnXim2TBo<;^WP)k_&OS61*bR|d-0_<((&bjka|*Yrn$8}5p0UiPc*73qD3j(4=OcjwYrshi+T_t@0gRNV|=S%G{zleBK;#!*+|~>4<>>l#V`b3v1/L--(ssCH+vzIrvh%7%ZH_`-zm<2ErP1tVF+NSsSw(*7+D7;RtDOUbWj%W*cd`(0A%0bKt+12vpY(Em_7Fnk|X!r0<rm~8V1zlY8Z4ef~KUPF{uF668K3ZN1Py64wA1MG;@aD*}r@he1Z`)fxeia24$9{mvvTThqv+xS)ib<y|Il)o~0rWr_8W_09)OkeeLC`rQ~c~C3e{3z)5~8Y#~^bxhEUUmB7^BkbH#lMBJ>a+;_2+p8#AD`%SF>V|SUmV+74*JcDM*tRq_TG9mIO-r7nb{0C`E-nS1(`v)NdOv~+eqd/+QDy2g>o4hs2sqm9}D(8ry=w0qR^Z0kSG4pY+r;1aB|>6TQrI$nP!gI-6;nz!#v8lO1=6(X#K;g/Ik&MVJLYR)jI6w}AHzQ|LGEW<JIN%vmuO+$@VFjy#G2j6LNHB!mxi%`-LOCwvVmQE)N!)!+i79k7>0%EF7P&)gNP{E3%!DqghyVZp",studentW1,13,0x1p-14f);
alignas(32) float studentB1[20];
const int fixed_studentB1=expandRice(
"f%=P+idcNch#8F`Msjq~%fz3j=Cd=DQ_lcsW+Z-uOR(i~fVw$Q",studentB1,14,0x1p-17f);
alignas(32) float studentW2[20];
const int fixed_studentW2=expandRice(
"gP@=Pw%LVUeML$WNec+s5Z4qfmEB==HPnYv*XZB9!Had3A/c>L",studentW2,14,0x1p-14f);
alignas(32) float studentB2[1]={-0x1.22dfdep-5f};
inline double briefValue(const std::array<float,NQ>& f) {
	alignas(32) float a[32],b[20];
	std::copy_n(studentB0,32,a);
	for(int j=0;j<80;++j)for(int i=0;i<32;++i)a[i]+=f[j]*studentW0[j*32+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(studentB1,20,b);
	for(int j=0;j<32;++j)for(int i=0;i<20;++i)b[i]+=a[j]*studentW1[j*20+i];
	float z=studentB2[0];for(int i=0;i<20;++i)z+=studentW2[i]*std::max(0.f,b[i]);
	return 1.0000000*z;
}
inline std::array<float,NQ> briefFeatures(const Frame& s,const Path& path,int kicker,const Option& o,int rank,bool open) {
	std::array<float,NQ> f{};int at=0;
	for(int i=0;i<54;++i)f[at++]=o.f[i];
	auto put=[&](double x){f[at++]=float(clip(x,-4.,4.));};
	const auto& p=o.pass;int k=std::clamp(p.t,1,32),who=std::max(0,p.who);
	V q=p.q,c=path.center[who][k];double side=p.k.y<0?-1.:1.;
	put(o.score/3.);put(o.prior/4.);put(rank/8.);put(open);put(who==kicker);
	V own=q+unit(c-q)*472.;
	int near=sq(path.center[2][k]-own)<=sq(path.center[3][k]-own)?2:3;
	V arun=limited((own-c)*(1./tab.act[k]),40.);
	double early=1600.,likely=1800.,last=1800.;
	for(int n=1;n<=k;++n){
		if(n>4 && n<k-1 && n%3)continue;
		V a=path.center[who][n]+arun*tab.act[n];
		for(int j=2;j<4;++j){
			V d=a-path.center[j][n];
			double gap=norm(d)-tab.radius[n]-600.;
			if(n<=6)early=std::min(early,gap);
			last=std::min(last,gap);
			likely=std::min(likely,norm(d-s.acc[j-2]*std::min(tab.act[n],.35*tab.act[n]+6.))-600.-.24*tab.radius[std::max(0,n-2)]);
		}
	}
	put(early/650.);put(likely/650.);put(last/650.);
	V mates=path.center[1-who][k];V goal={12250.,4000.};
	for(int m=0;m<2;++m) {
		V d[2];double g[3]={3200.,3200.,3200.};
		for(int j=0;j<2;++j){
			int i=j+2;V dest;
			if(i==near)dest=m?own:q;
			else dest={m?11490.:11020.,clip(4000.+(q.y-4000.)*(m?.24:.47),2730.,5270.)};
			V u=path.center[i][k];V a=limited((dest-u)*(1./tab.act[k]),40.);
			d[j]=u+a*tab.act[k];
			V vel=s.p[i].v*(1.-.1*tab.drift[k])+a*(.9*tab.drift[k]);
			for(int z=0;z<3;++z) {
				V ray=V{goal.x,4000.+side*(z-1)*970.}-q;V off=d[j]-q;
				double l=norm(ray),t=clip((off.x*ray.x+off.y*ray.y)/std::max(1.,l*l),0.,1.);
				double clock=t*l/705.;int k2=std::clamp(int(clock+.5),0,20);
				g[z]=std::min(g[z],norm(off+vel*tab.drift[k2]-ray*t)-495.-tab.radius[k2]);
			}
		}
		put(g[0]/650.);put(g[1]/650.);put(g[2]/650.);put((norm(d[0]-d[1])-1300.)/1400.);
		put((std::min(norm(d[0]-q),norm(d[1]-q))-500.)/1050.);
	}
	put((mates.x-q.x)/2750.);put(side*(mates.y-q.y)/2400.);
	put((c.x-q.x)/1750.);put(side*(c.y-q.y)/1750.);
	put(arun.x/40.);put(side*arun.y/40.);
	put(std::min(q.y,8000.-q.y)/2400.);put((q.x-s.b.x)/2800.);
	return f;
}
constexpr int NA=64;
using AdmitRow=std::array<float,NA>;
alignas(32) float updatedAdmitW0[2304];
const int fixed_updatedAdmitW0=expandRice(
"&F~x!&3uoIz1NC*n%PJnxONcemp^%R@H5&N-/4yDp#Go@y#/GgiFd<z<};S;<|}WFEz$R1PM=r-0Kc#9;*QHDUU>WM3L$ScwNZpuQtf~q+R!VE-e&810=ehtRO>TL8(Q3GM#;&&*i;x{-N+g_OuhJf9;&;~3R6yUM@^7c-AcLmX&*0^eEO8;@b_cn=tH%DK#KEry2aNc+lgbZXS9q;iNilMkT-cRJDtVoh70v^Qny;QR~dDXoLvRk!~MZG^6RB#^&j`/GFIdKO1$u#z-|v^#-aSG*fY(>zxzYj=Ewn+X#c~zIii8y&8XD{hl1I/Yi}yO2_k6c%r5;zb/bKyCHUNTjj+YHHzvc08TN=o7d~jShTr+g-*;01AvlKHePMg~F}XrP}BK60hI/3jNMQ)VVxZ{BHsre#b#in+bfU}JO4AFiRIA&cMLHRU{&q&VfEpD2_m4t+N7*MOt}Pp<GcsjuiW&vKdhirC;-hLD9-Irs;#@v%_eR5+GF0`Gf*$d3uXS`>gqS06gQLC2BuSoYE-_4eYn-/!mv}U0GSH0<fkZB<K87d2_GKD{uuCGtMpJQ=H6GspgYozkwGc)v`$<lGJXNanOZ(Gitn9lO1!!/yvOg5B8IJrtZTOzmL>j#inhJ#gt=ZyI^Fpt^It%Dn*7/x2VlQOqg_3YxaIhSv3>Q7+_UObt|LOrsg$4pf=x&(46JSWU!`d@/*X7nBYscyd%eBN^5vq^obyAEjNCgmt}CV2aG3{mVhhKv{L|n_x=pCL><XDv7P{>N/R&BOSy$AYBs}MuBnzM$2Hal0X*`FJlONh7gz&nI%PWt0Dcy@dX#nBaslfv&_zGzhql#wpkBR9MxyW^JO`gL}2b>72^vE81nXfCvNS#k(L;lV>*<lJQ6*C@_w-O^g`SB5-%GP6k+&H4WdtQO_U5d<1+2WHL}&FS71h#ay7Ex+eqg4{1IjsgTVpuJK|4X#4gd*TtxJjW>~gG/Ipiol$5e)g|Hhk342FWQhZO/AXiXPDV/DR}sJmJ-PMdAu=)jpqO@EkmIV>`P+<<2Tiu|zBE=9<aGI6oRi242gy|$J9;^&)J_*Y/e5Y04LBpWNjwN6{mh/P6^Wf0;g(=%Dl9k2!G(=}2wMo-F9}`A4gTH6snOuJ|iX`>q*mD(CU{-FM`+TZw!7f^^P2qV/DyY;sK09tWLLs%gB}rm7Ah=RtTm~XP|`1xB9tq7MuR<*lt&JpP/Ng-U7^~CRA&+(|o4uLz)TWlJL{XomI1!jpYqh*Bh!p1#l`uRH<G;$t}{thu3^F3f^V|_/PG5Tzt+De7ui5e0-I|#6&tgY8)~h|KTJg4b(WB%veKyKYf5$bQ-0EJX$q5`d-YBCH5ZTOwlz7>@R>h5py>1%ez3)ym@&C6%~~!=sq{JrjEjGb77/;h4wm8;ZeT6UtzS(9GpYRq&{T<^x{bO2p|G>{Smygcg(ToC5/K-#8FgS)xZmL95YZH_&E}T2TJH_>~1Xd-jB`1OA(vl%B`2q{;EDIorS*n+^ij!%7fnK<=FG~kM^Fm;sIZuCdYaRUNaj&Y`#`ME9W}pWO&`4+{G_tNPrvaecLHOE^&@@YgMXN=V##$k^GiW_39H)@DhcIBg5n&!0+xAahGwYN#OXR)9MH-G;u6#ScOfukm-f3xPVyG@Y2!xSlvqzd=z4E3WXJPXb~uEWoxX{rF|FNblJNR!41;p=VVd1HT=LhA7M!u=G7C<=<1+osrP&j_+9N@7M-1E$=^t%1%Acf1RO9{doL1s%/;^Utb~fIpKIHzc0#8HPjM^e#k^ia|;P071Gu<cwr6jWuXyT>=}m^GRs7$vI<1QEsN!jbi!+BZ-BIwu+8<h~wOqU/$S|fQO3PEoOP)cQS4Mt|Rejda`/8B@FUrS}t1*}VKX(Lj5kSxhp>y4-Gtd~P$>6=1$|&y11<X4hL`D`ti0;PK2psl7Eq<7+t(X0bu*df8e~uOj)QNTuk{mp<I40sN8n_6PX>8&C;OU%$L#=!MAMQo-|Ck//&zls2|HDIu24SM=)t`pI!o~@j*@asa9vi{%b1|IhzMqpW7oWh>Z%z0fZteYfldA>rng1!J06${C|AZQ1U&MX@(RuKdfBJBK4S24q<Nx-Zbf5i~+Sd5mc^RDaZ|Q31G4)W|FR4m(5A>6mlbQ3V+t6cLEj>uT*_)C3>)(iG(yWZ$kE~=CN&W_q5PK~dqXLF6R1UHdZLLlZI8@`>M+*gaXZA>LA!wm$hueMF9@Y+tM-$e&u&|C9u16O4#zi!oSCLY$oU6aQYZI1/UQd3u;y>UN`;vM(7dS+X@Rfrv0C7k3ObY2Ni_kl{SPhHwOD&{b96_@aayXGT3Ngl7qYiZ*W;%<&g&LAA2e{RHq4GHp*dj;3lQQ&vqU$8KS|fh2*`MkA@cV4aq%N/*cFe0A{<xK%l<OH{{4|Io!B%TBW2rKn4QCpu9XEy6K=Nm!|Y_>T(!V1V1)fvP7R^dwr*lTG8OUdb`Fd^zJR7Y/YCNA2$s`)`FjrXX$1)t`MS*k|eeb}H=PE4ztn/l+j#n26HaYx@)ODwgDo`~;Km~EOC65Ks>G+dO10T<3PM=n{Z!jbE1fOJ/v6#E9Fb$XhBePb(fP1SRFCgXm`NMr&m14dY-l1&EBOX19e4*+cvY002w3N|)*GJ+>qG3t}b8$m*V#Uizxj^0Fs7VyTFP^7j)I*Z|FTeRftYxH<;u*Wbx@yR<lmqG-*sXk20aVNUG/bSU;K=dCAYaM=R4}&$w21t2U#{Q%<-~xkXEW7XXw(@Ll}%o$_4JU&Fm<|ocGS_WqD>40=0Dikt}mn<rD0&$cg)MaITXU`WF9d)+GZ_%kF_`K=QW-`ogW|%ypWw-GiCN7P}Gz{3y=><b#h3~a~BOdzp(!)9+0{Xs1TSw(m!UQ^hUr@vPaV4(N(Jom/#s%A1qEiJ*Sr%Z`qxDn`@o^}5#``G9mXmpEBkfOlf#jc)a(+|J_bd&e=YX(6<Au)w)GAx`u5luB+UBUGe>VLXbi5=0#iczwnY%!q(VBet&LIXpYbDC!GcQ(7c#D1*WPxe->h{aL|gd%vCV2C}O^&*0Ti&OMj{7mX`aA7aEbQLs;c;#>Trn238WT>Qa<8N5~4q-1t&fLz;A6tShP_Qu$q1qmlg;s&cE91T|CU873TE`/ftyI+9}M$nnfPBpDW<K@^yt!d=%PQJd-3PE1``0^wLvm3!uHgRd!csm(;i|oJmBJ@r|/2VRjA2T3mf;Uwfe$nk;fKzN@ybB-<t{2nM9Oq8)wyths&fzTCU@+|Kyr_(hw;BdpLA;tfstSU<9j)lpl9jUfw5SIaf9i}YqST)VVH906A`eXtq@cEl*TUJPTVrk1srND%;9VgVL^y>W4#ujtF6c9;YM6oxmMaY/HEn_%UyU<ZppKBh`WS5$1<9Q8yHGA;^0$o!M;Nj~l$IG~v&l^;C33bd(|gU#fG!3n=Y|4n#GlV=HeqO4S>u{Rq0^AvBcX@b47l;>Tg*rPI;#_@&#Kh<~h(%M2T~DM$#N{|{ht=^K)>2H{c!g5JLCwi9<=huR&p*9jH2PZcS38/<c>z<bnj-4QW~&)Gc*sK<QFx^RHb(S*0H^3*ZCR&UOb@4_oW#^AJUn7#&a1lZxAunFRk4&"
"ynS%)TeDN|H6EG|#g/3V}C@y/0NqWE*w%SObGy#)ki{b=P+J*Ci7#7KZuyP16mu;U/euX$&k;OCuhV}H8sJ#F@HaZBBh@_A^r)awpCxdo}hYFU_e1Z3x*dEiy@L)~SS7GpCnnDWze8yq&tUFF|II_Mg3K5VZ#WafW<rckE#m!(e2CQv4aRsWW5OnlgGY;sLYLnKIOmVy{S!mEx^$!CanVwgMlO8&Z;7iWScY5OB!`HocfwnHP%5m<GYw/u*`wCBJgd+iYESNyHVjhuArjdoyQ&ZpJu=|_$DT!@(*cIzE>5|bFn&zDMolRpp{)jg;73K*)(h){p{l&`g5v~EA*ktoTN@Ra&^M4OME!>4pDp/a5v7>_C{BPq~0R&142#^+}SSP>}YgJvzmPO^eibD#hO0H&-6@AU|gP/$/gieoreS7oH8^3GmbPWHPB026O-Qnli<fQC!ma+FVV|&I;B0bE&8|DUpj6MWj$$zS5TOzxI_P%8VQfYbsg=4x>Lpw6aFyR~0YU{#<U2!Dye&yxZZOfCZ=hKaTv)y;Z%WMb_c<vgW!I_hkuRMU=2s^^o-ZL)E6)`QS4NHKzHRy$XBxC37hIAJ^p+4{FuwW^8#(`WFgN^gk=k!j@!aseHv{`I<vNTJ|3S^XQ>UspecRrFlaP|Um--!l+zSBCnA%sw}nUF(09~V`4L5/rl;F4lRUYD1XT5@NKF%!{rEmsIj`b;B*bk$0Q)L1het}Ms}wJ{t*yu7l=`3PWiw*s3R#IoiNbdm~uHaNBe>vyQN{EU/m(1TCb&0<(x7f}bQ*FYJWZJN@4$6_GhMzy-bM{mn+AH+)il<D>6G(I1(&VqPwc3JBAt^BV^tQiX(tXT>3cgE~0Z<^Io{8#4P;(l|(E5jjm9&PUEOCjkpbg^;9z#a2gorF#/b2g4ftyomtycJ;HjK)!VE<gQM^t4~Ra6g7E@-MrG_W|%q@kjiJ>*co_MMckR7tbB99bb^GYTVDewN0Y@v+ya2Y974@5*dPL5+ga2m3A7nW^Ny{FmpV-HXh@P^x+6i3xH+VZwn7f|WVP@87@4g%o2bxwM})sbT<@=XkF#BdYVtk*t`^$%JQ<w(C|>5Qh}ga@|8sYbNM5nJ4r#u>gWK~k%XR{yV92T87RgXm#;zlwl5pbKr@FtrGLdNgmur$-g5|n2VY<tZ5KRec#Oobng(E=bv140pfXEfjE/eP<b66Mt(o)_>`iL`#ttx0^Q_!)Xc|ve<Ec%J!jqQD=TPgOHEWJy`^HP=+X(K(q$=l5>Gy>3@sWWKbz$DBd<KUJZ4_)iBhx-s)V~-_qvhONTad*IHK10bIHp8/DQDTup$S$PAir{2_$=TOg<7ooEYM8DVacG666brvoI//dFw#*wBefKimw6GyALNACJv3<dWBV2`BCF}5SJTOlPZm)fbWzn/J+=_(Ai4*v7Ga5XA!uZwAm/o9{x)bN;<~DD%JSJy}F<`zvKPU|k7|dHMKgYD2olM@JhOG&#g7LV_d1D^60Byfyp~amxW*u^&eW!gH)w6j+m;b);RBpd*s}vU",updatedAdmitW0,12,0x1p-14f);
alignas(32) float updatedAdmitB0[36];
const int fixed_updatedAdmitB0=expandRice(
"r-1_jfl<2r4&QQxxE)6CM2}z@g^Nu6^dXxAW}ZH/f<WL;bm#bnHW}W8_)E)xGw$Z+u^~}_drDp0Sv!lV1NglIqVfIlSO5S3",updatedAdmitB0,14,0x1p-18f);
alignas(32) float updatedAdmitW1[720];
const int fixed_updatedAdmitW1=expandRice(
"*S5e{fcZ{UYonm4PPFS|0HMBg1s_FTOAuX+h&<r@ee-C_3(Aqjbeqp%I*3>)2&WZD*A/VPN{EzOMO^o(0p+g}0BJ^}BoS+!aoL1Xb3M+%8P~w5@FjNmHRV*7yhl7WAA>!PEso7Ay|QPp*x%p~mw#=f^o!NElD={8__+NjyH|N`Kq^kikUL/HS%VwGtCf)#wn;3mxMjqt!z+v_pzc9))ko&=EP;>VXpPq$i%c76EujPbM3KU&RQ7F!dsUK3u_kEe!1GXphm{K=xe<AvDld$*|qrPx46;q2Oqm8@Qo-0=;;=0qe+e8h7O5+J!5z|Kq94ZxbZVI$ry_CEXslR8{SNjTDDnkLmnq1K$sy1n}7*ndq&1u1o<0)Ffnt}})GGDSc1N+RhX5m@vDc-}{=&vXY&-gUbGE^CcBY{+bJ^urW~hxSx=sc~ER|8CB1%}6$CLti3&xl=u8!M@l7{*fA_K6O1|K+Um/^}k>d#v~#May#H}BU{H`-qnF(17ALwz|5f7M^*6$yCx>}8e6CavJk&p|Jbo$l!itrKpXPykBaB_6SE_elnZ33>>C3RPgsKxcuHNhx>w5}>AbIPo#X>fM%t#yiM}1ls6Wi/lj31^z^RU/Yj$A;N#BJi;T#JhEFA3CO~gQ9VrH|/V<YoN%/@UQ*2ee!ZORrf0;3kPL3Y&8^_~Qi+u^xq9V{pz$fjmkT!vZ63cJBl{QMaj6om7J2drA#Er4Gu1$#go-+Q*gBw=eX2KpOTH@#HIn*Y@OvtyIbE1Iv{g~BAc0rNWwj-(c1f/g4Ey;eF9AY^o0m2!A+jd21!cXGf{ogaYiHc>Dw_5ZZznJwaSwH+3DbB_pCq)fM-pSs3}(@O<`1upTKoH=_kFo/xed7Ax)owIF|>1wjslgj#jbO=y+V4qtWUf#<4PHDuv>CW^jKu974(6K%!i-Olb(/&8&AFIjKX0v@`TDZyk=u;KbF!lQ7;ACyR!)az%X)Xxf1ejL}#%L81|uEDmZgGig+M^Pf47Nmx-`K_uCD>vI=WRX2>Uh;<15Y7h*;G2/PD(G>@4sQly8%>IIU9-9TP}ozsU|X%j@p>bFfmHigYXdZY`J3}0c}Qu`%TEyoTilnGtoTRXSIQE/=/r((VaKZ75gatjH#aOt=)Wm;N_>x~)Fnx!fKlt`U63#C*-j&x{>3eOwMa(9ya!4)35upt}E$mzCDsaPaC2KAx*Jw+d(vzDqNrU}8JElH_G!l}t}xDIU#vEa=>xfN_&5csMeeoCJ;tF|/Y7CcD`yV-@v!)4&s0!R>0kGThm8wCrbKrwvr3fi(uC7LZ;<NZt%5n*ljhdH4;z{N8H|@+-)u&{035i`8Aq}*p>MY#|_{XGU`Zys~<Vgo})974@AvmW+eR&=YjUrlV1#N4zmy#bgs_}Nd8!U~|a-|Y<+*Q^;VTL4qn5OJq}^/@Xa7HI>AF%Dk~I8Pi4=S;48rTlkj2>eEOmWisRy6A8lRO*xzAayXo;=q|bo0IdcdtTZH6mtVe5BL@iNRUXXsZt3z<984^DojY`n3Bc=w9V;6@-87sI5o1GO*%9lvrD78&=PSk3dnQ{7P/GC+%b4eJmSLBWaP}Rj>H!LSTrq<>3!BS>yfA|8UoD1tqX{z-6tV}ubA3sT/+zJZF2oe_@^&MjI>Ho||O${ZpfnWf0}hG=e1RKC@L>)",updatedAdmitW1,13,0x1p-14f);
alignas(32) float updatedAdmitB1[20];
const int fixed_updatedAdmitB1=expandRice(
"_pplB+a+6d4/aaX@Z(opx#/*`>us~vx1DuHf8(dgqS1<Xug~5&",updatedAdmitB1,13,0x1p-16f);
alignas(32) float updatedAdmitW2[20];
const int fixed_updatedAdmitW2=expandRice(
"*sR;@XeTN6DXFLnu=0_X(v$hAdb-T9@TMxlRWscY{x|uQ*jdSNpa1|>",updatedAdmitW2,14,0x1p-14f);
alignas(32) float updatedAdmitB2[1]={0x1.255a12p-4f};
inline double calibratedAdmission(const AdmitRow& f) {
	alignas(32) float a[36],b[20];
	std::copy_n(updatedAdmitB0,36,a);
	for(int j=0;j<64;++j)for(int i=0;i<36;++i)a[i]+=f[j]*updatedAdmitW0[j*36+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(updatedAdmitB1,20,b);
	for(int j=0;j<36;++j)for(int i=0;i<20;++i)b[i]+=a[j]*updatedAdmitW1[j*20+i];
	float z=updatedAdmitB2[0];for(int i=0;i<20;++i)z+=updatedAdmitW2[i]*std::max(0.f,b[i]);
	return 1.0000000*z;
}
inline AdmitRow admissionFeatures(const Frame& s,const Path& path,const Option& o,int who,bool first) {
	AdmitRow f{};std::copy(o.f.begin(),o.f.end(),f.begin());int n=NF;
	auto put=[&](double v){f[n++]=float(clip(v,-4.,4.));};
	int k=std::clamp(o.pass.t,1,33),r=std::max(0,o.pass.who);V q=o.pass.q;
	put(s.adaptive);put(first);put(o.pass.k.y*(q.y-s.b.y)<0.);put(r==who);
	Ball b={int(q.x),int(q.y),0,0};auto v=o.pass.k;
	b.vx=(v.x<0?-1:1)*trajectory.velocity[std::abs(v.x)][k];
	int ay=std::abs(v.y),sign=v.y<0?-1:1,room=sign<0?s.b.y-150:7850-s.b.y;
	b.vy=sign*trajectory.velocity[ay][k];
	if(trajectory.distance[ay][k]>room){
		int hit=int(std::upper_bound(trajectory.distance[ay]+1,trajectory.distance[ay]+k+1,room)-trajectory.distance[ay]);
		int after=(trajectory.velocity[ay][hit-1]*4/5)*97/100;
		b.vy=-sign*trajectory.velocity[after][k-hit];
	}
	for(int z=0;z<3;++z){if(z)advance(b);V c=path.center[r][k+z],to=b.pos()-c;
		V land=c+limited(to,.82*tab.radius[k+z]);land.x=clip(land.x,360,11600);land.y=clip(land.y,1100,6900);
		put((500.-norm(land-b.pos()))/610.);}
	V diff=q-path.center[r][k],d=unit(diff);
	put(d.x);put(d.y*(v.y<0?-1.:1.));put((tab.radius[k]+455.-norm(diff))/610.);
	return f;
}
inline ContinuationRow continuationFeatures(const Frame& s,const Path& path,const Option& o,int kicker) {
	ContinuationRow f{};std::copy(o.post.begin(),o.post.end(),f.begin());int n=NS;
	auto put=[&](double x){f[n++]=float(clip(x,-4.,4.));};
	int r=std::clamp(o.pass.who,0,1),t=std::clamp(o.pass.t,1,32);
	V q=o.pass.q,k={double(o.pass.k.x),double(o.pass.k.y)};
	double sign=k.y>0?1.:(k.y<0?-1.:(q.y>s.b.y?1.:-1.));
	V along=unit(q-s.b.pos());if(sq(along)<.01)along={1.,0.};
	auto dot=[](V a,V b){return a.x*b.x+a.y*b.y;};
	int first=sq(q-path.center[2][t])<sq(q-path.center[3][t])?2:3;
	for(int i:{first,5-first}) {
		V diff=q-path.center[i][t],rad=unit(diff);const auto& p=s.p[i];auto a=s.acc[i-2];
		put((norm(diff)-tab.radius[t]-500.)/800.);
		put(dot(p.v,rad)/350.);put(dot(a,rad)/40.);
		put(sign*(p.v.y*rad.x-p.v.x*rad.y)/330.);
		put(dot(p.v,along)/340.);put(dot(a,along)/40.);
		V in3=p.p+p.v*tab.drift[3]+a*tab.act[3];
		V coast=in3+(p.v*.729+a*2.439)*tab.drift[std::max(0,t-3)];
		put((norm(q-coast)-tab.radius[std::max(0,t-3)]-500.)/850.);
		put(dot(rad,unit(s.p[r].p-p.p)));put(p.cd/5.);
	}
	V rec=path.center[r][t];put((norm(q-rec)-tab.radius[t]-465.)/600.);
	put(norm(path.center[1-r][std::min(12,t)]-q)/3100.);put(s.adaptive);
	put(s.age/30.);put(r==kicker);put(std::abs(k.y)/750.);
	return f;
}
inline HazardRow boundaryFeatures(const Frame& s,const Path& path,const Option& option,int kicker) {
	HazardRow f{};int i=0;auto put=[&](double v){f[i++]=float(clip(v,-4.,4.));};
	const auto& p=option.pass;int r=std::clamp(p.who,0,1),t=std::clamp(p.t,1,34);
	for(int j:{0,1,2,4,5,6,7,11,12,13,15,17,22,24,25,52})put(option.f[j]);
	put(option.neutralEnd<0);put(option.neutralEnd>0);put((option.endTick-t)/19.);
	put((s.b.x-8000.)/2600.);put(std::abs(s.b.y-4000.)/2700.);
	put(p.k.x/790.);put(std::abs(p.k.y)/790.);put((p.q.x-s.b.x)/2600.);
	put((std::min(p.q.y,8000.-p.q.y)-1300.)/1800.);put((11630.-p.q.x)/2900.);
	put(p.full/780.);put(p.lag/780.);put(t/21.);put(r==kicker);put(s.adaptive);put(s.age/30.);
	V target=p.q;int sign=p.k.y<0?-1:1;const auto& recipient=s.p[r];
	V ray=unit(p.q-path.center[r][t]);put(ray.x);put(sign*ray.y);put(recipient.v.x/340.);put(sign*recipient.v.y/340.);
	put((tab.radius[t]+465.-norm(p.q-path.center[r][t]))/450.);
	put((norm(p.q-path.center[1-r][t])-tab.radius[t]-480.)/1700.);
	int close=sq(p.q-path.center[2][t])<=sq(p.q-path.center[3][t])?2:3;
	for(int j:{close,5-close}){V v=p.q-path.center[j][t];put((norm(v)-tab.radius[t]-500.)/800.);
	   put(s.p[j].v.x/340.);put(sign*s.p[j].v.y/340.);put((v.x*ray.x+v.y*ray.y)/1400.);}
	put(option.post[24]);put(option.post[40]);
	return f;
}
inline V corridor(const Player& p,V a);
inline double returningBallRisk(const Frame& s,const Path& path,const Pass& pass,int kicker) {
	if(std::min(s.b.y,8000-s.b.y)>2100 || std::abs(pass.k.y)<360 || pass.t<3)return 0.;
	Ball free=s.b;free.vx=pass.k.x;free.vy=pass.k.y;
	int horizon=std::min(5,pass.t);bool bounced=false,close=false;
	Ball before[6];V raw[6];
	for(int t=1;t<=horizon;++t) {
		before[t]=free;raw[t]={double(free.x+free.vx),double(free.y+free.vy)};
		if(bounced && norm(raw[t]-path.center[kicker][t])<tab.radius[t]+451.)close=true;
		if(advance(free)!=0){horizon=t-1;break;}
		bounced|=before[t].vy*free.vy<0;
	}
	if(!close)return 0.;
	int harmful=0,tests=0;
	for(int q=0;q<9;++q) {
		V direction=q==8?V{}:tab.dir[q*16]*40.;
		Player p=s.p[kicker];bool rebound=false;
		for(int t=1;t<=horizon;++t) {
			V a=roundedAccel(corridor(p,direction)),v=p.v+a;
			p.p=p.p+v;p.v={double(int(v.x)*9/10),double(int(v.y)*9/10)};
			V delta=raw[t]-p.p;int d2=int(sq(delta));
			if(rebound && d2<450*450) {
				int dx=int(delta.x),dy=int(delta.y);if(!d2){dx=0;dy=1;d2=1;}
				int d=int(std::sqrt(double(d2))),pen=451-d;
				int vx=before[t].vx,vy=before[t].vy;
				long long dot=(vx-int(v.x))*dx+(vy-int(v.y))*dy;
				if(dot<0){vx-=int(3*dot*dx/(2LL*d2));vy-=int(3*dot*dy/(2LL*d2));}
				Ball after{int(raw[t].x)+pen*dx/d,int(raw[t].y)+pen*dy/d,vx*97/100,vy*97/100};
				for(int k=1;k<=18;++k) {
					int end=advance(after);if(end){harmful+=end<0;break;}
				}
				break;
			}
			if(t<horizon)rebound|=before[t].vy*before[t+1].vy<0;
		}
		++tests;
	}
	return harmful/double(tests);
}
inline Option spareRoute(const Frame& s,const Path& path,int kicker,const Shot& shot,bool canWait) {
	Option out;double best=-1e20;
	if(shot.t && shot.guaranteed> -130. && shot.reactive> -45.) {
		best=.008*shot.guaranteed+.0025*shot.reactive+.65-.035*shot.t;
		out.kind=1;out.pass={shot.k,kicker,shot.t,{12200.,4000.},best,shot.guaranteed,shot.reactive};
	}
	for(int speed:{800,420,205})for(int j=0;j<32;++j) {
		auto dir=tab.dir[j*4];if(dir.x<(s.b.x>9200?-.45:-.02))continue;
		Kick v=impulse(dir,speed);if(!feasibleRelease(s,v))continue;
		Ball b=s.b;b.vx=v.x;b.vy=v.y;
		double worst=3500.,lag=3500.;int obtained=0;
		for(int k=1;k<=24;++k) {
			V raw={double(b.x+b.vx),double(b.y+b.vy)};int ended=advance(b);if(ended)break;
			if(k==1 && (norm(raw-path.center[0][1])<425. || norm(raw-path.center[1][1])<425.))break;
			enemyGaps(s,path,b.pos(),k,false,worst,lag);if(lag< -620.)break;
			for(int i=0;i<2;++i) {
				if((obtained&(1<<i)) || k<(i==kicker?6:s.p[i].cd))continue;
				V q=b.pos();if(q.y<1000 || q.y>7000 || q.x>11610)continue;
				if(norm(q-path.center[i][k])>tab.radius[k]+452.)continue;
				obtained|=1<<i;double side=std::min(q.y,8000.-q.y);
				double merit=.0032*clip(worst,-950.,700.)+.003*std::min(0.,worst)+.0015*clip(lag,-740.,500.)
					+.0009*(q.x-s.b.x)-.102*k+.27*(i!=kicker)-.0017*std::max(0.,1500.-side);
				merit+=.65*laneProjection(s,i,q,k)+.0021*std::min(0.,runnerGap(s,path,i,q,k));
				if(merit>best){best=merit;out.kind=0;out.pass={v,i,k,q,merit,worst,lag};}
			}
			if(obtained==3)break;
		}
	}
	if(canWait && best<-.6 && std::min(norm(s.p[2].p-s.b.pos()),norm(s.p[3].p-s.b.pos()))>1130.) {
		out.kind=2;out.pass={{0,0},kicker,2,s.b.pos(),0.,0.,0.};
	}
	return out;
}
using EscapeRow=std::array<float,34>;
inline EscapeRow escapeState(const Frame& s,const Option& o,const Option& before,int k){
	EscapeRow f{};int n=0;auto put=[&](double v){f[n++]=float(clip(v,-4.,4.));};
	put(s.age/32.);put(s.exchanges/5.);put(s.stagnant/3.);put((s.b.x-7500.)/2400.);put(std::abs(s.b.y-4000.)/2250.);
	put((s.peak-s.b.x)/1500.);put(s.adaptive);put(o.kind);put(o.pass.who==k);put(before.pass.who==k);
	put((o.pass.q.x-s.b.x)/1800.);put((o.pass.q.x-before.pass.q.x)/1500.);put(std::abs(o.pass.q.y-4000.)/2200.);
	put(o.pass.t/16.);put((o.pass.t-before.pass.t)/7.);put((o.earliest-before.earliest)/9.);
	put(o.pass.full/550.);put(before.pass.full/550.);put(o.pass.lag/550.);put(before.pass.lag/550.);
	put(o.duelRank-before.duelRank);put(o.neutralEnd);put((o.endTick-o.pass.t)/17.);put(o.normalMerit-before.normalMerit);
	put(o.responseMerit-before.responseMerit);put(o.score-before.score);put(o.proposal-before.proposal);
	for(int j=2;j<4;++j){auto p=s.p[j];put((p.p.x-s.b.x)/1800.);put(std::abs(p.p.y-s.b.y)/1900.);put(p.v.x/340.);}
	put(s.left<50);return f;
}
alignas(32) float exitW0[408];
const int init_exitW0=decodeByte("+PMJDBZW1PQMwwkuQhPDJg44nhr65gcfITcdYBcS6ynu1CctWwYvd+WqOHPU8xzuCRBT9wr4FQn38wgBCr/x9egaHfQy9wzTBNX/9eDEDC3rEt0j/RACJuj+6tkE9f8Y2+TGAe/0CeAcMfkKkPKwrPra6fwb7AYqFxAmMh78L/n+N/s7JKmoJOMcB8k80MvX7Ny5EvtEKw/pERFEDhkvS+kAJWLN7kQfBf48E84GwhsyFPLzTQuEHVZVB+0Y6ulq9isNYMYbBPDz+TAEGlUmEQ4kCAIlFP4n9SztQ/ct8UMQ+yne8+MyCQfZCBwEkfLzDtDoJM376fcNAvAKG97jKfw09dcWFMfkHxgYAi/PChHX8xwuvfwl6dfaCQEa7vgSFBU5+TG/AvUk/fYb1g0IG+eY9iv69PPB/Qly0gwP7ewS4CYUEAQBNdvmzyL7HB4bJfwP9AUK9v/PzSjmCQsSPO8b1dr7vgwoGBU4LxLItPAX/wQnG/gm8+/wChm99vkh2tzHmxkB3wML1fzdu8ftCuDnPrvjBrcZ",exitW0,6.0229609090e-03f);
alignas(32) float exitB0[12];
const int init_exitB0=decodeByte("fCB5Tvzw70/p2DBT",exitB0,2.0533848193e-03f);
alignas(32) float exitW1[96];
const int init_exitW1=decodeByte("+A72UsvsXyAC1rkOCNNDNRYq/RvQDVcA6TXAAu//G+QCQBEGx/3U3DLa9+H29LlKSYQQ/htG1xJfJrYnMhM9Owgz664jwQDdEeOg00480xLgCigZ6Cjwqh8PRyD3/EL6",exitW1,8.4737500837e-03f);
alignas(32) float exitB1[8];
const int init_exitB1=decodeByte("J1zfQfJ8Xrs=",exitB1,1.4376603067e-03f);
alignas(32) float exitW2[80];
const int init_exitW2=decodeByte("UQTPkQkpWQQtotw7H8/0+9brXcgDx7g64yh8/urkncoa1wgH98ft5vH0B0Il4C6+KfjN5e0M6PYn3i0S97O9C//30tvg7CfcK+wA9NsP/EU=",exitW2,1.1155847580e-02f);
alignas(32) float exitB2[10];
const int init_exitB2=decodeByte("yNGkthCE0L9BuA==",exitB2,1.6371452760e-03f);
inline double escapeRiskPrice(const EscapeRow& f){
	float a[12],b[8],z[10];std::copy_n(exitB0,12,a);std::copy_n(exitB1,8,b);std::copy_n(exitB2,10,z);
	for(int i=0;i<34;++i)for(int j=0;j<12;++j)a[j]+=f[i]*exitW0[i*12+j];
	for(int i=0;i<12;++i)for(int j=0;j<8;++j)b[j]+=std::max(0.f,a[i])*exitW1[i*8+j];
	for(int i=0;i<8;++i)for(int j=0;j<10;++j)z[j]+=std::max(0.f,b[i])*exitW2[i*10+j];
	auto probability=[](double y){return 1./(1.+std::exp(-clip(y,-18.,14.)));};
	double harm=.45*probability(z[0])+.55*probability(z[2]),gain=.45*probability(z[1])+.55*probability(z[3]);
	return 360.*(gain-1.13*harm)-17.*z[4]-16.*z[5]-.84;
}
inline int lateExit(const Frame& s,const Option* options,const int* order,int count,int chosen,int kicker){
	if(s.age<21 || s.exchanges<3 || s.b.x<6900. || s.left<13 || (s.stagnant<1 && s.age<32))return chosen;
	const auto& original=options[chosen];if(original.kind || original.pass.who<0)return chosen;
	int picks[4]={chosen,-1,-1,-1};double values[4]={0.,-1e8,-1e8,-1e8};
	for(int i=0;i<std::min(40,count);++i){int id=order[i];const auto& v=options[id];if(id==chosen||!v.searched||v.kind==2||v.pass.who<0)continue;
		if(v.kind){if(v.pass.full<0. || v.pass.lag<10.)continue;}
		else if(v.pass.q.x<original.pass.q.x-320. || v.pass.full<std::min(55.,original.pass.full)-75. ||
				 v.pass.lag<std::min(130.,original.pass.lag)-70. || (v.neutralEnd<0 && v.endTick<=v.pass.t+6))continue;
		int cat=v.kind?3:(v.pass.who!=original.pass.who?2:1);
		double gain=.0018*(v.pass.q.x-original.pass.q.x)-.31*(v.earliest-original.earliest)+.52*clip(v.duelRank-original.duelRank,-4.,2.);
		if(gain>values[cat]){picks[cat]=id;values[cat]=gain;}}
	double best=0.;int result=chosen,slot=0;
	for(int j=0;j<4;++j){if(picks[j]<0)continue;auto f=escapeState(s,options[picks[j]],original,kicker);double val=j?escapeRiskPrice(f):0.;
		if(val>best){best=val;result=picks[j];}++slot;}
	return result;
}
using WideRow=std::array<float,84>;
inline WideRow wideFeatures(const Frame& s,const Option& a,const Option& b,int kicker){
	WideRow f{};int n=0;auto put=[&](double x){f[n++]=float(clip(x,-5.,5.));};
	for(int i:{0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,35,36,37,38,39,40,41,42,43,47,51})put(a.f[i]);
	for(int i:{2,4,5,6,7,8,9,10,11,12,13,14,18,19})put(b.f[i]);
	for(int i:{54,55,56,57,58,59,60,63})put(a.admission[i]);
	put(a.score/4.);put(a.proposal/4.);put(b.duelRank/5.);put(b.score/4.);put(b.proposal/4.);
	put(a.searched);put(a.searched?a.post[29]:0.);put(b.post[29]);put(a.kind);put(b.kind);
	put(s.adaptive);put(s.exchanges/5.);put(s.stagnant/3.);put((s.b.x-s.peak)/1800.);put(s.age/35.);
	put((a.pass.q.x-b.pass.q.x)/2200.);put((a.pass.t-b.pass.t)/13.);
	put(a.pass.who==b.pass.who);put(kicker==s.previous);put(a.pass.k.y*b.pass.k.y>0.);
	return f;
}
constexpr int contactCount=10;struct ContactDeck{int n=0,ids[contactCount]{};};
inline ContactDeck contactDeck(const Frame& s,const Option* bins,const int* order,int count,int old,int kicker){
	ContactDeck d;int bucket[11];double ranks[11];std::fill_n(bucket,11,-1);std::fill_n(ranks,11,-1e20);
	d.ids[d.n++]=old;
	for(int n=0;n<count;++n){int id=order[n];const Option& a=bins[id];if(id==old || a.kind==2 || a.pass.who<0 || a.pass.t>28 || a.pass.lag< -1100.)continue;
		double dx=a.pass.q.x-s.b.x;bool wall=trajectory.distance[std::min(800,std::abs(a.pass.k.y))][a.pass.t]>(a.pass.k.y<0?s.b.y-150:7850-s.b.y);
		int cell=a.kind==1?0:1+int(a.pass.who!=kicker)*4+2*int(wall)+int(dx>870.);
		double score=.49*a.score+.39*a.proposal+.22*clip(a.searched?a.duelRank:0.,-5.,6.)+.0013*clip(a.pass.full,-920,520)+.00067*clip(dx,-900,3700)-.072*a.pass.t;
		if(score>ranks[cell]){bucket[cell]=id;ranks[cell]=score;}
		if(!a.kind && a.searched){int extra=9+int(a.pass.who!=kicker);double safety=.0034*clip(a.pass.full,-730,980)+.0022*clip(a.pass.lag,-550,950)+.32*a.duelRank+.0008*dx-.09*a.pass.t;
			if(safety>ranks[extra]){bucket[extra]=id;ranks[extra]=safety;}}}
	for(int k:{0,2,6,4,8,9,10,1,5,3,7}){int id=bucket[k];if(id<0 || d.n>=contactCount)continue;const auto& a=bins[id];bool dup=false;
		for(int j=0;j<d.n;++j){const auto& b=bins[d.ids[j]];if(a.kind==b.kind && a.pass.who==b.pass.who && std::abs(a.pass.t-b.pass.t)<2 && sq(a.pass.q-b.pass.q)<145.*145.)dup=true;}
		if(!dup)d.ids[d.n++]=id;}
	return d;
}
using ChallengeRow=std::array<float,127>;
inline std::array<float,8> bumpContest(const Frame& s,const Pass& p,int kicker,int strategy,int move){
	soccer::Game g;g.bx=s.b.x;g.by=s.b.y;g.bvx=p.k.x;g.bvy=p.k.y;int r=p.who,o=1-r;int eta=std::clamp(p.t,2,24);V q=p.q;
	for(int j=0;j<4;++j){auto a=s.p[j];g.px[j]=int(a.p.x);g.py[j]=int(a.p.y);g.pvx[j]=int(a.v.x);g.pvy[j]=int(a.v.y);g.cd[j]=j==kicker?6:a.cd;}
	V coast=s.p[r].p+s.p[r].v*tab.drift[eta],natural=unit(coast-q),normal={-natural.y,natural.x};int front=2,meet=eta;double low=1e8;
	for(int j=2;j<4;++j)for(int t=1;t<=eta;++t){V own=s.p[r].p+s.p[r].v*tab.drift[t]+limited((q+natural*474.-coast)*(1./tab.act[eta]),40.)*tab.act[t];double gap=norm(own-s.p[j].p-s.p[j].v*tab.drift[t])-tab.radius[t]-595.;double cost=t+.006*std::max(0.,gap);if(cost<low){low=cost;front=j;meet=t;}}
	V towards=unit(q-s.p[front].p-s.p[front].v*tab.drift[eta]);if(move)natural=unit(natural+normal*((normal.x*towards.x+normal.y*towards.y>0?1.:-1.)*.78));V aim=q+natural*477.;
	Ball free=s.b;free.vx=p.k.x;free.vy=p.k.y;V ball[31];ball[0]=free.pos();int end=std::min(29,eta+5);for(int t=1;t<=end;++t){if(advance(free)){end=t-1;break;}ball[t]=free.pos();}
	double block=2500.,margin=2500.,miss=3500.,left=1e4,pre=2300.;int take=0,foe=0,body=0;V cur{};
	for(int t=1;t<=end;++t){soccer::Action a[4]{};V own={double(g.px[r]),double(g.py[r])},vel={double(g.pvx[r]),double(g.pvy[r])};int rem=std::max(1,eta+1-t);
		cur=limited((aim-own-vel*tab.drift[rem])*(1./tab.act[rem]),40.);
		for(int j=0;j<4;++j){V pos={double(g.px[j]),double(g.py[j])},v={double(g.pvx[j]),double(g.pvy[j])},ac;
			if(j==r)ac=cur;else if(j==o)ac=limited((V{clip(q.x+1650.,6500.,11200.),clip(8000.-q.y,2150.,5850.)}-pos-v*5.)*.04,40.);
			else if(j!=front)ac=limited((ball[std::min(end,t+3)]-pos-v*3.)*.035,40.);
			else {int h=std::clamp(meet+2-t,1,6);V receiver=own+vel*tab.drift[h]+cur*tab.act[h];V pt=receiver+unit(q-receiver)*(strategy==1?220.:0.);
				if(strategy==1 && t<3)ac=s.acc[j-2];else if(strategy==2 && t>=eta-2)ac=unit(ball[std::min(end,t+1)]-pos-v*2.)*40.;else ac=limited((pt-pos-v*tab.drift[h])*(1./tab.act[h]),40.);}
			ac=roundedAccel(ac);a[j].ax=int(j<2?ac.x:-ac.x);a[j].ay=int(ac.y);}
		g.touch_mask=0;int score=g.step(a);if(score>=0)break;V b={double(g.bx),double(g.by)},receiver={double(g.px[r]),double(g.py[r])};
		double opp=4000.;for(int j=2;j<4;++j){V pos={double(g.px[j]),double(g.py[j])};if(!g.cd[j])opp=std::min(opp,norm(pos-b)-500.);block=std::min(block,norm(pos-receiver)-600.);}
		margin=std::min(margin,opp);if(t<=eta-2)pre=std::min(pre,opp);if(g.touch_mask&(1<<r))++body;if(t==eta)left=norm(b-receiver)-481.;
		if(!g.cd[r])miss=std::min(miss,norm(b-receiver)-480.);if(opp<=0){foe=t;break;}if((!g.cd[r] && norm(receiver-b)<=500.) || (!g.cd[o] && norm(V{double(g.px[o]),double(g.py[o])}-b)<=500.)){take=t;break;}}
	return {float(take!=0),float(foe!=0),float(clip(miss/520.,-1.,4.)),float(clip(left/800.,-1.,4.)),float(clip(margin/690.,-2.,4.)),float(clip(block/630.,-1.,4.)),float(body>0),float(take?take/18.:0.)};
}
inline ChallengeRow challengeFeatures(const Frame& s,const Option& a,const Option& b,int k){ChallengeRow row{};auto w=wideFeatures(s,a,b,k);std::copy(w.begin(),w.end(),row.begin());int i=84;
	if(!a.kind){for(int style:{0,1,2})for(float x:bumpContest(s,a.pass,k,style,style==2))row[i++]=x;}else i+=24;
	auto put=[&](double v){row[i++]=float(clip(v,-5.,5.));};auto q=a.pass.q;double sign=a.pass.k.y<0?-1.:1.;int who=a.pass.who;put((s.p[who].p.x-q.x)/1800.);put(sign*(s.p[who].p.y-q.y)/1550.);put(s.p[who].v.x/320.);put(sign*s.p[who].v.y/320.);
	for(int j=2;j<4;++j){put((s.p[j].p.x-q.x)/2200.);put(sign*(s.p[j].p.y-q.y)/1700.);put(s.acc[j-2].x/40.);put(sign*s.acc[j-2].y/40.);put(s.press[j-2]);}
	for(int j:{1,7,13,19})put(s.fingerprint[j]);put(s.exchanges==2);return row;
}
alignas(32) float duelGateW0[4572];
const int expanded_duelGateW0=expandRice(
"cl;w@`|#_@`W#$*2!g*S!T6oe>aL#3bzFW=v*({}Z_MZT3=Y7R!VCzCJ%`R)RCvLX35a*1Qb@}T-wzu&$6heQO`Jv-{60^H-hJP;Mr-20Jen)<;$F#Z;``>=q#}_@Yebm9x4n86z^{ES1rwAOWvS|H!b>o@VK)+}KM5xA5*cIy5o{1gGQfGG(b;~WM%aBVf!Na5h`y(lGa`yw*)=%3OqLMO74<>F|@*$YkY#/f;=~aIl;bG2YDpGseg5uG&$2k;(fK;FeyI!{=NCtJqD>W5-P`_i!SHzp0Q;f5y1D|Ui@k9uJ-B60p+yI~d^*X_kz$aD*iW/+krm*7ySx5h<fwUiWf#H7o%H_Gf;R=&kK69!C3/MU8FaHiKgeF(%lKk|eYW7+lUlMz|3x9*+x}FzfUt0QJxbClEZ4gQ>pU!yAOo_%6A+w5LF<56+^2mJabEuR>9dD+43h<d$v4M5MKoZ44W-wtN~bGtsVg{K$kNe#nRU|&IJWD|Jbh!Tsk#1N7jN/m<;}l~okgAUPzx3kUuUfmap%jxt~<N/e(mbJCEwn!s~noi*u|GBbafdBgGLVD)o1=%d}xL|8Mr)h%BmY9f6>P1g<QrjIQ24!fhG&w|/0tU1l95inAQtOVkyGS0#|a6p$C5`E(65CspG#MdnxM!ThKi0(6hZl^W8QNkk{{yr$a&Q$mPn_pH@jM9k6C%N{>i!!xr@zxS4SA$&UyieBtLz0co{dd8HF0lxvC<CJSZ2%/XpIM=&H#d$@Q-5I/BOwF)byz*y;ssJ=~&wBqBV@;2sFmcA>f%I~ZqE@hZp;`jb{Hp@M@=sKoV(HTZ>$BEQigRcT{bUK9{TIc->{^H$f9siG;^kzYgMq>S((FRO3LH^Wg`aHe`O6`qxm+AUFU9OIpFzoollmEw/kI=|d83YP9=Zf9k%f%N&+6b0yi~(^Ne_sf_==q#b$V}W6Z$GouyICOv!wTn!Il0Y%I<uB2Vv)G#Vrz{/q!OYDBaEWVBhI6W5Y|z8T7_)h$-L_mN}{r3aA`l}N>0OEI>kBjIV8MzcuEb^YR@KmzoGtINx$FvJjTeMbU|z$<D0>tdWlDp8iYA%f|A*03|vXq^X3D<0eNHW_YGmt(aB|h!1>fjt`P|Qv5`~LfMLe+MRob(3{N`v+%Ni3hx<v!TWqh7$0p6a9P(<3VEuFL_X-zG{hMOP|06|gvK%sxR5NO#V9d<4ggY2pKxpMjQ>4RF4;$`&;ULyAC%;~=DOM_Q7hcFMOml~bMI>)YTw~)sXn`Z|O{s4VB~#1o7BK|^2#OYHDobHULD`f)XvGuYFi/l$ii1E&3jqWJ%5cU8k_z~)GH|Cy1|OM+=nEMhwOB+LZ+ISoDVAg1O7MhiWKpEKh#*TxI0kxoL=*!aX}%b7#vNxN2^)Zl0w{p{1Dq|C9~R!KC&Ae`CPvLh_xAkiriu%@ZkfD-*`+o9#nS~YHSw}(KXAtWWp-|iYBLLL4uc+ko+BE~5kzBeBOqWJ3|o2$o|)(vI*th%Y*4EM^<UJnx(vu8G$aXzd^6h}q/>56B90Wi>Lv<id;&dFE/wTfG<jmJlUF@QyTu&2j)%lFhYn``xpEC5P(zBU80ooIGa==e1c65gXM|O{uCbM~=L8~IWHVluJ~2RZmA7PT;d{6n{rYy6;0F*m2LULP;`e<J+rJlO>$I{p=i=RhgMmbu(_lvl$3aeL`2_EwZjG8Nl1<skO5-~&uk1`J7Hpl8)rD$0a;N+1%}`U)MhGj+<StoAN^JH%u#@tn;mGc07gtzv-*@Z5fANk`jyMe_Dt9k6A`P00#MC|_fyUU3)0&;cVzEbo2bB(;Q6{9(vjrxk%5c<l0;Mt`j$$yyFpf;9eTn5xSw_NRs_nUHWy1>1BNY`n!9WLL|lcd`l^-d_a2iBBIjMz9*|7+#048V&K16gSBU~Pz3ffOlDit_t|l@W8f<w0m3YYNaIVO0-%;+Jal1H>w!#qlutt9T1jU@%b=W2|eAq>zmf)HXN6HrEJ5aX0d0~7(u|^isM-q-ms$>EyO^M>;NFX6@btxP1K><>GUswQg7B0*VP!r48_f~;>v_{cBhj#p1RlP^a3<r;=)ny>H^ompqZs>6}|Vx<;3aYG4n0fhAud4;$wicp%Jp`Nl!-N|qn1=N)bxt$`#7>*rVF3-25^-L1gV~ygGar8Jgrj8N(3)U;g78MdP5ZM=mGM_*-$ZRBrJEjibI}0|y<<&cyUuW~Juj&RbyPH@~Hdp$+KLwxD=m$l2dp~2a*YO`D{)B@V>#xCYeLwzBXnybi@(`VJMl~5FuKrJDc`I35{~|v=}0nUCW-ri{L^>Y*gprIwAiIb)ga7WG2o$^W5^w_%AA;DM%_a/#|V-pf%njd;OYke~|GJ*zbNn7|+/2Srn(%w9!RVLm`$cu!Kk^(lJUm/@-EZW5I|*GCY5kx1^8aV4mJ_/AOnbt0reSxap+lho!4Rur5rXUn4{tA-Kpq3npi_dph7WW;ydx@)6Obm4oi%k6c@=*8F_sK<LP9~Uk%)T)W7c6LM64qiApW<D|B0M5=l@FYQvto*AJmHZwa=ki9GO1PFE8EU|OmhI(P1q@82~O>q@OD;SrV4%Q*3cLYmO)t6})2~kqcZ_o;at*Wv!4H4GTvUc_Da%tLs%VV4!}BR$7`umq$&*MdkHecQ_LyCjzX0jy-v;|2t1!u1|DKRuaMV%9}U$&z7p!|C)IPdKJ;oK+Dey^gD*)Ex2Hp!5(F_S7ON)s6/$o=zJOdbe8<F)8Q2(n@MgbMWZWg$9o@@cW7O!p4o>h`0osg4GzI{nuN+!u=I#QUGo7F+5L@XQTbpY1JmJM>frTb}0m}tD1YhGKJSyFPyS4!PT*or`_sqz6JMZEjuJ+*mNr3k0*afCLWh`TG6~GN{kT%{)hSiwn3rAP#WvaYQKVdzs=)br_a0q-iqUaqnQR193X6yd2e3zVh-H&bhJ{V5E)~Wq*5JQ}WI_I2P+A7Yz@P!bg5OP{x/*|Pq5Pg0hYN$))zFDagwre~((_f@9Zca(6vy%3K&N;4bBK08qHmq`LEZq+b~;ZI^aZX1m_fG;9RKx#6;`cDlc~VLYM@GKpi$>PI^DP/9hc&I#}rQ;)3YG*fsxls)Y#<UL<oaK}1D%q-uOx4L/lisr$E7~r_u(-a4m>dj*{qkc-L|eRS^H`+zpcyP2dIBRSYm;+}@O{Nnb}%ByDVulcKj_T%n+{ONex01/{wI^lC#12ynq6V|srU(zPrANXoMdTVzBpt|`M%pMjEYaUlSafYV6)OUywQSl*OI5yb=$!#8LrB-iB_bdWGm4yeRVkw%IhK)^zn_XNcB{C7L|U#t>>MUW=/QUMVFOBRKpCmmpM@8LPvtq>}Labc2Zs3HPdgG>MfyUPW5Mt515gtx&l`*`(`6gr/-j1z>+02G)B8#1Ml3KJX4}6eDgmi8_8Dd0s)4O$ilHjL}mJp)YR3}Sy70cBHNv%hUp`W~@_s4I;BMrDN~kn>RK{|tyC;CyNA7&F7dvX4S4*d&HHOoB3+Y)5(lJJx2dpp>vq)S!@tXSAVQ_-WO+nzhV<|j*Oyst7@qUltMr5E411jll}5hP4J15)nZH9HYQBkZTC(a+)N~Qs&WM*-mQ%B~l^MW9+W#Aiw/"
"!ZU+E1J_ie!UNVS0WHKq&lu*^8R84|(6qsl|7F66~N(iit1gdyprA0{HY4jvehI9gyLt>qZsC<ACnoXn$$)5X6jWB#y(KKtoe_Ov8Lx(Rse4J8bz*J#6;WWhBx8QWd!Pru#9fV5aebLHPUyI2o(9F`V=6u*JmnQxp%`M1S*qQWr>acc@ESgG+MCZtRxn*01dAl5Pr_cqc48fET%)Bruof5(0$H3^AcB)@Y{ux/OJF=Ex_iq1bEytOlo+*C=18+crr*sw*af1LeEM~n)$jH7l&MZ>+A/t#pkiQ-qNC+n)@;MOy(%_|CNC`O$47rPuXIM<}5YLv80wBoP8o4BM9#|o*Ks1&`V/octWegUisD)vgF%aTBkVy1Qbv^9Pk602J^Sv%lM5)DgGo<RoV%eBTsO(0Xl|8doh8u9Gl4^$n8x#<Tk`s6nlIOhv8S8X}Hv-HMh3cAzrWn|t^12trLwlyOS>vE`$yBhx3&fk{AtDqnFdu4K&`ufVNj$OELhE6Kn~;YziLN<fO/4%F(Mc8}Xpyj#!wiX~Y^-Z{!zfR6PzvbgLJK_XmMLhAP+=sXg#)ub9W~xbcSPy|M^v(BRm32m(GZY<G65xXk!{h(_-T_4h{7MQQkf2j0;B/65K>h^Nyvy&p;SSIqI#B^<5xnIa</u-$O+6slwmxe0ubUk2$Jx_m=tKFzYrPBReC8wP&u@YSOW9l`}E/MfZ*5Kp^0AY",duelGateW0,4,1.5646544094e-02f);
alignas(32) float duelGateB0[36];
const int fixed_duelGateB0=expandRice(
">54;>^+%hb)RBXnlIq}0IPO+9lAHbz6dSoOX)oV}W->xYg%yXHk7m)=8)=&PUs<4wy715BA7iuWpA-kDOqBO>KmY&$",duelGateB0,13,0x1p-16f);
alignas(32) float duelGateW1[828];
const int expanded_duelGateW1=expandRice(
"vI$hMpvc0IBSV!e1l%1`Mzvd_5J&MQLHjmS!K5nBt1br;JR2_A@GTk$QuA!i81X{!8fwA@g5olL@L12WTjCywv08;nqfB6oSd*RZW1*2BDr%ra(aYrr&O@Rxu{+|^s/1^*A|AJWdJr5a0{g9FR9HICngvQ-HMj*MvU+uG_k!&(9|/xG5)LYL&z71+W4v5/VE}gNVRS<YIU`=b$Uv^3rIz$#%9PaygF_v@@6i*{L(_VV&KoyAh;4U4>nKZEkacO+B!LtK)WkEvI@ZssH@xw@=~O@}U}_W3GO>lT#lM}G7Eo}cI60vIcFK{$EPec0h+`oHnUciG$p(paBbe-W3R5c/=|R=D{>|$uR2UGtgO(H+4w(!@*H$Jl(O|MqoYS{BMK!~2Vz5cSwjOH1zlvMJB`hm4rQ@J`BL*UkO`cz~Sj4S0ifl;0lkT#$M-5/ML7w}Vjd/DHP!fRYhI6y2FiJv_4ue8H!IY+P&{5{zCtUbUhDs4&rydr7<qQ)-fe7S{g/Lp&SkTqj-Oqx(sj#@W@aO@uMq3>WbKnFe=~(oE{YEOqGDlF3jCKIb6l$qfxt{cXryZ(v$&#ZjCC/8hud;)7q*$~9I!kF|5c*>nM99cv5dT%wqJ;cYBKj}sk<1e~Amt=88pKXNvx#4uCrDMn3IIw{n7o|CmN5rQ)txm-_O;3ni9pUbX$DwFMyUwV86Xsg4hTyXUWNjN+*Z}V`%sAqQms<j(6t9IFPD}3vqRZ<<maKV1-9V@*3j#Xk}c;J3jhKl4/)_(coD0_hNFl&O6Nu0qlHPe5Hz#1NBU@st`3ays)QK64B%3L%;1N$I2ES/I365-emiv|jge7djUv0Dk#2n^6vs2aP8uYkO63C3i7=HWKw273v;Y7A",duelGateW1,5,1.5402176378e-02f);
alignas(32) float duelGateB1[23];
const int fixed_duelGateB1=expandRice(
"a0w<wI!uaph7mga4*&uf&Yc2dHYUkjx8kH{HHlY2I~3D{op_IiL5#lP2><|9",duelGateB1,14,0x1p-16f);
alignas(32) float duelGateW2[230];
const int expanded_duelGateW2=expandRice(
"h7B1>pB6DjaPRW!h9BM4=Yda3eV/H!Uc+#6$rvCeeZ`_Hz^fANSl>c$p92T!T{YMN+6va)&9sg)%s}T0>{4GEg>sD=C<=rY2gL/w;fMXyMIQ5d!gy==v`b+CH3naj@kme+^IoRNHLl2lVnEEF;rx$J;2y5b@wFmqUAF{fD3ib+G#=~#jG_WCtoEXU2RozSGumIoY#@*2`yJvkR8a&r*IgeYf6CVoKWaCKJp{>BX@Xs;0(9nP#t1H6X2_@t7rq$<cqbrO",duelGateW2,5,1.2345990551e-02f);
alignas(32) float duelGateB2[10];
const int fixed_duelGateB2=expandRice(
"G<s7obTUk)6Q/YzVrm`A2pb>Z",duelGateB2,14,0x1p-16f);
inline std::array<float,10> duelGatePredict(const std::array<float,127>& f){
	alignas(32) float a[36],b[23];std::array<float,10> z;
	std::copy_n(duelGateB0,36,a);for(int i=0;i<127;++i)for(int k=0;k<36;++k)a[k]+=f[i]*duelGateW0[i*36+k];
	std::copy_n(duelGateB1,23,b);for(int i=0;i<36;++i)for(int k=0;k<23;++k)b[k]+=std::max(0.f,a[i])*duelGateW1[i*23+k];
	std::copy_n(duelGateB2,10,z.begin());for(int i=0;i<23;++i)for(int k=0;k<10;++k)z[k]+=std::max(0.f,b[i])*duelGateW2[i*10+k];
	return z;
}
inline std::array<double,3> challengeScore(const ChallengeRow& f,int){auto z=duelGatePredict(f);auto p=[](double x){return 1./(1.+std::exp(-clip(x,-17.,13.)));};
	double gain=.47*(p(z[1])-p(z[0]))+.53*(p(z[3])-p(z[2]));double risk=.63*p(z[6])+.37*p(z[8]);
	return {305.*gain-20.*z[4]-16.*z[5]-3.10,risk,p(z[7])};}
inline int checkedThirdPass(const Frame& s,const Option* bin,const int* order,int count,int chosen,int k){
	const Option& old=bin[chosen];if((s.exchanges!=2 && s.exchanges!=3) || old.kind || old.pass.who<0 || s.left<29)return chosen;
	auto before=challengeFeatures(s,old,old,k);
	int caught=int(before[84]+before[92]+before[100]),lost=int(before[85]+before[93]+before[101]);
	if(caught==3 && !lost)return chosen;
	auto baseline=challengeScore(before,0);if(lost==0 && baseline[1]<.105)return chosen;
	auto deck=contactDeck(s,bin,order,count,chosen,k);int result=chosen;double top=2.05;
	for(int j=1;j<deck.n;++j){const auto& o=bin[deck.ids[j]];
		if(o.kind && o.pass.full<20.)continue;
		if(!o.kind && (o.pass.full<std::min(75.,old.pass.full)-95. || o.pass.lag<std::min(125.,old.pass.lag)-75.))continue;
		auto row=challengeFeatures(s,o,old,k);int takes=int(row[84]+row[92]+row[100]),theirs=int(row[85]+row[93]+row[101]);
		if(!o.kind && (takes<caught || theirs>lost || (takes==caught && theirs==lost)))continue;
		auto value=challengeScore(row,j);double price=value[0]+(baseline[1]-value[1])*145.;
		if(price>top){top=price;result=deck.ids[j];}}
	return result;
}
using P3Row=std::array<float,54>;
inline P3Row p3Features(const Frame& s,int who,int t,V q,V u,V v,int action,int phase){P3Row f{};int n=0;auto put=[&](double a){f[n++]=float(clip(a,-4.,4.));};
	double sign=s.b.y<=4000.?1.:-1.;put(.5*phase);put((s.b.x-6400)/3100.);put(sign*(s.b.y-4000)/2200.);put(s.b.vx/650.);put(sign*s.b.vy/650.);put(t/13.);
	put((q.x-s.b.x)/2100.);put(sign*(q.y-s.b.y)/1800.);put(u.x/(phase==1||phase==3?40.:750.));put(sign*u.y/(phase==1||phase==3?40.:750.));put(v.x/40.);put(sign*v.y/40.);
	int front=s.p[2].p.x<s.p[3].p.x?2:3;for(int j:{who,1-who,front,5-front}){const auto& p=s.p[j];put((p.p.x-s.b.x)/3000.);put(sign*(p.p.y-s.b.y)/2300.);put(p.v.x/355.);put(sign*p.v.y/355.);put(p.cd/5.);}
	put(std::min(6,s.exchanges)/4.);put(s.age/32.);put(s.stagnant/3.);put(s.adaptive);put(s.p[front].p.x/11000.);put(norm(q-s.p[front].p)/3100.);put(s.press[front-2]);
	for(int i=0;i<7;++i)put(i==action);return f;}
alignas(32) float p3w0[2160];
const int p3initw0=decodeByte(
"/v4A6fwCBPsH//kFBfwG/AAK//8B/gIDCwcC+vr8+gPYAgP+7gQFBef8+goCA/31BQMHAwUDBADyEO0F/hL+DgES6A77+w/4A/oI9REMCQUG8/0bBBP5CxEV/e8EDwD98RP5AvoQBvD6CvwFGBEI8AkO9PXvCfjuBg7xA/wIBPYB+/X4/gUFEAz9/gAAFAkHBfT+DPv+BQAR/vj4Awf///71Af79BPoG8AL+//gF/Pv7/gAC//j7AwEA/wQB+wD9/v4IBPwI9wL9DvH8A/wKEvoG+/0H9PDt9O/z/vj0AQng9Q33/gH79AATDO70BQMHB/sF/QgGBAf4Bgn3/A31B/v+/uoAEQkQ/gjNFAcIDfX3/QL9Bv0LAwkBChH+BAIWCxoE6QoTAPrrDOMIBPQG5QQICAkKC/wBCQf3De3/Cev8+/UE+wgMCvcACP74Bwb99AID+gUCBAgGB/IKCwQGBfz+9vQE/AoI/vgG/P8KCfv3/wf6Cvv8BAUEDQANA//2APsDCO38AQoA+gQNDv8BB/r/7P0XEfT7A/wE8PsBCgLw8BAH8hjk9wgT9PEWBAAM+ffzDAD18PwE+e8C9Pfw+ff+Bvf+9Af7C+0P+vsd7gX7GwQO+Av+Cv4Q8/z/9vYED/7mAfH5AP4C+/cCA/8YAPYX+wP58AkM7g8K8Oz8/w0KCP0BFAH0Be/+8AMD9wv+//YDD/j7/RMV7QH5/OYF+P8G9g3sDQgD/QIAAQ8N/REE+Q/t/wX1Ae347gT88QsABgj//u4DEff2CRz6/fYJ8QsOAQQOCfoD+xQKE/kC9xwo6BX7/QH6D/D09wj18vUFCPMB/wIKDwMFCAEH4vsAEfwD6wwF4fvsCxUID/rzBAj9CvoV/NXE8vgMEAEJBx393gMB8P7r8foF+wLvBwL8//YEBf/7AwEEAf/++/v/+A4DAwH7/wYEAfv4+An5BvsOBv0D9gL7Ag35CAgIBvwN+wECDAL+CvQE+QUF9wP8+gMABAn9+AIDAgcDBAEFCAQEAw4JCQH9+AoO+v4FAQTr9gkICgoGBv0C/v34Av4KBA0MAAMB/fz+CQIECQn8AwcFAQb7BgIFAgT3//oI/vj/CP38BwEF8QYE/g4ZCNT4Au/fAQD76xL5//MFFfEN5RjzCwLj9xD/6wrwAgDz9eQCDN4N+PrWAQTyC/n5CPkH//gBEv8kB/oC7/3+BQIJ8//8AfoV8QQF/fkGAwb8BAkDBP8C/f0A+vwP9wH9+wAFAgYHCfcNBvr3BfX89vL6+gcC6Rf7+er0CPICAgv4/P8MB/cKABsH+P8AAPL7Cfv1DQf+9w3v9gfx/AT3C/z9FQoNDg4BAf8H9hcKHgsBBgcECAMMDA4BAAPw9QUF7/8FAAAPBRwEFxbm+sbVEuz8GfYdBLgVxwwdCQj1HQv+6d//DfHjAgID9BLu+QMFAwYA8AL/9/0CAAb//AX3Av0F9vv09QIFBAIE+AoH+gb5/QP3/gUIA/8BAP/6AQMB+fgC8+8BBw8B/AoA+QYKCPb5EQv9+P/9/QcM/wD7DxcBAP0J9P8DBf////8CAAMGCRD9DwD4AQ0W9/v1FAP4D/cE9v/8B/f0AA76/fIL//sG+QYE+vgM+wH+EQv7BAP/+vYJBQv4AQf5++sCBQfT8vn29wbRAvgLEQH68w3jvfDyyxUDggW59Mn77uQVtcH1CQscoezt8f4CBvcD/PYF/ggFBP0D/wQA/Pz/+Qn5C/378wUBC/0EBfsA9gP++QH2+QD7+f3v+gny9gjuB//29PAD+Qb4/gEA/gH6+gAH+gr4/Pz/AwMF9+kGDfkFCQAB/wUNDwwM+QQDAwb8+wABAOvf/gAI9vzsAt/QBAv+BPgC/AEN/vf/CvQA9gb4Af78AQf5/vfx//8P/wcFAgb39P///v7/AQD6Af4BBggG/QX6AgAG+vz9/v8CBP7+//oF+gMBAgAIA/wB9fkC/QIG/f8D7/n+/AH9/QMAAAkEAgMA7fn3+AUA+AH9/vz5/fn//woCAAUE/AP+/f//AQoCBf8AA/f19fsIAv4JBAQFBvr6/wT+AgH++QIEBgYG8PQQ/RULAdXr9w7x8/jo9QwUKzTwI/sM1+v45d/j++bh+/X1CRDj+wX9CeMCCuATBQwP/Qz/Awf5/vsG/v/5AP3z+f4PBQEA/wL+Du7pC/sD+APx/AwC6P8RBf8U/wYIAgr6CwEG+/78+gAE/gYB/wQL/Qr7AQT5A/QFGv8B/QQFCAz7+gD+Bv/xAfj//O4AAvX5BwYT+Pr5FPcMA/DwEAn5CPzUBOUD+vwO9hz8DQEI9foAAfz2AvsECf0CBwgJ9br2CP30CgAB/QH2/wYG+wEE9/X4/Qj5E/389wr3+PUDB/8DAu3cCw4FBAcFDAQDBP4MCQIC/v/9A+0DAP0LAgn8Cv32/Qf99QT+/gPz9PAI/fwH7/oADPYHA/wACAf9+gH9/f0LGf8HBvT7wAD8BQ7+DQEAAQDw7PsBCAcB9QAC9P8D/wEB+wv/+gIDAur9AgD2A/IDBQP8B/oAAwkJCgQB++0CB/b+A+/7AAUA/QIBAQIC/gP2AAMDAv7+AAQB/AH8AAEE+wECAAL5AfL/AQL0BP8EAwj+9v/8Af3//wb8AwUICQMFAv78Bv/++AkC////B/77A/v/BP/4AgAJAO/9/gIGCf7++wH6/wQE/wD1//3/AQMF+QYD+/oA/fz/+gwD/OoB8P0JD+/v4fkB2APx8AfwCvP7BQYJ2+jnAOjq/PfkGvUA+QL7/gYDAQD+BgH+BQAC/Qb8Av4ABwAC/gD8AAb9AAMCDgD9AQEBA/r9CQf+CwEhBv3///kA+gf2+CwABPbz9goJBgIHAgcHBfoIAPsEBwf9",p3w0,4.325627908e-02f);
alignas(32) float p3b0[40];
const int p3initb0=decodeByte(
"fg4CLOfo6N762HD4Ed04NOnTH88WqRznP/ft4xYt3Tko9tw57OwR3A==",p3b0,7.278335281e-03f);
alignas(32) float p3w1[960];
const int p3initw1=decodeByte(
"ChoZ8bz7EiP45gn8xwjVqh3jAO79HAbz6/z5/fj07fsLE/3r0vb3Fe/O9g4K9fn99RHvDAoKAwwV8AoQCgLq6Aj+/v0M//z4BqfLCSsF3/D+xert7w75/wbvgtQVDvIIB/zcCe7H+BXP6PUez/4cDfX99Ov7Evr83PX5CgLxBvr+CfcMAAnyFQbwCQzyBPn05Pz+Awz79gQH9vwR/AMDAhcEEQAC8AQB8wUL+tgUB+0FAvYTE/wPAO8Yww/w9g0FGrr4/u4S/en2D/ES//f+9Prg4Qrs+P754/ESz/Ye/9jsAA4AENkOvucAyxft6t0CBsIHB7r29xUI0/z85f8D8f/y0usM/v/09PQDBvXwCQUJBgAMBQb78AUSDBQDEBX88tbu/wX+/PT2B/8LBgEC8wb6+hgN/ADu/wXrAQjx9AoD9Q34C/cAAvvc+vsNCP758BAmC+XnAAoV6AkBFwvvIxL/AQoDEe37CQIOCBIGCQMb/wbj9wzACgQQAPEKDfX+8AjxBvoP+gz98wEGAAQIEP0XDu4M7Bj07BMA4wb8C+z3DQjuA/P/9Oa13vv6CegA6fIZDQr+CuwC8/oQHADy/goX+f7rCvjz/BQK/xwM/hD2Effj/Qrx/BDJ6ef7DPf2MPkVEAAHAwD7IhUFCOIH2PIOAwLwBAX2FiQI+wzkEh0QBAHh6Q0VGv39EuwaGwwB/uEK7/wS7e/u3+39AgPzA/r97gz2+/b98fP22f7xB+L0+/nqBArw+PYJB/oF7w738RkUEgf5BRQK9PgRABP/HxLpHPwHDQsDFPv7CPf4BBAG9gHsBQTy/QH69O8EDAoCDf8K5/r6DPTyCQ34//kd9/+6DQj98wULDQH5/wADChj6+gYLAwT1FAvt+Q0ICAn0CccCCvcABAX7AQvy6/kLBQvd5u8B8AIL/O79Cv/lEwQJ/Av25RHvAhUN7w4MFvT0EwX21gX5AffrFPwOEvuu/PII7Pz5/P0A3A3x/PEIAu8D+QP+A/328fgM8vD96gjr+tD9/wUQEu0J3R0dEPrpAfkY1A36+/LrCQgL+O7i0gr++eYHD+wX8fgH7vTr2v3/Cc74BQbvEQ4H+xL6/gfzFAUNAQcQCwX7EfjrEA0DEhERC/risyL+9Q//vvcTGSEB9+oT+OHyDQ0A9PcKCOwN9/gLMwbk7Ar4/g4ACAr1B/3QDQX74wH3AAIC8wD3+fL2FQP6Dgz3A/YDAAz7DfAHAvANCv32/QXuDgz/6R/LB+7xBAH36P399vf+BAL+AvL7",p3w1,2.680534869e-02f);
alignas(32) float p3b1[24];
const int p3initb1=decodeByte(
"gukrIMkODhsYygoRMzP+xj709yMvCj/f",p3b1,7.528559770e-03f);
alignas(32) float p3w2[192];
const int p3initw2=decodeByte(
"7X4BA/x+AQIAWgEB+loBAP3LAAAF4QEA+OUB/9bSAP8jxv4AI9f+AK8dAAHVCQMB7RYGAusUBQLx1P0B8OT+Ac8E/wHk/f4BGbcA/xm2AP/nAv3+6hH9/isU/AAoE/gAshECAMEEAAAL7/n+6/n9/rrG+//xn/z/xu4CACU6AQDe+AIA1uH/AO9UAAD6SwAA0V0HAtZVBAIUJgcAARYKAPXeBwEW6gYBveYCAN7v/wAS4v//C9/+//IW6gUQ+NwG",p3w2,1.463622786e-02f);
alignas(32) float p3b2[8];
const int p3initb2=decodeByte(
"89/0BIqC+QQ=",p3b2,3.734211903e-03f);
inline double p3Price(const P3Row& f,int phase){
	float a[40],b[24],z[8];std::copy_n(p3b0,40,a);std::copy_n(p3b1,24,b);std::copy_n(p3b2,8,z);
	for(int i=0;i<54;++i)for(int j=0;j<40;++j)a[j]+=f[i]*p3w0[i*40+j];
	for(int i=0;i<40;++i)for(int j=0;j<24;++j)b[j]+=std::max(0.f,a[i])*p3w1[i*24+j];
	for(int i=0;i<24;++i)for(int j=0;j<8;++j)z[j]+=std::max(0.f,b[i])*p3w2[i*8+j];
	auto prob=[](float a){return 1./(1.+6.*std::exp(-clip(a,-19.,15.)));};
	double x=prob(z[0])-1.22*prob(z[1]),y=prob(z[4])-1.22*prob(z[5]);
	return 240.*(.36*x+.34*y+.30*std::min(x,y))-17.*(.50*z[2]+.50*z[6])-12.*std::max(0.,.5*(z[3]+z[7]))-(phase?.30:.70);
}
inline int p3Select(const P3Row* rows,const bool* legal,int n,int phase){
	int choice=0;double best=0.;for(int i=1;i<n;++i)if(legal[i]){double z=p3Price(rows[i],phase);if(z>best){best=z;choice=i;}}return choice;}
inline V testFinish(const Frame& s,const Pass& p,int k){int finish=0,taken=0;V q[28];Ball ball=s.b;ball.vx=p.k.x;ball.vy=p.k.y;int n=0;
	for(int t=1;t<=26;++t){int e=advance(ball);q[t]=ball.pos();if(e){if(e>0)n=t;break;}}if(!n)return {0,2};
	for(int mode=0;mode<2;++mode){soccer::Game g;g.bx=s.b.x;g.by=s.b.y;g.bvx=p.k.x;g.bvy=p.k.y;for(int j=0;j<4;++j){auto u=s.p[j];g.px[j]=int(u.p.x);g.py[j]=int(u.p.y);g.pvx[j]=int(u.v.x);g.pvy[j]=int(u.v.y);g.cd[j]=j==k?6:u.cd;}
		for(int t=0;t<n;++t){soccer::Action a[4]{};bool loss=false;for(int j=2;j<4;++j){V pos{double(g.px[j]),double(g.py[j])},v{double(g.pvx[j]),double(g.pvy[j])};if(!g.cd[j]&&sq(pos-V{double(g.bx),double(g.by)})<=250000.)loss=true;
			int at=n;double best=1e10;for(int h=1;h<=n-t;++h){double err=norm(q[t+h]-pos-v*tab.drift[h])-tab.radius[h];if(err<best){best=err;at=t+h;}if(err<(mode?330.:485.))break;}
			int h=at-t;V aim=q[at];aim.x=clip(aim.x,300.,11700.);auto v0=roundedAccel(limited((aim-pos-v*tab.drift[h])*(1./tab.act[h]),40.));a[j].ax=-int(v0.x);a[j].ay=int(v0.y);}
			if(loss){++taken;break;}int sc=g.step(a);if(sc>=0){finish+=sc==0;break;}}
	}return {double(finish),double(taken)};
}
inline int screenPass(const Frame& s,Option* bin,int* order,int count,int chosen,int kicker){
	if(!s.parkThreat || s.exchanges<1 || s.exchanges>7 || s.left<13)return chosen;
	const auto& base=bin[chosen];if(base.pass.who<0)return chosen;auto deck=contactDeck(s,bin,order,count,chosen,kicker);int ids[7]={chosen,-1,-1,-1,-1,-1,-1};double best[7]={0,-1e9,-1e9,-1e9,-1e9,-1e9,-1e9};
	for(int j=1;j<deck.n;++j){int id=deck.ids[j];auto& o=bin[id];if(o.kind==2||o.pass.who<0)continue;int cat=o.kind?1:o.pass.who!=kicker?(o.pass.k.x>200?2:3):(o.pass.k.x>200?4:5);double value=o.score+.0018*clip(o.pass.full,-900.,600.)+.001*clip(o.pass.q.x-s.b.x,-850.,2300.);if(value>best[cat]){best[cat]=value;ids[cat]=id;}}
	for(int i=0;i<std::min(30,count);++i){int id=order[i];auto& o=bin[id];if(id==chosen||o.kind||o.pass.who<0||!o.searched)continue;double v=.45*o.duelRank+.003*clip(o.pass.full,-750.,1100.)+.002*clip(o.pass.lag,-700.,1250.)-.1*o.pass.t;if(v>best[6]){best[6]=v;ids[6]=id;}}
	int frontActor=s.p[2].p.x<s.p[3].p.x?2:3;P3Row rows[7]{};bool ok[7]{};V original;for(int i=0;i<7;++i){if(ids[i]<0)continue;auto& o=bin[ids[i]];if(i&&o.kind==0&&o.pass.full<std::min(0.,base.pass.full)-200.)continue;
		auto p=o.pass;V result{};if(o.kind==1)result=testFinish(s,p,kicker);else if(!o.kind){for(int j:{0,2}){auto c=bumpContest(s,p,kicker,j,0);result.x+=c[0];result.y+=c[1];}}
		if(!i)original=result;if(i&&result.x<original.x&&result.y>original.y)continue;
		if(i && o.kind==1 && result.x<2.)continue;
		if(i && !o.kind){Ball free=s.b;free.vx=p.k.x;free.vy=p.k.y;int end=0,h=0;for(;h<std::min(42,p.t+14)&&!end;++h)end=advance(free);
			if(end<0 && (h<=p.t+5 || (result.x<2. || result.y>0.) || (p.full<50. && h<=p.t+10)))continue;}
		auto f=p3Features(s,p.who,p.t,p.q,{double(p.k.x),double(p.k.y)},{},i,5);f[36]=s.fingerprint[(frontActor-2)*12+7];f[37]=s.fingerprint[(frontActor-2)*12+9];f[39]=float(o.kind);f[40]=float(base.kind);f[41]=float(p.who==kicker);f[42]=float(p.who==base.pass.who);f[43]=float((p.t-base.pass.t)/12.);f[44]=float((p.q.x-base.pass.q.x)/1800.);f[45]=float(std::abs(p.q.y-base.pass.q.y)/2000.);
		f[46]=float(clip(p.full/750.,-4.,4.));f[47]=float(clip(p.lag/750.,-4.,4.));f[48]=float(clip(base.pass.full/750.,-4.,4.));f[49]=float(clip(base.pass.lag/750.,-4.,4.));f[50]=float(result.x);f[51]=float(result.y);f[52]=float(original.x);f[53]=float(original.y);rows[i]=f;ok[i]=true;}
	return ids[p3Select(rows,ok,7,5)];
}
inline Option choose(const Frame& s,const Path& path,int kicker,const Shot& shot,bool canWait,bool firstTouch) {
	if(limit.spare)return spareRoute(s,path,kicker,shot,canWait);
	Option best;
	static thread_local std::array<Option,158> bin;
	std::array<bool,158> used{};
	std::array<std::array<double,2>,158> geom;
	auto consider=[&](const Option& opt,int index) {
		if(!used[index] || opt.prior>bin[index].prior) {bin[index]=opt;used[index]=true;}
	};
	auto evaluate=[&](Kick kick,V dir,int speedId,int intended,int slot) {
			if(!feasibleRelease(s,kick))return;
			Ball b=s.b;b.vx=kick.x;b.vy=kick.y;
			double worst=8000,lag=8000,own=3000;
			int foundMask=0,firstTime=0;
			for(int k=1;k<=31;++k) {
				V raw={double(b.x+b.vx),double(b.y+b.vy)};
				if(advance(b)!=0)break;
				V q=b.pos();
				if(k<=2)for(int i=0;i<2;++i) {
					double m=norm(raw-path.center[i][k])-450.+(k-1)*70.;
					own=std::min(own,m);
				}
				if(own< -85)break;
				enemyGaps(s,path,q,k,false,worst,lag);
				if(lag< -1500)break;
				for(int receiver=0;receiver<2;++receiver) {
					if((foundMask & (1<<receiver)) || k<(receiver==kicker?6:s.p[receiver].cd))continue;
					double e=norm(q-path.center[receiver][k])-tab.radius[k]-467;
					if(e> -12)continue;
					double edge=std::min(q.y,8000.-q.y),progress=(q.x-s.b.x)/1000.;
					if(edge<920 || q.x>11690 || (slot>=0 && receiver!=intended))continue;
					foundMask|=1<<receiver;if(!firstTime)firstTime=k;
					double cong=runnerGap(s,path,receiver,q,k);
					double score=1.05*weights[0]*progress-.12*weights[1]*k
						+weights[2]*(clip(worst,-1200,540)*.0028+std::min(0.,worst)*.0032)
						+weights[3]*(clip(lag,-1100,650)*.0019+std::min(0.,lag)*.0035)
						+weights[4]*.12*(receiver!=kicker)
						-weights[5]*.0015*std::max(0.,1700.-edge)
						-.015*std::max(0.,1050.-edge)-.007*std::max(0.,q.x-11350.)
						-.009*std::max(0.,-own)-.003*std::max(0.,-progress*1000.-330.)
						+.0055*std::min(0.,cong);
					if(q.x>9400 || q.y<1450 || q.y>6550) {
						Ball after=b;
						for(int later=1;later<=5;++later) {
							int end=advance(after);
							if(end<0) {score-=(6-later)*(.27+.0015*std::max(0.,190.-worst));break;}
							if(end>0)break;
						}
					}
					double lane=laneProjection(s,receiver,q,k);
					score+=weights[6]*1.14*lane;
					Pass p={kick,receiver,k,q,score,worst,lag};p.lane=lane;
					int angle=dir.x<-.04?0:(dir.x<.095?1:(dir.x<.32?2:(dir.x<.62?3:(dir.x<.87?4:5))));
					int index=speedId*12+int(dir.y<0)*6+angle;
					if(receiver!=kicker)index=60+(speedId<2?0:12)+int(dir.y<0)*6+angle;
					if(slot>=0) {
						if(receiver!=intended)continue;
						index=slot;
					} else if(kick.x==0 && speedId<2)index=86+2*speedId+int(dir.y<0);
					if(!used[index] || score>bin[index].prior) {
						used[index]=true;bin[index].kind=0;bin[index].prior=score;bin[index].pass=p;geom[index]={own,cong};
					}
				}
				if(foundMask==3 || (firstTime && k>firstTime+7))break;
			}
	};
	const double speeds[]={800.,620.,420.,280.,175.};
	for(int speedId=0;speedId<5;++speedId) {
		double speed=speeds[speedId];
		for(int j=0;j<128;++j) {
			if((j&15)==0)spend(2);
			V dir=tab.dir[j];
			if(dir.x<(s.b.x>9200?-.58:-.042))continue;
			if((j&1) && speed!=800. && (std::abs(dir.x)>.47 || speed<400.))continue;
			evaluate(impulse(dir,speed),dir,speedId,-1,-1);
		}
	}
	for(int who=0;who<2;++who) {
		const auto& r=s.p[who];
		for(int t:{6,9,12,16,20}) {
			if(t<(who==kicker?6:r.cd))continue;
			for(int side:{-1,1}) {
				V aim={11150.,clip(r.p.y+side*1700.,1580,6420)};
				V dir=unit(aim-path.center[who][t]);
				V q=path.center[who][t]+dir*tab.radius[t]+V{330.,double(side*280)};
				q.x=clip(q.x,1200,11540);q.y=clip(q.y,1400,6600);
				if(q.x<s.b.x-(s.b.x>9400?780.:8.))continue;
				for(int wall=0;wall<=2;++wall) {
					Kick v=targeted(s.b,q,t,wall);
					if(v.x==0 && v.y==0)continue;
					if(v.x*v.x+v.y*v.y<140*140)continue;
					int band=t<11?0:1;
					int slot=90+int(who!=kicker)*9+wall*3+(wall?band:int(side>0)+band);
					evaluate(v,unit({double(v.x),double(v.y)}),0,who,slot);
				}
			}
		}
	}
	if(firstTouch) {
		const int lateral[]={510,585,655,721,767,798};
		int age=std::min(5,s.age),momentum=int(s.p[kicker].v.x);
		for(int bucket=0;bucket<6;++bucket)for(int side:{-1,1}) {
			int vy=side*lateral[bucket],xlimit=int(std::sqrt(double(640000-vy*vy)));
			int cross[]={0,std::max(18,momentum/2+12),56+age*9,109+age*11,171+age*12};
			for(int n=0;n<5;++n){
				int vx=std::min(xlimit,cross[n]);
				if(n>0 && vx==std::min(xlimit,cross[n-1]))continue;
				Kick k={vx,vy};int slot=112+2*bucket+(side>0)+12*(n>=3);
				evaluate(k,unit({double(vx),double(vy)}),bucket<3?1:0,kicker,slot);
			}
		}
	}
	if(!firstTouch){
		for(int who=0;who<2;++who)for(int t:{6,9,12})for(int flank:{-1,1})for(int bend=0;bend<2;++bend){
			if(t<s.p[who].cd)continue;
			double along=(s.b.x>9600 && who!=kicker && s.p[who].p.x+330<s.b.x)?-.27:(bend?.58:.95);
			V u={along,flank*std::sqrt(1.-along*along)};
			V q=path.center[who][t]+u*(tab.radius[t]+425.);
			q.x=clip(q.x,s.b.x-(s.b.x>9300?1130.:40.),11550.);
			q.y=clip(q.y,1390.,6610.);
			for(int wall:{0,flank>0?2:1}){
				Kick k=targeted(s.b,q,t,wall);if(k.x*k.x+k.y*k.y<110*110)continue;
				int slot=136+8*int(who!=kicker)+4*int(wall!=0)+2*int(flank>0)+bend;
				evaluate(k,unit({double(k.x),double(k.y)}),0,who,slot);
			}
		}
	}
	if(shot.t) {
		double v=clip(shot.guaranteed/190.,-8,1.8)+clip(shot.reactive/300.,-6,2)+.5;
		
		Pass p={shot.k,kicker,shot.t,{12200.,4000.},v,shot.guaranteed,shot.reactive};
		consider(describe(s,kicker,p,1,1000,1000),84);
	}
	if(canWait) {
		double near=std::min(norm(s.b.pos()-s.p[2].p),norm(s.b.pos()-s.p[3].p));
		double v=2.4+clip((near-1080.)*.003,-5.,1.);
		Pass p={{0,0},kicker,2,s.b.pos(),v,near-600.,near-600.};
		consider(describe(s,kicker,p,2,300,near-600.),85);
	}
	int order[158],count=0;
	for(int j=0;j<158;++j)if(used[j]) {
		auto& o=bin[j];
		if(!o.kind)o=describe(s,kicker,o.pass,0,geom[j][0],geom[j][1]);
		o.score=.13*clip(o.prior,-10,6)+learned(o.f);
		o.admission=admissionFeatures(s,path,o,kicker,firstTouch);
		o.proposal=calibratedAdmission(o.admission);
		order[count++]=j;
	}
	std::sort(order,order+count,[&](int a,int b){return bin[a].score>bin[b].score;});
	int source[3],sourceCount=0;
	for(int j=0;j<count && sourceCount<3;++j) {
		int idx=order[j];const auto& base=bin[idx];if(base.kind || base.pass.t>24)continue;
		bool distinct=true;
		for(int k=0;k<sourceCount;++k){const auto& earlier=bin[source[k]].pass;
			if(earlier.who==base.pass.who && sq(earlier.q-base.pass.q)<std::pow(670.+230.*searchControl[0],2))distinct=false;}
		if(distinct)source[sourceCount++]=idx;
	}
	for(int b=0;b<sourceCount;++b){
		const auto p=bin[source[b]].pass;V velocity={double(p.k.x),double(p.k.y)};
		double speed=norm(velocity);if(speed<135.)continue;
		V u=unit(velocity),v={-u.y,u.x};
		for(int dir:{-1,1})for(int variant=0;variant<4;++variant) {
			double phase=firstTouch?1.:-1.;
			double small=16.+7.*searchControl[1]+4.*phase*searchControl[2];
			double wide=32.+13.*searchControl[3]+7.*phase*searchControl[4];
			double lateral=dir*(variant<2?small:wide);
			double push=variant==0?9.*searchControl[5]:(variant==1?-28.+15.*searchControl[6]:(variant==2?15.+12.*searchControl[7]:-51.+24.*searchControl[8]));
			V trial=velocity+v*lateral+u*push;
			if(trial.x<(-.045-(s.b.x>9200?.52:0.))*norm(trial))continue;
			double power=std::min(800.,norm(trial));V direction=unit(trial);
			evaluate(impulse(direction,power),direction,power>=700.?0:(power>510.?1:2),p.who,152+2*b+int(dir>0));
		}
	}
	for(int j=152;j<152+6;++j)if(used[j]){
		auto& z=bin[j];const auto& prior=bin[source[(j-152)/2]].pass;
		if(sq(z.pass.q-prior.q)<std::pow(90.+48.*searchControl[9],2) && z.pass.t==prior.t && z.pass.full<prior.full+35.+24.*searchControl[10])continue;
		z=describe(s,kicker,z.pass,0,geom[j][0],geom[j][1]);
		z.score=.13*clip(z.prior,-10,6)+learned(z.f);z.admission=admissionFeatures(s,path,z,kicker,firstTouch);
		z.proposal=calibratedAdmission(z.admission);
		order[count++]=j;
	}
	std::sort(order,order+count,[&](int a,int b){return bin[a].score>bin[b].score;});
	int selected[16],ns=0;
	for(int i=0;i<count && ns<5;++i) {
		auto& o=bin[order[i]];
		bool duplicate=false;
		for(int m=0;m<ns;++m) {
			auto& other=bin[selected[m]];
			if(o.kind==0 && other.kind==0 && o.pass.who==other.pass.who &&
			   std::abs(o.pass.t-other.pass.t)<3 && sq(o.pass.q-other.pass.q)<370.*370.)duplicate=true;
		}
		if(!duplicate)selected[ns++]=order[i];
	}
	for(int add=0;add<2;++add){
		int best=-1;double highest=-1e18;
		for(int i=0;i<count;++i){
			int index=order[i];auto& z=bin[index];
			if(z.kind || std::find(selected,selected+ns,index)!=selected+ns)continue;
			bool nearby=false;
			for(int m=0;m<ns;++m){auto& other=bin[selected[m]];if(!other.kind && other.pass.who==z.pass.who && std::abs(z.pass.t-other.pass.t)<2 && sq(z.pass.q-other.pass.q)<270.*270.)nearby=true;}
			if(nearby)continue;
			double v=(.66+.28*s.adaptive+.38*knobs[14])*z.proposal+.42*z.score+.0012*clip(z.pass.full,-520.,450.);
			if(v>highest){highest=v;best=index;}
		}
		if(best>=0)selected[ns++]=best;
	}
	int reserve=-1;double reserveScore=-1e18;
	for(int i=0;i<count;++i) {
		int j=order[i];const auto& o=bin[j];
		if(o.kind!=0 || std::find(selected,selected+ns,j)!=selected+ns)continue;
		double v=.45*o.score+.0035*clip(o.pass.full,-800,750)+.002*clip(o.f[13]*650,-480,500)
				 +.0004*(o.pass.q.x-s.b.x)+.42*(o.pass.who!=kicker);
		if(v>reserveScore){reserve=j;reserveScore=v;}
	}
	if(reserve>=0 && ns<8)selected[ns++]=reserve;
	int refined=-1;double refinedMerit=-1e18;
	for(int j=0;j<count;++j){int idx=order[j];if(idx<152||std::find(selected,selected+ns,idx)!=selected+ns)continue;
		auto& z=bin[idx];const auto& p=bin[source[(idx-152)/2]].pass;
		double merit=.82*z.score+(.41+.27*searchControl[11])*z.proposal+.0018*clip(z.pass.full-p.full,-370.,385.);
		if(merit>refinedMerit){refined=idx;refinedMerit=merit;}
	}
	if(refined>=0&&ns<9)selected[ns++]=refined;
	if(firstTouch) {
		auto add=[&](int j){if(j>=0 && ns<11 && std::find(selected,selected+ns,j)==selected+ns)selected[ns++]=j;};
		if(used[85])add(85);
		for(int side:{-1,1}) {
			int best=-1;double bestScore=-1e20;
			for(int i=0;i<count;++i) {
				int j=order[i];auto& o=bin[j];
				if(o.kind!=0 || side*o.pass.k.y<480 || o.pass.full< -280)continue;
				if(std::find(selected,selected+ns,j)!=selected+ns)continue;
				double v=.38*o.score+.003*clip(o.pass.full,-200,750)-.001*std::abs(o.pass.k.x);
				if(v>bestScore){bestScore=v;best=j;}
			}
			add(best);
		}
	}
	if(firstTouch)for(int sign:{-1,1}) {
		int nominee=-1;double quality=-1e12;
		for(int j=112;j<136;++j)if(used[j] && sign*bin[j].pass.k.y>0 && std::find(selected,selected+ns,j)==selected+ns){
			auto& o=bin[j];double v=o.score+.0013*clip(o.pass.full,-600.,530.)+.0008*(o.pass.q.x-s.b.x)-.036*o.pass.t;
			if(v>quality){nominee=j;quality=v;}
		}
		if(nominee>=0 && ns<15)selected[ns++]=nominee;
	}
	if(s.left<=34 && used[84] && std::find(selected,selected+ns,84)==selected+ns) {
		if(ns<11)selected[ns++]=84;else selected[10]=84;
	}
	int alternateSlot=-1;
	if(!firstTouch && ns<15 && s.left>18) {
		double closest=std::min(norm(s.p[2].p-s.b.pos()),norm(s.p[3].p-s.b.pos()));
		if(closest<2570.) {
			int nominee=-1;double top=-1e19;
			for(int j=0;j<count;++j) {
				int idx=order[j];const auto& z=bin[idx];
				if(z.kind || std::find(selected,selected+ns,idx)!=selected+ns)continue;
				double separation=2400.;
				for(int m=0;m<ns;++m){const auto& other=bin[selected[m]];
					if(!other.kind && z.pass.who==other.pass.who)separation=std::min(separation,norm(z.pass.q-other.pass.q)+70.*std::abs(z.pass.t-other.pass.t));}
				if(separation<320.)continue;
				double v=.68*z.proposal+.44*z.score+.00085*std::min(separation,1280.)+.0013*clip(z.pass.full,-550,600);
				if(v>top){top=v;nominee=idx;}
			}
			if(nominee>=0){alternateSlot=ns;selected[ns++]=nominee;}
		}
	}
	int paceSlot=-1;
	if(!firstTouch && ns<15){
		int top=-1;double best=-1e20;
		for(int i=0;i<count;++i){int ix=order[i];const auto& z=bin[ix];
			if(z.kind || std::find(selected,selected+ns,ix)!=selected+ns || z.pass.full< -460.)continue;
			double dx=z.pass.q.x-s.b.x;
			double value=.53*z.score+.32*z.proposal+.00135*clip(dx,-900,3600)-.14*z.pass.t
			  +.0019*clip(z.pass.full,-650,470)+.60*(z.pass.who!=kicker && z.pass.q.x>8400.);
			if(s.stagnant>=1)value+=.0009*clip(dx,-500,2300)+.50*(z.pass.who!=kicker);
			if(value>best){top=ix;best=value;}
		}
		if(top>=0){paceSlot=ns;selected[ns++]=top;}
	}
	bool finalists[16]{};double estimate[16]{};
	for(int j=0;j<ns;++j) {
		auto& o=bin[selected[j]];o.brief=briefFeatures(s,path,kicker,o,j,firstTouch);
		estimate[j]=.48*o.score+briefValue(o.brief)+(.18+.30*s.adaptive+.19*knobs[14])*o.proposal;
		if(o.kind)finalists[j]=true;
	}
	constexpr int searchWidth=4; // PHYSICAL_WIDTH
	if(searchWidth>0) {
		for(int slot=0;slot<searchWidth+(firstTouch?3:0);++slot) {
			int best=-1;double value=-1e30;
			for(int j=0;j<ns;++j)if(!finalists[j] && estimate[j]>value){best=j;value=estimate[j];}
			if(best<0)break;
			finalists[best]=true;
		}
	}
	if(alternateSlot>=0) {
		finalists[alternateSlot]=true;
		int best=-1;double merit=-1e12;
		for(int i=0;i<ns;++i)if(!finalists[i] && estimate[i]>merit){best=i;merit=estimate[i];}
		if(best>=0)finalists[best]=true;
	}
	if(paceSlot>=0)finalists[paceSlot]=true;
	double optimum=-1e18;int chosen=-1;
	for(int m=0;m<ns;++m) {
		try {
		auto& o=bin[selected[m]];
		spend(2);
		if(searchWidth && !finalists[m])continue;
		double extra=0;Leaf nearLeaf,markLeaf;
		if(o.kind==0) {
			extra=preview(s,kicker,o,0,nearLeaf);markLeaf=nearLeaf;
			if(m<4 && extra> -3.4) {
				double other=preview(s,kicker,o,2,markLeaf);
				extra=.78*std::min(extra,other)+.22*std::max(extra,other);
			}
			extra+=.0042*std::min(0.,o.pass.full+20)+.00065*clip(o.pass.full,0.,340.);
		} else if(o.kind==1) {
			extra=clip(o.pass.full/122.,-6.,.3)+clip(o.pass.lag/750.,-1.,.6);
		} else extra=-.8;
		double merit=o.score+.63*tactical[0]*extra;
		if(o.kind==0) {
			merit+=.005*(tactical[1]-1.)*std::min(0.,o.pass.full+35.);
			merit+=.71*(tactical[2]-1.)*clip((o.pass.q.x-s.b.x)/1800.,-.65,1.8);
			merit-=.12*(tactical[3]-1.)*o.pass.t;
			merit+=1.05*(tactical[6]-1.)*(o.pass.who!=kicker);
		} else if(o.kind==2)merit+=1.5*(tactical[5]-1.);
		o.merit=merit;o.searched=true;
		int at=0;
		for(int idx:{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,20,21,24,25,52})o.post[at++]=o.f[idx];
		o.post[at++]=float(clip(o.score,-8.,8.)/3.);o.post[at++]=float(clip(extra,-7.,6.)/3.);
		o.post[at++]=float(m)/7.f;o.post[at++]=float(clip(o.prior,-9.,6.)/4.);
		for(auto x:nearLeaf.z)o.post[at++]=x;
		for(auto x:markLeaf.z)o.post[at++]=x;
		o.continuation=continuationFeatures(s,path,o,kicker);
		if(!o.kind) {
			Ball free=s.b;free.vx=o.pass.k.x;free.vy=o.pass.k.y;
			int finalX=s.b.x+(free.vx<0?-1:1)*trajectory.distance[std::min(800,std::abs(free.vx))][48];
			if(std::min(finalX,s.b.x)<1300 || std::max(finalX,s.b.x)>10700){
				for(int k=1;k<=48;++k){int e=advance(free);if(e){o.neutralEnd=e;o.endTick=k;break;}}
			}
			o.hazard=boundaryFeatures(s,path,o,kicker);
		}
		double stand=(1.+.36*knobs[2])*postValue(o.post),res=(1.+.36*knobs[3])*continuationValue(o.continuation);
		double normal=merit+stand,special=merit+res;
		double window=clip((s.adaptive-(.075+.075*knobs[0]))/(.64+.29*knobs[1]),0.,1.);
		merit=(1.-window)*normal+window*special;
		if(firstTouch) {
			std::copy(o.post.begin(),o.post.end(),o.opening.begin());int j=NS;
			for(int idx:{16,17,18,19,20,21,24,25,26,27,28,29,30,31,38,39})o.opening[j++]=o.f[idx];
			o.openPrior=merit;
			double lhs=openValue(o.opening),rhs=altOpen(o.opening);
			normal+=lhs;special+=rhs;
			double blend=clip(.30+.28*knobs[4]+(.70-.25*knobs[4])*window+(.14+.12*knobs[5])*std::exp(-.30*s.age),0.,1.);
			merit+=(1.+.34*knobs[6])*((1.-blend)*lhs+blend*rhs);
		}
		o.normalMerit=normal;o.responseMerit=special;
		std::copy(o.post.begin(),o.post.end(),o.policy.begin());int nd=NS;
		auto policyInput=[&](double v){o.policy[nd++]=float(clip(v,-4.,4.));};
		for(int ix:{16,17,18,19,20,21,22,23,26,27,30,31,42,43})policyInput(o.f[ix]);
		policyInput(s.adaptive);policyInput(s.age/26.);policyInput(firstTouch);policyInput(stand/4.);policyInput(res/4.);
		policyInput(normal/5.);policyInput(special/5.);policyInput((special-normal)/5.);policyInput(window);policyInput(merit/5.);
		o.teacher=merit;
		merit+=(1.+.64*knobs[7])*policyValue(o.policy);
		if(!o.kind)merit+=knobs[8]*.0025*clip(o.pass.full,-550.,380.)+knobs[9]*.30*clip((o.pass.q.x-s.b.x)/1800.,-.5,1.8);
		if(o.kind==1)merit+=knobs[10]*.72;
		if(!o.kind){
			double logit=boundaryRisk(o.hazard);
			double p=1./(1.+std::exp(-clip(logit,-12.,7.)));
			merit-=12.0*std::max(0.,p-.010);
		}
		if(!o.kind){merit-=5.6*returningBallRisk(s,path,o.pass,kicker);
			if(o.neutralEnd<0 && o.endTick-o.pass.t<3 && o.pass.q.x>10900)merit-=1.2;}
		o.duelRank=merit;int ar=0;auto af=[&](double v){o.arm[ar++]=float(clip(v,-4,4));};
		af(merit/5.);af(o.score/4.);af(extra/4.);af(stand/4.);af(res/4.);
		af(o.pass.full/750.);af(o.pass.lag/690.);af(o.pass.t/17.);af(o.pass.k.x/790.);af(o.pass.k.y/790.);
		af((o.pass.q.x-s.b.x)/2500.);af((o.pass.q.y-s.b.y)/2700.);af(o.pass.who==kicker);
		af(o.post[24]);af(o.post[40]);af(o.post[29]);af(o.post[45]);af(o.proposal/4.);
		af(s.adaptive);af(s.age/29.);af(firstTouch);af(o.kind);af((s.b.x-8200.)/2400.);af(std::abs(s.b.y-4000.)/2600.);
		if(s.left<=42) {
		double originalMerit=merit;
		o.earliest=o.kind==1?o.pass.t:(o.kind==2?1+fastestFinish(s.b.x):o.pass.t+fastestFinish(o.pass.q.x));
		if(s.left<=42) {
			int remain=s.left-o.earliest;
			double urgency=clip((43.-s.left)/21.,0.,1.);
			if(!o.kind && o.pass.q.x<10800)merit-=urgency*.32*std::max(0.,5.-remain);
			merit-=urgency*.92*std::max(0.,double(-remain));
			if(o.kind==1 && o.pass.t<=s.left)merit+=urgency*.42*std::max(0.,8.-remain);
			if(o.kind==2)merit-=urgency*.19;
		}
		{
		auto& a=o.timeFeatures;int ti=0;auto putTime=[&](double v){a[ti++]=float(clip(v,-4.,4.));};
		for(int j:{0,1,2,3,4,8,9,13,14,18,23,24,25,28,29,30,31,40,41,45})putTime(o.post[j]);
		putTime(originalMerit/5.);putTime(o.score/4.);putTime(stand/4.);putTime(res/4.);
		putTime((o.pass.q.x-s.b.x)/2500.);putTime(std::abs(o.pass.q.y-4000.)/2400.);
		putTime(o.pass.full/800.);putTime(o.pass.lag/800.);putTime(o.pass.t/18.);putTime(o.kind);
		putTime(s.adaptive);putTime(s.age/27.);putTime(firstTouch);putTime(o.pass.who==kicker);
		putTime((s.b.x-8200.)/2500.);putTime(o.earliest/23.);putTime(s.left/32.);
		putTime((s.left-o.earliest)/14.);putTime((s.left-o.pass.t)/22.);putTime((s.left-o.earliest-6.)/14.);
		}
		if(s.left<=42)merit+=clip((43.-s.left)/14.,0.,1.)*(1.85*remainingValue(o.timeFeatures));
		}
		if(merit>optimum){optimum=merit;chosen=selected[m];}
		} catch(const Exhausted&) {
			if(chosen<0)throw;
			limit.armed=false;
			break;
		}
	}
	if(chosen>=0 && s.left>42){
		int original=chosen;const auto& current=bin[original];double best=0.;
		for(int j=0;j<ns;++j){int idx=selected[j];auto& rival=bin[idx];
			if(idx==original || !rival.searched || current.duelRank-rival.duelRank>2.75)continue;
			if(!rival.kind && !current.kind && rival.pass.who==current.pass.who &&
			   sq(rival.pass.q-current.pass.q)<105.*105. && std::abs(rival.pass.t-current.pass.t)<=1)continue;
			double delta=duelValue(pairRow(rival.arm,current.arm))-duelValue(pairRow(current.arm,rival.arm));
			double gain=.75*delta+.26*clip(rival.duelRank-current.duelRank,-3.,0.)-.075;
			if(gain>best){best=gain;chosen=idx;}
		}
	}
	if(chosen>=0 && !firstTouch){chosen=lateExit(s,bin.data(),order,count,chosen,kicker);chosen=checkedThirdPass(s,bin.data(),order,count,chosen,kicker);}
	if(chosen>=0 && !firstTouch)chosen=screenPass(s,bin.data(),order,count,chosen,kicker);
	if(chosen>=0)best=bin[chosen];
	return best;
}
inline V support(const Frame& s,int runner,V q,int t) {
	int mate=1-runner;
	double side=q.y<3960?1.:(q.y>4040?-1.:(s.p[runner].p.y<4000?-1.:1.));
	V best; double value=-1e18;
	for(double x: {q.x+1100.,q.x+2500.,q.x+4000.,10700.,11200.})for(double lateral:{-1400.,-650.,0.,800.,1650.}) {
		V target={clip(x,3800,11200),4000.+side*lateral};
		double sep=norm(target-q);V ray=target-q;
		double openness=3000,unmarked=3000;
		for(int i=2;i<4;++i) {
			V def=s.p[i].p+s.p[i].v*tab.drift[std::min(t,10)];
			double at=clip(((def-q).x*ray.x+(def-q).y*ray.y)/std::max(1.,sq(ray)),0.08,0.95);
			openness=std::min(openness,norm(def-(q+ray*at)));
			unmarked=std::min(unmarked,norm(target-def));
		}
		double arrival=norm(target-q)/650.;
		int horizon=std::clamp(int(t+arrival+.5),1,H);
		double attainable=norm(target-s.p[runner].p-s.p[runner].v*tab.drift[horizon])-tab.radius[horizon]-460.;
		V enemy[2];
		for(int i=0;i<2;++i)enemy[i]=s.p[i+2].p+s.p[i+2].v*tab.drift[std::min(t,12)];
		int chase=sq(enemy[0]-q)<sq(enemy[1]-q)?0:1;
		enemy[chase]=enemy[chase]+limited(q-enemy[chase],tab.radius[std::min(t,12)]*.65);
		double lane=4000, shot=4000;
		for(V def:enemy) {
			double at=clip(((def-q).x*ray.x+(def-q).y*ray.y)/std::max(1.,sq(ray)),.05,1.);
			lane=std::min(lane,norm(def-(q+ray*at))-12.*at*at*arrival*arrival);
			V targetGoal={12230.,def.y>4000?3060.:4940.};
			V jump=targetGoal-target;
			double along=clip(((def-target).x*jump.x+(def-target).y*jump.y)/std::max(1.,sq(jump)),0.,1.);
			shot=std::min(shot,norm(def-(target+jump*along)));
		}
		double d=norm(target-s.p[runner].p-s.p[runner].v*5.);
		double score=weights[7]*.00066*target.x+weights[8]*.00065*std::min(openness,1800.)
			 +weights[9]*.00045*std::min(unmarked,2200.)-weights[10]*.00024*d
			 -weights[11]*.00060*std::abs(sep-2850.)
			 +weights[12]*.00044*side*(target.y-4000.)
			 -.0013*std::max(0.,1500.-norm(target-s.p[mate].p))
			 +weights[13]*.00049*clip(lane,-1100,1900)+weights[14]*.00039*std::min(1500.,shot)
			 -weights[15]*.00035*std::max(0.,attainable);
		if(score>value){value=score;best=target;}
	}
	return best;
}
inline V supportDrive(const Frame& s,int runner,V receive,int time) {
	auto& p=s.p[runner];
	V q=support(s,runner,receive,time);
	double deficit=receive.x-p.p.x;
	if(deficit>1700)q.x=std::max(q.x,std::min(11170.,receive.x+1700.+.17*deficit));
	int k=std::clamp(int(3.+norm(q-p.p)/410.),4,15);
	return limited((q-p.p-p.v*tab.drift[k])*(tactical[4]/tab.act[k]),40.);
}
constexpr int NR=42;
struct RunOption {V a;std::array<float,NR> f{};double prior=0;};
alignas(32) float runnerW0[1176];
const int fixed_runnerW0=expandRice(
"UeUj2<nyjI_OMpczX_Ps{M9@;<>SIgd`y<eYxAiMpTQ*qZ$<yEH{6QTVr&rrKBc5Qp@9JtTdggercl1>6*ZWnEnN5@FL(QhIVD5sh7GwlF^0gWX@r;PS5pnG6+bE0lylP&`Hy`IT)2lUN8ItzRQgbPq{%z1r7bib;Eoud=J}YNEL<F3J~^KEO(y22%;Xxkd<MBU2+I>!`v)rBA(i5#E5Bl8D4@Hh-Ykn4+C1&8|gG0UBme3J!s%H~ulZ/x#;$y(#6@X--bVZ*^$5<~JWo-QKKIs5WNlt72*r2w;=dovOwOYuZ7}q00w/+SDa0L$5u`OZGeDN*gZ#HR^RcyO7auB*!l1_nZK!5Rm^RB{(<`cMn+wXprh6C0L5OQO7F}5Sv{ctw`JgG-ly31!!}{YB-pDf&LlQ!/yxr%>V=wdq1V@o^-$&#tH/C(`<+-IUlIpIsFiTe9-v<8`)k3VgRQwc/S1+2DpEu!k395*43MaFWXn&c-f}fgmz5*d(wgy6aD0Mq)VCNlmLjkrJ$hC~mKCbLzfhn+$7/eSvyT}b`t`vK;F+bbs^>Wfaws)8PL&kHL*Z0_Xrd3V*YWtQ6Z91lxn#s7J$d#MdHD_Wi`7TeGIS6-(SDYCuQPvcbU&QRiACD!lyTEe+h=xFd(sWO8iTSpC5uE4-P5C`6_{)ERrGd)MxK5VOxmPJqOXxaq2/sGs<^Uoe-ppqhA)^#bwy`S/-eBAke8BI7f8uDUxa7IE}2T5Px*xdGf2IAPzI+9xo@jkN=sv!0dv8d*VE=$Ww!6!eOXDkk_px#mCF-g4c9J|y6UW0K6|<WSRu4mO;-Afrr;~IYx;~CEd~6!p9y*K(lfPg32(13MF34AvQe01*|<_BDd^C^mrwgvPq!&bA<cz5UN@8=_^84wMdB6Yjopsq8pW@il=h@~C5fkxw#!CQPTxQ$$r(Ij~^KAB%>)}uuf/H_X+WZUQ)9TaxH9P^-cxQ)r71F||LF9v69`(EQyshvv>fVgO*1zCDtY)P)SYhzn8G_Tw33@@0;wawr-l>K2sM~`P-sDOlO`BKix-*F3gf1raZt/h8Z_l*kV!77+56frC{=sI/UT^C&B+nn*z#CXL%ViSm@@2V3J5Pw(*zwJ&wSl_8<Dkx)mbzHDx4BhYZ;L=/9J$@rqy86++&8hBBwzLZh`(@mVln#RQ0pdl$XeRui_u8V{^|LW)0viQ|FK<6fJRt@RFj7n}17Ntzwpuu{ldfc`5|2rVMzai@>JWWYJb}~%}-DF^{/)3<m2>P{p)Kba3B8<D_Fys#={u+g1bo;-)=`cHI*C9>P*}1@>Fin;LR5nvL4NkeVd{^^}ge1SIM{xvytv7g-du)PZ&IGQO*A9a>aAXiO%cu=RrC60y*aV$-m~607dO~xG+)~j9&o&nW-Q5eTIAJprp%YpG}J/9NI>589Py7}7428u9PNs4rN2I-h(r;aaGe!!(p>oEK<)_i=w!+!)FFbuE|H;&M}5-qwov3>wx(T&Q-at=#9ZgalEFqB7<^Eom8@baehB_ay`va_zp-<fm*`A&S9b4+HcO<rnwCV2Ajr^MtuZvgU}3xgp}nJJ;jCk|aTjY5q8/XHXwb9XKq6~i#%UGrMI@<sXGX+Bh(fZH!i`0))OfqnTb-)+koK>yT#2_7fqreguDSS_nctd<v^S&<N|+Z%`<AA`H(me%`uZ0SyL$ktU6fQZ/=z&KdMIowgePete/aO!{&vzV15OT3^jk9z2S3ij7u30@uUxfWH8%B%byH5aoA1b)L38TrcR0zV;ID=_umI22Ch@1Ah);Frvr{/6=-}+XERZ~-J}3qf$&>BqVwK&$Y$q%3A$&3jxUBy`@YmK^(2zV!N4F=WZT_1g@7ftjFeHDmG9=DnX$_X4V7lQg>qmw9pSdQU%G7zgd&DNHKUBmB3r|-8eweqm)+;Xguk!X*bNMZYa4+!ExQ7uc/!!35xsDV1OT3lXAn@r`7}z2%</GS2dXNdlQ#^4jrKv=nxYwIXEXsi;4V0wo{jfHlo#n1q0<+ksb+I!oqk4*D^2Z5Q1{)CyvrJJNu8P70pogY`r=i<Vcj}<->Wm5+u~o#$XWdXkpi-++Ocfv-#*S820O$>ZndUhU<=Kqs#QGXuyjz5EEw5bZNwTO-XImCf%H*N4qhQe1(EX$IE+xx%|2^Pq>Vzs4&fDyPy&N=rJxyPb%;ziBNZQk07DoHP|x5=4IvH_$nyy(`){FdUU`ah&JF*u+`70*pn/NZ&;nM>-@C93L*Gz>eAkY~iKzHT(d2vc>c&VAps0e^V5(n{my!kM!6^ML>44;fqT|CDV1$6iv&e(!sP!>Z<n4)Z{!XPNV>^CpOOXGVziQ^kiMd=qB^+ZTc5t)#msNTAaUM<DA^hVc2hh#rQt``k(C-($FY)^=Z`_>b{TD4y3ty^2CIz6X)Ol^WF6qC-x@kq7)*sGZ5`s0z2%@=4O-bP/GSc7iypD>dUrP;j^|sp&1FaSr4^X{}&6eWyZ=dK=`;_1)7*XLp|z1vomihUEpk/<x7C>yLYTk7kFZTBRUB/R!J7m|!CO>i*dGyo{pOGqjC;6Ot$A3|fRPBC#k`=AOpH~2fAZ9f<$B/9RCH}u@&x<`W+MKN!vTV1RO#`O%6$^8)FlsU~&9e}g5(f_P<i@wq@YgyANKhZ|1l8)trFt#*1Jh5<&7c4P",runnerW0,12,0x1p-14f);
alignas(32) float runnerB0[28];
const int fixed_runnerB0=expandRice(
"8nA$_Ls=uUrM%`EwWeu8f*zR~7lO^PP(MNO&ktw-tx2d*>98cQcDgtr|O&bKEo-)WVHDOb_Z)<=",runnerB0,14,0x1p-17f);
alignas(32) float runnerW1[560];
const int fixed_runnerW1=expandRice(
"(TJy)io%HHIXpW2s~%OLj1j~ZnWDo=^^L5sVqc<MIng/B*YHh2J4d8w^FZ|;93go#N%pwhFK@5AptkS-g_!wDE#zWgu<SE9U9(G3PAO3E&K(/@F4AQTI<A;e6++x<3S}2|DFOKU(#c~P3hZOz2&k6@2XDl_ODJPG%0b=n_F7&*(J;rSO07@4SL*<3e|q(X6{`0)dPUFr0vg~`6KYMa{qV_D|rV&w*wCXm&/lYTTe7v5_*m>UyKw$GJ9/=w1RK7Jxc61IV07;nkkwR0JZ@A*Cqyia8*$Nka`EtCe^2/Dk{z2xsF*B/n_9(Lo7+uL0T5+`NI/=;yH~J6%Nz^RcqwRRYPa_6EQmo)Qle5C(/29I<oE|}&V<O>GDWQHZs7XEamRpLSSVH)bZ4&iTnK474j<%g*kYu^^=qJKKSalGGB+amPTSJlayq<J%`>KEG<sU2ym|^YIWcwMv*S%+`j32nig`KOg%gOFJRWX>NP;{N8-somjKv5%Y/^(_Ye^jxhOAN-@$ZpDlx9SIC@Q2WM1fPpT2`cv8!;mR8K#oPG$G&kh|EYh_n;>P;&r~buzk8=4@3i$#&s;0S>d1RcGas%0fX4!tzd2J#OotiO%!f8ZWaPf`ETht_#jYE2*BAN!!sk/<}8k;ha>#GpEC+(qQ8p-k%+fsj4~WsUU(xo#C;!dvhX_O2HiL-zMU0xU~+!<d2@w;HjoJ!gaelryN6`36>m#*>8KZi6M;Gm6$j@~rBUpa9F}y<XC^JbAs%pgNA0JBM4w)%xOW%R>M#bEJp5!rC8-F48I7bYv`1$J_+JM!2fA^<r-k1ah*H~Z<OvFwFo6PoH/M)DT8Xud+YW2d>09zyTvddH4v&`J7f}-uL4)xZ5Vn&$4g*V^w_Go)Sc3i=_v<w3>QA8j5vXx8CJC~Wqbz)teQ^3~mB9pK6C5IF&AGvhbKaV$;Yw$Ku<xrupR;vpbZWcB80*H_uD0CZ@g>PRNZV|JUYq-B*53J)T$$USd)QoJ=rKECcwx9rtCP|Q=``hB*3fk!w6ZUdgC/rIE|~kM^lX$3ku+*_B>r>att4&KP{leFnj}i+qJH-Pw=I+FJw<^r*1fEE9Q5bw)5!tVv%&Slt-;o/d48_CWt>oPS39C$y~+_($wdl=vwY-a7UW!6Qyh{#5KwVk</0G$_n{@u7+v=jI8<T-i5sC0A>+R/W`AWpm/R*ZG-iu6%jy;rD&3VhJg|k)wF/m<c!F/|7UW}{p;Bcm|bfqkh_xs8`_Zf9vx@F0yCn{zJ^I7KKaRP3iYQ=w#EYjBz-SR#3M(_GHZpS(egFUf",runnerW1,13,0x1p-14f);
alignas(32) float runnerB1[20];
const int fixed_runnerB1=expandRice(
"q;q2Wk1EVWOU8LQ;=r;l)f8!(D{m1-UngP1FM~T_%9Yt~aMS<*",runnerB1,13,0x1p-16f);
alignas(32) float runnerW2[20];
const int fixed_runnerW2=expandRice(
"X+B)R-a7E@2P+RND|!chCQNI1nf^!Kb$31LPsxG;VL3@k-`Qjh",runnerW2,14,0x1p-14f);
alignas(32) float runnerB2[1]={0x1.55d23p-3f};
inline double runValue(const std::array<float,NR>& f) {
	alignas(32) float a[28],b[20];
	std::copy_n(runnerB0,28,a);
	for(int j=0;j<42;++j)for(int i=0;i<28;++i)a[i]+=f[j]*runnerW0[j*28+i];
	for(float& x:a)x=std::max(0.f,x);
	std::copy_n(runnerB1,20,b);
	for(int j=0;j<28;++j)for(int i=0;i<20;++i)b[i]+=a[j]*runnerW1[j*20+i];
	float z=runnerB2[0];for(int i=0;i<20;++i)z+=runnerW2[i]*std::max(0.f,b[i]);
	return 0.7000000*z;
}
inline V runChoice(const Frame& s,Memory& mem,int runner,V q,int t,V baseline,bool kickNow) {
	if(limit.spare)return baseline;
	if(mem.runLeft>0 && mem.runWho==runner && !kickNow) {
		--mem.runLeft;
		return mem.baseRun?baseline:V{mem.runVector.x,s.flip?-mem.runVector.y:mem.runVector.y};
	}
	auto& p=s.p[runner];auto& mate=s.p[1-runner];
	int closest=norm(s.p[2].p-q)<norm(s.p[3].p-q)?2:3;
	double side=q.y<4000?-1.:1.;if(q.y==4000)side=s.p[closest].p.y<4000?1.:-1.;
	double xAim=clip(std::max(q.x+1850.,p.p.x+1250.),3800,11280);
	double opposite=-side;
	V channel=unit(V{xAim,4000.+opposite*1400.}-p.p-p.v*5.)*40.;
	V inside=unit(V{clip(q.x+2500.,4500,11340),4000.+opposite*400.}-p.p-p.v*4.)*40.;
	V overlap=unit(V{clip(q.x+2150.,4300,11180),clip(q.y+side*650.,1830,6170)}-p.p-p.v*5.)*40.;
	V screen=unit(V{clip(s.p[closest].p.x+950.,std::min(11350.,q.x+650.),11350),4000.+opposite*850.}-p.p-p.v*5.)*40.;
	V split=unit(V{xAim,4000.+opposite*2050.}-p.p-p.v*4.)*40.;
	V shortLine=unit(V{clip(q.x+650.,4700,11050),4000.+opposite*900.}-p.p-p.v*6.)*40.;
	V opts[10]={baseline,{40.,0.},channel,inside,overlap,screen,split,shortLine,limited(p.v*(-.16),40.),{}};
	double best=-1e20;int index=0;
	for(int i=0;i<10;++i) {
		V a=opts[i],next=p.p+p.v*tab.drift[4]+a*tab.act[4],vel=p.v*.6561+a*3.0951;
		int ht=std::clamp(t+4,4,18);
		V arrive=next+vel*tab.drift[ht-4];
		V ray=arrive-q;
		double lane=4000,mark=4000;
		for(int j=2;j<4;++j) {
			V d=s.p[j].p+s.p[j].v*tab.drift[std::min(ht,12)];
			double u=clip(((d-q).x*ray.x+(d-q).y*ray.y)/std::max(1.,sq(ray)),.02,1.);
			lane=std::min(lane,norm(d-(q+ray*u)));
			mark=std::min(mark,norm(d-arrive));
		}
		RunOption o;o.a=a;
		auto& f=o.f;int n=0;auto add=[&](double x){f[n++]=float(clip(x,-4,4));};
		add((q.x-7800.)/3200.);add(side*(q.y-4000.)/2200.);add(t/16.);add(runner==0);
		add((p.p.x-q.x)/3200.);add(side*(p.p.y-q.y)/2400.);add(p.v.x/330.);add(side*p.v.y/330.);
		add((mate.p.x-q.x)/2500.);add(side*(mate.p.y-q.y)/2000.);add(mate.v.x/330.);add(side*mate.v.y/330.);
		for(int j:{closest,5-closest}) {
			add((s.p[j].p.x-q.x)/2400.);add(side*(s.p[j].p.y-q.y)/2000.);
			add(s.p[j].v.x/330.);add(side*s.p[j].v.y/330.);add(s.press[j-2]);
		}
		add(a.x/40.);add(side*a.y/40.);add((a.x-baseline.x)/40.);add(side*(a.y-baseline.y)/40.);
		add((arrive.x-q.x)/2800.);add(side*(arrive.y-q.y)/2200.);add(vel.x/330.);add(side*vel.y/330.);
		add(lane/1600.);add(mark/1800.);add(norm(ray)/2800.);add(std::min(arrive.y,8000.-arrive.y)/2100.);
		add(i==0);add(kickNow);add(std::min(s.age,60)/30.);add((s.b.x-q.x)/2200.);
		add(side*(s.b.y-q.y)/2200.);add(s.b.vx/650.);add(side*s.b.vy/650.);add((11200.-arrive.x)/2700.);
		o.prior=i==0?.35:-.008*norm(a-baseline);
		double value=o.prior+runValue(o.f);
		if(value>best){best=value;index=i;}
	}
	mem.runWho=runner;mem.baseRun=index==0;mem.runLeft=3+int(std::lround(1.48*knobs[13]));
	mem.runVector={opts[index].x,s.flip?-opts[index].y:opts[index].y};
	return opts[index];
}
inline V separateRun(const Frame& s,int runner,V desire,V mateAccel,bool clearBall) {
	const auto& me=s.p[runner];const auto& mate=s.p[1-runner];
	V other[9],ball[9];
	Ball b=s.b;
	int last=8;
	for(int k=1;k<=8;++k) {
		other[k]=mate.p+mate.v*tab.drift[k]+mateAccel*tab.act[k];
		ball[k]={double(b.x+b.vx),double(b.y+b.vy)};
		if(advance(b)!=0){last=k;break;}
	}
	auto danger=[&](V a) {
		double cost=0;
		for(int k=1;k<=last;++k) {
			V here=me.p+me.v*tab.drift[k]+a*tab.act[k];
			double d2=sq(here-other[k]);
			if(d2<745.*745.)cost+=std::max(0.,745.-std::sqrt(d2))*(9.-.52*k);
			if(clearBall && sq(here-ball[k])<515.*515.)cost+=std::max(0.,515.-norm(here-ball[k]))*(6.-.30*k);
			cost+=3.5*(std::max(0.,1050.-here.y)+std::max(0.,here.y-6950.)+std::max(0.,here.x-11590.));
		}
		return cost;
	};
	double best=danger(desire);
	if(best<1.)return desire;
	V result=desire;
	for(int j=0;j<=24;++j) {
		V a=j<16?tab.dir[j*8]*40.:(j<24?tab.dir[(j-16)*16]*20.:V{});
		double score=danger(a)+3.4*norm(a-desire);
		if(score<best){best=score;result=a;}
	}
	return result;
}
struct Stopping {
	int travel[601]{},allowed[2401]{};
	Stopping() {
		for(int v=1;v<=600;++v) {
			int s=0,next=v;
			while(next>0){s+=next;next=next*9/10-38;}
			travel[v]=s;
		}
		int v=0;
		for(int gap=0;gap<=2400;++gap){while(v<600 && travel[v+1]<=gap)++v;allowed[gap]=v;}
	}
	int cap(double room)const{return room>2400?600:allowed[std::clamp(int(room),0,2400)];}
};
const Stopping stopTable;
inline V corridor(const Player& p,V a) {
	double left=340.,right=11655.;
	double sideRoom=std::min(p.p.y,8000.-p.p.y);
	if(sideRoom<1550)right=std::min(right,12000.-(1535.-sideRoom));
	double endGap=std::min(p.p.x,12000.-p.p.x);
	double near=std::max(1040.,1540.-endGap),far=8000.-near;
	double axLo=-stopTable.cap(p.p.x-left)-p.v.x,axHi=stopTable.cap(right-p.p.x)-p.v.x;
	double ayLo=-stopTable.cap(p.p.y-near)-p.v.y,ayHi=stopTable.cap(far-p.p.y)-p.v.y;
	V desired={clip(a.x,axLo,axHi),clip(a.y,ayLo,ayHi)};
	if(sq(desired)>1600 && (desired.y!=a.y || desired.x!=a.x)) {
		if(desired.y!=a.y && desired.x==a.x) {
			desired.y=clip(desired.y,-40,40);
			double cap=std::sqrt(std::max(0.,1600.-desired.y*desired.y));
			desired.x=clip(desired.x,-cap,cap);
		} else if(desired.x!=a.x && desired.y==a.y){
			desired.x=clip(desired.x,-40,40);
			double cap=std::sqrt(std::max(0.,1600.-desired.x*desired.x));
			desired.y=clip(desired.y,-cap,cap);
		}
	}
	return limited(desired,40.);
}
inline void dodgeKick(const Frame& s,Kick kick,V accel[2]) {
	V raw={double(s.b.x+kick.x),double(s.b.y+kick.y)};
	if(!tightRelease(s,raw))return;
	auto gap=[&](V a,V b) {
		double m=1e6;
		for(int j=0;j<3;++j)m=std::min(m,releaseClearance(s,kick,a,b,j));
		return m;
	};
	if(gap(accel[0],accel[1])>6.)return;
	V away[2];for(int i=0;i<2;++i)away[i]=unit(s.p[i].p+s.p[i].v-raw)*40.;
	V original[2]={accel[0],accel[1]};double merit=-1e9;V best[2]={accel[0],accel[1]};
	for(int trial=0;trial<13;++trial) {
		V test[2];
		for(int i=0;i<2;++i) {
			double alpha=trial==0?0.:(trial<5?trial*.25:(trial<9?(i==0?(trial-4)*.25:0.):(i==1?(trial-8)*.25:0.)));
			test[i]=corridor(s.p[i],original[i]*(1.-alpha)+away[i]*alpha);
		}
		double m=gap(test[0],test[1]);
		double v=8.*std::min(0.,m-5.)-.15*(norm(test[0]-original[0])+norm(test[1]-original[1]));
		if(v>merit){merit=v;best[0]=test[0];best[1]=test[1];}
	}
	accel[0]=best[0];accel[1]=best[1];
}
inline V trapBall(const Frame& s,int who,V desired,V teammate) {
	if(limit.spare || s.p[who].cd>1)return desired;
	V raw={double(s.b.x+s.b.vx),double(s.b.y+s.b.vy)},natural=s.p[who].p+s.p[who].v;
	double d=norm(raw-natural);
	if(d>575.)return desired;
	soccer::Game base;
	base.bx=s.b.x;base.by=s.b.y;base.bvx=s.b.vx;base.bvy=s.b.vy;
	for(int j=0;j<4;++j){base.px[j]=int(s.p[j].p.x);base.py[j]=int(s.p[j].p.y);base.pvx[j]=int(s.p[j].v.x);base.pvy[j]=int(s.p[j].v.y);base.cd[j]=s.p[j].cd;}
	bool close=false;
	for(int j=2;j<4;++j)if(sq(raw-s.p[j].p-s.p[j].v)<1070.*1070.)close=true;
	V result=desired;double best=-1e12;
	for(int n=-2;n<16;++n) {
		if((n&3)==0)spend();
		V a=n==-2?desired:(n==-1?unit(raw-natural)*40.:tab.dir[n*8]*40.);
		a=corridor(s.p[who],a);
		double worst=1e20,total=0;
		int cases=close?3:1;
		for(int style=0;style<cases;++style) {
			auto g=base;soccer::Action actions[4];
			for(int j=0;j<4;++j){
				V v=j==who?a:teammate;
				if(j>=2){v=s.acc[j-2];if(style==1)v=unit(raw-s.p[j].p-s.p[j].v)*40.;
					if(style==2)v=unit(natural+a-s.p[j].p-s.p[j].v)*40.;}
				actions[j].ax=std::lround(j<2?v.x:-v.x);actions[j].ay=std::lround(v.y);
			}
			int goal=g.step(actions);double value;
			if(goal>=0)value=goal==0?28.:-35.;
			else {
				V ball={double(g.bx),double(g.by)},own={double(g.px[who]),double(g.py[who])};
				double ownDist=norm(ball-own);
				double rival=4000;
				for(int j=2;j<4;++j)if(g.cd[j]==0)rival=std::min(rival,norm(ball-V{double(g.px[j]),double(g.py[j])}));
				bool control=ownDist<=500. && g.cd[who]==0;
				value=(control?12.: -6.-.013*(ownDist-500.))+(rival<=500.?-23.:0.)
					+.0038*clip(rival-500.,-350.,900.)+.0018*clip(ball.x-own.x,-500.,500.);
				if(g.bx<180 || (g.bx>11850 && (g.by<3000 || g.by>5000)))value-=5;
			}
			worst=std::min(worst,value);total+=value;
		}
		double score=.74*worst+.26*total/cases-.015*norm(a-desired);
		if(score>best){best=score;result=a;}
		if(n==-2 && worst>15.55)return result;
	}
	return result;
}
inline V railPlayer(const Player& p,V a,V other) {
	V stop=p.p+p.v*8.;
	if(stop.y<1120 && a.y<12)a.y=std::min(40.,12.+(1120.-stop.y)*.12);
	if(stop.y>6880 && a.y>-12)a.y=-std::min(40.,12.+(stop.y-6880.)*.12);
	if(stop.x>11520 && a.x>0)a.x=-std::min(40.,(stop.x-11520.)*.09);
	V sep=p.p+p.v*3.-other;
	if(sq(sep)<760.*760. && sq(sep)>1.)a=a+unit(sep)*(30*(1.-norm(sep)/760.));
	return limited(a,40.);
}
inline V rails(const Frame& s,int i,V a,V other) {return railPlayer(s.p[i],a,other);}
inline Catch committedCatch(const Frame& s,const Path& path,int who,int left) {
	Catch z;double best=-1e20;
	Ball b=s.b;
	for(int n=1;n<=std::min(H,left+2);++n) {
		if(advance(b)!=0)break;
		if(n<left-1 || n<s.p[who].cd)continue;
		V q=b.pos();double d=norm(q-path.center[who][n])-tab.radius[n]-500.;
		if(d>110.+73.*knobs[11])continue;
		double value=-4.7*std::max(0.,d+9.)-15.*std::abs(n-left)-1.3*n;
		if(value>best){best=value;z={who,n,q,d};}
	}
	return z;
}
inline V arrivalDrive(const Frame& s,int who,int k,V q,V reference) {
	if(k<1 || k>21)return reference;
	const auto& start=s.p[who];
	V center=start.p+start.v*tab.drift[k],natural=unit(center-q);
	Ball b=s.b;V balls[22],op[2][22],mate[22];
	for(int t=1;t<=k;++t) {
		advance(b);balls[t]=b.pos();
		mate[t]=s.p[1-who].p+s.p[1-who].v*tab.drift[std::min(3+t,H)];
		for(int j=0;j<2;++j)op[j][t]=s.p[j+2].p+s.p[j+2].v*tab.drift[t]+s.acc[j]*std::min(tab.act[t],.38*tab.act[t]+5.);
	}
	V best=reference;double bestScore=-1e20;
	for(int n=-1;n<8;++n) {
		Player p=start;V first,offset=natural;
		if(n==2)offset=unit(natural+V{-natural.y,natural.x}*.46);
		if(n==3)offset=unit(natural-V{-natural.y,natural.x}*.46);
		if(n==4)offset=unit(natural+V{-natural.y,natural.x}*.94);
		if(n==5)offset=unit(natural-V{-natural.y,natural.x}*.94);
		if(n==6)offset={-1.,0.};
		double radius=n==0?405.:(n==7?170.:447.);
		V aim=q+offset*radius;double safety=1200,earlyPenalty=0.,closest=1e6,earlyControl=1e6;
		for(int t=1;t<=k;++t) {
			int left=k-t+1;V a;
			if(n==-1)a=reference;
			else a=limited((aim-p.p-p.v*tab.drift[left])*(1./tab.act[left]),40.);
			a=corridor(p,railPlayer(p,a,mate[t]));
			if(t==1)first=a;
			a=roundedAccel(a);p.v=p.v+a;p.p=p.p+p.v;
			p.v={double(int(p.v.x)*9/10),double(int(p.v.y)*9/10)};
			double ballDist=norm(p.p-balls[t]);
			if(t>=start.cd)closest=std::min(closest,ballDist);
			if(t<k && ballDist<450.) {
				if(t<start.cd)earlyPenalty=std::max(earlyPenalty,450.-ballDist);
				else earlyControl=std::min(earlyControl,ballDist);
			}
			for(int j=0;j<2;++j)if(t<=7)safety=std::min(safety,norm(p.p-op[j][t])-615.-.09*tab.radius[t]);
		}
		double finalDistance=norm(p.p-q);
		double success=std::min(closest,finalDistance);
		double score=-4.5*std::max(0.,success-479.)-.38*std::abs(std::min(485.,success)-433.)
				 -.21*norm(first-reference)-2.1*earlyPenalty+.50*clip(safety,-620.,80.);
		score-=.0018*std::abs(p.p.x-q.x+260.);
		if(earlyControl<440.)score+=5.;
		if(score>bestScore){bestScore=score;best=first;}
		if(n==-1 && success<479. && success>391. && earlyPenalty<2. && safety>28.)return reference;
	}
	return best;
}
inline Frame fromGame(const soccer::Game& g) {
	Frame s;
	s.b={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
	for(int i=0;i<4;++i)s.p[i]={{double(g.px[i]),double(g.py[i])},{double(g.pvx[i]),double(g.pvy[i])},int(g.cd[i])};
	return s;
}
inline double escapes(const Frame& s,const Path& path,int kicker) {
	double best=-8,second=-8;int bestSide=0;
	for(int speed:{175,300,500,800})for(int n=0;n<32;++n) {
		if(speed<400 && (n&1))continue;
		if((n&7)==0)spend();
		V direction=tab.dir[n*4];
		if(direction.x<(s.b.x>9100?-.42:-.04))continue;
		Kick v=impulse(direction,speed);
		Ball b=s.b;b.vx=v.x;b.vy=v.y;
		double margin=2200,own=1800;
		for(int k=1;k<=23;++k) {
			V raw={double(b.x+b.vx),double(b.y+b.vy)};
			if(advance(b)!=0)break;
			const V q=b.pos();
			if(k==1)for(int j=0;j<2;++j)own=std::min(own,norm(raw-path.center[j][1])-453.);
			if(own<-38)break;
			margin=std::min(margin,enemyGap(s,path,q,k,false,0));
			if(margin<-520)break;
			int who=-1;
			for(int i=0;i<2;++i)if(k>=(i==kicker?6:s.p[i].cd)
					  && sq(q-path.center[i][k])<(tab.radius[k]+455.)*(tab.radius[k]+455.))who=i;
			if(who<0)continue;
			if(std::min(q.y,8000.-q.y)>1030 && q.x<11540) {
				double edge=std::min(q.y,8000.-q.y);
				double m=clip(margin/285.,-4.,1.55)+.58*clip((q.x-s.b.x)/1650.,-.55,1.7)
						+.24*(who!=kicker)-.027*k-.0015*std::max(0.,1480.-edge)
						+.0017*std::min(0.,own);
				int side=direction.y>.3?1:(direction.y<-.3?-1:0);
				if(m>best){if(side!=bestSide)second=best;best=m;bestSide=side;}
				else if(side!=bestSide)second=std::max(second,m);
			}
			break;
		}
	}
	return best+.18*clip(second,-2.,1.3);
}
inline double preview(const Frame& s,int kicker,const Option& o,int style,Leaf& leaf) {
	const Pass& p=o.pass;int deadline=std::min(p.t+3,32);
	soccer::Game g;
	g.bx=s.b.x;g.by=s.b.y;g.bvx=p.k.x;g.bvy=p.k.y;
	for(int i=0;i<4;++i) {
		g.px[i]=int(s.p[i].p.x);g.py[i]=int(s.p[i].p.y);
		g.pvx[i]=int(s.p[i].v.x);g.pvy[i]=int(s.p[i].v.y);
		g.cd[i]=i==kicker?6:s.p[i].cd;
	}
	Ball b={s.b.x,s.b.y,p.k.x,p.k.y};
	V intercept[2]={p.q,p.q};
	double closest[2]={1e8,1e8};int eta[2]={p.t,p.t};
	bool found[2]={false,false};
	for(int t=1;t<=deadline;++t) {
		if(advance(b)!=0)break;
		for(int j=0;j<2;++j)if(!found[j]) {
			const auto& player=s.p[j+2];
			double gap=norm(b.pos()-player.p-player.v*tab.drift[t])-tab.radius[t]-485.;
			if(gap<closest[j]){intercept[j]=b.pos();eta[j]=t;closest[j]=gap;}
			if(gap<=0)found[j]=true;
		}
	}
	if(style==2) {
		int k=p.t;V c=s.p[p.who].p+s.p[p.who].v*tab.drift[k];
		V run=limited((p.q+unit(c-p.q)*470.-c)*(1./tab.act[k]),40.);
		for(int j=0;j<2;++j)for(int n=1;n<=k && n<eta[j];++n) {
			V runner=s.p[p.who].p+s.p[p.who].v*tab.drift[n]+run*tab.act[n];
			V other=s.p[j+2].p+s.p[j+2].v*tab.drift[n];
			if(norm(runner-other)<=tab.radius[n]+585.) {
				intercept[j]=runner+unit(p.q-runner)*100.;eta[j]=n;found[j]=true;closest[j]=-1;break;
			}
		}
	}
	int press=eta[0]+std::max(0.,closest[0])/260.<=eta[1]+std::max(0.,closest[1])/260.?0:1;
	int free=1-p.who;
	V outlet=support(s,free,p.q,p.t);
	double closestRival=3000;V ringAim=p.q;bool haveAim=false;
	for(int tick=0;tick<=deadline;++tick) {
		if((tick&1)==0)spend(2);
		Frame now=fromGame(g);
		auto& ball=now.b;
		leaf.z[0]=-.5f;leaf.z[1]=float(tick)/16.f;
		if(available(now.p[2],ball) || available(now.p[3],ball)){leaf.z[0]=-1.f;return -4.1+.035*tick;}
		if(tick && available(now.p[p.who],ball)) {
			Path path(now);Shot finish;
			for(int wall=0;wall<3;++wall)for(int j=0;j<7;++j) {
				double y=2960.+j*(2080./6);
				if(wall==1)y=150.-1.25*(y-150.);
				if(wall==2)y=7850.+1.25*(7850.-y);
				rateShot(now,path,impulse({double(12250-ball.x),y-ball.y}),finish);
			}
			double room=std::min(norm(now.p[2].p-ball.pos()),norm(now.p[3].p-ball.pos()));
			double advance=(ball.x-s.b.x)/1500.;
			double flank=norm(now.p[free].p-ball.pos())/2600.;
			double escape=finish.guaranteed>3?2.4:escapes(now,path,p.who);
			int near=sq(now.p[2].p-ball.pos())<sq(now.p[3].p-ball.pos())?2:3;
			double side=p.k.y<0?-1.:1.;
			double fields[]={1.,tick/16.,(ball.x-8000.)/2800.,side*(ball.y-4000.)/2200.,
				(room-500.)/1200.,finish.guaranteed/550.,finish.reactive/550.,escape,
				now.p[p.who].v.x/330.,side*now.p[p.who].v.y/330.,
				(now.p[free].p.x-ball.x)/3000.,side*(now.p[free].p.y-ball.y)/2600.,
				now.p[near].v.x/330.,side*now.p[near].v.y/330.,
				(now.p[near].p.x-ball.x)/1600.,side*(now.p[5-near].p.y-ball.y)/2400.};
			for(int j=0;j<16;++j)leaf.z[j]=float(clip(fields[j],-4.,4.));
			if(finish.guaranteed>3)return 3.4+clip(finish.guaranteed/440.,0,1.1)-.028*finish.t-.025*tick;
			return .1+1.60*clip(escape,-3.9,2.1)+clip(finish.guaranteed/850.,-1.1,.3)+.26*clip(advance,-1.,2.)
				   +.65*clip((room-640.)/900.,-.6,1.4)-.13*std::abs(flank-1.)-.032*tick;
		}
		if(tick==deadline)break;
		int remaining=std::clamp(p.t-tick,1,H);
		V acc[4];
		V approachCenter=now.p[p.who].p+now.p[p.who].v*tab.drift[remaining];
		if(!haveAim || remaining<=3 || ((tick&3)==0 && remaining<=8)){
			acc[p.who]=catchAccel(now,p.who,remaining,p.q);
			V landing=approachCenter+acc[p.who]*tab.act[remaining];
			ringAim=p.q+unit(landing-p.q)*475.;haveAim=true;
		}else acc[p.who]=limited((ringAim-approachCenter)*(1./tab.act[remaining]),40.);
		acc[free]=positionAccel(now.p[free],outlet);
		for(int i=0;i<2;++i)acc[i]=rails(now,i,acc[i],now.p[1-i].p+now.p[1-i].v*3.);
		for(int j=0;j<2;++j) {
			auto& player=now.p[j+2];
			bool guard=(j!=press && (style!=0 || (!found[j] && eta[j]>5)));
			V target=intercept[j];int k=std::max(1,eta[j]-tick);
			if(style==2 && j==press && tick>=eta[j]-1) {
				target=now.p[p.who].p+now.p[p.who].v*2.;k=2;
			}
			if(guard) {
				target={style?11480.:11050.,clip(4000.+(p.q.y-4000.)*(style?.21:.47),2970,5030)};
				acc[j+2]=positionAccel(player,target);
			} else {
				V wanted=target-player.p-player.v*tab.drift[k];
				acc[j+2]=unit(wanted)*40.;
			}
		}
		soccer::Action acts[4];
		for(int i=0;i<4;++i){
			acts[i].ax=std::lround(i>=2?-acc[i].x:acc[i].x);acts[i].ay=std::lround(acc[i].y);
		}
		int sc=g.step(acts);
		if(sc>=0){leaf.z[0]=sc==0?2.f:-1.f;return sc==0?4.6:-6.;}
		closestRival=std::min(closestRival,std::min(norm(now.p[2].p-ball.pos()),norm(now.p[3].p-ball.pos())));
	}
	return -2.7-.001*std::max(0.,720.-closestRival);
}
inline void assign(Move& m,V a){m.ax=int(std::round(a.x));m.ay=int(std::round(a.y));}
inline V cooldownApproach(const Frame& s,int who,V desired,V teamMove,const Catch& reception) {
	const auto& p=s.p[who];
	if(p.cd<2 || s.b.vx*s.b.vx+s.b.vy*s.b.vy<190*190)return desired;
	int n=std::min(4,p.cd-1);
	V ball[5],raw[5];Ball free=s.b;
	for(int t=1;t<=n;++t){
		raw[t]={double(free.x+free.vx),double(free.y+free.vy)};
		int result=advance(free);ball[t]=free.pos();
		if(result){n=t;break;}
	}
	double room=1e6;V danger;
	for(int t=1;t<=n;++t) {
		V at=p.p+p.v*tab.drift[t]+desired*tab.act[t],d=at-raw[t];
		double gap=norm(d);
		if(gap<room){room=gap;danger=d;}
	}
	if(room>468.)return desired;
	auto test=[&](V a){
		a=corridor(p,a);
		V pos=p.p,vel=p.v;
		double value=-.75*norm(a-desired),clearance=1000.;
		for(int t=1;t<=n;++t) {
			vel=vel+roundedAccel(a);pos=pos+vel;
			vel={double(int(vel.x)*9/10),double(int(vel.y)*9/10)};
			double dist=norm(pos-raw[t]);clearance=std::min(clearance,dist);
			value-=(t==1?8.0:4.5)*std::max(0.,458.-dist);
			if(dist<=450.) {
				V ray=unit(raw[t]-pos);V pre=t==1?s.b.pos():ball[t-1];
				V v=raw[t]-pre;double towards=(v.x-vel.x/0.9)*ray.x+(v.y-vel.y/0.9)*ray.y;
				if(towards<0.)v=v-ray*(1.5*towards);
				Ball post{int(pos.x+ray.x*451),int(pos.y+ray.y*451),int(v.x*.97),int(v.y*.97)};
				for(int j=1;j<=13;++j){int e=advance(post);if(e){if(e<0)value-=340.-10.*j;break;}}
				break;
			}
		}
		if(reception.who==who && reception.t>1 && reception.t<21) {
			int t=reception.t-1;
			V v=p.v+roundedAccel(a),next=p.p+v;
			v={double(int(v.x)*9/10),double(int(v.y)*9/10)};
			double miss=norm(reception.q-next-v*tab.drift[t])-tab.radius[t]-471.;
			value-=.70*std::max(0.,miss);
		}
		V mate=s.p[1-who].p+s.p[1-who].v+teamMove;
		value-=2.*std::max(0.,605.-norm(p.p+p.v+a-mate));
		return value+.04*std::min(465.,clearance);
	};
	V result=desired;double best=test(desired);
	for(int j=-1;j<24;++j){
		V a=j<0?unit(danger)*40.:(j<16?tab.dir[j*8]*40.:tab.dir[(j-16)*16]*20.);
		double v=test(a);
		if(v>best){best=v;result=corridor(p,a);}
	}
	return result;
}
inline V contestedReceive(const Frame& s,const Catch& f,V initial,V supportMove) {
	if(f.t<2 || f.t>3 || f.who<0)return initial;
	const int who=f.who,other=1-who;
	const auto& player=s.p[who];
	if(player.cd>f.t)return initial;
	int threat=0;
	for(int j=2;j<4;++j) {
		V center=s.p[j].p+s.p[j].v*tab.drift[f.t];
		if(sq(center-f.q)<1320.*1320.)++threat;
	}
	if(!threat || sq(player.p+player.v*tab.drift[f.t]-f.q)>970.*970.)return initial;
	soccer::Game base;
	base.bx=s.b.x;base.by=s.b.y;base.bvx=s.b.vx;base.bvy=s.b.vy;
	for(int j=0;j<4;++j){const auto& q=s.p[j];base.px[j]=int(q.p.x);base.py[j]=int(q.p.y);
		base.pvx[j]=int(q.v.x);base.pvy[j]=int(q.v.y);base.cd[j]=q.cd;}
	auto value=[&](V first,int style) {
		auto g=base;double best=-8.,risk=0.;
		V offset=unit(player.p+player.v*tab.drift[f.t]+first*tab.act[f.t]-f.q);
		if(sq(offset)<.1)offset={-1.,0.};
		V aim=f.q+offset*472.;
		for(int t=1;t<=f.t;++t) {
			soccer::Action a[4];
			for(int j=0;j<4;++j) {
				V pos={double(g.px[j]),double(g.py[j])},v={double(g.pvx[j]),double(g.pvy[j])};V next;
				if(j==who)next=t==1?first:limited((aim-pos-v*tab.drift[f.t+1-t])*(1./tab.act[f.t+1-t]),40.);
				else if(j==other)next=supportMove;
				else if(!style)next=s.acc[j-2];
				else {
					V target=norm(pos-f.q)<norm(pos-player.p)?f.q:player.p+player.v*tab.drift[t];
					next=unit(target-pos-v*2.)*40.;
				}
				next=roundedAccel(next);a[j].ax=int(j<2?next.x:-next.x);a[j].ay=int(next.y);
			}
			int goal=g.step(a);if(goal>=0)return goal==0?12.:-14.;
			V ball{double(g.bx),double(g.by)};double enemy=5000.;
			for(int j=2;j<4;++j)if(!g.cd[j])enemy=std::min(enemy,norm(ball-V{double(g.px[j]),double(g.py[j])}));
			double distance=norm(ball-V{double(g.px[who]),double(g.py[who])});
			if(enemy<=500.)return -9.+.001*clip(500.-distance,-520.,50.);
			if(g.px[who]>=11695 || std::min(g.py[who],8000-g.py[who])<1020)risk+=2.;
			if(g.bx>11848 && (g.by<3000||g.by>5000))risk+=4.;
			if(!g.cd[who] && distance<=500.)return 5.5+.003*clip(enemy-500.,0.,1000.)-.18*t-risk;
			best=-.010*std::max(0.,distance-500.)+.001*clip(enemy-500.,-500.,1000.)-risk;
		}
		return best;
	};
	V result=initial;double x=value(initial,0),y=value(initial,1);
	if(std::min(x,y)>6.)return result;
	double best=.72*std::min(x,y)+.28*(x+y)*.5;
	for(int i=0;i<10;++i) {
		V dir=i<8?tab.dir[i*16]*40.:(i==8?V{}:unit(f.q-player.p-player.v*tab.drift[f.t])*40.);
		dir=corridor(player,dir);
		double v0=value(dir,0),v1=value(dir,1);
		double merit=.72*std::min(v0,v1)+.14*(v0+v1)-.013*norm(dir-initial);
		if(merit>best+.08){result=dir;best=merit;}
	}
	return result;
}
constexpr int releaseDim=60;
using ReleaseRow=std::array<float,releaseDim>;
struct Spread {int x,y,drive;};
constexpr Spread releaseProfiles[]={ {116,154,0},{157,761,0},{33,167,0},{40,196,1},{24,711,2},{40,148,1},{128,699,0},{136,736,2},{36,680,2},{120,745,0},{146,226,1},{58,752,0},{145,650,0},{33,733,0},{28,169,1},{30,187,0},{57,730,0},{91,588,0},{15,717,0},{196,603,1},{47,146,2},{58,756,2},{169,668,0},{191,730,2},{132,111,0},{33,138,0},{53,634,2},{195,749,0},{140,131,1},{167,746,0},{49,163,2},{151,243,0},{45,555,0},{83,737,1},{25,167,2},{215,614,0},{128,778,2},{16,140,0},{12,193,1},{28,170,0},{38,234,2},{18,245,0},{67,174,2},{75,218,1},{95,150,0},{90,245,0},{129,186,0},{148,696,0},{106,775,0},{18,770,0},{106,588,2},{172,713,0},{3,195,2},{26,287,0} };
struct CandidateKick {Kick k;Catch target;int motor=0;ReleaseRow f{};};
struct OpeningSet {CandidateKick options[142];int n=0;};
inline bool analyzeKick(const Frame& s,const Path& path,int who,const Shot& shot,Spread k,int side,CandidateKick& o){
	bool base=k.y==0;int sign=side<0?-1:1;Kick impulse={k.x,side*k.y};o.k=impulse;o.motor=k.drive;
	Ball b=s.b;double full=2000,lag=2000,actual=2000,early=1500,margin=1200,being=1500;int bank=0;
	Catch target{who,0,s.b.pos(),0};
	if(!base){
		if(!feasibleRelease(s,impulse))return false;
		Frame f=s;f.b.vx=impulse.x;f.b.vy=impulse.y;f.p[who].cd=6;target=flight(f,path,who);
		if(target.t>=29 || target.error>48 || target.q.x>11670 || std::min(target.q.y,8000.-target.q.y)<1010.)return false;
		b=f.b;
		for(int n=1;n<=target.t;++n){
			int y=b.y+b.vy;if(y<150 || y>7850)bank=1;
			if(advance(b)!=0)return false;
			enemyGaps(s,path,b.pos(),n,false,full,lag);
			if(n<=4)early=std::min(early,full);
			for(int j=2;j<4;++j){
				int l=std::min(2,n);V c=path.center[j][n]+s.acc[j-2]*(tab.act[n]-tab.act[n-l]);
				actual=std::min(actual,norm(b.pos()-c)-tab.radius[n-l]-500.);
			}
		}
		for(int j=2;j<4;++j){
			double gap=norm(target.q-path.center[j][target.t])-tab.radius[target.t]-500.;
			margin=std::min(margin,gap);being=std::min(being,norm(target.q-s.p[j].p-s.p[j].v*3.)-510.);
		}
		if(early< -650 || actual< -1550)return false;
	}
	o.target=target;auto& row=o.f;int i=0;auto put=[&](double x){row[i++]=float(clip(x,-5.,5.));};
	put(base);put(s.age/5.);put((s.b.x-6000.)/700.);put(sign*(s.b.y-4000.)/900.);put(s.b.vx/280.);put(sign*s.b.vy/280.);
	for(int j=0;j<4;++j){auto p=s.p[j];put((p.p.x-s.b.x)/(j<2?2300.:2700.));put(sign*(p.p.y-s.b.y)/1400.);put(p.v.x/300.);put(sign*p.v.y/300.);}
	for(int j=0;j<2;++j){put(s.acc[j].x/40.);put(sign*s.acc[j].y/40.);put(s.press[j]);}
	put(s.adaptive);put(shot.guaranteed/700.);put(shot.reactive/700.);put(impulse.x/340.);put(std::abs(impulse.y)/800.);
	put(k.drive==1);put(k.drive==2);put(target.t/15.);put((target.q.x-s.b.x)/1800.);put(sign*(target.q.y-s.b.y)/1900.);
	put(full/680.);put(lag/680.);put(actual/680.);put(early/680.);put(margin/680.);put(being/1200.);put(target.error/320.);put(bank);
	int t=std::max(1,target.t);V near=path.center[who][t],tow=unit(target.q-near);
	put(tow.x);put(sign*tow.y);put((target.q.x-path.center[1-who][t].x)/3300.);put(sign*(target.q.y-path.center[1-who][t].y)/1600.);
	for(int j=2;j<4;++j){V d=target.q-path.center[j][t];put(d.x/2300.);put(sign*d.y/1700.);}
	put(sign*(target.q.y-4000.)/2450.);put((target.q.x-7000.)/2400.);put(sign*(s.p[2].p.y-s.p[3].p.y)/1400.);
	put((s.p[2].p.x-s.p[0].p.x)/2150.);put(norm(s.p[2].p-s.b.pos())/2000.);put(norm(s.p[3].p-s.b.pos())/4500.);
	return true;
}
inline OpeningSet openingChoices(const Frame& s,const Path& path,int kicker,const Shot& shot){
	OpeningSet r;analyzeKick(s,path,kicker,shot,{},1,r.options[0]);r.n=1;
	for(auto k:releaseProfiles)for(int side:{-1,1}){
		if(r.n<142 && analyzeKick(s,path,kicker,shot,k,side,r.options[r.n]))++r.n;
	}
	return r;
}
inline int initialRun(const Frame&){return 0;}
alignas(32) float cutModelW0[2880];
const int expanded_cutModelW0=expandRice(
"Pp%we|98U{67-~>Oh5YY$Mt/-vwop65BrYj4qpOT)vH0-Xi-0~^hn}mIF!e8@=jn}pEfu!fB#cT|pp<2=9JdBXW-Zm{DER>{RPvr@ZC`MA@_SF{pEcQZwmizH2=d2{|C!5;kuCB_@tY$BlL-wc2X8(cLUZ=4z8pEpgGybDLhLHPc6L8wV*yI7|%g8kN_Mw_=0Um3-tJxr/kUioWlfv)BpeZFYxbEFZ$}#>lFOIpZyKL(Eso35co)nwEz59|^DNjOV`+B}1aq;{w09>mOz6|ZcPx0oD9t7P$d8nLYxfTQB;5qDp_CPmnEUt-7U~cQ$K2dr;rE!Xestz`CHy-%SSKr{X7JCi%#ymXcC70%5s5ELM@+~0H4$Z#2+Z|rn&_AlrvM#5FSpw<FZOutMCmP8gc+R0!xR;XdQ+Ce<+%AQ=ljd1e6Q/&aN#G7)%MA;Y0@U704J@P6P_ZY(|E;t!ThRNt>KvfKdZP0@LF/xlRk!RU(6wQaPv3#5F1h7@$UZej@Q3XW~5%fB*bQ5BcH8SZj8Xe>(pE5@u2Ddw0*PmidE|HlOn{9uFVaKmYuGpH+pRU;K3ZQ-/7*K+aVZL!9g-1prZbfH6(cz(LU3003-Z5Q)5L69t&q11Q_fWpE*9+_qG!s0P=0U@v%AIwx>1_eeO@j!iga0xf7kQ+~hhrdc2~l%n~`ur%|u0Rq;1<2=N#%xa@=x@$_GpXvH%A|L%4;3Q/<O^>C(69Hr=Km#Ljfq_Lma9OGm0T/*Kgvjh/Vj_NUGNkaR2{GvJnQ5%m;1LqMDk};IX4;)`{>(-^zX5VDgOQY/p`F5te-B-+5B)7IJTnpbnt%Q+!_6|TX833S`z(Y`Qd)oij||QF&{V`afBpYI*!S{T;GfODW9CY2Y`G;2GI3Wk42m;%CRa$9|L6quzj)fH3b2^1cNdHvZNa~aQvw)JnN9*3T5E)0|9Lfyx(-Wq#@B4@OJf-pFq45G5~83jnXT=-Y%BzIpAbPtILLX}3i-CO%ryWpasUHiU;_sN^j/u|y78ug$=7I6rSXr*KU;qw|lvIW|Rt2tkVF-K<@|6626TaZRE4Oz5y8@w*yi&Cfe`qH#L*I>Tq(!pIeB{B9{vX|8`L;b6@~ts=3EgpK^>s/0nwq4oomk0S!6)ps3<<rFbORnYy)5zjNqs&M1WGvkW_40@TAR60pkgxJS2v}tYTqS0}IdbR2c!-iEO6M6_#N=L@U1=VXRFqgGe~}&3y6c5eNW4g|V3z$m)pzC^@CW1R@@fW<ZSQ0h9>96a<8th61J`06+i$03;$nK!AuuXd(arAV2_NAOHdY1OxyC21rIAKtLow=Aa+}ARq!D5(W/A7=SSdG(m$Aixgr7Ap^AW35by>GO00ASh%ABqX@9Z$(d20CmI^F2^@vCpxgpFptCx;p$v$/g/7q5XNaOH#d50vA}R-v0DuoM3RwxVnkj}Gz#E}52CjnF1SK=65JMBIh5E4BM2S(zMn-5T*&vG(gzph07y<#A2m*w~X9}D{ia_PY5kUorSx7)hixC$GS-x>bRVD*5WD-c+2w>oi6GAh<NQ9Pv!0Z!bQl3SXjMae$6L142cF|o@o@&H+L`/zi)*`KQgCPT&sE9F%)d/Wm2^+{|10+;HN25qs!GT49h=c&PKmh=f3y=sZNC24J0fbRdl9oION*7ZMTnFf@fYn1TXcnx^ghh-Xb/u}J1Vp!alt7^ifwQ0s4BQ+>_kxl-L/>+p%Aize3!EK<$pp4=agCNZNyX6EjhMjH<j9/bWd|dkk&PNi^ktWEfovwD0g|X$M35j<DFcd%smRemmI`jK8=$/co|lCU#H4^(WFS*&Iy7HUG#n{rFpL<_Py(xR*%^X4dBmx`NCifqK!m0V0vMs<<#iyL7}|%sm;|x80K{b(5za6jkwl0fbBWPdm4HN4VR0o0j1Ed93iP-bkibYHX6QSC+=T=TC~a>cI0G6$KtLvUCz8<+gj_gE#Q1<n;v;1k86W~-kWk%;O%n-ggVCovM^eB;+5iJKQOjY^SGo<gi1UmPK&2(jiVh`Dz=X)5x<w4cnkI)O3y/wOlRyYk1~tI(v`J|LPKIh=qZI|rbs$hdLvw%#<b@s%q_2<du7Xq;90<k8*ER|D!fvc!Af|xwG$b*Jnxcb&nwlH1kQ}xj3g|sb8jy$p",cutModelW0,3,8.0443614173e-02f);
alignas(32) float cutModelB0[48];
const int fixed_cutModelB0=expandRice(
"%|Ea!YXx9z-Z(k=cX&8h@SCDJ01bX#U@hGok_zQ!dtG#uCv>EwdGd*LGzQfxCCXo0`/tQC|x5u_Q5_Vfe~!S{I)~~dNF{kR%zR$$RYD5Zwrr3@wd}1I8qfd$",cutModelB0,13,0x1p-16f);
alignas(32) float cutModelW1[1344];
const int expanded_cutModelW1=expandRice(
")PEqV(LjU<1S=qG&;8sh2mhQ}n>lgvA94hF$f)`&TH@kI9>_zE^(#v^RT{1nSaCA0C3YhpU7}^Dyj@Qb5N(K;pL@(;mC3k9OdO`/TQzCuOrGR^(Fh#R|nCq}B3TiQQNs<)F%{olZCH54T}>VB(xn)jrRgvS2>*{1m__>><Ny1Q+4=sp5C5P4eq)K`}NnaXGit#Igd7Dz0Rm(U{&d)r<e7Yl9n5TR$tpfjr%qWUX-1+<IxrCY@D/0FBsY!dp-hjS9EAkO8AD9EF^!Zva4|o~UsC4a(~5ZBgEtkZ&xbzu+-{94&Bx2dnd@AxZOkzVno~tlgEG>DDFcfMazyYzJz$BADFXojQD>){#|)EYUBp8{^5i<|Bq&)~IF7kH<kq_fC/rMYB3vspn;y#gSBlVlW`>9y;nx&(}K>e&wGIZ93<IKrQ6dpQwFoL9paPJH4P7iMCIv#eMp+0pCr3k3gIf1apun=GDa;PW5A*exMv8#p#Hb3Q$N^ND*$}YF5DdwH07OW|VIvXZAO}1j_j*fD7C$Jf0m_!TD@(s~}M|a5voD}|xq|UWOT=K!`t_3ATaW)/a~l72{Ji{L^+!ao&0%-uNb}i392I)6%i9AV8NPh{Unen<*upB-9RBV-r$!@m}CO(fmj|FO&&oq|}Cx+{(VC<oG+}JTLLloE+Cc#`B7nP0@9fm!OhhyFE>2@nn;(s17/g-vW4*/=}NryjOn;B)|v!}C}NsC0}NsB/MgPV>}NdT<|;_dRQ(~zSx~*Y1qZ*-y|MVaCj*t-|;0q3+OlD}_sf-w5#-0iP<<zNOh0>1{A4HzEr}eXJH1UsZub}Fgm;jj6IUJam<BjKh4kk>AD#*rVLxtUL5_joyga+D*D5M3x4NS}PWJs98EmDDSKmY&$",cutModelW1,2,1.1122987402e-01f);
alignas(32) float cutModelB1[28];
const int fixed_cutModelB1=expandRice(
"&X{)L;KE{Y5w-=zS-W1)OtpGR{Ml0(s-Fv1d3RqS#jnwD5GObzSKG{`YExTLBdUX(y+8l~",cutModelB1,13,0x1p-15f);
alignas(32) float cutModelW2[140];
const int expanded_cutModelW2=expandRice(
"-`8)j}MP$Tp&M/}L{Z+D}DYk<BQk2;AqY*nzzAoY05B=i8+3CBm;{K#RB90-tcQ>q{NSb$+yE>3}LG8_!I%LIRR9q|v!7o#Fa@AE{G5bkK;iZMVGJY^mBqi(5X-_P024Rd5Q3V(0`Oli-/a#s",cutModelW2,4,2.5681833858e-02f);
alignas(32) float cutModelB2[5];
const int fixed_cutModelB2=expandRice(
"3t%y;hC65Z-#{EW",cutModelB2,12,0x1p-12f);
inline std::array<float,5> cutModelPredict(const std::array<float,60>& f){
	alignas(32) float a[48],b[28];std::array<float,5> z;
	std::copy_n(cutModelB0,48,a);for(int i=0;i<60;++i)for(int k=0;k<48;++k)a[k]+=f[i]*cutModelW0[i*48+k];
	std::copy_n(cutModelB1,28,b);for(int i=0;i<48;++i)for(int k=0;k<28;++k)b[k]+=std::max(0.f,a[i])*cutModelW1[i*28+k];
	std::copy_n(cutModelB2,5,z.begin());for(int i=0;i<28;++i)for(int k=0;k<5;++k)z[k]+=std::max(0.f,b[i])*cutModelW2[i*5+k];
	return z;
}
inline int preferredRelease(const OpeningSet& opts){
	double best=-1e30;int chosen=0;
	for(int j=0;j<opts.n;++j){
		const auto& o=opts.options[j];auto z=cutModelPredict(o.f);
		double normal=1./(1.+std::exp(-clip(z[0],-16.,12.))),hard=1./(1.+std::exp(-clip(z[1],-16.,12.)));
		double risk=.46*normal+.54*hard;
		double value=-350.*risk-32.*z[2]-.92*17.*z[3]-5./(1.+std::exp(-clip(z[4],-15.,12.)));
		if(!j)value+=.85;
		if(value>best){chosen=j;best=value;}
	}
	return chosen;
}
inline Option stagedLaunch(const Frame& s,const Path& path,Memory& m,int kicker,const Shot& shot,bool opening){
	bool first=m.opening<=5 && kicker==0;
	if(first && m.rootCode<0){
		int prep=initialRun(s);
		const int angles[]={0,-7,7,-14,14,-20,20};
		m.rootCode=0;m.rootFlip=s.flip;m.ld=prep?1+(prep-1)/7:0;m.la=prep?angles[(prep-1)%7]:0;m.ly=1;
	}
	if(first && !m.released){
		if(s.age<m.ld && opening){Option o;o.kind=2;o.pass.who=kicker;return o;}
		auto choices=openingChoices(s,path,kicker,shot);int index=preferredRelease(choices);
		m.released=true;
		if(index){
			const auto& u=choices.options[index];m.lm=u.motor;m.controlEnd=s.t+std::min(u.target.t-1,4);
			Option o;o.kind=0;o.pass={u.k,kicker,u.target.t,u.target.q,0.,0.,0.};return o;
		}
		m.ly=0;
	}
	return choose(s,path,kicker,shot,opening,first);
}
inline void protectRebound(const Frame& s,V a[2],int kicker){
	if(s.b.x>7400 || std::abs(s.b.vy)<390)return;
	int who=-1;double closest=1e20;Ball travel=s.b;
	for(int h=1;h<=3;++h){V raw=travel.pos()+V{double(travel.vx),double(travel.vy)};
		for(int i=0;i<2;++i){V next=s.p[i].p+s.p[i].v*tab.drift[h]+a[i]*tab.act[h];
			double d=norm(next-raw)+9*(h-1);if(d<490. && d<closest){who=i;closest=d;}}
		if(advance(travel))break;}
	if(who<0)return;
	soccer::Game base;base.bx=s.b.x;base.by=s.b.y;base.bvx=s.b.vx;base.bvy=s.b.vy;
	for(int i=0;i<4;++i){auto q=s.p[i];base.px[i]=int(q.p.x);base.py[i]=int(q.p.y);base.pvx[i]=int(q.v.x);base.pvy[i]=int(q.v.y);base.cd[i]=q.cd;}
	auto cost=[&](V own){auto g=base;soccer::Action acts[4]{};
		for(int i=0;i<4;++i){V v=i==who?own:(i<2?a[i]:s.acc[i-2]);acts[i].ax=std::lround(i<2?v.x:-v.x);acts[i].ay=std::lround(v.y);}
		for(int h=1;h<=3;++h){g.touch_mask=0;int goal=g.step(acts);if(goal>=0)return goal?12.:0.;
			if(!(g.touch_mask&3))continue;
			Ball free{int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
			int xx=free.x+free.vx*19;if((xx>1800 && xx<10200) && std::abs(free.vx)<235)return 0.;
			bool controlled=false;
			for(int j=0;j<2;++j)if(!g.cd[j] && sq(free.pos()-V{double(g.px[j]),double(g.py[j])})<=249000.)controlled=true;
			if(controlled && kicker<0)return 0.;
			double rescue=1e5;
			for(int t=1;t<=38;++t){int stop=advance(free);if(stop)return stop>0 || rescue< -115.?0.:(1.+clip((rescue+105.)/660.,0.,4.)+.7/(1.+.1*t));
				for(int j=0;j<2;++j)if(g.cd[j]<=t){V center=V{double(g.px[j]),double(g.py[j])}+V{double(g.pvx[j]),double(g.pvy[j])}*tab.drift[t];
					rescue=std::min(rescue,norm(center-free.pos())-.67*tab.radius[t]-468.);}}
			return 0.;}
		return 0.;};
	double original=cost(a[who]);if(original<.01)return;
	V best=a[who];double opt=original;for(int k=0;k<=16;++k){V v=corridor(s.p[who],k<16?tab.dir[8*k]*40.:V{});double w=cost(v)+.0024*norm(v-a[who]);if(w<opt){opt=w;best=v;}}
	a[who]=best;
}
constexpr int motionCount=9;using MotionRow=std::array<float,72>;
struct JointMove {V take,run;MotionRow f{};};
inline V arrivingVelocity(const Frame& s,int who,int eta,V target,V ordinary,int mode){
	if(mode==0 || eta<4 || eta>21)return ordinary;
	int h=std::clamp(eta/2,2,7),r=eta-h;auto p=s.p[who];
	V coast=p.p+p.v*tab.drift[eta];double first=tab.act[eta]-tab.act[r];
	int j=sq(s.p[2].p-target)<sq(s.p[3].p-target)?2:3;
	V desired=mode==1?unit(V{12000.,4000.}-target):unit(target-s.p[j].p-s.p[j].v*3.+V{650.,0});
	V natural=unit(coast-target);if(sq(natural)<.001)natural={-1,0};
	V perpendicular={-natural.y,natural.x};V offsets[]={natural,unit(natural+perpendicular*.68),unit(natural-perpendicular*.68),desired*(-1.)};
	Ball b=s.b;V trajectoryAt[22];trajectoryAt[0]=b.pos();
	for(int n=1;n<=eta;++n){advance(b);trajectoryAt[n]=b.pos();}
	V result=ordinary;double best=-1e20;
	for(int dir=-3;dir<12;++dir){
		V a=dir==-3?ordinary:(dir==-2?desired*40.:(dir==-1?V{}:tab.dir[(dir*128+6)/12]*40.));
		V middle=p.p+p.v*tab.drift[h]+a*tab.act[h];
		double penalty=0.;
		for(int t=2;t<h;t+=2)penalty+=std::max(0.,456.-norm(p.p+p.v*tab.drift[t]+a*tab.act[t]-trajectoryAt[t]))*1.15;
		if(std::min(middle.y,8000.-middle.y)<990)penalty+=190.;
		for(V off:offsets){
			V second=limited((target+off*477.-coast-a*first)*(1./tab.act[r]),40.);
			V dest=coast+a*first+second*tab.act[r],gap=dest-target;
			double radius=norm(gap);
			V vh=p.v*(1.-.1*tab.drift[h])+a*(.9*tab.drift[h]);
			V endv=vh*(1.-.1*tab.drift[r])+second*(.9*tab.drift[r]);
			double unsafe=std::max(0.,radius-494.)*11.+std::max(0.,452.-radius)*6.;
			double early=0.;for(int u=std::max(1,r-3);u<r;++u)early+=std::max(0.,454.-norm(middle+vh*tab.drift[u]+second*tab.act[u]-trajectoryAt[h+u]));
			double score=.43*(desired.x*endv.x+desired.y*endv.y)-unsafe-.48*std::abs(radius-476.)-2.2*early-penalty-.22*norm(a-ordinary)
				-1.7*std::max(0.,1040.-std::min(dest.y,8000.-dest.y));
			if(score>best){best=score;result=a;}
		}
	}
	return result;
}
inline V outletVelocity(const Frame& s,int who,V receive,int eta,V ordinary,int mode){
	if(mode==0)return ordinary;
	const auto& p=s.p[who];int n=std::clamp(eta+6,5,16);V best=ordinary;double opt=-1e30;
	int front=sq(s.p[2].p-receive)<sq(s.p[3].p-receive)?2:3;
	for(int k=-2;k<16;++k){
		V a=k==-2?ordinary:(k==-1?V{}:tab.dir[k*8]*40.);
		V q=p.p+p.v*tab.drift[n]+a*tab.act[n],v=p.v*(1.-.1*tab.drift[n])+a*(.9*tab.drift[n]);
		V lead=receive+s.p[1-who].v*1.5;
		V cross=q-lead;double span=norm(cross);if(span<100)continue;double range=span/720.;
		double lane=2600.,mark=2600.;
		for(int j=2;j<4;++j){
			V d=s.p[j].p+s.p[j].v*tab.drift[std::min(eta+3,15)];
			V tracked=unit((j==front?receive:V{11260.,4000.+.22*(receive.y-4000.)})-d);
			d=d+tracked*std::min(1300.,tab.radius[std::min(eta,11)]*.54);
			V delta=d-lead;double t=clip((delta.x*cross.x+delta.y*cross.y)/sq(cross),.05,.99);
			lane=std::min(lane,norm(delta-cross*t));mark=std::min(mark,norm(d-q));
		}
		double edge=std::min(q.y,8000.-q.y),far=std::abs(q.y-4000.);
		double progress=clip(q.x-receive.x,-3300.,3400.);
		double value=(mode==1?.0017:.0010)*progress+.0028*std::min(1300.,lane)+.0009*std::min(mark,2100.)
			-.0038*std::max(0.,1300.-edge)-.004*std::max(0.,q.x-11370.)
			-.0012*std::max(0.,far-1990.)-.0025*std::max(0.,900.-span)-.20*std::max(0.,range-7.)
			+.0015*v.x-.0065*norm(a-ordinary);
		if(mode==2)value+=.00115*clip(std::abs(q.y-receive.y),0.,3000.)-.0012*std::abs(far-1340.);
		if(mode==3)value+=.0015*clip(progress,-1900.,2600.)-.0015*far+.75*(cross.y*(receive.y-4000.)<0);
		if(value>opt){opt=value;best=a;}
	}
	return best;
}
inline MotionRow motionRow(const Frame& s,const Catch& f,int index,V take,V run,V ordinary,V support){
	MotionRow v{};int n=0;auto add=[&](double x){v[n++]=float(clip(x,-5.,5.));};
	double side=f.q.y<4000?-1.:1.;auto rec=s.p[f.who],other=s.p[1-f.who];
	int closest=sq(s.p[2].p-f.q)<sq(s.p[3].p-f.q)?2:3;
	add((s.b.x-7800.)/3100.);add(side*(s.b.y-4000.)/2400.);add(s.b.vx/800.);add(side*s.b.vy/800.);
	add((f.q.x-s.b.x)/2200.);add(side*(f.q.y-s.b.y)/2400.);add(f.t/16.);add(f.who);add(s.age/30.);add(s.adaptive);
	for(int j:{f.who,1-f.who,closest,5-closest}){auto p=s.p[j];add((p.p.x-f.q.x)/2500.);add(side*(p.p.y-f.q.y)/1900.);add(p.v.x/320.);add(side*p.v.y/320.);}
	for(int j:{closest-2,3-closest+2}){j=std::clamp(j,0,1);add(s.acc[j].x/40.);add(side*s.acc[j].y/40.);add(s.press[j]);}
	for(V a:{take,run,ordinary,support,take-ordinary,run-support}){add(a.x/40.);add(side*a.y/40.);}
	for(int h:{4,std::clamp(f.t,2,14)}){
		V c=rec.p+rec.v*tab.drift[h]+take*tab.act[h],d=other.p+other.v*tab.drift[h]+run*tab.act[h];
		add((c.x-f.q.x)/2200.);add(side*(c.y-f.q.y)/1800.);add((d.x-f.q.x)/3000.);add(side*(d.y-f.q.y)/2100.);
		add(norm(d-c)/3100.);
	}
	for(int i=0;i<motionCount;++i)add(index==i);
	add((s.p[closest].p.x-s.p[5-closest].p.x)/3300.);add((s.b.x-6000.)/4000.);add((f.q.x-8100.)/2900.);
	add(s.exchanges/5.);add(s.stagnant/3.);add(f.error/450.);add((11200.-other.p.x)/4800.);add((f.q.x-other.p.x)/3000.);
	return v;
}
alignas(32) float motorModelW0[3456];
const int expanded_motorModelW0=expandRice(
"6b_ukjwpi^O$qIU(!!AtlTwk&sR^h>RMR8`gc%=6%QZtttgZ5/8DbB1*6j3Us`ig|J2*AryFo0h1CXQysN#|P1dA-chZ*Tyy091oy6JuQ3-4Ib6@ff}AfuQs*<bC07U9e(D2M</E5iV4wuUkcDF!g2u7FHcfXrd8otmJ*e~W{Um!#uqWzJPvGGdLz1wdW_MIF-pV|S}a7!QGU0eMDkBEck2Mccq49XxGAw&NkUJitDAQ1nCy841BNY|u1|FcC1@T`g+*9u!j>PG/{fQAW6Hn0MWB2Qdn^#AXK!wVnuNTys+>&umK`gf=wL#<A{n}Mt0Jsi>57NTDt#pa0Kb9Fbf@q8gZprg1S_HzA|e^EYI`dCm/q9vKjMu#ym<F>u{Uh-C3hAzJ<pfKWuGyXy5!OD^ZS2E*%ax>3`6em@#4cI)x)jMHGlc30z$Fp9#Tp_6pZoc3T3Rbeybct}l$A!v9qM7+dEhAJ=xQb!$Z5(oqmBZ{XdSnfK_WEvhAE_FwT*<&pjhk}h@!c8e03gIyUGgNGd%KOnFphW}QSV%Ro0xynCYKCl!rfw6-5)WgOH&2!{U~u3=8jP%0!#%%gzbB%~k-_aB)1!lKm5xm_MLCJVngKOa3DK()$n~~6xdxCF^Bk@(sw0d|5V$Y`v;`)@WohaH;igbL1q>vhU|o;OGEz8#`~)DlM`We5j0Y_>YKJihHx&)xF#vGVwQUDPo7PC>UVy<Mm6cN%GH5Y2f!nMlnudv~7NYbfShDUN{*dL)D/^4qZ$)M6&m5x)3I_r@=hz0`He3mzo^@18</Od0p#8O4bwz}%|I`!tf*JTd7!C65i+<@zLAas8r#Bhj2n&~IY5k6Zu^N1Z!p2(}*7mM@!o<P|(dJx@k5F#7(CB1bUuLRem&{VQH%@RIJllF^kI1Y(1#-!Dz<5-0=bgatOBA~3x659bGcM/_{~Sd{$captjWuMi5P8+A*m-@DC|Rp{%tSJfq-7)0NJ1d2r4XP1MJ%%6gtfWzlC5#=5$a$Vrp8AS|E_ZHT^7&30/~bQkY`y`@F^y#L<kLYhM~Jm$/yAg2>jRyIdH/45M(V9tBX/5)wbM|Vv/(d|ka(#{EZ&Vd7zJP*FK3S+wU<jY3k$2PKRNK)Ebv=G<8GMn>X-aeo=HOUQ{;TL/Mf4h0J|)4to%#c)2eGf<VkJD0mYFm`K4lyUlEuh#1}h281|u;5QJJHll<#9&$@gCaGCH88GD+z!_oE!|!C9;gAe_@bXltq78XoaVkighzKwxd*aHA#o!K_YvGE4$^jeljxw0bJTt&Y)G{(M&y5#H9JRhmLU7x0COoknd&UWcpar<Ce>C}c$*wDF7Fl4jC`Guf0DEqqr&Y4@aqqfJQ9WI<^zg%Lxl&_6lcvw35Nb|uwXh=vZ_0_V$js+si6nOjx}2B`=F&J+vB2c7jSbZGVpV#9X;4gJa-ro^<N`cw$axVENH-l!3=FB8&_X}I)YMsEBBC-NLYpb$jYqjHO40z$R3Y+-6d>>`^;xUT6o3K&*n_p-npMO>!r%o_(&*Tc1js-F1F=;d5Css(MBPSWQc<!(HU}WIq)BVRGl|YnOku/8GRd@oas>1+Ou#(Sk0d%qLWK$oHPv4*UKIu/U3xcYO_<Za5+JeSm^4Ddg@3@xnMIRTg^G~_9qg4QF&;-)>#bffwF83yPPgL$Dww8mhLo|b$O2gcNg{CS!ZMwpCLk3MII;vV#SC`sNHj-YA;AQ(d!$VXzON*xdT>#uOp=Tll#>E9=gt;!bhZaHcTgaU!d+3#{zF1BcS~#(9o1Q+h(nXN3VxFGMJ{`Y_SuCudnl+8mzM4A^1uo2W5dqB0md89cs9MS4#`zv{7<#{a%FW-9H_(AEs~{ql4hCGVFm/A86F9QGF<{=W|}B8g`9p4fatmCQt~#<8)z8l%$aJ_{jTT+4TFu9o>`FN6GBwRv99Hg2qvI}lajj<5aK!^W(K`U#fES{nRl<$DVS)i!1;|OEau>d*2dccb7aKES(gMR%^/a=iWd(yB{Z}iyT=<M%LOz<2cV-+%Da|&zC$(1A&wXVRHH6Q#cY`2*)jma5ES9j5o&Re*P#)E4X06362KFvCZUp!goVX4VNl}%$S96_7+8=Y0V7PnF<ZQlfh1E1l2&t$=/z3}*/+p)B(kxw<uVi(#goZ2bz-QH60aY2^OY!`!G&bk4*7q|2WCnKn<gEUDcAfV5aJ|{F7&-|%~2qd>41A8>jHV7Xg5us5(yXOhS&w2$KB0J^QQ+rEG!{kQnjh1%P9j6EYrMztkB0j*)I$*A1F}U^XjZ`ggc>D7LwC486-0h5v-D>1R3c>I!JH<t&lf@aR}$uk{Su{Kyu0lfJ9-2G*@Vu2@a~3GZBSM5CL#R#J/fCy@f>07d72Idb/Qlf2|oc-~$nB+I(>I{19A|;O6ncjH(C!@)3C/f9mkhE(yRhsDVR>Pz-{A&V-Br3Kaps2A=Qu%rekL0B8/vg^nUnfU&@Ap;6RgfN3J40Y/kD>X1zt1T|6NJ4_x)kRU=~fFr;$AZkiPB#f*O07D3+YzqkrV3bD)h=L3tA)qrtkubt4k0|)boWfB_BfM){LI4=0FwhYg1tERpfDf`)$_alhSsoF{2n4QmM|}(k0Vk*`6XZA/90E8&A}*2l;|Y)==7A$hMF9u}l%-(G09Y~i8iHvCB#~r!&89RQk6QwVB;/LuwBvA!a5*Cp-qC/t2!;blAc6qCnNC6_W+8G2W0+#TFqkon0Z0sVgkU)a1%!wS#K%a@jI5CeCws72Oh*Eq4M+l`L5}9VHKNGvfYw1ksF4-T5lS-}{0M5S)M9I8Ufdn-HqaU$)}NQaAiSgpL^`Y&L|cfqVa/x=RE=gRFUG@/H7HT0AcK)YO2mLep}UkVfm>&Jm5W%<Se2wi(~M70$0>AxDut($qDm*8e0shqgB96S$&<q(vcO&f(tdQ;k<QEiI&7wqDh~hVBh9M7bT1n~Jd*T>q|J8`m~^Z=5FZd0u@{!R3{IJGRT%+9bwLD(e2znmL~{l*Onhocj_;>Z4Tnk;HA4&OI9jm;<zY-V07^HF1;/+v#fljSxkW(6c*h}(ouVM6F/&VGfv=B5=TXX$q9Le7L{^>%DUod|1ZXV~kuNX=#;Q@`FvxNZQUMY$",motorModelW0,4,2.5530875591e-02f);
alignas(32) float motorModelB0[48];
const int fixed_motorModelB0=expandRice(
"fBQ1bw<`NKRg&b7`X)U)q%2@3rk(94mH$QYr_sa)yLRV!%FLN&U/69RGH}c>TKRmwY~oVQ+sZmqQlGmy(G=aJB;85@k`U*}gNzmX@9IVYk)6<-ASD0*",motorModelB0,13,0x1p-17f);
alignas(32) float motorModelW1[1344];
const int expanded_motorModelW1=expandRice(
"JcPj!d4O}hTruJ87fV88O-LI8xM7Z%QAfTT;*<}+9bS*+Du6xh`KFiL99cGlOQ-8NxOKoQ(}/(ZG0-1JS68^yhvoi_KJQh(qDs8J6m}d8(5F$0^ex1F1d=R2q;f_/Yr6d2udGp(SqZj*cymE4O/n5d4w+Cw-w1GP$4-2PhAAY9X#i1wY>-o7CQTq3227cUVI;/_Kr|*@mbk=n=cc+VZd/T1;msb>5mhRVFQ>I*0$erhBPl-mj<7l<b{)N*eZ9f2l20C6mFdCZ<+uAcfZvNppdUiIGH(0(e=1<rgGztxU-gck}Lx1od*xVh8r0k)k67Oahu&f4)6>sn1%2Vs;Z`%8*j;4Q_6wTA`500}Zy3qI7dP!eXQ42m0k;H<<7/KN_Mv>qY5-sd9`>-kTBvx6c=q_4kO!s0hLj/n{E>Wq<KO>I0%`WfEWA^5K3n{{2)awon-xGb6A*{Yrn&RvUzUq4s/n5f=O@B!(*7<h(QG+AQFPy%O@;)o7tM=f|S|)aOR@`~e<vMK>BYO8TsQ`W1|o&tZU{CO`u>Mbr%CYtPwTS~BvMi*8|afUl@wRnCkmmBh4l+1ba8T4s|D}3LDm!T2a8A*<<mTZ|IQD|wVKdb{O5e|oH*f)1nX&k4>BVnd9ufH>7PrfML#uoYlmx$`#bX2d92MBP*FUGK&z&Di^;O5Rq{xCN49djo+!5t+5/vMJbGou4klhwKRLY5&8~w3*;eIiuj5R;aq&sASaR|$TB6oD<4JH<vXVbfpLo7qu}{Qt#mR3#wYwK8eJL!qPx1OGiWvwvkAYE;d}#)XxABbQCl%gNe*X{T;pc@xxjKCQYIuVhViEGoJ%opULk~Y!I9F99;a#D6R$P)(g$bID6)91$fev$E4QAgn+wFRJMTd&`|J+Eezdxsc|/yXazFgSCPHug/{TXBr2)v)m`jJ2dm;oNGRm66x8Fr#q`)yJZj0i8A#jCmi-`JX|y^+Bt@ig$@O29o%n`(ozB3mnWW~/Hjl}hWX=$UN=C^N0Lk>~%#g9vxB<gA-NhU$0AW3VCkFbROvx^sRBPtYaDFZlQ%DTkg3KZ>c!4QKGH1RXw=WsydHUxFuA0-leFQCSuUO!>TDk02rcFXIjP_C/jr2E3F~vsKvdq*0L}w~(%yD%#+1T0Nh(f~C`0HDK3fNMfgCxQ8}-$y(Ti2f0;A2mgh6E6Ld<gO>i*RA/%6bOTDhufg`tKF{MuV^JdvQThCH_!b1JLG~cTqW|1(GUN_kjKOEAx9XfcChb7RTlT~UEKaM-j&VCv^h=BJ;h&M1p(*G+PRXG+RVB=-arUhlL*5OrVwKkIOa;*CWE^*mqDPx(^*SnVI~;lu@N9&!",motorModelW1,4,2.0355156693e-02f);
alignas(32) float motorModelB1[28];
const int fixed_motorModelB1=expandRice(
"rFFR#g=DSH`JB!amX~>6*I`bq#^^P^{6z!9kHQBd@SiTnr;g}-2C/Y&BYloYkO5u8{Tzg{",motorModelB1,13,0x1p-16f);
alignas(32) float motorModelW2[168];
const int expanded_motorModelW2=expandRice(
"{o8bk`#puN(PoAVb4IcdH>%XO5KP&t9AdqU--V74f`XsrfC0DW@D-%7n3F7yReEs6G{D!NeUJdy_|^/K2`M_I^<0GF%r-ci9<LMbfDbQ$+vETPJ!$^6Ky-e=jffV6-R}jRf&C`byZ|tU#TbF0RSw!m8i8XkXpjjy@`T{uaR@ii7hQnCPtrHg6gTLro/ob#",motorModelW2,5,1.1971377165e-02f);
alignas(32) float motorModelB2[6];
const int fixed_motorModelB2=expandRice(
"{5n7xIc)KL!)yec",motorModelB2,13,0x1p-16f);
inline std::array<float,6> motorModelPredict(const std::array<float,72>& f){
	alignas(32) float a[48],b[28];std::array<float,6> z;
	std::copy_n(motorModelB0,48,a);for(int i=0;i<72;++i)for(int k=0;k<48;++k)a[k]+=f[i]*motorModelW0[i*48+k];
	std::copy_n(motorModelB1,28,b);for(int i=0;i<48;++i)for(int k=0;k<28;++k)b[k]+=std::max(0.f,a[i])*motorModelW1[i*28+k];
	std::copy_n(motorModelB2,6,z.begin());for(int i=0;i<28;++i)for(int k=0;k<6;++k)z[k]+=std::max(0.f,b[i])*motorModelW2[i*6+k];
	return z;
}
inline double motionScore(const MotionRow& row,int index){
	if(!index)return 0.;
	auto z=motorModelPredict(row);auto p=[](double a){return 1./(1.+std::exp(-clip(a,-15,12)));};
	double harm=.48*p(z[0])+.52*p(z[2]),gain=.48*p(z[1])+.52*p(z[3]);
	return 185.*(gain-harm)-20.*z[4]-15.5*z[5]-1.15;
}
inline void jointMotion(const Frame& s,Memory& m,const Catch& f,bool release,V a[2]){
	const int receivers[]={0,1,0,1,2,0,2,1,2};const int runners[]={0,0,1,1,1,2,2,3,3};
	int who=f.who,runner=1-who;int current=m.joint;
	if(release){
		V take[3]={a[who],arrivingVelocity(s,who,f.t,f.q,a[who],1),arrivingVelocity(s,who,f.t,f.q,a[who],2)};
		V run[4]={a[runner],outletVelocity(s,runner,f.q,f.t,a[runner],1),outletVelocity(s,runner,f.q,f.t,a[runner],2),outletVelocity(s,runner,f.q,f.t,a[runner],3)};
		double best=-1e30;int chosen=0;
		for(int j=0;j<motionCount;++j){
			auto ftrs=motionRow(s,f,j,take[receivers[j]],run[runners[j]],a[who],a[runner]);
			double merit=motionScore(ftrs,j);
			if(merit>best){best=merit;chosen=j;}
		}
		m.joint=chosen;m.jointWho=who;m.jointEnd=s.t+std::min(8,std::max(2,f.t-1));
		a[who]=take[receivers[chosen]];a[runner]=run[runners[chosen]];return;
	}
	if(current && s.t<=m.jointEnd && who==m.jointWho){
		a[who]=arrivingVelocity(s,who,f.t,f.q,a[who],receivers[current]);
		a[runner]=outletVelocity(s,runner,f.q,f.t,a[runner],runners[current]);
	}
}
inline bool nextShotSafe(const Frame& base,const Path& centers,const Frame& next,const Shot& shot){
	if(!shot.t || shot.t>14 || shot.guaranteed<22.)return false;
	Ball b=next.b;b.vx=shot.k.x;b.vy=shot.k.y;
	for(int j=1;j<=shot.t;++j){
		V raw=b.pos()+V{double(b.vx),double(b.vy)};int end=advance(b);
		if(end<0 || enemyGap(base,centers,b.pos(),j+1,end==1,0)<18.)return false;
		if(sq(raw-b.pos())>1 && enemyGap(base,centers,raw,j+1,true,0)<15.)return false;
	}
	return true;
}
inline bool setUpShot(const Frame& s,const Path& path,int who,const Shot& shot,Memory& m,Team& action){
	if(s.exchanges<1 || s.age<6 || s.t<=m.setupUntil || s.left<8 || s.b.x<5500 || s.b.vx<15 || shot.guaranteed>14.)return false;
	const V raw=s.b.pos()+V{double(s.b.vx),double(s.b.vy)},coast=s.p[who].p+s.p[who].v;
	double dist=norm(raw-coast);if(dist>540. || dist<220.)return false;
	for(int j=2;j<4;++j){if(available(s.p[j],s.b) || norm(raw-path.center[j][1])<570.)return false;
		for(int i=0;i<j;++i)if(norm(path.center[j][1]-path.center[i][1])<700.)return false;}
	soccer::Game g;g.bx=s.b.x;g.by=s.b.y;g.bvx=s.b.vx;g.bvy=s.b.vy;
	for(int j=0;j<4;++j){const auto& p=s.p[j];g.px[j]=int(p.p.x);g.py[j]=int(p.p.y);g.pvx[j]=int(p.v.x);g.pvy[j]=int(p.v.y);g.cd[j]=p.cd;}
	int other=1-who;V ray=unit(raw-coast),side={-ray.y,ray.x};
	V support=corridor(s.p[other],positionAccel(s.p[other],{clip(s.p[other].p.x+750.,2900.,11310.),clip(s.p[other].p.y,1670.,6330.)}));
	V motions[]={limited((raw-coast)-ray*478.,40.),ray*40.,unit(ray+side)*40.,unit(ray-side)*40.,{40,0}};
	for(V a:motions){soccer::Action acts[4]{};a=corridor(s.p[who],a);auto clone=g;
		for(int i=0;i<2;++i){auto v=roundedAccel(i==who?a:support);acts[i].ax=int(v.x);acts[i].ay=int(v.y);}
		if(clone.step(acts)>=0)continue;auto f=fromGame(clone);f.left=s.left-1;
		if(!available(f.p[who],f.b) || f.b.x<=s.b.x || std::min(f.b.y,8000-f.b.y)<900)continue;
		Path next(f);Shot found;
		for(int rail=0;rail<3;++rail)for(int y:{3012,4988,3220,4780,4000}){
			double gy=rail==0?y:(rail==1?150.-1.25*(y-150.):7850.+1.25*(7850.-y));
			rateShot(f,next,impulse({12250.-f.b.x,gy-f.b.y}),found);
		}
		if(!nextShotSafe(s,path,f,found))continue;
		m.setupUntil=s.t+2;m.setupTick=s.t+1;m.setupWho=who;m.setupX=found.k.x;m.setupY=found.k.y;m.setupFlip=s.flip;
		m.expected=s.b;advance(m.expected);m.finishing=false;m.receiver=who;m.due=s.t+1;
		assign(action.a[who],a);assign(action.a[other],support);return true;
	}
	return false;
}
struct LaneDeck{Option o[7];bool good[7]{};double score[7];};
inline void deepRoutes(const Frame& s,const Path& path,int k,const Option& previous,LaneDeck& menu){
	menu.o[0]=previous;menu.good[0]=true;std::fill_n(menu.score,7,-1e20);const bool close=s.b.x>8650;int mate=1-k;
	for(int who:{k,mate})for(int t:{5,7,9,12,15}){if(t<(who==k?6:s.p[who].cd))continue;V center=path.center[who][t];double sign=s.b.y<=4000?1.:-1.;
		for(int aim=0;aim<5;++aim){V direction=unit(V{1.,sign*(aim==0?0.:aim==1?.70:aim==2?-.70:aim==3?1.85:-1.85)});V point=center+direction*(tab.radius[t]*(who==k?.79:.70)+455.);if(point.x<s.b.x+180. || point.x>11540. || point.y<1180. || point.y>6820.)continue;
			Kick kick=targeted(s.b,point,t,0);if(!kick.x || !feasibleRelease(s,kick))continue;
			Ball b=s.b;b.vx=kick.x;b.vy=kick.y;double clearance=4500.,early=4500.;for(int h=1;h<=t;++h){if(advance(b)){clearance=-1e5;break;}double g=enemyGap(s,path,b.pos(),h,false,0);clearance=std::min(clearance,g);if(h+2<t)early=std::min(early,g);}
			if(clearance<(close?-95.:-70.)||early<15.)continue;
			int cat=who!=k?4:aim==0?1:(aim==1||aim==3?2:3);double gain=(point.x-s.b.x)/1000.;double rank=gain-.115*t+.00063*std::min(clearance,1200.)+.00022*std::abs(point.y-4000.);
			if(rank<=menu.score[cat])continue;Option o;o.pass={kick,who,t,b.pos(),rank,clearance,early};o.kind=0;menu.o[cat]=o;menu.good[cat]=true;menu.score[cat]=rank;}}
}
inline Option p3Deep(const Frame& s,const Path& path,int k,const Option& base,const Shot& shot,bool recovery){
	double front=std::min(s.p[2].p.x,s.p[3].p.x),back=std::max(s.p[2].p.x,s.p[3].p.x);
	if(s.left<15 || base.pass.who<0 || (!recovery && (s.unseenOpening || !s.parkThreat)))return base;
	if(recovery){if(s.b.x<760 || s.b.x>8100)return base;}
	else {bool withdrawing=s.age>0 && s.age<6 && s.exchanges==0 && front>7460 && s.p[s.p[2].p.x<s.p[3].p.x?2:3].v.x>51.;
		if(s.b.x<4300 || ((!withdrawing || back<9910.) && (front<8870 || back<10050 || (s.exchanges==0 && front<9650))))return base;}
	LaneDeck d;deepRoutes(s,path,k,base,d);
	if(shot.t && shot.guaranteed> -225. && shot.reactive> -65.){d.good[5]=true;d.o[5].kind=1;d.o[5].pass={shot.k,k,shot.t,{12250.,4000.},0.,shot.guaranteed,shot.reactive};}
	P3Row rows[6]{};for(int i=0;i<6;++i)if(d.good[i]){auto& a=d.o[i];auto p=a.pass;if(recovery&&i && (p.full<80.||p.lag<125.)){d.good[i]=false;continue;}
		if(i && !a.kind){Ball free=s.b;free.vx=p.k.x;free.vy=p.k.y;int end=0;for(int h=0;h<p.t+9&&!end;++h)end=advance(free);if(end<0){d.good[i]=false;continue;}}auto f=p3Features(s,p.who,p.t,p.q,{double(p.k.x),double(p.k.y)},{},i,recovery?2:0);
		f[46]=float(clip(p.full/750.,-4.,4.));f[47]=float(clip(p.lag/750.,-4.,4.));f[48]=float(clip(base.pass.full/750.,-4.,4.));f[49]=float((p.q.x-base.pass.q.x)/2100.);f[50]=float((p.t-base.pass.t)/13.);f[51]=float(base.kind);f[52]=float(i==0||i==5?0.:p.who==k);f[53]=float(clip(shot.guaranteed/750.,-4.,4.));rows[i]=f;}
	return d.o[p3Select(rows,d.good,6,recovery?2:0)];
}
struct FirstControl {int who=-1,steps=0; V take,run;};
inline double insideField(V p){return std::min({p.x,12000.-p.x,p.y,8000.-p.y,(std::min(p.x,12000.-p.x)+std::min(p.y,8000.-p.y)-1000.)*.70710678});}
inline bool controlWitness(const Frame& s,const Path& path,const FirstControl& choice){
	if(choice.who<0 || choice.steps<1 || choice.steps>12)return false;
	Player p[2]={s.p[0],s.p[1]};Ball ball=s.b;int who=choice.who;
	if(available(s.p[2],ball)||available(s.p[3],ball))return false;
	for(int t=1;t<=choice.steps;++t){V raw=ball.pos()+V{double(ball.vx),double(ball.vy)};if(advance(ball))return false;
		for(int i=0;i<2;++i){auto& a=p[i];a.v=a.v+(i==who?choice.take:choice.run);a.p=a.p+a.v;
			a.v={double(int(a.v.x)*9/10),double(int(a.v.y)*9/10)};
			if(insideField(a.p)<302.)return false;
			if(sq(a.p-raw)<450.*450.){if(i!=who || t!=choice.steps || insideField(raw)<152.)return false;
				int dx=int(raw.x-a.p.x),dy=int(raw.y-a.p.y),d=int(soccer::isqrt(dx*dx+dy*dy));if(!d)return false;
				int pen=451-d;ball.x=int(raw.x)+pen*dx/d;ball.y=int(raw.y)+pen*dy/d;if(insideField(ball.pos())<152.)return false;}
}
		if(norm(p[0].p-p[1].p)<602.)return false;
		double radius=41.*tab.act[t]+14.15*(t-tab.drift[t])+1.;
		for(int j=2;j<4;++j){V c=path.center[j][t];if(insideField(c)<301.+radius)return false;
			if(norm(c-raw)<=radius+451. || norm(c-ball.pos())<=radius+(s.p[j].cd>t?451.:501.))return false;
			for(auto a:p)if(norm(c-a.p)<=radius+601.)return false;}
		if(norm(path.center[2][t]-path.center[3][t])<=2*radius+601.)return false;
	}
	return s.p[who].cd<=choice.steps && sq(p[who].p-ball.pos())<=499.*499.;
}
inline V outlet(const Frame& s,V q,int who,int t,int action){int runner=1-who;auto p=s.p[runner];double side=q.y<4000?1.:-1.;
	if(action==0)return roundedAccel(supportDrive(s,runner,q,t));
	double x=q.x+(action==3?900.:(action==2?3050.:2150.)),y=4000.+side*(action==3?-1100.:(action==2?1650.:760.));
	if(action==4){x=std::max(q.x+1300.,p.p.x+2300.);y=clip(p.p.y+p.v.y*4.,2150.,5850.);}
	return roundedAccel(corridor(p,positionAccel(p,{clip(x,1600.,11050.),y})));}
inline FirstControl firstControl(const Frame& s,const Path& path,Memory& m){
	if(m.proofUntil>s.t && m.proofWho>=0){auto v=m.proofTake,u=m.proofRun;if(m.proofFlip!=s.flip){v.y=-v.y;u.y=-u.y;}
		FirstControl old{m.proofWho,m.proofUntil-s.t,v,u};if(controlWitness(s,path,old))return old;}
	if(available(s.p[2],s.b)||available(s.p[3],s.b))return {};
	Ball ball=s.b;for(int t=1;t<=12;++t){if(advance(ball))break;V q=ball.pos();for(int who=0;who<2;++who){if(s.p[who].cd>t)continue;V center=path.center[who][t];
		if(norm(center-q)>492.+tab.radius[t])continue;
		V relative=unit(center-q);if(sq(relative)<.4)relative={-1.,0.};V tangent={-relative.y,relative.x};
		V runner=outlet(s,q,who,t,0);
		for(double spread:{0.,-.64,.64,-1.45,1.45}){V target=q+unit(relative+tangent*spread)*474.;V take=roundedAccel(limited((target-center)*(1./tab.act[t]),40.));
			FirstControl result{who,t,take,runner};if(!controlWitness(s,path,result))continue;
			P3Row rows[5];bool possible[5]={true};V moves[5];moves[0]=runner;
			for(int k=0;k<5;++k){moves[k]=k?outlet(s,q,who,t,k):runner;auto v=result;v.run=moves[k];possible[k]=!k||controlWitness(s,path,v);rows[k]=p3Features(s,who,t,q,take,moves[k],k,1);}
			int sel=p3Select(rows,possible,5,1);result.run=moves[sel];return result;
		}} }
	return {};
}
inline V retreatRun(const Frame& s,const Catch& f,int runner,V base,Memory& m){
	if(!s.parkThreat || s.exchanges<1 || s.exchanges>3 || s.age>34 || f.t<2 || f.error>100. || s.b.x<4750)return base;
	const auto& near=s.p[s.p[2].p.x<s.p[3].p.x?2:3];double far=std::max(s.p[2].p.x,s.p[3].p.x);
	if(near.p.x+near.v.x*3.<8870. || far<9980. || (near.v.x<-160. && near.p.x<9900.))return base;
	auto movement=[&](int k){if(!k)return base;auto p=s.p[runner];double side=f.q.y<4000.?1.:-1.;
		double y=k==1?4000.+side*850.:k==2?4000.+side*1700.:k==3?4000.-side*1200.:clip(p.p.y+p.v.y*4.,1950.,6050.);
		V target={clip(std::max(f.q.x+(k==3?920.:2350.),p.p.x+1850.),4000.,11190.),y};return corridor(p,positionAccel(p,target));};
	if(m.wingEnd>s.t && m.wingWho==runner)return movement(m.wingMode);
	P3Row rows[5]{};bool ok[5]={true,true,true,true,true};for(int i=0;i<5;++i){auto v=movement(i);rows[i]=p3Features(s,f.who,f.t,f.q,base,v,i,3);}
	m.wingMode=p3Select(rows,ok,5,3);m.wingWho=runner;m.wingEnd=s.t+std::min(f.t,5);return movement(m.wingMode);
}
inline bool prepareLane(const Frame& s,const Path& path,int who,const Shot& shot,Memory& m,Team& team){
	if(s.unseenOpening || who!=0 || m.opening>4 || s.exchanges || !m.ourStart || s.left<20 || shot.guaranteed>14. || (m.probeUsed && m.probeEnd<=s.t))return false;
	int front=s.p[2].p.x<s.p[3].p.x?2:3;auto d=s.p[front];bool deep=d.p.x>9020. || (s.age>0 && d.p.x>7450. && d.v.x>54.);
	double history=m.retreatMass>.1?m.retreatYes/m.retreatMass:0.;if(!deep && !(m.retreatMass>1.6 && history>.79))return false;
	double sign=s.b.y<4000.?1.:-1.;bool ok[5]={true};P3Row rows[5]{};V moves[5],runs[5];int lengths[]={0,1,2,3,2};
	for(int i=1;i<5;++i){V a=roundedAccel(i==3?V{36.,sign*16.}:i==4?V{36.,-sign*16.}:V{40.,0.});V v=s.p[who].v+a;V p=s.p[who].p+v,raw=s.b.pos()+V{double(s.b.vx),double(s.b.vy)};V ball=raw;if(norm(p-raw)>497. || insideField(raw)<150. || insideField(p)<303.)continue;
		V delta=raw-p;if(sq(delta)<450.*450.){int dx=int(delta.x),dy=int(delta.y),dist=int(soccer::isqrt(dx*dx+dy*dy));if(!dist)continue;int pen=451-dist;ball=raw+V{double(pen*dx/dist),double(pen*dy/dist)};}
		if(norm(p-ball)>499. || p.x<=s.p[who].p.x+.5 || std::min(norm(s.p[2].p-s.b.pos()),norm(s.p[3].p-s.b.pos()))<900.)continue;
		bool clear=true;for(int j=2;j<4;++j){V c=path.center[j][1];if(norm(c-p)<830.||norm(c-ball)<725.||norm(c-raw)<725.)clear=false;}if(!clear)continue;
		auto run=roundedAccel(outlet(s,ball,who,2,i));if(norm(s.p[1].p+s.p[1].v+run-p)<611.)continue;ok[i]=true;moves[i]=a;runs[i]=run;
		auto f=p3Features(s,who,lengths[i],ball,a,run,i,4);f[46]=float(history);f[47]=float(std::min(3.,m.retreatMass)/3.);f[48]=float(deep);f[49]=float(clip(shot.guaranteed/720.,-4.,4.));f[50]=float(clip(shot.reactive/720.,-4.,4.));rows[i]=f;}
	int pick=m.probeMode;if(!m.probeUsed){pick=p3Select(rows,ok,5,4);m.probeMode=pick;m.probeEnd=s.t+lengths[pick];m.probeUsed=true;}
	if(!pick || !ok[pick]){m.probeEnd=-1;return false;}assign(team.a[0],moves[pick]);assign(team.a[1],runs[pick]);return true;
}
using OpeningRow=std::array<float,14>;
inline OpeningRow openingEvidence(const Frame& s){
	const auto& f=s.p[s.p[2].p.x<=s.p[3].p.x?2:3];const auto& b=s.p[s.p[2].p.x<=s.p[3].p.x?3:2];
	double side=s.b.y<4000.?1.:-1.,fy=side*(f.p.y-s.b.y)/2200.,by=side*(b.p.y-s.b.y)/2200.;
	return {float((f.p.x-9600.)/1250.),float((b.p.x-11000.)/800.),float(fy),float(by),float(side*(s.p[1].p.y-s.b.y)/1550.),
		float(std::abs(s.b.y-4000.)/610.),float(std::abs(fy-by)),float(f.v.x/160.),float(b.v.x/160.),float(side*f.v.y/200.),
		float((b.p.x-f.p.x)/2350.),float(side*(f.p.y-4000.)/1900.),float(side*(b.p.y-4000.)/1700.),float(s.p[1].p.x/3100.)};
}
float ogw0[224];const int oginitw0=decodeByte("94IXGoscJe/2+BH18Of+/wTy7/gDAPP/AQQC8eIEBvL7ygQ5xMn6JPT5EBwu8yTi+SgQBcoQDw/+9CEfUtQE1Db/+TgG6PwQBDYT+RokJvL/FQv+COPw9Qz8FubR2REgAsAl7uHq2yMhAAr/kfEUFhXEBgv0+xcrFRIUHg0YMwMIriYHQvkPBSj8/LbsAjks/xbSEOfmLujbAhZHAs//IAsY/zsXLQf7EQvbOiUL1v0M9wvtHxT9GvgN+wMvPw3r/xoWDxPn4xnpARj9JusO6vMq0QcxBw4I3vXcLP/sCgA=",ogw0,1.84113607e-02f);
float ogb0[16];const int oginitb0=decodeByte("+pDNK/V+/wwa/xr7i+b3QA==",ogb0,6.09842595e-03f);
float ogw1[128];const int oginitw1=decodeByte("ERf3ABQJDQCClQEAtqQBAO38AwDoAAIA5uUBAPz2AQC9tgAAp6v/AO/lAgDj4gIA6ej8APXa9wD5BwAA8t0AAPfc/gADAvsAEw4KAAUM8wDv7P4A+eL8AOXh/wDz+vsAoNMAALbOAACUz/8A0NgAABTsAgDm+wMA4ewBAOTlAQA=",ogw1,2.97316387e-02f);
float ogb1[8];const int oginitb1=decodeByte("0x78AIIPQQA=",ogb1,2.61773309e-03f);
inline bool allowOpening(const OpeningRow& f){
	float a[16],z[8];std::copy_n(ogb0,16,a);std::copy_n(ogb1,8,z);
	for(int i=0;i<14;++i)for(int j=0;j<16;++j)a[j]+=f[i]*ogw0[i*16+j];
	for(int i=0;i<16;++i)for(int j=0;j<8;++j)z[j]+=std::max(a[i],0.f)*ogw1[i*8+j];
	auto p=[](double v){return 1./(1.+5.*std::exp(-clip(v,-25.,18.)));};double x=p(z[0])-1.45*p(z[1]),y=p(z[4])-1.45*p(z[5]);
	if(f[13]<0.f){double margin=std::min(p(z[0])-p(z[1]),p(z[4])-p(z[5]));return margin>-.008 && z[2]+z[6]<.18f;}
	return 235.*(.245*(x+y)+.51*std::min(x,y))-7.5*(z[2]+z[6])-5.*std::max(0.f,z[3]+z[7])>.25;}
inline OpeningRow approachEvidence(const Frame& s){
	const int i=s.p[2].p.x<s.p[3].p.x?2:3;const auto& f=s.p[i];const auto& b=s.p[5-i];const double y=s.b.y<=4000.?1.:-1.;
	return {float((f.p.x-8850.)/1300.),float((b.p.x-10850.)/900.),float(y*(f.p.y-4000.)/1800.),float(y*(b.p.y-4000.)/1600.),
	  float((s.b.x-6200.)/2000.),float(std::abs(s.b.y-4000.)/2400.),float(f.v.x/230.),float(b.v.x/230.),float(y*f.v.y/200.),
	  float(y*b.v.y/200.),float(s.acc[i-2].x/40.),float(s.press[i-2]),float((b.p.x-f.p.x)/2000.),-1.5f};
}
inline Team canonical(Frame s,Memory& mem) {
	Team team;
	bool reset=s.b.x==6000 && !s.b.vx && !s.b.vy && s.p[0].v.x==0 && s.p[1].v.x==0
			   && (s.p[0].p.x==5500 || s.p[0].p.x==4500) && s.p[1].p.x==2000;
	bool expected=s.b.x==mem.expected.x && s.b.vx==mem.expected.vx &&
		((s.b.y==mem.expected.y && s.b.vy==mem.expected.vy) ||
		 (s.b.y==8000-mem.expected.y && s.b.vy==-mem.expected.vy));
	if(!expected || reset){mem.receiver=-1;mem.finishing=false;mem.due=-80;}
	if(mem.provisional){mem.provisional=false;mem.attack=false;}
	if(reset){mem.lateMix=true;mem.earlyPass=allowOpening(openingEvidence(s));
		mem.retreatReads=0;mem.retreatUntil=-1;mem.probeEnd=-1;mem.probeUsed=false;mem.ourStart=s.p[0].p.x==5500;mem.proofUntil=mem.recoveryEnd=mem.wingEnd=-1;mem.setupTick=mem.setupUntil=-9;mem.controlEnd=-1;mem.ly=0;mem.released=false;mem.exchanges=0;mem.stagnant=0;mem.previous=-1;mem.peak=mem.prevX=6000.;mem.rootCode=-1;mem.joint=0;mem.jointEnd=-1;mem.runLeft=0;mem.runWho=-1;mem.attack=s.p[0].p.x==5500;mem.opening=mem.attack?0:99;}
	else mem.opening=std::min(99,mem.opening+1);
	if(s.p[2].cd==5 || s.p[3].cd==5){mem.attack=false;mem.exchanges=0;mem.stagnant=0;mem.previous=-1;mem.peak=mem.prevX=s.b.x;}
	if(mem.ourStart && s.age==6){auto p=s.p[s.p[2].p.x<s.p[3].p.x?2:3];mem.retreatYes=.74*mem.retreatYes+double((p.p.x>8310 && p.v.x>65) || p.p.x>10020);mem.retreatMass=.74*mem.retreatMass+1.;}
	if(mem.ourStart && s.age<=12){int j=s.p[2].p.x<s.p[3].p.x?2:3;const auto& near=s.p[j];const auto& rear=s.p[5-j];
		bool early=near.p.x>7690. && near.v.x>70. && rear.p.x>9550. && std::abs(rear.p.y-4000.)<2350.;
		mem.retreatReads=early?std::min(8,mem.retreatReads+1):std::max(0,mem.retreatReads-1);
		if((s.age<=2 && near.p.x>9250. && rear.p.x>9950.) || (s.age<10 && mem.retreatReads>=3))mem.retreatUntil=s.t+42;}
	s.unseenOpening=!mem.earlyPass && mem.ourStart && mem.exchanges==0 && s.p[s.p[2].p.x<s.p[3].p.x?2:3].v.x<50. &&
		!(mem.retreatMass>1.6 && mem.retreatYes>.82*mem.retreatMass);if(mem.ourStart && s.age==6){auto row=approachEvidence(s);mem.lateMix=allowOpening(row);
	}
	s.parkThreat=s.t<=mem.retreatUntil && mem.lateMix; s.exchanges=mem.exchanges;s.stagnant=mem.stagnant;s.previous=mem.previous;s.peak=mem.peak;s.prevX=mem.prevX;
	int kicker=-1;
	for(int i=0;i<2;++i)if(available(s.p[i],s.b) && (kicker<0 || kickDistance(s.p[i],s.b)<kickDistance(s.p[kicker],s.b)))kicker=i;
	if(kicker>=0){if(!mem.attack&&!reset)mem.recoveryEnd=s.t+13;mem.attack=true;mem.proofUntil=-1;}
	bool alternative=expected && mem.receiver>=0 && kicker>=0 && kicker!=mem.receiver;
	Path path(s);
	if(expected && kicker>=0 && (mem.finishing || s.b.vx>=290)){
		bool close=available(s.p[2],s.b)||available(s.p[3],s.b);Shot natural;
		if(s.b.vx>80 && !close)rateShot(s,path,{s.b.vx,s.b.vy},natural);
		if(natural.t && natural.guaranteed>22. && natural.t<=19){
			mem.finishing=true;mem.receiver=-1;kicker=-1;
		}else if(mem.finishing && !close){
			auto redirect=shots(s,path);
			if(redirect.guaranteed<=18. && natural.t && natural.reactive> -95.)kicker=-1;
			else mem.finishing=false;
		}
	}
	if(expected && mem.finishing)kicker=-1;
	Shot observedShot;bool precomputedShot=false;
	if(alternative) {
		double danger=std::min(norm(s.b.pos()-s.p[2].p),norm(s.b.pos()-s.p[3].p));
		if(danger>930.){observedShot=shots(s,path);precomputedShot=true;if(observedShot.guaranteed<=14*tactical[7])kicker=-1;}
	}
	if(!mem.attack) {
		FirstControl witness=firstControl(s,path,mem);
		if(witness.who>=0){mem.recoveryEnd=s.t+witness.steps+13;mem.attack=mem.provisional=true;mem.opening=99;mem.receiver=mem.proofWho=witness.who;mem.proofUntil=s.t+witness.steps;mem.proofFlip=s.flip;mem.proofTake=witness.take;mem.proofRun=witness.run;
			mem.setupUntil=mem.setupTick=-9;mem.jointEnd=mem.controlEnd=-1;mem.ly=0;mem.runLeft=0;mem.peak=mem.prevX=s.b.x;
			assign(team.a[witness.who],witness.take);assign(team.a[1-witness.who],witness.run);return team;}mem.proofUntil=-1;
		Catch f=flight(s,path);
		assign(team.a[f.who],positionAccel(s.p[f.who],f.q));
		int cover=1-f.who;
		assign(team.a[cover],positionAccel(s.p[cover],{3500.,clip(4000.+.28*(s.b.y-4000.),3000,5000)}));
		return team;
	}
	Catch f;
	bool scored=expected && mem.finishing,wait=false;
	if(kicker>=0) {
		Shot shot=precomputedShot?observedShot:shots(s,path);
		if(mem.setupTick==s.t && mem.setupWho==kicker){Kick next{mem.setupX,mem.setupFlip==s.flip?mem.setupY:-mem.setupY};rateShot(s,path,next,shot);}
		if(setUpShot(s,path,kicker,shot,mem,team))return team;
		if(prepareLane(s,path,kicker,shot,mem,team))return team;
		Kick kick{};
		if(shot.guaranteed>(14.+12.*knobs[15])*tactical[7]) {kick=shot.k;scored=true;}
		else {
			bool opening=mem.opening<5 && kicker==0
						&& std::min(norm(s.p[2].p-s.b.pos()),norm(s.p[3].p-s.b.pos()))>870;
			Option opt=stagedLaunch(s,path,mem,kicker,shot,opening);
			opt=p3Deep(s,path,kicker,opt,shot,mem.recoveryEnd>=s.t && s.exchanges<=1);
			if(opt.pass.who<0) {
				double dx=clip((11000.-s.b.x)/6000.,0.,.35);
				kick=impulse({dx,s.b.y<4000?1.:-1.},240.);
			}
			else if(opt.kind==2)wait=true;
			else {
				kick=opt.pass.k;
				if(opt.kind==1)scored=true;
				else f={opt.pass.who,opt.pass.t,opt.pass.q,0};
			}
		}
		team.a[kicker].kx=kick.x;team.a[kicker].ky=kick.y;
		if(!wait){
			mem.stagnant=(mem.exchanges && s.b.x<mem.peak+390. && std::abs(s.b.x-mem.prevX)<940.)?mem.stagnant+1:0;
			mem.peak=std::max(mem.peak,double(s.b.x));mem.prevX=s.b.x;mem.previous=kicker;++mem.exchanges;
			s.b.vx=kick.x;s.b.vy=kick.y;mem.opening=99;s.p[kicker].cd=6;}
		if(wait)f={kicker,2,s.b.pos(),0};
	}
	if(f.who<0) {
		int left=mem.due-s.t;
		bool retained=false;
		if(expected && !scored && mem.receiver>=0 && left>=-1 && left<=30) {
			f=committedCatch(s,path,mem.receiver,left);retained=f.who>=0;
		}
		if(!retained)f=flight(s,path,mem.receiver);
		if(!retained && expected && mem.receiver>=0 && !scored && (f.error>0. || f.t>=5)) {
			Catch alt=flight(s,path,1-mem.receiver);
			double block=runnerGap(s,path,f.who,f.q,f.t);
			if(alt.error<=0 && (f.error>25. || alt.t+2<f.t || (alt.t+1<f.t && block< -170.))) {
				f=alt;mem.receiver=alt.who;mem.due=s.t+f.t;
			}
		}
	}
	if(kicker>=0 && !wait) {mem.receiver=scored?-1:f.who;mem.finishing=scored;mem.due=scored?-80:s.t+f.t;}
	mem.expected=s.b;advance(mem.expected);
	V accel[2];
	if(scored){
		for(int i=0;i<2;++i) {
			const auto& p=s.p[i];
			V a=positionAccel(p,{clip(p.p.x+800.,2000.,11030.),clip(p.p.y,1750,6250)});
			Ball check=s.b;
			for(int k=1;k<=6;++k) {
				V raw={double(check.x+check.vx),double(check.y+check.vy)};
				int end=advance(check);V diff=path.center[i][k]+a*tab.act[k]-raw;
				if(sq(diff)<540.*540.) {
					if(sq(diff)<1)diff={-1,0};
					a=limited(a+unit(diff)*(2.0*(555.-norm(diff))/tab.act[k]),40.);
				}
				if(end)break;
			}
			accel[i]=a;
		}
	} else {
		accel[f.who]=wait?V{40.,0.}:secureCatch(s,f.who,f.t,f.q);
		if(wait && mem.ly){
			int sy=(mem.rootFlip==s.flip?1:-1)*(mem.ly<0?-1:1);
			accel[f.who]=tab.dir[(128+mem.la*sy)%128]*40.;
		}
		if(!wait && s.adaptive>.42+.28*knobs[12])accel[f.who]=arrivalDrive(s,f.who,f.t,f.q,accel[f.who]);
		if(!wait && mem.ly && mem.lm && f.who==0 && s.t<=mem.controlEnd && f.t>=3){
			const auto& p=s.p[0];int n=std::max(1,f.t);V aim=f.q-path.center[0][n];
			V drive=unit(aim)*40.;if(mem.lm==2)drive=unit(aim+V{400.,0.})*40.;
			accel[0]=limited(accel[0]*.27+drive*.73,40.);
		}
		int runner=1-f.who;
		V base=supportDrive(s,runner,f.q,f.t);
		accel[runner]=runChoice(s,mem,runner,f.q,f.t,base,kicker>=0 && !wait);
		if(!wait){jointMotion(s,mem,f,kicker>=0,accel);accel[runner]=retreatRun(s,f,runner,accel[runner],mem);}
	}
	for(int i=0;i<2;++i)accel[i]=rails(s,i,accel[i],s.p[1-i].p+s.p[1-i].v*3.);
	int runner=1-f.who;
	if(kicker<0 && !scored && !wait)accel[f.who]=contestedReceive(s,f,accel[f.who],accel[runner]);
	if(kicker<0 && !scored && !wait)accel[f.who]=trapBall(s,f.who,accel[f.who],accel[runner]);
	accel[runner]=separateRun(s,runner,accel[runner],accel[f.who],true);
	for(int i=0;i<2;++i)accel[i]=corridor(s.p[i],accel[i]);
	if(kicker<0 && !scored && !wait)for(int i=0;i<2;++i)accel[i]=cooldownApproach(s,i,accel[i],accel[1-i],f);
	if(!wait && !scored)protectRebound(s,accel,kicker);
	if(kicker>=0 && !wait)dodgeKick(s,{team.a[kicker].kx,team.a[kicker].ky},accel);
	for(int i=0;i<2;++i)assign(team.a[i],accel[i]);
	return team;
}
inline double verticalBasis(const Frame& s,int i) {
	double cues[]={s.b.y-s.p[i].p.y,-s.p[i].v.y,double(s.b.vy),s.p[5-i].p.y-s.p[i].p.y,
				   s.p[0].p.y-s.p[i].p.y,s.p[1].p.y-s.p[i].p.y,s.p[5-i].v.y,s.p[0].v.y,s.p[1].v.y,s.b.y-4000.};
	for(double z:cues)if(z!=0.)return z>0.?1.:-1.;
	return 0.;
}
constexpr int NDyn=54;
using DynRow=std::array<float,NDyn>;
inline DynRow dynState(const Frame& s,int actor,int receiver,V target,int eta,bool observedKick) {
	int mate=5-actor;const auto& d=s.p[actor];const auto& other=s.p[mate];
	V b=s.b.pos();double sign=verticalBasis(s,actor);
	int nearest=sq(s.p[0].p-b)<=sq(s.p[1].p-b)?0:1;
	DynRow f{};int n=0;auto put=[&](double v){f[n++]=float(clip(v,-4.,4.));};
	put((b.x-8000.)/3000.);put(sign*(b.y-4000.)/2300.);put(s.b.vx/810.);put(sign*s.b.vy/810.);
	put((d.p.x-b.x)/2400.);put(sign*(d.p.y-b.y)/2000.);put(d.v.x/340.);put(sign*d.v.y/340.);
	put(s.acc[actor-2].x/40.);put(sign*s.acc[actor-2].y/40.);put(s.press[actor-2]);put(d.cd/6.);
	put((other.p.x-d.p.x)/3300.);put(sign*(other.p.y-d.p.y)/2500.);put(other.v.x/340.);put(sign*other.v.y/340.);
	put(s.acc[mate-2].x/40.);put(sign*s.acc[mate-2].y/40.);put(s.press[mate-2]);put(other.cd/6.);
	for(int i:{nearest,1-nearest}) {
		auto p=s.p[i];put((p.p.x-d.p.x)/2900.);put(sign*(p.p.y-d.p.y)/2300.);put(p.v.x/340.);put(sign*p.v.y/340.);
		put(p.cd/6.);put(i==receiver);put(norm(p.p-b)/3100.);
	}
	put((target.x-b.x)/2200.);put(sign*(target.y-b.y)/2000.);put(eta/17.);put(observedKick);
	const auto& r=s.p[std::clamp(receiver,0,1)];int t=std::clamp(eta,1,H);
	V coast=d.p+d.v*tab.drift[t],own=r.p+r.v*tab.drift[t];
	V goal={11550.,clip(4000.+.35*(target.y-4000.),3000.,5000.)};
	for(V v:{target-coast,own-coast,goal-coast,b-d.p-d.v*3.}) {V u=unit(v);put(u.x);put(sign*u.y);put(norm(v)/2400.);}
	put((norm(target-coast)-tab.radius[t])/900.);put((norm(own-coast)-tab.radius[t])/900.);
	put((norm(b-d.p)-norm(b-other.p))/2100.);put(s.age/32.);
	return f;
}
alignas(32) float modeW0[1944];
const int fixed_modeW0=expandRice(
"oZ6h85xTl#hpmaGSqpT9@ZmXM1Nr|<Z-kj{Bz|<rA}9ltutVhIuaJ~~0fb`3S96xQ>S^di()KN<b{fhFd5X~h8v}B^g#/XUjWBl=C4Jj<WXx5>hz=Y|3jrslf#xcw1-sP9<GGx;uZ>1OpqOFc1p`*HR-9jeQ{aK{b6BC_VQ@_Y+v=H}&4bCe{Lr#1%/+6FPUYOfJ=tH~vGIVN*YINY2TU$PZ$ofO%+sNNTbBMrV7}98*IOXlN)<%8236liL_-cnpG50)26/9v^aU1$l}u_>>h9X;Ay6>l=-/kMEb1rhcIg{(9x@K!(!nAq5>E@E2M+K^HX56StIj{k;/liW=;/Y+$/nU2W@N(a7;_~i;5;(E<ngL8j7PQ$tF/z=%%NWx;IvL#idE*!Mub({#7IaKRmzUIUaz@_f+d>*&EA59|KU&p_C%Fezd7D{29dl_n&aqqZr=8IILa0PSf-r-wiSC*!7%A4=H|N6rr7PABO40t4n5r{;X0J9vHa{!J~^tVvU^zueec4xF~P{m(`m;3_L}A!Gndq!S+3<*H9!%/$mz~Syt)r*ZFhymwg5^v#^!6IE|TG_Rn6q6tXuSJ3&Zx0<Nmpe3YPXLmRk*)cTKoc|6Z}z7/i%S(x1w*RsVzVf9bY1a15YXw%ex5QVm8Z7orDZ<8x`wi@%_OL#`mID*4SY|!*GA_oXj@81G/Zx|GInKl#+W3v-Tqw}+6bpPZTyc6F%mx8AbnYJ/g5eCls{M0jFR$CmR<<ap-^h1*bffDNGaj6#*4dZ/NCV@1TtVa30kGkxma-NAzwPbOt3GK!O9G$4s)d8%RrtJ+LVoV_iQ$Z}fB`wmgfxZ^iTt>XlEPyjWib~o^u!&o8)O5Rl)d`kNp_$@GHkP8&ksnINU;Atpu;6tx@h-2QoKa>Nj$g7N&GuXt=JriUVgr|2hX`^*o&^ls<6hpubXz^/57=cB^%oxJT4/$/Vr64PJ#Uq63C!^&Y}AH^T1A}E)i&!V)(Jwb{6<NWgU=!S3z<!&zVA%s=)5>wtv5r/H%EEM|;gZZesd@}xN@Z/l4_cHK#_)l+h9dzD9t#M>K{8Ubytz;eH}etwY$2vx^UR4}gHb}1Y;{MWCemmvi;P(v1%rEN457Y5)&4PC<C`9v_{PC%Wrxg>ce5x;gpk;Y(RC}Ir6REP9NR=7Xj8Mwf*TTNH&In)ucC`Dr4bptBWCZDT<nmAqe8NCyr9_/H>vPV0T})%B/E)eQKyN*ayK%gI=A9;8M-NC4HbN_^X{+C*=gh}qFEFs6zanP0@6nf0J=8gER0Hpaub+n(Bi!m^okM*^ukt1`yZ+eFbc3rmYa8n0))EAfLT%WksdZtNRANB$o)2=M8iI4U^EdGBfyIy{SXEZ3<Ad%*w3PoA-G#Z<c{sO1Dp%ZKUk=;g!1+CV+@FLjxPfnQdFG{5Z7CP1OVze_$@<GTP~TvJFv{*6W^$g5^R7Y{#)f0o1h;;TLsvA<CrTOt}1U_Bnee%U6|7^|0dHJbdj!r7G<IjutCsDrnH1R=qRA2bh*xy^*/#_4pf&7Vo6l=!iR(evw<H&n@wrdQw$u9_18YW7n^Iye2HD@xGxkrb!Nf2V01UIcnpEY1;E`/Gx09cL(3IA=~O9+cta{03r|RKH^ezBKaD)eu06;f=%zik&qoAFuu^/HzS3>#JK9GW)Oc-90J5%UQ-yHsIP08(MZ%W=jv*ltP_ga8zQAUqaP}_N*s+Gk10;e{lU7S9=T#8})db4qVbU6@uT4-ii=l@i5TR}D%q1_#K9H_}YBRyXrO1$Ve`*v>C>md!zk%5RR`<lFUzj8<{nLkYqa92EfY3m$D`#$xl~1~{!8e%BI4Dt!g~DnDjW<p=Dlr`*{L<aodu@/^wAEom81pqh@+h!NF`_{(F99|lnRJFPrr`Z1E&u@*hvkxpr@CkKyKndVrx4_90c<IJOn9;sPZ{iy^>qNFApsa`%EcVzlZYdh(Oz;$FU/Dcd)h;IOLGaYCo+ODH_BC|`wFwW1<8T~jCC_5(`phgK`v$xtbdqfY=^#UYPzKfLa~BpY8+AkWpfae0ot<IVa2nw$l/7~Apfl0nmj96Yb=*j$pXzTl}Y7;2Y}!`dFu5-^IB9!3;7&P-n@0ZTnQx-jt}OSGd2{#d#!v}x{o3{$OBoWq%^&A6RVqTiX>S<2y#pF$DTnk1kpgjeupevdrn^)N|Mb}pkM$U4|n9AvV<<46o9|;iu+C)LN{;MNz!QCWyBgPqkBo2B~jNpz/E^y(=SiR>0`VD)lz0epnZnRQ63{B9X5`Q_hS@Vn`jd_nq#v+UFdZa0ip$b;<#!Gz9Z1^*o7cK_R5Usbqe5O$^9T@3uKYz*PSZZ%7it#Y`To+X{/_XXuy^R^`LeVOqd!dp/m(+5W;|C7F$#g#3gIfU`=v57rKH-S{3SdO>a)C4!3B^#bF4v<#>LU9>X9G=&_tf%75Au`0va#OwlU3&ZiUPBD9>huW$X)YfRNAWD!gkSggxB{J%kKW3b{oTVST+O+bX#lau@vPyGO72P{=v4iq&}r!dZQc^)ZO(^NHXFN9)Z8Q`)XrLBa!wS7hGYt!76Su<}=xsF{GBqAUa&=o)%9%M~G9E!%kGkcx}D_^Gl83t$%5AmrV1dNYFyC}8V4RY}qNC={6c(Ib62;~CsZG@iuJ&Mx6JWUWBkll0J|jHk6#t$7Ez-2FhY2NtXOHtvKK!X@rfzk86pjuX(g($59gPKJ`(cLAk5Bx$#$2G45n1>c3MK~q98hOHXK&-138fNwscqst<+J;9;nnbB93&uy{4rVkU3B_zf33^{OEPk/NfXBXKBS|*6v(HygXU/OuH=*ah!4n-|&G|!s0S~8aiWf1yRBSg|D;xoIXE#@2E~S`~}ARZNzsH|)e}b+/)ZyR9<~JPXoLrUNq3<%B-gt-fA;PB=!*60*Tc66W4DJAp_9uioEhX2/f^uW@=l+!LsA9K_fByiS<E-oA9zf-J=}vg!#R8qlXO&@oh9Hg)9^$vt@VPS>-2h~5WgTW^bimHg1k_+<0c`rt@W5+^|F=-tdJwV%b|vyb_G`pnH71UD{WM/ISDAbo(az`&A;5(A%|FZDu0mU`6>BdM=%#i&cHm*r!V!RMWA2H{#DYSl$kw@O)6FqWAj~Whz5&<-Sn-kl%Yjo{4RofFxc(2Uq^!-dcEZvQSf-jb5L$k>fImX=H/iy#0(9A;=9GX17X08*-WcJeF<@b2A;R~sPzQt3a)R5<E=)+Ir$}FW%|P%;DZyxa307zV0Fz>lR/tT*`4>n21uC&gz|4PDM)u!DI}z_m(b@;NYT|2ozBekp`//NXXbwna;JYFK3$utMfHbL(XbVsf84~=ABy1=Y3o%CsA}L^q-d^X_jHioyUM@MvpdIq8pcitgQ`a&fiafCipCP|ZRN+Gp8P`y&3eOLQlj!G^@LWTh7D%`OdrJ!dpvER/Kb2+6Afl;*Y1^a|CNhAfAkMo4AaapDK*Na0BusjpmL^{htwLRkd41AJuy$vK|ff!%Z$c1`TrIHDaaa*qOvuQk$TXNmA()MUsc}QP0W1Kd642b$^V(l~1(@z~Ho{1mh2>uq`PR$400cIloCtQ|<%Eoc)vygr^yXW(-5|s}sQmb@HW+>/V=7&iZY&*S{aLx"
"DN$3q@zpd2/*@)5TF1L4>5YofWS{c{CV-SPn8YZw=I3o!~FF4)Xj{xwZ8%|H}c>o2OOl*;}0n^0%`*|_`NM2SzhSL/VR>G`Z|Mm$1T67Z4n|Q9lZP@@(9NKx@tavyx8QB>TCCA}~Y*9MUMx>g1l1hpqf9X4oScLNDE@F/k(KOtq&_6Hqopjm(3kT|cCgij{3zi^Rnxs0d2kpk@3F&RZrJl{(ZxK=Kb!YJ(nTq4M3$bujrjS8ERAlH9sc$kAldeprbqpOqL1%3Hv*4*yA6sw2+N%N;6fKm%z!f2Sj5vM(KbxRffvAV5v%>2I5p{dxsqrKm`>Dv-DPyC`$Ql=<7FanXDl{d71)yy7SR5F2WyBwYewX+RmiQ4Y4_1#&DqYLSZIEfe-VTT=Lg2w5#S`&oLnth97};UH^*9=i^kHrm{NUavuu{y<-SpI{3*3sgXNpm&0Bv)LWE/8Wh/D^!ld`f)j!U|KdYXcongJq)eNX&/(P9#;y9F#@q=k@/WW>@M;JdN6)=mic1}~mru==(-l0-||&xDpd8XWoXW%nf/LBGm}ff;V1^MZ@6DxqX4yf^ij&u4-d",modeW0,12,0x1p-13f);
alignas(32) float modeB0[36];
const int fixed_modeB0=expandRice(
"P-WoyQa15C&#5i&@Ln/PjTif|a~|qC-wXbP5qr5^6kI)@JfPW-Yw<nl%*H%kPS1lfDh@PRrrG+/{~<EV8At>2u)qKS",modeB0,13,0x1p-15f);
alignas(32) float modeW1[864];
const int fixed_modeW1=expandRice(
"<A;=^gCNie#Yg/VH)wT3GG(-Q0!piUDAj2IHC-ZSND-KM)TEjvhKkK}CYfSuvPHu3JQxhaXk*RV6a<2ZDSJ$G`IC9}L#9g(8OQ@{9QgF*jsOH9DV27aJ)*;Tq67bd%iWL;!YTr%X#Ra=^^zT&oUqDmSO+3YNI/Ak#ujHpdIBs>!BD7@M@wR~6`Uf5{!G&SUP@S0lI(rPP6/nosu1y(DnZU&^/D48lUEISY0l_#1D0=K*jcU5N17visr9xd84=/cSE`7aI6euTE!~CFr##p2ljK#;U1C&6|kmWSE*(8)86=1$(!EhsVJz0MN!cRv1=|$l$aFE`W}~RW8q+9qR(8OxAyFG@xa4+pqM#=7isbV3a30WfD@iabmcknamc<BrLET*RTa0`05Due{sK)/!%i&)CQ=ofessu2uF<_LK#Xd0{ln$u*jB)z_}FWpDc<78P|<61`m{c~_K@s<rtTPHV0khm-DMpzl%y>xun(RJ{NB9%rjx_xpdWSHlc{)0sV&O0c{gp-Z}Nr|AnDZ=FfrGf;yOy)aFk/OrzDZQcnEPkckkCpE$*G=C5Z280PwQk>{Hxm#+D9C{6S4C^CSu3dZD!zTDzf/A%cc3{2lFRiW}CNY*J$XDMfylo8t_@/1Mee<-0N8F$xQY+3OUfHAIb{>ZkG`X#25NW%$<B#0*C96n_4d(KmY&#n5<tVsEHs^NQjJRMa)ZUP)}bRfsovtu^y#icmM^ZIdqoQ<4J)#o{g6NWcL/=*NC9-)Ijy(9V~rO|TSQ^N((vXi3W;o>@cM/w^VI5OgB=PE<!-mNg#Qd;&kQ@=9R6%JY8I3KQbRyaKI}t=m}`2Lsdq{XiAi~iX&%M_7Ea%Nri@iCYzqoI^#6|deS-Bg{|{suNdkhaQ%Kw<9b{>Y#i1OMoop0sZu|J-3}yf{6U%rgVv2fpnnhioq{7Z_P`|C!w;`*ulN%Fm#LK<T0`IGIM_}m2~7CA`ORc-aP}L@pTrHT35g2Bold(J)lH}=Md/tJ<ts3sSoqehlVaF+^O=lcFlPV<I!T<v1ykht05YMXD#ToUrlEx!Dku/o_Fl_Zj^LTZGHC+PTw~P-*WwR>)bSwoogAeWp7TnkV!|U!!WIBoUd$r821*MUW!F*6hG!F8F^n2(X!q0ePHVH{5NT#yq{qzlNiHZHdlhJHGENj6D&}z}e|mm#cJMa_KVxSyorefkB1cg#PVA;|*`XWhb1SR{qn$Th!pd1>w*EGAwXpJ^*;J1ryeKd>T!yR+l!f+LHS-f7rE9`0tE)(YT5}s`k=4)O{<RJ}iz^@HHI|rw-3t!~@0{}}<bMZBNKpxcxi5l1IDO~36M-Px%rXW^ydiQdMYW-HHUb4$S11uQy2+f^^x$1L(t++gX&k4Fy3*~ZNzj`hF7-z>RwPeBL)kxMvp6Sa6vU8^j2Ux->B9+7n^`ZzpDf|~s*$u&Hj31X{cco$WHve#Cbf+emX5>{O#RAPs64=YrwvWb4~enq%/F!2;`{59nFgeeCK(|Kfn7C8rm1Fu_NsIt_#I9|4C-j#eVpV#R92/}@iuO$@iGmk534-i{/UovQqTd%ToNcELBj5wJk|825tl<n>iY*P1wTZJ{vA1GiShSRDjp;R55M}(@C^4^R7%lEDCfc+)4+YToC>x;NLWZz4Pgjn}A;A#52Va9m`q%XX59CMm`nBwKl05V0k}_MFkK76$CURP{{(qBwUa3>Lcce;k+X/<SK=CNCe<LKJH>/LrCDS~Kn@}B(#g$O=3oE-",modeW1,11,0x1p-12f);
alignas(32) float modeB1[24];
const int fixed_modeB1=expandRice(
"ju0Gb{/oT<2NP&Hyk%p>x%*iZ(i%J>4ne+!(9*/yJ@L6JtEiNh+I&Dqc}ZUF",modeB1,13,0x1p-14f);
alignas(32) float modeW2[384];
const int fixed_modeW2=expandRice(
"lY1g*X)H0gqSX~@RHwlX|Z6<TX{1d_04gpoK{u}d7qU@FB;@=X2fL_3<1F`~d;&VX^Q/^P#J_flzl!X$SSO1ZR%A~z&8kr{lZ-}!rqH-nx`)_{5q|_$TKf7TE#<76Z`_}q|+H&A^Xr(iO(J0@hPWB9}G!SsAC@xW-~#@RTmQC%tUSLdC^&PWi-S{CKcas1y-RPz#SlJdL!2uF$%uitnY_fBL#io{q=$(HolO)am64lE0oe`ES0<;6WZ@c#G4LN&>x&HdeUlvo_rtwqne!PAnKTLq*!Avj2Ha9J>Jz2s&)ufbn_1^Yr>g>Dj75$yu!=INfCIIV`11kEb{)x>9k&-<#2qN@LgC$<c%G}~nKzCeoUYHD3D_Ns;fsB(Q=j7)w0^~u!8XzxrG+2|#1u)pNwJV/psHL65i*M-BPlo4*EUzf{=G13L{=RMu#)x|g4@5vLL3OIM$_iHiceOlJG-PaOaVRPm5WJsppa*U$N!N#}8~p0Qky_Y{s*VR|L1*I3@*(Op}STU%HpWQsvfL9t%P6OVN4=7r4V(FBtui}{h{yqgfIAGkwT$B*/_#g$GhXOHvr(1k!&NPsWIgu#&se^o**xrrGp+kR(p7TR*e9MTHx0>nydKJ9B=I5)SMW`b^Ipz@WHvjxUAvvi4-^XN_m=4tF7uxsUHs|jeO-7$V3egc4DJsVC^Ai*w{FgFIbI#Ict6ly<NWUeNEU1^$PV{vXfJ3|3YW}Hd^i!NkZ}hrDt%N=4oy!Q=(-b%QxYbp-$<(Ha+9}iQgmFPN_IfV+Y2mYrV=x{E>5HAYSu4q0b$m0k&tyUKAzlXxGaq5%*f$uQVAo|WjV1afp}bMdPq@Hrvk<+}B56nm_O+iL@L!",modeW2,12,0x1p-14f);
alignas(32) float modeB2[16];
const int fixed_modeB2=expandRice(
"o!FHZad}>nn^GiV1R5{2{(X2m$ONPVLy-Lx<dwhx",modeB2,13,0x1p-15f);
inline std::array<float,16> modeAction(const DynRow& f) {
	std::array<float,36> a;std::copy_n(modeB0,36,a.begin());
	for(int i=0;i<54;++i)for(int h=0;h<36;++h)a[h]+=f[i]*modeW0[i*36+h];
	for(float& x:a)x=std::max(0.f,x);
	std::array<float,24> b;std::copy_n(modeB1,24,b.begin());
	for(int i=0;i<36;++i)for(int h=0;h<24;++h)b[h]+=a[i]*modeW1[i*24+h];
	for(float& x:b)x=std::max(0.f,x);
	std::array<float,16> o;std::copy_n(modeB2,16,o.begin());
	for(int i=0;i<24;++i)for(int h=0;h<16;++h)o[h]+=b[i]*modeW2[i*16+h];
	return o;
}
inline void observeResponse(const Frame& f,Memory& m,bool fresh) {
	auto& h=m.opposition;
	if(!fresh && h.pending) {
		for(int j=0;j<2;++j) {
			const auto& p=f.p[j+2];
			V a=p.v*(10./9.)-m.lastVel[j];
			bool clean=sq(a)<43.5*43.5 && p.p.x>302 && p.p.x<11698 && p.p.y>302 && p.p.y<7698;
			for(int i=0;i<4;++i)if(i!=j+2 && sq(p.p-f.p[i].p)<632.*632.)clean=false;
			if(!clean)continue;
			h.mass=.948*h.mass+1.;
			for(int k=0;k<4;++k) {
				double e=std::min(3.4,sq(a-h.forecast[j][k])/1600.);
				h.loss[k]=.948*h.loss[k]+e;
			}
		}
	}
	h.pending=false;
}
inline void predictResponse(Frame s,Memory& m,const Team& a) {
	if(!m.attack)return;
	bool kick=false;
	for(int i=0;i<2;++i)if(a.a[i].kx || a.a[i].ky) {
		kick=true;s.b.vx=a.a[i].kx;s.b.vy=a.a[i].ky;s.p[i].cd=6;
	}
	Path path(s);auto catchAt=flight(s,path,m.receiver);
	for(int j=0;j<2;++j) {
		double sign=verticalBasis(s,j+2);
		auto features=dynState(s,j+2,catchAt.who,catchAt.q,catchAt.t,kick);
		auto pred=modeAction(features);
		for(int k=0;k<4;++k)m.opposition.forecast[j][k]={pred[k*4]*40.,sign*pred[k*4+1]*40.};
	}
	m.opposition.pending=true;
}
inline double responseWeight(const ResponseMemory& h) {
	constexpr double prior[4]={.29,.17,.28,.26};double prob[4],total=0.;
	double lo=*std::min_element(h.loss,h.loss+4);
	for(int k=0;k<4;++k){prob[k]=prior[k]*std::exp(-1.65*(h.loss[k]-lo));total+=prob[k];}
	double confidence=clip((1.35-lo/(h.mass+1.))/.8,.30,1.);
	return confidence*prob[3]/total+(1.-confidence)*prior[3];
}
inline void recordSignature(const Frame& s,Signatures& m,bool fresh){
	if(fresh || !m.pending)return;
	int context=m.contact?1:0;
	for(int i=0;i<2;++i){
		const auto& p=s.p[i+2];V a=p.v*(10./9.)-m.oldVelocity[i];
		if(sq(a)>43.*43. || p.p.x<320 || p.p.x>11680 || p.p.y<330 || p.p.y>7670)continue;
		double rate=1./std::min(75.,m.weight[context]+1.);
		auto dot=[&](V q){return (a.x*q.x+a.y*q.y)/40.;};
		int at=i*12+context*6;
		double features[]={a.x/40.,dot(m.towardsBall[i]),dot(m.towardsFlight[i]),dot(m.towardsMate[i]),dot(m.towardsGoal[i]),m.depth[i]};
		for(int j=0;j<6;++j)m.mean[at+j]+=float(rate*(clip(features[j],-2.,2.)-m.mean[at+j]));
	}
	m.weight[context]=std::min(250.,m.weight[context]+1.);
}
inline void signatureForecast(const Frame& s,Signatures& m,const Team& a,bool attacking){
	m.pending=attacking;if(!attacking)return;
	Ball b=s.b;bool kick=false;
	for(const auto& u:a.a)if(u.kx||u.ky){b.vx=u.kx;b.vy=u.ky;kick=true;}
	m.afterKick=kick?3:std::max(0,m.afterKick-1);m.contact=m.afterKick!=0;
	for(int t=0;t<4;++t)advance(b);
	int mate=sq(s.b.pos()-s.p[0].p)<sq(s.b.pos()-s.p[1].p)?1:0;
	for(int i=0;i<2;++i){auto p=s.p[i+2];m.oldVelocity[i]=p.v;
		m.towardsBall[i]=unit(s.b.pos()-p.p-p.v*2.);
		m.towardsFlight[i]=unit(b.pos()-p.p-p.v*3.);
		m.towardsMate[i]=unit(s.p[mate].p+s.p[mate].v*4.-p.p-p.v*3.);
		m.towardsGoal[i]=unit(V{11560.,4000.+.27*(s.b.y-4000.)}-p.p-p.v*4.);
		m.depth[i]=(p.p.x-9000.)/2800.;
	}
}
inline Team decideCore(Frame s,Memory& mem) {
	bool reset=s.b.x==6000 && !s.b.vx && !s.b.vy && s.p[0].v.x==0 && s.p[1].v.x==0 &&
				(s.p[0].p.x==5500 || s.p[0].p.x==4500) && s.p[1].p.x==2000;
	bool fresh=reset || s.t!=mem.lastTick+1;
	recordSignature(s,mem.signatures,fresh);std::copy(mem.signatures.mean.begin(),mem.signatures.mean.end(),s.fingerprint.begin());
	observeResponse(s,mem,fresh);s.adaptive=responseWeight(mem.opposition);
	mem.age=fresh?0:mem.age+1;s.age=mem.age;
	for(int j=0;j<2;++j) {
		const Player& p=s.p[j+2];V a=p.v*(10./9.)-mem.lastVel[j];
		if(fresh){mem.smooth[j]={};mem.pressure[j]=0.;}
		else if(sq(a)<49.*49.) {
			mem.smooth[j]=mem.smooth[j]*.48+a*.52;
			V toBall=unit(s.b.pos()+V{double(s.b.vx),double(s.b.vy)}*2.-p.p-p.v*3.);
			double press=(toBall.x*a.x+toBall.y*a.y)/40.;
			mem.pressure[j]=.74*mem.pressure[j]+.26*press;
		}
		s.acc[j]=mem.smooth[j];s.press[j]=mem.pressure[j];mem.lastVel[j]=p.v;
	}
	mem.lastTick=s.t;
	Frame observed=s;
	double sign=0;
	const double cues[]={s.b.y-4000.,double(s.b.vy),s.p[2].p.y-4000.,s.p[3].p.y-4000.,
		s.p[0].p.y-4000.,s.p[1].p.y-4000.,s.p[2].v.y,s.p[3].v.y,s.p[0].v.y,s.p[1].v.y};
	for(double cue:cues)if(cue!=0){sign=cue;break;}
	if(sign>0){s.flip=true;s.b.y=8000-s.b.y;s.b.vy=-s.b.vy;for(auto& a:s.acc)a.y=-a.y;for(auto& p:s.p){p.p.y=8000-p.p.y;p.v.y=-p.v.y;}}
	Team result=canonical(s,mem);
	if(sign>0)for(auto& m:result.a){m.ay=-m.ay;m.ky=-m.ky;}
	if(sign==0)for(auto& m:result.a){m.ay=0;if(m.ky && !m.kx)m.kx=235;m.ky=0;}
	signatureForecast(observed,mem.signatures,result,mem.attack);
	predictResponse(observed,mem,result);
	return result;
}
inline Team decide(Frame s,Memory& mem) {
	if(!mem.attack && !available(s.p[0],s.b) && !available(s.p[1],s.b))return decideCore(s,mem);
	Memory before=mem;
	bool opening=(s.b.x==6000 && s.b.vx==0 && s.b.vy==0 && s.p[0].v.x==0 && s.p[1].v.x==0)
				 || (mem.opening<6 && s.p[0].cd==0);
	limit.armed=true;limit.spare=false;limit.work=0;limit.cap=opening?630:660;
	try {
		Team result=decideCore(s,mem);limit.maximum=std::max(limit.maximum,limit.work);limit.armed=false;return result;
	} catch(const Exhausted&) {
		++limit.stops;limit.maximum=std::max(limit.maximum,limit.work);limit.armed=false;limit.spare=true;
		mem=before;Team result=decideCore(s,mem);limit.spare=false;return result;
	}
}
}
int main() {
	char line[512];int idx;
	for(int i=0;i<6;++i)if(!std::fgets(line,sizeof(line),stdin))return 0;
	if(!std::fgets(line,sizeof(line),stdin) || std::sscanf(line,"%d",&idx)!=1 || idx<0 || idx>1)return 0;
	attack::Memory memory;
	int left,score,other,msg;
	attack::Frame state;
	while(std::scanf("%d%d%d%d%d%d%d%d%d",&state.t,&left,&score,&other,&msg,
					 &state.b.x,&state.b.y,&state.b.vx,&state.b.vy)==9) {
		state.left=left;
		for(int j=0;j<4;++j) {
			auto& p=state.p[j<2?(j^idx):j];int x,y,vx,vy;
			if(std::scanf("%d%d%d%d%d",&x,&y,&vx,&vy,&p.cd)!=5)return 0;
			p.p={double(x),double(y)};p.v={double(vx),double(vy)};
		}
		auto action=attack::decide(state,memory).a[idx];
		std::printf("%d %d %d %d 0\n",action.ax,action.ay,action.kx,action.ky);
		std::fflush(stdout);
	}
	return 0;
}
