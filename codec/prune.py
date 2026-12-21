"""MS9 before and after pruning. Fold fixed choices and prune only unused columns and rows."""

import re
import numpy as np
import tensors as rice


def change(s, old, new):
    if s.count(old) != 1:
        raise ValueError("unexpected number of occurrences: " + old[:70])
    return s.replace(old, new)


def clipblock(s, l, r, txt):
    a = s.index(l)
    b = s.index(r, a + len(l))
    return s[:a] + txt + s[b:]


def tensor_matches(s):
    return list(rice.pattern.finditer(s))


def parameter_count(s):
    return sum((int(m[2]) + 1) * int(m[3]) for m in tensor_matches(s))


def slice_layer(s, i, inputs=None, outputs=None):
    m = tensor_matches(s)[i]
    a, b = int(m[2]), int(m[3])
    data = rice.unpack(m[4], (a + 8) * b)
    headers = data[: 8 * b].reshape(2, b, 4)
    w = data[8 * b :].reshape(a, b)
    rows = np.arange(a) if inputs is None else np.array(inputs)
    cols = np.arange(b) if outputs is None else np.array(outputs)
    blob = headers[:, cols].copy().tobytes() + w[rows][:, cols].copy().tobytes()
    enc = rice.pack(blob)
    assert rice.unpack(enc[2:-1], len(blob)).tobytes() == blob
    before = m[1].split(">")[1].split("(")[0]
    out = "Tensor<%d,%d>%s(%s)" % (len(rows), len(cols), before, enc)
    return change(s, m[0], out)


def drop_unused_features(s):
    # 48 unused zero rows in the original fast value projection.
    w, b = rice.weights(tensor_matches(s)[26])
    assert w.shape == (80, 8) and not w[32:].any()
    s = slice_layer(s, 26, range(32))
    # Only indices 0..6 enter the long-clock mixture.
    assert "namespace cost660" in s and "float p=prob(y[0]);norm(1);norm(4);" in s
    s = slice_layer(s, 49, None, range(8))
    # Strategy reads 0..19 and 24..27. Remap the latter group without moving other inputs.
    s = slice_layer(s, 27, None, list(range(20)) + list(range(24, 28)))
    i = s.index("inline float strategy404(")
    j = s.index("\n}", s.index("return current+", i))
    chunk = s[i:j]
    for k in range(24, 28):
        chunk = chunk.replace("p[%s]" % k, "p[%s]" % (k - 4))
    chunk = change(chunk, "float p[28];for(int i=0;i<28", "float p[24];for(int i=0;i<24")
    assert "float p[24];for(int i=0;i<24" in chunk and all(
        int(n) < 24 for n in re.findall(r"p\[(\d+)\]", chunk.split("p[24];")[1])
    )
    s = s[:i] + chunk + s[j:]
    # The seventh time feature is always zero. Omit only that input.
    s = slice_layer(s, 29, [k for k in range(14) if k != 6])
    s = change(s, "std::min(1.f,d/4),0.f,", "std::min(1.f,d/4),")
    s = change(s, "float x[14]={d/24", "float x[13]={d/24")
    # The 13 omitted features were zeroed before every call, including early route ranking.
    keep = [j for j in range(168) if j not in {52, 53, 54, 57, 66, 67, 68, 85, 86, 90, 91, 92, 93}]
    s = slice_layer(s, 18, keep)
    s = change(
        s,
        "for(int j=0;j<104;j++)f[j]=omit(j)?0.f:std::clamp",
        "int pos=0;for(int j=0;j<104;j++)if(!omit(j))f[pos++]=std::clamp",
    )
    s = change(s, "relation(x,f+104,true);", "relation(x,f+91,true);")
    # Skip normalization columns overwritten before use. Preserve original input indices.
    loc = s.index("struct Param{\n    float mu[D]")
    part = s[loc : s.index("struct Model{", loc)]
    raw = part.split('U"')[1].split('"')[0]
    vals = rice.unpack(raw, 704 * 4).view("<f4")
    conf = vals[-64:]
    assert conf[[2, 3, 18, 20, 21, 22, 23, 25, 26, 43, 45, 54, 55, 56, 59, 62]].tolist() == [
        5,
        36,
        222,
        4,
        38,
        1,
        1,
        1,
        1056,
        0,
        1,
        440,
        3,
        1,
        105,
        735,
    ]
    take = np.array(list(range(104)) + list(range(191, 208)) + list(range(256, 320)))
    comp = np.r_[take, take + 320, np.arange(640, 704)]
    word = rice.pack(vals[comp].tobytes())
    assert rice.unpack(word[2:-1], len(comp) * 4).tobytes() == vals[comp].tobytes()
    new = part.replace('U"' + raw + '"', word).replace(
        "for(float&v:mu)v=r.real();\n        for(float&v:sd)v=r.real();",
        "for(auto a:{mu,sd})for(int i=0;i<D;i++)if(i<104||(i>=191&&i<208)||i>=256)a[i]=r.real();",
    )
    s = change(s, part, new)
    s = change(
        s,
        "for(int j=0;j<320;j++)f[j]=std::clamp",
        "for(int j=0;j<320;j++)if(j<104||(j>=191&&j<208)||j>=256)f[j]=std::clamp",
    )
    return s


