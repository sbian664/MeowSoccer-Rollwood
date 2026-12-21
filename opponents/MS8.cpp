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
#define 送 ;路(
#define 适 [i]
#define 逃 ;M(
#define 逄 [j]
#define 逅 [k]
#define 逆 ==1
#define 逇 [0]
#define 逈 [2]
#define 选 =-1
#define 逊 [1]
#define 逋 [4]
#define 逌 ==0
#define 逍 {路(
#define 逎 );F
#define 透 [3]
#define 逐 ==2
#define 递 );}
#define 逓 ){K
#define 途 ;w(
#define 逕 ))K
#define 逖 ;丝(
#define 逗 0||
#define 逘 &&砋
#define 這 0.,
#define 通 );Z
#define 逛 ){Z
#define 逜 }路(
#define 逝 );K
#define 逞 .y)
#define 速 0&&
#define 逡 [h]
#define 逢 ){E
#define 連 砣::
#define 逤 ){D
#define 逥 );D
#define 逦 );V
#define 逧 .x)
#define 逨 ;z[
#define 逩 ]{}
#define 逫 ){V
#define 逬 ;}}
#define 逭 ){F
#define 逮 ==3
#define 逯 [6]
#define 逰 丹;}
#define 週 .kx
#define 進 ;}K
#define 逳 ;举(
#define 逵 =丙(
#define 逶 [5]
#define 逷 (s)
#define 逸 )))
#define 逹 .cd
#define 逺 0.;
#define 逻 2&&
#define 逼 [8]
#define 逽 [p]
#define 逾 ];V
#define 逿 .ky
#define 遀 16;
#define 遁 ]={
#define 遂 );E
#define 遃 1&&
#define 遄 ;乱(
#define 遅 x[竫++]=縚,縈/縭)縋)碎(筽/砍
#define 遆 {F(
#define 遇 ,16
#define 遉 -q)
#define 遊 ;}硯
#define 運 ;砑)
#define 遌 >=0
#define 遍 F 乚=縍.碂,籆.粖,籈.粖,籃.粖
#define 過 K;稉;硎=碃;硆=u;穤=綅;竬=佰
#define 遏 Z 佦=乺.砏.v-縇)粉)簫=x;篬
#define 遐 f);
#define 遑 g=侄;編;緗)縡=砜;礶=砠;紡=祣
#define 遒 k;t>綬.糤;稷=篵}絫=v;秕=秕
#define 道 t;籋=业;糵=亍;路(絪{総 緭+碆
#define 達 v);
#define 違 vy=
#define 遖 w=祦,k=仪(签)縗-碨,五=穂-磝
#define 遗 }秤{緔{總}}絘{祅=籤;綾-秇,z
#define 遘 乳=砰(磻,窈,N 之,V 佰,穰,碒
#define 遙 亝[祋{糪)硺(篳 乀=篴{縲+P{縊
#define 遚 侖(縜)縉;緽+紳,禿-亏[乁]硋(乯
#define 遛 碾=丈.丰;緿{窀=码[綜-丈.倿[j
#define 遜 粖,繅)路(綍){粹=縨&a:磵)硿=
#define 遝 )*砍
#define 遞 );硦
#define 遟 .10500000f
#define 遠 E(籁.砟);祿=E(籁.砪)縻;紡
#define 遡 ]>碼
#define 遢 dy=
#define 遣 vx=
#define 遤 }縤,縌.糷-乺.b)縹,糔)硌)綷
#define 遥 砀 竮<=
#define 遦 )硟(
#define 遧 *筠.籮)硈!亁)u=P{F(s.a
#define 遨 64)
#define 適 ;磈)
#define 遪 ;籱<=
#define 遫 >0)
#define 遬 [n]
#define 遭 [u]
#define 遯 d.亨.竸?d.亨.r:d.乛.r
#define 遰 籈;竼(砧-磒+(砫-秕)*砵[禒
#define 遱 !=0
#define 遲 !=u
#define 遳 ,-硞,硞)
#define 遴 -1e30
#define 遵 2].x/砍
#define 遶 ;簻<
#define 遷 ;簼<
#define 選 <=0.
#define 遹 <=S(
#define 遺 綪(稿,籵))來(稿,籵,k,灈
#define 遻 (砋<=
#define 遼 (碅,V 祡
#define 遾 );砀
#define 避 *灰.x-簽)*灱.x+(灥.y
#define 邀 ++砮
#define 邁 .1,29,4,.8,.58,0
#define 邂 .ax
#define 邃 0)K
#define 還 194]
#define 邅 9*砶)/碬,礱(9*破)/碬
#define 邆 ;}丐
#define 邇 ;乴=O;亨=丒;
#define 邈 ;籐<4
#define 邉 K;}
#define 邊 [t]
#define 邋 h?竔;Q 乀=祌[h]硈(乀
#define 邌 {秄,2
#define 邍 严(V{
#define 邎 仏::
#define 邐 俀=上(G.砳-上(籓.砳;伉
#define 邑 砷 a[竜,b[笳,z[礗;粽
#define 邒 礌=簽;礍=簾;磞=籒;磟=籏
#define 邓 稡==
#define 邔 %7]
#define 邖 &&!
#define 邗 )/碭
#define 邘 );N
#define 邙 );丶
#define 邚 )||
#define 邛 ++)
#define 邜 ,両)
#define 邝 .ay
#define 邞 .p)
#define 邟 .丕.簿
#define 邠 12)
#define 邡 12,
#define 邢 18)
#define 那 ;碷(
#define 邤 <=8
#define 邥 =O;
#define 邦 [乤]
#define 邧 p-b)>710.*710.
#define 邨 w=0;w<2;
#define 邩 {笊=稍;竱=s
#define 邪 丒);
#define 邫 丙(D(
#define 邬 丨].硦,
#define 邭 个.粀(个.砒)
#define 邮 乩(亟(
#define 邯 事::
#define 邰 碝&m:乮.a)
#define 邱 逘<=
#define 邲 k]綶[硧>r+縑=遒+緆.砶)碪,礱
#define 邳 乕;祏 礮 侄(碯;礮 遑;簴=筳 縦
#define 邴 簪;遛]送 佯)緇 祔(a)綹 偓=縫
#define 邶 縟=縩{遅,穢/砍)碎(縝/亩,縁.繄
#define 邷 5;紑(y 逄>y[a])a=j
#define 邸 &&上
#define 邹 ==5
#define 邺 {儂 焏(乺,p,砋-績;}磕
#define 邻 丏(祘,
#define 邼 碚[w]
#define 邽 過;糴;籊=u;簿=道(糅(縰
#define 邾 !=b
#define 邿 ),y
#define 郀 )/砼)
#define 郁 *.5
#define 郂 5.)
#define 郃 ;}丄
#define 郄 <=k
#define 郅 >=4
#define 郆 ]=x
#define 郇 ||a
#define 郈 丏((
#define 砀 L(E
#define 码 s.p
#define 砂 s.b
#define 砄 J 七&s
#define 砆 r.G
#define 砈 E i
#define 砉 E j
#define 砊 b.丅()
#define 砋 s.T
#define 砌 J 七
#define 砍 40.
#define 砎 b.y
#define 砏 p[i]
#define 砐 b.x
#define 砑 i++
#define 砒 b.vy
#define 砕 p[j]
#define 砘 j++)
#define 砙 j++
#define 砛 丅()
#define 砜 p[2]
#define 砝 a[i]
#define 砞 ;M(
#define 砟 p.x
#define 砠 p[3]
#define 砡 E k
#define 砣 std
#define 砤 b.vx
#define 砥 p[0]
#define 砦 z.p
#define 砧 p.p
#define 砨 v*一.丑
#define 砪 p.y
#define 砫 p.v
#define 砬 0.f
#define 砭 q.x
#define 砮 ){Z
#define 砯 r.丵==临
#define 砰 [&]
#define 砱 p[1]
#define 砳 y-三)
#define 破 v.y
#define 砵 一.丑
#define 砶 v.x
#define 砷 乾(32)D
#define 砸 b.t
#define 砹 q.y
#define 砺 s.t
#define 砻 1.)
#define 砼 1200.
#define 砽 Z&r=v.丕.r
#define 砾 丕.r
#define 砿 世<O>
#define 硁 -1e10,-1e10,-1e10,-1e10,-1e10
#define 硃 j=2;j<4
#define 硄 乢::乇
#define 硅 E h
#define 硆 r.两
#define 硈 ;路(
#define 硉 f.p
#define 硊 );}
#define 硋 );路
#define 硌 .乄()
#define 硎 r.丵
#define 硏 1600.
#define 硐 乄()
#define 硑 b.q
#define 硒 k.y
#define 硓 s,丆
#define 硔 k.x
#define 硕 k=0;k
#define 硖 p.a
#define 硘 a[j]
#define 硙 E n
#define 硚 f.b
#define 硛 ;}}
#define 硜 j])
#define 硝 万(0.
#define 硞 1.f
#define 硟 ;}路
#define 硠 4000
#define 硢 .p)
#define 硤 12000
#define 硥 ;}丁
#define 硦 M(r
#define 硧 k])
#define 硨 vx),F
#define 硩 一.丟
#define 硪 );M
#define 硫 800
#define 硭 J 交&z,J 乜&t
#define 确 attack
#define 硯 丁 丘
#define 硰 J 丯&r
#define 硱 路(r
#define 硴 ){E
#define 硶 一.丩
#define 硷 ,E(g.bvx),E(g.bvy)
#define 硸 flip
#define 硹 r.亶()
#define 硺 };路
#define 硻 ;M(a
#define 硼 J Z
#define 硽 K O
#define 硾 J D
#define 硿 a.y
#define 碁 i].p
#define 碂 vy)
#define 碃 临::乞
#define 碅 V a
#define 碆 V{F
#define 碇 dot
#define 碈 f.t
#define 碉 k++
#define 碋 0].p
#define 碌 x),E
#define 碍 1])
#define 碎 ;pair
#define 碏 s.义
#define 碑 -4.,4.))
#define 碒 E t
#define 碓 F(g
#define 碕 G.业
#define 碗 v.丕
#define 碙 };Z
#define 碚 丆.丣
#define 碜 (1.
#define 碝 L(Z
#define 碞 x)*9/10),F(E
#define 碟 丽.cfg
#define 碠 ++j)
#define 碡 1200
#define 碢 ;M(s
#define 碣 n++]
#define 碤 pair
#define 碥 .cd
#define 碧 a.x
#define 碨 d.p
#define 碩 };E
#define 碪 *9/10)
#define 碫 乗::一.乎
#define 碬 10)
#define 碭 1800.
#define 碮 400.)
#define 碯 Config{},0,0,O)
#define 碰 D*x
#define 碱 Z&p
#define 碲 ax),F
#define 碵 -1.
#define 碶 y)}
#define 碷 }}路
#define 確 路(j
#define 碻 乒::亖
#define 碼 .5f
#define 碽 2000.)
#define 碾 s.丰
#define 碿 乕::Action
#define 磀 /2500.)
#define 磁 1].p
#define 磂 400.
#define 磄 E(g.bx),E(g.by
#define 磅 m.x[2*i
#define 磆 x),F
#define 磇 ),F
#define 磈 h++
#define 磉 vx)
#define 磊 };丁
#define 磋 }路(
#define 磍 data
#define 磎 0,0
#define 磏 cfg
#define 磐 p.n
#define 磒 q.p
#define 磓 r.乑
#define 磕 路(h
#define 磖 ){路
#define 磗 128
#define 磘 3000
#define 磙 ;M(sy
#define 磚 E(g
#define 磛 J 丯
#define 磜 V q
#define 磝 d.v
#define 磞 g.bvx
#define 磟 g.bvy
#define 磠 s,p
#define 磡 s,r
#define 磢 }}丢
#define 磤 灃,灄,企,伂
#define 磧 r.丗
#define 磩 x,y
#define 磪 丞.a
#define 磫 i].v
#define 磬 j-2]
#define 磭 j].p
#define 磮 near
#define 磰 ){V
#define 磱 100
#define 磲 Z&v
#define 磴 clear
#define 磵 s.乆
#define 磷 650.
#define 磸 ;M(I
#define 磺 ;M(v
#define 磻 E u
#define 磼 Z&r
#define 磽 a[k]
#define 磾 i+1]
#define 礀 i])
#define 礁 }}K
#define 礂 临::今
#define 礃 路(a
#define 礄 10]
#define 礅 16)
#define 礆 J 乕::Game
#define 礇 Z&b
#define 礈 z.b
#define 礉 {路(
#define 礊 4]{}
#define 礋 ay)}
#define 礌 g.bx
#define 礍 g.by
#define 礎 seed
#define 礐 ;w(
#define 礑 z,t
#define 礒 路(k
#define 礓 /1500.)
#define 礔 /2400.)
#define 礕 0:1
#define 礖 1000.
#define 礗 16]
#define 礙 2500.
#define 礚 ;}K
#define 礛 ?2:3
#define 礝 J 予&m
#define 礞 k=1;k
#define 礟 space
#define 礠 t.q[k]
#define 礡 };丐
#define 礢 亊.乔
#define 礣 亱&p,E
#define 礤 0;Z
#define 礥 0;路
#define 礦 0])
#define 礩 2:3
#define 礪 t.n
#define 礫 x[i
#define 礬 };丄
#define 礭 ++i)
#define 礮 Game
#define 礯 w].p
#define 礰 1400.
#define 礱 F(E
#define 礲 b.並
#define 礳 floor
#define 礴 g.pvx[i]
#define 礶 g.pvy[i]
#define 礷 v.丧
#define 礹 丁 N
#define 礽 丈.久
#define 社 与;路
#define 礿 V{亪,三}
#define 祀 2])
#define 祁 300
#define 祂 40)
#define 祅 Z p
#define 祈 [t]
#define 祊 g.cd
#define 祋 i]=
#define 祌 t.q
#define 祍 x*x+y*y
#define 祎 丁 F
#define 祏 丄 J
#define 祐 丧.丞
#define 祑 代::仴
#define 祓 瀠(h)
#define 祔 路(瀔
#define 祕 1500.
#define 祖 2400.
#define 祗 K a
#define 祘 b.业
#define 祙 r.丠
#define 祛 val
#define 祜 vx,vy
#define 神 240.
#define 祟 ;M(上
#define 祠 =D(丏
#define 祡 b){K
#define 祢 line
#define 祣 p[4]
#define 祤 .25
#define 祥 0.)
#define 祦 1-u
#define 祧 J{K
#define 票 Z&a
#define 祩 b.丌
#define 祪 dx*dx+dy*dy
#define 祫 second
#define 祬 t.下==1
#define 祭 };V
#define 祯 long long
#define 祰 亱&p
#define 祲 (10./9.)
#define 祳 150:7850
#define 祴 -5.f,5.f)
#define 祵 220.
#define 祶 3])
#define 祸 5000
#define 祹 J 乜
#define 祻 b.p
#define 祼 clock
#define 祽 d2()
#define 祾 g.px[i]
#define 祿 g.py[i]
#define 禀 j];Z
#define 禁 m.x
#define 禃 p.cd
#define 禄 r.不
#define 禅 steps
#define 禆 x[j]
#define 禇 亝[i]
#define 禈 仄::丨
#define 禉 );F
#define 禊 10.
#define 禋 E a
#define 禌 F 不
#define 禍 I(q
#define 禎 K 丒
#define 福 S(I
#define 禑 V v
#define 禒 h])
#define 禔 100.
#define 禕 180.
#define 禖 1e10
#define 禗 640000
#define 禘 __restrict
#define 禜 y,乻,7700.)
#define 禝 }丶 路
#define 禞 乕::i64
#define 禟 佣::乖.伛
#define 禡 瀠(k)
#define 禢 ){F
#define 禣 1e6
#define 禤 250.)
#define 禥 256
#define 禦 32]
#define 禧 J 亗&s
#define 禬 p-q
#define 禭 一.东
#define 禮 丗=伫(s
#define 禯 个.p
#define 禰 );K
#define 禱 1;路
#define 禲 F v
#define 禳 _mm256_loadu_ps
#define 禴 a,b);亳(b
#define 禵 a[0]
#define 禶 i].么
#define 禷 j].v
#define 禹 key
#define 离 r[i]
#define 禽 }丁 V
#define 禾 丅(j)
#define 禿 亏[j]
#define 秀 令::为
#define 私 伅::亣
#define 秂 路(丂
#define 秃 );E
#define 秄 0,1
#define 秅 0;F
#define 秇 1700.)
#define 秈 24]
#define 秉 F d
#define 秊 V b
#define 秌 a.乵
#define 种 d=0;d<2;d++
#define 秎 f.丌
#define 秏 h=0;h
#define 秒 j]=
#define 秔 n.x
#define 秕 q.v
#define 秖 r.仇
#define 秗 raw
#define 秘 w.炝,w.炠,w.俕
#define 秙 为(z
#define 秛 路(d
#define 秜 250.
#define 秝 8000
#define 秞 a[u]
#define 租 i];路
#define 秠 x[0]
#define 秡 150
#define 秢 ;}F
#define 秤 ;}丶
#define 秥 E 专
#define 秦 Z&d
#define 秧 s,v
#define 秨 丁 E
#define 秩 丁 丼
#define 秪 丄 E
#define 秫 亃 E
#define 秬 仚(d
#define 秭 路(v
#define 秮 *this
#define 积 -q)
#define 称 120.
#define 秱 12]
#define 秲 150.
#define 秳 1700.
#define 秵 1:-1
#define 秶 2]{}
#define 秷 340.);M
#define 秸 5000.
#define 秹 7700.
#define 秺 900.
#define 移 ;M(m
#define 秼 E T
#define 秾 F(f
#define 稀 L(F
#define 稁 O;路
#define 稃 [j]
#define 稄 bits
#define 稅 j][k]
#define 稆 type
#define 稇 丂){丂
#define 稈 万(1
#define 稉 丯 r
#define 稊 临::佄
#define 程 丹;}路
#define 稍 乽::亯(s)
#define 税 亄(且.a
#define 稏 路(n
#define 稐 kicked
#define 稒 一.乎[k]
#define 稕 何(s,丽,p)
#define 稖 );Z
#define 稗 0;E
#define 稘 F x
#define 稙 K 0
#define 稚 K 乁
#define 稛 Z&z
#define 稝 d.瀠
#define 稞 o.丆
#define 稟 w.t
#define 稠 ||乃
#define 稡 路(专
#define 稢 ;M(S
#define 稣 ;M(乚
#define 稤 h==1
#define 稥 wall_collide
#define 稧 丒);路
#define 稩 乗::交
#define 稪 乽::乜
#define 稫 );V
#define 稬 .35
#define 種 1100.
#define 稯 12.
#define 稰 192
#define 稱 8.)
#define 稲 8000.
#define 稳 ;}丢
#define 稴 E 丌
#define 稵 E 瀄
#define 稶 J 佅&丽
#define 稷 Z a
#define 稸 a.G
#define 稺 d.x
#define 稻 m.丞
#define 稼 p=0;p
#define 稽 pvx
#define 稾 pvy
#define 稿 s,灀
#define 穀 u.x
#define 穁 u.y
#define 穂 z.v
#define 穃 万(0
#define 穅 为(y
#define 穆 -1:1
#define 穈 -40
#define 穉 -云)
#define 穋 .000000000f
#define 穌 .01
#define 積 0);M
#define 穎 0)K
#define 穐 0.}
#define 穑 0;N
#define 穒 1)K
#define 穓 1,-1
#define 穔 11]
#define 穕 250000.
#define 穖 320.
#define 穗 420.
#define 穘 48]
#define 穚 64]
#define 穝 E w
#define 穟 O,{}
#define 穠 b.v
#define 穢 m.ay
#define 穣 r.世
#define 穤 r.之
#define 穥 r.亭
#define 穧 swap
#define 穨 w.n
#define 穫 };F
#define 穬 丄 N
#define 穭 与;F
#define 穮 乆[i]
#define 穰 也 b
#define 穱 事::伔
#define 穲 仒[j]
#define 穳 路(z
#define 穵 (3.f-2.f
#define 究 24)
#define 穷 30.
#define 穸 =S(3.
#define 穹 ={E
#define 空 D a
#define 穻 E x
#define 穼 E 丂
#define 穽 F a
#define 穾 G()
#define 穿 J 仧&m
#define 窀 J 伾&p
#define 突 a=0;a
#define 窂 d.y
#define 窃 i=1;i
#define 窄 l.n
#define 窆 };D
#define 窇 丄 D
#define 窈 亙 k
#define 窉 亠(b
#define 窊 路(i
#define 窋 路(丱
#define 窌 .18f
#define 窍 200.
#define 窎 260.
#define 窏 32.)
#define 窐 340.
#define 窑 4500
#define 窒 475.
#define 窓 60.)
#define 窔 700.
#define 窕 S(10
#define 窖 p.伝(s,丈,d)
#define 窗 t);M
#define 窙 x[1]
#define 窚 专==2
#define 窛 乒::侃
#define 窜 亁==2
#define 窝 *3200.f)/720.f
#define 窟 1))
#define 窠 18]
#define 窡 1e9
#define 窢 2.f
#define 窣 227,2.63,0,130,2800,.22,550
#define 窤 24.
#define 窥 32)
#define 窦 345,320,2726,1520,298,1.12,
#define 窨 600
#define 窩 ;K;
#define 窪 ;}丐
#define 窫 E 両
#define 窬 F 丂
#define 窭 J F
#define 窮 K z
#define 窯 K 乮
#define 窰 V 东
#define 窱 a.下
#define 窲 d[3]=d[4]=d[5]
#define 窳 g.乡
#define 窵 k-1
#define 窶 o.f
#define 窷 o.丨
#define 窸 p.乿
#define 窹 t.仞
#define 窺 v.f
#define 窻 x[114],x[170])
#define 窾 y[i
#define 窿 {1.350000024f,
#define 竁 伈()
#define 竂 6000.f
#define 竅 r.伻(1)
#define 竆 x,乻,仁)
#define 竇 &s,低 s)
#define 竈 ++k)
#define 竉 -3.,3.)
#define 立 .001
#define 竌 .48+a*.52
#define 竍 1050.
#define 竎 12.f
#define 竏 120
#define 竐 13,64,10,3,1,
#define 竑 176
#define 竒 2200.
#define 竓 40,0}
#define 竔 449:500
#define 竕 45.
#define 竖 4500.
#define 竗 4])
#define 竘 5])
#define 站 6000
#define 竜 80]
#define 竝 ;}E
#define 竞 ;}丘
#define 竟 ;丝((q
#define 章 ;举(f
#define 竢 E 丨
#define 竣 E 丱
#define 竤 F dx
#define 童 J 佖&n
#define 竦 Z q
#define 竧 a.p
#define 竨 a[2]
#define 竪 back
#define 竫 idx
#define 竬 r.仦
#define 竭 s,丈
#define 竮 t=1;t
#define 端 {1.24000000f,
#define 竰 {1.28000000f,
#define 竱 七 f
#define 竳 上(炸)
#define 竴 专==1
#define 竵 乩(便(f,1-w,仯{w
#define 競 乽::倃(g,f)
#define 竷 予&丈
#define 竸 佌()
#define 竹 侐[i]
#define 竺 倱(s,了,r,f
#define 竻 瀠(2)).丮
#define 竼 路(I
#define 竽 路(t
#define 竾 .22
#define 竿 .5)
#define 笀 0.;
#define 笁 16.
#define 笂 25]
#define 笃 801
#define 笄 ;}M
#define 笅 E(乨
#define 笇 E(伌
#define 笈 I(a
#define 笊 Z g
#define 笋 Z&q
#define 笌 f.T
#define 笍 log
#define 笎 丽.n
#define 笑 路(x
#define 笒 (c.付
#define 笓 .08300000f,.06600000f,
#define 笔 130.
#define 笕 1].么
#define 笖 3].么
#define 笗 ;L(D
#define 笘 ;M(z
#define 笙 H+1]
#define 笚 丞,O)
#define 笛 丬(j)
#define 笜 丮(亁==1?乍
#define 笝 侱(s)
#define 笠 );D
#define 笡 -5.,5.
#define 笢 .109999999f
#define 笣 .11000000f,
#define 笥 /2100.
#define 符 0)丹
#define 笧 15]
#define 笨 1:2
#define 笪 1e8
#define 第 1||
#define 笭 2,3
#define 笮 240
#define 笯 2600.
#define 笰 30)
#define 笱 3000.f*z[40],y)/780.f
#define 笲 4.f
#define 笳 40]
#define 笸 F 丫
#define 笹 J E
#define 笺 J 仯&f
#define 笻 Q q
#define 笼 Z x
#define 笽 [](){住
#define 笾 [n]
#define 笿 i]]
#define 筀 p.亿(v
#define 筁 r[c].么
#define 筂 s.丛
#define 筃 scored
#define 筄 t.久
#define 筅 v.亦
#define 筆 {-1
#define 筇 }}E
#define 筈 与;E
#define 等 乬.n
#define 筊 亀 丆
#define 筌 仜 丢
#define 筎 伐 o
#define 筏 余(s,o
#define 筐 侳::q(n
#define 筑 路(dx>=0&&dx
#define 筒 路(丨
#define 筓 12,13,14,15,16,17,18
#define 答 丠;乴+=丠&&!佈;伵+=之<670.
#define 筕 ++t
#define 策 -1;F 乫=
#define 筗 -1;K 乐;
#define 筘 -亇)
#define 筙 .00800000f
#define 筚 .19
#define 筛 .26
#define 筝 0&&
#define 筞 1.25
#define 筟 1000
#define 筠 2.)
#define 筢 20.)
#define 筤 23]
#define 筥 280.
#define 筦 320
#define 筧 39.
#define 筨 440
#define 筩 5-c
#define 筪 64.f
#define 筫 760.
#define 筬 80.
#define 筭 ;w(a
#define 筮 ;}D
#define 筯 D v
#define 筱 J char32_t
#define 筲 N ok
#define 筳 O;E
#define 筵 S(0.
#define 筶 S(1.
#define 筷 S(x
#define 筸 a);路
#define 筻 j+2
#define 筼 k];V
#define 筽 m.ax
#define 签 s,w
#define 筿 t.仐
#define 箁 v.亘
#define 箂 x-6200)
#define 箃 专=0
#define 箅 丗.y
#define 箆 丱==1
#define 箇 乬.仛
#define 箈 乭(i
#define 箊 亃 F
#define 箋 事::俒::乙
#define 箌 伎((乲
#define 箎 余(亷,o,伜
#define 箏 侉(s)
#define 箑 瀔(a
#define 箒 瀠(5)-下)
#define 箓 _mm256_storeu_ps(y
#define 箔 (.58*p(3)+.42*p(4
#define 箖 .06
#define 算 .075f
#define 箘 .32
#define 箙 .45
#define 箚 0,y=0
#define 箜 0;D
#define 箞 0][i]
#define 箟 11700
#define 箠 12001
#define 管 1350.
#define 箢 1381,298,1.12,.38
#define 箣 13]
#define 箤 20]
#define 箥 3500.
#define 箦 3950)
#define 箧 49.
#define 箨 7850.
#define 箪 ;M(to
#define 箫 D q
#define 箬 F z
#define 箭 F 乊
#define 箯 J 仟&m
#define 箰 Q v
#define 箲 f[j
#define 箳 field
#define 箴 l.瀄
#define 箵 l=0;l
#define 箶 n<=k;++n)
#define 箸 pen
#define 箹 q.t
#define 箺 r.东
#define 箻 s,k,j,佩[k
#define 箽 t=0;t
#define 箾 v.伥
#define 篁 },灱=严(倮-(灥+灰*451.
#define 範 丈.亅
#define 篆 个.T
#define 篈 仂<E
#define 篊 佈&&!仾
#define 篋 路(不
#define 篍 -1;丈
#define 篏 .25f
#define 篐 .45f
#define 篑 1,3)
#define 篓 14.)
#define 篖 160.
#define 篗 1e12
#define 篘 250000
#define 篙 2800.)
#define 篚 360000
#define 篛 380.
#define 篜 460.
#define 篞 480.
#define 篟 7700
#define 篠 E 亐=-2
#define 篡 decide
#define 篣 i==f
#define 篤 m.ky
#define 篥 p[7]
#define 篦 r[0]
#define 篨 r[2]
#define 篩 t-1]
#define 篪 {K P
#define 篫 }且[30]=下;且[31]=俺
#define 篬 }伮=S(伮,不);乃+=佈&&
#define 篭 丅[u]
#define 篰 上(v)
#define 篱 严(伋)
#define 篲 举(h,40
#define 篳 亁&&!俺&&估(z,i)){P
#define 篴 亁==1?P
#define 篵 事::俄::书({x.x,x.y
#define 篶 仝((侞
#define 篷 侌::仫(佧
#define 篸 偸::偖(f
#define 篹 灈={灇,ax,ay,瀵,灟,灠
#define 篻 .08
#define 篼 .12
#define 篾 .15
#define 篿 .28
#define 簀 104
#define 簁 114,115,116,117
#define 簂 14,18,24,26,36}
#define 簄 160
#define 簅 170,171,172,173
#define 簇 450
#define 簈 50.
#define 簌 E 九=僑.九(ay,t,丷)
#define 簍 J 使
#define 簎 N 仅
#define 簏 V c
#define 簐 _mm256_fmadd_ps
#define 簑 ay][九-1]*4/5*97
#define 簒 dx-
#define 簓 f.义
#define 簔 lower_bound(d,d
#define 簖 o.世
#define 簗 s.仑
#define 簙 w*((专&1?.087f*伈
#define 簚 丈,仔
#define 簛 丈.仌
#define 簜 与;N
#define 簝 乫){丂=j;乫
#define 簟 乼(丅[m],丅
#define 簠 乼(仒[m],仒
#define 簡 仈=0
#define 簢 众.丝
#define 簣 侑.串
#define 簤 傉 侍(s,o)
#define 簥 灇.x
#define 簦 路(T
#define 簧 路(瀄
#define 簨 0;丈.侮=0;丈.傑=-1
#define 簪 ;丈.丰=佯?0:丈.丰+1
#define 簫 ;路(上(x)>上(侈))侈
#define 簮 _mm256_set1_ps
#define 簰 h]+2*h*h)与;Q 丅
#define 簱 j=h;j>0;j--){Q
#define 簲 t,产.井,产.瀼,产.佐)
#define 簳 {},仨.t,仨.井,仨.伍
#define 簴 }亗 亷=s;N 俺=O,仾
#define 簷 乙=乙*1100000+僘(
#define 簻 砀 i=0;i
#define 簼 砀 j=0;j
#define 簽 砂.x
#define 簾 砂.y
#define 簿 砆.t
#define 籁 码[i]
#define 籃 码[0]
#define 籄 码[i
#define 籆 码[2]
#define 籇 砂.砛
#define 籈 码[3]
#define 籉 碅,V 祡 碧*砐+硿*砎
#define 籊 砆.丌
#define 籋 砆.业
#define 籌 0;砀
#define 籍 砯::乞
#define 籎 砀 硕<10;碉
#define 籏 砂.vy
#define 籐 砀 硕
#define 籑 0.,砻
#define 籒 砂.vx
#define 籓 砆.q
#define 籔 砀 j
#define 籕 砀 硃;砘
#define 籖 };砀
#define 籘 码[1]
#define 籙 硖[j]
#define 籚 码[1
#define 籛 砧.y
#define 籜 ;}砀
#define 籝 瀔(码
#define 籞 碏>=-1&&碏<=0
#define 籡 码[2].p
#define 籣 码[3].p
#define 籤 z.砏
#define 籥 砀 硃
#define 籦 码[j
#define 籧 砫.y
#define 籨 码[u]
#define 籩 砊+碆(砤),F(砒
#define 籪 砣::abort()
#define 籫 砬,硞)
#define 籬 碆(砂.硨(砂.碂}
#define 籭 I(码
#define 籮 丮(砍
#define 籯 砀 i
#define 籰 p.砟
#define 籱 砀 h=1;h
#define 籲 砞(I
#define 米 砽;礇=砆
#define 籵 u,E(炂.碌(炂.y),磤
#define 籷 {了.砤=砆.硔;了.砒=砆
#define 籸 );砀
#define 籹 万(砬
#define 籺 q.砳
#define 类 佁.砿(禴,礅;佂.砿(b
#define 籼 礤 M=砰
#define 籽 n;砑
#define 粀 砤),F
#define 粃 E(砶),E(破)
#define 粄 b.砭
#define 粅 p=码
#define 粆 砄,J
#define 粇 砌&f
#define 粈 砰(砈
#define 粉 .丮(砻
#define 粊 1.8f*砣::tanh(u
#define 粍 2]碥==5||码[3]碥==5
#define 粎 97/磱
#define 粑 ;磕==t||瀔(砊-乹)>.1
#define 粒 {{碓.px[礀,碓.py[礀}
#define 粓 砀 礞
#define 粕 砄,亀&丆,礝,伭&仔
#define 粖 砪-三
#define 粗 砫.x
#define 粘 0&&碏>=-1
#define 粙 b;路(九){穥|=九;++秖
#define 粛 f.砕
#define 粜 砆.硒
#define 粝 砆.硔
#define 粞 砞(砋-砸
#define 粟 砦[1].砟?礕
#define 粠 砧+p.砨
#define 粡 硙=0
#define 粢 稽[礀,碓.稾[礀},磚.cd
#define 粣 砂[0]
#define 粤 砣::tanh
#define 粥 硖[k]
#define 粦 硶[n]
#define 粨 (-砻
#define 粩 2;砑)亝[祋{磅],磅+1
#define 粬 b.硒
#define 粭 f.砊+碆(f.砤),秾.砒
#define 粮 f.砥,硚)稠(f.砱,硚)
#define 粯 u,炄[炆][0],炄[炆][1
#define 粰 七 个{碙 a=乽::侰(磡
#define 粲 且.砝,乩({砶,破}))礚
#define 粳 砣::cos(a),砣::sin(a
#define 粵 F(a.碲(a.礋
#define 粶 F(砂
#define 粷 b.硔
#define 粸 f.砊
#define 粹 s.硸
#define 粺 与;砀
#define 粼 丧.禮,祐,丧.下
#define 粽 佀.砿(x,a);亳(a
#define 精 砀 k:
#define 粿 码[磭-码
#define 糀 砄,硰
#define 糁 砣::memcmp
#define 糂 砣::cos
#define 糃 砣::sin
#define 糄 砯::今
#define 糅 硔),F
#define 糆 硩[k]
#define 糇 硾*x,D
#define 糈 碜/硶
#define 糉 碡-砺
#define 糊 碣=D(丏
#define 糋 禈(v)
#define 糌 Z M=砰
#define 糎 ;礷.禮,礷.丞,礷.下
#define 糏 伩(硓
#define 糑 砀 n
#define 糒 硥 丘
#define 糓 路(硄
#define 糔 (乺.b-乺.砏.p
#define 糕 ;w(砋
#define 糗 乖(硑)
#define 糙 亘(礑,i);E
#define 糚 倂(硓,u,亿)
#define 糛 码[w]
#define 糜 砉){K
#define 糝 砣::abort
#define 糞 砣::llround
#define 糠 砣::log1p
#define 糢 砦[c]
#define 糤 砨[t]
#define 糥 硩[h]
#define 糦 硶[h]
#define 糧 硶[k]
#define 糨 碓.bx),碓.by)}
#define 糩 磪[w]
#define 糪 -E(u.碌(穁
#define 糫 1./碜+伺
#define 糬 F(磆(碶
#define 糭 M(碇
#define 糮 N 亖=碻;碻=碗.仸
#define 糯 d.砟
#define 糰 砀 秏
#define 糱 砀 j=1;j
#define 糲 砄,J 亀&丆
#define 糳 砄,稴,砡,磜,也 亯
#define 糴 砆.k=k
#define 糵 砆.亍
#define 糷 砜.p
#define 糸 砠.p
#define 糹 磩,vx,碂
#define 糺 礱(砶)碪,礱(破)碪
#define 系 路(砋
#define 糽 /碽;M
#define 紀 E 乂=祑;祑
#define 紂 E(碟
#define 紃 d.砶
#define 紅 x-砭)
#define 紆 z.砥
#define 紇 个.砊
#define 紈 乗::砵
#define 紉 亠(磧,&穥)
#define 紊 京(砍)
#define 紌 傟(丛,互,砬
#define 納 砀 v=0;v<=硫
#define 紎 码[5
#define 紐 砆.砭
#define 紑 砙)路
#define 紒 砞(砭
#define 紕 砟==5500
#define 紖 砣::fill
#define 紗 砣::atan2
#define 紘 砯::佄
#define 紙 硎!=礂
#define 級 硚={磄)硷}
#define 紛 硩[t]
#define 紜 碏>0||碏<
#define 紞 碚[j]
#define 紟 碮;M
#define 素 -4.,4.)硊
#define 紡 祊[i]
#define 紣 砬)+(专&4?.100f*二:砬)
#define 紥 窌,篐,窌,.30f,竐.105f}
#define 紦 *.8+S(磷,灠)*.2-3.2
#define 紧 ,砍)
#define 紩 J 交&s,祹&t
#define 紪 n.磍
#define 紬 o.丞=亝(礑,x
#define 紮 y),磎}
#define 細 丂.t<=佬[硫]
#define 紱 丄 秫
#define 紲 乨(硏
#define 紳 买*S(砬
#define 紶 仭::佞 乎(硓)
#define 紷 俖(v,硓
#define 紸 砀 u=0;u
#define 紺 砂[1
#define 紻 砄,J 亲&v
#define 紼 砐)+S(砎,秝-砎)<1212)
#define 紾 砝.么
#define 紿 砧-p.砨
#define 絀 砰(V
#define 絁 硥 D
#define 終 硩[穃,k
#define 絃 硱.亶()
#define 組 硻.乲)硻.佴)硻
#define 絅 硾*x
#define 絆 禍.砊-q
#define 絇 禎;}硽;
#define 絈 秀(y
#define 絉 D x[禥],h[磗]
#define 絊 穿,祹&b,竣,E&亰,七*个=仳,N
#define 絋 ++乽::倎;碝&v:信)v.侯
#define 絎 ;N 佯=仅||砺!=丈.倹+1
#define 絏 ;w(礽
#define 結 S({砋,礲+2,佒?32:22
#define 絑 V{0,穈}
#define 絓 {乭(66+2*j,祂,乭(67
#define 絔 {竱{};碈
#define 絖 丏(禄,
#define 絘 砀 i=2;i<4;砑)
#define 絙 码[g]
#define 絚 砂)?礕
#define 絛 砍);丝
#define 絝 砝.ay
#define 絞 砡){K
#define 絟 硉[g]
#define 絠 硑[礲]
#define 絢 碝&p:码)
#define 絣 礢[vx
#define 絤 礫]>碼&&x[磾<碼&&礫+3
#define 絥 禆:砬):禆;路(俴&&瀊==砬
#define 給 稪 烰(磡)
#define 絨 窷==0
#define 絩 笎&&碟
#define 絪 !之){b=砂;路(硔||硒)
#define 絫 );禑{碧,硿};竽==k)串
#define 絬 -.9*m.破,h,-h);F
#define 絭 .y/砍)碢.亂
#define 絲 2][租(i==5&&窙<-碼
#define 絶 b.砹
#define 絸 h<窕,礲)&&瀔(硉[1-礯
#define 絼 q(.80,38)/38.)移
#define 絾 q=q+(Q{0.,三}积.丮
#define 綀 s,仅);穱::书.凜(s,仅
#define 綃 丙((to-b)硌/6.
#define 綄 么==a[笖?窹:(竨.么<a
#define 綅 之;穥=佐;秖=E(佐!=0)
#define 綈 亀&灀,磻,E ax,E ay
#define 綉 产=瀱::册(硓,u);乳(u,产.k,丒,{F(产.碲
#define 綊 仏::倰(穣,h,窕,礲),箺
#define 綋 佂.砿(b,z)
#define 綌 侷::僠(磠,o.j,o.瀄)
#define 綍 健!=0){乚=健;程(乚>0
#define 綏 码[磫
#define 綑 破)碪}硟(瀔(磒-下)<=r
#define 綒 硝,上
#define 經 硽;路
#define 綔 碓.bvx),碓.bvy
#define 綗 磡,m,b
#define 綘 礁 丂
#define 継 礢[v
#define 続 禌=I
#define 綛 禭[j
#define 綜 筻];碅=砫*祲
#define 綡 (-乨(硝,硏-c*c)))
#define 綢 (i==伷||r[禶<=2)
#define 綣 (禆-p.烶[硜/p.炋[j
#define 綥 (窙<-碼?笲:砬);Z 仝
#define 綦 ,F(砱)},{F(砜),F
#define 綨 ,{竓,{穈,0},{0,40},{0,穈}
#define 綩 ,烊=乨(硝,硏-烈*烈))
#define 綪 -灥,砍));祯 磤;路(乪
#define 綬 0;--t){笼=下-磒-q
#define 綶 ;竦=他;竼(下-磒-q.砨
#define 綷 ;之=S(之,(乺.p[5-p].p-乺.砏.p)硌)
#define 綹 <箧 *箧){丈.仝[j]=丈.仝[j]*竌;V
#define 綺 E 伷=禵.么==a[笕?t.佢
#define 綻 E 伷=篦.么==r[笕?t.佢
#define 綽 F 亍,乌 佐=0)礉!t)
#define 綾 P 乏=i==c?礈+z.u*2.:P{万(550.,z.砐
#define 緁 S({竖,伨(稿,灍,1,丒
#define 緃 cd>k?竔;V 下=硑[价
#define 緅 f.砛+碆(f.硨(f.碂}
#define 緆 v;磒=磒+秕;秕={礱(q
#define 緇 {丈.仝[秒{};丈.亼[j]=笀}丶
#define 緈 {佊::丿(s);簎=侒(s
#define 緋 乕::稥(亭.磍(),8,磘
#define 緌 仃;碠{D 瀊=俴?(禆>砬
#define 緎 砊;俧.侜(乎,r);亿(r
#define 総 砤=硔;砒=硒;}}仭::傚
#define 緐 礗,仉[礗;凘(乹,偤,10
#define 緑 秭>稇=v;乁=k;礁 乁;
#define 緒 F 灟=S(灓,灏),灠=S(灖,灏),瀵=S(窔,灟
#define 緓 路(窷==2)丈.傁=砺;K
#define 緔 簻<2;砑)
#define 緖 乃(籆,砂)稠(籈,砂)
#define 緗 簻<4;砑
#define 緘 !乃(籆,砂)&&!乃(籈,砂
#define 緙 簼<4
#define 線 籝[礯-籡)<籝[礯-籣)礛
#define 緜 伨(硓,籓,1,O
#define 緝 簼<2;砘
#define 緞 簼<4;砘
#define 緟 七 了=s;絃)籷.硒;了.p[硆]碥=6;}仯 f
#define 緡 Z 碇=[](籉;碙
#define 緢 乃(籃
#define 緣 簻<2
#define 緤 籛=秝-籛;籧=-籧
#define 緥 0;簼
#define 緦 I(籣
#define 編 礌=粣;礍=紺];磞=砂[2];磟=砂[3]
#define 緩 簻<籽
#define 緪 粕,稶,祰,倅&d
#define 緫 (下||籦]碥>k)?簇:500
#define 緬 介||(砐==穀&&砎==穁&&砤==u.vx&&砒==u.碂)p.亿
#define 緭 俧;籱<=t;++h){乌 九=0;V 乹=(稤&&之)?籇
#define 緯 码[0]碥==5||籚]碥==5
#define 緰 礃==1)m=v;礃==2)亄(m,{-砍,0.}硋(a>=3){Q 乛=a==3?磝
#define 緲 .籮)
#define 緵 h.佗=砺+窕,簿);h.dx
#define 緶 vx=vx*粎;vy=vy*粎
#define 緸 丙(d.硐/5.6,笔,窜?490.:780.));禇.kx=-E(亚.x);禇.ky=E(亚.y)
#define 緹 伾&他,E 价,祹&b,V&串){粓<=礲-价;k++硴
#define 緺 码[磭+籦].砨
#define 緻 磧=砂;紉;秖=E(穥!=0)
#define 緼 磲=籙
#define 緽 竢=糋;筒==3||丨==2)与;D 乯=丫(秧,j)-丛
#define 緾 簼<=12;砘{碅=j==12
#define 緿 簼<2;碠
#define 縀 &九);磕!=t)俧.俌(乎,h,砊,丒)粑)俧.俌(乎,h,乹,O);磕==1
#define 縁 (l.y-硠)/亩)碎(k/6.,祬)碎(砋/窤,碏>0)碎(糢
#define 縅 (碆(簽+糅(簾+硒)}-灰
#define 縇 (籤.v+P{F(禇.碲(禇.礋)*.9;稘=碇(佦,糔
#define 縈 (z.砎-硠)/亩)碎(z.穀/乍,z.穁
#define 縉 ,乫=乊;穼=乁;砀 窃<窄;砑){砉=箴[i];磲=籙
#define 縊 -秺,z.砎>三?-磷:磷}:砦[5-i].瀠(6);P d=乀-礈;Z 亚=d.笜
#define 縋 /礰)碎(紃/禕,d.破/禕
#define 縌 0)||估(乺,1),佈=估(乺,2)||估(乺,3);E p=估(乺,2)?2:估(乺,3)?3:(乺
#define 縍 0;窭 偢[]={簾-三,粶
#define 縎 1-w]穹(世.碌(世.紮;
#define 縑 42*糧+2*k*k)粺 t
#define 縗 ;稛=糛;秦=码[筼 伋=砦
#define 縙 I(祻-籡)<I(祻-籣)礛
#define 縚 a;x[竫++]=b;}碎(z.砐/三
#define 縛 n;紑(g.硘.砾.丵!=碃
#define 縜 p,乁);路(窄<2)稚;D 丛=丫(s,硖[乁],乁
#define 縝 v.ax/砍,v.ay/砍)碎(砭/三,(砹-硠)/亩)碎(l.x
#define 縞 x[窠*竎-籹,竂-x[14
#define 縟 {磻=1-仍;硼&d=砦[u];Z&m=乁.秞;硼&v
#define 縡 {祅=籁;祾=砥;祿=砱;礴
#define 縢 {秼=糉;路(紜-1||磐<2)稚;砡=禈(硖[乁]硋(k==3||k==2)稚;D
#define 縤 }Z r=窳(亝);硱>=0){下=r==0?秵;丹;}Z 乺=偯(g);N 丠=估(乺
#define 縥 }仂<N R=O>丘 伒(糇
#define 縦 下=秅 侈=0,伵=0,伮=9999.,乃=0,乴=0;你(且,40,砬);籱<=S(砋
#define 縧 丏((丅-糯-紃*t)/g,
#define 縨 丒;簾=秝-簾;籏=-籏;碝
#define 縩 且.秞;Q l=砦[仍].p;D x[秈,y[5];E 竫=礤 碤=砰(穽,F b)
#define 縪 且[禦=乃/9.;且[33]=乴;且[34]=伵/9.;且[35]=丙(侈/禕,竉;且[36]穸,伮/砼);且[37]=(伜==0);且[38]=D(亁)/3;且[39]=仾;
#define 縫 严(籇+籬*2.-砧-砫*3.);F 亂=(偓.x*碧+偓.y*硿)/砍;丈.亼[秒.74*丈.亼[j]+筛*亂
#define 縬 丸+硩[1]-I(籓-碚[u
#define 縭 乍)碎(糯/硏,(d.砪-硠
#define 縮 來(稿,粯],磤,争(炈,炉
#define 縯 灰{糂(灭+灯),糃(灭+灯
#define 縰 硒)}:籩)硺(h>第!之)
#define 縱 碋-b)<=籝[磁-b)?礕
#define 縲 碵,z.砎<三?4760.:3240.}:窜?p.瀠(5)
#define 縳 离=糙 c=篨.么==r[笖
#define 縴 秗={F(簽+亚.磆(簾+亚
#define 縵 簻<両[0];砑)簼<両[1
#define 縶 糌(禲){*y++祠(v,素
#define 縷 丄 硼 亭=笽<乕::Wall,8>h{};乕::make_walls(乕::Config(),h.磍()禰 h;}()
#define 縸 }磵[j]=丈.仝[j];s.亂[j]=丈.亼[j];丈.倿[j]=砫;}丈.倹=砺
#define 縹 .祽<(乺.糸-乺.b).d2()礛;禌=禣,之=禣;緔{不=S(不
#define 縺 0);糵=緜,2);亿(r)
#define 縻 ;礴=E(籁.砶);礶=E(籁.破)
#define 縼 E g=I(籡-礿)<緦-礿
#define 總 Z v=(礈+z.u*2.-籤.竻(砍);亝[祋{粃};
#define 績 h);糌(D*d){d[0]=1;d[1]=D(h)*.1f;d[2]=焏.修;d[3]=焏.傊;d[4]=焏.僷;d[5]=焏.傋;d[6]穸,不/砼);d[7]穸,之/砼);d[8]=乺.砐/亵;d[9]=丠;硺(篊){M(且);仾=丒
#define 縿 q-稝(4);Q f=乛.紊;亄(m,{f.x,f.y
#define 繀 {砷 x[216],a[穘,b[秈,且[8];仄::係(秧,j,x);粽,礅;类,且)
#define 繁 三?5850.:2150.};Z u=亁?(乏-p.竻(砍):P{F(s.a[i-2][礦,F(s.a[i-2][碍}.紊
#define 繂 仑;級;緗)f.砏=粒,{碓
#define 繃 灬=严(倮-灥);F 灭=紗(灬.y,灬.x);稀 灯
#define 繄 砶/祵,糢.破/祵)碎((丗.紅/秸,(箅-砹)/秸)
#define 繅 籆.破,籈.破,籃.破,籘.破};稀 健:偢
#define 繆 h++砮 z=偯(g);Action 亝[4]{碩 c=(z.糷-礈).祽<(z.糸-礈).d2()礛
#define 路 if
#define 三 4000.
#define 亩 3000.
#define 亪 12000.
#define 仁 11700.
#define 亵 6000.
#define 乍 800.
#define 丸 500.
#define 乻 300.
#define 云 600.
#define 亇 450.
#define S std::min
#define 万 std::max
#define 上 std::abs
#define 乨 std::sqrt
#define 伌 std::round
#define 丙 std::clamp
#define 伺 std::exp
#define 侎 std::hypot
#define 举 std::copy_n
#define 侭 std::lround
#define 你 std::fill_n
#define 倭 std::memcpy
#define 住 std::array
#define 亃 constexpr
#define 乾 alignas
#define F double
#define K return
#define J const
#define 丁 inline
#define 丄 static
#define E int
#define D float
#define 丢 namespace
#define Z auto
#define N bool
#define O false
#define 丒 true
#define 乌 unsigned
#define 仂 template
#define 丐 struct
#define 仜 using
#define 与 continue
#define 丹 break
#define 丶 else
#define 仕 while
#define 低 sizeof
#define 仳 nullptr
#define 七 Frame
#define L for
#define T left
#define 丗 next
#define 下 goal
#define 义 scoreDiff
#define 丘 void
#define 乕 soccer
#define 中 score
#define 乀 target
#define 久 control
#define 亶 kicks
#define 丧 action
#define 乙 state
#define 亭 walls
#define 乧 phase
#define 位 operator
#define 且 out
#define 丞 team
#define 丝 add
#define 倀 class
#define 伧 begin
#define 侬 explicit
#define 予 Memory
#define 並 end
#define 乡 step
#define 九 hit
丢 确{丐 七;丢 乽{丁 乕::礮 亯(砌&);丁 七 倃(礆&,砌&)稳 乢{丄 連 clock_t 丿;硯 伧(E 亹){丿=亹?連 祼():-1;}礹 乇(E 瀃 逓 丿!=-1&&連 祼()-丿>=瀃*(CLOCKS_PER_SEC/1000000.)硛
#define DR(n, l, text, k, v)\
乾(32)D n[l];\
J E TR##n=expandRice(text,n,k,v);
丁 乌 兇(char32_t c)逍 c>=65536)K 乌(c)-65536u;乌 瀄=乌(c)-0x5200u;K((瀄/2)<<礅|65534u|(瀄&1u);}仂<連 size_t 乤>E expandRice(筱*剶,D(&且)邦,砡,D 丮){連 uint32_t 倜=0;乌 以=礤 偣=砰(磖(!以){倜=兇(*剶 邛;以=20 進(倜>>--以)&1u;};碝&v:且){乌 瀈=0;仕(偣())++瀈;乌 u=瀈;簻<k;礭
u=(u<<1)|偣();v=(u&1u?-(E(u)>>1)-1:E(u)>>1)*丮 進 E(乤 递
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
丄 礹 削(){
丄 J N ok = (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma"));
K ok;}篈 仃,E 伃,N 俴>
__attribute__((乀("avx2,fma"))) 丁 丘 則(J D *__restrict x, J D *__restrict w,
D*禘 y){路 亃(伃%8 逌&&伃<=96){__m256 佝[伃/8]遷 伃/8;砙)佝 逄=禳(y+8*j)遶 仃;砑 逤 瀉=礫]送 俴&&瀉<=砬)与;__m256 v=簮(瀉)遷 伃/8;砘
佝 逄=簐(v,禳(w+伃*i+8*j),佝[硜;}簼<伃/8;砙)箓+8*j,佝[硜;邉 秫 V=伃&~7;簼<緌?絥)与;__m256 遣 簮(瀊);硾*r=w+j*伃;砈=0;L(;i<V;i+=8)箓+i,簐(vx,禳(r+i),禳(y+i 逸;L(;i<伃;礭
窾]+=瀊*r[i]硛
#endif
篈 仃,E 伃,N 俴>硯 侸(硾*禘 x,硾*禘 w,D*禘 y){
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
路(伃>=8&&削()){則<仃,伃,俴>(x,w,y)窩}
#endif
簼<緌?絥)与;硾*r=w+j*伃;簻<伃;礭
窾]+=瀊*离;}}秫 H=48;箊 瀍=3.141592653589793;丐 碆 x=箚;磊 V 位+遼{碧+砐,硿+砎}硥 V 位-遼{碧-砐,硿-砎}硥 V 位*(碅,F c 逓{碧*c,硿*c}硥 F 瀔(碅 逓 碧*碧+硿*硿;}祎 I(碅 逓 乨(箑))硥 F 丏(禲,F 瀕,F 瀈 逓 丙(v,瀕,瀈)硥 V 严(碅){秉=笈 逝 d>立?a*碜/d):V{}硥 V 亟(碅,F 京){秉=箑 逝 d>京*京?a*(京/乨(d)):a 邆 也{穻=箚,遣 0,違 0;V 丅()祧{F(磆(y)}硛;丐 伾{V p,v;E cd=0;礡 七{E 仌=秅 俟=筛;穰;伾 祣;V 乆 逈;F 亂[秶;碒=0,丰=0,T=碡,义=穑 硸=O;磊 N 侒(砄 逓 簽==站&&!籒&&!籏&&籃.砶 逌&&籘.砶==筝(籃.紕||籃.砟==窑)&&籘.砟==2000 邆 凍{E ax=0,ay=0,kx=0,ky=0;礡 丼{凍 竨;礡 儩{V 伙 逈[4];F 佲[礊,佉=逺 N 佸 邥};丢 伅{穬 亣=O;箊 c[遁 36,29,邡-1,28,7,6,0,8,18,65,8,400,邡 55,0,磱,81,磎,0}稳 乒{丐 凎{粡,a[秈{};丘 丝(碒){a[n++%秈=t;}E q(F p,E 側)J{E b[秈,k=S(n,24)硈!k)K 側;举(a,k,b);連 sort(b,b+k 逝 b[E((窵)*p+竿]硛;丐 冏{E 世=0;凎 丠,优;E 凪=0,中=0,乧=0,亂=0,乪=穑 伕=O,仙=丒,儮=O;丘 勡(砄,簎,N 侗)逍 仅)逍 儮&&砺&&仙&&碏-中==(伕?秵))(伕?丠:优).丝(砺-凪);儮=丒;凪=砺;中=碏;伕=籃.紕;仙=丒;乧=0;禝(伕?侗:(緯))仙=稁(侗)乧=2;}礬 N 亖=O;秪 侃 选;}丢 乒{箊 Up[禦={5,筨,33,筨,30,28,20,-1,28,-6,1,28,-10,.17400000000000002,1.4000000000000001,.6000000000000001,.2,.2,6,8,4,9,祤,3.5,1,.07,箖,46,.3,-69,.65,1.}窪 佷{E 乵 选,両=0,侘=磱,仹[秶,瀠 选,箃,佚=0,佗=秅 dx=這 dy=逺 礡 予{E 傁=-2;E 俤 选;V 傣{碩 侮=0,傑 选;E 倆=稗 僝 选,先 选,倸=稗 亘=0;乒::冏 久;佷 亢;N 确=O;儩 倵;V 倿 逈,仝 逈;F 亼 逈{碩 倹=-99,丰=稗 亅 选,些 选;也 倇;N 从=O,硸=筳 仌=0;礡 亙{穻=箚;磊 亙 争(V 僐,F 二=硫){禑=严(僐)*二;穻=笇(砶)邿=笇(破)硋(祍>禗 逢 d=笅(F(祍 逸;x=x*硫/d;y=y*硫/d 進{磩}窪 冐{F 丑[笙{},丩[笙{},丟[笙{祭 东[磗 逩;冐(){遥 H;筕){丑 邊=1+.9*丑[篩;丩 邊=10*(t-.9*丑 邊);丟 邊=丩 邊*39.45;}簻<磗;礭
东[祋{糂(2*瀍*i/磗),糃(2*瀍*i/磗)}硛;J 冐 一;丢 仭{丐 佞 邆 亀{mutable 仭::佞*侕=仳;V 丣 逋[笙;E 侙 逈{祭 伲 逈,僀 逈;丘 剈(砄){籥;碠{E b=j-2 遪 4&&!侙[b];++h){緗)礉(h>逻 i<2)||i==j)与;V d=丣 逄[h]-丣 适[h];F d2=瀔(d)送 d2>=360000.||d2<砻
与;V 瀡=(码[禷-綏)*碜-.1*砵[h-碍;F 碇=稺*瀡.x+窂*瀡.y;路(碇>=祥
穭 l=I(d);侙[b]=h;伲[b]=伲[b]+d*((601.-l)郁/l);僀[b]=僀[b]+d*(-.675*碇/d2)硛}}侬 亀(砄){緙;碠
籐<=H;竈
丣[稅=緺 逅;剈(s)硛;祎 伨(糲,磜,砡,N 下,E 亍 逭 g=笪;籥;碠{窭 r=緫;F m=禍-紞[硧-終-亍)]-r;路(砭>仁 逫 丣=碚[稅;F 们=終-亍)];竤=仁-丣.x,遢 砹-丣.y,d=禍-丣);筑<=们&&d>遃 丣.x+(砭-丣 逧*们/d>仁 逭 仹=乨(硝,们*们-dx*dx)禉 侹=綒(dy)-仹);m=万(m,侎(砭-仁,侹)-r);}m=万(m,砭-仁-r);}g=S(m,g)礚 g;}祎 剉(J 亀&丆,砉,磜,砡,F r){簏=碚[稅;穽=禖;路(c.x>仁)a=禍-V{仁,c.y});硅=丆.侙[磬;磕&&k>=h 逫 z=c+丆.伲[磬+丆.僀[磬*砵[k-h];z.x=S(仁,z 逧;a=S(a,禍-z))礚 万(砭-仁,a-硩[硧-r 遊 俘(糲,磜,砡,N 下,F&业,F&亍,N 勢=O){籥;碠{窭 r=緫;簏=碚[稅,主=q-c;秉=I(主),瀥=d-糆-r,瀦=d-終-2)]-r;路(砭>仁){竤=仁-c.x;Z 兼=砰(F 们,F m){筑<=们&&d>.1&&主.x*们>dx*d){禲=綒(主 逞-乨(硝,们*们-dx*dx 逸;m=万(m,乨((砭-仁)*(砭-仁)+v*v)-r)礚 万(m,砭-仁-r 递;瀥=兼(糆,瀥);瀦=兼(終-2)],瀦)硟(勢&&(c.x>仁||(丆.侙[磬&&丆.侙[磬 郄))禢 g=剉(丆,j,q,k,r);瀥=S(瀥,g);瀦=S(瀦,g+糆-終-2)]递 业=S(业,瀥);亍=S(亍,瀦 递}祎 僁(窀,J 也&祡 瀔(砧-砊)硥 N 乃(窀,J 也&祡 禃 逌&&僁(p,b)<=篘;}丁 禞 兞(禞 n){稏<=邃 礥(n>(1LL<<51 逕 乕::isqrt(n 通 d=static_cast<禞>(乨(F(n))硋(d*d>n)--d;丶 路((d+1)*(d+1)<=n)++d;K d 遊 创(禞&x,禞&y,禞 m 逛 n=祍;稏>m*m 逛 d=兞(n);x=x*m/d;y=y*m/d;}禽 乩(碅){禞 x=侭(碧 邿=侭(硿);创(磩,祂;K{F(磆(y)}糒 亄(凍&m,碅){筽=笇(碧));穢=笇(硿))硥 乌 光(也&b){乌 九=礥(砐<秡||砐>11850||砎<秡||砎>7850||S(砐,硤-紼{丄 亃 乕::Wall 剷[遁{1,磎},筆,0,-硤},{秄,0},{0,-1,-秝},{1,1,筟},筆,1,-11000},{穓,-7000},{-穓,-19000}};禞 x=砐,y=砎,遣 砤,違 砒;九=乕::稥(剷,8,磘,祸,丒,秡,4,5,糹;b={E(碌(y),E(磉,E(碂};}砤=砤*粎;砒=砒*粎;K 九;}秨 亠(也&b,乌*亭=仳){砐+=砤;砎+=砒;路(砎>=磘&&砎<=祸)逍 砐>硤)K 禱(砐<邃-1;}乌 九=光(b)送 亭)*亭|=九;稙;}丁 也 伫(粆 丼&a,E&下){丄 礆 侄(乕::碯;笊=侄;邒;碿 侺[礊;簻<4;礭{祾=遠=籄]碥;窊<2){硼&m=a.砝;侺[祋{筽,穢,m 週,篤}逬 笹 冈=窳(侺);下=冈<0?0:(冈 逌?秵)送 下)K{};K{磄)硷}硥 F 凲(砄,亙 亚,V 瀧,V 瀨,E 允 逫 丣 逋,丬 逋,偎 逈{祭 縴.碶;緙;碠{碅=j 逌?瀧:瀨;確>=2){a=磵[磬;路(允 逆){砈=籝[磭-码[0]硢<籝[磭-籚]硢?礕;a=严(码[碁+綏-粿[禷 遝;禝(允 逐)a=严(秗-粿[禷 遝;}丬 逄=码[禷+乩(a);丣 逄=码[磭+丬 逄;}緣;礭
籔=i+1;j<4;碠{V 主=丣 逄-丣 适;E n2=E(瀔(主)硋(n2>=篚)筈 箸=601 送!n2){主=丬 适-丬 逄;祔(主)逌)主=j<2?V{秄}:V{1,0}秤
箸=601-笅(F(n2))秃 d=笅(瀔(主))稫 产={礱(箸*主.x/(2*d))磇(E(箸*主.y/(2*d 逸};偎 适=偎 适-产;確<2)偎 逄=偎 逄+产;}禌=禣;緣;礭{V p=丣 适+偎 适;砟=丏(砟,祁,箟);砪=丏(砪,祁,篟 遾 sx:{穓})砀 sy:{穓}禢 x=sx>0?砟:亪-砟,y=sy>0?砪:稲-砪;笑+y<1424 逢 兂=(1425-E(x+y))/2;砟+=sx*兂;砪+=sy*兂;}}不=S(不,I(秗-p)-亇)礚 不;}礹 函(砄,V 秗){緣;礭{V 乓=码[碁+綏;祔(秗-乓)<501. *501.)禎;祔(秗-乓)>850. *850.)与;緙;碠
窊!=j&&瀔(乓-粿[禷)<675. *675.)絇}礹 凴(砄,亙 亚 逫 縴 逞}硈!函(s,秗))禎;V 倝 逈;緣;礭
倝 适=严(码[碁+綏-秗 遝;砀 丱=0;丱<3;++丱)路(凲(s,亚,倝 逇,倝 逊,丱)<4.)硽;禎 邆 乞{窈;F 中=-窡,井=-窡,伍=-窡;碒=0;};丢 仭{祎 亽(佞*,亙,也,N,E,F)糒 伩(糲,亙 亚,乞&丂)礉!凴(s,亚 逕;穰=砂;砤=亚.x;砒=亚.y;F 仩=窑,候=窑,丠=窑;粓 遹 35,砋);竈{V 乹=遆 砐+粀(砎+砒)碩 並=窉)送 並<邃;磜=砊;俘(硓,q,k,並 逆,仩,候,邪 祔(乹 遉>1)仩=S(仩,伨(硓,乹,k,丒,0)硋(k<=4)緿{続(乹-紞[硧-簇;礒 逆)不-=24;丠=S(丠,不+穃,窵)*55. 遦(k&1)&&並 逌&&丂.t 逭 佫=.80*S({窔,仩,丠})+.20*S({磷,候,丠})-3.2*(k+1)送 佫<=丂.中)K;逜 並 逆){F 乪=S(仩,丠),兊=S(候,丠 逎 中=S(窔,乪)*.80+S(磷,兊)*.2-3.2*k;路(丆.侕&&中>丂.中)中-=仭::亽(丆.侕,亚,也{},O,k,乪)送 中>丂.中)丂={亚,中,乪,兊,k}窩}}}丐 傽{紱 傍=1024;E 乔[笃][笙{},佑[笃][笙{};亙 乳[傍+1 逩;傽(){納;++v){佑[v]逇=v;遥 H;筕){乔[v]祈=乔[v][篩+佑[v][篩;佑[v]祈=佑[v][篩*粎;}}簻<=傍;礭{穽=瀍*(i/F(傍)-竿;乳 适=争({粳)}硊}};J 傽 亊;丐 傼{紱 偪=22000;乌 short 串[笙[偪+1 逩;傼(){砀 箽<=H;t++硴 v=籌 x=0;x<=偪;x 邛{仕(v<=硫&&継]祈<x)++v;串 邊[x]=static_cast<乌 short>(v)硛}丘 击(E dx,E*乮)J{筑<偪 逢 乫=笃;遥 36;t++硴 于=串 邊[dx+1];紖(乮+于,乮+乫,t);乫=于;}紖(乮,乮+乫,0)窩}砡=36;納;v 邛{仕(k>遃 継][窵]>dx)--k;乮[v]=継]逅>dx?k:0 逬};J 傼 侑;丐 儫{乌 char 凈[笃][482 逩;儫(){納;v++硴 t=1;簻<482 運{仕(t<=H&&継]祈<=16*i)筕;凈[v]适=t;}筇 九(E v,硙,E 丷)J{路(丷<逗 丷>篟)K E(連 upper_bound(継]+1,継]+n+1,丷)-継]);碒=凈[v][丷/礗;仕(t<=n&&継]祈<=丷)筕;K S(t,n+1)硛;祏 儫 僑;秨 倁(F 乔,碒);丐 倯{E 份 逋,偀 逋,倓 逋,両=1,偵;倯(E y,E vy,E 仵):偵(vy<0?穆 逢 乚=偵;份 逇=0;偀 逇=y;倓 逇=上(碂;簻<3 運{秼=仵-份 适,丷=乚<0?偀 适-祳-偀[租(礢[倓[笿[T]<=丷)丹;砡=僑.九(倓 适,T,丷);份[磾=份 适+k;偀[磾=乚<0?祳;倓[磾=亊.佑[倓[笿[窵]*4/5*粎;++両;乚=-乚;筇 瀠(硙)J{砈=礥(両>遃 n>=份[碍{i=禱(両>逻 n>=份[祀{i=2;路(両>3&&n>=份[祶
i=3;礁 偀 适+((i&1)?-偵:偵)*礢[倓[笿[n-份 适]硛;硯 刵(糲,乞&丂,笹*佬){秂.井>22.&&細+2)K;丐 勾{F 俠=遴;窈;};勾 凉[4]逈[8]{籖 遣 295;vx<=硫;vx+=13){糓(箦)K;碒=佬[vx]硈!t||t>砋||t>窥
与;丐 勣{E 凼;F 勮,y,丟,仠,剸;N 亨;};勣 佩 逯;E 仆=0,瀩=0,乇[6 逩;籕{E 亹=丙(E((紞[S(t,7)].x-簽)/万(筬,vx*.88)+竿,1,t 遾 k=稈,亹-1);k 遹 t,亹+1);竈{E 瀪=0;仕(瀪<瀩&&乇[瀪]!=k)++瀪;路(瀪==瀩)乇[瀩++]=k;E bx=簽+絣]逅;竤=bx-碚[稅.x;F 仠=(k==t||籦]碥>k)?亇:丸;佩[仆++遁 瀪,dx*dx,碚[稅.y,糆,仠,bx-仁-仠,bx>箟};筇 儔=笅(F(禗-vx*磉)籸 違-儔+((儔+磉%礅;vy<=儔;vy+=礅{倯 乖(簾,vy,t 逎 瀬=乖.瀠(t)送 瀬<磘||瀬>祸)穭 瀭 逯,僰=3300.;砀 突<瀩;a++)瀭[a]=乖.瀠(乇[a]籸 突<仆;a 邛{硼&p=佩[a];秉=瀭[p.凼]-砪;F m=乨(p.勮+d*d)-p.丟-p.仠;路(p.亨)m=万(m,p.剸);僰=S(僰,m)竝 佼=礢[上(碂]祈>(vy<0?簾-祳-簾)?(vy>0?2:1):礥(佼&&礢[上(碂]祈>11300)佼=3;F 俠=S(950.,僰)-3.3*t+.018*(簽+絣]祈-硤 通&亴=凉[佼][t&1][丙(E((瀬-磘)/251),0,7)]送 俠>亴.俠)亴={俠,{祜}}逬 碝&佼:凉)碝&劚:佼)碝&亴:劚)逍 亴.俠<=-1e29)与;糏,亴.k,丂);秂.井>31.&&細+3)邉 秂.t&&丂.井<38.&&丂.井>-210.){窈=丂.k;砀 x:{-7,0,7})砀 y:{-9,0,9}){亙 v={硔+x,硒+y}送 砶<=逗 砶*砶+破*破>禗)与;糏,v,丂)硛}丁 乞 修(糲){乞 丂;砀 y:{3015,4985,3180,4820,硠}){砀 x:{12125,12490}){糏,争(遆 x-砂.磆(y-砂.碶),丂);秂.井>94.&&丂.t<=邠 K 丂;}}丐 凊{稵 选;E 佭=200000;};凊 冉 透[28]逈;笹 dx=硤-簽;E 佬[笃];侑.击(dx,佬);糱<傽::傍;碠{亙 v=亊.乳 逄;碒=佬[砶]硈!t||t>35)筈 乚=破<0?穆,ay=上(破),丷=乚<0?簾-祳-簾;E 乼=礢[ay]祈,y,亨=礥(乼<=丷)y=簾+乚*乼;丶{簌;E 勿=亊.佑[簑/磱;E 了=礢[勿][t-九]送 了>篟)与;y=(乚<0?祳)-乚*了;亨=乚<0?笨;逜 y<磘||y>祸)筈 倞=y<3020?0:(y>4980?27:1+(y-3020)*26/1961 遂 乀=倞 逌?3001:(倞==27?4999:3020+E((倞-竿*1961/26)秃 佭=上(y-乀)*20-(簽+礢[砶]祈-硤)/32;凊&z=冉[亨][倞][t&1]送 佭<z.佭)z={j,佭};}碝&亨:冉)碝&倞:亨)碝&伆:倞)路(伆.瀄 遌){糏,亊.乳[伆.瀄],丂);秂.井>禔&&細+1)K 丂;}秂.t){禑=遆 丂.糅(丂.硒)},匀={-破,砶};稀 主:{-.003,-.0015,.0015,.003})糏,争(v+匀*主),丂)硟(丂.井<55&&簽>8200 逢 兽=佬[硫];砀 t=稈,兽);t 遹 12,兽+4);筕){砀 剹:{12002,12158,12320,12500}硴 遣 倁(剹-簽,t)送 簽+絣]祈<=硤||簽+絣][篩>硤)粺 瀮:{3003,3070,3320,硠,4680,4930,4997}硴 違 倁(瀮-簾,t)*(瀮<簾?穆 遂 冊=vx*vx+vy*vy;路(冊>禗||冊<480*480)与;糏,{祜},丂)硛}}刵(硓,丂,佬 逝 丂;}秨 倁(F 乔,碒 逢 瀕=0,瀈=硫;乔=上(乔)送 乔<傼::偪 逢 瀯=E(乔);瀕=S(硫,E(簣 邊[瀯+(乔>瀯)]))秤
仕(瀕<瀈 逢 儤=(瀕+瀈)/2;路(礢[儤]祈<乔)瀕=儤+1;丶
瀈=儤;逜 瀕 邸(礢[瀕-1]祈-乔)<上(礢[瀕]祈-乔))--瀕;K 瀕;}秨 刈(E 丿,E vy,碒 逢 乚=vy<0?穆,ay=上(碂;E 丷=乚<0?丿-祳-丿;路(礢[ay]祈<=丷)K 丿+乚*礢[ay]祈;簌;E 俵=亊.佑[簑/磱;K(乚<0?祳)-乚*礢[俵][t-九]硥 亙 僖(J 也&b,磜,碒,E 亨){竤=砭-砐,遢 砹-砎;E 遣(dx<0?穆)*倁(dx,t)送 亨 逌){E 違(dy<0?穆)*倁(dy,t)送 vx*vx+vy*vy>禗)K{};K{祜}竝 乚=亨 逆?穆,佛=亨 逆?祳;F 冋=上(砎-佛)+筞*上(砹-佛)送 冋>礢[硫]祈+590)K{碩 傶=倁(冋,t),乿=笅(F(禗-vx*磉)秃 丂=秅 侅=窡;砀 乯:{-36,-16,0,14,28,45,65}硴 違 丙(傶+乯,1,稈,乿)硋(礢[vy]祈<=上(砎-佛))穭 佭=上(刈(砎,乚*vy,t)-砹)送 佭<侅){侅=佭;丂=vy;礁 侅<筨&&vx*vx+丂*丂<=禗?亙{vx,乚*丂}:亙{}稳 瀱{丐 倬{窈{磎};E ax=0,ay=秅 瀵=-窡,井=-窡,瀼=-窡;碒=0;也 瀾{};乌 佐=0;磊 N 乪(粆 綈,祯&灃,祯&灄,祯&企,祯&伂)逍 ax*ax+ay*ay>1600)硽;硼&p=籨;企=(祯)糞(粗)+ax;伂=(祯)糞(籧)+ay;灃=(祯)糞(籰)+企;灄=(祯)糞(籛)+伂;路(灃<303||灃>11697||灄<303||灄>7697||S(灃,硤-灃)+S(灄,秝-灄)<1428)硽;V 灆{F(灃),F(灄)籖 硃;碠
竼(灆-灀.丣 逄[碍<646.)硽;K I(灆-灀.丣[祦][碍>=646. 遊 來(粆 綈,祯 灃,祯 灄,祯 企,祯 伂,亙 灇,倬&灈)逍 簥*簥+灇.y*灇.y>禗)K;祯 x0=(祯)簽+簥,y0=(祯)簾+灇.y,dx=x0-灃,遢 y0-灄,d2=祪;路(d2>=202500LL||d2<64LL||(簥-企)*dx+(灇.y-伂)*dy<邃;祯 d=乕::isqrt(d2),灉=451-d,傷=x0+(灉*dx)/d,倥=y0+(灉*dy)/d;N 灌=倥>=磘&&倥<=祸&&傷>硤 送!灌&&倥>=磘&&倥<=祸&&傷<邃;V 灍{F(x0),F(y0)},v1{F(傷),F(倥)碩 灎=祦;F 灏=福(灍-灀.丣[灎][碍,I(v1-灀.丣[灎][碍)-494.;路(灏<-筢
K;F 灓=緁,0),伨(稿,v1,1,灌,0)}禉 灖=緁,2),伨(稿,v1,1,灌,2)});穰{E(傷),E(倥),簥,灇.y};乌 佐=礥(!灌 逢 灗=砐,灜=砎;佐=光(b)送 砐!=灗||砎!=灜 逫 灝{F(砐),F(砎)};灓=S(灓,伨(稿,灝,1,O,0));灖=S(灖,伨(稿,灝,1,O,2)硊}也 瀾=b;路(灌){緒)紦;路(瀵>灈.瀵)篹,1,瀾,佐}窩}V kp{F(灃),F(灄)},灢{F(企*9/碬,F(伂*9/10)碩 灣=S(22,砋 遾 k=2;k<=灣;竈{V 灤{F(砐+粀(砎+砒)碩 e=窉)送 e<邃;磜=砊;俘(稿,q,k,e 逆,灓,灖,邪 祔(灤 遉>砻
灓=S(灓,伨(稿,灤,k,丒,0)硋(k<=4){灏=S(灏,I(灤-灀.丣[灎][硧-亇+(窵)*55.);kp=kp+灢;灢=灢*.9;灏=S(灏,I(灤-kp)-亇+(窵)*55. 遦!e&&灈.t&&.8*S({窔,灓,灏})+.2*S({磷,灖,灏})-3.2*(k+1)<=灈.瀵)K;路(e 逆){緒)紦*k;路(灀.侕&&瀵>灈.瀵)瀵-=仭::亽(灀.侕,灇,瀾,丒,k,灟)送 瀵>灈.瀵)篹,k,瀾,佐}窩}}}丁 倬 册(粆 亀&灀,磻){倬 灈;V 灥=籨.p+籨.v,灦=灥-籇;竼(灦)>1290.)K 灈;窭 瀬 逶={3045.,3420.,三,4580.,4955.},灩[9 遁-1.35,碵,-.68,-稬,這 稬,.68,1.,1.35},火 逈={穷,笔};稀 y:瀬){糓(5650 逕 灈;V 倮{12060.,y},繃:灩 逫 縯)篁)硋(灱.x<.2)与;L(秉:火 逭 灳=(灥.x+d 避+d*灰.y-簾)*灱.y,灺 逈={丏(灳,穗,乍),乍};E 灾=(灳>=785.||灳<篛)?笨;砀 炀=0;炀<灾;++炀){窈=争(灱,灺[炀]稫 炂=邮 縅*d)遺)硛}逜 灈.井<砍)砀 wl=1;wl<=2;++wl)稀 瀮:{3100.,三,4900.}磖(硄(5750 逕 灈;V 倮{12120.,wl 逆?秲-筞*(瀮-秲):箨+筞*(箨-瀮)},繃:{-.9,-.4,這.4,.9}磰 縯)篁)禉 灳=(灥.x+簈 避+簈 *灰.y-簾)*灱.y;窈=争(灱,丏(灳,丸,乍)稫 炂=邮 縅*簈)遺)那 灈.井<90.||灈.t>3){笹 炄[5]逈={{磎}綨};窭 灺 透={乍,680.,560.};F 瀧=紗(2650.-簾,亪-簽),瀨=紗(5350.-簾,亪-簽),瀠=紗(灦.y,灦 逧;砀 炆=0;炆<5;++炆){糓(5800 逕 灈;祯 磤 送!乪(稿,粯],磤))粺 m=0;m<=遀++m){穽=瀧+(瀨-瀧)*(m/笁 逦 炈{粳)};稀 炉:灺)縮),灈)籜 m=-5;m<=5;++m){穽=瀠+m*篻;V 炈{粳)硺(炈.x<篾)与;稀 炉:灺)縮),灈)硟(灈.井>称&&灈.t<=3)丹;碷(灈.t&&灈.井<称&&灈.井>-称){倬 炋=灈;籐<遀++k)礉!(k%4)&&硄(5870 逕 灈;V 炌=禭[k*8]*砍;E ax=E(侭(炌 逧),ay=E(侭(炌 逞);祯 磤 送!乪(稿,u,ax,ay,磤))粺 dx:{-14,0,14})砀 dy:{-14,0,14}){亙 灇{炋.硔+dx,炋.硒+dy}送 簥>速 簥*簥+灇.y*灇.y<=禗)來(稿,u,ax,ay,磤,灇,灈)硛}K 灈;}}丐 仯{稴 选,t=H;磜;F 佭=窡;磊 仯 乖(糲,E 俉 选){穰=砂;仯 丂;粓<=H;竈{E 並=窉)送 並 遱)丹;緣;++i)礉(俉>=速 i!=俉)||k<籄]碥)与;秉=I(砊-碚 适[硧-糆-485;秛<丂.佭)丂={i,k,砊,d}硟(丂.佭<=-8)逰 秂.丌<0){砈=俉 遌?俉:(僁(籃,砂)<僁(籘,絚);丂={i,3,籇,禣}礚 丂;禽 偰(V p,砡){礒!=第(砪>=乻&&砪<=秹&&砟>=乻&&砟<=仁&&S(砟,亪-砟)+S(砪,稲-砪)>1426. 逕 p;縷;禞 x=侭(砟 邿=侭(砪),遣 0,違 0;緋,祸,O,祁,秄,糹;笑==侭(砟)&&y==侭(砪 逕 p;K{F(磆(y)}硥 V 元(砄,砈,砡,磜,也 亯){k=丙(k,1,H);窀=籁;簏=粠 逅,丂;笸=-1e18;穰=砂;V 伇[笙;伇 逇=砊;遥 k;筕){竽 逆)b=亯;丶
窉);伇 邊=砊;}V 個=严(c 遉;籔 选;j<遀 碠{V 伲=j<0?個:綛*8 逾 乀=q+伲*475;碅=亟((乀-c)*糈[硧,砍 逦 偁=c+a*糧;F 乔=I(偰(偁,k)积;F 中=-上(乔-475)*2.-硝,乔-497)*6.-硝,451-乔)*8.;中-=祤*笈)+.023*(偁.紅;路(中<=丫)粺 t=稈,k-4);t<k;筕 逫 炍=粠 邊+a*硶 邊;中-=2.3*硝,465.-I(炍-伇 邊)遦 中>丫){丫=中;丂=a;綘;禽 刜(糳 逫 会=元(s,丌,k,q,亯);礒>笰
K 会;k=丙(k,1,笰;硼&粅[丌 逾 乓 逋[31];緙;碠
糑=0;箶
乓[j]笾=緺 遬;F 僗=禣;糑=1;n 遹 k,15);++n 逫 丠=乓[丌]笾+会*粦;籥;碠
僗=S(僗,I(丠-乓[j]笾)-硩 遬-610.)硟(僗>90.)K 会;N 促=O;糑=1;n 遹 k,7);++n)籥;碠{V 兾=乓[丌]笾+会*粦;V 伡=乓[j]笾+磵[磬*S(粦,.55*粦+郂;祔(兾-伡)<680. *680.||(n<=3&&I(兾-乓[j]笾)-硩 遬<605.))促=丒;磋!促)K 会;V G[31];穰=砂;糑=1;箶{稏 逆)b=亯;丶
窉);G 遬=砊;}E 串=S(k,丙(k/3,1,4)),以=k-串;V 丂=会;F 僒=遴;V 伏=邍-会.y,会.x}稫 勯[9]={会,亟(会+伏*17,祂,亟(会-伏*17,祂,亟(会+伏*33,祂,亟(会-伏*33,祂,{竓,{0,40},{0,穈},会*.52};V 再 逈[31];糑=1;n 郄;n++)砀 d=2;d<4;d++)再[d-2]笾=乓[d]笾+磵[d-2]*S(粦,.30*粦+9.);L(V 瀨:勯 逫 丅=乓[丌][串]+瀨*硶[串 逾 丬=砫*碜-.1*砵[串])+瀨*(.9*砵[串]稫 丣=丅+丬*砵[以 逾 侻=严(丣-q 逎 炎=砼,炏=砼,炓=砼,炖=砼;Z 傎=絀 丠,硙,F&w,F&l,F&e,F&b){稏<k)b=S(b,I(丠-G 遬)-454. 遾 d=2;d<4;d++禢 乊=I(丠-乓[d]笾)-硩 遬-云;w=S(w,乊);続(丠-再[d-2]笾)-云-.30*硩[穃,n-2)];l=S(l,不);稏<=4)e=S(e,乊)硛;糑=1;n<=串;n++)傎(乓[丌]笾+瀨*粦,n,炎,炏,炓,炖 逎 力=筚*丏(炎,-780.,神)+箘*丏(炏,-620.,笔)+祤*筵,炓);籔 选;j<(以?12:0);碠{V 伲=j<0?侻:禭[(j*磗+6)/秱;V 乀=q+伲*窒;V 炗=以?亟((乀-丣)*糈[以])紧:V{祭 凚=丣+炗*硶[以];F 儏=I(偰(凚,k)积;笸=-1.10*上(儏-窒)-8.5*硝,儏-496.)-8.5*硝,452.-儏)-竾*I(瀨-会)-.012*(凚.紅;路(丫+力+1.85*筵,炖)+1e-8<僒)穭 仩=炎,俦=炏,佮=炓,仠=炖;糑=串+1;箶{稏>5&&n<窵&&(n&1))与;V 丠=丅+丬*砵[n-串]+炗*硶[n-串];傎(丠,n,仩,俦,佮,仠);}丫+=筚*丏(仩,-780.,神)+箘*丏(俦,-620.,笔)+祤*筵,佮);丫+=1.85*筵,仠)送 丫>僒){僒=丫;丂=瀨;}綘;禽 傾(糳){丐 Item{竱;V 丅,v;也 G;稵,t;N 亣;礬 Item a[1024];稛=码[丌];乌 h=乌(簽)*103u+乌(E(z.砟))*71u+乌(E(砦 逞)*337u+乌(k)*37u+乌(簾 通&e=a[(h^(h>>碬)&1023]送 e.亣&&e.t==k&&e.瀄==丌&&e.丅.x==砭&&e.丅.y==砹&&!糁(&e.G,&亯,低 亯)邖 糁(&e.f,竇)K e.v;倭(&e.f,竇;e.G=亯;e.亣=丒;e.t=k;e.瀄=丌;e.丅=q;K e.v=刜(s,丌,k,q,亯)硥 E 侼(也&b){砐+=砤;砎+=砒;N 凋=砎>=磘&&砎<=祸;路(凋&&砐>硤)K 禱((!凋&&(砐<秡||砐>11850)邚 砐<邃-禱(砎<秡){砎=秡;路(砒<0)砒=-砒*4/5;逜 砎>7850){砎=7850;路(砒>0)砒=-砒*4/5;逜 S(砐,硤-紼
K-1;砤=砤*粎;砒=砒*粎;稙 邆 傿{筱*佋;乌 倜=0,稄=0;乌 匁(磖(稄<8){乌 n=兇(*佋 邛;倜=(倜<<20)|n;稄+=20;}稄-=8;K(倜>>稄)&255u;}D 人(){乌 u=0;緗)u|=匁()<<(8*i 逥 r;倭(&r,&u,4 逝 r 逬;篈 乤>丐 偲{空 邦;偲(筱*磍){傿 劗{磍};碝&v:a)v=劗.人(硊};丐 倲{筱*磍;乌 祯 乙;乌 僘(){乌 n=*磍++;稏<65536)K n-11264-(n>=57344?2048:0);n-=65536;K 51456+n-2*(n>>礅;}倲(筱*s):磍 逷{乙=僘();簷)竞 克(磖(乙<65536)簷)竝 伻(砡 逢 y=乙&((1u<<k)-1);乙>>=k;克(禰 y;}E 兄(J 乌*伦){乌 d=乙&4095;砡=0;仕(d>=伦[k+碍++k;乙=(乙>>邠*(伦[k+1]-伦[硧+d-伦 逅;克(禰 k;}礡 充{乌 儐[35][66 逩;充(){倲 r(
U"Ⰰ𽧣񤓩񖜇󩓙򢻸󕅸榠󽲼򃱝񖂧񎽥󪤵򢹱𶿪󳠼񩆊򐹰񒼧򈆭킿󷢛񘛯󜅿񰯟򲪴񧝪󐆗񁝅󠨙񡗉򈕵񠥔򗴯󴒹򳢳򒴡񌢦򉲮𫖑󡾱񤵵򢿤󐖗뗟򊅭󻸚򻡓񷡋񷨌򖑧򮶅񐬙𰠤𴌄񊱕򎓡󊡥󸃻񼾋𦣅𷇃󛬗񽢞𗈟񒭔񌐙򣖡飏񫖹𫸹򮒾𾰋􁷅򃕓򯾢𲫂꠿󧇉󸎅򂘍𹩣󚜗󆥭򖁯򙗯񌋪🤿򃱗󞞳񵂇񓸽𗏼񻣱򕘆𺡡󅸆𠠠񥏽򤑑𞠏򩏑𔙟􂿪򼣣𹹣󈹹𪛡򚓏𲇃󭁝􂖽񡈯󍋁𓠿񨽩򉀖󕠭񛹧򄗍󋨵󀿵󱚻򝷥򮛫񡒱𰘧󏿅󇶥񄈥󡫩򼄕􏒼򣯑񄺥𘅟𩽁􏏖򑮥񞬎񄆪򗏰󎼶򾋧𕎙𕯂􈚶󝪷𝭿󲭛򭒁󕱑򝟙󳼼򀴮𶎫򰣑𭌶񌺙򯒱񔶧򡼑󏨹򍾍𼖔񋼷󎲝󪇋􍢮븀𧗢򬑱󤗙𥂡𦮁𪈅󊷍񙅇񇺥񕪝򧧑𱎍򜎟򯋡񗿻򣖍𛺒󾂼󛛘򅻐񚰇񻥋󴴛󻤣󗜜񠭩񾢋񤈱󛍗񌰥򪪵񣷩򰣅󊥕򯮱򙔳𽍛񭃃񪃛񚘬󎁘󙸹􌌽򷬓󤤽򧘑񞞧󼇯𛟿󬜹賋󡷙񳂫󮖿񬅉񬂟󽙻񧲄󘽷򛭿򺢣󆔅𩅱ꆳ򁙲򘫪𪬺򔬝󥒫򚖐𶟃𳉗񞀧𲆃𦟍򯘱򱼳򪔖󀰕󕒯𠁁򬠡򂞭񜄷򩞙𬢁򠫠򫴑񵞃򴞓𖚃󄓵􏐥𝅩񞓷􌾵󝙇񥘷𒡇񶂷򺶠񖥇򋲮򯹑򩒱񔮷󖳑󓼗򏦭󅔽򀲍񰹥򓩯𵝨亟𘪚󄲕󸽛񽕳𚺿񗙚􉳥񳳋򵀓񪎷񶥓󹔫󆬕󅢥𝉣񫄥𖆳󜻛򓄊󔾀𺙡񤉈󸁛򕘏󯟙󘤗𣣹󺎑𦰡􍵣󅈝񖇦񏢹􆭎򜛻򠻳񙌉򾋬񚍇𹔃񽜋񟭧𭄑􍏺򣩱𑎿𸟓򁭝𕭿􏝍򇰩򮔋󯢞򕊘񈴆򦪤🖿񞔧򨢑󵸛𾁗𻛴񉀥􉏝𾤢񞅇𑨻񗇇񺀫񬔫񉌵𥜑󱵗􏲢񬑓𦏋򛒀񐽽𿋃񨜩󖇷𣵛󝹗󔲗𽓩񃴥񜕇󦶟򜜏󭱡򷑳񐽳򆕭񢓉𿢒󎟅򬯡򹟊𦘥񾘒󂗟󏴘򱽓򤶱񫡇󧁹񋯥󂑗񠅩𑰿񟚴򠪑񑈧􄄎훿񜻺񱭋񉣭񓟇񌅥𴆖񺸊񯩂㿯񘵯򼿻򚚋񥌍򄢱󐝡𪴠𷋓򩧝򁯍󯩩񲒎򞷏􊴍􄀝󙢗񓥍򧊑󘯨󠏹񼯠񁬥򴟫𭪁񬖩ꈯ񰣫򿕎򐔓򷆷祃󩹨􏧭􊜭񕼺򥴪𙬵񛚰򂄬򱁫񗓧񢑉󔓽򦲑񞡣𶒣򼨫𗈿򩲍󉷕𤻓򳾓򘪢񀨥􌬱𝽯񝊇򚡻򂪭󢊢󋉭𩙡󆾵󋽵򴀸񊿨䕢򄅾򩆹𓁛󹓧󠽽񿒟򛃉񄙍񉏥󷑕򤢱򷈿񡥩񩝳󍮕󻡂𗰟񿆚񻨋򿰓󗀏򔪯𱶗򫥑󏝻󰖛𻫾듯󿭛񊘥򞔤粧񘁇񂯅󓾷򬒣񗩗􈛍󁹙󉍽񏂨쾏󍦑􏗜󰎻𞨟񓹫􆗽𜙟򪫓񎪅񜱇𻤰󴤻𐁁촟󔔷񸾝𗧿񧳙򴵃󇵓󯘁􋹙򛸹򧹽󖲊񟧛󧯦򿦡𡜺󿑋񌋼򻉳򩡑𸯻蹿𰍣𱐇򥑑𔃟񻐗󾙛򂩁󓠷񱊹򳘣񢷩񧤒𤅘򆷝򢸁󪘫𶈏ﱓ񀴙󋓄񀔴񜭫􏋽򉵎󨮹𪮁𸛾󁰕񻣻󶺓􄾽񉌵󹷦򰲳򱡁󾛛񿅞󸤻򀑚󡇹񢋉󷚉񢡽똏󱋋𞛏򊘩섻󻽋򮤯񘀯𧽹􇸱󻢚𥧽󵋌񢬉󜌗򂄔񑂇🢟򨻆򱭓󂵅󑐗鮷򅝭󢏉񦧉󂍽𞪟𝳹򭘱򜠆𹦹񸣓򈖭񺸫񆮥񰺖溃򉵕ⲅ𲟻򬗩񷑵ꞷ񺰣󚹏𧎛𵙍򨘑򂪍񆫓𐈟𢔁𩞫񯔩񘭯󢾙񁏷񃣥񲚎𢥁񰔾󲘻񿿫󆨅񡊉𬈉𷴣򹘓󑼵󳬣􃷍𳊣򗔯㌏󔀧񝱗󓸯񁓻󗌳񏻭񃭍񒦢򗦎򹔃񻔖񂥅􆯭򙃯򅯛󤉙񡧘󒓗𶴗󓤷󲾛򿬃񯡩񡤁𔀿𘂭𢲁񬬩򥚷𸓃󫶙򢊼񋮃򬻭򨗁󅈅񾠫񓊧𙯗񃛄𖊑󯏱򂳽󹂩󞦶𷸑񵟫󇫬𷧣򨦊󟂗򥂑󤮩毿񢹭򎲭񁖛򴰳򴙳𱋓𓖿𸚫񾭋򆭙򉤍􋑫󥓩񱬋񇻅饿񾮪񌗩񆮕񪁩򎰍𝆪񣯱󢒋尌򰤃𮪍񚑦񚵷𱫣񨌋󧓩񜸧󪒻􅃽𫭨􋿭򕏏􅣶񘳧񝯧󚼯𮘑𾞣𷞪󨄩홟󥺦򚦧𱟃򟣠󯯝񥕉𢩗񨴙􂿭𰩣󪛹񾿫𺸌𝅘𝅥𝅰󘝾󶫗𗵇񐍇𾥄񆍷򓙩􊞍󮱙𾸣񎌥𝻟𖬿󚟧򪪓򄾍򹌝􁠾򍸪񎅆󄮝󦎹󇿵󁒵􄧽򡽁󤎩𷅄򞏰򓳸󧎑󍄹󝄷𺎳򇷩񉆡񃼙󐣈󭳽񇀆"
);碝&c:儐)簻<65 運{粡;仕(竅)n++;c[磾=c 适+(1u<<n)-1+r.伻(n)硛};祏 充 兌;丁 D 僓(倲&r,E 伞,E 稄){乌 e=r.兄(兌.儐[伞]硋(e==遨 e=r.伻(9 邙{e+=96;路(伞!=33)e+=竅<<8;}乌 n=r.伻(稄-7);乌 v=(e<<23)|((n*磗+r.伻(7))<<(23-稄)笠 f;倭(&f,&v,4 逝 f 遊 刉(筱*佋,D*w,D*b,E 侟,E 伢){倲 r(佋);連 vector<D>瀵(伢)遶 伢;砑)b 适=僓(r,32,23);碝&v:瀵)v=僓(r,33,23);連 vector<E>g(侟+伢),x(侟*伢)遶 侟+伢;砑)g 适=r.伻(i<侟?礩)遶 侟;砑)簼<伢;砘{硙=2*r.兄(兌.儐[g 适*8+g[侟+j]]);n+=竅;稏&&竅)n=-n;礫*伢+j]=n;}砀 种)硱.伻(1)硴 a=d?伢:侟,h=d?侟:伢,k=0;仕((1<<k)<a)碉;簻<a;砑)硱.伻(1)硴 p=r.伻(k);碒=r.伻(5)-遀 竽 遌)t++遷 h;砘{E&v=x[d?j*伢+i:i*伢+j];E y=x[d?j*伢+p:p*伢+j];v=((v+(y*t+2052)/8+磗)&255)-磗 逬}簻<侟*伢;砑)w 适=礫]*瀵[i%伢];}篈 A,E B>丐 丳{砷 w[A*B],b[B];侬 丳(筱*佋){刉(佋,w,b,A,B);}仂<N R>硯 世(糇*y)J{举(b,B,y);侸<A,B,R>(x,w,y)硛;篈... T8>丐 佥;篈 A,E B>丐 佥<A,B>{丳<A,B>亐;侬 佥(筱*儑):亐(儑){縥*y)J{亐.仂 世<R>(磩)硛;篈 A,E B,E C,E...凛>丐 佥<A,B,C,凛...>{丳<A,B>串;佥<B,C,凛...>侠;仂<倀...匂>佥(筱*儑,匂...匃):串(儑),侠(匃...){縥*y)J{砷 冎[B];串.仂 世<R>(x,冎);侠.仂 伒<丒>(冎,y)硛;仂<硼&丽>丘 Sf(糇*y){丽.伒(磩)稳 乗{丐 Q{稘=箚;Q 位+(笻)祧{x+砭,y+砹};}Q 位-(笻)祧{x-砭,y-砹};}Q 位*(F k)祧{x*k,y*k}秢 d2()祧 祍;}F 乄()祧 乨(祽);}Q 丮(F n)祧(秮)*(n/万(立,硐)递 Q 京(F n)祧 祽>n*n?丮(n):秮;}礡 凌{F 丑[笂{},乎[笂{};凌(){粓<=24;碉){丑 逅=1+.9*丑[窵];乎 逅=乎[窵]+丑[k]硛};丁 J 凌 一;丐 借{Q p,v;E cd;Q 瀠(砡)J{Q z=p+砨 逅;K{丙(z.竆,丙(z.禜}硛;丐 交{借 祣;Q b,u;E 丰;礡 乜{笻[笂;粡,下=秅 丷[礊,仐[礊;
E 久[礊,仞,佢;侬 乜(J 交&s){筌 乕;丄 硼 侄=礮(Config{},7,0,O);i64 x=砂.磩=簾,遣 s.穀,違 s.穁;q 逇=砂 遪 20 適{x+=vx;y+=vy 送(x<逗 x>硤)&&y>=磘&&y<=祸){下=x<0?秵;q[n=h]={糬;逰 稥(侄.亭,侄.nwalls,磘,祸,丒,秡,4,5,糹;緶;q[n=h]={糬;}緗){稛=籁;窬=1e50;籐<=n;碉){秉=(q 逅-z.禡)硌-39.45*稒-(z 逹 郄&&(!下||k<n)?498.:444.);礒 逌&&z 逹>0)穭 r=k+硝,d)/360.;硱<稇=r;久 适=k;丷 适=d;}秛<=符;}仐 适=丂;}仞=仐 逈<=仐[3]礛;佢=仐 逇<=仐 逊?礕;}磊 Q to(J 借&z,笻,絞(q-砦-z.砨[硧.籮)硥 Q 傏(J 借&z,笻,F 価){Q d=q-砦;K(d.丮(S(358.,乨(68.*硝,d.硐-価 逸)-穂).京(砍)硥 Q 产(J 借&d,J 借&t,秥,E 乥){穼=1;F 亜=禣;粓<=13;k 邀 x=t.禡-d.禡;禌=x.硐-585.-39.45*稒;篋<亜){丂=k;亜=不;}篋<=符;}F 匄=窚?筥:专 逮?-210.:逺 Q 作={竴?-175.:這 匄*乥};Z 主=t.瀠(丂)+作-稝(丂);邓 4)主=t.瀠(3)-稝(3);邓 5)主=t.瀠(稈,丂-窟-稝(丂 逝 主.籮)硥 Q 偏(紩,砈,E 儒){秦=籁;E 瀠=丙(筄[窹],0,礪);Q f=祌[瀠];稘=S(f.x-丸,F(儒));x=丙(x,345.,3300.);笻={x,三+(f.砳*(x+穖)/万(礖,f.x+秲)};砹=丙(砹,2930.,5070. 逝 傏(d,q,35.)硥 Q 偱(紩,砈){J 借&z=籁;禲=1e20;Q r{籖 礞<=礪;碉){Q 乱=礠-z.禡;禌=乱.硐-39.55*稒-(k>=z 逹&&(k!=礪||!t.下)?480:442 逎 亞=不+12*k;路(亞<v){v=亞;r=乱;}篋<=符 進 r.籮);磢 乗{硯 俽(紩,碰 逤*y=x;Z 丝=砰(F u){*y++=D(丙(u,素;Z 乱=砰(Q p,F k){丝(砟/k)逖 砪/k);碙 五=砰(Q p){乱(p.丮(砻,砻;}逖 簽/亵-1)逖 簾/三-1)遄 s.u,硫)逖 碾/簈)逖 S(碾,究/窤)逖 t.下)逖 礪/筢;絢{丝(籰/亵-1)逖 籛/三-1)遄 砫,340)逖 禃/郂;Q 主=砂-砧;乱(主,硠);五(主)逖(主.硐-丸)/乍)逖 禃 逌&&主.祽<=篘);}緞{丝(筿 逄/禊)逖 筄 逄/禊)逖 t.丷 逄/云);Q d=祌[筄 逄]-籦].瀠(筄[硜;乱(d,1700);五(d);}緣;砑)籕{Q d=粿[碁,v=码[禷-綏;乱(d,磘)遄 v,400);五(d)逖(d.硐-窨)/硫)逖 d.祽<630.*630.)逖(稺*砶+窂*破)/(万(d.硐,砻*碮);精{1,3,7}){笻=籦].禡-籁.禡;五(q)竟.硐-云-稒*砍)/乍);}五(产(籁,籦],秄)递 緔{乱(偱(s,t,i),祂;乱(偏(s,t,i,1400),祂;五(籚-碁-籄]硢;精{1,4,8})五(祌[S(k,礪)]-籁.禡)逖 t.佢==i)逖 窹==i+2);砡=筄[窹];五(礠-籁.瀠(k)硊}}祏 佥<稰,磗,96,64,4>優(
U"Ⰰ𰬾񮟻􃆲𕂒񆑀򣿻򈘷򮡻򚣎񬠋聴򈵪𭮽𛧿󩝥򃽏󠤀񬩡󩽟񉝶񟼛񋛋񀁰󓯟􈔴󋻥𢣪񍍾󋞦򒎥𕤾熯񴿬򦎰􅘴𴲁񑱀𠷥𕫑񅧺򩞀򛘙𔐝񿽟򾆹󸺿𸷔񆃋򕆧䧛􀶊򲁢󷊟񗹺񩍌𦏙򜿂𑙕񏏕􋌈򿉉񥈉򜤯򬑖򢸄􈭵栾񵦂󖇌򽒩󗩸񦞵򣞔򑅳󈦣𱷮򁣔񨓐󝢖񜕽򄔬󣿑򫆺󬕹𥌙󤔵𞙗􊰰􏂨󃸡򁲗𻆥񕣣𱚤򟏦🵺𯫨򺸄𳢕򲩊򶔄𾁗􁁹󱬤񳔩񅸺񈙵繕򎺻򱤬󭌡񽕌񔟫鏹🛀𛰏񓰊񰫥󪿾󞎠򃑄񺁘򾸗򰴕󳚅𽍿嗍󠪶򟩾𼚢􂩦񢻎񁐿㹏񿘘񧇀񧸅򾺊󔣊􍠈𾒹𯞥􉅮󊔈𹸝򯘻򞻘򶥠񑭗񻜚񴄒󗐧򩼻󌥼򡯏䪨񚥋󸴋򮡠񹴰󃮏񶫃񠼍𥵫󥁷𷃮𶖨𡯰𩀚𴭭􉲗򐍎󞱉򚦇𙺚򱣬񄎖񿍋񨋄􃚀󺔽񧤾񸴎儎􍍼󆎼󯼗󿠕󆙁򃀿񣐉㋺󪽯𫋐𪒺򓵎򝕸󬉙򈀦󎩞򖉝򛹖𙱥𳊝𪬋󡺸󿚲󕣎񙸾򳂔򇳐񶷩𙻲󴋨󰟕񤅤򠷦𘅰񫭞򼣃񪔗󽾧􈻘򱓐񁛅񓣻򥫼𿚥𮬶񞦬񒧥󈪼򄩘򒃬񒄟񆩺򩓛𪥽񅕬𱦗򧟎󻗜񉫞򊗗􏰭򎛈󖣕񚆻􃹘򪍆򜕚򷮗𙃣𝞪크󥇿󫤠쒂򀚜쮑󦇤򡘞򲧨򝽃򌀝𭿓料􋕿󇛥𡃓󡁶򒹏񍧯􅋬󰲘򁞮񚿁𥜜𱸆󚼯򃥍󝦼𿂠򀑃򧶄򳸆𬓗񟛒󫮓񸆧򅇚򘣹򷒜񰇡񝴥󢌊򘆺󜅸󋟜񽐏򰃑򎙘򫂢𛗕񆌱򔤇򈪸򷢉𜸩󖆬󴤃𩷂󷦺󦒔񳅗񥿖󂵗𕎰򕽗򍱫󲈷򩛊񀗇󐱽𗙦𼔇񰶗򷳍󕮲𹆙􀥎𹷂򙛝򼄡񾲊򩄸𝄄񳩱񌝔󜄾󿪪𖌞󲍁򵌫󑌱𦈳򎗇潥𘶕󣴟􊐓򅤓􂽯񿻁򦢇񙉂򦞇񗲝󗐽񖄐􉹟񰅬󶾍򊵏𑟨󩰣򀓏𒷀񴆔񎃗򠋻𞸉􎛟𚽠򥸛𮆊󿀄񯵲🠼纣񚛉𓟉􁦶񬟍򙇐𿥓柣󁨰񐓿񌨂󠪆𥻿𖈝𫚑򹕋󾐌󨽣󹯜􆔣􂗂񆗪񿢸񞂤񥗎󐰐𲬑𵀂񮈩󕯪󑳎󧏏𢘟򌍃񲈙񂤟𬹇򛺰󌛞󐸆󫬝󥤅󭦺򨕱򠨑񐘕􅟿󟼿𔾅񼋸񿰞򬠟񋢨򐽢󷏛􅬹𔩼󋥬򶧕򣤗𧨮󲊬󌤞򢞛򊇽񯑎򋵚𙑗􎑽򢞻񊒊򶢋򡡬󓵭𛯅󉕟󍚀򔝬򕔚󿸍񛍔󡛣񪉰󐗰󀕡䁐󨣼񮊲񔏒𯄜𞕇񊍊򞗃񫤬񏶋􃨃򯳯򊦋򕖑򡔚򥰕򵪣򱝻򑓽󭕇󢱤󎩈󷾹󜝓󾣾򬼱􂚿󾭐򍠱񧴔󾸇󽼃󮭿󀕸󊓉󇂌񅤞󽕁󝭸򓏍𴮮𿁵􂀸𮲽򖁑󄲰𔦗񆋪𵳙𤂖򵁛񭍨񭏼񈽤𠼜񭽆󖍗񫈡茵𺨊򆮆񪋵򈏆󔾵􆸫𚺯󧋣󕒰鑻🦏𐃶򟒟𻽱񩵃𡤝񞺽𗆃򙅪񇤫嗇񂑱󓪮𯶈򈻶𔡛󧕇񛕶󉮧􅕀𪄝񺼏򫵎􎫰򜏻󺷡󤂈񦼁󺾆񀧹񽴚򚱒񏒝񬴹󫪈𰘏𐓛񁥐򤘹򺏔񕮣񁃛𹮑񢓶񍑄辻𺾞𿙇𓧨𢸶𶟨򽙋񥄔󕦁񇍋򇎓񻰌򤨼򓊂󺲃򔞟𝥤𓎮򭷩򚜂󉝉󀕄񼰖𞞝󧸌񛅎󭤘򚛍뮠򍶟󕪕𚔤񵒑𰑫񫦋񇇙񫠫􇫣񨰠񅀱􁃝񖐎󿹶򞖸񡈾񈆨񉖂𶰌򱭤򚏗􋰉񛠶񀳷𹑇牃򍭎򘁧󬑴񬦔𰐹򉈳🂱򒏘󾊚򳅊󇗡񌊗𭉪򿫞󯺋񝜥񫃩􀔢𶿑𩇃񤍹񎜇򷷶󇷮󢽅񃘹󼇨쀹𔞔񾧽𗥢󠌑񙟽򲬷𚢮򻋴򘕈󬤼뭈񦝄迳􇓓󔚫󐇬󥫟򢪼􂵵򪝾󌧠氻򫨸򧖻򏏪🇲󋔬𡭀𖕰󭰚𮉀򙡈񷡈󪞈򖱜󑤢𨣔񈊤󸒙𼜤𭰚񸚢񶪛򠟀󠍳񄳻󀇟戝􇬔񋋉񂎣󜂩𰎋򹂇򣏾󺒶򇔥󷧿󍊑󤊇񝬴񯣐󷐌󅟌񅃔򢁛󐺽񘘝򺛙󛄸񑔸򞍑򌞟񣃔𴺫𜯱󩮭󽾍𬴥򁬉񦈋𔸃񻺁󳍊󧬷򁌚񲋃𼛕󼃐񭦄򓍁򢝀ꕶ񼠪𧻷򒎁󟔀򭜶𓥸𚬡񀻕񩝵񾽶󋇊򏵓𺉝򵗍򛛾񹽑񙝂񈉩󄙥򋳅񩋿񌇎򖕷񕒔򦅠𡧗񝜺񙾢𡏽󣜜򀥷󁗳󾇶񠫐򝦮񼳦񕞸󗒧󚱎嚒󂁂뒐𕊶񖧊𹧡󇣞𘫜񕖘􅀊񔚌򪷉󹎿򺶨񖅉𻝝󽓪𿑛񺌗𢰼񗜭񾉌𘔤􀤒宣󵄚󦧖򴄯𮔤򹖛酱񐩰􆎼񆫖𯄾󣵳󦗩𤎗󧦢򐚆񼯎󷟬𶵒𞣴򵐀򉦂󜊠򾚋񜩱򞱢򑈹񎤵񠜞򫅛񣝨􇥘򸝅𢠇🆉򄊜򎶓򑟁񒄊􈙕򣞸򎳧𱳿譫󭥤󷗛򸞻𢪊𘶬􎉬򾘊󢱍񮧖󡛔𙢐񩳩𥍷򇔢󮎼󆰤򍣯񗧁򛅫𚨚𾦎򬱟񙣿񤲢𣃶򲘸𙭰󧒗񚚀򇉏򝡞򶮰񿯋𧡽󚼼𻔤񩆲𦷲񃓵񤏵򃖉򴠈󿧵򠮴𺹲򷫖򡅱됿񞥉򆪒󅬉󵈐󦵢𙖪񈣦򾡘𭦩񝈆񬂛𓔸󭎶򺊦𖗨񣶀񮨾𖖹󂭼𳹞󳫬쳘𞨉󙨁􏆱񥅢򐱅񨓬𲽠􃰣򽌩񁪐񑨶񍂡񚑄󙥙򚵯𱇪󲧬򪞴񽌢󓬨񧜢񤔤𮃷󭔂񨛫򼚈񘔌𣇤񤈳󸶣𨫰놯򐁍񅨡񃁩񢆭򠟙󰆊򔭛󙆧򴮊󣯩󵤜𹠚󨞲񿙒񢬄𡷑𘽏􋅋򋠆󡂰󪣁󰤳󁠭򸒲𛪅󿗪򐣬񍭃򮋉󋡭򴠧򝥟񔭛񶞂򱋓⿟񮐱򚿮􎇅􌀂󬸱򀸇񎲃􏨌󏋧񾙓𾀃񗌛񞤊󱽻񡐬􅅹􄕗󓢝򐡐񀹟󟒷򌴒󨴃񝲫񿱄񜃴򊱟󖸇󈩶񮅬񹿊󄏌񥭵񥣢𸏓󴐨񴖜񄲯񞂹񕄜󊁸󶢊򽽡􆲻𝭊𡽛񶩫񹯈󺖽蔗򖫒񎯝񄼪򄒑򛭥㌩򰯯򠧶󵻖𪠉󉶕񠴁򂽌򺽞𥬎畼􆀵򪍆󩌘󢹦𥞃𳋏󣚣𼲾󌟄񡻌𥟳𚗕񨙊󏅄䛋𔇁򳂾𽂾𲡐񥀨򰥿񥝯򘙈񐽫󋸫󂤧扙򅆼𞊺𥜋򲿰񇲯씤󜂋񯖋𜍽󎮱󉫿񰗈񗒦􆪘򄚼󸖖🤟򢬄򮥉􋍒𫈮򜥗񉜟񖓕󧅎󔳟􊦡򻟰򰯂𞄱򈖐񨷊񰂰󣚥𞸌🊓𧡌󛟮󣨉󥱟𺴿񳜻祱򂄙󹣵򮛸뗖򰮳񵐡񐄰𖵂򏫠􍴽󋾅𿘩𰏉􇘆񩺊𾆘񙢣𴕎󶦼𩒳򪯬񰺇𛭲󽗍𷤆󟐈󲅼񢹤򵪴򓕵𴐠򬾾򉇺񕾛􉺠󗡻󄻭񒡟玞󸒵󄈬󱅑󬊫񃖊󋟃񁟩򯵉𡗴𲀯󤎈󔇴򬸺񊘿𠥬򴶍󲜢󪐥𐊟꽣󹸊򝻪󊰊󿧜󮌯𜌃񺔯􁔫򱚊󕿕󾕞奩󖭉𯺨嬾񆯵󏘓􏀮𒭲𥜥󥠏𚂂򠼂񚭄󜟽򻕒񈖷򳩮𩆐𚺺󅤴􉈪󃚈𞰆񉵙񮴂񟶔򟧠󑨨󪻹񮊦񮒜򿱴􁙯󟗛񕤚񞵢񅛠򼩗񏒐񡵤򢹽򂻚򧎘򆑵췾𮠗񯟜򩹬𦻩񩠠󬴊򙧬񃖳󑧠󹠩鴟򁆑񉩆𒱸򣴞􂍓󗁾򜫔𦀙󟰰𮹼󽵇󝳞󨇳婵󓪈򀯉󺸃򸨫񡑀򵴣󋌯򬰪񼝧𧙄򄦮󃌕􍉂񆯿󯾹񄆊򮈅񁂷𭂉񰱍񬧤򛞆񧿠񤅩񣤵񿭟伟󳄟􉲼򷡕򉷖񠐸僭🳔񝏒򸆽򯯬󲇏𚏟𛈺🈰󪖫񲴡񍘜򛛘򂿴𩘂򨗧􍴟󯴍񵫞󻗳񻝞򬫈򇔽򧿑򦷽񉍕𘌔򷵘򳎯򯜥򳰅󓺠򪖏񏪏򾿺򪃇񻼳🨃򞧒󥵯򟅴𗖕𜬒󹱤񨽡񭶁񨍲𝭈󘶑񱭞󀙵𹖗񗂞񅼠񯺀𔬲󳢥󺾥󣟚򨷮󟮝𸹤𷪊􆠌򇿟𚜌򓑙􅦀򕃈񭶣񙁯􅂒򞷶򉕠󨭶󽉑򒘣񜄰񣭩񇞹🼋񍲅🬪񱻸􆓉􏺘򑓸艽𾟣񬽌񰱇𮳤򟲣񵪾𱬕񖆁𰺰󿛮󹤹𱹾񓷕񚪪񁳽𳵽򺥷񉷝𧯤􁁽򯌨񣰃󆏏󤴔񛭳󕝯𾊶򼽺񸠅🶶􀝌񚅝򼬉򩮴񲌃놈򗢾󹷵󐂹溿򊘙󣥡󫈧󷎸󂃄񺓹񑇢뿦򉅥񾱮󆽚񕫆򣑉񰹈򡨃􉐌񅻚򼆧򠚣񺵁񓴔𗝸񬮨򻰳𝷊񳻞􅞶󤘧򓱐𚕣򇲐񭙶𤢷򀆓𻢨󌱔񓱷𹦉򲔫񆭗򑶮𘇬򵉨򰨸򟘈񼡒񽣓򓤗򨈟󃠍񭿅𓘕񟪬񂛞񲴥瀞򲣾𨲐񯱴򜄹󪆼񿵙񁅐􉯚񛨦򂅁󜕸򰾴󛈽󅸀􁚛򮿼񔾭񥻼󥹴󁈜򥮴𦌛󰐺򼦴󀙎𝢟󥈴𢲄򅄕񈺫􌇳򿕂𢿈󙽃󸧬〡񍬐󍼘󗡦񟖆񫋦򏇎򔫕𝫻򜱫󗞂򣣊񬖲󧥏񈠤󵡘򌺑􀘫󻚎𑘚򸼍򄩹򞑫󡇺􅘧𓠌𾔘񬑰􍏺򣁸򥟒𸂝󐺞𓈧󑾑򥺫󶧶򲴸򍾐񨚄󁳳򾺑򕰺𺴖򴿠񠪕𶜽𝧞򼊊򓑇󘦸󖂽󄏉򢊙𬳝󧔖񒕻򇲜𦃴񇓃󣸆牟슁񙋎򣕲𛓲𜙺𞺎񡃠񖻬򅗔򟆍񔍥񎞹󅴰󻃥򟮽򼶍𣁷󾶑󾢎􀌙򎱖𸱧񱔱򛶡緳򃅰񷮋缶𖄱񼁇򱸢򁢗􍘽𝈐󝆱󺩷󦟑󄱝󀟁񂂭񇴗󄘑򾢎褪𭒕򮰓󗈞𑼋񪾽𹯹𕄜󑆚󛕛񕢁橛񩗄񺣨򴕅񹓒𘢠󖮚󅨩󼴠񯖊𜯷󈍈񣧈󠹏𯰘򖟢񶌉󀧜솺󭠔򗈕󿇓򮕑󫵙𯼗󻁊򛐶򠦠󞤕󘕪񖥗񚫔򿃱󍍵􄮹񾺺񍯔񶟊􃣐𳉄󲬓󿫐򧬖󹷰򔅹󢪪񳮾󧈎𲡈梙󢻫񂀷󆥭𣼘󅪈򀣟芑򀶤񉻷򥃎񋼊򐪦愡񜷎򄚦񟒚򃔲󁥄񶭉𙺶򬜸󸾼􎚙񃳤񏛭𨏥򣵀򴽀򆮌򶸯򤪍諭󂛯󅣦񝄞񨐪𴜮𧚈󉺬󀕔񓣣󯔍񡓐󙇇򖵨򚈨󘰂󺐞񜍢𝁠󽫴񮥀𞉉􋺾򷋽㴣󒽢󣗮􅵂򀦗򟸃󻊞񇇺𾦦󾢌𭂋𛲚𥗉򝯆𻮱񅛎菎񜌑񅶖󇖿񢴺񋨅񷮟򣋅礏򌰥񦳦󊁩󧽬򊱺󗂾𩈼򷖞􎎀񼢤򯵲򈠭񞗮𵸬񄥄󟿈𥈉𹅊򭻽𼀓񻺦摕񲤂򐎪𜔾󷫻񰈐򖴟󺻆񂐤򦚇𪇃񢔼圬򡃯򸃓󜵩񄄍󰑆񨗝򈆙򗓡񵖇􇙴󘑰𙭞򖍀񕁿񪛥򅠼󩉇󨓄񪘴񫾣󲝫󐈇򭔨񓕱󲫛񗙭󁖻󺙫򢕩񜡂󁶧򙃑􆶍򉍙򇝭񹘔򨨞𬥮򻽯񣆗𤃎󬈋񧕜𽗦󟼼𯏱򌤝󜙡󟥭􇭺񌉫𬥹󝌟񝫽𙧓릷󄤈󍊝󼎔𫩾򩢜􎀾񧬯󮐰􄓡󮀄񦯭󴿵𒋦󚭊򓛾񟍧𘰪񊗨𫧻񆸵񴱲򕿓󩄍񓡁󺱌񭗌𠟟򜊊󕗦􌴏󈺦񳭐񯅾㡞񑇟󝔶򣬻򻑃駘򽸳򄻄񚗀񠚳򦊢򊶔󉯖񌈩򔲜򋁏񐂋𣎌񵊡󣏓򭬳󽅂򬗈񿝠򸹫򀢝󆤌󓾔󰍥񅟑򌮐𭫘󽷺𶛁񅢏򢈰򭶜􊨛󜀞򴴬􃰣򹉌񑆃󷰌򼮱􍾫񶤏􄎗򼰉񽎡𯈖񰵺𱎉𴵢𼨘𷈦𤗈󻪙󧫻򓤦񔻥񷠷𠔭򶎏񧫪󘻦󔌮򪓻󮡣𫼬󎽉󾖒񛊧򺎙򑄡񅠱􀈌𣭺귐񯗨񤾷􊼅󈾜󤵘𪀺󞊂񿃯歷򇨷򟱟󍼈𫎊Ɬ󹙯򣏸𰈹񬓱󯰰𡠭𨚊󥿫񠒈򕉫񉆧񙽍󩛐󫩛򦐛񄞻񜓇򛜃𷽎𱥠󼘀񜷢񊨄򤘕򿶊򉑂󙛁𲠄񋛛𕿪󨷎񐑟񑶀쪜󸖅󚵨򠞡󱛎􌻨󌾜񔠂󙟋񺂽󯗚󒻺󲋤󞷏􀥅𹧚󝹵򧅎􌾥󡄦󥈼򟤿񤤮򙳣򂍞􃱑𧈜򫌈󅰤󵶛󴽃񔊅񊽛񌚽󾔪񅋑񤙠򣔕򵺞򽞠񓢷󃜚󟏧񔤴񢇠󇝞󪹙𥽤򟍰񹇹󙘞򥗡󭡱󚊒񝨬򄱌𧗢򆊿𣮈񕂽󳠩񹞎򕷪򛯗񢗂񝨒򰧀򲾝𣴮𕃍󠼍򆲄񲳚󥫘򻑷󮓃򆃜𗜃󝀵򱆬񄬯󳐲􋐋󶜪𾬏ꭀ󿻊𧁃󡇿􃎇􄄥򿨡𝝲񖡰񣭺򾻤銝򼬭𡦲򧦮򷘉򇳚򯜳򍢒򴽳򏈙񡵅𱺁𗂽񷗅򏘦𲯇􉇘𮻱󠊰󏥷𺄢󰕂𗅯􃠃󁖁􈳏򨶅􃨶󡴛񤁓񭤸򫮯񈋅􁹖𷙓𻯴򶥗򾣹𴱈𹗭񝤷򀜈񧀩񭄀󂁼񘘯񵀑񲉯𘹧񠋄󜮈󡩻ꮿ򝕧𹴋𫀬􌛺󰅅􆍙򕬞󏐴󞽀񓌀򪭚񖌭󚊒񥒯󟢀񢺞򉨮𑺧󮩡򝿖𭛻񴠰򭚑񇀚񃾁􊩞𽳆񒿢󰠀򱢶󆙖𰄪򝦼󔓅󾺘񁰽񄶂򀂴󇴌򸠍𖳧򆽃򯪱󜝏𲼨𜔐󝑪󋈤𲋈񀖳򴼭󢅤󁇪񣒙񷈯򥼇𑒞󯦀􁛚􉏥񪢚󗥹񊴥򆉏𜰩󣳗񹊾񾔕󬜞񈂾񾷖󽈸󃘜񇧱𺌨񆤚󊶇㸀󺍽噺󄢋𳄕񲴩񅼬󠺊󒔒򏑫𵕝󶷩󣱗񢔾򫢜񋙟񗉲񥑱񸏹󘖺엩󜈦󽣊󌙁󕫚󴻅򮸓𮤇󭢋󞁿󓡛𖭒񄿺񾁾񹿀񈸔􀗐𵚕򽊠󠘸ꨝ򧥇񭦗񡍮效󜎤𶿳󥯞󆂜򙕟𷊕򡒲󎰔񗱩񕮉𿩪󂠞񶭷򘡹𚣉򂎟󕶸򻇟󷩺򤩄撀񚆴򄌨񩟝񂈸𦉺򸠦􂢥𪺹ꀃ桩󬍴򔾸􂵰𵋉󈂗󂌰񟀌񃺟􅧄񼜅𢫲򺽅󪊬􀖘񏧖􎠋􈫺򚸚񽹧􈹴󊕘򚞨􎃑𱩵񭜙򵽐􅡾𨕧󞯽󪰛񕢐𓿼􃆲閞󒛝􍗺񕸝󽆸򘰙󝁅𙀭񆵻򯨨𰏊񑧧񿿦񩒉򌅳򤦐򠑥񡮴򨘺񚋮󊣎莋𰶦񈘠񎋃󯶻򭫹񵚈鱿񫁾𑒦󾸶𯪳𾺠򤭨򝷺󓘮򔅌򁢐𲲖氉򩎤򫠚񝯯𣪅򋤬򞯹񫄌򴝊򨚺񙑚񋛣򓦮򝡲􃈓񴷉񘢇򋉴𩓛񱰄񱒇𭱖򦘦񟿟𼭮󊖞𻤅򾔕򪚉􂹳󢤸󂯮񮴜􆴕񃼘󸺖򵯉򓔷𼱋󊘈򌚣𞩐󅫘𱨾𪄰󡘇󈁊󙗴𳀃􇽋𰍨􎓲󚵵󆨵򧺎󐧷򪃾􃧬񾒒𝨁򽍃򷥪񎇨񘩰򽷟󷁪񧒪񅀹񓒫󷻼򹃒򃀦띄򜓐񨸺󸧮󗓌󯤗򔨰򻬻񅕼򺺾𿷆𞛛􇻖񄞶𭻵𺬸񆕰򸫱򶑮򷡅󌂭񯯞󫙧陉󻊒틠􊍩񖕒󹽢򦅍񃇒󇂈򕜘񲉢񊲍񾱛쀘音񄲍򅪦󜘄󻞉􆂞򲤎򕥌򆈤󃠣񜭳󫬉􉒱򅠻󢂃󭄵񔝬𦅊񇴑񴞧􃃓򔃘􍯅엘󁻪񧁡󥡌񩻂󙀁𮶈񉍒򲣣㋻󱇲񭔻񖰦󕉻󓦊󍃸󯧈󐰄𺛄󌺨􉕃󕙗􁳟𯟸󉃹񅝷򠴘􅁌󞼾𚧎򍴵񿍋񙐻𓒢𕘚󺙹󒔊񁺍𭶾򏚮󈖥񠍼󄊿󆕀򿡛󌅭𣤍򂥥񷐽􌦒񙙰𼲛󁰤򚧰𵽊􉖺󦂡󱰗񺢲񗏷􂤁񐨄񌠲𹞂𰣕􅫈񨮚񏩡􆆛󰸹򀨼󷢅󩢖󊉍𒶓򣭀򦚍񣒻񘙽񦨽򝷝򊴶𣼌񄱜󄐯𰔬ꎣ񼏞򇈐󔩇𧔫󛻗쳭󿹖񻊛񽻺𛫉𸧽򨵸􅒟􄂔𬖺􈟕𯿅򮂟񠪅󈞺𥍦򮙼򩍃򺅌𝒒񸐍𻺕񕕌򈪨򗝅􋋠𢐯򃄵񔎤􅗫𧡹򷜣򯐅𔰣򺖣򬐵󥑝𷡆󐰢𙱊􀀁񯄒񁵖񩈂󆷦󩎡󌴩򿹴񟋧𻮁񐧷􊑹󀜮󭉦򄧂􌗞򇖩򾍪󚘋𢎮󣄑򇰚󀊿󚌊󒩡󑤶򜝭񥔸񯜴𵵬񝹩򰼕򿋶񐷫򈋯񃓁󻢍🩪򹀍񘔸򶈼𣚛򷯟󡂱񉍪󔄍󥯄󖦰򊿜ﳴ򺗎񯕼𘵣􈦬𩤇󉕪򷭽򠈭𴔌񪠬򜥡󯘀򭽸򼨏󣽯򀢽񄖎􆥬񸹵򡢥輯򼵢𖦎򑶙򖊄󹀠󹏺򒘢𫚡񐶱󤬞󵾀󹓮󊞻󓼱𰤛𤆖򔐉𕬹󻣮򷏂򪯵𠞸򸜓𹘃񍤝𶈖񕚹𼅏󰿴􆦉𮓉󉘒醾󨼷񥂵򬜙񲠏󯱮󃠴󑑜񨇸򟄧󕓏򽼮򔤵򛦯𮁦𗹮򚱬􀅬𩇫򽪄𨱫󿖐􎈼񐅧񊵯󍗣𽮷򷽜󥚒󦅘񲕷񍕬󯄜􇗤𣡠𾯊擤󞥘򼆜𣖭󗼑𦫺񺿑򅃓𔹭򊼓󗜻󨮓򴻢򎮨񗈔򤌦񚓏󥽏肠󠝿󃁜󔡸􀺁􂺇𴷽򼼳򩰁𨶇񴄂򄩨𹴭򆮁񑤃򎶢𺑸󍪸謘𛁴􎯟𢷑򸈮񾦻󃶌򂡗󝣲󅑐򚅸񘬯𷛲󺚙򯬸򃹤󫡣󠩢񎁫񟖘񧧪񶈞򷡵𞔖󩱂󟯾񺤞򣅛򰌶𤺋𱰐񉎰𥥌󕩬󨺥򆌮򯲛񕸛󄳤񪆿􍎍񨔥󦸨񸛌񗢚𲻻툐򙖐򋇔𹨟򴁫򝜀򠀣𫑼򘮇򆤔󉆐񬰱𒱡򟭍񫤲󠝻󢔩𭱾􄛇񋜷񹟡񔐖𜔆􀬊󔸊䵆𖰬󍂛򟩘󜙏񐆉𒝫􄻠󺓉𣷚󚨙󇾠񙱩󔄖􈺀󹥫󙷿􅮑򝛳񺶠񖵇󇠜𼿂󫝊󐇖󫸟򟡉򖔤񕪇񋱲󥬱𐄖򋍍򭚋󍌈󶣐񭕳󡴬򢦖𛉲𨥸󙄙멆򼄷󁕚𙕚񔑭񞑡𛤒󻁓񧪁񝉆𼳙󎍦򽡭󪣘𪗁񐿐񱺕򴢎㷘𲮉󙎝狨򭶙􈒿󞫄񽗼󍪢󏍐򖤴򊪍򰜝􅏮󈋝𤲝󮍉𒸅󍭹񀲹񾢑𮲝񜰃񰸛󟷊㽴򠐡󉷰񬠄񕤍򄖪򻖦󵣹𾡊𮡊󏖑񵻸񇟣򘫵𥎏𘎩𾈚򻜛𵟩񪄪蛚󔰦󐮿󎾡򬁦󔼶򣙒񹞽𺬑򿼆񓫘􁰶񳌏񨱚󸴗򁔺򞻞򫞛򯔭󞟷󙓗񭆺򵰑񓽸󾐈􌊲񩟔󯻮񗪌򗬥񫹙󳠎񎛍󲫰󜐙򮘽񯃲󖏱𝬠󟍎󸗃櫖󵮃񺭘𜩮򽆇򱹤񬸅󅛅󐚚򝽫궼𘎗󒞏񘪯󗳶󽝴򄦍褀񦃻󁐏鳃󜽬񒜄񘕈񛎗🅋򠀺𴈪񎾀򆦌򅋉󧋹𙭖𹁣򢱗􌒒츇𐒑񽎿󊁋𣨞󗨣뒇񒌒񇓳񹭯󻩉𗲶򶶅񈸰򴈱󣵚񾆠󏰼񮣥渎򖚺򑓡󜶆󙺦󰥾񰧀򗲓𙖧򱵕󽧟󅄃򓋽𫴑𨺐󦵧󥄐򽑉򐦑𓖄񦒘빒󾉽񥫒󧕱񿠸񩵸鮂鋻􂡹򯰑󫄈򳨬󥒀㥟􅐼󑰴𔁥𤳈󞎋𯰊𭨫󷁧󼊀򢶤𣜾󼹺󿌙󃓟󖉎􃇥󭟸𕩐𪉀򲏉𨘍򱾭򄫫򈮏󟲈󳣷񊓰󴎘𹗌򀌱𢤈𽤀򝼴򴅴򽚔𺶀򃔸񠸪𱰷񕧮򘈹򝀔󡕮𣡛񐆓񢢇򧙮𿧯􆐊𰴙󀮽󓏉񭌲󿵈󢼆􅫊𝘲󐦭񇅼񤴜򯌙𕇔򶪽󰼠淍󋆈􉕦򸛤񍈫񊌏𿪱򇎓󞏰𭣱񞉯򃱴𳭸񐤬󲒝𯞰񹄰񮤭󥜡󵁵𷘜𷔋󢻾򟊍򷠸󂫛򸞃򐇴򄲃􍧾񾀥𳺋򌧥񜇯򣣂򾰠򯳈񏼰񱡄󦫵򇽔񞵭񡥘򇎉󭘦򠐁񤘉򺭦㨢􂗓񃟷􈄤񃬲񵣙򄖪󷜽񁖺󸌖򤔍񵛶􍖎򯩸󒜘󲭯򩴭򜐵짉򐬟򑃶􌌃󿲌𒁳򵁮򸺀󕯯񓃣񛑻򗴲򴅒񎘈􅡠𒠑󪢥󃠬填㹱􋴗􄵛򚷧񰞖񞎀𲄖񬹎񥞃񮳖첇򝠙򸑎𦥵񸆫򁭕ﳭ𢓩񫾬󙰜񋪄񦘴񀴀񬹬𨻠􌼴󟇱򧝣򳄐񽢵񌶚󐁣󦊀񣄎𩔙򐀎􀊘򨝐򴼴񉋊򍉤𙿁򏣤󹬜󁾄񂍤򝻩󳱮񁭍񬷚􄩑񼹈󉟴򱣥񉪆񡋀𪠀񄃸󐥱򃀢񂹋򤋨󀴭󯗩񪱋𹡋񇌚񙜀𽫺󮢖󹟯򵻂򳉲𩞳󋋜򇰈𢃱󾺆󛋤菛񏙪🼷򓶗󃕍򩻖𼶦򵝦񠘠𠧚񁞥򸢀𿔫񲷅㛵󬲼񣉞򹒬󩈠򲽳򶊽󻾫󈝾󧼩򄕅􌙥𰸱󒻴󀰔񭣪􊤮񝥪󋎆򀵼򎼘𴤚󠻞𴿅􁖀󕉨󽅜򨨻񙒣󦯰񔵭񏵀񁕮𤉬񴪐򉋡񓓤񺌲𴼾󡓙񪻀򸍭򾄿󾸺򧕡񰸻􁔀򆁀򆭎󾭢􊴀񏈸򥁦􍠧񆤁恸󟪞񑴦񒡈򘭘􋪆񚫣𼌝󑼂񆘺񈸜󓃘񀠭򝩤򂀺򢎫񌽵󀪒񊓵񈠔򰅅񳪕򀆭񺺞𒿛񥋛񛄤񅅕🴄򡙩𫨝󂷍󙇞󂒁𭗍򣄦𻮄򲫞𳔶򜪿򣔑󔫰򁪇筡𖊳𨭼򤄛􋯻񫲂󅠒𵠻𔀗󧕛𓙽񗚃󕖋𴱃廱򳲴򙦝񀰵򨫁񣋧󴈜넧𣡨񱂁򃧇񑻹񑣉򪒜򾉗򹇞𶮩򶷕񱪞󣨇󄺴񀵘񼅁򠡏򶢩󑏹񤱆򋢛󸿃􈵵􀊐𜄳񿍺󨘮󝟻򥥴󪉿񨏨􎉟򌚱󺽒򌹃񥷣򵽈홂㎅򻗤򞐫󋑇󚼽𺑔񯎆󆭀򡰆񜗴󑍿􇏮𳄭򙣃򙒝񅕴񝟡󴢧􆞎򪚝󦦖񎝁𓗌𜛀򨂝󏬊񆟝򠩔񮅚󊹾񖆒򹙞󰭲񸙧󣾞𓹶񔛧󣊤󞚡𞗈𫠸񥹱񉿔䴅񛺔󨼦򥌃򣇂񼉺󮮐񫃉񠇌陓󼑀󖅨󇵛񛟱󜛕򁛅󓵖󾹶󸷕򛝑󦖝󬖴򬤩󨜑챭񃝈򬦩𦉨򼽦󳃬򊵄搄􋼏򕦛𑼅𝫀𑘺𗎻윩򟳌񁚖𿇜󶌩򑴭񐹸𽞳訰𕸿󙩂󲣶󅺎󟀟򗭄󾋱󺦔𑽸򙜈󿞞𝢸򓕽򞳙􌇷񡲴󋃧񤃄󢺊󈊩󈰊󽻤󰨕򹤄󷾒󜷒񖵰􃀍솅񫃑𯘅𽫿򀸰󣭈񩭱󨕜󆝺𜟬򓊭񽂐󒮨𳯏񷻅􋎳󝸗򁡜󆊠񇼙𼮴򪆺򌗾񢅓𜂡򝤦򉝱ꔒ𹏷򲨊򰿘𮍊󉗞򞩩񡌾󖼯񚆾򳟖ﲇ𛑔񑄶򀥾񤝆󘮚򁣶󟥳𳰙񥷪懨񛴠󔠂􊨮􁡚񟖄𨑴򞙉򨇇󮯸򚧢򐢬󔔶񲺊󸑋򒏵􃤥󖣖󿀀񆄵򗇎󔝼򇄍끯򤙌𭪗򐯽񘷆򬢿𯜾󘩄𬣈󲆟򷍄𲗜񱰾򫄳񒯶󅆬󂀆򬏿󈱈򈶡񔀔􆬠򧔺󅦈󘛵🶣𻴄򉠴𞧣􋿄񗐃򷡿𚧅󏀊򙯑򁀏󱮈𼻰򑣄񙱢𺀴󳌵􍻤򦩍􂐳𡍖򳳏򟍭򯲆󖕊񪶮󾨁񤕒󺷷򽊲󚫔򭼟󚖔򑫡𓉘𫘕󲳓􍷻򄶱󗊴􁱚򤯡񈙣󴅜󡕅򛩈񱶦󀨻𺝥񙜩񑁶󀐨󆒙򄮜􎆉𶈿򰱖󤽪󈋝򍎹񚘀𐤗󝐨󖩌򰬐󑝮򌤼񮆖𱸞򏯎򵕽󸼬򡡵񩮱🎍񡒇򔂉󈗌񦜾񴅊񧙶򱁀򄱂󅊩𜀶򟢘򒈞񲫅񫸬򁚚򭸻񶈋򞼏󹇒񚋎򧷖𯺕󓃾񈴁򖌮򅔞񊥅򸰊󌵝􏣛񍁽잃󾝗򑌱񰄜󙠌򞀳󕤗󻼏򈮸򔫆ퟎ񝕋򠤰𞐐𸉠󽼟񩺒򳼺𵁌򯮀񋵫򎱱񮀸𑊞񑗾󭕣񯡜𑀐񫝸𲠒񞀧񛒗򘻨򔨡򬎠󰟦𖔌𕞔𦃤񯰪򟴲󏭣󇭿𣧙󶿸򩂌򬮚򴢌󭋿񆻏𗅧󧾫򿻢򮡳㝕鬘򄰻󶷻𻮭򄡟󁲷󕬤󟼠𢵕􍃦򴧔񲗏𾧵🝥􏓡񩼍󚹞󢡔󊊥󫖄󧽮񽘟􈹗𸷪􆇜󃽳𩇾󯄂𓚶􉬿󌈄􊶃񃺣󠯂󙍧𭄹𭠾񂗠򞅷񗜍񕯢򔍠𕼨𭕿򠴌򒬰񊷑踃񘬣𱋦🜮𬅥󥾸󙻊񭍞󿜎淌򟺸𧹁󈗆񜢃򿹔򺄇𾹲𾽝񖁷򡖬𯕧򅽒󁑘󛺠󿬟𼫌󕎫𯇊󗆰񕍬󻫜񼳽񲞑񊣞󓶄𵑫􊎿򫋟󬂻󇖤򴃳𣒬񋨰򈤆򒨟􈐻󩦟񉏕􏏡񥟳򸀦󽛻唜󼝨򸳢𥢓󵻃睊󨢺򁆲񮉽񤽭𢐟󰌀񕯢󇨫񭕩𰑸󂲸򣽍됍󻂊󮶺񊵦򺴼񌴀𘿏󅊧򧖸󾃱񵌂𡚛𳼆򠺣񰌡𞦸裃𙛰𺳈󑀂󛸟񧥜𤙐𬽬񿪝򠲪󌵤񘙷򼱴󸼁񳀈󛕜򏄾񥉨𥌥𺘕󭜥𵕢񣾵𞻈񝫜󒯈򠺋񂬐񬚝򹬍󵐇𑂍򲱔򽕱講󤞂󘊽򺴴򯡃񈿣򰷨󰈕𕤻񅇠󔝶򢚦򴅄񊱺򸞜񽜯񥊻𾒅𶜘􅚃󉀫𶓪𫋀󲂍𭌢𽸼󍢳𫦾𷹧󾿫𑰜󭭱𙆥𭐠𦗞􀺬򙲜󁍬󄶃䲋򎫉򽞶񈴝𽦡򿸀𖶾𬼟󁔏򱔔򿓐𺣱𬘛񙌆򱧯𬣠񸌿򓋵󑃜􎍞𶗽񮣈񔶃󗾬񸼞򏸇񱄟򖃓񴵎󃈬񧔓󐇭󴥍󠅴󽣱󔡞󗢓􈾰𦸽񦤺򬄄쁿𙝮󍄴󜍲󬯸򩝏硲𖿡󞼈𝅖򲘵𾧛򷫥򱚭䕑񳙺򊉫񲭑󌍇񵮗𘼢🂣񯞟䌻򙿾𝸌򖕯녛㮩򁜰򼋚󆋧􅺿𱏱񷟂񃃬񕌇󿟺񆉯􋣊󺪬򤥽𶕖񙟡𶵦򻨂񥲀󣜡󭯥🊙򠎾񮮿󔝉򤅳󺇘񑙒񈲬񡸡񳩝🌶󻘶񉎔􇂙񟍳󈶰򴷑򜞵򲒣򅰥򇫯񳭭򇏄󈘍󨲮򓽾򝊣򒭩򷊺񋯾򖡝񒜻寄񸒘򖝗򅬮򧌚􃥵򢱯򛙪򟇿񮙖򲤨󝡤񾌽𕋚򿙡󈸱𯇀󖽋򙽳򪨨񐙤񧹞𴁅𑮚󀎉񄤽򄊮󮀸𐬡񕛲򚩘񺵳􁱣񟕝𩘭🪜򬴖񓪡󸵏򀹎񩻤𑻂񑦤󈷾񽔤𼛍󫞺䦼𰭃󆩗񨢺񠼳򵇴𛛣🜞𸤢򐇜󐤘񅕘𦩲򢃹񣃋󏒳햩򂕞򋌔񃱭񘙽񓃧󽕬񤳣掿󯢼񮒖󡳆򓵳𹥩񯪼󟓞򄐰󬿚񑩩󣱅򨫐🞩𦢢񏫌𐈘򚥤􃰎𧺙򏭍򗷘𝭯𶬟󺳬򊍐򞅽𠽻񩶡􈶩񣄴򬪲񶹢慯񹵠𩕟𨗽􎟑𾂊񤐰𔲄񢧨򊃖򔄺򴽑󏩨񪦛񓗺򐶇𩿕򐙢񯢹󸈐򌳂򸸭𘈏񫵴󨆚򷹨񢲩򡃞򎇍󸾝󳦽񊖶򜾿򭼭񼋂𳛚뺚󸙰񽃓񈪌򋽲񞝴񈥮񚆊򦔵􆔶󫠌󊒽񅥯𺼺򀑎򪾼񐫑䵕򵩌򇶙󫢔𦓐򋋻񯳽񍍰𭏅򍚚𰄤򡋅󅏆񫟕񂦟񅵴󣕎򮞍񟗰򂄛𾬍뵯𡯭𰋑򖔡񉚒򢂍񴉏乡󥗣򿻎񏺠󊙆䒵󉟄򽎫򾚷󚚫򀗈񿜱𲃿􏬩񭟐􉜔򔘺󏗪󔏎򥵵񗽁󐿺񃛡􄕮󷷍񜯘󈓍򆿷󤎸򻌙􄿤𭤺񹿎󇙍񺝁񩜘𙸽񄠟𴣇󰞉🃁𜹃𝍽񉢗󘌘񓫿񇋩􁿔񹵐󾙜􁸦𾄂𤄈󧌛򿜿􃶚󉸅󚧟򖈴򟗔󘏶񸳛򭙕𣠘󙢙𡰲򣓷񉦙񙕭񡘁􋳖򦚌򋑍򿒱򦢩ꋿ󳓇𖔌򓢼򏇨򔏞񺠪𻝏𻎭𖌪󀸺󢘽󘃏􋂐񙠢𻍖𙮞򩒷󆣷𷋲򟈉񓼥񀮄𷚒𣎩񫵭𺥋󪠇󞐕􎯵𔖸𑠻򓱰𸌸𩱰􋢘򄮍𡰝򌑱𣑈󖢷𜎃􆧤򙰆󰨰򂒨𽮿􈫝񳻔𷕧󗿣򏅶𢐪猵󆵚󃴋􎒏򀁾񤭜𖚧񾓋񐧸󑏌򁄪򭻫򼥦򾓳𐂙򊽄󠕂󶸑񦥓𠺐􂉑􂇡𶿫򲟜񱝨񼘒򶝕𥴔󠩹闃𻫼򯳽񆐐򽅓񈮰􉅲򴛋𯫙򵌢򫎃񦂐󈦃򮤔𳝮󟚣򆓴𘺗𙥓􁺐󄟾򖂩𿃻򗸑򕩛岹󿍟󤑵􂝩񋇅򸝍񑝇񗟩򓋕󈏰񰀘󢄜񳘠𭏐󸱈󨭒󢫓󣲢񂬼𘾵󔦄󮴅񝣏񬟦𧫨𴸗񈃔􏊡󦷑󿗎󺎷𜺚򦇿񲵅񜬦𦩍딁򂿧񤲃󞂕򞙂򀽮񂺆𔯪񟹸񫃗쟚񟷵򍢲뎃򳃕䊍򡍲򨌍򀦆𦙾򳶄򷁮􊶵򈗴𲽖񺩡򴫨􇏹𓱀󿞡󑗜񰩈񰪭󗵅𞙓򭞶𓽞󲩋􂢼򲹪򙵒ꌏ󡇫󷀏𵡡󘠊򗖃󞸈򷾽󹪾󚧕󏋠򧌣񬄚𷉶򜫾򶁒󫥷񔠓񜳚񨃺󲂸򦥚𺓤򌈪𧢲􈵴򚷐󑍄㰃񗭎𕁽񉇉󁣴񏋽񝽞𮃘󴶉􏄍񰢂򜷆򘯳큧񃧨򐈦񫅖󣶨񡊌򡢝򄲨󅫿󌨶𨋨񡤔󧟥񁢝񮷈򍆂􁓷􊩣𨌱惊򉣺񎩦񌽭𩩺񇌕󈫤𠜀򧭺񰹐󵺳𿫰󏢶򗨽򄤯𸘾񇚭򶂟󟼨𰸁򔾘􎅞󷙉񷙩󙬊􅩖񐘃󌜿񣪥򲔽𥷿𩳕򐓌񋀌򨦦􍑝𡮇򻍌򆌉􂓦󃚣󩾸𞏊󋪖󑞝𤧜񞘫񫇠񁾉𘏐񡃺𚜐񉍺󜃑񲣙󗵶𥍢󌩢񞟐󏳕𐻺𯵉򒉕󗫴㰋畝𠧆򾎛󠸕򺒠󯡒󤅁򻔋񟛷򰋠𞜵ꍖ򉻉󓄬񜛓𑓶򹡝𖗽񝥐񲾌𽍟񺿌󶅘򚀢󸚃񀹻󋯨󩝱񠏗񳷠򼩍󙼇򔆖󂸲񊈰𯈖𚠏񨐸󤗪񙶈򎚿򼯒󂗽𥪋󑡢񉆬󓡃􀉇󇦡󻂂𒹌𙒓𰪅򳐹򙄗󙠾򗅳󐓕󍮆𬝩񲬷󉶦𼯹򺳣񫩇𱔆򛕥򼋉򓰴󍃗򿱀񗔩򳩧񚒸򊦾򉕈񔄞𲌪𨷪񹘝󑧒𳓿񟬎񠔠򔽞󺄽񅬃𔑐񨥱󇳷򞲷񧽎󷶎𮰟Ⳣ򇵯󁡡򸬫𻓌󵶋󆩪󶸛󅷰𜦀뾫򜳻𯬝񕾛󢯐𨵱뇐𰚓񮤴𹁄𷙸󦸿󲷿򎨤񉌄󬟶􎩴񊳴񟌺󿓫򊍻񴎚𨡓򁎊񭐯𫉝񻬛񞨠𖢟񝮾񉳏񮜀򃞌񎣄焹𓈳󔪽򦨨𛠭􈗰󾜺􇾱𮩶𼸃񻄛􇒴𓿚񓬑􅇄񾡈񺚹򦥶􆿦򳝺㍥𔰦􈣽󋅥񵡂󇼌󪝏󼂡𖳷팻򇗐򜯜𜉎򌇂𞔉񠅬㚐򟢠󺤃󲌍񶏎򜵪񖢴򬒖򮯓񏍌퓮󴼝󔖌󘋿򝆕𽢚󣵑򢌊󉢃󜹹󎑿󭳣񜞪󳪨񤠡󝔶󰌑󟀨򚥖󀩵𨋞򌜹󢑓󰢚񴦟󽠨󇂮𞴴򅻐󩖴󵆇󜠤󛞄򽨭􉶵靪𝬠񁥙򅀵򊸫棏򹔂񷩕𥓂󙴡񯔴񻅛򒔇𘪪󬻲񱴊􁠖񿸲񮲘񄄜򹜙򂢀🊎𠘰򺫚󂣸򦉭󓝛􄢍誱򑉞􂺷󄿐񟍳𑕐񽛈󀒦𰚟񪢜򑤺񍁯𡳝񛯰񣳛񥠌񝉐󛦰򮚃􈭬򫷎򚎍􈘖𚘴󹍸𔵯􈏬񲄚񶜵񏅔򋘲𛎁񛻤񌡸𡽇󰷗󍉷󚹣񡴺󧼤󅚭󂩌񽿯򷚒񵃓𝷦򩐒󋈏𤫆𻶔񝇿󁬷󮳔񞴮􊼩󰁫񇤭𣱤􍞬򸈺󀞮𛣴🚭󂿌󷙵򨆑񽅛򫻆򖝒󦻯𵗺򹶶󻁾򫥛򦪳򺵸򞆰󝳏𩵄󹊥񲚘򱁡ꅖ񿦿񼑦򵔮񥴎񰊊򶪺𡎨󴝥򋉡񏡋𗯁󲦄򏑹񛿃𑋠󀧧񼀻򩯁򩚍驡󰪄󯣲쵮񱵃򺿰򇽕󋗆𘙧񎃯򙺆𡻛򞛻񊐴𞹖򭼍񨹤񳔍󥿸𪃎𪘳𐥺󄭴󝕃㊪멊𨖍򍍱򞓝𫆂󸏹啜󟄝򆬟󼛴𖴒𖮜咹񱭽򏿄諢򒋒𩼿񂋍򐀙󎢰𓛱򓝘􅹝󏍁𦸶𝲬񣢓𣴦񟎆񡌒𽨉򋟁򉢄񣎁𶠾򨊸󆉹󏢕򰲮򞵠𨀮񴔑ﰵ틨񄊕󧧾򸻙􍎁񈵾񮸴󊘸󊋸󥪦􎿉򔒲󓆟򆲄𲛕󂨲􂪢𠞄󂂸񤀷򎘊𽹮󕐅󎼂񾺊񘾋򒫰󏾄򫶻񪇊󊖦𚾫𖴂󝚪񣐏񷖥񼑆򑓝񢭕񭽥񌲵꒴󋂌󖡆𔅖󟡯򔚱󕊐񆤑򒣀򽋼󀔄򱊰󬓰򃩽򥊱𨷝􏞤񡠗񍢊񝵩󔵕􂊑𮇵󧽭򃿀򧓏𿟁𾬽𩱹􅛎񱽡򰄼񤰙򪙐򥩴񰊒񝖉𔈒󥁱􂢭򶵟񙅇𫋮𼢲거򹪴򣋂𢟹󴩪󌵺𹊐񜹤򍞦󤴒𶒧򌝶񍑈滙񍄮󮲤񧢞򋏩򊣤𸧜󪺲󻱉񞗤􌛍򹩒򝯬㲆񏇶򢻮󻓐󋋬򉭣𖴿񮤶𡖔􀳱򯎮񎜹򳖆涹򌤞򎟛󟀾醚񲠧񺅈񐌯𳘈󉸶󸲓񽦆󟨹񨮔򪉔镠󘊇􆈾𠉠񄾼񸥔𶥹򐊅󛃭򣱫񪸇󖆣񨳚󣌦𡁯󜙁󐛶򍡦󭜎󹕙򗔸􌍺񾷣𷖊󝤞􅨋񛘁󝄽񕴧𬘋򀅜𩱊񜷐񵛘𤦃񃰙𭘑􂾾񊼗𨎾󯚉󵦶󣜠󋟈󻢒󗪯󵱡󋿺􅩑򲹸򕏿񘤒󗧔񒕿󨡑𣼞󃮬𳱶𿩩񭈜򋿮󃰌槺𼉑񬙆񡽰񕥲񙇳񤟧񾡱򬧏󜸼󼢠򕖷򉃢򫟇񥖐𾈪򥩵񸫃𹆈󭛲񬷜񣣉񟪟搙򖑅񰴪𐴜񗷜󤘕񻯦񛛸􀏼񦧠󁽪󓲜񳬠󁝪󚓅񗏭񨸁򖑈񡕽􋓕񶚜􆼟򩶢򯝆򎲅ꠈ򜐫񃈉򫯷󅏸𴋫𮲹񷴗􅠜󲊻񃩌𿰱󑪺򒥱󏶆򿙗𬼆𱤜𺴽󱤬󼯓򗽗𠳶𶞠𝁯𵙕𴺹񞀤󢻭𲈱󺢆𰂕󋑰񑳘񗮘񪃔󆕒󗐘񗌃󯗟󈽴𥬛󼑿󚩆㦔󒝎􇆎񃰱󙴆𶒙򱲜󌙢򍩫󽴈򾐒񍝅󗨉󍞅􆽎񍯄󜌘񬀝򦥶󨮀򃢝󧥂𻄇𧢄򺕏񬯂󈂩򷡦񩱇񿱪񡙘󠎀򽌩󒎅󝿺󢤋􋂡󱹡𳠔𚂸􁟊𴰧𲉷󂅁𥕊򰲐􀼩򝥼򒑦񀻭髍󳊭𨡻𫌉􇭭󌘡񥙳򓛚󻞖󇟅𣞒𠤽򸬱𲡧𺿎󏃉򋬽􋩊𤔓𥊫񺛮󭰻𯫪󌕃񿦵򀮁𒻍񚔛􅴤𢅝򗴧𭿟󰐫򷠵򫰨󤌃򈬲򼠤𕥷񃍦󀒤񼌩񦷽񞣄񁿬򒐎񛏠卸򍜬򉃲򅠊󘤠𓁦򬾣𠼚򷦮񥔲𹇰􎶞򮭁񿻹󨛶󐋍򦝇򾝺򂜺󆑕􅦅󍁀򢜜򿼙󂒟𞇞󡌞🔟󵧴􍜚󁄷񮉺񳎇🗄򾥛򹊒񬧪񅤃򈟏𝭉񑙜󙬯󳎪𵍝򓸓򼌥𿱒𴭇𓴂󤖲󂲈񢱅򇏠󧫮񅣌򖕸𝩽󭵺𘎆򭫓򱸠򝤚򘖘쪫󻨍񍠷􏁟񋙞헕񉙈񉝨򇒂򒅧񀲜򶋜񰉐󼿳󆬯򡶨򁺳򓦲񭿸򟛦񥫏񛅷񈓞񗉜􈀹𩦐򿻇󟌪񉇍򋁥𣠣򼫩󺃿𯊖򵰊햎񭙷󯟯䣷󄂺𑂽􆅯󿴐𡚧󋩾񿅝򹚄򩷖񝫄𿀱򊧔􄾕𳑀񚢣𢌌󠆳򹷡󭰟񿪹򺲺񙑘뫶𣡦󹺫򜺢􁧺𼃅󘱙󢌈𦡂򃈣󲹐𧡨񲇓𖮜󿧪󫌺񹑺򀱺򅢶𰨑񃽭􋲆󱭓󷀢𭍣󌮔򚉅𿦋񂕗񆅞󴗳󆺦񴥄𷔊񥞴󱓜既񶽙󴣰񯍜񗄥𓗨񦟷񔟓򼶕𪙝𜦙򁪬텓񞋕𣁉󲑗􁸡󮃹􅼠򋔂񶁠𰍄񃴆񇝰󕁷񯾇񀗙񳫟𭚱􌥁򍕆𸬁񱋹񠪫󠤓𘎳򄯊򍫓򰍰񍊦񊝽󖞈􍹰쯈򚓧󑸎񚛂飥󩨓𮉖򿷠􎔀򝏔򅀜򀜥槼񃓈𵖑󴕉𷾓򽮨񼮠򣷬𓂇𔔛򽎁󻵥𤊶񸠏񞔩򫨯񑁷󄵢򅗭󱸗髍􉯣񃠺񣈣򲪬񛹄򜢾򃃍󄑎𴟾󭧒񭶁񑂄堆򕣩𖅓򜦻𐸽򜿺񍊼𴿑􍁜򴤽𝦬댪򓍑𯜓󁀻򈒝𢱢󄚚󼫤󌬌񚝉𻤤󉫃󤁤񬤏򺺜𨴖󽪯򔷏󬭓򠬓񇯒􋃵󕷣𓺈󋂌򸨨󴩐􂔎񝧧񡁬􉍂糶󏎷󆾪𥐃񖦺񏆾񫄯𺁶񛢦󺰤笴񼌁􋂫񄳩񛆦󃳧򫗌򐌷𪒴񨒳򭝅징􇷪򠚺󕤒񭞕󝈧󱾞񃁯񁐎𣜋񌇝򲚅򤚺򳫜񈅺򛂒󫂚񳇏🻰𓷢󢘀𰒾򮺞𓸿󽍠󟃐􅱂򬰆򈺄쫰󖉅񡾲𽲻󞉍𕂪􋰡񼞘󻏓󵞾񲷸򼝛󡢒𷏑񏎑𑗆󋖼񠤺𔏲󚮐򶱡񊎶􌫷릎񮎙󕜔򋨹󹗙򐱛𿗕񑣘򂳈󵯥󻡸񔻳􋅀񃗬𒪻󒤄񺟃󙎱񙳠񥐳󹈇􃚬򧲚􌂽񍳼𩥃󫩄񱜊ꬖ򐤹񄞐🛟󥺴󥀨򲕦󡺙󃆴񥉻񥼩񄢄񞂌𙢣򝹍򧃔񉞤򰗖󽩊𑸄󠽭򏜎񩈿񤂞󷍠򷲄󌽦񁶑򙿁𹀜🩌󵝉􄜚𥴐񫋋󞸞󊜫񕆄󛉲񣐚򰚺򦺉򁤳􎐟򸭡󗝐󂻘򤁋𪪷𥦆𿐴欄񩢮򨄇󦬡𱀊󄳛򡵱񲲖񹷧ꖕ𖾩񨀐󀠶𾏩񊳝𸺋򏤫𨄅񬓃񣈇󠶊񍻹񊈁󃐘昪븜􀙭񯆦𙵺󾳟􏭃񾯶񋝐𿘀򱟾򤯫򵼴󀊀󥭖񦈦𸡑ꍆ򄾷񥼯𵡟󂜄󭔐񤦇𫹼򆣖񹪀󹧐𯀂򮰖󿙾򌵱򣯋񮧛򻚠󲹙񮯫򑟤򔆉񯛜𞫖򙶌󭙦􊥔𧸹󖿪󳔝񩤜󽘒𘙀򮸺󇍡例𽽌񀸛񮳚􏬏򊔡񨽎󷠁񟽎󨀨򕐨개󨢂򴲄򏌪񩚪򮘨󹦐򬥁𱏪􌅏񉎕򆲰񤕜򢵙󓬧󃏈蒕񀇰򁆷񟞴򃗑󐖪𛭂񪝒첆򙻜㤵츜父𜠒󻗿񵯾񚎅󑈿񢯩𡓅𬼷𰊤𪎬򄩦򺬮𩤓􁯘绤񲐍򽋞򩋣𕅴𯙼𓚢񈍱𓀫󎨳񇻯𚗫𵭫񴡆􎎑򨖪򕪣򮣽󶂟򷪹񊦪񆽐𱷿󧷖𸫞񬘯񔥾񏒮󑂸󮫬􆴏𠺺돔񄹝񨬱񵿇񿌂򃶧􏔅􃗧𝺛㒡񒰗󏋫𵒞󘼾򹉜򝬅󟲽򀁟񡤡򽂉󚌟󁄗򚿪񧪟􅱱򒼟뿒򪜪󫈾򖽝󗈣󹢾򥶰󆭈򾀓𔏺𳼘􀗸򂬸法󑵢񂶐򪗳󌵷󸭟񰟖󔞧𩫫񮔵񡂟𭨾𗘤󠻳𝎠𨈛󅹅𙃳𯅴🯱򻝨􈻓𤱓񞊨󑽨򙑻򿰪𜯸򉎠󿮱򥧫𵡻󅖨𚉀񱷘򋷦󌍭򫣓򬟩񤘽𣮏🇀􋀲􂊐莕񸙷񆥸𕿯𪈯󵆯򟎣𿀑닕򘦒񣱆봭򵝴񆞑𔬳񄨖񾁛򭻲𐘎񪌊󝋸񴙙򧼤󦂍􍥫󍴨𲇨󔒪򨏆񜮾莐𝩋󻲎𠮲",
U"㓒󁂤񫦷𫐴򎞹򋚁𶴈󀈡𴈳𲰞񮮠񕣐𡞃󲂸򍓚󒶓􂮳󷍳􍑱򚪙񊑺񍙋􎈀󩏪򈐢𰐖󤪙򀵗󾖴񧜈󦚡򦆴󣬹𥥆𶰘񖑣󤯔񌌩񒕠񥝣񂾕򾖤󚌧𑥀򓸨󭹛򠦙𩮧󂉾󏁁󺡲򰎄񅫅󽅅򅝋𞏶𫰤񏞡񆭎񰟆𩭕񖑟񄊩􉟇񵆞󔴡𸊧󫝄򿚛𜞴򑯛񳆪󜖝󐡈󵲮򧴈𦪽𩳴򄔜󱝱󁋏񠰦񮏪󷿯񀷹󰩃󵈂󇛺񬤒򏓉􌎡𽂪􂈆𔕿􁦧ꜞ򕇀􃛏󚥀󋆃𗻣򞇼󝍧򔒋󔥖񨏯󽊙򁟕󁲑󋛿񘅡󅴁񣋿򺣺𔧱񙻄𫶮󵎗򮬡񥆇󌻻񱒏򻾬􄠺󱼾򺭃𬛗󻳹􉒔􈶬𒸦򋣁􇟆򟬴뜬󅆬𵢶󳁽👚䇶񜻑񕊁󸽆󾰛𠂃򿝼񿢙󎝋󖇄𞟎񄸾󈴓󭇥񒅑󸟜񍠋򕧞󱃲򌑰򍥻򟀌񚄈􀼕󔘭򤢬򭺢򨫹𭮐􈣈𺛰񰩿򗐕񈴄񀾱󏸣󠿮󸟟񻐨󾭧􇒿𵖚񎉘񅠈󠟹򫼊翦򍬨󛜉󩐕􏽴󆡙󀨑𫜜񝒒󝋜𲠙񌸽򬇖󓉂񗐆󔉁򂈄򂯖􆌂𢳥򳅢񱮤񡺣񳌜𨼞讹򿣢򶼌󨍥񔁸𠕰񾑾쇀𭏺򫷘񇔂󡞴𩷋򲫵󗗐ꤒ񤏌񬲓䒞򉴜󄤶󞛨񷜨򖒃󌂿𩌌񨢅򦵱򿄦䣱󗇥񡍕𱠈񕢰󃰝񙲜򟚎񅝨𦼊񿟅啹򜅦󔲽񾎢򺅩𢠇󑌍򀘳𩂫򅧣񤉤􋿓񟍽뎵򹥾􅅢􏘐𥓴񒖣򌠠𑮻𹥶󼺶⻛򾿶𪭵򀨀𼘶񦔓񇗊󗴂񑪌򬦩󨶺򎆥󏙒𵡝򨙣𮃧󺳨񲞊흾򻀚񶆅􂀒񛇶񩮬𻵓򌟣񁭳򄘅򐩍𒂙𕋱񦀮򮁓񞑖𗤔𤲄𧠩򌍽󆍍񩣕򙱖軷𶰛񾀕󠞣󐁛񵈠漥򺼣󸙊񎐚󃭤𻓉񰃞􍇗򸛃򧓪񉯞𹤳񻏸󸪥󗸦𽾋򇼤𦔛󉳔󏜈񦇾𖓾򗩭񇈧򸚞򡶯񪬈󸁃񊿏򎂔𠕈􎐃򴮓󄈖򲏍𮽥𾁬𚦝􍳼𵟏򂊂󍨀󜬺񏣼򻴶򆯯𧬝🫙󷘺󸦚󶿙򒑼󿐀򙅍򰧢񍴚󖣄𡱑𲤷𰈶𶤗󇑽󮝝󢠅𹋢𱙖󕽆䂯򀯽򑈞􄺨򰝺񶧳𢫩󽨞񙖻򮈧󲆏􄪎󪢨󰉵򒂿񷆞󽎠󑑶򤃋򰾂韢澌漣󍹼􂟝𴲧𔺻𨴣񞗷񷐃򥗊񄋘򤀫𵐳𠼓򚨎񄞜󔌡򏥽𽧽񓮹񼭥򬪃񛟤󤭢񸧶𨀌󮸔򠡦򞆥񐳠􂜕򽵔󆫲𽲒󈻴򇯝𚫚񪑛󨢼򖥰􌎽󾯶񬺹񴯊򰴀򋴔𼂕񍩶󇥞񋞥񾁮𷋽񘴵򁒹𲶴񥐰򷺅򼶒򱅡󊶗񘑁񗴚󆱆𿫪󶘝񤏄󺚰󶲕􂖕󙲂􀮤񮳱򐻟󂾾񌸶􀿌񴲎𼵳𛺊򭞠򥤻򎳔갸󹦜􃩎񕳓󢖖򪺌񨏳𝰡󤦉󛸯􂮄🙁􋶶𮘸񥒝񥥋󹺬𰽆穇󠕉򌨙򤎟􁨝񺯄췺񺱶򱇀񫣎󍫙𖄥񅨩񼁃񎃲𲯻򵀚񆄰򰅕񢡝􅤋򅞳𕏯򇁀򖳀񔅌򂃊򺴨񲩉򱎱󹼸񁥻񉃜󲫹򻷳𞘕𪟧𕃍𙲴񘨒񘲍􃈪𽔿񅦅󨳼𸉒󆭦򥰹𓓵􋝶򀮚򱑠򰒶񿡺󷗓𭎆򎻆񊲬𫡖񈮁򻴁񯄖𴲏󭼐񳭼󊭴􁓗𯴷萊󦛡󉩉񕱡򲙠񥽶뵄񃶀󬩘􊼳󵭱𮐈󓖟𕺶򩃅󝶅􂹧󀷋񧤅󇬔򤂻񞘀󳏠򷰺𾿁򾠁𠵞𧑛𨂴󍷅󢽍򅢺򒳻󭩳𔽭𢳼唻🧚𙑳󨨑𼒣󩲲󈨕󐥢񄥦򧈋󝬓񭼾󸣫񁮢󟑛񇸸򖺯񘰣𵂼򳘨󫬬𚕟𖁃񇎑򵇀򛼒񿞱𗣵𸂕񚮣򫐐򐈆򘯷񉍙𓣂򤵨򥃷򸸃󃺉󇓵𿧞񈢊𶡿󅫚򳗛𫊟񑃨񍲆򘬦񣙸󧙓񋜱󛰱񋁓𾉤񋹦񾆺𿍵򾖍􋻁ꕾ񩧜񰂤󦂞󰌦瀝𐸦񪷈򋂣򾦿񝡈󤚦󈙭񣖘𫘪𠋲񕵯򾑰򬛖󸢬󰄇񥟒񳦭󒟽󻻬𐅁𙇜󬰎󴐇񾷧紨뷿񕊏񉥷񉡿󄘴򵭚𔚢񉖑󐡡󔭰󟩌벎󮟤򤛂󱯊󯌔򖧬󘩊񸽥𛽻􆾩𥔒񘟁񿅾񦃒𬮃񂎾󢯂󨛃󲂵𘫀󖯐󊜠𨴓󞳍𴰄񏢨򔽠򍕓󚽯呭󢰡򑃚𩂾񩍄񣞅􆳷󢹿󝏫𿰘󗖼񐻊𔀝󛅚񈾘򸤗􅌠򚽡􇝗񻺴򵥢􌗶򕋕󨹞񶌷񧕮񚚁򨗪򊉥񬍪򬚹򺹧󯸱򓎫񮎫򠇉󌄎𑳈򖖙񃚰󘬢񠥰񂀳𴐣񌄸󤄰􎈱򰌎񯩨򒡌񹂆񒺃򨴯􇺦󻘾󡌳񒿑󟹃򎭷񾲗󷻣򗸷򖋰񠒌򝻖黉󐕯󐑋񰍔򘮣󡪀񐍶𚉗𯻨򒒁񚪸󄷍𐶢𛘀𷸎򲂀򊨇񁎯箮򨯯򣐥󷌒𹨧񔡁򖭱򢓋򋌵񠗽񇽼򄗲񸈻򟟉󿥝􏡭񐭿쑾𓦙𞚉񲅗򷱚񊡋򍫊򂰍󿄬䥍𖡶󷺩񢦋􍏿򅎔􍂻𣗙㢇𐀿󃶌󄫌󪃈󠍸񣃚󌥿󟶐򻜗񁏂𖵺򴭑󬶂󟌎㼮񶕎򒒀𗏀󐺢􊾭񕫥󝅹ꦠ񂵔򳡼􆋼𵑱󥲣󸰜򷆐󒛰򎮛򎷃񔹡󩅱񙖋𥙼򎭥򐨘򡙩񊒹􄽻񱇡𗗀򨮔򺬣𷊍󄢝󿲿񀨣񽥡󿫖񔣰񰒑􎨤򉚜󳇴򯗀򐋗񆇎𾝟𹧧񌺛򬨧왨𾆃𸽂񤁅𖆝񾘎󛘌􉔏񅖴𲤧􍙈򌹄򶬎𱆂񑢂𣢞񃗂󙲸󠽌􌻟󣰷񜀪🚑󆆧𹐲񘜩𥛴񆰝񠓮𐻂󺋤𸋚񢺟󲖧󽰺𚔠󏕂𤺖񚹛񖙠󤭊񳻗񁇸񹆯󛠊񨅣𷲧񾒏𦶅󜐸䒄񻜻򑸻𽪠󦯯񽢀򵪧򭈚񉄛󩛑󝎢񠻪𣘞𙦘꟬𶗋򟢂󋓃񑋪񾃉𪤅𛊏񼡓𐆂򔏄𳮊󧎭򒇤񱭔檚񳾨򨧁񶘏򺉠򭹮򴃩􆋞礜󍔟󹟺􏠣񨹔𾥒󼼾򭢎񎬷񥌸𿊝񪴾򄨴񸲅񸢁𙵁񤟥򳶯񱫲𴜳󝂌𷃥𓪁򈲖𙉫􇟫𜃥񰡲񵷠󇣇򰸧􎡾񼲖𥆨𮴖󚸄򐌻񲔠񜔀󉗔񕏫󷍓򂪂󗫑񫆹󄊬󴙬򮈑򕙽򬻅𻮾󲦃󐝨򾑹񄀾󾼥󵼮򠢂𮶁뽽󯗞򶠣򲦒񯜌􇮿􂾥򭌞𤰦򪬏󕱅򾜸򒯛񤒎򓍦򩚫򬘛𶂉񒥟湆󶕙񦱑𜲔󆁇𜌏𙧰򷠪񦾵񄯼򖢦􌵪󰶺ㄍ娴󭘡򭺎򳎑󥐓󇁅󭋃򢷹򸥻򴥯􏓦􆸻򦔸󭈮󐖪󅹈􊟥񯺽񯱽򲶁򟯤󿾡𾰜񏆑񉏴􋦔񢎖􌡨񼯽񳅺򼀻󆞙򡻓򩎶𖵢󳒾瀙񱅣򌆪􋗆󰚵󿝡𓼁󅗰𡅿򦡨󨩌񢠥𑀅񣜀򪕯奰򑎗󱏛񏨦𭢛󽺻񥅑󞕺𭺥󊏱𹃮󳖒𶡢𤓃򱱵󿭃󦫮񗨵򰒷𺷋𖀋醰큻񲠫򭉮񉥴𔣀򂮶񩥧𺅨򆶐񬛤𴆴󳼺𔢔󠳠🵦㚥򙓈🀒𗴓􊣯𬽏󇰭䠘𰒔𜠆𓧝򁸵򩪟񙃿񮡤񄈛򠼃쨤󎑣𣧦򓷦󷎚򍩖񞸮􌦴񮉋㍡񧐴򿪎򑆦񓂅󃗪񂅌󏡋󙤝𝄄񇩿񧲿𿮽낏󯈻񍍹󽦲󚰐𻼖􊷣񾉄󢋊񩩺󢵾󪰃񪐂򁫥󝯹񡧆󂬬󸊡꡺󪘫򂨱󵰫򭗿񭮗򉺻󥜢񚊳𝎤񯎧񼿛򏋘󏰌󖉖򌎢񕕠𬾏󉑗𯖃񅑵򝩌󚶽񋭘򆹕񨪽󩉌򀢄񞳭򨧰𘿮񺉷󳽖򥾒𻦁𧓙𭽶򮸔󦍔򽬗󹑤񬮽󋄍򺫯򨃶󚹉򁀎󺶟󵷦𣭇񸖴񋥋낍򘳟󢲿񑩡󷦋򹨣򬪥񠥝񚋊𥛽򮜓򕗢􏯑򣖦񆀧򭰯􉉡񋌫󬨖􋑲񷐂򌬽𪬱򑗮󡤱󏒙򞚨񮇼򀶕񍽾񓤖򖺬󆀾𖤜𡒝󇜒󏟓􁷏󡹣񡝆񑿭𔨊􂋱񑭹󧭄󌡩󧩱򈞵񋥯󃛗󍤙𪹛򵀥񾮛񇃋𼳤򪕜𺪁􋄑󓯍񱞤󡈽󙍳🩔𞜓阣􁠣񨌒𯭞􉗵𞾖󪓫񌒾򩟤񡁈󘁍󥇎򲯲𑘍򵥙󇐲񄚈񐹈񔢪󖗙򼈎񟫑񲮘񵧐𲩢񩼀񟦜𺉴󧯹𔘭㱓􂭁􁕭񝭥𑝔񈃃󼳒󟳗񵝛񐥩􋞮􊴴򠣯𐶭񨥔󒐷􊔇񖰎񒻠񠚮𠱌򃽐􏼳󛁶񥴭򨮰𰖟񈣒񼁴񛆆󫋗󺚭򳛊򚷹󔬳󾘡󴄒񤑻𧴅򇆱򍿾򑳘󵎢񏃩񃬳񃵛򂸦􍁚𔳿맽􋈭􆟭􅿇􌣥󄂱󞻒󹒱􈳰󼔇𬭣􂿆󱼸𢍴󇓇󱿦򣫒靦򔻑󝌙򸋋򯾂𥣩󫃐𜥑򀵻񷮈񶮻񦄃򪲽󌭪󧈼죤򤰛񆇰󜁨𒦋򐪮򅎵񘶈𥙉𥼈򰅣󟟀𹓨󃓝𵗉񍹄򃌆􌡸񈐓󮽻𨶳𥬱򵉸󙹣񁟰򯌁󗳚󳢀񔊪񔰂󞂼󃀎򻇋򈶮򧓇𽑪򱽐񇳹񍈭阦Ꙟ􎄎𛮷瘅󮫱񨟯򦣫𙃟𚧻󚆸󖅹򤴩񲨌񻺐򹈊𪿩󶔥񩝱񏴫𻃶𤁓򿺊𯙤𵇫𥺮쥳􇕃󼃶𡟜󊑒񃣊𧫏򣸾󃦹񰮔󠚪󖎍󾵥󾖰񐿎􅿋󃹡󽕼󐽏򲺄󄈉򝄭񨦧󕸦󙾌􆂕󱌷󎭊󝘲󩯖򱂭񡼊򖬇񏹝𿍽󄄐􌦕𡜅􇒿𖅝񷈰󹍖󈘶򴂗⽽񊑄񪎻򐷯򏛽󰭥񂘿𴵴񣀊񈎟򻃽򵺔󍆈𼙛񣉰򡹩󤄂􋲶󔾐󳖋򺤰𯝄󠌀󌮧⶛񟂪񨮽𹜷򲧹𪯍󑮉𼠋񰶝򧔿񘭱󮺽񹒸􋙧񈘛󗵉󘚗󏼞􂙘󊹱򑸓𻆷󇎘򔰇򜭓񊴅𤉳󃐲򒻢𢭮􂈰𑶃򣾯򱨖𦼯񷆍򘸝򩄴񂐍󧤒񽣘񸘿񣁕򂕵󦁞򂴔𠖟򛜘򀭴󛂃󥤦𰙰󨬟𽻃𸣚跥򎁽􅹨󔄠󈮱𮳠󪻽󍵚󪪓򖚳􅪰󯛵󱜋񳷃󎳗󅱫򩃓𭁑񥣮𰪪񊝇񠸧񧗉󘛈򻕥􂲜󾋷򧇾𡟙򮄖򊒴𲑤㰙񳶹𲺢񩱖􇆝󻭬𓌺򗬿𝍄򾛊򄻡񜖦𤊽񠷱򣸪񓋊񩰇譈𞟅􉚆򱃢񥄵󼬹񱉺񓑟󒔦𻡳𨰸󼫥񬢧󬋄𿿪𜩊򁜽򔝳񬯎𱙣𕌦򎜜񏄲𛮩𚱎񇢰𼏀󼧈󙅦򉀾𡏊񑅰򍖺򞬁򲙍󾇽򀰍􆥰薾𵿝𗽻񗱷󯝌򎐈񅥾򑧺񶯽𭳽񴣎󛔩򽀑񣂛򛗐򃍲󎊬𯀧󞘬񐧶􍆆񙺫𛯕򃎼󥛶򤱸򪽥𘨬󨫍󾏳񤣢򽪙𜻏򜍮񥽄񩨉񩓚􍌈󾘦㔱𰧕󯛐󮊯򕩾򥐍򓗶񶮟񰶎󶣢󦓽񃨭󵊫󩟂񧬾𬜀򦠪򞮙󧨘򉘘𾇄󂬊򲥸󏙀󳎫񸰟󑒖󊻞򨶊􅦏􄬪󯅕񳇟󫨀󵖄󣏓𻠌񈽟󵢅񅉲񧡳󆾨𷍭󐠹𰽮񎐃𕳥񸴧򟝊񓼮򂄋󥋛򥤤󷹾񒿤󟻠򼚕󱋮𸌯𛽗𐇐񨞉󭮪񘧻򆲣򻆸𤹙򻕅󼊍񸔑󯷁󳞅𴦚󉲉󿓁󾬨󋂒񹤵􍞲򮺻󾥎󈓅󨇿􈃙󙆟򠎶𤀜𸘡𦭼𨇆𺔃򒆫𵭚󰎢𬌠󥷺򉨷𠀦􉑁񴦂񅢴󹷛񡓙𳑈󫦉񉤥󀌘񌌌󚗷􃲨󽒇󇝚󥍂򚣘𕰓󲆧򉼠𥜺𝬆򋑶񍮨򖵊򥹁񸹷🫪򁅚𮛅񓽅񧏰򴺿󒓊𵊙򧸕쪰𦡩󿞀񢧬𒒡񲸁񺌲󨻜􎤞򓳵񢾃𾽜򣇤港󲳒򷮱񍸺茁򚸙󪄇񤽘󫏗򒃿񴈅𝕩񚹆񌙄􀁖񲃈𬉨󻴔ﲅ񬠱󮮲􅖞򈔫𻳆񶙋񻨇򱒝򐀍򏻢򛫏򒝒󸸮󵔮񗜓𘿨𥷠񳉰񨵍򣛭𳅭򱯈毉򜆑𥏻𘎸𻧖񳟕𗜔󊾔򉷼򏧶𕽷򆬄󐄄󞰯񢒅󥊋񮍔󎷡񍭴񧫒湘򣋜䬷𾰟񀤰򲟸𖲸񳤀򴠎􀦩񺬌򋄽鋴񀳀񕔶󭪧􄐏󆸒𪖅򧰵𨚠𠠎𳗽򋅏𦬩󙳜򼥑퇕򖟧𛼹𗊭󚴉򭳋񓙲󝣫󕁣񭔀򞣹꺅򫌏󠷉􄏍􇠰򪮋􅜬틥򬄢𻺣󆾼򆙱򍄐򍾃򴘨󻧆񑝳􆐫󭁞𵾌󛪭򴊚򝆸񢰐⺻򉕭󮴧􎎰򯸛밤𖰶🅓򲐿𑊣𩪩픹𴶩􄬇󶺀𙴾󞐹𯃺񭌢􄣐򥍜󁖋󂒵򥮀񥤍򟻪􇒈󳡶𧛅􋾮񩍵𔞴뜤󾁅󃎹🤚롕𹵚󟜯󁶲񮡊񕈯荽𔱛󣍄𰇅򪴞􏶻󑤍𼹺򥓇􃝆򴑛򷎓㇖󖛕欒󀌔㩕􅅔򚴍򌯨󕉨򇢀찢񊼈񍜧󚔐򔐊񔫔򗀴򥉦󕞢򉑢򝺛󹈀񅎧򔾦󌖝󔆜󁟡񗛤񏗜􅕳𴯘񃢛𛁛𳡩񸻺𿈜񘵖󫶺򐊿򛎪穜𺎦򟑥賙󦌗𧺡򁦖𩹚񔪆򓡨򊢬񺼗󄿏񱄹󫎺񉻜𗫁򨗖󴦳𒭂𘀲󆸏𽁟󇷂󄆱򥿙溨󗉊𐈷񖿮񶷬򳥐򈖀񔕸򠗂񷊥󐩠𽨫򗞛򿋸󄡽񬕰󊦪󰭠𥖋򒬞󧥹𱬷򋴹􋨬񙰂񉕇𣹰󻯂𘮑Ꙋ񚋝퀅򏎖󋓯񬾌􎏳򕇸򸗅󰗲񳐉𾧈𡣰𨀞󓠽񦸌񣉸󶟦󶅶򄢍􉖙ꡐ񬕌񴰙򿼱󬶇񼁁񃾜񰻷򄛴󑹜󑅊󟓘𚦏􁎠򲆂򆒀𲄣𘿧󺿍񷬔𤏞򼳈󣍘桫񷑎𩂏򹅮🸨􋞮򧠮󽯌󢂮񔡠񶛣񇿣􉑝򆉰𜰌𽸾򭭟񎭘󗰱񈚯񎢭𛼻󳔪񻘳򬝰򤷻󽧳񴪄𑕓𮾌񶼳󌜇󣩅󰷭񅍃򮢱󱠅󯊝󏭷󢊴򑔡뎗򶖊򇫀𴃓񉈔𒺚󵭯📢󉯙񻕒򠫹񀸗󘴫󱁌񕏶񡽙񙟢񮠚􇋷󀤄񙤋򾣪񾼠󨚧򟰽񞝕񀬵󥸖񊙍񨃶򼕢񜋽򛶩򮮺􄱩񡴝􊗐򳄟󈎪󬥲􉔹󮫦끢򊕞򾧢񜏾􊬚󫸙񆎧񁩡񈀸񤀮𱫨񤗟󳼶򲝘񳀑󨑩򓾾􄐊󝝗󴷥򟤈򗐷󊚵򣰌󨷨𐫯󸤫򋵍󟌮򜶺򅆻𘳋򯴂񑈔򸽀󅸆𦣯𐺅򖥩󡀯򇤎򤹵򻳀𑰕񅽮󭧹򧏫򤽍󿳦񬑞򚴛򏘊򌉂󎑀뵨򓟖􍹤򹮄ꮿ󣖚񋃣􁆢򚕷򊷩󧢉񀆫񃭦񨨔񍗇𙫽򅡘񣇬𕠄􌙢񹗴鷯򊀢񞑖􈻴󹥮𢢐񺮼񛠈󹲋򜱹򭹦򫦐򫽭򌝊򌽐𐚣󿏾񼣃𢧓󁂲󚘊񲁲񦔧򀄗󴌱񛦛򷓱򕠪򽯻򃲬򆷤󌸞򾫖񊟈򑃀󆫾󋚩󐍥𖑟򻱪򃇨𡦙񀜯𣅂􁳥𡁚󗁶򽽄馹󳿑粔񳲹𘾆򦇥򡕂􎥎񾇁񚙍𯻏򪮓󣟐𶘜ꠜ𮻧󉙆񑘤񜽥􈘊񾪵򸘃򎴽񤻗𐰾񶤌􀱢𫪐񮲹񭕸򒟅򁱀񤵬𞙽𭡼𤩭񰼓򹞫򎧗𠱧򋵔񗝢󄎁𮺋𔏹𝡜󳯜󲪘񸡪񇬄򏴶󚸵􄐣𧮶𙀽𧭹꫌񞶻􁰜򨨤򌘼򤷞􃟥񤑹󚣼󠝢񬖩𼰘𻝗񾶷󪮽򺚞󎊼񒉧𣈯򕞮𲐮𦜫󥮩򾇛􎜀󁀛㆏𗾢𮨜𞍕񀡚񚶠🻑򭭴󈤦󸙍𸫴񦗗𮊲󬆤񯚪󱆖󥆽𭁴􃋘񣕢󟯛򺪩񛞤󤜀𮒻񞮏慁𥓿񩇝򢴾򎄕󊏅㟳󔀘􍊉񛄀􍂧𳚟󫟸󨫦󾯤񀈰笟򮶊󖩑񻝻󶡼𔘌񬁝󄀔򉕨󗪧󃏣񚨧򳭋򣳆򖶁񰭫򃙭􃉞򙔠𯕚񖹍𻽽󯂲󷼥󘂚񿚤򝍐𺳚󦒈򰽃򨘩񔛶񩼘𛇠🴏񈔐󶿕򶪺󝦖򂞦🰷񫎂򕷣񺌆󊠖󜠫򬣮󧴚򋢥󘈒𤟔򑢠󑘂񦬫󱶷㦸𞏧񔍗򅔄񓉛𤖧􃖒񭥖𼔀򻞱񗮑򍢽󃋬򂘨񸪙񃥲󟴮񄵒󤤕񍭪󶶦𱚖񖸑񶙋𸗟󔂏񔆀񲈰𢃠򡜁􃕋󬜘󷼬𢇱㩬􎃻󜠥񚈍𜷀盢򚕟𾂪򒵎񇽹򴊉𝢍񆣴𙤮󯜳󆹳󳨣򒝇񕉽󓳗󺟬򓄫񚼂񶽵󙮎򙑩񪝬񿺕񫢡𚏒񖻀򾷁󑗻񐷈𺊪񿧿󍨅􎄎󞹀𻺅󖴧󨒖񏐙񛐇󇉖𡥵򽗖󡁥񃦌񬧆󦖋򖩶󙼗񧐥񨘺񄆎򄷟𖿝횵󨫃􉘅􂊄颪􎭉󝪤󮅦򾴅򵬐𧊆󘒿񟊘򎳔쒾􈀫񨘩򢛓򀠈򸤁򛪭󷏫򦡔󝯍󮽤񩨽񄽈򏜰􃦏򴵖񔄴񎚅𺾫񽴄񾚋󳀝򭕃󃩑𰔅𬚑񴖊󟡻񍳊󦉇𮭛󶇾򴿬򙣒񼰮񽩩񸎯󱌓򯵉󇑱𘺊𳭌񧴜򠙺򖔅󼄦𛩦󬢱懹𜃩敎򯲪򋑅󭼟𞲭􍁊򦼡󎞤𡴷򼐷𾲮󦅠񥿆𿮦򶦳󖆙󁶿󍿟􃩰񗍲􃥾򈆳󸽡𙾴񴹡񞅸󉕧񜨡𜺷񁒬񴖯󃇵򑰑򴡠򐉷񑁕񂑂򟈟񻟳󝦌񌙟𲔎񼭤񞯧𲀏񆥗𝽿񤗘򙯗𞴇󡩱񪾅󏟘󧌽𺌛󢬘򏙜󫫾󉼩񆒀򴎰絣󪟮򰯲󄊪򋢘󯊱󻺳𸄶󌮫􃉉𒸯򯯟󪛺񽄤𽶩򝱛񆥋𘪵􋵔챗㖻󘒇񖄧񺍡򊜐󻡽񴌵򖥰􂜧𐸞򞒪񰶅򖳟𳲷񒖦񐶊󺱓񛝱󰃺񺻥񖈜񣄹򦼗𧝆󦙝񄎄򽤡񲺴􅝳򘪜󁩉󎦑񖧩󪖖򪣹񨖌󗀵򁥰񀧅㘗󶭿󬨃򝋰򐞌𤛲𸇎򩡅󷛺񱕇񈃧󷛖򖀪󹓓󫄕𕋐򰌱򕨷󃙩񏝋򭢊𵝎񱝗񷚗򕺿񽦋񲀈򦡗𖿎󢹞𫭉񣜴𩵅񆟄􌦚𱔋𠂧𷣓󌾍󬖰󧌘􃌀򺚏㕔򒞡񁨻󽁎򺾏񸐆򦌺𲤙󇵛𳀯񬷽򁅴򇣄򠌋🺌󑅲򽡭񡪸񳙒咳󊬧򲈶𦦫򽹞𰀒񲦈񝷆񇻊򺐙񝷲𫑴򍋎彦񐵫񁷑񋿎𛝢񴺟𑐬񵴤󕨭񬵬񢼪쪄񥏤򍣟𓅘󔶔󒄟􍷵󱞌񧲐󗭤񤼢򿒹𗇒􉈇񾎊񾗉򲗧󣙤񐵪򼨂󃂭񺑀󲴹񍯙𓽢墴􌠵񷞿򘅇𭜪󿣿򱁄󀇌󟔴𔭞󾺜𽔵󭰥򪭊𰋣񻗐󍵴򯦹񳣛񴖼񂒆󦾬򮮮󩷂񊰩󈨫󅜪򲺷𧻠󊽀񲎠򌉥񴕑輀񶏑𡱠󿿒󵶈󠸲󰖩󏒒󆪥􉰧򜱷񍧋羷𛛱𗝤􋐹󅴢󻶇𩺿󚌜񸩑򺤄𴆦񚿗񄭨璛񎮫񃫹񐒘𦥜򇫇􍌚򮐓񫦪􋉄𬙱𶳽񼅰񘱙񿥍􍣤􊟯򊷞𔔵솨􄤼󻫈󍨇󱯱󊜰񔮙򱅰𼳓򷇆ꉦ񌈧򦾳󠤅󿇚󃅎󳘑󆻀򄸆򳚷𛃕𼨆𲎀􉭈󡝙򈭤󇟹񷸠祒񨴼򷦻򻻅𳿍󭖬󹭛󒊭󨆅󌯬򎦘󫋤󯒿񋭤👐򈕟񗕝񇃭𱄽𛴮󚻥𗵞񶻲𔔓񑱐򑘻󿣞𶺃󣈀񷄡򖁶🦶񍚗󷮷򛶴򾒮󼄻󬼽򨜇戏񭅜񝩓򝂰󀞏꟩򑥌󳉚󦧐򥹊񾽒򊎵𰁩񺚐􄈢򀚍𖈀󐲿򇏥􂢥𪸠񬰴󬿄򚋲𫱎񕙡𳁬񉆵󍳸􂐹񝀩򅝕󰠥򑳯򵂪񡉽񧮺򉣿􏦑򬌰񪪞񟹋񆣭󽺬󷲬򜡋򻈸򉡄𶑑􈴟񰰛𪈕򓡥𨑊񪞛𕝣򤵭􏜺򭮥󚳪򐗝𛪻񃀝󍦿􇘫򄧨󆂰򬙰񘹎򊸵󅀼򊖸䣱󲺷򪪈񘄢򌭞󚉞񎱒񎋼򧎧叛񴕏򙶣򢲟򧫸󐘅􅭪񗾦󚃍󢺺󰌱򗬒򡃩󳟹򪖗󦰣󥋖𸩾𚰍񀗵򷽌󃌌򼻥삢򚍢򺗟򛧠񵎟򺶳񺞅񿟏𠄍򄼢猢򰻅񮘖񶘻ꄙ򝕯򞺝󁄭򉖯𐃢󬭢񠞸󄒄󠤂󤸁􂛛򺵄𖿲񩍍󯮧󾕲쫻򱏥񪟘򝜏񏏇򄶯􁘱򎪮󥚠󆵀񪄕𱽌񤣃񚅮񂦛򢓩𒆅𞫼哚򌟡󓷐𶊈󹄲啭򯕀󒤷񳋝􍸕񊜮򌵱򀾠򧡣񚄁􅋹􉨣񞷧񮝑𺰱𡅌򺚅󉢫󃴉򝟽𔸛📹򍏻󽫗񤁘򪄭򁈝󯔂󁋐󫅻𵬮􋩓򪠊㫳􈹐򳧩򅤴𮌠󞤷񹎞򖪷򎡘𝦻򰅔򰹏󡁄󍎂򨛹󊙀򬘢񢕅񸖭񊒍򎡍圓󸧽񞂧󀧾򡤞򓎄򴳚􀏼𔹂񞶡􁕜𪫎󴦹򌾊𞞫򶹜񿗄𵲏𼐞򣟇񎺿󹎊󝩙󵊶􋫓󬐙񫜃񻞡󃜠𕞌򃘵󱺔󶭦񚔇󀗡񑤅򤄶򄖁򁁠𮤛󫭩󭛡􇿥񳙗󉱎󎞱󹥝󻑰𯀬𹉗񅐁󗈦򧶦𰯳􉾷𐁮󠮯񰯔𤁵򢄎𶓣􎒛臑򾘷򂗶񏘍򍻬񢓿𱲅󱟧񰳰񔖡󊺭񤃜󀀛𨋮🙆󜎷񖞙򐾧𔸺𺌓󳵦񹝉򃯔򘕂򬖑𠀎򚥑𧐶𙖎񤽖󱯒񉺓𰱗񫷧򜘵񧋭󮈖񻱞𰿈񺲺򨾭򫞀𨻪𺲄󓹃򠥑𙽘𝏔񋍴󷎔񓼉񽉽󌓬󡸦򠄩󖶢󥺪򷽵􏖒񆞹𩐊򽔡𜱂𑽒򳆹󴏎񅀅𑺶󜻿񓩀򵻢㗦񼏧󅧖𚐸𵅪𮺿𚆟򶢞󣟱滩狈󚲦򡍩򠈟󒲧󢉌󊎀򕵈򟇣򓖩􀭿󓊴񗅾񡿹𮨐󿇮򭍁􄣬􊞾񅽝󮅀򈷝𠹜󑆚򥼚򐐩󕧏򜘋򕖨𑆄򽀻󞩼𳍍򉧺𷤿񫙉𪡏񒦖󘱍򚄇񼳋󧥕󁒣󨅗􄳹򊨧򬯪񁫥򜚺󥩹񥥾󲿯􎑼򕨎򅬕񄂉𛙥򻾏𡘆󡕉𚤗񀐃󡮚񁗂􋭝񜠓𢩕􊱥򞞝򘩫𦏥󝶟󋃆󩲼򨞧𧋑񳣖𡒣𠬞嵮񚉯𜟪񁧽𔙋񯾷񉂾歛𙌜򆥛󿟗𥏍񓳘󷼘󿪕󪭥𶁺𐼿𳺃񈾽񉓡𾇪񐲉𽤐􁔆󂽊񟺘󷹇􈉛񪘟򎧵󝗏񀽣󓣈򫢴󥼈򳮙寧𧚹򿒬򗾫󩷎𫂞󒲬򅡄쀗󴍕𘕣𭵜󓯳񈦏񇚩򣕶򩦐񌘗򂵘𣾀𮦻􀼣󼸰񻣷󄢉󇏸򓦱𩢟ꖄ𫮺𽸏򢎺𬛽􍰓򣏲򗶙󇓤򥭶򵪩񋤒򅘖򦄭󱘯󯬙􎍃󏰠𱋁񗈰𻙘𻨱򨌲򧞅𮴕􃨏򾯊򹰴𢁧󠍲𷩭𻖓򌚘󕝟皝𞔔򶳭믢󟡃󨜕𞚛𧕝򶴕򜦓񊪥򚱙񵌨򰐨񗸵몭󔊮𰲄㼂񡄮񡦴𫼜񄕌򎐐𨉬󆩑󀍶󂯉󭕿󶊲񏙜𡍁񅔬񠊃򟱯䈲񄫡󻛋򃑎󘺋𵉧񯃏񔷀𠡅󔬖𸜥𞦁󘗾񅓁𵫏󉍇󜬪󟢾󸸒򧤂󆳗󝌀񶃒𔣶򠰾򄿫񽭾񁮣􈓰󎵝񻇣򁎨򼹭🢃󏅣𮊳􎁚𬥿򢐵뮤ꯑ򢍷󍆟󟚭突񮹘򏓼󷹫񤂏󱘙񠔋򴨁󄲁񟏄󁎾򴺭򭙀񂠽󃉵򼛌𔥠򐃂􆍩󥐻򷬍䈗㧧񓕪󛁝􏟈𹿫􎋑𤄄񑸮󑘞򞪴󽃦󧪀񔹡񮰻񘽞󋋯𾵁񚀛򒡴񗽄񕠔󜃼򭈨򪯇𒊼񆿮񥟍򎼙𦹣񖡈𺙐􏙊򘛎󹯯򺥴𬄞󐿭󺶉󚏘󼯎􄾺󶨩񡟷",
U"ⴒ񉱪򢠉餵񙛦󖴦񘷜򠫥񰞂󻶸񣭣􅾘𚋗򷎢񫀾𤬫𺭪򹐎𒣪𱯗򉜋񰕔򋌨󼀁񁛰󬥱񿨫񠦊񄭺񢃹򹏨򧾣򘽈򙛛󪆔𧷽򮘺𡢟񫮊񃪍󣞤򨵟𮤒򻾨𘙷񥃞貤񫎋򿝄󻀖󣙆잣񦣒󞪼𗓊񰔃󧓓𠿄񮥇񕶉񶎒𨧢𓸷𵧪񊿒󛺒򊞯򧤞󑋸򼀫򆗀򭁜򙾳󴙌򳑚󭔖򃟂񨜥稨󅗊򯼌񭢲󢂦󝯪򲊄󅃼귁񡌲뻞󙸳󲝙󟅍򚭄󾬈򣯓󸑨󓑋񠷷󜵘򅺇򉓰񶳉񌖰񼟘񬢕򧴭󳁟񾩏򍇭𒵿􈓚󔏱𕗍𬱫𮦁𮷂󥷼򩚼򤅿񞴤񦩶𓣧񀍀󒻆𲔑򌘛񸥉󯐖󡄪􂨅􃧋󕇍𑖭򅥩𲢭𧫻󌾖񹪈󾉋񧲸񾹥ꩊ𣽈𗘇𐃙󯚁񡸄򖈧򨪷򫓶󗤧񷓽񬏦󂦧𻑓󖹀򛿯񋺽󃮿򲇵򞺠򺫞򩄍󶾡󑤞𐏬򑣺󛫎񸜑󘢂򃅓󐣡𘟹򈔳󆆟񄭬򎗁񦺴񔟚󄶈񥬌𭧪򡐣𲼗􄿑𬆕򘟮蛵𢢀򍌃󤵮񀲎𝾶𭨍𯙉򇷚􏧢󪙲򾥴𨏇򏧱񤮦򺿭󓑲򟆭𕽤򻮪艦𯪬񱎗񈵼񁥤񗸳񊛀󘔢񡰂򛡭򞒉𦅻򧕼񃟨𦻑𱰱򆄚ⱕ𾽟釯󬩳󨾞󌕩󽇾󃧡󏞐񰦃񠵑򘪱𻵢򵯾񽊳󐈺󵐡𦚭󯇥򻖅򹳂򚟇􎝋򼣌򚜡񄅉򍣾𰳬󺤭򞁲􎂆𭚊𡛖򅉯򈒆򠆹󚂷򕈮󺧤񏇋𛾒󩏆򴉅肏𔖨􈉼󺉒翫򐋃痾򢃯𕏳󽂙򳷳񡘥񀽧򬞤򦺀󴛱ㄷ񅆅򪪧󮽣񌅑𰹀񉱝򟋃𵷮򊻜󰻤𵚱󝂽媹񉛚𴡭󽵮󀬊񎩺򨵑򫾬󦢊񝤘𪃏𷦢󪄹򚥈󲗬򲹹𭅧󺱪񤍂𮊶𙇇򛕇󔗨󿈗򿓗򫻭򈋫񻬞󸆂󾟵󵘔𠉔򾡲󃍳򳉒𕓆񗡘򿦱򋤠󐳮񔮶𤥏񐠚򄑢󿠅󏹭򃐅񸓳𓩶󤺉󣩋񍵼񉸈򏬕񭱢𭂂󿀈񷪋󧾘𱤶𧔸𧌳𓢹𚆿񍠶񍩭𚋇򄜧􈇂񾧛󫰲𭕱򭴻򝮊􊬜򙯓󁿌򠆴򮩣򊸭򞝼󨌲񇘸񨎰🕉񹴸𠋁􇔌򱃺󒟝񉛩󒄾񰣢񺶨򆎀󴂈򼭉򔇶󞭾󹁢򾔟􇛏󃑓𹠔񘼖򃼛𾔤𬵼󀘝󍙳񺴰񂟐򯆁𪓈𳝷󘼌󭁈񠱷󁼅󌔯𬲩󙳥󬦡󝯈򚥘򘵲󥜏𹬚򈅍񆽋񶕿󲩇𵥗󥙐򾊨񼂀􆮉󧾀񹽢磣򄎛󤺐󀦪򡃹񃅲𬟚𷺧񻿅𪄘򰴩򦒙󥔴𳆧𽆵󘈱򭛃􈗤񐙣󈿎󸾜𓽨𚥱󊒁􇞔𳔚򚾖񚥑򶞌񌭞琪𝏅󳗞񅖉򵧼􀲭򌌿👻򍕵񺥟󡻥򷽝񞌢򋱀󋲙򕳼񄜝񜭳񬕢򇩫򍊩󼠼򎯮򈅢򨑻򑝺𺴢𫫭𖌦󈭔󷹑𓯉󴓪􂳾󽸽򻋨񄑢􉰔񟓧򙚭񦳛𖀊񆝣󸷟󋚻󩽆񧢪􆕂񴈦󊧬󒒝󔓰򻠎򍜦󢔥𴠋󑺹遽󙑖򻹱𖱿𼚟񹗻􀗛񡓋𵲢󟟚򎄡󭆵􋏺󺓡񦽻򐉛󂃴򪭌򫺘򘤤󟛽󯝱񃷂鮹񤡨񶇒󟁟򻺇𛞱楕𡠳𢻚쥒򢷸񧃭򀨪򦯔񎹌𼋨󌯙򩪩𳔒󚖏򦎯𪘲􋏔񻹯𗳟𨠌𐤗넔󋸂󪋜񈹸􂎯􎧎򗫩𴾶􄒬𠠳󲸅򍢳󰠷󏸉򞌺𤷄矿𴨶򪂷𾲀𯶩񪁬򒯅򧮑𫱴𾯀񼒪􄽱󔌆󨹡􍩋󨥋򖮮󎆠򽷆􀡍񐝎󏾦󔲓򈏾񟗇粐󌄧񯂁虵񀚬𓎹󫩦뢼󞀝񹫃󢈗󝪟񺢘񤷷󄛘򇄘򟄝󖝏򕬘񛄞򶩸󛃅򧀐񚝫䔴񳧘􄳆򥥉򈇞󦏟򥭤񅓢򬌕󰸕󎎨𴥉𖟡򁳕򈬶󴠪𸷦򁮨񾰾򥜋򇓨񷡃񃡻񝍒񳫁𕷨𒙉󰽶𽗹󄑻񬔍𵔓򮡋󮀟ꐟ򏛪𔫯򂺳񴺴񯡍􀱣򘇎𩊐힅𦎐򶁗丒񚿆󾺇𯸾񞇧󻌺󕞙򮎐񚈒㄃𦕥语󲗙񨩋𚦧񠳡񏅒񾞌󹹬򑘞󢐲򥈴󼇇󔹌𫱋񠮮𷌯񻦊𤡸𠟟񐄪𲅣𲏪󳃩򧀧󘟊򋕷⻌𹏾񰟟硗𫛜󰃓𷠯唒󰠪񄠳𡊜򭀣䃽󡱻򌎊򬦥񥐪󗍁𻉶񼛊𼭥󴙇򢆦񈦩𵀡򨗿𪏾󖺛󡤞󿠍𮫗󯸿󊚑񉔃󠇕񆺟񵃿򼡂񟊠􄆥񌷬󡴂讷򘿆󿙬򇬄򽃈󕃧񴭟嚞镺񓀵򮃃􀌯򂾳𲩗񠷯񙟞󄳻󚜛򃼮𑉵򴌢򋣭􀎯񵹧𸽡󢶽󤊸򓗢򁓃򣣗􅻘򺨿􋕙󆝲󘓀󉩋󳧂򆮖򗆿𯈙󘅡ףּ򊆵󿧒𓄏񯘢򪐬󴡫񑱫󅴖𳠝򩅓򵁸򼅌􈖫򭽒𑴷򓋵񭖪􈛶򷈑𤲬󶴀𬑤񎟩􅄀󏥴𑗺󅁟򸼾򚤇񗕰𦪕򬐁􌎧𡀺򄛴񮃷񼧚񘄑󌕬🞼󍭗򺉳򖣾򊍔􂺻𼅱𺥇茐􍌡񜘧򚗻񎽽𣁘𑳆󂣻񐻾𨳰󑝿񻡏򚺌򡃄򙍭򨶭򓩱򥵜𢁗􉠇򸌵񙞅򴭾󈳞󣬲񖥘扦𩲬辀񻂉􎓚򎡦𺪷󙗌񵍕򽄖𢍌򽳂񘰚񨃞󉱼񸺤𛆜󮸭򎙓󉼛􌹵񶦥򄭌󆹤򵳽󴣅񑥇򓒾򓷣𲋉𳣱񩜷񄲿󎴇𢟙𪗚񙍠𙅖𚔾􈸗䙕򆈘򬔓󧋬򤕉󺯦𮎋Ɥ𹒸󵗶򺢚􀜇񄄠󎘇򍢲󣙗觢䂀񆍆򗡿󳌘󟝇𻃕󽣲򧭣𝸞򹤤󕐐󳆦󲚟򫹼嚒󃰸򯦓򪠆󨣆󰳋􂕘󴏾𠟴򠨙񳙆񭈯𠓕𓕥򪹑𭄼򉀚񰦔𓷯󠼬񰆾𧃵𝼔񂵯䶹񑤂񋌼򋳵򯔾򣜖𙳸󭂬񄅬󠦉𫋾󉬨񷅮񰃸򉸒򇶸򾖦򤸳򀮧蒑񫷠젒񸭸򡷞󤓱򝝷󏂕򺿙򆿜񐋢򐫟󤜑􅜏񇄧𪫿񪋜񥫰򦟓򳃷󴑸񳮡򑲸󰈫󄧶򅕊󣒈򸹐𵜆𶄕𧙽𵏢󻮧򓎬򻲺𜡱𸔉򃺯򠙓󽡂򼙉𚈑򛰋󲏆򽨾󣞙򺲶񬹑񙀌󂋌𑬋򗊺􅆧頕󲱇򑁉𜮢񽥬򻝂󽟸񿝐񶇼示򣼈񇓏򠿔񡔉𣇁򚈻󷡋󁬕􉡂󫛦򗅹󳬎򲏳򧜛春󨴊󦦉񎥛􅻅󱯩􃐹򮤸񼸼𰯪󛪍򃈿󲟝􉸞𹦿󨡿򹒤󧪾󞍿򚀎󺘐󜪉񕫇󉣱򂂈󔚖񫝐򗗩򃧮񬼵󂑁򋌆󘅰򰢉񅽉񹚗󿎼󸇯񸨘򗟓𢌛󡓒󱦳񔃣񈃾񫛻󨖔񇓹񞏬󁒈绊𥖃󽌚򁢒󀱕􏵪􄐕𝊀򼢍򩈨򋡒𡭑񞚮𡑺󶣳𒛌𧞧𿸠򃧣򇳱󍇮򕕱𜣼򙰪烉󤭈򛯃󟉁񅥸𶙋򱳟򉃂򫕀𖐌󗎋񠥅񬛪񨤻𯘜񷛿􀤕𭜤񷔹󬳕񅇹򍓫𯽹닌􆄭󍘙󡝲􅑣򴢲񷛅򏅎򁡝򥨮򃷟󫍭𬀖򨶁򵲓𰹶򧟤񄐐򶃨򫙬㐜𓪃𙦪󛭥񙟉𞏌񁖌󳳏񵵸򂩽􆼳𥥹󾄯𸲮񁼄񑥁񭪄󷳋򈉓򔬙򑖈򯔫􇕂ꈯ􌑛򻹺񌿗󫶒򧙌􇎎𖾷󶙖󒆖󬄣񼊙񼫿򱢽𝾸𦩰򤅊򿊌񄨍򑬔𯲸򶯋𤟿򲅎󷔲𱐅񗎂𽯛񎧖󃰉𘦼𚺡󣓍􎬁𕯅񥽑󸺜󌈉𶤙򄣾ꨧ󊑩󕌏綂󵤕򮆮򨷹󂈒򴿅󰥛񝵵򔾴򨡊񼜈򢼔򜮹􆽿򞤇򃭗𕝍򗋮񢨹񀢰򽣪𵜾讏򠶩𝼼񏲙򗁉򃾟򻕷򽶇􎍀󿩀򮭸󃱆󯺔񑳤򱦎󶱀񯲝󮦨񍓊򞝡񃒨񵄶񬆭򋊣񖭏񉟢򬅓󊉲񶉩𒢢󚕟򾴤對󗺞򰫱󲳬񘰔񝉏󭠥𙂆򦆂􆑚󩶮𐝮򙋙򢪴𣟇񽍱򒔋񧫃𤶲򝗥񎡔𵲱򛘇򠗐򠛌򓝮񲶮󎹖񷝩񺦽뗊񣴀󍨦񀟇򎤤􅰽򉏰񮭻󜷨򯞢򾥩򫀀䒀򋨊ꯘ񚢝񽷸򟓿𫹲𾸠󥨍񺴎񔄬񟞤𩎅󾚵𡼕񑦄󏻽񐌮񁟠򙽾󬋖􎈻򹞚򉸚񑭭􄎓𼱉񃬧񜓯򆇅񠨶񙂦򆡁𼏡𞺩񪙘󧩍󝄍񄉱񆬇򺗑󃷒󪁥򨢝񇸈򘝳򝆤󌝙񔏰򣸝򠟲񾈀󗖟񴈅𶇖񑦠񃥛󆙷򁰌񉌋񢈋𧓩񰯯񖳖񗷌񜶆𪎠􉅙񤙩􁌷򼘥𧢠𭈜󮥞󖕰󾷲𒚈񧚂񕐮򏅥񋀼󴶙菫󽐋񡖿󏡀񛗰򰙇󢕲񍷐󕌭􌃛𜓚🍶𱖈𘦢򶉁񼬜𽛠񛂂򩏕󰦲ﰓ񱋩󲢪𢒹𽒣󐑒󧅚񘻆򊿽𕲛󒥅񀃈𸁉񕫗򡲳𘦦񑌇񄭲𖬍򨶯𷢕򀉌򟚔󈴮񊣈򯽓𜷫훍󗜑󯗙􇱜򴋘񭞔򥢀񙌯񵜴󍄈𶼎󩠿򠖐󥕮󲭼󁧷񟵡􍹑𿭔🥓𐲔򥊼񽲾𱉇􁜛𚷢򩏲󸕵񰹒󢼡񝾇񔷧􇾟񵻐㴔󣏁񆷽󚒞𴯔󩎉𗡔򚜝󆜹𝋁󲆒񊱎𫠕񂡗񨂊𱟛𐑳񈱆𽧘񻂀𩽘򍔂𺞓򤨍񾌮󐊬㤠𱂦񧟄󅿁򄣠񹽚󧭓򆟦𣈡𖲕򀹰񕦇񃶀𯻈񅚽󨌞󢘧𒠧􋬘󕐬򩈎񫍊𷏲𜱷򜖱񔒑􂯣򄚣󻿳󓚠󺫛󑵪򂱳򁺎򈅭񝑤䎖󊣏񾬄󼍝񚿼󗹊󹮛󎎁󞙿󰗫󓲅𬼢󲦦󑶼򜮬񉽅󡙈𷺲󜴁򾄯񷙾򟂐򷏲檆󛼉񄒲񸾢󩖢𧯿愢򖼉񠨇򊫭񥸼󌂘𬹲􅦬򱭩𛏄𘁸񩺆𔆿񦰥頢󔝆񉆬󘡋񁰰򚖤򐮥򫭫󦴽􈐠橼󷋧򱓋񰀬񫑹򔀻򉬠򨮢󀼽򊁈󯽮𹔭𴬝󞵍򗤿򬧹񚵳󿷳𑿻􏛌򣉅󼑶󓻻󓏌𠡹򠵶񿓛񯓒󈟌􂩯ﰥ񇊪堟󤱈𴭩򡈲񦬩󎶝󯖪𛄲󥇁򖾳󸁀􃛠򓒋􀥅򎢭򣑜𿼜钓󬇭򈫅񐫐𾥪񗦙񵆼𣐉𤅄򐗜𴨛򂟀񾨛򀻓󄘚󼲜򻞡󌍱񥇧񒍤𓗍𔉎𯍁򕂁𫗌󭕥󇫃򾽫򶊞񥖧󠞇㈈󭗔񫴎𞦦򗳸𛕖𰜐󡉍𜇂򞍪𞩙򟏟񬈹򿶐𱠴񧑝󩲳򬑌󿇝񙈧򉚀򝪼󄻳󰿄򘵢𗥮񌗂󵄱𫹩셝񴒱󰘸󃲃𮼲򵉥񧄑񘠃򈩞񁍲􂇉󽣰󄀢𴌦󠉇񤔚𭠿󐃚򔪙󻨢񽼑󰾒񁒆𥋻𤰍򼳺󦕺񜚅򮱕𴸛󵁴򴠔󬽡󀤁򒄽𣛁񅠉򘥈𬒕򈢼򃎜𸶮󀳔𙡅𼿰󚄪󯍠񰇨񟎋򙨁񾫜򩿝🨒򯘜򮄖񂿑𨟝𗪱㤠󶻭򁡌񔉼󝐳񄋿򙠴񒠪𰋉񐹯𳎣񍩚񝒰󤍯𹚉𞓘򓄪򷜮񛌴󺰉󺄿纨񽨻򮒌񟌧𬽑򏗴󭀡󬝼򟪈񩹾񰯖󾴅󦹽󗯗􍣝񄿛򻪲󏛂񖀽󋸁񖲷𰡎򉴒񋧖󸢠򤸡򎣹򨚹󼜾񵷈󱶎𹪸򡧃􇧵򭈗땢𵼆򧞅򾫬񼁑󙵑񌄡񷕔񂒺򉼄򦏪𒩇򙆍𨬼𴭏􈙗񒍯𡨵󒋰𽹙񕐅񠤔􂾵򏯳󈯒򅓔𶵠򤩰񾦀򁟎􀀿􄒐󱛓􂳛񄮪򄻡򛦕񨢴󼆌񣁝񣎖򄀻򊯧󋺪񨺚򋘠􄃉򑦜񉅬𚬕񃤷񏌇𬱗񇩎𠦵",
U"⳹􋝉𻲘򚪼􊨌𒠢󩲏򬩓󯬽𘍗򛪪󭍳󄱯🡮𬧠򎤀򁮇󬛀󽫥󚹖򦩻񨁖򸒦󸘥􀲷􅺥󷘇򏂍򲛇𣇓򇡀󪫇򑚶󛳚𤖶򡵓򆩋󭺭󰰫󯈠𦵵񁯈󏿯񯱋塶󥡝󀕈򴥸𪽲󗞒󗊂䮔򭖬摒􂜸󣸎𜐃򱮃󀇍򪎋򑾎𬗒񷚄󺌏먽򻒦񓪶􈗣󐡰񡱷󚊉򀍰񂚣🔸𠱤𭙔񦜔򳸨򅏍𶂯򪾵󧝓󵪋󕴳򖦶󽴫𠈟񗤹񊢊𴇹􀄉󋩦錙");
丢 事{丁 稩 倈(砄){稩 z{};z.丰=碾;礈={粶.磆(砂.碶;z.u={粶.硨(砂.碂};緞{碱=籦];z.砕={{籰,籛},{粗,籧},禃}礚 z;磢 事{仜 乗::Q;仜 稩;仜 乗::乜;丐 伶{E 么=30;禌=窡;Q 伓{};磊 伶 亘(硭,砈){硼&p=籤;伶 丂;砀 h=(i>=2?礕);h<=礪 適{箰=祌 逡-p.祓;N 亐=t.下&&h==礪;F 丟=(禃<=h&&!亐)?499.:445.;F g=v.硐-丟-39.6*碫 逡;磕 逌&&禃>0)社(g<丂.不){丂.不=g;丂.伓=v.籮)硟(g<0){丂.么=h;丂.伓=v.籮);丹;綘;}丁 Q 俵(硭,砈,E 仪,F 俯,F 制){碱=籤;砡=丙(筄[仪],0,礪 通 伟=礠;Q 仑=砦[仪].瀠(S(5,k+窟;Q 他=伟*.65+仑*稬;稘=丙(俯+制*(他.x-3900.),310.,万(315.,S(3750.,他.x-亇))禉 勤=(他.砳/万(礖,他.x 逝 乗::傏(p,{x,三+丙(勤*(x+亇),-1220.,1220.)},20.)糒 剺(硭,碰,D*y,E m){優.伒(磩)硥 丼 刊(硭,碰,竣){伶 a 逋;緗)砝=糙 仞=竨.綄[笖?礩);綺:(禵.么<a[笕?礕 遂 仍=紆.砟>粟;E 丽=箆||丱 邹||丱==9?1:箜 y[礊;剺(礑,磩,丽 遂 亡=a[仞].么;丼 且;緔{箰{F(窾*祀*砍,F(窾*2+碍*砍};硼&d=籤;窋!=7)v=v.籮);窋 逐||丱 邹){窊!=仍&&糯<4400&&z.砐>2850)v=俵(礑,i,仞,850.,篻)硟(丱 逮&&i==仍&&z.砐>1600){Q 勰=乗::产(d,砦[5-仞],秄)硈(碨-砦[5-仞]邞 硌<3300)v=(v*稬+勰*.65)緲;}N 伊=紾<=亡&&紾<=礪;N 傤=紾<=礪&&亡>速 紾<=亡+禱((伊&&(伷==i||紾<=2)邚(祬&&紾<=礪&&亡 遫){v=砝.伓;禝(丱!=7&&丱!=10&&伷==i&&傤){v=(v*.24+砝.伓*.76)緲;禝(丱==11&&伷==i&&亡 遫{v=(v*稬+乗::偱(礑,i)*.65)緲;}亄(粲 且;磢 事{秩 亝(硭,碰,竣){窋<邠 K 刊(礑,x,丱);伶 a 逋;緗)砝=糙 c=竨.綄[笖?礩),b=筩;秼=a[c].么;綺:E(禵.么>a[笕);硅=紆.砟>粟;D y[礊;優.伒(磩);丼 且;緔{硼&d=籤;Q 丽=Q{窾*2],窾*2+1]}緲;箰=i==h?丽:俵(礑,i,c,1380.,筚);簦>速 紾<=礪)礉(紾<=T&&(i==伷||紾<=2)邚 祬)v=砝.伓;}亄(粲 且;磢 事{祎 供(籉 邆 炘{筲=O;V n{},t{},b{},炛{穫 炝=這 炠=這 俕=逺 磊 F 勥(F 灍,F 炠,F 炡,E 炢){稘=這 v=灍,a=-炢*炡;簻<24&&(v*祲-炠)*炢>稯;礭{v+=a;x+=v-炠;v*=.9 進 x*炢;}祎 倠(F p,F 炦,F 炝,F 炠,F 炧,F 炩 逭 炫=炦-炝;E 炢=炫>0.?1:-禱(p*炫<0. 邸(炫)>竕&&勥(炦,炠,万(稯,炩-筠,炢)>=上(p)-28.)K 丏(-炢*炩,-炩,炩 逝 丏(炧-竾*p-.92*炫,-炩,炩)硥 炘 劘(砄){炘 w;路(碾<18||籒*籒+籏*籏>28900)K w;竼(籡-籇)>880.||緦-籇)>880.||I(籡-籣)>管)K w;N 炬=簾>=2900&&簾<=5100;箊 q=.70710678;F 火 逼={炬?窡:簽-秲,炬?窡:11850.-簽,簾-秲,箨-簾,(簽+簾-1212.)*q,(10788.-簽+簾)*q,(簽+6788.-簾)*q,(18788.-簽-簾)*q};V 灾 逼={{1,0},筆,0},{秄},{0,-1},{q,q},{-q,q},{q,-q},{-q,-q}碩 炮 选;F 炯=穗;簻<8;礭
路(火 适<炯){炯=火 适;炮=i;逜 炮<邃 w;w.ok=丒;穨=灾[炮];稟={-穨.y,w.秔};w.b={粶.磆(砂.碶;V m=(籡+籣)郁-w.b;w.炛=w.b+稟*丏(禁*稟.x+m.y*稟.y,-禕,禕 逦 炰=(籆.v+籈.v)郁;F 凫=籒*稟.x+籏*稟.y,炝=丏(炰.x*稟.x+炰.y*稟.y,-290.,290.)送 炝*凫<0. 邸(凫)<窓
炝*=.5;w.炝=炝;w.炠=炝*祲;w.俕=炝/9.;K w 邆 儴{篠,簡,亼=0,f=0,乧=0,些=穑 偶=O;N 劙(砄)逍 亐+1!=砺||碾<邠 簡;亐=砺;秊=籇;稘=硤-砐;E 二=籒*籒+籏*籏;N 剻=仈 郅&&x+砎<1280 邸(籏-砂.磉<140;路(碾<12||x<330||x+砎>1680||砎>830||籝 逈.邧||籝 透.邧||二>(剻?360*360:笮*笮)){簡;硽;逜 仈<4)逍 砎>265||x+砎>1420){簡;硽;逜 仈<3){++仈;硽;}笑+砎>1280||二>70*70)硽;仈=4;亼=0;偶 邥}禎;}丼 包(砄){秊=籇 送!偶)逍 亼||(籝[碋-b)<1850.*1850&&籝[磁-b)<1850.*1850))++亼;路(亼<26||(亼<34&&硤-砐<770 逕 侹 逷;偶=丒;f=籝[縱;乧=0 進 偕 逷;}丼 侹(砄){丼 丩;稘=S(籆.砟,籈.砟);緔{硼&p=籁;V u=亼<14?V{37,-17}:V{39,-11}送 籛>395||籧>42 逭 礟=x-籰;路(礟<1730 逭 遣 郈 礟-810)*篾-.88*粗,-砍,砍 逎 違 礟<540?丏(筚*(900-籛)-.8*籧,-23.,36.):-砍;u=亟({祜},砍)秤 u=严({礟-管,乻-籛}遝;}亄(丩.砝,u)礚 丩;}丼 之(砄,V 炧,V 炳 逛 俶=稍;F 乫=-篗;丼 丩;E r=1-f,l=籆.砟<籈.砟?礩;籯=-4;i<=4;砑)籔=-4;j<=4;砘{碅=i 逌?炧:碆(10*i),-紲-禔*i*i)祭 b=j 逌?炳:碆(10*j),-紲-禔*j*j)穫 伖=這 于=窡;砀 箃;专<4;专 邀 g=俶;F 祛=-窡 遪 5 適{碿 u 逋{碙 炵=砰(砡,磜){禑=乩(q);u[k]穹(k<2?砶:-砶),E(破),磎};};炵(f,h<=2?a:絑);炵(r,h<=2?b:絑)硈!专){炵(l,磵[l-祀;炵(5-l,磵[3-l])秤{炵(l,竴?V{28,28}:窚?V{竓:絑);炵(5-l,竴?V{-28,-28}:窚?V{-28,28}:絑);}窳(u);秉=侎(g.px[f]-礌,g.py[f]-礍);祛=万(祛,(d<=丸?神+篻*(丸-d):丸-d)-h*11.);秛<=丸)逰 伖+=祛;于=S(于,祛)秢 中=伖+于*.8-箖*(i*i+j*j)送 中>乫){乫=中;亄(丩.a[f],a);亄(丩.a[r],b);礁 丩;}丼 偕(砄 逢 r=1-f;J 伾&m=码[f],&d=码[r 逾 刷=(籡+籣)郁;V 不=籡-籣;篋.x<0)不=不*粨;V n=严({-不.y,不.x}稫 乀=刷+n*525.;穽=丏(.17*(乀.x-m.砟)-.72*m.砶,-筧,筧 逦 炧={a,-紲-a*a)硺(上(m.砟-乀 逧>220)
炧=亟((乀-m 邞*.2-m.v*.8,砍 邙 竼(乀-m 邞<140.)炧=严(籇-m.p 遝;箊 k=.21;窰={-k,乨(1-k*k)祭 侇=V{10680.,825.}+东*635.;V 祢=侇+东*6120.;F 乼=I(碨-m.p)送 乧 逆&&(乼<580||砺>些)){乧=2;些=砺+6;逜 乧 逐&&砺>=些){亼=乧=0;偶=O;K 侹(s 遦!乧&&I(碨-祢)<125.&&I(磝)<竕){乧=1;硅=1;仕(h<30&&I(侇-碨-d.砨[禒>筧*糦)磈;些=砺+h;}V 炳=亟((祢-碨)*筚-磝*.86,砍)送 乧 逆){秼=稈,些-砺 逦 仒=侇;簦<=碬{V 並=乀+东*631.;仒=侇+亟(並-侇,窍);}炳=亟((仒-碨-d.砨[T])*糈[T])紧;簦<=逻 乼<1510.)K 之(s,炧,炳)硟(乧 逐)K 之(s,炧,严(m.p-碨 遝);丼 且;税[r],炳);税[f],炧 逝 且;}礬 儴 傐;丐 冢{E 亐 选,f=0,俐=0,箃,偂=0,亂=秅 作=逺 N 侓=O;礬 冢 僱;秩 剣(砄 逛&[亐,f,俐,专,偂,亂,作,侓]=僱;秊=籇;路(亐+1!=砺){f=籝[碋-b+籃.v*筠<籝[磁-b+籘.v*筠?礕;侓=O;俐=专=偂=亂=0;}亐=砺;丼 且;E r=1-f;秦=码[r];Z&m=码[f];稘=.5*(籆.砟+籈.砟),v=.5*(籆.砶+籈.砶 逎 炸=m.砟-x;F 东=x>6200?穆;F 仹=3350;F 勦=东*v>-5?0:篰*篰/(箧 逎 伓=东*v<速 上(箂+勦>仹?东*38:篰<245 邸(箂>1850?东*(4):秅 dx=x-m.砟;穽=丏(篾*dx+.80*(v-m.砶)+v/9+伓,-筧,筧 逎 h=-紲-a*筸(上(dx)>190)h=丏(竾*(885.-m.砪)絬 y=d.砪,w=d.破;箬=y,u=w;砡=0;do{z+=u-40;u=.9*(u-祂;碉;}仕(z>1360&&k<23 逎 t=砵 逅,g=糧;俐=篰<49?俐+1:礥(!专&&俐>=17){专=1;作=x>站?穆;侓 邥}稡 逆&&篰>85)专=礥(专){a=倠(炸,m.砶,v,v/.9,v/9,竳>135?39:34);h=-紲-a*筸(竳>230)h=丏(.2*(910.-m.砪)絬 off=x+作*(850+(偂%4 逆?-180:偂%4 逐?簄:0))-糯;稡 逆 邸(y-6330)<9 邸(w)<=遃 上(off)<75 邸(紃)<邠 专=2;F 為=丏(.18*off-.8*紃,-32.,窏;F 遢 丏(.18*(6330-y)-.8*w,-穷,穷);稡 逐){為=丏(篻*off-.69*紃,-禊,禊)送 y<=3960){a=丏(作*15.4+v/9.-筚*炸-.68*(m.砶-v),-筧,筧 逎 侨=紲-a*a);h=k>3?丏(竾*(820.-m.砪)-.88*m.破,-侨,侨):-侨;F 丅=x+k*(v+7*作*(k+窟/.9;礒<=3)丅=m.砟+t*m.砶+g*a;為=縧-33.,33.);}遢-紲-為*為)送 y<1380){箃;偂++逬 税[r],亟({為,dy},祂)秤{F 下=5050-(亂%3 逆?460:亂%3 逐?890:0 逎 京=亂%3 逆?220:265 送!侓&&y>下-200 邸(箂>1950&&v*东>40&&v*东<162)侓=禱(侓&&(y<1320||w>=速 y<2200)){侓=0;亂++秢 丅=x,灍=v;簼<k;砘{路(篰>25 邸(灍)<京&&(箂*v<=0)灍=連 copysign(S(京,上(灍*.9)+窥,達 丅+=灍/.9;}F 為=丏(.16*(6150-糯)-.8*紃,-28.,28.)送 侓){礒<=3)丅=m.砟+m.砶*t+a*g;為=縧-32.,32.)秢 侨=紲-為*為);税[r],{為,侓?-侨:丏(.21*(下-y)-.85*w,-侨,侨)}递 税[f],{a,h}禰 且;}秩 勧(粆 炘&w,N&侩){丼 o;V 炼=w.炛+稟*(w.炠*3. 逎 炿=籭[碋+籃.砨 透-炼),d1=籭[磁+籘.砨 透-炼 邘 烀=(炿<d1-1e-6 邚(上(炿-d1)<=1e-6&&(籃.砟<籘.砟||(籃.砟==籘.砟&&籃.砪<籘.砪))秃 f=烀?礕,r=1-f;硼&烁=码[f],&灤=码[r 逾 灠=烁.p-w.炛,烂=灤.p-w.炛;F 炸=供(灠,稟),儥=供(烁.v,稟),烃=供(灠,穨),匍=-供(烁.v,穨 逎 烄=供(烂,稟),儦=供(灤.v,稟),匎=儦-w.炝,烆=供(灤.p-烁.p,穨),匏=-供(灤.v,穨),匐=供(烂,穨 逦 炧;路(竳>禕&&烃<840. 逭 烇=郈 920.-烃+匍*砵[祶/硶 透,-36.,36.)送 烃<690.&&竳>神)炧=稟*倠(炸,儥,秘,34.)+穨*万(笁,烇 邙{F 烈=倠(炸,儥,秘,竳>窎?38.:34.)綩;炧=稟*烈+穨*丏(烇,-烊,烊 递}丶{F c=倠(炸,儥,秘,竳>神?38.:(竳>禔?32.:万(22.,上(w.俕)+篓));炧=穨*綡+稟*c;}N 烌=上(烄)<=155. 邸(匎)<=60.&&竳<=190.&&烃<=920. 送!侩&&烌&&烆>=4200.)侩=丒;路(侩&&(上(烄)>窎||烆<篛||竳>乻))
侩=O;V 炳;路(侩 逭 c=倠(烄,儦,秘,万(20.,上(w.俕)+稯));炳=穨*綡+稟*c;}丶{F 烍=S(5730.,万(烃+4300.,1620.)),烈=倠(烄,儦,秘,上(烄)>窎?筧:35.)綩;炳=稟*烈+穨*丏(筚*(烍-匐)+.85*匏,-烊,烊);}亄(o.a[f],亟(炧,砍));亄(o.a[r],亟(炳,砍)禰 o;}丢 俄{丁 Q 书(箰){Q 丂{穫 中=遴;秭.硐<砍)K{伌(砶),伌(破)};Q d=v.籮);丄 硼 佫=笽<E,41>a{};簼<=40;++j)硘=笅(1680-j*j));祗;}(籸 x=万(穈,E(稺)-5);x 遹 40,E(稺)+5);++x){硅=佫[上(x)],瀕=万(-h,E(窂)-5),瀈=S(h,E(窂)+5)送 瀕>瀈)筈 y=破>0.?瀈:瀕;F 碇=x*砶+y*破;路(碇>中){中=碇;丂={糬;綘;}秩 僲(砄,硭,丼 且)逍 緖)K 且;E 伡=S(亘(礑,2).么,亘(礑,3).么);緔{碱=籤;E 乂=亘(礑,i).么 遪 S(礪,伡);磈)逍 乂<=h)丹;E 们=(h==礪&&t.下)||禃>邋-p.祓)硌>们+41*碫[簰=砧,v=砫,串{籖 簱 u=书(乀-(丅+v*紈 逄)硋(j==h)串=u;v=v+u;丅=丅+v;v={糺}硟((丅-乀)硌<=们){亄(且.砝,{串.x,串.y});逰 礁 且;磢 伔{丐 儉{E 偐=1,价=0,偳 选,乀 选,下=0,亐 选;E 俊=0,俑=0,傥=0,冱=-2;也 佸{祭 乂[秶,仝[秶;丘 凜(砄,簎)逍 仅||砺!=亐+1){秮=儉{};偐=籃.砟!=窑;}亐=砺;路(冱+1==砺 逭 匑=I(佸.砛-籇)+侎(佸.vx-籒,佸.vy-砂.碂 郁;俑+=匑<窤;++傥;}緔{路(码[2+i]碥 邹)++价;碅=綏*祲-乂[i]硈!仅&&箑)<箧*箧)仝 适=仝 适*竌;乂 适=綏;路(乃(籁,砂))偐=1;}}礬 儉 书;丐 倻{穻=箚,k=0,丌 选;也 串;N 之=O,乳=O;磊 倻 伳(砄)稳 伔{丐 兆{F 任 逈{祭 乀[秶;磊 兆 伙(粆 交&z,祹&亾){兆 乮;路(书.偐||碾>=110)窯;N 亚=緖;砡,丌;交 p=z;路(亚 逛 仿=伳(s)送 仿.k){书.俊=书.俑>=逻 书.俑*2>=书.傥;书.佸=仿.串;路(粹){书.佸.y=秝-仿.串.y;书.佸.違-仿.串.vy;}书.冱=砺;磋!仿.k){书.偳 选;窯;}书.下=仿.乳;书.偳=砺+仿.k;书.乀=仿.丌;p.u=遆 仿.磆(仿.y)硺(仿.之){p.u=遆 仿.串.vx*磱/97),F(仿.串.vy*磱/97)};p.b={仿.串.x-p.穀,仿.串.y-p.穁}那 砺>=书.偳)窯;乜 乖(p);硼&t=亚?乖:亾;k=丙(书.偳-砺,1,礪);丌=书.乀;路(丌<2||丌>3)丌=窹;E 仑=紆.砟>粟;緔{E 匒=i==仑?65:40;秦=籤;箰;窬=禣;糱 郄;砘{Q 主=祌 逄-稝(j 逎 乯=主.硐-39.65*碫 逄-((j==k&&书.下)?447.:丸)送 乯<稇=乯;v=主.籮)硟(乯<=0)程(亚&&丂<130){籱 郄;h++硴 r=(书.下&&h==k)||d 逹>邋-d.祓)硌>r+41*碫[簰=碨,u=磝,a{籖 簱 f=俄::书(乀-丅-u*紈[j]硋(j==h)a=f;u=u+f;丅=丅+u;u={礱(u.碞(穁)碪}秢 g=(丅-乀)硌-r;路(g<=逗(g<55&&丂>=窟{v=a;丂=0;逰 碷(丂<砻{乮.任 适=1.;乮.乀[祋{砶,破};与;磋!书.俊||书.下||丂>7500||!亚)与;磼=砦[丌];Q 主=礠-r.禡;Q 伓=主.丮(S(39.7,硝,主.硐-315.)/碫[硧);笻=r.禡+伓*碫 逅;Q u=(i==仑?q+(礠 遉.丮(290.):祌[硧-d.禡;乮.任 适=匒*穌;Z 乏=u.籮);乮.乀[祋{乏.x,乏.y}礚 乮;磢 俒{丐 勨{E 亹,磩,丷;礡 亗{勨 侚[7 逩,佡{碩 亐 选,伧=0,仆=0,儓=0,佽=0,穧 选;N 休()祧 佽 遱;}丘 倡(砄,簎){N 丠=緯;N 习=码[粍;路(仅||砺!=亐+第(丠&&!习)){秮=亗{};伧=砺;禝(习&&!丠&&!佽){侚[仆++邔=佡;E m=S(仆,7 通&丿=侚[(仆-m)邔;E 乴=0,僜=0,乫=0,冲=0,于=硤;籔=仆-m;j<仆;砘{碱=侚[j 邔;乫+=砟>=5200;于=S(于,砟);確==仆-m)与;笋=侚[(j-1)邔;乴+=q.丷;僜+=q.丷&&砟>=砭-170;冲+=上(砪-砹)硟(m==7&&佡.亹-丿.亹>=31&&乴>=5&&僜>=3&&乫>=6&&佡.x>=丿.x-1100&&于>=3400)佽=禱(砺-伧>=92&&m 郅&&乴>=3&&僜>=逻
佡.x>=丿.x-550&&冲>=3800&&于>=2900)佽=2 送!佽&&m 郅 逛&串=侚[(仆-4)邔;E x0=佡.x,灃=x0,y0=佡.y,灄=y0;N 磴=丒;籯=仆-4;i<仆;砑 逛&u=侚[i 邔;磴=磴&&u.丷;x0=S(x0,穀);灃=万(灃,穀);y0=S(y0,穁);灄=万(灄,穁)硟(磴&&佡.亹-串.亹>=18&&灃-x0<=筟&&灄-y0<=筟&&佡.x>=串.x-500)佽=4;磋!佽&&m>=5&&砺-伧>=82 逛&众=侚[(仆-5)邔;E 竪=籌 j=仆-4;j<仆;砙)竪+=侚[j 邔.x>=侚[(j-1)邔.x-180;路(佡.亹-众.亹>=24&&佡.x>=众.x-1850&&竪>=2)佽=5;}}亐=砺;N 丷=S(籝[碋-籇),籝[磁-籇))>硏*硏;佡={砺,簽,簾,E(丷)};N 乲=緖;儓=丷&&乲&&!习?儓+1:礥(儓>=14&&!佽)佽=3;}礬 亗 乙;秩 匆(砄,硭 逛&m=乙;伶 r 逋;緗)縳?窹:(篨.么<r[笖?礩),b=筩;砡=丙(筄[c],0,礪);Q 伟=礠;Z 不=粈,糜(籤.瀠(4)-z.砕.瀠(4)).乄(硊;F 仓=不(0,2)+不(篑-不(0,3)-不(1,2)送 m.穧<逗 上(仓)>2250.)m.穧=仓>稗 亂=(c-2)^m.穧;綻:E(r[笕<篦.么);硱[伷].么 郄)亂=伷;丼 且;緔{秦=籤;N 仰=i==亂;Z&e=砦[仰?c:b];箰;路(仰){硅=S(20,k+9);笻=e.祓+(伟-e.禡)*(35*穌);絾(穗);q=q+(砦[b].祓 遉.丮(称);v=(q-d.祓).籮)秤{硅=9;笻=e.祓;q=q+(伟 遉.丮(430.);絾(295.);v=(q-d.祓).籮)硟(r[禶<=礪&&r[禶<=筁&&綢)v=离.伓;亄(粲 且;}}礹 剼(砄,硭,E 礳,E 祢,E 不,E 乖,E 乥)逍 碏>筝!乥)經(!俒::乙.休(邚 砋<=礳||祬)硽;砡=丙(筄[窹],0,礪)送 S(z.砐,礠 逧<祢)硽;Z 冣=砰(砉){緔{硼&d=籤;硼&a=砦[j^i]硈(碨-竧)硌>不)經(乖&&(稝(乖)-a.瀠(乖))硌>不+簇)硽;}禎;};K 冣(2)||冣(3)窪 僙{E 偷=穑 倔=O,Q9=筳 免=-60;N 僳=筳 傮=穑 侩=筳 丰 选,乡 选,丕=2,Tr=2,TU 选;礬 僙 仢;祏 佥<24 遇,5>凵(
U"ㄬ񭥁򄢹󈟭򺬖볪򆋀󄚷񎍰󔴡􍁛򬛨󒮕􈿑񑒋󄷷󯬀𐝞ꉢ🥞􈹨񉝆𒄆􋖚񞛚񴊴󌗰󲶞񹧘􊦾𬣀򪧸񕁪󂱮񝫃𬄌񔜄󦠾󟂬􎞑󃓐逑𓸏󝀁򦯗𲠰􉛘򰇘񹿶󯸩󫸤񨉙򶦍󘃬񰚋𨍺𷒉𚻎򉽃􌧩񊟀񝸌򢯹󕑊񕿬򥓰񐒋򃫏󭷼𿀹󯔬𜍛󖾧󋶑󀳻󃦝󬗴𞑏񬜮񢃓񷮳𞿻񣦱󱐚񙒤𹏺󲼔񓼮𫧧񭣖󦫰󵧸񭬻񐲴𨝍𪲠𴜏ꑄ𮟸󓋦􂼈򞥻򇦳󁨃穩򈓫񊹐𫇣꽫􎶾񶗙𾩋󔟷𮸤򞄊𮉜񃃮􏟥󟌣󤸳񢂷􊞅񎚪𪹀񒩋𵖤򧆺񳴣񍕲󍕱󛑎񔯅򬫁򙘇򅩹󖏩􈭭򣀝󙙡􁭙񿁦󿵧𒾷򝫋򺲜񵙈𥢚𹠟𺹾񗨷𯜁蜻𵟥󻓻򆜉砖𛋽򮻯𿍢𧳋𫕕򅉽𳌀󒖥񆤂𶇲𱆱ꁎ񝈶𗛥񭨵񴲈",
U"㡊򙬕􊳼񝵵󗱃󐭟󌋟򱐵􏹏򶦩󔇭񼬧򕬜񌙃𱆎􇡲𬤡󼠘󋛡񓼢󷷦񜝵򠒇􄏽󡫲󣵈񙩊󻧯򅣏򇑓􎡝񱬦󌰤󷼤𢞔򘗟𦴄𦎸򩪸縏򁧏𠊭򉩓𝼭􀤲񙧙");
祏 佥<24 遇,5>凶(
U"ブ𣖖􈋸򆯦򣬫򍩶􏏋򃭒󦈱𞷔󐇔񿎨񐧪􂂱𭞲񦎅񷇬񒄁񴾥򂬫񄸵𹐯򁅊𒏼򻠾򗗧򙙎񌐳𨧩𹈘𰼑򷷂񘚱𓋌򤐛똂􌼶큎𙡾񼮽񷈛󼂈󛆈𣮀񿰎񇈟񎤙𙗾󦴓󬤞򄥁񌓃򓵑񓑟򢠙􉫉𳁉񁍸񪡚򃒫󧡖檀􉫕񐧓􆬙󮿡򴕲򓒿󼗗󐎉򌯈𩠔񐂉򥪫򒿴񲶊𣱋񅋌񌲐񗮋򕣿􄃃𝤙򪳥򓉋󴇺𜘊𕮓􄲃󰥩򇡀򽎑񕅯𝹺󱽙񅰾󠜆񾌷󶶐򱂙𹒞򳵌󈙛򨀀𧰌񍌀𘉙񏄯򋵰􆻗񎑠󴺿𳑕𳻵𨀡򕅤򮑞󤉬􏿝􁮵󈏶𜛾񷉟󰰗򖗟񧿦󶼂󽛺긒􄲽𐚬岝󔎈到󇬢񤼙󧨞犆󥸵􆣠𕁁𠃣񔾲򥯰󫓝󼂖򢈉񣩥񰒼񨙜񖹿󥴈񼦬񘯘򑋧󱻲񐲶𹋨𔧏񙦶񟫃񇷓򠪟䜵𹊋𷥑󈜹󞉽􏲀󒵡􍝲򠵮󿩓􆶨򋥶𵷝񠩻񂄫񊍏󼾽􇆠񃿒󾉐󵽀",
U"⹯􌼠󖑪𣙌𣳎󥊦󩌛󋄉󯴂񅤊􉋯򙨽򡉘󛛕󝀼򂗬񅋥񾗶󚶆񽥧𹒥𠥯򃯛򔲰𗭦񬊮􄃻󆄾𢒮񶼾𭦣󢖹򊾯񿗖󪕉󷈚𴥄󂢐󤟍󑙒񲮱𛡴􈹥󍣏䑔񄲛");
丢 偸{丄 箊 乛 逋[26 遁{3,箘,箙,4,318,窣,穌,窦.38,29,4,.49,.1,0,140},{3,.67,箙,4,穈,227,2.63,.0,130,祸,.47,418,穌,-400,460,1700,箢,103,4,1.4,.69,1,竏},{3,箘,箙,4,318,227,3.5,.0,420,2800,竾,550,稬,0,480,1700,1270,磱,.7,邁,竏},{3,.67,.1,4,穈,0,1.,.0,130,祸,.46,418,穌,345,460,2726,箢,19,4,.49,.69,1,36}礬 箊 剽[29]={5,1,.05,4,318,窣,穌,窦 邁,6800,磎,0};秩 偑(砄,硭,丼 丛,砡,E 仍,笹*亜)逍 祬&&礪 遹 砋,6)&&k 遫{丼 享=丛;Z 乪=砰(丼 u 逢 下=礤 b=伫(s,u,下 遾 h=1;!下&&h<S(7,砋)適 下=窉 逝 下 遌;};緣;砑)礉(祌 逊-籤.p-籤.v)硌>570)社(乪(丛 逕 丛;砀 突<遀 a 邀 v=禭[8*a]*砍;亄(享.砝,乩(v)硋(乪(享 逕 享;}享=丛;碷(砋>亜 逇||k>亜 逊||祬||礠.x>亜 逈||k>=砋)K 丛;N 决 邥{Z&仪=砦[仍];硅=S({砋,邡 k+1+E(礠.x/窔)});Q 傖=仪.祓;F 丟=亜[箣+筧*碫 逡;决=(傖-Q{1300.,三})硌>丟&&(傖-礠)硌>丟;}秫 乤=9;Q 乆 逈[乤];窫 逈;緔{硼&a=丛.砝;乆 适[0]={粵;両 适=乤;砀 u=1;u<両 适;u++禢 凬=(u-1)*瀍/4;穮 遭={伌(砍*糂(凬)),伌(砍*糃(凬))}逬 F 仉 透[乤][乤 逩,仆 透[乤][乤 逩,佉 透{碙 俷=砰(J Q*丆,硙,E r,E 伞,F w){禌 逈[乤];緣;砑)你(不 适,両 适,亩)遪 n 適{砉=r+h;F 乎=碫[j-1];乎-=亜[窠*穌*(乎-碫[h-碍;緔{碱=籤;Q d=丆 逡-p.瀠(j 逎 丟=(h==n?F(亜[礄):(禃<=j?498.:448.))+亜[9]*乎;砀 突<両 适;a++禢 m=(d-穮[a]*紈 逄)硌-丟;不 适[a]=S(不 适[a],m)硛}佉[伞]+=w;縵];砘{禲=丏(S(不[箞,不 逊[硜+亜[穔,這 F(亜[筤));仆[伞]适 稃+=w*v;仉[伞]适 稃=万(仉[伞]适 稃,v)硛;Q 丆[笂;砀 r=k;r 遹{k+亜 逋,礪,砋-1});r+=2){Q b=祌[r]送 砐<簄||砐>6800)筈 並=S(邡 砋-r),丿=1;仕(丿<=並&&礢[硫][丿]<=砐)丿++;F 任=r==k?1.:亜[箤*穌;糑=丿;n 遹 並,丿+3);n 邛{
E dx=簣 遬[E(砐)+1];砀 y=3020;y<=4980;y+=245 逢 遢 簣 遬[E(上(y-砎))]送 祪>=笃*笃)筈 遣 S({E(簣 遬[E(砐)+亜 逼]),笅(641600.-dy*dy)),硫}硋(絣][n-1]>=砐)遣 dx;筲=丒 遪 n 適{Q G={砐-絣]逡,砎+(y>=砎?秵)*礢[dy]逡 硺(G.x<秡&&(G.y<磘||G.y>祸)){ok=O;逰 丆 逡=G;逜 ok)俷(丆,n,r,0,任/碜+n-丿)硊}路(丿>砋-r)粺 突<=1024;a+=4 逛 乳=亊.乳[a];E 俋=(a&4)?亜[秈:硫;也 G{E(砐),E(砎),-乳.x*俋/硫,乳.y*俋/硫};乌 亭=籌 h=1;h 遹{砋-r,24-r,19})適{丆 逡=遆 G.x+G.硨(G.y+G.碂};E 下=亠(G,&亭)送 下)逍 下<速 亭)俷(丆,h,r,(亭&笮)?2:1,任);程(G.vx>=速 G.x>1212)丹 逬}丼 乮=丛;窬=1e15;路(佉 逇+佉 逊+佉 逈)縵];砘{F 亽=籌 秏<3;磈)路(佉[禒{F p=仆[h]适 稃/佉 逡+仉[h]适 稃*亜 逶*穌;亽+=p*(h 逌?1.:亜[15+h]*穌)硟(佉 逊||佉[2]硴 u=1-仍;箰=砦 遭.v+乆 遭[u?j:i];亽+=亜[19]*穌*綒(破)-亜[22])籜 d=0;d<2;d++硴 a=d?j:i;礃)亽+=亜 逯*碜+(乆[d][a]-乆[d][礦.d2()礔*(d==仍?亜 透:1)硟(决){磻=1-仍;秦=砦 遭;禋=u?j:i;F 俯=稝(4).x+乆 遭[a].x*紈 逋;礃)亽+=亜[笧*穌*硝,S(礰,稝(4).x+乆[u]逇.x*紈[竗-俯)硟(亽<稇=亽;砀 种){箰=乆[d][d?j:i];亄(乮.a[d],{砶,破}硊}}窯;}秩 偖(砄,硭,竣){窭*w=丱 郅?剽:乛[丱];伶 r 逋;緗)縳?窹:篨.么<r[笖?礩,b=筩;砡=丙(筁==30?筄[c]:筁,0,礪);竦=礠;Q 下{這 三};Z 倌=砰(砉,硅){窮.砕.瀠(丙(h,1,邢 硊;硼&仮=砦[b];Q 丗=倌(b,k+2);Q 亦=q+(倌(c,k)积.京(篞)*w[秱;Z 倕=粈 逛 d=倌(i,E(w[礦 通 乣=倌(1-i,3 逝(d-丗)硌-稺*w 逊+(乣-Q{1250.,三})硌*w 逈;碩 仍=倕(0)<=倕(1)?礕;綻:篦.么<r[笕?礕;丼 且;緔{秦=籤;N 匓=i==仍;Q 乛;路(匓 逢 仑=1;仕(仑<14&&(仮.瀠(仑)-稝(仑))硌>云+筧*碫[仑])仑++;硅=丙(仑+E(w[祶,1,20);Q 秗=仮.祓;Q 匔=秗+(q-秗).丮(w[竗+(下-秗).丮(w[竘;Q 乯=匔-d.祓,n=(仮.p-碨)粉;Q 丬=仮.v-磝 送(仮.p-碨)硌<1330.)乯=乯+(丬-n*(丬.x*秔+丬.y*n 逞)*w 逯;乛=乯.籮)送 w[7]>祥{Q s=亦+(下-亦).丮(w[8]稖 仰=(s-稝(丙(k+2,2,碬))緲;F 伹 逵(亦.x-w[9]邗,籑*w[7];窋 郅 逭 匕=郈 w[笂-亦 逧/碭,籑;伹=丏(伹+匕*w[26],籑;}乛=(乛*碜-伹)+仰*伹)緲;}}丶{Q 瀕=(Q{0,3020}-亦)粉,瀈=(Q{0,4980}-亦)粉;F 乥=上(亦.砳/亩;F 俯 逵(下-亦)硌*w[礄+w[穔+乥*w[箣,w[14],w[笧);Q 乏=亦+(瀈+瀕).丮(俯);稘=丙(乏.x,306.,w[礗 逎 m=(亦.砳*(x+w[17])/万(丸,亦.x+w[17]禉 u=亦.y-三+(瀕.y+瀈 逞*(亦.x-x)/万(稬,-瀕.x-瀈.x 逎 y=三+丙(m+(u-m)*w[窠,-秳,秇;窋 郅 逭 剾=郈 亦.x-箥)/祖,籑;y+=剾*郈 箅-亦 逞*w[27],-乍,乍);y+=丏(糢.破*w[28],-磂,碮;y=丏(y,祖,5600.);}Q p{磩};Q 乯=p-碨;Q 丑=糢.v*w[19];Q 勩=(乯.丮(S(349.,乨(w[箤*乯.硐 逸+丑-磝).紊;Q 勪=(p-稝(丙(k+E(w[21]),1,邢)+丑*w[22])緲;乛=(勩*碜-w[筤)+勪*w[筤).京(砍)硟(r[禶<=礪&&(祬||(綢&&r[禶<=筁+w[秈&&筁 遫))乛=离.伓;亄(且.砝,乩({乛.x,乛.y})遦 丱 郅){紱 侽[遁 36,5,5300,1,2,90,2,2,筦,36,390,208,1,1800,5700,簄,59,116,1,48,18,0,116,657,756};Z 乁=偑(s,礑,且,k,仍,侽);窋==4&&祬&&礪>遃 礪<=砋 邱 36)邶;Z 乪=砰(丼 u)邩;糰<S(砋,礪+2)適{碿 a[礊;緔{路(乃(f.砏,硚))禎;砝={u.砝 邂,u.絝}竝 瀵=窳(筸(瀵>=穎 瀵 逌;f=競;祅=倈(遐 乜 凝(p)送 凝.下!=1)禎;u=偖(f,p,凝,5)礚 丒;硺(乪(乁))稚;凶.伒(磩);丼 亮=乁;砀 侣=0;侣<4;侣++硴 a=1;籔=2;j<邷;y[a]=-1e9f;m=亮.秞;緰*粨:縿}遦(筽!=亮.秞 邂||穢!=亮.秞 邝)&&乪(乁)){稚 逬
K 亮;}窋==4&&t.下!=1 邱 72 逘>1)邶;禋=礥(砺-仢.免>4){凵.伒(磩);y 逇+=110*.001f;糱<邷;礃)仢.免=砺;}緰*粨:縿}硊}稚 進 且;}}祏 佥<稰,96,48,64>凳(
U"Ⰻ𜥫򅒴򪤣򲩵򼣂񄥷󏂿򡖑򌭰򺃘򷽑󜬾򎫌忍򝁂򣏃񬌧𡈠𢛠򔗍𘆶񁢾򞌷񡠮򕞒󫻒𣐾󗒒𶻭􈪭񏄛󰭭𯺢񷴋𰊿񂋛񈐫􅷒𐖝󙋒񜀜񑯊񨇥𷍼𲥕򴹺񢾆뙨󁱱🬫񞽜򊋑򨔆򟊦𛑸𦯱􄐧ꃠ󘪅󸬠򈳊򍈜񪡅򲙂񘴰𕟴򥄅𖡩󯮰󆰯𞼸𖹸􆥃󥧱󒤐󋉲󮔶򁑔񮏱񅂉󅲦󥩣󗸑񓙨𠂨󿡞񀫯򓽚񿞂򟭪񞼵𨑏󝋯񦤭񃞉򫰒𞂎򷪻𾘲整򡶸󂕌𚾠🀴򪁤񷔩󃥦񃇧򟒐񂀧򴆓𽽁􋎐󖰂򺫴􉑪񟹺񲥥򔚴񊨃𘦨񱭆𡓡󼾉񍩳󭟔󂨊󩾼򄝄񂛶􄢇򏨊񚶟󑅤򅏼񌅀򼃕󬕽󟐢񪿌񈎨􆎽򾇫󡉰񕭫򩉿𝢆񳇊򔩇頋򾌷񨳴󦖶򳛄񫦬󰛂򽚎󝋅𮒰躿򮳵񷡣򤏴𮕏򑎼򽶮򘍸򬊂󽃽𳹢𾙼󣦃񝂑𶭦񕘸𭍔򛹿󏹻ⱷ񍀄𖵷􂎍򃽊ⵐ𪽎𺻴񴰶򤖅񖜜񯃊񨄤땇󹮰𨛐򟘻𷦄󒣵𻅼𙮷󘆟𢶟􊕠󎩋񼹧򔹴𤖉􆠟򆖍䷽񨈅􇹱𙹦񝏤𺟸򿭄򞣹𝿏񑚲𾛊𲲄󙍍񖘙񉗯縖񩆆򛫲򶠾𯲽𤥜𥥫󶳮􄋴򊽔񩨐񣷌􈷹󁱟󽶜󚭢𥐮쇲󠷡󨠁񓱬􈩙𼎞򿙖𽘮񯉲򌯙󠿩𖈩𙹎󤉃𬏘񀤐󀯄򋅴򉷥򊇫񜡾󷾵􌠄󷳱򺼩𐨕󕭽򓢥񧭯򳙉򃤈򵪊񕉽񳖁񟈨򜉘񣙒𨥮򃈺񏂦𮷪񦻊󏉺𔵙𭐪󻬤򽾕񌾯𰱥𸰛򇦍􌿦􎙬󍝢󔰱򶺠𸜤򅉪񮾡𬼱𨣻򬜍󎒺񋂿󬾶򩞢󬎗쵨󥃣򧌑񏕾񡍮􈤊񎵲񱣕񡲠򄮅򩜐𼤡񋰒򖨌🜋𡈕񓠹󖶜𺆂򣺕򝃶򮍯򫒋򷉱򖬋𭖵𱒏񊤋🁊񖕭俼󭏍륳񼟐񙶓񔠅񫍯򈚮򶄔󚍁򑄛򳢺򼴤􇏱񨧽򊹎􁆪򜹒񮆆𐋨􄚛򚉡򴙽񚚵񶳠陥񵨘񫝢񒗼󏋛򲮮񻶓򔀕𓚔󾿝󤯛󴳯󳫵𔾂𾝂𪝬񟛂򐹱񬯈𛬋񉮩󮚸񙾛򑔓𢦗򅷬䦟󉑌񙤢򾄓🽮򫂸򳸥򾳃󌻶󭈕󭌶𕑰򽧩粏򚯷𐏄񱘴󭘊񴋂𝵕𰼖򾈟󋀖󖂟񟞡󖣅𔴗𬞬񔔎򁑛񿚟􋸽镌񄶤𧧒񾐧󂱐򈷀𬗠򲸱񍘗𭋥񚻖𳃁񈤛󋕲𭡂򾛊􁓾𜢣𬟝񜌍񛟓򢰙򘅫􄍣𯫺򀮵𚊤񊵜𯝬󢥗񭭚걓􃽈񋆰􈪳򪊵򵟶󷜍񗨠񈉝򊿣󐛅𿸃󌡆𯐌𛈖󷣔󸿔𖨧𞺱󡃒󉈍񉍣񮌾𲠖󌚭𢒼󐹨񿈍򿶪왾򵴯󾯏󯓹񮸧񫪭𹕜񕴥𡼌񊯁󺊠􀀡󃪄􆬊񋩏񟒯󼊭򏔭񸯌򎼍񥮟򜄿􅉫󘱱𧜁𱮴񰢪󮪹򤭹󣦸󁟳񣏙󩜯򞥱󔧛𪣧󑫃𵁧񗴄񆲉񩿶𥾟󊐨򌘆𹣌񄖤󶢄񂦴󯵧𓹳񧞸󍪿񝸫񗼮򌊕򶣯󁕯􎊮򳋉󬼈𿶟򛪖򾑸􎝵񇏚񳮫񚊅򷘞𺳸򳍊󨵅񣃐񈬭񈞪񫓞򱺹􈢮󠙥󅆫񲬽񧻆񿰙𠫼󂧧󟝣󨏫򽎻񠢓󰀳𒾕󙗜􋷑𖰤󕞽󘳸񋯫󖷒񤖥󂣓󎰜񇿾𛣛񝍈􋳲󯅒񪉽󍺟󪣌򹧷󓎜򨟻󒰺󏐔񱊯񽒥򣼮񑈌󴟱񯚰񪯜򗡝񳚮򫆢򎘃񷮐􃐑𨑓󵃱􂡣򄧫񯽕󇄻뙦𘏺󶩞񶯅󓮘񶘕򽡐𤌗񶸫񮒞򶩐񄼎񙸶󮮞򟅦𕹶𸽺𲏫􄢟򌜻򖰉񝭰􅶑򄞽񧉩饅򴏓𼂴򚈛󺖭򫗐󢅗򮈑𤝁󯞪󶦇򚳔𙭯񕛵𒁿򗢠򐘓𕮱󂝷𹤎񥆋󼓣􅙫򈚊񾃗򊇼񜲊􂄣񏛗񲄩𞣾󺺶㘉󡾅󄾣򍛪񔆩󸅕򢭠񔆊󏌃󡞼􁏵򐘿𣠿򯗱礘񮱱𒯹󨙈𥦾񄆝󅈪􎧦隃􌋠󮊠􇹆򀷌򵀉񵒖򓿧𧧦𝠘󆈑񦗢򗅊󼿚󱵆𬿂񵿠󃎖񸾥񞿭夢򇬵湲򇪼𣂜񡶢򯷩񊃳𱻂𻣛𩮨񏣁󃷏򀄢񽛕򘶓󐘮𦔡򻍞톹񇶮𱧲񡘒񓈅򕇽􎦺誎򩨅񑮑񭼈򉄁򨩇𶳨񲽤𱱑򁼻󚂢󁴌𭶫󼐔񜽕󗈣󥢴򽰡񬙐񞶚򲕰𚶅󽬏򔋵򎣌񍟙𥯶򙁒𘱡𮣀𽷩󦐰󔕩󻥅󡡫𗅲󻫱򴩂󟁆񭣩񑲺󇿬򷞿󷊕𶙏𲼃򱢛񻜶񷔹񵅵󂦞𞼧񟘞𺫧󾜡髏򽈼𰦐򆃖񖾰󅑟񖛈򬮰񞊦𜪠󐣸𫄌􌮻񚠀񌳆󛾀󃭎񎩶񣂭𫝤򒎱󡹏󰵊񎯖𑫿󕕿򀛊񲈯񗟏򡸒𝘸񄣢򙊊񈗯񐬡𢰝񮞍􂩇󺛡򴉐򅩞񲆧󍬺娛񋫚򎮂𳙫𴽳𤏒񫶵󨦫𙋸񗬓𣑽浠𾣛𓧿򼎪󥙬󘦴񸟫񥒼򓬴򘓙񘢏񀨌񑢧񵅱񞺚󡞑񓊗񚭔𻿷񕙭𲽷򶽷񥰰򜺅􎫸񷲿𓫏󣱽񛷈򀱧댶񝌘򻋠󞳧缊񐆤󴠛𢓚򨌎𴬾򄜪򹰍񎷊񬠣򛑚󩷊󲎺𹒭񴇉򔂸񟨬񦊛񿨫𜤞𖇊򚴼󌟎툻񛉒𡙍𬻨򼣛񙵸󓕂󉈴𢓈򐺔䲾𜌜𦡍򶚄񲕕󷶐󆷍񕟃򏱐򃥭𰥴򚧌򢧒򪿒𲪓𹍭󬵖𹆘򆀚򘷥겂񖰳򸺇鉸懧𯗍𵼂󲞽󅢲󏟁󫂥𔂄񽝨󬠿򟰍󵡳򣗰񓁾񎁫򌾾󙥡򸝢𙄊򒢏񃄙򧇹񷎬󭿁򰿞򓈕򧀣󎴣򠜟􏾐󕱴𻸣󜅭񈜺򚩸򻡍򋭆󢖫񾽢󏇸񣾽𴱴򄱫󿹆񼮡񋗢񜣟񾖦񳅸򤆸𙮡𡼘򡬜񋂀􂳦񪔵񃶜𐻓򭾽񕺒꒎򙟿򈎃򅅮􅫗򯐢񃙽𑺶񰯞񔘵󑜔񏒿󀮒󻇲螌󗼱󩄳𿓖􀉲񜲗󋃅򥀒󽸃𛞍󅿣䤔򁷪󑹚𡫞𒎟񵎟󷌡󦏲񼃴򸂆𧼯򈻊򲽜󳛚𺯾󧒹򫄔򚧭򸂺񝉧쇡𵭤𻒝󔱚򂱯𐀪𢨖𚕎񽘾󐈳􍢏񩪨󦱀񰣨񵪄𖐰󤇇ꩇ񁻡晲𱁀񆜮򶵚𗍬𡟨񡘗񙙔󜚜󘌠񂍆𗥼򔆹𮣅񘦵򍕿򅤓񁴥𮦗𘆞𛇢񀬪񦯗򓰡򽫇𒤝򓳾򯄼𽗪읿򡹐󕞾񣿟􋓊쩃򕯸񮎹𓧶򱇊򀻛󶤐񐠢󠡃󖭑󘬚󞔇򛒔뛍􍈞򯌾񐏨󓽄񓺗򫈘񼡘𳍦񘅢󎂤󰾤𱽩񤸣󔊊񌳆񔨅򤯿񷲛󄸎󊂪􏘼񉀝񔤌𽯾𑎜򣳂񭍾򡠽󲰥𵟒󋔥􅒢󰿇򅧀񒤈󽎴􊕾󘂌𡚲󂵤𢇜򆝮𹆫𥓆򃊵򖙊󗠂򀟦𡬔񆵳񝝦򝥨䇎𸗚𜀜񛥯󩍙򗯽𺹏𷧓񖓆󬭍򏹶󔚂񭤗󉀞񟇔񖗽󲽥𴸢񭕌񜙡󢎟󖎐񵍨䊃𻘪񌣏󉚓􎑄󦃇𑟭񊼎𱆱󱒳𝑩񗿨񤇌򮩿𠌨񟼸񥾌򼳱󉴕󋀿󿷒󟳯񺖱򊩩򺅰񊯷񬂂򦛜񵟁媾矍򝊎񓧖𾘏򞡟񑯬󕴴򙟻󆚾񕮉򐷡񴆄򦣸𪦒񄙅򛧯񾓏򿞺񃹃𤌖𒟨򼲓𼭎󸧽򟠈𚍚򂛌򤖟𽔟􋄊緳𴾫񸙝󄇺򲆣񢜏첦񡜀󫸚𾰴󿫑󲇺򿰋򶨚󋈸𝯼󍪭𗫃󳊜򳄔𰔴򠦁盥󪨸򓫘񏿊󏳲􍼎𦜳𷭸𡅣򜓗򗪗򡧉󄺔񇈆󇌉񡆭񂀵񏯱􁱊򁘫񂒰󌩅󂎞懧𦀆񋏇󑹶􅱁򩒜񋐷򅅖𩺳𿶙󥚃𸋑𩞚򊾷񫅃𻚍􋖩󨣮񣄙񋻾𹃉򝁅劸󗺾򲗺󅁽󼄊󕦀򒇜󸪒󓖾򄼄󘊋򸤤򸊄񽡷򕜷𖱵򫞆񽼮򣄘񾮞񌆝򬭮􂼝򭽗󤯏򵦺쵯缗򯰇񵅮􃯱򒬏ꥳ󱶠󝸽򛞊񋱏򬺍񍠚񂂈򚐎󡥃򏡈񙁠󁰈񩁕󲿓񴴡󈺥򄼕񍯣󲔳㟦􃙠󪬺񤥐򋾔򵁬𡒜񅹤󴇿񔟡󍌚󌭣򘁳󗏙󮛹񡮌񂷙𚪝𔿌󞷊򫊿𾡋񘯹單񙗢􊕊𸧌򭈳􃇜򌖑򋜫󙓷񀸤򀷭񯛫􂻽𔐞󩔃񯷉𷆝𞊬򱇗󯞺񿋯򎌛򝼛󬼊𱘒񞡱񃽶񐝑󃶟򔈾񨻲򔹄𬽘񅬜󻫺󜕁򒩬񰉲򔼦𳮀𨓶񟖊􅚁񝬖򧘀򐓞񍡋򼴺󓙷򔎞𱹫椹򟶒󊤖񹛔񅶙󿕔򼎮񠟏򌝆󸁾򫁮𹋈󕬙񦄘󨞘󼃒󀚗𜐢𑕌𿦧𘇘󡣇󻿏󃂫򊲹𫐺񸮡􅜕􍵨񎁃򽪼📳񻚧򹒺򩵙񸺑񂅦𣜇𼌼󻮺󢡶񱆵𭅹𘤯򊹿񫏪󇧉򊲏񤂴󨁬􃀉󴻧򏰅򟲖񓍦񱲸񶝣񴜭󭽠􃮞򚌮𝤕񑹅򹅩񛑘񌚣񊄿򔍴򀲵򴔻񵋦񗤋󍫛񶷑󸝤󇵏􌡥񣖕󚉨򰬞󠹒񮹨󅛿񑸤󯦕󼚽򿊀񤖳򉷦𳈜󭁈񰵿򒃍󌾚񸩀񼠔񪓨🛜𡄝񀱨󝽕𦍐񎷋򰎜𺿕򊼲򽨏䅨񽦎񁄎򅅽􇉧񔨏򈾛𦽑흏򨏠񚿇񕌮򻔏󟂵𫋤􂉍񮗏񏳠񳸘񳌳񌀷󺷢񣥍񰶑𐵙򇃿񮦍񓜹򫒭󚂡󷉊󆎓􊤖񎁲򇺋󜇀𖁱𯼗𲧾񶕽񷓗򋽩󠟕󱾜󯌼򾫓򊳺𓶊񄤮򠔘󑼬񵉣𦱒񙑣񭨮򔌑񗶺򸏅񨹼􏚰󟮪񎥇󫈐󶔂𑎼󺅉򍤁󾬹󘟇𶍹򷂿𹛘􈒦􌪌򫀼𺧔񖧭󜃼󰺨󖩜򠵴󞤔𸗺򰔉𱩥򯇰񝵳򫿠󒦭񯻷񥐛񼅸􄾀𵜿𶦭򈖽򇊩󙐜𣧶򴽏綮𱌒󵂡𲔶􄈙񉼸󈑖򛃱󟁲𽱫󓱆񀟱񰒎􀚔򮅵񩶉􂪧󶻀񀢒󇁏򋌾󄛱󅉯򵺝󂘫񌭏󤵶󢥳񶱨񚲄󌑲򚄩񿲵󿼍󑳟𯴀􆠁񤛶򻬾򢼯𚴡򣡝𒁙󯚭􆮕򿓛񆌒󥟸򐼲񉜅󤻌󫕥񬵚陌𢽣󤖄󺔸󞩸󉄐񽉖𝍭󷷥𤆴񘷢򉅵󙚚𦇓񃎽񉼱󭻽򈙵򔑛𛟔􊵔󆬤񙪈񈪈󩋨򀷵􄯔筋򒱒񲣂򌐬񤲂󂿶󯶚񞗫􇭁󔌺󵄓󺟅򺯹󼡅󋲔󁊱㲥򉻙󰿪񞴐󗭲󿦩񡟪򜞣񷷇󦼦󠣎򷾃񅑚󎻐񉿖󄗐򚇠񒔝񘉋𫘮󿹩񜵚􆑮򢩥󩳿󰆼􎜚򲊬𯫨򫴤򯩐򙐽򙥕򔎔񲦨󹄤򢹹񽄍𙰟񺑲񰨊󥇣򰁾𒷑򫚺𪻷𯜍񸺂񿖆󂹌󲅢򟌏󦑈񷮐󠚡񢪲񌍟𳣶񵁖󊘌󮯖񓵝𴖁񻋎򆺹󺝽򻵨𩼴򋱁𙻦𣔣񟼺󑁁𬲊􉧤񰴞𞠛󢬅򅤘򏺑򴷈񸷚򱃘󓋗򂏊񶨹𮆣񎘱𘦭񱂎򪶏򘾝󜣖񻍗򲓐󄉀㩓𛴷򘯻򴃉󽕿򗕔𠁘𮢞𥀞󑓢🤕񊇆򔤜󃥿􃛮𛨙򝻚򚪛񄱩𧄳񁚙񢚟񝬵񛲘󠵕󦟋􂀠򔷌󏍈𐟤򓛾󊼯󊓱􉝶񙩠󗃘󘭌񄈴􇥼򗸐񁝒򧼘𫾟򚗀򌟉򲈄蚸𺱴񈐎𝂌񅪁𹒦󍾧񲞊􂧖𵛂򛄁򉗻𐊇󽕩󴤜𹩽󖣉򬿆𢋩󡌇򗞶򎝐򆠨󷑧񹛤󞩳񿂣𝙵񧮸섡񢋽󤢅𪯤󹵪񓬃򵱘򤙇򩴊򭕡󀻝󫴖񶘳𣶡񝸛𑊊򋍦񸡏𘆮󕹴􆃒𴉥񜦗񸋂𚍤񟏾򃧧񳥊󷢖󫏙񠴘񪊠񹉅𼋵򈢸󳫽𞌳򭏖𽅓񭭗󑗜󇫗񮽰򟾟񺈩򥡯𩣻񟒾𓶕񤴮턱􃯻𕹒򀭆􂺏򄈖󦎞񽹃񁘗򷇟󶻨𻻟󜽟򂯔󐩁񶃳𔩖񤸵􀎎􎍆󢫙𺙥𸈒󿢕򭿭񺕤󇣏򭏽󸳟񍝳𳏢򍢸ﯓ񻽱􉇋񺣏𖦆󲉦􌑰𔥵𼾝񋮐񯸹򩳳󕖶󧧽񑮼򴵊󰭆򀓕񊶫𚠼􈑹󄰧ꋂ󃵑𭇥򫍭󯴔􏬭򀫢񭈈󉱟󜌘𒓨𮳸𷦴򋹶񻶔𮣑󤞦򩦙𐁸񌚼󍛮𑩔𼵧򷈏򖓧򘂊𱫁𝫴򠃿񙪵􎳥󩀖䗈񣸐򛃯񯣌𯰆񛂗󤾤򯬲򷘘󢸬𝚙𯟗󖞜􃈀𑿾񐜵𢢛򲾁񳁪񣾮񧘞򧏝别񀢨󁞋𖾣𶃸傾򩔤򻿋𪃘򄁪󨧪󇂆򻴚􅶝󑂉򟟻񗦘񛼆򤥤񊩼􅢕􃏒󢀧󣍰򕯣򾴚𑱧񕩄𝉬򴌽񟪊񻜮𴱫𹩥󬚕񾿔񯫕򻋊򻎳񆒔򜣆񇽆񏿋򢇯󪐮󝄭󱹒蚂򯇫񵤘󭧢󡉛ꟺ𴶙󉽕򼃠􀾎򱎳𘿺𐒸󍣞򤢯񥊴𥎢򕒐򞝵𳙨񙘰𷰇򁴔򄾍򙬭񺟦򨆙󴃩񒊠􋶊񢪮󟑉񷠙򐠑𷛛䕱𸸗󸥍񭨏񄒬򐦧󨮪􂭈𗆢򛵞𽀌񮋩𴼩󏹓􎏄􁬊񻳾򕸀𑌑򒸏󁦺񙘓𺉡鲐󀛥򽄤򀬡𯞂𝍮􆍘󰲺𡧧񂁻񑢻󐏮򷗰񹇆󫝍񬩍󿉽򟫿􀝡𤺣񹖢𶅤􆽠􉊜򗟝𹱼󩣗𰐣󈀚󻖬񽤗󡥉򂴟򒝣򵼽𴩐󟤱󯥹󐇖򏅭򩊬񞮞򴣑񿄖􌙱񕣣𴼗󔖷𸊪󙋠򹬡齷򨛬󦾬󛂰󑋅񻨕𧠲򥧪򕙴𭍑𳖎󜨱򚝪򰜥𨋢󙓎󄝵򩆪𮧚𸳛󘜼󀌚󧎁𸤠񗡝񸺨𐣑機𨭀򴀰򏸍𔤜𷎧𦲃󤕡󶺠󣻘넷󼑗𪣒򇝈𹔤𞳇񫴫𬶦󩨿񖾪꼬󹃑񂈚󊳠󹱅󡿋򨸔򟳂𫸀𬖍󓟿򴢐𞄻񒛧񶩢𷮦𮕅񩖫󓖥򆕚򒬌𼾤񊺕򣀳𽠰򫣆򳑵𜟔񵫕󻀀񭅭􄫬򿉎􅁂򨟬𰸙󙶀򠎸񒐆󜅭𹔇𸊯񈎄󠢲󵋮񠫥򻴢􍯗򐐷򏺙񯒝򝜖񰨨𓰮􀗍􀔸򱮥󈯥񌐮򾀄񲟐󼽄񰝀𥚡񷩦󎺷񀄢񒬞󀊋󖬐󸎴񣗂󉺊񩼏񍸆򇝪𒸐򩗗󸆩񺂒𙛈񇷐񅊢򤠪񚈿􏛻񠿃􎀻󹭷򸂌񘉺󾦅􀘁󈸓𽁜悘򚞑򆿉𤛊򘑚𴤼񝫰񭞔𩃃思芚񺚱򝎊񓙎񖰱󐽩󛄱󠄹񛣚󀘬󞂏󄑗􂅑𐒜𔪎耒󣊺򭕉񯁾𱌯򗥎𑳦񛵨𤠼󸙑񩣈𽳟񧓁􁠗򴠓𫀤𦎻𓾨󐃉󿄌􄞪񣯀򞣓򠹄𺺖ꪢ𜖝󌈩񃯆󤀨񶦱򙗮򔖼򙊧򊏙🔼𒝥𶥐𽃉󜰛􋿸뤻򏈖񗶭󱽾󪳭𧔃󓟝򪤘󤊜򈇉񺗌𜊜򢀛񇑈򚬸𪷾󼼴򟑅󤑰󚺏񳒤򶭠򖳅񐪞񫏚𒊔𘮼򜟸򉉓􇺺򰜤󿚋򗤚󴇡𫇥򧲍񍮹󕠔𤜩򵡪򳏲򣺘󶱘𲟃񴤙񑵫󦤤𢲙󩀸񫳑򉉍񉗋򖵠򣡣񿞃򏼏񤦩򱑲𜣄򰛣󼗴񜾻򃋂񥧀񧕏􁱤愼񡞆񵪏򳛋󪙉󜜋󩲍񩳥񙛻󣠎󙁀򦒞򬣦񢆵󳷯𣥽󅮼򛙨󣑔𣀍񔎸𳝰򗇄򂅝󒠹򀖼򷚍񨇙󔨳􋬖񃾥񯹷񞧑󺅇򲂳󏋄񘃞󈙂󬧭񯲗񑳃􄕑񎨎󉜃󑞆󦵯󍜭󔬞󳺹򌢂􁴆󋋪𛊂񏆑󤄿󍅙񢧒吉󊭬򅑯򈄼򅂭𢤟򁋧񛈋񁄾󢔺󳻟𝴆𠉹ㆇ󿅿򶵃񹎅񉟁򬽮񻴐𺣠󀶼򞗫񫧀󅩯񗮷󰣍򫗉򸘄󼟦򾫱𷸫񶢸򌾕򚢐򁈤񕡎񻟬󵊞򟢞񡘐󌛸󯃠򤣉򉘿򪕤󐴿󄍁򷃩򋎐𥢨򏂿󀓫򓢕򎜦𚒜򓇲🫛򶮦𨐔󤰗󹵻󏄊򓕱񅶚񢛚򱴾􉃦񣧠񻚒𳲎񡬏𼥃򚙆򴵐񃍆򭄿󅉀󐀙󕶡򖂚񕡳񀙜􂺞𮋔𦌷򐲃񞭔񓇊󢪩󪈫􊯆񞱓񚝫򧭒񼏢񐄋񔽱󒿦񑙥𕳝񂥏𦴭𑂫򎌨󇏂󌥆񡗄򵗙𪆢񟬵􈋼򪭇񢸘񾣘󊔣􀣨𖆞򋋈񚅜򞝊🨕󝢕񑉋򊸤򡯦󽞔񰛇𬬑󫑂𨙖񃞆󟈵󜠧񉠹񉲧󦑩𣝩􋶀󕆥𯻼򊼬򘩻񀼟򻞯򓿢񌆰􅗭򽘲򣉲󩇸瀽亏񼚹󺈉񂝫󺚇򜺙𣫪򼈴𔭪󡶻󍺃󇪡򗱒𩃲񹥱񜯿󩹣󍬬񑶟񱶖𳒈񟥡𷚃򇤝􋲜򫯵紋򭗎򵔑혇󤻤􊲻𴽤󍋽拜𻜌񭣣􌴿􄭣𣄑􏰗񾝅򱌒񜓣𥜯🵌󵙳򝦛𻸧鍎񈀾󉙟􈪵򑤟򸊽󚧹󼮠􍒠𬜔񲠚񸞷􁆄򐙠񪒡󃼒󐻋򪴃󊿼􃐢񊲚򫞧򅸧񂣱򐘫󄕡廓򔉹󭞚񃥑󠚀񧫪󂉼񚇃񼭈󋼼󇿬󖵚򪀲񄡆򓰽򼿸񧝁򡌫󛏾񤏟񾭆󼄦񨮒􂝗񆡴񌗩򦤥󲜑񎏐􀟡󺃸񹊹𦗭𖓙򘏁󗄱𽃱󞣖󍧏𝫜𺵅񴩱𣠑򥳿󅏪򟮫򐞁闦󂇽񑞎𔟌𡫉񰘽󫟂񃜏񧒳񑢧񃶜񭽹튜񺞻􎇈򣴗𾰦񵦥򣱪񽅓񚌝񓼾焊𘔨󝤻򿊇􅶭󻬫𷗬򱬬ꃚ𡛈񠜥󜋺񖪻𞚙񁨟􄂡󐦵󭰏񍬄񥃊𛌠򿃓򯠋񭗽򤒡󛢖󫻹򽚹򪧸𜥥󍑖򂭲􏟄ⴋ񟓅󷖥󹇷񢺗񂣜񨽼򮛏󫡵񻜔򜂫󛟐񟭇𻵹󆿓򱃍򂒌𺬭򌭖狣񈻭򄝪𯽿򔆈򥴔򞝛򌓟𶾛񂩷􋰰򡪿𺂚𶺑򅨭񴐆񳳨򾈫񞠣񇉸󭇦󒓿񳚛򬺦򺣀򦱐𨍋󟽸񟸡󽛊𹽚鳕񮶺񓎾񗏡񃎂񘇵󛤪麫󧪼󨭌􏆞𪁌񷱱񀙞󴋝򒙮𣄅𵭢𡛙񏩊𝇝񂌋󘺻떘񜗌򿛭򫝹𽴝򿷧񘵧𱳽򵩟񧒋󘴽򴽟󜯒򰸳󙌘󿹁󂓗򻫪󨿉􂣕񎸕󾔡򡿮򄽟𵰺􎍅񿻬󟰍񉺔𿧂򤐧򅁡񨕯􋏖􍁚򻷶񾱥򊱧򹿇򩎎󾁮񀊝񮁔񎇋󣿦􁦨񷣟򥏗򝇇򜸘󄱒𷺸𨎴􌵭𞙞򐖰񲾂𹝸򥩹񩖛􈷜񴋊󒰷򝔻𽔢񭀡񩧿򛞋򈑽񦳃𮑁􋆀򫢏񬵤󻳦󪆰𠢟𜁵򊋭񪝕򌹲𫏤𯟂󆍹󽢖򣫉񔔫󕖔񊏸񲍪񓧶񐀧󚙏􊲙񫓠򢉇𻘧󫫚𼱐󵼶񊽵􎚿󋽘񓡯󟲬򘽶򂓦񁕯񼮉󋌬󲩿𰢙򐍰󢄀򘆋򠔸񪁰𐯎򊖲󒄛󂔯򢷰񨡺󮻋񞋵񙛑񖿭񪔼񳒒򴵥񏭦񏐥󭮯𣨉񐉿򴂛󁓆񴅗򝷧񻪐𙳆𓒂󨘿򊸓򢄓𥜻󊪺򱃏񁚉񨳍񺙏񁢘򠩩򌛖򒠒񦻘󳶅򥓯󢗬񛬊󿃈񬥰𯈾妪񭠫򝅱򟟊󅛉񅅗􌲗󚉅𽲑󕜝񔀥󨯆𰖋𒟼򵮎񼖹򆭨󒤢󂁩󖎿񃨏񓴱򀫄誳򍧪񣗝𻊗􊢒򬾶𝩺􁽏񞦉𤢟򬼩󨲝󎆱򊡾񛲆񨥆񈞅񡏑䋳𝦺󨋽񬪈󎽳󘎟񑲪𿚊􏢞󩴛񲝼񔚼󬳇󾥟杪𐵿򴋶狥򃡁򑠞󣅠򖈷򓸠񎫴􉩍퐔򜂏񧝝񥞝񓤩񗓕򰷤򳸜񺋵􀪠񳏺󾼂󐀋󧽽𒾱񖓓򾓟򎱅𳏪󥮴򙽖򱹥󄉽񻄚򑥸񅈔򜎒󠌸𗝎񢴯𽋐𽙛𲴐󣑦𴼕򊁯𿧣򖺸񹢿񛛐񞶟򮮚􌗼򅂂񘎴򅞽񷀪𼚵񴘧񀥙񗿼𯉼󍊍🮽􂡡󌡳򊛁𥧭񍺠񯑽𰋑􈹻򺆻򴒏󒾶򱅞񏃌򡉌񟛔񶤏앇񼜲􍧡򫼼ꩭ񅷱񑳟󲰿􊠤򨛖񮫟󥗴𑤊񯳌񠛁󜮧񘑽򝶩񦟪򞪅𳍙򆴽􁊹񣶠󎰢򖞱򰬳꬞򞟪򙠿􏊜򓒋􂌑񧼱񋯿󭩑񄐙򠣣񕥢񃓟񕆵򶂚􀨛󛧪񪧂󱽆󉐗𚜬񰇗񫊛𽢀񠋨򍫜򛋪󛓥𗵟􆧀󂿝񑣺󄨹􂵝󛢆򓦁򨀇𺽚󍯶𦡧󕆑㴞񶜻𧁠𛏗󍼈󜼁𲇇򋽧󲾻󒪤񍎬󖮗򼬼𷟻󀈝𖣟򗱛🩶򩞪𼙩𴀫󉠤󤚇󥌏򐅒𑃃󂳏򫞘𱶁򝙨𞜅񥦒󬶁󫛌󢈖􆂁񊯉񷗒􃿱𘫘񽸛󭗾􏓓󎄢􍉍𰏦􆴼񍸪󋧏򤰲𫂘􅉳󽩨􈳂󻰟𾳍󣑠򒄲򿆝񪲉񙊮񬔀񫭅򞻛񐙕򂁜𫃏񤤺򕼔򎉞񈐍􁺊򫌹񌽗𽮰򥵊񩚶􌀄򆤋񟋔𺩏󶪹󙝜𦼤񌍐򕙨򙸺𾳾񲄳䐲񮜟𜬚񓀈􍧍򒻍𢂇񗘖򃌵􃗇쪮򽺻󑄯񷯳󈴗񄎭󳰪򒏯񘮓󴮸񯹾񓠜𚢘𣡌󤙯󂘘񁤀󙂁󾮇󌊞򔃆􊘡񬉴𺡋񇓡񹄛󭟢󏋫񀬧󡊤󱽓򘐸𚲥󓪷퉣󜚠䇧𣹂𕠷򖟵󇹜𤵛񏇛򁴩񍧬򏭥񊷾󞢢𹦦󪳡򜑫󥇔񒒩𸅕򮪑񨆽񪻚𔟎󧪍󒳒򈞳񗱍򚶃򒹬𑤸󽹬򽼰񞩩񲪝쁝򘿎򱊩򺓵󇳂񗣛󡕥𠹼𕾱􌌾𚰼🶜󍐜𮵩򒽝􋡡񋱯󙨐򃠏򉉷􋗘󭲑񱀇򍩮󴯣􄺻񸳿𛳱񝞦񑼭󴳳󿫆𥦋򢘟󦭪񲪕𼰵𒲍飶󙸔󽥭󫄆򂊠򒧁󬪄􁕑𖵙򱍃􄊄򉋟򒰊𩳱𓽒򳶮򥢉㧣㍋󪽇򬶃񻾕𙊘󁷉󨩵󚾥򻶞󨣽򴭓񃨩􆼳󮈥񍬟󀈍𜂦񕕝𳟉񤯈􀸡򺰭𕂲􀑞򜲐󴯀𡇹𵠗󃓲𸗏񽆋󓚑񐋚𨣡򼻘򒮛ⳡ񤩅񄠄򮭧􏰵𽛖񳱰􋽯񹞗𝗡񙽄󫺥󭉮񂤒񐬽򓠮󨑂𸶲񕧀󋶻ꇵ􍿎􅰖򙵆뭒񟈣򣦪𴹠𓭀򤄭򜟯񁊎󾦷񷄦񖻨񓝶󎊄􅯽𶃻󸧋𧼈򲄡𺾖񎑽󿲃򡱤󣨷򊄷󒁏񊶮󵏙򊴍򷗈𔀼񿛼򔒴񓌿𯏞񒰬񅭣񱖓򝊽𣱟񛿗󑣛󃢚񈗤󇀷󖢔󃧑񗭱󩚠򊱀󱖰횷񻛄򖣪񙺹􇥒񭿆𑥥򎮚򧞳𲔁𸹝򍮡򫕤򣺦󪉒򡡍𐔡񄗪򽥩󔁇񙓭󢼭񼈣󖍃밭𶧘󉆎󛡵𩔑񜍆𕬿󠤄򀅊𺁾񃔸񳜔󼡒󡿽󲃴􊵇񵢝򍂎򰵡񳳼򃳎򶺭󫴇祚󃫨𕉤󪦚𘔖苒󀸧󕭈򘾟򍄝񕃤􌓴򑐛𐩑򐙡𮅄򛻻򐶀𓗑󃨘󀃀𷒢󛖄󽮫򌌏𼞒򅑼󽉿򩋤񮈝󨃞𶔊𦿘𐦋󆦴񂒠󸿧􉚨񰌲񙝇󧑱򿩅񐈳򦌤񚰣񬔄𛱛􉆺󐊄􁿱𶐝𞐪󟌈򛧧򡱝򷇁񉽩򫶌󩛮񏱨񴯏󈄳󐫣򀱟񶧤𐖅􍺓񹵦񫩧򁧍񄐮𻕈𜛉򞥔񟿪󸖘򚙋󄓢򀾔󱑣񗬒񾣜򔴩򡅎𖰙񯔜󛄞򧉽񢾥󱀦򩩔󜀎񐡈󖇓񸄐񊉐򧑆󎡬񙎊󘃸񖎔󷑐󏧡򩥤􃍃회󊌌􎜗󽣼󍞺𼣬񳒰𵱍𝷀򄾄񠐴򘉼󆗌󂩙􋜕񂖌󗮩󭪁򘃬𤝛𣞴🊠򂋀𻛹򲋧󞜬񢥖𵽗􃶀􀁛񙘞񾦞󡺾웍󃗴𒯼򦥩򿘕󩈙󶞛󧯅ꝙ񹔦񧹹񰀘죁󴛘􇟑򠄼󵖰񨔀򧣔𱚴󌲨񨫠󎁞򁪘񾑥󫿊󽡾𫸕𵾶𒞯𨐜󾪉뜐󮞦񁐅򴦘񬌼󅜞񻮔񀩢򰗔𳡋򀌷󪽃񂸽񸽇󛬶󮕆𺧋󨑢򴧛􃲓򞈓𱇔𽞘򽽟󰺒񂸘𽑌򄕞􏬀򵭦𛻿󯬊􏟭񚈎򓟄󉳌󶠒񈯩󥧇硬󵻂󹘝򖲮񈕡著򕰼􈉱􂥑꽧堣򉹟𥕭򂭭󆔹󖲗󽯢𧧛􄤙񪨖򕜆񝗦𔱣񠳒񢰇񌳮򚩀􈯎񓫟񬪨򈗾🯶򬐍񴃏󐑒𝓱񝁥󘲳󒇧󕀄󺚗񢄀󛛶􂓌󒣙񤬨􏂄򱛜񾹅񏋱󉖉񎣥󸢗򆙤򅻚񻠛󩌹쭾񛒰񻓡𝏹殾򱄠𾎵걀񖧹򂗽󸭳򍈻򾈓𜧞𸀟􇚤󷏬񍤬񋘒򴲜𳂑􉞗􎫄󕲊񾐠󄞉󼎒񮠝󷟑򧸱󱍓󿋮񧢠񤦐򬜍󆏾򀶒󑌻򏟀򓲮񗂆򸗅򭂰񆳢򘉭񀕕𮑁🀾뉯򐯮𱇄񱶀󺵅𱨄󸦪󁝹񡄳򩘾𾻁󆎀􀩷󥦣򻸵򠬿򎰍󩒲򎉭񋔼𙳞󥔨񋇬𹥜񊫲󣒋򐺃򭥶󚶞񡠟򐧱򠐬󕿨򇗬򎶍횛񖤮􈇬񕮪􂾐󥾡򟜁𣠝𸙔񶷚󿑝󛡸䎎򄑩󩻗𷥪󼹫󿁃𸞖󏳍𡙝󁱦󃐔󼌋𛉈򭏓񮬙򦋢񥡚󞵦𩥜򱨌򛉬񩙉񄭂񽁾𔖎􀑕򈾮􉽋𨟑󻿢򈤼򞞣𚜍󡦡ⵍ򮘌񍔴򲊳𻔒𾗋𬋷𑀿񰩒ꄭ񾘆񇫗󼑽󉀎󵥡򄟭񑚀񀩣􋺃򕾎򒡈󟴺򅘩𕕘󶠉󝌐󀫜󈵿򿊔򳭡񳯛犵񚍬𵨩򍊂󺺩𹾶񁰓􈽽򩺙򄷳䍊񺧵򲸜񤗙𳆰󞠵󶿾𿆡񉮭񎑫񪺠򣣺򉐌񦏎򵗍촰񫫪󱬞򀛡򴌘𯲮񡧧󷳾󥲿񄒃𪔰򧝴𜝠򭿙𼤵񵍻󟇲𔃩񋩿󁙈𬓱󏊗󱜜񝃫񶼝􄒾𐽊򦫩􅫊󩨞쮘漗𝭔󛁸􄎚򽧯򱤨󷀒𥿻񻗂󓬫󢍙񸚦𶷼񏖴𒂢񽧟􁍞󾅨𜔒򟬀􇅡𯌿󡈩󒮡񐍷󦋈񇳫𑦖𲛎򕃇񚒲򯩝򨠡󳈓󐲵󩭰󞸿𐯦򚫹򌍰𹰷󬚹򕪟񸵳􄝽𤟃󝯠򿺾𔎷򟾳􍺢񜝊󹑇񳵮񎐸𒑉񰸟񹖊򴪽𕘦󆞐񉍴򻗼򗓐偞񁢒򭫁𞶦𽴃򤺶󙑾񈯖󉏊򹠍򙣏񃩆񼆫򾲛񥶦뼃񌮹󅱗𼍮󶒔혛󶠐򫔊󶴈񚋷񸝕󠇢𨸻񅤙󮫰򵪚󺚀󮣕񰘃𔡬򒥵􈂿𬦢򆦮񒀥񿼭󳱿󅾛𰙋𻍅𗖥񓣏󙂋񰀺󺂫󖵾򼿥򏇩񏂨𸋈𐅜󸹗𹫎𙃈󟊐񜹵񜗯􍙰򻈃񳱨򗑙򦙥󿣶򛖽󦵧ꠒ𲵢񣅑󲵏󾱲􂉠􏔮𗞳󦨴󲄧򈡔񜂅򊣚򅶐񷨹񢠁蛮򣧟󬠭𰧛󉇇򻼾𒍿򖰷񠓺𑁠󍅕󐋑񐲤򨾖񅻰򧶗󂳚𱑓򠩴󵉔󓌇򎆲򤅩𥓋󤥌󭃎󺂘򣽣󐥷򲨓𦖆򊃠󤳤䩸򲎨ⱙ򱢒𕡋򁿙𴀲򩕱󖫠𐙯𔱦󬏚񒚼󭋸񦰧򋒃𛗍󍵙񇇓􀨶􃛑򱖺񱑑􎈛􄋋򖩸񂜜򾯉󄂢򱏐񉟹񈐖󠧟칲򗍩㉈񸐸񃑕🽅𐨬民򈡤䨦󇉪𖾳򕖋􌄬쉮󧦱򂯂𷵮򋙻󄵬𞸨𯋷󓂰󾣳󊬰򺝨𵊉򾥙𦰽񈂋󒑜򱊄񬳁𜆕𶕄󡜾򡉹񾆚辥򡴩򧊿𓗜򙈙󪂆񰇷򻈥񑾟󖱒򚐋񸳕򔑈񜦡򸱑󟸖𢟴𛍗󈥲󪖧񕟽񄽭򨖶񜉖񡹳󡺄򏷏󔗆񸃡󷦰񐢼󰔨񱖱񞀨󧹆􄅜򽌇󲃢򓯽񓽰𼥓򐰴𒉡󱮅𒣿󳱥񨭘񺭲񉏫󬂧򬕖񏃉󰯔󅠮򝅬򠞄𶳧󳴱󍍂𮱢󚁳񌀿󸉬񇦌񠈨񹝔󉚬򽦉򫡫񋳖󃫋񆷙󋊶򧡉򇰚򤾨񧻣򮳪񢽨󪹁󸏣򗃻򑠮󧨽񲔑򟩰񷆈󫩈񹠕󇂻󳅣􈕘󌕈񨫉񹬕򶏩󎶥򡈴󕂳񘙡󽕫򀝌𨶚􅂅񯲣󀅝񔺦򦺰󚲷󱛢𶶒񡵺񇖾𽲛󴹸󠀹򌧼󢉍􌧊򖣑뽺򟰉렑򎦻󮗡򱣅򼂓񇤢𣺝𺕌򆱔򚥥񽹜񿦰󠕀򙖔𦙚򗁡󣥙񆟬򿷏󞢳򖙍󀂩򓱲ﭤ򃎪񿊺𴩕󂤹񑾬򼃯񡫺􆧆򪅖􀳃򂑪񘽀󁂩񍛂󊡇󒂑󭍻𳕒򪳿񌐈򨌮񱰈򙔕򺨞􄟗񻚣񅢑򜋔񬊝񔓪񳈆򨞘󟘀𳅼􅂗񵻄񨪀򝾯񛣽򨇣󋹢󤿺􉺞􋗹򚓵񁚮񵭋􋻮􋎱󄱴񴴣󴰠󖛼󏗍󾳵󵰞񼉅񄽯񎞴񅯷뀔簬򫳇𓴞񰤻򨻇󓲽󑏙𰿢󙽧󾞧񤏞󘵐􉙧󹳭󃯭񤊊󌅅𭔊𐌓𝏞򿌏򎶌𧒂𨌷󂛰𛃼𔂔䎟𪜺򯬞𻠉񖳮🃎򣥼񨿘󰤲󞢣𙁹𠭽񄂉򓅯𗌜񋇕鰨󈡳𰃟􋇶񋹟񑖵𜧽򾸲𷭈񗖯񋗥󫡰󋍻򹢚𼖰􈆥񖻺󝫐𕄵󧏳򤳐󫨯󥤏𼘔񻝧􃶗񰶂򶴁𒐇裇𖌏򥮤񅌳󎝱򷧬󘼜𝒼񨳸󗛵񇸡򠶊𭺺򹱆񅨺󤛞򳈳򷘭򫪆𾗍󇔘򅪺򤰢񨨈򀳉񐇳눯񭅽󫏌񛿜򜜟񹃛󁄯򬹢𩻳򐷷񱣔󵕩𳍍񅳬󗇪񲼆𐳽򮧆󝩈𣚓򀋲򜀸򡊪񢒯񟤳𼹼𸵓񍎓񽍮󢋪򸆶𢛞𯨫򘷛񳩷񏋝𕖞󥃘𬖔𠆪󦰷񎱾񜤣󐷥ꎵ󍊫󵵡򞼹񂲳񙕠􊎥󮓞򢾎󞥛󠾤󢽿򗗩󩯐󅵚񾱯񻚱򂥜𹖔򐸇󍣍𘿕񌤥󺞥񾧸𣂿򳍒𔸖󯽻󷈢񚢘𨶍񕤑񲷪񻤵򁋁󇫝򙬎𥶀䏚󆬗𝧪񹾅𬫑𧱐񾵔񬧲􉲺󒱂󒞽񑯇𘘳󕧾𫌻񋦤񗶌񃙭󍛤򄺡񼻩񦎦𝭣񴭟򓠢󲫒󬵗򞟣󵦛񐷚񇛂󱬬򮩽􄶌񵼼锺𴼋餯󫧇񪝌𲴘򦮐𺴀񃬕򁕩񊖜𺭹􆯲񖈮󧑔𢡓㰒򝠺󄧩󘕖􁻷򼎎򛞦𝏝󱋏񺳺񏌈񾓮𠨋񢭘򱴀󏘄卷󀱓򏬠𤞒󁫊끭󍹋򼛊򵒜񔜮􅽺􈫂򡷘󆺒𮹼򪰠񻹏󐦯񆕵🞠󸘆򋑭􌝁񟶆򨴜󲊗񗼙񂸒򴏇􌜊􏯪򴸌񕲃򜚿񌸦񚶺򀠖󉖒􅅳ꭁ񈑬񌃻󏏾󩓚󡠡鄩󉩩󾱬񉊟󩤎퇷󜐣򔳈񏿘󱔸󻪷򅟰󩦝񁦕󿄊񝲝􅝩򯋳󦮇𱛖󅝭򴖭񦿝𱶫򮳄񥢝𒒕񐩿𮤅󔎠񥯑𻯧򑕧򾔴򨮻񜰚򵟙񆠥𫎎򺖒񸖏𭤈󅩁󩦇󺤎򅡏򳦶󺣆󞶅𰠠򰭻򤺂񫸅򛪖󈝳𝵫毹󹣍񻼩򯰑򇎈򖘹񝕪񢃦ꫵ򼑎󪳍򎒹𸦚򠹉󮡣񺍧򀘹􆮊򫘬𯂝􈺏󷬙񖡈򿆖򥷃𷉪񬧔􈦩򲙨񕹚𱅔󩪫򠦩񋱍󑸴񮛮񏉅򸨆𙓢򦄶𔁁򟾰򾶽򎞤󌵻񩭞򉸆񲙀􇛀񲹤밂񳞜񩰮󮖞򆵛񙵹앧􅟠󓑥񠦶򽙪󡸢󊤩񗕽򐡨𧧳𰾰󙙝꒴񹻇񢹰𙈱񀉌𸬑񭥀𩈗􏖶𑳙􂠼𻞉󧻲󽾿񻷅񚔚񉆑𿠽񾛞㼆𨀎𻀬񚪩󼉫򞏒󺘲𽾺񐟻𮙇񄷹􅢻󫛇󜨺𗢦𓃻􁤿𠋯򿷱󗄦𬼝񶭤󶗮񄞤񡵈􎒎񯚄󥨔􀎀󺃥󸰠𳭒󠨜򜂩񫧺𺻪񃛯􂗚󫍹񌎪󫧼󵼕󯚲󞬓󅜔𷭹𵴰򝜴򶛠򎁰򰄾𜽥􃸊񄥙򩉬񄖼󦧄񦁳򸊏𦾾񲑁󔒑򰵌񣊆󭉽玥𚵴򲒎򬸲񜛥􇑥𭅛𽕮񍉍񵵫󜡋򊜅􊛃򓰎񳚞󾸧񅾞􂕟񕬋𗼊󈄨򂫹򃔽񧞝򴭳񇟉󌠪𑙱𵀢񘟗󮯌𙍡𨎿򲋚𶧅𗒭򑋪𨪱󣺾񨀃􃚠󉽈🋚𒃱򂐤󃯈𘧮񒓵𝨴򙦧𿡬񐜠򚡢򫪠󹚓󍿋􎵔󷿚𱥮򱡩򲮝𢁮󔋒󆥨𷯲󇛾󢉱򯆠􃆥񪥐𞺹򊟜統񟤖󈛚񑙛򸇐󓺖󵔁񠫐𓙿󟡨񏇴񬃺𻟸񿌼򏬺򅳷􀮴􄾒𡭥􉟯㜑󏨍򌨺皩򓨅򧤉򄐉ﰌ򸷡󏰦𦷌񇧨𚅴򩔵考󄒣𘺸慀𧂿󤧡򤽖񱣮򛥨򔎰󬆍򯈅󻃜򨽻򫜮𹼄󵽯󐲫𗛔򟈰򐃛񖙜򔫣񱐇󯗮𘛲󯴌򥓞򹓄󁵪򓯌𚹓񡆝񛟁򔮭򬵆􍕱􈧪񝽰񫐲𘞰񕹈񹝎񟿹𣛕񐘜󑑋򋓟򽟠󲀯󐵋򆽚򄀏򔼢񏙰򱶆䰱񙋹󷭎𧰏𥛒񸋿񄧹􅬴󲙾𝤒񝮫󰕏𿁡󲂮򤔥𺲷",
U"イ򂱁􄧣񉮍񓪝񲐘񼠾񸼮򺍫򤥔󣻫򶻙񮋤󠏂𱭤󛉛򰄒𪭞󍶱񸖒𴠶󑐨񚇙𭣚𸟷񢎺񑭁򂉛񶓹􅮝򮯸񦟢󊴓𣉰𳀒鷉򗅷򖂚󤿛󾥬𙉑񫓊𐄶󲅫󰇥𭛷򦭟󬊈򼛹𢝓㹿򆾶󖎵󸭚񐞫񖴛񲍿񨶀🻬󥶸󩎑󑚅󎏕𹔦𠤈򶩞􍳟𚇰𯜊󎭢򀝻򐯝񠟓򥻕𶄤􋱽𱼫󸲏𷱢󍨝󐏊󾩳򴛇ꔲ񿕊񘓣󠨽󚘤嶱򑰏󠀵󻫴󣄊񥿿볟򏬝𢜚秆򦌕𳸱񞫰􁃒𴒂񰥬񆰯𝒗갚󖛵򆿩𺬕󹔭򢓻􉴗梀󀫎𖯡򤕴륜󚎄봵񩷬𬭭𸊑𓫹𹑦􇥝򑲶󢚟󣿣򛽙􃈓⺚򎣤𷾹򈬷󟄽񞵼󪺓򉆢񥷃􁃀񀽨񜛲𸶂󅈒􉙹򅍌񮯨񝺘𰍚򊴍𗜿𥗫񭾋󅟖󶥅𾺛򊭊񉪷𯨱󪫂񋼘􊙙󻷥𓒰𲅤𞺄􍺮񔳊􃭁򙟪􍬁􊑮򚡰𿽫𔼑񙱂򲟓󰡛󉐂􉹣򡚽𱡜򾪂򐵐󃨈򊯹􆗯󁻾󆼉򛃺񦎒񝬱󲙲򯘎񖍃󨍳􅙚𷀪󆥉󾸉򵳈򘴻񈠻󻻷𕮟򝁕򣋘󉶯񨝚򮷧񎈖򃦯󁒈񔣮󪷲𔻩􊧘󦗴󤷲𤠶䎳񭜃򁆵񌫤󖠜򇨣񫑋𧱌󣰱򿫊򋉍󐠌𸙢󄴹𹎖􇉜񜠂񝼍򖒬񏖬󺳴󩟶񤝝򻞂򋶼󥊯򽍱𙜧𢸏󗴂󄚡򕶼𡘻򑧁𩐫򢜄󷝭𖂎󮦖􃫏󚸺𦪰򬼚򭭄󼟊񯦯񣗨󆫙񛗀򳛷󛃰𞦤𬣨񯢅񡌚뤚𔱩󮪔򼁐񐧌󽈾𯞈􏉱푟𭳝񱕢򺔷񜋾򔖳񙷂𾔲󘵿򇟘󏚌񊕉򖦳򑠸𫲖򣀼隕𜅍򜦜󏘄󛍖𲁡󍞱󋌗𬶰􁭰𾧑񊽭򀿬򺷨𵣈𕍎𳊻𧞙򭤴𪙚𪉋𫳵󍍧󽰒󛘂𑕙񼶴򲱡񹰋򻖛𦭱𰃸󞧮񽩸󷅒𮼕򇇃񽛓󥁥򖶢󳋕󙁇􉨈񙻅򙝾􆈐𥺖򭡏񆱦􆋤𵛲磊󟚦󂮄񿎀󻁃򝭞񟃩񅂻𾓵񎶆󉄦񐴒򁩝𮂴񥷕񯙁􄌍𝵛􄮢񕴿󿹗󑚏𝲸򣱷󖭠򘩗󰡏𜓗󷰚򸪴񿁀𣟆󧆈򼁛󯾩󿕚䢠󪚈𔲗򰩰򝋽񊽢𣔒󄥶𿅼񁀢񃢄𚉁򰖢𐪊򓵙񽌰􍠍򁢅򭝋󣲞􁁮񄁴𼇝񛖝󭢮𹯏򑺐򄰽򼟵򍱣󓸖󳹅󼵸󰣧𶟄򁔕󱈬󞹟򍁾󼍂󊢼񂏆󱘢𺶮𨜽񪝽򘢢𬏇򃪨򴕋󖎊󨣦𑰸󜠝񽢼񩭉󉲈񳸝򾊋󸻇򼇢񹛪𺨖㪧񁷟󯤌񶍻󏼀𫊃𧝝𑓨󛧂񏗽𔸈𪀿􌚸񢘠򇛄񺛮񱾬񂗎򥈄𓉣𶣳𤿐􂸅􉣙󃊛󺆀񤧯򥬚𮂹𔑽򐫞񡜟񍴓𴓦󅫌񊒫𳅦񽛝𲣖򰕜򽱇󆊰𸟼𢼐􈷅󏶜򯄼󿕋򧱂񋮸󼊛𖶪흸𒀽񠻃𧊭󙂀򏿡󽒺򁘴򫧵󬘒𒐗򣓶񼲺񡛧󃘓򣳗򿹕𪷪񏐙򁜾񳶨𺖝򨔅򆛼򢩓򲤾𩘘򰉾󶦒󀧛񍌞􋅑􆙩񨦡𣱢򫣸񲯧󽺗򳙯󹋱򙝀󎛼󋎁󀗄𧗙񣰂󰦇󕙽򍻳񩓜𯵔𘡳񮦵􃇵󾘪𶍂󮃕񙴌􊜜􊇿򻉗򂳧򽘗򒴲񣣿􊢜󯚒񭚰𣫌񻫒򜼑򄅉򝲘񒍎󐠟􋮗父󾸓񏨐註񏲦󤑞񁱶󣜎򠩌𜜇򙿿𸞅񌴍󂍷󣯩񐟶󈃉𑫔𪮳񰔣񝟑񎢔򼆬񞃘򱪿󜌸񃥸󊟌򬦙񶆑򆓉􎖱񪮰򴘃򾔣𦥏񢛒帄𳪘񅟎𷠓􇋮𔚡򰇜򮗣򎞯鬊񯖡𠊷𪹌𒣌򘖸􍼬𬆀񧆧񓆓􃼰𞮻񄂢𳶕򬯝񋭯񡔍񲗳񟣾󳑂󮷹򧙧󩠅񜪑󝚡𮦣𐓤󾷽򻣧򱹗򳂧󓊒𺞷򮞅򄤟򪉭򸍱𹫳󵦌􈫓𻬝󐇬񠭮򝘙𯽱񋮚򑜑鸙󭶲񁂒󡾸񮫍󕢊󬏻𚟞𿣻򭐐񩈚󊚘񔬝󆰊𦨬􏋊򷰐􃃾񅽖󍍤􉄄򪡠񪓉𶖉򶤱򛫵򗒙򰅲􂊒󍰯񅃑򛊿𥉧󁒥𣟊񓗔󒽰񂍙򲗪󸮰󳧑󖤜򷏈󅩉򳹕𴹩񜏞򽎣🫌񥚂򒤞񻫾񢡵𶮾򑥉󇏋𷮘񟱇񙅒񟙝🟽𮜞񃡨򟐾鸫􇴭򈊌𣳙򨔟𓡖񟟝􂓰񿕖𐝦񶎼񢁩񓄎񹹦񝈋𚩕󗂲𜏒󧝜󺝒󶵭򟐌𦕐􄩢󇞁󈫸𙛂򻡾񻠮񕘊򑼽򌩤򜷵񾐳񖨿󦂏􃁰𧘫񐌰񱅿򑅓񏗛󴽼򒌿옒񠈃󓌭񀝰򭞟񼧻󹞚񗦨𤎕򴅑𪨛󲯹򯟮𕌛򥓶󚈉󓁖𣜭򱋫󧻖񿀒󊡔󀗐󄺥󦓾򐡗󖕫󟵨򞣡񯺯񄖔󼥐񙂦󹱑󉹝󎋡󧦐󺠯󚩓󝡑򘌬򪗕򺘱򔮟󦩏򠆈򸷃𯔘􈓕􅸺񵮲񝃟𞽎𺷴𢃣񅄜򁿺񈉣񻝅𴡲㬈󆺄󒚮󛷃񁻑𣃧򗋹󶎈򜙃򗯴򹆊󹔄񖀩򚀋󺺐𮤚𝕤󦶋𶸷򌻋񽗽򣮋󂩀񳈜􏗉򄦨򎯾򥶎󯴚𖆢𒰸򤹿򣡏𯴩󎜰쎥񽄇𻼖󥶚񣁿󎑝򢂏򃜨򰷫񢙁򲣛󯪟󏄔𾀛򜷀󂫵𕪣򀳞򹃨񆮶񢬇񗑊󍹉􈈀𕦑񈵨򔿺㍤򽳞򛩜򍠊򑥲򅘀򵒿񡸺󦪖񙺛󣚦󠚲򨘲󟙞򌿰򎢾򲏙󾃱𳄚򳨃󛋕􅄡򚎄񇻧󝑒𳨐򭁋𖡲󤊨𙆞󩼆񷥑􆲽􁔷𬍞󜰘󬑗񜬿񺢍񇡋𞞏򭣹𝜃쎃񺭊򔔀􊱀Ꟁ󽇔򺄙񙝶빽􉤁󖠭򲉢깳𘆚򏤴񆃠󡜃񅅱񞬊򋶧񤕯򭕢񈃄𷦍🮀򮭁򳘺򵵿򆹥󐕓򟐚񴘆􅩍𗕐򪌺񍸭񀝔躧񧦥򲀅󲰹񩚙𫸯򡥤𑸔󙓬󺺼𽃹󴘷𕄋䢳󘿐􎔅񁵌󮤕򌙍𶪾򵑑𩻼𹈮󸟏򱉃򹪺򾷫󗨟􀕪򦥗𵷽򱘨􊯮󇎑𜏭𥶤񌮨󰓏󲔳񬆜󏷏󓖟뺪𴬒󲤀񡜝񈔐岉쐍򺏲梴󫆢򰖅𹧄󕫍񙟕􎹟򄛘񋈞􈏾𤧧󍦌𫌴𷚵񶎔󍚸򬊆𣖋񖻓󟓎񪦆𮠰𶷣􁂗𕠔󇥖򲵐񤸐󢦓򃼦􃅪򶕳񝆁ꟴ򭍹𮝹󶆓񖉵򙍇󕈜񓊖𚡟􄮍媬𿐷񡊵򷷚񍓹񶷏򂻤󨋱񌙹󿤐򨩩𴘝򝞀񉣄񼏨󛕛򩙡𴀮򿱏𓠄񒞰񶍯󔂋󑴿􍩙񋵆𠖫򈵖􀑲򴄣󞔺𢙜𴽾𑘵򓭑򔴱񮐬򉮤􍧭󤴆򽆴񴊧󐢣󯱯򹞖󩘻񢞁𫐏򘍃󠥹񅲫𽑀򬾾򌁨򳤮𹰞򛦠𒛚􋭦󶿎􇜆򒹦􀃿蹗𷓥񘈸񒠃򮚙򯍬󥬻񑊽󂌩񧩈񓔷񙔝򺧳󓢪󽈧򮰂񭓶򝆫񎘔􂅽򈩈򨴱򳚺󞖁򢗉񲹰𺾁𙲚󀑑󰀸񷊪񏣀񪸵榵󂐷󪋜񡃟򙊐򝎜󼜹񲍋񚇘􋼂񷈠򌵜򏚚񪓒󛯓񳹱􉋘𰃷񧨍񸡆𜳂񟸌񯧝񶸁񅢿􊇁񎄖񤕾󊚾𴊥𒯿񣫛𚒧򣛙򐸉񕡛񜗷􂨬񊪥򍷛󅡷𝀯󂔐򅽒𛨣򟧑򲷮桵􁷊𜫐񟆲𷤒򃥿𡋐󕙜𙧳򫾜󉾣ぱ󔤙򬪤󸱢𒸕񁋆񨂇򂡎󼨻󅹋񡉼𠂿񞂃򝝄󔩨򷆃󶄖񀒸󺖞󔋹񾨦󍅄񰳟󄹏񾛎򌄗񂎚򍔩󙶟򛻳󚦤񑥦􂴁𚮲󙁶񫪋򠈭𕻱򸜵񧁈򲞾񖈰󹷔󠥑􏼵򉶁𢱄𺧭𴯂򞩠򡄭󖲕󵲕򸹇󐄎򀂸𹧖񐪂𝻦򥦽򓈗鬯񫗪𜲐򱆧񛛀󚠠򺳗謊􆦯򿲜󄏬򛐈𡣔񣱌􉭟󑃮󏆩󲷣񤸭򱍬􊾢󯩬𵅢즶򪆕𳦜󸕃񏯁𶈍򖖺󸚶񂡥󘜉񚘖򦴪󝊽􀡒񅫹󡣴񊾫񁻙򗈞󠣝򭃝󌅘󖖛󥘦򁲰𳶘􏨜𶶁󩸒򛯲񽆺󁳅񳳞𶿺򃠒򋌱󄻇񯻐򮞾򘚻񒎬󾀚󎺕􃰆󨂝򖈇򺶟􇚣򴐓􊁠󑢖󊵔󚚖򫜫ꓑ񈼻򬶎󦞶򞎣󠑊딛񨅴򤺁񸼔򠀧􍰩񰚎񷤠򥋼𩨺񿑦𦃠򴥃񢿖򬽿򕚐񡒽𯚚񦭫􀦛򪅎򿡧񋾺򨌍󹲂勧󘡤󧝩󫅳𞖏󰍾񥉤󸦩񰒘򙮃䰦񞻸􄝚󶹞񯕝񷅡򎊡𡕡󌐏򋍦󒂝񽪛疷򓱔󏩔󖢼𙄖󘐒𚻾񗫥󤀚𓮍󾊾嬠񁑁󟽚񖰙󣃭򭦱𘊚󳯴򺳗񨂫򺙒󗼠򂤄򱵃񊕃񶢸󚢿񄮾򹍊㓉𒳻󹫖򸩈򖣷嫛򭔢򷡾򜕈񙒎񶤧򻙝󗂖󷭘򭜭򁝻񴅕𫋶񘦨􂨞󲆍󀦈񭓡򓙃񥈼򭕳򝁁񒴍󦇷𪺿󳶒𯚁󛾧𹾋󌽿󡦫󫳏󮰐󎜍򭣁򶽖󯼈􊅆򯉴𦳣񺝝딪򿚐񧶝񞕱񤍭𶣔󣠉􇟏񋸵𭀐񶽖𨐹򫍚򡾚񁠍𡜜򢔶񭰍񧡖󊿙򽞨񈠶󽿣򺕆񾕜󎄉󗐟𴎝𞺒",
U"Ⰴ򟧻򸆑􏅏󍚏󄫻𓒾󐌭񨍈󽚝𲦻􏩼𐢴󫚄󫷋񕙞󩼇򣗩󁚁􆱤񌿘񠛲𣧗𡃌򀢲򃻼񚏜񯖐󋎦󨬀򹒬蘐򊺘𷪳񥗚񴪍󹑄𭽇򵈭񬲄󸴙񻴦򵯪򻌻񐸈𰢖𛕲𳅣򧜘𺜔򠩵񾢒𣫃񠾄󺣸􂜣򯸋򐯾􂾽򎁤󶄉𾓕󼘝񺱦񣵽񪢐󉧨񨗷󗢅򫠨󹱸񯻩򥣀񣆑򵦲󶀍𚒭򚿘񖑉񠗮𪠯󀌫𢽍񬿈𤿗򞒌򺯊򕎑򤧬첾􅷞瑤򌘪񗕇񹍘񲵲𘭹𢺺񬙧񛮪􃟥󪦾򩵢󎤮󬉵񁡷󁍼󱶄򝊱拄䳉򗎻񻴍󟕕𦢺򬠮񞄜򻪿󸃻𹜎󨡔񮊸񚯳񪀜򡛳򊃪񜄝󕸶񬣕螡溷􎺘򀯇󃡚󶈱𱟖𞜯󧁝񭯟𛱸򓯬􇤚􃭪􍎆􍠸𛎱񀾔򠌉񈟀󮝇񡗦󯫰𰝲򫪭񚁌򺈁򰍼𬠹􂩅񃌙𢺕󉍐񦩯𶠆􍼱󶤅󨡠錩򈉯𽋾瓄𱢚󖞭񨖀𬦷򾢉򖭃𮂛񯠊𓙠񵣐놀󉻖򩓒󊵞􍏷􍄅񱥊򳮃򫾒򄧦󼯅񹝏򰡮񺍠񳥺򻧜􌳄򋸄򸖣񆹗񀵠󸐚񸥲񣜈򔙟򦨋򠊼󷺀񐪟󤔋򐍓𠌾񽼞񾶊򮪔ꍣ񵅛󤑛󛰨򦏤򋇕򨉁򃥹𓅍󰆆󡏒򅝿򾡩󫳞񡑽󟓽񓣨𷱬󳢅𥐥򌶯񝚭󎃟򻉔󆽔㳠𢶪𗊭🹓񅊛򉡳𣀘󼚸󜶏𮓚𙨃􆳚򶳊󧩷󶊠򐣑񨮁󬝺񭖶唂񝆛庻􅒹󀗇𠢸𦸽񰃔󼕻򼟜洸򖷀􏯒򥋙𱨱𡯴񇴸􂥄򝸡󃚻󑈜񠋂󟲦򌀻􂴥噘󽼷񗂕񆎤󦡈󪥰󉆮󽍶𚟶𥁸򃥅򛁞󄉳𑎳򟏍󜐒𶽢𽦃񚂰򻬈񢉶󐡥񏗧󘄽󼔧򠏢􁯳򴓱󎳫򹍝𸠵񦴶򼷘旂􀽦󢶆򥿭𻞇􀯾󒡅񊱺򉳢򼮐󌭓񴈱𖠦򜿳򉢣񴾊렷𴻡󧡇뀒󌈍󓂦󮚣񴔒򣕿󈓝񞛭򇡌􂇘󑚗🿣𬲤傰񥬁򲛎񄱁󞐇󮚔󲇞򏌕󲉱𯍎𜚋􂈭󾧬𖅥񪦗򅲺򻿡񪽋椪􆏠󕼥򿿀񜓮󃔈𘢓󜫆򵗭񔝢򬙉󺣮񵑰񼼴󯾈񑁴𗙳􌢩򀋡񯴾򝒠󨖚𡲭䓑𞊴򓛃񞸅򀼋󏚴򾡡鈋􇊕𸃀𨷣󨛚񢎏򉢫𺽂򅨂𙠡򼣛󧿡􃵈𾴴󽦟𤕷򺐰񾦃󕅝񄕕󉚳򄨕􋍰󦺿𝰂𢀾󮅎𔕫󸷏𹝞񇂮󿈠󭣊󤽥󓆓󝵡񮿁񁗡𸼎󛄶򧶛򀲕򚝇󈶻􄸶򉳲𷼅󁠏񚤶滹񬧋𠮰򙼓򆔿򃵟󬷁󟘏󪡫򆋾𼒉󖲤򌙧򛝌𘢙󢴫𻐉򱸨󍖐򌊽𚉛򔭬󢵣򉦑좰𿗬񏽯񏢙󕯟𠨛𔬭𞽵򩽴𻋒񉋉𠚻𮐾񊚊񥀠񞏣񾲥򟱱򊫬񍍍󱦾񿝤񝞳򉀇񄍥󵒑󿣢񡲋𕃅􇖕񎎫󠀤󚪷즩򀐹󥯂𤀠񤓴򡃗􁾿󂢅󂲝맡􋮱𮩹򑽍򐺫쥉󆗕𰨴𘯦𗖨𥙻􎹊􁞗񓦐񷜲򡔷𵚑򗌻򬢓򮹆󸅆񸊷􁪑𤮶󖒎򼚕񭬳񿏣󞃋􍴕򀑮󆴪򒻤񷊶􅪋󏺥𓝬𷉠񥈖𒒸򅾍񂶷񫎮􎄮􍾓񽊎󿕬󂱠󳓐𩘺𐶒񪚯򵉐𭙣򷓟𐗦󠠿򙀈󨖴􇣃򖷃񬬨󿺎𭻪񟗌񑇲𤴇󓗰󦶑򶊓󤏿񙑷򢧈󜬳𒜴𹘛𷞏󎚮񷡵󏛍埡򧦇𿂢񺔿񨦊슟𞉨𚅆🀻􆅋򇚇􍀣󓈄򖄷𔑣񡥸󩠑𱮐򂋣󡼄󮽎𸠇󟺒󹖦󙰿򒣸򗸓񗨬򗫱򟞺󖀢봆𫌇𠂚򚛏򀙭򱬼򬁱򅪆𛾫񠞞󐛵󘳕񮤧򠨅򎉃򋧎􂏣򱯧󑏪򚩠񀋌󂐹񷽳𤂸𰷄󱤶𣖸񱲣󊖘󑿆𫗞񟵚򈑶􃜖񐅯󋹴𯇾񛏈򳸇񓬡󊹅񥣊򯕕񫄀󞀆򋴕򋆩靊򃎣򩄧󪃹񥠬򉛳𛜩𽐭𭳰򺍑󿟣󅤪󪳒󧾭񷽲􍒙󟺚񨛵򞯊񺍸񛿕񩽪򬜞􍘞󍄦򵢖􇦹񬹎򙰰𔏯𶊢𦌕𷂵򭕊𖧔𲊂󗂍񜀗𻥀󜠔򫭃񧨼􂉎򱱊򝽯󚷢񨉌񕺿𹌷𗃪񷉁甖𐗻􂑱𡦿񬵊󴬉񅞀󭈆󱥺񢋞폌񉐵󎉵񤌓󦃨􌃁񷜖󡠖󷍩𾎔󫌌򰳑񈆺𝱽󞪜񊃠񨖔𽰟񹢰򧳋򺭰𠏗񇗾񢽱𗣿򭧤蛑񛄱𶞽􆱎󀐸𤢷􌈛󵽏󡒙񢌰󼷂󴶏󗰧񘯿􅋗𞰞𬌀󭡫󳟇坬񺩯򔔗񣀿󧬛񻌥𔾱򄻢󜕥􄥅󵫵㣿򥬘󾮟񮺓𾜛𪦗𜈊񼅽򬟦񪜝񚥦񞊚񚨾񦱙򯫔󹔱󟛵􉱍󥛸󼔙磑􋤂񡀟󏾉򃧎򶿱󐫻꿽􃗊򷢀𦴼񨎭򊉛񺟶򴌐􄠌땄񙠦򜤓􀮝𰿂򛈆񕪎󪾣􈩼񠲖򼰆􃉣򲕉􀜶􇨒𕗂󜿪񓭘󎆕􄸢򦩵򲲓򜡷󷥍𸈍󫁬񩓞򛋣򓉤􈜊񅝯󻏏𿶧わ񔻅𤹭񘔓򞐂󇃫󱔮󡷟򘙞􊂭􀖴򘢛񇻏񫥐𨅇󕅚񇆜򇏭񾶞񯎠귺󏫉􏔘񔝿򀃵󘙮񴸪󒷻𚡕򝪟󰨐󁑡􉬣􉰔􆴬󭜩򶸫񖹉󈦑𰶛򕹃򼡢򵧇񏲮󗃭񖪾󜓬󣬰񑉐򃋠𦲊𑃻򅀏񒡫򂅀򩛞􉚐󲈩󌅌󈓕󙸑񣦋󔟞񠕇򆚣񲄌񙓎󍙌򄝬󺿝򵼩󳏭𪨷񖰴𣱸𩆹򳒯򚛅񘴙򐝅򿴩򉳋𗺗񺹣񘽡񴦤󍝬񵽟򚱤𙺦𛺕򦥧񥤥񣊠𚓷𸤶𩫸");
}丐 今{窈{碩 丌 选,t=0;磜{穫 业=0,亍=0;};enum 倀 临{今,乞,佄,债};丐 丯{N 介=筳 世=0;窰{穫 侴=-禣;临 丵=临::债;E 两 选;今 G{};N 之=O;V 仦{};也 丗{};乌 亭=稗 仇=秅 丠=這 不=這 乑=逺 N 亶()祧 G.硔||G.硒 逬;丢 佣{丐 僴{E 乼[22][笃 逩;僴(){簼<=硫;砘{E v=j 遪 21 適{乼[h]稃=乼[h-1]稃+v;v=v*粎 逬}N 伛(磜,硙)J{稏<1)硽;稏>=21)禎;穻=箠-E(砭 邿=穃,上(E(砹)-硠)-筟 通 d=乼 遬;笑>d[硫])經(!y)禎;禋=連 簔+笃,x)-d;E b=連 簔+笃,y)-d;K b<=硫&&a*a+b*b<笃*笃;}}祏 乖;礹 休(砄 逓 私 邱 40&&碏>=-遃 緘 递}丐 仧{丼 丞;E 下=0;也 丗{};};仜 俜=住<D,66>;仜 僔=住<D,81>;丁 俜 僚(糀){俜 x{};砈=籼(禲){x[砑]=D(達}砞(簽-亵)/亵)砞(砂.砳/三)逃 籒/乍)逃 籏/乍);絢{M((籰-簽)/三)砞(籛-簾)/三)逃 粗/紟(籧/紟(禃/郂;}緿{M(磵 逄.x/砍)碢.乆[j]絭[硜;}M(s.仌/禊)碢.俟 遾 箽<4;筕)M(E(硎)==t);緿
M(硆==j);緿
M(籊==j)逃 粝/乍)逃 粜/乍 遞.仦.x/砍 遞.仦.y/砍 遞.之)逃 簿/穷)砞(紐-簽)/三)砞(砆.砹-簾)/三)逃 籋/礖)逃 糵/礖 遞.丠/礖 遞.不/礖)砞(磧.x-簽)/乍)砞(磧.y-簾)/乍 遞.丗.vx/乍 遞.丗.vy/乍)遷 8;碠
M((穥>>j)&1u 遞.仇 遞.乑/丸 逝 x;}丁 僔 剋(粆 俜&x,笺,J 仧&a){僔 y{};連 copy(x.伧(),x.並(邿.伧());砈=E(x.size());糌(禲){y[砑]=D(v 递;L(硼&m:a.磪){M(筽/砍)移 邝/砍)笄(窱?0.:(a.丗.x-簽)/乍)硻.下?0.:(a.箅-簾)/乍)硻.丗.vx/乍)硻.丗.vy/乍)逃 丏(f.佭/丸,-4.,4.)硪(碈/F(H))砞(f.砭-簽)/三)砞(f.砹-簾)/三)逃 秎==積(秎 逆)硻.下 逝 y;禽 便(砄,砈,笺)逍 碻 逘-碈>窛){碱=籁;硅=丙(碈+3,5,12 逦 他=粠 逡,q=f.q;V 炿=籡+籆.砨 逡,d1=籣+籈.砨 逡;窬=遴;V 乛{};緾?亟(砫*(-篿)紧:禭[(磗*j+6)/秱*砍;V t=他+a*糦;t.x=丏(t.竆;t.y=丏(t.禜;V d=t-q;F 烎=瀔(d),l=乨(烎 通 不=絀 x){禑=x-q;F u=郈 稺*砶+窂*破)/(烎+砻,篻,砻;K 福(v-d*u)+穗*碜-u),I(x-t)硊;F 丷=S(不(炿),不(d1)禉 乪=S(1950.,丷)-硝,管-l)-.42*硝,l-4100.)+.21*S(礙,福(t-炿),I(t-d1 逸-.05*I(砫+a*3.)送 乪>丂){乛=a;丂=乪;礁 乛;}硼&p=籁;硼&m=籚-i];F u[遁(籰-7000)/磘,(籛-硠)/1500,粗/祁,籧/250,(m.砟-籰)/磘,(m.砪-硠)/1500,m.砶/祁,m.破/250,(f.砭-籰)/磘,(f.砹-硠)/1500,碈*.1,F(s.仌 逆),磎,磎,磎,磎};E l=籝 逈.p-砧)<籝 透.p-砧)礛,k=12;籔:{l,5-l}砮 d=籦];u[碉]=(糯-籰)/2500;u[碉]=(d.砪-籛)/1800;u[碉]=紃/祁;u[碉]=d.破/250;}碝&x:u)x=丏(x,竉;J char16_t*w=
u"澴炃溲溦沤歈漤漌榡滭焃灙穄殄狏煝溥烬烠犋统瀹湓濁班爁湸焙牯溞磶樫秴濠熵涐楓瀳溓熨畖災狨犵獛炊犌敕灧滶櫰熟欽胳昦疞濭焒烖欬燳沮熟廮畔犴滑珟熫焮歄燺泮盥泆皙潜熥瀲满潿猝甀羲牪潍犁檸烥煗溍涺棧敱樻攠玾渕潖烕玁渺片投灴煠狁玆浯澵爁漉揸葮枸籢灶濭潽灞瀛榌樜揈灻潝溿沲瓱澀疀瞍栿淂珣滂瓢熳璻璞紝猀樦紁琜甮清潥特狸湤殿瀂滨瀤秋滬梌爡渗烸沁瀏沭殠橤焸梣炽瀲昸猉甅渼犍暵淽相浀爱澐澡歌淑浍溤眳櫜櫌櫘湱澅检稌澿瓏氜漌溩烗濪眇滠篕漧椈煌沜焇檊瀌熂洪牮浱焇爂溪痩泣浟漀漿缫櫶玹疧獌溗璐湑焯电暩烟毬焦照沐橩瀟灛眆梦瀋潬疢疸煃氯狉狿砢甔粋笷瀖湁烧枖熥水猐烣碖澙甃煤畬渨氿瓥慉栭栜涔烗洗焸滟狳濎眩汉潆湸璟湋棐研樶渚榯祄梇爸犗獅殶榒汆癉焋糘癃洲狄溎溣滛涉淝瓠殂瞸炟涉海渰歂皍漛瀋爴糐濯獄琺磌灚氱洶涌挩猁杭獊熡漑瀑烕炁濜爽玀洠瑍煻瘭玽漣汱抿祇涸猎猰瀶濿犀杞焂泊瑍湊溷濺澶点溧犾痣紫摀絽攺焻渔烼焿派濱瀽熘珎皱熼灨珏泖泆疷櫾抉璸樝玏滮橒滕瘧殘泟煔沖牪檝潵暢烅畐淦怀梞歭汯濄涏潛濿灅猫犅罭猱焀法漵漬溥灪燬攒榪渍擞猣潰涟獙燀箄熧缶瀗涽漨炥溶殲狞术漡汸淐欯洒澕瓨泈澾椈碖楎瀻滾甴瘽灂燺狴坿眫杈炜獩桗漤瞻欓熆湚槹毐漣灋炴汄测煩犝玄磯窼粌瞆濔煿炲瑄治猃烝犿焍玩痼笩父澤槚熙沠濟皩琙狤潪渺樰牃殥漮爄潙殪爠狌炙漚湿禂沍皂毶渳珗炱犃漾橴爬炭翰潓狔獠璞枸瑑疶挷涌笞犏桫樗泺焇檑症滦桜熧橰氀氳猷檝熜爷泣维略珫痟焗洄溒浲樦暓瘷淦狆皌牺界潦潸瀂獌犨烡癜燛煋滘溊椺熷癣濛矠竛櫂氜椙狣止煐沐梱漇澍濓滁添浏洦淒琾擔煴殗猢痺癑爝濵沈濍瑹瘖巇癸炷汲爏水瀴桺牼皩淔浪淇涏焗濣瘘熆照痒焒疶泄瀜渒燋滕甕烿瘒燂潁犑溽煝洝椧溂潪滫涅煊滆温漜涤炙泅灘涸炤溪溥濳浙瀗瀁熹潬泜煶涺熕炇涫漄涁泂浍洖瀺瓖球檍滁皑欌澨烟濄渠檻涅瀣湖歎歐滹怠溈熍碔淵獸澓獳狔磑澔浵沓猊焀擰瀋瑯瓼淖焄溚瓬棩潟牑洊瓛欹澉滋熥烑灸椐狮澙矝渗烋皨欮浔潍淊獥狌洪淫潀灵椖潧狞焪烏洙欏猩玬矗橎溡玝燏津桳欗簞棕永溘渰涮澠灻漇牀漚捤熻牚灔澳猺檹毬櫳浚炨犺漸燧洓濯淣瀶狍椣潳烻瑩爤沜焠楯琄溩焚璽烹犮炅櫁焖浄珹禚瑑眠濠獎牾獜熴淑眽沊犓淟珰滑櫔汥炞璅瀒材澈獐潀盲昛皁渭漾掹炣浆煪甭瀂灹獄源毈曨潘椳溢晚瑦瑐漦滊爭爂款潢獗碛熷杂晆燯矠毟沇瀆憉燗磿歕矗熷瑔炐殩泬瀿獵梢瀇烙琭浆殓瀰汚煔獁涥濞滏玃森歐皂濚楳炕眾硍狱焚犖瑳殂潁滯癘琼篌毸扼桹煱痈欪璍滎殝溦秚焸漞棢歂樶棢珀瀜灑珎畗珠氫洑滦氞池疘烺瓿烷涹旅涵磃猢澊皦滳獂獞洧座流渕熔炙殾濆燵弝硵炔滯瘔瑋獉珥焝氘潐沅溯潞煣氻攰牨澲灡漍淫瀚昡琌瑁础汈牘毂炾狯湐浱歛沊煸檒當犾溈淿琙灂璣瑂瀸瓭涓瑖渝桴泤溕煪絿煝珉漥歷淗溍炴瀁澩洰浌濮熢溘濥渾湦涛源浊灂潳漯潍爨溄灊潌瀸瀫点濣洷焢濋灨漀滓栋瞜熞橃澴炻焲痔熯濡瑟洜滁燋焅淹泘珶懱琦烮桜玃溯濋毉滷澏湵樯浥孑瞃濆爼猇熂曘淮浙濳珡猸搤煯瑬狈犉獇犾枑沦檮甅牮獥灒濁淡溱癗滬珔澇汙澠珺嶎焤癞様盂爿狺濙澨瑐氶瀲漛漕煀犢晷淭湏澻煾煅欝爰歵改浡栥楿甖柠炙猽漲澴灷歙牪槰沮盇灿睠煰濂母瓿畄琬烚痃焬灁漥挿洟濗掽洭熏獇抨砲潡昦琐泐泡硲珵甆淠槇瀀氂焞演潓焤焤灁燹煃杂焀滏癝浖櫊狫梾瓅癊瀛歎牉渨癶焿桙琛渴爬甯涧溻櫂氘梷椪灁瞼爲炁瓯朽瘃洤硵瀲枔碄漀燸洎穙皋眃漩棳瀅母攂洶烩痮痘瀘浸獄珄由猯澷爑炪棩玙瓺泅歀櫍涆琰椕熢揅櫀炚玝滬焑煝溮瀸灵炒溡烖猫猯熑班湯烤洇猷焙灕煞滞獐栴殻牍沠泮烷礵眮洲瀐椄爭犲攫瘆烿溂泤浼猟滃沗澙燛礨禠晅猾甤栺枤爀皒煳柌棐牗犔棘犜瀳殂燀犅琎湊氂猊牄洍瀎濸炭睲癑牀濁楡炑槠沶漵漳狁礧爵煵淣煏滁檠瞟猶犌牱滁歿泪瓥榴烬煬淝游椭汞浆璖猄攂洬曚灪甭澵爣猊獑溓潙煖炶燺烪疯爹渄猎瘒烨澡湊烹湗獮滹焣湧犫焲漴湀滼瀷珫浵澃玩矞甯朼纎疱扽筜毺猕湧砃瘡湐痥戹挘樲牋糡玈瓼熗挂氿懚瀢湸玷歁皩殝稑瘘瀒牛珋暤糍擣止梔毢硣痃檢煱烽";
丐 冤{乾(32)F w[20*32+32+32*24+24+24*2+2];侬 冤(J char16_t*p 逭*仲=w;Z 儜=砰(硙,E m){簼<m;砙)仲 逄=E(p[n*m+硜-28672;仲+=m;糰<n;磈)簼<m;砘*仲++=E(p[j*n+禒-28672;p+=n*m+m;};儜(20,窥;儜(32,究;儜(24,2)硛;祏 冤 乬(w);窭*侽=乬.w;乾(32)穽[禦,b[秈,y 逈;Z 烐=砰(窭*禘 x,F*禘 z,硙,E m){举(侽,m,z);侽+=m;糰<n 適{簼<m;砙)z 逄+=侽 逄*x 逡;侽+=m;}簼<m;砙)z[秒(m 逐?z 逄:硝,z[硜)/4096.;};烐(u,a,20,窥;烐(a,b,32,究;烐(b,y,24,2 逝 亟({y 逇*47.,y 逊*47.},砍)窪 僂{F 佪(砌&,硰,J 俜&,E)J{箊 二=磂,剤=2. *亪/二;箭=.5*(籋+糵 逎 亞=糫(丏(乊/秲,-穷,穷))硋(紘)亞=糫(丏(S(乊,磓)/秲,-穷,穷))硋(籍)亞=1.-伺(筵,籋)/秲 逎 以=籍?0.:I(礿-籓 逝-(簿+以/二+剤*亞)秢 Ts(砌&,磛&,J 仯&,J 仧&,J 僔&,E 亴)祧 亴 逌?1.:笀}磊 F 僈(糲,砈,磜,砡){碅=亟((q-碚 适[硧*糈[硧,祂;V 俥 逈={严(q-碚 逈[硧,严(q-碚 透[硧};F g=2000;砀 t=2;t 遹 k,9);t+=2 逫 仮=碚[i]祈+a*硶 邊;籥;碠{V 伡=碚[j]祈+俥[磬*紛;g=S(g,I(仮-伡)穉;礁 g;}穬 似=O,傂=O,俙=O;丄 丯 Sp[66];秪 侏 选;丐 剿{七 他;丯 仾[768];F 中[768];硙,乇;N 休,侯;礬 剿 信 逈;仂<倀 匇>硯 倂(糲,磻,匇&仚 逛&乬=信[u]硈!似&&!俙)逍 乬.侯&&乬.休==私&&!糁(&乬.他,竇){簼<等;砘{確%12 逌&&硄(箦)K;仚(乬.仾[硜 進;}乬.侯=O;等=0;乬.乇=0;乬.休=私;倭(&乬.他,竇;}笹 仵=S(30,砋-1)送 仵<1)K;J V 儵=碚[u]逊;Z 俰=砰(窈,N 之,V 仦)礉!(硔||硒 逕;穰{簽,簾,硔,硒};J V 秗=籇+碆(糅(硒)祭 丿=儵+仦;J V 佑=籨.v+仦;V 丑{礱(佑.碞(佑.y)碪};稉;硎=礂;硆=u;穤=之;竬=仦;糴;祙=I(秗-碚[祦][碍-亇;V 俱{硺(之){笹 dx=E(秗.x-丿 逧,遢 E(秗.y-丿 逞;笹 烎=祪 送!烎||烎>=簇*簇||(硔-佑 逧*dx+(硒-佑 逞*dy<祥
K;E d=E(兞(烎));俱=遆(451-d)*dx/d),F((451-d)*dy/d)};祙=S(祙,I(秗+俱-碚[祦][碍-亇)秤{祙=S(祙,I(秗-丿)筘;硱.丠<-砍)K;逜 似&&祙<-郂 K;F 业=窑,亍=窑;E 簡;遥 仵&&(!似||t<=礅;筕 逫 乹=籩)硺(t 逆&&之){砐+=E(俱 逧;砎+=E(俱 逞;}乌 九=礥(窉,&九))丹;竽 逆)磧=粙;簡;逜 九||(之&&t==窟
俘(硓,乹,t,丒,业,亍,邪 俘(硓,砊,t,O,业,亍,稧(似&&业<筬)K;砀 邨++w)礉(仈&(1<<w)邚 t<(w==u?6:码[w]碥))与;J N 傗=(之&&w==u);J V 丣=傗?丿+丑*砵[篩:邼 祈;窭 乎=丸+硩[傗?t-1:t];祔(砊-丣)>乎*乎)与;仈|=1<<w;籊=w;簿=t;籓=砊;籋=业;糵=亍;磓=乎-I(砊-丣);禄=僈(硓,w,籓,t)送 私&&糄){N 儒=紐<伅::c[窠&&紐<簽-秲;N 祢=(穥&乌(伅::c[17]))!=礥(祢||儒||(佣::休 逷&&!禟(籓,砋-簿)))与;磋!似&&!俙)逍 等<768)乬.仾[等]=r;++等;}仚(r)硟(仈 逮){硙=仵-t,x=砐+n*砤,y=砎+n*砒;E dx=S(筷,砐),硤-万(x,砐)秃 遢 S(S(y,砎),秝-万(y,砎)硋(dx>=秡&&dy>=秡&&dx+dy>=1212)邉}硺(俙){簼<磗;砘 逍!(j&7)&&硄(3700 逕;L(禲:{225.,342.,492.,578.,707.,乍})俰(争(綛],v),穟)籜 t:{2,4,6,7,8,10,邡 15,19}磖(硄(3700 逕;砀 邨 w++磖(w==u&&t<6)与;磜=邼 祈;E 劼=禍-碚[2]祈)<禍-碚[3]祈)礛;V 伬=严(q-碚[劼]祈 逦 乥={伬.y,-伬.x};L(V 伲:{伬,乥,乥*粨}磰 p=q+伲*S(930.,篜+稬*紛);砟=丏(砟,155.,11845.);砪=丏(砪,155.,7845. 遾 佛:邌})俰(僖(砂,p,t,佛),O,{}硊}}邉 住<亙,32*5+2*6*3>傦{};硙=礤 剥=砰(窈){簻<n;礭
路(硔==傦 适.x&&硒==傦 适.y)K;傦[碣=k;俰(k,O,{}硊;丄 硼 匈=笽<亙,簄>且{};硙=籌 d=0;d<磗;d+=4)稀 二:{175.,筥,穗,620.,乍})且[碣=争(禭[d],二 逝 且;}(硋(似){砀 箵<=22;l++硴 v=((l+1)/2)*(l%2?秵)*29;砀 z:筆,1}磖(硄(窑 逕;E 違 笅(禗-v*v)籸 w=vy;w>=vy-210;w-=60)俰(亙{v,z*w},O,{}硊}}L(窈:匈){傦[碣=k;俰(k,O,{}硋(n%12 逌&&硄(箦 逓;碷(簽>6100&&S(籝[祦].p-籡),籝[祦].p-籣))<1850.*1850.)籔=2;j<磗;j+=8){確%32 逐&&硄(箦 逓;}稀 二:{136.,224.,窐})俰(争(綛],二),穟)籜 邨++w)砀 t:{3,6,9,12 遇,21})竽<=仵)砀 亨=0;亨<3;++亨)剥(僖(砂,邼 祈,t,亨));J V 佰[遁{磎}綨};L(碅:佰){糓(箦 逓;}祯 磩,祜 送!瀱::乪(硓,u,E(a.碌(硿),糹)与;V 伲=儵+a-籇;F 侀=紗(伲.y,伲 逧;籯=-8;i 邤;礭{F 冴=侀+篼*i;J 禑{糂(冴),糃(冴)};稀 二:{穗,620.,乍})俰(争(v,二),丒,a 遦!似&&!俙)乬.侯=等<=768;磢 仭{丐 仃{F 瀕,瀈;仃 位+(仃 b)祧{瀕+b.瀕,瀈+b.瀈};}仃 位-(仃 b)祧{瀕-b.瀈,瀈-b.瀕};}仃 位-()祧{-瀈,-瀕}秢 傘()祧 万(-瀕,瀈);}禌(F q=0)祧 万({瀕-q,q-瀈,穐);}仃 况()祧{連 trunc(9*瀕/碬,連 trunc(9*瀈/碬}竞 備(秉){瀕-=d;瀈+=d;}礡 亗{仃 磩,u,v;N 乴,但,亨;丘 匉(窀){x={籰,籰};y={籛,籛};u={粗,粗};v={籧,籧};乴=丒;但=亨 邥}丘 侼(){u.備(祂;v.備(祂;x=x+u;y=y+v;}丘 凞(仃&z,仃&w,E 瀈){穳.瀕<祁){w.瀕=z.瀈<祁?硝,w.瀕):w.瀕;w.瀈=硝,w.瀈);z.瀕=祁;z.瀈=万(z.瀈,乻)邇}穳.瀈>瀈){w.瀈=z.瀕>瀈?筵,w.瀈):w.瀈;w.瀕=筵,w.瀕);z.瀈=瀈;z.瀕=S(z.瀕,F(瀈))邇}}丘 俲(禋,E b,E 乿){窭 p=乿-(a>0?x.瀕:-x.瀈)-(b>0?y.瀕:-y.瀈)送 p<=穎 邇 F 乼=連 ceil(p*竿;F 來=硝,連 礳((-(a>0?u.瀕:-u.瀈)-(b>0?v.瀕:-v.瀈))郁)硋(a 遫{x.瀈+=乼;u.瀈+=來;}丶{x.瀕-=乼;u.瀕-=來;逜 b 遫{y.瀈+=乼;v.瀈+=來;}丶{y.瀕-=乼;v.瀕-=來;}}丘 仗(){凞(x,u,箟);凞(y,v,篟);秫 乿=1424;俲(1,1,乿);俲(-1,1,乿-硤);俲(穓,乿-秝);俲(-穓,乿-20000);u=u.况();v=v.况(硊};硯 碤(J 亗&a,J 亗&b,亗&m,亗&n,N 但){仃 x=砐-碧,y=砎-硿;竤=x.不(),遢 y.不(),d2=祪;路(d2>=篚)K;仃 u=b.u-a.u,v=穠-a.v;J 秉=連 礳(乨(d2));窭 箸=連 礳((601-d)*竿;F 丬=連 ceil(.75*乨(u.傘()*u.傘()+v.傘()*v.傘())稖 兤=砰(仃 主,仃&烒,仃&烓,仃&炦,仃&烔)逍 主.瀈>逗 d 逌){烒.瀕-=箸;烓.瀈+=箸;炦.瀕-=丬;烔.瀈+=丬;逜 主.瀕<逗 d 逌){烒.瀈+=箸;烓.瀕-=箸;炦.瀈+=丬;烔.瀕-=丬 逬;兤(x,禁,秔,m.u,n.u);兤(y,m.y,n.y,m.v,n.達 m.乴=n.乴=稁(但)m.但=n.但=丒 邆 劽{仃 磩;F 丟,初,僃;V 乓;N 乴,但,亨;礡 佞{紱 京=12;劽 w[京+1]逈;砄;J 亀&丆;亗 祣;E 冶=0;侬 佞(粇,J 亀&b):s(f),丆(b){緙;砙)砕.匉(粛)竞 乡(){硅=++冶;碝&q:p)q.侼();亗 买 逋;举(p,4,买)遷 3;砙)籯=j+1;i<4;砑)碤(买 逄,买 适,砕,砏,j 逐);碝&q:p)q.仗();籕{笋=砕;票=w 逡[磬;碧=砭;硿=砹;a.乴=q.乴;a.但=q.但;a.亨=q.亨;a.丟=41.*糦+1.272793*(糦-砵[禒;a.乓=紞 逡;a.初=a.丟-糥;
a.僃=硝,万({乻-a.乓.x,a.乓.x-仁,乻-a.乓.y,a.乓.y-秹})硊}}稳 仭{丄 F 倢 逯={邡 竾,14,29,1.,.0};丐 傚{F 俸=禣,俦=禣;丘 俌(佞&例,砡,磜,N 剦){礒>佞::京){俸=S(俸,祥;邉 仕(例.冶<k)例.乡();籕{硼&a=例.w 逅[磬;F r=剦&&例.籦]碥 郄?丸:亇;稘=碧.不(砭 邿=硿.不(砹 逎 伹=乨(祍)-r;F 仨=禍-a.乓)-r-a.丟;礃.乴)伹=万(伹,仨);俸=S(俸,伹 逎 但=0;礃.但){硅=k;仕(h>遃 例.w[h-1][磬.但)--h;F 二=I(例.籆.v-例.籈.達 但=倢 逊*(S(乻,硩[禒+.75*(二+82.*砵[禒*砵[k-禒;}F 介=万(伹,仨-a.僃-但)硈!a.乴&&伹 選)介=S(介,万(伹,仨-a.僃-倢[祀);俦=S(俦,介 递}丘 侜(佞&例,丯&r 逭 乂=籋;r.侴=S(乂,俸 逎 僨=S(乂,俦)送 俸<=速 乂<倢 透)僨=S(僨,万(俸,-倢[礦);籋=S(乂,万(乂-神,僨)硊}稳 仭{祎 亽(佞*烘,亙 v,也 丗,N 之,碒,F 乂)逍 倢 逋==0.||乂<-350.)K 逺 穰=烘->砂;砤=砶;砒=破;傚 u 遪 t;磈 逫 乹=籩)硺(稤&&之)b=丗;丶 窉);磕<t)u.俌(*烘,h,砊,丒)粑)u.俌(*烘,h,乹,O)秢 亞=万(-秜,S(祵,u.俦)禰 倢 逋*硝,S(祵,乂)-亞);磢 偗{丄 F 磏 逶={1,邡 2000,1.8,24};祎 佱(F y 逓 綒(砳-磏[祀/(3700.-磏[2]硊}丢 仏{丄 佷*乙;硯 傧(砄,佷&h,簎)逍 仅)h=佷{};乙=&h;緔{磜=码[碁;秉=S(瀔(q-籡),瀔(q-籣));h.仹 适=d>秺*秺?h.仹 适+1:0;磕.乵 逆-i)h.侘=d<乍*乍?0:h.侘+禱(乃(籁,砂))h.箃;}禽 倰(秥,E 丰,E 互,窰){稡>=10)专-=10;E 偕=丙(互/2,2,4 逎 劾=竴?-砍:窚?砍:丰<偕?砍:-砍;K 乩(东*劾)糒 僵(砄,佷&h,硰,笺,丼&丞){絃){磕.乵!=硆){h.両=0;h.侘=磱;}h.乵=硆;++h.両;h.专=穣;h.瀠=砺;緵=箺.x;h.遢 粹?-箺.y:箺.y;磋!h.专)K;穝=1-h.乵;路(砺>=h.佗||秎!=h.乵||籝[礯-籇)<竍*竍){h.箃;邉 亄(糩,倰(h.专,砺-h.瀠,h.佗-h.瀠,{h.dx,粹?-h.dy:h.dy}))窪 勫{丯 乓{};丯 亴[礄{穫 丂[礄={硁,硁};V G{碩 u 选;丘 亿(硰,F 亽){
路(紘)乓=r;Z 伉=粈,笸)逍 丫>丂[礀{丂 适=丫;亴 适=r;}硺(籍){伉(0,亽+.018*丏(籋,-550.,亇)禰;逜 紙||籋<竕)K;箬=亽+.006*丏(籋,這 丸)+.013*絖-窐,祥;N 佇=硆==籊;伉(佇?笨,z);硱.乑>=35.&&祙>=稯 逭 儶=.036*丏(磓,這 祵)+.018*絖-亇,筥)+.018*丏(籋,這 篜)+.021*丏(祙,這 禔 逎 邐(佇?6:7,箙*z+儶+.006*俀-.2*簿);伉(佇?8:9,祤*z+儶+立*俀+.005*(紐-G 逧-箙*簿 遦!佇){硱.之)伉(5,z)窩}硱.不<-55.||簿>邠 K;V 主=籓-G;F 邐(3,.30*z+.012*俀+.002*主.x-簿);伉(4,筛*z+.009*主.x+.005*上(主 逞+.003*俀-簿)硛;秨 僛(硰 逓 籍?0:紘?3:籊==硆?笨;禽 伏(砄,穝,E 仍 逫 主=严(码[礯-码[仍]硢,乥{-主.y,主.x};禑=码[仍].v;F 二=砶*乥.x+破*乥.y;路(上(二)<8.)二=乥.y*(三-糛.砪)+礖*乥.x;K 二<0.?乥*粨:乥 遊 兿(糀,穿,F 劀,D*且){砈=籼(箬){且[砑]祠(z,素;緡 乱=砰(碅,V z,F b){糭(a,z)/b)祟(z.x*硿-z.y*碧)/b);碙&h=*乙;磻=硆,w=祦;磜=籓,下{亪,三},侇=籇,g=严(下 遉;碒=丙(簿,1,究;E l=線;Z&亡=紎-l],&仪=码[l],&仮=糛,&乵=籨;V 乥=伏(签,l)逃 h.乵==u?h.両/6.:祥;M(h.侘/稱;M(h.仹[w]/8.)碢.丰/窓 邈;碉)硦.世==k)逃 劀)逃 僛(r)逆)逃 僛(r)逐)碢.亂[3-l]稫 乛{F(m.糩.碲(m.糩.礋;糭(乛,乥)/砍);糭(仪.v,乥)/禕);糭(仮.v,乥)/禕)磸(仮.p-仪 邞/秺)砞(上(侇.砳-上(籺)/礖)祟(籺/亩)磸(下 遉/亩)籲(下-侇)-I(下 遉 郀 遄 侇-q,g,砼)遄 乵.v,g,祵)遄 亡.v,g,祵)遄 亡.p-侇,g,篙;乱(磵[3-l],g,砍)遄 仮.v-仪.v,严(仮.p-仪 邞,篖 遾 a:{3,6,9}){硙=S(t,a 逦 产=乛*粦;硱.世==3 逢 穧=穃,n-丙(S(t,碬/2,2,4));产=产-乛*(2.*硶[穧]递 V 仲=仮.p+仮.砨 遬+产;M(I(仲-仪.p-仪.砨 遬 郀 磸(仲-仪.p-仪.砨 遬-磵[l-2]*S(8.,粦)郀 磸(仲 遉/三)祟(仲.砳/亩);}籐<2;碉 逫 仲=亡.p+亡.糤;礒)仲=仲+亟(q+g*福(下 遉 郁,碭)-仲,.74*硩[t]稫 五=仲-q;乱(五,g,秳)磸(五)糽(上(仲.砳/碽;F 瀕=1e7,瀈=-1e7;稀 瀬:{3070.,三,4930.}磰 z={亪-砭,瀬-砹};窰=严(z);秉=丏(碇(五,东),這 I(z)禉 侴=I(五-东*d)-470.-17.*(d/740.)*(d/740.);瀕=S(瀕,侴);瀈=万(瀈,侴)笄(瀕/磷)逃 瀈/磷);}Z&仱=码[籊];稷=m.磪[籊 逾 伓{粵;乱(仱.p+仱.糤+伓*硶 邊-q,g,篞)遄 伓,g,砍)遄 仱.v,g,窍)磸(亡.禬 邗)磸(仪.禬)/碭 递}丐 偹{邎 勫 侁;稉 逼{穫 中[8 逩;粡;穬 仫(磛&a,磛&b){祗.两==b.两&&稸.硔==b.G.硔&&稸.硒==b.G.硒&&a.世==b.世&&稸.丌==b.G.丌&&稸.t==b.G.t&&箑.仦-b.仦)逌;}丘 亿(磛&u,笸){侁.亿(u,丫);稏==8&&丫<=中[7])K;緩)路(仫(离,u 逕;砡=S(7,n);仕(k>速 丫>中[k-碍{中 逅=中[窵];r 逅=r[窵];--k;}中 逅=丫;r 逅=u;n=S(n+1,8)竝 剧(砄,丯*且){窫=礤 丝=砰(磛&v)逍 両>=8||v.两<穎;簼<両;紑(仫(且 逄,v 逕;且[両++]=v;}遷 S(3,n);砙)丝(r[硜;精 邌})丝(侁.亴[硧;磻=侁.u,w=祦;E l=線;F 乼=籭[礯-码[l]硢;N 冷=乼<1560.&&籝[礯-籇)>管*管;路(簽>6400&&乼<碽{丝(侁.亴[3]硋(両<6||!冷)丝(侁.亴 逋)硟(冷){窰=邎 伏(签,l 遂 並=両;簼<並&&両<8;紑(邎 僛(且[硜 逆&&且 逄.碕>=竕){丯 v=且 逄;v.东=东;v.世=1;丝(達 v.世=劁(码[l].v,东)>竕?3:2;丝(v);逰}籔=3;j<n;砙)丝(r[硜;精{4,3,5})丝(侁.亴[硧;K 両 郃 F 劁(籉 逬;仂<倀 佾>丁 丯 儷(糲,佾&仼){偹 亓;亓.侁.G=籇;亓.侁.u=緢,絚;紶;丆.侕=&乎;窫=稗 势 逈{碙 亿=砰(硰)逍 糄&&!似){稛=信[硆];砡=势[硆]++;礒<z.乇){亓.亿(r,z.中[硧;++両;邉 禲=仼.佪(磡,僚(磡),両++硋(k<768){z.中 逅=v;z.乇=k+1;}亓.亿(r,v)秤 亓.亿(r,仼.佪(磡,僚(磡),両++)硊;Z 遘,F 业,綽
邽
窉,縀)磧=粙;}}籓=緎 递;J 乞 仨=修(硓 邘 乓=O;紸<2;++u)礉!乃(籨,砂))社(!乓){乓=丒;稉;硎=稊;硆=u;籊=u;簿=1;緻;籓=磧.砛;磓=縬][碍;籋=緜,縺;乞 侻;路(籒||砂.碂
糏,{籒,籏},侻);乳(u,{},穟,{},侻.t,侻.井,侻.伍);}糚;乳(u,仨.k,穟,簳);糓(5200))丹;硼 綉(产.礋,产.瀾,产.簲;}丆.侕=仳 送!亓.n)K 丯{};丯 乁=仼.享(s,亓);稚;}篈 乤,E 烛,E 烜,E 偒>丐 兎{紱 両=乤*烛+烛+烛*烜+烜+烜*4+4;砷 w[両 逩;兎(筱*s){倲 r(s)笗&v:w)v=僓(r,34,11)秢 匊(碰,D*僶,E 亴)J{硾*炖=w+乤*烛,*烞=炖+烛,*烢=烞+烛*烜,*烫=烢+烜,*热=烫+烜*4;砷 a[烛],b[烜],z 逋;籯=亴 逌?0:偒;i<乤;++i)礫]逵 礫],-笲,笲)送 亴 逌){举(炖,烛,僶);侸<偒,烛,O>(x,w,僶);}举(僶,烛,a);侸<乤-偒,烛,O>(x+偒,w+偒*烛,a)逳 烢,烜,b);碝&f:a)f=籹,遐 侸<烛,烜,O>(a,烞,b)逳 热,4,z);碝&f:b)f=籹,遐 侸<烜,4,O>(b,烫,z 通 为=[](筯 逓 糫(-丙(F(v),-窤,窤))硊;K-3.*秙[礦-.30*秙[碍-箘*秙[祀-z[3]硛;
丄 兎<96,64,32,40> 剨(U"𑷥񠹾󶲏򥣤퀀񏑙󢗹񕧥򽕽񋎌𢋓񣳜𹪮󊅰痤󍣹𖹄𧸀򶝁󀿂􂚖񈵮𔬃󵔀󜠳򓩸󼄰򽏍򬰌𣅳򋴵񞾛󼄨򜼏𧣦񂃺󣙬󺳤󦽑򮴩򋱄󛐦񃓛򆨡񮃗󢲙񶲒𪀡􄙄񌄓򮋳󒂶󩒆򧨥𮗐򠵰񶱋𭊗쮥򵅞􎙶𶽇󴮮񧣷󛓫񛅉񔃬􄍂󡯽񦫊󈹝񢖍󍓼񽼀󡏡򍟂򔸽𳜏񗑙񐚓񺞻򧛐𝪪񛂪􄳷󓽑􊯾󷺮󗦙񟴜󴮒􅭳븦򶜅󁲨򥟾􃗀𮒯򥏕񙛶򵙙򰱇𐑭󂐴𱘿񑙅򁡆񬍦𕣐񺆘𿕣󈍈򧀢򦫼򇵛򉤡𰉚񶲅񴄿򝲃㖀󡨨믋􁓁􀄴񃫎񟎟󒱑񜆂򜑪񛢋󇶍򐺠􊨎𸴐󢲺𗊫󿕄񎍞񖸼𤰔𜧻򶑕򸴓񪻰󂢰򪛵񩮿󣺢􍖚󤇫𿐔󁴴𦱤񕙡򖬟񈔣򫘯큵󽤰򶹘󆽙󄺅򜜫񪨞󄈊򇴝󅏪􆰮񖻌򖹊򔎝𥳏񐟎򱞣򌎟󕄉򹪆󍅺墏𺳓񉜲񆄔򏈬􏰧񛫉򒜷򥰅󗫥󗘨򟑩󁔣𽣿󆙣􋿼坡񚹗򷯲򠤪񖉗󛡺񕘘򚻧򞾥򴚈񠤡򗉵񐏴󠪼𡼩󊷩򃻑񤴳𤕁𛨙􊎍𖊭򀣯󴎫񴊛𻬖񑇗󇶇񉄗󮦲񡻦򴣓𼠇񾜱􌧿󱳯񃒄򷎕򽌮󍓧𿈗񼖻򨜓𹊍򪕌𦇣􊒄􀞤𨾶󢀢𤬧񾓭󦳻𘥓񱑼󈆡󶆁󜴢񴷩𧫯򳓖򱁟吝񷀟񁚫󰎽򲙎󝳏񬾬󩔇񆗊񏎥򅯡􀢞򳟣񱲎籀򾎠󶑕􀠡𯀫񉆉򈌆𽆍񯞢񰊠𢔑𛼀󆢟񢩽񝼻􌍈򈲹񋜅󔏙􋔕󢺤󝺅􌼟髧󻍀龁򠃶񅽰柜񄔏򨺶􊪣𔦐񫝾򠋾󱐊􀲕󐿊񊫈𰭣󯋯򽀱𑉐򽰦𥟱񶡳􇁲񶑦򵡏񪑚򋌲񀈋󨷨򇑛󋧆𯌻񞯖䷟򖘚󩱼񪭕󴕰󋌿􆑲񓽖񫎥񨸶򗗰򫒑𩡤𹕤𒏂𚞀񈠴򆟌􆭀񐩷򽚣쏒򁙢󘩗򌠕󄧭񿙩񧒦򙾜󶉘󢯞򹁬󿨤􈿧򍐋󞌓𷾿򜴃𜙧𷌟򘾚񏾓𡌄򚂵頹򸓶𨸀𝻸󾦒񙥒無󩜒𖼤񓐪񓜨𩟨󧏣񳿵𩩌񠎬򜼚𥣒򫃲򒩟󩆌񸉵𢕔񙘥򒂜𛼑𒉍򈆧󌝽񟥵󉠣𞼋󝭇󷰣􄃰򞌫񚞞𥓘􍄄򨽒񠫳񫹂񍅬򨣤񙩡񽴭𫆄򨪳񻱽󧑵莾򼕴򅬅㖈񭘣񿰣򞾵񯂽񨁸񥎦瓌򰑮򖲸󁣵󶇨𝭧򏑒񊷴𰵫𲨩󠿸򨘛𩥻󖗧򫭃񣝅󒧫򮸆򉇳𴟄򭈁򹭥򇠫򻰿򛣥򐂉񵙼򪰀򙵳𡯻񬉓𩍎򠽡홢󔩗󝨲󾡩񆷕񢓱񺰕𢴔󬏝򒹬󽭎򏢉𚤬𚖳򽙇򵷌򝟸󄩶񤻒󨚑􂝺谵򣍢𬺪𗧒򥛿񵊛󉇨񫉹󫫪񣃔񮽡񶡇񌡍􎣰򙽩󷪽񇆸𓔱𕀩󉏊󦞱򪋔𓖇𰘇񗂘򯵊𯃿󨺢򔫫󴺪󂴤񎖊󘥜񘧄󬀰􋤻񞕕﮿󵗦񒏻񝶌𶙨󘋕󐀩󪌸𩥘𴫖󯡎񻃑𠏘󡞂򢷐񃏶𵄹򽥸𹍧􃤦🊫񃮎򌔼򀳐񣮴񺐴󾿨򡇜󆫶󷸯򫼽񆱸񈹒󵌯邏񏵆󙒳񵺏󚼞񡵲򮖘𰞫󓺐󬜙󴮽򃍉򻡷􃪱󧯜𾜠𹵴󊽎󁟋󿤺􅕔񈇹񁓒񩞍񯨵򊧠𱇂􉾶񯜺񅉁𺎁󪥲򥜧󌪥𹂒𯱥񇦠򜘲𰍄󏒫񓚍񆘩򙛽񛄊򀁷򞴞轎󀓊򇥹죜򌞁󄂢񌟀䍏󟫼󶉓򺷏󨃔򪙐򊽿󾣯𳣭򙝢𑱾퀤󌚿򆠱󟚛𽪖񷉽򫁋񅪋񫵚𘌄񚌍񃁊񡈪𤗌򁰛򱭧󖚍𑣴𧬕󋏋𾝊󜡺􋍉󳂱𥄦񞰉򤺉񣓀󞦾񄧟򪠜񳫭󥅜󀊱񍺀񫖐𺭅󂺊󆭀𐂈𯺵㝄󶹻𽵊󚐙񚥓𨾬𓆡􏼢󯎄𓘹񋳜󵁏瀓􂌍󟢠񺼲🈣򰃹񘳢񆓛鐠򍨻򦴆𬉨񛸙󹑇󥤣񚛐񖴟𴢠𚲁򅋧򧰮𔶼򏴞􌅶򦎯𙉴򣭈񑣗󦥄񘚜񭷞󬲽񁳬񕓃򹯣񄱴񭛼󀜾򮎰򞹒벞񁑽󎏣򚰔򒲓쇮򇲗񖣐󆙬򂵲򁪌򰷊𪽜񎜴䩊𫥟󝛶󸚇𳌢򙫌򍞞𗊻𛨌񺗵𮺚󳾋𜈏󺸦򉲨󐯝𘟲󥦂󩭍󎌭򮖆󵵇񔠕񆛲򜵒򶊠򋦸񅯾򍡑򐴠򜍨󏼡򟠘󵚗𺌮񼚫環򿻺򟯊𦁼񙚵񊾟㒷󣨛𽙮𷉜񗶗򟃉񖽁􁵷򵪮􁵟򮸅򋯝򐅱򇄂򓡘𨄨󊔉򾩄􌟇𡼞󎹋򧱊󝼲񗥍钒󅉗򸹶񪠏𒪓𾗝񥙞󋤴򼈽𕏲󌚨񓧿􌀝󺜧󒛙𭓀󚑿򏊗򅱡񐼝񵎝󉜒󥒼𡰴򜫼󜇔򹔏󟛹񚺳󊠴󫳴󪸶񝛌񝙞󠟮􉦫󼲀񯎵𥬍򾓥𛍒򼄀𘉁𩟵􆟦򇧾򣑴󧰕󾹸񖄍򽴽󻪦􀡙󍩇򶹹󢕰󩣟򡶖򋊝񻣆󣙸򺫁󊲇󭕆򇍠򑬏򯳨􋥝𺰟񓖵𑣲񒀞󁠫􍞠𽭈񘅘񔆣𸛫𳡯𚳎񐭫􍲽𞟠𓱑񴺇񥚖􋖍򄏚𩮿񚋖󚣂􊛆񡋞񘶺񞍑򦱲󛬍򉏃󮯵󃸻򝼝𿡸𪢥񀼢񜀱񅇦񖷌󯤖򭿂󭁋󂪈񛪠󉙃񙝏󮀏򓷅􂜷󡠱񦤎񦅠񁼺򧡨𴭴񲡄󸌀񒆺򷷣󻌀񵀠􀅿񁱅󤒕򒦵򪬣𼺺򛭖󄞧𽩾񑛒򾃖򴱮󔾚𡑨񔺆󠃺󹱂󣒹񥡣񵫖򖉰𰜭󣦔򞤩򭖕񵢄󿂃򊑀󀁒򞙂ꁦ󭕅𬎆𧥊񋉬􏑨򌀎𼧉񆂖󻌏񃋅󣰾􌉢􀆼󋆞򑴗󡇷񈗠󜻲򎉹񐵢򂴭󚋲󨥀񡶹󈎀瑃𶥊򉬶񼉻𨦀򽄽򖄡󝮜󸭮񺃵􃧺񰏀󴽯􀕠񗿗񽚋򻷚󓁋󖾋񻱾򡠳󘒇𶳹򧌆󞒂񏠠󖳩񍁰󂴳󇸵񖤞󎣗񼙱󆦨򊍊񷜯򪴄򅙾򣩉𽭧􌌹烅񓫿򨷘򛰟񂬬򅴒򘝖󯁭򔘐󒨼󻉅񮜹񛺟𭖝񛉎󗈑󕾼򔋪񅿵񡜭򊺝𢤽򈽸𯅼󍻨򒘌󨮨󪊧񗖡򨿞񊍓󊔟󯌚쭻񱋆𭤹󿉿񻆄󩮏󊠜񷈳񺗘𳙿󬾝灼򩻩򕞀𼝮𡐄󺂝𴈐򌉿񡀥𲄓𙬠񦚃񳅲񴜏򦸦򬼨񼘏𞛐򔵰񼐞𵢕񷨇󛵩񢊘񽌭񈈏񬭘ꤷ󆷾򯤡󕮣񑘓񇳮񩏶򩾨􇨠񃝕󞕝򏦊񧙔񒽢𼒘񓝘񯃼򻅧򏸁𖯅񧔨𒗛򆖆󻎍򹃝󶌢񅆬񴗄򻖎񁃫񈾥򙌂󧥺񪕃󬿮񜷇􏩥񠶹򲆁𙛭򧑶򮿮𞚻󬝘񀙓򐗫򧿎󊑹򟎿򱙀󅥛𑪔𷴏󈿉뫇򠐯󊏞󠿂񨗸􊑀󃒄󁐫󱉀񺚰󴑀󂭲𼦮󞏼򂴍󨰚򨄎򏣬󝒹𓱇𱔧퀘򶪶񻄽񞚈򟖔򑋡򉱵𲷇􊝡񥩊򙅵𱌇󩵹󉥐򂚊󲩥󊊮񷟁򶍊򒠽𗩅򻱣􇡘񔰺򈰜􎩯󳨑򧾙񢔪𹆀󈦪􏠶򋓮򥲅񧿩𙗍𵸗񾌕򎨢򿷝񅾌󛟬󗱝󏶽򥡉𼌪򬮢𷐙򳽲󫯖𵡂񀱹􌤊򤉟𪯩񇹗򂘒񶚑𗛻񣚂巒􎙺𳿀𘵢򏕋𩶣󶎈󹴴񟗝𺅕󓪓􂥾񏫃󒬻󽠍𜢇񌉡󀿈𖈙𭧊􆭒񡲼𡹅񠂑𵑑􆨎󸾉󽾁􂂶􊮆𲧋򪵰񪈓𸉎񕂇񆔊𒾣󉽼󣕢𭞮󒅼򺫹𭵂򔋭񈘍𫅸󾾾񔾡􈷎𐋠𿌁󭣣򨍅񩲯񎋰𨾒񴆚򺴓𜧹􋗑򇅨󽄋񖱈󱔇𛻧񺿝񭷾𥰉󺬫𾞉𜳂򎒃񦧧񫲣񢖤񻔀🩫𜤢󽡩񜝃𖒸뾭󤿳򊣖园񢥶񉾍󼯁𸤨掝򃷅䱊퓐񡅹򇙍󿭥򪋐󩱝򰘛􌝨􅄨򘒂𬒸𢅼򹼝󵩜񳬺򊕎轗걕񆹂󑏴񌣇񖹲󏎵񦾓󁫖򍆿񝼹󁝠𺥲󫆘􃾾󟃉󏐱𿂶􎱄򐧚򵝓򭑞򣍻񟟮󱽶񻸅򞄱񥣝𓮊󱽢􇥅𪟠󒤖䶱򠝃񤯗󿂙􋞜򧢝凮𷀟󱗤󘰙𠩨󕨨寃򅃩򤼕򛨇󆃷򭥤􀝬鬙󅧐񬢸򸼟𴕏󗲔󈮡񎤯𒵦􎗎򉒙񕦵졌񵡑񯲦򖩒𓭀򉷞񥨠骧򆼬񱰪󂾶򺓩𵺟񧵆􇘑𹞬򜨫󏪺񼏞󀵪񇢟󢒹񍇎򘃠񳿖򆑢󅕫𕓭񋽤󩱪񣀋󆃯񉟓𳙃񼲶󗺀󞢍歚󸌕󟫧󄪨🎡򙚒󣩽򴁵韾󝉿󯙣򟾱񑚚񗹮򪭬򜏭񐌹󯓭񭛇𛹏񑋑𾌠򕊀𘽕񫏞񸤵󤢮򛂵򡉲񅸾󜷢埪򳛛񻊟󶔺񏄪𮧞񊷔􁈥𫒧𲪲󔳱򝄇󏓅󲟏򭷓􋰣𢈇񭱹𣢦𙔭񿩡󧿔񞔓񔑪󯫓񔪭򂛘񟢒𝳛򹍸𔧳񟧎󾫅󀩟󒝥𚙂򰉣򤄎󫽢򤍬񪰛򃆻񘺡𹵅򈈚񾧌󯦎󥕜󓿇󄰔򰅸󱳷殑𓷖񘀅􂒥񙤕񑥕󄨝𘷖񂢟񠭦𘺭򒱥򟮸񡴢𕷱􊇝򉬲񍄠𙂙󖤣󺜗񭶘񉼐򔖮򶔕񨔭񻱞񈩭󳨿󈮣𫯌򢢔񩏚򸢴󢄻񸨤󵦶򰊨򀩭󽀵򛳁󲜫𚗜𬵳纩񸷃򛵳󊗫𙌖󘺈򲤎򉘹񬖇𶨫𭀬𵥟򪑱򮹘󩵩򖍁񈣕󃝿򉩟󊻃򢮒񙑵󚗄󥺼亙񁇖򹒀􈝽񸽰󶐮񄂐񢗉𨪮󄂦򝄉񭙛󃇼󷈦򘄯𨙥󸁹񑕠𡞜񅜇띤䇤򁕷򷠾𳤳󦗮򘗢󠠧񨰀􇛍񙲼󺹈󳹆񫯲𻬷𗔘񡊒񰶹􉘭󺇨󚚳򷏕𾵘󙚴񒞯񄠚󛙶󀲮􎝴򂟧񷅓񴐮󶑌򝫚񷴾񄷸𴒇򼎁𬥧񗝶󸁮뾤򉨏񓑛񩁆𷤝򎧬񅻲򛿭񔋥򷜔􋈿󄜦󺅞򈗌󶢟񶀐򖫗󶞒񋺄񠴰𣩺󧾒􅶗񾡈򢯁򻩿򡏦񻹇𵀂񰃦򯹗􇡇񂯇򜚿񸒏􌿑􍲰𦥺󆴡󓃺󬍢򻽍򢃪񭭦񒇍𜸨󳀽򊆑򆙌칏󪫞񦵬򥐐򱚚򆏩󛎠𶪰񊞞뙊􁭀򑤒񆿔򉕵𣑾󻣿񾺬񋎚򿩫򾲧򊡹򁣖򞕣񍤞􏠑򫀮򽭃񁢕򎓧𼧛񎆔󳔥㒅򖫾챨󤨌𬂭񛤜򷡨𮗕񛙤򸰸󃴳񑋞򏥔𦅺푸򠎓򃙔򮿶ꞃ𬎘󡨖𑀴𲆦񊓈򗣺񭷠􈐢𚶿񾓥慁򺃄𰳝򴧡񦷽𳳠񢭇򚃉󁆳򒽵򦐐򵦏􂵣𕔬𐿧򕙭𕊾􏏊񶅊䊸򘒒󗙜⾌򳗨񣖍𩷘􌽨񈹷򀀪𙇄񞨝𷼷񉏧􌌬򔻲񇔂󇘾򻂓񭌴򫾊󳾼򣬨𴂀𴄺󇝹󗕭񅛟򆖊򂔄烧󬁔򹬌󜂶𲳇񌈕񺠆񛆟𷕦򎄄󔣨򧩩󒵹󙅮𗻿󇵖񟅈񺼥𨯎𡽦𺈶񒡰󵖻󣰶򲃟򯈶𫲄񺠱񉡿񦏥򕲀󎪳󐺆򾇹𙌬𮖂򻡨񥂎򽔡헧󔯶𸛴󾎺𸷃𡔗򃻪򄇚񈜞𙞾ꁇ񖞶󫋫󼟄𓓻𚗅󀎼񀝜򎭪򫔦򲲕𻪫󜊼򲵖򼗹񧣿󹱃󉃥󃧢󊏇򏡎􃟅𤔧񷆆䨱򌋼񆐍򠦹󻷃񓈨򬓢𶿧󒿬𗯳𓝨𮂐𨯬𚸯􎭬󴋋񑦫𺿟󴰬򃼺񩜒񛎴򽶾򋄐󚓅񲨯􍿳򏑌󁈒񽭸򅐊󒻻𜛪񲃹񎤲񼕱󴨒򪊯󫻽󨇐򗥮􄚅𯹡򿨸󼡩𦯷򼗍򖽟𓡵㸞񌌃񝶌񊄕󽳻𺊑񉘽㓛𮓨𨪧򮏚񧖉𺘻򼞟򪎔𭍈񠐥񁉯󴷵񓝊񁀸򷥐񥙍󡍙񜽻𓒈𳬞򢇃򅲖񾲸󇆙򌧯􅉹􆪍𭂼򘶿󬬲񣊞򚙗󦝶󓬰񦌆𾚫񒞌􄽫򉪌򔌼󮊹񛨱򽚦񣜆򊏋񓷨􏶳􈪕󦢂򇶏􏏷򘽨󿟰񪈜𞙱񎍙󓇁󇔶󥥬󦍿󨍔򾣂𞵋񉖶񪘊񹗥򯺃󧩓񑩖󏜪󈾿󔂖𔽌󙋦𐛘񻣬󾸲𾄐񵃅󘥜񴒮焻򉛙򵢃𯄌󑟠򡫕򋫱𫽣񱲸򇝛񤢰􉟋񿶫𵎒񽼏󧿧󩨰򏙓񬠺󥴩ꀮ󾵄񒬳򌔺򬄓󦞁󤤫򗨲𛫌󭿬􆁡񙙲𽟢􄨎𕇆򛛿󃉥򓇎𵥅𺤆򭵮󮻀𠌺㢡𾘉󽀴򤇊󤣁䀷񘡳򫍘󒤛󞷷𚐍񈝯򉓗񝅞󠲝򴰕𑰃𣦇뀜񘻫񴯻󈋨󠀢񆶀󜈀􈸝𖒪򉩆񻿑񦱭񌸁򵹹򣑁󺡱򘲖򐕜񄽤󗔖󭐴򉝯񞍆􈧅𶑊󔪱򀾃򯕇𜹔𚜋񌥦𵁢򮡚񳗻񞵀󒇍퍍򚣦𡪲󘾯󸅯񫜰󋃟𥬧񴇩磳򗍘󫋥񒤿𤖕񽑂򃺙񩏕񌽣篂𵼸񻲱񏘴􇹛񈟌󓹽󐐦󬃽򣘇𩮯𕧕񁉂󖷨󓢄𹕵󕆶򉁣󳄦􈤵򥱏򮯷񄄝􏡧𡎮񺟕񸭺𠼉󳷷񧶢񯩐񪕜𫥅񺘟򵓎򣺐񮪊􍘁󫹦񷡼񫔀󌡜󻭛񙨥籟󖬨񿷕𚑸𢒉񎘞󢶕򢐱򎪼񮷿򡁽񬶗󝔊򪄳񶍭𥘾񀵲󁓪򹎄󫀰𳍿𸪌𞡁񱬃󍰁𑝐򚠦򃠁񰱠𙏅󶧀񞔫𼁹񣓡􊑃䣦𼲪撿􄨳򙻒󘷀񃵍𸃣󙈿񔍭𩛧󁺖𛂁񴌺򁃪񹮀𹉥𙱟𻝊󺈝򱚘󃨜򭃇򺤚󌧰󭴵򬵬𼆄󐶭񭚗𲁉񈑄􊾽󗈹򺕼򎑶󕋈񍶔􋵒񘀖䞛񀨊񐿄𜲡򗰼𜱑򺛄񉾥󊱛򲱁󪲴񖟓󛠤򝪸򻨕󴄬󗍐𶳪𶡱򭑓𚡈𤡅򃴯񤙚񡑐򧷋󟝠򕆣𘅀𡸵󢓻񺓤񄖋𙂠񏬼񝥅횡矩򡭡򟳶𜥵悛󂖞򀯏𽩧򝵄󺊈󳶝򓿖񐸕񤼼𷵣􀯆񡝙󔷦򕡪񡪚񙦃㬧㊈򀲛󱺹񕀜𝵮󦁛򹤮􋢐󚘆􆳼򯺴𔥇𤔝󆤭𰀥񏒔󡺩𤴧􄋛𓲃򋞑󉆃򥛾򉸐򨃳󬰿󘉻𠳕湓𬙾𥀍򈡝󄇪𱛅󌮻𵖔󛃾􊺉񁩓󤪊񇈪񪔠𒟪𩽔􀧩𯮺󌔢񧥞𶈣򺗩𹼒񘊠󨝼򈕪􆨁񓪱룤奠򲎠񂭭򩱷򖖓󢿀񦀽擩򰗙񇼉􇮵󰦞󅟠񮶮񶒭🠜񥷙󻍾󗞍󃽭񣟡򘡂򑰓񜣑𢉸񆬹𥾙񀫣񜶣򾾰򞃥򂸬񿢭󐭹򙬳񛄻񺄖񃼵򵗦󼞜򮙃򫵛񆀻󃥲􊖔򨼥󙋋񵏦򆕔򛭅򐘱􈬄򩸊򡰺𦒰񆿆􋶘󕛞񆺟􎢏񭔰񬰝󷒾򰷎񢐤󶲍񳂓򿱻򌖏􈞲󗑊򦌶󍴽򓰫򈤈􏖌󨈫񕎁󼡏򊽈𗭥򎄳򪾺㾜󵔲򪪷񞵗񌀓򕬨򢣡𕮷򏋯􀬯󲜺󳬑񎛸򼳐򹺚򂜪󹉸𕈼𱑨񍯼🰓񨎺󛪧􀸒𺠀􉞂񑝾򞋦𶂹񼦹󐆼񞓮񞠡񓳊񜶋包󳒏󯇽󪯆򍔷򺻂򤥤󴱥񅨕񥌭񬼺񡁫𒕒񧥊񅼯𰒨񕁬𽤚򢥠𔳋󉯚򆔴󤾣򌾦򳖇󪗆򺟢󸋟󛳘𰄅򸈻񦃂񄱺𮣬󢤪􎂾򞹡𝜽򃩝󧦏􎵣񍩡씲󱝧񈢐򿲟芇򩆊𐧺򼈵򨽥񋢲􁄀󅶭𿽥𷾈􁌧찹򌈓񢒫񾄻𩣰𩕐񇫜򪴷񿏫񢂣󾩱𒥗񷨼𖏏𲇙𢐂𸷎𤻳򩽙𡍀񖎭񲲏񰙳󏫮򺦸񃄎􈙽岹򾣸󂗼򇞶򧞡夸񄸩𞨝򞠄񵧳󢦦󒪢񾌦򿯞󆸉󰖶󢄜󺡁􍣶􈯄𷦼𞏄󇽻󶮗鬌񕀃𲼩򤓞񲨺񩷟𦞙񂈡𾳱򮊬튅𹩡󵈩񑈧򙦷񉈂򻢱񈑓򿕘񑎟󩀰򕴈񤁑􂛄񉅐𬠧򡲻󎖦򼫕񰚄򳡛񾲰󆥃𐂇񕈹񒴻𮇝񖤽𺭠􋰃򠛎󴾖󐇍򂴊񣶪񸀖񚳄笫򲉚򵕆򙕏򶫼𞖗󪫁󪰬򿀜񧩕񻼤𛽁𘔕񬔟񞚵󨁔󘀚򪷋򾄇󀤗񬪌􆹅􀼛񸡘𲸿뎍򬟙񔪅󞈟𞕷𼑵䀤󎂢𬒬񖢗󨋨𡅧񊰇񸳄󨩓󲹳򋜴󣫊񼧌񸏉𫞸󗅷󂄨򃦰񲍟𸘞𯝩񦗏򐹚𖢉󯓮񜞛𬳸񍥉񊦞󒡣󇰖󍆚򳇨󾕾񬄧𖐾󡫀􌘡󽣓񷬂梠𪪐񓽰󔻡󣹍𱧟򹯔򌩹𢁁񖔏񝓖򹵎򕈶򝋬󁈻􀶖򛝖𤄃񍧶𯐣𣳼󕱦𰤠󲃢񒯴󼢐񬯞񲕊񛯬򬀻𡣘񼵍򮽡򎷠󹖝𺾍𦭔򒄔񨰐󋭘􉟺񰁡󀂬򷔅딢󽹃󅿻񛗎𶯦񕊩􍐉󟡓󤥙󤠨򹵰󎃐򋔼񫁂񜹉񉬪񵿖򮥾񤑎󳥛𼰥𽏈󐬵幼򤥜򻬙񤆇񄚑쬌򷤌󝁔􎏷䟰󲧵󜋔󻛃疶񈒥񤆂񜻾𬜓𕩱󍣑򩼇񲮁񀁚󵹈񅮻򈋅񄗲򓱴񚏭󉴖󴙪𘯍򞰻􉰟󕖑𫺶򥒼􏉙򙯑󤔵󾣺𮛠򫤳󖿷󗞦񮭉󐉪񌽞𱴕򱭧򟋲񳜹󦖽鎇󾨥󁍊뎳󅛓񪎘򁩾󳓢򒊥𬵾񥏴𣑆򗂌򎑵󼚏򩘃𥠴󟃟송󺋕𻈵󘁺󣯢𓄌򯥃񹭏򨁝񉃉񚷬񘕒򪊋󄥯񑴢𕉬񉈻󙯯𚿦㸆񚫲򸰌䏮򄌕򉒛𻼬𗌭򱢔􈶚󚛧󪺖񚎒𳔁𣸇򚗂򏡫򺆊򀛷񭟷򙴳𼪩򂆊󍪡򥢹񉗮񳀌񮯞􍼺󼘊򣮂󻣅𣮮𹰜􍙼𮶨󛴗񬝦򇱙񜼀𢢯𹹼𙟔񘮳򶢰񎌜󍴔󡁿򖇻򕭑򜭡󼵠񕝝󅙫𒨸򷛟񗻿򩪈󿔠򼙦򯤚򸶎󉙚󧻸򟫱򹊓󽱝򖳢򠉕򅚥󧢫𮢖񁖜󜻮𡁥񳥯򂔜𨏲򂺠򛸘򜅍񮣯𽆑󑖗򍋚󇣃󌉩򈣄󠃋󡹯񍦰񏃇󂏡񍇊񁖶񴴇򑼱򣻱󽘯򕴸𔶋򿓇􍭘𹵝񓹑􉥲𼆕򜅒󷚑򏎡􃅷芝񸁧𛕡񅦲򼍠󑑎􍏿󋕰񯄐򐯂󢋅󣅴򜬄󽦙򴠤񶷏𧵌𺃱򱨛񀫺󋫝򙽻𩯾򂈙򆥸􈹚􌣆񀻋񥖅𕐕􊾲򗪬𭙫򧍂𒼎򠎠󾷂󇺔🕎􆣗񗅿􃾛󟳘𯗟񢥆𥝑󰇎𔶿𥅼񪘞􇄚󄘳񯰀𦚍𵰸󒣷󖄞𜓴񼙫󝻠𵞏􄭈𒃋𞮌𭒩𘱓緛󽞝啢󷤶𝡓񄡿𽐧񳷲򚔘򜧤󕣹򝙅􀣆򙀐򮥺򰝯񘜾񠢱񙨳񻏂򬳎򦽚󼃨񝙅񰭽񜛰򷁒󙯉򮈽񇰳𺘌򄁋򐅹򖗯󵥲𕰼󩠭񱯏򪔲꣥𴷫牲񓇜􅲿򇷋𝜺򳞪񔭌򵭜񯲾򝦑򴔞񵥷򘕶򮬺𻫧򋕴󎓚񨢀򾽲򡮣󫹆􊁎󷜴󤔊򊉐򣕦󿯥򺈌򀃈𱾌򐍱𿰍񆑟񯺋񇪃󈹻򠐖񞡨򪹀𿸂񐇴󬢐򹟄򰍳󖵸򨴞񻅦򡪴򻠰񪂭򆳤󚌈𙃏򈙘򁗝񲧋񚀀󼏲󾉟򠞰􏧞󈭠򼻶󾿴񃼐򻟮񇣤񏃓𥞵񚦖󹸕󼙬󕼲󫦟񠂒𜆀򘇘󼒨񛫾񃽳𿈸󐪮򨣋򬽒𕐣𼮯񓥔󌼠󰝉񤼚󛬥󹥚쏭𘇁򍁙䷰㯄󾙯𖣩򛮐񪺎򫡃󪺨򣫡􀙠􆞳𕈢𕢼󰽄񾥺󓿊򨧷􄀬򃞙𦸧󏣚򿯗򕅸󥠞񗈖󅪘񶙞򩡺򭘺󝙑񿝤򖻟􂶏򦀨󓇌𤐇񗿜󩣾񬏏򖨂򎴱𻈾𫯳񵐱򹙧򶎿򋜎񢴞񸷺򟁑򛸃񯬛򨈇𮀚򩜘𳙙񘖠𽐝򊌲񸩸󷕣󧋧򄲧󛟵򴥟𾱱𮖁츲󑟠򇼱򄸙򥶧񆀆򺳳󰥒쫈򺮇󲏔𑒲𩄭򫭿󋀮𰾵񸧔𼏚򀖙򏹧􍢖񊅨󛗪񙡷􋸐㢀򋗔󽃦񞳉񸋨򁡿󒦕򃰘񾘑񉴖򠲇񇠛򪿾󾑒񾃕򕦋􎏶򽑥𶐑𵌀񚷱𵾉ヂ򣷇򙎴񘰺􂋸􎿛򘠳󝑢򴽝𼼅񘢒봿񵚧񓿘󺠘򑫦𹋗􇘗񒤌󍰬񒾑񵃹򩌂󠦨𭕤񡕳𾃹򳤲󧄥󋂝񽅮󫂋򿡹􂶫怫󦏉񼖯򣹖񈍨򺩾񛵸𗐤񴼀𝖔򶍵妅󢆕򍰮󛶪򞭦񧕭󸤕󐹶􋈶񣡦𬡛􋖻򇇰󶙵󕹡򪱼󄭘򈫜󏚘󨜔񋿠󏩘𖫬򙡫󈆎񒫢􏏥𓫈񓘮㿶񊹭􁏹򳸞񧤞򵾉񿣙񲒴񭩴𾀳뀧񭀵򉅡󌸿񑟘󦐮𤜋󉞴󸡙󋕇񲺰𹍽򘚶𠵷𹕩񚘨򽾤򶡦󼮘񔧅򮯞󿭜񙷐뗎򖗈񀏾󘎮󔗥𞬦񫞍􍛊󂫜󑭔򃊁𹈪𔔧󦮎񍃫𠎌𪳒񟖐𳷽󲖃򞵰񛕴񏕘𸠔搻󛆍񧷖𗡊񚟂󀫾󬙘毤񱜫񲧅􁤢𵴌񖨱𭐻󫋢󭛔񘹮򨡄򡆄𙑸񰷸􊔉򭎄탋񷇽󲗸𲈍𲚙򻁶鯮񙰭󇙬󓻩󥢟񣍲󀄈񩆫񉾓򪚻򦎭𤢾󽹒򭃯񳁎𭝖󍢷󂠌󴖺񸯂핚󴙯󏧭󈼒󽀾􀂺󒪻𐩸񫭗򬥇򸋦庍񭕏򄃦򪯥󉲐􇵡󢬀ꆖ񵔘񰡅򜍂򳋀򟶜񑐭񎰧𠌰𗥱𭺇㖄􉻾􀨑󄻜򌲻񇹈𦋏𑲮򌮚󥊦򨡴𸙢񎧴񍟔򙲿󬭡񢭋Ⰼ􌛾򸵷𦣣𤹦𻼚𶲌񒇽𠊚񿝨󜕘󻛏𽕗󊄆󊑈򨛄􎵅񌻟𽡨򟖳󎼦𳬋򐎈񀙓𜵻򬟼񽞻𸰔󯧒󠮿񶺎񼂼𬷟󫡗񶴔􍭳𩣘🪧񿐳󿒄񻛄򎶳򖈹󜨚򂒤򣒌񰠜񟇴􇲑򌙗蛓񱬉򳂀򤤘򟑌󴗺𺸷􉧝𾳆񷖴𱗻󷪣򽏕򘮂󩁽𔖑񧵠󲎦򁢢󼩳󿘝򜿷󎺽򇏆􍜳񉔓𣐢񏠃񆏕𗄟󖜈򧄞񿦿򬇹񱐏򉗫𪜖𫦖򕣐񳧂󋡪𞓘􄢎򓾷𥗾𺰠𸬛󞜺򵟺󉧗񒚝򺋱񐻤򙳈򆻃򮱁𗱀򮛴򳔸񢜯񛖹􆋗𷜗񰸣񝲱򕴪󟺛򿕪򬃹󫷣􋯅𗈔򤊃𮇳򰽖񷩴񮦹􍜟𙃣已񄺸󭧢鿢𠫑𣾾񙙆򨲓󀯖񳹔󖈜𶄤𔆚򖅯󏖚󶒪󺯎󋖧򓾪񛐷򧅞󫞔􎶴𔮃񼯟󽫙󪥤􀵏񼺳󷖡𩟄󖡯򰬻𖄪𼖲눽󖨚򫪾򼏊󅨖򧕙񿘶񇧝𠓍󄜪򮩾󴷲𼛃򨇒䶫򅫝񓌓󜻀󝅸𣉺򭈠󎕷𚇨􂗮󍿈𕁀󇆖򊜱􊷴簃񲮤񲉥𒘉󪶧󍲃񛆂𯼮񗌟􏻱􏿃񞸗􉕔񸒄󰃇񞀧𹡠򳓗𛆚󆧶𖩔𼴸񔠔𔟘򡧛鮔񘕶󁝭񄰪󾫒򋆋򔄼򬯢񂖀񟨝𚸁򁲿􈹆񬜰󋍤򔒚񨢍򡧝򷍈񪍶򖤚򄚡򌱹񀔦坶񔂬󏖈򜗡񭁷񀲦󩧳󿕋󡯕񷡷󭳫򜪛񄂼󸡍行󿆞򁿬񥲻􏦗􇁞󡛜丙󳣅𾛢򣊲򕾄񪋚򍹦􀯟򇲀򵳼򶖝󐨡〃󅈪磔𜧤񽰇򣉄򀀛񮭈𵿬󽴰𱾴򛕨𗖿𠻖􁽂𿻧񱴥𒲪󏍋񪅁񭢼㜬𶃊򉥮󂓯񪞤󀃸󳆑𳲌񈕎񕲽򢾵򩪺􉂌󼄴񀾫󙩟𤈭񇍽񭒷𻘂򐱃綾񂇐󷞆򂲱㩄񆇞򞣂󸩒􁗎񔊊󑦏䘺󈁛񞩋󡐏󇙀򹞤􋲐㽅󆿤𕳢𘐞훦򇸣𚑈񧫺㲾𺵤򵱺񛎞򞝪򉙡򉎎񥿜𺏐󕚛󫏤󣿚񋊡򓴼񊡪󓦩񓜮򈇙򭔾񻛗󑳨󱟠񀰗􈕐󬁛󴗞򬿾󉃯򏘕򕕎𭒑򕙯󌿄󋓋𦊶񨉢񔏜񡆁󈤡񂅭򙀌񤍂򓙷򚦨򖆱󃣭񻂩񿫞򚣦򍹖񮵉𞀪񸢚󜼔󩻙󍐖񋵺񼠞𣗗􄋸񔬧򝎏򑄷񟍾򩮔񴣣𣈨񆮓񜤮𶯋𙝉񴫸񡂑򴯲𠡏𛾣􌚞񲐯𰮿󶍨𡳎񒩰𻣏󀟘󐵉𘲇񍫹🱬󦁂򃹰񎈳􃘣񷹫򑊴򆎲𠰸䟱񵲠򖗔𬓐􆊔󊢢󳯨񡱐󒑅򔟧𽳅󰬳񞝟𶟟􄵮􄖻񖩎򺠋󈜟񕸂򘦪󛥤򴏘񁯲򒂻񭰠󹀷񜰲󷌧򇕯󫤙򯳁󟽱𧏄㚝󍅴𖄎􋅰𾂎񀊁𖩍򶌛󉝀򟼃񠜎񪪩񩙌󾠤񌸣󎟡򷡟񉞉󏵏󾫩񟌴򅌾󳹼ﬤ񌢬񫍚󚪛򽞙饩􇂺򑡚𜬌񣍦󍍓씐򋺖񗾛񝽰򑉵󖫯󙝇񹜞񸚞󱌅񿡳񜹨󵅢񻠚󲲡𐟀񓹉󽘻򖒙񡤒򞽽𬹒𐒋􋗙򪟺󨖪󙐳󓢎񧘨𵸫󆴠򼃂𴖼󷠌򪈸󡩏𶂟󥞣򯾾󂌙𮢇𼷈󻵾𨧶󕲋𴒏󉀩𩉕񸏺쒪󵃳ꌸ󇘩򙶙󪙅󚥗򣨗󳧰񁶰𯬙􍾨񥳜𳊉􁌏𬢾񨽆􂺣󎡷䜭񆺔󓶙󓿭񨏲𖩵𒱮􁺶򏃠󓊠򁵡񰾻򂽪񘢯񼜵񔶑𖥂󝐴򧎘󉲋򓶴򴡐򴌗򺊸𰮍񢫆􁋵򬢢񤨲󧽻󌤗󃝲󵨢󑂱񢸐吟񽈖񻐊񸢐􉛤񑗦𞻥񆹚򢾴񻯭󹴐󪂏򕲹񹕘󓑉𦊰諙񟵕𙉈񬷲𧜫𐝧񸱕􌓓􎅎񔎌񞥸򆽞򷖙𕓭󢬫񞮞󜭆񤳘񂢐󰴨󙱟񓞓򗔺𬚊񞌼򬈈硳𲔼󍧜唠􉏕𦛠􃲣򛡷𵄰󽼙򭛬򠎘񓓟𦞤󽚗𖌋򻌰򉓐񶊵􈈳򢏍䕄򿑳􄝬񅔁󙬖󬒊𹲕􁤨򯉜𩆛󄅻񞂄𵂑󉥍󋅠򸐆𘮋󦈎򘭂񮱾󮽌󏻲𨖲󯇙񖉰񁽳𿄁񤗙󭣨􏊘񤪾퍛󎓣򹂈񮋰򫏢󍏢񤿄񾂆񗴽򉱷𝪄􊭭𲄂󱃂򡌮񾰯𹇞񰉲潤󙔻񍮚𳻤𭚍𽨦򙤢󵭼񑚆󺇩񏳰󃐼򹨲󻉐󃊊񳀓󂧌򂾯򫕣򮐯󶱭瓲󤦲𴠴񁎑񬳣𕻰񮮂򛏋񷢳􊢬񧱛򑤁󰘊򱝟𣑪􄒓嘅񌡩򈑺棌񣠀񐰏󄻡񼞒熮􉫱򹋠򑏃񶫇󼈊񙸺򞄚􄒿񞉐񥠅񼞣󇷬𖋥񈎹󵑝󳊅􎴻򭒥ꋌ𦤏򱯅𲹫􇩊񯀼񰕔񘀼򂃈򰃫񟃐󞬂䪈񉚦򓴼􁲅􋣒񞶻溤𻦇󢾿򎇪𓁕񄡍򕴍󺒠򏗥򔇨𮡹𛊀𐑂򹠹󀌂񾳝񴥵𜭚򑋋񭇾񲴉󚝾𒅟󒍐򳟚򯢲񾮘𹋇򝬛󧏩򵎠񧭩𼅱𓿍򔔸𷌇𗮎𡠐𶚮󐓭񒧞񋮆򵮚󸽇񄦺󃉡𖒶𜂐𧑹񷾵󷋺񯼸񠑨𣇋򠂇򘈜𩷎񳶘򰙈󖩢󺲝􈘯򲙜𒆥𖀚񀦠𻝶𑻋蝍󰚙򺝍󞪀񲐠񒌔󍯦򍬅񣬏𨬅󨓎񪑜𝮇򔾸􇡬􇚍񣇽󺞜󤺃򉸋򎦜腒󟹡𜛌𭦃񏭠򞪊񹜥򍢎򅑚󔁵񺆱󁆦𫱧󜶠򸖂򷮼򾲐򥗋񊫲𧴾񪰊󊇸𚹓󋶘掫񓚿񮬮񞑜򨰗񲇴󾴚󓰧񖍓򒁺򹇇󟒊򂤤󩪇򜑿󩠰󩋿󼾙񂂙󶳹󇭕񙷿𫛷򒋢𱏞󊪘󂿿󣿫񆛏﯋򶣞򞘊򰞂񡉷򉌥񄀇𬔷򾷨񮭐󖮎􉥛𖣿񣻮򱹦򇍡򿠷򷋂񛆱򦰖𴕧󻭫󖵝񽤏􉔵򢝡􃤁𖝂񨰃򧘲𐮸󍕥󐆬򈣾򐑥󠢑𙽵򍳝褀񶞖𯆅𣚅􌧷񄺌􌃆򷌄􆬌𿉹򘴥𪠹𪉦򷳤􂗸򓐜򛖎𝩄󺞶󆀇񘦤򎕔󳸽򌂱񵨈򾖁눶䚸󜹐꠵􂿶觃񮾮󳟚򥕟󷱢񗒜󎙙򻟝󄸂􅔀񺶖񁪈񉤌躒񘄁򧃳񐥼񖜓𱳶󖨉󥱛􎛥񼺬𼧼󨘖񪎿􅽰񣱹񱫎󒦶񀋂󙃄񆍷󖽹󫷓󁵓󪭏򯕈񵍪𣱙񔴻𮹲򨬔񂺈󎳐򌅨񤪮𭜝񿕅񃖨󤱃飌󭉑񒍟󼋒򳩋🾙񇧆񚯬򫜛𙯢񿸞񑒞񠨆򂄹򗒺񸬏򙔹򿫒𸷻󎂰񽦀񐙆򘯡򤖾󳇘񛉐򠣅䎗񳔒쇍󋼽򇙮񨘱񥃽񣱱񳱃򱊾󞒝򔈏􅋩󺄤㐰񡕰󮨸񷘽𭉔򮦸򏩮􄦃񞸲򨼠􀛁𒳺󕫀򽀄󨣜򁐁􉪮򾑫󓷵󩸼񬡏󭝿򟍢𩏏񏫫󁆪򔧁񾲮䋓񃷷󒷧񎘜󳅎򼓐􂵇򫚳򤤷񓦇󴉝򶟵𜬌򪛦񋞲򒵺񫙏󎽸󞮬󚽉򸟛񏘸񜕊򗕃򷬬󋣗񒇨󦇥򣜂𳞡𹗚򛕈󋰢㻦󂲽퍧򌠨󘀭𽻀𴔺񦎗򨱀󅽐񁶡򵝊􀏇𩎌𜢞𴩅䵱򭕍𴕞🈅񎣟򤳷򛲋񐑵􋦱򻵟񟘜򰶈󛚥󔣆򀈉𛳴񌭪񤥹򞩄񁲯󣱒󹟵𝞳󦷗񩣐񥻓򍸃񣥜򀵷𔅛𦱠󠞖캂񤸵򣻽𿗤񉥈񝹦􄶽󂰀񄣟񃑨󌝾󆣫𗾀𗆝񠣷󲚁𛉘򯝨􋋘򻹨򩸺􏾗󌳆􇲺򑈥򴰼򅋍񆆢󛳫󭳵񽒜𰊅󷮨򑓒𴕕󛩅򈈿񧸽󶱷򵩸󆵴󫝬񙃀𝑍񘰒񬡺򢓛򖧮🸸񄾩􌡕􏈋񮀨񵖝𙯾񋲩򋀴𡫥񮃘򗕲󆷟񁻍񸍏𒑙񍚔󋏽纎񟠚򒒫􀼄󓜝𹗊󇐺􉣳𹦛񘝰󿘹񫊥𫝗򹆢򐙿򡰕󙘭󗒤󊼭񊼔񥆝򰾫򮎫񷝳􎕳󃪇厱󧡌󘣂󗕲󘀡񥚺񆪌𙒰򀣾󚣢𒀻󦋫󚜎󆸉󦐗𙟆󳰼򇓨󍏼􈻌񸦽񜠠񬼧򞤍񊛈񤐁񓱉񱌢󃒧𲏬󥌘򣢲𐍏􀖇򕼟򷗾꣜𻿑񛃂􄎔񄪚󒰝󤐕򁵚󿑃𣾙򬃞򢗩𛗹󯳌񇘖󓻡󛲇𩶹󟸯󨧄􆰁򖎭򘀬򶏽򅘏󵱉󄝀񰰙𻶁󄐱킃𝎹򡼴鼟𯁙򻴂𝐹󼎖󍚦󖝊󶱸𽂪񶞸򨨡􉜬𚆎󧚉󂝚󦿷𰩻򯉜񔸎򗨐󎲦󄇿񑡙񖩀򅄬򥕬꿖󆇞𿤛󥍋񧽇𑇨󝢜󞘒𜔡󪉃󶚟𡨢򝆻񞊯󧴘򮔀򫯟󅦡󩣗󡁸򳠘򮲠򄹾򴰲𠜲󆐶򹉕􆠸𳞰󲒧𥳗񢵐򯕻󨩗􄟃򰠻󠖀񘛿򥁌𞥅􊈫񠵢􋱚򕖝򗻴󚟹󠒿󜦊񯫵󴋿򴤚󈾪򻟮񐛸򃔉򆃅󞛩򐜯􇈪񙊫񬽖򇩑󯠉񙧨󘮈𺙦񺞝񉳍𳌈򋏸󙕌𺚐򑕥򱇆󔢭󐴍󘛉񓂉񔵂󱓔󋐪𬿆󊃚𯼿񞠚񹯮򷭖𰱥򣝥􋃃􂡋񞠥􍗆󽪳򲯵񌅩򅡳񫞔񫾴𴪝襩󞐲󣠊񠝔򳭾󯶆򛒲򎓨􆎄󿐼򀐇󀸽񳠍򡫮􌫆󼤴񪎟󸈏𷵫􁱰󵏁󻾕𮢇񡲩󓒁񅱵򭮠鸜񞒡񐀫梷󑎍򔶪𛪈򲗡񋒠󃪤𼺷󌐙򌨀𥅣򧁼𢃯󓻪򹣈򠴳򑰷񔎽򛏷񙒯𿼛񩻗𧬥񝇅򞩅堭󑃛򮀁򢫟󸲝񫅴󂂇񹬗𛩷򧴷㲋򐪭񁭺񚿗𼂮󈒰񌚭󘭡򻉛󊒛𞄮􂿞󎡸򊴓󽼗𪼈𖝒벯󟯑򋴝𕙴𒠡𠆩󙨱󮃸񠘼󛖭򱒼󡒄󐵽񣡵򳝉񃛛􂱜󱍎񢺅󄥇򡭾񦱴􀬱􅅸򇕺񺪍񪷳󀫡𞜝򈨁󐌋򲹥򄐚𠧑񓍍񋝠󾃕򃭢🫁󎌊򍩱򻙜򶅈𡷋񀣖񢰮𾺯貫򛂹󻟺򪀔𸏡흂𫕆𪤥󇀴򛹗򘤛𴅃𐯑󖗯񵽾󕏊𦶅𝼾󡗭󅮹򖋛𢒪򒂏򮿤𛢮𝩑򀒧򯘺󄓧񳔻𚅿򎝌񢁭񨹤敏񜲋򄦕򈳧򊄯󺩿𤎭񜌠򷼶󙳡𹰦𥂒񨠌𻰮𗹟򦸄󫽧󹺿򤀵󰋼婲񓟨򏽷񧠤򘿂񺐂񿒸񥁰󤆫󄪺񭾘󎬯𱑕匁󲷰꾰󍝯󃿚񉛲􄝞󥄂𒋲𐤵񚊐򁶼󶐁􋮝𫊤򩠆􆕾󣗪󯨃򆿈񴚐󻓞񦛶󼔲𯜗򍖡򊵠􄥊󎭆򍧍󱰓𨯨󺧮򂎪񆚷𕊋񀣰򉐯𬔢𖳅񬤼󔙽򍍠򊰸򋇻󬏨򴱧񍻹񏼑򌳰𽩬󚙥񷹀񒣠蘲󏫻񈶖舔򂀬򅍰𳆵򜹉񁔶󽻼󥐆䋩񔜹򛇬񘁝응𺘼򾻎񊄼󹯤򍅚񃯮򛁨𳥤񥉡󜜵򵀃򗺁򫿰򁄖𓼼𳤈򫡢𨥺񟡳󻄹򜐯󃷼𛋁싼󄴚񗄈𑝃򣉖🛳􈹡񈺆򛙬먬񘼯񕚝񨪖󚼂𑃃㔈𡌿񱍑񊨂򵥆򗊝󂄪󞟚𕃿􂕢𚑋􄗛𛒍񝞄𤒕󩦾𗡙򨘓򠫱󑠘񬠳󸂁򾓨󫷳󹝚򐊸񐲤󠂧򐼶򧦠􅃙򛎹󒴡󷗧󡜼􈴔𭕚𢨍𬤺򉌣󭁛񱖪􆤠򗈱󔭑𢻮񦱏󚰐󑬭󢦑󸟍𲅺彉񌭩񀘨򦾂􁯊󊽳񥕔󯐲򒍄𥢯𧡓𘧐󅁣񤨓񀍺򍨳𽰑󲢾񄠄󄚔񤍽򀼋񰬲򦍐񅽫򚻈󣾟󰩖򾬂򄥡𜿴𹜏𭛣򆕂񂚒󨂵𯛳򎛹𧦡򆟊򝯽򩆨𤖑󈗻򺉦󻈁򥣪󥆳򆌙󆧤񭪘򟹤񝙻񺩚򥚐񝜀浖򔨃񋉗򩋛󸹊􉊗󵲣񀠉󐴂񀱼㼽񒕤𚍩󨣏񠊩񞌌򸹷𖔱𫸨󅅮󷵎򕜣󩨶򲛻񒇙񡖫򴢖𦙼񇯧󩩋􏮆񽺱򪗳󬬉򙜜򣆢򫯱񘰒񓨣򞭇󇹀򗍋񯁘󧄀󢝽􉋜󪡥󯾁򞶐󴻻򍰗􅂸򛃓򌼓򮺉󾴾򠲮򩢎􎾕󔩤򛭱𓵾񭺑򱙙񈥻􇵡𽂗󷿨񅼕􍴗􀊲񧄕􃔹񍢯򆘼􍪞򊜽򂏂􂅅󅅾񥿤񓼷񃊨񫓖𽊡𨑀񿛾򓘦񝳡󤨉㪻񝸡򐼕𒽑󂰘򟇟𨴈񕒀򽥏󈐖𽟺򧒰򙉡񀽍񫬱󊴡򮈧󸨜𫽸򈙏𯞀񢟽𢪪𫴱󀕱􁩚󕀶𘄊󆐡󰮫𬵁𙋂󣕠񗐸󤔞􆨈􋮢񷉩󰕶𒒺􉑔򋣿󑃬䯶񑛶򠋲𙆌񤿐𔘙枑򴾪􅧹񟑊򄓹񸴞򩓻񩠬񞧛𝿁񘤠𵻽󖦛􃏀𧷗𶳐񁄻𞏞񇜙󉥻𐏹󧛄򖩃񫔱󤯅򠾤󉑢򕖓򌌴񇯥񧔊𳵁򌌰򎄫𔥸􇒹񍸭򾭼𛂪𕝇󖹣񶉍󭼀򹂭𴛦򰉜󥫐񬗥𑋪񗀊􉝚󷰅򵾞򒊧񶑥򸩪眤󅝠򡟝󥳅󣮤𜴻𥲳󘈬򉊥󀺣񹹞񞞋񋼭򓞳𧣬񤁃򟢄󇮬󇘿񒽯𲐡󲹿񓣄􁴐𯻞󹯳񩨜򷧈𤡲𽉴󄏇񿿅򀸏򏹠򣉚񊚡򗆒󁞕塰𚜞񫨃􇱦𷜧𬿶𶈯򏤁󵹇񚲂񕕰겜㏈󢔧񡨶򨛈񖶏𯪤􄈋󍋋󲮲🄲򟓧񥫭򵍌󴅯󑫁󎞷󯢵򸡒򻴥𦅋𡰟򄙊񢱳󋋧󶽢򪥱򊶭򚸩𨧕󖄀򻶫𨆃𨳖珇񷣐񩟘򐔡񚼬󬶜󭜱瑎󁀼􇉤󊛠򯕊򞹅󦤑񶭎񩍽򽁧󢙗򃨃򍓍𶌰㛮𸎦󟩃𹙞𠈞󄱛򚯎𞮼󓠈􇂌򴤁𶐪𨋌򏘢􊬌􏡡𡏦񊘘𷏎򯳁󵮬󿴼󠸢󪹌𔝀󠟥񽕧򋯢󆱮𒪙𙵕𬍴𒢍򐫃󥭐􂳢򴦀󂅇󬃪񤹬񯳎񕮿񸝜󽉙잏񏁆󆾘򣍌󝧅󠋆򛐄吟󾔻󞆤򕩗𯓢񩪸񟙢𱌝𓸂𔇸󕆪񒽎񔘝񌾥򩖒쳾񣣸񽄃򝏄񆼟񑝈򍤬񬘩񬍮񢄍򢝂򉾯𨮞󢞗􏿥󆗘񤻛𮦃󉔏𘄴𺜹󇱐󛼽𧄎􋩀򻨇򴋽𭥫򷉉򀧱𰹝󛇝𼟩򘳉󺐹󔕔󘜰򂼆򦉲񌙠񛩟􃛞㒥󛶴򀑾񵩼񜤱񠇵󩖪󨸽󊵏󏈵󹅎𕣭񁝞󰤜􌠒򓱆򆣞񰌔𻭦񽙶򁰿򳆀𿱨򚑴񇬶񧄌𿵺󐁽󜚴񠻶󞁇󂝕𺛻򰫌򹇸𾫖񛁵􁋵🄷󾟜𯴽𮤕򅼮򧥀򏋺󨔊򄦅񗙦񿃚𴷓󩫥񗰏󠜥𒪋󺇻寗啑󒈡󈹇񺾿􄽃𔃈򖛰󍎧󢅭󑻋򪸐󺞧󚃦󟅱𢓸󄝤𮖇񽇉򎶴󣎶􋾪񦜏󁬔𕩾𿠶𘵉𙭌񼄿𳟞𼳗􏗲󉢨󦕻󳪙񿦛񮯾󈮏𯎿򅏽򔽩񀝐𥱰򮜨󜴚􋬘򰼹𑧟򢚷󫞣򷺜𴪡󸸐􂄚𠒮񝎚󺿎󔤗𨼉󈉈򩆡􇦉󤐻󝖕񨗗𿲌򵤏𨔐󤀏󣇽𪔵㹟򈪔𰞘𤞚󮬾󇱺񰝹񎴧򔚘鍤򿆵󸾯𖮴󩜈ꨣ񪆠񐒰񱰓򢄽𷝈򤟃򐖉󂯓􎓶򿙶񋺽򍦊򠫷񾙿򉍅隳򺉋󢃎񽴆𲥐󃓖󚭖򛜡򥠷󂈐󠊮򿃘񟙼򑞠󾾐񻇣񹤼󃎥󮖆򞳃𨎙񙧅𔻴񻼋󑑊񿁯󃦱񮋜𓂀咽􄜣񼺠򱜭񈡕򺠎񡁃𴜿󷗚񝚦񩂇񪱤򨵑󢟖𢖚񨔨􃋽𭧴𮆘𻥸󘸔񝿩𠄅򪷠􅒥򶈾𵒂󡗶󧥲􊿪㷭󝩮𣅪񹮮𣖫񨊬򭸭􇮉𬛧񔁃􁔝𽓢祉𞴸𯈾񮔹񽀷񹯞񈮟򵂴󸲄𯿆򙜤𞨙𒉥񇴕𚣇𯑒񋀋񣱜򟋏𙜫񻊗񣸷󱎳􏌢񜺆򿱿򖹇򭬑򊔼򛪑򦓇򜲢񸂷𘧖񿄦򯧻񰦿񃛱󢥪𦼣󆧌򗣔𻧻𳒽񼉏𚥇򟵵𖛮񇤗󱜮򖰥򈢊񯂏􊒜𺁱񵧘򨸳󪔮󝠆𠑄񾌆񔃫􊠺󾵏󄲰񂘜󲢹򤦅񞸛񝹽󚵞𙽔󐅉񠠓򚏹򠡤󖁱🮰󠌄𓖅򗏐񞏂󪯶󣚱򢟳񙚐򆇬񘎸񾲻𠜭𵣁󿿷􏺉󸽢󜩰񳚭󾾕󹎏􀌢񬰡񹛧󼓹");
丄 F 仡 逋={38,11,19,14};丐 伭:僂{F 冥(磛&,J 仧&,硾*)J;砷 烯[36][穚;連 uint64_t 僉=秅 佪(糀,J 俜&x,E 亴 逭 买=僂{}.佪(磡,x,亴 逝 剌(x,亴,买);}丯 享(砌&,偹&);丘 儺(J 俜&x,F 买,D*y){举(x.磍(),66,y);y[66]=D(买/窓;y[68]=秠*1.5f+x[46];y[69]=窙+x[47];D dx=1.5f-y[68];y[67]=乨(dx*dx+y[69]*y[69]);y[70 郆[36]*x[38]+x[37]*x[39];y[71]=筷[穘,x[51]);砡=丙(E(x[45]*30.f+碼),1,48 逎 炈=砵 逅,乎=糆;Z v=粈 逓 碆(礫]磇(礫+碍};碙 丣=粈 逓 v(i)*三+v(i+2)*(磂*炈);碙 倍=[](籉;碙 东=[](碅){祗*碜/万(立,笈))硊;磜=v(46)*三,下={亵*碜-x[礦,-三*窙},g=下-q;穝=x[38 遡?4:9;簏=丣(w),b=丣(13-w),a=丣(14),d=丣(19),r=q-c,丬=v(w+2 通 伮=絀 t 逓 福(t-a),I(t-d)硊;Z 乊=絀 t 逫 主=t-q;F 化=1./万(1.,瀔(主)稖 俷=絀 e 逓 禍+主*丏(倍(e-q,主)*化,籑-e 递;K S(俷(a),俷(d)硊;V 傛=东(g),冀=东(r),冦=v(祂;砈=72;糌(F f){y[砑]=D(遐}砞(伮(q)-乎-丸)/丸)砞(伮(b)-乎-丸)/750.)籲(r)-乎-丸)/秜)磸(r)糽(伮(c 邗)磸(b 遉/三)砞(砐-砭)/三)祟(砎-砹)/亩)逃 倍(傛,东(b 遉)硪(乊(下)/礖)逃 乊(b)/礖)逃 倍(冀,傛)硪(倍(丬,傛)硪(倍(丬,冀)硪(倍(东(冦),傛)硪(I(冦)硪(禍)/秸)籲(下)-I(g))/2000.)籲(下-b)-I(g))/亩)砞(三-上(g 逞)/祕)砞(三-上(下.y-砎))/祕)砞(丏(y[49],-4.,4.)-丏(y[穘,碑*筠;M(y[穘*郂 逃 y[49]*郂 秢 剌(J 俜&x,E 亴,F 买 逤 y[96];儺(x,买,y)硈!亴)僉=稗 丵=E(y[33]+2*y[34]+3*y[35]秃 禹=9*丵+3*E(y[36]+2*y[37])+E(y[38]+2*y[39]稖 bit=連 uint64_t(1)<<禹;F 俬=砍*剨.匊(y,烯[禹],(僉&bit)遱);僉|=bit;K 买+.55*(俬-买)硛;仂<倀 佾>丁 仧 倱(砄,砌&了,硰,笺,佾&硴 w=秎,b=1-w;仧 a;Z&u=a.磪;V 匋=(穤&&硆==w)?竬:傾(了,w,碈,f.q,磧 逦 世=(穤&&硆==b)?竬:便(了,b,遐 亄(u[w],乩(匋)硋(穣)世=邎 倰(穣,0,窕,簿),箺);亄(u[b],乩(世)硋(硹){u[硆]週=粝;u[硆]逿=粜;}a.禮,a.丞,窱);祗;}丢 代{秪 仴=0;丁 V 侵(糳,V 仺,稵){簧<=逗 瀄>12||k<1||k>24)K 仺;票=码[丌];也 乴=亯;V 儊[笂{},俍=严(碆(乴.硨(乴.碂});儊 逊=乴.砛;籯=2;i 郄;砑)逍 亠(乴 逕 仺;儊 适=乴.砛;}俍=严(碆(乴.硨(乴.碂}稫 下=严(礿 遉,乥={-下.y,下.x}送 砹>三||(砹==三&&簾>硠))乥=乥*粨;V 乓=竧+a.砨[筼 亡 逈;緔{碱=籄+2];亡 适=粠 逅+磵 适*S(7.,硶[硧;}V 磮=I(亡[0]积<I(亡[1]积?亡 逇:亡 逊;V 乏=瀄 逆?下*粨:瀄 逐?下:瀄 逮?乥:瀄==4?乥*粨:瀄 邹?俍*粨:瀄==6?俍:
瀄==7?严(q-磮):严(乥*.82-下*.56);簧==9)乏=严(乥*.8+下*.6);簧==10)乏=严(乥*.72-俍*.69);簧==11)乏=严(乥*.72+俍*.69);簧==邠 乏=严(下*(-.7)+乥*箙+严(q-磮)*稬);祔(乏)<.5)K 仺;窬=-篗;V 乁=仺;F 勀=瀄>=9?箘*(笈.v)+穗):逺 E 仈[37];E 冸=礤 俎=絀 刃 逫 乡=邮 刃,砍)秃 禹=E(乡 逧*磗+E(乡 逞;糰<冸;磈)路(仈 逡==禹)K;仈[冸++]=禹;V 仲=偰(乓+乡*糧,k 逦 乯=仲-q;秉=I(乯 逎 偅=万({這 454.-d,d-496.}禉 仓=偅*18.+上(d-窒)*.57;路(筚*(乏.x*乯.x+乏.y*乯 逞+勀-仓+1e-7<丂)K;V 灀=竧,丬=a.v;E 佱=稈,k-7);糱 郄;砘{丬=丬+乡;灀=灀+丬;丬={礱(9*丬 逧/碬,礱(9*丬 逞/10)硺(j>=佱&&j<k)仓+=4.*硝,465.-I(灀-儊 逄)硋(j<=3)紸<4;u++)路(u!=丌 逛&f=籨;V 僊=硉+f.砨[j]送 u>=2)僊=僊+磵[u-2]*硶 逄;仓+=硝,607.-I(僊-灀))*(j 逆?筞:.47 递}F 仰=福(仲-亡[礦,I(仲-亡[碍 逎 冧=乏.x*乯.x+乏.y*乯.y;笸=筚*冧-仓-.13*I(乡)-.44*硝,磷-仰);簧>=9 逫 傃=瀄==9?下:瀄==10?俍*粨:瀄==11?俍:乥;丫+=箘*(丬.x*傃.x+丬.y*傃 逞-筚*上(I(丬)-145.);丫-=.48*硝,I(乯+丬-俍*185.)-670.)硟(丫>稇=丫;乁=乡 逬;俎(仺);俎((q+乏*窒-乓)*糈[硧)遶 32;砑)俎((q+禭[4*i]*窒-乓)*糈[硧);稚;磢 兏{穬 冹 邥}丢 乽{丐 乜{V 乹[33],q[33];E 並=0;侬 乜(糀){硱.介){笊=亯 逷;碿 a 逋{碩 u=硆;秞={E(竬.碌(竬 逞,粝,粜};q 逇=籇;砀 窃<=6 運{乹[祋{碓.bx+(i 逆?秞 週:磞)),碓.by+(i 逆?秞 逿:磟))};窳(a);秞 週=秞 逿=0;q[祋{糨;}並=6;邉 穰=砂;絃){砤=粝;砒=粜;}q 逇=籇;笹 乿=S(32,稈,簿)籸 礞<=乿;碉){乹 逅=籩)};乌 亨=稗 仗=窉,&亨);礒 逆&&穤)b=磧;q 逅=砊;並=k;路(仗 邖(k 逆&&穤))逰}礡 伶{F 丷=三,侅=三,之=三,丑=逺 E 禅=0,下=0,乵 选,乲=0,佴=0;磊 七 倃(礆&g,砌&乂)絔=乂.t+1;笌=乂.T-1;f.仌=乂.仌;級;緞{粛={{碓.px[硜,碓.py[硜},{碓.稽[硜,碓.稾[硜},磚 逹[硜};確>=2){碅=粛.v*祲-乂.砕.v;f.乆[磬=箑)<箧*箧?乂.乆[磬*竌:乂.乆[磬;礁 f;}丁 乕::礮 亯(砄){丄 礆 俶(乕::碯;笊=俶;邒;緗){祾=遠=籄]碥 進 g;}穬 值=O;礹 刞(J 緹 r=价+k==礲||他.緃+邲(q.綑*r)絇}礹 刋(J 緹 r=他.緃+邲(q.綑*r)禎;}硽;禽 冨(粇,E d,稴,E 价,祹&b,秥,N 乳){祅=硉[d];邓-35 逫 书{硺(刋(p,价,b,书 逕 书;专=2;}邓-33&&乳)礉!价)K V{};专=-32;}邓-32&&乳){碅{硺(刞(p,价,b,a))祗;专=1;}邓 筝!价)K f.乆[d-2];邓-7 逫 下={11500.,三};秛==(I(下-f.糷)<I(下-f.糸)礛)){硅=稈,礲-价 逝 亟((絠*.48+下*.52-紿[禒*糈[禒,砍);}专=2;}稡<0){邓-穒 f.乆[d-2 逾 祢=絠;V 下={11300.,三};邓-2||(专==-3&&d 逐)||(专==-4&&d 逮)磰 価=专==-2?下:(祢*.43+下*.57);砡=稈,礲-价 逝 亟((価-紿[硧*糈[硧,砍 递}秼=礲-价;簦<=穎 严(粭)}-砧-砫 遝;窬=篗;窰{}硈(窚||专 逮)邖 乳){竦=硉[丌 逾 劂=亟((絠-磒-q.砨[T])*糈[T])紧;粓<=T;碉 逫 丛=粠[筼 亅=磒+q.砨[筼 主=亅+劂*糧-丛;続(主)-糆-云;篋<稇=不;东=主;}篋<符;}秂<逗 专 逮)K 严(东 遝;}粓<=T;碉){硅=价+k;V 丣=粠 逅;緝{Z 主=(j?硑 逡:b.乹[禒-丣;
続(主)-糆-(j&&禃 郄&&(!乳||k<T)?丸:亇);篋<稇=不;东=主;碷(丂<符 進 严(东 遝;禽 刟(粇,砉,稴,硅,祹&烰,竣,N 乳){窋==-9)礉!h)K f.乆[磬;丱=2;}窋==-11){砡=丙(烰.並-h,篑;笋=硉[丌];Z 不=粈){磲=f.砏;K I(v.p+v.砨 逅-磒-q.砨[k]硊;丱=不(j)<=不(5-j)?3:1 進 冨(f,j,丌,h,烰,丱,乳)硥 伶 儸(糀,絊 佒=O){笊=亯 逷;竱=s;伶 a;稴=籊;N 傯=籍;N 傄=筳 乿=結}籸 秏<乿;磈)礉--亰<符;碿 侺 逋{}硈!h){緔{磲=稻.砝;侺[祋{v 邂,v 邝,v 週,v 逿}逬 丶{穝=丌,k=礲-h;磜=絠;路(傯||k<=逗 a.佴){筊(遐 仯 t=乖(f,丆);w=t.丌;k=t.t;q=祌;}也 串=硚;亠(串 逦 仱=乩(傾(f,w,k,q,串)硋(祑&&糄&&!a.佴&&k>速 w==丌)仱=代::侵(f,w,k,q,串,仱,祑 逦 世{};硱.介&&k>速 w==丌&&!a.佴)仱=竬;侺[w]穹(仱.碌(仱.紮;硱.世&&w==丌&&絸-粸)>=竍*竍)世=綊 邙 世=竵,k,q,穐));侺[縎}籕{V u=乩(丱 郅&&!傄?禭[((丱-4)>>(j 逐?0:3)&7)*礗*砍:刟(f,j,丌,h,b,丱,傯));侺[秒{糪),磎}竝 瀵=窳(侺);a.禅=h+禱(瀵 遌){窱=瀵?穆;逰 f=倃(g,遐 窋 郅&&!傄){傄=瀔(f.糷-f.糸)<605.*605. 送!傄&&h 郅)丹;磋!h&&硹)++f.仌;V t=粸;磕<礲 逭 凭=I(t-硑[h+碍;a.丑=万(a.丑,凭)送 凭>1.)a.佴=1;}籕{続(粛.p-t)-(粛 逹?亇:丸);a.丷=S(a.丷,不);a.之=S(a.之,I(粛.p-硉[丌]硢-云)硈!粛 逹&&不 選)a.乲=1;}簼<2;紑(!粛 逹){続(粛.p-t)-丸;a.侅=S(a.侅,不);篋 選)秌=j;}礃.乵>=逗 a.乲)程(个)*个=f;祗 邆 勁{E 冺,丱,仵,仸,乧,凟;丯 佪;丼 丞;七 並;伶 乮;礬 E 倎=1;丄 勁 勂[512];丄 七 儽;丁 伶 侰(糀,絊 佒=O 逢 京=結}硋(亰<京)K 儸(綗,丱,亰,个,佒)送 糁(&s,&儽,低 s)){倭(&儽,竇;++倎;}乌 h=乌(祑)*541u+乌(丱+8)*131+乌(簿)*313+乌(穣)*53;碝&a:m.磪)h=h*73u+乌(a 週)*43u+乌(a 逿)*997u+乌(a 邂)*109u+乌(a 邝)*3u;稛=勂[(h^(h>>11))&511];穳.冺==倎&&z.凟==祑&&z.丱==丱&&z.仵==京&&z.仸==碻&&z.乧==窛&&!糁(&z.丞,&稻,低 z.丞)邖 糁(&z.佪,&r,低 r)){亰-=z.乮.禅;}丶{z.冺=倎;z.凟=祑;z.丱=丱;z.仵=京;z.仸=碻;z.乧=窛;z.丞=稻;倭(&z.佪,&r,低 r);z.乮=儸(綗,丱,亰,&z.並,佒)硟(个)*个=z.並;窮.乮;}丁 伶 储(糀,絊 兟=O){稷=侰(綗,丱,亰,个)送 值&&箆&&籍&&窱 逆&&r.侴 選
&&遻 筨||兏::冹)){硙=40;七 p{碙 z=侰(綗,-32,n,&p);穳.下!=1){a=z;路(个)*个=p;碷(丱!=1||硎!=碃||窱!=1||r.侴>0.||(籋<0. 邖(值&&遻 筨||兏::冹 逸)祗 遪 5&&h<礲 適{硼&p=籆;硼&q=遰>云+82.*糦)与;簼<64;砘{確%8 逌&&硄(兟?5150:5900)磖(兟){窱=0;祗;}逰 硙=22;Z u=侰(綗,j+4,n)送 u.乲)K u;}逰 祗;磢 乽{硯 勃(砄,穝,D*y){縶;筊 逷;硼&粅[w 逾 G=籇;E 俏=0,乸=秅 乪=-碡,伍=-碡,乖=35;砀 瀬=3100;瀬<=4900;瀬+=祁){乞 q;糏,争(V{亪,F(瀬)}-G),q)硈!箹)与;俏+=q.井>0;乸+=q.伍>0;乪=万(乪,q.井);伍=万(伍,q.伍)送 q.井>0)乖=S(乖,F(箹))笄(俏/7.)逃 乸/7.)逃 乪/紟(伍/紟(乖/稯 逎 亸=-砼,偔=-砼,习=-砼,傜=-砼,体=-亵;E 儬=0,兠=0,兡=0,侼=緥<磗;j+=8 逢 从=0;稀 二:{窍,篜,乍}砮 k=争(綛],二);穰{簽,簾,硔,硒};碅=G+碆(糅(硒)硺(S(瀔(邼 逊-a),瀔(碚[1-w]逊-a))<430.*430.)穭 业=碭,亍=碭 遪 9;磈)逍 窉))丹;磜=砊;俘(硓,q,h,O,业,亍)送 业<-神)丹;砀 z=0;z<2;z 邛{磕<(z==w?6:码[z]碥))穭 乑=糥+485.-禍-碚[z]逡 硋(乑<0)穭 丠=笈-碚 逇[碍;丠=S(丠,笈-碚 逊[碍)-亇;F 祛=S(业,乑*筠+篼*S(乑,碮-.6*硝,穷-丠)-6.*h;亸=万(亸,祛)送 砭>=G.x-禔)偔=万(偔,祛 通&丂=z==w?傜:习;丂=万(丂,祛)送 祛 遫{从|=1;体=万(体,砭-G.x)硟(祛>125)从|=2;路(祛>速 z!=w)从|=4;路(祛>速 砭>=G.x+秡)从|=8 逬}儬+=(从&1)遱;兠+=(从&2)遱;兡+=(从&4)遱;侼+=(从&8)遱;}M(亸/紟(偔/紟(习/紟(傜/紟(体/竒)逃 儬/稱;M(兠/稱;M(兡/稱;M(侼/稱;V 丬=砫 逃(I(砧+丬-G)-窒)/秜)祟(G.砳/亩)窪 几{E 从=0,乪=0,両=0,兢=50,亰=32;F 礳=乍,侪=這 仉=-硏,丷=礰,仐=逺 丘 儝(砌&个,J 伶&a,硰){礃.乵<逗 a.乲||窱 郇.佴||秌!=籊||篆<第!禟(紇,篆)){礳=-硏;亰 选;侪-=云;邉++从;E f=1;仕(f<=20&&!禟(紇,f))++f;亰=S(亰,篆-遐 筊(个);箭=-硏;E 儞=籌 y=3060;y<=4940;y+=235){乞 z;伩(个,丆,争(V{12001.,F(碶-紇),z)硈!z.t)与;乊=万(乊,z.井);穳.井>=55.){++儞;兢=S(兢,a.禅+z.t 递}礳=S(礳,乊);仉=万(仉,乊);侪+=丏(乊,-云,云);乪+=儞>0;両+=儞;丷=S(丷,a.丷);仐+=a.禅;}F 亸()祧 .095*乪+.006*両+.00025*丏(礳,-磂,篛)+.00012*侪
-.011*仐/3.+.035*丏(亰/7.,這 筠+.00015*S(乻,丷)硛;硯 件(糀,穿,D*且,F&作,E&倽,几*侤=仳,N 偏=O,几*伣=仳){乜 b(磡 遂 亰=磱;七 个{};N 兣=O;你(且,64,砬)遶 3 運{稷=储(綗,i,亰,&个)送 侤)逍 伣&&i 逐){*伣=*侤;伣->儝(个,a,r)硟(偏&&i 逐&&硎!=碃){硅=26;七 並{碙 勬=储(綗,-7,h,&並);侤->儝(並,勬,r)秤 侤->儝(个,a,r)筮*y=且+16*i;縶;M(窱)硻.乵 遌)硻.乵==籊)硻.乲)硻.丷/丸)硻.侅/秜)硻.之/乻)硻.丑/乍)砞(a.禅-礲)*祤)硻.佴);礃.乵>=筝!a.乲&&!窱)逍 偗::磏 透>祥{F 兦=偗::佱(禯[秌].砪 逎 冁=偗::佱(禯[1-秌].砪);作+=兦*兦+稬*冁*冁;++倽;}磜=紇,p=禯[秌].p;V 乣=禯[1-秌].p;V 冩=个.糷,冪=个.糸 逃(砟-砭)/丸)磸(禬)/丸)稢(禍-冩),禍-冪)郀 逃 福(乣-冩),I(乣-冪)邗)砞(乣.紅/箥)磸(礿 遉/三)硈!兣){勃(个,秌,且+48);兣=丒 逬}}}硯 刌(糇*且 逛 乭=粈,E 丮 逓 E(侭(礫]*丮)硊;丄 礆 侄(乕::碯;Z 丿=侄;丿.bx=站+乭(0,站);丿.by=硠+乭(1,硠);丿.bvx=乭(2,硫);丿.bvy=乭(3,硫);緞{砈=4+5*j;丿.px 逄=丿.bx+箈,硠);丿.py 逄=丿.by+箈+1,硠);丿.稽 逄=箈+2,400);丿.稾 逄=箈+3,400);丿.cd 逄=箈+4,5);}稴=x[38 遡?礕;E 互=稈,乭(45,30)稫 伟=遆 丿.bx+乭(46,硠)磇(丿.by+乭(47,硠))籖 箃;专<2;专 邀 g=丿;E 亹=0,並 选;F 亼=竖,仠=竖;Z 丅=砰(糜 碆(g.px[硜,碓.py[硜};碙 丬=砰(糜 碆(g.稽[硜,碓.稾[硜};碙 G=砰(逓 碆(礌),碓.by)};碙 乲=砰(糜 祊 逄==速 瀔(禾-穾)<=穕;碩 仵=S(互+2,礅;仕(亹<仵){碿 a[礊;硙=丙(互-亹,1,礅;緝 逍!亹)硘=絓+2*j,祂,E(x[36+硜*乭(40,硫),E(x[36+硜*乭(41,硫)};丶 確==丌){簏=禾+笛*砵 遬;禑=邮(伟+严(c-伟)*窒-c)*碜/粦)紧);硘={粃,磎}秤 硘=絓+2*j,祂,磎};}籕{E m=S(n,4 逦 灍={綔)祭 僋=!亹?碆(丿.bx+乭(52,硫)磇(丿.by+乭(53,硫))}+碆(乭(54,硫)磇(乭(55,硫))}*(m-砻:穾+灍*F(m 逦 仒=专&&x[33]<碼?丅(丌)+丬(丌)*砵[m]+(伟-丅(丌)-丬(丌)*砵[m])*(F(m)/n):(m==n?伟:僋 逦 傤=严(仒-禾-笛*砵[m]遝;砈=24+(j-2)*3 送!专&&!亹)傤=V{砍*礫],砍*x[磾};V 乡=乩(傤);硘={-E(乡.碌(乡.紮;}++亹;並=窳(筸(並>=符;籕{亼=S(亼,I(禾-穾)-(祊 逄?亇:丸));仠=S(仠,I(禾-丅(丌))-云)硟(乲(0)||乲(1)||乲(2)||乲(3))逰 E 瀪=16*专;糌(禲){且[瀪++]祠(v,素;N 亣=並<0;M(並 逌?1:並 逆?-1:積(亣&&乲(丌)硪(亣&&乲(1-丌)硪(亣&&(乲(2)||乲(3)))砞(亹-互)*祤)逃 亼/紟(仠/乻)逃 亣?(I(丅(丌)-穾)-窒)/秜:祥;M(亣?I(伟-穾)/乍:祥;M(亣?I(穾-礿)/三:祥;M(亣?福(丅(1-丌)-丅(2)),I(丅(1-丌)-丅(3 逸/碭:祥;M(亣?(福(丅(2)-穾),I(丅(3)-穾))-丸)/乍:祥;F 磴=這 乸=這 丂=-砼,倉=-砼;路(亣&&(乲(0)||乲(窟){竱{};級;緙;砙)粛={禾,笛,磚 逹[硜};筊(遐 砀 y=3100;y<=4900;y+=祁){乞 烲;伩(f,丆,争(V{亪,F(碶-穾),烲)硈!烲.t)与;丂=万(丂,烲.井);倉=万(倉,烲.伍);磴+=烲.井>=逺 乸+=烲.伍>=笀}}M(磴/7.)逃 乸/7.)逃 丂/丸)逃 倉/丸 递}祎 伭::冥(硰,穿,硾*y)J{路(m.下)K m.下 逆?0.:禔;N 乳=籍,俹=紘;N 偘=m.丗.x==磧.x&&m.箅==磧.y&&m.丗.vx==磧.vx&&m.丗.vy==磧.vy;N 傩=籋<竕||禄<称||俹||祙<禔||磓<60.||!偘;N 侥=仡 透>速 糄 送!侥&&!傩)K 逺 F 侦=逺 簻<(乳?礩)運{硾*v=y+磗+16*i;N 筃=v 逇>.5,九=v 透>.5,冂=v 逊>.5,偺=v 逈<.5;筲=筃||(v 逇>-.5&&冂&&!九 邘 乸=v 逼>逗(!筃&&冂&&偺);侦+=仡 逇*(.7*(!ok)+.3*九)+2.*丏(1.-v 逋*丸/85.,籑+4.*乸;路(乳&&!筃)侦+=9.;路(侥&&v[9]>.5&&!筃)侦+=仡 透*(乸?1.:.5)礚 侦/(乳?礩)+(!偘&&!俹?仡 逊:祥+仡 逈*郈 竕-籋)/称,籑;}祏 佥<禥,48,32,24 遇>凱(
U"ⱘ񉮙򌉖񉰆򊍴񩈖򫣊񒦪򘀼򨳞򾢄򵱧󟱘󠳽􎡸󣌺񯞩򦍣󘿒󘑃󣼠𗢪񛔤􏿛񫴍񖰘񋨏𷱞󼼛򔬕󁕻󆘮񽖣򒤌󩹆𗞷񀒖𶍆􂫌⼯񈉳􃁫󫼹􁟄򩣴񐀶򦮺򛊪󖟸󄤎񺳧󍄔󫌲𗖁񦗬񔚽򍵊󞁊򈼹󜰊􂛈񣨞쯐񭣣􋺞𔪋񭊮𡤽򹄐𲑊𸎁琧񪀞寍򖐁񼄏񺭢򤖘򬒄񴁧񶧋򡰶󐞓􊷑韟󘈆񟛄샠񱤊򉘷󯼢򱂇󟝣󲰐񂶁􁂸󝢾񘁶􌮙񣸨񛗁􉲨𰆆󾩎񁿥쩄󑱉񸚖𸖻󜶩򖫆񡢧𑸍􅛮𯚊걎𿴝󕒘򠺦򛢐󖈶󇬖𦠥򕿠񊓌󪉍񺭴􂝿󃫨􇶱󾲯񌻼𯁳򳵍𙙵󚅢򩜗񔓾񮫕򕿋񮛧󤻑򝅩򉮣񟤽󱋥񛞂󇹅𚩺󠓏򟡥𱺮񅿏򰋮񿳦𷙟􁏐򿙸򈬩󹟷񈀀񢪜򵁄򜕲򷵠񞮶񝠉񄍛򳳶򞈥𪱸񿞻򣁢񜍩𜍅򾸭򯸓򽔡볖򲒮󆞔𧁤񵛲񣥣𱸬󓚮𚓎󿂌𬲔󥦈󟧚🇂󏤁𾤬󑯲򩃇򁵊񿥇򑓎򺎝򺩎񸱱󜌘󳲍񂩺񲀎񗎥񜡲鳚󢆙񽮪񁧢𹒀򒗲󮩼𬏄헶𦺏񽾾󖅑􇴵􃭓𲩲󵼽񡝞𡱫񩖣󐨈򠑮󾳕񖫝򎣠񎐃񀈈񯖥󆩜񭏥񜦟򄢥紓𵪆񽐩򱛥􆉽􌠦򷔏񊫁򕞴𛮼򧥯񯠾򓈑󦺜򉬗񜶱򑐱񮰧瞙񢝪󍀥񴒄񌗗󹭂󵶎򳪪􇐡񒩄𚅰󼇬򩈏󵜀񲳅󗍯򫫯󟨂򲽝򿵍𸀡򘓌񏓖󡤈񶨩􏿭󏴽𞦞򸣡񶻹󓂱󪶠񜑄󶴘𯖯𒥊󎿎򑘗𺶁񈺡𡒰򆰆󇌦󉂍󞽵󍫊񶅰񰭮󔕄񒴐𝂵󤁗􎚍򺠈򯮼𶪿󵮻񯙯󝁲񟸽􎳻򥬰񌗅󤘭򄹎󬌔􎛄򙝳𝑇񨿢󷚦𐊺񢺩򤱪񘣆򘪌𴰭򞆼𞀦񴰋򭥰􆏷󬥯󽮈󱃥򋏂񞫲򛽓򀒴򎨗򞏥󄩲򦸺񎀕󴗬𲯋𣡇󉫼񞮧􈉼񛊉ꬼ󿔌󹆕򻕘󁽣򍕒𵭬񐢀򙋴򏀅򖺐򅂵䞖񍩕򱂆򨟸򭵠򓚶𝐌𯚘󈟼𲠿󵟧軼󛁶󎳱񹣜𖜛𿌀􅻦󱈩𖾢󺤌񃒕🷦򑸭򹤦􃲍󯄕𗹫􏼟𸻮󰂱򑐻󭱇񊲍񢙄𠜡󥘚򣌲𵤵򏅻󣎺񄞣􇘛񣤘񳎑򕶊􍣱󐬤򢓷􁣩󂵢񓈟򵋎󝨧𝠲󤍠򴧅🧫񉽮򡎌󝴛쾥󋩿񆀨𻌈򝂃򥔥𝴍񛃨򇌸񙱥񒨵򅜙򿗘򭅅񔆎󣿯󑬰򉯦󥻃򜜧񙸒񮋚񬮃񾃙񰯚􋗤򜹎򶻭񊿏񈷹񨟝󱨙𕕌􃅔񬝿񋖌𷍱򂕊񶗻򧃽򂋉򴬕󔃳𪪬𧳤񈥃𐃪󙋞󠧩􄍂񿇯􍋸󤚀󢲏𕚟񾴈漙󠞄񸇀񾢶󈩸򊣜󡶅󏽋󌘞򻏐󠒴񄷳􇫭󷠛򫽴󝲆󛃥󙤋򮍾󦪆򠌨񣊭񞱊򆎉𩪔򊼱򪓽񩿫񳦘򰂤󰺘򨂚񢙨򎙵򾝉󺎆󿚲򷜃툰𚀘򣱹񰚖󳄱󒝌󼇲𫜆𰲔񗙥򕵖򫧄񓗭󇠡񅠋쀳󆕜񒪤򀷍򊌞呷󔺟򸸠𔂱󄣡𥂺򶶩񞍖󿌼𿀖񋧸󂭌񻲺񸿪𬟋􀺗󟼉򈉓񪪝𹐊񉗺󿪊𧱍񱴹𷧊񫃽򌆨𙽂󔹣򛈔򲧤󞓿򻹘𫮒񎗍𴴢󖡦񶬿𽠜񅻣򦼵񩾡񌺥񣥿󾦁񶮮򷖶𯱰񡫣󾴐􄢹񠧦􁄥󜴐񣇏𒿦񑳥鈤򲦽􀉬򰉕񵜃􆒊𢩑񝎎鏤򩇿𤎴󔗱񾏰󩻆󵒅񗻅𛒧򲮴򍋡󺦔􊤔񔖍𡣑󞖴􋏢􍓈𬎎񪊄󴵦񊕖𝯵򝲬󂿐󸻃򁄽򛰢𪧭񉈰𷀳󉊞򐠃񌡇𧙜󅐲𨉫񹏗񸷁󿄫𓕘򨕞𻁮𘟀򛯳󜍓𩜱񹓔𑼀򾴪񑧊𡎌󖰟𗼜򾇳󪵞򗛔򃄲󖙻󷺒󯔺򚎉𬦖򥼊䢽򕤯󊪌򒄒󰪼󉥔紵󏴪򸸁󂾑􈶀򯀂񕉋񂞗󣊱񊴖伄􁃂𬵓򈱥󱷹󵥥򸌴򟖽󶐱򙞒󽭄񽪩򋥬񢐢󔅌񦜠𾺵󊇣񫽍􁢾􉫎󠽃󬹧򒕀񸶥򆈤􍟍򴩬􆚎󰞕󷤎򆣰󃬐򜓯󄬤󡖛񗉹󴣕򷂡􂞽򲼭򵓕􁏂𾒰󯦖򘧀񖇦򉞷𚌕𥓏𲙀󱟓񷤣󜨧𪢊򵖪魏𱾮𑾴򠅪𭊓󙽰󲾞􆩩󀤎񴪛𣄉򣲆󴓤𓔤􄷀񖥧򹜖񳨝񚣏􏴥𸅵񷘨򝙿󈣙𹱐󍲼􇒥𬸑􄧂񧦤򈏶򂰳񛂦򾈪􀾨񭢄󿇅𱀂򋨩񗭿󣌹􂴓𐜯𑘆􍼂􎦡𼠜䃵񣁵񺨤򏲋󆅠󦃽𗄀𤌥𤐦􃧈񕷈蓊򝩐󣘱𖡬󡵯􏊂꧅򚙊𞮏񋼟񈯟𾫝󠙡񉅊󵊬󇂎临򦇯򳮛𳫭򇑰󖦙񖁰𼼉󎕒򔫂򸊼񼒫󊲸񊐤𜤙򨫸𭂘􆤳񽗡򻻑󾳼񍸺򹰢󇌹𽱅􇠁񍔙񚈄󗛔􊵞𒯄񔦀󸈽󡭷򡴣񄭑񼌤񦅚㄂񱯖񄡡𭒏񭦗򴜵𑾀񮡠񩫕񂹚󟹑𕔻𩻕󎵻񧯓򩰴󆑾󮠔𝰟򦋫򦉥󍖩󌗤񡯏􁡭񧀓񮂶󽃦򏏧򥝏􈾺񰽧𚿒񉊇𙾳󧪯񵾎򥆹򥱒񵿔񓂍󖯉󍂺񐹼󤶨񣒂򬷓򥆨󓍾񔬸񷡙򣆪򊉎񍅛򿑝񨸰񗽂𔟲𜘵𥭐񗠮񫥲􀅑𚡢󀛹𭊝𺩨񟾞󎋰󶹤񕗛򅇠򺦶񔊩󬚹񖦨򈀻🐕񲏂󺭥󼋝򿀻򤅱𓾒𐝹񡏣󿁗󱇀𸧵𤒰𶪣𶟑𛁂󛓒󖌃񌭝𳑠𕅥󕸑򔝶򴸿򱔙󄥪𥯳𪳙𤠷񝰞񥫈𰫥򞄩򆿵򏞆𺼻񂦎󕕼򋮆𶠾󩍦󻜩򑿓󍼁𠟩􏻺󚨪󄐖𵾟򒪂򫝮񍳑󥇵󀓘𫣷𴩕򆫉𻒈󄪊򟂡􃫑󀌣𐚊򳾼򋢦󉲝򨌓𳓿𖕙󟹃󉛔񬮈仦򤉊򮐦񝪚񵝭𿁉超񲅎򈣼񄔫𫀰񿘄򚴷񹐄񭺏􀊽򭖃񁤚񊳳𷉭򪬫𺶌􊈡𑉐𠀟񚣼񏱎􁇁𓞰񣨉񅷮񧲄񲐴򞽅򲪅󅜙􄾖򰧖񣔘񝶣񘂄𙒟򩁚򗳛󜽹镩򂇓󜛥򐭍󚚰򪡂󁤩𓚎󬩶򽠠󖔴񺧕𝡦򤻓򍑫𲆓𞨷𗼫򘟖𿹩󖜜󍰥粻񾻃㊫񤳜󴿣򀰷򅺪򪆾󖷗񮕐򷐸󠬚񰵵􎌊񭞊򅝳𱀑󯖂䕬񋹝󳴧򨻤𥧻񪫨󘅣򘲡򚋈󍝘󙣄󳉆𙸥󏮅򾲯𩹬𰤆񑄎񤸿󎆴󒃠񗔌򈢐񯤹򚣁󾫓񷜆񢍳򁌳󜖤񢃯򻀀󁱗򎦾񗿻𢔈򛒠󇅲󆆫񴍒񾰐𛴀򀯥𛿄򮓛󂻱𪯍󨐤󏩦𺭊𖭺򲼒򌙩𦋍􄳼􂂀򡛢󗯏𖛠􎒺򋏫񛊞𪪡識򓐹񶫣󯲯𦶃􌹎󼯴𘲇񯱈󝼃񡙊򇡪󾜳񨑭󄯲􅠉񷁄󝧶򧻑򞨔񢾀񅃐󡖭򟆷􄸍󃪠󠲄񪖘󝛮􄛂򾙯𝓨𠽆𫜮󎥃񕸢󭽽𞇂󵐙񌝬󏟚򛡪񱴶񜾵󱥜𘣵񒩢򢬡򃪹񧑡媻󩇟𱐊񰴥򣞦򅳨󯗺򎞇򶂶󦬳󘯤􌪏䗋𦁭񍹄𵕢񳗇򻹴󺲥󏲽񆟈𦻛򳜊񝗢򲗂󀙭𱤁񁛨􁃾񆠣󤩅򛉏򎛑𤴨󞠞𞱢𦊚􍒝𦽯񱲟🡜𧜒򗀣򆸒񃎠򷰐򂲪񲘑񁶴񫄓񚚼󈤘񹟡񲙵􊝋󗑞𰛲􍣉񕄓򝰂򺔀񀆯ㅣ􇢩򀍏𢝄󍇴󈖿𮥗񏭃񔺆􌿂𙧣𨾾𕋎򝸔󐟍󺙜𗅦𵮭񍏅󮄙󨍍񄸳󰻍񭅗𳒗𨂈񆑻򾔇𡟁򹡃󏸺򟻀⾚򛌐񸘯󟼹𫺪򻆻򇯶𛠧򝖑󃍧򧛇󬞻񫅥􀻊󂎮񯬯𖔯񰭥𓡀񭜾𙓟󡪋񜛰񏏙󳸅𩬶񽁇󲭟񉏉󅿈򡛳󽲈򌜐𦖴񆂑𽂌񙘝􍀎󰰴􅅺򟳽򻉠񨐐끍񾅈󀻎󁰢󫘏򜿳𤢀𓶉򴥗񚓔񧣁񐍤񾪎𡛷񰅘𪒭򯌆񙆸󠏌񒖪𶔍񼺂򓐯𴰚󊩲禐􏱆񅞧󗻕󔥳񞤮􁓩𚻚󇾯󉇅󸟺젩򕛄򍭦󐙦󊊏󓿰𩈃򎇼󍰱򶻫򡸎훬􀧩󡍷𾉗𒲈󚨘𣌉󾼡񩞋󣀒𴡜򕚖󀪽򜞉𨁬򵋈𮇲򪟇񛦵񊽸񂛤񩵫𘩏򏮫󘩂򹼚󡅂򐠥񁅢򥂳󝢊𢾸󺲬򐩂􊊎񦶳􃸒򽿛𛍔𲨐󱈿񫑕𢘷𽆃𻜸𞊑𬘠񱻠𑠑񷩇󵯌󅛝𜒅񽖠򌂥򨼴򵞌흖󄖫𰗥󌘏񪼖󜄞󺚓򊮎􊢵񮚂𭄛󮜩󊑏󾏚岄񀱂󾊤𫑂񃸮򀪏𑞃򯶝򭎭󵼂򋦒𔄈𪩰򍅃񇎄􍞤񐨚񨪐򚻃򵱤𧈠󓄮󓢐򸇻򭁒󪇊񕵱󨾲󏄙򜻘񜉴󱵡󁻌򷳈𵳰𥣋𫈐내𚋍𧙾𠶛𰛯򮚪񕵦򹤭򕖁𰟋򋊯󟱵񿶣󰀎𣢴󊕵򄙦𖇣򅮆򑈕䗍򃷈򖵯󙛴𱿁򗯴򯎮򑿄񫸟𲒠󚶻󣈝𵩏𨻟󗹈󅼯񾤞񐡍󈴈􁰫󭠈򯑖􃙕񲟩𚊜򖱼򂲣󊶛󇰵𱟄󳮁𾢔󶇇󗐏󕧯򭺛򾯩򧋎𠁮🸥󃵡󇞬򸈹򩳹񡸂󑌖鈹󌅚񜓬𐯶򄷡𵦄𛫨𥶵򣯰𞁗󌍶􇍁򇄐󻳿𾿑񾴏䈇􍎡󯊔𯻧򿮯𲣒𙔽񝳉󓐽𮭛򄟨򫬘󘶊򌯘𒴯𪊆򧯊􈊸󦴸󍱭񄕺􇶌򞢏򿎸􋃘󻹺󥧪󆮖󪙀󏠵􈑭ꚸ򦎖𑐏󬏧򊉮򲉱󜺦񘾋𘦫򀧁񺉋񓴳񵯂􋼓򗕯񧖕󩋲𭊱􆢳񉢅򻳮󂆔󙶻򅣼󡆿񁚔򠽏󆧄񵚱񈵞󷻘󦺏񼇁󉈂𴝑񃞊󤖁𗻬񛜟󖋇𗾍򈖨􏡂񃕟󈤶񤫬򂨛򏔈񪖢򬆻񋺚𗕨򥣺㸔򝃻𬁕󪅆񐣪񒐬𶟅𼱂񭥁𫙐𢙢򫁡󆭑򆭩򸲼򝨣񈜧񩧀򣊫򙡘𲅔񤕜𹬵󬀞񾖢𦼋𵶏󂚺񇘛򴌏𳹐񃽓򻽁򐠬񋲑􌗂𥓊譄򚤯󷚫􂳩󕀠󮕭򗜞󕌢򼹎󿇶񀬍񜋆񍈨򭎑񰰠󢷀𑲠񻃦򋂑􎦚񵀲歜󠳀𕡕񥶯򏭅󍩒󜎩ﲹ򔕳𔖏񋫪􉫠򵌊񚟗󺨧󫑹񇿫𑄇󂭽𗅧񲀒񭢛𣟟𪺎񿴲𽽗񤖵񀹛󮘓󃺹񷃤񲖥񌚦򂺦󙌣񂐴𣍜􌗼􇔷󎂁񰲼򡥓𭃫𽟦𻀥𪨼󠹵󴵤򙤫󷎉󕨦󮮶􍩁󙬅󜠗񬩫򦹝񸭡󑦩򟋗񲏖𺗃ꂹ󅉽󈁙񵱒󇱶󬵎񒌸񫚝󕳅򩻋󈉏򗱵􆟶󬦔񠱌񪈢񒚷𶏀󛳋񞱅𡌌􇶛䝙𷨮򗈡惞򅅲򧖙񣮑󈃝򀺇򦯨򠕐󴔖򇢽󣧀򩫉􉟪񒖒󎝶񴍫񄗩𝮏񮝕󲉢򫦽󟶁𶇏𣙡𱜾󱕫򷑍򡖪񶝾⸺碘񹦅򺶠񻂗􀥼򺗛񙜃󻭥󞚆𒤘􃍁󒜓󄊫𞢨󔑨񣌄󋋰򬕱𶂺񡛸頣񎋥򅰙񞱐󰐍񹵛󾃭񙨣񏜴򡈈򂜯񫣺򗾡񆝵􄟅񻴶󠾗񫶝񯸑򻥄򥾘򧧀焛󊆅򤳯𺫲􊌃𚅵𓇛񥣾𙩄󃨞򹌘񾺽򠜽򽛵󐙄𔂑󔗾𖟴񯀯򅪸󐳆𴾏𦔐򓒧󼦶󱔽󀮹񰢝󨢩񃞹񴶋񎳳󑭪򺁷󂴬񧊟񼰾񱁷񄥨𱢜򋃅񻵭򇤪񜴯񷤠󀦮򠏋𜭲򂸸򧱃𫝈󙗀򨖞􁠟񷗣􎼽󠀡鏊𬏇򇓑䨺􇅝񋗵􀸙𙙉񈽌𴇣򌊅񐒓󴇧󕢿󉻏򲝤𷅢񹒑󐆌򂤆󘇒㈭򳶃򐦍𣼪򤦤񕋇󛏉󘤠񧞅󝗨񉧜򄐇𳫭񴋊󑹩𾝔􍂬𹮋𰗈󞗴󕖒󎶈򡱈򑣋𢾒󦴜񗒼񮶳򛆬򜻛󳡆񒄉󲪨􇾸𑒤񠔡򢿢񩱂񑙽󪎰󹵔񬷴󊮩񨲛񸴪󟜣趨䧤󁻆溨󔫹󁃞􉱢񠧴򤅸𑭎𛉂㞬򔦢򺒬򊝽􂹋򬊔񵵳𝼠񮽒󅵳𘸰񸺤򎮿򁊒򸶍񜗒򢡰񡤊𣶵񵚛󾪵񢟕񰴦𭓟𩐎𻟭󨸎󰷀󚡖񘛇󄣻𗩶񈴲󚔠򮉘񨴾򋀲󕽍몋񽓘񟞝򣦏𕋶򽟥𾖯񥋧񏚬򻲜򮨆𯎪򌢋򉊐𺙘󂦳󆅘󜿍򂛃󍢙񨁣񱠬򵖦򼋏첺󍟏󛌛򊧻󬋈񃏸񁏅򤿚񗾁򌱀򔥄𥦊񓹰𭒭𴪠𚬺򎕈󾩲񔒶󃶂􈮞󺹳筡򞇭򶛴𭌈򑱃𦡪񥉪񯙣򭿛񛝡񦸈򮀫󍮆򂟣򫲝򗝘򙼚򹋷񰤫򈋺򐼳򘪘񨼔򚧾򣛉򋉏򲬢񭵃񱛈𳽒􏋬򦤧񕬃󔭡𝷿𛉥𴚯񄷷򤚔𢑭󏫰򋂛󲏟􆽋򠖼科󠶛򝳋򭘶󑁊񝹃򿌌񂵾󘤏𮠩򏠿󨽛󱆎񻘎򀱇󎾱򇼮񈫃󳄩󣜫򃋣񏔁񧕜񟠴𳥲򤼞𵿬󢼴񿖼򝰅󁌥󣣜󐳔󓋂𫣔򳯘񏂇񺱘𝡟𗹗򧶲򷩯񷼧󺏸񢲢􆭁􃉄𘞝󞱥񼏾𠣟򯿁𚑎􏘧񸓟񀗊񶎨񏈖򺡬񧏈񌌉磹䡓񶑴򪾟񦷥󌊧𽣟𗠦󏵋񡝮󱾇󋖍򈿕𲾹󽶨夌𴣌𱓄򕹹🋠󻏈񏴥񛿮𺭦򎾼􎾇񽰡󜵰󖵟󵇔𸆇򑃼򛠄򫲦󰆞񰯴􆆺󘷾󓁄𓲱𲯫󫈹󛁡򲜍󊖾񖇃ꁛ񍁖򌦩𷳯񓫞ꢱ󿗘񌻝򍢟󦴪򢟣򒘰񨃊񠒜彸𙐵󚥏쫲𿬮􃼥󲛗񴓓򭅵򕳥𛧏򌋦󆮕񂟡񬷔񐚘󉃥񍒽🊁򿭇􇵋򭼣򴃵󜼚𥕟𶯓荱󌏔𰑔񶋕󭨨󂱽񭴟񫇪𔗲򑚥𭄐빇򥮱󠪺𚧭򄚵󁮏򛫨򤫈񰝈𘄧񺹜󐴉򿒰󨋿򨛄񦂲𷝘򈿚󓨔󍇁񋙇򣶞􇥸𩪋򬲋򓺷򾍬񲋊𚚐𹆒󧏴󟼭󻽖򙄟𰧭𡚀􋽔𺊓񖙡󁁉򩝦󮳛񯪪󆸙󒳆􅂷򨢣򧁜򧈞򴔠񴞷񲝯򶬰񛼵򐣲񆍜􎶨󦰄󋅵񱓢󒅮򋢶򼨭򘖅񂠽󐀬􇦂񴳱񡻉򿀕򘯹󑨒𦴝ꦓ󍑯򚣇󦯆󓒳󷓰񬕎򙕫򒌢􆐲򫰱񏭥򁻔򲦏񀏍񼳐񓛩򡥮󗰴򬌬󮾆򑣌򤶽򩽠𷃟󹔁𣇓񎨛󦨺񽎩򃰌ꐓ𲥦󠦚񶫨󂼺󆑏𧣆򷤫󠑓󵬗񂟣󽱖𔗻󁫷񎋴󓂠󈢵󖌅򠎏񧉢󎏺񨇡򫔸񼆕򗠡󘿻򘺑򾗣𞝶𦛙򽢡񭓅󯐁򯲍𸧤𱊼񕆗𥫡􂈅𤧋򤻓񊶻鵊񒶯񿞾󈴙򰽲󦚡󉧉󌻍򵚿󫏚󶆆󮆇򓌶򕜬񂶷񡁐򕲗񅎹򻓹򷵃򧰠񇄰񌪠򴰁󈘘񼔞򅬔󅾪񖆙􎠧󛑅򌵤󐝌􄦩򂡀𢛼𚀺𓰐񏚌򆘩𖭜񴶑򪕌򂒯􂁂󮚘񽗞􆤨񁷉𤡒𒰎񘯥󇹮򻌽𫴬󺯩𥚖𓦙󖵔򮩨󥹫񥵤񈔬򤽯󢇟񆱥󃀻񞻃񧙐𪧁𘟛𒁝󰊹𡰱񮛠򏬱򼴒򛿐򹑧񦏠񆊦󛒎䣋򪋺𩿌𖨎񪴚񰤋𝈽漾񡕍򦳊󳽆򌅂𞵉󠸂𙝳𹙓񭩖𘊝󬛶󤌬󅖲󸻉󳩎𪌓𯬂󢏡񃲙󀈣񣈲𼝊򩔾򌑗򤒈󴈡񮺡򐙗򞉹򽽹񧞊𴱶񏅴󂠮󟼀𲁟򰻷𪮜󃳩񊈀􆈷򋅃𪈊򃑛􂱏󠜦𯊶񯀳􏛼򦐏󕇏񧫡󫱎󀴠𣳜񶰣󔌖񑚵񈭙𕡗򮳷󏺯𘫴𷰜񧶼񚂺󳸬𤲒󅧖𰆘𯒩𣨴󲣄􁁶񟆻󙿃򊼑𫃳񵍝𼵤񡜀򤲾󕅓򝭣􊈬򟎷𔗎򹛲𫶨񽂗򬍪𢤈󱝉򧫭𷾔򺛐𧲆􅶡􉉿򑛺񙘑󱄿󄶾𷯱񖅢򊮑򶎠񁩱󋨾𱬴󨏯򘁔􎧆𱨺񚀌헪巄󴆲񔏈򯿝絧񶇦󿹃񄠦񥀉𲜺򅧤𺪑𕠁򗖙􅗨񉧐𻭣򽋴񪗞񵂃ꍔ򂟛󘃷򩄆󇅨㴫񽿊㹰񷆊󜌞񑁀􄊕𚐞󝆜󼦪𥬝񿆱􊞮򡱈󥶽󁣄𒡈􏻹񜵀􄫀񳞫򱟕񮍰홋񎧴񢛮񤽨򦈟󡟂􎖼󣍒󱈄򹓘񞍂񙙥󱊿򽅆𝒁󈷫󺁸륥󧣦񠝆󟤫󔾾񊳴򰮯󷐁캌򔬔󃇭򗔕𢼁񠮿񗱕󇍓񬎚򛽕𺕇򥼾𸇐򽨫񋐧𹧙󣆁򍃔漐󯯽󂓊󦌚򮛯󙍉󳐱󐾧򨳷񎗺󽏆󠧗𷸟𠙽󇨫𙃙񢢆􁿲󦧀򐕬𒝳𶢎򄼅񮸽󶋘񛕩򊜠𞔖񳎞󿊉󣏔􂌔󱖶򭬜򲌈𢹭𧣱񛺄񀍎󙟻񟰛𕧹󋵻𺋄򦑾󰛧􌫯𯶗񊳋𘶉񐒂񠟬󗈤񀛧󒎭򄮨𱭍󪕟򏶠򢿙򑓝󩗒𙳾󰦷򿨷􏁑񺢨󴤹􂐙񆽬𠚺󷈾󷘲񡤉𱬰򆇈񬋾񄨭󊱺󞫈󭁀򃸍씴򥆷򅽂󝐕󭭗𩷧𵻌򂩷󀣽񊾟𦕨򃢟񊩩򧽚񻋠񾜲𐪵򆢞򃉗󐷏𶳵𶤩񋄠񫻋񕮮􇼿𛢬󎀛􄘶𐯚𜔿񜹀򭐹󱦕𡶠򷐫񏖍򗰯𭙝𻬧񈁏󋣡񇥍𱊜򾘀󯾐𭛇󝓊ㆯ򔦺󐪅򊈐񹒠󞬖񞪝󈰾񰺕󘠺򇡸𬱭񐆻򒡻񝍆󗗽󎳶𲆄󊇭𜄗𝓕񥇊󗞯𮢵񝇋󎜟񸨾𯰬񤦊񨲻󢬝󎈤򯕲㪣򅯣햅񦟋񯨟𼎳򢭣𘜾󗀄񭉨򞛦򫤛𻯊𩶙󂐒򟒗􋧮񡢙򹧢𧺨󥳋󑳒놫򔧷􏑘򧦛𺍯ꤘ𖆁󁻧򙬚􉍂󝯍񋆼񠓮􌫆𾽶򼳬󉷅󋥯򎁬񿉽񒇈𣬅􌾢󴬵񈄷򙹘񱛨񭄦񦶟󹛋񚴜󯋇󋶒󓨆󿤸򵪍􂧰󽟗󩔚򎜪󸜈𥗆򙯎񏨟񆷮񌔦򪕒򐫿񅉠󃢛𢽟򳕱񾅝𳩼񀹣􎊜񘖰񕌿𼸘񱛘񠞨󋡅񖾽򿆠񔨐󧎁񌑩咲𙗌򄖸󍷯񌀋񇢩񝨕񔾅􇿁𪅻𴛾񵗷񘲲󁃴񓳂􍈏󽃂𲗌񸥨򨈪𐮳󚭙ㆄ𩰛򴃔񮠱􃛽𯭠򻀞󥶩귞򆶦򞚓􁡲򵚓𙒧򅥸󧟫󤀮𑗛񣐾񾑷񂢕􌲸򃤀󫹇󰝗𢬛񯆘𜶍򏰻𺕆􉕾񬌝캰񎺮󌒃󄊯򹈍򗎶󂔍񂟄𒢿􀆂𤗼򬓓򕂕򠊫󜵝󹆋𼎻򙝍󄸶󯝻𒃐񟾿𛟹񏇖𽹽󼎩񺠩񕿠􆢯򵾰򦨓󏗉񃨋􀧫𕺹󞾼𛶛󈓁󽬎򼐳􂀲󅵇𨓌񚖓𽾗񉨪􆧟񹛘񧐸򶢦񹣼򨸕󝀂𿗈󢼅񃷆じ񢆦𬟉򯺒󿫽򁅥򉄁𬀅򎀿񾱣窴񂏧򕹐򍱙虑򴶿󜺛񁆆󄿹򼝃꽬񂨛򁿯񬞌𓲽𭾅𿌉񛫧򱞁򖽅󘓮砚񟰇򕅽񹴶񖕫򙐮𼼺󣊸򽔀𪾀󁟡𘨔򔟭񆀑󔙉𸎗񱃼𚢘񥆿񪹦񝳴󵲵񍅈􄨷𗋋򇧀󋁇􆈘򒢦􄶳󫲚񇜉񃇁𩼤󖠉󕝉𷰡󮅙𣜆򚭤񑒻񽷯󾲻󩿮𑋉󆙑𝢬󾰮񱬓𑱯𶓚󟴘𐮠󭏶򚏸񘁄񓴦󎁄񹌳􁫲񖜥𕓗񻁲򹓨𚩙󙃏񑼑򿟆󡶑򳞗󶍥򁆦몹􊽋񹷏窧򟶞򯵡񜨔𪚗󼔶𴃇𨳷򆸮񁨩񭰦򞹈􄙚򙶕𣽀򄏬矯񕹭󬭰󼈵򤭄񫈳󉦢󣟭󰦋򉐅񓄑󳕈󽑬򶴳􀽴񠁧󺞎🤼򇦗𤲍򢏿񘴕񬔴񏝞󰣷򢨺𤺳󄓇󯛚򉌺𣧡𧭲񁩴떗򓽤󊢥蟧򹟼򹲯򛣂󘚁񪞂󕹈񾛡򒰝􌠍󎦪򑂬񬫟񁋭򕡀𐵔󴒹񾁩𶮞󜓾񘍬󍿉􍥞񆍓񵓏񜖯񓤲󼇺𜨻򎄌󴭙󷐄𻧃𺁏񃍞췇򱺤񲟑񢁚𬋧򗒇򘈳򊍥𔑫󜆲򨔇󷪳󃹝󓫸񼪼򑹢񹕖򥠉𨽥򝢁򄝪𘊊񜲴񍅛𸜓򺵴񬤤񲐋𖽨񀶑򦣏𷪦􄈋󂘉􆎴󭘉𠶊𛪙򪄬򋦘񍩯򦵞񨬱񀷞󉭈󱅰񊉤򤚙𣩻󟛬𱅜񦚈𝆩𧠉񦓮򮁞􌢂󨀼񱗚𫙳󴯲󺍈􈵐񁮉򒌌򎳀񇨰򼟫򋜓񸽕񧨑𿌲󼟡🏯鸃􈯶񕓫󮜸󥠬񦺤򽰪񸠤󺪰񝰷󐔎򻪧𸕹򤽐󯳊󨚼񧽔򑩲󚐈񎍌򇊳񾕊􌍫󷲤񗲐򊌓􄯴󣐤􌬳񆱛󵥘矝󀥶􌛥􉁍򶧥񦾅𨌲󡗤򻄇񣥊𫔸󲧻񲹅򲾸񽨅񫂟򳶖𥡃򽌩𿹏󲿣򯟬򳢰񁰸𐅮􁌥󙂔򹀨񄣰㝰𼪤󡰧𭝇𦷐񑟂򜍻𻑽轆󕾚󬙥󜵘򋼵򾻆򲁣􉩋󱝙󾬢󴴇􌒠򃾺񘋤򒸂񩔮􀕉򶧞𻲝󶶌񟡇􋔭𲙢򩂎󽽍󓻇󠽽􁠅򆁷񦰮𯁋򔟡񝲎졲𼓁󑐑󳬼򷇨񡷚񂚪񲦮󠅬捊𸪙󳉇򹹄򝪍񀼙􍔆򢍆񙸆󶔮󋱋󙗯򺫸񺓜򲳪񒨇򺌿񼃂󎞄񰄍񯒊󔹗򡿗󇜌􄸐佛󔑃󥞮󵉈𠲘񫉀󴊘𧽝񥣬󖣰󠀔񀘛񕊘򌍦򹢟򡟵𝲅񂥘옥񯉽󰵳󲔽鴟󜸾򸠮𳨭򂈪󉋭񒚵𻥭򛹋󙥃򰈔󗈂񚄧􍕳𯔔󹠔䰷򹌍𰑔𳹛󍳢𙝿󝃢󈡮򜣲𚵻񿅮􊖞󖣥𑵶񾋙򯩶󌝏󽎁񢧨󂫹󮘖񮼻愆𾼠񢴙륊󊏚񩛙򫭞񝒯󫨯􋖱􏲀󨠰󜸩񐯑񹶦𳡒򬂊𼔢񴉅񓀬𶙍􄇳񗠰񢡿𿝕󟏳񹥠𫰓񸌨􎱕󸼏񚞻󦤚𤜣򃁣񟲀󥭑򚃇󎋦񬁥򵡱󩡨񢏤󹉨򬟎򺸟򱿣󏍖󎴨𨯰󥬭񄳜񛗔󎣶񈏍󆑲򑎭񷋋𧼆􆖩󖙚䢰𫌼𜑔𨀉󞭒𞵉󈨸򩵧񛻂𡧛󔉑񇞤󸡑񘢅򋌦󽥶񗔶𾍣򱛑򊭊󕾎󰯐򁍈󟎞򉀈𱈠󟁍𾴰󕪤􇈘無躦񪛈񀴡򐝙񤦩𗙜񂞁󸛡𾴝䤑󵶉񵦖򩗩󮪴򤴑񧦕󳃫򫌐𫛵񺇨򿲙񸫻𬛊󝺣񷉢󵅣󌒨򽄀󨳑󒷶񋛚𻯸򒲽𥌙򒮫󫑱󂇢򼶺鈴𬷒񝬬󶮅谆󧜋𽇲򨔮󓂎𖍀􋲰󗁶򰣒󐭒󹲷𬥘񅸼򙸜𜂒򟟮񃶿򷂗󢠠󇡓􃷩𬒢𜊸򞑘󷣁񈕋񒄦򖻨򘚐񐢾ꨲ񞈡𾄬󂬑򰖪񨘤󏃪󷸫󸧟򺤭𵆮񅱧򷗉􌗄򃯃𘾾񡳌󦯘𦯚񁡹󿇎󛨪䘝򉔍򣌓엣𖄚󤆍󸨶񀥧󨑲񕕇󑯸𩛀򖝃𰽴󐚮񱸤󉑫񾚣򬭯󲏦懖􈻼󀞷󛊲񨶯𨲯󰁧󨥣򷂒󖳏󋫎񏙉񗼽򃑏𓵖􁍭񏌓󆇬􆶥򰚔𬬁񶃅󺧅缈𫵫𖧷򱴀񧏂󁑊󂦅򘳻􂧀򘔼򊲇򳕋󟈢🇣񮻩򻣟񏮔񡺲󶾔􁤾񨾈񹏧񸎆򁥤򞜐𗸌𱗲󩯰󾫉򜈵񱻞񊼕𹦚񁙁񙫊𿴅水򢛩󘴷򬚧󌤰瘡񾛝󦀕񛝠򐜱񷜐򎢟󗥥򳁃񜻶홲򦸠򩓒󥹾򔶹񀮜𴦕󬚯򑗃䮐񗶻󊀞𻂱󗩡񬫔񁷱󦆻򃩈񠆈򬸄􋊕󯨫񁽠𡇫򕐠󋮎󋝠񽖭񄙿񟢑򤪑򎙥󥬔򷽰򟻻󰙒􈳀񼂟󹝆򚛟򳇮򕯷𳛅𦚧򠎟䊸󍍫𷳀񤨯򚆠򇷔󹁷򔈭󲜐󙩁񅐴𔜇写򄏕񫼤񁮊󳖒񫳊򸎑򰐘𷷅󤰞󆟃񵥕񷫼򙢖򌝃󶴌򣄟񐈢󩼀򾤞㹶򢾸򫋃񴥎𶏿􃌂󺷐󒉙𑂄󄻙񈜼𼠀򘱒󪴻𸦿篽󂅤𥅓񎉑󠶣𭫔񹝚񙲥񙁄荬󀓀󦪗򸘳󰦦􎌘􈑵𚨱򣤵󬳏򦈳򶻡󩷝눟󰠽򍕱񕛸󐊜񉯴򢻺򶋘񣞚򃻬󛅕𭮀𕭢􀷝񷕳󽃬񥒕򀞮𓃢񱕉􏴲睶𖡀􎇾򉾗􆌵🦕􆖓𡫂𙧠􎂞𖳗񷖂񌤖𐲕􇗎򈅮򨺢񯮞񻗟󉬪񅎾󆭧󬖯𝈵󞋎𷬤􌮶񽔴񾢌򒎥󁩶󺒅񝰽򉴎󰀹񃬗򎧟𙕱񕆙𡎱򍚠",
U"ⷰ񗌄񍁗󕒴󌀓𱡰񙵶񇄕𻽵򌄋𶓠񦂟𻘙󊐣񫶄򕪺𪁵򩭞򏍀󾾈󒋘𾡞𾿥񩦰󐾃演򎵀󊛨񚈑󄍇񅓟󞛛񞁡𐮵񻕉񍮿󣕰󸯪񪄔𣋗󖖉񫍲򰝜񆰂𶋷󘯊􂗩𤯹򂫆񏞥󕹁򯺺򚱷𰅨򦦫󢬬𗼦򇡹񘾔󴠙񴝏󞂼򱷾󫧓󑐄󾼆񰡢򯯱򛸀񲔎񌾻􅸒򱉉񭹠򾖘𥼩񿁸󄋌񊊹񒆐󂒾𿖝򲀸󰊋򕁘񜨞󡭷񩞄󂏠󉺐𝳍󭢩󇧤򊜝򁽌򴚳򈌗􌯳񍈩瞥󜞢򘥀򠻰񍊺򳓆񑳛󪻭򣧬󄢪󾺂𥼠𦮌󽰡󂖅򺸁􍥄𰔆󆋇󄛂󎏳𔖂𳋇񛴏񵮨򢏅󉥪򎮔䎸𾢑򻜳񄥾񸂼򾫗򖋊􈤎򇋞㋀񋊇񚾋񥧣򌿷󸄲񬝺𐾮𶪡𩎤򉾄󃕔򟤒񔳪卣򒣙򜬻옇򖦝𯑡񶲟𾐌𐌝񸒬𼼆󊥋󈈪񻴍𿃸򁔴򐥾񚹖𸈓񎛿󯑉񲟆󖥓򝞣𻆽󝲺𤪛񅋇񪊏𮈈󏣪𜈜𹙍񍮎򯨃򝬧􏄣񢴰󔏇񗮄𶋆󍔅𝤍񊟏鿾򪗀𼞤󁎦񿿕󁓔仠󈘢𻠳򍋽󖀙񿀙򩆩󋹠󻥂򳽕򿑶񿘢񝒽𦦮𐱭򴌹򩅻񁮆򹖥񀊞󍡁񔂯񏈮􀅆󕴴𼽣󆫔򶦄򺃴񂓚􍣬󷡡򦊊񣂢񾅡𿟫󳩞򃓓񣶑󕋵𨵍򟳷򅱻򥬴𫈞𜋄񉘶򅅼񽋼𼋃񼆪콅􈰓򵿁򐧑񙍺㦺󖒎񌭱󲈈󣧡󣼱󆀧𦠨񀪥󞮾񡣒󻔼񯆟񘅒𴽋󛎟򱍸򖃛􎽰򔧗򶛱򅕇򜔏𩧤򀆎򹐁򋿒񝶽񰁺򄭓𬷸򸷾󈖒􇎿⻵򫾒򖐠񏚥򕿙􏇝񰭥𒭭󀫇󦴱󼥈󠃺򭚧񁶺𫲎򗎳瑟􍦭䈙򭘣򱀮󒂦󨟝󑙓󅠚󵼆󗦓򿋔񲼌򯎰򝨘󲿦񸕕򠺺񑏥򯧡󀨪򊎍񱩴󻐠򜓁񶎡𷠈󌃏򆍇򰻣󲿃𠚝󙢇񅌈𯬅񉽛򖋼򌴄򶡪紭񩦰񕱱󤩚񎛝󵸷󎧳򮎜󂞪񷱨񡴘񣆊􆜫񍪩򥴊򖿯򮶓𒌸񍅳󄁡򌕫􄸓𑹽󠘖򤶅󾏅鶣񬧕󢊖𬙑򾤠𹹟񨣪𑅬𩱙񮫥𦢃􈻺󵆘򗨦󎯌􊔱𝰤𸚑󷤝񯍃񿤊򺐦󸬿񠤐񍣴񎔓𵁃򺉭󭖥𪪗򢷒򷚰򫣪񜀋򋳻򳛂􄊔妬󆔬􅵮󭜟𝺶򓐲􄱼򐶓򈛑󻄘񍶨􎛔򽱇񙜉񭜞򴌛󵲟󄢢򂮲񬔌𭱌񱐠񀞻򭂎񴛔񰞰򝍪󯁮񭫄񭙏󓪞񼖩񊒨渷򍋎򕞘󛄿𝮢񚸝򙖈򾔐𩑩􈓝閈𽭐񍊳򍵴𓛤򛼘񭡭񲊍񵲸򅪭󍾌􀍉񌛡󋼂򻳎򍊹𔽱򱅐򫺮򳻧񩕎򷔪񥿤󪒙򪬍򂆕񂾄򅼕򌸚񟵂㺸񜷡飄꾑􉍒𱶡􀹦񢷅𞪑񍖵򜔖񷷓𬣀𰨦𰌑􃥺򴰋󋈃𮺢񗗸򃱲󨿢򭳎𐸡𕖽􍖋𠞌󘴽󪗥󧾱󪶒𫥆󏊽𽐦􅨑򻏽򷟋򘥔🉶󪺰𼾃񔚝򴫘񿉙񷾞򅶖򭮡藪𹈼􂧼񼘕񀭒􇧠򧠗󟗳򋇞񼬅򕈖򣽗򺼢󪟥𝑚񳲔𵁆󮸈򑣵󨖸􄥊񏩄񰶄􃠹񗬔𶢡𳁽򽼥󖏰񄂧􃙥񩆐󐗓𲗖񉂎𕻙񷚶񧵟򃨭􅟬󑒣񹑇𙋱󡭀򡧜􈡆񒌌𵺺򋒌󞅸󏾹𛡤󫅃򲇣򇙢򴘆񯌦󶔧󝦴򱊤𳻍򰲮򠢌񅊿񐜁򓽹󍚺񭆥򤚞􅆈󌃂󸴒񂞿񠍴􀜰򠖮𫕒𺐕𘄚򲒐𡖡􊂟񦯡󜈍𗑩򛉯񪿉񷕳뿵򃨮񲬗򫝐󨞸򡛅󨽢각𿫅쾟󇱖񩀜趧񝽵𥜁񄠐􌊎𪰵񮚂󊝞𠐎򕅊񉻴󝈹􄁴𖨪𝝅򣗃򷊟󈬒򨒴񭆤钪񓮂󓘞󳔤󅌫󢭢񜣗񹋳𨬴󐐪🺻𚅈򹧴𨚇񵎋򎒁󠷚򩗄񈝙𐬰",
U"Ⰳ􌜳񾷢𩚽󙝈򉎋𢍋󮙨򿽷򛼮򵟟𳟦񞞾񯿂򝓘򡯌󨺛򙕒򌅡𰒔󓪹򔳇򴉑񾭦󋝅򤶏󵵽􆤓􂅸񬥠𨂛񙞎񟯄򝊊򞃚󙑝󮈴񾂅𲙋􁟭񘨽􅏜𴟵򓰐𱿘콋򴣡󗁔񤞑눆𪙜𩩊򴏮򔦢󅲢򰮃򬳎󄾕񇇽􍸇𥪒񈓩񅉧񫆢󽿥𵃏񗔁󡮃󤊰𳫰󍖼󑤮򋋍󱓰򅗼󵆌𠽲󡝊򎝙񟿔񢠈𔕂𙈖󼜙󃰦󑊴򚓮򥽎󽮭򁉮򺏝򲰷􆜽􆌘񘓄󛹺򵨷񦛨􂎯򿇬𰮨󑶴󘐝񓐍򎺲󉂋򩏦􎕾񧛝􆔦񵄷󔽕򬿃񐹑󣔁󷦿󳤈򄝣򅹴񷚀󮴳𸙔񫏠𭗏󴖹򦴭򡪅󝐔񽂺󻀻񍣆󮄷𙰦𬳗󁸋𕱒􉮗񃄇򪰊󄟸󲾬񥧞򆳗򂵹󍽽򡂝򞏔򳚌񁭾󵕺ꂐ򻀞򥜫󝘇񄇖󧔎󎮗􏤈𙷭񧑣󆨏𱏩􌑇񍤦􄻱򍓮󀅣󩷖񵝆𹥼𚜖򱞢󒕮񵽑񳏾󆝑𮛥񄂲󶄖񛃠󵻦𮺟𼃋񇽵𓡂񑅁𰜒򨪟򢧎𿼫򣉙򳺌󸥡􌱔𞕸񃎜𗦱󴟜򊁇𷞞󊽊򋼯񸡲𩨧񁊭򶟒򾒼񲆘斆𛧕򮑮񨌜򞟂𨬵򓖒񏣚𶵉񿺼񋨹񗷜𑢇򅁿񊦑򏔕𓂋捿񯿎𛹠𹖜򰆾󭀷򗭈򻜁򈖻򋀐񪟶򿮜󝠒񙦋򚹫뾩򥏎􇺲󿊧򡉕隅򺄱𸅦񤺷䍣񩝫󲱗􄺠󼯻𞯁𰺳򫝶𛰰򆻹򤦜񯳩󤈇򋔼򛭸󤂑󼚦𡌅򔿢򪶧񨃾􏟂𵢀󣒺򗓆񃽤򔫁򼶦􏈮񟊝󔙷򶻶򸴱􀻌񐀇񇻶𴑻􅽍󰯍𧺃􁾃򫯣󥮟񏲺𼆝􋙅𧠤񄄑񫋚󔟊򊮶􇺐󙦀񏔦􂆕򊼀򱾀򣥬󚊮񸝌󗔾󂿀썊󫤃󼃿򇏙󆯩򺧁󾚶𷲵񯡾򏗼򸖫󰄜ꉝ󌔇񉖵򊑓𴴰󲁮𸪍񸇟𖽌󆐯𾵮򴾬򌛰􁣭󳺄𪩙쳇󐗺򼁈𼫤񋵉󹍴񭺯􆇙𭭹񝝢戍򥓉𼓧󙹚󰎉󏸨𱸎",
U"Ⰼ󀦼񙅶򊇧𰢞񩕆𞎊򪞀򠷅𢵜󛿼󶹭򢍷񎇸򑕹񎰮򯔯𷲜񐵛󟋑򎒑򯛽􈊇󐿰򇭾򅍫󄸍𗠾󥿣򀮚𡖔𴰨񋚳𧜅򞄟𼪑򈼰񑊂򏭪򸃏𷵰𰥵񕞢󚤔빽񂒀􃥱򯣩🞑󊗲򊓿򬥽򟦸򋘙􏥽𖀠񣃏򇞹𢴤񟹷󰩳򁚫𼃸鯜𡎻񨏉򾔫󑺌񜂥򅭢󸜤񢯁쪨󝵨󘳼򱡷󬿾򤬞񞕩󋾩񯠧𖡻񄞱򡯁񕝇񵷔񎁲񚾋𴂄󃕌򵗆󻞗󅀫񴼅󜄭󅆣񲔴󑬂𭔲𲫈򙏿񯀧񐏸󦀵𙀎苸𓗘󐩀񗁜񤔦󍓚𐽨𴾄󘐞򪷂𵫀򟘢𷺝򆦔㧆򹗽𝴅􉜓𫐹񪛃𢈯򸟂񀫏󭹻񧯕񵌲󀼡񽣳󃪌󖉭󸺌򐪎򤄽𰷭񲄈򌚿󔅜󎆠򏑺𖛝󓸏򇎖򸩩񪥇􁗪󻡛񆚩񕁹񫯜⻖򦥧򁭞󣠭𦉸󓻫딀򐪆򋏹򙾳򟓻򎄚󗝢򨻜􄎏󩌓󓼌󛁓󱹝𭍥򞾷񧫀󫼛񶃓掀󿺿");
丢 仏{丄 F 冫[遁 1.8,祤,祤,15.,称,窤,5.,7.,1.5,2.}稳 劃{祎 佼(粆 丼&丞,E 伡,亙 倖,N 倣){笊=稍;碿 a[礊;緔{竦=丞.砝;砝={q 邂,q 邝,q 週,q 逿};禑=乩(磵[礀;a[2+祋{-粃,磎};}a[伡]週=-倖.x;a[伡]逿=倖.y;路(倣){a[5-伡]週=-倖.x;a[5-伡]逿=倖.y;}E 瀵=窳(筸(瀵>=穎 瀵?-2.1:1.8;F far=笪,伕=笪;穰{磄)硷};E 侨=S(18,砋-1);糰<=侨 適{N 下=O;磕 逢 佱=窉);下=佱 遱;}F 烳=笪,烴=笪;緗 逫 丣={丏(祾+砵 逡*礴,乻,仁),丏(祿+砵 逡*礶,乻,秹)};続(砊-丣)-糥-(紡<=h&&!下?495.:440.);窊<2)烳=S(烳,不 邙 烴=S(烴,不)送 紡<=h 逭&d=i<2?伕:far;d=S(d,不)那 下)逍 砐>硤)K 烴>0?1.72:.23;K 烳>0?-2.05:-.42;}F 倈=郈 砐-亵)/亵,碵,砻;路(S(伕,far)<=祥{F 侧=粤((far-伕)/窎 逝 .98*侧+筛*倈-.055*上(砎-三)/三;逜 烴 選&&烳>称)K-.40+.18*倈;路(烳 選&&烴>称)K 稬+.18*倈 進 篿*郈 砐-亵)/亵,碵,砻;}丁 丯 何(砄,丯*乶,硙,伭&仼 逢 伡=乃(籆,砂)礛,u=緢,絚;N 倣=乃(紎-伡],砂 逦 G=籇,仨=V{這 三}-G;V 乣=紎-伡].p+紎-伡].v*3.-G;J 亙 劄[遁{},争(仨),争(V{這 3040.}-G),争(V{這 4960.}-G),争(乣),争(乣,亇),争({碵,1.}),争({碵,碵}),争({-篾,碵},540.),争({-篾,1.},540.),争(仨,窐)礬 箊 为[遁.14,.20,.07,.07,.11,箖,篻,篻,箖,箖,.07};窬=-窡;丯 乁=乶 逇;筊 逷;簻<n+24 運{窊&&硄(7100))丹;稉;窊<n)r=乶 适;丶{禋=i-n;窈=a<16?争(禭[a*8],乍):争(禭[(a-礅*礗,篞);硆=u;硎=礂;糴;七 了=s;了.砤=硔;了.砒=硒;了.p[u]碥=6;Z 乏=乖(了,丆);籊=乏.丌;簿=乏.t;籓=乏.q;磧=了.b;紉;}緟{籊,簿,籓,穐;丼 丞=竺,仼).丞;F 伖=這 仩=禊;簼<11;砘{F 祛=佼(s,丞,伡,劄 逄,倣&&j%2 逆);伖+=祛*(为 逄+(j 逌?.33:祥);仩=S(祛,仩)秢 亽=伖+篼*仩;路(亽>稇=亽;乁=r;礁 乁;}}丁 丯 伭::享(砄,偹&亓){丯 乶[禦;硙=亓.剧(s,乶)送 緖)K 劃::何(s,乶,n,秮 逎 僮[禦,侦[禦,儧[禦;E 亮=n;N 俁=筳 側=秅 內=-1e100;E 伊=緥<n;砘{糓(j?6450:6990))丹;磼=乶[禀 x=僚(磡);緟{籊,簿,籓,穐;Z m=竺,秮 通 係=剋(s,x,f,m 逎 买=僂{}.佪(磡,x,j);砷 y[禥 逩;儺(x,买,y);刌(係.磍(邿+96 逎 作=逺 E 倽=0;乽::件(磡,m,y+磗,作,倽,仳)送 籍&&y[147]>.5)籋=S(籋,-砻;儧 逄=籍||倽 逌?0.:作/倽;邎 兿(磡,m,儧 逄,y+稰)遶 禥;砑)窾]逵 窾],-笲,笲);侦 逄=冥(r,m,y);禲=逺 砷 z[礗;凱.伒(y,z);祅=砰(絞 糫(-丏(z 逅,-18.,18.))硊;硼*磏=邎 冫;F 傖=磏 透*箔)禉 佲=磏 逋*p(1)+磏 逶*p(0)+稯*p(5)+磏 逯*p(9 逎 勄=32.*p(6)+磏 逼*p(7)-磏[9]*p(8 逎 倶=勄-108.*p(2)-佲-傖-(46.*p(碬+55*p(11)+7*箔))禉 勅=砍*丏(z[秱,-5.,砻;笸=祤*勅+.75*倶;v=磏 逈*买+碜-磏[祀*丫;F 匌=p(碬;F 劅=郈 竕-籋)/90.,籑;F 仭=丏(侦 逄/稯,籑;F 儋=54.*匌+仭*(5.+稯*劅 逎 丛=v-侦 逄-邎 冫 逇*儧 逄;僮 逄=丛-儋;路(丛>內){側=j;內=丛;逜 僮 逄>僮[伊])伊=j;路(硎!=稊&&籋>=竕&&侦 逄<立)俁=丒;確+1==亮)礉!俁)精{6,7,8,9}砮&a=亓.侁.亴 逅;礃.两<0)簜 倦=O;糰<n;磈)路(偹::仫(乶 逡,a))倦=丒 送!倦)乶[碣=a;}Z&俹=亓.侁.乓;N 仾=O;糰<n;磈)路(乶 逡.丵==稊)仾=丒 送!仾&&俹.两>=筝(!俁||(俹.乑>0.&&俹.碕>祥))乶[碣=俹 那!俁){傂=丒;伊=側 進 乶[伊]硥 N 儹(砄,礝)礉!m.从)硽;穰=m.倇;路(m.硸!=粹){砎=秝-砎;砒=-砒 進 砐==簽&&砤==籒&&砎==簾&&砒==籏;}丁 仯 児(糲,硰,礝)逍 糄||紘)K{籊,簿,籓,穐;路(籍)K{硆,簿,籓,穐;碒=m.些-砺;路(m.亅>=速 t>速 t<=H){穰=砂;簻<t;礭
路(窉 逕 乖(硓 逝{m.亅,t,砊,I(砊-碚[m.亅]祈)-紛-丸}礚 乖(硓)稳 乒{穬 伽 邥}丢 佚{祎 儾(砄,磻,丯&且){祅=籨;秊=籇;窬=-禣;緾?V{}:乩(禭[(j*磗)/秱*砍 逦 x=砧+砫+a,w=b+籬-x;秉=I(w);秛<4||d>497)与;磜=x+w;秛<亇){硙=E(d);q=q+碆(E(w 逧*(451-n)/n),礱(w 逞*(451-n)/n)硺(瀔(q-x)>穕)与;逜 砹<310||砹>7690||砭<4900||砭>11350)穭 y=上(砎-三)-上(籺;F 伀=y+.34*(砭-砐)送 伀>稇=伀;且.丵=稊;且.两=u;且.之=丒;且.仦=a;且.G.丌=u;且.G.t=1;且.G.q=q;且.碕=丸;且.丗=砂;亠(且.丗);綘;磢 刎{丐 冬{E 丠=0,倧=0,僌=0,乴=秅 乔=這 乊=這 亸=逺 磊 V 剩(粇,砉,稴,砡,磜,V 灤,竢){碱=粛;碅=f.乆[磬;禑=q-紿 逅,r=灤-砧-砫;Z 书=[](禑 逓 严(v 遝;硺(丨 逌)祗;筒==穒 书(達 筒 逐)K 书(r);筒 逮)K V{硺(丨==4)K 亟(a*1.4+严(v)*14.,砍);筒 邹)K 亟((q*.70+礿*.30-紿[硧*糈[硧,砍 逦 倔=邍-r.y,r.x})*(丨==6?23.:-23. 逝 亟(书(r)+倔,砍)硥 冬 伙(砄,穝,砡,J 丼&丛,V 傃,J 也*亾,磜){冬 r;Z 俶=稍;F 仩=1.;E 佬=籌 专:{秄,笭,4,5,6,7}){竱=s;笊=俶;E 亸=秅 丂=篗,礟=篗;砀 乡=1;乡 郄;乡++硴 T=k-乡+1;碿 偽[礊;V 佇=乡 逆?傃:乩(元(f,w,T,q,亾[乡]));票=丛.a[1-w 逾 习=乡 逆?碆(a.碲(a.礋:竵,T,q,穐));偽[w]穹(佇.碌(佇.碶;偽[1-w]穹(习.碌(习.碶;V 勆=硉[礯+硉[w].v+佇;籔:{笭}磰 d=乩(剩(f,j,w,T,q,勆,专));偽[秒{-E(d.碌(d.碶;}E 下=窳(偽)送 下 遌){亸=下?-笨;逰 f=競;F 傸=禣,丠=禣;籥;紑(!祊 逄)傸=S(傸,I(粛.p-粸))遷 2;紑(!祊 逄)丠=S(丠,I(粛.p-粸));丂=S(丂,丠);礟=S(礟,傸)送 傸<=丸){亸 选;程(丠<=丸){亸=2;程(乡<k&&(f.砐!=亾[乡].x||f.砎!=亾[乡]逞){亸=0;丹;筇 任=专 逌?4:竴||窚||专==4?2:1;祙+=任*(亸 遫;r.倧+=任*(亸<0);r.僌+=亸>0;r.乴+=任;r.乔+=任*丙((丸-丂)/210.,碵,篼);r.乊+=任*丙((礟-丸)/神,碵,砻;仩=S(仩,亸>0?1.:亸<0?碵:祥;佬+=1;}
r.亸=(祙-祤*r.倧+.047*r.乔+.017*r.乊)/r.乴+.032*仩;K r;}礹 劆(砄,穝,砡,丼&亻,E 仼,E*笍=仳 逢 丰=仼%10,傝=仼/10;礒<=逗 k>丰||k>5||w<逗 w>1||码[w]碥>k)硽;票=亻.a[w];碱=糛;V 仺{粵;也 亾 逯;亾 逇=砂;糱 郄;砘{亾 逄=亾[j-1]送 亠(亾[硜)硽;}磜=亾 逅.砛,乓=粠 逅,偁=乓+仺*硶[筼 丗=砧+砫+仺;N 仰=O;緙;砙)確!=w){磼=籦 逾 习=r.p+r.v;仰|=瀔(丗-习)<磷*磷;礒>1)仰|=I(偁-r.p-r.砨[硧<637.+硩[k]硟(!仰&&I(偁 遉<495.&&I(丗-亾 逊.砛)>=452.)硽;Z 亮=伙(签,k,亻,仺,亾,q)送 笍){笍 逇=1;笍 逊=亮.丠;笍 逈=亮.倧;笍 透=亮.僌;逜 亮.丠==亮.乴)經(傝 逆&&亮.丠*2>亮.乴)經(傝>=逻 亮.丠)硽;V 僄[96]{碩 乇=礤 倐=砰(禑){v=邮 v,砍)硋(瀔(v-仺)<立)K;簻<乇;砑)祔(僄 适-v)<立)K;僄[乇++]=v;};倐(V{});倐(q-乓);倐(仺*.58)遷 32;砘{V d=綛*4];倐(d*砍);倐((q+d*472.-乓)*糈 逅)硋(j%2 逌)倐(仺+d*篓;}V 享=仺;Z 丂=亮;箬=亮.亸+(傝 逌?.115:.23)遷 乇;砘{禑=僄[禀 a=伙(签,k,亻,v,亾,q);礃.丠<=亮.丠 郇.倧>亮.倧)穭 丫=a.亸-.00072*I(v-仺)送 丫>z){z=丫;享=v;丂=a;碷(瀔(享-仺)<.5)經(傝>=逻 丂.丠*2<丂.乴)硽;亄(a,享)送 笍){笍 逋=丂.丠;笍 逶=丂.倧;笍 逯=丂.僌;笍[7]=1;}禎;磢 副{丐 傞{E 磮=0,俨=0,傥=0,串=0,傏=0,俑=0,休=稗 剪=0,箃,侀 选,仉=0,Ta=0;禌=20000.,仨=20000.;礡 僴{V x,v;磊 V 凡(碅 逓{礱(a.碞(硿)碪}硥 V 冃(磜,V 二){祯 x=砭,y=砹,r=祍;硱>=360000ll)K{}硈!r){x=-E(二 逧;y=-E(二 逞;r=祍 送!r)K{};}祯 碇=x*E(二 逧+y*E(二.y)送 碇>=穎{};K 遆(3*碇*x)/(4*r)磇((3*碇*y)/(4*r))}窪 冄{V 偘[禦,伿[禦;冄(){簻<32;砑 逛 d=禭[4*i];伿 适=乩(d*砍);稷=邯 俄::书({稺*窍,窂*窍});偘[祋{碧,硿}硛};丁 V 僩(砈,N small){祏 冄 c;K small?c.伿 适:c.偘[i]窪 傫{F 仓;E 禹;磊 E 偑(糀,J 稪&b,E 乿,E 佘,E 传,傫*丂,傞&伤,N 佤){僴 丆 逈[禦[笧;V 亯[遁 乩(磵[礦,乩(磵[碍};硙=穑 乳=籍;砀 种)砀 突<传;a 邀 粅[d+2];窰=僩(a*32/传,佤);粓<=乿;碉){禑=k 逆&&佘?亯[d]:东;砫=砫+v;砧=砧+砫;丆[d][a]逅={砧,砫};砫=凡(砫 递}簻<传;砑)簼<传;砙)砀 h=伤.磮;h<=乿;h 邀&a=丆[箞 逡;Z&c=丆[1]稃 逡;V 仹=c.x-碧;F 烎=瀔(仹)送 烎>=360000.)与;V 争=冃(仹,c.v-a.達 祔(争)<1.)丹;E 乼=稈,笅(烎))稫 偕 遆(601-乼)*E(仹 逧/(2*乼)磇((601-乼)*E(仹 逞/(2*乼))穫 亓=1e7;砀 d=0;d<2;d 邀 z=d?c:a;V p=z.x+偕*(d?1.:-砻;禑=凡(穂+争*(d?碵:砻 遾 u=h;u<=礲;u++硴 T=u-h;V 他=p+砨[T];F 乎=41.*硶[T]+1.274*(硶[T]-砵[T]禉 丟=码[2+d]碥>u||(乳&&u==礲)?449.:丸;箭=I(硑 遭-他)-丟-乎;祔(b.乹 遭-硑 遭)>1.)乊=S(乊,I(b.乹 遭-他)-449.-乎);亓=S(亓,乊 递}伤.不=S(伤.不,亓)送 亓<=穷)丂[碣={亓+1.5*h,i*32/传+32*(j*32/传)};逰 伤.俨+=n;K n;}礹 前(糀,穿,J 稪&b,傞&伤,E 佘,E 禹,E 乿,N 偋)邩;N 乳=籍;V 碤 逈={僩(禹%32,偋),僩(禹/32,偋)碩 倄=0,侙=0;++伤.傥;糰<S(礲+1,砋)適{碿 a 逋{}硈!h){緝{笼=稻.硘;硘={x 邂,x 邝,x 週,x 逿};}禝(!乳){穝=籊,t=稈,礲-h);也 丗=硚;亠(丗 逦 炵=乩(傾(f,w,t,絠,丗)稫 世=穣&&絸-粸)>=竍*竍?綊):竵,t,絠,穐));a[w]穹(炵.碌(炵.紮;a[縎}V 丬 逈;緝{V 亻=倄?乩(乽::冨(f,筻,籊,h,b,乳?-32:-35,乳)):
(佘&&!h?乩(f.乆[硜:碤[硜;丬 逄=硉[筻].v+亻;a[筻 遁-E(亻.碌(亻 逞,磎}硟(!倄 逫 全=丬 逊-丬 逇;Z 侈=冃(f.糸-f.糷+全,全);祔(侈)>=砻{倄=h+1;侙=E(I(侈)遦!倄&&h+1>=乿)硽;}E 中=窳(筸(中 遌)硽;f=競;N 习=乃(f.砜,硚)稠(f.砠,硚 邘 伕=乃(粮;路(习||伕)礉!倄||!习||伕)經(!伤.俑){伤.串=倄;伤.傏=h+1;伤.剪=侙;伤.侀=禹;伤.专=佘;}伤.仉=万(伤.仉,侙);++伤.俑;禎;}}硽;}丁 傞 勱(糀,穿,E 佘,E 传,E 京,E 俯,N 偋=O){傞 z;路(簿<2||簿>32||簿>砋||!硹)窮;稪 b(磡 遂 乿=S({礲,14,俯})遪 乿;h 邀&p=籆;笋=遰<=601.+82.*糦+2.55*(糦-砵[禒){z.磮=h;丹 那!z.磮)窮 遪 礲;磈)籕{碱=籦];F 丟=(禃>h||(h==礲&&籍))?449.:丸;z.仨=S(z.仨,I(硑 逡-紿[禒-丟-硩[禒;}傫 俨[1024];硙=偑(磡,b,乿,佘,传,俨,z,偋);窫=S(京,n);連 partial_sort(俨,俨+両,俨+n,[](傫 a,傫 b){祗.仓<b.仓||(a.仓==b.仓&&a.禹<b.禹 递)遷 両;砘{N 勲=前(綗,z,佘,俨 逄.禹,乿,偋)送 勲&&z.俑>=3)逰 窮;磢 令{紱 偩=筦,乤=64;礹 侉(砄){砈=緢,砂)?1:礤 粅[碁;K 簽>=5200&&簽<=10200&&I(p-籇)>=2700.&&福(籡-p),緦-p))<=1450.;}秪 倷=筨;礹 侱(砄 逓 籞 邱 倷 邆 催{稉;竢,乧,世,仸;礡 亲{催 丕;仧 丧;佷 亢;E 亅,些;E 内=0,PB=稗 倨 选,丱=0,伴=0,亦=0,亘=穑 円=O;乒::冏 乧{窆 f[偩 逩;N 仫(J 亲&u)J{緔{票=祐.砝;礇=u.祐.砝;礃 邂 邾 邂 郇 邝 邾 邝 郇 週 邾 週 郇 逿 邾 逿)硽;逜 亘 遲.亘||倨 遲.倨||丕.仸 遲.丕.仸||丕.乧 遲.丕.乧||丕.世 遲.丕.世||亅 遲.亅||些 遲.些||
砾.亶()遲.砾.亶())硽;票=亢;礇=u.亢;礃.乵 邾.乵 郇.両 邾.両 郇.侘 邾.侘 郇.仹 逇 邾.仹 逇 郇.仹 逊 邾.仹 逊 郇.专 邾.专)硽;礃.专&&(a.瀠 邾.瀠 郇.佗 邾.佗 郇.dx 邾.dx 郇.dy 邾.dy 郇.佚 邾.佚))硽;Z&c=丧.丗;秦=u.丧.丗;K c.x==稺&&c.y==窂&&c.vx==d.vx&&c.vy==d.vy 逬;硯 兩(砄,亲&v,J 竷,N 偙){票=v.砾;礇=稸;竦=硑;Z&m=礷;磻=a.两,h=礤 w=砰(秉){窺[磈]祠(d,笡)硊;w(砋/窓;w(碏)礐(簽-亵)/亩)礐(砂.砳/篙;w(籒/乍)途 籏/乍)途 碾/筬)途 簛/稱;w(s.俟)絏.乧 逐)絏.乧 逮)絏.优.q(.1,邢/窤)絏.优.q(祤,究/窏;w(礽.丠.q(祤,26)/窏;w 遻 29)糕<=60)途 傂);縼)礛;籯:{u,祦,g,5-g}砮&p=籄]礐(籰-簽)/箥)礐(籛-簾)磀;w(粗/乻)途 籧/乻)途 禃/6.)礐(I(砧 遉-丸 邗)礐((砭-籰)*粗+(砹-籛)*籧)/850000.)籜 i:{g,5-g}){w(s.亂[i-祀;w(磵[i-遵)途 磵[i-2].y/砍);}w(礽.乧 逆)途 碗.乧 逆)途 祥;w(祥;w(祥;w(祥;w(v.倨>=砺)絏.优.n>0)絏.丠.n>0)途 S(礽.丠.n,8)/稱;w(S(礽.优.n,8)/稱;w(糠(砋/窓)糕>筨)糕>磱)途 箏)途 碗.乧 逐)途 碗.仸)途 碗.世 逐)筭.丵==碃)礐!a.亶())途 祩 遲)筭.之)筭.仇)途 砸/禊)途 祘/亇)途 b.亍/丸)筭.乑/350.)筭.不/云)筭.丠/亇)礐(砭-亵)/亩)礐(籺/篙;w(上(籺/礙)礐(砭-簽)磀 途(砹-簾)磀;w(m.下)途 m.丗.x!=a.丗.x||m.箅!=a.箅)途 粷/乍)途 粬/乍)途 侎(粷,粬)/乍);籯:{u,祦}){w(稻.砝 邂/砍)途 稻.絝/砍)竝 俾=砋-砸;F 乖=I(V{亪-砭,綒(籺-950.)})/筫;w(俾/32.)礐(俾-稱/稯)礐(俾-乖)/笁)礐(俾-乖-稱/稯)途 俾 邤)礐(砭-簽)/(亇*砸))途 禟(q,俾))途 綒(籺-碽/砼)礐(砋-29.)/稯)礐(俾-29.)/笁);磕!=簀)籪;窺 逯=D(糠(碾/窓);窺[7]=D(糠(簛/6.)硋(偙)K;F 烵=偗::佱(絶),rb=偗::佱(籚-祩].砪);窺[190]=a.丵==碃?砬:S(5.,烵*烵+稬*rb*rb);h=191;磕!=191)籪 遊 勇(砄,亲&v,J 竷){米;笼=窺;x 逯=D(糠(碾/窓);x[7]=D(糠(簛/6.));x[191]=D(筶,碾/碮);硅=稰;糌(穽){x[磈]祠(a,笡)硊;Z&亢=v.亢;M(亢.专!=積(亢.专 逮)稢(24,亢.侘)/稯)稢(24,亢.仹[1-硆])/稯)稢(碾,硫)/云)稢(簛,110)/64.)逃 礽.伕)逃 礽.仙)逃 礽.优.n>積(礽.丠.n>積(礽.优.q(.50,笰/穷)逃 礽.丠.q(.50,笰/穷)逃 1.*簛/稈,碾)*8.)粞-万(8,礽.优.q(.1,17 逸/15.)祟(码[硆].粖)磀;M(上(籚-硆].粖)磀;h=禥;磕!=禥)糝(硊
丄 J 丳<24,32> 剫(U"ⴠ􈜛𺾊覢򲜆񡸚󌊀񆸳򤀔򼥣𴾴󹘸򔎿񴘽񩊇𕬜󮹂򑓖󫑓񈟏񱐡񫱸𰴈𔂷򽃏򂴐񙖄󖶝򐧌𛳑򓅷򘑁𢖟𩣤󗈹섻򏰴񡻚񂚩𥙻󵽊󪾲񮃲㏡򷳍󷗟񰱖񏿮𫵨񩪗񅯇񓖫񃏰𗩒𿌌񆗚񣹟򣃀𒯄󙤑򶞼𶍆𧈮񮽽񯆝򿃣񆊺𲂩򙺇񲕟𤶻𿉴𥵽򠍁󜻌񓐬𗛩򁃣󒅦𷫽󗑣󦏞񫎏󙎖禫𑂥󖑮򣯽󉉁𖽒󌆚󏙙󟜁Ꝥ𒎲񬕤캭򿸡糣󁷣񡢜򯂖񩽩󶧼򆀲򬁟򛌾㮻󏸦󛜥򲩻򰴛򒦊򕩄񄳅򂣿񟬈󿒭𒜸𡷸󔝽󬔡򨋨񰗹񩮬󌒵򤂗򬟹򊎟𔰜񔰗򾿱𺱆󸟶𹔥񆉆𫸽󼓿򓜤神𿼙𸳲𳀴񆮜򀭟񊠥򇆜񑨄󞏺񝋙񑯄񡥠򒠛򄠙𼊋񑮒霨򭖩𣗀􈙔񑯢󔞟񙆎𨒗񼺱𹞯򗭱󅪞񥢬񡢵񡍃𺊫񉜣񿬔񪛕񿟉򉇾󞻃񎲘򓋊섇𙬒񆔾򣆴𒈲񫘵񛑼򥮺򻕊𐜹쏯𚜓񂅝񋲕񍪑򌊔񅎛򻨿𔠭㏕򴉷𭥼򄙵񰴋𕑇􂃞򧅜򯴵󪄉򬏇񊶠򻥐񬙵󚾋򲐷󺃵鳫륫𴚟󪧱􎆸𹴑񽃰🩎󂨅򦥄񘟃󭑽򐘰󅂦􆩨򜭏𸹝𡺿􎚴𺢲򅉰񊸷񐞉􂅓񝢜򌈛򘃺􅗫􅹻𦲩򯬽󰃎󂾒򴚩񐅝򁡷򻄾򼀫򜐯𘓥󵺙򡿥􈏴𰻾񮦘򬛓񤔬򩝬򖉸򶑟󐲇򖝏󮡝🩢𣯪𳰎󧇚򽶻󩹌񻲿󸮭𮍏󊕴􏮼򢾖󓳓󙔍𲔵񵗨󧙨싿򆩨򆷊񀒸􌾌󞐠󴬖񿠁󙲁񇱵򿚏򹉊򋁊𯽬󦈥񔽜򚸵򎶰񀼣ꦜ򮝋񢫗󃳒򢁲𰱱󀕖񑠒񪊦𶞬񅪛󴵧𣫩嬊𝵧񥿶򠋱񧱋񔉧𔴒򄨱򛤳񶭋꫞򫚍󞜩񭢙醉𹆁򴉄񮑀񾐒񲯫󸜅󨺀񿛙򌜴󬌖񱝘񫸲񅐉󣙲󍕇􅲎󘭟𷥲󿱝򂡜񊤜𒚊󐥖򏖤򕚡󕷙稜򙮈");
丄 J 丳<32,16> 剬(U"Ⰰ񳇤􊊕𩬹𑪔򨛫򇁗󪐼󄍇󹘻󔠯􀉵񍜧𷱙񼚀🞝󠆈񣴚񁅜򙦢􉧡񐼬󶊡􇷖󶯒鋫󞿒򠊍㋖𱈰󲵠𹡐񰕗򬪽𦝠񧽪󀽴򦰶􉠱􊏏򡫘񷍢򐃬򺱵񔟿􊶗𑂐򘀤𛎍𱴊𥢃􈹝󒘷򒘞󏆯🙰򖺅𠬂򏕆񄇇򅎨񜱅򭺘󝗼򽟐񿊕𢑱𹜇󋄈􂞰򫋥楻𞞣𵑚򿪼𧷰񻞿󌢐󱘫󾶹񐨎񅟪󬫘󬽥󡒨𔆌𻹫񩳂𔗟𶫼񍫵󇚢灐򡸔񨷵󱹀󱌣󻭅򾪧𰦹񵚙𗺲񱹁󊼀򦑤󁡠񗋉󲬱𰽨㝺񨧜񟉧𫲲򼼗𼜲􋫑󶊙􎚧󊢔󺝚񟵂񽡾򥞨񅩱𙀔󵥼򗦩򵘞󣥘񮥞𬪗󖕇񇟫𲙟􏮌􀃟򾀙𝮘󗜦󀆮񁜢񦟴瓪󮂮𘷑𨽻󴭙򖊼񃓧򌃡󳯓񜝆򻙗􃠓󽫁􏉳򖔶󵊪󎖠񠉝񤪸󒘚𣟋󭏧򟯫񊠒𵤾򶖁񃶓𨫤󧥉󤰍򳿃󈂕􅍺򧖗󥭹򝣪򄩝򵟋󽧪򆅆񗖅񎰚𵠠񧃫򭃬􋺺󵠎𠨗󕋞𩖣򒾋򤖤󌤁팕񑴦󚋜򓕱󲿪𨠁󅞖񉟤񗟣򍔴뀸򿉽񼞮𬙩𔃂𚕺񰷇򲲆𐡏𪠉򓩹𹦎񡂚󣤿񷷘󡓺󑎐򗣆󒩷􎨞򗧩𪨬㗥򂆡");
丄 J 丳<16,8> 剭(U"Ⰰ򚾎񓲄񒖊󁄗򕮬󎼡􁐨󢣷󯖖𚧤󵀂󵔊򰩅錄򯘭􀬕񠆶񷛂􉣚󷯻􌶍󌠮􈥮򡌯󀯷圩󴈶񼵟򟓶󻃬􎎭🛳𸛩򵛚𔮥򑁠𙔿󩉷𺅨𬌃񒜓􋆫媠񾢥𞋒熳񊍝󄢻󓗻𓙝񝔭񼫪󫟛󔏿򺡸𬥦𩰤򑘕𕶔􉌍󅷡𝀚󙵻򛮄𴆤񯑌𙇬󏃊񚅪񼈺");
秨 剎(砄 逤 b=簾-硠,f=籆.砪-硠,g=籈.砪-硠;路(b<f)b=-b,f=-f,g=-g;D y=(b-f)/窨,z=(b-g)/窨,t=砋-20;D x[秈{b/窨,f/窨,g/窨,t/6,D(碏 邿,z,(g-f)/窨,上(b)/窨,上(f)/窨,上(g)/窨,上(z)};硙=12;L(空:{-1000.f,1000.f}逤 u=(.75f*b+篏*a-f)/窨,w=(b/3+a*2/3-g)/窨;L(箫:{u,w,上(u),上(w)})x[碣=q;}x[箤=b*g/篚;x[21]=f*g/篚;x[22]=t*y/6;x[筤=丙(t+4,-窢,窢);砷 h[禦,a[32/2],r[礗;剫.砿(x,h)笗&q:h)q/=硞+伺(积;剬.砿(h,a)笗&q:a)q/=硞+伺(积;剭.砿(a,r);紱 亁 逼={0,8,9,簂;E 享=0;簻<8;砑)硱 适>r[享])享=i;K 亁[享]硥 E 剮(絅){籔:{3,5,18,25,32,39,20,27,34,41,47,50,81,84,88,91,93})路(禆!=穎 禆>0?秵;K 1 遊 刏(砌&伇,砌&个,稴,硰,D*y){碱=禯[丌];Z&乣=禯[1-丌];磜=紇,v{F(邭},丟=q-砧;V 俥=严(礿-q 逦 乂=严(伇.砊-伇.p[硆]硢;緡 to=砰 遼 碇(a,严(b)硊;硙=籼(F f){y[糊(f,-3.,3.)硊;M(1);糭(乂,严(丟))硪(碇(严(丟),俥)硪(I(丟)/丸)箪(砫,俥)/神)箪(v,俥)/磷)箪(v-砫,丟)/磂)籲(丟+v-砫)筘/穖)籲(丟+俥*乍-砫)筘/磂)籲(丟-俥*乍-砫)筘/磂)紒-稲)/3600.)祟(籺/篙;E 仰=瀔(q-个.糷)<瀔(q-个.糸)礛;籔:{仰,5-仰}砮&d=个.砕 逃(禍-碨)-丸)/硏)箪(磝,q-碨)/秜)籲(砧+砫*1.9-碨-磝*1.9)穉/礰)籲(乣.p+乣.v*2.7-碨-磝*2.7)穉/硏);}稀 乏:{3180.,三,4820.}磰 丆=V{亪,乏}-q;窰=严(丆);窫=丙(E(連 ceil(I(丆)/740.)),1,究;F 佫=三,僪=三;籔:{笭}砮&d=个.砕;碒=丙(E(.5+to(碨-q,东)/万(穖,筫-碇(磝,东 逸,1,両 逦 仲=q+东*福(丆),筫*t);箭=I(仲-碨-d.糤)-(t==両||t<d 逹?亇:丸);僪=S(僪,乊);佫=S(佫,乊-紛)笄((I(丟+东*790.-砫)筘/紟(佫/磷)逃 僪/850.);}票=个.砜;礇=禯[3]籲(竧-祻)穉/1550.)籲(竧+a.v*1.9-祻-穠*1.9)穉/1550.)箪(a.v-穠,祻-竧)/禤 邆 侲{D f[秱{};礬 侲 冇[乤]透;窇 兪 邦[穚;祎 僯(禑){稘=亵-上(砶-亵 邿=三-上(v.砳;K S({x-乻,y-乻,(x+y-1424.)*.70710678})硥 侲 傅(砄,磻,N 勭){侲 z;祅=籨;磜=籇;Z&y=z.f;y 逇=硞;y 逊=D(I(砫)/乻);
y[2]祠(僯(砧 邗,籑);y[3]祠((福(籡-砧),緦-砧))穉/硏,籑);糑:{6,10}){硅=n/2;秉=砵 遬,r=硩 遬;簏=砧+砫*d,e 逈,m 逈;緔{票=籄+2];e 适=竧+a.v*d;m 适=竧+a.砨[h]秢 b[礗,丂=0,佝=0,億=0;簻<遀 砑){窰=禭[i*8],v=c+东*(r*.86),G=v+东*315.;V 値=q+(G 遉*(.5+.0039*n 逎 並=福(e 逇-G),I(e 逊-G))-r-丸;禌=福(m 逇-値),I(m 逊-値))-糥-丸;b 适=郈 僯(v)+称)/520.,籑*郈 S(並,不)+秲)/磷,籑;丂=万(丂,b[礀;佝+=b 适;}簻<遀 砑)億=万(億,S({b 适,b[(i+1)%礗,b[(i+2)%礗}));砉=n==6?4:6;y[秒.72*佝/笁+篿*丂;y[j+1]=億;磋!勭)窮;也 G=砂;F 俏=0,倡=0,写=0,伉=籌 窃 邤;砑)逍 亠(G))丹;窊%2)与;簏 逋;緙;砙)c 逄=偰(緺 适,1 逎 剘=360.*360.+2.*16000.*i+.36*瀔(V{硩 适,0.}稖 偨=砰(碅,秊 逭 r=.5*箑-b)/剘;K r>禊?0.:伺(-r);碙 亼=砰(碅 逓 1.-碜-偨(a,c[祀)*碜-偨(a,c 透)硊;秊=G.砛;F 优=亼(b),丠=偨(b,c 遭),习=偨(b,c[祦]);伉+=丠*碜-优);写+=优*碜-丠)遷 8;砘{禑=c 遭+綛*礗*(篛+硩 适*.75 逎 冻=郈 僯(v)+140.)/穗,籑*碜-亼(v));俏+=冻/8.;倡+=冻*偨(b,v)/8.;}倡+=稬*习*碜-优);}y 逼=俏*祤;y[9]=倡*祤;y[礄=伉*祤;y[穔=写*祤;窮;}丁 D 俗(J 侲&a 逛 y=a.f;K .375f*(y 逋+y 逯)+.125f*(y 逶+y[7])糒 剰(絅,E 人,J 侲*r,硾*b,D*z){碱=篦;票=r 逊;Z&c=篨;Z 佟=粈 逓 碼*(a.f 适+c.f[i]硊;z 逇=人/200.f;z 逊=窙;z 逈=秠*篏;z 透=x 逈;z 逋=上(x[祶;z 逶=x[6]逨 6 郆[7]逨 7 郆[穔;z 逼=x[秱;z[9 郆[65]逨 礄=x[70]逨 穔=x[71]逨 秱=x[72]逨 箣=x[73]逨 14 郆[74]逨 笧=x[75]逨 礗=x[76]逨 17 郆[77]逨 窠=x[78]逨 19 郆[79]逨 箤=x[竜;z[21]=上(x[81])逨 22 郆[83]逨 筤=上(x[84])逨 秈=x[89]逨 笂=b[31]逨 26]=佟(0)逨 27]=b 逊+b[33]逨 28]=b 逈+b[34]逨 29]=S(b 逋,b[36])逨 30]=万(b 逶,b[37])逨 31 郆[190];砀 窃<=7 運{z[31+i]=p.f 适;z[38+i]=佟(i)筮 于=S(俗(a),俗(c)),瀈=万(俗(a),俗(c))逨 46]=于;z[47]=瀈;緗){z[48+i]=p.f[i+8]逨 52+i]=佟(i+8)逨 56+i]=上(a.f[8+i]-c.f[8+礀;}z[60]=D(侎(x 逋,x[竘)逨 61 郆 逋*x[19]+x 逶*x[箤;z[62 郆[87]*x[19]+x[88]*x[箤;z[63 郆[87]*x 逋+x[88]*x[5]糒 剙(糇*且,N 介,侲*箳){你(且,磗,砬);且[31]=介;笑[69 遡||秠*60<窢)K;七 s{};稉{};仧 m{碩 sy=剮(x 通 乭=粈,F 丮 逓 笇(礫]*丮)硊;砋=丙(乭(0,窓,1,祁);砺=碡-砋;碾=笇(連 expm1(x 逯)*60));s.仌=笇(連 expm1(x[7])*6));碏=乭(1,砻;s.俟=x 逼;砂={站+乭(2,磘),硠+乭(3,2800*sy),乭(4,硫),乭(5,硫*sy)};緙;碠{砈=17+7*j;码[秒{遆 簽+箈,3500)磇(簾+箈+1,2500*sy))},
遆 箈+2,祁)磇(箈+3,祁*sy))},箈+4,6)硺(j>=2){砡=45+(j-2)*3;s.亂[磬=x 逅;磵[磬={x[k+1]*砍,x[k+2]*砍*sy}那!緢,砂 逕;路(箳)箳 逇=傅(s,0,O);r.介=介;硆=0;硎=x[70 遡?稊:礂;籊=x[71 遡;穤=x[72 遡;秖=乭(73,1);簿=丙(乭(74,碬,1,笰;籋=x[75]*簇;糵=x[76]*500;磓=x[77]*350;禄=x[78]*窨;祙=x[79]*簇;籓={亵+乭(80,磘),三+乭(81,2800*sy)};砆.k={乭(87,硫),乭(88,硫*sy)};緔{票=稻.砝;a 邂=乭(90+2*i,祂;a 邝=乭(91+2*i,40*sy)硈!i){a 週=粝;a 逿=粜;}}竬=遆 m.磪 逇.碲(m.磪 逇.礋;穣=x[276 遡?1:x[277 遡?2:x[278 遡?3:0;硱.世){笋=m.磪[1-籊];箺=严(碆(q.碲(q.礋)*(穣 逆?碵:砻;}磧=m.禮,稻,m.下);稪 佪(磡 邘 乂=碻,亣=私;E 伣=窛;Z 磍=且;砀 丱:{0,-11}逤*y=磍;磍+=32;糌(穽){*y++祠(a,-3.5,3.5)硊;E 亰=48;碻=x[67 遡;窛=-磱;私=O;粰,m,佪,丱,亰,&个,邪 筲=秌>=速 秌<逻!窱&&!a.乲&&篆>=1;M(ok)組.下)硻.丷/磂)砞(a.禅-佪.並)/4.)硻.侅/270.)硻.乵==籊)硈!ok)与;磻=秌;路(箳)箳[1+(丱 遱)]=傅(个,u,O);刏(s,个,u,r,且+(丱 逌?64:96));碻=O;y+=8;Z 乣=禯[祦];砉=I(乣.p-个.糷)<I(乣.p-个.糸)礛;Z 乯=乣.p-个.砕.p,瀡=乣.v-个.砕.v;M(I(乯)/種)磸(乯+瀡*2.7)/礰)砞(瀡.x*乯.x+瀡.y*乯 逞/195000.)逃 瀔(紇-乣 邞/10000000. 通 仱=禯 遭;Z 丗=紇+碆(邭}磸(丗-仱.p-仱.v)/550.)籲(紇-礿)-I(丗-礿))/丸);}窛=伣;碻=乂;私=亣 邆 伯{D 磩;伯 位+(伯 a)祧{x+碧,y+硿};}伯 位-(伯 a)祧{x-碧,y-硿};}伯 位*(D z)祧{z*x,z*y}筮 碇(伯 v)祧 x*砶+y*破;}D 伈()祧 乨(祍)筮 件(伯 a)祧 碇(a)/万(硞,a.伈()硊};硯 剚(糇*且,N 佮=O){硅=籼(箫){且[磈]逵 q,-3.5f,3.5f);碩 亅=x[71 遡,习=1-亅;碒=丙(笇(x[74]*10.f)),1,笰;D 丑=砬,丟=砬,俋=硞;簻<t 運{丑+=俋;丟+=丑;俋*=.9f;}伯 b{x 逈*磘+站,x 透*2800},q{x[竜*磘+站,x[81]*2800};伯 G{x 逋*硫,x 逶*硫},k{x[87]*硫,x[88]*硫};伯 仡{硤,0},主=q-b,乏=仡-q;伯 v 逋,佋 逋,並 逋;緗){稷=x+17+7*i;佋 适=b+伯{禵*3500,a 逊*2500};v[祋{竨*祁,a 透*祁};並 适=佋 适+v 适*丑;}M((主.竁-k.竁*t)/1800.f)逃 k.件(乏)/硫)逃 k.件(主)/硫)逃 G.件(乏)/硫)逃 G.件(k)/硫)紒-並[亅]逧/900)砞(乏.竁-4800)/2400)砞(上(砹)-上(砎))/1500);籯:{亅,习,笭}砮 丅=並 适;伯 r=q-丅,m=並[亅]-丅 逃(r.竁-500-40*丟)/950)砞(m.竁-窨-40*丟)/碡)磺 适.件(乏)/笮)磺 适.件(r)/笮)磺 适.件(主)/笮)砞(丅.紅/1900)祟(丅 逞/2200)砞(r.竁-(q-佋[礀.竁)/1100);}籔:{笭}逤 不=(佋[习]-佋[硜.竁,了=(並[习]-並[硜.竁;伯 a=並 逄-q;Z 依=a-乏*丙(a.碇(乏)/万(硞,乏.碇(乏)),砬,硞)砞(不-650)/1300)砞(了-不)/1300)砞(了-40*丟-650)/1250)砞(v[习]-v[硜.件(佋[习]-佋[硜/220)砞(依.伈()穈*丟-500)/碡)砞(a.竁-(仡-並[硜.竁)/2600)筮 乺=伌(秠*60),T=乺-t;D dx=籹,箠-砭),遢 籹,上(砹)-筟 逥 凢=乨(祪)/硫,丷=T-凢;D 于=x[穔*24,冼=x[秱*32 逃(丷-8)/4)砞(丷-于)/6)砞(丷-冼)/8)砞(T-x[箣*窥/10)砞(于-邠/10)砞(冼-于)/6)砞(丷-邢/邢 砞(t-凢)/10)砞(40*丟-主.竁)/筟)稢(x[75],x[77])硪(x[75]-x[76])砞(乺-60)/45);磕!=遨 糝(硋(佮)邉 礹 勳(糜(j>=52&&j<55)||j==57||(j>=66&&j<69)||j==85||j==86||(j>=90&&j<94 递
丄 J 丳<168,32> 刐(U"䧎􎨟򗚓򹈤嫻򤶳甂􋍺􋙣򿷂򾆮󉼋򡁐󛍎󭮍󞼏𳺷򷢝甁𮔘󼈈򎓵󦼫􀗈𪱶𸻑𦑸𗭁񂆳񺁴򩐊󥅦󎜖񭚮􎙹𕑰􉭅񕵢󟋔𗏸󜰋򰛂􉆥򊇅򡸶𿗷󿌃󫪘򧥄󚙃񎠬󈙺񵥗񲙀򷖃𨋝𡫡򤃵󢧝򎈤𗆖􄁸䟉󰩧𼿗񞧝󗋌󴨩𳱈󝲻򝖷񫩍񹁔񟮌󋛤𼎺򴇎𓥝𴹚򣔆񈹏򲥾򈘻󮣞󉬤𺷾򱚤虊򸽦򹡼򓟪뽧ꢠ򻘃򵞢󂽛񷽆󓚿񂆿󔑍򦿝𧏆󬹼󑴝󥄦򄣑񻏬񃧱򘈠􏃃􇯷􍬨񲺺𝴿󕗍򓎬𢗱𱍦𦌺􃇬󔼊񬛃򺉠󺨢󡿡򞍰𻤙񣁤񃃻񞮥񂙣𼷃񪏲􈴾񾄕𛨇󀏥𩻁𪛪ㅰ󣠞𖔳򆻌񐂕󤉼𝖅򩮪𴠎񳜧𝛅𼤋🧿򭬂򞦄򏕎񵒪𔝀򗱇𕐤񆶘򬵃񴆯󾼌񈙞򗛭󨞙񚋾󦍠򌭔􋞴򂂱󬻮񯃃🳞򼓗򷩿􂩙񁓮񻮎󉤙󱂎󦭲񗌳󒺄򃶡𪼸諄񦷢񱼴񔥞򐞠񎼉󼠻𢑕򒏺񥘱񙱤󳴱󱙀𽸗񞺼򜜝􍛚󻮧򋤊򡮍ꒁ򆂞䯂򩥈񼎧󦅈󳚷뵐󂴟􁃉񵆰򮇽󘶭𿨎򕵲󹠓򥠝츎󮐪񹕋𧾸򠀜욍󞩉󥌝񖆪󲧍𱻪󔛁򮛺󚭡񆘡𖛈򗭶󖟲𧷼񵒳񂅔󦇝𛙢񂐻覂𜿢񸌭󸉻򩣮𿥽𼖿󲏷񕺷򢢧񸃯󆸼񪶿򁅾򉔅𯐯鬱薬򪷕񅁀󽊳򶊏򐁣򒕈򶃇񬸆󜠂𭥖󧠧򦿖򾑥𦾑􍮩񿮑󩥠񇾦򝊅򗳯󄾏񧶓󆌱򎂄򜿡𠇀𢲝𕢭􋪪򙱊𳳟𺈲𜚚𔜍񷛋𒛼񚾸򛆕򓳱򚖋򼣁񍢺𶊶񇳄񛓳򶡞鵋򾈰𹋹򶽌򦾷񟈒𑳤󭔳􆋣񟀷糾𽹡󳉂𣋬󚹻􄪛󇸔𸴠猔󒨳򉰞򻆲񹕌􋾉򖫳𿈊𱾣󄭘򻨹񺮩񫟙󻙖𢰪򧖒񶀔򝿐𵒔玲򴙱𭆱򠻫󔜪񀋌󅌋񁮰󠚡󉶃􌔬􀃭򃢍󕒏𥅠񝸽񵃇𤽳򧴴󆾩򩏝񙙣􇼸򾦽򿯕񕜉󷰖󂄫󋍻􌺆󫫘𿺏󡇞󆶡򮧍󢓎򣒦񴇰񨌕󾌣񳡛󱸕󍇰񿒒񅣇󁘴񕁗󄘌񦝆񖒺򛀉䥆𪣣񄔣񑿭𪩔󐅃𧳥򅈨򶭔󌕀𹌋𱭰񧵬񽗈󬙖򼵑㶮񗭨􆽛򇙾􉶠𵺲󣚺򭓧󦒵򕿓񀲻󄕑򾎦􁽕󈵫򩀞􉯺㑪񲰗񀜑򋉬򠃃񩐕󶮁򅜬𡳎񢶙󘳀򘧄񠔶󸤦𞲜󆜫򕴰𥦺򔳄󫪞򊞋񞍁ﮆ񼛕񴡋񄣂􏟌𾐂昜󲒻𬲿𳖫󬹶򽪣򆃩򿖶򡄷򡟈񲱑򒼥𭘛򙳸󦐭򅗌񇡚씼󙔽󰌟𮂠񈄳򍮔򛩜󏀻򵨀􂈸򰿣𳞅􊀿󍘂񱛂󫠨򕰰𗪢󷔇蓿󾬞񓖐򘴌򎑕􁆉񳻝󀛞򓘒򗧝񠬍򏟜񧇶񏾉񕣢𿝣񩷡񂏮򰛽򏃎󏌒󞀧󧃟򜈊񭿯󅇋𝫦𪙑𥕬򔩶򢆯򑻶􄕙񡯭򃗤󥎵򅺂򱄦񟄵󝘥𭼂񲧠򒢽񐡮𵽳򌌘彻񸰒񓨳񊡊񷚷󞖇򒖵𖪕񥿿󈷙𔟲놈򲍗񻁍󪑢󋩽򩍍񅁄񸂀叫񔗝󕑷򁊁󢚣񂦒񵌟󜪾񩑦󛿀𡈜􈹙鈥󚑘󢘖󃶇浐񏽰􈉊󔭶񹣪𚪐󝑣𨳌񩎟򍛗󻭛򃼢񳾛󮖣𓞢򀪲鸣񃈵󒟄񖳮򃞩䇸򡳑󌋦𻮍񞐧󤰾򅴷𮳔񵾛񹘌񊪓򕬘𶰱򔘸򍴊񦚨𢸮󟠌񙿮󁼜𩀙񎫢𱁕򞉸񩪻񔬟𖐨򼠌󆬲􏒸򞷼򻱄󲇭󩂎񁷝򕆋󽉩񯟢󌧞񚾀􉇇􄿷󾤿􆭯󍄣󔖛򉃫򶩑򂆺󧋠𗺬񉭵񛯡󈓁󓾯񿉦󡛓󩹜򿌝񇬠񩒛񌿡벦𖴹󏾠񠍩𑟖񅌼𹥺𸴥󵝳񣼑󹙃򰦽𩆨񐻚񕮣昖𫌹񀅙񐰬򩊏񳑐񏤘򲬅򌅪𜫞󒠧򫧁𐉼򗻾򉟺񑦸񘝖򂦌򶈌󴇕󟢱𶄾񘿟񗎕򘗝𫭂򯯯礸򛹦򢲴򮣡𒲆󄸌򣷑𲶤􃖼񌻾񂞗񢱳񘐉𦖼󬾺𒴡򁖖󮕠񀥘􂴬𥦓񼐚򼜬󑎦򰩯󷏳􂶩𗏴񔊇񭿭󌿿򣆱񄬍񴹾𵭺𞚽򖖦񝋓򘤍𫓳񛣟򃬿򽥫𝄝󫍚󡞐󃓎񴳔򳥿񖞽򤭾񖍕뒱󙖜󌣚厸񹏆𻽇󉣁쿽𬘏󛻦񛰯󤯰􎩤񊸤𢐚򲿄󇋃𦦺򛲢񚺧󀀿𰕢񬎙󓲵󴵃𐐷򴈪򣎜񶸞󋆿𚩮򺜉񙘫𭯸򨱑񨶗􆣄𠨵򿬋񾆳򉍛񷌱򏔾򽴅􆞔𸆌򏽭񆓦𤺊񕰓𙨫󵤣򻤄𳬺񷫅􎶖񮆼𦞂򆄥񉿴𛦤򖶹񒑶򽕐򖽮񕙽􅅑񌛬񸂝򮕼󻃐񗠹򢐻𔤧𝇲󍶑𥹿􇝟𓉡񋇖򼃒𣡕𓃴񂾫򩮦򕋫󘸐򕹋򄾿󩖝򋟁񀋔򻷧􍜳񭜘򎤶򚄞󾻡򀥔󕟿񂱙񍚼󔱌򙒯򽀋򲔇󙃰򣪮򪤰𪶑򛒞򧉈򙑧𱦭𯐬󽠛򵩰񸙡򷹮񤨑񛹐𲩲񍄻򗩢򺼂󭽑񍻖򲔡񱊎򢸺𺅍򷡨񺛰𶤨𚁥魟󮝧򿍋챥󂶣񱙴񳾠󧿁𐢭󌂰󏭭򓡺󠩾򿠹򛈤󷔺􆶚􆂡򗧣򜅉򇦌񖂻񇋡󙖦𻹸𒊅񛋍򨕌񉯹􄓦􆣱󆰖򱁄󠤛񃹕񆊠򆐡󪍴󓮇񌎧􋸝񸄣򻘸􂊞𩗄턆򪆄򒎏򩹚헸򬋙򭫁񸂺򌈞񎝜򢮪􈛵󿟜񙉋󒑟򏁶򞟊񐥇񟘎񲥯󉉓򜺄򝲸􊈽򏿄򨇎𵌏󐎳򀝐󗢲񨉧󸛱𙾞􉭚􋊢򫌯񥋢񡕫󡱘󯌮𒒁򸫼񂍐􆡷􀞦󄨛􂄤𰝩񗘻𬢷󄭟񢉪񭮮𚿬𚭎򒹱򍾶󾷭񡣎򤕈񍨃𩘲𽯽򯿆􄪏󱀙𽛠𢊹󧧙񐵞󣛀𞼏🃃񇑊⾞󨁊􇟯󔒇󏇂򆕽􌇫󄐮񿶱񼢑񩫡󟭇𞓆𧾺򰇉񦽈񎍊󳳜񭞒򢎾󧴘󏭢󻀧񻸉𰘀𺨒𔀶𡲨󚭧󑹑􃐰󿧘󝇮񳒐񀆹򿢜񥿦􌽭񰋾򿼤񓕃󪣘𮷅򾂋񗬥񄰲󊳥򟑑󔢁𮪗򯯑𼳭𴍦򂳋񖳚󴠛󡮷󬃠񕤋󎈘󫹪񞸻򭔚􍻙񸮨𰲱󋕄𹱱񎓃񐬀󯪈񦑋򌗇񿫝𘅗󤄟񪅮񍖴񬙫𖂿񝅈񨝹򕨓󜱟򵬪𝆹𝅥񔏖񦚼񀼳󌟞򾩏󵠜󅏍򌟼򠼖򁎛𱸜󮼯񏝛󵽠𚋍ꠘ񶾣萘􁥡𨡦󋍺𲋎󯶸񺁼󙍦󡕔穏󓚯򸼂򿹼􄸯􏍜󴗱񠫞𼞻󢮘񗛅󡯾򴉋󣦂򧣫󖕦򽦭󚽐󔔝򖚈񅜻󜯾󴝡󋛓𮙳򗤒􆃛􍉰􅻻󠓖񎸬򓴁󿮜񳑖񂰅󖭕򳠾񵢔󕟢񱚫􀃜򨱥񶾒󐮼񝇁򵡈񨅊򠫶𚫖򵍹󆃰񥸩𰥳ꨖ󒧄𭓐񝵈򕁖񍽂񪥚󺛩񩋒󐻨򨎝򌓏󺯨􁮙񸤖󂢌򈫁𰤯􈶌񂯮񫸒󦨼񖦋򿹶򰟌𹒚󚀺𺸃𩗐󧖨򞲱󕪀描񨉋񌦐𿼉𡚍󪗗𚱝򩣄񲤞󼇏򢤲荀񛟮𙱯񽿀󘟟𣒬𡄬򜦰󇰧󵼸򹼨񊵿󪄯􀈀󋢒󃟬󣐉򤆾󺄐񍬝񠲘󎌐󢳍􌁋򑑇󖨷򚱟񖦝𘙾򁻬𬙡򦟟󥶫𞻞𘨺񤼕󚆅򐍕񮛅󟍆󬈡򃴐𗩅󓏽󔋬󈃫򃠨񖚋񽆲󮮺󟘫󒹝񜊵򞍵񥼿󓎴𚽼󡼻򿶳򗁭񁤥󜓂񜆲񁭳󃿃􇙝򼛖򴺖򙙹򺂄𤭝吻𖅢󟯝󻂍󥦆񪲬򒵽񷬙􀅢󨁽󭔽𧨘󆡼򝺫𢲱򢋫򖁥򱝶𧂄񐓲𑂚򋎹󐭢𘐄󪳶񼟺󔈳񤩉󁩫򷻰슑𗘁򙎣𻫛􁳁󞳝򢞢󌖸򡬶򤟪򛢼𾪾󾈭󉿧򴥘󮘌򌲈񦉸򂄹򬭃􃐚򫮔񬀫뎦􁖿励򉠟򔇉𤬴󕪁󶐔󮃘됱򾮷𤔍舛𶐋󊍽򰶡򨛐󠦷􆋪񉩐𣄈򯹉󙲌򞌩󀦟󪣌𙗀򸯴𤌆񁨾󁵧񥈝􎫌򐨡񟽧󞨛󕴺󓫴򦰸𛁚񑐒󙛓󩅫𫑐򝘸󛲃󧈀󀠖򾲻򛟚򢗊󁌀𙩎񲣤􁅢򒁩􅦝𫣋򭔋󖉌򹞎򃯅񼙺󅟔򁞚󤜕󳨡򕴗򉠔񚽊񐔄䏾􀀩󅴟񄍧񴸴򨗢򆱃򟛤򌣛򛪾񷫨򌶟񹪯񰻔􃶧𳼞􏶊񖪠𲲒񺭕򺇒򾍡򙱿󓪏𶼲􏗘򂹕򎭕􇇨𑐙򹼥񧤔񫴤񬰕􈁽򍰻󊨖򘠰󕌜񳖸򁼌𨌚𸈻򣙦񷧧򽴳򠢅򁚨񂲞񑧩𶡮𤇱𿿟􈶟񽩤񋄝𛶹񂏎􂛿򺠪𷐲񧵭񯜸𾮸𭶕󤩱􏻤񨆵񄊁𾺉񨹭񁎇𙈊󏌪򿇤󪢡𺒵񶑠򰸏񋉲򞙢獻󠦱񫠳󨏿󦿖񛑜񢎱𸟎򊷫걼񋅣򧜹󊹰󯌳򙝮򐿱񯚤󄤧􃂾󘺯𘳲𵍂򝘚񎒖򎩩𞳅񡬴􀛉󢍭󗶜񯽺󖲖򿵜𔆑򑑔𺋪𷌫񚉟񲔑󶿻𒆱𣵝񾓞􃝿𿿼󍙮󎡼󳊨񩞣񛎅𡉢꺀򅄭󉿆𴑸񡨀𪔀󆥭񋳵򨥧󈘔𹅠򸄲񱋠󆔆񗏛󸫖󅬽񜥘𖤭󪎀󻴻𔝦𷲻􍳖𖚆󇹂𴏖򸫓햮򫊆񛋝𑷑񆔚򻥝𪢂򓞋񩉑𞸁񁎵𑚁󤗋񟅮𮁑􃰍򟨽򒹌𭘗𖈽񨄧񺿝񽮄򂪡񿙔򠮑󫓒򂂀򿯄𖃶􄴤󜑣󤻢򦸊􆍶󫌇𨓬𧶽򄌃󣴇󖠎󰐎򳝌𑓆򭙼􎚽񆫓񋀕󯷊𶏯򀞵񒧮򜏠󣙾񿷟򷈸𕸎󼨴𠴢񠾝󳓯􌍹𿕷򗫷𿇭񕃸􈣨񅒛󓿑𽶂񮙀𮝱񠮄񒷕𓫻󹈔𴹙򈋁򎒨򓩚􎐊󱓻􋌝𕎽򸨫󋗄򌧧󽳷𥢝𯉉򴾾򥟧򆣥񹺮𓁪󲮫󔖥󺴃󶄄𿆏񈂁𼕀🲅򴇊򑞨񳦐񉘸󸬢񹮊󪖜𳃁񲸛󄮜􆁪󖑅񬑳󿒋򜅃򻏔𡃢򠦜򿋐󗈤󤅺樨􉴬򅗌󜠍򳷭𞵓񯁱􏀰桿򆜽펼񘾚񬓶򗤁򐢃񗬏񕩗񹢰񄇦񐠨󕸸􁝕򘅐󗯸𑬔󫗒򘁰󕓡󍭖񨷪󗾘񭊔򯤩񠻪󳇜󕸫󭧢񺼆򘄆");
丄 J 丳<32,16> 刑(U"Ⰺ񰜢𽺵󉿼򵓤𪨟𮍃𙑛𓎉񉧷󣇒񟪡긻𣸥󉅅󝒕󉶨盜𜌥󢾪𓺩󿺇򣆡򻘠𵰌򨅕𞊌񔐡𜉴򝍼񌽖詜󹜸󳝃񁛣󑋳򁇍𾱵󓞨󳐹񆠧򲽵𶈝󕳲𐹩𫠯󩩨󃓙𿀱𜤖鱉󝠅󋎜򥔾񴾻𨕻𧲻񷜕􋑶󟖦򼚮󥪲򰋴򰭁򈦝󔿹󵒩򴲚󃉟侈򀱹񂎋򚢅򖭠񞼽򨞼𔻒󯥪񊻢񳦋􌵾񫺿󓷤􌕋𠖁򝹶񼝎򣲗򣱃񜽜򊬣񇖤󷲰񌁦񨐟񈍚􃗙􍬐񆖃󟏳򄨱񧒍󇟓򇋀󄀑򮐝󩕶󎚙󢈨򩅝򦃗򜚐􏨙򇉠𬜆񳱹􆌐𫓶次򪁪񨩡񕩔񡌞򎪛򩧂󶁗𯎁𛡥򟒯񫗝󁎼򙻃𣡤󽞟󍭓񬍻뽀󧄝󰚠󐄼򤧞򳳎𑸷󘩹񓈒󖳶󄑞򥐞🡕󲡇񮼟󒾆󯒁󧊭鈦􎿽򉺘򌽲󼕘􋸴񏬥􀘸򶋉񽁐􁆧򸐘򥼼󳟞򇁣񴕳󧳛񤯢򱌒𬦎󣾽򶂜󉔉󙢹򶓗󨿦󀆶𤽊񬓾󊓄󒪡񭸿񩚭𨭠񊿁򓻪󛊈񹄏򇧛𾬻񘧝񃦶򙳇񊷆𬢱鱌𞪨󳉡󬊜񂇣󐣜򙉇󵮵񑎙񁃇𠶴󵈯񖯸𪲍椤񪿿􎓰󟍵􇶩򔀒𘋉󑓗𿝥𛴸󈚧𠈫򬐲򭔗񤅩");
丄 J 丳<16,16> 划(U"Ⰰ󩃩􃮶򮭖򠊅꪿񄳧񍴡󉇙򚖝򡴮򝹽򖢱󎊵󀙂񝹯𸬁𬀏󦐋񢀲󷏦𔝡򤎀򝥭􇰗񂕸񤀫񽩹򛎫󲚊񤁌􂟟𥯚񐯃􇁍󗡫򕠑򤹢󖲛򩤛鳵򐢽񙹷𚃏򁒈𴩾񻙻򛥚񿡒񄜢𘁡󹬯𙭰񔣊𵻣🜧󌟍򬔘򸦂󭈑򵬑񌼉􇠾򼙆򌟇󕢯񞈂񺺯񪽲󌩑򏍧񢉨𯋰򙳆󣨫򟪼񍜧󑅜𰛼񧿁𾈊񹿷񒭞󷬤򎑍򒈈򛬹𾜬󖢷񶐏𠎧񼎃󝠏󻦰񁍄𷹅񫶄򾠡놘􆢗񝾛󜡉񤡩򾉱󞈗򒥢􋤀󨜹򌤜򎕦󱽢񮊧𪒢󍪖򷶩󐙥󷁞򬺖􆳻򟈉󋴾𼄗񛾍𾁞񆴩𬺞񏋯񈏾󝱰􅁷񥚼𚳪󦶴𼺯􊱑񍶋񠩧򟎄󀼧󥐹𓁁𐈔򥝺");
丄 J 丳<350,48> 刓(U"⸳🙸􄥇󬘌򻗯򧷼𙎶񻽯򆚅𜭻򶹈򐑁𔣒瘚򗥅񰗊뻔𮕲􉟮򕈖𼘇񻑕󐲨񽬨󗡅󇑤򽡧󁤇𚁈򩭛𹦤񓜣󛫖󎳹膽񒎚讙񺅨􃷟򟍦𦼙󄤊񀑙𘀖󑎘뵹񾛿񥯽񲖮󄤱杇됟𺮢𜀮򳏡󜻤𥹰󥬛􄾝󻓮󵼸󸡬򕏈񆓦􋺜𤎋􈇀񪇩񼱡𪋑򝸸𖹍񩧬𴴚򠑫񗡏󗜰򱂅􌗹񇬹𰋖𕞮񏽆򖇁󦺖󶥮푑񈸗򚰾𼺴󆍐􎆷񶧽𳧊򈈇𥅿󷙧󏲛󗩭󟫝𼖙𵼼𖂨񤫾񕔱󞔉񟇌𯳝𝥇񗺴􇝋򧵑񎶾󹍅񱽡󗶶򭔙𓄜򞁷🁩򆦍􊵔񚭬򁡭踣򶝩򥔁񾆵𪅫򧉻𒝡􎎳󇪐񢸏󸋃򼥡󢙄񁩫􃯮񮔯󕰍򉄤󌕌򔛪򦇧񴐶񭬔򡻘뻶񟶢򣉧񤟿򭯁񭳗𩶇񥣳𪠆𲞴󹏅𢡄񍒧󬷵􂩀񷼾􉯒𥏫񈿊鯣񔲌񵋿񌸿𨃶󎋤񷰱󄍳񆏙򮎙󀙫󫼂񺰗򽶬􉻕񣦍򥑀򙳈㴒󥄍𐡧𓚉򀘲󆝓񔢆󅙙󎪼򋓀󈑕𓟗񇹕⽵򠜕󠶽򁘋𼘂񝢤𮐝񢨅𮻄𥪀񏛁𨧂򌼢㫽𡒾񋺮󈭥𝒜񫡅򭸩򾋻񉘱򈢵󍯾񔵗󪺠󺑨󛨉氓񓭧󢭛􉢨񷉜󶒁񙥜񅆵򃤨񾏖􈇰򾍡󹉖𮷂󈞒񧀥񙅫󦍊󐓍𮁦򄃯򍯯򓇍򽧸𸄷񰦵򷦋񛮤𔝛򗧢󓤦񖯞󧛑󽺐񁙪󣐪􆿕􇨌𞬿󨄝񃘷󘴺𣩟񑴂󒗧򃕡򯱴񄆫񸙾󞞩򿌡𺽲𧬠񡄨񚡯󎤧󪘰񄒭񍸖򲱞󲽜񹯒󮹧󧣉򆂫󪇛򵻹񶌿񐒿𙚚񶷣񆚙򎽒󡁶񈞧󀰌򒕊񝝿󳇸򜌓򱯷򃐷䟂𜬊𣲙򥞩󓡗𚯫𙮿򣈺𜬄񮉕򫘉񂆤򁈰񈈈񌦽񐻠󢁅򠛢񿗵򓐗󇯡󠤹񢰤񍺗쟫򻟕򽫠񠕂򔅊񫞕𝾣𚷴򝝗󐞎󶌣񽐼𷚄򾽀󝧧󰿞򺤗􂑔𩂎򀱑򢫻𲚦񱖚𡟱󶋐򣬴򽥹񖇈𲌊狜󽺪򧆩󬋠򧫼𶾋򴌀񕓒􉁺𺎆񪅕񿛦񔗥򦯂󎶉򘐓𘚵󓵍鱩󭇑󠁛𸫋𮨪򎽮􁎊򼱈𴴅󨣔򕙾𪡋񭖭󙩣󇸍񧡗󓩬򲷌񡋛󰍬򺑅񜃐𩗴󲰋𥛤𖩭񢇤򞔡򪿹񔠌򽌅𬻛𨞔𰓑恷𖡆󢂈󧑵񁴖󂮬񂪐򹻮񧬈򮂷򳣱򈂘󶻠󧾎񿏫󼛔󈪾ꠏ𲹂򣢔򸛲񘵳򢞮󂯱򪕉򌘅󸒢񜝻󶋻󃉦򛻝𱒅򨿽󂵳𖳯򷓤󱈘򰝨謩򾊲𻹨󒶼󑣇𗴚񤷶𾱂򧚽􆻉򎵸𮢜򄁌𭫙󚵛󎻊񋇷㼽󖒇쓷񚪑񁢔򚖝󩐕򨚥񈧃􁯟󱭟󄧙񓵣󇘂򠴫񪜵񎱁񚦷򖥓򓓵򝴵󄯖򩊥󮇹𺢈񒴮򈅫򮆛򤼶񪧡𗪳􆈡𑙜𛻼򔛰򹯨뜫񴕅𓉸񀐛񑺝򐱻𦣪򥳒󢅂󈶭񲸌𡋒񈣏􊯨󷏗򺃳󭛧񐶆󶅕󀴦򤳧򾸽􃝮񅮖𴤈󰏤򯴗􏠃򀟁񬫥򯧦󗙪򓽂񻢓𿰰𸦦󆟬򷸁񯑗񰄮񅖈󴻲󘠭󄩨񹔻񲲂𜵘󗤉򋴶􂸀񨪅򂥨🻴󰪘񗣾򚴃񃭱󵈈󁵨򨸦񧯉񓫖񘰯󪙈𻝯󮜿󈝀𚏶񱹫𹨜󷓘򱟦񲜊򂈇򶵜񽺚潠񗪗󨣴钴򓑽󕙿⼘𮳇󂂐𨔀􈿁􎡡򄶤򰀊񄳅񤒻􄟻􈥫𒑀𩼺򄵉𢯊𓂻􌋙󁕣𧡽𸕚铠񹌰󮴍􎈪󤅉񣵗񮖫󦒣󃚌航􆸕󅿨𸊖󟎗𙓸򒍠񉘊􈊱苼򲍾񝕾𒼥铸𠠶󖞒򣉹𬼶🋟񡍯𗱪󋯘𬺤􃗽򁭳𞓝򊄛򋣵󢰯􈴩򀶢񣕲򁙓𩹘󝐑󫢾𡦤򜽐􋇯𔮮򃤚𿛼񲑾򩊺򑨄򱮜畡񸑷򅵘򤴮󇴍󗇑𧡳𔋿󞰧󞷹㗔󵿾󭕟󴙏񮁪󚯴𻨁񵥸򱷖󻅆󂝫𤇊󑊊򸁓􏰣񀖌񽐭񄠚򈟎񻯹񙹬򾷛򳧓􃁊󧹼𼓿󻭗񌶥𨔄򼣛񱾳񩸱򷁅񪙩򐢌򮶤򖤭񬶍񊮨򽩧񿶶𮪩󇷦󾆌ꮍ󆬟񹼝񺭲򦞰󖒼񄓽򛎅򵏨򘶏򍩢񞏺󛬙񊩎󤛖򛫇񞂕􍉀򭤫𡻔𙏖𧷸򧐨󨖳򮾶󼸁󃼔𕂙𺅖󥤢𾤨𫊰𭱋񶙔񇪁򨅹򂀴򘨣󏇌󳉎𬞫񞖚󷧀񢰦񥋇񒚬풅򧇷􌦊󪭘񃨇񈰷􂁵󷂀笫񉛛񷖡􌆅򌨎򙳜񺘟񌻱鉏짾򏩉𜹛򌠚󜱝󃥨񑖮󁛌񗡼􊏓񈓎󮑋󱑲񎊭򒛲𺤽𷉝򉐥𢮹񔌁󛤈􊷝𶢧򙬋񂌊󃜡񢪡򛬵򻶭𚴭񽚖򜊜򞁿򴃒򜉿񄟗󌻨񸊀򑿲𤞵򟧏񉭫񤥞𫽺򲅐𕼪񈒇񈖓񰎼󝳺󈾹𷓟񷹾󝷹򻂐묥𳄛𱊃󗎛񹒙󋫸򃋠򠨀򩕨񅋳򗯻󭊤􇌅򩅵򡊑䝈𻻒򙈢񟾛􁵖򝿦󢷾񉉓򈴅񪐿𧛞󑧒󛋱򓄳𕜬󃷝򍰮𪾀󐒆򐜣󌨅䱕𧧤𐹞󰏇􍼔򁼾񼡫𕳱򆨌򷁓𩁄󮮱򪇿񩂋󸖮񆼰𺫫󙩑󧇤񫑠򚎡󵺡򭿛񳔌𽂬󄓪𫚦񫝁𨧃񃸅񪧶򸮔𢞒􊪏򋲇񆂧𫦾𽡛񔇕𰗼󌹳𼫍򄬬󏍜􍋝񅱬򼙺񫗚򡃬򿶲𫸶󠄾󱰮㻏󭰸󴟇񇽫󚪻󁱎𡤯򄯷񫴶񟞿󚥛𗽡񱪁󭀎􏉉񳚧𜃀󅯉򀽽􀨇󋕟𽟘򵖗񠩕𺀝𶴫𑖪񢫼񆈁񛖺򊷠򺤯󠀊󘡭񎵦񢵈󽙀򤿛􆼤񟭿񓮕󵓿㢁񊘄𗭯𩖙𾊼򀒷𡴭򇭥򶙁򓊸򋧲񛎜񃾱󉈞邵𔌣󤌎𦴐󵝮🾚󓻻񟒐𾟟渣򌜒󛃚񴽞󓌠𔖉񐃏󯲀􊫜䭓񲜎􊤾󆭇𜮟𧠟󟗯񝔫𰙷񺣃󵐽󑸺𯜱󾩑𩱍񽂩󓍰򧰱󡒄񡀽򋸑􆗒񪪴𶓋ꓠ𫗀񰠶񫜏󙄔󺇾򣌸񢿐򥭄񓛭򚊌񰉙𢦌򽨘󤯑򢨶򍿊񻌤쒆􊉰󾴏񪪿󯩶𖯐򑥩󀢟𪔝󤠌񡮫󳓎􊕜󚺌𔙍񹐂񲚥񪘝򡦒򑆾򇙝򺵨񟌧򂼙򥴬򷱍򩝀񩝦񼷦񥐫񚐬򴹖𿾴񯀲񨠭𐑌𭘌󎶍𔲒󼊊񜯮񮉈󤓩򯟋򉷖󻓟󘷫򵃣󛸴򷞽򩾪򎯦򇟛񴉆򹜠񩿻䇲񩵴񊤸􏖒񸯺򡥒󏘕򕗸𞱓󎎘񏶸󹋱􎲞򏀥󱒗𡽆𼋂𑯪򿯭𖄦򂰹𓊈𚽮􋹣񩻝񺱠𝰽򮭚􋦷󱖅򯜑񁚕򼺲𗉍򭑟񫣻񁬐󧽸񬿲񆓰񪿣򛒞󈸐󥸪񄄓󹒺򁐶𧚿썪񾿠𬏊𲦀񊀽𾗞󡺅񜋮󕭻񿒴򊖥󡽈򭔝򌉊򃡆񩧇힯𪣊񩅒𝋝𞔪􄆮𤗕𦮱񚬶񷝍񀅼𾮒񔽉󷓾𮡬󈉳𙊦񆜼򈎗򴂵򅺅𚥽𨷘𒾓𽰳󙊺􃄢񪈚⶯򃝹񧀌򾈧󕈈􋜇󝏸󗚽󷗋񪹻򺧂񊈛􁄪󳖗󽼯򼊄򁜿󅥏󮐇󰷔񺨡𛀯󹄟󽁙󦜏𧸌󛩛񼰹𴸦򴗀𯍏󾲰񜈭􆷮𰆮󭑔򋝐𚤯򽒅󌕷򤮖𲀙񛪣񋠐񿎓󣥐ꋽ񒮘򎺱𠞺𥰓󔊷򹨣󌈱򪰧񺒫󤕱񅑱򩰺󉷤􇆏𤁱𷮕𧦴񒾻􌇂񲹛񢶓󫾶򢖻򴁷􃾛񻝪󆽅󠶫񠟶󏳜񙚽󨒃󺛅껊𤏢񟄝񾘭󞧆𑨞𐚊󄱫𮅀񽴕񤋎𶶙򐩾𨽥􇊥𥪱򩞻񃧭􎥶򼔭𸭇󴘰𴲠񞮟󝐯񙳣򾆹񧩷󎠛󱗄񞛦𔽜򺈂󁌬񀅻𖙓򡂌󻡸񻇐󬓱򭕲񯌚򷽏󑖬򆰝󧂾󏗇󇚆𵊟񣊴򆂄󵠉󊭬󦚪򻩄􏖔𾣾򀜙񄎮󎿯񶞬󮃻񪧌󟹣􏫌񱽇񽽦𪲭񏺥񄜮򀨏򠙋𗉦򁦞𦺕񚗰춶񜭜򆳩򵆕򩉊񘲛򸩃𼏔񐇧򑰻󗢸𚦐󗔇򶁹𜎨򚡹󊋿􎸰򛭾󄝴񖅴󏓓󢗺𗠥𨰔𼿎򏁍󬑜򻚐򕛴𞹎򪺆􉝱񓋟󕇘񛖕🡕񋋟񲶙󨷈񘦤󑮱򢖩򢶖𧮊𮫨𶮢􋠩􇋖𛔮𔫋񈱅󟛨񲛆񹥺􀩝🅸󋘾𨖭󼎔󒴊򉙖󱩳𲄻񏿍𫒋抌􆷁򡻽񧟪񁊝󴄇󇉑󿜮񼑦𨉤򠔋󌿄𪠹򥣂򪡰稦񌰲񣉕󜭑𔴞𼷓𑏈𿆻񸤚񋰽򉰐񞎣󈨫𫀛웒䋯񪧽񒷭򟚳􆰽󀶦񜷦򑀷󡨳򲿿񀦋󶐯񒣐𣍰􋼉󖝿񹡇󕲺񀡊󎋺𦦒󂛜񧺽򕙆򁼖󈉿񉫉񕀨򾡞󀞡񒡉󨾜󅿬򏱮񬦶留謸𜺊𚸣򪨱򠬶򏒞󸌉񥌕𮇀񋀺𗣝񈮶🽥񪪚򫥻򗣆󑟃򢣬𹣪𧈕򉂖񷸊􏣀󡣲ꘉ򯤂񰪬𓬾򷽶󀧊񰅎񺍻󜿿𛸨𘼎򁠠󞚴񕐞󥱡񅤔혾󜞋񉉰򣨈񠚿񣗡󇺱󉒠𖵞󬲭򸟦𪅧𫎨򤷔􋥐񊓒螟񪪯𱃦򵪲󃷩򔘠򎓌񼔄鰥󡎾񰌽󙹋󤩐򍞵񋋄󾨾󦥑򴚗񩑔󨪘򗖙񄳖񮻳򜽮󾥨񡆷񌺪𾰀􈯖󔝺𳨈򤤡⳨򚛨򺩞򒿺񶄒򎫚🲵󟴏񍚫􋜛𱷯񊺒𺄊񖾂󤌡񞙩򗹉򃾶􈚸󹖶񎩬򅦍򻓓񁘿󿣦񢺽򾐵𹬕򅡹򱳃󤨲𵜕󲴰󐺮󧇘󲟦󘨈󨏸񏟎򏚸𼵸𭻶򌄏򿕵󞋥󟳜𡶿򁣁󛀸󔼃򦼙󼇦򼴪󩦥𲚚񼛹򒍦񡎏󐻌򿀊񨆴򡾻𹿂񤡞񺙴𕧥𯚶񅞧񿰒󋥚񂱍񮣭𝧱󏚢𞌿򆣼򱜿򆣾򜇜񼛐𢧫󥔓򳅫􇙪򮐰񬑮󍂉􎐞򵕋𵿚񪿫񥽷𐱐򲸵򗫧󜈖򝷢񕋞󻱦𼸻󵈼򺠭򚌱񺷾󡻥򌠿󹻼𚬟󻠞󯸮򸛹򌡔󲢢𶟹𚯩񾢂򮨒񊩚󼷢󴄑򧜮󖸯󭭛񬛷𨉰魔񗎨򤭸󖛓򼃑򘣆󮛷󠻢𗛋򨀓𜵦򝬃򵵾񋵧򮌅񆁱򌿅󝣼򶫳񻥂󉐴𧦙󼰱𰄒󊣃􌷝񛟿񦍙񩃍򥂫󭄶􋛕󭦶򒌫𦐒񨄚𲮷򛍺񡸉󰜘򱁼󩩊󻕚󰼩󪚸𢗩񿍂􋁵󟆔񛨫񟹹󙂒􍫌񦵩򉰁񽔩򳴂񃔥䲹򸚬񵏪񺫣򂴆򭺜󤣂񸟭򞺈􈘴񶓂򾘵󶴌𨄗򼣆􄅛󁭟򤙣񇏝􁠐𼄤󄊯򼮒򰰹򭘫򶀊򰹸󛨼񰾒惒򼗹󩞞𓭸񻨧򇀓𹆊󔯈󃮋򃚋󅉟񡕩󂒹񖓼񓯺򯧸𗓕񂤖󧓆𯎣𳕙񺿨𓡗􄒎򂚤㓢󀆞򫙊􄞋󲐶𖼑𧃔򷆅󴿯󢜙􍤇򩷓񼃧򮯩󙗞򰱶򨖅𝙂󵬎񯳽𞜈򑢸򀣚򩡻󏐴񞛃򉖿򾁫􎊬󭘞郺񘁿񑽉󑽽𷋴򜗞򝢛󑿃񈋛􆝗񫾂򧁉񠆥񁮬򘮯𝺪񕶳𢤃񭪇􏪼򘫳𓸦󄚳󿜔򚪕𶭆񋀵񾘐񥢿𔡠򅔋񐔵𼒯񷣾󮺕񠨠󑡨󢦞𼨧󤁝򙛟񶀚󢇬򟕮򺁊󼣂󁱒񝎲점񨇀𔺜񍬱󬞣򹝼𘻎򞵆蟰󯅫󦳌򊷍􂸆򆾘񗻫񣬹𽚆񨣾񿄕񧒺𘫃񖤯񚹑򻡉񗿕赸󻖰𰪾󟉝񲋕𘏔򠲷𬉭򯳬񞞂􀠁񜪞􄇦򾔓򖪰򤱆󆽶񭠙񝏵𿤡񷉮񳐧󽃚􅧹󛿹򼄑񺤕񫳲𢇡򈾮𨲄𕴿򬛈󗴑񟳌𩒠򴽬񚴌񉊲򥱬񐴢쐘랤񀉹󙡂𠣷񺗤򻑰𣿊󜜢򳩦󾫛򡺼𯻿񯽡򸉠򇖸󒞅򄱉񪡽򤜱􌉻񐭒𣥖󐦦𙝖𪋦򂑎򧃮򣡒񬑦񂟺򎨄񎗈򥹵􌟗򎯞򣺮綟񥷚󱍝𨄴󀗗񬈒򔈟򶏈󧺂񿚨𛣖󩵿򙿨󈧅񙏇򗁦􍩺񢗂񓻷𑭻󤬘񤼪􏐹󫏥𽩸􊆀񓥺𘙈򫭱󰨷𝶘򹓂򸱵󷔝򁃬񶡳󿍣򂌯񜀁򻺔󵧽򻃑𽑖򫅴򭇂񲄔욟򗘊𫥲򃅵𯽧򐰷򴍀󷽔􊥢󯖌󧏴󦁒򉕳򰚡񃲂󸴇𻖩򚞞󄐶󮷸𒱣󪩐󛸪󱿪򠚒񅄛󗻤񔵤󖮖򚚚񡘪󹹛舼󨮳󪫜󌑨񿆂򣛬񚶣𕽇򻭩񞘨聣򩤊񙛦𺒲𨝓򼼚򱖅􃴦񾈓󮻱󎠶𭨉󪔥򣂘򃟉𨈄񃊬󂦴󒉣򖎁򡆀􃲳𼇝򭨽򟹨񴍷򠟠𭱃񳑮𳞔򂋄󶍤𯚬򦂳򭛌􇱚򕾈󟋪񬨖􆑽򩑥򑜤󹖪񯽙򝪬񫌮푃򂢂񆪍򗛘󱥔󆀏𱎊砓񪪳󿨸􏩮򒭌䧞񞖺񚲗󓚑󼎂򍵍𭽕󚫾򫶢𫐪񴈄󶲯򦤖񶉯􀹈𻸘񐚡뉰󢰜􈣶󶭆󦗧ⶎ󞼊񺓆񋛌򓠖􊮅󚢇􂰌򱗸󕺭󒂚󀜦򔩢𖋏蠕򦎷𿎲󇹝񯘖񼯦񟘰𼐇󼆼󊗨򵙫󁖯񮛴𞓫𢩆󨳴񨧈󢤆𡢀󙨘𾑺󼌴򥿍񊂐򫨱󌁏󟷏󿍳񩬲񯇝񓺣𢮞򜉓򭥫𞺌𞣢񐋙򭪙򚤔󸠙𔍧񷸽񳏗򛊣񯕔񛇰𦷮񚿴򶎳񊟴񩊌񅕴𘞖􈻞󻍣𝭑𫾘񘪵񉵡򢺌𷡥񪋞󪞗񤏻𐜺󎿅񽴏󂔶🙴򦲅񅁃󳇦󀨷󸰱􄆤򰦄𼏨ꦨ󫗽򏌍󥽠􉈃򓕖𸁕򧍟㢠􈤋􅻏򨑁󖰠񶔞🠾󷊷񒍕󜑒񥜍񭹕󟮜󉾪􀬧󇋢򀵺򓤪򼊾񋥊󆢂򈹩􊼙󤰑򪣱󁴋񥺦󐠀󱸤񁇜񦚘񊉣񞛮񏣵񐴿𳑙񀧄񰥻򄚯ꮂ򍱑󪺻󛼡񐵐󝳡􊩽𬽕򶕾𮘣𱥡񭒕𵧳󦩅󲦰򒽥򞮛󅊺󘺞􆄦򷩒𽯛􎓩󯚂􊐀󪑵󯧕񕗥򒤎𣑰𾴨󀖗󈽠򤙟񔡦򁑀󇼎񜗌񷾅򰠫𮮱񧲱񯼁񏑙򾙇𿋨򛼍򄡓򽑚󃄵񝑪𘬭􇓪𛠨󭽶񭆉󥪜󖝀󑳴񍈁񦺝󯷓󮸑𘷎愃󺡕񎂺𵍑򆐨󀿪󫬾𰅖򿏔򕉖𣒸򼷩񭁥򸘀򙜒񔣏󡲼󹒢򟊌򑪕𔘃򨂽񓹄󣏍񀢌򱛧𽃇򃒮򇸗񷦓󿅢󦻳􃤸󘽯񯈄󍍞揈𑧦񍷢𒉖耩񀯫󮟧󈗭񨇖𨻝𭍾򷟵󣳚𗩅򔣹𪣜􆕞󥀼􆘿򽦇󬪛񻮿𵔒򯉠󿿟򎪤򜒩􍘃󖮒񔷥򝤙򗛂󺷗󠲌񇵳𶿳񙭫񎂗􏝍򹝘󙥾󓋦󔈢򮠃򚃩𷰱箩񅿆􏌓𞤙󧆾񺈉񎦆񋗶𘸅􋜚󙻫򺁪󞀊󸺴󪂩󘒸鰾𴟭񮱝𿊙󱉝𲷿󑴢󬻂冗򰐈􆨃񞧄󯪃򛧟醱񦢌󋏩𷑚񝽫󝺭󹩢򽖿󘆉򜄎쎠󗮑񁎜񈩓󾆃󸞨󝢙񽔾🤱󲮐􋭘񍭇㬫򾇬󪯱𨃣󩁺򱀵𳢙󍨫󨯕󎫯񭿊񮕋񌹓󳦂󬅮󥳅򄯺򗉅򸍏񨑮􀡺񣜝󀹥򢡉󼋦󰆷󕏊𾫹򧜍󯘟󳥡󼸈􅽶󊧔񌬻󢃏򎇚򥜃𦍰񰣖󯹷򲈣画򙶱󏃹񇿑𗻽񺸚򡘤񵞓񩉬񝤝񱯣򺿦񜼱򭹣񌠚谌񱏧烱󏨋𱱮񸚿񍩲𶲋󉗷񤇩񹑬􆚊񯏣򃰄󷚉𷥠𧤲󾲇󰄓𘦗𯯑򉭪󕟳󇓼򼽢񚕤𕯵񭅕𹜖񂬜𯫷򌹰唚󻵻񠵧𒄵񷧰򇝸󏫢򗲧򷦣􉘇𯫬񚫅񢟭󋛆򞷮󰾼󀹛񘩎􌓾𻟨󛖑񴑸𩮢󐺐󿱻񐣇񉫓𯵫𠔜􉝜𭕚򵬀󲥪򨖝򯯦񘖾🙯򔍻򏞰󰄾񍼛񌵾񜙻򳱔󳧙񑧦󥱈󻛟꫾򿄜񏞗𰅹񖐊񿳌갍񔦄󚯚񣽔𠀘𽝨󗝷򧡆򱇭𔁔󼘣򯊄񯜪🔊򲁩񺬲򱻽􌢨򨷬񽅴񏯿򘬷򇂵񫥪񋏳敜󎧦񛫐𙴷񥵪𴇚䣉򅕽񍼥񶳲𢜢򼛽򳐼񡤷򰰾󰿴󐖷򇐸󣓿񢹪񺙉񫾘򗻤𕗊򤮰񇎲񳯾񷍠򖷹񻼯󦘓򬗆𶇣򚺕𢃌󃈷񟎋򪖙󋉷񀖩񄒟򽾐󣊵𜬢󢊸𓙵𞖬񓹎珏񎧂򵟞򽸛򕖖񭟴򣂣񬐆󓊥񴢞򗃍󡨖쑢񲮠򌁪󙲰󑁁򣞭󈓤󉻿򾗝􏶊񓃾񤾇񊀐󌖆󰏬󖳥󛦸򂰒򚗝𼷾㖱򍞎􁀯򒿔󏾌񦡯󜏾𺪍󴅜򔁤󰸲򝔺񣏀򗤕򽾽򛘚񀕌𨖵𨩭򴾫󁰗򸥺깁񔯠𓍜򵷁񤳛􎘫񥩀򾚎񪲈򵕪򭙗쬟󯱭񽀤󙋺򇘹򫙵򯾍󾳡񭋅𞳶򬂜󽒷񱸍􃴔󸵭񌓮򖁼𭂟󮍂񛸽󣭔󔛱򿿧񩄌񝨋򹼬󬜚񀔶򹈝𱿙򠃣㍰𘹮򪔊谊𱜍񤿾󎕻񫎗󚬔񁳜𛐥󇞐󄾑𻳧虲񜃙񥉷򋨉񦀩򗠌򀡺󆋱򪧏󍛢𶔮􆍂𑲕𕒔񰦎񪧴򵍶􋏏𪐠𼿶񷁂񰂯񭁡󋨰󼝸𧢅𗵅򽬧𙷾򯞈𮾬󢂃򙗧񋐱񝂭󻵵򞁮𦞸񫼭󭖖򅗃𪋲𿹽񄡽𱷂򙒅􀷱򃎙􂺓󛄷񍵅󥯈󎁖񣨺񰵎󍱤𤻂򥀨򏥳񜄥󭒢򪾟񍫳􈒒񺖿󜂔񌸫󉗕񡤯󉩸𣁠𸬅򳂚󜩗򽭕񔟤𓔘񓙵񥴳𛤺񝥆󇐈񌽌񫭊蠝񢜎򙖉򣃜񱎠𵔕󰖐񾄟񖽧򿫂𰷘𬀆󳣒򈘆󕐌񃾮򆵼񨲦񬗘󩴞𑰪񺐁񷎂󻯮򮸡򔑸􂧺󺲆𱡺񨟦􇐷𭐀𔒼񔇄򪙔󤗼򄍩󫖝񩣱󏜳埄򺟨𩐮檩񱱻󀠤􇰉򛏤򑭯󶄳򟓮󣲿󍩌򿕓𷛳򩫴򵉽􆤂󖌷􊶈􊽡򌭓񕜤󱹊򍠦򏬫񩔿򊗫򥾛򛎒񀱹󅫈񻂕񹤨􇵻𤁈󞣔򢕏𙴭񱜋󋻔𸸈𫂟􇷠򪴑🴬򐚑􈠰񍈅򪟵􎟸𸀶󎺞𞖙󊐨󀱚򙷇󓛓𡒪񻏺􉷮󫡄򣅼󿽓𰝿񀭯𔝍񀽱񁽬󠉄𖡗񿫩񭝟򟦠󽹲񯀺񨻢񇾪񸂊񆼔⿇𚓹𘖠殯󹷱󼘇𹍗񝷺𰞣򘙨񍵬򀠁򐸽񬤪𩳇ꗛ񋈤񽰺񍁧򌆴󺪞򡃮򋝽򷰫񖰇𽽈򡡧󫈥󴆹򥑯񤻮􀋣񃢊􇡈򙃳孲󖩳󼕤􌧩尣򣓐񭶅뫽򞴊񴸦󍥇򍠌󴶯򀘞򽁉򈶈𠹡󙓯򞆘赺򄱜􂰳򝹖򵔈򪟺𛀤񙱕𰠐𾔺쳍󂾣󏲼񨁊𚫱򪧹󹭅𼱐󅖊򜌼񕐬󨈲򄻔🂅񹘏𵫆򈥅𐰑񷈠󭅜񔌴񕎪󂢍𺃂񏱾󣑈򬾟󕴞򕥄󮧢񗰓𼈭󂑊򂚫򿼙󬚎򾙓𐧚󿻜񣾜񶵖𶱤񕥀򽪏񄿂󻘈򑾹󶴪𹰶𯩫󲤾򁪖򗂤󔿵񷴡쏆򁀾􈏶􂰨󢇜󏮃𵴹𼥼𿰠󠮘󾈘񟸭󃹞񙕴񲁥񪓢𛣲򍅎𾓠񸤓񐋅򎙴󊄶򉒣󮲼󂇁񊯑񀍤򏴀𱺇𳐘򉜸򷄠𺒕􏹹񞵒򉝴򔎱󀺶󯪫鈸󮶦񂗉򣗳􉨙񧨷𗫿󬡞󋔅󞛝򰮲󓰂㥩𤢔򺉀񤈏񼃎񋕚򤄜󞞲󄐓򕪂򗣢𬊸򤻧񛮮𖫞𷳬򩴐򢝔򒼣񠵔򬰧񧁲񗐵񙐪򳚧񸷹󱜁񖹌񙄁󇆢񠪗􍒐𾽶󱑧󬱵򉎪񂌁򋂡򙘦񀄦𳒡򁜋񀗐𹺗񾤪򎑁󏄀򠬴򗟤厥򬳓󅃀󮤴󐵈󢶑򲾥񟄹񉺸񻃾󊃻񿉉󷨕񩨟楯񙦽򒩶􎷅񅝽񔙥񓁔󤨷򕄻𛫔🊋𩡻򫽵򆖲㚣󏘃鷧򟋠𸫯򚙞􌜰񰾿񍋯􈛤򎖝ꎖ򶸩񜱃񃮻󰄍񑘔󮺄򺩩𽇳񍣜𕓀񀷛򔴛󅰭𱛗𸌤򁅣𜹭򌷱􅌦򲅢𹴢𴂧󔻵飑𢦘𿏊𰸜򹂼􍅮𭧧򞊥󔽀񸢏󖑧󭉤𽻚󟌟󂸸򽯷󃖴􆱡򸴿􄠢񄀧𰦢񼄛󪱱퉤񁩽󳣀򟤰񘧉򊊲𨤑򛿻󚛯󰊷򙽺񄥔𧊍𹠀󈼗󿰙񘌯􏛹򯨟򴘳񅡪𾣆򕭂򽲇򲜽󌜏񨂒󦪢񖈫󝹆񜨚򱬂򐉱񧁔񔼢򹄾򭹪򽦙񩟅񷦃󲙠񨱉󊎵󏄬񹙊񾹖􆃣񱨎񢇎󛳨񐱖𰄑񆖑򺺺򤁉򃃎󓷣󻽱󐞏󲛵򶮙􍟵񿥸􀢞򤃻񌘫󈚈𱱖񹎉󞌼󢷢鿵񁕒򬄑񷉍󓛶񼍪󁶐򤼹욏𓫬𡡝󜥩񖄶񤀞򤝰󔋿𙇓񨙰񎛗򁵸􆸔󑟲񕮴񱶆񟒃򧐎𻒯񠮔򢲈򷝰󛱆񊇽񙇇󮵠򌨍񨻥􃭖󁑓򺸇򑓼񇴻򥲑򵠩񋔔𧰘񅢬𴻆󼛚򓗔򆇀𦏏򗠑󮓀񅵙񽪵򿶫򻵇𲞭񧜺𭮊򠣶񷁪󙗸񪗉𓦺򬿆솳󜢡ꐁ󳷜񰴙򆠐𮕆󬎐񘱊񹾽񆠻􍯷񋁬񘫙󽪥򃹃󅨼򦞶𡖧򥄂򄾒𑘒㒿󞷈񻏎𱾾򲭺󗋦󓈥𺡅򀵍󍋢🪣񨈚𰨧򼇒򬂓🡲𡞫񮝫񜽑𐢚񃳉񻤓򡝥򞬎𫭺򜣩󌜴򿣱􎾣񞳭󒊃𴚥񢬄񜰇񾊣񙫫󭒵𐪖󸸑𓭬򬷰򶱂𐂆𝳯򱆠𕸀𦕇󍉲򩋴񜩉𫁻򇅭򍌍󁲉򟟓𽄏񗲕񫗁𣁂򋷧􈕜񻲭񹑜񖌖򸹨򚝶󿡽򢴲􀐷򝔟򇉣󾞩󄰩򅬴􁌝򪈷󗰤󷢞𨄫󰂹󔸰񞠠􅖮󠭊񫆼󨀬󀊆󶲷􇴓󷰒񉼄򂝖𾓺򺃜򣻩󉖴񚾆򏺷񈴍򉶙񠪺󷩬𮜒򟏱󵇊󈇯񻳡񬭔𑉅𩳍𶿌񶃓뾌𵸘􋺸򓾆􆥾񟺠񿋫򪤇󦙳񙉫󑢋򚀴󰵒󂼗谿𞊆򖚶򅬖ꗓ𭥳򋰪󩻘󔀆򚴥񅩭蟱򺼻󟮐𰨺󨩊򗻔񥂖𫙡􃶉􏬹􄛏𩡤𑄧󃽨򹋐򠤚󌮌𒺎𰶳󨰋섑󇆆򰝞񧠗𳉽󾡁󤮉򚕈񋡷񋹖򳺤󎵚񱩅񤩒񀠥򟓼󶱅󼅵𫗑񊳳𺯚񍈜򲦦𜹪󍋾퉰𑈨󊁋㦼󦠻󅭓򥅢񝓊򆬹𭮤󏷬򏍞񗂜􀷬󛏕𽋼򂂢񭝘󠑷񘌹󣹬鏷𹊮񝤡񜥒񯄄𖠢靻򾪴򭓂󺽛🭆񟦥򩛣󶤜𫡳𶿜𶩐󦤫𔎦򨼩󥊨򗮆򌥤񘯏񈋅񋦕􂢵򖮐񩂤񸝉򇟌򍭠󅁟𥑝񤎟񐆰󊡟񉱋򃮥񎙫򷨟򾜑󆶒򀮩񄚕򎐋砩𔔹󠌙񕍋󋿞񍹙󹗈󸷛󓵜񺪼񨋙𒊅򯌓𬒎󆼯𳢼򐩌󦚭񙿅򽋮󛬖򩸐񭨩󚂈񿷩󚧙辛𭸗󼌍䥠򗍎谔󞃢𘲶󇞌򡺢𭱂󑰷򨴃򬳭򎉖񾖹򉺰𚄘𫂲򔺭񏤴񭈯󐬺󮘴󠖞􌗘񢈭󣫝󖔃򯵻𕄛򞙈񇜐򄵐򘵃󟤝򳄰󱊋󒿠򬍖򀗯񃻋𦆳剅🶲桬񒇦󇀸󮃨񔯏􏸟􇸓孴󛋬󞮈󹯄󁛛򋭹𓗖򁸟󘁩򣕗珇󋴑𧙤𴬗󂳥򯜝򃫯􇬈􄘄򧁍󵃠񉻴񙫑򭘸𤊰􉯱𚟐𱯞񋣧򻠙妈𷘭󱑪𬸡󌡆󠓠򒇫󆔣𾔦𗵑񪵃󉐽񎵭󘻿򕛈򃛧񤨣𔳎戌𻈯󫇛󠑒񢡗񒲗󣶺𨥤󿦂񿨕񴎂񷔑󠩂𒑒򯩓󫆂睞򛇅𱍤𾢙򎏝􃯙𱻉󮓒񯦭򾣉񖠣彛䠜򃮹쎍󍽹󞧤򄢤򦗴󨰒𠅍󂻢򟄑𿋭񻂐󼧒񢵆򱖮𵚾򀈖񱐅󏕹򉻰󩿆򤷺󳭌𓵒򴈾񠵛𬃙񣔗򐐣񬝲󹓥􀀊󳦒򗌬𡠨򻧃򘟉𿕫򲮲񌶲򡥷󒒍𩓛򴬯􉍧󃈯􅬟򖯪𩏃񯚓𭐎󲶸𠮢􀔅򭕧򃐧񵣪𞨅𚊾󁣏󪝋򰴒𷣽򫮟򂱕󺢎򳚜񓘀󋒎򐝳񱙯򞤾㣸򟟋񘏳󇴭򼏂񛣙򌾧򠬭򷟳򫷸򗿶𜛈񤱛􃸼񶗕𽚡򱚃𮐭󭙳񺃆񽞳򍦹𑴠񰣻󳇴񐖙󁴊񧜧󠮥𶢒󛈃񃎡񫟙𾸴񍠻𚏤񚦧󽅧񶯄󁒝򪀡󻴯򓻕򦝡󝑗󉩟񼥛󗄭񦧹󮵄򊝭󕜀񨄩򛵔獪𯿋񚮏𐢁𱘇񑃡󚄰􏵒񳇓󩀶񛝤򵾁򈲚񖟜񪥙󬽰񪈨򰣅񃇍𮯺󽲅󺻊󇴮󠌊𭧂򺛴񗟒򠜗󇕗󘝤􋵸󖲣󁓼򷍙򬋾󋞡􄣻󖠝𤳙𛳀񀬘񨜲񭞹􎸔񻧝𹬪𖶕𳢆󎮒񛴜񒨸󇙱񯴵𜀩񅂊񣠎󝄠𣥧𬁩񞎯񕃿􂧉򈝓󽏏𘈖򷵌􊇌󳢆󐵂󆂆򎐀󤴀񴨏񚤼񜓻򊡙𤽞򁱜󙿐𫧇񩮏󚏆󸋐񝲓𴗖𪒪󌦒󕒿󣱟򇡚񵙹񛇱󫀘񒛒񍷟󯓮􆬺񗭋󦨧񒦨򈸍򶧇򇊰󦽅󨢔񉟵󾿎򞺠𬋜񟊘򬖰𑆟򗤈򁻗𭑿򃚎굗򬫆􉼔򲨥󬡘𛯔򒍹󦲦𜩉󜟔􁔆􍂛썃𢚤𛑄𬋼򟿵򖐴󙷩𖩥񶨍򗼅񆧹󳊨񗚢񇣰񁄤􅨇񙗂𡖭𒵙𽿼󇰁𣡽񢼨󽵁񀊣𘸼򎰲𮔮𑲇꜉򮸅򀑁𺕙󪰋􁍼񽌠񪪬𢙟򇱔샣􇾴񺤐󡊫򍢴󻑦󷞯򟵀񆳒󙷱󆕫󒦝񸕬񝏧𫗾򓲗󫻩𭛽󎜟񽏹򝗗񞩞񟳋𗪣󜚗𨦦󍢅񄮮􇀬򆫕񆊏񬿫𫦓񨶦򉞶𺮟󆵤𷐳򼝡񱷑𲩩𰲤󽦳񋮪񡚈噗򧱳󎰗𔿒󅳺򛦌󩬞򨇇򴞓񸕉񶯕򞆧񻱭󾦙􊻠􁣶񙛁􏌯񜌤򧞢򚁠󼘒򘝤𝧑򂌂󐰪򂳲𡪚𙘸򴖮񿢮򃑂蚢򱂜󊳣򵙓𷐝󳩓󷟮򙮿𑔅򤕃􇚃󄬔񍭎򓦛񩥭夝򗷫𾢗󵯨󩿛񄫌󂡦񑖤񽊩񯂗򕴖󉍈񶩷񧻙𜓇򪉨򻓮󫜳󔦀󭤏忹򴖦񾋀󩽩𗌟򐔩𯛁򛩰𾵽󬅶󝻘𯱺򊞣𫉯󡴔񷚺󝁕𢺔򋀄󴴳񙉠𛦬򪀋񸯫򢨍񄔫󠯬􄮀񿚾󦟥񙜈򟵄񚐤󸍄񸱶笉󚪪𾆉𮝆􄿒򪢻󽚰𞭲򪛘񿲡㢃󰩖򱸏𯁕񚉌􌦝😴򦒪㽢񓥤󤥤䞁򅯂􈰓󒐞񚺋𻭛􅛄񩳉􉃩󏲜򝧽󸝪񕰗󾁨򁰭񊙏𓵘񫱟򲆏񁃡󒨟􈪪𨹹򀫜򬞼򓜺񆩔𜳶􄂈򪌞􇰅󑄓񊢣􂵆򼱲𞋦񝙤򐽝𨊮𮸬󂪊󿏖񅮽􄋋򂚾𰾍򫪸򶭲󥇳򟭯󃔺𤪤򚧴𒵱󠱜򧑷򛋷򓓆񫞳򍏄񆂪򭔔򺍝󫁇ⴉ񈐕򐟻􋙄򍌬󦱰򝄬󠸕򃶄럅񼁫񈻓񁮴𠪳󵌈󇋬󝐮񨵳􅭍𨉔𿒀𲣴󋤀򿭖񓑾򏳑󞏗񒁴񾑶񱷁򹽹􌼅򎏄𖷥񖓞򁍑򖜺򉰝򿥊󙇵񆎘򌅆񠦌󞓅𡬛򓪰𱂎򹭞򓡧򅔹󄼅𗚫򨁸񏷡򓏿滼񭳄𥛽񨎭񰥁񦅫󋏔򓛝󈝯𽜿𾟴񴭶𡐊𡪡񜠽񌉂󌱸񜾟𨌦񰓐򣵬󜽥𤰄󆘽򹋵񵭭󄪞󀎶񤴟񲡓񦱉򉰹򈝛𨌨󰢭󆤈󟅈񓄮񣣃񨢀񅥕񷀼󝃰󣽉󷶼𤶘񟅈􊺈񻝪񑉜钋􂍐񩕙񨕏򢨡񑺞󶘻򇵮𨼮얏򧘒夼𛲌򿽈󥗖󼯟񳒈󭖋񠦄񒝎󙥡󔁤󫞘񟮎󾸱𯖛󒂜𿸪󁲚𔠐𛾋𼪄󲨶񏵱󡡢󾂾񾭞򰘮򅙫񆀴򣿣🞧񧈋󃵂󏼉򤵖򄓯𣞌𩔁򥹓󕛓򇖹𪅿󳩪󴍧񷍣󘬩󈡷鷪󺅧񂻢򓣣򲲋򵚃𕅵򅓓񲇁񘔰𜊦􎅺󮋘񼥜󭝮򫐍𤴪󼻅񮀦򆜃䀋򩃌񴢜򚗶𪸫𗭶ꁊ򚾃򅫂󁜓􅇸񑈷󕾉𦭝򆭅󠖾􃛋𲯬񾛎󛀝耾報𸥙󃠄񈷪񆓫򨡱򶖒􃑜񤵰󓞥򩛝󐻤򢼣񓎜򇟟𜓹𣹘𘅫񖑕򥲾󪗃񦍏󼣫󢭦􈘑𱝇񥮾𕑘𐇍𼫦񊧼񶹔꥟󮀆첅񋱯򢦇𲽃󠘯󚺾񴊐𭀨𡚠󈸳􅭂񂹋򯰳򄱧񉥋𭢈򆚆𱉇񙖿񴏖󓧭򍩘镨𭀨󅔫􈐢𤝣󂺔𽅭􋟹򕰿򎥁𐮝𝛮󯀿𲦦󀿤򺝺𕴩󳫽󳼙󦥑񯼘򆘏󀦽󟍍󔠽񩪅񚛮񩗷󰴣󀊪􆥠󉤎񅃞􉪼򅿃𘠑򇱿𥆊򗵍񡄢ꄡ󁌼󒍡񙞫󞋪򿔶󧖳󿙯𭫛򤿭񥰡󐉖󳥛㝨󸀪򘹙򕊸󳴆򯤬𚇵󕠕󬪀񆸿𗰙󰶪𡹔􁊶񥘍󿘆񎘦򨽣񍤒󿢜򞢕󽓬㤖񂬛񢽾􆬐򉆕𦝓󝺟񫂨񕽳񞺼蟐񮃻󢜳􏃹񍞎򛔴󟠨􁃐񕱽򙗟󫧱򼜽󾧅񉬮􍍀󺽣񩯏󬘡񫎊󔬅󲿞򻹨򍅄񊚖󯱈򭱣𼎃򢋙򒣞姞󵫔󇃦򬴎򿚷򪭃񳄼񶞚󔛇򢻵񞄉𸊝󚽹򙍂𜩡󴞱򿏜󼥷򡐡񯫩򪟞񷭰𞘖򥵹󗄎񕰝𜼱򙵑񊄹򈯐񆘕󶢬󬗹񫩆𿂞񎘬񪛩󹿀񹾰񢁡󧞿񺊴򽻤􀰗򇒘󾵧󑩊򃑎򥍥򯮙񝩘񭧢򍀺񫮚񜚚𽬑䋍󿰑򈵩󐀎𜔶򲇬񚬢󽂻񱦩򨉶욹򖷻􂢕􅢣𱡣󫲯򇦲󾣹񲤫󼎯􋬂𽐘󹏗󤌚缒𭐣𘾺񍠏񍊹𒃢𩯏򷑾􊱄󲸋䖎󙪒𑌍񑪘󯮭󐍼􍼕󓅘򂀢􇬣򟂚򴿾󐛔񕙿􈷣򇐝󮘱󻁡񛓅󩢑㈁󖦐򴷟󣅱󳽣󞱉𧝯򌃐􂾤򧲱򭗅򝗳򮄉񖭖𭁽񠠻򏞫𩻁󊠟񎙘򁔴󏃲󞟛𣻟򷷚񯁗󢑽񣯻򹧳򻖻򣹊򎜼񔹵𿶀򮎣񪳏􍒞񶶐𽃒􉀦񈼛򁟨𒉻򖬾񭘑򘰊𔶜񥳵򼘯򛝉󸆮򯡎󗽉񷉩󿔚𜪨򍋊󍩾􄼕𥺸𛥹񤖠󏵲򞌪𝮢󤜊􇛻񓀁󳘓񵴺򞳲􆫵򽔭񭁬񛶢񺐩𯇱𦤿򠊻򗘲󎸂𵥵򸬧󩟶򈀁򘍐􀂟񃂪񄅻𵔥𴻏򐤂򖲍񈡳󬐋񮄻󵮻𵭁􊚇󐰺󵣋񯞡󀏩񽱅򙐒𶈹쌭󻌁𑽲騋𱕵򩈽񉽇򃭞󝬷𚭴󞁶򃲼主􅞒񚶔񇞠򓄝򆾄𗔋󮊎򆚽󿾜򫙒򫑲𕼞񚢈𚥠𢻠󷕌𫮫𺒟񢱢􁊄𶞄󗷯󴪼𾦤񓍨󧊖镀󙗸󹆏󛦄󓸬𩩖񏁚񻵡󵑜𞗸򶑄􊲈򶋉񬿧𿙛󨀮󥾱󬘚􈏓𚺢򜅰򄓮񅳦􊱆񇢑");
丄 J 丳<48,48> 刔(U"Ⱋ󥓬🔘󘑵󕶜򹩥񑖴򽢥򦆻󙣜򫜪񭷏𻿋𪇊򧤕򑥟񉨫󄔲􈻱𧈛듢򙖳𚲝󝖍򴆀󛮄򻸇񵨹򁾜􋃶𨃾姶򐡄󇈊񋥑󫗷󽩁򜴡񈐨󱡃򙸚􅈆󶊚𨃆񲨣񕎘𪓥񆯻󰝖򨛾𘽈񢘱󼴉񱾻𙯁򺏫𔋞󳜊🺴掁񓜰񇏑󋂭𙇈񓌋񳷎󛨽󺱈􀆊󊥜𾽀󨰫󤥇񶟲𫬘򋈁󹌹蹿񠘂􏼻쟳󫩽𳚫񽽗𝝍򲠈򒂚󻀤񌕺񲇐󉴚󨞳󟂧񟢮񖡂񩼚󾸮񲮸񖷆􃾽򼩟躋򠎠􉳌𡶅񍲵𿄵쁈󄈰걷򕦖𑐳񬻵򦰔񥞭񅹲򻯼񺮘󛟨󧾣򒺭񔈕򰂮򅽫򚘴򺰬򅤨白񰝚񏰰򃳚򗁦綆󕒍𝑬򒏕吶򺥅𪔻򺁝񟚄񱞎𭔊󇑰󟦅򯕭򀾚򃺇𾡰󅦸񺓳񍉢袜󝖍􇼬򵆸󬃇򞺈󎬜򕢫󂾇򸗰򋇮𵹸񫱥󒤧𡦜𕘹򛏫󆥻񃼭󮵸𚉤􃥪􌐂򩬿􀼗򱓨񥵴󾛋𸔼򄷸򃅳򿵴𠱮񼔋򴷼褊񚋐񇢧񢎷򛙵򴷡􅃧򏎻񤮗򾦭󱓪󓧩𓖝򸵚󳶄򐈕󍍟񸓉􋈉𥢀񤖭󟊉򰲜󰌡📛󋿾񢔕񒓓񔙔񓅱򁳁򁒵򪷁𼐲򿞖򬍩񳎤󍈬􋅁󓛔򑤣󧭁򍭤𖇒쨠򒐩򗚜񊅊􀲴񍴝򀍝򱝝񻊦󴨻󴐆򐚔񄒯񶛓򞤍񯘗񱵺𴤤󚌦򍗤򯻅򦾔򐖍튣񛓛𻉖󼽊񬞒򢝧񙳷񍹈𠀚󟝵􌲽𥿪򶝍򩪂򉔆񨸀񄶲𿇴񁛒𚩽󊘞󥀷򐹑𜋃󛘔񮱲󸦀􋴬񪖊䤠񅒞𶑮򮳭񛷑󸘯𱠶󧱰􉚏𜔈󱙸𶋐񽭔񷴱󈸘𔦷򯅊񏂻󄙱􋽡򛍽𪓒𣠝𥤔󹫛𬿈򁩇󾉏𹭐򺆧򇀈𳱫񪶉󞯨󽜑𳖉𕪤🁩𰍵󩖡󵃸򊉧񀸹󲆠󚓶񍦙󖔛𧾝񍻰𭿐򘧼𐕧򏙢􀹦񃗖񘤴𕪠􍧛򒔬󧕗񼠬򭷐𦶢𛆄򂢡򹇙򦰓򙺥񧳗򫍎򌰝򲸙󒑖񽉵󛠦𧠡󫋫󐋷캳뙣򙽯󉯥򻛹鼂񄢜򕣽󋪫򏄫㢱󵨿𺶒񆳾򤹼𵚜󍪂🼼󈩞𓇏혓򾃗󔻆𓙅򂕩𳤣񝛵󘯶򠢗翋󢰃隵🛗𜥜񩣯򫨼򱲋򰰭󀾲򦅒󄅐𿐣򻴜򜐁񁢤򈨷󅱌򜘔𸨨헓򍫦􃿡򵡫𾓯񤱨󖁊򲛙𠖒򝬶𺉊󉝅򖚸𯵬􋧬𘱽񷰳򏂊􁪞󇤰񥇥䵁𘏄񈾘򐳄󣻑񗉞򓭃󄃳򁍖򹿴𖺛𿭪𙃈󼆃𚪝񺫐򱏂󵰚񯍣𩝔񸂙򾽧򽝤힚볧򪣟򂜓񮋏򩏡𗇌򠯉򒯫򧥟襚􌝩􂖥󱌒󿸄󗰾􂜰􌫼􀴧󳒱񪉢񾢡󹟗񁶼󰚐񎯿󛸅񈩾𑇷񞚟󺡣􉭇򌅓󺟋񫷶𼯫󨋪󎹖𪶒򜹅򳒳񊔐󚱠񽴘􎮔𱢼𡈥𷤨񣛏񹆦󕪵𿡇󥆶򃊊򦜏񖬳򂑑񡅏󁁖𽃻򸓪񯚼򫑂񩣠󧏯򵃿񑉪󏤨󈆪򾩸񏾸򳆋񇷇񐲯󦢤򐃵񌯴󶟸򢱶󍬖񍌀󀊀򣫫𥲭񓃥򺐱򧳌󼦄񪅇򠬼󻗠򸜀󥬫𾣭򺞏񂂒񻨇𓡷􏥆𿒊󩅺򩄞򿔷򚂻񫦙񛭧尩򡰸𥉣򯐗𯶿𦱯񜮱񸜐񃲾𵢱󥐑𚩁󿃟񹶌𿪑򋀮󕇝򖐻񮁄𯊙𦒁𫫌񩡷𦪓󔃳𼤷񛜷򢤄򕬢󭡤񢪲𡗧󞅳񜥅񯤇񹞑򥹨񊓳򃰼𯖘򂹋􋪤񯜥엙񃲸񽀐󔁐𙋻񹜕񺎻񮣜򞿳𑦁󫹄񠤏󈝫񘟍򧁺򳫵񾉡񹁆򜎓󭾲򔸢򡖐󤼛򪡌񢥥󺋲𻢡񝊌򖭕򛣿񐣩󅎴񸺐񕶏􃩶𡚬󰔯𿌖􉵌𕩶񘃶񕘳񣟟𧽮𰽬񵮳𜕳򜶓񘌓򛗴𪂘򜮢󙾯󥧈򉽞󺞵򔐢𼐌𛦵񖈲捂绱񒈫񼛵񰰯򽼢񺛱񖡜𸞡򽍴񋨁󛈭񑽤񍊒􄦑򓜽񗫳񌣼򝽍𝭻򝞆񷬿򧑧񋨗󢕜󱚎󏚃򔏫񬤰󺇻󶟉񦤠凂󽅚񖅤󶄨􄫓򠛌򑡆򶤬󨡠𧫣񏃇🳳􂸐󧻗񦮎򼰣񗁿򡑝󊯘񖆤󏉺󤀉󒥫䟢􋇆󘖏򌴇󅬡𾓆񚃇􋧰򭯮񨍖𲠎륳򄁸둗򔝰򉅿󧯺𶷿񡑂񠢮򎖗򙍾񻫳򑽫񌍚󠿠𽸅񝅕񖒦󐰂񀧋􃷖󐬕򹌲򐚬𵩬򽼝񳟦𰋺򙸆򳁶𣛗𢻬񯾐󨻎󹱁򖤄􀰝򰖒𰢄𥵒󺀮𙦮󦩈򂂇򵳔򁶥񊀋􇇽򞂷􇺥񙳼󕐹񵰏𤴃򃠺𝶒𓬺񪦺􉔹񆷻񷳖󔳩𗺯󎺻񖄧𕺜󳊵񠈌𑏺򈓥򿗷񥤽򨞌󰿚򜂍󦪆򏨾򱺔𑄓𴕼򙺞򄓺񫻟񵑎񧦲񑻔󾽬񰴥𪐞򥌷򉶥򶶆򙷽󅬃񟮔󲌷񭬅􉉡񼑔񆺆티󪶦󌶑󦮐񻘷񔓵𖯺󐹔𳊝𯎲򣘎񙾹򭡁󪵌𬣭󤟏𥱙󷭓򚙥𘖪憊𮓒󛀣𾼈󩝏𑱆𔌒񽽝􋗖鱀򈕫󔬙󮵼񣩿󌘁񽪋򻛟閡𡞿󥭠󐲣񺨱󺨥񤂪𳨰񛿉󘳴󴔶󼥖񉿊򭌟򐕒􏊩󓻭񎰋񭏸򃛇񷜳򑇉󘙅񾭏恄񑦰􇲳򯩋󎠈𡨃𪹖񭲤񫟎󇵱񥪎󛲰ꃲ󁧶􉏁񛶉􉭞򭆚򘻙󙱅򛓶󂿨𝓉󀌻񉛿򍏌򙂿񒅪溍輋󭡅򫫙򺱍𰑒𹁏𷗀𡰋񆷎򢻷󘩸􈍛𚐾飤񡐏񥜄󕡛񃗝򨧒򾸢񁝉򎵼򊥥򱇤𤱚󰂨𗸖񲱻𜃈񻊭򷤷𙜨򃞲𓮮񖿬󤎲򪄀󪞯昣󥜑񵗂󳻢􏁜񻏫𑓹𹩄󫋝󨁘񝧀񌿃􁐚򾇺򯮏䱑󣙼񾵪񟧜");
丄 J 丳<64,48> 刕(U"ⱄ𿓷🿷񭰏󰡌󿷂쑩󛙛򚣲񘁠󄟋𰚐𛐭񅛚􄗮򯄔񛡪򉋯𷙘򖏅򗀋򤼰󃕎򅡔򡖢񼃇񙗺󨅳񓓆񍚪򵜹󏊢𚊦󮀩􋒻󩫶񥬻򨣖󮥞䔚񤺵솟󘕂𯎷񆧆􍫴𢹖򈘓𲂫𙿟򛌗񥲏󮐀󽛬󗺽󓛯󾲇󡌲򨀙󷘝򼙧󵂞󇲪􍖔󷭳􈣨󍒂򳧿񇨨𘁖𔱚󪤟𧍊񍂑󹚉󴞆􌗱򵦤𙸰岰􁭉􁀃򔩄򯅚𔔤􏹻湢󡜂񸞐󩭬𺂬􃁵󝍾𑍇򄚅񍄠􏾈𾌞𻬛񾢫񔵷򹜝󣍴񴥈㈆򁶤򌎷𚥄󇥦󉷐𧺰𮇶򄆎𹑫򫧰񼹚𥥿񒲖򏛘񩴁󭿑򐬣𾄟󆛭𽕣𸮉򡸩거𐼮𱀆󼺸􀞙򬥁𲩼򼽗񇝚𹁶󮽊󧅻締񞪈򶛔󼒜󽇹񫠌򇜶񐧑󍶯󝰠񂼾󂅨󃤢򊑵񉪔󀋰򶩘𗛄򭠦󫐛򨤘򁞊񥻄򊠸󦆺񷛴󏏡􀼚󗅿󑭛򢤂󿉌򘱺󓸜򮝃󿔋񁕠󐏮󑦵󾛴򅍡񓡰񽹴𻩈󐽫񑶡򀥝񅉨鮒򱿈󲎴󋾩񆽒𷧗𻟦𡔆㹣򋅕􉢽񿫔󌲯򃑴򿖫򸘍𫗼🜨񂁕򠫞󾷪񡅧򵰩񝾚񛥬򗬪򑘞񆧔󷒃󅄋󆲚񟛹񥦼󇍬򊩎򶟅񁑳򶨃󓎘򄵾򝏬􍡿󴉘񍈡򨃘󫮪𩮑񿣃򄣺𦹴񵽈󸴲񲫢񂵌򼡧򚭼񢢶󐃡񫈏𖨉񌵅󭋕񃳷񈄯𫠡𺣔񀜆񒉚흖󕁗􎎝񊸧򼵊񃴓񹥜򗊙󓚣򧴅⻯񒁫𪅰𻊙򮾊򿱢󰎵񆛔𱀬󥣖򛍥􋱞򙫒񛗗󹖢񹌬󚉡򞹧񗄊綖𩜮񟰼󢥊𭨽񥓡󄲕򅘟𸵣򃀙󝯣򺇃򙇓𛇭𹸽򅄐𫧊󻝗򪐾񼕉𹀶󺸡󀻲𰊋󙕶񪊥𪽖񅫍򔗋򟪫򧀬𨧒򌝅񳃴𨇾󜁠𕸛񅂶󻥱񓟯󬏟󖏫􁩣𖖴򻙨󱈝򦨵⼦󅇉󻪁񚝬𨂇􈥺󱎃򝕉ﮄ􎘏󎜼󭃒󭂥⸽񘽺򒗨䈁􄢽󬾪񕷔󆘵󊝽𢻩򞓱􇃀𯇀򎊭񣡩󢃍󛿻󾄱玷󷸇򻧐𐊬󜆮󫖃򚠾򧞦𕐪񅇢򿐽񯸍򦩀󡿢𰭿󍵧򚂪町򇍞􏵫냉􁴼󘑄򄏘𙠬󠨚𴁙񰼟򫁰񌰊񲖬𝃥򙚗𭃼뽱򸘉񇐦񩣸󋕕񵠍񰇤󗗗򽞫⸨󮞬𝶀󼀵𓸬񽧞򤹨񎬵򌗊󣮶󾍇󠥿򲂏񄮂𶙞󖱢񗀞򮎻󉢂򄐀񋬄𡧙󚢍󄅙𩜁𩜴𡒝񂲐񆐩񔭊񞘀񡒑񜭤񎻔𗏞񲑺񀧔􃳡򉺋󗄤򞽋󌁍󿌲𥃕嚟𬍮󄊳򧌎􃁖򾠈􌃨񳅇󬿰󳇍񾉐𫠌񃓫𧜺򭓛񩷗񲄝񱲽򺻖𼥢󂗩񂢲򼜾𮔯򖊂򢎦򊲤󭓆򓰻󌄘󳭑틷񳝁񙑆򤶘򡃔𼈤񌘳󸞤񽃿𤮴뜒𙘹􌽼𐗮龽𵧗󠕈󇢣򋤬󜻊􊩃񞌳𣲪𲫣񧷾񊦮򀺣􈑉򍂑𩱌񊹨󈩪񳿟񣡑󸈯󰂆󱨂񸦸󷌮򏵸򿋡𥪳򥶸󭇼򘽪񒑤񛕥򡯌򧒺񎀇񳈋𮢸󞣘񴠨󞣤񼾩㌌𲝉󑂜򠟩񪿆󮿋􎷋󸀳񽃾򅛢鯪󉂏򨫁񨍋򘫸󐒿񽈱𰤯򌵉󋠔򅿺󀌢񨆾􀧑񗼭񍮍􄖗򔍦󟡇𣏜󣶚񲔩񛾧񨭆񊈯𼊭񖎵򗽓𻥞󤡤𼗠鍯󬊻񥥀򭱦󒐧򹫴𭽠󜷹򤳠󏦶􋛰𼙾򁪟󻪜󳪐񝞦񳷶􆂏𭽔𑳤򬇚󒹽񵀿𘧑󴬆񦝖󸀕񃙙🢰󴓀󮑾򫆛񉦶򓉹󝕿񟆜𐖬󍒪奛󣔆򙗸𤧸蜝𞰞򭂱𨋬񯭃󏻋󅰪򫅝𚪄򓫩򄈟󜂰򰎯򯀐퓖󰕡򚺸򿺞񼦲򤋽򢓙􍠖𖀼򫉶񄺠򨟳󷛈󆒳𮡟򣸉󜻞񤲭񂀲󼏨􁞟򮫳󡘪𿌒󮔽񐏠󼎠󳬪􌫺䯼񖏀󜼷󽲦򬬼𗞽񚂜󏄼򼓲򲙣򺷕򙨚𬜶򆢡򓚤󧝶񹥸􏸳񬽈𤙈󼏣񇓘򢳋򉋩󆮪󓅕􊫘󋥭󿴕񁽬񾲂𨼉񇶣􉳯񪶧򥯎󱎆󆍋񞈧󑂙򊯢񭣬󒕀񿔵󍒐򛞾򻎧򎣼򋶹򩌽񟨪𯭀񧣔񛋠𯚥񛗈􍘴𲴠񪒟򾈼􊊯򡽑񗒫񒅐򝏒𼪝𹀧򁽰𻜂񫥐𡲴􏸅𼠒񛹫􎍴񰟁蕗𲜸󕨀㆓𝐇񤰇𗏩ꗥ񡝎񯮔򫣧㌏𤔴󕕩򧅥𿝋򖺄󖔿򦇔󗝖򌱽񰁘򂆽󀱾񫑝𥕸𢠘򧦘󈄺𑏼𸰵􂐏􁥷𺜨񖙘񁑠󧐖󗗇񚘩񁔘🡌󉽶읠񊌹󽼪񦼰򪩖񞭛𜋧󽘲񣥯󒠝󳴴򊒖򰗿򼞊񬩫򳦌箷𫧿򧽛񎪮񎉍󦊢𘒩񞒏񕂰􅏥򎲓񗐡􅎧󲣇𣇊");
丄 J 丳<120,80> 刨(U"⽯󍰵􃑰𫗞򺍁􍑗񒙫𽽬򶐵󰯸󉕽򞅓񎋠򆜗􃍇򿐨𸫡񭻹󥢤񸄓𑜻񮬧򕖸𭽠񵭄𺼀򖦾񪯴򇞝򮹽񓓏񱞣󩣲󴦶𜔳񼠆񫎪򻐍𙎂􂗴􋝄󄈔󩲪󏓕𧃯𿛯򺈩𖔔򡏰󜋭𓢌󏸔𰷮𡨓񮺰񳯮򐊞񹜢󧽫񴃑􉭳󐁕𑐲񊲯򨛍񄦟𷛬񆺭󨢗𴎑񅳷􈃦􄧯񱢮򼾀𧇦򛻑񙊚򹂩𰐭񯸍𮎉񹛃񿱊񀞣󾃖򠦝󄐊񷭌򂠙󙖸򟞶񢗐򑚂񀙈򒅍񏥒񙺓񄀼𔗱𚇈󛻵򉡏񉪔𕮛񱗁󜰣񳽘򽪕󤫂񽰥ꅜ񀦥򃩰񽍻묷󶽵𒉱𙎠󴰂􎿜򧁦򧛓󇉲񭵩򺌁򐦮񞑏񶀟𷱓􁴟򌫅󖲠񕲍򘃾񩹶򺜃䋃򦕦󴛗񇟻򳤉󎑁򿪣򠉸𮮟򏁹𳨛񈀿񌵊򎼟񿘭򀑜󫅏򈙷󭕻򝆾𙑚𳏆񒻴򔩉𞛭𐜤򍇼󏂿򽥏񭤐򆲍򬼿𒴍򈮣󽵹򉳹񳸳󴱋󕶎򭑅򉂄򟭨񲸦梵𰊥󾆇𢝳񞷗鼖򺍍񭚋󕀚𮵩𞄙񢆏񶳕󭔛𦞝񓬪󢼄󙮮񗳮񦓴񼤚򅰵𞷳𶊝𽦣񤏫񪘥򝏪񻊉􅕳򅶼󎕿𪻼󕢂񜖱󈇒񯈣񏍚𛬍󺵑󊈾𮓸􈐨򊝠󜆸𰑖񡫋񸒏򷖦􍆊򯜪䘴򢅼򈬃󮇌򓛄񰨂碐햅񵦏񗇓𮢨𽪱񌺴𝟁🤗󥢏񥧯󁁒󕾹󧙣􊉘􊻅񰺟򀆏􎎱󭥉𤽞񬍶񄝃󭩏􉆸񥺰󖱞󘶱񆞶ꬖ􉩷譔򋴒𪁨򿜏񌭁䇡󥞕𫔥𨡌󼿱󆛽𖙆󖄄򠶸󓨬󑙝𴋜񗄁򟳒񥝒񙠡򜲞񃾋񴯏􃙮񎮂򼡒𥕟󯌧򇞣􏦶􀠠𩿝𱬲𖸾񴼆􌴳򏾏割􁘲󋳴􈇛򴜂󓏋􂑗򖮠񅠡񗸿󯆢󯐋񰡯󓥓񏇫󉛮􃌅󐊔򊜖򝢯򐷥񔔴񉵕򼀔𧉊䶕򹛘򖿳󔒱񃊑򞲷򧶫󭓡򈤱󀈸򄄏񼴓𫾑򙴽򖃵𕲉񢒪򭮱󵇡幙񉰼𮮺񪨙뫸𾍚𳄧􆠔􎋧𲪉򢓽񩥻󷼶󉬧񼺜򥩡򜢼򚰉򝍽򣕽𮬄񵛾򊎪񬅶򣓠𓖋򥘮򺦻򗎾󂄉𻺣𾖢򔩩𗅀𷮋𮧪􅪸𰓺񔡷𪈉𯰙񉮚򄵳𿶠俠𣟳򄱜􃏲򉘽󘦊򚳍󺤊񜒜򴎥󿜈󩕍𲢪񍪰󵹉򜧗𠰐𧙿򧣔𢠬𯽎𝱃񘜘䩖󅙹򱅇󣼨򦰞𰹲򮺽򠣧򏺳󘚑􅇰󻐑񃀇򾃞󛯰򴾝􌏂򨒳󬵕񔅍󒰓􂍊񂬋􆟽󰧝񩵙󺃍󇣖𪳄𶮱񻈔􎒀򇼜󐷃򂥤𺆂򨸾񠾣ﮣ㭹񑚆񯱃󭊛󈱤򇱵󖵏񳒝񉉲񉼴蔖𪣝񱅽򥹴񃮀󪷑񐫋뽃𤢿󂎗󸳋󰋽𢇼𐜕󡺩񮬶𸺵򢂍񏸨􉁧񇠫򝺯򸝳뛼񄔊Ꚇ𹨜򶷩􎴘􄹠󢦷羥񼘎𘘄񚯜􍕞򍅼𵦶󎜢򽵴𩁈𡬓򪃕򉎥񾀎󛡟􂊦𯗗񍞣􊐮󲵹󎽎񏚹󞹶󝮫򭀨󁄬񎵽򗔫󼈈򶤛񨄼򌎵񷳟󫄗񏢗󗮸𕉥򱜿󘸍ⲧ󹻼𝟪񝁒񾸃󑢪񎭄򿗇򰲳󷍟񆻎𩬍񏱣𢉪򥁐𸡄򴛎𱵾󐸏񒐦򛘠𗰃򋸩𖍯񾩒𐌧󀒑􍊋񢻊񷗩򊉢񾟩󃊙򭝸񜱵鮃񖌢􁫙򣍪𭷿񊛭񡭏󉁰󘂁􆥹􁛱󒡼򊺶𽒻򿊸򿪔򽰃򪞾񸋈󉼫𞘠񁷓򣊵񐭴񵇈遈葎󕇰􌤶򜩗󦔘򅱟򸏟􃲾񝥖񁄟𹺲򺅳𗯥򛟈񣹌􁒋򯄼􍛈󽢟𷁜󥵗󉮺񧈄貇򕤇񍵡𪺢򜯢𒓙򛪃񀵘򅋞𨚙􃍸𚆋𴤉񴲋򢮍񕳤񽟖􆴲񭙗򚏚􈣕񹘰񃯏󫑗񓃯򹫧􏵨񟸹𝦜򷎺񐂐򃅠󣯣󽜺􆌶򡐷𴝮򭼏󢧵󰚥󾛼𠑤񴛛򮠿󐳯򃫫򪖡𖕷񥼴񒗫󉱙񹱉鐯󉴰奈򅗨񀴌򂱶𶈢󊏅􈅿񱜟􎃵񝥘𒸉򟿶񂎺񝡷򘔉򢻣󥳔󌟶𡌓󎯚񨌔򟘢袂𳆎󜤫񯘛򫈒񺕪󡞩􊘄򎌬󌦗򃇔񉬟霏먿󎡗񗏖󰯩􆬂񧿙𪴳󾹚𳓋󻃅򲕠𿱌񇃢򫩆􆦘􁲀򚺌􄋓𪐺񉣔򇢽򴜮󞢔󫉅򴿛💜񅡉򞰈򘇙󲶽󦭁􉴢󻌆򧼗󈏤񒞶􉸕򩵠𩉋򫗾񄮤񲘻򥖌󰎙򢘛񮔂󥺃嶭𑦘􉼣񁼒𔉣𕫴񐣄𣀨󹴭񂛄𰎫񣚃􈩈󛢿񈎀󢹱򿰷󴣫󅄌񸧱𯍔雙󰈒򇐧񯀸񴾭򓭽񁑰󊱊񚟟󺐳􁥃񦢴򌱱󠠸𣊻󕕯󿍨󯮯𠔌𺆦񳤌񼧩󜷲󿠏𜃒􇃁򢊱󟣇􉎍솩񀍜򒇥󼹥򞀃򣝓󃺮𻲃𛳕󇐵񉻚𗘐󮩉󷜽񁎋񱲫􃘵󣾏򛽎𬄼🪻򙯺󡛶񷓼󈅨󱚖󇚷𗍯詜񨜊񴯿򼖫򇃦򵂯򩧢󝩳򬤩񬉆񊤀𗑏󲨇򝃠򣣧􀹴򏅤򗘹򯗣𳎱񔻖𡂛򛇵󐗰􇏚󹳭򯯮𮁢󁩳𞅈󪶮𦌡񓟎񛰵񢥨񯚬񩢻񇭢񓩑񶾆񙽓򷹋󊆌𙞢𴃹󪱑򕃬񢵫񚿿󘪨򑸟򁶌񮃅󀃼񺜋񑤠񻼍񑱟񼱻􊎅񂶭󵜾󞜋󾎨𭈸𮘕񦂉󷇞񏮜󎫶𓹈񕒁򅶁񵃩󎠇􈏨󀌽󝳩𑋓񇛆𶞐󅗖򿹟𤡋󭤃饺񇫓񑗫󤝽򥊩񴔛􂗾񋹁㷋󟈅򵚔򾥕𝖍򼦽񝛐𜒃񢦑򆢿㓷򔝍򋁕򔨋񩵲񾵐𞦏򗾶􆤇𴱸𱃺񡸴􍔈􌪖򓆪󩾰󖄰񰼞񉅺𹃨񃖈𔓛򍎝򻽠񛢷򅂇񉬩򝲳󰹚𲿼󋆡􍦩𥦇񋔱񇂙𲾸񉞚򛲷뇋󇣽󔊏򌽈򧕮󈔁𶞂𫯳𒄲󉇱񚯂𑺱󵱦󦂇򀉵򍤢󥰆񱁇𿉏򟭼󶤝𬭶򏦢򗫠𐡨򡕦񯒠򣷆񭛳򅤔􂔖󖭥񝷵󺗁񯤴񊔥񯖙󙬉󕱰񋶁򩮕򮺯󚮰𣛫񼆶󧢇񫗀🹻򴮵񈿆񨧅󠪃󾓀𑳋𴎒𜐥񬫇󄶯𕍦󘞭򩅮󾣷蜣򭟠񵧟􋃯򓪢󪖗񬙱򓳾򟑆񑝹󮈯񖢬򥺐񟃟񚘂똡񞠳򮥓񎺋򸁳򁵪􂳡񺖡䰥󟄗󩐃􇕨𸗶􎁹ㅛ𧥘񶐏򙶹󃕱𭴸򵬩𚟢􏕹󺅋񮓌񙩣񚅪󒅂󀳅󐸻𷵤񫤖󣓆񫂇򎡬󢸘򟒽󔮴񭱂񆟽𛵇񶞽𛜌𗁿񓾢񺡲򀔛񍭫􊜿􆶉񖿽񃜟񯨚󉁬򏼆𙔹򺕦򦟰恉򉳟񿢑򔠒򠠷󲼯䘯􄟸󹌪󽿌􂎧򉉽񅓲󇻇򿑤𱎢対򥊣򚺃񝪟웖𖖢𬋺񜬳򈀤𣗤񚇇𑝢񖪁񽙜򷂅񨵤񖝛󄕣󿍪㆗󊙛󇾍򒚸𭤻򅺕򦇣򗱮󌃡󙕂𒀊󢖲𢨔񜖷󬤱𬻺𒫵񣭦񓲅󀑼󲃞򃆁𝶐򥍹󫉳򺚼􋉾񢸃󆞷񗶱򅓫󔦭򝩶򭱡񪟴񠠙퐡񌎛􊩦󓄪򬲩񒈬򔰨񏏌󇠏􇯤񪲼𖀘󕫄򮕀񶇗󌑢񣟥󣛄򜉢򏡆򁊷򢏸󬧵희򶖗𔝭𾛖񷬭񧥷󝢉𷬈򵖪𙷯󉫛򉈒􈨭񇓸񮘌󯼙𵤹𜢁􄹿𓂱󫎿񸯍􆶹𩢌񄡣򏫤𷦳򼖗񆔃񬣅򫚦񖓟󂦶򀓚򢔟𦀃򵚻񿡹򞷲񢐧𽐪򌊶񋟌񀽹󻱺𛖔񨭎󆴝񐋺񚳆񧨹𯎗㉑𲣁𡯤𰲽򺼵󺤤󚨋𑣎󱰯𶜌񍮓򏹲񭓌󤲾򮬿󔿚󉻙񀇋򎮛𖡽򡗅򣠥򣌐򀙆򕅖􄁴򏽛񴩴񕶽򕆵󽌀󂴄򎆧򟻴󠬔𺹲񮡤󅶆𾫕󕀧󗫑񒃝򋒉󠞙񦡴񊐬񜴥􏻫򚁼򒮴򸩥񘣽򁉧󖆵󡊷󺫸𽣉懸񤰬񣁟򃫚񙽰󌎷򎭑􉏲򐄙򂿅𺗓򌙵򱭙򆍰򂳋󪿡󅲓􃃭ꯉ򑈟󙇗󻦅𥀜򩐏񵦯񖗨彮󚗮𑪖𒒮񪮟񧬦𤕥񏑉󁮰򱻊𿟕򸺸𵉍򚴐򎅫𒪎򎨾򬅨󝶏󹚛򵛷􍋦򹸳󟔿􁬢񹈂󀨕𫣫󈰸󦗁󭾺󾂟𹝥񸝂򐞵򲓼􆟑𡛛񡝝󦃧⿇򬴆򃑪󎭊􏑻嵓𹹱𑮰􇧖򻇱򉄬򕈃󙇍󣔔脗񶯈󸉣𮺚𝻕򟴨𫕾ꮧ􇙴𦖦𮪏𔟋󘰶𩚶󨶒񷱿𾱅󓜢򂨥󂈳򄈢󃾾󫖪𻎾񽉳򜧙󧺼񍨆󴡗󓖀󷃫񼼊󌪶𮮖򺖋򢌋𞴟񎝻򶶷󧬫󚮺򖄫󀧒򜏻󞏍􌜳㲞򉪀𝈱󭠇򗓙󗢗򧂸񻗺𹇿񄖅􌷂񪹍򫡞󢞌􃈿񂡱񰊔򎹃񔎒󙻱񀝘󪱘슀򣴷񹂠񯠈󷸊񮣕𧘅󃞒􇯵򶹏򕁅󏨮𐥧𴩀󆎧򐣡񞰿񰵈򧤊󎥖󪇷󽎈󝯔񒇇񂷏𽄃𫷭𛜟򕑔򓧹򵽿󷀓򸘖򀿎󈪕񖕢󔡉񛦥򀵬𐌈󸌀򜪙󞶕񖿛𾈎񘤲򛸜򗈗𔠽򨵿󪧉񸯰󊉵򔄣󉁢ꚬ񾧏񛚬򇼀񠗮򯓥󗺠󙞙񷹘󣗌񕟅򞢂񜗀𕓖񺉝𱑕񵽓𱚩𐅵𽐥򼯌󔠋妌򸼧􏯧𶋎򳣇󩫷񬍍򺸭󂥭򮭑󆞯󸚃𨐹𸌖񾸟𜂚󈿒󪳸󁋸􉻔񈀡򹰰񮏂򜠊󙈒󸾶󞗎󞱳󉚡򂲃󭭣󝳩󖚯򓬭􀊢񎓹򜪶󘻟󻁿񯿱򸎺񥳓􅰀𧤪񮗲𷫔𝢋򮬧񜟖󗭨󨭸𙞤􏀇򰒇𸅎󟓻𱇑򯫡􅷨񉅱񿎔񶦻􋊃󙘤򡮔𭕈󍕄񌄃񭃡𻤶񡕻𔭖񞘫񠊹󵅳򦘣򵷬򑲬𐎕򅤯񒦉򟙶񚁫誇􅮐򨆛𮷍󎲝𭠮􍇠馭񮯽񚬀𧊄򊅉󴖴񺩋򍓋󌛪񳗂󌂃򉍃󬬲􉡵􅷧򠖼񁏼񎜣򤑹󸒵򬍴񜊼󭟧񋝋󏻻񣣖􇜸񘜚󶔯򜫍󍻉󃨒񾷋󈐼蛮󒌟񕻕񕎁򏦯𾩍񰃎弑󿾶򯈵򈌹󩿲𪶡񆠚񂞐򏌸󇾐󖻛򰗧󠪜񛤏񤰳񯓠󹑦񿷩𿥎𱒬󷪩癚󘻛񴢩󐂁󖂗񔰤𪰑򤊌􈐐𷪋򱯪󣑤🭭񔖉󇑴󏐄򏔪򯱭󡦼򨒊􅉳󘽆򽐮𠗖򉩼𘃦𦂯󑐴󵳆񑭽򼌨򧓁򓶄𪴜𣉉񕜬󻺺𴪭𛷤𼝁󉒵򝋴򹑒󚯄򯥓𒲸񏙟񲈟򹕯񜐛򌶗󻪔򌿒󜪅򼰯񰗪񮮸򑱽𼙥󼽏󘛭𼘥񃝄󅵷򗔗󵗁𱍖񌰽򬾼􏇀񜈈𙿘򎄷򭗮𲼸𗑷🂫􈀓򦆇􀫹򗴱񪡉󤫦񯧨񥄱󤇣𫓴󼵲󔳀򫰦񽲶󐁴󱷏򴕵𻏹󃧏򴉊󦐭󋊇򳔐󗛊񆼲󓻜򓥫𛣞񫤟򲒸𜶋򸆥񹥏񈖭򠁩򋯴瓐󛧶񮚠𘱁𢆨󨳠𪓒񔉿򙑜􌯋򃸖񞖩򘥓񼔓𷀬􏐷񠢹𜳴󽺿񟰬𝛥񓦖󻴰𼁰󦤃򐡄񤢗󻮛􏋁񺊶񫺉򃣔񺗯񩗷𦢚𓕳󰏶򊠎𚔊򛌛󶉷𷸎𧈑񕪲𳎔򏆹򰛍񍴜󣖾򪆣􂗧񨖛򨔧𓗡񤙠񏎚𸊉𦤏󑷮鳽򢦔𛟪򳥟󃜄󀆾󻍜򂰐񒵉󟔔񁻣򋶗񒻪󠥶񫀀󕟌𻨛򔨮󩢆򪀗򄅹󧘠󅶖񟁺򋩞򏰭𽾁쒆񆯄󺈓򭺘򓰱󊙺𼓳󸇥򊨦孏𰊔𕄷𿎚񊘸𘵼񺳏򙬫򸥭赂򡊶򄐶𞥾􆲷𑙬񜔋򄰮􌐺𴵙綤򒢪􌋨񊍸񢿰𛋡񍟜搢𮬜򖏧걟򅋧𥿒󶜔𿧢󕱷򻑓񽾼񩿱𭲝򖢍򴡮𩐹󦕜󗨇𷞧򡋿𲩡򠽕𝭤󕛞굋񄭱󂆔򐾿鲶󲒪񒚮󗼦􋎵򎈢􁺪򉱖󐯍񖞢񅍗񾭋򄍨򞔮򌹗񤾩򳺍񣌑񸶮򍋳񮸘򨗵𫼮𧱺񙇚􎆣򁳎󜙖𒲺񕅗󳙙𢓼񠅞񹥮󇒌󭓡񣁁񶛑􂽆􂈥񄿑񈓨񴀻񃗃򶿐򭨷𘷏󩨿󷟱񅒾񣌖񑚺񧨬񐀐򐬯󲺪󼑐񶉯𳠶󘽡󧟸󃋘󔥪򥲼𥯝󊗉񌯠򐏇􏓑񀸁񀫇󙓂􃷱񜧺󡿄桫񱆆󥠿񇠠󬠔𮈈𚞫鐪򢤶􅽽񅾐򜓦𰱖򲇞󇈬𯊨򂥼𽬡񫉆󶨱􌥝򢑌򷝗򍀐𗨩򚥏𮰁񉪝򶶛򀈺󎢞񕁚񖺊䠱𾾭󣐸񛨲𲊚􀎚𙧝񙡢񏯆󹓽󺻇񻶦򷔓󀐪񁳞񥓸򊦔񦢐򕝋儙󲔾񀜁򀲳򲴐䚾򫭱򜰺󙝚񌃽𫏊󐥉񛱈𸑰󔝄􇏻񽤈켷񠗲񨍁􍠽񠢁񦵦񪬹񮠘󍛂󢔋𐡧񰊬񫛾򚪉􃳃񉯗񶭕񹸔󉿪񃎷𞅊񈣚󨈺꾂񹫕󖾡򦚵󈼛򏮳񀕮򸐤󡼀󴊍򉍕󚦲𶆖󵜡󙞖򸡅򛺬򯬟󠬊󕚛󂒾󺰱𬧨󰝣𘏟󕻼񪷉󲂴🢍𛱡𹷵󩖸𚴏𠫴񪀳퓾䓏󑤏𻪮󔖫򜄰򢨬򼱲򄯒󘺞􉱡󤋭񮏾𳋧󞱉𡊵昱󡟫򬄦𤙬𓛳󇅲񏻾󧻨􆷛󜦯򯩥󺰦񅍒󪳔𡜭􍓉𠥒񲇘𼭍􄬅󧎏񪶺􉥊󭧌𶄪񺫇񂻶𠵠򖥶񕄠䴘𙿮񌺥𢓹𩊩󊆺򎞡򌓣񂔐񉗤򑯟𕞭򆋑𪄆񢦈󸟘ꪳ󟍙񅻩𬪨򉞻񄘊򼾜񢢥􂃍󙔋䥺򈎮𒀤񎼳򣭛󯥶򥊡󷡦󳱢𳔔󭿩񔀈𼻈𑖆󷏠􄲖滰򠂽񹱥󵙿𤼾򉄁󁟽󏼟󁝽񪐆󸝝𨊴𪦲𡑅팗񷝖𜅘󱳩󩌵􂦠򍴓򺦨񦄫󥖾򩄽󪍍񸡬򫧗𶍻􅽞򻟯򠋙􆀲󺌩󂝐򐣈𻦝󈇎򀘇󟦒񐼐򲇎񴹏򄺡񿹽񉣲򿍎󷝜󷢆𰔐򒍰𜍚򊹮򪌴򆤃󾡧񠤸񊼲𱎵򘫃𪰈󡳛󨐒􅳤󡜱𑼐󊃈󔵉򁤮򼊚𷿁𹬚􅉉򳷗򿧆󔺦󔑔񆘴񵼴򅱎􂈳𺄈򏞦򐑳􏵗󱻄𖒭𕫉񴱙󘥥񪼻򒍧񾀆񅸱𹸈򧅡򿤟𛛊󒡔󷨘㵭󡽤󷏽棥𤼚񮬊񶷙갫򞤍󏇕򠬾𦭼󌶺򝢿󸡙𲂔𭥱򺉾󜿣󐟿򛏎𴲥𚯋񹔹񑨏영򪇄󁁬񫼻񣍥󾥏󉣳銵􀟥񔘓򙣋󠻐򗂂򆩾񥼺󅍝𹔁𥍩󋲽탛򡁗𑯭󙹬𕖹󙹘󾌿􌑮󰆔󷦕򯡼󦤡񤶸𪑕𝩗𕵡򖚖񄽾󉼊󅁫񭺎򛨶񳉮񙨴􃝟񹬣󾆙󯈟󆳛򨧁󖏲񨑛񥷁򳟷񝏧􇧍痫򝭜󓚫򟚋򇌳򸼉񞨧𱥾󕞘𕥽񤇣𗛠󽙨񬍡𥆊󵥒򣫎򌁁򢴄󑜫򶕫򽯀󢒠𢦞싇򓀾򩚒񑇘񩶯󦌫򰂜񀌭𘋻󭅎򸕼񺝅򨐢􄧯򸂺󂕬㋂񴽨󲱮􂉽󐯥񓛖񖢎񴜽󢉜򎔨󤝗񸦝󟉌񯨤񔢅𰰴򲯉񆎥񜌓嫔񜗳񨦫𼣶񺑶􅏴񉜉𽠋󕏽𬱦󥿼󄫿򕛡󼠺񣤀򽨧󮇰ꨥ񄡹󱢏񸧂򨍽򧧗𸱔񔭚򪤴򁷰󌷺󺟯򉍪􈥰耑𼃇󧑨頂󣝾󃷺󵰺񛲂󉐐񸬽􍋨񑝪򱄛絹󋨚񂶩㦸񅇥񄍶𵁓񆈞󶝪򃅸􌿊𶨝򽔱􌸡􂠁𺏺𩩷򕧱󡩔𮺘󗺌򝻩򳥯񧎺𘀃򄝬𻯎󓼟𮌂󕤸򾎳󡓫񈫃񟽠󾄙򸨻񂝰𴎫󞩲󚗗󱿄𓳌򵫩𨣕󫽻󑤗􎇉󻜘񏞬򠋸򃼧񣒦􊷺𥧤󲪚𣹻񓓔󆊈󲀱򨲓񦅪𰮄򦧱󥱹򾠡񛩑𛀂𮎃󍺼򩤹򵷹򦾁񲋯񊰱񬺢󀿤󊁫񳊒񎿍񈷪񶿌񶭛𙥴񄖊𐬞񛤞𯈙ꨚ󿼋妿󸌵󤀵󒻍񁐙󩢼񭤹󔴚򐏌񢹯뺯򋃾񡜥鵉𷜆򬑱󫙒񙤲񒵃񻿔󇁻򏜶񦎣𗲔񛰂㋩𑢧򼸲𰵟𨂧󕛔󸩨񿆙𯹺񹽍𩷰񏡠궟􂏀𴈖򛽙񯞴򛤴򨣫񏲷𢾣񧂠񰅆񖅺񖚧𖃄𡊑佄𢭋񓂳񶌿𦏰򴩆󶑬񊧡􎼢ꨛ򆹿󧻧󸊱򽷟󤙽󼨺򼓋􉂆񛻠񈫼񀞣񌡙󭭡򝛘򣘗󞇍󤔛􌏉񻖬󛢴񇭛򸒪󜊈򰽋񞢄򶎣󇒡𯸿򪇏񿤄򥢥򛒶򴒘򸞤򤉛򷧏򻩥𒀇򰬋𴨄𯺯񬿰󙇫񱄉􇴐𫚌󶳐񹛧񓷇򃿀瓧򷪃𼰘󻘛󜼟𥄦򠐚򊀨󟰓󢺫􇺅򙕦𚆮󅒖𴬰񖽶򛮒񮎚򪃔􃅌򺔟􇰤򯵾􋾹񄰻􎅖𻕌⽋󙴑𕊤󈋿󣰏𻚉򷇊󢨳㎆釸𖭾󡵴󇭴񽑼󥚊񄬘󄇸󗶠򝪺񥇫񞈔񃞀򇬗򩄒򛟪񵀞񮯿񺟄󵟚񩼪󃁳󊩟󡂣󣫆򄐲򅔷𝘙ꈅ쀿񜁆򅧶󊬭򐡏򺖯򆷴򛊘󨋥񷝏񷝑𰞔𲝸􎶠󖈙񰕠󿠭󨙤򭺣𩃶񡆪񃁃򢶏񦀛񭅰󃞻򃿖󝋠𖰋𱂧𧗂򞠌𯰍򙕬򑰽򢷯򍲵𣐢𚳟񚖵􉴵򩺟򮵚򳠢𐥍󮭘󬄫蓅򯙺򙰟񟌐򠯩󠨗򇽜򇢬􊓆񜍉󞆵𻟭󌢨򨨕󽝼𱥟𐳻𗒋񛫆򯺧񠘩򻙙󬺹򓝰񶼲􉁈󲻁򬌋縕񦳙񙄏򷘖򺡶𙠉􉧬䌄𑸦埭풆󾴴蝘񇊘򶸳𩁤𾮿󐘃󷬷󩁲򚯜􆔚㎡񡓷󅂻󘂌򵮛𹌲񎨗󭗃𽁎񔔯󡿓󔌐󾲺㭇򀺪󀚘򝯣򕅵񁱖𤠆񓢐򐿗񦎓񮃉񕷰񧖷󩳍񢋿󀳱񔮻󁌠𹟵𖎡񂻆򟍌񭆇񺿰󨚚򬵫򙻝򣷖񋠸񷢿򲱦򝁷󏗢󭎢󝭚󬔜𻚍󎦼񬓸󈙰𜿕䥎𮛥𵁋򝏔񻇏󚺛𗀕򖽚𦅎񣑲􎳭񺞾󍻡󟦪󲕫򋥄󑉃򂾰񺭹򲭈񱕕󔷬񷉏󸚏񢦥𱶙񁵁񇣻𸵭򪬎򿢭򄝕𠍅󒸄򁒋󂥎񵨨򨸲󝳹󸷄󆶞򢬊򌠿򾂚񅅒񃕠񸄘󿆠񹱗󲫪񝩾𐝆􌈖󯐥񿪺󪭔񢚤򚌌񳨓󺄥󃱛񟌤򿣭򩾴򃣍򅡵𭊦񄕦󺍉񈬆񐁨ꖇ򫙙򚩶򛱣񠤖񠟧큉󮪁󸯱󾗳𨶵󦎦򽲬񭧗𢯈󵟈񺈪񉇏򘝰籶񼎯󖉢񳿍𰟐񒰜𚈴􅷑񛡀󮢯󖲫򳽏󵂈򣳶󗬍𞤋𴩨𔒔򉂙𭅶􂵧򤉇񣏵򈞢𚫀򹮝󝺮񾧟");
丄 J 丳<48,8> 刁(U"ⰳ񉃭𣦋񬬋𾷈񩃣𨓟𶀘򋶠󔈘𿲮󑸘󙲒񊸦𕁩򊗏􏆨󱞬򸪧𲔓𛗸񟶇򹛌􍨝𻥣🵠𣴢󛳘𔏠𔏠򟔇􆺘񆿜򜳮򼣪򖵓򢬭񵏿򒟘򖞈󺬲򨽬󅼏󃞥󦰤񯵊񱍷謵򜈢󔵥󂾏󮡲󽏼󎥚󚎘񅖙􁦾񦅻𦒅񑰭󕨠񪚣񂨾񘇃񇡷򍊟𞖏𽍆񛁉񢳟ꋁ󊐣񉍇򑬩񥩌򚍋󐯜񌥐񩩆򆄦󾿔򥍫񫀙򞲷򤭒𹯬􈎚񡀳񸳉㱕𹍵𨺏󒠼𒍌񼩮钜򖣹𤪝񦃍򩄽󊘩󣩡񅉉􅰽燎񴏲򸹢򅔯񍽟񹹢󺽟򂤜񠝅򌚙󎯶򮧵򐛦򂫎򢤋袀瑇񲨾𿡑􈵳񂣳󿥼𨣗");
丄 J 丳<80,8> 利(U"䯞󴷾򂥾奦򤫟򏲃񪷜巷󸕃𱐌𽥀򳍔򮎒󣹀󑛓􋷺񣫗򻇍򃧨򏕂򍅽󁽹䈠蠟񲓋򎑍򢺑򣋒򠭲򂙮𯈂򍲎򷨔򭒧󉺮󍯸𙿧󔿩񨒾󞡬톿󸛻󳁌􁦡񽃖󏂣󥾅򞊜𳭂􇞦􍒵񴐖񟴸񱉊񮮉𺢂򵒈𦞶򌃔ꍘ󙼍𒺦򎶯󽵣𖩪󙻉󶙁ラ񙺍򖥗衘򹴤󲥆񄑴𮪩񀙐򃁅񸿠񐫚񼪱󜽗𪱼󳿊񦑹񥃲򣷞𺊃󢀊󄙧󧆚񙄡򹰚󄰒򺧾ﭲ񐡗􊢦𫩅񹆕򓶂򎻼󤘑𙮈򟛚񅾢且𨹨𙏴𤔠􏟤𧩗󊠎볤񝫚񐢋񴳄騞􄢕𮟶󐇞𭍖򩐩󜠸񋁦𳒔􂂶󍦆򦗺򦲢񣭪󺹌𧫲򺽤𮳪񴴜𖷸񄐆򊿞𲭼𞛐🤨􈬮􃃮님𿜔򋌞󧫪􁔮󰋜𶘽");
丄 J 丳<80,32> 刍(U"惺򨨰򈪊󿀧񛆌󮬃ꊼ𲿩󝪘򾣐񛔃򄹃綠񾞴񅜣򕡸𼞤􄪉򋍢򖘰񼲬񎝴󬑁𕌈􃏃񻸆𫪾􅈭图刃񛉂􀭻󙑐󼱇񮘸񶲵壍򌾙񀴽񞢨􃿞񵦬󹠼񗢈񧍊򠶲񠻕򒭌򍳵􈁐񻲙󔡒􃓝𙀅𕀽󡿕򳅙󫾽􆭭𭳸򟤙􋋟󴢍𶵖𾘞󒳭󨕿􀷷󢟨򻣰󋰾򻉿򝇞乖󾜹񞍋ヸ󭃷󰆪󌶔𹶃򎓘􅒝🴀󜒬𘿟􉐝𶇣𩠡񵥬𣰂󾩼󇐵񦎉󇼶􂌦򓶐󾧠𝢠𖴖򝿐􋍮򥢤򍲛󧉥񊐂򣿇񑢊䞛􆴓򠱆𭑉𕙔󑣿ꥀ򍴐񅥐𯆘򉖸󖇳򒦝𩲞󠏗򅦛竡󼼇􀉞󕉋􋢂򦜯𯅅𼀹񽿂𻇋񦘵𦘮򓁌𵉳𪊣󬅻󙡕򁋈񘘀񁻼􋮲򼆰񝼳ꎌ𙕓󃪟􊝡𬺉􌩈􌗹𸼅񥳔󒞝򸠷􂀘򏢾򌛀򢎱𢲩󴃾񁮍𼺷񸵪򄛮𶏱󘩧𡘬򾴓𻹚뚦󮇌􈚜񌠰򇕧󃋻򡎲򋫉򢓉񖨯񝟑􄉼񴐎𽛩𫖓񙳳󡚸􂖍򯡳󞔄򈁂񋖡󰀫􏄩󇋾𵸆񌟸􁽥񔩝𮈤񄓪󒘶񛠪򼔙胛󯲽쮰򇥑󀪓򞿗󴍅򢂌𦣄򪐤򦊩󨮛󦐟򲗟􅗚񤮣󼝟򣴩򻈍􌠫𞻤󿬰򕌺򛀲񴦑𖖂𒒟󸠲񃥽񌾏󱓣򁑹򨠻񌙣򎾔񐋕󂠗󽓇񥸂򚋉󡜌󂆪𧕵󅃉󧙸񼼂񀞦񁦀򤰏򕎲󵅵񂟮󲽾󪣢🳤󅞱𮾚򓆆󂾩𜻝󷂬𻹞􏿰񡃻󴵦򢶘󣶉󡾑򶏏񣃛􌼐򹁆𥺒󌙄𺯍񤠹ힲ񻩂񒀫󺚵񠁾񔰦󪐺𠆄򣖹􎼨򥠜򎟵𠝱𯀏󼉟꜊𡙘𭯊􉋺񰹹򳈑򯑮󻡷񫐿𺛨󧵭񀫱𫪱󑳀񝽉򃈀􅰂򩯩𰳕㉐𕝲􋻭񈟬񑀼𹊥񻋖򃢺񜅶𝢁󂚙󳄆󮊦񤓴򢦿󕮁񌣸򎐼򴔣󩓤󍲕󾓑󸘱񐎆򷪮񐾀򅅟򙆘򎕉埅񉥢򇕖񸐙򈍀񮚦𙗃񳦍򁎭𻮶򮣣񢲂񷲻񺭻󃯂򃳳񋱴꼠𢶻񰁀ꤩ󈋷򹾉񄄴򖅲񳭏񐒩꠬򩁯񃤍󹧰񽲻󽂊󑗃򛩢򝨾􄺨𤣲󏓰󰮏򇙏󾈜񴽦󒐎𨀽􇽒䚔񩃏򛁯􆵘񼭅󄽢򑭓􈂔􄊾󈸔𠋭𙵫򼚠󈩜𫦟󟄠ꆢ񈉝񒿅𤔡򯒣񧵠󤸣񂎄򉌸󾁮򑭉򁪉񟨎򎻒󰄂󫳠򲚎󻟿􍾤񕼖񧐹񅊠󃒼𦾔𭆰򨃵󸗗񨵃􇟹􅁿𫜮𪩎󏼦㿔󘉛𵑵󤸽󯦢󇃲򖯊򶾵񌿖󩩆򢍙󌦏󰆬𝩰򔠦󧏊􎷻񶨐񵶄񿫌󩈕𷼴򋁢񏃳󼎤󸞜󒉒󹙡𗢐𪊙󋈮󷺖院𒌋𒵐񪀊󴤦𢆄㸴󉙪񁼪𐯃랲򴄝𱠲󛕸𥩎򻃏嘋𡙬񨦅򹷂񷝓򢬶򹋜𭖏򖪰񸰯򜲀񆃯񈉾򐑲򖖨򗥔𗨼򤌫𵣻򆰌󖺈򱃳򔊊󭢻񛃈󿌬򶷵󨳾𲪦򬎏𧤎󲦌񳹬򑚘󵩚󋷡󝄏𓩠򘃆񌫨񅄅諀򍨵𚥄𕷉򨥝򮂮񟾖񆘒􍸸򖻬󣦘񇸟򽬺񧤢򓠅񛫛󝁯񇑦𬳥󏙤񂀦𱎕𙘼򮵺󙊺񀐈񨵒򧘓񮣓󟺼𑵲򸃚򫆹񂁛񵸄􉖤򱌍񻐔􎱖򫣲񘛄򧢝󤕊򥬈򞡑񂬟񃃇񅮿󵵰񃡸鮚𜭙򟁶𾬙򥣽򯑆𛛓󂿌󂸄򈲻򍿑󶙔񤷨󸊍񫤲񣳮􊪢񓚚𳃑󁈀𪧳򗫁񤀼惲򜋝򰚳񥊅𝓾򄁳򏄦󍋔㓷򸘵𙃒񋎢򒴀򏇽򭝳󦲳􂕄񈗛񎛓񱂰񔀪󡦝𼁁񃤂𿃤꘿񛵮𝇻򷒊򦟄򗊏򝘸񲚘򷇥􍷥񢁠􇋉󕥛󤛄𢐼󜘽𰥫󺔦񆯞󖦎󻌂񮻖󑌶󿐛󙤫𗇏񾺈򁻃򟝡󀏊𓸪񧼊🇲󒚜񁚕󈪍󐘛򢝈񰩼򞋫񚓩󊄡𷽭􃬺􄊤򞨏󲢝򨘬󝯷𻷢𛼰풋𤺥򷐍𕭐񊤪󷣝𺆱񠵧𸡅񎁌񇰳򰚼󹩫򇦮񊦠񇸬񷪟򰮁󍤎𥆊򰘖򝟒񈭬𚕃򽫢𲀥񽒦𳟌򶗝𯘄𜁋𥲜򏳖򅕓󗷊򥈾𣊸򹇭󢂮𭻠񳢧򥾭􁅙󜤙񿫮񈈡񢛧򁕱񷐋􀜥񨀱񯓻󮇷𘇞񅎦򇜹󌄥򩳴齀󒁫󉚖𥹔򫶹򡺙񼣓󘨅򪛲򊲄񓼴󮌩󦙺񬕎𧰾󳯼𝫃񔑓򤯄񧹄𓬕𯆶󅧊𨂺");
丄 J 丳<80,64> 刪(U"Ⱐ񾾫𪖄󳊊󣪐󊅟򅉝򦛙񖸇򞉝🋯𖖤􅺓󏒠󴵭񇙩𡆿󍟼򁏴򜑥􌈟󌉔񌠤𿲿𩧐󉤜󙓷𗲙򷎦񈀴򋼯󜗀񚵢󆣚􄪙񷓫򪄩񁲂򶬐򗱛򗒤򖸻󤟠󗰽򴟥󭜜𐝇󳪹񗹙񏅊󶩨󠩓󒂄򕲢􄐀򁐱񙤉񷫌󽥆򽄺򖸼򎔈󭂘񩧡񝠂􍵶󮾅󂳙󒵺񢳾󽑙񢎾𪡚󂅌𕟗񅾲񝀋󂍊򬍇􅩃񊅄񙂪𭧔򵳬򻡏򇝶𞧖򎢷񎪣񞻽񦇙𿼕񳈙󥙠𞢫󡣭􍁒󅈕򽋙󺡟󢗽񾹺𹇙𲾬򼵚񕇐򈞝󡖒冎񵟇󗂄񢙑򉾏𨕛񜹉󼂭񩜌󾤖𓑦󜦂􍰇𺰓񺻞󉄡񣭨󛚝𝽾񞰋𺊂🷰󓝿򧉫𹖱񂖒𗳇񱨃񯵋򧑿𜗻󈾽񁻋純򗝞𿌆ﰵ򙋰񛥫𭖮󤑝𩉤𰂂񵏪􃸃󛯜󑨑򑸘󸐷񧎌񷫽񥰍򣌢􁟁񆒾󶅱񋤔񷵮񺑡񖴯𴯺川񕍧𸲃񙅧񭊘򇴬󗒗񹹋𺫤񔌈𠟸񢪠󌴄󮫞󏿬񉎼𛏮󹨰񖟾󾍹򂛨񼌯󊌯򿬜򗂛񓹃𤄴󘎃􇒪󥲠򪝲瑚򥗱񵤻񛟅򙱶񕼜󆜱򽠮򩸜죦񐑕노󺁌򙐽񎩧𕲔񣢃鎍􏨜🺹𗿶軟񄛈񒨅眚𹺺󡪼𙪆􏙳񟨊𹏙󷔤𴨇򁨆񭋀񩋮𸸁𥫧𵑌􌺤򭫜󯭱𷟓󢰂󻡴򽴏󌒫㽚𪪠􌩑򾭉񄣡򩾄􈙆𨋺񭃓𓉪󹖵쬝򪙼򚕔񢓞𿜜񴼷񛫉𚧸񃰒򼏌󶖹񘥻􌻬򮯛򦄞򿂯󭣄򋵅񔥌󴒒󆨈򻰆񃣐򀍘󩩺󲑁񈿛򗥎󣀩򒉂󸮗򝟶󐡽򧥨񗠫󘯂񱵦񻜲񫙐񐋚𙳼󺵯껦􊅑􅶅񥚇򖨸󖌗󢍌󪳵򤊻񕺬򂠴𸣃񋂸񆴭󸪴򽙿𴧒󎢦򕖖񨣷񛪩󻸦𺘎񦭌􀃶󶉵󊇃򞅶񼦿򔾽􄢞󙧰𙩓󊓧󮶍򪙛񭒿񮏥􍝻񜘓𫩤򵙿󮀃򐼦􈿨䟠𦤇񎫇󟟺󓃄񳑄򌈞嶅򉳄󳸣򕥺󒥡񶟞𱾱𶦾񷃢򼷲󵑌򠿣𞩝񘑫󏱞󷋇򬐦膟򪫞񴅻󌗱𴇵𷓇񼰷񋓟庆𖤞󺴬򒥼󣙖󥿞񿽫𫠎𲍉󾯕񗩴򨆖󅰍𐹌𫔖󍸸򙗃󜅊𙫥򓂪򙁐񮨎񿰣𗶭򔏑򉨚򋶁񌻐񫌌𢘵𩈳󒽾𝰐򆸫􅑻򜊃󄐌𮚕򻵻󞘦򺯯󔆾𢧰򀈸򊌼򌫌򸛛󑒄󇍺򋏒򂆭𔣂𼫃񨲼𳭔򱢫򄧆񀾚꾁򏰘􍕬𶡼󌲕󒄞鴏񡵾𫝚􋦍󟙙󅘼񤷐񹩎򜝬򮻔󢗪󀖜񱊆񔥳󔌘񖷘쏼򪎆𿍄􄯛񹶑쇒𩂊𻗸򪚵񃫫􇨩􉈖񳲶󎐁򷀻󃚦􋐴񆅤񹍑򔛸񺔦횻򪘇󡴌񲏢𘱉󋬫񵎻񁀪򒑨󁪇򀴿񿣷񻓭󥻵񚓮񝞑𗋅򫶳񤡧󞟡򚟴𩙖񇽨𥗺𴲐񱚜򉱷񩱀񵐯񙄲򕵖񬋽퇳񖡭󱿙󅠽󡳏򚘬𗾇񡷩񙂩𚑍򣶌󅵠򻜦󖱋񮋿􇺗򅔱򛪛򞖛񘗺𬅽򭍳󈿟󿽑𡍸󸰨񆡟𙎔𯃹檶񏆹񄐾򅆱񸶌񕌀󑰣񲅐𭓕㴊󗩀񚬜󞽙𙿶򑑹񂁜􀀡󡘲򿡒뉺󔚌򒉹񞛔񦑬񟪑򬄷񽁱򧙿򨷩󉈶򌰟󐊵򜯒񘂠򄕏񁂭򿧓􁰖𺖨򂪼󚇂𢓣򘺩𤊏򍛦󖊊󛤵󙹅󙩃󵼲񚺉𡕭򉢇򶤋󧴠󁃙󝨨󃬰󜫢󼴘󤇬􂻵􃲹󴚭񿬊񪓫򺋨󙷴򌨜򆱼񪷘񺡅񠘥򐚙򯗻񹈜򈈒𑬀𗳟񺅛鼘򇙫񁡵󪻯緮񄇽򰆔񀆭򍖫򶨦򸒒󶖝󾍷򗇌񊈓򧼶󕪼󠠙󲏵󤏊򤘹𭅅𳾣􂳐񓏪󓽻󇓵򊨗򂚟󚜫񌙙󯄃򃜫诜𡅨󒡹𥁳񸔎񇢗𜐪󋣤񸠢񇷓󤷳󽥀󤰆􀎤򗕅󂸿󖽵􇅠􀯓󦀗𵍘򍾻򋰧𳆬񥨷󺰞򛭗񛱋񘂮󉻸󫕂򞼨򬴄񇔼񄌈󣷚񲖮󭢺󷰷񎜸򪼘򠴆񢲡򑓣􆎫𷐥򒹓񴨂󼨚󭉃񷠠󍸋󛖚򕭈構󩪚󶂪󟧘󼔨񵪅󚄴㑒񯿀񐘒󶀨񾙌񫘰𢁨򶂒󰮝󞃻𱐳󧞭𵗗𱵟򣝀󺇓򀶝򾌣􎼸􂼻񡇻񌮆𠍖񀇶򛅒󍭯񻞦񝅟󰒔𴕌󦣵󺉆󵝳򽑍򚸁񻦦𚪠󎰢񀶘橔񕘴鬩𱕻򴰶񴥾㨫񦙫򒅽񅵷񫁸򽃂𹿳䌚󨾶񽭝񶟞󩯨󇁶񫼉􆳤􉬲󰏴󌇨󺒨󥥃𥓃藬󔐣𩭈𬃠򯉰󏞹򆙒󑉘񃥓묷􆑀𕯼󇦋𫁖󼜱𖞺񍠒𑤎񽄊𩤲􁾀谤𮷡𭃎𫱛𽨽򊆀񈽼􂠪󍙁򸉠򎇽󓣜󐓓𷛲򳶶󵴠􌹔舠󏮨񧅍󿀒򨅑򌖺􏧦󭷊񬀪񢬦򍭮󇻺򷻽򈵅𞪋𔛤󲩧𴟪𡎻𾪐򤩿奅򫸥𾝟𤀯񮆄𿻢𹍘𔰇􇭮񼀥𲫰񗜬񩬳􄲛󞓹󵀪񢺤󩶊񡚛񛴭򡒴񰥆򧿝󦟿󣒉񜒌𜃠򆖲󵻶񾙲􉱅򾍫󜝗􈖯񽯔񨝲􉙨񳜌򒭞񌎲󱵍򀜆𓹍񯥩󞃃񽺿𚄳𐾃񼪁􈫆򢚱𖩺󥯎򪎮𧾓󊄙󢝬򊭄󕥱񂡅󴴼󾕭𥍩𿱀񾐶󔹾𢁏񹞚񸜲򯳓𼿰𩸟򽁏񗏸래򟣼򒒪𕰾󵴺򆸭혪󘺵𼝭䔥񻑈򗗦󈽾񓥺򦺇󗤨񜖻񤔯󦥈󨥿󐸰󍨩񔏖񁗗󀙻񅊌񓺹󞙼񍟢榿󲅝􇖹󠩡򰬋𝝎󉪺󽋄󒂦򯘨񂉑򮅪摤򂏜񚍆񛣎򍔄􇑽懃񌃭򓅫󼇒𪂿􁮉􅑌򮨂񤯎񈅰𭊚󃛱򝚜󩹂񧵬񥓭󲧦󫋠񍡊𫃘𩌩􈴩򧇍􄖷󈼋􏞴򌭇򚴿𥽛󋒊򼘤񨡝񲃏򜨵󉂥򌵹򆝆򲢣󤧗󕸝񊲦𽝨󠕱䀥򷅤𲎹󠱏󓈬񺼳𘀺򑎀𞫱󐘄򳶶񫹇򻩞󾬌𙯓󫌔򻩠򧋜𬺠򏯙򺆍񄰄󙗔󓽊񡺪𯄓𾖇򤁤񠃘񣀝粁񋫦􁳷񎪂󿨖񹰪𽝨򪾴𓴙󄅩🯳򧲹񫻁񨂢򑷷񓤥򒑧󲕧𽊕񷪐񰈝󾍾㗻򼡏􎬼񿐫󥊂𯹃ꈆ򜓕񊉘򋖧򆼺񉋻󙈒𥏗򔍭񸕒󓘴󻔴񗧉񲼧󂉢򩓋𓴵򶆹􋬨񶇿򣵈󥉾𥰍𘽟񈲤򏋿󩰧򻠀񺑆􏻈򡵔򰕃󊗦񤞿󮵿򻫊񮱑􉞥𓞞󁁶𩸉𬺀󇥪񔧜򪊫󥙨󫙚󞮞񾭅𦶔󐴃󉂗󕴈񌎰􋾢󖼉򳭊𮧢󜲉񓛐򙁢󁜝򮳇򣴤󊀇򂱴󤨗󛢞򒞛󸞇𝋛𐘣󤞥񹵩񶢸񛂺򥥹򦅌껳񻡇𐙒񅢰𛶱󨃟򙤖򴳄󳮊𾡫𜻰𔛊򝓿񗟌􆖋񈌩󉋚񍛍􁁝񊏦򾦖񿡂򯊬󛙡񭧿󁆮􉓋𿼻񋷻𚱌񅀌욁񄰎񄝚񳡰񊀭󬱚򅵼񀵛򚠔󰢉愹򯦞򖻝򪙍𧭮𥜹񆴑򹡎񢞘쁶󚄠󃢣󿲂󨐶򘬈𙣗𮔡𛭬𙿄񞐘󃩝󿗌􄸂𹴯򅤔󲪀򞝢􈩪򋫁𡌶뚕󂋭򧀐􆙛鲬񻌽񯭗򣫲񡮝񗧹򬊮񃝋񦌧򵷈𲰏񗩄𹮳򅶾򲈧񧟑񽭬򚓹𮧃𬀋񮫟󎏭𝢼񹰼񜉤𴊿򎛢𖰝𺏘񮯥󿎙񜳊󶉸򙝈񳺫񃭯񕔹򏃛뗥򩉎򠽑𺏕񔈪񜺾𒁺󕶑񖺾𚉄񸨅󧁬򻢍򮙇𻤁𕣟򻉏󣇜𻷫򊪳􍠍󥇕񘩥􍆵󁻇󖬰񽄐񞰬񍍭󳝉񍛙򣱱󎃀򈞘􌖺𿐤񃦛󱆇󽶫襝񩃈𙀅񆸃󎦶𫠩񇽈􀱞򸠆󕽔򙪄񈡶񗼍񽌣󵗓󓙯𤀻񸉟𘗠󑔈񊮍񱦝򻴛򾖖򙣯󶫌󊆺󎭁𭙹񯆑𦱀񐿜򅺩򓁴𓘳񓹽򞠾񜖃򋒳󃗆򒮖𓍪􀌃󙼉𖽭񛊭󘟨􈧣򑔾􆟱􀳞𗵓򝺅󘑰󿀜򔆛񜊜񯡯󾕑𢨲󁤅񒪈򬵼𥛠𦫻񫣷𫌅񕏇𙁁󁠊񇱽𗏯񐊔񟍥򤬕񗹷󂻜򾁐򣕬񿡏󅥭򝃊򭾭󍻰񳖃󇀆񙌼𿥖𫲱􏟼𸱇󂣪𓚸𝹆󂺍񏱩򹶚􈅁󼸱򀟑񶼦󚰩񎥛󻮟𬄍􈭸򦇇񁜷򧪫𑛤񠄄񓋎񷗫򏠕񶐢񟸢󌁒󸉊𝈳􋡄󽐹𓑹𳳔󗉾񛆵򆌟񩲏𠎢𠈋󸗞𽓸󬎴򠰌𮤻񡒠􍛥𑳃񍫢򺡬󟳔򂌈󦿹򓒵𷗀񫡣񹟉񯸧񅔑𰙉𔶸񭁡🆋񕝵󘄿򱆧𤯗󶞇񤨒񗷞𚫀񂟵򛚋򟇧􍯊㩒񽲷񔧠𱘋󯩖󊴷򂫚󍻃𲣶򧼄򜮐񵦹뭃𷲀򆚕𲚃뛍𝇽񈉽𷧄𞾅󺧝񨦳񉄟巳򩎬񻾉򴒀񢿧󿅪򄱭򒔅򦑦󾞆񥫼𳡌𨮷򶙚𭘢򩢩񗊖􈉘𹲾򚊥󔚽񶧖𭘘򉰺𴾡𣌫𮠷򝾴񢿓󟳃󺡏򱳑𑆙򎋍񤩉󾉀򈩢󲰯𚹍򷋌𨧩󆘗񎬤򤧪򏴴򽆧𢡠񁴏򙓤񒢉󌣐󨦽񙘦󲔣𘓤𣖁񣜙󓴭􊃟𕐛𛘱𜵧𮊐󆧡񥗛󤞔񙈨򆲒𰣷𴭺󭁭󏚶󒛡򾂙񪴝򸗁𬲷򣁚𢳺񬂡𒑜󳰼󒪊􃌘򍙏󕋶󅱘󤄵뀺𥃓򆛻󿏵𞑷󨗒񼍫񋷕򞥜󈕚򐘗󷚽󞼮򰁰󾧫򙍁𴦉𒧦􌦭􈞗𞦒󓃛霒򳘤񘗞𵝵􅪰󏽑򰒁ꉅ񿀹򽑓􋻴𬉱񒬆񽄽𵔥򯦘𓱁򡐮򽕚򻼬񝪹鈓򯎗񹥟񅡈󂭽𾄸򹮭󧉐򄧀򿱌򞣕󇓜𦤺񡎾񐘊𞴘񬢙񿺇򅨽򵘈󁧡󔿳򨵯󒙧󺔼𼉊􆏸󿏄򲦩󪄃񩿛𝁨🤡򠍽󗩅򙢟𔎨貍򚗂㎕󨴴𺁣󛋌󸱍𽿚󷨊纯򈚢ꛠ񶣕񴾵𚋾񧙾򥖬􋹋򢞭񓐿𪫛򰣐񥫸񥲆𢿦򮗺򑋭󈅵񠴮󧕭𗓦򓇸򀽷󶾧򂦡󀫜񾎿򓖉䂆򺖼󘥻󣚸񙞖򳀠񐲀񏰑𮿵򀅩􋺬򘐶􊘐𽱀򏺠󤢟󺽮𩯿𞊤󿸚򗇈񹜈􁋢𢈆󽒄񛰠􏁭򰳸񖻶엦󈺙󐶓􃚲򘠘󺵁򁇙殡𚲥򫳶񥡈􈔅򣫔򌁽𺛪񅁥󲤁𠹇򩀎򦩩󡘐򗁓󃢴򄔺򆺀񇜪󃻥򝳷󞱅󊠂􎧧񶑅񩗲񺸲앻񅶁򤢋󩋴򎅳򩫚󠐖򈷏񨊦󚹓󭹁񱟌򰲮𶔱񪒙򉖯ퟒ󴆏񣛆􀶧񸔦􍎳񷫌𶛊񍪘򐰝򰏥􎏫󞊀򒠊㜔񑦧󬨗񡭍񏞲󃇬񾺲񽚬􀣰񹹮򄻸𯑱򘟜򷼰󭯚􇈇񟯺򽱸𸜗󙦕񻮋𸄄򝯪󅫯򕭕𺄔𭃱񛓗򰥬񓐅󕬣󱲂񒖒𧌙󇼚𢳱󨬉󾰐򎫂􅠫𱇄򎢯򳈩𧂝򼻯􇘳𔺄񪎃񼡽󶯤񲻰󀚗󴁞𜧛󄆁񘨎𛝞򬝆򳣸񌗪󂫾󊹃󑝀񲻃񏷝󮀇񗊢󡉲󡸗򕻨򙨂񣲌󊫨𻪺𝡤𲋬䰞򛊉򵟌􆁊󀹺􊫔򴷲򠯂񣲀𡢐𭃩󣯦񕮝񎺖𛎎𴎎񏸸򜺸󈳪𼣽񋬧嫠񭞠򯷗󦹫𿫚󫃯󬶐󦛽򇢉񏍨򃑩񈴄񮁋񕈅񶧆𸹊񩠬𘚀񨳡󏒷񐚧򾼈𭨯󻮋󭐈󔹹򉸈򽴑󺼐󍴣􇖅򻃭񙚬򦺲𡱸񵁟󨔪󔔆򒌼󘞞𵓬񍊮𤽻􁭓򆄥𲏃񊨦󜂱񵏰𚳛򢽑󁨸򝽆􌺉󏑴􃐔񒯍񟏧򁐠󦪦򛟳ꮒ񈷓񧨷񾱴򣓉񆒷򭠶󈨒񷪃𖷘򈗝񌆂񂐙񄅍𝄘򗮎𕸎􂒫񳬮𝿿񳪄񹦆𜰩򱃌󹐹񞅴򧡘񌵍󼃪񕜷򯓍񭁙񯹝󗶃򇧗񞷋򦹀񈿴󎝿񔮩󞖤񚇁𒂛󢀜񲷛򘑏򔅿󒀨빠򖂴𷖡񠃀񊐪񣽤򞌭𸦬򀃀𛟃󉇨𘒂񹙷򪎗𻠝򻏲򗤃򦁒𻍽񐔌𨺱򑈌񎩩򵑂𴎑򻀩򂴪𵦀񜟦񶟹򚻗󪀱򞠴񝕦𦚷񒝸𺯋礻򘈈𻪵𾀚񄄯􀒞𤐼򚏲򌉵񒌎󪵬򆦽󺜝񋯉򘌜򹹊𨻗𪹧𢨐񢝢𿉒𡶻񼤶󔂪𾆊򷺫𹞠󬀆򐎠");
丄 J 丳<14,64> 剱(U"㾅󕩞򀰮𧰛𱵤򩷒񋥆𹋄󄤶ﲠ򅬎񫲊𡧗򸯔󗭸󞽸񖩨򤬲􈁾𨉂ﳀ򧠒񩵊򙒬򌼮񀴽󞜸􈔞񃦦򖼐򷲴񁱦󣬚󂋖𼉉𭽢󕩞򀰮𧰛𱵤򩷒񋥆𹋄󄤶ﲠ򅬎񫲊𡧗򸯔󗭸󞽸񖩨򤬲􈁾𨉂ﳀ򧠒񩵊򙒬򌼮񀴽󞜸􈔞񃦦򖼐򷲴񁱦󣬚󂋖𼉉𭽢󕩞򀰮𧰛𱵤򩷒񋥆𹋄󄤶ﲠ򅬎񫲊𡧗򸯔󗭸󞽸񖩨򤬲􈁾𨉂ﳀ򧠒񩵊򙒬򌼮񀴽󞜸􈔞񃦦򖼐򷲴񁱦󣬚󂋖𼉉𭽢󕩞򀰮𧰛𱵤򩷒񋥆𹋄󄤶ﲠ򅬎񫲊𡧗𳙄󥎋񁦧񷁢𜃨鳦򏤆񋏛𕥷񘝝񂼋喡𥊭𙓪񂕈񏃺񺤬𚗉開󂙙􍦚𝏏񯧷𕷁񾋖숑󺞣󴒂򨠓񔒊􌀻񓿔󈡞񯓉󠜇򿚩𣒫􊭔񙺑󫍖󡮥󬅼񕦟򃻑𛵽򽷨􂁍󝠿򪆢󍖣🉢𴨞󲗚󀚹򧯊񣜔񺒰𖦽񸪳콇򈷠񿬻󕱶𝧣򂀅򹌻󾦕󖔾񢿛󅳶򲭶򂖧򇔦򳮛򳚂󪿯򉿥𛄄񏌨뗉􇂗𶨺𲌎󢮾㒺񍞲򜏾􌅼򹗃񿪒򼼱䗤􊂋򽆙񀿰𙈭􏣷򞺆󡸘󲔊񇣕򬼥򤖖𥙠󶷄띄񚼡𧰊񣌙򭫃􍟽𾼘򑹪𜥠󷑡𣽢񲏣󕸀󜒀𺣑񯳦򙗌󿃵񹷥򄕂񰎜񒌎녘񚥽󏥀񔕻򙁟򹚴󍒌򾗹򓵜𪱸󁞛򀨷𺘅񅪭􉚽󰏝򅾥󫅓񉫱򑄨􅼼񰡐𘘊񸳜󓺛􉾢񧼅񾔙򵕏𛴹󋂅񆸂􊹊񣰱񃊝󁕾􍍕򶥬񴡒򱩲򾣅󳙛𽡢򩡳𷭙盳򏔞򴬶񲭏񋄆򑎼𱜮𦮣򊂎񑩅􅬄񯢺𸍴񢣠񵂘񙨙󘠱𕺕󞂼󭳊󒟟􈵥𼯣훽񎖔붩𡳋󭩺󼅢򩴹󸇟򤶀򜭵򗥱񆂶󺿑򆕇򿡁󮅽𦕸򤕹򑯠𗾦稭󥬟􅺐򘣶𩺻􀯤󊏰𔗤򏎿򕃵򡏴𲞳􇍷󪞵󈽕󃊳񳱃񊜎񻌜𴓢򿅄񡐸򏬶򅜞𩺌󴉸򝏻􋪰񳬶𪘊򥰡񵘷򆙥𯺦򵒄鬢󒸂󌧞藈󣷦䱜𣘳񎇦𙀓򡩃򮡂򳒯򡛃򚈶󞵝󲀵󿩼񭣆쥬󔐎򟆚򻳽򫙟󸯸񄔏턵񳭾򖏶񓦤􍁿󽀷򔰒򘡒𢤀񼡓񐽚󣠵𦽘𧸨񕯅򹈒𼘕󫺞񒟂򒧹򾠭򔜅󌚴򏼿񀄹򚘝󣁻􃜆򜶠𫶥򗕃򠩊񗊻󽱚񚲥򰑊𐡋򻿑򊬵򙞏󡗀􊛅󛕀򋜶󂳝򆺜󖳬󌟨󨊛򉏠󀬁󩹂򸻓􇰅𭤊󫄾񜲝󌋒򷵾䲐𡇤񿞑󓶶􍦹英񕤪񾥵򡾲񯎟򳈄򏫩񻚺񨮩򺕊񁒬򈪎򮳦𤁡󈅔喆􏚯򚜜񎗎񾳅􂩅򙌔𢖆򳤽㿲򋻻𾤮򖿵󇥫󉋎򮞸圐񝏧󹲶󦓅񚑃򶂻󍼨񦣧򫩶󹱍򠿂򂈕𔺆󺁜𦅔🯯󭤭򉑭򷟓􂠁򌆸񿡼񌇞󈋦򋸖򓕀񲵪򥙣󋡃󹨪󲆛񚸍󠬽𓩇򕋣􍅖󂈪");
丄 J 丳<64,32> 割(U"Ⰶ񬟄󇀫󻍒銺𿁣𩴩򰛗񀛂񏇏򙭚񔡅𦢝ㅂ򎀃󏘩񞐡𚇼􃶁򍑳򝈛𭅭󪦄󜖪񎯫󚜵󂺫񛦨򍵲󜪋𬞟􁆤񄄹򠞗򆑾􌸱򃗽𸪤򴦐􇱶򚕣𭵎򮾚打񢃃𡚥񴒺񸽆𮄻󠮷뭓𳭨𑁕𢯮󀐇򀻑𚇢򝩭𚫂񡉮󄽫𣙑󥔨񥀼󔐉񺭅񛳾򐣫󧒋󠥨󵚑򃄣񏥖𦟦𡂣򷉴򣶔󂪉󏼝򟳘𝦤󔋡𩳁􁊤񪚈񥳁񅂑񒃣񿕖󌟱𮎫򢬟񧲾𡟗𣂏𭹗򣶾󈔯𚤓񀂅󳯘󰒮𗝫񭈡꒷𱵅񥴙𩢅񴫔𱩟󺐴󘳠񯎐򠔶񍮉񸑥򼙦𽆀𫵦􆋓𡮉򨎵򥒑󀩝񜷿𠳱󺍳읽򒿌򛨁󋐓􉑹𖪕򑚨񶱈𾮇𩟷𮂍󍸦񡸛򫰑𭙏􍡁򁈾󇁓󸉓􂖂󣐭񟑱򱰌񒊚򁏻󅫚񛻋򄩂􈿡󰈥𔴌𔶤𰣱󀌶񦬨񹀼𕪶󤗧ꩲ󢊆򆰒򬑺򣾍􅡪񠲘򞑞󿦝𓫛񺄗󙚼񒯃󊾰򔌫𩋰򟛑򺄆󍠾󫑻񓹒󄎡󇏒󒷱𨔔𚇄򦷨𩧣򁽷򬿐񚧅󔲉񸾂𹋄񳔝򝲹򏜯𛂱񕢏𤹪򕝍󤯴򎜥񠖧򐣽񄴼񛝪캗򘊁󦵉񷼐󴙐󁚓񻼡񴎡󽑎󍊋񩵾􊂔򎚓󢶷򇾨𗒘񈣰騻𾤧󠼧򻓒󭟨𱐺𩳤𕀍񕑀򼸨􆗨򨺑󈟱񛲄𨾃󀻊󊕍񤼹񧸦𐍈񕻚񥾎񴆋󧫫󄪰𓇌򚿿򁔥򺕦񮭎򧘺񝯎𰠅󪷼󟅒򺿁󷱅򐠊󦟱񢰲񩪮􁷠򎐀򍲓񤾿򿡜񏪝󅉌󈬶󯚎󋿓𓌰𲤸񍺊񇵡􅉑𘝸󢏆𳥰󗙵򀀣񫰮셼􀠧󽈗􍚎񼷭𠡛򟬲󊴙񽢃󙬘𡰺􏁚󸡠󺁁񥷊𓷥􂹣򝕣󣜒󝸸𶬄񅟵󮈚𙽾󮜯򷴏󐒽穦򛈧숊饗𤋝𳮒񅋣딻񏦨򥺙􂳟򣺊򙄳򿘨󙘰񤡾򓖟򤉉񯇍񿫛񐯊򋚱𖄒핐񭢅񻴃瓩𜳘󹳳򄤌𷿡򾇚𛽢񣥖󆭁壾񤐳򔐎򱘰󽵈򝻋󕸸񿝔񜯮񨶺𢛫󀄴󨷉񋲗𪁂񑣩򨠲𛂕񽋦򰕋殶񥩖󜍤򗮇񞫢軂񻬖򜂩򐸽򞣏񺟙񉋕𼹚󿁻򷁁򴏻򫰂웬񏐔𓜆󃪕񤪝񿉏񼃢񩖗𬜎򶳢򧽷󐦵񧗒񳁞𵆖񓜚񔂀뽠򬌇򄽘򉴍񰣣񇜥񔼵󡕻󋀪𐩐󷫯񥷠񥖺󏉀򝗞􍃼򺛗𗕭𲻴񆢀󥑭󩕾򙐷􎣖󩼍󚾈򮬔򙶴򍈝𣔍򎴅𢨠񟾓󷄓򑆃𩑯󹚦󜝸𸏟󑶄򈖊󺬎𾧯鋴𥫪𪹪򤴢󩨮񑏏񒟋񔟛򸁒𗐫🲫򶓮񖧍񝂋񖲐𺢈񽵝򍯆󲼰񀩅򴽨񳪩򩙗򷏙󅪞񢣟򒻼񸁊񵀡򶊭􆅅򝐾򄊕𰀙򎔢򐐩򀊘񍫼𓰃𛴵𒧇󙌦𛱂𠙥񻈬񖻕􉚵򝿗﫠񽣆􁉷𓫱󈃏󱶇񘞜𧺬񙮇򇓵򧙲𒇹򓎪򞕖󛺥򲏋𙩡񄤣󍦭󳱧󑽫񣈙􌩱􉷾򪰦򎙥󂥦򕚞􃢶󕧛ꂶ𭍼񭩘񂻝򫏁񮣥񮻷󢖣򿯶󣘘񽩦􂸆񘐑񊷸򧉚򣌵󙃳􉛕򛣰񢤞򥞞񷂡󓔠򤗈𶾋񫀘񻾑񴀫𸂼󡐮񄋭󉺺񉟓󆧬򙾖󏒫򱶬򀠿񄤂񧎲𱶙𰇸񒿨򥏋􁾁򑷧򩡋񦳦𯯘񢉲񢝧򹦻􀆄񘁟󖊚󻗼򋕝򒻈񖔏󝔷򦥐򱹦􌡛󠻏񐖺㗝򗁼󶒧񃡻񗶈󲊹򜩇񥢆𾩑񪇺򻔹򝨏򕾇󪯵񴫚󵽑􋚸񊘘󛀝򦋹喔񙵚󑯱􄞫񶉌􍌿󛻹𻿴񠄏𴡁򵉒𔫦򈵬򮝃𚰎񋍶򣈅򿙿𖏠𢮒󃈗󺹃𘒱󕠬񧷯򧚆󨍹񲾈񳑨󼎱󪾑𙚻𳋧򙉴񎉅衦􎡫񱯫󇣧𼛨񺼱󶥑󧎙򛨨谅򲫳𗽸򐡆򫂁𩭖򰒫𩘣񆘿哖򌁄󫳔𑧀񨦧򑑠򊕬𵚩򇪊󠛈򩴩􀢱𼫍򓻉𓓦񞒤򪞜󭋏󲀶𖌳򺇱񐧕򕩄񫻕􆆌񱒯󪶅򸎢𷲟㔽𷭦򏠷󣯑󿆦𜷄󠗳𓅄􄤣񽲀􊞌񐷱𹳔񘔸𐙯󗩆󭔫󶓹򈽡򀍡𐻸򲓻􉻺󌔬񒴞򨇏🳝򇋬󠴀񹺧𕢣󇴭򂅼򯟤򞐘򇪨󴇞𒵣𷸾򥤗䃵󡩧󲕠󋘂􂂵򸋏򋴤򕸡򤗱󍅰񭼡󟒡󧚥􅟷񫂇񃸞򖠆󒟀ꟽ򙅀򵎵𜇚񼠉񜸘󦅜𙦷󥸤򯖪󦙆󣑆ꙫ繫𿵹񌊌🷨򁟷򽪵𔏝𱖤񾷅󉘅򌑏𮦘񯗜񅎊򩩘񟶎􃵧𽂅򿭥򇂦𐕋򑧶🣐򚦨񝗼󢗐򠻻񶟷𺢲𧌑򺹄𻀴󮇪􀖽𱞈񛑃𯇉󕩤􋖗󓉴񾗠󒇪񔛏󚉄􄂯仏򻋄𠷳򄺼𫶞𚁢򬊓򧿡𱙴򪎵🐣񺢷񆦢񔢃󳩞𷐡𮸓򽭚񗚨𴮎𑎛󽰳򍋫򍬦󻼟􏫒쀵🡫񏝷򶠓󸅏񵎛򡐫󮥌񿸕񀙮󘻴򝾤􁏩𰯫𴛺򘛃");
丄 J 丳<32,8> 勈(U"Ⰴ񦫨򺋳򰂙􄎽􍼊񍣺򥦶򘫇柚􄂞𤍢񦧪񾚬񤒚󃊛𧗌󇥶񣌟󫀌󢡔򞮐򺬌򼖓򅱎뾠쳤󵭱񁬮󬳺񑚕񥆎򴆈򽶄񋘄􇯨񣺥耒񃦅񫎢􋢑񮹔񤎤򿣛񼵭𻃞𷥤񊓧𮮤𖐙򔮃󕨓󓄩񔉠𳾁󙷨񩙠󡏮󄓿񛩦񁀙󙾔做𻡽󪕿򖻂𻧬򋮤󆥄񵋬󦶊񮾧🛳򔷼󼷚򙍁󒲈񙩕󉡞󪕹񦚩򽷛񝷉󯜪񉸑񗥚䢮󉟓򞁘񳁤𠱓𦓳񶢻􅂥򂾀񻄘𧕽𚲱󹋎񉎔𞵔믈󊷘򰼤􆮚󏻏񭗝򤉎");
丐 傢{D 烶[偩],炋[偩],冚[穚;傢(){
傿 r{U"򕂭񃾆𼓋󻄔򣏠𐀀𐠔񲠽𐀀𐃣𭎣􄕾񭏶􉌥񎅷𱨾󊑛񣻸󁩓􍠧򨏶񀽱񏫞󋠾񄲱򃾿񔸣󚛹򛯐𐀀𐃷򒄾𐀀𐀀𐀀𝛮񾏲񝣄񍪇󀆿𐀀𐁑񤄳󰀀𐀇񢆃񍑸󮬿🛁󣸷󰛣􀀀𐀁񚉘񌀀𐀀𩜠򣫞񛻳􏞼񝏊􇜆񍀀𐀀𾣰񳴀𐀀𛿶򂎾𾾵񏚻󚘽񍲫񳷥򇬃󀀀𐀏󭀝񎓍󰨽𐀀𐂏񦭳󪚲񽏔𑄛񍒢𵨽􃡜򃟳򕱳񴊃󙏍󼐐񏰅񀴿󉫍򃹅񜹃󴝎񿏰𐸤񎶙󸜾𻄩󣸠񚱓󷫇򞏕𷚇񎒸󁰽򩌍󓶅񵤳󰟫󿏞񾇅񎌭󣈿򔷛𳿵󟹳􇏟𡏶򻡮񏈨󵜿􊽌򓸀𐀀𛤌𹏷󔴁񎀀𐀀򨩿󳤍񙟳󤿴򥏐𐀀𐼚򠸿󯧗󓸀𐀀𖷠󄏠𐀀𐑢񐁀󉔲󤂌񑇤𒵲𥐎𝡀񍤯𞈽򄔷󣿋񂚓󱖈􃏳񪂸񏾭󄴿񸸀󃻈󢀣󽠇󨏽󺘆񐿐𸂿􌫏􋺇񐾃􊓟𞏷𘆌񏂼񴦿􅇤󣼴𳏃󷮚񉏬𦛒񏥕𰙀󚳶𛿎󢷛󹽒􉏸󲨎񏢀𩔿񞟔񛼨𫁓󮡏񼏸񈕫񏼬󢔽𲧬򃾆򵼳󪂽𜐍𶪽񌟁󿲼񖟮򣶂򇰻󵿒񫏸񧖒񏎠󨰿􅝉򫹉𕨃􀘯􈏀􈽥񏦜񆐿򎖉𓷌𫪃􇟳𦏡񵻸񏞀񽘼󯑢󋷿󀂓󻝡󎯥񐵕񏏖񘄿򺈘򓿮񩤻󺋩򪏽􇇻񌛍򖜿񩂖򃼲𜅓󬆘󄏻񚤅񎇌󮼿򈕻󓰂򮸫󗡫󲏝𨏅󎑩󥨿󌕸򃿱񾢳􋜾򦯫񦾟񏙁򾜽󘈃󣺴𼴻󾳺󀯟򪼃񐙱𺀿󼌂򃾐󋝣󸇝𷏷󝵞񎋠𝴾󕈊󳹥􅆣󻳵񉏠𵫴󎡝򠄿𭻝𣴦񁡳󴾝򣏞򅆹񌧝󚜿񐂩񃺜򥍳󷝓򋏢󫡓񏋊𼰾󮱁𓿀񣃓􀙻򼏾򂂆񏮶񳔿󒟺𳼷󠵳󰔸󢏢񫴻񏋌񝼼𕮈񣵴󓽓󧍔򩏓񣺲󎕾󥌿񴛩򃺡򿰣󠼢񴏠󞻨񍮣􎼽𤀇򓵬󩓃󩝠򤏿򗏧񏴴񤄿򔹾𳳋󍂓󨼈󘏑񙗱񍮇𘦾󸄷𓽭򱀣􃭑𠏢󑲕񎙾񿼽󣤒󓺶𲡓󪃃񢏐񂂘񏺣󾴿򱖤𳼲󆾓󕓍󰏍򇶺񍎚󒐽𳬀񫿗񜢳􀅕𽏲񦙕񎋵𚘾񼓀񣺱񺍣󽿕򓏒񶡎񍫵򉬿󲨮󳼫󎶓󹸵񳯩񃀼񏖓𔴿𻄩󣸿󵫳򐲕󫎼񫸍񐰃󢤾𚤓􃺤󥷓󱁸򎏬򑟟񏎏󰩀󲯯򃾦󂛓󯦣󈏤󪂿񎙳򳔼񒠼򣱱􌥃󟸉𘏔𱗁񌤡񹔽񢆿񋶥𗹃󷀥񬏪񙷅񌋸󺠽𗹩򃳚񕆃󪑛򐏧򺄌񐂍򩌼𩬰񣲴󚸣󑔥􏏊𹜴񌚎􊸿󆤃􃶡񽭃󕐶񠏛􁱽񍮚𲈽򗎣񃻅󩱻󤍎􆏭򾱷񏂼󘈿󔔛򫺧𒰳󾟫򒏺񠕐񏽱󩤿񏟖󓼝񉃣󳖴񸏩𐚱񎡎񌀿𷺺򳿗򣰣󴗥򑏢󫡓񏏟𻌼𠘮񣼶򚤣􁋾񎏻򯀗񏖧󨔾򕀼򃸭󹏓􎣪񯏹񖹈񎻃󋜾󌶟񓹒𣝳􌑮񚏹󩏋񎍎􏔾󓢟󃸍󡉳󳚙󋏘𖣙񍧄򽘾񨌊񣺚򩦓󯐌񷏰򕟞񎋮𤐿𜦷򣽅񸱓󶌿򔏨󧐞񎂣󈤿񾘭󃺃󕂣􇗣𜏸󺎁񎓺󄠾򪦙򣴫򷟳􌮐󗏯񚴠񏌵񣸿򼆛񃺉󹢳󹪙򩏒󳡰񏠯󌠾򌜪𳺡􅳓󻂘󌏬򩆵񎅸󟈾󝁾𣸺𼤣󲡪񿏠􆽃񎩔𛜾򪦙򣶚򩦓󬢝𮏢󌯽񎳩󏸾󄮍󣸑𞹓󽎵񫏴񌶻񎔎󾄾󔇎󓹃𽾓󾡣򒏫񍣡񎓥񄐾󁦙󳹚󢹳󳪨򴏪񆴈񏋋󌬾񜏙󳿏󣣃􁁚𹏶𺢌񏢹󫌿𙜆񓾉񳌃􃹴󜏯􁅋񏪕󓘿򪦙򣴹򜝳󵗼󉏪񵠎񏄌񫰾򳱑񳽒𥇓􋶝𰏱񤈏񏥵򞜿򼠿󳿃񢽓􈖊𛐋󾕘񎹾󀸿𙍽𓴆򱴓󱱝𭐏񿨛񐳯񼐾򳮩𣸲󦮣󵟄𨏰𱳟񏕱񈌿𠝠󃽎󵥓􅃰󤏭񎝀񐨭񪼿񬣼񳻌󤬓󿏺󲏠򣬞񏩃򝼿񢔘󣾅򒆣􁍒򦏵򘗕񎊅񣽀󂖛񓿘񘎓󱁫򘏫󞖊񎪜􄤾񫢈񳿊򱙓􈡓󕏾󇰇񎺴󙨾󟮚𳸢񀅣􂙼򞏧򼜭񏏸񆐿򼨄𳽑񵊣􅅫񃏦𽆛񎓝󹴾󇃈񃸟􃡳􈰵񿏶󨣆񏖊𐨾񝛺򣹅򻫣󾳓𤏷􈊟񎤴񂰿񕓶𓼤򀏣􇔚񀏼񄈴񎂊󉔾񖸹򃻊󏏳󽚾򑏸񙝧񏧍򌨿􄅐򣸐񢨣󽦍򰏡󮘕񏬇񉄾񪂒񳾯򤖣􋱾񑏸񐄬񏞿𗜾𸹸󳺐􉚓􌺘񢏺򸚙񏽴򉀿򺧫𣽋🴳􃖭󌏷𫅻񏚬񙔾񻖸󣹏󪊣󼯐񟏧󴿍񎉯𫔾􄕵󳹉󘫃󵅩򔏩򄌘񎄌񷄿򪨑񃿤򶛳󽅌򿏥񺛁񎌌󏨾𻲿󣻎򫿣󵼈򎏻񹸬񏐢𲀿𧦢򤀊򧳳󻐁󲏫󆣢񎽿𢨾񦾇󓺟񱩣󳍈񥏩𚝃񏯸󘌿􉑉򳼢󛮃􉷞򒏨񚀝񎏷򳜾􉟣򣺈🋃󳮐򥏾򐏶񏥳񽰾󟲢󃻌򨎃󸣿򧏨񌮃񎟬􅌿񭿈𓽧󏦓􅯓󉏰󟖔񎞌򂠾񟊅񓺵􏐃󶆧𾏩󏒒񏨱󿘿󅺭򳺵򠌳󸱉𷏫􄲓񎢛𡰾󙧤󃼧򚢓􅄓򬏴󫺻񏷼󩨾󻴢󃸘򥕣󿂗񎏮򬐫񎠻󩈿𬓿񳼐󋌣􇴫򖏵𞻡񎸳񼰾󔇎󓺚򩦓󮨥󁏝򄃊񏵲󋸾򞪬򃻑򵤣􅬬񅏩򱾸񏣛򌬿󆗺󳼨񺛳󶿚􅏢󜛷񎼳𽘽󘧑󳹝󥂃󿝽񇏥󅠛񎀌𻀽󘷻񣾩򇿣󱙖󢏠󁴝񎶻񨰾󀈰򳸈󫦳󺟨󭏧󟫝񏰥𠠾򪦙򣷶󶗃󱗗󊏬𝏕񍥵󛤿􊍕򓸞𹺳󡌩򍏤񠻩񎍟񔜾񿨈󓹂񾢳󶣟󱏭󳸺񏇧󣤿𠒦􃼢򴸳󼋽򔏷𛨠񏺀򖬿𭥢󃽀񽼓󫇥𙏸𢰧񏺿򜈿𤩌󣾎󪷓󴏉󮏥񺛁񎵷򢜾𐀀𐀩񬃳󠀀򰐀𐀐񒳜󐰿󓽚򓹻𤋣󸿂􅏚󴝡񎻅𫠽𐀀𓺤򀏓󰀀𐀀𐀀𐀀𐀀𐀀𐁜򟐣󳌳󣏰𐁞񓀀𘀿𐀈𔀀𐆄𰀀򐏰𐂀񏀀𘀿𐀈𓼀𐡄񐀀󰐀𐂀񏀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐏐򽜽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀈𓼀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𝱃𐀄𔀀𐠃􀀀𐀊񹯄񌀀𝉂𐀈𓾼򄄳󠃀񇑀𐀀𐀀"};
L(D&v:烶)v=r.人()笗&v:炋)v=r.人()笗&v:冚)v=r.人(硊};丐 佅{J 傢*p=仳;粡;硾*磏=仳;磊 佅 关(){祏 傢 p;K 佅{&p,1,p.冚}糒 亳(碰,砡){簼<k;砙)禆/=硞+伺(-丙(禆,-35.f,35.f))絁 为(筯 逓 硞/(硞+伺(-丙(v,-28.f,28.f)))稳 侴{丁 V 偾(禑 逓{糺}硥 F 碇(籉 邆 乜{V 丆[34 逩,依[34]{碩 份=穑 伙(砄,E 以)逍 以<2||以>32)硽;也 f=砂;丆 逇=f.砛;糱<=以;砘{依 逄=緅;E 中=亠(遐 丆 逄=f.砛;路(中){份=j;K 中 逆&&j==以;}}硽;}F 亞(窀,J 伾&d,V 争,V 乡,V 亯,E 倊)J{V 俇=砧,丬=砫,亡=碨,瀡=磝;E 乿=S(7,份-1)遪 乿;磈 逫 乏=丆[份-1 逾 佚=倊 逌?V{}:倊 逆?亯:倊 逐?V{竓:倊 逮?严(乏-亡 遝:倊==4?严(俇+丬-亡-瀡 遝:倊 邹?严(丆[S(份,h+3)]-亡-瀡*筠*砍:邮(乏-亡-瀡*砵[份-h+碍*糈[份-h+碍,砍));瀡=瀡+乩(佚);丬=丬+(h<=3?争:乡);亡=亡+瀡;俇=俇+丬;V 伿=亡-俇;F 烂=瀔(伿)送 烂<360000.&&烂>砻{F 俀=碇(丬-瀡,伿)送 俀 選)K 逺 F 乔=連 礳(乨(烂)稫 亚=伿*(3.*俀/(4.*烂)稫 儅{礱(亚.x)磇(E(亚 逞)祭 了=偾(瀡+儅),伇=偾(瀡 逦 不=伿*((云-乔)/(2.*万(1.,乔))禉 促=逺 籔=h+1;j<=份;砘{磜=丆 逄,並=亡+不+了*砵[j-h 逾 买=亡+伇*砵[j-h];F 冽=硩[j-h]+(j==份||d 逹>j?亇:丸 逎 丷=禍-並)-冽,凣=禍-买)-冽-丷;路(丷<禔&&凣>36.)促=万(促,丏(禔-丷,這 穖)*丏(凣/祵,籑)礚 促;逜 俇.x<祁||俇.x>箟||俇.y<祁||俇.y>篟)丹;瀡=偾(瀡);丬=偾(丬)礚 笀}V 伆(砄,稴,V 丛,秥)J{碱=码[丌];邓 穒 V{-砍,穐;F 仭=稗 仍 选;笹 冾=7;籕{秦=籦];硅=S(份-1,7);竼(砧-碨)>(I(砫-磝)*砵 逡+2.*糥+磷))与;籐<冾;碉){笸=亞(p,d,丛,丛,磵[磬,k)送 丫>仭){仭=丫;仍=j;}碷(仭<18||仍<穎 丛;稡 逐)K V{-砍,穐;V 倝=严(砧-码[仍]硢*砍;V 丂=丛;F 仓=篗;L(V 亥:{丛,V{-砍,穐,V{},V{這 砍},V{這-砍},倝,严(倝-丛 遝,亟(砫*(-.3)紧}){亥=乩(亥 逎 佲=這 仉=逺 籥;砙)籐<冾;碉){箬=亞(p,籦],亥,丛,磵[磬,k);佲+=z;仉=万(仉,z)秢 磮=I(砧+砫+亥-依[1]硋(磮<458.)佲+=三+稯*(458.-磮 逎 中=仉+筛*佲+篾*I(亥-丛)送 中<仓){仓=中;丂=亥;綘;}磊 E 丩(砄,仧&m,E 僫,E 以,秥){乜 烰 送!烰.伙(s,以 逕 稗 僬=籌 瀄:{僫,1-僫}磖(僫!=瀄&&专<4)与;票=m.磪[瀄 逾 乂{粵;V 凐=烰.伆(s,瀄,乂,专);祔(凐-乂)>穌){亄(a,凐);++僬;碷(僬)m.禮,稻,m.下 逝 僬;}}秨 乖(V p);硯 八(J 傢&p,糇*且){砷 f[168],h[禦;簼<簀;砙)箲]=勳(j)?砬:丙(綣],祴;剚(x,f+簀,邪 刐.砿(f,h);亳(h,窥;刑.砿(h,且);亳(且,礅;划.砿(且,且+16)絁 俠(稶,絅,N 乸){砷 z[禦;八(*丽.p,x,z);祅=z+遀 K .86f*粤(p[笧)+.38f*为(砥)-.70f*为(砱)-.39f*为(p[秱)
+.12f*为(p[箣)-.26f*为(p[竘+.11f*为(祣)+窌*为(p[乸?9:7])窪 儯{D 下,乸,串,僸,俩,侞;磊 儯 傟(硾*丛,D 互,D d,D k,E order){硾 w=k-d,s=k-互;砷 x[14]={d/24,w/24,k/36,(w-礅/8,(w-究/邡 S(硞,d/4),砬,(s-8)/8,(s-礅/邡 丙((s-7)/4 遳,丙((d-互)/6 遳,籹,d-互)/16,D(order 逐),D(order==4)}笗&v:x)v=丙(v,-笲,笲);砷 a[穚,c[禦,v 逼;剱.砿(x,a)遷 64;砙)硘+=丛 逄;亳(a,遨;割.砿(a,c);亳(c,窥;勈.砿(c,v 逥 p=为(v[礦;K{p,p*为(v[碍,(硞-p)*为(v[祀,为(v[祶,p*为(v[竗,为(v[竘}絁 别(D T,D 俓,N 們,N 乒)礉!乒)K 砬;D 军=11.f+俓+7.f*們;D 丷=籹,T-8.f 逝 丷*丷/(丷*丷+军*军)絁 删(硾*t,絅,E 人,N 乒,D 互,D 兴){砷 u[禦,丛[穚;刍.砿(t,u);刪.砿(t,丛 逥 p[28]遶 28;砑)砏=为(u[礀;D 俓=丙(碼*(24.f*x[穔+32.f*x[秱),竎,26.f 逥 久=别(人,俓,窙<0,乒 逥 仵=S(D(人),18.f+俓 逥 刡=S(D(人),10.f+碼*俓 通 伷=紌,刡,1 通 串=紌,仵,1 逥 兵=串.下;路(乒&&人>=究{Z 祫=紌,仵,2 通 勉=紌,仵,4 逥 far 逵(仵-24.f)/18.f,籫;Z 做=[](J 儯&p 逓 .62f*p.下+.38f*p.乸-.15f*p.串;窆 傭=做(祫)+.52f*far*(做(勉)-做(祫));兵=做(串)+久*(傭-做(串))筮 勊=篏*砥+.27f*砱+.21f*砜+.17f*砠+.10f*p 逶;D 伉=.47f*p 逯+算*p[礄-.36f*篥-窌*p 逼-.24f*p[9]+.31f*勊+.245f*兵+.095f*伷.下-算*p[窠-.11f*p[17];D 傹=.90f*p 逯+.19f*p[礄*乒-.26f*篥-(.30f+.19f*(窙<0))*p 逼-.21f*p[9]+.14f*伷.下+算*p[礗*乒-.065f*p[19];伉=.31f*伉+.24f*粊[秱)+篐*粊[14]);傹=.31f*傹+.24f*粊[箣)+篐*粊[15]笠 仡=乒*丙((198.f-人)/96.f,籫;D 亽=傹+久*(伉-傹)+仡*(.36f*(p[秈-p[笂)+.135f*p[礄+.085f*p[礗-.08f*p[27])-.043f*p[26];K 兴+(乒?篐:.06f)*(亽-兴)稳 偮{秫 倬=1160,乤=40,B=64,儨=9;丐 伸{硙,丂,侉,么;穻[B][秱;D h[B][144];礬 伸 乶;丐 农{伸 乶;硙,享[儨];礬 N 剏(J 伸&m,砉,砡){礒<0)禎;祅=禁 逄,q=禁 逅;K 砜!=q 逈||p 逶!=q 逶||p 逯!=q 逯||砱!=q 逊 郃 丘 勋(农&r,E 京 逛&m=r.乶;r.享[r.碣=m.丂;砀 償=0;償<2;償 邛{仕(r.n<京&&r.n<m.n){砡=策-1e25;簻<m.籽 逢 簡,倦=0,丨=緥<r.n;砘{硅=r.享 逄;仈|=h==i;倦|=!剏(m,h,i);丨|=禁[h]逊==m.礫]逊 硟(仈||(!償&&倦))与;Z b=m.礫];禲=b 逇*1e-6+.38*!丨+.05*!倦;路(b 逊==3)v+=1.4-.03*b 逋;秭>乫){乫=v;k=i;碷(k<符;r.享[r.碣=k 逬}
丄 J 丳<176,32> 勓(U"Ⰰ𳷊񀎤񳁼󟄒籗򃪏񶀾𨞄򟔉񯗛𷂧󌍿𒉯󔝌쁖􅋿񞈻𹟨񗽵󹱩󍴆򜘮􇙺񨝟􅯃󂠁𼌍񆊜󩹨񶯘񔇈񡖽󆶊󁭣𜐇򝍣𧊧󩗡򚶷񵘻󟀥񛉷񽠣󉸉櫄𐻋򡮺򙽭𮙉𩑀󛌙􃠆𳑆񮒕챥񠿻󰫧𬭚􊠟񳎫񒙃񙨎𱙫񀑧񤅖􏇨𼌌󴷁𨷴񒉻򡚋𣦥򝬐󪁁򕶈󍤮󠛰􆜻󼿌󺵬񪖷󿯨𠱔󺜃𔌩񖱎󝥱񥭧켺󑖢󑮁󄜬򤂇󾈥󙋶󈼴󳉶񏙰񌉻󞈁󛔒򘆵󆋢񒣵𔻖󄉃󯨸𑠡񾻢󙏁򾿱􉨧󸕱򎖤򡭋򿸷򎞼񺠮󏬟䫳𑷑󅾮򮒂󖾳󜷰񗺈𗒦󢷒򳠇􅲛񥕈򵔵􋨂򷮘󪅊򲿩󔦬𭢹񱂤󏐝𸀠񾂝𱈒󠲴񦚂򊽨򥇺𛖶󺖳󾀔𾜕󏜾󱔢󥪟򘦴螈𩠵𧒦𺻋򯓬𿜑𠙳󃴹󆔫󥠔𧂢񠽐򶰔𥥩򱾋񘁇􉨞􂹱􍐖񽝐󑸈󷲮񲘮𖎠􋕏󼚇񔒬񺙉󧫭󰋂𢈙򕨥󃀺򿋑󏊀𧆧󼋎댭򝸒몈񂝈򥝷󸡫󽿀㨸򭼽󞿣򔜢􀰠􀺩񋨿𸅒󄌜󶉥򑔀􈄁򖬿ꨒ񞹈󎶌񩿢庫𓒩򢳾𞠉򑕪􂎿瓚򕤆򛓑󭖣󞇤񙁶󇙴󊠰󋸱񹷉󁼒󲗠󺾶񋍔䥔񃥁򖢞𰏪땸𯛤񙢕󉠂񯟄񶽚򀡈񮣅󐥢󜄥񬵩󤦧񢑟󡹚䩼򾅅򰇷𑝅􋛸񯻩󋘵񧊱񌬇򅗎󅫼񓑋񍲩򨠴𼣄򕢪񬔹𔩱󈢖󁾪𚌐멛򊨛䐤𖷦񨮔󮥔򍲻󜰩𒻘񜅋󟮮𽝓󎱭򏔬򰭊겿󅻫꩓󙑿𣞓򝣲󶤨򗎦򴼛򳢊𐨎󺲘󒾢暗򴧋򜻿󳀝񝾖򳠗񃷣𣞔񂬺񡟕𣱎򘻓𰠁𯭤񺚪򭦼񖈔󠎽쾱񍇾򮇢򏽍󊙭򀖉񁵙󡏉𽳚񖤯򝓨꒒򔋏򫱏񶡭򞢼񜜨򓚫𴁞󧁅񛰮󼛽򡾫𔢍󖁴񁮼񶐕𛍟񢞘񠐁򔕓񧋲󚬞󾙓񚜼򗷔󀇤񇫾򊶱󷖙󌺰󻰂򵬯󛂻󶿴𣕏𫼔񈦅򑐔񰮀񪦜򬄺𒢮򰞱򣄘񿼜幗򃓅򐰍򜹘󱷕򈽟󏇔𴔲좁񞏿󡳼򡭂𴔚󢼤񐓁򤚝󲷫勛󒂒򉓺񑨢󏝗򺧍竃򭗙򜛸򚼙񰰁􉚨󺭿񉺛􉙍󟤏򳾃㮊黴񟑤𻑊񎞻񸬃𦠤𼹽󃘩񥩑񌊢򝘨坯𼎷񈅇󥖑𸳐󛇜􊳨󧀷񬓇뛶񜼚񡋸󵸜󫻹򁙀𸖬􉮂󬭁򛬂􅗘􌻹񸞆򭵚񙎺𵌼𪱴򚽖󩄣󧜙倍􈥨򻓾􊈗󶻦𢶨𷠔𒲮񯶉𝱔󝵦񕧌􀁋񣓻𻁍讨򀀞𢺰򻕹񱝺𢒠񠝀򭀶򉼖薃񖠯򼀰󌼙󆿌񓛫􇾏򱖟𻓱𴷐𖾿򂫓񃣩񔒤󊜡󵱼񱌅骵򽊐񕐊󭲵񒘅򡼀𝮹🪛򦑻򕂡򐎘񦇪񜳮􉽞𾎱񗌣򃗶􍳪񈸠𘱎򲣥􉮪񫜢􃌡񕜋󹽪񺪨򍮭𾚹򂄙󝲖񁫱𴏼󀷟㒪逪񝈠󐶓񅚮򂞐򣐅񻷞񁌣󧔼򝮨􏵺􁦑񻞜򕣬񕢄򵂊􉭀𙟽冬򃠀󆙑𔜐򞽿񪥺򠾕𦒉󌛻񥊴󋜎񤱂񨆒򫞶󗂛򿘼򸐫𡪴񯇭𲓒򌧃󫎸񓿕찎󖚛􀝆󞭯󰥭򃁥򯞖񜯥񮮭򱔌񳚺򯛾󭆠񉌠󤘊𒝱񨰣愆򖛸򣓌򟾂񧔏򶹮𢻠񛷖𾩙񶖢󦪞鵿𓆬񾔶򐥷񻇄􅇳󈢬󿐭󂙝񐵍񌞥􆰏񤴠򴾩񡞆񹏝𦆝񁗿󔠒􏻷􀡠􋶆󸔒񿜝򣸐񋳲򕪷𾗅󻾁򳆹󔓉񬖨􋱪𽣞ꏮ򗘫򢆦򰽢𖟒𞬅򅍸𭨊񜐩򻁪񜾾򆷆򔣄􀣧򃇯򎣢򔲵񟗾򑶆𜰓󭴼񩗉𞥤񤩾🧭󎁁󩫹󛠍񁒟񠎽񻘜󵂷𱗓񂻈󖚉󭕶􋮉𴻡񻮥򣌿󀂄񮅅򞙨󋷬񀲥򬖢𒄗򾃤𡦺񌹚򤌔􀊞򔃳󙈊򞧗󮌋󇼃󋩻󈖐𩨆󲵃󐓣񓮪񱟫򑫶􇰀񴍛󡷾񮮥򞁵򤱑򣱉󑏖󟑲󨠜뜵򃦙񏜘󱢶򵍀𫮗󩺽񣓩񌃉𛲲񌯉󀵖򞢫󫾙􂖩򕂸󮷤򮦚哿򰾫񧁙󼭏󵟑𾣿󺫰񑪼󚆤􀸸󀞻󸗼󕣃񅀴󒩡񱨒򳚅󒿒퉒𒫤񊳖񖲳󹲭򚨣𘏊􆶭󮯿𓶄񆗣󦁾򧒩񙒌񖴧񲬽򬄓󃙩踇󱑩􂫛󭁶󎱺򔄂𓙖𢿹򚹦񖿾򸷬򤧃򭢐𿸡󲽪򷴢񆠩򛨄󳛟󎪾􀿱򒷩󣗕񃊆󦮉󶆂򉨰􊴒󉅲񂚤󺠷񆡵򷆤󨑮򹳚󨬑󒗥񭀼򦪄򆻦󤰕󦏏􌫂򤨨𧙬񃞰򪣮񮞲󰛒񸽹򰫇󩗝񂿇򽅢򌆎􉗢򠦊񸩔󰏙󠥍󽗫򛜂񬏛𗊷󰬂񏼆񦃐񒁉񄈔󼽲򒄨񙿛􎌔񥟥𙆧򐅩򱎡󏝶񘰖񌆀񤝃񚍡󤞚򑫋𮲙򡰉쵇񇾴䙒񟄆󊛲􏘲򦆕򟫴򴋑񧽰򵅭􉍗򒋉󅹨􀱧󂺚􀌁󾕐񺢭򸉒񚪪򄪇򾬻󹋬򥫕񿻅򩻷񀚜󨡢񁐞湮󽨂񮔞򲝖񚏢󽠿򈓷𼽌󺉯񟳴򾉼񵤼󀠟򌿛󈮚󥶓򡹖򀊅񠟢񫒱󕭔󩾢𖛻򌺣򐾷򓖯𝐰񖕑󕴀󣴙򂞉󔠒񳨈򥑀򌈿󸋬󙡚󳃲򸠗󠂰󺴪񛮋񀿪󬫫𱨥𕮱񌕛򨂸𕿙󄿾𛸊췲􎛃򚦥𦐎񏢉򼄙򠙑򊢂񦓙󏧏񯹁󷟰𼝱񇄥昢򨶚򅴢󅵤󷔱󡕭򹷭󜳧񌇯󗹰񔰰񰻮󺚿Ⱨ򧀉󏖹幱򱜤칃𸸸򧢬𚺓򹑪򭘱󘘥򌯟񟈉􄴖񳜔󉐌󸼽񩋇𐑿濤񱜆傍򆈍򼤤񔥎򢸤򠧤򧴺򀩵󼑹񊪞𫅥𘴢󅐰𶣛񎳢原󹌙񑸱񨙃򳶦󍰰񼬺񩬠򇁘򪖮񬫑𢲀񮼪𯑔򆵦񡅼򩒜󭡊󴳱򺌨𷁂𫄹󶹾󪕻󷘃𣀓񗬰󹲹㳤򴵞񶼱𰒃𧇖񜖢𠑦𷪙𽶳󢜱볘񠼥򨍫𕽳􋵛򍴦𢁆񷢝񇱳햎󠿤󾓡􏸓󮸨󮂏󁇋􍆫񽒍񏺜􀲓񸮨󃯶񫮀򓟌񒇆񗇓𨦝󇶖񐏾󍄸򄋘򥉟𧭅𧫙򘷔񕠑𘠚󠯲􂴛󋥓򖘭񶼼񇗀자򪌏􆴴􍦠𔧟𞚱􆱜񋋠󞌆񰚊󄛫󜬶򈛑򇮺𳁃񩍙􂠠񽆫󻘟󷁵򳪄򍧋𣪅󖛲𵻬򔾟嚙񣠬򏐉񤜼򉺁󾤧򒊄󺙺𽁃𦹥󴎊󋒀𗭳񡥠񗫡򧆙󞒥񿹧򅲳񉰈󻂄􉶋󔤶𐨀𪖾𤆜𴊕򕢰󗶹󣚻򲉨󆑥񃄑񽵊󨖧󿤔򎘿𿁀󜚏󷒏𵼣甏𭃈𬍅򜦉񌊲𶦎򸀣񋲕𔌉򳿌򁣮󷏈𳢦󉲮򎇍󛘛𐬒󟑭񣕂󸳭񮡺񐞗򮩔򜫫񵶜󿪾󖎱򃧑򬛺򜒁󠪑􂈢󲊤񏥲컏񝐂򥧗𸕃񇗽񈶾񤺧󝫠𭢮𧚨񓽃񨘤󝜲􄍼󔛫򥇄쫴򼏫𳊽𓱀𐕋򀮔􄹦񶶱󡨴򟦚𛵳􇶋񪓶󵄴󳏸򭉤񽻊󪵦񂠝󄚭񯗉𧝏񖩀𧈔򃓁򆖍񞃀󵎵󧌑򘹼𭧺񐙀𢟑𨿝󯰶򸵗񾪁󆐆򧃑𘣺򩚸񋻻􁟻򑞞񮓷󕲿󊶒𜲨𮊀󅀠𷹅򔪒󤛞􀒶𙰎򚌋񠌏􈊧󕎪󐾞諎󼚈򻤏󊝐򺙚򉭃󾢎񻿷򚡅􈘟򛠡򬐀𬯵򃤡󻢜򍶘󷗂򣂝񺭷𦙍򓑩󐃁򂏼󍧽񙔅򄺴򻊂𲔨誔񉎥򚸶񟲬䨃񺃧𔙵󃇤𮬃􂏎󘙛񷴪򧊞񤜕򅥗󰮛􌍘𩋡񀮯󀣻􁯗񰌙񯁑󽝕𥽪򵊔󛫆񩘬񑟽󹴄񳧿񃷃𢌣􈶓󉯊򌫝򚌂򟆃򖪦󦓭򱛌󺕛󊄉񻡇񊹂񹻀񹘟󬱌󼷓񡙙񅰼󶛆􉪝󆘀𕣰򿈁󫼱񑚌𲾘󫧶󡞬򊉔𸑛󰧖񛖪󨝗𝁃󇷴񘲔񮾻򠀠򞇘𜤉𦛑󠸗񻎓򲶖򢪫񭪛󹖡󸅛򜋐󇣄󎗽򨢝񁭞򴗻󅽼𒍑򬯊󍙌񛇁􇹅񩆡򵄈􏉖󐨏󊂨󳳛񫽼󒗅𓆴񆐡󢾦񧃘𦈠󘳌🂹󚦓򜰟񳏉𯶰􎕼򜤈󌾷񑭲🱊𶝂򳾉񎃘𚣫𹻞򿪀󭲰񊯺􏮒开𕭡󩃰󦣜񿹠𖚞񻱠񫡝񃔙󆇀󒐞􍠐񙔈񧶓񪁹𑔉𫯘򅠑񜉚󰭚񏹺𡛷𻼑󭙯篧􎷉򙐝󇋒򊓰🵒񒈓򦾍񲎂𐈃򣸲񠬡񨌙򸍿󢤜򎶩򑨊񘃱𕭀󷌠񍴻󪒴󽭋󿐨𵃬𮱂𒚴򴓥񧻵𧺁򍇾򿾔𧆼𳃠򖸹񮶉째򺅁󉪩􆊜耯񉡗򪣻񥨜򏍱󓫕󤹮򸥐񛧳󗗾񊪳򰝔􋞪񣜣򻸓򻩛򢤶񚡽􇤐񊂲򸔕𨁕򏝥򥑂򺾞󏚡󬌄󠃆󵭔򥫁򲮢񔅺򒋗񍾻񴷵􊾤󝁘򕋃􍬦󢏪񗮱󻌃񋝷횛򾲛򧋸󑭐𠋣󜘼𰼶񧡹󾐒󯆊񀯩񟔄󣅏𮆒򃍊𠖮򭢗򍆢񰟧𦖻򑆫𪀆𫟦󞞾󙥘󑶞󗅸󬭰񴕭􈹺𪌪񢵖󧑷񴞤𣓻𛾜󁸦򌵢񕩛򰋟𹢖ヶ񨆷󶗪𾘐󂪴򈪉𲛫񍔵󠢂񐅴򟫦󰢃🪶𛘍󃶆𬅴񘔹󕼧𘵃񘀁􍕶󨆃󍖊򿳽􅔰𚘹󒚉򏰇鸞򪰈򀅴󨦐򁻸𡬕򪥴򅦕𑯶𬒵򈬺񝡐󜻀񗲄󕼗𜤩򟱺򁊦򉹰󔞟󄃝𪱔󚴎򤿋򘁌񿧙􂞠󢊫񒩮􊧚𿊈򵬔􈦑𙍷󋌝󭇿񞧭𧹂󄺡񀭌򣦝򱸕򏪞򬍛𥱶򸛺􎂜񝠖𸞑󅯸𱉀󶕤𡹋񍗀𩰐󃦥􂬕𗚭񊘅񋨵󅋖󊳠򖶹󏤩󗈖𩽣뾜񗥒𚘇񖘘򥏅񩨍󹱃󢻵𛇉𶉆󠫚𷫏񽜠򅼕𙷂􂘶𷧃򱉤𼻊򅩟񑈦𥴬랷𰍱򣓟𠬭蒘􄹪񋁟򭦥񝯇񿴇񘲾򾛃򨽑𼗄󦆴𗭥⵬򖱙􅯫𫱟񜍋񲥟򛄖󀇮򗶥򻏒󨰝򤹈񎑝󞫔񲜭򊮲󖰩򓶛𘣞񀙎󆤇񫍄񙩗򄝱򿊶󸟷𕯸򥣇񓨤􅂮򝕯𺹋􃱗񳴶㼽󔌩𽴑򛉢񷛕򻿇򹢨񆲋򮅧򁬆񻱼󈹴㫷񸳒񠩻𑗮􊅔񣜤򟪜󦿛񫧁򖀈󷄻󺈦󦤶𰟐􏈎򿒣𒘚󒶵𔭋񛣣񿖎𛤲񇏤󖲦󲿹󨖦񐼏𛤸򞑦񜡋󐽢񋪿񅘊􊁆񛇪󤨽򱶅𒰔񂭷丆󏮿򩢽񴡄ピ򸲎𷡔򷼗󚫱󭂉𕶐񽯶񋼿𱮇𑕼򊥻􏹓􊄗򭤈𠦇򎫋􌶤󲅒򋘆󆗪𸟟𷐸񯦣񔹊𵊢󼲮񷫍󞞰󗢢񅍧񦟟􏻏󴷈􌚚𸽛󭧋򛝮񉓽򒚶򩘢𦾱񊆤󧧋򅈔􄉲𧷞񡆶񉸌򁃌󾵰񎾥񏻧񥣸𠬬񍦸󨌍򐖿𞪓󳮐򧢔𺂵𼮟򙚥򴻟񍮅񡀝񫏵񩥉񰩎򈻯򥗙󅷡񗬤򾇴𩽥򾚰񹘿񽠺󅡮𦋄𬕰򻉦񈁛𓥎𘛀򄸚񣺙󩊧󜠓񨝬򦟫󶆤񰄢򛕼𵪄򧝤񬱌𩖒𸄓󕳶񳃗񛱴񒪭񶥙𗬃򊢟ꚍ򵵛򭫱򲲶󞜄𪀌򏡻򢼲󘴟󢗹𨿟羟𒿀񙒪񍡓򩼈󳡮񡣸𬴑󜏫𳒖󊿁󍸛񾟶󗻸󤖂񢑗򺕇򱑖򖌬󂝄𷦪󃢣󾧖𷒜񾜘򯚋񸨝򽌁򜿽𚹥񃓼񝪬񜪔񈵀𞹴愒툣񨐉􆛰󰗍󊉳󳿺𔶒󞽞𡧜򭝢򷝹񣢣򷟺𮲣򌕋󋛙󚣚񣩀򒳈񔔣񞾬󩏉􄩝񑍯󫴙醝󩖜쌹򈊟򠀿𑈝󅘄󸿃񌋍󷏮𣖯򾤋󴵼񹓢𢸕񼹦𴐉𭘍񇘜𶙫𖹜󭹶󄩁瀗񁠅񑌩񋓬󒎥򸥆򊔂񮪜󄹰򢆯𣌸󋷟󨢼󅋌񣻳玴󘝮󴢖𷣷穊󖂷𻣵󴮷𝊹󱨈񌶄碸򔦾򄶪벷񿗦󁚯󸼪𫵌긭񜺞񵝗򛡨𸪏󓏽𗝟􊊱🪱򁠏񾞪񜂚򡡕끎𰾑𔫧񿨭򼂉󐏏񖟾񦖽󽍁򕜓􊑏񙍦󛑃󅺩򄝔鬥󞨫󲌲𐺺𓛬􅢏􄱍򨇁񶡱𳎏򘝰񇊥󇊍񽤈󝑾񩌘󮢭🖻񻠣󑤍񰅈񤾄􀕁󤿟񩤩󀀺񱤝𔇌􏩰񪜂𥌥󼈃󑝾򲕋𗜒󨹏񬻪򁷣󵊩𐺉𜛕𷻶🠔𑃈񇰜󱓢𚕰𑬘񷘁񥫸󥏟񻽘𲟃𞭁󳦏򀀽񿯎񓘩䢅􃚍𲘷򜓘򜽘𥃢󼞈񩆞𐭟󅏷𹈉𫢕𘫰");
丄 J 丳<32,24> 勔(U"Ⰰ𻲹𴢑妣󪉍򆞬򰹇񁦲󵆗񓉢򣟚󆕞򩇼򳡓󷪼󴄬񭕷򀴼𡅈󗧈􈂚𝰰뵯󂵼񄣷񶋢𑲪󓲛䢓푅󼛀򞩞󭝾񍡪󓄁򢑘򜒑򱘳􎜧񉇷񂨊󈷛񵫫򾯎𱑼𮰲򹉰󠇪𲱶𷬌񰵅򑚫󙅁񲚭񑀑򐱰􆾅󕼖𹣗򋝌򂔶򺭲󌁠󡓸𨠘򢹜񃓥󝜖򺿋󟯿񤾓񊡗񬑡񱣓􉠤񶾧􀚅󅉯񌘭󹫧𝑥򃐯񒯪艮􎟑𖁮񍬆簸𔈇􇀺򪫘񱬖򴸕𹐏𨸾򙅅򵾟򔫹񒬕𑻌揘𩖄󕜞򐴦򯈒򈣄𝷩𤈋򴾬򖐈扟󑡞􏟛񱼤󏓱򖧘昐𧘹󾞛𖵴򬩌򲪁񗨋򐭕󂾟񅓲󴅖󅨣󽌂񶾬񗎠󕖈񓟪񮴋񑪷򍆌񡲋뜶񌾣񊒣󃦑񣿢򭘄򵮉񞔚􉎠򉫽򒴇񍶾􈹍𢺮摴񈔇󓜉󥔻񒱲󛬲񻓍򟅞󌄝򗭨񖸥򍟕񖸙򙳯񭯠񋧱򸂲򞗏񱴦븕񛪵򓾩򱂧󃚖󟓒򌴜񖿦𙪃򶏑𫔽􁀕󎋷󉧕񄫁󆩕񝗋䗂홉򺣽򋔨򽎭𺭮񮇱𜈋򅁌񧚤򳬰񶾙􅅓񀜆򯭴𪯆񾀨𝟝񺼣񪣆򇎱󿐕󈧞􊔲򆎞򣇾𲺳󶧂򁗯򧣔򴋱򬜉񛐿񙑐󒵘𼻢򅖘񒽧򃿪򰛀󓻑􄸜􈠖񄾌򚌾񯑽㹦񮨩񥟅񤦦𞈛󢰚󧹘򫴰񡝩𫻊򅖉󻂪񣒜𚺤󗨷񤱽󈟥󁘮𕖟񶷫򢘊򧸂𠚮󩦆򈭶񳍌񂀤󷕌񁇔񹌙𡫪𹼛󏨒򧽌𑽺񣊼󧎡𞯒󩏰󒒫𢂂󯷊񎳸󺧔욯򚔨󐳏󷃡񰞕󅇻𧠋񼥅󊕛〟񑆴񃰽僩󗦻򈚕󊕞򬶏𛕻󆓁󱲊񒩑𲱅󦳹񁰓񎻐𛁞𸈥􂴅𯕍쌸󋒴𔤜򡣖󑀣𧁈񀮛𜖔󤩰񏄣򇿥𢤚񝠬񭘬鍶𘴠򗍒򿬭痓𫳳񝃭𠯡𤋕󀚽𚸛󟸩𹝑񤊆򦰰򱋴󊥪󲰘󂍕򞤤󒣭󣘎潽񲤰򣽱𕻖񮂑󑁠󰩿󷸲𠇠񸇉𧆬𭚍􀌣󜘚񍰾򛧟");
丄 J 丳<24,8> 動(U"ⱖ󯁁󧨊򐓕󘻤􎑺񏄺򛵦򧭴虇񴇯򿒒򰲌𤞥򡗲󼠆򛓫񼾒󔦬􎉠񷷈򜠋񽿏󋗿𧠝񹁳񩴎󬒈蔑񈸮򄠨򢁿𩂘񿃂󞮍񔽏񁖞񔓶󀕳𳿄򋖧񾜖󾑎󉑗𩣠󰉃񩑾񷠿񰉐󵘀񿌶𕠡󐛉𛥼񵺼􋫯򐼆򊴽䎽񹋎𥷖񿼶񜳳󃭓󑪭󧪄򺤫􄍿𸖄􏩽󱓸񮽗󮯯􈣠򰇲򦶏񃡵򉗧󀴗𽏶󕟾󕀞𠲭塎񬯚𜭙򻎼򦝻𬫴񞯨񪕶񤂔񗎆𚱃􋐝󍑺􊕦񳽳");
丄 J 丳<176,16> 剳(U"ⴹ󁗀񚉩旜񳚨񔮓񗨡󽊷𾼙򉉫򡴣󖷽򇛯񺜾𚤂𹏠򗍿𿄔񵆳򁲗𬛽򇄝񖞁񴾋𛥏󐩱󛶱򉮧󇋶򉆒򺋕򏎷󗤋󭽯򢀥񝦨󕾅𙅁񉷟򢛮𗾼𹕜񈘛𒒊񋩏󠜟򁹘񝵱񒟡񲩆𫼫򣘜󜭞󭜤񜛮񼷉򼦪򁖭񛜂񂺪󁿣񻓅󟄖񢀾򡈇񹖈񫡱񙉷󨧖󗚢𢜈􄮎򃼔􎪜󹏷򲉲󦺢𢗤򹗽󲕂𗣬𓇣𔑢񌱏𤝡񮹨𠇴򳓢򍂿󘥇𷘎񲁴򮱀󙢭񬄎񑃏󯆙񪶦񖀞񀶧􆺾𷧙񻽰񇎛󄁳񭲑򚌐򇡓񷳟𜷍򤌊󪟍򟁺񝸫񅕸񐚤􊵅󺡹󘾁𧑗󢙂󬮪񡛈򈏋𛔓򢙡𠁖򜺛򭂭񀙹󪐅񑮦񒈘􂁹𜹇𣵟怦򲒂򂽩𵄘򴗢󩇤񪦞𪦡􊦰񀗟𔜻𯬆򼽪氭򻋅򕙹𶤏󬏂񬀭𷉔񕫭𫠔𘋰񿅁񨏱󀯽񵛜򒶓𯮃𼖼噼𯛑𔸷򜭯󄅤𧲘񑍹𬿆􂆫񏫮󈀃󵔍銠򅕺񡰢򊃽򝫟󛥕󤸞򋌚􇱐򦙢󰡽𙤥򖪊񩰿🶋􁨠𻴑𚇲񒇝𯑾􅢩𲖣򎎧񄡱󔎚񋜱𹡡􃷥󞏝󉍃󒉹򨎰鱪󏬖򻏾򺰯󅻈񞒗𒢗𤽎񳨙퀐񟋾󒳞󾊛𤶒􂷆򞰄񆍳𙊯򙓙񔴀񄔯󵗷󶥫񁕸񏘫付򵓧𤈥򀖚񴧅򘃇죪󄗢𞯕򁘛󶴺񐬄𞺘𮞢󃙋𝇬򮭐򆾘򫙄茭􈹊񓆣𷒮󃹤򪫏񤸜񗭭퇙񳇾󜩸񱭀񶉺񎄵򞑢󭀷񱥉񺎸򢹝򤸭𕂘򮥔񧝳񭁆񾸱𨁶󁦗𻽄򮨬𺷀󳤦󆂻򴯼񰣡𽅣򪿄񱘰펒񀖲񴠾𮱤󊶨򋟍򦙫󀼫񗗂󫀻񏧯񾥐󂜺󙞼𫣜𸼷򮵟𴴆񉟁󯳁񃏡񏔟񰥗񧬕򔆛󺭔𲬫򥰛򳮿򟟖􀫾򎥡򔏄򨆻񵆰򥳷񖍾􈶤󿭇􆏀򼏌񨂏󿩹􊼛󫃁󬰶񼗪𩨹𓮱񎼍򳑲𢭈꣙󧿯􁽋蟳󍴰򅿤񛮥񰗿𜑊󥹘񡀹񩟆񜠓񬄴󜽪󸍅󵍚􍇾𴔴󕒋򣣁񶷄󮀳򅤃򏈕󍔦񃕸󋦱򹷙񼲰󌧷󛰀󒗄󲂄򍴂񬶭򩋦񧽢𱤺񴐼󝱐󔠜񣯜򃑏󥇨񪓾򉃬𪥾񉰊󫋐𛿍𧂎񫬗󅃆𣝋󇱪𲐛𱘇󝒇󛬫񜷸歶󪘌񅯁񞪹𾌣񻳅󨐧񒿘𸋹󸜭𕠂򕷶󏪓񘥝􈇴񩂾򛩖򘧄꒲񎚇񦫗𹸪𻒾񶍌򷴀񰇂𨾿󢆼𶀣𹺅𤮳󈵧񶝴󬰏󫄅偣󍂸𜪏򆚔򮏃񸂚񎾛򘲼򕻂񋦚󴼘򝬤􈔗󷱫󿢖􏳛񳽎񈊰𬹌𞩿򔖟򤑣𫢺􍃄򛫇􎣀񺼛򧳀햤񵱥𜷩󘲛񡙭񣽥񑁝񲷋򤝌򇔁򯠄򣿓󳸕񙰨𣈱񒶶󦳉𔝩񺤿𕔷񣷝񤝤𰒚򞗳򳳤󽙰򼁸􇯠񬗝񟗴󫸡󎉆󋗝􂝜񋜦𢲞񬩙󟡋󯾽󈎎󲅞󳤇񓑿󣿠񛟻򤗾𷝬񨒹󈆍󨛊򂪙򻈭𓠌򶎞򌑌񯪏񌦘񌡮􅾺񀰄򬨲򦹑嵅򍞌񗣌󚩈񒉻񴪻􍣋􀟭􄝦񩃊􆉏泘򦨙򓥀𳚓𣉧򺃔󺥽󸌘򣑿𗼤񟣗񊌶񻺳𪤌񭳡􅌕򯒘􆧷򢢺􉿮󱰻񶞾򩫃𓫽𳺉훎󦆼􆟺񼱽񕘘멾򈾢򬿜񦒞􌔗𡘑񁚊鱌򚶖򪁽𙱦񉋒񹃽񧗳䚺𴬧󤸍򏐜򣉼򰔩渼𦈫񶀸񱁀򳝌򹭫򦁹񖄋𶾣򝌇󴩟􂸏򚥣󙖑󵌤򁙆𸟦󉐐𦤰𥛺򬕕󕱋񡋱񲽪󰢔򆘁󓺨񶒜뀊󣐕󖨛򪗁򏊞򱌬󪬘ㆶ􆤾󣹲󌗑𼂀񞶯󋇲󄲞񰆬럥񖘡񥦭񏵖𶌷𘿮򋯽񅝥򾺤򖱟򒼏􉻬󝐎򋄯𹈣񴝤񪢦򊠔󨛢𦯯󫷸󩵟򈖖󡔐񉏸􎘨𥈅𩨳򡰎𖭯򆯳𩢉񰿓𧎛򕆃򸥜󚙭򵹎򩹠󓉔񩛲񳞿򓐾􏖟𲄅򼘋򭮂󲳰􊖴򓄉񥩃񀬚򗙤󍁗󱎩󳎪𥡽񰅄񨉘🠲􆣋񔃥󭴥򋾩𽑁𱦉񤽳󍩦􊐅𵊙󭘶󷗻󧱾񮀥󳮪𙶺𲊶񿟰񣓺򌻎󿂊🈕򸁛򦷔󚍂󹕳󧜰󇈌𰽀󑍀𺳛򪓣񻖘򻵸񪧔󛹾醆񼕡󴟖񊱩񀒧𰓳򸁋񨤼󼆝񄌛򂭋􇵣񝧨񖜁񩍡񔻑򞫓񔅜񗇆򽓎񡊮򓰲򐴶򥙈󋦐񆋬򐢴񣕮𲇶񈐍򥠽󋔙򕮢𠐈󾭁盥􃨏󞬎􅭴򂑇􁋦󐏺򰖣𢗑񁺅򪬞򅟖󐕪񱏶󹀅󰎙򁑷򭗷򰀠陎𝯱𖧞󄖬򓸳󑸆󿧦치󺋷󫿙񧇳𻶨󚲺𙾖𬣇񧑩􎰞򿯚𫞳񙅱󿡢򘴓󰍑񙎸򨅋󫟂𮓨𼏨󘬬򺧃򡃍񂄌𥢆񈫑򣱇򈊰𱛇𓻴򺾤󓿻򟫨󙡣𢲂𺮷򑾹񂭥򾹥󠁬􄉠񉄨񻸅񬿔𽲡젬񢫏𣃛򭥃󴤿򅆊𪐗򛉾󑆔𬞏菸񆳰񔊮𴏆󵃙󧣱𳈖򽈵򣑒𭽰𡩩𑕑𫱠𙍽󸳭򩜯󭯁򠇶򕫹򚍥󏔖󈷱𧠡򰲴𵆏򶾁򔎋񌠾󯛓𴥠򥽺򘤹󾔔󸸫𬢹򈵂䏡񈂫󴱟񦎇𚋋􇬮𷐟򹴭𸕴򕁙󐲪񁢎򓻑𗿂񁳌􅡓󆀟򆿥𴏄񕌩񸧻𻜆򖊷򌡪񱀬񍹹荝󍢟򻤨񲒖󲫅񌇘󵎡𸑺󚖌񎣑󇴳򺭊𬜞𚤞𑶩񎦝󿰺򶠾񊴅񯬜񠃉𸘊򮉂󾸐𗺻𚦚򬍴􏎽񁴫񲀽𑹹띣􆟈󶪽󸳠񂷉𖂘󯞊󝽰𖛲𩃢󵴀򖘳񤶿򩂱󖨒򎘄򛢰񑷳񹊰󴅎󀲆񏢐󉐴򍭜񂫗򕐟񜔠񁸪򥮗񌷫󙵫󌥤𑴊𹿽򙐼򸪐𐴡𔕧񍈞񘈦򴠶􃡌𙉽矔򨬎𓸲򶪒􇝖󱽐񷋉󹸠𱝣񖞺򼄿񚵑񨢵𿿤􋶁󙺫󝌟򭗋");
丄 J 丳<16,16> 剴(U"Ⰷ򣌅󯆽񊛲񝊍󄺴󔕚񇽿򪡨򀸠𲟻񮽈򔗷򸋞򌘅򁲧󰆷󛷾񢵤񌑠񧐯񣄯󜹴򕎌󛂯㘰񨈹򍴋򵅫󙋍󒢂񷿈򨔚る򸨖򴢙󨨛񖓤𥴡򣒅􆻲򊶟񪔅񞂳񋘄򗙦󱪺󀓵𛫲𪚵񀥼󼶩󳋡񢮲􊯸􃱛񯻝򭷬𕞴󁏩򪡽񸫃𼍇򦕬󄝛񐟣򝻩򗞈򌇙񞮀񟌌򷡥󷽃𣄃𻬵񚘪򁲩􊺀򳫯󨱊򱑗𵤚񽘩򍇦򯩛󹲼򟥌􎟫󲤽񬷕򴌯𭝻􇜯򘛱􀾳񸦝𷨵𩪿󎜸񱖁񀓾󂓺򸃋勞󇉔񼹢񜇇򻮾񑳝򚥜󧯇𷊂򡚏񂬭򄻯򓙌񢷹񿉈𜎭🬶򅖳𗖃񜊋𘃳𮯇󦐒񔎾򹤰󔃴󼞆񻺴𵘉񣖋󈤿󝀺󣁤񦴄􍬰񯥞񕣼򼒇񠤆򧈝󥺈");
丄 J 丳<16,16> 創(U"Ⰸ񐘭򋢝󰿓󼹹󧻭㇭񈟛񻭇󟲕󒪪򴸛󼈣򓮩񮺊􉧞𜡀򋶎󔈘𿲮񔼈򝛠𱖤񎾆񩫊􅁾񌖆嶼񒲫񫻬򧊤򫶈򱻚󱦜󨲃󁡿🷃𫴪񢅪󁨼🳟󌨶􎫴󦹙𹞤򩛖𾪃򲥔򘼰񅟦񣭉󫭁򹭔󻴤񁅄󸂁󹾢񹽢񿨺􌽱񣧤񺶧󆷊񤼇𛳰𔇂𧝋򱊉𞦵󀯭񁑠񗄩񁖤𘫔񈟮詢𢫴񱮕󈭘򂄮񆾨񡰊񼙀󤣪󩸉𭫣猪񔍨󠶯𻀛󁌣𳀴名𪅣􀼛󇢞񿠍𒍵𪹂񬣳󳳧񾿁󵦷嬴𣍢򻯃񱨌򨘚򈋲󇚶򷛽󮧓񗼑");
丐 公{D 烶[176],炋[176],冝,儆[9];公(){傿 r{U"󮉌󋵂󳏓󹜅򗯖􄖮󍑌񌨻󄗌򓷩񎀳􅛢򅏷񉇱񎰄𰼾񓣊󳶅񓸣󵶊𶯧󬊫󍝄𥊼򏧳󣸫􌍓󰓬񘏝𧓗񍴥񄜿𖱜􋴺󳍣󨬓򫏜􍢉񍢔򖴿􄺬󳷰򤘃󼔺򢯌򽚫񏄪򞮽󽝪󓴞𮳋󇀨󗏴򒢇񐟇𭠾𜂀񔁕𶄤𜳑񀐏󫊉񐀄􅄿񟩍񓿢𠠓􁒎󐏵𰑬񐗆񃙀󶾨򃽂񍯛󬹠𮐈򤯄񏙳򢅀􉄺󔀭󴰳󵮝񆐀󫢽񏵠􂅀󙄈򃺚𬺣󿮜󽯟𢢫񐦳򦜿󈝛򳽔󼡄𚻜񭐄󷜝񐃮򬬾𯻤򳾰򷴃󥫝򯏙񣸖񐤴󣨾򄤜𣰓􈲳󶂝򓏤󗙪񎇬񃨾񾛻򃽣񆠳􏊵󡏔򬑘󍟇򎲽񧲘񳸋𓻋󶪆𓏳񅰯񏃿🰾󇤺򳿉󟄳󻰳𔯢𴽄񎜆񣨾􋐼򣨒񳂳􆒯񔏫񵇮񍩑񩼽񠈘󳷅򼅣􉎋𙯱𽪐񍚬򲜾򍨥򣿱𪖓􀴹𠏣􍘝񏿔􃀾񅩺𳼘򦤃􂦱򙏿𵕀񏲛𬜾񸕞󓵐񠐛󥲮󊍴񏊲񏫹󠮽򨤬󛸟󱄃􇦧򯏔򫭩󌵭񟈺󂠟򓿛󪲳󨅋󼏉񚋒񍁏񡲽򯉴𳴞󀊃󦎯󌏇𖔺񎈤􌐾􆯡򃽕󸰣􎃛󿏶򌎵񎴶󇠿񌔹򳿗𫓃􏖗󔯤󇴮񏠓􈀾񲵢􃺀򔘳򴯃󏏜򬼓񎯃񀒾񡠱󓽜󶉣󰰚򯏞󬃜񎖂򎶽򛷟􃺙򌊣􂺫𽏽񉉳񎆱󨨾󃾥󓹹󹖳􊢨򁏤򠨗󏝒𵂿򯇻𓽾򍰃󲶵𳏳𡴈񎇌󷔾𫇘򳸟󙇓󠀀𐀉𬼗񏨲𳭀𝃎񳵶𓫳󿰠􌏂󒊭񌉽񔸿񆙒򛻃򵴃󩇈𡏺򧾭񎡨򇈾񡴔򣻋򭟣󵺦򄏻𔇧񏹽񒨿򒙾񃹯𖫃󵷊𬏻𷓧񍞠𧠾󈜆񓺿񮆓􅩋𜏷򾿳񎜉򁜿򽖃򣼩򹾣󥉽򤏩򽊽񎾐񉸾𹯨񳼇񯻃󺕴𮏳񭁣񎞛𚜿󂙾􃷑񓂃􅻹󃏪񬏢񏀜񿴿򤃋򃽹򝨓􏬒𞐂𗀠񐹨𡱀󡳹񓼯򆻣􁰳𕐋򈛊񏤥𐅀򷳿𣼹򼭓􌷌󜏖󡛧񏞴񼰿𙃠󤀪򓥴🴰𮐉󗰖񐨓󋀿𲆅𴀽񎓣􈍼𒐏򀑧񎎮򎨿󻲡񄂥󺋔𔘁򱐂񮸭񐎫􀝀𥣂󣿈󠸳􌺇񇏿𩜆񏛋𝐿񊟢򣽩󎃓􉎶񐏾񻾉񏱓򱬿񊩄𣼦񾧳􇢿򩏱򨓢񎻕򺔾񤥣𳹀𪆃􁤲􏏦󾟿񎏱񚘾󱀦󳹹񴕣􇃈󒏯􎴖񏡝򈄾󳥌񣸗򽑓󼻺􎏭򻏉񎉒򊐾񪁸򣻏𧠣󽬑𶏻𴲱񎤾󷰾󘯭򣹤񷁳􍝦𐏱򩨿񎅿񏠾󋑬𣹄񼯃󽽓􁏛򚤑񎎽🀾񦺪񃹠򌡃󲌂𳏬󬳌񍎘𴼿𿅺𓺴󊘃􎧸񜏿񲒟񎝍񉠾󝳌󓴾𠦣􀹨򾏤򓖛񎊩𽼾򰣛򣻏𴢃󶱘󾏠򜧷񎸹񜔾򕵰𣽿󛣣󻄦󇏹򱾫񏙝񺜿󃶩𳿪񒴳􆬺񌏵򩐗񏩾񜰾􁫃򃼐򡇳􌷌󜏗󲮕񎜌򜈾􏻑񳾿񐲣󼆊𲏷󁴗񏜠񠨿򬊑񣾪󛨃󷥤񦏼򪠢񏈞𥠿󅎮񃻉󷇣􇜧󂏯􉻌񎦖􅴿򺲲𓼊򂨣􀭲򲏰􃖪񏢬󊴾󿫽򳺵񊸳󷌍񕏬󬳌񍯛񍈾󙌂򓼧򾨓󶋔􂏯񮌰񎷗🬽󪬼򣻐񙃣􀀀򐏰񋙀񏷜􄈿񥪔򓼛󗕃􆛑񶏽񗩸񏀀𘀿󤞧򓽦󡙣􀀀"};L(Z&x:烶)x=r.人();L(Z&x:炋)x=r.人();冝=r.人();L(Z&x:儆)x=r.人();}};丄 J 公 俬;
丄 硯 剛(砉,碒,E 乯,碰){祅=乶.禆;举(乶.h 逄,80,x 通 z=乶.h 逄+80;E 倫=碡-t,俅=倫-祣;N 乳=砱 逮;空[礗={砥*1e-6f,D(乯),D(乶.侉),倫/32.f,祣/竎,俅/竎,p 逶/800.f,p 逯/800.f,p 逼*碼,D(p[9]),p[礄*碼};籐<5;碉)a[11+k]=D(砱==k);籐<遀 碉)x[80+k]逵 磽,祴;举(z,64,x+96 逥 y=万(上(z[41]*2800.f)-950.f,砬 逥 乊=俅-(乳?砬:侎(竂-笱 逥 倖=侎(竂+笱;D b[礗={乊/8,(乊-8)/8,(俅-倖)/8,D(乊<0),D(乊<3),D(俅 邤),D(乳&&俅 邤),D(乳&&俅<0),籹,D(倫-8))/24.f,連 笍(D(稈,倫 逸,D(倫 邤),D(倫<=礅,D(篥 遫,D(篥)/8.f,D(砜==砠),(上(z[41])*2800.f-2000.f)/1800.f};籐<遀 碉)x[簄+k]逵 b 逅,祴;籐<竑;碉)x 逅=丙((x 逅-俬.烶[硧/俬.炋 逅,-6.f,6.f)窪 價{D 伄 透,倕 透,九,乸,俻;礬 價 勌(絅,竢,E 伴,秼,E 乯,N 业){價 r{};砷 u[禦,v[秈,a 逼,t[礗;勓.砿(x,u);亳(u,窥;勔.砿(u,達 亳(v,究;動.砿(v,a)遷 3;砘{r.伄 逄=硘;r.倕 逄=粤(a[j+祶-乯;磋!业)K r;r.九=为(a 逯);r.乸=r.九*为(a[7]硋(丨 逮&&伴 遫{簦>=速 T 邤){r.乸=r.九;r.俻=俬.儆[T]秤 r.乸=砬;}丶{剳.砿(x,u);亳(u,礅;剴.砿(u,達 亳(v,礅;創.砿(v,t 逥 烾=*連 max_element(t,t+9),z=緥<9;砘{D p=伺(t 逄-烾);z+=p;r.俻+=p*俬.儆 逄;}r.俻/=z 進 r;}秪 剐(碒,E 乯)逍 乯>逗 乯<-1||乶.n==穒 乶.丂;农 伵{};伵.乶=乶;勋(伵,儨 邘 凑=O,偆=O;簻<伵.籽 逛 m=乶.x[伵.享[笿;凑|=m 逊==3&&m[礄>速 碡-t-m 逋>8;偆|=m 逊==0;}J N 剜=凑&&偆;J N 冞=剜;D 亓=砬;穼=箜 丛[9 逩,乐 透{};價 倾[9]遶 伵.籽){砉=伵.享 适;D x[竑];剛(j,t,乯,x 通 m=乶.禆;倾 适=勌(x,m 逊,m[礄,碡-t-m 逋,乯,冞 逥 u=0,v=籌 硕<3;碉 逤 p=倾 适.伄[k]硈!i)乐 逅=p;D 不=p-乐 逅;u+=不/3;v+=不*不/3;磋!i)与;D 北=.016f+.55f*乨(籹,v-u*u));丛[祋(乶.禆 逇-乶.x[乶.丂][礦*1e-6f+俬.冝*(u-北)送 丛 适>亓){丂=i;亓=丛 适;筇 乷=丂;路(冞){亓=-1e30f;簻<伵.籽 逤 中=0,u=0,v=緥<3;砘{空=倾 适.倕 逄;D d=a-倾[丂].倕 逄;中+=a/3;u+=d/3;v+=d*d/3;}硼&z=倾 适;D 亽=丛 适+笲*(中-.35f*乨(籹,v-u*u 逸+.8f*z.乸*z.俻;路(亽>亓){亓=亽;乷=i;}礁 伵.享[乷];磢 仄{窇 冟[穚[80]窪 兑{D 侪=0,勖=0,中=0;礬 D 兒 邦;秪 偭=0;硯 伒(稶,粆 亲*a,E&n,兑*焁){碱=*丽.p;Z c=碟;乾(32)窇 h 邦[穘,亞[乤]逼,佮 邦[禦;乾(32)窇 侐 邦[72];N 冠=O;窇 儠 邦;穬 傠 邦;籯=偭;i<籽){窊 邖(i%2)&&硄(7090)){n=i;逰 儠 适=砬;傠 适=O;笼=砝.f;砷 f[496 逩,僺[穘;八(p,x,佮[礀;簼<筦;砙)箲]逵 綣],祴;紖(f+簀,f+191,砬);紖(f+208,f+禥,砬)逳 佮 适,32,f+筦);祑=砝.亘;
侲*假=仳;路(丒){假=冇 适;你(假,3,侲{}递 剙(x,f+352,砝.砾.介,假)送 假)剰(x,糉,假,f+352,兪[礀;祑=礥(砝.亘)f[479+砝.亘]=硞;侐 适[0]=f[383]章+416,64,竹+1)章+禥,3,竹+65 遂 僻=糉,俵=僻-砝 邟;竹[68]=S(5.f,僻/筪);竹[69]逵(僻-砋)/8.f,祴;竹[70]逵(俵-8)/8.f,祴;竹[71]逵(俵-万(8.f,24.f*x[穔))/14.f,祴;Z w=兪 适;举(w+32 遇,f+簀);籐<7;碉)f[竏+k]=w[39+k]-w[32+k];f[127]=w[46]-俗(冇 适[礦;举(竹+68,4,f+磗)逳 w+60,4,f+132);砷 侾[350]章+0,136,侾+0)章+191,17,侾+136)章+禥,簀,侾+153)章+368,6,侾+257)章+383,9,侾+263)章+400,6,侾+272)章+416,72,侾+278);刓.砿(侾,僺);亳(僺,48);刔.砿(僺,h[礀;亳(h 适,48);刁.砿(h 适,亞[礀;f[383]=0;你(f+416,64,砬);磼=砝.砾;路(砝.伴>=2)傠 适=丒;路(糄&&硹&&砝.亦!=31 逤 乎=穑 乸=O,九=O,凒=O;籔=352;j<480;j+=窥{乎+=箲+1 遡;九|=f[筻 遡;乸|=箲 遡&&箲+5]>.01f;凒|=(箲 遡||箲+1 遡)&&箲+4]<.15f;}傠 适|=!乎&&籋>=26.f&&磓>=7.f&&!乸;D 促=乖({亪-紐,砆.砹}笠 丮 逵(砋-簿-促+5.f)/竎,籫*丙((砋-16.f)/55.f,籫;儠 适=丮*(窌*(乎 遫+.0375f*乎+.06f*(凒&&籋<26)+.058f*(磓<16&&九)+.115f*乸+.035f*(乸&&九)硊}偭=n;緩)礉!砝.砾.介)冠|=傠 适;}緩){砷 f[穚,傰[竏],t[竜,y[8]逳 h 适,48,f)逳 佮 适+16 遇,f+48);刕.砿(f,傰);亳(傰,48)逳 竹,72,傰+48);刨.砿(傰,t);亳(t,80)逳 t,80,仄::冟[礀;利.砿(t,y 通 z=亞[租(砺>=1160 逛 w=偮::乶.h 适;举(t,80,w)逳 砝.f+2,邡 w+80)逳 砝.f+31,20,w+92)逳 砝.f+72,32,w+112)筮 串=窢*粤(y[礦,侫=窢*粤(y[碍;D 丫=穅[祀-穅[祶;D 中=c 逋*串+c 逶*侫+c 逯*丫+c[7]*穅[竗-c 逼*穅[竘-c[9]*穅[6]笠 俩 逵(砋-9.f)/32.f,籫;中-=俩*(c[礄*秙[礦+c[穔*秙 逊)硋(砝.f[65 遡)中+=c[39]*(秙[祀-秙[祶-穅[竗+穅 逶)秃 人=糉;路(人<235&&籞 逤 亣=删(t,砝.f,人,笝,D(砝 邟),中);中+=(亣-中)*S(硞,(235.f-人)/72.f);}兒 适=粤(z[竗;焁 适.侪=中-(冠?儠 适*c[28]:砬 递}丐 俿{稉{窆 v=-1e8f;E 勍=穑 佌()祧 v>-1e7f;}丘 M(磛&x,D 中,E 匘)逍 中>v){r=x;v=中;勍=匘;}}磊 E 乖(V p){碒=1;仕(t<27&&!禟(p,t))筕;K t;}礹 儿(糀 逓 乌(硆)<逻 乌(籊)<逻 簿>=遃 簿 遹 30,砋)&&硎!=临::债&&乃(码[硆],砂)稳 其{丁 V 产(V d){祔(d)<硏)K 乩(d);稘=上(稺 邿=上(窂 邘 穧=x<y;路(穧)連 穧(磩);丄 硼 凮=笽<E,30>r{}遶 30;砑)离=笅(1680-i*i)禰 r;}(禉 亓=碵;磻=0,v=0;簻<30;砑 逭 p=x*凮 适+y*i;路(p>亓){亓=p;u=凮 适;v=i;碷(穧)連 穧(u,v 逝{F(稺<0?-u:u),F(窂<0?-v:v)}硥 F 佫(絞 1.55*糧+1.42*硶[穃,窵)]+穌;}祎 剝(窀,磜,砡,V*串=仳){碅=砧,v=砫;縷;籯=k;i>0;i--砮 乡=产(q-a-砨[i]硋(串&&i==k)*串=乡;v=v+乡;a=a+v;路(碧<乻||碧>仁||硿<乻||硿>秹||
S(碧,亪-碧)+S(硿,稲-硿)<1426.){禞 x=碧,y=硿,遣 砶,違 破;緋,祸,O,祁,秄,糹;a={糬;v=遆 硨(碂};}v={礱(邅}礚 笈-q)硥 禌(糲,硰){礇=砆;箭=祘;路(紙||祩==硆||乊<逗 乊>佫(砸 逕 乊;給 遪 烰.並;++h){竦=烰.q 逡;籕{F 们=籦]碥<=h?丸:449.;F 凓=糥+们+佫(h);祔(q-紞[禒>凓*凓)穭 伹=剝(籦],q,h)-们;路(伹 選)乊=S(乊,S(-穌,伹)硊}K 乊;}}丐 倅{俿 傆 逈;俿 僅[秈;俿 侧 逋,传 逋,侼,stall,俱,冿,傭,确,乛,偙,乸,傡,偛,亨,傱;窫=0,勗=0,剞=0,剑=0,TD=0;俿 乂 逋,仠 逶,仡 逋,六 逋;E 乇=0,佒=箜 亓=-1e8f;丘 俎(砄,礝,稶,硰){++両 送!儿(磡 逕;礇=砆;E 侠=砋-砸;路(籍 逤 亸=丙(祘,-云,丸)-.75*砸;路(侠 邤)乸.硦,亸,両)送 祘 遌)偙.硦,90-8*砸+篿*邻 這 祵)邜;傡.硦,亸+(侠 邤&&祘>=26?330:0)邜;硱.之)傱.硦,亸,両)窩}路(紘){乛.硦,磓+邻-丸,丸)邜 窩}路(侠<第!硹||磓<-穌||祙<-砍||砸>24)K;N 僕=砋<=30;路(祩==硆&&砸>=6&&砸<=14 逘>=20 邱 175&&磓>=逻 祙>=-10&&祘>=-95&&禄>=-245 逛&世=码[硆];E 磮=I(籡-世 邞<緦-世.p)礛;Z&优=码[磮 逾 炈=优.p+优.砨[砸];F 伀=粄-世.砟;続(硑-炈)-硩[砸]-丸;F 乥=上(絶-炈 逞,佱=綒(硑.砳-2250. 逎 礟=箙*邻-篖,神)+篿*絖-禕,穗)+竾*丏(磓,這 350. 逎 二=伀/稈,砸),乊=丏(粄-炈.x,-砼,秺)送 伀>称&&糵>-篖){傆 逇.硦,.49*伀+.29*乊+筞*二+礟+.16*丏(不,-丸,乻)-.20*佱 邜;傆 逊.硦,.29*伀+.17*乊+.59*二+礟+.24*丏(乥,這 2100.)-.34*佱+95.*(秖 遫,両)那 祘<(僕?-675:-190)||禄<(僕?-750:-470 逕;N 剒=禟(硑,侠)硈!剒 逘>6)K;++勗;竢=2*(祩!=硆)+(秖 遫;N 乬=秖>0,佇=祩==硆;竤=粄-簽,遢 上(硑.砳;F 亞=邻-360.,560.)+.64*S(乻,磓)+.47*絖-穗,370.)+箙*丏(祙,-篖,115.)-篼*硝,dy-碽;F 傩=.0009*亞+.00014*簒.009*砸-竾*(祙<-郂-篻*(禄<祥;N 傲=祘>=36&&磓>7&&祙>=-6&&禄>=-65;D 丫=傩;路(笎){亲 a{};a.丕={r,磎,磎};硱.之)亄(a.丧.磪[硆],竬);兩(s,a,m,邪 丫=俠(丽,a.f,笝)+筛*傩;++剞;磋!佇&&祘>=-60.&&磓>=遃 禄>=-穖 逢 勎=(粷 遌?礕)+2*(粬 遌?礕)+4*(上(粷)>上(粬)秃 倚=(砸<=5?0:砸<=10?笨 逎 勘=.51*丫+.00038*邻-60.,310.)+.00038*S(神,磓)+.00027*絖-穖,神)+.000079*簒.016*砸-.00012*硝,dy-祕);僅[勎+8*倚].硦,勘,両)硟(傲)++剑;亓=万(亓,丫);侧[邬 丫,両)送 佒 郅&&傲){乂[邬 丫+.14*筶,(祘-85.)/神)+.17*筶,(磓-穷)/165.)+.14*筶,(禄-簈)/穖)-.016*砸 邜;仡[邬 稬*丫+.00011*簒.00014*dy+.00075*亞+.05*S(5,穃,侠-糗))-.02*上(侠-糗-7)邜 硟(佒>=逻 傲 逫 下{亪,三},v=严(下-硑 逎 働=三,僼=三;籯:{笭}){碅=码[碁+籁.砨[砸]-硑;V 侹=a-v*丙(碧*砶+硿*破,這 I(下-硑));僼=S(僼,I(侹)-硩[砸]);働=S(働,笈)-硩[砸])秢 乳=.00043*丙(僼,-砼,砼)+.00023*丙(働,-云,硏 逎 助=糗+砸;六[邬.52*丫+乳-.07*助+.00021*簒.00017*dy+.00023*亞,両)硟(傲 逭 丣=硝,dy-1280. 逎 儡=.00026*簒.00014*丣-.021*砸;侼.硦,篿*丫+儡+.00042*亞 邜;stall.硦,.20*丫+.00096*亞+.027*砸-.00013*上(dx)邜;傭.硦,竾*丫+.00115*亞-.00012*丣 邜;确.硦,丫+篼*儡,両)硈!佇)俱.硦,.50*丫+.00024*簒.00023*丣+.00030*亞,両)送 佇&&!乬)偛.硦,.37*丫+儡+.00047*亞,両)送 佇&&乬)亨.硦,.36*丫+.00035*亞-.00019*上(dy-1540.)-.00018*上(粄-8220.)
-.006*砸+.00005*上(粬)邜;传[邬.00048*亞+.0003*簒.00024*丣+.17*丫-.017*砸 邜;禝(僕)冿.硦,.38*丫+.00043*簒.00024*dy+.00058*亞-.023*砸,両)竞 僭(砄,亀&丆,礝,稶){碻=O;乒::伽=O;N 乂=私;私=O;紶;丆.侕=&乎;Z 亿=砰(磛&v){秭.丵==礂&&v.G.丌!=v.两&&v.碕>=0.&&v.碕<=其::佫(v.G.t)){稉=v;籋=其::不(硓,達 俎(s,m,丽,r)秤 俎(s,m,丽,達 碙 遘,F 业,綽
邽
窉,縀)磧=粙;}}籓=緎);碙 仨=修(硓);紸<2;u++)路(乃(籨,砂)){稉{};硆=籊=u;硎=稊;簿=1;磧=砂;E 侻=紉;籓=磧.砛;秖=穥 遱;磓=縬][碍;籋=緜,縺;路(侻>逗 籒||砂.碂{乞 丑;糏,{籒,籏},丑);乳(u,{},穟,{},丑.t,丑.井,丑.伍);}乳(u,仨.k,穟,簳 通 綉(产.礋,产.瀾,产.簲;糚;路(箏 逘>=8 邱 105){似=丒;糚;似=O;逜 絩[21]>0 逘>7 邱 紂[21])){俙=丒;糚;俙 邥}系>=6 邱 42 逢 d=箠-簽;秛>速 d<=箠){砀 h=稈,砋-17);h 遹 砋,27)邖 硄(4200);h++硴 瀕=簣 逡[d],瀈=稤?硫:簣[h-1][d]-禱(瀈<瀕||瀕>硫)与;乞 z;砀 v:{瀈,瀕,(瀕+瀈)/2}硴 y=笅(641600-v*v)籸 东:筆,1})砀 w=y;w 遌;w-=11){禋=东*w;E py=倯(簾,a,h).祓;路(py>=磘&&py<=祸)糏,{v,a},z)硟(z.井>=110.)程(z.t)乳(u,z.k,穟,{},z.t,z.井,z.伍)硛}}丆.侕=仳;私=乂;碝&b:信)b.侯 邥}磊 N 俖(亲&v,粕,稉,竢,竣)礉!儿(磡))硽;N 傯=籍;N 仸=箆;E 乧=箆?1:丱 逐?3:丱>=3?2:0,世=箆?1:丱 逐?2:0;v.乧=m.久;逍 傯){仸=O;乧=2;世=0;丱=3;逜 乧 逆||乧 逮){v.乧.仙=O;v.乧.亂=29;v.乧.乪=12;}v.乧.乧=乧;v.乧.世=世;}E 劜=砺+簿;碗={r,丨,乧,世,E(仸)};v.丱=丱;筅=丨;七 了=s;絃)籷.硒;了.p[硆]碥=6;}碻=仸;窛=-磱;Z f=児(了,丆,r,m);礷=竺,仔);v.亢=m.亢;路(仸)v.亢=佷{};丶 邎 僵(秧.亢,r,f,礷.丞)糎);v.亅=m.亅;v.些=m.些;絃){v.亅=糄?秎:-1;v.些=v.亅<0?-1:劜;}碻=O;禎 遊 刢(砄,亲&v,礝,E 仨,E 乪,窫){米;碻=碗.仸;窛=-磱;兩(秧,m,O);勇(秧,m);碰=窺;硅=禥;糌(穽){磕>=偩)籪;x[磈]祠(a,素;秼=砋-砸,偛=T;M(砋/440.)逃 碏)逃 砋<=磱)逃 侱(s)硪(侉(s)硪(緢,砂)&&乃(籘,砂)硪(穃,糗-T)/8.)砞(T-糗)/15.)逃 乪>積(仨>積(乪>0?(砋-乪-8)/笁:積(両/稯)逃 偛/32.)砞(偛-糗)/15.)逃 砋/窏;M(v.箆)磺.丱 逐)磺.丱 逮)磺.丱==4)磺.倨>=砺)磺.亢.竴)磺.亢.窚)磺.亢.专 逮)磺.亢.両/笁);稷=礷.磪 逃(v.些-砺)/15.)磺.亅==硆)磺.亅 逆-硆)移.侮 逆)移.侮 逐)移.侮>=3)磺.伴 遞.仇>速 祩==硆);給;縼)礛;籔:{g,5-g}磰 粅[磭,l=码[禷;E 串=0,竪=0;禌=秸;磜{籖 礞<=烰.並&&k<=砋;碉){簏=p+l*砵 逅;箭=I(c-烰.q[硧-糆-丸;路(籦]碥 郄&&乊<不)不=乊 送!串&&乊<=速 籦]碥 郄){串=k;q=烰.q 逅;竪=乖({亪-砭,砹}硊}M(不/490.)逃 串>積(串/笁)逃 砭/亵)逃 串?(砋-串-竪)/15.:祥;M(串 逘-串>=竪)竝 凯=1-祩;籔:{祩,凯}砮&p=籦 逾 乆{F(硘.碲(硘.礋;砡=丙(砸,1,20 逦 乓=粠 逅+乆*硶[k]磸(乓-硑)/亩)砞(乓.x-粄)/亩)祟(乓.砳/礙 通 e=絙,c=紎-g]逃 福(乓-e.p-e.砨[硧,I(乓-c.p-c.砨[硧 邗)笄(m.久.丠.q(.1,20)/窤)移.久.优.絼.久.丠.絼.倵.佉/筬)移.亢.仹 逇/窤)移.亢.仹 逊/窤)粞-8)/36.)粞-礅/36.)祟(码[凯].粖)/礙)碢.丰 逌)移.久.伕)磺.亦==31?碵:筅==21);磕!=偩)籪;碻=O 遊 剟(砄,亀&丆,磻,稉,伭&仔,倅&d,稶){系<邠 K;N 磴=O;V 乣=码[祦].p;侏=策-禖;丯 乁;N 僭=侏<礥(僭)侏=礤 俎=砰(磛&v 逛 b=v.G;路(祩 遲||砸<6||砸>16||砸+5>=砋||祘<筬||v.乑<6.||v.丠<-郂 K;路(粄<6100||粄>9870||上(硑.砳>3320.)K 送!v.仇||硄(4450 逕;++侏;竱=s;f.砤=粷;f.砒=粬;硉[u]碥=6;Z m=倱(s,f,v,仯{u,砸,硑,穐,仔);稪 烰(秧 遂 亰=55;笼=乽::侰(秧,m,烰,0,亰,&遐 笑.乵 遲||x.禅!=砸||x.乲||x.下||x.佴)K;丯 o;F 硸=佚::儾(f,u,o)送 硸<筦)K;磜=o.G.q;E 乑=砋-砸-禱(!禟(q,乑 逕;F 主=上(硑.砳;F 乥=上(籺;笸=1.35*硸-.36*上(砭-8040)-稬*上(主-1420)+.27*丏(砭-粄,-乻,乻)-.23*上(f.砤)+.11*S(祘,820.)-6.*砸
-.9*上(乥-680.);砷 伦[竜;E 瀥=籼(禲){伦[瀥++]=丏(v,竉;穫 sy=絶>=三?1.:碵;E g=籆.砟>籈.砟?礩;稷=絙;祅=硉[u]粞-篓/篓;M(砸/禊)砞(簽-稲)糽(sy*(砂.砳/祖);籔:{u,g}砮 h=籦]砞(h.砟-8500.)笥)磙*(h.粖)糽(h.砶/神)磙*h.破/神)笄(磵[g-遵)磙*磵[g-2].y/砍)砞(粄-稲)礓;M(主/硏)逃 f.砤/禕)磙*f.砒/丸)砞(籰-粄)/篜)磙*(籛-絶)/篞)逃 粗/神)磙*籧/神)紒-稲)/1550.)磙*(籺/礰)紒-粄)/篜)磙*(砹-絶)/磷)逃 硸/秺)磺.乑/篛)逃 祘/720.)逃 粷/神)逃 粬*sy/乍)磺.仇)磺.之 逦 亍=竧+a.砨[砸]-q;M(亍.x/碭)逃 亍.y*sy/祕)砞(簽-粄)/1300.)磙*(籛+籧-砹)/470.)砞(籰+粗-砭)/470.)磙*(絶-簾)/2000.)粞-(硤-砭)/筫)/稯)送 瀥!=40)籪;E 偌=1;仕(偌<21&&!禟(q,偌))++偌;E 丷=乑-偌 逃(砋-窏/筢;M(碏)砞(偌-7.)/4.)砞(丷-稱/稱;M(穃,丷-8)/禊)逃 丏(9.-丷,籑)砞(丷-砸-砻/禊)砞(丷-笁)/禊)砞(絟.砟-砭 邗)磙*(絟.砪-砹)/1300.)逃 絟.砶/窍)磙*絟.破/窍);{M(籍)逃 紘)逃 籊==祦)逃 簿/11.)逃 籋/篛 遞.乑/磂)砞(紐-砭)糽(sy*(砆.砹-砹)/秇;V 磮=絙.p+絙.砨[砸+1]-q;M(磮.x/硏)磙*磮.y/礰)籲(磮)-硩[砸+1]-丸 郀 砞(絙.砟-簽)磀;M(sy*(絙.砪-簾 邗)逃 籒/丸)磙*籏/丸)砞(絟.砟-粄)/祕)磙*(絟.砪-絶)/種)砞(紎-g].砟-砭)/竖)磙*(紎-g].砪-砹)/箥)砞(籭[5-g].p-乣)穉/云)送 瀥!=72)籪;
丄 J 偲<360> 券(U"򬎿򫿃򚽋􄀓𘯾񒜔󎾁󟪿𧃎򣽌𯍤𓷩𲰆񛪗񋡎񳅀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀񒜢𣻅󑡃󾩏𒏬𳿾󍩊􀔾𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򑣐򓿵􏵓󶞏򸏥򯬯񏙲􁼿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀񷪷񳼶򽣓􌋲񳏭􁺧񎿼𹈿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐪥񃹕񦬃󰹿𭏢𜡜񎜂𪌽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򑰘򓸏󋱻󕛯򚏻񃚐񏗖𜲾𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󏧙񋴁򱮻󧲁򥏐𖊚󍋦󵦾񻸝񛹅򖊫󲵆󹯣򸌰󎰼򛚾󲠡𫿛𓾫󱃛󼯡󲝇󏤃񯞾񏛻𳸡񛩳󷧯񀯤񏦎󍨅򙼾򅍉𛿛𩧋󤃉𽰈𰞕󏳨񔐿󥯠򫽤𸅻􁙶򓯬򉔋󌕡𓊿񱓣񫾙񔐫􎴔񺯼𞜮󏎟񢲿񃖑𓺃󨮓󾓺񝯢󬤩󎄃񙌾񛛷󛴆𙮓󯮎􍏨󣄾󍼎򜀾󂨃񛽰𯶋󾇝񀯾򣡍󎜷𲚿𽒷򛼄񏕛􍻳򋯺򶦦列򓎿򨱨𻽅𫘛􅮠񧯽񝛧󍂆󈎿򩦣𛽔򦅻􄸧򋯽񺉢󏮼𚚾󚧙򓸊񣙣󺦰󬯤򕐾񐕋򀬿񁒽򻵼󺸫󢞾񎏮𼟶񌺖󝪽󦎠𳻧򂱃󩐎󙏒𥞯񌄨𕀾񈰄񳿭󝈓􃻙󭏦񎀣񍃚𠈿󏢿򳯴𿒃􆶖򔯹􋬩󏜥𜈿򻟯𻻒񒸛󵨓𪯡󉆃󍴝󽊾􍗡񛴓򎞋󩫪󀏎񓗣󋕶񶾽􂄛򼀖􄣌𒄦򼰌񅼆󐢇󻫀򉕲󬁅񳄼𜳖򋰎󣤀󐷎󃓀󡨟񣹠󒑃󱚕𖏳􊭋񎋾򝈾󐅄󓸋񼮃󤬄𽏴𫰀񏿃𤆽񮦐󃾣򶻳󹯒􀏤񋦑񌀱󏄾򋵲񛾦򸌻􇓕𕯾񥷲󎸟󐪿񥈑򫼡񤀬𖺊󯯶񴤤񎜬񱟀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󁃭񃸵񴤃􆫇򹏗𕝖󍩾򬐿񯼌󳴃򄕳􄼜񗯨򈦊󍈸񰡀񣫀򫺭񥉛󵸋񤏺󙋵񋞬𱒿󳃩􃺭򃥳󶊮𸏨򬊘񌷅𰐿񞝚󣾀󥶓􉰶񝏠򳢗󎔎𨬿𰷦󃽇򋹃􁌗󸏫󙅊񏟏󮄿񞖽𣾳񉴓􉛯󁏼񘓗񎾁𭀿񨑱𔃖򅁴𕄪򪏱񭐵񏕄󐍀󳶥𬃳񠋌𙼤񻰌񏞘󏊋򄛀򵬱󬃮𠽻􎴋񅰊󱮡󏂦🶿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򚿀󃾘򎩳󵜒𙏾򠬟񎀟􀀿񎥺񋷭􃛋󪧒򚯝󹕶񌨯񙢽򉗮򫸊򐂻􄁿򏯽򙻼󍧴𯂾𶅚򋹠󍥫󶴗𤏸񕲸񎹣󛔾󛝩󋼪󓦫􈁞𾯲񷨉󏜱򈮿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󢖩􃰳񮅳󫋂򯎠𦣏񎝣󪾽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򹤁򳻙𝹣󮲄򉏛󀸁񍖭𬄽𼓰񄁯򕀴𑐹򠏺󢓺񎣱𠭀񸑾󻸺򻂋􁛢󢏪򞫹󍕈􆚾񘷗򓹎󲅃󳲮򃏭񅾍񍤥񆔾𒎘𣷺󴬃󥨲񈯓󨅁󌪓񪸽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀");
丄 硼&勴=券.a;D 中[5 逩;簻<72;砑)簼<5;砙)中 逄+=勴[i*5+j]*伦 适;中 透=硸-祤*乥-12*砸-.1*上(砭-8800.)遷 5;砙)d.仠 逄.M(v,中 逄,侏)硛;似=丒;倂(硓,u,俎);似=O;侏 选;}丐 亱{亲 a 邦;粡,乿=24,秗=0,努=稗 併=0,佶=0,侖=0,体=穑 什=O;丘 亿(亲&v){++秗;緩)秭.仫(砝)){砝.内|=E(1u<<筅);++努;邉 稏>=乿)K;v.内=E(1u<<筅);a[碣=v;}丘 具(砄 逫 兀 邦;E 兓 邦;緩){磲=砝;米;碻=碗.仸;窛=-磱;路(籍){糓(5100)){v.伴 选;与;}筲=丒;給;籔:邌,-32}硴 亰=64;Z 乙=乽::储(磡,礷,烰,j,亰,仳,稧(乙.下!=1||乙.禅!=砸){ok=O;丹;碷(ok&&硄(5300))ok=稁(ok&&硹&&砸>=逻 砸<=笰{Z 仏=副::勱(磡,礷,0,32,48,11)送 仏.俑){v.円=丒;ok=O;碷(ok){v.伴=祘>=26?2:禱(!佶||砸<佶)佶=砸;秭.伴 逐&&(!併||砸<併))併=砸;}丶 v.伴 选;}丶 絃&&糄&&祘>=45&&磓>=逻 祙>=-15&&禄>=-90){窰=严(碆(粷),F(粬)}邘 仫=O;簼<侖;紑(兓 逄==祩&&瀔(兀 逄-东)<.1523)仫=丒 送!仫){兀[侖]=东;兓[侖++]=祩;体+=粄>=簽+禔 逬}碻 邥}丘 伝(砄,礝,J 倅&d){籯=偭;i<n;礭{窊 邖(i%4)&&硄(6560)){n=i;逰 刢(s,砝,m,佶,併,侖 递}丼 傺(砈,砄,予&m){磲=砝;m.亢=v.亢;m.久=v.乧;m.侮=碗.丨?v.丱:0;m.亅=v.亅;m.些=v.些;m.倇=礷.丗;m.从=丒;m.硸=粹;m.傑=v.倨;m.亘=箁;秭.砾.亶())++m.仌;K 礷.丞 逬;丢 傇{丐 净{E 侊,丞,于;D 丮;磊 净 专(逓 净{1,1,17,1.30000000f}絁 倩(箬 逓 D(丙(z,籑)絁 仓(碅,E 侊){竤=上(碧-亵 逎 h=礖+(侊 逆?亩:秇*硝,1.-dx/亵 逝 万(倩((上(a.砳/h-.74)/.60),倩((dx-三)礓)絁 亼(碅,秊,E 侊 逭 遢 硿-三,习=砎-三;路(dy*习 選)K 砬;D 侹=倩((S(上(dy),上(习))-390.)/礰 逥 体=倩((上((碧+砐)郁-亵)-秺)/3400. 逥 務=倩((5600.-笈-b))/3600. 逥 f=万(仓(a,侊),仓(b,侊)禰 侹*(.28f+.72f*体)*(.34f+.66f*務)*(.4f+.60f*f)絁 偅(紻,D 乂,秼,D 买 逛 z=专()硈!z.侊)K 买*乂*乂;米;
F in 逵(T-z.于)/F(z.于==44?52:笰,籑;D w=S(D(in),倩((236-T)/18.)硋(w<=砬)K 砬;D 伬=仓(硑,z.侊);穳.丞==穎 w*伬*伬*z.丮;穳.丞 逮)K w*乂*乂;E 乣=1-祩;V u=码[乣].p;Z 亻=礷.磪[乣 逾 丬=码[乣].v+碆(亻.碲(亻.礋;V 偟=u+丬*砵[丙(砸,1,礅];偟.x=丏(偟.竆;偟.y=丏(偟.禜;D 儢=亼(硑,偟,z.侊 逥 丛=z.丞 逆?伬*伬:乂*乂;穳.丞==4)K 买*乂*乂+w*z.丮*儢;穳.丞 邹)K 买*乂*乂+w*z.丮*籹,儢-亼(码[碋,码[磁,z.侊)禰 w*(丛+z.丮*儢 递}丁 D 刣(紻,秥){米;秼=糉 送!专||T>235||T<=傇::专().于||!笝||籍||砸<1||祩<逗 祩>穒 砬;D w=籹,S(硞,(T-44)/52.f)*S(硞,(236-T)/18.f)笠 伈 逵(砸-6)/6.f,-.85f,硞);稘=(粄-亵)/6100.,y=(硑.砳/3020.;D 伬 逵(D(乨(祍))-.74f)/.60f,籫;伬=万(伬,邫(2000.-粄)礓,砬,硞)笠 二=礥(祩==硆&&r.亶()砮 粅[祩];Z 亻=礷.磪[祩 逾 乀=硑-砧;V 丬=砫+碆(亻.碲(亻.礋;D 乛=邫 I(乀)/稈,砸)-禔)/205.f,籫;D 体=邫(乀.x*丬.x+乀.y*丬 逞/万(1.,I(乀 逸/240.f,籫;二=乛*体;逜 傇::专().侊 逤 偅=傇::偅(秧,伬,T,w 逝 簙:紣)-(专&2?.115f*偅:砬)礚 簙:砬)-(专&2?.115f*伬*伬:紣);}窇 亏 邦;秨 何(砄,稶,亱&g)礉!笎)稙;兑 傶[乤 逩;伒(丽,s,g.a,g.n,傶 逥 丂=-1e7f;E 亴=0;硼*c=碟;N 祼=笝;E 兿=祼?遻 28?0:砋<=磱?笨):3;簻<g.籽 逛&e=傶 适;磲=g.砝;米;箫=e.侪-c 逇*e.勖-c 逊*(窺[190]-g.禵.f[190]硋(籍){秭.伴<0)q-=c[礗;秭.伴>=逻(砋-砸 邤||!祼))q+=c[17]硟(箁)q-=c[58];e.中=q;亏 适=q;路(q>稇=q;亴=i;}}秫 典=3;路(典&&g.a[亴].砾.丵!=碃&&笝&&糉>傇::专().于&&糉<=235 逤 z[乤 逩,瀈=-1e7f;E 享=亴;簼<g.縛){z 逄=禿+刣(s,g.硘,典);穳 逄>瀈){瀈=z 逄;享=j;}}簼<g.縛)禿=丂+(z 逄-瀈);亴=享 進 亴 遊 劝(祰,砄,亀&丆,礝,砈,E 停 逛 v=p.砝;砽;碒=簿,u=硆,w=祦 送!硹||紙||u!=籊||t<4||碗.仸||籭[礯-籇)<竍)K;E 仍=籭[礯-籡)<籭[礯-籣)礛;V 伏=邎 伏(签,仍 通 亝=絀 僐,秥,稵){亲 c=v;c.亦=瀄;c.砾.世=专;c.砾.东=僐;c.亢=m.亢;邎 僵(s,c.亢,c.砾,仯{籊,t,籓,穐,c.祐);c.丧.禮,c.祐,c.丧.下);硼&b=c.丧.丗;硼&u=c.砾.丗 送!c.砾.緬(c);祭 办{S(11200.,万(7600.,紐+秺)),砆.砹>三?3020.:4980.};V 乏=办-邼[S(16,t+2)];亝(严(乏),2,29)送 停 逐)K;亝(伏,3,28)送 停<=穒;砀 专:{1,2})亝(伏,专,专+25 逦 俆=邼[窕,t)]-碚[仍][窕,t)];亝(严(俆),2,30)硥 E 刹(祰,粕){系<2||砋>18||砺+砋!=碡)稙;俿 俭 透;E 仆=0;磻=緢,絚;窭 値=三;簼<磗;砘{V d=綛];秛.x<-祤)粺 俋:{硫,715,558,410}){窈{E(俋*d.碌(俋*窂)}硈!硔&&!硒)与;穰=砂;砤=硔;砒=硒;稉{};硆=u;硎=礂;糴;簿=砋;F 业=秸,串=秸,仠=秸,僽=-簈;E 瀠=砋+1;N 佺=丒;遥 砋;t++磰 乹=籩)};乌 九=礥(窉,&九)){佺=O;程(t 逆)磧=b;穥|=九;秖+=九!=礤 伟=砊;禌=S(伨(硓,伟,t,O,0),伨(硓,乹,t,丒,0)硋(t<4)串=S(串,不);竽<=3)籯:{秄}砮 q=碚[i]祈;仠=S(仠,禍-伟)-亇-紛)硟(t<=逻 仠<-笔){佺=O;程(不<65.){瀠=S(瀠,t 遂 祼=砋-t;路(祼>0 逫 竪{亪-硝,S(伟.x,乹 逧-125.),伟.y};僽=万(僽,F(祼-乖(竪))硊}业=S(业,不 遦!佺)与;磜=砊;路(砭<筟&&砭<簽)与;穝=I(碚 逇[砋]积<I(碚 逊[砋]积?礕;籓=q;籊=w;籋=业;糵=串;磓=丸+硩[砋]-I(邼[砋]积;祙=仠;禄=僈(硓,w,q,砋 逎 乪=S(磷,串)*.43+瀠*105.-亇*丏(僽+1.,這 稱
+祤*丏(仠,-亇,550.)+篼*丏(业,-秺,云 逎 体=砭*.094-上(砹-値)*.04;F 侥=上(砹-値)*.11-.125*上(砭-8500.);++仆;俭 逇.硦,乪+.72*体,仆);砈=砹<値?笨;俭 适.硦,乪+竾*体+侥,仆);筇 伇=磐;碝&偦:俭)路(偦.竸){亲 v{}硈!紷,m,仔,偦.r,31,3))与;v.亅 选;v.些 选;筀)礚 磐-伇;}秨 功(緪 逢 伊=何(s,丽,p)硈!笎||硄(5650 逕 伊;Z c=碟 送!(c[筤||c[笂 逕 伊;硙=磐,焆 选,习 选;Z 僾=粈,糜 j<逗 亏 适>禿;};緩){磲=p.砝;砽 送!硹||紙)社(硆==籊)礉!碗.仸&&僾(i,焆))焆=i;禝(僾(i,习))习=i;}穼=焆>=速 僾(焆,习)?焆:习;秂<穎 伊;路(c[筤&&焆>=0 逘>=10&&遻 105||c[筤>3.5f))劝(p,硓,m,焆,E(c[筤)硋(c[笂&&笝 逘>=礅{Z 佦=粈,竣){窊<逗 磐>=窸)K;亲 z{硺(俖(z,硓,m,仔,p.砝.砾,箆?16:17,丱)){硼&b=z.丧.丗;硼&u=z.砾.丗 送!z.砾.緬(z)硛;籯:{焆,习}){佦(i,1);佦(i,3)那 磐==n)K 伊;p.伝(s,m,d 逝 何(s,丽,p)糒 剠(粕,礣 丱){系<=6)K;紸<2;u++磖(!乃(籨,砂))与;俿 凔 逋;V 俪=严(籇-码[u]硢,伏{-俪.y,俪.x};Z 丿=稍;Z 僿=絀 乆,V 亚){碅=乩(乆);穻=笇(亚 逧 邿=笇(亚 逞)硈!x&&!y)K;V 五=碆(磆(碶-籨.v-a;V 伋=籇-籨.p+五;祔(伋)>=202500.||伋.x*五.x+伋.y*五.y>=0.)K;笊=丿;碿 亻[礊;亻[u]穹(a.碌(硿),磩};F 业=竖,亍=竖,仮=三,乣=三;稉{};磜,d 遪 6;磈 逫 乹{碓.bx+(稤?x:磞)),碓.by+(稤?y:磟))硺(窳(亻)!=-穒;亻[u]週=亻[u]逿=0;磕 逆)磧={磄)硷};秊{碓.px 遭),碓.py 遭)};q={糨;d=q-b;祔(d)>穕)K;俘(硓,q,h,O,业,亍,邪 籕{业=S(业,I(乹-紞[禒-硩[h]筘;仮=S(仮,I(b-紞[禒-硩[h]穉;}乣=S(乣,S(禍-碚[祦][禒-亇,I(b-碚[祦][禒-云)硋(业<8.||仮<0.||乣<0.)邉 F 乥=稺*伏.x+窂*伏.y;F 侀=紗(乥,稺*俪.x+窂*俪.y)送 上(侀)<.18)K;r.介=穤=丒;硎=礂;硆=u;竬=a;
砆={{磩},u,6,q,业,亍};禄=仮;祙=乣;磓=丸-I(d 遂 俊=(乥 遫*2+(上(侀)>砻;F 亸=S(业,丸)+稬*S(仮,丸)+.6*磓+55.*上(侀);凔[俊].硦,亸,1 递;簼<遀 碠{碅=綛*8]*砍;精{-70,-45,-20,0,20,45,70}){僿(a,俪*(-筢+伏*k);僿(a,俪*(-窓+伏*k);}僿(a,俪*粨);}碝&b:凔)路(b.竸&&磐<乤){亲 v{硺(紷,m,仔,b.r,3,丱)砮&z=礷.丗;Z&n=b.磧;穳.x==秔&&z.y==n.y&&z.vx==n.vx&&z.vy==n.vy)筀)硛}}硯 剡(砄,亀&丆,竷,伭&仔,祰 逢 乂 选;簻<磐 運{磲=p.砝 送!v.円)社(乂<逗 碗.簿<硖[乂]邟)乂=i;逜 乂<逗 硄(4200 逕;磼=硖[乂].砾;E 些=簿,以=砋-些;Z 伉=砰(碒 逓 t>=遃 t<=砋&&t<=28&&(以>8||砋-t<=8 递;亱 伪;伪.乿=8;路(簽<11995){乞 偻[36]{籖 h=稈,些-6);h 遹{些+2,砋,27})適 路(伉(h)硴 不=箠-簽;E 于=簣 逡[不],乫=稤?硫:簣[h-1][不]-禱(于>乫||于>硫)粺 vx:{乫,于,(于+乫)/2}磖(vx<1||vx>硫)筈 勵=笅(641600-vx*磉 遾 乚:筆,1})砀 a=勵;a 遌;a-=7 逢 違 乚*a,y=倯(簾,vy,h).祓;路(y<磘||y>祸||(上(vy-粜)<9 邸(vx-粝)<碬)筈 乬=上(碂>秡&&倯(簾,vy,h).両>1;E 瀪=E(h!=些)*18+(乬?(乚>0?6:邠:0)+S(5,(y-磘)/334);糏,{祜},偻[瀪]硊}}連 sort(偻,偻+36,砰(J 乞&a,J 乞&b){祗.中-7*上(a.t-些)>b.中-7*上(砸-些 递);紶;E 劫=0;碝&q:偻){糓(4850))丹 送!箹||!伉(箹)||q.井<8.)与;丯 a{};a.两=稸.丌=硆;a.丵=碃;稸.k=q.k;稸.t=箹;a.碕=q.井;稸.亍=q.伍;也 f=砂;f.遣 q.硔;f.違 q.硒;仭::傚 亞{籖 j=1;j<=箹;砘{V 九=緅;乌 稄=0;亠(f,&稄);確<箹)亞.俌(乎,j,f.砛,邪 確==箹||稄)亞.俌(乎,j,九,O);確 逆)a.丗=f;路(稄){a.亭|=稄;++a.仇;}}稸.q=f.砛;亞.侜(乎,a);礃.碕<0.)与;亲 亥{}硈!俖(亥,硓,簚,a,篑)社(++劫>13)丹;伪.亿(亥)送 伪.n>=8)逰}伪.具 逷;硙=磐,京=窸;窸=乤;簼<伪.n;砘{磲=伪.硘;秭.伴<1)与;筀)送 磐-n>=3)逰 窸=S(乤,京+磐-n)送 磐>n)逍 伪.佶&&(!p.佶||伪.佶<p.佶))p.佶=伪.佶;路(伪.併&&(!p.併||伪.併<p.併))p.併=伪.併;磢 仄{丐 儕{粡,瀄[7 逩;礬 竢(J 亲&v){砽;K 籍?3:r.介?4:!硹?2:硆==籊?礕 郃 儕 侖(J 礣 乷){儕 l{};箴[l.碣=乷;砀 乀:筆,秄,5,6,-1}硴 丂 选;D 乫=-1e20f;簼<磐;砘{磼=籙.砾;砡=丨(籙)硈(乀 邹&&(k||!秖)邚(乀==6&&(k||秖)邚(乀>=速 乀<=4&&乀!=k))簜 仫=O;砀 箽<窄;t 邀&u=硖[箴 邊].砾;路(u.两==硆&&u.G.硔==粝&&u.G.硒==粜)仫=丒;逜 仫)与;筯=禿;路(乀==6||乀 邹)v+=.000047f*紐+.000035f*籋;秭>乫){乫=v;丂=j;碷(丂>=速 窄<7)箴[l.碣=丂 進 l 郃 丘 係(紻,砈,D*z){米;竦=硑;磻=硆,m=祦;笼=窺;举(冟 适,80,z)逳 x,簀,z+80);硙=184;糌(穽){z[碣=D(丙(a,笡)硊;硅=丙(砸,1,20 逦 仒 逋,丅 逋;緞{票=籦];丅 逄=竧;V 伓=j<2?碆(礷.丞.硘.碲(礷.丞.硘.礋:磵[磬*.6;穲=竧+a.砨 逡+伓*糦;穲.x=丏(穲.竆;穲.y=丏(穲.禜;}Z 乼=[]遼 笈-b);}砞(糉)/簈)砞(糉-砸)/筢;M(碏)磺.伴)磺.亘 遞.介)砞(亪-S(丅 逈.x,丅 透.x))礔;M(万(上(丅 逈.砳,上(丅 透.砳 邗)祟(丅 逈.y-丅 透.y)/祕)砞(丅 逈.砳*(丅 透.砳/禣)逃 万(篭.x,丅[m]逧 礔;M(万(砭,仒[1-祩]逧 礔;M(S(乼(q,仒[祀,乼(q,仒[祶)礓;M(S(簟[祀,簟[祶 郀 稢(簠[祀,簠[祶 郀 砞(乼(q,V{硤,硠})-乼(籇,V{硤,硠}))/碽;禋=乼(篭,丅[祀<乼(篭,丅 透)礛;籔:{a,5-a}){M((丅 逄.x-篭 逧/秳)紒-穲 逧/秳)砞(砹-穲 逞/秳)紒-篭.x-(穲.x-丅 逄.x))/礰)砞(乼(q,仒[硜-乼(篭,丅[硜)/硏)砞(乼(q,仒[硜-500-硩[禒/礖)逃 簠[硜/祕)逃 簟[硜/祕)硟(n!=216)糝(硊}丢 倳{
丄 J 丳<216,16> 佀(U"Ⰰ񟗹󩬠񟦧򩀫񸢑񇕕򋼏󦢀򾢌󏰹񐭜󼽌􆋺򋍇񤛞񳻌򕌒򰋫𨾏򞗺񼊴􆙻񶖍󾤛𱳄򛝡󇣩󡒡񿆾񜬓򹜪󌝵𰈋򽿋󙍘􊐢搇󴇲񂽥󍵓񟛭珓򘩚򉪅󷲹󧒘󸘇󣽺񵕬򋇔􄣷򘜯퇈񅥤𘗔󠩸󪦄񿟊񞁇򲕈򈓠񖐵򀟈򰖈𑳀𸢆󁡹𝳈𩥗󓲨񘳦𒳯򞽱򍩟󨤂񮔊𦍊󤹼󠝾󖝥񯧏䂫򜣢񼦜򒡕󡪹𬞈񂍰󒰣󍫮񧣐񃊍𗱲򩏑򨱚򟳓񈴯󢧘񢁹򜾍󶬉𽭤񪾽񿙥񘅢񴈚󤣸򏪹񢑫󇁔񏉘񱍈񟏕󘳨򇦞񆻧􅌈󕼾򈔙󷗾򕾉󑤥󨛬󏲁坿񩧕󴸹󳁼򂶸􏮞󧯨򬪁𴰰񺏹󕣫򺄷񯿣񎞋𱟵𞆹𦜳󘒅󢷬򞃀󶚚𔑦򾌛񥋥𖴾󏫻򙛵񕎽񋘃򦨧򜪌񟋊񆂳򟕛򧲬򎣐󽝕󶣮󘆉󋲂򿌠󨚝󶬬𶓒򜮃򢧮򦩈嚓𪤫񻋧𸦖񄅢񷟙􇙭𡫙򟕡򪱙𬑽򜚇𰢪牁🄺㢧񧮄𣫗󯱽򮚫󲞮󒍡𬶃񀦷񰕏󧲕󀏪󢣂򙮛򑕵󡳓󤿖󰲍𡝥򷝋󟟬񱻶𝜚򐹊캼񨃮񗡲󒢿󕛱􋄺񪻟񇖮񎱱񨱒񽺕癨󑦡񙙗񅌨򂵌񍍗󸕝򚬈򥝶򹱠𛴳򱸓𢔘񃚎🋿򃈊򴚱𺪶򊕜󨈯򓽢񑁽󖃟򟁳򜪛󕊟񼝊񞟾󷱯󞥥񉪀񣦧򫚋򃸠𨣦򿀬򚙾򛮧򼦌񼾣󂛧𙜲򅔚򪛦򂛭𪈢򍝼񳧦񟧱굩򜈵𿼖򏶑󓾕󆿧𽛀걮󡏥򏎚􊻜󐩶󴮃𢑊󅸑񲎏􎋐񴈉񸜝񬡸򦦏񵸕󴈻󏩆𴁭󇲐򕳊𛉋󆞤񭜵񾪍𼻩騣񺤧񦩠󝫊󍔝𘩜񼋒𡕰󧽁񳊭􁪗󽻯󦨓󣑹񒠒񠈚𺽓񦥽🮣񹞏񠝓𩗀󰳭󾱹򛧠򀁥󸴢򷘳𼺎򉡊😅񈂽򥭩򧛽󷝝򔃦𪗦񣵔𺛧󯸓񉇢򙙭󷟟򹮊򺉙𷖰󿤠󌡚􁊏񰾬򠦦󄂡尝󳧆񒷼𲏅𞊗򅁊񬾹󽫰򁦥򓝚󿰂񔌢񡟈𳨏𻡬綠򬞀򤱖󧫺򁦃􁻪񗹯񢶣򨽬򀆔󨭐򐾼򳳉񑸈򑬘򍂙𴺗񺅝񐿢񖼲񃃙񉊹𩃟󻞕򰑉𥈫񫗻𦲕󓝷󅧔󤜌󬒗񶘒񂮴󛘤񎅟񼫉񣧮򣣮𓶕򅮇󷋿򌒻󁠛񙣀񘸭𒽔𥒆𑽆򉪾똢􈩯񟭹􁰰⹉蕦򐙠򹂠񇫩򳘷񰇏򭓁𖒞򺭸񘀆򗖟󇐝򪛮򺵬񂄷󡰓򬣀񮫇򃨔󣥽򴃦񑅔򔡁𞀺𗚹躙􇙬򺔐񃠣󽵘𕑦񝌤㋏󚆃񻲪󗬪򤢁񝡯󟠗񏰕噘򲕐򦜞򖚱򣜹嘪󮉊񇥁􁣜󨠱󉂦򢭶𘪐󫝌𕱢󰕾󾍳򃩅񭎺􃋴𔽯𷘕򊱚򀶗񆱘𾻷򈉂񴋻󯪓񗆛񾡪𨒡󆓮󄻟񣱌􏒬鉍򘀬𬿗𣮢򉨁񻔅󕮊箍󉑩񦴘򯚈𑢸󻹖󀈣󫋭􉫩񾟖񺅾𸉖񨝻󓬔򕅺򢆖򒛷񳗼𿜙󝏱򆣸󔁲𮓭򪮔򘠳񦿕𛽂𷿫򸐬􃩝鸩򢤐𭌴𑷞𾓖󘷐󙣽󅈳𼍠󤎹񝟾󚳗򒴁񛲣𜰣򠙙𬯗򠬏亥򀔍󅣮򫗩𲓡򫀷񲏠󜚘󻅜􇈇󸎓򒥗󞳮􂤪𢿏񁺑򂪔򄬦𗫙򗺂𝶆򬾹𒡨󓝓񄈙󤨊񻨅򻯧񊩈򵡁󝁄򴰯񂽱򜾇𜐑𻊉񃢼򣊍񆷖𖻊󑩿򬙽􁠀􌇆򨞦󨀓󾌘򒙯򕰤񛙄󙼾𰗢򾶨򰿖𩞹𾒱𜚖𦊷񋳯񷃛򢅀灮񵩤񬙴򾊱񞍏񜆂𸇶󐦝񩧢񪄶򗱹񈥖񞱊񅫻񞅭󨏌󣒌󛭏󷙢󉊰񫛻󃆡򪡳󎝑𥫓򈘒󉅶𜸊򨐌󹡀񉤬򱩲𖤨򇘷񍑫𑘶񉉳򝢝񹖬򴶪񘥝򴵅򿘯󌩅򠬡𛵤񳳖񃉔򷞃񏷳𳔙𞎒𥀔󦔥􈕈􍞼󌢴񔖵񖋔񸐉橅𸱎󊊌􎹬🼱𔁷򶫖񢂳󁥃񢧘𼲹󰔹񼇏땨􊳬雦򪧱񱠭𦗒󻙯򙸪񰏅򩻏񎛝񠼞񿈄򑐴񁄒󵒭񩃒򡬸𤺋򳐹񼛈񊑁󑬋򽷞𫮊󵨐􉍷򨥞𴟜󖻉񘮠󣉛񵠇󎸦𤨘񧂿򻠵񤿩񹬰󇡟􅗴򠑐񼠮𤽾󄾑񺫸𬵩򡱮򖯒󀽽𰫔򥊮𶚵󥽟񣗜􅏠򞷛򱿵򭜹򻌬롱򁶩󕜾󸑪񩒒񒿴󸢾򏣅񁥶󳳬護򸾆󤢿𣌲𤗟󯙜񡿩񪐐򿽢󵌮󲛏󕣅󖸴𽲟􂸘􈈸񧈼򲻡􁨛􌀰󽖍񏈭󆴎󼋂񱑒񈓞򉮄񦿌󻅴򔸴󜧃񒲩𜑢񜦀󽰭󮚷󤎜󄈢򸨥󧧼򘑠񆼎𨝇𡺘򘉕󝟊󶹱򻒖򿸮񕑢򘙫󋹻򹌽񒍢􁑭󄸈󺥡󗚞󎛪򨢡򎚗񃏚󿖕񸇼򸶨󵻕񩣽𔮌񢃉񵓘򦈏񤊩򱛢񷟕𡞷𑌣򮶸🈻󭰁󇝨򵒾瞧񶫍򚂶󬙋񎦿􆸇󞍶𲴵񇂷񲰜󏲎󀓒񍞜饖䤟񁼕񘂭򃢗񨯾񌹉򏈵𿖦󫫃񈈓󠬙󏠠򩂓󔯇񻝶񃳠𡙨𝋕𭫗򱖝𗦳񩣲𙔔󀚞򕁭󓱉覢󜋓򭨅򈿭󻊳󄯻󐳦򐉒񙆆𑴼򧨑󤓐񆝜𖕎󔅲񔞛𞱜󀨱󳱑𻩲񆴧򟮦򻟒񶼐𑅋𧞙𞊳𐉧󜢊𥡹𻁗𲸶򶬼救𙙼󓱑񐹆򡂳񇍤󼢠𞐗𒱈򚎧𔹷񾽫򩔳򉾛񫩢񕢺󐧜󦾡򥢠󿩯񽸻󻶶񁘪򱬚󵶽򍻚򆠡򶀋󃛇𲸴򒂇󴕵񝌆𓎺񑗼񩫑򉚰𩎹򳛶󈮅񆇽𼏷񈂭򝘛󼱥񡀒򸍦󣟶񣴷󥱜򬀽󣄻􈈹𺅆񣩅󍑹󵫊𢳳񔓿󹜠𷗫𝊌󐯞𢲾󜞙󊶇񓶟񞎕񏑭򇛱񐖚𡾓󧫹񗖷򄶆񓧉🼉񘢿󈇟󱂝򺪤杋񴢠󢙸󶦭󃊁𸹌򭟧􉼙񶿣򟪉񹊃𳱛򴋗񝚟𡑙󱐫𥖍񱍂􌿛艡󤡩𧓑򦤟񋃘􊙲򅏮ꧧ󖽐􉔅󿌫򊽇𢨯񑼁󠩀򝕜𙾧򳙻𦷗渴𜟌򜱁􅾓񯥟𥛒񽙾𪲊𾬊𭛣吳𘬥𾚸󉀡􎡯񯄵󗕚𥏈񆌜񫺾𱰞񷱛𶲖𐡂󃢌񱰤񹜱񣺡콄󠍽񛘛𜑩񶝬𲨣񲏬󨍘񡢱򍅰񿰤󩟶񐨲񛃂񒉍񚿦򝲼򊌚􆳨񖮤򿵂󢧨茓𹳕🡾򇕏񴢶ꡥ񰐈𮖥􆏽򺋶ꉙ𩼖񓯏񾄂󌅉򫤞󼸜谙񅖁𻛿򣪩🍞񅾅򘵖󮖷𮙰􁻶𔝙􀚍岂縣𘉹󀄋񦰬򁝾򽊯򪂊񪉷󬢃񘬚򚇊򝓯󀲉󽓜򵫦򤆿𨤭񾡆򃄍򳋭𴱧󏵒󦵘扄񆕆񌛯𘓴򁓲󱬀􊥰񐬨􊜸񣟏𮟰𡸎򀻷");
丄 J 丳<16,16> 佁(U"Ⰰ𚐒򻒼񓦁򽯭򮃤󹧗񒤋𡇍򠺑󲴲𝎝𑏈򰗝񿳃𴼸򟫁󃿴򵐌񆡍𒋌抭񾌾􏶋𻼂𣴍򬏷􄑡𢻣傲𩈔򕄩񗤫򂶻񔚚񈇔򘫻𐿉𷧱󀷤򶾯򡻸񆑹񥓞򁏙󕺗񀲕𽉛񑴕𳓣򇑗𿰽𪬜󡲢򞁧򯕣󞃳𓑤񽲤𤸰񴋌􁠘󈋴񤴽𗟽񟺇󂃛񣓾󍺪󉷏󜧖񺭵񄷱󑃢毂񇎥𯶨񲗠偯񻑛񘺴估󚚧򓰼񰖫񱹤󻉭󃌥򃐃􄒼𘞫󁞻򐉩򗫫񣩲򮆡񑃩򚼳򘚼勪􇰥񅩶𠷬󨼨䑢󪋭򴒒󂄯󿀤񩋏𼨁􃨯򜆅𡠅𦮭򅋭򴟤𩺃𰽭祮𧖶󺲝󖿾󁏥􁑦󻚥󸉷󬠶񓽬򔙑󽦚􊇱򭫞񆉔󊎠쩆󮇲򚷂򲖌񩿾󎇥𭩓𿿕񒆮");
丄 J 丳<16,8> 佂(U"㥴􋵏𮢶񒀟񊏗󵐈󃹗򧯴򻯫𣒐󲊫򍚞𗱶󸢣󅖅󾛊򪻽󭉒󢰺𩯫󭳃񑣏𺊾󃧬򛨳󟒹񖙪𜴗򆋅􆢄􎉂􍫇񚵣󇱳󢄵񑨑񝄫򔨂򼶉򦞻񐐭􄢇񴆘򮒈𽯽𻶓򼥨𚠨󟸍񧆀𹨿񈒷򎫼󋇜𾜠񴍦䙀񵸋򴤄򇳯򽯁򵹕󀝇򄢣򈮡󂓃򇱀񁃒󭙝𞇀𦆽􂇓񜍙");
窇 丫(紻,砉)繀;K 且 逇;}秪 侣(砄,礣 乁)縢 乊=.09f,买=.65f;簦<8||T>遨 稚;Z l=仄::遚>簝=乯;綘;磢 偍{秪 丿;丄 仄::儕 侖(J 礣 乷 逛 l=仄::侖(p,乷 遂 並=7;籔=丿;j<磐;砘{磼=籙.砾;N 仈=O;簻<窄 運{笋=硖[箴[笿.砾;路(q.两==硆&&q.G.硔==粝&&q.G.硒==粜)仈=丒;磋!仈&&並>2)逍 窄<並)箴[l.碣=j;丶 箴[--並]=j;礁 l;磢 剢{
丄 J 丳<216,16> 佀(U"Ⱀ𑚖무񶱇𯴖𰰊􃋙𕍮󚤆򵰣𼷛򟊵󾘑둹񠝢󯥽􌯍𮦺􌑵򺗆񤫕󬞞𺎾񟅪𠞂򍀍񘸟𠵤򦸺򤈗򆄙󜲋㦶񠤃🟫󾁙򳴈󣅗򦺀󊸓򛑔𪈇򂣭򛵚􇴹񑃂򹪑񇼆󰥿󙡤𪔞󸆸󼃛𠏡򝾺񱻱𺿭񜠇񖈡򊪳򚦫򞣠뗩􁚓񇿦󚣓𑵚􃓒񀰽񐏤𜽠󗧠󘽌𞯟򭃒񅽩򶅋񊪴񥹍𞢔󾴩񃗼󄃅򼗊򞴢񙬱񣢆󢲶񯗯􉊏󖊕􇬵󉺠񬏜񙳔󕜼񞡇𙷆󐻗򏩔򇓢󢑕󘾳󨜿󧁎󞑤󽻮􂤌򴍏󾬰󬯇𛥲󛮿󦄮󖯭󟣤񝁿𴜏􉤿򨿫𿍥񹯋񛻙򜰅񂶥𒷖𪡬񏷸򒱻񼋿񱨬󒙈󐀎𴎩򣸑􌎛󈯪𽘷񘍼𺏶񭾃򔳊󞜂򼐷񀘃򇃓񡲂񡑄񉜙𚸅񦨵􀾤🠎󎜜󟼟񆁞󃹍􄗷򁋀𯑕򪰥󤦌򿌔𳺬򜆼󣼌򑋃򴵴󟖖򝻴󷽣𺲅𝍖𻩠񺼣𬠆򃮃𾺜󧟮񁕮𠟮􎊪𓦨򼲃񩾚񙝩񹇞򴺀񍳍䴻򾴆颺򇀇񠾴򍫅渞򏀗񐞢򫙭񉒋声𠫞콼􆁹񸶚𓭭𘁈󩡼󢠮񟿮򢷂򝡅򧿞񼡤򋬘򣡜򢌍𭏰񂫰񤪄𤜲푰񻐂򂭃񐈐󑘏򢧠󦻲񼑴𫋮󻨝򠒗񺢍񫼥🢆󏓝񈻝񊅭񄚹󷯾򮢋򰟔󇼏񓰳現񝤔󪴐𕟬𑽈𺚥󐙾𘚺񓔥􊊘뼦񱟘񳰥񳼴𐳴󼴄񂂲􆌒򯃳􍨗󦃚󱝊􁧈󀺥󗟨񞴅𿤨󅬙򀊰򻹌񞸕𔾥塠񳓾򘻲񲇕򘳛𑺍󻪲񳂣󑋬𾥴󹶚𷇲򻑇󹋎򡮠񑄈񫫮򍠰򜜾񀭦ꑾ󽥑䃜񟩤򯄘󓲜󀛂򨞋𨵵򡿒񣀊󑧉񭀲𦻱􎧝󏔿嶗󚈖󳔰󊗌򄒅󳊥򘉋􂒻󄞓󃚀𸍸󦖲􄂀򧤋󀉌񦎱𚬦򳍾󙸘򂮖򁚶򱊣𿂥򧙰󨂹𺛖𴉺򝅯󭘱򇮰񻬒󜟽󣮼𱟣􍳂𴾐𹳘򹬻􇎨􉶭󡇯򬉌򐩦󻃝񌊌󼗭򢨯񋟣󉍭󧸙򟙌񑏵񲖢󫚾򝤌𸃓𹱑󽑠󃎻񝡬򶑰󕬤𨠪𐇽󰶣񝅿񆏞󫳆􏷵𼡖򸖰񇎧񛒃񲃷򒏠󇝅񢬈򀘠𔖖􉹟睤󕋨𠵞􇢁𠾦򷺸񕱁񲋳糟𣿑񃯘񄋠𺮔񻞳򙣳񠗩򜷉򛸐򵤡򧆹򺯲𰚼򹞟񼋣򷺹󒔦󆼼򹴀񒮙񚥻񘪀󊢨𦊶􃔆𼦬굲󾬋𠿭񱈾򒰂񒤘򜦮󠰱񂱕𮝥󧪲𳖒󛺯򪌀򁠍񗈤񟫰򋓊󉛟򻇕񨟧򙟚񈬻񬌶𥞪񝴡񴔱󦉨򹨲𾏪񟻑군󼹐󻭴򮺑㲰󿿑򲧜񯬓𔬢󭘓𛲖󌂸󢒄񣙲򸑼򪫝󠖊򨑀𲝸񗴟🗡󅗻󎘸􎐏򘆨򱇐񤥿𘡚谪򙆃𧽕򴋣񧐻򌮈𗻑𭿌򅉸𝲉𷙔񐿇󵟈񧁎񠔾󝑰򑺕獅򯿦񆳰󫌋𛎙񣆮􅜐󰔪𶲈򈓗򵘤򓔛𪏀󥼸񒶾򵩢򳰧󳋹򦶆㓤񄁜𬋤󩥩񭈜󂳜𛩵񊄾󞓒񂤢񉥔󍚽򥜧򬞳󱫪򞑷򞲂򕽏󮌶򃥫򈼮򊍖󋨮򬣊񅮢񹨟𚵘􇁗𸏫󙣤󱡟򝂾󃮲󍦫󗬗󼉹𫭲򅲛򿋆󰟏𻹤𣦱򈓵񤚿𦢝䄙򥙯𑢁񓸦򟫜컸񛊯򟁄򳎤򿗽􂶫񞊧􍱕󟠬񛴹򸙜􍯇񝖵󆹄񸱺񣶢󌗲񹂸񙞦򷻴񥀵򧥁񱹂􋇏🪈󶒣򰰴񭾂󞝱񁕸򾉢𸗺񶟫򛮁𴥏𕸐𕍌󍥾񮨄򮠄𢽥󕌿񁙱𒡿🱴󏂙󁑊󣇢񙠚񴗻򸛹򾇽񯆐󌥺򻕮򀢄򨏥𼵜񨷡񐡋񃭎򝑝񟮸柩񌜧󓴵򇿬󕗋󙌼𨮘󰓆򚘻򐜴򓊮񊴯򀍮򮯾𪀙򱅥񌡙񜝕򛗨񍗃󅁘񙝼򂒨󛿝񉪰󜍀򽷀򈀼񋥱𳤡򲨔󁂞𢬅􀉭񎡭򾹏򬀱󬵇󺟴𽵝񎚑𙎣򽋹𬆇򔠟񢱍򽩬򭏊򗣀򻾖򄼝򑧮򴸡򤯇񨃔󦊜薘򉦰󳪋𓁍󯲷􄬺􌱨𦫦򞟀󊨁󧝵􃠠󛪢𑅹󏴞󗹡򄃔񅺘񵐳󜮕󎘵񓊛ힶ񋈙𪦩𹰔󳄄󩳵𤻒𳹌􍕷󕼗󋼊񜔔󘸊𙠎򾟧򶾲𗂷󀥼򁅌𓤢񹄁󡝨򍁶𺾯񦑦󾟜𘨯󼌶񸚶񎋅򌶕🎭򮷕񖅝񣪖񘀴􅃖󘲱𬪀𼀠𚐵𦅕󿭯󻆫󾦚󊨄򤀝񣄕񦎯𘍡𻪒󒪉󗠩𥕨򻱊󄠯񊎆񵚸󋃧󸑙񶜶񞦁񲗶𽗘񕉉򊼂󸰦󵣸􊟪񽦈𲚧𨕪񒳄񈘯򃏘󜺡񇴻񉂕񕁆򊷆򻡾񆇣𬴘򢨫񳗚񬸁򐲷󾹸󑤆򚓤𐎗󇮭򜗺򁉩󅢚򝗈񅸬𦅃򍼰󳎈񷟀򦉋𣆤󮘆򲠏񯦬񳋶񃾛󻦝񪙫𣂉󘬡𗬛󑞔坡𿳂񩖈󺋲򚇒󔁿𹭓񯈇񥈓񔻙蒔󵮭𵦄񁻘𥯰񕂀񬐂񁖛𻤶󭑔񙑦󦠉𺥺􎏺𴧿󋩹󓔪򴨲󿚇󲍝󛙒􏆑󞎄𻶢񕮶򧂸򰑰񝥈񶲈򄷏򚲝𷏴򙄕􆜝𰽽󺙎󉮭򬑫􏴖𧟟􏑰𣚵𿊑𴕺󀊽造򄶑񀊌󑌷𽢺󏨭񠁨󐶚𕏩򊻸񫯱򝎌񋊁򍮓񱟍򸵩򶧨񥾬𛔪򞱫􍞠񸒒򠔾瞉񹐧񂴃񥱏򖔇󲾑򱝺𰛫󙸚򋚀񯴢񇐽𿠔񥫙򛌯򋫥鋓󥂏𵁷󜐸񵭿򮄈񥁇󓻱򟞵󁲣󂽓񒝽򘒨򘧩񂧒󕾇񤭼󵶨𚧦򧈞㷧򄜚􃽃󳜫񕐨򯅌󘚍񑭞󂰗򤫫򫳽􂙰񠨫􇽎𻀔񊣔򻘫򸋉𭌂󑈫󥱍񙵶毒񹂱뙫𶻈𱊤𯱦𞝓󋭫󰰹𼪓󳭋𻧐󹢢󖶣󨠽񵞸񲙺񱫥񕕗󯉌󖥲񲾾򄠣򋹻󓎾𢀒񷝟󳲢􅿰𭏯򔯐𖅇󭰭񃩞󚙕󗖸򻈆򱸼𮔈󎨗򜱰􂪲󯰭򡍖󘻒񙋊񘄍񖩞񀍊񜐔񤖃󪍐񃭲򕕑񣽇􎩡𤧰ꢱ򲑉𦋙𻌁𼋔񅂢󾭚򙴝򺏠􀹶򐵋񖬱򹈿𚽀򨜷򷋁􉌣򎘞񚔚椔𕙙񿎹񏎙򽪱𙴋򁾏򤄳𨃧𠍱򆭺򾉍󁧚񺫀򃂦񱹅󦭚𸕀򓺭𞟑𻉥񒰩򵄳󨚉򛍒𮟲󛄻񕱃򛗱򹎎𞌕𺄬򂲋񉬛󝉶򉉙嗤􃪌륅𨨩󫮯񂮅鄀🈩񝛠𷰒񣝝񺥄𐾀􅄶󏥍𗾙񎏫􆜻𦟃𹸽򒓏򙲈𦻱󖦉򶃴񥔱󉽈񋦜񎩭񿼎񅚧񒳶󼈺𶬧򪇶󙍊𭒁𿄾𨀁𭆛񀊭𑪉􀡱󕅅񗘱򝞷󚜧􃷥򣝵򰧠𜖡뒀򱴪");
丄 J 丳<16,16> 佁(U"Ⰸ񷹟򡧘򋟯󸱲񔐆񟱯򱡉񔂰󲔿􀖈򸎣󠆥򹖸󥂷󑱕򱝒򐁥𙏧𐨆󳭊󨆣𶚅𚨚􆇱񭏖󾜅򀸒𜌥󣉕𠞇򑬿򠸆򁫌􅇷񐷹𥽝𯘙򧧔󹳍𤩗򨮆󷕹𘄗󓉏󪍘𠕠𸟱񣋲񁺘򈏃𝬻󂢁񕠹鱁񴁞񕉨󋤂񾙵􆏗񅨄󞌌񔔉򵅌󋀷𗤶񴓂󝸮񩣠򅻃񿰒󤡷󲈴򺠼䵶䓵񥼃򢸐񯲁𡍍𒘺񜐾𳁛񦘖򡑸𠄯񒃊󌷗󁙇𣎖򁍬񄚓򎏻񋂣󸩬𪩴򇺦񹸏􎅂񮩢󶣍򡣈񽭮𣊦𙙉󕝽򔂅𞑓󟸍󿅵󿨍󤓿񲴀𜻩򷲽򚉴蟳󅩆􄫰󮯕𞵨򤓉򻮠򃭗󧽗򛄕𥥝񜆰򊅥򉌅󥪐𴑤𛾧򉠿񬥂󏫯򘲴򹘐񤕛񻡆􊓜𶚈򋝓");
丄 J 丳<16,8> 佂(U"𒾛񀼝򌾾򘌬𕁜󍱇󫯟񈾃󄉤󆿔󋗼񙾟𮮢󬦿󵺜񷒲𴲴񮀁򮀳򾤠񕢽𵧜򑡊򙪦򐕾򞅖󲬆𭿜񝴣񂮡򆯂󲘨󋁋򊘅𓂺􌫲򋮭𾇋򈄼󍈴򬵜񋎘耶𥠾򆏳󴪚󽣓𸄨򮊢󮌌񰺴񲖌󅫾󘒦󃅀󸃚񁁐󈅵󅿆𿚜󶣶򅴡𼋀򌠝񻝻򺏢偊󇟚񨺷򳧉򾉡񤚇񏮑");
窇 丫(紻,砉)繀;K 窌*且 逇+.68f*为(且 逯)+.105f*为(且[竗+.15f*为(且[祶-.41f*为(且[竘-.135f*为(且[碍-.265f*为(且[祀+算*为(且[7]递 穬 傜(紻,E 停){砽 送!硹||紙)硽;稪 丆(磡);紀=箁;E 傒=秅 仩=禣;砀 专:{-32,2,-9}硴 亰=40;七 並{碙 q=乽::储(磡,礷,丆,专,亰,&並);仩=S(仩,q.丷)送 q.乵<逗 q.乲||q.禅>簿+1)傒++;}祑=乂;路(停==穒 傒==礥(停 逐)K 傒 逌&&仩>=22.;K 傒 逌&&仩>=竕&&籋>=禊&&磓>=6.;}秪 侣(砄,礣 乁)縢 加=S(籆.砟,籈.砟 逥 侥=万(上(籆.粖),上(籈.粖)笠 乊=.0250000f,买=.2500000f;E 仡=7;簦<20||T>175)稚;磻=硖[乁].砾.两;Z G=籇;Z 乣=码[祦].p;D 不=福(籡-G),緦-G)笠 兹=福(籡-乣),緦-乣)邘 凁=万(籃.砟,籘.砟)<3550.;N 冧=(不<2460.&&兹<1510.)送 加>8310.&&T<=遨 稚;N 侘=I(乣-G)>2350.&&兹<祕&&不<2450.;N 兮=万(籃.砟,籘.砟)<2900. 送!兮&&!侘)稚;Z l=偍::遚<=乫)社(!凁&&丨 遱)社(!凁&&碗.紐<籨.砟+禔)社(仡>=15&&仡<=17&&!兮&&碗.紐<籨.砟+410.)社(仡>=6&&!傜(秧,1+(仡-6)%3))与;丂=j;乫=乯 進 丂;磢 兺{丐 凰{乌 养=稗 丂=99;F 磴=-砼,介=-砼;丘 M(E 竫,F 业,F 亍,E 互){磴=万(磴,业);介=万(介,亍)送 业>=篓{养|=1u<<竫;丂=S(丂,互 递}窫()祧 __builtin_popcount(养)硛;丁 凰 傳(砄,N 勶){凰 且{硺(砋<=逗!禟(籇,砋 逕 且;筊 逷;砀 佛:邌})紸<5;u++禢 y=3100.+亇*u,遢 y-簾;路(佛 逆)遢 秲-簾-筞*(y-秲)送 佛 逐)遢 箨-簾+筞*(箨-y 逦 乏={12135.-簽,dy};竼(乏)>砋*802.+390.)与;砀 箃;专<=(勶?2:0);专 邛{窈=争({乏.x+专*135.,乏.y},窚?660.:乍);乞 z{};糏,k,z)硈!z.t||z.t>砋)与;且.M(佛*5+u,z.井,z.伍,z.t);穳.井>=遨 丹;礁 且 遊 伙(砄,砌&个,J 乽::伶&a,硰,碰){你(x 遇,砬);礃.乵<逗 a.乲||窱||篆<=穎;Z z=傳(个,O);竦=紇;Z w=傅(个,秌,邪 硙=籼(禲){x[糊(v,素;M(1)笘.両()/郂 笘.丂<99)笘.磴/窎)笘.介/窎)笘.丂<99?(篆-z.丂)/14.:碵)紒-簽)/竒)紒-7200.)/三)祟(籺/礙)砞(篆-乖(q))/笁)逃 w.f[2]硪(w.f[3]硪(俗(w)硪(w.f[8]硪(w.f[10]硪(w.f[11]硊}丢 兔{丐 伸{粡,丿=0,瀄[7 逩;N 勚(J 祰,硰,窫)J{簻<両 運{票=p.砝.砾;礃.两==硆&&稸.硔==粝&&稸.硒==粜)絇}丘 備(緪,E 乷 逛&什=硖[乷];竢=禈(什);丿=磐 送(丨!=速 丨!=1)||什.亦==31||砋<5||砋>205||紜-穒;Z&丛=什.砾;磻=丛.两;筒 逌&&砋>65&&丛.碕>=55&&丛.不>速 丛.乑>邢 K;磼=丛.G;瀄[碣=乷;窸=乤;砀 伞=0;伞<3&&磐<乤;伞++硴 丂=策-禖;砀 箽<24;t 邀&b=d.僅[t]硈!b.竸)与;磲=b.r;笋=v.G;秭.两 遲||勚(p,v,磐))穭 火=侎(F(q.硔-r.糅(q.硒-r.硒)禉 下=S(穖,q.业)*.00073+.00048*S(穖,v.乑)+.00033*丏(v.不,-470.,乻 逎 侫=.00016*(q.砭-簽)-.019*箹-.00008*上(q.籺;笸=伞 逌?穠+.38*下+.44*侫:伞 逆?下+.24*穠-.00045*火+篿*侫:
.29*穠+侫+.34*下+.00016*火;路(丫>乫){乫=丫;丂=t;碷(丂<符;亲 v{碙 劬=d.僅[丂].r;路(紷,m,仔,劬,8,3))筀)硟(磐>丿 逤 乂[乤]逳 亏,丿,乂);p.伝(s,m,d);稕;举(乂,丿,亏)籜 k:{1,2,0}硴 丂=策 遴;簼<丿;砘{緼;票=v.砾;秥=糋;礃.两 遲||筅==31||专!=(k 逌?礕)||j==乷)簜 侶=O;砀 箵<n;l 邀&b=硖[瀄[l]].丕.砆;路(粷==稸.硔&&粬==稸.硒)侶=丒;逜 侶)穭 y=禿;礒 逐)y+=.00041*丏(a.碕,-窎,245.)+.0003*S(225.,a.乑)+.00017*丏(a.不,-350.,窍)送 y>簝=y;碷(丂 遌)瀄[碣=丂;}籔=丿;j<磐&&n<7;砙)瀄[碣=j;}丘 偝(粆 礣 丅,碰)J{砡=瀄[丅];磲=粥;米;仄::係(秧,k,x);硙=216;糌(F u){x[糊(u,笡)硊;M(亏 逅)粞-糗)*.10)逃 k>=丿)逃 糋 逆)逃 祘/90. 遞.乑/85. 遞.不/祵 遞.丠/祵);給;紀=箁;糮;E 俷=籌 专:{-35,2,-11,-9}硴 亰=42;粰,礷,烰,专,亰,&个,丒)硻.乵==祩&&!a.乲)組.侅/禔)硻.丷/190.)硻.之/窍)硻.禅-砸)硻.丑/乻);兺::伙(s,个,a,r,x+禥+16*俷++递 碻=亖;祑=乂;}}稳 兔{
丄 J 丳<320,64> 佀(U"㊂򸏮􈣎􄓁𷘲򩡭񐌞𠔱𑭽𫤁񛳁𻽷틉􂗀񣅯🡶𗎥𣝘򨷨򜸛񲛷񰤺񔆦򂠺𭁗𲳙񲅢𵁷𾮪򹾛񠵵𕬏򊥹𪥭𒬸󵪭򚕠𠘡쵃𵤳󂪠󞋋򇸃𐿍󀴠㐬𢉯󫽦󟾒򎺖𖵧􃦌󐪧襔򀻪𡺊𱮔𥻲񡼏󑚪򩒆񡒽𺾔𒒊󀚬󕫉󵯷񬜛󯸷򟽊󲻷񰙞󵴵񶥎񄜓􆝶򿡾򺫑􉜜񱘅򥟊󲡉𺮹򛖈򎪞򝳽󌞇򘱢򧝼󊊨󟮺񴭤󃋸򤓕򱪑򕃹񝛮𲸤𴍚󺸨𖹽򎓷󯡓󰍸𮋜񗠆񐉦򠟫􆷻񊨈􋏖𠿽򪇆񰷻􋰶󡝜𭂷񛺻𒙎򡐩𝚚򊏥􈚭𐄥󺤧𤗝񭦞𰡽󖗾򛊷󦥘򯎠𑥉񄙆𨑦󮇍󸘤󵻖򠝄򉛛몠𥫤󺋪򟷜񦗋𙃄򼱤򭨥䡳󨍰􈻨󭿑𰰣󨛭𥦨񿃾񘊹𗋪𿁣񧡆򛇆񉛍𫱤񈏣鋵򝱇󒠩񭉟񬏞𜙅𪁚󂟥㒭񲌳򞟎򑙍񶴃򑓀򛺐񅍫􀒲􀢵񕆂󍼴󒃡򨹫񨹤󶈛𶦓򎭞僋󦽧񱐯󛆼𵡤󄅷󝉼􄸘񬉥򺭔􈟜񋻦񧺓񛇸􄭯󇥨󜥢󿩆󁤨󀚀󕁊󶚍󩱳񶉖񬪕𰋊񥆍򰴅􎷏񽋦󅓶񗳤󚯊򦳥𮶖򮻀󈥙򭲜𒿟𯺃튻򅷳򢘚񱫟򠙯񯿊制𴄆󱭬񟛯𵚠󫈱𣍙񣆜𯂾񎨠𮢋𧳛􇒸󚙿򕅙𖞉񫤊􄔨򫃏񧮐󂿆󙻩󒳈𛯞𘗺􅋓񇣜󖌁󞕶􂱒󥃿񆊧𓿋񿺅򗄖򈹈𶊎𳮧􂜰򉃰𡠻󲂜󭨦񏪫󦣄𬹒𕨒򌦶𣝙񎞆򙳶𧞉󚺀򀙉񫴁𑐱򳚌򠨀􌥃񆠲𝷁󝲋򇧫򶐢򹄭񹂂𙅱򕅕󫍻𰯴󊱼񮞾󴧇󻽦򕶫󫉫򴸢󨨯心򚃍􉰥󭕛򺭑񥒷򈳘􌌔闈󅍬ꅃ𮂛𠄺򛣚򋋄𼬭󡠂󵋦𜬞򹐗𧽹󢜱񅽛􈨭􇈣𷆳򞥲򀄣򢷀򣸇𩆼菡职򇟬񛽵􁱴񉕊󹂬򔟏󷝊򝅯򱒽􀠨񆐸򡄀󫠆𭧯󫬒񣩣񌦢󪵋𗳎󝒃򌃷󪰝񆢌󏗘󏓟񧻸񚽈𰀩򒫨𙵖򱟁򼙯񮀩񬱺𷟜杔򘿉񊰽򒅩󷶡򊜡򡻵򤼼񫮛󦧆򌌜𩲋򌴧󜇶󰯡𱽻󫣭񔓤󟬛脮븯񬽓􈩶񹟡󬼐񌡱􏟐샤򄼞񧇼򣬻񕑄ﭘ񵐩򽊝񉆼񓚅񀰥󀯩򦈔𹮢󧛲𧕱⸁󯭔񤸼򊿂󰂀򧴋񺲇󌋸󵣎򠔾󭎁񜑟𸥄񡋿𻄩󄭁󗽛񲏚􅙫򶆻񗕬󸯖􏞏񯧄󀕩ꆺ񨙾񴻊熖𴺿􎾈񐱩𮄗򚶖𛖳󤴏򿖸򌡒􅽮󘐋򾲷𲫟񷒇򮖦󈛌񖥠񧔴򸵆󒄔񌁸뙔򻺣𶜏蝋􅼂񘅖򾓸𠁃𮪷򱠋𫀾񁲿𖣡􌑀𡇮󦟼񨠪􄷰󯲂𽝡򾸳𗳪󰝟󋯨򣼐񄛷񑇋󦄕𺹽񡹣񵄰𗮒󨇔𚦓􂋁󙟰𴮀򴁠񹿘򼯺𭩻񹮵􊘉񂪿󛁍􈝜𹄐􆼵𰣦𞺜𵋇򒟉񊇝󈡎󏔷򲑺񘏆𰀘񫪕򴅊𒫚򻲮򛷱󀵃𜀰򟐠񈑬𕮎󁾏񕦱􂟎񆠊틛񎅔񦆋򔮱󄙘񑪡𓌅󻗹򱏓򌖅𿡮𸝱󔡽󇕒󊃬𗌚󾕐򭪊󌫬񂔥򚷨󞸝񲔋󧴼􁞻񵾣󣛬򦪯󩣩񀔎􍟓񋌦򑾊󨂘󈐋􁳼󯗲򦔎򗬈򫧊𓤻𐈣𒜯򣡶򦾯򒵹𤳑󜙥􄝖񔷈􀀹ꚣ𼰁󴯐񔆉𭣨󵔔󢇿󨫸󢔖􉥍𚦲󉣸򭶗𒀰񟦐򼗉𵅠񧢙󚚪񪫛􄧊牻󳾙򮊣򯯔􂃛󏄮񇐜󞯎򗄑򧋖򄷭𙄢𰮞򕤘򔒙󺡏񳶮񩱹󜀒򡣛󢡗񔋿𫙠񎣼𦧵󐕼󭔹򣩙𴚂񗖘𷳳򘍴󧦽񤅡󄆚􉻐𬁚򆍁𒾂󩌒􅞯񆑂􆉠񑵉񴵚񆶺򑪫󦕬򟰌񝾹𖈒􍾏󹖊󪅁񙔡򖄊񈿽񻃑򒁓𛦂񞰮󒃁򣤎򐏉񯗅󴛮񱨣򲯦􁔇󿁙񹐡򘐗󎧧󻙞𞌷򥎫󙘶􁡰𽜲򌁞󇜿󩟂󠽌򗭱򏷽𑾒󨐄𵑍񥌾󲏌𬬾𘭉񔌛񡆜񵜰񺯿񮙂󷈉򏖈𒮃𗱬밓񣨮󶭖󺳑󼥀򗷍󃜁󍂤𖑏𜩘𲤙򏖔񴾄򶧎򋸀𴖭󊾃𐃈򺈈򅼊񳂪㌘򋼼𹞧撆󰶳󇠳𜦦󘐆񀞊񂏿򨩥򗃣􃺼􈞱𜅣󲭥󳷖𯌬򍸞쾣񖇿񫾧򠲾􅀣򾍀􇰸򘌃󛯗򢙺󇕯󢍇𢮱㵊􏂷𕗧󍏏󘙩󆂕𦹹󅁱񤮪󪗿󸐒򎬏𢗧󼗈󸦨󲏳􈔱򍕥򳒇𽾙篔󪞩񻉞򗊎󮦯񣭢𯩇򮰝򁌖񰊊񍌫񱜯𶭤񁻻𧝹򠭢궆񊕼𴏐񐲼󱤍󬹛򝣣󀡁򑆔󍦩𻫻񂟇ꋞ񳥾񙰛򬝱󫫌𖶧򈰮𕔨򣽳򭉁𺬎񎐡򪢒򪢈轨򰜔񲆀񎬞򫙠񦟅򹍠𴞰񫣷񶣭𡙓𹆨񨺯􄠴􆹀󘼣󟁞񈥷򧀴򳂀󨨝􇃐󷇜🆎񓇲򄓌󵖡򛰏񓛩󂗅񌔛󘬑򟦵緕󞻙󍯲󔀓𗩑󣘥󕯢򜽓󵝓򌫹𪅯𕎯񍫦􅢶񋜟𙤑󼽔򛡏󋜄𺕿򢧊𖕃􃔰𒣨􆃪񣅚񑔹𛠒󁰷񄗉􈤶냾𖱿뱀󓳪􋼵𔣇𥽸𔊖􌊊𽴦򜿰򏩁𥚮楧򢳴򇐢򹽴󉶛򑶠􊛾󷮺𓎽󛏹󸣢園򌛒򫻖񞝴󯎟󹾷򆹽򝂁񃡺򫇭񲼘𲮚󞿟󲷞󬥂膲񷰈㧜𢰚򡦻񯄠𨑱󼉦󢔃񑉈𴻇𘩸񇿃򌴴󑞣񭳿񎽽񟜂򫢓򣴽󪡎󖍢򤵔𞖃򛆘򯏹艜𱄊񩶳򺂱񣓔򠵭񝗩򵌶󓊚市𐧄󽫲򠞉뒌򸬘𯴞󜬔򘀁򑚳𙸽򤮍񋖻𼑦񢯃򰳕􄆡񷍤򗘱󦾛񀏺󰮑󰉣񖤝𵚞񘯏𨣁񐵵捳󀡚򶥼򿬼񂸛򺅅起񦈎𽶖󚏊󮖵뼱󀹇㨐񪏯􆆫󙫝񰌦򽤥𷙱򐦱󆆠򵽲򀫿󻾕󱵈󱯦񌝮򛦪򗧿𠀔􁫮𠝺􌵽󀵛󕅄򙎷񱧁󑐸𞍾𑋍򤞏񻱋󅇥򰖲񚋧𦦛񜏅񎣡򕛙򲤫󔱎𦩀򥂩𠵐򧰋􏘚򎩙񼹆񣫄󆿶򵘖񬋘񱩥򶄤򪙜𲠖󝆀񠐣񠚴򊶕󬯲򆑂𷱳􂖒񜟿􇼚񄫵򆅟񠈃𓩹򀔼񺜁񶝻񾸃􌩡薛𹉀񃒶𯗐𹌁򤻐󓐈񂙁𒪤𒌬􁉄󅻌󵴶񠌳󱤷𬢫󧌦􌼐򯞆󕥂𽲬񠽏󅮇􇝖󏟬𱷬󉀩𼄰񀺋𤲡𭚝򙇘𸁹𽘄񉿌𡱸󉍑󽾘䧱񟹉񟲌񫇹󜦘󧸑񽤿󠭮󞦥񂌑򆽢񇭗𓓌򾮆𩫇􉫠󇈝󉐓𿯖񖭛󟨤򃽅򢶍󒧲󖆶򎜇񍨩𴅝𸞎򕎼󘼰𷐣񓹒𝶕򡏷􈘐񟗵򥗩󍵶񬃅󨵭󩆡󪝕󄾻񘒛𛦾󳧆󤚫𮩏򿜭𲿸🂵싍󍼏󌺾󚱮𐬍ꖘ򢆣󸸯񼨃𘦾񥆥󉌵􁂖󯁼𞡢򓰎𥆪򳓷񌦌񶟘󷮼𕼙󌅏󆌑󈏼􄫤𡂷󽎛󇳅򭝻󙍱󹚂񩬸򙎉󲫰񡳅󺧧򆔯񓯝󮨦뉩󸊈򺕑𹞐򨛿򛣍🅢󺜚򅎿󝑟򒎲񢥂󚲂򑝵󃇽򻙡󤇍󀢤􁘴󅄅皆򦴴𤠧񈬱􉴺򆎣쏇󨵄򢏍􅴅󍼈󓅻𺟉򱬂􍊣󢡿󧑉򊒢󉀄򮻶󳦦𦯲𮬤󙤚𼁉𵤸󸐈䒣𢩀򸪬󌟻񉝠󒭙𐰮򲳧䢲􄿴󱰅񧡝𒯷󨻒𼮐􂔳򝑺󙲆𔪈򐄽񑨮񞡅󭽷􆠠񹬏򄰀󵕫𪾇𹉾񬃾橒򡮘񢾏󝾚󻢔𨨜򜋊򅍪򘜜񶽑縠򷋥򴀏󇉵񠄶񲹀򘴉񉲔󼣜􏚮綇񶠘񒺥󍯬𚧹񈮫񹮁򄕰𵻄񮣠񡻷𴰊𔩏񃘪𖑕񫼌񲫐𫮅𦒨𖇆𭯴񝌟񝮠􄶢񿙢𒢝񽜭󾦀􃃙񺇐󖨕𛫚򊓇𾢤񒜮򡏨𕘡􈿡𰉪򖨓񆸸񤀔񥫗󝄥񿜟𼽮􃆫𗟽􌛆򾚤𲬽󲷗󶣷񂩱𓎭򞦁𮮼󐣭􀥊𛀌񟀬񺅋򁕛𧆢򼜺󨗢򮌐򳸠򱏩򄜢󌃀򞫚꧹𷔧򦺿𩉫􏣓󲥡񩓬🂳򶵅񐘶󴅌𢲾󤈋򉾞񌈚󅏾򺹡򆈡񠧘󱩵򆴜򌞃㝰񝦽񾢗򔠰񏒌򅬁􆠳𷦝򻐔𠐩񺉾􊰤𛝊𰉘󃾏򎴑󧨀񐯆󸢁򒎽򌝲򵎹񉰌󌅦񅱞񴖋񖳌񄅍𳒺󦤪􄥲󷘻󉐠񂀇񟥚򾓘𺘵󇤨􋎼𳥫򖙮񃕡񆘅򁝕􍄟􏿣󥺏򃊄𛅬󤴎򻇊򯑢󳚼񙱼𧪹򣰾򝽄𩵱𬷿񳖍񣞑㵮𪛊󝤣񝋓񖕅󺭕󊷞󯹨򰗠񦠢񬰿񛷓鯎򏨻껂󻏀󏉤󩏟񱩤􁾺󜣐𺋀򡟎񎶐󍺄󗮮񓋡􆲊񧘾񟢅򾥇򤱰񫶗姗𑣒󛺥񉍱󊰂򮿝񎀣䎌󶪻𹣳񎠞񞔡򎍴󮨹󿟦񷝢𿿟򙃕󃯒򥇓󈲁阘𒑻𯺔򔢚𕕐򾅆򖟄򎗶񢌈󓫔򚈘񋙾􉯰񒎻򨂨񀀭􍪂󠴽񡂉󒑧󞽶󝮬󧩉󊪉󓃢󭊦󦚶򶈟򡉦񴺄򦃍浇󡢵񁻚𞾉󸪀󌶂򕢸󠦤񓦧񭐕𥡞򎎯󦊘񅀑񬷘񰐻󶩏񔱽񂡹򍑞􅈹󓏄񔳙󈷹򕇭󙔋󗚐𬾎򃑟𶎻󇨌򪶿턾𦙩󁱓񥜆񽶻򱔩򻄎򸹧󟣾򅫼񥢐򂣑󁷲񤋬񳮼􄴍󐺅𪤋𾨂񳎫𩅏󄘫􀾊񃨲󲼷򥅴񰩺𨨆򂲗󡉓񥦍􌈙񒮻𼈮󒋧𻘂𾯱𩊪򦎴󸦠񠨛𠅠򇂋򡞎񑗢񻑑𛹳󣆊񾈦􂷥𙡿󳴆􎑄򪵣񯜊񌑣󟂊񄣔񯪘񮤮🵼􂨛閭񍪘񘪠󲗇򼱊𖈃󨋤񰺓󫚽𺲢󊣺雎񱿾󇻧𚌙󕇠򡕍򟛯񗹶񎙱󐳈򝝂񉡑𚗧񯫫򈺞𠻴𝏇򃰡𥔞𙻱𫉥𴍠䛁퐲𤭛𧑸𺾣񎀫󶋝𿌨򁄷󷣻𦉂򺇔󚕌񗯫񡞁󦇿𾠲󴂃莆񘆶𮇄𦯩󼺁󝏝𠽁򔮶𛇒򔛛􇅌􁿻骖󮯋򌅺𾔜󻱪񽝋񺖮񻏾𕮏񍐂󨲦󚎧󮬀󀫘񨺣󠜟򤫃򎴺񁛍򱪣󵼶󨻹򡄖񥴸򑉖򈡱𧡪鰖򰻒𚹪󰖲󉁗񾝜𜷐򨌰񪓗󼗖󁺿񟎇􀞆򍓡𷯬𻢆󎭸򰇣𯷌𮾣󚢷𘥥㩉젓񫠃𒘏񶺥򈞒紽򓠹򪨇񴢅򹑓󄄳󶏧򟵭􁚜󧲃񧟰𺧵򞬂󁆍𙜘􋶄񬎯􄂂󾄱򑺔񓡧񔐶󹵅񟮓󐍜󧚰􄔻󺱓𥏫󟭉󳡚񝱽񉧳񹤋𱭘𯎤𒚰񤗀𙮩񸬬󚼚񉆏􌌐򡂍󕑎椺񿜋𸐞󝶗򇂺𘫹񂳞󄘥򉰨𢉹򦆭򳁝򟻂𩫗𷁥𰼂󷆅򂌦󯪓򱈥󂸷􎿪涊󜡴𮥬𦵊񍗄𦍊򭈢󩕁򆐶󕎢򃚓𑬍󤲶􎅐󆨦򳌞񺒌􏐁􆻟􍰻򜕲򳞩򟐩𶴉𾼞蘓𑊅򍝚򴆴񱩧󿎟􍦧𤥔񄩢󞱾󪛌󀓓󾯥򀝍򾽯򋭎𴎖󊍌󔫯𩠰򒭃񓬳񀆾󫒋󎂊񰒍򯹳򶨑񄄗􏉞󵻽񔪓񶪃񆈔򈀞𧏮񚶲񠢺񳹟𯼕򓨉򔭗񂁟󈗷󿞖񾨧𝼜􄳝𜙷󸈷𔪒񮗲򼠦󀼢򲛧񚠿񭼼򎹥񦯓󫗮񺋯𮨠𺎴򪇮󙫋򐕞򸘂񆲬񅬛򰭫񣺜󎾌𑹹񜨎󡰺𨥗󍄧򛿘􀏄򅣅􊅟񴼲񷥜𘩴򐤵񬆌󜀀󦴿𷡟񏺾񢏹󞐥񫺯򻟊󙌯򬡛􃉎񿪞񿧦𧯚򯯈𼝝󪟃򖙿򔋈򂳕񄾄򮅜񽒀󥬩񀍌򟻁􏺱􀤙򗇔񏩿砃拡򽞖򀂎𑧥𭸆󂈮񇉋򮣾񲤸󾫣򪗙򟶳񙽤𦮰󔅶󜄜򃩥󿖭򓏺󝮿񢃏񐀂񈨘񘦋󍌆􍞻򘼸񡎗隭񐆗󍁐򳰭򇿉񅈠𷉅颺𮁦𙍕򓎏􀬟𣍥􇌨ⶼ򽣴𛱿񙪮􂃹􋇍񠫕򈰦򙂰𩹨􍟧򡆛񡇳𼲗🄱򛂗񇐲񬊍񴏄𝞠󌵹񟤆󑘌򡍶򤯴󀞺򤂟𥅛𥔮𤙷󫷀򂥟󩽨񚷗񘃴򓆖𿈱𮝙𢻈󫚎񠂯𶼓󲶞򈽿𪍯񯬊𳽛򹿖𳥟𗙑􆉕𩨥𬌉񧴡陒󻾙𙌠򹞱񖸼򖸭𘏫򼫼𦐤򭟇󅲍򊇟񊼢򞄶򀺗󜒺🰑􃏚勔򰒘񛕜񀚢𠽠񭽨򀸆󾢂󜘧񨠆􎫢󂅗񏙂𸴄򇥉򅣄񆤴􍡃򫑐񫃑󫂡𯆙鹿񜆥򩿪𫽡򵲲𲃅򎄤񜝽󕭄􊉪񆜴󫹵񫨍񻢉쵙󁪸􊑒𾑗񑉪򬟳򄌏򎞱񾫄𺵗󹝁򡢧񞐼𝿻񐷠򛚎󒝞񨸥񳈁􉠭񇀺󜚒󕞧󨱗񐤒񫜅󸳢񬇯ꏴ񔫄󱷚󭾱򭞛򝁫򠚍𸅩𩁨돡󭏅򘪗𹚫򵓕򲥁🶙􇝧񋃔񅹧򗙿򿖴󎵿󀖔񝰑󗊶򅏩󝞮򶮲򧟐󵹎𐄻󉴟񔬨򛁅򀟠򃰩󈕅󻀏񃸘󐽢򆈹𱞥󧙔񞣻𓄹񇒐򌜋񍻤񡉭􈹌񿭛򔭨𹚆𦨲𝐡앪𭅋𑜭􏝺񸡂𓀾򐆧򼢟󷌨􌯙򵚔󛩣񿐺􇽏񶟗򓛆򳽳򤘬𻝴񾡼򊜶򞧖񱟿𩛨𿘼񠖼򐿿򽓆򢉒𑥡󆥝󕠢񄣈񌀆𥸁򜂶𥊝򳫙񫃎򯔋񣳼󧎸򋬻󲷏򌦽𠊧񅥵򲲜򆾸򀂞񝃐󮦾𦄊󑈊󊵴𔙠󣁑򙆴潔台򣄹򁶘񷣒󓝝𳰨򔠃񜇻𾤨򠄨񪠷򪆬󒨬񡄆􉀒󃌋񬮸񎳇񨶙󯦒񈳽𨔊񦍕񝒌񛨒􉼇𚏵񹉚󗖫𰜴𵩒򀆎𯽝񼉴񸑩򮋡󸵾񫮘󬰇񿨘򯘤񖩭󃯼󂚪󸿫󘟀󵃮򯏭񩋄󌗽𰧘󕖿􁗢򟺚򏂷󋯴򒾲򉋌󴸥򭒮򴶃󙦓󨁼򑹅󌄟󧰄񞂛𭫙𪺽񁁸󣳴񥕋𮶥󈬜񦔚󅫫󥻐򐐾󏚿񴧜򧊕󈌵񅉇񮱉𪫒𜘏󋹝񪵾򐽖񀽮𴊺񀺟󧫣񒸳󡔩򈄎򨭄󖦪񑧾򴩪󍏸󃬥𐨰򣊿蝏􉛏򮼫񈣍򢸨񀸌򳚠񖒯𠌤􋙙񘚜򻡒󒍕󬔼򱾱򪛺򇩫񿄒󥾺򽔟򈈋󜢲񦖰󀮂󖨾𛕏𻿸񛬓񍀃衲򇮿󻆼𤅵򕄻򒌡𥁕􄞁򁎳ꌆ񐣙𹣺򝅵񼕙𹠣󹁋󳎇򇄕񈧿󚚩𷟸󿅱詜򢪲𿔔񿽢𯯢𻓯󃡔򤎻򰌦񂹈񙄃񋋲󞾩񞸩񈯌𐷟𲏭񫟅󏮻񎕄𣶝說𙃴񾗕𕐒𓂑󳻐𭁸쟞򎡹󒇋󤥣򅾊𹪮򁔴񅢮򭝳􇄘򑧔󈪳񁋾𼉷򜈋򢈀񖦏񭫪򿧸񈺜򿲩򶔧񂮍𳬿𨖫򌧆񐄇񲖰󱓘󭜅򓸩񡧤򛋨󛓇󫔾󖮪𺈨򆾘񛫉􊺼󵜄򶽮󠥓𫁱򄊷𔭜𻶚򺸨󵇘􂺅򼜗񭴉􂂪賗󚣮񓫾𗸑󨥞񹄤򌦑󿱮󍾐񲈾𗧇􀝕󂏯􉟦񑗼򟡄򐞛𼆉񄂹𴍋𛠕𔡆𤌂󀮆􊖋񵎃򚓝󯎠𚯋𶻋􉋣򍑛彌򽲮򷰞򒷵񵖅񔛞󩘊񫖙퀆󀸟񌒆󁲂󩚊󐓪󩯒񫠊񘩂𷚠𣸣󏭦򿮕󀏜􊪂򃮐񼙩𻷸𑂣󵘚򘉼񨩐񃓥𷜼󎵎󻋂򲭳񾑑堻򪔧𨀐􌢻񎔖񾼽􇦆򇻕󚇐񞤎𿳦󓥞񢴡񍇚𹬆񚷫򺱷󘶳򝜌򲍇𒓀񾣯󯪀򔋻򯁨񓿶񏑻󧫏򹺖񃋎񣭲𓧖񶩌񌓡󪄻񢚕𰛣󍗤𱼤񩧫񘛚񠱷񧧂񅔄󕾰󼙯𬤮𾉕񍹧񁏮󓩀󐕎𭐻󨇮󩾇񏫪󍷥󛆂񌛼󬁉󰡪񨻴𷦝⸁򳏕􆮨񹗟𚥜𸒯򺣿򏅇񺍚񌲼񥢨񌗱󮛷󄺎򬫌񶁽􄴆󘬥񹀀𲽝񹊢󒥝񑍬񟰙񃯌򳸋𔏸󫤮񕽌􄃀󶆨񐬐񜠚󿡑𩃙񇻞񹜭򕲥𧌱󙦓𺭾򀢁󛫾썇񈐳󨜹钂󰁴򈰯𤈽򉿖򐧰񊳊􀚞񿰐񃳰򳵯󾑕􋕊񦘳󬔀𿋖헕󦡤󽂃񮁜򇴂󞂙󡗯󴉢񳗧􅾧򅝲񅭭򧍱񬝂𪯘򩡌򀵐㽒󃞈񂉺񎟈񅞚򼞇񽶕񤛑򦙀󬶴󵩿󞩲򋯶􍼪󣹌񃪡򈵈𢘢󼄘󀋡򛦪􈍹򜭆𠡤򲛉񘑪򽡊𛻗򋽾򹰿򖱅񘶕􍴷򚈴򡫆𴲝𲴦򝩘񘃠򢳳𴁑􃌅󛀶򀤀蘺󢛕󑹮򱅣󷦷󔵄򈩒񅞰񔇣򨊐򔢼򒉳𑀋򂋾𧐐񋸠񌞃񨾲񿃀􋩒򍶗񸯎𭨰󾱼򼘴𤤛𛐜򱺌񸡳򥇐󲜋𬶱񨛒񱼯񎇪𠑿𭮵𕘣𔈝󎿻񺦢󘯷򁧃򭦷񬲳𙫛򢘨񷜜󝹳𷖎􃊕𹩮􉯊򹲮𐻋񯱆񨌙𩣸򱦴򎾑𸎿򠝴񽎁𗧶󋞾󿇞񶜬󰦽󨩃󠦒񟔍𗌴󦱃񭑃􍓃𕺖򥮍ﭬ򔛰򣁢񲱴򙜤𛜺񺠡񞋂𺗠񽕧󉁥񋥬񙵋񞾩񾥣񎗲𫚷򍳕򺢠򮃛񨿨򴧄􃏟񉥴򅉍󮎓𭦨𪌋񦅖󵖓󇏢󟟟񎣇񙵘󖑗򄰍񚨋􍗰񈸈󹄝𶮿򹡡𠣆󇡅򇤼󞓠򸲮񨴂􈑷򕲞󣒵􀧞򛵝񦏐𯜴򺄁򄚬񮪪񱭲򤧩𘤺𒨷𢀔񩋢󧰑񽞊󑛿򧖸򯟢𡂡󨤬񣢡򭫴󹓂򃂛񟨳󎉐󰢣𳈄򟛉󝱗𑝹󡳗𤭃𛃳󮙯𘺢󭕲򋣚󦪁𻝝𒀺𝹆񘜗𳆬򦍔󑪖󧰗񏬜𾄯񡽍񷲜󲯟󷢆􎮺򗸑񸣏񆲘𿨎𭬷񮩗񣀤𾁸򮧡񴖩򞤄𾕁𖽆􏈍񄼔𛔥򇒐򓾃󄝜􆁱𨄷􁭜񉎊𐴞𿁏򽁷􂑌򳮪𝭔񷿌򼺷𽝮򟺃𹴤󚸣𭎜􈨛󴊑񉕺𹔁򉀕򹧃𺻈򺈹𼻎󚘪򞶊𽜫󯦀򫨟󍽰򎘘𻗽񗷵󚏾󝶷􅣫򳏻󻲨𾊃򵓿󨦙󳭼񣍰󤭘򏛘𿮽򴢙򫔛򜳙񯱶𬥔󄑭񎹤􏮯򊮕򾳉󌻏𖖉񌇋򜣙򡢵󕯋񛣎𦅋󤱈򉉟򷅋􎹋񌆆򝃊񷻜󙘕􂩚򸵂󥢰啃诸򳜔󠼗𪌛󾷖􅳄򻌮񱃥򺔰󿥴򃄝񑆟򶽊򼻊񘴠򃱶񔇅󢖀򵩧󰼈񕊤󅟭󧡣򯿗􃧲񸋨􂇦𷌾񖙗𴯉񜵤򀱼񴼆󡂚􂝖𵗟󵆮񾮚񯮤𝝂񾓚󈧹𖫧򆭿𪀱󟚺𸠝󟻪򴎤솩񉆑񢌋򠤙򧟪𱚥򌄱􏔩𾘰񐥀򜑯򰏎񡅌􉼥𱣐𭊸񘎄𽶇󖣩򦯿򭀦򙱂𱒿񓯭󦂵񑺟񝯡󌎂񯋪񜔯򿩼򗦣󿞱𢐦󎅤𤏩򹋻򻨄󐴠ꓡ򞫊򸆃򤅗񋀷񣅜񧸃񕎻񗾷􎸩򳹟󛄵󯊳񊱾񷾗򬙷񲢳񓻓󍸩󿩋𡻁󧢎𜔫򍘼񖢜󬄣󴻍򉿼񝔎򜚇󯄉󔬢󄿓񧲪󟀘𶾢𸍕𰲾󜋫򈆫𸨳򯘻򋱱񍒴񺸺􆹲򤞂󬍵󡯀񑯘𻹹󛁉񻽯𪴉򥀎򎓪𝙶󖄤򓀎񮫯󤓰鹶񬹼󄣘𧊴򟽥񩅗򁸌𷿔񘹀񃔬󑺅񕙭𗋄򌬅𞨬񜽪񤜨򹂩󤿭왑񶢓򬏰󑵖񪓋𼕱򜩒𥯺􍻁򽱰񎵙󿸢𢿓𥡱􈷚򿂐򹿫򘺫𘯾񮎂񃔡򽠶𺞖󢻄􀹌󿳶񨱸񃿀𾍐򽁋𑓢󜟚򎘦񶀙􏂬󫻚𽬣񁣸򶓘󙁌𹽽􍷨򡕶񉈈񼗤𥙅𠵫𞧇򯔶󞬶򌩓򿶮󊱌󮩡𫉲󿮵򢔻󎂧󸣠󋻥𳇋篕𨃉𲝼򲹢񮦚򰇯𵶅򨛮񱣔򩌰񏇵񝇱󲛄𙨖򄁵󱖩􃚸􁺿󙓜񅳴򝉄󿡍񧨂񖞫򂀞䥈򔕀󍊻󧻶𼊀񔠄𳳵򹌚񴷖񴲪񒵫򱣌𨇼󲡫􅯈𢅰򻊉򂧵񄾶򑾇󻧵򡻏𗈣񾫿򪃐􇧗󤷺𴸡𲞊􍰢󉽼񽣜񦝉󰾙𴃢񅯞񇒱񖦐󕗨񣣄󷅾򃃀򒨝󡃍򤖼򲤭󣰀󙍥񽓱𛬦򤋀󄰒𸥔󷒌𑊴𒄃񱷐󴒸񇠱񰊮𬸢𜔔󻨡򼘥򪘧𛧥򽀏񸥜󝖑󦢇򨅔򪒢󲨕󃘟󌄜򒀘󼜢󴖳򭽳񔋌񆛓򎮬𼛃𾖘𐦜򁆮􂁬𿯧􂔼󑽬򻉕񺲰򞾈򪪃񳕂򳋨𓃟򀸼𜸰򑡏𓚧􃨨󛠚򻘊𩵲򁶪󰋚󂲬𐱳򇒒󞸜񋌶󶤝񳠡񒃯򥽵񭴫󇏌񃞶󂁬󮀀񑋛󯑤񷡽󟅐󔅐뜛𷁍򕕱󓼸񡤤𶇇󡟄򻉨񹡮򺵧򧸈񺵀󎚗򻔌񢐶𳠶讨𚭚𮹊򾋺񫌎㛲􍑕򒏙󐖫򬻳󍀇򑮊􁥚񋃍􏂰򍁙󵮽𕤺󝔸󑧃񬼔𢊱똟󶕺鶉񩝴񰉖򭗈񔅊񮄄𭺣򘔎򊋞񶬐𒭠𪈶󖁿񘕺򆙠򜊷𸏞񴶠򌛝򎃈𢥈𜁁󴆣򼿿𽶥䗨򟞵񊭴𓪄񳟱𳪯򼕺󊉈󢞶򶞸󄑌񢧑񻕗򧐍񩥫󄒗𷀅𰥳􀻭񌇻替𬐌󀛢𪔔󋞑񐲡󗁧𭈥񢇏苂򨞍񌝳񟾟𿉭𙡵释ꞇ򓓇󼴛򽸓󤴪򯕉󥄾󔋬򤰿󚊣𬩫򒽎򵣩􍶔򉥩񄿍򲦲񗩕񺁃񔞅𽩉򃧱𒦾񆱞𙍑𾄂𥼎򜬼󛍫򤵬򪃇𺷒񂯌񴰩񌍄򰺠󎖟򏰘򫾨󘴮󬮛釞􁩔󓇩𹴾󗷰򔺻񰜗񺵏򢲾𽬻󀳚鸃񞓋򂘚򕎃񢡕󀜙𤄀񊴫񇸚򹛦񹄝󡁅󁝩𭶁򛓼򅼥򄱞񇥺𼚧񦍠񹮺𮃐󋲜𹿿𾈣󿛍󷩗񾅐𡙮󎦽㼏򕴣󿰻𧹿򘔲񦌹򌽞󝪛󏈓򁨪򰵃񥨑񯈳񰃀𺮰𤗘𧃕偍񏡪񥄶𪃊򔤫𬙔𥣖𒌃𣡋ﰚ𩹐􍤹򹻘󕽈틿񶧄𢀩󣙄򜔃𖠶􍄌񚏒򦀖񖡱󩪩򙘣񻓛򳼼𽨈󩈢󔗡񕖽뎣򗚕򍕰󪰒󳬁򉫉󆚊򶮝򖿄򵰈񷇋𗮽򶣘񱋘𽢞󝺕򵥝𽳬񇺴𼷐򫃴򞲚򵏃񱦻񮱗󖇗󾋟𭐙򂀺󂙙𚉒󙦇𺆓𔀤󥌄󢥕򈾈򁒠昄󯇶񘚚񓛅󖌛󁇨󴬱򓫽𞖘򁞚󃆶󆣴񒿰򰄒󓖙򭈏󞚮񏋰򼲓򔣔绹򕩇󐗪򑂳󣖾𭥥𫸝􎇾󾇕􆊯򇩼񡙭񬄡񀭶񏲬񍌃񦐎񁨺񍕽僴󤵛􌈔ꌌ󫳨𭆩󠔈󾶤򙹱󜞤򣣞𗕙􄛸󃂤𼗂󆬿􎆘󵹞󎎘𒱠󮚱𦜻󼙀𴫗𱹾𩯙𛃥񍇧񄸜𸝞󐪊񨿥񺙳򃗺񥿻񈳷󔶍𑁝󅩑󙩢󫠘𯳺񋢧󉏊񇰁򭅉񿬓􍦉🀱𹬳񍋝񧣛𼴂󑀭򃿏󴧔􇝀򌝓򠰧󟾸򅯚󋤼𔺏𻩥񝸱󑪔򆙀𩨞𞹙򋃑񔗃􆆇򈾒􄠜􊬚𔹑殖򆢸뒄񖹶򞕍񑕹󾷶򀧚􄳽󂌧񅦰𚺄򍶼󩢮򾕐󩀉𳫛򔽦􉋕򎗝󿌏񒡞񠈐􉣞󌨇󏗢󜙖򛻖󴫏󖺧󏄑򓷿򒰦𠮺󘴵𫧍𩭜𘊤򚺟󩵰󎺨𻠸󻈨󮅜𽶏𦎠󽩀羸􂅟󟳦㵨󆹻󋜆󾖕򓣷󚣉󼎬񹯾򶎮񵓃𻺦󆍨񯎙񝺩𴾧󡢲󐌦񛒽󱂺򗓳񂌿䖄񺌓񪷿󹫲򄬨𾱄򕋇򽋐􉁵𛰉󸱡򛕪𛻪󜯉򁮶🥯񲣦򲟭󯓢򙼫𔇍𓇪쎵򿌧򏈼􉪄񳍗𙣮𛩉򒱖򀲕򻷪򋑿򏫄𨾡񃅒𡼺񎼉􍄙󿘰񻡑񞿪񎦨򍲯󓟌󤩽󋺮𩼾𗖓򀠡򦳩󂿴򫖵𘀇󿌔󇼖񷪴򑤉񭻏󼑼󛹪񋳇񑔈򲋌󳗋񫋿򠐒󓋍񦳜􎳪򟝼񳲻񡵓񞹴𪂭󝌢񈳬򝆘󾒛󄏪򕾟𝣝򷞀򲞂􍁁񩜣򉥯򅳅񇚪񦍛􊹱򅳜򈒴򎜬􏟐򇙍𭠔񹽊񑞛񅛈󘏈𖫛𮋞򿑈󫸅􇕚񡙉󝝘𓏗񘐪򫵺鯶񢎬𴄧񙟂󰳄􀂍񭭌𝶋񴛾󡕚񣆑򊢺񸝮򁣊򎱭򙼠󲍤񠫀񁈨񒔢򅕩𠔩𙚿𵾺񼢻󿀽򧑃峏󗣫򪨜􋾫򨯸򿜟򣈌򬤆󩞬񮱕𗲐򹩱򥲜󂔱𣻛󙢣􎾠񹀁𧆯𱙢򟟪򍻇󢄲񙽑󳉣󑍾񱴮𦥶󻽩򨬛򭘖􉂕󖛽􈖀򎢫򙱙񛠚󂊕򺷸🮻𩾏񡓜򺳑򅠸󜹃裈𪃂񧏟𑉃𷦲񀦆񭎖񓰐󕵭򈺝񀑫򭖤򫉜􌡇򆙍񣶓󶯯򎊋􋚤􊄅򕮪򬳳򈡆񵯵𭺈򦫬󗁻󗐟𾂟󢚅𥨅𷩦򦦫𦀓𛲕򝌯򚫁񩜞򎽾꨷󔪛񏅁򩥅󢔙񸱊𫢉񇡶񃹌񉀈󏃲򔽂󏨆񈝽򰙗􄎮󘌑縆󡡃쒶򣲙󸆶񾳁񬿑񄈛󠝕򹜃󷽼񖕛򐧜𣷍󑟳񌷠񔜝򽿰񳮨𰞷񵶹󃴇󋪩򦞏󭿻񘧰󶆤򺊂򌔍𺔱񱼋𴇦򮘟򖥹􀯏񒃯򺉇񡏠򶕨򸄠󔗐򠕵򙶓􉆽񕆯񦩙򡕨񞿥񠀬𳫾񐊋𱹶󢆎򾛤󽣼𬜊񕌟󖢱񹛊񁔌򶰁𿖒𲾝񠍱𞸑􆶢󉕾󛪮򪣖󝟙񷷠􅍛𩷐򼯹𜺎񨹎덱񥈘𡈯󌉮󊱅񎱲󠰈𣥅򁇺𤋦􆦹񶐖񢒰󓒫񄰢񅰌󯵵𥉃񇞜𹡫񺌅򥻳񠐙񀌯򀼾𓅅􀀅󬺪𫙸񁥱󓅦򫖶𜃵閹򷆯󡲍󡻇񵔱󔚖񪥽󪂌񶧻𦈸􋵉񜏾𒍮񤸨􆵉񢨧򷀺󾖯񅀓񸯘𪑹쯞𫙭񶁍󢮍񑡪񬌷򄓠󢱑􋔎ꙮ򑏫򍆯𐒠򍅃󏏀󕺢򪄰񇯘󎤬򊗂񴀝򔌌񇈀󆦗꼟񆘪򍠃󺾗𹴓񴽺򿬗򆵨􍋫򼵦𭜬󗁺񽉯񒩳񯘐󉸞󩕉𔭇񝠎񌻚𹫐񸌍𯞧󦯜𗑨򎍬졹񀼸񙅘袭𗈭񉓇󏋞򩿺𛦵􄀽񚍅󩉎𭰢񩚜󶓸􈍡򄡻􃻈𬣗䛮󤏹뀓񫓊󤁵񯑺򬭁󦰬󽇭󚬲󰟋剋򨨦񢽟񯚚󳳌񯤌󢃄󠓹񥴇󏔗󽾯򘣞򂪍𪷸𱔻夤򰐞񬽽򢈽󃘔򹾁󉮴󧘽򁍃򼒈򋆐𭆩󚗯𛖺𳟚􄅗𕓷𖡋󴧁񍎧򕅉򌰽󽐠񫓝񠋩𽺶񽮱򫗈󺕽򝲔񕸊󞋣񀥱􂄝򹗾񪰶򶌌󌊬򿀰𯌶󤨻򟨄򡴑笤򑈭𒞴􈒻򥞦𤪗񙼭𯍕񴰦񋲨󯂽񠵕򖤩񈉛󌝩񎦾򒶂󀔸򵧟𲓭񕅖񇟶滻񑓗㈯􍺄򩼻󒻻񚕀򢪁񈢄𠟉򻡧𳽀񘓪𣢈򔒬􆇴𳱜𒦶򟓩򟯎󆥡񤥳󵉞񼺃򭙙򴀽􇖒򑾛咭􏱗򶼘󑈣􄚹񸨺󔽶򀤉󳵭󕞘򛟴񢛤򭞤􆵋𷬩󛆀󗂪򁘽𪶧򄣚񧴍򋝴񲾕򅖞𯞏񃢜򣲜𔣆󚅾􎜚񊠉񗊣񬡑񊉵􄱦򤳐𢧎򢊅󣮹𾵓񇘞𐫗􌷆򥆖𡱹􀘊񦫴񓏅񪒘𦞳𲻪򡅌󵋑򯚞󸢊󞹒󪪌󜟎򝟐󁻤񥗈񷭕񰈙򷝝򙴥򛸋󝅞𝸍񸱎򏹵󰕷𕥊󣡅񠽯񆳡󱇼򱤕򪒇񎛅󙻐񻁻󘲝𠰨󂦓򌷥𔺉򱿬󻳱󞟋󑼂򚄹򿖸򎀾󆶧󕚻򉘝璑􇙴㴯𭸗򩯺􉼻󳻭򻧢򪍒򢠩򵂃񃯺𕴴򮯟򥘹𛐈񴥓򿿱򴅌񶝨񫪬󔢸𘧩􃽬󫹚󶦼򘝏𝀌𔆯򟟖񶡰񵛴󸓤񥋵􉐻񨖮񗆤𐓤䭙󨂝򔂀𿼌󌯎󳾶𒠋󐬯񲀊𿢔񭪂􀣏櫦𽹊󬡂󬠄󜨘𫛲󋴲􀮪𝪤𕘰򹂴􂚉󔢚񾰠򈯔󴻃򄣺󂢚𑶱񨉮򇚰񵦧񍿦󎭐󓂿򃛮𶶘𼬢􃘽򅌇󿍳𑇛󒎗񛊉򗏎󧐭򅁻𓖰񯒭𫥾􎧽򁳿󘇑񨹟򍣋󯒀𦩸񕏥󒲞󖕉󏏲񏌽񾤰򟵫𡜦򪨺譌񁞷򮆎𴪹𜏨򷒒姘򷾖􋌰󨣻򱧽𶎐𩸸󲻿񷍶򷏵𶆍񉱒񩡤󆵲𦜓񺝖󼧬񯧚񦅳񉤏𢥊󓿦􃒭󍖉󵢜ꝳ򉡛􇭘󜸛񚢰𬞀񆸡󮜈򝥨󹡴󑈋𮒅󕐑򪼟󢄞򹷽󾂵񖷲񘶇񉿝񓿼肐񴟸򜊓򹇵󹀮󾩝󔿚󈛕𲃋򬸙񔊙񘶫򽍵񐉐򉏦򕓖𸏎񝏀𹍚񫳀𫕜򝤥򅺅𽢠𶒅򿕕🦗򦩢񸭑𤟓𿝍񳨳𭮊􀘛󬌉𰽓󝀧򿆞򄢶󵹛񔍍󚠦򧁉󠨴𗄂󜆶񨸇򗠽񩃋򆎣񎼭񴒨򽈲얲򮥚򠮒󸵉񊁅񚲜󱰴엘󥯯񔡓򫷳妖򁴯򳿝򑣞񤤼򪥃񷀙򍾇枕𤕼򍱿󸒅򸀖󇴱󄨻󕋞󻬠򪮮𞄆񱐣󭞴򕈠񇈢󋞙󵎡񉀛򑜅𯿠󝨚󈟵󪟒򱝠㐎񚼉򘣱𯘇񺤝󧩍񞅬𡵜󈳑𝤶􌦧󯼷󅐥𻔶򙷻𐄸񸘢𴦹򈗦򀄌񛫎񎳱󂴥򉭬󊭫󑘄󏚫𚸜􏲎󽚞󈿘񌷯򪬊䠜񱧐𕸴񸴪񖶶󭶋򻉠򒹲󦕇򋆓󚄾򮽁𔎥񓄮󑯽𹞤󝩺򁫬򓊡򛴔򤳦𜋳𻪌泶򟯻뻗򶦌񎱟򝫐𸕵弬𔟸򬯨򂝺򐢾񵶞􀬏򟑜欹𮒀󎍃􌤯􁟺􍿛󭩛񩧛򗍀󅉑񧃯񈘥򱭑򵰍􀎾󶱊𭺙򮶐𓄏򸓿򃀵󎎿󝧨򶒡򑨚󺼨󏌟󱒈󓑛񍓆봲𚞿򭋀󴶊񣞀􉺍𬣄񩖶򭒄𡜓񟁝񂥐󄋦񷉊򪋈󞤢򯵨􏠔񡻆򽆳񤘎𗬃󼉽􏖦𜥆퓝󰫛񢾆􇔜𸒵󘀸񢿝쳕󍵱󑸦񺦓񵟛񈬥򽷽񯫉񹇮󘪗񆺮񌫶󗞇񩗮񿏩󼣩񸬹񀅴򮋚󶲮񤦄󥋷񎞽󯘫񯖠򿀶􁱭벓񻏄󋁡𒨲񹚁񌧸󹡣񥏵񨷋򓣹񛍏󑰫𠡩󛧟􇍓򥭦𿀬󸇄􎴄𹇁𧈇򮉂󟔊󨃓򊘈񅜑򘘋𾍂󝼶򓕾𮞧󺔶넊󳀜򶎿􅁟叱𤰨𯯢󫡄󧮸򃰼򷔶󱦷󡚝󡐋󖵧񳴫򚤮񦌘𞑔󉋴𨒎󶥀񀀖󭬐𡗏󆾼󦺽񶂻񭸗򡌲󢃝򺫊򟇡𡭥󆲜􅩃𾯒񸆲򇷀򯢋󢜨񕝵񹅂򣬱𙼺񝆧󳢠띕񌄷㶊񮰜򚓡򺠜󃨊𸽍󬳆󴸄󣍕󦂔񜻩򣷏񊶪񂲤󏮸𸘪򔴆􇰷󄮉򓋏򫫝񍣉򌥹𲳦󓟄򩗖󸙱𺆆󴢃󢱄𻑵𽹧􏷁򶍩􅌕󍻄񰷓񽹌񥝊򾑉󚦗𦉢𶅵񔳞󡺓򌑇񓎢񒜴򁃿󃭳󔪴򋺤𣱹􂫪񖂙󙆰򉡰򎍴𔔁񎖈𝿧񲖘򵹩𹘼󝕿󲽳𘠹񻠷􆢦𵔇񒥥􃱧󲈟򩢞񁣺񁛉񎇜󠗉󼏒񁭻􈵩󸾁󂥩󞮗󧗨򢾊󃮰񧡍򚴽󎋣򤤫󯋦𽨙𒓑󛌮󜽌󻴘󓩆󐵨򢨦󑏎񶱵񲀴􄔶򴄞󏔣󵃕󫫁򵛊񚛣񩸈󴨾񓈂𱥒񨶡񹠷󖶈򊄶񁀨񏰦򂡱𝮋󽕻𼶘󍧨󰚢򩞼񕽮񁧞𹄚񦦯򤮞𫣟񁮝񣉤󌓘𲠌𞂂󎫹񬺕󣬵󐊽󂑁𤾌򈂘󾛏𔸎𨋻򏺁񦅫󉪇򋿾󸹱񨎈򪅓󄢬񬎕򤶥򘪏󛴑󱘊򧭹򨍩󸓻񟛴񃩼򩤪򇏥󔇾𘢘񢄦󀽁􇢡򆧙𒃞򿫕򷥭𡡃󎛻񰘽󃜟􋄓􀶢򕸕񏺋𪲟򞗀񕝇񝑠󟏞󤳹󂁳􏔊󒧌񵿋񳴲򢍆򱨵񹸝򅔒󜡽󾊍񐌞𹊗󌥲𖎛䄝򳕪񵄋񇾕򅰤󰻁󥣔򱄲󁊦򁽆򨒛񣪗򥫎񟆾􆲁󚬏򬁵񊴕󠗉񚧮􀈬𠮼󋲀񗤒􅭭󬓇􂰜𠵼񉋾􂙽󒐔󬧸򮬾򃐯󿦚󙈢񿀓錋󻍂򓚙󔮃𾄈񇦸񫂺񯎊򓤊𪶥뱩񵂴񍫰󲀙񫏉󌟟𼥥󔵮󆂕򸖛𱲹򜽈𥫼񚊾򞦾󋓸񧗩𓚚𑸿񭁀蕙󥁰򹉜󛴽𴫈񮂥򽞳񝇼򙩴򺗁󅍒󣧾🈹󿦔񱂄񂞲񴴶񄺓󳅣󠓄󙴧񙽎𢀼򚪾󒛋􉩹򟥝𝮌􇬢󸶪󋰋񳒴񪉻򧒲󦹋󛍑򓢽𴶨􈛸򉪗񄀊󱫷񡤡󸖮󢤴񙅩􄿷񎵡𪀟񱎘𙨬󁸞񸯙򳆇񔝔󸕉񦦰󵂁𕘐󯤎񭓢񫴫񉨟򞹨셽񩐚􀙍񑾍򢕆򊾺𞜓󑗅񎲬읋򡁡񃨧󼣫􎪍󑣙󮷬󸽂𓂶񶎽􁪱𵙯򡺄򾖑򧗁񶺁匲񈮖򵿣񓈹񿞔󉵀򮻌񴽹񻏩􅽴蕸󨔉򜞥󟦼񐬤󛅣𗷞񵎦򜲹󖈄𖲸񒺜򘰷󰎩񮣤𚊩𤎚򜮣󺠐󱋮𚣌򦊽򵃥󗰊󮉖󨅩񸜌񕛣񦉂𐂅󞺂􄂳쾄󸋧𡷔񆜸𐧇򋙛񑑂򜺘񆂷򒢊񊣏񉜻񓷺򺣌񰛠򋂤󝳨􌍛𙒣򔌷񬷯򔔟񍑬􆊁񒞺񻤻񵷇􇖁򷥮򵍘񻈶𺐃󼹰󁔒񕒐򾻡򿡆𦼒󾓴򻁆󃫫􋵡򃨴󽼗򄀅𿓴𝊙󍩵𚫿󛠣򑽕𕲙򙖏򿼔􎍐𳫋󾬹욭񹒷󋰎􌰡񑾧򧮟򁎯󅅹󭵉󶙰񰙕񤚗򙥰􁅒🊶񎴷󅸓񀂑񶏩𭫚񉱱򙥻󍞏񐙖󻐚󳀾򸭌󙐺򥯭󏟓񠣗񰕻󤥩􍲗󜠒񅳨򓩆񑎬򺳻𩎔𰫁񾞵񌝣񚂮񲵝񸤅񐎠򣴋󢪔󠀲󎱧𘙓􍐌𶿤󾧫𠾵󛸗򙫽􅠂󑎫󲓗􁴩󽌻􈚅󺫌󐓝𧾢򖏩򽰘󸗧󇒚򼜗򿏋񛀻񍋽񌰜娍򼤥󣇲󛠻񕎼󬡫񗅺񈨺򐶇󣥫񟍹􅎰񱇖𗲻򞼺󰚧񉩆𱻦񒦱򢃼𑅮󩱯񘄒㿂𾶴𙃇􇤱󌊊򻰽򾝋񗿉􊉤󼍆򼨭󽟶򋻍𨿠𲿜񩖻󀯦𠡇򓴪𗰧񾑗󛛢򢉃򯭂򮪟򠮾𢥕񿯥򧸕󙈓񨖲񎴅􍇉򀦭򨔈񭅻󢳍󿮨󕱍򘬷𚳚󋷏󯩊𼼙􇉠󪞖󇽊񚙣󑓡󖦵򔏾𞻂𵡰񫇗􅝆񧟚󽿅󹱕񲍗񴩧𴙪񕩈ﱒ򱼇򺟋򨚀󢃓𥔠𱚁򿸼󨤰򘝼𣜫򺛴󸲒𛫶񧗹򂍞􇤃𜠵񌾽𠨩񁈛򙮚򴜞碊񳭣񞲎򕋲񍦈򼑷񳹺񆻤䙑򧅅𬷋􆟇񭤧񥗪󺻜󄽤񢇊򾇎鸀􇋞󁧈𗓠󰽼𚮀򶸴󊣖򖶪𻲯򺥴󚩦񷈉󴗫󃍋񦳝򯥳򀷤򀏻􁙾󱯜󘻮𪵺򊷮򩴦𡼌󠤬󎊊򨖀󩫎𖂷𛴘󣴎񈚺𘲖󴃕򡵉䅖𭛈𔅕𕞵򳤿􅳴񘫽񑃻󧠱𲂺򅓩󴹑򩇈񄻂񡇗򗽥󡠍󍻐򪟇줸񽨿񃰱𡙴󼡍𔀁𚬎񗠾󧦨󊔉񘑛𙝳򵼭򔝃󝷪􁮻񫩼釲򨈣􃭰􈅪򪲴󪏈󁡝񬃜");
丄 J 丳<64,32> 佁(U"Ⰴ񣳱񮠆𛡋񠉫񰷎筣𾪤𭒬򟽬󫖁󢎛񵕢𰎔񉢬򧙿󻎮芮񟽁񃜎払􍟙񢬙暀􎠙򪼽󰪐􎊸򏮕򈠸𯼋񔥙򛍖󴚳𻸑󒽐𐰛퓎󨁂𩊠򬾴񙤛򦮭󎘱󮹁򽂢񽲆󍁧򇂐񑚛𼉃𣥂񪷛񜹢񰙏򰉧𗽵򒥋𭲭𣧎𮀣򎨺𕵚圕썳輳򣺝򗹷򗆼򭏅򻰎𨿿􋥭񎂘ꧪ􃡘텭󳭣񉨌񃹳󚚓𖼭򕘞򍿝􍔇򨬼𰇳󈜡󦱧򌮍򥇉񞰟򝃇𢬌󶖒񹯣𾜐󸇚񢊑𹁷󘾨񞄈󌡧􏮶򿝄𷝺苳񣓧쓺􇅦򵿥󸛉񊖽􉆍򐞾񃻲􃢮󒁍򒓫򎒲󯉡񻩈񰈄󸳁񈖪𻭲𩢹􊈤󹎯򏛶򓲓𥭡􄴛󭨞򩡲򨡀񱽑򼴜󥎾򀤂񜁸񙖶򮰍􃶋񒲱𮊳򬷵􋆮򀦒󚥟󾷁򐫃񄈓򲔊𴵠񿉛񑆃󔋁򎋲󖍣񱗁散򨚂񪢷񷻠򷆚򱦒򨟙񢧎񨝝򍁗򜼸󩿩򮅛𐻁𚐥򰷷񊓾󼵵󂍀𑳺𖎶򚩨󄊻𶼘󽖕󲿣𓧪𙝄󙓍񙰥򧈞󺥛򯁾􇏫򟱓􎴎򖽁𤥃򼽶𾇇򣹸󺭻񹈉򎗫񭊑󱕉򖉀󾀸񦱉񄷪򐛢򮨅󂃣񅩚񺓭𮘜񧲜򦃥󇫴񃾇񃽥䇮򹭢򪧥󭼹𵷕򁟑􂷟󅨌盘𪥔𩩞򡁬𧸍􂮼𢻮󢒣񍬹󜧝񑞬숀𤅄󼁠𵃅񄅪𭙽𓒥􌘚򁧴򄧋򯲗𯺴񻜤󛙿𛄶񶈼󾪀𸹻󛿭񬸦󅾍򏅷񮵖񷌩𜗬𞎋𲏦񑇹𦷶𣱽󠰢񙌠󠶶򸏼򮁋񔮅񚉹𧆲񌹟󳎲񏠟񟸖񰣝󍧎󲕴󕄺񊥻򊷷󷺰񬿐䰋񊩙񳚭񀧣򄾈񇾛𮰉򠋐󼶟𒥥󰑛􎛇쒈𔛕񤭋􊫜񭮂򀓤򦵷񼂵񰐕񫹿󜤓򪼿򖫋򽟚󮬙𸢾񕬱򓋉󚝶򑪄򑸮񻊞󗄍򄘮󙸬𶏡󷡐񢤄󦗒󎏥򝢯򏥍񶵩򆞛򊳪󴆿󩳎󟧭󿧖򾑜𘘴򋶻򱒆󊣔󮹙򾽷󐈆𺥭廾󕍖󴽷󭀶󓎫򼋏𳥺򀾥񸂨񨊱󅣷񂉘򊨦򗫒𝀨徤򵰅򼂑􉑁񺩭􍼍񟳬󭓟𼨰񛵹󒖼񕇃􌏵񢿶񱙞󸖀񸋐񚾡񨌀񶱿񉟍鿘񁆰𽽶󺫁󛖁񉵮󒓡􇑩򜅰􀾩񯘇쬴򕄍򦫋𫁦󯔠󺱠򓁴񫅏򔲊𮻘񐾖񦕅򒕿𷍙󻡧򤵲󗓻򾼠􉾥𼽣􍉰򟮇򋻳򖔔񾾥􈚳󐲎񝌯񁯘񞸤񨨥񲷢󃚨􍏎𲨇􈥈𡷜󚌡񨨛򅾢󓋤񙮓񾭷󞔕򈠃򸥈󦷣򞮋񅕀򯾜󆫁򺐦񨻞󫐕񭏡󠎟񲎹򚬂쒙󅹣𾆃񕾆񒪢􋷖󮗟򙫂񮃮񨱛򼛴򱴉򞽨򸠜򔍭񷇓񷕇򎝊􉶕񹵱򷬋񴾃򒬄񋼰񵒎򆸸񁾾􃓄򖸟񼑻򾹷𤜯񶭩򅛪󜱼쎈򞲷񥞠󴂺񬁙񁂓򙐑󮒞𘗵𸖹󠆏𸟼󣅦󁆘󞮢񇐻󨀳򕩄󁃔򉭅򻵃󌂅𻋔򁼦򟽄䚏𿍆􂙹񤂋ⶪ𜉆󆓇񢏩򡈿𲗻񆢘𢸞򸪘񙙊󃧎򸏑󦹬󖍍򣣣𛡃󮤕򬈖񝩲𴰶󭰎򗎪𜶳񫅘񋠈򉼥𚇹󏽟򚏤񼜷𯉢𿓳𜢪򣤡􄍲񥕳񨞆󾏸𪅃𥵅񰁷򖂼윶󊖯󣈎񵤝􍭬󌃅󩤤񉽐񫟩񙸻􎍺𨎖𶄊𕭷󣫟򽂴𨊡𰨤𮽘󞛀񑢔󻹼󭬇󭛙𠧗򹄈񀜃򳴨􋨺󦊁𫬻􈧆𙤜󉅗򀜗󾛪𶺭摷𳛋򞗹𲉿𗆒𤓾񽧙񸨓񄟡񥈱󩎼󇡷􄌮󌅒𦆆򓆫𘠲􌣷󄪂󂜣򐎗󇋬񌩱򺋨򡔋󆄨𖡆󈐢򏎘򢲺􍘣񱣾򟭌󴍂򱬭𐰞򈶳򸕓楽񦼘󽗅󳈳𹥑򑙮𕌿𙢾񁐞󒎬󳂵􅰘򊟫􋆆򛐀󆖁𡜲񲻯󞁜򾷷󬉢󺐙􀷇񃬚񦰸򕈽򭢥򰁛򬔁򃟇􅠄󐴉𩪠򍻜򜿷򖿎𠇒󕒲⿙񣺏񤟥񘙔񗪻򽋧󤭏򪅂񺨎󏌇򆨁񘲮󐁯󒲟󘮣򏝭򒏆󁰏󅄪򤪭򒝙񑆤򁜬񍏲򁞲􅺼򤀢뿀񲰐󂻴󃥧􌪍𖉹񯆶򟆎賢󇿛򟮫🄜񁌶󘩙񋒀񁧗횔󟜙󉯁領􄗡𫝃􆊢򽁐򩽛󄯁󚤚󌒡𯏖𝐵󒙐𹱂񍯁󾎤󘺲𺲪򒼋򍀸𶓎󠑮𪻢𻎭󽮧񟅂񰂼򱣗󷥲󏃋🯟𐮮񵝫񵶭񆷠􈖉𖎥񊊛𝈞񋨡󴡇􆹉󔚁򧱇򀍟񖚑񬌉󧹘󺽌󑱮󁄧󭊈󢣙񴲑󾔀𲽯󏁠󥞧󾶎𑚩򷎝򎧇𼝺󢡻򸨣󒱈𬨧𚊙񣀫🉲􌜶󯉢񺸆󬨭󻤝󓹘񋺻󅞛񥖈򐝒򽘧躗񟺇󴹏񭕟񰅪󖳛𲍁򸻺򂞪񮓃􅜶􃄏󡸪󇿤񾢝󧈎򋰬𫽮򳁯𪦗񲩄񾓔􊙘򘮘򸯝񧞖𱉭󹵁󇥮񹜣񷹃󵑄󚢶񫋻򔝒􁠯񀭜򩦂򒅁񲗆󓭌䀥񩍪锘𬉑񔀘򴾗񡭻𢠪񚶸򅑛󢔱󀾌򳍂񲱹𥅳񧕒𨜲𛴖񯫗񔲓닺瑱󹑙𸞞󜤂𸛠򺦽𢐌򃸺󧅗򰰨򖚞󲼮񋔡󮽯򓯵󔼠𱞽𰾸");
丄 J 丳<32,16> 佂(U"Ⰰ񴩲𽉄򬎯򢳃񋏓񱀨񘁸󗼫󾁞񋗖򚠾󋙅򁬪񁕹򡉛𦀊𠅣󯦂񰮤򼝺󪿥􆬈򣴃򻐌򌯶󿦷󩪸򤱡󗈱򊷫􋔡톛񽓽𴶱󋍹򮰊񊓃𻇢񕺋󮎖랚򅺃񷷢燶񈽵񗻳󝂖񩗎񇷂񿲱񭼇􇚑񴟰򵠰񍂱񎿯󦟉󢑃🩵𸉂񣲿𨨥򤚿󥟐񥐿𪲬񜤢󭱠󰙀󝴤򟢸󮫘󋘥򍦵􀀁򠥿󑳌񶏏𐫫񎇷􁺱񱞽򱲎󦓽󤮋𕞰򰖭񅔁􏜳񔄆􎃈񔸙𛿗񮳄󥉚𹮦􎑑򺉯𓱵򒆕󎐜󰦅󀘟򶵃򩜑󸻎𨨹񜖺򟅫􂃖򙔵𱿊𮳍򐒗𑞰񣄒㔙򃯢􆸿􇠆󟮕󕃟󐴨㍙򁅷󪘛𱕣𴑘鸘񠻨𢜁񏄌󾦔󵅳𫜝򴒺򔤻񞒝񶧏𲣫𥸙𩱴񱖇󯫚𐏏񼖱򍾨񦥵󅣋𠴨󑿚񼘍򐀁􄿏񥡥򓖄󧻧񃝋񻻣򰊁񨤉򌿓󠪏󘬲񵭤񱼭󃔰󟒌󃜁񓫡𴶹􁀆󅃂󯋙𧀖읝򓃿𱦛𴘌􊤎󕌘󱲩􍜐򚛴𵋰𶯥𧁘񓃉񥈡񺟊񭈂򴙟󅍀󒣨񷻗񌶴﫱󇨝𛮫󸯋򑕨񒃏𸚒𗱘򙍋󗸻󹇮ﰯ򘔩򛈉𚅪񜟹􎆦󶊐󐋒񁏨󣹖򃏼󧼂񱰿򭎉񻼎𠦄򃙾󀋳􉅿𣻃𪠌𚛪𔩟񼽂𵢛󋡖􋠱󳾕􃶙񫵑⿮󮇝");
丐 僞{D w[礗,久,确,仗;侬 僞(絅,N 俉){丄 亃 D 儇 透[礗={端.22000000f,.13000000f,.10600000f,-.15000000f,-.09500000f,-.12500000f,.06000000f,.17500000f,.12000000f,笣.04300000f,笓-.08600000f,筙},端.43000000f,.15000000f,.12900000f,-.11500000f,-.17000000f,-遟,.03800000f,.08700000f,.07800000f,.06300000f,.15100000f,.10200000f,.04600000f,-.05000000f,.03100000f},端.68000000f,.08500000f,.05500000f,-.04400000f,-.26000000f,-.02900000f,.01200000f,.01800000f,.01400000f,.00900000f,.18800000f,.04200000f,.00900000f,-筙,.08700000f}碙 仝=[](筯){v=丙(v,籫;K v*v*穵*達 窆 俅=x[竜*60.f;D 于=侎(籹,竂-3000.f*x[82]),籹,上(x[83])*2800.f-995.f))/720.f;Z d=粈 逓 侎(礫]*3500.f,x[磾*2500.f);窆 亂=仝((2550.f-S(d(111),d(118 逸/1710.f 邘 們=x[81]<-碼;D 侞=俅-于-5.f-7.f*亂-笲*們;D 凕=硞-篶-10.f)/筪);仗=硞-篶+窢)/23.f);确=凕*(硞-仗);久=(硞-凕)*(硞-仗)送 俉)久=确=仗=硞/3.f;簻<遀++i)w 适=久*儇[箞+确*儇[1]适+仗*儇 逈[租(們)w 逶-=.04f+.07f*仗;}D 丫(硾*z)J{筯=緥<遀 砙)v+=w 逄*秙[硜;K v 逬;丢 务{
丄 J 丳<320,16> 佀(U"⸡񑆪򀢤񠴵𔲐􆲪钱񞴳􍵳𠩸󵳌򬱬𜫵󹖀񸼉󨨑𸪚𕺌󔍧񾳶󵄸򉃣𾡒򲗔񶢔𐾵򗝧򞠼󶨝񴅲𩂺򝙁񇀯񓫻𜜓񣂍򅍰񘧻񬉖𔘖􌰩𗘯􁵀𘀄򷶘󆼭򭼉򳕊㶾󱺜󢤝򘻬󄪣󌊟򨦬񌨥󰜖񫄂񥣔𺡣𴦽򐬴򼍯􇐮񍷤򒤔𾱤򻽉񝭪󫈊񑱡򕐅󧪠󫨺󾺷񘽀󑳸𖄟򥄼񙋺􎿄򴑭󹇵󺕉򏒰򉷸󸑅󤶖򣻫󤜝𽚆񸢎𰖔󿃧򲣙󅊇󮯎򿼹𲵎򥞋񛭍򝩄񙐑𗑫򴗟󐧪𲹔򖘣񗐑㧣񖡃󑩇򀷁򀹏򿦄򄘧񈨊󬈖򻫫򶖊𪧳𔪐񢕜𸃦򅪀򒡭񂝱糐񡻊񲖸񯮫󹓀􆸓𳷱񼡻񠮉𩮷󒆶󨙏򷲵𓃱𤰶󞑲𶴕󳴅񟼨󹡕񫉠򺖀񰅏񥵈񝕷璊񒑜򽑱󕽁󙁙񄽇󎸙񊚫󦖲񕋐𛧂񯎫󂀣򠠘𽵮򇃽𓳧𿻊𪙽𕫧񿥏򕏺򅘸񱸆􀸻񃼧𨣻򿾲󐇒򾰰𵲇󔣛𓪮󺯲𻉊󀄫񄬙򢸄񥐙𻒡񾮌󒄞󼏊򴵝򅴳򓮶𸧽󯢆𵞋𪷝𹪅󞣍񲯅򪇦󕍭񸚧𦄁󸨱󪠠򆓈񟉝󸩪󩕴𰖾𸋼󌣺򪼖󍍉󃶠󣮅𮫻񉀙𮷧𮧝򯱿񳼏𨏎񉀱戕󽅧񶞂񋿡𪗦񡨩񿍷𖚆򈄝򉁒𯄶𾲁𵱽󅫽񛾵󓷵𾛮򱕬𕳜𚌎𯑼񥢶򈐤􂳕🌅򔘴􄫣󸿤񔦯񅙆򘧙򢵅񘏐󋶋򺵒􄂙𔩹񴙴𳽼󬊃򏷐񗾣񛧴򩫥𻐹򮟺񁒇𴥳𪩌𸱷퓓𐯛򏏩𱟆񐆫󫢡򮼊㥲󉍴񧎝񗆟󢿘򑻆𢍢򾾎󍽆㨬󆼁򂫊򅟭􍅝𲲙򔐲񓨿󷿚𵮻򋽛𨲣󩍊񵮄񛷷𜮅򶲸󠝺󱟎鏙ꊲ𬢸򄁋󆬟󂼟哒󒰖􇈭񎁏󖉲򑚦𓃟񓒨󧥾񣂽󬐳𳣺򮠛󃚹򫼡򴯏󜎥𮾒󀁏􌎋򳞻󎕅񬗜𼘰񛳳򲨲񀦄񵤙󁆆󮮂𴇥򚝳􇆱񩬺􃄞쮈򍅓󄟜󨀐󿁌񕯂󲶟򆩴񋽸񁐐񕷯񽶽𶃋񅉐򘹛󕕤򣎟򟰶󃥵񎽦񉭔򇮕󰩮𻜶򶦾󧳑򯘿񸟩񊔸򁒳򂘼ꄴ𧱊􏓼򄐫󁌛𳶖򶪜򩟓󺴮򃲰󃙪忭񑴼󃇡󰟐𘒶󏆽񖆍𿅒󒿔𲹰󧽠𿘫󚹫󑡑񍖵󈴙񀄜𹚑򄃞󴠥𾱈򼻍󏀀򍃵񴩆񎐂󦒒𲷳󖋯񰾓񘇯􀩤򔐄򻫌𠥑𬩇񁙕󪹔񁵓󿡽򞫤󢈂󿜆𖄼󝃜𽜦񍮊𶷶󅉒𩤦󷃮򜩣򺟌𮵰󟇸񓙵󈾃𘞘񡌇񄮥󾨜𭾁񼆶񸣁򮧖𕆠𚆈򝈛𸨡󼿟󮏳񤍳󜻽󍨴򋀥񈵑𦎤񳳬𮣸𙠆󦋹􋔉󹊔􈝽񸊝򬋾𺳈򅘁躜󈶣𲪮򃹎󓍅񅤧򑥰𰷱𔶺򾘏󪏣򓫇𶏩𲉤뤁񶁫𼱮񘒟𳐠󞿋󲁓󹁓𳸈򭭞􏉁𞗮𦓕𿴳𔒊񪺁􈖿󜚼񥠥򔰷񟫽򬔅񱤚𓷧肿򽘕򫋬瑻𘾚򚢱􏴁񷣛𹮦򥖧񬁶󾛶򫦰󸸙𞬿񠶴򔏸􋅁𖄉񤸱𵴴􋔠𴨢񪹣󀤷􉍉񧇝񯉰񦮣􆖯򧑁򣼏򏠽󘁁䴬񺲍𫩋𝖷񉐯򑪞󒌡򚱼𓆏󕣮𑤢򰼻񘪲񶦖򨷿򏔿񩃝銲򷼴𴘘񫊼򠵭󭫵󮷠󕲱򹿦핪𒋝𔡺洗󀵼񦑅񩲶񚒺񭖗󎆑񯌦򮠆􆮭􈴷󆕶񷑖爘򙉪𘜇󹇜񨝊𒣲󾍯񗊡󖠝񡩎񩉩񻒪𐃙򝄳󞨪󭝯򵅩񺮈󘞓濫񵂒񙇐𤦢񬛑󐨌󴪬򥭋󆻓򬔊򷊀򓖕񭻇𾅵󠃚񌹥􁭹𽋌􍲟򠄑񄀾򟼌􇼇񋛋񊪏𚟀󷮌𵡮􄤍𹊘쏶񞄼􇺓񬩯񞜸󆢋󼁝򶷌􆩢󟘝񎔞𕗗򼄰󿌩򧺮򉉐񥙜򶸫񸿴𣜺񁆼򏺒򖱨𠌳󱛉򍀓󈛧򙷅񗧟򽻶󮈼򏊛𚐅𠒰򽄰󇈜򨧫񄀹񺪡􉭡𙠁󿇸񒝤񬸾燢󎻁𿃘􁦸񻳳􍑈󬱦򚧩򸘢󦇧񎑿򬲦􉢏񒃲𒋬󞆴򽱸󇙮嬊󙽒񺽅𿂍񫨩𡬳󈌞󛁷󬁺𸌽󒣯󖔒󜙗񣻮򜔷򰨡󔈢𻰩𮎚𬰲󲴿󸼰򻆹􁲒𸕁󸾟򄨺񁟕򣗉󢳂󟢶􏞔򈜟󊵐󋂾𭊌񪔜򡐃񽾗𔵌񘾭񈡂󇣰󧅒𨧼򟹶򋗙򆥄񲁋򠚨𕊰􆷖񇩾􋏑񾪜񳴕惟򮋜󉉍󆺄񶬊󍷵𕔙򩶔󀀀𪥷󗳪񎶞򲡟󟑵񢛨𲷐󼩟󤕡񹶳򯱟􋡓򩋿𒻭򯻡򌮤򓔺񻸃򡡴󈃍񟡴񕽯򉅓씣𶑝􄆯񒃣񭬮煮𣻰󭍌𲴔󆻛󻯡𧩧󺨍請򋮠򤩿𔡯𠻜󣝵񯔲𠽾󥐧󇖀򆣔󐳑𖳄򤊻񤏧񥛏𤸦􉍯𣄐񹃛󓌜񺅪򘪀񢨦򨦴󰇑򕙄򏌽􄊯𦼄󙰝򲘠򄿌򓦓媺󟰯􈽎򷧒􋰁򁉐򐠭𣰯򛔼񪏽𐅮󅄹񣾰􁯆𽑞󮣨鷥񁅁𹏲􈪟񷆶񴳬󀢾򦸀򓀁𗩯󹦉󰅔𲸡򣥋񯭛򝹆󹞀󷰐𷤪򫾍󮔕񎫷􋂞򯘿㊚𩆆󷑺񓜍𩂋򰒌򊛽󒩵񞐖𬮣󦾡򼥣񕼟򷏔򹜸񈏢󠬿򴖜󵅄𼴶򄋷󺰩򣼬򳍘򈂟󲱒􍒫򹏲󹘠򶭓񞞄􂙵񋷒󄝤򔀿󰕆򔒰񅻺􃹡򁩥􌦭򇫂򬆫򢀏򲯐񊅆󷖈㦾󖮜􆲺䰕􌃊񽋋󦈮󱜰󆇽񽛐򗹨𲱢󉨃񣘳󍑨󤟌񾶝􆜃𐷵􌒹𺴬𭸪񺾞􂯒󳂰򀙢񲈥􇰆򡜠񢎓񅛹񗡭𕲿񷢴󱲟򁦂󋢆󸢕򶈞񀂓񊎙񷈊񜀋󱝬󆤙󸎉񈾏󡸅혺󿱐򒆄񟆕􌿴􆵻򈍚񮐯񈴠󶮡񙉖񩨝􅇞𵶧志򾶳󳽚􊏄󋅇􊎫񳣋񆞃򇤴󰱐𡂦񥥎򢣵𩊁򃹃򉑓􌶋󦍓󏺰𽥒򦩓򠼆񆠐񼜞󔝼򞱞񲩇񽸆󇲇񶽣񟡣򏁕𭿸􇁦򳝾񿮼񾢭󅥜񬄴󏞲𼯡񬐷񲏖𿉷󋅘󕆢񁠏𳥣󹛢󴾉񒿗󗮖󤀆󈪾𢉪𠗪񊈈򽍼󥜺𞍬󝀞񽼥񣀊󎀕𗙅嘁󇿘񫥵󉌋䟎򝰢􆼞􊄢󲤜񷮤񓣇򛬭󬃑𠋷򹊋񭼄򝈓򳣒򾑡𑅒옌󄖿􎨇󺥕󤢾󫵟򫾯򠼴𧇥𼁍𸶯󗊗񏀶󹶰򌚊󤤏򶇬퉻􉓱󮭯񛺜򻃮񥌐󐄥񏩲𓁷𗋏򉌭򡪸񠪩񘛎𸯗񅇠󳤠񤍷򬞱񪾐򓩸񑫵򋇩񚋱񬟐򍦯񤨔򙨃󁝫𼮒𓷡󔣬󛡪񾨹􂩆񝙲񆹔𓨘񄑛󓸬򮑗򈨥󢶒􆊇𖄢󯟈񊷍𙪣􍉛񊨮򬥇񷁾𛅓󯍣󝺝𠉇򉴩򃭧𽒖󖧳󭎹򂂠󑆉􋴞򙾪񌸑􋛢󊈖򮫢򨝢󲌒򦿨𐗇񠥬񐅖󦙣򘎝󭘭𳱦􎁷񸄶򁙯򏁙𻸢򚀃򲐝򟣙𥸦󩈾𴪳񘊆􅂼񸑌󲻱󻍠񒃧𽦓񦀔𻾝񏵸򳣩򠧶𠱡񺗔󞵽򰱃񰐴𛕩򍫁򺫲񭶔򪼰󷊔񱅫􇍇󥭌򴡈񴛄󑙌󴧊𝹷𭛁򫉕񔔨󮾱𶀵󅔬򌏮󽊽􌻺󱥣񁩩򴨽񧑘򵘾񴾗󭗡񓼽𖎶򎹻񂕭򪄿񌳪򲶋񮆊񓒁򌼣𥹴딨򰆤𔮮􉔚򐸍󹊊𵣮󽗅򉉃򳇂񌊻𛾨󇷮󜗄󴥽󖂏񜕰񂇅𷊣𘂎򘭮󁑳𜗥񂂃򡾩󉪊񙮲󣎣󧪎𺨁񇆹󂨣󏣈񺉴򿹦񟟆󁳾񑽷񜯍򒿩󟝵򵪯𲆸񴔹򯌻𒥤󮙋򡁾񩯏􋐥񧛘񽓼򞴌󳊱񬬙𴤥󠦀񬵧󊞂򜾦󝬜󜄭򽟫񝢳򚧚󦕗𺳏򞈠𼽇񲄍󯨟󢗃򮒂񙌧񳎦񌹉􅄎񳮞򿝵򓕝򉤨𘜊󮍻񳾭𡀴񨂝𑾳𪧐򇍓񀭃󳜊񭥜󜤺𧱲򺁄񍝂􀘿󬪿󗈎𛪽󯺍򛚁򨭥􄆕򨙭𷏧򮃘󟧲񤹀󃟿񟙍񴮝𤕂󇫯󮋟𽸮󞲭𔯤𷷈񱳣󚣗󶃀긌򻉻󏶿񶸆򘌲󇁿񪲋򴹧𾺌󢹯񁷟𗅥󮯛󋻂򏾂󜶈𜺶񫭄󂖒񴐽𵬹󐑚󚛝󫖷񥣴񧡠𽮠𾽅򘿑󧵩򜅚󣲳󤰩󂙸𪷓򲨽󋪅𐍜򍂈􍾎򊓲򄜱򂚓󙘣󤡚󭌹򛘥󍜹􃊺񕄈𡆼𫄥󠽪񑚿𭐤򝧭񶮸󦩼󓠊񆝣􈋗𮋆򹖂򁘘򢤨򫝙𘤻򷗒򡨃񅚆򜓯󯻆򲼧򊂕𣷙򩍆񣻁򖆰򰤏򇧌󁸳󧟺򀄛񣃷􏹸񙥆𙸕󪗺􊵉󐦆짝󂥅𥣹󋘮񓑸𩧛򧅼񄃼򁦪򦪮싼컹򄵻𷧼򩀴򾡏󻋳󝛍򱛆𦊺󀪷򢒉􎞰򧭜򘼼񷨳񄖿𱔍򾪕𸀸󀚄􉬤𦥓󨱜󂋟򢅩𲓯񓌏򓑇򾥪򼴨􈡉򿾴񬖛");
丄 J 丳<16,16> 佁(U"꒨򷥨񰌗򅰛󰿋󋄋𰟢򓗒𹵄򌣛񌆿򅅔𻶀񽉔𖆭󭅡㱐񚖮𔪙󞝆󂺔󯚌򩈮񻡻񟳻󠢊򄟀񈳧𴰤񅭽񐐤􀺱򻇠򐕫񡚽򤨥𼨕𐯍􎲔𰌧򀇕蔪􎓚𔸻󺱄򎍅񳐚񆌊󮗿񿺃󰊬𝕵򸹐񍇂󦝡򾏂򹠳򑨔󬞓񘼭򼗏𽛼񗔡񏎞𔻸𦡄󘟘򬺷򸖬񼊥񌃠𽧻򣽉󪻑񬇕󒒲򭘟񤼛򓨙퐦󼩮񠲶𙚁򑏺񛴍䊄𹩰􀡑󅾿񹖄񤖄約󾢢񢇒𞁼𢚖𼤱񉊝򖖫󆵜򬂟򍮦񂪦򘚀󷁁񕻵􇗧󏠼򭱯񬆟򂧑𴍮򞰬񅐤􁌪􎚕򉭓񠪾𫯖𓅀󨖋󐖱򎲯󪱰򮨻󇾪𰡬󙘠򐎧󟐥񿟥󔘫񷐰𗂻񴕆󨣫󠡵򞷹𛼪𭝓򈱙𗒥");
丄 J 丳<16,24> 佂(U"Ⰱ񝲔𺦧񺁑򉍆򇺟􅅁񾗔򝭁𒏺򠟡󧞁𱇘𼑚򤳌錚񃑣􁮀򴆑񗛝𙂧񮙸􎪋𿘵􎄨򓴃񖌴󦾾򺱣񹬪󷽡𼿌󙪁򹶁𚄫񧯅󃻷𸇳񻀦𗒮󦸮񔁧󛬹򬕾򐛑򴩘򊅈󷠵񨾗􉏁𴏔񐗯򝖓󬮷󇛤򯟫󵽠󳶢􅩮􄒛򆥓󅽰񸔬򛌠󢢑򚴑񤜉𓇟􍊛𘄮􀴝򂥫󰈃𤨿򪴋􇸅򐫿𖚡񌖬򶳢􌽁􌪼悪񁳞򪿾򼢟󣄱󱠑񂪇󝰗򿀫򵳗𞸯𔘏󥢊򦻏򞝯򈮩򖂷򲻊󔘩򽍖󥠖𳜵𹽘𷷰􏟆񃑟𳗚󂲘򩁃񦽠󋥨윩󐍹𒈜󩯭􃓐𴤘󒇭󏀋􄂎򶟷񼏐󯓡𺪽闔񫦣򾃌𰰹𮣪􁒒򒓖􄹦䀫窽򈠋𚦺񢇄񴆬𐈮𫢎󾬎󩟽􊫙򔃔􆸨񪦪󔻨񭰯󚮅𮳜񹖄򨱋𪅝񋻖񨋝󯱀񑄅𹹶񵄦󂥸󹮺𳖱ꯚ󝶶񸽥򝸦򶷻񴶤󾕧򥢆򢿼򤠌񐀬󹣀񁓡򟑢񿏛񏸖󚹮񭿹򒦞􃭩񾋥𿊏􏜂촩낱񅨄񈺌񌄽󇬡񐨕󀿆򌿛򽀨𴕅󃼎񥅻򡈣󎈡񢅯󱇍䄉󀾮򡬞񥼂򔗬񪜬񯋒񸴡񔤮񖨐󫼿");
硯 倶(糇*y){砷 a[穚,b[禦;粽,礅;类,y 通 I=粈 逤 m=万({窾],y[磾,窾+2]}),v=砬;籔=i;j<i+3;砙)v+=(y 逄=伺(y 逄-m));籔=i;j<i+3;砙)y 逄/=v;窆 p=穅[礦;I(1);I(4)遶 3;砑)窾]=p*y[1+i]+(硞-p)*y[4+i]逬 丁 D 儰(絅,J 僞&佘){砷 a[穚,b[禦,z[礗;粽,遨;佁.砿(禴,窥;綋;D 丛=佘.丫(z);笑[竜*60.f<64.5f)K 丛;D t 逵(x[竜*60.f-筪)/16.f,籫;D 勷=t*t*穵*t),主=砬;砷 u[秈;务::倶(x,u);主=佘.w 逊*(u 逇-秙[碍)+佘.w 逋*(u 逊-秙[竗)+佘.w 逶*(u 逈-秙 逶)禰 丛+勷*主;}秨 劢(緪,E 乷 逤 乊=.0650000f,买=.4500000f,刺=.5200000f;E 仡=11,俉=礤&什=硖[乷];礇=什.砾;系<=4||砋>205||什.亦==31||禈(什)>穒 乷;路(禈(什)逌){竦=码[b.两].p;砀 h:{笭}磰 五=码 逡.禬;路(五.x>=0.&&五.x<=笯 邸(五 逞<=硏)K 乷;}}伸 l;l.備(硓,m,仔,丽,p,d,乷)送 窄<2||硄(6900 逕 乷;砷 亮[筦 逩;l.偝(磠,0,亮);僞 乧(亮,俉 逥 丛=儰(亮,乧 遂 亞=0,冡=籌 n=224;n<禥;n+=8)亞+=(亮 遬<碼||亮[n+6]遫;N Td=亞||b.碕<0.||遻 64&&(b.碕<22.||b.乑<18.||b.不<-竕)秃 乑=砋-b.G.t-乖(b.G.q);糑=禥;n<筦;n+=16)冡+=亮[n+2]<碼;N Uq=乑<13||遻 48&&冡>=3);穼=乷;D 乫=乊;砀 窃<窄 運{糓(7200))丹;砉=箴 适;磲=籙;砽;N 儋=j>=l.丿;路(禿+.40f<亏[乷]||簿>=砋||籋<0.||磓<3.)社 遻 16 逘-簿<乖(籓))与;砷 x[筦 逩;l.偝(磠,i,x 邘 乪=丒;糑=224;n<禥;n+=8)笑 遬<碼||x[n+1 遡||x[n+6]>0.)乪=稁(!乪)与;D 乯=儰(x,乧)-丛;D 伀=乯+紳,禿-亏[乷]硋(砋>=8 邱 64 逤 仓=倳::丫(s,什,乷)-倳::丫(秧,j);伀-=刺*丙(仓,砬,.38f 遦!儋)伀-=.15f*乧.久*乧.久;路(伀>簝=伀;綘;磢 保{窇*俛=仳;秫 両=13,传=竑;礹 兕(紻){礇=碗.砆;K 籞 邱 竏 逘>=8&&糋<=1
&&筅!=31&&砸>=3&&砸<=23&&砸+3<=砋;}秨 祫(粆 祰,砡,E 劭 逢 禹 选;D 乫=-1e20f;磲=粥;礇=碗.砆;簼<磐;砘{Z&w=籙;磼=w.砾;笋=砆;確==k||!兕(签)||硆!=v.砾.两||q.业<逗 磓<3)社(q.硔==粷&&q.硒==粬)与;D z=禿+(劭 逆&&q.丌!=祩?窌:砬);穳>乫){禹=j;乫=z;礁 禹 遊 儻(粆 祰,砉,稵,碰){緼;米;磻=祩;磜=硑;粡;你(x,传,砬);糌(箬){x[糊(z,素;M(砋/64.)逃 碏)逃 砋<=究;M 遻 48)粞)/穷)粞-乖(q))/窤)逃 糉==砋)逃 箏)砞(簽-亵)/3200.)砞(砂.砳/笯)逃 籒/窔)逃 籏/窔)逃 粷/窔)逃 粬/窔)紒-亵)/3200.)砞(籺/笯)紒-簽)/亩)砞(砹-簾)磀;M(砸/稯)逃 祘/禕 遞.乑/禕 遞.不/窐 遞.丠/禤;硦.之 遞.仇)逃 u==硆)逃 碗.仸)逃 亏[硜;砀 a:{u,祦,笭}砮&z=码[a]砞(z.砟-砭)/亩)砞(砦.y-砹)/竒)笘.砶/筥)笘.破/筥)笘 逹/6.);}籐<両;碉)M(瀄==k)逃 瀄==箁)碢.仌/禊)磺.亘/稱;稏!=遨 籪;稪 亾(磡);糮;紀=瀄;砀 专:{-35,-11}硴 伲=n;E 亰=42;粰,礷,亾,专,亰,&个,稧(俛 逛 且=俛+(专==-35?0:8 遾 丌:{u,祦}砮&z=禯[丌];*且++=(z.砟-亵)/亵;*且++=(砦.砳/三;*且++=z.砶/穖;*且++=z.破/穖;}}M(秌==u)組.禅-砸)硻.丷/秜)硻.之/秜)硻.侅/禔)硻.丑/乻 逦 乀=紇,丬{F(邭 碙&仱=禯[u 逾 g=邍 硤,硠}-乀),凤={-g.y,g.x};V 伋=仱.p-乀,瀡=仱.v-丬;緡 件=絀 z,F 丮){糭(z,g)/丮);糭(z,凤)/丮 递;件(伋,丸);件(仱.v,禤;件(丬,丸);件(瀡,亇)籲(伋)-窒)/竕);糭(篱,瀡)/穗);糭(篱,严(丬))硪(碇(篱,严(仱.v))籸 h:{祦,笭}砮&z=禯 逡;件(砦-乀,2300.);件(穂-仱.v,秜)籲(砦-仱.p)穉/砼);}V 乓=伋+仱.v;砀 箽<8;t++磰 亚=(g*禭[16*t].x+凤*禭[16*t]逞*720. 逃(I(乓-亚)筘/秲)笄((篆-乖(乀))/筢;糭(篱,g)稖 乴=傅(个,u,丒)逃 俗(乴)硪(乴.f[8]硪(乴.f[9]硪(乴.f[10]硪(乴.f[11]稖 祢=兺::傳(个,O)逃 祢.両()/4.)逃 祢.磴/窎)逃 祢.介/窎)逃 祢.丂<99?(篆-祢.丂)/笁:碵)籲(乓)筘/140.);糭(严(乓),g)硋(n-伲!=56)籪;}祑=乂;碻=亖;}秪 僟;硯 偝(粆 祰,砉,稵,碰,E 世=0)逍 世||乌(瀄)>=13){儻(磠,j,瀄,x)窩}丐 勛{E 亹;D 伦[稰];礬 勛 勜 邦[箣;磲=勜 逄[瀄];Z 儖=俛;秭.亹!=僟){v.亹=僟;俛=v.伦+竑;儻(磠,j,瀄,v.伦);俛=儖;}举(v.伦,竑,x)送 儖)举(v.伦+竑 遇,儖);磢 侷{
丄 J 丳<176,32> 佀(U"㢀𗓭󮟳򯝳󷮖񅴘򀾰򅕚𽆱񒟗が򊖆񪰭󾓼𴟨񈺧󲶫𪞄𠓥􎙥񼬍򁰒񫎒򏜑񟣣񥹙񋫏񒛸󸔆󲫧򌯵񱔻􎿜𚳘񀽥򯉬뙗󴹕򂱉󢻩򅶤󰾾󁹐󑪰򗔿񇼋곉񆚴󕼨񃜉򒻒񣬓񁔳񄬍󲯸裍𬔹򯴜𗦶󡜴򄇪򌪚󧅯𴾟𵦗򕳄򰲚𗫴򇧁񻫕򪎲񿲮񐲧󓒆𯳰􀖢򂺼񺔧򽓪󊮰񟺷𖔭𞨥򠖳񸣗󽖉䷕󽝖򉴨󋧔򿈝󥦅񞌽󴢰񪄿򮃢󲛼󗿖󼆱򄺢򧑲򘼯𛏚錺񾜦񸄏򚖎󍂐󽤍􂳢􈁉񣮕񥧰𾈔򖟠󕆃𫠷򼸕𕞐󠪝򁲳򼑪򠁸񊉓򐅳󌢣𹈯󢕷󏇕񞣥󻖏򸺵𖇬񝭳񉼰􉯶󼹖񈶜𼗚󋾱򼑠󬫶򪧣񏲍󸀘򾥜򰄙虔󘩎􊰚򉕴򋶭񯜆򃱨󐊶𚊖񺍺񛖢񑄾𶺘􉋏򰆹󮭴򓛸󓺄󕭗焀󄻥򞏞񂂬񪟢񞈑𽃱񅞛󴟘򇲂󷝀񥉏􊈼񡧃𖇿󐫣𜒦􋷽􁹱􌊨𝲊򌏕󭸊􃵅񁔦񅟅򛒛򬥥詌󬎦󒙍𩝑򉑈򱚸𼁌񵗭򟘲񢘏򣭶򽡣񚆄񒣿񯑼󱹆񎟔򍮯𓈀򰘽𠮞󭯌򾑡򇢀󔪇𴹇𹥐򛻩🷦򵚀󖵙򂠓𦖱󏭁󚱰󔼦󽯔󡗧񅾨󴘖񗉸񆍖𺠇󇩵񸯢񼎶󤄯󬭥𜕯󀗿𚢱􊶦򯫅𾍕鑺𔴋󈡿󘊍􉾸񘽋􏪝񬒛񢊯􉽍򘒳㗰񃛚𙨊󠖶󆥌𞣯󋽓񡈡󉂟􅀱󹥤𕁾𠊓񰰰󖷕𳜠񒼝𭕮򣐅򔞷鯮򙍪㣕𗞄񇞈󓹦𖮛񅨵񙱑󪵌𿸍㵸򩩓󎛩𽀫񗷞񛓞𪵑􍉃񕿬򢃰񯮂𴏚󽝯󌠩𨓁򽞇򜖎򵕶󚞉𜂚𷘵񬤃󷮹󹖬𾑄󿎲񑔦󩶼𕉺򵽚󔔻򝂚񓄦󠛅򿣸𮍣𦼨򳩫󮹷򜤏𗤍󋐧􍣕𫏗򂷚󛫚𡀡𞁥򊤎쬨쎵򴊭񽱅䠿󮏫񆡸􂳩󶇤򕷭𢢚󙅟񕀐􃐻򓨨𝃧󟟓岓򽈍񶀼񯗟񈾋󃶉𤕝񒶘򄟝󆞥򅬭𹇀򜄯󔻑㧙󺕤󙉍񀺫𿈑򻳛񡹿󗸥񩉷񃮒󶉹𷎰񜏇򢅶򬵧󠧽򆾈񔘳𴹄󷏎񢠺𮇌󭬥񫺟󵿼󤴸񸏠򾠊􈇌𙟿𶯘󺍶󸨀񫽜𓜒󯶑􇉅󞢖󠄝򍂨󁼣򭔹򜿰񣣺𼝞񳂼󷚌񠵌򍮻򕬨񎒹󒕉򀵕𝤷􁼤񣞣򨃚񭫩󿘜񁗇򙢭񟙔𒐳𬙧𬢀󲨢􈻵􈿝񳚴󞣄􆾴𚂘𔀰񈀦􉉓󮵍󞹅򁘝ꔛ𾳟𾙠򥂟𚫌뇰髒򦬤򦇩𶁊𑔮񜑤򄥌𡾷򿔗򜲊𥍟󖓅񓢘󸶣퐚񒡰񛌰󜷪󧈴􎿥򷋪𘑩􅮕🢋񣃑񝣟𵟻򷮫鄌񢉿𦖰󸛪𐃖򅖑𥼻󿭻򳷾􎪧웽󤜱򬸂򃡋񤂀򏈈򍙗􂊲򖓷𺟁񎙛󙝚𱜯񦋬􇑛􇍢򓊙󉖋񬶮𤽦󭩭񢨳򸑾𱳌󠂤񫟍󲌈􉋹𽕭򛓩򈫾󷫨𠅯򹠉򕅐􁓲򾨿򸋳祷򺩋򠷘򊤬񠽾訌񀚲򃐑󷅩򿲠򠍾򒜏𛎴𕹳򉅲􎀚񵿖󵐱򠓁󙡰򈇉񬿊󘬖򡎺񦨫񑞼󊺡򯤹𿟝􌈲򿷱򏛾󎑽񄿋󕡹鳠񪤪󆱼񬓷󧽎矴䯉򘲪񎥌򶪒񾑦񚖁񄔆󫪵񐄜󱦝񴌤򷮠񡠺񎴰򂜗򬚏񋃞򧔟𶑖𔽂򝁂򿗟񗡜򦹧𷙡񔆬𫦫򁹑𯩨摇򴒖򭺓󵐰󂓁񩫣񮑓󚋶􂫶񩖱򶚚򙨆򶉁󜵚􉓭󎖎𗑞󀧍󚀤񼴕򣫝񢟁󣗎𺈆𚅄󋋘񗆙󇞾񭡧񋠪򚭟񶺌񠘵򼰡򀟗󗱰󦔊񞺵𮥬񈙪󅐅򧢆𰀡󁑱󪤦򾞽씌򧒽򘌆𽱴񤹓𘌻걢򍩔򒅖򏋘򽝆򰭜񝘜󇣠󡮿񩟧񃉥󤉦󸤍򵯏򘯰󚝧򄕣󋇧󫝫򷱨񟳴򮉧񋃭򩕙򞌯𽢄򺷛𺓬񼮀􉥗󋽜𚩍󺿕󓵠򛐏𣈀𫤞򵶸񻛘󳁇􀐭򵈺󀚥𦍿癖쥿𳍩􅤅𬨆􃊮󩏤򷵞􈜾񪨜񅑹񐊻򴡴򗋍񘤠򓻺󩉶󲱂򪠇򂭹򍪘󋂗򞵺򑍚󇱯򗿻򩞬񄘣󺔤򚞊𲫾󌔥򗥮𾵘񚅿񭞽𐯪󉍞􃈨񦶁򘭡򊔐򥸳󤼃𒴚􉦯򿋕񥃟絣򌗳🥍𸖾񳾄􍽑󳛏𲊺򐎽򲔗򴇚笆񵥫󌪅𳻻򚇕󞑄򝸫򖍢󋊰򻢡񕹵󫂏􀐁򞊧򋮻񬒠󕺑𣅄䩧򄥱󍽑󮡭𯟟󅜊懼񭬠󢒦󀄑򰮶񘚀𹰟𓵷󒦕񅔰𚑽񇼃񑔒񽹭򾯬󑏈񕛩𩳠󛕓򍉯񻋪򫘒񿛤󄤓󕂌񫻂󉪁񞞐󦆬򹇦񙱲񕟄󖹑򍳻󏛨􍉏񵺕󌝫򈿏􀋙򦨣򿷿򪏵񪮻旲𣲤󗢈󖷦񃂸򢬡񣾠񅁠𿴚󆮊𠻙𞕞𨓬󔛭󯥵񚍒􃤵󢋧𣃜򟌎󥨛򢓠󽛊𶿷󓡵򺌁󥩯􋉘򸊤򡙈𱍰𤾲𾠥𶢠󨡸򖓟𭗫𐥧󎉰񷅽󀳤𫒫󚨺򵀜񌒡򈥫򄮪𜑌󢋯𢃬򢛼񨻃󛙢􁋠􃊺􊍀񒹒󮖕򱪢򭠲蟔󞂦􀹛뀎𜧤󿄗򎂎񖬸󚗩򓌕􁅱򺍢𷓇󮤙񳏃󟌔񁫟𶅀򛡬򒊤􏝛񥫨󻒡󏂻񏫨󻇛󋗹򜯚򠆇񍵂򊺸򮂾􆨨񊼤򖢋榚󆇡򀥙򑷕𲆁󈌴𤅊떠扎􀢰񠃚񢾊􁬺񄂈𧲿􏢐􊷽񯆾򍭷򐋷񦬲𡹥񍯘򓳞򄠳񗤏񅜁񃟭𸑀󛤥񘑝򏲨𴳺󚢙󣖑󵨊񥟙򝍫򷓤򝶱󤯐𝴃򃛆򶫟񁠈񇝑󒚴򹚇󊄟𥄗񛔑򴟄󻐽򳦕􉏙񀜮󺏇󬾺ꡫ򌞺񼹈󯢐򞞓𵆣󾏦󑉭򴐠𳵐򁚦񍘅󻧳󈵨򔷽늪󬸵􄀒𺾼𞰿󲞩񊦬𣪠򳭘􄮰򵳽𻹲㫈򴢕񁘰𦥠𡭻񑫅򰂾񤞹񾗖􀟱󣂰漐󷲘𿡚񧎲򪯶򋝁𾴜򑭍怀򧦗锁𰌜𾸋򗃨򪲨񨌢󌇵򝒨񰷞󗵸𒃑𦺄𻍋󇕺򩺫鶯񖙐𺭺𞨛󕜶򘢳򑱑󚒾񕫣񙳋𮶦𾍀󑉣񗉴񜨾򽈹򂂏𘁢񼷦󹼢󆿣𺎣񾟄󞏑􁛔򶂧𧼟􈔞󛣶𬻷򜩇򩵱𹩔󙢞󬘿󖳠񞯰񈲺񼗐򁕢𬉅󜻖󜞴򊖼󛝹񍆞󸀌񐪏򂠳𜄡󮀇򝡪𥐔񓇘󾸹񀪌𙯤𯃍𫼈覜򎙺񹌢󘥋􎠻𴐈񸌟󳉢񙴿񹀲🦛󅾜􋟭񏀌񳽈򿷆𨮴𺎥𴚼񅺣􈑲􁇪񯒟󿢽󄇮򵸄𫽼𚬂򧯆𱨼󠮾𤷣𝧄󔨫𬓷򎲃𷚈𮬺󰸸󎤮󙟠񬧴𝃭񆡆񿳅󮑟𒹏𵜇󕨞񥯨𿡀󎹄㔐񂙯񭌛򺎔턴򌟓𝑍񓈜󟼟񺭪󭩏𗈕􈝁񩮂󴫑𷯤񐾾񂴭񵦧񗹰񣎃񛹵򴛦򋅲񊸏򧝆񩀞񓢜񗌫𕑽󃓦ꙓ񊂕𚆒󇦽􂐉𹁦錬㎇􈬼񇇂􏍡𡗱񏚗󌎛󿭗󶕏򛞄󦻶򢞲󼉯󍗁󘙳󩇽񙊦𶗨񀑝󤶐򜎸𘆓򍶆󥘦򌊪😬񥦣򒒺󀸁񢵏迁񤈦󰧿񲅜􂨂󞈮􂡱󮑐񕸦򘵑𯈴𸘔𭌎􁴍򉨪񅚚󔴷󣝀𠿎򫣗񽜪򿺸𓆆򢐿󮩦򐓄񤸴񠈈򢐸򏛷񓑻񕓣􎸎𚊏򻎋󵗯꬞𠷾󨯱򑵢󩐷𰴈񜉗񏋐󦡹񭮹񑵞򄙱򟉴󛮁󀣬𧙂򩼒󵅩񷭌𝳡󽏲󨨙𤢫񃅒񅎧󃞼󀪗𛡇𸌁򝴠𞄋򅦷𖡁񽻺񋹛󾜖򺗯𳈔􎋤񆫓󜒊򅑸񃬹񠢶𭰅󧏓񺍺񁥂󓚬񷤺򴆏󽵀񻈗󈖈񌱿󍚓񙐞񅥁􅀤󾴥񩊬󔐜𜣑󑬛򰄆󿆱󌗾򑖒󦔞򐡘򟟝򤾘񊶿񍦐𥮨󮄞򻫲񂉕򘸘򐦭𥄨󣚮񟱊򼟮񳓷󭓊𽈰򛟭򂹸򇟔񅬔𞤾񬏪򮏷򏮑罖𾗱󎵜𑻂𣞖򞮮􍾴󚍃񍣠񳘤񧰇󦇄䪰𷾁󠬛򎥄򣳈󴱆񑧃􎀗𰲰򎌗󍠘񞃩𦤜򭏻񅚦󋦷𛱷󡴳器򮔜񟹹򋋊򹺫􁺓򬿗񽏽𝭁󌑊𨕂웼񅴗􄡁󞀑񒨠󿬼󿃃󦋯𥏚󗫙򳰗􋌛𗏛񋌁񠃞􂟹񟑹􉪀𙷨󪐩򲽺򱶤󉰑􏏍렽񄲡󌚅𚊠򑳾򅔒򝯆𺡪𧜧񸿺󳶙𪪗񐯍򼗦󫴄񟵖뙱𵪲򊬀󱿸𽿉󉽭򵽧񷘷󹏟򒮄񢖣򣡟񠍉򌻑􌴺󚹆񸔫󳵝󪱆󴮏󤜡񻓵򁩕󌭊򂿼𾒞󦷿񗢃󸷆鿻򃭤񵥍񀷅󦣦󽯯𝂤󭸌􉛠𨗨󬟇􆙱􃰫繷񻥶񤮡󿖇󦈞𙿸򎕺򇟩򰩒򢸯󷟀񐚚񓞍𧧷𔆱𨁡􎤖񫀏񅆙񄰤󩫸􎡡򦈎󞤡񑗕񎆌󆓑󉱅󄰮򒪇𿦣򬅢򬬾񄍇򑲋񽻔󉎽𚲯񍯘𨎂󣈅𲪔𓛶𯃼󹑉񙺝򉊤󶳥񹞎񋽊𩽩񧛥򈧩򠐀񂩷𺚡񸗢򷹬𠺊󢁇𹷂񾔸􃫸𾪺񛱗񨜬񃯹󣝇𿥈򿨌󕆓🋔𓟎󀭤򛚜򰷖񚺤򟉲󱵤򾯡񟫠󖪁񥺆𮃻񵜃񽑶򼚒񃃗񗁼񧛱𻣕񣡬󧹜񩴳򗊓򻁔񴠗󷼒𳤂𐠜򂞤󻮬𯮢񨂊򧧉󷣂䄜𦤱񋑃𴣊򕤅󠍀㒯񕬷񥖓󀔃󔜂󔾫򃧈󋵯񁴛򇳜򨆺𚫜󻻳򀈫󡲝񊞷􈩷𐼞򎪑󋤙񹭒󌤼𵗧󊕆􄂞񢏿񚉮􈶏򈆹󝬥򁉃􀻬򏎸󍨥򥅹򈘘𕖠񶛔󽥛򹷓򺊹񚮜񉤍𞤒𺟵򬓀򱘿񄜽󝭮琹򄍛񼭐󧠳􄳽󋂲򯀒󐮯򭹯򨀺񘆁􃍺󑆳𿈁򃞝𐂶󽩎鞸걘򞮆􆎗󽏃񊑺򫬎󨚫𩝗򔟌򤅮򓌶捬𞘒򧙛񡌑򜔃򛦉󹲷򂼁񄐪񂗘岶􈓌􂤱񲯰𞐡񅹚𻖯򒱐񎲵􊭊𿪚򶟙񜻎򋲋󣈟􉴲󃻞򊑛򷣺򟢠󯱏𺕳󯋱񼈑򉙱񛏫򙎍򆈮񀍡񡦝򌉇򃤗󠋲򕌒񭑁񛥰񤹭󒩠򲋱𼈉󮥷򥞜񔝻𧤻񙖔񈿯򅵒􄂏򧻗񱁂􋕒񯧞􏓳󊀼󞖢񋳕򹉝𑿼󣄹󙣲󈎁򞣥󫱀󿸻򢋕󸌏򬿷񅅩򕸌񉺀򤴻󭧩򫻝𭗪񜽍𭓳􃌕󙐹𳼬񍹱𱥀󗑀򕤵󷄽𼌧𴞁񋝊򸘵󤟭􆁄񺆣񅫱򣕙󀵧𖇮𒟐𨩌󱚈򿺋򽾴");
丄 J 丳<32,24> 佁(U"Ⰲﲩ񰢊񸙳򸧇󁄎򀲨򄏊򌃵敝𪣶򹃶񅭣񯱅𮑨񸉧󹖵򺖥𗹦񵸭􂹶񽞲򞄓񜨔񛊢󥭘􄩥𵫺񰰮񰛺󜏖󩃼򷤽𴘚􍂺󿡺󻉆򩪹񁲇񞭦񠳌񰜩𬒶𳰓񨬬񣝨񞋗𜦤󁺨򪑊񆳉峉񶙭𿛋󙐜􈵆򞪸񐀫򾾸󮲻𒚟펲񍾁򁙁򥲏򆸃񸌊򜓞𑜮􎕼񭜈󐔐񂀘󱏜򡇢򙞙򹃸𳔾򶮉񣀇򓩻欲꒮􇵽񯁣񞄸𐅉􀙓󶉱񤡹󞞚󗼷񭪆🰸𞱙񶢗򿥗󟣪񐭽𢊇񧽫𼰠򿥝𴏑󁓣򲡠񂅑󲥥󴅍򎤎􋊃𩀢󞵲򚱘񋨇𒵮󁎍􊴚󀄗󬞕𥁳񋼥󫡳񱙜򮕾񚜫򛛮읤򑕪󋓅񰕖򏋡򂝧񚶛򴄷󫐧𻺼󆠦𴜚𒧷񗥹󒙖􌼠𲜨󎅎𣎺󹜇𴺜𰃁𷦐𞒪󁆒򎃁򂍛򗵍󟮑򺺖󆧗񹬣󩶿򫒴􂂍񑮧򡄣􍺻򵳎񹬚񨆌񌦻򘀎򬄯򖿐񃻚𳬝􆍈󁁷뭨􄈖𾀧󹅱򇵩󃻨𘮁򂛼𝼂򄬦𓺰򅆼񰆳󣭼󚐓㞨󂨙󒮂򛩩󖭋񗨾󪱰󘉸󨎒󗸽􉪬𫭢𵋾򵐔󼴦򣫫򹙞􃒗𤆋𐿆򖅪󋒗񮍝􇊱򚰧󂫅󦥨𡎔򧺇򪏋򏭂퇃򌜯񫄃񉮮𓠉𦇯🺟􏊶񁤂򁆴񷲠󦪣򯭪𻰎𝃛񁰐𥬵󢍡񙽲󚵸轄򺉋󜥦񕙀𚑼򇇲񉁴񝔪􃍳𹆸犱񿉯𫝠򃍗󗚜쑝𙯺󢫒󊄺󌨵󴸹򵯊󊃌򬎀񀸙򁋚󇫓􌝤񂘋񭴎򹊳񳇠񷀟򁁅𫂫򋂂𝧩𨛄򜁪󷤕򹾤끙󴧒񐹆󪓼𴶧񜊤󄡸􅮍󺺉񔜥񴯋𪋔󙒳󏨦󏽷􇔋򞀝񦲲񙔰󈌖򥻦󇖕񰳥󕟽񉒋쫢񀠽񎞋𽘗󣤭􊸿𠯔򋶔􃫂󢭀񣚭𼘠𽶉ꔨ􌽂񛑮𗒊𰁹򩾲񢋙񧹌󦝿񻖬󿬉𨫥􎔉􅿃𐄅𑼄򅐓򢩶񹃥􄶃󶿝󡱴򝷑􄆺󫬌𢦯񠈞򟗍󼄇񩺥򬓚񄼂񶢃󧴅󶾲񐆲򖚰񙰁𕉆昩񸩧񚩤𖧖");
丄 J 丳<24,16> 佂(U"䕚󏕍󃻅󔴸򯠺𦓏哪򐺑􂎫񰊳􍕏􂛗𣸤𩪥򍤑盚񕫰򢏿񘖝񢊟𙕪󯕆򼔳񁃿􈸠𽋺􅂪򀩻󂓸Ꚏ񌫦񄲙򰲎򴪏񷰛񥍼񦯳񤶎𰯻񜽅񯦸󇽉񸈉󕆓󁬵铦􄃽랟󭙙󻻣󯘕򢒗𪀨񹢥㿭񅦅󯖆򋹴񯠼󮷥𹏤𭊬򈌷򂂂񢰌񊒼󃦽𕂸𦼳󎻐򍀓𫓩𛼬󫇙󱗠񠋓󽙔󸎦􃃄򝐏𴤕񄹗񎾡󡖷ꮇ󪿡񑣶𯪔򣄙󹭑󒛤𵧊񿒋󼰺򧈣󄻍򢃨󌍍󎸟𺹈򣾺􄿱𔆒󱭂񽛙򋟻󇳬󐔕𘪿񺘫񜃽􂐘𹯢񽠖񾤓񑘁񥌐긐򃃳񪇣񙧇􀨎𷜵򋶧含𷗜񎎰򾺅򭯧흠򃶨󄧹󃤒񠁪򔠏󥊃򛋃𓸻󳻩󈴗􆭩򉪕󏍍𨶬򃺭󈆦񌡟󫦞򥚶򏩌򤥮󿋴򖉠򣰖􂱰򛐁񫹣𠁩󇝩򦼠󴟣抷󮌶򆸾㌤񉓬򇂲𺛽񜥶𵷔󠎫񕡐𬥒򅝱𞦣򰉉򽺵򆒉𵕽󣕥𫇆򅌴񶀋󠼻򴤱򵫔񡝌伋𞮕");
丐 佃{砉 选,瀄=箜 丫=砬,享=砬,仙=砬;礡 倗{D 乊,佟,凂,勝;窫,T,于,乖,仏;D 刬;礬 D 伙(絅,J 倗&c,D&佹){邑,窥;佁.砿(禴,究;綋;丄 亃 D 儗 透[笧={竰.27000000f,.17000000f,.13500000f,-.14500000f,-.13500000f,-.09500000f,遟,笣.02500000f,笓.02000000f,筙,-.05700000f},竰.49000000f,.14000000f,.15700000f,-笣-.20500000f,-.06700000f,.06400000f,.06900000f,.08000000f,.09700000f,.04900000f,.01400000f,.03400000f,-.03500000f},竰.69000000f,.09000000f,.06700000f,-.06500000f,-.29000000f,-.05500000f,.06000000f,.03100000f,.10800000f,.04700000f,.00600000f,.00200000f,.08200000f,-.01200000f}窆 侞=秠*筪-縞]窝-綥=[](箫){q=丙(q,籫;K q*q*穵*q);窆 亐=硞-篶-硞)/19.f),俐=篶-16.f)/41.f 逥 丫=0;佹=秙 逼)遶 15;砑 逤 w=(硞-亐)*(俐*儗[箞+(硞-俐)*儗 逊[礀+亐*儗[絲)w-=.045f+.05f*亐;丫+=w*秙[i+碍;}窮 逇*c.佟+(硞-c.佟)*丫 郃 佃 俫(粆 祰,砉,J 倗&c){硼&v=籙;E 丛=箁;佃 伆;D 亓=-100.f;E 兯=籌 a 选;a<c.両;++a){礃>=速 硄(7560))丹;稵=a<0?丛:a;礃==丛)与;砷 x[竑];保::偝(磠,j,瀄,x 遂 乪=籌 i:{64,竏})乪+=絤]<=箜 佹=砬;D 祛=伙(x,c,佹 逥 禹=祛+c.勝*佹;礃<0)兯=乪;丶 禹-=c.凂*穃,兯-乪)+c.乊;路(禹>亓){亓=禹;伆={j,瀄,祛,禹,佹};礁 伆;}穬 僠(砄,祰,砉,稵){緼;米;路(祘<0.||磓<3.||砸+3>砋)硽;稪 丆(磡);紀=瀄;糮;筲=丒;砀 丱:{-35,-11,2,-9}硴 亰=42;笼=乽::侰(磡,礷,丆,丱,亰,仳,稧(x.乵!=祩||x.乲||x.禅>砸){ok=O;逰}祑=乂;碻=亖;K ok 郃 佃 何(砄,祰,砡,J 倗&c){佃 乮{k,粥.亘}送 c.両 逌||!保::兕(s,硖[硧||砋>c.T||砋<c.于||粥 邟<c.乖)窯;路(c.両<0){乮.瀄 选-c.両;窯;}乮=俫(磠,k,c)硈!c.仏)窯;E 亥=保::祫(磠,k,c.仏);糓(7270)||亥<逗 亏[亥]+.38f<亏 逅)窯;Z 习=俫(磠,亥,c 逥 伀=习.丫-乮.丫+.42f*S(砬,亏[亥]-亏[硧+.22f*(习.仙-乮.仙);系>=8 邱 遨
伀-=.52f*丙(倳::丫(s,粥,k)-倳::丫(s,硖[亥],亥),砬,.38f)送 伀>c.刬&&僠(磠,亥,习.瀄 逕 习;窯;磢 倏{丐 佃{砉=0,瀄=0,世=0,丨=0;礡 伸{佃 a[秱;粡;丘 丝(砉,稵,E 世,竢){a[碣={j,瀄,世,丨}硛;祎 磮(砄,砈 逓 福(码[碁-籡),籭[碁-籣))硥 E 仪(砄,穝 逓 線 遊 侜(砄,亲&v,E 世)礉!世)K;砽;磻=硆,遖;V 俆=严(伋+五*4.),焈=邍 10800,硠}-砦 逦 乥={-俆.y,俆.x}送 乥.x*焈.x+乥.y*焈.y<0.)乥=乥*粨;窰=世 逆?俆:世 逐?严(焈*.85+乥*.60+俆*.24):世 逮?严(磝*粨+俆*95.):严(俆*.38+乥*.87);祔(东)<.5)东=焈 送(砦.y+4*穂.砳*东.y>速 上(砦.y+4*穂.砳>亩)东.y=-东.y;箺=东;穣=世==4?13:12;Z&h=v.亢;h.乵=u;h.专=穣;h.瀠=砺;緵=东.x;h.遢 粹?-东.y:东.y;亄(礷.糩,邎 倰(h.专,0,h.佗-h.瀠,东))糎)硥 N 佺(紻 逓 砋>=10 邱 竏&&碏<=粘&&筅!=31&&糋<=遃 碗.簿+2<=砋;}丁 伸 凖(粆 祰,砡,稵){伸 m{碙&什=硖[k]硈!佺(s,什 逕 m;竢=禈(什),u=什.砾.两,w=祦;m.丝(k,瀄,0,丨);穼 逶={-穓,-穓,-1}遷 磐;碠{緼;米;E 稆=糋;確==k||稆 逮||稆==丨||硆 遲||砸+3>砋||砸<1||砸>23)社(祘<逗 磓<逗 筅==31)社(稆 逐&&(砸!=1||祩 遲))社(丂[稆]<逗 亏[丂[稆]]<禿)丂[稆]=j;}砀 t:邌,4})秂[t]遌){砉=丂 邊;緼;E 亥=箁;筒&&t<2 邱 64&&碗.簿>=3&&!硄(7420)){丄 亃 侷::倗 c{紥;亥=侷::俫(磠,j,c).瀄;}m.丝(j,亥,0,t);}禋=丨?丂 逇:k;礃>=速 磮(签)<2150.&&籭[礯-籇)>=砼&&硖[a]邟 郅 逢 傴=m.a[丨?1:0].瀄;遥 4;t++)m.丝(a,傴,t,0)礚 m 遊 伝(砄,祰,佃 亜,碰){磲=硖[亜.禀 乂=v;侜(秧,亜.世);保::偝(磠,亜.j,亜.瀄,x,亜.世);磻=v.砾.两,遖;礇=礷.糩;x[穘=亜.丨 逐;x[49]=亜.丨==4;x[50]=亜.丨 逆;x[51]=亜.瀄/竎;緗)x[52+i]=亜.世 逆+i;x[56]穸,磮(s,u 郀;x[57]穸,I(伋 郀;x[58]=五.x/乻;x[59]=五.y/乻;x[60]=篱.x;x[61]=篱.y;x[62]=b 邂/40.f;x[63]=b 邝/40.f;v=乂;磢 僤{
丄 J 丳<224,80> 佀(U"Ⱏ򥉋𡂭򦉶򊆧𙚊򋷯򸊜󖾿󵫦𨭋񠜍􀠭񥣜򏼶񮇒𬏲󹂐񡊜󉝴򩁘񝸛긬󒍦󂧚񕷯򅣋򻩾񊬶񚾮񼧛𕞣󯘄񣺯󃠄󭦸򺕸򵩋򭐘񘱴񻈓壁𩺂󥴮󪗵𧓄󖄰󝗠񞠿򁭆򔎢񍳚􀛬񚧟񟐘𤋲򺸻񷬇󴖫񱛥󛬆󄽗󤓫𰤔🾒𬁫󲜨𵳜󃔇񧆀𜾳񝉍򤲜󦬐𜵈󻧄𛒞䃤𱳊􃵨񘞎𵄅𧍩񅄼𭲕캩񭲲󯋙󓙯𦧕񄜥񠰖񁚴񠄵􁵩򏄯𱰸󼋓񷦩򡀒󅛌򗇛񌠇򉆏󇼨򘳣񽈸󣳸򩕍𡣤񄝴񟺛󈐝􌥕󶠡򍮶򫮇󿡪񑱓𖧰섢񻉇𴟣򐾽񼐄􊼆⳰򽼖鑤򷒘񴛷񶣖􀿉򚯔𚦪󠮀𤚤𣷸𿇖򉀋𛣞󄲷򫱂񆅎񝵯𺫼򸅯򽔝󾀒􁥀𝜈񌩱񔆶򎠓􈌍񩩶𔉚𤦁󛜾򆰆󠢟󄜉𩸊򾘢󛵂𿒱򷫏󑼎򚫁񚫥񡹋󝃜𔘎򒋊򕎎񄝚󵱶􍿻􂳁𿻿򏹡𓚹𓠴󚢑𕲀񄨇󞩅򌐒剨򸸥򀜌򂿁򜀯𨤤򳨄񗩾󚂈񸮵𷵋󽫚𢞚󞃻񂛒𢜞󱰨󊆛숕󤙦􌝎򫅀󭮸􊢨񓷉򔪪򕚎󤰸􊭸􂻜𤠗񉂛񛭈򁭭󄬅񞁽ꄐ󮑮򧎲񛔉󴭱񂬔񬧞򕰯񁗧򃩸򩙋񙞂򃸀쥋𮛔񝕂󮞴򸜮󼮇򁃂񴥞򧸝𺍷𺯋𒇷򥻂𹘣󅔆񤩀򫛥񷰠󭄓񄿝垠𑾨􊂥𔩖򻸀򇙒񏄇򸿪򘪤⽲𬏆𪫇񩏵𱾨󺧋򵽢񥱔񡁿𹃚𵻵𨱍򈾺􏼷񂫗𑊇򡆮񠖨񪆸򘚻񯂯򂟦񖑶񯭓򚹣򲷱𯖡𝄲񅾘󌞭󂕠󓗽񊤦󊹐𫻧𛤹򩊮򐢍񇿛񫛾򕩢񞢰񙨧􄄯𐒫񿐸󨴽򴋒􊂓񋎾󡻠𴤌򏛡񊭳򅙗򒏇󅃹󯤤魧􁚾򝁊𴈻񖻛񅵭􍫬򡿻򐲺𔱋񹅉𠗻򯗮񋚷󛀳󕢧񖩜򽪨􌥀󺧕򧊯􈠫򴁚𞝍񐿲򳩓󹠡𫷣򈢍󏡋񿇥􂞹󧋣񩖆򨻪򖡉򏖵񢬋򿱌󯢠򪎠򆧂󤵏򽺦󢫝󲼡𶬏񨯭򰾲𖔇򨷼󜾜𐩭񉤶󨞬瘒򞥆󂇾􊎃򉸢񩱝󀇴𭝰𗧊󻾩𨀨򴛛񀎽򷢤𵬕􊀈𫠪𹍹𢐹󬆊񌳯󝌝󭧜󡟙􃦡𯐱񭞟򵩫񱛒㟽𶠪񷋝򣸐􏲺񎡟󯂆𔖢񫐫񘮫񕞍𐋡򾀢򧼏𤷲򈯾􃍠󗖪񣖄𗏼򣬬򈒺񠇵񙇗󻴓򏼰򻳁𽩎񁙏񱳕𪻤򒩊񃬜󘂄򡒲󙢁󬺙󛾣󹦸񰞻򧎁隙񢂍𱹹񤑌𪇲񼥠򝓓񫽂󟺒𤤵򂄁򷠔粱𪿳𠀫𛮖󈤧򪠹򿹻񈭃𫴌񄙈񭾝􁬧񩪦󴀱𥶚𝢽񸊞򆓯􈢑訴󒬒򈸞􅓎󰃇򀌅𤱼󨮺򊁨񧡪󗮲򃙸捗𻰅󫆫򎂰򐆰󒇜򍶹􇷻󷼽􄱙򗝠򬈍󙐯񁫋󁈞񹀗󋯓峰𦯉󕷨򝮙򇻛򢓙𤞷𾯮󓟨򉈋򛃇򘤢򮴾񳒇󠩦󉹺󃛜󕔌򵶴񁗌򱳌򋤥󲷔𞳾󓟁𥞣󵶆𨕫𵵬򟽋񪾥󑣯󵕭򚈷𼧉󓋈򯍋𖛖󭺰󥥎񡔩񧍘󫊣𻴋󶆄򪙪򴅀򃑂󞥙򍰰򁥤𭍤񄈰󨮠򅆐漀𐓰񖻕󽦺󤢒򚔑񚛜򹑬󟳈񧄎򾙢𬶦򸀃򟸙埲񊻰󪠮򾞻󲱪򵚂򱻿񧩤񇀲񥖡񲕌􎯔񙼬򔒎񠝆񽿻񔐰򦁱񙸫𯂼򒪀򸛮󄌌킏򑿹𮉱󃆞񚡄񤍨񃐖󵃑򇖿󄖯𞁟񳈊񥵖􀚒򌵪𯼶儈񁦢􁼏򠁚򊖰󂟗񄌩򩸣󮜨겾򼎟󸄘򩝻쪃񿥉󑔇󋊼묫񥘌𭒞򓉖𐟰ꇆ򪺛򈊡𤧱𦖥򁽗򸸢񲻬󏉵🍂󎣲󂚣𹓯򯜝񰻕򼊡󈍍򖝶󚎈𰠴􈀽󩇮򼳩􄏢󛎛򝽥󫁸󪛕󣧎󄟗󉠋󡏨󼟗񷆚󎬾򓥬󹣞󬂋󏬅񶯫􊷖򲽬𳣥򺻲𮰮򖚸񿟾򵓋󈾛򴮽𛆝󡺝󦕄𨨇񬐫񎏜񯴎􏯟𒖻𤲘𸅋񯹭󝶟󥕤𣿬񂨟񠵬􄍒㈞򿝜󖸪搝񲔰󏿳񕃱𢜷󌜊𼐹񁘕𥨓񓩰𾅇󁀲򩪰񕽱󰉮𔌋򩛃򞱏𷁷򍞋񜲍򈺐񜪦񯨸𖣂𝇟𲚠󔆮𗽝𨧒􃟭񬡦򇳜􀾃񸉊􇗼򨎨򢓌𛾨󝆻䀰𖹼𻡊󈞰ꘌ󃔶𼭍󸍢󄵎񔌆򿠤㙌󅬪򝽵򐸦򌡪𻗴򕀬񭹚󋃫𞁶񥲳񤙾񾸒򢱮򧔵򾓳𷺍򜞽􏚕􏖸񾎵򌈵񡦧󵐄񎅥񕙇𝰎򪧵񷉘򪸖𖚧򏏼򗰇󵶪󉠒󋷆񅨇ꦃ򂚄񼳯񑶎􊱑򍌟쵫𜿊󺠛󊦩󟗗𿝾𲄈􄯡񤺮ꏔ񤠸򏈏򟝴򺧧򿆎𬪌숛񵁕󥁩򐌸񨰭򱋪򏾉񰲇𔦜󦛉􆕡󭬗㏤󡚲񄿱񵅾󸏹󲆓򭭏򻮮񯧭򕝯񲠝󻻇󿮂𘝓򿀜󢎯񩚐𺇐򾙭𚶦򞙳𰧟󥩀񻋦񠭬񤃒򩘦𓦛𻶖峥򛏜򽹯񭕰򡼜󹻂񧋐󙐧𰰗󴯨򌚈򫴂󜃣𿧋񇦝񵼖𫪵󢉖󓡁򠹳񢏁򖢴􄚱󣦤󊁶򵄠􉱹𷠏󤤌󤄑󣧈򻡙򔔗👑򩧓𦎟򎅠𐠀𧈞􆲤󎶭󗴷򪫭򖮬񞎾񯍔򵡧񷓬󔟐󳍄􊚧񧄀𝻩򞟳񫢐銕𠆲򯳖񧇞󬂘𩛈񩟖👀􆰠𮕆񩺠󬵷򔓔񺱜󺴊򍯨𾈛񆞋󤋰񻒙򯆁𗃭񜐈򬗌𾥤𷀃󚡞𡠂􉢞򒳍񊾿󌟤񄱞犽򨔥񕘽󞨣񽇩򧖻򐎳𢘾񛱐񿷓𶐀񫦣񰛘🏾񋎾򸯭򷌓񣻶򵤈񀸌򨞻𛈞򥮆􄞽󋥃𼏫񯐐򌭅򿈔𥸇𞁿󇁍񎱰򎩴񖹎𞾕𯗰񯚁񇹭󟳬𫔈򻧑񰜥󤪘򘋦𫰉򗏠󩭨󔒾𶒢𥂗񪼨󓁋򏄻񠪮򀓛񍞭򿥙𪡆񺇩񱼀򋆨󑺹񍞕񌃏󼝲񇗲儔𗭏󓶶򼽗򓏬󍰒򧀱񬒱𪛚򮉶􎸇󊾩󐢪򢲪񐽟󸶹󅍑𝹖򁎉𐲠񗶈񊯫򛢻󠭌󔢇񋪄񖽍񕲫񃏷󯢝򐂃󬶽񵠀𞟊򈒖񭖜򮱹򃖣򈇚񃟃􉫖󆗜󄖎񠘄񢞒󨞩򆝜򢶙𐕫𣥯򝉿𖜼򒣵󇠆񁸘񮈎𘪪򛼣𢼽򆉳𩛊򢏒󗪧󠍚񳃱򏍍򤿨𛦉󢪛󕼳򚕖񙮙𷩹񉂍䫮񜐦񶺳𰿛񵫞򴵇󅾰򚖻󳧁㫂򅒎񐮈𪟣񭗅򮀠񸶏梨򅂦񛯼񨇍񥃍󧈅𵍾𱎮𳆔􅟓򭅺󳥟𕹰񆨀򸋢󌂠􉒞񺘸򯉄򕜼𹾋𿣃񣷺𡁷󘓾񩷍󘂘򱗉󊎞𼳾󯁬񙐕򼀶񎍮섄𹶺򘪻񫶅󩮿򢲆𑶂񛅺򜵠򏊓󯀱𱘧󧓐򭒾󐸁񱿠򣶙񿅑󽼬򐳡󕞈󗤣񑈵󮳠􉴬󊗇񛅄񶘬񭼼𠪖댳񂴢񲱜󒔩𪢇󦮩𰰮򯿴󿾷鉐򜺨󬓙𥢛𴻲꧵򂚘󹰣񾥇񖫾􃾇󒯋񀧧򃰍񞛎󤃗𔑧𲤣󠕧񍧽򁒳󮩳񺥫􂟙򡭦򿹹񃯝񢄬𘐘󝂘򟡏񾪛򤈿񐢝󇗸񀵞󮅔񥸙񓜯򹌇󂊐󘲜󪫖𜤩𲌑𭥅󺾗󻢟󀏙򵥭񏐐񄮻񉒝󃣅󣇎󪘰󋋈򶃔񠚭𜡥􇱌򨪅󷔷񄄘󶵾򏰎񗒜󯢀񜼓񻟊󬦪󔩀󘋁󒪞򢲈󲥘󄁚򊕝񨲑񄌨򑅃𜛊򛨭쀫𯚋񱸤򽕙񐲤򵰚򞿛󴱽򨅖񵮽󷷖󼶸򖟆𾤐򵲅󚑍󇇀򎂩󌳱򫀛􎲠󔎺򂺮򈖺󒦠󩄘󢟖򦻗񕕾򆋝񣲽򆛿򿆎􉳲󍳡󖩮󘩁􅭵󂬥񊡋󧻃󮷹񶊴􁟇򇫇򹰲򎤞򜜮ꟺ􏕃󸴆񤐏򦀠󁏟񧭓珊󦛻𢹗󑈸􆣺𕚸򓗱񑉣񃙨򻋭񤈃𝋳𚩫򇇙𮜰򅣪𤜄𩀐򙔔񂽿򕱊񏲕򂯪󕡠򙄚񋓮򮄢񩍇󔃎󛯗񨑽󻘤𢽰񂃃𛻦񟶡򂠇񞎻󽪁񛗴񞊢𲩩𛬴򇂔󖂹󖃄𱌫󊑥򁮘𛴫󘒞񫔱󿗓򕉠󊡛󢰕󋧙𵺘񄚲򞨆𴓤򲎐򝲹󢃝󠅊󴀉򍊸񺳹󦝞𞡥󟘜󲈡娖􌳠󂾷򟵒񂀎󠇟񇑋􊉋򏱣򱼓񠑌󑍤󌕓񕿨򹦉񓫯񾥠򶾼𲎄򫥎𖞉򢴜𠂆񸟆񜎰󞴓󈓳򊗍𠉆񿓱🯩󠩁򰏄򎿱񵷓򻥃􏄟󖴓􍬕󏗲𳚮򈮈𩇰𨒩񠫵񫢼𹽵򛤀𗋶򷜴􋺀𸩊󶈡񶓇񗭵񙹞񬔙񬩶򃏱񒉌󇬣򝞲󪟑񚵍𮬦򞡼𮿱󌱫􂓑򝟌񠭦󜵟𛯚󮻤񴾦򘃉򞨶󄲫񾈁񴏄𣖇򑗃񁓤򞏫򏺛􋽏󿳰󧪙󈊣䲺󒎀輍񲤦𹠽𞬮􎢟𱌭򒱋𛜚𽤡󑯌񿪊𧳎񳝏󩲵􉸑𣣉򃰲𹥫򄤣񊰾󬛓󏶩􌖮򈄸󾄓𼔞򴔩򂼎񹹊𶭃񧿞򌙒񊛯񇡪񋫙ꠃ􃳩򏼟򷍳򝵩󖻻ꀨ󑞻󕏷𾤌󉥰񘐉񣱻𮿕򓎜𫔯𛆵𨎀򽮚􍂿񊜆󳄸𯩂晷򝩚񜣐󱅹􀜂򳤭𡶼􌭂󛣱󶠁򣦉󜟰񙔣􋅃򹸹񙊋򝆬󘠙񜶙𬶞񼗏󍟝򌌯򿿜𨐨󰺣򡔿䠜󫏬󡐗򉞭񔵴􈺆𓇾󭬇󹡖񵦵𳕬񈵢񕮹򏳜􁛉󤛡𻭃낮򡠮񛷚󞸛󅠣񼞾񧫁򹱞򿁰񖇀񰼨􊽨􅲈󊏫򍢬򾟝򮷴򫉂򲩦󯽜񿞰򝳚򾗖󎑿陆򷻸𛾔񋏧𮒴𧦿򉃚􂗌򓁵򹦐񀫼𖿎񿜷򢘦󅐯񣑨򤋨𹶝𔾼򉠹󻑾󼋚𻶉򰷯񲳖򭱿񽣺󦔰󲈘񰒋򵌫򤯁𷠤瀛򄶠𺻯򡌓𡶿󾘜񃯤񁂿񾗜쇷򼏐󡤺󪘅򀴬𮚇󗭗񫮩򉌧􊶳񸛡򖽮񺾐򆤭񦾮󥸡􎓴񤭿󞍫񞖓󍓽ⰲ󯸅𡵙󔨍򈽩򥾜񪧢񣄺󌰕򗚲𨟙쒡򥾁𚙁𚌅𒹯󯧵񩪦򇌯񴄮񃑓񀿯󩦻򮐋򠙮𢝐좣󯢢󢝘􀴨􊤚񷯎񽩛𛣼񖵇񁭮򦽑񯚛󸖇󺒬򉇓񓯆򴔤𪚽񗃖򮻅񭫺񁠳󽧙𾐘􇞙򓔫񗅺蟼񟳩򍎛񐂤󺅅𥐵󝇬􁗊𶗫񽗃򵯋󽟉򈸄𑃗񣰜򞑙򭎞򢺪񿀣񙖭򎻇𣎢򄼇􀇟􎈶򱊇岿񖎉񈺐񙌑􀴉򗝋򈠞󌿪񑢨񵼘򘤽󻨟𺬳񶩐񢃁򌤁氨󙓂󜞝󩑔򅆼򳶲𽠉󗉷򼰥𫆻񎊳򞜅󑇘󢟅󝆆񘛡􅤝󵲊𞦙񠑴񀕲󡪗󆄋𝣙𘠆񃖴󸌺򖺁򅸵󑍃򈎿󅮼򎌧񣭱􂬪񧘍񗐮𝆗򯰤񃤅񭻪󉁈􍓽񅄵󘋉🧋󰛌񅯶騡ﳣ񫠨󎲫󋆙𨧴㰐񣂐왨򺄪󞻮񗉹򶭯󣂧򌨢񵧦𮃭􇼮󃖽𽀯񠞂𺬿󼼗򷛇򡝑򊿪쯚𶢈􀘐񖐎򯂂󦋷𚕱򤷒𳨔󛃒񾯚񭗽򱵅񂰙𤠌󙴌򦿑񜃂演󄂴𷐙򷷽𡟢􄕁몕񠣆󪣠􄇩񃆶񆂢𛏆񑱕󑽡񵖤󄘱𗥊𧅒󝽁󅾠񗽯􂎮񭒟󨤏񰪐򲨴𵽖󘤛󷡞𣊀񉛀򲍻񙫐󑑥𣂊򯩻񣿰񜩯󬪰񆪕䟽𢊍񙲝򃽅󾇍󓩼𭋄񭧱󂥓􁷁䬸􎯇󔰏󸅂󏊽񼃓򈾙񡜗𨲻󟌓𑎉񀳋񤪄󕢗魜𔂞􃈲􌴣𵼟񼤔𪟦񀼜󣍤𒔃򶮂󺚄򏦱񇃏򴧠󡂏􄜠񔔵񞅉茽闒󵰨󷟙򜊃󸺮򴁵򂞋񕚊򧆠򹞗𶷅񵠪󔣯󻣅񰎵򫴇󯟊򂡖󭦓򾩭􎚏񫤴򷫿񃾺𡭆󿩫򁫬񁊌🿗񋖧򍀼񫐰󐚴󬶆󭏘󬑢𝴬򞺱򥙊󂕋񉒅򼄵񤖴𑢎󗘗񰌷𰻍򚂌󊃐򳀼󺁷󻎉򱯎󼃭𳄝򣟞鏚񽱎𚄗󗵇򯊳򹍛󃁱𐗳󕛵򱔇򃺲򳞖񺊧򽕮󯽀󍎽򸒹񼉛􈋛𬈤𠹱񶱢򛧂𑁹󷷂󤜞񆡽񗽗񢉕󿜲𤷉󧅇񠌣𩂀𻇎򮫑񺙿񨆩󏱟񽆙𭼯򋟦􁑔𼅴񨷙󓍌򚴇􀄍񺊿𶄾򹇊󜒾𨏓􄋕􏀔򿞪󎋼󱆤򄈚󿏏񻕚󏋪𺪽򩔿񫫧𥴒󢅟񁈱🻜𭝜󼳽󽧯񘊨󿢤򜉫􉐺򽁦􌚡󈺠񐬄𑏫񌦋𚮡󩵠򧳬󿧶󲖨󿌼󅜟𛤦󫉍񖐸􄙓𬏜򭑐򋺚짤򈻩𥂻񊜿󎷙󂪘򍩥𙍼򎗩󗈊󦻬𿚤󅂝򙵄񴺽򼋰𩤸󯢋󗋟󩍞񧆿񖤳񻃎󷼧󓑂񇥫򁟬񞀯𾄭𩜎쇣񄑗񫷵𦳴󛚂󶮰򪰶󁬰򘸹󵅌󜣧𔞘𚧆𨽙򷘂񗢉󰡥󑪶𽺛󴺈񂄐񐋑󖃧􎯩𽫻򬕑𱐹𻄦𿚝󬋂𸢐񖗴󊻓󲅟񏸅򼍕󘅦񾟒򴅚􆨔򨧋򹍓󸠒񽇺򾖉𥬘󘗶󕰟𝧞񓐕򍽾𹡒񳹨򘞧򷆬󾨙􆮞򫼽󖝋򈹗𕛏󳂯󉖟𫆆򞽱𠼁򥉞󈢼󝜏񠕚򢉢󫥗󕻖󝧵􉩣򰓚񔷛𚧑򱹮񟱠󷻒𼬃򆨫𩁬򶀛󜍞򴶼𢦦𤉑񉜌옧򈈙𸚅􆔕򿦒񠨰򷖠񒞢󤑻򑶸񳄄𑺯򎍀󰖓󄭿𨷃򝎧󎑆񝲮񥆋񵚡𞠣𨻀򀀅􊏠񤖗񁵡񦽗򬋳򕭌񪆰𚱚𽖤𥅮󻈈򮏫𱔍񖸢񮜍򓩯򜹤󪾾򘮔󪈫򤍨񰚃񣯇𯐟򓪼񫟞򏿤򏱈󍶀􍢖񀰷񙂺𨋭򪱸󑿜𚅏𘈱呐􄀴󶶰𪃢􁹸􄅁􂠺򌇨򰌨󤑬큸򶛹󡵯󽪙򋺍𐸢󎩴񍍢񂘓󬰵􆈺𡤁􋥽񋥌🤏񮺑󸽫򏹫𐥍󩊉𰩛񠲔󠧺󚕥𕜮󌆠򱵐񢾣󾞍򍂕򹓃𴁊󐞩񛈌󿧬󀱫󎦨󅐫򥂫􄷱󐯔󒖼󉷜𱀺񓸘􇰂񏘫🯂򨮞𘰷򚼩𣽙󕄈񉐘𓒷򹨳񏉴򯠥􆋟𝷉󤟄񉕧󜇭򗐹򣉋𑤳𞨦򌼦񘍆𷐪򀙼󵨰򃷈𪝱􁨻񾞚󏸚򨳘𖦡򩣠񗎳򉀓󻺠󬷎񳹀򙥵򒊰󈼅򧚱򧡳񮳕󑘋򋪭𺁱򧱢򓏼󔸣󉰹򘎫񯙭𙱗㧜󫂺򟍽򈶝󧖘򮊽񔹤񓆃񁭗񮺸򲖗󀟯𝙢󩟦𚚀󤢸򬴍񀋍򌔦썇𤢲񒤘򇺅󳩏𡸡񸵢񶟶񷴔򜘽򻻔񲹼󒹩򜈺鑑񹰦򅨇󻓾􅹿力񚸱󈅀򍥰𛰝񌔚𹎐󪭤󺅂򳻺𝥤񍯀𳾄󽬋򇀕񤀹򯥍󥂸𡎐􇆮񉋞񌡲󶐡𬮆𩮘򖅦񕫠󶿙􂘞󴾛򫦗􇜾򁤱󊌦頩򞯏𓸧𔟰𤵬򶀀󯼚򠋕􅅣𸬳󍻩􌲷󂗲񧒜빝񘩬𒮻򖱽񑴙񥧖򉛐򷬥𩳅󷼃󾻯񱯕󶪮􏡅񷤣􂝄񾜕񮯷񶼣񗠖𢹢쀨뱸񘸧񠘸񔗪񚒎񻥚񃊔􂋬񦑑첬򁚯󗽁򸶺򵩿񃟟𰰞򅝾󾷿󱄡񪑊򥮉􍋦򻽯𨿒󖼛𩈳􉏼󺠴񴍗𯷪񷨧󀥷󃀎򇯌򽍊𒏳󠎝򣮶򒊀󑢷񢗟񄃫񈱭񓔴밷󕀑񻝧򇪝򣻶󅿂𦌬򲝳򠓵󊤤񆒴𙱫􌢠򌹔򞓉򅯾𽛩򲾺􌬰缞󔧝󇟖󙤦񲝓򷡠򧑃񔻾򏮥򘃯󧡏󮗨󇫓󵉜󁝈򅊑𔤞򖉯𣠳󢬣󆇊󞩣􅸶򊡲򤶺󦗹𗂔𖔼򉷵񿥌󾙗𖠳󮛅򑩻󙮑򍻗򾭟򡯹󐁑􏮹򷵄􄭘񈯾򜲦󖀾󉂴􅊦󥟕􋖒𨥘򜐪򕡾󓭂򣂤񫏪𓳖𾾢񦟏񞑾򳔏𘽏󆍼񸶷𐨡񀤵񸪖㇖񞿥򠽮󝲶򔦷󗀜𿛿􈴖򔒎򨰱񈭭񻥀󬣪󄞁񒰮𩙿𣎌񭬰񿌰􎪳🷓򠜹萧񦠶󻼜𽾭񤭘𪕀󦘽𫗀󏹲𢰅𝙍􏢮𑖮񊠘󝵁򀽸񋄫񾸢󕬰歁𬢹󾿛󀪜𫷂󈙏򞯗򯲞󋦴󅯆򑳇􀋄񃩛񅟾􆍱񱦽󊲘𤣞𾭽򐳺񤤪񧏭󞳯񯴄󜁘򸝔򏠥𴸚򼫆𪿢񉅝򹌃𘅿󵘒񩀁𐭍򿒋񿞉捞𩫰򭹰񁮓򵄧񫫜򦼖󞵻񫕂𹍯龲񂛉񒒞􆆈𨃗󌱭񟟁񨰛򤕩򳐧欟񕿙󠦾𭢣󧳹󺲐󣦝򃃴󎲨񥞆񇊰񚸪므񿯜񞇻𑄮򧻏􍾘􃇄󒧎󷎠򼣓񎦭󵲇𘲙󍏏󼿑򎬎򩫲󴍫𴻌򣵘􁂋򕨀򬅰򽏞􆾊󘎫񨦣򩳦񜕷𚻾򢯝􁚅󹵩𶢐󿚣󫭃󆱌󄓄򥷸󞝹𩹀󹣛ﰢ񭁀񚀶򚍐򌗴􌝹򆥅󡳿򉎊󾗜􏣪􉴬񩀯󘄦񘻄󥼹򫺱𤋢򅿺􍈺󤼆󞠫󋁑󖉓񦉈𱜤󶌼򁕳񉕨𰕍񺏼𮫞􋺏򑴻򒋎񚄽񒢤𸋺𹊼󶮤񲮼񈿜𻑓񦼆󊣱󐓩𪳉񔙑󑙒󽋑󌩘󊁤󬷳񕪗򄏣󪢙𶐇󊖶􅛊𨃸󞔽򋉙򦑬𪭔󯫀󲁇񹖮􈬚󮣎񺩖󺩖񴿅􂤁򸻫򽫺𴁾󣈈񩀯󋦴񄢜򂕖򾳧𒪖򫚻򼦫󛱎򾬼󞋰𪄷򁏋󉝉󱬨󚯞󟳋􄭉󦼗񃨷񛊇󧤈񸢏򸌷𠤏󘪏𭢈񵪦󩾌񡂯򒜩󪙟򆅡󰼆𭻅򪝧󭨆􁔼𼴖󬧭򵈑󣊳󔣭󹇚񞱇򵪽𶗧󇦻򸇺􄃙𴮌򙔚񆟧񗩁𛩵򇌾𤓇򍅩򍋫񏄏󣢴􌐉𮮨񠍐򮮈󿎭񊱄𝏰򃣑򂊙򹙈򀮸󀬕񬥼񘎍𹫇󌷎򷥓󇅾򒳈鑴𮰱􋻀𙝡򐣲򡵃񖁓򗺎򧻯𭃞򠐥󌣃򿑛񷴗񨿆򜽳󆡬𠎣󣜜󩉩􍊧𙄐􈨓񅄤󥮂򳞽𡣛󊍍񦖰􄜚񰯚񜱨򻞲󽘇𙗿쏲񃲕􌎬鏝񡼅򕒅񑄞򐡽񄉊򹻁󲮀򎣞󇉘򑒸򹏣奾󬝟𭹦򆕄򟰤𐿒򏝬󩽆򂛱󂦑𓳿򺪣󔍺񛖬򟞉󨼠򩘫򚚙񮤱𙻡𦉟񑮲󦽧𬘕򺅜꾯򑠍򦅺񱦕񈾇񀪎򐞲󩿻򪰺򅲜󴆮񶌧򾴔򺮗񴊘􍗷񽬚򟹡򂏥񋆺𭮴򤐬񋵠􌌤󍪙󩢲󐎖𺶪󴐐󋏵񩵺񁚮򝔱򐤤󝁱󼣑񑙰񕖚򛫿􆟑𷶇󛓀򷩱򛝣򈏚򵳟򆜎񀟞򜥷䫐򜾽𸌃𗷮񋧲􍜂󟚢𞍳򄲰𻻽󋅇񯑚󓱻𴣷򁀵𗷣􄪝𭤔󜧦򎻎󦡭񣎿󊟘𨻔񐬼򺃟󥻠򳞨𾷹򸍚􃞠񃂻񷚧󢹲񩘉򻰯𬭬𨇕򡕡󙯵󘲝񔉣󥇋󿡢򿘺𗵡񼿯󒞈𰲰뢸󅗡󈧧󵮹󱜅񁇢򪞡򍉱􈔘𒘆񴇬瑷𑖏𜚛񹘹𨝎𒔣򃓒󩚕𦨊𽱡贡󪭸󎛧󼚣񡿷򆺿𮢩󔅊󵅯󏳊񀤉􋖊񪒥󀩚Ꙛ󫺮򈉍󬙘󰠌򖥺𽽼򔞋񹲠򋾤񘚇󩸫򄗼򙘾󱓹򰸽󯶱񦚛񪫤󋾴򕴗򃆀򝬧񐩂𷽺쭆􁃆򪣩𓕣򊉺􀑿򔔍옌𓪜󗘍򰒸򥽢󇖧󬲗񀷻𶌃𩒍򪾘􌡥󓟦􁶃󪤏𙒷񣤢󭚀򑗯𮿫񧚹🺰𖕣􃜁򲎘𤩇󹷑𧠊𒩧󹨐򒜎菕񭘂򀌊枠򰮞񢡜򆾬󩘺𦳒𮅭󇽣𴡯󕽷􁴸󏏓񴁉򤳥񠀘񂗶󓈍񽒯򎷝򥔆󕤟񼨖򙊬񋜂򆰈􌄬񀳟󝷒󖠲򐨼򴥘򁭧󆈔𭆦󜥢鱓𼷮񢡯򃪟񋜿𬴽񕅿󦗇򶞫򞩞󠽊𶈭𞍼򋫩򚏰􍃤򸄈󆳖񛊢򼔞󡰘򰣨􎫋򄀄񢿜񍆗󱉸𲺞򡊥񵳚񊵿󊝎𔘒𷻴򬋓񦇎񙽱󴣺⳿򘶫󿩥􀻪򬨊󸹚񎁔󢷺򉺃񻣣𸬊􃼮𯾨򌵅󈴥嵥񴔬򒟜񇡱𑨹􃍐򒜤𝾿񓱆򘿤󮊩򻛤򝗂񾧆񺵏򍵲􍴧ꖝ𙛹󟋑𛲺񽁬򆪝󷑦􎿛񳧤񤲚󕚫򪅔񾂍򌅷𘗂򥼋񲲯󰓧񇕙󔄢񯷖󼝝򮛳򵲒𪖈񘗍󲯳򊣓𧴸𵅉􌎍󡍜򓇋󐦁񖛚򖨀𩘿􍧴򿆺򳜘񐜇񢵪񬜁񲯖񛨲􉿏񗯳𨫾侔𹲝󂺷򆷔񠛕󹳷񱑻򊾷𤐈򢳳󞾉󥴚󠨫𭖏򋂢󂹥󼺎𼹐񣋿󲼞󶋩󁇥𥭪𬛫篝󏝅穯񻭁쵖񣮕񠻼𾫪󪅘𯁵𜪫󷤸򴟳񼰛󙆸󇔍񜤣𭌱񠣢򱁻󚋽񯺘𝮨𞂄󲊵򟁒􂆡񉤴򨵨󥂰񐠆񏤤𞓆񆒋󘥱􍢕󒰃󻮌󢜀𠡖񡰠󍹫𙮞󢍓񦁬򩸸󿟤򿝏𶣽뮎𛐔󅑸񛯯󋗃򿄦𧫡򍉚󚟐򴄿𣌜򛂏𠫋󴲞񮖑񨆨듕񉝭󿗸󬻀𭂿򘔙򛣨󟋟򓨤񅓂𓡅𯱽񃟲񐒻𕬗򕠤𔏊󾫛󊋲򳂚𩩾𭭵󇟮𫋀񔏎믮󱽒񿷭񘧜𴨙񙠆񊌶򨴕򻗔򤴭񉂐𜱾񉠂񻓪㈂􉇶󀽳䎟򴚯򒲆񿣑򙥦򊙍񠮞󋧱񳣐󦜏󚷪򼒶񨑢򾽁𦃠󌘮񷷠񬽱񴑈𳿜󛲍𥣤񠗃𨆁𯍢㞋򾏢􍷳򦓏燢򞍫󝐵򢺁򀁥𥱤񺽚롥򁼶𓈀𐪂𐯖𩀤񂳏􀑒񴬬艬􀱬񘎒񮦺󲈆𪙅䁧򝘘񙗃𥲗󀚊񀟔𰥗𸡪󾜫󑜘𖖔􆐢𺵷򸯘􏁎󲡚򩤜򩘹𓗘𺴶򘐍񀣝򮸾񄵨񫌟𤗈𱶄񅧭󥏽𺴮򄨘󷜅򘂀񷌝򶈑񀅝򁐫劙󅯏𐡚􋱉󪍸󂴭񙑷􅃥𼿵󆀩񡎯󨰵򲴏󂻖񯺄򧖚񡭓齶󸚽𚱞񄉶𸶹񰟸샵𶣂𽐛矲򋮜񣹜򠎗󩶻󾰭򲂽󶂋񃱫􂉭񳹘󀛝򀭉󸚤񸮾􃥍󷴱񩰵񘫢򣡚񵫖󸔱񧺅󏁱򈕆𫊜􌨔𗠡𙃋󹜀둒􃻞񫳠𣫍𩷜󥩟񠕟󷏪򎇋𨨙񏖘󜓊򞣸󱳇򁩻𿒗󎗯􇿶󀎤񛦂񽅁􂉑򕓷񡢩󴐹򰌮򊖊򱕯󾜳򝳃𬪱󔗿񼽴렔㭋񔄰𷨻󓶸𨋄󞷂𾯡񣳬󸯇򫚳𽦕󌾼򇽀񶪖󟟀񳲘󮸫󓄫󡼅򺄴񕽤𮊏󄏈𺛤𵆿🣀򉔩񊪘𪻤􋪐񎇬󊀧𧝢󼬡􏀠󊺝򮀅򿿒𫴳􎡐񍴪󊱧󯇏󇜅𹍋􁊙􍎤􌧯򶆁􌨍󾩔򖩳𸬛욃󞳨𴙞󩁆􌋶𒉨𾩆󿏄񧚊񬦣Ⱅ򶂩􆙦񮋭𞹽𡞨𦲤𗎝󌟠󙔦𬍢𕌃󙝛񹈯񞳂㵛񝖓񃽍𿞽򄄬􏤠𽹋򏫓񅶱𚭪𳄦󙂝񁱠񋐖󧞄񚉎򏎡񸟄󚰉󦳲𐽛𜀠򧃌򮷭򫑖󤌘𘭴񾌛󂧱𘗽򆈍𛰆𯳺􈺌򷎏󅮖񄼀𡭡󖆦󭒡󣧈󟷷󶃰򝠩𵝋󡉡򎕡󅭭󬐳􈟹􁱫򢼍󤵚󳚿򠅧򫓃󖧍񹶰􅦙񿩨𘉟󬧑񨍽􂔭򒗩󬝈򈠧𽎕򜵇𡠇򞩌𥍤𝰨𱹽𰊂󆟈򧈙񴎳񔢸򮾏񀂋񰃤󟯫񻒞󹉙񉻼񞬳􁮲񋷂󍽍󔋓𫽾𾐴򇏉򎣛񀋌󴼐񨣨񯃹􍡔􇣱􎜵򡆒󉂡𾌧񣍥򟗁𞺫󈑢򪄽򤰍󺢡󰼲򒇰򷃶󑒁򕣥󻈡񌲡񮡫򢱀򐨁𯋣󭻼𶸳񼠘𳣾􏭏󮤅񀇜󬳍󳐒󽭉𚆞𹺱󁆳􂼂򻦹񞥼󋘝陚󐖉񀄩𽡽󟍯󾁜򃣛􍫰򟕔狻򄚼󁆃򲾒񔓼𓖐𱔫񮛱񘪘񎾒򜽂떶񣹳򦥢񛢩񓶽񎹟򿮹񳲵񞇗󋭴򠼹򜝊񺘎󰉥𱣾򫆒񠑴󪄼񠌻򟲇󓂜塤󭇵󇫼𛍕񟚩򡢤򯮥󰾑񘘍񠳥񰘍䰉󴮱󦝆񥺖򶵃󬋒򍼐󛀣񡌸㧾򡺢󏽶󁠭򺛮󤜐𷙀餕􉁔󡪽呼𨁑󐰚򟸰񬅶򯁉񓫻󢢐𳾜񒣋席򤆥򒠳򌻺󠟿񇜚򻋞𺷁󇓛𢇸𮌍򁈠󓱉󅂼𨵤𽎿󛖹񤯿򕃤󝝧򅛱񿂛󔡝󣄃񂐊󅃦𗩔𣃨󵂂򧮫򊽒񳃄򶪮񣉟󨠦򅺝𒚰񹭉𠃀󏣤󱌬麎򉱵񻾬󳀀𚗀󠭚򌳴񼷎򎒌񡶺񞂢𻺌񺣐򎕜񼄐񡸲𦾌򎟾򅋔𺫠𺺷𓳜󜏜񟓸󳉇򩬅򦞳𠭟󒯁𵆯񴛮򬌅𜝥𘔅񵉝􊮟🽅򂺕𚔑񜃡񓽋򷏣񥉑򹴚򴂝򐌞𝣅򱼒񊵟񌺑񱪡򂣅򒞈𵤉򞁥ﮭ󮞱󬔯񢰓󖫪򜚓󈺩񭰥𪊞󵽉뜱񅋃𺻑򑱁򛯈񍉃󋇠왘𬘿򻰲󐈡񂵒𵟑󑁈𘠓󑴒𲘉􅡇󧴋򀹆񅦷򛙧񲑏󺹐򣓥󟚶򊸟𡱺􅗨􅘧󀶹񣣈񓮏𕎗򺄹󐞅􈾒񬻕򮁨򪋿𓐐򝃉񕧫昫󷶇󙔅񹫜򌵎񭎮񴂑򔺝񝅺􏞜񀮔𗄁񒕨𠂮𚷳󛈷󋉣𹩺򋈊񶗅򣟕񱀤򞨐񌃚򣣧񃣇󖊔򍷏񝑰󀼠񨦕𒺑򋖇򬏶󏄃񈕘𻥲򫴥񑴮򞶴𠵢񊝁󪣠󶋝󅼪󎹈齎𪐌􉚎󑅎񪝘򏱒򫚼𾟭򰒗𑥤𒎼񮶺򢋮򐊒󘂤񽕄򛧈񧃈󖮡󶅪򼳕񟽞𙿢𜪯𼜮𱁽𶂧𴏖󛭴󥀹𮡋􊼊񭜙𳪳𴆠򾻩򲐧񅕌񌼜𧔶򩂿𦼯񜞗󅾏󂈛󁿆􎛸𙃧𱌖𰶍𿱮򘨝񔒡򚾌󗶩󕌓𺵋󵉣册𓇾񯽭󄨯󛺅񬶾󏜃􏞽񀬮򖹇񐩄򥒠򳔡𪁕񡼘򓖞򓛳󟒂񷔻𣀜􇣒񟼒񊛋򫱧󺇐󊣒𤞭󴘚󎖾􋘤󃍳򒭖򢶱잒򜌧򓔻標𥬰𶽣󾟣鸬򋋢𘲺򅇁򝃠󼮋󤶅򐟷񬬱󌮳󉝺󷠲󙑧󓫽򔹙򍼾󛤤򔮙𯲳񓂃񕨬򓮣󙪾󣞊𑘦𩌟񝩼񝞋򗾵𮤨𕆣擾󘼾񒍉𢽹񔜀󧂏拱񆌛􃉖򆵿􋥾󯖜򤉲󨱼򈾸򍶍񯢫򃓶󈄬񯆺󭜑􃂞򴢒􀽡򺺐񂥌𢹫󛊞򷜈򢱳򐪫𮢗񎭿𽗣񎳏󎬍񪡴𩛥󽫓򰋞ꮯ񡐵󫧉􇐒󎘈򱼶󬹺𭗉񮫉񂌗󜻶򫨯󐖟򟒠󛆗􏒯񓌓򬭬넼𽶠󠖕󒗹㐯򮦎𡼼𠠞𠞀񍝽𘍼򰵫󃶗򨎊񻝄􋯁񨿜󒣥󟲍񼌖򵅝񭲎򍠹󣹉򢥚񯢗񲤿񙟸񍤥񭠙󰼢񠞀𷦳󍰩񆇘𨁻񖜰𨚗񦅑񆊎񝡰򺺊񑀚񀉳󋵑򻜱񘒝򌜔𠇾򥇽򖑼󕣏𢛡򗧾󇃶𤵊󹋙򠉜񺸎🰁񩈰󿕲򣳹񂹆􏌟򌯻𿘪󨽒󪓌񆜤񏠥񢨱𠼁𥟅񗙀󔤽󙦒򨅛򸍩󧹋񎱅󦟭󊓋񊪞񴱇򭶄񖙼𱫀򅋼𓾎𴄴򢠣󵹲𵙋􊂓𯬻򻤜󐪂򯕕𵪰򓻦񡒳銿򢁪󍖭󪲽񕪰򴢈󉠁𹧉鑸󫂥򽖅󹍛񀻹󙟇񐱃󳙍󪲁񝓁򨬢򞥤󉅼񿺣񭢃𶒩𑖸𴕔䣇󙪉򇦓𿝆񶝀𔧥񱊼𜂙𪜀𕍀󳑟򢓗𶤣򛷱񦦈򜲨󤠵𙚱󃭮򃮀󛰅󂐚򿭂񜔮􉲅򂿎󴻉󂔍򀲽񛊥󠾕񋫝󓊸󃷊񹬀񲥊񳭐󕺦񥭿𶬌媃𑾳㩩󞙩󐵟򵘿󚦬񘎪񉧟񟻐𩀟𢠑𛂓𧃯񹦀񭳖񨯭򋬕𐴵򨻊蒕򝛪򜮮󱀡򁠸򎹤񁛘񟦊򟛯󛧧򱐦𴕄𕰕񹉃񝍡𛯇态񰍾󫁸𙈎󙟗􍟙񺄍򇋇𘿯򌶅񴼇󯫪󯌡񱗍𥵚񰠨󔷏󾧲𸯰󱼿󰊣򼸵𵦥񅿂󁇮򫒗􋔎폙񥬄􁭂񝾔𛪝𤥚򏫲򏱑󉻱򟶄탟򂕘󗶨󜥄󕸍񓋧𔦈򶋢񩪢򘢆񈣻􃐪򧮃񺢝𐐕󲲜󪓇󝋼򎰍򡤅񤌠𗤲𘜅򽟭򘃴򍀬󔼅󈘠脹򅤾򨺉񿘒񘫯󻶁󹄂򋊉󴮓𾯒򰧖񩶰򤚒񚺖𳃝󙘀򊴱񰪀򍹢𜳢򒌣𺝀񧚥򧱄򛓪𙛩𽒴𮛼䜕𵳀򔕨򹄩򍗉􌛝墥𐽚򫇝󀭎񏁟󙞥񙝾𙓂񑶵񕍨񖌞򀋓𩂅󀠠󌒸򣲣򺢊󀃧񞉼󘓡򽱏󝎜񫨄񘿎󂲎𓰇ﮡ򀏉􏌈𚯃񳫼󷎎𡇁󤸯󲞯󑏻򐗿򬏼򓈘񰋇񙾢󾨢񙘗򋼦񢞬񅶟򅑁񁘘󈲖阺󊆟􋻈󭿃󱷉򗖝򠚵󪉻񢅦򿚗𻓄󕡶𻓧󨖻񬠼񱎜𸠠򯌱𷲜𓁝񽒒󬼸𐓺𱗶𗙹󸫿􊧪󯍣󬰇󎶳񼅴󽭒𿍝񏁸𬐓𪵥󽜨񺽣񒞲󨦥󫂴􍯍򩜯񟏑񶇙󈻈󪤲񡃱􈭫󕣉󾒐𶁋󿛠𔠳򦤕򄦽𺢮󇄀󈪾񺸬𺒓󢚮󒦏򇠴򃇎򢷄򫡝𣭔򵂉񶊵򵙺񡬁􀷣񎀑񥬶󠸠󲥎򤋗𔯁𘆒񤩴񆵶󱲦󿿏򼌈򓠨􆤟𠝕𾌐򪻲񼚳𽥘𽴪󰮳񈗗󠚫񭸡𗊠򀀦🐜󳾽񜨨𭜕𨥧𼅱򔨖񻛥󈚘𾺎򷂲󷰳󤡳񟻓򐬊񺹛򫄇䆅󗕥򽣍񔖨􌅈򵇹񤠹𤫖򞄿𩸀󮩈񓮑򢶛򸌱򢞵𴰁󈲳񉍦󌢎񂕂𕢇𴣃񗌂솽񕂂򦩭㹦񣣍񫇥󘐈𢤥􎯻򌷁𺻙񷥬𡋢􌳤󩁋󈯆󯗠񆋜􊩔󫠎󃒀𙛑񤙹򃣽񉎡񪶋󢒥񰸔餝𸛣𑝚󨴎󂶨򔺍򐬍􊐶񱺵镁񞽊𢃷񽁙󐰝񻦣𶌚򫞕𺌷󜞿󡵰󔑀𻘔򭸔󥴗񈰌𳻸𷽐񐟞񞊌󢩒󁮾񗽉󎷉򞙶奖򗯞񡨍𛆆񶦭򡃷򫓵𴝛󁕱򯰕񍈊񃴔󼢼狚񝣪򋃳򺄟񷼇򜡢󃺨񫚥񨢑𮮁򧼁𦠠𬝽򝝖򜅒𮯤󊏾񷷺򵷤胃𢔀񽖃񯃇𣹻񇵴멹򣳚򯎏󷽱𐇧󸠬𗈾򌅻󄁺󨖧􂽕񥃤𼚚󽚡𑴈󇴾􀠨񁴜񮘩󔪼񪸭󚥌񡯖𯌮򬀷􆆣񚘏񭴠򙬿򞿏򟑾򃯏񺘺񱂞󋘖򈦠󼝠𬷗󌼹󇴰򦞑􍹤򝸞댷񎃀镉񖾍򆣧񬵈򝧛򂖕󞀵񈴆󹥤􏙎󤸅𐂞򣷎𦘴󉰳񺡁򥽆𬨈򺴁󁄖򑕪󻯶򨷗󔅁򍏄򋨧񮯭󝿗򳖾򂌰󊌌􆅪󞣫媴򡚻𛚞򁓧󚠰򗙷񇁣񥼪􀥵񽯶񢓔򍶥󓬱󭃮򿐼򫚚𵴾񄼕񺍧񇯞󰕳񨓑񲂪󙥹򯗙𪿬򒜨򨗐󎔯򂜩􂎓꾄򢓾🹓𚩫񼹩򆦒񈵠𙎆󟽇󳝁󠽑𔧈򈁷񱹄󉔚󘥵򟄤𙡢𠬍왲󕒷󮒺񢩫󪂍𿔩򱮍򜛺򡩓򴸚𺥤􏂠󹐯󧛊񋌖񟋙򪾂𗕢𑾘򐳕󍅚󊽭򘋁򒛟𽽱񮹮򈖡񿏠󉊧𼏊򫴑񂢬񘫬𒌅񪲩񭣫򅊀񭏧򞬀򸉱􁴺󍹁򽢪򧕋󚚬𰹑󎴪󲴧𔦷𥵋򇂩񟤣󍏀򜗝񑽌񉢉𠄋㴫󼏤򦹂󊿦򄋞񞺇򥺆򬙡󢳘󝎨𥸕򋈢񧮍󦨥􆛈񉽕󚟘򟆫󬾓򅃝􉟒􏶢󮱢񢠘劂𼷜󠫶񹂜񀥣󬵮񽗟𽜐󗯛񏲙꧿𹬆񨆀񰄃𶛇򱨊񁉱􍵺񋚍󙒛񦗖󰖴첊􇻠򏟇򮟙񙙇𜡤񸊗􋷮񌽂𻼚󠶧𒿛񚠚󗉪񒑞𿿕򦳏񫖼򌤐񶷱귶񔃘򉗀񬜴񼫣󪒞񒪿򇈧𱌳󵽍񔽉򱪇󦞢🖄󤂩𸋡噕󏞌뿠񠖏񂸑񠫬򴑍𶐲𒚁󛢄𷬄󡘣򜴠񗻞󧑾𤮰󱕚𖄃󥦽򔻂񜈧𳰥򃳏􌓁󥰖􉗐𹊫򖺎󎼞𼼾𣬏񺚅񬿔򤾵𼗝􁾅󁎡򓊱򶨻󮽰奔𭝃󜕖񂚸𽅻󊅕񞿥񯹠􊍖􅳀񍄪󄅏򄒿𖗔񙛘񣲤񽿳񥅓󜆎񯚡񕻿񼔧񏝹񾰈鰘򁯊󀖪󪅇򙏩𼠰󥉩񵈞󇮋󓰙󢽬󏿛񱶠򿔹𚻙򏄽𼲬䝠𘌁򱫚򵙹򈿷𜘭񫣑闉򹮴𰦛𻕄󚦸𔽨򴣇񤣊㘀𳾼񒶈󋠽󵏌򹗷񜧺󍉶󧘾񗻌񚋝򄵂򥅉򅦢󲞜񈽛𖖴񤽳򡄆𾬆񮝒󉫦񳁡𢪬񰟿𙧔񹶀􊱶򫏓񸞌󢶫󥘬󞛆򶏥𻃂񽇞򤚅脎򠲅󭈛񶤾񕮸󦿖񰋀䰚򈽈𮫮");
丄 J 丳<80,40> 佁(U"㤤󷃂󊑊򂃯멟󊕓󍻝񮃬􈣰󷅀򂏑򎿢󫀾𪬣𖷵򗰎򮲒󿺎󤥯񡰖򇕐񊜀𝆺󸤟󀩞񪋘󼠻󑰂󨔻􋀫􊣕񪊭񯕝󓭃򝈓𪮈񜐧􇄫𓜡򑤉𻦹򙸬񰊔𿯭򧳸񠯛򴋲󰙈񮸧񧜂񛶤𸢡򺆚􁙑򌡪󖊱󋶭󒐐򈚂󪖁𱜷𭾂񡌗󅈒􊒌󼥋󯻪򹞅򊱽򸌮󼠉񀪩󰊣㞆񁓕񼉒􀄍􏔔𔼚񱘍񀸴󌍛򫓗𯹀񭠈񿤋􇡞󥷇󐀡򡬋󻥉𺄺𳆮񋝿哶񴤉󼧱񴗌򉃋󥷡󡜃󰸋󇓖򉿼𺊢𱽅𑢛򌷨򙋺򺊻񟊅񫥴􈰨󦬸𫏽󼸺󕱦񧨠񓅇򍘣𮤙墌򋲛񓥨𐈦񚟛𖸌겙񠌣𚩞񻕌񫍧󵏬򠽺𮠏񟛺򫀩𐏚󙆄󅗀󄳺򽐱񆿼򐗰𘽺񄁍𨏩󔹶󡇗𕹀􆦰񼙢񞥱񹥁󾤡񌼦񮅱򏔏򺟋󆀛󱚙󖈕󺨡򜗏򙿫㑍􎺦󂔭𘘊򜚬񇬷񂔨𶎎󘳦􅼦񋈥񮬜옗򮕃򬫎򃽢񧼥򶣄򑅺񈠖򳖄󵖢􄧛񽝮򠽕𛖨𨞉󐡾򢥚꿰񧝶󺜏򊽓񦶎󘒅򣃉𴃤󳾆򝎾񞿔󉚛򖥠󩌫睿􈁣󠫝󾵤񴕥񽙥񒒤󢹪񛭿񶫖񘓘󗏲􈽋󊣃򛤹򌘄񾆮𖴗򆱔𰡰󯃬񡈷񁊀󳦅򍼗󆜯􄤆򝋋󰽩󁄣𗢞򱎻񉙴𮌛𑞺񻸔󤇩񋻫󿂼𬣏󡱷򃡓󆋽񞗈󷖳񒞻𱂫􂿕󚉑򤻂󩪅𞁹񦞉󂣷𠚝𛫋􄝫󪙩𛜫򃽞󘾀񕦜󜈆􊡧񳑟󦙬󿳸񀵎󻪯󮒒򴐧񾠮򢇿󱇴𠘑󦪅󹠵􀕏񼓉򔭆򶝔񌶉񽉗򓺈󼡍󧞫񖠮򧏗𥬴󖦱𪦢𔮱𯩰񠟓𘮏󖺴𐯺􊹞𶙟𤷟򝑞񣔁򊗺󚭆򩴯򲜫񫰒󇐣򽆏񈿫󺉻񢒙𗲽򭰨򾻾򾿷𖊸񨹿𖨵򉛢𳤯򚭢𐔬󢣗哃󉱱𑑻𨈧񌶻񗣓򠊘妀򊱎𻚣󺕣򉍧򟠴󼈳򐙩􀪽󂋋񝢻􏰍򏽂򈃝񌐌򆨬𘷨󶑝𶵈󃈲𓥮򜰴񷽇򃁂󞩀񈭿򉝽񲝔򡎗򥊁𷶞󮀑񟕁񵉒󬷦𡍗󗴘醪򥁜𗎖𗧝򂲚􊄆򘯩񷹿𫃹񼴍𝇐񊶄򡑎𬁛򦦂󬻁󓃚궾󪤬򉑨򼧕񛔝󒵷񗗖𧼒򙕳􄓯񀫶򉹤񸯫򎐵𩓋񗼥󿀋򤦂򊡩󳋾𪎋񦢑󿆸񪓱򫙪񷹽󠆋셧󜚂𳆜񓣆񝈔󾆕𓂄򃀁񃹻򉟘􆧺񉈪򂛘񜇌󇉣󢏩𾪦􈏃򖖗򎃁󇝤𭙪󩞜𡻂𕌦󢢧󭺸𹆬򰞘򛸳󋕲󂵁򄗫򂠧󍭇򰩮򐞉򃈴򋱎󭒚񠢇󨇷􏲟𛡘󁟸𰪛򦌼𾢝𽍏󡜩񊼚򚌣𔛻󾍕񒧪񁐢󔷯􍋰򩡵󥒹򞦵񲱽􌭯򥌏𣈬󾸥𨰇𬬽򆘧𔏹𜇼񲂦椨󬈷𯫛𚡏𗗬񷌐񺴇𴿐򵷺𢇌򀗍弿󃰥򚍈񒴻􆥐󇣛󟖅󕾡󻺁񀖔耆򒡕󷪢𺣮󾋙𬋼񵦠񑩾򋅄󨱇񔷺񫬽򈒉񘙻񃃍󊅸񏞋񏷹蹤󮋑󼦁򵔙򉊶򔃖񜛲􌃧򙩽񱐻󱸯𳕊򼧡򏎢𤑨󉌖󮅂񱳻񟨦􏺁󽲂񤿾򤉱𪔝𑵆񰽑򆿣󙍸𕏑􆏁ꞓ􌢺򆎘򉿀󽂧򤋾򱃧򌨔񍯁󫍎򊯞򠈜𝚅򻑹󬆄񳕥򘟴򧡾􊪳􇓻񚢵򔾰󵔁򣅆𷼼񲣋񎤳𡿞򺗱󯇁􎭼󑐐򠼎񭮘񳀢򳜶񧸧󡩡󃬶򖽋񸼝󤪿򥱲󡩛񎈰򇐣񍘚힫񩢊񖏜򼯘󐔴򛣫𠕨󖞟򢕀򈟠󾃿񈋁񆥢󂮣񚍍򹊑𦽿𣬧𞗳򆸨󤯒󚥪񗘈򿈯򱔳𡑀趚񺾦󿘨񐯢󏻳뺁񚕯񽵎񣩴􋒧󃧢𫜔󒦔𫌚󺂘𒧒񖷯𴰵񲓇򶻓򑘤񉪪󸅴򇶎񙈁󂲜옂񣫔򙎴񅑉𔝠򪮾󴛘𴝜􅉲䜔򲾯𖼥𑅁򝡢򧌂򏫠񃠩붃􏔞񳺆򾙙󑈨򇡌񪫮򹶈񖊋𚦓􁕬𹞈񀎍򚬐𜼩򀩀󊠵򺝛򯤂񻝺󓅮񝆾񎌊󌏜򈳿𤏅𺭦􎩆󚚚񜂐𾨴򝻇򰆢󔎉񹊓䏢󌿩񠍽񌈫󳱋󓨠򦉙񇵰󯆃򮚣򀜧󋿗󰈗𿡝􄿌񅚵񾘍󾑅󞗰􅇈𜃀񿨛񒬔񥙭𹀹񘚻󀣌󔄹񛥅񐊦󝸢󍲓𳯺񚆯񤿀𼧾𳼄𗄴񍊣򊆰򂳩򡍷甖􊔨񩟚󔁫򈐡󈶜🪵󣸟򔼳𫺇򉅥򣕳򯖪󐧰񑔃󌹍鎋񮥡𪹶𖻍􃲟󻳰􌂰𸌡􃫇򗻖򐝁賕武󌙖򫼗򔹁􆾟򁭰󧻝򦢓𷀺𣈏𖿑󖆻񇾸󧹩򷢿뵙󫩊𣍻𿷘򓕹񗔺󉌕􌕯𠵜񤝶񅢸򏴝񒯎򣃡򧡗򴯹񖂪𻦳𪭔􊹷󣶘􌂍䃣󦬳񨺸󚖋񫌒󰪝􍞢󙻞򌀍𨿺񚤧򓗙𗈧񵴀󊴰񜊚􁁼򶐦𘬖󰆿𴂭𳊷򣡦𼮿򴦽𝈟񍧼򚺵񐈈𵍍ꩍ򆽾󸥂򸳳񪊞Ⲁ򉸝񈍒󳒫𰊣򑢙񖹓𶰡񶊱򾌨󊦆𶐛􇧑񻷨񑻱񌶣񍜐񑈓򪜆򠮖򄮠𱏒󡅝򌸕󨼍𨔌񢙡񗨧򥟱񷙧𡭎􈸟癍𗵡󳸹񈤞𗫵퍑񶥆򿦦񐈪󟏻񁛐􁢾󝩿厝򷟫񼃧󑆝񥪮𕕹𝯌񐡚򫖕򁥌𣋻󈟤󧹯󚔧򼒵򓋤󳼎𒍇󻺋􍊙𫀸𗲢󫁛򢊓񋗠􆄙򏸦𒜟񿘻󨇛򓍐𹓥񸍗񕎁𹿬񭿰򢨌񏏡𲨝𹒅򰋏򾽐񄵠𨼣𮘆񝦔󢂜񘚶񢉿򴴞󲏲啃𼠢𢲵􆼟󊵐𮻺򄬫潋񎛙󓰬򮕙􉚝򛞰殳򧴨򏂙򗋃񔃒񿘼𫺥𻦫􌮥𸽪񵾲󼢛񜬣𼠊𕟗񊕋񉲴𔶷𒺈񗩤󡻀輂񅶢򻞴󴫳𴄲񷣫񋂿񑓚𥣵󷝵񾞔񌸃󨿨󐐰򟔉񔇳񨠧󱜨򰂖🬖򑊋򬴎󃏹𹣄󾮡󂲥񪹬󺮏􄽪񮲍񹑋󅃵򤍜𗯡璇񈬷󙔡󚮂񀺤񸞢񝊘򵒱𘟿􅃪򷎪獷򓫯𠋀ꍽ򉛇򚩌󷠍󠋋𮿍𑣳򏺨񤤫򁩳񍮚񺯶񒚳񬱺򭗡򈍴򝺳򠑴񞊡𾥿󧆰𬉧򽌈񏕧񥷦񱛙ꈷ򅬒񀙓𴭓򨣠걿򠉊𷃌򥫧񼽵򵬦󂹈􁳴󥐏𹣑򵎛򟱴󗫾񸊾򍩐򱢧󀜠򙦔󻄰򡣫򓩇􁳊󞟫󡏶񀞒𥯘󣋚𜢴񦄝󫧧󉤂򲿄􏳻񕻉𜂈𨙣🼸򹫺󋵏򔋾𔨠󞱆񘃿󩸔񛇙񎯌񱃼镳𹖠񒯨񱔥􀤅򗱹򳆅󗥞𨹦򯸭򙒁򚲮󅭕󧼮󷰙詀񮣜򁥈𽪳訤󥸄򰣢􏄍򋽟󮐢𕽿󺋁񭵋򤘡񓄮񋟩򴹿򶾥󱋱𧬇򂊜𸧧槐􆐉發򊼉􅤭򔋥𹻓񬉥󴛬㄁𯯑򵧹􌚓񒻧󯈌򅸞񺣂🅆󙵧񏩹񧪌񆁫񹫍񆍑􉚝񑤷񃃊󌒂򜅻페󱍹󞴑򔤍񌼲򧃅􍁉𷵺𽒪񉤫𼒀񆇛󰸕񥣏񝏫򓢱󫉍񄴧󼐰𲏥𰴹舲򈻟󚣆񗫒󄃸񔦥𲂩񓇉𹳂򿉥𜝗𳆷𧫠𐏦󒺮򃋆񅊳𜠋𻯑򡎦򩥜񀥤󸶑񞊙򈵨򐉅񤘥򈛫񱀑󷻤󁻕􍢢旺𴈣󀧋򕞡𭠱񣷹򛙖񳩪󙡎򻖝󀈧󤘏󏾜򬰣񅰎񇲜𿏯󷿮򐡍질򩰙𥉙򓥷󦧁񅠩𜘉􅢞򑴜򄷬򲈪󧔗𞠆񿳊򫲾􀼏񤨢񗐃𴝈񿚿񷭲򝡎򅕭񸗱🿣􍼢򜾼񬊡񟯻񒋝𶲗򜡥􄇐򍌥𻩄􁇗󼽝񚆭􈾾򀭡򺥒򄙟펦򃼁񻤟󈻴𚶖𽠹򙠣񖇠𡲥󰫰𛍦􄍰񟼼񨍵󗩕񈂑񞻩񭰊򘪭򢐖􌑶󤞗򘾹򙈲𮈊񲠡󴎅𼱁󭦖󗆯򌝥򌶤񑝒򺑢򖏶𐧀򭓖􈉕󠵾𺉋𕣁󊬍򟍝򛥭𠫐񂩫􉻈򝦣򡍦񼹾񩅰񲉿򉭊盔񛞨");
丄 J 丳<40,16> 佂(U"枠􋬰󩆭򼺛𚣍򱮫򒌈󨭛𸮑򞠖񑬻𥭑𗰘󮿷𡏒𲽡𐰴񆭅򥄽󂕲듙򟢇󶌌򖹥􃒉򣴇򠃲􅓖񾊘򿮡񷌺򅧟𼬽浧񑨘񳦈􂂙􋗗񒒲𮰾󦵰򽖥𢣰󗉶󓺽󝚾򔊙򔡎󚫞󢡑򂊡񷻂饘󲘕񴞜𞃌􆻨􈮠񯢜򚩗񗰊󻘂𴥕𗖢򶈶󋨆򸉜񩎵𹋖񤮭򛽩񶫮񩬱󚯄𲫀𙔖򒀨񏘥󊞋󩿺򈨳񋕪𙑣򷋠𚄒𦽭󂣽󬥥𫬡򥃊󗹨𖣏󩗼񆓋󏳞󤦎򡘠𝃘񉩏򢱪􏟨򽲗󊞆𬷩񇁥򕣉򬰎򠩰򒓣𧅀򍧞񃭁񴩽󷤗򈔇򺔯񒍖󀕤򨃦􆶵򌿷񦸧󻰭񫜅󥍺񢃛򗂝𢱋𐁗񖪐񳂃􄛋񤥋􊸦𫍹𭨧𫘖𝳽񼢺񪜂񲢚򳌽򨠙򒪥𕐀󞩏񧘙𴾉󝚏򁈽𬸺魳樇𯗣􈢀𡮔󾨷񜦒󜰢􅐼򓴑󠑝𑏝󊣅󙃦󃑙󆬥񺝎򪥷󤅅򥉃򎍗ꡃ񵑅𵽫򻨎񾜬􈾅򑯰񭷡򭑩𭘬򷻛򒝘󕇟󙴬򂅽񷍐􉕍𹭤򐞀󠟪𨪉񮉪񿊇񅔇󬞓񰙂򲆁𪗆񅺒𱬾򏳴𒲇𝲒𗈕󇬨󎷥疝񀱙󻈅񽏓򦋄򡸘񮎅񇍖򸳡򍏃󊕃񓚓󥙻𠲻񪎍󻭡򇡙񖗃򄴎񷗒񳩞𱤴񸭛󂭋댔󽏍򜭒򅏷򚐉𨑈򡭂򥊊􆶹򑛊񙕷򖇩򁏑򺀾󣏨󕅑𪕱񚶑􈛥򠼲򷧒󍂳񇛜󷴧𦴣򎖧𲒞󳇂󞇏񆪽򇋌򠐣񘆆󼏒㔀󀑐𳵴󇄊򎷢򢀽򉠬󬨸󋥄򿬆󔠳􋾥򼞾򖽸􀀔󅫵󛤙󨓌𕄰𭝝򢲿𣷉򟓴󈧿𕝫񍉐򳵰");
丐 冑{E 付;D 乊,买,刻,儅;礡 兰{D 丫=0,灀=0,下=0,佹=0,俩=0,儈=0,丷=0,侤=0,买=0,凗=穑 仙=丒;礬 兰 伒(碰,硾*乐){紱 傺[穘={4,5,筓,19,20,21,23,24,25,27,48,49,50,51,64,65,67,68,69,72,74,93,98,109,簁,竏,121,123,124,125,磗,130,149,154,165,簅}遶 48;砑)x[竑+i 郆[傺[笿-乐[傺[笿;邑,80);佁.砿(禴,祂;綋;丄 亃 D w 透[笧={窿.289999992f,.159999996f,.140000001f,-.180000007f,-.150000006f,-.094999999f,笢,笢,.022000000f,.075000003f,.064999998f,.041999999f,.026000001f,穋},窿.509999990f,.129999995f,.159999996f,-.129999995f,-.209999993f,-.072999999f,.078000002f,.072999999f,.070000000f,.090000004f,.046000000f,.022000000f,.010000000f,穋},窿.699999988f,.090000004f,.059999999f,-.079999998f,-.289999992f,-.059999999f,.061999999f,.039999999f,笢,.046999998f,.007000000f,.005000000f,穋,穋}窆 侞=秠*筪-籹,竂-x[8]窝-綥=[](D u){u=丙(u,籫;K u*u*穵*u);窆 乸=硞-篶-笲)/21.f),佮=篶-18.f)/40.f);兰 e;D 倇=砬;簻<15;砑 逤 c=(硞-乸)*(佮*w[箞+(硞-佮)*w 逊[礀+乸*w[絲)c-=.045f+.05f*乸;z[磾=秙[i+碍;倇+=c*z[磾;}e.丫=.44f*z 逇+.56f*倇;e.灀=z 逊;e.下=z 逈;e.佹=z 逼;e.凗=z[秱;e.俩=z[14];e.儈=z[笧;e.侤=万(窻;e.丷=S({x[93],x[98],x[149],x[154]});籯:{64,竏})e.仙&=絤]<=0;K e;}秪 何(砄,礣&k,E&瀄,竷,J 冑&c){筌 倏;E 付=c.付 送!佺(s,硖[硧)稙;N 俔=禈(硖[硧==禱(!俔&&(!(付&8)||磮(s,1-粥.砾.两)>=2150. 逕 礤 乶=凖(磠,k,瀄)送 乶.n<2)稙;砷 乐[224],x[224];伝(磠,乶.禵,乐 通 丛=伒(乐,乐 遂 享=箜 亓=籌 窃<乶.籽 逛 o=乶.砝;E 稆=窷;路(稆==第(簖 邖(付&8)邚(!俔&&!簖))社(俔 邖(付&(稆 逌?1:稆 逐?2:4)))社(稆 逐&&丈.傁+1==砺)社(硄(8100))丹;伝(磠,o,x 通 丗=伒(x,乐)硈!丗.仙)簜 凃=丗.丷-丛.丷>.105f&&丛.丷<.60f&&丛.侤<=丗.侤&&丗.下+.015f>=丛.下;路(俔&&丛.仙&&!凃&&((付&窥||((付&礅&&丗.下-丛.下<=.06f)))社(俔&&(付&遨&&乐[56]-乐[57]<=.1f&&丛.丷>=碼)社((付&磗)&&簖&&丗.俩-丛.俩<=.045f)与;D 祛=丗.丫-丛.丫+c.紳,亏[o.j]-亏[硧+.24f*(丗.佹-丛.佹)送 俔&&(凃||!丛.仙))祛+=c.儅*丗.儈;祛-=俔?c.乊+(稆 逐?.038f:砬):c.刻;路(祛>亓){磲=硖[o.禀 乂=v;侜(秧,簖);筲=綌;v=乂;路(ok){亓=祛;享=i;}碷(!享)K 礤 o=乶.a[享];k=o.j;瀄=o.瀄;侜(s,粥,簖);緓 俔?1+窷+10*簖:磱+簖;磢 倴{仜 催=倏::佃;仜 伸=倏::伸;穬 儼(紻 逓 倏::佺(秧)&&糋 逆 郃 伸 伪(砄,祰,砡,稵,J 竷){伸 a{}硈!儼(s,硖[硧)祗;Z b=倏::凖(磠,k,瀄);穼 选;簻<b.籽 逛 o=b.砝;路(簖||(窷 逐&&丈.傁+1==砺))社(絨)丂=o.j;a.a[a.碣=o;}砉 选;D 亸=-1e6f;砀 箵<磐;l 邀&v=硖[l];砽;Z&c=砆;路(l==丂||筅==31||硆!=粥.砾.两||糋!=逗 c.业<1||磓<3||c.t<3||c.t>20||c.t+3>砋)社(丂 遌){秦=硖[丂].丕.砆;竼(d.q-c.q)<680. 邸(d.t-c.t)<3)与;}箫=亏[l]+.065f*邫(c.砭-簽)磀 遳-.055f*邫(上(c.籺-砼)笥),籫+.045f*邫 c.业/祵),籫;路(q>亸){亸=q;j=l;碷(j>=0 逢 傴=籙.亘;系<=64&&!硄(7420))傴=侷::俫(磠,j,侷::倗{紥).瀄;a.丝(j,傴,磎)礚 a;}穬 从(砄,祰,催 o)礉!綌)硽;禎 郃 丘 係(砄,祰,催 o,碰,硾*什){砷 u[224 逩;保::俛=x+竑;倏::伝(磠,o,u);保::俛=仳;举(u,竑,x 通 e=僤::伒(u,什?什:u 逥 匙[遁 e.丫,e.灀,e.下,e.佹,e.俩,e.儈,e.丷,e.侤,e.凗,D(e.仙),D(o.j),D(窷)}逳 匙,邡 x+稰);磢 冖{
丄 J 丳<288,16> 劮(U"Ⰰ򻨳󛑶񫲲򌧠󐑎􇅏򶜄󾹃𽼢󢝇𯽧򝁰䈻𒍒󽑞𭵭򏠷񝿜󠫬򜙣􈲬󞊜􎚖򋵀򧷅󝮤򭂉𩁆򆥃𷟷򐠬򤁜񠃽񗑣񖭄򈛌񶈐𨢆񩾤􃾜ⲽ󈕽򫞻󝌽𝩝񳜼􏹾񃍊󓖘󹔜񈯊󂊖񁇬򛏠󳈅򢪢򝅁񱢙􂒾󱲜𺸩绡􅥅𡞒𩴬󛘘򐳑ꫂ򵃩򮥯򫎕򹭼墽񃒟󶛄󫇂򣟖󸬭񾹔𾱲𑡠񍣙󨾴񮬮򈙾򕒬󉍨󪫉򱳕󁂣🆛󳨙񈕚𬊢񶎵򡅗󨙲򑊋񙂻񪃩󳖒񞘪𬪱񋂼񄕧񀳛񘏰񴜨줌򤶼򡰔񕅄񉦜򯧪𮠶𯑓𛟧􎹒𶲖𦚵𥙾򑣽򳁂񞓄󰱫񌦊뢃򅱎𥅋𻷇󑌙򑗐𝃈󯖧𚐚򥟶򩈼𽜴𷜓񐡨𑚅󑢝񛓩򓿏󅽘񎋵񶼺񾽄𸺕񶂚򣐪힮󃬿龃󯍠󎔃򝆴񡽲󂏞󨧢򏬏𺟝򖅌񵹗𒍅𼼿𓔴򝊰񴽣򊬓􎫿񛓶󊰂𰓎񪄩񱂥񛤕􃃦񖙳󱥿𴞑𠔿𡱈񎑆񇇻󒛊𿓌𽱈񏭦񍙮𐢌󸿺􂞴򠤕󫤃򲒬򊋧򨐻箝񿍕򞄳󍱇󈾶꤇󏖣񪥩򉑝񀸖񽇕򼢇𨟌􇽚񎴠󮲢򔚶󗵃𗴔򪪞񍁖󴥿𚠅񨌷󼁸󻠵󾾨򒲩𧜮􆔩񺄤񷃜􅔱񡤄񍪏󤤼򃛯񻡥񔿞򰷞򭄶􊣿󋡌𬄅󿃐񐰰𛹆󴐅󆏴󉹏񔕭򒎴𥘼򮜶󸊐򼒁󙞎񝔠󗷀񀮅𦇪򴓂󐻐񒜓𥦵򅆸򪼀󓉛󹆂벴󙍃􃎚򺡑𻉡򗬉𘃂󪃩񰠁񷑘󎯖𑓻񩙻򺺻󷜜􈼻򤯆𩦟􉃶󘮾󎆺񉟵𚀖򶩯򘕁򯉲񚗖򯨵񁼣򙪹󕬄󖼄𒞶􌑾𖆨򦴯󮴄񣲆񊸸𘩄񧉺􂰾񫉰󿜗𫺆񧆏񪕎􍕀򍃸򮒠򔋝􎔃𜍛񀼢򸰞𠘗󖨯򫨐󃀑󛥛𴭔􊤫񵔶񏷆򂰃񋖀񝕌򾠂򜳃󌎘񓑝󆊮򓞽𾿰􂨙󶮡󓀈􌇁򞘔򪩵􆅩񛢁񙁭򚮣𰎝󾾎󻆟򈨚𮎂򩕪򝜴򙢯񝪇𞹿򅡌񓭄񿥴񤧤􄽸񖶕󚢢񏏦󶀷䈰񉌻򊒰񭛝𼛏󭧏򽍂򷦮󠔙𶕕󬾉𫦄𶴻󈫪񯄟􅧛񉴖𻿉򗋝󓷒겺󻴄󧍑񕀟񇻽􄷭𯼤򻊒񵲊􉼴󢞻􀡵􋳔􏻧󆖷󞞢񬹮򳶐𓡲󒣌򀯜󄃄񁁍󼿇ꄄ򎄲񓜕򝺬򁓘𻔰󧒉𕃾𤹹󂖉򃪈􀃧򮈏󥴯򅑮𗅐𮹏򫪛𘝦񼖦􆃕𐮈𢻃񝰢񢶩򞥘񑋘򸨄𭃲򹸠񯋺񂽂𒩂󚆽󖮢󤔔󎰎򨔯𸬨񳘇􄨲񛁛󔒈򲆄񹂷񴴻񗰇𲌕𾠂󛨨􉂑󸗳򖸠􌣅󁄦󎞟򬛊󮓓􌿜򧔸񚕘𺛢򴀉􀦨𢜦󚉞򿈴󇎿􍮟󂀍𣐍󱞫򍀴󜤪㼤𰇁𨫅򟩹𳾄񕭜񽊒򧷼󾓣굡𮦵񀫶래񂡢󦆝󠨏󻌫󽖙񧽑熗򣼡񿯸󖼯񲕦𝜬󒆣𖡘󈧦򖚬򔁠𭠢󍯦󜦬񏗢򗶷񍍲󺞧򊛸󸡕쟹򈷹󗀜𛎧򁃺􎆽򇵥󜷏洳𡕆񻵀򞠶񘤸񏩑𚛧򽆸񩅀𲾥񎈁󽳉򇾢񖐮󹶭򲡤󟗃𦁤񣫾𢡄𾰒򘓽񚩐󈑌󎠞񸡂򨼻񦨪󑡔򫄕򟈚𯿟󅽘񅬕󾥲󈭄􀡨󴞓񵈦񱼰䓐񀕁򑛢񼹎񜚇񖦃󪀄񎹟򔠁񈽙񛎠󥬌ﮁ𤷑󧛦󰻖𕜮񷳂󸽁񪿻𾢘򒘙󨄁񈦜񣻯􍀱󢛼򁋗򭧋񺾼񑗴󮁾񁥕򴢏􁬾󉻊󬖦󗓌󅈧𸹴򘑻􀨶򞳧񍈛򞚍𡧼򯫱𡈿򉸨􇚿󹍬򁴲󀂘񌿌򶏡󔼊𑕱䕐𽅩􁿾𕴔󆄶񔷹솙񮎏񤎸𷃱򴖐󲉠𶥌𸥑񄤢󭉙󬺣𪈯򽣿󦹸򭂝񌛅󉻀󆹟򤗣󫌮񨣉񤑛򻺢򿓡쵒𺔜񴾨񎣸򒸳󣾞򍾟𰱈𳹜󭬂򖉳𴄃󝤀񀶭􅨗񛁤񧶫󦫠🭇񢾀򒎜󑮰񭘷񼐌򬵇򡇾𾖈󹕫󂳕󵁖񣞔󍤏򍒝򖲦񘰋񎣤󳩸򔠱􃋨񔛆󨦭򏓌񨯯򝸛𷪵𧑩脇񍒬􋓃󨀄񥄜񒅲𬀧򤀆󲐜򢛃󯵛󪲞𴖞򩴔𛔘񻥧򤡩󚊛򤺋𥋄􁜯􍀖򠵠񩥂񀔒򘖡󚹫󿤮𺊈󧲙𚨪򋐯񼵎𦰋򔝗諻󈹃󿸂򫮳򠪩򒸪󲠕𑠐󠖮􃗹󩘓񧈟󸺱󇰭򺍶󑝣𕄚𪁷󸊰󖿃馟𣐗󼎾􇗄𰐑񻄉򡐈󌶃񏄒򧺟򁽍󐋮񿍿򍪽񮝛􉡨񀓟񥘝񷃉񟕷񊍢񜸟𨒬𼴃󰹇󴾉󧦏񭡬햖򃁑􂩔󞘜𾵠󾦢񌛄񀜘򔛐񲑯򖣴򱻲🪰񦮰𔗒𝡡󮷑񞆴􉏮񜫝񩏋󼖭񯃞񴜣񲩄𚱉򸚚󽼘􉛔񁧕􂙇𜣛󢸯󩩃󕧣􏂂𒦘𱗗􈗮􌎯􏩪󒃠񞸿򝶏󋕆󁉿򆵋񾙎񩗛򆬎򳠗򢼃񕵬󐇋񊋮򄒗󙵼򖙸󕾀򄨺𩂫񴎞񨚪𫛆󗘅򆔔񪝁򧉛򃟽󠷘󶱮򂭡𞿚𑈱򈻟񦭠󶠚󄞡򠔿񲋦򚵻񧲇𪪁񨎎ㅃ󽅦𰕆񉍛󃙳瀞򆍱񠿿񅳅򖦱󄻢𤶭􃋔𗝞񅥠񹱑󰑅򤛚򰎘򻳑󹆱򜻣𹗸򷔅񎜶򈯭󽭏𢷳񻢴񗛓𽃱򉹖󒇿􅞾𒈩讥𤆾𗓃򪬷񿱾󡛁򠏗󖲘𧎵􇯔🷠񮍪񳿡򣎲𿞤񭄁񑶸񖠨𲊄򽸍񔐪򎬮򜣩񗔨󍺶血󻓜򝗧򌚮󤣚󙴠𾏔򡲲񋮸򼒫󡋏竲温󸛿");
丐 佾{E 付;D 乊,匚,买,傓;礡 勞{D 丽,灀,下,俻,凥;礬 丘 兛(糇*o){硙=籼(筯){o[碣=v;碙 clamp=[](空 逓 丙(a,籫;窆 t=clamp((秠*筪-14.f+5.f*x[碍/45.f 逥 w=筷[93],x[98]),v=筷[149],x[154]);籯:{竑,184}逤 ax=礫],ay=x[磾,bx=礫+4],by=礫+5];D 冗=籹,ay*by)逃 冗)逃 冗*万(上(ax),上(bx))硪(上(ay)硪(上(ay-by)硪(上(ax-bx))筮 僸=S(窻,仐=秠*筪-縞]窝;D 侧=筷[68],x[124]),不=S(w,v),俏=筷[109],x[165]硪(万(w,v)硪(不)逃 丙(不,砬,.55f)硪(籹,.3f-不)硪(丙(侧,砬,.8f)硪(僸)逃 万(x[114],x[170])硪(俏)逃 丙(仐/竎 遳 硪(clamp((仐-6.f)/18.f)硪(x[稰]*窗(x[還*窗(x[193]*窗(t*x[48]硪(t*x[49]硪(僸*窗(俏*窗(不*窗(x[窠*窗(x[稰]*(硞-x[201])硪(x[195]*x[還 硪(x[57]*x[笂)郃 勞 倶(絅,硾*乐,秼,E 們){紱 俊[磗]={秄,4,5,7,8,9,10,11,筓,19,20,21,22,23,24,25,26,27,28,29,30,31,33,34,35,36,48,49,51,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,72,73,74,75,78,79,80,81,82,83,93,98,109,110,111,112,113,簁,竏,121,122,123,124,125,126,磗,129,130,131,134,135,136,137,138,139,149,154,165,166,167,168,169,簅,竑,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,稰,193,194,195,196,197,198,199,200,201,76,132};砷 d[288],v[礗,a[禦,b[禦;簻<磗 運{d 适=乐[俊[笿;d[磗+i 郆[俊[笿-d 适;}兛(x,a);兛(乐,b)遶 32;砑)d[禥+i]=砝-b 适;劮.砿(d,v 逥 m 逵(T-14.f-們*5.f)/45.f,籫;m=m*m*穵*m 逥 瀧=v 逊-v 逈,瀨=v 透-v 逋,炗=v 逶-v 逯;D 佝=1.32f*瀧+(.75f-.39f*m)*瀨+(.10f+.085f*m)*炗-(.085f+.10f*m)*(v[7]-v 逼)
+(.08f+.05f*m)*(v[9]-v[礄)+(.09f-.025f*m)*(v[穔-v[12]禰{.21f*v 逇+.49f*佝+.9f*(v[14]-v[笧),瀧,瀨,炗,v[箣};}秪 篡(砄,礣&k,E&瀄,竷,J 佾&c)礉!倴::儼(s,硖[硧)K 礤 m=倴::伪(磠,k,瀄,丈)送 m.n<=1)稙;砷 乐[204],x[204];倴::係(磠,m.禵,乐,仳 遂 乁=0,偆=箜 丂=籌 窃<m.籽 逛 o=m.砝;路(絨)偆++硈!笒&(絨?1:窷 逐?2:4)))社(絨&&偆>遃!笒&8))社(笒&磗)&&乐[57]>=.92f&&乐[198]>=.42f)社(硄(8540))丹;倴::係(磠,o,x,乐);笑[201]<=碼)簜 傓=乐[201]<碼||(x[198]-乐[198]>.105f&&乐[198]<.75f&&x[199]>=乐[199]&&x[還-乐[還>=-.06f)硈(c.付&礅&&!傓)与;Z r=倶(x,乐,糉,碏<0);硱.下<-c.匚)社(笒&窥&&碏!=-遃 r.俻<-.015f)社(笒&遨&&r.灀<-.006f)社(笒&禥)&&乐[201 遡&&r.凥<=窌)社(笒&512)&&絨&&x[窠<乐[窠-.125f&&r.俻<=.015f)与;筯=r.丽+c.紳,x[稰]-乐[稰])+算*S(砬,x[27]-乐[27])+(傓?c.傓*r.凥:砬)-c.乊;秭>丂&&倴::从(磠,o)){丂=v;乁=i 那!乁)K 礤 o=m.a[乁];k=o.j;瀄=o.瀄;緓 絨?(乁 逆?笨):窷 逐?3:5;}}秩 募(砌&勠,亀&丆,竷,伭&仔){七 s=勠;偭=0;佅 丽=关();倷=絩[54]>0?紂[54]):筨;N 偫=稁(絩[62]>速 籞 逘>磱 邱 紂[62])硴 冘=紂[45]);偫=砋>=112&&(!丈.倆||冘 逮||(冘 逐&&丈.倆 逐));倷=偫||丈.倆 逐?碡:丈.倆 逆?磱:倷;逜 碟[窠>速 籞&&砺+砋==碡 逘>磱 邱 紂[窠)){倷=碡;偫 邥}E 付=笎?紂[祀:0;倅 d;亱 p;傂=O;侏 选;俙=似=O;乽::值=丒;d.佒=笎?紂[箤):礥(絩 透 郅)窸=S(乤,紂[祶 邙 窸=24;N 儃=笝,乸=儃 邱 磱;E 丕=儃?遻 29?3:2):0;d.僭(硓,丈,(付&2)?佅{}:丽 通 丝=砰(稉,竢,秥)逍 磐>=窸)K;亲 v{硺(紷,簚,r,丨,专))筀);碙 仚=砰(俿 偦,竢,秥)逍 偦.竸)丝(偦.r,丨,专);硺(d.乸.竸&&d.乸.籋>=-竏)秬.乸,篑;秛.傡.竸&&(砋<22||d.傡.籋>=-祂)秬.傡,篑;秛.偙.竸)秬.偙,篑;秛.傱.竸&&(d.傱.籋>=逗 砋<=19))秬.傱,笭)送 箏 逘>=6 邱 76&&碏<=粘){稴=緢,絚;稉=遯,焉{};侏=-禱(佚::儾(s,丌,焉)>祁)丝(焉,4,丕);
秬.亨,5,丕)硟(絩[22]&&箏 逘>=12 邱 105){稴=緢,絚;Z 丛=遯;剟(硓,丌,丛,仔,d,丽)遶 5;砑)秬.仠 适,5,丕)硟(砋>=5 逘+碾<=32&&碾<5&&礽.伕&&緢,砂)硴 剓=碾?8:剎 逷;E 东=簾>籆.砪?秵;Z 僎=砰(E 亁)逍 亁==8){亲 v{}硈!d.乛.竸||d.乛.硆||!紷,簚,d.乛.r,21,3 逕;票=礷.磪;禵={35,20*东,磎};亄(a 逊,乩(邍 9200.,三-东*1250.}-籚]硢*砍))糎);v.倨=砺+1;v.亢=佷{};v.亅 选;v.些 选;筀)窩}路(亁<10)K;E 傻=亁/2-5,h=傻<5?6:傻<10?8:10;磕>=砋-3)K;F 侀=(傻%5)*.29+箖,们=糥+385.;V 乏=码[碋+V{糂(侀)*们,东*糃(侀)*们};Z k=僖(砂,乏,h,傻>=10?(东>0?2:1):0)硈!硔&&!硒)K;稉{};硆=0;硎=礂;籊=0;糴;簿=h;也 u=砂;u.遣 硔;u.違 硒;F 丷=窑,候=窑;糱<=h;砘{乌 w=礥(亠(u,&w 逕;秖+=w 遱;穥|=w;確 逆)磧=u;俘(硓,u.砛,j,O,丷,候,邪}籓=u.砛;籋=丷;糵=候;磓=丸+糥-I(u.砛-碚 逇[禒;禄=僈(硓,0,u.砛,h)送 禟(籓,砋-h))丝(r,20,3 递;僎(剓);僎(8)硈!碾)砀 亁:{簂)僎(亁);}籔:{2,0,3,1})秬.侧 逄,6+j,丕);秬.侼,10,丕);秬.俱,11,丕)送 儃 逘>=22){秬.傭,邡 1);秬.stall,邡 1);}秬.确,13,丕);秬.偛,13,丕);秛.乛.竸&&(d.乛.籋>逗 砋<礅)秬.乛,14,丕);系<=30)秬.冿,15,3);籔:{3,1,2,0})秬.传 逄,22+j,丕);秛.佒)籯:{2,1,0,3}){秬.乂 适,22+i,丕);秛.佒>=2)秬.六 适,10,丕);秛.佒>=3)秬.仡 适,6+i,丕 遦!磐)秬.乛,14,丕)硈!磐)籪;p.具(s)硈!硄(4150))剡(硓,簚,p 遂 伇=磐,剔=窸;窸=乤;路(糉<=235&&!硄(4750))剠(硓,簚,p,丕);窸=S(乤,剔+磐-伇);窖;E 乷=功(硓,簚,丽,p,d)硈!硄(5470)&&絩[56]邱 紂[59])逘>=8){穼 逈={-穓};E 亯=磐;簼<亯;砘{緼;砽;路(紙||簿<3||簿>=砋||v.亅!=籊||v.些!=砺+簿)筈 f=硆==籊?礕;秂[f]<逗 禿>亏[丂[f]])丂[f]=j;}窸=乤;路(碟[56])籔:丂)確>=筝!籙.砾.介&&(j==乷||(碟[56]>=逻 禿+.14f>=亏[乷]逸{粓 邤;碉){亲 偺=籙;偺.亘=k;p.亿(偺)那 磐>亯){窖;乷=稕;碷(砋>=2 邱 18&&碏>=速 砺+砋==碡&&!硄(6600)){窸=乤;路(刹(p,硓,簚)){窖;乷=稕;碷(砺>=偮::倬 逛&m=偮::乶;路(磐>64||乷<逗 乷>=磐)籪;m.n=磐;m.丂=乷;m.侉=箏;m.么=砺;簼<磐;砘{緼;砽;Z b=砆;穻[秱={E(禿*1e6f),r.介?4:籍?3:!硹?2:硆==祩?礕,
硆,祩,砸,粷,粬,箁,秖,E(穤),v.伴,筅}逳 x,邡 禁[硜;}乷=偮::剐(砺,碏);}乷=倳::侣(磠,乷);偍::丿=磐 送!硄(6260)逘>=20 邱 175&&碏<=粘&&禈(硖[乷])!=3){窸=乤;砀 q=0;q<2;q++)秛.傆[q].竸){N 侶=O;磼=d.傆[q].r;簼<磐;砘{緼.砾;秭.两==硆&&v.G.硔==粝&&v.G.硒==粜)侶=丒;磋!侶)丝(r,27+q,丕)硟(磐>偍::丿 逤 俳[乤]逳 亏,偍::丿,俳);窖;稕;举(俳,偍::丿,亏 递}乷=剢::侣(磠,乷)硈!硄(6260))乷=兔::劢(硓,簚,丽,p,d,乷);++保::僟;E 傔=硖[乷].亘 送!硄(7360)砮 m=侷::何(磠,乷,侷::倗{.18000000f,.45000000f,.18000000f,.30000000f,竐 遟});乷=m.j;傔=m.瀄;磋!硄(7870))僤::何(磠,乷,傔,丈,僤::冑{47,.030000000f,.200000000f,.110000000f,.160000000f})硈!硄(8200))冖::篡(磠,乷,傔,丈,冖::佾{47,.035000000f,.040000000f,.100000000f,.100000000f});砡=乷;Z 乮=p.傺(k,竭);丈.亘=傔;Z&乁=粥.砾;路(乁.介){丈.俤=砺+6;丈.傣=乁.仦;路(粹)丈.傣.y=-丈.傣.y;}丶 丈.俤=-禱(偫)丈.倆=兒 逅>碟[43]?笨;Z&仗=粥;E 兖=笎?紂[55]):礥(兖&&仗.伴>=逻 仗.丕.籍&&仗 邟>=3){丈.僝=砺+仗 邟;丈.先=仗.砾.两;丈.倸=兖;}窯;磢 傈{丐 伸{粡,u=0,w=0,互=0;V 乛[7 逩;D x[7][磗]{礡 勸{粡,乴=秅 丂=-8.,丷=-禣,二=-禔,僡=-3.,侥=-8.;丘 俽(糀){礇=砆;秼=砋-砸;簦<第!硹||祙<-36||磓<逗 砸>24)K;E need=令::糗;N 人=T>=need;N 乪=祘>=28&&禄>=-45&&磓>=8&&祙>=-10;箭=S({祘,禄+85.,磓*2.3,祙+笔});n++;乴+=人&&乪;丷=万(丷,乊 逎 侫=(粄-簽)/亩,仓=綒(三-絶)-1900.)笥;笸=.0013*邻-篞,410.)+立*絖-篜,禤+立*丏(磓,這 210.)
+.18*侫-.20*仓-.024*砸-.56*!人-.31*!乪;路(乪){二=万(二,F(T-need));僡=万(僡,侫);}丂=万(丂,丫);侥=万(侥,丫-祤*仓+.6*侫)硛;七 件(粆 丼&t,碅,秥)J 邩;砀 乡=0;乡<互;乡 邛{碿 y[礊;y 遭={t.秞 邂,t.秞 邝};y[w]穹(a.碌(硿)};籕{礇=粛;Z d=磵[磬;V 乀=硉[礯+硉[w].v;竼(祻-粸)+祵<I(祻-硉[w]硢)乀=粭)碙 v=乩(专?严(乀-祻-穠 遝:d);y[秒{-粃}硟(窳(y)>=符;七 丗=競;丗.义=碏;丗.俟=s.俟;丗.硸=粹;f=丗 進 f;}丘 僢(砄,礝,J 仧&丩,J 仯&偈,砈){稷=乛 适;礇=糛;Z&h=籨;竦=偈.q;F 乚=砹==硠?(b.砪>硠?碵:砻:砹>硠?碵:1.;砉=縙;D*f=礫];E l=籼(F y)逍 l>=磗)籪;f[l++]祠(y,笡)硊;Z 乱=砰(禑,F 処){M(砶/処)逃 破*乚/処);}逃 砋/窓;M(碏)逃 互)移.久.世)移.亢.乵==u)移.亢.专)碢.仌*.09)逃 b 逹/6.)遄 a,砍)遄 乛[0]紧;乱(a-乛[0]紧;乱(q-V{亵,三},亩)遄 祻-q,笯)遄 h.禬,礖)遄 穠,225.)遄 h.v,225.)遄 籇-q,種)遄 籬,乍 遾 c:{j,5-j}砮&r=码[c]遄 r.p-祻,碭)遄 r.v-穠,禤;乱(磵[c-2]紧;乱(r.禬,竒)磸(r.p-祻 郀 磸(r.禬)礓;}七 丛{籖 瀥=0;瀥<2;瀥 邛{七 v=件(s,丩.丞,a,瀥)硈!瀥)丛=v;稛=v.p[w];Z&G=v.b;乱(砦-q,祖)遄 穂,窍)逃 乃(v.p 遭,G)硪(乃(v.砜,G)稠(v.砠,G)硪(I(G.砛 遉/称)磸(砦-(祻+b.砨[互]+a*硶[互]))/竕)籲(v.p 遭.p-G.砛)-窒)/85.)砞(上(砦.砳-1950.)/礰 遾 e:{j,5-j}磰 五=砦-v.p[e].p,瀡=穂-v.p[e].v;秉=万(1.,I(五))砞(d-云)/550.)砞(瀡.x*五.x+瀡.y*五 逞/(230.*d))籲(五+瀡*砵[祶-云-硩[祶/磷 递}勸 俭[4]送 丛.T>1){筊(丛 邘 乂=私;私=O;Z 俽=砰(硰)逍 紙)K;N 习=籊==w;俭[习?1:0].俽(丛,r)送 习)俭[秖?3:2].俽(丛,r 递;倂(丛,丆,u,俽);私=乂;信 遭.侯 邥}碝&t:俭){M(糠(礪)*箙)逃 糠(t.乴)*.55)逃 t.丂)逃 t.侥)逃 t.丷/210.)逃 t.二/篓;M(t.僡)籜 k:{3,6,9,13}砮&z=丛.p[w];Z c=砦+z.砨 逅;F 磮=1e7;砀 e:{笭})磮=S(磮,I(c-丛.p[e].p-丛.p[e].砨[硧)砞(磮-云-硩[硧/種)逃 c.x/三)砞(c.砳*乚/笯)籲(c 遉-硩[硧/亩)笄(乃(丛.p[w],丛.b)硪(S(b.砟,h.砟)礔;M(万(b.砟,h.砟)礔;M(上(b.粖)/亩)送 l!=磗)籪;}丘 剕(砄,礝,J 仧&丩,笺,N 伝){u=秎;w=祦;互=碈;系<互+4||砋>205||紜-第!m.从||m.亅 遲||m.些!=砺+互||(互!=遃 互!=3)稠(籆,砂)稠(籈,砂)||丩.下)K;礇=糛;竼(祻-籇)<830.)K;Z 亻=丩.糩;乛[碣=遆 亻.碲(亻.礋;砉=縙;秦=码[禀 五=祻+穠*2.-碨-磝*2.;V 偞=邍-五.y,五.x}硋(偞.x<0.)偞=偞*粨;Z 丝=砰(碅 逛 v=邮 a,砍)籸 箵<n;l++)祔(v-乛[l])<笔)K;稏>=7)K;Z 丞=丩.丞;亄(糩,v 遂 並=礤 瀾=伫(s,丞,並)送 並||瀾.x!=丩.丗.x||瀾.y!=丩.箅||瀾.vx!=丩.丗.vx||瀾.vy!=丩.丗.vy)K;乛[碣=v;祭 乏=邍 11100.,三}-祻-穠*郂 逖 乏*絛(偞*絛(偞*(-砍))逖 严(五)*絛(穠*(-.43))逖 严(f.q-祻-穠*4.)*絛(V{28.,b.砪>三?-28.:28.}硋(伝)緩)僢(s,m,丩,f,i)竞 侜(砉,砄,仧&丩)J{確<=穎;確>=n)籪;亄(丩.糩,乛[硜;丩.禮,丩.丞,丩.下)硛;}丢 傈{仜 令::亳;仜 秀;}丢 傈{
丄 J 丳<128,24> 佀(U"Ⰱ񄰽񹞎󄙓򛑞򑭶򼠱咗򂜗𰤁𪬸񆊙󾓌𺠅𪋾󡧪󖦪򀯐󗘧􄹋򧃜򌲵񜨱񭳶󹯮𠷊򵜚󖝎򱫗󾕱򠖚脞򃃘񹬬󱮕틶򛥇񬻱𞼿􊞈񺜫􃆂񬴉񵝒򢻚󕀚󟦕𶱇򏠘󥧼󽍐󅾘𭇣𭻩񏩧􅨣𶁨񭒃𾉷񵭇􋛧얓򃎙󒚇񖑢񄬟򆍿񼸹衦𨛇𝜲򞖝􊹓𠘤򧉦񱶡򚕰񛕝󕮬񡪶􃔺󴚖𢁏򟀇򸡛􇝴򊗆񕺱񥵥󘤗񦷟𳕺񮦪󙠹􊩓󽵪񿄔񮎆퉷󆴤󻅙򾣗򉥎􆹽򚼸𖖟񢾚󶯈򉔭򱓋𠜊𞒘񯅁񱄳󹡕󲂯󝄃𶌮񱭇􀘌􁗔񩳀񧡰󭽻򾉨񦿤񇘊񁈘􉃄􅸃򂑈􀒣򨘨񵎜򘸞𷸖𙋹󡚗񐏱򇶙𚭌󻲠󘁰𐯚򚣳󧰹𥁋񵷴󚃜𕽣󊆎򬾝􉟑𭎴󀈮󹠻򘨢񔞔𙏤𝢠󃩡񚵃򾠱󏢜񯇔񛀽𯯀ꆃ񷩀񈌵򋝗񓷾󞫃񽣠򕽛󓮸􃴂񙑂򺷰󳋣򐺯㟧񨪜򛏇񫣈󞎖󔨽򢭶򝁾󓀋񤈍󽼢񌸧鑖𝗣䰒򭈪敡񈠵򀋅򪉘򪌻𗊇񶡏밑񫞷򴍱񨣱񱵝񳩗󥚸򰱁򴣅𪖙񸫆󥵧񹰧񅓩󼆆򻎣󹸝򉈝𗫧񍤖󛗵󓍄񃚨񉀨򞲎򹿓񾒆򱀟𢃟򉭀񅦎򣜔𙄠𖅚𼍤󔕍򂾮󧊢󓅡󬜄񽴥󡦥񃲍򣵌򘒌񺠷򜱫򝹕򚕙𒙈񋀶򮕨􎬧򙝃󨏡𡈰𻊹򅟁䒷󆺮󟌳򳠉򇏧򩙈񫦮򢜗ꌖ񃕲񞲎򵰭򹗊󶶅𠊋󚏣󞿻񾭚򺭼򖮪򪏘򶯱򸰝𹏪𠜺񔇂򭗅󽾄󋬱󍀡񩇆򬟅𒅊󶲢򹤅𵄀􏝛򎈭񯃬񸂝񟽿𲾎󋰏󽭍񷢾򔗈󆰖򖈻𽤑󅰑󢠻􄚊𙊈򻜥𜈈񄈅󶊮𶼶󥽐󩊪􋷓􏦶󒚋􅳝󼊢񇰕󅊨񱬚󴝮򷵔򅳨󏬓񀿣򳸚󪗍󰊑򍤽򅯕𑩃􍕾񺊛򗪵셻񴹗򖠞􆊾󋔨􍀽򝊁􊌬񯾉񎙧񴵯񐺝󷯿򦻼󱀧򧊘񶛛󰇥󒣿􃳩󇧱𱄖󃞓􆉑񜇇󹸍윗𒥄񗣿𐌴遮򶪤𙋃𔳍📤牪쥸󉐠􅄙𜢉򢠹􆽐򌻗񁵲𳔖前򺆜񘷿󞑧𜂁񢟢𭉋󓺱񉬊񤑂󩑇񑿿𫍂򇚀򑓬􆡪󭷴𥬇򰈋򳨎󬕡𜴵󀊳򉄪󂨉󜐣򬩶󹂧󟾱󰫘񌃵񆾭񁃟󭁿𨕎𨘯󿝰󓸏􉹪𹚝􃆥񐢦񳜢𨅨򥐅󖮆󾜭󚻼򟘫󉲙񼥙󐳫񷨊񝕃𫱤򺸭𿗒򾴹󇛔󲵃񮮽򟁚񐧺񉽕򛶟뾏򕈇򆀟𢋷󞙷𠖢򑀘򂥑񬙡𪘋񥑵􌱕떲ﲙ𹣖񉟝񁐊򙤁񻆚񤦗񻀂񵈰򗰖򏰟񟆅􊛱򑫄􊌼󋊊𓘙󥝕򆊫򫊬𺂎򀢆󹀝𛻚񅫮򞹕򔢎򜹧𨱽𶇾󍔲񪉹򕛮󥤄񀮌걊񱁓󓴙򥎹𬎂𱛠񧒉󚋴󧪔󺇷𰪛󣞣񺿂햮帷񐴏𾂴󔋛򂳮򧼯񗹛𑯖󫮫񲶾𕷓񫠡􍠊򄇳򐆦𬒞𗮧󾄔񎞚𝺳񺸁򝯽񬺛񕿙򘆤򬰗񼫝񯤐󽌌񚀰󱃷󧵛򙺭󺓋򰽸􏣽󔋹򟈴󭅺񾐹񠍬򵟝򕷴󃞖򵳚񗀢𠇁򵌻糣󖎡񲟭󍛓🹱󝑈𯲅񸰳𖁏񱒉󿭻򆁿񝎅񝙽򼤛񢇭𠥖򮄇򂂫󃡈񉓥򱅳󔥁򆿠񪐒󞠖󌱱򋰓󄿴󨁶򆰯󸅡𯩪򛏦򔬟򾠚򃡸󗹿𦳔𴉧􏅭򄟍񪠺񊞅򻕀󦵓𢡛썫𗘴񶈇񙛎򮁎򱇮򥏦󌏑󵇗ﯻ󁾨񉎸󻎌𸚧󆘪󓎑񺹈𸚛󫉟񚄻񚅬󃇃󤩢􌬎󶔊󃡕󶬠𷨐񱕓𛬌짽𡜬򜴭񀧫𓱏򉣈𡷺񙭂􄈫򛷝񉆃񝸯񷡢򁬹񹭚񋥴𰨚𥸺򅏣𱌙뺍렭򿸪뷥򒂡񝅫𳙶񘺿🫏򅚾񴒷򹰁򁠋򪫺򚒞􎇊󤕅򦹝𽽹󳅌񝄟񄘟񈔉󿣉򪏮󾾝񪚾񺦄񼤹󎙮𢻃歫􍷱򷬢򯜐󍛰󞈹󋹋񤀺󎩑𹄀򮣠󯴹󶑘񁼁򴭉񑙃󷹵񖛭𶡗򱻄򥽶󀤳񕕤񞅡􍶤񍣣󺛯򽏎󅜻󄗼򍀻񬍺򆴺񯲾𕩔򖋣􈘛񽒤񩷋𯼤󓫸򧷷􆈰򵯍񉤫􅘤󵾐𢊄󳌊􇝲䓛򬕿𧊚񛍌񾟹퀏򿜣𗑸񑘆𕠺𚆫򛭚򖛜𣕟𰜔򧤓󆚝𽗱򧺌񚘇񤪰񺚷񣁪򨻔𢽡򪾨񬵚񦧒񮹪񾵺󃴏􏩦뽫񜭳󀉉򚀵򕵎񗛖򈟖𚠚򞐫󏥋򛃵򥤯򲘆򞚄󞵎𣈈򛱡烦񶟫񌳥񙯷􌎨򄰴𽅣񓶍񎱒𡭪󛊽𚾷򷵞򈿎󣵋𺓈뤺񅣱𜇉旻𮔋񴬳𴞦񹴋󒚠񪺟񛗺𴽈𒐊񬐷񻏝𳾚񴵫򽩩򜎷򐤗𣙒񮤀򞎏򋸎񡭺񵠣򾥔𬀪􇜸꧀󗵭񤀥򖄐󒲵񎪢񱼇𧽈򧨬򁿓󲂍򌿙󌎰𤊑򖍫򪠕򰧶􋅯𶃍󙤳𭚙򿌖𹲍􆜭󁸪𗍦򫴮򕚐򸍸𦥷񍢥󎂽󍂃🯼񅟺򍎬򣛠𒡞󉃉鸁򐭝쮢񼼲󓽑󁚴𴗦񠔍󴾮񞵬񃱥򲣼򩤩񤵦𣄗󺝲񷍬񖝽񹣌񙑂𔦄􁖢󀑅㏫󯱛󷺔񋧁񭘔𩭷𗤳虹𫧣򚵣񄡔򑆧񎓈󻠫񳺕䁒򐹌񅅊󋽲񑉰󇏅򶤐񐇯󂜷骂񳨯󺋲񼶕𘍍򣰮󏌿䑭񰸵򏆫󦖃󁂯񜐾􉝮򮲾񥦽灲𓲻𘢛󲾎񗨶𹞹𾷌𓶤󇺆𹦴󓌄񢰉򪐴𮬸񎱹񙉢񂲋󪏦򢉳񱴣");
丄 J 丳<24,16> 佁(U"Ⰴ󦁑􆭌𞛵𦁘艃򺪘񦽍򞰹󺶣󄼁𦩱񀩎𚎪𗣽󞠥󇧐𺊖𿑢񺟗񗔭񰑡򥰙󽖞򘘬󿎦򺦇򂠲񄤉󥙥󇍚򝗾𓡊🳘𡾇񍂝򲨚򃒳񂖎򶈃󞖷򗙝󚪨򸮓􋛴򅭱񖎧򐅖󲜨򊇨󍂩𪃢󔓵󵗃󶿚󣘙󸿻򲸔󶄣򠥇𢚊脷􅂓􁟲򬛇𛛷󟌍񎭬򻄯𹷷򇲉񫛷󒡵󏖳򲙑𤝯𭉃󅀑񟺀򚱐񀥀󛅀􁢢룇􆷴񉗪񲻚򪧏󻣙񛫞򺙙󜓈򑨬𡱛𩉆񛪭񒷘𳃕񥃎𿎋󩞋񢐷󫥽󪐸򬶻򺸏񟊰򤴺񚧓񚵰񾄸򀒠󟇼莥𹲽򺹝򃫏򁳑񚵬򁲟󄖜𘋐󦙍򙅮򈮗􏾗񮈂茣󃨞𨁫󆿚񩾗񛱐񧚁񢪊󖪵򔊼򧐱񐹵󷦡󢝶𓋼򹢚󟨂񒮖􁅁򀘪񔥗򒥏𹩸𑩤񅿳󐝰񄞟񎞷􇪿񚻙󌕣򣆋񑾺񬿒򐕟㩹񓢠􂿌쯝󫣤򝥎񺌱򖋩𒁘끅񍠋񑳾򲽓񲴧򎮼򞒱󫒍򡬎󲋄𑙲󭸺򷸜􁯫򃨋􂗠𦢯򾐣󍰦񵏗𗚈翖򙝻");
丄 J 丳<16,8> 佂(U"Ⰳ􄾺𸻾񽕅򛀼񡐷󁭘񒢙󿬒򹰣򹤒񻦑􈸩󟹧󔷺򀌝񡚉򈼣壿񱚎񖙯򌪪󚀚𹣂󧳹𑘗𨨇񯳇𠠪𳖾񦬕򳮆󻨟񽺜񙆓񖏮󩝴𞛌󒖴𲽆󺦘𳀬򢘚󆑲򽌱񡚝򄅷򂳥𗝭󡜰񊞞􇸒𚥞󜕟񾸀񦚶񠠲󡶕𩢃򠆐򛡫㩿򠱴񎘺񏳕񽦩򇑁񁩉𹖋􀤈񎋍󪔙");
硯 倌(糇*z){砷 a[穘,b[秈;粽,究;类,z)絁 丫(硾*z,E 佟 逓 秙 逯)+.37f*秙[7])-.58f*秙[竘+.13f*z 逇;磢 傈{硯 刼(砄,予&m,仧&丩,笺 逤 不=.0500000f,买=.0200000f;E 劣=1,佟=2;路(劣<逗 秎<逗 秎>穒;系-碈<8||砋-碈>遨 K;路(碈!=穒;伸 l;l.剕(s,m,丩,f,稧(窄<2)K;D 丿=0,乫=不;穼=0;簻<窄 運{碰=l.礫];砷 z 逼;窊&&((l.秠[52]>.5&&x[52]<竿||(l.秠[53]<.5&&x[53]>竿||(l.秠[68]>.5&&x[68]<竿||(l.秠[69]<.5&&x[69]>竿))与;倌(x,z);箫=丫(z,佟)硈!i){丿=q;与;}D 伀=q-丿-买*I(l.乛 适-l.乛[礦/筬;路(伀>乫){丂=i;乫=伀;碷(丂)l.侜(丂,s,丩);磢 侌{丐 仟{穻[礊;礡 亗{E 丰,T,仑,b 逋,祣 逶;空 逈[3];仟 丛;礡 冒{E 伣=-99,丰=0;禑[秶,乆[秶;F 亂[秶;丘 傎(粇){N 佯=伣+1!=碈||侒(遐 丰=佯?0:丰+1;伣=碈;緔{碱=硉[i+2 逾 瀡=砫*祲-v 适;v 适=砫;路(佯){乆[祋{};亂 适=0;}丶 祔(瀡)<2401){穮=穮*.68+瀡*箘;窰=严(粭)}*2.-砧-砫*3.);亂[祋.74*亂 适+筛*(东.x*瀡.x+东.y*瀡 逞/砍 逬}亗 倛(粇,J 丼&乐)J{亗 s{丰,笌,簓,{f.砐,f.砎,f.砤,f.砒}};緗){碱=f.砏;E*r=籁;篦=E(籰);r 逊=E(籛);篨=E(粗);r 透=E(籧);r 逋=禃;窊<2){s.砝 逇=穮.x;s.砝 逊=穮.y;s.砝 逈=亂 适;筂.礫*2]=乐.砝 邂;筂.礫*2+1]=乐.絝;礁 s;}磊 稩 刭(禧){稩 z;z.丰=碾;礈={粶[0]磇(砂[碍};z.u={粶[2]磇(砂[祶};緞{祅=籦];z.砕={遆 砥)綦(砠)},祣}礚 z;}秩 丞(箯){丼 t{};緔{t.砝 邂=磅];t.絝=磅+1]礚 t;}礹 仫(箯,J 仟&n 逓 糁(禁,秔,低(禁))逌;}丐 伐{稩 z;乗::乜 丆;侬 伐(禧):z(刭 逷),丆(z){}磊 N 俚(禧,J 乗::乜&t 逓 祬||砋<2;}秫 傪=3;}丢 侌{仜 P=乗::Q;祎 碇(P a,P 祡 碧*砐+硿*砎;}祎 依(P a,P 祡 碧*砎-硿*砐 邆 儀{D*f;粡;丘 位()(稘){f[碣=D(丙(x,碑;}丘 乱(P p,秉){(秮)(砟/d);(秮)(砪/d)硛;祎 凧(P p,P b,F y){P u=P{0,y}-b,d=p-b;K(d-u*丏(碇(u,d)/万(1.,u.祽),籑)硌;}丁 P 乛(箯,砈 逓{F(磅]磇(磅+碍}窪 傉{禧;J 稩&z;J 乗::乜&t;E c,k;P q,g;傉(J 亗&焌,J 伐&o):s(焌),z(o.z),t(稞),c(窹),k(筄[c]),q(祌[硧,g((P{0,硠}积.丮(砻){}F 礟(P p,硅,P a,P b)J{秉=禣,e=禣;緞{P u=z.砕.祓;確<2)u=u+(j?b:a)*(碫 逡-碫[穃,h-傪)]禉 不=(p-u)硌-砍*碫[j<2?穃,h-傪):h]+万(z.砕 逹-h,0)*禕;
確<2)d=S(d,不 邙 e=S(e,不)礚(e-d 邗;}丘 乙(碰)J{乗::俽(礑,x);儀 w{x,稰}糕/90.)糕/440.)途 簗)糕<=72)糕<=36)糕<=筨)途 碾 逌)途 k/禊)礐(砋-k-砭/筫)/窤)礐(砋-k-8)/36.);緔{w(s.砝 逇/砍)途 s.砝 逊/砍)途 s.砝[祀;}碝&p:砦){P v=砫,东=(q-砧)粉;穽=碇(v,东)途 v.硐/330.)筭/筥)途 依(v,东)/筥)礐(q-p.瀠(4))硌/笯)籜 h:{4,8,12 遇})簻<8 運{P p=q+P{(i/2-2)*種,(i%2?1.:-砻*(h*70.+窎)};砟=丏(砟,乻,仁);砪=丏(砪,乻,秹)途 礟(p,h,{},{})遦 穨!=禥)籪;}丘 丧(箯,碰)J{儀 w{x};P a=乛(m,0),b=乛(m,1);w.乱(a,祂;w.乱(b,祂;緔{碱=籤;P u=i?b:a,v=砫+u,r=(q-砧)粉;Z 丬=v*.90;w.乱(丬,祁)途 碇(v,r)/祁)途 依(v,r)/祁)途 碇(u,r)/祂;w(依(u,r)/祂;w(碇(u,g)/祂;w(碇(u,砫)/亪)礐(v.硐-砫.硐)/砍)途 v.硐/乻);P 価=砧+v;簼<10&&丬.硐>1;砘{丬=丬-丬.紊;価=価+丬;丬=丬*.9;}w.乱(価-q,礙)礐(価-q)硌/祖)礐(価-P{祁,硠})硌/箥)途 碇(u,(砦[筩].瀠(2)-p.竻(砻)/砍)礐(u-乛(筂,i))硌/筬)籜 h:{1,4,8}禢 炈=碫 逡-碫[穃,h-傪)];笼=紆.祓+a*炈,y=砦 逊.祓+b*炈;Z r=糢.祓,v=砦[筩].祓,G=祌[S(h,礪)];碝 p:{磩}){w((禬)硌/祖)礐((p-G)硌-丸)/礰)礐((p-r)硌-云)/礰)礐((p-v)硌-云)/碽 途(砟-砭)笥)途 上(粖)/竒);}w(((x-y)硌-云 邗);稀 乏:{3150.,三,4850.})w((S(凧(x,q,乏),凧(y,q,乏))-470.)/礖);}P 伿=(砦[磁-紆.p)粉,瀡=紆.v+a-砦 逊.v-b;w(碇(瀡,伿)/碮;w(依(瀡,伿)/碮;w(碇(a,b)/硏)礐(a+b)硌/筬 遾 h:{4,8})L(P p:{q,q+g*礰,砦[筩].祓,祌[S(h,礪)]})w(礟(p,h,a,b)-礟(p,h,{},{})硋(穨!=96)籪;}丘 倉(箯,E 亁,碰)J{筌 乕;儀 w{x};祏 礮 俶(碯;礮 f=俶;f.bx=粣;f.by=紺];f.bvx=砂 逈;f.bvy=砂 透;緗){稷=籁;f.px 适=禵;f.py 适=a 逊;f.稽 适=竨;f.稾 适=a 透;f.cd 适=a 逋;}Z 丅=砰(砉)篪{秾.px[硜,秾.py[硜};碙 丬=砰(砉)篪{秾.稽[硜,秾.稾[硜};碙 G=砰()篪{秾.bx),秾.by)};碙 ok=砰(糜!f.cd 逄&&(禾-穾).祽<=穕;碩 中=秅 争=0,亂=穑 稐=O,久=O,亡=O 遪 10;磈)礉!中){Action 亻[礊;P b=穾,焎={秾.bvx),秾.bvy)};P 伇 逈;緝{P u=乛(m,j);磕>傪){P 乀=b+焎*2.-禾-笛*2.;u=乀.籮);}亻[秒{E(u.碌(u.碶;伇 逄=笛+u;}籕{P 乀=j==c?(b+焎*筠:P{万(乍,砐-硏),砎>硠?2250.:5750.};P u=(乀-禾-笛 遧[磬[礦,F(s.a[磬[碍};亻[秒{糪)}硈!稐&&ok(j)&&亁){P to=篴{-5.,砎>三?3200.:4800.}:窜?禾+笛*4.+P{-礖,砎>三?-磷:磷}:丅(5-j)+丬(5-j)*4.;P v=(to-b).笜:窜?綃,筬,丸):綃,祵,筫));亻 逄.kx=-E(砶);亻 逄.ky=E(破);稐=丒;}}Z res=f.乡(亻)送 res 遌)中=res 逌?1:-禱(!中){久|=(ok(0)||ok(窟&&!ok(2)邖 ok(3);亡|=ok(2)||ok(3);緝{Z 瀡=笛-伇 逄*.9;F 主=碇(瀡,(穾-禾)粉)送 上(主)>上(争))争=主;亂=万(亂,(礖-(禾-丅(c))硌)/磂)硛}磕 逐||h==4||h==7||h==碬{P b=穾;w(中)途 久)途 亡)途 稐)途 砐/亵)礐(砎-三)/3300.)途 f.bvx/乍)途 f.bvy/乍);緝{w(((禾-b)硌-丸)/1300.)礐(禾.x-砐)/竒)礐((禾-丅(筩))硌-云 邗);}w(争/篖)途 亂)那 穨!=遨 糝(硊}稳 侌{篈 仃,E 伃>硯 伎(J 丳<仃,伃>&m,糇*y){m.仂 砿(磩);令::亳(y,伃 递
丄 J 丳<256,64> 剖(U"䣲񍑿󶆆󕔢󸣭󀩜죙𐯈񠄳򩞕󙁩򒡗󰮠𾕑𢟜ェ򙾕򯭔轌𚞲񓎰𗰦󪃓񴨜馎򃶹𜑇󥭅𮒀񄰪񙟠𴋗󺉕󆭕󐔡򋤰򾈎󬴃񦙦񦀩􄋂񮠷񶿕񳒳󈜇󷖼󽥓񒥿𩕈񚢟򤢪ꕦ񒾞񥦡񳇒󒵝򞧏򮒞󚧼󩋗򡡹񭃵򘧢ꢋ򍓎񆪣󩝪񆒳퀉񯙶񑭆񤬪𾯧󲟓呪򘃸󇌲𗫾𒔄䏜񶩠􉉿􇄟􃑐􈳸򶮪𛑭󧃥𻆸񽗉򼬘䤑𥀼񽸏񃁟񧈄񔼑쇋𓮬򸺗𭉨򡨙󄍨򃃧񷑍䬄򕷤탗񞒛󪡌𭸑򡟺㉵𪑬𖻕񢩰񥲛򠈣󕟝󣃞񘌌򺄦𕏆𕻆񦘓򦉦򧆇񍔜񒬟񴝍󵆶󿬅쥊񽢌􇋷𫺙󠣲󟂝򸳚􊃋󷐍􆇓󣗶󓸯娳󠨾𑐮󒍐񆪢񔔊򇊈򉻭񷉀񆛟𦕰󦥠󾳇񀏅霨񭃇􎚹􇗢𛒊񫹹񺱵󍲷򏥀񷸜𽿊񄈔񤛐򪨈𭅠󅱰󔄃򦃨󱺪򈶈񴩱󟼱󱝌𱀚򤰲򞰖򈅟󯉌񾯂񒘱񯳩𫫍𺭪󦘥񁼛񠠣򹄞򬲴񈀡򡧃󪳕𪇶󎹑󉡑󼕷𼗧𴟠󣼌񄖶𵝿񀂨񴘝񷈳𖘋󲫢𲑏􆈤󸁘򠻗񆲊𳍲󿾦񍡷􃇽򫚭񔏲󳡃흕񍂾𷀞󡶙򙇉󸘪󠡓򾈶񘂗񨞐񌢵񮩤􂻜񅂟􁵷󟨄񫺓𨸕󖇎􂃽󱝈񜮭󯃮𾶥󴼈󼦐񎰺񣲖򗉶򯭹񔄼𣑥𴟥󼝿򆽺󫡱􎧁򗸝򝙞񺠒򳏿򌱖󉆀􍿷򨪖񱩦𒈑𴰏󨴌󳩙󠃐񉞂󼦼􋰇򛀎󈩰𚮰񸓹򧇹񩧣𓾊󜩼𦟿𚡬𘣘񙣓񒢓𔀙񫇣󗌵򽂐𺶧𵸌𱮑󬪾񅎡򰳰򰉄񼃱󰱍ⲱ񓩚񃤵􊨹𞥬󘬷򻬿󹨃񡼧􏎻󃻏𳾡𲦵򽷔񹛑򏝊񘛦󜈻񩒽򌆧񀷧򖼈𕬔񣰪󒫀򏡜󯪭񂸮𰻬ꙥ񕅬񑽚򋸿𞃹󠄫󞗉򘳦򠂞𕝴󕷆󃅯󕄗𸧚򕿛򗟧󚗺񳁓񹹓򈶞񈡜񊾒󰥔󝀅󛟬󇛾򆴋󆉉򮼋񋇍􋫧򴌩𦭹󮰋򪮆󫝓񉮇ꪭ󂅣񋊼􌻂񝼀󝘇򦿻򃍝𚎸񌲥򒡮񱯰󐐥򇹏󎖬󼽂󛓡񶑉󓓤񾖩󈗰򽤅𲑑򃼰򑍕󋬍󌨖񢳼𗧭󂓺񋐅񋺣򣼼򵄢򉠷𶉽񛧎󦤤𬌓򶄈󳺩󗕩񪥛󆢬𚸾񼏃񒬑񅧷𢰼񆫝򑛽򐿀󄟮򧾶󧇆򩴲󎠣􌐚񲒯􅷕󹳅󉚈󲀐𿻈󥲦񌝹񡸿򹌐𯅣򥇇𘉰𡰏󞦏󷉞򉴻򎹕󛸹󅒋򧒺򃙂򦔷򹨞𘔖􈳤󓕷𪻳𶅥󔧃򅂟󙰓󈧊󭃙𦻘󧄝🙕𧲝󱬌𓻧󢈦󕔀򉠆󹸩󖇡񺝲򇸻漦񫭯𥾉𷓚􃞎󠛔熎񪤡󨈠󯻃𙗫򱅥񷩅񆍍󨶜𼘭􏃛򋓩󴠈󘖱󟪪񊧺󓭺􎣉򪲥󭈎󕛲󑾭񮥌򃰨񠇐򭙐􉿚򓓯󕱫󅡰񳙀𺿦󱁱򥔭񹜁󖚶񎰲򓁢򌔰󫸤򟥱񼳻𕥲򪄾𽭉񬂩򱝸膗񚣜􏕑𰾤򘹐򘣻𐏹𘞚󹺟񒜆󵷊򱅦򀳲󸔘􈕏򚬩𫝊𡖃񞲟𜓗𾔑𝁿񼅡񙠸󳡤򀹳򟙱񔮿񙁄􇻠򝗲򈛼򅠹򏋼𽿪󴋀􄗦𠚒譥􄲒񯚨񰌿𖌗򌦭󘸧󷘒󶋒򾕰񩨃잗󌍄󓫨򊝕񜂅𪱙񝲼񰢩񣜤򥤕񗥄🫭򣥃񄱃򥮋򣥸򛃌󋰶񖷛򵆵󾈓󅌆򖡢󞸢񏪷񲕚򾝔󶪺񁽾􁦙񡚅񍿇󔐖񜵝򸾘𡦄򠗳񋖬𚕳􂽄񦲝񩴉񑧾󰑺뵫替􁘚𽒳􍧏𮎀󁄨𨔝󔭳򀵋񽕡𺚮𦋿񯋗㱻𩛖󔏄񬵤𦮣󞺝򜖍񍔘񒒯􀵎𲷘󕛍􂡩񿊐񑴮񅳒󕸇񸴂򥧥𚰘򶈺􉖜𔪓󸁅㕃𥓃󏕮􊄃𪫊񋑭𨮶𶥎𶑐򫚗񱒱􏊝𑰃󯶿𨛌󩄁򊃄󵧸𑹕򉷀񡔟򁣂칢󩀗퀁𫅯𮋆󅥦򟁥𗊣𰐃𤱉񎭾𲸷򳁆𝭰󮟆򰴲񢽹񣺟󔣯𗧬򖟗𸁔򮮇򮧧򼂚󥹃򖰒񙦏򾜱𾗹򼛏򤜾񕑉򁙼򪸪򞨋𼱵򦴏񛾩𩒊󹿭񮐕񘵩򋙧񺓅򐔢𔨓򺊦􏘣򔗤򵎤򋦅𝼔􁬨𸂊򦢰򭭔𤾭񗱴藺򎜒𒒟𵔾𫺝򨶥󙏱𕺈񙘂𶋰󨘠򶌩𪠖򀫎󛏭򆘚򏝾򓚅􌁢𪢻쒮󰡦􋯲󑑱񾲹򇊘𻴀󆿆񄶫􆯶񸨘蝷󶸤𴹀񜍠󄫽򲈐񐭆񩝺󫠬𳐭񊵄󪞙򒡄𦅄򗭞􊲿󔈿򰞴򋊌񲨭𒅗򌥶󵹇𺣁𝈯򙥩󫣮𔃌򛫔𾇈𵚳򲺑򆽎񱀐񆛠򖡪󋙢񞉰𫋼𠒦󳱸󙁗𷑟𥭋𦪁򘏬򠗞񶵅𕍋𹈲𶙐򫉓񲤆𪠲񔫍帚򋻋󘾑󲟘򌒰񮐞󕲃򣭗􃸈󲧣񥝘񯾅񹪬늏𶷮򆟂𱞘𛴲𜷏𴉜򃄂榥򠪮󥣃𑐆񂅒򹨹񵤰򍰵񢽜𪔣󅚗򲎚򄔽򯲲󖉠󐗄𻓪򉩸󦉥򪼇󺎽􋚦򕢜𷘫񡕒񊀤븧򷉟򡊪담񝋑󔤔􇼚𞕖򟥼򊩨񧔑𴆰񫋏𡛽𣳆󴒵񓱒񝛄񉺾󛓅𱫼񘚶򤪈󙨨靵񌜱񓲄󱐻􌹖򂽎񭆩񕟥񤈙𧥔𼆇򻤯򦇸񚜓񄛯򡖪񲼒𙊚􌀲񉢍񧮏񢵕󻻘𡾊􌡴񒻢񪿑񨶱󗳈򯳐񝚲񖠳򐢨񧞮碹򨢖󫭞𗊆𮘀񙐞𳹹󀡷񝑢񭘿񃻒섄񧂱򅶃󞠇񖪞򸺽􆓵𼼅𔷝󜧴󹡤񎣹򊪑󮊸𙏥򫶬񋱛򞍟􉔎򆨌񻬍񖂈󴞛𩍳򌠚򱴷򜁼򎱪򳦛򚱕󚮜雔򵜊򫷱󪚩𕼭􀫎𥏾󩺧򇂣񦄀򁂷􉼑󮋶򔣵􌪻񾛐򽆏񗈍󧃙󢘃񗸔󚢞񈸼񀡸򅹽򾺺񠪯󦍶󡳊𰯬𔦔􊟣𭯵𚣝񑱶󡷔򊷾񱳦􍚬𚺖򆈰󗂝񝓝𒧔󛬂󓖫򢂔󒕻󣈣漾򉘐𴋪񇺃𝙊񐻦񒏞󑸐󪾪񨃚򤇙󕽼򤅀򻎘򯺋񁔡񡎢񬂫򘶢𡻻􄱶𱶴񜠐񌷡𬦼񱑇򝘊򯵠򱅦󝣧󪅍쁵𻖕񂍬򆐫𵭏󎁞񕹇񡑠𣨗񈮟󥚛󏹇󩸋𲪥𪞞򵌶𼳤𦌍򲓑򐁩󕦍򟊭񸖩򹖞򡀩𕫕󴚿񷘞򍠜򔑼􀕩󲮉򤭓񻔏򼡽򂸏񮙺󯷘񞂋󏏑򟋈񐨶񡆅𳡩򺮽󤵲񸈻񥩛󥡏񆿄𴵥󟆵䞕򆊢񟹄񪫸𚯇򶻋򠓠􄛦򸰨򋎵𹟣󺓉򑓲󽔡𤇙󰊔񩁍󢸈󃐑􍟞򦔗򫌞򉹃񧳢󬢦񞑛𛽺󭟆𮟏񈖯򧋀򯅤󈩷򽢏򬋹񞁘򘍜𛩪󩠻򁅲󐜒񲉨񻨎򎽆󩩙󆻫񢯇򥷋𧣝􍲛񔟘򛋢򠹳􄜢񕆍񜼋򤹎􇌡򧇝򱧊󡾈弱󋦹𓴋𷘂􏔀򜔈񖂚񰤺񿰮񫒰琑󵍵􏎧􂮡󁣟󯘜󻎛򽙍󇅓􆔼𦞦򔢮𔧀𒗢󪮥󧍷򰀴񓸭𸰲𐖸螢񊍺򶘡󜬁󀰑򤡿𕃣𓰍󲼹𲙺󒙇򑗧򠞡򦏁򧶥񥚴򁵀𛥪󄆳󇔑򎅨􀏢􍝋񟔞󟟇񎕨򕘬󩌝󊉹𰳆󲃎򤣞򍆳򐏗򨒭𱭻󜚋򄦭􋲼􁑔𒖱񪾶􌃄񽎀󝁁򒓖􃲨🔾򦑨𬱛󷾫򌙘󷥴󬀡󎿑𯃲򊷑𶓡򖫱󪿱򰇍󽭕񝽹𥤭󠌯𺟏􃱅󬃶񾔅𻴆󣁟󙞳𮳡򌣈񥽡򈞸򱓺󡢴򏻶𲴂񑿞񩎖𦽝񏜤񴡧򨷔􁱞󀌌𲍅򯘮魏񽂈􏖩򅢐򖗯𫞃𓵹𩓈󱀛򝬅冪󡘽򙕷󺷹򉷯񢲿𙃹񂍖󵰋򚎥򸜢𗓔򄒱񤆠𐮆󶹽𥛼𷇻񩁤󒰌񘼸򏚎񤓄񁊽䤆񡠖󳱺񧑡򈹤󆣑򴙌򒽏򦤬򾴫󽄂񝡉􏜖򀲫񩓿񤷗򓗘򎖇񢊖񰄃􏸉󳟯񑝼񝹿򣞤󥒲񨸝񋄭񶐉򴔒񳖠򷬲񅘛􆳕򚚥󶼖򻮊󆘽򂫼򘌹򳌄𿡩𪦊󹡸𾐂񐵺𞼰󽋲򲤣򼶓񦷄񤂶󁁞񜯅񵻴񸢻𘗝񢄸󊱟􊒘򹄫񏆕񭙍𑑺򫢮󍕃𝘣󻎃򃻊􊏮󈞵򶴶򼤨򩚌𮓰󠆐񀃀񟶔󅯳󈈟򙝈󬞲񂛶󠪆󋃋𭄁𛒫󁹈󤲈񒺪󒛴򚕭񆌨񇬇󗴏񄿟񵞴򴅃񰕜󷇷񉻐􄵛򯶥􃂆􋅇󥵭򯂔񴓤򒱮󞅵𨴚񠄪󊧾񧦨󼔲򈾫񞴞󳦣񨍾󥦁𘶫񕈀𮥛񧯠񺲭􊋋󚪇𐓀񂂧𨘇񨲛􊯾񕸒󈀣񂷝򇒭񟞛񼧮񈧜󛽕򇜔򊌵򲩴򽮺񈉛𚪓󁡥󆲵󈌄𒞕󛬂𖢕񷠭󄗽󡼕𺥒󶀕򱼜򫀥𹗔󭌞򐃞򡟽󐤏򀿃񿝿󏊜𖱝򑩭񅿸𵉳򆅕󪁣򴐖񷏞񗏿򇃛􍡜񢵕򘉞󧇅󈗐򜱤񘷚󶐏𤑛􆨤𠴄񠭪𬷃𓩚񱒍󱚏􊆈𧓩򀤆󗀇𱭊󸫝󄿆𡍰򆳾񭚅𡹛򐡤󺽠񀈂񪞇򦴚󸹧󏒉򰸇󻧊񹂥󤲌𞍁𑓿鹚󠓜󡱡𷭖򋾲󋶪秣񩱈󰝯񩭆򼄸񲩚񝳆𨨯񥸊󊕹򧗛񷞦񑮃򣄞􇟏񑾰򞩲𠢹󉂺򒁤𓄍𘸀񢢝򀑴󕯀𳽭𤭧򓩓󢚠󝫮󵨛𫴎򲟬𐭿􍅆󯋦񾨷񴕰򞮝󏅌󆙣񜎽񑟢򠙼𝗇󇻓𯈏򆖊񈘐񒐨򫜣󪘘㳖򔮵󃖲𸩢𰒵𙥜򰰩򓥮򱳳𖪮􇉞񾡜󨏋󅲊򢧦𬜌򚥃򐂱󰇫ㆼ􂃏򆞚񵒪𨸟𰄞񀸬󓀋򦱋𢵉󯦄󐮉򛆽񸮧󊺙򘺸󿰢𺕲񻙒񠮞􅔎񒯙𒴩𓈔񰰷򎜎񨥊ꐹ򄤴󸊜򃞘󤦽񬘰𭳁󪽸󎵤𔾢𩬴񳑯򓜇򟖗󑍉񄢏𵧔񁽇򀉱󻲠󸑞󹎆񉛦𕤒󚷃򯚍󍻻󎱘𢐏򕂫񀞾򋷖򣪠婹󬏃𚤳󛮛󆐽󮞓񉯇񂞻򣦯񫕄𴴵𪢲󳰽󒠇򀌭籾򮈑򎹾󷣈酺񲵾񐳚񋻘񰙽񕴔򵈟󳘥񍥊򲽐󋼰򤴱񃗞񥸡񵧮󠘳򪑩򿐷򳻼󁞈𴖖񷂘򊶦򰻥񙀦󉄴򪇗뵖򡢭鯢򜢲􅲁򫌐򻗊񐶻𩿩񤈔􌷴𧏖򜶣򂉟𴕾򐜊񜪛󐑗򢉤񺢒󠕞񛁅񞶒뎬񩷔񝅰㠀񺂃𠠷󲑓񅥷𿯏󴲡񑾾𾰜񬟦񇹶󿂋𑳋𦷤񤲹𱫤㚑􈲣𲇔򯒲𩸞񕩧󫹯󒨦򙖅􆠔󯝤󏞙򁏞𬑙󺡼񈺏򵞡򍹪󏾁򿰥𖸋򉵜򍺖񉑈𿾈󡁖򥈈򈭛󸱈򡍻򮚁􉏟󲤋𜈑񫕕𻳢򊧏򓘺𘂧򦷆򭟑򲽫񴯩򿎯񕤉񓛈𥉀񱢺󽴠􃚒񙟆񓦿󿸔𞳰𢬾𰡸򧳅񉛛񖐴󧆸󏖉🍊󞟭󣵩𕟍򸒟󿓷򌄚􆵑񲧕񽡵񍎲𽑛򋴆򏙱𗿛􎜄񡎾񇻘򇸞󆍧𑧢𐷽񠯴󍬗򗭦񆑄񸁦󄗳򫵨󅪘󅥂𣨁𞷉𙵅򀒨򝀉򔚸𕞹񌱇񝚘򗰶򔱼񣾳񽙊󜶈𺘓󧎩𐪰񅟊񲥵񕪙𨤶𺔲쑋󖐳򯾪𔿧󵔃𠏠񴛈󔑔񱹛󂝚󱑂󪟼򅞡񻋉򲯔ꋾ𕵲봏󁀧𤇡󰸥𒎾򏪦񇔺򥄉󉈗򦑝񄁞񬊪񹓫񤐃󈼡󃴔񵝧򖓌򟴌𬥶𐡲򸧮󚚦󘲨򴫰񩧹𞇽򫟪򉒬覯񉼜󏬧𖛦򣣋񼮆󞂣󥼍񺸣񽫦񓱣埊򵄮򽆄񗜃򣕾򿦳𥍺󠛅򅤎󄕲񒟾🟒򥦉𛨲󬺌󳢛􃫕򼇰񢆭񘗲򎍀񘑶񓮟񑩔𧠦𸤆𸳣󎁊󚞎𱻧𯪊򋏥򹯁񪆲퀘􏮍𱺎󵹕𦴑񊸒󴐏򮂺𓇪񇬴􁃣򑾘񐣗򢉄񎺩ꡳ򳴳񨵲􊠅󦴪񳆛򝥓𭤯󭵠󰾎󆦆𷁦񰩻񁲼񴃻񾈖󧶊񯭹򇥸򆮌򼖦𚻩񌌴򳳄񅤙𬏖񁊎񥉲򇋽򥘣󟗢㴼񞋮󌫯􂖣󈨆򌢖񌃮򩭭򲦦񸃲񐳆򓅥航񇸸󀦔󫤳򧍥򱪶򱶢󩸡󟵇򞚺󌭭𼧎񼺴򽞯󘍈󩳙􅟭񇉇𞷧񕄇򱀩锁𗄰򆋶􅠒񁢇𯄆򀧢𠯾󬹶򼊙򦅍𳨭񾍕𴵉򭍨򍮠󐽧򉽋򄻢򓱔􊇑񬈡𰢬򓇍󷩸񢯇膤򆸟󙬇򿇬􏈓򾛂󒩘𵺦𰸺򼏌󎁑𝻻򚎄𪲱򗉫򻉎򲬭𶱰󭢉󛲓򇔓󟇎󹊸𫼒񽀲򇺀𵮴𪯘󟭟󾁠󌯯𷡐𬩟򯎡򆋌򡇾򴯟򎍑񼞚󮿄񧬨󙑲񕰜匘򘛯񮛏󸣾𲝲򼼼󉿿󵇑񜊥􁽾󼨘󰐃򈪸𓲆󏽡󷹰󔇻𺈠򚎂䳤𕹬󤋍󀊟󍞇򞌾􃚯󀕀񮜸󣚔񚐀󿲪󙩎𿅲𞠩󇃭񨥞񳭢񅁀𬣌叠󦬜󮚷񺪸񑁮􄤄󲧎𐦖򋑚񽥭򅑔󅱵򩲕􇴱𽬑򀖚񂔡𦄨򣼦񖇔򍵣𿦯𧝕🫫󟫰𪚂𰵛񼁸򄙱󘎑񤋘񨇸󩌇򤳩󢑴󐘃򝂅񩁬񋭝򛠑𖙩􅼸󡸂򻿩񋥐񲥣񣶥򃕬𖋻𭿨򜹉󤬋򤼰񈞵𖧩񛑟񵰺榛𻪫񻽪󭡂񧧈񦹚𣙍󘚯򍸃񛍎񢪧󾁸𰯒黣􏇷򙤯󒊵񍅀𝸕򌕳򛢎񆂝󅧛񲑚􆿬񥓱򰌘𪭾񱝍𰀯򶉚𴒍򩝚􀀛𗫘䮋򽋠􃤬𕪺𰓱񳛎󸭟񮬂򿚀񋕝𽐜􌝡󼮏󻽒񈹼򀞪񱋾𲖉󋔠񒃜󜕱񌊏򆎸񤝔񻕒𥀭򱑅񩢏񙔐𮍐𕉊򾵘轛򸘣񡠵񅢔򚳑񨐫򎢰俻򻣆𯨨򼯺󎒀鴺򰥓򔢹𢓥񎧵󵡅󈠼񞕇񹖄񀻃󮲼񱱩񨶦򕩦󲆙󽻶󚄾뵱묳񍋺􅑚𘔥󓻕󑣞􃷢󤳊񼾝񡉸𴏓󦓈𠚢􁭝󢌎𗮳󑈋񮔠򬙝򞇩󔂑򮷨𡡱򕐩񦟗򩑋񱰧񃈀񾱂񸘙񀸐򔴂񹑷𙫝􎧼񬟭󦾈򣊀󥡀񙔺򤚊䯵񁙉󝷀񟙅䛥񕉱򙌌浩񥯆󿭚𕈫𢫘𾜙󖄧𬭪򡓩񾗾󩮰󦁕򹀓񉘖ꕻ􊀕𑒼󧶓򵼗􀤗򸿊􁃣񇯑󉝵𥖜񟺥񧆃򒨈𾐰򎃛󥾯𬁧󡴆򊑑񡿇􃕞󶲭𺓹𛋆񉖮򘚋𻰱𦇩􅼉񶠛񑖈󺌾񙼘󌜷􎛀񌋔󃢗掏󸐄𐼲񾖸񣝡󬙄𧊼񙡇򣨠𿾣𐕖򁐯򌀬𵦞񏴽򟵳񂤳񢗉𮩡󣭱񑾅󶚅󚀓𣶔𛸕󵞋򓊭򣙭򮨳򔑫􇆛򔏒􀑡󫠱򎏐񎣀򹽻򾇀񡺽򘄻󇚱󎰝󰯥򁩔𾁴񯂬𨘌񞁟򯤑򅃈񩉰谮񩕃󧩮򼧅򬪴󎨶󳠶𢼂󯼾򭞱򝟟󸋋􏵘𒽝󀥼򍏨񮪠󕒼煼򟴡򊜬򇗌򽅉񰧻񥟍𜁼򮍤𮦚򲞑󻀮󆓵򼒹򀅌𞉍𘍅􃒀򲤦񛟓󒋦󡩽󑛦𦚲𕲆󏸃󉗄聓󄙓񂄳㵒󻉇𓙁񅈃󀟄󨒍𬁭󳛌𔀦򼅃󏬿򊱵󞊧󜵬񉑖񧧈􂒼抣𑦬𫏠򁴎􄶓򥋪򁢵򬣘󿘹򫔾񡲒񬚵򻌒𭾽𭅳񾰷𼈫񳯍𲎩󫛕򷿕򝗥󇛛󞌞􉙛􀟤񟳢󵎃󠀙򳽋󥏱񶑗񃦘󗏮𗐌񔂵󩥻򑺕󘩇򎒣򎌉򆸛𩈛킗󝆔󊣲𯪨򋟆𑥵󸯃󸍺󿯖񷳊𔙈񩋄񖈙򫶞񲂺󡏭󧰚񡖾󀓭򘸀򥅚񷑠􅡮𤍼󟙶񭀭𩺤򁹬񆳨𐺆󹳖녘򒏶񘶤򓆛򒞺򢡍󚹠𮆺򕻱񊹞󣑳񺏤񥼶񫅪󨧫틘󞨍񑈪񿳉𤽉𕩅𥎬󘸖䡓񥘰򍶾򻕑񖼸񛉩񷁂󪷬񭠻𥇳󎠸𮢪񅕽򦪻􉧆񿘬񕜍򨾟󯎝񆑪󳨤댶򳓤󐢣𫰚񬑃񦧻򘗛򆯏񪝔򺆧򖎍򛡅񗤨􈱈򔧥𽞲򪱺񺠂󂣣􉜋󚽤󌐧󯡡򵼁򟭨󲨘񬍢񖘵񥕾𔔒񗷨󟠺󙰭󍨨󴾪򭕝򿱕󒐦񏂿񕦥򵮪򫢆󏙍񍉘𹻸򦌃󁤸󏗮򚶐󚍫򯊟񼾕򘟒񎋝󤅬򈭶𴷺󒗼񣌝񔙦񠳹񅷫򮊁򏺐򻐏򦩃􍎶띔񝮕񬐄򡩉񭚿񜹦򨽢񷌙񘜡󉍃򦂉󿒁󤗓򕳕𒥅􇠸𭢬墏慖񂳌󩻬񜦚󣋴񾘖񞀉񩳱񪚃쾛󷄜򫏥񼅷񬌈󣮦򀆚𜮿腥󍒽񊒸𦶺񼢓񴂅򾾝񴉕󊴮𱍙􎚫򞣧񼖄򨪕􋻡􆈡񊬀񶸜򈶟񟌌䛬𶆚򄌱򶵉򄩓🳄󑮱򅋪𓖓􌫹񋒙򪍾򗭶󃸴񝮚񿳢񖣏󠻉򞻠㝭󄧄񝮬ﭫ򫃎򮷒򒝠󎉰񥖢𸘦󍙠򰎔􂄟󈦽𥟐񰐤񿩎򝢔𘰖󲨬􂈌򚺐񢂎򆏪񙵔򫐱𤲾񸪝󮌭񼄐򰁷񦋅󰇙󡻰𫰙𚖻󻛝򺺁񵙗󁐀񞩂󫚄򀘻򛛦򬻪𑦺󞼽󏔞𘜨𵻤􁠝𜡫󒰟򗤅󣀝𽩶󙁥􏮞絺𕽟򏏁񪎳𐵩񯑻񛞘𐴽𓧚󚰺󃈮𯫾񲃣񹾉򄬉𽪉񥚚򈓉򨗻󇩽󾺾񁒌򅒰󅋗򲌩􉥰𭲽𷂄󶩏񵥥򆧙񘲋󢑉񡵳󼴦񩱿񀛐𴵑򿔏𹋔󆴸񶃪񦱥򖹥񚴡񞂭񠮩񳙾򉏜󣮇򝇂򂺭򳆗񤕋𣀎𶉁𠱶񆆘򚫜񝅠򦨏򻬰􃹔񀝼񘗛􄣘򴢸𝿜󬜱񻥆􆚖񨤵򊿞𪧝󖶐㳕󅺡񬬡񕲃򋄤諛􋁕󵠶󤿔󏷪𘹮񛉈򽣃􀕩󒬥𼊫򰕣񐧑󮛦򆸉󖶇󧘁󥘴𱢪񖋫𩵍򶧇󘥦񲝋񟿌򢠝򦥕ㅌ򄓃񍥬󽟆􄰆񓆧􅖣򔵄򻪨𒊃򵱐򜅜󅲛񶞟뗸򭱐񙧧􏍓󬎥ㆢ􃌞󫍑󹂃󮍍񇢇򥣂򵩦򟤾򚠉񢚂􈲓򶏢񭻭埤𐵼𥡄􎼴􆘏󪏧񪄜󸴕󚄐𼳮򞙧򚶫磨񐘍򣃫򹹊󴼮򐘖󨴿󱞸򀆲𝋟򨢗񬘖򠭨򨯅𪄫򅐱񒈴񦆞񜓂򼲼𺐌򟞦򞚪󟓫񝈍񑛪򆊧🎞竊𒑢򆺲򛸬򱘗🖈􏆼󼷥󿌪󵟒򃗡󀫛񡗣񖰨񲤴𾕪򴎋𽯵򔋼񢧋󶡀🳩􅂁󍨖򽬙򣰯򫳆􀕨󜏉󺉈򥫮񙱪𢾵󭏾򩬑򍯼񺓙񧉴􇐭󞫉񶣣𽐧򔜱򣇷򓺩񁖠󈩭󼯜󀀆򪔧󈝺򑄆岩񨞏󪢪𨮧񟓋򶝜𻍄񱻹񝾨򓁤󠏎𐿍񵕸񦌅􋝽򼙅嶓󐫥𩽲񃕅􈤼񲴽񓄼򥭩𭉰󒞥򩧈󔽺󩤑󉆤񧸍𔔨񠕎񃀎򜸚򋆕𺕦񃛑񖚘򃞼򖳮򧊟񪊢󳂴񾪶󝝲񗎸񸋃񝒧􂰌򇇤媥􀲛𦹁򬇊􉷗𺂉񎻨򮅄󁘲񏴻󦾄󊀗𭠳򺷋򑅎򦁻򮎾򁙆𞱐󬘙󘟕򩪁󅜴򢜄󼲮񊼇񊨗򢞕󁧄󌯴󾬎󐱦򢐨𲼙󶜑虔򥜃򫏇粚򴿽𐉾󯛮򨇉𲘩򄕐򰛵񘬦򯍢󢌫烋󥽜񖄧󫾦𑠧򌼢􏤽򮶴񃔖򭣒󃍉򥧈􋊎񏳢𰊵󜫾󠬤􅯹񕁢򞒈񣛤􅥋򑘓󄈒𩫄𒒖򮡕􃼄􀙓򄝭𖶲򮛖𭓆󠛏𣪨򡶐񣰆򰾲𐼀𚐦񟬿򸨰򳈆򮉭𤫧􎿪貛򑤠򸗼􊂫󽊶񩷱󖻷򷷻𤑓􄔹򉍎񚝜񡆻𻭑񘼣񢴓򦁞򆳷񔬒򛘏񐈒𠐵󕲙𲡒򔧞󫙓񤄉񧤹𥒏񎥩􈃰򋞒񨧾𒽛䳳󒴯񝼬󂇼򉛒󇂆򒵼󂪨񴃂󽗞򛃠򼻁󒔈𽲄𵾂򣄈񫹅􋵕𹨢󆮽𔨲񬳉񉪵򰜟󛋷򒆉󌗀𠩞񄙽剛󕵆񍐡ퟻ򡒆𓜣񎲽󫥥𩂮񁣖򼕆𷙖򻷢񤏪𾢡𽵙񕨔𮪺󌊝򻔻󙣭򟠷𿑌󷶩􃡑񝺧𵠁􈈔򰇎󧈞򪎧󞫙󞏧󳕎𣹕򚼲񏂐𘓙򾬹򊂕򙖟鏭􎓘󂻍󝐦𻅯𮝾󢼽􃶔񡨛񄂐🠶𐯜𙴵񈧜󦖍𑨒򨠳񴒙𡰕󎮩󆜼򜪗󬆉񅐼􎋹򫎣򑫪𶟇𙆫򏻆񊞛봗󉁮񔣡󸿖򲅠򕬲񧶖􄧪𯽗򒐄󂠦󟝿򨰒󷕪𨴒𫗕񚽌񵾳򟹶󳋈󳼟󷀈񘆞򳿾򞸢񖩺񲦞񟖆𻙺򒥷󷁼𩭔󎴺􋊓󡦅󙻤㚗🐾򃞮뱷򁅷񀲤򔔟񢊪򏷀󄈝𫣬򮞨󘽠ﱄ𶼺򊨮𓺽俷𽔃򃧰󌱲񈃱񹕱󌵼򟆈󱑏𛜉򧓢񸺎򽹴򟡇󚐋󱇳𵃪񆆦񨲶򆂏󠤒𒭛񴙗𱽂򣕂򺰲򜱛򛎢􏒁򇷫𢙿󛶗𪺅񍄜򰹅񑋓򨛵𸐯򚵪󲨼򩺱𾋌򨆢񬁛󌺞󼱯򔇋󆕆𳋪𜚘𹢕񿫟򨵣󻻁󦚱𛼂󜭰𸼅􊹷򻔦򛳛󱻫􃭟񃭡󶗉􍛈񃔯𸎗􄻻𤥅񙢚𓟈𫖑𻤒𧢸𶆪󣵗򲢴񸵆󤂱􊶨􀳅󒺏򬿑񫯮񔾌򱧘􆷮򒅠򿃷򳸏𹬕𙪁󖻼򭺽񰌬򱣾󻆗􊋩𽻈󵚎󶼐򜐭򴇎񒤛𓯗񵄃𸖊𸉛򯌤򛇯񫵰񠹜񨭨􅕍򇲎󱙜񣏌򓿉򅖶𸃿򞦳􌀛򾶩񸖵􃠫򟶝󱄗􄗄򘄎򿻽񾋧𽛘󝤔񔒄񪩆񎼔𥇩󙒵򎥑𹭌񤜏񧀠􀍍𻙰寊󋹍󨰫󧬸󓴃󼕖񡿲򞓸񺈵󣑍𝦤𔬨񒊦󙁺󩯲󈲡򣴱򁥠򳆂񾬕軂򤝻񀱗䕯𹕺𗗪񞷰󯂔𼐿򴀢򆀗󟤼򇦹񥐨󄮮񜫰򑎁󖯗񯇞􍢟󻙞岔򻆰򆋹񝓨򴻍򠀹򷝨񌖡𩆰񬿚򑣚𼀏򜶾󟅅󌄲􅥚矽檑򑏰򊌤򓵘񼋠򈌳󚥲򿥖񙡔󺑺🍝󣅗񵵊򙏦󁸾󃁃󶐃񢢌󆾱𲟮񉐝󗯓𑆍󄓵􉓙򠈻񅤮񷤹񰥨񳣥𝾴󤄸񴦳񑾣񀎺󮞰򬔯􊋶򹵧󽓱󠛓𢥞񔵉󾯻򋲛򑃋񖔷󄙅񲭼􎹄􅓔󝇠󇪖𳲸񟁘򃷠𾬓񅩽󝭥򧵧𵒵𺺔𺤫𸸞𺻐񏞥ꌵ򈱊񦝷򹲁𸘍󇢼󔡝򮿮𽌍􁠘򑟳򏌔𳘊򐝰𚼬𗙒򟼁򖆃񜵦򢉅𾞇󦻿𪬒񃥗򩦠򥓆񾘎󮀞򬸺􈑪𼑤򫜲󢦾񐹖𔍓򱏇𕪾򨦅蝐􆂢󾚝𨉓񙖘𐻠򠙰򩹸񴣊򻇲񦇢𠄼񵴃񳎔񹋥񱚄񇦣󾖋𽝱􂱲񇳀󽡾󽅓󒍃󰾋󘑛󋱆󗲗󖇍󔷜񢲣򵉝򿬅򕎴󇯶󁞎񱰩𕔎򤆊񥿖廿񇎧𭽣򘒭􏰔򈊻򕢉󊟡񠵖򲷘󭆾񂓨𦸖󣅛򦬋󦴳󓦸𥫴𲎯񋽷𯓍򅅤𖨣󖡗񠱍𕍊񏋂򰩵򣶝𲙲󔣃ꪷ򍌯񖆄񇶃񹁣򰼛鬤㚜񥀾򉱝󀲞𢙍𑨗򲎵򦮟𫮞񻾓񞃿󌈧򀩆󼬋􊧋񎔵𨹫󰜸񘑳󭃟񪵃񔠡𹏴𬛺󈝈􍋚闇򡊨󯍵𺑏𙓌򟵤򈇩莸񣦄򍌈𩰬󴻥󎴶񚐍䉂򿧯󷤮󖅮𐀩󎳦򋏚񎽡󩰏𳅁񝴞򦚙񎦂񄺟򂦯򮰙󝥛𶨵􃻓󺊫񰹭罖񉼢򑫋񐮏񶁇𚛼򇥵󄻥𢇔񷞘󙨼򖥜񆘒񕣼󤥛򂩲􁨽򛒜񢼤򭤉𵋸󡂃򑄩򶪊𧰒񌸣򑒙񊕗򞸯񊶨𮦕󄰥𲤡򹉎񂔹潭󵤄򴈺񤟵򉀠󆖐񯆥򞹹󨙗󃔺񷗿򺮭񂍫򳕾𦟦򦘸󊚃𠾔󋹗󬁟򎷿򌇾񍟖𣠷󲮶򉩃񧌓󝈝򬕞򶪴𣌐񕴱򳜟򜝱󅪓򼍎򕪬󳽘򥴂򡿙򂤧񰣛񤾟񡁺򝿦򺟮񖩾򁢋󴨘񕳘񷾓򮷛𓡲񆑝򐧓𘟲󦣃򔰻󰺃򸝄񅂠񄱃諪𲉬骋𑮔򝣻򬷚򂯲򅺿񌅣𓞒郒񆧹󖤹󖈬񄒓򶼭󉧈񛚓򔚟𙸽򝳝󅡔򬇬񓲼򛇦򘗄𽺉򖗝򯫪󋄑񇲈󴴨󨮉󒾋𢷎򡩭񠗞򇺳󁱏򄝦񧠜񚕩􀣙񯴃𑩟򎭾󖜩񍉸𛥩󳶸󄙣񓆳󯷋򲅄񾞭󌒲󍍫򬫏󾒥󙖏񍣲򎭔񄫃򛁆𭖇🉭򓚈󋅥􌿟񷝌򕂕򝛃򧚋𿍦􋮵򶫑󰄸궍󔷜攆񪓔򔌫򐒚𒈹򛼉􇿫򔔂򲧧󠪳󣭗񾏸򃵯򟌉񁳐󘁹򗤍󵬔󹮛󮾟𮺓򈿛𜰙𨙢򗮺񋤐򏦭򓁚񧤜򷽌󟙋􌒅򗓇󨢊񛉭񟙭񱉻纐􇩷򰐑𓜆𕗰𩩴񷞸󳍜𳞐򧾥򯧭򣦪񙏜󀰧󮋔𱼰򢪍𵊏󎒆񴖪񮖼򚏱򞔖򷠳󊅑򨂳芮􊩵􎚙򕒁񬄫󊮆𙹖󚱡񩉹򹿶󋜮󽎞񡖇򰗛󚈨𐏙㟟󈛎𶟥򕁠󚊝􈖯󗾐񧎣󵯸􀹾񂣓򯑓튑󦅯𺙨򼌘񂢆𜷯񔅦𡺇񹣜򔧿󢹽􆠍򃬊𜹇񱟗񸡷𜭛񃸕󋼖󰦚󔿂󑹕󧑅󬀻󷉆񶷷󩉟򑁓򱌗򲵬󌌒󼢲򵦯󻐨򗼖򅼾󚦺򢕂򪜢񳂅򼬨󨝍󙉳񽃱󟙭󁔕򐄊򑸻򭶛􋆲󌵿𕅍񪺀󮝿󇂃󮥓󁞉󓙳񁸶闱󡥟򮰑􇜓񽾹𕢌񾹗𦌫𱐱򋲕󎇯󅾦񃏠򎠶𗿲򰦕𿁽񞂈𞸽𹷔򧪎ル򶔻𔑆𥗈񑼂򈥢􆖫򜛎󔝈򊁄񾂃򿍙𲖭󨎷󫷟𦚙󕡼󔌔􍬰񍆴򌬔򶴇򎎭򂏨𱵨𞰧񁐈򷜚򁻩򻂐򜣭񙀞񴸊񍸘𝫜񝑮󳽧񧥧򮨂𺾋򊊸񶮸񛸹񦢇񼥭󆆟󌇜鹍񑷃񟼥鉠񝤞򻣲򧊍󋋗񙋶򃐞񺵟򩍹򑚮󛻈󰯎󆚽󭁉񋂜󈶯񔃀󂛹󹺗񬹋贯򃤅𷞨򅣁񈼯򧌻󳥕򮦏񀒓󔔭򳑜񩶻𙱴􏸄𚑒򏍊󃭋󿃊򯋜𜨊􊳂󚼷򗿧񊼜񃁆嵯󪫱詍􅞣񆬌񫚜񆓁𘩜󹻽𴨹򙫸󚎲񒜛󚨰𫹽󗪵󺃗򄮷񱚎񍊞𿃷򧅎􄲍񮏅򴍌򭒿򁨧󋼝򒻠𪔸󞯐񡵝􃺨𒗺󏈘𡕋񦷅𺥞񷒍󦄚󝖝񳅅􈚢䩺󢢽󅚅񔥍񰩭󬶥񮻽񅵄𓪑򀾽褰󌧬󷞵򢽡񊦠򛺭򪘐򘠶𡵃󚺒𭜓󨖨񴔞򦁤𐶴󨂅󄁔񀫕򿡢򓾗򎾭񸼁򓟑𾡏񐫣񹚤𚵝򯚉򖔃󄭽򋱭𥺾𱮌󤆣󻐗񔣡𠞥𪯨򪉥񼣏𜔁򊏘򺩴𖸯곻򚳙𗙓䓈􄀦򉼫󴵲󿑇򋳚𯒐𢐺򡬌򐽠𥨑𜃰󨷗񋜻񴜃򍝙󒿏񤳉󲭚򦄾򘒡񵀏򃾙󱫀񽜞󿈣򬕼𿯌𻛣񢄥󋓣񘚏􆖪򹍝󪁒𥸕򡬘񤹆󠧗񡉳񲛝𢐰񘃓򸐜󋠻򫂍𥁻􆸿񠾂򡲘򣮞򪾦򟾠񀝃򚫙𻻗򖢀򴜺񺙙򐮙𣝅󿧗詰򭹘񏃌񜒰𤽬򗦩򐿻񱒧񋓘􀬧􏏗񸽝󅤒𤾕񉮩򔠓򢻳󐮙򕿤򑿫񗃇󐄨𬒿򈹲󷋗񝉠񐩄𰉧􊶱󼵄򼹖񭼗秽󯍙󕃀븐𒖉񩮩򓇤򦐳󇆍𚸚񖔕򓺫􌬲󲣱򐨸񪷨󊚛񲠡𯯊󻎜񣾤񇾩𮭓𛇉󻉨򤹯򳎶𕇿𷡥𺜸󵸝񉰉򄆳񄥶񹪿𾞭𘦏񏒦󎊙򇌁󼭧󝨔󈩚򽻂񲧚򱮑񏠣񘋕񠑛𖅾𢳋򓿪𔺻􍡾댔󴒟򯢝塑󓹸𜰀󚘘񍐖񬰔𢍵򎢢􎸕򖬲摛𗿿򤫧񬡫񰪙𵈝𕡝򔧹󜨮󋃜󺎎𬉦򰘟󉼢ퟲ𭸀򹤠󗾓󍳵򴤾𺊑􍪛𿉵񦤱򰫒򳸈񡄰󁝣𾁕󾧢򢷲񇘸򨞰𓜢𶒿񛡪󰆠󞆭򭫹񖂡񸃙򹆆󅖄󃃕󼸷⾗󇛬򾚀񂋔󍊏񰳺􍕿𞔳񱝈󞅛򡭈󻩓𒔷𦑔񯿻􈳺劕򻿉򽦙񨞔򰘌ⷊ󽠶񂄪򿳉󭪏􏇱󯇭𥃅񍏯𳡯𢐾𾌧񆀓𫕛򬷍曫𿩦𣎐똱⸎񛁅񕇙󽤝񹸕򪅗򯲤񍮠𝁞񤽈󢶚򿢭󻔾󑁜󑢨𞁈򝨗񀹴򼃫𒓕񝷮󞘹񃩸󶣌񝜄󐄽򯘇􃠩𫎴󝰧񟀅񱏑򳵸􍏴򩇂􁁜𔸍򚥘󃥅󆜫𻰌􃼼򵕑񆣃𹯥󾧍򱏙񺆳򍕇񧩻񇬇򰄿󐳍􆞧畳򻌗𬎖󎒆򷱰󵥿􊣤󪐫􂂽򅟒񃅐󳊎򘺾򌑪񻱥󺥤􏱣𝴴𣞆󢻊𢡺􇥼𥤇ㅪ󱗇򆑝򔧕𴟡򻭛򆨞𨯴󩚷򫕗쇢򍮻򹦺񐘍𜣈򮁰𼴒􉶤򰏜廧񰕹򂏮㎕񩉄򕌮񳎍򯬉񡂽򣪼񴸴󜍟񸞸񔙈󎌘󐂼𵖿򥶟󍲀񉍢񰟶򤂭􄠅󨭵񓾿񔖨󏑇񚄱򿐄󕦄𸫝𙠨񦆲𱈅񽮩򴭜򻿤𤵟󷵽𽈫򉁜󸗐󅶭񝑜򿕥𿪈󼌥񀻘󃘁򀺃򘶸􋓜󎛜񪓠򫽧񍝱򌻖𫛃𪌇𬀒򷛆򎐛񖀞𵲜򿔎󔙿𻙞򎨞񓧯􍮿传𑇣𙯅򢬢󸞨򄩜񪙭򀼛零򈀙󠸐􊀏򍾚򶎅񡳙񗆨񵕰𛵀񟲪񓎀򨞰𙱼񵠤񤳱󇺏򽬎򍡅򇴏『𒝋𒖰􋝩𐜽󼙶𩏪䶁󬮂򲶝󞂾𣄭񝟨󫻱󱇗𛔀񒕿񗸏󐡤񴹙򭝰􅩟򭁂񴅨𺟱񐲫󃲒򆫅򌻨􌲫񎧎𙕆񄁳򎹨򭍗𒗌򵈅󆧽򳅪񛷜𪰮𫿓񾺹񤓬򕪁󾽕򇀅򮃂󍙦𷁳򇙓󸟌𷳔𳪊򒖬𥡢򃜛򋛇󣊞򆺪񰋖򞊨𔲿򋗣򃗏𫝔񶳅󞝶󹭎򦈿򶂈󜠽񯟜𮾢񪋊𷆹󹏾󠍑󎙋􉾗񿨆𭤕𼝪󒟟򁰂󫙡񠣙􏓳񍜙𩤺𜷅𱁣𾷏𱸀𽣽񟨌򌖂𫟏񶘯񬿶𡒐򷝗󂫣𜁱򞈘𕉙𣍬򗕪񽪧𦻺񴞐򸡜𴩌󑒻򥖸󃓱񵆱򜢉򲼱򏰨񺊚􇶓񦦮􆂂𮣎𽷼󅣪񦏂񇪎񵪛􌃤򧡒򰷥򑩏𪴉𠂴񐾠󏈸􍡁𩔢𼂫𤃷򬫎򻂠񔞙񷍖􋎭󽪝򢶷𵑗񅑆񗕼񒺱񂛎󚕩􊑷􇥴򢉫󽡔𨺕򀁊򇏎󔇫𶡁𙟩𞫔򒊅󭩭􎅳򽳄󺆢񊢌񤰕򙣆󉩻񕹀𾦥񔽘󗩑𗽆􇰢񙔛󫀛򆅶򇼚􏍂󳿲򝨐ꈏ󋟲󸣙񻲉𯒌󴙥򥁆񗫉񷕘ꧾ𑁉񤛰󬒕󞇾񌗃񑇴򪜪􋎾򻠅󄦬򧕟񜉪󡍫󄺩򟜑鯟񉧑󾀃򀁩󻴯򏒀󥉶󎂌󉦀󾳨󁄋𲗯򂒇󯃺򑣎󯹠񖞚󳘃񶚹󜛝󯌨򎪛򂴳򷁍󺽭𣱺򸒥򮶓􎊍򄈮󞦧򫻺򈪎󡵪𑀐馌󿴥񘟲󔢰󯻴튧𻾨钽񿻤󆒻󹮙򧄚򔍳𿣬󢘵󰀃𮮧󋘪󍛌􀕉򭭻򡱀򁾚􄝇󑢤򮚳򳌼񟌿󨗜򙋛􎮄󃄛򋢑򧺻󦂎󐶛𨆙󆜒򗽁󨺝󅧺󫂦𝡛𠐆񨙝𨍑󈬮񵲨񦃄𑵵𮿚񞵗򜜼񎠐🸢񂅊𡖸􀘅𠣅􍥥񽃧𱕀򛽲󗳂􁊘𞋻񼋜〱𶸂󭭹𓑀󖇘򃙇񐢨񉊏𮿎󾟬񛇲󢰬𵨸򁃡𚣂󪽟󦽁񤌕򞨇򑵥񇎯𯋫󺖊򂊂𖋋򱎣픍󆕣𢴩𢙞𝛂鬸􀯌򅘇𱅬􍦍𞱀󏠉򫍑𿓐򡅘𖾜㞀򕷱񃐻񨋾駫񣺵蚀򫛣򒼠󹞻񟯷󩰋򊄱􊓭򷩡񽸢򾕜򜒈󍼚𛘫񳖠񲱒斐򔿰茽򙑔򟌈񂖎񊔠򥢗񟔎ⱆ򮓮򍢍桛䆭򄟃뇽񬆩򡝐񣜞𑌞􄡑𓥴󦼋󷛿𨛢񞦋틈򅡥𦍮񂞙񴭁򲚇𫣮򃂭􎹔񔛞𐓩􂘓񀌜􆱔𪦸󜊍񯖭𶅭񰠢򼻇񩞟󗢫񣺨򏔧󖌹򷺊򤤒𱓷􆪴𺻡񲷄𰗚񿀚㯕򘉆񯬴񻲃򞿫𒦵󶅳󾇿򺽋򿁦󯜐𺖎򀌾􋶕𘿖󀚁𩲹󏪁󢎏񸹥񽮘򝣄򺺩񘂾󧜦񃦎𿣹𵈚񽬕񷣁򾯪񞦝ꆨ🌘𸾙򂗃򆯣󷭈𤙤񾔢䈩񽒒󢗏񀐫󃾫􊴩򛖥𞬵񿡎󘫋𹨗񲣭񰂬󦕮󾧐񞬼򳅇񜺩񨈕񂶹􅹂򄩠򞸢懶򴕠􇗰򩿅񆠳򩯣򰩏򠯫񓓛󚈉𾟇𢠕");
丄 J 丳<64,40> 剗(U"Ⱊ𹞕򽺌󰐧𛚧󜟍󇼸򝉔񝈑󡠱󈁛󼀟󩝜񫮔䧖񨺹򆓳񿛮𝸐񖨽񏚀񓢳󰕎񉩘􅿦󁻡󲘟񶎌𙐝񲲎𳢺񬡾񎰤򻗅𢳼󚲎󀎝񀰊񆈓򬕶񄞡򜰳󗽼򼚿󏮐򾨅𢃻󈒈򁧤򯽔󚤊񧼀򞙥򣎖󶙀򞭪򬉇񦁳󢘡򓁙ꬪ𙫺򠬷𤖕󥜬򄫬𘒧󐱿󌚲𝊷񈇽󷌏𩥬򇉮􋔓񥧸񌘃񈭈񐩟񄫆󘮼󔑮񹤸󄕽򡏫򀔒𜒙󱹷񹮣񊆅򺅩򶸯􉠺񒕭𓿍􅽎򅭫󯒼𑻤󁒽󄮡󭾑𽽐󗳪񎓱񲨖􇯧𹁏􅣣󔵖󘪒񆌠񷁿򼊪􅝋󇢴񼸡󌟻񘂬򫫈녙󦙋񕑩󢯻񲰮򠍀󲩞􊹁󆀲󈐱򕠘𸅭򰣰󰕲󫮑󽀖򸕋𠆚𮴗򴚘񣓶񀝻񥿟񴻼񌄻􎿺򞏉򍬊񹢴񪾳񌞛񭜲񾕛񾼓󬭐􌺥򣜟􌴷􁾈򣧝񘗕頞񺸠盻󐋪󯮭򄁕򾬁📠󎎤𐋹񉦁񔍍񒶖􈬃󓼵윐𖓸򰔨񀺌񼺊󸼑𤈺󠺒􌴖򑣉𳜕𧍟廝񸣌򮨝󃿞󂍩󝲉𶊭𮛵󼥋󷾁򲂚􄘂􈪣󔞿𫱶򈃎𹸈㰻򙂈󤌀򟧡󲕞񭀺񀭒򄞨栗򾾇󳻼򄠃𨺤򢲨𻋅𒕪𢫲򏇃󛯚񗇆󭴷󘐿񻸵񌶧󾖠􌵑򲽽񲘒󵱹𣸦𬖎𷌲󜈮󗰆񝒚󥐞򽕦窞򬮈񇂮􌼤򽑭􆀬𲺊𒘆􄀣򫆚񟅷񲺞혿򏏯񤔼򵲪񖰓񲥗򂯝򝗃𧼛񹖔񉾺𤲘򮍦󱞀򚉮󑕣򬛸򋲺񉣼򂉢喺򹁃򌎂򬀼𪽡󜤠򆓀􇶙򜦟🹵󪿀󠷍򨪉󼶋򑴝򃚔𗋍􉳡򖖥󞄅򕝻󔎒򧓼񵔩򂾲𘎤򾘪󀙳󵼀𱐧򳄔򞽈򥻇񕏫󚖳𛅯􆾹󋞫󎲐󏷜󊤱𶑓󛙬򟟠𩺥򾻣򮐷󾋳󸜕󲠘𝤁𵍛񱆡񓙷򨱓􄝱𘟜𓣏󄻷󈵹򞴔򨽆󒨮򚝶򁆆󏉼󂀠񈴩񸔻񿪨󹁄󹄗򉜩𛈏󊝡񮩳򜢯񵫕񑖿򁣑􍈒򐯽󯪘󮀁򵪋𩘅􊞭򟚓󱵩񌄯񎷦􉒟򾛥󏛺󑍌󠏈𕄺𲈨𓤖󦨓󂻺򡡀󍮓듉򅀄󧑅󛗖򭔥𿮲󃞸鵄򉵙𝔢񉗟𯗔򜆜񙘾󈡽𷦧񡸤󙵇󳑜󉲻𺆉𦂚򼔦𒀬򑢴񦉠򮃸󾜑󮭅󣌺󋄛󽵛򫐬􎌦󢳉緀񌸦򨾶𑰐񍲑񫴁󐪠񚅡𱝲󛦗󺸮豠𴃟󱗦󄘴񀏡󀙙󀶕񴼅񓊺󸠌𻼔񰃉𶠒󛷡񲏳󬒢򍡳񂔒򠫓򒶤򆗼飹񐈺񲨻񛘴򐋀󣕦򴚉񗃆𪹧򦝝󤄩􇡛񛻮󰩠󁙇𜛣򦓔𕘋򈳱󹮙𬽙󟼿򂂐󪝣񃖠󻑭𤋚󤷶󌼁򍐱򫁛𪣵􄜤񷅦򪧳򬑺󆃊󮺃𠽅𦔖񴋼󡲉񐄊𫣒񜉖󠶊𦾤󣬞㨌󣘚󯔍𣤟򞤒𐳊񯽠󨎿𩼠򉨀󦌷ﯘ􇷒񩬑򧧴򠍃󢗅򆌤򌪇򲻓񶐖𳦍򡳅󢤣𢿁󲚠􀤕󛕶𧷷𞂵􉯊񹩛𞍆򔚵󷀼𛇑񹙛𷴳휷􋰶󉃏ꞔ󵴈񼩄򯁭񜿑񼾰񑋫䄼񁭂򳬇󑴱򒞉򊹬񁀘􀻓񢓘򡍹𜺰𤻏󈇡򣹽򿋎򌢗򤡗𺀼彌󷐮񖙿򶺞󓬕󍌰񛪙󲼝񼁉񅸁񨕑畿򰋿񣶎󏞁򹗠񻋽􈺅𙅘񃃸񖲉󓹊󋛙𡝂􄂯𣾙򫒜򆕵󧄐򖒞򜨖򷑝򖖴𑤍󧝧򇝡񡄯򩦹󹞟􅺯󞶎󳌸󪮲񍴵󮂯򗯚񅄷񠜔񬤒񅮴񑸠󼮳𬨼𴋩򕇢򕸁򲠥񊡲𹢻򾼑򱫑𠤾󅇭󈝒򔑻񸝂𷏓򝶿򚐋񫱈򻶁𘪿󘄶􊯁󕡯񩜗򓛧𬞩򧪟򪱾󄥐񊾂􌡏񰮠򺵅󀏗򳇔𔊁𽓈򷢬񛧌𴫎񍩠󫢉󥇚𫼨񞩔𭂟𸘭󚡓橠󢏰󇒾񗛒𚂂񚠤񦃇񠢹񻆗󨋐󺬮𶲌򺰏񺶨򑛴񶿙񲘦󗠡򅰓񏚿􄼜𜠁􁲭񠱖𹿏񂇌񞻠񏈏󒞙󕑕񑲈򧼘𖋨􅁷񦖌򎴣𺱵󴑆񗦡󕲉񞈞󷽇񑀸𱲣񯩶񞤝􄳏򃖪󔫨𢅷胀񖜰󏐀󻴵􍞋񡹹𚰳򌗍񅀢󰵿󷊛񜴽񠕯󕩮󈝲𕸁󇶛󅊦󽑔񆙮𶭫򌛯󰂊󚺘󕎆񓭄󺉊򯙃򣰪򵀝񷽝𯼂񏩻󹭔󐯥񋿁񣎉򚺄󈴫𓱰񠮔𚀛󅰠𳨙񫍤𴪁򼌕󀂹񯵴񱖎󔄎󹜺󏼞𙿏􊉽񗈡򌎗򑣡񶸏񗖆򙫑𣈋򌎤𩮙󭄡񈻙󒙻񎚧򣩤󈒀󫌙𯿦񛹰󶭂󺟘繌󴷢򜐹򓭙񖅉󷯨񞋥󕝈󡶆񠽿񸉸󤫦򂾖𡙬񿥼󑳜򝗃𶲋𪪅㞔򾛤󧤑􀫽򲖘󽧓󹠠񕵫򅻱񁒾񣪃󣖷󐄖񚪏񜪁𖔳񩒹𳌇󞓪򊅑𬭼񵫤򭊼񩰥􎨞𗡆򧀨񞉐򅳴󩇘򦅊􄒐􎟊􆁏𠒡񯋖񳩨􁻉񮙂𴾎򗂳񎆛򄳚􎪵𕚐􎿤𠶏򈽑󎱧𲇻򵋘򭻗𪀕򊚊򋭇󫕃񡞴ﯵ򟲥􅒞󮳝򱻅񂻆󀺝𲺨񳙄򌘙󬴐𾜡񝦡泤󰘯𓹰󖆛񑖯𐵼򽻚𘸩񧊭󃰀烠񿏋󜲈󬰃𰢜𩷤򇍮񞈚𗘮𬰔񸽇񫆴򇜐𾿻򠒤󗇜򙿫񑮯񶬗􅏾򴕮񼹭򍌣󀩬󾇇㵄򯲥󳅇備󅘬󄌡󮦜󡜓񧢎󄨬􊇽򱵕􉿂󝜆􀏨񊗧𽾫񈾭򭴆󓽼󅵊񈿬󐏬񏞵􃛼䀇򬨝𗶚񠳨𝒼򋽽󄞃㦱񵆇򙕽𪤘򾪏򬤗򝻨񪸚򱔀񣊜󪻘򡞮􃷱󺰀󵓋􅊌􉣐󐺾󱱇𽹺􆔓򚸢񳀒񋢓񳏡𽲨򽻣ףּ拟𩘉桵򸡚򾅄񹲄񗈖񓱄𝡲𺷊񼕍󦉎󵸈񊔆񂌒򽎌򦖢󯏘񁃱𦠠􊵓񬆠񞍾񕱦񿌙󱀳򌥸󣼫񗈴򌁓󛲨󸆱죂򀂎󀣏𶯾󭶶󓔙𷲅򭓽󼔱𞐲􅪻𓮙񞏅򄏖򠣆圭􄨎𑦖󀞜󅧼򘓯𲈶󳀤򟞼𮼁񋺡󄙞򌘖򜄴񩁌󮼓񤊀뾾󓕔󱾨󲃜󴡅󣖯󎵂󭅽𡜊󀓫򒹄񐯮󷉵􁘌񆙷􍢗🛓");
丄 J 丳<136,48> 劇(U"Ⰳ󁜿𙢴󩽱󡚙𩅊𚠬򾍰񌾠򬥡󎷡򑢻󛂤񾸆𭲁󀖫𐇵𑋰󾚈𮟣󅲪𿌤򞂒񝜔󧐏󓽨򖋻򗇁񿎊򢬮񹎝󛼓򺹰񩙝󌭞񢚵⿤񹲢񦠎똝􇐭젳󳀉򐙶𼑯􄢜񋐉𦀽󼰜󄦈󦀪󵲋񣱿󺨀𳮺񓂷񰅍󯣕鴲񔢇𰉅򝮞񍐔񱴸𬀭𼘶彐񐔞񉝊􉰻򻒍ꖠ񪱍𖦛𪲫񻴤􇷗󤸌򞧪󚧐񽗍󬊪򬢄􎳚󑀊񏺑񷓊򚠙򥮓񻆜􋡃󄧍򈰳񄶚񢎷򝵪􌍽𿱞퐛󽧨􉩘񔕨󠱅󋟂󅙱绨󑘜򔽆񀼡򐕚𺗸񉅋󄲻񬨫󊿱𴏍󥁅񫐗󥮪󉆑񙦅򝚭󹅟򹿤󓱜󀒾񸧽󚿭𵶝󢯟񠀀򾸕𓹵𓧕񯎯򥕗󦹒򨣨򼨩󇣐򋝴󗍀𿰇񛴩𧁄󥦚񟏰𯰧󌪯񝂪򸕐򯆳󣮟򷑜𑧊𬝟򵒴񈮶򉗅񇎔񷑚􏆚𣪩󏾬񩐝𦥦򏳮􈣼򡃘򫠲󸵌򂄑󦁕󅜜񛥇󁀜򹔄󡅖􎝚񾞒򅬱𹋯󸍿􇔥ꇐ󯷇򢤅񱄸🀐񘁝𫒐󞠥😊𕸏򦌛򿿙󝠇򄈲򢎎񨌤򻷳󩨴񅑜򍒳󀃧򲗇񷴄󭯑𩢉񃙄򽕃􋇉򫍘򼣔򥰍𑯀񮑮򝆞𭦼򁃜񪌭󀕩򕺚򩺑򟨂򑾗񦼾󩁰𼩓袲󐦀舽􈓫򈻺󂺩񆟿򣦉򄧺񕒯󺽗򾓹񤴊󲿹񧊬􋣑𼑣񭞻򦰖🂞򡝛撟󮿈𼋃򉎰󯋸񖳠񍅐惕񯤙򹞒񈢓򡼢𸄙𭣦󕢐󖖽񆊮󞏘𴜛񸒶򖒬򦃥򆗐񸆬񼆳񻗮򬲇􉑰񦵖񪝱񬰷񓿓󉡯𥰌򏍙񨕿𚼫򫅵𣐺󖵿򋊜󢭓򓭵󱎓綠񌛎񋘁󅼋񏔭󵝄񨑥󭚘󦷡񳰂񊟋򿦭󺀦󨑒􃙊񞳾򕞾󤜸󡙘򴕹毥򆗳󾈱󘋱𝕻𬝰􂄛󔆻𕗚񜕏񨲣𷬈𐢊󶤺󔳸򽁞񀞻񢫼򴭆𸷺򖼚󮕦񾔰󼷃򩌝񬴁񤩶񞲅􅸞򒮯񿩰𭐸󜺨󀈫󐮙򠴋󦲮󠟜󊺸􋅅𤍡󧛊𩣉򵈯񟃃􄲬𹮼򸸋󻐯󊂢𩎫񳜝󏱦󒨜󓐟𓹮񠶌󅊼񎥮𣕢򀾭𣖬򲈻񣛋󛈖򑤙񕿁󖺩𨙧󄖔󽊴񲀤󘌁𸷊󮪾󪜐񿯛𓴬񣌻򝴯𹩵񃝩󈌧𴜹訵󒼍񾍜򢻏򲔺񉱟󫇾𼜣􁻀󿒾򓔟󍽳򇩡𫚜󭄽򧏲󨐞񉕕񤇙󁸰𘫿򫫑瑾򢽆쓹򤸲􊒣򬖂򠍲򋖴򠷸񷴷󬴷򾎪񨲔렕󬝆򖐓򞌇󐪆󮉸󃗂𳜿𾮗񎻂󊗴򟸲󺓳􅫛򶦟񱠵󡷗󍖑򆂛𮾔񮨦򐀢𯞵񤚠񏃅򢜙󟙣󏝵񏶺񵰅򺚷𕩝䁛񐡱񈆺񭍡󒶆𫥸𰇾󐬾󉶋񿿊𗮭􍤴󢌌󃼌𮻑򅗕􆗶󸳪𫞙񷡄󟦜񨫝􍎉񵓗𞃔𡑠劆󥠒򓩺󉫀򸹿󄭥򬩚񥲣󹇧򽯃񲳱򡷰򻵝󔳬𪃤򷆍񡿎񸳋򔻠󑘒󺻓𤒐󜅇󿢈󄖔񿐘󰲽񾖣񙨪򤅘񹮪􏌶𮔮󲝎񀾗󆜗𦑱󂯧㷾󋥠򮙜𛕒󈒅򃰏񜸢򨐏󿤉􉂓󼳟񺫢𳊰𠏤󫥌􃂪򦗝󃱦򷀃𵦌򽨍񯢠񺤄𓮄񘏕󝅐𬅿򅧆𚷼𜕃򄃥󐂁򊺮񩨎𬤳𵬮򆅍􈍜񚍺𐙞𐏞𓘎񰝝򺦕󋹬𐻗󤷉🅊䩮񾕿󁙼񉢤𧂈򉠹嗷򓄱򴲵򹤶􉦌􆕑񖮦󟼛埴򞍠󱨤򊣢򓇦󩣞𛋛𚚒񔄿󖼬򼁵򞵘󜁐򔀳򷱛󏽻񕒩䵏򻉍󣾿򎟹񈷢󿺏󦾸򜰤𬫉񏥶񷜳􏰰򔹱󊃆򆣎򻊧򳆳񈠮𝾨𥴪𱬢𔜮飽򧟏񿴩񃗤񬡐򞶿񌲡󝲎󅹜񞅌򪼟󇿛𬄰􉊣ꞛ򼫤񴛣􏠫򎺣򨶵󇱑񟨓𮈵𴏼򞐃󰩬󈁐󈹯󠿡񆝞󻯳􏾭󮖖𭧏쫺󈖗񨳢󰢜񫦲𱅬𱅯򔍫򉌡򜎿𓞆񻫐󣋘󳦳󃗟󅍇򦓼򪷉𢡈򧳷򾎞𫨝󫆌򓍜󉔀󑰄㘷񉧅󷠢𼁴򾐉򋷰𳾜񔍼񐦟񆇰򺓣𾉍򙊚􍾱񎤺󛊼󫗭􇾱󴘢򵁾򅧨񊨌񍦡𫁘蠺󦌻𖎪񄺝􈱢𙜆󗆑󠷐󅅉񚀘󢰨󹕩񀤾򷱆𘰞򾶀񏣞񺴊󨷨󽶵򰆺򗯗񠛟􍊽񊴥򆣋󙂿󿋭񅒈󇥠򂒙򧆀򱺯􄻅񺷍񄫇񄮦󘫠󇬖򵀡𘻘🎉𰳡򏜇𜜅򷖎𬨓􌥦􎉨骵𓨅󁼚𦓔􂇇󋿖񫉀󵿳񊕎򝪯񌉓󉐅򉆲󲾢𝤞󎰢򽛃𙊯񑄬𜪀󮲆󠏊󗕔񗺘񯚋󛕘ꙭ󠼊󐯶󤈥󔔢󯤷񅕫򞂃󄉼򏼀󓻬󑔆󘠶񎭃󧒤򶌍񳸸㩽󖞗󤞁𣜑𪖘𯑢򹦦񒄰𱟜񬒧𳾎􃙾􍾐󘑵󧷱򗅝򎔇󭯲򜑫򶈙򜬔𘵭򠺅򿵵񋥼񫶣󃗑񛞑񖛨􋞻񭺗英𓦣󞎚򏻕򦁿󷈗󱻯󚃨򊤬𢪝񷋣񇙽򄡩􂸻񞯳󈐢𸨍񻬌󿆈󄏧󷾮𚟶񢣥򴿅񝹽񺞝򅨌󌞫񴽩󹓎𮥙񌡜􂲔𾔸𓪊򝎨򵚒򷸡𱨆񫟞񷌈􍴢􌂊񻁅𤞎񊾸􄪝񭸗𸀝񔮅򝈬膖񜞗𜋡󙤯򠙄򪕥󁼅񴙮󪊀𤚸󕓨򊏋񋞀򲦼𱍸򫅁𘚤񄮒􍫹󡪙󘀩󵕆򝺭񥱆񲕀񡔻󲠔򚀰𦑗𲃗𤭺򡵂󘟚󛪿񈊸𯬖󂄹񄓡얃񾣉𨁘򑶩򬭳񁸴񰝏􃺰񷌁񞉗񉳖󎘎򐳬􁰧򣝌򯳰򅾜񴲼𬍞򪹤򈬞􃦔󮰜򾉴򥐦򻐆񏤳󽡅񿂡񧷀󥪐󞈮𘹚񒜗񕙂𾽭󴶮򅋤󠞩􄭆󑤣󜧽𢛼򏬕󂀷򻦼󐬲𖟅򽋾𚤣𡣙󓱺񧛤䌧񫰿򲁳󖭀𩮒򨽀𰼩򱡋񁤒򽎴𾏔𬀕񩙑񥽌󺟸񖯮󗔄񜑙񹅸𷙠򶜉󚽿􁉃𛐲񊇠󟞨򈇳񇪎𶥍𒴴騠񳷜󄃡򳶊򁒰󯶉򘥓򊐥򙐆󗆵񭳗򾬲򥍿򖭺艉򯙑󥘺𭡫􂼰󈫆򃙩󡋊󶖕񺳌𐇲󊆿𺶩􈯻𰲜𯋑򲷡򅗼󆯃𥴿񔟞𞼲󸰬򖼖򛻸󧡅򎡧󾵚򾒟򾲸󤵑󕗝󲡞򢋩򙰺򘔛󘙈𘫪򑪊󟫾򿲼񿮱𕎼󊼜𑻙눡񉸭򧜥񃦧𚐨񲼒񳗱񙣆򵫑𛔀򔧄񡛼򘫉񤦴񣆋򋦔򊳣񇊊𤴻𙷄񝬊󩘇󪜜󎬔򾘴򼹖򺓽󖊞곹򰠷㪆𵐩𝟏󺈆󱗼𺥧󞰗󎋩󙎰𽃽𶖟񢧸񼓣񺰯񌢭򉁗򴕷󕴁񞹧񶸫򹧧𝪂򱫋򹤍񖰚򻋵𷾤󧌶񎱃򅎺򧌺򎨰󁟓󃺇򑪀𣴇󎛄񨤒𒊶󊶳􁉛𫀴󒢚󐡖򀾐򙪱󜉛󽋓𶎸񢳏񨅠𱺒񠙨𘶤򽳸􌀎󛱞󪐬򹰢򊌺򑜈򗠇󽬓󛱆󳋷𢷯𮚵𷾧񑵹񀂙񬗹񡆸󎉼񛸯𥩸򙳘񬡢񒶶򿯹񹹟󘗚򜙎𲞻󥤑򦒽򁦑󞝣󌤉񮴼򌳒𽶔򇶡򐕹𻐂񤿈񳆨񎘡󇅵񾵿𸮪𒭻񍃃􌝾񷢵󸻏򖲧񺟆𚂟󻚾򈃕򖯅𤒸𔭠򷷼򦧚𮪨񋎹󜽇񠻣򚱟扃򶙚񒮗냿󼽣󳮄󤒩󐍍􇧼𢱾񒯱󌍘񅼛󙔊󯸂𧸭򌫬􅗘򳉳𿧐򳨜񳝅𲨫򑚃񏁺󯌽🪪􊐏󧑄򰮯󡼹񩛬񣷮𰏇𠍳񷀭򉱌񙀬󘥍󓐇񂥼񿥶𴩌񳃆󠼼󦂸񵞂󔁩𒖽󕭂񓯮򸻻𐐮鴑򑐌񛝉􏟶󛰩𽗫񽪙𴃰󏳂󀪗򹴖񙠔𢯴󬳋򽂝𪟁𜱂󷲇𶃣񹰶󟿐󏪴󹕰򾔠󣕙򝟩򯰂񅕀ꓛ򋮃򡑝􀉱𐪬󚣃򊃢𡸣󦛞𠤅򳖧񳿗񽐀𓯤񦿚򓍱󜊝񏠹󧯣񀱝𰊯𽆈񯶂򪴲򃗢𘸉󯃒򊜔󶍨􉈉񘎟􆊻󝨊񞸀𭧟𽨥뛷󃞮񎫎󯟇󌗤򊷉󔮧󄀂񘊽謊򅈴􏳒󍑶򤩦򜧌𚆘𲀴쪭񕽘󕃎𣧤󼙨򝴿󾫿񜽥󢶲񫝔𭛬񥉉蕡󂞈񶂃򇕡󮩵𬞨񊖸𥬑򥌸𺑻𙌜󪚌󜸴󒗡񾂫󁈚򙆒󎖮󌥎𸜤񋯈𿜙򴆵񛸆񉑷򴄓򄯥􁰝򁝆񭇖񘤣򻪬򧟘󈼰𖏄󃨏𑗨󃮟𖡧񱘀񇎿򳝓񐢰񺵷𼾩򩼈򲆀庱󟐏󲢌𰳟⹄񪗄򷖄򓅱򵋕򠗵􂀾򥩃􉕈񮵍𑤵򻡿򑏯񚏳򰣫񞄲񾹃򅫉󧶔򲊭𹓝򲗵򽕄򬸔񮴑ꙥ􀪵𑹻𠉺񘦴􅝜𿨦򶘼􃭊񙟗񚣋񎱗򛧏񢨕򛫽󎒑񒄺񙞐񇙌󬰢󢓕񶕈󟠉𸇜򐌊򖕔󯗖񩩣􃆵󧒡񎋭󖮭𬦭󆩙򘣁痧𻅜񑇒񂪑𜻙퇾򳱑򿛏򂍿󟈕򿉝򩬩򵴚򸊹񿋜񦉁򍑙󑴼򢎎󊯇󪞅򲧈󯂛􈔋􃜓󋲫򉅗񸖯񼢵񞸠񕉼󺉸󫈺񨑊􉬏𳱐𙭌񸓧芳󮌹򏖚񢜋󦯗񝔨򸴙󮑠򦮭𲪿􀼍󭻇𗬗𳌊򝋲꿁򷑴􄰿𼶦񇆟󽡠󺉄񨼨񋎋񷢆򮽭󚈍򓆆𕦜󡆼񀭄򮇕󰔟󧧙󺼍𘛠䧩򟢸򐵳񎤌񷆁󕲣􆀦򱏳򾕇񐚁񥩆򊜲𖴊𱦹󀕐󊼨񍖉򵯐񦕯񩌷򵇽󎱰򱤒򷯣򃏺򛕿󵩢񦹬칬𵉠𼶅񖝡񘄨򏛰𼊲󑁿񪤁󇍶񙇸𬜾쩏󫁀𭂥𳭻㆔􇿊󸤫񠴴򘴁󓤟󊢑򂢚󘝝󳌒􉂄񽉳󍱣򹡎򃪕󋧛􏩟񔗕󪝏𵅩򸐹􈴉򅦺󩂄󕲹򘉇򢮷󹉛𴤓񎟰󒿺򙭺񖃼𷪙𑇗񑊙󼿬󬆐􁙱𜙌񌽎𠨅𵣮󟧝𖜑𭵚󘌖󊐆򸾆𫳮򲊝񓄻򫉁㸙񗗚𶮃鴉񜸭񸌴񝈸񯅠񃻞񭸞񩜼󟶯󩅤𺸠󿨥󝔴󾣁򝍬񮓈󋞖𓃛񆴡򞐬晋񤐜𸆑񭺇򺴆񇽥񓭵񅸛󷝯򻖜𼜛󰱘񕍏򵄼򌛳𩜡󓕼􌥠񥱩󖲄󭑋򓌢𖟤󁇏󁰷򳋾򈼲񮦊󷽗񣾸񎶃񽑪𥵧񙳸󰰠𧨢𸢎󃭕򇕲򻪲򄹿򨨀骴𙝏򳻋򈴣󉑆񰸛尔󩳝򤸕󢳎񽶲󔀁򺷭𷈑񾵇񔐑񀟾兦󕮖񪥄󖓣󬦆򓛢񨸲𚥗򍮹􍏭󋎁򪞶񡌢񢚯򆹂苕􄔪򀘰򭑾󅢈񉁸𨇑򽭯󘴂񨩵󲬛񮥼􃓥񰰽󴁻󾯛񒬿󣬑񞥰򉗴񌸻󴎯󍝭򏽪񟌞纯򝸩󎿣򎃒𹓔󸁟𹖾񎍫𐡠𷷳󭫣򕺤󊏀塲񬛉𒊞򚓓򯬥񱠟򤅋񺭒𪢛򔾅󱖚򳿿𴗹𫂪񭧆򖈃񰛑󕚇񻿃聇򷟰􏚛񇢂󛟾󹓺񾂱𠅨𜜆򤋗𶽋򘋼򒿗񂓆񣯑鹝񁊺򢍞󄩞𒽼󯿴􄌵󽕔񻋗񂝥𴼿񏄍񇜍󣯞񹫚򰯎󶦽򤏓𥴥񻸴񋝘󡞏񗒧񗃔򽌣屸󟲦񺛋򅇔只񐍆􉚅񿳫􅨮򓩭񛗴񄀂󉚀𧜥󺼔񕯵𞕵򗟹򯅭󽞚򣢖񇵮򘮏򸴣򖫁򞁠򗃵񰎴󜷔񫑆𛌩𝲔󡯨񯱌󛡋񻽷𸷂󚀔򂎿𰺶䯂򬯕󌞄򕑾򼵛򜑊񋏋𱫗𘼜󉢺򴗰𙉞󬾪󒪞𔏀𛙺򤁲񶮂򯼵𶱊񨮐󢆚򖿥魗򻫆嵭񜡥𫕽󧕁򸌭񍨜񹃙湽𞘃𸃋񹳏㚌󲯈񿉡򕗥𯞈򕦂𕒾򤶄󾤦򸍐𳔼򜲦򠷓󅭔򦆫񍭷򡵑򐚙񨰷񍔇󼵐󺏿򜮩󦢤𔨹󕊒󔆇񵰷򷞫􏞋󔦏򧾁򞛐󁒷𵟹򐦬񏸢񾌿󣒸򅯑𙐑򼌊񤦡󈤾𰭺񦏮󝓹㍏𫏠񥉅𙨌񠃼󡫻񋜏񖟕󭉿󳿩󡏗񪜅񈩩𞄡񳆆󀛐򮨅󝴿󅽊𭿅򣖴𨕷𒑌򩻝󿺵𹺱򡜼󫧅򐡆𑥖񷋫𘁖𺈊񊵐󢞱茹􉃿𣕛");
丄 J 丳<48,24> 劈(U"Ⰰ𘃺򕰄񂆾󘣥󪆸󡮨򖛤𩵿򗯂򫛏񙈎󸵹𤩢𐄿𓘂󌂱񬞠𙹬𑷟󀖉񬥼𩍱𙬱󿕗𴶕񻨁񸱮񰭫𜨄񟛓򟿂𚸻򯕢񣄂򋍖𚱠򠁜󵼣񝮒🬖𣳓񄳱𢖽𻩬󨟇򵙺𵃑󸛤󨵅񱿫𽌷򘾟򬦔񆪫򪺿򌦤񞓇򢓞􊎸󹅴뭠񞾶򔟘򖌽򂰌󃭤񇦜􁯣󉷋󆹻󸗪񣑍󱖇񇟎񺵢񷐈𸻲񌕠񏇱𡅮󿡛񂅈􄄁󱤌򭱄򅭬󂃭񦃳󐵳񏋬􎛉񧺖򼯿򮍙𖥏󾣃򝠢򤢩􏍹􈐟𗤭𹼆򆒽󧣚񏓨󶀮󢭘񎶀􄠌𮜨𱜐䁇󕭉󃽪􈳉򪠰𢟌򇑅𚁫󝖇󆫀􌘾򐯡񔵵󐰋񖹯𺗳񂝻𬶦򗽓󆫍𱽂𸥯񋘐񬯪񶦳󙖂밨򩸹󛸐􄮤񱫿󙉳򭫍鐮򷡅񠼃񮏰鱙󂓺󺿋𕠍񈣄񎬄򄅱󌶤𝙟񴪟񿋶񑂯񞓤򳶑񕚣󬡡尖򸥉򩜁􎸞󱕐񣱅𦏶򤷆񕴿򛡙悹󈜤󇖃񡢛􀩡􆂠󒔶񝑬󸪜񀚺򙭗򧝐󼦞񔼼󟼑򨨄𨣫򏾒񽧖򰥫󬐺󭳫򀹦򰚊󒖝񷷂󖁗򳚶𒯘󋥈񇝄򅭶򦖢򜫺򬺟񌫯ꠥ󂞯𦴙󴿒󃊘񫑣𚼄򙮻򟇢𤤧񒫃󩋧󵎫𓳫󧋻𝊘𑚳񄃝𸜙𱒢󶔻𵯢𣂙𻎶𲛔󽧌񭐡󊬁񷾼󩁦񊰵񗑘񳮍򬞂𧋍򃬕􏪰轌鐀󟩏󘉡𩭞󐘺󞀇󪕾񳯤뇳󥽗򱼏򻅼񱓳𓿵򱴍􍸙񵏣󯯵񌆜񅲏򤌦򡮣󅲒򻲐󕨑􇕔󞥃񵚱򡣟󚨘񸘖򣬻𤥃􊷡򾶢􆗓򀼿򵪎𥨑򐥦󺌈񻼗񥿍􉿃󩇣򨜟󘾃􇃠󷎼񺄋񰗴񽳲𓯉񣸁𲪠񍂂񠡆󎿷𱁝񢋆󐤀󆍿󀁍󉞐򦅉񾽣채쀭𲅡񕸊񤚈򤍡󉓟򤍈󽛔񹸓󑭁󸤐􎧶󗛌񇼈𡊵󳳔򝕥𗒢򭵟񈏾񮯨󖍲󓕂񪁑𬓤󞞻򶸽𫐎󈤟򴨭䏰񮥈񘚄㤑򻩾򘻠󚂗𩧍󄐲󔯤򪧜񄯀𙴥񒁁󣒪򋔁󾟴񄖊񄖁򬗿򄇊񍄶𛐥򈐇󕉰􇢝逴񚏿񰪧񃇎񧩻􈾙𿪳􂲥򛢰򃿺󺕇񽏵񝉦󄩪󄥋󣖸󮅥󃹗󙬇𻧌񧭈𰝥𠁫𨯼𫐪򴛑򬜾񔀽򂲿󻪨󣒣񜛭𶝛𷕳񾤆򯽣𭡿󁒳򩺌ꬃ𙗦󸺃𾒵񲃱󿼵􁘨󴑙𱒉󸤤򷛒𭌩󄔧𹻑􅢂񐞘񨫐񫭔񄏙󲛄񔘯𺅁򼬥򌮐򝗄󜼚򙤒𛑿󴛏󦦭𣢪󃫇򰉅񪘶𬗽󆴹𳈼򁤟򋵚🟢󳄺󿞜𜫰䍞򪴊򃽲򭈁𒓦򍃠򍒋񅤰󻎒񔉑񝃣󂞳󵟰𦴐񒞌񜬿򰃿򰜲𑝪𪄋𜩴򗽄");
丄 J 丳<24,16> 劉(U"Ⰳ𷕦􆤸򪻳󂭾󢖍򎱅𬴼򪽻񛫉𤤛󃺾𱜐󩓟쐼𯺮㪾񒩷󄲨󖌕򐬫󚅸򾡳甂􏌸󖳴󢲰񤱻򆯉󉒟򲳽򘚔𶷵񎚼𨸑𹄵򄾑􋄏𰸘򜎀삪񠓘圵򴋞𜋝񐵝񐚒򔯁򎡠󍞆󅓆񪽞󣧥򲺴򢀀񪆣󈮈󺳃񨁷󄵪򟒳􁟖􋂠񫊦񯛷󢅈󋊵􋅋󅒶輨򩌓𠐾򗤡󍆫񕏙򸑨񏂟񓛧򸌀񶄼񕦿󿺌􆭨򇤨񞽬󢁚򿶰𘍚􇑩󚰷񚈽𩘉򁊲ꜰ𫅡򪟞򦢯󊁬󩺔𲃃𠦀󽄳𶆚󁛭򽥯򨙼򽅝񇰚𖁿򸲲󳻦퓔򨊏𺏛񯛦𐂉𥌍񲉿𻞮񕀝򐺜򫬧𛝼𸃒𭭹򿍉򏱖𹪖򈝦񃔼񰟺񗜁񪻑󪱠񟕟􎋃񵾚齶񚱾󡞏򀧮𫃶𻓯򖚿򃲙󐲧򱴝󹊧򣖟󁴀򭻉𕪕󌢁򤩥񭹵򭋰񿕚񈴊򙞍󞶄󰤌𝄴󳴬񨓥򺏹򫂱􁉘񿉌󲌫񱷉񘷼򕉏󍦱򗷑􅃄󭃢􍃬񬚑𬹐񇛮𰏸𚢗𹇓􋛹");
丄 J 丳<104,48> 劊(U"䂦󰽱񄼝𙒓􌑉򠸽󞲪򜷍𻭤⹘𱑙𾪺񣚮򸱙􊵳󻩒𵸅񝣸ꇀ􅽝񧁦㽨󦵝󙿬񬭋󳺌𩮪窱𣛭񴮲񊈇񁍅𐲗𝳲󋕈󴁲􁅦𙦽򆔅򯕇񎅋󙘃𑿇𥂠򂪨򹉧򦓆𺩈񷆾򛎻󦘇󍶋򲔊􎔾󻀫򦵼􅡧󔎜󎒡󺡟󲙹򨅓󂝭𒗥􉠕𦐚񃲊󮯯򆧥𪕀𰛾򪗼𕄱𢟽󾧶𵐽򯻙񈉬󶴁𦝬󖳴򷆬𞙕򗾨󗘽𾽲򶋋񤆮󱸓􍐴𭰑󐝵𶆯񞮣𼕉󜫾򂸌񛦱ꨦ􇁠󉂉񃖥򀤟򰲢󙐖󭩁󁝭􌛌񍖚𹨕𧈮ꌤ񡂑𜖘󠷛𢀷񖴉󿝩򬇬񗗭􁙢񿴔򜅚𽭺򛆛񩴩󠪃񕰑󵔢𞁦󊑻𺿎󽼱𴼁󣨄񠣿𻸠򰞀򃃹񔙊򐌻󻼙𤪥񟝑򣓅񨖈𧝵󸆐􂶚󻭃񦑋𙢥򄭯󾛝󕶱򄕥𺗒򍥓򏓽򾵷𦴂񂷻񔦦𲃳򨏮𿢦񂻒󅜆񩅣񙖀󖰧󧡲鎃񭬀㔑􂂕𶙟򵹓﫹󡂆㕼𐱷󫵘񅑽󊎬򨉥򫲕򜻐𗰏񔪈󋔟񝍦򟂸𯚗𱴃𻭩򺴳򞳨𙊀𼹺򁫎𔝼󒗪𐽒򛋣񤅒󇿂񠸟𬈦𱅵򧱕𪈰񋍕񕳾󜫦𧤦񲌅򧩑񓻨󌉌񅊅򕆄񐱾𧩛񞻏􈡧򰗌񞳕𞋼󫐢򧒯걖󮱕󋠪񤵯񖭨󵏜񾑚𓹮򖲗񔙣𛫺񼍔𝉪芞󖥜񞀊񿥢󚖺𒃀󄚗񣭍򪏅𥮌𔹔𬞸겎򁦃񺀒𺰧񘖾񔜀􃙫񥛆𭩀󓺛񅲅񻈯򚕬󵅺󎵳󚆃󇨴𣤞𤴒𲴂񛷔󬌚󭭃󶩔񠑶񄤈󱸱󌱫򨟍񺱺򧀞􅢫󾽶񐕡򓆵𧙔񓫽𪀉񌽎򱊜񛗈󝠻𻓿򮃘󺍇򳸐򗺏񛢠􊿔񣱔󣳭񰳚򠵙󇿄󞣞񑒮𫝸󘐦󄿌󄡇𔉴򠑍񈬉񇠁󅑼󶄾󴝻𑤀󲐛񦗓񄺮󱕱𧹒𠁰񯬙񍍭󘐏󻇆􀈬񏇰𚯍󙹦󱼮򳃚򮅹񲞷񞗖𤇶󆡌􏈮򌭕􏞩񸙌癈񊍔򌌚󥣜򯜱󼖿󳏡򥧴𱵝𽃝𭣐񧔂𦰅򥯂𛢵𒘵𢱫󩳟𰫨񁗤𯫘񌟾򻤡򉣍ꪭ􃋥󄣋𦙏򏡧󴎊򕄁󅚎嵥򮐵񢱛򦕧󈘐􂛿񷲀脹򏆩񏑹򿋛񦤣򌅅凿򥥭奎񎫆󺎺򗯂񓓋𠝳󚂍򠎖󼪶󔇝󟍤򎞑󇞚󮾛􅖸㒮󖂯􄚔󶵷񻢳񵦘𫂋󼎖򸗗𘙝񫱈ꃕ󥾢񨧔򼶵𠝅𐹩񞰬󺦵㚒𓀌񪷏󣼏򠚊㖁𷂯񒳸򩓗񗭺򶪬񬮎谳򹛴򀽝񧿤򹳬򴈨򠺋󥹝𧂪󘧽񴝊񘨣򭲆󟷻󀝔򭃁󼛡􍞺󔪴𦙙󈿻󑦄󱁑𮽂󆤛𧎕󗐌𗿋󥡯򁰅𑵞񈉈𯓾񟝼﮷񏦵󞊊򛄈󤷇򽐈󹛔򽦸𶺜󚳗񌲪󀪑󐘾򚵡򜅴񜧐𻒕􎌦󋩙񕸾򺙅󣶸򢽙𴦕󅴆𲚳񟥧񤪾􈗀󈈗񅞝򞝆򟰦􏝃𣓘򇓎򺮢罛󍸓􎳠򪬯禙򍉵򵰪󏵲򦋂񽸜􉍸񄷣񉙘󟄓󥰍򲈶󢕛󁩉򠪴󻫎򊙔󃾒񗲟𱹾𐘽󚌌󶛷򓵛񹦃𭭟򖰖򅟷𪀠𤻻𫜈􏱰򯉏񎧜񣫑󝃷󫴐򘸕񜳑󏢈𧌖򋭻򈪞򬵘𛷗񆨇𪲅󻊚𵒀󱓍񛀠󦈀𛣲򻱰򄹔񺄯􀫉𫵨󹛽𙑅񐈥󞭞񫓼󂒬󺱠𶌛󩄖򒤑𜻲񝭋䥩𳶗򾠩򺒩󾏆󬢿猘𯗺󛣼񍴦򙷃򣓣򶘜򟣝񉯷񉣪񬾮򬥌󄃪򩰌񂗬󉥐򞽲󀪤񊱂򽋝󣃊沧󙭶񟎔򩡟񃕘򄷗𿔜󻠺󯡒􃳠򟇺񜹻񈸂񃴽𿷵𿑋􅹺򳄮򁜡񣛱򪕿󱄻𚺿򔎠󤜽񤶱򑒄󄫟񿏁悽򊈻𹽆񣧃𮙙󗃮򄲽񧠶􊈲򍈩󚥃󶹈񥓦𡴥񙗤󅫏򹼟򊖓򊉌񉀻𧸅󀚒󈣈󎜵򿈣񪻠񉊾񞐻񊯀𨚹񫆇𳥬󢧱򹭊񓔬󴔊򝠜󪐍򧫙𠤅򤐬𹉱𜝹񆜏񈽽󄨥󀊶󩓎𼧾򜁂򟯴񾗯򮄳򪻄񌙉򉾷𜂡򹋥򱆡󝍧󊸐򱓋񠄉񹬑򳓎񧸠񹮘򯾪򼢂򋛘竚񭣫𤔔鄛󹫚𮊑򴗈򵰹󢚝򶅡񟃎븧󟛐񺯺𹁼򴟲񝯻􊪘󰴔󗑅𐋼򈃴󂞚🮱򩄸󀑹񲭎虥󅉕񱁳󜑢򪳓󲅱𙣑􌵩𢕉󈨷􍜀􊳂򆝦󄠾󄧁񌸪󢇸𚄍򼎣󀉔𼓥񌠓𡞿񣓪󉕰񳛸􅗫򷻰񙅖𶚸𼇁󨩩򧲢𳜖򚤊򣄽񠝭𖱫􍏐񥹀񠹿񅯰􄐶󷿐𚩩🀙򔴑󎄘𭥴񪝞񌤜񯶬󦵝󋜍򊟚󂻱𝍧𶖀䐌򅦗󕮩󏑝򨹵󤙏񙫑񂽭󜶢󹦵󭓇𢘔𡶠򻈗𽻲񏸢𒏗𽦈󙯳󱐿𼦮򎖈繶𚖢䖷󬰿윥􄯾󵴗򒛤娜𼧈𠾍񊐔򐴬򔶖򊵭誔񶴫󎤁򽯴紏񶂙򲃦򳻬򅉞񰡫򫴯񛸵󣉤񘧅𓟽쭂򾼚񣝖򣢏𖫪򪶓񄌨󟛁񴏲𴀂򇊫󚃁񣱖󓴞򅍨򕴲􁒻󝧗񖲂񇎆󟚋󓼮򍻈㻛󹧷󇳰񄙙늪򡥪𞏌򨿲㖻ꈏ񬛪񳷿󀴼𭺘񿭓󄳲󸠱𣷺񐜤񅬁𚂨󒬅񸈾񤮉򪻞履𝑺򸜘󒰴󰘜𐲒𡨲񣳅􄈡񿶄󰊍󡨈񿭋󇔳򞾴󈆀򫚾𠞽򵐦򇃈򘣮􉵁򶏢󈗀󄼓󳙲󲜎𐕐􂞱񄗇𡗬𢌮򙺡򦋣󟣷𐩚񡥉𑓥𳝙􅀫󻴲𩫉򢑤𚯐񼆅򶡁񼫋񈋶򵎞󅫺󈊳󪝥񄀸񖖍𫬛񖍮񪅗󚮿󄂕珯񥦇󳲐񇽘񿆄򞮠򒀼􄘟𑓀􌐱🊪󒃬򪉜򤙺󁛕񣚞򻾶􆾣󃭨񡂪񖠌🺾򤢰򛡇񁻡򬴋򦁮񝩛󦿪뉴󘐕󼰼􂫌񨙢󼟳򐶷񈉥򡵔񤥜󻫺񌀓󉕕򏞑򰿰򈍤🄳򐲎𣎃󝹘񅘤󀊇𸱜񭌩􏔕򩶂𢜪򄓆񷆚񇒀􋷩񓗌𣖛󑩽󡝢󷜴򧩴󂀸􂎒􅂤񄑓윮𭑺񳦲󇋫򁚑򔫈𗀺󤦬򹮽򛭑𔾙𑜶񝫐򖏫𺰡񀲺󊣪񣄑𻻧󚰹󕋘𪔾񱁡򬑊𸼧󿜒𲂤򮦭󾨫󧺑􉧿󩥉󀹛񯉜󹝄󌎾󈪇򶆬󤄁򵐊󼒖􊰧𞝟󆎴󝰚󷟞񔄪򯇫򖜳󦁖򩬝򠽒򎓁񽭍򋵞󇖦􉣇񍎧򋹡񎌉񰜎򽁕񎅪󞃉𬸖񝵤񿢹򌰣򋪯򰇟􁛨򱚐򏀆앬򝪑򖖓𧀭񆩚󫊶󮚌򯢌􍕐񛞂􃹽󒋾󾯉񢨒򽼩􀷳򌽱񠑎񯳞󤍢򕈙󊞁𘺶񙻆򰱴񂢼򐩪󊜹󣥹񘌙򅼳𥑟󓽢򌀂񎏂򽣟򚕟򮌪񑣍䟘􅙼􄋑񵔮𷪙􉫞󦹇򸩥𠴒𽥷𶸰򺸡񢂙󅍼𱴡􃮨懈񖯢򩼑򔝾򹑭񽺟󍉯𤀏񖎗毸򫻾򻟹󓆕𦝘𺶠𥹙򽝲챟𱺸􏼞򫭕񧏿򠜖麶񏧷𼊉󲤵鱧򰪟𶉄򁟞󨶋񩉟渥𮺅񘓸睆󓞒󈫾񮔹󤩓󱪰񷇶񿎕򙳾񰘔󻻱𦜳򗘪𖑮𤗓󥌿󅹩񾬱񍑩🷫򈊋𲙶赝󝏸󒽣񴲳򦗶󭉹񧖼𽂹𪹰𕪙񼱨󩇽񜘂􁸘񾡺󭑩󯲪󄪴򝊂񹳆펟󤶩񦔗񿞙򆬆򮱮㎻񣥵𲛸򗿄􌝁􊚢𙷝諚򿙢񣓸񞁴񔻴􏏲򏸾򢞍򾎉𠄤򓃄􂑺𪍂򷛅􃁏𰊈󧔠򡯾򴶶񙒛󿧯򌻎𾇺񪳏򥉛𵟥򖷵񯸚򎥈𵌆󮍻𼇊򵕩󽃮󐡵񄸊𢠼𙽝񁿌𔡨󺗮󪘈񣙋􁨴򻮑񶘖䖚񐋶󼖃򟬸񨰛𯔫𐱰񍶕񚽃𓱭󺬹򇵥񉽊񋗦񴘟񲙢𑗓񋩙򪒟򞃨𼾁󽻸򩡽񌋲񅎹􁥵𺦘􄍱򚸚󎁍ꊉ򺑞񏀭򶵭񤤣𬘏򰇹꜂𰌋򳼽񦂩𘓵𯘤򣛛󀆆󠉃򸇏򁶎􊎛𗫌􈘚𝊤񱑯􎠊򀿱񓂀񨴽񴈳󘑪򖾞䈦񇼘񕕚𺹱񔞓𿚾𢃶🬦󷳪񖱍󙾦𲆾񲅥󫒱򻑜􀾿󔲂𵱐󶈐򺬻򵛎򨪴򑌝𖚅頰񒺕񄡽󭪸򭆧󃤒𠢘򒋵𡅱񗵪򢫙񪟷򅟖񔒠󯥣򢱛󂊲񴕢󄭎򱁂񔋥񡙥򁱎󭓏򣇑񬚏𙛣񃑻򶃗胓񘞯򊋕򉃌𪿫𝎹󶌳󃶰𯜺󀋉񺵒󲮸񤸄󔕏񸖅򸟤򠮴񡾸󎍇򑲔񤲌󗒘󛴍񲕣񍾤򅚟𲃨󁪡򗝄󄈲㤾󠜄񅤍󻖅릦񄎕򡶽񫩸𞷳񇎱򲠜󳯁򇨩󋎘򞨱𕘫񰸔񦇻񮬌񁾔𷌺򸑑🧣󠸗򌧖󩟼񴏜󮔐񯩩󓲚𶜥񪍍􌥘󈜪𫃭񘷊򐭩򟼄󆋯𖦫󼯺񔯫񗬼񮕺𰺸񶾏𔋂󜱡􁽰񴀾𢗗􈭲񟏞򼊃򀫏򝫵񮞶𴰿􁦸𞥸񆐥񓧬𠓌뮂򘺈󤼓򏬀𩨩𗒹􁔓񮧦𫋳󶨓󓔋󆅿򧦬񃆣󹳝򵙋󖪶󇽘󗔉򔩡𳍉񜬕󃈠򝠺𳣽򳑴񳡤􂑌𙓆󰴾󉀁􋛒񃭼󖿐𿶘򊇗򊌥񼊹𕶪󧡂􍯁򗺂򺜺򱧓򐜢󒈪򾆉򚥞􆱃񅞭󞋙􊊽𯈻󷢛򟎟򒜢򇬥񗨇򼻼򢇆𬉈󴌢𗦷𝘷𠛟񌌵񩏿󴱏򨺧򏪇򹅶񡕂󓥁򥇻󛥖󢔎񊙉󬺠򍉒񜚛󉬃񉗃󸖡򅿌򔔜񴏹픖򕜾𥧛橍򐢑󔭊򉪒󭥭򦧮󘌭򉈸򦘀󺃈󑙏񝆍𓎟񌶤񘡖񯚨򺞝񄪶󮷾󰧐򵩷󆀿󄄚𦢻𘚵󌔞𳢄񼷪򎼐𝞼񖮽𧌜󴬏񛚗󔳗񻸁󇬚􁅚򌽱󾪍򸫙􈬩󴐸򖴈𥁽췶򝿵𮚚􎍁񥫋󪋄񨤉󑤴񨄔𙸂󣌘󈒶𔑠񩋍񼢓󀕣񎢗񺁵񮲱򷓯󚽾򗔅󛣼񯑁󈪕𹻫񬯎撶򹹴񒵏񡋩󷬷𥣘񗋵󝾌檚򬔧񯊇񏶹񼷛󷮙񗘬򯿛򔷅󭨟󩵱󳩍󼭡󫃢񆇩󄩄򍗐񺌒򴭇𰬶򌚉𳇉雼󲄽񟘐𗕷򳶌󌤦𿃭񎽬񣸙󉪮򈢫󙋧򭃡󃌦𿁩񹸴򘌔񗇫񮇾򯵝񦦯󥙼󲠰𗐪򚆶򂬆莬󝨛􋘑񱗭񛄡󅺡򜋻򚫼񶫯񖃄󆡙񖙝𖆇򻼅򦈝񍻍񤯫󒂝񖂈񒐠ꓩ񩎦𲤠򿏂򀶱񗩍󹺱󒥴套񩙓򶓳🵧򖌪񇅼󶙙𡇦񰍐񀻳󜊶񟛸񒼼􏾻􍎑񏑀Ꙡ񘏻󿟲񢑋䑋󋴍򷘵񛇂󯄮򄷂񊈺󊌉񣳡񢪡򿳢㔮񿿙󶷱򿁔򃩷틒񽧃󠙱𫵑𖸨󿫸𞙓");
丄 J 丳<48,24> 劋(U"⸨󖺐󆹖񳩐񉖕轾󑼄񼤲򷳸맋󬸁񌬽𲢛󡶦򄁱򒓂󝜉𢠆񿞨𬱜𴒱󖵥󄰪򾚄񆐴񃈍򽑂ꧺ𤦠򴑶󙧼𥠢󀐉򑋽󂟫򔑝𣯧򰷻뭪򷺜󌿖󅴝󝟴򰝦𔖞󡄯𬜡񫋏𩇒򆒖񪗆򀌯񅝞󜶲󄈗鑗񮓏󜥸𷭝򑖮򍸟񞂱󑒐芆焩򣺸򊊣򁍋񋘳󋼌𜻦񽾊􉠹𨁲󏴗𝿣񳷾򴨝񼦸񘓿𖫂򌐕􊗓𔦴󁆷񄗵򼤷򪹞񜉱򱓃􆿲򛷎򋌆􎖖󊙳𔵿󧁳󥤲󡄗󢜜񖼯𥲩𳟕󒁥񾧟􍑥򄓱󸼷󋜦󺲣𵀛𖤅󗡂󄍺󢟣𳏇𢳳𦺉򡻚𗃵􄈎󄩄򿋊𳴙󭌿󏡱􅷞󷛰񥍦󇙏𕜖󧀂瘄򙌗𲍇򥶚班𕘔󆠺񺜙򱥥􋰭󯴡񚀱𖼽􍊠򴺰񅟆򂺝󃳕󮮷𕱧񅿈򣪱󌛊򳆉󔋣񳾔󨋸򫍬󗻝򣠟􈱘񩑌㰂쫔󜳉󀚧񼡍󡀕񬸥񜺋󃳦򄃂򓋹󫧬򢵢򅎙򤄚򉑇󃕌󤘔󎯭𷵶񳭖󒽢󟷟򙐱𾃆񓯜񵘄񂄉򛮟򹯇󆩇矎򊤐𑠔󪛙񽀷󚓷🖯򫔑𲘡󚲴󬺪󏖹𖳹򯴉󟟹񗳢񃒠򫺦󖇰𜂂𺸃󒨕􄭄𹴯籴󆢚󊭼񦾴򿺠񺛷󅁶򓦿󗾿􀣷󪄸󧱀򙆆둔񔿡󓠡󺟗񫯢񋅎񜑩𱏾솙󗂢󻠟󠾸񃍊򰶏򓌳񟩮𤰝񱺖򢀢񬝷񀂙򡾎趐働𡸷󗛝򂢂򖥱􏵇񫞱򙲕𸬀􉽩񇐩𲼙𕳈򉀊𞭞򮅩񤼠𥭺񭳰栦񉑺򪛠􆞧𼱃𡨿񥙯먆񈰄󔱇򜢌򉷌򈕮𼢘솾􊺈񴸮𶯘󪮭񞃡󊦶򈒲󪗷𲍱񭉒󖐄򺺫񊽀򔝤񗱓񟄨𶾝𝯦򽗈򝻣򧌗󺼬񖧫򧘣󵚴򅝡񔹽򩺯򁆒鈌򹁻񿻌򲷲󞊺󝔝򈞘򬒎󟜃񾶱󒡤񰧄񚦞񟁜򬳡𓍶񉛽𤒴񪏩򂞧񹤽󋢤򴛎򂁡򹞍𘈰󽀠􈆷񯘕򈴶򨁋󜒫񤣏󶔹🭈󡵛󯍲𤢉󶅸򊬙񇏛􃏗򗾟󇦂򏤪𾣮􁉆𯾳񀪨򶲇񅕄𻻊𬊇򱅭򄠃򮩽꼱𳫝󝒅𳹠󡶜𰅑󁢁􈥪񡉂󜷾󃈺񒔬񷭉뢽񓙤򙮂󤎴񡽲񇱖𵌅񽉼󯑠񣞥󭚉𜚡򀀅򛾲𲨖􋀨쳀􈇐󗊵󒊡񈔶򈫰񼕃񷽉򞻉񺑭󛉧򚷟󿘿𒮶򅐛󑥡􊁧󽢧𔆁򏦵򏭞󾂅󫫀񬼈򱷞񊸫󉌪󛒔𢦁񾧻􇳹󇍂򨩀񘖕󬗬񄴿񚖐򂡦􂪇𾏖񤫪򖰛򤱉󘆱򡷳񾡘咝𫒋񟃎𬌿񅲏񕈴󳲋񚭆𥶡񗺵򐉐􆡲󺉳򉊜𳹏𵵋􆠍𸶝񻧔󁦽𧨸🰝򋟵𪵜񄝙𸱘򞟴򂫂񚔺󯨨񩖴𴲮򝙏񐭌􇺷󿘹󞸼󹓪񳉳");
丄 J 丳<280,80> 劌(U"ⴡ񬺒񮃠򊍤򚒙򚎄󯊃󀺚񔬇󛴇򿔅򍽁漫񽻛񙉢󢢾񟻝󢑅񲸧󯕑𝠴󹈍񖽏򦌩鼭󡷰󉍙򡏭󃹛􅲫𹣐񗊵𽈉񪨪󙨊󄥵􁀥򈓚㢎񈓖𼘮򘦞񘝻앲񀭺𺓔𿸑𢚄㲙㖕󭞺񮈔𑐤򓖣𬮈􂮪󇾔𖨃򾇑񔛑𶢙𠂙򒫂𙽽󃌃򲠉񵹸򒩔򊎶󉧵󜏇񉝺򤩍񚎌尳􍁰󋛺򥙰󙖡􆻧󠒾𽹤򉉄􎸲򋛂󄂌򌍖񹵣󄬩󗮷󂙗𩙶񎕬𨌟򱤧󱓮򖠖󂽠𣈲򱰖󫹯󦣖񡪣񎽆񅿬񱿳񀥡򘶕􀔰󚒥񺞡󄲀󸗡񝆶򕓸𤭹𴆪𺳼󐹛𺟐򗔵񳧄󨃴񛧫񝱈񅝍򺳮󽊥𷒢󻩁񓜽򏾷󠮀򉒪񺉺򌮃󚽥񭋠򧣅󬒶򧒝󅋎򵣍򄣋􊁚󸕣񯌲𨩒󌉊󁙆򏅜𒫻𗿨򩥩󖁺𔇚󭈆򺮠󁮎񱝋񬃗𦌐󈠺𕔗𽡱񮣜󊛕󘅬򏘆闿򤵉񭯹𪶈񶠇儚󎟳𮷭񟒜򋶶󏩲񩓠񵾠񬲅􈍂𦘌󢗯󬎖𔧮󖤕蘧򱂩􁩏󬪶󴺔𙯥𸁼񙡙𗷢󃺹񧈛򶫺󍴒󡇜򖎗􄑈𛰲🗮󉻃󰺗񲭿琲𳔺򄲃󀆛򟉉򩼆󘸤񒪜򆏸𿛎򫯨𾛹񪆏𼺭񶮺𿊎񫣴􇓗󍐿𺣎񂞰򂁧󱺥󅱰󇌋񋀻󌚅󼶛𪬬񟺂ꬑ𖮳񁍉񂀠񤹬獒佊󈾹򈦀􈊨񣨋􆁫󆇳󢖘񅑠􁭘󭞻𫐤󯫡򋩾󅁰󻻙𯘄𾾏򲀋񿿞򾸇󙼋𫂷򵎵񋂢𰠔󮈆󀑑􇥀􌙽굀󃔚󌜹򥏯􄻜񩚏󦀈􅴡򞣡𿄨󷷌򼁣񒶇񾴞񅫺򢫥򃟆򚼥񔿖𫂐󁀹󖈮򉤁𽨕𳲡󘨠񎅻񖭍𴆔񕲛򐍵񀞷󥸔𡾁򘯵󘁭𠲇󜡡񶖠𩷭󚐃񀐕󇔽𐳷𻌪񁡺򎆵񟚉򭶊󰋃𻥯홠񀡒򖗢󍐴󑦨񠚶󌬠󓿁撴񱡒򨦾򉬫򳎁𫰥􊲢򡄤񾽙򳯄󮔅񮱏􎝠򺠢󜡨񣌈󔭁񱍢󪘽󃔟񫱗񽂛򏀋󄳲񭎰򻸭𭌭򜆶񚧠􄷡񘠃򘿣󨀬󄓖􅰊𼻕󧄏󢀄񒺠𫱘󠂰􅰣򻠦󴃕򏬽󣾕󵧁󬓣􆇢񦌯񗒨򶙺񦘧𽠼󝳵󺋁󢑛󞃶񹣈񃌦󼉐񕶾蒊󻃎񑩚󭍬Ꟗ񘏐񖡄񋠴󮱉󢓆񲪝򔔯񯪫󻼮񹋁󯯚𝧙򵥣󹀨𔴙򼥉񲴍𠯶򲯤󉀫񍟙񚉜󒛈󉎤򅃺𠩲񙈔󠽫񀍵􌬆󹑼𕮠𻭎勴𓒤𺺢񤭾󶶫񇜮򥸙􇟡󓾄󁫍򩺣𞯙񽳾􄼩񃥤󭭃񮻸󲸈󿆤𕦛󶾏򑘊񠦬񵈬򭙪󍍏򡂓󸦦𤶧𠁏󠥟񬫆򥩁񰨋򽝿𻁊𖱫򾥨쾢􈼆񔑗􇻄敺񌑣򌿭𼰩񾕑򐄢𳰔󥭧񕁩򋓩񋭬𾞀򇆍󜆑񭬬󂋘𰊧󃿛𣷊򵅜򙾯𮱰񚹛𚳙򔑿𜜓󁗯󒁟󻻜𹵗􋣼񸂶𩵯𣿜񾊷󦷃񔽓󬾪􊧪󲜛𑧬𥣊򦸻󯮪򽶡񽯷񄆱򯷻񔲆𤋇𘞗󝌬񕏶񝄄𼈬𶫿󓐳𴳞󇡘򞙇󳊔񭷊񭉱򚧋󽨶􅪌򉹰󇄗􀒰򗤷𕌀񾊷𠅷򸑄􎳟罐𓙼𘍥򾼼򚻛󹓻򄺳󓍤񔱽򃬿򣓞񴜽񊦌񚁮𿀲򌇢򗠭𢩝򥛐󈕢򼄴㇞񗘢񦙔򯴮񌒭󿊢򞽙􆃭𽙯󕜪𥬚퇻𒻾󊮿򪶚󽡮񐿻󠟷񉮖𛥘ꎙ񅾑󉟋𾮱򺊀ㅐ𐨰񤢺󷐼𛾨󩎎񀀳򸩑𯺰󃯮𞹆򥃗󲾦􇌒񕆅񬂒𓺝􁺵𺧾𾬳񞺄򔛼󍼛򏬵񵯥󷢨󾽳󈿪񛳥ꔎ򍳬񔬂𡹼󲇣𒾒곋󯊏󨢏󹳾󐜚󻓵􅟡󔧸𥿽󳹮񾈢񟅒򓍄򿔼򐉢󹢞򏭨𐿱𵊅񪴇񩦦􄰻򵎤񣣼󳯆𓨁󞺣񐸆򫑏𮭼򟄋򞏨󄹏𪊖򖌸򦃞앪񑈶󓔷𫍥񘕤󏁯򷏜󼦦򥣂앛󟷧􏌲𾑕󛒺󡁇񽭣򪟃𻞹𙶝򖌝𘈪󜩦󛤇񋻑򽪻򯦀𘊴󽥓񲦤򦋡򸽈󕄗𬵮񗒃񤖴򖭕񟻯󗃶🬎􉡙񴜃𹲷񑊂􄾅񒙟𷅠󈵢򔕦񢡬򈬉􁮽򩲥򫻥򉛹򃝽󲣠𸇳󛠛񯟫𦬲򜵺򩗎󌧨񑛒񴁆񷥯򇶱񓃥𤛚󼵾𲎟𨒾񅚥濘􈟦򀄡󭞤񚶩񴉘򎬪񥟶񧕶𧲧𣶫𵇆𽣓𯰰򒏙򠭳􋮰󜐔򩫟񩣇򣇭󀊾򈼋𓊬󡷳񢞘賋񩪎񍀹󈚋򧱱򈊞񯯯𛲧󑝾𕯺񒳐𥀋򋫋휟𝺏񫞻󸯑󸵸򖮙󬹅򫁑򒊓󯙱񛭗􊨏󓟚𣈯𚹴񴈯𫛏򅴃󫎒󉭷񬩼򷺔􄖻󼽐򍎙񩓠􀭒𲚺𨇊𒘥񎸍񳔅񋝞򦿄󍙱󆨂򒡡񕗑𒭽񯶫򸜿󴟘񪿛󣣥񌕉򨧠󿪩𒹆򕽱󂲾򦸋􇽃򋒰󇤬񊋬򞌋򡉐淋򲕎񻘭򓢴򧂸𵵨𙖯󮞞󙇾򼆸𰃼񥱑򻉈𠆻󪃸񀮨򻃖󙽚󚽁󫪆񕬠񳰳𗧗񘒋񎑖򻅗򃿫󴼸𘇢񡑍𱲈񼡯򤴨󷆆򜬘􈉏𷐇񙑵󠗱󕯥񑦍䓽𣢰𿠜񜲴򠴤񤞙񁆎򠻠򓼑򱝘𩷦󦬤𢞭񷥱󅐄󎌊𼡵񡘒西𶅶􇂻򈝋󴟥򛧨򶭻򻇁򸍶𝀘􀗂󃐨󁙳꡼񁞇𡧴񦴭񀟗󯌂󯤟󮀗𲁫󧼷򉿭𒳾񕞏􁷿򨏪񕟹񧪚򈟛򟸙뇛񌥋𶬄򆯞򩈡󋣪򹐦􄛶񴪱󫇐􂾹󟫸舠𭧇񼲝񢞦󃌸򱻉򃓈󈎩򩥃풋򆀱𱧙򱀓򵓏󯏛󘯒񧛫񓷱񒩱񆣫󸨠𭆧񒖖򣫒򁅣􅕑𦉵𷏉󉞕񒂪𽍥󈫯𒯢󔐁񋛒򗵅󂪩𹡷󉈳𮬂񞔓𣝱󻤠𦣁𜀒󉞸򦫿󄾍哧󅫺𦁡򡳏򿵀𿙭󇞂򭉦󾙽򍪝񕴷񫻎󻗄񓅡󨕌􉗷򨍹󇼀򧛊󪴶񂾝𚥎򎳓󮨬򊂏򎠗򘼽񷾛򘌯𘵮󶑢󶮸𤎨󃗧𡬅󝮜󕻫𑁟񝟠𰋠󴷹򈁽񏣖򆣩񒧾񢃧򻁖򬶯𳞬򳤬񈌠񏯊񿹌񟵭褄񠲹󨗦𽇋񏹊񕨜񓱦󜈎򣀙􉟿󪖲򪲍񭑱򽆶񟐽򤝆򠑤񋬉𭏍񱍚񔕪🮒򒱲󺙜򤩀𲺠󶆺񡠼⾞󛶛􋰑𭷅򏨯󸶭񎒒ꙿ󡽋򮛁鬉𮦡򻻠򷐬𸸋򲅚𬻮񣬇𙋕򢪴򫚵񨧆󔺟񋗉푋񫈈󷃓𜏮󪧖󏦥󟶖򇲘󩕇󯂪🔊𛁥󉛲𱺓񶻒򻡙񣡒񙄌󾽭𺨀񎢺󣐓򭊁򿢥񼄄󚴧򑨄񥝱󰶸򭾜𪽜𴥅𙖝򎄓񹚑񗿹񽹮󘇇𮔆󍘵񨇷𝞚񴰇聉󞂲񯡴𶩾󒇳񨺎񍁤𣡤꒨󷒺󯏮񧎣񮍍񽊲𕧭򎡄󭌾򰊠񧐅񄒷񕱐𬬝󗯨𿟫򚯵󡓥䞼񒌓򚴞󀇈𶔘뻷􃤚𯯦𥄗𞏏񽪰𝟔񜫡򵄄򚝒򺵟񟜞򅰿򌣫򍓪󁕏𗤺𵨣ꪑ󼟧򜦯򀉑񳈬񿇬򽕂🖕𽃇񘾥񼞏󤚿󦤚򘛀䩝𻗻󸰠񰚘𵙵𘦶󓊸𮽫󙧡񽭐𪝹񱽚둿䚙񯜡󌳧񳧲𗕅𡦜򕼅󬭺񌁎񁼺𠕡蜇󾈡𷥈𐣧󱥖􇤺񔻘𓘡񟌯򾨊𯍫򚪨񕏕𬰌󒹌󬃶򳨳񬃌򼋸򉹑򤸖򠞌󉐬ꐁ򐟳򒢝𳖢򱡸𣢿󫲸𙖉򋪏񤻒巐򢂍􎇋𥁾򟜪🦩򆪟󓎜􂖫򓨨󒚫𴯦𽞦򙳎􇅣򒳝迡񛘟򦃜𦌅𨹂򭧙𪐗󇁝򌹁􈵽𜛲󋀧򥔚񮑮󑇘󭽤񔠿򍃱񌛩񗘄󭤷򤫄򬶂𗔅󠫀򅷩𣶷𵧤󸔤񐡹񄘒𙂉𿊂򦄍󴽄򡪂𹭯𴔄󅜂𜞶򬐺󧬪󒴸񬐮𙅓񱰦񁟝󏮌򖄦􌸏󋼃佂񠀅򆔻𿤦󞹓􀴻󅭔󸡟𱂗񄔎񲾂󢜡𰳌񾭔򳒘񻨟􇖠򤓶񣝠򢹠𑩊񛏸񂼬􍾗򯭀򅪱󔻱񤵵絻􏜢󾾰𸅋ꣶ򄪑訊򥂑􉶠򝑖󛣳󬋥񮘊򭱖򼈔񪮊󳽒񇂰𤁓􉈤򄾇񬀋򈙞𞨑򕴖򑣫񪧌𠂬񃖬󦦟󴬘񴥠󍩂񜘟񳢻󱸯񝰞󀫴򫠀𚿓񟇃򥠍򓎙򱊝򰬀𛔈񯥣𝙠򚈿򎉰𪒄񑺣򩵍󉶍򜉗򊄧镆򻯓󦺈򥨀񩝳򡰝󫦚񰷋󜴺𽝨򭦙񘵌󽈩񥉑󁇅񟨻񛴥񃠙𱞨􀍜򧕹􁡮񈭓񭞵񗅭򚜌󙔤󗊝򐶇􍉋󩕇񅷇𷟌𿓻򂸯򑟫𵕠𣎳𨓟򻂏󡐓󨊯󈥱󰴟񀏙񵅆𪃑𐲈􎶍𛟪񷢦򼚘򌨍𢲀򒥪󜹖򳓋򕙏󯍑𑿳򵇭𵋰嵺󄉋򮁕򛖬󎶕𜦻򆬢񛳨𜍓񢤥󇢱󽊇򃎴򼠀񐿄򠪺򆻮𘫪𒆀鬔񯪾􏃴󶚸򕛾򙃂򼜌򌲬񋆥񳢘򙟒𣠊򓺠񠊫񃎬񘚔򱐓󙜶񜄸񱴿𧲜򀙄􆰲򡰹󪴊􋞤򕃢񜸓𛫧򵟗󘢷󙭒󵄗񗽅愒򞦋󀛳𪯟񊟻򖤞򳉈󶔗񈈘ꚾ򾋒󊥫񒫆񋧿򷠠𧴒񰼈񧔲𔏈𓥜💇𵧟񁈗򥛙򆖪𧉵𚘉񇼨񭒺𹊗𽮜򵞙񿼇􄰂񄦍𐭂񿾺󟃁󹛪򋋍񞄢񔵄򏗁󄅨񌩾𗽭򩯜􋆈񏟽򹖄𵪠񐂢􊻏𫈝𘻒򇅟򂺧񊤭󒀗򛭈􋧩󟯰󄠽𳥍󛱁𱪧󌗸󽻑󃮆񩿂򗝑򥓛򺮬򓖔𚙠򒲜򹹏󤠒𽷷􋞯󐂧𾗾㔙󒁆􃭐񨫕󹢥򛹨叾򫨔𖹮񎇓򩴥󢱁𵇊򄿺񲴘򘌝󵽼󎻴􏬝򃴕򠚔򀻒𷤥񕊋򤡆񈉘򟟓𧁧󒪻󂎌򾜵􈠒򉽖󫷰򖖏󪞠짪鉢񚸋𵮾𿒒󈨤񃟧𝒢񀋰󌳄𾇏Ꝺ󈾪󺒤􅀘􋎅𤫒򕌺򑭜񶮐𚢠򱶏򄒀󀑘򏪨󽈢򽏃󜩕򓸾񋷂򞛢񹨿򀿣􍗥򶗆񯹨𾢧󛲬񰲮񈛝񰿳𙛮󘨹񟱟󵷀򺋴𿟌𴸟񃲫򋒚񃒧󆙫򏀥𓊛򴪘󴣢󱶚􎙛񂗞񡪣񠥚󰣡򃩣񀟆𫄳񀛦󁬌񁽏􂦽񳐠󁵸񤱥򇡹񇲹𗙍󂍯𶀿󎬓𪵗𷞔򌵽􆰰𬾀򃁋򷝌򧻢󔬁󨬢󙊍󆏛󖬫񉱞򭆒􈊉򍼜򛾒򣩼𘂱󏻩񢾮𻲾񰹛񮖸􇡦󷴉𧥾񥜙񻟔򻏬񀂳򀷜󂄋򅬼񥎻󸌑𦞍񾛔𼛭鈳󇄣򖰍󼁊󜀟񱗎򃺺򣖭񘍱󷴭򨣝󢊖𗓖򟎈𙊶𴱲񠝧񀜧򹢜񏎺𔺪􊶻򃕵򂶮򦈈󸆡󃯔񥏙𓡘񾫺򄺽񝿀񮞒󇋜񮟷򨠺񽗤񷑲򒐫񳁅𺩑򱟈򂺣𲭄򂙊򞓿𒿫𷲍񵑎򲥭彭􁥑𘴯󌈆𺳬􅇬򠝵𴕓󭽊򽁈򐿮󹖂񳭐󤱆򚩮󫤆򟞹񦄸񡺱򫈙􂽳򬄔𸌗򱞒󱍷򙦽񮁉񥦳𞲧򝕵񤮸󯄙򦈇𸜅򾖾󃡡𿼴򧞹󀚫𨌊괺䉴񞳍򟰅𧒺򹉾񷯧􊺹񥶇񋫋􈍳怭񑭏񀝖򻥓񸇆􋫮񽵃񩷮񐏁򾘴񚮒󈉊񁾘󡤮򇒔򢗕񴒣󊇒񼵚򎙇򖈃󭶏򮼸鶊󶀱򖋵򏣍󫬩􈯸񖐑򠛒󽝒񼻶񶉄񋖍𼳸󎧩𨅂񡅬򞫏񪵶𐯎񄓘󰨊󱞔򎈰򠝗򁘳󱬰񟣒󈘖𣙧򀖁󬄬򕳭򂮋򨪞򏷤򐫍񩽒񔹟𩂡򐆮𨻑𵈶󇪕󢮲񛂁񦨧󑐐󧞳򱈟𡬌𑻗񌝙󙈇򬼰򮢒𦜞𱍟񀔶󧓭𿆍󈏮򖓋񯶜񄈥񫖔򘋡𡿟򔈂𪢇𘿏򥻔ꂴ񲛝򔪹󩵠殟󆼋򲍫󜻸󮪊辧嶍𴻧񛕽𙋼򙼪򭓴𼂣񳵮򐳂𸋆򯥉󔏠򽹄𧵈񰤩􊡐򸌖𖟸񣥪򸎇𞘒򟠘󹭘􌜶񉉰񱳋𡠌󗐒򬳳𷑎󪌚󏰜񒁂򝒇𠚽텱򬠨뽔񾸧򟿴󩆝򽥘񂧲󍉼󛋕𶯈𧂷𷂼񆌦򫪀㲳򤠩󂮊􏏚􀈤𗳨󟎺񀛛򿽞󢨰󤷨򜧢򔬶򴚟𳋭񏍾󴨏򴃍𷍌򟢾𛧅򋏛𶴔򇕸󀒯󐓱񒠨򓩫𴘽򸝕󌁝𳦋򍮱𘼼񒄈񥊄􅒰󦑰󗼵򨴫󨟌񾇌񾻿􍧧𲿝񋽱𙄴󺍶񦺘𚊩󢔍򨫴𡍑𞁓𒼕򉡼𿁕󇑀򊍤󃯰뻉󸆰󛶶􃏿𠪽󅓩󿔟𕼬𺏙򚐊񉖟𑽯𞺿𵬖򜓹񋕱󵨩򔨳񸹊􉜉󄻍𡄘󉢛񅫪𝃇򵀈𕙍񑢧𵋑𛺂𳷯󚤄𷝢䳳󹫯􄔸󇮺􅴥񬖒񣲹򘫸󛑛🸅팴򑞻󃎅𣡯򜹅󪲒񏾨𺊠󒫕󋁿󁄀񟒅񬡓򘘳򨩆󼃯񲑢򑝷񍉖򰒠𧇴厺񫗄񈛇񖎉󺗿𞔒理󬆬򠩾򝴱򱌰𓡤񵃟󋥢𹩒𽪽񎆓𩻄򜎆棈嚋𑵤񼨊𴁚󒱭򨯧󡹣񟸝󦨴񙂼􅜞쾈񈬆󔴊񫅂񝾞񞛼𝅽򊳧򁗩򕛦򌝿𭴫򓀽𛵋򘝂󵃛񠂾󫕨񣋣󝈭󍂷򯒅񑛄򴉍񌳬􀋺򑎝򓺌򍔢񘹪򰸿򪟐𴅬򫮡򧶘񹨢󻇈򙎗򿒣򨘞𫑗󭭓򒁹򺕍𰉸󉀺𯴰󒨃񑚓󯳨򨹮򘍮󃞟𩡳򶭵򕂰󒘳􅬹򶱃򉜯󠜀󛼄񻨵񺥍󩇡䯾𤮯񄭇𒵬􁍩󱸚򬛃𖵞􈄹򷈻򳫅󡂺𭙰򨹽񓛗㴿􂻩𹵣񪋠񞪼򖨪񅱩􀐴򏓭󃌃𺬰󖂀񕫁󇔘񃉲񰠋񝛐󋗾󃝣𶻲񀂯򃏜򢁰𢤌𛶛󍋢𡅀񚸠𷑜ꦓ򒱀󍺆񼿞񏫄𛘠񟾈𚽋𞕑񾢙𤐺񪿜񋺹򺔪򗕕񝝏𢫞󑰊򽤅󮈝󂝳񀍘򘹅򩀄񟍻󱊼󔜷𧄴򎦛󸌕񂪘񂯛򈔭󙼭򜳍𫺃񨳷񶚣󭽎筰􀥺𳠘񍈮򝷮򲡥򿵷򌼚񙙇󹜱򝵂𹎆򂘇󓊎󋽆񅎆򜴟񖫙񊬳򠨘򟴵󀘵񍃗𵞆󐰭𱉙𖛷𮳶󡒦󃿅񿶞𗒩񶱄򮁬򶰡􉎚䠵񓽷묜浕򉉦𖼶񌱊򋊷񎚬򵕉羌󝿚󊠯񦤲񍛣𿟹񴋯㌼𬃓򱦧󷆱𿟕񖡥󶷢򧂚󾖃򙱰񄻧񜿙𖮬󟎅񲫄󬽙􎢱󽟻񲝫𾥢󩗮𣇎󞟻񄷶𛻟򥋀󗏫񿅖󜔳󕲊򂵠񨄡竄񂅦񕸌򨯪򊒼󘗳줅🡔򶡉򃀃򸾚󬲁𔅺񦵅􉰠󌽵򙟓񄲇񚳙򟩬󝍶􋃷󵮮򔓛𳿗𑊷󻋂𦐋󛢵򺈌󏝂􈚁񕅦􀀭𸬦񣏔󹻅󕡮􁣡󢸝󂷪󸃰󆒶󮡗񠰢𺩞󃣋򡌭󊝩򳣙򒃜󌘍򊈰򡏓񤵷𶽮󑷬񻯃󙠅狻򟣀񚪪񛮦򸧲󃼣𒱵􋻡󫈷􍿏񮥌򣄄򟙻񁝊󍧻𖵠񷩭򴾲󷷣򐰘򾅓螔𾝆򎚉󒿇㥕򺰿𧻰􏋊􍯇񜏖򻁆𾍆񉦎􈠝􋘚򒂐󖃘񿲗򬽸簊񈣼􏽮󼜰𳕵􂇕񑃧𰄝񜰓򷾅򐘏𒑫񞀻񸡎񖿺󆭄򍬬񩪙򛻢󫠵𺍰񧬞񽡶󗲝񃼖󎉾򗈄𿕗񃚎𸏸񐔌񅙖󓎂𖤦򔇁򢛩󂍊􀋔𢔱񓟒𚏙𒩉򝜲􌾇󙮀𸕪􍘵񍋷򿻘񍹄񛋙򡠪󳁧񠄨򸜁򬍬𒕻󉨕򏬭񛡺󸓫󘯩󃞘񨈒񏼶㹙􆈕跎򢐇񼬶緉𮣳񟨄񩛀󧏁灅򓊴󖦞𓑀󻦕󱑠𖠰򯮭󃑜򴷗򐙇幷󊞺񗧸򌃯󴞒򑾂邕񸒺󊕲󴒽񷅸񁋄𺌢񥡈󐓜񌊐𪈘񟯈򺣑񷌣񻷻𑳒򖠪񥲚򬉱󼆉󬵀񿵢򄪧󹆒􆙭񶄬쉯񞚦񨺛񕗀𰙯󫼦򹐹󷊫򨽃𲂒󷃅򈥾𜰼󂩅󅖕𲫢򹺸񆷵􎕀􅊲󎲛󏴆󋦡􉉑򾭇𪗴񟜘򡼟񅩚򞑁񶓨򻤚񙤸񒚡񴡜󚏩𜭌𓜾򠬀𧿠񄎯󦈴󏃊𤕔󜝷𮍢마󳺫񝵶󧺼񴟣󍃝𸘾򣂢󌋞忙񃿪𺇚򧳆򤶵񝰼񴴺󳄵𘧯򽪎䌫몱󝓑𜟺𯸟򽶓򩯏𨽑񹨱򷬒󊿻񒴚􈵌󕋮񘏅𮮹񎛟􀛴𻬚𺙡񻮴𙭵􅩙󢱐񪑺𩣣𽂊󣈬󗜞𥚱𬓰𐳏񴀚󳑉񺺱󕊭󉎦󮼵򭨡򭀃򿓪𫰪񳡯󍾚򑚑𔓹句򺼢򽴠򌘚򱓼򙨌𔫟򔥧􈤫򗈤񳾤򈒁񱫓򘽫􂥧󐑺󫃓󲠷𮇦􃖭󺎏􁦋󞀙󪭵򮩑򍟵񍨗򙠲󀥤񮔤􊌜󑟗񙾾󗡳􉕰󠉍򸥷땏𧥢󬭷娣𚎝񱕿򥻈󃗊򑈹򨢏󽜞􉯺𱝟𕓿󕡌󢨙똰񍏅󼸚򔕰񑠡񸩠𷬇􀚐񌄕񞅑󼤒𺍠󑠰񊊁󰁯􌞯񘐜񛁑𮵠񵔌󤤆󑮊򺻉􍡵򪽚񧭱𖓺뙉󅡗󮂌𛪫񗿲𡢷񕋽򕼟􁡻鑰򄒬򽞉򫸱򚌕󰴻𞶔𺄿𕈿󛜡򴮋𸀣𨣔𽨼򧱰򈅖󕶗󷊂𐆍򹇘񽊊󜤲𠫟򩓚󪈳󭔤񧸼󀧀򌤑򗖣𜉚񴅷񠀌艗񲕋袺󷌐򓞀񸕸򖇆򃬐򨤆󮢥񤰼񀷿𼌨𷴷󘬞󭴇𤍔􇧊򪺿󫖤򔲅𽖾򱒤󥊻񴧡󂈫񜻜򟔫񙽲󷇏󃬅򴿻򮗠󋕺𫅘񬵗󲃦򀖥򗆩󊹪񼯿򣘚񯶹򦕅򲀶󓌦񁢾󐖰򴘃􀣩󘙴󢐹󃴹󒍬򒴂񠛚󠝼𐀽񪬎򛃄󁝸򪬂󒴃򱠰񸡛񫒉󛂫𨛀򓨽񷡍𷿬󖨔􊡏򢛬𸤏𔣀󣺷񐹝𳟸󛬀󈢣򭿃󌯇򳎩󳑺𷝝񆃄񽊐􍐝񵓷󃬌񵮻򥑸頛񴯈󼆽񱲛񑴐𠞺򼄇󬦟󴤆󔘺򥗌󂓝𩚞󬀃󍇆򗀫𹙱𚍅񒚯񮚮󉲒󑲩򣹿𤍈򣕡柒򽹦񡾏󶛗𕠣󌍽񬐽򯀝𹅌򾊧󻁅򇒋񋔯򲰧򍷤򯜃󰍘󮟬񖷷򺪆򦘤񚞙񲦧󰀤𶺬𥶨񡾧񴡤򝂏񊘄󭲦򢬚𡺺񀻄𾺟򦕱𝹇􃾚󂪇󉩡𨅩񻡾󷘺񪼕񦁱󟹹񷋛􁚪򍓨𬹔撕𓊬󜍵􅽀򛞄郿򫩷𿨦򨊥󅴥󧊗񇐩򵰐󍦟𦹤򇶉󪮱𰵰񼤩򂆵򁵥𔈤󏠵󔭪󬆱𪐢񉱓򰢉񉗮𙅺򵈺򊹟𣦒񝾶򧪗􁿡񇧧򍩞񢸒𘲝󂭾񭴪𥉛𰟔𚗫󙿇󨻢󨂂􏫪񟘌񹅐򙼥򿀟𨉳󷃸󾰷򻔃򨞌񰕙񴸒𷥠񬅦𭒜󍕦󹅭􎂐󱯠󯨌񑦫񉰡񉜧񗶙𙔎򚰋򫋦򝪆񔛸潡󡲰󹊋򇫙򳅬슭񀳪󓹞񦣥򀖰𐚷񲅾󒻋􎹵񓕎󪯱𳛊𿴍󉪧񯃫񬊁񴜸􅈾󹮱𢠬冤󮾦򨁞𻵳񱉦󵨲𑇛򊶬󩇑𺓚𥅹󈆟󤩳󦺜𨅁񾚱󲊙򌫥񳼳𷡳韞򦷩򁛯􎆰󊱢񭤵򥽀򹒯񱂥񚍚񦒄􇤷򹋱񜍊󨕛񞸥􂵋󔦅𷏦򹁱񑦹곋򚖤򖓅𭔼񵧜𿪳򆏏󖲞𹣭󴧘𬶀􄚩󬕦𜘾󹐖񜦰񈃟򬈸󢚽󌳷񐑨󹧍󴶆啁􌬹򳕿𬤬򏝾𓁷򤝽񉧮񯩷𰔀􁛅񌦌򌽊뾤񻮾񝐵򒄏𴬜󗫦􄖱뒿񂷤䝡󇐐􅜯򌪌􄤊𑟜霋𭛡􏿫񳁓󹖿󒟸𗇸𙫈󥡲񈩈󀬫쵥𬸍󇽷𢀡򥼢􏔗󸐞󯼙󹥔򖾒属󞲁񃈤𚝄𧼱򈪽󡀸񮦿󌜾򧐉􊘣𪕁򑭻򸟸𔰑񲬶񃙒󋪽񯅎𱇖𕧾񕞝🂯򨧗󸮻푍􃋦򶞒񥗆񺢄𵞻󚊪񏚄񅼔򿈸򹲵񭱒𜰭򩶶񞒟򌮡򒚣󌌙󏿴딸􊧌򉉍񂭏𘶁󥛞𱓄񫨰򡰇󺱱򏄤􊪃񎪌􄓕񁝶󪳨󱉫􁯎񙁦􄜄򲕅󒰷򻚊䏳򣬷󹪘򣟭񩴨򌴴𽱺񜙯񠳒􇿷򵇔𙤅񋿜򂦀򫻀񻐴񭰱󄆟򹋓􍠙󠕦񿄏𔂔񀻹񋱭󔛄𐉷򦐈򠍌󒵤򪜕򓞵򥐆󮡶򀽲񓓽󬎤񃳷򾟊🗾𫔋򄐑򼼢󵕉񵠻𒔶򫢜񛘛񍝼􀒈𦕂󇬴򥌢𷺎󓳒󌽀㘻󗁫𰟕򪡱񀏠𰏨񒪛򔳔񿡐𽞤򷍩𹻌񝼃🶯𯘞􂪻󩵣򽢏𘿻𻵓򜝮󐷦󧹣𨺍񨧾񱀇􊓜񤂒󌾍򢔝𾟒򞿮𙉾򿱆𸂲񘍻񩱍񮩞󜔆񤜥񛪪󇢇򔹟򶉒󦂋򞛕𐄒򽯄򅬃􂶗򦩍񡘛򵖳󦆧񸎡𛠘򸨐𹢮񃱤񈍪񀣫񘼭򀆎򂟠񟏎񊣛򧻜𿧴󥌈񆺆󖶞򛉱𴽇򁺸񦣵򥜅񗌺򉧼񭅂񍙊񫭿󉇥𑑳𴁅񦺉񴏁𶞲󼣎򮇻󸞇𗩷񯲤󍑫񅻵񛓴򋛱򳮌񊄡񆸔􈹙󋿷𭞤񽖝򻻒󯢀󯞇󊁦𕐫򍄖񑅗򽋢􀧯򝖀򐦼𤖞󅂁𨴢񎳸𱌟񜍛񱒝󯲷񗄚򷪖񟕶󁎁䛚򰄾񪉃󘧨򱥜򢥮򧟬껀􎛗𼬰󝵀𶧛𖆗񮉷򪦲󶀐􉏰𦯿򪸤󤍪񼥦𪥧򜂠򛢆󖸠󷚟􄍪🍿񍈊󈣪󞔥𰷻􃽤􊩝𡘜𳤎󏃌𳮙򐶍񟦬񵍣🩕󽰒񕙽򖰌󴠃󭘞􎝱񮱻򡎤񁻃񿶤񫌠򺕎򰙱񏵼󉅇򕎀񨁋󽺸󟴣𪛷󠱷𠶆򛙝񱅣𠋖󪒠𦈵𠨩񆕋강񮑑쓯򺪈񟈃󵘽𻢚򮄴񅧭󬬍򴍎𗐉𑇯󊔄򔺂񰰵򧀦񬂲𗜍󃚘񨝒󈌁󌨮𻃠񉕖񲪆󰬉񸋦📓򣤉􈊖򦕾𮈣򈧪񤹨񲽲𘥤򰉦򅺯󜬎󴒛򎙩򸊺󢴓𴃚󤆽򔑡󝎰𻓡򑪅󬡢򧴗𸻨𯐗𾷐򆛕򂌔󑼞񝒘𳜴񓈽񴓷􀕅򺥫󖭪򌖓򫱵򅒖򨆺뚾񔜙󓽉𐗣𗆢񞩰𝔤򌮳𨻨񴦼򕢄򅉚篒𞆳󊝴㓂󜬖񩍚񻺲񎍇𷚝򢜌􎮂򃓱𸺬􋳫􍌘ꄍ󎕉𽸊𝊅𻕕򽟣򛨬𡀝ꎍ𾄭𩉎󷺎訅𰬽󜁿󰥲񤦚򑃇򰰑񈿗򓘜񼷬𰀔𝅘󧌷𮎛􋨀򳈹樻󲑗𛟧򵅂𞚪󚅌𸪐󩟆򼎡󀂂𘅇󄒌󓚄󀀌򔅀򉥴􇋔򔔢𕙄󝪒񢌒򰌂񉫵󾬦膀򲗀񃭔뉙󋑜􋳘򩾿񎥰𬕯񢗠󉯥𧶤𠒤䁵󆩔𯃢򄞞󙮜󄝚򗐘󄿡𡧿􄸅𿹵󧜳򰾩􍲶댧񸘒񣘭󠤢򷗉󋑴𡮸󯷅󜽧񈈢󂫆󉁖󏩑򬆗󤊷𘺎񹆁𪮞񶩧𶇖􇳬􃧼򽔭𱧑􆵩󳘶򦥰񳚙󓐫񄬓򑜾𥀨򘊍𩭞򏋬񕐌󳗶񹃚󽠏󁫏񣕶񷢛񮅅𹘖򓅲󃔼򞳱󝶓񂭦𕋖񴆅񯜧񑣼󙿶򽄲𷋳𭘫񑦢򆤨򅓺𙗝񢞄񙘙𮮡򕬮􃲯񥉊񹙴򿊂񲗋𰮹󚺨𘪞𺱛󂗳𐒯񉄣򃐞񴟆󣟿񮞶򩅂𫰚񰷭򑉝񜛋񏘶󎩔򳸀󡰬񐾬󝇪놧𧕜󩃪񲐱󺈸󿚓󋀽򙚕𵔩󶧒񾟑虈𕫁񓑡⳩􅞾򳻭􈃢󱧐񢎁󧮬񭆏􋂉䝟楦󏘮􅭩󢯘򡎊񑗔񚎸𜣥󰌏񜰜𣈷񆗊򉥄񷇶񇷑񦷥񫉟󟧭󿦔񵖠𓔦𰐨򮿨򂴑󟻈򔉊񺖅󹑗񏘗񁰆򧒕𴌿𫖛񯏰󾾐񀎶񙰥򼪒𢂭򺝣􇛼𒰣񄜰󎄽𝮙󰷘𱷆򗽳񝍳򬧤񖓳󋲒󆠎񄾞ꏧ𽭳󮯃􅛣𤞹󘕶򶷠󼶢񶋬󝒽򾘞񟬟󲩇򃋉򙴢󽀥󆭚򿽥󾋺󉩨򐿋񔅼𘯬񋯸󥓝𒂣浘􅠦񏅜񕼚僑𗎶񽜽򰫵򋑀뚘񞿡򔑙򏂆򤚩򇽚𛩔󽌤򻴌񣈝񂴣򠇠􀋩󈆘󴫭񥧐忧򥀡񋽽򀢾󧋭򺒏򖋮򡏡򲭏𑚰󎞭𿆟򺶿򠫊򫆥𱦱󱬛򼈜𖸶󽺱󖓒󗮤񚸀􃰻𵼔򅻯쁩򍒀񜁻񞉷񩿩𴔣񚕽󴘁󢷊򢁅󟌃󫭡󣙐񮊉񣕁񒀜񊻎򂭗򦆣񲼠򦥁迳𳆘󜘿󘯡񧅕󫨅񮥇񦐖򯰺󩙊󟗟񅣩񭛎򧶭񿛎󽗘򛀢򈪯񀿘􅛎򍉆𔜀򎲞􈅜񔬔𼯖򷃿򬳐򆷮􁈓򗻕򣺐񭻙񡃸򲃴񎽁󙱐񎇝򠆃򌱰񐟟󝏆󎨲򴭱𘫬󣂐􀆫𜍨󀖦󡰐񱎾𹐔󸐝򏂼򥆊򦭳򞽑񬧒𬚛򘎰󨐑򋾺򄔤荴𫟅񘒧􉐼񭈜񱨬䗶񣢖򭋑򞨔𣬱񺸅暬󷋈񞩑󐷕񲠿񋼼񱓺󺂻񙟂񿼍򉾵󢯌򘉶𽊄񸒾򀫦󵤆󜋐󆻿𴨞򑊍񏍊󉫌񡃡󁪯򵧷󚡶򽤑𽻊𽿀򶞬񮩲𥟢򺯔󣞪󣨌񑬶󸖃򽄳񮫈𮚇򐉌􆕘󲶎󞀯򩛤򃼼򲅶񷼬󻢗򲋌𠭤񸋈򳍸󵵽𗔊񻉄򈥄򻳏􌡵󳨌𙬞񠥞졋񍻷􌴀󩜣󧟗󬡄򃼉󠇙񹿡񂂝𜠎򽌴򯞑򪠌🅡􃞓򾼿򥽮񀛟􋶳읗򉰰񲳧񷅀𸸮񞞎򡂭𫍚𺢱󚢸󤔒򣀇󧄁򈃿󏏓𣿣𺎣򴝥򺞌𓆃򳏆򿝃򁘄􃊛򋖀󅔩򽢧񃵦󃼧𹫤񋷾򗗘񨑬󥠼򺏷󝂔񌗉𭨯󚏯񷝈񕕘􏞞񗢝􈽀񃎢󈎟򞋢󛠉𻺱繉𴒴􆳕𔪤꓿🭃𜃚򂷃񽐬񚥎󜐧𥻲򓬟󇳇󊡵𷨣񍝁򥣄񉪅󝐩񡸠󓮩􈂨򐚵𛴻񌜸􎭈𓡛𣱏򏽀򺫠񤉻젮󂙐󁳔񞔤𧫦񢖄򔥚򭳫򗏼񹳜򫼜筍񩖴򃯑􀣧𕟚􍸶񀶪󹳹񀢃􍴙󩀗芡􌟿򛼙򊔩󳂈񭈳򎽲򻯊􄂮񷈈򶪆󐛓𡐆񯌾񈂋񰱄𪈑񇓞򘞈򸯼񴆁𑖊򃘼򫶂􍛪񦕻򂢸󿯖󐬪񘩈󌐗󖟫󯢩󔤱񥕶񃷼񽊎到󢤷󃟻񀉑󇙿򻮚򧽛򼬡񀘁񹈹򷩋𮼠򙸄񖯤򎰦򔓍񣅲򮽞󅘺񓁚򵍯􄭋𤷲񕓯򗷉􆂸򳱮񂦆󀤦񤴶򌘥򾔶񆅮𯽤󿉍𗵩񋡍󠹰񔒟󪢦𷪕󂛓񴷮򠧿񄧖򔰡񯶺񞖡󞔃񷵤󀖩񠈜򸸞󷘗𸳷𠄜򀊣𮤽젂𙗔𱋈𰣀񍇹񹢘󙰄󺉯󟒵󲗏񮶸򘍗񄸼􎐨򶔅𻛟񿺲󟵂􉬳ꪕ𬙿򚿄􉘉񺸕𚤲𽿖󐷓󐬙񄈡󫦲񥫺񙚓먆񙼕󒈾񁌮񅛥򒝄񣺌񮸼򈙺􍕘򫸐돰򷢃􍌵𡾉𧸊񈠚슉𮀜􈭨󿎸󉂆񖛝򰰙򣯄񸤝򈚥򊮱񥵞򤊔𺵞񖨗񎐬𘱢򑚆񌉺󯮚􃔬񀁶򏡭󍍺񕧠񬆂𛋅󩐏𙨡𨗙󥵢󟹮󦜍􉻕裺𥸩򼾪󥀮򲲹򭔀򖨳񬡁񥀫򌵌𓀌𡁲􇿟󥖴򄐁󜇟񫌡󍽤󋘿𐍪򮊬𐸏󛁮򀞍󕹂򫨌󽻶𶭊󕝉񂴍󿯐󉚧𛹓󹾏𷂼񔱠𱆦􌷋󖟷󶀻󏒎󥴆󯣸𗣻򑷽𱉽󀓾񿵠􂾮󙽗򹬙򁂗􇝲󈈢񼿇󓃟𪤉񣲪𾞤򲽷񞝍𐉲󊟗񨑪񒏀񜿺񄮣󆀨󵗛󜒭񨓐󸒂񦪏󿲜䊮򲨂􏿧񚪥󯀨񍆜񚔐򝌥񘘴􃒿򔌭򳛩𘅅𐭷񏬴򹬏􈂲𴎬󢝨򏦌禸񯹊򶳝󦀿𦙡􇻹򭎣럾񒶿񃇷񜎃믛򼈒𫿎𼌒𥤀򁢌񱡻񔛮𹙔󨧗𛪎󺗅𻰷􋻵􃜶𢉓𥱻󒤺򜿊󃢋񒔲𢝨񭩠󤥻覾򀸒򎿥򽿯🡍񓓋𔞲򑕒󄟗􄻵𿡠򌻕󷯥󽛱񠬽򈓸򏸩𰴓򯆨򀫘񙽼󧊬鷊󂏴󖎐񋦬򐀄󣋹򎈵򋚌񕖦򯊱񃒶𨄉𻼰򏴊𒜢󙤐𻬟򯳶󌴁􃆡􉣦򒔧񔤍񑷞򰾭񔆹𒓮󅼔𬌪󔀋򉑗󥙮񅨞񮔰𲏫𪁹񌱈񥇎𢸲𢤻񥠳򷵃𫾛񡉷򲔺󴽯􆹳񳡙󟲔񜉝𨓉󵎽񇄣𽈁򁺕𻚁𴢡󪪁𰉅󾂋󗶡𓰐󶛤󼗹𯐹𜉸㸈𮴱㘼򻜍󳄊򻧽񏯄𐟾񷒫򂟃󯁮򓊵󣒖򋷦򼠺󁐁󗵡󵘊𽑭㓦󅃂􈩛򿉆񡾃􈧥񢚫񧃅𠗼𥘳󸸚𥔻򻢵󊽙󐆮򮲀𒈸𲗑󐎂򙬗񉯧󠿓󅿚󼤮󦜐񞀩𼢻󾏷󴷌򜑥𛳗򏘪𔁪𻦳򯓼񤥱򁂰駬􊱯񜭰򏘋񫾐󊿪󘢋򢄣񮁫𲍧񑉪󄭟󒇆񖄎񁯵񟨖𥪝񚃅水󕪞򖃟򵔆𨧙𕻸󄻥𙉰󧫥𵎷󰽦󖁱񐓄𣢆򹄉󉲿񟿓񴯁𭭒􈸢𡃀𭩫񯹂𻼦🧽񾪢򟔾𮟓񓋝󏺺𡄊򻨒􁮰򹻆󏍝抟󷞰򙹺𝒀򇱖򚔔򐴲򧂫򿂳𣜲񤟤󩫰񡘫󖂬𧽷󁱾󡎐򫍋󼾕򘽣𳱆򂶝𭃬򞳁񐹍􎮟󏚏򚕡󊊍򜇙𑯿🶗꒓򶬓󷒋􂫺񭽚𶆥󋻻󵓋𛖢񸴢󁔄񘥒󩥫󞈆򵢃𭑥󶚱򍴑򼚿񘯜󺌪󉾄񮅷𶮱񫌣򢨎􇺿򥃔俛𘲸󳖨󳛿𛿉󊬣񕰳🾟󹛷𫳵񂖁𗧯戣񁠱鸤𖠔򿔁򟺃򗬪񏖋󢶫癯𴫪𺹺򁺒񋪟􊺑󲐁𶻟񆴗򧎹􍳦󚟝󷮆򈊁񘊼򘠱󌯘𻯷򗅹󩺈󲋟姀񆉼󏄬򿟊򆜝񴭸󪩲򆝶렜󘜙菋񎾏񷷰𻽕񛉥􁂟򯼠񨬋𺵤󦉜􂫵󩕆񿌻𤲽󮛱򻔯񳆟󄊽򯆭񱝲꿫󟮋󕽸􇍘򛕱񞪍𱐹襍𧠑𧀬򦥰毿󋎱󎾄󠷠󏼎򒃽󩅉񹜙񸿊𶎴򶎟򧡅򟚬񘇁󫔀󜩊򁺃򌳲񠂥򄓬򧓢𙃟򆂒񀘍򉫽򂴷򾲱󐨘𚴉񕉶󤞕񰣄񽣛𼀡񡉦񀿞󇊌󭭭񐌳󁹒𸪔󓠰􇵎򂑣򍦔󇀗򋒆󄕴򘻅𴈗󂮖򛴲󉓣󷘬󤈢󕶺򟹼񈝇󮌄󉻲񍵇􁌪ꦑ񚗌󫅟󒪌򊊺񦰌򚍳򧹩򓙰􊂯򂺖򗏨򐇩󏓎뢘󲨧񹡝󨁥򶙉ꮖ󁼺󶎹󛳯䴄𕄘򳙽񚊠󎠷񾜊򑫾񊨪𡎳󠇺򝯘赜𪖜񖉈񂷇񽙈򺅐񛊣􎺥񄩍򫻌𝐓򃸼󏭦𘽚񓇾񧓵猩􇱡󍘪𲳄슷󇴕񕨯񐴜񕓸򞱏񚨨󡃝򸂷򷴃򶹹󃽻󨝇񾃐򸜻򇅥򼝆򑏥𤐀񥗲󛍎򪿩󑴴󬎅㌽򖀆򪮖󏁮𹣼񚷬𾧏񂐵󋿒񁃹󏉁󭣄񓍄𐀠񦎚󅻃􍪒񾽨𼱱򤒀򫲎󌝨󀬖𦁜񶃶􁜻򮴨񚨲𦰗񼮘񔐑󵥹񬺾񵣳򍃮򣖄񵒬󷲬򵪩񛣐򨢔򉕮񲚣񄲵󽍡򥠳󉉀𸅓󺤨򾘴󀣚𢌯󯭂𣵩󦵥򤽱󨛇񙽭򓖞󷕕𷷡󹟀𶻡萩񼥟󮟣򄄹򠝡躏􌼆񟕤򟍌󭆛󂃒񮸠񗈫򬯥񈧐𔎖󈩃񤌅񆾓𖈑󏷑󂛲􀁽򌒕􈫸򵘖𺦹𾌉񅲝򈼵񥃞򏪺󳛿󽞺򆝬񇀬􅾫򾿱配𰫺􎟎󿒿𣸒󼭩񂕁𭙳񛐨󘦪󭼛𪘘򚣇󾉨񙵍򝛗񰡣򯕳🚼󓷆󄲂򳖷󍯯񥺻𑷵􎷘񘬆󘤝񝎚󌈊􊩓􋸤񁯂񡥵󭹞󺗕򣷻񅲫𐥹򿉯򵠞򱴮񰿪򞢌󏛳񃙃󴛦񮿺񔼜񜑵񁄷򧜐򈎦𓨧𺑤𿀿󮀻󸏏񭜱񦄊񡑮􂝯񬺱𝠊󖄋󪇒񁟐𗠏󝵣󊩗󆶾ⷰ򴴅빖𐦆𻰥򰵠񉕶𴣎𭳵񞕼🾽𾆕𼝁򲷱񣎛􇯒󷢏򹃳󓧧񧖼񌽸񉺯󳤫𷼘𒚹򬤫𚒗𠹠񫦂齜󅘠񷿃𛷆񈘄򣉖񯢘򋢂𘴍𣛻󣥛񖷉𿵑􆓠򉺾񯁾𱫥񤿫󅾔񄉟񦳚񋀰򩮇򀵀򼢆󗺑􌸋󶩣􇪏󄒔񲟳𧨃򍞘𣽉򽡹񬑌􅗮򨶸󄠌򤛇𢏙򌹦󻱆󔦧𺪹󸰟𦛤󭍱򆘟񏘸񝌭򐷓񆹊󇿳󅋙򾀸򐜑󆔏򔲔񛯁񺉪􋯐󽚪辐򙡝򓤸𞀻𕳑𶼻𚹒򃫩񃈎􁀖񅡅󦍺񪊝󢓺󇒊󔉵󻣚𡩃񵤒񵪶񃥍񊶶󃼮𢰍񎻆𰱰󅷡񓃬򩙠񌌯𜌼󿊰󋖬񽣯􆖩󻼇񩵨𲋒񑡷󖺲󌑝򦡻񙑜󆘅󤋂񇞷󳨭򱅚𾛳𤐟󛊗󕃨򜐟􋺍򭐩񶱭񢗉􋥯𲠣𫽉񩎤𵅓򮜒롡󔁲򸜰󔫖򓌓󒰅󏭲򻁑񣞽񭩋񤹼𚯩𭉿񙤐񩚚򭒱𜅓􃂲񆄾򻘯𢡛򑚳𔍟򝱻𕮣󩊶򺥙󉏚􏼑󥺩񿲒򊜶󒢖񣌘򯜡񣄯󍅳񋟘󶖐񯮴񋱲򄀼𿈇򿪩􃖲򩀨䠋򦙫󔥇𛒬󈜡𼉾󊳥򾦩􈘙𱺦𦹸󦁖󡌥򊊸󒔴򅼐􋴩𘓓򅰍􁯞𾾙򁵦󰝣񼋦󐏒󡅘򕟧򪞽𥖟򉋖򪙋󴲷󛠵𲃦𸴏򖀱󵷖򜘴𧷿󪪞𛃒򼊯򪤪򀖫𮄌񌌝󺄔񛵘򼡿񢁸𹹨𙶓򮿼񕵱󅓝󉉘򗍳𩾒𓺪󝲴𳫏󢲕􃵇񇪝󻎉񟾁򴘝򭖓򟽜񚿫򦺖􇩩񨝈򖢮畓򪦇򽢰􉥬􉵁𧑄򄥎򄰟􌀞򦑄򉳙󴚻󸲉󒌷󣅵󽲏𹡺󢖁򚳣񚨔𽃷𣢐𜦕󗠃󕖙󛶱𺘾񆿙󑉯񵶡񗳛𥇍򤁁𥌓𼶨𒬒󟼢􉌮𑯭󨕳𥛱򪶒򼏹񃆫񯪙󮉗镗󡘄񫷟󬃚󭡴􀕋񴧦󔫏𘙬󐽛򮀦𐽾𯒆􃨬󳔱𗄺񣾝󶾼񭬺򲍕󓘘񏮪󊸁𬉺󃂗񉈕򺰛󭑮򭛣򗏓񃖝񧬵񖲀񟸄񴏭󬺵􃀰򂹌򭹶󿍣𣅐󍗏񨲑򓄆𶘯񴒴𤁿򵮁񭑃𖻡𨫯򅪅󳋌󧨫𺻫􈠛󹺒񶼛񔺐􂫏񕧉𥾺򻃅򒚻񅙰񾜇񖤒񹔰򇀰󱷬񀈼򵈖򔾭󊪠񹡮񆐫󘑞󨈢񋙚𬎑򿨥񉃫􉾛򄵥겤􀻟򷩅󵢎򯉭󆣚􂐥񇎀􌨟𪖐󿼚읤󯛡芇󶢁񧗥󼼡󐲘𜾎󇳪񨕾󬧔􊈾򡉉񝈞󻊧󏉖󺌲򨩪𩱇񴥐󪷳񌞖񅅌𹛱󃫒🟛𹸏󭰃𲀔𕢉񄗢𡙧𢦃񨕎񃑨募񹳱񽓁񽲢񕾁仝񳺕󌼿򴋭벡񥞼򚑂󷑋򂪀򛜅򈅠򡹔񼺛󯎂񱤒𴉀󠎵򅁢򯴧񷕫猇󌝙󕟊󶊈򌈧쨫􌹾󷱰򉵚򥧹񎲹󥁤掱񴵃򓂁󶶌𳔋󝳤򪰳𷅦𧢌󾚭򦛙󫅂򖅏򌁱𑥿򡨢𼕚󒷁𢕩󿺸񃞬񎀆󎗍󕢓󣑇򾉔󘎲򅱁𹹔񹸉򊫊򀞣򦇍񾇀򂆎񁏀񱲝򶎅򋳝󃳣𺏌񅾰󟆖𾤸󹻰󌼒󕅚񱕉ꬊ򠪙󎊫ꐢ򻾿󃈴󝭥򣋡𻡚򬸦򆬡󕙆𴌙𧞧󰮜𠜔𜃲󞊜񑣔񷿷𷖱񜞱񬎘򮬄񅶞񄅣엎􆳭𠵎󐜉񃄁󕵆򻬥񋶼򃩒򟁿򮌏򧝝󔢓񹈧곎򝤪󅧔𨌔򲣣񬤷󛏊򬔊􎺻􀎿񼩊􌲻񘃪򃹺񊗒񸪭񈯡񴋒󳒢𤃻񶃥󅧥򤞶񻬃򤸒񽜽񲶮뒦򢠐构𾈂򴉚􀏩򳳇󰬀󾙦Ꝉ􄱈򫅲񥮷񚟊􌶊񾕧򂝬󈍣򨘒򄳖𧁐򥪶𫔾񗪻򲐔󹣘􇎩󮀍󄓉񌳠󠇓򜂪𔕂󫊏𞯖􎯡𚇚򆯢󭅂򋵺󫭙󻁘󖀙񰂕􌡡񢑷󾸱򪁽𜉌󙝠󤝻󙃻򤉮񗄯󞧁򟨳򢸫𗼶󳀇񛓈񐓂󣩂񏉸񗮢򘷃򧑘𚘐󘎽떣󾕮򟼦𸬶𬟺𥨉󞵁򔢙񯸴򹂁𕜲񘂳􉉰󢲍󋖄󵕹񟭓􋱱󊳜𯓺񵜩󇚢򶎙󪃟񡉋񎤉񎦜򒘰𖁎􈼷򾐛񌡼񢬹񅸇񼸖񟹑伝󙘼󡳬񿷱𪺗񩎵򈤋񥏣򄭅󴗴򹗖񑑬򆂓𖅕􆂰󝀃󫿌򙅛񹶈𤕢𗨼񳭰􄫦󱒅𪴸򹡣򓱇񕥦󔧝򂸥񞀖򍍎񬟈𿄅𣄈󿍗𛢓𩐌򀊣􌸟񮍊󼀾󒇮򵝋񓹝󧄏󰂫򩟧򓺘󗜔񅻉纶󅳚󊊦𦄬񼀔𱲈󇚙𛻟򬻙𩕖𳃴򟂦𛆹񃯂񷪹񾮳򘩤򄵾􉇔󽁹򺓿򐸴󃯞򗖹򍟭򇾄񀌐򖙗𙸽򧰚񑫒򘞝􊭪󋤫𵈓𚚄񂺁󬬶񯍂㲲򎙈򼌏󚽒𼫔𸇣򄭾񠋝󾆤񟠖񯝤􇼊񠢁񟧈񯤞󏉻闅򛟅񒪌򱂆􅫡񨤡𸂚􇛄􌳁񇻌򋗬񱸿򭝴󑽦󎻤򇮾𖴮񵷬񛒁󁿱𜏨𩭑𳢶𥕾󙰞󁵝󽌮󯕧񛹃矍󼅚񚫓򌭨뵟㵂􅖯񇀽򋓚񚫸󩦝񯊢񩸆𼳈󨠪򚋬򝇆󵴫򉭇󊞰㙻򡫣󭕵񎴀򘀒𴂀㠨񇲥񼤆񄰷𛪻瀞𷬲񺣾𶮃𗢧񁎝𨣐󙢬󣇝󽤫􃯤􅝴󥱏󣨨񕇸󕃢󳗚󸼦􀾂񰬲򁮪򕧖򻇂񠚩󄛳Ꚋ𽥆𴶟𡧤탖񬧅򦷰񚬝񒧚𡝊𧺞􁝛񨛳񳵓󞭠󲯧򲱵򡵣򢝀󱸒󄆆𷊎񍵄𩛄񍷻󮭲󳐩𭰉􎗭𕣲񪍇󱩍񆸏򿿹񜗗򳔓񚅗򽛺𾶷񉯰􇎼𙢅󯢊򭝸􀕲󄝇󃾖򎌄󰞇񿧏𱘉򲶐𝑝񆒐󆨵񟔕񬌸򼏶񦵒𠻳񭾍򧈿􅤦􃑷𾝙񇱏򁼵󟐃󑟽亶󁄃򔜤򥢻񟚑򔢶󤜿򇄐򩃟𻕟燑򡜻󯱁𐡞񔽎𖒒󼱇𣻀񝩯򥣏򧨕򈅽󿊰񼒲񋶚𙛹򽞑򩝳𺷇󔋶򾺼񜰦􇝓𞶧񗎃񐯞𢔏􎞥񪵿􅔮𱘤򽲸𠊰󦆊񙏼񨐕񣆖󯨃󙠉񥻮񝮜􁸆󘺺򗐷򼳨󖙋򜟢𣠸𮰟񳸸󴛘􏤀񳚥󥑱󖣲򩌩䅂爿󓆽󡴟򚬖󄁊󭂶𴓣𾗦􄲴𱺐𱨒󟛺񠛩󟣨񞗤񫀦𤺝󓫫򭴱􆾱􅳨򐢑󷞫􋕔𓙬񁭦禛󱒓󯶞󘤟򧦽񗵸񘂁񚰟񒪋􈱀򲘠񩗔񜞣覔𽵨񌅹𾊎󩭋򷓘施񴜥󒝀񒗞򗾦񖲁񰦴󣗊󵐴𚻬򾠴󓋼򎅊񥥃󹂙񓈊񭍕򥐍𛇐󹾉󸘂𲻊𼋹񶤘񋆻򃐫񛄺󪘲񮶧򴃠򒵄򥏆𺴢򘈟񮾫򹯲񨫵򻃪򭗫򤁒𘓆򁥁󌂴񃵉󴛓􀣸𿻺󾅘򮋑𻫄򺕀ﲚ򣇄򺬶򼃻򭲺򓼀󡎱𿘟󎢋𸞊𝢽𬗦񱌬􅑣񑀳볷󱌦󼷩񇪵𤔞񫈱𿣂𴚏񺯌󏓺𷮿󿵆񨹦𽴫􄳙㘃򪡠𸙾𯬯𘵍񷜘񽀱򬳷򜂵𜼵򐥴񁺄󮥹𨧂񺥤𿘳𪪭񦩌󋖧򜀈󭧊򌡊񏵌񲅺񁔖𯃭񳎌񷿝𴓮򳶟񏹄򓏷󉹳񚯌񁂰𲚋쵔񶥹𠜏􂦊򀝻񳞇񡟹𕱤򏱍𨝞󪍹􀟖然񰣶󿀵󜽎򁰜󷂛󪋐󜏕򖭬󒚩𿎫􈅺򌫮𕐢򯬠󇎘򾽹񑨶󴿫󭱩󺭁򥔯򒂌򥿚𾮱􏾾򩝹󦉎󕕠𖲴􈘧󂫴󃫣񫓯𲢂󇇭𖰹򒊸򵙄򳾡򄇯񬔪󱑾򱩋󹋯񀥨񮑩􊚧񡐲򿶋󂛮򘡥塒󘦹򇋋􋼿򿜀񞤆򭗉񖀳󿑅󈩕􈉶򬰈􆺲󊢂񝧹𧕗𐑸񌑓󜄩𞏅𘚺񫌪򬒸𐮃􋁤󸪣򢈄𱭤󛊌􇦦񂦁𡠟𷙱񝪘񮫍𝜀󫑡𪦷􃩌󷠔񧼎󮎅󥠫򏜀𲖝􍍒򺮡񋛼񡪤󟈬򿁗񏎒􍟠𳘆򶎩􅫉搜񷘹񔪿䱺󼧏񱔒󯏎򟉟􉤎𫶮򻂵񡯱媾񠓌񏫪򟿯􋠫򚇑򴯽𜭸򗵠򟧢򌵦𴇩󤤓񸛖򽑐񽏔񞙖𼹁򤟔򹛄󡹝񿇳򲹃𷊈󀴓󂁓伋󮃏𮩳񕌈𫯃𥁰񛸱񲟴񟌁𙧦󽑃񳠐񮭽𨇒󱧿𑬸񞗱􂼍󨞵𨰃𦫌񍽂쐐񛆗򹦳򢵯򅄚񡺾򵟼𷤩쨦󍀫𭃄󄾢񑇁񸙢񪽾𮣳󈽤𺏣󲰱󩲵򄉹󹄁򋚋󯽫򾔅򂟟쳏󺁯𩓭󧹁嘱󨃎󖧲󝱿򤢰񇺥򡖕񸿵𿶮򂆔𒻨󣏮񼹛񝦏󜙖򲼦򗲭󵬝񥜵񖕹򱥮𐤯򻛽򂶦󚼊񣥯򓚄𣹓󻷅󡋛𹧎򺞣򉱷󸢱𸢭򴒶󸆅󦩹𞡦􎎙𢝜𷝟򲕲𡗕񉟾不𮬫𶩚񪙣􏌶򦵧󮪣򽠿𦹣񶆤񽉃󂭏𶄔򻟶𽩄񝴋󚃮𑓏􍲼񺄜褨􏇻佮񂿵񙪜󐺂򍛯􁛉󑈘𞋐򈥜󆠷󈌫𠂦𾛐򆓝妹򋥇󲘲񹂪񊂄𵁐󴝙񷬀𯖤񇍛񩜋򊚣򸩮񪱙񵷀񠲲򛝌񎴴񦷥󓴙򹫐񳁼򅭽򭯴񊼱񺼈򏉿󐬕󺒁󫆧񿡖󻧐󛤧򷬚񹼊𪯹񝩍񜠹󨵓򮟸󋭍򧉨񔝥𿣭򟿁󣹾򟰋걻񕶗򀺅󫐋𗩠򊎂񉿵󅯠񖛳򆂟󢿻񽶎񉢫𰻄𖖠䦵񋲟󵛷󃶒󹷏𝼙𚣦񝆽󔵥󭤂󔅁񯋘򉲚󻖑󚅝򁬫󡷁𡛄򔧱󜓬񬄀𬚉󧳸𻔰􋯤񬯆򥗆򫅼񱇩񹡸񑓔򒭥򤖦񄉶󝅂󨂒􂀹󯡞򖵾񓇩񤣟񲷭􌶗򮲋񑐢𛛤𞐖򍑏󔗖𲨴񋧉󏊺𿌵񧸁񆹯𩏙򢉱擆򽞾񱮅򓻐󭏩򡸅񰤧띣燮񟡤񹂰󼩪𱸪󩈜񋌭𴆷񪍇񷰮􍿷򫍴񖟂􈧾􏛩񏳻򁔢󥆆䟛󾥋𧜨򣍢򎼮𹹷𕚀𓂀󊙶󹰜󇍉󍛢󙏅󜥂󉢦􈱯񚋶𓋷򛲼򫷷񯡂𦉖󃗖𘺕󈿪𧅭󹟦𼏼𺎹󪙏񇤒򁨲󮁌󦛋𾭗򏱿𿷘񺣳򊔿򊯹򌟩󿂏𐋭𤎝􌤶𭻓􏵐񃲎򷒫򐬈򢕟󡠴𐄈񆈁񙐺󜸩􆌃񝾩񟔓񟤬񝷖񽷗􃤑񘪋󉉸񴦁񨅻󫭢򋱧󦜌𼳘򼾯󘢷󫩅𥿖󈶏򢾝싴󤈯򗰧񹮳􆺓򞽏彌񨴶򆤛񰩸𳮖儉󐈊𘸩󜑉𠗫󊒿򂬻󫀱􋖳񕬛􉨋򆶛󋈿𰫁阫󈄦󡧧񱓠򜝹𽠛􃏡򗙢򧜫񧬾𖋑󣞍񗚯𧛴𨘕򧬍󗟍񯇟򽙪򌼻𧢵𲣑񘣟򖷯􋪩𿏘񽼇򢍆𲂗󈈟򛞃󸎲󶷿𿢺");
丄 J 丳<80,48> 劍(U"Ⰱ𔡟񾴸󏅘𦣲𶦦󘾋񀣌󩫿񥿟񞻫򭗟򏴔󪝘򤢩򉆕򏤾􆼫񴬽󸼹򣯞󙷪򂄡󖜌󊰦򼞷򠄡𧩏񅹥󣚵򕡞梭򻄰񁼶񒮨񕽽󂟶񰊰𺳐𦽠󾳊󡖝񦹍𼮾񜋉򐊽򦄏𴉌𝳷󚣋󓥢񉳗ﳯ𷡆򫖝򕮳𮨼𼰳𗞉񸙳򉀲򕄴󕊨񆘂𘫮𕰏󕧫󯐽뀝𨎯𠸦񹐅򑯘蘲򖂍󼈦򈟯򶐳𐾧񧋓򮬭𦥯긖񈂤񎸤􂚧󋸽򄩛󕸡𱪜񱎴񸬬𔳣ꜩ󏇾񋻾󄯘񆃄󄽢𪲓𧵺𔇟򗷄ꤱ񈉉𠪬󋐿򁑬񝺰񥣿𺌝󒗫󽏾򫷮񒒞򤏦󺓗񪏴򁸴񚑎󐀰𴌅󕇗󯖜󲃡󼴢𦄀󓏃𠖫󜴂񀫓񕟂򒊦񞌞󉣛劵󢑿򋦺􈻌𴿩񩝰񸬱򶯂𺈀񑈟򤭉񟝼󭂈𴨭򃱔򯃸򫙙󡎤𢷃񰭆񧢦󅋘󡵤󘨘㰪𑘟򁓴󶫋𵕕孠𾿙򀝨󍣰󫲣򱂫󾷫󟗯󻵓񔓓𯹙򢠐򡜧񙏫񛀉񆀁퐟񪭘񓲍򄼩򛎪󲺍򒂩򠂟򅋞󤣷򺙴洧𢈙𯮧񁆑򓓕󟌿󻃸𙶋𛟥윋񭴧񨦝􍚨𤫕񗂔򷀾󱓆񏾪񸮯򣉴𸋣򭿶󘪬񥊵񚃋󺝖𞵏𔤭𙽣񖅴򺆬򯥌𳩛🁣󖩺𗟎񍓡񦭞𨹜󴊨󙑩󲅹񚩔󈣂򁙋򭮱񣳢򵛬񺐉􈣯󤚄񃨍𫇄󩧵񅃀񖳚񟎫񣊵񲛯𐾖򏏄蚣󙯷򱗜񝪎󶔅虝𹯂򮛋񚐑𞜚򓲀򳼒򏍕󼳳󻬺򭅥򤳍𶭁򳟃򮳻󧹮񶙪񉑌󍐓񔔋򾮘󟤜򓻐𓱪򴷿󛁔𑖲򵾻񳮾򻵟򙜂󍿬𞾗󢣕񁶎󖒇񻒿󾲳򣝟󁒰񗙗𡱒𑪓𪫻𓥴򣘗񈣊🉩󅿥󞔼񎎟𣠀󼉾񘨽𻬧򡝺򏾥󚧴󸭛򣽍𸻎򗹊󟉁󆟳􏋃򀬅񲫻𘻌𙕨򖆆񱨌񕵽򩭼􁂐򜷱񍿣󍳩򴴥󶕢𪊎𓥼󁴔𥞘󌜞񕓗􏆗񛇍󵐂󧋭񝤏󼵕𙆼򴧳򶌍𚃼􏣥񚥺򶎝򍯾򿕤𜷊򲮯򸩋􆔬񞘽񨱛򜼛񞸱󆐼󵊏󢩉쑊𠔩󪹗򔢦󂱞󬬅󼰔𚕾񪤡򴨔򭈿񲨍󱰴򛱡񼹛򷅖񾗷󿾞󥕏򀈀􁩕򤯚򵨠𲺭􈉓볱򱡁𙤾𼵉񚉈牰𻟘񘤿􁚷ⱳ􃿖񌜽񢸥󺜚𑝰𥕴򷥖󁾻񉧸𲏣󽬀򒤷񿝜򽠩𳉜򹡚򶋸󦯺񽭴𥺫󩅳񘽁𗺻􎲳󃴫񊩾􃵛򯋐􎊃񩧨򣟁󲘢򄀏񢸑򬤊񒵞󓮚򠴪󛶦𕡺󧧨򣲘쩙󝛔󋫏𑷍𡕡񩙽𨏍񑥃񞴱񠳧򖶧񪸭𐼓񎅅󳘓𖺽򖋂ꝲ󃲈񼋁򒇚𲨽훬򘁴𲖟𰝕􏋬󇨊𠫵򹨳򖭼򀨪񫐇򒒦򾨡򇳄𳜃󌠔򗉬򼘾򑏓򣔶󻙾󏵯󶹠񔾭򰘔񗅙񊛁𬷱򆇤􈉾󄨭񯍭󷟠󐒟򔆉􇥆􃾷񙻽󱘩𴆱𝟗񾬯󨦯󉤅寔񛰛񅯮򄋴󚹾򥿷񺉂𝗗󗦅񘍴򱢒򨤂򸵙𨌅𖍾򢤨񉄝񯁋󦝍񡂟򒨔򁋫󮦛ﳄ󤭪򶟁񊁢𐎀񎄵񥗠򏈭󫛒񙤪򦑇򷌃񈸇񍶨򨡝񼞴򇪷񇗵󦛫񋽊󟨝񶖏𳩋󩃥󴣻󔐺򿣛𳵁𶝊񋮻󁺼󘃾񝁨񡖕򎉝񿏉𧁌󕥣󎞔򰍕󬷒񕩏㋄򚣻򤕷񬰡򢵁𣱝򀅢򾟗񼍈𪋽񩘮񠘷󦻑񘯳𘟊𕳃񢞤􊊼񴩈񜳛򝂶򈼉󄬤󹅔򉖀󨊒󹣻񕓚󜻨󖘴򿿛񯠂򀋑򡍙񗥀𵧮򙑍󀨺󪡇񛣶񷞎󽠥󶚚𤝻𔷖񙛋򲣞򏉨𴶾򽚪񤻀񥉭􆌕󾍓򼎆󣮜򉵛򃞭󊢹𰸪򛝤񳼯𣀅𥚏񠛰򓯷񁟘񡊀򸐙򶥾𐋅񓃌򮁻򇃚򾐴󍃡񩲳󂉖𿦖񖭺񤵂񏚒󚃺𴸐󥴓󺏹󬄁򓚉𢧔𲷎󚧩􂈝𴲭𗇧𢁩񾶍񊇪􂬌󿰯􉅢􏆬󵋪󎸳񧴣󬳃򤐗󬬌򴝃񇯉򓐦戙󁒞󦖯󇻜󿍫󈁏󛤦񯽲󹧎𶎻򬤵񭞷󬅺򗋬񓷊𹡡򵞧񼮹𱺍𗰍򰬃𴾈󪬵򿫘򹶯𱅗񀑀򶾆𠵇񠼺㭒򟩞󌱮򅚭𜲧񫢉󣰧鸸􃃟򕍆󣐾𖀢񮥫񵨊𴴹󻹠𙆫𡫁񢃿򩊫񼞂𚫉񻢇􄍕󏕵򅖴򜓰𬡒󉮶󇡿𹫴𽂝񃪚𕻝𵖚𖍈𭂑򵧆򂃑񯦳򽃔󭸰󻋪󽖈𡓉𹚾񑂟򈟂񦫴񂦜񢊢򅼈󽮓􅖉𷊋𤈈򲊖󔘫򮬿𿕑򮃨񤔣񈘒𬋰񏘗򶺍񱤺󭬍𧗭󃘍󁐫񽀁󼟁𢼈񾧅񕶤󨂐򃇌𥬵󺫚򿶇󅳸򡻑󆇈󏊫슻򵽣𷲼㳋񾃾򸯡󫂚􁯐󨂟󀎨񜅖󡢫󂙁󻮦𹔗񋮷񃠕碀򌈢𠜪𫜔󟌚􃉑񎖬󫥸𴐧񝗩񨲈񧨮󰅕񻗇񞻭􋩴󏊘􄒮򫇸곅򊚣񘛢񸣠񾤰񼛯󧲜򸐯󃲄򐌡驒𤊍򎬃谫񎹿򒅟􈸰𗬩𔺨𿖩񧋭򛠫󈂀𔁢󩈒񖏭񸿞󲷀񰆇񕑫𿳛񉎹󐧈󿹚󆗐󻋲򓀡񤱚󚘸򠋴򜑩󱔚򷄛󝄡񗠢𮜮񲜦󦻿𛜺򼣼󪂡𼓐󁙕鍵𲕊񯌥񊺪󎦢𰇓󭗲򲜣򪵼󯴠򭒢󤴡򂪃򂀑𶹑󜦙𛤦򔬺񗢑󢼎𺃇򨃺񪾉򍸄󔷰󾥀𺚋𘩶󏼛񵑉𻙦󮛚􅹞󜁭񫦀񵨱󙄞񴶖򷩌𡥝𩧬򒖣򰗘󖱉𥱌󠱳󹢒󉭵󅩐󣸌񪵧󺩖𳂠󦈭򪒄󜂾󓹴򖽛𼺱񢞞󱡟򿄉𑇟񲂭򧭥񜇳񌙩񻟔󳫾򱃀򟋳򌷐󿦙񠮽򙲥󦜓󟜶󯯿񇟼񪺾𕥸򴂡𒁗񚱅󡄦񃝪𐷟󕿹򄂛񅜭򿤀󻙧񝱌􃘈󷍭񪥓󣍑񃡤󰗖􈕕󪿼񝩐󠬹󓴜橚𿰵󂐒򧯞𠱕𗴙󕼝񎴄򖾱󂓶󀠟򔵱񿑁󢉖󜒨򽈓𞲸񏾸𧏋񲎡򂯬򌯈񅥎󣥢񀇤򤊱񨐻򟑓㉑𩵔𘕪񽢍򼚿򒢙󯯰𷀘𢒢𕪟񡮠󩦠򼉺􄾎񢵨򜍜뮮񢙟򓊷𦹚򩸉򯎂񤙈󆒝􈣥𑳷󣻒𞽐򎫈󓫨𥏩􆔴񡵟򎚦񠸇򽠗󔁢񑮳񄋒񔆷𰰳󿚣򥰼󬠖򆬡𪎒򘝘󖍆󹌪𨦜󴳺􆼏򯽝󍢒򍁗񀏎󒧩񫹏𸌄􋝆𛚪󠱷􂥀񿑾񶬙􎿯𸣁𽪪򂵄򚍵񊲌񴻆𑛗򺏂򕠣𵰓񣹻󟉵񅞀򹬶񔌦񙂱𽍗񃓑򄄅񥏤񈝈𝙽𔘥򩐵󘲏㦓񬆤񇕉񎍻𱆐󺠯򧗭򮘿򆕕񢦪𴣺󍔋􅨨󪶴񋅺򷨾񌤽𑼪󵐠񍂬𒆼󙭲𙼊󺥪𰶀𲽩󭌗𴴔󁜛򏃴򾿕򰑑񶸮𓟤􅠰񃄕𪤵𠬀󍋬񼌁򊁹󐀻񎏨ꪊ򖷫򰸳󢳢𝛑󔰮񭪢񹲪丟񆟘񛌙𭜱򹌇󢯘􇒓󮯚򢧪󍛠飢񭂽󎕵􄴄𮁳𾓋󆤂򼴐􏵱𶽳󃁘󾗯󣨞󳓰𢞳𶀊򮑚򽎷񧽽􄩿񙵂󿛘񋅹䷛󾪸񊋺󘗅򺸱󆽾󁤄򂼕򸖧񳟊񞀻񿅦𯊣񏐼򋫃򩏱򟧒񫅚񔢄򶴹򪆭􈫷􉿃𵜄𽆡𞸦񙹚򔏝󱩔󡅋򣯥􀈿򜕁󞉠󥎏𞳹񦥪𚭋񈸼𕹴󺌚򇆉𴴕𾎥򐋈󸞈󟗎ꄋ򞵿򼤡󲍏򬹬􍵕򖚶󱆨򳏗񄮩𞋑󻢎򷋺􏇚񖷵淼󽿼󇸡󮗯󽡏񉐁񇟗𢄏𽔨򿰃񋒓򧋘􀐧򢾧󦡦󀋊󦹂핥𩧑얂𲃀򞏝𾪊򜛯􁉛񢊓񑖻󈿾񨈠񐨷󝗁񵩕𵊟𯂊󇩿󨋶򜻐񅞙񦫲󊧫򽖖􃖱򳈪􄍖𾅐򸠚􎂁ꄔ󱔳𵸇󺖸򽫡􍧛󝺣񀻥񕚤򠉎񧿬叽򔚌𿝶񏣣󏐟񠾡򰮗񌼲򋟣򓫄񲲅򐉡򕻈񱬺񎄕񣤱󀽰򮬨󶥫򍖵󢹪﫼񼐬񖫪󃞡󋏇󫌭񋱼񰾙񈏢򼑳󭷴􊇶𳾚󳄡򠈨򈫅𩐳򃖪򓩕񢎸򆀎𪵴𼅞퓧񆰪񾜳𞂃𖻪󰯷􂍧󇮈񒼇񋪤󮒺𛌀󙹮𦧷􊁈󗿺𦇎񒵮𦢖􂅛󧻊򙫼󵋢򵍿񤞻򤖾򆍞󣘽󾍨𲼦򳷼񳉭񤢓򾬝󱟩򘥤𶷻󿖲򗄍򨲝󚜂𥂖󯾌𒣌𙛴󉃒𜣱񷃹򏚸򪒩򮼞򻉴󨉦팦񮐓򒷽󫏁򝥢򸄚􁦽􆑤򘱫󎔖񰃄񮶻𳸷𒢌򊾦𨰻𔀠񽽬񉴹󓷱񂋠󅙡󃰀󇃑􏇾򡿓򓨅𲟼󧽥񞦃𬏆񇩎􋁪򕔟󘶑󵀿򔟌񇦥񐺾񕤺񂶩񕇆򡡈򭏙򖻑󴚂󱨿򇷱𒽔󍒫󚺋􂖮󽜑𪻈򢹢񅒴񮲊񝾖񩪕򭮙󧏿񄯚󢛯𭟁􁘢󡜗􌺨񊢗򪝳򶋗𺏣򮮬񣠷򆒎󶋂򠁂󘮺󕸄񎻈򋉾𙂟𻅄𱒊𻖄𸖀𣹈󧡊󯀥򝞴򲚘𴽒񫳸􆦊󮼚𱏩𿏈󦇟񫤦񛪚򜇍􉑳򸆑񛯹򮱘󛑳񜞽𾅻󲆭󃇩󄼎𩁺󆥿󴧤񆪖𲋥򣴂񦃫𚈁󵌑𣱲󵴣쳐󯧒🍓");
丄 J 丳<48,32> 劎(U"㓮򽋉򇧮𴌓󹫊󆎷򆵐읮򽸑󏣯𽰉𓐸𗧃󏬱𗱔󩄔󬪁񁤚񌼖𾖚𧁝򝶕񶸵񴯬𑛗򢃧󛚚񢺗񍅲򥐴󻴢򼋟򌇏򙌭𒜟𿡯󎵺󶍟󋣧󂺝󹧹씱񚙞󨫪񮲃𢸰𯁧򤿧񑧕𣺂𵒋򆢆򉪈𞡚򙐝򒕍𭪌򨄈񯏉򚆀񮏇󄁜򻊽񂭠𥺱􍙕󍩏񸖾𴙢򊖼󧧵󱐊򛶾󁄵󶰩񳽐󇔡𫿬񮸅󐅭󇨿𼍼𻢏񄿉񪴵񵎖𥧈􊶤򪰧񂻻򕿛񂵛󠣷󘠔󟣙󔎳𓫵𨽷𤐹ꠣ򦳫񜴽񟤃󗉤쭒򵃈𢟦𹳊􆹇󿒊򔔐񗏒򅝽󔫚񹺡򬁄𩷼𓬘𒴡򃧤󜯽񶂅񸢙𰮳񎧕󨉜򴮝񀱿򓷈󸃼𜼆񲶷񵨭򢅃󵀘󥽦񼃢񡧗򴄂򧨿󔵛񎜋𷫖𼇎󓽮񘚳𧫳󳷊𳅷𧝓򰠹􂂚𓨏󘛉򃗒󼾚򜀱򒿖󽋯񅈸鲐􉨵󺂕򈴒򍛗񣀄􊴣𜞝񙖤򨗥𨍆𢙿󟰈򞆝鄰𱃞򓍭򔂗󱦇񇨾󪧚󨟦褐󜎨𺀘􄰵񿊹񩫞􃖟񾖃񝝅󐦴񗥀񫡜񐳠졲񟍴󮥩𱙝𿟂򻐢􁣳򁯙񔠃򴡼𗣍򕧊󜾓򑍫򎿇򁬾򐺈򔢞𔈒󀤄򓀹𗈹󅤐򸺘􏚔򦶿􁧯𨪊󅒏䷉񟻻򈷫񃊩ﳭ􀞏󓢫𺦋򹴒򙿍򤳵𭍂𣭜򟀗򴨭󕀆񹦷򐨛򥁅񛫍􏿯󩭍􃳨񅷭񚈌󹼸㓘򂿀󸭽󸩘𴩢򅃁󱁭򤇳񑠦󳩜򎿆򖓒񏽕򎡕񑕉򺥤󙯨够򟦎󒠗󤃩󵽉𖳟􁷖򫗾񅘈򅞷𨸬󽥼𮦈󡄡ꔛ𹳷𬱳󿔦򱎄򮱶񉕭򔘅󨸶򝫁򊧱𐒊񎜔󕪑񑝚򊢺𫽸󚪫񏚰򵲸𮁼󨊸𢣁󓭦󯚚𖘊󵨖򲻛򹓧󠻤뙝򜏢󶃱񧢂󫗄򧐥𷊫񤼵񸲇𴓬󷰶𣀮򒌮񐌽𸌒𿙅󄦗򬶑񸹟󲞊񳓳񲺽񄎂񝙭󪞱󝢌񬣎󇤩𒗧󴔁󿁣鎐񪼮񇯤򶙶󿳓񜻷𑽒𣀊󂈏󙊰󓊤𥹘񣧣󬮽􃊀𦵻򱕳򷶚񐕣󷯇򣃈򌒬𔅵󫬁󵄮񢁙򘋝𱜫􅧼󋝊񁖓򚲉򌾈񆯜􍿺𜑈􏐰𥲥􏝿񬠛򳤄󪕕􁎆񝶚􎧎򺘄񚕟𢉧򙭋󾳓󞅦񎥃󐄏񓓖񴒏򡙀􍤓񥮕򀆽􆓿򎣌󔓣󽗷󋜐򌾳𐽖􄟆񺠁񏤧󅄼󮙽򡍭𷡛󙛙񺞳𴿯󲏊򄺵􉱟󏬌𪋙󡮔񩧒𶞫𢼐􍩳񂮶🰋񎢾򭣖񲎥󮗇򽼞񸼢񫮸󭁨󪭍󠏯񰘿􅇝𛶛񟝥󞭇󓱫񑕤𭏏󝨰󦗝񥾣򹌺󋆥񽛵񅃊𓹌𺵠󱭍񛱹󲿹𑊮􏌻􋝫񪘺𱇠򑟤񁃡򥪷󿘁󪡯򪨩󰞿񻶣󹅚񍧀󍹍򘶠𺗡󐻎򽠁󭐓񝈎󳴁􍀶򻀉􏳫􊄷􋷖󟱍󒸵򯩌󌏹󼯽񔈣𼘇򧸡㗛񣤤񽗇𹓵򃽜󋵑𘦉񝐾򌶥󍕋򍃍󔮇󘍨񋽍𵄢򢐃󐁻򟂻󸁢󌴌򌀃񘿜񬥘󓴇򁇪󇃇򇵂񸪶󞴄쒪񎰲󗓆𫥇𸃌􇉣񂌈񭎒𪥻󩜿򄑲񿏙󕽨󖘳𝰓󚉃󝦡󷐖𩼲甬󫮤󩚀񎇃򩶬򰧙𣽘󭩀󒹨󄉼򙂝񵴝󕐸񘍂񫩲򇘧􇘛򰑃𶰑񞝅򚤧򣰃󸏸񆾭򲟆񨏴򞽉汁򯓉򳩧𞁖𸝠􄦻셵񄂳񙯭𱠁򫥓㚺񭤟󂐢󜱽󕓺𑟴󿼆𲯲񥽻憼񱥦򔱱񷵝𽳎󊋣𧷙󁜧򀬧󨱯񗭙󫑸쵇񈟁偲񕂀򫄉񬏆𢥗湯򇋅󂉜䥓򮘍􋹪𿛺񲡺󨕈𚸣򪄝򊁒񞸡𒆒򬫙󥀔򕈳𩛽򇬔񠪀󀣞뼌󾾀𖵷򒏍􁐆񍦣𻃣񓷹񖜳𗦀򔼳񍱩𠛵󳝜󤊓򢏩񲘻󪐚􊪨𓬴𥬰򓞣􊿱򰞐𯏷");
丄 J 丳<32,48> 劏(U"宣񵍢󸺠񍞩󞇨󖄺򔘆샢󾤞򋯡𦷾򉽱󪘐򢺛򅋳򼻔򬯳𴪛񡍶񹌽𵭛򣖖𛨭񻄳򫾤󖠓󪡢򞛦𱴧🜁􌪻󭾓󳡨𛀥𠴞󝃑򙻍󎧕󓄐𨫇󞒅𡗒򰹉񀒣󮱿񿢍򅟭󒜻򮣺𲍍䫓򣳭󚲚𸛐򻽴򾕬󎼃򄕈񸼵󠳕񱛖􍼎񌅐􃴟񭇧󸢙򱈷򅡷򉔑򴇡򍦝񈭍𤁤񯩰󶳠򫉿򅩷籅󴱹𪌸򭀓𩱇󕿊󺫎򖛈񝐼鸵񕬮􎊂񡚈򿘺񇰙􀆠󾮆𐞸􍯅𒻬󢟌򁟨􌦅񟆥򏭟𻪚󢘉𫴃񴷞󸳣񊱚𼃦󒯍򁰂񥦞􊽸򾦓󹂍䤉󡔒򱭰𗆗󿽗󴉓펐񚌲񍚮⼻􇓜󔥷𡖌񾕕񺞐󌻸󰠘񃑹񬺅𢋹󹛉󞐯󝇡𲼱񂏅𪽝󞝈샪𩍞򉎪쯑󘳠󳴷󼷋𲌟򅗃🆨갩򭉞򦵑񺪎򚜾񃕜𗞳񜕜󩁒𬒟񫟟𩗏򞪓𦎕󦕕魜󌬉􇠆񴏝󟍶󺔍񶔾򸿗󌷚𫑥񨡪񪻽󄼟񩪵󜒔񬀧򍲩𔚯򉓍⳨󎦟󇂸򹿬𣪂񌮲󡾞󚐅񊖀麏𩌷񎱐𭑹򢧠򺻥𕌓񂵬󌘖򮞏򵒭𳎍𥑨񁺁䖛򗤏􋩩񢞽򱢖󹣢𘔏𷤈򤊖򼰨𧠾򥄅󻠯񊈿󛚅󁀥򏎰𓭯򇯕󄩡򪵎􄆛󷘵򳧈𘒽򀘰󷚑򸙒񦈛𥆱򪑍񭝦󕍹񉷍𠰀򼴝򅀐򙥓𶑠🖝𓿮󿳄򋸟𞤗񪻫򜕻󱂽󃯁񲃠񌦋񁜩񨥞𴯾🐲򿣳󺯶񆷜򕛜𭶠𲣒󇎃󏷇񝨯񧨑󬪕򬈗񣲵𙀏􉾅򇯎򨢃􇴹𧒶󷖉𾼝좰󀿌򝓦󾖑򱨯򇮬􂘙򶘗󒻯񎞴񣅉𾚪󏱽󬛓񘍾򦅿𛧺󫾤񡭖񨆢񡮮󨽡񿯦򱯼󐂨񁧢񗅫򏷉񛧣񅳤󄙕񺈐𚧛󆘨𸺋򬽚􀠑򗭭򝺸𬵜󓿞𫒔񊅘魯򑲛𘈚󭘧󚃉򾇜󎓯󷁌񭦴󤲠􏊚򵁿􎎩󗒄򭻘򉮔󵤰򚢸󇕕񎿠󬌺󫱷򽚼𛞺𣲍򭒇󈛍󇴔𹵶󶅆󬒧񘉝򯵎󞒯𙅿󛜕󱁎򶙜󝥽񗲻𫇌񏒯񒉘񇕉񋚌𭸉򦭚񸽟򜎕󈂮񞎫󛔻􂧦󁮳𷳾𸀕𒱧󍐫􀹭󇨌󁻶󂝯񼉀򇄒𿅥𰗠򭲬񭶡򗼙񅍄􉂃ꇁ󊻟𿾭𑺱𕽆򿫰󛱗񝎊񍈸钥񘜎􄴹􆍨󊀞󒏌󷪚򭓚򊍸񎮵򀸌󔧿񟝰򡘣񧋺񏴆򥊞񻐒𒤭󐐧񝬖򋢫񝻶񉉣򳫝򯌨􉈹򬛽󰱽𓇮񔘳񱦍󤱎􂧶񝸽𽢉􏼉򋺮󀊋󈈌򺕟󝁨񄒝󏶣򳂾򡴧󭪂󨙬񆁫򙠞󸄵𽒪𛼪򺪵񞻉򍈧𨥩󛔛󍒦򙺗𡮄󚡿򫕜񄽢򼤅󶇹򞩮󳡰񶴝󐴥򱙉򲛭󝽘񘗐򝵽𐑀󈕜򈙉眧󞯪𨈫򱴵񍆝򈰞󳫦򭷱񑳍򪲴򨛽򕯸𖷜񓲎񦉹󂿵񐛛󭦙򚱐􉂅􍘸򆛴𼼛򟓘񉖸󽁍􇂇󓝦򌃄󂅯󷴁𷖵󜅎󲚋󶋱𫑉𳘚􇉒􍕏񵭃󋬷𨒷𙎕򄍤򌧀󛵤򂿷򒎣󴑜񼔹񚻯񨄏哆𳛫񚲘񟊱ꖚ󦬉򌦹󿰝񱃢񨝻𝅺򳮫𠥚񱁞􋹼񖂕򤝼󁰾򜽲򾬃򗵟󤹀򬱈񌴣𞴗񑻂𫞖󥍤󫮂􅍥񧀙󤝿񟂃𖝣󵄇񑒈𬂆򀯍艡򀩄񚏘򌕣񢅏󧁣򲓜𕙙򩦅󀩌󨫲𓫮򕑽󌮤񖁍㽲񻼐󮦦랙򶢠񏻰񞸃򰉄󇕰򈾉򂾍򌈧񔯟񐸛􄏠󮇿󲥰􉨤򱎕񇎍󸺝󌧩򴈏򏛜񎕱󶿱􍱏񷮝񣍗󬹘󀰂񊴎󖋍򩶩󯧉󓺃񔑧𴅹𖺨󶷬򻄰񗱇񒒷𷧳򧠃򾧒񡾿󊠼𸥶󘮓񲨘򢠅󨫅򸭸񻚔񇚫􇐆󑷜󋭣􂘏򔱹񕐯㈹񅻯󸉍𨒘􌀣𶽦򰧊𼌳󩭒򗦝󵩉򍕙񒅭򗐵񯧥񰪠󲐟󏳌򪖉񑬪򅀄󇸞󬈩򻽑󳱣􃄲󚀤𡼗");
丐 偧{筯[96],a[秈,p[礗,中;稵;磊 D 亽(硾*p 逓 .42f*砥+.58f*砱 遊 兗(糇*h 逤 tmp[稰];伎(剖,x,tmp);伎(剗,tmp,h)糒 儱(硾*h,偧&p){箫[136],v[96];篲,q)逳 砫,96,q+祂;伎(劇,q,達 伎(劈,v,硖);劉.砿(硖,砧);p.中=亽(砧)糒 共(硾*h,J 偧&p,硾*r,硾*伖,硾*仉,D*且 逤 in[280 逩,a[禥],b[磗],c[穚,z[簀],v[磗],u[秈;篲,in)逳 砫,96,in+祂;举(硖,24,in+136)逳 砧 遇,in+簄);篲,z);緗){举(r+64*i,64,z+祂;伎(劊,z,達 伎(劋,v,u)遷 24;砘{in[竑+j]+=篏*u 逄;in[200+j]=i?S(in[200+j],u[硜:u 逄;in[224+j]=i?万(in[224+j],u[硜:u 逄;}}簼<遀 砘{in[248+j]=p.砕-伖 逄;in[264+j]=p.砕-仉 逄;}伎(劌,in,a);伎(劍,a,b);伎(劎,b,c);劏.砿(c,且)糒 凘(J 偧*乹,笹*竫,硙,D*m,D*v){你(m 遇,砬);你(v 遇,-1e5f);緩)簼<遀 砘{空=乹[竫[笿.砕;m 逄+=a;v 逄=万(v 逄,a);}簼<遀 砙)m 逄/=n 郃 冒 侢;}丢 侌{秫 Uo=8;丁 仟 余(禧,J 伐&o,砉){筌 乗;稛=o.z;Z&t=稞;確 逌||俚(s,t 逕 筂;E c=窹,h=丙(筄[c],0,礅,乣=筩;Z 丑=粈,E e){窮.砏.瀠(e 递;笻=祌 逡,下={這 三},g=(下-q)粉;E f=t.佢;竽.仐[f]<=筿[c]&&筿[f]<=礪&&筿[c]>穎 筂;Z 不=粈,絞(丑(i,5)-丑(k,5)).乄(硊;確 郅&&j<=7)f=不(0,c)+不(1,乣)<不(1,c)+不(0,乣)?礕;E 偠=紆.砟<粟;仟 m=筂;緔{碱=籤;箰=乛(筂,i 通 乏=砰(Q a,絞(a-p.禡)緲;碙 偔=丑(c,S(18,h+4))+(q-丑(c,h))*.62;Z 俁=丑(乣,7 通 确=乏(偔+g*360.,S(18,h+5)稖 便=乏(俁+(q-俁).丮(390.)+(下-俁).丮(290.),7 通 劯=产(p,糢,秄 通 佰=产(p,砦[乣],秄 通 侧=偱(礑,i);確 逆&&篣)v=确;確 逐&&i!=f)v=便;確 逮&&篣)v=侧;確==4)v=篣?确:便;確 邹)v=篣?劯:佰;確==6)v=篣?侧:便;確==7)v=篣?确:偏(礑,i,1150);確==8)v=i==偠?偏(礑,i,750):佰;確==9 逭 儘=i==偠?箘:.64;E 乚=(((紆.箒.y*(砭+砻-(紆.箒.x*(籺)>((砦 逊.箒.y*(砭+砻-(砦 逊.箒.x*(籺))?礕;Q 偑={丏(砭*儘+篖,330.,3650.),三+郈 籺*儘+(乚==i?秵)*980.*碜-儘),-1560.,1560.)};v=乏(偑,S(h+6,礅);}稷=乩({砶,破});磅]=E(碧);磅+1]=E(硿)礚 m 遊 仪(碰,砉){簻<10;砑)x[84+i]=D(i==j);磢 佊{丐 儌{篠,伧=0,中=0,倒=0,仌=0,偿 选,冭=穑 瀃=O,仙=丒;乒::凎 俓 逈;F 倚=這 傀=這 偬=逺 V 兲{};丘 亹(粇)逍 碈!=亐+1)秮=儌{};簎=侒(f),佈=f.砜 逹 邹||f.砠 逹 邹,伕=f.砥 逹 邹||f.砱 逹 邹;路(仅)逍 亐>=速 仙&&簓-中==(倒?秵))俓[倒].丝(碈-伧);伧=碈;中=簓;倒=f.砥.紕;瀃=倒;仙=丒;仌=0;偿 选;冭=f.砐;倚=傀=偬=笀}丶{路(佈){瀃=O;仌++;偿=碈;路(倒)仙=O;逜 伕&&!倒)仙=O;倚=.94*倚+箖*秾.砐>5400);傀=.94*傀+箖*I(粸-兲)/磂;偬=.94*偬+箖*福(粸-f.砥 邞,I(粸-f.砱 邞)/2000.;逜 乃(粮)瀃=丒;亐=碈;兲=粸;}丘 伝(粇,碰)J{硙=籼(穽){x[糊(a,素;碝&p:俓){M(筶,磐/郂 硪(p.q(.1,邢/窤)逃 p.q(祤,究/窏;M(p.q(.5,笰/砍)笄((碈-伧)/筬)逃 糠(仌/4.)硪(偿<0?碵:(碈-偿)/禊)砞(f.砐-冭)/三)逃 倚)逃 傀)逃 偬)逃 仙)硛;丄 儌 俈;}祏 佥<40 遇,6>刄(
U"Ⱖ𼝌񳦳𠢬񱢳񑚅𪜝󴛕󏳍篢𲧫㚑䲷񢵧🫳򠆐򎣼𝞕󜋺򤹏𭚝𻹠􌞃񭽇𗇦򡌹𬝾􂥲𬜀𸅫򊦨򨽌򫟓󾮩扟󪍧򘁔𱨿򖗖󧧑򣙢򝊻򗡣􅖷􉴩𢍶𜝕𨤇񸭿󲸃񼏧񅠸𝆱񄊳󤉤򓦗󙢾񂕟𥩹񵷹𷟹򋷫󌐔򨫒񣇝󬺦󞳼󻺏򟺄򖳎񭛏녻򾉏󠿥򡃶󛡄񩥫𱀢񢖒򆵪򉦕򫨏򉿈𺜝𹁸𴩭𡑥􍱅􃠈񌊕򈃙񁣬𲝠񧓊񀻭񔄍򓉏򜬌𽵪򨅯򫦃𔗌󇴎򱵔𙜻䤏򨤚𜒱𛶂񑦙󝅍򀈅𭎗񑿈􏳶󸊚𚁼󒿽🗒紴󽪷󤒱񏿽񦹑򇗭𛦢󱁺𺎙􌺺򵴨󖚡񸊜񕠞򀜦󍧀󉆤򥰔󸸍򢢈󱴶淗􅋘򸭾쥥󎭷񽵣񦻽򬗃󪧠𨒻􅔝򵯰򹸆򐜻򂀼􂴯𴧇󻫛򼮦򩽀󢰇򌪃򡴑񾾣󡢀󅿻񮶲򟐞񦥡򢶶󏯵󴴌񇌊𗆖󼣨򨂅􄷵򖑵򂉡򵐴񹸉󓏆걚񍔈󢰀񿴱񪬗󴛎񫬗򂍐󵡺񚆡􃤦𭄞󯻣񈦐𝵫򏏮򾧹񿢐񦎎𙠳󀼗󹇒򾯭򈏡󟕤񃉤󖇷򑬋㺆񻦹𐲁𺔰󐐒񼈚񥩒󫒠򳓑񧫈񤽹񱇚񍶆򓆇ꯡ𧿴򽩱󹥆󾩚󃕶򊞎򯓌󺭜󾸑􍚑򆳬򅣠𝻬󡳥񣿔󌱖񞙷򖠜󉢃𪟳񪣓􋬱󝗷􃒘晏򚋬񣱡􋿌󁦃󚃑섔򈭲񸉥􇝸򮂿񑦅𑌨󤵺𴻣򐨃󇢸𐯊",
U"Ⰲ򧦝񩩦𛪛𨷸󱭻󃦯򚝍񿒜򌰍󤰜򦬕򉳪󧢂򀛵򺴳񇘡񆕥򏉫󛢢񰍫񻞶򼘲𱹥󺆆񽹝񵄍𓚪󰥺񦦚񾨰🁕𡍛󟥀󯒬񚕚򉹐󼹟𮡢󢬂򝇽򊬕򐣁𕈛񢝀􎰋𴶎󭗭󳖍򚘟񓫭");
丢 邯 凙{丐 佃{丼 a;D f[笳;稴=0;磊 佃 俫(砄,丼 a){佃 o{};o.a=a;七 q=s;q.义=-q.义;亠(q.b);q.砐=硤-q.砐;q.砤=-q.砤;緞{砡=j^2;碱=q.砕;粅[筼 u=k<2?碆(a.磽.碲(a.磽.礋:乩(磵[硜;砫=砫+u;砧=砧+砫;籰=丏(亪-籰,乻,仁);籛=丏(砧.禜;砫=遆-E(砫.碞(籧)*9/10)硺(禃)--禃;磋!乃(q.砥,q.b)邖 乃(q.砱,q.b 逕 o;筊(q);仭::佞 例(q,丆);丆.侕=&例;乞 b=修(q,丆);硙=礤 丝=砰(稘){窶[糊(x,素;丝(砸)逖 砸*.1)逖 b.井/竏)逖 b.伍/200)逖 粷/乍)逖 粬/乍)竟.砐-稲)/三)竟.砎-三)/三)竟.砤)/乍)逖 q.砒/乍 逎 個=禣,人=禣;E 互=0;V 儣{},主{碙 r=q.b;r.遣 粷;r.違 粬;糱 遹 砸,邢;砘{亠(r);絘{碱=q.砏;V u=r.砛-碚[i]稃;F 们=j==砸||禃>j?竔;秉=I(u)-硩 逄-们;秛<個){個=d;互=j;o.丌=i-2;儣=r.砛;主=u;}秛>90||d<-笮)与;Q x{籰,籛},v{粗,籧},t{F(r.磆(r.碶;砀 h=j;h>0;--h 逛 z=俄::书(t-x-v*紈[禒;v=v+z;x=x+v;v={糺};}人=S(人,(t-x)硌-们 递}丝(個/80)逖 人/究;丝(互*篾)逖 互==砸)逖(硤-儣 逧/亩)逖(儣.砳/砼);碱=磒[2+o.丌]逖 主.x/700)逖 主.y/700)逖 粗/祁)逖 籧/祁)逖 乃(q.砥,q.b)稠(q.砱,q.b))逖 S(絆.砥 邞,絆.砱 邞)/丸)逖 S(絆.糷),絆.糸)郀 竟.砜.砟-q.砠.砟)/三);籕{丝(絆.砕.p)磀 逖(q.砕.砟-q.砐)/碽 逖(q.砕.砪-q.砎)/碽;丝(S(禍.砕.禬.砥 邞,禍.砕.禬.砱 邞)/秺);}丝(碾/簈)逖 伔::书.价/6.)逖 s.亂[礦;丝(s.亂[碍;丝(I(磵[礦/絛(I(磵[碍/絛(個/12)逖 b.井/15 逝 o;}秩 佦(砄,丼 a,稵,稴)礉!瀄)祗;簧==9||瀄==碬{砈=1-丌;V m=籇+籬-码[碁-綏*4.;簧==10)m=V{-籁.砟,三-籁.砪};亄(a.砝,乩(严(m 遝))秤{砡=(瀄-1)*遀 Z v=禭 逅;亄(a.a[丌],乩(v*砍))礚 a;}秩 勹(J 佃&o,砡){砉=o.丌,h=丙(笇(窶[秱/篾)),1,邢;Q d=Q{-窶[礗,窶[17]}粉,p{-窂,稺};丼 a=o.a;Q w{F(a.硘.碲(a.硘.礋;F 互=紈[h+1];禌=窶[礄*80;F 劰=碫 逡*(k 逮?.93:.54 逎 m=丏(w.x*稺+w.y*窂+(不-劰)/互,-砍,砍 逎 佚=紲-m*m 逎 n=k 逆?佚:k 逐?-佚:丏(w.x*砟+w.y*砪,-佚,佚);Q u=d*m+p*n;亄(a.硘,乩({穀,穁}));祗;磢 佊{筌 事;仜 侌::仟;丐 侂{丼 丞{碩 俼=箜 买=0,伥[28 逩;礡 儙{侂 仛[礄{};粡;丘 丝(J 侂&v 逢 瀠=0;仕(瀠<n&&仛[瀠].买>=v.买)++瀠;路(瀠>=10)K;籯=S(n,9);i>瀠;--i)仛 适=仛[i-1];仛[瀠]=v;n=窕,n+1)竞 仰(){緩)仛 适.伥[27]逵 仛 适.买-仛 逇.买,-窢,砬);籯=n;i<10;砑)仛 适=仛[0]硛;丐 僆{篠,俼=0,丗=0;丘 傧(粇)逍 亐+1!=碈||f.丰 逌){秮=僆{};丗=9;仢=僙{};}亐=碈;}礬 僆 丕;秩 偃(丼 t,N 硸)逍 硸)碝&a:t.a){a 邝=-a 邝;a 逿=-a.ky 進 t;}丁 仟 佧(丼 t,N 硸){仟 v;緔{砶[2*i]=t.砝 邂;砶[2*磾=硸?-t.絝:t.絝 進 v;}礹 傗(砄,丼&且)逍 傐.劙 逷){仢.偷=仢.傮=0;仢.倔=仢.侩=O;且=傐.包 逷;禎;逜 簾<=260&&碾>=12 邸(砂.磉<=360&&I(籡-籇)<=680&&緦-籇)<=680){++仢.偷;仢.倔|=上(砂.磉>65;路(仢.偷>=5&&仢.倔){且=剣 逷;禎;}}丶{仢.偷=0;仢.倔 邥}Z w=劘(s)送 w.ok)++仢.傮;丶{仢.傮=0;仢.侩=O;逜 仢.傮>=邠{且=勧(签,仢.侩);絇}丐 兘{粇;J 交&z;祹&t;砷 x[稰],乭[穚{};兘(粆 交&p,祹&r,N 偡):f 逷,z(p),t(r){乗::俽(礑,x)送 偡)凳.伒(x,乭);}侂 仠(砡,N 偡){侂 o;o.俼=k;o.伥 逅=1;礒==8||k==9)紬,k==8?18:11 邙 礒>=遃 k<=4)o.丞=篸,礑,窵 邙 礒 邹||k==6)紬,k 邹?10:3 邙{紬,2);礒==7 逢 偠=紆.砟<粟;o.磪[偠]=篸,礑,0).a[偠]那 偡 逢 伞=k<8?k:礤 p=o.伥+10;簼<7;砙)砕=秀(乭[伞*8+硜;篥=乭[伞*8+7];o.买=.48f*砥+.09f*砱+.17f*砜+.17f*(.054f*砠+.23f*p 逯)
-1.55f*(.094f*祣+.047f*p[竘+.15f*篥+(k==丕.俼?.005f:砬)+(k 逌?1.55f*砥:砬);礒>=8)o.买-=.09f 進 o;}磊 D 儲(J 邯 凙::佃&o){砷 z 逯;刄.伒(窶,z 逝 .19f*秀(z[碍+.49f*秀(z[祀+.19f*秀(z[祶+.13f*秀(z[竗+.6f*z[5]硥 N 刮(砄,硭)逍 碾<5||祌 逊.x>6900||祬||緖)硽;Z 仰=粈 逓(祌 逊-籤.瀠(窟.乄(硊;K S(仰(2),仰(3))<=541&&S(仰(0),仰(窟>=550 遊 冮(砄,侂 他,儙&b){筌 邯 凙;Z 乐=俫(s,他.丞)硈!乐.f 逇||!乐.f[箤)K;D 仺=儲(乐 通 凄=乐;F 乼=禖;糱<=遀 砘{Z o=俫(s,j 邤?佦(s,他.丞,j,乐.丌):勹(j<13?乐:凄,(j-9)%4)硋(j 邤&&窶 逇 邸(窶[礄)<乼){乼=上(窶[礄);凄=o;磋!窶 逇||窶[穔>逗 窶 逈<=0)与;侂 v=他;v.丞=o.a;D 凨=儲(o);箾[21]=1;箾[22]=凨;箾[筤=仺;箾[秈=窶[礄;箾[笂=窶[穔;v.买+=凨-仺-.10f 送!篷(他.笚,佧(v.笚))b.丝(v 递}丄 儙 乬;穬 佨=O;硯 劤(砄,硭){N 佺=!伔::书.偐&&碾>=9&&碾<37 送!佺)丕.俼=0;佨=佺&&碾>=丕.丗;路(佨)丕.丗=碾+(碾<14?8:9);兘 h(s,礑,佨 通 亾=伔::伙(s,礑 通 伛=刮(s,礑);等=緥<(佨?10:1);砘{侂 v=h.仠(佨?j:丕.俼,佨);箾[窠=亾.任 逇;箾[19]=亾.任 逊;箾[箤=伔::书.俊;箾[26]=佨;Z 凅=砰(E 債){侂 u=v;籐<2;碉)路(債&(1<<k)砮&m=u.磪 逅;F w=亾.任[k]送 w==1.)亄(m,乩(亾.乀[硧 邙 路(w>0.)亄(m,乩(严(碆(m.碲(m.礋*碜-w)+亾.乀 逅*w 遝)递 u.丞=俄::僲(s,礑,u.丞 逝 u;};侂 伿=凅(3);乬.丝(伿)硈!佨&&(亾.任 逇||亾.任[碍){砀 債:邌}砮 亥=凅(債)送 篷(亥.笚,佧(伿.笚))簜 侶=O;簻<等;砑)侶|=篷(亥.笚,佧(箇 适.丞,O)硋(侶)粺 稼<2;p++)路(!(債&(1<<p 逸{亥.买-=亾.任 逽>=1.?.34f:D(亾.任 逽*篼);亥.伥[18+p]=0;}乬.丝(亥)硛}路(伛){侂 丂=箇 逇,祫=箇 逊;硙=等;冮(s,丂,乬);稏>遃!篷(丂.笚,佧(祫.笚))冮(s,祫,乬);}乬.仰(硊}丢 佊{筌 侌;丄 七 佻;窇 刽=.025f;窇 凾=.055f;秫 久=7;秪 伽=0,侔 选;丐 佖{E 亹,丰,T,乯,伆,丧[礄 逋,以 透;絉,磍[礄[簄];礡 侳{稵 透{窆 伦[3]逋[礗{};
窇 q(童,糜 .42f*紪 逄[112]+.58f*紪 逄[113]郃 亗 乙(童){稷=秔;亗 s{};砋=n.T;碾=n.丰;簗=n.乯;Z 佤=[](箬 逓 笇(z)硊;粣=佤(碜+a[礦*站);紺]=佤(碜+a[碍*硠);砂 逈=佤(竨*硫);砂 透=佤(a 透*硫);緞{祅=码[禀 u=a+8+11*j;砥=佤(碜+u[礦*站);砱=佤(碜+u[碍*硠);砜=佤(u 逈*340);砠=佤(u 透*340);祣=佤(u 逋*5);確<2){s.硘 逇=40*a[202+3*j];s.硘 逊=40*a[203+3*j];s.硘 逈=a[204+3*j]逬 举(n.丧 逇,4,筂.x 逝 s 郃 丘 伙(亗 s,童,砉,E 亁,D*d){筌 乕;祏 礮 empty(碯;礮 g=empty;編 邈;k 邀 粅 逅;g.px 逅=砥;g.py 逅=砱;g.稽 逅=砜;g.稾 逅=砠;祊 逅=祣;}Z 丅=砰(砡)篪{碓.px[硧,碓.py[硧};碙 丬=砰(砡)篪{碓.稽[硧,碓.稾[硧};碙 G=砰()篪{糨;碙 九=砰(絞!祊 逅&&(丅(k)-穾).祽<=穕;};N 稐=O;D 俢=籌 秏<3 逘>0 適{筎 逷;Action a[礊;仟 m{}硈!h)举(n.丧 逄,4,禁 邙 m=筏,j);緣;砑)砝={磅],磅+1]};P b=穾,v{綔)籖 k=2;k<4;k 邀 乀=k==稞.仞?b+v*2.:P{万(亇,砐-碭),砎>三?2350.:5650.};Z u=(乀-丅(k)-丬(k)遧[k-2][礦,F(s.a[k-2][碍}.紊;磽={糪)}硈!稐&&亁&&九(k)){P to=篴{-穷,砎>三?3180.:4820.}:窜?丅(k)+丬(k)*4.+P{-種,砎>三?-690.:690.}:丅(5-k)+丬(5-k)*4.;Z z=(to-b).笜:綃,窜?称:祵,窜?篞:筫));磽 週=-E(z 逧;磽 逿=E(z 逞;稐=丒;筇 下=窳(a);--砋;++碾;路(下 遌){d 逇=下 逆?穆;窲=d 逇;K;磋(九(0)||九(窟&&!九(2)邖 九(3)){俢=1.;逰 粣=磚.bx);紺]=磚.by);砂 逈=磚.bvx);砂 透=磚.bvy)邈;k 邀 粅 逅;砥=g.px 逅;砱=g.py 逅;砜=g.稽 逅;砠=g.稾 逅;祣=祊 逅;}}d 逊=俢;d 逈=D(稐)送 俢||砋<2){窲=俢*.24f;邉 筎(s)送 稞.下 逆){d 逇=-.65f;窲=-.65f;邉 簤;絉;侍.乙(x)逳 秔+笮 遇,x+笮);x[248]+=.0375f;兗(x,h);偧 乹[礄;E 偤[礄;仟 儚[礄;籎){儚 逅=筏,k);侍.丧(儚 逅,乹 逅.達 仪(乹 逅.v,k);儱(h,乹[硧;偤 逅=k;}D 侪[緐,侪,仉 逥 丂=-1e6f,佝=0,瀕=1e6f;E 准=籌 硕<10;碉 逤 r[禥],y[穘;砀 箵<4;l++)侍.倉(儚 逅,l,r+64*l);共(h,乹 逅,r,侪,仉,y 逥 u=亽(y);礒 逌)d 透=u;礒==j)d 逋=u;路(u>丂){准=k;丂=u;d[穔=絈[竗;d[秱=絈[9]);d[箣=絈[笳)-絈[42]递 佝+=u;瀕=S(瀕,u);}d 逶=丂;d 逯=佝*.1f;d[7]=瀕;d 逼=丂-d 透;d[9]=丂-d 逋;d[礄=D(准==j);d[14]=S<F>(2.,稞.仐[稞.佢]*.1f);d[笧=S<F>(2.,稞.仐[稞.仞]*.1f)竞 傳(童){瀄 逇=n.伆;瀄 逊=稗 亥 选;粓<10;碉)礒!=n.伆&&糁(n.丧 逅,n.丧[n.伆],礅&&糁(n.丧 逅,n.丧 逇,礅&&(亥<逗 q(n,k)>q(n,亥)))亥=k;瀄 逈=亥<0?(n.伆 逆?2:1):亥;Z s=乙(n);籐<3;碉)砀 突<4;a++磖(硄(7370 逕;伙(s,n,瀄 逅,a,伦 逅[a]硊}礡 儳{硾*侽;窫=秅 中=0;丘 丝(禲){中+=v*侽[両++]竞 丧(硾*u){簼<簄;砘{N 劐=(j>=98&&j<112)||j>=114;丝(劐?糫(-丙(F(u[硜,-26.,26. 逸:u[j]硊}F 仗(E 传)J{路(両!=传)籪;K 中 逬;
丄 J 偲<216> 凷(U"󪂈𛫐󥅻󊦞򀮳򂻦󊬽󚆻񦀫򋬗򛭋󌹒𛯈󢲘󊅈񃖻󫱼𓨔򐞋󇯃𵮾􀀝󌭔򭆻󓆐𳲷𫍃󒟇򤮫𿤯󉥩򔬻󻬈򻳃񄨻󆵜򅎾𭲗󌈁𕠺񎼼􋯱󇮛򿹝𷏏󅷿󊇩񎺻𱁕󫲑򪗋󚲫񌯋𧶣񋯭󷐹𞌏򫭚󶱣򶪓򂮤򨀔󋹗󀬻򪳐𛮢󏂓򦬻򮎦񂯆񋷆񴴼񦢨򛮚􉭫󃨚􅮼򫘡󌉄󫦻򫾟񻳭񆭃󅣋񧎳󑅥񌸻򺴺􌥘񻲂򘦻󎒥󑮦󐊣󋟜򕚼󕥐󓵭𞿫󊲦򺯍𾾏񋔄󫊻򛿧񛷝񔖫󠷮􎎭𐶪񋮲򰎻񛦉󳬥񉋛󛊺񛮿򫐰񋩙𩂻􋦀󓱖򹯳󝄯񊮔󈞄󌜃󮼺񙸿򻤺򹿛󀐬𫏁򂰍񋓏򤖻󝜐񛳍򠡣󔤻񰯁򭥼󋿮𼸻󒖿񃲛򮘓󛛜󊯎񤿱񈪢񂾻񖶂򻲤𹈃󢾁񶏃𸱯󌄅󱾽򃒉񓳄񄅻󂫻𯏀󪦮󌒴𚤼񒨰󋷲򨠋󥡦񢮿𒷬󋤛𓦻񷌛𓱜𷄓󠮰􎏄򰞅󌖮򷺼𻧗󻶹򉠓󟪢𲯀񟪦񌢽󸞸񍜤𓲈𝅻󘆒򄯏󶖉󌦿񴔽񌯦򃶝󟅃󧰦𸎰򽖘񈻲𝖻𔿛󳫢񺌛󞜉󎏃󩌓񌞹񆴻󑬤𛬦󥓛󅗚򨏏򑳖񌉯񻢽򰬺󓱫򟶋󓔍򥏋🄾񌓋򮐻󬚑񓵟󯥳󜬕􅏀񨨂񍧘񊖼󞰣񓶎󉗣󡱹󼎸򮧡󌈠󣪼𠋼񛯕񘋫󪽁񄯍􍡧񌨂𖲽񨞨򫭌􉑛󏹶󼎻򝭤󌋵󱾽𝪕񓶴񎏓󜞁󰏌𱙆񌈌󡴽𶋹򣷨𷛃򣫻򶯌󠍦󋔡򧈽򢞩񓷚򛖋󍫢򜎤𛺠񌶔𱞽񅩰򻰀𐀀𚪼񭯂􎎯񌃩󢆽􍻙񳳎򍃣󬷴򙮱򹰌񌰧󂸼𦝤􃶺򭩃󔩁󥏏󡈍󌔠󐌼𐀀𐂹򚄣󭷊򙏒𺐳񋊹󢘽𨜬𳲝򯈳󬙫񕏙󿌧񌆀􇒽􋓍񳭮򍀓󩎵󒏜򨫛󋓽𗄼􊽙򣮅򷗋󙆨𮏋𽧣񌣾񰌼񙗟񫬀");
丄 硼&刯=凷.a;
丄 J 偲<246> 凸(U"򠐃򋦴𛩣󅢩𨎷񍔤񋲷𕢺񸊘򳰛󈵫򽈹񕏇񜣅󉝷򤬻𥣅𛪇𙥳󎎄𹮥򇴲󋂞󠜻𒆉􃱼񵙣󃑔򒎾􊇏󊯇󐠻󼔔񳰰򵼣󆒯񰏀􎾊񌧫񓘻󰉊񓯳񁀋󇽃򐎦򵜑񋉥𢐼𑃅񓲢񼇳󔶂󓯃󺊳񋶱𵺻򻷶󛰑񤍳򾈇󜮣𢤆񌓑󖄻򒷀񫨜󉻳󁕽󩮵𤄣󌡋񲎼󲰋𣮅򦄃󜹞򗮰󠚮񌁢񮄺񖷃񫲱򦊫󓋻󃎴𺒳󋲔𔨼􎠏񃮓𡭛򹞤򉏇𚆛󌍌򧴻򱰖񻲞󮈳󚩉򱏅󻲮󌡦򫸼򳖴𓩽򆧋󛙪𙯃򝓔񋸈񺼻𣸍򳯹񋄓󒬟񼮫򃮫󋖼򸒼򫍇𓲑񋈋󆒑󿎾𪍉񌗹󪖼𝹲󣱻񦶻󄲪񖯉񿲎󋯃󌊺󃮏󓪵񰐓󀤞򄮾񀠟񌩿󚞻𑺙񳦓𫧓󄿖򜮸򀦥󋙍񓔼򉙚򃦸𿉓󤰈𼏕󩂜񌙈󕮽񂋈򓰅񛲃󅔍󡏋𘨑󌙴񚠼􂈯񫰰󊳓󟱖𑏏򅱮󌣐򊂼󦆻𫲆򔓛󖱹񉯏򱘖󌠦󭎻𾎐𛰋򓊋󘬹񀯊񓔆󌚼򟚺򨜴𫲿񟯻󔰍􉮹񍇢󋼉𸎻􎹁󃯪󵢳󒆫򇏍𒽻󋺅𤶼󖵰򻵳򐙃򱤤𒏁􆊆񌍅񇸼񅈕񓱉𴯫󜀔󣮫򺔲񌘊􋴼򆟁𻱞򅡓󞯬򛯀􄞻󋌸𪶼򮿄򋵢𬘋󓃕𒯗󊬇񌣶򢮽󉕑􋱊󀢓󀝿񦏋򁈞󍮛󈎼򲄑󫬧򯵋󙆂𪎳󉑗󌤈󑚼𪔙񣦤󿍣󏊑𠮿󃨅񌦻𹆸񏗛񫧻񎴻򸡏񵮹񟌹󋯃󌊺񚸍𳭉񎡫󝤅󜎚򡍑󋪸󞎻𛥵򫭥򿣳󌨟񈯇񢫊񋲐󅆼򻖧𣰁󮽣󎟳򳎽񻔓󍱖󫦺🏠󓮺򦢃󆐍򖎾󣲐󊵠񤢼򾣴򋰦𴨳󝨈𨏋񐪂񌭄󬜻񉗒𻤿򢞃򷤏񼮰񙮕󋇄󤒻𷍯򣮟󒈛󝿔󛎦󎲸󋎞򃮻񉹳󋮥𔟛򦊍𿏌󌺇񋮠󝮻𤼝򣮥𐺻򼞑񸏊󟞌񌠘񞒻󃎝󃭦񟭃򤚭󑮩񔞋󋒀򋊻񢊪񓮼𿉛󂜐􍮰󪱓󋌸񇢻󙬽𓯒󌟓󝷕򈯇򬙡񋆡󼜻􏅲񋮓񌥋򽲻󆎷𴘘󊈐𡪼𹶏򻬩𬡛󍀜񉏆𩇸񋾅򜞻񓂶󋯳񩗛󆷦񮮽񺁜񌤋򱘼񴒯𻬀");
丄 硼&到=凸.a;丄 佖 偄;秪 励(童){侳 s{};s.傳(n);糓(7370 逕 n.伆;窬=-禖;E 乁=0;簻<3 運{砡=s.瀄 适;磼=s.伦 适;F 礳=禣,伖=逺 碝&z:r 逭 祛=万(F(z[3]磇(z[竘-.025);伖+=祤*祛;礳=S(礳,祛)秢 勏=.75*伖+祤*礳;儳 众{刯};众.丧(紪[硧;砀 突<3;a++)簢(a==i 遾 倪=0;倪<3;倪++)砀 q=0;q<遀 q++禢 v=倪 逌?0.:倪 逆?笪:-笪;碝&z:r)v=倪 逌?v+祤*z[q]:倪 逆?S(v,F(z[q])):万(v,F(z[q]));簢(達}碝&z:r)簢(z[竘;簢(勏);禲=众.仗(216)+(i 逌?.02:祥;緑}秪 刱(童,E 伣 逛 亮=偄.磍[伣];F 瀈=-笪,瀕=笪;籎 逭 u=筐,k);瀈=万(u,瀈);瀕=S(u,瀕)秢 勺[遁 丙(F(秔[稰]),籑,秔[還,秔[196],丙(F(秔[199]),籑,丙(F(秔[200]),碵,砻,F(伣 逌),F(伣==9),侳::q(偄,伣),瀈,瀕,筐,0),筐,伣)穫 丂=-禖;E 乁=籌 硕<10;碉){儳 众{到};Z u=紪 逅;众.丧(u 逎 凩=這 佦=這 仉=逺 砀 稼<4;p++禢 v=u 逽*亮 逽;凩+=v;簢(v)籜 稼<4;p++禢 v=上(u 逽-亮 逽);佦+=v;仉=万(仉,達 簢(v)秢 付[遁 F(k==伣),F(k 逌),F(仉<.012),上(筐,k)-筐,0)),凩 郁,佦*祤};碝 y:付)簢(y);碝 c:勺)碝 y:付)簢(c*y);禲=众.仗(246)+(k 逌?.025:祥;緑}丄 佖 伱;秪 俣 选;穬 偉=O;秪 偊 选;穬 凿=丒;窇 劥(硾*y,N 乸)逍 乸 逓 亽(y)礚 .55f*亽(y)+篐*(絈[穔)+篏*絈[竗+.10f*絈[竘-.13f*絈[9]))糒 丿(粇)逍 碈!=俈.亐+1){俣=偊 选;偉 邥}佻=f;俈.亹(遐 侢.傎(f)硈!俈.瀃&&侢.丰 逌)侔 选 郃 亗 什;丄 仟 乶[礄;秨 侣(禧,J 伐&o,N 乸){簤;絉;侍.乙(x)送 凿)俈.伝(佻,x+笮);兗(x,h)送 乸){伱.亹=佻.t;伱.丰=碾;伱.T=砋;伱.乯=簗;举(x,禥,伱 逧;篲,伱.h);}偧 乹[礄;E 偤[礄;簻<10 運{偤 适=i;侍.丧(乶 适,乹[磫)送 乸)仪(乹[磫,i 邙 举(箇 适.伥,28,乹[磫+68);儱(h,乹[礀;}D 伖[緐,伖,仉 逥 丂=稗 伊=緥<(乸?10:等);砘{D r[禥],y[穘 邈;碉)侍.倉(乶 逄,k,r+64*k);共(h,乹 逄,r,伖,仉,y)送 乸){举(乶 逄.x,4,伱.丧[硜;祅=伱.磍 逄;举(乹[禷,96,p)逳 乹[磭 遇,p+96)逳 y,48,p+112)筮 v=劥(y,乸)硈!乸)v+=.52f*箇 逄.伥[27]硈!j)丂=v+(乸?刽:凾 邙 秭>稇=v;伊=j;礁 伊;}秩 仗(粇,丼 乐)礉!(久&1)||笌>105||笌<2||上(簓)>1){侔=筗}Z 乙=侢.倛(佻,偃(乐,f.硸));筎(乙)送 俚(乙,稞)){侔=筗}路(碈>=侔)逍 偉||(俣>=筝(碈!=俣+3||乙.丰<3)逕 乐;簼<10;砙)乶 逄=余(乙,o,j);伽=侣(乙,o,邪 侔=碈+3;伱.伆=伽;路(俣<0)逍 伽){俣=碈;偄=伱 送!硄(4800))伽=励(伱);偊=伽;}}丶{偉=丒;伽=刱(伱,偊);礁 偃(丞(余(乙,o,伽)),f.硸)硥 丼 冯(粇 逛 z=邯 倈(遐 乜 t(z)送 碈!=丕.亐+第!f.丰)侔 选;丕.傧(遐 丼 佰{硺(傗(f,佰)){侔 选;K 佰;逜 f.丰>=9&&笌<=72&&簓>=筝(仢.僳||!剼(f,礑,50,7400,1350,2,0 逸{仢.僳=丒;K 仗(f,篸,礑,4)硊
路(俒::乙.休(逕 仗(f,俄::僲(f,礑,俒::匆(f,礑 逸;劤(f,礑 遂 乁=礥(等>遃!俚(侢.倛(佻,箇 逇.丞),t)){什=侢.倛(佻,偃(箇 逇.丞,f.硸))遷 10;砙)乶 逄=佧(箇 逄.丞,f.硸)硈(久&(笌>筨?4:2))&&笌>105){筎(什);乁=侣(什,o,O)那 佨)丕.俼=箇[乁].俼;K 仗(f,箇[乁].丞 递}仂<倀 佾>秩 刾(七 s,竷,佾&仼){J 簎=侒 逷;J N 侗=码[粍;路(丈.倸&&(仅||侗||丈.僝<=砺||!儹(竭)稠(籃,砂)稠(籘,砂)))丈.倸=礥(仅||侗||!儹(竭)||丈.些<=砺){丈.俤=篍.亘=0;範=篍.些=篍.从=O;逜 仅||侗){丈.确=仅&&!侗&&籃.紕;簛=簨;}s.仌=簛;J N 佔=緢,砂)稠(籘,砂)送 佔){丈.确=丒;}碻=O;乒::伽=稁(!丈.从)礽.世=0;礽.勡(s,仅,侗);邎 傧(竭.亢,仅||侗||!丈.确);筊 逷;私=丈.确 邱 磱&&碏<=礥(!丈.确){丈.傑=篍.侮=0;K 佊::冯(s)硟(佔&&緘)砮 乮=令::募(硓,丈,仼);乽::值=乒::伽=碻=O;窯;}稉;傂=O;侏 选;N 偼=緖;乽::值=佔&&!偼;路(佔&&偼){礽.世=0;r=儷(硓,仼);禝(!佔&&丈.侮){碻=丈.从&&礽.世 逆;窛=-磱;禝(!佔&&礽.乧&&礽.乧!=逻 籞){碻=礽.世?礽.世 逆:礽.乧!=3;路(私){礽.亂=29;礽.乪=12;}}緟=児(了,丆,r,丈)送 砯::债){緻;籊=秎;籓=f.q;簿=碈;}仧 丧=竺,仼)送 砯::债&&範==秎&&碈 逐&&丈.些==砺+逻 码[秎]碥 逐){碱=码[秎];Z&u=丧.磪[秎 逾 乏=籇+籬;禑=砫+碆(u.碲(u 邝)碙 乓=[](禑 逓 v+碆(E(邅};};也 z=丧.丗;祔(砧+v-乏)<202500&&(亠(z)||瀔(砧+乓(v)-z.砛)>292681)禢 丂=笪;砀 a=穈;a<=40;a++)砀 b=穈;b<=40;b++磖(a*a+b*b>1600)与;V h{粗+a,籧+b},q=砧+h;路(砭<祁||砭>箟||砹<祁||砹>篟||瀔(q-乏)<202500)与;秉=瀔(砧+乓(h)-f.q);秛>290521||d<202500||瀔(h-v)>=丂)簜 磴=丒;緙;砙)確!=秎&&瀔(q-粿[禷)<411000)磴=稁(磴){丂=瀔(h-達 u 邂=a;u 邝=b;碷(丂<笪){粼)硛}路(佔){丈.俤=篍.亘=簨;逜 碻&&丈.亢.专<10)丈.亢=佷{};丶 邎 僵(竭.亢,r,f,祐)送 丈.倸&&!佔 逢 勐=令::侴::丩(s,丧,丈.先,丈.僝-砺,丈.倸);(丘)勐;磋!佔&&丈.亘&&範==秎&&丈.从&&丈.些==砺+碈 逛&亝=丧.磪[秎 逾 伇{F(亝.碲(亝.礋;V 乛=代::侵(s,秎,碈,f.q,磧,伇,丈.亘);亄(亝,乛);粼 遦!佔&&砯::债&&丈.从&&秎==範&&碈>=遃 碈<=5&&丈.些==砺+碈&&緘)砮 v=令::关(秃 专=v.n?((E(v.磏[26])&窥?14:0):礥(专)逍 刎::劆(s,秎,碈,祐,专)){粼)硛}絃){++簛;範=糄?秎:篍.些=範<0?-1:砺+碈;逜 丈.俤>砺&&丈.俤==丈.些&&丈.从&&!佔&&!偼&&範 遌){碅=丈.傣;路(粹)硿=-硿;亄(丧.磪[範],a);粼)秤 丈.俤=-禱(!佔&&!偼&&丈.从&&範==秎&&(碈 逆||碈 逮))傈::刼(竭,丧,遐 丈.从=丒;丈.倇=丧.丗;丈.硸=粹;K 祐;}祎 儭(砄,砈 逭 偢[遁 簾-籁.砪,-籁.破,粶.碂,紎-i].砪-籁.砪,籃.砪-籁.砪,籘.砪-籁.砪,紎-i].破,籃.破,籘.破,簾-三};稀 z:偢)穳!=祥
窮>0.?1.:碵;K 笀}秫 勻=54;仜 儁=住<D,勻>;丁 儁 劑(砄,E 乵,E 亅,V 乀,E 互,N 刅 逢 乣=5-乵;硼&d=码[乵];硼&习=码[乣];秊=籇;F 乚=儭(s,乵 遂 伮=籝[縱;儁 f{};硙=籼(禲){f[糊(v,碑;}砞(砐-稲)/亩)稣*(砎-三)/2300.)逃 籒/810.)稣*籏/810.)砞(糯-砐)礔;M(乚*(d.砪-砎)糽(紃/秷(乚*d.破/窐)碢.乆[乵-遵)稣*磵[乵-2]絭[乵-2]硪(d 逹/6.)砞(习.砟-糯)/3300.)稣*(习.砪-d.砪)磀;M(习.砶/秷(乚*习.破/窐)碢.乆[乣-遵)稣*磵[乣-2]絭[乣-2]硪(习 逹/6.);籯:{伮,1-伮}砮 p=籄]砞(籰-糯)/2900.)稣*(籛-d.砪)/2300.)逃 粗/秷(乚*籧/秷(禃/6.)逃 i==亅)磸(砧-b)/3100.)笄((乀.x-砐)/竒)稣*(乀.y-砎)糽(互/17.)逃 刅);硼&r=码[丙(亅,秄)];碒=丙(互,1,H 逦 乓=碨+d.糤,丠=r.p+r.糤;V 下={11550.,丏(三+稬*(乀.砳,亩,秸)};L(禑:{乀-乓,丠-乓,下-乓,b-碨-磝*3.}磰 u=严(v)逃 穀)稣*穁)磸(v)礔;}M((I(乀-乓)-紛)/秺)籲(丠-乓)-紛)/秺)籲(b-碨)-I(b-习 邞)笥)碢.丰/窏;K f;}
DR(劲, 1944, U"򬶩󙸑󊮦񈞭򙩥򠭴򕻜񛒮𓾟󿝯򔦖󢑾񨣲𱺤򷬄񎓣򿤉񒤁򔘧𕝳򦮎򶧌𛴯񲶧򆄖󁱹򚴊󁬃񦠸񠕯𴣓𗜕𵟝󇕤󜕜񘠎𬒐󀄧򶠞񲪧𕮽񜣣󉧋򚾍񖏺𙡡󰁐񃩹񦧅􈁓󧈰𷍘򱸆𧀰򅶾򹦜󝠼򫟹󄋗򼵘򠖄󾗜󒏝򥿜󁼘𙷗􀘯񰝌𾐦􄍰񚳍񊅿񫥯󴑠󎭳𭝛𰶴򱕄󉁥񭽆񔎚􅦟񔺷񐙺򘶯𞢑󤥔񀬒󺻭򾠡񠌎𾣡𐽒󞨧󼝮򡬝𮌟𺛒󑈢򑉏𛓀򀻰񗍡򹮅򻳣􇓣𭭋􎣪񬅬򳧂󵙥󆏾𨜰򙣠񌌫󾓱򺌘󔞶𛪻񶤩󜨕􁣠󄓥󈩕󶳄񸑕󪱄򔠔񥲨󻡞򿮓𨈥򫀬󭺂򔿌񜭐􃊁𚚿񉷧򐚑󌓹򾏨򇛭󿙸񈲡񰁘򶧐𛘕򋔼𣃩𸹮񹺙򶶎󩰣𫂮󰸽󭉾𣪔򽬟󞯸񎌂􈆲򋏌󧷯󒭓𫡩򗴶𖠑􃟤񣄳򧵉󵦮󵕳񤀑󝲎򬷰󌮠􆥭򇡜񫘀񙸼񽴌󆋨򨊾񥳞񚢬񫽆󀯃􆣾񏺹򛂩񿘨򦖰󩩷񝮅񏱂𼴑򝾶𨴩􌪲񥿸񏁿󹭣񷀌򰖛񽮦󛔠󤘨𧨠򆋣򃚗򨮶񑏴񊸄򁊯򬴰􎔩򱻴򘪬󱣯񴃋򸭧򓏿򭒼𛜸󷲷򎌛󩾜򪄇񷖨􀭽󻋧񺡏󌑼󺛷򤑸񲔜򉛳񜹇򞜈򕶵𗞀𝨏񨱂򥧷򺥻󑘳󖗜񱱛􉰳򍺭󭷁򓅴􂙥𸌨򹍣񄈈򦙹򺘠񚯚񜓉󛴑񩲇𳺑􇼜󡲸󳆱𚷣𔞅𐀵򶝢󹅗󓖂𰙊󮕑󇱁򬋯񡂏򋤀󁓓򹴒󗛠񹊇𞁃򿞈򖏞󌏹񐎫󘪸󙘳󨱌󳴓񴅘񚝚􉚙򯨴󠌐񉤔񓰀󦣱񢖁򘅅󓳁򜋊🣆𼮥𰊷򌔣򔺢򊏈󳿸𲽫𓠴򡾋񨉾񍄯񇛑񥧁򴘁񍱝󐟩󋝠󩀶𽏊򁴛𨹙󜲬𷒤󱤬󓲩򉻽𴩜𢈐􅄵𹱮򂋊򖈰𠴞𛂌񔄨􃱻󛥐𜍾򫌐񼈚񵳰󀁊󘍑񒏶󗔫񸉭𶠭򛣅򡴅򓞶򐲡󎐽񯸱񫸹󀉢􅨍󬱥򗳉𧞳𸒨񙃘򙴗񢭊򵈫🔜󫑂𖡓󃲨𱬒񷍵𥕦򿨨򽪥𡆛󒍦󿤵󞲐򕨴𻉳󌨍򜠷򹼄󠄘󱼂񤹻񉔚򈧂򂍳𺌺󇸧񁦺𹙀󡕼򿼍𰻤󩚞񒪢񩅂񱓪󓀐𼣨𰀋򳛣𼣄򸕲𣦆򝃢󍅏𦶍񨼚񭆗􈀲񥰰𚬄򹚛򇡰𸒺󘠅򥇴򡇣񵅈򞄌󼣽񆨤񜌾񸘂򻈨𳰈󂋹􃠕󰰂󗅭򜾢򡈛򕭃󴣭𧴃򬂼󣽘򸬨񟋵􃘰󖰹򞋰񁭒񤧐󑃗񫠀񐃪񉽑𚉧񫋧󨜻󀳈󑏟򜕑𶌡񆾳􆁤򫨁􄉛𕶇󎎘𻆺󲄐񾉀򥕩񭦋񿗼𚓦򗒑򾠁񶖢🬄𭁊򶭈񓯨𸨊񧒹󞥏𲏗𛃥񙜍񲒕񟓂򗡀񛎁𯐹󄐊󷔰󑲍􂮫򰴗򫓸􇲉񭺋򒼔񉝖񼆹񰝃򋁸𜠜񰗀󭁣񏄮󢐼󁔻󹒬򹱸񓊜񠭏𼎃򋫚񎏸󣳉򾏜򑿨򶏛񼽇𔒛𕉣򺯭𶷪񋶤򁣔򈛔󰂲򾙵񈕰󼎎󉲂񕰩򀂎𱈑𥂨򞵛󼁦򳜏񱉈󨬘񼜃𴠥𩍖񛊞򅔑𔵐񜫤񱴡򺢯񝔃񘮡򖳑𚅭򨳂񢽳񎤊󲩪񃰜𪗈򠝗􆂵񰊁򵾜󏠝򠁖󾙛򥾘𴋟򻜂󒨱󤰁򐴄𚸫񮃺𹕆񫛬𣞘󞎂򕆌򕮐󁢍񇓣򂨱𬳟򫙙𸞶󧟬󄵖𤐘􃍓􎼌𻦣𩣅󃋰𣗉򩝈񲾦󰸎󢸀𐰘򎖒򘩻𠤇󋛿򏮧𠹁򀅬𹟄󗢲𤓱򭁘􂖇󏈡𑆆򼫅𬹙񈠣򦴕󷉈𿳢󥁻󪐷򔭳𙫲򃊂񁍼🚷􇻢􀨅󙠠𸱵񂴍񆂳񒐒񠜣򼟹򖑬򗨣𶪺򵂔𻅦𾚡󕈀񵜱𙐁󪬭򖇅󃭌򞋟𭈏􊳝򪏂󅥫𼥵񌤂󝋩񤂆򦁸𜐃򉺯񤋰񍳹񠯹𬓝󻱙򓗀򢔒򞃼򵸳񆅆󗮭򌕻򸗃񜲀񅦥򴍊𣨓򻦶󨨤񩐐򗉋􃱹󴄱𔴔𜅾򗋅󗭎񮱤򸥮񵨆𐀝🛨񫆲򔋩󱒀󏧨򿭎𪐣򅎞񙴦򝱥󔆢򺍻񙦒񤡸񝰎𖣜󣋴􌣩񳧼򽕒񶑊𗶆󛔑󲋎𭍨󳣴񖣵񙭞󄒩򶎳񏗞򗔓𑨠񧳢󈚠򻸣󠻽򘔠񐼺󰠶򅂮𖋉􃰗򀭤򡹭򉴪󨲨񓖺񼬒󯩩򴈙󖣀򥬟𷪒򄓉򑨨򱱯񳰐󒠀󱙛񤃼񒕫󣘄񑍍𧮨𴡚𜢸򴵯񞪰󻝨󙱖𠢴󵞇󹘞󓈀󾢱򐃬򷿚𣽝񄞃񜴒򻫎򷄾񒊴򬭺􆿽󡚴󝔧񴄔󑝘򼲳򿦢󌮦񋃡󶖶𚛣񝐈񝞓򣾼𔿽𐙀򂰹𲃡񓕐򷌌󷍹𤲦򽍊󦠒􈑢񲆞𙗦򵫘񛮵򍑞󖯓󬥅򣍮􉮘󵳀𴈢𑏐𥐁󁹤񜺱󘫆󐌷󉸅𻕢󍜙𖚀􀿱򹇰񘲏񔮲򙦡𝜯𜍈𘨡񇢱򢧠򞓦󇛘񘋃񍢭𼀼񝄁󙃝򃶿󪶚󏱠􁴛󐙒􈁩󮾍􄭑󱥔𘌘𔠝𯎾򰖥񹲅𸫐񈎚񕐝𭴥򾃿󔉆󗍚􀎘򗅢𴔸𙠡򷧂򅐊󚬕𪙯񱑸𹀏󝪆񗒩򴒩𻂼񴟡𞙣񒀉󕔀򰥺񒩲󗺵𜠌򋹢𳒑򷾳󟕴􆟏򕞳򊇧󏰑񁵟󝾒򄜁🢳񈨗񁯥񖰷񩊱󐅴񷍵򀰮򬎔􏾃񋫛􌞟𭟷򤽡󤸝􌟦𽯟򩱜򥷚𮼲򬷧򘟴𱰪򁓃񿘥򵮟󚫰󞸀򝼰򿾉𽉝򍒂񹁐񾟾򤻪򖊷򛟿􀂜󳫎󎈞񐹗򮥅𩽜񠊝󙙹񦄩򖈈󰼞󩖎񾶜򾙽󠁤𨙑󦙤򄰌󽀄󤑂󐅬󮥞󪏦󤿉򼰨򊄋𰑶𬤵񟍏𳝓񢚎򈾡򍷌񧦗󑫑󞹻򢇀򔾌󣙬􁫤𵮭𥚲􁇨򶝣󗛠񱴜𱆀񼘾󸧉󔠤𺗈󦮑񝏍񁓒𜰏󩯠𭠄񨼙𯷋򑔵򰵴򶤛򟸏򼩊񆻅򆰭𰹘򶦣񱁚򎭸𓽂􂍿󞍼𒝍򪋦򤠀񡛼󰔝󱣡򴌖𔔫𱰯򅩐𗠽𷊂󫳒󴱈򴩴򔍂󝍹𥰩󑚇󀥖񸀠𙍢򞕱󃺔􅾬񄴅𺬔򬃃𰚄񿛟񕎰򙀇󡶞󇽪󲓴𛸷𺯟򞥢󫚀󴡥󰮲𰀋󃢂񘀴򹣶򐭐𠆑𾁓𴛂򑐋񁑰򒈠𑑭󵻋򪣊򈭼񮋡󨾠𭼪󚀗򂪥񌷓񄢣󛄉򯈛󿡔󱐰􁧗񄜠򼼏򖤾򞞓󽏻󾤖񘭺󗭋𛀊𜘦򁏹񦗋𰨪򨍩󫡽򢘲򐩒𜺻𔈇𹄾񐰸򜠤񜞩󩘦񒠚󤉝򛞗󭉉󀝦򈗽򚲞󶽂𠣕󒶰󢜕򑅙񜲌򚗈񄦄񢆘򝠚򧄧򑀒󐂤𢴍󝗰󍶬򠖘󢎃񼈬񰡞񥼔􆮤򀬀𔍩􉰈򆸎񨒌򔵛𐵌􁲝򀗝𰪀𪣼􈫓񱡾񂘲򵶖񾋁󦓺񍍏񤧨𝘫􊷕𡶗􇋻𾭷򉠐󢰼󵨐򈟦񁂃󴆢񻁙񈈰򤐯񈷝󈻷򡭑󄸳󅞐𐖙񜛉𫈁󣪌񏡜򠯤򕹖񐡭񁡗񦰪󐣼󩡅𕩴𢳙󆽏󤛝򞏃𬶧򭮬򈎃񁧙𩄒񬟡𿛅𣫐񖩉򷮒񚢢𷿩񋣕򘓲󷋥򣍳󡍍󚛐񅴐򉵴󪀐󀟪𹉮񛐻𛥢𐒚򴎪󠟭󖹐򮥭󒩙󼶆񿄕𮱵񷼑􉦊󳮀󋅰񥩩𔅀񤙎򑊩񿌡񙎮񜩧񠰝񐐖򆳻󃸊򥌟񫛼𽪫𒅑񒶔󐰁񢅺򜎇󰀿򫨅򘆨򗪋񌋫𕄗񥾪򹼒񑯸򝑂򂥣򳲜򑨗򴅥򓤤𺍀򤨅򰛏񕠜𨝖񬐟򓟩򏠌򦾁𢰏񝌆𒩝󛲆󩁩󐷠󸠪񒸌𢃅𣵒󴌨𼜑򝀂󠼡󉗝􁑎򦗹󔖗񻁒󀥝󯓔򸂽󘪷񷢥𪤀񽜸򦐝𜤨򝻸񃤻𹘒򞒻򲩺򪠩򹨁𲡧󤿼򚴖𱊬󋁒󕾤򕤄񖓄󡱞𛮱󇵤󰣸𖉢񃮰􊭣򹉄񛡌􈒖񌆡󟧰񵽲񢝁󏲨񸄙񾨯𖘆򸊪𦐩󌍽򥿏񷠡򐀀", 12, 0x1p-13f)
DR(劳, 36, U"񠙞🩒񆼓󜾩𽼎󤆰󳣑򏮰򃅖􁓟𛿨񑅻󉗁񕰽򮏊𝦐񻼓󮧌󖏅󴻏򓌢򰸘𰩭򯫘􋾴􂴙񘀿𻃀𐀀𐀀", 13, 0x1p-15f)
DR(労, 864, U"󳡹񚊃𰴀򬕈𐙣򆡵񓌦񫑸𒒪󇬨󥚐𓕝𲙴򑆘򉵊񙨥򖢬󧌦򩘦󋉅󒼣󑠌󓚆񌷚𤁈𸠩򋓇񟙶􅑄񊙋𞆜򐌖𬾏񞖎𐁂𢦕򆦓󪋃򉨠񏾁󛷙𐻂𺀪򆣾򍙟𶰹􎧋𜩭񨁲𴭈񑷬񬘖񷑇򰈬񝰕𚢑񗐠񌘕򢰹򯬰񞓅󴨼𫤮󗷆񞂨𰊪𠼙񲩁󞗟𺡿񒤵򀵹񹳮򑸃򦛶𝡙򽳴򉨣򌪟񫘦𩄞񬁗򺛆𓠾𙧒󭵩򪩳󝟰򣹅񬽝񲕄򏶺񰀲󱴽񶆒񘠥󢯕𥑡𼵫𤧙𲼰񭫸򻲇񓇠񶦢󩰚󣊇񅙶󐫒𥄛񹮎񗙴򲨂񿊊󴼯񧀞󠝂󃿑񎥬𱬅򦱐򗭁󭗏񕮌򋧁𐺣򞪌򀌠󛸕󿽓򰞶񊨄񀫣𦁸񯱓󳄛򤃪򟦌򁾯􏾲򸬗򞢌𻿫𻞐򨒭򉍁𘦊򚰳𚍐𫏜񰊔񹤦󜞄򟾚󼏨򴟸𣸘󳓠󴞨򃂧򉌍󋁢󱌀򏩸󑐿􏿺󉦏񂱖򑠻򝾻򦬼򓁤𯵫󴥔󙦏󆟔򠴄򰷉򹧤􁃖󜽤􎭤񦾘􅙟󪑱󛰓󁼳􂙢󗵦󦛠񸊫𿲅󛩟򮐇􃉵􆚒񨞽򆣨򞑟򴡔𪼃󦄃󿈸򝳫񨻜򤳶񉂣򭂧𯲠򺱮򧄋񬐗􊒜󙵼񨀨򎮐򫔍𓄿刟􉢬񯉚򘤠񠒈򘱨񕳄󆭐񟐮񈆐󬧛𡕆򄞀𐕐񉝉񽗣񙠓󉺄񈄖񟜚𹵸򚃰󤐏񮈝𼘑򟴘󬁔򰬹󷢐񸩭󼉴񴾷񛃤򤰷񢦂󴉀󤒒𗦙󲝎񰻦򥫜𣱝񬘣􃈟񦜌𒫛󸂔󑥃񥑬񶡊򤭨򲍧񦼯񉶼񙡘񲰦򫧭𣫙󦄗򽈹󩡚񗟩򿆎򲍰􍟤󮍺񫹦󑳖𞑤󨖑򹔣􂷝𞂃񯤥𥕨񍚍񑨇􀿼򭠠񿳳򳠹󌌏򿆊􏠒􎥺򩔝񪐼񊸸󨌙򐥃򩳯񻃟󏜏񯾐򯱀󪬉򙂬񉵎󋅭񤶧󤑞򳉛󵊳𙽘􈵪󩍢󨝿𗴇󀌆򀀇񊒙󜌅񣹏򠀲򱨢򼑜򍩪𨔛𺊁񒇳񒑥𨻗񊵳𶤂󠗆񋣎󧸠􈇔􁈏񩴜򵅩󿍊򶘬𰜒󒅠𕥞󜈫򰙊𛆆񭝑󜡦򁍜񁠫󇹨􇴿񄹫󃸡𖥦񬩋󶸈񙋢򑱻𥚆󣉎𤇂򾙔󼟷𡾄򆼃򀔿񳙳𹶇𘕢𴝑𿓮󚙯󩥻󟱳𻫀񪎝񇗜𼩙񴭯󳙳󅬏𹻙񤣲𻰨񀍥󘚬𜥈񯙙񅼱񂂥񻰝򊮫񘠥򷋿𽤝񬿠􋦈򨦋𻀵򃖖򌑽󠬏𖻈𕇨󴟰򄩈񡂘񋤯򒐃򗷧񵄸𢃛󜌠񴢼𱜢󔖵򱝃񰈅񨕲򑄴󊲙󝛱󓶈񽊁󾏆򡲧򜮭𾵒񙴉򼬮􅑳񥘤񟐔񍤿񴬳򒝦𤱉𘺌𩜸񎧃𙔉󄾴򭧲󞆥򺤛񕄶򚵈󏩑󟳦񓘺𥉫񨴔򦣬񑅌􍲥򪠼󐟊򀵍󝃸𕋼󝔩𺓢􂜆󩤆򴣢񱤠󄠕󣕉򶪖񸇳򝻷🔀󙤐󞩨󯟙󞑀񤕪򪣮𩺟򞸕򘽠􊬼󯾿􏲕񢴀𬝜𢊂𴇂󾧃󝗘񼄙򄍅󺾰򂬅񏑈򿬀󄭈򯇷񢊡󲐄🯿򷧬􀕦󵑊󡒂򞟂𮴼𗶵򬂫񴁈񨒅񐵡𘙟􈠩򝃺񜰳򨐯󩵦󬽸񩡂򧇓􏋍𯀛򓋔񀗐󌋇򤽱򿯞򥦫񩌩𾐫􃞹򡬸󒉗󲆦󢛕𰨣󌖇򜩕򦑅񐃠񦋒󙳕򞙠𐀀𐀀", 11, 0x1p-12f)
DR(劵, 24, U"򞄁󖫼𒊢𐜓񸎛󖕣󕮟󅤔󢆣󒈎񑯨񭃒󘉓󮡚񍪺򙒗󪟄𔝹񐀀𐀀", 13, 0x1p-14f)
DR(劶, 384, U"򣞲𶥩𼌛򚋕𥅅񚟁𞿔󻠘񹦮󵬀𺋢􄄮񟯑򋉐􄉎񝿢𗮺򎷣𼽴󇰂񊯟𙃩򽱋􅩐󏢮󛍘𷢱򕙤񞷬󪩑񁤸󔘭򶴋򕚺򎞔򑅾󷲅򿫺𲋞񪲛񿴲񒋾򧹨󟃏𤀤󢉡𶡫򑦰􏯴󽈟򦅪򭿹򯓅󏾶򔫃󛼩𸋱񛒋򓔯􃾢򎽛󤭯󔱑𓹨񓧂󀓉򘠛򙦼򸘔񊨩򞩈򈤆򭓑񒖕򡦴󀇙𝞵򂚧򛙎🹐񁼁􅛫򛃏򗶓𭁏񚜸󄦟񁤎򩍀򰟘􅻦􀛜񢌾򱎥󷳽󪛐򫔈򐎧򻀦𸱅򞌛𘨲򹠀񋖐􅵧󡥶𤚪󁶷𧗜񑴨󼐮𭶜򈧪󉂙񇣡󹲮󟧀򭠁񣸘󇶭񣧾񁢴򎪐񼄶󢆺񨔠𖱁񔦻񙬙𗎠򺗀򡄲򛈲񂤷󥵳񵟃􋨊󋩄񜯡󛂒􆅸𽮣򜐡󐢫񖴼򸆊񟕪򣮻򴌴󐄽󳥘󄥶򰤆򈗇􏤓󏽶򿡅𹬿􄾮󂌑􌲯򚘌𵛢񊆱􇊌򾊨󓪡󺰾򽡅􍭡񜈣򊔐򅣢񔍓󼾨񤼏򔋿򖎑񒨔𝧋򧻌򋯣󀍰𞂓򡛂񊊩񁹒𼙵𲑉󲀯򬩘񁸼񦞷򗵖򝀈򅫠󧎉򺯸󣇆􎳡󤧁򜕵􂲀󞶥񅃻򚳡􁢑񓞡񚜃󆎫򽺤󚤟🉈󧳥𧲄񐴐򆘪񆑠󽁒󽣘𬗂􅢍򏎖󇸌󍗛󾹽񝶀򟇮򀪛𹍓񹿂񮍌񆖭𭭉񒼚󪕧򀦞񶥮𺔺𶔟󛍾𩖡񞺛󳘽󳾨򭼣󧓪򡰕񳁼񺥫󍲤򏥴󾬲𕻳񌨜􁶡𑭦򌝞𤉞󖣗󛊁𯝚󬫳񑤵􍍭򯉱򘥹񄗣󀜣񽯏𢷌󮡲򪏽񎶉󄀀𐀀", 12, 0x1p-14f)
DR(劷, 16, U"򭶉񡝱򉐥򩭈󕝐񑨯񯾶🎊󘁊񐍃򠿑񞒕󐀀𐀀", 13, 0x1p-15f)
丁 住<D 遇>刲(J 儁&f){住<D,36>a;举(劳,36,a.伧());侸<54,36,O>(&f 逇,劲,&a[礦;L(D&x:a)x=籹,x);住<D,24>b;举(劵,24,b.伧());侸<36,24,O>(&禵,労,&b[礦;L(D&x:b)x=籹,x);住<D 遇>o;举(劷 遇,o.伧());侸<24 遇,O>(&b 逇,劶,&o[礦;K o 遊 凹(粇,予&m,N 佯 逛&h=m.倵 送!佯&&h.佸){緿{硼&p=硉[綜-m.倿 逄;N 仙=箑)<43.5*43.5&&籰>302&&籰<11698&&籛>302&&籛<7698;簻<4;礭
窊!=筻&&瀔(砧-f.砏 邞<632. *632.)仙=稁(!仙)与;h.佉=.948*h.佉+1. 邈;竈{F e=S(3.4,箑-h.伙 逄[硧/硏);h.佲 逅=.948*h.佲 逅+e 逬}h.佸=O 遊 出(七 s,予&m,J 丼&a)礉!m.确)K;N 亚=O;緣;礭
礃.砝 週 郇.砝 逿){亚=丒;籒=a.砝 週;籏=a.砝 逿;籄]碥=6;}筊(s 通 偈=乖(硓,m.亅);緿{F 乚=儭(s,筻 通 僢=劑(s,筻,偈.丌,偈.q,偈.t,亚 通 仿=刲(僢)邈;竈
m.倵.伙[稅={仿[k*4]*砍,乚*仿[k*4+1]*砍};}m.倵.佸=丒;}祎 刀(J 儩&h){箊 买 逋={.29,.17,篿,筛};F 为 逋,仆=逺 F 瀕=*連 min_element(h.佲,h.佲+4)邈;竈{为 逅=买 逅*伺(-1.65*(h.佲 逅-瀕));仆+=为[k]秢 兜=郈 1.35-瀕/(h.佉+砻)/.8,.30,砻;K 兜*为 透/仆+碜-兜)*买 透;}仂<倀 佾>秩 刳(七 s,竷,佾&仼)緈)絎;箋.倡(綀);凹(竭,佯);s.俟=刀(丈.倵)邴;縸;七 佻=s;遍,籘.遜-硿;絢{緤;}}丼 乮=刾(竭,仼)送 乚>0)邰{穢=-穢;篤=-篤;逜 乚==筝!丈.确)邰{穢=礥(篤&&!m 週)m 週=235;篤=0;}出(佻,丈,乮);窯;}丢 穱{丁 倻 伳(砄){七 q=s;q.义=-碏;q.俟=筛;q.仌=书.价;q.砐=硤-簽;q.砤=-籒;緗){稛=q.砏;z=籄^2];z.砟=硤-z.砟;z.砶=-z.砶;}緔{碅=书.仝 适;碧=-碧;路(粹)硿=-硿;q.穮=a;窰=严(q.砊+碆(q.粀(q.砒)}*2.-磒[2+碁-磒[2+磫*3.);q.亂[祋(东.x*碧+东.y*硿)/砍;}筊(q);伭 仼;佷 僋{碙*俳=邎 乙;邎 傧(q,僋,丒 通 r=儷(q,丆,仼);邎 乙=俳 送!硹)K{};磧.x=硤-磧.x;磧.遣-磧.vx;K{-粝,粜,簿,2+籊,磧,穤,籍};磢 侌{秨 劸(秼 逓 T 邤?0:T<=17?笨;}礹 刂(禧,N 勼){系<1||砋>32||簗<逗 簗>1||勼||碾<2||粣>7000)硽;Z 乲=粈){祅=籁;E dx=粣-砥,遢 紺]-砱;K 祣 逌&&祪<=篘;硺(乲(0)||乲(1))硽;筎(s 通&t=稞;路(俚(s,t))經(!乲(2)邖 乲(3)&&筿[窹]>3.9)硽;粓<10;碉)路(!仫(筏,k),筂))禎;硽;磢 佊{}丢 佊{丐 使{予 丈{};冒 僥{};儌 祼{};僆 僇{};邯 僙 僣{};邯 儴 俲{};邯 冢 佛{};邯 俒::亗 冓{};穱::儉 书{碩 丿 选,串 选,儛 选,伆=穑 倘=O;佖 伄{};丘 俢(礝){丈=m;僥=侢;祼=俈;僇=丕;僣=邯 仢;俲=邯 傐;佛=邯 僱;冓=箋;书=穱::书;丿=俣;串=偊;倘=偉;儛=侔;伆=伽;伄=偄;}丘 僦()J{侢=僥;俈=祼;丕=僇;邯 仢=僣;邯 傐=俲;邯 僱=佛;箋=冓;穱::书=书;俣=丿;偊=串;偉=倘;侔=儛;伽=伆;偄=伄;}}稳 佊{秩 兙(七 s,竷)緈)絎;箋.倡(綀)邴;縸;遍,籘.遜-硿;絢{緤 那!穱::书.偐){絋 邥}Z 乮=冯(s)送 乚>0)乮=偃(乮,稧(乚 逌)邰 穢=篤=0;窯 邆 入{簍&什;予 丈;N 休=丒;N 傕=O;入(簍&r,N 刿):什(r),丈(r.丈),傕(刿){什.僦(递 丄 丘 僧(七&f){f.砎=秝-f.砎;f.砒=-f.砒;碝&p:硉){緤;}}仟 丗(礆&g,秼,E 仑,E 伜)絔=碡-T;笌=T;簓=繂.粢 适)硺(傕)僧(遐 丼 乐=兙(f,丈)送 傕){僧(遐 乐=偃(乐,邪}Z 亷=侢.倛(f,乐)送 傕)碝&r:亷.a)r 逊*=-禱(!伜||!休)K 亷.丛;筎(亷)送 俚(亷,稞)||侒(f)){休=O;K 亷.丛 進 箎)硛;丐 像{簍&俳;七 勑=佻;佖 勽=伱;儙 劒=乬;N 偡=佨;亗 丛=什;仟 items[礄{};像(簍&r):俳(r){举(乶,10,items 递~像(){俳.僦();佻=勑;伱=勽;乬=劒;佨=偡;什=丛;举(items,10,乶)硛;}丢 佊{}丢 佊{礹 刴(簍&礎 逓 礎.僣.僳&&礎.僇.亐==礎.祼.亐&&
(礎.倘||礎.丿>=逗 礎.儛>礎.祼.亐+2);磢 佊{丐 儂{D 修=0,傊 选,僷=0,傋 选;丄 箭(J 稩&z,P 主,E 仵,N 乳,E 乣){祯 x=糞(z.砐 邿=糞(z.砎);祯 遣 糞(主 逧,違 糞(主 逞;乕::clamp_len(祜,硫 逎 于=硏;粓<=仵;碉){x+=vx;y+=vy;P b{糬;N 仡=x<速 y>=磘&&y<=祸;砀 稼<2;p++禢 r=砦[p]碥 郄&&!仡?丸:亇;禌=(b-砦 逽.禡)硌-r-39.6*碫 逅;于=S(于,不)硟(仡)K 乳?于:-礰;路(于<=-種||x<130||y<145||y>7855||x>11860)K-種 送!乳&&k==仵)K S(于,丸+39.6*碫 逅-(b-砦[乣].禡)硌);緶 進-種;}儂(J 稩&z,E c,秼 逢 伛=0,冔=籌 q=0;q<7;q 邀 u=(P{碵,3190.+270.*q}-礈).丮(乍 逎 r=乊(z,u,S(T,23),丒,筩);傊=万(傊,D(筶,r/乍 逸;伛+=r>笀}修=伛/7.f;E 乣=筩;精{4,7,10,13}磖(k>=T||砦[乣]碥>k)穭 丑=碜-連 pow(.97,k))/.03;砀 乥:筆,秄}){P 乀=砦[乣].禡+P{-k*52.,乥*S(砼,k*78.)};P v=(乀-礈)*碜/丑 逎 r=乊(z,v,k,O,乣);傋=万(傋,D(筶,r/乍 逸;冔+=r>笀}}僷=冔/竎;}磊 稩 偯(礆&g){稩 z{};礈={糨;z.u={綔)};緗)籤=粒,{碓.粢[礀};窮;}礹 估(J 稩&z,砈){窮.砏 逹==筝(籤.p-礈).祽<=穕 遊 剀(禧,E 伜,E 亁,D*且){筌 邳,9);繆;仟 m=筂;磕<=3)逍 伜){亷.丰=碾+h-1;亷.T=砋-h+1;亷.b 逇=礌;亷.b 逊=礍;亷.b 逈=磞;亷.b 透=磟;緗){祅=亷.砏;砥=祾;砱=祿;砜=礴;砠=礶;祣=紡;}筎(亷);m=箎);}簻<粩]遗.砎<繁;遙:緸;俺=丒;遤;遏!答 送(篊)||h 逮||h==7)邺 逮)M(且+碬;磕==7)M(且+20)硟(丠&&!佈)丹;篫;縪}礹 刖(禧){絘{祅=籁;穻=砥-粣,y=砱-紺]硈!祣&&祍<=篘)絇}丁 七 劦(礆&g,秼,E 仑,E 丰)絔=碡-T;笌=T;f.丰=丰;簓=繂.粢[礀};K f;}丁 穱::倻 劧(禧)絔=碡-砋;笌=砋;f.丰=碾;簓=簗;硚={粣,紺],砂 逈,砂 透};緗){祅=籁;f.砏={遆 砥)綦(砠)},祣};}f.硸=f.砎>硠;路(f.硸)入::僧(遐 絋=O;Z 伳=穱::伳(f)送 f.硸)伳.y=-伳.y;K 伳 邆 効{丐 勒{竱;E 伄;丼 劺;};勒 仛[竜;使 凇[笳;E 丗[竜;窫=0,乇=0;丘 磴(){両=乇=0;}E 偣(簍&礎,E 伄,粇,N 剁){簻<両 運{硼&v=仛[租(v.伄!=伄||碈!=v.碈||f.砐!=窺.砐||f.砎!=窺.砎||f.砤!=窺.砤||f.砒!=窺.砒)簜 仫=丒;緙&&仫;砘{票=粛;礇=窺.砕;仫=a.砟==b.砟&&a.砪==b.砪&&a.砶==b.砶&&a.破==b.破&&a 逹==b 逹;逜 仫)K i;}稵=両++;Z&丛=伄<0?礎:凇[丗[伄]];丛.僦();予 丈=丛.丈;仛[瀄]={f,伄,兙(f,丈)硺(剁){丗[瀄]=乇++;凇[丗[瀄]].俢(丈)礚 瀄;}礬 効 傌;丁 仟 动(粇,J 伐&o){筌 事;丼 a=篸,o.z,稞,3)送 稞.下 逆||稞.仐[稞.佢]<3.)a=俄::僲(f,o.z,稞,a 逝 佧(a,O)窪 劻{簍&礎;N 休=丒;七 冕{碩 伄 选;仂<N 儍>
仟 乡(礆&g,硅,禧,E 伜 逛 f=劦(g,砋+1-h,簗,碾+h-1);亗 亷=礎.僥.倛(f,丼{});亷.丰=f.丰;筎(亷);硼&t=稞;路(休&&(俚(亷,t)||侒(f)))休=O;N 倣=休&&伜 郅 邖(筿[t.佢]<=筿[窹]&&筿[t.佢]<=礪&&筿[窹]遫;路 亃(!儍){磕 逐)冕=f 送!倣){磕 逮&&伄<0)伄=傌.偣(礎,-1,冕,邪 稵=傌.偣(礎,伄,f,h 逐);磕 逐)伄=瀄;亷.丛=佧(傌.仛[瀄].劺,O);}禝(!倣)亷.丛=动(f,o 逝!休||!伜?亷.丛:箎)硛;仂<N 儍,N 俞>硯 党(禧,E 伜,E 亁,D*且,簍&礎,J 穱::倻&伳){劻 佼{礎};E 侵 选;筌 邳,俞?12:9);繆;磕<=3){仟 m=筂;磕 逆)逍 伜){筎(亷);m=箎 递}丶 m=佼.乡<儍>(g,h,s,伜)遶 粩]};禝 亃(俞 逛 m=佼.乡<丒>(g,h,s,0)遶 粩]遗.砎<繁;路 亃(俞)逍 亁&&i==c&&!仾){乗::乜 之(z);u=乗::偱(z,之,i 递}遙:緸;俺=丒 送!俞&&窜&&稤&&伳.k){禇 週=-伳.x;禇 逿=伳.y;}遤;遏!答;路(篊)侵=h;E 祫=俞?(侵<0?8:侵+1):3;E 儎=俞?(侵<0?12:侵+3):7 送(篊)||h==祫||h==儎)邺==祫)M(且+碬;磕==儎)M(且+20)硟(丠||(俞&&仾&&h>=儎))丹;篫;縪}
丄 J 丳<256,24> 列(U"沮󨃽񨢠󖀻𱱮񏴯󠧙񼘑㙤󠁃𦚹񪈡򞔂󸤖󲡇󐑤󦅹󑽥󸢴􋦣馝𼥆񊦺񙲝茭ꯨ􆌯򬮫򛰦򜚐󋉥򺪑󩧟򙈗󑎿򁖜򄓫󲶛򂨮򎲇󀤙򸒱󪲦򊡣𗿫􆅮󗿙򈹙𚶰񏨯𩽞󛤢򚧪񚓃􈥱񤥁󛂐񑖞񝣑񼡅񕑷񷻈񍥛󭈼󪮛񻞁𵾥𧪬򏲸𢮋􊺨󫀄𑜉񗻒񁛐񗰲򓤊񠆹󛝞񼸺򾞚󭷤􂘈񽝒𳼌𣖰󔫢򟦊򶪮𫉔𠡄𦝊򾧷􌵢򿝄񑼨󟑻󴇝󼄸򦜶끤􅂨󗶴񴞟񓐺򣝘򳏋𕄔󁰜𨳈钢󁩦哚𨍼򣋄󳫚𦶸𔢷󷅤󰔼􏿗򄻲񗆑𯎶򤼐腹𬆨󽃴񝣧򀬩񵛚񂨡񈫟𩡲󫷲􈄒򷀁񏩿󾀩󜴁򗈞񝭻󕯴򧘕򵬽󥇤󌧈񔞇񊆿򱰋􀽎𱬠𻂡𭑫򐝽󛦈韶󁰻񷢿򳥭񳹮𐪵򆌒򡸃󏞽𩭕񅁽󺯠򥧏񂆿񶞀󄽝񦬔򩃚𑼷󈾜򗜯򇯾𰭣񾤎𸵡񅌰𕲅򫚌𥠾񐞙񅰒򙘁񘀔򲑷𖀺󽠂򠲤𶶀󣿅􁅼񹊠􃠫󌾉򣼫𩡱󓄩𳊊񺡎󆠟񭅑񐉍􂩏𱤺򖂰􀚬򶱅򸈺񓆣򝲿󭄋󣹘󦻮񇣄􎲣񁾲򓔮񏴫𠮛񌗆󌩔򔙠򴻼􉓬􎋅󋜣񡡅񐶐󃽬󂛖𝕆󉉱𜒽󊖊򼙧򚍤񌤺򆘅򄝵򊦼偯󠑽𾘝񪗻嗢򨊤򋑡󃫱󿩧񲚚𐍁񳴘🉬񑡐󽒢񊻘󸮔񝠋򡱞񖃍򣉅󽉎󞿯򔐶񔠫񶃓򴀐󕑣󛍵򝀹񚁌𛼥𱞊􅓟򈠵󎠿𥌨󮊅򫛽򕡏񷥑񻲌񝣼򯦷򷤚򘇬󶶓𶭐񪃯򌤖򨸊񘍬􁷞񠧆🯢񏗊􇡵򀰹񛅁𙹠󝹡𚚱񢱥񪜪񱐍񌋓򹪡񭦱𲾺򩦧𣝶𛋂🢴󋾯񕭔񊮺􊒾񶖛񲲙𯞇𩺸𷾭񣤼􂳉𖲲󛃖򆑝󖇄󇦡󟢵𸦒򝁓񢾀󈨺򢀏󝜛𕟯񆳧򔤡񋀔蟏񐶵𫳜󴱼򯻴񒂾𥥞󳀠𿼰󽪍󅵥󊏝򡙨񱪶򛅄񯋎񹖆򾿂砗򬗾򌮂󀜧򰝫𻃘񇁗𘫤񇄢򖣦􁮴񉽓󁳴񛲧򯰜󲡘󠧸𓰥󲎮𰣳񃰍񿹅򮒪񫚪򮟼򓏆񫵜󬈎򧟷ꅦ񝃿󻥳􊨓򉝧󖡍𴉙𷻖𒪤򈟎󣷆򪳪򏹒񸟾򐵷񞍈򰟹񃐩񗲒󿽸𚼫񽲵񻒩󭕷񜧩󬟳󼉌򯌝􈡯𮞚𘵲񓍟񰓽򱫇𓱾򉓔뾧𴯮𩵖𨚩򛾊򫞔񖫨𢌀𶜢񹱣󬑃񭿙򂳢񲶻𲖒󃸨󃷌엲񧇳񀈴󃍖񉖀𡵍􅥯􀞉󡷃𙪍󗼊𚽓񒮍򼅤𨟀񱶝𓂫󋇚𜋄򼠠󦭵𒃼򳸾􎱿􁙕򧐤𚃥񧏛𠁩񏄐񂔏򮽶󖸴󹌀𢍉𿭛򌄾񄻏𬂡񵯲󎻮󨁦򀣧𚘵񓵾򏂌򣯮𴜓򝊅𤲻𺒼𪠡󞽏󚽼򡎷򡣯򓟛鹘򬗻󻔼񁦘ォ󳀧񊣮𥂌򗊋񽵫򒧟򖨘񜢜򌲪􅁒󭞢𼆧򽌬󓋇򰻐󒕷񭔇񗆼󪮚󪽣񰦾󤲈򂼢񴑏幑𧘁󋚂􊶴򙲠񸶙񇚫𧗯𿆎򜔃󷱚򔭖񑿇󄆌򹶙깰򨆪󤻭񝹍󅻪𜫈󺮲󺾽󕽛𢣹󩘻򁂹򆊿񯉅𡰝󝛑󈕡򦿳󕨂򰉧񒼍񡭎𖐅򥅓󏝭򈥀񫴸󪸍󁝇鱔󀰶򁀏􌦫󟳷􌂦񖠀󾕷󑓮񹾴򿻷򱼛󝡚򖭡򆆅𯰰𬨲󈇘􋥫񪧺򻩰󯡯󺿧󪹎󘦄񪪧񰎀񟍹𬙲􈗘񚋘񇜐췬􂰕񲑋󇎤􎭾縏򔩣򰘊񐦶򽧜򼢼򦓏伷򑉸𥻎򐉻񉚵𙭱􎽴󚹕󷞚𽖻𓡂򖆾蔙𽓮𯭍􍛳󓐑󢳼򸔷󧆽𜰱󁝩󻕅򒄽򆫿񋂰󣨔𽟝򻞟􋘽򀏯񕠿󯃏󈔞󀫎􂻸󥮐󙳛󼱐򳽱򘢆򞅪񺪰􌶴𓋞񠆮𙹩񌼆򗫎󺋁񇗯򚣅󖳧𾖙𣃤󰈢񑅹򒦄򀩀𚍺󰈅𨱶󩒆󰱋𜪸󼆬𛻐򉥻𭚺񤭗򟔤ⷲ󜚚񊨥𛨷𘨒𪼳斕󕶎𴉠𲚎򅱛𔎓򷗦񱟂򳘿򕩬񡵷򞃼񱢤򗢫𔮅􁵭ꏫ󿸜򿏂𑅉񖨅񞆕򉶕򲺌󍠀򸥻򡻕򍙚𙺒񊍙󠁞􏼲󆖬莑󐸟􎄪㌶󂀽򟁎񝫓𛮴󈶠򄡅񟰬򎤮􎕌񆎌𻽊󎮊򀡥󘊌𴭀𾐥𮫬񇣐򅐙񊳰򑏟򥞖󗰌񙠽󯨺𸡔󃍴🠸񞩲𜮕򾻁𮹛򬎰􃸆􌔦򥀾񟴮񺤃󮠿𯲄񯠻󯝭󉞔󠱙򼤾񹹩󧤍󤯀񝎒󎀉󱾅󫌁񗛔󎟥񵰻𭖴񒔷񹫓咽񏨻򹉀񲔡𔰀𣓆󬨻𓴤󷨎󀦝󲔝򝭼󯃦𱈨򷡝򰓯𶳲􄤙񶑠򡰮򫀠򧔼󐕬𾌼򢢭󎓥爄𙁱󤴧񟆲񶙗󔫢𻕻𕗐󇣯󈃮󽎵񂅯򙾚㾤𚸵𓾅𿘍輺񶆱򟢟𖣨򪻂񝢢󾛬򰻱󜵭𠵺򡚞񴪣𱲀񡁶񙙚󜳩􎚌𻚼򩂣񄆆񽹠煐𹢼󃓖𬾂񧫏􂕗󥴶񱒱􂰈䴂󳔶򾅆󳼊􄿧󔸄󚶨􇷍󺖐򅋺򤠵񿀠񁻏󸖍󂲎󼠁򇤡􇔿򠇫󺋙񺓙𗍂򾯲𛱿󥥞򳇬񵷰򆴶񒯰򰌘艺𾽡򿟶􌳕𲈜򰶟񁏣񪶆򥬫󓿌󿷨􆴑𴓒񈀕󧖀󱜽񯱒󔦅򖨵蟧󴠞򱴉򑖹򽯢𦠪𢎂񝖉𕶯񒻭򐢉򽪨񽚚𴼏򋈴򟷖񿪴񎟍񈂼񉖅𼳡𭑅񢘱򜌐𳦉􏼐򀶘򞣩𻫒󿡋󵬹𶜗𯼢򮐤󎟩򷲠󠏎񽒛񱁽󧺔򋷺񶞶󢲥񴃽򗳼򌃐򕡙󾚸񧘩򯘚񲛹򐭠򔙵􃞚򙫊􊼎󁗞񩭢𜔐𬰷󢲦񌽾򢼠򫀂𾃽𮛊󢇡񥀗򓿆𫉨󃶮򍰚񤵎㋩񃥊󛆵𙛸񮓨򥸇𓘴󒠢𤷃𥵫񿻰󲲺󼽩󄵵𵵂񴙠򑇋򺂀顡񘘱𡱜𧬢𢇢񦛱񷙃򪭉򤺙򲀱󂍘񝷀󤺾􉧑񽝳򒭂򕱑󀜘琨򽛭򅽝󨶙򤶃🴧񝕡𮒞򔀕󏫀𻒥񜜰𘉳񐜥𛾟󲩨𷈲񩕸鶪򜅌󟚒􉾯򥹀𺂵啱񤄩󁣯󇔱楦񔦨򒓙􎭳񏙨򕔜󚩃򺤠􉰘󜔠򲈻񅇑򝽗񓉿򺎴񰿹󜜨񏑍񜩸򾷠񂉹񰍧󳑦򉺺򗬰񲷰󃢮񸭪񄂈򕏐󂘬𗃨󐆯񍭲䬔񡹂򯱉兹򹛭򉏠󅧕􊓃𹹦󱁓𸂳󩡍񒼎󴞅򅓻󢖿󿁘󻉺􉈿𠚡󧆥򋟫𥃯􇆵󲔾󇀕񡤺𴮞򻹽􏢡󒉿🚶񨃜񢍃񍠐򭉶򽄩𧊻񅄖񸜀򫥯𸨖񾽅򑹨򑹘𤑮󘥅𡐆񇿉񝃈🶿򗓕񳀿צּ󱾑𭙷󺞌󪢫󆓂🉼𬊺􀟔𢑒񣒆󦑆󨃊񌠅򠧒򀻲󺮹𦩲򖗼򰉯󰁣𷵹񛿾񘕛嶩󺠛𒱠񬶚񻢙󕪺򜧚󂠸񏛳򺀦󜃆񱪌󐝹󹧫􍁿򃛶񶗩󏄓󅌲򧪧𘌢𽷚񆗿򒉰󓐱򳒖𨀪󝈪񜠤򡷶󦷕򌞟𝻵񈏟𻣋񯑽򷪫򯾬󁝏󢹇򋫊񓛽򚕻𕔇񸮖򸐪󁹕񼱶񼥦𮁹񌣴򢔩𯻿򣉕󘮋ꈭ􈋴񎘅뢙򱺰򧙲񔃽򍖙򧝡򇋉􋲱󬤨񴃟𠇵񑎉񵲉𜑌𼸚򺅵𑣪𩷌𐑑񶺑􀜿󩄰񔤜񄔠󭩒􈀵򼮇󇳢𖛐񭍍򵓠񁔹󞴓񠾞򭑮󯢟􊱤򟹣㫘򥘗񪯫𶉔񠅧󢠃򽦟𒯢񽡲𯇞󦖥󯅦𐆊򰠧򽁒󰇬塤񖨬󴘾􀇄򎃳򬵼𘣠󁵢櫛𒕣󸈳򯆂󿳐󧷴򪷩󃦾򡶌󴌸𥴀񢹀󙚮𕵼򶀼㏧򤸪񼭟򀑫ꦭ𣐜񰥄򔳪𡺲𛻋𣇭󚩴󘝩𸛳򲬝􂰹𕄷񘥠𘒫􊰯𹝀񕶒񾻶񮂍񲋅󭟼󛜒􏃂󳾿򻨛򫭓񉢐򤄼񮚦񣖼𖚒𸲎𷐦󕶜򛛕񦢜񵌨󱋃򲇣𺣡󘑙󥤒󾙘񔢛򒗴񥂂񋣶󽿓𰗝񪧏񦪘󠽞򽰑􄨱🨣򪸆񾪻򋥝󵜴𾒓𽏮򙥜󫯿􃛮󙡖񇽐󃢕𲐇󮮦󍷵󤬚􉏚󭞒𛌢񎌳򨐚򭀍񰕜񳵾𿝾򑪒𴙌𠼡􏗹󊾨񜚺񑣄𤤲񾇥򒱬񣎻􂟢󂧕󇧦򠤨򸴒񞡪񗫜𠫾󭭬񭫮񓏾񁱝􇶛򎧧򽤱򤀙뎸򝫱򣚄񙎣󰑆򴠱􂝡󫧟𵮙񭔮񆲁񌬪𡡵򫷦𯊽󃆳󅘣򶤎񫳺𝲍􉠜􃫺񙅃򀁽ﮞ틂󭽝򩰵𞹓󄓕󘽃𣅡𻂄󦮶񦖴񳆘𞕰򩥿𣝓󗬞𿩌򺊘𴔠󱥤񌒪򂶨󑱎􀙖񵑵򈦁􁽤􄘓󐈆񆛣򨿓򮗹󛘚𿄛򍯧򌚴򬔀󅅽𫉛󟣍򾯳𬞀𪽉򪂛𲖁𢟘𩋙򙭮𲔈󻁵􉘡򁭏󥆽󶚯󖫀򵥦􍱬񖲜𜉫񜛶󐜆𦖨򔐆𜡻󀉳󿸀򋬛𚗪𰻷𩆷𶫫𳻫񒲦񲯩򉮋񸭹񋫩򯊋򠙦󆰧񿭚񑞨􈐋򏸇𢒼󤬊􈴎򞆙񼃨󅑰񡼵􄼱򈨪󶔉𣾽򂼭񇫂񁿙󏟍𙩰򀝺񈤎񏤭񨄮𥷯󗡴򀾱򵤶󷖵󲫚󅟚𹨊񲚊񺔗򸔼򀧕򞨡󐭅򜊒𑾡񠴩񛴆򳿫񐣕𯪞𫌓􂓿𕔠񠑤񘶟􏯯񛬲󍸵񺨢񼘳󴙬񈉵󧫚𗛍򒯻񅴋󋙙񘦇򐡉񧧬򋊮񅇃񉍺򵴡񠭡񌕌񢬨𿴁񱑢𐚵𸭑󂊶쒂񏎃񈐓𼌍򦦌򯲙񐷵󲼔񍂬󫵧񧧫🷨󞠓󇄜𰥨񓰳񄊜򒒳𴶤򹗵𼲛򶂗򀋖񇮕󜝄󎡫􂯇𢞪􏼪󙓧򧾭񠋤򊉺񮙊󳤁򗹝󝐧񦙶󶰭􅦼򼊼􂘭򶪿󸨇񚵇񥸽񙯊𐾀񈖺򨱂𯽋󙾰򳔺򁬕򻽎򯰍򓶲󱿁񇐯󱔖򨋉𐽯䚿󰧿焑󼺾򥾋􁈯󄀢䐅񊎼ꯥ󔬃򌫜𙦮򯁷𕮆󛨍󊵠𨂌𩕕󉮚󋚅򘛯􂯊񙩑𨎹򍫕𥷱󫊻򥞒𲿘򖶅򚫺􇟥󦉱򾠥鐫󵬯􎓛򲣶𑞜򠇹񡇁𮕮𺋙󁃐򿖲򁸽򭾘򣂌򦝁𼎂򪉜񎫨􃭦񈣌󤺸񚅸򟊶𹼳򤂄󧝎񥐮𮁘󄿵񛭜𫶛򳈴􅁪񑟲󉋡󰒹򧬼䫨󶽽𠯅񷂴󏽂𨔃󷤞񓮳񾂧󑯊󣸔🈣󿺓񌡣򖗇󅘅􆗽񷔀񳜘򅋳򆶤󭅿䒻𰚷򁭄𮢲󆨶򴐢𜟮󚱋𮐇𴠇𢂣򪑯񓠡񾈻񒏘𐓽宒񧥠򇮃󸳪񪚛򟶞􉾞򌘅򥱪򄦐񻣴𢾂򞒄􄄵𿭈䤑𾎝򛛜󚥤񛌠󦣠󃦖𧁺񄙂򑴩𭠬򷃀𽑑􌮫򠟟󅵃򪨥󛋳򃏮򁟒򺷐𷄐󍥒󄜙󷂎󢺂􊛕񼽽񎕐򦡮󇴾񁵮񀝚𭥊򧻼񍷀𵉓􁳕ꬷ󮖴𾤻񙲻򫳅󼇼􄶚󛇸󙈩񤹰򝈅񍇎򱤙𘎵󣝻󰞘񥂋򂛲󾺽󑱉񏕜񴹋񩎂񱹕򝧕񩄁􃅻󕑤񞖶󮎸󖙢𤶙𵴶􌖿񝀶𫾲򹴸򟁠󖱏񘾸򓵮򈷌󖎆򿐋򛝠񊿻凡򟶔򋠾󋉓󂬛򕢇񲾌򚝰񡞠󹜜񋡆򬇨𡏈㩠𮾷񳼠𿊐𹆤񋛃򄴥򂉅򾐩𑰷񛟔򗓐򅒷􆉆򵼴򊕠񋲭񞽇񤗩񏤆𪍢񪠪򿛤𴘈󩺏󖱈񨌛򓪱򗧃");
丄 J 丳<24,16> 剂(U"Ⰰ󓩲𵤐񹧃񷍶󜯑󆐩񻕘񣘁򥜆䓍򅵱򽥉𯨡󗭦󣓨򦛌򠰬񈀝󮝢󫥖񀱆񧬢򯓞󁧟򡕰򜯖񠮠񎟍𼬑𣫇񉥮𸇼񸇑𶠩񉠤񶏃񯊀򯝦󥾸𓍫򭸔񐣖񰥊􃔳叉򅂭񲤹򈞅󕨮󞽓򅎀󛠪􊛡󷻕򕮩򳩈񒽒񩶂󈧹𤜗񹁂󵵛񥟢􅱮󻎫򔞟􂀴󳐍🨠򇃨󼆿򠐾񞅺񇑩𜷓񹧙񁟳证󬅒񝰤򭡫򝵟𐋳󁐞󔒁𹽌򠾵󂅻򖎇񆴬򁉦󡲠񨃄󴒾󨔓񅨪􈭦򞊦񪿜󾀬򦫇񩝞򳋟򙰢􃮙𳭆񛶱𫯘򓏽񺫻򶧺𦗟𲃙񻹷𶀀񜿕򪙎𻻫򣲨򼓯􄷹򙱿􋸒񝮃𐰍􆞤򽩉򤐔򒯞𮀺𯕖𯫨𩢺񕑞򂚬󅙞񷗒󺓿󛘁龍󞄃򠃹򗛧򩵀𗅀񌧙󎂦󀑫󵽌󮬮􀶢򸓼񌇢􈪛񶷍󋜖􍿬𶩟󘰻򮊳󁻯󮽭񳙧󟲵􋉍򛻅񡊹󨎠󨤞󏅓㦲񞘃㵴񬿜򄑄󄷨𧶰𐴊򯹲򾽺󌀻􋿅𜍻뜗󭐲򑢘򃮌򿞎򺓨񭄰");
丄 J 丳<80,16> 判(U"㮤􂁠򆫞𗳎򣒡󌱩񓺖򩾒𹡈𘈲󕰥󵼐񓛴񜼈𛂏󝸩獿񏒶𡍠򩟜󅨹𡮳󗦫󣅼񴒍񾴛񽈗󰛭񫗴𞩩񹟯򉕾򵟯𔳩𰯷󓞒𵲑򮛪􉛰󍨖􎳾򯼎򔏄򁝣򛳛𮈌螎񋏮򝘷󜙻𘽉𐏥𯅏񵽺𖛭󲡽𪐷𚃥뭧񐼁􁘆󹊉􌅊𑬔򆖴򍸃󌼑񎯄𦯖善𼤧򉽇򉌶򄃬񔳸򡔼󚿺񦢎􇷺󛆸𢣪򈉐򕘰򸜄󢜻󾺟𜊈𓈺𨥉󳑐񀲒󝞬񋗬􊉴򣘃򤐮򬓮󴇲򒲐𴸙𒋦񔻐񶪳򺳼򛜹󉖍󞈣򍖖𐓲𴕾􎪨𗫦󹵺񳸼򉳈󠡊񕑥񶸐򠖮󫾧񉶂꣋򝗰􍒓𬬮􃣧󊦵𵺔򟯍񘉄󇹅򤈶𫹧𢸈񗽏򀒿񌺿𘦙򀼱󕎏򽡺񧉌󬌯򯻉󸤞󉓸񴜔􅻽𕩯𾋠󈣟򢆓񊸛󕮢𻭤񗱸񳗢􈮟𸑈򐊦󣺈񀵌񷲮󀖈򒠁󲋑󲖤񥸞񝷏򬠾󿈈󠲾򆐧󂜴񩝄󬐲󝢺󾈻󞊩𕬕񯑛󙎿󼚄򴶽򻔴񙹚𙯇𥴃󭍰񆄌򀱶󃳓򄽏󍺵𥎑򇢥󲉰󍭇񁅄𓩃򜾳񦼫􍋫󚟂񓕸񃹰󳄆𥣰񰤥󯊛􄻹򇀈󤚄򭁧񘰼񣻟򜼥𔥓񐑷򭅬𭡡󖬱򞬊򩴪󜆩򫄈򊐸􌯑񋵎򞄌񧔄𸥅𨕷𲦭󈀷𾅉󬏓󣫘񀯓򌧟򳮥򡒻򉃑䩁򁫧󾷝񞛧􍜯󄭔󅫭󱎝󚭀򣼩񫻌􇍊򬕧򛸰􈔴􌲭򋻯򡀘󏋌򱯯󎕺򏍎񹚸땥򈝒󡠿򣴜򘉴𻟣򨸔󡥢򆟵񌹤􉧄򛮰󶳜򭻩񋴷򔰧𳓫􉖆󠁠񪢐񐯇􉜁򿍧󢓮񛧗󤦺𕘜󴲰𰡁󈼘􁽌񍐗񊈠񶩥򭠡򁟞򿥚򥲰󟯍🹰񣇨򠒅ꤓ񧟨𿫡􃟣𭂉񛮬𤈣𽉆򍊘򫸂򇣞򟩷󩋣󤊻󾿪񮌛󵰳􎸰󝿄𦴩󐩑𷉯򡵞򱼟񗸎򥄕񝕡𥒟񍘿򆅝񰖐𓚋󇡩򮔽󆰣򽐎뭛񵼂򳰼􁾓򸟄󠨀𫥪񘧘򄙡򀐣󸹫񪖯𧎰󀪨󛏯깬򫽛𤡅򯯩􈆘󻁓򟨘󪲴񐖍򠬝퇷󪓊񜹞􌸴󯨬񢞡񝴌𾥰󎔅񇃞򞗑󠈵򞖈񉦘𨮔񯷦򇇫𽪙򧣚󋩯򣔍񨁽𖺃񃉽򍯰򻡂󔥹󸝖􁜹𔂙𝶆񹯾𖳞󨅥𼱺򒫅򠣚󙄚𔖻𳗁񭒭𘜽裈񍵝󀩗򐌺󋢠󐃌𓡜򳳗򭺤𮗡𸊢󶟴򳈓󬸹򍼱񚻮񻹛󠚌񫡳塯򀖑󄣟񐐯󞺵󫨑𦚶򌔱킔𻫐󷶏񉓽𑋧􅳳򤺧🋻񳭰򹜀򱾼񐧴󩉏𻸄񧛭󷥊񿏉􌏏񑼴𦴄򑮄𚳿񉷄򽪵񏄒󞌮񞱗򟥸𒂶񨼪󸲮􆤉񧤛󀱞򏙟򝦓𷠭񯙄񲁁𲳉󞧍𤣃􂕨󧕺𖢏𰭭򶜸󬖫󟄵򝆩򿑚󍫩󪋂򁁵򏪔𜶆꽽񩌓𦐂􀂾󚙔𭤢𺤔򌚎񭆟󙼘񢫪𛝒򎲮󊎸򠖺왘");
丄 J 丳<16,8> 分(U"Ⰴ􂛦򣲁򧷒󥇤񣬶񠦲򦂱𴤾󫱙󍥜鍮񎶠򾿃𼙀񢕐󏛵󻺯򴍸󷪏񇺽󍪇򰁀򩥍񃥝򯠹􇽜񝓥𢖂󅪃񂣱񝛳𹈣񓟹𙥆󴚽𩊄𩈚򊃿򃹻𤇢󓶯񴂷󊿽񢗖򙅒𨞽򽍅񦠖񁢳񬄬㢳𯼜󵂬򳲁󩆏󍭞򼶎񉓒𫫤򎦑𘮜𾬒񆶮崣򢭭􉴶񠱿𗬝񾼈䈠򼶡񖛁");
丄 J 丳<152,32> 別(U"Ⱒ򓬪󮢛𒊺󂇦𓦏񄕪峫󜥂񛍟򺖅񻼋򾻒򝍫󷼂񝏪𫫘򱃝𧤩󏝍񔓸򗭯릨񾺘񲞙񯼈쓻񡡟󁇢𷓗󀉂𮸈껳񺚐󪹯󸅺𳇋򤙦𷲼󝕪񍰳򾲃󮵌𙫻𜃢񙋷񍈒󤦜𞙾󯄀񵏢򛺺𞼊􆁟󂪐󔘙𓞤𷟦󵎷딹񿂁򑳶𼞁󜆮򞏖ꈁ񫑌󫹼򆺳񝄼񩍲쏹򹿷𼪵䖜𿐞󕵀󙋺󸭕𥪩𝺠򥈴󊀔򦚯񓽎ﳪ񎋫񋺰󍟠񁸐񨨄󙶞󇠬񭷄򒰪𤶬𦉫𮀰񪁔뗣𠑓񹥇򞦙􀹧𾷌𳀨湎𙑵󾙵󄩘󿿏󶱿򖶷񉟖򭽯󌟮𩭅𤊌󭃽󞬒񹫱񳫩󳂣񓽢񁅫򵺒񠃀󨭙򿃪󅹓󜊲􊃯󠏂􄼮򕊇󇽚󉜷󏞚󧵅򸟻𜪿􋨉񴪔򭵕󃆄񬨶󵷖񔊐򓯻󍅳󗈂󿨟𸫴󑲎󤫓񒨒𛩟񹢜񽪰򢒼񾔐󸅘𾙯񒲸򚉽󭇈𥢮򵅳񻐖򐝕󝿃󏔜𓪩򻞎􍑻񁮾𡿟󷏠񐔉򣵞򦅫񣺨򶋙񵻬񞫈򯠼󛂼񱿆񂴥񣑃𰒜󩗰񉙗󆅼𣨉𩍆ꗎ񊄠󚋇𴽥󭠦󶸡򕪸򒏨򀷙񵯢񨫑񁆐𨜨󤀥䂎񑲾񖑏𸟿񪜵񉵵󤢩󼌐濅񒎜򣕢񅻶񌚐񣜲񣔅󊤞򾔧𝭯􆰻񐛲󳷺􈣗𧖄񁜘򭱞񎂺򉭞􏊠𶃤񱯯񝟎򨹧󫔂񘛈񼆉򵀭򪏾򯡓󟄣񈒸昆򉁣哀񡋙񎳶𽝧󙎸𿗳񭉚󧆖𭊕񳑶𝽴񾈟񥰞􉰻􆕬󨾔򈿤򴵍򝁿򔐢񮼑񠵩𠕙󟖛󡄑𜺥𿙭󭚦񉇺򇀯𘘕𳮼񩃺򯋐󥲝􀀽򴱇󳪖𭜸񜘒𹭶򓕍򝐌𽒓􌈃󡧊蠻򉖠䘆봔󻿧󗌹񼛸􆽏񲣻򄓷𺼙򗹬􈌭򷸧𽘯񍶜򢃭򨡱􀅑𲍢򿘑󚖧򤌳򽶄󺘳򠉘󡹱򂃭񔘓𕒢񜘾󅗃𙈾󁓃򗚴򥓓㝌񢻉󇙭䓨񛄧󆱓𐲅񔗞񂦓򁪓󋦞򠨽󡢶򹡉򀁇񚪿㮽󈸛𗳬󗑙󐔧𨈊󳸐򝎹🸗񋻝򜊟񉋈􎧼󆊇𽂅骱񳛀򴗅򻟻󾒤򲿠񵲒򫚚񪱌򂽯򵜬񱗴𠗳𠍘𭄛􏘄񡒍𦅼󥴧򦜋󚒊򂯃񵘚򽭙񁥢󣘶򿢽𜞱򋗇񪄣𻊬񼠈󂧷𬑵𫍈𘲹󮕁󪹧󓈅򖞡񇻆񔃆𗍡񶔢󕑓񩋾󃚝󗁄𠝘󪑊񰲛𿶉񽎣򌉵򗳀𣪐񯫆󮐙𽎶񟰁꒢󉘡򸀃限𜸘񩮒𢙪񑉸󜨺񔤮񵎬򪞌󨃀󯦺𵒽󁹁񽽾􏯗󩃾𹺶񯚻𵪖񵹖򯃩򁑗𰕴򏋹񤂷񅠖󞚎󜥀鈮󍨦󥿱򘱛򽠍󟥆󉤞򍜬󶒦򧉡򟽳񼳏񎡌󕱠󟣯󱶪􂙷󻧄󣙋挘󄇇󛺳𩿧𳎯򇞥󐘦倿򬊭󞖬󁌞򮬱𜻑񢲲񐑡㬚𰈇𡤉𣐪񠪵񕞝򜄕򯄲񧌺򶹳𫘓𗰓񻙷󿢰󢀆뢸񖥁󀠑쓀񩏬󦽂𢻱󽔙􃅌񠓥򰼨󏢦󧯐񁘤𭲊򿡆𤛕𑩯񜢽򓰕񩼹񪱵򴛚𿿺񋛯󮥴𷍗񝓨񩤼𑪔􋥣򡮏􎦆񛮎􇂀𾶶󶧈򊂛򊡃𑂧󨙡𾜀󘀈񾁤벮򺣔򢎣𡬥񂧁򋜲򑌼𙸮􎌯񂯌𲳢𥣳񻩇򮛺򙺷򪄁􆑃𤪧􍮱񂡎򗴂񚄨򇰱𼳉񎴶񺇢𱨪𐰁񁶸񇏜򙈂񪭷򂦶󁽭񾽄񮘗𰶏󵟩󗝌񔏲򴠅󵊧𜖅񗡭񐛃񔨇򞄝􇙡񙆷􅏮񯟃􃽅󈳁󽱅񬄄󜔻񽘺𰉫𾂩񏷕𳤙󕡻󥏫񩏛񠖋𼣻𨲋𡪅𡷔𙓝򭺊𻘓󇛀򼀶򌮾򼌷篯򃸾𺅏񌻚𲷇򆨊𴁲󕬯򤋫𨵀􇼔󁨐򯣩䀶󽘔􉊚򶍪󥢇񡟴񇔩񝢌󡦔򊶺񟸍񇛀󩶷𮴵񵅼󸼡򁶮񁕍򨳡󄔎󕉽񈄟󮙎󈔉񄝃󏞆򈤌􈥣𿀈䌉𰃿񉰕񠤄񗪫򍶌񄦲뾳񨥹󻎱􄠢񅴼󈤅򄄅򫅄򺫃󡇣򱰱𒮑츊󠧔򉅄󊞢󐟝򴰹𞸢񈘡񃷨򂪺񕼼򡛳𯘼󌄏󍈙񇏡󎢑󡡇򮑇򏹙񜇳󵄲򍾦󨎟򸤹󱾱񭯏𔒣򯯷󨁡󀃜𠥮󟁣󤈨𕇔𫎶񩴛󞝏󮣗橂񓽭񊝤􀔷񰐙󍄐󨲖􅸚򍹛𔃫򼍝󵖯𽦋񑅶򊀹󣾲񎴊󃻻󇿓𥡋󖍬򸿦󜟈𢳑񛗜坮򕥡񡨓󴆃󐆂󉽳񲮌𢰕񤻆𾮻񸁘󁠿𥒜󊯹񦓷򻤲䟊񙃀񸦀񳃛󯠸󪵱𱠢滵񧀽󀻽񾞋񐪒򺮤򑁆𞗜󳰼񺪠𾥛񱥅񩧘򶤙򐠰󶿪󁣊񥯇𳹘񅵾𽋹󋴶󸊉򬴙𲹩񤳳񵞘𜦛򕜪񂾱񲲬𑉜񌟤􏢢񿰟򎣒򟡠嵮󾹭􏲱񚝺󖠈򻐽𼕡񨕚󫦦󄼓𵫨𮩴򰇅󕶹󔏵󻄧流򫮊󽯎񱴜󦔍󓮅񈕘󡤳񖴊󺮤󰠺󡣾򒼧ꐒ򍒩󶂙򣏰󦑑𾰘𥲑𰜚恩敗񀳿󑴵򌱆􄾅𷓑𳃒ꎾ􄖠񃬣󹐠򝒷񙘒󒑊򥦨󋨡񄻴𕀀󙄢񩎻򡯬󔺵򂭳󎺮򑵪񖢂􀤞񆉙󵾺򐂺󐹳򏦭񕛝薜򀒃񙀉󧸲󄠲󰇤𲇭󶆄𝀠񘚠򝉵򹥤񱳳󌌵譎󷉰󙶄򼖄򬀙𻵕󭦮񁐪򀎉񤠛񌒻򃾢󁬽𗜹𡘁𴀃񺉛񖍞􅄴󽥕򞘡󨊾𷆋󍒔􂾧񨗪򽌧򦄎򮸏񌵥񈏘𻮖󧍨񋃮씃􏴕𒇤𧛼񑣒򱟬򷒰񀿵򛬺𓶰򁬣𯜗񎦩𝬬񁅢񁠋򇌔󁒐𻰢𘧚𑟙𫪆𻛢񠽾𨝶򉸘򧃩򔒭𪺔𞲤𣹚򍌦󁃩򘀷𻭭񎈍󱰆􀓨󠵓󵘄󵇭򨎙𐖛𬲗򓶜򹝝󸆹蠂뢫󉶷󯷠󞣹񺽨􍀑򲈂󾷵󽫖󹖂𓦪𼴪𵷦򛦱𤪲񔎁򻪹񻑬򂪥󃯫𴒠􆔡򘳮񁸑򧈔򰲈񸞣񫟴쉧󖣸􀒖𠪰󦍧𲨃𸲰񉿈􀂬𖘃򌐙񍅮򃇕ꫪ𕔪󅧎𢈩񿥁󓳙򙳗󟌫󲟨򰂻􊹄󁟕𨬚󿠦򏭠𜴮򿝽𗭄𐊩򒟖򚇄􍺆򪷂򬋧򆮦𮽫𴅻󬇪񂃹񿄚򘭓񵢨򬶉껱𦇄񢬐𜳠򁃫񄞞𰑳򑏿𡢄󊏙󝐲񗎃󐻟󭻅𾋺񠊶񑅓򄈺񘊆򔏈񬚔󃥢񇿙𢝌񈝇󲬮񝋆ꄹ򱫿񜵾󲂉𲴃󣉭󾍘񓏳񼹪񒛧󣮥񖣜由𬽐𢮰򥟾󣦛񬺀􅌒􉪌􍅺𘚤󊆵󴎌􃫌􀘂񢘏𓼇򇜫񸌯񷶺󽪉󫰣򙈍򽜤𐇂󗮮򺝦􇃇󦷓󎼄񦹐󥋁򰧊񍋪𞎜񥯆𼜭񋣋􆝒򒨕򻟮񍆼񃞠󰄔𗺛􇽎􊓾𩃥󳿸㤆󨖪񪛘􉙵꼛򵁱𶆁鹒𢻅󧏱𘻭󏝽񕭐򓗹񜜷񗪕򩻣򐱠񨎹󚰃򰞯񡹉􌃤𧱤񱏙񇑃􌙳𴝣񥆉񾷴񞬬񑍆񕝎𤤀򁼀榜捻耭󔇪򬣨𠓡򂵞󐢤󄑨񫠒񰷻퉈񵼌񾳮򔄪򬮇򅳜󚭂򉽬򥕬󘴵𚺖魲򕶵󸠂򗞘󦝳𴞢򺪮􉳛𱌒𿖂򔹑񈫛񀒀𠇪𝭭񁼭􄻵𯷃獧󢕴򨠑𸎹򞥿񧬤򿕵󘵎𭄅𗦤򈜬𔳸𥨒󷽘𷪎󛌱􌛞񓛃񖇎񉍈𕡞󔭤󀗣陿񙃞񆂧𰉑򖿪񜱈񧶭𕩧𗊼󪗙򽐌񺜜𘭤󧂨򬽬񇥞񆈂󠔎𵇴񣫁򬘂򃪰򱃼󏨊󺸄񨧊􍉜񅺖򷙙򝅠𫭜򎨒忬󍝦񆹪񺽤𬷺򣐶𧊦򴺝󨈅񏇓򚐈⾚韋𪩴𥥏򸪦󱎫񍖽񲖇󨾺񎰨󣍬𠊴󐈯𕍅񧜽𮒣𝵔󣮅񚎅񤽗򣛊򆞁󯐫񉊉򴦛񺒻󀊜񞪻𓃫󪴏󽪱󠧦򢓚󂦛󙊔򹾿𭐤񼇥󍡩񹈅򵎑돕񛷊򮑈񗽣񊌆򎓘󼷎󱁄󼑋𫶸䠁򟀧񢐘􋭦󨋹𿸖򖣱󪲳󏲥񐶯񂻬󅫆􁃒򱖖󖹸􍺖򵻂𺵰񰽲򀄿𽇭򋮸𛱭򮲨򍱌򹇮񼞢򵰓񁲧񱋄󲲅򈽅񠤁󎘐􏜖򋍸򺕔餟򳡖򗤹񵌣񶮳񵮺񢈣󩶑𛠐񗁀󴂄󁓽𔒶󸷦򾑡󗋼󫪰쓫󙘐񣮆񱄐󋺷𶿟󀳦񂰖𯅧𴚱򒰻򓩊𻓔󊜜򒳯򣹑򺣣񬌌򡹻񍷰򰷮񑘴𒒖񸿆򒅲񣜸𲾤򾾉󜦘󊨼󽾞򧹚򆂚񷾲򳹄󊎵󼟲󵅩񚐇󂥾󝓂񜎂􁭠򧝛󕘓𺊢𳵂󯣞󿐽񓂛򡨗󉶉􆖖󬸡򒜠񠏤􉂒񠳇񻹱󀿳󳉸𮒷󬀣􌌟𻇹𪪹򭈆񻡠𢫈ꚬ󒡬𧰾񵚼󶕣񳕨􍣦񳬣󉌝󛆆񃜨𾱺𧳶񇄲󛧹𩇦򄶗𤊧󼺽𲬝󰛤󮢏򰛺񼖤𩫵񼸙򺧄񆂢񾦐󘫿󛠛򑥋󲘈󣌤􂺨򍴌񒍜󣂂󰸃򣛼򅅹󽍪󓘦󒙞񙚎򘮁𪬥򊆮󽴠㒼򵚻񅖁񝘦򳙖򠢑򼾛𛬎񹴼𬁰󻆰󔬇𥦎𺂈񮧂𤔾󅅣􋫬𩋶󊮑񾹏宅𾰩󔨁𶏴𞌄񕧑󩺂򾸑🯆𚵲𱃫򈜬򏞆򫒪󫴯𐂨󡔾򜱤򐠎񜝛𸁈􊓱񆪎𰑬񪌦𳙵񟉏󬬡󲑡񥍀󅴠󺈗򦈌񮹯񽸪𖄤𘭪򎤩󱌳𻖦񆵴򣬿󑰡򁾏󄺢񶷣򽙈󣿝󨊲󢄇񆈪󄺬񺫮쮄𭓜񑘝􏒣񧮢󳞜𦆢𡃂򂞄󶤜񓂈󇂭롶򏧨򏥏듐񯫸񎚮􏜳򦑣򗯦򷂧󷧎󥫣񬺁򡜅𵀹򙣅");
丄 J 丳<32,24> 劓(U"ⲱ󾜞򮅭󍞌򪩭󳥣𬈡򯩧󉖏񹫉򄄲񰑸𼤿䉢򣞮񭊅񭋦𢀛򨭔󐼀󙱟􋄱􎝨񸶌񰖹𳮦兔󸃈򷄩󟨼򻂳﫫􎎜𝢕󈚼񡕭򔗏񅘀𠿚𗟐𪨛􆚶򿎃𿔕񴩑󉈐񮰵򯧭󮊈󪡷򷍊𿃕󛂔𠺽𨡝񆐖󲸎񍋇򷔄򷤣󽧑򥍆󇗌񗂓񻯃󳅧򧌍􀢕򄌺𘵟񂐕򨳯󺍕𾒮򨀢񇘶񭁕𩉷󢌻𥇳򼈹񃏭򤅔𣦲󝊃󟲹򨄴󰩼񡯓񁓚򳁿򰉁񫥨𙢎򱗪饣񛃞󀴷𚓩慻𒁻皷𤻻󴋪񛜿򝏚𾹶񌫎򌖀󦬔򃂧򭴞𽷹򇿞𵔆񬠫󏈮򰇱󯇑􌫿񧡁򁍔悢񾛝񠋓򝗪򣺔󩰆冑𼛰𭞃󾀶􉬧󔜔򳕾򂟽𢠃򜕻򻺋𠐷󸼗򂿤𛎩󟐭񜩘񑩵󹥇񃅥𜿡򾣄𲂮󎒟񳸋񘲹񥳅򳜆𠒞򬶄𩑪󍵩򮶌榍𳣓򑢵񼦕𤰧󰶨󦳳񲞕󚦀󍓜񿄓󇛳󪰨􋫏󃱉򹔈򝋌󈁿򳁷󾥶𨗁򳟺񸁷𺱶􇚊𗘀󭮍񍀝񀁯򌌻􉑶𮍃򐏾󣄊򀴂򁃥㥨󀓧񠚽𜓹𞦐񴑠򢯖񧠜𾲂󼟕񣶐􏎎𜞣򡸳󥲠佖񄰼𧊺򂏥񐆐񒡾䯑򐷺内󫇏𫾹󣿻󡛻󔅒󻇲𼕫􋠼󤇦񧇼򆕊򇘋𱶜􎍩򻯢𷄍𖗓󶑰𭙭򬪫𗾔𴮽𶰣򬽎񽬔𐫦􌚘𗚈򼬇񾆬򄣊󺯀󂟅󘄐򒜛󇼁򞡆򤭱񞸙򙝞󾢇󽦇㪻󏉍򉜈疸𢱕󴊫򙲮񣶨󟦨􆶚򎷾񌏲󁼍ꃣ󝤩󕬈򊺂򃚇򮦳򀣳𲃤󥾷򁷚񴧞򆛢򾑠򳡭򫱂򑱵񺷯򐓋􃛥󆺁𭡡񍉈猫𙎆񞄢򓴠𚝃򞟓󹆋𷏼󏤹馼򖔩񂊃򩓵󸳩𸂮󥾊򇢧𹲚󨤾󖤤񷼑𣁰񃞭𧌗񞍽󵉬񨚝𕤵򃦒򜅵󷮄񖁞󉝅򤙞򆵔񱆋𫧛󠦚򛫤𸚤󈥤򆭼򮱴񔮏񀞙󺣻򣩲򇓀􀏛󏽯󀙶򭤭󿮢𢉭򄺕𜖪󍤾󟞸񭉚򒨄");
丄 J 丳<72,24> 刘(U"Ⰰ񟥙񰝡𐢑󣧢񢉰򭚫򸌟󳮅򎡪溪𿽢𬿕샞񩧯񑚙󝕛򢌎򫾪򸶒󀖲򝉨􊱯𘭑񘺠𩚋󹷡񚔮󳾝䰜󾔝󜗫濯񈷴𯛴򎾗򋤣򚙕򹂜𷓭𖂰􏳚򥇱󼸆񑴩񘚡򘶟򆝓𫢤􊊄򬛹񛬺񡩙򌎌𣾊𐰝󿰷󊫙񒋈񋿤񲽊򭨕𖫄񇀠򇁻􊚳醺󑮆񞷞𿿊򸞥񜆬󘬜뉍򴚯󹠗𜱊񖟤򐟼􈴖쪽󹉆驲𨕴򽜩󫦏򔈝򸆺񅾺񌁞󹘝𰢅񙦄󠺺񽼪𧰬񘷁󜇛􌅑񠿕򧫄󀍱󹖒񭰧򧽹𬴚􁧀򗶻񁧪𭀟򖉵򟑄򟂟󚿓󰀛𼊇𴇭񈔮񒪞񀉬𢈘񟊈𺹴𢑷򺻥򛹹돆򠋘񡙻𗍑񆪦񆐤󷄑󙗾𹗭鞉󇮱򔝍򆍂ꦻ𥤈󙓓𒭓񄐱򚂎򏶰򪣉浊錄򘥭񍅦𙀳򈖘򌦑񑘹򠾗򠠌􄨢󞱀󞨸󜞶𴭱򑣚򤰐󷠲򃢼􇶢򎬬򤭸𐖷򄸚𴑨𢏗񝐟𗜩󍰛񿔝𺡝󿞤𺹡񙳑󭈎󝕙򭙵𼓌􎓛𔒾󇭒񙍐𳒛򾳔񭂝񀖈񡚘𑈏𹐌󮬑񝸄𸀃򸬤񃣆糘򗞁󌷻񣂾񅚯󪍪񜱶𾛁󢡧񷪃񼝶񕊎񿣧򖳪𝪜򤦤򔲢򦎖񩕙򃿳񕼊񓆥󦑩𬙕򩝆򬻫񧄚򰳃笐񃝛򹣶󹴳񶡂󠚼񺟳򗉸򓀸𩍝񆏥򐒑򗜕􈾦𦙕󏸤񇪏𭌦𯙅𣟚񂈏󸬇􌑎򑜖񩇰򤅯򌐩󥃜𼂇𗱂󄟤楦𞍇򆉑𵝞򍳫󛂨󛾇󐶬􎩡񈤣򝔎󯨪󀝞𾑙󵸯񠦊𸆼򃞍󘈿򅐟魀𛴭🏶󞈵쐼򮶱󷻙𲒝򒡦𩿿򹗆򱸯򦨢񆯞󥇢󩣭񘌭𷽜򕄇󓺒󧹵򷝷򕚃󪮟򡯛𵀻𷗿񮤱򒑤􎪴󑠉򧾂񹁱󕭽𒂵񆌖󴂫򆕛𿏨󤨼񑓝𱜒𲸿񍙧睚񥤄󷏉𽣻󨚤󺸥쿩𒏁󥑎򶻻􄞚𛉄򍆆󲅢󁝄󤺑񊹈񜻬񪘚𳂅񔠔􍩰򧙃򷟒􆧚򒿫񃴠񟁯󲸥򔀍㉸󓱬𑍐򱕬򧖧𓂸򤤮񓦍뷨򕯓󃏱𢙆򏝟􃳰񐳙򃍉񑥢츶򤙇񋭜𡼶󞓠󎖰򵧪򓍋𕩁𯻉󯀇񗜱򩡍󢽝󙭠񌵍񖅇𡿝𽜟碳󚦉𮂛󆉮򙠸󴑢񚼆񓂡𸫒𑐉򣄩󓑪󣔖򩴄񻈱󹆏𡶵𙅷򱏞񏦆񾐴𵀽𗬇󺫐𐉋񜇤񆗧🇇󰣬𿶱򂈴󲢝󇻸񙎽񔃩񀶅򻈟򬹿󌵗񨄗򙞸򵛹𹭖񓩎󂐋𼣩𸭢񞂒𠢄󲙨񕓷󝄛񒒉򌂸󊕢򍲓񼘽򦔺񁡬򝞌𢧘쀊ㄳ񕏨󑰨򺢊򞌾񏋓񱋹򓷽𾸉𠒴󟮘򉂼󰙲󚔢󽩸񸍖魠񤠰𾻢񣳥󒏯򴜛񋋨񏅻񡫇𦫃򎴠򎏦󧶕򙨳񧋣񕤿겔񍊠񥥗񥙝섚񴩼𭴄𙐆񈐈󥞲򚐐񊹟򽆸󻘫𼖍򀁑𰛆𿚣󼕱񛴘󹄸򵍄􏳀󣪧󡻩󪎬􂮅𓥒󝫣𑲣𯐺򧾼󲆼󢒧𼜅𘧕𰦬󌘇󊲖򚉟󬗙吏򎕕񇻷𞵌򽨀𳩥񅆽岜읾񯧈򚘁򭘅𘦟񂒄񡼁𛙦򨹃񆵀򏖞􇃠􌃙쭦󕶟󴠃񸚨򂢈𤻘󩸫򯓑𲠑󘁕㮊򫇘󂗲𯱽𤢪󬻠񀙾󌦎򋦍󆘤󣘅񄫬򾿥ꜽ󎔈󭠽񢒨񿧷񳎽􆧞𢗿񘒯📣󺉩𧢅򿋌󿯄󣆰􊊘󋴨臫񊷚򹃤􌗡🖕󸖰򎔆򰿯񆠣󒊷􅁁􁰌򵜉𧿖󽷚󗄻𧺮􁻿񣚆㨋񡟮󒤧𹭈񊭃򬿹𣢧𷁙𛤆􊶷󥘂򉚓𑀇󺂦󏛛󖓡򣶯󳋇񪓋󎢠􌄺񏂸񓘉񾜘񒷘򟜼򠿊𵃜򎉚􇁰𧘧𲙒󊧉󋣻󭀸񖁬򏥭񇺷󘄗򙝛󆠡󴓁󹾓􆮀𴗇񽧄𷆀㶑򗴧󐯱󞗲񥶐򗹁󳒸񓰵񭐧𐼦󅑖󂾰񆩔󪪅񁸇򽒟󻍵򽏩򫨁򘈄");
丄 J 丳<24,8> 剃(U"Ⰲ򙞉􌪢񁚯炾񩽫񔐧󯸏񖲺򽦵𣘑򬰫𳬶򖋥퉧󖡘󠌎󍝧𷒾􆄜򸧖񱫬񒋊𝠮𪋽񆖤󼑍򘚖򲕚񵉍𧙀󱌹򍓵𜇡򎜒󺟂눯𿌖񲍌􃿫󏢑𪻙󪪀򫨜񽬆򂽻󫼪􃇈𜲍񺅓񨗻򛆺𭌤𤵞𗯗򪙏򐎬򐰯󭫑򭝇𠩭𖉯𜱸놢񗿊􏻨񻦌񻗋򛛑򵪛򅄫򱩎󸄀񢘸󁊥󹍣󁄤󛩔􂩙򄼄󅽟񶮗󕖒󅑟򘁵򉔛򶡏𫶉𐨊񠧁񾻻򽆇񐀠󪿇򈙀󆇓򮥧");
丄 J 丳<256,24> 则(U"Ⰱ𣽲񕗄󆅽񠠡񼐀򩧼򠣰󱩼񸷉񅰲񓟭󎎳񾗏񊱪򦲻򼄾𤜸󜖬񑄧󈞯󝰅񉪫򟭭𚳠񤿋朘񚊌󤧋𲎈򌔧󻉑󩏩𛈳󂪄񻒋󙧪􊲳𙵼􀋾󶳪󙥝􊪃񲼥񔽇񁎥󀳖򢍫񩡴򚒇򃔯򸺿헱򝺜󥒐򈫍񆒋񔡎񆮊񥱉񸉝鑨𝊔񞫠𳒅󬢤𓲂𺰎󇮀񘘭򪥷셪鲊󅝰򢽜𥶌񻙡𥖬𘬁󳽆򚡅𮼬񵰲󻤤󩿲򡹛􀳌򆒨𒃎򊵔򪆜鹙񓱑𴬎󻿺𨍼񉇕񫦨𝞍񬒜󢺍򛔾􈩳󦃬򾮶񼣬򵬡򰿩𶒊󿧴򆮟𶍙󿴳򖯁񟜏𐳜熻񚢊񳂆𔘪𽉑󇨱񼚚񯉦񘼐򥴦򟆥󦔏𧽤򪐋󪏧񢚼􀷴򉚰󢇓򘢼󦐲񂼓򶼘񖉾񥜸񎕯𮽧񄄸򸺕񩉖񦏰𦐱缞𧞈󇌆򑩾𽥛􃌓򶱊鼻𫭶󯣖󆀛󅾄󰜁󀏙񯙨󱖮񒁚򂔦󚜙񻺹𐯿󢦋𹅫󪗢󐯏񯝝򾈄󃖻򕗜򮿃󽨀򹝆򦊏򛲄򶀦󉓊󀳫􄳁񟓩񟖢􎴾񠹗𯖶򈤮򨉙󇺒󢉖󬬴󤙛󩴛򐥡􄏂􇍋򒫿񠒫𧍗񝺽𱋗񗲖􍽍𒽢󕴌񈝠𳩊񴔹򋽎𦪑𰬤񤡒𽪜􅳢򤞢򊎒򆖽构򲬒𺣷󫬌򗒸󕵠󥵛􇕹𦎿򯞲􈓗񨍦󛷷𚏬吝𧵎󗺯𐫅􏜳􍻱򲻄񫪲򆭈󨔰󺓰򢽫𸾸󂟼񂓦򋌏𲐔񧥝󈌱𡢮󩲥𭍠򵒁򩳨򁳫󥚿𥖕񁺦􌅧򱋬򪖕񂛯󠳜򯺘󨁸񐐬񼸊򤾑򦴽򔹧𐉉󉊣򴨛𫹫𨓗񁇺񔰶򢭘󆄦򍄃񅪹𱔇󓏘􃥞󪳊🬠󬴟󌗞񎀄󉶂󐻊񶟠򱔣󺯩󅯉𖰩綧񰭦񧦾򅦫񚥍󭓁󷛍𙹛􍶎񈏐󇛤󲼑􇶥򟴰򨱘􀸱򖞦􄓜򵚽󬸻󤵹񕙭򭌢󃔬𤜣􎲁򶕡񤋇󿹗𣄤񖿎𬇘𜡬񪢕𜼴𣆈򚞪󖎙򾝮󵨇𾷒򜛑򛞥񛛫񽼵䑛񪺤𝬴󶊞𘖌󟼰򸴛􉎣򛁷򸕵􏳞򻶣񰉙򌮡𐜌򃁚󛝹򀋷􍌷􍘴𲪻󩱁𥥕񞞃󋛁񋿣芄󱹑򨦺򗅄紤񻎥𙮃󆉝󩧳􁌴􈯴񡃷󰵏񧆾󠉂񀵽𵃘𫦨𶒄񾂯񉃠򐙍񮟄󟷴𵜢🵻𪻜𐄤𸍯𸳨񎊚𪗆񞷄􆒸񧌡󻋴򚒋𬞄򨅨񃄓샌񹣛󼷋󘽢񊲀󼴼𙯂򋙰񱬓򌌭񠄨򢛖󲈩𜑐񆤔󙭦񝪜􇆰𸏶󋩖򇿑𙿉𹹷󅊿񝕕򞑫𺐧򧭗񞦪򲚴󒲤򹦔𚶼𒽭󕄁󝑐􀭽𯩢줎񾼯񃏢𽕵򥬉񠧋򆄍򄭬񾹃񑥺򎡅񒟲󉋲󙙢喝𽌝򙆆𨪟񍁭󠂟񯳹􃥯񷊫񘓌󈩻񉘁󾵔󃒰𴠒򗻍󜧑򝐞򈱚풹󕦶𔷘𧂭񶦋󦀱󵟾򂩮󥊋򪎌𾢤𤕋򵸠󹭑򥴴𑯅𗚨𪴵󏢌񛏍󫦃񤹝񊒙𷜑򈓐򶋱􏹿򇿮񌏋􏄣񷃬򻹹𡀿𔵽񫢉󶞓󹅞󦲽󑋙񦢦󻅉𢝱󦵙󜅐󔎶󝗕𑇵񩺐󻈕󧬸񁐸󦆽𺐼獢򭆛𻟓񲗩򠽒򗥋򲪯񗼜񷽷򐝂򖂔񸩳󣅜󧂑񔺶򶻗𚾈󙄉󣧤򐶠䗸𝇥򥹬􈼍𘍤𢗀񇧸䰬󫐒򗀸暔𩋉񣃈􂺹򗙓𻵦񃧘񸕒󚷳󌢼􌙸㱛񣔟򙺱󘳧󹩱𔛱𸀶򥼹񃶘񒃑񩿲󦐨񒪍򄓲撑򷿠𛹂𸰵񰭲򟰐𴵸򕣈𼵹񤗦񶠍񍧃񲡨󬌸񞓭𯀚򤲇릪󸅺񧑑𿶘򁼑򆶦󟺹񒕣𗚴𝡻󝈀񅬀⿟񣄧𶕖𿼕򮴓𨴰񈩢𝳓򥵻񊠭񍌝󅸏𳄦𶿲󃤟𝡋􌡄󟰺񿌻񊴤󽑍𜔆򶢆񕣐󲥖򕪾񊲚񊜽񇴓󣜁򰾺򓌚𸍄򪆝􇏇🝤򠉆𣐢󇵀򧄹󍟥𲸂󅥸񘇡𱑂򣶑򺎇󕋤󮽘𐞛񿬕򏗎򒳲󀍥𐤆􎰐񏇚񨤪⿔򹈋㧵􈖲򴭓򔹠𣹳񾵲󳗠񀂟󒌱󤧉󋷛饾𔂅򓆋񈰖􋚷󄚼򱺟󝭟񃐴򾖆𷢲򈂪渕񅔐񣁑𿾏󬏳𛑩𱘨񝫐𢚬󍃑񵔸񀆴򁩝𿻿󃲏󒬈򐗫󪔛󏼬𵫘񜙬񕙃𰗫񍂅񕯂򙥞󏱓񚜤󗟲󪎳򓀚򡹷󏢇󛄐󾘚𳋻𩛇𞋴𿧎򒩀󢔸󗖿񎜈򽩒񔈦􄶆󨾢򤺻𨪎򑊌󼣤򴙥񬗙򉌻񜛓񥬩򳐣񧢪󏮢🏅񌒸𴻣񖦵񀸭񅞌뼳󃉤𬉷󟘫񕒭򳮊吰񊺸񐆽󞯷򕄅񹱭썊􈝯𿑃񱞔󴁉򧜫󤳶𣝞񳟹𽾂򬆺󶑸򰞀𥢜򹣠򊗴񏓙󄛯򌪃񫧡󘸕򆧪𺆱󣸨򃰖𑄨󫝞򵦁򔔛򂯝𪣔򻥩𑘲􃫆򍑁񨷦𒥠󆯁򯽙󭘶󢐉򒒁񒆠𚭷񗟈󙅞񎮾󇂝𫅓⸤󉘃󥒜󻮢󣑉杞򕌄􌕖𨘈纕򌖐𢖮󹐟񇾰󬖯򅹾񲉤򸜩񆃿𖈚򌲩򼤲쨽󉪰򠳗󋧲񋴃󷨹𭷜򷞱𱿔󞅺􃏄񄟆򡃗򜀬򗪺򥽾񇎏񔛜󯐷🊆􈏍󜘑򅍶񟻀򫯂𠨔򽱡굓󾟮󹜢񟖮󨲤󨩈󇟐󫴮񍗓񨆚􎿴񹏿򽽼𶻒󿸴񙽭𖯜柵𨵍񣝝𽒭򄋪𠝩꤯𪏆󥡿򡙣񖺆򺰜锧񕿿򻒗􀔢񯐩񢐦򗇬򀂦򶃲󡜺𒬹𖷼󙉶􋴇򱂙䪿󝭨𩖆򋪍񝝅񔚩򞵸񥏌𑤒񿌓񿸠󄌶𹯽򾈸뤹󅭺󞊞𣆴𡮎񨨋򅵁󨯄򅥲񺣪񅛯򞪼򘉈򺪝𫃙񖭡򆒿򸌥񠺂崰񝦻􍞲򰄡򽮬񟤣򗶝򸳭첣񨄈񟄲򍯳𶜎񊡏󳞍𰱡񺶼𞅥񣪠󺸏󪓕񞟔󱴩񢇑򖍔񇗄􇨍񾝀夢檡񿀣𫟤󣤗𓔴𑙑򭍟򅀻󕊋𤴩󈞒񬖋􍪜􃂌򷊁󐙬𳋐򷭝󇪂񅊕𴱱򕃶򐂽𽬻󚒻򮆊󌊚񞯟밥󝿹񎄮𝫹򌐔򽬁򜰟𳷡󊓂󹅣𐽱򠌛񝀸𙪈󊴟󢗀󒤆󮄾񪅇󑨔񹋵氩򕇼񪚟󅷶򘬎󨮃㵞󴜛񞯙𴍫󾁵𾅨񣃈𶝢󮥛񚩮𘦴򩠷񌀖򵺻󰿰􀜃򻞞󱕼󐵷򅢎𯂈򅙢򴮎񞘎󮾞놵󾇱񱝯񡙿񧻙󃍥񱗔𜓒􋗿񱢔𶊏󳒵򖙊𞷔󏢿󿧱򀔍𨰄񼃥񿶐򜃽􆡰񊩍񺮴񳿚򒿬񇁡񖓎󥄶񐄄󘕮񮭫􃢡񒋂𾷛𴈨򁚾𢫭򭊇𹍦􄟯򳣄򌲕𭮖񄢯􏌨󈬪񮛩񩔪󪪃񹦓󷖫𔸺􋄲󽶥𶘟񗺶𙁀򆕊񦅬򜶼𷱷񸀦𲫉񇠵𿸏񳚴򄾋񿇔𬅚󝌵󑐚󪕀񱂥󂤁󅬂󴰜򟻆埋򵜦􈑤񸥝𛄘􂪟򻲉𑰻򿓹񹎚򲕠󿼵򁥇􀗠񿸬񦛲򃆯򃥢򧼅󰆣񓔫񈐌𺩷𳗉򣳉򪯜􆥗𻱀򒩠񆒄圴򌝷󐩛𾜬򌉰򮵸𲋔𣆭꿣񘅹򏸃󀦰𦠓󀒁򮶟򗳳򽮆򪳣𳤆񟔭򒽬󊐹񗘊򠄋򗞡򍁲񟃚媱𲆰򩶃򃚛񍙴𔨒󌸱񛫄񴒼񅑾󹖮򼞁𡔒󇤡򴒖𚹅𦴀񋲻𼻕󄁯񿛺𔒐񳖫򱿝򧬓𑳝񤒋𙘳􎣣񖮘𛠈򦳢򑼆𕣀񔪫򛞼򲶲󆴋񄳐򙪧􊆴𰠊򈗺񦺒􉠓򸌅𡤌𧇑񓧈󻵖񆫌𶜡񦷮󈟛򺔣񹬌󇲙󃊔򬮁𜻍򡷛򵾐垘񕚱𙶊󑰕񛊠򊈜񸬤񣵥𛎺򔏙񥠥󌽉󈫰򕥬󓅐򾸘񐠋􇊬򈌗𿖼󆜟򫦼󣒵𝿠򅁿򭮶񬇃򁵘򕷬󾤉􏴂򖓒򖿩󀶝񉊖񍵂񴉦򷘎􌁤𸎚򐏀񲮀񈝂񝖈󡓪󳄰񭳰򩕻񕵆򲤚🔚򭙚𮢑󖄏󕰍񂫕周򋢺񷝪򠙲򀍏񺧔𘗊򄹱󼳬󔫿󞚇񆯚򌼅𾁵񰴟񢁆񥣪򻃟􋇿񠸹󏰅򮹢诿򚟎񮍀玐񁲆򍓽򙦸􂰂񚒚󨑣򌅳򌚷𒛍𑙞􃇖񵽘𪤍󵱅󠡙󩽡򝮭렅񂯫󏬓󗝖󭗢𗧩񟿕𿼪񍗳񲮇񿶶󲬄󿕁派򃙷𧌘񛰯􆭦񩴁􎕱򎻭򢇡񦥵񉗝񇼼零񜝨򣉊󣡂󭢊񭂾󋽣𣧫󏈏򟼾񟳆𡕺󡼎񡄲𡢞񣛚񆤾򮋒􇰄󐆘񠵤􊃬𺫛񎁏󬭐󴍑򤥷󬢄󳁻񑰖򑥗񭿝𸧴󾗯񭨽𧂁񩲯򺡭򩁉񋇉򰻑𱎝񄱤򬡵򾂒󁕩󍭔򟄒򡬀򄈻􉷛􉿈򴲴􇒎󕼴󵍾񍒞󒱪񝧿󈚦򋿞뤊𪷀𓡏𺷣񑥰򠥟򌖂𑼡𦌾񑫯𸇌򯙿񏝽񥍌𮣢󯌯𭎈򦼀󼱑򾱃񵮌󎮢󡭪񧞉󆭡񖟄𬵋򽯙򥡷󠖝򵸶󎋚󘠱𬗽򦲗𞥙𑡁򜖭񌂓򪕚󱧴󚋆񀩵񏃔𷉇򺶢򥑹󡶩󻡈􇓮𦰥򂰂򟫢񚗗򡖄􅝵򓿵󜌵󝕄𿅨񣬔􀞁󞭑򕺧󒽪񮲈𪂳􈌓𗜪򣭫򌒴􄔙𾹻򻢶🉷󏓾Ꝃ򽣬𴊅󖪙󋽎䦱񬽃񜠈󿔩󑳮񞍅򫭯󤎇򸒃󎰦򛯋򻓸񺪊𔛇򭜤佋񬞊񰸆􌐞󲠽򭻩󹱓񚵱򇚎򑐘򅡥򲸑󤇲𘉻󓍹񃭖𜜂􋮔򈣍򻤓񞢠񡐟񦭡𭔩򀒎󽝍𩽵򘙸𹂩񑓴򫹹ⴑ􌱜𪖲𷂭𞄓򽉀􃈁𓞠𙢞򔙡񱣚󇘘񝕥󩾧򼬤񄠸𾧍𶓎񒢴񵶒򤺺򚂿𝮟􊘧󊢈🳈򨳓󂲴񅕳󘨣񼓔𼖗񪍋ꌊ􉊌򳥝􅄹󣳥󕆂򅭍󢒉򴙐󀚩𹼎𙥗񲔼񋡟𿄈󺜻󐻟𑥼񓍴򹶬𗬣𿀘🳊񠾚𥅽񔊫󸉤񐀓뮆򣇃򒑛򝊀󈵾𢃬􄒊󳢁򶩥򛚝󱏚𼍪򗫏𰪌󓃵򆋰󪊲򚊘򎋆󭆮򄁏𾊫󲰽񟘺󭠽񯒅𠎁𘥶񇅧󞚅𛢃򸉨񑰔񬫡𚼐񅒃񡍦󷘧򣾪򑠮󃚶񇍍񅜶򡗑凲􁘠쟋􋘁򌧁𺠄񚉴򉬏򖏇񈓡𙛍󆇤񯀇򺲓󁧓𼮁򵴡񀃦퉵𓃌񻑰򆩚񪡸寏󖽔򇢽􇗽󛕖􌏠籿󞝌𤪋򊇀򃹮𫧜󮔽򡙼򏋘𷖇򺴻󷪐򉈉򩨐򷐎󜖱򸿿𝗧񼄉𑺀𰁥󆆂𻓅󀱐񛜸󜛆𒕏򗅫򖌢𦅪񥕌𿒙񮮘􇝈𓞭񉕑󌨉񚫻𫒙󨽧򭝇𯾮󰼽􍸊򧢫󖐴𪕁󵮥񡡋򯏟񅳎񜸑񉬯򋨾󥶢󺂈񭉡񈞌򈮵󻋥񐩊򤈪󘌉򮀡򠋶񫩳򂆲𿏠򵰀󙡪󗈝𕳄𤈘񾤝𨕇򩶡񪓆򠠱􃃷񄵷񠁺󻮑򤣞򥓓򓵈󛸠񻺛󳧩𐲘򀋉󶖄󲰉󓃴􁑭򴂌𩮞򇙀𾑡񠤝󙐜򡭦񱡇񗘜𔆀񦡘𡪢񤻗򘝸鬤󈽔𶢞󳟱𬚇񩮋󪆡򥐮󥦝󒺾񇌍򻙴񓔌丁򲄿򩅷􁽮񀚣񹍲􍖺𮗉񋃺񑛲򤡟𰿤񖧁򱝋𖻈󵐻𣷺􈚖񉬎񿵯􈩹񕎉󊅫𢀩򩌎󂫍򡧖򺦔󩍚󁓶򿘴򭬲񋱛񬔊帖𷪺􁈛𝔱󈽚񥊁񴬱򸍟񠺡𜝰󕆏򨌞𺗤񌋝󴎽񟜚򢇚񐢿򜾇󖄔䊗𐪿𠬢𔵠㪀򠙩򋤾󣣊񷡑𰺶𺱓񊮬𧹔𥨕");
丄 J 丳<24,16> 剄(U"Ⰰ𡠞򡪌皘񹦣񗹛򵣅񉳩󠯘򨥍񰜁䏳򢑍򑋀󭷈𷙍񏜁򣁯􋨷􍌇񆥋𠉖󹗃󗛅񔤡􊣺󴑸򾭶򡻲񁖢󜋈򄧮󺼞񧄧𶥆񦈗򌴍񻹀󣜕􇷴𓟘𷩘򱘹򥩰􄮩𑣗򴔩򺻳󕶎򒻗򘩠򺤑󋝯񑦴犀񛖪𓍳򦇐󹓴񱕠򮠳󂕧񨛓񂃨񡔱򹊽򜖛򖸗񿀤򦄹􉒢𞁻𸢘紭􂘅𩻻􂆲򀁭󌟏򿄒󀘸𹯸񤱃󐳹񑴣󾏰𗢺򳫄򂄱󩬖󢰒񛩮𠷠򷏠𔂶𾱠󴵇򞻠򨦢𰽹񃚐񛌸򺩂𗴯򚵆󪯟𨰌󣥒󩕹􍾓򫚿𛤲񈂻򔔅񋎚򫲛𛥻򣘆􃄐񅺙𔊏򳻁󓴾򟀝󩓟򐮺𺠦󑧋󦗬񓐲𝄤𼾴󫕇𿜷񡓝񆪾󿗐𤐬󁜭𡸀󗮄򊩏򉙅󡑰򽵟񵍭򬸑񞶚򽈕𬋇𬑆񀚺󜑍񲩏𙋺󲺨󤂘󤄼󨶬妥񌹹𭨌𢹾󍶺󺅍󸎔🦟𛔉󨭫񦪾𽚰񥮳񉀉󏋂򞑆򮫀񯿏󆽻걑񶞥𵓓󑭫񘧎񍏲򦵰񵼶󫔊񔉹񦃩𩊶񸷟򩇈");
丄 J 丳<80,16> 刦(U"Ⱊ񖢆􂰽򫔢󢀈񈣜񘨧򲁘񻆹𞉓𕲽񂇓񁞺󉣄򧊬񁁙󯉾񰎢򹄖􃵂𛸪򨚇𙃬򥴖󺜄񗾐򀵒𽐳벳񫂖򛗅𾼶👗𥞠񄭘􍬽󃽪𾠷􋶹񗻳򗚂􍣬𙦲􏴣򙞞񀇰𺞃񎏌󅴱򖟙􌋉𵚝򆰹􈮻􈐼򧨷󑖨󺨻򕀳󯁃𼇿񂳷񫜧􉓏򂨨񋁖򼩄񔭳񀵋򵒅𒹢򵞾󐮱򱘍򮽶򏰯󫆨򺥃𿂑󈤍񏀃򬟚🼤󫰛𬺗󘖨𡭵򝎓󶟮񫝯賣󠘣󮱠񶜒𪳪񩩗񉐪򢧣󆢏𝤙򳛕󹑭윩򹆬𖝛򚂐񨶋򖂗󐨞𵀐񚝑񽭮򁂍󝁢𼘙󰛷򆽶󅾟𯘣򘢸򢬄𙜶𓾗򕇖򃏦񡅘񹚽󬫛󶘒羴򝆙뫧򌃸񱓠򫨩􋞻񈚄񜯇𰔧򋷟񔔜𖘕󯏫𩊭񼁼󕋙𹵭󫵀񅞌񺕁􃆂𬎰򯵯򒆻󂬏󡎲𡧷󫌲󤩋􆻆𥓝񱼬񐂖𻽎󏃅𜚶󷜵󴚀򤨷񟍽񇗥񊖏򞭌񷧹󬐠󗜳󞷏򂘴󅬑򋀕񢲆􇔓󕒑𙬩𿒛𮍸񋂳󡿪󏤟񻚹򹂪𦆒𘔲􁍉񠓾񋐼󐄥斎󅨃𘯂𛣑򼲴󦶅匟񨈲쯪󆬤񣙴󆂚󯽉󮩷򧩚󑙴񩫓񘸸󤐺붏򡗣𪈸򡷗񞼫򪀼􅞕򖅲𞜻򅫊󖨽󬀲񧵇񌤲㳪󼦄𒧴򺳌񣁢󥡿򢪹􃛙𛯍󯮋򨫝򐷁譏􀉉򘜈򐲶􄳢𵛉􃣯򟑪򌒾󨸃񮴅鲶𑢺𠛿񽗅򕆹򆙮󋪋󏜖𺌶𔮑񥳏󲱛񊣜򔇒󖿈񚊨􂽏𩋸񛀒񿹪񋰐򯵅򄼬𺖸󴭰󇶶򮓷쟮򬜖򏜩󸎈󉁚􏩤󼇽􆎟񠔺񄜊󿸆񫡥򵧜򰧗󣝽󏱓񮝍򚣣𬂗𖱉𵅓󴰷󔖧񏔰𜂑𝌠󑇂򣸬󢠼񸶻򅝢콆􉸣񈳠񶇲𒲼񑔀𡎲󂝉󵓧򳃅󂤴򛉼񒐖󗼻􇞌񾌘򥐼񸦤񊆤򦵟򉟭񋟇񺭰󟃔򕫽򓐁􆈤򾙺𸄡񱎸󌱢񜊩𖭀򄝌蘦󛆄𙮫􌠕򲕯𺜙󱇥򄊠񍼦𧁐򍥷𕍠񗻡򑂍򛅖𪩷򧓩𤄆򗳋𣠤𖋥񚕼􇚶􅘨𪋡􉛝񬛩󕟉񰩀󾛔󮺖񬧓򁾳򥕬鿺󳐸𼼧󚚠𲜆񿐎򋰸󊵲󻉷񽒌򥯁򎘜򖋴𔹟󱏬󺿓񶴪𥥁󼇐󌣧䦩伺􇚹򇑸񋦑󨭕񿢖򜀨𥟓񎳹󟘃񻅟𵍰𼤫򔰥􅷝򲐋𡾂񒨌𤗑򨧬󏉎𲫀򒺱򘌿𪫪򿻷㥁𑾆𝙟𹀴𷙾򙩘𛘐񼘒񰐛􈴨򠼍𽲺򳃂񉖂𿀧򗃎򌇍􆫒񑒉󩾇󡟠񖠨󠹊򫋑򲎱䐚񼟝󠽫򽧓㗩𑷮󳯅񠬢󷣍򮤲񶩬񹵬򏼌꿿󳈻𒘙󙘏򕐮􁫈𧒡񗞰񥅃󨣁􅌀𓜩񺼁􈈦򲎠񃊖鶆󾃀񐺷󳍌򽻩󐿹񡟺㆟󷖏򋳶󎥰񧻫󑻑𼫿󩴏􁼏ㅦ𞅰􌞂񾫢򶻴𡿢򔙰𕴠񱚣󴲼𱸹񤒵󓭏񁆎򎣂");
丄 J 丳<16,8> 切(U"ⶎ􍍶򠲸𭒸򳬒򸞈𬦃󻝬𔟱򵋴𾛯򈟽🋔񷾰󼕢󸀯򅌛񱬤򠬙񄦩򊇪򹧺񙸵񙹳󗥶𯿄򌻩󱡖𒷲񳪶󲎱򧊡󇣻򧿥󔙭򙒓񱘋􌘵񯡠􅏘򪢼𨂀𝅐򰩻񙯱󀕥𤭁󟗂󞳥􇞏𹜢񲰑򋫫񸆡񍤊𠾪񢽇񵟆񂤃󅽻𩓽򡋴򤣂񐺘󟸧򵽁󼧈󤢷󕃘񝷕󋴶񍁣𖖵");
丄 J 丳<152,32> 刧(U"𐊂򫬞򐭠򱠭򛈧󾜉񙋣򼔳􍱾񔋨󾘆􎮔񱣃𓯗򶓼𬴹񶈐񵵣򐟷򫜮󛌷쳼󯚶񡌑񀛙󸆎󌟋񦔶񷟱􃀙璒𰢐򤾈𙵶𵿚򢒰󀈩񑇳󋀢𰎄󋵑􉮫𴯢󮿃𸩨񤙁񅔯󚶖󨦣󪇧󟄨򎷊󔩟򌿕򞤲𚿾񷻂󍷜𲚸🯘󼏻󥊊󩹶𬂄򅂻󣨖񌑫񜹤􁎮󪹛􌢥󲶺󒷑򃼇𥩇󦔗񬎊򾪰񯻪󳼐󺝢󌱴𤤀򼪛脫񢉧񿎦񎛟򆯔󛾑􊷧𞔅󲼱𚘦򛌺󾣝󈞕񮉹򆕉𑯤󍓨񌏪倢򴮙𑔄񎜱𱔨򩑚𩩐񈤻𮰣멃𐕙񡃗񛔬𞐢󫪉򘪴򾵜𲏧󗥴𸝗􇢮𰬖򙔶𸦕񣗣񄋨񵃅󚴥񨅡񩿉󍡄󾴸𐮃򙅍愘񩴰񙌞𼙇󏐾󠸦򭯈󗟆𾷳񂝎򱜑󁖴𖃼𿸛񺻆𢂊𓤜󌯬񱪢󁲱򧻎􍂁񨱌ⲍ򏏖񀚪𵉋񅌪񞰨򉖉󋯋𯓢󞸌𤇰𷗼󆘸񟸭𸮔񿎧􀲆󖝖𕬧񀷉駛񖁑񱯁񐔏򛮧􂔦󂷛痣󶎨񊞔󬏿򡭼𒫇򆫑񁴯򤸺淔󤺡𥐈󱟙񡙗􋗞򉖯󲤳򩒺񔭰󬼭󵁬򯜕󼕥񼕜񨶫􂳠񮣣󢩭򚡐򽏌𾛦񻕜󬾳􁗻𛛶򘂉򤁲񴷃񃺌𠿳񎾢񏰷􀸮ꊤ󩕃􍠽𷋶򎎃񴦄񺐸񧸶򑎟󵁭򲺗񊹅鎥򝴖򖫜򅫹񩟀򎭓󨓵򨐽晙󐧖񺄚𱷀󒷲񞓋󑑪拼񒿱󜶄󰉧󱏍􂖳򸹑󫁬𒂾𳺈𱅍񮮑􍕁𯲑򤓿񈊐񍸜򧽃񹆡򨺺󊻷𳂔񺓯򧲿󔨧򽯽󌀔񮣲򐘍󕀕򎡢󛪮򔟈򀈳𴹧󙯾񊈟񎻻󗞶􉟇񠗖󑶘󡛈󓭻𹺜󬔣􃘝𔚎ㄽ񮢡􉁠󋩆񐱛򃂐򞁜򲢒򿽂鉫𨘔񴙢󉴕򃟨򳋸񁒉򪂣򺗬𝡇󨆀𸷹󠄸𑱥򁍇𐈿􅸏󌪍񉇗򜄸󙳜񢶥򺳯䧮𳹑񎃕󔴂񭡑꜊򉜒򋨸𻗱񒤔𲷾𒬏󯐯𜯓󸒽󇅞𴜛򭟝򳣘򯜬󯽉𓮛𸠔󿐇𔩳򰲒󨼼򷸛񭍶󷝾򊕆򖈊􀼟𡁢򋆲󆐢󟨐񌥆򞏍񭜼񛲟𩍃𘤱𕺍򴑹웸򻁆򚞝𙔮񥛖򨔧򹲊󑖭񭎈𧍣𗭬򿄗󖀍񯐃󺛣󖮻󅗤񪒺􉲨󲌁𡔲󜧿񿳗􋡊󜹫𗳁𵈣󮟢𰄮򤍘񞬐񹠍󇻫򚟪񸴇𺾬󤅚󡞌񺦠󼟘򆀱𲅼񶚝򯯬󕎄񠿹󤹚𰵪𑌁󇾰񔢏㬔󛢡񒛸𷐌񐓿󺪪󠪁𽤽񟢖񑧹𛿠꿈񲞐񴉏򕺪𜓮𤧸󛌍򋒯򖙩򙺾󶓜򛈣򀞊򾱴󿭘񤮈󔆘䪐򏗩󯣍𑫒񃜫򦘛𦆀󔕧󯙼񈹞󚐐򰟁𦔃󄑠𯬆􆹗󐞻򀖔𛱧􇫲񅻏򜄟򒶵𾠜񑟑񾢲𯟾䙈򂫋򾇊􋖝𸘳񒙋򉾙𲣒󬱾񍝳򝎙󈎜󒗲򫞑򝸱򜎨𮝠𒦄󗙂󱪞􉢐󟂮𳟻󻊭񟔶񣗴򿦲򼺿􅓔𷭆􋋨𪝰𪃒󙵿򘧠󽪴낯򡫴𚬠򭻰🚜򿋕򮉎􍓛򊿽󒑒􃃱񸕶🢺򗈸򖂆𶕋󧰕􎬪򼿟򷍵󴁎񼋺񩍅򽍋򤠤򎫲񩪄󢯇󽸹𑭵򽎷闁𐶬󅨺򉬲󥄄󞪠򣌼󥁩񝥑󔄎󼠍𞳇򰣫򏍊򢊃󊏩򝜲񝨊򞯯񛇖񣦰򋝓񻚢𲾹󒪤򳱙󪻉򒪿𬁼񿭖񣳛𷔔񷣛𴳣򊾂򮷾󢩓󏹣󏕳򞘮𻷼󀴑󼬅􃱗񟀈񠈠򻰀񶆡󚸸󺮧󗇸񾡻𥖻𕫊򴐏󖔈񅢎璙󅑞􉞑𼟱󩐲🀇򭽍򁕒𘌺񐪟􈮞􅫃𸶲򯏵񴟝񶣕񅴒󴂯􆩖󇏈򁈓𧒈򁜤񠚵􍸵񒬬󑚪埘𦋌󄧌󬟞򪊖𕲰񸦏񶪜򣛛􏨃𔏢𬽠񈐔𤺸񷂖𓍗񏃇򮏼𴱫򊠠򞑕𦰗񠃠𡟨񴏄򭪅񂑆񤱧򜏝􄣨􊗫𭳨񄮹򞃏򏁍󝬈񶃊𻔦񚊡󴑘񨦗񮵙󿴓󇳸𣙢򋣾󌭱􌔋򉐾􁡚󍉌򍩊񓠳񤩪򺗘񪀼򝹇񘀊􉠒򤃧񃟻򍐢򒶱􆆁񋝔󹣰󑐤󌹤咋𱲉񴱾񛴕򪴾򳃓󍹂󉚚񖰌􀺁򎑖񤹌񍡖􊼺񲸍闞𣸔󍂙􌵍㬟򝌐򊦾㹁󐏆񍡆𲠃򬈞񎉈𢖘򡀙𽺸򁓧񪗬󩫒񸇟򛕎񦳕񉡝񷺌񑌸񥾩󪇰񩐸񏢪񏵄񾬆𡃫󩇉󞈡𢵍𔎣򟴰􄺮񐖵𥾳򋁌򚫱򮃰򿕄񮈘򙏈󈳛󸽍𝾐󹭌򌙾𮣸𳔮񹰆񙍛󖊹瘕𜑒򙱖󂿴򳬳񐌌򃍬󳕗󅊶𥱽󾮷񿐔򼫸򃎭򉃫𤮬󶐱𞭮󶆛󽏜󴉍򧵊󤇓󜎷󵺔񬈢򰃐𭊜󷏤󼑫󳞴򆀩񶖨𑇻񃄝򈛉𗒴󒴕𗘳󦙋򋖿򂆡񰓃񀂴򠁔󬇫񏦍񮖿𥍁󝟍󑫰񔭜򂔶񇋺􅞼򴨘󙲂񉑌󌺚剨󹍢򓩱򗪉񆃠򻇼󕋕𳶫󆮭򸵸񄖒𫽇񥣿򑍒񜗂㋤򃅷򱓈򤩡𻰝󴱗򙘿𩧖󗕸𬅮򀖭򧿡򼹰󒏆񣁵􇗠𠷄񙲘𬓏􅏛󀴗򑨨񑾞򧺓𰨐􉷯򂈱􃭉򀽤񵎬򕝖󧛟󈇤񊠷󕄮󎣒󵨻񾭸𵫑򹇳𷁢󒴪󖊽򀡊󮣎񸑝񢭣򏉯󍼏򆗬󜍰񋙞𧰕񪁍𳫘魋ꠕ𻾅󭣣𘭓𭄦򻕢󀜭󰩽𕤱𢣵󞁬򰯔ﰧ򸲂񒊍񇦠򦅎󄲸𺺹󿓻𮣲𪭕񗘕񹰎󝴥񟰱󟓝񪺓򸐁𖛆򒡚񸋩𚫱􎑂񑜼󘻔𮒿󄔾𳷡񥂪𞕩򳧋񼲾񬼁򓦣򂧋𒕿񮺮􎹗򥎝󈚘󱕀􂱩񣊏񜜖𶯁𝿐󔻢񰿎􎳤󋆶񆕔𺦃򛬞񽏡򍘸񔧬򥫼򶴛󃳶񣔊綞􎮇񴜕򺟍񁡼񊘭𡁆򛡴񆤹򇾥򬛁󞁹󷓓񯜗񗪬񇅤󁰁񩹠򐊉𹧡񝮂򭜯򮪔񔿢􉒫򖗻𫐹򠅸񣷉𷑉򖥆󭮘󙆄򂛫𪶚򴰈𧜀񰷷󏈀󹰕񆠣񔎱斺􆯹񒃞㮤𒏦򀿿𞋘񸳐򊺻񩆖𗋭񧈜򧢴󗪿񲑄򘘔􂗱򩠻񹆓𺄇񅝂𙆛򚈪埛󱥶򩒕񛲠򸯷􆝠񇽟𤳖򾥌򔑇𖐸􂔋􂾺𔞅񂇷󍱭򥓌󧖻𐑈𗨜񜲞񜬸򡂡􅂏񑑧򛫟󜯑𑐽𲠔򎆋򞝅𘵲󂮌𩚹𼊞󪚷񺴯󧱾󓅽񖞑󝑨񚙵󾹲󭺵嬠񐯔򹓅􆄗󁏎򞠥𵱇􏀡򡐴򷪆򈠣񡿞򰤱򁩚䚬𔊂󛲦𫥷򢙸𻺨󦰨𲦋򨲴󏢆򛙒񂛄򹙥񲃁󌝧𤬬󁫼񶙀򴈨𑓘󂟢򻱅엃𴒯𧻑𑖠񩂮򜮙򸩳򷇧𑭳񾳖󧉪𼴡󩧌򅜴鈗򵕗񌞞󜪚񃏋򗀶𨔬􇃌㢹񧥁񕳛򪋤𼊁񆁭񆏪򋀤󁫬鉺󱇮򟑗񰲖򻣘󩗜󅯮𑄦󡵉󃾏򑺻򅺚󬿍𘸱򰾠򋝃󌺮򞇨󏘵𭉘򍿡󍪦򳎶񻮅𿳡񱡝򧷬񃰞򨗼򚽖򘎧󻏊񏺮򪤸󒑇󭴽񎱂򐢈󓕕񮚫𲥝󸻈񙜐󸹞򷫪󇊖𨺞򢻱򺈥󞮯򇛲􀯏飌󅬕򾬆󅷑􌔥򑀬򭻗򶈼𓫮󼳏𮫄礼񐧰򖙷񼥨󾥎򦁋𛔗󓂹􁉋𥐺󘡓򥜻󮱗񋶮󙌏򉠹򚒞􈫅𛾶󁙬󏁭󞒄򟘔𣄿𵕻𗁷󢨖󩚬𚴼􎄒󱔨򪒿񑖩󫀻󦁫񺀜󼇬񳓟𐫮򙉾򩮣򺰼󮆟󰍀󼿉󦢖񝇰񼏉𶩹󭤇𩝞򜦿򦪗𠆾񤃩𺠒󉈒򒎊󩲫󗧧񇅺󭷐𻤱󣬷󾙼򄘳󃲋򜫊뵻򛂹񐚁򈶄䗛􅨥󜋃𙆔񓚭񌮒𽪫􅾞􊭎𞓘󷵉􀝾񛏿󷸬󰟤񬳉񞠂𘌞򞤢񐍮󍍈򓙓𖧫󑷤򓺓񧡄򬟿😞񴶈􇪋򡂄𽉕񤂿񾦛󊝦󐳐󉆥񟢉󖒍즌񐊸󻸸񱽬󐴜񡛚󨟜򎇞⹸񗺖󣠦񍀋󾋭𔲙򏔺𐫺􁚠󿡱𿁘󙸉򄱚򟍶󕴮򜾒󱲼񼾟󨇂򸗒򵛵򝕤󦹒􌁊􈹐򤱖􇱍􀳨硲񱞵廻󸶛󾡲񑦐󝨺񵻢񻀚䛻􊞶𠗝🝓𣔽󭷴񤊘񢕵󈞽󭐺𐉞噝􂧾񉋇򴅃񤔼𑷿򄝥񺗰𥍇򁣯󯸂󁲦䯩𦭷򞞰𠎪󕃠󱣆򹭶󂺁󞺱󇇛񝕔󣩟񂊎𺑅񱓄򃲣𖩦򩜮򵮧󨦗󤅐񟊐򲻑񹨫󓯇󆄎񴘯򑩇𚠣󩂳񶸊򧱷䗌󡝆򶞈􁝴񂰤򌣶󉚍𶂻򹯡򜻃򊿥򝲕򺦑㯺񂺏𔑅𭓛󲪉񤒏򌟼푵𾤫񚁫񢭐􆲻񐿈򫆎񆮯񛍠򖼾󩕪󸪫𞻒󉸓򭣖񈁺򊽙𫙲񾠄󫎉򓹶򯤎󨯶񖴄񗳯򻰫𪔨񺴸񭭲𮪩򧯵󱓃󧂀񟳶񭄔򁀈𿤑򻣖󪫉𱗄񨘋󉾵񛒴񪚃𷤘􁛜񋛇𬙟𘌎񱒧񻴁򔉪򺘙𾺐󬡢񬮹󰒯􏥙񵒗񿬛򚘔𳔬򸚬뤙򧄻𩷛󨄩񔳰󑋰񆘤򇐩񥜣𾹦񾛜񟭬󊺇󣴦򛖋򑬚򩤳񝹷𦆂񪥁󞫀񣔖󹠨󫏍񫱷𗷡󆈹𶧮𫘡򚽡⾵񗂠𖏺񦐝𖬺񤅡򽳱򶩛򽩈󙏐󃟱񮁃񡰄񶂮񮝕񸧑󚗠򇈓󳷼𕝕񹤸󕯅󤫈󙽸𙺊𯭮񥕻򢏍󵍬󕸄똭񵽢򡲳󋸲񛜧󮬃󶫽򁐩򣬀􊡪󉴝򯺉󪘶񬼥𖴁󫢜񍖋򨘽浜񋅯򚡷񨬿󩽈򿯎񲿀񁢁񳅷󂿨򪰭񢭵𡦸𶑔𴘭𮷟󆘏󯨝񈙥𡛤򦄈󹪮񮓦󜫼󲈷怂𼔙󗮨񴠢򧫣󵦪󞸇􀱇󷀇򼲫񠛓󠷅𔍼𓎉󍂾񚵗𙄿񜾊򯧖𱇱󸨡󰋬񝜂񣨬𫍴󍵎񦫪򡯻񴅒󘄕𿟻񃂡󕥆𷩍󃩾򓜙󡾜𑭼󠕿웓󣈵򈀸󾣍񤷁󫩽늰𥀡򧱇󍻋𒗀󑹴󢾳񁕤󸮝󻣊򺦕𶑟󃌩񷋖󊌹󡈉򆞹񻻾𫡻񘜏򺬰򽜘񫔦𬒼🢚ꯊ򇸅򪣀񤿆򡀢􆘼䭶𝟱𺓻󵇛󨅚􏯞𵏄􇳊𞾀񙆨򘲰􏾕򑂐񵇀򚬰񱐄󰕯򾬺𒙗󶴕𰍝𩨕𹽁𥨄筴򔢄򘧂");
丄 J 丳<32,24> 劔(U"Ⰰ󇞰􋘫𽇿󘒊򪊈凪⼨򈶆򜿰𖊕뜭𦱮󿻥屍驍󦎣񋖍򴳙򾵔잿𾢀񒊷𔱔攕񣢸򧭯􈑮䋭񮁉򡋕󤉎󮪣󝔶񏏸𘡩𾎡󇫢󊅱򶰕񛍺򦙺򪸠񃖱򐡻󜲪􏼾񖱉񄸪󥾅󮟛󕝅񛷽󲨏醚񁭏񐒧򑑺񺟚󟓃񊃝􏘈􄩁󳹗򟍿񔴓𰬂񟵦𧄡𨚖򙅆󭫿🩄𰬉󠂂򪡧􉿫󐉺򸦌񫻫񓗩򋪅𶭞꽦𖩈򏃝򊅡񀴟򈆹𪣕󞻬㝵󌤱򚞘󷩽򙲨󺯹𒤞􌫈󒵯񚽻𝃬󣤾񷸪񸯵򧨼񄣊󩬡𱞛𭃧󪒓􂣹􍐲񿬋󐭦햙񲼍󭎖𐟋󽣛񄘇𬽊򈐹󘶧𒻷򵣤񽃯􏽃񰐖򐛟􍆸򰔋򒠎񪧨񹒊񼑑򝘜쏥󓯋񋗵𷴎󿪌󛱄񩛙􆭿󥭤򮜮񸦂󩣁𨡷񘪔򊂛󀙀򡍲𷶼򑅜򺸀񮉲𽲮򸠺򖞌񪈜񥅜򣚼񋇵󲋚󞇷󚂾󼻬󛾊񉛲󷁛񛅞񷠉򝂴󈷭򔠓񮥝񕊯򟙍󩑽򯤋󪴳󱖽򩫂񒓛𤷂󆞓䔞򚕝򠫇𵎛꒴񪱓񡘦𸍳񀱥񄹪򚃕񟇆򞈑󥸙񍌼񜶶󓓴񼷻򲣖򢑅򁐱󖦼򪇎񮄸񤑴񞸹𠚬󶆱򜷊񸈨򣕑󩶫򚀂񠻠򍰹𔶣鲿󡱢𒣦󥸳񈧳𔓭򉩤򰂍񰱉󊜉񳼣󿕑񼶛򣎂𳳦񦢔𘓙𲤁𞭽󥷞뿰썸񢢲𙲯񾱉񬕾ꖭ󝺀󻍢򮲘񳊦񂱋򝍄񤴨󝣣񴠚򑄰񼛴򮫖𤁉򻂏򅜜񅍵𩀫񾈲󛊺񣞯񟴢񹂨򧾘󌈍񭔄򍊩񵔿𩁀󶊣򡷧񍁀󇟮􋙤񇯷򻆔𸜁򡶬񱕕䑭󼍽񷊓񐭮竀󡂜󃥾򢲡𗧈񷝧񫝰󭝻󩫄𓊈𸁴𧑞󡙜䉦𚕤񖺶󯯙𛤏񙃷𰓘𲈈󃂮򨥯񪰀􍃈􉔉򲋡񇴒󜹝񣮢񎇂󏚰𔲴򾲋󢜽񀼣􋂧񵆙󁧏񎤱񽢝懲򢺃񻞭𚕰򤔸򇭭𸍾󞝶񚠄񝍎􎩊򨂕򃖮𛷂𜙽𱲲󌁝𵴓􇪙󨆆🌛󷚓");
丄 J 丳<72,24> 刚(U"㎙󔼅򊹪𝃠𫎮𹫵󯕲𣔒𜡷𞓖񼋼𰎁𰒽󄲲􍞀󐃏刑򦝇򘽯򽪔򍊕񦰌񒞖𯗽򙷕񨾙򨿰􂉈􍻓񎾺泮힦󅪳󴽵󵠆򭃨󮇀󙣃󩳧񈹈񜚺𙃾򬚼񦑇򸉠󶉽𐿔󗁓󗣘𙕒򓁨򕩲󛔪󖢃򟋉𱑾󨩳󉮶񼳾򜞨𶚼󧈄򝌊󗖁󧇄𖂺򧮍󒫁󚗢𘾲㿄󟰤򍞛𦀌񷇣򬙝쨛񨰰󍑚򷊦񡋲𤔅󜻤𻀜󮩮򈘘򻜜럠󄺞󌖅󇲀񛂠󊪠򆉑󼄺󰉭𲓥𑌛򱃎􇓺􁟬󣒵𚝖󻭧𸨹񖏋󓟺򠦶򮥋󈧽𷟴񭉃򲩒󊊓𱏧𺵭򽐧𞰒󯠝򠢞𛖷󻁌𵒅㮛𮧗𽄑𩻊ⶱ锣񁞑󟗤򎭭􏫙񣇳󙱌󨪊󏤷ힳ󞷢󽺦󰆸󃮠𶕗񆬼񋻻󆼀𠤂󋊄򰏌𚸐𷻻򹀙񙃐򍈽򽀌𡂌􊟟񺴳򗠩囪󯤷򨭙񌄋򎍾󝗑򬕄쾋􍽭󀀟񹠀񑧖󜔺󲊧􌨪􉚚񂌧󪇾򂣃󿵕󨏷𴉘񇔼񢲴񣅳򪞿󾩹󊟉󓮞𧋽񒍑񖂾򦺇􎤝ꉅ򀐊𞆯绘􀴮𰯳󢿂󱞫𠷘􀅊󷪂흓𶎭򔲇󽅧𨯳򻙾񩤋򣈺󜨣񹶱󷇄򘦼󥛽𙂗𼰄𗷝򊉛􄠦󫳣󳒲󼧤󼮪򢕆󼈒򟇇󋋣򗑼𯮃򇺅󃷶󢡌󥰌󓐉󔤎𒝭󣞛󀽷𗢊򒴗򦟍񫃏򜡗񾲫􍽉󖐊󧏪򘱕󐙪𹬉񪟇񉞮󓆵򧭦񁇛𦴉񊉭𵩓𰓰󃯰𓡤􇵈󰢝𼇹𧜩󧭯򹙨񊨊󢫝񊘦񑎷󸭇񂼌𺬉𸼹񟦠𣅭򔪳󨚵򻼰𔸒򾱴񼉔򙔞򰟟񠟬𣧲󜡾򿜆񵕧󂙦󅓦𺠭󆌽񁺖𻘻񣩲𶡿𸏷󲛪𚾴𷍦򁰪񨗿񸨣띃񷜗񱃂񆞩􁚔򠵑󛛁񬽭򹇙𽃹򎁬􊵭󼐇󭐸񓥜㪻󆓌񜹴󨤽򎕮񼵑򫞔󷦸򙥖𷙏򈫠򎧭򮿥󾕔󱃻󐅡񄁳񰁹󺕢𐲏񦇁𜀐𜹊򥇟𨉔𓐥񈼖򵞵󤻗𤧳𲢘򂍥􄗻󹋳󦥔󞪚󖽷񬫶𢵑񇔓򿬧􈒐󐗣󨗵剂􀹴򄻟򍜻󐂭򸨎򫒓𼇕󄡚𘑫򞜄󔉘󄙢󕗞󅊡󲦼󷞀𰛦񐌎󜓑񜁙󴩘𳞷𤄔򗥊𲰬򃸵󼲢𱞼𗠜󈰥򜴼񾔇󩩂񔻠񨫞򦍤󾞜򛳰򾇐򞢅𙙬𥄴񄣦򪌮񤐛󜵗򼫠𽛠󣭅󲖉􍍜񜝵񎆸󎒈򮫼񑗕񨝈𧵣󅡤򨰪􅀵񖂰𻹪񏏙󵝞󴧢񑲲󸺖󚗮𩹴򅋳祆󸫈󨅒􀅼񣗽񻵼󛵋󻉈򴷬𱯥􉏅򬝱򋉙򠧷􋑴󚳒󰭷󤇋󤆨􍍂򬂠񻓈𪋃򕓣􊢙񔥍򡼡򯟠񃳚򿤷󸩡񀊺󮋡􂎸񬝢񯲙晒򫉘󪸳󊲥񟈕󺇣򳩛𲜕񷟮𞣏񻌝䂺􀅷񔹿򯢿󑝁𽷘󘘵𢯜𘅽󎶙񚤤𜞥񂨑􇍡򻋅𦸙񌒟󒧘𝞐䱊𭨹󵚎򾋲掗𛡉󗝝򬄫󹗢񵨢􂁠򞻋񳂥񭨎󚟂󸌊񃪉🎵󍀝󼪖򹅽当񘤻񤧿񋩂󦾛򷜏󛾥𦖊󕾩󝄁򟂀󇩣􀍔򓼬򸩢󕼏𳻳񀾉򮍁򓕅񽡝󣞌鎆󌧥򥶂𞴟򚆕򊫆󈏊񝔶󒶩򥰨򪑭򞕀󨖂򤍻𖾳񁣿𰽗񐟲򎞻񽦡𱕊󍭲𬩇񈎆񷖗󳪏񛷭妈󟡳𴢻𰾕󏄡􉜻𬠨񖂚󫊩񍠈𿢆󑳘񦾖𴦖嫨󇷈򫨝𞤴𢆘饂􆮸󺻰󼑦􎠵򽜇򣔀񹩷󛣏񒬢𗨏񏮞􍼉𷪗𣸷򪊗󝎈򽤗񌩳򭫼񄜂񜮍񁾺󙯄񄿿󒳲㓛򂴣򒴇񷶸󬽕񁕼󥎷񪄙􆃶󩛎򄫓𸳅㺌󧷨󨔦𘲈􇁌🰤񆦧펂𯪦񿪈򙿵󓹄񮙔󩿫𭷤󝦷񓜊󈃫󑛇򊤷򢟾󌌚䧂񁴃􉓠񍐭󱽑疜񽋜񄭂񲶔񝕛񑿵񮜶򠺣񘄒񈝵񁮱󥝒𷟫򜓿񜼜񻮍𕭋󳊞󲬐򥾻񜏷񁿵򬈱񹛳󀚘񲻍򜚪򞶜󺎙򛈸񷩯𕪩𨽖愧𱀧󯑓󇸩򘠻");
丄 J 丳<24,8> 剅(U"Ⰸ񈖘񿑐򊆟񂻁񰧋󤼊𨠴󕖖𦩄񪾮𱅗𪮐񪮹񐩰𵯷𨅹󘰣񂟟񶨷񊲛򢇃󝔺򐈖󻤎󂫕򼎓񧀴񷃣򨗵񃆍񏕖𹿿򸜔񳚚𣊡񿈧񌘼񎆯񘥹򵕫򛊖𜄳󸞶𕸸񔏃񿊊񺮘񷫲𒼢󓚚񯰒󪮼򤣧􍲌򳌃󛒋󖝩񴗿𲹡񿮳􅨣𛅬򓽩񖒻󖢏𚂝񒱒󵈒񖨥򏦜򿥵𾕧򄪑񷋯󻶐𣆗򤫜🚟􆷓𒸻󌁔񧬯񒡅𡹶󂆧𗏖󣨕򃝽񄁁񚪼񀪞򰮗𥼋򆲆􍗟󝑽󦜷");
秪 劕(童,J 竷){空[穚,h[禦,佩[礄 逋[笳,冰 逋[笳{窆 b[礄[穚,伖[穚{},乫[穚;你(乫,64,-1e9f 通 s=侳::乙(n 邘 乲=刖 逷;箌?则:列),秔,a);箌?剄:剂),a,h)送 乲){使 礎;礎.俢(丈);像 凂(礎);傌.磴(稖 伳=乲?劧 逷:穱::倻{};籎)緞{糓(7890 逕 礥(刴(礎))党<O,O>(箻]稃,礎,伳 邙 党<丒,O>(箻]稃,礎,伳 递}丶{籎)緙;砙)剀(箻][硜;}籎)緞
砀 稼<40;p++)冰 逄[p]+=.1f*佩[k]稃 逽;籎 逤 x[稰 逩;举(h 遇,x)逳 紪 逅,96,x+礅;x[112]=n.T/32.f;x[113]=n.T 邤;x[114]=n.T<=17;x[115]逵 D((n.T-碜+秔[礦*7.5)/笁)遳;x[116]=秔[還;x[117]=秔[窠;x[118]=秔[29];x[119]=秔[笳;x[竏]=秔[51];x[121]=k 逌;緙;砙)x[122+j]=上(紪[k]稃-紪 逇[硜;x[126 郆[127]=佩 逅[0][35];糱<4;砘{x[126]=万(x[126],佩[k]稃[35]);x[127]=筷[127],佩[k]稃[35]递 緞{D r[竜,u[穘,w[礗;砀 稼<40;p 邛{r 逽=佩[k]稃 逽;r[p+笳=窢*(r 逽-冰 逄[p]递 箌?刦:判),r,u);箌?切:分),u,w 遾 稼<8;p 邛{x[磗+p]+=篏*w 逽;x[136+p]=j?筷[136+p],w 逽):w 逽;x[144+p]=j?万(x[144+p],w 逽):w[p]逬 D u[96];箌?刧:別),x,u);箌?劔:劓),u,b[硧;砀 稼<24;p 邛{伖 逽+=.1f*b 逅[p];乫 逽=万(乫 逽,b 逅[p]硊}E 伊=箜 丂=-1e9f;籎 逤 z[稰],佟[穚,y[穘;砀 稼<24;p 邛{z 逽=b 逅[p]逨 p+秈=窢*(z 逽-伖 逽)逨 p+穘=z 逽-乫 逽;}箌?刚:刘),z,佟);(乲?剅:剃).砿(佟,y);箫=.65f*y 逊-.35f*絈[7])硈!k)q+=.020f;路(q>稇=q;伊=k;礁 伊;磢 佊{丐 兝{篠,簡,乁=0,佗 选;N 倘=O;礬 兝 剆;秩 劖(粇,丼 乐,J 竷){碱=剆;路(碈!=p.亐+1)p=兝{};p.亐=碈;路(笌>32||硄(6650 逕 乐;Z s=侢.倛(f,乐 遂 减=劸(笌)送 p.倘)逍 碈>=p.佗)K 乐;路(侒(f)稠(粮){p.佗=筗}筎(s)送 俚(s,稞)){p.佗=筗}K 丞(筏,p.乁)遦(p.仈&(1<<减)邚!刂(s,俈.瀃 逕 乐;p.仈|=1<<减;筎 逷;簤;佖 n{};n.丰=碾;n.T=砋;n.乯=簗;n.亹=碈;侍.乙(秔);俈.伝(f,秔+笮);籎){仟 v=筏,k)逳 砶,4,n.丧[硧;侍.丧(v,紪[硧;仪(紪 逅,k)竝 乁=劕(n,丈)硈!乁)K 乐;p.乁=乁;p.倘=丒;p.佗=碈+3;K 丞(筏,乁)硊}秩 篡(七 s,竷)逍 侒 逷||码[粍||砋<=磱||丈.倹+1!=砺)丈.倆=稗 R6=砋;++乽::倎;碝&b:信)b.侯=O;乢::伧(砺);伭 仼;Z v=刳(竭,仼 逝 佊::劖(秧,丈);筇 main(){char 祢[512];E 竫;簻<6;礭
路(!連 fgets(祢,低(祢),stdin))稙;
路 (!std::fgets(line, 低(line), stdin) || std::sscanf(line, "%d", &idx) != 1 || idx < 0 || idx > 1)
稙;确::予 memory;秼,中,习,msg;确::七 乙;
仕 (std::scanf("%d%d%d%d%d%d%d%d%d", &乙.t, &T, &中, &习, &msg, &乙.b.x, &乙.b.y,
&乙.砤,&乙.砒)==9){乙.T=T;乙.义=中-习;緙;碠{碱=乙.p[j<2?(j ^ 竫):j];E 磩,祜;
路 (std::scanf("%d%d%d%d%d", &x, &y, &vx, &vy, &p.cd) != 5)
稙;砧={糬;砫=遆 硨(碂};}Z 丧=确::篡(乙,memory).a[竫];
std::printf("%d %d %d %d 0\n", 丧.ax, 丧.ay, 丧.kx, 丧.ky);
連 fflush(stdout)礚 0;}