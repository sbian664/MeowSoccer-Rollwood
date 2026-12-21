extern "C" {
__attribute__((visibility("default"))) int arena_team_calls_twice=0;
__attribute__((visibility("default"))) void arena_decide_team(const long long* raw,const long long* second,int* a,int* b){
    static attack::Memory memory;
    static int last_t=999999;if(raw[0]==0||raw[0]<last_t)memory=attack::Memory{};last_t=int(raw[0]);
    attack::Frame f;
    f.scoreDiff=raw[2]-raw[3];f.t=raw[0];f.left=raw[1];f.b={int(raw[5]),int(raw[6]),int(raw[7]),int(raw[8])};
    for(int j=0;j<4;++j){const long long* p=raw+9+5*j;f.p[j]={{double(p[0]),double(p[1])},{double(p[2]),double(p[3])},int(p[4])};}
    auto action=attack::decide(f,memory);
    for(int j=0;j<2;++j){int* out=j?b:a;auto m=action.a[j];out[0]=m.ax;out[1]=m.ay;out[2]=m.kx;out[3]=m.ky;out[4]=0;}
}}