def shorten_float(m):
    u = m.group()
    v = np.float32(u[:-1])
    if not np.isfinite(v):
        return u
    q = np.format_float_positional(v, unique=True, trim="k") + "f"
    if q.startswith("0."):
        q = q[1:]
    if q == ".f":
        q = "0.f"
    assert np.float32(q[:-1]).tobytes() == v.tobytes()
    return q if len(q) < len(u) else u


def fold_config(s):
    # Specialize controls after confirming their values in the pinned actor.
    s = clipblock(s, "struct Rule {int mode;float threshold;};", "inline float rating(", "")
    s = clipblock(
        s, "    Rule policy=Rule{4,", "    float pred[3][16]", "    int best=0;float high=.065f;\n"
    )
    s = clipblock(s, "        if(policy.mode==1)", "total+=.13f*p[10]", "        ")
    s = clipblock(s, "        if(policy.mode==3", "p[1]<r[1]-.023f", "        if((")
    # Fixed 1/1/17/1.3 red contour; the old ellipse and speed term never participate.
    s = clipblock(s, "struct Shape {int form,team,low;", "inline float sat(double z)", "")
    s = change(s, "float cost(V a,int form)", "float cost(V a)")
    s = change(s, "(form==1?3000.:1700.)", "3000.")
    s = change(s, "float pressure(V a,V b,int form)", "float pressure(V a,V b)")
    s = change(s, "std::max(cost(a,form),cost(b,form))", "std::max(cost(a),cost(b))")
    s = clipblock(
        s,
        "inline float penalty(const Frame&s,const Act&v,float old",
        "    auto&r=v.plan.r;auto&b=r.ball;",
        "inline float penalty(const Frame&s,const Act&v,int left){\n",
    )
    s = change(s, "(left-z.low)/double(z.low==44?52:30)", "(left-17)/30.")
    s = clipblock(
        s,
        "    float outside=cost(b.q,z.form);",
        "    int mate=1-b.who;",
        "    float outside=cost(b.q);\n",
    )
    s = clipblock(
        s,
        "    float jam=pressure(b.q,proj,z.form);",
        "inline float geometry329",
        "    return w*(outside*outside+1.3f*pressure(b.q,proj));\n}\n}\n",
    )
    s = s.replace("zone735::mode().low", "17")
    s = clipblock(
        s,
        "    double x=(b.q.x-6000.)/6100.",
        "static float proposedScore[N];",
        "    return w*(.087f*length+0.f)-.115f*zone735::penalty(s,v,left);\n}\n",
    )
    # Fixed settings in the online calls, not the experimental flag matrix.
    s = clipblock(s, "    int risk=0,urgent=0;", "    int best=winner;float high=margin;", "")
    s = change(s, "if(gate>=6&&!retain(s,v,1+(gate-6)%3))", "if(!retain(s,v,2))")
    s = clipblock(
        s,
        "    if(level==1)return missed==0;",
        "static int rank(const Frame&s,Pool&p,int chosen){",
        "    return missed==0&&worst>=22.;\n}\n",
    )
    s = clipblock(s, "    if(c.count<0){result.id=", "    result=assess(s,p,k,c);", "")
    s = change(s, "    if(!c.joint)return result;", "")
    assert "head715::Control{47," in s and "adv740::Policy{47," in s
    s = change(
        s,
        "    int flags=c.flags;if(!eligible(s,p.a[k]))return 0;",
        "    if(!eligible(s,p.a[k]))return 0;",
    )
    s = change(
        s,
        "if(!give&&(!(flags&8)||near(s,1-p.a[k].plan.r.kicker)>=2150.))",
        "if(!give&&near(s,1-p.a[k].plan.r.kicker)>=2150.)",
    )
    s = clipblock(
        s,
        "        if(type==1||(o.run&&!(flags&8))",
        "        if(type==2&&mem.wait715+1==s.t)",
        "        if(type==1||(!give&&!o.run))continue;\n",
    )
    s = clipblock(
        s,
        "        if(give&&base.clean&&!worse&&",
        "        float val=next.value-base.value",
        "        if(give&&base.clean&&!worse)continue;\n",
    )
    s = clipblock(s, "        if(!(c.flags&(o.kind==0?", "        if(allowance::used(8540))", "")
    s = clipblock(s, "        if((c.flags&64)&&r.pt<", "        float v=r.net+c.prior", "")
    s = s.replace("if((c.flags&32)&&s.scoreDiff", "if(s.scoreDiff")
    s = s.replace("    int chosen=0,dribble=0;float best=0;", "    int chosen=0;float best=0;")
    s = s.replace("auto o=m.a[i];if(o.kind==0)dribble++;", "auto o=m.a[i];")
    s = change(s, "    int flags=net.n?int(net.cfg[2]):0;", "")
    s = change(
        s, "    d.collect(s,path,mem,(flags&2)?Model{}:net);", "    d.collect(s,path,mem,net);"
    )
    s = clipblock(
        s,
        "    d.extended=net.n?int(net.cfg[20]):0;",
        "    bool timed=business(s)",
        "    d.extended=4;p.limit=36;\n",
    )
    s = change(s, "    phaseEnd=net.n&&net.cfg[54]>0?int(net.cfg[54]):440;", "    phaseEnd=440;")
    s = clipblock(
        s,
        "    if(net.n&&net.cfg[62]>0",
        "        phaseEnd=requestWave",
        "    if(s.scoreDiff>=-1&&s.scoreDiff<=0&&s.left>100&&s.left<=735){\n        requestWave=s.left>=112&&!mem.wavePlan;\n",
    )
    s = change(
        s,
        "if(net.cfg[18]>0&&s.scoreDiff>=-1&&s.scoreDiff<=0&&s.t+s.left==1200&&s.left>100&&s.left<=int(net.cfg[18]))",
        "if(s.scoreDiff>=-1&&s.scoreDiff<=0&&s.t+s.left==1200&&s.left>100&&s.left<=222)",
    )
    s = change(
        s,
        "if(net.cfg[56])for(int j:best)if(j>=0&&!p.a[j].plan.r.soft&&(j==winner||(net.cfg[56]>=2&&proposedScore[j]+.14f>=proposedScore[winner])))",
        "for(int j:best)if(j>=0&&!p.a[j].plan.r.soft&&j==winner)",
    )
    s = s.replace("    if(!net.n)return 0;\n    Estimates", "    Estimates")
    s = change(
        s,
        "bool clock=business(s);int context=clock?(s.left<=28?0:s.left<=100?1:2):3;",
        "bool clock=business(s);",
    )
    s = change(s, "if(net.n&&net.cfg[22]&&solo(s)", "if(solo(s)")
    s = change(
        s,
        "if(!allowance::used(5470)&&net.n&&net.cfg[56]&&s.left<=int(net.cfg[59])",
        "if(!allowance::used(5470)&&s.left<=105",
    )
    s = clipblock(
        s,
        "    auto v=unified::trained();\n    int mode=v.n?",
        "        if(protect216::protect(s,f.who,f.t,action.team,mode)){",
        "    {int mode=14;\n",
    )
    s = re.sub(
        r"(?m)^ *(?:if\(gate>=15&&gate<=17|float wide=std::max\(std::abs\(s.p\[2\].p.y-4000.\),std::abs\(s.p\[3\].p.y-4000.\)\);|bool facing=\(gap<2460).*\n",
        "",
        s,
    )
    # Strip trailing decimals without changing any float bit.
    return re.sub(r"(?<![\w.])\d+\.\d{5,}f\b", shorten_float, s)


