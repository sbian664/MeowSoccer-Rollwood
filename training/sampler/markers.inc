    if(s.t>=965){
        int n=0,fw=0,shoots=0,narrow=0,vx[96],vy[96],best=-12000;
        for(int z=0;z<p.n;z++){
            auto &v=p.a[z];auto&r=v.plan.r;auto&b=r.ball;
            int typ=reach567::kind(v);
            if(typ==3&&v.proof>=1&&!v.pairCut)++shoots;
            if(typ!=1||b.full<0||r.slack<3||b.t>=s.left)continue;
            bool dupe=false;
            for(int j=0;j<n;j++)dupe|=vx[j]==b.k.x&&vy[j]==b.k.y;
            if(dupe||n>=96)continue;
            vx[n]=b.k.x;vy[n++]=b.k.y;
            int gain=int(b.q.x)-s.b.x;
            fw+=gain>250;narrow+=gain>250&&b.full>=100&&b.t+3<=s.left;
            best=std::max(best,gain);
        }
        int out[]={n,fw,shoots,narrow,best,reach567::kind(p.a[winner])};
        std::copy_n(out,6,sampling::path[s.t].markers);
    }
