SUPPORT_TENSORS
struct Rule {int mode;float threshold;};
inline float rating(const float*x,const float*ref, float*pred){
    float v[128];std::copy_n(x,96,v);
    static constexpr int ids[]={FEATURE_IDS};
    for(int i=0;i<32;i++)v[96+i]=x[ids[i]]-ref[ids[i]];
    alignas(32) float a[48],b[24],y[16];
    head0.run<false>(v,a);unified::activation235(a,48);
    head1.run<false>(a,b);unified::activation235(b,24);
    head2.run<false>(b,y);
    static constexpr float w[3][15]={VALUE_COEFFICIENTS};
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
    Rule policy=POLICY_RULE;
    if(policy.mode<0)return 0;
    int best=0;float high=policy.threshold;
    float pred[3][16]{},base=0.f;
    for(int k=0;k<K;k++){
        if(!m.valid[k])continue;
        float*p=pred[k];float val=rating(m.x[k],m.x[0],p);
        float total=.3f*p[15]+.7f*val;
        if(policy.mode==1)total=val;
        if(policy.mode==2)total+=.24f*p[10]+.26f*p[11]+.095f*p[12]-.12f*p[14]+.14f*p[7];
        if(policy.mode==4)total+=.13f*p[10]+.095f*p[11]+.065f*p[12]-.11f*p[14]+.08f*p[7];
        if(!k){base=total;continue;}
        float* r=pred[0];float gain=total-base;
        if(policy.mode==3&&!(p[10]>r[10]+.055f||p[11]>r[11]+.035f||p[14]<r[14]-.05f))continue;
        if(policy.mode==4&&(p[1]<r[1]-.023f||p[6]<r[6]-.032f))continue;
        if(gain>high){high=gain;best=k;}
    }
    CHOICE_TRACE
    return best;
}