def simplify_menu(source):
    s = fold_config(drop_unused_features(source))
    assert "d.extended=4;" in s and "int clearMode=net.n?int(net.cfg[55]):0;" in s
    # The chosen posture only uses level=1 of partner. Other branches were for research.
    s = clipblock(
        s,
        "    if(level==2)return;\n    command(tangent,3,28);",
        "\n}\n// The whistle",
        "    command(tangent,3,28);",
    )
    s = change(
        s,
        "inline void partner(Pool&p,const Frame&s,Path&path,const Memory&m,int i,int level)",
        "inline void partner(Pool&p,const Frame&s,Path&path,const Memory&m,int i)",
    )
    s = clipblock(
        s,
        "    if(!net.n||allowance::used(5650))",
        "    int n=p.n,me=-1,other=-1;",
        "    if(allowance::used(5650))return win;\n",
    )
    s = clipblock(
        s,
        "    if(c[23]&&me>=0",
        "        auto change=[&](int i,int style)",
        "    if(me>=0&&s.left>=10&&s.left<=105)partner(p,s,path,m,me);\n    if(business(s)&&s.left>=16){\n",
    )
    s = change(s, "int clearMode=net.n?int(net.cfg[55]):0;", "")
    s = change(s, "if(clearMode&&finish.proof>=2", "if(finish.proof>=2")
    s = change(s, "mem.shotMode=clearMode;", "mem.shotMode=3;")
    s = change(
        s,
        "int id:{shooter,1-shooter}){\n        if(shooter!=id&&mode<4)continue;",
        "int id:{shooter}){",
    )
    for j in (1, 2):
        s = change(s, f"        if(mode=={j})return V{{-40.,0.}};", "")
    # Counters on the ranking diagnostics and source bitsets have no live reader.
    i = s.index("struct Discovery{")
    j = s.index("    void collect(", i)
    d = s[i:j]
    for v in [
        "int count=0,legal=0,proposed=0,recovered=0,denied=0;",
        "int used=0,extended=0;",
        "float top=-1e8f;",
        "++count;",
        "++legal;",
        "++proposed;",
        "if(good)++recovered;",
        "top=std::max(top,value);",
    ]:
        d = change(d, v, "")
    d = (
        d.replace("if(extended>=4&&good)", "if(good)")
        .replace("if(extended>=2&&good)", "if(good)")
        .replace(",count);", ");")
    )
    s = s[:i] + d + s[j:]
    for old, new in [
        ("d.extended=4;p.limit=36;", "p.limit=36;"),
        ("if(d.extended)for(int i:", "for(int i:"),
        ("if(d.extended>=2)emit", "emit"),
        ("if(d.extended>=3)emit", "emit"),
        ("int number=0;", ""),
        ("const Route&x,float score,int ord", "const Route&x,float score"),
        ("v=score;number=ord;", "v=score;"),
        ("score[j],turnCount);", "score[j]);"),
        ("Bin lanes[3];int total=0;", "Bin lanes[3];"),
        ("            ++total;\n            lanes[0]", "            lanes[0]"),
        ("forward,total);", "forward);"),
        ("forward+wide,total);", "forward+wide);"),
        ("bins[index].put(r,quality,1);", "bins[index].put(r,quality);"),
        ("int sources=0,protectedShot=0;", ""),
        ("a[i].sources|=int(1u<<v.source);", ""),
        ("v.sources=int(1u<<v.source);", ""),
        (
            "if(net.n&&net.cfg[21]>0&&s.left>7&&s.left<=int(net.cfg[21]))",
            "if(s.left>7&&s.left<=38)",
        ),
        ("struct Estimates{float avg=0,sigma=0,score=0;};", "struct Estimates{float avg=0;};"),
        ("e.avg-c[0]*e.sigma-c[1]", "e.avg-c[1]"),
        ("e.score=q;proposedScore[i]=q;", "proposedScore[i]=q;"),
        ("int n,best,solo,when;", "int n,best,solo;"),
        ("m.solo=solo(s);m.when=s.t;", "m.solo=solo(s);"),
        ("explicit Phase629(const float*x,bool fixed)", "explicit Phase629(const float*x)"),
        ("if(fixed)control=attack=finish=1.f/3.f;", ""),
        ("int gate=11,fixed=0;", ""),
        ("Phase629 phase(original,fixed);", "Phase629 phase(original);"),
    ]:
        s = change(s, old, new)
    # Every query uses d=0. Keep the exact arithmetic on the surviving columns.
    assert s.count("ask404(base,eta,0.f,") == 4
    s = slice_layer(s, 29, [1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12])
    s = change(
        s,
        "float x[13]={d/24,w/24,k/36,(w-16)/8,(w-24)/12,std::min(1.f,d/4),",
        "float x[11]={w/24,k/36,(w-16)/8,(w-24)/12,",
    )
    s = change(
        s,
        "struct Forecast404 {float goal,late,first,access,window,spare;};",
        "struct Forecast404 {float goal,late,first;};",
    )
    s = change(s, "(1.f-p)*prob(v[2]),prob(v[3]),p*prob(v[4]),prob(v[5])", "(1.f-p)*prob(v[2])")
    s = change(
        s,
        "inline void relation(const float*x,float*out,bool early=false){",
        "inline void relation(const float*x,float*out){",
    )
    s = change(s, "    if(early)return;\n}\ninline bool omit", "}\ninline bool omit")
    s = change(s, "relation(x,f+91,true);", "relation(x,f+91);")
    return s


