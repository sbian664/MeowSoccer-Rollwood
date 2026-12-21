namespace sampling{
static void finish_branch(int i,int k,int diff){
    auto&b=batch->row[i];auto r=b.y[k];int start=b.meta[1],due=start+b.meta[2];
    r[0]=diff;r[1]=1;
    int step=0;bool close=false;
    for(int t=start;t<1200;t++){
        auto &u=path[t];
        if(!r[2]&&u.score){r[2]=u.score;r[3]=1199-t;}
        if(close)continue;
        if(u.foe){
            if(!r[4])r[4]=t;
            if(u.lost||!u.clean){r[5]=1;r[6]=t;close=true;}
        }
        if(!close&&u.clean&&!u.foe){
            if(!r[4])r[4]=t;
            if(!step){
                r[7]=t;r[8]=int(t<=due+1&&u.who&(1<<b.meta[3]));
                for(int l=0;l<6;l++)r[9+l]=u.markers[l];
                r[15]=u.wing;r[16]=u.deep;r[17]=u.x;r[18]=u.y;
            }else if(step==1){
                r[19]=t;r[20]=u.markers[1];r[21]=u.markers[2];
            }
            if(u.won)++step;
        }
        if(u.score){
            if(!close&&u.score==1)r[22]=1200-t;
            close=true;
        }
        if(!close&&u.lost){r[5]=1;r[6]=t;close=true;}
    }
    r[23]=step;
}
int run_match(int argc,char**argv){
    if(argc!=2)return 45;
    int cfg[36];if(fread(cfg,4,36,stdin)!=36)return 45;
    TeamBot foe(argv[1]);side=cfg[1];them=2-(me=2*side);
    Game g(Config{},uint32_t(cfg[0]),cfg[2]==1200?cfg[6]:side,false);
    if(cfg[2]!=1200){
        g.t=g.last_kick_t=1200-cfg[2];g.score[side]=4+cfg[3];g.score[1-side]=4;
        if(cfg[4]){
            int*r=cfg+6;g.bx=r[3];g.by=r[4];g.bvx=r[5];g.bvy=r[6];
            for(int j=0;j<4;j++){auto v=r+7+5*j;g.px[j]=v[0];g.py[j]=v[1];g.pvx[j]=v[2];g.pvy[j]=v[3];g.cd[j]=v[4];}
        }
    }
    game_seed=cfg[0];cap=cfg[34];modulus=cfg[35];
    a=(Arena*)mmap(nullptr,sizeof(Arena),PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);
    batch=(BranchBatch*)mmap(nullptr,sizeof(BranchBatch),PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);
    if(a==MAP_FAILED||batch==MAP_FAILED||cap>32)return 51;
    while(!g.over){
        int t=g.t,mine=g.kicks[me]+g.kicks[me+1],other=g.kicks[them]+g.kicks[them+1];
        auto&u=path[t];
        u.who=int(ready(g,me))+2*int(ready(g,me+1));
        u.clean=u.who>0;u.foe=ready(g,them)||ready(g,them+1);
        u.x=side?12000-g.bx:g.bx;u.y=g.by;
        double y1=g.py[me]-4000,y2=g.py[me+1]-4000;
        auto red=[&](int j){int dx=std::abs(g.px[j]-6000);return dx>4000||std::abs(g.py[j]-4000)>4000.-.5*dx;};
        u.wing=y1*y2>0&&red(me)&&red(me+1);
        u.deep=side?std::min(g.px[me],g.px[me+1])>8800:std::max(g.px[me],g.px[me+1])<3200;
        Action act[4]{};int e=step(g,foe,act,-1,false);
        u.score=std::abs(e)==1?e:0;u.won=mine<g.kicks[me]+g.kicks[me+1];u.lost=other<g.kicks[them]+g.kicks[them+1];
    }
    if(g.t!=1200)die(44);int diff=g.score[side]-g.score[1-side];
    if(branch>=0){finish_branch(number,branch,diff);die(0);}
    for(int i=0;i<batch->count;i++)finish_branch(i,0,diff);
    int header[]={game_seed,batch->count,a->ntime,diff,seen};
    fwrite(header,4,5,stdout);fwrite(batch->row,sizeof(DecisionRoot),batch->count,stdout);
    fwrite(a->tm,16,a->ntime,stdout);return 0;
}
}
int main(int argc,char**argv){return sampling::run_match(argc,argv);}
