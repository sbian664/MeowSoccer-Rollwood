inline int choose(const Frame&s,const Catch&f,const Menu&m){
    using namespace sampling;
    if(branch>=0||batch->count>=cap)return 0;
    int index=seen++;
    if(index%modulus!=game_seed%modulus && s.left>54)return 0;
    int i=batch->count++;
    DecisionRoot &z=batch->row[i];
    int q[]={game_seed,s.t,f.t,f.who,s.scoreDiff,int(f.q.x),int(f.q.y),m.valid[1],m.valid[2],s.flip,index,s.p[1-f.who].cd};
    std::copy_n(q,12,z.meta);std::memcpy(z.x,m.x,sizeof(z.x));
    long long tc=ns(CLOCK_THREAD_CPUTIME_ID),tw=ns(CLOCK_MONOTONIC);
    for(int k=1;k<3;k++)if(m.valid[k]){
        if(spawn()){
            branch=k;number=i;noFork[0]=1;
            return k;
        }
    }
    skipTime[0]=ns(CLOCK_THREAD_CPUTIME_ID)-tc;
    skipTime[1]=ns(CLOCK_MONOTONIC)-tw;
    return 0;
}