def simplify_forecast(source):
    s = simplify_menu(source)
    s = clipblock(
        s,
        "struct Setup {\n    float margin,mix,guard,trust;",
        "static float forecast(const float*x,const Setup&c,float&receipt){",
        "",
    )
    s = change(
        s,
        "static float forecast(const float*x,const Setup&c,float&receipt){",
        "static float forecast(const float*x,float&receipt){",
    )
    s = change(
        s,
        "static Option assess(const Frame&s,const Pool&p,int j,const Setup&c){",
        "static Option assess(const Frame&s,const Pool&p,int j){",
    )
    s = change(
        s,
        "static Option choose(const Frame&s,Pool&p,int k,const Setup&c){",
        "static Option choose(const Frame&s,Pool&p,int k){",
    )
    s = change(s, "float val=forecast(x,c,receipt);", "float val=forecast(x,receipt);")
    s = change(s, "result=assess(s,p,k,c);", "result=assess(s,p,k);")
    s = change(s, "auto other=assess(s,p,alt,c);", "auto other=assess(s,p,alt);")
    s = clipblock(
        s,
        "            static constexpr method686::Setup c{",
        "        }\n        m.add(j,alt,0,t);",
        "            alt=method686::assess(s,p,j).id;\n",
    )
    for v in [".30f", ".3f"]:
        s = change(s, ",method686::Setup{.18f,.45f,.18f," + v + ",13,64,10,3,1,.105f}", "")
    s = change(s, "c.count==0||!angle683::qualifies", "!angle683::qualifies")
    s = change(s, ",head715::Control{47,.03f,.2f,.11f,.16f}", "")
    s = change(s, ",adv740::Policy{47,.035f,.04f,.1f,.1f}", "")

    def sub(s, start, end, vals):
        i = s.index(start)
        j = s.index(end, i)
        t = s[i:j]
        for a, b in vals.items():
            t = t.replace(a, b)
        return s[:i] + t + s[j:]

    s = sub(
        s,
        "namespace method686 {",
        "namespace pair709{",
        {
            "c.mix": ".45f",
            "c.trust": ".30f",
            "c.guard": ".18f",
            "c.count": "13",
            "c.left": "64",
            "c.low": "10",
            "c.flight": "3",
            "c.joint": "1",
            "c.switchcost": ".105f",
            "c.margin": ".18f",
        },
    )
    s = sub(
        s,
        "namespace head715 {",
        "namespace control732{",
        {
            "c.prior": ".2f",
            "c.bonus": ".16f",
            "c.margin": ".03f",
            "c.runmargin": ".11f",
            ",const Control&c)": " )",
        },
    )
    s = sub(
        s,
        "namespace adv740{",
        "inline Team solve(const Frame&truth",
        {
            "c.tol": ".04f",
            "c.prior": ".1f",
            "c.relief": ".1f",
            "c.margin": ".035f",
            ",const Policy&c)": " )",
        },
    )
    s = clipblock(
        s,
        "struct Control {int flags;float margin,prior,runmargin,bonus;};",
        "struct Estimate{float value=0,pt=0",
        "",
    )
    s = clipblock(
        s,
        "struct Policy{int flags;float margin,tol,prior,relief;};",
        "struct Value {float net,pt,goal,bell,dom;};",
        "",
    )
    s = change(
        s, "struct Value {float net,pt,goal,bell,dom;};", "struct Value {float net,goal,bell,dom;};"
    )
    s = change(s, "+.9f*(v[14]-v[15]),a0,a1,a2,v[13]", "+.9f*(v[14]-v[15]),a1,a2,v[13]")
    s = change(s, "        if((c.flags&16)&&!relief)continue;", "")
    # Identical 16-output projection, skip all 17 guaranteed zero rows.
    w, b = rice.weights(tensor_matches(s)[56])
    zero = np.flatnonzero(~w.any(1))
    assert zero.tolist() == [
        22,
        33,
        34,
        128,
        129,
        132,
        133,
        134,
        135,
        136,
        150,
        164,
        165,
        166,
        167,
        168,
        169,
    ]
    s = slice_layer(s, 56, np.flatnonzero(w.any(1)))
    s = change(
        s,
        "    linear.run<false>(d,v);",
        """    int to=0;
    for(int j=0;j<288;j++)if(j!=22&&j!=33&&j!=34&&(j<128||j==130||j==131||j>136)&&j!=150&&(j<164||j>169))d[to++]=d[j];
    linear.run<false>(d,v);""",
    )
    # Use one operation for each branch of the actual 4x power setting.
    s = change(s, "int trigger=1,mix=2;", "int mix=2;")
    s = change(s, "if(trigger<0||f.who<0||f.who>1)", "if(f.who<0||f.who>1)")
    # The active forecast never asks for auxiliary shot quantities.
    s = change(
        s,
        "    const bool decision=sure&&dribble;\n    const bool revise=decision;",
        "    const bool revise=sure&&dribble;",
    )

    return s


