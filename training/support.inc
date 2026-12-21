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
PICK_SUPPORT_ACTION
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