def prune_player(source):
    v = simplify_forecast(source)
    # The only call constructs a non-null model from the fixed table.
    v = change(
        v,
        "struct Model{const Param*p=nullptr;int n=0;const float*cfg=nullptr;};",
        "struct Model{const Param*p;const float*cfg;};",
    )
    v = change(v, "return Model{&p,1,p.config};", "return Model{&p,p.config};")
    v = change(v, "        if(net.n){", "        {")
    # No auxiliary menu settings at inference.
    v = change(
        v,
        "void generate(const Frame&s,const Memory&m,const Motion&act,const Catch&f,bool encode){",
        "void generate(const Frame&s,const Memory&m,const Motion&act,const Catch&f){",
    )
    v = change(
        v,
        "if(encode)for(int i=0;i<n;i++)features(s,m,act,f,i);",
        "for(int i=0;i<n;i++)features(s,m,act,f,i);",
    )
    v = change(v, "Menu l;l.generate(s,m,act,f,true);", "Menu l;l.generate(s,m,act,f);")
    v = change(
        v,
        "    int k=winner;\n    auto result=p.use(k,s,mem);",
        "    auto result=p.use(winner,s,mem);",
    )
    v = (
        v.replace("auto&chosen=p.a[k].plan.r;", "auto&chosen=p.a[winner].plan.r;")
        .replace(
            "mem.wavePlan=margin212[k]>net.cfg[43]?1:2", "mem.wavePlan=margin212[winner]>0.f?1:2"
        )
        .replace("auto&finish=p.a[k];", "auto&finish=p.a[winner];")
    )
    # Duplicate C headers are harmless, but cost submission space.
    seen = set()
    out = []
    for l in v.split("\n"):
        if l.startswith("#include "):
            if l in seen:
                continue
            seen.add(l)
        out.append(l)
    return "\n".join(out)
