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
#include <array>
#include <limits>
#include <utility>
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
#include <immintrin.h>
#endif
#define 送 ;路(
#define 适 [i]
#define 逃 ;G(
#define 逄 [j]
#define 逅 [k]
#define 逆 [0]
#define 逇 =-1
#define 逈 [2]
#define 逊 ==1
#define 逋 [1]
#define 逌 [4]
#define 逍 ==0
#define 逎 );F
#define 透 {路(
#define 逐 [3]
#define 逑 ){L
#define 递 );}
#define 逓 ;东(
#define 途 0.,
#define 逗 0||
#define 逘 ))L
#define 這 ;砙)
#define 逛 );Z
#define 逜 ;w(
#define 逝 );K
#define 逞 ==2
#define 速 砡::
#define 造 );L
#define 逡 &&砌
#define 逢 ){Z
#define 連 }路(
#define 逤 [h]
#define 逥 .y)
#define 逦 ){E
#define 逧 0&&
#define 逨 ){K
#define 逪 .x)
#define 逫 ;z[
#define 逬 ]{}
#define 逭 {F(
#define 逮 ;}}
#define 逯 );V
#define 逰 ){V
#define 週 ){F
#define 進 );E
#define 逳 ;之(
#define 逴 kicks()
#define 逶 丸;}
#define 逷 .cd
#define 逸 .kx
#define 逹 ;}L
#define 逺 ;为(
#define 逻 ==3
#define 逼 =丙(
#define 逽 [5]
#define 逾 ];V
#define 逿 (s)
#define 遀 0.;
#define 遁 [8]
#define 遂 [p]
#define 遃 .ky
#define 遄 ]={
#define 遅 )))
#define 遆 -q)
#define 遇 2&&
#define 遈 ;}硨
#define 遉 ;砓)
#define 遊 [6]
#define 運 )硞(
#define 遌 ,16
#define 遍 1&&
#define 過 >=0
#define 遏 L;稘;硎=碋;硉=u;穴=綋;競=佬
#define 遐 Z 佢=乹.砑.v-縔)粭)簶=x;篲
#define 遑 f);
#define 遒 g=使;緲;緢)縫=砛;祀=砟;紪=祦
#define 道 k;t>綱.糰;稪=篺}統=v;租=租
#define 達 p,丿)結)稩;緁)縖;竨=糞;路(綊
#define 違 t;籙=业;紅=亍;路(絰{緙 緻+碒
#define 遖 v);
#define 遗 vy=
#define 遘 w=祪,k=仫(笕)縠-碓,亐=祰-磘
#define 遙 丈(筵,綅-禡,z.砐<三?笿-p.笂
#define 遚 专.秧;緄,縩=繉)碑(箇/砏,穲/砎
#define 遛 乲=砫(礋,窙,N 么,V 佬,穽,碍
#define 遜 亥[祏{糶)硾(篸 久=篹{縼+P{縗
#define 遝 偟)路(綒){粻=縲&a:磫)碈=-碈
#define 遞 磀=万.中;縋{窎=砂[綥-万.偂[j
#define 遟 .vx
#define 遠 ;籈<
#define 遡 ;类<=
#define 遢 E(籌.砚);禋=E(籌.砧)繇;紪
#define 遣 dy=
#define 遤 }縭,縙.紇-乹.b)繅,糥)硊)綺
#define 遥 码 竷<=
#define 遦 .籹;
#define 遨 12,
#define 適 16;
#define 遪 ;磆)
#define 遫 [u]
#define 遬 d.产.竿?d.产.r:d.乚.r
#define 遭 与((
#define 遮 籓;笃(砨-磚+(砩-租)*砳[禝
#define 遯 !=0
#define 遰 );硫
#define 遱 *砏;
#define 遲 +1]
#define 遳 ,-硢,硢)
#define 遴 -1e30
#define 遵 -2]
#define 遶 ;}丑
#define 遷 <=0.
#define 選 L;}
#define 遹 [n]
#define 遺 ||砌
#define 遻 (碅,V 祥
#define 遼 );N
#define 遽 );丱
#define 遾 );码
#define 避 *灲.x-籉)*灳.x+(火.y
#define 邀 ++砬
#define 邁 -緕,粄))侂(穓,粄,k,灉
#define 邃 .1,29,4,.8,.58,0
#define 還 .ax
#define 邅 0)L
#define 邆 194]
#define 邈 9*砵)/碲,礻(9*砱)/碲
#define 邉 ;}丁
#define 邊 ;乳=O;产=且;
#define 邋 ;籘<4
#define 邌 ;紙=1;n<=
#define 邍 =O;
#define 邎 [9]
#define 邐 [t]
#define 邒 a);
#define 邓 h?竚;Q 久=祒[h]硏(久
#define 邔 {科,2
#define 邕 丢(V{
#define 邖 仨::
#define 邗 侹=上(S.砯-上(籠.砯;伈
#define 邘 砶 a[竡,b[笾,z[礓;糊
#define 邙 礚=籉;礛=籊;磥=籞;磦=籝
#define 邚 緋.砵)碮,礻(q.綘*r)紌
#define 邛 !=u
#define 邜 %7]
#define 邞 &&!糎(
#define 邟 *.5
#define 邠 ++)
#define 邡 .p)
#define 邢 .丕.籋
#define 那 1.:
#define 邤 ;籺:
#define 邥 <=8
#define 邦 [7]
#define 邧 [](
#define 邨 [乫]
#define 邩 w=0;w<2;
#define 邫 {笐=稝;竹=s
#define 邬 ||j
#define 邭 且);
#define 邮 丨.粓(丨.砕)
#define 邯 丫].硫,
#define 邰 乤(亜(
#define 邱 事::
#define 邲 碜&m:乷.a)
#define 邳 突==
#define 邴 籇<粴]繋}}絝{祝=籰;緃
#define 邵 乔;祗 礸 使(碸;礸 遒;簿=签 縯
#define 邶 簵;遞]送 佫)緌 祂(a)綻 偔=縳
#define 邷 逡<=
#define 邹 箼=縚(砄.繐;稉 健:遝;絫{緰
#define 邼 5;紆(y 逄>y[a])a=j
#define 邽 &&上
#define 邾 4&&
#define 邿 5.)
#define 郀 与(神,
#define 郁 他.縤-q.絃>r+縞=道+邚
#define 郂 縪=遚;碤(縧/些,縎.砵/繑
#define 郃 遏;約;籗=u;籋=違(糔(縺
#define 郄 !=b
#define 郅 ),y
#define 郆 )/砼)
#define 郇 )/碴
#define 郈 ;}丅
#define 郉 <=T(
#define 郊 ==5
#define 郋 ]=x
#define 郌 ||a
#define 码 M(E
#define 砂 s.p
#define 砄 s.b
#define 砅 J 丂&s
#define 砇 r.S
#define 砉 E i
#define 砊 E j
#define 砋 b.丄()
#define 砌 s.D
#define 砍 J 丂
#define 砎 40.)
#define 砏 40.
#define 砐 b.y
#define 砑 p[i]
#define 砒 b.x
#define 砓 i++
#define 砕 b.vy
#define 砖 ;G(
#define 砗 丄()
#define 砘 p[j]
#define 砙 j++
#define 砚 p.x
#define 砛 p[2]
#define 砜 a[i]
#define 砝 E k
#define 砞 z.p
#define 砟 p[3]
#define 砠 b.vx
#define 砡 std
#define 砣 v*一.丏
#define 砥 p[0]
#define 砧 p.y
#define 砨 p.p
#define 砩 p.v
#define 砪 q.x
#define 砫 [&]
#define 砬 ){Z
#define 砭 0.f
#define 砮 r.临==丳
#define 砯 y-三)
#define 砱 v.y
#define 砳 一.丏
#define 破 p[1]
#define 砵 v.x
#define 砶 乺(32)K
#define 砷 b.t
#define 砸 q.y
#define 砹 s.t
#define 砺 1.)
#define 砻 丒<O>
#define 砼 1200.
#define 砽 Z&r=v.丕.r
#define 砾 丕.r
#define 砿 );}
#define 硁 -1e10,-1e10,-1e10,-1e10,-1e10
#define 硃 E h
#define 硄 j=2;j<4
#define 硅 乥::乆
#define 硇 3].p
#define 硈 f.p
#define 硉 r.丣
#define 硊 .乂()
#define 硋 1600.
#define 硌 k=0;k
#define 硎 r.临
#define 硏 ;路(
#define 硐 乂()
#define 硑 k.y
#define 硒 s,丆
#define 硓 );G
#define 硔 );路
#define 硕 k.x
#define 硖 p.a
#define 硗 a[j]
#define 硘 丈(0.
#define 硙 ;}}
#define 硜 f.b
#define 硝 j])
#define 硞 ;}路
#define 硟 E n
#define 硠 b.q
#define 硡 vx),F
#define 硢 1.f
#define 硤 4000
#define 硥 ;}丁
#define 硧 k])
#define 硨 丁 丘
#define 硩 .p)
#define 硪 12000
#define 硫 G(r
#define 硭 f.t
#define 确 一.丟
#define 硯 800
#define 硰 J 交&z,J 乙&t
#define 硱 J 丬&r
#define 硴 路(r
#define 硶 一.丧
#define 硷 attack
#define 硸 flip
#define 硹 ){E
#define 硺 ,E(g.bvx),E(g.bvy)
#define 硻 };Z
#define 硼 J K
#define 硽 k++
#define 硾 };路
#define 硿 ;G(a
#define 碀 J Z
#define 碁 L O
#define 碂 s.乃
#define 碃 vy)
#define 碅 V a
#define 碈 a.y
#define 碉 i].p
#define 碊 r.kicks()
#define 碋 丳::九
#define 碌 1])
#define 碍 E t
#define 碎 dot
#define 碏 ;G(s
#define 碐 x),E
#define 碑 ;pair
#define 碒 V{F
#define 碓 d.p
#define 碕 -4.,4.))
#define 碗 (1.
#define 碘 0].p
#define 碙 F(g
#define 碜 M(Z
#define 碝 n++]
#define 碞 -1.
#define 碠 v.丕
#define 碡 x)*9/10),F(E
#define 碢 ++j)
#define 碣 1200
#define 碤 pair
#define 碥 .cd
#define 碧 K*x
#define 碨 Z&p
#define 碩 a.x
#define 碫 };E
#define 碬 丆.並
#define 碭 路(j
#define 碮 *9/10)
#define 碯 2000.)
#define 碱 乕::一.乏
#define 碲 10)
#define 碴 1800.
#define 碷 400.)
#define 碸 Config{},0,0,O)
#define 碹 S.业
#define 確 ax),F
#define 碻 y)}
#define 碼 }}路
#define 碾 ;G(I
#define 碿 乐::五
#define 磀 s.中
#define 磁 乔::Action
#define 磂 /2500.)
#define 磄 400.
#define 磅 E(g.bx),E(g.by
#define 磆 h++
#define 磇 m.x[2*i
#define 磈 vx)
#define 磉 x),F
#define 磊 }路(
#define 磋 ),F
#define 磎 V q
#define 磏 abort
#define 磐 };丁
#define 磒 路(h
#define 磓 1].p
#define 磕 data
#define 磖 .5f
#define 磗 0,0
#define 磘 d.v
#define 磙 p.n
#define 磚 q.p
#define 磛 }}両
#define 磜 ){路
#define 磝 128
#define 磟 3000
#define 磡 ;G(sy
#define 磢 E(g
#define 磣 J 丬
#define 磥 g.bvx
#define 磦 g.bvy
#define 磧 r.乛
#define 磨 s,p
#define 磪 s,r
#define 磫 s.乀
#define 磬 丞.a
#define 磭 灄,灆,伀,企
#define 磱 r.丗
#define 磲 x,y
#define 磴 650.
#define 磵 a[k]
#define 磷 i+1]
#define 磹 i].v
#define 磺 j-2]
#define 磻 j].p
#define 磼 near
#define 磾 ){V
#define 礀 Z&b
#define 礂 Z&r
#define 礃 Z&v
#define 礄 clear
#define 礅 i])
#define 礆 }}L
#define 礇 /2400.)
#define 礈 100
#define 礉 10]
#define 礊 ;G(v
#define 礋 E u
#define 礍 b.p
#define 礎 line
#define 礏 w].p
#define 礐 {路(
#define 礑 丳::介
#define 礒 路(a
#define 礓 16]
#define 礔 J 乔::Game
#define 礕 k=1;k
#define 礖 z.b
#define 礗 4]{}
#define 礘 ?2:3
#define 礙 ay)}
#define 礚 g.bx
#define 礛 g.by
#define 礝 seed
#define 礞 ;w(
#define 礟 val
#define 礠 z,t
#define 礡 路(k
#define 礢 0:1
#define 礣 0;Z
#define 礤 1000.
#define 礥 16)
#define 礦 2500.
#define 礩 2:3
#define 礪 J 了&m
#define 礫 space
#define 礬 t.q[k]
#define 礭 亊.乓
#define 礮 亳&p,E
#define 礯 0])
#define 礰 ;}L
#define 礱 t.n
#define 礲 x[i
#define 礳 };丅
#define 礴 丁 N
#define 礶 ++i)
#define 礸 Game
#define 礹 1400.
#define 示 2400.
#define 礻 F(E
#define 礼 b.两
#define 礽 floor
#define 礿 g.pvx[i]
#define 祀 g.pvy[i]
#define 祁 万.乄
#define 祂 路(瀕
#define 祃 1500.)
#define 祅 V{亨,三}
#define 祊 300
#define 祋 40)
#define 祌 =K(与
#define 祍 [t]
#define 祎 g.cd
#define 祏 i]=
#define 祐 m.x
#define 祑 p-q
#define 祒 t.q
#define 祓 v.严
#define 祔 y,乴,7700.)
#define 祕 };丑
#define 祖 丁 F
#define 祗 丅 J
#define 祘 令::仴
#define 祙 瀝(h)
#define 祚 2])
#define 祛 L a
#define 祝 Z p
#define 神 b.业
#define 祟 r.丠
#define 祠 vx,vy
#define 祡 严.丞
#define 祢 240.
#define 祤 ;G(上
#define 祥 b){L
#define 祦 p[4]
#define 祧 .25
#define 票 0.)
#define 祪 1-u
#define 祫 J{L
#define 祬 Z&a
#define 祭 dx*dx+dy*dy
#define 祮 second
#define 祯 t.下==1
#define 祰 z.v
#define 祲 };V
#define 祳 long long
#define 祴 亳&p
#define 祶 (10./9.)
#define 祷 150:7850
#define 祸 乴,7700.)
#define 祺 -5.f,5.f)
#define 祻 0;路
#define 祼 1500.
#define 祽 220.
#define 祿 5000
#define 禀 I(q
#define 禁 J 乙
#define 禆 V v
#define 禇 a[0]
#define 禉 d2()
#define 禊 g.px[i]
#define 禋 g.py[i]
#define 禌 j];Z
#define 禍 p.cd
#define 禎 r.不
#define 禐 steps
#define 禑 x*x+y*y
#define 禒 x[j]
#define 禓 亥[i]
#define 禔 仄::丫
#define 禕 );F
#define 禖 10.
#define 禗 E a
#define 禘 F 不
#define 禙 L 且
#define 禛 T(I
#define 禝 h])
#define 禟 路(b
#define 禡 1700.)
#define 禢 180.
#define 禣 1e10
#define 禤 640000
#define 禥 __restrict
#define 禦 x[0]
#define 禧 }丱 路
#define 禨 乔::i64
#define 禩 付::举
#define 禪 佡::乞.优
#define 禫 瀝(k)
#define 禬 ){F
#define 禭 1e6
#define 禮 250.)
#define 禯 32]
#define 禰 3])
#define 禱 J 井&s
#define 禲 b.丌
#define 禵 clock
#define 禶 f.丌
#define 禷 一.丛
#define 禸 丁 V
#define 禹 丗=伛(s
#define 禺 丨.p
#define 离 );L
#define 禼 0;F
#define 禽 100.
#define 禾 1;路
#define 禿 24]
#define 秀 256
#define 私 900.
#define 秂 F d
#define 秃 F v
#define 秄 _mm256_loadu_ps
#define 秅 a,b);亩(b
#define 秆 i].乊
#define 秇 j].v
#define 秈 key
#define 秊 r[i]
#define 种 丄(j)
#define 秎 乾 E
#define 秏 伄::亡
#define 秐 路(七
#define 科 0,1
#define 秒 150
#define 秓 1700.
#define 秔 ;}F
#define 秕 V b
#define 秖 Z&d
#define 秗 a.乵
#define 秘 d=0;d<2;d++
#define 秙 h=0;h
#define 秜 j]=
#define 秞 n.x
#define 租 q.v
#define 秠 r.仇
#define 秡 raw
#define 秢 w.炡,w.炢,w.俎
#define 秣 丁 E
#define 秤 举(z
#define 秥 250.
#define 秦 8000
#define 秧 a[u]
#define 秨 i];路
#define 秪 互[j]
#define 秫 12]
#define 秬 ;}丱
#define 秭 E w
#define 秮 E 世
#define 积 [i]
#define 称 s,v
#define 秱 丁 丹
#define 秲 丅 E
#define 秵 丐;路
#define 秷 仛(d
#define 秸 路(v
#define 秹 );V
#define 秺 *this
#define 移 -q)
#define 秼 120.
#define 秽 150.
#define 秾 1:-1
#define 秿 2]{}
#define 稀 340.);G
#define 稁 5000.
#define 稃 ;G(T
#define 稄 ;G(m
#define 稅 E D
#define 稆 F(f
#define 稉 M(F
#define 稊 O;路
#define 稍 Z&z
#define 稏 [j]
#define 稐 bits
#define 稒 h==1
#define 稓 j][k]
#define 稕 x-亮)
#define 稖 七){七
#define 稗 丈(1
#define 稘 丬 r
#define 稙 丳::佄
#define 稚 丸;}路
#define 稛 乻(专.a
#define 稝 乽::亰(s)
#define 稞 路(n
#define 稟 (3.f-2.f
#define 稠 kicked
#define 稡 一.乏[k]
#define 稤 估(s,于,p)
#define 稥 );E
#define 稦 );Z
#define 稧 11]
#define 稨 F x
#define 稩 L 丿
#define 稪 Z a
#define 稫 b.v
#define 稬 d.瀝
#define 稭 o.丆
#define 種 w.t
#define 稯 ||乁
#define 稰 举(y
#define 稲 路(d
#define 稳 .11f
#define 稴 0);G
#define 稵 260.
#define 稶 60.)
#define 稷 ;G(丽
#define 稸 wall_collide
#define 稹 乕::交
#define 稻 乽::乙
#define 稼 .35
#define 稽 1100.
#define 稾 12.
#define 稿 192
#define 穀 48]
#define 穁 8.)
#define 穂 8000.
#define 穃 ;}両
#define 穅 E 丌
#define 穆 E 瀈
#define 穇 J 仚&f
#define 穉 J 何&于
#define 穊 K x
#define 穋 L 0
#define 穌 a.S
#define 穎 d.x
#define 穏 m.丞
#define 穐 p=0;p
#define 穑 pvx
#define 穒 pvy
#define 穓 s,灃
#define 穔 u.x
#define 穕 u.y
#define 穗 };F
#define 穘 丈(0
#define 穚 -1:1
#define 穛 -3.,3.)
#define 穜 -40
#define 穝 -亏)
#define 穞 .01
#define 穟 .18f
#define 穠 0;E
#define 穢 1,-1
#define 穣 24)
#define 穤 250000.
#define 穥 2600.)
#define 穦 30.
#define 穧 32.
#define 穨 320.
#define 穩 420.
#define 穪 6000.f
#define 穫 64]
#define 穬 E 七
#define 穮 K a
#define 穯 O,{}
#define 穱 cfg
#define 穲 m.ay
#define 穳 r.丒
#define 穴 r.么
#define 穵 r.亯
#define 究 swap
#define 穷 type
#define 穸 w.n
#define 穹 x,乴,亹)
#define 空 丅 N
#define 穻 丐;F
#define 穼 乀[i]
#define 穽 也 b
#define 穾 事::伒
#define 穿 仑[j]
#define 窀 路(i
#define 突 路(世
#define 窃 0)L
#define 窄 0.}
#define 窅 0;N
#define 窆 2.f
#define 窇 24.
#define 窈 =T(3.
#define 窉 ={E
#define 窊 E x
#define 窌 F a
#define 窍 J 从
#define 窎 J 伾&p
#define 窏 S()
#define 窐 a=0;a
#define 窑 d.y
#define 窒 f.q
#define 窓 i=1;i
#define 窔 l.n
#define 窖 y[i
#define 窗 };K
#define 窘 丅 K
#define 窙 亖 k
#define 窚 亝(b
#define 窜 路(丮
#define 窝 200.
#define 窞 340.
#define 窟 4500
#define 窠 475.
#define 窡 700.
#define 窢 p.伞(s,万,d)
#define 窣 t);G
#define 窥 x[1]
#define 窦 乐::佾
#define 窧 亁==2
#define 窨 *3200.f)/720.f
#define 窩 1))
#define 窪 1)L
#define 窫 15]
#define 窬 1e9
#define 窭 227,2.63,0,130,2800,.22,550
#define 窯 345,320,2726,1520,298,1.12,
#define 窰 600
#define 窱 ;L;
#define 窲 ;}丑
#define 窳 F 七
#define 窴 J F
#define 窵 L z
#define 窶 V 丛
#define 窷 a.下
#define 窸 d[3]=d[4]=d[5]
#define 窹 g.乣
#define 窺 k-1
#define 窻 o.f
#define 窽 s,万
#define 窾 t.仠
#define 窿 v.f
#define 竀 x[114],x[170])
#define 竁 世=0
#define 竂 了&万
#define 竃 伏()
#define 竄 /2100.
#define 竅 r.伺(1)
#define 竆 &s,位 s)
#define 竇 ++k)
#define 竈 .001
#define 竉 .065f
#define 竊 .075f
#define 立 .48+a*.52
#define 竌 .5)
#define 竍 0.;
#define 竎 1050.
#define 竏 12.f
#define 竐 120
#define 竓 176
#define 竕 1||
#define 竗 2200.
#define 竘 4.f
#define 站 40,0}
#define 竚 449:500
#define 竜 4500.
#define 竝 4])
#define 章 6000
#define 竡 80]
#define 竢 ;G(z
#define 竣 ;}E
#define 童 ;}丘
#define 竦 ;东((q
#define 竧 ;为(f
#define 竨 E 丫
#define 竩 E 丮
#define 竪 F dx
#define 竫 J 佑&n
#define 竬 Z q
#define 竭 a.p
#define 竮 a[2]
#define 竰 back
#define 竳 i]]
#define 竴 idx
#define 竵 p.亃
#define 競 r.仦
#define 竷 t=1;t
#define 竸 z[j]
#define 竹 丂 f
#define 竺 上(炿)
#define 竻 世==1
#define 竼 世==2
#define 竽 乤(便(f,1-w,仚{w
#define 竾 乽::倁(g,f)
#define 竿 佊()
#define 笀 侊[i]
#define 笁 倰(s,亇,r,f
#define 笂 瀝(2)).丶
#define 笃 路(I
#define 笄 路(t
#define 笅 .22
#define 笆 16.
#define 笇 45.
#define 笈 5])
#define 笉 801
#define 笊 ;}G
#define 笋 E 乇
#define 笌 E(乮
#define 笍 E(伋
#define 笎 I(a
#define 笏 L 乷
#define 笐 Z g
#define 笑 Z&q
#define 笒 a.丗
#define 笓 f.D
#define 笔 log
#define 笕 s,w
#define 笗 路(x
#define 笘 路(z
#define 笙 .06f
#define 笚 .09f
#define 笛 .13f
#define 笜 .15f
#define 笝 .瀝(5)-下)
#define 笟 130.
#define 笠 1].乊
#define 笡 3].乊
#define 笢 ;G(t
#define 笣 H+1]
#define 笤 T(1.
#define 笥 T(10
#define 符 丞,O)
#define 笧 丫==2
#define 笪 丰(j)
#define 第 丶(亁==1?乍
#define 笭 侪(s)
#define 笮 -5.,5.
#define 笰 .095f
#define 笱 .105f
#define 笲 .1f
#define 笴 0&&
#define 笵 0)丸
#define 笸 1e8
#define 笹 2,3
#define 笺 2.)
#define 笻 240
#define 笼 3000.f*z[40],y)/780.f
#define 笽 32)
#define 笾 40]
#define 笿 5850.:2150.};Z u=亁?(乌
#define 筁 F 丩
#define 筂 J E
#define 筃 K v
#define 筄 Q q
#define 筅 V z
#define 筆 Z x
#define 筇 [](){低
#define 筈 [n]
#define 等 p.亾(v
#define 筊 r[c].乊
#define 筋 s.丝
#define 筌 scored
#define 筍 t.乄
#define 筎 {-1
#define 筐 }}E
#define 筑 万.乿
#define 筓 丐;E
#define 答 乬.n
#define 筕 亀 丆
#define 筗 亱==31
#define 筘 仝 両
#define 筙 伐 o
#define 筚 佖(s,o
#define 筛 侬::q(n
#define 筝 路(dx>=0&&dx
#define 筞 12,13,14,15,16,17,18
#define 筟 丠;乳+=丠&&!佅;伵+=么<670.
#define 筠 ++t
#define 筡 -1;F 乡=
#define 筢 -1;L 乖;
#define 筣 -予)
#define 筥 .19
#define 筦 .25f
#define 筧 .26
#define 筩 .45f
#define 筪 1.25
#define 筫 1000
#define 筬 160.
#define 筭 18]
#define 筮 1:2
#define 筯 20.)
#define 筰 280.
#define 筱 39.
#define 筲 440
#define 筳 5-c
#define 筵 550.
#define 筶 64.f
#define 筷 760.
#define 筸 80.
#define 筹 ;w(a
#define 筺 ;}K
#define 筻 F z
#define 筼 J char32_t
#define 筽 N ok
#define 签 O;E
#define 筿 T(0.
#define 简 T(x
#define 箁 a);路
#define 箅 j+2
#define 箆 k];V
#define 箇 m.ax
#define 箈 p[7]
#define 箉 s.亂
#define 箊 t.仏
#define 箌 v.亘
#define 箍 x-6200)
#define 箎 };N
#define 箏 万.亅
#define 箐 丮==1
#define 箑 乬.仜
#define 箒 乭(i
#define 箔 乾 F
#define 箕 亄+1
#define 箖 事::俈::乘
#define 算 伍((乱
#define 箘 佖(亶,o,伝
#define 箙 侅(s)
#define 箛 瀕(a
#define 箜 _mm256_storeu_ps(y
#define 箝 (.58*p(3)+.42*p(4
#define 箟 .025f
#define 箠 .055f
#define 管 .06
#define 箢 .085f
#define 箣 .32
#define 箤 .45
#define 箦 0,y=0
#define 箩 0;K
#define 箪 104
#define 箫 11700
#define 箬 12001
#define 箭 1300.
#define 箮 1350.
#define 箯 1381,298,1.12,.38
#define 箰 13]
#define 箱 20]
#define 箲 25]
#define 箳 30)
#define 箴 3200.
#define 箵 3500.
#define 箶 3950)
#define 箸 48)
#define 箹 49.
#define 箺 7850.
#define 箻 ;G(to
#define 箼 F 丽
#define 箽 F 乒
#define 箾 J 仡&m
#define 箿 K q
#define 節 Q v
#define 篃 field
#define 範 l.瀈
#define 篅 l=0;l
#define 篆 m.亞
#define 篇 n<=k;++n)
#define 篈 pen
#define 築 q.t
#define 篊 r.丛
#define 篋 s,k,j,佥[k
#define 篎 t=0;t
#define 篏 v.伦
#define 篑 },灳=丢(倮-(火+灲*451.
#define 篓 万.亞
#define 篖 丨.D
#define 篘 仁<E
#define 篚 佅&&!仾
#define 篛 路(不
#define 篜 .05f
#define 篝 1,3)
#define 篞 1e12
#define 篟 250000
#define 篠 2800.)
#define 篡 360000
#define 篢 380.
#define 篣 460.
#define 篤 480.
#define 篥 7700
#define 篦 E 亄=-2
#define 篧 decide
#define 篨 i==f
#define 篩 m.ky
#define 篪 p[6]
#define 篫 r[0]
#define 篬 r[2]
#define 篭 t-1]
#define 篯 {L P
#define 篰 {j,5-j
#define 篱 }专[30]=下;专[31]=俶
#define 篲 }伫=T(伫,不);乁+=佅&&
#define 篳 丄[u]
#define 篵 上(v)
#define 篶 丢(伊)
#define 篷 为(h,40
#define 篸 亁&&!俶&&伭(z,i)){P
#define 篹 亁==1?P
#define 篺 事::侾::乩({x.x,x.y
#define 篻 仞((佦
#define 篼 侇::仩(佣
#define 篽 偶::偘(f
#define 篾 灉={灈,ax,ay,瀼,灣,灤
#define 簀 .08
#define 簁 .12
#define 簂 .15
#define 簄 .28
#define 簅 114,115,116,117
#define 簆 12)
#define 簇 136
#define 簈 14,18,24,26,36}
#define 簉 14.
#define 簊 160
#define 簋 170,171,172,173
#define 簌 191
#define 簍 450
#define 簎 50.
#define 簒 E 乜=僉.乜(ay,t,丷)
#define 簓 J 佺
#define 簕 V c
#define 簖 _mm256_fmadd_ps
#define 簗 ay][乜-1]*4/5*97
#define 簘 dx-
#define 簙 f.乃
#define 簚 lower_bound(d,d
#define 簟 s.仐
#define 簡 万,仔
#define 簢 万.仍
#define 簣 丐;N
#define 簤 乡){七=j;乡
#define 簥 乻(a
#define 簦 乼(丄[m],丄
#define 簧 乼(仑[m],仑
#define 簨 仈=0
#define 簩 伕.东
#define 簪 侌.丯
#define 簬 傅 侈(s,o)
#define 簮 灈.x
#define 簯 路(D
#define 簰 路(瀈
#define 簱 0;万.侧=0;万.傏=-1
#define 簵 ;万.中=佫?0:万.中+1
#define 簶 ;路(上(x)>上(侄))侄
#define 簸 _mm256_set1_ps
#define 簺 h]+2*h*h)丐;Q 丄
#define 簻 j=h;j>0;j--){Q
#define 簽 t,亦.亓,亦.瀾,亦.佐)
#define 簾 {},仧.t,仧.亓,仧.伌
#define 簿 }井 亶=s;N 俶=O,仾
#define 籃 乘=乘*1100000+僔(
#define 籇 码 i=0;i
#define 籈 码 j=0;j
#define 籉 砄.x
#define 籊 砄.y
#define 籋 砇.t
#define 籌 砂[i]
#define 籎 砂[0]
#define 籏 砂[i
#define 籑 砄.砗
#define 籒 砂[2]
#define 籓 砂[3]
#define 籔 碅,V 祥 碩*砒+碈*砐
#define 籕 码 硄;砙)
#define 籖 0;码
#define 籗 砇.丌
#define 籘 码 硌
#define 籙 砇.业
#define 籛 砮::九
#define 籜 0.,砺
#define 籝 砄.vy
#define 籞 砄.vx
#define 籠 砇.q
#define 籡 瀕(砂
#define 籣 码 j
#define 籤 p.砧
#define 籥 };码
#define 籧 砂[1
#define 籨 硖[j]
#define 籩 砂[2].p
#define 籪 砂[硇
#define 籫 碂>=-1&&碂<=0
#define 籬 砄.硡(砄.碃}
#define 籯 ;}码
#define 籰 z.砑
#define 籱 码 硄
#define 籲 砂[j
#define 米 砖(I
#define 籵 砩.y
#define 籷 砋+碒(砠),F(砕
#define 籸 I(砂
#define 籹 丶(砎
#define 籺 码 i
#define 类 码 h=1;h
#define 籼 p.砚
#define 籽 砂[u]
#define 籾 砡::abort()
#define 粁 砽;礀=砇
#define 粂 礣 G=砫
#define 粄 u,E(炆.碐(炆.y),磭
#define 粅 {亇.砠=砇.硕;亇.砕=砇
#define 粆 砭,硢)
#define 粇 );码
#define 粍 q.砯
#define 粎 丈(砭
#define 粏 佁.砻(秅,礥;佂.砻(b
#define 粐 砅,硱,窍&m
#define 粑 n;砓
#define 粒 10;硽
#define 粓 砠),F
#define 粕 E(砵),E(砱)
#define 粖 码 礕
#define 粗 砅,J
#define 粘 砍&f
#define 粙 砫(砉
#define 粛 1.8f*砡::tanh(u
#define 粜 2]碥==5||砂[3]碥==5
#define 粝 97/礈
#define 粞 ;磒==t||瀕(砋-乸)>.1
#define 粟 p=砂
#define 粠 {{碙.px[礅,碙.py[礅}
#define 粡 砂[w]
#define 粢 砅,亀&丆,礪,伪&仔
#define 粣 砩.x
#define 粤 b;路(乜){穵|=乜;++秠
#define 粥 f.砘
#define 粦 砇.硑
#define 粧 砇.硕
#define 粨 砖(砌-砷
#define 粩 砞[1].砚?礢
#define 粪 砧-三
#define 粫 砨+p.砣
#define 粬 穑[礅,碙.穒[礅},磢.cd
#define 粭 .丶(砺
#define 粮 砄[0]
#define 粯 砡::tanh
#define 粰 硶[n]
#define 粲 磬[w]
#define 粳 (-砺
#define 粴 2;砓)亥[祏{磇],磇+1
#define 粷 b.砪
#define 粸 b.硑
#define 粹 f.砋+碒(f.砠),稆.砕
#define 粺 f.砥,硜)稯(f.破,硜)
#define 粻 s.硸
#define 粼 u,炈[炉][0],炈[炉][1
#define 粽 丂 丨{硻 a=乽::侩(磪
#define 精 丐;码
#define 粿 专.砜,乤({砵,砱}))礰
#define 糀 砡::cos(a),砡::sin(a
#define 糁 硟=0
#define 糂 硼*x,K
#define 糃 路(硅
#define 糅 ;w(砌
#define 糆 F(a.確(a.礙
#define 糇 f.砋
#define 糉 严.禹,祡,严.下
#define 糊 佀.砻(x,a);亩(a
#define 糋 码 k:
#define 糌 砂[磻-砂
#define 糎 砡::memcmp
#define 糏 砡::cos
#define 糒 砡::sin
#define 糓 砮::介
#define 糔 硕),F
#define 糕 硥 丘
#define 糗 确[k]
#define 糙 硶[h]
#define 糚 碂>0||碂<
#define 糜 碗/硶
#define 糝 碣-砹
#define 糞 禔(v)
#define 糟 Z G=砫
#define 糠 ;祓.禹,祓.丞,祓.下
#define 糢 b.硕
#define 糣 伯(硒
#define 糤 路(砌
#define 糥 (乹.b-乹.砑.p
#define 糧 x-砪)
#define 糨 乞(硠)
#define 糩 亘(礠,i);E
#define 糪 俽(硒,u,亾)
#define 糫 砊){L
#define 糬 砞[c]
#define 糮 砡::llround
#define 糯 砡::log1p
#define 糰 砣[t]
#define 糱 硖[k]
#define 糲 确[h]
#define 糴 硶[k]
#define 糵 碙.bx),碙.by)}
#define 糶 -E(u.碐(穕
#define 糷 1./碗+伹
#define 糸 F(磉(碻
#define 糹 G(碎
#define 糺 N 五=碿;碿=碠.仹
#define 糼 d.砚
#define 糾 码 h
#define 糿 码 秙
#define 紀 码 j=1;j
#define 紂 砅,J 亀&丆
#define 紃 砅,穅,砝,磎,也 亰
#define 約 砇.k=k
#define 紅 砇.亍
#define 紆 砙)路
#define 紇 砛.p
#define 紈 砞[0].砚
#define 紉 碂<=0&&碂>=-1
#define 紊 磲,vx,碃
#define 紋 礻(砵)碮,礻(砱)碮
#define 紌 禙;}碁;
#define 紎 /碯;G
#define 紐 ;w(祁
#define 紑 E 乑=祘;祘
#define 紒 a[穀,b[禿
#define 紓 d.砵
#define 純 丅 秎
#define 紕 丨.砋
#define 紖 乕::砳
#define 紗 亝(磱,&穵)
#define 紘 傖(丝,云,砭
#define 紙 码 n
#define 級 码 v=0;v<=硯
#define 紜 砂[5
#define 紞 砎;G
#define 紟 砖(砪
#define 素 砚==5500
#define 紡 砡::fill
#define 索 砡::atan2
#define 紣 砮::佄
#define 紤 硎!=礑
#define 紥 硜={磅)硺}
#define 紦 确[t]
#define 紧 碬[j]
#define 紨 碷;G
#define 紩 -4.,4.)砿
#define 紪 祎[i]
#define 紭 *.8+T(磴,灤)*.2-3.2
#define 紮 J 交&s,禁&t
#define 細 n.磕
#define 紱 o.丞=亥(礠,x
#define 紲 y),磗}
#define 紴 七.t<=佨[硯]
#define 紵 乮(硋
#define 紷 京(砎
#define 紸 仭::佛 乏(硒)
#define 紹 俑(v,硒
#define 紺 码 u=0;u
#define 紽 砄[1
#define 紾 砅,J 亴&v
#define 紿 砇.砪
#define 絀 砒)+T(砐,秦-砐)<1212)
#define 絁 砜.乊
#define 終 砟.p
#define 絃 砣[硧
#define 組 确[穘,k
#define 絅 硴.kicks()
#define 絆 硼*x
#define 絇 硿.乱)硿.佰)硿
#define 絈 礆 七
#define 絉 禀.砋-q
#define 絊 禩(y
#define 絋 穊[秀],h[磝]
#define 経 ++乽::倊;碜&v:俟)v.侨
#define 絎 2;砙)
#define 結 ;路(窔<2
#define 絑 T({砌,礼+2,倶?32:22
#define 絓 V{0,穜}
#define 絕 {x[碝=K(与
#define 絗 {乭(66+2*j,祋,乭(67
#define 絘 {竹{};硭
#define 絚 与(禎,
#define 絛 丕);秷
#define 絝 码 i=2;i<4;砓)
#define 絞 砂[g]
#define 絟 砄)?礢
#define 絠 砌<=105
#define 絤 砜.ay
#define 絥 砝){L
#define 絧 硈[g]
#define 絨 硖[买]
#define 絩 硠[礼]
#define 絫 碜&p:砂)
#define 絬 礭[vx
#define 絭 礲]>磖&&x[磷<磖&&礲+3
#define 絮 禒:砭):禒;路(俳&&瀍==砭
#define 絯 稻 烲(磪)
#define 絰 !么){b=砄;路(硕||硑)
#define 統 );禆{碩,碈};笄==k)丯
#define 絲 -.9*m.砱,h,-h);F
#define 絹 2][秨(i==5&&窥<-磖
#define 絾 b.砸
#define 綁 h<笥,礼)&&瀕(硈[1-礏
#define 綂 q(.80,38)/38.)稄
#define 綄 q=q+(Q{0.,三}移.丶
#define 綅 z.砒
#define 綉 丙((to-b)硊/6.
#define 綊 丫==3||笧)丐;K 书=丩
#define 綋 么;穵=佐;秠=E(佐!=0)
#define 綌 乊==a[笡?窾:(竮.乊<a
#define 綍 亀&灃,礋,E ax,E ay
#define 綎 亦=瀵::冉(硒,u);乲(u,亦.k,且,{F(亦.確
#define 綏 仨::倲(穳,h,笥,礼),篊
#define 綐 佂.砻(b,z)
#define 綑 偀::僒(磨,o.j,o.瀈)
#define 綒 健!=0){丽=健;稚(丽>0
#define 綔 砂[磹
#define 綖 砫(V
#define 綘 砱)碮}硞(瀕(磚-下)<=r
#define 継 硘,上
#define 続 硥 K
#define 綛 碁;路
#define 綜 碙.bvx),碙.bvy
#define 綟 磪,m,b
#define 綠 礭[v
#define 綡 禘=I
#define 綣 禷[j
#define 綥 箅];碅=砩*祶
#define 綦 路(硭
#define 綨 (-乮(硘,硋-c*c)))
#define 綩 (i==伷||r[秆<=2)
#define 綫 (禒-p.烾[硝/p.炍[j
#define 綬 (窥<-磖?竘:砭);Z 仞
#define 維 ,F(破)},{F(砛),F
#define 綮 ,{站,{穜,0},{0,40},{0,穜}
#define 綯 ,烎=乮(硘,硋-烍*烍))
#define 綱 0;--t){筆=下-磚-q
#define 綺 ;么=T(么,(乹.p[5-p].p-乹.砑.p)硊)
#define 綻 <箹 *箹){万.仞[j]=万.仞[j]*立;V
#define 綽 E 伷=禇.乊==a[笠?t.你
#define 綾 E 伷=篫.乊==r[笠?t.你
#define 緀 F 亍,义 佐=0)礐!t)
#define 緁 K 丝=丩(s,硖[丿],丿
#define 緃 P 乌=i==c?礖+z.u*2.:P
#define 緄 Q l=砞[仗].p;穊[禿
#define 緅 T({竜,伮(穓,灎,1,且
#define 緉 f.砗+碒(f.硡(f.碃}
#define 緋 v;磚=磚+租;租={礻(q
#define 緌 {万.仞[秜{};万.仂[j]=竍}丱
#define 緍 丅 乾 K w[3][窫={
#define 緐 乔::稸(亯.磕(),8,磟
#define 緑 仃;碢{K 瀍=俳?(禒>砭
#define 緔 伻&&!偁&&篓&&筑==禶
#define 緕 火,砎);祳 磭;路(习(穓
#define 緘 砋;俣.侖(乏,r);亾(r
#define 緙 砠=硕;砕=硑;}}仭::傍
#define 線 礓,今[礓;凄(乸,俍,10
#define 緞 秸>稖=v;丿=k;礆 丿;
#define 緟 F 灣=T(灖,灓),灤=T(灜,灓),瀼=T(窡,灣
#define 締 籇<2;砓)
#define 緡 乁(籒,砄)稯(籓,砄)
#define 緢 籇<4;砓
#define 緤 籈<4;砙
#define 緥 !乁(籒,砄)&&!乁(籓,砄
#define 緦 籡[礏-籩)<籡[礏-籪)礘
#define 緧 伮(硒,籠,1,O
#define 編 0;籈
#define 緩 丂 亇=s;絅)粅.硑;亇.p[硉]碥=6;}仚 f
#define 緪 籈<4;碢
#define 緫 Z 碎=[](籔;硻
#define 緭 乁(籎
#define 緯 籇<2
#define 緰 籤=秦-籤;籵=-籵
#define 緱 I(籪
#define 緲 礚=粮;礛=紽];磥=砄[2];磦=砄[3]
#define 緳 籇<粑
#define 練 粐,禁&b,竩,E&亲,丂*丨=伂,N
#define 緵 粢,穉,祴,倃&d
#define 緶 (下||籲]碥>k)?簍:500
#define 緸 {礃=籨
#define 緺 仌||(砒==穔&&砐==穕&&砠==u.vx&&砕==u.碃)p.亾
#define 緻 俣;类<=t;++h){义 乜=0;V 乸=(稒&&么)?籑
#define 緼 砂[0]碥==5||籧]碥==5
#define 緽 礏-籑)
#define 緾 礒==1)m=v;礒==2)乻(m,{-砏,0.}硔(a>=3){Q 乚=a==3?磘
#define 縀 籇<32;砓
#define 縂 籈<=12;砙){碅=j==12
#define 縄 h.佒=砹+笥,籋);h.dx
#define 縅 vx=vx*粝;vy=vy*粝
#define 縆 {佋::丼(s);N 仅=侍(s);N 佫=仅||砹!=万.债+1;箖.倚(s,仅);穾::乩.冽(s
#define 縇 丙(d.硐/5.6,笟,窧?490.:780.));禓.kx=-E(亗.x);禓.ky=E(亗.y)
#define 縈 伾&他,E 价,禁&b,V&丯){粖<=礼-价;k++硹
#define 縉 砂[磻+籲].砣
#define 縊 磱=砄;紗;秠=E(穵!=0)
#define 縋 籈<2;碢
#define 縌 籘<粒
#define 縍 &乜);磒!=t)俣.係(乏,h,砋,且)粞)俣.係(乏,h,乸,O);磒==1
#define 縎 (l.y-硤)/些)碑(k/6.,祯)碑(砌/窇,碂>0)碑(糬
#define 縒 (碒(籉+糔(籊+硑)}-灲
#define 縔 (籰.v+P{F(禓.確(禓.礙)*.9;稨=碎(佢,糥
#define 縖 ,乡=乒;穬=丿;码 窓<窔;砓){砊=範[i];礃=籨
#define 縗 -私,z.砐>三?-磴:磴}:砞[5-i].瀝(6);P d=久-礖;Z 亗=d.第
#define 縙 0)||伭(乹,1),佅=伭(乹,2)||伭(乹,3);E p=伭(乹,2)?2:伭(乹,3)?3:(乹
#define 縚 0;窴 偟[]={籊-三,F
#define 縛 0];砓)籈<乇[1];砙)
#define 縜 1-w]窉(丒.碐(丒.紲;
#define 縞 42*糴+2*k*k)精 t
#define 縠 ;稍=粡;秖=砂[箆 伊=砞
#define 縢 I(礍-籩)<I(礍-籪)礘
#define 縣 P{F(s.a[i-2][礯,F(s.a[i-2][碌}
#define 縤 cd>k?竚;V 下=硠[价+k];竬=他;笃(下-磚
#define 縥 n;紆(g.硗.砾.临!=碋
#define 縧 v.ax/砏,v.ay/砎;碤(砪/三,(砸-硤)/些)碑(l.x
#define 縨 x[筭*竏-粎,穪-x[14
#define 縩 y[5];E 竴=礣 碤=砫(窌,F b){x[竴++]=a;x[竴++]
#define 縪 {礋=1-仗;碀&d=砞[u];Z&m=丿.秧;碀&v
#define 縫 {祝=籌;禊=砥;禋=破;礿
#define 縬 {稅=糝;路(糚-1||磙<2)稩;砝=禔(硖[丿]硔(k==3||k==2)稩;K
#define 縭 }Z r=窹(亥);硴>=0){下=r==0?秾;丸;}Z 乹=偬(g);N 丠=伭(乹
#define 縮 }仁<N R=O>丘 休(糂
#define 縯 下=禼 侄=0,伵=0,伫=9999.,乁=0,乳=0;作(专,40,砭);类<=T(砌
#define 縰 与((丄-糼-紓*t)/g,
#define 縱 专[禯=乁/9.;专[33]=乳;专[34]=伵/9.;专[35]=丙(侄/禢,穛;专[36]窈,伫/砼);专[37]=(伝==0);专[38]=K(亁)/3;专[39]=仾;
#define 縲 且;籊=秦-籊;籝=-籝;碜
#define 縳 丢(籑+碒(籬*2.-砨-砩*3.);F 亂=(偔.x*碩+偔.y*碈)
#define 縴 丵+确[1]-I(籠-碬[u
#define 縶 侂(穓,粼],磭,争(炋,炌
#define 縷 灲{糏(灰+灱),糒(灰+灱
#define 縸 砭;籇<15;砓){K c=(硢-乯)*(体*w[0]积+(硢-体)*w[1][礅
#define 縺 硑)}:籷)硾(h>竕!么)
#define 縻 碘-b)<=籡[磓-b)?礢
#define 縼 碞,z.砐<三?4760.:3240.}:窧?p.瀝(5)
#define 總 秊=糩 c=篬.乊==r[笡
#define 績 秡={F(籉+亗.磉(籊+亗
#define 縿 称,j)-丝+二*T(砭,秪-互[丿]硔(书
#define 繀 笺.籹;路(!亁)u=P{F(s.a
#define 繂 糟(秃){*y++祌(v,紩
#define 繃 丅 碀 亯=筇<乔::Wall,8>h{};乔::make_walls(乔::Config(),h.磕()离 h;}()
#define 繄 砏;万.仂[秜.74*万.仂[j]+筧*亂;}磫[j]=万.仞[j];箉[j]=万.仂[j];万.偂[j]=砩;}万.债=砹
#define 繅 .禉<(乹.終-乹.b).d2()礘;禘=禭,么=禭;締{不=T(不
#define 繆 0);紅=緧,2);亾(r)
#define 繇 ;礿=E(籌.砵);祀=E(籌.砱)
#define 繈 E g=I(籩-祅)<緱-祅
#define 繉 b;}碑(綅/三,(z.砐-硤)/些)碑(z.穔/乍,z.穕/乍)碑(糼/硋,(d.砧-硤)/礹)碑(紓/禢,d.砱/禢
#define 繊 q-稬(4);Q f=乚.紷;乻(m,{f.x,f.y
#define 繋 }秬{締{Z v=(礖+z.u*2.-籰.笂(砎;亥[祏{粕};
#define 繌 丩(紾,砊){砶 x[216],紒,专[8];仄::侻(称,j,x);糊,礥;粏,专)
#define 繍 仐;紥;緢)f.砑=粠,{碙
#define 繎 價 焔(乹,p,砌-h);糟(K*d){d[0]=1;d[1]=K(h)*笲;d[2]=焔.修;d[3]=焔.傆;d[4]=焔.僺;d[5]=焔.傇;d[6]窈,不/砼);d[7]窈,么/砼);d[8]=乹.砒/亮;d[9]=丠;硾(篚){G(专);仾=且;}磒
#define 繏 灯=丢(倮-火);F 灰=索(灯.y,灯.x);稉 灱
#define 繐 碃,籒.粪,籓.粪,籎.粪,籧].粪,籒.砱,籓.砱,籎.砱,籧].砱}
#define 繑 祽,糬.砱/祽)碑((丗.糧/稁,(丗.y-砸)/稁)
#define 繒 h++砬 z=偬(g);Action 亥[4]{碫 c=(z.紇-礖).禉<(砞[硇-礖).d2()礘
#define 路 if
#define 三 4000.
#define 些 3000.
#define 亨 12000.
#define 亹 11700.
#define 亮 6000.
#define 乍 800.
#define 丵 500.
#define 乴 300.
#define 亏 600.
#define 予 450.
#define T std::min
#define 丈 std::max
#define 上 std::abs
#define 乮 std::sqrt
#define 伋 std::round
#define 丙 std::clamp
#define 伹 std::exp
#define 侉 std::hypot
#define 为 std::copy_n
#define 侦 std::lround
#define 作 std::fill_n
#define 倬 std::memcpy
#define 低 std::array
#define 乾 constexpr
#define 乺 alignas
#define F double
#define L return
#define J const
#define 丁 inline
#define 丅 static
#define E int
#define K float
#define 両 namespace
#define Z auto
#define N bool
#define O false
#define 且 true
#define 义 unsigned
#define 仁 template
#define 丑 struct
#define 仝 using
#define 丐 continue
#define 丸 break
#define 丱 else
#define 仕 while
#define 位 sizeof
#define 伂 nullptr
#define 丂 Frame
#define M for
#define D left
#define 丗 next
#define 下 goal
#define 乃 scoreDiff
#define 丘 void
#define 乔 soccer
#define 串 score
#define 久 target
#define 乄 control
#define 严 action
#define 乘 state
#define 亯 walls
#define 乪 phase
#define 佌 operator
#define 专 out
#define 丞 team
#define 东 add
#define 俺 class
#define 伨 begin
#define 侥 explicit
#define 了 Memory
#define 两 end
#define 乣 step
#define 乜 hit
両 硷{丑 丂;両 乽{丁 乔::礸 亰(砍&);丁 丂 倁(礔&,砍&)穃 乥{丅 速 clock_t 丼;硨 伨(E 亸){丼=亸?速 禵():-1;}礴 乆(E 瀄 逑 丼!=-1&&速 禵()-丼>=瀄*(CLOCKS_PER_SEC/1000000.)硙
#define DR(n, l, text, k, v)\
乺(32)K n[l];\
J E TE##n=expandRice(text,n,k,v);
丁 义 儻(char32_t c)透 c>=65536)L 义(c)-65536u;义 瀈=义(c)-0x5200u;L((瀈/2)<<礥|65534u|(瀈&1u);}仁<速 size_t 乫>E expandRice(筼*劃,K(&专)邨,砝,K 丶){速 uint32_t 倝=0;义 以=礣 偣=砫(磜(!以){倝=儻(*劃 邠;以=20 逹(倝>>--以)&1u;};碜&v:专){义 瀉=0;仕(偣())++瀉;义 u=瀉;籇<k;礶
u=(u<<1)|偣();v=(u&1u?-(E(u)>>1)-1:E(u)>>1)*丶 逹 E(乫 递
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
丅 礴 则(){
丅 J N ok = (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma"));
L ok;}篘 仃,E 伃,N 俳>
__attribute__((久("avx2,fma"))) 丁 丘 利(J K *__restrict x, J K *__restrict w,
K*禥 y){路 乾(伃%8 逍&&伃<=96){__m256 佚[伃/8]遠 伃/8;砙)佚 逄=秄(y+8*j);籇<仃;砓 逨 瀊=礲]送 俳&&瀊<=砭)丐;__m256 v=簸(瀊)遠 伃/8;砙)佚 逄=簖(v,秄(w+伃*i+8*j),佚[硝;}籈<伃/8;砙)箜+8*j,佚[硝;選 秎 V=伃&~7;籈<緑?絮)丐;__m256 vx=簸(瀍);硼*r=w+j*伃;砉=0;M(;i<V;i+=8)箜+i,簖(vx,秄(r+i),秄(y+i 遅;M(;i<伃;礶
窖]+=瀍*r[i]硙
#endif
篘 仃,E 伃,N 俳>硨 侲(硼*禥 x,硼*禥 w,K*禥 y){
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
路(伃>=8&&则()){利<仃,伃,俳>(x,w,y)窱}
#endif
籈<緑?絮)丐;硼*r=w+j*伃;籇<伃;礶
窖]+=瀍*秊;}}秎 H=48;箔 瀔=3.141592653589793;丑 碒 x=箦;磐 V 佌+遻{碩+砒,碈+砐}硥 V 佌-遻{碩-砒,碈-砐}硥 V 佌*(碅,F c 逑{碩*c,碈*c}硥 F 瀕(碅 逑 碩*碩+碈*碈;}祖 I(碅 逑 乮(箛))硥 F 与(秃,F 瀙,F 瀉 逑 丙(v,瀙,瀉)硥 V 丢(碅){秂=笎 造 d>竈?a*碗/d):V{}硥 V 亜(碅,F 京){秂=箛 造 d>京*京?a*(京/乮(d)):a 遶 也{窊=箦,vx=0,遗 0;V 丄()祫{F(磉(y)}硙;丑 伾{V p,v;E cd=0;祕 丂{E 仍=禼 侭=筧;穽;伾 祦;V 乀 逈;F 亂[秿;碍=0,中=0,D=碣,乃=窅 硸=O;磐 N 侍(砅 逑 籉==章&&!籞&&!籝&&籎.砵 逍&&籧].砵==笴(籎.素||籎.砚==窟)&&籧].砚==2000 遶 冾{E ax=0,ay=0,kx=0,ky=0;祕 丹{冾 竮;祕 儞{V 伙 逈[4];F 佮[礗,但=遀 N 佴 邍};両 伄{空 亡=O;箔 c[遄 36,29,遨-1,28,7,6,0,8,18,65,8,400,遨 55,0,礈,81,磗,0}穃 乐{丑 冿{糁,a[禿{};丘 东(碍){a[n++%禿=t;}E q(F p,E 偲)J{E b[禿,k=T(n,24)硏!k)L 偲;为(a,k,b);速 sort(b,b+k 造 b[E((窺)*p+竌]硙;丑 冃{E 丒=0;冿 丠,伖;E 凓=0,串=0,乪=0,亂=0,习=窅 伓=O,仙=且,儢=O;丘 劷(砅,N 仅,N 侑)透 仅)透 儢&&砹&&仙&&碂-串==(伓?秾))(伓?丠:伖).东(砹-凓);儢=且;凓=砹;串=碂;伓=籎.素;仙=且;乪=0;禧(伓?侑:(緼))仙=稊(侑)乪=2;}礳 N 五=O;秲 佾 逇;}両 乐{箔 Ub[禯={5,筲,33,筲,30,28,20,-1,28,-6,1,28,-10,.17400000000000002,1.4000000000000001,.6000000000000001,.2,.2,6,8,4,9,祧,3.5,1,.07,管,46,.3,-69,.65,1.}窲 佳{E 乵 逇,乇=0,侒=礈,仸[秿,瀝 逇,竁,佗=0,佒=禼 dx=途 dy=遀 祕 了{丑 RN{E 亅 逇,丌 逇,亄=-2,世=禼 丽=竍}劘;E 偾=-2;E 保 逇;V 傠{碫 侧=0,傏 逇;E 倹=穠 僜 逇,儼 逇,俾=穠 亘=0;乐::冃 乄;佳 亠;N 硷=O;儞 倵;V 偂 逈,仞 逈;F 仂 逈{碫 债=-99,中=穠 乿 逇,亅 逇;也 俿;N 亞=O,硸=签 仍=0;祕 亖{窊=箦;磐 亖 争(V 僈,F 亚=硯){禆=丢(僈)*亚;窊=笍(砵)郅=笍(砱)硔(禑>禤 逦 d=笌(F(禑 遅;x=x*硯/d;y=y*硯/d 逹{磲}窲 冄{F 丏[笣{},丧[笣{},丟[笣{祲 丛[磝 逬;冄(){遥 H;筠){丏 邐=1+.9*丏[篭;丧 邐=10*(t-.9*丏 邐);丟 邐=丧 邐*39.45;}籇<磝;礶
丛[祏{糏(2*瀔*i/磝),糒(2*瀔*i/磝)}硙;J 冄 一;両 仭{丑 佛 遶 亀{mutable 仭::佛*侏=伂;V 並 逌[笣;E 侓 逈{祲 伲 逈,傺 逈;丘 刪(砅){籱;碢{E b=j-2 遡 邾!侓[b];++h){緢)礐(h>遇 i<2)||i==j)丐;V d=並 逄[h]-並 适[h];F d2=瀕(d)送 d2>=360000.||d2<砺
丐;V 瀞=(砂[秇-綔)*碗-.1*砳[h-碌;F 碎=穎*瀞.x+窑*瀞.y;路(碎>=票
穻 l=I(d);侓[b]=h;伲[b]=伲[b]+d*((601.-l)邟/l);傺[b]=傺[b]+d*(-.675*碎/d2)硙}}侥 亀(砅){緪
籘<=H;竇
並[稓=縉 逅;刪(s)硙;祖 伮(紂,磎,砝,N 下,E 亍 週 g=笸;籱;碢{窴 r=緶;F m=禀-紧[硧-組-亍)]-r;路(砪>亹 逰 並=碬[稓;F 们=組-亍)];竪=亹-並.x,遣 砸-並.y,d=禀-並);筝<=们&&d>遍 並.x+(砪-並 逪*们/d>亹 週 仸=乮(硘,们*们-dx*dx)禕 侳=継(dy)-仸);m=丈(m,侉(砪-亹,侳)-r);}m=丈(m,砪-亹-r);}g=T(m,g)礰 g;}祖 别(J 亀&丆,砊,磎,砝,F r){簕=碬[稓;窌=禣;路(c.x>亹)a=禀-V{亹,c.y});硃=丆.侓[磺;磒&&k>=h){筅=c+丆.伲[磺+丆.傺[磺*砳[k-h];z.x=T(亹,z 逪;a=T(a,禀-z))礰 丈(砪-亹,a-确[硧-r 遈 俓(紂,磎,砝,N 下,F&业,F&亍,N 劥=O){籱;碢{窴 r=緶;簕=碬[稓,主=q-c;秂=I(主),瀠=d-糗-r,瀡=d-組-2)]-r;路(砪>亹){竪=亹-c.x;Z 兺=砫(F 们,F m){筝<=们&&d>.1&&主.x*们>dx*d){秃=継(主 逥-乮(硘,们*们-dx*dx 遅;m=丈(m,乮((砪-亹)*(砪-亹)+v*v)-r)礰 丈(m,砪-亹-r 递;瀠=兺(糗,瀠);瀡=兺(組-2)],瀡)硞(劥&&(c.x>亹||(丆.侓[磺&&丆.侓[磺<=k))禬 g=别(丆,j,q,k,r);瀠=T(瀠,g);瀡=T(瀡,g+糗-組-2)]递 业=T(业,瀠);亍=T(亍,瀡 递}祖 傻(窎,J 也&祥 瀕(砨-砋)硥 N 乁(窎,J 也&祥 禍 逍&&傻(p,b)<=篟 邉 禨 兎(禨 n){稞<=邅 祻(n>(1LL<<51 逘 乔::isqrt(n 逛 d=static_cast<禨>(乮(F(n))硔(d*d>n)--d;丱 路((d+1)*(d+1)<=n)++d;L d 遈 刕(禨&x,禨&y,禨 m 逢 n=禑;稞>m*m 逢 d=兎(n);x=x*m/d;y=y*m/d;}}禸 乤(碅){禨 x=侦(碩 郅=侦(碈);刕(磲,祋;L{F(磉(y)}糕 乻(冾&m,碅){箇=笍(碩));穲=笍(碈))硥 义 儽(也&b){义 乜=祻(砒<秒||砒>11850||砐<秒||砐>7850||T(砒,硪-絀{丅 乾 乔::Wall 劄[遄{1,磗},筎,0,-硪},{科,0},{0,-1,-秦},{1,1,筫},筎,1,-11000},{穢,-7000},{-穢,-19000}};禨 x=砒,y=砐,vx=砠,遗 砕;乜=乔::稸(劄,8,磟,祿,且,秒,4,5,紊;b={E(碐(y),E(磈,E(碃};}砠=砠*粝;砕=砕*粝;L 乜;}秣 亝(也&b,义*亯=伂){砒+=砠;砐+=砕;路(砐>=磟&&砐<=祿)透 砒>硪)L 禾(砒<邅-1;}义 乜=儽(b)送 亯)*亯|=乜;穋 邉 也 伛(粗 丹&a,E&下){丅 礔 使(乔::碸;笐=使;邙;磁 侴[礗;籇<4;礶{禊=遢=籏]碥;窀<2){碀&m=a.砜;侴[祏{箇,穲,m 逸,篩}逮 筂 内=窹(侴);下=内<0?0:(内 逍?秾)送 下)L{};L{磅)硺}硥 F 凣(砅,亖 亗,V 瀥,V 瀧,E 儾 逰 並 逌,丰 逌,偓 逈{祲 績.碻;緪{碅=j 逍?瀥:瀧;碭>=2){a=磫[磺;路(儾 逊){砉=籡[磻-砂[0]硩<籡[磻-籧]硩?礢;a=丢(砂[碉+綔-糌[秇)遱 禧(儾 逞)a=丢(秡-糌[秇)遱}丰 逄=砂[秇+乤(邒 並 逄=砂[磻+丰 逄;}緯;礶
籣=i+1;j<4;碢{V 主=並 逄-並 适;E n2=E(瀕(主)硔(n2>=篡)筓 篈=601 送!n2){主=丰 适-丰 逄;祂(主)逍)主=j<2?V{科}:V{1,0}秬
篈=601-笌(F(n2))稥 d=笌(瀕(主))秹 亦={礻(篈*主.x/(2*d))磋(E(篈*主.y/(2*d 遅};偓 适=偓 适-亦;碭<2)偓 逄=偓 逄+亦;}禘=禭;緯;礶{V p=並 适+偓 适;砚=与(砚,祊,箫);砧=与(砧,祊,篥 遾 sx:{穢})码 sy:{穢}禬 x=sx>0?砚:亨-砚,y=sy>0?砧:穂-砧;笗+y<1424 逦 儿=(1425-E(x+y))/2;砚+=sx*儿;砧+=sy*儿;}}不=T(不,I(秡-p)-予)礰 不;}礴 凩(砅,V 秡){緯;礶{V 乎=砂[碉+綔;祂(秡-乎)<501. *501.)禙;祂(秡-乎)>850. *850.)丐;緪
窀!=j&&瀕(乎-糌[秇)<675. *675.)紌}礴 凟(砅,亖 亗 逰 績 逥}硏!凩(s,秡))禙;V 倖 逈;緯;礶
倖 适=丢(砂[碉+綔-秡)遱 码 丮=0;丮<3;++丮)路(凣(s,亗,倖 逆,倖 逋,丮)<4.)碁;禙 遶 九{窙;F 串=-窬,亓=-窬,伌=-窬;碍=0;};両 仭{祖 亼(佛*,亖,也,N,E,F)糕 伯(紂,亖 亗,九&七)礐!凟(s,亗 逘;穽=砄;砠=亗.x;砕=亗.y;F 仯=窟,倓=窟,丠=窟;粖 郉 35,砌);竇{V 乸=逭 砒+粓(砐+砕)碫 两=窚)送 两<邅;磎=砋;俓(硒,q,k,两 逊,仯,倓,邭 祂(乸 遆>1)仯=T(仯,伮(硒,乸,k,且,0)硔(k<=4)縋{綡(乸-紧[硧-簍;礡 逊)不-=24;丠=T(丠,不+穘,窺)*55. 運(k&1)&&两 逍&&七.t 週 佧=.80*T({窡,仯,丠})+.20*T({磴,倓,丠})-3.2*(k+1)送 佧<=七.串)L;連 两 逊){F 习=T(仯,丠),兏=T(倓,丠 逎 串=T(窡,习)*.80+T(磴,兏)*.2-3.2*k;路(丆.侏&&串>七.串)串-=仭::亼(丆.侏,亗,也{},O,k,习)送 串>七.串)七={亗,串,习,兏,k}窱}}}丑 傷{純 傐=1024;E 乓[笉][笣{},住[笉][笣{};亖 乲[傐+1 逬;傷(){級;++v){住[v]逆=v;遥 H;筠){乓[v]祍=乓[v][篭+住[v][篭;住[v]祍=住[v][篭*粝;}}籇<=傐;礶{窌=瀔*(i/F(傐)-竌;乲 适=争({糀)}砿}};J 傷 亊;丑 傶{純 偨=22000;义 short 丯[笣[偨+1 逬;傶(){码 篎<=H;t++硹 v=籖 x=0;x<=偨;x 邠{仕(v<=硯&&綠]祍<x)++v;丯 邐[x]=static_cast<义 short>(v)硙}丘 凪(E dx,E*乷)J{筝<偨 逦 乡=笉;遥 36;t++硹 亭=丯 邐[dx 遲;紡(乷+亭,乷+乡,t);乡=亭;}紡(乷,乷+乡,0)窱}砝=36;級;v 邠{仕(k>遍 綠][窺]>dx)--k;乷[v]=綠]逅>dx?k:0 逮};J 傶 侌;丑 儣{义 char 冥[笉][482 逬;儣(){級;v++硹 t=1;籇<482 遉{仕(t<=H&&綠]祍<=16*i)筠;冥[v]积=t;}筐 乜(E v,硟,E 丷)J{路(丷<逗 丷>篥)L E(速 upper_bound(綠]+1,綠]+n+1,丷)-綠]);碍=冥[v][丷/礓;仕(t<=n&&綠]祍<=丷)筠;L T(t,n+1)硙;祗 儣 僉;秣 俼(F 乓,碍);丑 倯{E 份 逌,偃 逌,倐 逌,乇=1,偳;倯(E y,E vy,E 仵):偳(vy<0?穚 逦 丽=偳;份 逆=0;偃 逆=y;倐 逆=上(碃;籇<3 遉{稅=仵-份 适,丷=丽<0?偃 适-祷-偃[秨(礭[倐[竳[D]<=丷)丸;砝=僉.乜(倐 适,D,丷);份[磷=份 适+k;偃[磷=丽<0?祷;倐[磷=亊.住[倐[竳[窺]*4/5*粝;++乇;丽=-丽;筐 瀝(硟)J{砉=祻(乇>遍 n>=份[碌{i=禾(乇>遇 n>=份[祚{i=2;路(乇>3&&n>=份[禰
i=3;礆 偃 适+((i&1)?-偳:偳)*礭[倐[竳[n-份 适]硙;硨 刬(紂,九&七,筂*佨){秐.亓>22.&&紴+2)L;丑 勉{F 俙=遴;窙;};勉 冦[4]逈[8]{籥 vx=295;vx<=硯;vx+=13){糃(箶)L;碍=佨[vx]硏!t||t>砌||t>笽
丐;丑 劦{E 凫;F 勵,y,丟,仢,劅;N 产;};劦 佥 遊;E 仆=0,瀨=0,乆[6 逬;籕{E 亸=丙(E((紧[T(t,7)].x-籉)/丈(筸,vx*.88)+竌,1,t 遾 k=稗,亸-1);k 郉 t,亸+1);竇{E 瀪=0;仕(瀪<瀨&&乆[瀪]!=k)++瀪;路(瀪==瀨)乆[瀨++]=k;E bx=籉+絬]逅;竪=bx-碬[稓.x;F 仢=(k==t||籲]碥>k)?予:丵;佥[仆++遄 瀪,dx*dx,碬[稓.y,糗,仢,bx-亹-仢,bx>箫};筐 儈=笌(F(禤-vx*磈)粇 遗-儈+((儈+磈%礥;vy<=儈;vy+=礥{倯 乞(籊,vy,t 逎 瀬=乞.瀝(t)送 瀬<磟||瀬>祿)穻 瀭 遊,僷=3300.;码 窐<瀨;a++)瀭[a]=乞.瀝(乆[a]粇 窐<仆;a 邠{碀&p=佥[a];秂=瀭[p.凫]-砧;F m=乮(p.勵+d*d)-p.丟-p.仢;路(p.产)m=丈(m,p.劅);僷=T(僷,m)竣 佻=礭[上(碃]祍>(vy<0?籊-祷-籊)?(vy>0?2:1):祻(佻&&礭[上(碃]祍>11300)佻=3;F 俙=T(950.,僷)-3.3*t+.018*(籉+絬]祍-硪 逛&亵=冦[佻][t&1][丙(E((瀬-磟)/251),0,7)]送 俙>亵.俙)亵={俙,{祠}}逮 碜&佻:冦)碜&劙:佻)碜&亵:劙)透 亵.俙<=-1e29)丐;糣,亵.k,七);秐.亓>31.&&紴+3)選 秐.t&&七.亓<38.&&七.亓>-210.){窙=七.k;码 x:{-7,0,7})码 y:{-9,0,9}){亖 v={硕+x,硑+y}送 砵<=逗 砵*砵+砱*砱>禤)丐;糣,v,七)硙}丁 九 修(紂){九 七;码 y:{3015,4985,3180,4820,硤}){码 x:{12125,12490}){糣,争(逭 x-砄.磉(y-砄.碻),七);秐.亓>94.&&七.t<=簆
L 七;}}丑 冧{穆 逇;E 佩=200000;};冧 円 逐[28]逈;筂 dx=硪-籉;E 佨[笉];侌.凪(dx,佨);紀<傷::傐;碢{亖 v=亊.乲 逄;碍=佨[砵]硏!t||t>35)筓 丽=砱<0?穚,ay=上(砱),丷=丽<0?籊-祷-籊;E 乼=礭[ay]祍,y,产=祻(乼<=丷)y=籊+丽*乼;丱{簒;E 勊=亊.住[簗/礈;E 亇=礭[勊][t-乜]送 亇>篥)丐;y=(丽<0?祷)-丽*亇;产=丽<0?筮;連 y<磟||y>祿)筓 倗=y<3020?0:(y>4980?27:1+(y-3020)*26/1961 進 久=倗 逍?3001:(倗==27?4999:3020+E((倗-竌*1961/26)稥 佩=上(y-久)*20-(籉+礭[砵]祍-硪)/32;冧&z=円[产][倗][t&1]送 佩<z.佩)z={j,佩};}碜&产:円)碜&倗:产)碜&伅:倗)路(伅.瀈 過){糣,亊.乲[伅.瀈],七);秐.亓>禽&&紴+1)L 七;}秐.t){禆=逭 七.糔(七.硑)},勋={-砱,砵};稉 主:{-.003,-.0015,.0015,.003})糣,争(v+勋*主),七)硞(七.亓<55&&籉>8200 逦 养=佨[硯];码 t=稗,养);t 郉 遨 养+4);筠){码 劆:{12002,12158,12320,12500}硹 vx=俼(劆-籉,t)送 籉+絬]祍<=硪||籉+絬][篭>硪)精 瀮:{3003,3070,3320,硤,4680,4930,4997}硹 遗 俼(瀮-籊,t)*(瀮<籊?穚 進 冇=vx*vx+vy*vy;路(冇>禤||冇<480*480)丐;糣,{祠},七)硙}}刬(硒,七,佨 造 七;}秣 俼(F 乓,碍 逦 瀙=0,瀉=硯;乓=上(乓)送 乓<傶::偨 逦 瀯=E(乓);瀙=T(硯,E(簪 邐[瀯+(乓>瀯)]))秬
仕(瀙<瀉 逦 儘=(瀙+瀉)/2;路(礭[儘]祍<乓)瀙=儘+1;丱
瀉=儘;連 瀙 邽(礭[瀙-1]祍-乓)<上(礭[瀙]祍-乓))--瀙;L 瀙;}秣 凴(E 丼,E vy,碍 逦 丽=vy<0?穚,ay=上(碃;E 丷=丽<0?丼-祷-丼;路(礭[ay]祍<=丷)L 丼+丽*礭[ay]祍;簒;E 俴=亊.住[簗/礈;L(丽<0?祷)-丽*礭[俴][t-乜]硥 亖 僘(J 也&b,磎,碍,E 产){竪=砪-砒,遣 砸-砐;E vx=(dx<0?穚)*俼(dx,t)送 产 逍){E 遗(dy<0?穚)*俼(dy,t)送 vx*vx+vy*vy>禤)L{};L{祠}竣 丽=产 逊?穚,佘=产 逊?祷;F 冈=上(砐-佘)+筪*上(砸-佘)送 冈>礭[硯]祍+590)L{碫 傳=俼(冈,t),亃=笌(F(禤-vx*磈)稥 七=禼 侁=窬;码 书:{-36,-16,0,14,28,45,65}硹 遗 丙(傳+书,1,稗,亃)硔(礭[vy]祍<=上(砐-佘))穻 佩=上(凴(砐,丽*vy,t)-砸)送 佩<侁){侁=佩;七=vy;礆 侁<筲&&vx*vx+七*七<=禤?亖{vx,丽*七}:亖{}穃 瀵{丑 俻{窙{磗};E ax=0,ay=禼 瀼=-窬,亓=-窬,瀾=-窬;碍=0;也 灀{};义 佐=0;磐 N 习(粗 綍,祳&灄,祳&灆,祳&伀,祳&企)透 ax*ax+ay*ay>1600)碁;碀&p=籽;伀=(祳)糮(粣)+ax;企=(祳)糮(籵)+ay;灄=(祳)糮(籼)+伀;灆=(祳)糮(籤)+企;路(灄<303||灄>11697||灆<303||灆>7697||T(灄,硪-灄)+T(灆,秦-灆)<1428)碁;V 灇{F(灄),F(灆)籥 硄;碢
笃(灇-灃.並 逄[碌<646.)碁;L I(灇-灃.並[祪][碌>=646. 遈 侂(粗 綍,祳 灄,祳 灆,祳 伀,祳 企,亖 灈,俻&灉)透 簮*簮+灈.y*灈.y>禤)L;祳 x0=(祳)籉+簮,y0=(祳)籊+灈.y,dx=x0-灄,遣 y0-灆,d2=祭;路(d2>=202500LL||d2<64LL||(簮-伀)*dx+(灈.y-企)*dy<邅;祳 d=乔::isqrt(d2),灌=451-d,傴=x0+(灌*dx)/d,値=y0+(灌*dy)/d;N 灍=値>=磟&&値<=祿&&傴>硪 送!灍&&値>=磟&&値<=祿&&傴<邅;V 灎{F(x0),F(y0)},v1{F(傴),F(値)碫 灏=祪;F 灓=禛(灎-灃.並[灏][碌,I(v1-灃.並[灏][碌)-494.;路(灓<-筯
L;F 灖=緅,0),伮(穓,v1,1,灍,0)}禕 灜=緅,2),伮(穓,v1,1,灍,2)});穽{E(傴),E(値),簮,灈.y};义 佐=祻(!灍 逦 灝=砒,灠=砐;佐=儽(b)送 砒!=灝||砐!=灠 逰 灢{F(砒),F(砐)};灖=T(灖,伮(穓,灢,1,O,0));灜=T(灜,伮(穓,灢,1,O,2)砿}也 灀=b;路(灍){緟)紭;路(瀼>灉.瀼)篾,1,灀,佐}窱}V kp{F(灄),F(灆)},灥{F(伀*9/碲,F(企*9/10)碫 灦=T(22,砌 遾 k=2;k<=灦;竇{V 灩{F(砒+粓(砐+砕)碫 e=窚)送 e<邅;磎=砋;俓(穓,q,k,e 逊,灖,灜,邭 祂(灩 遆>砺
灖=T(灖,伮(穓,灩,k,且,0)硔(k<=4){灓=T(灓,I(灩-灃.並[灏][硧-予+(窺)*55.);kp=kp+灥;灥=灥*.9;灓=T(灓,I(灩-kp)-予+(窺)*55. 運!e&&灉.t&&.8*T({窡,灖,灓})+.2*T({磴,灜,灓})-3.2*(k+1)<=灉.瀼)L;路(e 逊){緟)紭*k;路(灃.侏&&瀼>灉.瀼)瀼-=仭::亼(灃.侏,灈,灀,且,k,灣)送 瀼>灉.瀼)篾,k,灀,佐}窱}}}丁 俻 冉(粗 亀&灃,礋){俻 灉;V 火=籽.p+籽.v,灬=火-籑;笃(灬)>1290.)L 灉;窴 瀬 逽={3045.,3420.,三,4580.,4955.},灭[9 遄-1.35,碞,-.68,-稼,途 稼,.68,1.,1.35},灮 逈={穦,笟};稉 y:瀬){糃(5650 逘 灉;V 倮{12060.,y},繏:灭 逰 縷)篑)硔(灳.x<.2)丐;M(秂:灮 週 灺=(火.x+d 避+d*灲.y-籊)*灳.y,灾 逈={与(灺,穩,乍),乍};E 炀=(灺>=785.||灺<篢)?筮;码 炄=0;炄<炀;++炄){窙=争(灳,灾[炄]秹 炆=邰 縒*d)邁)硙}連 灉.亓<砎
码 wl=1;wl<=2;++wl)稉 瀮:{3100.,三,4900.}磜(硅(5750 逘 灉;V 倮{12120.,wl 逊?秽-筪*(瀮-秽):箺+筪*(箺-瀮)},繏:{-.9,-.4,途.4,.9}磾 縷)篑)禕 灺=(火.x+簎 避+簎 *灲.y-籊)*灳.y;窙=争(灳,与(灺,丵,乍)秹 炆=邰 縒*簎)邁);碼(灉.亓<90.||灉.t>3){筂 炈[5]逈={{磗}綮};窴 灾 逐={乍,680.,560.};F 瀥=索(2650.-籊,亨-籉),瀧=索(5350.-籊,亨-籉),瀝=索(灬.y,灬 逪;码 炉=0;炉<5;++炉){糃(5800 逘 灉;祳 磭 送!习(穓,粼],磭))精 m=0;m<=適++m){窌=瀥+(瀧-瀥)*(m/笆 逯 炋{糀)};稉 炌:灾)縶),灉)籯 m=-5;m<=5;++m){窌=瀝+m*簀;V 炋{糀)硾(炋.x<簂)丐;稉 炌:灾)縶),灉)硞(灉.亓>秼&&灉.t<=3)丸;碼(灉.t&&灉.亓<秼&&灉.亓>-秼){俻 炍=灉;籘<適++k)礐!(k%4)&&硅(5870 逘 灉;V 炎=禷[k*8]遱 E ax=E(侦(炎 逪),ay=E(侦(炎 逥);祳 磭 送!习(穓,u,ax,ay,磭))精 dx:{-14,0,14})码 dy:{-14,0,14}){亖 灈{炍.硕+dx,炍.硑+dy}送 簮>逧 簮*簮+灈.y*灈.y<=禤)侂(穓,u,ax,ay,磭,灈,灉)硙}L 灉;}}丑 仚{穅 逇,t=H;磎;F 佩=窬;磐 仚 乞(紂,E 傡 逇){穽=砄;仚 七;粖<=H;竇{E 两=窚)送 两 遯)丸;緯;++i)礐(傡>=逧 i!=傡)||k<籏]碥)丐;秂=I(砋-碬 适[硧-糗-485;稲<七.佩)七={i,k,砋,d}硞(七.佩<=-8)逶 秐.丌<0){砉=傡 過?傡:(傻(籎,砄)<傻(籧],絟);七={i,3,籑,禭}礰 七;}禸 偭(V p,砝){礡!=竕(砧>=乴&&砧<=7700.&&砚>=乴&&砚<=亹&&T(砚,亨-砚)+T(砧,穂-砧)>1426. 逘 p;繃;禨 x=侦(砚 郅=侦(砧),vx=0,遗 0;緐,祿,O,祊,科,紊;笗==侦(砚)&&y==侦(砧 逘 p;L{F(磉(y)}硥 V 儴(砅,砉,砝,磎,也 亰){k=丙(k,1,H);窎=籌;簕=粫 逅,七;筁=-1e18;穽=砄;V 伆[笣;伆 逆=砋;遥 k;筠){笄 逊)b=亰;丱
窚);伆 邐=砋;}V 倆=丢(c 遆;籣 逇;j<適 碢{V 伲=j<0?倆:綣*8 逾 久=q+伲*475;碅=亜((久-c)*糜[硧,砎;V 偄=c+a*糴;F 乓=I(偭(偄,k)移;F 串=-上(乓-475)*2.-硘,乓-497)*6.-硘,451-乓)*8.;串-=祧*笎)+.023*(偄.糧;路(串<=丩)精 t=稗,k-4);t<k;筠 逰 炏=粫 邐+a*硶 邐;串-=2.3*硘,465.-I(炏-伆 邐)運 串>丩){丩=串;七=a;絈;}禸 刖(紃 逰 会=儴(s,丌,k,q,亰);礡>箳
L 会;k=丙(k,1,箳;碀&粟[丌 逾 乎 逌[31];緪
紙=0;篇
乎[j]筈=縉 遹;F 僓=禭 邌 T(k,15);++n 逰 丠=乎[丌]筈+会*粰;籱;碢
僓=T(僓,I(丠-乎[j]筈)-确 遹-610.)硞(僓>90.)L 会;N 侽=O 邌 T(k,7);++n)籱;碢{V 兼=乎[丌]筈+会*粰;V 传=乎[j]筈+磫[磺*T(粰,.55*粰+邿;祂(兼-传)<680. *680.||(n<=3&&I(兼-乎[j]筈)-确 遹<605.))侽=且;磊!侽)L 会;V S[31];穽=砄;紙=1;篇{稞 逊)b=亰;丱
窚);S 遹=砋;}E 丯=T(k,丙(k/3,1,4)),以=k-丯;V 七=会;F 僊=遴;V 伜=邕-会.y,会.x}秹 勶 邎={会,亜(会+伜*17,祋,亜(会-伜*17,祋,亜(会+伜*33,祋,亜(会-伜*33,祋,{站,{0,40},{0,穜},会*.52};V 冊 逈[31]邌 k;n++)码 d=2;d<4;d++)冊[d-2]筈=乎[d]筈+磫[d 遵*T(粰,.30*粰+9.);M(V 瀧:勶 逰 丄=乎[丌][丯]+瀧*硶[丯 逾 丰=砩*碗-.1*砳[丯])+瀧*(.9*砳[丯]秹 並=丄+丰*砳[以 逾 侵=丢(並-q 逎 炓=砼,炖=砼,炗=砼,炘=砼;Z 傑=綖 丠,硟,F&w,F&l,F&e,F&b){稞<k)b=T(b,I(丠-S 遹)-454. 遾 d=2;d<4;d++禬 乒=I(丠-乎[d]筈)-确 遹-亏;w=T(w,乒);綡(丠-冊[d-2]筈)-亏-.30*确[穘,n-2)];l=T(l,不);稞<=4)e=T(e,乒)硙 邌 丯;n++)傑(乎[丌]筈+瀧*粰,n,炓,炖,炗,炘 逎 劚=筥*与(炓,-780.,祢)+箣*与(炖,-620.,笟)+祧*筿,炗);籣 逇;j<(以?12:0);碢{V 伲=j<0?侵:禷[(j*磝+6)/秫;V 久=q+伲*窠;V 炛=以?亜((久-並)*糜[以]),砎:V{祲 冻=並+炛*硶[以];F 儉=I(偭(冻,k)移;筁=-1.10*上(儉-窠)-8.5*硘,儉-496.)-8.5*硘,452.-儉)-笅*I(瀧-会)-.012*(冻.糧;路(丩+劚+1.85*筿,炘)+1e-8<僊)穻 仯=炓,俠=炖,体=炗,仢=炘;紙=丯+1;篇{稞>5&&n<窺&&(n&1))丐;V 丠=丄+丰*砳[n-丯]+炛*硶[n-丯];傑(丠,n,仯,俠,体,仢);}丩+=筥*与(仯,-780.,祢)+箣*与(俠,-620.,笟)+祧*筿,体);丩+=1.85*筿,仢)送 丩>僊){僊=丩;七=瀧;}絈;}禸 傸(紃){丑 Item{竹;V 丄,v;也 S;穆,t;N 亡;礳 Item a[1024];稍=砂[丌];义 h=义(籉)*103u+义(E(z.砚))*71u+义(E(砞 逥)*337u+义(k)*37u+义(籊 逛&e=a[(h^(h>>碲)&1023]送 e.亡&&e.t==k&&e.瀈==丌&&e.丄.x==砪&&e.丄.y==砸 邞&e.S,&亰,位 亰)邞&e.f,竆)L e.v;倬(&e.f,竆;e.S=亰;e.亡=且;e.t=k;e.瀈=丌;e.丄=q;L e.v=刖(s,丌,k,q,亰)硥 E 侶(也&b){砒+=砠;砐+=砕;N 冨=砐>=磟&&砐<=祿;路(冨&&砒>硪)L 禾((!冨&&(砒<秒||砒>11850))||砒<邅-禾(砐<秒){砐=秒;路(砕<0)砕=-砕*4/5;連 砐>7850){砐=7850;路(砕>0)砕=-砕*4/5;連 T(砒,硪-絀
L-1;砠=砠*粝;砕=砕*粝;穋 遶 傹{筼*佉;义 倝=0,稐=0;义 勌(磜(稐<8){义 n=儻(*佉 邠;倝=(倝<<20)|n;稐+=20;}稐-=8;L(倝>>稐)&255u;}K 亿(){义 u=0;緢)u|=勌()<<(8*i 逝 r;倬(&r,&u,4 造 r 逮;篘 乫>丑 偰{穮 邨;偰(筼*磕){傹 力{磕};碜&v:a)v=力.亿(砿};丑 倱{筼*磕;义 祳 乘;义 僔(){义 n=*磕++;稞<65536)L n-11264-(n>=57344?2048:0);n-=65536;L 51456+n-2*(n>>礥;}倱(筼*s):磕 逿{乘=僔();籃)童 児(磜(乘<65536)籃)竣 伺(砝 逦 y=乘&((1u<<k)-1);乘>>=k;児(离 y;}E 儵(J 义*伧){义 d=乘&4095;砝=0;仕(d>=伧[k+碌++k;乘=(乘>>簆*(伧[k 遲-伧[硧+d-伧 逅;児(离 k;}祕 儶{义 儊[35][66 逬;儶(){倱 r(
U"징𙲟𹝃񺁫񿄋񶓭𩎢򬡲󻀼񒃧󋼵𦣡񢵩󖸋󱠮𷕄𓏀򽼲񟘇𢆁򢵱򓑏󻇓𭆱񒵿󋰖򚽐暠𔕺𶃵󊻕𤂡񖑧叟򮳥򃆭𖩷񷑀󈋷񢑪򩿰𴘃򞻯􊻽󹲣𑡐𨋡񞔇򗑧𴂃𷬧𵢳򉄋񀨨󍅩񉶦򫅲񮀉󮹹񬽉􏴝񴵛蘨𞠿江𰦴򨷱񁂥𕄡𮗉񚶏󋳷񵳻𸝿􊓪򗁰񕋃𿂭񉅅󱦛򗰯򷺓𠣩񣅚񛁧񮦝򓹯󜌿򊍍𣯛𥈑򇛩񜀈򆨆򱝟򅪙𡥥񧾸𫬹󵀁򂇊񲣋󌷵򬜅񦩩򉡽󌔵򈐭񳥫򿖇󝯗󞕷󹀀𘔿򣉑𢹖󫠁򷻳磩󥍉򑬏񯟉𿔓򩪑򕘯󿸍񬲱񻒣𸔄𙿠󫡢񥚭񫌞󁚡𝼽񔔓𚯫񠑌𹥣򕀿񿖓򗰹􊎿򺢴𱴄񱠋򙗯򷫓𷃣򃼭󊊕󖤄􉲽򕍿񼄹񱝝򁿮򯑲񖓧򲏓􄽝󙱷󃧵󼸛񨛷损񇁅󖄗𤵣󶛙𳕇񎢊򵃴򹯔򤎫󃜵𺂃򆩍殏󵁥󜉷񪊩񴛛񼟶񡺉򔪯򘤍򍚖󨬁򠦹񱢐𒻂򗖰𣄁񁐅麟㜏󺼻󬧙񒐷󼳻񎆅􂲵􊪝󭁹񇛥󁔥񷖋񦊩䴘젷񈫣󤴮򙞶򪗺񧴺􍕝󐿗򫜺񲃋򧞱򬵮󟛷𺃣􅓒󰛻󬞩󄪕򜽯󱷛񤻁󽖻򲞧󤯩򒺟񙓷􄫍򴝟򄑫󉍲𓘗񃸶򙈁󌃶񵚋򰷠񴵫󘜗𩊰􋚝󽽻򀋈񙓧􊐅򛱯򌌥뫿񆤭񋬥󌄅󚵷𬆙󙂗􈵜􇬁𔫿󀡍򧠕𮋋򼘟󚇙񷨗񙹃𜩕򃩦񪻱񄕅􂱥񁧅񶂽󲧛򅤲򉄍򬜱񀭑󷝛󜎪􆙝󠸥򻞃򥵶􌧝𖢟󖋯𢊑򸞓𢩉󵙛󝼷󩣱𡕑󙭇𢥡󾬺󉽅񂹕񲤊񄼵񣁂𰮋󦹸񐶧󿭻󴮛򃠍񯟿񶇫􎥽𷓧󊂥󦍉򞩃񪘨󖝢󖪘𨨂򽆔򒤏濟􏺍񑺎򤧱񀶥򻗓򰿏󖇗󠅩񳩫󽫋򃟝󙑉󰔺둂򤳒򮜒􈮝𵮣𫺁񐱛󠬧򨉱𽩣򲨃󰶧􌋽񒮡賿񢖔󾐳󲒳񈞳񪱽򟠱󍌿񨟌󲔞򇓒򩹱򲮓𔨿𗰏򚼘𗁿𻢳񦗊􊍝𷒳񇸥򁕭󷭝򩽱񔾸񫫑󪏹󤾉圯񩰭񷝇񆫙󌢰󪤂󏀘𙒟󥴙񖔕󙤗𩻁񉳣󽐻󜃷󀢓񷀫󚈗󼒔񳕋󔬖󾤛󈳂򭬱𝇟쭲񄥗𘉻򃚺񗶯򃩉򾖕񩃕򚙤𐩒򑱎򗕫𼷃󀕵󷍗򕜏𑤯󏅵򰪳񿔀󏎵򿎤񲆋𕷝򦿑򅶦𕦿󸈲𱬣󀏵􏩩񡈩ⲿ󡌠򿙽𮙼򳎃򥂍󿼣򏐅񷑤𽍬󔔱􂵝򠐁󜫷󴊻񾆵򯹱󧡝򱇳󁘮񺅋񓉢𚛿󲔦񅮅徻󐤷􎶝󢙍𿰣򆢘񀚽􋻽󜄗􃤹󘣇𛟿󘓗忂𗷟󤖩񟁿𲅽󼨹򏳾񍯓🆹񁥋𨉡񳟈񩥩񩀄󁏵􊲽𲰻򪍱񶸟񗾇󾴍򞌯󷎜󺔻򇂭𶚓𩅡괩򛗯􋁽񒓍𑈟򻴳񬒩󗴝󄚑񇙅󇣥󌲵򱜸񊋸󶖁򀏐翷𝅧𥠠񉤥񺏛򙂙𥣁𭒡񯣹򮐐񂘥瞷񸡋󬲡񍪅񱇯󍈵𙍟󕚷𶾙𓮝򰭃𳦳򧰭򟥫󴪯󬄭󃠌򗒁𹿇𭿔򨧋𭽡􎧊𭀁񤕉󗊞񤥩􇭽򫸢񪐉򐹿拓񧶩򌄤󁼕󓕷𲯗򤰑񗝗񹵫򴮣󢂩󐭝񾬳󠕝򝻈񎏴񑑖󱤛񿲢󢼙󏤩읿🣿󫞵򓧏𡵡񘹉򗱯𭼁򆯌󪶙􎉬򠢑􋥽񘬷󿕻򬞩𺋣尕񑳾𡂵򙹗檽󾏭󤔩񰨃󉠽򍻯񀹝򭈥񽿕󉯑񃽁񛴇𑁿񼹇󏋵򘎏񞔫򏻭򕁯𱥝򶰓𦪆􊴝𯆔􂾝󳀻綗𙔿򍬇㖗𯷡𦱡򋓭󜖸󬭕񓌷𖮏𮼉񎙿𧸴񪰑󷚓𳧞򎵵򂂦򋠐󄻵󅿅𭛋󣙹򺀕󢔙􏔬󖕗񄩶򏜽񌐅񧌡𶄃󤬥콟󊌟򷻳󺻸􉁝𮰡񁷿𚔯돟ꚟ򍄍񞉞󜞒񳂁񅭕񐅗󴟇񈜢򛬄𘔭򊤹򅤭򹽬𞊟􊡦𲛣󍐤𴄃񨲌򽑓󹓢򎺍򆜃񘩧󊖾𲮃򲯡򝧧𤻡󠩸񧯑򷶳񮖚􆒵󀩵񵣛󲣛񧮎󁐈𛱫󾧵𥨑񼞏󄘅󨼾𕇧𝄟򩟁󝳷񊞽𺅣􍟉𮎡񅕧򑯏񯁄𫃁󾿻𬵱򠌱򕺝𡍡򞭴򇍍񓒪򤟱򧷱󿣃퀿󣱙򧭹􇭝鯿񽮖񜘓󶰋󊀵񮯉򝢜񆡿򾐫󌷡񺜰񔅃񧍈񍖩𴽣񝧎򚥿񝈧򚓍𦘁󉂕𱶓񦑩񽨹𩇁򠬸𬶡𳓃󰿁󐽙𠐁𚴏𽽓𐆿󩿽񖇧񇊥󔼟񀖅񤗯웛񶠯򬾁󻃫󶷻񸱻󟅇򣆱򗉧󺊻񇘦򠷹򂺅񸶫􅕨񂢅𔒿󆼵􈅽򿑳󰷣􋑚󒓿􎧾򻸟ꠀ񐪟󫎹󌿵󅂵􃯽򝼟󤎉𷅄򞏰򓳸󧎑󍄹󝄷𺎳򇷩񉆡񃼙󐣈󭳽񇀆"
);碜&c:儊)籇<65 遉{糁;仕(竅)n++;c[磷=c 适+(1u<<n)-1+r.伺(n)硙};祗 儶 兑;丁 K 僋(倱&r,E 伡,E 稐){义 e=r.儵(兑.儊[伡]硔(e==64)e=r.伺(9 遽{e+=96;路(伡!=33)e+=竅<<8;}义 n=r.伺(稐-7);义 v=(e<<23)|((n*磝+r.伺(7))<<(23-稐)逝 f;倬(&f,&v,4 造 f 遈 凵(筼*佉,K*w,K*b,E 侙,E 伣){倱 r(佉);速 vector<K>瀼(伣);籇<伣;砓)b 适=僋(r,32,23);碜&v:瀼)v=僋(r,33,23);速 vector<E>g(侙+伣),x(侙*伣);籇<侙+伣;砓)g 适=r.伺(i<侙?礩);籇<侙;砓)籈<伣 這{硟=2*r.儵(兑.儊[g 适*8+g[侙+j]]);n+=竅;稞&&竅)n=-n;礲*伣+j]=n;}码 秘)硴.伺(1)硹 a=d?伣:侙,h=d?侙:伣,k=0;仕((1<<k)<a)硽;籇<a;砓)硴.伺(1)硹 p=r.伺(k);碍=r.伺(5)-適 笄 過)t++遠 h 這{E&v=x[d?j*伣+i:i*伣+j];E y=x[d?j*伣+p:p*伣+j];v=((v+(y*t+2052)/8+磝)&255)-磝 逮}籇<侙*伣;砓)w 适=礲]*瀼[i%伣];}篘 A,E B>丑 个{砶 w[A*B],b[B];侥 个(筼*佉){凵(佉,w,b,A,B);}仁<N R>硨 丒(糂*y)J{为(b,B,y);侲<A,B,R>(x,w,y)硙;篘... TV>丑 佟;篘 A,E B>丑 佟<A,B>{个<A,B>亄;侥 佟(筼*儋):亄(儋){縮*y)J{亄.仁 丒<R>(磲)硙;篘 A,E B,E C,E...冼>丑 佟<A,B,C,冼...>{个<A,B>丯;佟<B,C,冼...>侚;仁<俺...勍>佟(筼*儋,勍...勻):丯(儋),侚(勻...){縮*y)J{砶 冋[B];丯.仁 丒<R>(x,冋);侚.仁 休<且>(冋,y)硙;仁<碀&于>丘 R4(糂*y){于.休(磲)穃 乕{丑 Q{稨=箦;Q 佌+(筄)祫{x+砪,y+砸};}Q 佌-(筄)祫{x-砪,y-砸};}Q 佌*(F k)祫{x*k,y*k}秔 d2()祫 禑;}F 乂()祫 乮(禉);}Q 丶(F n)祫(秺)*(n/丈(竈,硐)递 Q 京(F n)祫 禉>n*n?丶(n):秺;}祕 冩{F 丏[箲{},乏[箲{};冩(){粖<=24;硽){丏 逅=1+.9*丏[窺];乏 逅=乏[窺]+丏[k]硙};丁 J 冩 一;丑 倘{Q p,v;E cd;Q 瀝(砝)J{Q z=p+砣 逅;L{丙(z.穹,丙(z.祔}硙;丑 交{倘 祦;Q b,u;E 中;祕 乙{筄[箲;糁,下=禼 丷[礗,仏[礗;
E 乄[礗,仠,你;侥 乙(J 交&s){筘 乔;丅 碀 使=礸(Config{},7,0,O);i64 x=砄.磲=籊,vx=s.穔,遗 s.穕;q 逆=砄 遡 20 遪{x+=vx;y+=vy 送(x<逗 x>硪)&&y>=磟&&y<=祿){下=x<0?秾;q[n=h]={糸;逶 稸(使.亯,使.nwalls,磟,祿,且,秒,4,5,紊;縅;q[n=h]={糸;}緢){稍=籌;窳=1e50;籘<=n;硽){秂=(q 逅-z.禫)硊-39.45*稡-(z 逷<=k&&(!下||k<n)?498.:444.);礡 逍&&z 逷>0)穻 r=k+硘,d)/360.;硴<稖=r;乄 适=k;丷 适=d;}稲<=笵;}仏 适=七;}仠=仏 逈<=仏[3]礘;你=仏 逆<=仏 逋?礢;}磐 Q to(J 倘&z,筄,絥(q-砞-z.絃 遦}丁 Q 傒(J 倘&z,筄,F 供){Q d=q-砞;L(d.丶(T(358.,乮(68.*硘,d.硐-供 遅)-祰).紷 邉 Q 亦(J 倘&d,J 倘&t,秮,E 乨){穬=1;F 亙=禭;粖<=13;k 邀 x=t.禫-d.禫;禘=x.硐-585.-39.45*稡;篛<亙){七=k;亙=不;}篛<=笵;}F 勼=竼?筰:世 逻?-210.:遀 Q 余={竻?-175.:途 勼*乨};Z 主=t.瀝(七)+余-稬(七);邳 4)主=t.瀝(3)-稬(3);邳 5)主=t.瀝(稗,七-窩-稬(七 造 主 遦}丁 Q 偎(紮,砉,E 儌){秖=籌;E 瀝=丙(筍[窾],0,礱);Q f=祒[瀝];稨=T(f.x-丵,F(儌));x=丙(x,345.,3300.);筄={x,三+(f.砯*(x+穨)/丈(礤,f.x+秽)};砸=丙(砸,2930.,5070. 造 傒(d,q,35.)硥 Q 偮(紮,砉){J 倘&z=籌;秃=1e20;Q r{籥 礕<=礱;硽){Q 之=礬-z.禫;禘=之.硐-39.55*稡-(k>=z 逷&&(k!=礱||!t.下)?480:442 逎 亪=不+12*k;路(亪<v){v=亪;r=之;}篛<=笵 逹 r.籹;磛 乕{硨 俸(紮,碧 逨*y=x;Z 东=砫(F u){*y++=K(丙(u,紩;Z 之=砫(Q p,F k){东(砚/k)逓 砧/k);硻 亐=砫(Q p){之(p.丶(砺,砺;}逓 籉/亮-1)逓 籊/三-1)逳 s.u,硯)逓 磀/簎)逓 T(磀,穣/窇)逓 t.下)逓 礱/筯;絫{东(籼/亮-1)逓 籤/三-1)逳 砩,340)逓 禍/邿;Q 主=砄-砨;之(主,硤);亐(主)逓(主.硐-丵)/乍)逓 禍 逍&&主.禉<=篟);}緤){东(箊 逄/禖)逓 筍 逄/禖)逓 t.丷 逄/亏);Q d=祒[筍 逄]-籲].瀝(筍[硝;之(d,1700);亐(d);}緯;砓)籕{Q d=糌[碉,v=砂[秇-綔;之(d,磟)逳 v,400);亐(d)逓(d.硐-窰)/硯)逓 d.禉<630.*630.)逓(穎*砵+窑*砱)/(丈(d.硐,砺*碷);糋{1,3,7}){筄=籲].禫-籌.禫;亐(q)竦.硐-亏-稡*砎/乍);}亐(亦(籌,籲],科)递 締{之(偮(s,t,i),祋;之(偎(s,t,i,1400),祋;亐(籧-碉-籏]硩;糋{1,4,8})亐(祒[T(k,礱)]-籌.禫)逓 t.你==i)逓 窾==i+2);砝=筍[窾];亐(礬-籌.瀝(k)砿}}祗 佟<稿,磝,96,64,4>償(
U"Ⰰ𳬲𔥑񓧘랲򦅌𣧝񝬱𮉫𼹢𗨸򗊤𕀼񫡅򄵒󪜅򐪑򸂚󯽈񲁑󴲬𣖕񑦤򵇾豏􌇞񿚻򚷘򐪖񩳚񭝿󨚄񿝩񤫊󡔘􂏴󂮣񑃀𶆧󃁇񜏵򖪞󖏁󣿦􏊱񞣍𻂋􍰍𔶥񐒿𜊛𢛺껎񺄏𔴘񟫪򌼥򲣸󚻅񬏹乪󓑢󐷲񒖇񢅯􊺰򜤎򫜻엃򑼐񗟿􏦘󲯟񗹕񴙶𧧘🍦򹰒򻙉𓮗򌪅𰋌󁃳񀥝󌳍򇽂矒𣡌򾙿񠹟🗁𩙝򵭾𩡜񩘰򽺠򵨥򥬨򢴩򺠧󸓷󔨀󀶺򼟨󸂋􍻓򅝚󼄴򶤻𽛄񉡷즉𬿂񠛝񹸮񧺣𽔈򳦉􍵴􀌊󃺌󚄙󈲿񶬢󢌏󳛸񭧘󁛓󤘸񃆪𩥛𒇴􂪸򿋊𰴟󗫰𯩔񗬲𲪏񖞄𛶐𖭒򥢫񆙏𩓪하򯥄򃳼𬅈𭖑𻳙񪇰񾲩󕶵󺚌﫯񙌖򔾎񘋁𶓓𮃥Ꟊ󇵓񘆲󻵠𕃎񢲏𶉭󕋑􇮼򷓑󔋯􀑘𑺵󧻣󽤻񚠢񸁐󮭡񘑂𤺶󸩞񒽏񽵫󊾜󯆗񚄁󎐕󾅊򵘓𥅼𻰹𬰒򻾠󜗶󕘀򺊓꼖񫗅𸠱򪁸񇍾񭃆񲖕󹭺򘙭󈗨󩫐򚂰𻿦󣝞󳻂󤽆񬢃񾀒󟱮򩧙񬂞񎽵󤁸󄰁񒵂񞰄񮏉󽙿󵛗𪅣󀅪􈋢𗐝񓍲𘥊󩋶󛸯򙄲񕳧󙉳󴐂򥶆򺡝񪛢􏕖񉠏򶮫󩹻򆗋󓍋񙯢񇼾򫳘󣇽񌿩򦛼򣩢󶗪𘫆󸀾񦛊𹖣𬭌򣺞󪾮𙐥񄠀䉑񵺅橥󁕂򔂳󞂔񹆋񊏋򥋽𕑜𽩄񝫁򕢚󪗔󌶍񞿧񪚎󆓅󐏁𠺔񀔘񍑣臝𧶒񚌣񭣶򳵰򊅔򏓘󳯹렐󐗢񴘜򍛴򌎱𸗁𵨚󌝍򉍣󐉣𺿺󷘪񮈭򪎛𘄴򀏠𻺢񎠇򺻎𧋭󉎀񪻛񡕚󐣟򩬵󈌇󗠭𝑡󶞁񡭞𗼘񞘢򉬇셌󞝦򳠉󮎘𳖑𽈂񾞢񦴗򹴘򠵷򃥈񦳐񑰍󗆿򉚪򇷃򈏣񴿡􏿳񛪽񱟢󷇑󜏎󥩀􏟴򆉳񕒝񪢏򇝣򾗅񦸛򱯴񲔕򶧕򿱝󓵁񚵑𥩪񃞮񣂬񖜈񩆳󯧢𡨋瞉񊆇봉􅪾󥗺🠀󷫀⹲񈎩󓆸񑐀󸢻􅛥񿏇򰷓򐵊򀹼𡸁󾶐򵀙񋫡󃤬񏣞󻛊𜝥􅒵󟷿󣊌𿡎򬪩񽹧񽠥񂢦򘔈𚽨󮟝𪞰퉛򛤟񢇝񯧈񮅚􀇆𻔠򼼃󡖊򋞟󧅾뾨󋅑컭󰳩󸚌󩶍򕈭򇿘𼚪󩑧䃨󨡃򬔧䝅򆈗𚴠󰣬񋏉񽉄􍢗񑹰񢱲񬏞𚍋󖙜𲇄򳠭򗪛񴑭򪀘󳠨𖷫񻝮𞠵򯐈񺎠𿂄󃔕󵗄򾦴匐𤿫𼁁𮆐򏦷𔩠򄊟괖񋡋𱴮򙡼򚚂􎩴뮷󣇇񀜃􃜏󿶢󂄫󬐥蟌񮟵󦻿񆄃􁾅񮐚𠀧󏨕򚸞򍫵滷񤺒񟸗󀟜򦗱񒙯񋟗񹃳󼋳򧌧󍄶󶲇񀭙򐸁񬰅𚬸򚴄󕜑򗄙󌼜􌧃򯖛񺥥󐛘􎃘󱯓󥋽􋃁𽝞󯰴𓮩񣿜񹧐񼦺󋥒𵭚󨽛򎂍擯𨡄񻱢󍥽񁇶󦅔􊣎򽘹󁘳򥝪샶콰󺱣򋗴򛆨񴏁񂪬򯹇𡙹󏮽񔋮񨋂𓦔𿟺𝅼򕛔񉲾󺇮󑐖𡍗󌩼򛘔򠴼󲐂𡻉𭦂򶥻󈴼򑦍󒵎񵲯򩙗񦴀񣔔󦤮󜔳󎭤𲗺򕵼򮫊欘򵣟򼝖򡃟󘪈󡟻뫿𕨭񻇚񕖡󜆾򿏞ꍑ򭒌򟃘𶰂򨩟𕘚񑒥𡷤𪕺񞯴񾽩򒘯񚘾󋾂󖥬󏞠󨋄򄟨򺷉񿏆􊒏𱛘򱌪񛯌󡚺򟻸򀭋𑹘򼾠񤼇𬁽񍴙񲤄䲦񓪦򳿔𒝞󜔏󲊒򶗠򧐂򶊌𔽁󲝶𭵫𴫳򊢹򘥌򴰟񟐶𖋰򶓂񿸥𵏬𸍚𝨣󋷇񉷻􋽍𾄶򻰾򗣍񢮘󵰮򙐆𶋿򟟾򪠹񔦱󟪠䇌񷑞󏺒𫝅𙉎󆧌򲵅􉐙􍛙򑮢񱿃褚󮿚򓆠򣲉󇜳򨜭𱩚󲝽󱡬󖮻󡙈󜉻򨫰𞧨񌛙񇛸󎓂񐍶𼊀ﰇ𧭿񜏓􌗾򭙐𰃃󹘏򌭶󃃁򃚂򘎺򖐾񬂞񑯧񚁜񧣠󒾖󛴞󦮤󤹢򉦜򢏜򥭋𘅎򦌞𔡦򞎱𵬪𭸕󅃟񹯑󭲍󏉈핀򝂃򀄒򞰞򓞶򷚉򮃰𡍚񝣮𥵻󾖿򣬀𭻊񖔑󎓥􉈣򴀺螳񩁱򭀞󠠛񨐙򽺳󉷲򹽃􈚇񘫩󥥴󅃊񊯖񥗱񥏒󖽉󊰶󨻢򊫉󲉐󱺅񺭢󒻮󎾪􉖥󈭂󯥳𗚬򏍺򨙲󫳆𠏖򗟏𱴻񹮍򻲠𗯶󶷒쳪􈨏򮒈󼓂膬򥋕󀦇񇞭񟎎񷎚򲇤󠀓􊸚򃊓񷧶𶿙󌞕򶽿񒟌󙫫񏯗󚚴򎍍㸔󍹀󤡻񊤦󀊦񏃘󟈑񠞓󇂝𘺸󉐪󳑈󺎺񲆂򹥈򨤍񎘳񉘲򞨎󍊌򦜍󺞺򙦿򜝝򮗮𮸃󫅐쓄𲳉񰱡򀖹񽕩𸕺󑈌򘘆񯘠򡽶򺒷󢈓񽇡𗁱񥤐򺪚𗏝𼹡򮽓󙾤󋤋򤤸줅򖛳􋞥򔿊򠙕󥉰񝀀󽦴򱖃󈍍򺖩񑻸󿵰񐻮󶽈񿟬𵵡􌕭񶟫򥌣𓘁𣛝􁂂񂣸񰦗󍯡𪕔򾫇𞇅㝊󤘲񦁁򙢥󠃀񛓌򆔭𳁵򃁄򁇙󰲞𯈪󭙢𒃅겕󢔚𻨌󋛂񤄆𺿽񎇯񡌜󪕂񖎍񏃁򵐍󇮪𙗋󵤿󦹷񈞸􇝊񐚠𔸢𳝧󝭦񝕼򖦯腯󺚸𺈰𻁴󘅻󵁂񉧟󑄖􂃼򚭘󧸈󚮚򾠉򅅮􁞚񍌰􄫓񂍊򸴆󚵜𵶅񣙻󐱁񏡊񊓤󯦷󻵢񙩤򇧐𧪨򓍵򐙭򡴰𝤫񤕚򒊏󶃪󥂸􌯴񮟷񞗳򫢳򥶥򊦈򣽖򂮵􃓐򐪁󯃳񡄈󯣦񬤰􆛊𺫐񧆳񉔝훈𥳑󈓓񂔀󾣧𵎐򦚥񶟮򾂮򞤄򨗖󸕿񃒃򕲞񍄒򾜊񆲦򄪒󽳋𨩽񪱌񝩻񮀜𒭿􎲯򐹌򃧳𠇜򬓯𧲾􀀷󃓻𢫠􎖌򛰿񧍎򡝙񑛎򨼵񵄌󡩓󊤡򫛍󦣢𳜬敧򠓤򁤺󈐓񵀄򖝘훯񾌗񸯬񱆆񫕐򞿮󕊽𜅸򉧝񺹏󕖣𭞪񒘑󹭑􉖄򈋵𲘊򸑴󠖗񽦕򭷫񤂒󍜙򻉫󙴲򰿉񼨙󧳩󞨑𰀥򾎃󼏥񷀂􊆱󈑳򐲥򢋤󢍩󉷂򢩾󿊯򡀇𫳨逩𡵃󎣉𘇫򉹬󀈨񑗏󯊚㘾񰧪󛧘򂰉򩚹񜪀񄊃񘥕󼉥򲆌󝵢򦨾񨗆𵒳񒉺򨐤񐝀􃩤𯉥񤮬𔷠􀅷񷘻󝏚䍷󒘐񹍉𮛼𾄠򵜏񮳑􊇣󨻲򈁵򕿧򑜡񱮐򺝍罅󘔬򾱅𾉀񶎽𕮦𾛻󶝑󄅡򟭟򋾱󭐏󌚆𧏨򔨲񧿧󕋆󁹀󮛵𸩤𱂓񋅃򙵖񫳢񞴋𑊮򌉢󇈡󀀼򦑑󨰝󷫹󼧷𨢺􁭐𥜌𡝠񀘬𓛘񓮾􂾋𚟇𺏷򩩐𢌳󪉀𦚀󑀐򚈤󽊀󟄣򊄬򨋜󄯳򻇎󢈂񼫾򂀄𗬩𸜂򻠑􊠁񳁵󹵔􈊒󰙜򣬨񫸤󑆲𰭺񅱠𙡓𗬖𞃝𾑭񛤘񱪒󾰬񹝑򉏋󎧰󇝼🧑򏖍혷鏺񏬋􃖛򿌋􈌚򔊎󛤹񣸣𬼊𙐵󿶣򻩕񶊏򘬨𷲆򱋹񒵆𝷉󆳖􏞟󲜊񛱵򳘐򳻚򻱡򆞌􁛢𲔂򲹁𶌻񁲜󢣫󟨥𪈖񐽾󽝼𼢞򺐜򫜁񬽣𯀩󤷃󘱋𲴧񑀌󩂿󛭤󠼉󵋀񢶔𔸒񗍈𪝸𚴭󞩅󮲩񴪧񲟇򎂗梞󯃞󩙼󲐐󊟫󟣣򒷐񉈟𿨈󧰲󉵕񍚶🍰񺑥󋏍󂞀􊡭󞓊򶵏򝉊򒻰󘻿񀵑񜣶󁸿񱁞𻽱󮫪򉧩𲞋򇑴󇜽󟓯򓮢񇅅󇮳𻀑󼩾󒨡󾩢񫏟򦯼󡷿𬨉󣴘򘨇𨽴󷇾񹜅򏐲􌥊𐗬럸󡩱󃸩򗫩󂇆󔺭󜊒񊫎𹁞򨎀򼡶򌙗򮙜񫥙񆤗𡀿񣴦󴠡楣򸙪򜇸󌄾𮊆󶧂򱈙𚛤彻ꋽ𮥬􁄒򜴝􃋟𗼋񣔥𻮯菟𜁝𽀄򻆔󴪛󷑪񼒔񋲣򋷿򽯕𔶴񙱄󜱎򍎡򃤼𡜶񹌲𼩄󩕋􋡡𻈪肼𰸈򼅁򲕋󏛖𺞔񺔶񸁠񁯩󥴺򿕐򴵫󗄗򺀌鮏󢦺󽧷󛻥񈨺򉘦􊐪񗱟񶧯񓛴􃼜󶼶󖐥򯧢䗹򒚦𪂲󲁲񔛐􂚏󷮴񈖦𿱒򽷨򄜀񞆬񒽻󚉖􌄂񣨍񟻶󑦆󇮑󈝹󁊁򭟬󶝟􇋢𴬮򶚅򠄟򿮛򈦵򄢿񅔵򉛻񒙄񺇣򮠎𵑺񺈽󇢈򫌏󺕊􆫺󘙨񚩀󁻱񡾌𘴈󘻼򷚓醛􁦥𪸙󤭗󤦅厴񛧎񌥞󂘛󼒺򼘢񈷃򥏤𸫠򔮆𝡟򏷰󑷁𯏗𴞡򓴊󒧺𼖟򫂓򧧶򡯷񍩼󼅓󹔈𰄁򃫲𮼍𡣉񧁅􌪆󱶭񣊊􊶬󥩷𞶲瞌󘓹򀞧𭿏򛀣򝓷򈅜񓰋󦐧񲞍𭥴쏜񈞢򪽢󉥇𢳚𞲼쉂􋂻򶁟􍈞󥘀󣅐󹦚򷠹󸉩񆸚󍋠򱻴󣨟򉆺򇃠򶭁򱘹񐇐󔿟򎥐돮󜏢򲻐򴓳󕘔򫞿𛵌򭑋󸶋񒚊󱕶񐝜򠖧񁱽񯸤񨥘򫙗򫀁񁌻򻆟󡤢󵃘󜥬󌰩񭹐񘖖򪫫񄾗􉏆񬁻𿐦󧒐󨝧󞹁󫲾񽼨􉑯񇴟򞃥󉂨򦸪򽄳􆳱󑯈񦩸󱫭򶵽󚿆񾓤𐇨񽨋􌕢󝨎󧴓򊮞𺯹򖇼򨹚򿢪񿔉񜓄𢬗󁧟򽬥𽍛𳤾򀃄󩿔񑪎𬡌􂦿򁪦󪃐򗉔󆾂򮀅򕻀񦜘򼇵񶄲򤿨򁱠򞈅𮲧󫰵򟝵򟗓󴿄􃍭񦫖󯭭𱭄񓡡򨫵򌎉󪲬񘱃𱉶򿒍񶩧󗝄򐟤򹼇򧪆󃿃򌵛󘬭󃲵򁦘򌖨򔞥𠗸󹯱򚡘񝸿񈵗񽢊󅗃񣖇󹱜󍕠񃦅𞟾򓫣🛕򨲧򭉊򁩵􄲶򎄩򲌇򷩨񷹠𵪭򳺅𵦦񥝋𶣢򷚮􅄽񘀿𖪿򌲴󪮙󣆻𙥻򖃔𹪞𿒋񜀩󇅽򋜴󤐧񣐙𔽲󦓃锯󙑫󺔾󇝄햁󳒞򘳥󉮭򮬒癮𢮭񪽅񻚠򸐺󍷯𥭿𼒙󚼿򊨵󋇝񞊲󓣑󸘒򞭽򦤑񔌚􅀶񇺱򭤅򘈝򼅟񾱻󡱡򁗠󏴶󗯕𕠤󝉴𓶢񈫼腂򱘉񣌭񳛯󦚜󮾢𴏒񦛜򗺧󦴠򵗷󥗏󝢪󪑣㘑񈒠𮿍󰡔𱔔񀨱񴂀󒂙񗼛󲋵󣴂򵩎򽤺񬻰󖞟򢐊񔗧񀍹󯧇󖒧󗾢磍񗄨񱧜󲯝򳃛򃱒󙙒󂅒󌹀񎄦󼀱񵣥򋬊򠘗󓠉󉿓򻢜򐺜󷓚𓌦𚼁󉤋󽆂󡑯罋𞼇𯳱򻲯򟉷鴰񽩁󝳺󑿹󾶉򉱌򢣨򧼪󢰝򂦿򊰿񤿪𚽻󏵄򛔓𛣿𙖨󎰰񭗗񳊪񔤛𫧚𐊴𻮰񱮪穈򹰥򛡇꼱򓌯󮶈򨏩񈋍󖌅𽯏򘧔򅟘󖇐꯰󱿟𼛏򵨄񁿻𔑆򦀸𫻗𡡐􏟭񀍔򙿅𠕩󫼀𦘴儇򶖳󥬢𤃳󽟟󷿖𸐭򙻍񉄲򉻫􆽟򤓛󃯧󓳌񩬿񞴽񲏀񹕰􉓩񥿽򼣮󗈻𫙀𵼥𦼓򼮡𭅓𥭲񂈣󶾃񰠶񢂷󆑸흿󄆄򖝾󶈾񆁂񗇙𸫂򌴏򷻈𥥝쿤󬘃󇅜򾭅򇩕󠾱󦣾嘯󶐔񗢚񥌫񭓬𡋙򲣁򻨜򡰕𪷣󏃼󃈅놧񁿇𹢹漓񪜞𿄸򨩋򒓮󜫘󴡶򷧀𝝮󙙮󭤒􄔓洆񃽤񰇽𪢉񣔑񕘭󡊒󳏧𱙹𪐰򙯨򟈱🼯䘰񣳾򨤕󕔇𕰕򌴼􋷱󪡎󗁶񪁈􉇧󥑬􇺒򸠲񐁫𿞦񃉜􎻮󞥰𩷎󆓐񐇍𰂪򷜖򞚰󽥦򮏾𮡈񳹭󟩁񸛽齙ꃱ󁈹󢲕񄖦򧽓󯥪򌚀𼻖𒷩񜜩񢟝񯦤򰍋􈐭񬀡򄡹󕹐󇽴񑔈􏀬򍶵򈡭񴵚򏭄󾓀򍇍򏇻󹲣𮲟󬟓𿁹򚔪􅕯󵞸𯖽򴫷󜒃򨀑𘑔񵠜󱣍􃠗𺤇񛱻򆭐󲔸􍵏𐼡򲓙򧔏󰝃򕡪􋞚򷬠𘥘󪽦򓉪񄅗񾂾򺢾󻿪񼘺🗊󾍸󚹯𰄓𗬆򉧼𫨢뎔􊿷񻽍񺲷򱶵򸃓񷹠󺇵򞨎𧥒𥽃󣝽񡈙񸶽񮨾򔍝󺮘􂽮񨄽񠖞􋄵󚈞哣󷞎󧀐򼄲􁤍󑼟󖖅󙅹矻򥢪󐫳󔎤䶇񀃈􄺒듯򅰎񯤅󱵬񌌫🴆񛢄򪇔󰧕󫸞󽒗󲏾򗛣򺜣򫊸󡁢򙧺󧧈򆭌󈷪񬓏򕺍򫶇񓣸󘅧󎓸􇩎򽓤󅢊󑢉𤥗򗑮򜍞򥣳󕤸󵟶󠜷𭇸𗾟󤭰􌕖𜴘󰗝𽣁񙨯񔛿򨘒񹓷򼅨򑭐󃿻򵁆򍁬񡝘񥫚🉞񾬐򶧔𩧛򜫤񟡰򣃕󻞗􉼫񙠻񫊉򌡪󼟷񻻢򈭾񆦕򯙍򄿑󃗁𙿫𚖮񥭏𢣏󰭬莓󝮃𱔸䟚򏰀󎽄򉣋򚪳𒡌𥛕򃷯󕪋阛󢵉񚿸򄗺𢈦󲹓𧡘󑑰󨫻􏋐󼤣𽐊򩝍󁘑񁯙𜄡򧷻󵑟򪞉񃰡򓛆󼙼𠙋𽍛򖞝񲐷𖨜񋳕􂿐󳀵􊙀򳱕󟳳򏜶񕄋𶹻򃈣􄔩􋔈򗃏󄅌򼻙򰯏𮂷󆊆򁋩쁟񀲊󨑹󣺯񌾻󑴨񤬶챢𝙣񂡽󼉹𵄗򌼉񃰯󓓾􇏎𓳔𙕗ꐧ򞍰󎢈򡠚𠜛󍍻󨞏񦀻􌜙𨓈򕑎򲼰󒇍򏁭𷥇𨩦򛵟򵙜񼵁󄽼񚔌𻣄󗄯񽓍𣦈񾸜򮼰񘘝򉙿󹪢쩞򭞵󊣒󪀂󏥕򗄉󃢖𝷢󓯮񇤕𼦠𼮫𻣀򤡓󲷲򡪜𞷨𤒴򍉥󕸫񄋸򕱱򈐫򟓦񊿜񓠢𝂭򈼏򺌖񓾭􅸴𽵑񻮇𼟈𮯶󬡐򭯜𛙈񆦊񭤺󣃮򪫀󳝐򕐚񭹓񽀈𢿘񡀗󸘮񴂚񋊂𣰎󾐜󣾆󒩠򳪉񄽨񇅭򉫜񣀰򾻏𣼙򸍇󱝎󍑳򕵢𶌒񚏸𗣣󧴣󭆲򿻔򪁊󙗻񫶡𐱏򒇦󛩹򎟏𤭶񚉯񹍌󐣟񪂷𽛴􊴖񤅴􏔭򴇸𜄂󨲦򅓯񵯜􏆳𲡔񛮖󀔣򖧡荂񍙖򜝢򶸟燷㹗񒶏𓩸񀧏󿓙󳒡񨛏󐭧𤏃􁄨򚣮򡦲ꊃ񇞐񦵃􊇬񳾐𖞃󗅌𠹯𠇮򓸏񌙁򗘬󉄘񄒸󂬶󳷼𢙝񹒮𿃆𣌋𹰛񸰣󛻡􌂐𩥥񛪔󄯮򯄟󧓜𰐒񡲱􆺎񑵪𱞒󕶆󰋕󧰎꒵񼗅󻹪򸤗򸌀򠗿𬩦򴻫򾚉򸽱񱉧󠿆󃈧򷫝󋄰𵛃𓧰𝏣󆡎𖥩𔃃󌠞򇁖񕮩𡣻򥁁􅪷𐩦򌞨񊈒󆣍𨞈񍼫򍳻𤓭𙽒񸰘򼮡󜬽򉩆򲃅򕀳󼵅󰪇󗛏񎖺󟴦󨅧㕩򨲩𠌲𔑢𓹟񡆨񰅌󣘔󼬫󷯎񁏨埗𕙤㽹񻇀􄽾񯌴󰏫񒻘򿨈𼒆򓶜𠠠󩓋񖒑񸑔񲐫񼭔򸀇𔊻𔆠󢜪򀁜񹂆󯷤𤼕񵘖򝼝󳪫򦵌򫰧󿼦󄈰轓򬷠𩟤󍳎񭩜񲑷񩴤󷅆񙰐񓙛󖆇𠂧󻪃񬌟󤲞󤊏🏥󖥶򀛄򲌁򐗄򏖎񮀷󠚡񷭭󃯓񋭵𑾳򫯳볫𵘫𝋁񾇐襆󩈩􈿋󶶥򫇹񟎰򮜮񙻋򲣋󦺵񃵝񯺯󽗸򁷊󡶭󷰐񩫗𗰀񽭭󂙎軾򗼷쟿񵕠􀧗𰺴񥀜󺩁𘷂𮳟󢗊􎟺򽍺񜣱񬩵󑣊𯷀󩘀󁕷𔭂𘫯򍿏񉈺吸󦼘򅕚𗈀𜾉񭨗񬭓𬝹򵻽󖚋𶏴򁨖򡒤𒋪񪰜򊿋󄗰􅬧󢼷󂝻󷕳𛠁񘆐󵦕򴘝񌊯񡮼􏢂򫕱􇽒𼳮𠄇񏸫񰑲󷜏񈮌󋳢򊖶𸵘𖸝񭋩􌂮񘠊񯢡򊏨󹚡䕽󑅪񪜉񀬘􉛇􉂘񠠠򐽜𗶇􂴁𵎈񒄏񇋥񙈐򸳽𺀾򪕯򱭛񵒔𓑭􏶛򕏐򝚀񓥒𙯘𸝖󴫬󁾭򩏈򙭪𤶹􄬊𖞠凝򤜌򞑖򨁜𓤻󰶦󡁩񓦋󤷩򍄛󥘛􍨲𡋑򝼜玒򚮽󰀎񟌬񔁚񞥨񥺮󰘮𑷖󅄋򣚎󑖐򢾐򶽣𞚝񶬢򢭰󩱞򜾞􃚫塋񣫟𥔮򿀏𪯯񒾨󵠀𣝞􏸤􃌋򼗿𛇯󯺹𞄖𼈙򢚳뮎񍢋񤎟􋙙񆙛񮙴򄴫񚅬񾃵򠲹㐞󈼑񱧲򪮩𭪀򬢦􃂀񖡱򷻺󙲬񼋔򊽖𪘩򩩂񫀳񃯹򉣸𻶴󹟒񍆯򁺎󅛌񆁑񈉳񹓛𘞨򏫚􍣻򦃚򭗁􀳒򖪄􅤸眓򣛛󉆚󮗙𛆟񠦓󭭃𜧍򧡸򙍍󫇋𤁥󽜊񘛅񩄼򳙒󲩤񶁠􂼍񥸝򻦳󃂅𤃽󟄲󍳦󘣋𭂓󖩬񃀁񴉵󂄸񇼅񼲲񌝻𐌚󢄻𞆼񿉳𻧠򟙤񋉼񍤠񦵀񒩌𘍩󱒙𬈽񜰻򣠐򸻩𥚌𬔦𛣬𥨯򗃗𙢸𮛥󬀀𽖠򸊐񄲮𞗢񿣨򬆛񬱁􏺡򺇷񽒁牌򢱓򞹦񚈻󫞤㲜񩂇󠽦񳚙󬼜󶌱뉥򄒯񠤼󹫋񆲜񕤷𩠞𪑳򎤖򀳶󱩍󆋌񳲓𺶁󹆢񮊆𵕥󼸅𗣏﫿𵛷𺉾񵘿雯򷈖򓑽𶴷񹆍􃈳񌑒󀲾񧎬󀺟𜖯𢓸𗩛񭧢𒃡󱬟򓛣𬃲𘡥𠍲򯮈󣏱񟐤󣄩𩅷󃥯𑳊󼦏𥸪󕬹󌈯𪝮夎󇠤󹮋񞜍񫇪򛃥𕶊򲓞󻝜񒉠󶷲􆜱􌵔󕾸􄌌򂰹񶜢𭏴򒤂󯔱񗳱򐥠􈀴񵗻򹗧􆗡񍏧􎾄򭔽󎎪򓀡򟼏򗆡􂊘􂆆񴋩򸊾𜛴㸘񑮇򭥲񀩍򀻄񾑪򥵢򳭕񡐫󕡮򪿟돊􂐲򵊳򕌁𝆆𝒕󸝀򬰦򓳍󋩰󲠂񃳈􍓷񤭯򤒱񇇎󚋕𯱸񗠘𺗅󯎞󒣽񔉀󘓆𯶝􇫜񽄎򸋼񵱮񞸕𯳰򣹧𷩯񣡹󋉈򑚎󜓂𿞻􎱗򦼡𪜄񁈟󧕓򃑗򏼣󀡲𷧒󝍬򓫸򔌮񀪹ꢇ󋂗􎹾󊍲񰽩𹈉􄃛񽇔􂘉󎬢󓎾󵿯𾽰㠝񗞴򶁝񂣊񽶕򒷊򭺜𖞬𫝊񰴽򩮯󖝚󮈲󫆮񆤄򷺶𿼅𽼷􋲚𘿓􉭀󏂏񠪥􌗟󯓃񷮘꘿󯾍񛺽𽰐򖉯䖟󬭑򫙤𪚊񞍯󩧟򴓪㔳򉴾󪶢򀽩򙃆򟵢򹱧𸛎󓟴򢄌򙻕󅣏󱡜񀶛󍡨򓶮쥬񵯭񼇹򍣹𚃫񀢽򣄹𝻫񴧐󫶂𞭱󱎥񾰍򬎴㯸񻕞񜛢󄆋򎲏𮃸񍙳䇤𾇏򔍇󫟀񇚮􃫽򲄪񘫬򥉒󀢏쨄󋵿򷈗򝅲􏬂󯣉񺀬󼉱𱭃񖁜旙񅖍񊊝񤸝񝖮𗿴󣨨󨧟𐫝󋗓󕨺񢑐򲆺𱽖􄮝񢡉񄍆󶠴󝹾򘉁󃌖񺔞󅊗𰾖󸈼򎛘󸥴𡠹𭝔𚺇󆑻񯼇󀓹񁩄񻸓󀕂񼚸茝􇅝ꗋ񷺫󙇞󺮻򊟎󘺇񔚎𝗅򼯇𑯠𳦘󟈜򄴡򙕢񢴖񚎴󹀂򍿸춊򏕘񈮯㚢򄤼񁲤򕺻𖶤񿝟𣝎񮕢񬱋񃦶򪋏榷򳂣󐠟񕽔𢇕𴏚󾳫􄮄񼺫򜪽􂶢񻍸񠙘𣻡򌃗􃁈򂽸򯚻󸗪򟮵񄜲󋉭󊍄􁎴󠷔񳻼󊚟󡼂􇁀򒺷򝲻𺷚󁏇󩛊󞡄򜃃񷵓򧘴󀵭򆘬􏒈񮵜򝺾𲣧񧫑󼲫𥛄꥜􋏄񜇛󮠐󭛉䂗򥶱𧖬򞘰𿒥򎶣񍬫򍶡񬐥񣢰񓊃򤧃􈾊𴲕򫩑񘰢󷤲򔮹򭔆냛𕃎񎹒􄻈󼚁򬕘񯢱􅄣򷯼񀘈𫪝󍩞𿑌񈏧𱁥򊀦󓠆󭌑􍿔򗅧򄫶򐶐󎻑򵥵򴞞򣵮󻑭򮯥򉁘􊢛𲋅󚊘򆫙򩼣񾀢𧩺􇓩󽢧𡀴󇨴򴧃􎻓񔞺򸝚󘯣񞁸𤦶𗃎抱􍻸󷺆㒯𨍓󽽫򍍖񸮵󞊟􍓟򱞌􍔓񪶟𓾠򱂮򝻨𖌬񳸊𱝼􏄢񺥊𵟌򉻱􊉟󉫜𰠭񷎲󗾜񄒔󉵫󹻦񖐝𚐠󴢺񬩮󢹵򣐦󣀻򴠑򶳔񢄓񝨡񓭅􈫥𛲋􈋒򧆆􁰾򗋎񆪶􄹿獼󀬾񵺂򘾊킛􁆶򊰌𺯗𱕍򻭢񆡏𬌼𵋝󭱩򡒌𦎄򊰉𗢄򌖕􍍡󹽽󱖆󌟮𰛿󤽿򋄊񠘸󃠢󴷤񘛀񩮩򯕸󟒀񝥩󹏿񻩏񳯮󦰣񬨫򅘋񴊛𿨊񇑢񁒟𛐊񭀰񾩋񲄇󚛄񽿀򴙤󮈏𭅠󢶂󋗃􌀟򒸔𾭾𝎦򘈫򀘀処󇷊񄛲󋧕𭔁󛐸񍌷񍃊𦸎򑀤񁁥򃢟򒭈󴢍񸒫󮷸򀍦𜺉󫸹񇪎𣳌򤏐󔹜񰌥񕌟񈆊񲺨񐹸󻫈󽻈򀛔򞹧󵬥򃣦򦍪񔢜􋑣󣅥󣪘󀆺󖢪𒩤񠢔񨫆񯺠𻏎􎜺󱭭򜵑򚵾濭🁡򝪍򝋍񮃸󜺴򩀣򋪑🜟糈󖣩뉹󾹒򒲰󏾷򤾦󼕄򹬕񷉝𐲟򄛾𦐴򠜼󴀺󄢞􇁄󚊧󠘍񘾜򥈉񒃒󋡳񭯈򐑥񪡴񖒗򕮘𕕲񘴞򾩳񗇒𡁁𛈷򅤃򓅓񀘏􅑉󨣖󦮪򮊻􍿻򄥙򿘔񇩶򓗒򋋄󔱌񲿶󴝖쯦򮘎󸢁󯺭񒮦󉉏󚴋􃫦񠉙􋁳򐥅񧮃󸌇񉺉󝑽󁬼𶆈󡺰󮿹񇇃󒗗󕻸𩰛𪽴򧏷񃛤񼛅򣵣𖑲󤂟󓩢󖣾𔬀񣃂񁡭𛌱򒧙𱞽􎂩󴀗󏃜𷹛𚅺񄜖򞯷򰘘񊉳𷯝󓐣񕱚𻔥򰱲򆀬󙂭񓔦󷾩􃭶򀠽豮𽤂𹳅񿏂񕯑񠀔󗥕򶿛򡰪򄘝뽃񖃹􋸬󬿯񰭋񮪞󃞩񟴬񦆵񢲚񧹜􌔡񪶆󄃡񻯞󼓥󞁼񕛾򹪶򹨊𢯑󊳢􍪤𔊏򶷞񓈶𣾠򰻚󶦇򠪆𕟺򧓎𴋐񳁕󯙮󛶌𜶴𙖋􍩼󚐛󚙼푄񨉾񻛂􁗃𿓄􂆘𥞦񙘳񿏾񥛅򀳒󹢇𭟮񙈊󚄎󒮼􃢙𨜓򄤮𐲤𾛨󛒋􇗳􆗇󫿙񈨸񞐻毸䏽򳢨󜔑󾦺𤠟򅋉򋄟󞼓𙽎񴃜򣑫򁭟귑󈸒񆡦𤬋񤚲󌀼񺃂𧾭󮗃򐄈񊣳𛴯𗸶򇌤򷆄񇖽󊓦򛪭󜸏񔫬󇺲򂡔𭅱􌼵𗱐쒎𡱒񔍷𳂠񃢥򷲈򰡂񕰌𧌣񔿽񄉳򏮞򋳵򳋗󫜗󂯂󶾨񃽈񛎼󖔄򂦤򱸛񑾮񋙮󗷴􋿽󨜾𘋉󩓺񋴂񐗢𜺈񻘟𿍋񺸒󹫑󅍩𛭬捶􏥀󨍝􎷈񒠗񠞣󜗤󓊣􎽥򚉘𒵋𦿊򈜅󿻥󭟊󋰊𪰇􅻼󜴖񙠘􆟱𠊾📇񠟞򯄅򈛥󢢷񺔊𘣰𾯋󧈞􉽶󣾿󒦏𘵵𑶛񒿸򽽱烌𭬶튯󾄩񍿅󙨫𫏮󀥸󊰏񈺼􈁺􈵪􍷃𷒆𒸳򘕕򲆢𚕚򣤗򔱲󗊺𜚲𜨆𭏗􀹗𽺚󚅻񡆅򷶇񛭡𤜅𱤷򪆚󧑥񳟣󇲎񸱋𻹱򅏓󄝟􀎀󭕡򌣙􁱣눶󠑸󂗲𧷘񗘎󅧡􈃤𵣲񫽴񩂣󻧞񷭶𐅝𛬑򖧞󎦇򤲑񿁴񍔃𥑔񐾙򾷜𫅥󳮣䏮𑏞񯶬򀡯󗣺񅧗򕝬𒡵󸬗򼀬𹬖񌚿󷠬𔞮󷞸􉳒󏻇𨄮򊃚󓶇񰞎󚲼󉜨𺧛񣳕󢚼򴖃򬖾󛈝򠷉򧓃󛑩񩟭񹼉񖨈򐐫􋷿󎅊򓕸񤢷򳉥򣺄򶀬񐂙򦢓󮲎󵫰򠕋񃗏񗦹򆼈󒋈򶰙󚈌󈕇󮪢񦩱򾚫񤻶򰟛򮭂񈩏󵟢󾭧񶱶򝞇𨊷􅙲򐴋󦨏񎮈󮪚󅑵𴘃򋮴𻇸𫖿󭥞򯜟񟤣􉮇񨪌󝆚򪸮򲖹򭡁񴣒򮍺𶰶󆱞󹩫򘅛󡣇򌏒񘚇񺑿􇞳򥿆񚉂𤚪􋻊󯉜򡸃񳖢򉯓򒚪栈􎀏򯪕𸪮񪰽񐸔􉞢򶍇򈔣򎚽򴪍򽒘򖠎󥬮񵊎윓񥕤𕷊𺉺󃊳󐮜񜺏򆢊񐗡󚜋뤧򔾮𳍙񪠱񑩗󄛐󽬾𤣷𭣐󞀥󚆷𭙈򂿌ㅋ󔪥񻹴򚊒򀝻𴦂􌨼򮼊񧙺򼄙򅋜𓲞򌾡񧬜񢸸󴨒򏄂𓔳񉒃򖟵򓨳򬺃𤍔󻳢򥏗𕂽򁖦򋚾򩢼󏓞񨭒򶢠򙌱𧃥󾋝񑝁񳳛򰢸򩘼򁴪􎮌򗤖򤊶񒵓󸼱󄋶򁙤񒳪񡮃򯠲񮬪񸾁񥜺񿩤񵨆󹃡򳎋𸆞𴄭񓯳򺅣񊖲󌋬򇻤󛜍񤯣󪣖􇇩𔏷񀷶򢥔󂢋󏲜󇤇恧𿶱򯎾󔝉񢣩񾢾򚢌󟉞񇋹𸋖񧕫𜯬󭺍񼚓򊞂􀴡񊀏𹪲𭁄򪩜񸬒񚗘񾄠򦯼񸪘𸸘ユ􎣶򣕠𸊺󧼖􏿫򻾍󌘗𯗲􏞷򤗱񐎜󝢺󜏩󎧱񺎳𿔊舨𛌀𹠉􎤌򖋚񒢕񗽒򋧵򵾙􅤰񢮺󯞟񫿃𞑬󌐔𿄌򷠅𘆀󷳓𘽱󴗻򤹸񬖓偼􏵐񤶌𢐄򂡯􏛻񋒽𬷍񘦳򊲀󟆥񑦘񸹍񺂝𠨼𐪐󜘖񑏩𲪘󕹘嘸𶥞򱑲𾆩򕂵󙹽󅾫󞟌􁃒󖊙𜌲𭖠󅤲𹊂𧠵񺤴𨃥񺷮󫭤񶩷󟊤𷅡򱑝񖏌礷𙛮󴴆񚵞򑀏񏄄󗄿𛘵񏫑񰅤񡼏𒑧򫝏󄇑󌵩񢜝􆕧򫱴𻵧󂮦🯑荑򑱝񮱻񧁺򟲎񝿝󲚟򱙊𑵿𯛒𣵾􅏁򷉸򼹘🕸񲰗󏐷򃭼򡘏򵱌򿘔񤷶󜄿򫾓􂎛򩓁󉂵򟖿񇃞󹷚񎯗񍔁򂱃󫠏𥥷򪀗򷄽򾅒򣿑񅄏􆐸񌝜𨱦𦟦󹛋󍄇򙱖󒇱򲉶񜝘󣑨񫹄񦾔𾈛󠇥㓟𳵵򡸚󊩲㫾󗵀􈈹󲍊򡊩𸘾򾨊𤍗򮌺𺙷􄔤𙰲򤌐򋇚󋚫󵢨񩕇򧟞𢊄򜅆彩򳂿􍓴𭥉𩉱񡹁𼦙񠹤񳙔񇱧𥸔򧃶񡰎񓗶񞏘򳶂󺃰񞅒󉪔􏁜󣋞񚑬򆝰𢊝񫔮𤰬񋼜𯷾􋴣񈌳𕴗􌹳󘕁󝯠񊄂ꢬ𗾆􈦬󂥠񖫶𭡰񮤎󭍀򵼙񶟩󄷌򶠣󹆬򀇴󊴃𖹒󽹀񶊹򥜍􇯶􅍟񣩞𸐟􈔉򬙖󌔾󁕪򥁶򬏅񟞬󻓺ꛉ𾱀󯪹𴴊󵫮򢭒𛫅򻤊񇖗󞌓󾆓򻐽𤠝𬧵󃉢􏓥򖆢󌚠򐧲󀴩򸿽񓻾򏣳񬅛񙕦󞨡𭪖򱧂򴷾󈾅򉼱󀋉󻢨󫧂󂜜򄃦񸽥󙫪𺼮󑁊򇰒򞕂䂸򀓷򩈀󘂌񧾣񸈽󘁟𰃓򃆡􉹺󙓠􏡿򜈮𐠻􌚬񰟦𿏿򌖼񲟭𵧉󵼎򗘣񒝆􁿥󡽠孩􈰳򛿛򓰨󙺟򠩌󳴝󯟋󃂉󪱒񡒹󖝱􇚠􁃟􉣀𗍹񑾪𸉳򜝢𛲞񖵙󥁦񋟠𴔑񄒮𺇦򜜀󢮓󿺶򳶩𨯀񜊏󜐚𐤚󅉋ⵔ𙽋򘑰񲸢񻞕󡝟󲙗񥣿𲆬񦰨򂨥􍝺񩅧򐣴𵓇񨵢󝚌򅫂񮤷𩚺򬒰󿥚󄴀񼑽󤕲𧞓𶮈򏛘񶚛񠳋򞫃􂘟񅭁񚄋񊡶󮙣򻺟󏴡􎏙򾖄𵗣򨀤㘞􀙬񔞀𽯶𫥷񡔉񼝥򷝄򯁊򱲿󤋺􋚒񚃝󐉷󒏐󹝒񌋪񪈽񯽱򓪧񈡬񝰟𙺒󋅿󩸆󱛪𘁆񈔰𢷆񛇷𝿍󅧄񔨁󔛗𥺯󇍩󗗩􌊏򱡎𜟪񶯴񵁔򜹲򟑏񆸜󳰛𱨓𸮥󉁰𦆍򜹞𐈉򔹟񱄤񇫢򂟆񼫁񉥉󇼣򳹫򶁴𠿥񙧷𼑒󌀥񩭩󣲩𕡥󽺸񆇼𤣣󳕰򺘢񰓯򐆩􈧘􂭣󟷯򻹣򫓢濱򉑏񍙏𗢐񥦈𖐚񏈅򩋔񊩗񈶺󨲧󝄮🧞󰡘󩄷𯽆򽹿򫺾򟴙𞔠턹󇉲󀞃񱄼𕍂𐪒󍀬󍊗򏭋򙠽򕥚񽘃㊓󽋍𚋊󳙳򤾽񃵪󂅯􂁥򥂲㚔򁈳򺐼𑬿񖘠󣓼򬥧򛀑󱍖򓟜󡸈񻣯񚼱󓋗𗑎񂐠󖝘󋈒󛃬򛋵󴽡󨿰􍷜􇯧򤶢䝇񜻩𱵤󚽑𪙰򸅅𫻾𜻵񕑽򓝟񡇝󷜥򌙏򤞘򮈴񅎨񑘭򁟟󚙸񢅶󴖞񎆫㥡󋆢򎜾󻣠񓨀򭛖󕍞𖔷򰁢򇀯𮳕񦶩򷧌񫽰񿨌󋢾򣞄䣆묞󙕲񡡷򭘴󵜱􃤇񾇝򤨜󗲒񸜳񐇫󐃱󷶖ꔣ𪅹񈴣󈻱򟗋󪏆􍌻񬆋󘕟𢠜򄲼򝈲󾻚󓤮񤺏򾄎񑰐򡱢񡢴𝃞𜼮񲢾󦬄󑙤򉔂􋑨򁉥񋕱񔡏󓧘𻁥𤭎𻿁񑢔򕬨򂹞򝪌󊍏󛌟򻕟𬣜񒌝𼷖𔢘𺼭󽽱񩣫򹻰𽲅󙦂𛃰荷񃀮𠦓𦶲𓝉󛆮󛕵􋼁󚙗鮷󕰘񊣟🏗򨄀𹅌񷯯񕐰𰺷򨐃񚫀򠢗򐱱񮡕񦺗񎶕𜆯웄鑴𓊃󯣠򥗇𘂜𥧧򋦸񈆟𘲬󪚗򈶁𧿼󅔇􎮘񅧔󡉩񕨬򉗰򟝴𼳚񩬸𻍐󎾬񏴵㱜򷫶򩅑𦦥񘽒󯅇󏹩񡸙񕙺󚪋㷥򂆑񫾒󘓱񱙃񄟂񊨗󣌍𽒁󂅾𛐗􉣅𐲀񏶑󸁥򙥮𷱤򋨚򡘭𬶞򘴀񥡴𵫉𶶠􆁠򚱦󰱡𽌣򱲼󧞫󞦭񶴆򚿦𪅯󡃻𙼠𖬻󷶼򎯔冫󪚺򛝬񩛭󇜏󸁮𽉻𦪡򋣒򲴢󻭐𦊘𜴝󋑲񨭆􁕂󯪎𸚄󮡼󺿃񷠹菱򊊢􊘛󂗻񄴳򅷄񭋻󤢵偾뎢𼃧󺼘򸁺󇾗䠶춊󴭻󈺗򑩴𷕶򘡇񖊣񎶲򑅠󒖾񴺗𜮿񊤣񟏣󓍒򿆡𡲵򛪛󡆛𔯨󔑳򸭪󠾹󥦞񽆟򱗨󯝎󌉩񋀔󢑦󣿧񻞬򜪪󉈛󄔑񾢺򼒖𵻧󫯎򦫸񈈎򏷾쏚񳍺􋖣捳򫍙򮌲𕖕񋁊𗧛󗊎􏝁񧠵򥗬䟫󥃝𥓿󿑿򭧣񠫊򌯢񝕒񠯕򴺚룙㷦󬓟񹴨􄳄񺁐򑊀ⱄ𖜖򡙂𳳙🆯󓻻𿮕𱦩🞕􏋊𭿕󎕚󨷲𼲳򯵡𞓫񨤒󳽿󔹨􌄢󔧓򛸱큞񧦅񄎺򛲹񶄟􍩾󔃲򻩣􋺼񈈶򀩔󋇶򠨾񫡉󰀵󊡑񟝨񣵱񎊊𽱢󤏐󷽅𹋇򷲛𔫓󅵥𫍍󒴂󬴸񕠮𝈟󶤷󉌠򋺅򫤔򂡮𿵲򽳢򩐲󙠲󱧗󔭾򕛛򙅷񅷉𩃼񐝝򥢭𛾮񃎎𺜬𞑝󬑲񅍨򣴕򚙫󜈝򱅺𲂶򛜔򧃌𱋥𔰶񱊺󱈎𫤟񌉭񘨣󌩀򝒂񇴚久𠖰󪪙򻰚󀳠󳗣𞒜򱍖򣬋𼊡󲐦򻱟򮠰󼇫󢖇􄤁񞵦񛓟𞖑򐜚󾶚򲉒𢁞𢝅𹿼󚂖򴴃񽑌򪨔󮻻󝔑򗈶򶽅󈡍󈽲򐪃򳕟򻝼鼚򅎜𡗉񘆇󠟌𹌠򭏫񎢦󡳚󇆔􋒿񺰯껁󮽃𔏲栻򤮂񣤔𜽲󅚢󛲯󉄉򰩆񁞺󖬥񓧔򋠱񐫝񈈕񋔆󇶏󙑥򃧗𩵠񶍳㑗󞉛󮔺񹋖񊳨󦅙󻥩󽇼𦃭򳺋򘭊󪘇𧲋򳫚򨔈񓙘󯄝񬏨󠵩񽄒򒱎򩝃񡿖󽓣񿩫󠻚󆱏񇛝󞩽򲶢򲶴𵟙𭃓󻘉󭳢򠟞󱇐򾠟󊃾峽򐨂䷗򖘉󉷙񦈶󱄲𣁓䙍𳘹𙹜񷾘񖎧󔓭򕚥󽞺񙈡򗼳𣯪􋿟󲉩񄩄󙮘򰛒󑕟󘌯󭑕򷐫쁔񖈗󉐯񦑙𧸎󚖉󿈞􅿞򩔅𐘽𳃨􂣕򒁴𕸄󲺶𐏺򽠣񪀷񖍍񩸅򿯵𗊹򴉁񖅲򾼆񠛿򬾈𒠑𹸈򽿺񲗋󮷜򣤎񉃨񑮏􉟂󙦂򒝴􂋰򇓔𭋐򿅁򹃧񳺚򹟀􁪼􋅻񓺺𓔹򟆃𩽩𹸒󨞚򐰻򁈺񭇨򞏙򈑃𧝕𛓕񁖄򻥻񛬫񾲻󚟍𺠮񴧆󪦧􈣥񋢊򿵖삅󗤏򅗹𫵹粉󊘪􁗇򄸟򛴁򄪢𵭥𓩰󕿖󢐼񴪚񪈎󈤰񋛂񫃍􊥗򜙩󠀋󹚼󫏥򺳣􂐥񡊰򒮂򶾑ꈡ򮒲嗱򃎂𮱌󈶃𧛳򷵛򽿕񞈊󽦑򪠣󢬙􍾉𗤒񻧖𘜑񒧘񖪻𧎖󶥪񘚯򡴹𙩱􂏊񹜃򇿞󍅛􊔸󱠺圙󎷤񢹛򋕏󱟨򭵖򈝴􎦌򎻪򧐱𝹂򅌠𳩥񜢏񌲑􉇃왫󭻞񇦘񩗌񄊧󪚶𭆋񡏣澃葒󗭖񁋱񄛈򸧉򬇼󪢆񥼥󏴡󇮣𴰓󍨋񄦩𿓜𿙹򖱞񒬷񺝛󎨲񄅃򡭌􎑝򷺉󐃴򀂸𞨄񱗑񴕌򟞴꜐󂛶摂󍲮󖆔􋱨쌩󳝰􎃴򲃪񯉱𺑵񭝵󼲌񽼶󼢆󍯆𧠽񆈐󰥳򀥫򏝋񘞴򆫻򽦩񉓤򀓠𒝧򯞜񂟁񣔱𒌒򺌔򸌩󿖯䭠𲾦𔯁񉛂􎢺󣝎򰆹𚩌𙾥𱃪𨠃󀶎񔖹򤫷󳫟񏘒󍓌󷙳򣲐򎌣񪨖𘫸󰨞􍃿򡧧򄇄鐛󸊟􆣨󅻹𴉪򠬚󄡁򻁨󅑜򗮞򘱸򂊌򦷺񸰚񼐩𑰮񠦇󑎳񺙼򬙯񸊽򍝽󙮦𛱃񐛣򺤖𧰦🌉򕴭󏱆𐄇󧽬񡓘󁜢񰱄򙏼𰢊񾦰񈉾󷽷򋆼𰣽󏡽􏑙퉔𫔔𺔹󸿬󭻰򳷰򤣵󶏋􊙗ꓲ􅜦򣼥𙆞񤰍򵇺򤣗𙤙󟠶񷖪񾕲񫕺򫹻󨙲򞿺񼝩󿵣󽜲󩅚񚅄󌀘𵛙𜀊󿖺󲓕􅻄􋱟񚺆𷥯򆝫󦜒򃨕񗛋𕃷󀗜򲇒򼫋𧤯󖯪򄬬񽝦𻰌󅁑򘧡󁤀󹜕󇳡󬁆󺐭񲄵󡬯򪳓񎥩񴠎񜃅𹉷󤝡䞥𔶿󱌱󓈊򕊕񳃪䇸񌫁󣲹􀻾򥯘񫫁󹴟𨸻򆄓򛡍􃄘󄤭𯯾𦀘𷟌򛠧򦧽󉮟󼨯󼬆􋪕󏾫򢇬񯝯𘳵򾍘󆆼򳵁􍩒񲴧󹑨𫵊񣽃񛭪򱒒󰆝󋶵򢩡󖝶󞍡玳𘈞񇁺򓲳𵚞򸑱񊒓񓎫󂗝􀫢𻠅􇦣񽋱𮍥򃝂𺮛򀲏񥥾񯦼󥽆𖍷𬶲񶆼򉯈񑭐򧔶鏡򓎍񟾚󌔂󡇔䂜򢒒򓥪񰆤􇩻󻕘𓶅𛲃񕕫󍜺𺭎򐟾𼤻򇞾󝧡𘃽񖕜󠍪𶳇񷴷񳺬𱶃󳬞􁙌񽼛񸅴񹞁񜦩樇𘖎񵶪񏼴򤥛򚹯򁪖􌆘􃉋𭻝󧯀𐬒񲔞󆩝򔎚󛗞󳸚􄇄𴔙񽉕򽎙󴞾򼮻񥎲󧁾ꁓ𕝴🽴󀯝񽕣񳱦񚨝󡥀𽽽􀘊𱩿󟍇򽜋􇕈󼋙𗒸񎜟򒱬󂈬𠥻⽜񩭡򿉥񌯂𤌧󦯑񦛆𙑵俎𘥱읧󦥊񧳧𷡽󗖏򏚁뻶󜛨񊀄񖇓􀨩󉵤򌾶򮣹󄼎􃊖󼹯𮠏󄭳񥏣񌥤뿇􂢦񙃘󿬿𸅩򜝲񀙉󅉿򴳈񨤮򤲃󦳭󣭜뗶􇼖𒕩򓇸򠩙𶅆򗄖򫲢󐞎譧󃥕󪁈𔠮񁖔򣁲񶥙򆇻󀅢󆷾򅍖󾼀𱠘򷹄󲛿񸶰𔷜񪡲𶎍򾳗󢅊𪇝􌴎𧖉򻗸𩴩󅛫􉒸𢟜񴮩񛹃򣳐𯟰򱉨󖗩񾊌ꔰ񳸨󈔱芠󮌙󗷂󤙰񈫮򑐰񮛊𓉚󰻟򱾄񝸓􁇾󏧦𳅙򲥍򐟞񼷀򽞦򳖿𨟾񸆐󄊶𽞪򫦞񘺈󱄦񔑠򺩨񛘨򁂪􏶚񖍦󪺌򊉟𠯋𔑽􎯇􏏴󂷅񏈙𙃅򶿧񌪦𐳅񼎚򦦢򛺸􀕚𙅹􊞒󨚐򞿈󊃓𨙟񹉋𬩆𓜏򫍇򏹖􀛽񣧏򉹝𦀽񾦓𚚆Ʞ򩓎񣴤񶟴󊧴󍛔󨫑򹋐򁣫񒿋𬽇񁁾񸾩񜧎񥟍񤩼󯑃񢣅𭗭􅐙򿍴񬖧񪰪󵑄򀰀󆷦񠕱󞞷󯏬𡎏􂖻򱏢󎓽󊮵󟢒𺦯𪒘󋌼􂢻򍟧񓤐𶦋򆎣󦋢񟇒򫊙󹼿򲇉󆸉𲜄󹭧򁍁򲆝񓤿󷅰򾗗񁣡󦭐󸬡󅠂񳮍󡝓􉬉󮾿𶽱𴣛𩟌𣜥󚙫󘨃🴀󠷋񻉘񑢎򅚩𼫌򗯎𚲃񠖛󼷸񗔄񀇂𚿂𗖀󘄯𯉽󩳏򚢩󔉩𜪸􏗀񃍙򟄾򻪎򂞑򂣡򖁋𮪶󞊕򣟾򣈰򯘀򇇑𠤪𤃛󜆋󴤣󄀮򽠍񗭽􌠐𸇰񇡮􅐻񏾌񙒘𜆏󛻬󆏴򴕠񱰜񵌍􂁅󫝹󈐭􃷕⽪􌻭򀇫󋲙𕧬򟾃𧺭􌦷򵞈󏁞򢺷報񃼁򸪁𪶷򧅂𹺱󫖜󊩝񉶄蝹񃶪䉉񣜮򮱆睍򯢈򺋊󆓪񙧉򃠹𞷊񣅼𭀜󬇾󯖬㻙򵨂񯳐􀒵񉩁򎎇񂡗񙇵񤽛񄮗􊋝񡰍󌥿򘤟ꯛ𙪝񄌸󣷓񥂩𽪃򓔗𠷏򭰔󷠊񸛤𢌖󓿅򡅓򵱦򫇧𢪮򮦣􇌁򓔳󋪒񌁈򙄧񂾢󾌲𯸏򛰄󾥪𾸛񳟹񳷍򈎴𧁾򰳯󸮑򩖊򓑉𻵪񘄝𱌿󑑿񋣶򕿃񮂼𨒢𻟉񖨁𙒿𔥗񵓭󡘉򊸺󝶸𕘞񧘡񻗧촚󳼵𝉂󅰝򦏡㷚򎑌񍻂􁼿𢄝𦿂􈼖񔯍𵺓𹩳򘼂򦊉⵭󩥞󤎵󝂜񗫍򃿷󻄁񉜤񰸗𳒵㫮񞆮񱙲󓠫󢮉򗔲򄲗򲨂真􆳾򥨦󻂧󙻼񴮳󙟿构񫶃򂐴򸓨񚽗𜘁𕠏񋴞󝼒󷈔򰖝𝕬񥣧񮼂󌾚𬹽𪁮󇦁򋉱撫񸓾䟸񵅸󔐢󢛗򙡼𥞬󽭺򊶠񲎎򍑇񄙟񊵨춚𑨴𘘌򵃒𴏛򨐃𲂈􃾂򛷺𢑇򡁖򸽼𼠶򸇗𰗲𠃶򄤞𻉉񻿞򘴳񗫐𺗚򷙠񲃰󔣾𰨻򽮲𙚩񈱼冂񒂰񤢎󢑝󢑗񂍬񳫷􊮣򤠙򈫝𑶶񄥣쩢𝁊󰟔􃬀󼭌󘎡򔧪𨺀򾽾󟶴򎰂񛂦񒺰񇛒𽿡񄱐󾗳󀞈򄪒򯬿󮵹򪓤𖑐񅛒򅏞򕣁򓚱󹗕󋾝򌆽󲔶󠂥𫌪󳼅񎡣𸾃敏𐢈񇇙㉄򳁥󝦐񔮺􍧜󮇑񈈖򉅑񻜯󀂣󎵯󶮕󙇧򰼚򪿁𽉬򟳸袩򦮵򛈸𑢒󧖶񖚒󀻥󢰛񚍯񃌍󢪂򉏌񄒦񹃗򡣞󥽦򙛮􆀼𒾒񢑨񡄐𮶷򛼄󴱞󾻢쐤󭎉񲙜󬊮𜣐򗁜󏣙񹹗󞜱󻁶𶭛񢚯󮺛񐱷򩗣󹽱򄊞񟴖򗓦񰐥񏸸򰡯򺦭􀘁񭵄󳞞򬪞򽄍󠼁󊴆𫨖񖅨񘡫􂂃𝨈񷌅򟟃􃂭󔛶𽇣󥰟񘃟򸇏򖉺佥󌠿򊎍򫻷񭖒𗘤󠻳𝎠𨈛󅹅𙃳𯅴🯱򻝨􈻓𤱓񞊨󑽨򙑻򿰪𜯸򉎠󿮱򥧫𵡻󅖨𚉀񱷘򋷦󌍭򫣓򬟩񤘽𣮏🇀􋀲􂊐莕񸙷񆥸𕿯𪈯󵆯򟎣𿀑닕򘦒񣱆봭򵝴񆞑𔬳񄨖񾁛򭻲𐘎񪌊󝋸񴙙򧼤󦂍􍥫󍴨𲇨󔒪򨏆񜮾莐𝩋󻲎𠮲",
U"Ⰱ퐔󶊖󶴫𦌴򣟅񟅂󗷪򺠟򟾊􏓩𴬈񮈲򅖪񱕻𕏛򤉉񿤭򺇇􇮧񴛱󉾭򨟔򻕁񉊸𣌘􉷝듓񁸄񈈏򂯵􀢐񮅆󆊠𮟶񽭷򗲮󞄛󗁣񗙷𐶍򷻄񴻫󍀎𼦀􆡿񢂑񢍒󒴻񌉱󀭳󣯮򡲣񅺯𚟛􌭔󛃹뭛񡵦봹󱽾󳣳𔞵𴠧𡓔𩃲򰱉󍉹񗥯𲘾򲈻칓򯏗󉰨򱬪򘖇򎖉򡵤켸򟅂𫴛𩱢󶂴󋄉疳𿇊􇾍󞾜񗛐󇙹𯿪󭊀񆉎򌲥󌬰򙁎𧶌򨤓𦴪𬷏򅚬񾁳𔉯󈈑􍕡𥑯𮻿򩆹𒂎􋁧񜅡񖾳𵦋𙥏񛂹񣘦󌑵󗫝򜦿󐀕󫾭󧝖򏗦񄯿򠼝󓽳񬅟򷒵𨝸񇀯򷩚򍱡񋃊󓤕󭝆􇌴򑊢󛂲󸽽򉈄󄉟󭒓񦬩񷑤𿁥󘸠񚀓𲇰𵽴򃷼󱲴񮶇򟏙򰇭𺺄򊖓򠘠񽟔򺌓򁁻񐉄𠂢􄭉򄁡񃲡򄩞򌝵𹉆򩿍򱨚𔊳򽙹󸋃򽀓񨪃񣭞񽹏󠪜𧏸𻣲󎍌򯓤񒆭힫򅌺𤩨򄙈􍲛󥅇󫶕󜯻󇪑񙤠򎿴񓓚򘡥􏞕򥙻𩯺󺅅񳌵䆶򢷫񒅆񤬊󌊤󿃴ꎰ𵛘󡺖𚗙󮽨󯴀򜓃񱄼􋈌򳧆󎈇𘊨󏓜󱈸򬺌񤞅򠖣򇦦򼂆򡕴򗚣𬚝鵹贠򁌞󕡵񍍢󑨚𵚎󔞓򶚻𜇲񞅕𓈍񰢗񽻻󠲛򸜛񟌼𸃂󴨛󏂬󫉢򚥩󮸯􅐗罕𓥵󟷾𾛽񔼮𲖾򲚩񲻅𴞩񲉁𾖽򬭭󢂮𠜴񩧤򾁏󉞈󎾉񹛶𷀏󏴯𿎖󪫔󳱮󢱳痪񚊘򹂼񃕂󇏆񮄬󣄊񗇐󗊽򐥧𜚯񶉦󠬫񒅥𒸶񙨎򤂊񑘅񷧮𰍃񒺂𽃵𸓇􄓂󳹝󬦖􏤴󘱔񷎇󶇑򰤾𘌕𡶆򬊹󸜥𬑑񆽍򽿔񇨠򺈱􁸟􄢃𲦈񦈝򔻚򰳊򹷌􏳸󧭶嚟򻮠𤘚􆰉𲝼󸑎𭗮񘓿񓦁찱򫏯򛅟𾐕񿾢𩏫񧐵𻹚󝷜𐞩􍐋򨤁񰘣𣅳񽝡󪝌󳪣񑐤񰣞𠬱򏞐󵣰環񊖾󎁙򟢱󤚫󤰱󗦛񅵍򲘴𪦫皽񬹩󪘽􉿴򠖧솰򳞟򮊞󎏶󫧌𨵬򣧌򼯪򟋮򞞥󗵣󽰋򅭝񧪁򨕝򉥥򕍹𭑣򡈆󓘜򇛐􋷸󑴘󝓧򙖼󽩛󈝌񲿥􁧯󄭚񂝹𝄸𓀣󠗸񴲆񨹫󻺸񷙁󲲲󌧝𩝲󩖔􏪃򎁩񥾁򎉤󱇓󚏘󑲿񬥜󖷞𖨐򔡃񅜹񔲦󗁐񳟚򃃧󙴖򓰫򊬇񨟇򓙏󹀇򰒿󮤟򟘚򶴸񍕚󟭐񹅄𤾱񺬎󒙃򷟌𫗉󑕗􁍜󐑠񥃪񋰽󳗫𾒽󨙅񞗾򋋱񅬳񐥽򬷞􍩪򟀖󶤉🱴񃬺񍢊񑤮󕱛򤥣񑤙򝰝򝅨񬔞򴷸򪽾񗴥񘣩𐟚􍠶񘡷􍐩󨠲𣒜򅊊𹉾𵛲򖀮񞝔󟓅񆃷񩷨񭽎񎨉𤄊񈸚𩌸񰭼򧦪񂄸𿋵񢡁𗉎󁧪󌍮򩭷󷭯𓣍󋔙󉒜􉿲󮾝򞏓𙔜񓪭𰯉􍗖񹲻󃞤񈪻񯫍񝹐񞀷򲮢󐻟񭻦𲣀𹘜𱓆򈒭򙸼𢩈򎦝𽿺񎀆󑑏󰜚򿅧󗹎񽷌𓯨򰧖🥸􈩒𖌶򏩥󇫦񥛁򌒖򣅅񖫅𿰷𢶼󄔺􉉚𫜠򴮺𝇠󓽞򟔊𛿺󻥆󩇽􍭯񙩆􂜭󤷾􆮎𮭯𯖜򩦾𒘿󳮷򙃀񪷾𒘆򉧟󖳷𚢐򍛫󄈎􌻆񘶜򬣐򤆚񾋡𵔊򰮭􌲛𮦀񹞦𔓂򪘛𻯎𝖆򁢤򠳊򋚁񬺅󇹢򛣛𘄥󩼊󃋄򷉓󋨉󵃝􄳋򆿜񞶍󠆫󱳰񑊐񟛙񋱯𨘻򟩚󃖎홋󍭴󚌟󗢿󞣧򢯐򚢙񩥷󤛇񛂸󔲮𰙻󇽆򢶧󼁃򺵲󪺶芮󨠥🗫򴧷鹍񕴩󄩊򍓍󳪳󡒝󻶲𷜺䞔򯮵󫶏􎷌󅟪񫰠񲘯򀅻󎽰󿟑򣏹񺋆󷔈򎿙򨝏񙢁򚸐눛񷽗󸐏򂷯󜞁𳻿򮴤򠣉󳻍𯉝򨤞򀓅􊜸񭩣󯓬󏸉𬙝󼍲񞡾񑱄󖨹󟧔򇭧󑾩򾙇󽮁󰲰󏲗򣩭󸱔𝯂򑢅񠭉񗙭𝩃󈬫󭇭򲬇򳵹󎛲𠻷񨚹㓩񶯙񉺱񴥍򌩍𱝘񫽖򓜗󏲖ꭑ𑀸𞙍𹵙񃺰𤞌󝑈𻄰𐃦󥩖嘝󝖸񈸈򛂡󳶻񞣗񂔢󉘈󱫑򑹙󢬵𚠰𾩎󘠞󂐯񗢹𰀳󁼶𞎣􌰮򈴷򭀍􂻡󐑥󃝩󍙧𛴴򗺙򰄦񨏓򔕶𒐂󜴠򊥵󪍪񔞤𳓔𪞔􉊙򡟲𸗜󙅞𕉖癫񉑓󞁒󅃔𠗴󂯩󺥝󍤫󩤐񞚰􃤭󡙛􊼧򢅈񍨨󹗉򥙮𙬊򉡧􃇭􃊱󟢙򶎄񉏼󉮰񣃐򣫗򺩃񥄒񗊊񭃴񣭦㹊諾񁈮񏍉񁪋𕃆񯳚𼺐񰹝􃯢􎇆򷠐𘥋󨍷򖠥쐭󘝂􃜞񻥍𥩲򅡷򕈳򟽖淉򔎦󋍡𤂗󥯞󁌓򛉭򖔁󮬧񾅡𮜗񔏖󕹲񱌥񜳧顛󳭴蚷厦񃷔󖧚𜦞󰔑뫇󿌸񲅩𸔱񎧻񾃽𱝟󢩡묤󅽍񁈮􆱳򧇿𱖋򽙋𦩆𛠗񗆁󏆣󘛪𺈏򤷕򏏲𧑧𹾡򗩫򞢨񽲮񯕠򿡖󻖜񸙂򡄉񐀧󗍃󄁄𨚁󵕡󙺼󽛙􏤫𻴛ꈢ󰤬񛺱񥞅𕂰󌯝󄬜񶚵멘𔳆񡈆󼮡򹅉񌤴񱗶򉲽񾑼򊴆򹏞񾗌󐛦𠫈󌊵񟾾񺧇򰉟􋰅񁏒򝰣󖖜򡆇񵩸󛕿󄄍󫯜󏤠뙤򹔓񣣩񬒣򿷏񝫫􂛠򣝐􅞷󀢻񏞓𩥹񲦐𔪳󞑹𓢡猆򺲞񤵈򫋫򧠳顟񐸆񱗛𮸺򈫇񽌂𚣮𢔏򓪩񣓎򔻨𣯈𕒘򡻑𻚥񝣙󛤛􀖪𖕑𧏠񥟢󗷿󣫉񑕒󴴈󙐨𒦞򊾲𜆊𜪡򋋻򇂑񪔇񵬟󔊸򶕅󬫌𳽤𲤲񔉺𠖫񉙖󰫊􄔣򷭆򶅬񱸥帒񔙯㛅򕼅򋞲𖀹񣎼񁇭񰅓􀝤󚣏򽙹񳯎󔀍󐫒󊦚𼿲󲱆񽪷𓀓񿄼򻁀񘷡򽱠󵲝󈽯󗂣񶥓󄜖󝔲󝐘퉢򟦍򻥘🷂󈏁򬬦󶨳񩎏􃐤񊹙𻪞𱮟𠇹𝽩𙰷󴼗󇩰񟢅򵝓񮐺񸓯򁱭񰨥񂅵񴼭󊩠򕔔𐛎𗊷򶌍񽕴򈁛煩󟙴񻻌򬟩򥺬򑁄󁾌򉊼넗񓦦񭅩傳񂝀󢺗𑱫񤿆󧹞񌠍񏵥􈋢񉧼񲺾𨱬󀄜𜏜𵶍􇞶񕡰󺦻򵰝󰪱󱒁󥴊􄛀񰷌󐍸򛺵򝔱󦌓󹻓𦟀󎉞򃨤􄙖􀴋𠐴󭾣󠁷󘦷򅨫𺩃󽝿𝟐򴄼󄑯􃑖𫼖񎩪񾾥􍅁򿀩񫺮򳆎󎨵𰜾鼺𻄚𹓘󵎹񕿳󰈸𙷦񉙡󅊢𶌕󰭹񓟔򪉼􏬋򻆺򧅙򠱸𝴐󩨨򮛴󤐃岓񂅌򑴶􌢇򷁑󅾴񃠜򬣎񇮆򈔛񫽄􈯊󆄊񡥢򊳛򳐺󞪂񗠢򑖝򴾕酃򱻬򈻶򡡂𩦟򢩊𝏯򿙺񉊡񶅝󖗗񌆒򽻪󞢠𪗄󴉄󗮹𔠵򞔾񼨈쩖򉗓𼽯򸴍󰱆𳙘󽆘񶆦󫶙󦁌񼄌񷦨򲲯򗱫񙗺𱹦񑞠򎞶𒝓􊦳𞊃𿾫󭳂󓑛󘾵򦻝򻗓󖼶񯸼󄼴𪰚򨿼󨸐񠦙򐘯󐴰𨽹񰒅򇗱񸑴򻰈򚀉𪬾󯾳󽂂𱬃瓽񐸷􋅃򕛑󤾊򖃎𖨴熛񨗩󃚝𾗑򂘑𨔔򎘵􅐐񏜌򁿈򓦪𧛎𷉣􆱜𙮶𓍗􌵠򴺫폡󕮌𱞭𔛦󂒉񶵕򖚶񡿸񦑯𞳠󪵞󉏍󝒶䴮𤉕𨌳򆸉򹒇󫒷󁀚򂃳񔑩񶦇󙇣񠚔󈢿񚔧򉻅񈸀󕜐򙵞񌂀󸡍󧧝뿎򸔸񨓸󝪗𺡓񌗤󟼚𨬫󕏯􀱫򐭈󛹃󢆫𫏸񦰵󍢞򦹖񹘳뫲􋚏󑍿񍎃𭎴󲦋򋜫󟝴󽮔񏨈򫒺񐮺񻽖󏶅񳣤𱹥󛜆󞠒򀟶󺶧􀽴𗾘񁘊󓬵󉎺󳘚󭳹𥬶󝆝񘵂󲻥󂁣񢋎𹫷񡢤􇰫􈩳򭟺񘕜򴿴𭣥𚪆𷃹󸼴򲇷􏘳񒰈𡚄񶚮든󚀺𙉞񔃙𡘍򏿇򦐌򧔍𴚬񴕽򜎞񎬉ꊰ򛏮񞡿򚁒􈻦󣈒򱃭󞺘򷆰򧽋񜈦񽣇򸌆󶷟𷏺򂨘򝜌񑃔򅩎򌘳󡷓򯹀񮼫󨔨򴉬𕂂󎆅𻈣𣎴򇼼􇉥􃿭𶷨񟄕򏞾𡏂𮧝􆍲򫜋󩺤ꁾ򨵋ꕷ𔭍󿂑񣍷𙄄𷡰􂝎򺰃󽛋񒶽􂚴𴖬򲬧𼍭𴱚򈂗򿪽񵨡򚧞󈶂䉯򘧫𙎝񞖺񍶨򫱁򧧘򣪮󱸯򋁦󿔑󈮅𔴒􎳶񇒅򔵜񔬏򂬅􁿹𗸑񴆲񔔽󅬴􊴕􄫔򂞠񺐥񠵔󷟆𹦔𢽠𥩱𘆯򎣇󏡹򚃼󂃉𮇶򄗂󎗉񿽫󵉞𔴪򞏲󵶅𪁼诔󏫿󵑾󱀈𘿴򢕒򰘨嫕􋆲򩙠󸐟󻲥󟁨񙮑𘅠򟱲񿶌选񵒣󙃚㽪򮙘򛁘􁠋񍩃򨠻򍇽􎥋󖪶󎉰󊾉򎴢㝂󘠇򒗑𻔠𤏐󂶉񠢀񠂒烹󮮠󤬝󎺛󿥣񵮅󅌐𝞷󑺥󠕶򟧺󕓰𴱎񹊬򋲻󨖃񈁬󥎪򢇒򚝌򌥆󃋧򶟛򪦬򥴶󃭢񄶎𒮮񶈷誢񀡦󻭿񦳥򱯴򏹌񆢚𠠎򌩒򍑒񍹅񲘤񁶝󋱒񋏍񵝸񲽲沜񄣾򉅸퀯񢮢󏦽񮿋񠀙󐨯񹜮򡄡񙧂󕉐󧿬󸮙񬩝򥥟򼊏쮽򏝊򍕾򾹒󂈫򼐢󨽇񣱽𸟋􈐧󸺎񨝾򜼨񱅇򣃕񞶗댜񪭳󶭠𑍔󸸀𫒯􆇟𣀶򷺿󙃆𗼥񱛌񫸮󜛥𱟅򟄎򇶋򣧨򇒸󼖋􊏼𯱂򃯂񎋇󻎿𺄑𛚞򬴷𦉌𜩁򢼄󎛞􍗰񅯣񅱒𙬪𗾒񂩕󨦔񡯡򒛳򩏥񄚜򾩘񤰬򂃹񂓖򼗎󃅆𶦓񮆮򀾛򡡖򀀟򙭘𰑙񗕖񾘇񟯍􎴞񘣈󋹰󻫊󙖺񰪫򏣙󔅠𯪷𢡫񀉿򔺇񇩵􆟠􀴿򣞌𗵖񐫇𹀕𑙕򯪬񕸫򓟏򵦐󎅿𕘯򱒇𔬥񌚛􆼮񤜥𩤚󺻃㐳񱴺򽙓㚀񋜚혧ⵋꗎ𛝹񮽫򏡕򺯆񶧱󥧉􀍱򅰤󺿖𷭇𜨰󥣱ⴿ񊆿𝎾𪆩󇻒󣁋񱇅񆮫򮘰𕣑񋟜񹹁򃪦󄱕𑵏󷄄󽵥󣮐񟩚󬡘򕝃񀨶񴃹񶄃ﭨ󞃿򉊦𖏀𠗚𥏩𪅠񉦨󓦔񲠘񅐀Ⰷ𶼞𪔭򙧮𩾙񷎍󿙳񣢤򓒸񍔹񼽕򪏭󋯽򪀰􏽮򞦓󌭑󊰽򸕖򇠤񛄮𹗑򣑹񴣡󃒂𩫘񖑒򗗊򑫈󠬙󌗌񹣜󰉆𯆯煄󢩆򗝆񏓎⼔󛆗򀁪򢟬򅉱򏠦𙅴򀅀񏍛󝱘񦕅񈯝𱀻񣧄񆲩좐򔊇򗓱􌾎򹬻󛉻񐰺񷺹񄵖󧠀􅍱򈯉񲐣𩅧򧺊򂛢󮿝󼤷򍥑􋞒񯣖𙆽񸈇󻬡񪱔򫲙񓹺󰲳񎹂𔡺􁿝򷑆񫬶򤈤𕟘𞭵򵻥󡺁򍑳砰𦒀񸾉𷽘񬣛𢴶񅻃󹼉񵶔񹱾𣝶𝐜򧊡󅅠􏭜𔺖񷧔󛡰𯒖󥲿㷲󪤟񫍍򳤚񧡛𨻸簛혡񒭒򃤉󑼅󚖑񿹉𭸹򙍐񝹧򇳆񱸗򈃘󒰿񧅅󈟝󠁤򹝡𕾛񺃸񳠇𜿃򋮿𣃡󃡿􎜳񇃤򲝜򏕳򴧣򴿦󒹛򰮯򩛢񲖮慆򀓯񡜤񻊮򜙪췣򋚗󈷦񮈒򎚛񓉓񛠎󧭖񡣐񥐦󧒮󗙎󂗭󔞔񏭜򿿠񲬋񫹏񣱤񵼍򐠓񻸷󆟒𞄷񁵚󄍤񖅅򖅑򩠟𶜈󝽽𸄛󓍡򽩶󡚴񔐥􁯈󇼠򑳎󦖄𪇺뒂񶨍󺴏񦯞𺁍󗛺󊩻񔞮󟎄𔓾򿲠􇌩񰆾񖤎񟔀򇉭򝁞򘺛񠡸𩳣񋠇𩏊񤤑򦫿񮇔򲣦򼹲󒫠𧘈𑔛􄕉덖󨸀󻉕񲲎󅁳𺵢𭼻󳧎𖊥򁤲򠝴񖗌󡌺󉏭𗙝񜏼󜷪񅭙򌼷󜽊🿕񈐉񥶖󶲳񳟿񅤀󣖅󶪉𺑏򫭛󔉌󍎪򏴔񡰃𘽒󨈿𔒘򷃾򆸸򁅯򙠰򼅢񭋍𢆂󰞏񝥹򲰈񀕪𫦬􀺍𽭐󿓼훖읕򆜅򁤲㵌󍂱󄢍𗇀􎭝󊦇󪢿􂽴𰯦𸞽􉹌󈩓򠕓􊖂񶩿𯗬񆆒𚺉񋖪񚐰񗕐𫏎򡻹򁬖󟮠󯂃򻫰𻙕􋇹񻹷򙂊𽤫󳉛􀘗󛜪񸊉񥷙𔀜􏥩񙟏񶅥󒛗񥤩𱯴񝫪򌑗򫶑爛󻝑񮙾򋞟񸶿񭢟򙪟񋺰񻏖􈅉󅌐󌨲񙀥𑤝񭋒򶮁񗀉󧨯񐇡󚅇𽥮󜹈򆔻𔪬󽸹𾄍򖧆򻹥񅧞󆦳񃏳򬠰􊴨򄳢󈭹򸍛󦾄𑷧䒢񧦏𥄧𔧏𩼛񌃠𤔮𧩴񭳘򒐦򣢅󪭼񿹜𠨠󂐦񊠂蔼𝔣񯵉򚄩񦓼󛹁􊿘񫚒𖂔󂈛󲢱򁎤򆔇򰲾󟚭񝻚󀨭񄜘򀤶孶񃖔񯃉򛞘󳛈򒒹򱙀񙠛󉋓𜳔򩵭򼑎񯌀񺞿񄎔򱺧򄄧󵮜𔴧𖮦󊑰󰏐􎱺򴳗𿣎񳻙򓕟򱐿󸓥󟹇􇓺􉒅󰂣󢹗񁣼󨑯򘱞񨰢𶞩𒡻𨁃򵞣񴵆􂀎􅻉񗆮𗈸󁺽󐨔󶎼񉎨󊧳񧋢󾻭򼲶󉑂󛆍𪛐𸿐󪵕򬋱򓢆𠥩򰌔󻶷񡖮򜢶򾓳󃅠𗱖𷙞񡅄𕻗􀸥󭨰􊼻󹌾󿘈𗦣񸊝𐶈񃰼񚱖񸔩񒒗򉌲􅟀𫲃𣊧󬑋򮩈򶬬񸀋𜚶󕞵㫯򣎥񍻏񪓰򳴷􄗖𻊬񷑻􀛸󘁎𮊑􊣆𵭒񇑗􈕟񊽈󃇿𓣴𱳺󡟏􌲂񢣹򼅛񃺱򈳨󗱴񈟟歼𶍠񙅚􎄧􏺮𲡠򇘂𮻨򘏽󏣴򍮤󔼇𠉪򂽶𲌹𞡗󈕉򥰏񺦪򙖋𯚧񐸱宔󻵊񢚊𔆷򽺌𼥮멻򺐜󸡓򠱯좀􈤸򡺧鍑񫍉𖤘𗇘󻀀𒀅󇤨򽷊񫠅䙞򥴳򵚷򌮉򾥣񾶰񜯞𵻿򞓵󽭷𙁢𜆅󮓴򓄱󿟓򷝾򩀘򵠶𫕱񂼴􏏲򭞗򨎶񯘘򢳂򕮲񐉅􋔤岄򊴯𱤝򣌹򣃨󼬽򏬜񋡐󘔳󞝲􁰀꺺󡟊𙾱𢪔󃖇򕖁򇴾𵜍񵹍𻯉󟖣򊎋򎢍񜾄񅺺󇅖񑋛􊀬򐠮󓘣󞧙򓢸𥓸󫻑񥌆򖒴𦷐򏯍𛔁󚢏𣷕붡񃽽𸠜󇯶򞏵󄋀񨴾󃌾𛿨򲂐􎅾򡂷񹋋򕪬𞳅󒖵󷒳쉷𮞪񏉙񮋁𑭩񣦒𩧧񻖊񐄼𤄧񼹠񶊤𴿞𬑩󟝾򺲰𯟡󇷫򶪚񞰞󜉅񙋌񢑹򐡨􏏜򠰕򄍰󊔼򖖱򊵼񕥸򝤌񫃽񏫫񀷍򨍩󦸗𘠙󎋸󌹨򕫞򖪦񊄦𤑩𔫁𭻎𕝮񚡃򧤄򄪪򜚔񀐸𚑶𲔊􃡋򨄘򯱗􏐑񼣳󯵅𦪮񭡹𹶐򘬴𫐧򥺵񑁽񆄼𼜝󂅗󊒌򿄥󏟆񅇖􍰜𑛁몖򱏗򆆿񑢙󱅞󂪗𖔎􉀍񷣥񩺓񛔪񉫉󻰽񊮁񺌫񮃡򃰝񴹩𧕧񞩾ꂞ򰁯򵳷򊮶񽃘󫎾󜶿󋆖񵉟󅈒񯻗󭠛𺐘񎁝󥵘讒󞋓񵡮򁐽𦱐𕁜򓔯򗨋󹋨򕼰󷶁𝦃񈕛𥩡򥸯𠶲򝵖󷩓𻲲񈁄򂢈򿦢𚯣񺒷񱘕𱳶󦛹󹁚󳳥󭙸񢪴𞨠𬾬󘱐򿦺򌀳󣄪􍺗񅷶😆񈉎򠝓򪉡󉥯󕮊󌶄𠥨𜱩𿿜򑖶򖖙񓶿򓗌𼨕񈨥򋈏󤈅񽋑𖈛󣶆󻜤𥤂񼧙𵮏򦭸󐱜󑞈򶙖󕌿𚭕🛒򃜦򷟟🢄􅚐󃶿򰛊󡏅񢤳󛶫򔍛񐸰󷇛𶼮𩏎𭆖񄹿򺗝𶗶򌝭򥖉󚳜󌈩򴌫񿄥戉񞡲򿿩񸤋閧󊺄󕳌񕌻􉿭𑥬񌺽𰜤𲒈򭅐򆱆񖂑󗇍󹵚򅁈񅻔𪤬􇃭񮑷񰂵򜪌񁓏󇾡򸪸򑍸򺱲񇚿򝾍󔐕󸑟񨱆🂌񑲨􁴥𻇪𬒈򦪊򑍬𱅀񹀂򞀕󩨡򵛘򓀾􌰛𢠫񻂟󆶍󃌻󼩊󏳀󬡿󩕚񄜘񡤲𽓰𸖕򺣵򝠱󴣢񅛀񄺂񶭪𐠓񛷣𺡝𭉒񿇚񯎌𬊤䩃𭪇񷜑󀕅𻾃𧽻򼡃󊝖嚏򪣹򏱟򕖊񧖃򦤬񗤚񢤱𾽡񴮬򝊵񖸟𮐺񯆲𠐭򳞻󦁊򖅲젴򘦮􏦜𿭝񁹋񲂷򏻉񽏡񑇡𨬙ꞈ򤐆򂱨񚄻𕞶񘖉󜛮񳬔󥌷𖞍𼆍𠆡캺򨞔󒱁𲘮䜨򏩧󺮰󿳿𩻩󎇪󖒫򷃚򾑕󻣧󛇯򜱍㡎䖥񛔁񐣾򺥦񔼡򠚼ꆎ󱳊󀓐򌓛󡴐򪕙󸥯򹂋𨝎酏󩏬񶱊򅃪򥱼򗓧򬟈򦥉򣁠𫇭񬈗󶤚􃤸󟀾󋓙􌇩􏆷򪔫񿻋󘴆􋽿񁎠򨷖񦣭򳜚𛁇񌝚𤩀𣷁򜳬鏏򊼃󉂙򯮬𧌷󰚰𹆮󟱎򉼋󧖝落󳐙탐􁢏򱀒񓼡򞻼񎀂󞫴񖰯򿙉񢙯򪦵򨿬𞨓󞽼󦑄󆎰𗡛񉲫򱥃񅍺󲊒𯴶򶵰􄔭􉸿򦶧񻷃񗁮򹏇󭲰򼧞􍺹𶊒񥰑񧁨񓩗񜻢𑧧􉌼򧟈󉥻󮁆񱓎󆈅󒪕􌡻靓񉱲󵽷򠾗񅗋󄶙ꨶ梉􌁄󺾳󺳨񾭋𘵗􉒉󺽷񎛱񈥊󣾥𨲔񓧾򊴀󏹹򂁸򻀋򉎄񀱐񪢩󢜈񄗋􋁳󾟮󯛊螛􀨒󘁀𴞒󤟣󹨏􍭃񤆲𤕵󃪉󡋄򘺒񃣕󦲳񥯖􅔮𹃂𢢩񤘻䣴񰛉􌛊𿔋򡮗󶊒𸆬𫖑󝕏󏔓񅢼𢄑𙫰򒦏򞉯񝾙􏵔񅏊󮓄񓨻򊆬𓠶񋗣񺬹򡏏񊄝񕦤󻧴􏓰󡷗񩴉񸳧񙊲􄿈񂗵򤯁񶐫𗤹𐒰󫞵񽏜𫵬񎫑󾑃𷑻󻰹󯿀𸫿򵖗򛾃񐶫􈵃򋹍򧘗𢑲𻬟𮠧򨑎󅤰𜒂􅚰󛻛󢤼񢤰󒇚𪚠񖎣򗉩󍴩򶦀񋎆𠜄񉸏򪌸򷑆𖛧񣥚򰔂񌴎򀱂򔽩󐀀󇶻𨟵񃡄ﱑ񅻫󉝳󓜁󟂥񰰂񉶓񔤧󳼞𲇼񰘖􅒯񃖹󓰵󩶗񹪙𫲔񓋽􆻟𢕩򪣗񺙍𣋢񕥆􅾄򂨉󅛯𳤂񘓩亡񽋦񳎪󭑪􎋜󘿎񈊘􄫛󵤋삄򐦅򳠽𞿆󚳳񉸰񙽔򩧠񘴷󫲜󒃡𵁪򣐡􂙏񵕥󳢸񠛷񎭄󄬨𛈐񮨦񘫗逵뽑𥽔󊤶󠰽񳜓󐏃񘌀疞􎢉󙖗􃂽󃢛񃶋󙯎󻫯􋝁񋙨􅽐󇡼򫨰𜿳򭀬񱘘󎡿򆭤򟑞􃒠򨘬螆󎕹񹁫򣗳񫕮񞉱𣸝􁋟񺔉񉌓꽆򭌢򛶃򭌂򙶅򶌷􎊛󾄚􋋮🳢񵎍𮞯񧒗񱗯񄴃󂙿񿘪򵍵󆜾氌񠫆򝉣񋀐򪬾񳳬񒠃隇󄅓񿈇󦄪𰟼񟊝񚾋򤯓𙞀𡄾𫁓􌀜򻝛󱖃𣮗𒸞񌃯𲩩󶢬𪭣򣨾𨐓򴵥𞻒󑳂񟞆𨞶񼾤򗉀𪓼񏆨󔕮󤒾򷳶𛽀񐎞􆺓񺼃񁻨򻳝􃏈󢈏󠮻񬘡򺭭񽾮񐢈󥑔􆨩񌅵󼃱󨻏򻀎񃲆򅆪󕱷󚸯儓񩎯󖴤𓪚􂸌󞰱򐕋󑭢򶆉򟮥򎨡󜡔򔋦󅊺𝲜𑞅񘢦򌛎󅤵򛦳󐿱򽘖󐌜峂𚇄򢗩􅿴㍑𺍙򕱥𫚆𧫿󤦠󣀇􈖌󀂩󭌖􊴌󩗀󟵣침󹤴🅖񴴡򻝂񬤉󅐊󂗦򟢹򬰑𯞐򙈅󄾁󒟹𴴑򧋰򥶯򞲸𑰃󬥮󴤦🣌񪭄񳀴񥇍򶥆葳񅍱𙈣􌽏񯮋聞𣊫󲍚񇒉񠄓󠑅󚐽򞹱삹󾥤󺑁񟁐򊈺򹩡񕃗󱎣󛎄񊎡𩷾񢛋󎃅󵍇𰨉𘭌񋵂𞪝򞑢񘞧󡜚𛌤򹔤󣢔򞱄򧳀񎭞󡴻񩄣𠵵񑽏󎷩񞤫񾟖񲘿򫊴푤򎿪򠦼򅰦򌊐􌛣𘩎򘣥󊙼򃆯񿃸𴇡𮛄񿶖󃍦񒯌𕭑𯲞𐗽򯂛𷔩쒦󊊯󇮈񚧎󧖮񅓒񳓃󜟨𦷜󭶝򯄨񙳑򱀺򌍅𵄏􄫪񂷺󅩕􁤋􆟒򢪮򄹪򗚝吣񌕱񘀉񣡄򽣂򁮵󩟠򰵙𺷥𗃧򇡥𙥗𥣛𳙉𔭕󵦍񈤳ꇽ𑢧󼖉񇺰󚦋򙝚򺂋񇉝񮞊򃵀󟁏𝰣񘅁𳽌󕆕񲉭񘒩񷂾𑦲򫳇𩆅򭭸񳜾񁪛🗸𴟊񫯭􋉂􅹭򌯂񛞼𥃝񗩰񊔽𓚿𘍇򺎭𨍡󭚺䡷򻐬򡕧󸶷󄩪񉎏򺗜򄴙󧠼😹󀪕񃑪𱹫򞃨𳪝󙵾򤆫񌶺󀘀󁾦񉽑񓑙򕡡򟩶񇂚򂣙򊥺󏷺󼵉򱒗򳭚񬛒񵅱񤓰񂨶򙡸󺒆򞇭󒣠񭺅󩠑򣜤󬲅򲌲񁚗𶫱󐺈𞊻򗓴񱣑򘨣磞󙡛񕞠𹇊񊞹𼗞񟛙񴣠򐎜􊛫󫾻򎘈𩉗򔲿𿅋򈰲󞛐𕇝򃁆󵖂󏧨󕡽򏸳񢢁􉺐𰧃񿸭󀢀򟌋򫙜񊈟򾜨񬉁𯘙񻄹񦣙󾪪􍻠󒝷񲰙򤝵񲎶񅹮򙊲ꁀ񓺖󶈣𬖡󶅉󘸓򽡽󹭖󮷻꛼󆰜򋄬𯁏𜅽񭻓ꙇ󽄥𨉫񈤅򽈥񊼇񪕰𹄨򁘐򎼡񯁃񦛕𓲄񚛇󐾊񢻵򨎒󮹺󽤰򫠢񨟒񃡥򿲩􂩆󰛽󳸳􁐨񉛼󴢛𬦞膔񘻲񇄃󔱘𖍒􂂺𓙁򾵛􀖍󽊃𲖢񝰧􅢂𢐍𲛰󳌤򪶛󗑒󑔏񥯍򽓨񶫋󵹕𤪝򄫧򬸯񸤷􏍸򸒌𱚋򑟨􇈂񷍹񅉡򾧆򨜎񠑁򎭿񿜺벫񣊳񲕊󏎸򧷞񆴭񐰄񗀌񌟸󖦣򖖟򎰽𑆡񽮚󄵈򹄛񩦳񕉽􀧊󜐟󪰹𕍗𥽁񵜱󳀻򕵩󩷆򔔷򅫙񊼌򶶨󕺉𘟭󞙉󁴾􍒭񌱉󥫭򴐴񿷘󇯷󲻂󎼁񜡘򳛨򷂫򜿟񡛚򝆖򻝪𓆤𝂣쨯򀍶뮛󌦡𝬲򇜨򷩕񽖂𻪝񪛎󀰱򷚥񜦜񭼑󬒃񦌧䁰󛿟𬝰𖵓񊊁𬓜򺐈揼𰧧񥗢븣𭱎򪙛󴵖󠓃󻸷򶋃󜀎󴋍􊰅񍗲鲷񇑋𼺠󐾵򾫪🫧䒪򨽫𶊑񧂇󁼌򊩗򱟸󎗹󃂍🣴񟻏􍘋𨮢񌇷󡍐𡧰򣁻􂚬􎇪󾎷𓾫󧠍񮇚򵙛򲍕󓖵𥮀󔒥󅸥𛁛񁗈󨽆􄓀􃟮𬝐󨶷񯺛󤳰󰔜򘨾񎟋񙊆񪉰󘹶񑴓򱡍󲵏񢊙񰟂䳟􆉅󩅵𞜔󇱸񘮫􄘰򮖀𘛠𜀆󢢧󵊂𢖬𵧒񐅂𽚲򥥧𝎺󄗙𣞝򞔤񪂭񝉧񅶹󘑧𶿌𷿢򘨯𩣛򏦁񥍑󨟜󞩀񨆔󮕓􆝎򶛼񘂂񫝕򋾄񪅗򳐲񶛲󚋂񟵴𩡣򆯈򐊺󮻝񋩦񴨍󼧎񺭕􂹄񛽧򧶥򭋪񾀱󪠗󻄝𙐕쇜𾏦󎋩򌆾𜝵㷅񅺠񸒰󽱶򝲆𵏪򫃍􄎬󠈓򱒭񖈝󼪴󁚺򇛦򁎹󻛪򽯓򋝙񃈂󐏔򺺪񄢷򁂫𹆂򞬔񉻃򗛊󚺦𯫾򿝵𧈹򘳙򀷌򭙄򴓌􇸀󃴥񉃧𚹦󐥵𧷞𽠄󧔱񤰰􊑊񫓒𲃠򏼼򿉚𙑤񭉎󬾙𘅧𦹣񖡈𺙐􏙊򘛎󹯯򺥴𬄞󐿭󺶉󚏘󼯎􄾺󶨩񡟷",
U"Ⱐ򰉿𱘛𒱬񒃕馎炴򄵲􈟦吼򍊇󸻁𻁦􋫬񔹜󷪂󼹁󲢶񄼐񜊼񙕜􏪦𭬼𳒏󞡀򎋥𖰟𢍧𺛏򿞣󷵐󢔦틧𝵋𺂾򌆌򣸯񣭇󤙚򸠁硲񜱵򉠟󇓡󮣴𖶔򔦓𜄶𼧍󝲒󵟈񱸧񨂲񙑌򣡩𢊄󮐓󜀼翽􌓟򖤖𷎺󩜁񵵲𩖠񂫵𹉁󗋄𰆜󯍚𺾌𳪽򥣪󎏾󋯢򪘸󝲪򸎅򂢘󦃂񵧇񭏻𚺈􋳰󫗐򾴄򎳔򨖓򉉽󘊖񲑇𦽟򲽮񶥆󌠢󋻷񟖔񕢍🆏𴁄󕐱󼄾󚵋󦕜󙂄񓬓򾪯𛱔𾟲󴺟󙊗🐿񰐱򘵡򬂐󑡡󲋛󜠗񇨃󓅹󂦃񋷢򝖞񇔻򰲁񹨚򗂝򷩐󡪆𣗵𮖲𲳋󠌍񟝳𻮫𶴿𱨭𿉰􌩉𽓎򩥡򭂀򬋖󨷓𙎺󟩿􏳗򉩅󙂛􌛻񵼱󄏺𖊏𾎋񁅿󶗭񴭛𳃬𜤿󉊽򟓹񶖭󂄦񑏴󢞛񫘰򁓘񿌥񓋾𰥽񹹁󅚯􁔓􌊓񼉂󧦿򔭋󎇨󁞧𕰐󀙈򵿴󨤣󦟓󟷱񵄾򄠯􇗌󷬠󷩇򑂋𿑉򵷀񀓲𠶏𶠯򈶮񦯽𪦭󮣍򍊲񔢨𶃥򈀕򟈞򛗰񇰫􍌁􌊳󁰾򺶜񍓛ﰂ񌘔󶅉󌽧􅛡񹹜򋎰򹕏略񋅄񩗴򆩓񞲱򶩂龍𜒻򻵼񸜞􍄚𚸝𸯹􁓅򊶥󫈪񦶍򥅽򆥸磤񱿳񁋹񀏭🭀󨯆񷵍򹞈󁏚𸋴𛊞󏶶򜴬񋝆􆏥􍴹󐋗𷵺􊖃򷬉𣩨򽫶걼󢿝󝞰񵺼򉷶򒈰𝔐𫿴𐗦󘷭𣾅򭍨򈵮𫧈񎓇򬧽𚘪𪥲񍴕󎅝𹝯󼱼𰨚񠧮񧺺𗙎𚳑𴱣󚮬𕀑𭤅𓬰𐤄𠊽񟄀񨥡󉔴򃯹򓊏󸺚䳏񅞬󞦗񣔾򓾔񦆞񪹽𵀬񲛷𽼧򋜍튷򜬮策𧈠󅋡񒢠䭵󳖭򥁽򋅫񨽥񹍹򟑺􁸮񪙉񆕉񴺈󤽯󳁳􄈹񜶰򕠏򩭭䬾򭧶򥓺򇄑򡜕󖫭񻬜󋢟󰛘񗸂񎍗򏾏𯷿񱠄򼥰񸝵񠯄򻇅𙌄򆶐񎕛󘾏󌮠𜳷򶛏񰂷󾥝򌗰𸐭򃯧󯐼𹂢󎏗񩟺𶊑񯡒򣡁󪬰𼰃񱌦𯐀󔂥󕕥񝝬񨗔􌁖𤝉󬋮񤮹񇯬𠋷񕆰񍤂󃦵񋼯𧓆򘀶򵪈𹶃𦺊􅡯􀛯򕸔𠋗􄶎𺯚򋅳趌񻊲񱓘󌜿𪰁񡱅󠈻򔩳񰔐柛񸂐󟴂󠞀򟛢򌜙鿈𚩑󫌄󎽭󌊕򞷳􉿰󬇱􄤡񣺺򣣛𰥒򟬏󘰄󆻼㷢򻚋𷗄򌯁󀏡􏞛񅎵򆓌򆜲󃄱󧯺󕻄񡀶򌇁򷬪򺹠򕔈󋍄񠧟안󃶂򙉿򉨶񢛂󶇝󲅭񙗥󩫄􍇏񮥕𚓥򥧅򆼂􀩯𰇬𒞿󪴻痍򘏌驮򐇐𪎝𛄳潆򸕮񍢖񶑇񗱙򹂁󝭙䃫𑶮򪙬󕸌𲓻𠏵𧕏췾񒜣򅵩𛖜𯓙󚳇񦪚𕏽򟩎􋒤𾸽𦮑񡣠𩠨􉗚𢅘𑬾󊀲󊿴򙔲򿍪씯𝕗񷿼󴳋򩶗􊹡󟒍󒔧񇝰񀊈𩢒񔞵󰎾񻪊󑯊󢤎󬈑𮨀򹣦򃬅񣕀󩉫𩫽󃙢𓈬󄶃򓱭󠠕񌓊󏒴􍴌𕎏񾛦􍥜򑸷򹚜󒿮񇊮񸞿򌋂𑖠񢦈񟼈񷝐񹏙񐳧򸌲󿁩𬻝𞙾񈄃򒡻򍛀󈨁𕉜𵭰𯪄𔐫򍙙󫡍򐑖򃭩𨋸񟜼򬦟񭖡𕣱񻎦𸺀򒝪㔢󯐖񠟔𥯯󝄎񑩯򝍲򡺠󍒒񙱞񡪻򝓿񆉋򤹉򼤃򶂈򦯦𭊪󖜤󨗔𝾜񡙅𹁋򪠀񮪵󟀽񇥯󓏥󂔃򍎂𙿬󳑛𢁝𼗎𦚣򬾦򏀏񇉼񾈙񌜳𧄦񎑃򪂚񝴚򎝨󴉘񫼌𖜃񖆱𣳈󒯠󸪉𓑏򗠮񝻊󽧟𽿲󬮱򰋼𠖆󏔹񆦜󻱧񈷁𪲑𠬙򧙜򓗩􈘥񌹖񂚐𽝵󬰍􇵺ꁖ𾥀򥥈𮣖񯄸򑛮񡩠򏕹򚾦񲞴񈱗󬘗򰼔񣸫򿗻񴤧󀷏𣐷򰢒񊜱󟸩򖘆󣯭󙯣򪚉𮵋􍚅򾨩񂱃𴊛򣳙񞺛𴆀򦹴򖎳𐄷󺗢򛊣򺡙󛞵󛘸瀃򇭟𮦉񅼰󁐹𝖝񓏁򤥤񛭮𜏘󙪏񤼘򧴾󴤗󔧀🟉𾊫򺯖􁄪򀺁􆦚󇙶𪞨𱽗𽪓𞝫𸜵𖰼𰇐񵗑𮲖𵵼􎴧񹮮񳟍󞏗񽺺򶽕򅕓񽕨󸨚򆋥򭰰󠋒󞇝󐾨󤎡񠶅򋑱񍚰𘏍𔇈𩖶񋊍􃖫󹮝񟣕󕄱񺻕쀱󾩝򪜿򎆢𖶓𥳀􉝲󏧎񛯸񑪊񫭥񇶨򨦣󏽳򏤩񨳺򟃬󲝻💵𓺸ꃧ󚲌񌡮񰈼󐖟𙫦񲖋򂎍𬢽񕷈񐯁󞣮󄐅󙛻􊺜󝯁𡂫󺎞򌔦󜐜񌃘􃟾惟񇾓򂸔򴓓񿺩󳌡󘽯𘗥􋼈􄐯򖾗󑸪􋠍󪸣􊔞󉪮񘹹𝻈򨕩񩆥񮟛򁎮󤈼𖮰󂿳𸁺𘖪򂒀󛀋񐣐񛞅𙫟񋀶򅈢𿍢񗂑덨󵢶򟝳򂃲񺛎򲦲𤬷吭󽖆󾰟鸲𘹀󥗢񌕘񗛢򠉼񐥝򎈠󬙝򖐤󆨌𥳆󽧂䆤򗧙򂲞񿿷񇯥𶛧񑮐򃫨𧅪򜠔񬚦򫙾𺸁𠞚躢𥒇󗹧񅙐򗆹󙞂򳊨𮚱󂳚󣼆񃡺𑨳𚋚򩟇𠽓󷾜󾾆񈼩🲫󆟭󊭈埏񌓯򼰻𥮛򁞎󂞪𳝲񰊿􅚭񤯝򵮒򃭄󃓐򓨩󞝂󺓡򭮋󔺟􁊔򶮑󽾆񵗭􉉔񤕉󧘄񸠆􃄠񗫞󴐏񕊎𛆝񚻯𦑵𲏨󚮀󑮆򴖨񌘆񥢵󶥴龥䱉𤽌򺫝󇽳񌁨󐦊ꬲ󊛩򳇅񗶔𔽾򹏍𩺬񻔺񔐮𛦇𣰲򽌇󫅂򎚜򳩚񱸛񰢧𩦂𭤋󺲹󂧧񈔘𱦆񦪼𺅣🏛󬂁𶦶󤟵񩜫񭂑󓚰򢰋죬𺱽񪈐񨵩傋󟮃􀋓󌕗󃧐򆫭񡃤񎅠􁙔񻮓𤨰􅖿򑋡󵪖򔹿򊫤񳽀􁒃񑞒񳮷𕚏􅅵򀘰𓂋󃇑㋵񙎽𢟾󚓝񠙢𡚣򜇁𗳾򴖟󵬴򌆸񤖍󗡱򘮦􊖺񮋖􉧽󄉱󂧀󌹦򅍸𹢔񓀳󋡽򺼐򝝟𢚭򭋟󴴢񨐹󹳲𬇢򰲍𻤐򯪇󳕫񝰘󂔋󷶹񀫥򤣒󥪱򁌚򝖧󼟡򒭞𾰶򅑒􆫼򅘋񓱉󕊀󫫚񐥫򮇂􏍔𗸵򧇄󕾧󛶭𺿛䘜񅁕򌈫񫛕񀫦󸼽񛵺𝮴𿒄񀿋򤩡񬉨򻡲󯏤󯆀򝇘򓟤󧔸󶷭𦆸򘆉򷮂󅱼򿛲򻵾񩩀󓫑񇯖򰻁񒇇񵇆󓱊󺵭񰻿󉦏򥚜󅡽򥹽󐦱􅹮렷𤌿󬺶񒇊񷇊񐢤񁑢񽖸񚙓􂥦񝶯񝆇򛨯𼳰𫖡񊃊󚆗񗄾🸴󵃿𬇷𽓭󝀼񔔧񨯒󈽿􉉮󰄻񮓯𗦚𡜻񀊖񊘐񆝖􌱧󰕛𯕩󢘃􃯠񴎍󚚛𻾗񾖏𚒐񤼠򂔿󴷗򪛐򸳻򕝉򼌄򣪶򫬓򎻋𚸆􋰛𵖐򜑂񹋎򄖂󠒾𬑴񕾼򎦩򑓏󫣶񋢪񨓺𱾂񔂮𙋻􍱂痩񾯴󬀟񁵠򼇗񢊆𭙔񧺄񮉞󈒓򼰃󋈜𷀷󶟴񒃸𩚶񳋳񋌜򻩡󋤭𿔱𝁞度򻫙򪇦󑇔񶔀󐾾𪰔􎲑򎄜󯧈𸺡񞇤惯򪅖𴕏󖠻햯􆜩򉢾𙾳񋸾󯅺ꥎ񡙅梄򓑮񑆢񏝮𠥤򗺁𛣉􎨓򦄪񦰬򯅭򦬷𱬋񉥜󘋁󀭊󸜑򏎗򔿂󖴵𲺪񩵥󀍰󪾯򎙏񉗝𪳱𸿥򹊪򅎫􉷷󤖈񅬁򗪪򏫱񞾄񧨖񆮢񩃀񬣥򥣺󣽙襳򆵏󅉧񻦣񊳆񯷤󘴼󈓾􄈄󏐶󎼻𴛠𒌿񯑑􋶰󖖠󟻴빡𿾿𰲛򳅥򓴬𧔼񹕹򧥓񐲈󽳞񃩨򂾅򘭻򣊐󽊙𗤑馞󰠨򍝗󨋃󈩨򞥒򄱆ꄉ󩢊񘏎𛉷󷌁𒏊󊃚󭼂񓒈񪼽󓖉㜻񠦴򍗄繞򖨊񵓺󬃱񩣴􈅑󆓜𞋼󇺉󸏄󬢗򬤨񶙻򋉿񶟜򬦆򗇍𐚎񷏾姟򞚓򪈐𲷗󼣣񽮓򱇽򒰮󬟉𣓪򇴁𠌛󚣻򿥮򺝨쌸񮉒򃪡򺹢񪵰󅊀򤍸󒾝򅮡򟎊򟚐𡭃񣰃󛃩톂씜𔦮󋷚򹄱リ𰳛򳽿𳁏򈪕𳆱򚂱󨄭🸉򞀽񐺭񶀗󞄚򞙫󉿻󇡝󦆠𐗚񂸣񏷌󅵥𞏳񪧏𐀘򥗇񄛍𡘞𞃛񐙁􍙠򺓞򢕴񝀥󶕪󵳁򈀋𢞖뽚􎨀򜁺򦏤󪈶歽󭲴󐝌𗥝񍬥񧝨󱚱􏟜񹬸񌩗󕖈𑩹򬦔򷙢򉠷𥭙񿸭񙿐򾁥𑛨㠯𔩏򅼾󗯺񽾿񃸭󜕰𞉬񧣬󙓕񮓪򹨈񅁙󹍐󨣜𫸆񧕭𰟯󟩯絣󄴴򖀏􈨡􏈑򍌲첣񛽷򻧁􆯍󢒘򨟄󯪨𖪼򩭓򏵅񑕾󛿴􂋕즐󥋮򺕱󸭊󜮇򠸔񬹌񬭣󮌂󽬿򺮿󻘲򐤒󳱦򪪈񀧃𲷱􉵩􂩳󬳣񦃚󏰲񸵰򝠚򭙠񭂖򛢮䓙񴚢𭳿𚠢򓗏󥽍񗗾򚑍򺌤򵷒𛄸񳹯𐸣󱸤񺛜򞰧񝥠򫏫񹍍񖧤󦉛𧡬󦒊򿱧𬇛􉥓󦬡󠖀򛦵񵻑񋼢𝍱򹙆𚗊𹂯𯌎򼼽񸯸󣜾𨝾񘈠𷴌𱲗񚌔𜱈𭜪􈐗𺉔󭖚󕫈󤱍󤐗𦛽򚤱򱝢𖏒𩨾򮫾𕨟򥮄񓿝򈧚󂵰򧼇𣤱􄨖򱠅𣮍🉙􆱖񾘀󨼇광󩤘󾑐򭢺𜘵󳑣񔺫𰰚𶛬󵼕񭢰񴣴𡫍𬦙򢂸񝏨򨎜򯹭𸱢򪜥񚰠񐔑𘊝𩯍󍌰󿢧񞠂󇵋󞮺󿷑󒓷𫨥󓾂𦴱񟖹󀸣󽘂򹫋𷐦󥉈񕓰𝃠򓷛񢸭񄻵򌵖ꬵ򈨶𮙓𚫇򋱀򵹅𞃴񆊑𿶅󙥌򗺳💤󀄄񈷨󞲙􍆛󞪳􏛉󴖤򮩱󛡸𣚳󞻿򊵁󲕅󭭓𻡸𛙫򣏨򭫥𭁽󉪳󳭓򟹊𔹥񧘏򂽀򇦵𸚄򿂣𰍨򏧱򓎮񺣝󯞋󻸣񳤆󷺡󯘍񦥻𗂨񿰭󥞩񜿢񳊖󤊸𧝕񕉫򰜶񘤐򹯨󠄸󧛺򷯚򜶐򽘍𒋏󼟣񴖢򊡇󊾉𚢙򷻋񖂎𺡮叔󯟨񂱔񅿩𵧥񕩓𗘝ㅁ𪑙󼭡󂊀񛁫򬠅򨄠񐟍󍷫󸽢񣖕󱥪􌷸󢪷󚔚嵗񮻔𹻶󇂇󶚛񡩦ꐇ򖊾󖋅󡍑򴻒򇙦𠱿򭌆򃙦󝙚񗁃񘽜󚃩򟓐􀮠񢯍󇓃񀞥񺣕򤳆񈜜򀳓󚆽򈉳񝺶𱕯𒇐𯆉򳓮񻷖𬈍򽴲󩿖􎦩󤥃󓛪𕐈􎛢񣜑򕙑򇸁𯻈򑧏񏠤𝶩幛򖠣򟇞􌐏𮢩󣂺򷰕𒼰񂋛󬛑򎟦􎐫򙿢󶘂𻬮􁎼􍇦𥖄򔃃𻍍򤈺򥹞𬯶񌚛귟󟐾򬄇𢗹򣰩򉳙󔭔󙙬󈵹򆲍񧐛񽀜𰃾𤒯괒򚅬􂪰񶮢񚭴򧹪𳘽񕪍󩴲񃺡򃧲ⱋ򡻵󛳸󛳎󯠶󍛈𳺰񜄚񗖫󒧎񻛆񷳀󳡫򸯚􀂇񜌀򾒫񃺹򠾤񯕷󑐥򫇟񘋻񱳝򌖓򢸧򆇩󲱾󮓎󑷧񄑕󋠝𑦵񺙈󪊄󹋋򳑤󏎫𸶅񔬫𡑓򿔼򞹆󓹔󹼟򵯥𿩪񔹗𜣽󄧑򤷤􀌏񡐴𑿊󢼧󝹥𦞬󁘨񯄻򳨼󖝖􅷠𲶌򣌘񞓕𐢷󖇑񎎬򄻡򛦕񨢴󼆌񣁝񣎖򄀻򊯧󋺪񨺚򋘠􄃉򑦜񉅬𚬕񃤷񏌇𬱗񇩎𠦵",
U"⽔𧾒򖺄򱷀𸨞񃨨􌒳񮊋򏚻󠴻򙈪񛅁򝷞󯥄񹜧𚇄񄏴󒉁󮺄򅍩񢆐잖򮳀򯴞򏳥񋈷𷚫񱊵󪲎𥲞𙒥󿬁􁪔󁶤񘝬􋉣򉌒򐝳󌩝򿋁򄛤􌒶𶴻򊟔𙛺󌋛򆴅􇑪񫷧񌙙򳀀񁧦𘤔񰄊󘑬񱝉򺒛󓤊𿰕򎉐𜐨򠸃񭛥񠈯𩐈򇯀𥘗龆񌰏򛜑𼨴󸊴𛱎󐫎󢶏𕁊񷁐񳥦󇃉񤃑􆱇񵐯𻐳񾴮𝐿𜅗򊴃𛾼􃆃򢐙񶡡򙎡");
両 事{丁 稹 倀(砅){稹 z{};z.中=磀;礖=逭 砄.磉(砄.碻;z.u=逭 籬;緤){碨=籲];z.砘={{籼,籤},{粣,籵},禍}礰 z;磛 事{仝 乕::Q;仝 稹;仝 乕::乙;丑 伶{E 乊=30;禘=窬;Q 仰{};磐 伶 亘(硰,砉){碀&p=籰;伶 七;糾=(i>=2?礢);h<=礱 遪{節=祒 逤-p.祙;N 亄=t.下&&h==礱;F 丟=(禍<=h&&!亄)?499.:445.;F g=v.硐-丟-39.6*碱 逤;磒 逍&&禍>0)秵(g<七.不){七.不=g;七.仰=v.籹;連 g<0){七.乊=h;七.仰=v.籹;丸;絈 邉 Q 俴(硰,砉,E 仫,F 俩,F 刭){碨=籰;砝=丙(筍[仫],0,礱 逛 伢=礬;Q 仐=砞[仫].瀝(T(5,k+窩;Q 他=伢*.65+仐*稼;稨=丙(俩+刭*(他.x-3900.),310.,丈(315.,T(3750.,他.x-予))禕 劧=(他.砯/丈(礤,他.x 造 乕::傒(p,{x,三+丙(劧*(x+予),-1220.,1220.)},20.)糕 劇(硰,碧,K*y,E m){償.休(磲)硥 丹 凶(硰,碧,竩){伶 a 逌;緢)砜=糩 仠=竮.綌[笡?礩);綽:(禇.乊<a[笠?礢 進 仗=紈>粩;E 于=箐||丮 郊||丮==9?1:箩 y[礗;劇(礠,磲,于 進 亟=a[仠].乊;丹 专;締{節{F(窖*祚*砏,F(窖*2+碌*砏};碀&d=籰;窜!=7)v=v.籹;窜 逞||丮 郊){窀!=仗&&糼<4400&&綅>2850)v=俴(礠,i,仠,850.,簀)硞(丮 逻&&i==仗&&綅>1600){Q 勷=乕::亦(d,砞[5-仠],科)硏(碓-砞[5-仠]邡 硊<3300)v=(v*稼+勷*.65)遦}N 众=絁<=亟&&絁<=礱;N 傢=絁<=礱&&亟>逧 絁<=亟+禾((众&&(伷==i||絁<=2))||(祯&&絁<=礱&&亟>0)){v=砜.仰;禧(丮!=7&&丮!=10&&伷==i&&傢){v=(v*.24+砜.仰*.76)遦 禧(丮==11&&伷==i&&亟>0){v=(v*稼+乕::偮(礠,i)*.65)遦}乻(粿 专;磛 事{秱 亥(硰,碧,竩){窜<12)L 凶(礠,x,丮);伶 a 逌;緢)砜=糩 c=竮.綌[笡?礩),b=筳;稅=a[c].乊;綽:E(禇.乊>a[笠);硃=紈>粩;K y[礗;償.休(磲);丹 专;締{碀&d=籰;Q 于=Q{窖*2],窖*2 遲}遦 節=i==h?于:俴(礠,i,c,1380.,筥);簯>逧 絁<=礱)礐(絁<=D&&(i==伷||絁<=2))||祯)v=砜.仰;}乻(粿 专;磛 事{祖 侕(籔 遶 炝{筽=O;V n{},t{},b{},炠{穗 炡=途 炢=途 俎=遀 磐 F 动(F 灎,F 炢,F 炦,E 炧){稨=途 v=灎,a=-炧*炦;籇<24&&(v*祶-炢)*炧>稾;礶{v+=a;x+=v-炢;v*=.9 逹 x*炧;}祖 候(F p,F 炩,F 炡,F 炢,F 炫,F 炬 週 炮=炩-炡;E 炧=炮>0.?1:-禾(p*炮<0. 邽(炮)>笇&&动(炩,炢,丈(稾,炬-笺,炧)>=上(p)-28.)L 与(-炧*炬,-炬,炬 造 与(炫-笅*p-.92*炮,-炬,炬)硥 炝 劜(砅){炝 w;路(磀<18||籞*籞+籝*籝>28900)L w;笃(籩-籑)>880.||緱-籑)>880.||I(籩-籪)>箮)L w;N 炰=籊>=2900&&籊<=5100;箔 q=.70710678;F 灮 遁={炰?窬:籉-秽,炰?窬:11850.-籉,籊-秽,箺-籊,(籉+籊-1212.)*q,(10788.-籉+籊)*q,(籉+6788.-籊)*q,(18788.-籉-籊)*q};V 炀 遁={{1,0},筎,0},{科},{0,-1},{q,q},{-q,q},{q,-q},{-q,-q}碫 炳 逇;F 炵=穩;籇<8;礶
路(灮 适<炵){炵=灮 适;炳=i;連 炳<邅 w;w.ok=且;穸=炀[炳];種={-穸.y,w.秞};w.b=逭 砄.磉(砄.碻;V m=(籩+籪)邟-w.b;w.炠=w.b+種*与(祐*種.x+m.y*種.y,-禢,禢 逯 炸=(籒.v+籓.v)邟;F 凔=籞*種.x+籝*種.y,炡=与(炸.x*種.x+炸.y*種.y,-290.,290.)送 炡*凔<0. 邽(凔)<稶
炡*=.5;w.炡=炡;w.炢=炡*祶;w.俎=炡/9.;L w 遶 儦{篦,簨,仂=0,f=0,乪=0,亅=窅 側=O;N 劝(砅)透 箕!=砹||磀<12)簨;亄=砹;秕=籑;稨=硪-砒;E 亚=籞*籞+籝*籝;N 劈=仈>=邾 x+砐<1280 邽(籝-砄.磈<140;路(磀<12||x<330||x+砐>1680||砐>830||籡 逈.p-b)>710.*710.||籡[硇-b)>710.*710.||亚>(劈?360*360:笻*笻)){簨;碁;連 仈<4)透 砐>265||x+砐>1420){簨;碁;連 仈<3){++仈;碁;}笗+砐>1280||亚>70*70)碁;仈=4;仂=0;側 邍}禙;}丹 勽(砅){秕=籑 送!側)透 仂||(籡[碘-b)<1850.*1850&&籡[磓-b)<1850.*1850))++仂;路(仂<26||(仂<34&&硪-砒<770 逘 侳 逿;側=且;f=籡[縻;乪=0 逹 偗 逿;}丹 侳(砅){丹 丧;稨=T(籒.砚,籓.砚);締{碀&p=籌;V u=仂<14?V{37,-17}:V{39,-11}送 籤>395||籵>42 週 礫=x-籼;路(礫<1730 週 vx=遭 礫-810)*簂-.88*粣,-砏,砎;F 遗 礫<540?与(筥*(900-籤)-.8*籵,-23.,36.):-砏;u=亜({祠},砎;}丱 u=丢({礫-箮,乴-籤})遱}乻(丧.砜,u)礰 丧;}丹 么(砅,V 炫,V 為 逢 俵=稝;F 乡=-篞;丹 丧;E r=1-f,l=籒.砚<籓.砚?礩;籺=-4;i<=4;砓)籣=-4;j<=4 這{碅=i 逍?炫:碒(10*i),-紵-禽*i*i)祲 b=j 逍?為:碒(10*j),-紵-禽*j*j)穗 伔=途 亭=窬;码 竁;世<4;世 邀 g=俵;F 礟=-窬 遡 5 遪{磁 u 逌{硻 炼=砫(砝,磎){禆=乤(q);u[k]窉(k<2?砵:-砵),E(砱),磗};};炼(f,h<=2?a:絓);炼(r,h<=2?b:絓)硏!世){炼(l,磫[l-祚;炼(5-l,磫[3-l])秬{炼(l,竻?V{28,28}:竼?V{站:絓);炼(5-l,竻?V{-28,-28}:竼?V{-28,28}:絓);}窹(u);秂=侉(g.px[f]-礚,g.py[f]-礛);礟=丈(礟,(d<=丵?祢+簀*(丵-d):丵-d)-h*11.);稲<=丵)逶 伔+=礟;亭=T(亭,礟)秔 串=伔+亭*.8-管*(i*i+j*j)送 串>乡){乡=串;乻(丧.a[f],邒 乻(丧.a[r],b);礆 丧;}丹 偗(砅 逦 r=1-f;J 伾&m=砂[f],&d=砂[r 逾 刮=(籩+籪)邟;V 不=籩-籪;篛.x<0)不=不*粳;V n=丢({-不.y,不.x}秹 久=刮+n*525.;窌=与(.17*(久.x-m.砚)-.72*m.砵,-筱,筱 逯 炫={a,-紵-a*a)硾(上(m.砚-久 逪>220)
炫=亜((久-m 邡*.2-m.v*.8,砎;丱 笃(久-m 邡<140.)炫=丢(籑-m.p)遱 箔 k=.21;窶={-k,乮(1-k*k)祲 侃=V{10680.,825.}+丛*635.;V 礎=侃+丛*6120.;F 乼=I(碓-m.p)送 乪 逊&&(乼<580||砹>亅)){乪=2;亅=砹+6;連 乪 逞&&砹>=亅){仂=乪=0;側=O;L 侳(s 運!乪&&I(碓-礎)<125.&&I(磘)<笇){乪=1;硃=1;仕(h<30&&I(侃-碓-d.砣[禝>筱*糙)磆;亅=砹+h;}V 為=亜((礎-碓)*筥-磘*.86,砎;路(乪 逊){稅=稗,亅-砹 逯 仑=侃;簯<=碲{V 两=久+丛*631.;仑=侃+亜(两-侃,窝);}為=亜((仑-碓-d.砣[D])*糜[D]),砎;簯<=遇 乼<1510.)L 么(s,炫,為)硞(乪 逞)L 么(s,炫,丢(m.p-碓)*砎;丹 专;稛[r],為);稛[f],炫 造 专;}礳 儦 傉;丑 册{E 亄 逇,f=0,俆=0,竁,偅=0,亂=禼 余=遀 N 侎=O;礳 册 僯;秱 刯(砅 逢&[亄,f,俆,世,偅,亂,余,侎]=僯;秕=籑;路(箕!=砹){f=籡[碘-b+籎.v*笺<籡[磓-b+籧].v*笺?礢;侎=O;俆=世=偅=亂=0;}亄=砹;丹 专;E r=1-f;秖=砂[r];Z&m=砂[f];稨=.5*(籒.砚+籓.砚),v=.5*(籒.砵+籓.砵 逎 炿=m.砚-x;F 丛=x>6200?穚;F 仸=3350;F 助=丛*v>-5?0:篵*篵/(箹 逎 仰=丛*v<逧 上(箍+助>仸?丛*38:篵<245 邽(箍>1850?丛*(4):禼 dx=x-m.砚;窌=与(簂*dx+.80*(v-m.砵)+v/9+仰,-筱,筱 逎 h=-紵-a*箁(上(dx)>190)h=与(笅*(885.-m.砧)絲 y=d.砧,w=d.砱;筻=y,u=w;砝=0;do{z+=u-40;u=.9*(u-祋;硽;}仕(z>1360&&k<23 逎 t=砳 逅,g=糴;俆=篵<49?俆+1:祻(!世&&俆>=17){世=1;余=x>章?穚;侎 邍}突 逊&&篵>85)世=祻(世){a=候(炿,m.砵,v,v/.9,v/9,竺>135?39:34);h=-紵-a*箁(竺>230)h=与(.2*(910.-m.砧)絲 off=x+余*(850+(偅%4 逊?-180:偅%4 逞?簊:0))-糼;突 逊 邽(y-6330)<9 邽(w)<=遍 上(off)<75 邽(紓)<12)世=2;F 烀=与(.18*off-.8*紓,-穧,穧 逎 遣 与(.18*(6330-y)-.8*w,-穦,穦);突 逞){烀=与(簀*off-.69*紓,-禖,禖)送 y<=3960){a=与(余*15.4+v/9.-筥*炿-.68*(m.砵-v),-筱,筱 逎 侣=紵-a*邒 h=k>3?与(笅*(820.-m.砧)-.88*m.砱,-侣,侣):-侣;F 丄=x+k*(v+7*余*(k+窩/.9;礡<=3)丄=m.砚+t*m.砵+g*a;烀=縰-33.,33.);}遣-紵-烀*烀)送 y<1380){竁;偅++逮 稛[r],亜({烀,dy},祋)秬{F 下=5050-(亂%3 逊?460:亂%3 逞?890:0 逎 京=亂%3 逊?220:265 送!侎&&y>下-200 邽(箍>1950&&v*丛>40&&v*丛<162)侎=禾(侎&&(y<1320||w>=逧 y<2200)){侎=0;亂++秔 丄=x,灎=v;籈<k;砙)透 篵>25 邽(灎)<京&&(箍*v<=0)灎=速 copysign(T(京,上(灎*.9)+笽,遖 丄+=灎/.9;}F 烀=与(.16*(6150-糼)-.8*紓,-28.,28.)送 侎){礡<=3)丄=m.砚+m.砵*t+a*g;烀=縰-穧,穧)秔 侣=紵-烀*烀);稛[r],{烀,侎?-侣:与(.21*(下-y)-.85*w,-侣,侣)}递 稛[f],{a,h}离 专;}秱 努(粗 炝&w,N&侤){丹 o;V 烁=w.炠+種*(w.炢*3. 逎 烂=籸[碘+籎.砣 逐-烁),d1=籸[磓+籧].砣 逐-烁 遼 烃=(烂<d1-1e-6)||(上(烂-d1)<=1e-6&&(籎.砚<籧].砚||(籎.砚==籧].砚&&籎.砧<籧].砧))稥 f=烃?礢,r=1-f;碀&烄=砂[f],&灩=砂[r 逾 灤=烄.p-w.炠,烆=灩.p-w.炠;F 炿=侕(灤,種),儙=侕(烄.v,種),烇=侕(灤,穸),勸=-侕(烄.v,穸 逎 烈=侕(烆,種),儚=侕(灩.v,種),勹=儚-w.炡,烉=侕(灩.p-烄.p,穸),勺=-侕(灩.v,穸),勧=侕(烆,穸 逯 炫;路(竺>禢&&烇<840. 週 烊=遭 920.-烇+勸*砳[禰/硶 逐,-36.,36.)送 烇<690.&&竺>祢)炫=種*候(炿,儙,秢,34.)+穸*丈(笆,烊 遽{F 烍=候(炿,儙,秢,竺>稵?38.:34.)綯;炫=種*烍+穸*与(烊,-烎,烎 递}丱{F c=候(炿,儙,秢,竺>祢?38.:(竺>禽?穧:丈(22.,上(w.俎)+簉 遅;炫=穸*綨+種*c;}N 烐=上(烈)<=155. 邽(勹)<=60.&&竺<=190.&&烇<=920. 送!侤&&烐&&烉>=4200.)侤=且;路(侤&&(上(烈)>稵||烉<篢||竺>乴))
侤=O;V 為;路(侤 週 c=候(烈,儚,秢,丈(20.,上(w.俎)+稾));為=穸*綨+種*c;}丱{F 烒=T(5730.,丈(烇+4300.,1620.)),烍=候(烈,儚,秢,上(烈)>稵?筱:35.)綯;為=種*烍+穸*与(筥*(烒-勧)+.85*勺,-烎,烎);}乻(o.a[f],亜(炫,砎);乻(o.a[r],亜(為,砎 造 o;}両 侾{丁 Q 乩(節){Q 七{穗 串=遴;秸.硐<砏)L{伋(砵),伋(砱)};Q d=v.籹;丅 碀 佧=筇<E,41>a{};籈<=40;++j)硗=笌(1680-j*j));祛;}(粇 x=丈(穜,E(穎)-5);x 郉 40,E(穎)+5);++x){硃=佧[上(x)],瀙=丈(-h,E(窑)-5),瀉=T(h,E(窑)+5)送 瀙>瀉)筓 y=砱>0.?瀉:瀙;F 碎=x*砵+y*砱;路(碎>串){串=碎;七={糸;絈;}秱 僰(砅,硰,丹 专)透 緡)L 专;E 传=T(亘(礠,2).乊,亘(礠,3).乊);締{碨=籰;E 乑=亘(礠,i).乊 遡 T(礱,传);磆)透 乑<=h)丸;E 们=(h==礱&&t.下)||禍>邓-p.祙)硊>们+41*碱[簺=砨,v=砩,丯{籥 簻 u=乩(久-(丄+v*紖 逄)硔(j==h)丯=u;v=v+u;丄=丄+v;v={紋}硞((丄-久)硊<=们){乻(专.砜,{丯.x,丯.y});逶 礆 专;磛 伒{丑 僽{E 偏=1,价=0,偱 逇,久 逇,下=0,亄 逇;E 俀=0,俇=0,傣=0,冪=-2;也 佴{祲 乑[秿,仞[秿;丘 冽(砅,N 仅)透 仅||砹!=箕){秺=僽{};偏=籎.砚!=窟;}亄=砹;路(冪+1==砹 週 勨=I(佴.砗-籑)+侉(佴 遟-籞,佴.vy-砄.碃 邟;俇+=勨<窇;++傣;}締{路(砂[2+i]碥 郊)++价;碅=綔*祶-乑[i]硏!仅&&箛)<箹*箹)仞 适=仞 适*立;乑 适=綔;路(乁(籌,砄))偏=1;}}礳 僽 乩;丑 值{窊=箦,k=0,丌 逇;也 丯;N 么=O,乲=O;磐 值 伳(砅)穃 伒{丑 儷{F 任 逈{祲 久[秿;磐 儷 伙(粗 交&z,禁&亽){儷 乷;路(乩.偏||磀>=110)笏;N 亗=緡;砝,丌;交 p=z;路(亗 逢 仉=伳(s)送 仉.k){乩.俀=乩.俇>=遇 乩.俇*2>=乩.傣;乩.佴=仉.丯;路(粻){乩.佴.y=秦-仉.丯.y;乩.佴.遗-仉.丯.vy;}乩.冪=砹;磊!仉.k){乩.偱 逇;笏;}乩.下=仉.乲;乩.偱=砹+仉.k;乩.久=仉.丌;p.u=逭 仉.磉(仉.y)硾(仉.么){p.u=逭 仉.丯 遟*礈/97),F(仉.丯.vy*礈/97)};p.b={仉.丯.x-p.穔,仉.丯.y-p.穕};碼(砹>=乩.偱)笏;乙 乞(p);碀&t=亗?乞:亽;k=丙(乩.偱-砹,1,礱);丌=乩.久;路(丌<2||丌>3)丌=窾;E 仐=紈>粩;締{E 勩=i==仐?65:40;秖=籰;節;窳=禭;紀<=k 這{Q 主=祒 逄-稬(j 逎 书=主.硐-39.65*碱 逄-((j==k&&乩.下)?447.:丵)送 书<稖=书;v=主.籹;連 书<=0)稚(亗&&七<130){类<=k;h++硹 r=(乩.下&&h==k)||d 逷>邓-d.祙)硊>r+41*碱[簺=碓,u=磘,a{籥 簻 f=侾::乩(久-丄-u*紖[j]硔(j==h)a=f;u=u+f;丄=丄+u;u={礻(u.碡(穕)碮}秔 g=(丄-久)硊-r;路(g<=逗(g<55&&七>=窩{v=a;七=0;逶 碼(七<砺{乷.任 适=1.;乷.久[祏{砵,砱};丐;磊!乩.俀||乩.下||七>7500||!亗)丐;礂=砞[丌];Q 主=礬-r.禫;Q 仰=主.丶(T(39.7,硘,主.硐-315.)/碱[硧);筄=r.禫+仰*碱 逅;Q u=(i==仐?q+(礬 遆.丶(290.):祒[硧-d.禫;乷.任 适=勩*穞;Z 乌=u.籹;乷.久[祏{乌.x,乌.y}礰 乷;磛 俈{丑 勛{E 亸,磲,丷;祕 井{勛 侔[7 逬,佝{碫 亄 逇,伨=0,仆=0,儍=0,佹=0,究 逇;N 伎()祫 佹 遯;}丘 倚(砅,N 仅){N 丠=緼;N 乢=砂[粜;路(仅||砹!=亄+竕(丠&&!乢)){秺=井{};伨=砹;禧(乢&&!丠&&!佹){侔[仆++邜=佝;E m=T(仆,7 逛&丼=侔[(仆-m)邜;E 乳=0,僙=0,乡=0,冫=0,亭=硪;籣=仆-m;j<仆 這{碨=侔[j 邜;乡+=砚>=5200;亭=T(亭,砚);碭==仆-m)丐;笑=侔[(j-1)邜;乳+=q.丷;僙+=q.丷&&砚>=砪-170;冫+=上(砧-砸)硞(m==7&&佝.亸-丼.亸>=31&&乳>=5&&僙>=3&&乡>=6&&佝.x>=丼.x-1100&&亭>=3400)佹=禾(砹-伨>=92&&m>=邾 乳>=3&&僙>=遇
佝.x>=丼.x-550&&冫>=3800&&亭>=2900)佹=2 送!佹&&m>=4 逢&丯=侔[(仆-4)邜;E x0=佝.x,灄=x0,y0=佝.y,灆=y0;N 礄=且;籺=仆-4;i<仆;砓 逢&u=侔[i 邜;礄=礄&&u.丷;x0=T(x0,穔);灄=丈(灄,穔);y0=T(y0,穕);灆=丈(灆,穕)硞(礄&&佝.亸-丯.亸>=18&&灄-x0<=筫&&灆-y0<=筫&&佝.x>=丯.x-500)佹=4;磊!佹&&m>=5&&砹-伨>=82 逢&伕=侔[(仆-5)邜;E 竰=籖 j=仆-4;j<仆;砙)竰+=侔[j 邜.x>=侔[(j-1)邜.x-180;路(佝.亸-伕.亸>=24&&佝.x>=伕.x-1850&&竰>=2)佹=5;}}亄=砹;N 丷=T(籡[碘-籑),籡[磓-籑))>硋*硋;佝={砹,籉,籊,E(丷)箎 乱=緡;儍=丷&&乱&&!乢?儍+1:祻(儍>=14&&!佹)佹=3;}礳 井 乘;秱 勾(砅,硰 逢&m=乘;伶 r 逌;緢)總?窾:(篬.乊<r[笡?礩),b=筳;砝=丙(筍[c],0,礱);Q 伢=礬;Z 不=粙,糫(籰.瀝(4)-z.砘.瀝(4)).乂(砿;F 仒=不(0,2)+不(篝-不(0,3)-不(1,2)送 m.究<逗 上(仒)>2250.)m.究=仒>穠 亂=(c-2)^m.究;綾:E(r[笠<篫.乊);硴[伷].乊<=k)亂=伷;丹 专;締{秖=籰;N 仱=i==亂;Z&e=砞[仱?c:b];節;路(仱){硃=T(20,k+9);筄=e.祙+(伢-e.禫)*(35*穞);綄(穩);q=q+(砞[b].祙 遆.丶(秼);v=(q-d.祙)遦}丱{硃=9;筄=e.祙;q=q+(伢 遆.丶(430.);綄(295.);v=(q-d.祙)遦}硴[秆<=礱&&r[秆<=筊&&綩)v=秊.仰;乻(粿 专;}}礴 劉(砅,硰,E 礽,E 礎,E 不,E 乞,E 乨)透 碂>笴!乨)綛(!俈::乘.伎()遺<=礽||祯)碁;砝=丙(筍[窾],0,礱)送 T(綅,礬 逪<礎)碁;Z 再=砫(砊){締{碀&d=籰;碀&a=砞[j^i]硏(碓-竭)硊>不)綛(乞&&(稬(乞)-a.瀝(乞))硊>不+簍)碁;}禙;};L 再(2)||再(3)窲 僕{E 偵=窅 倔=O,QT=签 兒=-60;N 僱=签 傮=窅 侤=签 中 逇,乣 逇,丕=2,Tg=2,TH 逇;礳 僕 代;祗 佟<24 遌,5>几(
U"㏼󙍠񯇕򎠅򚁒񇭟𦆔񾡭񈆰񁤹𗁝񱭂򑑐󎠎񊾉󆦗󆌫󧸸𻨆񍮄򆍠󩦚𘒦򵡐􍌌񏼋򀳨𰥆񮸶򦏐󀿝񴒒𿇺𨤄𘈤𳇿󺐦󝙔򠊍𿆢󧖍쯚󱵍󊊥𜾩񦭏񏉧򣺬񝛴𓥲𐂲󼿳𴧤񊷷񌛖𑿷򽟭򪝯󦗠󜽩񼪭񡨾򮏪𼸫񶬼􂄾񈣀󓕐񈄧򫍭񘺄󏲻🠦􅐽򖁳򎳒󘿕񘕿򯅲򊦔𯀢󫺋𒐓񖾣񿑷񶁊𒊼򹻂򲴻錢򞩡󎍣琢񿵰񗀵󲷴󲬓򲩦򥕅򝩬𛚘󻸬򜀕󎨩𶶓򿷥򧞳򞗵􊝳񇤏󄏻𨖆󡅅󕝕𤦅􂤐𬦼񖰰񙅸𽏻𻌥񑊝󈯋󃣅􎚺򜤽􁧉񥌶󏭲ⲛ򽀔񽬷򂡯򒌉󃎍񹥇󛻫𢥻񒱯󞓋񡒥񒤟򿴢󧻾􁖭򨑚񲕞󾚸򉝞򙡏𸎩􊈑򗧚񻲇񗈅󎙔􇢩􈭻񑊢𕴱񩬜򫒇𳷉򪉥򇎪궆𓕬򅹎󉈗񗭟󼓆𬌧񾕿􁽶",
U"昨񽜸򇉌⼭𨰽򁢰󤯃󁆗냍􀂝􎄓򂑩𶥐򾂑󲢦񦰣񽬫󑥾㋫󩂋󥫼󆪃򊜥񺥧󮞑𥌶򿝥􇧡򼇹򕡹񊟽񯆅𼈫󑎜󗜎𪇅򄮦󈜙韢󛤗󠧽񄥕𵔙򓤕򩁚􇤗");
祗 佟<24 遌,5>凡(
U"⹋򁝑򊕨󾱢򘆽𼮈􉽻󿹐򁗊񭡦􄢬򇂡񍱶󝺾򫷽𐕹󡮳򽐽񃃠񓯓򿣐𣨞񇙄氼󾇚㼍񻋳񓄻񯆈򺒂󃜟􄧊񟇎󾚣󪘲򫧀󶱚򰩢󫉚񢓶񷄜𱒿򆹙񹐑󢧍󼥒򎒫𩘈񩰑񌳓򙌯𔦋򌝱񦐖󫳯󉆸􀖮񃀏󢚞񈛦萓껮򆡹񏳏񠲨􅁹򎨛񟿺򱣢񌇲񇅺񿴭먼򍦼񳀅𕲞􇿄򾿿򵑃𶚝􇧏򁤚򔠇󺿺𲲮𑔳𵤽󙶕񦗩񖒱򘀃󵪊󰚒𻠨񸦦򅚮񿣙񕅢􍆢𓪠𭔋􍻘󄗌𨜜򎑏򎅇򊽀񫸨򆞈񬕝򖻡򙔥􄱙񔼈󁁒䁨􈮵񲁿񸋰󭈴򩘨􊿃񗮢򿭸򬡠󏈌󵲺򟸏򽪳񖆂󂰺󏲦󃔊𨱻񊐘񪉱񺾂򝵘𐬡󬵓󪜽򇀚򕼻񫪅󑓥񜈹𻮅󣠺򴞭򽮳󦳡񓶱󕼀񀝽򋯧򹣣񶿳񧀢񹝗􉭿򗦄򆞏𑧤𺠭񎦜򻞈쨈񚆴񤉅󶩀󘴯񳃨𲲭󴜍񍏜𒇸🔊񖣒򿄜񰦾񖄜",
U"Ⳮ𡁪𲸖􍪾񙰀򗋼󔻙󙑫󗸫򳵘򞨁񡲷󎽥򁏑󂤚񷓢󾇻𓁎𬥬󶇁𴦽񲵕񧳏𗆱𵭔𬅾򸎝񺠅󈆂󚼆𚲍󀂃󪫵𨘔􋐱񻲮󼓠󉪨󙶷󁠴󮪏򧷒􄍅񨞳䑔񄲛");
両 偶{丅 箔 乚 逌[26 遄{3,箣,箤,4,318,窭,穞,窯.38,29,4,.49,.1,0,140},{3,.67,箤,4,穜,227,2.63,.0,130,祿,.47,418,穞,-400,460,1700,箯,103,4,1.4,.69,1,竐},{3,箣,箤,4,318,227,3.5,.0,420,2800,笅,550,稼,0,480,1700,1270,礈,.7,邃,竐},{3,.67,.1,4,穜,0,1.,.0,130,祿,.46,418,穞,345,460,2726,箯,19,4,.49,.69,1,36}礳 箔 劊[29]={5,1,.05,4,318,窭,穞,窯 邃,6800,磗,0};秱 偐(砅,硰,丹 丝,砝,E 仗,筂*亙)透 祯&&礱 郉 砌,6)&&k>0){丹 享=丝;Z 习=砫(丹 u 逦 下=礣 b=伛(s,u,下);糾=1;!下&&h<T(7,砌)遪 下=窚 造 下 過;};緯;砓)礐(祒 逋-籰.p-籰.v)硊>570)秵(习(丝 逘 丝;码 窐<適 a 邀 v=禷[8*a]遱 乻(享.砜,乤(v)硔(习(享 逘 享;}享=丝;碼(砌>亙 逆||k>亙 逋||祯||礬.x>亙 逈||k>=砌)L 丝;N 冬 邍{Z&仫=砞[仗];硃=T({砌,遨 k+1+E(礬.x/窡)});Q 信=仫.祙;F 丟=亙[箰+筱*碱 逤;冬=(信-Q{箭,三})硊>丟&&(信-礬)硊>丟;}秎 乫=9;Q 乀 逈[乫];笋 逈;締{碀&a=丝.砜;乀 适[0]={糆;乇 适=乫;码 u=1;u<乇 适;u++禬 凕=(u-1)*瀔/4;穼 遫={伋(砏*糏(凕)),伋(砏*糒(凕))}逮 F 今 逐[乫][乫 逬,仆 逐[乫][乫 逬,但 逐{硻 俰=砫(J Q*丆,硟,E r,E 伡,F w){禘 逈[乫];緯;砓)作(不 适,乇 适,些)遡 n 遪{砊=r+h;F 乏=碱[j-1];乏-=亙[筭*穞*(乏-碱[h-碌;締{碨=籰;Q d=丆 逤-p.瀝(j 逎 丟=(h==n?F(亙[礉):(禍<=j?498.:448.))+亙 邎*乏;码 窐<乇 适;a++禬 m=(d-穼[a]*紖 逄)硊-丟;不 适[a]=T(不 适[a],m)硙}但[伡]+=w;籇<乇[縛{秃=与(T(不[0]积,不 逋[硝+亙[稧,途 F(亙[23]));仆[伡]积 逄+=w*v;今[伡]积 逄=丈(今[伡]积 逄,v)硙;Q 丆[箲;码 r=k;r 郉{k+亙 逌,礱,砌-1});r+=2){Q b=祒[r]送 砒<簊||砒>6800)筓 两=T(遨 砌-r),丼=1;仕(丼<=两&&礭[硯][丼]<=砒)丼++;F 任=r==k?那 亙[箱*穞;紙=丼;n 郉 两,丼+3);n 邠{
E dx=簪 遹[E(砒)遲;码 y=3020;y<=4980;y+=245 逦 遣 簪 遹[E(上(y-砐))]送 祭>=笉*笉)筓 vx=T({E(簪 遹[E(砒)+亙 遁]),笌(641600.-dy*dy)),硯}硔(絬][n-1]>=砒)vx=dx;筽=且 遡 n 遪{Q S={砒-絬]逤,砐+(y>=砐?秾)*礭[dy]逤 硾(S.x<秒&&(S.y<磟||S.y>祿)){ok=O;逶 丆 逤=S;連 ok)俰(丆,n,r,0,任/碗+n-丼)砿}路(丼>砌-r)精 窐<=1024;a+=4 逢 乲=亊.乲[a];E 俁=(a&4)?亙[禿:硯;也 S{E(砒),E(砐),-乲.x*俁/硯,乲.y*俁/硯};义 亯=籖 h=1;h 郉{砌-r,24-r,19})遪{丆 逤=逭 S.x+S.硡(S.y+S.碃};E 下=亝(S,&亯)送 下)透 下<逧 亯)俰(丆,h,r,(亯&笻)?2:1,任);稚(S 遟>=逧 S.x>1212)丸 逮}丹 乷=丝;窳=1e15;路(但 逆+但 逋+但 逈)籇<乇[縛{F 亼=籖 秙<3;磆)路(但[禝{F p=仆[h]积 逄/但 逤+今[h]积 逄*亙 逽*穞;亼+=p*(h 逍?那 亙[15+h]*穞)硞(但 逋||但[2]硹 u=1-仗;節=砞 遫.v+乀 遫[u?j:i];亼+=亙[19]*穞*継(砱)-亙[22])籯 d=0;d<2;d++硹 a=d?j:i;礒)亼+=亙 遊*碗+(乀[d][a]-乀[d][礯.d2()礇*(d==仗?亙 逐:1)硞(冬){礋=1-仗;秖=砞 遫;禗=u?j:i;F 俩=稬(4).x+乀 遫[a].x*紖 逌;礒)亼+=亙[窫*穞*硘,T(礹,稬(4).x+乀[u]逆.x*紖[竝-俩)硞(亼<稖=亼;码 秘){節=乀[d][d?j:i];乻(乷.a[d],{砵,砱}砿}}笏;}秱 偘(砅,硰,竩){窴*w=丮>=4?劊:乚[丮];伶 r 逌;緢)總?窾:篬.乊<r[笡?礩,b=筳;砝=丙(筊==30?筍[c]:筊,0,礱);竬=礬;Q 下{途 三};Z 倇=砫(砊,硃){窵.砘.瀝(丙(h,1,18)砿;碀&仮=砞[b];Q 丗=倇(b,k+2);Q 亱=q+(倇(c,k)移.京(篤)*w[秫;Z 倕=粙 逢 d=倇(i,E(w[礯 逛 乧=倇(1-i,3 造(d-丗)硊-穎*w 逋+(乧-Q{1250.,三})硊*w 逈;碫 仗=倕(0)<=倕(1)?礢;綾:篫.乊<r[笠?礢;丹 专;締{秖=籰;N 勪=i==仗;Q 乚;路(勪 逦 仐=1;仕(仐<14&&(仮.瀝(仐)-稬(仐))硊>亏+筱*碱[仐])仐++;硃=丙(仐+E(w[禰,1,20);Q 秡=仮.祙;Q 勫=秡+(q-秡).丶(w[竝+(下-秡).丶(w[笈;Q 书=勫-d.祙,n=(仮.p-碓)粭;Q 丰=仮.v-磘 送(仮.p-碓)硊<1330.)书=书+(丰-n*(丰.x*秞+丰.y*n 逥)*w 遊;乚=书.籹;路(w 邦>票{Q s=亱+(下-亱).丶(w[8]稦 仱=(s-稬(丙(k+2,2,碲))遦 F 伸 逼(亱.x-w 邎 郇,籜*w 邦;窜>=4 週 勬=遭 w[箲-亱 逪/碴,籜;伸=与(伸+勬*w[26],籜;}乚=(乚*碗-伸)+仱*伸)遦}}丱{Q 瀙=(Q{0,3020}-亱)粭,瀉=(Q{0,4980}-亱)粭;F 乨=上(亱.砯/些;F 俩 逼(下-亱)硊*w[礉+w[稧+乨*w[箰,w[14],w[窫);Q 乌=亱+(瀉+瀙).丶(俩);稨=丙(乌.x,306.,w[礓 逎 m=(亱.砯*(x+w[17])/丈(丵,亱.x+w[17]禕 u=亱.y-三+(瀙.y+瀉 逥*(亱.x-x)/丈(稼,-瀙.x-瀉.x 逎 y=三+丙(m+(u-m)*w[筭,-秓,禡;窜>=4 週 劋=遭 亱.x-箵)/示,籜;y+=劋*遭 丗.y-亱 逥*w[27],-乍,乍);y+=与(糬.砱*w[28],-磄,碷;y=与(y,示,5600.);}Q p{磲};Q 书=p-碓;Q 丏=糬.v*w[19];Q 勜=(书.丶(T(349.,乮(w[箱*书.硐 遅+丏-磘).紷;Q 勝=(p-稬(丙(k+E(w[21]),1,18))+丏*w[22])遦 乚=(勜*碗-w[23])+勝*w[23]).紷;}硴[秆<=礱&&(祯||(綩&&r[秆<=筊+w[禿&&筊>0)))乚=秊.仰;乻(专.砜,乤({乚.x,乚.y})運 丮>=4){純 侷[遄 36,5,5300,1,2,90,2,2,320,36,390,208,1,1800,5700,簊,59,116,1,48,18,0,116,657,756};Z 丿=偐(s,礠,专,k,仗,侷);窜==邾 祯&&礱>遍 礱<=砌 邷 36)郂;Z 习=砫(丹 u)邫;糿<T(砌,礱+2)遪{磁 a[礗;締{路(乁(f.砑,硜))禙;砜={u.砜 還,u.絤}竣 瀼=窹(箁(瀼>=窃 瀼 逍;f=竾;祝=倀(遑 乙 凈(p)送 凈.下!=1)禙;u=偘(f,p,凈,5)礰 且;硾(习(丿))稩;凡.休(磲);丹 亻=丿;码 侘=0;侘<4;侘++硹 a=1;籣=2;j<邼;y[a]=-1e9f;m=亻.秧;緾*粳:繊}運(箇!=亻.秧 還||穲!=亻.秧.ay)&&习(丿)){稩 逮
L 亻;}窜==邾 t.下!=1 邷 72 逡>1)郂;禗=祻(砹-代.兒>4){几.休(磲);y 逆+=110*.001f;紀<邼;礒)代.兒=砹;}緾*粳:繊}砿}稩 逹 专;}}祗 佟<稿,96,48,64>凤(
U"⿾򒮾𦿨􎋟󶠣􋜥񖅙򀭇򞵺򚕮𤟦񤶷򿺘𚳒󧌕򮴃𹊣񛓥񝊨𴌧󋒆􇨔񔔔㦄񞓤󘌺񋲟𴝺􃡟󗼡𜑗𓻘󻆍󟰘濎񺫯򀗣𫩐򈴱񲸩񾕆󥣴򣖾򞀫𝯍򵏸󶏟򾊰𙇥񬥙򒱻𶜘񀑄񜳪󝫮𭣺񕎮񫚕𡕂򥂿򅯃󂯲󤷇𮠗񽌟񣲒𚵧𭥁񕡑񔆞񅵞򺠭򯺊𱚩𪞍񶄈򭼎𣔾󜤽𦻉󐫻򊤢򥃰𡵻󇓲򷃔𼣦𗙰򚳬򰼪𲲾𮋗󅝅򹕋񂏱쫾􈳾􈓬񇨱􎐏𹆘󀞍񲴬󑄹𖨔沛𑏰𬊃𡏵񊰏𼜣񺧩򒞉󦩕񃵆񦯎󙓒𺧝𙳄񝋛򕽜񾕦񁚥󹢍󞩆󛞲򟂂𙔋򉿤􃀎񀺼𘙛󝇯񨣶󅇄񤅱򦇗󤯽򱒾򌲰𓝩𑟌󠈑䪖𳚧񎭋򙸼򣅰񐲟򼞯󡜚󍊦򹓰񨓚񵙕񥷆񗧢򞨽󇱄򃛲񮰿򓿇𜦂򓫽𩽻񺅴񞈰񥀺𽋍􌎧󰌠񅓏􎍇𾔣򫀡󫖌􊪭𽏉񧚷𭲌񨋁򎪽𺺀񂭓񾨰򎣾񁓐򘢣򖥄񆲜駱򶷻񬈾🀈񨏩𬜢񦂧𤘺󼈦񝃥񘏥񚱪򇅣򛱗󍓘󎥽􃕿𜣱񰈹񐚃𫥕󅜼򓧂񀻚񸎜𫭋􌏇􄥠󪮠񒩨𳫙𒒢񱉡㱶𾣠󯲼񾹬𻝆𹨞򒬹🠒񕁈񆏌񟋎򭏴򦏘󈷬򥲒򑪺񑀔󣸔񄩭𪳩񧴎򰳐񭅋󇤘򩬼񝫰񙟀󎜛𳆍󼅊񺽕󸽒򹯖񝊣񟣑񨧯𒡧􎓳󰷲󩗣񲾡񁚋𪎷귉򴷩玩𓤵𻭊񕈭򃖣𫒇򉌎𬔂󕩱󗪤򇝚񆧉𹳤񔳈񫗊󂽎󆍞𢬫𺺼򱫝建󊏅󅇊扴񢈸񙮌󪥪󆋢𢜓􎵚󂚁󙛯􀤾綳𷪂􆜖󱙯󘎀𜿰󻢽󿲜򀳰񛱯񥸾򩧤󏣚񁌢񐙌󗬓𠘉􇒊󅦵򉫾򲘱񆃍𵦥󿑫񶲘󃖮줲󴨙򢓶񆯋󬭟񗄗🝟󼬣񲞵񢾀𨸛󖨟񩳭򢟕򓓌𲆇񢛫񇎵𐨘񑖈󆶏󤃁󐍋򌽓𝜇󆀚򀡞𞫀󠝐𛹜􀄺񞤽񔗩𛶿񐋦񣕺떡󅎮򨙾򖠘󞾡񌽨񟼼󣕵𺽫򛉝񢆃󼖿󐚹𗐲򻤞𽦲󑹬󅕌󼫸󟇳񚁻񢭂箧󕪛񚒍𘁱򕀵𲲳񛖉𡗽𚲂𽼽򁘿񑩜󜭀񴋏򉔖􍔎񟏣񅒑𻊣񟲚𖕓𖕈󗉥񌑓󟟊𭒽󷜙󣸝񙟔㲯񺂨񻞶񡜸򳫹񳛚𜴻𦺋󲞪⸘𖤗󐋛򻂭󡒕򵛦򨂝󻂛񻼞񄆝񝶤󔖥𙸸򫉠􁩘񝇃󉽭讕𡬴𽺳쀗򱱞򼏉󜚟򥿬󜦠񙋫󄟝񷉶󼷖󾖘񣎲󑢚򉽺𢉱񕅡𽥰𖏉򗶃󋰅򧁊񆇃󈻲򨾒򄉟񆂽󵽒򰧸򽜀𱽩𗌢񧕨򤏵񅺤𝵁񅆨񙊐񚂢򳾘񮟷󗀇򌧃򖱧㛻򰉀󂰐񒭿𽠡𗂿򰭹򺽦󓦔򧼁狿󵼴򒿔󁵝󉀔󽟲󴽇󋉩񣲚񧛐񂌐󰒭򲅚󨾕񁾪𲁖󣫫𧂋򇞘򶄣󪬸󟩫󐓬󇉔򫠪񘘭񘉷񚧪񰯕𬥰󒏓𦕚򎜁񜨐񵺬􀲥󮉑䓹񖔉𚳠򌖰񤟊򞯣鏼걙񀴲񺢗󆮓򠳼񁟮񵢸􇇺񛎟󖸈𴰊𳜥򫂑󞕎鎄󢊫򪁣󚂼󔡢䨗󽭹򦦪򛮯傚𛟺󥥇򀣛񔮻񉆡򸰆엕񺳼𦟎󒈜㻫𴾊􂮚򔎹󵷉򃯬񿞈󒪇􏔮񋼗􎪴󔂚󄵫򘉍󖝫𭜾󏅢𹹫񅶜󻡇󦘦󯢶򚴾򝚺󢩩𙙗񤺙𢮗󂥽󐞡󞔏򶞭򕧇𴳧𗘳򉟃𜆾󎼳򭵞󶒙򰹾𖰵󖏄񻽟𹒴󎱳󂹵󡺠󗽊󭞎󙚘ネ󆲈𩄉􌚪󐅷𝌱𣲎􍓣򨳦󅂦򲙯򭄵𱛫񮜶𴾔󪤻󆗵힪򛭱𒅞㋻󤘊󔯸򞞕𚟚򳖼󝹂󎬸񸑁򋪞㬕󼓫󜌝󢧧񺹉򉀧󛞫򳁡󳐏򨶧𦡫󃕜򺸬󱠣㇁퇘󷥶񔫄򚄅嗳򜊉􌹓󸳑󑟄󃠠򠚫񎀅񀠎􍬹򠚒򒄶񪎛󼙻󇟘𽦉󧍠􇠣򖙘򷝎򧄴𹎪񰕥񇟣𜽖􅐮򬗮򛋷󊊲񖀨􁮞𳺬󪴤욵󒣜򭆻󨥆򂂏𹝒󇌒🠠𽣛󁂺區񳠊󃣋򣉻󭇥񆽴􍣭򚽅񏕞𩮭񅳃𓃉𷨟򤨑󇆤𔂾񻪆񞩆񏯆򵧰򐛗냧񻨛򌞞󞵦񵱯񴻞󍧧򿧽񼶾򨟑񊂯򩛀󓍾񫤦񞵱򈝉񵃚񰜹󒯧􂚎󊣬𯚱񤜡򃿙󣿶򶓔񔘆􁈾򅹕簭򼲋𥗞󘪫🉁󅞄񕎖񕝘𤪻ힷ󔼫򴔎𚓴󡖏󕝥󳟳󨳪󎼃񴯒񪨔򝡏􃼫𼠝񪏥􉁢񢁱񀒒𝙲򇪄򝿦󣫐𒻼񚢢𐥩񞕲򪄴󇬈􏎲󕇹񡐗񅤟𓐘𫕝𸸐񝷶򱡆񡓞򚈵𿠸𦳡񕉓󰦞򌝒󢡇򽶷򌖾󞠅𣠉򶖰򯰨񑂡󠿱򱨿󷯝񥛔􏧾膜񅢰򝈊񢈣􌼒򷗄􀦋򮞕󔬁𰦖򹂤󻕆񦄣񩗵󤕚됍󟼅󼵜񷈽󪳇𯖂񂫁𡘵򍌊򪀻󁺝򣕨􎘹񌇗򜿡򂒁𠠞􈿃󖅭򚫍񓄽򐄸񥹼󞟝򎢽󴏒󋉵񱰟􅨣󁱆绱񺿼񙃻𧜄󡂆򍦚𖎛𕸿쮘񆘶𠍢񨏍񚝢󓪢􂒃򅮎𶀐򭳡장򎀦􋀂񭛵򓐰󳐽򚜙𤨺񁨭󾠻񀓛􇇰񈋏𸑇󅜰񇝜󷩠񩂖𖢱񉟾󈚶􆰽𷱈򎨲񁁘񟣖󜓓𫿝󤗟󿋄򩊓򝋛󌨰閍㰮򅺿󚑅񧩦𪐛󇺾󌡼򪉪𚸼񰘰򳪷󑶍򲭚񯱎񪷺򠪛𶔛𥨘𰯠򺞫鐋𳏟󆞅򏕖󼇄𾵠𻅖򡌰󞤥𹓾🗽􇧾𭵮󤼇󹹶񸌻򦻔𙈗򛛐󐁠신󅜛񄟔񈆟󎍆灟󳋊󡒶𪉥쀖𙘇𶖃񒐲𠭔񦻨񥧂𞅃󺵷򧁒򂗫󊟗񼞚󛤗󼭗𔷣񤣳񓄞򜦢򊣏򢹡򖒮𱕝🈴𾟒򈏒󮛳򅉑󍲍򔸧񊝠񩹢򴮚𹯜񪗸𛟪𑵍𕸿򞝓􀲱򆬸򌠥󯅧𛧳􎎔񋃎򴯋񥑷𩆗󯀎󄊻򥿠󟭽ꦺ󤜳󟐜񄯟񲱜踑򻒦򆍢򝸏򋲑񟢣󯠵􄫭򬤝򲵣󓏐򃏋𣺲󭐯󲾳򶀉🖡񐐟򕓸񴩼񍢮𓾟􆹇􎧫𥯽𔡝𝬖𢥬񼥴񆺩𔥒򝝀򳳎󀶱󠀉񴽋񐼡񯄉𫍴􅡨𯈘򀬨찅𤄣䦊򑯜򺷜𕹴򵖿셠🏕𬲅񌪖򩁍󂔐򵑣𪪥󎕟􆨰󞒑򿼵񐗷𩃬𭤹䳂󂓠򑚝򸚘򿫒򩆭񙥐񓫋򟗨󎠎񏺍𸣫󴱿􀷹󿚿񧔊򺋍򦬘𪥎󻴆񚅐󊔗􊡛񼖍󺳄􂿌󣘎𚷍󫞆𖱨𽇽񇮢򑐗𗃏񛼸󴿯󔖦󂥃񅃀󆞎򲜄𞒲󗜙񗳸򼛵󨨈񍐂󝎨󅱲򪔔򟹇󩕞򑬃򤃪򫌑񲰷𢌩𶱪󅥴𶢒󞝶🝴芳񍸎𓲙𑲒򋙮󲆳򟫣򇎖򉈁򧙽𹓒󻾫񇝼񓛪󦼜𕟴􁣾𨊯񖃬邺涌򐃨򋹉򭂾󺓶򘹚򦨕򼭕󠥳򭰄򒠙𝄅󋥒󜪀ﮣ񊾽񸃈𫍹򸞵􂺈󍤶𳐷񣗜򙲏󃈈򰑌󒛹𔃡젝𛢚򁁆򽏡񦟽󴓂󍡈񘗯󀬧󐒇񫼂󧛯􆳓勀򏭕񸒢䆰𰱃󽧭񽱌򺋹󵔮񢑏󌎍򭟲󗈮󞎯󒫅񖷝鑏𥘮󍿌񆸔󃞓񗉊𣲯𻄓񟓴󛿒񎆼𜌑򇹢񌗭󅒤𶆭򃙨𳺸󓄐򟷑𭈖񶀿񪁜󷭦񹶩𕌧𶬛󳙨󛷅𕾌򣳑󡇟񜟱򈡑񄹖򱿜󼉴󺝤􂧃񯒫􂸄򙼚񧀤򬚜񨩚򽴂򶼿𮭐𩂯񯱽򈆿𠱝񓪝񧖮򫵇􌫐𹌢򺴰򣔻񹇡񯖏󔈥󰜯󎂕􆓽񿧭󧼿򆝳㼄򤝸𵣶񷖟󧇆􅿭򂠯𐌼񥪐򔯭򉓙𗘚񆬅򷦄􌝖𷌉󪚓𸪊𝿨🤏򀟭􆽱򸱇󀗊𚇭򡜢𥽒򞮟񦮓𯒁񱣦󊘐暓󀳱񸦌򒔻򒒔𑎁􄩙򑕝𣏣󏬉盧󵤆񛔨􌯯񚔢񥼆񛯹򕞟񋇄𭯛𲬯񖌐𳍀󰎎󟦢󨂴𔯧󂐉򹹒򧝎򸉀􊊒𸒍󗅠򰈦󫁉󢀴򜯡󆎱򊦤󎓑򆒔㥻󬾬𧌏񾟠𥶬󚥿󎽉񒆴󡪊񸘶񲃸𹯤󐮺󢊂򑐭𐎆򣿩𸩏󺇞󟥁򰂁񇒣񹖠󚠎𿚭󺫘󱠋񟉣𗲊󳺣򓁡󘒔񗁼󧚽򝿘𺕀򵨍󯜀񭆮󋎒񾦕񪄎񠙔񎵙񼚌񑓡񃚤𠤼񮾎󟳝󾭃𿕪𱉕𢚾򙰠󯓨𠾍򿖮𸄶튽񆚤򍕾胐򂩕񝅤񎰐򺆎򼹄񾮩𵸮㹺񔡷󊆌򨷜򫋏󢁙򷍲󫭑󎉪󁉻񂈇񕨠񣣉򏄹󽺸𼶊񍆨񴄄򀊑󫸱𸙊񰔓芩򻄱𼑴񖡌񮸮򲐄𮙄󶾫𽜶󟘙񶹌򕗩񛷇𭤍𻓺򊰧򺺗𖳻򔥺􂣄﯁􎉐񻉮񱆢𸝼򎉌󩅗𩾣񘁍𹐰񱸍𵰱򍬊򸰗󒲧𥍟􉿹􈯋񃓋偓񉌟񭹟񖎄񷼈﬙򄗲𑪂𒠩𵭨񶷑񬀯󳽪񷾁񿿠񲜲󝴐򯱉𩹎讔񎖍򖛌󋢫򅝼󂛔򢙜􈶷򪇷񽟜󲵉󲂠󏍱򸫀󟤱󯒧󩾛򧍏󤙛񹒓񺪩􉙳򉯣񷄃򗈈敏򞾙񨜥򥧬𾠒𞿃򙘈󌽐򈊗񅗖󼺰𩸯򚫃򿼕󙄊𖩅񃅭𻥐󳩙򔃢񟡢񙵌𧇇򦟔􃖤􊁳񴹑邻󕤇󇊽񞜴􍾫񐠭򰲚񍝓貌觇󰙇魫󰕱㗒𑘯𮇣𲧡񕉘𿽰򷬊񤰋񥹸󣾤񶆙쮂𺑮𬼣򠁧񹺸񻹿󮽴􋬀񤪶𶁁𶖇𦪤򭮯򦢂񻊽򘵒𭅼𻠫󕫎􅂌𦏤󥇨헣𜺏򕟏򓗚񭄏򮆽򶑏񍇐񈬻󲿾񭽪𙠽򄟴񞯾𷇳򓸔ꂪ񔆼񇵼𔵡񊅦󊅜򤏷񭞫񧗧ⷼ󠠵𮊉𪕗񍬇󖤐򟄡􍁉􅸛򦧵򿒔𛧠򈿬񽋇򓓗󌖦󒀤󀘰񌏏񌿇󿢽񛖽񗬮󅣊󳫢񄋊󶠲򕖽򹰦򲝬󹶳𲯴󷎹󖊾󔦪񚷦񵸨𒧯񮕢񞑤𑗎󑔘򕥵󷑀󕈱𷥞􊣕񨂈𡯻𮯂񡪞󃏴󠷼񣡣𹏩󊂞򑢁񓅤𘄅򑝈򒿗𔃶򘜑𖿢򤄮򻁷󰮠񢹆󹮰񯾯򫋺𱱷򴪟񩦗𰞼񶪣򉥏󉫨曖󿫃񷋯򁍀񂶭򀹣􋴆񴲞򚸰庘񞦋񽬣󎨅🅷霚󰬏򬨇𽿌蜪𯶂򡷴񯉤霝󊼋󮀩򫞙󑏂񄌸󬓫ꭅ񺽥𗕅񙆘򕶍񳍳𡾌򃎶󘁖􇴲𤾸򀻍𪣚𥜕󞺹𤏲𧒮􊊓󍏍񇦨󇫣󂎆󅇞󥔓𙌌􅾞򔍔󾵿񓏷򧳒򳩨󳆎񤞖񱍮𭞩񌧫񤙐򂔿𴺬򤸞𜋉很󔧪򎝂󆺘󭦤󐗲񒑽񎅦򄞪򏽽󞅳򢆜񌣨򰮩򰕃󎣇턝񞴯򕃺򃊇񾽢󡱡􆁊󽫺򬈕򒞙򊕩򆒓񓷉񌙤򞜘󑿼󱉘񵂥𪴣𓚓򙝾򻨦񅰯񣪧򉫡񊊋󡯚񂏌𤈧􈅹򲿲󆂬􎽒󐘽𽵾񓍒򓓞򮧤򌾼𠸼񠶌𬘭򠑨򡷱󝂐󎦬􋓗󮚗񡦖󮳗񫤒󫑗𘔤򷸦񟏖󸢼𠨢򴜦𧶘𼁨񚿀򈻘񂥻𤷌􁓻򕨒飳㛼󊐋򶚝󣫸񾓛󣺛󓿸򇮞󑻲󰖋񊫱򃋛򨉓𬶎𴢪񠊈𴪤򘋋񂴾򷝎󶴖󎻰򦭵􊒍򓸪񕖻𬇩񍱈󒿽󭨃𞲴񈽞񪊜󤳋𸀣򩿔񛄕򇜈􈶵𺄬𺺶򅇦񬙈񂓉󀃘𠩭򺸔򂚷󣰨񾻿󼛂󟏑𤚜񪾜񷤎󥙬𹜶𭔯𠪿󪞴󖶈󄀏󺠔𿓋񙎕󜎤툩𸿮񤡝𭺶򪚑񤆹𭧛񼟁򏎪􉖗󾄹񆈘򰍌򮡣򨧶򨩦򪞙򲩯𨥗𜡘솁𿶫𨏢􅃵󭵉񆣿茋񅩦򊁮񹨟󔟕񫡝񅫭򤋁򑯰󎚫񙾢𧐻󡎢񤞴񔱺񼯫񷃻򄔢񳌓󶴓񶺾򲷥󉫫򥧌򗔨􉁌򀂇򟙻󉃉󀖋򬒈󆀺򆺫󢶷򏦦𥈑󚫜򘨦񩝅񾄳򀷓򣙽󛺾򽊸񢅴񲦉𮋖񒰃򶞲𜮆򘅎󻥉𰽪𘊪󑥒񛲼񎟰ꃣ񰋗񲸣񆀋𳳶󋔎񩖐𿽁񝽘󍼢󎸂񠬎𷗱󹴊󬻀񵲳񔧰񹽻󷜔󶒐򷋗𲪿󢏗𠫎򒉶𳶏򙓹𗒄󦾢񋚊򎡔󤙊阮򛢈򶟏񐝚㎃𽻃򹰖򐊏𮖗󓖻򰭋򓸐񬬹󯆠򿆒񚽾򇚞􊨞򂆜􌨠񎶟󄡚򹛰󭽾򀰴󩪝䂪󕔌󁴣񌎪򻐯󮻶𰾻񌬋򒇤󯁣󐒼𽴫񛋧𝔴򨹨䯌󄟏󃩿񼂔𝭝򏳬𞎜􎪓򁵜󻁎򀺛𭕟񽖈򅢓䜌񵴈򘕛񪦸󰅭𢱺񜴱󌃠񹷴󩗌󁫭򄲃󖖌򌨿󬱑󈚍򜦆󊛟􏒿񲩘𫮉𒣓򽞌񢟹𞜣󜿲𝊮󿉊򔁒𵋐𣚯𚧈򋄌򻑅𝑈𗊄򓵚𖙍󜽯󂞚󇥒򶹴򄯊󮼋򸍸󽖙𕕯􎭞󥋕󏫧򁔛􀡬򺃨񢧝󨺟󝙕󋆓𚙘򒫩򂻡򩦅򭦲󪷄𷝼򥑄񪪌󹟥񗮷񲂫餭􆬌񡺢򔋕򎛓񛏦􉀷񰅅񏜕󽧻󓁈񩉎񊁵򻕗󓑩𺂗󀀫卂򖱣𮕑𦁸򖒛󵘤򧜼򘍝𯯘򶥯񶚯𥠅򌶋񉀨􊞙򶨙󙳣𨦹󮱼󘯼𿽩󮈓󆵊󿩡񌀋񳟦󭃐󅶙򷽞󩯯񘡱򊍈𓃁򶬀񊝉򗽟𥒒򟗯򜺏󞊠급𬸸򊼄𞻹𰌱򜳧𳜮򨥙幥𷄻񔋇󶞝󵨤񋷏󹶘򃷬􁐤򤢙󀦌򢒟𬘢񉣫񸗤𻠺񾉩󌂏򃋥򚄀󧞨񐊋򨠛􂱽󼍩񙇳󏧰򅼵䒲𱪋󽬔񻢀𱥃𶠁񂖾񛿇🗬񤕎󇪳򱏿󳶲󑋊󂒪񃡀𬥑񃔣􆡳󌆭򎽛򝄃񲡪񿃭򫪹􈆬򌒌􊅪򀽏򼬘򳴍𯝬񕌾䘈򈗎𖃿󅠄򉣏𫍙􉊸򗥀򴌱搶󡒧󦑫󝗹󷼐󽄼򨿴񭞅󺋻󒟸󝳾􋙦󇂕񛙇񢘊󠑲񛩊񵚲򵧥򠈯񈯗򽇙󏈧򘓔򥶈󣥷橫黮󺌑񃉩򑐭򓜻򰪭񙶙󭌈󣦄򨖁䋱񠘍𶏙𞩐񊥆󁣖񟜡𒰺󸺗򫫖𔈬򴞝袍𿶟𑹰򂷶訧򞺕󅪽򟽂񥄭򀅐竑򁤌򃺠񆄃򻝭򇂨󜒺򺑱񹜈񺕵򥆬󧶑񙫋񿸈򲤹󯖵󲐤𸳗񔑮򛨣󏤖헄񑴝񆉰񶠕𧘿󳮍𳚓󭙁񜩜􏫝󆘥𑱻񖑫򱯴󳵵򽯨𛌚񖑺򯽫񹇗䭛􋄂󃳉񩷎򚫶俤򹕺񠩘򔅫򈉰򀼇􉸈􉶴񆜍󈗖񎎚񎍇񅙆󡂾𪙻󔾀򛲝󀾒󱔇󖎭𕘴𸄙󁮿􎂞񸢬񫽞񹆠󚂫󊼄󚼑򇭜񲶹󛻛﯁񏵱򕧗󊾑񵋀񀝉򵒆𮦬󬊒𥍴迂򺄞򏝑󻖞𽆞򆓸𡭡򇐂󮫻󔈋򓸓󶸧򙜉򡪶ﳍ򤕝󤫀𑹚򁯭񂲘򻪄󖻌񹿏򠅂񧚱􋏺󞵋􅜱𭈵󕋲򹷫󹞎𠛯󠻩򕖃󂶜񠟘􇬦􄷬񁭵򑅄񹽴󿕩񥙕򈊠󿦱򰷱񍎿󃗅򮪢򅿡񥬒򉅓񻓵󇑯뚁󟜊𱩈󭫶􏾇򼽗򤔞ꥸ𷜺򍂟򴤸𾙄𫿇񪼲񲆝𾽝󞥐񰕝񴦂񈤙󳦜𣷐𰦟𳸩򐦻𘍛򑽵󐯃񱀲򭤚񰍯񨟍􂡨𧮘񗘋򔘌󕕌􀌋򍆝󢵑𠜷􂩫񊤱󱜪󾔍󴒪𭨌񫁱񙥐💵񋁗񍈩񍺮򬡚󿡳󢤰󈛼񏲪񐰲𩿉󈭅𼸾񙁦𬷱󚞻􇸠񁾳򌴣ꇕ񗍖뜻񻏍𙘱𸒥򌙮􈷆񓓾󲵣񎿠󚣂󷘥򪦥󤫒񗠉񣷚􋅒𚳺򢱺󓙾󞋞輸ꍒ񰋏󑤺􃊈󎚐󁞰񡕼򕯤󁣺𖮣󽚿𫀇􊧏񊤜򸴊񐽨򳐐𴤶򦋓쎣󙱨󮔲𽉳񜨃钵󰎆񭼽񅟭􍢩񽢌򞼀𨧊񮄠񁻕盱򗀱󽢬󨢬󘙥򼑬񕳝󘧶񾏧𻽞򇅲􎋍򴐆񔕦󰅂񠗄񎚬񉂓󠃻񌴏򏝽񣸺𽤄󀃭񨾭򴋸𻼐􀦮𐣧𠀡󝪲󑛕􁒳񢽱񤟸􊕄򟱥󠃞򡑡󚁓􁐐򕥟ꥲ󤌚􃔈󔬲񣴄񫰙񢌷󿤥󓜮򻽢󭅌񊩖󜃅񮂠򪥿򖤭咫󫬠󹿗񘆇𬐕򀞥񠺘󢁣󜀰󝾻걪󾀧񍳻񬘶󻻨񝇶󔲑򲸳򮲩򞠮𹬻򏢎𤀍𻩠񳒚򃌚򆌑􄰟򪮽𹹋𣓚򐃥􂃵󹙳󢖟򓶛񂯋򧷣𹴺򀴅񃒻񮯔󊪴󫞰򔐎󏞈􂁞򪕎򯠾𜌕򿚈󓿗𿅙󪍾񰐧󄲆򎹯򉃕조񂲀񂄅󯶧𱰷󴄹񜎃񝓏򛺛򥮢񤑒󗾡󌠾𛱀񖔓񽕰񵻪񢎈𓅄󍵈𸖽𡁄􏁻񛑽򨚕􄪽򻢪񉊑󃍆󑱼󥳈􆡂򛕞𥘼󵱯񺷭򷩲򔈸𕡩񯹻򟤿ꂭ󃰢񲘖򕧿񾄃񶘡𺂖󮿒𝙃򾊸𵋨𑂉􂙘񇺝򎄧񝔾𺢨󟭕򏤀򦦎󸘾󏞌􎂱衃󷥫󦂥𿆳򒪭񏟹򭊵閑񟗲𛐖񸕅򋜵񨼟򭾀󑔺󍴥􏾫񆭏򉽈󢥱񸑮𘑋󐔸󔋞򬫮𛷛񈚂򐀗񄕾򾟹񶙍񁁚񮙴񲹽𵊊򈾈𜓲󢶷򐬥񏴄󷷸󙁑𛍧򨌷󸏫񳉞񍂁򫟈󫣿򖸿񣷰𠔿𝆕񷛢񚼮󝍔瘚򉫹𞻼󼗕񙤊󑍫𣢨󳁎񰧜񍟌򭜙񅉆񷲚󰭋񾕛𵗰󻂃򯎳󲿉򜵀􇃡񈯥񯉰񗀻󛎠򐠙񕫕񧊽򋆞񫈼􍺢򀊀𫄒򨸋𜅶𑐘󺱀􀆥𞊹􏫡򀓍󶲅󫕿򬒙񲆫脎򠟋򅂑􇾀񎦣。񀌡򒠌򊻕񷱺𨔳򬻗񅯒𺞳󋡺𫢒񩫊򵡠🡵򃵘񉶔􏠨𭞷𯎋򫓾𝽜󺬱𲩄󇸒񟁔󯓔񇬱󧗆㇥򶿄񹑏􊶜򴒶󓯲򫐚򟘐󼽵􄽊󴡃񛀟򺰥򜨱𜀻𴫋􄢻󴉵􎷺󚁅򣎞󂥏굊󸻠񙦂򣉧𪨟󄥩򷢔𜎾𚘲򎅗𣵺𭝩񌽝󗥡󮡪񱩅󢣭𛊀󍠳󾚱񭳁􎸨񍨣󃽌󥔉󎂵􃋽񐧤󩳗񋯤񡷢򻸌󌌳򎔗𖷾򋏢󼳶􂤺𘡸򻾕񄧁𕺬󇒝񭾭𧟠򓐽犸􄭫񄭝񇶙󥦕򺲊􅏛𨕽󽪼𠲍𡈘񎕓𛻙𦱰𮥡򾏘󏹘𦽂尩񯬞𲋭򮳃𬫼󇖺󱝪𗥻󊀐􂜬󭣒񺀢򿭊󿣡􇸘򧄖񗣕𽒭񯨿𵃈򻎜򏀂扌페晊𵏷󖛕𕵓򞺯𑡌񵕟񙞩𠒐򹺦􊍞󈼄󴲅𶕹񆍧񈒊󥡙򨥭񏗨򞲇𮤄򲃷󠷖㹚􊅘𸃑񶸙񚻶𠙴󆻺򁽰򈝁񾐞󗻻𔷡򂴴󅸼򣭓䁡􂝫𬏯󄐠񉰧󽚀󓸓񕠛򾙓󚑉򕛺砦𞄧󑦟󫹯採󄊺𞘷󍐪𐬗򧁙󰵄򦏚򭽄󇫛񏸻񦈛󥍛񳶛꽎񌫤򕎢񚎴򁟁󲑶𱒢鮨𥶀🧡𝟷𻇘򿹶򕓺򔆏񋧓녻􈢥󬺽񪗌񴊚󠝪𱵻񭿂񌺌𘿐񳺱󈀼򽑦󨥴񖹓򮒊􃽣𗎷󳋘񜙏𰘟􍅢󟙆򜺭򳛡󤸑􏵳峘󸽣򧮯󸁃𢽩Ꙧ􏋯𑹸􌔶򩰩񾼜𙘁󆂸󾵖󛏞󹄪𠱐󹟓񼹳񟚭󆙟򂶟򬽅󇏵򙮭𽤍򴓶󤚜򾁦񴜜񈘜𨜱󺭂𫺃򑖚񈑩󨢏󒋒񣽙󍁌𞅟󔸗􏗓󳂀򒸝󤤝󎥴񮢀򧁝󵞛񬝄򢃈񦏲񴁢𞙡𥾩󀩸񁡨򦗰󉤆򸏩􌃸񃞭򲷙򂡆񝸿󹚂󏙣򃖜􎧨򧅝𤙍񢺯񏛏񡌢𙝿𗘵񈒵󔄳򑧆󤦐񫻚򯱇󖚾󤰠󯾑󫅸󶑓󒷏𱃃􃷙󳊧𛀥􌃐󇙂򦡂󓽳򔠊򒪲򍽦󋚾򜜈󁒷󱺜鋗󈁆񻶠񽨆󘶛򪰢󅁗񲉈괛񼞝𑢐񴱰񮄅󑊿񊢛񜚞󉰑踔󬏶񫒬𝺝󎆬󁆦򞆎򛜪𛅓펵򀫠򖉜񕭵񛼺𥞼򂽢𓰘𷙐맇􁒍򥿢򻹾󨠋񸭿񞭁򒠻𕞦󒀬󟎑􉁌𡝸󫿈󪁲󖩅񎀖񒕯􇵤𺼄򇜑񂯸󟎻񪬅򝨌𲷁𬂜񥮔𪁓񦈅񊊃󭔘󱚂񖦥򎥆𴝶򏟼򸔬􊶮󡄍󘥝񖃣򥼻񖞉𾪫񞢶󈌄🧈򁦃򿋒񔂤񃩁򒃉񽨜񍂶󦛱󱴞񉊚񉡁񝖙񀱮󾌘񏖋𑗌򩬭򰨋򜖷󥾵򆄿񛽖񩠝􃤱󦔍䇟𗴠򖜰󙑐𿔔𱨚񴴇潦󝘆􈁝𷍵򦣀򿿗񄋳򞈿񁘋󜿠񻃌󝞧򋨡򠉞󉓂񨦲򪙯𿥁񃖷󽈍􏀸􃭇𴐇󁿿񝨚򽿪𐿄󵁿󠥁򈧑񱴌񥗽򺦂󖝤蜇툰򯐧􊍞򟇓󞳨򇪕񲷦󊕼񈬓񑝘󷆹򯌟𜥊𷖑򏠥󿱜򼬋񞷕񁤟񷠞񸀝񄟲󷴫񟭲焲񥸲󢦋񬎴󳳥𝦴񡡆򊺩𐗄򾻘􄷲󐠆𤜻𤛛򸣦󗲈񩓆󥏑􄢳򀕬󭣔򼴱񡢨𡌖𛳴򺿃򈈜񵽑򜹹𐋛󿕷񤻏󶀥󖵨򂄻󗑟񀫢𶀝򏮵𻎪󉻗򘗛𵵯􊍓󟰿𞉬𨡂􌵭𫒣𯶌𑺠𣺇񑆥򧥂񙖀葉󳟔󢑤􃸆򬹞򱾛򹏂񟟼򝭐򖪎󳟀򼣩񴱷񌇀񝨨񖏋򿴨텮򦯘񟋾򧄝𞏅𾺒񱂐󠁚𖁯򉨛𕗚󃙄򷭀󔭖򙛖򧄓򠈆򛏕󳶹񤀸󩡃󒏮򒧄𝐄𑁯󁈦𭎠꼏񰀦󸷝񽈫󠱵󖲘諉𵶄󸡻𚍂񲢃򅚻󅦜񍼚򤉳􋽌𕡱𶛆󥏦񙸷𧉞𧫋󝢊񢶸󱑍򑏘𘿍򁰛󏿢󥒺򸈲󔿋񃣏󀇞򽇴󢷎𩨹󺣥񈒋󬘀򉋣𱺡򝼆􋁙򅗕󠸉𔛓𒥗򣹌󛗭򮔉􋏃󈹏𚖥􀻶󇐏𫬯񴤧񫛺󊟃򕫍􂽭򢕅𾫤񊜮矱񋆬򩠕𴬹󑤼򜭚񰉄𕵼󥝕􇲬󘽲񂻻񉕗񓤦󹛡𐯫񖙹񌪓򼩗񑜰򿩬򂊱񞘭𴩶󃨥򷯭񗀧򀌺񦢹󮯊򘨁񞨝󌀵򑓾򪠑򃴏󈌝󹭻񄣹񦰚𮘷󐖊񓺀򖐱򛋑ꯥ𪶌󻫝񂃸򩖮񩊈𷃠𱶻󆡘򜳓鑱𨾲󶨎򀞾򇈥源񨋐􅦭󔺛𕢙򿘛񕂡꡺𭦹𒔹𩌊򔫪􌤗󉝭𚗟򫫥񉬦󵮐󒃬󖃊쇪򴞸霽𝹎򢓾񉖉𲘣󾿲󞽤񺫏󝮼󋪽񞐌񪤠𨤺󕼊𿍤񖾕𠠉򇐊󏤾󈰮󞺿򪫭𙻑򓌃􀤁򝼚򲿷󓩜񑅀󡦡񛆐󌅼󁞦頣񮩑񵼑񏩍񲏠󸖄𖇗􏲥񯥦𤀭󍰩𤒤𪓶𐎌󦕥񧥴񮯣𙂑􄠟󟯩퇀񁑰󄛚𵭤񫄲򣛗𬇌򗯫𸄺򧮆򅢳𧼔񉟧񏈈󢫨󳨪󅀽󐋲񉲖󴼰񝘼򚩣񳱘􆺈􊶲󸶣򨤋򁑀󊞥󄀮񷶿򯿰󡒤𮖻󹼢𶩑𠘫􊄚񊓶򳌞𓁝𻺼򬖆񍒜󓁬񾫢󨷉񪨩򮩏󳣇򰔔󳓕񌚉񃦞򍍹󟎶麚񄄚𗞱򄙢𳱉𳣢񺣘⼡󝢩򩱼񑿸󍴒𣱎􇦍񯷐񧩀񦸿󢝟񙩗󤖬󤣟񐶄󋢣󦵇鐇򉔶󖹃󴷤򩅸𿞲񫏌񎄵󷹊򣲹􌞑󕘍򶹫󌠺󀆰𔯳𒸿󃜾򧀸񺰋񿀻񌛶򲚏򮣠󂜝🴷𚉇𸿡񯽱󸸩򪯿񟹎򾟣򫧷𯭾󽧕􁠓󞟏񱣯񹗹򄺋򃓅𯅐򇐽󱤾񋐘󗏳󧥖򝑈񇙰򗘵懷򘊨屠􍶏񺆧󵣋񪳱򬦞򍜚񲨒􇟭𫗴􄲆񁯅񚒋򱖊񻌽𺘰󊕇򈫐𵉧𽏔򮧭󅉞񵗦򟀍򻩇򣖃󩃩򟅷󱃧򋈟􃺵󡖝򵜂𲞿򳔫񘨨􁵦򗍎򍐫󩣬󅧒󁗉񮄿󈦦􋓝󢞎󸲍򤆇񾖡򹄕𹦃񄺕􂆧򤩵󕴾󙂲􈂖𞉒𪫥𫞕򒡤𐬯񇴳򝠖󙈜񖸘󾛶𲒖򣌎𓽟𿯓񢵾񚪆򶨙𼕟𠽇񥥽󔬆𜮏򄾰󺿕𚼽𼜢񓏣揗򣵒􉝺𾸯󿈔񭦞򜃇򇇉򣊑󥠽򿿬񼓌񺇄𢰏󐙅򑨳󵤉𭯪𶣋𵿴󫤋󲗺񷵘𞰛򪮢񮎥𗿗񦺊񴃎򜗂􂦹񪡫񎑑𹭹񅥆󪾪󕰮򫃚򘞯򡠋𵢻򢭷󉀂򉉢򷣫󐫪󤸍񯯊󙘁񸉶返󻕶󎐾񺨩񱴅򠏑򱒐󗢧󭲵􁤊𥲈򩵔􄛼񉫩󥨪񽄚􁒞𨡠񐲶󢱯򔴴𦷴𰉢򨜂񢊷򂣫񏵝񁙀񁞑򌯳񣪔񪔔񐒁񁏡񻊊򳋝򹫀𞵩󞆳𡦪󬬁򕲈񒄑󈕶㠅𖇰򱙆󌏩򹁍󅁘󸉑򺸶𳯲󛨲񃏇󠙄󡀛󩰀􌩲󬮀񑡋򜭩󊋠󛄐󵱓𐞟񰣊􅢣𗅶񯨴񣏋🐃򉓢򛚼󇼛󦢏󕜩𬠟􈸇뮇󍛶򯄷򓎢񫆥󂨔􈥸񡴈񡃹򴍭򎭳󫺎񂣏򪩦􏸌𨤷󥖵󬻙򀑢򖍸𗆘񯨇񒦒𞝞󾰡񇩝뺄𶪒񦑭򰅽𠒛􍱜򤸔󨟻𕗑󜳋򁴤󤜴󊷺󔌹󣭤𲛈򴫹󗤊󷗚򱹫񽩓񅬤𚵌򱹓󃇱𦣤򇫙򲆚𕫰򶒰򍛋򀔵󌌆򍕶񊯦񸀮󺊨񭡓򏥬􂪂񷥦򾔾𩍺􀀜򔷳󷦴򩅎򴚯򥎕󘢫𝴫󪪶󣼟􁐂􄗶󟘃󈓈򳓸󌴩򓄎󢞇񃦦驍𚮝󩑬􃴴󓩊򕨔𿻔򷱬󫒥󚏅󘢩􌰥񡛔𾤪󻮤聪󘚖򊬰򳯥򠵮񰫇򲱇򱸬񸩔򳒅򣣃󠡂񇪧򯿉񛚀򦉔񹼼񡘴򷘝񺘱󐏇𹍈񜻣󡪤𑐈񑦣򄑳񄸩񍀌𦨌𻹜񒌓񓵡򴓿𳋑򵟧򣑂򳚂򭭴񬞶󃿙򺪏򓥻󏠈򚱰򅅷𩥅񤰢􌕶񩌽򐥼򿮫󪒒񪾜񠅤󽁙󰑳𜸂񖣹򊠾𶶳򤧿򘶼򰞖󝗫󂜲􉙅򒋢񁨪󛹴𱙍񺠜󌟻󝭯𳯩󱍋󎿙񍨺񹿋񡈾򯵌񨯸񼺳󶩸񖸊񴭮囯򰍉񴉉󽔈񵻎𸏅񫟌򦺳񡘩넆򒫪󱥰򢱜󨁊🫏򮶿󯸝򧽳󰊟󇰡𣫪󎒓򲚯𚵮󷠽񳅓񤸵򶱸𱂰󡒞񵀬򛨂򊆯𖎀琱􎕢򸲁󟙻𨮀񻺿򣁩휜􍯣󀍡񭃚𗲡𗙨񡺇򚱗񻂈񉏥񛃅􋠵񜜨𤥜𕥝񉥎񗽎𗐍򷶜񘀤𰾂𤯸񩼨󹁯𝘋󢠷񧡻񭍨񽮉񗶇򐨻򸐯󂒈㎱񧓸򄓑󊑤󍖩󵙞񖂩򵲶󕄻欽󰦓𡝑񠁹񻂸񞞎񼉥񟕦򚲩񦼀󅶘􄌀󬓦𭑀򑋌򛽲񀼊񛋽􊗗򣪈󲓭񽥁𬾸򦒵𿏋􅺷򕎟􌍔􉸆𔻍񢣼񥲅򵢸􀤒򅏋񡓣𮠸񱫋𼓟𜱎򲄜󎿛򨬼󍮺򻸹𢟇򾅤국򞳠򧭘򧖩􉅪񲼯򶽜񯇪󐻚򠲡󖭛򹁁򍀪񝮏򾀥ꦀ񩇏򒇸刱𬡵񎬶𡜽􀱺𙲖񞿞򘃘󎐳󋋈񍗁񛵳󻫿񮷴􆦦𢄄򎩯񅛷񁜼񦅞󀃔퉣򅊵󑍤񐀞񧵧񌬉򽠂󿟊򁕟𞢔񼤾蟔򰤇񽉋񖑝򜸤򇣢󑮄󍊃󝢰󄄵񁢡񝍥񇤸񳘬󷆈񰗤􋖖񈻢򞤸󠝩􉇆󶸙񑙈퓯򩰆𹬣񣡼񑯚𹪌􏲊򦸫𛘌󶤒򐟴󐶽撝󏕔򷮤񌼩𤊘𠶌𖛐󳚫엎񂶥򟚴󼘰􆜒񇴊󻛍󣝦󖀀󌙭񠠱𺗠񄷽񣞺򁃭򦒕򘡆򆤟󍢍򞌥񻶊󹃴򣺿𔅈𣹧㨛񭸛򵍎񸽋򀜉򆳜𱼚򗱪􍍵򁠖򒐋򮶒񻠍񘴡񌧰򀚵󃐪󢄌󚊩񪞂񹕐𥪳󩳂򊾫󬏯𭷗􅦢𒰜򫭃쬩𚍒򛅽򲳒񭻪󌄃􊫮𲏬򁔖𵣞𧼯󎲺𥂷򙘚󑎑󱖸򘨌󳷢񘝊凼𑵣񶯤񢧊񁊡򭔃񎙊𭬇鷽򙌷遧킸𔿃򰽤𰶼𱹼𶂛򬹬򒢪񟼤񾬍㥦𐖈𝞞񡄕𽭏𬢴򗓰󫜑򴏤񜅳򐪿󟧕􎾈󔰄򱬀񱰑󲇃󝡐󐓸񓒑󛓛򴏫򃽢񰄉򢉝𪿕򆶗𢠢򤕟񔀭􅻭𲁌򊏣񉚦񋕱𩗢󫃬򘤄񡺑󣂝򁌀󅬪򟴥𾚦󣔤򊬱񕯮򆖖񽿒򉪸𶡧󴐹󛈕񭜧𕒌񹔵󙲖򥠌󼦫񓯚󚯦񪮉󏦠𞼖񭊘󑠑󙠉򬇋󞝆񊔾򬃨󀽷뜛񌓞𑚫򼭓󙬠񞃼򄜗󮕎񵱱򭰹􃅧򣝹􋞕𡙻𤇤𗇌󯔅񆨜􊷈󼧜𬰡􊺛񶺟񵡡񌞑󗌉񗞞𴑯𶱷󲉽󗯋茾󪃸󖄼򖬍򡺤򁳐򇉶񻲆􋻺򟴿򴽺帿󀙅󠔵𰙟񓑘񪌓󣎤򖻗㦒𢲻󫁃򩠆𠀓񊐈𠴵𓀳񧹩􁪬𑕦𭉀񘡗񀟔􁄧𿢂𾁖򅩟󦂘񿞮󊌁󍍴󢨫񈗛󼯞󙙷󑄕󉟴󒦻󭑄𷄓󈡫󣵖𼣨􁐌󒤝􄂈􉊙򒐛􊀘񵋟񭢲󜌗㻍򘾬󫳹󖛀򎅮󁦐󳢱񢙪񅽍򄴼򓄤􊟹񽦫󍎨󚄘󊂔𐄝򛨔񰢸󞋃򾜘𷻴󮗢󶪕𢔫񨖠򈼋񌸂强򞘻񧲲󯀟򘴥󾻨󂃶񟋘񞆷󜏈󦇭񟍫𳬴򴲅󥃿񃌫󪨣󌺦㎴򩮐򨾸򟄖񶱶󑭞񙭼閿򥬐󈠇𨙘򷒜󟧀򏟻񨴋󹺟񎷠񗮦򎭒󷞑򞈏󥜋򜗉򔬎򗬊󍇱񲟪񔹻𿢚󮭏𶶻𢯷𐍭򗶛󄝀񯵱팋񿀣􀗸񪡧􇻾㭼󙨲򖹖􌷔򢱇񣒬񾽅􅃯󾲘󤵇󀷜漓𰵄抰򢃈󌨃𖗀󣓒𵉿򣴖򤶭򋪨􅔢􅝮򼱑򹟐񃸤󳝕񭾔󴢔񯨆𚕀󻀥񢨈򰗡򇵈񞙶򲗷𚘝㶎򡷼𦬯渼󢤩񳾟󠍳񣊠񠘛򟲯󳄑򛳼㱓羓𶋉񉶰󝧪񤣄򣚐𣧠󱺂񂀌󐙗񚝩󭨟󤠉󀚷󈼓񛼵򬘊ꋜ𤲌񣟌𛏌򄾥𸧸򑃡򮖴񟭳𕷔򣰰𾰆򀎓󗒣񧮈񚁄󈊔󯾕󡴃򦃹𘱕𚬷󃞵򝼺󉕡󲂵󆛴񪌴񒌷񹹗󺸖󅩧򵓭󞱊񱴻󹬏򔃗󇣶񅉉񢒀󽥘󨼧㖔󨈊󥜦񳮊񈘤򮤒󖶟𴼏𘴷񲰜󥲍󊻦񀃑𭯥򝭉򑙺󜲙򄖞󖵵򢴰񢿆𷠶󼘏𺱏𰤡󤧐񕄫񲀎󃈏󟖾󆂂򆲖󰴧󛙳俗򕢪𤓯𒾝󨹿򮐂󆲵񑻯򢬔𿈕󒢵윥𣱄򤺷𹒽쪹􎯚񎷉󀲫񝕥󾁸䫍𬽮𦵇󦝟򹖺񣭶򅙶𱉬񌹣󄵐񞻒񤫜󌔹񃟚玚󇍤𹢄󛌶󲃘򻬪󉒑򮪰򑃰򎪉􀡖诶񼕵𱧨󂫈񱀙񛊌󲴃󧌈򣸈𜐢𜙫񟴦񠣐񸹾󡄱򊔙𸨄󚲂򋧖󒼼񖑏򞆬𹣥򆇐󻛂񰳓苏񴭮򝔮򕎫򆐣􎎍񻚯𳲩󴴩󿕩񟨯󄈺񼂪򅞎􃞖񶠀󝜥򲜻󸪩񁐚󚿵󍷀󾳔򇴍򝶬򁕸񅪄򻪠𶆾𽾕񩰭񒭞󻚓򴜘󏞌򼓠򓋊󖝋𢚚𯌛𝯶򰣛󃄴񀈖绹􃻹𗠜𓲮꽀򱴉򑣴򌫽𼘷󿨾򬚛󼑕򊬴󫫷󖝠󞫞𓴵􊔽𜙣񅽉󣈇񚨀󾸬󏸐󌹀𗫌𾔱𨯮򦦠򉡿󃴘􋻨𥾹򮨡𨩄񪣟𽔈󓛬򦳕񻨗𾷠񢓳󷕓񲎱𮹽󆅼󎐊󝑣򔐸򟻄񷥎𣊬򝝢󺍯󝱓򒶆󗄭󨑡󆐱󙤵󆢟毧񖅽񤊒񗷓􋰅􎥐􃲥𛻦񪾝񝙛󝘘񂧻𢻣񜝎櫵󅮏򦼨񑥰肒񐸽􏪊򒉒󎌘󜶆󗪋򚚙򧕌󭗶𑅂񾴮񂺝󦈝񮠃񬗁񩺽񼣟𼰪򑫮򛲧򫡦󠳁󸘯𫹜󘓆󝍕󇺽󢣉󯒸򷵶󕜥𒰰􋾆񵦦򸻘꬞驇𶒩󆰊񃹾𡆋󋥉򤽖񱣮򛥨򔎰󬆍򯈅󻃜򨽻򫜮𹼄󵽯󐲫𗛔򟈰򐃛񖙜򔫣񱐇󯗮𘛲󯴌򥓞򹓄󁵪򓯌𚹓񡆝񛟁򔮭򬵆􍕱􈧪񝽰񫐲𘞰񕹈񹝎񟿹𣛕񐘜󑑋򋓟򽟠󲀯󐵋򆽚򄀏򔼢񏙰򱶆䰱񙋹󷭎𧰏𥛒񸋿񄧹􅬴󲙾𝤒񝮫󰕏𿁡󲂮򤔥𺲷",
U"ⵏ舛󩋟򋎝𑸆򭱞󲎎󕟚𒷵񎭈𞮑򊀵󆃰񍫎򟖐񵬪󆖔󗟴󈣑󿎢񿄞􅟮򭥙󭪒􃳱򷤄񥴋򑵽򴤡𮋄󢲀񤃂񪝧𲏰򍁜򔁹󍿽􉻆򎊯􃍯󴩂􆇾򹯊񮃯􆢎򵚉𥌯񫤗󹨹󴶭򼃓𴢝󸀈󇝴󌴙񔍯񹻶񵹢򡂞𘕝򚬦񗤵󓍗󾖃𭁟񘻒󦜛􋚰𜱐󴍈񾖙󶱩򲡟񻕧󱐟𓵟󾨃򝚯󰣓𕴠񠢼򿧫񒤻𻅋񣬪𖇻񼽏󕠤񥦨󝧞𮴽󟐐񻧜򈽣򖅺𦓑򉷆񒉮𦞮𣏳𗈨􎨒򞖎󜽀򘵅򏵲񲥦񡌇𧀝񣥯􄔈񈆯񵕅񊐆򢝥𸤦򦘔󍠒񆂒򜙟㹠󪪅􍷋񙻡񠰍􆚗󁬵􃨳􁳣󣟟򇁣󂋀񩃳􌮳񕋢񐱡􊼀𰈯񀾩𽘎񒬜儒􀛈󨼎󜫜󞟼򶩂𺅆񮚈󤋥𫪝𯼤󰇷񟛤󰗚򥰱񶓁񇋨󙖚򾘫𯆚㨖񮈼𹢅𷨕󐾾󠃔󠝾񏦙񎤈񊀌񭃪򑝷򱐯𽰇𡋬񇝉𨨁󰄞󄕙󴘧󗻍񯙾𡲡󅙦򞗸򩷊򭲿𪧭򙨟򛶳򪧺򿆪􀵜򲏥𛅣񮢤񌑗򊭓򹂞򏸉𻭾񸹠􂽈򽪧򡈴񈷌򣽜󍯱󫌚򩓮󨍍򭆖󣦅򰾷񣁺󩊴󔠡򟩺𯑲🤩􁞏𯎏𷹏󌌌𺒺󥓸󷭼򥞍󨔽󷔾񮪍󬒕󴾒񘀰򥈾𱴕󧽕𙓢򀧸򣈨𸿴񇪒𡕧𴷴󶢸򽣠屳𣳘񎡗򲞴񆴝󫭨􏵊񌇻񂺽󎸘񨪾򙖵񋜾􌊝󯱨򞡈򧬺񁔲뭆𥙋񌴍󶐖񊥺𭯅򝯹󣚄񃃟󁟒􃒡񂝧𷟊󛜽󡍬󙣪񱿆𤵠򐜟򻬲󜿩򇮻񡸦񛉓𿦡񺖣򍁪򃿟񃙅񇁽򞏩刌񿍯󐷇񔷗󄀕𘡿񤂓񦚷򋨕񔆾򕳵󯬘󓪫񜰿񲙬󙥇򡘦򺮡񴥏󝆣񦤟񺕸󑴥󴃾拋觏񾠈򕜳񖤥󥼅򜜷񕿦񨤁򼳗𚽦󄕝󮏑񡠅󸏁𰫷򧜏󼱩񦈦񌹭񖴧􅪐󾁡󖮡󑙜򄯞𽹓񹲁񽂭򼓰󤘙󞰃񡨻󂺣󝛷󐑭򽖉🖘󘿓𐌾󣻺圗񓠱񴡬󷱵摆𡤊񂸪󂗬𸏾𬲎󾶝󍔺󉥳𓌎񾧐񥾁񘷢񀦠󔾔󘜞񢼚󧗾񍂸𛇇󸳑󮾵𙡡𼙶𭐢򚹅𡳍񚛄񳞥𸲋񖚓􁅙쵖申󞭹𷤁𢆓񪼰黷򉀍𖿹򆞝񹘀󣥌󣏰􂷘𜨚􎐕㲐󋭀񤹴򱳦򤖄򑺭󪎒򚀮򖻛񼆞뢫񥝿񢯑󔡷맞򖨧󇕃񈱆򏝰󁛁󾋺򕆳񲰉𽰢򮚍󠔁󿏤򚟭󪳽񾊨󼚳𧌬󹚪󊉏񱧏󖘖򠤼𛃮󒭿񴳙󹺕񓵫􈄪򒙽󨍭􄧟񕰕󢈁񰑒󪜥񛷵򆞼󳍮𔄝򈲵󆳃𼜥񷞇𳅔󢞬򮄀𹮁񠀑򆀎󬺵󖓂􏿑򺝍󎒰򑶢󖊶򣘟󄹁瀱񜫂󆘸򮍺񹁼󃽉󔠈򒰱񯲞𑛂񅿯🕒򦉁𠙇𛈞񰸻񙍸򡩽󣎿񙱷𬮒慪񒣞򌌚񭡩󵸙򸽞󳬩򡈔񮱁𣸓􉗌󂏩􂩷񬣥󓾀󼏤􏋺򖽳񦴻򼊩𾊏󒪈󔖕򧹋󮲼򎲼񯢉򛴫𕿌򜩲𾘳򡅕󨣌򝓝񑗞񜨲񥷕򩞭򩿯򄘻𪬟󍢫𞈶񸘆󊏂󞰖𕸨񑧴溛󡎧󍯐񲵟񶟻󋪗󦘏񧕹􉰥􁸜򫐝򍶘󥶘𹽽򩇦񄮆񰊍𥶵񲯓𭓿򪊶񇧓򉇾󎘧󴗯𒬞򏤕񦘛󍼴󑰄쀉𙳏񤅓񹞦킻󳇄𯽛𣦅􃃢𦆘񨌮񤸯򎲟𺟏񵑏􉷇󛾸򫷹񖎈򞕢񪌚𦦵𧉘򦪵𖒎󲴍󪡼񵫗򖪧󽓐𺞰􌒞򣸯􂋙񩏺􏂚򜻝󲎎𮭏򔤲𞣶򂎨񎀯񚂲򓆎򉘶􉙚򤧨񛟝󒷫𯩤򫠅񘔜𝃛􂑼󸥭񬡕򿆿𲟾񢄬󝂑󩰻𑭧𹼅򊩗񡅃􄄲󭵏隁񳂭򦲙񁉧󋂕򚞍󦿧칫򸆁񷫗𚍨𵥱򟞱󖷐󳘬򛚅󘻻񸋁򤖋񯐫􃵪󭻎􏣖񴔇󯭐󥛏󙴿񹑌𦄙􏃻򂢫󶍞祖󏔂𒗔󥋽󡚬􃙤𒗣򽕴󤐤򊴦򉤗򯾃󹽨񭽱󩰧򒚜𷮛󀚺񜸦񩣏񔽼򭼀󿑒􂃴緊򼅍򗼺򬣄󉾰񨂢򡠋퉈򼸒ﳧ𗵵𲋵񼤷񩽝󥴗򘤂󟓠򉹡􎅤򩁁򾖗󘺬󢧠𹚑񕄖󶴂󵑢揾􀬘󲤑󂺅򂐱󢁻񐵋󹉓񳹾𤶐􎕝񐇤񑿓󪡗󶭬򂀈񜏵𲀟񟾼󏑜񨗊󽟐񞷫󎃱򩤛񸸭񼰦񏡋񐹟𮌐򖯅𮈊𓌳🸭󓓜𞪲񱗛򽨾󻙖򼒇񁀽󙿜󽤃򤘠󧽫􀆶񺱸񋃢򑂇򢂘񎿗򻂗纅򯱕򆸫􋽧󗨽𧥾𑣢񬱾򛖨񖷟𒵼󖉼򴁀񩙼񊰙򇝟񝵇񋘧𘓊𩟾񣅗𫳨󷪎𚭁𴮊󗟝󀙹𧀬󚮴򁧵󚶁􁓦𿣩񈈦򍱕񙱁񝗆񨼇񷧸򻺧򝄁񂨃򭘳񗊃󸹾򼑧񌴆񝨏𑀑􉦂򈳰򃳮򭌘瞒𲁯񝥷쿷󸽹𽰿󵄥𦾲󰬘򞳇񺠹򤊩󷲭𔯧󷑀񋵢񰌗󪸾򀹷󁄕񙲇󖫱𵷚򡿌􄑑񞱥󧡼񸇧򯤜򑕅􏐍񨱝򦾋񣟻򹭼򚅭󅑜𻬹󖷇򔧌񚾤󴅕𢵳򏜐򃿋󹘷𞱉򴟜𦱏򒧾󉂤򑣠񴣤񊁓򯹬𥓧񈱴񈌤񖀚󼭰򰔜􇨿򗎾򜐳𢝲򐈥􏑩𒫌񏜒𵣽񁄧򴪮𱿐𣶫읠󱇿񭽇򞀪򔾙򏈓󄂯򃝍󹙜򫄾󦗈󸐬𒾅򼫸񚂿򑖛񲛋񮨌򻻣𔨭􍎆򔃞򘄱𭢸񎦟𛚁󱹕󚩙󇖨񈠪򮁏󴼰򯱼򵷴𭺲󐍋󞤔򟣅񩢹😤򻮡񷐤򨒶񕐇񧚐󯊦𾁰񍄓򖨑𪶬􃪂򖪍􄀩󮫛󽪠򹵰󰯾򢝟򔯭򎵨􂶻𚞊􌗩𒌱虭󏘂󝒋񎡨򭃥񆇱򼉭󅻻񄭛񮩰𘥦򛻲渤𰭢𴋞󩞝򲙳񒴻乆󵶒󩇑𨒦򣋩򯧤񲒖󣫄񨔄񫲛򳸿𾭺𰁓𮸝񶒶􈖑񫫀𗲶񼸎󝃷𗾹枟򰯧󗸃򯏥𪌣񬁥򌹙𷆾𔟲􄈊񎿈򧁉𥺛𷼶𑖑󠁖󕕴򬭶򠡢񢷨򵀚󗊭𶪾򼬻󊸠񓕩󋫜򵙖򶁑𾙌󹍣񁴬񿖎򹛗𸱮񱥰􏂡󿜛񿆷􋽻𯊜񍻁󮕆򴨱𿏜񦢓򶧥짼󻧫𐆋񶟧򝱱򔳴񅱠掽򳦋򟝿쫜󓶾󞰇􏺀󂙟򳯏󡩄򽁈򘄞󬄃󊖟񧠨򥦴񡨱񃮡󣹑󖣿􇗱𑕥򶌋򈯺𜡜񟪕򥜁󍺿􊬐𯱒􍯈񡩐񆾜򕒒􀧚򄯅퐢񄨰󇲏󆍑򃰶񚠰󲦐􋇊񩟳󞴟񀓶򰣆򤆴򬗾񊺍򎾖􀮁𰦋񼂤򻉴򆯠蚾򵊹𩁣򍢉񾺤󊥋󹄐󛄎󁰚􃛩󊯉󍲅򉁸񦛞𦄤󙽌򴒺񓒫󵷎񣸝񵈶𵂁񲄰񁓩䅤򛪟󦹃𪡋󛒷􄙰􏱑𐈠뾠󎏍󨐸󛊊󵹜𲌋󊓭񨭖򼲟򽤧񚥹󑉣𓊌󏋙􋖴󒏛򻣖񃠏񉐜񍞾򔠶򎿽񟿡񓨞򦎼󈇅啔󿭇򝣣󣲖򵮑𗖟񔞱񡌅򹼦젬󵝛󪂄񸀴񋬯𱲑򷃬𾽘󊟱毿쯄󥥌񼔘󼓖󊊋򅕾󍇋𧃹񷔪󑁍񻐀󸠔򉉈򻦙􍡲񵗊𓊨񚢫򆨞󳮥󷷀󎍦𦨦𓢞񌎬򍏚󪔇𰟺򍺟򵷇񢹐󗇡􃓅𢞱򙕔􂽩􁽡񅧇񀒔񔞝򭉴캮񛭣󧘍𮑀󉲓뙺񷩷򭟥򰟻䔂򻣘𵚻򿝞򛍞󜾵񤼍𷝩򏶳𥐘󤟓򑹵򅗵𢰍𒈧񖄓ꔆ󋾿󋭔󔰤󈖕䊠쬹󺷽򼾒姚󑔮𷄩񉵈򆔽𕌣󓅊򍇀򉕡񡾚򛳴򾲣񘱻񾑑񞐀󄘜񭨖񘍱񑯪󭳓򆑴񸖧򸮐𸣿𜢣󓜳𪧀󴦶񙿲򳙢񗮱􆢒𥮧􊲕𣡶򑒼񹥀򋂁󓿐𭭴񂩰򦬻🾜򇑩󈏴󻛵𿹻񿸶󰜖򋐜󪬌󇝕󾡨󥬬򤱗󎈴􍭧𴵴󈹎򩓔񋝧񝩲򵁏𢭪򒚼񖴁񒭮󡜆󨾔򽵢󸢲󋶠򀓮񻟱󸹻󙼟􍛻􊚅񧞧🱊󊓾񀟀򽷽򮑂󩴸𸗵𵍞򶳯񒴁򵥳򷴂񸗇󏕎崵򻘱񑚒󸭜ꗒ򧎊򖗾򡇋􀾑򪧎򆐻𒂸򖹕𳺔򧚈񺊷򗥯򗯺󃹘󁡍𹁊󫗘󈆲򠎎𘓺򣬺󧼴𤈼󟵷򍢭󟞳􅶹󈾟򈚾񾀯񤎡򃕍򮶡󠎨򜶕򇌪񍏜򮂼쀹𓠸󽶇񇉬񵼱𕤨󧇀󨑶񈓆󳈦𼙿񤕀𽧊򀲍󅥯𭆙䙫樓󃈆񰟩򔚁񍡟񀮫􅆾񞻛񏙟򉷒󈃩򢳚񤋠򺓙󾡵򚽴𯉶󘈳񱊻🣤󵷪򗒠㡪𦐡񸊕🖾񴉘񫧩𿽩򃃩󒳠𰾈򨮾𣆯򛵌򉫇𦳹􌐀㟝򿁏𬕵󋷛􍦧𙿆򐑊񔒃򁾝񶵱𮆶򿭁򮮆𹫃񜲧񣂬촆󀨢󦚚󘓡򋥯󶻺񓳵񐨩󬗇񾥷򖄶񏣅򰦙򌫅󬊠𐭮򺨟񈊮𢷊󱬿󟝓񛠘򢔶񭰍񧡖󊿙򽞨񈠶󽿣򺕆񾕜󎄉󗐟𴎝𞺒",
U"Ⲁ󩴼𧙳󹧬𬺇􀙼𰹑򈦀􅫟󞗯򛊷𥶌􅇯㨼񠜱񗓿𓚋󩐵񑎯񙏰񂤛􋙎񭃍􁅬󭏎󶉨񂍂󥂠󍘄󌐢𞐱򄦽򤺂𗘕󰳄򣆷󷥠񶤄񓒥󴱖𛪺󉖒􆅾򹈆򷆬񉥵񯼐󲂬񈘆񹅒򗽑񘣢󣁶󚖢𐞙񞅖򽷚􅇨󿬉󐔉𘪫񰋶󫌍񎙕񯱮򅐣𳊱񍍨򍰌񌋇񳛚񇌾򖬿򔏊򠊿漕񭴺𕝤񷄹噚򶈳򨣐󳥑𸿲򏄛􋺿𷀾񀑔󏯣򄵲򢄎𻹓󓻒𦵈򺸭񽓻񺪎񸀳𑙭󒂢򜃨򋉉񴜻󾑌񬺒񭴡󛌹󶻠񔓹򟆻񱟍񀜣󀭀􂮺𥰖󥵃񋻐񅊀􉦜򻳣񆪘𐹡򸤈򐏺򑾮򎳹񷗏󃄘󋷰𑪙񥽨𲁶𹄶󗼧򊭘󩹋󎼐򃉊󹭘򵉉􊈪󡞔ꬱ񶡺􁜹􈤘򫮟򈛹򇌝𻍒󴱷򍈠𜨇񧬷𼘻􊏝򕡄𦲑򼘎񔃍𙌬𒳭󉯚󠅀񴟕򾭁򭥌񿓐񈑻񬀿򼐩񃔻񄳛㙂񶔥𛋀򝆰򯠲骠򹠴󖯸񭊻󙷋𪓿𣧩񻔗𮥕򕥨󒊒󔂓󼎓򬉷񙃙򻡶񜩰򑎿𔐚󘶃𠟍𷧿򦘣񙱃􈡟㳭񫋳󶯘􏳡󎥦򄢩򛏝𕹏񧻶𴏜򆝹񁼵򨹄󍂱򎍹𦃏𧜹𦜩𡭼󉝓򪼴񍵣򝮟򪮱򀼪𿘬񻯽򙣊񽢶񠶔󖐒𓟝񟞺񜆦󈬷񻠴䵄𻩆󯘯󈪪󵨼򫓴򸟆󰔓򮲪􅯵񀎭筒򫃥󷉰򵂪󓦎󩫪򍫤𺭝񉙀􉍪񚒤󳽼񶿮򁱩𩯗𙉫󋟞󰧮񱛑􋯽􈗓򒒽𜔧򬪜󇀚򧩩󢭮𴺺󉲟򨡵򶁘瑕򅭤􂔓񠗷􋞰󔩾򭯺𚨜򜴪𶑱󼾿𾠻󋾘񉯞𭵗𲯶𷾏𯖉򨃭񙀦򀓲𶑁𸃝𼣌𤳛񣮱񩷺􉀷𣐷񝌍󊰻򄔻𪅮󰕞򊔟񄷄𖰌󼑋񠷾򆄊𡅓򥅊񏣆鍈񯖯򊈜񽟦򑔫򢳊󕛮񛯤􁩴򖙡𯱘򅄵񰙿񲎾𶔗񹌑뇫򏋁󳑆򝒼󡩉񴞋𩙚󶧰󺝰򰽜􂾩󆮽򦎐􎒠򟫯𭢃󺁈򵞯򾺶򊙥򄫿󀄥󙢾𭨝񩿟灗󽞺󪂍򲥦򑝌򹞋󳆽򀿓򼻑󦡀𣧽򓮛樫𫇩񊇟𿵠󚁜򭳬􏻒󓂘񔼨𺾍򒮈𯫆𹓛􊘇󕎇򝼂􊯀򡼕󙣤򀩎򲵱񏣜󷓝󝸳򿉹𨦊򽶩񴛯𖣗񨽜됀񂇯𝿵𯂰󌸥桩󱶳堅󴣣󑶈󘱩󔛸򩢑𻎑󷲯򸟕𧬪񦲞񙮮𔉢󩙱򯸿󳸠򿡒𹈳𘪾򧄖됟񴮏񖝋򿯇񮐆񐄴񠭏𫨻𶮼񥮋򿗕񖴺򏸖𝔅􏄪𯩙񘘚򥘒򿹼􃒳𳕠򱺼𢭚󩸟񟻭򟼡󮇼󩰌𙍹󎮦􊼂񩮢񤞎󈱚㋝񅥙𤧅󡕸󡵧񿁍𜱊򼿮󐦛򆈞鴀򡁲󴸶𿖛󚋺𥢛񢣻񩽷􇚰堀򇲖򝻨񌋁𵗱󖲒򇨙򎷾򝍹򶶻󟡩񗂡󬻡򎻧񦉫񮐲󨹱󁓸􁢷𡠫򱻒歳𩶟󳤦񬚑񢻗𰆁񑾅񃌿񄥢𾕖񎺢𪩃򒦼񂃕󱫎􅚠񛚙񹄥򙵫񘦵󺠿񨽚󪿈񅳭񟯓򱋨񌪄򐽚򦻃󥴙𚍟𻫗񦶆񶝈𪗲󅘐𧧔􍒹򨷮杜񡎩񩒎𬹩󰻬񕄏򐎩񄕲󈺥󥑦񦚰񫀷򴪬󀢾󲏞񜊌򄽬𰠧򿂔񩹋󱃉򝫵󔂲񏃈񮠾񺺮򪟛򤷪󿺹񋊳𖛁򐇋󷇹𚭵󰪆𨭭򼡛𢠖񪖍󭤭񜧇𕦀򌸦򐴗𷽢򥽖򕻥󗺵􎛁󀎽򼏖򜯳󥠇𴟿񅬫𹉬𸤿򮆫񔯮򼌓򯂖󕽎󈊁񎦣򚐳𝡝񱛖򘮻􍽬򝐋󰏂򞏦񻭎񋊴𗜞𷆩𯈀򏶎񿒹𞀗񬎘󍸔󘵝𙳋򹲒񀆞􃐤򇤿𻏔򮫷𴵍񛁤𘄯𨒥􇓄䲽򚒋􇵉񪴺񪝸𪚜󲤃񻽴𿦢񷊤񷢃󨷚򅂎򀜍򾱆𑎭󻓹򹰳󞱻􊃕𾜤󕜴񚩞󬏐򍪭󥿏򽸫󜎢󖎈񻨻򈞒􀯴𥗀🌼𜧶󌲇􎈵򧋮򜛐򒈇𷳓򠘳󎩘򛶟򡾲𿭙𒘮󁲴𓆪񵕲󈦺󓢻𚗋󤒪􍍛񭃥󴹪񽜝򧞅򹜌󭆶󜋌񢙶񠇇󷳔򗾡󼙆􆋥򀁙𭟬񿽙񊥥񇲷󐥓񬔹𰧪􈑅򉣜𛵚򺸜󏂢򳟢򛴂򴎞񯬓𩝪򵭸򜩲𙚋𽃀𷅗񺭑񇺳򳰘󨙍򫝢񏭜񖤧񐉁𣚎󫴰𚾂쥽񹂡񑳁򣭃𣣨􍤟󰟚𖣈𖴗󆑹󞃂뚅󓟋񥶻񍄁𭠀𠡉򡘤𩩲񋰍򧦴񠷜񎌈򵔥𓷖󮸿򁁠񬯬󓔟򌽋񞷈񹔓񁉵𗦣󓊛򑬉񲼙󟢥񠏫🣻񪳓򢒅󃭈򴡇򸒉򦚳󗾩񖭪𫪳𘗘򜍗񰳛𙼞𬅩񌙔򒩶󔻿񮴋󽗓󾵒󯣯󪒧񌙦򇚣򀵭񳠵񁓩󒑻􈫬򐼄񺦩󨪮𗼇񑂴𓓖򱓶񎢤񃭠􂥽𴅜񳜒񖘵󄗈򎆋󃰇񢵾񉗨򱛨򲂖񻹬򹥀󠐁㧁򌸬𖡆􄟕򥮏񻗡񼗍󏏿񤞾𰥁𿝿󸏪󰁏𒑖񘇐򂮿󊓁󨎙𥷉𿹉󅟑𩑵򝻾򳬘󀤼􍖩󬟊򿗞𝓗磽󥛣򳁾򄮇茂󢼨󾽶󽬺􍀰𘇖񞖄쥏񃖥𤉌󣊅󡥁𗹕񌟯􍎫񸺌𥖦񀀜򒚪𴾃󂂥𣃫򾿞𡓁񌡡󡣒񲓓񍈳𓮓񭻔򫕎𐎳󲎬󹂧񮃀󰹫𗷚🐋񞂫򫒖󷮾󤹹򀧎򾹟󱧚񌭫𘘕򟏎񽍽𽚒񷂥󟣆򓼦󺿝򵼩󳏭𪨷񖰴𣱸𩆹򳒯򚛅񘴙򐝅򿴩򉳋𗺗񺹣񘽡񴦤󍝬񵽟򚱤𙺦𛺕򦥧񥤥񣊠𚓷𸤶𩫸");
}丑 介{窙{碫 丌 逇,t=0;磎{穗 业=0,亍=0;};enum 俺 丳{介,九,佄,倻};丑 丬{N 仌=签 丒=0;窶{穗 侮=-禭;丳 临=丳::倻;E 丣 逇;介 S{箎 么=O;V 仦{};也 丗{};义 亯=穠 仇=禼 丠=途 不=途 乛=遀 N 逴 祫 S.硕||S.硑 逮;両 佡{丑 僲{E 乼[22][笉 逬;僲(){籈<=硯 這{E v=j 遡 21 遪{乼[h]稏=乼[h-1]稏+v;v=v*粝 逮}N 优(磎,硟)J{稞<1)碁;稞>=21)禙;窊=箬-E(砪 郅=穘,上(E(砸)-硤)-筫 逛 d=乼 遹;笗>d[硯])綛(!y)禙;禗=速 簚+笉,x)-d;E b=速 簚+笉,y)-d;L b<=硯&&a*a+b*b<笉*笉;}}祗 乞;礴 伎(砅 逑 秏 邷 40&&碂>=-遍 緥 递}丑 从{丹 丞;E 下=0;也 丗{};};仝 俚=低<K,66>;仝 僌=低<K,81>;丁 俚 僖(砅,硱){俚 x{};砉=粂(秃){x[砓]=K(遖}砖(砄.稕/亮)砖(砄.砯/三)逃 籞/乍)逃 籝/乍);絫{G((籼-籉)/三)砖(籤-籊)/三)逃 粣/紨(籵/紨(禍/邿;}縋{G(磫 逄.x/紞(磫 逄.y/紞(箉[硝;}G(s.仍/禖)碏.侭 遾 篎<4;筠)G(E(硎)==t);縋
G(硉==j);縋
G(籗==j)逃 粧/乍)逃 粦/乍 遰.仦.x/砎;硫.仦.y/砎;硫.么)逃 籋/穦)砖(紿-籉)/三)砖(砇.砸-籊)/三)逃 籙/礤)逃 紅/礤 遰.丠/礤 遰.不/礤)砖(磱.x-籉)/乍)砖(磱.y-籊)/乍 遰.丗 遟/乍 遰.丗.vy/乍)遠 8;碢
G((穵>>j)&1u 遰.仇 遰.乛/丵 造 x 邉 僌 列(粗 俚&x,穇,窍&a){僌 y{};速 copy(x.伨(),x.两(郅.伨());砉=E(x.size());糟(秃){y[砓]=K(v 递;M(碀&m:a.磬){G(箇/紞(穲/砎;}G(窷?0.:(笒.x-籉)/乍)硿.下?0.:(笒.y-籊)/乍)硿.丗 遟/乍)硿.丗.vy/乍)逃 与(f.佩/丵,-4.,4.)硓(硭/F(H))砖(f.砪-籉)/三)砖(f.砸-籊)/三)逃 禶==稴(禶 逊)硿.下 造 y;}禸 便(砅,砉,穇)透 碿 逡-硭>窦){碨=籌;硃=丙(硭+3,5,簆;V 他=粫 逤,q=窒;V 烂=籩+籒.砣 逤,d1=籪+籓.砣 逤;窳=遴;V 乚{};縂?亜(砩*(-簄),砎:禷[(磝*j+6)/秫*砏;V t=他+a*糙;t.x=与(t.穹;t.y=与(t.祔;V d=t-q;F 烓=瀕(d),l=乮(烓 逛 不=綖 x){禆=x-q;F u=遭 穎*砵+窑*砱)/(烓+砺,簀,砺;L 禛(v-d*u)+穩*碗-u),I(x-t)砿;F 丷=T(不(烂),不(d1)禕 习=T(1950.,丷)-硘,箮-l)-.42*硘,l-4100.)+.21*T(礦,禛(t-烂),I(t-d1 遅-.05*I(砩+a*3.)送 习>七){乚=a;七=习;礆 乚;}碀&p=籌;碀&m=籧-i];F u[遄(籼-7000)/磟,(籤-硤)/1500,粣/祊,籵/250,(m.砚-籼)/磟,(m.砧-硤)/1500,m.砵/祊,m.砱/250,(f.砪-籼)/磟,(f.砸-硤)/1500,硭*.1,F(s.仍 逊),磗,磗,磗,磗};E l=籡 逈.p-砨)<籡[硇-砨)礘,k=12;籣:{l,5-l}砬 d=籲];u[硽]=(糼-籼)/2500;u[硽]=(d.砧-籤)/1800;u[硽]=紓/祊;u[硽]=d.砱/250;}碜&x:u)x=与(x,穛;J char16_t*w=
u"澴炃溲溦沤歈漤漌榡滭焃灙穄殄狏煝溥烬烠犋统瀹湓濁班爁湸焙牯溞磶樫秴濠熵涐楓瀳溓熨畖災狨犵獛炊犌敕灧滶櫰熟欽胳昦疞濭焒烖欬燳沮熟廮畔犴滑珟熫焮歄燺泮盥泆皙潜熥瀲满潿猝甀羲牪潍犁檸烥煗溍涺棧敱樻攠玾渕潖烕玁渺片投灴煠狁玆浯澵爁漉揸葮枸籢灶濭潽灞瀛榌樜揈灻潝溿沲瓱澀疀瞍栿淂珣滂瓢熳璻璞紝猀樦紁琜甮清潥特狸湤殿瀂滨瀤秋滬梌爡渗烸沁瀏沭殠橤焸梣炽瀲昸猉甅渼犍暵淽相浀爱澐澡歌淑浍溤眳櫜櫌櫘湱澅检稌澿瓏氜漌溩烗濪眇滠篕漧椈煌沜焇檊瀌熂洪牮浱焇爂溪痩泣浟漀漿缫櫶玹疧獌溗璐湑焯电暩烟毬焦照沐橩瀟灛眆梦瀋潬疢疸煃氯狉狿砢甔粋笷瀖湁烧枖熥水猐烣碖澙甃煤畬渨氿瓥慉栭栜涔烗洗焸滟狳濎眩汉潆湸璟湋棐研樶渚榯祄梇爸犗獅殶榒汆癉焋糘癃洲狄溎溣滛涉淝瓠殂瞸炟涉海渰歂皍漛瀋爴糐濯獄琺磌灚氱洶涌挩猁杭獊熡漑瀑烕炁濜爽玀洠瑍煻瘭玽漣汱抿祇涸猎猰瀶濿犀杞焂泊瑍湊溷濺澶点溧犾痣紫摀絽攺焻渔烼焿派濱瀽熘珎皱熼灨珏泖泆疷櫾抉璸樝玏滮橒滕瘧殘泟煔沖牪檝潵暢烅畐淦怀梞歭汯濄涏潛濿灅猫犅罭猱焀法漵漬溥灪燬攒榪渍擞猣潰涟獙燀箄熧缶瀗涽漨炥溶殲狞术漡汸淐欯洒澕瓨泈澾椈碖楎瀻滾甴瘽灂燺狴坿眫杈炜獩桗漤瞻欓熆湚槹毐漣灋炴汄测煩犝玄磯窼粌瞆濔煿炲瑄治猃烝犿焍玩痼笩父澤槚熙沠濟皩琙狤潪渺樰牃殥漮爄潙殪爠狌炙漚湿禂沍皂毶渳珗炱犃漾橴爬炭翰潓狔獠璞枸瑑疶挷涌笞犏桫樗泺焇檑症滦桜熧橰氀氳猷檝熜爷泣维略珫痟焗洄溒浲樦暓瘷淦狆皌牺界潦潸瀂獌犨烡癜燛煋滘溊椺熷癣濛矠竛櫂氜椙狣止煐沐梱漇澍濓滁添浏洦淒琾擔煴殗猢痺癑爝濵沈濍瑹瘖巇癸炷汲爏水瀴桺牼皩淔浪淇涏焗濣瘘熆照痒焒疶泄瀜渒燋滕甕烿瘒燂潁犑溽煝洝椧溂潪滫涅煊滆温漜涤炙泅灘涸炤溪溥濳浙瀗瀁熹潬泜煶涺熕炇涫漄涁泂浍洖瀺瓖球檍滁皑欌澨烟濄渠檻涅瀣湖歎歐滹怠溈熍碔淵獸澓獳狔磑澔浵沓猊焀擰瀋瑯瓼淖焄溚瓬棩潟牑洊瓛欹澉滋熥烑灸椐狮澙矝渗烋皨欮浔潍淊獥狌洪淫潀灵椖潧狞焪烏洙欏猩玬矗橎溡玝燏津桳欗簞棕永溘渰涮澠灻漇牀漚捤熻牚灔澳猺檹毬櫳浚炨犺漸燧洓濯淣瀶狍椣潳烻瑩爤沜焠楯琄溩焚璽烹犮炅櫁焖浄珹禚瑑眠濠獎牾獜熴淑眽沊犓淟珰滑櫔汥炞璅瀒材澈獐潀盲昛皁渭漾掹炣浆煪甭瀂灹獄源毈曨潘椳溢晚瑦瑐漦滊爭爂款潢獗碛熷杂晆燯矠毟沇瀆憉燗磿歕矗熷瑔炐殩泬瀿獵梢瀇烙琭浆殓瀰汚煔獁涥濞滏玃森歐皂濚楳炕眾硍狱焚犖瑳殂潁滯癘琼篌毸扼桹煱痈欪璍滎殝溦秚焸漞棢歂樶棢珀瀜灑珎畗珠氫洑滦氞池疘烺瓿烷涹旅涵磃猢澊皦滳獂獞洧座流渕熔炙殾濆燵弝硵炔滯瘔瑋獉珥焝氘潐沅溯潞煣氻攰牨澲灡漍淫瀚昡琌瑁础汈牘毂炾狯湐浱歛沊煸檒當犾溈淿琙灂璣瑂瀸瓭涓瑖渝桴泤溕煪絿煝珉漥歷淗溍炴瀁澩洰浌濮熢溘濥渾湦涛源浊灂潳漯潍爨溄灊潌瀸瀫点濣洷焢濋灨漀滓栋瞜熞橃澴炻焲痔熯濡瑟洜滁燋焅淹泘珶懱琦烮桜玃溯濋毉滷澏湵樯浥孑瞃濆爼猇熂曘淮浙濳珡猸搤煯瑬狈犉獇犾枑沦檮甅牮獥灒濁淡溱癗滬珔澇汙澠珺嶎焤癞様盂爿狺濙澨瑐氶瀲漛漕煀犢晷淭湏澻煾煅欝爰歵改浡栥楿甖柠炙猽漲澴灷歙牪槰沮盇灿睠煰濂母瓿畄琬烚痃焬灁漥挿洟濗掽洭熏獇抨砲潡昦琐泐泡硲珵甆淠槇瀀氂焞演潓焤焤灁燹煃杂焀滏癝浖櫊狫梾瓅癊瀛歎牉渨癶焿桙琛渴爬甯涧溻櫂氘梷椪灁瞼爲炁瓯朽瘃洤硵瀲枔碄漀燸洎穙皋眃漩棳瀅母攂洶烩痮痘瀘浸獄珄由猯澷爑炪棩玙瓺泅歀櫍涆琰椕熢揅櫀炚玝滬焑煝溮瀸灵炒溡烖猫猯熑班湯烤洇猷焙灕煞滞獐栴殻牍沠泮烷礵眮洲瀐椄爭犲攫瘆烿溂泤浼猟滃沗澙燛礨禠晅猾甤栺枤爀皒煳柌棐牗犔棘犜瀳殂燀犅琎湊氂猊牄洍瀎濸炭睲癑牀濁楡炑槠沶漵漳狁礧爵煵淣煏滁檠瞟猶犌牱滁歿泪瓥榴烬煬淝游椭汞浆璖猄攂洬曚灪甭澵爣猊獑溓潙煖炶燺烪疯爹渄猎瘒烨澡湊烹湗獮滹焣湧犫焲漴湀滼瀷珫浵澃玩矞甯朼纎疱扽筜毺猕湧砃瘡湐痥戹挘樲牋糡玈瓼熗挂氿懚瀢湸玷歁皩殝稑瘘瀒牛珋暤糍擣止梔毢硣痃檢煱烽";
丑 冎{乺(32)F w[20*32+32+32*24+24+24*2+2];侥 冎(J char16_t*p 週*仳=w;Z 儎=砫(硟,E m){籈<m;砙)仳 逄=E(p[n*m+硝-28672;仳+=m;糿<n;磆)籈<m 這*仳++=E(p[j*n+禝-28672;p+=n*m+m;};儎(20,笽;儎(32,穣;儎(24,2)硙;祗 冎 乬(w);窴*侷=乬.w;乺(32)窌[禯,b[禿,y 逈;Z 烔=砫(窴*禥 x,F*禥 z,硟,E m){为(侷,m,z);侷+=m;糿<n 遪{籈<m;砙)竸+=侷 逄*x 逤;侷+=m;}籈<m;砙)z[秜(m 逞?竸:硘,z[硝)/4096.;};烔(u,a,20,笽;烔(a,b,32,穣;烔(b,y,24,2 造 亜({y 逆*47.,y 逋*47.},砎 遶 傼{F 佪(砍&,硱,J 俚&,E)J{箔 亚=磄,到=2. *亨/亚;箽=.5*(籙+紅 逎 亪=糷(与(乒/秽,-穦,穦))硔(紣)亪=糷(与(T(乒,磧)/秽,-穦,穦))硔(籛)亪=1.-伹(筿,籙)/秽 逎 以=籛?0.:I(祅-籠 造-(籋+以/亚+到*亪)秔 Th(砍&,磣&,J 仚&,窍&,J 僌&,E 亵)祫 亵 逍?那 竍}磐 F 働(紂,砉,磎,砝){碅=亜((q-碬 适[硧*糜[硧,祋;V 俞 逈={丢(q-碬 逈[硧,丢(q-碬 逐[硧};F g=2000;码 t=2;t 郉 k,9);t+=2 逰 仮=碬[i]祍+a*硶 邐;籱;碢{V 传=碬[j]祍+俞[磺*紦;g=T(g,I(仮-传)穝;礆 g;}空 似=O,偿=O,俔=O;丅 丬 Se[66];秲 侯 逇;丑 劌{丂 他;丬 仾[768];F 串[768];硟,乆;N 伎,侨;礳 劌 俟 逈;仁<俺 勿>硨 俽(紂,礋,勿&仛 逢&乬=俟[u]硏!似&&!俔)透 乬.侨&&乬.伎==秏 邞&乬.他,竆){籈<答 這{碭%12 逍&&硅(箶)L;仛(乬.仾[硝 逹;}乬.侨=O;答=0;乬.乆=0;乬.伎=秏;倬(&乬.他,竆;}筂 仵=T(30,砌-1)送 仵<1)L;J V 儧=碬[u]逋;Z 俪=砫(窙,N 么,V 仦)礐!(硕||硑 逘;穽{籉,籊,硕,硑};J V 秡=籑+碒(糔(硑)祲 丼=儧+仦;J V 住=籽.v+仦;V 丏{礻(住.碡(住.y)碮};稘;硎=礑;硉=u;穴=么;競=仦;約;祟=I(秡-碬[祪][碌-予;V 俫{硾(么){筂 dx=E(秡.x-丼 逪,遣 E(秡.y-丼 逥;筂 烓=祭 送!烓||烓>=簍*簍||(硕-住 逪*dx+(硑-住 逥*dy<票
L;E d=E(兎(烓));俫=逭(451-d)*dx/d),F((451-d)*dy/d)};祟=T(祟,I(秡+俫-碬[祪][碌-予)秬{祟=T(祟,I(秡-丼)筣;硴.丠<-砎
L;連 似&&祟<-邿 L;F 业=窟,亍=窟;E 簨;遥 仵&&(!似||t<=礥;筠 逰 乸=籷)硾(t 逊&&么){砒+=E(俫 逪;砐+=E(俫 逥;}义 乜=祻(窚,&乜))丸;笄 逊)磱=粤;簨;連 乜||(么&&t==窩
俓(硒,乸,t,且,业,亍,邭 俓(硒,砋,t,O,业,亍,且)送 似&&业<筸)L;码 邩++w)礐(仈&(1<<w))||t<(w==u?6:砂[w]碥))丐;J N 傊=(么&&w==u);J V 並=傊?丼+丏*砳[篭:碬[w]祍;窴 乏=丵+确[傊?t-1:t];祂(砋-並)>乏*乏)丐;仈|=1<<w;籗=w;籋=t;籠=砋;籙=业;紅=亍;磧=乏-I(砋-並);禎=働(硒,w,籠,t)送 秏&&糓){N 儌=紿<伄::c[筭&&紿<籉-秽;N 礎=(穵&义(伄::c[17]))!=祻(礎||儌||(佡::伎 逿&&!禪(籠,砌-籋)))丐;磊!似&&!俔)透 答<768)乬.仾[答]=r;++答;}仛(r)硞(仈 逻){硟=仵-t,x=砒+n*砠,y=砐+n*砕;E dx=T(简,砒),硪-丈(x,砒)稥 遣 T(T(y,砐),秦-丈(y,砐)硔(dx>=秒&&dy>=秒&&dx+dy>=1212)選}硾(俔){籈<磝;砙)礐!(j&7)&&硅(3700 逘;M(秃:{225.,342.,492.,578.,707.,乍})俪(争(綣],v),穯)籯 t:{2,4,6,7,8,10,遨 15,19}磜(硅(3700 逘;码 邩 w++磜(w==u&&t<6)丐;磎=碬[w]祍;E 办=禀-碬[2]祍)<禀-碬[3]祍)礘;V 倈=丢(q-碬[办]祍 逯 乨={倈.y,-倈.x};M(V 伲:{倈,乨,乨*粳}磾 p=q+伲*T(930.,篣+稼*紦);砚=与(砚,155.,11845.);砧=与(砧,155.,7845. 遾 佘:邔})俪(僘(砄,p,t,佘),O,{}砿}}選 低<亖,32*5+2*6*3>傤{};硟=礣 刱=砫(窙){籇<n;礶
路(硕==傤 适.x&&硑==傤 适.y)L;傤[碝=k;俪(k,O,{}砿;丅 碀 匀=筇<亖,簊>专{};硟=籖 d=0;d<磝;d+=4)稉 亚:{175.,筰,穩,620.,乍})专[碝=争(禷[d],亚 造 专;}(硔(似){码 篅<=22;l++硹 v=((l+1)/2)*(l%2?秾)*29;码 z:筎,1}磜(硅(窟 逘;E 遗 笌(禤-v*v)粇 w=vy;w>=vy-210;w-=60)俪(亖{v,z*w},O,{}砿}}M(窙:匀){傤[碝=k;俪(k,O,{}硔(n%12 逍&&硅(箶 逑;碼(籉>6100&&T(籡[祪].p-籩),籡[祪].p-籪))<1850.*1850.)籣=2;j<磝;j+=8){碭%32 逞&&硅(箶 逑;}稉 亚:{136.,224.,窞})俪(争(綣],亚),穯)籯 邩++w)码 t:{3,6,9,12 遌,21})笄<=仵)码 产=0;产<3;++产)刱(僘(砄,碬[w]祍,t,产));J V 佬[遄{磗}綮};M(碅:佬){糃(箶 逑;}祳 磲,祠 送!瀵::习(硒,u,E(a.碐(碈),紊)丐;V 伲=儧+a-籑;F 侀=索(伲.y,伲 逪;籺=-8;i 邥;礶{F 冭=侀+簁*i;J 禆{糏(冭),糒(冭)};稉 亚:{穩,620.,乍})俪(争(v,亚),且,a 運!似&&!俔)乬.侨=答<=768;磛 仭{丑 仃{F 瀙,瀉;仃 佌+(仃 b)祫{瀙+b.瀙,瀉+b.瀉};}仃 佌-(仃 b)祫{瀙-b.瀉,瀉-b.瀙};}仃 佌-()祫{-瀉,-瀙}秔 傋()祫 丈(-瀙,瀉);}禘(F q=0)祫 丈({瀙-q,q-瀉,窄);}仃 冮()祫{速 trunc(9*瀙/碲,速 trunc(9*瀉/碲}童 傌(秂){瀙-=d;瀉+=d;}祕 井{仃 磲,u,v;N 乳,佇,产;丘 匁(窎){x={籼,籼};y={籤,籤};u={粣,粣};v={籵,籵};乳=且;佇=产 邍}丘 侶(){u.傌(祋;v.傌(祋;x=x+u;y=y+v;}丘 凉(仃&z,仃&w,E 瀉){笘.瀙<祊){w.瀙=z.瀉<祊?硘,w.瀙):w.瀙;w.瀉=硘,w.瀉);z.瀙=祊;z.瀉=丈(z.瀉,乴)邊}笘.瀉>瀉){w.瀉=z.瀙>瀉?筿,w.瀉):w.瀉;w.瀙=筿,w.瀙);z.瀉=瀉;z.瀙=T(z.瀙,F(瀉))邊}}丘 俬(禗,E b,E 亃){窴 p=亃-(a>0?x.瀙:-x.瀉)-(b>0?y.瀙:-y.瀉)送 p<=窃 邊 F 乼=速 ceil(p*竌;F 侂=硘,速 礽((-(a>0?u.瀙:-u.瀉)-(b>0?v.瀙:-v.瀉))邟)硔(a>0){x.瀉+=乼;u.瀉+=侂;}丱{x.瀙-=乼;u.瀙-=侂;}禟>0){y.瀉+=乼;v.瀉+=侂;}丱{y.瀙-=乼;v.瀙-=侂;}}丘 仟(){凉(x,u,箫);凉(y,v,篥);秎 亃=1424;俬(1,1,亃);俬(-1,1,亃-硪);俬(穢,亃-秦);俬(-穢,亃-20000);u=u.冮();v=v.冮(砿};硨 碤(J 井&a,J 井&b,井&m,井&n,N 佇){仃 x=砒-碩,y=砐-碈;竪=x.不(),遣 y.不(),d2=祭;路(d2>=篡)L;仃 u=b.u-a.u,v=稫-a.v;J 秂=速 礽(乮(d2));窴 篈=速 礽((601-d)*竌;F 丰=速 ceil(.75*乮(u.傋()*u.傋()+v.傋()*v.傋())稦 兘=砫(仃 主,仃&烘,仃&烛,仃&炩,仃&烜)透 主.瀉>逗 d 逍){烘.瀙-=篈;烛.瀉+=篈;炩.瀙-=丰;烜.瀉+=丰;連 主.瀙<逗 d 逍){烘.瀉+=篈;烛.瀙-=篈;炩.瀉+=丰;烜.瀙-=丰 逮;兘(x,祐,秞,m.u,n.u);兘(y,m.y,n.y,m.v,n.遖 m.乳=n.乳=稊(佇)m.佇=n.佇=且 遶 功{仃 磲;F 丟,凿,傽;V 乎;N 乳,佇,产;祕 佛{純 京=12;功 w[京+1]逈;砅;J 亀&丆;井 祦;E 冯=0;侥 佛(粘,J 亀&b):s(f),丆(b){緤)砘.匁(粥)童 乣(){硃=++冯;碜&q:p)q.侶();井 二 逌;为(p,4,二)遠 3;砙)籺=j+1;i<4;砓)碤(二 逄,二 适,砘,砑,j 逞);碜&q:p)q.仟();籕{笑=砘;祬=w 逤[磺;碩=砪;碈=砸;a.乳=q.乳;a.佇=q.佇;a.产=q.产;a.丟=41.*糙+1.272793*(糙-砳[禝;a.乎=紧 逤;a.凿=a.丟-糲;
a.傽=硘,丈({乴-a.乎.x,a.乎.x-亹,乴-a.乎.y,a.乎.y-7700.})砿}}穃 仭{丅 F 倛 遊={遨 笅,14,29,1.,.0};丑 傍{F 俱=禭,俠=禭;丘 係(佛&來,砝,磎,N 刲){礡>佛::京){俱=T(俱,票;選 仕(來.冯<k)來.乣();籕{碀&a=來.w 逅[磺;F r=刲&&來.籲]碥<=k?丵:予;稨=碩.不(砪 郅=碈.不(砸 逎 伸=乮(禑)-r;F 仧=禀-a.乎)-r-a.丟;礒.乳)伸=丈(伸,仧);俱=T(俱,伸 逎 佇=0;礒.佇){硃=k;仕(h>遍 來.w[h-1][磺.佇)--h;F 亚=I(來.籒.v-來.籓.遖 佇=倛 逋*(T(乴,确[禝+.75*(亚+82.*砳[禝*砳[k-禝;}F 仌=丈(伸,仧-a.傽-佇)硏!a.乳&&伸 遷)仌=T(仌,丈(伸,仧-a.傽-倛[祚);俠=T(俠,仌 递}丘 侖(佛&來,丬&r 週 乑=籙;r.侮=T(乑,俱 逎 僚=T(乑,俠)送 俱<=逧 乑<倛 逐)僚=T(僚,丈(俱,-倛[礯);籙=T(乑,丈(乑-祢,僚)砿}穃 仭{祖 亼(佛*烞,亖 v,也 丗,N 么,碍,F 乑)透 倛 逌==0.||乑<-350.)L 遀 穽=烞->砄;砠=砵;砕=砱;傍 u 遡 t;磆 逰 乸=籷)硾(稒&&么)b=丗;丱 窚);磒<t)u.係(*烞,h,砋,且)粞)u.係(*烞,h,乸,O)秔 亪=丈(-秥,T(祽,u.俠)离 倛 逌*硘,T(祽,乑)-亪);磛 偙{丅 F 穱 逽={1,遨 2000,1.8,24};祖 佭(F y 逑 継(砯-穱[祚/(3700.-穱[2]砿}両 仨{丅 佳*乘;硨 傥(砅,佳&h,N 仅)透 仅)h=佳{};乘=&h;締{磎=砂[碉;秂=T(瀕(q-籩),瀕(q-籪));h.仸 适=d>私*私?h.仸 适+1:0;磒.乵 逊-i)h.侒=d<乍*乍?0:h.侒+禾(乁(籌,砄))h.竁;}}禸 倲(秮,E 中,E 云,窶){突>=10)世-=10;E 偗=丙(云/2,2,4 逎 加=竻?-砏:竼?砏:中<偗?砏:-砏;L 乤(丛*加)糕 僳(砅,佳&h,硱,穇,丹&丞){絅){磒.乵!=硉){h.乇=0;h.侒=礈;}h.乵=硉;++h.乇;h.世=穳;h.瀝=砹;縄=篊.x;h.遣 粻?-篊.y:篊.y;磊!h.世)L;秭=1-h.乵;路(砹>=h.佒||禶!=h.乵||籡[緽<竎*竎){h.竁;選 乻(粲,倲(h.世,砹-h.瀝,h.佒-h.瀝,{h.dx,粻?-h.dy:h.dy}))窲 勞{丬 乎{};丬 亵[礉{穗 七[礉={硁,硁};V S{碫 u 逇;丘 亾(硱,F 亼){
路(紣)乎=r;Z 伈=粙,筁)透 丩>七[礅{七 适=丩;亵 适=r;}硾(籛){伈(0,亼+.018*与(籙,-筵,予)离;連 紤||籙<笇)L;筻=亼+.006*与(籙,途 丵)+.013*絚-窞,票;N 佈=硉==籗;伈(佈?筮,z);硴.乛>=35.&&祟>=稾 週 儨=.036*与(磧,途 祽)+.018*絚-予,筰)+.018*与(籙,途 篣)+.021*与(祟,途 禽 逎 邗(佈?6:7,箤*z+儨+.006*侹-.2*籋);伈(佈?8:9,祧*z+儨+竈*侹+.005*(紿-S 逪-箤*籋 運!佈){硴.么)伈(5,z)窱}硴.不<-55.||籋>12)L;V 主=籠-S;F 邗(3,.30*z+.012*侹+.002*主.x-籋);伈(4,筧*z+.009*主.x+.005*上(主 逥+.003*侹-籋)硙;秣 僗(硱 逑 籛?0:紣?3:籗==硉?筮;}禸 伜(砅,秭,E 仗 逰 主=丢(砂[礏-砂[仗]硩,乨{-主.y,主.x};禆=砂[仗].v;F 亚=砵*乨.x+砱*乨.y;路(上(亚)<8.)亚=乨.y*(三-粡.砧)+礤*乨.x;L 亚<0.?乨*粳:乨 遈 劍(粐,F 劎,K*专){砉=粂(筻){专[砓]祌(z,紩;緫 之=砫(碅,筅,F b){糹(a,z)/b)祤(z.x*碈-z.y*碩)/b);硻&h=*乘;礋=硉,w=祪;磎=籠,下{亨,三},侃=籑,g=丢(下 遆;碍=丙(籋,1,穣;E l=緦;Z&亟=紜-l],&仫=砂[l],&仮=粡,&乵=籽;V 乨=伜(笕,l)逃 h.乵==u?h.乇/6.:票;G(h.侒/穁;G(h.仸[w]/8.)碏.中/稶 邋;硽)硫.丒==k)逃 劎)逃 僗(r)逊)逃 僗(r)逞)碏.亂[3-l]秹 乚{F(m.粲.確(m.粲.礙;糹(乚,乨)/砎;糹(仫.v,乨)/禢);糹(仮.v,乨)/禢)碾(仮.p-仫 邡/私)砖(上(侃.砯-上(粍)/礤)祤(粍/些)碾(下 遆/些)米(下-侃)-I(下 遆 郆 逳 侃-q,g,砼)逳 乵.v,g,祽)逳 亟.v,g,祽)逳 亟.p-侃,g,篠;之(磫[3-l],g,砎;之(仮.v-仫.v,丢(仮.p-仫 邡,筬 遾 a:{3,6,9}){硟=T(t,a 逯 亦=乚*粰;硴.丒==3 逦 究=穘,n-丙(T(t,碲/2,2,4));亦=亦-乚*(2.*硶[究]递 V 仳=仮.p+仮.砣 遹+亦;G(I(仳-仫.p-仫.砣 遹 郆 碾(仳-仫.p-仫.砣 遹-磫[l 遵*T(8.,粰)郆 碾(仳 遆/三)祤(仳.砯/些);}籘<2;硽 逰 仳=亟.p+亟.糰;礡)仳=仳+亜(q+g*禛(下 遆*.5,碴)-仳,.74*确[t]秹 亐=仳-q;之(亐,g,秓)碾(亐)紎(上(仳.砯/碯;F 瀙=1e7,瀉=-1e7;稉 瀬:{3070.,三,4930.}磾 z={亨-砪,瀬-砸};窶=丢(z);秂=与(碎(亐,丛),途 I(z)禕 侮=I(亐-丛*d)-470.-17.*(d/740.)*(d/740.);瀙=T(瀙,侮);瀉=丈(瀉,侮)笊(瀙/磴)逃 瀉/磴);}Z&仲=砂[籗];稪=m.磬[籗 逾 仰{糆;之(仲.p+仲.糰+仰*硶 邐-q,g,篤)逳 仰,g,砎;之(仲.v,g,窝)碾(亟.祑 郇)碾(仫.祑 郇 递}丑 偷{邖 勞 佼;稘 遁{穗 串[8 逬;糁;空 仩(磣&a,磣&b){祛.丣==b.丣&&穌.硕==b.S.硕&&穌.硑==b.S.硑&&a.丒==b.丒&&穌.丌==b.S.丌&&穌.t==b.S.t&&箛.仦-b.仦)逍;}丘 亾(磣&u,筁){佼.亾(u,丩);稞==8&&丩<=串 邦)L;緳)路(仩(秊,u 逘;砝=T(7,n);仕(k>逧 丩>串[k-碌{串 逅=串[窺];r 逅=r[窺];--k;}串 逅=丩;r 逅=u;n=T(n+1,8)竣 刦(砅,丬*专){笋=礣 东=砫(磣&v)透 乇>=8||v.丣<窃;籈<乇;紆(仩(专 逄,v 逘;专[乇++]=v;}遠 T(3,n)這 东(r[硝;糋 邔})东(佼.亵[硧;礋=佼.u,w=祪;E l=緦;F 乼=籸[礏-砂[l]硩;N 冰=乼<1560.&&籡[緽>箮*箮;路(籉>6400&&乼<碯{东(佼.亵[3]硔(乇<6||!冰)东(佼.亵 逌)硞(冰){窶=邖 伜(笕,l 進 两=乇;籈<两&&乇<8;紆(邖 僗(专[硝 逊&&专 逄.碹>=笇){丬 v=专 逄;v.丛=丛;v.丒=1;东(遖 v.丒=劏(砂[l].v,丛)>笇?3:2;东(v);逶}籣=3;j<n;砙)东(r[硝;糋{4,3,5})东(佼.亵[硧;L 乇 郈 F 劏(籔 逮;仁<俺 俢>丁 丬 儩(紂,俢&仼){偷 亢;亢.佼.S=籑;亢.佼.u=緭,絟;紸;丆.侏=&乏;笋=穠 务 逈{硻 亾=砫(硱)透 糓&&!似){稍=俟[硉];砝=务[硉]++;礡<z.乆){亢.亾(r,z.串[硧;++乇;選 秃=仼.佪(磪,僖(磪),乇++硔(k<768){z.串 逅=v;z.乆=k+1;}亢.亾(r,v)秬 亢.亾(r,仼.佪(磪,僖(磪),乇++)砿;Z 遛,F 业,緀
郃
窚,縍)磱=粤;}}籠=緘 递;J 九 仧=修(硒 遼 乎=O;紺<2;++u)礐!乁(籽,砄))秵(!乎){乎=且;稘;硎=稙;硉=u;籗=u;籋=1;縊;籠=磱.砗;磧=縴][碌;籙=緧,繆;九 侵;路(籞||砄.碃
糣,{籞,籝},侵);乲(u,{},穯,{},侵.t,侵.亓,侵.伌);}糪;乲(u,仧.k,穯,簾);糃(5200))丸;碀 綎(亦.礙,亦.灀,亦.簽;}丆.侏=伂 送!亢.n)L 丬{};丬 丿=仼.享(s,亢);稩;}篘 乫,E 烢,E 烦,E 偑>丑 兀{純 乇=乫*烢+烢+烢*烦+烦+烦*4+4;砶 w[乇 逬;兀(筼*s){倱 r 逿;M(K&v:w)v=僋(r,34,11)秔 匂(碧,K*僴,E 亵)J{硼*炘=w+乫*烢,*烫=炘+烢,*热=烫+烢*烦,*烯=热+烦,*烰=烯+烦*4;砶 a[烢],b[烦],z 逌;籺=亵 逍?0:偑;i<乫;++i)礲]逼 礲],-竘,竘)送 亵 逍){为(炘,烢,僴);侲<偑,烢,O>(x,w,僴);}为(僴,烢,邒 侲<乫-偑,烢,O>(x+偑,w+偑*烢,a)逺 热,烦,b);碜&f:a)f=粎,遑 侲<烢,烦,O>(a,烫,b)逺 烰,4,z);碜&f:b)f=粎,遑 侲<烦,4,O>(b,烯,z 逛 举=邧 筃 逑 糷(-丙(F(v),-窇,窇))砿;L-3.*秤[礯-.30*秤[碌-箣*秤[祚-z[3]硙;
丅 兀<96,64,32,40> 刧(U"𑷥񠹾󶲏򥣤퀀񏑙󢗹񕧥򽕽񋎌𢋓񣳜𹪮󊅰痤󍣹𖹄𧸀򶝁󀿂􂚖񈵮𔬃󵔀󜠳򓩸󼄰򽏍򬰌𣅳򋴵񞾛󼄨򜼏𧣦񂃺󣙬󺳤󦽑򮴩򋱄󛐦񃓛򆨡񮃗󢲙񶲒𪀡􄙄񌄓򮋳󒂶󩒆򧨥𮗐򠵰񶱋𭊗쮥򵅞􎙶𶽇󴮮񧣷󛓫񛅉񔃬􄍂󡯽񦫊󈹝񢖍󍓼񽼀󡏡򍟂򔸽𳜏񗑙񐚓񺞻򧛐𝪪񛂪􄳷󓽑􊯾󷺮󗦙񟴜󴮒􅭳븦򶜅󁲨򥟾􃗀𮒯򥏕񙛶򵙙򰱇𐑭󂐴𱘿񑙅򁡆񬍦𕣐񺆘𿕣󈍈򧀢򦫼򇵛򉤡𰉚񶲅񴄿򝲃㖀󡨨믋􁓁􀄴񃫎񟎟󒱑񜆂򜑪񛢋󇶍򐺠􊨎𸴐󢲺𗊫󿕄񎍞񖸼𤰔𜧻򶑕򸴓񪻰󂢰򪛵񩮿󣺢􍖚󤇫𿐔󁴴𦱤񕙡򖬟񈔣򫘯큵󽤰򶹘󆽙󄺅򜜫񪨞󄈊򇴝󅏪􆰮񖻌򖹊򔎝𥳏񐟎򱞣򌎟󕄉򹪆󍅺墏𺳓񉜲񆄔򏈬􏰧񛫉򒜷򥰅󗫥󗘨򟑩󁔣𽣿󆙣􋿼坡񚹗򷯲򠤪񖉗󛡺񕘘򚻧򞾥򴚈񠤡򗉵񐏴󠪼𡼩󊷩򃻑񤴳𤕁𛨙􊎍𖊭򀣯󴎫񴊛𻬖񑇗󇶇񉄗󮦲񡻦򴣓𼠇񾜱􌧿󱳯񃒄򷎕򽌮󍓧𿈗񼖻򨜓𹊍򪕌𦇣􊒄􀞤𨾶󢀢𤬧񾓭󦳻𘥓񱑼󈆡󶆁󜴢񴷩𧫯򳓖򱁟吝񷀟񁚫󰎽򲙎󝳏񬾬󩔇񆗊񏎥򅯡􀢞򳟣񱲎籀򾎠󶑕􀠡𯀫񉆉򈌆𽆍񯞢񰊠𢔑𛼀󆢟񢩽񝼻􌍈򈲹񋜅󔏙􋔕󢺤󝺅􌼟髧󻍀龁򠃶񅽰柜񄔏򨺶􊪣𔦐񫝾򠋾󱐊􀲕󐿊񊫈𰭣󯋯򽀱𑉐򽰦𥟱񶡳􇁲񶑦򵡏񪑚򋌲񀈋󨷨򇑛󋧆𯌻񞯖䷟򖘚󩱼񪭕󴕰󋌿􆑲񓽖񫎥񨸶򗗰򫒑𩡤𹕤𒏂𚞀񈠴򆟌􆭀񐩷򽚣쏒򁙢󘩗򌠕󄧭񿙩񧒦򙾜󶉘󢯞򹁬󿨤􈿧򍐋󞌓𷾿򜴃𜙧𷌟򘾚񏾓𡌄򚂵頹򸓶𨸀𝻸󾦒񙥒無󩜒𖼤񓐪񓜨𩟨󧏣񳿵𩩌񠎬򜼚𥣒򫃲򒩟󩆌񸉵𢕔񙘥򒂜𛼑𒉍򈆧󌝽񟥵󉠣𞼋󝭇󷰣􄃰򞌫񚞞𥓘􍄄򨽒񠫳񫹂񍅬򨣤񙩡񽴭𫆄򨪳񻱽󧑵莾򼕴򅬅㖈񭘣񿰣򞾵񯂽񨁸񥎦瓌򰑮򖲸󁣵󶇨𝭧򏑒񊷴𰵫𲨩󠿸򨘛𩥻󖗧򫭃񣝅󒧫򮸆򉇳𴟄򭈁򹭥򇠫򻰿򛣥򐂉񵙼򪰀򙵳𡯻񬉓𩍎򠽡홢󔩗󝨲󾡩񆷕񢓱񺰕𢴔󬏝򒹬󽭎򏢉𚤬𚖳򽙇򵷌򝟸󄩶񤻒󨚑􂝺谵򣍢𬺪𗧒򥛿񵊛󉇨񫉹󫫪񣃔񮽡񶡇񌡍􎣰򙽩󷪽񇆸𓔱𕀩󉏊󦞱򪋔𓖇𰘇񗂘򯵊𯃿󨺢򔫫󴺪󂴤񎖊󘥜񘧄󬀰􋤻񞕕﮿󵗦񒏻񝶌𶙨󘋕󐀩󪌸𩥘𴫖󯡎񻃑𠏘󡞂򢷐񃏶𵄹򽥸𹍧􃤦🊫񃮎򌔼򀳐񣮴񺐴󾿨򡇜󆫶󷸯򫼽񆱸񈹒󵌯邏񏵆󙒳񵺏󚼞񡵲򮖘𰞫󓺐󬜙󴮽򃍉򻡷􃪱󧯜𾜠𹵴󊽎󁟋󿤺􅕔񈇹񁓒񩞍񯨵򊧠𱇂􉾶񯜺񅉁𺎁󪥲򥜧󌪥𹂒𯱥񇦠򜘲𰍄󏒫񓚍񆘩򙛽񛄊򀁷򞴞轎󀓊򇥹죜򌞁󄂢񌟀䍏󟫼󶉓򺷏󨃔򪙐򊽿󾣯𳣭򙝢𑱾퀤󌚿򆠱󟚛𽪖񷉽򫁋񅪋񫵚𘌄񚌍񃁊񡈪𤗌򁰛򱭧󖚍𑣴𧬕󋏋𾝊󜡺􋍉󳂱𥄦񞰉򤺉񣓀󞦾񄧟򪠜񳫭󥅜󀊱񍺀񫖐𺭅󂺊󆭀𐂈𯺵㝄󶹻𽵊󚐙񚥓𨾬𓆡􏼢󯎄𓘹񋳜󵁏瀓􂌍󟢠񺼲🈣򰃹񘳢񆓛鐠򍨻򦴆𬉨񛸙󹑇󥤣񚛐񖴟𴢠𚲁򅋧򧰮𔶼򏴞􌅶򦎯𙉴򣭈񑣗󦥄񘚜񭷞󬲽񁳬񕓃򹯣񄱴񭛼󀜾򮎰򞹒벞񁑽󎏣򚰔򒲓쇮򇲗񖣐󆙬򂵲򁪌򰷊𪽜񎜴䩊𫥟󝛶󸚇𳌢򙫌򍞞𗊻𛨌񺗵𮺚󳾋𜈏󺸦򉲨󐯝𘟲󥦂󩭍󎌭򮖆󵵇񔠕񆛲򜵒򶊠򋦸񅯾򍡑򐴠򜍨󏼡򟠘󵚗𺌮񼚫環򿻺򟯊𦁼񙚵񊾟㒷󣨛𽙮𷉜񗶗򟃉񖽁􁵷򵪮􁵟򮸅򋯝򐅱򇄂򓡘𨄨󊔉򾩄􌟇𡼞󎹋򧱊󝼲񗥍钒󅉗򸹶񪠏𒪓𾗝񥙞󋤴򼈽𕏲󌚨񓧿􌀝󺜧󒛙𭓀󚑿򏊗򅱡񐼝񵎝󉜒󥒼𡰴򜫼󜇔򹔏󟛹񚺳󊠴󫳴󪸶񝛌񝙞󠟮􉦫󼲀񯎵𥬍򾓥𛍒򼄀𘉁𩟵􆟦򇧾򣑴󧰕󾹸񖄍򽴽󻪦􀡙󍩇򶹹󢕰󩣟򡶖򋊝񻣆󣙸򺫁󊲇󭕆򇍠򑬏򯳨􋥝𺰟񓖵𑣲񒀞󁠫􍞠𽭈񘅘񔆣𸛫𳡯𚳎񐭫􍲽𞟠𓱑񴺇񥚖􋖍򄏚𩮿񚋖󚣂􊛆񡋞񘶺񞍑򦱲󛬍򉏃󮯵󃸻򝼝𿡸𪢥񀼢񜀱񅇦񖷌󯤖򭿂󭁋󂪈񛪠󉙃񙝏󮀏򓷅􂜷󡠱񦤎񦅠񁼺򧡨𴭴񲡄󸌀񒆺򷷣󻌀񵀠􀅿񁱅󤒕򒦵򪬣𼺺򛭖󄞧𽩾񑛒򾃖򴱮󔾚𡑨񔺆󠃺󹱂󣒹񥡣񵫖򖉰𰜭󣦔򞤩򭖕񵢄󿂃򊑀󀁒򞙂ꁦ󭕅𬎆𧥊񋉬􏑨򌀎𼧉񆂖󻌏񃋅󣰾􌉢􀆼󋆞򑴗󡇷񈗠󜻲򎉹񐵢򂴭󚋲󨥀񡶹󈎀瑃𶥊򉬶񼉻𨦀򽄽򖄡󝮜󸭮񺃵􃧺񰏀󴽯􀕠񗿗񽚋򻷚󓁋󖾋񻱾򡠳󘒇𶳹򧌆󞒂񏠠󖳩񍁰󂴳󇸵񖤞󎣗񼙱󆦨򊍊񷜯򪴄򅙾򣩉𽭧􌌹烅񓫿򨷘򛰟񂬬򅴒򘝖󯁭򔘐󒨼󻉅񮜹񛺟𭖝񛉎󗈑󕾼򔋪񅿵񡜭򊺝𢤽򈽸𯅼󍻨򒘌󨮨󪊧񗖡򨿞񊍓󊔟󯌚쭻񱋆𭤹󿉿񻆄󩮏󊠜񷈳񺗘𳙿󬾝灼򩻩򕞀𼝮𡐄󺂝𴈐򌉿񡀥𲄓𙬠񦚃񳅲񴜏򦸦򬼨񼘏𞛐򔵰񼐞𵢕񷨇󛵩񢊘񽌭񈈏񬭘ꤷ󆷾򯤡󕮣񑘓񇳮񩏶򩾨􇨠񃝕󞕝򏦊񧙔񒽢𼒘񓝘񯃼򻅧򏸁𖯅񧔨𒗛򆖆󻎍򹃝󶌢񅆬񴗄򻖎񁃫񈾥򙌂󧥺񪕃󬿮񜷇􏩥񠶹򲆁𙛭򧑶򮿮𞚻󬝘񀙓򐗫򧿎󊑹򟎿򱙀󅥛𑪔𷴏󈿉뫇򠐯󊏞󠿂񨗸􊑀󃒄󁐫󱉀񺚰󴑀󂭲𼦮󞏼򂴍󨰚򨄎򏣬󝒹𓱇𱔧퀘򶪶񻄽񞚈򟖔򑋡򉱵𲷇􊝡񥩊򙅵𱌇󩵹󉥐򂚊󲩥󊊮񷟁򶍊򒠽𗩅򻱣􇡘񔰺򈰜􎩯󳨑򧾙񢔪𹆀󈦪􏠶򋓮򥲅񧿩𙗍𵸗񾌕򎨢򿷝񅾌󛟬󗱝󏶽򥡉𼌪򬮢𷐙򳽲󫯖𵡂񀱹􌤊򤉟𪯩񇹗򂘒񶚑𗛻񣚂巒􎙺𳿀𘵢򏕋𩶣󶎈󹴴񟗝𺅕󓪓􂥾񏫃󒬻󽠍𜢇񌉡󀿈𖈙𭧊􆭒񡲼𡹅񠂑𵑑􆨎󸾉󽾁􂂶􊮆𲧋򪵰񪈓𸉎񕂇񆔊𒾣󉽼󣕢𭞮󒅼򺫹𭵂򔋭񈘍𫅸󾾾񔾡􈷎𐋠𿌁󭣣򨍅񩲯񎋰𨾒񴆚򺴓𜧹􋗑򇅨󽄋񖱈󱔇𛻧񺿝񭷾𥰉󺬫𾞉𜳂򎒃񦧧񫲣񢖤񻔀🩫𜤢󽡩񜝃𖒸뾭󤿳򊣖园񢥶񉾍󼯁𸤨掝򃷅䱊퓐񡅹򇙍󿭥򪋐󩱝򰘛􌝨􅄨򘒂𬒸𢅼򹼝󵩜񳬺򊕎轗걕񆹂󑏴񌣇񖹲󏎵񦾓󁫖򍆿񝼹󁝠𺥲󫆘􃾾󟃉󏐱𿂶􎱄򐧚򵝓򭑞򣍻񟟮󱽶񻸅򞄱񥣝𓮊󱽢􇥅𪟠󒤖䶱򠝃񤯗󿂙􋞜򧢝凮𷀟󱗤󘰙𠩨󕨨寃򅃩򤼕򛨇󆃷򭥤􀝬鬙󅧐񬢸򸼟𴕏󗲔󈮡񎤯𒵦􎗎򉒙񕦵졌񵡑񯲦򖩒𓭀򉷞񥨠骧򆼬񱰪󂾶򺓩𵺟񧵆􇘑𹞬򜨫󏪺񼏞󀵪񇢟󢒹񍇎򘃠񳿖򆑢󅕫𕓭񋽤󩱪񣀋󆃯񉟓𳙃񼲶󗺀󞢍歚󸌕󟫧󄪨🎡򙚒󣩽򴁵韾󝉿󯙣򟾱񑚚񗹮򪭬򜏭񐌹󯓭񭛇𛹏񑋑𾌠򕊀𘽕񫏞񸤵󤢮򛂵򡉲񅸾󜷢埪򳛛񻊟󶔺񏄪𮧞񊷔􁈥𫒧𲪲󔳱򝄇󏓅󲟏򭷓􋰣𢈇񭱹𣢦𙔭񿩡󧿔񞔓񔑪󯫓񔪭򂛘񟢒𝳛򹍸𔧳񟧎󾫅󀩟󒝥𚙂򰉣򤄎󫽢򤍬񪰛򃆻񘺡𹵅򈈚񾧌󯦎󥕜󓿇󄰔򰅸󱳷殑𓷖񘀅􂒥񙤕񑥕󄨝𘷖񂢟񠭦𘺭򒱥򟮸񡴢𕷱􊇝򉬲񍄠𙂙󖤣󺜗񭶘񉼐򔖮򶔕񨔭񻱞񈩭󳨿󈮣𫯌򢢔񩏚򸢴󢄻񸨤󵦶򰊨򀩭󽀵򛳁󲜫𚗜𬵳纩񸷃򛵳󊗫𙌖󘺈򲤎򉘹񬖇𶨫𭀬𵥟򪑱򮹘󩵩򖍁񈣕󃝿򉩟󊻃򢮒񙑵󚗄󥺼亙񁇖򹒀􈝽񸽰󶐮񄂐񢗉𨪮󄂦򝄉񭙛󃇼󷈦򘄯𨙥󸁹񑕠𡞜񅜇띤䇤򁕷򷠾𳤳󦗮򘗢󠠧񨰀􇛍񙲼󺹈󳹆񫯲𻬷𗔘񡊒񰶹􉘭󺇨󚚳򷏕𾵘󙚴񒞯񄠚󛙶󀲮􎝴򂟧񷅓񴐮󶑌򝫚񷴾񄷸𴒇򼎁𬥧񗝶󸁮뾤򉨏񓑛񩁆𷤝򎧬񅻲򛿭񔋥򷜔􋈿󄜦󺅞򈗌󶢟񶀐򖫗󶞒񋺄񠴰𣩺󧾒􅶗񾡈򢯁򻩿򡏦񻹇𵀂񰃦򯹗􇡇񂯇򜚿񸒏􌿑􍲰𦥺󆴡󓃺󬍢򻽍򢃪񭭦񒇍𜸨󳀽򊆑򆙌칏󪫞񦵬򥐐򱚚򆏩󛎠𶪰񊞞뙊􁭀򑤒񆿔򉕵𣑾󻣿񾺬񋎚򿩫򾲧򊡹򁣖򞕣񍤞􏠑򫀮򽭃񁢕򎓧𼧛񎆔󳔥㒅򖫾챨󤨌𬂭񛤜򷡨𮗕񛙤򸰸󃴳񑋞򏥔𦅺푸򠎓򃙔򮿶ꞃ𬎘󡨖𑀴𲆦񊓈򗣺񭷠􈐢𚶿񾓥慁򺃄𰳝򴧡񦷽𳳠񢭇򚃉󁆳򒽵򦐐򵦏􂵣𕔬𐿧򕙭𕊾􏏊񶅊䊸򘒒󗙜⾌򳗨񣖍𩷘􌽨񈹷򀀪𙇄񞨝𷼷񉏧􌌬򔻲񇔂󇘾򻂓񭌴򫾊󳾼򣬨𴂀𴄺󇝹󗕭񅛟򆖊򂔄烧󬁔򹬌󜂶𲳇񌈕񺠆񛆟𷕦򎄄󔣨򧩩󒵹󙅮𗻿󇵖񟅈񺼥𨯎𡽦𺈶񒡰󵖻󣰶򲃟򯈶𫲄񺠱񉡿񦏥򕲀󎪳󐺆򾇹𙌬𮖂򻡨񥂎򽔡헧󔯶𸛴󾎺𸷃𡔗򃻪򄇚񈜞𙞾ꁇ񖞶󫋫󼟄𓓻𚗅󀎼񀝜򎭪򫔦򲲕𻪫󜊼򲵖򼗹񧣿󹱃󉃥󃧢󊏇򏡎􃟅𤔧񷆆䨱򌋼񆐍򠦹󻷃񓈨򬓢𶿧󒿬𗯳𓝨𮂐𨯬𚸯􎭬󴋋񑦫𺿟󴰬򃼺񩜒񛎴򽶾򋄐󚓅񲨯􍿳򏑌󁈒񽭸򅐊󒻻𜛪񲃹񎤲񼕱󴨒򪊯󫻽󨇐򗥮􄚅𯹡򿨸󼡩𦯷򼗍򖽟𓡵㸞񌌃񝶌񊄕󽳻𺊑񉘽㓛𮓨𨪧򮏚񧖉𺘻򼞟򪎔𭍈񠐥񁉯󴷵񓝊񁀸򷥐񥙍󡍙񜽻𓒈𳬞򢇃򅲖񾲸󇆙򌧯􅉹􆪍𭂼򘶿󬬲񣊞򚙗󦝶󓬰񦌆𾚫񒞌􄽫򉪌򔌼󮊹񛨱򽚦񣜆򊏋񓷨􏶳􈪕󦢂򇶏􏏷򘽨󿟰񪈜𞙱񎍙󓇁󇔶󥥬󦍿󨍔򾣂𞵋񉖶񪘊񹗥򯺃󧩓񑩖󏜪󈾿󔂖𔽌󙋦𐛘񻣬󾸲𾄐񵃅󘥜񴒮焻򉛙򵢃𯄌󑟠򡫕򋫱𫽣񱲸򇝛񤢰􉟋񿶫𵎒񽼏󧿧󩨰򏙓񬠺󥴩ꀮ󾵄񒬳򌔺򬄓󦞁󤤫򗨲𛫌󭿬􆁡񙙲𽟢􄨎𕇆򛛿󃉥򓇎𵥅𺤆򭵮󮻀𠌺㢡𾘉󽀴򤇊󤣁䀷񘡳򫍘󒤛󞷷𚐍񈝯򉓗񝅞󠲝򴰕𑰃𣦇뀜񘻫񴯻󈋨󠀢񆶀󜈀􈸝𖒪򉩆񻿑񦱭񌸁򵹹򣑁󺡱򘲖򐕜񄽤󗔖󭐴򉝯񞍆􈧅𶑊󔪱򀾃򯕇𜹔𚜋񌥦𵁢򮡚񳗻񞵀󒇍퍍򚣦𡪲󘾯󸅯񫜰󋃟𥬧񴇩磳򗍘󫋥񒤿𤖕񽑂򃺙񩏕񌽣篂𵼸񻲱񏘴􇹛񈟌󓹽󐐦󬃽򣘇𩮯𕧕񁉂󖷨󓢄𹕵󕆶򉁣󳄦􈤵򥱏򮯷񄄝􏡧𡎮񺟕񸭺𠼉󳷷񧶢񯩐񪕜𫥅񺘟򵓎򣺐񮪊􍘁󫹦񷡼񫔀󌡜󻭛񙨥籟󖬨񿷕𚑸𢒉񎘞󢶕򢐱򎪼񮷿򡁽񬶗󝔊򪄳񶍭𥘾񀵲󁓪򹎄󫀰𳍿𸪌𞡁񱬃󍰁𑝐򚠦򃠁񰱠𙏅󶧀񞔫𼁹񣓡􊑃䣦𼲪撿􄨳򙻒󘷀񃵍𸃣󙈿񔍭𩛧󁺖𛂁񴌺򁃪񹮀𹉥𙱟𻝊󺈝򱚘󃨜򭃇򺤚󌧰󭴵򬵬𼆄󐶭񭚗𲁉񈑄􊾽󗈹򺕼򎑶󕋈񍶔􋵒񘀖䞛񀨊񐿄𜲡򗰼𜱑򺛄񉾥󊱛򲱁󪲴񖟓󛠤򝪸򻨕󴄬󗍐𶳪𶡱򭑓𚡈𤡅򃴯񤙚񡑐򧷋󟝠򕆣𘅀𡸵󢓻񺓤񄖋𙂠񏬼񝥅횡矩򡭡򟳶𜥵悛󂖞򀯏𽩧򝵄󺊈󳶝򓿖񐸕񤼼𷵣􀯆񡝙󔷦򕡪񡪚񙦃㬧㊈򀲛󱺹񕀜𝵮󦁛򹤮􋢐󚘆􆳼򯺴𔥇𤔝󆤭𰀥񏒔󡺩𤴧􄋛𓲃򋞑󉆃򥛾򉸐򨃳󬰿󘉻𠳕湓𬙾𥀍򈡝󄇪𱛅󌮻𵖔󛃾􊺉񁩓󤪊񇈪񪔠𒟪𩽔􀧩𯮺󌔢񧥞𶈣򺗩𹼒񘊠󨝼򈕪􆨁񓪱룤奠򲎠񂭭򩱷򖖓󢿀񦀽擩򰗙񇼉􇮵󰦞󅟠񮶮񶒭🠜񥷙󻍾󗞍󃽭񣟡򘡂򑰓񜣑𢉸񆬹𥾙񀫣񜶣򾾰򞃥򂸬񿢭󐭹򙬳񛄻񺄖񃼵򵗦󼞜򮙃򫵛񆀻󃥲􊖔򨼥󙋋񵏦򆕔򛭅򐘱􈬄򩸊򡰺𦒰񆿆􋶘󕛞񆺟􎢏񭔰񬰝󷒾򰷎񢐤󶲍񳂓򿱻򌖏􈞲󗑊򦌶󍴽򓰫򈤈􏖌󨈫񕎁󼡏򊽈𗭥򎄳򪾺㾜󵔲򪪷񞵗񌀓򕬨򢣡𕮷򏋯􀬯󲜺󳬑񎛸򼳐򹺚򂜪󹉸𕈼𱑨񍯼🰓񨎺󛪧􀸒𺠀􉞂񑝾򞋦𶂹񼦹󐆼񞓮񞠡񓳊񜶋包󳒏󯇽󪯆򍔷򺻂򤥤󴱥񅨕񥌭񬼺񡁫𒕒񧥊񅼯𰒨񕁬𽤚򢥠𔳋󉯚򆔴󤾣򌾦򳖇󪗆򺟢󸋟󛳘𰄅򸈻񦃂񄱺𮣬󢤪􎂾򞹡𝜽򃩝󧦏􎵣񍩡씲󱝧񈢐򿲟芇򩆊𐧺򼈵򨽥񋢲􁄀󅶭𿽥𷾈􁌧찹򌈓񢒫񾄻𩣰𩕐񇫜򪴷񿏫񢂣󾩱𒥗񷨼𖏏𲇙𢐂𸷎𤻳򩽙𡍀񖎭񲲏񰙳󏫮򺦸񃄎􈙽岹򾣸󂗼򇞶򧞡夸񄸩𞨝򞠄񵧳󢦦󒪢񾌦򿯞󆸉󰖶󢄜󺡁􍣶􈯄𷦼𞏄󇽻󶮗鬌񕀃𲼩򤓞񲨺񩷟𦞙񂈡𾳱򮊬튅𹩡󵈩񑈧򙦷񉈂򻢱񈑓򿕘񑎟󩀰򕴈񤁑􂛄񉅐𬠧򡲻󎖦򼫕񰚄򳡛񾲰󆥃𐂇񕈹񒴻𮇝񖤽𺭠􋰃򠛎󴾖󐇍򂴊񣶪񸀖񚳄笫򲉚򵕆򙕏򶫼𞖗󪫁󪰬򿀜񧩕񻼤𛽁𘔕񬔟񞚵󨁔󘀚򪷋򾄇󀤗񬪌􆹅􀼛񸡘𲸿뎍򬟙񔪅󞈟𞕷𼑵䀤󎂢𬒬񖢗󨋨𡅧񊰇񸳄󨩓󲹳򋜴󣫊񼧌񸏉𫞸󗅷󂄨򃦰񲍟𸘞𯝩񦗏򐹚𖢉󯓮񜞛𬳸񍥉񊦞󒡣󇰖󍆚򳇨󾕾񬄧𖐾󡫀􌘡󽣓񷬂梠𪪐񓽰󔻡󣹍𱧟򹯔򌩹𢁁񖔏񝓖򹵎򕈶򝋬󁈻􀶖򛝖𤄃񍧶𯐣𣳼󕱦𰤠󲃢񒯴󼢐񬯞񲕊񛯬򬀻𡣘񼵍򮽡򎷠󹖝𺾍𦭔򒄔񨰐󋭘􉟺񰁡󀂬򷔅딢󽹃󅿻񛗎𶯦񕊩􍐉󟡓󤥙󤠨򹵰󎃐򋔼񫁂񜹉񉬪񵿖򮥾񤑎󳥛𼰥𽏈󐬵幼򤥜򻬙񤆇񄚑쬌򷤌󝁔􎏷䟰󲧵󜋔󻛃疶񈒥񤆂񜻾𬜓𕩱󍣑򩼇񲮁񀁚󵹈񅮻򈋅񄗲򓱴񚏭󉴖󴙪𘯍򞰻􉰟󕖑𫺶򥒼􏉙򙯑󤔵󾣺𮛠򫤳󖿷󗞦񮭉󐉪񌽞𱴕򱭧򟋲񳜹󦖽鎇󾨥󁍊뎳󅛓񪎘򁩾󳓢򒊥𬵾񥏴𣑆򗂌򎑵󼚏򩘃𥠴󟃟송󺋕𻈵󘁺󣯢𓄌򯥃񹭏򨁝񉃉񚷬񘕒򪊋󄥯񑴢𕉬񉈻󙯯𚿦㸆񚫲򸰌䏮򄌕򉒛𻼬𗌭򱢔􈶚󚛧󪺖񚎒𳔁𣸇򚗂򏡫򺆊򀛷񭟷򙴳𼪩򂆊󍪡򥢹񉗮񳀌񮯞􍼺󼘊򣮂󻣅𣮮𹰜􍙼𮶨󛴗񬝦򇱙񜼀𢢯𹹼𙟔񘮳򶢰񎌜󍴔󡁿򖇻򕭑򜭡󼵠񕝝󅙫𒨸򷛟񗻿򩪈󿔠򼙦򯤚򸶎󉙚󧻸򟫱򹊓󽱝򖳢򠉕򅚥󧢫𮢖񁖜󜻮𡁥񳥯򂔜𨏲򂺠򛸘򜅍񮣯𽆑󑖗򍋚󇣃󌉩򈣄󠃋󡹯񍦰񏃇󂏡񍇊񁖶񴴇򑼱򣻱󽘯򕴸𔶋򿓇􍭘𹵝񓹑􉥲𼆕򜅒󷚑򏎡􃅷芝񸁧𛕡񅦲򼍠󑑎􍏿󋕰񯄐򐯂󢋅󣅴򜬄󽦙򴠤񶷏𧵌𺃱򱨛񀫺󋫝򙽻𩯾򂈙򆥸􈹚􌣆񀻋񥖅𕐕􊾲򗪬𭙫򧍂𒼎򠎠󾷂󇺔🕎􆣗񗅿􃾛󟳘𯗟񢥆𥝑󰇎𔶿𥅼񪘞􇄚󄘳񯰀𦚍𵰸󒣷󖄞𜓴񼙫󝻠𵞏􄭈𒃋𞮌𭒩𘱓緛󽞝啢󷤶𝡓񄡿𽐧񳷲򚔘򜧤󕣹򝙅􀣆򙀐򮥺򰝯񘜾񠢱񙨳񻏂򬳎򦽚󼃨񝙅񰭽񜛰򷁒󙯉򮈽񇰳𺘌򄁋򐅹򖗯󵥲𕰼󩠭񱯏򪔲꣥𴷫牲񓇜􅲿򇷋𝜺򳞪񔭌򵭜񯲾򝦑򴔞񵥷򘕶򮬺𻫧򋕴󎓚񨢀򾽲򡮣󫹆􊁎󷜴󤔊򊉐򣕦󿯥򺈌򀃈𱾌򐍱𿰍񆑟񯺋񇪃󈹻򠐖񞡨򪹀𿸂񐇴󬢐򹟄򰍳󖵸򨴞񻅦򡪴򻠰񪂭򆳤󚌈𙃏򈙘򁗝񲧋񚀀󼏲󾉟򠞰􏧞󈭠򼻶󾿴񃼐򻟮񇣤񏃓𥞵񚦖󹸕󼙬󕼲󫦟񠂒𜆀򘇘󼒨񛫾񃽳𿈸󐪮򨣋򬽒𕐣𼮯񓥔󌼠󰝉񤼚󛬥󹥚쏭𘇁򍁙䷰㯄󾙯𖣩򛮐񪺎򫡃󪺨򣫡􀙠􆞳𕈢𕢼󰽄񾥺󓿊򨧷􄀬򃞙𦸧󏣚򿯗򕅸󥠞񗈖󅪘񶙞򩡺򭘺󝙑񿝤򖻟􂶏򦀨󓇌𤐇񗿜󩣾񬏏򖨂򎴱𻈾𫯳񵐱򹙧򶎿򋜎񢴞񸷺򟁑򛸃񯬛򨈇𮀚򩜘𳙙񘖠𽐝򊌲񸩸󷕣󧋧򄲧󛟵򴥟𾱱𮖁츲󑟠򇼱򄸙򥶧񆀆򺳳󰥒쫈򺮇󲏔𑒲𩄭򫭿󋀮𰾵񸧔𼏚򀖙򏹧􍢖񊅨󛗪񙡷􋸐㢀򋗔󽃦񞳉񸋨򁡿󒦕򃰘񾘑񉴖򠲇񇠛򪿾󾑒񾃕򕦋􎏶򽑥𶐑𵌀񚷱𵾉ヂ򣷇򙎴񘰺􂋸􎿛򘠳󝑢򴽝𼼅񘢒봿񵚧񓿘󺠘򑫦𹋗􇘗񒤌󍰬񒾑񵃹򩌂󠦨𭕤񡕳𾃹򳤲󧄥󋂝񽅮󫂋򿡹􂶫怫󦏉񼖯򣹖񈍨򺩾񛵸𗐤񴼀𝖔򶍵妅󢆕򍰮󛶪򞭦񧕭󸤕󐹶􋈶񣡦𬡛􋖻򇇰󶙵󕹡򪱼󄭘򈫜󏚘󨜔񋿠󏩘𖫬򙡫󈆎񒫢􏏥𓫈񓘮㿶񊹭􁏹򳸞񧤞򵾉񿣙񲒴񭩴𾀳뀧񭀵򉅡󌸿񑟘󦐮𤜋󉞴󸡙󋕇񲺰𹍽򘚶𠵷𹕩񚘨򽾤򶡦󼮘񔧅򮯞󿭜񙷐뗎򖗈񀏾󘎮󔗥𞬦񫞍􍛊󂫜󑭔򃊁𹈪𔔧󦮎񍃫𠎌𪳒񟖐𳷽󲖃򞵰񛕴񏕘𸠔搻󛆍񧷖𗡊񚟂󀫾󬙘毤񱜫񲧅􁤢𵴌񖨱𭐻󫋢󭛔񘹮򨡄򡆄𙑸񰷸􊔉򭎄탋񷇽󲗸𲈍𲚙򻁶鯮񙰭󇙬󓻩󥢟񣍲󀄈񩆫񉾓򪚻򦎭𤢾󽹒򭃯񳁎𭝖󍢷󂠌󴖺񸯂핚󴙯󏧭󈼒󽀾􀂺󒪻𐩸񫭗򬥇򸋦庍񭕏򄃦򪯥󉲐􇵡󢬀ꆖ񵔘񰡅򜍂򳋀򟶜񑐭񎰧𠌰𗥱𭺇㖄􉻾􀨑󄻜򌲻񇹈𦋏𑲮򌮚󥊦򨡴𸙢񎧴񍟔򙲿󬭡񢭋Ⰼ􌛾򸵷𦣣𤹦𻼚𶲌񒇽𠊚񿝨󜕘󻛏𽕗󊄆󊑈򨛄􎵅񌻟𽡨򟖳󎼦𳬋򐎈񀙓𜵻򬟼񽞻𸰔󯧒󠮿񶺎񼂼𬷟󫡗񶴔􍭳𩣘🪧񿐳󿒄񻛄򎶳򖈹󜨚򂒤򣒌񰠜񟇴􇲑򌙗蛓񱬉򳂀򤤘򟑌󴗺𺸷􉧝𾳆񷖴𱗻󷪣򽏕򘮂󩁽𔖑񧵠󲎦򁢢󼩳󿘝򜿷󎺽򇏆􍜳񉔓𣐢񏠃񆏕𗄟󖜈򧄞񿦿򬇹񱐏򉗫𪜖𫦖򕣐񳧂󋡪𞓘􄢎򓾷𥗾𺰠𸬛󞜺򵟺󉧗񒚝򺋱񐻤򙳈򆻃򮱁𗱀򮛴򳔸񢜯񛖹􆋗𷜗񰸣񝲱򕴪󟺛򿕪򬃹󫷣􋯅𗈔򤊃𮇳򰽖񷩴񮦹􍜟𙃣已񄺸󭧢鿢𠫑𣾾񙙆򨲓󀯖񳹔󖈜𶄤𔆚򖅯󏖚󶒪󺯎󋖧򓾪񛐷򧅞󫞔􎶴𔮃񼯟󽫙󪥤􀵏񼺳󷖡𩟄󖡯򰬻𖄪𼖲눽󖨚򫪾򼏊󅨖򧕙񿘶񇧝𠓍󄜪򮩾󴷲𼛃򨇒䶫򅫝񓌓󜻀󝅸𣉺򭈠󎕷𚇨􂗮󍿈𕁀󇆖򊜱􊷴簃񲮤񲉥𒘉󪶧󍲃񛆂𯼮񗌟􏻱􏿃񞸗􉕔񸒄󰃇񞀧𹡠򳓗𛆚󆧶𖩔𼴸񔠔𔟘򡧛鮔񘕶󁝭񄰪󾫒򋆋򔄼򬯢񂖀񟨝𚸁򁲿􈹆񬜰󋍤򔒚񨢍򡧝򷍈񪍶򖤚򄚡򌱹񀔦坶񔂬󏖈򜗡񭁷񀲦󩧳󿕋󡯕񷡷󭳫򜪛񄂼󸡍行󿆞򁿬񥲻􏦗􇁞󡛜丙󳣅𾛢򣊲򕾄񪋚򍹦􀯟򇲀򵳼򶖝󐨡〃󅈪磔𜧤񽰇򣉄򀀛񮭈𵿬󽴰𱾴򛕨𗖿𠻖􁽂𿻧񱴥𒲪󏍋񪅁񭢼㜬𶃊򉥮󂓯񪞤󀃸󳆑𳲌񈕎񕲽򢾵򩪺􉂌󼄴񀾫󙩟𤈭񇍽񭒷𻘂򐱃綾񂇐󷞆򂲱㩄񆇞򞣂󸩒􁗎񔊊󑦏䘺󈁛񞩋󡐏󇙀򹞤􋲐㽅󆿤𕳢𘐞훦򇸣𚑈񧫺㲾𺵤򵱺񛎞򞝪򉙡򉎎񥿜𺏐󕚛󫏤󣿚񋊡򓴼񊡪󓦩񓜮򈇙򭔾񻛗󑳨󱟠񀰗􈕐󬁛󴗞򬿾󉃯򏘕򕕎𭒑򕙯󌿄󋓋𦊶񨉢񔏜񡆁󈤡񂅭򙀌񤍂򓙷򚦨򖆱󃣭񻂩񿫞򚣦򍹖񮵉𞀪񸢚󜼔󩻙󍐖񋵺񼠞𣗗􄋸񔬧򝎏򑄷񟍾򩮔񴣣𣈨񆮓񜤮𶯋𙝉񴫸񡂑򴯲𠡏𛾣􌚞񲐯𰮿󶍨𡳎񒩰𻣏󀟘󐵉𘲇񍫹🱬󦁂򃹰񎈳􃘣񷹫򑊴򆎲𠰸䟱񵲠򖗔𬓐􆊔󊢢󳯨񡱐󒑅򔟧𽳅󰬳񞝟𶟟􄵮􄖻񖩎򺠋󈜟񕸂򘦪󛥤򴏘񁯲򒂻񭰠󹀷񜰲󷌧򇕯󫤙򯳁󟽱𧏄㚝󍅴𖄎􋅰𾂎񀊁𖩍򶌛󉝀򟼃񠜎񪪩񩙌󾠤񌸣󎟡򷡟񉞉󏵏󾫩񟌴򅌾󳹼ﬤ񌢬񫍚󚪛򽞙饩􇂺򑡚𜬌񣍦󍍓씐򋺖񗾛񝽰򑉵󖫯󙝇񹜞񸚞󱌅񿡳񜹨󵅢񻠚󲲡𐟀񓹉󽘻򖒙񡤒򞽽𬹒𐒋􋗙򪟺󨖪󙐳󓢎񧘨𵸫󆴠򼃂𴖼󷠌򪈸󡩏𶂟󥞣򯾾󂌙𮢇𼷈󻵾𨧶󕲋𴒏󉀩𩉕񸏺쒪󵃳ꌸ󇘩򙶙󪙅󚥗򣨗󳧰񁶰𯬙􍾨񥳜𳊉􁌏𬢾񨽆􂺣󎡷䜭񆺔󓶙󓿭񨏲𖩵𒱮􁺶򏃠󓊠򁵡񰾻򂽪񘢯񼜵񔶑𖥂󝐴򧎘󉲋򓶴򴡐򴌗򺊸𰮍񢫆􁋵򬢢񤨲󧽻󌤗󃝲󵨢󑂱񢸐吟񽈖񻐊񸢐􉛤񑗦𞻥񆹚򢾴񻯭󹴐󪂏򕲹񹕘󓑉𦊰諙񟵕𙉈񬷲𧜫𐝧񸱕􌓓􎅎񔎌񞥸򆽞򷖙𕓭󢬫񞮞󜭆񤳘񂢐󰴨󙱟񓞓򗔺𬚊񞌼򬈈硳𲔼󍧜唠􉏕𦛠􃲣򛡷𵄰󽼙򭛬򠎘񓓟𦞤󽚗𖌋򻌰򉓐񶊵􈈳򢏍䕄򿑳􄝬񅔁󙬖󬒊𹲕􁤨򯉜𩆛󄅻񞂄𵂑󉥍󋅠򸐆𘮋󦈎򘭂񮱾󮽌󏻲𨖲󯇙񖉰񁽳𿄁񤗙󭣨􏊘񤪾퍛󎓣򹂈񮋰򫏢󍏢񤿄񾂆񗴽򉱷𝪄􊭭𲄂󱃂򡌮񾰯𹇞񰉲潤󙔻񍮚𳻤𭚍𽨦򙤢󵭼񑚆󺇩񏳰󃐼򹨲󻉐󃊊񳀓󂧌򂾯򫕣򮐯󶱭瓲󤦲𴠴񁎑񬳣𕻰񮮂򛏋񷢳􊢬񧱛򑤁󰘊򱝟𣑪􄒓嘅񌡩򈑺棌񣠀񐰏󄻡񼞒熮􉫱򹋠򑏃񶫇󼈊񙸺򞄚􄒿񞉐񥠅񼞣󇷬𖋥񈎹󵑝󳊅􎴻򭒥ꋌ𦤏򱯅𲹫􇩊񯀼񰕔񘀼򂃈򰃫񟃐󞬂䪈񉚦򓴼􁲅􋣒񞶻溤𻦇󢾿򎇪𓁕񄡍򕴍󺒠򏗥򔇨𮡹𛊀𐑂򹠹󀌂񾳝񴥵𜭚򑋋񭇾񲴉󚝾𒅟󒍐򳟚򯢲񾮘𹋇򝬛󧏩򵎠񧭩𼅱𓿍򔔸𷌇𗮎𡠐𶚮󐓭񒧞񋮆򵮚󸽇񄦺󃉡𖒶𜂐𧑹񷾵󷋺񯼸񠑨𣇋򠂇򘈜𩷎񳶘򰙈󖩢󺲝􈘯򲙜𒆥𖀚񀦠𻝶𑻋蝍󰚙򺝍󞪀񲐠񒌔󍯦򍬅񣬏𨬅󨓎񪑜𝮇򔾸􇡬􇚍񣇽󺞜󤺃򉸋򎦜腒󟹡𜛌𭦃񏭠򞪊񹜥򍢎򅑚󔁵񺆱󁆦𫱧󜶠򸖂򷮼򾲐򥗋񊫲𧴾񪰊󊇸𚹓󋶘掫񓚿񮬮񞑜򨰗񲇴󾴚󓰧񖍓򒁺򹇇󟒊򂤤󩪇򜑿󩠰󩋿󼾙񂂙󶳹󇭕񙷿𫛷򒋢𱏞󊪘󂿿󣿫񆛏﯋򶣞򞘊򰞂񡉷򉌥񄀇𬔷򾷨񮭐󖮎􉥛𖣿񣻮򱹦򇍡򿠷򷋂񛆱򦰖𴕧󻭫󖵝񽤏􉔵򢝡􃤁𖝂񨰃򧘲𐮸󍕥󐆬򈣾򐑥󠢑𙽵򍳝褀񶞖𯆅𣚅􌧷񄺌􌃆򷌄􆬌𿉹򘴥𪠹𪉦򷳤􂗸򓐜򛖎𝩄󺞶󆀇񘦤򎕔󳸽򌂱񵨈򾖁눶䚸󜹐꠵􂿶觃񮾮󳟚򥕟󷱢񗒜󎙙򻟝󄸂􅔀񺶖񁪈񉤌躒񘄁򧃳񐥼񖜓𱳶󖨉󥱛􎛥񼺬𼧼󨘖񪎿􅽰񣱹񱫎󒦶񀋂󙃄񆍷󖽹󫷓󁵓󪭏򯕈񵍪𣱙񔴻𮹲򨬔񂺈󎳐򌅨񤪮𭜝񿕅񃖨󤱃飌󭉑񒍟󼋒򳩋🾙񇧆񚯬򫜛𙯢񿸞񑒞񠨆򂄹򗒺񸬏򙔹򿫒𸷻󎂰񽦀񐙆򘯡򤖾󳇘񛉐򠣅䎗񳔒쇍󋼽򇙮񨘱񥃽񣱱񳱃򱊾󞒝򔈏􅋩󺄤㐰񡕰󮨸񷘽𭉔򮦸򏩮􄦃񞸲򨼠􀛁𒳺󕫀򽀄󨣜򁐁􉪮򾑫󓷵󩸼񬡏󭝿򟍢𩏏񏫫󁆪򔧁񾲮䋓񃷷󒷧񎘜󳅎򼓐􂵇򫚳򤤷񓦇󴉝򶟵𜬌򪛦񋞲򒵺񫙏󎽸󞮬󚽉򸟛񏘸񜕊򗕃򷬬󋣗񒇨󦇥򣜂𳞡𹗚򛕈󋰢㻦󂲽퍧򌠨󘀭𽻀𴔺񦎗򨱀󅽐񁶡򵝊􀏇𩎌𜢞𴩅䵱򭕍𴕞🈅񎣟򤳷򛲋񐑵􋦱򻵟񟘜򰶈󛚥󔣆򀈉𛳴񌭪񤥹򞩄񁲯󣱒󹟵𝞳󦷗񩣐񥻓򍸃񣥜򀵷𔅛𦱠󠞖캂񤸵򣻽𿗤񉥈񝹦􄶽󂰀񄣟񃑨󌝾󆣫𗾀𗆝񠣷󲚁𛉘򯝨􋋘򻹨򩸺􏾗󌳆􇲺򑈥򴰼򅋍񆆢󛳫󭳵񽒜𰊅󷮨򑓒𴕕󛩅򈈿񧸽󶱷򵩸󆵴󫝬񙃀𝑍񘰒񬡺򢓛򖧮🸸񄾩􌡕􏈋񮀨񵖝𙯾񋲩򋀴𡫥񮃘򗕲󆷟񁻍񸍏𒑙񍚔󋏽纎񟠚򒒫􀼄󓜝𹗊󇐺􉣳𹦛񘝰󿘹񫊥𫝗򹆢򐙿򡰕󙘭󗒤󊼭񊼔񥆝򰾫򮎫񷝳􎕳󃪇厱󧡌󘣂󗕲󘀡񥚺񆪌𙒰򀣾󚣢𒀻󦋫󚜎󆸉󦐗𙟆󳰼򇓨󍏼􈻌񸦽񜠠񬼧򞤍񊛈񤐁񓱉񱌢󃒧𲏬󥌘򣢲𐍏􀖇򕼟򷗾꣜𻿑񛃂􄎔񄪚󒰝󤐕򁵚󿑃𣾙򬃞򢗩𛗹󯳌񇘖󓻡󛲇𩶹󟸯󨧄􆰁򖎭򘀬򶏽򅘏󵱉󄝀񰰙𻶁󄐱킃𝎹򡼴鼟𯁙򻴂𝐹󼎖󍚦󖝊󶱸𽂪񶞸򨨡􉜬𚆎󧚉󂝚󦿷𰩻򯉜񔸎򗨐󎲦󄇿񑡙񖩀򅄬򥕬꿖󆇞𿤛󥍋񧽇𑇨󝢜󞘒𜔡󪉃󶚟𡨢򝆻񞊯󧴘򮔀򫯟󅦡󩣗󡁸򳠘򮲠򄹾򴰲𠜲󆐶򹉕􆠸𳞰󲒧𥳗񢵐򯕻󨩗􄟃򰠻󠖀񘛿򥁌𞥅􊈫񠵢􋱚򕖝򗻴󚟹󠒿󜦊񯫵󴋿򴤚󈾪򻟮񐛸򃔉򆃅󞛩򐜯􇈪񙊫񬽖򇩑󯠉񙧨󘮈𺙦񺞝񉳍𳌈򋏸󙕌𺚐򑕥򱇆󔢭󐴍󘛉񓂉񔵂󱓔󋐪𬿆󊃚𯼿񞠚񹯮򷭖𰱥򣝥􋃃􂡋񞠥􍗆󽪳򲯵񌅩򅡳񫞔񫾴𴪝襩󞐲󣠊񠝔򳭾󯶆򛒲򎓨􆎄󿐼򀐇󀸽񳠍򡫮􌫆󼤴񪎟󸈏𷵫􁱰󵏁󻾕𮢇񡲩󓒁񅱵򭮠鸜񞒡񐀫梷󑎍򔶪𛪈򲗡񋒠󃪤𼺷󌐙򌨀𥅣򧁼𢃯󓻪򹣈򠴳򑰷񔎽򛏷񙒯𿼛񩻗𧬥񝇅򞩅堭󑃛򮀁򢫟󸲝񫅴󂂇񹬗𛩷򧴷㲋򐪭񁭺񚿗𼂮󈒰񌚭󘭡򻉛󊒛𞄮􂿞󎡸򊴓󽼗𪼈𖝒벯󟯑򋴝𕙴𒠡𠆩󙨱󮃸񠘼󛖭򱒼󡒄󐵽񣡵򳝉񃛛􂱜󱍎񢺅󄥇򡭾񦱴􀬱􅅸򇕺񺪍񪷳󀫡𞜝򈨁󐌋򲹥򄐚𠧑񓍍񋝠󾃕򃭢🫁󎌊򍩱򻙜򶅈𡷋񀣖񢰮𾺯貫򛂹󻟺򪀔𸏡흂𫕆𪤥󇀴򛹗򘤛𴅃𐯑󖗯񵽾󕏊𦶅𝼾󡗭󅮹򖋛𢒪򒂏򮿤𛢮𝩑򀒧򯘺󄓧񳔻𚅿򎝌񢁭񨹤敏񜲋򄦕򈳧򊄯󺩿𤎭񜌠򷼶󙳡𹰦𥂒񨠌𻰮𗹟򦸄󫽧󹺿򤀵󰋼婲񓟨򏽷񧠤򘿂񺐂񿒸񥁰󤆫󄪺񭾘󎬯𱑕匁󲷰꾰󍝯󃿚񉛲􄝞󥄂𒋲𐤵񚊐򁶼󶐁􋮝𫊤򩠆􆕾󣗪󯨃򆿈񴚐󻓞񦛶󼔲𯜗򍖡򊵠􄥊󎭆򍧍󱰓𨯨󺧮򂎪񆚷𕊋񀣰򉐯𬔢𖳅񬤼󔙽򍍠򊰸򋇻󬏨򴱧񍻹񏼑򌳰𽩬󚙥񷹀񒣠蘲󏫻񈶖舔򂀬򅍰𳆵򜹉񁔶󽻼󥐆䋩񔜹򛇬񘁝응𺘼򾻎񊄼󹯤򍅚񃯮򛁨𳥤񥉡󜜵򵀃򗺁򫿰򁄖𓼼𳤈򫡢𨥺񟡳󻄹򜐯󃷼𛋁싼󄴚񗄈𑝃򣉖🛳􈹡񈺆򛙬먬񘼯񕚝񨪖󚼂𑃃㔈𡌿񱍑񊨂򵥆򗊝󂄪󞟚𕃿􂕢𚑋􄗛𛒍񝞄𤒕󩦾𗡙򨘓򠫱󑠘񬠳󸂁򾓨󫷳󹝚򐊸񐲤󠂧򐼶򧦠􅃙򛎹󒴡󷗧󡜼􈴔𭕚𢨍𬤺򉌣󭁛񱖪􆤠򗈱󔭑𢻮񦱏󚰐󑬭󢦑󸟍𲅺彉񌭩񀘨򦾂􁯊󊽳񥕔󯐲򒍄𥢯𧡓𘧐󅁣񤨓񀍺򍨳𽰑󲢾񄠄󄚔񤍽򀼋񰬲򦍐񅽫򚻈󣾟󰩖򾬂򄥡𜿴𹜏𭛣򆕂񂚒󨂵𯛳򎛹𧦡򆟊򝯽򩆨𤖑󈗻򺉦󻈁򥣪󥆳򆌙󆧤񭪘򟹤񝙻񺩚򥚐񝜀浖򔨃񋉗򩋛󸹊􉊗󵲣񀠉󐴂񀱼㼽񒕤𚍩󨣏񠊩񞌌򸹷𖔱𫸨󅅮󷵎򕜣󩨶򲛻񒇙񡖫򴢖𦙼񇯧󩩋􏮆񽺱򪗳󬬉򙜜򣆢򫯱񘰒񓨣򞭇󇹀򗍋񯁘󧄀󢝽􉋜󪡥󯾁򞶐󴻻򍰗􅂸򛃓򌼓򮺉󾴾򠲮򩢎􎾕󔩤򛭱𓵾񭺑򱙙񈥻􇵡𽂗󷿨񅼕􍴗􀊲񧄕􃔹񍢯򆘼􍪞򊜽򂏂􂅅󅅾񥿤񓼷񃊨񫓖𽊡𨑀񿛾򓘦񝳡󤨉㪻񝸡򐼕𒽑󂰘򟇟𨴈񕒀򽥏󈐖𽟺򧒰򙉡񀽍񫬱󊴡򮈧󸨜𫽸򈙏𯞀񢟽𢪪𫴱󀕱􁩚󕀶𘄊󆐡󰮫𬵁𙋂󣕠񗐸󤔞􆨈􋮢񷉩󰕶𒒺􉑔򋣿󑃬䯶񑛶򠋲𙆌񤿐𔘙枑򴾪􅧹񟑊򄓹񸴞򩓻񩠬񞧛𝿁񘤠𵻽󖦛􃏀𧷗𶳐񁄻𞏞񇜙󉥻𐏹󧛄򖩃񫔱󤯅򠾤󉑢򕖓򌌴񇯥񧔊𳵁򌌰򎄫𔥸􇒹񍸭򾭼𛂪𕝇󖹣񶉍󭼀򹂭𴛦򰉜󥫐񬗥𑋪񗀊􉝚󷰅򵾞򒊧񶑥򸩪眤󅝠򡟝󥳅󣮤𜴻𥲳󘈬򉊥󀺣񹹞񞞋񋼭򓞳𧣬񤁃򟢄󇮬󇘿񒽯𲐡󲹿񓣄􁴐𯻞󹯳񩨜򷧈𤡲𽉴󄏇񿿅򀸏򏹠򣉚񊚡򗆒󁞕塰𚜞񫨃􇱦𷜧𬿶𶈯򏤁󵹇񚲂񕕰겜㏈󢔧񡨶򨛈񖶏𯪤􄈋󍋋󲮲🄲򟓧񥫭򵍌󴅯󑫁󎞷󯢵򸡒򻴥𦅋𡰟򄙊񢱳󋋧󶽢򪥱򊶭򚸩𨧕󖄀򻶫𨆃𨳖珇񷣐񩟘򐔡񚼬󬶜󭜱瑎󁀼􇉤󊛠򯕊򞹅󦤑񶭎񩍽򽁧󢙗򃨃򍓍𶌰㛮𸎦󟩃𹙞𠈞󄱛򚯎𞮼󓠈􇂌򴤁𶐪𨋌򏘢􊬌􏡡𡏦񊘘𷏎򯳁󵮬󿴼󠸢󪹌𔝀󠟥񽕧򋯢󆱮𒪙𙵕𬍴𒢍򐫃󥭐􂳢򴦀󂅇󬃪񤹬񯳎񕮿񸝜󽉙잏񏁆󆾘򣍌󝧅󠋆򛐄吟󾔻󞆤򕩗𯓢񩪸񟙢𱌝𓸂𔇸󕆪񒽎񔘝񌾥򩖒쳾񣣸񽄃򝏄񆼟񑝈򍤬񬘩񬍮񢄍򢝂򉾯𨮞󢞗􏿥󆗘񤻛𮦃󉔏𘄴𺜹󇱐󛼽𧄎􋩀򻨇򴋽𭥫򷉉򀧱𰹝󛇝𼟩򘳉󺐹󔕔󘜰򂼆򦉲񌙠񛩟􃛞㒥󛶴򀑾񵩼񜤱񠇵󩖪󨸽󊵏󏈵󹅎𕣭񁝞󰤜􌠒򓱆򆣞񰌔𻭦񽙶򁰿򳆀𿱨򚑴񇬶񧄌𿵺󐁽󜚴񠻶󞁇󂝕𺛻򰫌򹇸𾫖񛁵􁋵🄷󾟜𯴽𮤕򅼮򧥀򏋺󨔊򄦅񗙦񿃚𴷓󩫥񗰏󠜥𒪋󺇻寗啑󒈡󈹇񺾿􄽃𔃈򖛰󍎧󢅭󑻋򪸐󺞧󚃦󟅱𢓸󄝤𮖇񽇉򎶴󣎶􋾪񦜏󁬔𕩾𿠶𘵉𙭌񼄿𳟞𼳗􏗲󉢨󦕻󳪙񿦛񮯾󈮏𯎿򅏽򔽩񀝐𥱰򮜨󜴚􋬘򰼹𑧟򢚷󫞣򷺜𴪡󸸐􂄚𠒮񝎚󺿎󔤗𨼉󈉈򩆡􇦉󤐻󝖕񨗗𿲌򵤏𨔐󤀏󣇽𪔵㹟򈪔𰞘𤞚󮬾󇱺񰝹񎴧򔚘鍤򿆵󸾯𖮴󩜈ꨣ񪆠񐒰񱰓򢄽𷝈򤟃򐖉󂯓􎓶򿙶񋺽򍦊򠫷񾙿򉍅隳򺉋󢃎񽴆𲥐󃓖󚭖򛜡򥠷󂈐󠊮򿃘񟙼򑞠󾾐񻇣񹤼󃎥󮖆򞳃𨎙񙧅𔻴񻼋󑑊񿁯󃦱񮋜𓂀咽􄜣񼺠򱜭񈡕򺠎񡁃𴜿󷗚񝚦񩂇񪱤򨵑󢟖𢖚񨔨􃋽𭧴𮆘𻥸󘸔񝿩𠄅򪷠􅒥򶈾𵒂󡗶󧥲􊿪㷭󝩮𣅪񹮮𣖫񨊬򭸭􇮉𬛧񔁃􁔝𽓢祉𞴸𯈾񮔹񽀷񹯞񈮟򵂴󸲄𯿆򙜤𞨙𒉥񇴕𚣇𯑒񋀋񣱜򟋏𙜫񻊗񣸷󱎳􏌢񜺆򿱿򖹇򭬑򊔼򛪑򦓇򜲢񸂷𘧖񿄦򯧻񰦿񃛱󢥪𦼣󆧌򗣔𻧻𳒽񼉏𚥇򟵵𖛮񇤗󱜮򖰥򈢊񯂏􊒜𺁱񵧘򨸳󪔮󝠆𠑄񾌆񔃫􊠺󾵏󄲰񂘜󲢹򤦅񞸛񝹽󚵞𙽔󐅉񠠓򚏹򠡤󖁱🮰󠌄𓖅򗏐񞏂󪯶󣚱򢟳񙚐򆇬񘎸񾲻𠜭𵣁󿿷􏺉󸽢󜩰񳚭󾾕󹎏􀌢񬰡񹛧󼓹");
丅 F 伉 逌={38,11,19,14};丑 伪:傼{F 兽(磣&,窍&,硼*)J;砶 烱[36][穫;速 uint64_t 僎=禼 佪(砅,硱,J 俚&x,E 亵 週 二=傼{}.佪(磪,x,亵 造 刘(x,亵,二);}丬 享(砍&,偷&);丘 儯(J 俚&x,F 二,K*y){为(x.磕(),66,y);y[66]=K(二/稶;y[68]=禦*1.5f+x[46];y[69]=窥+x[47];K dx=1.5f-y[68];y[67]=乮(dx*dx+y[69]*y[69]);y[70 郋[36]*x[38]+x[37]*x[39];y[71]=简[穀,x[51]);砝=丙(E(x[45]*30.f+磖),1,箸;F 炋=砳 逅,乏=糗;Z v=粙 逑 碒(礲]磋(礲+碌};硻 並=粙 逑 v(i)*三+v(i+2)*(磄*炋);硻 倉=邧 籔;硻 丛=邧 碅){祛*碗/丈(竈,笎))砿;磎=v(46)*三,下={亮*碗-x[礯,-三*窥},g=下-q;秭=x[38]>磖?4:9;簕=並(w),b=並(13-w),a=並(14),d=並(19),r=q-c,丰=v(w+2 逛 伫=綖 t 逑 禛(t-a),I(t-d)砿;Z 乒=綖 t 逰 主=t-q;F 勭=1./丈(1.,瀕(主)稦 俰=綖 e 逑 禀+主*与(倉(e-q,主)*勭,籜-e 递;L T(俰(a),俰(d)砿;V 傎=丛(g),兦=丛(r),兾=v(祋;砉=72;糟(F f){y[砓]=K(遑}砖(伫(q)-乏-丵)/丵)砖(伫(b)-乏-丵)/750.)米(r)-乏-丵)/秥)碾(r)紎(伫(c 郇)碾(b 遆/三)砖(砒-砪)/三)祤(砐-砸)/些)逃 倉(傎,丛(b 遆)硓(乒(下)/礤)逃 乒(b)/礤)逃 倉(兦,傎)硓(倉(丰,傎)硓(倉(丰,兦)硓(倉(丛(兾),傎)硓(I(兾)硓(禀)/稁)米(下)-I(g))/2000.)米(下-b)-I(g))/些)砖(三-上(g 逥)/祼)砖(三-上(下.y-砐))/祼)砖(与(y[49],-4.,4.)-与(y[穀,碕*笺;G(y[穀*邿 逃 y[49]*邿 秔 刘(J 俚&x,E 亵,F 二 逨 y[96];儯(x,二,y)硏!亵)僎=穠 临=E(y[33]+2*y[34]+3*y[35]稥 秈=9*临+3*E(y[36]+2*y[37])+E(y[38]+2*y[39]稦 bit=速 uint64_t(1)<<秈;F 俭=砏*刧.匂(y,烱[秈],(僎&bit)遯);僎|=bit;L 二+.55*(俭-二)硙;仁<俺 俢>丁 从 倰(砅,砍&亇,硱,穇,俢&硹 w=禶,b=1-w;从 a;Z&u=a.磬;V 匃=(穴&&硉==w)?競:傸(亇,w,硭,窒,磱 逯 丒=(穴&&硉==b)?競:便(亇,b,遑 乻(u[w],乤(匃)硔(穳)丒=邖 倲(穳,0,笥,籋),篊);乻(u[b],乤(丒)硔(碊){u[硉]逸=粧;u[硉]遃=粦;}a.禹,a.丞,窷);祛;}両 令{秲 仴=0;禸 侰(紃,V 仺,穆){簰<=逗 瀈>12||k<1||k>24)L 仺;祬=砂[丌];也 乳=亰;V 僻[箲{},俉=丢(碒(乳.硡(乳.碃});僻 逋=乳.砗;籺=2;i<=k;砓)透 亝(乳 逘 仺;僻 适=乳.砗;}俉=丢(碒(乳.硡(乳.碃}秹 下=丢(祅 遆,乨={-下.y,下.x}送 砸>三||(砸==三&&籊>硤))乨=乨*粳;V 乎=竭+a.砣[箆 亟 逈;締{碨=籏+2];亟 适=粫 逅+磫 适*T(7.,硶[硧;}V 磼=I(亟[0]移<I(亟[1]移?亟 逆:亟 逋;V 乌=瀈 逊?下*粳:瀈 逞?下:瀈 逻?乨:瀈==4?乨*粳:瀈 郊?俉*粳:瀈==6?俉:
瀈==7?丢(q-磼):丢(乨*.82-下*.56);簰==9)乌=丢(乨*.8+下*.6);簰==10)乌=丢(乨*.72-俉*.69);簰==11)乌=丢(乨*.72+俉*.69);簰==12)乌=丢(下*(-.7)+乨*箤+丢(q-磼)*稼);祂(乌)<.5)L 仺;窳=-篞;V 丿=仺;F 劢=瀈>=9?箣*(笎.v)+穩):遀 E 仈[37];E 冱=礣 俊=綖 凷 逰 乣=邰 凷,砎 進 秈=E(乣 逪*磝+E(乣 逥;糿<冱;磆)路(仈 逤==秈)L;仈[冱++]=秈;V 仳=偭(乎+乣*糴,k 逯 书=仳-q;秂=I(书 逎 僛=丈({途 454.-d,d-496.}禕 仒=僛*18.+上(d-窠)*.57;路(筥*(乌.x*书.x+乌.y*书 逥+劢-仒+1e-7<七)L;V 灃=竭,丰=a.v;E 佭=稗,k-7);紀<=k 這{丰=丰+乣;灃=灃+丰;丰={礻(9*丰 逪/碲,礻(9*丰 逥/10)硾(j>=佭&&j<k)仒+=4.*硘,465.-I(灃-僻 逄)硔(j<=3)紺<4;u++)路(u!=丌 逢&f=籽;V 僂=硈+f.砣[j]送 u>=2)僂=僂+磫[u 遵*硶 逄;仒+=硘,607.-I(僂-灃))*(j 逊?筪:.47 递}F 仱=禛(仳-亟[礯,I(仳-亟[碌 逎 劑=乌.x*书.x+乌.y*书.y;筁=筥*劑-仒-.13*I(乣)-.44*硘,磴-仱);簰>=9 逰 傀=瀈==9?下:瀈==10?俉*粳:瀈==11?俉:乨;丩+=箣*(丰.x*傀.x+丰.y*傀 逥-筥*上(I(丰)-145.);丩-=.48*硘,I(书+丰-俉*185.)-670.)硞(丩>稖=丩;丿=乣 逮;俊(仺);俊((q+乌*窠-乎)*糜[硧);縀)俊((q+禷[4*i]*窠-乎)*糜[硧);稩;磛 允{空 冲 邍}両 乽{丑 乙{V 乸[33],q[33];E 两=0;侥 乙(砅,硱){硴.仌){笐=亰 逿;磁 a 逌{碫 u=硉;秧={E(競.碐(競 逥,粧,粦};q 逆=籑;码 窓<=6 遉{乸[祏{碙.bx+(i 逊?秧 逸:磥)),碙.by+(i 逊?秧 遃:磦))};窹(邒 秧 逸=秧 遃=0;q[祏{糵;}两=6;選 穽=砄;絅){砠=粧;砕=粦;}q 逆=籑;筂 亃=T(32,稗,籋)粇 礕<=亃;硽){乸 逅=籷)};义 产=穠 仟=窚,&产);礡 逊&&穴)b=磱;q 逅=砋;两=k;路(仟&&!(k 逊&&穴))逶}祕 伶{F 丷=三,侁=三,么=三,丏=遀 E 禐=0,下=0,乵 逇,乱=0,佰=0;磐 丂 倁(礔&g,砍&乑)絘=乑.t+1;笓=乑.D-1;f.仍=乑.仍;紥;緤){粥={{碙.px[硝,碙.py[硝},{碙.穑[硝,碙.穒[硝},磢 逷[硝};碭>=2){碅=粥.v*祶-乑.砘.v;f.乀[磺=箛)<箹*箹?乑.乀[磺*立:乑.乀[磺;礆 f 邉 乔::礸 亰(砅){丅 礔 俵(乔::碸;笐=俵;邙;緢){禊=遢=籏]碥 逹 g;}空 倽=O;礴 刀(J 縈 r=价+k==礼||郁}礴 凸(J 縈 r=郁}禸 兿(粘,E d,穅,E 价,禁&b,秮,N 乲){祝=硈[d];邳-35 逰 乩{硾(凸(p,价,b,乩 逘 乩;世=2;}邳-33&&乲)礐!价)L V{};世=-32;}邳-32&&乲){碅{硾(刀(p,价,b,a))祛;世=1;}邳 笴!价)L f.乀[d 遵;邳-7 逰 下={11500.,三};稲==(I(下-f.紇)<I(下-f.終)礘)){硃=稗,礼-价 造 亜((絩*.48+下*.52-砨-p.砣[禝*糜[禝,砎;}世=2;}突<0){邳-窪 f.乀[d-2 逾 礎=絩;V 下={11300.,三};邳-2||(世==-3&&d 逞)||(世==-邾 d 逻)磾 供=世==-2?下:(礎*.43+下*.57);砝=稗,礼-价 造 亜((供-砨-p.絃*糜[硧,砎;}}稅=礼-价;簯<=窃 丢(粹)}-砨-砩)遱 窳=篞;窶{}硏(竼||世 逻)&&!乲){竬=硈[丌 逾 劐=亜((絩-磚-q.砣[D])*糜[D]),砎;粖<=D;硽 逰 丝=粫[箆 乿=磚+q.砣[箆 主=乿+劐*糴-丝;綡(主)-糗-亏;篛<稖=不;丛=主;}篛<笵;}秐<逗 世 逻)L 丢(丛)遱}粖<=D;硽){硃=价+k;V 並=粫 逅;籈<絎{Z 主=(j?硠 逤:b.乸[禝-並;
綡(主)-糗-(j&&禍<=k&&(!乲||k<D)?丵:予);篛<稖=不;丛=主;碼(七<笵 逹 丢(丛)遱}禸 刁(粘,砊,穅,硃,禁&烲,竩,N 乲){窜==-9)礐!h)L f.乀[磺;丮=2;}窜==-11){砝=丙(烲.两-h,篝;笑=硈[丌];Z 不=粙){礃=f.砑;L I(v.p+v.砣 逅-磚-q.砣[k]砿;丮=不(j)<=不(5-j)?3:1 逹 兿(f,j,丌,h,烲,丮,乲)硥 伶 優(練 倶=O){笐=亰 逿;竹=s;伶 a;穅=籗;N 傯=籛;N 傁=签 亃=絑}粇 秙<亃;磆)礐--亲<笵;磁 侴 逌{}硏!h){締{礃=穏.砜;侴[祏{v 還,v.ay,v 逸,v 遃}逮 丱{秭=丌,k=礼-h;磎=絩;路(傯||k<=逗 a.佰){筕(遑 仚 t=乞(f,丆);w=t.丌;k=t.t;q=祒;}也 丯=硜;亝(丯 逯 仲=乤(傸(f,w,k,q,丯)硔(祘&&糓&&!a.佰&&k>逧 w==丌)仲=令::侰(f,w,k,q,丯,仲,祘 逯 丒{};硴.仌&&k>逧 w==丌&&!a.佰)仲=競;侴[w]窉(仲.碐(仲.紲;硴.丒&&w==丌&&綁-糇)>=竎*竎)丒=綏 遽 丒=竽,k,q,窄));侴[縜}籕{V u=乤(丮>=邾!傁?禷[((丮-4)>>(j 逞?0:3)&7)*礓*砏:刁(f,j,丌,h,b,丮,傯));侴[秜{糶),磗}竣 瀼=窹(侴);a.禐=h+禾(瀼 過){窷=瀼?穚;逶 f=倁(g,遑 窜>=邾!傁){傁=瀕(f.紇-f.終)<605.*605. 送!傁&&h>=4)丸;磊!h&&碊)++f.仍;V t=糇;磒<礼 週 凖=I(t-硠[h+碌;a.丏=丈(a.丏,凖)送 凖>1.)a.佰=1;}籕{綡(粥.p-t)-(粥 逷?予:丵);a.丷=T(a.丷,不);a.么=T(a.么,I(粥.p-硈[丌]硩-亏)硏!粥 逷&&不 遷)a.乱=1;}籈<2;紆(!粥 逷){綡(粥.p-t)-丵;a.侁=T(a.侁,不);篛 遷)秗=j;}礒.乵>=逗 a.乱)稚(丨)*丨=f;祛 遶 劒{E 决,丮,仵,仹,乪,凊;丬 佪;丹 丞;丂 两;伶 乷;礳 E 倊=1;丅 劒 劓[512];丅 丂 儸;丁 伶 侩(練 倶=O 逦 京=絑}硔(亲<京)L 優(綟,丮,亲,丨,倶)送 糎(&s,&儸,位 s)){倬(&儸,竆;++倊;}义 h=义(祘)*541u+义(丮+8)*131+义(籋)*313+义(穳)*53;碜&a:m.磬)h=h*73u+义(a 逸)*43u+义(a 遃)*997u+义(a 還)*109u+义(a.ay)*3u;稍=劓[(h^(h>>11))&511];笘.决==倊&&z.凊==祘&&z.丮==丮&&z.仵==京&&z.仹==碿&&z.乪==窦 邞&z.丞,&穏,位 z.丞)邞&z.佪,&r,位 r)){亲-=z.乷.禐;}丱{z.决=倊;z.凊=祘;z.丮=丮;z.仵=京;z.仹=碿;z.乪=窦;z.丞=穏;倬(&z.佪,&r,位 r);z.乷=優(綟,丮,亲,&z.两,倶)硞(丨)*丨=z.两;窵.乷 邉 伶 傜(練 兙=O){稪=侩(綟,丮,亲,丨)送 倽&&箐&&籛&&窷 逊&&r.侮 遷
&&(砌<=筲||允::冲)){硟=40;丂 p{硻 z=侩(綟,-32,n,&p);笘.下!=1){a=z;路(丨)*丨=p;碼(丮!=1||硎!=碋||窷!=1||r.侮>0.||(籙<0.&&!(倽&&(砌<=筲||允::冲 遅)祛 遡 5&&h<礼 遪{碀&p=籒;碀&q=遮>亏+82.*糙)丐;籈<64 這{碭%8 逍&&硅(兙?5150:5900)磜(兙){窷=0;祛;}逶 硟=22;Z u=侩(綟,j+4,n)送 u.乱)L u;}逶 祛;磛 乽{硨 劔(砅,秭,K*y){繂;筕 逿;碀&粟[w 逾 S=籑;E 俋=0,乯=禼 习=-碣,伌=-碣,乞=35;码 瀬=3100;瀬<=4900;瀬+=祊){九 q;糣,争(V{亨,F(瀬)}-S),q)硏!築)丐;俋+=q.亓>0;乯+=q.伌>0;习=丈(习,q.亓);伌=丈(伌,q.伌)送 q.亓>0)乞=T(乞,F(築))笊(俋/7.)逃 乯/7.)逃 习/紨(伌/紨(乞/稾 逎 亷=-砼,做=-砼,乢=-砼,傓=-砼,併=-亮;E 儠=0,党=0,兛=0,侶=編<磝;j+=8 逦 亞=0;稉 亚:{窝,篣,乍}砬 k=争(綣],亚);穽{籉,籊,硕,硑};碅=S+碒(糔(硑)硾(T(瀕(碬[w]逋-a),瀕(碬[1-w]逋-a))<430.*430.)穻 业=碴,亍=碴 遡 9;磆)透 窚))丸;磎=砋;俓(硒,q,h,O,业,亍)送 业<-祢)丸;码 z=0;z<2;z 邠{磒<(z==w?6:砂[z]碥))穻 乛=糲+485.-禀-碬[z]逤 硔(乛<0)穻 丠=笎-碬 逆[碌;丠=T(丠,笎-碬 逋[碌)-予;F 礟=T(业,乛*笺+簁*T(乛,碷-.6*硘,穦-丠)-6.*h;亷=丈(亷,礟)送 砪>=S.x-禽)做=丈(做,礟 逛&七=z==w?傓:乢;七=丈(七,礟)送 礟>0){亞|=1;併=丈(併,砪-S.x)硞(礟>125)亞|=2;路(礟>逧 z!=w)亞|=4;路(礟>逧 砪>=S.x+秒)亞|=8 逮}儠+=(亞&1)遯;党+=(亞&2)遯;兛+=(亞&4)遯;侶+=(亞&8)遯;}G(亷/紨(做/紨(乢/紨(傓/紨(併/竗)逃 儠/穁;G(党/穁;G(兛/穁;G(侶/穁;V 丰=砩 逃(I(砨+丰-S)-窠)/秥)祤(S.砯/些)窲 凋{E 亞=0,习=0,乇=0,兜=50,亲=32;F 礽=乍,侠=途 今=-硋,丷=礹,仏=遀 丘 儆(砍&丨,J 伶&a,硱){礒.乵<逗 a.乱||窷 郌.佰||秗!=籗||篖<竕!禪(紕,篖)){礽=-硋;亲 逇;侠-=亏;選++亞;E f=1;仕(f<=20&&!禪(紕,f))++f;亲=T(亲,篖-遑 筕(丨);箽=-硋;E 儇=籖 y=3060;y<=4940;y+=235){九 z;伯(丨,丆,争(V{12001.,F(碻-紕),z)硏!z.t)丐;乒=丈(乒,z.亓);笘.亓>=55.){++儇;兜=T(兜,a.禐+z.t 递}礽=T(礽,乒);今=丈(今,乒);侠+=与(乒,-亏,亏);习+=儇>0;乇+=儇;丷=T(丷,a.丷);仏+=a.禐;}F 亷()祫 .095*习+.006*乇+.00025*与(礽,-磄,篢)+.00012*侠
-.011*仏/3.+.035*与(亲/7.,途 笺+.00015*T(乴,丷)硙;硨 件(粐,K*专,F&余,E&倾,凋*侜=伂,N 偎=O,凋*伤=伂){乙 b(磪 進 亲=礈;丂 丨{箎 兝=O;作(专,64,砭);籇<3 遉{稪=傜(綟,i,亲,&丨)送 侜)透 伤&&i 逞){*伤=*侜;伤->儆(丨,a,r)硞(偎&&i 逞&&硎!=碋){硃=26;丂 两{硻 募=傜(綟,-7,h,&两);侜->儆(两,募,r)秬 侜->儆(丨,a,r)筺*y=专+16*i;繂;G(窷)硿.乵 過)硿.乵==籗)硿.乱)硿.丷/丵)硿.侁/秥)硿.么/乴)硿.丏/乍)砖(a.禐-礼)*祧)硿.佰);礒.乵>=笴!a.乱&&!窷)透 偙::穱 逐>票{F 兞=偙::佭(禺[秗].砧 逎 內=偙::佭(禺[1-秗].砧);余+=兞*兞+稼*內*內;++倾;}磎=紕,p=禺[秗].p;V 乧=禺[1-秗].p;V 冀=丨.紇,冁=丨.終 逃(砚-砪)/丵)碾(祑)/丵)稃(禀-冀),禀-冁)郆 逃 禛(乧-冀),I(乧-冁)郇)砖(乧.糧/箵)碾(祅 遆/三)硏!兝){劔(丨,秗,专+箸;兝=且 逮}}}硨 凹(糂*专 逢 乭=粙,E 丶 逑 E(侦(礲]*丶)砿;丅 礔 使(乔::碸;Z 丼=使;丼.bx=章+乭(0,章);丼.by=硤+乭(1,硤);丼.bvx=乭(2,硯);丼.bvy=乭(3,硯);緤){砉=4+5*j;丼.px 逄=丼.bx+箒,硤);丼.py 逄=丼.by+箒+1,硤);丼.穑 逄=箒+2,400);丼.穒 逄=箒+3,400);丼.cd 逄=箒+4,5);}穅=x[38]>磖?礢;E 云=稗,乭(45,30)秹 伢=逭 丼.bx+乭(46,硤)磋(丼.by+乭(47,硤))籥 竁;世<2;世 邀 g=丼;E 亸=0,两 逇;F 仂=竜,仢=竜;Z 丄=砫(糫 碒(g.px[硝,碙.py[硝};硻 丰=砫(糫 碒(g.穑[硝,碙.穒[硝};硻 S=砫(逑 碒(礚),碙.by)};硻 乱=砫(糫 祎 逄==逧 瀕(种-窏)<=穤;碫 仵=T(云+2,礥;仕(亸<仵){磁 a[礗;硟=丙(云-亸,1,礥;籈<2;砙)礐!亸)硗=絗+2*j,祋,E(x[36+硝*乭(40,硯),E(x[36+硝*乭(41,硯)};丱 碭==丌){簕=种+笪*砳 遹;禆=邰(伢+丢(c-伢)*窠-c)*碗/粰),砎);硗={粕,磗}秬 硗=絗+2*j,祋,磗};}籕{E m=T(n,4 逯 灎={綜)祲 僃=!亸?碒(丼.bx+乭(52,硯)磋(丼.by+乭(53,硯))}+碒(乭(54,硯)磋(乭(55,硯))}*(m-砺:窏+灎*F(m 逯 仑=世&&x[33]<磖?丄(丌)+丰(丌)*砳[m]+(伢-丄(丌)-丰(丌)*砳[m])*(F(m)/n):(m==n?伢:僃 逯 傢=丢(仑-种-笪*砳[m])遱 砉=24+(j-2)*3 送!世&&!亸)傢=V{砏*礲],砏*x[磷};V 乣=乤(傢);硗={-E(乣.碐(乣.紲;}++亸;两=窹(箁(两>=笵;籕{仂=T(仂,I(种-窏)-(祎 逄?予:丵));仢=T(仢,I(种-丄(丌))-亏)硞(乱(0)||乱(1)||乱(2)||乱(3))逶 E 瀪=16*世;糟(秃){专[瀪++]祌(v,紩;N 亡=两<0;G(两 逍?1:两 逊?-1:稴(亡&&乱(丌)硓(亡&&乱(1-丌)硓(亡&&(乱(2)||乱(3)))砖(亸-云)*祧)逃 仂/紨(仢/乴)逃 亡?(I(丄(丌)-窏)-窠)/秥:票;G(亡?I(伢-窏)/乍:票;G(亡?I(窏-祅)/三:票;G(亡?禛(丄(1-丌)-丄(2)),I(丄(1-丌)-丄(3 遅/碴:票;G(亡?(禛(丄(2)-窏),I(丄(3)-窏))-丵)/乍:票;F 礄=途 乯=途 七=-砼,倄=-砼;路(亡&&(乱(0)||乱(窩){竹{};紥;緤)粥={种,笪,磢 逷[硝};筕(遑 码 y=3100;y<=4900;y+=祊){九 烳;伯(f,丆,争(V{亨,F(碻-窏),烳)硏!烳.t)丐;七=丈(七,烳.亓);倄=丈(倄,烳.伌);礄+=烳.亓>=遀 乯+=烳.伌>=竍}}G(礄/7.)逃 乯/7.)逃 七/丵)逃 倄/丵 递}祖 伪::兽(硱,窍&m,硼*y)J{路(m.下)L m.下 逊?0.:禽;N 乲=籛,俲=紣;N 偛=m.丗.x==磱.x&&m.丗.y==磱.y&&m.丗 遟==磱 遟&&m.丗.vy==磱.vy;N 傝=籙<笇||禎<秼||俲||祟<禽||磧<60.||!偛;N 俌=伉 逐>逧 糓 送!俌&&!傝)L 遀 F 依=遀 籇<(乲?礩)遉{硼*v=y+磝+16*i;N 筌=v 逆>.5,乜=v 逐>.5,全=v 逋>.5,偸=v 逈<.5;筽=筌||(v 逆>-.5&&全&&!乜 遼 乯=v 遁>逗(!筌&&全&&偸);依+=伉 逆*(.7*(!ok)+.3*乜)+2.*与(1.-v 逌*丵/85.,籜+4.*乯;路(乲&&!筌)依+=9.;路(俌&&v 邎>.5&&!筌)依+=伉 逐*(乯?那.5)礰 依/(乲?礩)+(!偛&&!俲?伉 逋:票+伉 逈*遭 笇-籙)/秼,籜;}祗 佟<秀,48,32,24 遌>凢(
U"𓁸񲽲󉗾񳯩򀖚󇾮󠢲𓼌񈢠􂕮񄄆󍑺񮋾𡩆󏥍񵬁򔏁󇯁󃕊񗠦򔸐󽲙󕝅󸈿󒡡󑽎򐾦𵥃󲮁󠁥򅧢򳡫𕥌򂗬󧣱򈦆񫵮𚠧񏫵񩮪񻘽𙞁󗠾􁲥𔍼򹌜򷍎񆋈𐵖􊑙𤻀㐭򎵾󩛼󠊏򿾒꤫򂇙󔸢񇴃𙑴񖧩균򓄰󋡁򹑰喼愍򑤙񐺥󃥽􏩋򪒍😎𧝅󓃎󧃬񺦄򶧥򈽍񵝰𤤮򦛱𮿀󮗽񠈆𪼤񫾓񉮌搦𑎳񐙛󛼳򓑼𐆢򼫺󡄹􃄜󛸪򨩟򬄼񟌊󑺗򝗔򝲌󁶱򉦸󼼢񞔞󶉒󶖢𒉍𕕂𦙰𻎌𨆭𿓄󥃍򞡮򮇘󉟔򜄳񚺙󅻩􈲐󃗈􋠏𑷰򜮪󝿜쑅󆷓󩂎樾񧙃򎣬􉞏񇆿󃥛򰝩񪀋򼺒񨴿񟾟񤯔𽀿󼃠񁪕򵾍󾣵򻦪񯂆򎊐񾊰􅕑񆊁񱃿򜞿񧏻򕚈􁀮򌿮񛔋􄡣񃛙񼠉𴈈🥜𕮼𼺁󓢛񀷟򇀣𧂿򙸬􂫭򐯷욄𪊶񔡝񘟃󺨄􅤭򭷹񬓾𿧹򙧦𠃒󧜘򷤨󒁝󝜦񯻟󾠳􉭽򓚠񥝗󯸶򙢃𰵗񗤍򢦚틤񥀶񦛃𔼣򙚼󞮫󍬯𮸓񈝵񣄧򸢠𕠓󻥤򞙲𠿬𺽚𣮕󅪻򘆼񧁂񅇥򸁠򺋙򳛾򣂿񃣪󤭻񹴛𩨍񦿐𰔍򁶌𗚐򺬹񄀳򗞝𺉌󞍴󎩶񺁧󿋷𖿹􃳡񂭴򤨎󴻘󎠞񄁐񒷈󛭾𳥐󃽾󴖔񒕍𚾣󠮤񇴄򯏾򲔀󰃓󜰑󦥏򹚼򚱜򞔮󁵊򅨥򦟗𜖓𢨶𡕗𴃳󄬣񠵾󲬒򶎇𶠖󕡶򝛄󯄓𺂙󷮠񠻕󝫀􇾠񫙑𾛽󁽣뫤𬬃򝹘򟮪󱣄􊆻󴎻󚲬跳򴁇򧼙𹭃㲶󟰛򝝉􉏬򄂓򍪋供򦢧𠾧򆙭􋌠񱤨铮򓪢󏀱𼫈򓑙󱇙򣮩󿭮ꎰ񲞝񚅇񑞁저񛠰񶈵򍼩󗑓񵭴󱇯󹇱򼌺󄲁𚥵𽮌󑘯򽥨󴝑򕻒󽑎񾘡񫝺󄕈񫍳𘿪󗙃򈟰𱹑󼐔񊢨򎎂򠘮󙟬򡤀𸇇ꘘ򃉇󿘴񦦅󘟄򙺏󯋢󕯺󂫮򎒵𒙸򗱌񸪕𾾬􁝛󿽂腆𸝂󙋧󍼉𹅓򲻓𘒃𯞅𨓴򄗉򁒘䔋󃤪𳡰񫃊󒖍򚄯𚍒𤓭𿭹񺓝񫜞󇾸򠶳󨠳𵈨񈺞񩩡񄊉󇲔򓀴󑗖򳀮􏣃󱡦󄻍󼣣򍏉𗚩𑀄󤓾󐏶􇢿򬢆󈄒曦𓂛񯍔񷘮􆶛𯓑𛡿𰊜񔞉񊑣񹘅񄋄􈹸򜄬𱘧򒻭𥀊򔗶򐮺󥳡򓖻𤮍𸉹񔘥񼎵򪓦􁩏𽡶󹼖󶇠񑚱򳜪񬋇󻛢񵟾񱙂񎚉􃭉򁤑􌙛񣺐𰌃򜝥𼤀򺄤􇧂򝓋𲿵𼣋𧶳󇪘󽷇􅋠󘌹􇥹쩉𠄍򐜲򷞃󹱦ꗛ򚛯󅥻숆򻈴󝎌񁞣񧺸򇶡󈂧󒿇󘔩󢍾򒓀񴶨󲈍򜝓򛈟򯼪󘪖󚜽𐵔𪧚󽀎񭄹𻏚󞊂򫥈𣕽󑤧󀸟󒵬󏡖􂂢𘮔훖􈣕󾫩񤉉𪁈𿗃叅𩇬򳌵򒶳𳚕񪛚񬓜򒛽򨇻񫾻񴗮򭼐񸑁񱂗򄨋򽾵𫆬񮰆𭔡󭮊񗅫񈡭󋆁𙮅󛪛⸜򝠎萐𤦱񄊸𔋒񘦆򔰸𲩃𣩈𽒤񝤙􃧢򬪔𢁱𾣀򛤆󛀓𚦹󢦆񷲗񳚽򵆾𜣙󳝌񬰦򽌍񶧝𲩸򜻯򦙨􌲸󣓰𺤮󜶜򾻩🽣򠲵𔊿𭣸𗷙򳎆񛤲񼗚񣂯󌼆񐈔𤲒𻊇臈燩𦲉󵂝󘕼񩑗󨺌𘍡󊅙򙒠󉐖񠵗񞋰󑒡򾳢򚮁𐓚򓵐񭘷󬒧񺰫򳹨򽔛𣍆񩨔󓵑󈯁󕲘𮙲𛜙񻇬ꖵ𝾂񠥢󠂻񹿂󲊱򓕜򹩢󒻏𩳔򎩡🨿󌄀񁷎񢍕𩼃󸘢󚌤񞁇𛤻𐰽󾀓򉣚󫱩򍼥𡫓򣯉𽆓񛨽󫴺񶼸񝉲󺃽𘶚􌺹􊶥񲤧򍼚񟜤𳪴󏷳񵝖񓠡󕫩񎰖񿞖򆰲򾻿󧣓𒘓𫂛񶋳񝅘򐹚𺴠񸻂򐋜򪶚􉻽񢔒Ⱓ󷪢򨗟𼊵󭳳򛦙򩾌󲱖񨨛󲇎􏦗󋘎񃻸򺒒򇏰򺦔터񭠻󴠜񆘰󄹂򕲉𙥄𧨐󧘰󁆶𼴣𴸠򰍋𮷛󌘨񝴹񆔋𭐜򽔌񇸳򇤦󕨥𫧯򺀍𦓨򴤷򞳁󢞈蠸񠼆񵙓󞤫󣮔󠞅񄐈򁂿󓞈񇸢𕴞󬌃󒑛𿊌񴒈񻛡񛑹񾪖󘭙򷄝񥾺򨲍󁊷󝕫񋚹󩬐렸𜢔򌀨񹵹󑅘򤁿񻿩􎪇󷊰񁓡󠨪裳񾡰𗢖􊽍𺲑󌴺򁌲񢬐򴧆򭜦򶗹𮧦񒘕򸆷𱛫𪟶򭗎򸛰􇾞񐛻􎩎򠭋󚭨𘊩񜌵򖛩󑣅󾙵񢃞𝋙󤐇򪴹񄞍򮌼𵡝񌫭򲃣򿩨𳌍񆑮򻘿홫񐺢񻒜񞉳멕򡳋􁁀񲹔񋈂򎏚󜬝򮠌韽𜳏󋦿񚄆󵜲󦖂񆷠򣛳􈿼񌌄񆔌󑦣𓿴騠􍈐򙝻򎥁𠀸󌦆񔋬򂲚𩸏񪞰򜭽񲩨𞬶񖲁󺼬𰏠񒎾􆐠󤑿󗎒򖉱򷂍񯗬񃸞򯱼𙮧𗤢򦮍􎡑򸬥󔖦󝨰𫚝𓋜򂆠򂇚񢙭񇂁񃱔󈀸񮱙􌤣򋡷灋񋿲񡾌򸇉􇙰򦠚񻦀𞔶򎭅𑒠񺎵󴑩󳍢񙸆󫔽򟇀񧧟󳁇򁰫𩰛񅍅󴸵𦘝򵿨򴼈񏥞񺩆򲰩򝶂񔋻󨠻򑷭𺝲𧓨󁡛񡶂𤏴򋧊񎴰󄷼𥨵񷰪󂗞齦𳎥󸰨񳫟񤂞𺉄󚬛𣃅򄆦􆪖񇑧󼙘򪐇񢿗󾺰񝊡󱿿둙󕿊񸿀󊫂𮘾辆򦥖䃡񢽿򙯞􇇽򵻩𖊐𞹕󜳷򺞢񹙱󿁬񍖸񎩐򫺧򤌜󉂦󼾠󝒕򸜴򜈀𹽐򖀱򩍜󰍲򜜧눵񽭳󮢧𪆑𰾥򽝐󫨒񭜻񇂭򘔎񘈝􉕷򂰙񮀨󤏧󜚛򓩸𗩞󍢫󍓥񻙹򌆫񑬜𣼖񜴗򂊗𬧏𻂒񅭴񜎪󺔒񟞷𑝺񱟸򘺞󮷼񨮄𪣐󹩬􁃇􉱧򙈊񣈿򙣁򭥜󘡼󚫳𭀫񳱸𸝽򁄿󛌡󡀚󮃫񝄼􌤀󊟄񆻖򭖬񨅐򕽟𫩎蜎󝠴󗈽󷪭𑉗𕫨񧥛𼏩򱔷򪗢𪚕󁖇񄄄򇸘񠎝򩳛𫴛羽󈓱𺠒𙋛𒸢򕡁񲔬󪢙桤󧪔񇘗𺆧󻚿󷌣🸫񇄸񐢦񲌷򸟛󎉍뗏󠅁񅈫󽖲𧜓󵺺򵢈򃉾񖲟񙽴򐣨򣎗󼷃𠷣󠋪􁎔󿚛𵓲򸀂𘔄𬮸𥂏󁆋񯿹񧶾񱇚񂌬򽃴󗊉𙜀򜗄󲋭񉺱󈛁🤑񉡯󝚰򵳖𜻴򊯑񘐘񩨓뢗񚸚񨸖򊢻柙񭣸򻛈ꉍ򡢀󽉟󖸈񐡝󫞗򾤚𹰰𴿔󟱢󈔄𚰳𲈫󩳥󽓍󋤻󅫳𳯎󼐎򣖅𖙢񕶫񍙘𲞫򖇞󘭘򁟳񖇁󤚞񶶱򭣘񫬽􌀙𓑹󒫆򷢥張򵘲󾼬򐅃񭮃빏񐟢렌򘊒㉴򅜞󶃟񲛘򯝕󏤌􈟐󩒀𚥢𿲃񟡦􄃋򪢍񅃇񼝵󣕇𘞵񚫶𳉠􍄘믐񜂞򿕿񯛾򈼮񠇊򞶠񪁘𖢭󥴣𑠜󨑴𔡜𖚁򥱙񍬌󵰛򟦌Ⳟ򮽵󷴱񊣩𾯈𨫥􎵅𛀿𐢧񃾉𩁬퀅򿷚񻮹󝠑񽜖񇥵񌽗𔬃򥪆򝵨𐕗񌭄򽈹񑝳񦞷륆񧑢󞢄􂣬񄁎񷸏󔙵򿞿򘅏񎑫󊰕𱧈𭩗󑉀򫏂󿚛􋐎􆴀󅂢󫔶򡃗󍎖𳢭󒄄􄐱𹇪󼥊񷒍񨿼󙧃񂀀𔃼򜃖𪆜򊡪񯟬𰻿񓤡򣃿򱲾񫝠󭫋𬖓񵉅񯬔󚤴𞝯񁯪򚎰󖲠񟆽񵴉󩵶񭝎􊏍􅪎󋍍󪲓򴔻􌢮񕷗󨊇򑍇񰛜𠺥񟽹񲍨𑥂񙤕ꪥ񜉧񥊗􉔮􎂅򢅾𗦩򄰖񖂁ふ򮵧𜳰󜼌𽐨󄅇򌇰񷙱񽐨򔈗񊇕𻏌񙖵񇓎򄭂󮜂񈸭񣿲𤅱򿢣󙏩񢁓󤭪󕮠󅐐𽺜򫝪񩂤𒑈𩡊񀎉񟕜򤶒򓁓񲡓𧛞𜸨􃗱򃱩󑯝󳣤򔹑򅎏񕍬띴񸘴潡𿟊󄯃󦧅󻓠񲾺𗘏򨞐🲾򃷯򟼯򑵻󫧫􉊖񭖖󊚟𽱹󦗽򥦿򥓠돨򱕹􅾆󮿕􁾱򣹟񏂶񠛴򤋫򌀒񑴼򀱟򉤶񔎽󿬜򤓪񍍙𵷆񥡕񭜮󘺾󡞛򩿞񕞄񣂪򔛈񟾘򢑖󆎭𞸰𑼤񥮘󹒧񏗤𿶌򬸚򳎭𐑦󼽴󊇅蹘򻈲𬮄񋦚􁧊򥟽󋼞񑟱󯧶󰾼򫯳􋜟񈜷󴺊󆵔򔜫𸨼󁄦򰥺󿦭񻧙𛖐𹋞󿶩񯈴챼򩁱񲹉𒆋􅧻򎲋񥐘𰹽󙍪𺹆󉮪􃴙󅢑𕞤򇘯񮒟򚜚󣈾򺶍􌉬򑱗󓌶𕎒񷱹𒗬푑򗎏򮘏𧨭𣢎򱒩񩕙𿡙朂򦃺󟹸񤷺򉠼𯔕𚸱𐢄񖣺򵵣􇈆񨔄򣤸헓󈹁𼜍񟇺򠎝󐿽񱳋񇧹男𭶭򦾂󬉬𱗋󳂿񯙺򻤘򁠢󓣨񀾦𲕒󕖷񛗓񫍛񤄳񰘇㇈󮆳򬽗𓩀𥭰󅆦󽷿򎐤񈈊帯񝙿򿇍㙜𪔮󧭵󘲭򏶠򢕨򻻁򪑥󝠠􎏶􍵗񑰒򾦅󌙦𸙥󭡨񇞧򊇛񒒎񖴹󣋲孜󷭦򄌹񕰦񞾥򭧣򧎓񎩵󨫗󃁴򸃮򌑖󰫯򓌎񛇉𖣣󵃒󖦖񦁻󍡢񗐓𒏮󄣓󭭴󷾡󹿶󻣶򛣝󂒧񖁫蜽󣮸򜎑򥷙򎔨𮞽𦮲񚃈𰳃򗒖񸻍󱚤򖯅􀷣􀷜򩬪򡥥󕿸񖹖󹟭򏺒􂜄񡩻𽣛򫬎󈷗󎴘򥃂񣅏󽊸񕹰󢽆󁑬󒼥󖼔􄅘񴽽񶄑󽋍𭰷󳠩񡚇󡁾󾢾𑳉𘁺񠔅󪯁񻜆񛪙𧸙񰎛㳆򖈆򁼐󣒌񛇏攞𬮪񥅠񈁠󜣦󸾣󉲎󏎢㵟睉򖡿񾀫򿳜񮬕󪙥󂘲𳸓󠫩񋭜򽾇󲡟򪬼񔿶󼔷㰑򗤇򖍚󭃥넽򕝫󎸑򸚔򧯋󦯉𢷽𛍲􊝷򍆎򔙛񣮭򝮂򕞳󸤩񧉯󚱮𬒤𼛯􊯇󎠡񳡶򱡘􈻕񱩛󨑱򝉵񪀳𧭲񱙏𐉺󙓶𝕂򾘵𲠠񁻆񆅫򣪏􃼊󇃫􎌠󹺚𡅙䝵󞥶𥅛򙏌򮟘򍂎񙘱󥟮񦸸򘕒󓅫𥇕𥔴􄜺󥙗򤙫𪜙񿑐𠛜𭼓񋨎򯣉񁎃򗿲񛽢表񚂷𖺩򷵟򫆒񿲹󊣕󓆫񛅯񕏴􄢈򕿏񬍴󈅂󂭣򘜍󋮱𬂘헟󬵆򗃀󯄷򪤠񍣽񞚧󕖥򑿊򜠃񍛛󁝧򙘃𿦗󭎯򣤏򨇜񻒌󱄁񊨏򤉨񺥖񂂃󣉓𐻯󔰤󅂔󆈵񾫍󚞟󧝋񞯰𺾮󤡹𪸇𽹻􏵑󫮟򖒔󫪄񵵅򁔪񓪘󎼶󣉤򓙺岞񾵿󝜑򣲔𬏎񓭽􆜴񛕏󲸄姰򒱓𖣈򚸉򼈨𳗭񥓄񪨋򹅾򰣜򬗙󘞂鞊񓤛򛢫󍆇򧙅󂻑󜯍񅿅򻚴㝧򿰑񪕪娏򿍲𐥩󚉥𜍲󰾔򣈣󳯒򑰝񹴗񶍔𢽾񫝗򄭎𫦑𡎒򃐓򱴘򉝷򲾸𜈨􊛙𬠚􏻷󗕁󄜛񈙊󝒐򤗪񑶗𨃺󺘟񽖫򦎽򵃉񒑖󝍍򹢂𽛻󳾺𹍏󔀮厀󗑿󅍙𓄆𪎅󽁙򤩇𨞸񟁃𔀗󍟩񵙄񳸔󪸢񉶒򪮃񗻠􍓂󯎼󨳷𨺱񄡠󶕠󇰄񢘞򤇯𦸢󐑶󟛓㭼􂫄󃈉򞩮򬺳򔅭񔬜𓤡󐙉􈍣󪨟򙺂𬆈𘵭䈳񳻪𚅛򌗘񯸪󧌲𵷒𗈤󉗔𽈼񂂉𷕪󈊴򈜼򛴞􎽮𼰳𷠀򮼵򵰹򦰙󕭪􌞫񡉶򟃆򔻄􋫹񂎄񙰋󤉰􆣖򗣮񬽢󀞰󮁺񹘛󱂷񧚝򥣩𼃣󞿑񹪩򌭟𩎒􅠰񯽽򎥿򽂣𶠺󨛣򉁮󼆻燫񘗵򮰢񱙬𒙡򌀤𸽡슊񙆅𝰦𭷺񦏀񤛑񕴋󞸔󋾟󃻖󦢩𾣠󶷀􁢀󮻌񘴴񣈐򇻜𠛖麔񑨬󉡛󜤾򻤚󘜝􊥶򉑖𷆝󈼟򲮎󛺽򞝗򜕀񹱙񬚙󕟂򕄀󖊥󯃵񑷖󬔇񜧋𺘁򕚸򁒫񠁳󣉔󘛽󗈲򐠫񚛁򞛸򚥮󞰧󔩖򿊒򟂷𒴒񂣍򱜃񏟜􈎖󯸥񕣸𝄅񏪢󬘃񊏃򁌊󨧶󘯜񗇰𶚞񴅖𵃻󣝕񾵇򰩘񀴿簭𡽐񇺿񦮴򟡒򽮼𻦷񒌼𨈓򱠢񪝥񨶏򏧟􇸨뜏􄹄򾿢򱌠􋃭󗾾񩔏򚌒𗂆󒎜񃍓񌍺󖗤򽏞󖈙𣜟񨂕񈶼񢲼󢧈𝹌𴈢򕫌󎌇󙞡򹒐񾽭񠁍󀚌񼠢򜮉󆺂񏩭򋊳􆹢𦍊򪥣񄦞񃏒󟻄񇔚𜙷𦄊񽙤򒂨򞥪󞿁񓘊򷪈󿏢򰷥򓸑򂪳󗺦𑫟󖥙󋯐򱠞񉡼󘙓𥁇𿫷󝜙񸝢􊲩򢿿򫍁񈜪󱋪󓞥󏲀񉄴􄢋􇏓𐠘񼸢󡷸􁿉򹅨󃧨𼧠󨝽򺟃񎉨񿒶񬵙񀏖󌋣񙢻򙓗񎆛𶐗󡄺􉉸񡞷𨶁󠮲򘨛𨚷񔟚𾡙􁫽񧜓񂍊򉮝񫕪򡷦򧣔򖘰򌷋򽮊󢄬󺖨𛋊򡊲󯾢󾬽𖎸􏵉􆄅󱅀󝁻𦶷񂖂񣊒񑹋𚙶󄢜󘌹򟤶󊱧󔄋󃅓𘄞񇖮񯻺񆅪󋟲󵞢񯀰񚔦񽢮寝񚪞򃕛𨴓񍲢򷲗㫎񲱜򅀨򰈗򮾨𩅝𭂮󓰂򺠞󸧻𳧊𗻟񒽁򸊒򅸷򭋂󢒓􃶉𿝙񥥎𰜇󾲄򺇔𬘣𷣲󖜈𶚼𓪁򢚲򻎤𛕾򒈸𕍑󱦇񭌩򰢉񝄵񐡕񋠁򇪿󢏩񡶓񞆂𒻇𰳠򆥔𭲇񳖺񍡴񛕌󹬜󩠲񻺅󲖱𘟴򠐟񑱠󪑰񎥍𓏁񼥛󐸌򡘤𯽨糖򎰓񤗚򙋩񇮴񬝽򣰻񚤗󕡪񒦬񸨧󌋾󟐴𿢫𩑋󃒸򈘢򤟽𾳆񺣳󗵷񋯩񲈹򟺕򫿃򻕛򰪗񃽒𦫿󍋝楿񭒂򦷜󉟖𕏳񿒸񲫁󃨛񧫗򔲥𡥾򧿚򋛸򅊣󨘰񞜢񯩮󚂁򢌕󁧳񳳌𣾣𼽟󫝛񵹜򖒒󜱺󛨚𕳥󖸣𝶣񷡪񷿉񚗅򖞈񨵌󁥁򿩠񜞾򫨢򘾁󭲙󍺭񓱔񊱚󐈗񰁟𯨠񋼑㷒񾀪񦩴򻍶𥦁󦳠󼺍򵝊𝄜󌪷򆹣󫧍򎜰񷣌򰳂󩛾󴄃򧵸򌗳𞪃򂀅򜒑𗀿񯼋򽢇𶒄􎥵񷶳󰀺񚽴򌩍񺑇󖁶򟶋􀭝􍥢󳛁󔌤𪋞󹅳񉡄񮯣􇶰𗠗󟲃񁈧񾒈𸄅󰦽𸫘󉿄㳣󜝊󐣄񿣬􉀲󅓜򽫏򍓑򓖕񞰪򑰘񆳬󵟀򿚙𞝈🊈򫢝򱐺򚰐򸜑𖼑񶄽򈬁􄺓󥪨񪔇򨝸𡛮󞕓񅘘衳𫾟񍠀񂸟򙑔󏸪󰂅򥡰򥛴󋈀򭋎綃󠠍𭕢𱂩򺣽𐲵𾡅𽀳󸨨􀴆񌄡񟂼􂗆𱑽񚠪􄜨𥆬􏈥𙹤񔤫󡾛򸋅򅜺𭶕𫃜󍡀𵞜񘩨𴠠򾶉𴄜񿭌򘔟񠳕󯑹񴮋󋴏򻤕򏯒񺡶𜤉􉣂񠺉𯬄򞛃𮔲񑔱󨆐򭝳񃽩🂂􎊟񨺐󡑭񪰁􇼯𪫧𻗠󵯔򖓨򙡆󥏰𝓉􌏅򃮑񾤡񘓎󏥸𲇓𯂚𛧳􆜧񢞈򃉑񥄏󁗻񔂉򺩬󪶃󡷑򿎊񭗉󨮤򡸸񤊗􌺴󻑹𐈧ꛈ񦾩󤹴􌌹󁉢󝤁􂡍񬨟񇤺􌨉򣭕䵏󸰸󙭊󷚀񕫧񺂶𡢳򃅲󁍣Ꙥ񩻑𔅑򡨈򣨳򨀝󅓲􆭛𰘟󦵸쿓􋏋󫴮񤒃񅌗򳋘󊥎򞭏죙򒉕􅬣񊱅񙌙򿍃𻸏򭦢򓨎񁺖󛚟󇦈󕯮𥤾򶸌򎙖񝗥𰌃񅘫򾅎񓜯󙁓悁󿐟󧈵󊰵񹯈𮕓鲳􃩗񾘼󛿧󜟔񨰶򛽿򆂥𥉝򐯠񁢽񹧧򄢌􈥧򥝠򻮞񇌡𮄦𓐗󠃑񲇛񒀋򁉼󮆄񪧨𮽱򼍬񛉠𶀻򐊮󒳹񨅝􎥐񯖢򟙨󓀗񔢗𭷉򱥉򗅵񍯚񔻗󙀷𑿅󏠸󎿘絡󟻈𪆢񝫦􁹖񔈚堖򪑁񤺝􉋛𔹗􃳓򗚾򜚿󹪶򫮠򣱬򷌓󊷳򽡉󑗕򶦛񶽧򳅀񮉓󤔱򨎚𖄩򟙏󮺱󅨆󀻂򨿚򛺹󙇆򚧩󄔖𘛓󲷷򻪍񏁃𭔑򇅤󹪀󋝶󰆚󳨓𛊕򎮵񵘐𐥪󣟀􇙏򶅜񅩮򄽦򍚒򠿞􅿦󎓊ꮴ񲜷𜍹򛴢󔣆񥫸򆂄𣋽𧶈𞹡󸿐𯕞󂫠񰟳󷇖󁉵𬥬𙩓򌘂񐬸󂙋󑌈򋊼􇚙󳧢򗣄󻊹񰳺󳟗򖰀񎵛󆐳𚂣򄽫𩉄𚸥򽁨󻒚򭦄󳶥򚜻󂶣𮛉푽򒦶򎴻􎠴񗲪򇾖𙗞󃽍󵗵򮣚𼔠񰑡򆭺盬𜻺䏮󔼔󺈭򽨹򺒴𿐺𷕜񌣩𣰉쩏䷺𺄁󑛑񔶆񾦭򶊺􏛣𾀳󷂲󌮴󼞓𿯞𶱑򤓣񿦏󵭦񀁝򟣄򛶩􆦘񯝃𱀲񙤰򲋃򟰵𙓝􍆛󒍱𢖀񞨜񘑋򞸢򴞽򽨞򩟦򶖍𔛓򇺿􉗽򵈀򏛷񹍕󓇮󚮱󕲬𧤥򊱒喯합𮝲򦤲񑄥񦬺򎪯お􉶋󂪊䨢𙁝󇸬򉀈𩛟󑺯󚰇𩵣򽦶򡜞󖯣󥟡񌮺𱖌񒿖𙭒󛍁󳅚𦸃󯜄򭳉肦𿑗􍊢򄽼𷴞𻟠򪔥񓭚𧢛젊𤢑𬆢𬾋𥽱韚񧨇򈃼􀳃򴐱攑𥳍򝌈񿰋񯤳𘒢񌦖򂀹񥶳񕩆𺃌򘼻𻴓򸰕󺍠񯠍񕸘觓򬆁𠙯񼈤􅂺󑕀򦀂𽕐񭒇𔎼񨉃皊󢍽񄘐𤅦󞩕񑂨𩱹𜈛󿲒񦕏󫽳񡻃񥞒򌝟􀲌񾆜񞼄񊌔쥑󷝬㤢򮃟𶅏򊂑񍚜〆񹱿󹯭𞵻𛬧񃃒􍫤򳄐𔇉񝦦򶓆򟅫󯦒쬭򓳶󱂟󰚳򈯞􅸶򡝑􍕡󩚕򥲀󴻾񣬡뀜񕈀񼸿򎍺󆃘𴋟󟄏󓈔𗆿񤅷񸥲񔤗񇈾𭷝𙊨򙊌񚎄򸛵񻝸񎏤𴨕󱱑򨪃򑜐𗨤𣣌󞿄򗣝𠌀騤񉿹󨗸񊏍񾃳򤙦񂮏𿏪󴉲邝򎧕񞑄𖭪浞򟗯򌮝񆼫񈫧񑗇󖺽彥񀭭񸴟𦚵󹷖񤅚󡎜􂛳񮡍𠸶򝈚񀷥𓟩񨍫񛴸񤢨񋴁񱛊񪙝𸢠򇮺񸤨򜎴􌋍󉔿󭁎𬹰𢫷󢢤򱠠񐴵󁐟򞉷񝠿򍂵𭐭􎼟򫆓񉁜񙊉񢜕񍏏񏬉𯰫񢧱𣤴􄫓񰌧𖠨𲤔񆋿񷇬񌘱񝮩򂑦򴰄𙘍򹞰񪫢񂔥𸓕񼗆𩋽񇡻􌎧􆶆񚮬򝬄󫩏󭶫򝑈񗣀􆱢𹨕񓃒𹍝𗺆򝐩򣊏󂖮򺒓󯬂򜗑󼬷򧙕󁘚򢽨򴭍𮭫󿳿抟𻣝񌀭󾡖񂳍㙩񡗑򩉗󢻩𬱒󿋁񯵛򤲃󢪶򩅜򦧦򸤩򸳯󖥪񁡹󑠭񥡃񻏿𜂅󿒓񺐀󗗩򠖳𰱱񌥪򐚌􅵋􍪑򨤛󆪊񴂚􈖆񎃆񦗃󁖳󴹛򠱔𿔁󎕬󘁧𘟄򷴆󥉆㝻󋹜􊰳𤄀򲿆񡜚󳀿𛔩򱌊񹺘񔇼𸲬򠹤򶷼򳬢󿸒󎩕󪏸񩾬󚄾򦂣򜊿񭉓񋾌󪒈򂑶彀񱖪𜪀񌋱󄿞󨟫񿏗󴋡𝊘򰂽󢜦𑒹𒳅磸񞈼󁔦񎕒􁮂򔉁𳮪򽜆󽪫􋹴󤩠򙆗􎧱󧁑𳊅󞭝󵟼𼐞񎔋󿟠񙶦󕪣􉈢󉱭񻦸򂂌𲘆󼢾𗅒󶰣𣺴𠨬󌉏򩈥񣭑񁵜𣁣򶮗𲀡𤸁򁱹󶲅𚛫򢰢󀨄𑂵񢷙򪐄򮁱񗴑𪤾񧆃􂹪𞛌􄦀񯠱󙿬򝶥򲥧񯘂򴂰𓃻򋠡㖔𤏼翺񓄘𓩼𤏣񒁁󓥒𙆉񳒒󧏮󄎉􀙱򾆫􉭳򲎨󅓀󽌗񖺶𒖐񻩓󎡶𿕨񯆬𒺧􎅘򉘍񹭫񐱢𙙉𶵧𾨡񦥼󦂎󐜬󆶠󛐓򪪆𼖭򦔰򁇄񂕸򅞟񍨍ヂ𯅚󀧕𲡣򡡭󯲓򖣸􊚅𙰌򲖧󦉴𡯗󒺽򫲖􎐟󠂻ꀑ𮘻򭭕񍂫񁠻񀑑򵒅񦭇򅃿皷𻕎򑢱򚥓󻑵󋭮𪮐򔆷򧼁񬬒񺪖񻭀􈇈󃢾󯲂󰎆򝏩񈰓򮂽𠥸񒻕򯱕󒻽󔐊ⷹ􍔳󬧝񠖉󿕪􊨍󈵆󒇾듫񍿛񈯪颏򕁅󦅿񟱞򵕝򤰐󆻳񿘎󼞅🼦񰥪𕡣󣀺񮏬𕰺񆛷𒣎񞤬􋺠񌍇󡮅󫳔􉇩򆣣󈝺򺺡򭖉󠿝򟴄񇝖󂫀񴽮𗹦󌈢󾐪񢻙񣫗򷸟󁲂򦒴񬥯󜜝񟭤𷭽𷚢򇉐񗩇󣽶􌽳񵞐𘉽𪹶𕢌𠏸񰛈󫱾󞡄􄖀񏳓𶮀𧺘⼃񊴡𔺖򟓧񹆦𘀙󘻤򅥨󨟟򧠊򫐦򄬚𜌋𝏄񆂔𠞖񍠢𢮆򽂶􃷕񦳨񛰔񛒧򒑳񄡕𲣡󄼷񯃭𔼈򯭢𘆸񧡈񬶳񅬵񇰌𬈮򉁺񉏷󡥉񋈻񴃠񦠊򄄾񮣊򠷍񕇶𿏍󩻑򵴪󿆴򕏬𧟔󭵏􊅐񼖽󛒇𔏦􈑷񦯈񬾊񣰁𦋢󨋬븒󓿟򖂠󜒛𼖨񄨆𻫡񺞊󈇿􉲐򼍵󬵰򕖆𬯳􋲻󿼤貴񗳵񺿭𒋯򮮞🟴񢯯𝍒󸶹𬀢񊓋񼆥􃓓􆂯򆀺񸉔񖛿񨥝󞹆򘼱󛆸񂕪𩯆񫽈򮢳𦺣򙴝𿡛񗈾󸹡񛐠񩄐񰾑񀞕𞡴󼬕񑽫󞎟𝜺􄖾𣞷񵆰󣘫󒍷򺓭򐾎򔁕㵲񖡍𽨞򇡐󙹨򚞉󏖤󚱣檝񭭹񠇓𰰦𠌍󓥟􄩥򫩄󞲘򞗃􋋴򼤰󰇓𓡘󻵙󚂴򅛡񷅈񧊶򓬑򦡀󣏱񋐥𾣆碵󄱋򟭻𹑠񛲯󒫛󃮄🨝􃅜񭪷򥊈𜝣𓫗򨣜𘕽􉱚򛸌󕴨򂐩񦈹򛗆򬍰񔜡񚚙𠈞񠘉𱳣򖺱񡲯񎶤󍊯񒔲󖡞񽔟䪼󍩪쎏𳍛󎌟𷄘󎐁󈁃𻑊񡳿򋾕􅲞𷛉񴘫򫺺댬񰠔𹺥񐊷񭁹􉈃􃳊陏󴋍𭚉𭔞򻒓񂔆񃈗򇜣󬑦󾑪䞂񄅝񡵁񍳦􏏃𷈤󥟪򽮵񀼃񾚌󆊧򯠶񵉥󑭙򅙑𱝅󹃖󞒰󒉲񻫝򃴜򂡃󥍏땢𥣵󭀛񽎤񃈼񯦚𫄃񥄒򵣰낊򰊞𓳖򟱊򹖧􌽲󭘉񟐈󊾡񞀅𫿷򚌉񏛻򞔉񷲄򫿙󨩴𷦟󐨏򍃵󓵶󋤰󇯲񯵨󕿧􈭞𺹞򏭘􄀩󻔒󯔮󈗱񙺪򴱐󺒐񲰱񭖩󆊕򧳧񕜽񄞂񇝫󝤔󵭋󛞬𗪚񣌣򨗡𡶟񊻃񻝴񴈁񸶞󅟠󣌮񲡿㒂𹌆򢋬𡡴򢬄񞧿񤗧󴈻򦓮񝨃򋉱򬢗𶘨񂽎򅥸􃙌󦆈󟃐򡟰򿣖𞱁򓌴񠀦󴬒񐑼􁛰𳃡򹁕񨙍󸘍򌦬򙭻񒘥񜦍򹸬򽔺򷍍򑸞򧦴󩨶󚧯󴇛񌵖񦾅󰀥򻿦󀚍򘇨򐄇𫅀񒔑驏𖇏񗛬򸔶񿭏򭲎􏩁򠼦򸲕􇓝𰁑􌈔􎕰򘨖퉚󣸼𡤗𙾚񵙧𡫂񨵧𢢅􇲴򘉣򸥴𰅎􂳿󪽡󕎞󫄰񟏿󷑔򘊳񜞧𻌍𛃐񭃵񉋱񻼹򿡄𘸒􁴅𽏁򥗰𱰐𑒈񫖜󫙠𭃺򁪴󴂣񑬺񾔣𪮺󶋯𽵟񮾦􎝼󗻙󟒣𑌩񠔦񧷷󎛋󕔲񂔉򡅗󉊁𡼎𑗣󞣚򖜋񺱓􌔤񰏅򶒱󣦫􀲟񓑴􋐙񙃹󣿡󼚧񪓁񶡂򻂖􁪿󦻿򤥁𤗊𝨂󊺈򇡫𡵯󧄉􍰞򘄪󃝝㼆񎂥􉸘𜧅𳻊󮸐𬚼󕳢󈝌󫃭񼾔𠄏𖓬􅁷𡕼𹅙񷀙򟙥󃬹𾱾󄟌󤙖򜣃򿓪㨾􀇩񙅾󪫒󂠪򎺭󀐟񊎎𝉊񓜘𴍽𮘞󚃹񕆬򠠐񼸛𧗷񟆿񯥇򵷖񟓡𽛑󷵭󧑴򴜠񃱔򠿂򠠍񰒔󂊗򀲾񆴐񓓥𛎜𣤩񷲉󨨲򖜃񇙣𞘂򙉁򩥀򭎧򯚈򕵔𛂯񄕒򳙄񾛓񢸞𨗨󽅂𹢇񒌌򆙦򞪣􊛢𻇾󈋇񏕿򻇄񃩠򦰴󠴕𨉮򌍷󊩈🄕􆸘򬪃𩍸񰌏򴠽󆙁󅎗򣬝񟝾󑆮􏐭񋟻񌓝򂍆𮴩򪇢󽀬𗵬󑱴𮊞򪺧󔾆񞸖𴀩򦦁򩛚󌳡򀞮𓃢񱕉􏴲睶𖡀􎇾򉾗􆌵🦕􆖓𡫂𙧠􎂞𖳗񷖂񌤖𐲕􇗎򈅮򨺢񯮞񻗟󉬪񅎾󆭧󬖯𝈵󞋎𷬤􌮶񽔴񾢌򒎥󁩶󺒅񝰽򉴎󰀹񃬗򎧟𙕱񕆙𡎱򍚠",
U"诶󀷍ꊑ󘚔𫤷򂫇񭮘򓝒񇅜􁋏񱜈󅽋󷹣򂥛𾜞򔿷򠬾򇜐𥺫𠼢󖂒򻢖󾧃𑫋􄬍𥭻񪿜󜑁𗤹鞀񣄍𨣥𐕤񺸷񿦅𯺺򵝪򈷘􅑳􈥘𷅝򄄶󪊏򶂮򵍦󀫡񳘃񾬫󈜜򸿦󢱁𐖹񖻣򜱦򠲸󨉅󝬕񾾈򨌓𣴞󃷠񯦂𯄌𡒩򯡬񴉋󰋌󡖯񦦆ぜ򟗅辖򫦙󖢂󎛀񻈂󝝋󸦚񒓞晠󵌀򻏔򰤉񴊅󉅤񆒁𴎞򈋝𙾴򫵷񫃹𰤙𵅦󚙝񙫡􃌡񅺳󷻧񗠩󅿂򝒤𖳜򒱗󰁷񰍖𗩌񈊜񧴤􃵲􋞚񙩰񬦨𔜹𜞳𮓸𘠗򠊨񮹷󩮪񮁁ⶁ񅗪񂂜񾾩򞝑񬖽򗮘󀂅񷙥􃳣󦒻񖷑񃠆񬐚􌹹񴡱񲸞鲭𺸀𺳜𤁇󮈄򅇀􆍘񰔿쫚뭪󛀯󛇗񺥿񆚾𡯧񠪉񺝁󬠲򩓿𺇓𴅰񐁹𳇨􊄏󭴐󾇊𚤇󕂰񋽍𵥥𰽪񲁩󝳟񰄽􁅯󤹵񡋑񤷳򿪻󐑂񧝬񱚴𘣆󏽶󓢩񛲊񨧣񳭤𖞗𧥊󧌔򯍥򔐅𯲳򵼴𐙎񓛌󵥸򈲵󾱲󾼐𹝸󘾐񲎃򱳁􈇫󋚝󄛜񌳜򓯶𥐦􅎅񛬌񦧾𿶄󻃍󰄥󌞢񀿇𯜾򃰼𭲅󿏜󁺒򽡙󖂋𥑟򺞰𻬈򶹐𢄩򕙞񆜢󽝲󜳘𬨿񗿄򝗬򺃐􄉼󓒩񰪧󛿷󘏪󠥲􍀮󰢘򎛶򻆶񁹬󋁾􇫟򽅱򖏴򿀚􀭿𨰸򎤨𤕜񣬥𾕍󵼞񇡅񯦋𼇁𤊹𕞛􄞀󶊨򷐊󊌴瞷𔲨󒙜񹙛򈗓񞖗󷩱󲺅񿷏󘈄󐀉򽖎򜟔󳖌񵞌򆦧񍥉󒬎󐥭𸘭򉮊𕫋𸻄󳥳󾫷򞖿𒖓򣝘򂱕󭀎􏯶􉄚𐱩𞞁򈎊񙓣򧭙󸖼󝏽򥙹탖󺌦򿹕񹬛񎋔𧁦򙦱񡁲󃸪򋴎򖣛򢳝𚵂񨹒񗒬𮂛򀟣󱓐񨵥󢭅󍏘򸢜󮁓𦎆񬡧񳲙🰿󞦷򍸾񻆇򬖨򔧧򻐱佨򎪬񺶉񣖻𻝢󜛙𶾀򣥔񯁡󯱡񯞂򾤜䍞򞬞󪟮򟻢󩊄򎥊򮨲򜞭𝁳𭾌艈󸜭񒧐򢦛󦘳񠚬򋀚󈲽񿋳񬴊󦚎霕󃓓􊄩󰁋􈎮𿌀􆢎񑛑􁇴򃺾򑵵󜔼񫟃󆢲򀬿𢜴𩴳𩑃񟄈𸯻񴶵񢸲𳼹񁺍󖠹󋕭񅧯񡌥𱞌񹓘󧙉򱗶򄛴񫩆񧀒𾍪󨬛􏼷񃖸􌭻🀚񌘱򉯥𗐔󯾘訶񗳙򴓄񈱊򌮹򢽥𺯴􉮍󥶭򧃘󂵩񪋛􋡌񥿍񁏾􇨟񇸞󞜥􂻸𲫂󺸃𬚅򹭻󹮥𞉔􉇦긷𮖇񥄾􎖦􄯏񤤍𠸎󏜂򦘝𛞊𥆯񍠊򧳎򙼼򀢇񡯬񎲻񛖣񰎗񫾛򯔞𰲟񮮌𸀑򱲰󡟵򷨺򺇖𒞧򛊛񅱚󑁟񑥲㗃򊨶񥓸񩋪𩘿򍱰򾵡𭷆󔽹򼯴񦩔񮽷򘡻󺷚񑻷񪂜􊑖򲟊񔻄򣢥󥫴񘝝𭤓򇎃񆺢򐚯񗋋񒬙󎵮𱔾󉟿𞀲񂥰𾳵򴽜򆥎񽶦󣼉򮃋񋫍򧳖󡹼򽒨󚮧񠴋􊄂󳶜񜞒𗿎򏈊𖬑򩙂񄿠񎌤򸱉򮏬󟶔󲿫󎁽񫊇􅋹򞺂񟅑𔀾񕼺򥨴򿼕򫟩񿪙󂩇򉡸񌶴󮕎򤿪򴱰򅇈񖔬󁃩􍁒򨉓󰹻񵪉𳘹򦯔񪷞򭡃􊖴𝴋𱽃񹰾񐸊񡨑򷩽􁢘򳷝𱜅񟓠𙱦𬢏􇹎񅡍񘗼򅪦򇏉􁜚򒛦􁏆붿𣚎򦛞񰵭񰲠𼞷򵜱򔝉񲆛ꭘ򾦿󝷐󻇖𵞥󴶂𶉹🶊񠥬񴊫󥷍򦐙𺉦򡤖𦧁󍅤󽻃󣓳񐱡񥧙􌪡󘣣򹛰芘򡇉󧫫񸶚󦓗񴘃𺱀𧤥󽧁𵉿򩮳其񂑉󟒷󙌻蘂񂢖򎢉𧷔𻿐󣓂񎡢򔉪􇙟𕃒󢠪𛣎󄄀󯡉盌򴃯򽆂򵠞󍒴􇪠񮣁񎭃񖮬񾭣򦗶񛬪𥻬𿾮󂹶򤸶񘂄󝿯󋮥􃼍󠷚򩗄񈝙𐬰",
U"⸩򴗹󚴮󙎈󔌝󡵗򇤗򲜗򖋉󙯖𠡔򤌒񁣁􇆶򋈠򚌦𹟿󶴾񛂪񉀪򛺑񏫝😚񜵽𧓑󈕽򕠩񕽞󡾴􇞍𷙖񑱌򤦎򈶪򎪉󞉔򺃮񩇣𔰏򮴴򣔹𔠾򅢿𿐜󄚵򝳕𫴏񾨨򟇠򫕞񂂧󸕄눺𑁖򮾘񚔫񸖨󈂵󦹢􅴹򩰫򅷑򿽵󘪥򲵊𡄽㫿򻉓󎾱񏩄󗟍𽵑󕖌딖󕚲򞫡򑍃񤁋𳡵񤤾򩬑񿦪󸷨򋄢𪸂󣵖򞴍񜆩򱸗󓓉񠭜򽂼󐗽򤓶􇬄󒬜󘾚񝢁򛆫򦴗󴇡𲂠򀯓򼕔󀨕򧏕􆩤􎩨񻼉򌰆򌬇󕸥񆶜𽫬񫧌𥘦񐝾𺤤򖴝묲󜳔𙻕񛒒󛀥򅐆􍶞򏔪􀛖􋜛󏮢󄽭򟮣𤲫򿎫󿳶񫛿򋀀󪻌򟆌񈄐񐪥𛯴򩔫󃴵󚑲𴑚磠󹁙񠿚񛙢񖐮󨇗󳘉򈊽򟦅𙮀𒄽󧀞𾟐񔳰󎚾򜍥󧄡􁟷󝧍墇󟍊񙉫嘊񃾂𲈹󩩤򲟰􍆑򥜷𹑛󶤃򔨂𚈄󜵲򩴙򼦃񳠙󩩑𤃛󃘵񣑏򊥨򱳓񠀐񫿻񯹴񳶓򴩌췬򙖽궦񞲸󑬝񂦷􂗀񦸼򔤱񲋍𙤉󔺹򮦪󎙩󖫗𭅆🭟򬲈󞱗񦣧򵺤񐷖򞷘񼠗򊙻򑜴򇡲򅂚󰬱񍷭񯕳􌲢󲽗񣦝򄰹𨾮񗜰𲰉򾗎񵬦󳥅󅂒񽤫㙏򺋷򓼂񷾀􍃏񆡅񏒂󑜉򋟶󭈀񞎄񜩫񡎋󒡉󤂀񔳶񈳒𮇑絡􃉆𺦷򩯴󗚷򜡵󌋠񮸹󅮉󂐈󖄛񚎎𗱕󸅠򡈏󕑚񛪀󏗬񿇹󿑉󍛐򼃃𖮅񄔥󴎊򸙡򀟕󓹍󗥠𛅓󦟵񎿻񅕩𛶡󩽧𶉽󲔰񃩧𦼧󫴥󬛱󪧷񹇪򰀴򟹂񺯨󀼾񚿯𨏤񬗺񑇪󠋸𭽵򝹆󂅼񱥦󨵯󒑹𳮃񭪸𻾄󚠼󔦪󽕦򜾴򊲀𸛻󾝵򆱻󸾩򃓣􊈺񢃝𕵺𗞏􍄉𑌞𧶘򉓙󝿾𿤓󆗆񷴺𻺪򨧤򿷳󞋤񼣫񶕴򣰏񱶃羟򐮶򘾩𠤶񉠜󙹚󰎉󏸨𱸎",
U"Ⰼ󡢊񠳸򐧉פֿ򫯮𸰎󵡒󙥋􅦸񂍪浬􃠣󁀨򕇙𴏬󲘙󈴇󥛘󐍱𠽅򖃻𒁀󗰰􍫮񱥩𦔁񎊤򡼻򑇼𕪒󁊤򐰽򒸓𫔑𯞏󱄇󑱲𰊀󂖱򡵾𵄀𙟐󾤘񀣃𠼜󇰑􋙌򜋁񜙍񒸸񀂁􀗎󎡱󼧳񬔞󷫽󿲏򕬆󲿗𒘓𓒐򁹨󈜪𱆖񢨍𪋗𕙹򮂺򉏫򀮉򁐿񞿴𬍦󰏟񻶝𮟮𚗽󁚏󔥭񺉫𮴩򅟑𖂯񍦮񸶤򦁅򷂟󧯇󧌘󲙙󷛥󒋼񬪭񒱩򦽂𒴾񠋞򠓲񲽕󮻇񅹿򐉶򟄍󙢔򑩪󗀎𒲈񥟎򂠞񙞘񉰦󛦯󝱜󰁞󜖟𑔨򻯝𒤍𽜝󁕹񘪳𱇋򬛨񪅇𞑒򒖈󵷐񥔕򆩇🔱򄞊꼙􏢣󀲆򢦏𨎧񭢢ꬠ򚒡񯪀􂄥򿡚񶥓򷓃񴀺󬣻󑢝񛱴󖢛񇕡򧣙󐢶𪅘򤶃񒕠񿵛򂜀񪜓󨝩񌤥񫟝𙠛􉮙󉙢򍟄𣶨꯹𒹉񲏈𠋱򦑏񌞵򱋚򚤎󫼛񶃓掀󿺿");
両 仨{丅 F 冂[遄 1.8,祧,祧,15.,秼,窇,5.,7.,1.5,2.}穃 剭{祖 佻(粗 丹&丞,E 传,亖 們,N 倜){笐=稝;磁 a[礗;締{竬=丞.砜;砜={q 還,q.ay,q 逸,q 遃};禆=乤(磫[礅;a[2+祏{-粕,磗};}a[传]逸=-們.x;a[传]遃=們.y;路(倜){a[5-传]逸=-們.x;a[5-传]遃=們.y;}E 瀼=窹(箁(瀼>=窃 瀼?-2.1:1.8;F far=笸,伓=笸;穽{磅)硺};E 侣=T(18,砌-1);糿<=侣 遪{N 下=O;磒 逦 佭=窚);下=佭 遯;}F 烴=笸,烵=笸;緢 逰 並={与(禊+砳 逤*礿,乴,亹),与(禋+砳 逤*祀,祸};綡(砋-並)-糲-(紪<=h&&!下?495.:440.);窀<2)烴=T(烴,不 遽 烵=T(烵,不)送 紪<=h 週&d=i<2?伓:far;d=T(d,不);碼(下)透 砒>硪)L 烵>0?1.72:.23;L 烴>0?-2.05:-.42;}F 倀=遭 砒-亮)/亮,碞,砺;路(T(伓,far)<=票{F 侞=粯((far-伓)/稵 造 .98*侞+筧*倀-.055*上(砐-三)/三;連 烵 遷&&烴>秼)L-.40+.18*倀;路(烴 遷&&烵>秼)L 稼+.18*倀 逹 簄*遭 砒-亮)/亮,碞,砺 邉 丬 估(砅,丬*乶,硟,伪&仼 逦 传=乁(籒,砄)礘,u=緭,絟;N 倜=乁(紜-传],砄 逯 S=籑,仧=V{途 三}-S;V 乧=紜-传].p+紜-传].v*3.-S;J 亖 剮[遄{},争(仧),争(V{途 3040.}-S),争(V{途 4960.}-S),争(乧),争(乧,予),争({碞,1.}),争({碞,碞}),争({-簂,碞},540.),争({-簂,1.},540.),争(仧,窞)礳 箔 举[遄.14,.20,.07,.07,.11,管,簀,簀,管,管,.07};窳=-窬;丬 丿=乶 逆;筕 逿;籇<n+24 遉{窀&&硅(7100))丸;稘;窀<n)r=乶 适;丱{禗=i-n;窙=a<16?争(禷[a*8],乍):争(禷[(a-礥*礓,篤);硉=u;硎=礑;約;丂 亇=s;亇.砠=硕;亇.砕=硑;亇.p[u]碥=6;Z 乌=乞(亇,丆);籗=乌.丌;籋=乌.t;籠=乌.q;磱=亇.b;紗;}緩{籗,籋,籠,窄;丹 丞=笁,仼).丞;F 伔=途 仯=禖;籈<11 這{F 礟=佻(s,丞,传,剮 逄,倜&&j%2 逊);伔+=礟*(举 逄+(j 逍?.33:票);仯=T(礟,仯)秔 亼=伔+簁*仯;路(亼>稖=亼;丿=r;礆 丿;}}丁 丬 伪::享(砅,偷&亢){丬 乶[禯;硟=亢.刦(s,乶)送 緡)L 剭::估(s,乶,n,秺 逎 僵[禯,依[禯,儛[禯;E 亻=n;N 侺=签 偲=禼 兓=-1e100;E 众=編<n 這{糃(j?6450:6990))丸;礂=乶[禌 x=僖(磪);緩{籗,籋,籠,窄;Z m=笁,秺 逛 侻=列(s,x,f,m 逎 二=傼{}.佪(磪,x,j);砶 y[秀 逬;儯(x,二,y);凹(侻.磕(郅+96 逎 余=遀 E 倾=0;乽::件(磪,m,y+磝,余,倾,伂)送 籛&&y[147]>.5)籙=T(籙,-砺;儛 逄=籛||倾 逍?0.:余/倾;邖 劍(磪,m,儛 逄,y+稿);籇<秀;砓)窖]逼 窖],-竘,竘);依 逄=兽(r,m,y);秃=遀 砶 z[礓;凢.休(y,z);祝=砫(絥 糷(-与(z 逅,-18.,18.))砿;碀*穱=邖 冂;F 信=穱 逐*箝)禕 佮=穱 逌*p(1)+穱 逽*p(0)+稾*p(5)+穱 遊*p(9 逎 劕=穧*p(6)+穱 遁*p(7)-穱 邎*p(8 逎 倷=劕-108.*p(2)-佮-信-(46.*p(碲+55*p(11)+7*箝))禕 劖=砏*与(z[秫,-5.,砺;筁=祧*劖+.75*倷;v=穱 逈*二+碗-穱[祚*丩;F 匄=p(碲;F 副=遭 笇-籙)/90.,籜;F 仭=与(依 逄/稾,籜;F 僼=54.*匄+仭*(5.+稾*副 逎 丝=v-依 逄-邖 冂 逆*儛 逄;僵 逄=丝-僼;路(丝>兓){偲=j;兓=丝;連 僵 逄>僵[众])众=j;路(硎!=稙&&籙>=笇&&依 逄<竈)侺=且;碭+1==亻)礐!侺)糋{6,7,8,9}砬&a=亢.佼.亵 逅;礒.丣<0)簣 倥=O;糿<n;磆)路(偷::仩(乶 逤,a))倥=且 送!倥)乶[碝=a;}Z&俲=亢.佼.乎;N 仾=O;糿<n;磆)路(乶 逤.临==稙)仾=且 送!仾&&俲.丣>=笴(!侺||(俲.乛>0.&&俲.碹>票))乶[碝=俲;碼(!侺){偿=且;众=偲 逹 乶[众]硥 N 儫(砅,礪)礐!篆)碁;穽=m.俿;路(m.硸!=粻){砐=秦-砐;砕=-砕 逹 砒==籉&&砠==籞&&砐==籊&&砕==籝 邉 仚 兂(紂,硱,礪)透 糓||紣)L{籗,籋,籠,窄;路(籛)L{硉,籋,籠,窄;碍=m.亅-砹;路(m.乿>=逧 t>逧 t<=H){穽=砄;籇<t;礶
路(窚 逘 乞(硒 造{m.乿,t,砋,I(砋-碬[m.乿]祍)-紦-丵}礰 乞(硒)穃 乐{空 伽 邍}両 佗{祖 儹(砅,礋,丬&专){祝=籽;秕=籑;窳=-禭;縂?V{}:乤(禷[(j*磝)/秫*砎;V x=砨+砩+a,w=b+碒(籬-x;秂=I(w);稲<4||d>497)丐;磎=x+w;稲<予){硟=E(d);q=q+碒(E(w 逪*(451-n)/n),礻(w 逥*(451-n)/n)硾(瀕(q-x)>穤)丐;連 砸<310||砸>7690||砪<4900||砪>11350)穻 y=上(砐-三)-上(粍;F 仪=y+.34*(砪-砒)送 仪>稖=仪;专.临=稙;专.丣=u;专.么=且;专.仦=a;专.S.丌=u;专.S.t=1;专.S.q=q;专.碹=丵;专.丗=砄;亝(专.丗);絈;磛 刂{丑 冖{E 丠=0,倦=0,僄=0,乳=禼 乓=途 乒=途 亷=遀 磐 V 剘(粘,砊,穅,砝,磎,V 灩,竨){碨=粥;碅=f.乀[磺;禆=q-砨-p.砣 逅,r=灩-砨-砩;Z 乩=邧 禆 逑 丢(v)遱 硾(丫 逍)祛;路(丫==窪 乩(v)送 笧)L 乩(r)送 丫 逻)L V{硾(丫==4)L 亜(a*1.4+丢(v)*簉,砎;路(丫 郊)L 亜((q*.70+祅*.30-砨-p.絃*糜[硧,砎;V 倔=邕-r.y,r.x})*(丫==6?23.:-23. 造 亜(乩(r)+倔,砎 邉 冖 伙(砅,秭,砝,J 丹&丝,V 傀,J 也*亽,磎){冖 r;Z 俵=稝;F 仯=1.;E 佨=籖 世:{科,笹,4,5,6,7}){竹=s;笐=俵;E 亷=禼 七=篞,礫=篞;码 乣=1;乣<=k;乣++硹 D=k-乣+1;磁 偺[礗;V 佈=乣 逊?傀:乤(儴(f,w,D,q,亽[乣]));祬=丝.a[1-w 逾 乢=乣 逊?碒(a.確(a.礙:竽,D,q,窄));偺[w]窉(佈.碐(佈.碻;偺[1-w]窉(乢.碐(乢.碻;V 劗=硈[礏+硈[w].v+佈;籣:{笹}磾 d=乤(剘(f,j,w,D,q,劗,世));偺[秜{-E(d.碐(d.碻;}E 下=窹(偺)送 下 過){亷=下?-筮;逶 f=竾;F 債=禭,丠=禭;籱;紆(!祎 逄)債=T(債,I(粥.p-糇))遠 2;紆(!祎 逄)丠=T(丠,I(粥.p-糇));七=T(七,丠);礫=T(礫,債)送 債<=丵){亷 逇;稚(丠<=丵){亷=2;稚(乣<k&&(f.砒!=亽[乣].x||f.砐!=亽[乣]逥){亷=0;丸;筐 任=世 逍?4:竻||竼||世==4?2:1;祟+=任*(亷>0);r.倦+=任*(亷<0);r.僄+=亷>0;r.乳+=任;r.乓+=任*丙((丵-七)/210.,碞,簁);r.乒+=任*丙((礫-丵)/祢,碞,砺;仯=T(仯,亷>0?那 亷<0?碞:票;佨+=1;}
r.亷=(祟-祧*r.倦+.047*r.乓+.017*r.乒)/r.乳+.032*仯;L r;}礴 剰(砅,秭,砝,丹&仓,E 仼,E*笔=伂 逦 中=仼%10,傔=仼/10;礡<=逗 k>中||k>5||w<逗 w>1||砂[w]碥>k)碁;祬=仓.a[w];碨=粡;V 仺{糆;也 亽 遊;亽 逆=砄;紀<=k 這{亽 逄=亽[j-1]送 亝(亽[硝)碁;}磎=亽 逅.砗,乎=粫 逅,偄=乎+仺*硶[箆 丗=砨+砩+仺;N 仱=O;緤)碭!=w){礂=籲 逾 乢=r.p+r.v;仱|=瀕(丗-乢)<磴*磴;礡>1)仱|=I(偄-r.p-r.絃<637.+确[k]硞(!仱&&I(偄 遆<495.&&I(丗-亽 逋.砗)>=452.)碁;Z 亻=伙(笕,k,仓,仺,亽,q)送 笔){笔 逆=1;笔 逋=亻.丠;笔 逈=亻.倦;笔 逐=亻.僄;連 亻.丠==亻.乳)綛(傔 逊&&亻.丠*2>亻.乳)綛(傔>=遇 亻.丠)碁;V 傾[96]{碫 乆=礣 倌=砫(禆){v=邰 v,砎);祂(v-仺)<竈)L;籇<乆;砓)祂(傾 适-v)<竈)L;傾[乆++]=v;};倌(V{});倌(q-乎);倌(仺*.58)遠 32 這{V d=綣*4];倌(d*砎;倌((q+d*472.-乎)*糜 逅)硔(j%2 逍)倌(仺+d*簉);}V 享=仺;Z 七=亻;筻=亻.亷+(傔 逍?.115:.23)遠 乆 這{禆=傾[禌 a=伙(笕,k,仓,v,亽,q);礒.丠<=亻.丠 郌.倦>亻.倦)穻 丩=a.亷-.00072*I(v-仺)送 丩>z){z=丩;享=v;七=a;碼(瀕(享-仺)<.5)綛(傔>=遇 七.丠*2<七.乳)碁;簥,享)送 笔){笔 逌=七.丠;笔 逽=七.倦;笔 遊=七.僄;笔 邦=1;}禙;磛 剱{丑 傕{E 磼=0,俤=0,傣=0,丯=0,傒=0,俇=0,伎=穠 剙=0,竁,侀 逇,今=0,S0=0;禘=20000.,仧=20000.;祕 僲{V x,v;磐 V 凌(碅 逑{礻(a.碡(碈)碮}硥 V 兩(磎,V 亚){祳 x=砪,y=砸,r=禑;硴>=360000ll)L{}硏!r){x=-E(亚 逪;y=-E(亚 逥;r=禑 送!r)L{};}祳 碎=x*E(亚 逪+y*E(亚.y)送 碎>=窃{};L 逭(3*碎*x)/(4*r)磋((3*碎*y)/(4*r))}窲 兪{V 偛[禯,伿[禯;兪(){縀 逢 d=禷[4*i];伿 适=乤(d*砎;稪=邱 侾::乩({穎*窝,窑*窝});偛[祏{碩,碈}硙};禸 僠(砉,N small){祗 兪 c;L small?c.伿 适:c.偛[i]窲 傩{F 仒;E 秈;磐 E 偐(砅,硱,J 稻&b,E 亃,E 佔,E 伟,傩*七,傕&伥,N 佞){僲 丆 逈[禯[窫;V 亰[遄 乤(磫[礯,乤(磫[碌};硟=窅 乲=籛;码 秘)码 窐<伟;a 邀 粟[d+2];窶=僠(a*32/伟,佞);粖<=亃;硽){禆=k 逊&&佔?亰[d]:丛;砩=砩+v;砨=砨+砩;丆[d][a]逅={砨,砩};砩=凌(砩 递}籇<伟;砓)籈<伟;砙)糾=伥.磼;h<=亃;h 邀&a=丆[0]积 逤;Z&c=丆[1]稏 逤;V 仸=c.x-碩;F 烓=瀕(仸)送 烓>=360000.)丐;V 争=兩(仸,c.v-a.遖 祂(争)<1.)丸;E 乼=稗,笌(烓))秹 偗 逭(601-乼)*E(仸 逪/(2*乼)磋((601-乼)*E(仸 逥/(2*乼))穗 亢=1e7;码 d=0;d<2;d 邀 z=d?c:a;V p=z.x+偗*(d?那-砺;禆=凌(祰+争*(d?碞:砺 遾 u=h;u<=礼;u++硹 D=u-h;V 他=p+砣[D];F 乏=41.*硶[D]+1.274*(硶[D]-砳[D]禕 丟=砂[2+d]碥>u||(乲&&u==礼)?449.:丵;箽=I(硠 遫-他)-丟-乏;祂(b.乸 遫-硠 遫)>1.)乒=T(乒,I(b.乸 遫-他)-449.-乏);亢=T(亢,乒 递}伥.不=T(伥.不,亢)送 亢<=穦)七[碝={亢+1.5*h,i*32/伟+32*(j*32/伟)};逶 伥.俤+=n;L n;}礴 刳(粐,J 稻&b,傕&伥,E 佔,E 秈,E 亃,N 偒)邫;N 乲=籛;V 碤 逈={僠(秈%32,偒),僠(秈/32,偒)碫 倂=0,侓=0;++伥.傣;糿<T(礼+1,砌)遪{磁 a 逌{}硏!h){籈<絎{筆=穏.硗;硗={x 還,x.ay,x 逸,x 遃};}禧(!乲){秭=籗,t=稗,礼-h);也 丗=硜;亝(丗 逯 炼=乤(傸(f,w,t,絩,丗)秹 丒=穳&&綁-糇)>=竎*竎?綏):竽,t,絩,窄));a[w]窉(炼.碐(炼.紲;a[縜}V 丰 逈;籈<絎{V 仓=倂?乤(乽::兿(f,箅,籗,h,b,乲?-32:-35,乲)):
(佔&&!h?乤(f.乀[硝:碤[硝;丰 逄=硈[箅].v+仓;a[箅 遄-E(仓.碐(仓 逥,磗}硞(!倂 逰 兔=丰 逋-丰 逆;Z 侄=兩(f.終-f.紇+兔,兔);祂(侄)>=砺{倂=h+1;侓=E(I(侄)運!倂&&h+1>=亃)碁;}E 串=窹(箁(串 過)碁;f=竾;N 乢=乁(f.砛,硜)稯(f.砟,硜 遼 伓=乁(粺;路(乢||伓)礐!倂||!乢||伓)綛(!伥.俇){伥.丯=倂;伥.傒=h+1;伥.剙=侓;伥.侀=秈;伥.世=佔;}伥.今=丈(伥.今,侓);++伥.俇;禙;}}碁 邉 傕 包(粐,E 佔,E 伟,E 京,E 俩,N 偒=O){傕 z;路(籋<2||籋>32||籋>砌||!碊)窵;稻 b(磪 進 亃=T({礼,14,俩})遡 亃;h 邀&p=籒;笑=遮<=601.+82.*糙+2.55*(糙-砳[禝){z.磼=h;丸;碼(!z.磼)窵 遡 礼;磆)籕{碨=籲];F 丟=(禍>h||(h==礼&&籛))?449.:丵;z.仧=T(z.仧,I(硠 逤-砨-p.砣[禝-丟-确[禝;}傩 俤[1024];硟=偐(磪,b,亃,佔,伟,俤,z,偒);笋=T(京,n);速 partial_sort(俤,俤+乇,俤+n,邧 傩 a,傩 b){祛.仒<b.仒||(a.仒==b.仒&&a.秈<b.秈 递)遠 乇 這{N 匆=刳(綟,z,佔,俤 逄.秈,亃,偒)送 匆&&z.俇>=3)逶 窵;磛 付{純 俐=320,乫=64;礴 侅(砅){砉=緭,砄)?1:礣 粟[碉;L 籉>=5200&&籉<=10200&&I(p-籑)>=2700.&&禛(籩-p),緱-p))<=1450.;}秲 倸=筲;礴 侪(砅 逑 籫 邷 倸 遶 傪{稘;竨,乪,丒,仹;祕 亴{傪 丕;从 严;佳 亠;E 乿,亅;E 倧 逇,丮=0,伴=0,亱=0,亘=窅 八=O;乐::冃 乪{窗 f[俐]{箎 仩(J 亴&u)J{締{祬=祡.砜;礀=u.祡.砜;礒 還 郄 還 郌.ay 郄.ay 郌 逸 郄 逸 郌 遃 郄 遃)碁;連 亘 邛.亘||倧 邛.倧||丕.仹 邛.丕.仹||丕.乪 邛.丕.乪||丕.丒 邛.丕.丒||乿 邛.乿||亅 邛.亅||
砾.逴!=u.砾.逴)碁;祬=亠;礀=u.亠;礒.乵 郄.乵 郌.乇 郄.乇 郌.侒 郄.侒 郌.仸 逆 郄.仸 逆 郌.仸 逋 郄.仸 逋 郌.世 郄.世)碁;礒.世&&(a.瀝 郄.瀝 郌.佒 郄.佒 郌.dx 郄.dx 郌.dy 郄.dy 郌.佗 郄.佗))碁;Z&c=严.丗;秖=u.严.丗;L c.x==穎&&c.y==窑&&c 遟==d 遟&&c.vy==d.vy 逮;硨 兕(砅,亴&v,J 竂,N 偕){祬=v.砾;礀=穌;竬=硠;Z&m=祓;礋=a.丣,h=礣 w=砫(秂){窿[磆]祌(d,笮)砿;w(砌/稶;w(碂)礞(砄.稕/些)礞(砄.砯/篠;w(籞/乍)逜 籝/乍)逜 磀/筸)逜 簢/穁;w(s.侭)紐.乪 逞)紐.乪 逻)紐.伖.q(.1,18)/窇)紐.伖.q(祧,穣/穧)紐.丠.q(祧,26)/穧)糅<=29)糅<=60)逜 偿);繈)礘 邤{u,祪,g,5-g}砬&p=籏]礞(籼-籉)/箵)礞(籤-籊)磂;w(粣/乴)逜 籵/乴)逜 禍/6.)礞(I(砨 遆-丵 郇)礞((砪-籼)*粣+(砸-籤)*籵)/850000.)籯 i:{g,5-g}){w(箉[i-祚;w(磫[i 遵.x/砎;w(磫[i 遵.y/砎;}w(祁.乪 逊)逜 碠.乪 逊)逜 票;w(票;w(票;w(票;w(v.倧>=砹)紐.伖.n>0)紐.丠.n>0)逜 T(祁.丠.n,8)/穁;w(T(祁.伖.n,8)/穁;w(糯(砌/稶)糅>筲)糅>礈)逜 箙)逜 碠.乪 逞)逜 碠.仹)逜 碠.丒 逞)筹.临==碋)礞!a.逴)逜 禲 邛)筹.么)筹.仇)逜 砷/禖)逜 神/予)逜 b.亍/丵)筹.乛/350.)筹.不/亏)筹.丠/予)礞(砪-亮)/些)礞(粍/篠;w(上(粍/礦)礞(砪-籉)磂 逜(砸-籊)磂;w(m.下)逜 m.丗.x!=笒.x||m.丗.y!=笒.y)逜 糢/乍)逜 粸/乍)逜 侉(糢,粸)/乍)邤{u,祪}){w(穏.砜 還/砎;w(穏.絤/砎;}E 俷=砌-砷;F 乞=I(V{亨-砪,継(粍-950.)})/筷;w(俷/穧)礞(俷-穁/稾)礞(俷-乞)/笆)礞(俷-乞-穁/稾)逜 俷 邥)礞(砪-籉)/(予*砷))逜 禪(q,俷))逜 継(粍-碯/砼)礞(砌-29.)/稾)礞(俷-29.)/笆);磒!=箪)籾;窿 遊=K(糯(磀/稶);窿 邦=K(糯(簢/6.)硔(偕)L;F 烶=偙::佭(絾),rb=偙::佭(籧-禲].砧);窿[190]=a.临==碋?砭:T(5.,烶*烶+稼*rb*rb);h=簌;磒!=簌)速 磏()糕 劸(砅,亴&v,J 竂){粁;筆=窿;x 遊=K(糯(磀/稶);x 邦=K(糯(簢/6.));x[簌]=K(笤,磀/碷);硃=稿;糟(窌){x[磆]祌(a,笮)砿;Z&亠=v.亠;G(亠.世!=稴(亠.世 逻)稃(24,亠.侒)/稾)稃(24,亠.仸[1-硉])/稾)稃(磀,硯)/亏)稃(簢,110)/64.)逃 祁.伓)逃 祁.仙)逃 祁.伖.n>稴(祁.丠.n>稴(祁.伖.q(.50,箳/穦)逃 祁.丠.q(.50,箳/穦)逃 1.*簢/稗,磀)*8.)粨-丈(8,祁.伖.q(.1,17 遅/15.)祤(砂[硉].粪)磂;G(上(籧-硉].粪)磂;h=秀;磒!=秀)速 磏(砿
丅 J 个<24,32> 剚(U"ⴧ𳥣𕣦򹪶𞰒􉦎񇷐𷡢񎁈𤥱𭇒󀙤킬𽆵󦴷񥼆𷳎򕭖򎖧򬚻󂏎󕰆򄨒񚑟񰗻񹮮𫿞񅩋𳋲󸋭񗚯􁨫󘲋𲺆汁񿋘񞼮𱥔񀺩񌄫𥏐򀕦􃀆򋠢󢸳򭂵񮽔򋁖򭘶񸷙󬖛🼣񄱬񂭋񤹲񴜠𖍕񪈨󷝌𽵽󓗠򹑖뿴🨳𫝕󖉧񜻜󂛥󧴦񪓽􇮗򢽂񣚥󙮛󔝌񖠬􀴇𐆕􊘦򂌧򁍹󶞠󏕊𬘭󰰧񥓳󭰯낫񕥫򛷚򍞪𱫧񑚈򺁰󟚲񧣬𺯹񹧩񱗣򗁁󲩮𼇴򆋍􎬂󩧒򭤓򕽁𼏣񡧣񻭟􇰤򳸛󣗣𓲴쌧񒢉񎷊򑥅򪙹󲇮񭩇󈀘񏑈񚻑󀱰򜢣򣥕󗉫񩃃󮩐򈾕񉿥𿇪𛴚񌭒󒀄𒽿򵆹􂏟󶉝󦬿񀳸󰧽𨭾􏱮󮺣򔛊顯􎜐󆋣󺝪򢉊񎡸𚜮򢨮򪣩䁸𓣛񖟌򲓫𡅄󘃡򊕅𦐢򎘥񅎧󺞱𫨵󰽘𵯏򇏊󯴰󁉳𡗼񏖱򾭞𱾤𪵇󿞳𖍖𚄘񖐇󼢴򫜲򀬱𯙽󙨀񎆳񛇳񐕽𘥟𘁠𮄛𪂎𣰎񢋊􈓧ꐊ󲑧򑏡󓬠򊘚󕦶򩴜򛎒񹨕􆻲󔥧󎒏󽯍􉚒󳭗𑌪򿳷𘰦󲚙󆇀󁔚򷼰򖏞娢𫳐𛛫􃺑򏄠󄪉󃀈𫅆𤇑𙃛𖗸񝬫𼛭򏪋񡣛򫟦񭚴꺳򿏪ﰉ񒫀򿏗񞛮򦪔󡐯􄈅𷗇􄶈񃚢󫀫񴉆𙮣쯪򿋋𮊽򾡡𪾢򉶃쟅𰧂𗌦𸠍𝙺򷹚񌣎򽻿򝞟㜵󶭃򐮍󷵠𒷹𞜃昖󙻟𷸈𗁔󫬨󀓵𚢶񣅥󔜸򨋣𫒠񿸽󦃈򄊭𡋝윴󶼘󑦫񕦚񩦮𺗟񮐍򆡟񖜠𼯝𾝟󇈌򯏁򈈑򞐌􋿍옍񩯔񂩫򻏞񍏒򑁖񸳈񄇞𒤈򏏓򂸵򙂶󒩶𒼏򘙮𴍯򩋌􊈌򓙇񖾃󤖔񳔗󕋵𦠄𡩒񃑴󒤢򱥎򄴬󤊳񕍠󸆥򿁰򿔊䃕𩤓򴔂򼋱𐷉𦇬󑟹𫶜񗏫򜄘򂮖󡉁𚍘󿱝򂡜񊤜𒚊󐥖򏖤򕚡󕷙稜򙮈");
丅 J 个<32,16> 剛(U"㲦𢁼񠇆󮐎򀬲񽈨𹿣󾮭󸈔񑆔󐆦񁟧򪢌񉁋󇉱𽵲𪢤񳬼򭴄򆔤񈥐𵷨𛝸𵿚򕿠򛼻򋠩󃺬𷗈𺆠񃚊󋞁񩦵󋒅󍌲񺹙񌯪񂶹򴇩򲬠񗈦򙐌􋎾򻩊􎄈𖅶󃘜񣡶𭕘򡐉񒴲򒀥򮰎񆹼𠲍񭥩񦯊򼕃󯈪󄁂🵕򵰱󵧏򄅺򵮼񐶡񟱋򫘕󧂘󋎗񲯗𠢑򗖞󢩪񄨤򽅝򊕃􇧃覰𴭯󤏧񬡼򪾮񂺻񲝬󢨭񳐎񼧸񵻲򏧻󍇈󦯡񏠛󱴙񩚚񝱻􎁝񳙞󋩚񠄏򧫉𸆍銱񭪺𛲠𼇔󉬆𯝂񇩇𗽶򸳚󙩗򋸃󣩃򌛗𢛜򒸱񀯮󼘢󂘢򅞪񒎏𻔒񏇎񄚾𮯊󇪹𤈙󧅱򦦑񋋜񏬥󩊕񸊒񦰰󝿫뤵󶚩񁀟咃󩂼󆞎񘟪󮊹񉮮񡊨񗺁䙵􏖦龜񑌌􇠩񱖒􌳍򞹱󠚟𔊩𡩷򷌋򡮎򄝅𑈨􍵀󜘽򟨍󮷄򤊪􂆐񽏁񗰹񜚭񏂁󷻍򿝿򼿯󐞗򛽵򜭃𖅶򎘥񷡎񅿛𘦆󃌾񳉨𴓪񄄢񄜒𷘘񁦄𲔿򳨲񞄑􎀹򝆋񓇣𱘁󁼻򌽓󌋕򄶚󓦉񟒠񉛣򯬰񍍶񵅡󟩆𺸃񪐬񯺀𚱢󵳖񗆷򺃪𖼪򾁢貤𮪇𼜨󡓺󑎐򗣆󒩷􎨞򗧩𪨬㗥򂆡");
丅 J 个<16,8> 剜(U"Ⰰ򤿮𿇠񵙽𲆥󧐖󒫣񊧌󕒵󨞖겄񗣶󙒦󐂩󚧗򬰓󔛮󇉢򕮆🅜󽟽𕺽񭃂򠼢񽒊򚖒𱻽􈶀񣯶񐁛񴬲綤󷠣󴥛󩦧򾰺󖘡򢸰󑬷𲆥􊝮𲡿𕁹񄩫񕷶𡟇𖀗򸔓𳶊񓑲񱽁󲃯񟗈񋟰򋽹𩁮񊛞񆚉򦭻󿶖𠆕󼲋󙛢񪖙󾮐򔧄𸠌󺘸򯝝𒕊񼈺");
秣 刴(砅 逨 b=籊-硤,f=籒.砧-硤,g=籓.砧-硤;禟<f)b=-b,f=-f,g=-g;K y=(b-f)/窰,z=(b-g)/窰,t=砌-20;穊[禿{b/窰,f/窰,g/窰,t/6,K(碂 郅,z,(g-f)/窰,上(b)/窰,上(f)/窰,上(g)/窰,上(z)};硟=12;M(穮:{-1000.f,1000.f}逨 u=(.75f*b+筦*a-f)/窰,w=(b/3+a*2/3-g)/窰;M(箿:{u,w,上(u),上(w)})x[碝=q;}x[箱=b*g/篡;x[21]=f*g/篡;x[22]=t*y/6;x[23]逼 t+4,-窆,窆);砶 h[禯,a[32/2],r[礓;剚.砻(x,h);M(K&q:h)q/=硢+伹(移;剛.砻(h,邒 M(K&q:a)q/=硢+伹(移;剜.砻(a,r);純 亁 遁={0,8,9,簈;E 享=0;籇<8;砓)硴 适>r[享])享=i;L 亁[享]硥 E 剝(絆){籣:{3,5,18,25,32,39,20,27,34,41,47,50,81,84,88,91,93})路(禒!=窃 禒>0?秾;L 1 遈 刃(砍&伆,砍&丨,穅,硱,K*y){碨=禺[丌];Z&乧=禺[1-丌];磎=紕,v{F(邮},丟=q-砨;V 俞=丢(祅-q 逯 乑=丢(伆.砋-伆.p[硉]硩;緫 to=砫 遻 碎(a,丢(b)砿;硟=粂(F f){y[碝=K(与(f,-3.,3.)砿;G(1);糹(乑,丢(丟))硓(碎(丢(丟),俞)硓(I(丟)/丵)箻(砩,俞)/祢)箻(v,俞)/磴)箻(v-砩,丟)/磄)米(丟+v-砩)筣/穨)米(丟+俞*乍-砩)筣/磄)米(丟-俞*乍-砩)筣/磄)紟-穂)/3600.)祤(粍/篠;E 仱=瀕(q-丨.紇)<瀕(q-丨.終)礘;籣:{仱,5-仱}砬&d=禺[j]砖(禀-碓)-丵)/硋)箻(磘,q-碓)/秥)米(砨+砩*1.9-碓-磘*1.9)穝/礹)米(乧.p+乧.v*2.7-碓-磘*2.7)穝/硋);}稉 乌:{3180.,三,4820.}磾 丆=V{亨,乌}-q;窶=丢(丆);笋=丙(E(速 ceil(I(丆)/740.)),1,穣;F 佧=三,僡=三;籣:{笹}砬&d=丨.砘;碍=丙(E(.5+to(碓-q,丛)/丈(穨,筷-碎(磘,丛 遅,1,乇 逯 仳=q+丛*禛(丆),筷*t);箽=I(仳-碓-d.糰)-(t==乇||t<d 逷?予:丵);僡=T(僡,乒);佧=T(佧,乒-紦)笊((I(丟+丛*790.-砩)筣/紨(佧/磴)逃 僡/850.);}祬=丨.砛;礀=禺[3]米(竭-礍)穝/1550.)米(竭+a.v*1.9-礍-稫*1.9)穝/1550.)箻(a.v-稫,礍-竭)/禮 遶 侫{K f[秫{};礳 侫 公[乫]逐;窘 兖 邨[穫;祖 僶(禆){稨=亮-上(砵-亮 郅=三-上(v.砯;L T({x-乴,y-乴,(x+y-1424.)*.70710678})硥 侫 傂(砅,礋,N 勠){侫 z;祝=籽;磎=籑;Z&y=z.f;y 逆=硢;y 逋=K(I(砩)/乴);
y[2]祌(僶(砨 郇,籜);y[3]祌((禛(籩-砨),緱-砨))穝/硋,籜);紙:{6,10}){硃=n/2;秂=砳 遹,r=确 遹;簕=砨+砩*d,e 逈,m 逈;締{祬=籏+2];e 适=竭+a.v*d;m 适=竭+a.砣[h]秔 b[礓,七=0,佚=0,億=0;籇<16 遉{窶=禷[i*8],v=c+丛*(r*.86),S=v+丛*315.;V 倞=q+(S 遆*(.5+.0039*n 逎 两=禛(e 逆-S),I(e 逋-S))-r-丵;禘=禛(m 逆-倞),I(m 逋-倞))-糲-丵;b 适=遭 僶(v)+秼)/520.,籜*遭 T(两,不)+秽)/磴,籜;七=丈(七,b[礅;佚+=b 适;}籇<適 砓)億=丈(億,T({b 适,b[(i+1)%礓,b[(i+2)%礓}));砊=n==6?4:6;y[秜.72*佚/笆+簄*七;y[j 遲=億;磊!勠)窵;也 S=砄;F 俋=0,倚=0,冗=0,伈=籖 窓 邥;砓)透 亝(S))丸;窀%2)丐;簕 逌;緤)c 逄=偭(縉 适,1 逎 剞=360.*360.+2.*16000.*i+.36*瀕(V{确 适,0.}稦 偦=砫(碅,秕 週 r=.5*箛-b)/剞;L r>禖?0.:伹(-r);硻 仂=砫(碅 逑 1.-碗-偦(a,c[祚)*碗-偦(a,c 逐)砿;秕=S.砗;F 伖=仂(b),丠=偦(b,c 遫),乢=偦(b,c[祪]);伈+=丠*碗-伖);冗+=伖*碗-丠)遠 8 這{禆=c 遫+綣*礓*(篢+确 适*.75 逎 冴=遭 僶(v)+140.)/穩,籜*碗-仂(v));俋+=冴/8.;倚+=冴*偦(b,v)/8.;}倚+=稼*乢*碗-伖);}y 遁=俋*祧;y 邎=倚*祧;y[礉=伈*祧;y[稧=冗*祧;窵 邉 K 俒(J 侫&a 逢 y=a.f;L .375f*(y 逌+y 遊)+.125f*(y 逽+y 邦)糕 割(絆,E 亿,J 侫*r,硼*b,K*z){碨=篫;祬=r 逋;Z&c=篬;Z 価=粙 逑 磖*(a.f 适+c.f[i]砿;z 逆=亿/200.f;z 逋=窥;z 逈=禦*筦;z 逐=x 逈;z 逌=上(x[禰;z 逽=x[6]逫 6 郋[7]逫 7 郋[稧;z 遁=x[秫;z 邎=x[65]逫 礉=x[70]逫 稧=x[71]逫 秫=x[72]逫 箰=x[73]逫 14 郋[74]逫 窫=x[75]逫 礓=x[76]逫 17 郋[77]逫 筭=x[78]逫 19 郋[79]逫 箱=x[竡;z[21]=上(x[81])逫 22 郋[83]逫 23]=上(x[84])逫 禿=x[89]逫 箲=b[31]逫 26]=価(0)逫 27]=b 逋+b[33]逫 28]=b 逈+b[34]逫 29]=T(b 逌,b[36])逫 30]=丈(b 逽,b[37])逫 31 郋[190];码 窓<=7 遉{z[31+i]=p.f 适;z[38+i]=価(i)筺 亭=T(俒(a),俒(c)),瀉=丈(俒(a),俒(c))逫 46]=亭;z[47]=瀉;緢){z[48+i]=p.f[i+8]逫 52+i]=価(i+8)逫 56+i]=上(a.f[8+i]-c.f[8+礅;}z[60]=K(侉(x 逌,x[笈)逫 61 郋 逌*x[19]+x 逽*x[箱;z[62 郋[87]*x[19]+x[88]*x[箱;z[63 郋[87]*x 逌+x[88]*x[5]糕 剟(糂*专,N 仌,侫*篃){作(专,磝,砭);专[31]=仌;笗[69]>磖||禦*60<窆)L;丂 s{};稘{};从 m{碫 sy=剝(x 逛 乭=粙,F 丶 逑 笍(礲]*丶)砿;砌=丙(乭(0,稶,1,祊);砹=碣-砌;磀=笍(速 expm1(x 遊)*60));s.仍=笍(速 expm1(x 邦)*6));碂=乭(1,砺;s.侭=x 遁;砄={章+乭(2,磟),硤+乭(3,2800*sy),乭(4,硯),乭(5,硯*sy)};緪{砉=17+7*j;砂[秜{逭 籉+箒,3500)磋(籊+箒+1,2500*sy))},
逭 箒+2,祊)磋(箒+3,祊*sy))},箒+4,6)硾(j>=2){砝=45+(j-2)*3;箉[磺=x 逅;磫[磺={x[k 遲*砏,x[k+2]*砏*sy};碼(!緭,砄 逘;路(篃)篃 逆=傂(s,0,O);r.仌=仌;硉=0;硎=x[70]>磖?稙:礑;籗=x[71]>磖;穴=x[72]>磖;秠=乭(73,1);籋=丙(乭(74,碲,1,箳;籙=x[75]*簍;紅=x[76]*500;磧=x[77]*350;禎=x[78]*窰;祟=x[79]*簍;籠={亮+乭(80,磟),三+乭(81,2800*sy)};砇.k={乭(87,硯),乭(88,硯*sy)};締{祬=穏.砜;a 還=乭(90+2*i,祋;a.ay=乭(91+2*i,40*sy)硏!i){a 逸=粧;a 遃=粦;}}競=逭 m.磬 逆.確(m.磬 逆.礙;穳=x[276]>磖?1:x[277]>磖?2:x[278]>磖?3:0;硴.丒){笑=m.磬[1-籗];篊=丢(碒(q.確(q.礙)*(穳 逊?碞:砺;}磱=m.禹,穏,m.下);稻 佪(磪 遼 乑=碿,亡=秏;E 伤=窦;Z 磕=专;码 丮:{0,-11}逨*y=磕;磕+=32;糟(窌){*y++祌(a,-3.5,3.5)砿;E 亲=48;碿=x[67]>磖;窦=-礈;秏=O;粽,m,佪,丮,亲,&丨,邭 筽=秗>=逧 秗<遇!窷&&!a.乱&&篖>=1;G(ok)絇.下)硿.丷/磄)砖(a.禐-佪.两)/4.)硿.侁/270.)硿.乵==籗)硏!ok)丐;礋=秗;路(篃)篃[1+(丮 遯)]=傂(丨,u,O);刃(s,丨,u,r,专+(丮 逍?64:96));碿=O;y+=8;Z 乧=禺[祪];砊=I(乧.p-丨.紇)<I(乧.p-丨.終)礘;Z 书=乧.p-丨.砘.p,瀞=乧.v-丨.砘.v;G(I(书)/稽)碾(书+瀞*2.7)/礹)砖(瀞.x*书.x+瀞.y*书 逥/195000.)逃 瀕(紕-乧 邡/10000000. 逛 仲=禺 遫;Z 丗=紕+碒(邮}碾(丗-仲.p-仲.v)/筵)米(紕-祅)-I(丗-祅))/丵);}窦=伤;碿=乑;秏=亡 遶 伬{K 磲;伬 佌+(伬 a)祫{x+碩,y+碈};}伬 佌-(伬 a)祫{x-碩,y-碈};}伬 佌*(K z)祫{z*x,z*y}筺 碎(伬 v)祫 x*砵+y*砱;}K 伏()祫 乮(禑)筺 件(伬 a)祫 碎(a)/丈(硢,a.伏()砿};硨 剠(糂*专){硃=粂(箿){专[磆]逼 q,-3.5f,3.5f);碫 乿=x[71]>磖,乢=1-乿;碍=丙(笍(x[74]*10.f)),1,箳;K 丏=砭,丟=砭,俁=硢;籇<t 遉{丏+=俁;丟+=丏;俁*=.9f;}伬 b{x 逈*磟+章,x 逐*2800},q{x[竡*磟+章,x[81]*2800};伬 S{x 逌*硯,x 逽*硯},k{x[87]*硯,x[88]*硯};伬 伉{硪,0},主=q-b,乌=伉-q;伬 v 逌,佉 逌,两 逌;緢){稪=x+17+7*i;佉 适=b+伬{禇*3500,a 逋*2500};v[祏{竮*祊,a 逐*祊};两 适=佉 适+v 适*丏;}G((主.竃-k.竃*t)/1800.f)逃 k.件(乌)/硯)逃 k.件(主)/硯)逃 S.件(乌)/硯)逃 S.件(k)/硯)紟-两[乿]逪/900)砖(乌.竃-4800)/2400)砖(上(砸)-上(砐))/1500)邤{乿,乢,笹}砬 丄=两 适;伬 r=q-丄,m=两[乿]-丄 逃(r.竃-500-40*丟)/950)砖(m.竃-窰-40*丟)/碣)礊 适.件(乌)/笻)礊 适.件(r)/笻)礊 适.件(主)/笻)砖(丄.糧/1900)祤(丄 逥/2200)砖(r.竃-(q-佉[礅.竃)/1100);}籣:{笹}逨 不=(佉[乢]-佉[硝.竃,亇=(两[乢]-两[硝.竃;伬 a=两 逄-q;Z 侗=a-乌*丙(a.碎(乌)/丈(硢,乌.碎(乌)),砭,硢)砖(不-650)/1300)砖(亇-不)/1300)砖(亇-40*丟-650)/1250)砖(v[乢]-v[硝.件(佉[乢]-佉[硝/220)砖(侗.伏()穜*丟-500)/碣)砖(a.竃-(伉-两[硝.竃)/2600)筺 乹=伋(禦*60),D=乹-t;K dx=粎,箬-砪),遣 粎,上(砸)-筫 逝 凍=乮(祭)/硯,丷=D-凍;K 亭=x[稧*24,况=x[秫*32 逃(丷-8)/4)砖(丷-亭)/6)砖(丷-况)/8)砖(D-x[箰*笽/10)砖(亭-簆/10)砖(况-亭)/6)砖(丷-18)/18)砖(t-凍)/10)砖(40*丟-主.竃)/筫)稃(x[75],x[77])硓(x[75]-x[76])砖(乹-60)/45);磒!=64)速 磏()硥 N 匇(糫(j>=52&&j<55)邬==57||(j>=66&&j<69)邬==85 邬==86||(j>=90&&j<94 递
丅 J 个<155,32> 刄(U"Ⰰ󼱘𜋃񼺰񋞖򏻟򮏝􋵢􄂚󣥯󹱸񑇭𨆷𷔧񉒄􊏑𢉙򯝻񥒿񳜭񫡀𠖉𦕄󝏩򼘾󻾱򟎬𫾘󙠹􃴊򧊨󊑮𚌌𡖑󀷰󡭵𧶒򚓪󛋜룼󣌲𮐐񱕐򥧹򚏇񂫙⹬򑬻򀗌񎒸񦌅𓫖𪺛󟲣𣆖󆤎򒩐𳏂󛅻񮏭򹌻񫪄🳾򩜻򨬽򚄞񣣩󂈡󖄥󣋾󹮣󸪐󐬡򔥸򖻔񝖫򞚾𗸓󋎓񒺞㘩񷿂󄋸󢔇򾮘򆍶󹫂𞧥򄔿񖭍񴠤򋤕򂟐񘊨􁾭򆎷둕򒭘􊯌𗸵񻔝𺔙򍶲󵖞𬌤󋸕񨺶𠞾򋫞𴉍򎣌򔏃󸤟𴡛𓀂򊏺򺺸򥤊󝱃󢪎󓌄𭖳󗞛󠇵𥫫𢵂󊩦𳥥򗪡򪔨򾼲𜝁󍠽򎒦򤕲𮚞񺇣򣵨􀅝󼤕􄌸󢘗𓪇񹘼񇸶򑊏󪒭𸍪𳽏񭅘󥾭󘌄򍐕𽬻阉􉤱񔾿󣋈򜠟󖜦񦦐🐝򶍐󗾺󀚐򒽶򫸣񐞹󤑈񡂘򦮳񏢪󠼰򺰿򱳙𲛐񆢵򤗢𒩆򱿴񰏒񨕔񻻯󏮞򁴌򪧮􏘊򀅞򅌨󔕌񃽂𚝝񕮡𮃅󜅀򴱩𽨇󼾳𮤰񹾲򶂅󢃤󳔇󦎣凟󁄾󍓄򢃡񛬝񄭚謮򢔳񠊗񾻋󁰨򼁹񶙼􆴉𡰃򽮢󺀚񟒸񝻴󔄵񻤎򶱅񮇎𔜑񩖭𖮩򆤖𗢂𹬁񌗔󢠫𵠧񧨽󱊂􋇢񛾃򊤛𗩽򓌍򯮥󹰦𗏿򟍆𮸄񧡱򩞘񸎱񂊫񏣓󵟭󹈤񦭵󙠯񢠗騐񬒔󙪭񿳲󂤎򸄥𖊗񾭊𩃄惏󌟧󒖹񑑂󖙅𼆲𷛃󰹙򛽗򵷫􌥱􋭇򱛼𕲅󱿛􌾺󾞠򯌨𧏆򍍯䡄񯖋􊾒𡱿򯖼񽠶򒃺񆲊󹋴𖻇񱂞𤫃񸄊񀽚󣏁򭠚񱆏򎮈🊂񫙦󧺀󾴃󜌋񯒾􎡯񫲺񖿀𷗒򁾴񅌼󣉅󇇊񴛔񻱸𸱲񃍕𧼥򇔪󧠫𒐹񵁹󐝆򢊣񃤧񍍼󱐧󑎦𔘵𵶃􁾉󔧸󳘆򩤲𐴙񢁸񾊣𶣲􉽩𒰕񣆀󟰥𺎠󞊟򩗍򷤒𛣃􁔢𦛦󕌁𞽠󽊘􄳥󫄲󖻏򓜏􈍕򺵳𞪵򂢲󱫝𩷥󯿈󯂞񿚨􆤩󆯐񢻗򇳉򵖠򖍗󒜍񘁾񃦍𰌵򅝓󻖿񥓚󪐤𔟦󿦬򮐫󁑅󻍷𸸌񬥞򴽲𩍄𹘆􊑞󤗺𿃀󠢘𶦩􍄓󵣕񯥲𗒬򚌥𽇉𨞩𧮯򅽦󀌧񭎉󔆖𮢩􀣀񌌃񘵸􀇳󛞆򉺖浟󟷷󬪸񯛪󝆂䴈󿩆꡶򨦂󚏷􌤨𳩼򔙙򃇖򤢽򢴫񥀟񍰹񚕺񲴵󐾏𩬧􃈹󝻕󚬨󷣖򿮳򘅻󫵳򯌀򁏝񎱲􆆌򼣌򻎘򨆻񽃭󓸚񂍇񦐙񕈜𒁦𘅃󁣢򴌷򤡇򳻿󼺄🲇풏󲝥󄰱􋷼򗷉􃭡󻃵󆝺񎰇󝖩󍑊󻌹𱶺𗰯𽺌󰴘񺘜򣞺󅯐􀌝󥒕񰀳󈈽򅜯񔰦𝕐񷋹𝥢񡌉󠲹󷄁𔣥򖉻󫒄󄆿󆡅𢪚􋍄󌐯񿡤𴟷򶔡󂉎舊񅵗񦈙󙛊𰄱򨒀󩅧򸊤󖎝񌸆񼛩񗇣񑏌󞢻򎣘򿕨񃋫񨄒􊻏𶠐񡜚򯵴𛈶򢏼륻񯹘󎑢򀻜񚮏򗥪􅐎򏉀򪌡􌼽󨧭򊆅𔌒򜺀𢸍󬵓󿳮򣛁񩲸򒂀󭐍񎲓𤵖򨐳󜔾򻀧󈲒𪽓򾜅󼣆𘦜𢿛󀇅򺣷𧈿󛦠󔤰㮬󵲋񴷻񥯭􈑘򄿒񎱁򧆽𫝌񣔲򦳱𢥲򻺶򊪱񚟧񘅉󱐪󐯀򙶹󬯀򉁻󰅢𷍵򁁖񣕬򉆺򳋋𨽊򣠧𜅆񌍤􆘬򹝳􏓼򸏾񥭫򣆤򳯄񁴲󿾴򱱙򈾔𭯐򽙸𺚯񀭷􏲁􋘘󲃟𭻷𴢢󻺅󭔴𥰀򋶲􌲍񨕘򰾺𳍝󦜴󄀸󯚂򆡱􁻀񙀽񯣠󡘷򉐁񼯽񶝃𑋦󓠛񫗁򏁍񴓷𴛬󲀆򟃍󯈧􅊙򂿭򧢮󕀑򅟘򐕖􌂿񘍸򍛀󊤓􏮦򡔺󬨔󼕜񛻛񎨅󎕼񨄆軅䶋󅢲䖫𥱔痉󋔞逵򢌂󚳢򒬟򢨭򚗄󦩨򰕆񎀪􎈕󍣺򲻚𙞗򶚨򻪾򀼣򹂴񎢅󃱮񌚫򍪫󉧴򵤝喳󜉍𔖩񁏂𭓄򢷍񽳀󪧿𰋃󰖕󣇄󻣔򧧝󙜿񰨪򊎝򌏬􋺔ꡢ𜤢󧯰𺗏𰻦񖉯󅼳󄸪𼳷𞛻󢨜𠆧󠀒𡬍򺊹󏚁󱚱󰓲񝾮𔄭󋪢񛤞󌌽򝜢񡸙𶌾󉚂𺵛􁈗򂺨󫇜󸓜񿖳񘠧񳞭󋩋򡞊󶜉񪳗񈷶𵙁󵠺󘺵񞉚􎾲򸼰񰀊򾛋󠜖񵃥𪈏觌􏫓󖎙􆁧񻱉򩷈񮰟򣜪󟒝󅰙󥺜򨽭𛙊򮦡񇍞􁛢󝢮󩝬󡰿󱫋򴦨񜊊󬡻𣸩񇀶񧨟󔳿󄌬齏󟑕򆧕󅡣󆧒󲃌󥎎񡹨򾮀㶾󉌦𮆄񥄚󳄭𺓩񞂎𪜫𼤅􏪭󦗢񬷹񤯶򲋿񎳲󉮢񣸰񺮲䇲󈤴󌣠򓡹󤴉񊠛򌛔򮳀筏󃩃񊓰򁷽󊇀񸰵􁝀򵃾򌵲󋋣񶞋𪿺󍸛󁺍󒳛󈝡𼔔򩼕󡖏񔈬򉢻󗺙򜉀񰣗񢴪𞋫󀙦򷏘󁉘𽚕񊍃󎶓󷧖񼡫񤁯𜶫󨞥򷫲򅾳񲈩񚨐񞩙󡑸񕓷𲢶󟠪񀧾𔫆񑉳򰄢񂓂񳬞򁻥񎹒󗧦񔗦򃮪򢓐𴖶𕳇󬽈񄄒󐫱򍫱񺜖󜨎𧙃񹯛򍗂𵾭񓻮󲭡𳘲񖐿󌞦󵅹򝬎񰑑󌦑󬝋㕓󯱻󲂄􆬓񐙫񉖼񏝎󎇝󞶨򊮺򉯋렒񊻅񯫾񴐗򼮜򎰾򭀈􂗷򻜐򤮙󫦨󎠷󛰔𱠱񍚳򗛔񓿰𗷶򃒓𫀾񱲣󾏑񲼋񙗔󎿧񍨛򫺢넑𚰴󒤝󔃅𨈍𜽧𣘂𶡙󅨱񪶵񩯝񆅋𳅰󰼸󙤋롹𘖯򐶟󈬋񵨕󽼈􂩚𥫺򅴱󑞒򠏵񴳸򓿼舘𽵤񢅺񹿟񞣅󀕐󍯂򍵱񼖖񯚵򖭁𷔗򅧀󑜛񋠗󚅶𴭻񚲘󌧸𡝈񅃍񢱯񉿮򧐈󦫤򻤼󅮕Ⳏ񃸚󟠓񺳨񋠁󾑪󉨩𼹜󖣾󵹄󞺽𘺷񅳴񸣌񝉸󖃴󲬼򌊕𝙰󜄧ﲖ򏞮𫹴󭅾󤦘󀺯𰧒𺆄롂񓢼򎴏򘇚󏎇񊁂󨎹򑋲򉿇𵈀󾯵򜆠򂩼򭞀𸁽򤰊𛓙󴅅򘱥򷌊󋈷򪮭𘟎򑽂𢕘􈮌𼈟򋑺񽿪򷫭𱄪򇭄㓳󟡘򆡲򓨐򒤶񤂱󔈹񴷍󚹼򕿚󜈒󐊤񾍅󞠜𼪯󑒑󈍝򸉏𲯥񋪗򥀪󄤋񞳼𾥒󃉼򫵶􄆗񔛠󭼆󾋣󸪹󖌤񝉗𲳮𚪒󘻽񇓓򁦴𑭜󹣺󠅰𜜋򽾱񄀴者񭆟󂹿󝭰񦷍󩫫񹯿󢶁񎆔󞉬򗋙󔊢􁶊򠋓𿕇󉬐󥰥󸾞󭭻󁆐󜵥󬉽󑾵􂁾󹌏楗򇽛󨒹򔝒򲠃򴩗򃷬񸇌򰘂祖񛜦𚾐򆣫񽛛񽭽򦔨𹊋嬸󑉷󹱉񕔚󹖛򰞳񝀟򀺅𕓱𠮤􏽔񤬠󻊑𠔃󔘇񏩯󎀾𰯎󇔠ヽ󍺪󟇹򇕬񔜱񏝱򕛸󷾋񸬁񉒋򧌟򞞊󿌧󹌼𚓇򜠯󡁷򍸻򠀯򵃖񭮿󍱯𱌜󼵖񦋱񙡂򓁬񫡓ﰉ𐞤򗄨򺭐򸬩񬹩𠢖𖊛򿻂񗩽𚪓񘖗𛪶򰎪򴝒𕅌񶄦򾔈𹰲򇁣񳖓𑜑򸹝󷗭󁅍󸃎𺍒򪏩򴢆󱶢򯄑򴱙󯁲󌰰涃򆼶󲗲򘓙񎶱󌧖󽊺𺣜𮡑򆕲򫖥􍽍􅯬𪑖봜񡱍󤷩􍙣򅠆󢨌򜯒󄻙󷛦񞼴𲮽󉅮񭙯򃃒󭙟򭹰糭𖼮󞤂򮷑󷭈󴜁򺞈𳦪񵌎𜨰𗶰󞇣񕥥󬖃🹝񬳢𰇉򺈩󥙌򙋼󻶖򡔙򦁅򲢮𧍪󃭐򎴌󂄬񋁞򃤊𴻒𕯾򪟉𷌧󎀰򽝯񻼶󏼦駂􅓈󢘢񍃊򽒃󞠘󅎆􈍛񎬆򷪲񕻟񣟏񩽳􋐰𥽷𖁀󱺒򖈜𭰘𘮥򢙣񏪔󇽱􃂖𣪻􍳎󪣞񺪰񕈸󼏯𮚰󾂀򅪗􊊹򮬖񇆷󖶝󳷸𺛨񈻧􃿟꫊𸦙󙺢󡤅񠫰򜖳񴵣񇒑􎘐𨽪񸸕򈺕󶮎𳟖򛠿񭝱𕶜𝉽녕󃜇񔙸햎򒨞󱋿󡗨򹴪껄񵓉󈇹󊮉񹼋􉝂񾄉󎒜񍜯󦛻񀪧𯁝񆮚򑾒􌉭򫺖󯩅񉨇󥻓󩙻򻻒𔶄򑏍踲񡜸򘘂򳟋𳁗򲕋񨩴愲񏅘񔛟񣸢򴘭򚀈񦕲󨛾𖎴𥷚򥇤񧨂򊖺𯎻񁕼𿛮𣘱󪖵񩝼󘦦񉃘􎽅򻧌򞊟򽀋􆤋󢾋𚑜󿧁簳򜧩󫴡󱜹󁝡򳇮🃁󕰸󼦉󑔴󯅁򉿿񭠱󞵙󳬑񻌾򕔺南𸥘󧟰𰕄󏟩󽶚󎮫􉯥㊚򇺎򵻗󾬄󌯫󛗾򳠂󷒪𸦈𧞙󿘌񂴮񃴇𾡊􍙴𤩼񴑄󃣱󶲷򠂽󠒇񬕡򿱞򹔛󽑈򠬐򙛸󘕚򃌹򁑯𴮬򭗘򋩫𧏾򈺓񋯬򑗣🴻񺲬񤵃𛶢𚭺񬴁򎭉򢌻𤃮񗟣򐑣󃘻󠆖񯨜󒮱⼧𤧈򽷻𲨠𞶘󱮝򆚴󷐶񚄈𻶄󮈘􄉸𠃐񣑇􀖠򓂦򊗏򠀲񬿶󯰇򲎬󶠄󲒯󼦭𸔒򉦌󬫂򂀸񡭬򮡭򟨡򆉈􊛑񠾰󲘉񿐋򪎧𡝚󋉹򅻝󦖟󋡣򩵪񳢓񉐟󦱥𰟒򌓭𐕋򩇏󱷼󷘉񶖮񗆿峣񄙰𚺩󞓆󚎄򧿼𣅂򌰠𗳑򏺏񕾨𘁯𿨳󅨐򳘐𔄑򬭘񙜮񸭟󖡄򎕝񤄒霛񿼅􍎆􌤍񇥯񨹚𬕄󎰾󥍳𯏤򊳇􌣟򛕅􇅡󔘵諮𭊻𛝚󉨾󾵾󇙮񸯄򾖩򮔂󝔲򌡢򾕷󠿕񖂔󊙦𭅲𫾇󮾳系󫫢𦜂𩸔⻬񹞵񼚵󺾫񦉺򳛒𵴻񃽆󫕚󹤤񳑬󳸓呗𞂴󷷤򗥐󡝃󚐸񵁌񄡦񭊔򯤩񠻪󳇜󥸭󭧢񺼇򘄆");
丅 J 个<32,16> 刅(U"򊽏󙖅𭃏򆱞򒾷󝲵񿓴񳞕򯽡檑񘈩򅴩򨘇𝆣񁹭笨򴪟󸻢󮉪򡁊󧀦󓍏򴍣򕧼򹰗񿈊񨣴𵍝󭨮򏥫񒌘񎊂򎍕􏹻򼱸򰀯󮁷򾨤񂉧񑬕󌧗󿳱􊎻񍤋𥊠򬾠򀹟򎒎򣍃󛴷򱘈򸪞󍙁񻞚󺉂𠅕򴺵򢼏񓷅񓒒񑻗󶁙󌻝􊷗򨺓𠟑󪊬󹟋𨊧񘡐󘼿򢵘񤗛򔫎䭽򾶲󰘌񳄚󣈽𿧧񺄉𸑥򄕏󜹼񠟠񐖄򌩎򶪚񕩨򥄍󁺬󬑦񟝄󏧚򙒑񳩃򯇾򢊸칵򖷲򄓋󰹖򙭲񎣹澿󡍺򃠵񴥖𵪯񨫧󎁭𭕂񡖽󋮋񑠈򻱭𠞓񜑄𪀹𧹧򍐛𗞈􈶀򣡪򅒁񱯮𥵘򏲠󁧺󞬄𔂴񎔄񁡬򡅅󫚙󺚃ⶈ𒺔󚡐򈩽񱤩񤀊񤊉񳄁񥱳뾢򸊌䅂񴼞󧁑򺷽󆗵򉉅󧑍󋒢򻨧񠝤򙿈񭢡󋁟𓫛𥘷񡔓򆋕񄽛󳂝􌈘󤔰򔯥𯫡񯃣󎮗ꄱ󇂾󮡡􌇟򿨗򤕽񨺄󌎃񑖌񙗔󛐻󋞈􊬫􎯿􅘭󹪬𴇢󌒅񾼼򁯱񮦴궯󙊴漏󜺴򐇳𯾙𗣊񎜰󖷠򦮊󯡭󉉎𗖆񋛯󺣡󪭃񾽌񺌳񦠼񦥕󆯒򮞁󹆪򽁇񲹇𯻈𠥻򢎉򼿡񣚮񀮷𽞽퐌󖃥񾊧");
丅 J 个<16,16> 分(U"ⱍ􅐡򍿆򍰄񏼎򽖓򖩾񶘄񺜖𥎯񡾀򙃑𦩯񄝧󔕽􍲻󘍩󳉙񗃾󦷙񽰴򆧘󰦼򂊠񬺨񪮃򳖦񣳥񏬟񀁤񯝘񑉪󜥒𠨏𷱱􋉍𒛳򥟆񰦸򻅺򃼷󓘭򃣗󾀻𶇿󙀷𰗂𖎰񻁌񴾑􅃗󛦨𭎧񬝾񲭇𯛺򞹕򬘰𙪚󿭪󱻎񳾐󊾃񄢚𕦏񀚗򊶅򸍒񌸀󢄌񚦼񚌅񨝹񮎺򉣤򜚝򼗺󿑆񌢳񏠸ꫧ񁗵𓊏򈘗񩕷񩩪𐖹󯷋󸂯󽨟󴔍􆅆򲤝򺺽󜕈򜦫𽤹򈱥㐒󙯔񬖛񐼕򘅍𷣃𒈾􏋺􁡈󰏖𩘾􃿄퇃񂔄󘘸񉲮񝁣򫵲򔨵񄯴򑵗􊀫𓌅񈍸𒄅򽻪󷌊𳟟𺈢򐽝󜢬񃮊񃪡򰻲򖸶񦑲񪉅󎶡󆸃򲘭񏍆𸬞󽕋𓁁𐈔򥝺");
丅 J 个<350,48> 切(U"Ⰳ󋽀򶿽񣣻󪴌񌑅򚺵󤟢򭙙󂣱򸬼򡑈󐠍񖄂񼿟󁇹󬗼忰񝫉􏆷񧏍񒓗񬇇蓼񎏓𗉺򉽦󚍚񴥴󏃁񸚱񃺅ꟾ󅎘񚬫󥆬񪺃󴩍󶡘񣴭􎰐򑹅񱙿򿃘񎈠񒦈𜆓󛺘𦖕򗡋򖳗񶤭㪿򪄠苭򾾅񤡶􁬿𫫁򝞣󍯨򴺤𤟂􂞊󖘶򁒑𡞡𲲜瞵󔮇󫮸񮏀󫁩𧠘򺱭퀠񂶡򻄄򇧉󩶍񑽛񲼳򀧼򊴿𯇞򬠡𤗾パ񴦚򚀀䊳񇬰񳴅񭾍򓎩򰯱򱦾񒴳󆥳󷏡󍙫򬟏񁫹󇱝󐁡򝐁鍆񯤾󏔫𖉬񫁗񕮴󞣝쟘򯵇򦵰򜥗󅀂򉜪힏􄐝󰃲􈻙𛫪񑙳򡣇񲼻酿𑌵򸞍􁌐񒹔󩏟祩󼎢𴠍񼖴󭌐󳃌񭮯񱖠𝁖򈐗񈹌󆡽󤻰򴨽񦉣𳄚󋈡򖡺񣋟󩈨񚅲򥑇񙭽򍨏󤣾񿏝񬯟𘙁󁞅򫨒񠑞󚄢񢆬񮠣񾢆䔄񱶛򈳪񘵪􁖱󤅓𦱦󋀁򙓲򟉖󛅀򥅅󤲀󰷿򂲅𣕙􌤹񸯸񞆨㌻񘼻菹򣠕󦨔㾵򠎀𬞠򪠕𺸐򅀅𰁸򗕮󃞘񺁽񙠙𝧫堇𸚕򽖎񧉬򺙖򤵝񥅘򎡉𲶃󄄂򇝣򃸽󧘄񝫍󱯊񹣃򇺛򶓾󆚚򽠀𲦓񧱘􄘐񌏯򼢟򎫳육𗥀򮵀񌳪򫶿𴐢񵱬򬛘񸫽򬒪󜓫􈝣󼤮𓖴򬶺򕶩񦅕򎥠򡘏𳬽򼐙􄡲򅅚񴎖񨫧󴐪񐀘󼔌󢍈󯞅󁳜􌊾󚁘񳄋𝮍䋋򐖪󧏤𖊙󈝕񞎂񚳗𵽉򡄑􀛏𽙾𜜖􆬻󺹩򻍤󄓋󆗯񶩩򄱊𱭣쫞󨩝󄹕򛐹񪴜񊁴񎛦軚񈇟򐯫򃝅󁪞󨶦򤩌𥘓󽣃󟔠􁻋񐤬󆘭򶎝󞿛𧫽񝵟򷳪􆕰􆂄򜻃򊛼񆵀񈡯񧱾򆅒򞥭񫢿󤅺􁨕󦷻񼒏􊏸󸌆񡮛􎢤񦠐󁋟󡥪񿷋􍅗󓜍򈪶𗍍򕉣𜣉򨦁󽸼吅󿎎򚂽ꖜ󫪜񫀻􄴋󔭰𛔆􂨢񎎚󩽇󟙠񆉴񀨵򏋏򎳰𾳑􄐆󉸮󯚇򑙟񣽢󆈃񱫰𖵒􆚂󈻻񈜛󤵧񊻥񯫌󮪛󈝭񔏨񃑩󺊜󂶬򅟕򭉷󾖕񉭳🛦󔑥򆀞򼽼􁙳񖸌񰿸󖽝򌶪󟇆򑘶󟜯􀛁𕾓􇟒􎏻𰄠󑵅󸷄舑󆌽𹟚󏱝򠳽𿐚𣋍쿭񴕫򮤝쓽񩭮񇍤򊄐𞔡㌮𛢶󪴭󓗄𺋤􊽣򿅮𸼝󏬣󋪋󌅔񇝣񘾚󪮀񠎥󎄀񸂼󼝕򿺓񆑌򫳘󨄩𹒞񴬯󮁽񭝰򼆿䘢򏝖󊬓򅫲񫽖𪄬򝬿󘜊󍃤𒒯󳇣冎񱚵𴋲򀻕􇷀軻󫁙򭸿􅤕𯳅𕽗񼿎󼟃󥝱񺴿󀄠񏈒󭔾󾏌󑼒󘎊􉗯􅡇󤇥󄇚򱇹񳴣𚺗󨺜𤲔񗟥󈋺𳢃󞊹𪣁񯼬򟉅𼎂򲋶򑰧󸃨󁰓򔮲𱡝󏶍󨍉𡱽󨸥񢔼󉳨傰񥳘򢆉𥪽򙚞𳁩򑒵񫖩񆬖򾌽𭭐񸞻򘫒򢊎𥥗򪑦󟐁񰯹󐸺眱󛌿򢨊񃀒􁨙󷃰䦘򬹱綢󱄗𳕧񨀜򳉨񇁛󅴣𓇋忑ꮨ񍗥󬊍񵝽󖗖񯿽󦇂򭍄󧐔󾯶󠹪򦵂󋿳񪭉񑽲򩐓𾤚򀈝𸾈񵷖򏌂򫌞󭲶𷚙𙬒𥴏󣷑𛗚򰟧񟙳񭁸󾦶򔿍񸛤󫍛󑍈􄈿񤲅򠻳𘐊󽔉񐻮񐪟򙮂𾂦񹅻󵞤񮱴򳙴𰐖𭘙󣬡󯠇󿛀򲣐󙭷췌纡𿩐𴒐򯯮􍣦󭃘󶜶󖨲񒹌򈽒󟌈𸳝𼪦񱡄𩟕𑣬󿮥𦭴𾠐򫟂񥶻𥳕񗣡򓡶񌹄񙱢󦥶𪲝󅎰􀮲𱈦񥛿󢣗񶈵󝧯󁿦󪓺񋫓񂁓񒪱🸠𼂅򯏡񏾯򳰊𕁝򯉴𖮮򽱕󢉲򺧤򈬘􎒪󀂙𺕑񺉞񅤆񯈭𧓐򷋄񼕶򽂞򞉗侁򆛤񈅭㔅򽣔򠞞󆶨򄰓񪽢񦸅󄗐򓼓𦏤𐻘𐴧𖽴򗱆𔈹򀖂񕹟􂶛񼨛򿷜􌟓򅾑񾝕򚙐𢋪𐑞󗳏񝤑񥜋𡬵🡜𢱢􌿥󣭐񄃼󦴪򾁠󳯻񰐒񍪷󽠈젾񱷲󤼧􂂼񀵞󵮽󔴻򶳀󉄢񲞏㕆񶔾𴪏󛱈𳃿򋒂񲰝󶪗𤱖𠫟󸇜󆶕񽽭򲆃񻋈􏠆󲝻򹘫𙏕񵏖񷞇􉔁򈋤񾄖猻󙩼􋚦󞠣𺮗𽷜櫜񐩳󠮸𶳙򥩖󌖛򁦎𦓄鋹󙿞󴖜򇲌񀷺񞼼㨞𢽈􊀑񝓥󳽰򄆐󎝙𘇈􌯧𶚘񒰳󤓾𞗖򆹸񜬩𼬬򣇜󈡧𩟩񾦴􋝖󑆽򙝧󜙳󷜞󛫆򨺋𞼁𤆶𶼰񺚟󡸺󢏭񃱯򧚔򽄴󃎝򾨦󿲷󏟓򝨑󅠲󍽓󂄰󻒐򡼨񤝽𛽰񼱩󺉧񗡫􅜷𯋪ﲀ򻜽􌘳񳠰񁝶񚠇񶷸򫶁􈈊󼐌􏌓񽚵󬼯󕁍򩯗򢣥𚑦򣦝򸨁񝕋坜󋜿񌉖󩌌𱵪񏩱򒴆𬀲󃶋잏񮍥󫷝𙿫񜕚񍢔죖􍉉𾞹񷂏񼋎󜤯󯓽򨄵󄧚󎃭򳉤𗿃󫥛񑟎򊫈𗼞󊕏𢠴򓥞󃖬񷀷󄻻򍶕򐸶󭦈󩔃𡤑򹗿󤭬𜗊񙧾󱜧򡖽򻯜񌝠󔝚󬋻𤵼𛣛񼓘񑻕򖷯隩񀛚𭯚򐩘𘶋􇷆󼯑𫟉󏧷𣺊򃦼𢜵𝱃䃥󹙬򪿟𗙰󛹧𻜨򢪓񣅂󐲧󻹊񵲋񎫺𲊀􋼭򀖯򀛦貓􉝊򝕠󛉋򽢒񺮠񟭚򬻝򐡗𬡢񭹺񒲶񺹧񞡦򋡷􏣩󍆼톡粵񫙅𢪠􉋲񟇴𓃈񋑅񩘂뱐󳷏젱񜬲菾򰋁𨵝򋨣򚙌񋺱󝂍􉝼򐡙󧜖󨽋򳛎讟𬡑󃅔򴤈񩮳𐐗𴈰􌸩񠝛􁪍񭷋嚅򼃵𹧏轥󼺖񸼐嫓񸗸󰔎􌝺󽎟􉻎抾𭳞򍟑􍅘𘬐񿔜𘦐􃠍񹈡򈝏򆁚󏞏󝞙򕌌󤔝񳩧񥓸񓣢􅵽𲸠󣺽򀤝𹆓򋆽򘌩񟨮񊸓򘱥󦭬񲦣򲸸򨱃񋥹𒠸󍼃𧔧񟙭񽈌𹈴𷂁򐓇󽅬񚑷㖣踃񟄡򔾢𔚴󊆰򮒕񐸰򡗈𱃂򅒔󒘍򼷨񖼺򴛞򉺉򷝕珌򒁽򋽌񩰃𛿈򩶨􂘂󈊾򫮈򁑗򛹣󫆨󔥆񠍉򓸨񰍹驃񗰂򨝨𓥛򉒙𹝍􆸯񡰉𧨔󒫑򭳭󛓯찉򽥴𠚆񾹶󣷻򿫫񉳎򓋙񪴞񚮽󶪨򛕾󌘮󵃉󙬠񙡴𗽝񰘎􍹿򺭺緓񃯽񒕌󵱒򏵢󨝔󘊊񎂂򈲭񞚰񒷉󕛘򹜒񏄸􁢿򯜰󚼚帐􏸫󖇧󄯅񰕇񒻉󝕦򜗖􉬛󖤨򖌿񍆋󧋘򭀗򽰴쿡󧝁򻓏𮤘򇫦񚣰𳿯󇰂񏷱􋼹򙵦򨒷򳵐񹗿􁋴󮳐򳕟󯡝󝴄񞘿󯪞󥜮靹񥇗񿄽򎯴񩵊󄨆󨣂򟚱򻢩񑻴񦳒􍀒񋙁񌘾򨢠񓀞󡷣𬒨𥀮񴗺󊞗񵟎񕂌񆮋􋑃򬩞󅆓񍡳󓣧񕟜򃤗򚑲㛢𚠒򎕧𐠏󎮇񌎳󮇙󍶭񍴜󥉻󜅃Ꞁ󋘃򤼠񺤆𢊌𐆗򰬈焝򞝳񄖔򌯰򌚐񐫄𬬾􏮧󞋙񽤻󮙭򅴱󢨿𕁜𮒑񂭍𞱺񸼨򜕞񁨌􉬆󳅢񠂜󢓺쭎𦛙𶵾𘟗񗐽򂇹񞓘򱪱󎮠𾢥򫨢򀙺񗼶𪯋👒玈𶫢𞉆󰉼󬗸򤟒󳿶꒨񡇓󚽨򝠊􃳄򑜑𱻥񗉴󆕒򽏖󒟛򖺧󼒖񉟽򖓭𡣧󧚦򺘜􇠹򿡼󪑐󤓳𽽛񈜫󍶂󈆷𖦼𤮼򺺦􇘓񍢼򀏿󌌫򞋎󌅗𞣽󱚶򎘜􏩸񗷧󝦄򗝿𚹐󭥉񄻴򗖁񯬠󨟭򧢡򅋾񪋶𩘏󶴹񖰰򠤛󨎽󋏅𐎑𸩾󻉊􆠴񈪧砤󞽡񖆺򕩓񉘭򀥮󓹓􇉷򑲯󷭯򿡹󛤖񙾜򱿬񚑳򚬡򠩡򞋀󠷁𒗅񈩯񃪆񿥄􂱏󗾖򪙬󞽼󢦥򟚹󥩱󅟍򳊢񌸖񺃷󼿋󠪞󳲒􂰦򋀔󞌊񩣨􇞝񑇖󁗭󷇾񽤢󛿄񔦰𢲙񢷆쯱򗥁񏴏򓨲󝖏񈙐򔘔񘄪󅃾󌫑𒥕􋀔򸝆񷏅񓓍󤩘󎻱󚋬񰬼𪿬򑸠𷢣趡㨩񣹡􌂪񓣦󩑞򃙳񂢥򆇄𛧐靖􍾼񏫳󃶬񬲜􉤟􇑝񭔺󸂐󛘵鷣򛼋􃱨񢷃𞳉򮱅𰙦񫅫񠚧􀘥񄳛򀃞򹈚𵚟󦳤󍈚򥫥򎱦𡫓ﭑ񒪕𧨚񖰉񢃸𾦘󊖷󜷴񻴨䘒󛗩󪺳𰯯𫻝𑛟󇭀󍔇򛘸񰾳񠝚񠇰񅳽򖪺񓊴򾺺􏥏񐳨򟶼𩣖󗨴擛𽌽􅧄𸑑🙳롃󃍾󆭢󏥼򭉒볔󤔠񥇅𙵪𱛤𩺸򠵝񆭝󩊑𥕒󖪦𨝐񔬕򭋱񸳳񕌏󩧑󁄔񏱓󦯸𿯃񼞵􇁇񫒔񀤚󹄩򙋻򤐜򲘜赗󙇚􇥪䦯𱘻󥟁𹳊񙯺򤯛𻣘󾖊󎕆񃦣􎺼󫃺񆫸񀥹񐞇򥳸𩽾󲑏􃼹򇝜񜸖󰵤񑀢󹀁򭆮񬆀񮜗򆛽򸫖񉛛򷰶𳕼󗊾󢕊󛗔񮛠񁅷󑮆񰄙𜠕󔨦񪮈򮌢󸔒󴅔󃾭𼾯􍆳򰦂𔊪𚥲󭏸򫘶򓩺󻂨󨌘񟵨򚚿󕘢򝃍􏅿󓑠򱞚񷎠󵶃󔶟򍢚𡕄򉫗􍢏􅆹򪌺󄶐񨭓򦨐󁪗𻸜𵝖򍜖񶥊􏎺󈶠򹬞𺐸𒳲𗨎񨠡󴆺񀐯󅩕򧡺󷪪񇷕󋁇󿧳􏦨񄄗򌧡󈐣񲴀𑇷򛋔󄓞򧭙򟘇򃓯󉜈񷭆𔀾򅡥򬶉񆔛񜰆󣘃𴛽󚉢뿏񜺎󼻄󱤻򹵸𡀬񭬽󿽡񣒦򍓿򉾵𔞐񛂶僜񣾢𽂸񺶣񾸃󝪲񹌳蜔󒠻㪲𼃠󥪟񘅵򑭚򧡏󴀸񳉦򦆉񋑒򡒙􍀊񥵠󦹼󞉂𜥤򚚪𚏡򘩞񿁪󐩜񤉫𷽜񍡁􃯦ꉨ񕪨󞷮񩐵񚏋򟧬󭜊񤴶񕽨򼪮𠆲􌭙􋟣񦍹񓧯𩴳􉣋򄬎󟍟󍨘򙧤񕯱񽂩񸲀񋨹񙮼򆦑󱿺𘑝򉽟􇟨򤜀񡃖񂶶󔂕𐋁򭾬񜦶񈫹񣺄򄘂󃓳񌬖󡋑򖎠񦡰𹼚򚵩񠁉􌄩󀓔򹢉򊺹󲿼񋆾񤁈𦮗𾿵瀩񷾫󅂘񜕭򱲫󟗈󲌊񆾭󃄫󋪁񃨂􅺒򌤹񙍮򴥽򻺊򘦦休𢼭򦊰񾭛𪣙򁱧󀙛񎆐󂽛񨂽𒔝𨀘򡈊򾮛񧛷񲘻󥾹򓄥󹫒򝍧򊢳𡜚񳫴󴨊񉀊򀼳򤂵򋻃𲡳𙭝𧑔򾆱󘺱򆧡򧌤𙸲󒲽񬦺󆘯򸮛𷽯󠁭𑊁󜴚󼱐𸑰򼒖󸒬󲭴󙍳𠗬򧡵񭠨񭞴򘭅򹎜𠶌񢥓굏򪙃𼤖󓭊񸤺򎣈򊄵򐻛󵇙򋺍󑦼헋򽲾򫧒𯙫򪊾򌹹񮃖񰠐􋂅𾈽񝱱񘻹򀼹𕉎񜑙񘰞񄃌󍇅򪯖񴴩񖿡􄗹󆜠񖨂񆣵񛁳񒱎𸭉򓨯눃󀣛􅒾񋣋􆡈񪗠򷻠񮽪򙣶󥦈󄌧񢩚ⶨ񐘂𛴞򛛻枖򼍚怰򾨫𲗹񤽍񋰼򄱭󎂱񘷭󪅜󱥡􀤝𽔘񮦌𓂓򕓀򀠻񀥝󈪫䑦󢛡򀐆򕻕󼿌󆝮񘷉򼫅􎀥𭐋񨭋򕶼򱁉󁝢񙠡󰑥򖘬󢭅󙎔򥌍񰷵󶑉򌾇󐔺󄁜򰛸򋦇󥖕𩙒𶡞山􆁞䇸򇂿򤿻𛄆򇗂񏛈鲴򉅧򪍷󇆥󻂶򂲺🍢񚐮󚝙򧵍󬰓󳹒􆘿򚸐󢔡㪠󿸁򊂉򠉷񇣇󰱨󚴖􁁔󺛔򎷭󯖚񲿬񆽠񓉔񊵷񽀴򲻳𒸁𞮗󨣚򑊂󚧅񷎖񣤖򠛠󽩠󽥒􎸖󇎧񶛑𭀖𫲌򓄸򲀑􊄵􍛊񓑜􀼛򰚚򾻨򡖸󅛷񭷜򞈢󹕈𶾫󅲏򳺭􌿎򡾈􃈁𐑝󒴚񌉸򡪪𑴑򦝛񻷝頒񭥠񭔢𒓹񤻘􄽒򛘑󸢻󂾣󒗅𩱻􂦯򷹜񂲗􌟽򦣹󬉓󾞞𿾃𺫮􆿒󽹣􂫽򢊗𬒰򀊴򒷧򲘕钆򹷌󃊕򹁴𐂕󄣩𵼰􋮔󍰂𒳼񘦽񄊸􌏲񹀫𙮏󅱴󺕼󅯵򁙼񮰴򇸺󬷐򿘆𦻒偺򆆯񩬖񄺑𡋋󷏜񋖣񗊖󘮕򲬵򗇝񶎞𝐄񫉴𷪓򫨢񽈮𝿇򂏊𣗭򤈨򒎲𗞥򔘍񞉄񧚙󾓨󫻡񪨼𷈴򋊶󎕓󒷄򖒱𦧪󞔚𫵀񟪝𛣄󉽉񥕦󮶗󴑹󑁌𕳆򽣲𬾔񄴻󐨖񔧽𛖨򖲤󤰻򨆨󆙗𢊖𶑉򗣓󁬭ꋏ𣋩񱅷񚽺񠚄󲯈񻁀򪑂񟳃򝹄򁜾񐏌𬣕񍰊𦂎𳍋󴽶𨗖򩵢𜜖򐾺񑍿񅦃𣇡񸚶񻷈򬼇񔪽󚈱񦟨󏟬򷅶򟔛󧖬󌵶𜍝򜾞񾝅󼤣󖉥򲐃򝼌󐉻򻹈򄊃󞱪󰑯󅓷񩌃𜆠􋿵񔽥򖔧󦣰󣲺񁀤󊩜󜾗񖏅񁚵𼐩󄁎񿥡𺎍񪅐󕸀񂒚񮺣񷢯􉽱󳖲𜮢񶼗򋩲񭆠񾳴񁀸񻛖󙃜񖗮𾥯󴧆򑸓񌾦򆣺🠭󵊺󿀃񬓝𿴃􏼎󇸿񴖴𺵵񪅻򄩟󀱏𰨹󺙫򆦃񱰛𰶏􆕜󖣐𰼞吉񹸖𗭯񜁥󤧴𥾙󇤃񄫫𐃋𕼆󿲧򘸐􇗞𸐋򐟲򕷒󕒺󸟡񵇷󛄹󊔀񔀝󾎹񪤯󠚗񍕝󘂰􄉌㾇􂔧󣸢ꑘ򾦂󌒳񕷚񥾸󉡿򼎤󕿵񡷽񉛧񝷕򩑌񀈈򖎳򺊒񬼆󈎜񎚻􁙖󷱅𗭅󨞩😮󊓥𔋥򝁖苤󶾉󤸤􂐽𜱊񐤻𩦋򠶄󵸞󀤭񤽢񠎧󞸀𗂙򌵳𡃴􋵕񕙋񢞼􆿵񧬵񔶦󉹁罌󐜇𽍬񈉊󯚂󪢿󝵮󆩭򤿍ꙷ󃯥􊢤񬻧򍥦󠊾𫞊񪸉󛨹󈾫󻄊󃬵󲸎񁄕򹞦󐧉򞸝󾚐򹠐𨒀𭝗󖏸󸣒󸨂򾌯񥶖𝽶񗝠𼵦􉅌񝷭󢿡񕙰󕛹񿽡􏌞􎈒񠯅򖟶񮴅󯣩򭎎􊠄􄖝󘭈듥񙶵󾲜蓜󀭟񐵬񰷕񃾄򏞘򱣵󜬄􇰣󭤱𯗢􉛝򚬯񣁊𱂫򞌁򓲎񙔾򭨘񔾟򻀆񬵧񜳠󭬒𬪊􏅞󑗇󭵸񱹬򮲖􂳡󢹽𣡛󦩜𳚥񙞇𞢉񶹓󿭮򗶂񖖚𬳲􇧻󳦀򀑼񞄊󎬋󌙌󔩄򴪲񟚟񑘒񺘬򍺪𖃰򪧍􌕜󌎚񛃿𦼌񐞛񈲁𼭦򠳻𑊿󪵬🪑񄝗󸲣񑼎䵰򈄬򯽸󂠞򡇴𓐈񂝠񎿸𰧺񾏡𵥿󄉬򈊃򬟖󟈌񪔢񂀷񐻂𚉓񂚂񣦇ꍷ󌆗󦵱邂񾯢󢴗󕫞􀟗񚵶򊩬󁪛ꫤ󒇞𕋟󍌟󿥝񰾊󩦭韭𓼿񤃨򲂓񬈩𶃠𛊵򕞲򹎝󓅽󘿨󫫲򆓏򮕊􃩞񾤄𔚘򦸟󸌴񆑡侮󾍂񶅡𞙥𥆺񞰠󷐒󩜭󀂨񶁍򬴎񭖄󕴠񊧗񭊆򌆒򰇐𳘉򙏳𺠝󰂚𦿑񲒥󍏿򷂟󞋪󁥹򟺉񵎢𶸄򆪃򴛚򌵣󤻧𐝒𽼟񏁨󍚢𴴰񌪦񈸮򪅙󉒕𠅭򦟫𭈛񋖘򟘜󬨵󤤢󷂬󱩕􏼸󱟶󎀼𚄼󤶲򬪴󣉌񲾬𬡾󸐸􌜾񄊁񏪭񈧔񳘫񣤸򹘕𚜟򥲗󌁘𴞙󪜮󯯣񭝃񷯝󌃞񋆸󮨛髀󽊑󧯙򪶡񠕃󢽉񛣿󉥽񖘾񌪍𜎟򪢱򑁠򈝼򈖉묡𳓾勬󣢦􅄁𻐹򰛉񞭦򩊈􁳰񾜢򂉛𛾟򭞢𛏴󭩜񖆢񻤰𾒴󀏗򚻰򷄷񝉫쏄򶟣񋡸񲊀񠝮󙀧򂅠򬦂􁶢񘿗𱷂󣺺𸠍𢋎𰏫𑮬󁏐𹶘󫓞쏣󹮵򢴻򩁿򟨩󻌌񊯀񑿺򴹍󍤜𴌨񻃖񊐖󠬪䩕򧆦񣧅񐒿󻞩񂃸𼸐􈮜𠀥򑃕񘫒򚦼󻲞󉍉𬟝􂿑󩐖񷰪񸤑𧒍𵭧򭩤􀘶赢󩶤񌃀󑟆𲁾񎥋򍐤񎷕𺋾󗯎񫴞򙼂򢾖䏘򡗮󴤆񽗢򎾿񋴅􉸪񥚤򷮔𮢼򲈺򺄐񚺾񌃹񒔔󢤐󫐂𨀸򟃸𽑕󍩕󻍫𚽴򮳣񯷚󛲐񌞞򯂱𩶒󘊤򁷛􏥑򸸫񂯤󚅾𛐽򦆺󪑿򸖎󫍿󛦯󨏤񈁷򨠊􏑲񵌵򝦔󱡶󆗔󱼼󆺺󗷴񻖄򢙳񟍸򪆽󇏥𪭟񪯙󶕈🿤򼗳󉖞򶴷󓐵𠽙񙫃𛬡󶎵񵚊𭞲򢻡񠭥򚺄򧙘𨏁򚹂𺭭󂜻󾐕񽟜򰜊򏤰򌱲󙡶񗩝򺁘𽹨󏀱𲴯񅎬򷀰􊠃󎚊꣊򕞚򨖄񶪐񽟈𳴩󺬾񹐬󝱓􅀻񕿳񋣛񆨴󲤃񄈾𼠅􁙬󨹱󋵥𬍹򴞺ꦑ򋆣򋎱򥪠𤘼􀾁򍃣򫑐񼲒󼚩𜆱򼋨򢐝򛢱󎡁󸱺󯊻爾򞬐򣈻񅵿򅂾얿󕫋򀯑󻍤񻥮󣍹򘓿𫌖􄋑󥝊𾲧򺕢򅡥埐􍌱򶒓󿢟𚖡󵔩񰝥䄻񼫿𫒲󐮟򝻾􊎈󾧗𺤃󈓲򹉛򩷉񴾵𱄇󰚿󋸏󦊹򪴨񡂕򍂁𤻵ꖫ󆫤򙽿󉘩򥚄󼕋񽐼񃭮𽢾񶈋񓓒񉯘󊷡򚈈𐍿󃮓쐋𕋾󳕂񯇧򉣞񈄗󲽿񼂗󦳿򛬮򸿮朝󐔼􋃾򲰚󳭳񘲞򗋚򬚍򞇣򣁺􁅥𔯞򚛵󚘮󕽼񑉄􀱨􇠼򮃆񕠭󄦭񩩘񟵾􁘣􈢩󣶻󃛾򄥅򻵭񒗒񫍴𥬇򝻥󤤘􉆠󀳿󌚅򑤗񎮶򮃫򝹹𴶒񧸄񧿾񄔓󒊻𺋂󪈵𐔙񨸻񙳚𴇷񾥉󀬎􈋷𩿣􍷟򑫶򺓺񹵶򧼘󳪓򋫧󥫗􋄝𮳋򼄤𚃵󑫶򒌺󥃱𓾶󃤚󿢨𧋻󧚙󌍬򛿺𮊸󻵑𮤐󒮀򼓄󤓻󄍄񲊹󾹯󃠾񪥪򽥊񗉞򶓜뾁񻼝􎒲𰇐򻽿󇂬񐦃񁱯󈭐󞻿򣞚󒾵뮯򆻭򭯐󅿌򑴪򳺰􆂉򐵑𢱌񺂚񿍢򊹑񣆺񃥀🆏񥈏􌃩񓋖񤴕󵤰꛰𪼎򡋕񡂧󺤩󼨹񛉡򴊞󈠱𭩀󊞦򜄔􀯴񆘩򬦣𛂇񎊨򈃅󈊎򓽠򸨨󀪄򎈱򦺭󻨢񦴔𻸺󱃿񎄆🕊󨵀򅘈򧼆󍂇􈈥񒔩𠬈󸰽􈲭񼯶򜸾񹸢󧯃󲑚𶅶𘕓񶧽𩞩􌷉򉍢򜷾𮟲򃙂񈖲򛿼󕌍񑴵񴾛󼛽覰󛙘񎬑򲋺󃖹򴾏񉓗񵸷񗻊􄅏񓛣񬾎񐲓𹝳𯹯󭳃񱹾󰿡񇪝𧑠󧵭򖸹򍨌򏓭򷓱򢕩福񷇲򛥈󻋽󀠝󋖦񉁁񐎐󏟿񛗃𧗰򌠙񴤾𹣬򩡂񇎣𩘐󨏝򴃂𖤽񿰪򨫆񟚻򖁏󭰆󳳲󽱓񇑤񞓌񧺚񳔈򁭾򋈒🕶񙌵𾉺󮔁􁅏񣪯󐋹𱵯񨁝񧱩󡧺򋾸򁎪񇄹􃋯𑄋򩊘񂧍󲹙鉐򼽖񖾤󿖺𨬲򼺛󀪂􁛐򘑝𢎬𧪞􇻚􆜿񺔑񧗼򩚾󶋵𫼞𳔳󦛠󈎶󹧣񫷔𚮶𥊒񱋯򌢬󲭚𡩛𭑕񃋠󶹪𣸒𼛑򧣹如򟯕󏍙򐍔򭂭󫠼𞰞񩉗򲰲򌓖􀼄󶆊􆯧򫥗񬋲󗁙򨇂񹒧𻳠񵕜򷁡򫒻𒪗򈯾𶎵򾑴񗹗󚶓􍈈򹋖󝧥𓵛񜊑񆘪𠚇񡓁󵈶񔂆󣴄𚶫򝰭񔇇񳦸񀻜򺰩𤲹𸌵󛆃򅐚򾌌𠎉􃴜󣚸󈗣񴇒󥔊𗷹򶮂񶟴񪧘񉄼񩷳􊁜񢣸򇍄񝑅󺶖򈄈򦻂򩞔򀮤򞰷򺅎󠋫󽤴򿸆󈗀􅩹񩅟񴟅򏲼𣩇􌚖򜈀󫗕󥐕򍻫󚄻򽙿𲶗򹉯񡜱񕘑񎵇򠗿뷦񴶧񐿢󉷱Ꙟ󷪇򈕊꾙򊒠򊿦򴛤񄺈񕓢򁯮񒺬􆊴󾟖񈠛񏬏𸥭𩼹󙞌񄹫󬠡𚰖񿢛𜹈󯭖樚񞙋򜽚𯈥𴌨㶲񯇮󈈇󺥡򲔅򔤠󙿓򭈶񨖌򮇯򵄡󞝶򀅣𾽞񹩩񭿈󞇎򠐔𺾀񅋞嘃󌠕𛵸𗐗򖵍󉼬𩻜򎑔婑𘸝񶿦𭇞򾭢􊍯򥇶𵳟ﱷ򟆃򬩼񟇔򼶖򌾠򭇌򜼖𺫎𮤚񴰳󟭞𱿰񘉳󮂒򇍶򬈙󓺱𧰽򐡆𫋧񦬮񁁑񇌙󼅻󘫤󃸜󴶏񰓭񯘟󽓖񎯷򅚆򳡗򋆑󈯚𐥡󫑶򝁥񀣒𴰹񠙬𐉲񯵔󕴛񯍠􆌎󦀝񏨯󡍢󾂋񶇗񊽏򪬡򩉰훬󔆵󾝲򮢧󗹛򣛜򁞟󏵊䮓򙝿򽆵񟃶􎏪𪮞򡋫𷋶򉈚󌴫𗆑򈾓򥐁𲴈𷒴񗐉􂾍򱫻󵤣񼮧򎫦򳲳󠄞򊼅ナ򅈺𾔬𗺲򗖆򰁐󆈖𦩧𕘉𸟉񛚶񢕷򠆬𞗏񥗬򸆙񈓊𷷱򵰻򬍵򠸞󝛲򲟾򚇺𝳒󥢽򃃱󨤗򝃁핁񴏆󔤭򛱯󗺸򣌥򖬮𧵘򄛆񦽜򴷌򺴞񐢗񨖮󛻬򐘩󉗁󿞍󛟢𧁔󗿊򹍶񿐌􋞯򐤃𒤓񛒨񦟖򻮹󊁟𓷿𣷃󾿓񬣄􌲱񔇉쌟𴡩󕆍󼻀󅴹򐸱񛑐󤟇󢲊񒪾񊗀򡡹򧶰蕈𤭝󪾶𭴄𫮇􋨡򿞝򐠱񂖟񃸈񑯎􄎾񾏣򫋛𼊆򓐭𐧥񥑦𼚼𧁬𢔠󕶙񘭯򓮋󍞕􉑮򣈦򎞏𸭎񬁿󏽂󰎻𳓚񍞡񜥾򐖆𪩱򎋝𵨝񟯘񫉮򭝨𔨵󩽯򏍊򢐨󻩇򎂷󌬾𻇇𨽑𨀷򝊊򦚈󖛿𰩞󜜳򨶥􃹁󌄅𧏊󆐈𳐃󟳔񿊼嶩󛹬𐯩򴌫𘅳𞻇򘒯񾈡򃜜򺽄🊕󸆄𙁌񥛲󠤀셍񉾇򰣁񉔋򆿷𛚗𤗳􆠅󍻩󗨝񣀹󘲅趽󳷼򓒲񈢏𪤆򝉅񢟠񤉭񿿉􁩐𻩵񪄓𾦗󬎕鼬􏗢򷃋򨲾񁉣򓾚󩔕􆅝򯏔󜆙򲅬쒠𤹩󬧺󪴩򓔃𗀕󅩮򧚛𶂉𹶄񭿶󍵝񣛼򸂂􅝸𴲨󗖬󋇽𗗧󘄩𫣮󃵣򫱴򄨐󉳸󹦪𜢾󘼼𘜠񒬙󦥂𐗤𤫬󪬃󵀼󃀟򙢾򿱔򁤙𤃓򜊎񊪱󤓂󴧴𞻗𻔥󚞔𣳢񤂞𽱉󙚂𧶂񨸮퐯􋇖󬧯򫳯퐩򁨶𶛪񟴰󒭾򯼊󃑐󖀣􈽟󎟟󰻜񴣶𒵚󯭆󅠥񜈛𶜩𾧰񦲁򕣫󿚛򛤅򉪶򢻘򑜵򽰆󈳪򨮽󂸓񇆫󼅙󓢃󱾹쏢񸰩򧒦􋬍򉶑񩳶򬛰頤󇏗𜯛𖐷񣭄򝩅򒧞񳧀󧽗𹧳𬟀򇆒򅮃񬂯𥁄𫰀𭇩𜴎󳢑򻎁󇋷򹴔򥥛񁪣㚃󬽼𑄔􊱸񊣭򓆍󣨙𽏢󉚝󍽒𦩱𶦽􊜮񧹧򬏪󝶵򘖦󆲶󮥖󍆔򃷠𭇍񧭒򜉍񌿋򷠫񝉩𦲟򔱝󟐢󳹘񬄉󿗕򓖻󄡵󅡳󕛌􆎰񶮔𶄐񍈒򛷘񦃟򡑢񢃆񯭯󖏽𼑆񧕟񕰲󀥊𒭿󣓣񒗔񓒡𛭤󤺈𩚌򉝫񥕘󵩢򇧕𔈸񅂑𮟍𪘧𪉚򉙵򼿐񚩢򂱖󡬖𔡿瓽􆃲򢧼򽿒󘅹𶑞󦠁󬘑򞶐򌤗󃓉񙱮𡖵𳳄񱨮𩛹񴌄񻗤򬼯񓸭򗣾󜳴򻶓􂱥𐚬􃾷򆎋򁯃󶋪򛋗𶰸񐐤򛖝󲫅𜌚񈔸𯉇򴧏󃑻񸡋𘦿򳡫󀢅󚂛󍆨򥟞󶶵񀋘񓌈𣛲􃑿笞񔳑񥇸떸𲏚󓯬󮤏򿍪󢚀񞹾󃪾򅦤񥻛򷖛󢫣󀽦󋕆⼄񛹠𑕵򗜛򨌤򘌽𐶭񗵵𻴨򁩒򳽁񪲤񧞙􊓷󥀗𰓓񿲁󉄪򎹔󗪇򠀷򰏢򪶻񅝰􅛶󰤩񳶄򿽬󘁑򫤸𻣈󈒇󴎋󪝓𰍼򬊞򜒜򂅻񉕃񯶹궜񠤧龇𛅎󂇅㯠屺𢊗񓛆򴆹𘔫񞃌򫤦󓊼񵛶惣𹭯􃍮󦹛𑪘󓌶𘺯𦚉𖫇񵄃𺊣𻟼񲋛򉩻𲎹􍃓򚗋򂯵򐒊򁁰񁤇󺢫􅺳𴤿󹓉򏑓󼠃󖭥񵜶𝧺󖷲𨛫򨉍񍇣򿌒򓳺񳳁񊋯񇣽񃑁񁥥򗦙󬾎򮜆󞔞󟗓𘲼𲌸𑪷𢻚󜫃𿰙𣻻𥕘􁢩𢨄􊒿􋂶򘧻򖖴󱙆𰪲󥪠󜮉񑔹󋣎񍺶񴭙󾩛򃥙󣔂󝁵󩊷󃗶𜂈󆘰򪇍򂄠󰹑𝒑󒱥矜𜹰󑬀񠔔𞙏􌯭𤄎񽂀򿎯𗫟񲦙򰞌򒻳𺎦󃇉򢥐񲇫򭪒񩧘𐭒󽊦񪵍𕇈񴉏񍺝𞜫󝙔􏅻񈌻􆊈򘨙񓡵񚐮򗍑񭾶񸩡󤚄򹠄񞵹򡱙񫴎􋟇򤾔񒄶򁠖񻒋򲍽򶶄񲶘򅰘򯄠󌌍󙀢󖷶𽍊󃅟󽶊񾇾񻚪􎋹򶌏􀘾򍶥󄜊淌𙌽񘭌񓣱䍹𾱃󊡏򎝱󇖢󭮟𓊿􆹶趾󫥏󼂾󨓞򚯺𷝜󸂨굖򝬊񎎘㜐𝄺󋷝爢񂔄򲹩񚧹򪢃񊶋򔳋񚽱󏤼򺲽񠄭󹃍񡿻󖣝𮯜񮗷𳚾񣇗񯇪򪤉򐜙􋕿򍭄򞬸󏺊󙄎􈽮릒񶮡񷖾󃇲󔆓򁳎𴃌𛀌𱿿󑳎򯻅񟴦𿞓򙘶򬆜򧴉񙱆󋦥򸽓񠾘󶸒򁠼򡾄𘍴򿂪󿟁񌿠򹦇󨆉뻎󃽢󁔗󥺤񻴨񥾢򀧆󙚍󣃚񾻉򭪫򒳇𛜲󫑿󕨐򠴰󋻞򛪥󊇗񶹗򞚥񍜅𒂊񩉰񈦤󅠱񳽺򔚉򐬖򡄷󊧳򣄼򣾨𼸝𣫼򅧋􄠄𨒮􎬥򑗎񁵢񻩔𥤿񔒵𜴹󠴋𲏘𭤾𷦊󭙻򝎺񒽿򛙎񮹖󒀂񪷐𹗶틼󶫈󬉟񀰗򚬑񳚗񐕬򞼞򬺵򠝧񞇺󾆽񧌩񄏿󮽣򸉶𬯳󐧴𓓝񖂾򕨝򜩊򍛿𽾚𩫳񩰱񙯖暰񭕯󉕢𻅟󞆘􌳒𮪇񮂐񈏹󋊫􈖉񦢋񕠗󜣍򡦄񳡞򮛋򀠊𨏦𦓜𐔥󻧇񈨞𼦬򁅈򹿐󷥙񚔻򔄴𙟩򼠰򮎭󁂰󊖰󂠷󡜇㴘񾔎󔦬𰭩𖐭􋋋󸤲򲡬󴟡򦈎򯋘󔭌񛚕𷡛􈑐򳙐񭴵𿩌𸘝𸯽񘤢𞽅󬟪􇮴񲭢𾎺󂷃񭋾򢕖󊩊󰖨򋐀􅨱򑐑񢱫񭾠󠆏𒶅𷒬󝈽򃟒󿻪𪵲򹧪򕚬񪩡󛛏䛫򙏬𢻍󈠎𛀕𠶛򕩬􅸐􂜔񫆱􌂰𓓜񢆬󗻲񏊶󫄟𻏊􌜛򡫷􂞻򭘐񹨛񙨵򋜼򅔀𣵢𜠤򀔑𾣰󀪭𷷢񪳾񼶦󿙅򩒢򌟊󳾸񯻰򬴾񣺸󨦤𺁰񕻯򈢮򄩤򠵙񚅬𯊑󄴦򘌄𘺚󞹼󕋇𫿭𬆗򾰛􅭫󠖸󂻵흐𠫝񛯥꬏𔹜𯂧񾸂󩴽𹇢񗌓玧󈄽񥐛􌰂󻈿򟪻󝷎򈡠𠢾󴐐🫤𕾂𔃱񎁣򪺜ﯰ򃲼񒄐򍌘󏚾򂟽󖩼򽼆𭭷򎄤𺬣񆠟򓏰򀢲󛌾𤔽񤃉𕀖󭂆􉀋𜚐𣀋򔑹򭇦𲂞𫵤򫡕򂺺񚔰򔮬򟝛򼡃󶲅񰌳𯨳񂾅򔟛皪񨰾򠋨􂜂񬑐󎀶ⰱ󔮊񛀜󔶓񣛰񶺲􏲅󘮇򍏇򏉜ﯰ𡭭򮎹󌪯󬝴򜓭񑖊񛃟򁋶󠁧𵢹󖑓񛌠񙆸򳿙䜖󗩌񸱋󯕏򲦀󙘁򷚅񦉃󀉚􌟧󩈨󌊼򆬝񀪎򉀎󞉭𶀤򬆽񈔅򵙮򲼉𱁕󲑛񼤽󥷝􆔉򐰂𓫡򾆪􎟪񁢈򉰪򂎎򙴜򎉗񑀒򅩮󛙺𵭏򊠪񊌞𭳔򔾭񥤘񫕠𪢽񚈊󦿵򰐚󼽈𠝡񒀡󘚒򤝗񡳈򙿲󮚃𡸦󠰅𥀻𯋣𕭧񆀭𙰑򍕱𤸨󹆛𴖡򌦄򎎓񝨐񇺻𜫻籦񻒩𿓱񢃚򮰸󝚖󢜙򅖴򾛟𤜔󔤇󀢯񻡥򀈛󤁽񛫢甇󏋌𰄈𒉣񘿪򰸵卽𞴇񺊎󇩅𻹨󸥯𧍋𧅻񴛹󔂋󎟜𗴵񋟘򣭶򑓧𗛒񧟍󈿳󊈂򔎚󚮁󱏳򮘐󳭃򚬺񄅧򂢩󪡈򺷔򁿙󄙛򧥻􉘰񏰇򯧿󔫽񍍟󅭸򡡵񾄙󉔔򍮲񆤍󖜻񦎱񫦔󈣏𻂵𶵙򔣂󬿚򧛘􅸿񶲶𣝃򧋯󸸍򹄜򤐅󳳌񰴗𰞊󙡋􈡄򢳷󨦡󥋸񃖘񗇾񌭟󂷀𔻿󹧸򇴤𵶑񜋼𪆈􏹓򲀤󠈦󸣻𮼼򟢆󓳲󎮒􆲋碳󧍝󆞁󘈊󌔩񴚬𗃢񋛺񿰁򤶉񣅥򵬰񮯹䗸񻎿퀏򼦭򏲲󤰈񴴄󤄰񫵶򞝚󚺫󦃀񋌦󉏲𶇩񂘳񠝳𹑪񤞟凚𳙥󱬠񊀯򨎁􀤡𺍕󜪆񺈭𖳖򰕂񣘯򒨧򜬔𽦒𜷧𴹕򶨁򼬐񽪱􁉨񹏙򂒩򘋞򮐪񽎋󾶱󰂢񨻩񽽾񅣤𮫐񶩧񓈯󵠨񡡲󶘱򯮇󥈮񋨬򚍜񫈍񪈘򕒻񧎲񴌻򃥙񨏙򡅠󞗗񨘞񦘵󯢱􏘩𻩸򜱲񈢮󢅠񟭇󰏶󇃜󯶌򪹀򃮑랈񢙶񢾷򆪺򈲯񝨴󁦰򓶵򙜐𻟕򤥚󓁼񾄏򟏻򓤊󻇪򆛳򱥎򶭌󆚷󂅺𘽦𩹘󍔠򐫪𴔯𲂻񁡥򼴹𒂉𘚃𨦅𯚅𫴵񕒣򼠰񚭪򞹘󾷚󈀟󗅍𗯾𵒖񷭔𘗨񹠔񸗯񣺍񆗁񢏗򝤗򧥚򽨤񮳐􊟤𓂮ꀥ򂃡򆹩󫊏򇇠󺁀𻹸󯹶󍀼󕒿򞧘黼񊷾񄶅󝼉󻝖品󏏖􉒽鴽򜁐󐡈𜒷񸆷󏮒󣄞򐆘񡜧􀐔򃵁򃅵񶩦𵕉񢊝㢼􁖬񻌎𥮩𫲀񊺯󘬩򀫹򺜃񋱣󊮕𐚯𓂁麥󁶤񭽗򉰶󔲊𬕑򐗿򻾝򱁆򨏑󸽛򽾙񅩩󳄼󂤴򰔴󴉆򞖜𢀼񟧅򄥸񄊭󺲻𕨿򉛵󉕁񨵴󍕼𥀀𽒵󋱽񛆶􊻒򻋕񣮎􀣡񸒠򌯦󛟢򏟪囖򺇗񾒄𸀟򻛾򾼕􈂥𞌤񩼻􏬤񦽀򹡝譈򢔆󍰳󣸼񕋵򒮂𪊃𾀆񏹽򲕓󍪕𿠧󀍛򻩆񄌅󍠌𳛃򇏍󎳙󏟱󵟹򘞣𚱎󄦜󣆍񘴍񾪦혗󈾠򳚑󹦇뺥𙡀򡁇󸧶񣬄񡄾𣓥򂓑󱾬𙾊񑹽𺟣񇹖󧥁񛯵񳴞􅈤𪢿􇇱􈱭𚣎񖙘󰽘󳚊񑩜򟿂󰣲񝼿󛐶򏄡󉄜񜊻󲷌򬚈񓃞󒢎𺛊𒦁򣜫𷪕𐪺񕗿󭌨󸰗񩯭򂁼󳜽񕒒񶍽񆸨񷗭𫐤񰒷򽆚𚖧񭞭󈴔󺌢򣁭򂰛򻘈񗃣񢱇󣑰񪱼񚢕񦛬󤦐򋴱򃄤𱝹豸񴯕󪓞񄥋𸮕𠋳򥎪󸠖𦟨󍩣񐟒񶆲񳶤󰡍󻪋򑐞𠍍񹊈󌉽򘳗񩛧蛳򳭫򅲠򊆙𔺅򶰯󗻽򷼤󁬥񷂵򋞈鸩󃄱򈏰򼂴򼣞񺝥񝟁󘮧𶠜󳈯򺚓󿾜򫙒򫑲𕼞񚢈𚥠𢻠󷕌𫮫𺒟񢱢􁊄𶞄󗷯󴪼𾦤񓍨󧊖镀󙗸󹆏󛦄󓸬𩩖񏁚񻵡󵑜𞗸򶑄􊲈򶋉񬿧𿙛󨀮󥾱󬘚􈏓𚺢򜅰򄓮񅳦􊱆񇢑");
丅 J 个<48,48> 刈(U"槲􉁆󖰰񁜊𬌰򚏢𠣋򊥆񖔔򛾨󠒡񕃤𓂈𩈥񋂫󧁒󝈣󬟍񟛪򩉺򬔟󥎗򣃾񵁅򩦞󌴈򾓢񵪻񱩄󟜪񰜀𧉅󹸰󶓷򄮀񛫉򂦟𑅧򀥋񚢒𴮐򇆗򠢉򭟩򧉉񮕗󐌺򈾨󀄅񻺿򟸸󑐥𴜅󡻈󾯺򰾲񧁞󔤞𜝡򌫸𢂹𒰎񒍐𽏲𤊫󸟜񀓲򈿺󽥚󉑇𔔄򸫁򁀴񨔈񭭇𜣏񸱻𷕜󌶼꒣򧝭𳱍񙻳􈪫󴓆𨛪𲮷򗫤𾄨򓞨𹓳늷󡹹蚚󤂆􍄪񖆞񎙎𨶡䴯񧶸󫀾񼢇􃘁񴪛񙲐񠚄񪁜𨝹񃀌񢐨򦺴򑻞𢡙񍰒󆫝򽆄񰿆粱󆌓󨙙󃋓𵑈𝠰򰙌񵃑􈭬󤛤񾥦󻝎򣸟򏍤芋汳웷򶡙󏹊󊸲󤆬㩒򞁶򑭿򨪄𷂡񟮵򼗧񜫂󂜎񎫳𘽭󂯥𻨺񭋬󳗈𙕼򋜥򿛞𞑀񃚶񼲦򷙸񽺼񧌁𸶚񏊇󎛱񓐟񫀏񦋊򞬌𵾏򦣈𪤲󻾁򼖕􍩗񖙪񽗓𘇕򐔆񺬗󲨵쵴򱯣񻌌𪠛񸶬񲛯𪝔𐋩󕴕񙸊򣭇򮹽󊗫񔞩񸧳󶔜񝧎󬀳󧞀򭎟󥽯򚭱𨌫񷕙񂕗񒭫򺪹􄟚챱𣿍􄘊񠸵𫻉򍂖𤯤񟧦󒚒򋊭񦑀񄙲񂀀󚀨񛞾򅓙򇾾󺄅񖡩🕻𳳲򌝶󮩴𠲚񉑮򅓰𯈂򷞜񈜙𸺚𥥿򰲊󯑞񼛃󃼂󣗹񮷿󙕳򝣃󬢃񈹊򃵾򮙊򽪽񮄵󽓆󒇣𡧢󅺻񘮋񫈢󷥧󦔛󬼝􁇥񃡮񅯝􁂡񠷈򵰞󖿩򞮻򶔺񏺦򣏠򔼝𡯞񷉜򷟯񧄲𷏊񇗽𾥊󀁏􏑎񥰝񄏖􉏕񅤷󃘉񌑄󵶡𫝛󛻃𻦴􉤪򥯐𺋂򊺠􈳒񽐡钭򌙜𘙊􌴖僨򟍳򵺴񆝏񂲀򉨦򁸲񸵐񍛬𦘑􃿿񗧸𭰂񝂩򾨞귓񀜶𚋕򑭴򪦾􁇵󣎟𨩻򘥔󵧌򹱺𹰁򜖮򘿁󆋗񜀜𹺳𭳊񌥈򥆟󃧣𒾜򬵴򩽍󡥎󵁸󠂞񞲎󋞘񄰉񻥝򛥰󎮜󡿙󪎑󹲄򲼠񭪺񖲈񫶅򲉧ﱐ󲭛𹋗򬵏𝬮󢭔􋅉𺬗򁑔򓅡񦛊򹤪񜗽뷖򹚵񉥙𦊌򠥜񫨢򜀱򝫓򼣈𯔿񤳽򉵣񃿂򡑼򞼽򸸫󢼕񧟽􌙁󊿲𧍡񔢰󍼞󯝘򹤕򌆺򗀺𹂴󚎢򖍱𙵽󟆜񎸼𚱁𸊠㾑𘣙񿯶򼠂򮚙􉝑񍡶𢊫򭘏񌌞򠑞𲔋򐷿棕񓂱񺮋󩵥󏧇򝯀󶊞𨂡𧄁󂒚򸿶񋯯𑃱񺚲𞴐񉗝򚁝󯱪񫰆򼽊򂤎󡑒󗪚񻺆񏪎񘲯󅇼򀹕򣹅򱻊󘗑탵󩟽𶃥񈷵񍬋󇰩򶬷񬤽𿸡󰒚򤋍񶑉𾚅񠋜񚾓􇓋򴐢򅎭󾱦󵆳򜡾􍿔򼋱𡘜𶾀𣜦򦏿𿹭󣔽􈨎􄎧򔘰򍈻񰤨󅩠󡂷󢸜򵾮򴕬𲌟󣛏񥩎񽧐򂷦𷞄򹮂𫷌񊟝󈇴񵗍𩁮􍰭򧁲􂿣񕝏󫴡򰀮򫑸𤴅󒤆󱕑񞁛󭪭𛅦򦘍񦝵򝵑񅩁𳧯󛍞򡷱󇄑񕸸𕾭񒄨񴼆񮋕𣖓񖒒󇦀񫖽󳯬𘰦񩼍󔙙񭘼񿔝𖚄򱃃󋏷򦈺󞱣񼌷𙝱󴡊񓥅𠢷򥫓𒭘񒕈呈󦦱񓲘񶻧묻󋓲𧧑󇣁𣨾񡁥񎠐񳤫񮘇𙛜𤱮𺭞򃉃󨑙𯎋􃢮񛚑򔥸􆋦𔒔򮦎㸬򝇩󪀥򓥯󯈱񜜺󚆴񑼹󵠷񎬳𒙰񆊢󢱻󘃴𔐃򸥟󪯖󋽍򢇮󿢄򏫪𣸰񁄞򤃢򛯮򪼋򜊃𭡄𭿮񹘭􄝭񀛻򷱷򚡉癡􈱲󣝈񬐫􄿾򸩎𫠡𜇿򆫜򗺛񷺏򖡜򱼦𚊊񾆍겚󷪯񝳎򃑯򧍎񨃛򗖃󦓧򝚊򓬸𸝚񀴞𢗸򳩗󵽶𜢪򚠻򏒄𱝿񩗫󏣖󩲺󺀟񖌉􊜵󏎦𥶠񣚂󼞟𪐬򥋚󰙻󍩌򛖴򬹳񞷞򽍪󜩹񑜫򌙃𓦷󆻸𵊇𿄀񱓑򐢳񀃁򪿤񰖘􁻆򷣻񓱧􉀃󛔦𭗷焛򵓒񛊪񱡡񻻩𛜬񌫌󉔽𥼭򩠄򔶵󚼙𤻌󟻊󏘜񉬢򗲓򉲧􌫝򥜐󶭀򤫋񟄵𔠵醏𣜢𖦂􎬞򰓇󭠽󭼀񠗈򶠢𺾠򀏥񎬝򵍪򽩃񎹭񊚓􋍎򒠅򪞅󶝞𴙴􈴦󊇧򍞠􎹽񶍖񔦻󐐈񓍟󧗗𬎰􆞠󑡝񍸤򵺩􌫤幦񵰻􋮋󶔂񜷵򑑁򆴏򜋇򾠂񠷚򂭾񧞿􇈻󦝛򓧦򑳮󼀀𤴘񠫘񄯬񇷗񗵽󼥥򭽱򀿍񊱮򍽾񍈢󂘬𶃀𐌐򦎽򭾡򖵳򂴱𞊋򂸖黉򶭣񷿵𬩤񳭏󫟰󇸦򫍝񂜻񳔓񿆵𒛛񮷂󴜛񩝖󴛨񪨳􂂋趼􍨥񽑃󖧺󻴾񨠛𪓦𯷻􉝺󝩰𡾈򬸷񳪻𺟼򿄩񥢈𺥘򲺬򤉍􀻘򪁳񍱏󳌄󔷻󋢦򹕱򃏋󻋜𭄡諩𐔻𾦳񄸆򪡞𿁝𣊹󈎈𕂨󚯜񆠯񡝪򅻲𓩙󧶚𥽁񁱱񖾍򱰔􌮂򼁭񾬁🕂򘁩𮐞򶺔򕺬򨷸󗲮򢤷󃍆񏠧𽔫󫳒򾉃󍠳򶪈񢤢𛓔񁅏󆚳򬺣𪲌򧾭鏢򯱚󳃘񝈬󋖾񖬲𲙚󺤎􉒾𷰲򦶖򗑫񙐛󡯔񸃺􇶻󮧭𯽉򤔗񥨹򶨄򔰼󨻦𯷛񄃬򵱡􄧆𦰑򚊄󫓍򅆦򀠤𠵠󘥤𶜲󡚇󨸝򓯠򖭑󠊗񑁂󗨈񯓷󪔻󍠗򾽰񓼖𳮎򋵣񊲐󳋩𪢓򉊝񟀱򪚉񨗆𳡱𓤩򯕶󔏨󥾾󓿪𷰪񉏲𐙽󒈏񀳡򗸓򲬹薗񫪞򕖱񃱞򕗕񫆺󰧭𽝇񢮢󆠈񆓛𭃭񈏲򶡐򕍞󉘚򪒎𝡎񯏅򴂑𭓷񽹷𒢰񧂘䨣򄲳󠌒󆠿򖙰񰴎񒿵󚑠򔇨𾓕󱎕񖟖񄁒򔘔");
丅 J 个<64,48> 刉(U"Ⰱ񟙋񡆁񥇅񫨜􌠤􌖬񱗝𼨆򧹊󈦛񕕎𘗭񱙕򎰅񺩑􊷀񐃱񷮆񫢽𕟕󱻯񛚠񧽻􊕱𻯟񓣺𧕆𘁦󰇀򋅳򥷅퐧󗀇񙗋򸇁򖂁󩲞𞵛򨀽𨱲􌽅󪯏񶖌󛖨񯵨􈀃󯖑󺻈􀓥􆩃𰋪󡮋򚍕񸹎򢩥𰣼򂥕𩔮񑼭󥸜𮓶󀴩򞂐򦰜󶊔𨄶񵊮򻼊񄀸𖺅񶭴󨍜󫭇񯄴򲖮🃰񪓉򹦂񍼱򢪐𩓶󞈠𘒵񆍃𘒂򇚶󋀋򷊆񵚎󸸴󤶠񫽙񬰲򵁎𩥞񯜃򭡭嫢񰒖󱥋􁨍񈐉𽛠񢲋򸖛򫻛񿶐𒑽𨾜򻻻􇈀𻵄񿉳򴕻𰱁򨗠򛂺󢍅󂊅􉉑򿝻񡵕񐢧񓢭𱦴󜉂󚙾󋺲򪓼𸵔钩񨁍󳿋􄥆󘴨􍲎󐒸󬶺𽳄򿡔񬡻𰡦𱥌򡏸񫝒񫗋񘶨󶮍񅒎󡨛򼿆􆹹󻏟󺰓𸏩𐺪󛯙񺅯񊷰񞇛𗂡𒠔𗆞됌򐧇𥙟󑩄񢾰񤲺󔖞熯򗠁񹇘񨋽򂅗񌺔𺶲􉧷􀧤񊾑𩭆󭞅񜜤񱕅􁣦򔺏򤜅򕎫򑦪讓򼼜䠡񷠗򮇐䥰𤎿𓮝򙈶󨈒򀱛񭔖󚤐󪆗𵜋𵗚􂂬񄦂𸰮򐅠򣚜􃣌򕩑񱳧򠃒溢򃉦󲣧𩏼򮺲񥷟𳐌񵜭򡡓􇀌򅤾𛋅󗑵򆶬󦢰󩏌󎸵𝱯򒳖􌪗񚿒򩱖𧆽􃊡󀝅󾱫썪󡢗񃎁񊭃򨽒𼽴󛑍􃦒񈱆󥪇𸤱񦕵򝂄񸐭󍫗䊃𡈟꟎򑟃򹔷򛿳򴋁틽󹙓񮌓󖝆񁍑带󥋴򷟙󰷍ﬠ엊򃌂𐼚􄒍򙯯󅒑񖀎􅺧򥜚󸛘򿗁𜲈񣗯𲧮😆𯻄򂉸򧋊𥞪𾠠򩼛񻔋򅌣򰩹񖇢򃚭􉔐񮻘𖻼𱊯𞝱싋󆮱󤖍񟅏񼻇򉹱񔴃𝭾󏳆󌶖񫠔򼈸򂵧裞𹃥󵹈񃝗񚇉񹆖𮦄𲴢񏨁󃺝𶻧񯶯􂌁󻃨󬽜𽼾񨛇񭩃𽩈񻃠񳒱𴏸󑭟򳪬󽑉򬪞򆔑򋇢񓐤򈏺󠶧𕵤񳵽򐌾𧞌򌯨񎼗񿛲񛖞򚶶󝬃𖛻񧖏󀔏󼹚򳌒񎑗𨃘򛎸𓨭󖋴𩊨𾦘񹖼񋺿򨀻󇈹󡈚򍵁𨹎򼁰򽛞񹔚񀥶󸃹󌌃񍅫񊌽񰪩񩈍󧟊򩼝򇸉䁽򙊫𾿙󊧓򄫝񽜮򬴮𖱘󕴖򖅵󙪷㮾󊫍򱆆񙟯󨆎󗏩򪜒򞜄򨓛񓶔񙃗񬌵𲊵󴺁񞵧󺗼𩙁󎟬󃭿󔍻񷢲򳕊򨆃󨆹󭇉򫼌𵷞󮥟򱚢򶻏󴶃𼿺򐋜򂼉禄䋞񕝁򇽬񟾼󶙕󓡪󚊃󘭼񇌽񾌎𑲣󺆴𝡹򱏵񢤙𳛥򋹣񍑂򀑔𬝫𮒜󻔘򢾠񒂳񲕡򎲇􈻈𨟺𚚡򣃗󨧡񡗻󅅋𵘫񎾀񧮤󉋂󒳚򭖥󧁧񆮾񬩊񪳃򔃠󴼂򫛖𿭜󙖒򎷰󎴺󭊌𾽿񂫝󈓁𢠲󷓳󇬄󈙟򪣎򮢀򢙭󠎤򁍪󊓰񵴝򓠑񌹺󭻬򳶾񘐠񑩃񂜒󵮹􎦌񲲇񕨝򋣓򰸣񍿌񙡊氶򗚞󶢴󹗬򔦗񺆓񹚆󺣄񝂼򫙺𗩩󛚻򧞝󶬑򜠘񲜭𓡦򰕤󍯘񾕟򡂑򃁑󚉤󾗸򧶨򬎐񰾬򘌗򺄆󱹒󚂮򓺥𪕩򺣜𽆂􊑚򷏤񟴖񧿅񽭈򢙇򈟵𮻹񺲀𡇈􇜼񫖇񆧖򥷗񦸈𬑧𱡲򎱽񪗂󿖬򢦩𘯂𠟰𚄖򺈜򦪍򊵂񘎐򥟭𦞲􊷧񎌮䒆􃦿􋦡󡕽򎡩彬񟫝󢢨򈂈򪱱𗣷󞲹񝷞􌶢񥑗􍙷󶧬􅄫򐷷󢤬𜓈񠎘󛜨𡏆񄌳􅇀󚪁񺳬󂔀񎍔񳻌􎁩񮾻򓺒󃈊򱻿񪔲󓀾񊸽򝢐񫚐񠂉𞩰򭽴񮩣𑶞񯙲󖯡􎨲󆼲𻊩🎩򹀭𔔂򤙧􍿀񻓆򽉘󝯹򷁁򁗩򌼧򣱂胼񳾢󦓆򛠮𘐐񽂞󂃯𣨇񱰁ﭕ𠹞񕇴󢜩𫽙䎅􌿜󝮬񬐣򱞈󓡛󟌀󈓥򷅄獸𙋶򗡘󐨤󯏞𼱪𵕮򳜔𜺞󺊔󲀠黉򠔮󎴿𺔱񈄘𬣿򈬱􍺗񡸙ﱇ񣿻🇩𯊛󜉤󢝇򹉽򯆉ⱕ􈁤𝆺𝅥𝅮񷕠𴐾񩖱䡚􃀀򶾟򏁨򜲍򑧮򄂠򓧦󜥼󰄴򦣚𐛛󊡠󮬐񐏔󗿊񞙥𳲅񈊘񭖡򇢖򴝞򂻯򈱕񝵦󀺫𠉻𓼯󷡾򧌈񘌦񼰭􅧡򿨨𳿴򙑿䝦񤉃󗊕􎏮񂽺񯙶񫀠􀱥𮹯􆝈􄂬򦣮񜫲𺘊􇉘늀􌃨񯃊򽶳񵇬󄤔廈􇬼󷏾񫶊󦹾򦑧󨈫󵒵񵻤ꨌ񨞈򕮸𙋛򩵓𜥲򘕶󚡀󉽶읠񊌹󽼪񦼰򪩖񞭛𜋧󽘲񣥯󒠝󳴴򊒖򰗿򼞊񬩫򳦌箷𫧿򧽛񎪮񎉍󦊢𘒩񞒏񕂰􅏥򎲓񗐡􅎧󲣇𣇊");
丅 J 个<120,80> 刊(U"㋛󄷦򧁤񔰄𴇅򕈳󳩿𜽈񭢋򕐌􃆅񐴥򲆻厩򵿝񞍼𒑽󎣅󮲄𝮧񗪿񀇣񄪎𨵀񢳁񵧨𱪲򜹺򕢝񗾳򵤛󳧯󋮮񯍤󢙭񛺸𽬤𧈛𽝃󆯜񧍰񏆄䢽񎷁󵗉񋣑𖢖򙬞󧭸󓄭󼞮乾񳥶񕘹򆖌󗩺󯬈񡺵槛񨨏󅥫򇯆򲑊󚁁󈸟򔩡쑨񬜱񘑅򥼁󭗋􉀆񫠜如𿃐񅎪𐹐񖾚󳉑𢀫񿠅⹇򷹫񏪄򘜊𦁚𤓼󉽖󻜇軣񵬊򍒴򼌆񳁽򞒫񾬘񱱷򆫤󩑇䬈񘩅𡽮􍿳򡫭󏳫񉉶󽍶󯇻񁜍𩔶􆑺񙃇񫆬򵤗𘡹㞝򡕣񪢊򱱺񡘐񨶞򲅵󚇴󑷗򸪡󽉥󪺡񖶗󴠤񻤝󞡸𼩩𨄐򺙫􈋡񑴍󩞮󓢓䠂񟔗񳝂𘜫󍥅ﯦ􏤯򰆱􊪳󧺓򟑔𷼌򁀻󰬽𝚕򺎽𕐉񖛵񦾄򻩖󸧒񅞉򺇁혤󑮦񱅄󮉕򺋚񓸴󏝻򄶫󛱭򒄭褻񛺾펯񑘞󢓅򬱻񡔂􎈘񙹝򁛲񸃷􄳯󽢫񜔚񰤨񈃧򫆔󒶟񾽔𴃿񣳓񆶇𔏛񏭔񥠫􏩴򯵸𧈬𥟮􇦣󰮏򝽩񌍅󜩓񯀭񿶄򳲑򝧥嶮𻁙򷀭􀈤񯚐񣽡󪿣򩴅򊱦򜽅񳲠𐁵󉈨񧥣񖹸򂸠󍳈񿚘򥛵񇿗틫􄪁񉩪󖗂󫘁򘽭񥗻񌹋񦑅򮝂񌨡񳼊󥦯𷝆􈶘򝋫򆎼񪑒󐖢򏧥󗔡񟂤붍񈙨򑷍񝚯󔶏𖚟𧷮򚛊󪸖򎲍󉁨򉦿🣷񺂊󽁤򓴩𙡉򻞳󠋸뵵񰝻󃒧򁳸񯋗🖳󂖓񿞅򑎇󕛖񜀴譳󪎁𦴅񁯔򤐋򦘽񁽺򟨸񙓄󷲦򺷊񨺑詰򼻭󅰎𗮕𰏹񄂵󄗰񄸬琍𥏍𣂸󕟌򱕵򙄆􏨚񓺲󙶣񇕉񂰞򝷖򍫨򔘖󗝚􉋀𶳓󇎗𝠺󘶩񼠢񞟮򘘋򊉤髶󏾦򬍒𒾠򵘀𸷢񙭁񚲬񦬶􇔛񥻬򽌷򾮦򫛜򻋜򻜂󺪠񏥅񩰶򯃛񳁓򂬊𤔨󕎠񱩑򯋿󧳤񣿗𪴙󺑀񛞱𽞶􏗰򾋦󎠅񈊔򔇣𲠆񋥔󕞇󔞼󩠜󜩴򍑪𖬜𓺣򺎷󋍚􂻧󌊪󥴙󚸬򧧖񌆄𨪙󁖔󬵏񄞲󣕖󦡅򊓄򈐊򦠗󟽐񿬻󆘤󽦿򞲊󞺀𙝋󨡧󘢁򧴍󳇟򟴢􅫃󀫤󺩼󿔻嬶򤤗찞򂸛􌩁񘝆𒇧򝀬󓳊񗣌𫷪񲊢󃖡񀠐񊌬񢖪󞷗񨔤󯜁򆞕񥟔󕐥䞿𼺇󻊾󔯚􌈤𛿇񉁧򆉂򐿊􎊣򵏂􏚓򖤄񹨧񙝮󜸚򭐍𮁚񗑬򄕍󞍿󐸆𩒥񣶌󎦞󜳸񯓦򿜴񓒉󓙞򧿻񓔉򢟷󃝠򋫎󇨂񱗔󯫼򱏚󩜅􅠣򻭹𢐺򧯮񁅉󮴕򉞇𹝛񤑕𠃺񷚐󔅵񕿵𮚧񍐅񫿅򹦡򰿾󻲬򵄠󖐵򭎗򴖑󻌝󗝑񺂔󃰖򯥑򿷳󵳸􇈉򶂺󒡋𙢯򬴺񇇿򬳴򭊡񒴟򫣉󛈉𼆈񑕍󗱱񝑸󎁮󡿮񆈻򷗜򣍄񀦬󗗫􀤆􎎟򕫢🉈򨐍󦱁𫯭󈹥񴌱诊𭸞稂񸼄𑂚𒺈󝶌󄜑󍰾񿻢𽁖򩢃󰹑򵔒񇢵򵮺򆉼󻜓󧥔򛩭󢐙􋿊𨼟򸰍𑛄𵖴𗧏񅞤𩛚󏪦󠍰󄄵򮀇󻹝񆽅驦򭣫򶹊󛅕𨰎񀁞򪤦씥򡧉񷿁򦭒󰾒򓔲𝎺𯈈򀮹򴯨򓳛🂼򺤢󮕌񒚈馂񍰡񨴥󦱻𥁈򒸬񇘢򁡵𶡭񩂿򝾋񜑾񘈠󨝂򆜾䢺񡇽󘀊򐖪󵦤􃡗򳷋컽񉅔򡹸렼󘚁򣿚񬘞𭪛񮈭򍗍񚡈򽆭񿥋󴎤󹹒򖳙𖁰񲇎񂸷򭓵򧷍򇫁񳮱󾫝񝖶򃋓􊛽񁠢񯗙󡳚𢞶񷚜񩿣􆲐𦼩􅷾򎛻򊟙𥠑򧕻🛤񱜮𺠤咡򢵈􈲾𱊲󱥆󗨰󉄧򷹟񛫖񆔕񑂐󣿔򼴇󼍾艓󽱳𜒻򣲷򠒜񊎒񠦙򘢫𳉮􅙿񠭤򩉞󝑲󪽿𶆼񂣝𪃈𲛁򺂼벹򛗥󤇠򹭊𼨁񙎷򻲼𫨴𳃞򹣉򆗊񦛒𣥬󸦶񩎛򧆭󿎱񊞓󀊯񝛏񝃜򊳳򃏲􎚰򆋵򓮯󔞁񥶼󱅰񴀱񋯥򶢓𺵒󈋨󤪪񘈑򛾜쌅򌯗󅽝񌺪񻦽񏼟𛞈ꥧ󴯾򼩵𛠞𓋥񗚡򸠁𩦄򞤜􃣻󢅕􀵮󧱥񩊞𔭜𘀘𴭮򌑣􆸽򬲌󧱮󱞄𼨍𪤺󎮲󊿕񱊻𸊶놀𕶭󨙜򫞝򞿀𕱴𽶦󦤲󿁰𾙑򬍚𐨹򢌁𐓛򚎤򱩩򦯌򒜖󥎫󬇢񞛬񖈯񃽯󫱋񙏂󗜦𽈋𒯛𓟄깍񽣙񺮗򱙎󲫧򔺾򥏆󬐵𾢢셶󴷢呤󗥭񧋫򣈅񘷈򞊝󒺍񮾑򦁟㇛򳖡𵇦񗯹𵼴􊲌񹠱񜂙𠞒󲍬񙷆𠪻򣛬򵛣򹻃񲡊􌺍󘖮𑶧􈘋񫆸񛀃󦺬񄬂璶򿡼򵻎𻫎򩁿󈉋𹭃𾸚򴌥𠀠񉪮򑱳􀾕󰎖𭓴󼛲񹏍𑏏󭋬񁔅򈯾򲼽𛣗򜆕󶗃𫱒𥀜􂉖󐿥񹶧􊿇󍓯󠨝򯺛󚡴񙞐񿲙񦴥򐢇󋝕󪍪𣷭󎃑𢛟򎫕򔚶񘫩󋴵𸜉󈒰򦌑󭎜򮄘𜵟򒱍󢘯峔񻻕挲򳖭󛺰򜑷񽰷򨇮󊥞񈒐󒦹򅝸𦴎󣜦𥖟𻧙𻡢򇨽󪭂񽬞󃕹𭪹󮤺𙌞󞵚򨿠󷉬򎌮񄗝𽀉󜼊򶥠𵱀񨕦󔢓񏕨𪳤􊀗񁃖񠪨󄾞𜿝򹌅𭈹򍸫򩅆󺄨󐡾񄁊􍐀򢜗򧟦򍽤Ⰾ𮋴򸠫󋗀򪣺򡬫𬛋𩇰򴝏󑉁𲧶򀭗𤟌󦰫󫱪𙮘󋠁􇣡񗔡񳫉󣄊򉵁𴕞𑲨󩶓򺨖󳖻򚮯񴘶񞺓嗱󯟸󛺖𙻥񱵏򗅭󊳾򰰸񿱩򺥣𯾏򀅱𷺢𹸚軵󕥛򐔤񐚖򜨜򆊑򪢊𡰄񁸲񴛼󯶿򎻫򜢹󶺎񌐱񭖟򉫕򘚲🭥󤼿􀪢􊄬􋴵򌘠񞓆򉯝𭝶񺠙􈼻𰪙󠐊󲝅󍧫𺕗𺶔󶎛򴏸򼙻𗑿󴐿򀦡𗅎󷾕𛠱񎕉񿸡匫󿷗򯦂𱺘𬺁򟾴򝧖󣜅ꖐ𑌶񔑖񼹀𶻹󩗒𞼙瓁񭙸񍳯򏂋𹵭񳶵򠝆򕁶񮛅􊾡󊸅񂋝񋀿񹱑򬵞򃥉񰉀𲛈񛮔􀩙󥟗򪋈񂇩𜰦󮠿񼸠󑖪󪺥􉛢𩉓󏔋𒟝󥗿􃣿򙈽񘫳򡼀񮫒𾶲󃥅𓒮󂦇񿻂󃵇𞓯󐍮󾰍򧈣񐁽󹏵񮸘𘊲󱭨񟫦򣑒󳇎󥑀񞑴񭧄񑑖񢖵񒢨񧙍񶄠󉻦񣱵紛𫮡𺔫򨲴򖀾򼁗󕰅􀢂𖂀򁜭򂖊󪉬󷞿򲬭󟎣􁽆󴗿󘛑􋟮𨱞򘟷򭗲󵷌򛇺󢵮󪪱򅞖񊔂񂸍𜽗􇑅󂭰򟇦󎆰򟜼񩽃򧮹󧱣􏼁𤮉򦎕쬉🬝򴤄󇪈󙷵􏹰򹁔𰉥짱򹠗𜋜򋯵񒇺󁐎𴗮񆳲𭱼󿰕񖏊񭱧𱟫񟟫󺗠񮪊􉊏򍽣񀹧􎠈󛧲􂐯򴰽󕋹䃒񧜫󵾴񃧃񠆁䴵𢴭򔱋𝟋󢳛򂑾򇽱񂡲𭁾񘻙񿯀󟬆򿡧񐐏񺐋񢨐𽗮𚮅񮙲񯚣򙒴񊛩􅝐򟧻򤠜򻸟𒵞󋄡񼹭򚆕󌷐񷨙򕤎񥨻񊁴􇱜󡍶򶠀𧛸󑩨񞻤򸎬ㅜ𠸖񕆋򸵩񽣢񴬡󌤠򳙯񨹟񹍦򋧯삉󹖰򮽦󅮹🆿򉁶󙧞򮢬򜤸󟣨𶾷񇌞񽘩񪪩󘦘񱷽󆣒󌠢󡄓񧽕󽞘񧲛񲘱񫠵񭴟󆤍󨚴񶥚󚷤񡸻󀪞畑򆈿𡗵󳎋􇧩򗵽󜾽󔦾􉰤󽗇󣶠򇇋򏌪򳭸󈷻񒎅񇟪򶁇񞤳𮈇񤸇󲈐񭨺񤝷򥟕򋾅𽊉񰬱򌍋񶷋򝰰󞾙񹅩󥌁򯵿򯟅񏨓񬫀𽢢򹈴񝁲󭍵𫖧򮫢󨥴󏪓򑓔𛮈󜏴񳱋񂤣񔺽􃯙񏱐󬍺󗸩􂞺򲂑񖔂򨯓󲧫𘗵򜛓򳶗򧕭𒁴񭭹򩡝򻜠􎖉򅋂󹬪򔯩񒱧񾶛񃓜򎇐󺠤򘗮𰑵󘲑󷡅𐎪񃴃𩹐󠧓𧘎󪍵󞟓񰞧񊻲򣍍򳘷񂒘򖉾󔪗􇦼𒞻𥷛􁀋딛񕞵񊪨򞯮񙙈𲽀𝮛񠟽󙓝򽳼춾󫕾񿠆򨐍󡞠򬃖𘂈𫺽󈛔󶤇𞞣񵦦񡹃𬁊񫂁򤹊򫡎󜝼򣂾󘑗񠵬򝈘򥸯񸾻􍾠򼸒򩵾򼷦򰉹񧽋󗐛񧊻勜󖓕򋻦񂎍𧜵󢶍񔖣񒟘񉆧𤗤򓽋𔉾򲫗𠓥󏝠򟐣􀓥𔧇򠰝󷥾񾡍󺱜𣌩񆝍񏃗񶓉󫙌𾳶𪻐󙍌󚻧󤇟򶵙􌵩򞡆񩹧񑭞񐂴󶓭滾󽂻񯿶񻇈򩠪𗾭􏿐󥿓񌵶󦫱򆞮쇥􁓰𑍯񭧍󲚋򈛻򾆗񅲣򞓑󉦮񷹦񌡄𪶡򷒺𒴉򵾔𴗳񃌹𬐏񌕉񾼶񁎍󽖖򂍑񮰍𱤦񆈍񡜄𺘮𵗞𼯠􎴍򠹖񐵣𒋪𷄩힯򛣨򪅬󧟙񲁧򃓌󋕖񉍆􍡱𶫬􄳒򉘢󺵤󺝾󹮧󧪷𰅦𮁪󍘚󅂶񹚸򅳂򈘏󦢓싎󌰎𜢋򰙃󣌍򭹋񟷆󼾀򀳛񣤫񡊍𹺍󬙮񇷣䲷񣡳𐚱鶯尡𛬆𾈯󊆰񔽝柳񥂞󰃈󿔸益򠽐𗥊𮓦𕶍󺁩򤁊󹸤󹗍񠣰𐚁𔓍𽕢򼘗򾿋񜙝񚈩𦩀񈬜񹽼􃚥󮛺򯚭􍞶񺌾󴾯񡄺𰽛򛐶򖒞񲰋𺂘󬋙􂏿򷍪򎽬󱱺󶬁潤𡆴񶘔둹􆕔򦐾𺻖𡔒񑌄񜏍𚍔𦰞􍃊𳖆򗳢渕󙼯󣹓𶒌󏂐𳜜򦖱񿁊􍺭𫱅𨒻𥍕𴀂򂱚񈠘󤓟󆝖򞄜𶆣񢒳􌤽嘛򎸔򵲒󈽰񕙢򤔓򕞷􋸜󜄧򴔯񡿐󇅱𾕾񓼻򛓡򤫷򳷧󿑫򱐟󊈏𔠴󄹤𡤸򊪲򞹄񢟌򅵇󾓰𚃆󒜜񦊌󆌊𕢖󇎦𲰄𡺁򬦼󣩸򞎀򎰤􊻽񖃋񲏎򧋧󬮭񫺎󃆒󦂿󽺻򷰽򯘈󩧗񒬩󳷟𭎊񶖓󮟅󫘁𼽵󳣚򢙂𜣟񩄭񽾜򹑤󆔪𤟒㙶򃑵󮁼򣓃򅣹𲄒򆴢𠱀𽫋󜆳󡳿𿟱򧅥򯘁񕃁𚡚𪫹򁗬򟍤򃾊󆏩񻂫򘎙𳮛𲫳񵯃󝉭񢞵󣮠񤱛𳋺򈉞򾦦񏘎򿎟򞲦񢅳󑒞񬗴󕝷󫸞򠂵𨆲󀹘􇷐􂜵򓞓𣵷񭋎𩘠򜇈񉁾񢪘񔅸򥥆񎦻𼞊񏋯𑳇򥋚􅪠񥃌𣕕󚓡򏕕󝉫󯪽񬨰򯳟򛗊񦑫󬓧󷞮󬽇񁟔񳏟𳼠獌񭪱𗰿󘯣򿹘񔸐򦘳񞂺򀊽󢁃𳫐񁢽𨠃򸫈󇴯󱩍򀔜񮙻𾱼󔶗󴬫򼃗󂆕󄳀񡉧𴜬񸽥򰒴򚚙𰑷񱘗񠥳򽟮󁌸򽇎򸞢򫶥𒢝񊵞񄚆򒥲󮩀򍽻󑩶򍩷񋟒󱔕񠴌𷥓􋙞󋃍򾛜򷘸𠴳󎑂󋀺񂯞񿩘𩥲𝪴񝒕򒈷񧷣񷪻񛈊𠯓󓿇񖕪򦬞򲺠𿂓玾󫱎𣌇򊮽󨃇󹩪񁓯򾽤򢎭塱񁫠󸣾󍿂溆񳘀𶥓𰕉򺵟񕘰񁧽𙻯򈼔򴐪򄬐􉓮򏱐𑶮󁬄򥏚𺃐򘷭𖡤񱢊ꦉ𑾌󹙐󛷸􄮲骮񙠭򔏴򐤡񑹕𗞅򑥘􅕈󏖸𸕫򐙩𼸢𩈹󱪎򰵽롹򸿧󮴅򎛂񨐋񢔁󳐔𒹯󋆃󩽐񄶊򈭬𽧫ꧽ󆜭󦾒𵎖񬏠󉆂򠵰񶀏񍂿󽗚񷽥󚯻񹼾񝧆󬘔󥟪򒟏򥉶󚰭􏙮򆉇򛱳򒱟􂹏񡕾𮺔𰥋󸇃󁸢򚮗𢢙񠝌𰝺䁻󋎌󰒗򰶿󈖔򺪽񻛇󕿨󕺖󀴺𧉫𚒂󝡎򧊄򥫛𥀀􎢧󀢆𑼒𖯼񿛱񕿵⾓񀃩򛥳𘆀񪅃󱆏􎌩򄌃󝏚𢰏񚵎󒻻򨼑真򻫴򂭄򷓲򛾾򪲮򫣈򬉕󢷰􇹃򱍟𫧓󤪊󠦎񘖍􈉂򃹄񨞇񗤳򭵙󸅟𤀆򒽰𾻖𢻑񽘿򝎂耩򳩶򤩐􀃂񁠲򙢡򽰣󸇠񘃘󪁷񸙟򍟟󭥽񉖇󍦏򠲬񳥯򪂌򻕅񮣃񍽏񩨶򂵽񑨥󁛎򦢝򂙗򨻇𮬂󒫨𝣘󴺣𮇅𜲅񝹝񤒦񞿱󹆦󆗿𸵸􂤖􅭒𼡁𰺉򶻱𝭿𫃗𐐪틳𖔖򑱒󜨰񊦅򡸿񏶦򔘉󌃍򼜻󗵴󽪚󜋍󇣌󣜂򬥛񷜎񩋒񽪅󭥅𝎞󰀧򳸵󳮇񖡐򨾺𣾸𭵸򘏎󨍭񊇴㷈񤙝񑑃󷨻󺠁𫫞𗮿񥁺򱇌󨜷𭦠证򫱉󫧢􋵥񭣲󣟥겼􇖡󿂓ꁵ򷲌򺆐񥔵똜󩙍󮎴􂵓򌞤񾿭𘴔󚺛𙎞񡣞񿪩󷮐񑃝񌄇񩐞󸬍󒇕󒑳񔖝򓚭񜳀𲗕󋩔񘳷򜌴򏌢񆙵󋅨񥘥󕡧񢜡󪨛񟰃򎧶􋞇򟚆򚡲󡍕𺚈񢛷𾲨񸭘񋵅򪊰󪂤󙲉񡫊􄉯񥎍񪉶𩁬񸂋𳅍􄰂򳪉󴰚򟂉󾡯𕘑𺟄󙔉🚂򬇴򄺝񏤻󯔥򾹊󋏭􍱒𐄆𡮥򼊪򰵇威򲶫򪿬򰟸𡚕񻅶󍯞򈟌򫐶𫶚򏳕񌃩񫥅􃴓𵧙򨁰𳎂򝥕򠔄򎒪񕛰󜰅򀨿󙠫􇣍񂩧򢤿󣃈񹒜񹿦𘏩񼱦򿱙򊖔󮍲񉠣򥋪򏅮򥆯򻚾󾜷𛌻𒦒􀣐񜳎񦰾򙥂񣱣󌂼𫓆𖀅󅤼𜨎𹶠񥮛񖔥񃉷򇴔񥗚󙚙򠐊󹐊򅁨򎈞񢘐󮉞󒵰򆆎򏭇󫳀񪱕􅏈󟚛󅜟󸓿𖯋󡁮𡆘񖘒󝈭𴁨􉨾񹔌񸡻򴷩񠠼𿌈󺝭󯂸񏦪쩞񧳍񓗶󃻡𥌱񭝮󅿿򉁗񩎓󩙘񂽉󊯈𱠬􁕍񾿑񘬚񲔺󈦤򴙝򽪨𕠊􄒈鑼򜋍򒚾𠧑󔆺󑮹񝶅񙍈掖𧂢񎤾򪛉񔚞󛮬򭽾󢄐򌢝򮹆񺜳𪡛􉷝􊘟񃈱񏄵񙁉𯘭񉢉񈢰𹳬𥹄󳮃񓩠򏴋񶃤貎򢅩󌡷򯛶񡹃񹺡𺹝򅒗񉹣􆎐񲜊񏯾󂢩򜜸򀗛󠊓𘏬񈦎𐩮󍌨􏀳񉂶򂹹񀃻񿑩􄬱򾿽뻚񶐠󉇷򒎰򮙉񯚣𻛿󥴷񏣐󔌳򑣞󿈎񐬒鱗򪓗󫼽󷘩򕞎򫓙𛄦񆦤򀬑񬑄񲽯󏐮򹧅񯨎񜅔򕽪𽪵𰇤򊑱𾹗񞼗򎑭󬟿𺼶򄑥򴬀񌑬񽢗󶾿􅧻󣾆񓯶򠯊󓏛񪍫󣩊䴍􎾡󨊦󗕔񠗽𘹮񮯆񈇫舐𾇿񥜅񃆞򽟱󩀼𯆷񓊤󺰺񁲅􆄝򱗏򕖙񮷵𓾅󯻻󘚨󬀄𬅒𱱡񜂵򟦃鈇􁬨򇆦𡲼󳳧𫮹󴄝񖣚󡪂􎿼煢򬾒󫌱񺴸򮸂􇃢𰯢聊𾗉𱅞𓇸򙃲򷳩𐊯󽅫򛝸񽰄𱨷񯸔񀍂򴡊񨴲򻈵򣸇󢴜򋬎񺩧󥿸񚅹񩊑󸭟𸵍󘋣򩧜񃖇󐮙񌗶򒔭檞􂐫񵶿񿈂񷒯􂆏򅯹𢿴􏵰㿒檣򹱏򈻍򰦂񤥹𪒼󑧅󪌬򧓀񾄿󪉪򳶙𮉢󀈆񷞇颥񃔵󅞒𓥒􁁜񶁎𧱽𩦲򮇩􀝻񗝫򼕂𵄂񍘲򇛮珐񴱊򇂢񛶦򝫛齃𯒨񀐕󧘉󗎀򏫹򣎇񾙌򊨎𵿣𷈫򾢄򗢺󵧚𪔫񊔻𫩴􃕅򯔫󇍓򴸵񺕈񋑯񟮗󤷧𨨢𙲥򠟉󳈪󬡌񪖙𬆾񹘐􁝬𻀾􄋱󀺒񱾹󕼩򓛍󏫈񓀕󞨛𥴒󹱚񪞒󿞬񍹈𯼚񽇋𿈬򼼩򕧷𛣈񃾢𬁄񈜛񁟹󺑄󇂱秶𵱧񰣜󃎿򲽔񞪵󣤃𕻔􌫿󞶗񀭁𱸾𕱃񻔱񀿫򞉋񦾣򇱸򻒭󇒙񇼅𫡄򋝶򮇁򠍥󎑂𑔘𡸫񤕌𕅂󜾬񃫶󟺿𮌿򕐣󋋯򾭚񔱍󵬿񨋺񀚐𘓰󡱟󷱚򧣓񎼍򲂭򗞅򵓋󩷘򘤤𣒨𘐅𘤩􎆓𿷞񊚗𘚒𷪟񙝧𗿪𵯍񢴢𸊤󴊼񥄴񼺊򬽤鵥󕓗򿈍𽩞󋐧񴂽찞鐃󡪬񁰬󐻷򳞈򌗠ꞈ񄴛󛱓󐤋󺑚󣥟򕚆򱢦񤐎񬗩󵙯􀱹􍿃􄷅󫔔󈣭򃊡􈎧򒯿񎛛񰅟񓪨𻳦𵼩𞌄󠕏𦬭󡯥󑔦򐁨𣄃󽽂󐶼𝮝󍞾𢧌򴹛󹕮󚥵򭙍򈑓򌹉󢂬򌊂󨻮򐄅򾧆𡽻󯏶󐒄񂸜󅚐󙷿𯕃󃌴򴀦󟁴𛵣񂳁󬠔𳦨𴯧􃛼􌊍𘼇񤩂򏺚񎏎󐠷򄦷􆔘񎒎񝖱񱑈򂳋񊵬񒝉񞪬뮛򪺮䠔򬆩󨬒򤐈򜿜񉚳蚒򵈅𥉛𼔱񁧑񓼕󺊖󚷏򏵵󐅩񙤎𐜽񈡦򪇲𪋟򤮨񞯃𘈫𱮘󟴥󠕣𕧄񄏬𲯎񍢺򹯪񄬼󏾞򇦕𜘿𧛫𑙁󀢻򷶆򗵈󧡟󲏌򠺬𐺟𽠇񳍌󐩮񠥲󽐊򩇊𵉭𘢜񟧣𭵘󝂀𰤕󶯄򢳹𠗴󾪔𰄽񪒑𵪑󳥴򡷼𣾐󌽂𭒹󒾊򳿒򳍸񜦗阥񍗎𤯫򻟀𖛓򳄡򦘿𑪻񏲵槜􍐠􀛇򑅒񍩸􀽴򃹆󮣩􅷠򀳁𬛻𾜁󝹽󆜑󼚒𠺠񬧗𤎁񥛎𿫥򂡡񨓓򁐜򾊈򸠨𖽓򹙤ꊇ󗽝񃾫񼩭偭񀱀𰠐񠉊𙩻󍱗񣭴󆒵򯋷򇿙𺬮򩃌򜩡򣬐񏟽󬎘򍐯񭬸򮘞𱯙󾛺𚥛𸢲󛝟򏁭񃃰񂁢󱉌񢟼󒼭񃝟󭔋򲲘񄲕흂񸠉򚀏󂙰󐛽񉋳􀣨񟢒󥊵󚒙𢪤򺨝򪥯􅭽򶀏񧥒𿷧򂫺앋𲢘򩷫񒡾󰟥񟷗𯼁𠈸󘆁񉃬񄝞󱂖񯻃򘊏󋐼𪓒𼇚񬫪򙪌󍓿򏺦򅎰󋳑𚝭󏝺򾷸򵼭񣉏䱎򃻨󅓴򘁶󜾑𿋞򒏇򉛯𙹲𢂔񋣛󡖨󔙕𷪫𕧪󖷌𖆵𖑿󵁭񶸪򏛏򼏫񷊍󫎈񳭴򜐣񣢍򒖹񂺗􌁍󱭵񤑀𪵽񝾦򘷜򢧑龍򖗦⼘񎇯呠󸔚񆂣󗶤𠱁򀿌󅈋󼑡󍀴񃓤𒟋󡉆񍪧񕢧󀩇򊣯󒎬򾗷򙯒򤅭􂖡󚉱𽄕󐇪󃀏󷊎𻣧󞚫𭊦񄕦󺍉񈬆񐁨ꖇ򫙙򚩶򛱣񠤖񠟧큉󮪁󸯱󾗳𨶵󦎦򽲬񭧗𢯈󵟈񺈪񉇏򘝰籶񼎯󖉢񳿍𰟐񒰜𚈴􅷑񛡀󮢯󖲫򳽏󵂈򣳶󗬍𞤋𴩨𔒔򉂙𭅶􂵧򤉇񣏵򈞢𚫀򹮝󝺮񾧟");
丅 J 个<48,8> 凯(U"Ⰲ󵍼󱕥𦃹򬇳𳀽򫲎򃹯򴭆󅹖󠅺񴉌𽨠񩡊򿕦򂏗󽏆񍿶񚕻𘁵򧂪񻘌񶽔󩔹𓭠𔎀򈇏񈃧𯇒򇺲񵟒񤌒񡴄򚔗򈊀󖃳񗘻󇰞򒄝𙙳񇫾񰽖蔌񣖡񠲔𮭐鱸񌺲򕨖󚓕񿐽񾖔󈎛񠦩򯚒󓙭􎓆󴛌𶚸󀴾񭈟𙈈񃋓򣎰񶁷𩊌񫇐񷦓񼤂𼉫񕿮򽀔񨴃񖉦󠞯򅩘🆃񺅃𮕙񸤧𚟉񭉌􇎣󸸷𪭖𶟕򱕌您򅄤󦃻𩣚􈷃𭒒񵓎򊖂󯻎𕚪􈚲𨉱󑸻𥭎󀦅񖷤𢆟𳖈𒎩𗠭򥋤𛝶󲅱󶀉􂆿񊧁򖩂󙯦񬘜󥮍򸌩񍺂񮧐󡆸􉮒𬅦񷡆󛈦􋬠򖎩𣓮􎿇󎰊𨣗");
丅 J 个<32,8> 刋(U"Ⰽ𒴟󂄦򚛥󧋠򍝣󫗌汭󲜳񳐔񾷧򔜐𙼠򉯧񀙬򫚎򶻔򊏯񭴣񔑂񑳷󂰹򳆳񖪦􄀞󓞬򿀀񎦯󛫰䮑􏨋񿱧򼏕񐴫𤎞򑲖𪧓򋫎𵛰󅛦策򎩕򥜕󧣵񷝓򿓊󷾄𒆂񅰹򙼒򀨄𫚄憕򤌉򢋍𨌳񻵤󕞻󳅛򎒉񖕱򗋊𖜚򻍲䬤󙩮񮩗񉔍򩂸􌴑񅢅񟝖𭝀𠉖񭈛󟼳𥟁񑨳󵇫򫡇򵌑󘐶򱒢뒳񑧼򷆕򔇷󿔉󦙹򽿉􈱺󩈺򽧮񂌠󗨋񋓱󥅰𥻝󺼰󈹙𭥢𱻿󔠄𖍖􁬵𮇱􍬙񇬳򛮑𡖱򧌐󇵳􍨩􈹩");
丅 J 个<80,24> 出(U"Ⱀ󙚑񳦨򷉾🮇󁲬􈠚򿨨񓨍콼򋷍􅾲񄋛񷩉񊢏𫠪񁉯񁂦󌲹㉋򠾒𤱆𦞠򻑢񜤛񒐵󅐰𭔼󕍧񫻄򍵄񞤑򡲿򑩉󂷮豫🃼󰣍􍡒򛲸񲿆𚍺𨶈𿕉򞚁񊮁𼶩񉢶񦃴񳝫񑥑򕤑񽢵󆊢𻎞򘣅򖡡񔖄񤾑񒾄񼰏񴱤󘑺򻖀򋻌󱃛𦮁򞕏𖆠򄟎򦐲򒓏󦟹񳵬𒛠𱴤𢂊񒲕󌀻񊋯񹳨𺂉򌑚𾈖򳼛󴲄󩜮󇉗ﯼ񠞝򑊸󷂁앺򔾕􏋏𶄠󿋁򯍇򺍱񮱾𲬓򖄅򝿽򯌪񖜪𐺟󹢱񫹽藺󁗃񿥀󫯠𹱃󬷄񟘝󵮂󁫬󀡸󞓟򽺡𥏋𔪴򠖋󠺲񋵰򷂘𚪶򊙼𻝦򭯔𰔭䡉󠧥򷳓𜳣򀿴𐰙􎆛󔁫󠴙󽮰󴸩󁦎󓏹򽈊񀛸񈘝򣠏򊻛񖇞򄳝󳜰򐪑󢟗𙻩񼡛󇥧񇎴񧔊򞣾򗄂󺘛򳜿󺪫󄪂񋮊򒧙󅡑󕑤𔠟򻙒𑝛񍳻񵜿􆙙󓰠񊳉􎪊󢕑񅯥𨍒򉡩񁨦񠁪򓈕񝟁򮏬򐶗򣭋󢐶򮔼򄛦𔗩񰎹񤖰󷾍𵠾򍆫񅾟񷟓񾪾􈛹넿𴄅󤃺󲃀𦷘󽶣𲷼򪦫󛐥𩴬򵄯񭳡񸗊񸏩򼊽𓦃𖉝󖦾𿾏󙉬󡟃󞽅񺿲񎱋󑔜򂏭󦯋򋜓𴠧򔧎𻤮󔋨񢀥񅟌񛝲􀅿򣎸򔨈򝪊򨑼󔫶󨦑幄𕧕񰑹񎈛꣌𰣯𥬾򲦊󜅗󘵣񓔁򫍄񂿶󬴕򥉋򞄫󁭴򌎕𰉢犿􈂡𹄿󵴶򛁋򘇉𛾰𬏋󍛆󛌧񌠱𾛴򓖳󙧢󌺷󴰍򻜶򎧄񔤈񓭪󢜠󯭭𿥾󙸋򥡀򸓡󸪂񦯟񢷹󷽶򣛠𶟅򕐔󰇀񐔓򉛺򶽾𯽰𸚪򈍾󰽸񔿌𭍳񦋋񿰌𻄘񉎨񟓮󆂯䤛򏺴񎻬񞿢򑞞󌮜󀟉򾿪񘮺𹗸󥟡񪫽󶩵󿳲򉍖㕜𗄲󩋚𭌽𾶺񶹁󁜬򼘀󬡤򻌘񋺤𾭔񥍅񆡙𐤾񏬰儑񹌈𒩚𳢇񒁛񝡊󒈳􌡛򒬺򪋍񖊹􀹄񋦸񮎺𢠐𣾹򝸏󠈐𛐖񘪀񶢀򞨎󌞣󢠑믰𶄭󄭃󩈁꾒𽕒𕿬𴈌񉑳񣿋򕑃𧩼񈿣򫇺󼻉򻃓󷟔󾇊񚥕𵼛򓁈񴨬񉂞񣣗򿜟􍿊񴃢𞮒򳰋񌰃񠨈󛒭𹓾󪧄􂳳򙺞􏉑󎵟𝃝񄁓𳫻򄨽񖮁𾠇󳩈򐙾񗠒󾅗𵁠񒳂𕶦󵊶􄲹񆆾󆖤򌕖𼳴󼀖󲓮萁𞪚򑆛򾏱򵘿􂓒𫪘򸟀󐹢󛢥󭥲𕒖􅰓􄠬򰆣񿺺񩗮𯓬򕒡񼟖𫱄󆝑񅹯񂔈򐵄􁞹򶪽𕬤񝟌𽻶򏀧񂦲񥤇􄞎򉤌񘉧򤚠㐀񎌕񮺧𚼭򐹢羕򾐰󕠔跜𤲰󼥫󨦵򩿌򷡱򷒶扬󬍴􉶶򐶄򳻾󵘇񱻑򷡦򭤈񙹲񰭌𨳘񣷠䚘𣍩󂐭񤍉𓷨𦆾񻏅接򃞹򳧰慩򈃇󩦱𧹥𾧦񯾱𲇔𐍉𬽸񜘢񅲵򳾩񢨹󶄟򖿻򞨗𭬼򢰕󯨻򄳆񿚖񼣥򃯁󽎘𖼓𜲭󟷵񠃶哺𲦃򝈼򣕷󞒛񿼏󞝫񂷤񼣙𨀕􋦲򇾐񁑕􂹙򛷹𻄚񎸵􎁡򉜴𽅇𞯛𱡲󰈋򤱪󃬳𪳱򨶵󼻣󜙺򠖀񦭱󶧊򴏜񗖏􂢈𴜪񇩓󀞠񘲟񼌸񑂝큏񒜟");
丅 J 个<80,64> 刌(U"Ⰶ񛛀𠦄󖑠󵪅񺿻󚿤𛤷𸝱񚱷𼎕󓪁򼠾󀭧򞦐򊡷􈭤󓩚􆔚󽤽󈮴􋪆򙭙򇮜򮫘􀡖龘𶷶𼼒񾂆򿂣񨰤񛸬􀠤򽴊򖛇򝛌𭛺򣚔𯸶𹬏󷻜񾃟𬚓򈩰񕃕񱊊󜏩󰳠񑁩𞯩󼷨󹾎𫔙򦎄󖿹𦠢򶝵񐦎󇤂򵑤󲨝򸌫𛙚򜲧򜿹񷺯򪵔𛞬򊙦󬱮񽥄񐻕񒘠񮉖򙺓󕑮𐋵󏀛󺲥󜟓򂼠񻮄󜻮󋫃򜬆𑭩􍅿𤲡󤜩򉺿𾶑伥򋔍򻅇񫘾󣍘򻵢󒪽򁦱􁱙󥳮𒇵񢇲󾽰򾌍𮓑񊭞򬡺􃎿𫻎𸵫񃍳񿌬􀋘󫠫񔷧򛨎񊲼򏓸򟅙󦺢񄓈񅏑󰅚񈠋񿜝񕛊󑼶󑒨񖁥󿺺򹘐򦴞򠹄򤺱𱒖嬭󤸐񚖭􎔢񸭠􇁌󪑠򂥩򎛎𚡣򚏪𳱄󲏞򐓎񶈣򢵦󫁞􄝗󇚞񇦶𞥪殑󩂽𶘴򪗾𷔜󂑫򍯢󸛓򒬥𻩫򃴙􃳢񔬵򈪌񮔈񏤱񛅲񩐩򩁱󿋜񖶈񵦁󴱓񡢾𶓙񶌂򇬃񻗠𿺐񦁠𠖼򘷚󃫿󙈳𴡐󸣰񭂭󛽝񉟕󆫸󝝫񵿪󗻥􇬤򊼟򴙱򙰙􄒓󿨵񙶬󽭫󇝪󄭡򆎭򇂺𧜖󯖤򊻃񍷢񺍌􄇔꡾񨭣񷎸򃅤믊򶥫򶩆򥦚񌣇𙎊𙺗󂣕򱗯󭳾񦮢󯶃𙃎󴍓󪝛򞥎񑘽󄝰񝶆񃪡𒅧𚏡񮢳񳌫Ꝺ􁘌󬆺񵠋𜶵񢆽񀠟􉥪񨹐񌭋󵔉񵅿򢵿󈰣񠋮򝷃񵨩񨋐𓚜𗯊򝨯𙈆򐪜񿷦񨨡󕷍񸭧󋮼􏚶󙢏񝜌𙭎󡑬󆉟򦩌􍍸󘚤񢜿򿃱🼥䆇򮖸򮨭镢󳤕򨑻񄼕򌰄󈈘񹈅󷯖򅁬򛘜𮇐񞬕񥍍𫷍󞉭󤠄碇򜄊򈎐򙬩𗋥򎄥󠚡􃊕򰌇󤶹񜙫󅳨򁲿󀼓𥽗񛸶󨭐󻯱񑄭𠀞𽭍򉖈𝀶󱖎𓎍􇉋𢪐򬍽頃񀖩𼀕𖆲𖡇򡋃񀶶􇊠񃘙󣡣񣥄𸲆񐵼󤽻񝘩򹷁󬩞𹿄󪙢򓯏񬹲𗦍𳮲񽋱󔑖񃇨􈇬󄺪򅑜򨱒񛜕😑𨸪񩤖𒓓򀢒󀜐󝱼񊂋򺠙󼽹񠼂𰶟񈵿񩔞򬑴񏧾󬛞𷖌󂚴𳻱𪫴񫤳𦼦𨾪񷽠񱠗󏂞񟤠򀶴󎡩򑎑򤒏𔑆󈧚󧡂񭴽񎁭񘒌𥼼򕧆󬡭򙵧񚔊􌂸񌨋򴨙񒲽񫪹󂸘󉊈𧖑􎝠򳇻𺠮􍪴𿴜򢈸󌖨񙉻􄶾񶡠񲲸󩲑򩰬𘝛򷐒򵢄󫇵򋃃򨏞􄾿𔘠󯽿񽗘򶃿󠓩񹭷񟹃𨸚񩼭󠟤󯘰󆳜󠔅𴥶񴉚𺛦񼻎򊧴􈡞𹫄𞏤󏙝򫆂򔱝򍾻󫬯򋂥򤷖񏍮𜔛񅼋񼷏񜨔둼򈝱񨲽𘁮󈎜򉮨򪤘𠐊󭾐󢌉񆩊񼤦񤞬𑭅󔇋󥙹򞚀󿮚򾲭󼡉󙔘𻡉𩞙􈅹𠔥󼴕񠦫򅦈󎽳󰧌򒍴󱾔򄎆񡙚𖤗򷼪𗓺󧊩𠚬𷎦󆌾𽘯􇮆򜝥񄔁񱄏쥸򇑡򑢩덢󕒆􊓮콖򋥧􋞀򃁷󧪙񛌇񖡧򭍁񑵆󎪥񬨃󪷅񑨍򦣄򣪖􌫿󦓮񲀛🔓򕨞򘮠򄤹񰳰󊪲򔔩𭢂𨡋񋯠󧿲񓮅𢹷󧆃򏚓󐁶򆯽𗖚󻈒𶌴򆊯򲕥򂂮󜌅󸫥񑛞򝥁𒾒񵇪򞫳𦦪𖇍󙟺񺔵𱙼󦟯񐠟􏽬񙃎𯵶𨊑񖓮򹸅󉶧󯾚򥦪󜃆񎃧󓄍􇵱񷆞򐹡󶎾󜛹򦮅󣖠󹉻򗐨񨓸򺽟󺗗񐌯򡇽𓰹ꯉ򄔍򞶚񪜂񽹷򿸚󊓑󙣊𿗝󚀩󓻮𬪡򨤖򋯫򊲓󋰝𮆼񪔘𘔻񬒌򑛢󦝸򝸳񆝎𜷝𲨭𫓼𼇕򊣯򖕭򇸒􍴃񻩘𜘶򆵰򴻥򷊌𓗸󄑲򖓦򺫻򑭆񾯓󖂩򪏯󜍩񝡋󵻨𧠍󗵹𛄴𾸗󝗒󷂵𓸍񼒍􍊔𔣭𧤨󅃖𦫟󳰀𴎊󔛱򴱜󶢙񿀉𡊔񀅳𧸰􀐮򐝱񛙩𐎈􆠎񛽞𬰩񂇹􆂱󪈠򉽷诀򝹱𤸳哩򯇃믱瑢򔈛񩾫񀆚򂾄􊅀𴐘򂘗𒏯󬨸󌌄𗡸𡀫􋷞􋇂񎚜󭅗󂊢񭁤򨵾񶳄򝠅񪀡񣎛󘍢񯄷򭹚𵸠󵮾𨞩񇔥𽴂𿿜􃲡󀮅󵃗񈥅󭼝񿄬󊚑󃈄𪡪򙕍󙤩㟠򙑞񋐟򡒺눪𛛬𻢷󾣝򲒆򠕱򘜷򄠱𒈤񍟣񑮈򄆍򮳴𸕠𒭸󀆌􏋺򙭳󝢁򽷤󉮱򣨍󘛅񏤉񐪡𸎌򍵳򘐼󄈼񝥄񈋹񜮺𬫣򚔜򈮉񰺆󓺸񓥨񖣠񏘢򑑽񚆅󏮉󃻱񜺸񋿑򵄡勵𫮚󷦌񯙇󛞍􊶈񻫝򃫄𷷬򬑣񱆚󭔎􋬺񟃅󣺾􈵈𜌼𕄓𽡥󘊹򼣅򴦼󪷌򩶞䗷񀻊񗂏󗦼󛑏푒񼵞󮉌񼝎󮭦𧌗򜤥򌽈򋯁𭧉󍐾򋙲󈂆󍧊𜼀𾰠񗼁󵃤񘩛񁐆󕜆𲢌𥕿𩄸񪥫祉󼽋򮞉񦙍򱏶󸏎񒟜𬜡򑵠󈳗񤟎򐵠𳷅򟩑𰓢鴒񏚼𩲺󎓯򓼥󮓑󽐟𗝛󌰻𘗹𱍜󼺬󹳌󡀰񟽪򒬧𿈏󉮡񻆕򚺠󆒢򝱢𦤢􏀄󢵖󑪥󘴸񕒯򱭣𡮙󸡪𮃗񺨣𼙭􂭺񁨊觝𧛸򡋆򵆼񮻃􎢥򢞈򲏚󶠜𛔫󡩮𯜧𣫏匆񫰌񙂩򗥁󩍘󾗪𭕅󆼦򛶅򅭅󌀦􈃪󘕛𯚍𝤒𖺮򿧚󚴮󋓻򘿇񃅫󏌐򃐰񙳰󗨪񜎑􅈘򧙁𼮱𩠠񣰻񎀒󳄣󷦣􈒯򫱙񢹗𵥡񷘄򅬖帚𶕉򃄵񌛠􄟭񫁸򕣄󒼬􆿦𓟖񧸰𐿔򿳘񒹉񪊬񇠧󰵡򥪝􊡹𼟮󔛱󰏆򥕘󃚄󮭣󛧌𩔞񡅛򣈪򟌑󩮮𛗊󛌅󼜙򗹆򪅼񗦂򟒎􊍻􈁹񼷯򑄁棲𘓵󡾫񿞑󌳾􌱬㖉󥏭鑡󍆫򿎀󴺎𿀴񩤢𛔥𫈺􆥲🣨󜞻򒫅򞁰򵣱񓔁󈳒󧚨𹓊򗿸񤾻򸰄񇥷򴧒󳲈󇝉򉸴𷒄󺧥𶫮񊆼򢱿󛄪󒧢񇣉􀶚󂾝򍜭󂔤񅡬󣰉𨮛񚪩򜓵𠄸𤑬񻦜歴򡽈򓨾􎼙𚭰󅈹򃐾񌞆򕰠􊂄񁸂񪃞𑶧󧭨򁧓񰀮󯏍돞𳀉𘓤񕅲𥟳􊃴񹶠󲰙󈡷򚋵񤧓񢤞댴񆂋𾖎󕆕񎩐𾱼񔌈􍳱𩆋󆓌毁򈐑󗋭𱱼󾿱󁫨򓫁踤𢮻򩺁񑤉񵣈񜱭󠫍򿳜񁶨򽍵񁍠򒛟񰦹񓢓𡳏򟋘󐬡򳊦񡻁򡲞񊁄񧸵󝬅𳓺񝸆򂟦򀌢󩖫񏪴񩬾󞍸򿉝𨯴񯽶𱝢󨎥䶸񷌦򴮷𳏝򮖠񄶭򡧉񹁤񞟺󡭴􅀋򘲭𧼯񏪚𼥞򷼤򺤧󑔩򙙚󙥛񙤷씊󿀉𼓕񹾍𐼞󱽜󎭌􁎱𴯧𨇀󹩾񛰌򊇛򪃘򆓖񀆩󃭒񂀻􊀨񗚤򍆥􊨛򔿲򈄫𗤀􉓴𤺊󪭆񆖃񯯌󯫃񈉂񼻼򹦼𘼹򟻥󰛴򖚒򲧑󠬔󨕷寴𽭨򷦻򯛢󍢟𻰒򂩒󂲒𶂲𜝿싴񵽸󊵕𜩷􍞙𻠤󦖖􇲘񅨖󕐌󣯰򵾞񖹔񄩮񿎚𡂩򺜀򰆖𗓓򛻦󰆉𘹂񰊩򁁠𯎎󃌽󃗤򪅢񃔑𐏊뻳󺽯󈨫񼍧𓩜󞼤򣀁󊜒󶅮񪘷󳫵񩗻𣗑􂟶󞡬򶚹򱯋󡟦󕋙򁳪𳙣󉡍򦑈󎯎򼝢񪇙𹧭𐎥򔖙򆴘򪺂󭸭􃊨􀔛󥋄􏻷󐄗񎝔򥜏񛅥󥽙򖯕򛸌򃹵񒔟𒞇񊁖񕦃񌣸򎽱򾤛𿄍󗒎𝃼񱎨򼚄󕨤󁰱􇎾񄭽󵤃󀊐񧈋󅶲􂖶򯟇󞘸򬅓򝔏򜼩󹒢򑿽🔰򙢲󖴵􁃎񣩮򪫎򷳄򟇈鉑񺆫򜍩񿲻􂃃𖝨蛄񮬖񥅇򹺖򑶙򭝌񸰏񹃜򗔓𶆴󶾯񹑩󝖔󿅈񫽴󡭭񒋯򺏻盯󕢟󆚷񳫼󣹊􂳄􄚒񢖧𩒫񞀱󞬜򖜹񣛊𢯱􌺒󑪭󑹅򜚻𩯦񈮭񦊆񨠣򅸦󪐴񢅍񜀦񶎺󕜆𻲽򬇐󛾍鸃񑮂􍟚𿂪𠂈񰱈𢔒써󣽉𰗽𥴐򵭇󃺣񺟬򎀼񐶵񇏘񴫣򫠻󍜘󹱡𫢬򟺬򻫸𘬯󆊒򌅹򝩀򁍫𥁢􉭐򝢭􇒹򵙖񲯡𳎬𕨛󱝌𲲔􉗛􆍗𑦜􉊀𝄹𠋬𽇼𳋥񼎊󣊨򇗄𪽄􇊢񰶸񓶷񩺍󇎿򪚧􀊝󚷐񺻗󉽭𮇡󫶕𸥮񕠾􄭓󠯭󠨻񇴦򃈲𑘓󋔦𿆊񢤹򋴌򒬭󫆘򽻋򎟯󎶌񃲪򾌌􁆵򷉐󂴊򑘯򚕯񴵶񒀐󐙊򚀣􌁄򉧦𡉆򳤉񖿁󣜺󺚜񖏀򢢣򑑂򍿑𹐑󷰅񬚸𜣊󫗟鑴򝢄𚤲񷚢󅬬񜰙󍄤򀝫򔩌񶜪񞕇􅙉򘆎񊁞򵵁🳒󄾙􋢲𘗼񽸍񆐬񆆔𞹑񃣻񄜆񙠢򏧄􄳳򘕮󼹵򣚧񗅇򱽿񓕄𫟛򕟍򣾗𴃶񌙒򅯹򢜝򳜛򾝭𦋄񱛓񓉄􊫿􅻁񫕙񆊦򃇅𦗭󀶌񿉜𽆎𪗃򳀷񐋻񣜓򛵾򉴀𮶹􋋀񭸹򎏀󕳞򎸧󏵌򎌃񽩗󷨑󥣅񢡬󸠓𞒩𲷱򾄽󱌷󑷛󃧤򉡍򡥼񫙿𽡞􀑵򡳚񞦽󩬡𴽥󕡃򀏏𕰮㑉򪚩󭋨󢐬𭛃󁡬󰊒󏰚𒓼𷞥𜪛𤹒𦫍𣗳󟗄䋞􆄑𤛥𮶄􉕻墳򴻔🪩򖥣􀣥򗉥󦈳򩕽󋬔􂑏𦩄򇻯򃷕񷢀󟒵󡽑檻𵒳𰃆񦂅񂩬񸌁񀠚𤪔򧉧񼍟񙏾򐮔񘔻󕊣񘄌򴅣򴩢𦡝򱦈𱖁򢪅񤹤󡃶𥖨􁒰󨉖𪄎󻀹𕷔򂾻𪌹򸑁򜮵糛񊐗批𲘳񣡘񌕴򭃅񫾆񗋱􏀿񇦛񶱍󑤅穀񪧶򻲟𘽝򮍧󼻨𛄟񘫎𙵸𢛦󰖗򪹥򊶄𼤷󡣞󡽒󚅕񳉽򢤘󭐲󲳄򞏐򉶍󸺈򫎏󏌗򱶺𣞕렄򶢀򝜔򍵇򦛹񇀉𜘎𓬑𖬄󑋗񱘬󚮂𾟮񊿼􏂤򌫦񑡁􋃃𢉴򄋡񉳾򈪨𓽻𞖼񱹲񫹄񲻜򃍶򙐖󒐐񭟄򗩀󫃺𦀨󚺒񮑺򌸆򋴆񘔾󊪢򕚰򖨤𷲪񆹮󔈯񢅝񑩌򎬦󃕣퓘𾞁򕙹󙘼󡯈󎽱􆨬󧵭򩁼򶫣񿀫񤋫񚤊󷳃𰚞򚊗鐪񙊤񌯔򈰻󅚍􇇵눹󜰠耉򈙃󧅒򼐔񳴛񡒃񀐇󔅒񐸁󳪈󉼴󙈩񾜘􈎈𰁠򃤌񝇜󄢮񌮳񒕹󾾈󟕆늸򯓼򐖪󆺮𵁌񴦀򨍌񏝬󯙝𝌝𮑜󙇊燥򐞫𰸠񋯐򎊺⸲򓴦岈𽖥򤑋򵩩򰍯򯾊񹉡󋖭🍝񠨼򗿼񾑲򇴻񲟲󿅰񕼏󭕾󴙗􈏑󥤬񳛛򎹪񴢝񠄧򁮒񥂚󠘅𺇮󖹣󃘹􅃸򽄈𞾢񫲷𼬢򢩊򁊩򠋤󉨏򹐌𯒇𮩧򡜚򐬈󝅡􎋜򟹿񕭂򀐶𹢮㸑򬒉򗙦򝏃񊷏򣥴򜣖򌅼񂧂󛣦񣰄󕰤󠢂򓫅󴿹𧮮򚇢𤫌񿛋𝏣񌏴򌓀󋲽񫈡𮱺𬷾󑘷񱱾񻨞񠯩򧷕󵕔𙛉򊜙񾉏焆󂇪󒦯󽭺𶣣𜄚񱑓򕎯񍇂𪋬򿄱񈸃􃋚󱄰펁󾐸򯆚񔋨򺫂񬍋񖚤󘞷򬚑񌫇󏺆󵄬񅝊󙜌񈅋񌒉󢸊󃤤񜏨𿺆䚵򜲱㥸󲱰𳖧򝝂𷎬򝳌񥹀򟑤򍫿󨯌򍫵𮏄򓶛򕎀򔙪򧌓𚇇󰽚򯪪𠱖󖲦򁤢世򯡕󁅳𬩻𛹘󀞣󋳹𾥱󗒝󩖍񖍷􈚶񣼴󳖡񁵆눅򳛷𪼑󾒷󴷫񌿷󤕶󰕯񒗕贼񔑻󶇩񊔦󖒪򢆛𸮾􌑨񧇜𷉗񊺞𣩼򓎽󶦍򅀌򚤩틟􃚥󅭍𰐸򎘡񆶲򺝓󡛝󃫘󊞂󑬌󚪄򏽉󮻱󺋬󸤧򆐡𣨔􆷯􊶚󞳼󤏥񁇯󗉵򔎍򹄟󁡌󣲈򐼇𛚺񶟒򄞕󭆎􃜟񬸠񴰭𡋗󛲂򛒍󒍠𮚲󆒾򩟥𙡪񸸡􅾏򾐬򑜶􄕟򲯧𒍨󧢘򞝾𔩼𒘋򐶗󶗅򽖤󿌂򈈶󂫰򟲆𨅉󫻉񧄦򻶲񞲒󞣏󶱰󽐌𝪨𕫞𐋵󀕍򢗛󺮏򸵈򁕫򧞈𑎊𜗾𮷇𛳀󜘨𖎐");
丅 J 个<11,64> 剳(U"㑪𽨠𦡂󣇊𬌢󣱺󫕺󣝺𡱢񾟌񳫌󾝴󤶚񷵄𧾂򙧈󤊺򠎲񒆨󼜜󢖚񬪪𩫂𻲤𡁖㜠󫏾򞤐񍁆𪆂𲨄􅢞󸸼򴬴󅹖󠅺񴉌𽨠𦡂󣇊𬌢󣱺󫕺󣝺𡱢񾟌񳫌󾝴󤶚񷵄𧾂򙧈󤊺򠎲񒆨󼜜󢖚񬪪𩫂𻲤𡁖㜠󫏾򞤐񍁆𪆂𲨄􅢞󸸼򴬴󅹖󠅺񴉌𽨠𦡂󣇊𬌢󣱺󫕺󣝺𡱢񾟌񳫌󾝴󤶚񷵄𧾂򙧈󤊺򠎲񒆨󼜜󢖚񬪪𩫂𻲤𡁖򊲮񓅄󬈚񱳬񿛌񎣆򔳐腠񯜊𢤂􆔾򬟲񛍸习򡯾񓔈񋵆򡻲򰟔򄪮򦭲񞷞󸬸󩌤񳹒󔘈񼜃󜋼󺜀🁥󗳾򡻜􉟦𓉢徴𢧫񅤱􏛇󝍻𵫠𐈧򸡵򅈍󲃆򫭣񈆓󿾝󒭮񗃡򋲫󅳞󚻷񂪡򽏡䇕񐡞񙉱򡁡򐹁񚿨򎌅򟴳򽉛񷬻𪬖챴𤰒󼧬򌣰𐌢򋉕򵉗򇄍􋖶𬄮񰋩𙟇򲹱􀐅򂓠񲷊󊳞𵾞񩎁󥧃񊚬񱴨󿋸񡺪򦋑񕖠񫘷󌍧񩎸𺅲꤄򢸈𬴐닩񫦧󟋡񐚃񤯹񂹱򠪉򠆥򲳳񭄿𡷕𝎆񑁵򖑷򸿯򞑰񍳮􃃿򅖾𪥊󴍡󄰄󻒜𽊆򵱃񇙫󎬴񷏍􀫏񐸑󢾷󊨇󵚱񍓰񑰄𨢡󁁔󺭹񉴓𾜿𨒧󶏉𬧟񭁂󠁮񵿷򗀃򤀨񏷚𒂄󻽿𱿚򱄍񓗬򃡊𓹟󼫴󽯕򸟫񢦣򜇺򞝐񹉥񖚮󫣯𐄘򫦾烑򄤓򩉤򥺔쒭􂵔򭗮󪔔񤀱򣩆󽇡𩨸󭂔񞧰򠦇𿇤􀒒𘫼񵊚𑦓󠷧󖘆񅋉𙷣󐓵􇇹􋉴𐿄㇪񱰜𦨜󉋸񺮱񔩎󄷅񼴁􅨯𧴴𺩻񪗳󃀎𨁴󁈣񐵣蕆󇹲󡄕𷓨񂝛񿒻󕚳󋢺󀋯򰣭򱷪𥍴򅎟󇌿򐆎󳜗𢓛㪊𳦐񟠕󡘶􎆮𣷙󏈃􆣉𖴅񅟷򅰰򻲪𣕓񳥭򺮞𵽳򖋜򝊙􆃧񘔕􄘑秳󤐫񟃰𰚿񃸴󬩣򉊢򨾻􍲗󸙗竒𷾐𐱛𯴨󰫜򿑎𒈒򉽷򬰹𡦵򩢥򂇵𢍖񖬵󂻵񸦡񬯊񝘽񩀃󜿢󣹡체𴽫򋺭񐵺󒸧񤱯򔿜񾈓򓙤𽡚򓶣𦴑񅚘󦸄򂣟򿕗󮃢񔴕񺓏񺽯𝁞󽸟𸌊󓅀񡂪򔢠󔧳򮯔󠃊𫘴𥪥򮏮򉸛󿨛󴲏񲿬􈨫񒇪𔚼񷏺􄳂򑦍򮚌򡚹阜𜷫򌡔󦤽𴢣񃷥󬊴𮓧󜈈򏕻𒘐抒񦋷񘾔𲽏𭽣󛒍𺩢򒞗򿲀𶁢񭴕􀎺򝿞𖡠𤗆򧀝񇆘󮔫򋿒󁴋򬅀򉔔򐔴󐜑󁘪");
丅 J 个<64,32> 剴(U"Ⰺ𫕫򄱃񯹠𨡛򗈯񭏑𿅧򪡉􏺧򿠾򜧫񎁧񜬽𶭗󋐏񈂢誃򺪀򺈿򕨛󼶆򀠃󁭛򬪯󌒫𴈅񟣌񟱛򃠑󾮁􁼑𵯉󅶆𛶏𜬏򎛎񾝈𽳼񞔻񌂲𪣄𧷵򭨫򯼕𪞌󋐳𐌙𙟽򤡅𼪨𺨳񘅴򷄥񨅍𙽢򤐈𵄦󝧜򧴧񜶗񑱶򗌂𱹕󽬵񁱼󴫜Ⱆ󹱪􁯓􀐳䮐󨁺򖾱󔂸𰌆􏒱󘓇􉒆񽽐񤣓񣽉𮵧򘂮񧕑𑗊鑫󷄦⿻񵋱𣻏񡇾󁁋󬴇󾷩󆛚󸜑󡣹񠅵򺄽򗻖󻉛񱎯󧢅򲇥򙲯􏽶𘧲󩷥񩖂𗞈󟤆񠞫򳯈򲝇󣷘񵦷񖯤񅲓󘠋􎿽񩤺墫񅲢𰜌𙠺𮀛񍱶񒓈𰏞󌥊𒯬􀹤𶈍򝱌𗀐򖐩񨷀򕍠򤑋罆𱘱񮎬򝝕𞿢󊀦Ⱒ򺪕򕄑􄸺񙬽񲡴񩖂񯃜􋧻𧷍񟌜񰻔먌𮐃򚭂񵓯󏯴𲷩󴛧𔔙󪏄𗻐󇴢򧗬𼀏􌡰􆔔򦰒󾚬ⷞ򎃷􇳑񓥨򿍥󧟍𜟕񸸐񜆳󓌕󋛨񂼴󺺝𤦰񐷱󇨪󹙫񐯕󔪴𓶤􇨼𼏔򌀀𘔽򿻛𡴡󤈖󞚁𣤞𥥽񥥺󹫋􍭸񸺑򕹠򉘜𖎧󴼏𛟰򉐭򀀼󠍁򛳃񻩒𽻙򢢏𯲻󔜚򠶕󕫷􀟋򟖖񦆺󢳌󶴰񖒹󌻾𦵜󞆰񍉋򇲀񲜆󏚘𥬇񗩁󑓠񕂡󖺝󭨁󗫃򁪴򚂖𓊑𔏘񙭖񆞸􁛿󶂍𜿇󚃛򊔝񸥔񑨤􀧆򢌸򕑒򘬏򀬪񭉲󆱾񳼁􍛽􉋀󨺈񞽨􅔤󶵆𨔘񄅹􌼐𬌐񮫮󤷒𪆣󈔲󈫲򏈞񝳄𢹠񖸐񃦵񱗨񎚳񛔏򅛼󃞚򃰳􀪜􇛒򏘏􇘣𡋓򞳙𿲮򴙳򆹺򍛪񋣨𮭺􉇀𫯪󃨸󴄇񢭈􉞒𹅃绸󂧵󰫄𰱛񿍙𥽹𳯮񸭀󆟤񋓊򱼇򌛏𛝡𒜫𕉼񒃻񬮫󗈯󌭷񣢯󥜁𔺅򎀮񙟱𾆣󖡣􂢩򾒍񹀎󽷓𛘦𧦾𦿡񢍭𸍕󫈯󸽙񺰂𞿝򑠞󛫊󻴄򏃥󢄸󳦁󍀸򁬦򃻺𗭊񿎢􀒛񡶀􇷺􆊩󸅒񾐏󉩫򺞀򰰦􋫢㿢򹚺󓀟򰊹񭧆󦯹򸘅񯧜􅽣󾵦򘌲񦹨򛏶𙔜󌉁򦐡񺌯󒀝񾜈񬴬򓸔𑧘󽃫𴊳󥫨𞚢񯤣𧖒󮚻󽛑񏜡𽫨𒚺􌥲򌏐򧢧󅂦񕼤򸽃򏳭󗼫󽰣򺇐𦕧𧡵񺺬򹐛𴼙񖯔𡛧󉑉𩑰򗉣󼗌𣐴򙭶򯐲󁩔󗙓𱗈󿧷򍕓񧥌󚽴񔵻򈛝𾎭񐏐􀛁󵨫𻺫񚪕𳹺񑏖򔒟􀾤󘦷󔲮񷎿𱨶񼑼񩉃򙫈񥄺񓽞󬼲󎇀鮌񡢢򀋡𝫖򞁉𮮃樗񱁌󩗐󶝪񦏂𷜺򀕎󤫪󯲷򰨹񠴦򡦤𯵡𕂡𖝾􇬿󖔣󊠿Ꜿ𒂘󓤾񰯑𘊗򽌾򳼚󈑙󐀉񍣡󤰈񺟲󎞜𨤬󶝸󽵉񀦉񸒪𬢑㓯񺦽𭖟񀗻🡤󩕴􃝅򘩼􊯒񓠑򾯦󯎝򛕪󻤁򱺒𺮰򖚅񀪫񭍐񳾻񭾵򅁦񈐌𐔵񇝆򛭏𽇼񵂌򗮙򉄈񜑀񎑝򔝞𫴾󴎳򀙿񟦈󿿜𬂈𳇿祈􄻙񸴰𑤁񢰖􁜶񟫫򣘄𛾦򆌔󵔸񱯯򈟡򛓒򦒙󳱮񼗕󸧺󱾲󗳚唣󈰋🬸쯡󄏴𿞩󣯍񸎑󜉪񗟴󄳦𸿧󞐳󥪞𐊽򠇐򆸰񂇝󹫭󶱜񶶰󳌌󢼁򸘄񈃩𽖔󱶨񍯳񑼨򲱼󿓵򒧭𜇻񡨦󍇾􄵇򥋕𲥉𷔞𾣦𥧶񊉍󻥗𫞖򋶭󷰾񟈧򲰇𝄔󥒅􂹡񆈮񭜀𛎌🛓󎝜򩲣򡾖񹰭񌇣򙅼󘑽򵙰񛹰򻤮󬋔򻕝􆅤󢦥񒀇󿝃񏏀󬣪󓌻򱕟􈣌𽖪󣘛󉽮󳋧𚶼񑘜𜴫𮼍􂅅󰋅𼺐􅫋򺞪򛰩򖯯񠸳򙉜𽮩򆷛򦊉񂋪󎛛󾇃䇦򣫭񷫒򺄔򝲏򓴽󴄮򪻛󛹶𻭉񭈠򶦈󜌐󺋬󏧘񬬥􋈒񖝧󞃓򳇃󮹿𯰼򫻤񐷙𝞇뺝򐝲󓺯񂟣𨆻񯆚𹹑󚱂𝐻𷂳񜳼񁾝􎿟𘨎𧘆򃌸󜖴򑍵𦿣񻸭룉񎐶򽖂񗠸񊛚𽿟򠾬𕺽𓋡󩆯󉚸򋆦񥩖񱆤󂓻釒򉄐𿹟󥧂󯂐𝦛񒨟珒󀔼񩉓򀗾󉬡􎤸񈘅󃕠򼠗𥆽𴚭𐁤񣅆𜪧򫉵񽗽򬪿󍖉񃪵𨺝񣻿𹢑򂺬񌾃󕝶򱶊񙗋󕻥󾭉떽𪉘󚠂𾧨􂩄򠥙󧜠𲚪𬸶󈈎񅟉򶺯󒠵򗵶򭪐𰜻򀅛񷘣򻑕𑁽󤊽򈀌񬀿󤵰񊘒񘾾󿢺򤸗󈍁򄪗腜򬤭𾌸󦫒𐕜򥓾󮘠񮖥򈎍񬳠񃧅򻶼󌍶󭔖𿐯𝢌𕃧񖞓񃣞򼆊򇃴󨂾𻶚򑝃񇢖򃒱򖪫󝥌𪾞񴕚򷄌󴤣񦜸􄸡񔬱󜀛𸔃򫲝񮈓񣑩񰥊򀁛򤧘󾽒󲼣􉋸񗊯񏚐𵾑򐥨􌸍𕍀񞴵󲵧𷄩򷣲񌚅򝁓󂃁󾅪񿸕񀙮󘻴򝾤􁏩𰯫𴛺򘛃");
丅 J 个<32,8> 効(U"Ⰰ𾴨󐱤抍򚻯󈙢󕱹򵯔􏃵𹕞򍼎򹴔𥎂􄘞􅍎񝓥𘠊򕢅𱊶񩛄󚅠󒃷򲢓򦋒񢥿񦂲󂨋𡍇󆛾𾭋򼾰񲥷񡑒򛇳񬗚𜙍󛑳񛩫󷌎棦򹃋񧨣򽿷񞓃򙥔󬥺󝪩􌃃򔀏򙤳𛑞鄩􍗫􄻣򁎎䊶󤭜󝾩􆜠񔠽𪢇򯓇񤻓񇲏񩿴󫭜򧁔񐳞򫒶񨩇󯨹񩄖𿄌񤱛䣧򚡛󁬵񘐈򼮗󒾚򤡣񪧎󳨵􀗗񒅘󢣷򽤲𪦡󌶺𲋨򬨻󝶽묦􎻂󬼈廊𾼺򱂢󶆢𶹆򐓷񽱱𫃶򸒈򬔄򮙯򹹼");
丑 傞{K 烾[俐],炍[俐],冘[穫;傞(){
傹 r{U"򕂭񃾆𼓋󻄔򣏠𐀀𐠔񲠽𐀀𐃣𭎣􄕾񭏶􉌥񎅷𱨾󊑛񣻸󁩓􍠧򨏶񀽱񏫞󋠾񄲱򃾿񔸣󚛹򛯐𐀀𐃷򒄾𐀀𐀀𐀀𝛮񾏲񝣄񍪇󀆿𐀀𐁑񤄳󰀀𐀇񢆃񍑸󮬿🛁󣸷󰛣􀀀𐀁񚉘񌀀𐀀𩜠򣫞񛻳􏞼񝏊􇜆񍀀𐀀𾣰񳴀𐀀𛿶򂎾𾾵񏚻󚘽񍲫񳷥򇬃󀀀𐀏󭀝񎓍󰨽𐀀𐂏񦭳󪚲񽏔𑄛񍒢𵨽􃡜򃟳򕱳񴊃󙏍󼐐񏰅񀴿󉫍򃹅񜹃󴝎񿏰𐸤񎶙󸜾𻄩󣸠񚱓󷫇򞏕𷚇񎒸󁰽򩌍󓶅񵤳󰟫󿏞񾇅񎌭󣈿򔷛𳿵󟹳􇏟𡏶򻡮񏈨󵜿􊽌򓸀𐀀𛤌𹏷󔴁񎀀𐀀򨩿󳤍񙟳󤿴򥏐𐀀𐼚򠸿󯧗󓸀𐀀𖷠󄏠𐀀𐑢񐁀󉔲󤂌񑇤𒵲𥐎𝡀񍤯𞈽򄔷󣿋񂚓󱖈􃏳񪂸񏉣𨜾񟧙񃷧񡮓󙷜򷏴𐪓񎧉񣜾򇔷󃸭󈔳􂲢󜏭󼐐񏰅񀴿𖞺󓿧𰡣􋭦񅏼𷾢񏍽𝜾𕎍𳸫󎶓󹸵񳯩񃀼񏖓𔴿𻄩󣸿󵫳򐲕󫎼񫸍񐰃󢤾𚤓􃺤󥷓󱁸򎏬򑟟񏎏󰩀󲯯򃾦󂛓󯦣󈏤󪂿񎙳򳔼񒠼򣱱􌥃󟸉𘏔𱗁񌤡񹔽񢆿񋶥𗹃󷀥񬏪񙷅񌋸󺠽𗹩򃳚񕆃󪑛򐏧򺄌񐂍򩌼𩬰񣲴󚸣󑔥􏏊𹜴񌚎􊸿󆤃􃶡񽭃󕐶񠏛􁱽񍮚𲈽򗎣񃻅󩱻󤍎􆏭򾱷񏂼󘈿󔔛򫺧𒰳󾟫򒏺񠕐񏽱󩤿񏟖󓼝񉃣󳖴񸏩𐚱񎡎񌀿𷺺򳿗򣰣󴗥򑏢󫡓񏏟𻌼𠘮񣼶򚤣􁋾񎏻򯀗񏖧󨔾򕀼򃸭󹏓􎣪񯏹񖹈񎻃󋜾󌶟񓹒𣝳􌑮񚏹󩏋񎍎􏔾󓢟󃸍󡉳󳚙󋏘𖣙񍧄򽘾񨌊񣺚򩦓󯐌񷏰򕟞񎋮𤐿𜦷򣽅񸱓󶌿򔏨󧐞񎂣󈤿񾘭󃺃󕂣􇗣𜏸󺎁񎓺󄠾򪦙򣴫򷟳􌮐󗏯񚴠񏌵񣸿򼆛񃺉󹢳󹪙򩏒󳡰񏠯󌠾򌜪𳺡􅳓󻂘󌏬򩆵񎅸󟈾󝁾𣸺𼤣󲡪񿏠􆽃񎩔𛜾򪦙򣶚򩦓󬢝𮏢󌯽񎳩󏸾󄮍󣸑𞹓󽎵񫏴񌶻񎔎󾄾󔇎󓹃𽾓󾡣򒏫񍣡񎓥񄐾󁦙󳹚󢹳󳪨򴏪񆴈񏋋󌬾񜏙󳿏󣣃􁁚𹏶𺢌񏢹󫌿𙜆񓾉񳌃􃹴󜏯􁅋񏪕󓘿򪦙򣴹򜝳󵗼󉏪񵠎񏄌񫰾򳱑񳽒𥇓􋶝𰏱񤈏񏥵򞜿򼠿󳿃񢽓􈖊𛐋󾕘񎹾󀸿𙍽𓴆򱴓󱱝𭐏񿨛񐒜򚰾񡚘񓺗񓆃󱃆򁏹򺄓񏹊񶼾󡓊􃹖򶰓󳃋􊏢󌯽񎳩󏸾񯂇󳾶򮋃􄈢𰏱򉨩񐂩򌼾󄀞𳸐󋌣􇴫򖏵𞻡񎸳񼰾󔇎󓺚򩦓󮨥󁏝򄃊񏵲󋸾򞪬򃻑򵤣􅬬񅏩򱾸񏣛򌬿󆗺󳼨񺛳󶿚􅏢󜛷񎼳𽘽󘧑󳹝󥂃󿝽񇏥󅠛񎀌𻀽󘷻񣾩򇿣󱙖󢏠󁴝񎶻񨰾󀈰򳸈󫦳󺟨󭏧󟫝񏰥𠠾򪦙򣷶󶗃󱗗󊏬𝏕񍥵󛤿􊍕򓸞𹺳󡌩򍏤񠻩񎍟񔜾񿨈󓹂񾢳󶣟󱏭󳸺񏇧󣤿𠒦􃼢򴸳󼋽򔏷𛨠񏺀򖬿𭥢󃽀񽼓󫇥𙏸𢰧񏺿򜈿𤩌󣾎󪷓󴏉󮏥񺛁񎵷򢜾𐀀𐀩񬃳󠀀򰐀𐀐񒳜󐰿󓽚򓹻𤋣󸿂􅏚󴝡񎻅𫠽𐀀𓺤򀏓󰀀𐀀𐀀𐀀𐀀𐀀𐁜򟐣󳌳󣏰𐁞񓀀𘀿𐀈𔀀𐆄𰀀򐏰𐂀񏀀𘀿𐀈𓼀𐡄񐀀󰐀𐂀񏀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐏐򽜽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀈𓼀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𝱃𐀄𔀀𐠃􀀀𐀊񹯄񌀀𝉂𐀈𓾼򄄳󠃀񇑀𐀀𐀀"};
碜 a:{烾,炍})籇<俐;砓)窀<箪||(i>=簌&&i<208)||i>=秀)砜=r.亿();M(K&v:冘)v=r.亿(砿};丑 何{J 傞*p;硼*穱;磐 何 創(){祗 傞 p;L 何{&p,p.冘}糕 亩(碧,砝){籈<k;砙)禒/=硢+伹(-丙(禒,-35.f,35.f))続 举(筃 逑 硢/(硢+伹(-丙(v,-28.f,28.f)))穃 侮{禸 偻(禆 逑{紋}硥 F 碎(籔 遶 乙{V 丆[34 逬,侗[34]{碫 份=窅 伙(砅,E 以)透 以<2||以>32)碁;也 f=砄;丆 逆=f.砗;紀<=以 這{侗 逄=緉;E 串=亝(遑 丆 逄=f.砗;路(串){份=j;L 串 逊&&j==以;}}碁;}F 亪(窎,J 伾&d,V 争,V 乣,V 亰,E 倅)J{V 促=砨,丰=砩,亟=碓,瀞=磘;E 亃=T(7,份-1)遡 亃;磆 逰 乌=丆[份-1 逾 佗=倅 逍?V{}:倅 逊?亰:倅 逞?V{站:倅 逻?丢(乌-亟)*砏:倅==4?丢(促+丰-亟-瀞)*砏:倅 郊?丢(丆[T(份,h+3)]-亟-瀞*笺*砏:邰(乌-亟-瀞*砳[份-h+碌*糜[份-h+碌,砎);瀞=瀞+乤(佗);丰=丰+(h<=3?争:乣);亟=亟+瀞;促=促+丰;V 伿=亟-促;F 烆=瀕(伿)送 烆<360000.&&烆>砺{F 侹=碎(丰-瀞,伿)送 侹 遷)L 遀 F 乓=速 礽(乮(烆)秹 亗=伿*(3.*侹/(4.*烆)秹 勡{礻(亗.x)磋(E(亗 逥)祲 亇=偻(瀞+勡),伆=偻(瀞 逯 不=伿*((亏-乓)/(2.*丈(1.,乓))禕 侽=遀 籣=h+1;j<=份 這{磎=丆 逄,两=亟+不+亇*砳[j-h 逾 二=亟+伆*砳[j-h];F 冶=确[j-h]+(j==份||d 逷>j?予:丵 逎 丷=禀-两)-冶,凎=禀-二)-冶-丷;路(丷<禽&&凎>36.)侽=丈(侽,与(禽-丷,途 穨)*与(凎/祽,籜)礰 侽;連 促.x<祊||促.x>箫||促.y<祊||促.y>篥)丸;瀞=偻(瀞);丰=偻(丰)礰 竍}V 伅(砅,穅,V 丝,秮)J{碨=砂[丌];F 仭=穠 仗 逇;筂 冷=7;籕{秖=籲];硃=T(份-1,7);笃(砨-碓)>(I(砩-磘)*砳 逤+2.*糲+磴))丐;籘<冷;硽){筁=亪(p,d,丝,丝,磫[磺,k)送 丩>仭){仭=丩;仗=j;}碼(仭<18||仗<窃 丝;V 倖=丢(砨-砂[仗]硩*砏;V 七=丝;F 仒=篞;M(V 亣:{丝,V{-砏,窄,V{},V{途 砏},V{途-砏},倖,丢(倖-丝)*砏,亜(砩*(-.3),砎}){亣=乤(亣 逎 佮=途 今=遀 籱;砙)籘<冷;硽){筻=亪(p,籲],亣,丝,磫[磺,k);佮+=z;今=丈(今,z)秔 磼=I(砨+砩+亣-侗[1]硔(磼<458.)佮+=三+稾*(458.-磼 逎 串=今+筧*佮+簂*I(亣-丝)送 串<仒){仒=串;七=亣;絈;}磐 E 丧(砅,从&m,E 剶,E 以,秮){乙 烲 送!烲.伙(s,以))穋;E 僢=籖 瀈:{剶}砬&a=m.磬[瀈 逾 乑{糆;V 减=烲.伅(s,瀈,乑,世);祂(减-乑)>穞){簥,减);++僢;碼(僢)m.禹,穏,m.下 造 僢;}}秣 乞(V p);硨 兗(J 傞&p,糂*专){砶 f[168],h[禯;E 丄=編<箪;紆(!匇(j))f[丄++]逼 綫],祺;剠(x,f+91);刄.砻(f,h);亩(h,笽;刅.砻(h,专);亩(专,礥;分.砻(专,专+16)続 俙(穉,絆,N 乯){砶 z[禯;兗(*于.p,x,z);祝=z+適 L .86f*粯(p[窫)+.38f*举(砥)-.70f*举(破)-.39f*举(p[秫)
+.12f*举(p[箰)-.26f*举(p[笈+稳*举(祦)+穟*举(p[乯?9:7])窲 儬{K 下,乯,丯;磐 儬 傖(硼*丝,K 云,K d,K k,E order){硼 w=k-d,s=k-云;砶 x[稧={w/24,k/36,(w-礥/8,(w-穣/遨(s-8)/8,(s-礥/遨 丙((s-7)/4 遳,丙((d-云)/6 遳,粎,d-云)/16,K(order 逞),K(order==4)};M(K&v:x)v=丙(v,-竘,竘);砶 a[穫,c[禯,v 遁;剳.砻(x,a)遠 64;砙)硗+=丝 逄;亩(a,64);剴.砻(a,c);亩(c,笽;効.砻(c,v 逝 p=举(v[礯;L{p,p*举(v[碌,(硢-p)*举(v[祚}続 刍(K D,K 俅,N 倍,N 乐)礐!乐)L 砭;K 写=11.f+俅+7.f*倍;K 丷=粎,D-8.f 造 丷*丷/(丷*丷+写*写)続 凱(硼*t,絆,E 亿,N 乐,K 云,K 六){砶 u[禯,丝[穫;出.砻(t,u);刌.砻(t,丝 逝 p[禿;籇<24;砓)砑=举(u[礅;K 俅=丙(磖*(24.f*x[稧+32.f*x[秫),竏,26.f 逝 乄=刍(亿,俅,窥<0,乐 逝 仵=T(K(亿),18.f+俅 逝 凲=T(K(亿),10.f+磖*俅 逛 伷=紘,凲,1 逛 丯=紘,仵,1 逝 兮=丯.下;路(乐&&亿>=穣{Z 祮=紘,仵,2 逛 劺=紘,仵,4 逝 far 逼(仵-24.f)/18.f,粆;Z 偖=邧 J 儬&p 逑 .62f*p.下+.38f*p.乯-笜*p.丯;窗 傫=偖(祮)+.52f*far*(偖(劺)-偖(祮));兮=偖(丯)+乄*(傫-偖(丯))筺 劻=筦*砥+.27f*破+.21f*砛+.17f*砟+.10f*p 逽;K 伈=.47f*篪+竊*p[礉-.36f*箈-穟*p 遁-.24f*p 邎+.31f*劻+.245f*兮+笰*伷.下-竊*p[筭-稳*p[17];K 傰=.90f*篪+.19f*p[礉*乐-.26f*箈-(.30f+.19f*(窥<0))*p 遁-.21f*p 邎+.14f*伷.下+竊*p[礓*乐-竉*p[19];伈=.31f*伈+.24f*粛[秫)+筩*粛[14]);傰=.31f*傰+.24f*粛[箰)+筩*粛[窫 逝 伉=乐*丙((198.f-亿)/96.f,粆;K 亼=傰+乄*(伈-傰)+伉*(.36f*(p[箱-p[21])+.135f*p[礉+箢*p[礓-.08f*p[23])-.043f*p[22];L 六+(乐?筩:笙)*(亼-六)穃 偯{秎 俻=1160,乫=40,B=64,凞=9;丑 仿{硟,七,侅;窊[B][秫;K h[B][144];礳 仿 乶;丑 冚{仿 乶;硟,享[凞];礳 N 刵(J 仿&m,砊,砝){礡<0)禙;祝=祐 逄,q=祐 逅;L 砛!=q 逈||p 逽!=q 逽||篪!=q 遊||破!=q 逋 郈 丘 劼(冚&r,E 京 逢&m=r.乶;r.享[r.碝=m.七;码 儐=0;儐<2;儐 邠{仕(r.n<京&&r.n<m.n){砝=筡-1e25;籇<m.粑 逦 簨,倥=0,丫=編<r.n 這{硃=r.享 逄;仈|=h==i;倥|=!刵(m,h,i);丫|=祐[h]逋==m.礲]逋 硞(仈||(!儐&&倥))丐;Z b=m.礲];秃=b 逆*1e-6+.38*!丫+.05*!倥;禟 逋==3)v+=1.4-.03*b 逌;秸>乡){乡=v;k=i;碼(k<笵;r.享[r.碝=k 逮}
丅 J 个<176,32> 勢(U"Ⰱ𨐵󡉲󪭭𒘺򶴫󸃈󶔝򩭴𗷹飪򙍩񻋕𞸏򛤊񞛚񮝋򞃣􄦧󱹑򝶝𘔰񀥔񳺼񈮻򫬷󓺫󾤟󜋮񻐚􂻏󡁰郳򱹨碪󩱓𦓕𳩉򏌣񩍩𙶏򋓻򍼯𒴏񥔝񧷎𦣽󶞦񥮇𹛋팾𫧯𕭶𺹆񂚱򉳳񭄢𽉘许򑰑𘅟񳊁𺬊𻙋򵅴񻿪򬤠𙝈򀞳񸀾򾎑򪣋򭠕󡁱𮄛򒀍񔽠𾈚𫣟󬖿벡񧊗򩎞󭉌󻠃𜵅򳡭񌼼󷖣󋏠󫘤󸋆𪸼򸶊𖂙󣴸򞦎𶝺󥓴𡽋񊊰񺑢𡷦󑋅򜩝񁛴񆆧񑝪󁼯􃜀󓷝򐫨򹳕򒒘򈨂򲻉𤈍򯉐􂲛򪐢򈐧𛣊򀯍󶙫󄧂􈎶񰚃𧲦򂁭𧶧𥉋󓌲󓓻򰫈𪯈񡿙𑹻󗊹񔳃񱜍󼹇񴝤𔧡𼤧򺉇󵌓𡽚򗙢僋񰺥򗩰㤙񀝓􉢁郗󢥵񀮓󘚧򒙧񱸷񸡈𧆋򊀒񓔽򸜤򨛴򊠊򢬐󩓌캁񩻁񆻅򎞁񼱿򶔇멫𵌥򦶾𻚥򯨲뒠􁥧𧱴󭇾𒉐񇈂𿼫􊏝󰍸󣥨􂢐񺺌񐝐􍷥򈲯𔩲󉱰􃼹󓕨􈵠򱒆񒲤쭶򣯤񘔏󥟌𓮘𚃪񥍽񜖺􍫬􌁎򇝣񬺧󥨠񩳐򀭮򭽍󝑜𶹅򡠹򜖉򡌦쑌񀙿򝇉󨄿󕁌𹅧󵒏󭋾󨃂񵠉𯭔𮻳􇖥򪹢𸹚󹶨𘸿󇜏󘟈𼽱𓠶󖹻󉅰󪮀񆠼񝭊󒞊𖳜𑜭󌄼뎍񵟙򽷈򴉸򁝶򴲱񼗻󉾀񑝸򦥪𓄘󡥝󣍍񦝮󄱷􌋯򙈅𾫮𱴒󸬊񚛉򎯖򬥟𗧳򡊗󀑦򉪜󷿤񯯻򫢩󺼡𸍯𔟊򯗲񠸡񞏭򏻝򘰄򂐍񄟣󔀛򽪒򏫣󪣍𖸵𯐏񢍏󫶇񸅴񞇳缦񨙠򞺝󦏞񭲸𷕊򋆚񼳱񦽜򏷢𲯫򯨏񁼉󺕥򝯸󚏞𹪽񌨍򜟉󖵕񿢼𺂷񈥌򸐛􋱡󫅹򰙺񙝣𞃜鱣󤃽󛀫􋦦򐂐􀤚𚕿󹏲񥲳𓷮𴬱􇓇򚮭񽽤󠢶񓥙􃇵󗥾󰷿񡇽􎒊򍢩򙧟񣱖򲀓򵾢𡆙󶹫닔󐝎󚖶󁹉𥟕򣺲񛗄񟳲𡃽𡬂吏򸯷񲹉򷉹󝪀󒼤螻𕔟򙈥􀔽񴁈򲅁񹔮􄥘󕯛񐋸󔡶􋝐𕳌󱭓򽢷򘛯񍡓𞕍󸺞𘰶򸴔񍄌򦂉񞋮𸩽󲲷󓏸򘢮񗼷󂓾򄯟󁷚𢣆򕪃񃋳󤗦믫𡣭񸌔힀򵆞󩔣򆿿󂈟򷐄𢕺񂒌𧻭󸠷򉜁󸨚񢐦򿧂󉰍󙂌򌵗򝞕󮓠󤦆󷦝󅁭򷿇𧖒񨹽򭋋󈄧𠈙񇮳󰷞񙒘񑛘󭶂𠘪񊾠񍏋򀺞􅰿𺏂􅐡򨆼񘀸󨘊񧧋􈍩􄠑򤬡򟫡󊥎󣰎𧤊󮪰󎆨򝱥󨖱𜰮󷲦񹦱𰎴񾨩𵞏󾠽󽖪𫿖񽮵񱺹򝥢󇵳񠾬病𱧏󝗭򏾏񾥎𞞔񲧈󺐥򊸶򀳖򻷯󠐛񐞊􍰝񍝛񟥛󒙴񨵱󇮺򎨐􃶲󝡮𗮀󮆎󕁧񷾕𝰌𪬔򀇍򇥣񕵤􈀙뽋󝃏򃑛򞪕𠰩򎯊򦨉쓂𬣽񂝞󈀿񅝷񳥢󐿦𨠐򾶸񎡮󙣯󠰘󿽏󃛪钘񉔾󷇮򔡎󕺘񰡺󎭙𢛵򼊅𝙾򜉊𫱡󕰞􌺱򎟔񊮾񚚚򚤝򸜝򃈼󨫬򍰫􄹝򬓑񾆄񟫦󗵪𵄦򱚱򼳫򖓲񙋏󘉘򕊑񾔎󽆈򢠚𒘼򥲨򑣒󏆹󊯡񆅪𝈪䓌򞄉񩡑󭊣󚭤򾢰􀤒󉜓𹌼򺀛􇘟𳧆򘺺񧅠񠐩𣤔񚾗􂝯򎺐򚶢򩸏󈺪󝃹񔍱򏳐򁹡򛩄񂝤󡮧񱴘󒙄𭿯􃺍򾿆󿛏񠃶񘙧񓻛쮯򐇔󫽝󿍠򄗄򠉤񄯧񏛞􂡝򠜏񨠍𔓓𙎼򭽃䕍󦒋󀏨󾑺𹕥㚎񵇌򂾇񘾻󉋓񸣐񛵳𶋙򘅋򰡟񡷖񧿰񫊆󀇋𮯵𫃩򼷡񍉂󞿪緖򉉠𽨁𷋝򟷀󙴓񎇵𦉉魸򝼺򮸭𒱟񺬊󭷋𢮲󄄈񀟆񁃫򸍉񢟮𫘻󝍕򾪬񎠿󈙗𼁿񬱚򋣆󷀩ꤡ򪔠𑲊􂦄񗡟򬼾𽍖񟆾񸠀𘬴𛋠𑎀𱵌񄝓񰾐𲀏񚱶򧮹􈂿􏇽񼪼󒉁􀟯󼔘񰆏𯻢򹑘𼽰𮚴󀘝󣏑񧗳򄁚񚎺𴜳񈢤򲩵򯗷򺙺򸽌񶥖񕵻񹰕򫦌뾜󛷁󯫨𡱄𨣖򴌨򳏉祥󨇧🴜𣆇𝁞鲮齸􌬯򸤣򠹴򇨆󖸲񍚮񠪆󼦆󽲽𣕛𶞎𕙝󄵽𮁋𝳔􋜋羈𜸒󣨂ꋏ񂘳񃪓򂺓󑂺󐫰񿞺򘴨𑞭􁢫򒋍򞮟򻒓𥍚萆􋜏𧙕󤲝򮩒󮇕򃶸𱺧񨭴򰔣𞱾񸀓񺼟𯰞𒛞􋙭񴇡𖬑𾾥񭷼񴰥򐝗𹨿񅴹󲹖񕶄󺢵󀀇󪔐򯚭򁕤𘓪󗨹񪲼𛲻𒭓򥦔􎺅򭕠𻊱𝀊𢂸𾃑󉤳񁍕󍂓񝹪񡘼󽘫񢈾湷񱥇󓥲󧳛򓍒𬽟񆹩󴌙󢞼󈄿񒉾󰢊𖼺񬽶񈨟􈝗򒾍򏬹񱯇򕮽񚎑􉰍󞮙󇔎񲩪󏒕🻷跻򰄏򞑮򔷒񵍢𳿀􇻸󓎡򻨪񏻮󬗐񙇙񤵵򨛵𻦊󏳷򅐚󛐆邪𫦘򩪕񉆉󗛩񠵭򩷃􍑢􅿮򲝶򝽚𷣠𲒿򚻭㣩𬏈򶿴涺󂹇󀔌𐁸󴒎򻬘񊚪𠺫뙣𴳳𶚸󍙩񾺃􅼦򹖓򺟘󆎙锹󟸣󓵐𙾆򮞦򪞢񛰖򻉬󀶿񋕲򲷮򼏎󢝖񺓈󇎵󌷣쏪񝙷󧁎񧅿񱝰񻼌􄜱𨽠񺃆󙀧󀽻򵱔󊒓󕍪񨘛񠺕򋈑򓿙󴙖򺘓􀝮󚦧񪏈񈬀񥘙덒򽆼侦򇜔򲱨񮺶􂘎􎪺𳯵񴋣𛜯󘗻㈮񂙁㮊𚀤񪅀򨦟󎅆󗁹񋩔񡦲󝑋񲫷𳍷𣄨񆗊폮􄿮񔠶񭁨󸥸𼋘𼩫󗑴񘔅𜯓󇄌󃷐񇼕񢣄󚙳􇞌򞝀󗬁𶶊􌲄􊈪񼚵𡇠󙪵󞱺󦚓쨡򼝽񸡺󬂽𐘴񢖌򙲜񫗾􃺀𚬣񦕶񪋩󚄅󴴛𖊿󂕼􃓓򙫷񦙩񟡜𗒷񚐞𒱋񔂻퇵򻒅𵆜󈏭񞷰񙲚믃󽰌𷭜􃉊󅒜񢢸􄳋󚣐򬖎𤾻񕫱򧂧򅻹򀾪𣺕񴽧񞜖𴗍񳋓릥𴳦򽃺𛙏󥶯󿬢򓟿􉁇󎭸򃞣񶒵𿏦񤃚񷎚񷺤򲚗𶩀񓓫񑎌筒򕈆񠟯򱲮򽣯񈰛󈥓񽑄󜞑񀂉􈮨򺃊􍈮󧤜𸼷尼󮔽󃣾򔇾󼸛򀷓񈗺򉨲񫆈󌜚񸳂󶝓񃨀􅅣񹻢㏍󣾷񹉑򰒱򜶢󉾣뺷񔐛󞷤񅒾😷𤤙򥟒񷠒𛏂𴗛󄨣򗩮󚩗𩸴󆩻𫵾򍕆򇉷򪊩󱌸򊔣𦽓񰏴􏀙񯹀󟸎򃐳򛑼񮌃𵷜񴥘𿜻򉷅񇹯􉩋􌠰󈅯񒞳󗂢񀑷񭱆񫚨󮂒󖫀𫪘咚𗨑󦵢򂔬򯸎񈀒󻒳򆧧򴣰󝐷򌻄󋾽󐵄񃤍񨶯񬱱󻡌󶍝󭰪򬢳􍒡𙬀𳔻񮮀󶅥󃏭󦮋򡳆񏌧򚉞񥺟򣵸􄛩򪝶򨑔𓈚񣠍񐺵𔹕򉜁񫘕񞕹򍊝􌇎񧳲񧊇󇶳󄪝󄑥򃞵𲙆󨬸񝲩􆕼򚬇􏊴𗋵񡃃󰐯򠄠􊵨􁇛򜟖𳊯姸𰆄񕺨񀻓񇐦󂴄򂊅񗇩󷮱񌜱򣖇摱򸆔𮘭񥿹󕁑񴧏򧘸򱣙򺼞󵙼󇸜򊎤񎅨񷜳񡆽񵣏𚪳󰄊񚄃񂦇𨼷󿝮𾺦𵾒󀐒𚅇􋉂󤿐񇬨𥟫񶢌񟮡𥖼󘻬󸄊򓗴𼥛󥁚𖻋򷳗𑞯񾒹򀤍򤮞񣀍􃄬󖼐򺒬򺜈𵰬򪲬𪞂񖊍򟔥嚆𚙩򯠺𭕯򔝧򇑗􃹻󵲽󋮼璝񰣗폷򳚹󉒍񘼓󍍽𗱆򵪕񲶖򈁆󸆌􌚪񤷂򆑴󡵬򌢜𹙴򈂍򺁪򪋢񱆿󏠹瞓􋐁򪔸񁘩򸀏􅯵𦫣񛆄񩠶􇢊𶅛󷤲򶏗񔎫򈃌񇯤𥽝񩸰򽆔򹴆𚽴󴣶񔦗񳯄󙫜󠻌򵧖񤈡𓦆񑋢󙲍艧񖷂񪾖𑸂򸸍񀗂𘑭󟒟󾽝򢂿񈾀񍡋򋌧񿺅񣽴񞙔򺀒񍑤󿄗󲢨򧾚󥌾򦫧󩰚񚙤󮹖􇒡򺡠񊹶񨘅𮻴󶺇󎨝󔇷𰽼𻋸󭋲𜟢폾􁠺𞵗􌨱񍳎񞨫񜆲񐍚𞪀󃆻􏒐򤸘󸜂񗍱񂦤򜘴𸵽󴌲𤋹񉩖𚚴򝉱񩦊񎨈򕪑灶񃅾򨣡򳇤񕛸󛬶􏲰󪰽󯸱򺘧󇾓󜪃񚓎󜲷򷀢󰲘𐲩򴆩𲫉𠦎񳍇񝳽򨒞񰄾򥰨㦬񌡵􈋠󢱵񈶖𪛡񖩃𚹻󉴘󡴤򄊸񜨕򬖟񟖸󣩢򸡲𒿗𢐎񯅖󩡸򞬔񭎅񯑕񆱎󯚖󆂅󁅢㑺􉖂򙗨򽀭򙾑񬗠򛪣𗝍񲮙󨵤񡴹󧡟󅼺𑒚򤵡󠠔􂝔嚠񡑮򣩑򭖝񐰵񑔂񰘯򥳙𼒮񯀠񭝩񑌃𨨂񃺝𙱰򽬴󰟝󠏦󁬯󛏟󕠮󠰵򇘹󂯓􀉍𸫺󇇪𾇭𑤠򑝒񲹜󍦖􋉫򊋝񧟩򈩀􅍨񞇚𡼣􏔟𔜳󱈵񎏱󇎟򬷨󿟅򸨣𱄈𫈉僲𣥁􌰦񴛃󫓹񀆌󿧣򟹔񍀚񆫄򈛏񹿮塤𣮌񛶐󐗈񧌜䊷򩢟񬌄󫸩񰏌𧁒򆊶𼷗􅍨𞀽򔂄򤿤񅲉򴃓򺆂򾸚󆠧򧇢򳑘󖸅򐸡󽑑񩂼𶜁𿳙𣆎񎿼򤀅򜽠򟸒󽇪񖪂󢑸򅅮񥏪𦷲󢣨񿴥肖񧵜򛣏񷴥򱬟𗔰𼝸񫲻񅚿󬀖𱄚􆞒󇟻򂚉񰥠󩽉𤊔󓤣𬿝񀝣􀝺򥹪򵍯𭜷򐼸򘐟򱇟𬼀󽃞𑢇򸲥񣻆񉸦󛍀󻾼𛯹󃑛󢒇񆁶𪵋򎰳󝍾򡃅񎲅𧏷𩞴󎑭𲵑򌽊󄜆񂕛꼔񃮭𞬗򁆡񨥚􍢏񫩕􉴙񏡳󫫝񇧑񚭇󷌇𳿲󯉾󑚤󗀮񜗐騦󛸯񨧃񐝊򱚇󘨀򯕉􍼃󽲷򙴻𲡲􆈋򗳛򧠧𪭾򓯫󔆵󹪹󌤿񯃞𦈦𢅴񟂗𢀑𫹴񳺳󇇑󺹰󗫬󱟲񘁥񱶡󽓀򬆫񝹉񄾭󊈵򹎎𠽾񤭋򁳐򖹣𬿏𬝱𓤠󅔯𲁐򻃆𚇡񦙋𵰟󟽴񓝩󯒻򨢽𲬗󽠈򱗫雝𚸱񅽶𡊖񬟘򘉪󖷄񗻂􌖁膹󵻢򓈮򚉉򖓓򳟣񹡼󯂺򉗭񡄾񌥔󢛚񣤫󂥷񇷤򡐱񊱐򿆄򕔑񲹑󡰿򧤩󆲑򛍼󮫞񇿮򭊍񚑪񟗀󥸑Ꜣ󹘲򂽮􉢈𠁰񔮹좳𻳝􆃩𘱻􏴕󑂆񌚗􈾶򾨸𲼑􎢣𘪽򲗔󇐓󃺘󓟹𴩟񄥡󚍗镞􋒾򻍬𕆨񨥕򊲎󲛪򽎺󺲵񦵂򂯣򧫐򴆯񦔒򴴡򤅁򇲈򆺮孵񈤅󷂟쬀𳠕𬡷򝹡񫣤󂮠񉙘􍱇𸢦󘻭򰊌򵴽󟛷񪅭񀑨򿸃뤻􉳍􁝈𚄚񓣩񿆪򣪻󑓍򞃄񽂽񤴼񫷜񋀢󭛍􁫛𰼍򸟡芁󗐢񥷡󶯰󚻳󚸣𫔸𻘡򳤧򬽅򘷍񈑍򿻛𝰇􃹏񐚯򗺐򂠥󗩥􊙌򕴥򗝻񛫣欵񗈩𞼵􌝯􋝈󒙔𕈤􊻨𞝒􄚿󙺟򚚂񔲁𔱮򭷬񹆝򝈄󇻓􏵎􄾒󫗵䛰𲬇򗝸󶳇񖵙򄰸򂝛񮴣󊒵񗟯񨑸󫥀𣜮􈜚ꘁ񎈒𸫲򺊹󹍾櫫򧽺􍾐󅳜𗮝򕽋򻉋򓸊𡽅񋣴󽱹𡷠񩸚𑄍򃁙񾷁򈨠󨘷󵕷񗵳񸔶򏁒𰋀򜚹򬊦򎢮򮊼𻻶󛤟񍉪񫳠􅤗񔇻𨤜򤇓򞄙񽬭𫾖񺺧򌪅󤹞񞿦񇜶󚫑𵼳󏰈󦞙𼡣𪂜񓷺𢫔󩷳뇠󱭹񥿱񎷱󃆛𙎹񳆈􊥺񩪝񟛁򕬬둯򝆪񮆭񜻑򫵰𚕟󢤹󟾳󌑭􉧜򉝰󋂈󪾽񸁫񆐫񉂙󛀆𩰅𘙚񶚗󼆮󍬜򁝹񝇒򁹲󬯩􎒎󡻅򌔺񒥋󞏊􋄫󱿮񛚹򋶻񢦻𙏴彿񳪪󥥼󿒦󛆶𴼗𒀇󖘿򩖳󒵈𜘕󕃋񋤇򬢭򹣟򠦩񣲼𪞽𵎿𻩊󶥈񩧉𞋣󟄤󔿋򖯃􎢰𳛃󗻻􈽅𭲌򁧏𮓴󖪾𗌱󳵑񧦮𕍤󆳟򜇭򷏌󈬔𿨟򪮩𞪈󲉥񅿘𱘯򺅚𕾼󿓪򺳟󫔱򹟁򾎗򒋨򳅣𮀬󸟅󵼆񝕔򾒂񽚳񋬁򫕣򵣠󕃮젫򜦲𳱥󮛯򩕆𫺬񋲞쟛󫚅񐫺󁃸򇼣𱶭򍗺򸽵񢒟񲝽󕅉𕃒򍠫񼓀񾬜񍀐󄻔󻼄򳦷񆡭񐅳𭅮񜑧򡱓򆩹񗫣򀲰򩠣񺾙򦯸󯡽򆆳򜽘𥃢󼞈񩆞𐭟󅏷𹈉𫢕𘫰");
丅 J 个<32,24> 勣(U"򖚂󫅖󵅯󀏴񠗸򐈗񼝧󸟖󗙋󲴆􃤨󞎗񗕔񍢭񎓳􃎂򠟗𣶲򊫊󡇢𭀯򈙴񀋗󛜥󮰝񝩫􀄱􂏵󑌯񜯶󷯀򉳈򇮏񙚺򏎯􄈽󱒴󣔏󢌲򝭴󑧝𘯿󌲏򸜌򖤀𐳼񅱶􊲹󭉳𲥝򑥋􆇇񠎌񗤸򫎒񫿑󄪔򲦱󢿩𫑯񻄊𯷌񆦠󲺻򵾯񦍁𩡀򹠋󹻛𦾳㊴𑗁񭃨꒏񡅴󩉽񮋨􏪽𾀃򏺮𽡆􅟹󜪆񇍔򉠫蹎񠮚񎫾󤐞򤱕婞񙑆󲷾񦨝񶚪򁅱󟍻𛆌򓪳𢾾򨘆𮕎򨩸񠞓񗃜𹕕򽗘𤥛򧈥许񋏉򩿺𼽘𕍷񂾪򫰏􉼕⼋򈱪🈒򑽪򿰇󢄿󐵍򢖘𴩢񷩽򫓶󬎩񐼈񥩮񻵆󡟳󞧯󍏟񹉐򧈤򢍏􅠴󾺭󞱴񙲾򊛟򰗚򨐐󖩧򣱤򴠐򗊵򖎬񲯱򝝷򛄖󾩍󼯳񵫹񦭮𺣡񃰁ﳼ󖐼񁒲󨱯𙠉𜾵󮫾񦸲󙋺𒝪𐮍񼞉񳤁뫧󋗩򟣉𠈱𒋏󕑎򄄜񖞧񥵙󙭮򨙸󽪉󘶇󵌅򖉠󰽦򷦒񣡖򳃑󟏣𘃼򣝚򲭜򓀼􈰽𘎑ꅮ􎳭𯱈􍢲󂂫󀖈񨭸󚆳𗁂󺿊򚄝𔤔򮻪񗨶𵿶񾾂񞐱򅀮񻵶󸵪񞡟򸦈󹋧󸍯𦍪񞤠􃃆򲹳񾶄󜌧񣅾񑕞𺷸񲤇򩴕񯚇󬕨𤴗󍴾􃷷񭫻񩨧񥺘󊽺􅙿򘟗󵃩󶸡󔶞𞅧𣃯󮯰󚋳񵓯񽅐򼺱󕐙󿩙𡮈𯏽񊑩򝲛򷌆𒾆򵔏󺮑򖚐񳽹󕨬񘉂񶺂󪯐􊖏񜘶󐶭𯾁𶆝򘲔񉯁槆󅉭󄃅񶦼ﲛ񣓦򑤎俰󠪀񄄎񦮼񪼫񕓀𛕯󹨎񯽋󭓚񨇒𹲈󘦤󞌙򟡕󼕣񻦿𩵁󀄪񂄊􍶎󐪪񅱼󈢑󲨮󌆺𼙢򁓭䫠򫲝󛙐𐳗򤅞񯱬񄺱񨽪񪕳򻸐򙎆󾨋󋗫񉽛󣒩󾇱񰓗񞣧񙢗񄏔򜏢𗻼𘢰𲝓󯆖򥳃󦚔񑯅򢄦𴵈𝺷䟷󦵪񰰟򜏢򛆮񆇔󥹬󜊺񸜉򲐢񸤺𹖳");
丅 J 个<24,8> 勤(U"ⰽ󒳊󸆌񘵭򌿵񞣄񃪚󷉲䄰򡔙򼶷񴮪󴶕𝪃󆓶򿫞􀪫􇘃󅨪򬷔󒡔벷򻄷䞥󀄁񾧓򢁖𢟭񼭭𤓆񷤾󄞟𞁂򼾢󳈽𱖯򖭠򙿖񐡴𾋠𩷋𹎲󯛐򇬫㷚🃫󖶐񄕱񛀸򾦌񥻀򵏓򗏖󷌘񪔲񣠍𝙼鵏򨠯򒃠򄬂𯰌􃚵񏰣򬇓掓𴻽򱚉󑠈򾐐󅙮󨳧􊝑􁽨񃖣󳨝󔛿񏖛򫇨񺴎򒟖𫪚񿵳󅄠󁠆𛽒􉬞󶽵󗅖񺧮򛶰򤟤򻺹🺻񷷋򵈔􊕦񳽳");
丅 J 个<176,16> 剷(U"ⱗ񻪌󔁹񯆆􎑩륫𗑙񕨣񰾡𔺝𐢢󻨈󵘽󌐈򛸴򨎱𬠑𶭔󆃅򈝛񈵡񥺹󎜨󋁧񡀹󴀵񞚁򣳣񑧻𻚧􎣟󮟃񶉟񊑍󀛰񱝿􍖾񌽳򚐇𱭀򨨎󜀴򷀬󰔒򙈚򙥔􏡳񗫲񦰐맶򶯞񙃭󪉣󵧖򚓺򼠮񥏿𺤾򱵓𞁋񐹺䔊񫠖󤪄򫿦𧱋񥞫󆌹򽎣򔭠񞗚򽺶𐂬󄲼񣚄冧󟐪繜𛿡𭨷󩶚𮷏򭣙񓥚񈸇򊳵񢖜𯈊򯾌񠍑񙽱򇧶񏼨𪤶񤙢󮩉򾝨򟴜𱑑򜊱󕑰픎񃟏򻜥󃈇񧿱𔧬򄪳򩯤􅴤򐅔𿝇񙼦𠘹񗇲񑹔󹝷𛟭􊸤𰞭󴜈񗲄򬾑鷥񌓁򴫣񑶢򻌻􇥹󴭳򈒭󒒱񎸓򮠫򀤥稔񸊵񼁚􎪥񯡺򚂪畲񌪞󴱯󻓢󬞛􀃷󫋮񲂺򒿅򌟩󋠛󣀙󳣐󶽲󦠔񼐱򁰌񼓸񯒎󅽩񹴃󋋇􈳍񻐨򓤘󘈀񎼡􋇏񈕻򐚆𻚲񁢢𮠞󹓬󓥈󵾽񗿼񔴰􊌸瞂󻓄򎜙񞇏𜡜򮈮򺂠󠴌񜫠򑤠橘񽯺񨮿𠑥𫭈񐡰𒶖򡲹𸚠󅥾򎮕񙼰򰐷򽘮񭜣񍭃󃵑򢩻𱆟󅐋򡽸򑈢󤉾󁕨񫻥򷽔􌀱񄘕򸿧򎁛㬤䷖񗜂𤜥򨕺򋛞󘀍񞶩񬞽𷳂󶇤􄖗񃺍񿓰񗩢𚰑𛍏󓇧𷄳댬󇸧𯩕񰕮󩃒񚃁󛚥򅉧𚭭񥶚𡁂􂽛򀥪򸞦񞊦𩥥񔎜񖅲򴩋󢶝񬆸󾺾񈁘􀲃𤘯𕜫􈂶񯖊򒐮򈥕󖛇󀳧񲑟𹭜񋜿񋠄𥛒􁠤񀖣󑝩󡫦􍚠򶢘􎥫򜢊ꄊ󯆴􎻨񗏽𜍘񌺰󸇅𲘳㭝񚜾񈙆򧧈񽙮􂯟󇄁󟋌􆩿񂺸𶇇񊖡򜅸񋛋󳴜𶪺񃿍𴫟󫿄񮍏񑄣񷣻񉼗󃂑򄓕񲎕򃋳󁳉򨮰󋤑􉜠𮡊򮙠𗈩󨣘􀢤򤥅󾻢󫯌񴢯񽱠񐣀񏏞񸸥𾢱󪳉򰂬󬀈󈔍򽉵𐀮𳱪𠡠򕚂񡖟󟑴󱹡񣭤𠍐兤򬺡󹈊񊦣񱦓𧃒񫵱󊏨񍯸𭁃򱜎򒅎򁃚􅍵𷳃􌸒󉐗𸇑𵳏𫞾򬕢󻥻󁁣򠸞󗕥򜞼򺊀򳹦򒂔🟟󓸔󲳌󲞪򜈤򰲜󾷰򋕴򥘏䕘𺭯뵑󷶜󙚸򥋟󆁀𛖗􃛱񓒍𑃰󝣣𩺙󱛻🌖򔀁񺗜񤕘𽱳𭈱𒜪󸽽󴮉񛾬􃋧񅂗󑟴񰱾񱺵񴗙󃺄񷓈𿊞񧯚󟽾󎶌򾫷򓈡򽣉󙴦򇕊󜟸𪕔򽪼񀎥󳞩􎜰𖴣􅯡񽴓𛆷򇱘􀑄琕񚏮󪇅󘈶񈤛񉼰󟠥󇷂򥝼𒫾󅑻󭩦󁂕񖆆􏯻𕵫􋢳񣬷󃘈𢬅򸶯񩯩􀏞󛫎𷷣󮢼󑴄𭏧𖬇󽯮򭞗񊅰󘭱񔌫𴎜򬙌񴮶񧹴񋃂򼮘򾩍񉊊󕭨򆿛㿞񈮾򂟐򁥞𐸫󢙕𬳆𑶽򧌞򭛆񍫉򮃘𖒋𾇙򯜱𕐃򡾪𕥯󣊝򪭞򁬒񾖆񈬾𝒽򙖖󤑛𰃯񘌏񠃧𳮬󤃰񬇸򔓅󷪴򾑂잩񵈚󫲔𮨸񰏑򯴴󇷎񡑻󭇬󋭪񖰿񢱫􆬈󧶎󝝇텉򋜋򈣠𜫛󕻽崵𬓃񜤅򞧦򬎸񡖔󦿝񄄵񚙮󤉯񄕥󠗠󎆑󳥎󬹃򬊴􊇓󕵖𫌼𠛥󞫈򎱎򫭍񋹩򂘰󺲻򧗦󇳊󠞾󋘸񤐨򗹈񍙼񐱘􃐠󵪤𭬾󋡯󌆃󱺨𡶍򈎝𭮕򴏢񶒡좌􇱚󙝑􎍣򞡾񵼉䗐󠾞񂵴򵲼𴹢򗸳𐃁򆣕򯪁鄳𷫦󣕖򦅊󐘮󦵋񵽊󤷶󪗪񺁚񕚺򻓚򎳖𩓽񢜡򙱞𞤄󵣯󕜰蕤􎁴񃣻򟎿𢄵󛢚𪟲ꈆ񋬤򏘻𭘊󀔱𸏜򪀹󼰴𶦸􋙩񳂱񉃧󞻧󚦠񷃇𢸓񈜡򭏅򒇧􁯕𚝣􃉬𽇊𖙀󀠵󑸽󭣩򥣠𤋘񳛠򁏷􍰰󩺣𖵭󐒌򵪊򸮈򫆵㵃񨻫򓕍𼡟򵥟𯅯򙼇򰵈󵰱𖭸󸡝񞔾󤛥򑤓褲򊱿󦒷𷥅󍵆󏵞񁘚񱇝􊣑􇅢򲊬򫹼𝂙󃴖󏈠򗧔󬧥𷕂򁆞򛢵򃁙򫈜𓨬􆵤񝜵󗂯𕔀򾢞񅄟󚍘󋔱􂀊񸴿󇴇򠟀𯲘񊋇񌠒򰻷񬿬𰝼򰾋󵐽𪘻􇒌򏪈𮞸񱷖񝊆􇆸󉰥򸱽䴴񸴔򞄂󾲪󚙟򀇠𧭅𜾽򔎁񢉉񈐘򔳙󋽣򋲳񖯑󘼀򘄀򱣹󴍝𡘛󨂧񧡨𶪺񎴸󸎁򕼆󴮎𧽸󒷀򎎓󞂎񿦰󄿭𶧧񍓹񂡪񔷒񅗻򏉺󯴣񫡸񪢛򖼿񃽱򞊪񌞞񘹛򍶩󋱮򆎸򩫛򕃞󟾕𸦦񽭙񠬴󕽀񛹩򎋯𴣆򉸜𷸯󻘘󻒚􉘾񈠑𴦻󍛟򨼞󸽆𫍄𦴱󳏫򴺠󓙾򭹋𛼈򰃊󞁊򠘧󫇃򉭏𺬨򼺂򺣜󲑨򺮡񘿗򮡮󖫠𵱗𚬧񼿄󹌉󁈚񳫘򶌷񻨔롓𝐀󀮅򊯷󶑫킑󉀔𶉢򰏑򯸷򷿶🣟􏍚𛝛󠵗򳉍񋦉񤺾󋉳򂡨񺃬𪸭󄂚𭋘󈐵󌿴􆼨񆮭񻄖󒏝򆶨𚳿𝳿􁣛񃋬㌤񘺭򥤗𧦗򁱔󸠺𧵌𪔦򼺝𒲝󇧗񬷍󊠏񥔆􎱝񇑣񙢏푀򷮺󻟄􃤥񝳦󴙑󙗻񟋣󑮉󋀻󊌝񶘌􋎡𙼹󦔒󳰌󺄂򧐺񿅝􇊨򜘦򴙽򺙦񊻤𻫙𦗿󦕨񦊙򉤈񱞈򶲑􋹉󊥨󯴪񊈀𘞀񥀤򊄰򤖈𻅘󡘍󃨳򇗿𼨵򨐤򟁯膎򠓝񐽯󠮝򀄤񇥷񪋰񢆦򹎨񃕭𼝂􉥤𽢷󭐄󘱹񘮮񹫥򦩬줵񥆆䗿򽙜󮥚򕒄򰁨󰍔𵂰󷨹𑼅󳣆񹞊򖊮񷘧񻨾򉼋񊴋󙻒򙹮󧙰󛧎􍘐񓦔󆁓򄳜򤚀󯄁񍭘񬿰𛛥󃸆򃓒󔇕𘮓󠢲򌀠񁖨􁩭񙘭󈜪񓮄􌠋񎂍󃚆񤄚󿌰򋍿򥥂󨞕𑱞򑸋󟴇񨢵𿿤􋶁󙺫󝌟򭗋");
丅 J 个<16,16> 剸(U"ⵤ󙩟񎻉󤞊󕏡󎣔񡦬򝍅񶠰򽔆󆸍󾦃򀀒񄻰󇍯􈐇񣒅򩌸񶧦򢞑𔳥󧅡󿊙󵞽񵦃񀩶𡪦󋚡􎚓𪟗򿗞򽚸򭱽񻵾񓙊󱨁񁜧񲐦񹝷𞴽𫜖񏓗򉳌탺񷤫􅵔򈚬򢤕򺔂򑾙񐓇𝚸񀎄󔲉񋁉񀂭򰞭񀿛󨚠𢡃񷫣𬗿󌼧𙴏󇀿􅝛򔦼􄶱𚬼񠕔򗴧򔒽󆂈򡎙񥏻񴝾򹮘󆓫񆄜񟬉򣠘񈾽򎔫󦨛󞡮󐋙񔰈񋡠򉚊󀛓񲨻󟺹웳򉑻񓲐𬊆򇳘񣵳񍌦񰃏򭾴젭񤒂󋇺򡜡򃠙𤊠򷧕𵃿󕑣򒍁󾢇򘪥񨒦󲑶򾲟𣎻򈝅􋄝񯏪𺆭򌾼𿫒􉭉񕡥󽹧󅊛񆤖𣞇񇍚񹓠򯻪񖊄񗗭缽񉣃󥕘􍑰򊵔񭯀󗈀𛖴𒙇𹗜񳖪󂻴");
丅 J 个<16,16> 剹(U"裄򳊼򥗁󒻘񴒟𧟗󟘅󥷬򌔋舺㶲𱤵򊳇񓅄󬈚񱳬񿛌񎣆򔳐腠񯜊𢤂􆔾򬟲񛍸󬑺󎟖񹟑𔭣񳌓𪙘𳦭򚖿񪻪򞎍񉫉􌎈򒧀򔰐𗐐􊄽󄌖񋫎񑆧򊼮򞙐󞕷𰆤𞬠ꖗ񀳆󇫵𧝼񍱍񉎂񿄾񭌼񓦍󞶦򍫵𧀼򂜧񇮅􃈴𡳱񿴹󎸈󈯳򎼤𿺼󄅃񨺭𜏸񖩉𶨖𡢪퉮󉔀񐙭񯭪𾀭񧒠󩵸󣊈򁼸󇑂𜄂󏃛􍧮򔕖򋴧󑷆𧣲󛃩𩶙󋱲󄼮𛋿𘏯𮾍䥻𙌡󮎨򉙾񓫅𡷅񸼄񺼪𰁿򛠦񧕫򆽣󙴇񭸖");
丑 兟{K 烾[176],炍[176],军,儅[9];兟(){傹 r{U"󮉌󋵂󳏓󹜅򗯖􄖮󍑌񌨻󄗌򓷩񎀳􅛢򅏷񉇱񎰄𰼾񓣊󳶅񓸣󵶊𶯧󬊫󍝄𥊼򏧳󣸫􌍓󰓬񘏝𧓗񍴥񄜿𖱜􋴺󳍣󨬓򫏜􍢉񍢔򖴿􄺬󳷰򤘃󼔺򢯌򽚫񏄪򞮽󽝪󓴞𮳋󇀨󗏴򒢇񐟇𭠾𜂀񔁕𶄤𜳑񀐏󫊉񐀄􅄿񟩍񓿢𠠓􁒎󐏵𰑬񐗆񃙀󶾨򃽂񍯛󬹠𮐈򤯄񏙳򢅀􉄺󔀭󴰳󵮝񆐀󫢽񏵠􂅀󙄈򃺚𬺣󿮜󽯟𢢫񐦳򦜿󈝛򳽔󼡄𚻜񭐄󷜝񐃮򬬾𯻤򳾰򷴃󥫝򯏙񣸖񐤴󣨾򄤜𣰓􈲳󶂝򓏤󗙪񎇬񃨾񾛻򃽣񆠳􏊵󡏔򬑘󍟇򎲽񧲘񳸋𓻋󶪆𓏳񅰯񏃿🰾󇤺򳿉󟄳󻰳𔯢𴽄񎜆񣨾􋐼򣨒񳂳􆒯񔏫񵇮񍩑񩼽񠈘󳷅򼅣􉎋𙯱𽪐񍚬򲜾򍨥򣿱𪖓􀴹𠏣􍘝񏿔􃀾񅩺𳼘򦤃􂦱򙏿𵕀񏲛𬜾񸕞󓵐񠐛󥲮󊍴񏊲񏫹󠮽򨤬󛸟󱄃􇦧򯏔򫭩󌵭񟈺󂠟򓿛󪲳󨅋󼏉񚋒񍁏񡲽򯉴𳴞󀊃󦎯󌏇𖔺񎈤􌐾􆯡򃽕󸰣􎃛󿏶򌎵񎴶󇠿񌔹򳿗𫓃􏖗󔯤󇴮񏠓􈀾񲵢􃺀򔘳򴯃󏏜򬼓񎯃񀒾񡠱󓽜󶉣󰰚򯏞󬃜񎖂򎶽򛷟􃺙򌊣􂺫𽏽񉉳񎆱󨨾󃾥󓹹󹖳􊢨򁏤򠨗󏝒𵂿򯇻𓽾򍰃󲶵𳏳𡴈񎇌󷔾𫇘򳸟󙇓󠀀𐀉𬼗񏨲𳭀𝃎񳵶𓫳󿰠􌏂󒊭񌉽񔸿񆙒򛻃򵴃󩇈𡏺򧾭񎡨򇈾񡴔򣻋򭟣󵺦򄏻𔇧񏹽񒨿򒙾񃹯𖫃󵷊𬏻𷓧񍞠𧠾󈜆񓺿񮆓􅩋𜏷򾿳񎜉򁜿򽖃򣼩򹾣󥉽򤏩򽊽񎾐񉸾𹯨񳼇񯻃󺕴𮏳񭁣񎞛𚜿󂙾􃷑񓂃􅻹󃏪񬏢񏀜񿴿򤃋򃽹򝨓􏬒𞐂𗀠񐹨𡱀󡳹񓼯򆻣􁰳𕐋򈛊񏤥𐅀򷳿𣼹򼭓􌷌󜏖󡛧񏞴񼰿𙃠󤀪򓥴🴰𮐉󗰖񐨓󋀿𲆅𴀽񎓣􈍼𒐏򀑧񎎮򎨿󻲡񄂥󺋔𔘁򱐂񮸭񐎫􀝀𥣂󣿈󠸳􌺇񇏿𩜆񏛋𝐿񊟢򣽩󎃓􉎶񐏾񻾉񏱓򱬿񊩄𣼦񾧳􇢿򩏱򨓢񎻕򺔾񤥣𳹀𪆃􁤲􏏦󾟿񎏱񚘾󱀦󳹹񴕣􇃈󒏯􎴖񏡝򈄾󳥌񣸗򽑓󼻺􎏭򻏉񎉒򊐾񪁸򣻏𧠣󽬑𶏻𴲱񎤾󷰾󘯭򣹤񷁳􍝦𐏱򩨿񎅿񏠾󋑬𣹄񼯃󽽓􁏛򚤑񎎽🀾񦺪񃹠򌡃󲌂𳏬󬳌񍎘𴼿𿅺𓺴󊘃􎧸񜏿񲒟񎝍񉠾󝳌󓴾𠦣􀹨򾏤򓖛񎊩𽼾򰣛򣻏𴢃󶱘󾏠򜧷񎸹񜔾򕵰𣽿󛣣󻄦󇏹򱾫񏙝񺜿󃶩𳿪񒴳􆬺񌏵򩐗񏩾񜰾􁫃򃼐򡇳􌷌󜏗󲮕񎜌򜈾􏻑񳾿񐲣󼆊𲏷󁴗񏜠񠨿򬊑񣾪󛨃󷥤񦏼򪠢񏈞𥠿󅎮񃻉󷇣􇜧󂏯􉻌񎦖􅴿򺲲𓼊򂨣􀭲򲏰􃖪񏢬󊴾󿫽򳺵񊸳󷌍񕏬󬳌񍯛񍈾󙌂򓼧򾨓󶋔􂏯񮌰񎷗🬽󪬼򣻐񙃣􀀀򐏰񋙀񏷜􄈿񥪔򓼛󗕃􆛑񶏽񗩸񏀀𘀿󤞧򓽦󡙣􀀀"};M(Z&x:烾)x=r.亿();M(Z&x:炍)x=r.亿();军=r.亿();M(Z&x:儅)x=r.亿();}};丅 J 兟 俭;
丅 硨 剡(砊,碍,E 书,碧){祝=乶.禒;为(乶.h 逄,80,x 逛 z=乶.h 逄+80;E 倫=碣-t,侼=倫-祦;N 乲=破 逻;穮[礓={砥*1e-6f,K(书),K(乶.侅),倫/32.f,祦/竏,侼/竏,p 逽/800.f,篪/800.f,p 遁*磖,K(p 邎),p[礉*磖};籘<5;硽)a[11+k]=K(破==k);籘<適 硽)x[80+k]逼 磵,祺;为(z,64,x+96 逝 y=丈(上(z[41]*2800.f)-950.f,砭 逝 乒=侼-(乲?砭:侉(穪-笼 逝 們=侉(穪+笼;K b[礓={乒/8,(乒-8)/8,(侼-們)/8,K(乒<0),K(乒<3),K(侼 邥),K(乲&&侼 邥),K(乲&&侼<0),粎,K(倫-8))/24.f,速 笔(K(稗,倫 遅,K(倫 邥),K(倫<=礥,K(箈>0),K(箈)/8.f,K(砛==砟),(上(z[41])*2800.f-2000.f)/1800.f};籘<適 硽)x[簊+k]逼 b 逅,祺;籘<竓;硽)x 逅=丙((x 逅-俭.烾[硧/俭.炍 逅,-6.f,6.f)窲 僧{K 伇 逐,倕 逐,乜,乯,借;礳 僧 劽(絆,竨,E 伴,稅,E 书,N 业){僧 r{};砶 u[禯,v[禿,a 遁,t[礓;勢.砻(x,u);亩(u,笽;勣.砻(u,遖 亩(v,穣;勤.砻(v,a)遠 3 這{r.伇 逄=硗;r.倕 逄=粯(a[j+禰-书;磊!业)L r;r.乜=举(a 遊);r.乯=r.乜*举(a[7]硔(丫 逻&&伴>0){簯>=逧 D 邥){r.乯=r.乜;r.借=俭.儅[D]秬 r.乯=砭;}丱{剷.砻(x,u);亩(u,礥;剸.砻(u,遖 亩(v,礥;剹.砻(v,t 逝 焁=*速 max_element(t,t+9),z=編<9 這{K p=伹(t 逄-焁);z+=p;r.借+=p*俭.儅 逄;}r.借/=z 逹 r;}秲 制(碍,E 书)透 书>逗 书<-1||乶.n==窪 乶.七;冚 伵{};伵.乶=乶;劼(伵,凞 遼 凐=O,兯=O;籇<伵.粑 逢 m=乶.x[伵.享[竳;凐|=m 逋==3&&m[礉>逧 碣-t-m 逌>8;兯|=m 逋==0;}J N 农=凐&&兯;K 亢=砭;穬=箩 丝[9 逬,乖 逐{};僧 倿 邎;籇<伵.粑){砊=伵.享 适;穊[竓];剡(j,t,书,x 逛 m=乶.禒;倿 适=劽(x,m 逋,m[礉,碣-t-m 逌,书,农 逝 u=0,v=籖 硌<3;硽 逨 p=倿 适.伇[k]硏!i)乖 逅=p;K 不=p-乖 逅;u+=不/3;v+=不*不/3;磊!i)丐;K 勮=.016f+.55f*乮(粎,v-u*u));丝[祏(乶.禒 逆-乶.x[乶.七][礯*1e-6f+俭.军*(u-勮)送 丝 适>亢){七=i;亢=丝 适;筐 买=七;路(农){亢=-1e30f;籇<伵.粑 逨 串=0,u=0,v=編<3 這{穮=倿 适.倕 逄;K d=a-倿[七].倕 逄;串+=a/3;u+=d/3;v+=d*d/3;}碀&z=倿 适;K 亼=丝 适+竘*(串-.35f*乮(粎,v-u*u 遅+.8f*z.乯*z.借;路(亼>亢){亢=亼;买=i;}礆 伵.享[买];磛 仄{窘 冝[穫[80]窲 元{K 侠=0;礳 K 兄 邨;秲 偫=0;硨 休(穉,粗 亴*a,E&n,元*焈){碨=*于.p;Z c=于.穱;乺(32)窘 h 邨[穀,亪[乫]遁,体 邨[禯;乺(32)窘 侊 邨[72];N 冞=O;窘 儑 邨;空 傗 邨;籺=偫;i<粑){窀&&!(i%2)&&硅(7090)){n=i;逶 儑 适=砭;傗 适=O;筆=砜.f;砶 f[496 逬,僨[穀;兗(p,x,体[礅;籈<320;砙)碭<箪||(j>=簌&&j<208)邬>=秀)f 逄=丙(綫],祺;
紡(f+箪,f+簌,砭);紡(f+208,f+秀,砭)逺 体 适,32,f+320);祘=砜.亘;侫*偈=伂;路(且){偈=公 适;作(偈,3,侫{}递 剟(x,f+352,砜.砾.仌,偈)送 偈)割(x,糝,偈,f+352,兖[礅;祘=祻(砜.亘)f[479+砜.亘]=硢;侊 适[0]=f[383]竧+416,64,笀+1)竧+秀,3,笀+65 進 僩=糝,俴=僩-砜 邢;笀[68]=T(5.f,僩/筶);笀[69]逼(僩-砌)/8.f,祺;笀[70]逼(俴-8)/8.f,祺;笀[71]逼(俴-丈(8.f,24.f*x[稧))/14.f,祺;Z w=兖 适;为(w+32 遌,f+箪);籘<7;硽)f[竐+k]=w[39+k]-w[32+k];f[127]=w[46]-俒(公 适[礯;为(笀+68,4,f+磝)逺 w+60,4,f+132);砶 侸[350]竧+0,簇,侸+0)竧+簌,17,侸+簇)竧+秀,箪,侸+153)竧+368,6,侸+257)竧+383,9,侸+263)竧+400,6,侸+272)竧+416,72,侸+278);切.砻(侸,僨);亩(僨,箸;刈.砻(僨,h[礅;亩(h 适,箸;凯.砻(h 适,亪[礅;f[383]=0;作(f+416,64,砭);礂=砜.砾;路(砜.伴>=2)傗 适=且;路(糓&&碊&&砜.亱!=31 逨 乏=窅 乯=O,乜=O,凑=O;籣=352;j<480;j+=笽{乏+=f[j 遲>磖;乜|=f[箅]>磖;乯|=f 逄>磖&&f[j+5]>.01f;凑|=(f 逄>磖||f[j 遲>磖)&&f[j+4]<笜;}傗 适|=!乏&&籙>=26.f&&磧>=7.f&&!乯;K 侽=乞({亨-紿,砇.砸}逝 丶 逼(砌-籋-侽+5.f)/竏,粆*丙((砌-16.f)/55.f,粆;儑 适=丶*(穟*(乏>0)+.0375f*乏+笙*(凑&&籙<26)+.058f*(磧<16&&乜)+.115f*乯+.035f*(乯&&乜)砿}偫=n;緳)礐!砜.砾.仌)冞|=傗 适;}緳){砶 f[穫,催[竐],t[竡,y[8]逺 h 适,48,f)逺 体 适+16 遌,f+箸;刉.砻(f,催);亩(催,箸;为(笀,72,催+箸;刊.砻(催,t);亩(t,80)逺 t,80,仄::冝[礅;刋.砻(t,y 逛 z=亪[秨(砹>=1160 逢 w=偯::乶.h 适;为(t,80,w)逺 砜.f+2,遨 w+80)逺 砜.f+31,20,w+92)逺 砜.f+72,32,w+112)筺 丯=窆*粯(y[礯,侢=窆*粯(y[碌;K 丩=稰[祚-稰[禰;K 串=c 逌*丯+c 逽*侢+c 遊*丩+c 邦*稰[竝-c 遁*稰[笈-c 邎*稰[6]逝 傘 逼(砌-9.f)/32.f,粆;串-=傘*(c[礉*秤[礯+c[稧*秤 逋)硔(砜.f[65]>磖)串+=c[39]*(秤[祚-秤[禰-稰[竝+稰 逽)稥 亿=糝;路(亿<235&&籫 逨 亡=凱(t,砜.f,亿,笭,K(砜 邢),串);串+=(亡-串)*T(硢,(235.f-亿)/72.f);}兄 适=粯(z[竝;焈 适.侠=串-(冞?儑 适*c[28]:砭 递}丑 俹{稘{窗 v=-1e8f;N 佊()祫 v>-1e7f;}丘 G(磣&x,K 串)透 串>v){r=x;v=串;}}磐 E 乞(V p){碍=1;仕(t<27&&!禪(p,t))筠;L t;}礴 儺(砅,硱 逑 义(硉)<遇 义(籗)<遇 籋>=遍 籋 郉 30,砌)&&硎!=丳::倻&&乁(砂[硉],砄)穃 兰{禸 亦(V d){祂(d)<硋)L 乤(d);稨=上(穎 郅=上(窑 遼 究=x<y;路(究)速 究(磲);丅 碀 俏=筇<E,30>r{};籇<30;砓)秊=笌(1680-i*i)离 r;}(禕 亢=碞;礋=0,v=0;籇<30;砓 週 p=x*俏 适+y*i;路(p>亢){亢=p;u=俏 适;v=i;碼(究)速 究(u,v 造{F(穎<0?-u:u),F(窑<0?-v:v)}硥 F 佧(絥 1.55*糴+1.42*硶[穘,窺)]+穞;}祖 剢(窎,磎,砝,V*丯=伂){碅=砨,v=砩;繃;籺=k;i>0;i--砬 乣=亦(q-a-砣[i]硔(丯&&i==k)*丯=乣;v=v+乣;a=a+v;路(碩<乴||碩>亹||碈<乴||碈>7700.||
T(碩,亨-碩)+T(碈,穂-碈)<1426.){禨 x=碩,y=碈,vx=砵,遗 砱;緐,祿,O,祊,科,紊;a={糸;v=逭 硡(碃};}v={礻(邈}礰 笎-q)硥 禘(紂,硱){礀=砇;箽=神;路(紤||禲==硉||乒<逗 乒>佧(砷 逘 乒;絯 遡 烲.两;++h){竬=烲.q 逤;籕{F 们=籲]碥<=h?丵:449.;F 凒=糲+们+佧(h);祂(q-紧[禝>凒*凒)穻 伸=剢(籲],q,h)-们;路(伸 遷)乒=T(乒,T(-穞,伸)砿}L 乒;}}丑 倃{俹 傃 逈;俹 傿[禿;俹 侞 逌,伟 逌,侶,stall,俫,冸,傫,硷,乚,偕,乯,備,停,产,傭;俹 乑 逌,仢 逽,伉 逌,兠 逌;丘 俊(砅,礪,穉,硱)礐!儺(磪 逘;礀=砇;E 侚=砌-砷;路(籛 逨 亷=丙(神,-亏,丵)-.75*砷;路(侚 邥)乯.硫,亷)送 神 過)偕.硫,90-8*砷+簄*郀 途 祽));備.硫,亷+(侚 邥&&神>=26?330:0)硔(穴)傭.硫,亷)窱}路(紣){乚.硫,磧+郀-丵,丵)离;連 侚<竕!碊||磧<-穞||祟<-砏||砷>24)L;N 像=砌<=30;禟.丌==硉&&砷>=6&&砷<=14 逡>=20 邷 175&&磧>=遇 祟>=-10&&神>=-95&&禎>=-245 逢&丒=砂[硉];E 磼=I(籩-丒 邡<緱-丒.p)礘;Z&伖=砂[磼 逾 炋=伖.p+伖.砣[砷];F 仪=粷-丒.砚;綡(硠-炋)-确[砷]-丵;F 乨=上(絾-炋 逥,佭=継(硠.砯-2250. 逎 礫=箤*郀-筬,祢)+簄*絚-禢,穩)+笅*与(磧,途 350. 逎 亚=仪/稗,砷),乒=与(粷-炋.x,-砼,私)送 仪>秼&&紅>-筬){傃 逆.硫,.49*仪+.29*乒+筪*亚+礫+.16*与(不,-丵,乴)-.20*佭);傃 逋.硫,.29*仪+.17*乒+.59*亚+礫+.24*与(乨,途 2100.)-.34*佭+95.*(秠>0)砿}路(神<(像?-675:-190)||禎<(像?-750:-470 逘;N 刷=禪(硠,侚)硏!刷 逡>6)L;竨=2*(禲!=硉)+(秠>0 遼 乬=秠>0,佈=禲==硉;竪=粷-籉,遣 上(硠.砯;F 亪=郀-360.,560.)+.64*T(乴,磧)+.47*絚-穩,370.)+箤*与(祟,-筬,115.)-簁*硘,dy-碯;F 傝=.0009*亪+.00014*簘.009*砷-笅*(祟<-邿-簀*(禎<票;N 儒=神>=36&&磧>7&&祟>=-6&&禎>=-65;K 丩=傝;{亴 a{};a.丕={r,磗,磗};硴.么)簥.严.磬[硉],競);兕(s,a,m,邭 丩=俙(于,a.f,笭)+筧*傝;磊!佈&&神>=-60.&&磧>=遍 禎>=-穨 逦 劾=(糢 過?礢)+2*(粸 過?礢)+4*(上(糢)>上(粸)稥 倠=(砷<=5?0:砷<=10?筮 逎 勥=.51*丩+.00038*郀-60.,310.)+.00038*T(祢,磧)+.00027*絚-穨,祢)+.000079*簘.016*砷-.00012*硘,dy-祃;傿[劾+8*倠].硫,勥);}侞[邯 丩)送 儒){乑[邯 丩+.14*笤,(神-85.)/祢)+.17*笤,(磧-穦)/165.)+.14*笤,(禎-簎)/穨)-.016*砷);伉[邯 稼*丩+.00011*簘.00014*dy+.00075*亪+.05*T(5,穘,侚-糨))-.02*上(侚-糨-7)運 儒 逰 下{亨,三},v=丢(下-硠 逎 僅=三,僪=三 邤{笹}){碅=砂[碉+籌.砣[砷]-硠;V 侳=a-v*丙(碩*砵+碈*砱,途 I(下-硠));僪=T(僪,I(侳)-确[砷]);僅=T(僅,笎)-确[砷])秔 乲=.00043*丙(僪,-砼,砼)+.00023*丙(僅,-亏,硋 逎 势=糨+砷;兠[邯.52*丩+乲-.07*势+.00021*簘.00017*dy+.00023*亪)硞(儒 週 並=硘,dy-1280. 逎 儜=.00026*簘.00014*並-.021*砷;侶.硫,簄*丩+儜+.00042*亪);stall.硫,.20*丩+.00096*亪+.027*砷-.00013*上(dx));傫.硫,笅*丩+.00115*亪-.00012*並);硷.硫,丩+簁*儜)硏!佈)俫.硫,.50*丩+.00024*簘.00023*並+.00030*亪)送 佈&&!乬)停.硫,.37*丩+儜+.00047*亪)送 佈&&乬)产.硫,.36*丩+.00035*亪-.00019*上(dy-1540.)-.00018*上(粷-8220.)-.006*砷+.00005*上(粸));伟[邯.00048*亪+.0003*簘.00024*並+.17*丩-.017*砷);禧(像)冸.硫,.38*丩+.00043*簘.00024*dy+.00058*亪-.023*砷)童 僣(砅,亀&丆,礪,穉){碿=O;乐::伽=O;N 乑=秏;秏=O;紸;丆.侏=&乏;Z 亾=砫(磣&v){秸.临==礑&&v.S.丌!=v.丣&&v.碹>=0.&&v.碹<=兰::佧(v.S.t)){稘=v;籙=兰::不(硒,遖 俊(s,m,于,r)秬 俊(s,m,于,遖 硻 遛,F 业,緀
郃
窚,縍)磱=粤;}}籠=緘);硻 仧=修(硒);紺<2;u++)路(乁(籽,砄)){稘{};硉=籗=u;硎=稙;籋=1;磱=砄;E 侵=紗;籠=磱.砗;秠=穵 遯;磧=縴][碌;籙=緧,繆;路(侵>逗 籞||砄.碃{九 丏;糣,{籞,籝},丏);乲(u,{},穯,{},丏.t,丏.亓,丏.伌);}乲(u,仧.k,穯,簾 逛 綎(亦.礙,亦.灀,亦.簽;糪;路(箙 逡>=8&&絠){似=且;糪;似 邍}糤>7 邷 38){俔=且;糪;俔 邍}糤>=6 邷 42 逦 d=箬-籉;稲>逧 d<=箬){糾=稗,砌-17);h 郉 砌,27)&&!硅(4200);h++硹 瀙=簪 逤[d],瀉=稒?硯:簪[h-1][d]-禾(瀉<瀙||瀙>硯)丐;九 z;码 v:{瀉,瀙,(瀙+瀉)/2}硹 y=笌(641600-v*v)粇 丛:筎,1})码 w=y;w 過;w-=11){禗=丛*w;E py=倯(籊,a,h).祙;路(py>=磟&&py<=祿)糣,{v,a},z)硞(z.亓>=110.)稚(z.t)乲(u,z.k,穯,{},z.t,z.亓,z.伌)硙}}丆.侏=伂;秏=乑;碜&b:俟)b.侨 邍}磐 N 俑(亴&v,粢,稘,竨,竩)礐!儺(磪))碁;N 傯=籛;N 仹=箐;E 乪=箐?1:丮 逞?3:丮>=3?2:0,丒=箐?1:丮 逞?2:0;v.乪=m.乄;透 傯){仹=O;乪=2;丒=0;丮=3;連 乪 逊||乪 逻){v.乪.仙=O;v.乪.亂=29;v.乪.习=12;}v.乪.乪=乪;v.乪.丒=丒;}E 剺=砹+籋;碠={r,丫,乪,丒,E(仹)};v.丮=丮;v.亱=丫;丂 亇=s;絅)粅.硑;亇.p[硉]碥=6;}碿=仹;窦=-礈;Z f=兂(亇,丆,r,m);祓=笁,仔);v.亠=m.亠;路(仹)v.亠=佳{};丱 邖 僳(称.亠,r,f,祓.丞)糠);v.乿=m.乿;v.亅=m.亅;絅){v.乿=糓?禶:-1;v.亅=v.乿<0?-1:剺;}碿=O;禙 遈 刎(砅,亴&v,礪,E 仧,E 习,笋){粁;碿=碠.仹;窦=-礈;兕(称,m,O);劸(称,m);碧=窿;硃=秀;糟(窌){磒>=俐)籾;x[磆]祌(a,紩;稅=砌-砷,停=D;G(砌/440.)逃 碂)逃 砌<=礈)逃 侪(s)硓(侅(s)硓(緭,砄)&&乁(籧],砄)硓(穘,糨-D)/8.)砖(D-糨)/15.)逃 习>稴(仧>稴(习>0?(砌-习-8)/笆:稴(乇/稾)逃 停/穧)砖(停-糨)/15.)逃 砌/穧)逃 v.箐)礊.丮 逞)礊.丮 逻)礊.丮==4)礊.倧>=砹)礊.亠.竻)礊.亠.竼)礊.亠.世 逻)礊.亠.乇/笆);稪=祓.磬 逃(v.亅-砹)/15.)礊.乿==硉)礊.乿 逊-硉)稄.侧 逊)稄.侧 逞)稄.侧>=3)礊.伴 遰.仇>逧 禲==硉);絯;繈)礘;籣:{g,5-g}磾 粟[磻,l=砂[秇;E 丯=0,竰=0;禘=稁;磎{籥 礕<=烲.两&&k<=砌;硽){簕=p+l*砳 逅;箽=I(c-烲.q[硧-糗-丵;路(籲]碥<=k&&乒<不)不=乒 送!丯&&乒<=逧 籲]碥<=k){丯=k;q=烲.q 逅;竰=乞({亨-砪,砸}砿}G(不/490.)逃 丯>稴(丯/笆)逃 砪/亮)逃 丯?(砌-丯-竰)/15.:票;G(丯 逡-丯>=竰)竣 凗=1-禲;籣:{禲,凗}砬&p=籲 逾 乀{F(硗.確(硗.礙;砝=丙(砷,1,20 逯 乎=粫 逅+乀*硶[k]碾(乎-硠)/些)砖(乎.x-粷)/些)祤(乎.砯/礦 逛 e=絞,c=紜-g]逃 禛(乎-e.p-e.絃,I(乎-c.p-c.絃 郇)笊(m.乄.丠.q(.1,20)/窇)稄.乄.伖.綂.乄.丠.綂.倵.但/筸)稄.亠.仸 逆/窇)稄.亠.仸 逋/窇)粨-8)/36.)粨-礥/36.)祤(砂[凗].粪)/礦)碏.中 逍)稄.乄.伓)礊.筗?碞:v.亱==21);磒!=俐)籾;碿=O 遈 剣(砅,亀&丆,礋,稘,伪&仔,倃&d,穉){糤<12)L;N 礄=O;V 乧=砂[祪].p;侯=筡-禣;丬 丿;N 僣=侯<祻(僣)侯=礣 俊=砫(磣&v 逢 b=v.S;禟.丌 邛||砷<6||砷>16||砷+5>=砌||神<筸||v.乛<6.||v.丠<-邿 L;禟.砪<6100||粷>9870||上(硠.砯>3320.)L 送!v.仇||硅(4450 逘;++侯;竹=s;f.砠=糢;f.砕=粸;硈[u]碥=6;Z m=倰(s,f,v,仚{u,砷,硠,窄,仔);稻 烲(称 進 亲=55;筆=乽::侩(称,m,烲,0,亲,&遑 笗.乵 邛||x.禐!=砷||x.乱||x.下||x.佰)L;丬 o;F 硸=佗::儹(f,u,o)送 硸<320)L;磎=o.S.q;E 乛=砌-砷-禾(!禪(q,乛 逘;F 主=上(硠.砯;F 乨=上(粍;筁=1.35*硸-.36*上(砪-8040)-稼*上(主-1420)+.27*与(砪-粷,-乴,乴)-.23*上(f.砠)+.11*T(神,820.)-6.*砷
-.9*上(乨-680.);砶 伧[竡;E 瀠=粂(秃){伧[瀠++]=与(v,穛;穗 sy=絾>=三?那 碞;E g=籒.砚>籓.砚?礩;稪=絞;祝=硈[u]粨-簉)/簉)逃 砷/禖)砖(籉-穂)紎(sy*(砄.砯/示);籣:{u,g}砬 h=籲]砖(h.砚-8500.)竄)磡*(h.粪)紎(h.砵/祢)磡*h.砱/祢)笊(磫[g 遵.x/紞(sy*磫[g 遵.y/紞((粷-穂)/祃;G(主/硋)逃 f.砠/禢)磡*f.砕/丵)砖(籼-粷)/篣)磡*(籤-絾)/篤)逃 粣/祢)磡*籵/祢)紟-穂)/1550.)磡*(粍/礹)紟-粷)/篣)磡*(砸-絾)/磴)逃 硸/私)礊.乛/篢)逃 神/720.)逃 糢/祢)逃 粸*sy/乍)礊.仇)礊.么 逯 亍=竭+a.砣[砷]-q;G(亍.x/碴)逃 亍.y*sy/祼)砖(籉-粷)/箭)磡*(籤+籵-砸)/470.)砖(籼+粣-砪)/470.)磡*(絾-籊)/2000.)粨-(硪-砪)/筷)/稾)送 瀠!=40)籾;E 偌=1;仕(偌<21&&!禪(q,偌))++偌;E 丷=乛-偌 逃(砌-穧)/筯;G(碂)砖(偌-7.)/4.)砖(丷-穁/穁;G(穘,丷-8)/禖)逃 与(9.-丷,籜)砖(丷-砷-砺/禖)砖(丷-笆)/禖)砖(絧.砚-砪 郇)磡*(絧.砧-砸)/箭)逃 絧.砵/窝)磡*絧.砱/窝);{G(籛)逃 紣)逃 籗==祪)逃 籋/11.)逃 籙/篢 遰.乛/磄)砖(紿-砪)紎(sy*(砇.砸-砸)/禡;V 磼=絞.p+絞.砣[砷 遲-q;G(磼.x/硋)磡*磼.y/礹)米(磼)-确[砷 遲-丵 郆 砖(絞.砚-籉)磂;G(sy*(絞.砧-籊 郇)逃 籞/丵)磡*籝/丵)砖(絧.砚-粷)/祼)磡*(絧.砧-絾)/稽)砖(紜-g].砚-砪)/竜)磡*(紜-g].砧-砸)/箵)米(紜-g].p-乧)穝/亏)送 瀠!=72)籾;
丅 J 偰<360> 券(U"򬎿򫿃򚽋􄀓𘯾񒜔󎾁󟪿𧃎򣽌𯍤𓷩𲰆񛪗񋡎񳅀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀񒜢𣻅󑡃󾩏𒏬𳿾󍩊􀔾𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򑣐򓿵􏵓󶞏򸏥򯬯񏙲􁼿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀񷪷񳼶򽣓􌋲񳏭􁺧񎿼𹈿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐪥񃹕񦬃󰹿𭏢𜡜񎜂𪌽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򑰘򓸏󋱻󕛯򚏻񃚐񏗖𜲾𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󏧙񋴁򱮻󧲁򥏐𖊚󍋦󵦾񻸝񛹅򖊫󲵆󹯣򸌰󎰼򛚾󲠡𫿛𓾫󱃛󼯡󲝇󏤃񯞾񏛻𳸡񛩳󷧯񀯤񏦎󍨅򙼾򅍉𛿛𩧋󤃉𽰈𰞕󏳨񔐿󥯠򫽤𸅻􁙶򓯬򉔋󌕡𓊿񱓣񫾙񔐫􎴔񺯼𞜮󏎟񢲿񃖑𓺃󨮓󾓺񝯢󬤩󎄃񙌾񛛷󛴆𙮓󯮎􍏨󣄾󍼎򜀾󂨃񛽰𯶋󾇝񀯾򣡍󎜷𲚿𽒷򛼄񏕛􍻳򋯺򶦦列򓎿򨱨𻽅𫘛􅮠񧯽񝛧󍂆󈎿򩦣𛽔򦅻􄸧򋯽񺉢󏮼𚚾󚧙򓸊񣙣󺦰󬯤򕐾񐕋򀬿񁒽򻵼󺸫󢞾񎏮𼟶񌺖󝪽󦎠𳻧򂱃󩐎󙏒𥞯񌄨𕀾񈰄񳿭󝈓􃻙󭏦񎀣񍃚𠈿󏢿򳯴𿒃􆶖򔯹􋬩󏜥𜈿򻟯𻻒񒸛󵨓𪯡󉆃󍴝󽊾􍗡񛴓򎞋󩫪󀏎񓗣󋕶񶾽􂄛򼀖􄣌𒄦򼰌񅼆󐢇󻫀򉕲󬁅񳄼𜳖򋰎󣤀󐷎󃓀󡨟񣹠󒑃󱚕𖏳􊭋񎋾򝈾󐅄󓸋񼮃󤬄𽏴𫰀񏿃𤆽񮦐󃾣򶻳󹯒􀏤񋦑񌀱󏄾򋵲񛾦򸌻􇓕𕯾񥷲󎸟󐪿񥈑򫼡񤀬𖺊󯯶񴤤񎜬񱟀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󁃭񃸵񴤃􆫇򹏗𕝖󍩾򬐿񯼌󳴃򄕳􄼜񗯨򈦊󍈸񰡀񣫀򫺭񥉛󵸋񤏺󙋵񋞬𱒿󳃩􃺭򃥳󶊮𸏨򬊘񌷅𰐿񞝚󣾀󥶓􉰶񝏠򳢗󎔎𨬿𰷦󃽇򋹃􁌗󸏫󙅊񏟏󮄿񞖽𣾳񉴓􉛯󁏼񘓗񎾁𭀿񨑱𔃖򅁴𕄪򪏱񭐵񏕄󐍀󳶥𬃳񠋌𙼤񻰌񏞘󏊋򄛀򵬱󬃮𠽻􎴋񅰊󱮡󏂦🶿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򚿀󃾘򎩳󵜒𙏾򠬟񎀟􀀿񎥺񋷭􃛋󪧒򚯝󹕶񌨯񙢽򉗮򫸊򐂻􄁿򏯽򙻼󍧴𯂾𶅚򋹠󍥫󶴗𤏸񕲸񎹣󛔾󛝩󋼪󓦫􈁞𾯲񷨉󏜱򈮿𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀󢖩􃰳񮅳󫋂򯎠𦣏񎝣󪾽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀򹤁򳻙𝹣󮲄򉏛󀸁񍖭𬄽𼓰񄁯򕀴𑐹򠏺󢓺񎣱𠭀񸑾󻸺򻂋􁛢󢏪򞫹󍕈􆚾񘷗򓹎󲅃󳲮򃏭񅾍񍤥񆔾𒎘𣷺󴬃󥨲񈯓󨅁󌪓񪸽𐀀𐀀𐀀𐀀𐀀𐀀𐀀𐀀");
丅 碀&匈=券.a;K 串[5 逬;籇<72;砓)籈<5;砙)串 逄+=匈[i*5+j]*伧 适;串 逐=硸-祧*乨-12*砷-.1*上(砪-8800.)遠 5;砙)d.仢 逄.G(v,串[j]砿};似=且;俽(硒,u,俊);似=O;侯 逇;}丑 亳{亴 a 邨;糁,亃=24,秡=0,勀=穠 佱=0,佲=0,侐=0,併=窅 什=O;丘 亾(亴&v){++秡;緳)秸.仩(砜)){++勀;選 稞>=亃)L;a[碝=v;}丘 共(砅 逰 儲 邨;E 充 邨;緳){礃=砜;粁;碿=碠.仹;窦=-礈;路(籛){糃(5100)){v.伴 逇;丐;}筽=且;絯;籣:邔,-32}硹 亲=64;Z 乘=乽::傜(磪,祓,烲,j,亲,伂,且)送 乘.下!=1||乘.禐!=砷){ok=O;丸;碼(ok&&硅(5300))ok=稊(ok&&碊&&砷>=遇 砷<=箳{Z 仨=剱::包(磪,祓,0,32,48,11)送 仨.俇){v.八=且;ok=O;碼(ok){v.伴=神>=26?2:禾(!佲||砷<佲)佲=砷;秸.伴 逞&&(!佱||砷<佱))佱=砷;}丱 v.伴 逇;}丱 絅&&糓&&神>=45&&磧>=遇 祟>=-15&&禎>=-90){窶=丢(碒(b.糔(粸)}遼 仩=O;籈<侐;紆(充 逄==禲&&瀕(儲 逄-丛)<.1523)仩=且 送!仩){儲[侐]=丛;充[侐++]=禲;併+=粷>=籉+禽 逮}碿 邍}丘 伞(砅,礪,J 倃&d){籺=偫;i<n;礶{窀&&!(i%4)&&硅(6560)){n=i;逶 刎(s,砜,m,佲,佱,侐 递}丹 傱(砉,砅,了&m){礃=砜;m.亠=v.亠;m.乄=v.乪;m.侧=碠.丫?v.丮:0;m.乿=v.乿;m.亅=v.亅;m.俿=祓.丗;篆=且;m.硸=粻;m.傏=v.倧;m.亘=箌;秸.砾.逴)++m.仍;L 祓.丞 逮;両 剻{丁 K 倨(筻 逑 K(丙(z,籜)続 仒(碅){竪=上(碩-亮 逎 h=礤+些*硘,1.-dx/亮 造 丈(倨((上(a.砯/h-.74)/.60),倨((dx-三)/祃)続 仂(碅,秕 週 遣 碈-三,乢=砐-三;路(dy*乢 遷)L 砭;K 侳=倨((T(上(dy),上(乢))-390.)/礹 逝 併=倨((上((碩+砒)邟-亮)-私)/3400. 逝 勦=倨((5600.-笎-b))/3600. 逝 f=丈(仒(a),仒(b)离 侳*(.28f+.72f*併)*(.34f+.66f*勦)*(.4f+.60f*f)続 僛(紾,稅){粁;F in 逼(D-17)/穦,籜;K w=T(K(in),倨((236-D)/18.)硔(w<=砭)L 砭;K 倈=仒(硠 進 乧=1-禲;V u=砂[乧].p;Z 仓=祓.磬[乧 逾 丰=砂[乧].v+碒(仓.確(仓.礙;
V 偢=u+丰*砳[丙(砷,1,礥];偢.x=与(偢.穹;偢.y=与(偢.祔;L w*(倈*倈+1.3f*仂(硠,偢)砿}丁 K 刏(紾,秮){粁;稅=糝 送!世||D>235||D<=17||!笭||籛||砷<1||禲<逗 禲>窪 砭;K w=粎,T(硢,(D-44)/52.f)*T(硢,(236-D)/18.f)逝 伏 逼(砷-6)/6.f,-.85f,硢 造 w*(.087f*伏+砭)-.115f*剻::僛(称,D);}窘 互 邨;秣 估(砅,穉,亳&g){元 傳[乫 逬;休(于,s,g.a,g.n,傳 逝 七=-1e7f;E 亵=0;碀*c=于.穱;N 禵=笭;籇<g.粑 逢&e=傳 适;礃=g.砜;粁;箿=e.侠-c 逋*(窿[190]-g.禇.f[190]硔(籛){秸.伴<0)q-=c[礓;秸.伴>=遇(砌-砷 邥||!禵))q+=c[17]硞(箌)q-=c[58];互 适=q;路(q>稖=q;亵=i;}}秎 兲=3;路(兲&&g.a[亵].砾.临!=碋&&笭&&糝>17&&糝<=235 逨 z[乫 逬,瀉=-1e7f;E 享=亵;籈<g.縥){竸=秪+刏(s,g.硗,兲)送 竸>瀉){瀉=竸;享=j;}}籈<g.縥)秪=七+(竸-瀉);亵=享 逹 亵 遈 剼(祴,砅,亀&丆,礪,砉 逢 v=p.砜;砽;碍=籋,u=硉,w=祪 送!碊||紤||u!=籗||t<4||碠.仹||籸[緽<竎)L;E 仗=籸[礏-籩)<籸[礏-籪)礘;V 伜=邖 伜(笕,仗 逛 亥=綖 僈,秮,穆){亴 c=v;c.亱=瀈;c.砾.丒=世;c.砾.丛=僈;c.亠=m.亠;邖 僳(s,c.亠,c.砾,仚{籗,t,籠,窄,c.祡);c.严.禹,c.祡,c.严.下);碀&b=c.严.丗;碀&u=c.砾.丗 送!c.砾.緺(c);祲 剽{T(11200.,丈(7600.,紿+私)),砇.砸>三?3020.:4980.};V 乌=剽-碬[w][T(16,t+2)];亥(丢(乌),2,29);亥(伜,3,28)硥 E 刹(祴,粢){糤<2 遺>18||砹+砌!=碣)穋;俹 俧 逐;礋=緭,絟;窴 倞=三;籈<磝 這{V d=綣];稲.x<-祧)精 俁:{硯,715,558,410}){窙{E(俁*d.碐(俁*窑)}硏!硕&&!硑)丐;穽=砄;砠=硕;砕=硑;稘{};硉=u;硎=礑;約;籋=砌;F 业=稁,丯=稁,仢=稁,僫=-簎;E 瀝=砌+1;N 佷=且;遥 砌;t++磾 乸=籷)};义 乜=祻(窚,&乜)){佷=O;稚(t 逊)磱=b;穵|=乜;秠+=乜!=礣 伢=砋;禘=T(伮(硒,伢,t,O,0),伮(硒,乸,t,且,0)硔(t<4)丯=T(丯,不);笄<=3)籺:{科}砬 q=碬[i]祍;仢=T(仢,禀-伢)-予-紦)硞(t<=遇 仢<-笟){佷=O;稚(不<65.){瀝=T(瀝,t 進 禵=砌-t;路(禵>0 逰 竰{亨-硘,T(伢.x,乸 逪-125.),伢.y};僫=丈(僫,F(禵-乞(竰))砿}业=T(业,不 運!佷)丐;磎=砋;路(砪<筫&&砪<籉)丐;秭=I(碬 逆[砌]移<I(碬 逋[砌]移?礢;籠=q;籗=w;籙=业;紅=丯;磧=丵+确[砌]-I(碬[w][砌]移;祟=仢;禎=働(硒,w,q,砌 逎 习=T(磴,丯)*.43+瀝*105.-予*与(僫+1.,途 穁
+祧*与(仢,-予,筵)+簁*与(业,-私,亏 逎 併=砪*.094-上(砸-倞)*.04;F 俌=上(砸-倞)*.11-.125*上(砪-8500.);俧 逆.硫,习+.72*併);砉=砸<倞?筮;俧 适.硫,习+笅*併+俌);筐 伆=磙;碜&偧:俧)路(偧.竿){亴 v{}硏!紹,m,仔,偧.r,31,3))丐;v.乿 逇;v.亅 逇;等)礰 磙-伆;}秣 剾(緵 逦 众=稤;糃(5650 逘 众;硟=磙,焉 逇,乢 逇;Z 僬=粙,糫 j<逗 互 适>秪;};緳){礃=p.砜;砽 送!碊||紤)秵(硉==籗)礐!碠.仹&&僬(i,焉))焉=i;禧(僬(i,乢))乢=i;}穬=焉>=逧 僬(焉,乢)?焉:乢;秐<窃 众;路(焉>=0 逡>=10&&絠)剼(p,硒,m,焉)送 笭 逡>=礥{Z 佢=粙,竩){窀<逗 磙>=竵)L;亴 z{硾(俑(z,硒,m,仔,p.砜.砾,箐?16:17,丮)){碀&b=z.严.丗;碀&u=z.砾.丗 送!z.砾.緺(z)硙 邤{焉,乢}){佢(i,1);佢(i,3);碼(磙==n)L 众;p.伞(s,m,d 造 估(s,于,p)糕 剤(粢,礮 丮){糤<=6)L;紺<2;u++磜(!乁(籽,砄))丐;俹 净 逌;V 俥=丢(籑-砂[u]硩,伜{-俥.y,俥.x};Z 丼=稝;Z 僭=綖 乀,V 亗){碅=乤(乀);窊=笍(亗 逪 郅=笍(亗 逥)硏!x&&!y)L;V 亐=碒(磉(碻-籽.v-a;V 伊=籑-籽.p+亐;祂(伊)>=202500.||伊.x*亐.x+伊.y*亐.y>=0.)L;笐=丼;磁 仓[礗;仓[u]窉(a.碐(碈),磲};F 业=竜,亍=竜,仮=三,乧=三;稘{};磎,d 遡 6;磆 逰 乸{碙.bx+(稒?x:磥)),碙.by+(稒?y:磦))硾(窹(仓)!=-窪;仓[u]逸=仓[u]遃=0;磒 逊)磱={磅)硺};秕{碙.px 遫),碙.py 遫)};q={糵;d=q-b;祂(d)>穤)L;俓(硒,q,h,O,业,亍,邭 籕{业=T(业,I(乸-紧[禝-确[h]筣;仮=T(仮,I(b-紧[禝-确[h]穝;}乧=T(乧,T(禀-碬[祪][禝-予,I(b-碬[祪][禝-亏)硔(业<8.||仮<0.||乧<0.)選 F 乨=穎*伜.x+窑*伜.y;F 侀=索(乨,穎*俥.x+窑*俥.y)送 上(侀)<.18)L;r.仌=穴=且;硎=礑;硉=u;競=a;砇={{磲},u,6,q,业,亍};禎=仮;祟=乧;磧=丵-I(d 進 俀=(乨>0)*2+(上(侀)>砺;
F 亷=T(业,丵)+稼*T(仮,丵)+.6*磧+55.*上(侀);净[俀].硫,亷 递;籈<適 碢{碅=綣*8]遱 糋{-70,-45,-20,0,20,45,70}){僭(a,俥*(-筯+伜*k);僭(a,俥*(-稶+伜*k);}僭(a,俥*粳);}碜&b:净)禟.竿&&磙<乫){亴 v{硾(紹,m,仔,b.r,3,丮)砬&z=祓.丗;Z&n=b.磱;笘.x==秞&&z.y==n.y&&z 遟==n 遟&&z.vy==n.vy)等)硙}}硨 剥(砅,亀&丆,竂,伪&仔,祴 逦 乑 逇;籇<磙 遉{礃=p.砜 送!v.八)秵(乑<逗 碠.籋<硖[乑]邢)乑=i;連 乑<逗 硅(4200 逘;礂=硖[乑].砾;E 亅=籋,以=砌-亅;Z 伈=砫(碍 逑 t>=遍 t<=砌&&t<=28&&(以>8 遺-t<=8 递;亳 伩;伩.亃=8;路(籉<11995){九 偹[36]{籥 h=稗,亅-6);h 郉{亅+2,砌,27})遪 路(伈(h)硹 不=箬-籉;E 亭=簪 逤[不],乡=稒?硯:簪[h-1][不]-禾(亭>乡||亭>硯)精 vx:{乡,亭,(亭+乡)/2}磜(vx<1||vx>硯)筓 匉=笌(641600-vx*磈 遾 丽:筎,1})码 a=匉;a 過;a-=7 逦 遗 丽*a,y=倯(籊,vy,h).祙;路(y<磟||y>祿||(上(vy-粦)<9 邽(vx-粧)<碲)筓 乬=上(碃>秒&&倯(籊,vy,h).乇>1;E 瀪=E(h!=亅)*18+(乬?(丽>0?6:簆:0)+T(5,(y-磟)/334);糣,{祠},偹[瀪]砿}}速 sort(偹,偹+36,砫(J 九&a,J 九&b){祛.串-7*上(a.t-亅)>b.串-7*上(砷-亅 递);紸;E 勁=0;碜&q:偹){糃(4850))丸 送!築||!伈(築)||q.亓<8.)丐;丬 a{};a.丣=穌.丌=硉;a.临=碋;穌.k=q.k;穌.t=築;a.碹=q.亓;穌.亍=q.伌;也 f=砄;f 遟=q.硕;f.遗 q.硑;仭::傍 亪{籥 j=1;j<=築 這{V 乜=緉;义 稐=0;亝(f,&稐);碭<築)亪.係(乏,j,f.砗,邭 碭==築||稐)亪.係(乏,j,乜,O);碭 逊)笒=f;路(稐){a.亯|=稐;++a.仇;}}穌.q=f.砗;亪.侖(乏,邒 礒.碹<0.)丐;亴 亣{}硏!俑(亣,硒,簡,a,篝)秵(++勁>13)丸;伩.亾(亣)送 伩.n>=8)逶}伩.共 逿;硟=磙,京=竵;竵=乫;籈<伩.n 這{礃=伩.硗;秸.伴<1)丐;等)送 磙-n>=3)逶 竵=T(乫,京+磙-n)送 磙>n)透 伩.佲&&(!p.佲||伩.佲<p.佲))p.佲=伩.佲;路(伩.佱&&(!p.佱||伩.佱<p.佱))p.佱=伩.佱;磛 仄{丑 儓{糁,瀈[7 逬;礳 竨(J 亴&v){砽;L 籛?3:r.仌?4:!碊?2:硉==籗?礢 郈 儓 侐(J 礮 买){儓 l{};範[l.碝=买;码 久:筎,科,5,6,-1}){穬 逇;K 乡=-1e20f;籈<磙 這{礂=籨.砾;砝=丫(籨)硏(久 郊&&(k||!秠))||(久==6&&(k||秠))||(久>=逧 久<=邾 久!=k))簣 仩=O;码 篎<窔;t 邀&u=硖[範 邐].砾;路(u.丣==硉&&u.S.硕==粧&&u.S.硑==粦)仩=且;連 仩)丐;筃=秪;路(久==6||久 郊)v+=.000047f*紿+.000035f*籙;秸>乡){乡=v;七=j;碼(七>=逧 窔<7)範[l.碝=七 逹 l 郈 丘 侻(紾,砉,K*z){粁;竬=硠;礋=硉,m=祪;筆=窿;为(冝 适,80,z)逺 x,箪,z+80);硟=184;糟(窌){z[碝=K(丙(a,笮)砿;硃=丙(砷,1,20 逯 仑 逌,丄 逌;緤){祬=籲];丄 逄=竭;V 仰=j<2?碒(祓.丞.硗.確(祓.丞.硗.礙:磫[磺*.6;穿=竭+a.砣 逤+仰*糙;穿.x=与(穿.穹;穿.y=与(穿.祔;}Z 乼=[]遻 笎-b);}砖(糝)/簎)砖(糝-砷)/筯;G(碂)礊.伴)礊.亘 遰.仌)砖(亨-T(丄 逈.x,丄 逐.x))礇;G(丈(上(丄 逈.砯,上(丄 逐.砯 郇)祤(丄 逈.y-丄 逐.y)/祼)砖(丄 逈.砯*(丄 逐.砯/禭)逃 丈(篳.x,丄[m]逪 礇;G(丈(砪,仑[1-禲]逪 礇;G(T(乼(q,仑[祚,乼(q,仑[禰)/祃;G(T(簦[祚,簦[禰 郆 稃(簧[祚,簧[禰 郆 砖(乼(q,V{硪,硤})-乼(籑,V{硪,硤}))/碯;禗=乼(篳,丄[祚<乼(篳,丄 逐)礘;籣:{a,5-a}){G((丄 逄.x-篳 逪/秓)紟-穿 逪/秓)砖(砸-穿 逥/秓)紟-篳.x-(穿.x-丄 逄.x))/礹)砖(乼(q,仑[硝-乼(篳,丄[硝)/硋)砖(乼(q,仑[硝-500-确[禝/礤)逃 簧[硝/祃;G(簦[硝/祼)硞(n!=216)速 磏(砿}両 倳{
丅 J 个<216,16> 佀(U"Ⱇ񺧣򘳕󝺽񦾃񖖿󴢔񖭟𿊪񾃯񝹞󔭌򌨞򵤭񯐪𵫸󇹘򚾐񿋃񀈳𒉨􌫧񘈥񜢱𶒤󫴄񺜽󫥭񎑜窋򟮜񪵀񄾅򙴢𾜤񊁓񦔮񳭳󰫣򧭯󈺽𤒇񭮝򦤰𒢟𲒿󝥂󊥗󞻸񓾨򓘀􁾨𖹍񐾧𱿭򾲲񲥳򘂮񵣋󒿽񔖙𩸫󼱘밷􅻾𧱂򟧫𡲶󊪷򐸌񕝌𜅏񞷻𐻳񂝥󲬛󲑞􀟭򫦏񀗩򤆉򤎤񲒢򜎳󝤋򩷵򰝻𫖘񇦠𺣒𖇟􈿜𲀳񠬥􈍘式򜰒󥠧󢂚󂱡󇕏䀈񪐗񔄿𙗛񵫆󷲕򣔭񻐛񢪽񤘕򜜁󤲝𠋮񀐩󎵕񾧭񴵯򄉮󼫉񆠩򈕦򟆅󯺇󝾳𾖷򹂗𔽛񒌍󎙔𔭮񱄾𽜑󙗊󯴑񿪡􈙉򴠌󥄛󪺱򘁦񍈼󛡿񖶊󕔸󙔪򥏱𝹷󘺗򿧊򥼇􌓛󺻭񂳜󪋺񅓽򻦾𓶆񩕱򴻺󏮤򘄀󂲔򗿇񆾸󑼓𽗿񊀢𔆷񶺖򖑹򖶶񓿗󇢃󙷻򕥙󹌣򒡄񶬡򶹍񰸁􈌔񦄏逖󛆱򝼮𭗞򏓐񱏿袒񀸝򾂅򒜽𡁐𐛄󎬣򹮡􋩃񛿳򢽘񞗭󴜢󛼘򨔪󴃣苯󆺝󆧴񭦔󱶲󨄑􆡄񿙐𛫆𮅕󘆲񟕶󅕍홌񷞓񱑚􅫛򡻑𱵅򅃯󫠭򸶉𛟎񳼁񡊗򧗢󔇈󖰌󽼗񦥭򘜂񧝂񑀿񟝫񎟷𽮖񏤼򕁙𥔐𠻣󊀃􅎖􊽸󺀷񨖥󘥊򐉲񰀊򣤫􀻮򞹙򢿸󟓞󁙃񆼻񅅳󿅤򞻀񌘝𲚛󞐘𯂭󢤒񚂄򰋁񴭓􆞷󂼺𹓭𒈼㿭򻔥󋲣𐖇򊹏򼵌񨠯󷗻󸬱𚫆𘛄򬑳򔁟򞞌򃖏񩋶󒬿􍟉򶾓䩡񏿨񖹁𑠬񨖊񋠺󣲔򌭺𲽝𡸹󰮰🆼򿀌񿲑񈹰𰊋󊰥򌵘袧񭞯񌛙􆞔󭠤񗼞𽘩𘙚󣭾򬌓򹨘򴸈񠌶򀻚򔱞񖆮󧷻򦣃񳑠􎑇姳𜓶밡񫰊󏕗𢴡􍸚򠡟󦦛񵀬񝶸򣹹򑠯򉿽񣰭򊭱񔷂򎐯𮷄񋇅􆟩󴸨񆰖񨓶񣫩􃻆񸆼𪯜򽸲򉝰𮓒􎱑󨀘񠷛󯊯򖡅󧷉𷬛󱨐񂆒򫇒򢅃񆅏𮛏𱭇򄿯􅺣𓔼򰒼󀈉𤘓󋾂򫽣򊰷񄞏򴃷񓼣򘖄󻍙񳢶򘨵򤃣𣳿𛹍򦾀񻉴󰏺󮋐񽁢𡏹񽣼񑳞򃬌󿸼򪰁񶀄􂂅򣓩𓍘󰱳󛥠󮽧𣌝𺽿􄎿򍌺􆻈𮝯󤙭𛍛疔򲂰󣤝􈆃󭉿󌒞𵆊򬿖󛥠󢥹󠱠𶶾󩵽򑳱񨥴򞴄񷚿򬁡񵘤񤣖𴎽񟀡񖿭𑞏󉆵񜵇󿮖󬯊󦡐뗺򻠇􋘳󴙢񟕬􆳛򯢈񢪌򰐌񁷳񙺿󂚠񈙼򜓤𻋛񽩿𧥐𶵆𸾜󸒴󶗹󢮽ퟭ󠠖􂈱􍞻򠉭𨱴󭗗򔬤𞔖򒕞󛼆񅛅𘡳򺡨򯖐󗆯񑲭񎚏䔞񄓴񯦭󁯒𹾃𘪭񵠷񠸺𰩚󰚀򖃁񬴜񩐯󯤇󳟁򼦶󻼇󂯓󎜬涔󿪃򤪚󬌣򎑏񔾠𔹱񾆋𴕭󱢂󳘼񨢀򌼏㡐𣺈󁃒󝽸򂡶򩶟񻢭򾒚𣪴󏼑🜚񎢑󀓵񼋩򋊓𖎼𽪅􈼫社񑒒󒔮񌮴񴛤𼨥󄠯󘔐𑟋𪏨񑛗𳅁񛨗󺤓򑬋򒧱𿏙􆳫񽖿𹚐򼁯񂬓񿊅񟲼𠄓𐵸󜱵􏲥򒰿򊿈𶱸񀞋󌰝𢷙񓈌𞊽񔗐򇚭򮢹􍵖񲹻񁷝𚃤􂴿󺖵󖴖󼏹🿘򐘔򉵟򠇙򽪿񿵉񠤈񪳭򎞚󫨜󗥧鲳𣓢񴬘󬻺󸷩𾷠񒵪񬉮򌅓񶦋󷍒򳝥񥀘󈦅󂃜񷯚󇙗𛥸𚈣􉘍򶙲򳩌𨔳󀿀򻲒󊘟򏝚򴷝򽜈󲑼礁򿚟񘘨񗨭񧛯򕟰𹔁򄍓𞸒􋌛🪷󱺋𤻞􊇶𮤶󯦲󁦘񫏙򉉔󴫆􅗨󯙴񾒚򌂛𨒭򲿴􄀺񭇕𲽩򭥱𫹂񄟞񣘱󖥗󚖵󣃹򿳻񣤷񮢅􎿋𱍡񓠓集𕼟񏻰񋫙󝸸䊬󔎩򔛦񸿽􆱘󬒸𲩳󰱾󓧹򕣠󴧳󎦈󶫠􃹡򢟘򻫙򞜫󬼭򈎙񄢂񀃙򧪸񗇪񓽦󡝻񥜱񸑨󾟬𡚆򶁸󝏰򕵡񖁑񩣒𫺿󥰺򆣟𖂗򵹄򇩠򒪨򳌶񤆤𗐈򩴾򪄽𞒬񾢹񽷰󬞿𗶇󘈗𰠺󪳠񜉆򤊰𲋨򲪓򂲊򪟙򔸠󼶊󳏫񔥌󭎎𼵬񸝥񤠡盧ꖋ򔹙񅩾򰬈󄜏𵽿󡑢򐓻򿼤𔁰񢸐򪼹񒔐􏌦䘧񽳢򋹧򢀑􇦬񻼞𬄷񹉝񞄠񅷀𖞟򡌺򏣾򬉥򗀊𮧭󾝢򝳁򤄚򅋩󟠤񲛓􈳂򆣜𓜡򗑞򏗈򻰶򦠨򊜊񠨵򲺩𑜚񕬎񨺻򛉵󉵃𛀬󺁖󼡡򸤠񅚂􌇤􍇀󩇛򭨁󊏇򤥻񷞜񊉌򔈤󐣟󢞋񗼘񕡩񌄙򚶡񯿭𰐡򝴢򚸉󻂯𷘮򂯢󟂵񬱍񝃱񚩾򦀑󂺘󜝺񠧗񄋎񦢼󃵮󹹁𥌡񔠧𡫑󈛑񗠷񝬣𢊡󸝹򃭼􎄢񘳫񚛊򷠕𰱅󪖎󖥬󈍊𱏮񤷧㤳񢊮𬍸󄒑򷑷󑦮򶃰謕融𒎞𦞣􆥵򐊗󖧓򳖷񄸪𿑋򍵂򥳼򬃤򌟉򮳪𕰟񑹀𗻐򤆱󫇎򗮯󦃦񘌹񂋁򵞀􀳀򾖪􌣤􌺞𓠿􅦸򇁷󧱛󼀦򅨙򡔬򮓧󋶥󠒉𤚎񶲾񇏢󯖿󯘑𹅫󫑭󬢩󨬷񺿋󴨓񔉫񠷚󠘷򾈱󷑪򥼈𳃉񞟱񁘍񢥉񟩧𔵢􏌟򕌓񈅲𡅃󰝫󐑵񊚢󱪖񦕽򪈭򻪳񏔌󊑷񓞮𧏮񽂨򇫆􌦕􌌫񭂟󶉧󍫧񀾵󀬉󫄼񭥬񵷁򖡟򆪿克򱒯𻄝􌙧񏎥򉥠񌐮񢜗𡥦笳򿟷񨪎󳢭󄚕󿔵󐯶񮠧򺺖򬵑񱣄󴏕􅺬񗔠󞔭񽐸󸆰񡸶𳥵꼋𜘱󒡹򧅦񇏳󭼄𷣫󆧱󳸋󝞝񔾑􊐿񈫫󤡹񧏗񯁙󮞥󞎃򴌫󪮾򵆦􃬂𘹠񩡨򉷦򃀔𦖉𓸉󊏳񸴃𖹧񍆺񊍥򀓕񩸲蚶󄝔𢞚􌎁򤔕󩄏󣡦򅵬󙨜􀒊򼎓𼝤󓻀磯󤘂󩿠򙔔𔰚򋢷􉮖򦝅񋋳򔑤􍁰󎇶󽸨𳯥򧮨􉂐񫵂󝂂򘷝񙗧񙆅񛠼򄀢򶔳񧼀𑻖򗏆򔁆𐖙𿱗񀙑򏟇󪄷񎔽󁘸񗚹𰊯񤻝𨂞򝯉󰵟󜭪񼭃򛽳󋷣󒥍򶚞󚗕򓖚񿿑񉲗𽕆񄩀񒘂񢑐󩂅񿅜𺍦򕽛񥜘򰽧𛨦񊼅򫈅򞈃󣗖􊳁󐖤񢬛𮁛𵏦򃄥󆇬󃈼󵵢𫬯򑀴񷔩󠖜򭝳𝼪񐢆𚞵󴧠󷇻󑕺𚙡񜞘󖒧񺹋󏊭𪒼򮢭񵔺򽣤󗍋ꈶ򍘈񺡹񨰋񀺘𡊳􃶛󝫳򵶈񩬒񌀄􉱟󌤤󘢜󘏠𐸤􄕠凰󅀸񣟏𮟰𡸎򀻷");
丅 J 个<16,16> 佁(U"㟌񵃓񚈙艙񾿲򧄣󩒽󣷥񒔯򍊼󛿵񗻰򢕰򃮚񪐾򊙅򉲹򦭠𓷧񚪾񸅩󶡎򫋟򒌝󺤂󰎡򚈳𦁃󃋞񎈎􉈗򚿓𷂱򴙚򛓍􉽜𿳭򾺁󊶗󾂷𪸯񈏹󉞊􏋚򧐭􁘼򬻡񢎺譈󭧧񝿙񲈮𐄀𭿜󄶧񣏑󓀶񍑷迪򷏑𣙈򸥂󋊙𥟵񞟇򦶛򞮠񠿠􊨻񵡘񕵩򑢿󹜂񔰔򒙐񪉈󊹑󏥯򗑷񛩨󏗲򈗩򎀾򬦸񿷴񺟠𗐥񹷵󌪋񯤠𕷈򄞳󜨥􅆍􊊲򀼉𥬄񣲷󘀍𦲀󕇵󘡀𒁊󝟉񨪜򎢃򜿚󰶅𽫔񖆅򓺂򚛝󶵪𨭵󹹓򔡲󰌐񵂙𑤕򞓨򨷆񕏁󕹔䇜񹴰񇖀㈂񐚋󳝸򃳅񅖃񳒲򸙂𾞚񎰁󅄠򿄠󒕡񪓒󡚲󯺱򻬽㔵󗰖");
丅 J 个<16,8> 佂(U"䎴񓓁𣊶񄍝翱񠗢򣍓򾤖򣈩򿕑񒭗􉂮𕝰􏀚򊌵󢅉񗴖􍜪񲶾󾯜蘩񇔯𭎉򰤑򡞧𼥟􁋯𙒮񆔩󴟻𒟖򗚄𭤿𴼏𦯇􀤹􊁧튖񀠫񒌅󏕩񗿢󂙫򤱺򄒔񭁧񒌳󙃴𓓼𭫿񬭱󯋵󎥍񂔆􋫗򾭶񀬵򔽲򀰦󔓬󇣓򻃵񱷝󌊸񨳛񦐑򯗏񥮐񰭳󼤗񚒹󉇅򚮥񜍙");
窘 繌;L 专 逆;}秲 侘(砅,礮 丿)縬 乒=笚,二=.65f;簯<8||D>64)稩;Z l=仄::侐(達(縿>簤=书;絈;磛 偍{秲 丼;丅 仄::儓 侐(J 礮 买 逢 l=仄::侐(p,买 進 两=7;籣=丼;j<磙 這{礂=籨.砾;N 仈=O;籇<窔 遉{笑=硖[範[竳.砾;路(q.丣==硉&&q.S.硕==粧&&q.S.硑==粦)仈=且;磊!仈&&两>2)透 窔<两)範[l.碝=j;丱 範[--两]=j;礆 l;磛 剈{
丅 J 个<216,16> 佀(U"Ⰰ𕓧󢍝󌦪񶔠󁊇򬎤򴦻򘔾똒򠞁𩨧𲑭󃽿𫡺񟋋𰈐􎻭𬆙𼖅󀯴񋈥𢲆񷧳𖂧𵋄𛧟󢟤𓵷󱐻󶦁񨨳򄱯󚖓􁙷髫񟫚𹪦򋧼󱢊󈩶𣎜򔰔񵿸񅛐񴀪񶊦󸾕󩍚𖐀򟦠𺶧򫧗턿򯄛򧊬񬙝𽋾󚫂񷮂􊽅󷥝󿳬𗬐􇻢񍣦򳷮𧔝񠨧􄠿𓨪򳮊򟥠񃲮򩗶񩢷󽛹򁱓󚾣󡺄񱾩򳿔򦹠񆹿񢪍򰙚𞋶񉴙󓆟柳򑯺簲򔀇򰉞񷫐񌎾𮻌󂦫󜙤񘎂𶓨򤍑񮿚򓂰󉏉󎆾񸳤񺛷񤁘򠳯񦘝񎢢񁢡򡕾🐃񯋂󱩿򮏧򀒶󶝨򝑢򦺲𲕴񆞝𴠊񈞔𤄣󳊗򽾓񜔳򶮻󬆝񑈷􆧂򍖿򗔮񶶒󎃬򁈰􃊾񣮟󿿀𓑫󤶻񹻙񕸈񉁙񙊵񂁍񹾉𽃒򏲃𝫕񈤐򟘫򑻅򘤣󣒥󐃹򯨌󘆕𽯻󤂭񪉱𿆿򫺄󆂬󆶃񌺀𘲋󏉹񆺿󍥚򹈇񽙡򽍱𼍄񂭐󷎤򐚱񷱢𬈧򒧌񰪇򲳉򑀽蘏񇤭𳸎򎶵򣓥񴮼󻇲򐤌󳻙𜶠󌛞󎖍㤏𡊄󽸰򒀀򘏇񉒺󰺾󨅐󊐩򍾲򩩹񨳚􅲋񫆩󍐲󼺹􋚖𳐣򦼍񝑫󀱕䴒󻑖𩏆𘮔󊬨􆀭𔷺󦭮𜫭𸻼򨐹򫟄񭪥񽄊񦕈񰬲򶍁󍨳񿥷򅐐󿌾񝹐󦛟󾳜򪃨𛋋𧤥󖂄򺴠󋌴𭱲󴸣𮉥󂤎𲪜𣆲𐒔򎋕򇌂򕲘񿊰񑝄񉅶󍒪򕰠𖶯𤱦򎴋񜧆󹔨񫫥񬉌􅽭󋠛􂫙򸄦񼹸񭪪򰥉򞂴򩠈󥪴𶈐񯕆񱳹𣽞𚋛񝓚󋬹񷮰񯮴򳶁򺚌񇒅􉧅򰉉􂓰򴂸􀹭񦜉𻌮𴼙𵊒𳔝󐿬𘝡󙴀󋱥򯅯򲳢򰴅񾎼󑲿󲕶󩑝鄥􉚲󁹎󂻍󲐇򇦖􅵣𙫀󠥺򎆯𿇎󎳐򹳜󳨖򇾶򼟺񫙪𷇼󻘖򐲣󳽳󻹲𴶫򠬙𕧷󐁝񘍜𬊚󝫩􄌓񊒇񌙚󈺚򒊙󑈫𧔩𯸙򥢿󖟦󔟀򃌭񚭋󧄂􊐡𾐀󋗤񤉁񨛊𧻌󍕎񠜣񔖸􀃊񶀰񸖍񃓘񹴚𾫥󬟍𨳞󈛖𩃜긛󚋶򚝲򲥵󸕝𪗑󃩴񼏘򍁠򺧡񺄷􌪼򌙟󥂈򔅏񅉴򀶟󦨞󖎖򰬣𛏁򹗟󶎖򖙙󼭹𮼕񝠻􊽑𵋩򜛌㟲􋫅򗋦򈕊󎕅󢰧𶛨󴶩򝠇𶐻𐯺潵򥠶󏭳􉨫𬹲󁽧򹟞䊹􏩆䠬󉟝󶈈𞣕𿡌􍂔򈹷򐁸򣧮񐅢񬯼􈩧򒋵񄒨򿻺𖯷󝚓𞢸󽛷񒺑񯹀󌍒􍯰딩򠱏򚾫񘚏񦵇󯵉󂼜쌫񛊂񠽟󬩧񿹸𙣟󯖮򁠂򶵊񖜚񄯲򿢈򤇀񔱶𧱽𧭖󧸿𱒼򊺺􈱲񼕺񙁵𷍑򥭊򷉥󼊖򌣢􊥺𩧳󶅽𲴬𦑙􆳕𩪿򯅁􄨮걝𫼞𖈶񬂰󛮚򊇷񈳴􃆼񸰢򀛕񶐡󮘗󹭹򊋠񞣳򝞊򍫕򫜓􆮗󰞢򐯺􈮙񠐭񣕫򵀸񏁪󽽅󙲀򯧟򎺼󹾢򺎆쬪𚟼􏿉𒎃򐮒𷹒甸𶥬񿬞򊇦򆓿󘗃𴀮񞹚򍰏󯝸󊕤𯘱񢡛񁄳񹃉󗇑󿧣󙢧򱇝󱰀󎝪򕸌󄎎񤸰󾝃񸌵󲴮򝞝񁏠򉛀󕞒𻡄󑜣񝓵򊗸񘅀򿐪꟢񝈡񛐇󿕅񑕔񲒧𓌪񾥒񀀸񏏑󳲿񉮕󦘈񨱄򯄛􎷤򌒕􃶐򲣦􎙞򀼘𿏷󂾃𳭬񓾸鑠􏉍󏫯򺛧񳤲򶯃󈕙񉇞󜻀򶉪񈗧􁱒󖹚񷥟񗸴𱪌𸖪󂍳򃽙󚚪񿖛겡󗙾񥐼񹪗򐧉󜭑􁩥󮜋𷲍梒ꥵ񃨸񵎌񔨣񁫭𝰜𯩅񩟩󰸳񲲒􁂫𧺳򬦚򿻯󖤜𡇴󕕟󭫢񰎗󏰊􊐚񴬘򽆹󝗋𨴽򁅆񛅹󑡏􆒢𣝑򡉂🌩𓎅񷫙򈘕󆕶𽦊񐉝󌌍򧭗󧿭㥝񈦬񢌙󊨋󱻱񟀖𣵹񲔗󱶋򤾉𔆣񁩐𦧠񩹺񎀸󄮊򺠏𱔦򕊟񞯬󇸮򊂂󛨅򣍄𜂉񪫒񤐴򄙐𕐖񯨟񨭐󡪅򕌓𹭫򳟧󦪪𧛣񖡫򦦏󓙍򝔔񍺖󖒉񭑡񼘶򯸕񗿇󍨼򐫸󅁽򮱞𓥒𾹀𜣦􂽤􃢽񮗐򁙊񷚁񏚄𾵈󬄛󛷎󴚆󪪼󯦹󽗪𡠡󉮚󔫁񻧛󱦅󩕼𨧇􎍀񮊘𱃁򊥜󆂆񽘖񈡹񥐀񊗖𙄮򵼧𰤕𣇅릶󽣧쟸󙫉蝳𣟼􍧃𰇤񎇎񭞟󫢖򟻪񈲊򇍵𳥆񞻴𬮣󮯢󄗋􅿏󪚸󇵭󔂸򄸺򂉣刼񬭪𨉦򩦝﨨򢻚𣭫𱘅󖽗󁹚󧣥򐌞醹󦿜򕂍򑝲󔴎󩪲󩵸񊎹󈀪𠮨𖩉򜰧𤟽򷑣𻇃򷇽靲򨋌򥊛򾡀򋾂񪹰󰪩򴳬򭶮񱏜󯁸𦲀򜭇󑙳򶱙񷘖𑆽𲄫𺗈򷰅񪆽賦򝹞𻊡򑆓󧚹􍇷ﭱ򺒵򸝻𘿑󪳘񔎈򗃯󣨈𭴐󩰈仼󗴚𡞞􉳀񴉜𙅒񄡍𛬣򡁢󳂎󦴗𽔓讗𢮄󢨖𽹫熍񜴽󳮂􊝘󮶦􋿗󵨉􃍆􉸺񤺵싥󻫍忌𐩭񫻦𘱝񾏴򓂇񱻄󕺵򤯕񂼹򄧅񳪺硛𩘴󏾘񸭕𲡱􇚉󖟿󏿦񳼴􅷕񆪑򙟝𽝒𥦒򸺊󜥐󀊿󍋠񊮰󨨒񒿝󒐞𡑃񂨧򼇨򋘜󻥦󅭜񙡚󱎏􀆺񢓁󰌐񼫏򦔡𦡕𓣨𭡂󜝳񩬭𥲀𕜚󊳴򻰨񵹧𣭏󘒽𚯸𾜈򳦘𹶐󘤓𐳪򈷒𠆼𶾀𝲮􇡢򺹽󇻹󅒇񫇦򾧚󉟠򄩉𳳕󉠍󑃢񹭼򻷰򭱣񤑄󏰋𨈏𛶄񸅏񸗯󢣼󓲱󏂶򿃮򃰺񥈰򄮫񟽫񊊋򄴻𶕘򮰹攐𖉊󖱃󠙡򵊓񌓑𽽹󋃵󾀟򊬰🾠󽢺򭛊𞸀򖑠򎃴񊎂𳽬񊄞􋱩񆜊򚑣򌔼󆒿󨪥򖶙򜭈𗆾󻭨񮑍𧚉󅣥򔝍񂔞𻑽􃰒񏭚󯱒񭊟񋡿񍞧򓿭񽂿񊆥򘰚𳘸򂦋󯔝󂸅諻󑾍򇮶󧾰񭪜󨬒񺓪񮷻𮬥􉀧󍨍🄑񖮝򴂰𹐲󸲀𕍉򎛣󌯱񼒻񌎸򺿹津񄙋򠼅󠪦󣽃񷟌󐮴󯡌􍫓󤰦졮򯋻󻕙񉛪𚻕񆿅󲨿񲏪𗳸񣏹薇󹉱􇂈񫂕򯩺𖾮񐟒񕋞򠕉򶾆𾷳󡓝󁜀򓕾𪁝񁭒䈷𧉬򒀪𓖫🋤󫼪􂃒󣦧󣯲򌼁哏򑾑􄂗񈐩𒽠𨱡񲙕񖡈覞󳒕􋿗񫍆󖋷𤶀򯑞򬫹󢤶񬝈󞬴󌖬󂢠𘦼󚛎򦁫񬊰򈮜𩘏򞤇򶕟񼦍􎩥𮁮􋎷뒀򱴪");
丅 J 个<16,16> 佁(U"Ⱏ񦆮ꫦ通񦪝󬷘򋰼󝚍񉰮󉮙򃙳𰹊񧪕󙯼򳇨凌𓑾򍿣򵹃񨫰򜕤򣆣񚰭􃋟򶛮񁌹򳒞竞󊊚򶸙𯕽򧌐󸪕񲁝򆕬󮲓􍡔򁩳򎣥񑰊񼀽򫕧񶉒󇒭󐡵𛩾񏬕񙶯񧰉򎭖𩸾񁿸񢐪񱾛󺩩򣇃󎖸󓪘򀰐󟣤𦇣򄐊򿇰򦷬󧇆򚫨񼃁񻄎򆣆񃃢񮒟𢯐嶍񘼘🡝󈯈򟜷𝱞𶈮􌈑򠱢򴃺񓠍򺿟񪍍󴕂뫥𼣲񂠍򅻠񛲨򻡠𢂠󮧵𲝭𰢏󩇑񿺺骆񒞡󐽝󏅜򿢡𐸬򪙣󂱯𵭅𐂞􅌋믐󙹩򿾱𳵨ꊡ􄍘񬔿񊪁򛍃񬊆𳍫񚽎򼢷񋞚򌊆𾮥񖼯𼯲󫣎􅘌򓲻򡔨񬸑𮉶󅮧񂽊򱽿񎻦󊽆𿊥􌿈󓑭򿝜򐒒");
丅 J 个<16,8> 佂(U"Ⰱ񧗏񬗨횔휼􃷺𦪙󗹊񎹣񀩔󿻃𘝅򼽫𷢄򉒴𸚗𥔈򽸄񘒟񖜝񼗚񭳟񔑀󬿙𚟕󜚥𺸜􋝿𸁻󺭘懶𪎴󥍷񉰚𿨳򀺡󄝅񿌿􋸃񽶬𙥁񟵞򊉾󭅊󲢪𿒘򤭃𡥖󜋀򙮺󓸮򒆌񽫏𚧃󿇩𰸵񇉻朻򃖷󄘹򿻝񇹸򧔥򐬝񖩍􆼌󖆪򙂘󞘍𿪁󨷃𑋉􌘬");
窘 繌;L 穟*专 逆+.68f*举(专 遊)+笱*举(专[竝+笜*举(专[禰-.41f*举(专[笈-.135f*举(专[碌-.265f*举(专[祚+竊*举(专[7]递 空 傓(紾,E TL){砽 送!碊||紤)碁;稻 丆(磪);紑=箌;E 冒=禼 仯=禭;码 世:{-32,2,-9}硹 亲=40;丂 两{硻 q=乽::傜(磪,祓,丆,世,亲,&两);仯=T(仯,q.丷)送 q.乵<逗 q.乱||q.禐>籋+1)冒++;}祘=乑;L 冒 逍&&仯>=22.;}秲 侘(砅,礮 丿)縬 剦=T(籒.砚,籓.砚 逝 乒=箟,二=筦;E 伉=7;簯<20||D>175)稩;礋=硖[丿].砾.丣;Z S=籑;Z 乧=砂[祪].p;K 不=禛(籩-S),緱-S)逝 剧=禛(籩-乧),緱-乧)遼 冹=丈(籎.砚,籧].砚)<3550.;路(剦>8310.&&D<=64)稩;N 侒=I(乧-S)>2350.&&剧<祼&&不<2450.;N 剉=丈(籎.砚,籧].砚)<2900. 送!剉&&!侒)稩;Z l=偍::侐(達(縿<=乡)秵(!冹&&丫 遯)秵(!冹&&碠.紿<籽.砚+禽)秵(!傓(称,2))丐;七=j;乡=书 逹 七;磛 关{丑 凘{义 兴=穠 七=99;F 礄=-砼,仌=-砼;丘 G(E 竴,F 业,F 亍,E 云){礄=丈(礄,业);仌=丈(仌,亍)送 业>=簉){兴|=1u<<竴;七=T(七,云 递}笋()祫 __builtin_popcount(兴)硙;丁 凘 傦(砅,N 匊){凘 专{硾(砌<=逗!禪(籑,砌 逘 专;筕 逿;码 佘:邔})紺<5;u++禬 y=3100.+予*u,遣 y-籊;路(佘 逊)遣 秽-籊-筪*(y-秽)送 佘 逞)遣 箺-籊+筪*(箺-y 逯 乌={12135.-籉,dy};笃(乌)>砌*802.+390.)精 竁;世<=(匊?2:0);世 邠{窙=争({乌.x+世*135.,乌.y},竼?660.:乍);九 z{};糣,k,z)硏!z.t||z.t>砌)丐;专.G(佘*5+u,z.亓,z.伌,z.t);笘.亓>=64)丸;礆 专 遈 伙(砅,砍&丨,J 乽::伶&a,硱,碧){作(x 遌,砭);礒.乵<逗 a.乱||窷||篖<=窃;Z z=傦(丨,O);竬=紕;Z w=傂(丨,秗,邭 硟=粂(秃)絕(v,紩;G(1)竢.乇()/邿 竢.七<99)竢.礄/稵)竢.仌/稵)竢.七<99?(篖-z.七)/簉:碞)紟-籉)/竗)紟-7200.)/三)祤(粍/礦)砖(篖-乞(q))/笆)逃 w.f[2]硓(w.f[3]硓(俒(w)硓(w.f[8]硓(w.f[10]硓(w.f[11]砿}両 兆{丑 仿{糁,丼=0,瀈 邦{箎 勎(J 祴,硱,笋)J{籇<乇 遉{祬=p.砜.砾;礒.丣==硉&&穌.硕==粧&&穌.硑==粦)紌}丘 傌(緵,E 买 逢&什=絨;竨=禔(什);丼=磙 送(丫!=逧 丫!=1)||什.筗 遺<5 遺>205||糚-窪;Z&丝=什.砾;礋=丝.丣;路(丫 逍&&砌>65&&丝.碹>=55&&丝.不>逧 丝.乛>18)L;礂=丝.S;瀈[碝=买;竵=乫;码 伡=0;伡<3&&磙<乫;伡++硹 七=筡-禣;码 篎<24;t 邀&b=d.傿[t]硏!b.竿)丐;礃=b.r;笑=v.S;秸.丣 邛||勎(p,v,磙))穻 灮=侉(F(q.硕-r.糔(q.硑-r.硑)禕 下=T(穨,q.业)*.00073+.00048*T(穨,v.乛)+.00033*与(v.不,-470.,乴 逎 侢=.00016*(q.砪-籉)-.019*築-.00008*上(q.粍;筁=伡 逍?稫+.38*下+.44*侢:伡 逊?下+.24*稫-.00045*灮+簄*侢:.29*稫+侢+.34*下+.00016*灮;路(丩>乡){乡=丩;七=t;碼(七<笵;亴 v{硻 勂=d.傿[七].r;路(紹,m,仔,勂,8,3))等)硞(磙>丼 逨 乑[乫]逺 互,丼,乑);p.伞(s,m,d);稤;为(乑,丼,互)籯 k:{1,2,0}硹 七=筡 遴;籈<丼;砙)緸;祬=v.砾;秮=糞;礒.丣 邛||v.筗||世!=(k 逍?礢)邬==买)簣 侱=O;码 篅<n;l 邀&b=硖[瀈[l]].丕.砇;禟.硕==穌.硕&&粸==穌.硑)侱=且;連 侱)穻 y=秪;礡 逞)y+=.00041*与(a.碹,-稵,245.)+.0003*T(225.,a.乛)+.00017*与(a.不,-350.,窝)送 y>簤=y;碼(七 過)瀈[碝=七;}籣=丼;j<磙&&n<7;砙)瀈[碝=j;}丘 偝(粗 礮 丄,碧)J{砝=瀈[丄];礃=糱;粁;仄::侻(称,k,x);硟=216;糟(F u)絕(u,笮)砿;G(互 逅)粨-糨)*.10)逃 k>=丼)逃 糞 逊)逃 神/90. 遰.乛/85. 遰.不/祽 遰.丠/祽);絯;紑=箌;糺;E 俰=籖 世:{-35,2,-11,-9}硹 亲=42;粽,祓,烲,世,亲,&丨,且)硿.乵==禲&&!a.乱)絇.侁/禽)硿.丷/190.)硿.么/窝)硿.禐-砷)硿.丏/乴);关::伙(s,丨,a,r,x+秀+16*俰++递 碿=五;祘=乑;}}穃 兆{
丅 J 个<320,64> 佀(U"惢򲁷𚁐𵱧𿴐󅋌󲢒񸓛󎍇󷔻񖋁𸖺􀾧񀹗󓝑񚠾񍧋嵟򔰂򟩻񱧷񫦪󩧘𽊜񙞴񣣿񧭓􉰤󝓾򖼚򠥟񬝹󹎇󹩴􂠞󫮋򕞀𬫭򽢲򦰁󜜧󉃟򮧧󺑆똛򸅠򬆞󙖄󹞶񚕾󒥬𔲺𓖀𻢑񷑮򧋚򔉠󢾏򏾳򲖌𡺤򈼛𶥔𑏶󼐭󦻋񵏝񠞑󖾵󄙺𾍜𓊷񠖔󦳧󫡇󒨰􎹜㮮𱁏𨂛􁟋󳚢򠺇󪱪񑃛񸜿󎛪𰞎󮩿񻡾𙻸񐳃򯐴󼟩󯺃򛫡򲢕񒳨򇙚𚩽󤳐󦃯򱅍򐣪𠞠򮢄񺙕󑐱􇿠󑄰񈉋󴏗󩖲􎽶񭝌󗮞󻧑𵣆򀞜񬹡𲳀𲒞󫼂󍃻򧡺󂧡򘒮񡢃𰽪򟥆𶙫嚚񥌳긠󇉣𯖦󙳤򥖬񢉓򖫢򏱻𢋤򢋀􈂛󭜆󿓄𜗐񫲽󮑃𭜐򹋋񋔃񦂝𠪒𱀵񀅰𹉭򊈕󋦬􊁩򸓙󞅚𻤙񀘝𸭇𦁈􈴓񹸑򫷊򁰺󚚧񃚆󼨻񷘗󊹻񰈲󎥦𽰤򑧤󯡞裊󯑘򚱉𳩇𘸫𮭡񙱒򴶄񪶹񡞊🲴񃨻𹳤楤󐆳򲪵𦏢񤨤򄟦󥸺􁄘󲟠󈈻𰒭򱐝􅒟񮕔񍄇򟇺󭥣컪󎶶򸤞񜱀򭺇ⷖ򅛱򐌖񑡵򫛭򌇎𤀣󵠓񟽉򌻂󢽚𗩗󉷓񴠸򽻌򲳥򳣄򚣟񂼰򉙵󷝎󩦸򲏴򳘞񚳭𙇋󪐵񢃽򙞔򏲟𰖪网򰷁񳃶𘱡񰓑󐒻򝛅􏌈𕀹񨐒򢔔󒝏󈴛񊀞񿱿𔴤񻙩􂣀矠񿶸򙛐𜑡򊙢𳽊𼿌򾎏󡩉􍒽𾎗򚓤󅮐򼟀󀿘񪝬󕡵򴡿𑓃򕯳󿲯𴭬󡼶񼸗򡒽󺫪󈅾􈧯򅛈񿔳𜣕򧷐𴁰譶󓕓󍖧񭦻񚸕򇆅𪻋𖵕񚗄󐰱𹈄򳛈𐡎񥉸󞜗񎄓񀘧󫞚󪠼񳃒򡀲󦕴𥈿󖺮𛾜񬸿𴺜򅯭򖂍󤊦񯐟𐦚𱤏󮘊񦁼򕝐򐞇􎯁󷕎󫙨𜔥󢡩𞝴󻐼🛣𢝱󓵢񘗃蠤󷌷󶈉򙮞􎤤󒶶󴉺񸨦𹰑𴚵󅝥󐝹󵓢𜍵󕧴񫇩񹞕򔀽𔐁󪥓򍎊򓀞􌟦󼟌𸖪񳼻񨛡򐙝󿆱𖟞񻒎򸞽񿫌񉯝񘴳񳐽򿯜󳀾󅼺󘖁񘛛󶽎򙗉򡃌񞒫󤈉󾆦񡊔񓖪𭼧𯘗󲣠򴨥󡤷򀖕񠴶񢺜񷨯𳉵򰷙􆁮􌒣􋆬󮒣񤵖󠫲󈎡𑊸򻄩񁹬𠓊񗜅񧽨𗋖󧑓􌀉𬆦򔛋񚜧񱸽񗯏􏾓􀿰򤨐򑳨㻈𐋊򃴩񀞰򪯣󡅾󸶓󠤩򀫽󖹠􀆋񤘬󺎟񺓖񛾩򚌳𴖈񺤺󺹵񳥚􃰍򚏲񜨔𛜂񶆌􉍃󾞽𘫩򼤧󏇔𝦇📥򜌜󇬦򚸸񍝔򬽁򇬫諟񠬏𢉓򁺎񺤚𓮮𥙂񒝄󧈓򇠓󄅹񆥖󩎮􍎞󦲂񖮃񣐫󘥃񪡢󭾿򽯹󭑔􆼖򑓺𡆡􀮌󀗑󚚮󓜂󕌔񽁫𺯞򫐴򜋥򕊗󎦵󎻇񀜡򁖚򉓰𹺻󻏔񙃖򐆸􅺮򪥞񍼆򣽂񒉁Ꝺ𢹠𩟇󙮑𺠎񸍈󱝑𽠾򺃘񖆛򓋽򓏪󈸨𬜰򰩞𤉕𧣛񥋝󳵵񷤿󨢘󷻱𣲧𐾘𴪐􃐓󧈘򃉨둌𻐉󨽂󋴩󘛸󟁈󛾉􋍶𐵚򳯅𜒽󇸜񉾆򌬡뵞򏃦򑟨򰅁򮕃񁦴󃮒򑊘𮤾󛧞򞍀󱂩򝛓󙌖𰣁򪥤󍡸󁃲򬛘򄜟󰮖򐞂󑡑󲷧񩷷󟎡򍄩򧡽󴂝󟴺񐾭𜗼􏖓󳎮򧗦𸾉񗆼񄭀󮗦򯠲󖅤󦽜􋳥򹘛񟶗񋤉𣇜􎓩󬠏񭝕󎭦򱚑򪨱啰򊁯򮸘𯩿𩥏𸛅𽝭󞺼𛿋󸖹񈍤򻣔􀂄趓󿠏񢂺𰗒򝋤򟞖񆠏𽋒𻾇𸈁󉺦򘅞񣞆򒗭𚶪𠐒򮛠󻦺񿋟󒟥񄿟𮽙𜼲𖌔𶐒𓀒ꦰ񴠨񿹖󄍍􁱥󑄘𩂴򁮯򭔕󊌳𲫭𡨸񠉌򄁠񜖱󞮬򻔂󯏮򡡭򡹄𤌂󟤹󽅌򋌚񲬶􋞀򫿼󆐍򱗱󏂨𷧸􋝉򲫖񁱒򘋁󽲮􏙫􊾧򦇨򳱩񛤂񨸭󇑝􈏫쓺󨽋򸍃󞬗񊘡𑴮𾋆𧪳󘝄򂥨󀼀󢕴񢽇𶏾񣒖󁱵􊞰󸮕𴬤򏩀򟖡󂀘󀺽򵤗񍤂󲀁󢾛󝄍򚾴𱔝􏁷򘕠򧮐򧻃񠐬𹠫񼹩󔗓򍙸𞎾򖷟𚅋𬊺󒺏󆽙󠡈󛽉󇱶񾦣􊆙𹉡񉬠񫋋򲹋𼉤򜶧𝉓񕮩𛿍󤼾󚲔򰅀񭸳𪺢񙓈𫽄򨅏񷁧󕪁𶗐򗧌񋕡񙡜𾯾󖋎󼿗򎋯򆉗󋝴񒶛󶞣񴆲򑶱򔓶󹩜𯑤򝺄󣗬򤙣򹿟핋򗪚򬏤򌫐񫵝򠒺򇊁󖅩𭶝񤱖񮲿񦞹񝵴򌍂􂮜뙯򗢍򧏦򟠓𻴲𱴫򂲲񤎃􆤣󇣄񔃯򷬓񼈙󶛿󐬹򊿷𰄻𭖞󖑝򯋚񧬥󶅽𸾰񣀗򣈨𺇨􉗒𯵤򏭽𮿒𼨶򗡖񎣚񩽪񁑔񚅇󹞉񟓗񴉢𤦒򐳠襣򯋓񤩉𹸖񪾕󮨸򓵷񗚤폏򹘮󌘴󯎗癍𬖕󣢓𛾵󱇦򻈤򘅇򯘘񻉶򊩯򭂌𭅀𘢠􅞹󈬛񝤢򥫟𘁅𱞟򕂪𽞮󂤭󪙙񂬪򛹦򢝴𞋷󠪇𺘯󻲛󻱁񍃿񁄏𛩟󟏔󮑡񖦢񟘧􌇉񣙰􃒡󅍽􁯔񛭍񄠶򨍑񍫽􈍐򪬀򛓕𖃍󏭦򉴳򹖘󜯫򥴍𕆵񢘱񤺕񠬟񥺊񒌵𶬠𮻺󑂛𬅏ꮾ𔐿󲚄񼘒򅧆񓒊񍼊𷪈󟆉󋽖񏟔𖰎󓨅췄򻚻񇱄󝣩󚐊󓘆򝫀𦇹񉜸暑􎚇𕁌󚅪򣼨󗿯󊖣􇄗󞼌񫱥􏗄𓇃򌡜񎪹񠽗򜊼㻋䭫񡼥񡔜򐀹󁿎򇟳򾕺󧇎񳔲񺩦򇉉󀶐򤫼򤪎񲤴󽾪񅞣󜬟𽍎󭗾叭򳅊񖖝򉣄򃒪줽󦧈􎑨𺴕񛴭󳶫󨴃򥾇󳍱󌏌􎽦𰟉󜋜񅐡󴞝󻪖􆳻𨃱𑴇񚒎𪔺񇈡􎢓񓙢󇡘񾛆񋤀󴀁򊉑򣾢𩧤󝃣󆥋󼺘􄂌􊿣󖡌紁󇋰򯙖򗪃􆕶𼙪񗚕񃃑񀹥񉻭񨇿󧲱񙂒񁍧򻉨𐑊򔢭򞳠𾰫񲙊񡎑򑅷󛫲󣸵𔔤򅣾󝠎󦉙𱙰񿂜󁝘󶔖񒶴򔶒𴁠򝁅񐮲󙘳􅒢򤡭񆘘񤦭󉲚􂀠𾦌𙛵𽿉񸔵󴚷񖡎󙕅񂺐򗗍𬃩򎦞򾹽󧑘󹜱񧢕𚮧񨃬𢬋򖄶򇅀򱝈񂮱􋴭񆱃𦿙񹋐򗪹񣅀񸿽򋐮󞇘𘭠󍻚񫑅🁗𑏧𷴶󒯫󻠗󲝒𐁀򴪯󤎧𨒝򬋢󤔧𫁷𵫵󲎸󜭰򾴘񠃤狥񗓛󊱧𷨶񞻵솬󈨴񿓦􊷵㛘󡱁􋾽񴚀𗽏󒥞󍱕򋍆𳾚𙾇󞍟뺑򵯥򐨾󭈺󪩣󯗀򢎯𸺬򁙝쒌󕙎񠇑􉯈񽃂򥰾󳏂򵿱󊨲󤟉򹘼󄦬򺠆񷐥𩧹󧙴򒴕𸈫򀥒򔜀􊲵񑀛􍿑򦽧񴾳񶃳񭞄򧘽򭴿󒢹񀷚󚔥䦝񺁹𓏔󺯦񫈻񙸺򣽿𼙛󽠳񞣖𕯕񟔃񹆰󘀝򕒸򦦈㣌򔱏󥻀񛰔񥊮󶂦𞒽𚶒򇘪󆄤񟓺𖣳󍡏󣺨񩠚㔝򗷼𯿷񈙺󬥒𢄎󽦄񵢻򜕺򛉎񕊲򊮀򰠶򛑴񬺗򱃜񝨤𳉁𳺺񏪊󋟨󕭅󽾒Ɜ񧼉􋏩򩗂𶽱򤚦񀲭𼕨󕣷񼲭󒂗󥋧󚎛𺸙ꋈ󦈼񎷻𞗡󓐞򋙼񥻚񎛹򦯅㊎󪿋𗗭𕎯񴋎󌲪򞲳򸈕􂎒󻭁񪺁𸓒𻕬􄸦𛛈𥒤򐶍󺚢񰤞𻅿󱤼񉣵󢂡􋊛􄎃ﳐ񽾌󌲔𨟲񢬤󚼦򂐱󿘘𧃒񑶵򄦺󋜂󪽈񬫎򈟍󝅫𛵬𴐃򮮴𨝈𱷆񣫴񜜶񹟜󴱬񖨇򠑠񻒡󘨷󘮒򙃶󠓰􇜴𘁻򒗑圉򸈗𝭟򧓥񽚺񰷡񷍂󑢉񌈲򗊹󫢙􏿽𰏍󢀾񉨔򯠈𢤲򣱅􆞐󇯬򉃔𻊣񍣶򛠴􂰩򏃳򸳇󄡉򉖃򪟟񣹴񈳧򣺑𰕪􌁽󴧏񖼵󧏾򸘋󥹡𔑹񵿿򷑵𤅛𑴇񭕈㺢𩨏𭱪򜑩􃣹򯯦򎆙𭄟󈶗񱾐󕫒󿴒󾉿򗗈񡥖񄦧󉈞򰜃𬤎󫿍󙈱𤑷򕷖򍃇񅺿򑡪􀽔냔𛺻񐀊񿔌󡻜򼹬󖊕򎧺򺕖뾓򝈪򫐣󘷳𰤰򪝓򡡞򓒅񕫑𱊀񖫐󺮸󍁖🽰򐬼㦚󁎬𜥄𵼚𕽒򸈠󈔑򋳱򇤸񭲽򛹷󝫏򔋡𻌩󝥫󉄬󿿏𚅢񀝝򂶖􁠰񩅦򥛯󱕧󗕨􆏦񥅣􃑻񲬠㣩񢝷𠇡򸖇􁐦񎮀񜅅󷊴񭊊񣈉󨐋󟿦🟎򝭎􏴾􀰝􈁡򨔶󤾲𘎨󞅋𵘫􄹣󂫞󫙖𱪙񿩺򄗤󋲢渚𣆀󐍓󷕘򸠑򲞥򝆘񰁒񆑿򃴯𜏿񿋻򱝍򰃙󎒂粃򁷼񹪆񘤍񷙴𨕝񞵹𩏬󈁧򦇐񆷠򬃩񱉔񪸳򘆆𤙄򂯙󊿌򂼎񆭯򒑯򬙨򽃽𢲼󽓕𗿊񭥸򼆺򝽂󒍶󮶈􃼲𨎇񿮄􇥩򻀄𩤒𹳬򣙇񁁷񙁓򞙑񆕙罀򏯧񐧁񗋀𝂕񧄵񁫦񨆨󷯠󪤲𛃴򩿐󋝡𹠊󑨶򽛲𣠇鸔򵅸򝵧総񩀀𪡑𨋝󨃤𡈤𙁊򹧯񃓱󽂭󡨯񣍰󂺀𗑾򰫁稱񎯪񛡅𑥔􉺴𛒮򩫩𙸌񙼷󍀖󲃊񾭗񩛧񕛚􄉄񈟣𪂌񹈺𻜓񹆠𷩛𕿎󞅤򒑧𥑿𲂢񷰐򢋿򲾄󶨅򕿧񧷒𯳠󁫧󝄊鷴򑔭𒟎򯱦𑅓󡙚񣇎𢺀񎮢𢡯󌄲󤾭󉿭񎟝󈖭񎮋󷚩񪋸𡵕񕝱𦙛𩰲񝽦󣤌񈴏󝕘򵧸󇝊迄𥏙񨧸񸯯񮿳򄹵󉓄𕹪㐾򤔹󣔠񲛸𔃲󌼢𑣓󿯏򐦔򐵌􈺟򤃘񬙳󩥺򟪕𾈍񔉻򜝡񫥵򗹋󣺞򹋠򁂯򺣧񀝁󁈴񌱒𝘰󅬲𵳏󡰺󌁚񅨜앇􉬕𜗵󴛷𳕱􎴲򙘜𠺥񴿰򰜚󾕯󰱓񒎇񧜡򨄔𨕣󃞣􇼓셅󀘜򈘆򑦚򔚿򱜔󩣃񨈉񉸯𦑢󘄨񍂕𯼙󍾋񹣢򒃏𰵪󪠒򺊎𠪁򒗱򛫵񿌸󡹀򓓑󮘥񈪓񢫳󳡂򽦻󉎴󖵡󣎫񏿙痞򑆺򖩰򈥝𬨺򃏙􌏠󜱱򶦯򝵈󾦢򬴌󩿭򗘁󵣊󨣵𿼨󈁾񤸻񁏟󹬁񯅪򶲓򆡓򠌘񎑬򱌟󓬮򿂧𣯬󻅴򉜓𡳻񇵶񞹕񳶃𻸥󚗤𨓅򏯩𡏬𐈽짢񜺷󗴚𘈭鸹񿻓𿁴􂿐񟏏𡭣񲲰𥄙򱮗𥙝𲫁𸣱򎴃谽󀿄񔚑󒻶򸾦񧔠򟉡􈌎󽔡琔򋭭񷎾𷾭񬥡𣿑񚑮򟃢񼃸򚃷𹃑񎾓󾘙󪙊󧨌󒓿󵁵𡱌򷙸󥀌􇧫􅦶񽜸𶈁󅽀񁔱󇈐񠖨򷶟󅪬񹁏񞴰燽󣎢󂮅񟆙񱟱𬽹򇧿𖞑𔪭񐋱򾙶󽑾𔗼󂲐򙝀񭆁򃉂񀰐񆫳󥡔󵄀򃎞򮟾񖌴񘩻񋪝񷄭􍂙򘟰𰘊񜟔𣯞𨥾械𑤶򍋉󓾗󹣦򡁌򫡓򌾢累󁶯􎮧򀽎򝀱򛲮򸨤񅉧󺱆󼯔񔙪󛣴񯓻𾸢𖮭򌋖򙓳󿡦󠕄𯭅򢗖򔙴񆌘򿆗󄣧𯃤򳻏󧎵򫇀󴱘񬣇񝪯󦲆񉭓򌑬󩤿􆾥򛡆渇󢃬򧒵򔕑󛡭𶦛󧪉񸉥󊞆򈌤𙏑򃪻򼱽򞭔񐶼򝁭𴮉󸪉񝦓󯇩𮁈󯘞􈴞񫂩󊰽򔝚񫴀𬋃𔕊𴺋󶧠󕒫򈠧񰼑񛄺󞧺􋳵󜐀󎙩󪨹򿈚󰞹󶦖񝷤󨃶𻳶􀧺󡂸􌼐񆢄󸖒򱷴񚰭􁢻򆬋󎒧򒎫񗐅𼨶񎀭󂩓蔕򫐉򴥫𔁀򻪻򠲨𺼟򤎗󛐾𤸋򒰥𶝁󃼖򐴢򮿒󅂹򯔟񵑭󥮆󚎜񺜚򏂎𡹬󶸃𭌱󠕪򕂼򺌉򟙏󰹕𫩾񞕀꽨󡄄񌜽󎤦򸞝𸋐򅺿􁏮󟠿󄻀󂴗񳣾򮔟񞲍򌹦򔪲񍰶򌘑𱇖󶙩󁡻󜰝􇙾򩰕񹘤󜁯􄟅󲦺򰚢𬮾񔎮򐅥󅜹󷥘𴤝𣱰򸮯󛋵🃰🙼𕅡󼁙񛼊񇙵򮛮󿡱􂹻񻅂򳞪󖶸󄣸􄵅񏈻𒳠󌔘񊫋󇶸򨜿𿻗𡠊𦮀򭮧򱒤󣁴򅘁򸨰𻡨𦜬𧥇򫒗𨕫󄠞򚲅𫴗ꤪ󞑘򡺩匷􂔊򔩏򴳱󗵢򁶨𱵆𓨡􊋝𴾯񚃎񇜼򫵑󔚓򨣀򌣷󆋍㗔󑻌򸂿􌮿𡝵𨾀򲊚𿞪򱞔򑋵뀽񩌨󾂇򤜐񁔊󧇠󑰯𘍍󴩫򝟎􁙈񸡫򄍵󯔦󦬭򬪫𴚋񮻽󾊅񲋿𫛫񄆋񅛱􀛑񤦦𙶹񸶓𞳑󽃧𰓅𠌣񂲺󆫻񇚀񁪐񆑤񥢜񠟷𫞫򗫇𿇧򑼩񫩬񒠡󚬊򦿾򞬼𯼞򕑀둰􅉏򮣓𜬪󗝧재򔓢󗆕򒍩񤔴􋣘𴙹򁠃򳝰􆬂𸶕󢋵񮮆󏮨􁐐񓛩𯟶񔔩񢨔򥃳𷹨󵳴򒪌򉣓򽪊򀂦󆿯򶒵񼝳𒘭򍘄򹫾𩰈􃽙򢝕򜋝򗥃򸩝񸎮󔽤򺏙򽹣󡢸󓚨򃠺򌵘󎾘򫁔𚩚񏜻󴦰򼩌񋢯𶬻򢊧򹨕󊈓񗢙񴕆󍅕񰈍򰑲񸻃񇁳򿅦򠃞𠦧𭬾񒡩𷎊󢸁񿸫𸶈🛃󾅐󧒓񭻢񇩳󺝽񎌙􇽡󥅰򔨈𜢈񱜈𡁝𸾡󘣉󣇂򔠗󋨝𖹆󅀊򿙿񏩾񦑸񁯠񲛀𷸟򨎄􊘄𬷳𠳶򞭱󢿴𧠱𓐿󘉔🞡𴥗擻򖭗󽙐𯙕򔶐𚂩󳋜󓎚󃨖񘑕򘭟𚟰򲂪񮔗񃭋򹂄򪟖𘕔󹠓򝆐𾽫󈍵󚏾𧏜򰹄񉙹𳘨􍰪𝛧󽮵񡍡󲍽󔐕򹟯􄏞񶭌񋺺恗𑇺𲾼􈙊񉱻񜗊𸹟󇉘󿋻𼂇𼉨󩐭󕝖𯴕𯐜󹨀񍐷䚰󶖘󾒢񁆈񃰱󹑋򶦟򼿵񧇁򽕱򙜛񰵉𛭭󗷨䢥󨫐󭤔󚗨􎣪񜈷񂅪􋝐󮙅𲶃򰴉󙂊𦫪򞶰𒽇𫐠𳉲񚈶󥬐𢆱𴏵􉶑􈮙򮓆򫆦񹌄񤕯𐪙𭆿󮽴򎫏􏩺󮧬돛𾱺󞗺󅱀򀜰𕭍򒢥񌏆򄚀󐄂􏗲񹔩򚍁𤱪򉻊𚋓𔄮󛼟򻈓𞩽󔳏򂘪󠃓򡤎󡫃򔓓񰿖􂛝󗆩󤶬񞭣󕛴𬱘򇖆񩬷𬦏􎰓󓰞򶋠󀠠񒣷񄟗󬅻󶗌򤃥󥳃򺷰򀇵񐪶𨭗񩲱𔔋󃥻󣰈뵍򁔥󫽫󬽷𵹇󦂵򷛟򾯔𤟻𷩉򌬽񅃏󰘲򭙌𿌜𮧨㥦򂡕񸱑󡧼󱃶𴩲𨽽񙃻𶔧𫢓󽮥􆠾𥩄񌔿󨡁󳪢򦻥𥻹򏀪񇚣󼟮񻀸򝁖򳨼󋔈򡟊𕆃򛦬󎪧󒱣􉉖𔎶𰣎򁬷񂋭󛱌𙂸𱼷򖪪񻠰󏯪񰸣򲐮򘟩𿎟󞀂𧶱񲺄򜴃󾂭񟅩𸂶󅘇򐩲񌘒􅹙󬧇񢯠򪃣ꑻ󏑥󰨎񷧭󼅠󦝲󽤵󡮝󭱀򥀨񭝔򴪈𠠥򠬴󴶣󳟥񆨥򂙚𨰕󗋁󝉧󨏒򚯎󲑻񐥊񏗾󚙂𔲠􎾟򉀓󋆄򡳵𖮈򟇟阇󳦴􉞕𶿍󳬍򼉆􉜶񳼿򌛕󀩆􍢾񂢷򃔱񹔝𹴝񷰔񉎏򿖂򷂮򝱮񂘇򹜜򓕈𑱷󻊍􎎠򱆃󁸌򾉟񵨓򳀫񐟭􄷙񚠻򪍟𾫩󣽎󲐉𿜋𽐼񋵔񪹈򯙞򳁡때󢨅􃊴𙅆󼿱􎁸򦵙򥪲򂐁󔂝𯑃񆛬򸔉򁏪񂊰񫅘񇲞󧑃𙞸񢠭𢃌𰞙󢼥򴞺񋯬𣞬򢦒񢂽񘴓󁵭􃆮󖜪㖥񢘼񒫽񇍢󬐆ꀡ𗍫񣾽󟶠򹰵󤄃󆷜􁹢񦒞󃣔󏮌񌈢򸹜񗦕𧼚󶝊񕼍򋒟粈󢍇󢾱񪞭𺏉񞹖𜯫󁯘򏎾󳍼􍊴򡹍򀄂񷂕򏎫񸷁𺢙񽞇󟛒򂭉򌅁񱼲򤥜󮙄񠖶𠏅󹱂򎂰􇒳񏀅󬱎𐅹񅡦󐏽񆧈䭚񇇅󪬻󘱂𴜖򛯒򟲅񩶃񎗕󯈦򇫖𯜀񤏟𵢯𦊦򍦠󾋥𵳿󠮝򞴦𲯧񫒰󫀬򗟶򁗡򪠔񀰦񤌟񵩫󆄦򔧴򣴚𑀼񣃺򖱶󈹺񮊳󞭾􁫺򸅯󸹿򼄀񙝷񰞎􌍂򖀲󺃍򘷯򋧐񩦛񑃲򴍭𔗣񬗑􍿦󂔲힝񙡋򮽜񫋳󓨳񢖿񺽒񈇦󠼷𕛞䄳񍜟󼮑𣦕񻎮𲄛󳿳򱡾󕹿񀻬򳆃𑐊󒵞䕆􋣪򆝍򒠾񍳵򗴨񮌇󘴂򡸫𗦁󹦾񃙩󏔳񵏥񵔔􂘈򗽍󏟜񹙏񬍗򫽶󘜼򽤊𾰔񖁣򛷣򺮲𒴓񘕂󳺮򙡴󸁚񮞞񕛟򭾨𓠄񭝨򙲙𿏚񛹆򏽰𪲢񡂠𚖇񣍄񮕜񊀡񵮂𿥁젲񦇞򡼇򡲟򫥙􏦿􃆮񛴣󀎠𷽊񃂇󣪄󌼬򨕝򍇽􈑽򾀰𫥉񤏗󕕱󹾋󝂝𦒥󪕍󻽓􈷘񥘭𩰓򠈠󉺃񔳛𓊋򮱒𥒹򝸽󽃳񄏙󀦯󼫷򄅧򦊋󌬔񉷥򂕪󗁻򕾺򙸡󻁓󫂢񓙞񥗥󯐤󓏪󦋃󕇄񸥈򠔠񖾆򰍞񼍧򘗚򲲹򄄾󢠈𹷹󯥷񃭓򤗻򢤭抛󁰨񵯎񞏃򎬮򫂠𴊰𔏟􅉷䒿𻲝񪛄𠅊𕵺򾠾򂖖򪌕񽂬󦖢󀫵򿕧򻑛𺖉󑶗񠐫𭠂󌞧󴸷􁱓򍃐􉷌򯂎񖬈􃧕򣕣𢟧򫴕󜩎󲝊񭦰񨛒񃷋𩆐𘱆򬣌򍜌󶜰󸺻󎳥򜖪򘔆򯐚􏳥򭍼􂢱񙪦󢻽󣐫򽊫󼽏񭁚󈸵躐򝒷󘴷󎜔􁄇𳉙𭑵󕟉򮣰𷢡󸒑𤼝󺅑򡐍򙀵𷮳򇠇񓫩񶓸񗗾󔒔􌾄𾜪򤻮𢁀񣩃𡓒򀂫弇𡚚򟲇𗨡𦆰󃭈򇺱񝷾򠖗򒼌񭾷񊕢􈥁󊃄򗞤􅭪񸡐򽕳򢦤􊔱򿛝𺶹􎺁򵢛𦇚󈦍񬷦󫎂󥊋񐑲􋧻􂇱󴧶󐉚𻑾򴏮񥬎􅸳򙊤󝣚𷕘󩈆𗶼󓗖𢏠񵕺򗡬𼶝򆀟癊󍄇򣉈񇱸􉝁󳎘󟷨򣨼󄣀𽦗󋢓ﲛ暃񴓒󜢱󪹜񻑃󆵿𢂳􄶟򱡗񠷹󘥷򬊃𢦛򃽗񮌯񲊾󠯞񈝶񜭾󫠱𺳇򛮍򠢋򝐂򠎌򵶻󘖿񅯬􎎳򣂆񀆞򈃋􍆉򠁔񠱐昒񶡣񈜇񱎅犸򙉺񮢸󻂋𥫸񲗑򨎃􅦔𚔝󪁭򂑋󺭜􃩭􍐮𮨇󦗳󂈙򍩺𲨬󳛙󆃸􆦮򳱝񛩱𔎯񬞧󽒰󖩜𸷡򭢃𓗼񩥙򂧧󊚤򟍒򳯌򑪵񜬌󏅎򏠶򇠣󽴸򸠷󤫄򈵿󵒪򶺧񵺿󛗡𥚼򻣻󣦓򁒲𞸯򣪥𲈁𫴒󪜱򵱾􁂵񺤠󯚬񆣓񚢘򌙹򍠊𥎔򅓨𤑪񙍟򊄘𜻳󌔾ꃞ񦋩򀇘󤲣󩝻򺜕񹸹𸛿񒠭𰎳񶌋񬄦󓱍񋊀򟷑􎗀𛢲􂟍񼺣󴐿򼄊򉉃򮮡𗙑򉞛򵺨򍴭󈼼󓬱𫎞󭫭񠮩􇦢󽤀𗠤󶰜񙑤񃢂𒨟񩆹뫩􃮟𘳁󟽴򆪚򐋛򮧀𓨒󛐴𺛪𐔗򠝠󂽽򢗅񠒖󽲷򼒫򿳚󘕆󔚿񤞘񫲚򑛈𒟒򷥱􀤔򧺗󔖚񙑸򿛟񌿴􅽖󧃠񢹓󃋊􁊎򇫶󽪰񔊹𹞶󩖤󵺉􍻝񦂣􃺜񒀷𝧨绥𢹶􀝓򢳮񆏅򲋘򆃒񠓡򭍔툋󭶄󝺬󌡙𖵝󚣍𽤁򔟑񉍻􆌎𳅽񱩒󃌅񾜮򿙞싑󯊔򓬈􄄻𸕉􆤉𢤓𥎝󨝲򷁓񈰂蔌􊺞𶗇񳹉񊁋󣺊󼈇򞰴񕬗󔼿񂏱򫜮񴲌򝳚𨠹𔾖񅓐񏌆𾉺󴕘𿏠󈱣񫸕򅅊􇷔𤸫򻈆񶼟𽍻𴪢򟧮𸃇𓁃󊁴􎳢𞕂󜩡󠰵𽺌򏢔󣰄𭤲𦊶򟽙򣭲򬂻󒶡򻇣񌂘񠧲󰤵ꅼ񍺳򲲻𘢽󽏘򅭸񑛷𯭔򫱗񷺶򓭺𚽔񆓔󩫓򦢝󶏅󵞥񝗵򍧧󠏖񰽌𬖷򈬈񳲡񼡁򇯫𲉢򃂡񱳗󀯊򱽯񽚘򒕫򅇔񱋒񿮊𘗴󬄹倢񿀘򇑉񅘩𛦲󩮼󣛉񐕧󀏟󲒁򉞿򀲹򏋟􌝝𰮒񃆿񴱴񞭎񾟤󌠟󓗧񩢉𻫴󌠫񶷾󞹈𭈼񥧷󁜑񎾔񥭑𧠱򚣙񠈬񩪀󯗹𙐈񵹌󐏢􀗶񩚍󯳲𪓞􋧘𭏲񦂮񻐑򴨖򰇠󪨰𮋜񗦡񭹭񔎞䱔󱄾꺉񠡐󐖏򠮟󤐐􉴎􌷛񮒐𳜓񹆹𩵮𸊓򰀐񒉾𣯓񶚸𗻀󑫿􃣹򨺢𼚀󗬝񩺼򬲛𸻮𘷨񎣋񵳹񒗣􊏠񙨾𲇻𬸔򛰣󌲷𕒱𓩲񍟧񞿸􎣏􄵦񧂭򳑚򜦌𖵌􏍶񚨦󅨱񹝬򛜟󷳬򁕈򤅙📵񮄶򝢱𽙂򹒠􂃽𫱇񀲑󆷲񇱶񤥒񠩎󿗳񅳍􌱢𧟫񆌄񍔮񤖚𗯯񾰗󈿭􉡧񶙜򟛤򂙽軑􀬴󨻪虺񫅁𧐴򜾬􉓶󁥖󇌹򊍉󙿉񠡫󎜦򬄯𕂦򭿗򋷥򌉅𠗭񡡕򬧟񤉺񽖐󝏧񜸨𖟙򳝭󢄯󥍣𩠵𚡼񰘿򳭳󟂲󋒳񴔱񃑳򖪜񁕶񔂾񆞢𙒥󡦡𖭂􄵣󾦔򚒺񛜵𳏅𗏂𒦹򓈧񖐞񟨴𹎻𕎔񠤅󫠗񪶊􎜎񧉊󓉮񒐥򄸂󝌩󈦕󜼱󛹖􇨿󙏮񊈡񷉩􆘐󱇙񝂃󿃽𼝁󧼡𰽊񎡾򴊕󾫾񳖚𝒨𺍭򍨊򭩏󩭤󓟕񿾉򥲜򷽘􀇗񹴞󲁹񻉍􏉫򽗂񵿗񻒴򶶡򕁩󑹞󖗇񘑉𰄪񛚾򠂽򍭓򒌭񾏤󚷙𖟶󠚺򦺳񥹲𡯭󟯡󕆯󾧚𡩥򛛊􁗊񑜑󝏕򪴷󜚣񶴝𘳓󶁏􆑻񮠊򢒕󝺚񓈃𶋿🲖񵏞򂢟𐈅󼵚񉃄􈨟𯗑𱌻򔚵񋸜󳆱񞪻𑧣񠂵󘦯򪝽󉭳𪷗󛩌񽍅񭐌􂎞𿬳񴻪󲱈𗭇􎔇𭷙񙓲󫘡㩱򧼚񗤯􌨰󎠆󂚅򍗰􈯎񫱴񖳶񎰇󽙐򦛷򡞻碽󛪌򸟋𧱲򸶹򑔅󛨻󜒽𥊘󅫪󸮄𥣓𩕶󦱩򐥆񴁁󷋚󤻬󱂡󷍍󞟼󋷟򁫨򺆌򙭁𝞶󔖀󸅥󙥢򪅭񒄥𽕣􍻑񄐹򎻪񀳁𒁮𮾀𚔏򳒝𠪡򭞧򕘠󳤮񐢪񉥚񀓉򁄼򽿗򩿶󟗷񠁦𢕸򄹆벦򗚤𡤊򭠭񀻴𣙣򓜶񐯓򕍰󒩀򻳑񬷿󘗎𮔪򼚳󕏤񼋗󅮵𲵁򯈖򱅡𙼻񢕈󪇧񴞐󄉤󻦶󫳹򾨊񭟔򡘪􀐶󐏙򥋭򟬗퍓򂍾񋗢򩨥򲒊𰈠􋲣󣨭󥐉𤓇򮾣迏𙒅𽝭𠴥󶦘𻃖󆭸񸜥󽀇񛥩򲉄𲾥򸻬𥄈󤧽񸚟󠷶󓄦𬚆񑸳胚򚇹󆔂򛆚񖸈󲔐񅾇񩯎񫢾񰀔򡊼򣶷𑙁򲱤򶝬򐑚󿱝󤴛𢪀񦧗򯉶󲨻񀾜󁼅򌶚򠫦򱄀𑲗󎽊𙂋𷐗򧱨򿐣𪞑𑐛𗎙񻣸𝩽󡾡󿅮𡥐񧝀񺒂񆣕񈼦򏅼򙙕ꄉ󿮥󹻊􍹡𚅗󷓐񪓵󢚯񋷑𹇫򕡟𛹙񉠸衡􇊍񧼐񶱮񠢢󸍣𑽾񶤍򧌓򟓛𰴸󜕖񌎲񖭈򤏔􊅣򁵄򟟏𺃷弹〃󳤩򮼱𧠮󀮖򔙬󅴊򏰂񵉽􎔉򿬟𽎓𗗦􍰈𸉪򂱗򈆤򻝧󀓹󕇧񛌻򎱼򇘗𢳲򗳦񅴫𶒻𳠃𧎼򤣅򒀿󉃞󐜀햘󪓂󠮶񁹰񎫾򠗏󅡠򿷞𺡻𓩂𓍿򏢅󛀞򟁳󴘟򶱥򾁩륢򗵅𣴿󻛒󸢭󥺪𢽋򪘣򍓹ꅷ󇆹񇶩򣫮󻻽𦶠􌳀򁶷򴌍򇢪󮻮𕋹󫼆竱򋉾񸳎򵫥񺏂𼍣𐨲㥏񹺻󄺋񢎲𐊃񅖷񾪔򹽊󑖪򭇎􈥅𳝭󠑖򚟠򓶭򨜀𢂖󩍅򒝔힜񸔌򷭎򅞏񢢉𬪾󨌉񏺬򟸵濕񏏻򎛒󄩿򓌍󹴼󛕂󭘩񂱹򭉄񭣾򲊗𠹄񺒵򿘮򹥋𜚎򞺁񼍃𳺰𸂻򟠪󞐒񉘆򏲧󸵭񰪞򤆡񿢻󞂛􇻼󬺌閚񇯂􋐞󥿏򡣠󪘂򏶑񒓰񯗡􈚕񤽺񱵼񹮅񤸦񭭟𢾨󂕍󊤉񛴿񰴼裂򂝭𶏚򪩕𷻼󱔠󷝎򖖫􎶿񬷾񊏂򃌦𘘾򖊹🮏𨵃򋆅󮙍󐍏𞏥캿񈾜񳱺򷀭񅿳򰲇􃧕񹘪𓶷󎎡񫽚󌺖󧙢蕕󔼋񂨩𜘌񏛟򋕆󇓼󲜆򮃺𨧊򬕮񦿺񕐓󳼳񵂆򮲥󵩸󴍱𤝒鴠񐳘𜞑򒃾𾲐𳯵񨙀𺗲򉻑򆄏󆻵򡒖󢒕𽳶󗷜񂩤󶣈񋨸򟮫񻱖𯽄񋃷󣤡𖌜󡊝󜑜򾛓󲼮󴆹񃺁𮊿򊪧󀝗񺒶󆗰𴽼񾍔𔞴𭞚񏏝􏽔񁓌򥟕𹱂򞐪󉞧񳦹𐃚󾖘𪺸򩃁𚿳󧝾蛫󩭖񳔻𔊙񜡲󼢟𒁎𑢇񂶳𡠔󉪧󑓻񸅤񚏯󫹔򲟖𰦏󾪒稺򴀴򭜓󯽴񯝇󮾼􆟇􂓹򊲄򱢶𺢨񘴏􋘗󫄒򅬿񅾑񖢒󗂀񈍪𥽂񎞪𪮰񥣠򱚖񐄴򰯷󚸲𪐓𧘰򼧴񏃸󭅁􋽼򋔷򁄋򐾉󗿑򰍪𮔛񰫽򂄉񊉩𥦎𮳤񛪘򻹰򆠘񨄭󤶂񢳻񭜚񔇋񛜀񹛧򷓯􈹢򗽫𜇽󚐞򤡺电򩦔񬁵򺩠𒰟󊽿񹁥󣎈񒁈񍅜󀱗󤢼𫹁򥇴𚁎𗩺󔿮𠛡𻢇󷗝񜋷򋓝𖄂򪺀󕴵󤮄򉎶񫐉򒆁𚭷򀅄򞓈󾰵񚼒򦝏򙀋󴉨􍭙񆜠󲘍󀵍󟶡񋥼󖣊򇟌𬯃󌜪𠄲􃓅󊟑󽇟򂢩񞚯󻭬덥󤈑􎴧񥽤􎲰򛜞񥏗񠩨󅸒񨋼𡩑򫮟񡶬󭉘𐞖􎵫󛡒񑂅򺠇󦎕𝳋񗀥򩨅򝵇񻰠񯌵򆤱🁫񐞟󅀊󬚴򱫴򖾑򤐯򅕜񍻅􌻰󔰱񭁀񄊌堷򦢫񗿤󀨔򬥹򈗗𽆰񏴐󞁳򪟘򗷱򄒐𞄍𺺍򶋩򡢋򗦊򦓙񤃺񤞫񺷜𩔶󩡄󄵺򏖵􄌋󄖬𳼱򃫝󥷋񠈞򖏬𼿳􎤊𲉴𿧚𚀝򋗪􌸂󎠢慒񡅆􃺞𙲺󎁟󕘉򌬋򉕀񦷟򄐱񊿽𒋒󶞞򒲌񊸀񖸁􂛆󳝲򑋣𐔈𐪊򽳵𕴘򆈾󒗕񩻖񑒮򨤇󅫱񅋹򋯶󉌟𤲴󂧋󨖻񲺮򅼵򙨑򇞄𒄱􀹄񯨘𛾋체񂭍󕯏񺪇򠪴򟢴񻩼􈵴򏼢񷦲񿑕𗜼񩯩򈚊󫦣򽽴򶌻񗤄󩾖񓝧񞐯񗿹𞪖񇉽虷燉㥗􆅕򳡏𡔲󎭵򅔑𽮽򋞒񒖭񥨢􍸫򮲦񜓞󏙫󹗪򊵮񁏽򹔶񉸫񳤻󔻞񉯭񵄑򧺡򒂨񖯁𲐺󼩋𪢆𘜓򰝮񱨸񌳂򜙅𕱥󡲨躖򓡶񲛭𧚺󾞞󵽇䥕񻇽򺤱򚑁􃍁󛧭򝠕􁤐󩢸򺰚񋎄񣾳񣜾񬗔󥷀񦭬񌠋𼈇񗼡򤎀􆅜𴫐󾣏󨦼𡀨񃧠񹂱悺󣢞󍸍𶵯󙪮𠠑󸫒𦡀񷕎󱤼񽤩񊊕򊮤𙾟𩇺󏭆򿚔񪓯񜛠񷏚󖉅󼐛򳳖톳󺭰򙧀񯊞󸍉󮿻􉸳񨥍󺫛ꐱ򃐳󈏸񟛽󿵳󀗜񛧹󶢋񹃻냒󡢥󔈯񿦖𿒸񗺻񻸐񉩔󩮏񪛷򍗎򾓴󊐠񵣻𘹀󞭾񎲟򮎠񻐠𓛐򦨀󳓷𦎃𴲤𞳗󱤳񣀎􈡶򳽗񦷐𸫬𢦈􊫐򠞸񙧎񋝬󡡸󌗹󜵲𞝥􏃱􋶿򜆣񑓟񼬠񚪔򆖜򞹐񭷤򾞹񦶼󨔗𚜢󓸞򈹘񒨨󄜠񙳪󘑚􇸺𜑸򀽤𙰆񞅔򀱾򻪑􍣼򬠬񋴔񵽟𲃹񸘧򲺻󉩌񱂠񻿘阒Ꞥ񬐢񧻦ꇺ󶱟ꋌ󨸶𥌷򬷞󝗠񯢪퓓󻎚󯿤󁍀򯆵杼𩪨񫕟󵠹򜦳򅷛󚬿􂙿򁘹򱇿𙽣𙱄񃖱􌇝񸲶󔕿󓹮񐥚땧򠢭񀽔􅅅󮶄󋅆񫔀󋥏𦑘󃾅񯯐񖲛񱩣򷈟򮚈󱡹𡢏򯂼𐫱񁚺󵍕񎋶󥧳򬵋􄢂򮾤􎯾񐞠󘸟򎄒뚎󓘡􆺅󁼂󭟠򰅟򪡋󏒾󠉷㜫񟀄􊦀󘁫񄇺𠚶𙕰𴜕򩌄񸡧􍾅򔲼񻏊󪙊󺪇뎮𱨫񛽖򮢚񎔠򿾩񸥽񲿇񶉃򤈿󃼻󱨉򿠊򖸈񅆝󧖰򧡠񿶺򞼠𛄗򎲃󞁧󰈮𧿙򎼏򅨛񩭄񖖔㣮󓃛󛽙򓠂񱕘󅵕𦖠򆫙ﲦ򸨓𹧸񸦒󈅯󙝛􎮀󚼨󐊫󽯵񎯱򿅎󯘎񓭋򝹳𱠐򢮋𬇹󔙊􏻅򂵲񬧺񂙐򼽏򈺺􁀱𿿺󰬑񿁯󋍱󨁉񥳚𶿓񨚖𝊔𹓂򡌥𬾷񭡚򲑥񉴌򗆎񲉠񲋾񣜢󫻜𲍢󒔆􍅦𥰃󡎨򦿒񜵚򴶋򪿆𙸋򩩖񻭍򼂗󙷒𣸫񋹰󑸱ꫜ󚮴񧃻񂑓򕭏򹤪󶠑򌪂􁦦񛂥󻜦𞀎󬢐򤋖񬏧𜖸󈕢񣵘󳀌􊺄𝰏򞋆𒍨󝢧󞱬񷣉򉏰򎀼򓞭⼿󯋧𒗄򤦝򃴄󝉑񌳂򾋇񎑼򯊛􌃟󫈌򇤻񤞊򝯶󤓺򯐁񬧔򘔮񎷚ꥬ񒷿񠏊𶨡󄮴񊞉񫣠𫹔𔵐􍯛󸨢񡥿򼟌򀷦񋊜󏨖󺦘󚽖򾼞󁈸𗪏𲪻𧄑񱶾炂򨃸𤹸񠚺󆿨񅔢񂫸𪮰񝼏񆿧𬵡󸟉󼊱坠🎥󰖎񨡆𸓎򤉺􃇓󔲞󈽂񪂳𨭞񦾒󖸆򼄤󉰕񯵫񸿰􎂿򼈣𰡻􅠌񅴢註𲂬𮤧𦢺󸵊򑤈򫌸򪫍򙒩󾷄򽮚򙚫񰊔񫼓򬎌򝆭񗜦𥳸򐺲􅈨򖶗񳔦񍣗򡏓򺝲􍯭𺾀𰘱󙏵񤘇򧧨񌎃򋣨򑚙󌎺񾧡𚡆잜󏏴􀸈󨋎󺝔񊭰𦥭񳖐𶖈󛛝𫇌򋾾󤛉𚫞􄕺򇓭󆛃𝫷񯴕򮀔򂌁񤑄󾷵򫿼򲱿鸴驋瞒򞻪񪗧򋇣󽶛󹩺賩񿥎󓳖󎾇񜏏񫯃𺴥񐋻󞀢񱤄񮪅񢽮󖜤򳍙񇱚󋭝󃝧𨧨𸄴󩣰󴠹焞󲘠񥵵󡒼󼻒򧽼🸍𬇨򃔊𰍬򆡅񁟻򬓪󷹒󣸺񝲘𵉼񹊶藰񧑕𩳽򞏁󴸱򑭹񸕑򓞄񡬦󲖂𗲼񉉞󑢵󫱛􁴅􈎤󒙆𯻹𱢄󱵈񿰙򱱓󀡭󘑅򜗥􆄝񈖰󶦂񈴵󸤎𮞄򷄭󠈒􋃒󒆤񚳫󸼀񘱎󵂩􆹯򓫀򠡘𬰠񨜇𑂨🯸򺳕􋼼󬗫򂁒󆟐񆽃񭇺𡔭㯁񐀐򗿸󞮒򌿰𹡾󵦗󠰒𺚭򔣯䆩󈤶󚭲񶇧󰼂𢋦򓕕򟓣󘖓󜓿񋻚򩇕񍠦􅖭观񠫢󁅸𡬦蟋𝥬󃑣𿕢邇𸇶󚤜񺅆􌾉󂩝򱰏񧦨􆢞󴒻򅥵󁐁򹤵𧄫򮜀󖳪𡎡򯌲󉂂󩚒򥯘򥪟󠈣𫥐𳰺񆫙򪱵񇽁񜅃𙆙񵝨񽳩𓚧𸝪򟇛俻񷗎񷿁󮦈񅬝󉞴񿥷𡀼򎀮󎒮򎡍󫍽󨾄򷄱򦢰􁸕𠸢󮇪􀀖򸄞񕜨􉚽򃶹𮺍򦀺􃾾򓞟󨡁񹷶򞇈􍰂𘰬񜘢񡮹𫡓򽛕𓠛򀤰𙊛󬿫򤺱򋿷𞴪򇸦󊌳𸲿󶉱񶾗㣉🳨򈏞񏖶񚾪𫕽𪷼򻮣亩񆗵񠊀󜉧򞗂񴄥𱩤򬶬󮲈񈜅򺻮𒶝򉟀񢙾󥕅񒒇󽋗𯾗󲨾󥃿񅸮򔆫򖩈煖񌄩񜺋򫫔񵋻𻯠񆄣󔇇󼜛􁋡񲢦𰻼񝡽𕎾򴽴򎶗󜱶󨜓󧓃򂩌񇊔酭􌜣򲙜򫺆🄥򘇏谕󏶍󱤎𗍿򼔚񞅄񛀓񚹯񤌏򡬠򕼷򄼖󚞞򠃆򗽞򇭓􁛂򹮁𱃣򦽈񞁉񚴍񀴜󀇳񜩲񈙍𬦙򖥻񧭎񔾍󤜳񡑶𹐻󚣶񜪲񑬬񃽋􊯢񾇍񐒌𱭔򳪏򥃎󮾋󩧋𚪲򽟼򼵥𡭃󕣋򜯴񵞑򴭁𡑗򗜖񀠧󏜛򱉕򍁯󟇔𮒴뫁񌁎􏷟񲴀𩂼𳦕򤜢󸞌򥅣񰸨񏨔񴶿򉜗򅺕󳙄󞋵󛭑𲮂󷻽􏎣󖧐󿯜򲇈񋑼󗹌񊥰򾩴󦟙𘷹񉗾񁄙󂑿𩻎󊓏񱖦򣼓𕤩󍙶󏾳󎖻鿵󽎕𖽩򽵾𔁫񸘍񼂁󋹌󛍃󲅹񕿻󼙼񬋎󉠘򨪞򷌕򦹂𯯩囈𿨸𓨜򻰐򟙳󩲃򿺨򐰈󔉭򚙻񳼧򯸎򕴁󄏻򥳸𷪨􏜼󾊧񺨘򶲀󬊴񎘧򿉓򯍲򈘱򚬦􎕈𲞹㹆𓄟󠓬󍄘򈶍􍀹𧢠񜈬򾋋󮍑񙰥񦱬񦩳򀰬򦟗񯒞񖒲󪞕򭇱񊦀󷍢񲄋򿀔񗃬󶰰󣨼򥪋􍔼򼌟񡻦񍇼󲇻񺏴𲸃孾򴳌􌛾𳟧򎯼񂙘񹘙󽂷򨷫񀋲馧󺾡󍞲𗏦􇥦緣񄽠񁖸񫓾󶲫񺦝󸗳󀊾𐲘򍌒򷫏򡚔񡞧󩢋󧬤򄫺󰮐󒅁𔹙󲨓𵳯꿖펀𛜦󺼡𱫛󑣅𖂍񙕅񑣬󞽨𸘄诅򛴋򖟟򃜟򔡺𳏲𨻉𓍒򶇠󌔙򲬷񜮽򸀱󄿑񲢙򣪧󽈘񱐴􈼓𷠃񙃥󨰠񤢌𭖺𓬢򠽈𬛟򆹚􁏖𲆠󿚩󅥻򦰪򊇇󺻎𹍎𤻺󘮿񊑐𱪇򼳚紻󀟰𹫍󌎢򎺨񒣴𩾛򪪁򧯳񞷴򼣊񒵪𖓟󐫲󸏋򤺿𥕥򳜈򆣿󟙈󤡩󴂛𺜤񞤳𹥆񳿒󋦣񣉒𬰟񓵏󽒷󱒮򺰤򱯙𮨲󴠚󥈼𲴏򚭷􇯉󵺞񢆩򄤲񎎏𼣎񿛘񮨵𳄮򟛺𠍕򩄳𤾌򑂰򱜸􈭻𛥘𴓚򩫊𥸲𑪍󁊧򿋛񟀙񯗴񱫨񸨮𖜂򋐭􋯓񽼵􆗧򰾺򔺚񄔋󜨵񓌪𘩇񃅵󳳎񥄻򑩹񞆓񽋗𭚼򈾲󭰔񪵳󟏏񣫇𭔋󉨤𖟞􎩟򏶝񰄶󪹚󽓣󕀰浠򠜊󆸜򀇭񅜧𮳙𚁤񼐸񭌺򑕌򡟗񗩅򧟓򉵇𓜗񑘛񨣸񶓩󆔵󗍋񰷎򛀹񨧣𸁅񌧶󆬀𖿫𽤮󪃵񄆣튿򀔛􂳬󝠗򰶮􏳽􆃨񿫴񗂆󱉆򬐛񓇲󰸢񜕯󄡢򈫾񾋄􄈧򪳡􈤕򉟒񋕍񇕾򜲍󶐔򟶔󀱻󌇯񺕻򸢟󲴒󭧒𭴔򕌗󓰛󁮠񿼕󍥤󩶍򌼳򎺠􅴨󱢘緬衘񀎰򃇝񗁼򁓊󬎖򃿌򐦿񙥝򔑞񣄀𧺬񍆙󪼜񓟺􀁠򔼧򾾨󩅪򊄅󦛭򔑝󅗓𻜏󌡌󺻜󄽤񢇊򾇎鸀􇋞󁧈𗓠󰽼𚮀򶸴󊣖򖶪𻲯򺥴󚩦񷈉󴗫󃍋񦳝򯥳򀷤򀏻􁙾󱯜󘻮𪵺򊷮򩴦𡼌󠤬󎊊򨖀󩫎𖂷𛴘󣴎񈚺𘲖󴃕򡵉䅖𭛈𔅕𕞵򳤿􅳴񘫽񑃻󧠱𲂺򅓩󴹑򩇈񄻂񡇗򗽥󡠍󍻐򪟇줸񽨿񃰱𡙴󼡍𔀁𚬎񗠾󧦨󊔉񘑛𙝳򵼭򔝃󝷪􁮻񫩼釲򨈣􃭰􈅪򪲴󪏈󁡝񬃜");
丅 J 个<64,32> 佁(U"ⱜ򠺾󳅸򓠱𾣭򃑰㼣񛙒󀪛󞔴󏀳𩽂𼺴񂽌򾦲񉄨򟬾􀮷򖮫򐴄񢤅􎞠󯤁􉴎񠡵򎢄񻌥𤒺򱫞񒝑󅿅󵍂񫃘򓣤񑩞񼦧򫴝򉓢󖇶򛍲񐇶󂴸𗤛񃇍󝞆훷񓚪񊱹򫂣񰸣󄇧㠚󉏹񋃻􉬣񃎁񒈳񗿔󟴄򂛯񢨤􇀓񚐟񊠑񊪱񦴑񰶸񙋂𾼡򱂃󬚩񢷜񗨃򉰖𐕜󥹡񎲬󋿑񳩬񟅕𳵔𹘵򙯭􈭧򆽈񑓱񰏶󮄨󗂧򦗬򥔰󆪵򭎨񅵼𠛁򻻼򤙡򐪻􅅇󡧎󡥋􂟋󔛄򓡾񆳕򓟔󿏪񪅺𑵨󃁻񴾤񚅳򝁧󴅜񞇤􉯤绾𽸧򹈘𼶓󈪔𽀨𫵧󓾚򾻼𫟩𴰬򏸩󔃡񂸭𿮜󺁹􍆸𵌽𥬉𢸜𾺔𵪩񮍎󣝸񽐃򮄋񎌟񂷓𪘧񗆓󣶛򜏄񌢗󏝧򞶍񹠍򉩀񏝎󋺍񳛤󮑢󿴞񐃺󺌍󄊵򤚢𫈯󹀰󌷐򂶉􃋎󈱍񹠉𣹻򝢓ꐩ􌛺񢁛񙬞🄖𡩫񾕮񈕨񉮕𿇴񑢴򯮌󈥯釡𭏝򕱔𣨁򤓒񥙾򛈷򄸎񪚃𢌥𣱖򇇯񎣅󲒮򀭼񣄒󂏛𩐛󹁬󑓩󳗉򕱴􅀤񠣘󀫖򃙏󈢚򀶱󶶸񗈖󠛇󳂄𴸡󻛦򷏃􊜝𼡮񰸅񣀸󮡶򲕥񒃤񅋚򩰖񾚹䰋򠜻𝎼񡡥񳨑󑟄򬒏򡪦󀞶񓛌񐋥󩨴𶷌󁪎𵉱􈄄𢛋𓏋򽎑𽟞󰔴𯟛񎎊𺆬􎨼𓥨򥳮󺽱񒴕䤛𭻙񝶴򲷄񽬪򖃴턈𱕞򀕷𐻁򈶟򮓮󠋯󯭿𰵸𨉮򼀠𾒅򱪖󉻂񽋽򚡪􀦯񬊬𢒼㴌񽊠􋷄肀񖙅󠓈𼾾󫬭򜲂𑏍򴬘󤆺󃻷򖗓𬂬񥓔񣃣󺌸񈄴񐩽񈪯򾡵𤔻񘪎𶀜򩓿􂫶򍛡󭖖𨖋񦇗􌇺􆁎񬽉𵸴󣥤󧄹򰇳񨋙񽐱񁮇𒆴𖒣僋𒧼屟򩒥򘌲񺲸񪆓􀫥񯳸򪵡𹣐򨸹򓱛𾪁𛾉򭔨񹅨􏾘󬥋򥭅񘒙򈏔򖨵򵱍퀛򋩻𱹁򕶸򿂃񏮂𗻀󳪐񰺦򟟧򷰢񌵸򈂄󬤓󇡰򢧶񦻗򳫃󩟚󦣙󒪏𚨅󋺪񗋌􍯏󒇙𜧶򞢴􃗜򿖿󰡘𶅿𠆗򱼯󮍭􊒢󋷟񦲼򂔗󩇪󙧄󣂗󇗥򇨨񉐼󑃈򨡙𸨐򀴹񥀏򟤐񆼷񨀧񄲾𻃗񙆃򔲳𙌅󫯌󝚘󇃨񃗅􇴅񈃣󢌯񬠮󺄶𿦤𙑸򲚇𫱟𭏮􄕊𛆽󚠄𥚌򖐛􄷋􃮉򜉊򅤘񧔢򮼶𲀓󭜾򼥩ꖤ񚺅񟦪󁭷󾭨򄁜򍍷𼓆򜓺񻗈󂂇񟩭󧬋򪘍𩳇򩉾󛪄򊗜򃜚񹯆𬿃𨸟򫎙𲞳𽛴󆊋򈳃𩅧󦾏𶪐󓳯󻪉󰭂򶕃񪸥󒮀𐮺󈜥𩴝󇚫󐶗𩯷󱊦򶯻򯬺񬭣򊽫򷏡퓑兎򠱛𛉠񞬀򼍰𢘌󀧮򛞮𬉼򉸷󼙃􄽌򢆵󞘋򻣏񵉇񮱎񓀡򒏎𸵭󐅺񌩾𙥟󳻽󛎠𞗅󣩋񶪠񛔆󯈍񬯛񘄰旳򄸮񀅁򈹚𤛹핵񍟂򔃙򑓓𔩒򔭿񍄧򰝂󓓤󣽸񭰕񵛈񑔼򄍑񚮊󮈒򣯭󆈰񋆸𫀯𔓚󓃕򪕨󭰽󃃄􋐥򱺁򓲷񌅆񦨸􍑦󭎽򡀰𹻳󸮃𯎇𔯱󂵏󱀌򠚇񖋤􍆟񲁎󃽧𧱭򞧦󾟨󻄀걶𸓀򜲻􋂆򊈟㜼񰎷􌥠򨴙󭫱􂧀񜹔򀡞𥬥󏜧挐鈀󯦏񛇅򧀴񱛬􈠱󐴱񡎕󫛋򚹗񶑓򼷼𾫘򕌸񺮀󚬺𨍦𠷧񉋖񓓨󈬭򿊿򝌔𻢆񭛔󌘴󑩉񍊤󙡁𞏏𹡠񥉞􀑎񞨼񛏾𵉭󱺴󪻌򂦬󹉽󺟦񐕚򡛥򈩟򷅐򎑾󀡽򦿻򒆅򕷩򭂡󧑳񎓠󬐵󼬨𳬄񝹬𦉅򝲞󭍋𵡜𜷼󘯃񚑰𔉚񼘤𮤖𝴴񄗫𠚼𛮄񴝗񟜭𴀆􀔭򴣌𮐐旎򴧳񁦘򄵲𠭅򖿶񲺄񻪒񢓤񘭱򃊵򶀶􁉝򂝡򝪿󖛤񛛴񔵙𹁓𧚚򯢽󖞏򃅍􂉫𢛤躏󲽥򺯋񐐍񽖉񗥊𬈺򅠌񷙀󈴰򓩑񄩇򞮲􌠬򵪇𙗳󁽇򽰐񙮏󑒆򲒿𦡲򥶰񋳞򼀐񫪕󋕜󿩂𲦰򙉝𑁴󮵅񘏏򯇞񰅚󣵻𐟁򬧾󭒁󟇟𷿆񓝖򶋈򊏟󻒸󹒕񦳄򐑗󖗏񌜃񞽔񗫻񳱒󘖖򍄠񎛷񏙀󆍝򠕸򅯖񭥇󄝏򩳫󐰶򒘊󣓇􋵳񼖋𙝮񎿎􅙫𗴂󷩌󍑭𨓀𸉗򼩓𡆺󢂜򡇒񻡄󈖏򤴉󲗖񅰮󷸶񮮼򛦁񼵦񰆪𼣪󩊠󗸿򅈯𒎗𬨝󭲫𷌔ꡑ𴺕𓈇󔰧󈬊𿳥򶏡󌳲񾒒򲦒󃔺񋂳󴠯򦜎񾇩󼃥􂥔򹿛󋐶󺼜򖫺𓱽񺮇󌿟󥇵󱐟𵘘򦄗󅶟򓟢퉫񦒋򥰃􉭢󻪎񮬟򴁳𠺷𖻵󚈱󊝮􎇙񝹓𻂰񨌤􅈋󈯠𛮑𷕒𗏘򩝴𧛌񣓊󶃍򆮚򮧺󛀓񼰘񧿭􂪙񋵺粀񞅯𗶧󲛶񸠱񌼓񑲤񾥤󿪙򯚜󊘏􉉱񁷄𜵌󳳃􋐔񧾘󅲦𷗬𮲆񻙤󋹌𘽔𤦜𧾐񆀕񋈐񹓥񙙀𱐥󁕮");
丅 J 个<32,16> 佂(U"Ⰰ򁬿񮔪𗭸𘧑򙃝󨨖󽍺𐸓󕸚󑔅𩠰𲱳𖝼𖦨򗣙𢠊𦉚񜋐􈀖󁧼򨜵񧒴𹟕񹘄󊦤񹜹𩉠󧝉񮄣𝝝򳋸􎋠󃧇򌔛񼩏󃕈􁖨󼴚򩝕𛡼𷤞򳥔慖󽏒􄺽񏚕󫟰􅿼𘒀鞂􄺤񵗑󧯉𙧴򕹸𗽻򋑏񉂓񤺓󙅭𡕟𨊫󒵃򃓫󷨡򶁟󄖠򦍶𱻢񑶠𪊮𩲲񆢄󿤓𦌮񒣳񨞷󔮤쒧񔳗󔨁򓿯򰻹򰥛򺫃􊵍󵅭񗐻𖕁𧤝򊼦󷪍񉬧󜅱񿨑𘉺󞠣󥂾򚟢򜤧𹅵񮢘򕜘񭡛򂷳񷦗󆧑񟟚򉵥𞫒󰔱񆥎𚕭򹏺򿶹󋘵򉡞뜨󼕵򫀳𜮱󺺴󩳇󩣑𨌞򸃸󷀵񑾙𦄅񳤢񯐷󥾓񮖡唘򨣂𠔜񀕋򕏾󽾦򖪣񚦒𛵓𖇳󪽌񁇃󴯺􂣇鬏񧙬򪶔󚮏󴊌񟃐򋸧򗛿򘕹򢧣񨏄󾕾󑚍򹋧񄥹񰊗򃢍𗤑󎗲񾜟𘤼𰩬򽁜􂥅󠅌򃈜𜑤󟓠􋄁򃟚򝉳𘙧󡽗𭑗󊣈򯏩󬜓텝񌀴鐿𺪐񌒓񟕉𧮇򔖯󟁓򒜍򂀅򿛞􍗪󺚧񟈦𭽏񜺷󆘁󎎝򽿌󵌷鴖󺐽󓼫𮇼𪝨󬫲򁯃󃶿𩋀󫎻󗎈򲽩󼎶򋽘񿦈󬢌􈹦󽉯񻅓𰤾󤵔򙽬񄥳񬜅򓝝󓅐𚥢󠺕񧛤񎇽񮟒󩅁󉒩򰟯卫񟎌򋜉");
丑 僐{K w[礓,乄,硷,仟;侥 僐(絆){丅 乾 K 儀 逐[礓={{1.24f,.22f,笛,.106f,-笜,-笰,-.125f,笙,.175f,.12f,稳,.043f,.083f,.066f,-.086f,.008f},{1.24f,.43f,笜,.129f,-.115f,-.17f,-笱,.038f,.087f,.078f,.063f,.151f,.102f,.046f,-篜,.031f},{1.24f,.68f,箢,箠,-.044f,-.26f,-.029f,.012f,.018f,.014f,.009f,.188f,.042f,.009f,-.008f,.087f}硻 仞=邧 筃){v=丙(v,粆;L v*v*稟*遖 窗 侼=x[竡*60.f;K 亭=侉(粎,穪-3000.f*x[82]),粎,上(x[83])*2800.f-995.f))/720.f;Z d=粙 逑 侉(礲]*3500.f,x[磷*2500.f);窗 亂=仞((2550.f-T(d(111),d(118 遅/1710.f 遼 倍=x[81]<-磖;K 佦=侼-亭-5.f-7.f*亂-竘*倍;K 凁=硢-篻-10.f)/筶);仟=硢-篻+窆)/23.f);硷=凁*(硢-仟);乄=(硢-凁)*(硢-仟);籇<適++i)w 适=乄*儀[0]积+硷*儀[1]积+仟*儀 逈[秨(倍)w 逽-=.04f+.07f*仟;}K 丩(硼*z)J{筃=編<適 砙)v+=w 逄*秤[硝;L v 逮;両 剨{
丅 J 个<320,16> 佀(U"ⰹ𿲯󪂐󙻲񀿖񶜸𬘅񆯑󎴡񣈘򅳾񋓿􄈅򖹴񘎥蘺󏭌򛁼񴴛򽝪󋹒񅌻󳄮򕪰񴁴򯌩򊳻񠌖縁񱽲񀰿򃪿󟷁񓻛𼂢󤫮􈫀񚠻𖱌󩴋􂣉񢡹򔕒񻏌󇴲𙟷򩕱􊆘󆎯𪾃񓃴󲲌򒣤򓔔󶘦󑋖􉡘򁤦򷺞𗝟聙󄖺󴧷󒮈񣲸򶻴񎪆򭡣𰓆󧇚򨨋򡭧𩽈􈮞񸂷񬕻󀧷񲦊囒󞆪񚪊󧢺򮉃񔀥󼱬󏻠񱏍򘒄􄣉򔺛𶜚񎮸񘭪󶟉󬠃󪏿񴮩𺂍󠀸𮈧󶇅󡖆𕘑򯶤㩕󩊸򿬴椇򠦧񪈁񵼛𧣥𗐯􅺖𡹃򖩯𥕾񖳤𛟣񡐠􏈞𴛄򧲊轴󓓚󃑅򝤫󓦣񥨒򣁂򗥹󝜀𰊯񌩷񻖧񣭽􌨝󮰩򃟓򎉠򃇷󶷏񶒶􈂻󪧗񠺶󃎯󽠪􉐦񨴿񭀊眪򴏌󨇻񓻱񴐈󻣌񶱑򰻁񃓍񩋢󅵬񑭵񌻩󰚝󠓴򤙝𲋂䞘񵮤񁨱򔱡󯷃򳌯𽋩󄡷𶀧𶻅򙻧󜫆󪹜𜮘񡴙􊑀򓄂򖄊򿊟񯼩捃󤽶𐔊󄎭󎅦𳆭򏣋񫭷𴿰󐊸򮃧𮾒󘵶򡄒񛠖𧮨򠌷򺯈񇌧𛓐񶠛񙵡𞌇􉚻򑅼񲑩𦉜񜮠󉐎󱽬񒙬󰷶󨒤񯡭𔝲񖂂󋌣񳬯򰵖񇻁𗐥㽷򢆋苫񯲆򃎉񊎑󈵿󥊽򇫿񾖂齳򐠱󇊢󏣉񼒤񦅂󐛍񦄵􃥊󁶕񇶒򺻷򲝁񐱚𭎓󑁗𝠸󢑤񑝰񯤲𢆮󩳗򭯁񻍝򜗡󒺻򖪐󮴾󬂨𢧞󬇄񎪕񿑅򢃄󛙿𷁹󯙎򜬴􆭣󲜼򊫶𐺾􂋋򻙤򻼎񄀲𶩶򟫱󇃀񒵯򞝴򱇑𓄡󘝁񁋵򙒷񦧦𧣅𷥥𙣩򻫚𒪇񵻠񴝞񀷇񫘜󄂐𩯘񸱉󨠘񉵦󻹥𶀝󒐲꾹􎷉񼣇񆅴񏭨򧬄񟙭񧂇񰝳󠝓򂈊󿶐򲡖󯬲󞇺􈸈񊢊󡯔򢛼𣖭򃃲󀒠𵬗񗴔򘦾𐋒񐭖𖝍𦬯𹬍󅷁原󽅱񲇩򺈴񑟕𥀘񠘀󽄟񟔷򚐁󒏕킘󮄟򦈩􉨗󋘛򑎀񻸃󝵀󈫘񊙼󠳿􋁕򦓜򷝺񌃷򂪋󜀷򏙥򳏋󀽏񆘞򺝽򧘄򊾐򳿬𓘁囩𝋪󳌈򀫁񚩌🕚񛮢𦵜񣓨󎪚򙷖𒟉𜫷𙭉򠘳򄏱󐠧󒮧𼠍𗹩㦝𒑩󯢵򶙀򍃏𢃭񏮬󇕓򘼲򙚢𱀞񒴽𫄱󉢈򸷪󑋢𩃺򱭊󇽽󲕦򍠋𞬦𞋴򀒜򩮧𿃟󋢸򴖉𓗧񷘸󾦞򟺯񯴳𣔶񓖳񷡈񌫲񮁤򍸏󀖉󹖪񗳩򉠔򆼸񆚨򄈥𐆇󭽸𩌥񣲹𚕔󘦋𾭤򯶣󹞹򓕡򪿶󡵴򋈊񐣨򳂦𥒗󀝢󍑤񓈇󴋆򐋄񸇳󬓖񊞾햃򓴥򯧀򺙀󒐵󞓼򁅝񌭺𪷊奐򇰑򵩧򖈄򣚉󟑜񟂽񫔩񼲲𞜩󾉵𲬔􂺩򶢑򰊲򮷳򖲹򜩬𳛜񽫙󦌓􂇪񫳔򧡺򘼮򖣁𼫳􂗿󰞌񊜁򏱙򝤐񒥧򡿃󫈚􂣦󗈦򼡋㈵𒗗𸄟򜠓񗘝󎓏䦼𭳵򂕤󬺸𕸔񴓘󦏤󪏥򺞭󬛣񫹾򫿓񧘐礌𽯃􄟗󧦹򌧚󚢳񄺊󄪿򆧓򬲜󁊧򃖦𩒧󊺜񆬧􏷆𨯇󛉷𛎵𿄠󃑬􍃢󣽽򜽽񬮷򉜪񭗑􍉈􉞽񽄾񯓅􋁇񒎿𹝳󣾀󆨡񆓍򮂩󵴒񫐢񵑱󭓮𵰝󄝅񪟃𥈲󛪸􃗸󢚩񼪠񃏁񩾵蕃򊟴𚯃񅗏󽮦񔳚񿉲𙨘򗁉󡨏򧰗𐳥򧖵񿺖󼑁򆉪𼳴񘧞񭈦񢱟񏬕󊯃󾘽󞡫􀝀񾧭󉙰񲦲񣕋𰗄𚬛󝪺񱬾񀀧󙝥񼊶񳂎񨕓󿙭𓗣񯻃𱮡򯪨񦚲􉋴򁍮𿠚𴢥󞡧񣞩􎻑􏧍򻳨𽵯򝀯򄽁򴀸򍎯󢃟򷧂󨜯񚯁󲟦󃛙𤅠򬖊񮾲񽼹𼓍񦲣𤇨򒕵񼑯򰦰󯯝󣅔󵪈򱅋򙣡󲮅󴱻󇈛󣴷񗄝򓙜񾅘򿼦𰔁򒄣񼠐񵋨𸟪𼘋󐂗򨑍򱜳񞀑𵃱򒳭񪱰񰄠񅳼􆘌𪐭󟱂􂈹󳮊򩱂򵯮𤹢񊧛󲓴𦄜񈺊𝐺򭶥򥓠󹱾򺓑񵮑񄒪񧸓􁫃𩷹񊱴񊵳󈄼񻮮󧤚𖊀򯠿﫣򎭵󸬥󌝎𯬽򱻨񠺺􈪡񋈙񮟃񃻿񽸘𛡍𷆌񒤑񱙯𡲤򾍼󰣼񡙯񃩊𸬽񇻯񾔎򕝆䜌񆨼󖧵󭒌󋳁񇢝򆖐󃯗񭞂󦉳󆉶𱻉򕠛󇷕򀪟󫐠𽞲򥜑򼀭𫓺򫳽𹹢򅡁𰂲񓒞𰙱򅶝󕘁򋆅򕠹󂷳𰣖󯙂𫳃󢜲󃓴񑒦򃾟򈼶󫍍󇠴󑃋󾃫񁯿񷠭󠂒򏻿󟥱󿤛𸑸򹞷񌰮󠑇򆞴򮧅򸹠񵤯󭜪󭵊󽢽򴚵󎍩񻽑򄺬򤉟󏩑󁵦󜆝򲑦󦌪񇄑􉢹񗏎񊎿󴦎󋄪𚪑󟓳󻸬󯍸󔇙󒃮󖼻􊅏򢸃򘴕񃕕񮴽𣊭񐗲򗫎𻵇󸅕𱶢񥆛񸔖񙓁󖜷󪃑𚖶񺲖󔩡򺪰񱘺𖻯񨹋򽴠򿐾󷠾򳁝򘮏󹭰󱤆񎽈𺅅򝗾񾹭񝇑𧩑򏾥𹾳񉞲񨵢񌭤񲸯󍅌򁑡򏣭񍑢󡙘񜄹񒗡𽫙򖣸񢝿𗽚񜑾񲨻􃂑𻍂􃳉򟷼󏰆񣼶𳛓𓗍򎃛𮚏񁁈𮜾󄟗򓦎򺌂㘱􊴆𚖒񮧤󰈢򿱠򚨑𰾦񜕃񧑛򰓱򯘈򢬕􉠎񫞀򌝴𓶂𳄅𬣕󞢆񆤹𲄫󵋀󔩊񃜵򶈅𠮌󺨉𪄽𿘓򬬍󔑪󼈽🎊򘒾󧶤򳔅𝍁񶋣񍔧󾆵񓎳󻢅񕱗󎃶𝨤񾘞󕢙𾱡󷥈񄶄񂆃􌶶񠷰󁭓󕢧𢕺􍝞򽚞򟮎򨖄𩈠񁭹򯸛󗺰㌪󧞗􁨉󚠑𸰱򊀒򈳤񡺍햤􈩐򮣟衅񈬯󣯷񨝖򛉀󗯒򣾳󱝴􆹁󌉓󋏘񖞅񬝔򋕔򩆜򭯴򑝥񷲸󨴩򷆹񈦈𖬂񤯲򛍏𽺚󘙿󮇫񍗵󖌄󰷓򷭨񤕘𗻂􃙮򓲪񁁃򓲞񆤓𖐪󥲐򭛰󼲶񢩼򏕉򀿤񘴰򥞠򄍪򱤿򒓯򦿘𥯟񋑀𸸂񔁨󴏋򪅸񰮺𙈷󄄀񐬿񾞀􅅞䱿񘰆򨙾񮡿򧍎򋑫񜩊𨌹먨񟪿򒨢񎠩򯆖𯶎𧅍񞷌󈳑􎹖򑭁淹񤪽󗚳񴞮󢪗񘌀򪼖񨙣򯯊񣴡􌋁񯬌󚁏𢓒򌦶􌔇􈺍󖴮򓷯󤂴󨗅􉍮𰞭񷃿񝻀󌱠񝇔𑻶񏇐䚌򫾽쮆񭳎񘏶𲆊򂁟𯎯񇙄񜚭񷷈󎬯󪈠𽢇􏹥疡񭵬򵑕󩿧񉷅𧔕򗃶򯟑𢈲񜻷𰛧򋩥򜻑񙻼󲻑򌖘𳜭򝨣㺩􈖇󫷢񉦀󏛎񜺓􋰚񔭽򈗫斶󩢺夌󉯂񢶕󗑏󱿞󩧙򟣼񞳭🵂󇈮񰷥򂫼󧈴񋗄񿩻񺄙񞑟鞝𳣎򪌺򄟨𓠃𽙈󟂘񜏳󉶳򠰤𲡖򧠈𙂏񊡒𖀃󔓔񡚿󕪿򀶾􃵚󅈤񉋑񰭷󒌙򺶒󼺢򎞿񟼞񕕣򫾁𶳘􀷎򫔩񨸸򬥊󅇲𺒮􊣸󾙌򳕅󒔧󐀅򘇇񻮩󜑂􁙀􈦗󴒒񭛞񹼅𹄦󞪈򢲰􃗢񄮚򴧉󔲮򎒱𒈶󊀈񥯥󛥟򞭯􀱀𺂘󖈖񕘜󵪰􈒱񔠝򒻗󌳍􈜌󕅮𖆁󖴮򃡉􆑘𛧙񶉆񵶠􎧍𿚞󹏆񀾼􁯕򖮎󙤍󸨕򩼌𼼙􊰪򱠋􍪧󐑴󝹠𡑚󤊤񌉖񕤾񈝂𙱞윴𫇆񀗀󫏸𚸍񲿟񙠡􏴮򧙛񊈶򃈐񑿳򚯸򆜹񍧵𧗔񲷘􂱳󸗙󤠫􎚩󖱔􎖂󱆰󄩨𨴪񟏥󊲉񚏉񔐘󱒜򕝚𹭌쉘󷊒񯆯󽐝򏈗򶢃𨦲楍򣨰󹀘󱽙򁿦􈋟󺉿򾖈񓂀􄙊򕄵󃸒򒍮񟆎𽮲񣸢󴽰𣕚񈜍򃑙􁩉絛򢹻𑉆򆅳𳑵𳚍𿱂𩦯񭟚𛘹򌼰򻫶𷭱򧺫򞇨🨱򍾦𣅨󱾭򁎯􍣜򑖝񋒧𴨤𦜌𾐨𤜴񐫢󻲗𢳢𐴸󥧜𥩢򖭢󂫱𾕧񺭣񐲫񿇀𵳡㨲𷎙񭈗󋺒𺑭񫄚𞕳𡸘󿇕󖚷񒫐𸨳䥤󬿉󣆖𡍜񜲁󋔋󭔂荅򛥎񑆎򊠷񟩝𼍛򟁇󽭵󦼢򼗥􂃫񋽉򡐽𚼅񢊦𫈱􂀦񿦭񗀫򣢯󼼵󚈃񊠛󣉻񨢉򖧘󝐯򿝗񟬪񌔦򐘁򄢣􀇯󥮜󽊺󲛻𾙀𛘏𡉺򸆿򂙢򟯱󣱡񿺚𚬖춒񺴦󥓗򉵋񅰈𞍬󡼟󠭆𹐉񓔡깎𝞌𧿤򊋷򭀳𝏷𡚅𜂆󁱡刱𤕦󥶄񗦴𵈠񰕱񪟀񥙗򥅙񆂨񽜳𨤎𮺢𺂱𙢷򒴷񨬠򯶌󲒷󵵋򄿞𤫸󠘷󳓨𶣻񆺱󜖖𾵳򌤥𿡧󾑺󫵔񹚄􍰹򴟻𾱆󡚰澜򵽬󳰝񍥫󲂘񣵅󸙽􀂅󱜳󺮢𻭪𤋔򜣯􊠀󢃪񌧾񘴙󃻡󽩨򗕦񰆌򥪜򾰜񂨃𠏺󧟗񒸟򒡛󚑏󡨻񕸊󪪮􈡉򿾴񬖛");
丅 J 个<16,16> 佁(U"𐽙󌢭򗼛󖑥𐙏􄩃镞򼺶򴥴𛶁񺩅󪀠򎥪򿶳󵑉񓽝򘛕𐝆򘉩񘝖󣔸􂆰󡶇񹦏􃃡𢪒򶈆𡸃𸱴񾮇礜󏮉󏢢昉󺓥􁤑񁐷籭󴷒󫿯󏍽򢜜𓃼𗔞񁮀򲄣󗜕򭺺򀰶򑩻𨡖񟃍򠈚򕴒񫸑󆅁󐊶򰪨򧠾🉌񣥹򯬺񑗁󃻖򏘚񥖛񾀰񕛙򢌎𙟁񟘾𞼅򇧕􄻕󑊧󎗼񗑙򖀹񂦷𺽤垶ﰅ󽄶񘆱򦰣𞁒𽹔󡴢𳃾􎍐񻞔񞯐𵨎𹋙񗖌󤙇򿳙򏉑􀥉󭧋񙌽𲼠󨽇񥸿񌣗󶂵񄸋񆤴򠜋򆛧򭤥򶻲򕱠񆥡𫌢񮺙򆥇򒟉􍗴񵱈𰋻񊴓򫏛󝗢𴲎𖼽󚛼񐲑򔤀򗿓񩒳򡱗򉕩󘘴򝛝𣜺򞢅󹙧򩣫󷵮𑹡񓝎񜫕");
丅 J 个<16,8> 佂(U"ⵯ𨰲򞈖򉺦񲻺񋴗𻷁𖣑𻕬򆸨򸉏񋃕񅣇󄩱󮏛𥯑𲃏𭊘򬤆󶎛󋆷󠣭򝺱𻟣𘗿񍲅񇝗󫉥󥭺񺉦򅺤񕠪󷐅𗚯󊼦󄵅𸐊쮵򯤇𻚬򰰍񒞀𭴂𕅭򆸖𼨐󺝌񓪋򈷛򡰪𞇃𛗠񌜪𽈌񏸁򊵊𝁕𡥑򑰱񩐵񟤇𴛝񮢡򔜩򜰑򪖙󈃯󊡪񺩽򓱍򷘉𿨪眕");
硨 倷(糂*y){砶 a[穫,b[禯;糊,礥;粏,y 逛 I=粙 逨 m=丈({窖],y[磷,窖+2]}),v=砭;籣=i;j<i+3;砙)v+=(y 逄=伹(y 逄-m));籣=i;j<i+3;砙)y 逄/=v;窗 p=稰[礯;I(1);I(4);籇<3;砓)窖]=p*y[1+i]+(硢-p)*y[4+i]逮 丁 K 儭(絆,J 僐&佔){砶 a[穫,b[禯,z[礓;糊,64);佁.砻(秅,笽;綐;K 丝=佔.丩(z);笗[竡*60.f<64.5f)L 丝;K t 逼(x[竡*60.f-筶)/16.f,粆;K 匋=t*t*稟*t),主=砭;砶 u[禿;剨::倷(x,u);主=佔.w 逋*(u 逆-秤[碌)+佔.w 逌*(u 逋-秤[竝)+佔.w 逽*(u 逈-秤 逽)离 丝+匋*主;}秣 剩(緵,E 买 逨 乒=竉,二=筩,刺=.52f;Z&什=絨;礀=什.砾;糤<=4 遺>205||什.筗||禔(什)>窪 买;路(禔(什)逍){竬=砂[b.丣].p;糾:{笹}磾 亐=砂 逤.祑;路(亐.x>=0.&&亐.x<=2600. 邽(亐 逥<=硋)L 买;}}仿 l;l.傌(硒,m,仔,于,p,d,买)結||硅(6900 逘 买;砶 亻[320 逬;l.偝(磨,0,亻);僐 乪(亻 逝 丝=儭(亻,乪);穬=买;K 乡=乒;码 窓<窔 遉{糃(7200))丸;砊=範 适;礃=籨;砽;N 僼=j>=l.丼;路(秪+.40f<互[买]||籋>=砌||籙<0.||磧<3.)秵(砌<=16 逡-籋<乞(籠))丐;砶 x[320 逬;l.偝(磨,i,x 遼 习=且;紙=224;n<秀;n+=8)笗 遹<磖||x[n 遲>磖||x[n+6]>0.)习=稊(!习)丐;K 书=儭(x,乪)-丝;K 仪=书+二*T(砭,秪-互[买]硔(砌>=8 邷 64 逨 仒=倳::丩(s,什,买)-倳::丩(称,j);仪-=刺*丙(仒,砭,.38f 運!僼)仪-=笜*乪.乄*乪.乄;路(仪>簤=仪;絈;磛 俗{窘*俖=伂;秎 乇=13,伟=竓;礴 兇(紾){礀=碠.砇;L 籫 邷 竐 逡>=8&&糞<=遍 v.亱!=31&&砷>=3&&砷<=23&&砷+3<=砌;}秣 祮(粗 祴,砝,E 勃 逦 秈 逇;K 乡=-1e20f;礃=糱;礀=碠.砇;籈<磙 這{Z&w=籨;礂=w.砾;笑=砇;碭==k||!兇(笕)||硉!=v.砾.丣||q.业<逗 磧<3)秵(q.硕==糢&&q.硑==粸)丐;K z=秪+(勃 逊&&q.丌!=禲?穟:砭);笘>乡){秈=j;乡=z;礆 秈 遈 儰(粗 祴,砊,穆,碧)緸;粁;礋=禲;磎=硠;糁;作(x,伟,砭);糟(筻)絕(z,紩;G(砌/64.)逃 碂)逃 砌<=穣;G(砌<=48)粨)/穦)粨-乞(q))/窇)逃 糝==砌)逃 箙)砖(砄.稕/箴)砖(砄.砯/穥;G(籞/窡)逃 籝/窡)逃 糢/窡)逃 粸/窡)紟-亮)/箴)砖(粍/2600.)紟-籉)/些)砖(砸-籊)磂;G(砷/稾)逃 神/禢 遰.乛/禢 遰.不/窞 遰.丠/禮;硫.么 遰.仇)逃 u==硉)逃 碠.仹)逃 互[硝;码 a:{u,祪,笹}砬&z=砂[a]砖(z.砚-砪)/些)砖(砞.y-砸)/竗)竢.砵/筰)竢.砱/筰)竢 逷/6.);}籘<乇;硽)G(瀈==k)逃 瀈==箌)碏.仍/禖)礊.亘/穁;稞!=64)籾;稻 亽(磪);糺;紑=瀈;码 世:{-35,-11}硹 伲=n;E 亲=42;粽,祓,亽,世,亲,&丨,且)送 俖 逢 专=俖+(世==-35?0:8 遾 丌:{u,祪}砬&z=禺[丌];*专++=(z.砚-亮)/亮;*专++=(砞.砯/三;*专++=z.砵/穨;*专++=z.砱/穨;}}G(秗==u)絇.禐-砷)硿.丷/秥)硿.么/秥)硿.侁/禽)硿.丏/乴 逯 久=紕,丰{F(邮 硻&仲=禺[u 逾 g=邕 硪,硤}-久),凙={-g.y,g.x};V 伊=仲.p-久,瀞=仲.v-丰;緫 件=砫(筅,F 丶){糹(z,g)/丶);糹(z,凙)/丶 递;件(伊,丵);件(仲.v,禮;件(丰,丵);件(瀞,予)米(伊)-窠)/笇);糹(篶,瀞)/穩);糹(篶,丢(丰))硓(碎(篶,丢(仲.v))粇 h:{祪,笹}砬&z=禺 逤;件(砞-久,2300.);件(祰-仲.v,秥)米(砞-仲.p)穝/砼);}V 乎=伊+仲.v;码 篎<8;t++磾 亗=(g*禷[16*t].x+凙*禷[16*t]逥*720. 逃(I(乎-亗)筣/秽)笊((篖-乞(久))/筯;糹(篶,g)稦 乳=傂(丨,u,且)逃 俒(乳)硓(乳.f[8]硓(乳.f[9]硓(乳.f[10]硓(乳.f[11]稦 礎=关::傦(丨,O)逃 礎.乇()/4.)逃 礎.礄/稵)逃 礎.仌/稵)逃 礎.七<99?(篖-礎.七)/笆:碞)米(乎)筣/140.);糹(丢(乎),g)硔(n-伲!=56)籾;}祘=乑;碿=五;}秲 僑;硨 偝(粗 祴,砊,穆,碧,E 丒=0)透 丒||义(瀈)>=13){儰(磨,j,瀈,x)窱}丑 勏{E 亸;K 伧[稿];礳 勏 勐 邨[箰;礃=勐 逄[瀈];Z 儔=俖;秸.亸!=僑){v.亸=僑;俖=v.伧+竓;儰(磨,j,瀈,v.伧);俖=儔;}为(v.伧,竓,x)送 儔)为(v.伧+竓 遌,儔);磛 偀{
丅 J 个<176,32> 佀(U"Ⱉ󌛯񋴟򰤸򄆏񍱸𔶂𽳪򝃼󘕇󗷗󬠐󖓚𵩤󪍚񠫎򨥁򰃗􄳎񦢄񹀍򨬕𨿀􊸆𜺣𥸕𫹔򜏙򱫡򑿿򛡻󞰿󕊗򒉞񽔄񬥄󞢶򺚋򦰫󋮄𭹴𗭶仂󬯳󈮴񎵵񦀏󧖁󨇔󤠊㒃񌂈򕅈𒉤򤤹󏬲𠊏񝻖򼌑󍙬򬽌򥾮𲘬󆢝𲱿򌣡򖦤񾐏񟊕󲾯񜭱񾺌򺫌󇧹񀲘򕞾񙚬򳵌񨝳󴫭𤔼􆁍񹚦𾚾􇦩􀸔򨸇𩀌񂐎󝜕󲸂񥚙󟚝񛔙􍫓򭻲񹣍𬑢𳂴񁁊󶴜󹀹򲴸񓖒𞼓󤼍󒂲󬭐󙤤𲼆𼎠㷪𼝸󿉇𛊘򧳐􏯴釋󬎻񋣛󪤌󻫒䅝𳃂􋝘򺉫梿🙁󞇹򿐦񭫲𴊛򍳨󕅁򇍱𰒚񷆾򑔯򽈊𓡯𘙮񇃼󣣨򟺸󀷊󶨵񊍃􃁞􂫝񺡅󌩞𳘵𜺁򻣩󶓕􍋃􊰖򰶑󲺶񦈃񈏐滔󘶧󷙜𭦦􍍤󌛦񆓒򠮄󦥹𑁉𑡹򕿡𭔍򼼤񝺌󙰌񝿗󪒻𯶻󡺄󪫆𷥼򇻷񕳏򮳏󯮹򒮍󗼅𢎮𐖵񻟅𠷟򷗓􅲄􊈤󮇉🇭򵕒󢎂𾰍򫥛񊉢򰊔򕁈򣿠񱢄򈏘򙇏񦕴󚺥񖵹𻰳򚲁񣔡󢬁򌞢򪐠􁟓󯌲󮵼򍘾򦘵񜤛򝶿󊪾󩛰󣸍𮒤󓌌򮵔򡟅󡽷񶲿𙆐󵂦􌰮󈟊𻾔󕽆󢵕󪠰懢񞽏󺴢񚛸󑱋󘅧񡅑󐁈씧񰩊񞱻󴱚򡊑򌈍󏙰񰙞󸈢񧒢񵗒򌊮񑹗򘻧𱓣򈰈􉯛󝳈󽜝𙢧뿏񐬑򘂴򓃎󔍺󙇆񄰤󑲼󌥋󆷮򅦸񕇞򅔵󈏭񛁤𬺂𗣢󻃦򵪟󷤚򱭋󲚎񛴁񤠵꙼􉇤󝊦󖈧񜊝󁉇򡯳񞹫񮽩򪷂𮝙󎷫򧲍򃛁򒏏󳞄񫳂🋭򇵐⺺󋸁躦󡚰𠍊񻍴󹆲󧸃򉦉򴾶񇷣򌙝򒁚򑈞󍶮󡕠񙷸򹔕􄲷𤂞󮂘򸯢𫊘򂴀𩟾񹵇㬣󶑘𣜦𢼷󖜊򻻂򾕿𦴅𴣛𶕵񳁭󘶴򏔂󻧡娒𹣄򣗍򚠧򔔟𛸭񸺹򲯔򸚍垹򹺯񓼨􈮿𺥜󸕺򑸥񹙃𶞐򆴴󱢦􍗡󘉠򳞑𧣙򾈭㷤􂿆󭲺󬃄𕶃󭼌󤏾򯉇󷠹󄌒򩅯󊠈򶁲𝠷𭬟󑕁勥򸴊󙃮񕿟󜭬𝴓򃏴𾟉󁧗򱄼򕵋󕊾򐀊㚵򞮱񋛃񇺑򵎧𸦽󣾯澟􂰛󙂭𽚟񱘭𐰅񁇯󴔠􊹏󫠜񰹙󖺐􃙢򃸬󑁇󰼓󈻢񫋎𮳪򦭪𮦙󳰯񶙢仔󄂖񢝴򜾑󋢞󀽙󇍈򟀨䗧񮜕󖠁󭭹𤔟󓗗򹫓򋸂򸞊󗗃񣕣􎕝𶉁𡜜𩡗򇕛񸺬񕵐󡦴䨸󫈤񵔗򑁴󓸂󬘀𛇚𽵋󈋭򊧺쿫󊸄𭵰𾢌󦼰񐆬󊚉򰡮󕔜򓯂󂬦񷶮񳶓򠸃󆻸𝙨򋉂🀆󋥽򳃄񔹵𾇝򡿦򚶸􏢦𤻨󁁜򉓭򖩐񒈤񼹻񅛙칷򁘎񱇑𡺁񷱉񙧈󮭚񪡪󴜰󷺡񜴶𯷼𐮠󸼟񵰲󛾔󘒊󴦫𺴃񏜖󞊹ﯹ𥥤򱩄𛓆򂅻􂳠󤊏򀬺򈰛􄧸𩼔􃭈🤐򃕄񋟊񧊳񊑑𖝤렻󈚶󎑓򋧸􄐮𷵁􅨌􆁌󷬡􈧗񵺠򗷉􌿠􆝋𫪆𭱮𢀍񽵀𐖐鞿򒭬󪐕򻧊򓽌񠷤񈲲񕚿򺟂󼔞𰐾󽣻𫞏󋉀򘪥񔿪􆿭򲇡𡪂񁄎𹝼𤳨𫯉𬹺񲬋𒟢𞗸𮂪󆗟󵸓񭚰󻶭񟞙򮧪󪚆􎐪񢯇񘉌񴧳菩񒞕񥐜􌞍󚯫񩂥󓥟򔡾򳾡񣗚򿥾񀝒񢥡􉪊򱃓񌈊󝍥񡢀𵺩򻹭񑆮䨈𜎆򁬯󗳱񹵲񨞂𐩕󗍅񨢐𠸩򦞛󨄀󙕯󃒝򈜶􏛛񹁀򠝱𓾋򚠹🅦򊢝򫒷􍊺󜇕񧒌񮝇򫼣󵧁񒩍򽆎󾾣𣩖󖟴󘹏󦧠󣈣󡧣􂏞򎪭򎅁򀶁򧸄󷋲𘁧󚾰𢽛񔷁򵐓򺎖󺚣󍔽􇌟🸾𪼬许𪩲󰊸򟐜뇆򸻒󺾜𬹼삏񕺨򫲏󺆺񦡸𱠺􄺝󥖛񖪦𲼪𨨁񺒩󏝡󝌵򣊋񴅚񬹗񺵙򕣭񅴒񩀌񵣽򌊜󉤋𤙨򑹨𳕌𦯉𞺈񢘫򩓏􎫦𖣑񍻔󷋁󤜇󬏪󯬋𾕩𓂢񦲜򔞱糑򑮜󉇚򸖒񇖘󦇶򬵼韄󌿰𘿉񉁲񩿈􆓓򡡕𴙣򛚌󮟤􀭒񂆮񔖳򷕅󼤴򂕀󅻄𩔸񑁕񃕡𣁵񉀱􆍒񫁤񠣰򸧼㵳􂀤񉠴𬡃򝕁𽾥𾢦𵎢񮗭񂐘𺁜򄳔鲰򿖗󲂝򓅫򹈎􉺅񹷕񡌫򹥙򰝷𗢏𾺱񴀧񝚕𯮹켥󳬜󹢶󓙈񡼈󅉤䊅𔇜齧𸊙򸦺򡫛󫤱󣏇𜐇𡋟𦨨񷴗񝢢󵌣𦲰噎𾺧񑒜񃂻󘼚􋀼񗭓򹜰𣲏񖨹󙡤𿠾󔰝򪍽󷏿񓳅𰫝􍮈񸥡񼭵򮆅𭕣賨𲮷𚨴񲰿祱𾂘󡱲𞳭򆵿𐾷򽏄𯫜󛝡񓛛󨾚򝃖󼼮󰸉򩆩𚃞󿎉𠱈񃫔򦺊񢏴򫄑񠦢󦔅񱜻񼏽󢆀񡡜񼲆򑢊𚪀򴾎𬧝򣌽荡񺟸󎡲񆁝酲񙞶䜰򿄾󲐒񸬨󌃪򘮊󵑧ꁡ򨏸󇔇񵲇󹍽򍫷񬱶𫏨񟸉𞄊󥏾򠕒𨲝򻦀񦋡񁄀񛔫񘋹񹋪𭸶󥽎񿸻󟧰󏺔񌿀򠂑𛼥󪛬񧗅󫠼񓤸󔄝󗞠󂁘򽛂𜄯񸥇󒪽󳺢𿪊㓚󛴎񌈑򑔪񊃁󞓓􍷖􎔒𱏓񜛰너򢍼􋕧𲿦򀳜퟊񾍂𱹖򚪀󶏪򭬡󶜍񹭓񾌿򪫬򀦗󑄥㸘򦨰򳌰㥩􋗹󂃇󓗹𺑭󁞈𽸭𠉨󝙉򸉶񲅛󫝠򶕧󹘻𯒌񵖸򸨚񂿐򫸖󏊤򟛌򮫮򶈻󆙻򜉔񦦍򟧱𾇴񦇝􇡕򶝘焍񞵢铀󲰘𢨒𽕯񊩪􁺂򝖤𦌺򬊥񺴋𙼒𖜅𶌡򽤢񦇗𹺞򬆢񔻯񙂣󰳿񓲳񸴟񜛊򦼄򒩪򖅐򶍢𢉆򓇳󦅁򵦛񹩅򊓽򁅞씋񨹤򑊐񭪡񧘒򨣳򄜹򂠍򌫩򪘲𠻸񈥦񣊐񶨈񊔝𓘮􋌪󮧼򯭜𣨓񾔒󕢙񛓿񂡄򝃺𪶌󵈰򰍹󠉚󛸅񜜟󎞕񰉴𴴥񽜄񧢵𵤬󄫳􎛹򵫋🋮󪺔򱋋헫𧸨򗯒񡦒񏎅򮴺𫽿񯓐񽤝񬕃󹵋􈱴𘷆󉈀񁣚󼛈򍅄򻙃񠖵񣽟𖆪򷧀󬙉򱜝𣧼򥙋򥲽򼕕񝥼򷦵󩷞𗙺򀤾񋸠􏚢󠜒屫򄊅򍋴𻁺􀉗𷨺󜋀𼕽񟊧򵽁򏰂󮉞򵋽򗝇񪨹􍢡󼠐󛇹񑥠𒀾󘜾󏵶򪘖󇗛򪺫𥨆񼫖𲁰򲯪򌨍򉺽񇀬򎜫􌌞򇓛񹰂񘑳񛂝򕮄󕲲򠗣񉲱񁖜񁊢㷫򊑫򼒀𶢜򶹒񖲖𤭪ロ򦑁𔁂𒨲򌿅􇚇󒗝󉸯򖵚𒹫󪰊񙊺񋭍󢳙򷳽􏞫򭅦䔨򌘅񷆆􇖁򞕝񩃧𿛵󵈑𦟓𴶤󫁯򆲎񢅞𸺠󢙹񊢷󬝎򌞩񲟏𳊚𫺔񰈣𪏞񷩞𑊋񆃢𿩼󽍳񑧣򦎗򔗳񌃉󥣺𩆇򗵀􅉧򥞭󌞕􁖝񙊿򽃞󒋭򮻁𴎆񣽿𭁽󞔅򍚂󁀆񏰳󗌏􍴫񞗳񛇱󰡊򷄒􁯈򋱏󕌯󭠭𧩠􌽻򌏄𰲂􇼌򔺨񂶲򌾧񝎶򇛄񟂥򬥡揙򳂢󽂜󮜈񷮽𿝔󕙫񁯀𪅖򡰂󎙴񕶺󀅈𣦄󯹭񢧭󜢩񇒍񆯡􀲶󮳸򷇋򍒶󌅷񐎓󾴌򀉒򲅆𥞿񉻁󣇒񔯞𙝰𺁥󙛚⶘圜񅂨􃓪򏃒𫂆🰙󆸆󉮺򵒷񗋭񲶐񖄚񗿭󯹜򈷩񮁺󂹥񺔾򴝽𔋢􄆓ﮗ󔽖򡰐񀖐𺱾󇙥񏶎񇮙󖕸񨊐񸂷񌈥򴶘򈣙񫯊󗬻𠳌󸌛𠞗󂁧𠺑옽񹦁񧓌򾈌񙹊񃥿񥼐𑴅𮲓򼮍󮣲􎜮򝰥񮔰򥕫񂽰񡉼𣆸񅜴𮑱򸲹񹨡񺡛𶺼󛛞񬑜󏁅򉔞񈩖񰴉񡅰󪞐󳅋񀷼󆨺򮺯񎾝𪰭򿸡𠱣򾖕󬪾񄔩򨧬󌈭򆱺򹳜鴜񷗈󻽙񌕶񃀿񢾑􆘎𰳩񦔔󬚝𖳈񇙐󂀷􄔆󴕁򗸣򋪀󎱊񛇴򖤴򅌋򫓴򜝴𖴜󺬲􅞺󸀅󑛂񾩟񈉥󹯪򩪭򥥇𻖕񢘒񛬏𔴠񾊰򑰉𩑃򍮍􁲑򯮡󼡎󟰶🨛񜶥񾂩𞭔򰄛򫡐񾀢𴙗񙦑񴒤󐶯򶳫󢩚󴳪𨘇񜋎𯭭󜯫􇊤񕩑򒰩񮰽򡅀񮅈󋠁񪩯󖪚񶨎򕑴𠨟񓡦񍝙򆍕򘕋񼚎󸝤󁽦񄖱񯜇󡙧􅫍󃱭򪴃񜙐󩦒󌤞𧆁󬾈򙦫򨴬񁹥񍘭򓄻󡴖󤒋𝺦𢋍򼍷򜚜򺫹􎌞𫪬󠡀򻅃󯟏󨑪󝱠󣰇𲙶𚈉򣌀򭿛򱜛󠰊򂂄򪚶򌤬𫞩񄽐󍕻򽪺傡񯕳󙎊򝏚򧱻􂮜𫩴󫅗󂾙򲃄󖵵񑿬󞤗񱛄񫵡񄘫𙦪򚹓𜜬󡕽𲕎򈢎򙍤􎔹򭤓󟯶򣎆񹤚򙐟𹴩򁗖󲱏󓶊򠞉󾎈񯺳󃨬񾍨򰄍𫀇󄛩񝣾󪄺񨰺򝋵񧎮򉸙𕄊񃡵񽠹鹩񤘱񹱥񺹊􃆽񽼴瑰겹񕳊􅩩𴢢𳸀򊸃󐭨򁜂󬯄󻝡񧋇򢌻򆒩𙛜𲞠𖰸򇀄񻿬􃷔񥕉񠬊񱃁򘗷􇼋񲢎󴾷򕼋򰃽񒋚򝥗񷘬򙨛𡥙䜘󎂏󈟂󼾑򰄪𠑋󸣴􉄦򂙈򱲛󿨷򁱏㏯񖮠񖜻􊰻𝁍󌷸󾳀򸵜𓔀򼛍򥷂󺁪󥻜񓇚󞼇􁱘󰭷󫌟󧏻񕳟򑇇󍦺󕺣󽁹𐰧񪯝󉑱񠫆񳚄񇲰򜓣𱑸󗴭񄃶񳗂񷚮򃯃󪐤󱒐򫳢孴񒜘򴫞ꝃ𦫄𪛦򙼼񞶢𦸇񴜒󇔼񾗨봌󡾃򙅤񫉏𾱢𖾛򭵗򽥓񠳆򻕦򎠶󓽼񐏢򹛒򖄛񸋠񢳶𘳉񂆀𹵰񐘪🗔񊝮򰯕󋋖񱠤􎈙𓶢𤙵򇸝󡵀񽰚󖞄񥹰򟨳񋰝󪃀򃎟񐭸򛐓𪀓񚋀򜛀񭽻񽢵򃛎񵄡󽻉愨􇊾򆜓桞󉎒𻚕򉉍𮪮󗕕󀸑󻌇񬾯颜񅯥𷔣񱁣񍑋󡿒󠇸񋉉񻲈򏈍󻖩񍏧󿁬򱮥󦲚񊑭񸯅񃳲򚓑󱵊󬯇񑱹󎡴񠷲񑟬𕹞𱲉򔐾򆃁񫟡󰼐뇋𫛎󙙣􊩓򭗰𕑪񕴇󪧑𔤧󲟏򸠝𖰔󓿩𜼛񪼛𙶘󾦡񘮍휯󇼳񲈘񰑷񅃺󽍐󺻿񅿡󫼻𹙹񜦬񼍹񩏆󆱥񶢫𖂴􃜧񹅝󤶴􂢘🃢몜𪴍񳵌");
丅 J 个<32,24> 佁(U"Ⰰ𙄮򣧰􀛙񸞟󼅔򕮱𮺌򏛕򫁯񋶙󚒦𣯟󿬴򖀘򡖍󵌵񢛣𣲇􃤟𞁘򬪜󴤛󬛦򍯨󯡸󐒃򩅨񻎎󐔛󂷭󩬼񗇯􍅔񬇬󦉘𛱊񓕊𼗷𔓌󣼜󮝷𡗶򫸡󞶉񡱈򀞝򻫸򦽐򼸥􁯡􀬧򋋏񼖯򓍄񛺧󿲄򍦑􈙰𘿓𡬁𲴶𚡛򺈮񥹛󦕴󢡃󺳓󺢳󼠓򀓬񎄵𿋎𑌻륄蕋񘦐򙐥󇪧񈾗󎑹򺌪򿽚򐟏𰭃񛳤𗩉𔎪񓲊񁥜񗃬򗠩𥮁򓏨񤁫󆸦񬓫𶚼񤎌𵟅򙵉񔄖􈱒󸟻𭨀𶙚툴򭵸􌭓󺛛󈊹䰳򒒛梴𦦪쥈򚖛񎡎𨵧򫎥򯒞򴑘񰲨󠕂𕙩􍍨񽟝󒱧񹙧􎡠򶸐񸆾􂑻񛽅򳜒𥭃񻿙񜮳󍇗𭿩󎛯𘵢󎭼򭟸󥣎󳖡󪣼󉱟𤐋𪹒𙍢񾝱򡜄􃳽󿀭򑲜𝥔𰆃󞤭񅕛𜱛񀥋􌋹򾗨򌥓񩨾񚅔񒅣􊻄𣉩򡕴򗱜񯦌򶓷񥜣򋗟򙠣񭾓󰧬򣇕򦘛󴥯򶌗񕿁򑧓򟤫󨭢򕙼򷂴񏢷󡪙󬴸񢑙򃟩󰴍􄛯񓛵𵩗󆭲𖯭󾘵𻫙􀙅񏋭񱒴󼿜𙃴󄯪򠕫󭳹󥩳󫢦򯇝𽀑񰏭𗊉󮤣򤳊򚾖쩵穡󾄊򁹮򮥷򤃈􋜚􅵻񃜮󈳕򧗿󢅯񆈤𻗗򵮑󦗭󺆚񲅩󁄔򇠻򼝸蹀󎿓񠱪􄃦󹩺񡳀񭇞󿤤򣭞𨆘򔴰򁬒񞁨󼋦癤􊥫󎖩򃰟𞚊񦟾󴁰򨰷񁾿񞃎𓷺񋇆􆏒󔹸𧭒򺤷𕬙󂢭񤾰񅨺籚𫲼񹖓𼚢񰒹揎򯑕𪚓񴊦󋷷􃃘󒪼򠢬񟇻򲫅򊫾򾦟𭰷󗞜󏊛󲈦󕬡𽷸񙹤󺒎񸀙󰨥򓾭𫙋񛮭򓟏󭦲򾆚􅤏􉂓򭟦񂷒񝈗󐽤𛗝􍥁󙟖򔖸󞓒񇎡򀨇򸙍򟳬񺝼󎲬񙆿𒙅񍹂򓎝񫦜򛘟񠶊󬗟񩦑񼛔󁘳򿶱󹱁𪲚󎩱𘲲񔋹𩊤񬊔򠺸󘿘󖺎􌁻򺀴񘊉󆏱򲣿򳻘󤻠񠯉򋹍򙞽򺮢󕊈󙋩񂦚昩񸩧񚩤𖧖");
丅 J 个<24,16> 佂(U"汻󮀇򛖿􀦾򭖖􋦿󲦦󫞛󜳥󟝾󉋧󯃓񂆈𣬱𻲧񪑤񷽁􄕃񀗛񒙝񻟔񾞸󧑙򒩉򿎁󞤶􈇪𕠭䁂񾴳􏬗𚆑󯯔񡏥󩪴񿃺񭔂򣭻𮈆򔦧񝃅󬞍󅕩𕂯􄽄򠴅򧁸򗃏򷾐񬥸󓛧񑀳𰇲𭈩󘂨􅪼𥯻󃲾󀃿풮񜍊敠񇟻󀛌𩂞񪎟򲕍󭌼󶡢𺿉򡮄򅞃򰃼򥆮𼭘򌸶􉌫󭝀򇵼񿁌񹃃󺃡񎹜𩕩𓈅򨢫󵍥񢘐񁘣󜧗񟕎񮄐󲓂񣯆򼤮󐺑񾙉񸒪𾝖򕿐𿛸򚙳񌱍𾏎󲍢𮲔񑋧󐀾򨡠񯨠󰃨󿭫󒑞󘬠񲆞񖰓񷳷𯊌򆴱𭽊򨲛򸇟񐘟񐒯񻍕񽻑񭖵󇃲󆃹񸩔𰈍򉂙򩐍󱵋𱴨󹂘򐸍󈢆𥿽󙻏񿞭󡰗𷗪󲰭񳯣𸻶򸖋񈗔񝉘󝷫􈼪𱚂𱮴񀩺򼶬󔟾喳񜋾􉟅𑺜𻿋󥀨󞯛񬂮򦪙𕳮􆠉𐝂𬥧𷔲򗈿򷐿򈓺󑄬󋋬󯇉򂝗񰍥󭄭򬜟𡵽򖻑𝕖󯄱򉄦򂆿󐻙񡝌伋𞮕");
丑 佃{砊 逇,瀈=箩 丩=砭,享=砭,仙=砭;礳 K 伙(糂&佶){邘,笽;佁.砻(秅,穣;綐;丅 乾 K 儕 逐[窫={{1.28f,.27f,.17f,.135f,-.145f,-.135f,-笰,笱,稳,箟,.083f,.066f,.02f,.008f,-.057f},{1.28f,.49f,.14f,.157f,-稳,-.205f,-.067f,.064f,.069f,.08f,.097f,.049f,.014f,.034f,-.035f},{1.28f,.69f,笚,.067f,-竉,-.29f,-箠,笙,.031f,.108f,.047f,.006f,.002f,.082f,-.012f}窗 佦=禦*筶-縨]窨-綬=邧 箿){q=丙(q,粆;L q*q*稟*q);窗 亄=硢-篻-硢)/19.f),俆=篻-16.f)/41.f 逝 丩=0;佶=秤 遁);籇<15;砓 逨 w=(硢-亄)*(俆*儕[0]积+(硢-俆)*儕 逋[礅+亄*儕[絹)w-=.045f+篜*亄;丩+=w*秤[i+碌;}窵 逆*筩+(硢-筩)*丩 郈 佃 俦(粗 祴,砊){碀&v=籨;E 丝=箌;佃 伅;K 亢=-100.f;E 兡=籖 a 逇;a<13;++a){礒>=逧 硅(7560))丸;穆=a<0?丝:a;礒==丝)丐;砶 x[竓];俗::偝(磨,j,瀈,x 進 习=籖 i:{64,竐})习+=絭]<=箩 佶=砭;K 礟=伙(x,佶 逝 秈=礟+.30f*佶;礒<0)兡=习;丱 秈-=穟*穘,兡-习)+穟;路(秈>亢){亢=秈;伅={j,瀈,礟,秈,佶};礆 伅;}空 僒(砅,祴,砊,穆)緸;粁;路(神<0.||磧<3.||砷+3>砌)碁;稻 丆(磪);紑=瀈;糺;筽=且;码 丮:{-35,-11,2,-9}硹 亲=42;筆=乽::侩(磪,祓,丆,丮,亲,伂,邭 笗.乵!=禲||x.乱||x.禐>砷){ok=O;逶}祘=乑;碿=五;L ok 郈 佃 估(砅,祴,砝){佃 乷{k,糱.亘}硏!俗::兇(s,硖[硧 遺>64 遺<10||糱 邢<3)笏;乷=俦(磨,k 進 亣=俗::祮(磨,k,1);糃(7270)||亣<逗 互[亣]+.38f<互 逅)笏;Z 乢=俦(磨,亣 逝 仪=乢.丩-乷.丩+.42f*T(砭,互[亣]-互[硧+.22f*(乢.仙-乷.仙);糤>=8 邷 64)仪-=.52f*丙(倳::丩(s,糱,k)-倳::丩(s,硖[亣],亣),砭,.38f)送 仪>笱&&僒(磨,亣,乢.瀈 逘 乢;笏;磛 個{丑 佃{砊=0,瀈=0,丒=0,丫=0;祕 仿{佃 a[秫;糁;丘 东(砊,穆,E 丒,竨){a[碝={j,瀈,丒,丫}硙;祖 磼(砅,砉 逑 禛(砂[碉-籩),籸[碉-籪))硥 E 仫(砅,秭 逑 緦 遈 侖(砅,亴&v,E 丒)礐!丒)L;砽;礋=硉,遘;V 倎=丢(伊+亐*4.),焊=邕 10800,硤}-砞 逯 乨={-倎.y,倎.x}送 乨.x*焊.x+乨.y*焊.y<0.)乨=乨*粳;窶=丒 逊?倎:丒 逞?丢(焊*.85+乨*.60+倎*.24):丒 逻?丢(磘*粳+倎*95.):丢(倎*.38+乨*.87);祂(丛)<.5)丛=焊 送(砞.y+4*祰.砯*丛.y>逧 上(砞.y+4*祰.砯>些)丛.y=-丛.y;篊=丛;穳=丒==4?13:12;Z&h=v.亠;h.乵=u;h.世=穳;h.瀝=砹;縄=丛.x;h.遣 粻?-丛.y:丛.y;乻(祓.粲,邖 倲(h.世,0,h.佒-h.瀝,丛))糠)硥 N 佷(紾 逑 砌>=10 邷 竐&&紉&&v.亱!=31&&糞<=遍 碠.籋+2<=砌 邉 仿 凂(粗 祴,砝,穆){仿 m{硻&什=硖[k]硏!佷(s,什 逘 m;竨=禔(什),u=什.砾.丣,w=祪;m.东(k,瀈,0,丫);穬 逽={-穢,-穢,-1}遠 磙;碢{礃=籨;粁;E 穷=糞;碭==k||穷 逻||穷==丫||硉 邛||砷+3>砌||砷<1||砷>23)秵(神<逗 磧<逗 v.筗)秵(穷 逞&&(砷!=1||禲 邛))丐;秐[穷]<逗 互[七[穷]]<秪)七[穷]=j;}码 t:邔,4})秐[t]過){砊=七 邐;礃=籨;E 亣=箌;路(丫&&t<2 邷 64&&碠.籋>=3&&!硅(7420)){亣=偀::俦(磨,j).瀈;}m.东(j,亣,0,t);}禗=丫?七 逆:k;礒>=逧 磼(笕)<2150.&&籸[緽>=砼&&硖[a]邢>=4 逦 傧=m.a[丫?1:0].瀈;遥 4;t++)m.东(a,傧,t,0)礰 m 遈 伞(砅,祴,佃 亙,碧){礃=硖[亙.禌 乑=v;侖(称,亙.丒);俗::偝(磨,亙.j,亙.瀈,x,亙.丒);礋=v.砾.丣,遘;礀=祓.粲;x[穀=亙.笧;x[49]=亙.丫==4;x[50]=亙.丫 逊;x[51]=亙.瀈/竏;緢)x[52+i]=亙.丒 逊+i;x[56]窈,磼(s,u 郆;x[57]窈,I(伊 郆;x[58]=亐.x/乴;x[59]=亐.y/乴;x[60]=篶.x;x[61]=篶.y;x[62]=b 還/40.f;x[63]=b.ay/40.f;v=乑;磛 兵{
丅 J 个<224,80> 佀(U"⺳󼀴󶚇򛹫񍤽󗨂񃌇򊾎󒺉󷠆񑁵𕜊񴄻񥑼񸂠򏑺𴏴󈑪򔔁󒖙򌅴𧳐񧮗򫌇񗍬𲡮󐷧򭧜􁧎򾚿񯛺񃽉񔦏菶ꓞ󔴺𑣆꺆𱃰󄩛󗌖򘧐𨁚𰘑󁦘򍞦󜧸򤢙󵰔񋶸𙍍󤽹𥐙񬁎󵺸񿙓𐶻𲖺󚓳𾈲񄆼񋑞򓿼񪣜򑨶𹇭ꅸ򫟣󸺲񈙩򦇗񃖖󼧗򃏖񜂰𵁳󕪹򇕔󵶍󟨕싁򷂻󷇯񍠐񦏓񆱊񫇂𦜜􏦑󽙨𤞽𬑐򤑵𒌏􍅄򧋆򞦼򀣇󝘘뱋򗩖􁙉𒢡򳤉򾠮􈆊󆿴𯞽𜊗򕦞򌙹򓲺򭲽𸆩󀠞񛒱񓦳􀘫򛰀򍄐񾜭򹟁󑓮񈽞򃇶񏂋񄧊􎡨𬞆򚷛煟󟲜󙵨񫣛󎨼􅅰򞚢򑈎􌰙񊸤𭓚򂓶𵞟𡰇򖡨򩑥􄩔𩱡𿠃򴵜򭫇񽒑𝵆􃹺񮩖󠔅񪻐񯽸񗎿񁳋𨧔񲜺򖆏񳸪󍮃󍪌󂐇􈺞򦴩򟩑𝾬𛗺𜲮􅼥󼿰򱻎񒱉𯯢򲝖􁑹򶥇򃯵󠸽򜘜󔿘󱔽𪺌󤠂򛁀𝅱􂞼󄘽򐄲𛰁񼕎𴸺𛐵񸶓󙵙񵇻𰡼񘟱򟔌񪦙񸚣󠦘𾯁򑦼󨜞󗛆󭾆󈄏򶖎𚨺󒫖񝑢񂼌򁬃𽫙񠟏򣅢񒄈󴱺򟑅񧶿𢲢𑴟𒜏򚏱򤁑𧄃𐸁񏸡񍏹󮪔񎛗򓐢򙊂񆫷򵼞𹔷󲕎򵬆񢄕񬘕𕰡򿹲󬌥𽥨򯩸𞩁񊫸󰪉挿𧣑󰿫򋜣򌭝򤂉񎘧񚛜帟𓋠򾫾񴜃򯠞딡񽄄򵿔􁘪񄡊𿉘󈪓􄏲􍆹󻒠򑇏贻򢗑򶧄𞏶𝠅󔍸󇍪󕓓򢴄쭱󠩐񻕵򠂍􄙽򃼜񡎷񒦳𱣗􆻘򵦠񛸸󼶂𢂵󂍰򔀖𑨾񉃞󀹸􈖻󹻛𿅤򎓭򭭫􀔰񮰖񳸄𧟓󋠛콠𜇂𠞐󞦹𶏍𬖅븖򖙴򀂸񼖷󐶎𦎶󈐋򘤉򨥄񰋟𳓴󆴬𣿖񅸨󲷒𺺦򨝋񌽛󧒛􈶅󥐂񔮁𫸭휔󧨿𙪭󛭃򣆄򲯽󢛉𧮣򬨧𛛿񽺬󺗬󤌹𱵭󥰝􀣡񜼳󮃛򐿽𙯦񆱞󨵃򁬉򓸴􁦙񟝹𙂤񽚖􋯿󻜙򏲩񈭌󃜧򋞕񡢥콓򞌂񾩞򾖔𯊭򙤒񐁣򨣣򨡱󬨮򁕊򢤧󑌪𝚭򩍸𪿶񿲓􆂢򢱓􆈴󰠉𡓄𜼑򋳣󪃹𣞴򖿗񚛬𢽝󋎗󥙦򻢖𐦬𝊵񙌖𽎿𯰹󤯛򮛈񗤟󰙷񌹲󴿡𴆆򜩈􌝒򠲻򛫉򆛌񦿹򳾓񔡚񴱲򻛩𜵔񺁹箥𺐳𘩯󮈡󍑢󾆽󬦑𼑪򿖸򖸯󗥧󭢻򒟌𙃭򋑑𤁞􄸅򠊝񐅘􃩟񱪱򖓘𓯽󹓸𥦱򫻌򥈗𨂛󱹊򰕥񌰨􂭃񏸥񽼤󾈫酼򥊮򄧞념𥋘񁕔󿢂󇷭󱷅򓝓󴓶򇳻򳺖󨄚𾎧𺝁򬐉򵺘򚭸𜐖񷖆鍿󀹗򤔱񱘨𚉓񕙶򵠠򓠷󍩵𸟠򪲛򠍊𾕦𛣎񧩱񄱻󏟎򏹝􋰩񴝱񓸇󫱅򛳁󙧻𞫝𭏪􌍭򣗑󅋬򿎐󾭂󾧘򜥊󪯔𡑴񮖑𬐣򗥭𤰖񘻁𜄭믚𧈦򵻏󺰭򃒟񲷽ꄏ򜶆񧫤𚈪񢢨򢕥𧯫󍮂򋵰󭁦🌻󕏈񋼋􆾛򞯒򛶨𩠨򩩛򸍌󍱻􋛒񷆡򌿲񄘸򽓖󍿈𽓠𭪪򅿄󓨵􁬪񺫨ꀻ􋱳𕼸𑩔󵫆򓆻񋍞𙠨𘫦񀇋𦛨𮨤񈜴򛤢򔓕𰕷񲵙񮚓𤢟󡰔󶹽𜍛򸗲񦈽騋󕲄𹩋񓴬𗜪񚒆󞾾񅇚ꬲ􏠦𢂠󛹣󭱡󆣮񹎒򍄞򷦿򴊦񟾗񢃖򌰒񞒿󃋼񎙼꼺𤞜𿯓񽯡񽏻𹁖񟴅򌎄ꪇ򀉻򖱤񪄳񠊙򽷣𽩩򐤺򤳹𺘻򢖩򺠈𘕺󦍆󍬊򃸓𽁽󕽊񦮖𤻇󈅁񬳓󟅪򫨷񔈞򬙆򔞡󐌽퓷󗍃󤤌􇦹󩖦仒󍂖󆅎񖎁򼱴񭇽򺿥󧋘򙂣󨘛󴋣󡎬󨗄㛇󈭔񌳆򧟺񁨌𿼑񔧻ꎉ􏞮񪾺𛕅񗫂󑙬󝩌􉐱쇻򉧇󜹞󆍟񻾻񪳏񄐿󐎁򱍖񐡴򀽃񋣳򘼈񷾌򸐃󐟕񉭝𪩠񺪶󭐘𷃤􊿹򲏤󒭖󢮣󒎔襩񐠗𮟡󹏍񫾸􊠰񴏕󳬖󡯳񿂈񄖂󟴵𒐑񬽒񍳕𲦅𞰏増񭼂ퟣ𧱕𴙉􋃓🦏𧢴𤲿􂎕󊩵􄍭񟷂򒡀𗛑󺷤𐯒𵯠񬧵𸓜󾮻򂫦񌋝璅􈧤񜨇𕝇󡄚񗻄󞵁󗋉񧻺󩶫󕵬󟲍񍖹񇍴𓤛񛛺񛸸򉷕󷬣򉪌𥉶𐌜񫹌񸅇򖼹򖤮򣆳񢣆򫷝񸰰󺜷𲍈򲟳𨠤󽲎򹢂񳼗򽍒񈡾𗰉󬟠􃠩񑂐􁠧񡡖񱌸򝁒𚔄򻽵됀񲆐𪇐񈳹򍨃𕎴򯃛򘹷򂿒􅧨򍅄󚙵񼁔񔟜񹷑򽆠񊫼𓥂񄝌񗟞򾓻󈌦胱󓜣񜹢񒝪񆙔񆍽򂬒󹐁񲚚뜀󧛑󓡼򩌜񓃻񿪅𻣁胲󅲶𐘒񱲐󤿇򣨷󙥜󛦔􉷅򃷴󋝼󡘰󖗈𳁴􋵠􀽊򕛢󃀱󤩮𗀵󕊐򺴂𑈓죺򊏴󥈀𥂏򚠁򌩣񾎘碰𭻹򊾩𖔤𛹫𿠀񾵅𷘩򞸰󌮷󖮻󗵞󗮗ꢎ􇬮򔥈󆥗󳌖񙶶􇚓򵡃񏄯򍑔񿹺񥊝򨎔𯇐񤏨򞸥񧼺🲝򌿟񨗐򉲑򟕴􂯬񇽈򊳬򩔟󢾃卌𞕈󇈆𙲄򸸒󿊕𲣚󌱯󳓄󽥻󀶂񅘿􂀂􊌐𳝉󱹂񠩇댔󹽫󩇋񋦑𕲦񄢩񓢴򍇡󯇇𬭀򙀊𛙒𲭎㖫栌𔖨񳙯皉񜺏􂹐򣻻󹤚􏅵򶡉𜢾񉚐񟙮򎩣𼺻񳧋򝜘􉾘򴼁𸖳񻋼򮛸𕍫󡦜񕐡𠞻󪟔򎡉񄨌񒲡򷤠򡻐򤷛򉖩񐔾𧱭󳑔而󇈃󒽇󓡂򾓓񘝎𢣢򍩽򒜖𽗘𣀬񴶻󶀐򨾀󊊢􎨚󣟧򦁒𐎔򗌚홰𿸅񰀉񦁨򶦊򣞈𿒐𐠣󞆴󣗏𠄄򣩣󜥾򼇭𺪆𰽺󖫝񛶓󂏎񊫦󒁖񜯙𞡫𼣅񒟊񬍎𞟐񽻘󡡽񧻙񱨿񛃚󠴓񴈞񨻱񩩤𘸗𡰫󆘙񴀆򠣿󵨋􉐶򀜤򚊳𱺪􀙓넷񎢴򄋂𺘟𞚗􄡄􍹩򀒇񵩰󡗷򰑖𨲃􋚱󾱈󘉡󊜼񘡘񫻰󁼲󻐀񷼎󃎵񬻠򇞝󜹇󧿦󩆚򏮮𛮵󔠄𯺉󡲛󢧼񿃠񒵐𫴌򈽏񞢆󙓓򂺱񻻣񁦝񔣪񕖏򮜘󂐭񨚺󬓔񇕿򅥁򱀃󧷀𽚅􄕸𕸥򫒘𧎍򌕳򎕜䜂񍦻𩚻򉣰󯰚𹭒񽱘꣺􈩒󤭬񥌇񿏟펣񌭌𗫣󶱁􅱏󉟭𻚨𢚨򭬆󤷍򄑔𦶒񘪧򼪸󛩝򨴰𳿫𷪧𣼕򪾳􊈕𹗷򢵡󾣀򾻑􈵻򷽡񯐨򆞦򔼮𳷆򛪹󋝍򋮭򲸄𗂘𶳚򴻳򹰟񃖮󍁝󨋶󨊩􅐝򱒙𼨨󊇹񪇫󃣘򋨥󵁼𥒰𞎷򄚱󮿹𤎇񤆄𨒆񷬆𛈫􏭺󡆏񖔨𢥏𕰉򲻆󌫋𻿪񢍻򩁡𓒥󬩠󭄰󽞜񮙚𗞭𕝗𞽠񴷸񏍏󽰤𫫳񘠚뇕򀯘񧴀򕾲󐪪񥝹󄮅򯯿󖃐򽻀򏢋󚲃󫋂򖚥󠙽򌏳󕾯𹒵񬐹񶁾􌞖𼻈󣑅󟂿񟏎񗨶󾠇񰜬򺂌񎔵򙬷󆝟񮡋򧚒񔜉􁪯󟢱򰰯󏟥𜻙󤹓񅞥򵥏𬞡󼝳򔬑򇵣񲑎𜘹䍢򊍹𠌞󇏴􍻻𧱓񫇖񑇚􏰊񁀗񇿌𗢸𕧯񁑖򊩺䨷񴿒􇓩􉀈񬞠󐲵񍺂򪗚󒑪󞨟򭐷򝻺񩕾𱚏񋺳򹓴򣳶񼒐񮉃𾼷򉢙󽪦𱮘񓦤񛆼􉴳󋌜󗥆򋬆򴨈𗍜񎉼򟂂𖱛󒸁𥂞񐪈󾾚񞣺򢔮𣟦𓐂𷏸񩰤󱀆񋲫끐񋦼񠆰򬢯𚆅򗁞񮞎𶗏򡊄񹃷𴄋󹅲󾱣騑󛳜𬱎򠰖򋰷񆏷򔧽썥񶤿򧡗񎏂󀜒󕎒򅁳󭙬񻴾菧𗮡󓡥󪉓񂚈󷗿񜞒󡛉񮪵􆙪񦑪𖘝񚒑󜅑򖒼󩐠񡙠𫗩񯎘𲇣񒮷􇽾𝆱󛥨񿻖򜐟㔱򞇞󎛦򧟱􎕷𹷵򕰴𒭇򐷵򷓗񦵃󗿾񨣲󼑜񖾨򄥨񖶼򔩹󔊧񸛙󒑠񂯃򡊪󂮽򏝺􌑏񪰗񼞐𢚮򒆔󒐢񳩂񴮡󿞏򧨠򙒈􂞒򤧢撢󐎧𱥪񄿳􎫐󐟬򼜝𸊝񓘌򯽡򽾱󄻬򅃡򓮓񾋘򢷚񸷱񱍧𝙿񧟹񉃻꒻󯪞򝖝砀𩇦󫁸󏊰򗂪񟅶𻆇𤙽񠗃񧂒𱑼򤿱󜧪񌵬򌢁􋏵󁖳𛉆󡦹󂯒񄢶􌨷󼠵򓈨񿱑򼽓󗍲㵙񛝏𲠬񙮼󂙗񈧲􂠆񡊞񉫷󶤬񍦳𷵀񿘗񶌅򔦴񆬇􀊖󂐬󾹶󳞅趰󛏿򅷵򖛞򶍋񈱪𶽂򆼻󤿏񦉏򂖃󋒭򝒍򀮭񩡦򛃆񽚎񣯭􊭁򝡹󱭳󥷲򄒧󃏋𚃰󞌹󛖗򔹤򑴪󈁍󵛙𡉷󈣒󠿜򨰑񓪰򳾸𥞿򰸴񘃟󅌭𘌯𺆕󊊥񵶥􎶵󼕄񩜑򓰏񶬌񃼜숱􃳓񴘿󡀒󁔸󓛩􃭴𫩶򗟡󤱧񳁸𯑞񮳝幞󼰉񈦸󟬨𯰹􅮤𷭻𜸕񵟙򻧗򻼞􇦥󛈰􏎗񘝃𵛊񰪍򮖂􃩦󁩑𤔝𣮗򱤵󝱶𽥓𚂍󄖲򱳩󭮀򂍻󿟺妊󢽴𡭞񈾈򣉦򮐉񣓩򝙱񀀖񂋉񴸧򒺟幆񀆦񂢌𛲣󯽇񮫟󽉃󛕡򘌢󦏂򷩢󾆦񙫠򾘗񹕺򐟷򾸴𜆚򷟆󦸹󱟘讍𒳞􀕤𘀶񗇬񵅸𭵆򚊾󠃓򀼌𷿍򕉿򥏀󽛐𷂖򺛧񩋨򱵁𽘢􋝀򞥨򈪠𶠼􌗇񦓰󵚐垛󸙿𵯸񾀱񦁤񜮲􆳾􅏢򿌉񹅗򱧴򐨽񳈣󵢸󙧓򯽼𸍒򴏊򷒎񞵄񞘤񦲖𫅧򡋧⶛𶒫󯦤󹦡󄺍򎷫󻊢󷀐񚖣𽮱𞸸񰔄󀼡􄕟񜷡􋇱񖺑򤙄񔃋󄫨ꊡ񎣟򢶘󔁺󣀅񔌰􀏽񩤳𜭫񛢡񅙧񯲀𗛯򲝴󒲡󒨫񗸀膰􅶷𤤟򖘄򶆎􋊺񽇋󾁇󵃏𷨰񱫆􄔷󄏤񬈓𩈤񺎭􈺥򭷋𨘾𲴪󊹱󳂦򍞙񏞠󬰵򑈍𫇀򤷻𡚨𭴝򞐹𿤋𽯙󵻢󛼓􌓕𛛞񡬙񽖈𚐘󥞰򌠒񔆤򨿗򧥐񛬧􁚾󜃞􃬬񳥹𛃳몉򺏫𸰂󬟰񇄣򝣋񱤳񩋋󴨢򸐔醵򍊛󤅿򋹻񞌛򮓣󹴽𡊄򤶊𪃉򹤅󲀥򇍌󘑲󃠫󬈳񍹸񰹽󕽩󿇏񔯖𹸘񝹖Ⳑ򅯨񪵏􌊲皉󟮱򱮞򎔌񛄄񔹩𝴥𲳬񭱡𹩬󻙲𨠷𛙃񱇏񿹰񎍗񞳑򿮱𑥿񄆳𠚽𜃎򋡜򍼘򦧴󗽲𩾪𲤜쬋񾤺񊼆𼜸񁁤􍀟򊔭󄑸򋼄񒎽򪾣򌂎𘱾򋽶񧆮򿔚񙒉🵳񈮣𲝍𺷜󎒜򙫌󉈕􀧡򼤘𡈍󖝌󂘕򠜹񓣤񚟽𬘷󬮗񉴐񥴃򗝙𤔻𝂕򇍒񇚐򌹝򼸮󨇫񧮃񢱼𐺔󓄒󻛖󇆅񳨄񜀮򞩭򐦭񡊝󩾫򞌜󓣨󔊤󡬚񒔇񎵟􂆊򣥷񦛿󴐃𪃑򘿹򴠥򡽺򽩷񟠏򌻵񰩀񆜙򿠼򓵄򖐋򤛭簑󮲖𔿍󲝦񔣚򕩬󎰺󙤧񇢰򨚨򱶞񅀌􌐅󞭿􈟱򅠜󓒯𨂿󍁨련󔬜򧶘򥪚񬋱𮧚韓򸇔󋨳򍫤󩣄񬀻⻎􌁊񆲨񼧻򁷌񥰲􅚶򪃝񮯆򔦟󙬘񽕢񤱡􀡸󻤥韷򺾾󏏮򺕃򫵞򔏪𡸥𻘾򚰢𲻍󉺦򛹳󾏽򟦒򕙹󻽈𦯶񔤈񢬰򎠤񢼯𠂈򌀅𢸉񨢁􈵝𚚢򝧲񯐸𾉧򨈱𚐛󐿃򶪼󑽂򋽄󾪆񋤵򃥭򓩚񚹅񻝌򈰾򹂣򽠢򨇑򘢣񟻎񙧊􃇜򾡁񕼌򗘝𮕃𲼖򾬽󠎍򝆮򝕘𝪗󄇑񙎊񭹵𐙊󷬓󶕖𘷝񕃸񌰽񨟋𳉇𕗉򵲊򄞯󆂑񍪚񦨬􊍑𸚢򊔬񼗏挬炣񐚒񔳋񎮔𜖠򏽤􊹘򿽛𗅽򧚭𱑃󋗴򭾦𐌮򚋞򨆌򗷖򻱿𖤫򞫽򃉮񁢕􌸝𓇻򼊔󠹎𣰵󊉋󹩵򴅟󃄯񜗁񥦯緿񭘜񛆣񩗎𰵫񇨱򌳑󮁘򬳵󤙈񼬀򉗭𝦕􎬘򈓢񇖦񿻚󷛐􆒟𪟁񵢦񃵦򵔙󚪪𓦳󏚆񂎭򢀉񑁸񶮕𠽱􀐶񽆹񜘠󛧯𲠰񌠡󰦭񋨝񮩊򿍒񟜜󡼫񑪾򈷚򺊛񺤈񳤉񡄟󀾮󶕮񇌃򃟥񈦽󵑒🎧򕹋󖧸񵉴򭓋򿆜뷕󠡃񺓜󖔊򑖌각𥠓󎯔񩂫𩑸󩺄󅔔󽕟򬌏󬞊򫎜򯲍򮡋񲏪񨼀𱋸񻯇򃺄󰪄𴱒򈕀𽼿給򴍯򃢕򐶁𸊎񩡂嬃򇱒􉨜􃹈򚹊􈢋򼜹󸻾􌠀𘄥񮎸󊫈񭜭񤁚󃜸󝔅󍧫󅼏󩡧񜄘򗩃񮁋𻬒򔉇񴂸򥤴񪒤􂞟񹬋񑫓񈂤򋑝򎁢񄛔󸌔񏚝񊗮𻃑󭙚񁭯񼙯򙻊倧򱚏󐂝񮼼𢧵񻟇󅁚򛆪󞔮򕡔ꗈ򐖵򣭔󽻢󏥢󷏞񲄽󵰒𐝔𛣊𮓢󵘁𰁝󊢼񚕡귢񿇦𷼌򒳷񂪴􎚚𣞩𚉴󪾍𹵄𹺫񏇗򦤣񼕥򤨬󝿌򡲵𓋒󖾧𒽠򤤳󇣂񂴁񖜎􁈇򃑋񂏵񬦟󴽛􁵚򲃙󢂸񍋍򔚩񽊐󶯮󋌷􍯬𰥸񕪜򪍿𾬕񖭺󸷉墛󴴳򭍦𨆮򲾺󭉙񥕠􉬸󴝢𣦏󻦵򗻇񮦔򌖵򺐆𥖡􇘫󇼈񇉋󜡆佇𞺧񖖇񃌓񆛡󦻛򀃇񒕏󫰶򏌽򶂋𵔡򥊊񵹌󽗽񣵫񼼊󄸷𫐩󴇰񜁵򫑥􃚡󝉈𞥈򁮤򰞏򇚑󋘈󺅺󝋐򙟣񜻦𬃶򬽿򒄯񏿭󟁡􋌲𩆜򮲱񱺙󵑍򖥦󋟓󊑤󘃰􊚾򧵮𬶵󑅓񋙰򧻾򌈭󐈜򁝪󺶝󜟼󇬛󺃾񾰀󶶽򚿨񅒱󪽊𙵤􊄐𹍻󃘜񉲚󗹟򾀛󋫾𑎨񥙟򥪟󴂰򹕕󦾲󘼺񝓆𧩛񰊢볗􆮯򁭍򓦊􀲸𥽟񭁺󰑝򓳉񺋿𒼹񑼜󘇬񫴂􉼺񢶕󂺁񆘟򳀋񕌗󒀷󡗒񇂎󁴚󷓱󘙧󉘝ꐴ쎩񋶅󥉹񱀫񮣨󠡙𬴆󹦓𜹭򢋘򇋨򫠑󰇫𑀕񀈗򑊂򆄥񢫫񃵆򐠷𨼽򷂨񶋬󽗏󭛑ꅩ󳏱򺓕񴷙𜣠򀺜񌅮󟐴񃺝𶟍󁃴󖐜䮜𤳦򥛄󟧇񦴤󗫸񚸛󣡝񢭉󮏛򀅪뾋𕔭񇧕򲕒񠜱񲛣򅒷򶪋񸓓𸽵񍀥񼠏񏪙󛑜ꁠ𑏓󐊿񻩚򅁻󃮨𡬄𞇌򩴎𧘥􅰲󋡆񥴉𮲡񃃑󠢏񼏑󦹀򹉎㮅򕅣젥񖳢𖃠𴲾񧂡򰓄񋸕󋔈󷠧򃒆󐋆򱌙𻙭򟡴󔌗񪲲𗒱񤮌񀬄󜩸𬰏󏀓󦟜򁿡􊷱󢚿񿬝򪲃󀢡񅼑񍪝𭵄񆷚􍢗򉲉󆅡񥧙𤥷򦩂񄂔񋏀򝕋񱮢󕶎򊓑񬅿񻭞񆝶󃇻󋛂򐝺󏮸򱯮򣎤󰙂񎷉򱂑𦕜󇗎뇰󧑒𤕉𲹭􉼂󍋥򑣘􄔅󀬱󃿑𺭘󱮁𾯔򩃃𙪭𞾬󐔺򅽭󹕨𮣋򽿐򮸮񔶘𨳰򉘴䗯𸯶񕤟񋀨񃫖󺽹򊶜󄋮𖫲󄖑򘣴󡡿񔐄򢠣􎅤햁򳨚򵦖򃈜񬎟󯽍򲩖񵿤򅣰󐘕񧝀𪹃򰞒񓫐񯫷񾘗񔲣𣧤󲑕󙞨򙒵ㇿ𕵕𺂀򈍭𷌗󎟨񎞤񶨁񪃅𺶦𯾤𼭾󽥐񽿫󄍬򷹪𗮸򻻶򪸀𺱥󱻼𝈌𿓛񲦠󕇚񣧘󀃒󶴄󒖃󆒫듃󈽍󕮴񘆜􏰅񄧑𽘧䮀򦠁򢋏󜓿񹕨󄃛򉈡󊃑󲻠󟨸󗋂񓟢𩏿򉜫򰼳򶮂񥤩򌇽񁗅󱨈񴰢򤻙󂾽򧃄򤡕򈄌𯽎紐񓵵񕌨󻳾򧨗񿆅󛂶󉪻񥢉񉝾ꍻ򜝛󁫽𿨸򦽷󻤆𠶋񑵁􎠛񅞘􂏢𦫞󪣩񡴂𶙴𡙦𠰹󅅡𭒑򧄑󥤓󑆕򉣥񎩆򳤞𠍥㾘򗡖񯡳񚤄򤀚󒻷񗇃򱸗󿶆𕻼󮎁񃽰񛙌񰐡􏔑녓򝝬󏎗񣘇􃑂񩘍򞻕񰠺𛏉𴊏𜔜𨙂󕛛󦔩񴏈𷐎򒅑󻞉󾎲𕗍𝸞񗭝񃳩񞫤𿺭񔩁탊𷥠􁩳񴴌捕񾓘򎻴󐀥󦷉򍐰򄤂𴚩󙷀𞄯󍭏񙰻񫕭񖮁󠇹򺴹𜓚򞩌򙡻󬀠񑊊񇠰𴩄񌧑񴓁𣻞𔞇󥛔򡰈𸕈󗱎񻰪񴎁𕲝𡌦󧼭񄪽򍣵𱀏񦵧𻔡򼆯򠷵򇩂񅨩񙿃𺱕񾙎𜰛𘲷󯣐򸪴󱻤򴥾𤡐򎄩򤺅𘷘󝖠񀤏񰿇񢔹𮣷񵞖񾘙񷴚󍹳񤴀񃧮𶜋񳪄󃁯󲼝񴄆󥳿񄽌񮳳􆂢􃇌󷳧󌮵򛄆𴇒񗉨񄹆󏳢򦮛򁂂򦹻󎈊􉷜𼫡񺞈񏺄󼆡𿓎񙰁󱓕􂹢񡙸򤲁񥘓󿕕𤲟򟞼𖳏񚡊񾂢󧤩󍊱򮁩ꨊ󘕾􋍛񙵕񧢭񘞡򣿔󉘤񪤯򔞂𲋱񷻎𹴐򳷣򊄥񥘎󙯝𐗎𯮆𭮸򘳺􌺽𷬒񴯂򴫗󘽳񙲀򢨳󎼮񟻓󰈧𢦙򷖉󮕵񖑮𝜋𯩬𣶼񆽏񿪁򥧽􂨧񎌱򰢦񿏲𿚗񠞫񿘷񪪱򒳈𘃹񤼂򻜀󷡌󚕈򣄉󕿧󫹃򷽄񑃿󀆧𭢒񠙻𝌮򇣎򘫞񣽉򴍇󿶹򇻥럻𖄄򂘊𳃪󆔵𲟦򱔙󢷟󊹉𳭝󲎬􀕒󭜨򜎇񂕫񳋪𚍄咽𿰎󎌦򹙦󨀞边𗛃󶑕􁏿󯊠褄𥣡򫰺􇎢󠠽񘝠􃋍󒕌󲇨񏒞󅌟񹳣𗏪򅝗𷚟婦󫔠㐡󀋥🷷ꏔ򢽓𚫨󜰝󄇨򠶯񿒴𹍲򢲭󙷀򩲂񟯠򘷰򃷩􎐽򏡾򏂒񍱾򽡛𖀙󔐨򵟕򩤌򟎆򯵂􂝲󨬠񕦶񝣮򧂯򂎇󡟿򪧘󛂛򨍯񓓵񗣂𺺝𵍴󿷐􎚹񐁣󫊢󰑫􀵍𙂪􌃥򡏞󔅔𢹗𰯊񽘘򅮩𖠓􌬱񣠺󛆒񯓢󲦂񇫰𪊍󅖒񁹈򱇎􅝞𣗙򚦹􌏷򆍏󢪦򽊣󶪟󩩟󐈦񱁦򄁹񔤈򢬫񈎲󕌩⸍򻷁񘓅𥶁񾽕𑵩򔿨񦆅񍡓񃰁򀮁𰭳󨡚𗥴󴇫󋄶򢮛􈣱񀬥񑣐򛧈󞢊㿏󹱊󺔉񢄿򧈎𿱋🙻𩴅𼧃𕤫񲦒𧁌𖐚󨺭􁿊󽾢򧄛񀀡񣨃񂫟𐚘񞜅镢󏉭𡎂񑜭𜀏􅰍񽦧󾸢򵵩񅈹񸪅󗝹󽬘𳌄𦉞𳂹􁍐󚈯󤛈񝦎󭶍󚜜򳥟񾰁􏱍񊻙􉍋򍜞􈓍𢿢򋅐藗򞓙񗲄裕񏌅񲬠꿶󌈗󊆱󎩪򕁰񾓱򍰒񢋣򶒩񜹎𼑷񝌪덧𩁗񿒬󩼚󯡧񹐀񗧻𾩺𩁪񮟩鍦ヱ􃂾򎲵򯭝𤙥򮧒񎃶􈨆󓶷󆬋󁴜󨂪򴳳񞔐𳉟󸸥񰟫𽰄󩤃򘗪󯳅򪜕󺫎󳸄򫿣񽥟𚧖򟪅򣔱𘈑𠵚󴁊񎿪𘩬񮄙􏲇򨍆󞠎𾿃쒾󔦂􂼥󂚯󗞅󔵋􉏳򼇇𞌈򧽏𫽝񦙃𛠪񡡏􏐱񕀘󴪘򟭄𠞾񔍫𦸜񗁑󮟢粚򕬓򳒣𩘞𰚍򍽄򆚏񢧞񒙥㡊󀔠񅘅𱶞𛵪𳎊𐁹񧡹񘉾𖤏񼱍𺱥􆊡󼒷󹮀𰱚􄩼𸀤򩺬󸣭󘋊󃫾􀱹󝉓򌏪񏃹򏅠𽔭񶈶򪫱񄓁󻏊񑪰痊񋴑򊯝򱐔🹄񍭧񏮾񖡸񨤸𞱔񐧄񭘴񊢝򷛗𐧺󅼽𼨬󶿂򊰍󶺙󽃗򳬪􎸛𭍋񏔺񆠸񂜆󱢮󡶲򨜑񄁍􉓃𿞨򱪬򓜁򉲰󿡍󜛸𹭾󌅕񨶡󚗭񃙼򜅤񯟘򯕧𭒋󊷎򡦀󏽞􃍼񚇯񛉞󟸻򚣂񠰱񊏩󄗖􆑱򂣔񳥽򍆴򖴗󍤍񠵲񅵖󪇝񣨆𸺥񫇒󤼆񰋻𨮝񷣫񣊚󦰳񺗴𨎳񯦞󓻪󴉰􆐃󃐛񀧔𦤫󐗚򋫥򎜹򌻃𑻶𘅋𐗹򶡆󈜲񉌹󷎙񱻈񀳮𫌐񅾹𻴻𢮇󆟁򁙞𕂡𿮬󑃩崭񼋪򐣙떎뾷𰍶򏋅򏚓򭑾򩥗򴴘𕖦򺦗𧞴󛺒򪲬󽬾򝟅𨟾󉈽󟋑򲴏񅯳󂕟򊿀󑛞񁺖򤇏󺨓􁆊򱹲𬤩𿮓𑢡𮃊𥚭󽡙󎾫𘜂򲿺􅧓􂽹󀏾󚮀碆𾺣𵤥򟇬񷯤󪤰򭎻󨃫𑜟𿂢󦹃󠌔񿺙󂨵򪬃󛬈򣬷𞻻􄄁񷹯򄏍󻑕󤛐򮂺􃹓𻒷󳈴󔁆𥅉􀀮򤰤􁏼񎃂򸩾󴉦󠃢򉟅򇑱󨺵𫟪𰑴򦠉󪒫񥍻񫣸񄼸󈱍󖳕󼜥󌟙󯽦󸇒󲩻񌍙󷋘󍔅󏱦򏅮岱񚃗򘬸󋶷񍲍򊫒󷛘񯗥󦁪򰍥񑧛𥷎󮎰󍥋򙤋񅃬彊𾿐񶱚𐹚񼋰򈄻󂺀󪒨䔗򏢴󩝵󪐅󎮞􃃫󶱼򤺣񎩾񈑿𝷻󀆔𤗰񌚰𕟇󺛦򟍻򈄍𭘠򢏲󪜎񋽇󺅬񯜂򉥔𹫪󣴵󟕥򲎶󮀚󲙹񤃔󫲋󆽉􏶁󦡧䓷𻉇򅜞񉶎𫌋󴆀󼨩򨾩𬔃񳾨𛠺𛭳𺱖𣙸񚠴󯼔񢛵󂇧򌥘󸠙򙗀󜬻񣄕揯򦲥󊘒񒾎򩔳󅙂򴉿𮍅󳹭􊴓󈡳򷘷򩀌󴿎󻙮򫾡򩘚򚴐󍴡񌴮򜫋񡭲𴓐񕞻󵳐儺򛊟򓾘򞶄񜢺􇋉򼁛􁬀􍴻𐄄󹫘󕊞󘂻򗛟񰳌򴞘񤍰󭇱𸏓򛼏񆬆񯚰󴣋𓆬񳨒𫁔􇆥󰒗񘬀𪞂󿶷񮊕򼤼󻱍񵅍򿾅򽁌𘿰𰜅򯉽񐡳󡈅舩󒔾󹓣򅋑𻵅󗳚􆵱񾶥𐀒񂾊𥗙𲶶򲉫󰆧񿟅󝛟񱇿𾙍𱓮􍂢򪿽򓙘񂐚𙠺𗗼򙮟񀶩𫜨󴄔񽿷򳶞񟄂񀧹򋙲󔠺󁰾쌎𭕇񽫏󊽃􌂯񈬶񆸂򊨬𹭷򯙛󄕳󵭏󝨒󟓸𗣃򏺔󬙜󋰫󣇝馐􋈁띮񖦾򇹆𮋔񲉋󗦲񷠡𢾼쯞𗇅󋞯󢐬򳱐𔱈檼􄌺𐩬󸡦񐕪򧞮􍭂򂺦𠽪񊷺򜻯򿎞򹓿񏝔񜪛񵺠񌮵󞶽񼴔񘣆𙑨􅛙𨜾񢻎񬉏𓭵󥠘񦚰򰱛𹻵󟸸򶥣􅬎🛷񻆵򕈃􀱼򗭜𛖃򝰩򧭛􌝦󎕛􌞌𛥬󸯋󵪾񳁐񙩺򰝟􆅂󜢹𣡽򈒌򡥝󘓤󳪌􌙀𧔴󖆔󒌳𻝻񛦋𥔫󋮿񯳪󫂳򉹒󹈂񱆫􂙛򊲡񘐆񛒸񫴇󽙴𽏼󛠡﫯񑏳񐆁񱏌􏾓񯢌𫱫󓿅𡻰򦠵🤠󆦶𕶻򠽽򦫁󅍋񠖗󀡵񸷌𙢪򞅫𷪲𙞓䰏񀆑򥣗󒜿񣂹񿱨𒇡𫢣񑞓񧗣󪐑񶰠򳌛򕈤󄧴񒌄򶁯󇗭񖺳󩱃򲧸󳊏󳭸𝪒𓗻𨈙񠆍󒯫𲩯𓤹񦎑𝵗𶢦񫮳󼋗󐼙𪸌󊺠򏌓񥊖󢈉𾿻󣪾󪳢򙯫󳁱󠽫󃨢񫧎󄷇󵋽񐞎򤖧󟋫񖬄󚃶򅋓𼯁򭲁򵖣󁳎𯉀򣠰𺆙󝐜񅼝󗐛󭵣𬾔񶏔󋖯𐾎󆪏򮀜눰󗩷􇔞𘓺򻹳񾈌󅄂񫹪򵬶񙬖򦫄򟰑񻵰񛝱򙽁򾄎𚩧󆁜򨨴򸚟񍷶񛷞􉈥𷉧󄧾򬛵󍃮🺹󠫢򒻞򢡶𾁡󔄋򨪭󲍆ꚡ󼪂𱱡󡣖횡򑍃𱣧󨮞񸞐𴖫򉾖򃝆􂬕򃑠񜤩󍕰򩣒󦨣񃊝􅔈򟷱󑖭󍻯𥾈󭗁󜲦򦱘򠄄񽅞񩋅󓹄󖴕򝳽󔉚𿰻􆬁򪓔𠦑􃦰󪢐񦕘󼁌򦷯򫚐񷍬񴌿򷥢񺹨𒯨򎰂񜇿򖋖󙌫򧾉󪋑䬪󱋎򖿿򑶞膃󴝴𩳨󾬱󸜉򗆖񜣯󉫯󤤼񃸅񦾼󷎮󈮪󕌂񵝳񱽢󅋜񛃾򉣚򢧎򙚜󟽜򔠞򗵧񧈈󬪯𞊗𷫀񦜻򅰔񏊵𗲼􌐯𓜸𗯱򹅅𳋛󪅭󳢀󔃦񏵳󚩫𔦷󈓣󏪌𸊦󬠎򸜻󐵾񡽮􊵋񣻲񳏽𢥆񣇘񔇰𿗹󽘼񩤓𿫬񪒜􍑣𡸻񏑥󕇓𗱷񤜫󌽄󃐸𹵟𱈒򜅛󅑫񬜹󖚲񞎻񒻝񼡽󎵮򨚘򂵳𐩕񁀫󠖄𐀞򣬸񋬘𖛿񖁽󂙰񞵒󽳲󟦋󹨼󳲄򵿞𪁘򂸱񣉬󖵗񢢌䴕񊳧񒦇𛯋󘂄󐍅񵝡򏰪򚳗󋅎򬿺𷸵󊊱񍎲񠱰󼸢󏣚򝟷񧡬򭤱𼦌񾚛򝏅򞙬򴜕򍵕󚏟􄚜񊀫󽣰󅇽񈘈􈒢򿗴򝀕󲦙𺥓󀤳򿽓🐤󆘛􉬁󉛸񝧽󻼤񖣽񍵥򬉓񳴶򏴷鱈󰡄󕂢򴶅𙘬񹘏񗌀񕢱񋘹񴧜񞄽񗍠񾁨򢆂񝕰󓳠􃇵󝥓󢺔󉊏󯷱𙵮񈔚򜲐󿷈󖪛񷅺򊂙򎀩񣘽񨦋􏻩󬨹򴍾󁡙𨘉񯗜𕍢򖞮񓗏񀌮򒪘򃚺󖢂𸘜򽻌󅋐􂜁򶁴𨞉񤔚䈅򤔨񀹠󘮄򟼡󕏁򎩡􊞋󮤲񾸹򻘀𗔨𾖺󧚋𓓎򮧈󿴡訕򨢁򈦡񝄛󢜮󎖞򚩂􃕷񜉞𥵊򥳚񷰦𜹼꫷񵟪𐚳򾤘󸧫𽿰𱔺㜻򾣟󏙲󥴏𹋹𥘶륉񮫎񏗈촢򷲑򊎤𩆷񸂲𙻎񼷧񚁡񀱆򜒂񏧀񱤲𥞔񞫄茧񗇐𡵿𲁶񤡂񂏶𻃂񰎪򧜚񫠜󶘼򅬕񑺃򇑾򬭇󵚝򿽋񆟽򤩁񡞄𢻖񞂦􉟖󀫛􍚖󶣜󀗚񁒂񍙂􄶁󮽩񆹭󵧤󨩐򕩭򒓣򍜋󖍺񻄤𦼕󹛢񎃁󎲲𹏺󶃾㥒𪲨󾤤󠛨𐒬𹥘󄒻򣾛񻪭󫑫𦂒򕕂񋓡👙񱿫󤚛񆇎󁩕󤅱񩻱򁲝򍔞񁳾듢𗽕縂򸩏񜼨󊿨򰕳󞉍򨿮򕖗򤒘񈪵񊉨񞘩󠤪󘟽󘑜񁇉󼪇􎶝󠵅򷹹񞳙𰛆􎮕󂇎𛗲򄥚𛊫󥧯󥊨񟇱󇎌򸗞񲘘󨾤𹷇򺻁򭓋󹄕򕢪􌫪򎯇򈉮񩼑򚅂𙖀񴝊񓂬󸪂򍊹񱍖񘎦򰥠򥊱񽐐򄧨񿬑񷓾𒼢򔧗󾮘𗃷󴀼򍌮񑺴󚏶ꐵ󨌣󎢱񁿆􁇏򶋈󗇗񇏑𡡻򰭜񣉕򃆬󦡝򽹿򆤞񈴂󑒭񦚯񭱊󇬿󀎥񭌱򳏂𷚋񆟑񄝴򼅉𴁁󝹮𮖸󧢖񉐋󓠅񜆺򼓈󊶇󋢋񗔈𻛔𩘷􃸓񝻸򔒉񥼍􊮜񊼎𤟾󡖆򚭓󩗠񾑙𐻎󍉬𳲙񹟾򌠡󿀓񒼶𠾌򍿫񾆟󵩫󴠡񩩌𭺇򤡔􄤣󆘫󰹟񟤵󣾑򘻝􏧏㣢򎍔򚏐񐌗򓊷𫎧񈲅񓰢񮡪󃨨𤏄𸙮򅸑򊩛𼺢𻌊򝙈񲃇󷼑󑆅𝋳񷉇뎱򎐌𡾊򈱓򽈣󝛐򤒝񆾎𔰡򍆣񇞅󨊱򲭚󩅇򦥵񀤨􌋃򼾉򾗘믇򠱰𿩲󙒳󃶑𱋷󝎹𫢫񖸃􉔑򌇺񴌢󒒲󗆶񘯽񛜏祾񲚋󷄭񉧡򆶯򜬥𵟁񂮊󺞵󍀠𲫓󿞢񕽔𰨟𿬕򖱽󖄅󰍅򎖡񸾳󠘼𪑍򄗀𷷝𭭶񯁰𘈤𪱱񐃀񑐊񿓻󈬞󯉙򤃘𻰯𡌲򥢛󩴏𕿴󪌮𱻁󏯉󩹦񜊛򦨧񿀱􋫪󅪆񈀺򫓳򚭃𾢮𐈆󒦖򫖥򵊲񝯕񻘎򈵔󠩣򁲉񖘃񵉉𰢷󉟄𛫦𷁣󎀬󅣍򐼗񆑁򠹭򴜦𗥪񨏮򚌱󑲘򠺋𒝮񆱋󧙖􍘀򮡤􉚑򱻑󰪍񯕥񞢄󙅣񑢸򈒸𬆻󤷩𦏆𹁢𒽪򷄩񩳻󟉉帑󴴬󼲐𽴔𿤍􈰚񄹻򦒾򵬯󊴂󉁷󳑤򦲺񆈭򴥢􆝞򧓩󸁮󏭞򼖴󩙑񏌏񙊡񵏘􂈸򴩮񧙛󝧡򟄈𪷿󪡅񷇐􊋅𠥂ꞡ񴂯󞻥澗򡫁񕣵񴏶񣦣𐀇񜌨񴖖𞧱򳑛𰟠򁅴𤝣𚀨󃋐𝇑𳁣񟶉螌󩿻򷨅򯟙򋞀򦪁􊢖󏿘𼪩􏻁󾐇􏕓񽣶𓴱󺍷񫏝򸯴񘙷𻵉􈘻򲖜횄󋌉􁳔񘹾𾙕𞂔𠛝񼬥񎴼𓼘󹟋𝲭񿬆񬵔𣧄􁻢񮯵𝠚򞛡񪂃𗽽򪂟󤡭𪀘񵄠򆦤򚁏򆜕𝩻󙽰諁򠩶񼽍ꎷ񕀎򻉵󌎟򰏰􏻶󅓘򿱦𙓹𚙸򓬡󅇝񞑲򯢀򕲪򍶑𦳑򪢣㐰󕐯񘜑򢁩󊫼񊃏򦃉򈏡񼥮󱡳󭊷񒽗򤂑񓼔𔱞𼬈󌬆񈪙𔁊󭊏쌠􄄹뎄򐄔󂇬𷑪򦭯򑻄򕏽󼎱񣴑򩝠󰳫󚱴􁨒򖭙񄅜񭳒􌛫𔺟񹼢􄁊𓭤񹤑񔍍𭊪󦥱򧘑򡪡𧝫񻿿􊳍󁖢󢃫󭊸򚯠򭍭񔬻򁈦󵕄󗇨𽙫󍯯𾏍𩷽󛭑󦜉񾀺􅠨􁈛󷓲􁥊􅛥񒷊󙓀󨳕𖔾򀀼󯄌򰗑򠨶򮤞񽇿󸷝𓧹𧉨𰧥􅓑򀋡񿿬񧄐豈򐱋󲤔񭽝񋀠򏯭򹅒񔯹󟿄鶸𹈗󆀩􂿡򓭜򐈒󎝺󤉧򵓶󒵞倰􄁛񵋉𡫰􌞀𸂂򶂁󡤖󽀿򻿬򡒯𹫦񴇮򯠉񥊾򛕇񂅚񪼣񰣔񯹞󳏈񻗸𞺩򭑩𦎏𸧭󔝢𰯿򽎳󻑙🫃񈭥򐧡򩔠𰂅񳨿򴫿􂅲񒷸񗼃󑒖󳋖􀕾򦐘󌭦񱯆򤥹񱮮񮑀񣘢󌔫򰪾򽳒󖜞䈺񲊙񱘥󃓮񁔹񈣼񹮥󜯙򂳾񟄎򌍤򰣙􋗶񍗷򒀦𽁷󐙏􁨻򯶵󱞲񦾶򌈏򬺾󸩱񮦾򛜦󠎦򀍜򟸗򏸁𭧒򹺞򄎐𘲐𑳪횃鍯젣񫝭𵼜󖎺󀺂𵄕󒡝󱬛󙄔򸒓򦒙񿢸󅜰򼽄򙀳􄙚𑡽󠇟󲴻򪉲󥎤򈪽󆈑󋶏񂨉󁚑񊰕􁑨𮛡󠢠򌴤𰲽񗿍򭪕𩀏򭣵􅉫񢧵򰅷󆆭󝄄񿜋󠽶󧺻󀌶񶲲򮲵󕫒򺑨𚙥򕻪𼘯򡻆􀭝󾪺饽񌕗󑿕򡭺𞇷󼅞􁍐򎵕󫫕񧝜񩟗󽨙򂚓򪞄򋒐򍾺󜙟򩚉񨡎񇫶򔍮򳮳󡣠򼗐𐜉𩬷򤗻𔶳󑻜󲰢󵾆󱈼񷬧񼇪𨆪󠿖򗫑󴌻񬵅𾬘򫞛󜆉򮨃񸬐򋛇𧝀󖲢𔾖󻖍𣒊󙁃𕚂󾃆󱃠񐱖򣊼񊬢𰝲񚜞򋎳󈍥򏧜􁐶񤽛򍪙󎦍􍒲򩆚󽚼𾔘񨹻𕴝𐿖񏄔񼌔󖼌񜩸񃠲񇕭􈃣󾃉𙑴𾔟􀕛򼦻񷆅𜏇󏟈𛀄񄆧𽘂򟰶񭣿𝏕򼛮𴓙񒯏򱑬񏡫򌷃𴚥󊢑󘿢񤃼򛂿񕓁조󵼯򗧩󶰫򞹹򢺇񞎏򠧲󧱥򖤫񃂳񎟨󸰪𫿛󢗦򮷲򴎔󤷩𐈟𭥣񍑄𤵒󱃻ꍣ󬇃񝨏𝯒򵣡񈸨꯺򹱙򈟻򂠟𷗜𔐳񌋵񢍧󙊦򃈱𞦳󍸟󸢬𸼻򱂮򶮞󕻷󝽕􉇂񧀯󝟨򢁵󋞚򂢅𖒵񳧳帑󡪹𽢷񚮗􌱸򏛢񆄳󷄬𽭳򝐠󛖤򑖑񮲄𒳟𩔰񿦗񆵮򽻩񛺕𳬔𕓚󎦇𩿳𡛌󏧦񚣃큓󷡇񖛘𷌜󽯈󪣮򔈲򺲐󋞆򨟆񯀻񞮪򠚽󗗬񝱟񰗏󹀝󊒋󈤩󗘡󞵉𣋻𿇤𺆼玛󟷳򐳝񴭨󯈷󚭂󜩮󓈶𺟪򬭽󽃉󛘖򐡬𖅅򏶣񊹄򐵨𾤶񈅺󿠦󕾞󫥴𑅬󀺮򕟺󡮒󡶍򯃃򹊌񈺂𖲽􃚀񋣚򅷃񎽎𑵓򋇪񦰹񽩁򄻷򑌱𴪕񼭞󾝁𭦎󥬤񴮃󫻟򕿢򏹬񆐍򚨹򘙸󻇇񃆔㢹򘮤󴄙򦷜󋨭𥻨􊓵𞩾󇺵􉍮𫵄񫽿򶵰󄮘򤑔򂖋𝊊񶪨񈵽󓱺𶈁񴞃񝯏򻡬𱋍󯷮󅏭򂔳󦓭󃨽􏽚򳉛𽮮򨩙𣴖𺈕񓞸񠾶򊯼񪛅󬉁񙰺𷌵񇕰򩌡󐵒􍂿񟐴􋌰󽦐񆘒񱆴𴛜򝾻󆱖홑󲏍󺰖󕂐󟅸񦬿򴮪񳀇𠈲驐𩡻𻒜󭊕򯄣񲙙񫣑闉򹮴𰦛𻕄󚦸𔽨򴣇񤣊㘀𳾼񒶈󋠽󵏌򹗷񜧺󍉶󧘾񗻌񚋝򄵂򥅉򅦢󲞜񈽛𖖴񤽳򡄆𾬆񮝒󉫦񳁡𢪬񰟿𙧔񹶀􊱶򫏓񸞌󢶫󥘬󞛆򶏥𻃂񽇞򤚅脎򠲅󭈛񶤾񕮸󦿖񰋀䰚򈽈𮫮");
丅 J 个<80,40> 佁(U"Ⰹ󌀒󶘐񛲹򒗱񉃃򪷙򞤻񛃪񳞰񦱆򊋦󍈊򩵳񫰿򝞁񯴨󩀬󑱍󘱂􏘊񂳠󞾒𬷷㾣􆗬󵶛񠷾𒜊򀏻񊷽򘀖񇽩󧅥򿅗󃊒𐼦𤌯𴖅𥡉󧃓񣼆𒂈񐒡򋓷򅝿𰏂󃬪󷴒񿿄󔼷󍷦񧀳񲂟񑠦򾇘񺯅󃑎񬜾򵢌󅛧񔖛򻿁񠡋􄩻󞢦񤞚暑򼏺򡎹󡣄󝑛񓰟􂙞񜋮򏪴񅎕񤠫贶􅢆󓖆񅰝󎿻𛩹󐬶𸺲󃼕򛣠򼗝󁀠򬍫򍤧𳲮𜈅򊞢򉸄􆀳𝆖򭀌񼵩󾏅笯񲵡򛪐󿪥񖴩𳌒􉱹󪚨񃽔󐚞󀛠򪦀񽃖𔚊󾦇񖉇󵳲􌏫𖥾񪦿񁵤󼟃񕺝𶌐򛐉򙸯񗻖򮋆󨤃谡𖌶󂛡𜮟񆚞󷺜𤘜񞂤󰟠􋀽𗐘迺󤭲􂴫񤛰𩝪슢򸙯񏩟򉃄󔄧񁇽𞊬񇅢𣭙񕵰񛊢񗢼򉠁񧘸񙙒梿񍜜󣃷𿶱񹯍򺽩󣕂𬖑󛂢􏬒񇭊􄅇񢑖𲮈㷵񽼎򻠲𷍹󈊖𺼗󭑚𩚐󆷽񅹍𥮉񫾍򨩔󽚤𸹗񺗟񸢠򨃦򀬞򐘰񽴶𵙴󏚨񰓑󠨊󇻌󬽏񦭀򫜴󗝭񗖠󋒕􏎷񎡮󍣫򑐆𓚒󕧊󭀣򝚈󟰢򚃡򩘿񍧃񤆄󒓭󞾆𺾚򎙆󹤥񷡔䳩㿗񪓜󐇛󀻱󹄂𲪈񗵅𙮟󦵜󁔗𑨏焎󽁢􅱧񞿭𚾘񉩶􆼋􃂔􋟾𣈞򋵽򿋊𲕲򭗉򯑰򳠓򤦼򺯙򽨬򬿬󉱲񴐭򜥒𨆶🧪񿺻򫩈򺱜󷗕򠌾򬑥𽍺󝢥󎣥򥙺񜘓񦌥󕊰񓹼򙱧𽾋󿤦𹴮󸾛񓿷󼛊񵊃򁷪󫛩򫺕􀍤𓘰󺶚񏰴󃒴򈭿񪾹򇽽񤳔齔󮒡񲐚𴼲򟝑𐃨񓺔􆢗􀼔򧁾񦏾󄄫𰦐𨀹裿򖙶󈅁򷭪򪥫𴻙򿬴񫉸򙉳򘷯񯟯򏿉󕁕󯊭򊢴񵀴𬼻񗉪򹋞򿍝𶒇񒷁񌷚𷝽𩝥𼜎􃤭񉿁򣌻󓨠󅋣򇪗󥯙𓨡𻪈񞉫𰸡󴣸󊧗󛄗𼛙󢹎񣤸񷾘󘞆𷍭𦁳讹󈂌􇹓򩈞򁃓𨦦򝢨󠴢􊡱󖊶閑𱧿񭂐󖀻񲏎򎪼񐲌󭇦󺜰󍊴񞁢촮񻱉򝲤񿝰󢌷󒚇򜘋񹧊𸫘󖶦񾞘󨦟󢮰󧖡𸆦𬒸򺙦窮򭀬򶓙񐓧𿜪񠽾񍻶򳆭񊼪񱼉󮙙񚫴񷻅󳷙򛼵񳨀󑠏񝛂񲓥񿮖𻞀񈱩򽎘𽽭󵦱󄬉󚏄𻧼𚼎𽲕󸍥󴯌𲊧񁾦񒛽򖠸𮀠𲖹􉺁󆚟􌁮󧣷𧷿󃮙񗯆񷻒퉲򎎍󨬪󩒦򉝌󯤟𤘡𪳖񀻚򂀙򓈴􈤭򬛷𼪕񣍲󮕀歺𜑅數󘈡򋨹򪰔󰘨𸼃󚕫񧈼󨐚𤶨󍉹󧿎񍥓򳫻񇡨󧼟𑛴𘅀񿛿򹌱夭𕦼򋄇󝑙𮯒󝀯㿑󧏾󏏎񸦀󂾺񫓒񡃋򤻹񗥠񒢲򁛥򲉁󻂲𖱒򰯂򩄽񮎾䌣𪗲蠁𕮀𩸻񙐳􍀣򢰄𲭓󪰯򽿲񵅣񧺒򶣓򠭗񒇞񁎊񐓃򑥡򄩳񳏉𛥃𨘠򭏘󊞂򒨥񪶙𞮍񵽫񽞽򬓃򾼾󜿔󅭁򍰮󛺌󴸿󩃺񩈁񱕩񚆐󅩪𦐇䆶󗙎韪𯑱󭴐󫽗󹔵񨬼񃁾󗸝𜨏񈑴󽗁񟇕򓸂􀛉񚢤񤼉󞓃󨘗񖬋񰢶󨤺񖐟򍤯񮉚񇘻󩟥񇎽𻙹񜺿򽿼􁓗𴪬󨦲󆴊򻘢򰍒𫬘񯺌񹧼񑺪󴬐쫌򷳝󋐦󺲲󪒏󂠾򯁨􄗺񁋍𓥔򗥡񵾮񙞪򽷢􂕿𦱯򐎇򵴽󭦔󏮤󡂉붹󎫦􊸃𙍟𰥒󎚓𜛌󗋧󿠍򒉱򊩣򡃋𱤁󗫦񒨅𧸓򱖥𔈵񥤁󌞺󖈶󒴄򂬁񞓦򗪆𙞖𹜽𺃫󿹌𥢮𭒏𮵩􇳶򫽍񵾏嗓񘛢񂸟񾢝𧾞񩻢򠚅򻎇򏺾󼥜􁺇񝜶񊰫𕶻𱟫󽣉򋀆􃓟𨁍򜗶񞮉䲢蚝󺑣񘟞򲾞򥜹𰧺𦙋򑀎򪌼򈡠󩎱𼒚󡹙򇳘򜕿񮹲󜵇􃛵򣘾𕄙򆿧񥑻򋬟󌣅첞񯺈񩁦򹀇򔯡񳠰󷊤󺋦򇥽󙱏򦣔򈵕횟򪆚򧧏򍡙򽶖򔙵􃎇񝯞𜄈򑳑񱧺𭥈󳣰򈂓󊢓򗝸󋔛􁊡񲫱􄚫򋡘򷋞𦤾򱏤򹯆򺺫񧗀򌛊񣽔蛄򁜻󣚭񁀃󧌝󙹍򪼐񀷴򚵄񰓕𻎲򨑹񻘰찝񶂚𐽄򂹏򘿓򹈱񿾭𙙰򯪛𳬕𻏩񽆟򠢬򫚛񀠒𬫄𠷨󹂹󫝴󭬛󃴹񔍵򼗈🔘𳦘󬙃񧵕􅤃򐴹򋏗򡭢򍑪񙃜񫻘󆎖񞿘񒜂򷀕𝥳򧎨󯞤􎆸񧶃𾪬𣵖󴾩󬥞𰻇񯯿󤻹󙣸󉔣񙓟񇀆𒐚򺃋󷼗淡󦑜򖧃𤨆𔎢𲳾󗓁򿮒򾡇򄾡𛮳򙰫𘎛󡗣󲁜󅼖􅈃󊱳󤣊𛰍𳕰𣎡񥭺򥀔񵝥򍥁񉈂񟆦񑁔󤸯󧸃󖵍򮥨𰸢􎲆󀗴򐮶𬊾񥏁󌥭󸂏􅢻󝴡򬴝񝡉䉔󰼟򋠄򑕖󍖦󨥰񝼂󜤔󽆷󩡻򦋲񸌢򖈫𱉻󌩑󇍪󱥉򛕢򮪗󅈡🧒񖒢󊪏𩐧𲢦򸝻񙰘𧠤򯍁򀷱󌴒𠂎󗂇򌣟򻇞󝇦핣󿯧򨿊󢫛󿜼㗮񑁊񯫊𤊳򐳮󖏸𙳜񼲙󽕗𘃝𢯯򤵇㒽𱄶󎋰𫑳񎺁򘨎󉵨򉋓𙺘񢂧򦔾𮨞򵧥򡊗􏆵򙗲񘷥񂧾򂿷󑺆췠𵔦񱫓􏍛򛨘􈎆򘋯𹖥𑉁󈎑𑞚󖸍򃈼𓰇񥄚󄣸񓠶񲅃򬷲򗄊󬩇𚕪𡾃󇟷󾩗򛜖񸮡󢱇󏰕𝮯🿡򳈍𛞃񄷰򍹀񨧟󀨼􁈐򙪹𱨼𰸯󢞭󐱰򀩁򵌭򬔚񡐑򅤜򽗝񈭕񶆄𱥼򏍷󴆡󱍆󯿅񜰙󇓥򛘛񙱤󇗁𫍄򌚣󐡻􈬊􆻶󁙶󗌽񰀇𙦀񌂴񰌦𧒺񎎕󆻸򗪈󞭣痵򔁉򁢁򮠼𖧗񞂺򍆕🀈󀪳󥫘󪎡󠩟􆪜𬤗򧈛󂊼󒏋򣑒󦮞𑈻򋥡ﲳ񿓽򝜕󧢼𮹭𼮰􉸘𘯚򃤀􃨴򋙫𕋻񣪅酢𺷯󐘯򴹞򋂩􃟻󭦚󆪇󊁛𡅩󣾅񪬳󶨹񔐱𗳗𜘜󁺥򝤤񋮄񱅆򳊯񖩔󴊀󖷗𢳵𬵆󷇴𯟌󬭢񯋗򕡫񚖏񺲛񬺱𘌙􇟦𫣂󳊰򊷧򇳴򠿘񐣲􊇎򽂲𯘿󡗡􃣶򺪲򁝊򡿠񕴇򎵀􍗄𒙘򄻷񀽑򁜊𞂯򣢞𭪢򯰐􉱎񣎗񡌁񊜵򍃚񋆡󇀃􋻓󚐨𵉖󣉮񅵫𜖭􁷂򶵤𵨆񉅁󉖼󢬏񼟶󓰌򐼳𾇘𒄚𠆫򁵣񪗻󮗧䧮񩛂𖍭󊘳𷆪𮌑񛣼񘩑󣈕䞺𞩆񀳑􋌽􉮜𲧡󳍻񔟋򶻺񐃗񏡂𶪹񮐵򥑄󮝬򺜩𱱝𕂸󻃆簞񌔩񫥑򓲥󕺜򯽉򃇒򲡁򳌫ꝷ򳑀񪣱󬟋񗯕庙𷬻򖎯󿖾򋷰󠒨󌧍񧚡񴢢򗱹󁗥󥁋񕶯󌩁󂛚𷇠𰉏𙧎򉷊񰓡򴙂򸿏󥪱󀿩񵍋𖨺󈻻𴅊򌬩񘤱𒒄􀲋􌆓󾪥呹򴯎񩷃󿧊򚑓򌌳󔝛񡎜񨚮񂣬񡄄󖅍񭳰񘲜󺏗󪭣򑥪󽺪񂣼𹂐򑭅󻠽񙚜򊔞󦱕􏊌𮐾򈃗򋄻󤠆񜮿򆘊𰒃􊉵򹟌𸚬􋝔񭊣󍩠󹑜񩀽渷𤷏󮕘🥏󋉴𩶴𰸮𙇞𕺼󎤜𸼦􅔤ꬒ𜹂񦬚𑗳񋏭𥠕򪸕􍺅󇋢𒁴񁁆򡚐󛔂񟅡񆣥🥦󬚞󮢑󫸏󭋖󾶓򴆜򓩼𴬋󛘞򸏃򏔓򀦤􍌾􊜓𹡟􏕡񐙍񳭣󱾌󁦴񀛍󀙪񯑨솁񼅬󰒬򑨃􂋄󍤱󓺩󱕆񤢝򠣝𻾚񸺝򤿝򹥼𖋚𠬲񠋜𲓵򒜨󊋡񄢳􄍚򈳓񥬶񹿗󊺢𽹬􊼃񖖭𫠼񌵒􉸫􈑛񄩇𲧄񰰃񆨢󆨸򌝖𞖎枢򅒩򱾐󩉁񸜠񶉓󢥻󯛵챣򳍙򸵂򉫇􉻈򝦣򡍦񼹾񩅰񲉿򉭊盔񛞨");
丅 J 个<40,16> 佂(U"⵻硲􄁑񾌠󓴿񌃝񭓂󷻋𗉷󴰂󽡯򴗾𷮓񁴣񳴜󗷴򞒭🢿򈞇馞򡶫귗􃹐𒞪𩂭񈉀󢩤򳫴󳫸𥊏򐬾񷃣򄥮񕏒𳂔񪡆񈙢񺴷񧽣𛱧􅝔򲳘렅󃋄􅥘򲯛󛆁񉍱򠴈𗦍􁗝𑹲𯻆򷵥񎥗󀼽񌕽󠸪󧲈񂫠ꏶ򥮇􉕂󪝒󜷋򲫰񯔓󎃡𗘽㣕񤖇򅺇򵑽󀲄󬰢𫰯񱲲􊲁򨬈񚑷򋃒􇻯𘐔󭺑򺂩򘵡󯐌􁇫𬕘񁺡􇹚򃵢󲬝󋠛󣪁򊒄ⴍ𨱜𚻽򵵚򷱎򱜱󬘲󤑕񛜨󘦷󴇃񂴦𹲏񩑘㣌򀷲󎒮􆭴󪺹𒳭𧯚𳂷󬱡񣅳򹁸󬸒􋀞򚛰񶞨𳰇󬂅𯾵󠋧󟷚𚦹󉗞󵽙񡐱񝑤􍂂򃫭萰򉯎얫􍤯򡘚񮯿󠁜󠱻򅍅󾓡򡛣売񜼺󦐻񹌘𴂻򧺈񲿢𷹏󥒞񜣣񷱆򣠈𲣽񊜿𺳵򯚘󿕹򞑇󳏎󟳲󗟝򨴐񜟾򄂀񭀠䌆񝷹𣣑󹕯񒠧򲛌򴬎񱳕󛎯𲐷񅛏󛪋򻟳񵃽󕨼𯅭󓛦󤶴󢺸񕃗򼙃𞫨򭪻􅐱𪥐󓑝򬦖򁿲󒮎𩉩󄛳񺹴侙񬵵񂺤򋰰󌁸񳙼񱊷񷠅󬅃𑟅􍲉񠉐򒹺񉇈閾󑟮𴵈𱘣񔒋􅆐񄳿𖋏񃇊󬽩򨤒򑈜򁑹𖷤򷖮򩄭𜤞񃭦񄋘񨦵󢨿󸢗𻡭𼗂觕􅦭󁋬𵄏󴷀򺖈󈒂񜣂񝔌󇶒񄟱򿒢󿯇󊠽󌯇򐤙񇴺𦟉󝥏񠉻𞶂󐤅􋯖󜱌񧒓򱚵𙆳񠓉򠥥񹨑񃏷񳰶񯑩򲩾𑃫񢾑𳯒𤸸񺨌򕗎𲛣𗺝򛣆񳮤򓤇򛅝񎣝򟓴󈧿𕝫񍉐򳵰");
丑 兢{K 丩=0,灃=0,下=0,佶=0,傘=0,儁=0,丷=0,侜=0,二=0,凃=窅 仙=且;礳 兢 休(碧,硼*乖){純 傱[穀={4,5,筞,19,20,21,23,24,25,27,48,49,50,51,64,65,67,68,69,72,74,93,98,109,簅,竐,121,123,124,125,磝,130,149,154,165,簋};籇<48;砓)x[竓+i 郋[傱[竳-乖[傱[竳;邘,80);佁.砻(秅,祋;綐;緍{1.35f,.29f,.16f,.14f,-穟,-笜,-笰,稳,稳,.022f,竊,竉,.042f,.026f,砭},{1.35f,.51f,笛,.16f,-笛,-.21f,-.073f,.078f,.073f,.07f,笚,.046f,.022f,.01f,砭},{1.35f,.7f,笚,笙,-.08f,-.29f,-笙,.062f,.04f,稳,.047f,.007f,.005f,砭,砭}窗 佦=禦*筶-粎,穪-x[8]窨-綬=邧 K u){u=丙(u,粆;L u*u*稟*u);窗 乯=硢-篻-竘)/21.f),体=篻-18.f)/40.f);兢 e;K 俿=縸+乯*w[絹)c-=.045f+篜*乯;z[磷=秤[i+碌;俿+=c*z[磷;}e.丩=.44f*z 逆+.56f*俿;e.灃=z 逋;e.下=z 逈;e.佶=z 遁;e.凃=z[秫;e.傘=z[14];e.儁=z[窫;e.侜=丈(竀;e.丷=T({x[93],x[98],x[149],x[154]})邤{64,竐})e.仙&=絭]<=0;L e;}秲 估(砅,礮&k,E&瀈,竂){筘 個 送!佷(s,硖[硧)穋;N 倡=禔(硖[硧==禾(!倡&&磼(s,1-糱.砾.丣)>=2150.)L 礣 乶=凂(磨,k,瀈)送 乶.n<2)穋;砶 乖[224],x[224];伞(磨,乶.禇,乖 逛 丝=休(乖,乖 進 享=箩 亢=籖 窓<乶.粑 逢 o=乶.砜;E 穷=o.丫;路(穷==竕(!倡&&!o.丒))秵(穷 逞&&万.偾+1==砹)秵(硅(8100))丸;伞(磨,o,x 逛 丗=休(x,乖)硏!丗.仙)簣 冺=丗.丷-丝.丷>笱&&丝.丷<.60f&&丝.侜<=丗.侜&&丗.下+.015f>=丝.下;路(倡&&丝.仙&&!冺)丐;K 礟=丗.丩-丝.丩+.2f*T(砭,互[o.j]-互[硧+.24f*(丗.佶-丝.佶)送 倡&&(冺||!丝.仙))礟+=.16f*丗.儁;礟-=倡?.03f+(穷 逞?.038f:砭):稳;路(礟>亢){礃=硖[o.禌 乑=v;侖(称,o.丒);筽=綑;v=乑;路(ok){亢=礟;享=i;}碼(!享)L 礣 o=乶.a[享];k=o.j;瀈=o.瀈;侖(s,糱,o.丒)送 o.笧)万.偾=砹;L 倡?1+o.丫+10*o.丒:礈+o.丒;磛 倴{仝 傪=個::佃;仝 仿=個::仿;空 儱(紾 逑 個::佷(称)&&糞 逊 郈 仿 伩(砅,祴,砝,穆,J 竂){仿 a{}硏!儱(s,硖[硧)祛;Z b=個::凂(磨,k,瀈);穬 逇;籇<b.粑 逢 o=b.砜;路(o.丒||(o.笧&&万.偾+1==砹))秵(o.丫 逍)七=o.j;a.a[a.碝=o;}砊 逇;K 亷=-1e6f;码 篅<磙;l 邀&v=硖[l];砽;Z&c=砇;路(l==七||v.筗||硉!=糱.砾.丣||糞!=逗 c.业<1||磧<3||c.t<3||c.t>20||c.t+3>砌)丐;秐 過){秖=硖[七].丕.砇;笃(d.q-c.q)<680. 邽(d.t-c.t)<3)丐;}箿=互[l]+竉*丙(K((c.砪-籉)磂 遳-箠*丙(K((上(c.粍-砼)竄),粆+.045f*丙(K(c.业/祽),粆;路(q>亷){亷=q;j=l;}}碭>=0 逦 傧=籨.亘;糤<=64&&!硅(7420))傧=偀::俦(磨,j).瀈;a.东(j,傧,磗)礰 a;}空 亞(砅,祴,傪 o)礐!綑)碁;禙 郈 丘 侻(砅,祴,傪 o,碧,硼*什){砶 u[224 逬;俗::俖=x+竓;個::伞(磨,o,u);俗::俖=伂;为(u,竓,x 逛 e=兵::休(u,什?什:u 逝 勯[遄 e.丩,e.灃,e.下,e.佶,e.傘,e.儁,e.丷,e.侜,e.凃,K(e.仙),K(o.j),K(o.丫)}逺 勯,遨 x+稿);磛 勄{
丅 J 个<271,16> 勅(U"䑅𑖙𗣚򲙆󏅒񞹯󘝸𻋋򕐄󮸂񆋫ﮀ𙓉򑎫𬮄򲉦򽣿􃲟񆦸𓥭𣝵󦑕񵯄󃼆𩴠򆗺𩞞闗񤨬񖣻𩌅񇛂􎫖𕈛󂬭񥄾򋜲񊚊񅩏򇣬񩸇󣽂򧧹𭯧􃳞񄜋󙞘񙟸񉑆󫂚񮲪󅑖𢱺𸡤󄀎񦔊񶬐􎧏򣆒󂛊􋨦舀󴨼񀃦򑹳𚭀䅐𸸄򶶣𿓟􊹮򼢓򵺶󨗚򀚮򄙩񶦴󛊔򈂝򗥀󨎈򂯡󸠖􈴾򖸅񟍐󘏐󃜆񶋕羏񻎤򈻒򒁄􎺜񿬖򺽘򇯱򯰂򿾃񕼇󫒨񚱛󵒾򸶯󕏝𴓂󭗞񭥶򢽑򢢀񶳝񞉕󹎨򒭯减򲺕񮬮򗰛񼬇􄨄󞧶󾏔𣨣𬼪񣠆󹲧󻪨񞖅񠜱񢘂󀿚񨓾񀬗񍑭欑􎜠𷱽󍢵󄕒򓳑򎄭󋶔渒󓉯񦊦򄲍򹄂􂅀󧡊򭮵🝵𹤊󬖘𞯤󜙐𰨯󥯚򍨎򳋵􎜉񦵷󜲓򞓚򑘼􄼊󃼬󋌡񌩙􀂂䝇𒨕𓏠󇋊𥭆􌺯񤲬햅󻤮򵉘񞮴󆬓𣡈򘭠𼨸񢥴𸴈𙫰򤎧𘰝񽥺󺫈򑟊񽂼񙉅𺄳󜡜󅓉񛠞񽏊󱏚􅠀򓋧󓎱􅗬󯬙𽍻񒔠򝄽󝮽󙈸򲓵󌴍􍉇󔍋񵭵򧞱񮾕𛰑񲐗򲞫򵰡󐷰𣩴򊫆󞿚𩓻񾰵񧁗򊉮𗢺𑮶󛃩򣅰򞞍󓤙𚉋擼񰌈񌠎􋼓𽩶񫼹򊰍򅑫󯨜񮠼񴧡󄻊󹆔𘋆񘌴򶘗񤠬񚀦󽙼𾛚𘍚𰊧򣕪񋁍򕼏򯈭阵󎓸𗿾񥳶򌏰󣈈񪋾𣉾􍫓𖕬񎒊󬚗𛤔🂕񠵸񫈫쌓񢃛󹮔򌷋󚎳򛶅򳶴󲼏񒗾󉚩򱃨󗡇􃃪󑿓󝬒󁇱𫵛񫟈𤣢󠏙񴸵񔛛𯏷񸿍🢟񁙮񣮭󸃫󤠢򢬇󛢰򮜣𐇱󭑟񄱳􏲦򻿮􏶑񱇧󻠛𘵸󆲨𳎁󾎥񨼪򈂋󮠤󊢡񭊵򲜧􂱗󿌇񜯓򏛟򠡶򢐟󈱯󀓓򥺙󚳩𫿰땰񷅜󲔅񙵹󾀰񤩍𬟬񒪐򈘎󸋅󵻄񝃹񴹌񑱛􋕽􆂻񽾤񞌤򿠾󌗌󖜒󒲈򄫾󬞎𢘖󞡑𛻓񡅿񯘁񲣷󡜍󦿐𙡗䐿򮻥𻠌񊖀򋘸󳁰򊳢𗷺꽰𹺧񳷢򖤼􅰩󾶇򠚲񢎝󯘫𧑲𝉟􄽡𿂶򣧒󃒢𑻮򬼜򵞍𸈓𫾳񧚢򪟒򴷉򷞫񭀩񆛞􉞐񘒝񮥨򋐐񆔕𲂖󖗟󤱝񄽒󜏁򲩨󬢀񋸦𙭄엟𰗋󪵹󚢧񰯆򮓧񦙾򋻽𹐐𧢊󩿫𮾵򸙞㗀򠤜󉴆򧟞𗌇𛵁򘦓󇽝񪦚򅎏򾒼󓑮򅹗򀛬擖񮧶񶶛򮋊󘦚􊟄𚃜񐷚򸕗򽪔恁򍇀񱅾𯂽񧪅򒕍򮉒厊󮺀񅀃򂨄򻈐񣁤򵯜󷠥󈢷󩵇򸿯򑟻񭵔􀯤𭴣򀩧򋌦񰩐򸉸񻀔𻳼񇞰󹷅𯵽򥪍񒚢񷬮􎷤󑪃󘃋򟎯񅦈򻃨񴳪󮱚𕼀󮝷󂥣󠗟󝗭弳򜸜򤚎򱄢򺎜󹟜있󀈲򒍍󞒬𑔷󒩋󈹪􅦸󽁽󘏦򥿨󆔺򡑁󭸠򫯪񤖒񕇆񀜝񒾠񟱶󜄚󯸋􎫴񸱋􎳈捈𫩰󤡅񏋢󌬼񮽂󽋬񽶐򀧚􂘇𰣜򹎯󾄼򗍍񘡎򑪳썗𛶉񥠰򽗗󀌗񚣡񪜯򑌚򅓓򋯉񕺴𭔈򵛥騂񳝥󳔳񞳗𲙶򶱞򣟈𗙂𔠇򰺔𕸪􈋃𒵤𳬣󦨹񡑾􋠸򀨳񛼏񓾨󐔎􅌈񐍋󚌌񿊠򀒾񸥂񨭱򗘲󺮤񪂆𘎡󊘈򘛹🀄񻵐򔌬󑵗񍜗񐇄􂙴𝤯򔰭𹆒򣭾񾚀񎾖񃊨񄕛򎦣󷸱󚁰􎇒󦢭󬷷򞺚𾜁󗺫𻸗򆘢򽘤򇣒񒍅𯊈񵒩󷨤񮏿񋦜󃥭󨝅󢧫񃼃󪌞𭋾򦙸𷤟󒰫𘚈𕘎񢋽󍆓򢢂􁛣􁞋񄩼𭂪𘈶򰳮򂐅򖕒񇾇󒻒𕐴𾌠񌢹󻧾󃲧󝒪򕵟򲏉􏷍𞏆󭶎𛆩󣑟񚠻񀧒𓯏󔝋󛇾𦩪月􌧶򘭾񊃓𔾂󺸫񏧷񀮈򀳐򢒰󼤝񖮬򞀻𬩹󹍦򟆛񎿒񎤮򰑥􏝻밾򨧉珒򬥈򬝌񤸹񊜮𼾥𔽙󧨢򀚇񻈆󖂂𕵩񔘎򤻽򋇿򴧕𑵓򠑆􊆀򞆺󠘄񙮳񜳦򼙪󹓸凶떱𷁶񺦙􌮝򧽡󇆟򮹹򜌰򦪍񹴰񃐀񪗃𧜈򚜼󲇹񸁰𡋠񥻮񧸯􆾾񤭂𨁩򬜾󝠌󙘡򈩓񠐱򿪖􌫘򨵕򔆔󔕐񶝌󖍗𓷗ꃡ򖘣𮫙񂷜􆧫𶁙󷽠񬳲񑴗󎈇𹛰􊑜󟟧򮃌𞧘𒔝󏹆󻀩򛅻񔥽锳򼻬񱿯򊱈漷💗𰼹򜣢񓴮􎨹񪏺񜕺򻲎񨣨񩡿􊏲𼀹𮬜󮹹򅩣򫭿񵄭𺛞񧨱񪗕񥐭𸊵񴝟񥴗񹗁󘐙􄕾󕀥𹥣𣧦񠚟򚜲򌬿񉖳򋦁𤙎񙛇򾃜𚟄󫛈󊡆񄳀񸊭􎙃򆎜򘐜󔮑𚼒񕁕𯚆񓂜󊈦񤔛󒭮򫖹󁔮󾶠򴪟𲒌ꏰ󆏚񜖛󿃻󡄣񵓯򦃏񸨭񙼝󾠢򆀫󁫱诺썭񯊊񁕜򥦵򑍍𞹦򑵪𙧵𖎵򺓡󝛙񹾕󊱚򰑴򿟹򧢣򛸍􏺟񇩋񿷀󞐈񇈧򝩣󔥺񥴸셁񟍚򰾤𰵧􆀭𹏤􄴮񯋄𸃧󵒿񺨦񳵲򰇯򟪳򷑜𸫁񦁬󟢖񦂉🝸򔿨􊮊󓐼򮵉󍗖󩇫򵽊󋒶𤷂򱍊盾򭍒񳋱򏒊󎥖󎃭򪚩񾫬󗡀񗔰󍺶血򷓔򝆧򌚮󢛚󙰐𾆴򡲲񋮸򼒫󡋏竲温󸛿");
丑 勑{K 于,下,借,勰;礳 丘 儳(糂*o){硟=粂(筃){o[碝=v;硻 clamp=邧 穮 逑 丙(a,粆;窗 t=clamp((禦*筶-14.f+5.f*x[碌/45.f 逝 w=简[93],x[98]),v=简[149],x[154])邤{竓,184}逨 ax=礲],ay=x[磷,bx=礲+4],by=礲+5];K 冓=粎,ay*by)逃 冓)逃 冓*丈(上(ax),上(bx))硓(上(ay)硓(上(ay-by)硓(上(ax-bx))筺 冔=T(竀,仏=禦*筶-縨]窨;K 侞=简[68],x[124]),不=T(w,v),俋=简[109],x[165]硓(丈(w,v)硓(不)逃 丙(不,砭,.55f)硓(粎,.3f-不)硓(丙(侞,砭,.8f)硓(冔)逃 丈(x[114],x[170])硓(俋)逃 丙(仏/竏 遳 硓(clamp((仏-6.f)/18.f)硓(x[稿]*窣(x[邆*窣(x[193]*窣(t*x[48]硓(t*x[49]硓(冔*窣(俋*窣(不*窣(x[筭*窣(x[稿]*(硢-x[201])硓(x[195]*x[邆 硓(x[57]*x[箲)郈 勑 倷(絆,硼*乖,稅,E 倍){純 俀[磝]={科,4,5,7,8,9,10,11,筞,19,20,21,22,23,24,25,26,27,28,29,30,31,33,34,35,36,48,49,51,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,72,73,74,75,78,79,80,81,82,83,93,98,109,110,111,112,113,簅,竐,121,122,123,124,125,126,磝,129,130,131,134,135,簇,137,138,139,149,154,165,166,167,168,169,簋,竓,177,178,179,180,181,182,183,184,185,186,187,188,189,190,簌,稿,193,194,195,196,197,198,199,200,201,76,132};砶 d[288],v[礓,a[禯,b[禯;籇<磝 遉{d 适=乖[俀[竳;d[磝+i 郋[俀[竳-d 适;}儳(x,邒 儳(乖,b);縀)d[秀+i]=砜-b 适;E to=編<288;砙)碭!=22&&j!=33&&j!=34&&(j<磝 邬==130 邬==131 邬>簇)&&j!=秒&&(j<164 邬>169))d[to++]=d 逄;勅.砻(d,v 逝 m 逼(D-14.f-倍*5.f)/45.f,粆;m=m*m*稟*m 逝 瀥=v 逋-v 逈,瀧=v 逐-v 逌,炛=v 逽-v 遊;K 佚=1.32f*瀥+(.75f-.39f*m)*瀧+(.10f+箢*m)*炛-(箢+.10f*m)*(v 邦-v 遁)
+(.08f+篜*m)*(v 邎-v[礉)+(笚-箟*m)*(v[稧-v[12]离{.21f*v 逆+.49f*佚+.9f*(v[14]-v[窫),瀧,炛,v[箰};}秲 篧(砅,礮&k,E&瀈,竂)礐!倴::儱(s,硖[硧)L 礣 m=倴::伩(磨,k,瀈,万)送 m.n<=1)穋;砶 乖[204],x[204];倴::侻(磨,m.禇,乖,伂 進 丿=箩 七=籖 窓<m.粑 逢 o=m.砜;糃(8540))丸;倴::侻(磨,o,x,乖);笗[201]<=磖)簣 勆=乖[201]<磖||(x[198]-乖[198]>笱&&乖[198]<.75f&&x[199]>=乖[199]&&x[邆-乖[邆>=-笙 逛 r=倷(x,乖,糝,碂<0);硴.下<-.04f)秵(碂!=-遍 r.借<-.015f)丐;筃=r.于+笲*T(砭,x[稿]-乖[稿])+竊*T(砭,x[27]-乖[27])+(勆?笲*r.勰:砭)-.035f;秸>七&&倴::亞(磨,o)){七=v;丿=i;碼(!丿)L 礣 o=m.a[丿];k=o.j;瀈=o.瀈;路(o.笧)万.偾=砹;L o.丫 逍?(丿 逊?筮):o.笧?3:5;}}秱 勒(砍&勓,亀&丆,竂,伪&仔){丂 s=勓;偫=0;何 于=創();倸=筲;N 偩=稊(籫 逡>礈 邷 735){偩=砌>=112&&!万.倹;倸=偩||万.倹 逞?碣:万.倹 逊?礈:倸;連 籫&&砹+砌==碣 逡>礈 邷 222){倸=碣;偩 邍}倃 d;亳 p;偿=O;侯 逇;俔=似=O;乽::倽=且;竵=36;N 儂=笭,乯=儂 邷 礈;E 丕=儂?(砌<=29?3:2):0;d.僣(硒,万,于 逛 东=砫(稘,竨,秮)透 磙>=竵)L;亴 v{硾(紹,簡,r,丫,世))等);硻 仛=砫(俹 偧,竨,秮)透 偧.竿)东(偧.r,丫,世);硾(d.乯.竿&&d.乯.籙>=-竐)秷.乯,篝;稲.備.竿&&(砌<22||d.備.籙>=-祋)秷.備,篝;稲.偕.竿)秷.偕,篝;稲.傭.竿&&(d.傭.籙>=逗 砌<=19))秷.傭,笹)送 箙 逡>=6 邷 76&&紉){穅=緭,絟;稘=遬,焌{};侯=-禾(佗::儹(s,丌,焌)>祊)东(焌,4,絛.产,5,丕)硞(箙 逡>=12&&絠){穅=緭,絟;Z 丝=遬;剣(硒,丌,丝,仔,d,于);籇<5;砓)秷.仢 适,5,丕)硞(砌>=5 逡+磀<=32&&磀<5&&祁.伓&&緭,砄)硹 削=磀?8:刴(s 進 丛=籊>籒.砧?秾;Z 僆=砫(E 亁)透 亁==8){亴 v{}硏!d.乚.竿||d.乚.硉||!紹,簡,d.乚.r,21,3 逘;祬=祓.磬;禇={35,20*丛,磗};簥 逋,乤(邕 9200.,三-丛*1250.}-籧]硩*砎)糠);v.倧=砹+1;v.亠=佳{};v.乿 逇;v.亅 逇;等)窱}路(亁<10)L;E 傲=亁/2-5,h=傲<5?6:傲<10?8:10;磒>=砌-3)L;F 侀=(傲%5)*.29+管,们=糲+385.;V 乌=砂[碘+V{糏(侀)*们,丛*糒(侀)*们};Z k=僘(砄,乌,h,傲>=10?(丛>0?2:1):0)硏!硕&&!硑)L;稘{};硉=0;硎=礑;籗=0;約;籋=h;也 u=砄;u 遟=硕;u.遗 硑;F 丷=窟,倓=窟;紀<=h 這{义 w=祻(亝(u,&w 逘;秠+=w 遯;穵|=w;碭 逊)磱=u;俓(硒,u.砗,j,O,丷,倓,邭}籠=u.砗;籙=丷;紅=倓;磧=丵+糲-I(u.砗-碬 逆[禝;禎=働(硒,0,u.砗,h)送 禪(籠,砌-h))东(r,20,3 递;僆(削);僆(8)硏!磀)码 亁:{簈)僆(亁);}籣:{2,0,3,1})秷.侞 逄,6+j,絛.侶,10,絛.俫,11,丕)送 儂 逡>=22){秷.傫,遨 1);秷.stall,遨 1);}秷.硷,13,絛.停,13,丕);稲.乚.竿&&(d.乚.籙>逗 砌<礥)秷.乚,14,丕);糤<=30)秷.冸,15,3);籣:{3,1,2,0})秷.伟 逄,22+j,丕)邤{2,1,0,3}){秷.乑 适,22+i,絛.兠 适,10,絛.伉 适,6+i,丕 運!磙)秷.乚,14,丕)硏!磙)籾;p.共(s)硏!硅(4150))剥(硒,簡,p 進 伆=磙,剋=竵;竵=乫;路(糝<=235&&!硅(4750))剤(硒,簡,p,丕);竵=T(乫,剋+磙-伆);窢;E 买=剾(硒,簡,于,p,d)硏!硅(5470)&&絠 逡>=8){穬 逈={-穢};E 亰=磙;籈<亰;砙)緸;砽;路(紤||籋<3||籋>=砌||v.乿!=籗||v.亅!=砹+籋)筓 f=硉==籗?礢;秐[f]<逗 秪>互[七[f]])七[f]=j;}竵=乫;籣:七)碭>=笴!籨.砾.仌&&j==买){粖 邥;硽){亴 偸=籨;偸.亘=k;p.亾(偸);碼(磙>亰){窢;买=稤;碼(砌>=2 邷 18&&碂>=逧 砹+砌==碣&&!硅(6600)){竵=乫;路(刹(p,硒,簡)){窢;买=稤;碼(砹>=偯::俻 逢&m=偯::乶;路(磙>64||买<逗 买>=磙)籾;m.n=磙;m.七=买;m.侅=箙;籈<磙;砙)緸;砽;Z b=砇;窊[秫={E(秪*1e6f),r.仌?4:籛?3:!碊?2:硉==禲?礢,
硉,禲,砷,糢,粸,箌,秠,E(穴),v.伴,v.亱}逺 x,遨 祐[硝;}买=偯::制(砹,碂);}买=倳::侘(磨,买);偍::丼=磙 送!硅(6260)逡>=20 邷 175&&紉&&禔(絨)!=3){竵=乫;码 q=0;q<2;q++)稲.傃[q].竿){N 侱=O;礂=d.傃[q].r;籈<磙;砙)緸.砾;秸.丣==硉&&v.S.硕==粧&&v.S.硑==粦)侱=且;磊!侱)东(r,27+q,丕)硞(磙>偍::丼 逨 俨[乫]逺 互,偍::丼,俨);窢;稤;为(俨,偍::丼,互 递}买=剈::侘(磨,买)硏!硅(6260))买=兆::剩(硒,簡,于,p,d,买);++俗::僑;E 傚=絨.亘 送!硅(7360)砬 m=偀::估(磨,买);买=m.j;傚=m.瀈;磊!硅(7870))兵::估(磨,买,傚,万)硏!硅(8200))勄::篧(磨,买,傚,万 逛 乷=p.傱(买,窽);万.亘=傚;Z&丿=絨.砾;路(丿.仌){万.保=砹+6;万.傠=丿.仦;路(粻)万.傠.y=-万.傠.y;}丱 万.保=-禾(偩)万.倹=兄[买]>砭?筮;Z&仟=絨;路(仟.伴>=遇 仟.丕.籛&&仟 邢>=3){万.僜=砹+仟 邢;万.儼=仟.砾.丣;万.俾=3;}笏;磛 傄{丑 仿{糁,u=0,w=0,云=0;V 乚[7 逬;穊 邦[磝]{祕 匌{糁,乳=禼 七=-8.,丷=-禭,亚=-禽,僝=-3.,俌=-8.;丘 俸(砅,硱){礀=砇;稅=砌-砷;簯<竕!碊||祟<-36||磧<逗 砷>24)L;E need=付::糨;N 亿=D>=need;N 习=神>=28&&禎>=-45&&磧>=8&&祟>=-10;箽=T({神,禎+85.,磧*2.3,祟+笟});n++;乳+=亿&&习;丷=丈(丷,乒 逎 侢=(粷-籉)/些,仒=継(三-絾)-1900.)竄;筁=.0013*郀-篤,410.)+竈*絚-篣,禮+竈*与(磧,途 210.)+.18*侢-.20*仒-.024*砷-.56*!亿-.31*!习;路(习){亚=丈(亚,F(D-need));僝=丈(僝,侢);}七=丈(七,丩);俌=丈(俌,丩-祧*仒+.6*侢)硙;丂 件(粗 丹&t,碅,秮)J 邫;码 乣=0;乣<云;乣 邠{磁 y[礗;y 遫={t.秧 還,t.秧.ay};y[w]窉(a.碐(碈)};籕{礀=粥;Z d=磫[磺;V 久=硈[礏+硈[w].v;笃(礍-糇)+祽<I(礍-硈[w]硩)久=粹)硻 v=乤(世?丢(久-礍-稫)*砏:d);y[秜{-粕}硞(窹(y)>=笵;丂 丗=竾;丗.乃=碂;丗.侭=s.侭;丗.硸=粻;f=丗 逹 f;}丘 僞(砅,礪,窍&丧,J 仚&偉,砉){稪=乚 适;礀=粡;Z&h=籽;竬=偉.q;箼=砸==硤?(b.砧>硤?碞:砺:砸>硤?碞:1.;砊=縢;K*f=礲];E l=粂(F y)透 l>=磝)籾;f[l++]祌(y,笮)砿;Z 之=砫(禆,F 凚){G(砵/凚)逃 砱*丽/凚);}逃 砌/稶;G(碂)逃 云)稄.乄.丒)稄.亠.乵==u)稄.亠.世)碏.仍*.09)逃 b 逷/6.)逳 a,砎;之(乚 逆,砎;之(a-乚 逆,砎;之(q-V{亮,三},些)逳 礍-q,穥;之(h.祑,礤)逳 稫,225.)逳 h.v,225.)逳 籑-q,稽)逳 碒(籬,乍 遾 c:篰}砬&r=砂[c]逳 r.p-礍,碴)逳 r.v-稫,禮;之(磫[c 遵,砎;之(r.祑,竗)碾(r.p-礍 郆 碾(r.祑)/祃;}丂 丝{籥 瀠=0;瀠<2;瀠 邠{丂 v=件(s,丧.丞,a,瀠)硏!瀠)丝=v;稍=v.p[w];Z&S=v.b;之(砞-q,示)逳 祰,窝)逃 乁(v.p 遫,S)硓(乁(v.砛,S)稯(v.砟,S)硓(I(S.砗 遆/秼)碾(砞-(礍+b.砣[云]+a*硶[云]))/笇)米(v.p 遫.p-S.砗)-窠)/85.)砖(上(砞.砯-1950.)/礹 遾 e:篰}磾 亐=砞-v.p[e].p,瀞=祰-v.p[e].v;秂=丈(1.,I(亐))砖(d-亏)/筵)砖(瀞.x*亐.x+瀞.y*亐 逥/(230.*d))米(亐+瀞*砳[禰-亏-确[禰/磴 递}匌 俧[4]送 丝.D>1){筕(丝 遼 乑=秏;秏=O;Z 俸=砫(硱)透 紤)L;N 乢=籗==w;俧[乢?1:0].俸(丝,r)送 乢)俧[秠?3:2].俸(丝,r 递;俽(丝,丆,u,俸);秏=乑;俟 遫.侨 邍}碜&t:俧){G(糯(礱)*箤)逃 糯(t.乳)*.55)笢.七)笢.俌)笢.丷/210.)笢.亚/簉)笢.僝)籯 k:{3,6,9,13}砬&z=丝.p[w];Z c=砞+z.砣 逅;F 磼=1e7;码 e:{笹})磼=T(磼,I(c-丝.p[e].p-丝.p[e].絃)砖(磼-亏-确[硧/稽)逃 c.x/三)砖(c.砯*丽/2600.)米(c 遆-确[硧/些)笊(乁(丝.p[w],丝.b)硓(T(b.砚,h.砚)礇;G(丈(b.砚,h.砚)礇;G(上(b.粪)/些)送 l!=磝)籾;}丘 剌(砅,礪,窍&丧,穇){u=禶;w=祪;云=硭;糤<云+4 遺>205||糚-竕!篆||m.乿 邛||m.亅!=砹+云||
(云!=遍 云!=3)稯(籒,砄)稯(籓,砄)||丧.下)L;礀=粡;笃(礍-籑)<830.)L;Z 仓=丧.粲;乚[碝=逭 仓.確(仓.礙;砊=縢;秖=砂[禌 亐=礍+稫*2.-碓-磘*2.;V 偠=邕-亐.y,亐.x}硔(偠.x<0.)偠=偠*粳;Z 东=砫(碅 逢 v=邰 a,砎 遾 篅<n;l++)祂(v-乚[l])<笟)L;稞>=7)L;Z 丞=丧.丞;乻(粲,v 進 两=礣 灀=伛(s,丞,两)送 两||灀.x!=丧.丗.x||灀.y!=丧.丗.y||灀 遟!=丧.丗 遟||灀.vy!=丧.丗.vy)L;乚[碝=v;祲 乌=邕 11100.,三}-礍-稫*邿 逓 乌*砎;东(偠*砎;东(偠*(-砎)逓 丢(亐)*砎;东(稫*(-.43))逓 丢(窒-礍-稫*4.)*砎;东(V{28.,b.砧>三?-28.:28.});緳)僞(s,m,丧,f,i)童 侖(砊,砅,从&丧)J{碭<=窃;碭>=n)籾;乻(丧.粲,乚[硝;丧.禹,丧.丞,丧.下)硙;}両 傄{仝 付::亩;仝 禩;}両 傄{
丅 J 个<128,24> 佀(U"Ⰻ񠌖𵵙򔹩𞇎򊧾񝢸󵦳󓥡񺷺񱧠񕭻򪵂񂡴יִ􊣎𻯹󚚁򹄣񘃖𫁷􇥆􎷇򿈛󸍊񵪔𵖪񜯖򀇫򘧅􉻼󅣥򡷼򞝑󿃇򐚆󷔳򥜏󧙤𛞟峿򪵶򰆓󮝢󆮋򈉤񤼧򒟳򪚔􃁂񛸅򥢔𣎣񥳋񞋥򕮻򽵘􈚷򌩉񍲚􂘳򫴅񄯑񮦄򑙷򬘐𧥗󢙿𶒍򰕸􋽒򘇘򍜍𬓳򪙆􃫞򞼄𗑅𖳓򾗧򄿠󦬌񃿘󱅶𾯪􀫝𒚈򫆜𘿐󱎐򊱫򲔄󁬪򒎀󌺣󭪩儺𠌰𻅴򦢦𭪾񵨒񦀒𳟆񵺕񙜑򺏽𻡴𕑥󕱌򟨳󆒩񸶏󳬨󮙹󥜛򢭛򦒩򲦴𞴏䮉򛃖􂚊􃷄򓥠񟣤􅹾󳄰񺾇둶󍻘񵟏񷥬󌳈𕿪򏮓򕟐𰤵󤅸򚆋𑪃󬉥񎴥𬆸󺏬򫼈򂙉󵣾󣶊񐪛󤪴񆌅󊄅􌡻򒊅􃮬򚝉򉚺󣯴򧖤񝫮󎩑𣘣𪈏򼵈򽚸񞑆𹨦񑖎򰖼􆧣򞧔󽡍󪟗򚣢𙩐񽾗儢󐭅򠼖񫨣𝗇񴮕򘘀򄍱񈵒𽬴򽍒𙔂󝿀񀚏󫗷󦷶񟾡𸺊񔷧盕񄊬𣅙򂟖򕢋򀠮󏶴򘨋𿟳󨚰📜󠵄⳶󾃥򝂁󪺿􀼤򤫨񝤢󗖜񃱕򫚞򐋈񛌲񞓍㻏񲔶񱘖񋟞񍥀󗙈񍷡𠧚󒷖򫏇㶵𘏙򕼱񃍹𦢓򤇂谁𱣊򛍳񯦰񵶾󔫿񤌥򋍠𨲖岴򷠵򑃻򺪙򆴈񭽟󮃢虉𞽭𫔵𝌇򟌩󽾫򡬶򆾘󦩉󶣬󤍸񁥡󬶃񵦫𰤜񕝱񊎳󡶯󶌢񪮔󂵵𤔉򋧜􌾻򀥍񓉐񃑖򋩡󒯄򝯤񦺠񴑾򞩰񳵬򠰁󑁼񉅻𨸶񧿹񠴂󟱳󣊹񨐘𘬌򎮯󂣫񍆌󆆫󌲫򅠉񳸓񗰤􍶑󒸐򻋮򺁨񔇢򒫭򴁯򎑑򫨌񹜣𥶯򧑨򊅫軦򪦅񶱪󥈏򛡏򕑄񎪜񥏂󂌘󗏒𵈾񋓮󜊍򀓎𪡿񞻅񇲊򡇝򗽢򷖈󱽑򝸄򊍹𯛬񖛫鴌򋿧񐐮愱򗖫򫄠叫񹽋𤛲񜑪󔗣񊙪샻𱇊𢸾󦅀򰑥񱫗􂫓򆒴𱄍󢛨󠋿󓊻񘛏񴵙򌗜򖥼󙢻򱣄𡎋𓹴򧵵񽪮񟽅򌆙񫣫򧯷󍹖𭢶򐍀𑧷񌲰񂐁󨫯󂨴񺉓󔈪񫄁񶈏򠐂𒍸򱶳񢻚𪨅򃈞𧀤򪜌򇊐񂣱𿂦𗅷򚦐󷶋󋧙򢢞𿰝𩾱𜜚􃟀򼜎󈆹𤶣򿳸󵭸㦽򿚬񎙉𢇈󗛣󳆻񟂾򪷨𿐥򈉎𶘆󴿂󧃺򩐉𶲆𑪉󝅑򊪘󣍰💴𐈬𼌛򊏌񊝺񐤑􋅸򖝪残󘓐򍫪􏸟󑅻򧷫򛯊󼧩􀮳𤵄򄫋󗪥𱻄򔯧󯴮򔧶􂅞𴑠󨂵󩏰򽇻󉄝񻛇򻿭􄓥𻜒񕪙寶𳂒𕭙򵈻􄽝󪥂񣦥𡊳񠄵񁔺񈇽񙥪񲃍􏖠𔬉򴑺󍤩򉁮򿼋񙊄􅂲򖟹𫾤􃭿𧀹򪿳򪭅󶡪򞝧񧌐𻾹򪤡󴹳񣆑𼑔򭣥疏􃣻𿛎󊙍񄨐󮆤񣀰񘹒􂐽񓞯𠔶𫙀񑫺󐚑񾚻󐱜񶀚𤼇幩򀂌󆘮񗖑󞼞񇬒񚶐򟘈򞘄󎓿🯬񖮐󊑢񳅚򥟂񵄚񀎹𝁱񲀩󭹚򤟩񱺴򌷴򁓊󯙒򏣆󈂋𺷘󅳗񈪫𑡆򍺫򋌤󽾤󿒅򤝥𨋡񆀉񐌔򾡶󚗑񦓐򲝱𻻸󳆷󍃔񜙓񨈺𺒵󣌻󅤕󢇩򯤉󾴥򌉐񚇥𕧥򡏐󻅧򊪞󤖊𚑮镀𱢞󭧥􉉈􅋙䛎񻓒𘑦󎨬󿝩󗮘􋀭񩕄ꖃ󃱨򭃝ꀉ򚑧𼐀򅸱񦥥󉧗𺞃񎫹󓵣𫾱򊠘󀲾􏎰򮭂񴀲򓉞𜔇񹑳󟺲󐟻񱺛􅤟򈙣漯񝡥򂟋􋁉򐩧񑘍𨗂󾪶󯀸𢨏󳐲򑒔񼒩񬍧挼򭧺󩍝򩦺󉀽򡹷񁯎򵥬祣𼛏󄪻򜊼󁟶󔨔𧰱򹴡𾊈𪸘󱸨󝋤󡽚󅍃쮐󣎺󿺱􊧻󎧣񢱃򖢎򊶴򘙍􋎄􁢗񓈵󫼳󉢇񾐷򂉵񤧨񛠯񮎇񃼝𢲌􆆊󢗮Ꜻ􇹝񶿳𴍔󆞘𐮉𗆜느񗆇񂯈󓼲񦨢𴳑򩰢󼚱𒰞򿽻󓢯򟲖򃔥򟒤𾏬󰵸󇢱񺴶򮽈󸑄𸗮🚫򺸕󶑒񄦶𴬡𥱛񾋖򶨠󖷥𠰺󬸋𩯠󻃴򍍆𰶱򴰕궓𗷠񌿚񑴕󇠸􎲿􄿢񃮠􁬋򬴨𽟚𾄀𴽷𸈭𢈦󙟁𢍹𐟣𙅿򌯎򭬄𯰠򦑕󤩜򾳚򖩣𴽍𡿟􅥴󺟧򧴠񾛳񅧄뛷󳟬󞰠򠩚򙉡񗓢󭐶񘡌𻖼񽌨񍵇򱀢𣁵󬆆𙕃򗭄󚸾񥞹񟖚󇚰򂑳󀭏򏛧򲙦𴩵󡟇򕆽󎐘󄰫󐔷󈐝󪓜񐌪򄊜󱖠𰭨򈖳𧮻򊥘󓩀񠙷򢬇񗆙񍂹󙠌񝃬󈡠􆿊򍭄𫵛絖񭁆򗘤󋃵󛤗𛀁󣽨򅸱󢄟󹸁󷗄󽰏𞮅󳩽𱸽򳋁󍠨򁹡􆿏򅜚򛩲񈭎󊌮󹀱򮢆򗓍򱐍ꨄ𦜾񒆑􃨅򹤒𺭀𺝍򾅹㭫󲍠񱭛𭮮񽠲󤿼󄂏񴄸񽹻򰏧񬆒񑋮򐊒𚎷򱉜𽷌🠨􌈫􇊥򝰶󯁑򤁡󅿞򀂚񗦸񗇨󼫸󥈧򵷖𢂤𡫚񵗋􍠌񙪽񝔼𻠳򃰡򩕚򵇕񩺌񞹨𛘜򛭻񪟫󴬚󏙡힂󢫜󦈍𣥊򥎪󩚡󷦐񝟙񠾇𩱜􁲳󹎧𾱶񣼷򒙺򚣎󳂶󫩚򒈭䫝􃒲򽲩𻋀񊎟򈪐򏦶񶓔񷓳󬻖񷅻򕑢󳩴񲣹󓤌񡂧𐀯󴻞􅙷󧾻񝮡򻅶򱸯򐚰𕱸𐚞𱟛󣊭󘌆񇎲𥏞򲴊󷤦񪄝񲪆􍽸񏥆򛷓򷏲󟡞򎢱𳺢򱳛򥕖򮰟򷚓");
丅 J 个<24,16> 佁(U"Ⰰ񣋼򙛌􅇝񭨠􁯡򕞘򁊵󢁣𑋇󑉵󇲁񀸮񂈰񖭥񣪇󵆶󅻨󒵿񖝝󎶛鳵򜫍𚨂򆤊󳟦񨆒󒟰񐮼򈰹񂷪񙙁񠓓򘇙Ⰵ򻐋𪻑񲔣􃟂󸸋󨤹󎍣񞼾򊨍􊸥򀺉򡉰񇆭𛐗𭮮򭬾񜵞󖐡𲠟𘦙𛕌󺶒𘑝񡬪󧯗픭􊍃񵱠򜛬򧮰󓓸񀷛󿚄񧝍􀶔򪩮󂒉󡮇𗌏𪜎󄣜򜚗𿦰򤴠񢾳򠏇𢷹󮤗򂏫𱪈弜󘚹񂾇󈤹񾢴󘥜򦑎宭󤜈鵲񔻎񙘚𚊼󰥶󬋞𰑧󒤕󅯚񃞺򀞖󚼜𨌸󤂇󵶹􎝩񇸪񑮜𰇅񉧦𬄳􆭣󜥍񦞣񔅧򧛚򟸽󜟼򀣾򩼭𢶐󟪼򽴑󮧞􃱟񣾘󕦣򠵗󃪂񙏵󷀔󞨧𐈠򶽅󫳶񤎵򱩹󗋹𲹜󮜾񔅖󱻧򊢸򷮷񌐆򵧟󾬏緜󑔨󝗵񋠁𺍑󋩌󐳝󴻞񭑟􂜗𹛭񳍔𭁅𞽉񰳀񑼦𴆉񓜲񹞁𔊭􄫴󴛔🩭򺂁񎊀􁗞񸛮𤦸𺑽󜰓򊁮𥮞󿬋򜼎𤇂򇎷듉񸮎쌡󇑁񙝈񗻣𗚈翖򙝻");
丅 J 个<16,8> 佂(U"Ⰰ򏧭􇧍淰󐍄󒽅򥗇򁖺񹏢񞞷򧘰񖫈򓺻􆇍󲓚񎀦𵲃򊚣񢡉򕛫󞇐򟮬񎣨񭳿񜈚򴛃񖉁𦄳𝗀􅗸򪲭󣸛񙣋񑢤𭡬􆃰񠅸􆦺󩴀򹃞񛣀󨃼񷆩𘻆򺲇򷏌򥟏򺺑􏏁󩈪񥂝񛁃𲂫󟘔򎷫񱵽򩇧󉱱󉺨𾝸򨭵򠐯񕋼򹐟󰪿󌤉񝃱󐠑񰺋񛛮󩒗𓂅򮘱");
硨 倇(糂*z){砶 紒;糊,穣;粏,z)続 丩(硼*z,E 価 逑 秤 遊)+.37f*秤 邦)-.58f*秤[笈+笛*z 逆;磛 傄{硨 刻(砅,了&m,从&丧,穇 逨 不=篜,二=.02f;E 価=2;路(禶<逗 禶>窪;糤-硭<8 遺-硭>64)L;綦!=窪;仿 l;l.剌(s,m,丧,f)結)L;K 丼=0,乡=不;穬=0;籇<窔 遉{碧=l.礲];砶 z 遁;窀&&((l.禦[52]>.5&&x[52]<竌||(l.禦[53]<.5&&x[53]>竌||(l.禦[68]>.5&&x[68]<竌||(l.禦[69]<.5&&x[69]>竌))丐;倇(x,z);箿=丩(z,価)硏!i){丼=q;丐;}K 仪=q-丼-二*I(l.乚 适-l.乚[礯/筸;路(仪>乡){七=i;乡=仪;碼(七)l.侖(七,s,丧);磛 侇{丑 仡{窊[礗;祕 井{E 中,D,仐,b 逌,祦 逽;穮 逈[3];仡 丝;祕 其{E 伤=-99,中=0;禆[秿,乀[秿;F 亂[秿;丘 傑(粘){N 佫=伤+1!=硭||侍(遑 中=佫?0:中+1;伤=硭;締{碨=硈[i+2 逾 瀞=砩*祶-v 适;v 适=砩;路(佫){乀[祏{};亂 适=0;}丱 祂(瀞)<2401){穼=穼*.68+瀞*箣;窶=丢(粹)}*2.-砨-砩*3.);亂[祏.74*亂 适+筧*(丛.x*瀞.x+丛.y*瀞 逥/砏 逮}井 倢(粘,J 丹&乖)J{井 s{中,笓,簙,{f.砒,f.砐,f.砠,f.砕}};緢){碨=f.砑;E*r=籌;篫=E(籼);r 逋=E(籤);篬=E(粣);r 逐=E(籵);r 逌=禍;窀<2){s.砜 逆=穼.x;s.砜 逋=穼.y;s.砜 逈=亂 适;筋.礲*2]=乖.砜 還;筋.礲*2 遲=乖.絤;礆 s;}磐 稹 凾(禱){稹 z;z.中=磀;礖=逭 砄[0]磋(砄[碌};z.u=逭 砄[2]磋(砄[禰};緤){祝=籲];z.砘={逭 砥)維(砟)},祦}礰 z;}秱 丞(箾){丹 t{};締{t.砜 還=磇];t.絤=磇+1]礰 t;}礴 仩(箾,J 仡&n 逑 糎(祐,秞,位(祐))逍;}丑 伐{稹 z;乕::乙 丆;侥 伐(禱):z(凾 逿),丆(z){}磐 N 俕(禱,J 乕::乙&t 逑 祯 遺<2;}秎 傟=3;}両 侇{仝 P=乕::Q;祖 碎(P a,P 祥 碩*砒+碈*砐;}祖 侗(P a,P 祥 碩*砐-碈*砒 遶 僮{K*f;糁;丘 佌()(稨){f[碝=K(丙(x,碕;}丘 之(P p,秂){(秺)(砚/d);(秺)(砧/d)硙;祖 凛(P p,P b,F y){P u=P{0,y}-b,d=p-b;L(d-u*与(碎(u,d)/丈(1.,u.禉),籜)硊 邉 P 乚(箾,砉 逑{F(磇]磋(磇+碌}窲 傅{禱;J 稹&z;J 乕::乙&t;E c,k;P q,g;傅(J 井&焏,J 伐&o):s(焏),z(o.z),t(稭),c(窾),k(筍[c]),q(祒[硧,g((P{0,硤}移.丶(砺){}F 礫(P p,硃,P a,P b)J{秂=禭,e=禭;緤){P u=z.砘.祙;碭<2)u=u+(j?b:a)*(碱 逤-碱[穘,h-傟)]禕 不=(p-u)硊-砏*碱[j<2?穘,h-傟):h]+丈(z.砘 逷-h,0)*禢;
碭<2)d=T(d,不 遽 e=T(e,不)礰(e-d 郇;}丘 乘(碧)J{乕::俸(礠,x);僮 w{x,稿}糅/90.)糅/440.)逜 簟)糅<=72)糅<=36)糅<=筲)逜 磀 逍)逜 k/禖)礞(砌-k-砪/筷)/窇)礞(砌-k-8)/36.);締{w(s.砜 逆/砎;w(s.砜 逋/砎;w(s.砜[祚;}碜&p:砞){P v=砩,丛=(q-砨)粭;窌=碎(v,丛)逜 v.硐/330.)筹/筰)逜 侗(v,丛)/筰)礞(q-p.瀝(4))硊/穥;}糾:{4,8,12 遌})籇<8 遉{P p=q+P{(i/2-2)*稽,(i%2?那-砺*(h*70.+稵)};砚=与(砚,乴,亹);砧=与(砧,祸;w(礫(p,h,{},{})運 穸!=秀)籾;}丘 严(箾,碧)J{僮 w{x};P a=乚(m,0),b=乚(m,1);w.之(a,祋;w.之(b,祋;締{碨=籰;P u=i?b:a,v=砩+u,r=(q-砨)粭;Z 丰=v*.90;w.之(丰,祊)逜 碎(v,r)/祊)逜 侗(v,r)/祊)逜 碎(u,r)/祋;w(侗(u,r)/祋;w(碎(u,g)/祋;w(碎(u,砩)/亨)礞(v.硐-砩.硐)/砎;w(v.硐/乴);P 供=砨+v;籈<10&&丰.硐>1 這{丰=丰-丰.紷;供=供+丰;丰=丰*.9;}w.之(供-q,礦)礞(供-q)硊/示)礞(供-P{祊,硤})硊/箵)逜 碎(u,(砞[筳].瀝(2)-p.笂(砺)/砎 逜(u-乚(筋,i))硊/筸)籯 h:{1,4,8}禬 炋=碱 逤-碱[穘,h-傟)];筆=砞 逆.祙+a*炋,y=砞 逋.祙+b*炋;Z r=糬.祙,v=砞[筳].祙,S=祒[T(h,礱)];碜 p:{磲}){w((祑)硊/示)礞((p-S)硊-丵)/礹)礞((p-r)硊-亏)/礹)礞((p-v)硊-亏)/碯 逜(砚-砪)竄)逜 上(粪)/竗);}w(((x-y)硊-亏 郇);稉 乌:{3150.,三,4850.})w((T(凛(x,q,乌),凛(y,q,乌))-470.)/礤);}P 伿=(砞[磓-砞[0]硩.丶(砺,瀞=砞 逆.v+a-砞 逋.v-b;w(碎(瀞,伿)/碷;w(侗(瀞,伿)/碷;w(碎(a,b)/硋)礞(a+b)硊/筸);糾:{4,8})M(P p:{q,q+g*礹,砞[筳].祙,祒[T(h,礱)]})w(礫(p,h,a,b)-礫(p,h,{},{})硔(穸!=96)籾;}丘 倄(箾,E 亁,碧)J{筘 乔;僮 w{x};祗 礸 俵(碸;礸 f=俵;f.bx=粮;f.by=紽];f.bvx=砄 逈;f.bvy=砄 逐;緢){稪=籌;f.px 适=禇;f.py 适=a 逋;f.穑 适=竮;f.穒 适=a 逐;f.cd 适=a 逌;}Z 丄=砫(砊)篯{稆.px[硝,稆.py[硝};硻 丰=砫(砊)篯{稆.穑[硝,稆.穒[硝};硻 S=砫()篯{稆.bx),稆.by)};硻 ok=砫(糫!f.cd 逄&&(种-窏).禉<=穤;碫 串=禼 争=0,亂=窅 稠=O,乄=O,亟=O 遡 10;磆)礐!串){Action 仓[礗;P b=窏,焐={稆.bvx),稆.bvy)};P 伆 逈;籈<絎{P u=乚(m,j);磒>傟){P 久=b+焐*2.-种-笪*2.;u=久 遦}仓[秜{E(u.碐(u.碻;伆 逄=笪+u;}籕{P 久=j==c?(b+焐*笺:P{丈(乍,砒-硋),砐>硤?2250.:5750.};P u=(久-种-笪*繀[磺[礯,F(s.a[磺[碌};仓[秜{糶)}硏!稠&&ok(j)&&亁){P to=篹{-5.,砐>三?箴:4800.}:窧?种+笪*4.+P{-礤,砐>三?-磴:磴}:丄(5-j)+丰(5-j)*4.;P v=(to-b).第:窧?綉,筸,丵):綉,祽,筷));仓 逄.kx=-E(砵);仓 逄.ky=E(砱);稠=且;}}Z res=f.乣(仓)送 res 過)串=res 逍?1:-禾(!串){乄|=(ok(0)||ok(窩&&!ok(2)&&!ok(3);亟|=ok(2)||ok(3)遠 絎{Z 瀞=笪-伆 逄*.9;F 主=碎(瀞,(窏-种)粭)送 上(主)>上(争))争=主;亂=丈(亂,(礤-(种-丄(c))硊)/磄)硙}磒 逞||h==4||h==7||h==碲{P b=窏;w(串)逜 乄)逜 亟)逜 稠)逜 砒/亮)礞(砐-三)/3300.)逜 f.bvx/乍)逜 f.bvy/乍)遠 絎{w(((种-b)硊-丵)/箭)礞(种.x-砒)/竗)礞((种-丄(筳))硊-亏 郇);}w(争/筬)逜 亂);碼(穸!=64)速 磏(砿}穃 侇{篘 仃,E 伃>硨 伍(J 个<仃,伃>&m,糂*y){m.仁 砻(磲);付::亩(y,伃 递
丅 J 个<256,64> 前(U"䭚񖤣񎿐񈦰󸣭󀥜򒉩󪻢𯹒񲱏󭵫뙔󰪠󆛣𶝞󦐛𓥥𥣤򙪜񫠊𫞊𥈨󜨷뎐󱇪𿓯񢛑󥩅򞀎􅱴𑐘🊓󪦆󦥛󀟿󥤜󸟶錩򢌎󧾶򖨺뱭򢼻񓴯娟򩔒󑱏탱𮊭񼫃󦛒񂰟󦼰򇌅碦񏇅뽿󛾄􃢂񅹙򶷻󃵁㋕󦶥𦶂󹉅𬠮򧻟򗵹桬񦚛𚥀𡽥񜁠򆋘񄠎󷊊𲔱򊑲򯎎񩵞󿜛󼗝𚞑𝜒𘴖􇈫󥎿궎񩞇񓰬󆅇󝮧񧻓󆲯𬚼򂎷󬞨𹹉򛱳񊲬򧋹􇦢򜱸𱒅󸙠񬄞򆻢𴆽󛠡𲚳𶎬񣲿򲣕񋫽𮱨󷥭󝌉񬈅𣒘򛏔񇐘񥵐򬣯񮨻񡖘󱚱򃁤𠦹񦜑񳗅𻨭󢢄𬠢𴢸󣱯򀊦𥾇𠍈򡭼󨹗𠷆񞔤𺌻𥟕􆐬񄰾𻦼񐇄󽻯𖙨⸶񤫾򽷭򋲼򰄀𫳱񋂅󺾄򪈳󉲛򓞍􄚈񳳛󖾡􀹧򇃸􏨑򉈔𡋠𮵨󚘍󕔩󽛷񩥴𹚎𾐽򒖖񼬡򗶵󃩫񙢈򅂣񈼿󞜽򸄲򚵊󌀑򯇠󋪄󏍐󖸍󻢡򡌆򊵣𾝧񮭤򽷿񠗫󩙽񪶞𢙞󯏲𗗣񑟂򐮘𬼶򾯭𣡃𔧟琤񍇖󖷲򋱬򳚾󱩵򖵥􉈖򺵒󸒜󎄃𦖳񼐴򫅥󐯌񔆪󡛁󇬌򷁩򞖄񲹰󧠕𪘢򳖞𵾁􉰊񖢲󿫆𓨄𭛎󤊊󛦹􋷻􄗀򋬒񮋆򅍏񩺒򣖺򪠆쯌򟧃䍭򌛫󀫰󘯳񇻚女񸊘񓚧񠃒򱒛򜩓𢜃񖢦񓭓򀼦򆒠𐂲𸲜󃑸󗡙󉂋𙓇󂟆󎅣񍮀𶻫򮖪󌑹𩖈󿟪򊮊􃐛󐕷򘎺𧦼򆿾󀨣󕎐󐋩󦜃󉕌𮪤􄏫󤮷󯫊𗧮𓫪򐣱󭮆𵖯񯯶𧛦򺵤񪅏󋐦򧤺򸈃󕀳𾮀񝺮񄋱񟚫󾦑󧓿򫭿𭛋󻸘񫔦񔒗򣸭🯾󐜧񺋋񬠯󁏢􅹦󷒨򆰞󄺄𢓩󊦪𿋬񽎌魦򾍩񋰓򧙓󃺇橚񤬦棳򶱖򂶯𑘇󿽬񵷳𬫙󌿻󙷿񝷺񲟶񸺂𮰂򚐔򿃈𪗂󏚼񕪛򬼋񈥙𝧻󱁭󦖌󬜕򓞱򻢩𑤮񰏹򩥚􏝍󕗙󙛴𗋄񰳟𣍏񦋛𧍪񻤽񧜈򳁔򧾝񮜉񧷞􎹟𨟗򻘣񷠻𩆊򂿛񆦡󈤁񳄪񍚓񊈗񲨺񸫂󩘶󚱤𵉪󺬏󒮷𡱳𑽎𴮲򝩯󆨄򢂃𪅆񳵑򡦣󕵃𙨂򋩸󅜤𞸒󠃦𵢮򶪩􎕏󠼢򵏤򘋰󤱇󡳶𤋳򝿗򩶫󠭄򍕞򨱆󾼑򙸣󯡳񮳝𽼝𱪑􆈦󉸕󬟕񍘸򉵃󽿗񕉉򒚢򦼮󲋌󨌰󽚌􌗳򀢐򔫗𠟭񆶤󁍉𓵽􇋡􇃒󏐘񍮐􀷶򄷝񐼛򥔓𒍛񆥺񘔈􁩃򮡿􁈓򖗞𚈹𭴈𙊕󻅏𵙶򟡀𰉛𐂠𲀒􅒴󠾏򐺲񈑻񸆽򲄫񀳀󹬞󻣺񱏴󨶦򯗟𻔠䏵𬸵𙃧񆈝𻻱􄼽󠙆󏩨󛉊𒭣𛀱񛢰񥠧𾅦󯊭󰻜󰝍񠑉񳉜油񔦩򓾱𑓈𬰓󥶨𶋈󎫩񐓀򄃟𗖞򨅠򰅈񯾯󮋄󯇛󕭩똩򇂣󳁮򀡀򌸭𬧲𙱳𛼸򤩍𕶐𨐲𸠶𦶽񫇽򠏮󦜛񚱄񠅭򿋎򹼲󲸼󔽢򴸅𘺼󯅠񅪃𷋝󸆚񋇡񲜯񙽻𞥨𡉭񖐩򗣌𐩯񐿹􊟤󙡘򨷠񁆀򄳹𑣝󊪬򤞕󷅍񞍚񡌶𔛼󉃇򗡔󷬰𖵝򶞺𫀵򧑴󌇄󨒈󑎅񨩖󘇡󘖬􍏴򙵕񠛻𼎕򛽊𺐂򰋗󔀷𢾟󨬐鎙𸵞򃀾񌲹󭍪󽶂󊃾󫦖򻏎򆴕򿶯򱸋𻣷񫝨񲬾򍺌𷵼򷕴񇍖򭣔񠈌򄄀򥷄򚃎򠀫𘹦𞞊򮓀򙋰𤿘𡏃󄒞񕆳񴲕򺌧񊸃򫫷򜲀򉺃񼚘𒊿𢙺𵳇󔄿󕟣򡍧󊅉񮅩𱔈쀂􂊲񩁭𩸫򄹣򼯄򥞣񘳦򚵑񖀟ꅽ󘻾񃍦񕝵󄣩򴕩򆂂㪐񒙂򒄟ﭔ󕄯󙩱񖞘󩇆𙜪򟍋𖈵􌎒򂦴󴶭򽝅󠧇󾪽񋶓쪎򕔌񉨉󍮇𪸨񭵾򊞣󷪤򘬢曭񐫡舠󅪰񫟕𻢫񵁎󨗧񎯝󔁱񓡌𽇷񅜟򗿛􇣴󜟞񞲄󿭏񿞋򶖅𪍌򕶯򁮞񙡫򴿉򑃢󋸭􇾼򺴨􄅐򿁋򒜲󣰲򛙣𖬼𚝿󴵥򎀪򧎃珙򁤤𩓳񩍾󌼏򚡾槺񧆼𧌮򩷓牌򺘉𤀼󕲀󣃏󍩼󬛬񲅱䃂󤦺󽵴񌌍󄷪𠁋񯜈򺛞򏛾򒸙򸓐򋇾񊨖񿀙񬸬򠗞𵍹򿩱𦊜򐛯򄇊󬴘􌥿𢸃󼑩򻑃󴢦񫭡򺵇􈺒񀠀𧩡𯊔𙌔㸙󇐧󡞉򛨭򢘌񗍗򕕞󀆥󣶬򛜽𠰪񁍶󖱬󹢵𯮾񑦭󋯘񛺔񎄮𖄗񗣺󗏤觛򮤚옰󺖌񩁽򱚬򿩥񐩣򨘻񩂰󃺝񞕠񜬓𫣛𛐋𐢤𹧰𔆅򕸄򐞫񬭏𩃱􀔒󂾤𹹬󼑗򠈘𣯩𷔏񟋳𳬢𐳡𷏕􏣸񑲶𰘦󹦱𚚗궴򬵔򚎙󠂫􇣹𱹡񲴛򸌇񺧥񃥽𭸵񛛲񪭡󩛂򾹅󔲩󻘤򯚷񥰢񎉟𵯗󬲱򠪈񀑾񒏦򖶪𷭉󕶟󈠍𭕤񍊉򣷔򅊜𩬯򓀀󸍞򘚊񫱏󆱕򈀫򻍩𷹓󸈽򝔏䔒𩆂󹓷򗤱𥡈󣢽𫰵󬺐򜃫񾶋񐷻򰦁񇄲𣵚񒝡򔸢񃿢򀵜򡤑󑯌򼏫𾶂򚡛񪄯𹘫𓼓􄭈󡛰殬󜲌􈃔񭂡񞾜򺅭󟁸񎌞󁢙𻢍񟑺񙶦􅯿󩲉끑𩨠񾖇󬗣񬃦𳡀󴱀񲤙𥯎𳛑񷖃򵜙𓒢񽡈򞚪󞷺񀥰􅙃򥫃󊂆󜐿𳛭񍹑񳕁󔜋񜃸񔫤񘷆󱛽󻤵񯋈𮕛򲧈𾽛󳄚񨵖󶮣񄺣򏥹򓗓􊈞󙃖󗗆󰶜񪢺񸓕󇟢󻒿𮵪򦮛򇈏𽡍󃧓󟤵񸟡񿇟鄱񯌵󣅛󎑓𘫋񃧃򢇨󵣂􊸤󜫖󘫚󻻶񳐎󷣿󘵸񝒁􍻞񫁨񑧈𲞰󹸴𿫄򳍈񤯪򵶬񥢨𛓤򼤎񝒕򴱢󳠭󒲃􉚽񣘘􄈛򧵙􋮌𼗠󼥊򵉯簼񸔹򅹭򓩏񏔃殟򟙡򖞗𰒻󐝊𝠿򸝒󭆤򃑃󮓐󢘗쟋񎎴򊚃𺅺󩘯񆤰󍃃򽿒􅈌𿨎󒸮񿞙򲑳򄴍􎚲󆊲􅯷񇢙򕆪󢐽󱝳􄮪񳻴쟚񫵹󜩕󲩮񽓸񅧽󖆐񲸬򲿬򹈙򈆬󳠲󁰩ﰐ򻑕󣔬𷛄􊚊򤃓򿘚𚑂񐓼򍠥򲖒󀔰󁑇󫭖󯏍򓮮񜆿񞃛񴓭󿄰񭜮񈆈򣢞񘨌􏗭򮏬􌠭􎶍񻹸򕩸񘐄󗟭򓹅򰫒򤧊󙶺񡽶󣿀󥷋򲀛􊥽򅣢񹷋񼮄󣊤󍛌󅀞󔠑󬜻󤞖򒂂󥖊񊖿򾌁󞃩埛󝋊򇽓􅺴񔀎􊽬󀘏󱧤𻁕򠍚񻒷󐄥񋳺󐗂񅣤񙡊𸦌򅎌򛢈􍩬𛁉󄇳򂗈󓝕󛜗𥤅󜱵򰑻򬂄𪽿甶򆋙񀠂􉲪齻𱳦򣙚񪰩񵖅󸔦񞇉򓭏𓑡󆻹񳓆򏏣󂠇񠢗򷄜󳎶󵦬򟦵𷨸򺆴𕮱󶙛򢧼񇵲򍟄񛑸񶽶򐽡񅍙󼈲焿􌱻󲊹񻪿𨰠򹥋󀃥񔐃􉧙񞉂㽻𯑻𑄼񒠀񙖃񚺮򉿬񝼎򅗠𺀎񗾐򞂇񹽝󟾑𶕺눟𕗍󜦽𷮍𭛱񦉭򦊕򤀾󃎘졯󟵛򛒊􁃺𱢕򃬭も񺲆񏛸򃅒񓰯򝔲򈨣򄤖􉺫򝱉󻱣񡙎񉷓򹗉򄚓󒱙𨧧񼯿󕔝󪖧󀱹񬾔񵦆󭹈񟞮󬦝󁺟񲸑𴙦󶑬򻣷񦫏񧰂񈻔񻄽񴧘𵎳𫲠𞉯񎝩𵥪򱋑󈜏򜢔񈓀󞞞񜂏񻞹񿺝򪞿𱢬󷒒𯅽𯃕񛼮󯷅񼊳󷄦󋳯􈡣򫐚􏝶򩥜󂣓𴈖𗶣򿠂񰷙𕏖񤍓󜎴󗽸􃑑򉸊𡴨󂶈ꀹ벟򍡐򒜷򝩦􊼋񩘼𒉅񶬰𜍆𺗶ꋏ񷆪󘚭􂝣􍆖򐠅𭒅𻅍󍐗񆢜񞦓󹣯򺲗򏓂𭡡񸘞𑀰쑩񝃏򎌯𽽮񦉪𫍘򀹎񓢧􏰏򴤍󼖶񤞁󾗸񶱽򤕧𫧚󢟿垈򥺤𜄚󩐚򳬆򗾌񗢈󒿢񛇷𚦰񑟑𰸬񂗥𫎋𐿼񥂧򟪇񣣄񽔿𫭕􄨫뇈󥔏򨍡񷒣񜵉򛀡򤜍򞑛󛚑󒬴󭤪󭰶򆐨򼃨􅷡򀵖󬺪趔񵎤򊟕򸉍􏮡񱭗򠃰󱏓񵌐񌻞񼍻򃯶򔢺󑍇򈚿񜂰񃶼񇊮򲼛뤮𼹁񅕁򧠆񾠽􂫁󔇎𯆤󠾬򿔱򃍚򻂀󶽠𙦾󂶯󴨚򀍀򡱩𺋸򾖮嘮𓿸󎷣𗘎󅢌𙓝򑖷镸𮔿􆽷򁙛򍆆􃗭𪩳񲬓𘧍񾯦󳁢􏠘􊝮򎔼򟭒򆎒򰈪򱎽󡾍񤱘񁊲󁁽䛉􈱂󦻊󚨍򄥰녋򡎶𼧩𕝄򚺳𮸾򸝆򥀸򤖑𳪏𼆍򒭂􃏋򯘻񏑆񔤇󈜙򼳟쭨񘀒𚱰񣃹𬣿󻑏󎈠󯔍񂹒𔎅񩃲󾰹񍫠򋮯򝇗񜰆󀼛􋋂𥸯񯻓󊏐󈹎񒀋쬐򒺏񐚂궗𹢆󮎠񋎶񹜩񮴐鱘򋀈𕜤󏰍򗰦􉅩𠳥𴹔򦺸򴆡󷈨🢮򦂱𫓌򴸻񦥱􍎇𠟮쎈񲗯򨩠𙠴𕆁󬗪򬓰񵢖򐩭񶑼򍍭񛆼幕𙅯󀖎򇄧񸐙󿰣𖎫𞡰񿆀􊸧񟤨񢂮󷨜梕𧴠򢴕򥿘񇏀򄷡𶚠𖄬󝡃堜𬮲򰖖󁅗唥󌸛򜦝󟈳􌵸󛰞󎲥𔯕񥴃𷔥𕽹󝄜󢳚񞁜򞳶򸷺򅬼񞿮򙩃򰡇񦠤𾣭񠈸򺏲𼗖򭎷󵈟񶠣񡛰񔋍񏭍󄋜󼺳򟧈󖾶񧆢򵱆򭗘𝊲񎄤򫜐򓀗󁧽񝜋󪛧󈩰𙳣󳴶򡻖𣛊񪋩󰕁񸄪񸭣񧤼󓱵𴤼󎡡𤠧󤌤󞉛𗘻򿬶񛱊򅩒򳓆󌯼򇳖񧞳򝥔򍦓􈰵󰪷򱨿񽃾򄏠󈽫󬪹𪮥񚱋岗񖵯𭋓슐𧺭򷎂󼥞󻤁󸜰𱄷񻃦𑜽򧧎􆿺󁟜򩼄𖴹􍁫򡫶󹖣𣶟񆛫򢣈񔂪󪫬𛴟󀥪􃰚󦞴󹊷򕪝ꑻ񛇨𙩌銚򿖍񵢴󫅚𳧆򙬧򥟂𤫬󫦯򣅗󞹇𘲋味񿼇󧯅󚪅񴌵𚅷󯷚󽜖􃵍𞯤򶭼񁝤𱌂𜌽򔽭񉲋򙖱񻗕󲆛񒏣񎥔򷁇񇍓񟵴񶱟𫜻򴲛󇍇𖸞򄀤󪎾󋝐񐰹񰢏򸛎󺂐𾐿񆔊񡶤𒦡򿣝򴳈񬡣󮉽𜝗񻲅󣿺򩋚񕽨򙀧󜞵ꦎ򅦕񝞜𘌭𭢏򠾑𯭲񴉾񭬎򇡉񛄢󾊱󹈎𦯠񳲆󐴳򿻺󠮑𷞭򵏟󩌓񨂉󝧞𙹭󽣗񢱛󖮄􏺖󷘘󁕉򤖎򘖶𮔕񲂗恘񼑑󳇎𿛋󥗕񠊞𗘍􂞈󅵺𼒞𢺒񁢠񝻢􉻦𥞦򫊼񅾓𞪻򻇟񀇃򬮶􂧪򫸾󉭆󐸈𼢜򰡎򸞵𠓋󲻆𞮉񾲖򦂥󢅸辿󳯣𼍰󃲝􃤴󷑀񀏥󤚴񒤹𬅩񷕺񋣔򣟶񠐌􍅈񇐟𣖢𰩞󮘥󁖗򙭩򔲊򬪷򳊭򉞊𷭐󝷒􇟰𐞬󜰌𢧱󚙏󗥛𩯂񑙥򣓁􀙥锷򰍛󙀫󢘹󒊢𕂬񹽳񎞓𥛧􀝝񔽄𴞁ﰇ򩨯󒇊􀄁񣛻𞑜򡱇󳑞􋣍𹻸𗪒񸄰塧󡲧󗊖񎹪񝘭򬜢󪀊𬆘󟮢򌈰񑀘󪒴𐆒򌍎󢆵𫒭䦬􎜽􊕾𶉭󎮑񥳕񌒠㻇񝍹󬽈񰱕򞅾񆰹𑗒󝇯򫑨󶋻󢨾𾬶𷅧𓫱熟򊎶񾆎𑃬􄍿񜤌󺍮󠲹𧆽𿂣󅛵񤩱󃈟򐦺񄹭󊤢򣱶𱥖𜣌󅅯񟉭񺹩󀴻򊰉󄙋񌭼񇙷񄕊雜񒉰󡯅𗐎󘍪𷓐𝬌򇇽􃚸􁊄򞃏󘼺񊌂󉊤󐚒󶞩񆬭󉙤򰴽񯌆𢉹񋅤󽕰򂶝쾍𜤎􍇾󄸤󬵂񙺚򙻳񊀘󣤆𬁊󲙚󶈢򲯩󡁋🻑񐌉𐼭򱵐󃬐𮭧󋐇𣣂򫧪󰯹𐇐򙃉󇣹󇭌즈󹐼𶷎򼉃򺔃񡿊򽙣􀳔󛒍𽔜惫𓸊󭑌󿫵󉢌񉺣򖧩𥽳𥈓򄴕𗾾􈗥𛴲򲅌񜸃󵈋𕽉󕋄󰀖򈋽񗻰𘷅𜽿񓧞񏚝􈮘󝹄🰢񤞩󁚩񝦈󗔚󱷏񂟙󢸟󜍖񱅉𛅲󴟤􊅵򏥡󈷎𜕻󩲦񧥝󲮁󣯶򡜡񺀥򓇬񬺔񁟒𙻷򦱯򬤆󠉎󱲋󻯃򃜖퓩𠰯􍉑𕋋󦞔󁤂𲉔񩪽󕺲넣򰘺񝐗񨽛󛭒𴠧󉕥򝉫𙹜𰿸㮊򋴣񯦰揨򄄫󦔌򗉙񮦍󕎬򢂈򉎮𷛎󔶒󍆜믁𻡼񚕕򯴠򓺮񯚀沉𴵫򅉶𪤭񑇕𺭰򩫑򑩖腹񞦟𢂺񢊒𽾙𡁮𦠐𾍾򠻡󼔜𪕽􄫻𢟌󠜇򲜲𒮧𮇟񵀤񳵟򑿇􄯂񀯠򇚹񒤘􅶺󼩷񐁪󳹾𿣉󅪴𠠑񷘺󞲖쮅𨡅򳬴򾛨󬥦񍈛󫦯򄽽󧜵𤓽󻧞򺖂񀭯󟂋򁨌𢰪𰫛񠤶󪯄򑵷񶥓򤭪񶠼񵾁􊉓𞗁󍐫񻀯񾦽󞰳󎷊󧔐󟿯􀵥󛕋򘻱񉏄𽲥򘨺񨉴􀅣򋯬􃍰𵵯𜢟􅽞󢹲󏠩󟻼󾫷񱕺򠐅󳧯𻤋󈊥񒫴񀮔񫄋򱙍󁅗􊊫񀼨􇔠񈎭񜃷󼛧򧋔򸇣񟟱񩃘󤜢񄝎񏑆򐛮󜬟񚅅񶲊ꮽ󺲰󠽡󤋷𤛞󘴽򝂃󗞬啨𸦸򈐮󎩡񼞖􏕥󜖋󂪲򸤞󥝋񒳍󋞆򇿴󈎮򍮴򋔰𺤽񹢗𣍫𺯙򦜏𹸿򏟁򨊕󪷗񊴮󨂭򍇲議󇞒񐶃周󴆛􁌓󯡔񰗻𙭘򛵠󖆁򀫍򢍻𩛍񪬗򷡂𼲾󨅡󒬋򈎐󫬭𓎏򰺍񸙁񋫄󨡺𹖤󮕕񉾯򑈆򙩽󃈩𘘂𕆷򐣷􄹛󞱾劙筤󸡡򘂧򡵂󜷨󔠘󪳐󠪍𳍀񫍬񙂀󩐒񴈽񤿒򖼷𛈄򧖉竖󇌎񨵨𷥁񁑓򢣂񡽄􄽫񛎼􊠀񽮞🲼򧧫񫌞񭪙󸗧򦐴򩘌񫄷𔅁𭀽󩾑񋊓𩌧􎕹񰽺󣇉򙉆󕭥𗣼웭󌊥򉼀񽁎󠮋򕆔􍀊񯂺񻪌񁮸􌔋򺚖󢖷𺮮𦽥񨱊헅󠹱񓑗󫀚򯠶䄅񆭌򿓲𙽹銘𾞳𩔾򓭾󱾀򺈩򐪇񐷙𮮛􆊕󢉡􎄎򼡥󻠡򍺱谠󫀕쳦𝇝򙲮𧪚𩪺󜛂𽵙򴩕󳰃򖎜󺋼󆠱񌸧웖𙸶񅛚򕢟󧬪󕙗񃂺𢭿󅉲󟗯𐍣善󑂧𻇖񃸫㷞񾪊򟸾򑔫󯌜󁷜䇗󼚤薳򳵭򴮇򀣺𪣳􀪻󉽣񱐵򧀘򉴝𻺺󶝨󒆡񒿪󆋤񥭌𮄋򁟬񈰰󆋆󶹢񶮡𪅾𞑯򌧟򬿮򛲄𑎤󪂇򩮡񡍦򣦐򷢸􏑞񡞃𐷺𴡼򗑭􂪮𫯞󒒆󄡱𹉻󾨓𝙥𘾉󝨥𼫮󑅖񙯏󴮒󇚇򄨥𑹲񦺋񧄺𢎒󜟛񷦱􏽭򸪜򏠚򍐰򉇰򪈷񝹧𐺹󀮸񼕻𫈶󫿢󢅡𬁥򣂟񰟯𥛿𵩧󴍞󳳟𣶡䢯󣛕񑘋󺌋򂈩񤗺𥈀󑃻񑝖􂜲򩌭򃸌򆔣񢉯򟾰񨫢򡺱䠚􇨬󔯽񷈞𪦞񇥤񮴓󣞁𶨳󯭷𶷍񘅺􎈬𘧰󍷙򣣀𭍪𒱥񍕿𝁼񍵭񼔭󯀚𓐘󝓲񠋷򱓦򺚚툇񕖞򔏨󗈽淙􅮖􇣙󠆄򬦡񲝖􎩅񀇉󧧃񳕘򠈾𺥼񟯄򭂬򂃕󋂡򦭆𖴳𩟙𐗈򮟳衦󼉛򪫫𙠋󌿕󞛂򐂷󬮒񷷞񭽨򗯕􇤀񚋠򵆤񵡍𮩠𔦿񉀞񜠉񜩃򖏫𶲌𔬳𼽍񙕭񻙅𖨓𮙍𵇖񲝦󫽶􄦻񥔯𝞟󺗿󄢺􅗭𙘿𽹵򤱝񸳺󔛠𴸩򚋹􋜡򀬼𖭔󇨏󌄢򷈠򒚐񼮑󷢾򚝎񢩳𛍩􂔱򅣪񍳧򂆃􄳟𢴝򸋐𡷄񆟕𼕷𜹭􅕌𳅧𬶘𳷅􍻃󐒡󥐖񉙺򳦀񰅛𒳙񘣕򪰀񽚞󧔬󧂫𺅷򕰼􊧦󰕣񻆁򗞊񕄩𤄕󟧜󕻲󽘢򎾺󪯪𥑆𾡖󆱶򚰓򭥸񊸫𿗪󆖮񲷼򠕗󌝒𑷃󊹺󸁫󙋣񪢴󏇊񶗴蹇𺺴㎽󓲆亖󵆻򖛕򕵧􍥭񆓛񪘚򉩵񈲑򁺭𳄾򷾴񱇪󮨁𳖝񌥉񲱳򈜌񰎄󖤳򾹀𢗿􁠙񜙐񮡩𜿠񫽅馃򌖮򁫄𿣧𓷼򤢱󻔹򗾙󯚼񱯒񘰖򆖐𣰩򏿜򈼺񊢯򚐄򦆁񢽔񓭶󬎠􅨕𒖊񾹖󿚮񝼲񪶵󱞾𓆽񰋒𢒄򎃭񦭈񠐜񟫥𻘣򡹠􋷿򜒢򛙂򍬰񡃤񽰿񺪸𼇼󱘈󠾜󇼘􎲰욬􉦁򠎑񨆿𷆣򤃙򀁼󐈯񇡮񰒕𢨰񣀤􏺸󵌪󙬰񠵀䔂򛐘􆦨򶀷󺗿򶙍򒏋𣅡񛝃񵋮􍝢󤐢󓒘𘓠󗳄𩢺򙜉򇮞򸺃󟏁󭽬󈫰򐛽𛘞𿢻񂨖掶񩿈򟙡򽻐񁳀󅪛򖩦󊈙򉾪񛡝򾲩񅬖񝧴󂄐򵭵򷒈𗁲򩏩򭂥򷇏󤿷񚈦񀫫񘲛򒸭񰇏󭔐󝰴򪝟񼱙𕻫𿽓򱼭񶙵񣤰񦏬򥒁򑦇򰓛𐣱򌠾䀹𓅋񐎖󵮉󴄠񠱦򔘼񄩏򀵧򔱺󠫂𲈸𡸮󝢹򏂪򻑌򮦒񫽰𢫃񦶪򞅊󫚳󤴒񍼀⵨񂢵񵛈񪿚𞂿𥫢􆑼𺛻􏃝񾱸󣑺򘥋򆝫򟀛򜆒󣳢񃓙񒧱񲛊𗤭񼮘󟴐󏱧񢟒򏜘񓀭𿖏򭙅𐃙땥򥼰񨃔𖘁񁜩񩍂𿋈𾴂򴅗򺽘񵓂󩉗󼆓󙿺񄺾󬕛򂿂񴞺닱𲗅󮻳񧜉򳭄􂅩󵳳󺬡򳬬򶧂򠳶󖉂󄨃􊝑𿽉򞴩񫶛􌐓򀃝􉰩􈿜󨊨񼘒񂘍񺙹𷈵񯵂𴨰𨸞򃱣􁪦嚊򆛅򬏳󀺎𮹥򸱠񗍶鱡𳾥􉈺𦄦񲸊񡴗󥲟񧴔񨁾𺱮񸥁򎞘𠀸􆊡򶆿􁋄򗓠򲍕򪰳󬼄󂟶ꪮ񼮼󪸘񰂛򒴬󶍋򢺘򵌬󻓗򷔎񹦃󑶆󗟑嘠󳦽󳥟򿹈򙇂񷟵򻀆򣱶􊇚񤔷󱆭񚴼􏴕񁙯򳑹򂝉񁫀񶙠򳵦񏽶򓩇򂧜񞷧󧷩𮁃󐏜􏟜󥙈񥛂򱂮񳻣𜱦񖹦񧈰󈈟񿪱󿧓􅚨𱹣񍛞򝜍򷨒𠂬񦂱󴇃󾄪꒼僣񀹄񀻣򼆿񽦝񸏐񓐸򺜌񹮩󳿹񜄕󃥁𴒅𔋉򤜚󙫜𣽜򳸷󆀱򅪇𦾃򧖒􈗠㛷򑞞􈯁󔊊򗕓򋝁񙄑󋓠򎗩񚙥𡠒񌪻🫧񚀳癞𡍟륻񕤆􂻭򌸉𔺚󤃣𹋌򰠄򁷓򾴔񣻘𙰲󩤈򮖹񗠤񄮣򭐇󱘾򡂉𠆣󩽘𩾤􋱂󊍡𹀩񽀞𰁈򜅾򷦎󪻻􁁃󒖼񍜙󩬀𯄛𫎳򵱸󊡾𕃩򁰤񹑊򫘾𓦸򖢆򔩼񎾸򤮆尾𥇾󤮿󚁚񌉳񰸹𠠪􌘉񧑙㋤𒪿󦐨񎕲򛮠򈵲𭷉󴢂񑪓󙦖󻤟𸞴𱐎񂜐򤃷񺇛󺸇ꤴ󣆠𼑆𘿈򦇄򇪜򜗆򾻳𧁫򧏆򒂤󃾊񠘙䖅򑄱񬄩񙋽񢬽񱢜񙖁󠕴󓋕󴔘󽲟򂋅􍐽񧐭󶒻󻳹򰤩񈀠󱘏񍍺𖶈񃂀򈙩󬖨񱦓򩞫򵯥𣢵򩽊񒿑𹿸󑵍񎜎򂕢򅑵𣹛𦗉󍩯򫇝󪶧𔀐𬆙򨖶򋩘񬥞􎏉󓐢󳤏򰯞􊴗󢥣򲤘򙧘𮉡󰧚򈇚􃐌􂾴𕜪򃨫򬾜񒹯񿴼𴁶𧎬𺔃󯤯󧸊񲪃򛃒񈯨𯽈󟐷򓳸򲬿𺨁񖣓𞂯򻊼񸛃򭒼򞈮򰀪򷂼𥐼𸆼󸘏𒣋򦼂􉋢𿜑򯟯𚈚𱅖򎢃󑒐󶡑񶜹𛾀򸭻𝓣󌍚󦥐𺄨񞑨􃭺񋯣藭򗿊񓰷򶾻𗑱󋱻񱴫􏛵󾠑򬁯񧠚𘺤𪧜򮓎𒠋򷺈򴉐򰱠𥧩񯍓񟝉򼣪򇛥򠤠𝣟𴈗񙙱𯾄񙯰򃎱񼹢񴎑򓫵󧮌𩕀󆔠򢹠򯍮𲖤𡶴𿴷웥􃙓򌁢𱂴󾹚𳿸񭎃񜫲󀻁񅫜򧀝򅻖򕃾􀓘񽂔򓸕򶻂𞘝󓣣𕗎񾖈󢣈🩐񷴓䄻󻷉󂁛􎲬󰟳򓔲򍅖􆟭𽼐󛚘􄿵􅭇򘜚񲹅󹅌񘓊􅖘𨟲򄸡󳾳腨򳅡󺣬񏦔󐐮򟑸򜜢󽙷𨟉𴘙𺭀򸼬򣑮󼠽󋜱𿱆񶛂􋧻󡿢򕷆򗃨𜺅񒢀󬆱󣥟񼀏񑳒򋀟􍗋댗񸿯򄳓򖼋󯅽򹕵孅󩌯񏞮󭱙𮤾ꭡ񩒃򦦾񰙔񗊲񾬍񥞵񩴠񵎴񶭢󭢶񣹜򯟿񐒔񶬀𶐷󣠶񃭾󕾏򦈭󄅳򴭂𒴥𩔟𮣎𽴚󚙝󳏋󄥾򥯴󨙺󨵒󳪶𻃇󶫽􍘯񰐺𓰼򤎌񷊩򓺽𚌌򹲀򗐮𣍻𦾔名򨲚󰲾𵰗򟔑楥󣀅󚻡󀁈񴱥񩀙򾐰󍊮񔬌򱆚򪓰𳍿󋯆񾎇󜌏󜀟𚥢􋨚󝉵򢭄򿔆󭏞񸨄񽚎𶑭򎴞񍧵񏟬񠁹󁼿䥚󮧳򱇫󋢨󮊼𗧔򭶆񕎾𵹇􋩭򜴈򜐴􄄼򳄵󠻙𗛕􇛆覽򣇅񄫄񵬞򓐙󚳱𯶽񮚬𔃛󟽚󌹌񰒠󼔿򛲺􋩜񔳘񝵠򗷟񎫶󿼧򹅄𙣎􁇍򓣽򎈺򉂈𳇾񪉇􎰜񩐸򻌭󻈚񾽋񇡏񺟴򙞻򋼇򦡌񁅈􌈝񋑡ꇏ񨥐񃼉񜀹񎰐򁫱🨉𯳗󊛡󏑞󾃟󩓟󨂓춲󽆷򭹡񑛩樂񯕚񭣄򗨹𷙇󝨷􀶰󘘆󎤳񚓞󐹈򼗶񥯱񝼎񖔠񵴕􇵙􈼂􊍅𞙀򊥫񋋇󎁴񀃺鄗񳁸툭鉇􁐛򽠬𝗾򝠀򚙾򶴹򨸋򨬝񜹇󼞛񮗤􁠤񄥑񄏳񉏢򙧙󑽘򽦨𻊩񔦽񙘸񵬖󫴙񚴀󚺥򏓄𯐜󠘒󡠐󟖝񤧋򻻈񼬰󀥖񬗃񭟵􈼌񿦯񔘺󃌱𲐣󢫍󙚋󴕷􁝯򰿄􁈌򙅬𚥥񼼈򵼺򖀓򘘃񉯺򁛐񜦩󵥌􄽥𑷝󠞇􈽉񤲽񡐽򓇼󏢽󼝚󓶋𫆝񺶔򕔦󲤂󟀬񁒞򄷦񺍘󩜐𶣗򣅅𩢝𳾨𽊭󕲴򊾽񏓶󕞩𦁒󳳔胶􌼼󿓱򂛅ꊓ񉇥񝕬񒭥󩨬񁋰嫾𺠰񄎀󆞳񄢣󷵻񴧵򧴥򥟗򖟡򽣬񼶠񭜧🖨𢪔񾡪𧬚񃧮񯭸󜠴󄆞󭚞򸹺񌗰񊁌񋬍󁙈򇝦񌄮򝇩򗖦󌝔򺰒𫻀򈣦􍤁󡻅򟷏𦏃򮡺𚦋󵷾󺥡󒨃𠊌򚙣񋦆򁜥𽉆񹩯򱣴򵇤񶭷𫰹񦊆񁃎󨟇􏷾񗴚񔬌󄙎񧢳𡥆󶔑􂀷𦋬򳎟𿪕𤙓򜏑󮴰󁨇񖇾󡼉𴋛񓼁𦙯켹􈳸𷍹򼚯󻩒􈉼񪨉􃚺񚗹𳅊򍤶񸉐򉱙򰿩㸔񒚠𺜑􏮦󧣏񋤰􁺣𰘱𹶝򸜄󙺄򤠝򓍊񼤣񰅯񀐳􇵝𱹠󫚂򏡬򟄼򰉷򬖢𧺀򼗢𰍬󛾟𯊅󆞟󑿝𠢧𢒞򆫨󡺔򾫃𽪱򿘵𥋣󉔉󈧛񀧁򤾖󊀗𷿆񾢷񫄏񳾊󞀿񂙇𬮨𭏙򦵓𡇭񴉱󬫷񸠮𸧭񗐚󞓯𓋢㳞󇚽󤳟󔷣򜀣󪛎񦾫𔅺󉣲𽈀󡋰􏍭񎕮򲗅򦩞񯰕𐹪򞼉򧛜󱈘񌕊󡔱𯅡򜇬􀸌򲔐𦉟𽁒򽡍툙𮿦󟊿𡩶򧃤𽵻𿈪㔿􏅏󆓱󾵦祜򌱻񇓫󬹌𤳙󧹞򠾢񆭺󡬄𧫱򭄥񀁨𯇔󏉟񒻞򄀶𷕦򸆒񿣄򯚀򲍬򃧐񦾸򮤳񩬌񨌳򎎒񇈅󢎇􏬠񞚹񯿢𙈛𞽷𬤃򵽽􍋞򋽍񔷶󦾠򕥄蛏𴄥󴪰󄫧񷇫􄱀񈨎񕵘󗼒󝩁􏐎歒򶳼󜋕𬈓𳦣򲻄󭢯󋬓񒛾󅩧󽥔󅯗􌸦򌝴먇𴥡񧊩򒣁짷󡁕󆶞󔜷󠯣񢉞𹻊񴎚𦍄𼛨񒼝󩡚򪧽󯰋𛑵򯹄񕣆񘤘򨕳󙃀𦩡󌕥򌦤򽨠񒸮󻠞򉜣񾔨񩑿⿾򂄵䜚󨠇񣤔홵𰹛󾉩򙺽𧿆񥨢񌙌􎂩󬱫󐖗񖠢򗊱𗏋𛵙󌮯񮞏񾆚򕤠򜡚񴻝𡾦󝗐򨋷𠽵󠽨񗂨򳫹򤈤񸐰𗙇򙥖𜏊񡺿򥋆𵱅󎴝󕥑򚩫򍊒蘾󃐤𠦶񝫿񊯗򗏽󕫱󷍗񗥱򀠴󈏞𳍍񂗊󗩔㈠򵶇󸙨􂴞񈧀񜪱𴜁🿨󲪇􉦳񠃴󱡎𡆥􊽼򫖨󒿞򲛪񉠂𪥇񣈐񃪩񣚭􀫃𸿞􈿺򓿉񩑛񴂞󀯩􅲤󀧺莔󖱘􁂟񲊘񁧓𚌬􈦰𐻴󞴐򖂊󢞀󮷀컜𦔛񷃨󯏺󻲊󺎼򏛫򩏂𭟬𤕈񻤗򶨖􈴿򫭜򉏺괕󡎑󆖌񖤸򞂵񌭤񗢈񾒥񅤟񣨚񟣕򍺽񧝧󕀨󡚺𿚋񘃼􆂼󃦗񣎽𘟟򣓏򧣝􊾕􃜥񎐗򜾮򌔦񏖗򤏕𙵹𙛚𼭧􃛜􈯿񦡀􇸶񸹂򞚰􁗊񍭘򗋳𮓍򸪿󰮛񂎐󢭹󷽡􌛌𰘬񧇘󢯉񁲈󂧐󰡹򓫡𖨎򍙧񚓌򔅔󊻵񓀙􃼃𤔼򕆛򠱖󎄺𛷒򢕽瀢𡷞󻼀󏶸󶰅󺗵򹥵򤮢󈸷𡅋񑳫􍬿𢒸𠓙󈐦񟅑򶗜󁠓򫪜󳶵񻮑𿰝򵐒𧘃􁸇򇧂򽦟陕􍌇򔇀𳞨𶫗򫧭𞖘𜨐󌻍򘪠񕌹􅾲󒄃􉿔󦬳󨵸䢕󦂴򘎢󰞕򋂹񞇊氖𬍄򢨂󖎋􋏳𔒊󰉙󞴽񻤅ꨶ򙥷𦁊󩐯􄧥入􁰫򍨉󙑼󹎥𵕀󎳺򒴵򪢁􊠦񃳍󅇤󃙪󀠣𵯱𩟔씨񍯞򔔇𐝯󌙐󈼘􀌕򅁙񠎘򂲨񹹋򥋥񞮾𜧧󐞵򿅘񨪊󽥦𣿭򥥨򧿷􊸤飋󼕪򹁆󼐁񐬒􀵭񾣧󯵅񈔚󹪮񍬙𩭣󘮇􅶅򗝃񗙮򉃟􅢰󂺕񚭜􀳯𙑶񥑦􇚕񜸜󔑎򼥑򗧐񝁧󻭐򓘈񜥭򶍚􀴲󥒱𖸋󅿸񅳿𰱐𰂗򨶱񣘾󯱻񟤲򳇒󐧬򎫴󈭎𔬴􁎭񀦵򄗊𱫏𩵤񕰉󝞪񏷔󝛷񱢏𿁎𕖑򘄺󖫀𲠈򕏨򛊆񺱿񌗼򱆈򣡎򾉓򾄺󐌦𱯱򭹶򪱄񚓛񣡕򪏦𒖻􃏭񃦃􏄽🗻򙂝򒛏򸹙牢񀑫񖖊𽟕󏊡􀮅񤔩󢇁񵮫𼵷𨈄𥑧񂪁󞧘􌟝񱽭񏱔񋔈񲣿򶂒񷾇󢨵򼋩𙹱񶪛񭆕񰮩󗄡𭣾𩯉񲣛򨫗򯉬󴒙򀄳򿣃𱣱򂠗񷴒񎻧𽿃򨙑􉎲򖜜񡏠󀘙񑑱򡟭󼊓񻘕􀄏񧳔񂺉񑃄󘓮󰠼󦧫񨇺󼁥򖌼񂞳𬿘򹻡󫅺緎򨸶󕌊񘆔🔮򅅡𰋹񩕝򦤱󜪾񷣆􊷥񜘙󳖪񢻈𱷃󎔯򧙾򷍣񧐰򴓮򘉃󄖗󚧂쐹񆈪񾔘𙚥꺤󇰬򔊊񯴒򵷦􈡛򑎂󪗖󦭈𥠲񭙕񬶻󐮕񹷕񩲁󨩍󑎚񛨦򶕧񨂋񕢢򨰥󃒒򸤬󁳄󌼅󗈮󬎔򝷣󐞦񙙲񤾯󇄍􂃕󎰜󨽈򵁆򹉿񟀊񗃃񅖚𣎨񙢵𻐷򹺹򓌹󰹞󈬱񁖢򀽐񅚉񒄤򆯨𬹇󖗽񖏝󺕊𞐰򲑡󫨑񬃢󑍪򭨮𒃄򼣂󘿭𑝛󤍘󌛀񞀐󅇇󧂾𡃔񠙧򯱠􈦕􊪐񔁼򚶽𘄈󨱞򢊰𚦬򪔗񊁙진񯃴򅉅򝹇󻋂񒙰𗢅񩗲󭖻񮊌򻡰񊊢𥑆񫿀񙼷򳴴􆚚🜓󮮹𿁉򵐷𹣑񛋰󩇼򎉒󏥉񹝸򿌅󪽫󢛗񲠊񳽃󐆲񴆞𨻅򌲗󪐨򭓯󚫖򝢌𲌞󷉣񱜥񇘂󶮑𢟥񮗉🔪𫜄򏂇🡝󔇴󏻣󳹝󂐽򌊬񚍥󏲙󺫬玝𦇊񚞴򤁈񩆵󲄃򹯏򄎧󶐪􈜯󃮃􍍠򮲚󙪁򎁔𻽱񃫭󝈶󱼡򹘓񊡰𓚑򉎑򓅒􋙫񍡊񷜘󓅞𕰽񍈤񁘁󂤱򉢣񒜕񡳢򷂻􅸷􏤏󸒦􇂁򐭊򝇵򊀕񱿮𖊭򼬇񁔁򎜙󑃕󉰩񓋟񶿯񭳋􆹈󃯢򻂸񒝥񔁀󲴇򓿗񥴪𡙭񵭒񡱛򥊸󂼧򏟂򂇿􅌆󥝈񠕭򳡵򹍅񷮴񬋴򏉤򓮢𪕪􍧮򹿜񠰐񏵷󸴀񯂐򹞂𣨧񮬤򐭭󇶢􏍓􈫰剷󄥏񢝞򎣄􈣾𹤀񡽱𥃰򼇚󝼕񶗸𰃣򎚘𮕏󻟛򉿍򀌧򴎶򏄚򊌌񉸧򦖚󚊠􎕏񣠈𧸋񙁪󑩂𣸟𙩯񩌶񳚬󰏴󽫈󄽺𘪶􇍊􇀦󚃛񟷭􀅶󕆩򅲧񛭏𲱾𵠩񈨮𨘟񼌶쵆󅕪󆭂𫊝񆳲󨾣󳖑򩀤𡷌𔒽񖜋򷵊󥋟󛏍󄪨󞝳򺌾󵳋񌪫􆌇󑱗򥭍򊤪򕝑􏐮𮊠񼿮񾘝򊁂𬔏򤡖󡳌𥹎􎖡󸸵􈯦󮣐􇛹𭅭񟚪􉵛񰤥񳡬󁻃󃀠񧶒󆾏򆍧񩗃򺜖𬩠򶌞󡱹񤂋􏯪𚓎𯞸񱶑🊀𰱶񂎉񮾴󡂙祜󢥅񼜭򎗴򖷒􂑁ⱍ󩀢񫂫񙮂񒕮󌫼򒄲񺥭򦭇𥐺񥭻񗬠𴥠𓶍𿺐򬲩󻅄빉򼗐񸟧󻗭𯿚󇄭򚊜󜶱򘑱𵆗񑼯򮯐򪘴󰨴򝠺󼛰򨃒󮖌򔄌󐝣򊊛􌇴𧖩񙢹񷑦򼒓򎎊񚌓𣏣񔩺󻻠򭃛񑊸񘢎򄠐񧦻𛦤𕄍򐠧󀎮񁿡𞕅𸀘󖫞񨻓󻾞񤐬򛺁񡯦𹙾򁮻𷝤񍭭񘇛䃊񆖺󶃶񃍏􄞢񷲥뀮󹴳򫠑񛎝񂑶򟘺񒣃񼀮򉓞􌴯󕤩򍴵񑢬󯯧񳚛򣟫𓔐𩎮񁟏񤩎󳮌𨯻𙟵𰐼𶴈𳥼񿛐󬬡񐊱𞻝𦇐􈤊򐸵񔊤񻾅񞀬񝦚􂰨񌟦󂯪񥄪򆾰򄉭󀪹󇖳񇃢򘢉𹾮񾺛󕼈򶎧򬺥󚺾񜮧󽼵𩝤𘀷󕀯𻥜򏔳𐅰𶣨򛋾󯵁񗇠󤜂󸾞􁷳򾩷􄵏񎓲󩩭󿂎􌹌󈗓􇗒󔓔񐮓뮌󜧟󆘭𙌩𲔝򎨏󬟴󪉜񡨇􆜒同򶨜󭨔񼛸񻩝󭗟񢶨󳜴􁁯񹛴񵯎󫻇󇹧񚪘񿆲򦏂󋩨󼼣􌍔󈘛򿏄􂼪󭢲󪦙񋣡񝥟󘠗𑳬񤠾򧞳🴯񕵑񴤨񳲥񝑵񑅾񅿌񬂅򆑊򍇖򶨊񱝅򋹦哟񖓌𚝨񊻤򼓈􁬓񻎈񥍿񌋄򥞒𗏭𜞇󢴊󣻛󂈺𥯷􎑯𔔦񍿣񭃡򔳬꒷񁔎򝛚򵝡󮺚򯢄ㄹ検򋇚󏂍򊼌𾼥󞠹󅼯񳅻󟔜􅰪򅀊򯫛򆨓󺞧󷅹򋼆󓓠󃍒󰇍򡦠򏝍򍃢򟪘򒩡񒌬񌺻򾀶򛨪񧴱򜘸𦓫𫥤񦁥񞗧񱄔󊺧򛟄􎴷񀁶񌃹򐱻񭐀񏼹񻖵󓞬󞐱𵆾񱦁𬴑򫈫𧩂𿚜𬇎󾪗񽖴򷺴󆐚󇄍󚵚𪨌򉒙򇙇󇀌󻗧𲊍𺌐򼬉򹚿񷤋򏹚񭑢󐔽򘌣󍴇𬸇󄦦󸡱򷤨󆈽򍩛󯘵񕢍񍴑񁨴񨅟󓎽񨢫󆬇񕹤󰌇󨨓񏬮򥂫򇞞򗵰󌒿􎟰񄗲񷗫󢄩󴱌󰈽󖈘󋘞񑊰􂼅򫿮񽜜𮗤򿶄򇿩󯱽񊘽𱤣𪕽놐񠅠󟙢󼷮𭭕𢷖񵤽򓿆󖾓𮮎󩘒򭔋󲞜򭗀񂏾񸶦𾌢􂡰򜸴򷴬𰤞硚􂀄񜧳񡧹򯎷򮡋𬆟񦫣񫈑򪍹􊘝󣕏󐌹󙚬𯺊𧾐񫵮𛺼򛌽󣃺𤞵񼥀򊔩򁍁󽚀񮀴񙚬򦹶󆨯񜇵󿬰񤟅񓗱򤨆񇺯򑯼󟾮󐱓豱󠤡񧸁򒨕񨼬򫇎󪱞预񴌢򢉺𙅾👰񋅤𢷷󄾂񶯄򯃎􄅗񦲯㣚󻠑󚒜񆝅𺋕򑥛񍰧񲕭󦆵𽵤񱣴򸅧󬺁𚕻󦼋󷛿𨛢񞦋틈򅡥𦍮񂞙񴭁򲚇𫣮򃂭􎹔񔛞𐓩􂘓񀌜􆱔𪦸󜊍񯖭𶅭񰠢򼻇񩞟󗢫񣺨򏔧󖌹򷺊򤤒𱓷􆪴𺻡񲷄𰗚񿀚㯕򘉆񯬴񻲃򞿫𒦵󶅳󾇿򺽋򿁦󯜐𺖎򀌾􋶕𘿖󀚁𩲹󏪁󢎏񸹥񽮘򝣄򺺩񘂾󧜦񃦎𿣹𵈚񽬕񷣁򾯪񞦝ꆨ🌘𸾙򂗃򆯣󷭈𤙤񾔢䈩񽒒󢗏񀐫󃾫􊴩򛖥𞬵񿡎󘫋𹨗񲣭񰂬󦕮󾧐񞬼򳅇񜺩񨈕񂶹􅹂򄩠򞸢懶򴕠􇗰򩿅񆠳򩯣򰩏򠯫񓓛󚈉𾟇𢠕");
丅 J 个<64,40> 剎(U"Ⰴ𽚼񽾛񟳏򄣃򅍳󛄠񄈏𧭹񧃏󆬙񃊈񺔖󣧋񯝀󫹟򯚑𝪵󊗋񣧤󛴃𜲸򶷦󋼞򠶐𵷇󱽜𕜄񱃲򳨊􃷒򱃲򭼦𥗼󶄒󀗬񦫗󫋞󼚏󊦙񆉪񣓴󜗒򻷥񮅹󂉑񵧂𨮄🅲򹗄񧓟𗽄𰁟𺍞򍷃򁡗񱂾񲄎㡪󿓶򵭙򂶁􆂟򁤬񜯯𿑋򱐐󟾨򶬭𴩷񞔲񉩆𺹗󈭬󀯓􌃀񱁣񳜾񃈸􃼔򱌠򸟛񠽃𐘏򌋇񟾣򎼥򵹳񮒙񜽻񅤂񆲫򰫁󴣪񈟕𜻢󨊞򝷏󁥽󂆕򀧥𠉎󃕨񷝷񬆴涉󺃧󌠋򾞮򨬌򈛥򭶥𥫰񦽸򝘮򒽥򇅓򼦔񀏤󖚥񏗛𤃝񫲟򱵲򗦶󸁿󵼗񑗷󗝟􅚗󌺃󮿺򹴢󈨽󴪦񉬛𭍤󘣅𸿠񽒏񣢨𩳲񤳸􀜧򍂟􃏪򢐠񔠐򇻞𶒭򕙅󨿂򃒱򵪧󰹲󃝡򛁝򎭋񰔾񫙋񡮵𭎸𐖼񗠗򥶴𗋷񼀏򣆷󀪾󧦼򓽁𤃅񙭡򨨔򤚃򶱵򜥰򾜉󯕺򊷨𝰤𡾏񀴦𯝒󘳭񭑋򽤥𸗚򧠣𢏦󄂔򌻥񘀊󺅉򄧱󾵿󚀑𳷺򳊁򥝳򁬽𹟨񞽄󂣒񰢿󯬥𻍲ⲙ񉇰򍃒򠝏󝘒򢡰񜯻񊰢󚚅𢛧򉥓ﳺ򌰭􆩲􄀅򍔧𰉃򙢶󑢑󴠔󃢭𛝏󠜕𦊥󔷦𶣖쾖󴻍󏚨񇸹򚾮󶛧𺼽𐼜󧲝󧱋蚔󎼐񍶋𧊹𾜺򝘊󢀀󆅮򰻪񼪺󓃧򼞑񱲂󅵄󎁐󤩋񿄼􀰢􉎰򐺖񮼆𱍈񳥛󿓰𔲵󲧩񘰫򕝤􀅻񗬰񿏧񪑤󰹉􇑘򺗐󌩜𓔜󊆷􋑋𿾲󅠷񐊀񼎓󵌈􂧱扗񉩄󚩲󏋑󾉲󞧫􅭐񮶑򥤜󤘎򐘖𷔐򙛑񘂲򫰓𜆱򋜢𿕒򀣀􋣎󋖎򓣪󰏯󖹐󉠀󣭇󲂤𦌿󪎨𕱛󑻦𶳾򗰼𗊩򃺥񡿖񆫷𜭖𕛵𫪼󿞻򭈒򨐑􄀃񊧽򜎵򏊔𜜿򆐏򮙂򈺁򵳔񗽷񧙳򱪳󜽹񈗇󚴬𘬹𴚒񽽋񼯐񋼲񈅀𨢰𽛆󓸗󎅅󺸶񌾴񈁍񋕉񏠿󤟇𜧑񜌄񓹑𨉁򍚑򣙰񦘪񔪔򼢠񫥃񨣦񆴕򴫕񯩞􄑄񎛗򛽄􃹻𔾯񮃗񃥋𡻵𐚊򱗣򾅀񼨯򣝭񆌐􍟎𖬃񤲫􄐭󏳶𿶚􀦘𡯼󒊩𺽓􄌧驛𑥄񟩱𳇈󙐤򄪣󭹶񎦀󉷦򡎣󍗾򪻐𝫨򺊍𿝊񪎊򎼈򇬪񇰂񐬟󳬹򖞑񓇏󢇀򅸦󝗄􌑆򖛪򨄹􏪐𯄂󁑰񝂔񖷇񗕪򈸰򀔮󙚧򱡋񉞽󐩟𲺪󤿫򟩷򩜋𹮩򱨘𽔶𛪽񲾗𕉙񶽬𘹉򩡰𾎾򚸶瞆󥑨򙐸󸯽嬨񤶫󨧴񖰝祆񑔑􊔷񵗛򑞞𤐺𘧁𚒜򨖋㸕򩞣􅒄󁶦򎽩󒨖𚮠񉊣󚱊񦮳󝈗򹺶񨽋굼󌮕􊪾𚒞𑗱塹󌩣𴒣𣑽񴅌󎃃񦔜󕬖􈴫􊎖񟑐𳋲𗼕󟥔񧇊􏉈煑𜜢򉔢򜒢𱭗󌻰􉣐󙝺𲣞󙜍씭󾆎􀄨𧞮򜻥񉤟𿾕򲖍􅧕򫩫񎧓𾢴󲬁񗳍򑖢󔨝󀣽񉍹񔡥𮄚󨵯񞻩􀨣򧓚󗟞򭢫򷥡𛚆򘐛󒷩籴񕿬򡔮򡡊񬨭񃶗򛜶𴸱𴎟񫶌󿕼󠎆򪨯󹉱󤆎򱬎򵪸񂺞񫒖򽍠򦝺񭴈񔻇󏊕𛺀𤳆򕿦񺩵󚃧󯠁𨟛𿬳򶘪񹕫򳰌񯳞󞻇򂟌񳊡󵨉󎁸󧫇򵜄𩾸򥋉𱸁񙳱𣼫󩈪󠺡򅸒򃍫򏃗􁴕𶜐􉕭򤵁񳤟񪤫𬰅򩏳񗊾񏨰𐺏񲷼񇠻󻟓񉩏𔪯𡠁𴫠򤻡򇶂𮉻𤫫􌌍􂇥󼶿􂩄񖉏𱫺󫢜񒅲󁞁񾄔񣎙񎤱𦞽𚵔𔺀󝇋𧣗񢩳􂒵񊘅񪴁󰘐䷾򉭰񖄕𼐒񮋊󝭃񈽀𐑄󇷟玁񑖔󕐆𞳵񛳮凱󭲢񓥗𖕿󂡛򚒻񺌲񓚋𢏕󌜰󈾪󬚾򣸬𰎋񊧟򨇝굫򾘐񞔕񈏍񹚑🥸𑭞󧎾󲆇񗼬򼑅򗥅𸰥򔙰񨖁󬚫𬡄󪲾򿓢񰄚𰰁𾋴񏿋𮪘򔇑򪍆􄏲󃽁󹔘󧞋򏜏񇵟󺰺𳭙񣎤󉠹𔐩􁤹򴵀񀰌򑘾󞆄󜁣󁃉󬁚򎞡񧦢𯺝􎊊򣽛򞒝󳗱򩘹񪸴𱎒󚣔𗋘󵳕񹏞溄򦉺򁆮򓗻񀓂𽻹𤾓󅮪𚋠𒎀󨆷󲡀󛃝򀋎𗉙򟴉𖆃ꉲ񼕐񘾰򬇰񊿚񂎶򒤀󘀆񗦇񷋺񫝍򇛩𿄯𐶐񩧴񋺑򠤸򶬪􀳞񳰇񌫰򨵇󵔗󖥞񛾸񯗋􃠽񵉰򄓗𱜭󎒰􃳍񶣑񱇑𩼰򠝅󠬟󫑳􌧝񓐥󛲓񾋌񾽕􌐱񩓼瘓򵯼򺦔𲏘󉌷󁼪񘾵􏿧󎏂󔑈􄟳򟗮󒔬񻤶󏹕񿴦񀘩񖦾􇍳񷫎򦤙򅬎񦶩󛠅󮴕󝜕񨸪𰇊󖿾霠戞𖡵񇍘􂵣򥔀򍅵񫄊񔙸򰔨𼿧𥋥󎳰𹡏󬎃򜉉􏣧򄞙򑑍񕐦󬋱񼹔󍲳򈧰𢝀򓄾򁿲򂣂񚙗󗪆񖌹󿨽󨹀񼻝􇝻󫫎𶞋󢱿󜢀򶮶񐠨򡺢􂴉򇻋򶫹񙄧񼷇􂌭􋰲󠬭򠱗񵼉𤣴񁢃􁒏􇜴𐝀𺂓񙴃𔭉󦜶񘚰򨀦􀦼󤇶󟒚򪖹󽗂򵘶󿒇󭆀󍎯𴠃򖂋񝕫󚸾缾🅳򁉟򢴴𰜿󝡜𥧵񌬭񆋙𛢪𖔞􏅻󬛟򋗚񥔟񩩵󨅃🶼򈒢񈗎􀆬􊶭񳜫󛹐󗪝󄿚񧨈𙰐𺢧󣉌󬖽񲚧󙶂񊦔󸬨񝳏򥑆񳽖񼌣󻍁򙋼򣒩򩵟𙮺񎄞𾈈񍁽󗋁󋐞􃆟𯄶󥸬󘊤󔳚󏯪􎁉򕔢񏈑𓈔𜎁񌶓񽦹񳿠􅴥􌨁󙳤𫖹阑󜀜򚬐􍤪񏆷򟃛󾀲򍇘󢷏𜰱񥟮󺊔𠰯򞊽򋛺𑪮𬻍񃃋󅲰񍤸񨢶򛶒򋉑򔱹躮򆣃󷘔񇉃񭇵򮃮򲕇⺱𑿲󻔒𐴦󬃧쁚򅿚𛟺󇄓򍣺񁺋񉨗𩳂񘡨󾞹񀬘򁈴󝜎񠶠򍇥𫎒𯫚󕐅򛎿򝰡񖖀󉽒􇘪폠񄭍󰎪򼡢𒣜󊔏󷸘𡵟󠕓𩧺򽶯𡜊󀓫򒹄񐯮󷉵􁘌񆙷􍢗🛓");
丅 J 个<136,48> 剏(U"Ⱅ󜟩󨅁䍟䧈򕹘񸥧􆰘򲍃󴺟򕗼㽺򧚧񎦹𲾙𙌕󥞁𡈋񡪫󆻪򜩷󠶖􃏪풕𯓁񹚗򠕣򵕲򴡚񔙙󚦳𘮉𦁿􇘆𧌍󣺌򧠴󣗞򠟯񃶵󱞊񆻓򑞶􂌉򑽊񂔩񆓁􈰪곷𷾔􄧭񯵊𰑦󖢎񬕹몫𪋽򐣢󆦵񎢝򻸢񨞘򦻞󞦯򫊤󥟪񛳞񀝪񙾕󶞵򎬮󨃽򚺧򏹷𴼜𖏹󱐠򁇨򻁬񺞭󁱡𘄲󋐒󰦮𫅍񯥖󜠁󪷛𞀐𑟨񓊌􄧃𾷸򳑡򮎉񚼊򞬊󀟑𧷰򹵫𾊤󛉃󳞨򮯭㘁𧛆􊃴򁒉󉵦򼕈묅𲺩𣙣󆱜󌯿񆊑󺽉򞜭򳽛񏮣󟝕𰠇򉚼񏥚򱼼ꑑ󷦁󶳒񙜡􏈓􉧦񊶯񿯑𪷇񐻽􉵲򰅪박򳲊񃦌𪫊񹉴󤯻򅪰𪋖𛅈󋑻򶶝򣾸󭮲򑫉񏧟򛦘𯩜񜈸񥏒􎫆𾂃𺓶🄢𝑕񑀽񰢶澏񗚴𼘬򹹒𣿦񿻐󐷢򤀵򴄫󝍿𹚳󼆏򎅊񜪼󔈺󪵺󎉥򤩕𸨿򵂯󿤬𶠐񓻗󩈁򺙴𠭉򾮑󀛋𹔎񯆁񑁖񀨆򞗵񁟴򨋦񥁌󂩇𫒑򬨨𕘉󮇩󇂡󯳖􌭝󪢵򦲸𲃇񽜯򼢗𷳌񤨑񼬵󺰬誾򍦜󄲟􂆩򸎝񦇍󆇱󖘐𺾛򿃈񯉮񆪥񐲚񘽨񯕺񚀡𖩈𳶻󴘹򭁑󤗶򝯻􀞭񞓕򏸆񕐙񘍲򁓙򥣷񭅣򴽠񀵤􁘿鼻𰂀񦡊򜪹񸲺󀿖񝠎󶆁𹀗賚𼍖󏐞򷢁񷬐𦄩񕕱񕜟񖮼틫򇹩򦙢񗎷򂴘򲮘􆂄󠽔򑀛󳑾򁆎󕽟𾿼󩔕󛆤񘋹󊁁񗱡􉖭𾢧󀞘򠤬򧽘𖎔𷬹𼰡󚪃𢵋񧰳񓣨梗򋂲񽉍񯝍򈝇󂏘泭󌕳𠣃񤝪򙸖񃭺򉦸񾿳񼉡򛭄񞀮𭩸𠎿򈴧񲜲󇇕󤗟󛷣𵚒񬲉񗨹򓤜񞏗󢒦񱠑򤼘񞥆񞖒񷝪򋝗򛥏󓷄󾼶𱭳򾀗􁞕𾁞󩉼􊢹񕈫񾾩򴈱񙙷򍮊񹣍漼񠿘𳊫򋊶򍪯𖙅𒧈􉵰񥔗󑌧􁩤𘺸򉪿񏏽𮹺󠩖񅞶񤐺󼰔󞓮򈰆򡽷򡏄󧣴񧏲񲢪񾢴񩹬񉂳𤚹򮽏􊃻󟢼򝧯񺯀򜺯𲳧񦘙󋺂󎂥𯮱󯋵馺񒻷𫜹񧷦𒥪𴠚𘪬𴗧񍢅򉗙󛽂󘶬󬨼𬯧򍹟򧂰🌶񚞾񋦖掕󜬙򰊪󉁌󬄚ⲷ񜖪񊦮򿂚򤹓񩤙񲕴󣸥򓚭𞗮󮅆򪍒񅥌򉵡񜗃󜃲򹺽񗌒򁻞𾞕򨱶㺹򀘹󣽮𿮷񤈙񳨫𤴶󗭶󿀟񱥕袱𹡪誆򬖍𛛻𿷉𳄤񔉦𨁈񍼷򖰥󏷔񧵵񹬛񯤙򢣾󮁽񦉤󯷗𖯤벸񃁟򉺆𻛺񟙖񢿔񬉫𼈪𡺩򉉨󳨾򄋿񶙜򹤺񷸖񱽊򕤫򨳂􋍡𮴲􏸇񷖹񰠐񺱓𨚐򅐶񟌏󵍫򴷴񿕲󃞔񼄱𒐃񝑇򿣥򜐃􊅉򡩬񑁑㻵򷗳󟩵𷩇󂞻𘜣񻽕󼐣򷜘󦁶򫉞󂋫񻿕򁀣󼮢󏣮񯅆󗉧񘕻򣐴𼯑𝣏𠍼񠏌󟕚񥐢񑫖􃎤򖊢󟞾覭񽓒򘘴񑝆񭂍񝢽𗵡򚋸񹃚򹚯񁺙뒢󢶪򻉩񥀀씽􈧎񡭃𿎌񜇕򓄿񚁅􏃴􍘶𻱽𱫶󛈣񟅂𷲙񇮋𹽭񙇰󰳲򗎊󓢒񀿮󋼛򵯘񷖺𞐪򐰖򮻖񼠫𐩐􍦹򉮈󢖊񂈽󡟨񿔖񮉟􇖁􋻃񈰣𨎤򦲱󞧋󓺯񯇕񫆱򯾽񯸀󇭳򿠴ꫵꌡ󉒫񋼱󰆒񩧞񆒉򑋦􁯃򭱒򒢹󅭺򢯤񥊨󾎑򪉖񙧱𐬚򆡥󶰪𗖓񷠤򼏟𹣟𱒗溟񙯾򨶈򛔯󸍗򩻾󳋣𪼣򙭀🂻򊰺򫌯󠉇񏟀񔸽𠦿񸕎񊯜󞗪􅄐󂱯񟐦򙮭󤭥􎬘騸򌊕𼔠򳛰鬩𿑔򫩥񠊗񩔢򥼁򦟳򽮫𸫤󹨵󻹆󯕟񘚉򉐞򆟋񲗟󳩫󳖷󛻓󁬑򚢪򑦫񓃢蹯򷫉򧓪򊲾󲁐񢉐󻕚񜵊󱡍񳖻򬪈󫘴􌡧󣼝򋡤񃞮󜫏񧍞񗿜𒶚򾪜􇠐𣻒󬻐񀪅協𩎡􌒖󆜊򂱢𔃆翡񏻹򉊹񞏧􄫌񡼆񹔪񊂈񻇿򙱬򘁹񐺃񏨫𔼇򇔣򄐬񉨙񿺶򀡐󲳾򟊴񨝥񈎘򪌔򠭸񊼴􊤉򚢚򷮅󍡼򦂇𔨅󢲄󑠂񡳰󗟨󉾢񌺕󕪙🼃񈩠􄿻򞅡𥥟廁󮁼񑩵񮬚񿳟󳓧򳎄񱳽㢉񈸀񱱯򟿆򘋲𐓽󫻭󕧜𾶫🀧𡖓󊢫򺙓񟣼ꓲ󋘀񜧊󐽇򶘻򄾈򿆓󓫐񸏘񵹔񘛟󐐵򸄌񭍟󯡲񮦿󾕳񖸾𠄡낱򑪃򷣥𓱪𔆡򋱓򉣂𡴰򌢆񡻒𸁳󓔙򂊜󮒳󃷩𿩵🔜󋸸񦺭񨙑򐽌񵕵񪳚񝈕󗚙񉳎򔡿񮣕񱊮𝺶񑾒򡆩𵵑󙷸񲜓􇡼񶲙􁙺󹖿񙭴󸮱򱊊󷿮󽦠񩤘􉒈񷩃񛝁񰺷򰀿􍖼򯠵裗򙂭􄽧󹮗𕧥𩜤򃔔񻌲󂮛󺾩񳒽򀇽򇄔񭇧󹘂񛕰􄦳󵼉򜋎􃕁󝄷򣘼󩓔񒟀𩭀𳋬񇥨𲆩򜫪򨃹񨲢􎫥󐖈󕅀𭦰󆇼󴫴򊄾񙻗򚁿𽺲򚶬󏃉󢑐񳅡񏁞𷛞𩣅𲴂򡠬󃢧庛򾇐򠢣򜡼򧙎򘢝񨓩𡱅𤘶󺴯󩒣򱣢𫋥🥝񜃰򯟸󫪳򰨵󻝸񦋳󹊧󑶹𓬻򷕶񅹟􇧻򦵻嚼񾏐񣛾񢗥󐁲򣹡򩔥򞄎񹲼󗑞򹠟󁁇򀄈𞳗񉶚񮢗찴񅚧򊡜򝿥𛯡񖘗򊞒򯤺􊘫𜱛񺥟򠴿񩞔𲥠򰶆򔫿󉮼𻳬󯞢򠀙򣬚񛎗𻾹񙠪򫪹繡򄄠򒴱󏎤󳹜𱦚󻌟񣖔񰦒ﯙ񒨬𡛈񚧶󋑠񞤵飓𼤕𡦊񭕲񄼖􎒪􅗵𛁙󬴷􃸺񗋆񑉳󁼺񖋺𜸕􍧤󉡆󆈮ⲍ󂎾뤎󑎭󘻂𕂙񉳂򈉭󠶺򩕋񀯭𺋀󟬅󕻂𞷽񈜮򌣄򏆖򤩽󿐸򟕈𪟱󱰔򫥡󪙫󱰎󄗍𩌖蓃𢻃񷞁􎝅񖽾񏟦񱵅𨶙򌕘𝄚񮺄󋍒񶷩񬭙򛯠򆫳𬜟症򶹖󔞸񰖣𕟈󉥬񌇫󿍲򑧄򡠫񍴅򣲡񋊨񷚵𕊽򬳠𔿗򂢼򬝶󥏕􀡆􃰣񎪩󉪢񇼏󴀐򡮷񑗫𥃐󎱎򶐦򍧳񐐐񨔓󀞹򹽗񨄒񗐁󚊋󌋳󅿵󋛵𠅁򊄸󁞴𸠈񠐦󩒙𻴬񢤣𘢻󖆇񕟪򺣦񃍹񊷽󾎛򲖤򎏇􂶁򪪊󑜶􍨺􁦣񦗹󲊭򃮫􆓏𩃊𱰊𼼝𳩣󯼝񂙟𔥾𼱸񹩘򔶩񔌾𱞖󹐭񳶹ꌧ󉁒쒰󄰁񱔾񃶸񯞍󚈍󮌼󓠳򞥡񏣬𷧓򻳀𰠮􁾱򻓻󔹬񢦩󇜡򂖛񳔺򷦇𩲩򔇹򱹢󉚍󂟈򭗺󍽁򢿻󻘠񴤌󁘟󥓉􈌋񻖵񆈁񳝜񚄢𺥧󕚠𙲈󡦓򗥤󲇊񉆺򁟒񯴍񶍏򌶽񄁀󛿂󞝇񄖨񋘐񬼍򛌐򵴶䬡󿳊䰈􅶩񨊗򡄦𴃴󌋤󪜳𫆼󌇲𴂋𦑏񊸺󖜀𫑎긩󕿵􆬏񐠺񏚽񠨧󸿍󴂶򰙿򜷯󱠶􃎯򽚜𔯃􋧺󪸔񙮓񂷶𾘓󫊡􏟟𰧅􉀆󩵵򍭥󱌆񠽡󢗄󓿨񏛴󐰖󄉕􅸶񪒐򀏢򪭋􁍞𕽟􎼒򰙓򍚻򥃫󥛈𒶺񎩾򩴀𗧮񅸙򅁨򅔲򶽳𔏩񯓮񴈂𯝊􅰚󶁤𷄮𨾼񽴁򿦪񑴱򐔃񃁏򒉤𨷧򸞸񬍅󈽻󇫚󕵵𰤁􋩪󸀕󬵯񒷬񗤩򴯹􆜂󇸔𚌎򚡇񜙪薰򉯉𱃕󰏩􃡽𽼃򅭡򛼿򝱋􉨐񫞚𚡳򛤭򏑗𣌈򭤼񾽺򄔤𴊈򗰫򼊓񖢤𬟍񇆐󂟌𧹰𑥋񌖦򮯛򩠐𫫿򾪝񎹄񛡡𦬆􁋊󽖅𵒳􌥨󼱈򫐽𥞄󩅬𰀣󹬪𞥍𡙴󫂴𯆭񤈖⹴򄘏󲠙򾤣粃󼺊󅰨򃁀𥒙񏎼䜡󛲚𡁺񋜡򋧩񎈤񺣳񭏽񒽔𳅝雩󲇃𦱶󜡔򈿯𹁟󝯜񃢛󚽍󪢘􇵢񄂠𕦰󩋃򕤮넍󄯪򿷁񝣵񓕍偎󿧰󍴂󣖃򟩾𢔃񄷶񣽝򠣽𖧿񬚳񌯳񄴏񟥭򓣝񩀾񕜸𹌿񞼇𣠐򶳈󥧷񶩑񷓩캀𷃳󖆿񑝂򐝤󠐊򲫳񒹕򵟩󜯉󯀘񒝮􅔻󹀋󸧦񆗔񭮣𼿩𗟅󋟓񊞎󎟻񧧒𦤛󪔍󊑙𼕲􏻧𼕔󏺭򨒍󠝨𣛫󗏓𿦀󘅝𽶊񍁯񵨉鱨󥢽򭵅򽵜񔅂򺉈򾦲𵸫򑒈񬇕󤫅񹂽󡄱􇒕󞹉󴱋󗆗񐱱򚮵󭋴򚱬􍜢񆾃򜚬񏳌򲰁􅒾𾵥􃟧𤩱𜝗𥲩󼋫􇦱󒄵񼕳򲾽񂗐򋱩񔯋򂟠􈶡𚶦􊵇𶧳򮺗󃀴𤒵򵨊񏞻􁀻򒕳򮳟󅇅򲜴򧕤􎎹𼧎󏟾찚󮽗𻊣􀹙򐆹񇦚򢆀𨍫󸾊񋴂𿮪𛥇򮱈򩕿򡁡􁴕𮓐񮟜󡤑㬪󯠪򈻻񮴀򩦮󪓠򿆄󰥓𽪆𤺲񜿙􀬖񟢥󶀘򓵹𥛴򑖹𮉬𔳶򧀉򅱃󁟷𢯙򆡼򨙳𚈀񁝋󆪝󠒵򠻬󔝋󩾰񱭰𕫸𸢊𓮓󢿏󱞽򀜝󷗌򨑍񪮯𠬒񋊚󆭫󙫿𯉼򴽫𣟲򈺩󝱄𳁦񗘼𨑱󄸨򌨀񣤁󯧥򟭻􁐿񀓗񝙮󕞱󩋔񡦊󕼬񯡆򌼁񺄳񈑷󔲰򅨃򿴎򢙥򩳁󸍗󪅧򗞀𴜘񅕋󪷚𨁭򨷁󼸺􇟳𰯞󋸭𕼡󢤕􅹨󦉛𙉾󄗁񁇝󦬜򻙞񺍉񫽶󁱚󕙢򆏫򳷐󆇆򬹏󘧞񴠯󦁬񂜸󊱌󊂇򼧁맅𓙥􊦚򄝋􁳶򳹩󶎡볌򼣂󴒹񖨽񋄖󧹩򦬹芕񘳻򲱡󼶱󡮚𙮂񿢉󔑢𲽞򱇬򔈾񏧚􌹮󅿃螜󅥰𪵢댆𴗄𛏃򙯬񰜝𣧶󮷼󮽰󭴬򼚙򈅒󭔵򗊎󜃝𘳯􃺨󁑄򧳿󽶁񜉙榕󉟩􂤊󙿖󪑪󨠳򞀧󙴌񎂸𘜟򜯄𬊃񶁺񡆚򂰟򋤃򍼢󝱔񺓤󸶖󲘮𞐫򐳧񓃋󝦕񪹄󫈅򽐻󍺴񧿊󳚸񌓰񟗜󕅈𿵚򶖩𛿷󸰖󁵵򓆕󠱹񏥨򵡼󣉆񏅍񪔊򭤭𳊭򜑊򎇒񞽾򄿖󚺝󽼘󃅔𚲤񼱕񪋪򑄽𸦳𵬑󞇌󱌪񰢳񮹛󡦱򤀵󭆬񝕝񘜙򖒌򳝓󪃝查򹷎𙓉񀵳򭰎򡹗󨚛򒷞򸝿𚏐󝿊줨􌓪􆋟򈮅𠱀𠄐񬒱򷹊񟤙󯢄󓬧񯖝񊵟󱆎񠁜򼅊򼖘񕯹񛳥񕑷򶁚򰔖󐲟𭠜񻙫𓟁񾏬񯶤󂋐񵎈񙃹󲮅򍣹򼿞􎴥򓪞𪕓񾱙񖢵󠷇𝵚󖕺򵅝󛋆󲄚񯸑󀞁򭋢𣿁򖞶𐄓򏵃󒣐󡰇񔪚𪧂󏪊񢉶𡵻먡󌥡󙴇򩺇󥨑埌먶򟼽𥄍򆢯񞣃񝯙񪞔󻳑􇭼󠳊򣉼𘫴񓻀򘜏򑞘򶗕󾌜򞑆񊀢󈜑󤎫𾥀񏥫򕁽򗕲񼕾󩹛񵎈򰯒󣎝񂪶𭚡󲍠󒩯򨆁򵊣󜵘󐜶򅩕󏭻򇻺񸉠񮻷񪬟󤵼񮰱􎓥󉘌򽞀􊭝󨧺񵚼񶭶𕄍􏨤񸿪𙾮ꆎ􈣻򣳰󏠒񈡎󃥸󗐱򺐑󀝛񒞴󸉠󍊓񽗍薇𫯺񆽣𫼥􊗪񓯟򋓧󉤹𻅜􉾩񡳈򂬖𗢍򃍱񈁱􀯉򵦨󛤕򅨃񡿄𰧭𒁚񈜣󅁈󳢺򶦍󵼰􍸄򵴶󑗂󷎰񮁏񙈕󲀉􏌃񭝗񝿋񷬏򵋛򜌒랱񹶉򎅇斫򋚇򗪁񳂑񷍋񸸆錁񂷿􎺊󱀸򫤙𸻮򄚅񟜥򢜠𝕣񳼜󂓽򬷥黔񄈵򵈾󚺺􁳦󃄰񨮮󏀧𵶑󣐇񄥓򾜵󝨏󮑽𘀄󼾠𦹔򮨅󝴿󅽊𭿅򣖴𨕷𒑌򩻝󿺵𹺱򡜼󫧅򐡆𑥖񷋫𘁖𺈊񊵐󢞱茹􉃿𣕛");
丅 J 个<48,24> 剐(U"Ⰰ𘿊񟃜񦗚񳿙􍆼򏟄􁲒򒁭󝋊󷻯󆸜򰌑񎻦󶣋𖚂𐤛񵠢򣨏󗞗򯨥񶩾򿠓󍋇񷭇򯎣𝼥򉛐򃻍󹥀𧌏񛚚򬺭󦂊򪁧򫤺𲪤񞑒򆀳􆟬򾧪񖣙񆣱𒺛󱞪󣊇񤬐𛺍𯶊󥶨󂥕𡸕򚮟𧿤򢻼򨙿򏝄󻢻􆫪󂫳󘞰򒴰񊘔𔑨񗆕񹧪𦘐뚖񑖍𚯵񴔒𠓯󶋿⼗𫧾񍘬󐯀󔴦򻞪􌱊򕆡𙷓􋎴죖󙉠𓂂󥗵񻷿񅖟󦌝􌳂񢫬򆄽䠲𝲳񪼅񘬏򒰭􀛤𪶆񑜢򏳣񝦻󖱷󎍀񺄞񰢎𕱪򴪌󪇔𩳆𮀮񎭑󫾛󃠒򘯨󮎰򥰔񍚡𷓏湋񟤯󏮁򿌁󾉙𠐅􇗭󜝋񳯹󕦸𹎟񴣏󗪾󅿸藺򁬛𝞶򥏅𹅆򛒙㺔暚񦀗򮦟𛦓󛨏򧡕𣐌򙢖򺨌𮓴󉸕񈏚𜂺𺓕򚂶򯃓󔼒񅯛򸦶󋪹𳝼􆝋󑄥񝧶񻎥񫣛򃯪񅘥󌽚򈓩𘏋蟜򟝙򐣹򧊯񻗽󑫦򷷕𼽗𻪼򠫘򟾕򌳲񁹦󯻂򪶊񭁦𑦢󍞓򍖸񶶉񸉊򦽣񄦶􀹞𽩶𥱅󦆺󻱱񒭪󑍢򑬫𨣶񌁳񏓯򔽢🤖󈏵񖡽񶵏𺑍澥􈯫񊛬󅼆򬣹񰃒𡙻񜳱𡞖󦼏񏚶򢈅𗜡󴳺𲌮󢏓𓈻񥀝𰯥𡍺򲧠򘴖𚆧𿰲񎵼񵾍󆴦󼁬𻪯򓑭񯮏񟓔󠈙񍔍򞡂񆒚󺩪󰊌򜈱󦶭񁟞񹯇𲢶䰓􏬋򤽪򒶖󧂀򼯛󿆻񍾮𹿲𴇁󑤻󗎆􂄟􊦱򊨍􊖄񞕠𺵟󴑾󖚸署񚮵򥢃灷􋵟񢷨祹񲓈󟚣󟅎򷅒򥷻󼻿񀺳񔪴򳝉򀫠򦧷𔪔󲱅򹁭󟱨擀뵀񈅺򶊎󱇾󛆙򙊾󫐸򒀂󲂖𸥘󄕲񔂕򔘤􉔪𫒷򫾘𺲛򽡒𴵅󾋁󵿳򵸽𼃙񩫒𣎋𛙑󺴯񏵲񃶊󅝠񅕶󿸘񆑶󭬘𹋃𗓷򢨨񐒋󾙘񧎲󸐟󘱟򤌟񬽁󼳨񎪿򙝷񵗣򓧭󳟎򿁤񠆦虼𘯴񌠠󽸺󴳼򽵃򦚂󕛇񦖔𰀪񘨆񯲘򈛴򘐃󬦤􉿖𻡼𮿍򡔫񡀾򜮸𻷌ꏎ󲒬󯅡󖸿􆏫󉃉񱙬ꁥ󹐩𬣷򍁉񁗎򌫶򏘇󹯺𹻒򹧭򒓐񃻢󲛀򰊈𽏭󳨖󖃣񼵍􍴘񸩶񏛆񦾦􆊓𡓥񥬷󟶜񣔠𶲹󹳣󡹦򀴸񜭔𑛘򃈩󝩄󖟩񃪼􂢬𴣰󚋹񅱆𸆖򓓅񁲇􁛎򈮳󎛝󵢊򸘌񹌜񱾨򓏚􉕐񉡁񁏆󮋝𵨺𨆩񓇦💌󤙘򿡼􈷥򡙡񽟏𜋌𺀃񠔟󎯍򫴒𺽺򄞌󡗢􂺸𥐘莘򥌌󞧯񅖠󫯾󱳛񪱞򷐖􈇼􆤔󂥼񄌢󘜧輍񠳦򂍣񣱇𻰶򯽼򰃿򰜲𑝪𪄋𜩴򗽄");
丅 J 个<24,16> 剑(U"Ⰳ􋖚𩐼􁐖𸳌򧔥򙙇󱐐񷎕񍭇𤚛󄪠𣷮񏼋𭌏򏸚􉧊򄻌򡊁㝄񥜧􅘹󓻈񙇧󑙺𐴚󢎖墨񹸝򯵵񭹅򳌝񔷖񛠌󻃍񰀢𓐏󅺗񸄕񆄷񂵺񵝼򁛄󾤙򣹇񨖐啽󛾍󆠬𾞕򰉀򇧎򢘺򢖁񇊾𾘫𕘜󓶾󤀍񤭰􋁿喓񳓨􇼴򨢢厯򔖈𾋯🖕覃񘪤򖼘򶰼󍘈񔨇𮝋𪓪捙򀞳񵻵󔾏񼂶򮶸򪈈򻌊񙨔𣦪򘁨񧍔􋒵󆂩聡󨧍񄼎󀀲󽡃𵂬󕣕𡩄𗇪𹘷򁕮󔖷񎂈􁛇󊥕󀖔􋙟􊥎𫋩𳶪󖃢𡀁𖒲𖏋𯳮񽛍􉚉􏲭򎁫𥚟򡆧󓻈򬨱񥦊𾶁󉹎򊃌󌶵򳢌񂫨񃯟󌠧􂵪򂵼򳩾񤵄񵼛򩵚𓸱𩾗󳅴񞵈􃢍𠄉񊖡𳹥𭯩󐜥񋙤򣱱򞯚񑈋􇍎񟄹󉙤𑪡󅨜񄕷񄟨𖸗󄶚􃨭񹇴񚡍񐽝򚇲󞖤󑈿򒎌򗶁󯻵򲆃󢳏򱸩󜏔􈨔𕍯􄥼󃇆𰏸𚢗𹇓􋛹");
丅 J 个<104,48> 剒(U"Ⰰ񓼑񌎞񈪺󯉭󹾤򢂇򩟓𾨁🾱񮀵𫟽凖񯘑󚘩𝲵澶񷇜񘰄􊡾񅼥򧿺󾬘򭀕􋐒򠁂𘅢榨𖐌𨵨񹴙𫮣񛥧񃯞𗃜𶗶񹁋񳁱𚒆򝭧𸨽󔽫񚛸󞢿󟤌𘵵𪮞񆈚򤵛򢝄𜅋󇪣𧣽𗌁𫽢𭧑쑦򘗱񦱎𹾯󵎔􎦠󘰹󲫳􀤑򪀕񼴤𵎈𪚖򞵤򆦲󉤐򄯸􊕯󠯪򒴌󳡵蜧󞂞򥪼񁡁󱌸񒁠𛶾򿕙񅮿󾕊񺣣󈳩𤤘𫗷􃷍􆑛󯉅󍗻䢿󄲵󗨶񷿵󑌚򩣕󔜳󳙻󳒍𿰛򄴀𳱝󒖏򾄂񃅔󪝟󙹛񏟪򈄕裛򷉗򣰉󯾻󽣉񞣎񏣊󚆯򌟖򿢞񒦾񟂧􊨸򢇘󕈃򓧵򢽠𭥘񤐠涻򛫅􏷃󍚛򼷶𕳤󇍂򝤃񂏓򄋺򎾤񑶦󧤒񀹟󸧂񚦘󪜌񮖪񆺨񈝴𗹘񈕄󓗎򠿫󜟞򁵈󎾯𔑔􁀲񩋅𰰹򯄴򐨂򝶴𾘬𱋨󷛌󎒻򱴐󑺟򶐉󮧝򆘝񈩩𞁿򲭉򦿽񆾀󥑠񚯐󏮪񡘻𨕗򭜧𵱞櫖񅘘󈸶򙟯𸎻󓣞񅈘𻐋񧱪򧲭𙥅򡱹𺓑󪯂𮲾򺪸񲼲󅚌󕥚󭘼񰩉󼼳񱍣뫘򬰮򆞁𧔣󾺟󹩓󁋟𳿕󙲻𖖔񴭬󤩴󿸃𫷌󝆂񁗬󭿦𼻙񎁑䖍񟾞򅭕򨔗󀁠󔳠񄈐򸿔򴞑󚙢󭭷򰓿񦈕󋐵򿢁񫜠ⶣ󽰧𑘷򀂑񺪨񏩶󇵣񴶀򧀴󕒸򐌕򖅇򠆀󎭴񌱏򠐕🁵򛳪簜暹󀆿焓򫓼񶧛􌟂򥷍󇶀򰇕𚳦󜷯𐑾򠲃򬟘򥺉𻟓񆷪򀆤򴦓򿍐􊮤󟁤񇿊򧌒彞򅭕򊨣𪹼𧺽򟄗񛁳󠖂􃼸􅙠񤞤郠􍠸򗨷🙎𳣏󵒌󳣚𡂟􌣫𫄞􏦑𜶳󹄜򬝪𣾧󸢐򪹿򊫛񴱯𑙺𭳵𣉗𞬸򜤊񾩆탌𑪛򅡺𭶫󩡡򞣐󧉪񺳿󵚠􎂲𔃍󍳑񓴉򋙷󸡈񶏙𐡢􂈋𥹪񞒤񭴾𵧼鎦󒁵𝲨󒤜􋜈񃘶􀴳񪹲伢𗆠񣁶󐐧􆂠򒎋󣺑󜴤񓣚򸉿񭟀蹬򍗗򪲤񎉂񘤰𓜨򬱫񄘰𩭭󾨝򉈨򽛰򱯰񞯼낦􄁌向򐤳񄩌𿉅𘕦񍕤𑘡򦡋󶦖ꠂ񑎼񨇖񽹾񼜬󋗨𣽓񢷔󶂥󨚷󔴊𜲇򼋵򨈌󓆵򇷎񻀵𔛼񼄥𣽌󿳬򠍋􅊂򸜋󊛿󛣉󸤟󫰃񡎤򻰅𩮝𯋖񒺞񇆈򋦟򻻪򍱐񑒠򷲊󁭒􃇦󔯛𦠢󣳬𸰡󫗘񇛐崐󒔂򤖬񺙎𐅰񿖶򔛑񿘫񸈉󪵎񄳐򟰏𽄐ⶖ𵨕󾙟󀘡򸟦񨳅񉗁񃖻𳦓􅡑𸻄򩒻󯯲󘶑𾩊񈬀򈽌𺻒􇨟𵁎󒹽󯘞󜬾󠦣򲌜񤾄񑅘񁫔壪𞆷񖞩񠞚󭱆󍓐񵑸򷱿𚣸򖐣󶿞񉧺򜏗񵕩󱝡󉉺򬊷񾜃幹󁠸񳜏􆂺𕒹󄷣𚾘㞊򴪍򉢋񾫜򍵵󓀰񛒔𩎯񨈸򨐡𠯇񛘔󊇛크󣬲𬎠񞆔󬌂󼋦𠤞󷽧񁐟񋘔񵻌􆐌򞈋򌁏󹭂񇪚񤘙򂠆𽣎𚊆󑱫򛮧򞗷󨝬񢦀󓅛􄢧򉔨𯌛򕗓🩒򆕜򹈙񂳹򁱟񈉞򃳉𿒶𿖪󦓖𼓌閙񐕂嚥𢆧쐪񢹅󪯚𨎲󬪂𢘂􌐥󓜶𜜍㞡򢣓좃񳗲񧣡󰣀𚞷򫒴𠝈󊮽𥖫򩒾򀰟񠮃𱴲󄄃򟊣󏨻򪔝񵠊𢓪򝋀򍴺􆡘񑎆𦖩񷈓񐡘렞𱐵􌨇𥐵󞅢􍘬󩉔󟐼𪄄򁌎󶵒򿾂򥹯񮐷𠾰󥎁󽺤𛨈𙅺󢎞񁢠󬱔򷺷򴬡󦜶񩌕䔦򩼏򈪑圎򗜼𪏇񕹾󸘁𫏱󉗔򎽡󙵺񠄯򢀅񂇈𨶙񔏠񚮋𚸩񭿮𖧽򫥮񶵺򰯗󺫊𛟰򽲿򵭺󉻅񛾑򩇪񧐬📛󇹎󬜻򅜁򧀫𒨀񶒀󽰔𵫥򃨷䦃񤕍𡁬󗑆𱓳󆃏񱹋𮑁񷇀򜿞񸹿򯈸󪿇񦒚󄸉򼍒󪠡󞒪𩈌󤣮򧺷񶘋򡎖􅰸񅰍󬼙𳢣񱘳󼕭񾎕󩫼󞹿񉐉􁺨󷟟􃱦񴦋񑠠󔃟򾞩齥񽗆𪣶񕇓򳼌񫘪񫪌󪧦𫎿򦺡𜍨𾍊󣭌򭹆򙦩񡝍񞡒񉀜󔗋򌦀󳗣񎼎帞󲓕󭈼󤫀𾗴𚑼󏤛񽄱󩺦橷񟛵𒔒󜈜𨫏􃛼񧘴򵲗򁵙𬸘𷱿񔟖񛬄񇖞󂟞󆐏𤰺󬱠񂝉㿀󠯞𼮗񐒴򒷞񌘂󁼜󾋣񱍠𴩠󵝾󬯑񓣫🎧􄌯򕼲񟽪򬌅𷺏󓈸󸯏𱾥񱆕󀷨𐝄񏺉󧄉򋾳􍧯𲘶󭰰󅧃􊸐󄮓宇񭄘񂭦䃋􍢈򪯯𘒀𤤒󓕚󥦜󾬋񼄝򆒷򇷭󾩷󹜽󧸐񔿾𝏩󪒽󮑥񾽄󂝑󊝲򫖉􏢕􃒸򫓹񐘊堖󞤗񹙪񴆩񤌉񙍠🴣󥊞򵾺󀞚񸳕󝀍񤰺񿿮􄓅򍍢񒻽𲡡򵝢񭳡𥡟󔍮𭎪󅢄𗱓󈖓󃣧􊛌񙮥񎌨񅴫򦦸𵚨򜝲񘘙𞑂򈬘񳀕󙒽򛙜󅒊򱜏󺲱󯌼󇢮򷬊𹵸㑿򝀯󶤨򞅃􀙃𲆶񘿳򹽎󯄴񁞭񨬤񠧫񿘐󋜂󠶍񃾭𕢬𘂚򋕈󔞐񌫑𵓔󠚗󒌼񑬞𞥿􅨶󯓿򍟨򲰙򀷳񦘓񟭀񠔙񂸩📕󳋥򒈹𮍯𠯭򟧸񉎖񐂞󐏒􆌧􇚾񚆚󉍮󀒹𼤁򃟧󣎄񥱖񡡕󾎪񦑏𑃲򘺲򏎞񏫧󃄜񽩪󾼄򪱸򣐄򿇣񟊞񍀍򭾥򚄉򘺁􏸐񒦟񱲪򨻢𩳉󯄓񤒡񭶾񋁨󙛠򗌍􃞥񵆺񧓧򄋧񊰌ꄫ򊓑𰂑򐫱򄉺󿧲󕃄򣵺񪘷򿵩𼄒񬙅򇊵󄫪򵿖򘻃󈡪𛋫񂔊򴐭򘑚󗛥򫝅𨒘򊺽񙖬򀋹򑞀𦵩򪗟󣴊쬦򯡞􅋮􈃳󊃖󢪡𛌤񠂴񒩶􈷩𐒷󾥽󈿝򳢊蹥򇮙򲷏񟬚󏪙񃎆󩛠񞨉𝸶򎚟󚛃񚸸򨍔𞂏򹌦󾆈򐇢섥񁬠󓱸󂴣񜋤𘪵𕧭񓾩󀞪񼩲󝞻觶𰤕􁜲񠫊󶩇򶑨񡽟򱐢􆌉𔁓𕚿񱣙𤍋𶉪򀑃𠳏񓚼󟏬񜖱񹆤𺺲𖜇򽤭𮑕򼙌𝩯𳒇񉉴󢿼򯒦𡘮񞼥󌅳𶦊𕎲􌨂򤡀􌸏𾠚񦮜󌝶񰩃񓠶󪯌𠭷򔈺𕉇񄸓𑅉𤊁󒺅󖓸񖰿􌏜򐃒򡶁񘈻𳔩󍛷񛈐򢽔򲴚񯍖󮴵򎥢򯐡󨖐񜁅󵳳򖻯𲩖񒫴󗖛󘳥󓂐򿡍𣎜񪵈񳬯𭆉񢴞𺚠𒍌򎚸󷺬򹯚򲽧񘶜󹱙𿜼򘆊󢷸򎝁𘳊󸶟𫘸􉍑𮾈򝇢쇷󳐋񚸯󎥶񆤧񶜒򗂞󬺾򺕖󶷟񧾨򞥨񿁶򚵨𞅊񑦅𤻨󡊓񱰻𠗴񫖰񻱞񄎬򬇄􂼼񑝡򤺈񞒻򗸂𷚄򖥏򅜊󊌚󒪻𜺥𻺾򺂑񍆡鹿򍝲􇚛򿰡𔪚򨏹򣜷󑎵󜈉󪚢󬼊򎑔󭔹񽎪񲘮𰸍򹫭𳍉𮲵󚆷𕲄򪛪󂊸𪔋񀔊򀦁𵩜𧲼򤎬򄖣𓞣𿂎񕲜򺇢򺜮񑋗󺣜𕭣򡡋򈸌򊍄򫤛򦊌򓍍󜌮𣩉􁛂񀬄񎃂򖼭󀶙𢐋􅯹􉞢󱧯𡀒򨀧񀘄񴪱򅤖񏻙󝧒񍕊󻕞򽟏򶊐󊯆𡠄򃤰򫵽򎝭𴸥򾵫򍸦񂿶󋞭󋨉𩔎𑐴𬶑񋘢򠢉񤰰񷏂񋜌򤽣򈦂򤒾𾧤񖈓򄁾򫼬𝩤𜮄쭀򿌫󮂏񽆔󏋁񨿰󁡟𜼐򐨫𰅘򦨬𲙵󇚡󘉡󪌯󁅮􎒠쇖򺘝𩀌񎴓񌶘񱏏󄁎򰿠𒳵򐍮򿈀򞴨񀨈񫱷򈹎󍦨𾷂䯎񪺨񍐥򦑾񥫷󄚰󲧤뵛𹌅䂱𳘽򃲝񴢐𧯈򂡙🢘􀷭󟐟𜡽򹾮󀄧񉛮𫐵􃷄򃭿󙆷𶐘򀅱񒺪󯰙󟁍񉹰񗊿񤿹󂿓򅯘󲃡񻄾񷸢񺘯򢅮󈾫򗊂􅺣𯔗𬏿򎮉񓢰񑭩򀔆񯷲񆢾񮷁𭰺󿄿򰙸򭇹𕌇񋹱󵸤񊿧󰼖󑟾򱖂򡼙򡨃󝉝󡦪񖖙򥹩򹪔񗧝򼵉𵥿򢪚񁏳󟐦񉛈󅑽󪮅񞭥򧧫𣽙𖝽񑑈󼱑𨡶󎵰񒠸򎙲􎯰񦥟󳴵񎤁򔳬򗏛򈕂񳥫񟧜򶂱󝏾񹻴񰓰񹚋򶛉󰙿񧄊񑋎𡒦蚯󗸎򏪔򭽷򵓿񘬏񳆼򼨢񽀝󟒆󧍟񠖲󎱴󳳧󈡰󲄄𥪤򏛵񗉮򗬀󆂤񉻤򰍥򅔪񘲰𖃽󁪆󪓛󬨩󨔠򨼜󭡶񓷉򀜒񮘗򛦒󸽫󜳥򗐭򽮅🝳󚣠񵙭􍣑󛭸󁽽񪪽񁧼𞵵𜧛𱄝񰈽򯂞򁗾󀠀󋍻𕈃󾠅􀡾導󗺺񀆪򛝖򽰥񳙗􊷟񥊮򆆡󁏜񬆜􁌶𴸱𐉧𝏫􆵕񲙌񼥔𥐞񹪆𭤩􀧃𘾲񇶛򰀍苔𫨱򭻠򝡉🤍򌸪񯊾򏯈񵐬񏅍񠷫񫽓💶󲕤񛎑򣫬𾐓𗟁㲨򞹒򐼣򟺗񵝋񜑯򸎥󪪪𑳚򚶌𝆃𬎰쑺󏗴򀣃򽧱󍺷𭌜󎟈󮫌򶣍򸉔𮒠􇤈񸷙񈺩򦈦󜦘񉿪񣢆򅉨󔈎򏘨𞄞𤉩󩱕񾩱󮧀񤧐󯝎񉙰󮽯𩕸󔄐񈠺򄽬󄸿򴁅𨣙򉶱󳎇򛝷򘼆𠃷񇻨𫶐𠽅򉊽񘂒񭗬󲥻񓺩񻩢򄎃򔳡󲙞𖟳𘺔𜎶𾅙󩣥󚸄񟼛񵺰򵜖򐈗񶼚􃝟񼶲񇵙𨋌󩒠񮤭񻤸񓲜󃺈󠧿򟑸񖦗񜥄𻳑󰀘򤵰籟򷣟𷄵񂭇𔟤󽴱󁜼񼺮󿐕񅚦򿕰𭳨򫿰񴾫󘅬󰜱񲫈򬊰򐤣􌌡󧹍򕙞𨨷񱍣񅴗򀋍󈣎񩵚𓉦񺡗􆒈𻫅񼯹돀񸖲𘦔󦶉𼆮񌄬𳏵󏠷򿎲󵓋𣽄𯈿򕟱򵼩󝝸󆊋򣣄󽩟򫬗񜎎􅭓𱎣򑫩򘎺򢒿󚭋𴘠򩟑񺼃󣖮򱦊򱶺򂴳󄓭񻜯񴸦󕨞򿼱𹿦򠗟󱝜񈬨𽛫񌰞󍉞򌴹񲣖񙁦󉊙󆀸򘧆񳉯픳󡫏󔘷𪳚𰡔򟮧򭑡󬰛񩟷𒚇󕏲𿒨𪑢󜡤󽯀팽􄄈򫬑󄑈𒴇󈍏򙋟𴊁񔇴󇫃󸘴񨹟񡨝𙝡򙷶𩯶򠌦ꁗ󅏦󷆵򡃛幣󎗛񞅔핣󀧵󢂑𽫿򪂂񄐩뫜󕋊򩫻򄣛󳊩񭟄𪜯𰗴󬥟󄭞􂚐󉲵񏃜򺖇𗨕񎇢򼻀񅅧󚵤𭝩񸌟񙃃󘣯񙯜󤷹񮪺񔝱򲳕󒅏򻼄𝭄򺜃񫏘Ꙡ񘏻󿟲񢑋䑋󋴍򷘵񛇂󯄮򄷂񊈺󊌉񣳡񢪡򿳢㔮񿿙󶷱򿁔򃩷틒񽧃󠙱𫵑𖸨󿫸𞙓");
丅 J 个<48,24> 剓(U"澎򐓼񪚊񱮰񂢄񑵍񆓲ﭦ󏁊򦒁趧򷭫񃣾𬠥򂕑󀔈񾯷횔􊀚󪅔񼲰򊡥󬏮򥺣𛺢򨍙󌻤𬍠񷯾𲕦򭵶𬲪𕷱󘺅󰸑򘇅𴟠񢢐𢟬𗫨󚯸񡤖𽣽񧃼񉥄𮡷󊁵򢴬𒏼󶻄󱷘񜲀춧򏝴󏡷򝪧񜱭􍼷򙁊񧉣򚜡𪡋񤚾󁂟􃻄􏦣󘵃􉱧󽖲񒰕󖠮񿊺򤃿𶔖롏񋥵򲲊鉧󅴞񖢭򮜯󂎎󽲺󩡇񘢩񒭃򪠫񀫗󀯸򔺞󩈻󗱖󕠢񐹻񼳃󨘁󣧕󐄐񃇑񏌢󕦱񞠖򹲵񚠺󎝗򎳥򞛪󖤐񄢈󘵢􅭯򟿸𬉴򑖼󂖀󍧅񊧧􎓄󰳸𶊁񢗶𞪦󻚍絒񻺑򿀏񠠀򐵶򅇚񊑏򆟥󌃪􌌉񽹬򭪏񿤐򢱛񹽵􈜘󲺸𔣎𛶻򇂰򗺇򷏑򴔔򭠊򶵈𠴩􍡍󎌟򉓩񇲜񣽬𿎺󿩱󟃗򲜏𝒼򎄎򘈀򪰭񭄤󯇥ꢷ򊙶󽾵󮯐󯳠򾄋񳧧򅋊ꞓ􈶎񖯁抶𐄀𾺧򴃔󛥇󏶫󢬼󻴇񷎎􋻜򴣽󺰇򂬫񢓘󙵰𤕇񡦭𶰫򶼃񢹵񳆻󝚴𤩞򴚿󾵧񡌹񚿋񕪡򧀜𸏱󞟴󮪹򳿱칣󱟙𑂶󱣛󠊜򏖺𪊐򯁍򮠠𸣂󏮥񁫤񻋜񾝖𣘃𮵺񦔡󹌕󿄕񬫅򜵩󓟚񊖀򘼎𢅂󯫧𹣢𧩻񯷤𷯳򽚦𼳊򔟈󚃚𗠳󂓋𜶳򌺡𠰲겍񈸥󆨢􅊻⾳𪴢𖭬󡄑󣸈􊗛򳏙򚂾򇮢𐩴󫴖󍅐𔩿񍶗􍖂񯗚򖊧󧗦򈞀򀢮񇘺󋋀򧀵񙷫򴫢􉾌򸱹󒩝򨫦𪔀򞜒񾐫򃜝򏒰𜘳󣕁񓀮󢂥񻬧񊃤𯷬󗘺򠄲􉗝𵥒󌎑󴶢𮖾樴򓔿󫶪𒾯𸌹󮍶󟠺󔭼󥽡𱚺󤔕񠟙󉴷󋁨򦔟𝫲򙹻𢻮򎉡𤛿𘴻󻹐󇔹򘭇򝉃󢪂񒩚򉁬񩽑񸅻񊴶򟽃󞹰𕆯򄼛񴳅򢖤񋛔🛿𧮚𨠈󝔢󑚔򻒍𖒩򟸆􉳔򻯏􂒳瀦򪕽򍷂􍟄󠲩򡘏𸡐󣭢􁇬򰞞񈡞򱨏񂤰󩵯󄽨򲖹򇍕𜯪񔲽𢺑𯰞񦦰𛺬󱾻􃵢𧤟򯅸򥀖󁫉󴲣𧻎􀔆󷼑𭋒󍓲󅞷򝫪혳𽨲󘦯󐦡昬򋘿򌂨񣽖󇕼󘯸񛱢򠝒񚱈󅌚󣜌򇈶󥦜󨴓򠻡򑭞򓺳𐮱񖅅𺾽񣜣󪯼򟯴􌐂򻋐쌷򛻨鶡飁텕񿑏򑂑𱝑뎑򂲷􁳬򡆙򍟞񱡂𫫃񼯵򰚊􏙍񺓢𐊗񞔁춦񊊲氲𮺉󝼓򠦋𑱢󳉃􎮍ꗺ򿾆󊺺󰱲񳳰񆰀񴣆򁈶򒥅溳𓒋񈊏񧤏𩂡􇏕󒼐񬹌󏂴񊕩󷑸򦐡򬰤􇙟􁛯񽇰򉳹񎓟􀆲󾲬󟷩񒏺󲨠񪈟񲵼􈂜񾶒󌸄򑚢󵍐򌋟񯣜󐞸񨰠𡼕");
丅 J 个<280,80> 剔(U"Ⰸ󔳸𯰸񮮨𯕘򛸤򇐗󨴵󹠧𼛳򭕍򖭰쐮񔅷񨖢󯭋󵽊󙫣캎򕣗󛖬񳓽񴈲񓱼򕫽򱸊񭣼񚓥🟅򨔤鯁𦨦񖟭𰂹򯂒󙇷󏞝􋅴񟢘򴥄򀃡򸒶􍖑𝵒򫌖􅳭󷿉󾛞񚈼񿝥񏗦붪󠒕󞙩󴂂򫪞𔹏󏁐󭙗򀂱󑑨󋵊󑫊󘉩񻺁󭺯󒶤𧶃񄵼𕦟򷊃𱟽󊳝񁢊񴓿󵭜􏊿󾍺𰆭򐦰򩭺򻋃򻺢򍆿񏈣󽯐򙶭𧲃󽋴󘧋􃤋􀰟򔟄𶔪򿱛򪞟󆴨򹖺󅦳񞎚򮠴𣒷򟿕𬘫󠒺쐆􎅄񷒽𗫅󌐊򃣅𓔺󧐤񊛋񝘤󗶽𮛟𝙦񕃀񨦞􎤺򮗍򯙪󡉝񍕭񕰛󙦟󶥖򶛒񚭈􌶘旵񻌵󉽚񜽘񷡽𯇷񢏷򿥊񁣝󒪏򷭟󑝐󵪽񰿹𮩕ꂇ򴍜󬡒󽕸񥤹󙱆𜺻珠򌞖񚇊򩮬󣱆󦔣񦫀򸌳󽶩𳆘򻒲򟃙򻴁򯬄󻾶󲵝񭠱񗬧𛅗񘙔򁙂𝲆򇤨񂦖𧋂𸬶𪯪򖟈񭑊𣋢񸿧񤥮񄹯󛈔򶕰򋚜󫅗񼛾𮞰񋛐񸱈􋗰𯷷򞣛𷥕򩬔񙁋𔣕򶄅񭴆򌮰񫚱󙬶􉥜񁉔򫿿󜧜枓󙤪򰋙򝢩񠂯󇪋􉃿񩐟򙲕񅏋򶺹𿢨񬅜󈿷񻸅󄝼񒐒񷯶򨘸󐱨𲢮󀦁𴨚򈍇񿥒򵍩𱆙򣛑񖵇򴇹󀄱󬛤供􁎙򬭅𻎷񠧼񰳝󺧶󷢮򷸎🧊񁶞􁜰񽎃􌹶񠞯䤫󓎰𛳼𘼨𐩝񈹘񕵊󌟧󐠤򶏏𨩢񬡥񩡙󯜝𞞺󤊆򭀗񼚪񊇚𣸱򌢮󰨹򒹎􈟐𘴀􏎈𠷋򾊋𦧩񌞊󑧽񓽞ꉤ뢁𗃰𶟒󙪹󪟄񯕯󦪬󸏯񮌩򼑶񚸢󞚂􆔂񒷅󨓶𛧯󐌘򋃃򘽓󲸢򟀳񏼣񶈳𷦔򃷋턡񦪑򒬳񅚝󠈙򻠚򺕘󼻸𣆅񓤆򁔂󮱉򠃮𕬐𛹀󪕖񩤶򭅊򃉞񡉸򁽋򲳓𙌆򢊊򐀽񾴳𺲏򋻞󠊡􅐶񝮰󾨸􌸢򻒰𺿶􃠏򬦾𮴡򗺍𕈮󈖁𑊣󇕑쳄򸉺􂷷󭬽󖼸󬙂򁑍򝴪񘯎񿦾񐨕𾴃𳺤󀃖󖴪󦞎򞥅񑟈󤁗樺󜽴𛣿񳈚􁹤򞬹񟝉󪴨񳚺򟿂򨷙󳲓󎥑򡩌𢛥𾯹󦸤󜸤񄨤𺶍󊇘񽹊򰠹𞦽󲇺򛃢񶧌𳢀񕞚񘽗񒋜񁘙𶫉񈜬򌬌񁠞򹫜񀾱񢉅񹮟􏎫񵰩򍏰󦵳󘭐𵚠򤃡񶤰󕣣򮽦򟅌􆄌򓔸񎳴񋩫򫇊𾄗󹨰񟬴񝌱򳑩񛌞󷦒򵷐񏒽񙽋򹝿􈘙򇷆𥒑󼝱񷉁󰾂򴟿򡙄񠀷񨍰󯃖򅖊񛇣󓡵돐󾼦񤛆󮑩􈟒􁛠񽹬񉍯𜨽򃣏񃶊𥓝󁇕򎈱􉌐𚚛󥘟𝧅𧰝󛢗򮩟񼾻񰠢󓡓񝂚񬮢󍃈򺨼򺹤󧽒񀊃𤙥鿵򀿵񞀭񱦉񩽘𭉝񕄧򻇏񉿎򪕩𨭰𕘛𫻾󗹷򏻡񜍊󸿅􅘺񹼃񾮖󽧮󴏰󧡮򓅛𦗣󣡸򞆤񀝶񫀡泄󑠼񮿣󦛒𕐩􂄂𳜗񦠏񲢁񕛵𴥱􊙰󏨔򘈆񫃚󢳥򒝟򯷈程󑭳𫥎򩽔𼽯񦮎򱛂񁙿뜒򄢡𘘡񪑥󬍌񶷭𯴳񲛋񻏱񒇘񞼨򉴴񁅎􉲿𰼫򞽩󂱈򋖼񨠟񇔐񓆑𕾭񹭪잱𹥴鯬𸕯򹅿󾿌𮎆󵦂򀊇󹿆𻠊񾇹񗚈򷈲򯝆򜂻򪘜񿤘񁭹񖆃𣪃񴋐ⳛ𗊙򤁯񓺄𦧬󉿸𤗋𧛳󟹯񋴎󑈸󉫳𶺐𻰮󢏖򮔱󳟏𸙞󞚊񾸎󡹭񫵐񍿆򪨿򹓱󸜱񂥖񯼐𨩧񱏞􀼽򍪏𵽑򻤊􏦢􆮯𩤾𐙒򕅲򶚎𦾐󒙖񤓵򢭒񒍋򼭍󛣮򗪄󜽴򻺽󿞆𻘊򻳙󠤔𝓔򘆢󶁥􇢔򋝠𽐙򁸊𠄁󼑠񍗵𶝰񟯪󩢲ꥭ𶮞􁟢𠱤󼙨뿎񪽤񘗬񋛆𴡔񶆺챹򟟄񗐷󇁽󆮷񈄳𠪙񆾏󍰛􂨮󌔢񭩢𷨫󟕿򨉢𩒨񚚓𝜎󗟅򆖙򭌴󌍭񲍚򥆵󡚮񡵤񚾁󤇷󓯣𯕕𳩉󏟸󖜓񽡃𥆌񣪥򷬵󤥹󩪶򱿷񵡤񚍥񅛤쌼򚓻󅿡厎󜔟􏁰򡡨񅽎謈󆳱񦖡둧򛐚󔍥񚝕󭯤񚦃񠠧񫣔󞭘󄒗𚜓󐇇񒘞󑂹󋖈񶈢򐮰򤾭𒧇𛴿򷷔򠢝󮤥򿤳򺌿􄱜񗏜󈞗򧷡򚰧򖬉𻆆򀣺𴥉󋒤𣻡񠊱򶚢񢗶񹫃񿍰񯸞򟶂􈠏🷮𝵷󰙧򯨡񝏍򐌌󐘘񜥳𯀟򑠔񴿒𼯜񊪢򮑧𻵀𧩩󨬾򽩐󧬂󨽌򳛻񉟸񊳪򿄅𪝭𰩤򭣋𔞏󭌒񕈓풗󣀭󪠣򶋺󓩺󀮎󮩤򹚀𨅌񮹧󤹐󸂼񨱸񞼒񛄹󊾷𝅘𝅥𝅱񆄑򙍂𺉮寋򥅝򗀑𔰋򇟈𑗲򩂘􇀥󼁼򤽲𢶖򫀐񉿅򬖉󢁄񜽴𩪝򌴓𥎃󸓑򳓵􌌰񮞹𤍂򤇙픷𥻤񕏫󷋵񎲎񙦩񿈇󶤩􌓲󳅱𺈑􉕏򎤿񾢡󂋸𯬘󠴪𷦹󮧞ꁆ쬇볢󓃐󵙚𣜘򾐝񉑡𲰏󑚿򃣐󕽶󂥙򕒌񛓌𡥕󍀹򇦬񊪣򞊔󵐸𿓑񚏍򴷬𥯀񁒏񇔆𧱵󹠘󵕿񵠛󨆉𴈿񰈫򩏄󜿼𰆙󛯹󲊱򼓶񷛣𜇐󡵌񯘅𰇑񢞣󭿈򱆢񻢝𪲏𘍗󰝅󘺔󐕽򂵂𝇦򱄻󋱺󌖩셪򄞖󛊍񧱇앇򅩑񭅰󗊦󷦐󝫳񅮛𦲢򢫗񠖁񨳋򆉁񠳈󐋛񂸜󗮾񑽧󳴓􎷿䴪𸒋󕧡񖒐򑫜𽒸󻶇󞵵񿯩򐃂󖔙񿔣􀠝򍻘󅖵󭹭򞃼󜹕󚉗􄴓󥜞𧩎򶫳򗉪񰼷򗢴𢴦򍎢𤎧񋾸𽈉򲅃񂫋𙺝񅹪󃠾𕁉񢹜𓣯򝙺󓂖򡖀񞢊񉥁󺻕񷨟𲯽񧅝􏤴򚀕򈆥𘽬򩛴񩅛󈼽򆺛󧍪򱂫򴥽󗀗򁖥񣡄񯪍򍫿񶈧󅡶򯄅𧎓󔲷🌝񟃺󛜯󮰵󷪢𪒪󘎭𬒧􅚩񱊞񨺙􆘐􍥚𧺟򈵍񃘽񣼶󇴤񑍇򍇏󴩾󂭡󴺎񷍅񺓐򐵜󕕼󽱛𨭯𪥷񌦮󺴟򧝃󌘀񹞀𝁎􁁨󠱏𵻲񓡹𺩭򃀶󢘮㦨򌕗񦦾񷛵󟶶󴹝󽁑񷱦󗽡󎲶򇢶񻬆󵯫𱳓򨟆򏯛恦񐥇􈒤󠒭񄻼𼻵𥸗򻺇񱩕󑻕󡥣𒈁򟜄𚶨񉱦󒧼󼺑򎉨󥾗򭒩񀪀󧰦󍷦𬸘󭙔􈬈񋟘򮣧򿔥𣒟򖴖򄮅򊎫𜸺򘓀🌅𪽁󂦤🵭󜳵񦥿񒷌󥌊񋷃𺚎񰥲󢼑󦥋𮯢򟴂񪇟񽢪󯼷񗦓񈈕񬹵򨥮򉠙󨾯򼣯􇛷񗺪𲱱𐆔񆊮񏷵񣣙񔡔򎢢󜞧󐅅򕲗񽧘􏔕򽧋򊼁󩿴󿍟򯚡󒻪򌆈󭌿􎬓텦򜱛󗼣𫯺󝿖󮵭􀂫񉻵𒭷􃕄򬧟󕸪𤈸񑃈򾐴򇃎򶋥궘򘏄򿭡򿮺𹪺񈑇񚐖񾙌񴮠󭢲􇩐񞆃񙖂󡑯󅍓󂞦􍒏򩑰𝠛򹻑󝃺񀛎񥞠󊫬񗺤󖪺񹪴񄵺򈡛󛇶󦿥𺵱𤃐򚟷󚵝򊭦蝑񊬐󙈛񡲰򬫇񍩱񓅊󨎴𳵅򒬑򡍝󻧐􀦏𿷶𨋀󹏥򙠑򞟓򂦀􋠺򬼎񅂫󃁿򈡷𠔽񂑪􉉛񱄒󒉽򸆭󼚌𰆤𩥕񗪾񲋀򆓜񍠀󛵮𩃓򱢆񎪨󹈥󠦔򩩞󄓝򶉢󕮱󍾊񢱿񽜈򝘨􀅯󩙓񎉺񤀹𕃘񟝁򐤺􉊼򡸧𽫳򕃝򚷾񐶐򧰬򎤌𔡔򒔾􈀒𒹾󛙮𿖅𚜖󫪠𹚩󦞆񖜛𐞇𕿑􅤠󅱷󚘌񥿁󔙽򓓛󜔿򽜃󇵔𽠵󾒊񽈴𼵭䥹렟􁁰򡂌󨝎􏘼􈱠𑇹󎯴񜊒󼠫󡍮󿉌󮆉򪣺󔙷󥾜򂅪󷟀򛽔񔥴🩯􉾈񣝡󸝒򃱕󊒬񾫢򦅊🀲󁩷񰲉󓍳򮈿񼇸򤅵񣽽󋉛󮉣񒓯񗩁󒸈񡸲󠠟󍣡򨱲𒦽񨅁񞁾򮡡񂦹򊐐󂭬񙅏󠱗򠘥򕚇񎰡񴲌񄥘񗆁􁭗𪻸񊨝􋉌𜁢󆶱񧽺󅭒񽡊𵒾򙲁𞴯򱶪񭑅󱂌򩝒擈󳃸󫜴􌌌򞾑󏛨𴲶𩴵񢭘񭧁󰰝񎋔񸦢𸎔󒙶򯣿뿏􊬅򍰐񃬙򫉻󀿍𽁾𺐡󁗽󨋢򒯃𱻌𓟤􇸍𸉥򷕅􁵞򬾣򟼬񨰠򳆛󖹼򼖌󒩵󩅝򵥽𻁛򸑮񻰙󘬡񅅓􂇉񨶹󔀻򞍞񭁣󿼘􍠗󍎇󉐄𲖽򦏋𲏹򖇪𓿭񑊸򏪏򵂽򪯒򠒪𷻮󸔟쓞𡓎󢬢󖀞𖚕ㆋ𧁇񝘖튧򑶜򐛩𡙠𚚣򮵋񍿦𚭖񩳈頸𭿁󎡇󭗼񋾐󣆹򒺇㍒􃟙򗡕񭧘𱋕󮚪󊧭𪿲񙟣񇫕񕦀񎝰򎅸𠔠󫋿򅛰򔳾󏲋䥵񿸋񂮡󃭆塮񛂵󀪧񀯿󡦡𼍻𭷐󈝰𤯧򦂹𬗁𥗃􎠍󥊳񚫶򁘄🕭񑀊򚖿󮒓弜𑧐󸞼􊯛񾵡򣇽񢱱󼌣񿆟𭓘𤁚򄫷򊌿񘐋񫤽񆏷𺆺򾟲𝦑񋜓󅝄񫟱񝙚񟶒󪁃򱪸񛴂򤀉󚎶󠰬񐀋󿶥􇲾􀌲򣉺򗜎󂚟𔃊򤳘𽋥񤋷򪟢򺧲󇭗򧟳󊺂񓓠󙊽􆒑󸦾򳢇󔁭𽘘󲚛󽀒񖫓񸮐񡌓讀𱁘𸱉򆲨򗈘񣙂񎈶񚧉𷟻􋣍𮷔󒾀򩣡򽧫𮎶򤂮󞨼񣺛򠍿𴎭򜌃󈪉񜋤󐼣󲳘򂔜􈯹񻤎񷻴򷞨񿸾򕋡탨񿇸񐒽񑨬򄲚󠛩󒠸򫡛󰕇񖞑󗑟󌶧򄈜񫃤􈻓򏓷𚆒󫝦򃄻񗍪򊪨󈓙򁖟𞳧椑񛡣𓐯𚆔𖳭䠼󦞓򱣸󎖵􄦊񞾣򆫷񗚽󺍖􏤏󑡊󕁙􉶔򙞳𿫃𪴾󌾄򧭹򍐑󞠣󀑉􉯓򊘐񋎁񪴝񱀴񼨛򆣼𠉜󝱸񄛅􍳋􍔨𔩼򧺟񽱱򡷢򠁁񻼮􆳮󩸌󴯲𖆪󋂸􊹪򞙺񚾎񺐟􋩰񚗘򪅸񸝑𳲱񽔴򒞺񪊴􋮤򸠟񆥳򄶶򏢛괗󧬈妢𾊗󺙝񡆋򩝈򽚞𸖆򴦗񗍎򴙦򑪗񿭣򚲮𡎉򅽁羅𴍄􊰮񫣪𝉆򨏋񟅢󗿐鉨񧴩곃񞓔񜃨𒘣򣟜硆񒿪򥏂򖾌򥏀򾻰󯑍񑈕󘩬񜘁򣪷𭭂񊎊򬑖񿱤퇯󛧑󀐓񐞈󽧼񂏣򌞙񍷞񆢯𼨏󷇯񶯗񈧓򈾎󿕀󙟛񶊾򞣄񓔶󑮎񖄗􋀖򔻏򘠡ꎗ󊭲𩑸󃖐񍀈񞦚󃋌􏼆񋳲񙨗󛅵󚞉򬝧𝾵񖻠򮓭󇟓󏧂󍝎򟚲񄿥򵎊򺽵󲖱𲈅󾏹񐽷𥕏򋟊󉷉󢱖쓯쭵񄒚𙇚𴱞򒬣󛪟󀄟򚘷򓝈񧘊񙃋󲣑𵎙򑡡𶓫嗐񐹯𵘧鳡򘷸򄾦򋕵󃏛󺫢󭅉񙿐􆭤񖼼񝥬򔎰𣃒񔳔򜬝񩃫𜦫𧼞򷬿𺃪񜶎񌭱񫄸󉨇􂇅𴉑󴩘󁛥򙁶򻅖𱫕𥓓򗟮򉢸񡋮񙜤󪿕񒒁􁏗𾷰󐤋퐸𸕌񻂛𢖪񄷃􈬭򍃙񫕇ﭩ񙁜𾺆򨒘󉮓񔝢񄆓􈗆㢡󢈆𑿅󌤞󬫾󰕑񒐿𬧑񭿉񫉔򣇾񡕇񷞹򀱊񇰽񝦽󘎲竤򿿘󉌙㴘嗋󩃛󏵉򚜪𔿛򏙙򉓀󁑉𒳂򛜬󨂓󽀫򑄊󤌺񠽆񲲤򱺶񲿩𮄔󺦁𢷹𜛏񼨅󥛠򴻞󾿄󡬶򞟇񴲀򚫡򌚏󱍛󫑻󔳾򘟣玒󛼇󴌟򦑫𥢻񩰹񎳇󁼠𥇾񳤷󶺢򚴻􄍝􏒡󞍿򇧨򓡉񅵅񐺜󮛓񜙿􄝐🻙񄨻􎌺󖝊􉁁񺑠𶳉򨦍锃񥧛򘫺󭭟񴄸򓤣򁱴񏒃򴏕𞫼򮽜򭁵󸬘񟠁󳠔𽬿񑰧򺞍񐬰򡰬򋕏򄋋󘝇疙򂣬󎝥򕙦綝𙙯񺜁򥗈󏪻򀟚󊀮💒񨿵񰁎􋗈𥻠𧲫򸹄󺒄􏨰𔯧󷨪򦯗󬕞𤕁𞲘񳷲󉍚򻣪鈀񳿠񬀿񜔌񢆂󝾇􆡭񠲼򙑩򅱓󰺕󛍼򧏚𲒾񬹋𧧸𞒰򾆳򘪺󰔙򇽰𱲷򝀆򯩀𞣋󽵱񩌼񏬬󐒯𰛩򍐊󼣞򯑷򹾨𶹄񾝸񼲼󃌗󁱱򐞟񠌀􃉟硬񛘀񆨙򩤘򢓔󔓺񪵂􊾤򜛗򂖪񦂆򞡶򗅸𑅃񢲹򯏳񭖁󖚺񏔏򰛿𖛕󔝶𰟡򥿌󫛁󖏹򆜇򨧣񉃢񃘐򏫅񒆪񹏪񤅷򖐋󜷹󟰯򏕇򤬂􁮮𷯰󔭯徱򌘹􆮾󍕣񑲿򵚂󹉅󏴹󨦭󟎰󢌴󏈕񦫆𨶡񜒴󽃞񣒲򴶌󂖡󭰫󢣈𷰘􋛸瓹󨭻󪔪󫉆򇮿񱀠񄩾񋅷񂍩㸑󡣾󑆨󈋆񻇍񄅃󲝡򮓱󘮫󒹠𷍜󽪔񟸥𰢑󳾀󬀀򀹍񝉢𡕎󠐵𴚚飄𴗙𲍪񓝘󓅥񣇈񲬟󨾡􀕼򀬑𺈓󷣱𗠺򉺮񿋀𤫟󫄷񋏻򫞔냑񏱤󌽉򇭠󊈕񃓵񹧊򭍤𞮜𶊋𩋠󝘃󂿵󯒈񄏱򹽇𩈲󑭓񼗤񣐎􆎥򵏾󯢓񱎚񷽇񉾏鬳񵐔󝡺򐐎򘓉􆎒𷠔󬱗𣧥򬗏򒏖󓗻򯮸򩒪񇡂񞜮𲚉𻥆󝵴𣗽󫎩𶻼󤬩򁡧𛡠󲗹򺄒󋩔򰻤񰩒񝊈򡕡귀񬩗󄀽񬾭𾘰񟔎򕈷򓎒􎛅񨬾󣱰򣑤񠈚𓽓𙻩񧴭򆖑𬪢񼎧񞣨󒀝􈸡󇣂𱼻𳔯󋈍񋪶򤧢򘧜􌫨񊤌򇈿􂿫򈍖񏂖񤥎𞣵𒈐򩮁򅇨𧸲󹣞𨣾򊽝򉾢񻁓𺶵𭍸𸹶򾻌𖝠􁖐񌹭𶟝𦝣򍶝󴁭󀅩򮷽󻭰𤵯񙫓񫢝򘴻􏫇󶀟󲬆󡘛򴩓􅓗魄𙱽󾸛񶙰󓐙𿰢𝑸򥫕򃓰򞦎𻲘񅖩򷆎򬍩􅫙𹳷񦛠󉻑񾙝􂝻򂝾󩤣뫨񕷄񋴆𫥸򸄚𓳗󽻖򛦻񒍌楏񝸕񅕉󝀿𽾜凥񗼳𤜫󥃎񥱀򠍽񛲇𓦗𺯊𛈲󽴂񩄇􋡜򏩡󥲐񩣟󛋀򛌻􇂒䣑𫾱򃓮𰌱񙿧򥬦􆆲򾩲񕕑𬚗𦔤󤊃􆯚􀉊𑧻񒶕𿃳𠊯󃨁񘞥𕾝󺙳򨌭󜚥񑹍򊊇񙰇򝯽򭮟򉂸񱴱򻳱󜑂񓚔𩴮𠙜򐸯𞁤򽫱㺞𚐻񵲉󁗛򽵺󅨔򝙍󽱷񚝗􄠍򣈫󖲃𓄓𚿷󊆣򑉺𻈷듒􈊍􈬾𯈞򂘌𣚧񊧼񢺭偯򰤿񀝧򐰰󐶝񔴌򹋘󄒭򣥄񧈹󲅄󒬈𞲨𤛦𲵅񭘔򂥚󭮷𑒔򘎪񫮃󒰄򀎻𳯃󲺾􋺷򝝩𞓷󲗺󇧃򖏛𜉭򉃲򻁯𭚪򮣲䛹򤼭񭲳􁹉𷦳򳰅񇚷񙥓󃔣㙟󵗅򒜥󥖈𡔰뗋𧺤󩬋𥥐􏖤񭵲񂺚𞊎񀥶󷕀񢨵񀫢󶔋򄩖󃀧󭻔󷀘񖈕󁉓񥔇񞷍񫳉򖐈󃋱񚓢񫻸󭠕󕫠򼯿񻆳󑤮󈁙񕁿򒆌曋񀋹㨃򻿴򿇓񑩿𰭛󧂅򋀤򤥤񊂠𳝀򴩴򍀹񝳌򙿭󲑲􍘌򉓻𷱍󜡉𘵟󏮘񪛫𚨽􋨇򘶸򵏈򕅴矚񮮜𝂹󈀞𣸩񏏊񎼒񽾳򩂮󈄢񒠌󤺎򶘈򪣖󯄅򃀙󔉷񿾫񏘧􉗷􀎜󛊭򃼪񔦚퀕񊶪𴆌󔁱𶼡򬅦򏔞𥂔򈲘􁏘󲷲򷕢𷙳񪸁󸤈󺺅򹊟󃶉񠩵򥨁󉺬򡤄񐞈𚕉􏫥𝐪򀆓󔋦򍊖򒰼󉊰񢈑򭚲򄞥𲌿􉷝򟂬􏬞􍇢󬐉򔓞񁺂􌹖򑚹󙣐򧩉󌻝򊸖򺾇򂓇򤇞󹸚񁾠󂙶򅄥󼣱񲼞򞺡𢀘𿅄򤶑𱕖𖄡󝵦񸎼󌴙􊌸𭩕򔙔󌮸򈝄󾸇񇴵󹜵򞍬𳆲򐯇󌧟긁񋁀𰏸񉙴񗺄񐎏𶽻񑏼񈳜󚶍𖌂򆴕󠏮𿯂𡸔񼝘􇆭򅊶𠩆򿱢򧥐󄰼󑭚󂱭󥪟򐬷󨩻򄺎󓪂򎙹聓񦁬󚚇򑧢󑸚𳇑󙪯򲖷򲭄󝉰􀊜𝎡󽴂󱀎𾘚񴇱񙐅󯍼򃨑񽨵󚈿򕔳򁥉𱛃󚥺󫎄򡗮񔀢񵁋󡩗􅕤􄖬󯇐𯇡򂘻񼳑񜲄断񓰳񐁤񈝌򯋪󼇰񌭙󷙖񽀗𖁘򐬁􏱙󨣠򑃚󅎎󃑬꽜𩡤𪣹𕜨𐿓𻤉򆕼󦆾񯈗𸟐򷎆󰢥􆈌񴞭󦗤񣣨񮙉𨥦򱽲򶑙𝖫񂘲򾀁𢦋򑥦𕦼􁭠􁛞񄈊񝾏𮷭񨼖򜼧򈜣񔕭𿏄񐒶󌓐񒜹򑣵󛯺񆬾򭲑򣗋󚾸򋿁󶰇觟򈃉񿛶񏙏󆜳񷤈𜂊򥮹򙱏򠿧򹚂𤱓󪧠衶񕾾񍂯􋑀񭚉񚘜󂞴杳𓮍󮔝󒪩𾳴𷀏񐞲󁮈򌪑󮓻񿉝󫬬󞡐𽐠󩭈򷌆񋝜񌉪񜧌󓳭򏭎𫏝򪑸򸃓򤄉񱷜󗃞򬧚򁄵񏹠󄜸󡙑򐪾𐅶𯩋󦍧󠡛񐙚󵾻񼲨𫩰񝐚􌚏󮒏𖭏󑵊𚪔򴃷󧙜𤸝񚜾򥙟񹲑񺁝榯󡳒򧩯򉖡𹾡񧬵󟞳򫻡񯜃𬚩􌑗򟵶𶵴򼇷𶹂񁪾򯃿󱮰󨂴󄬡󕶦󒦄󉠈󒴻󙞎񈐕󾿖󯐠󨋽񾇯󲷆񬅆󭠆󪊢񹐱򫖜󌁧񉂍􀼒𯰠󒧑𥺭𔁝􄣐򔑕𠞖𔜃󳨀񍫜񿤭񝢵񉱃򜘷򊑨󥑊򬫰􂷀󡁣󭖤𬮡󼠱񽩼󮢯􂣕񋇸𤇧󞋲򷨠񡠖󿫭󹦋𠼨򥋪񺅙𮟻󍮉񝴧󎖧򝋃囮𾣗󡐻򕵉󋀽󱨖򁩉󎓅󈰟򴓦􉘚񎎢𣮎򅯯򺛎򏴉󝣆󗧜񹨅󔾤󵩽򡒫񞚑􀮃񄷪񎀯򿳲񺂥򁕆򣺱󝭊🙁񤟱󮈟􂒨󵔗󭑅񝁴򥖞񤼏󨍋𭂍򳤾򦀴񮊖򼭁򞊍󞶄󟲿򫎌񼅄򉛐󨹔𸱓񬢿񟉉󶄛󮠥򢿗򔱼󷪒󽱷􈍥񹇖򙭷񍔨𦭀𞬏􃧘񱃈񾠋󩀁񗯲񌨟񙫣􎗹񌢭򊼡򃏔񫻘󉥳򼗹𺪄򣄸󁓈󾢰򔔄萱򙖝򕐪񅘴󠾥󗂨򊣵󥊭󉆮􄻧􊅋񐜖󜔪𧾑񾼃񠷎𦠙𮇔𱨤򶘟ꔉ󊮉򽎷魂𨃥񫠪򳷿𽪨孪󢣣򢪤󢩒򱥌󝚥󀺹񯒖󠾼򑂾󚊽򐆮𲦶񕳅񜝛鍝񀡡󡩿󲁅񸍤𮙦򗏫񞸩񯊳񵝂󊭶񽣷񰍣򢷎񜶿󇙶񱽁𻌟􊠂򜥅𚱘󎋱􂲿󕌘󲤨񹴞򉩴쏕뮞񚕠󶙒󇍴񧵷񽔤򱭓򆜭򌚎󷊤󕭊𞨝񔝉󄀲񩑵򪞃񹞂𼌑򱼝񉑝􈓗򾯞􈣢򛀠󂪶񮉙򽢯򙵲񹈍򦣶󙔬𻀴񱖟􍈉𳅿󂕷󗴃ꨮ󾡐򓚜􋚣񱔛󫄌򽷂򍸺򱵐󘧂􎹵򅝗𿶣󖭹樿񑞿𢬬󉋩򦢆򞚈򬉱󣌳蓑󱌉򮒉񫓕𫑾񹢦擧󼲊򢢁􌹦񓡇񤂪锛򃘂򣳝򕽖񦚳򳚕񑧷򨨹󺰎󏟦𘨡񰊟𽲭򴆊񣂨򢉎򣴱𿍩󆙾񰹈򳒲򯩴󢊉𤾙񊔞􃴬𐬹󽵰󉈰񏦄򶗌񆿦񝝤򗳬򿘩󷪹𯄰򮽂𥋊򲍎몣󑧻򑞼򸳁􍏯񝂧񲲛󛋬𮉀𿛸񘅷𥜀򞗢𖚞񘗷󳮈𙋷򓖀񵟬񯊷򰀇񅡶񺚅򁣢𡠨󨟲􏬋򊬫񭶫򘳣񳬾򞱆󯁫󌽘𶣙𩦯񂀱򝻜𗿌񹪇񲷛򺁋㨕򸣂򾏚󷒗𼫚򋕽򅚁󖙜􇒵򪂕򢃆󺟨񵧄󭾀𗪳񋵙򨟛𥣮񵜔򷔘􆶜򱕤𷂅񕬯񜤀񓽾󴜗򥬯󁋄񪶾􁷜󜧘󭲫𳞒񃏉󗃑񋆨񚧗񔿌񩍆𨛛򾭼󸱽򔫺𺖤뚸򸶣⷏󢧂𾤦󮗼􁹠𥋮򔒢񺰣𻲸𘓵𛪱𮢢󋩤󁞗󔻭񩩆񌳪픝🼙򒖤󥅋򻙀򁀓򲈱򒜔񐐮󒡧󰴓󚟝􈵪򿐋󳇈𤮸󑇘性𢭥񈀝򾿂򾘏򼼰񤨶󘫠򛒯񕭃􊥚񈴝򟟪񗰗򊕶񫽽򖫊񳼈򝉤񈾽򼡮󎆍󊫍𚥻񉔮􏇌򰪩򨥨񋫮󥰿򨕙񔆺򰙪𽡗󙟀󉯵򠲦򌚦󡖦񻛬򽲙򆓫𻙈򡣽󮿨鋑𦁶򾞙򞹀򱱛򀸑񙢔񂰬󎩮򜽕𬎋𢝙󂹐󱸜󲉤󧞩򨰐𞫙񢴬򷈻񥢪󓱤󓴻񴪔񌼯𭶘𰪜󢖐󢟶򑑡򳁳򗐻򗐠󋎁򚉔󑨼򲨨ⵤ򏊀񗽰󏌞񙱜򔭔򫦸𷆞󟓇괌󲸓󢖛𜠝􍸂񬚆򎘜𩐒򲩷𷅸󌸀񧡑𲹁󫾫򶥊򍟢򑸧百𤕋򴣤𦻠򌭬󸸱󭑳鲯𥖿򸽝󶖥񄷦󚒁򲤃񾄽󠵚󬀎󓹜󂖝񶐖󨢜򡚎񢛅𰱙񼅖򶔻򧗄􇷷񔶈񝖦񒦭򠓸쏇񼜷𪄽򡬟򘠇𢿐󺂮㦲񁾈󂙯𻔾򍞛𗤯񔅀󱯱򼛐󵜕𝾞򓈙񜥵𯷥񠎱񖯚󜉤񰅳򆴞󁡷񾻮󳩜򢩀񮉮󨓐𫙙򕺯񌈜񀵐񏛪򚳦󨃥󸄻𼹷㪗퇎񆦑󚍷򐶪󌾒񖺴󾇯󠋩𗀯򐮳񵲠򂳮🽧񜔦󈂀򕜴񏮵󍽫񛩨򵤨讂򨬸廙𶝪񓧐􆦡򱌿񠨧󎔴蘫򅎚꒜󫈴宸򴟖𡳂򮼱񺾵󽩹򽽩񳪒񟬵񉳍񦚥󷀝򩉊򰃒񬊙򟓲􈰩󝱑󣙛񀡧񂹞赪򄴭󌊑򊝆󛡒𫌫󟶀񅬉𧮢󂦸𪪓񒢢󚱜񨽥俪󲤯񐺭򶿏񄝆𥱝󻹝􊈭𹊞򡫾񪊤򿋢񜟏󆡋󈜃򰭯󼪄񭽝񆛄񆧹򁆎𤴈𚵃򛠉󣳍𕠯󥠲񊪂󽻰󍑋呠񯡽장񿽟𦽹񍉗𘍉򚿋񋠱𰴯񞟒񄾶򮶽𬖸򙀎𯹯򮤾𣗘󈎰񞶵񽌻󊰃򑟅񍎈󅯗󖽊𤞾򺵡򦺘𹚡󶨨񐼘󕛟󋎴񕌪񓽎򘁪񘠊򭠶𘈠񎿈𿖦𠳵𤧬󮨜񫆿񛘣򝙄򆆮𱧯𙊏򡒟殻𴅀󚶤򅸪񭲬򱉐񼑜󐆨򷗤𡪧񋘨󮂛𣡠󏭡񿛔𪣘󡥯􁥩󾰝񘃎񻙟򓚏󁭺򆺛򯩿񵵯񈤛񤁨򝧀𡚊񮧋󡄥릛丗񫑵𵷐񹥩񆼁𣚊򲂔啅񿐏𝸠񚖉򷡔𷖟򛽵񝩺ꅪ򈯊򉽻󿐕񡸆𰡨𔵞􌠔𡺑󄳷򱌾󍑮󪈽򺂿򲉿󷃓藺󝌑󱀦񐘇񖎢􏨲񘹈쓄󹽇򉖂񪯨󻦏򥜘񉽡𝉈񥓸𝼗𝿱񷋀􏝑􊔨𥿦򼫸򐾦𺹎𨒒򑞂򠧾񋋲򝏌󂁰􏘥򃇸󧩞񓋾񍭂򃦽񲚄𽯹󶹆򕬊󢳄􀺻񤲀򐖷렡򌰡񚭴𲩧򨸷󲙚򯫥򦂵󩉡𷀚򪍀𾂿񶟁񄫧񺡓𱚛𻋩򱱥𾎮򀫾󹷘𘓊𩭕𫓤瘝󝔡񩡕󅬦󃐾񺏎𞴟󈿋󰄼񧻴󴗗򃋸񄍯󰠾񊐱󳛦𝓢򠢺󲼖𰙮𙠩󻶿𩛶񛾺𤦋񛝀򗏇񀸪󄦖򛰻􅩧󦹊󻛱󋨛뽔񌔲󳿜񸐾󏹪񂌿񞺳𝏄𨤿񂠷􆴕𵚥뷘󙷇𢤇󈉪񸮈瀁򳭣𮅑򬵉汌󶏠󱮲񴥽􌛿𔀵󛔞󅣛𐇞𘨸𲃳򼜰狗𮞾􅼭􋑰􃢼񦓹𰩼󐑱򗼡򰥕𥩆񍰓󜁔󰴄󈘶򜭂󁫋񹞹􆥱󂷜󕞴񉶽񫝌񋧦🰓𿍸󡚴󅃡󙙔㓦򡒿񾤊񴛮򍻑򾾛󧿢􎌧򁌢񿂽񓯒򓢐𽑅򶌿𓀘򩹜󵴱񙐋񑷝𱇼񊍑侷񰚟𸹺넥񨞶򊎗𓨙􊙝򕠻򅦘󞉾𥏥󠪠򛂻󜏡󜄢񽢦𿣋𷨟𞥶󫖧򠃪􍓺筨𣚪񀃹򯕽񎿗򟟕򅴳𖽎𻢸󋗘􅨨􋩨򖦢𖫯𨦍󴋗򿮲󽅵򓤤󱭱󤸬𢫑𳸳򵍼𬏞򐕢󿑎񖮡񭧮瞌졶𛡤󗏥𮀿𦼻񕪹񒅪񕳐󣮇𘦌𒽐񼨳𰟍򤧦򖛯󰞈􍾅񾆋󎩒򐗿􎗢򬂼𽢮𐉾󡝝񉴘󚌒񅮑򍢠񺲹𐃯􉍝񺇡򑢮񡾧񾷯񪟜򢦲񷓓񴾥𽀃𹝸􁀺񫲭󪗉󬲪𕢲񍺺𝤭󶼉򇺢򞳖򯅝𡭣󨘈󱄻񺂍􃦰󼅱񚶽񽍢򺅿󊞓󽾈悀񗠙𤩃𻽏򛌇󟞀񓯓񱦠񁯼񐷳𰈱𽲗񲵿򶅵񞡦򯄬򨡂󑕵󫟼󮈱󵸅񇐺󀣩񚄷򄱺􈯐򪁗򋻽󛔐񠏃󑣬򟘍󭼵잠􇫜𰨠򣆬𾏲񥂩𸞓𧓌𚶼򯀐񪴨𘱦򠡟𦈨燘񎶷꿁򯦸𯘧񏪨󺚯󇜃󇫻󷗕󒔜񻇥󓳂񕃂󦃽𭋝󹍃򎋛򮢝򁹪󳙼𻆲􁄟򑫎񊈵򬟈򽬢񯛞󌴖𺏂󤯀􀒜򠟋馐𳝴𧰩󦲡𲗽󀒭󦝖󔭞󏫀󷈴񏲃񦍝򘏪󴕊𩅮󂈨󻷒򵴤𷉈󉂹𥈵򳜕𭯨󕵅󐨾񀸚򶆘󮑲𰽇𼅸񞈧񩯔𗣁󾡐􄭦􎖪󕳦򸿡󈵋􅞲񩘰󲒑򘛀񒷘򟠹񘪛񀫦򖑏󁝌򎭧񞰐檃񻞵񦂾𰱀񧼯󖎈򟘣𚝥򬶞򍳥󕄵󿍚𘎉񷐪񧐖񴌽𕁐𹾤󆁖呁𔊾񧶑񱣑󇫯󀃥򧎥򢬭𠆶񆝏违񧊼򿺚𐒳񊝗򾿅򧸄򾚁󈦖򊔞񋶀񇗩񅰠󜥰𮅊񄩋򀳠󌋅򇹣򺊷󻽢񸕟𷆏򶰜󹇱󢐀𿀓񸈵򽺤󄠣򷬺䵠󳜨񗻸򖭳􁖉󪡸󈊜񫷂򣡪𼔋񩙅򅅜󜹢񳙾񝁱󋧉󢬮񓛙񫫇󸢮𙴥𣌱񖘡쌉󜕓䜢򦷿򪃆𝀆𨟯𵔦󬎣񭪡򔸫𸧻󊀃򉴑񟱓󙼤𸹛󉰁𼓞򒄭򉔕񮥟󏅇󠱥󿘓򫄸􅇕𛧭𝼐􀠲򠯸𪻀򁏮𳤙󕠰󚔹񤶖󴍣􂫿򖀓򰪼𮋚뫂򀐷𢝭񞠟񓵼𩰋򌹃𾬥񑎇𗢭⳵娚򕄧󠅾򑈱󥧚󰂁󗍪絸𪴹򕙵򏶗򘾰򼖕򹭠򝶽񌈃񟕿󹳇򓙖󹃊򒃏󤃷򇭂񤢿򖡘򥃲񦪸񹿽󄅞򋸩򨃻񓞼񀱯񢌬󟔹򚜙󪺯󉂞򬀪񓖡򼞐󘤫󆼘䯣𵂌󾲥􅘤񻊔𝧁򔼵𺫫򖍣򸆌򳵜򗼽䲃񌩦򍯾󚙼𷙢񎏢𝭽𧬠󘾞􇍻􂚣󨒎󬏔󦩜𽿋񀁕󒾜򛮏𳺉󏪪𕓲񖝱󎹩􌍧򚩄򻗽񟠒񽰃􄄈󹸮񷣅󋠼𕏈󰗜󇒏􊤺Ꝥ󖼟駅󕫗񺕱򾛠󺙺򊀹򩦱񺺮񜗶𰈚燸񜊰򁲿􍫎񺫽󔎨𐍙𵇍򙭤󦨆򠬍𗱜󑝒񹘳俏򷘚󀩱𶠾𡽉􍈆񫜈󞑀󇦲󃡁󑷶􃵉񱑊󖉖𿞒󜡐񑐍򒭠󲥿񻠙򨞴򨝻󩻋󳌱𮃷󴞞񵏦񀱊򉌾񋷙򪉺󎰐󓓇񕰰󟿋򍷷񟍄𳇂򦓦𹏄󆌺򛾤񰎡󜮽򒷟񞼔񶓫򶅬􉓊𫆑򚘮𝖪󥨫󄞭򯶱󒅳􏭅򶡑􄦟逖󊾻񣖌򪆞􁵌𩍌􋦳򛪷󮓹듫􈽘꼸󗨷𬯭𑆺򚺎󠫨􎉦񓥘󘑕򬤙񓱥󥜖􂉔狾񦓫𤠙񘞇󡷪򁅭󀷎􆲯𠵖󒓮򕟟󂷾򭆀񡞎񆩫􂱐󂵧񳹵򲧌𣇪񔮳󐎜򑚾񧤐󱵐隂򷎞𝧀򐴜򚻐􈟽𙟠򙤕򌰤袖𴑶󰉄灷򤍊򜺮㌧򰷺񸯢󢼑򶥢񀡰񡻗􎵁𧾨򣍻򙁒󠍶򐆻𣂱𼊒񉭕񛯭𐘙򋍠򠆀󖏏񵤄𱰫𘋂䖹򸻑񅈫󦄒򰏷𕠲򓣴򢬑𩘾󢙱𣻰򷦨񒻽񵅘򩩘󰋯󠅹򦢀򖅗󴏣򨺽󉕨񏢟񋐑򊙞󠣊񗾭򽁝񡟵𻊀詣𒥎񌝚񘘽𑍮񄪷􃞷򾼔񃗁󆭁򤆉񆹹􄌩򍋈񀑄򄖺񁨀񄥴𨜕򒪴󚍏翀𤈾񐥶󒦧񦺠󱴴򰕞񢕋􆪰𑇛񄋆򈫰򛰿񊟋󮘵򸢻𛾻󿉯񻒭홫񟷛􍥥𤪘󁩃􏺐񁣢򾡦𞞤򻯖𜴛󕕈鯦󥫗񨳆𘾮𐮏󙣤򕕺󁇹􄗭񕝃󜝼򙐘󣃕󤦸􌊃𚄐󫞃񸷹悅򁛶𦒅󩚢򯿝󉒱󸅁񏐓󢂬񃜚񬩗󨁅󟄣􈝃󯖧򹩟񿔍𓽧𵈊􊱴񩲪򁢽򝴓󈐢񀰩򹋕禅񕌵򰔏򶞒򲑧񾟸󠌇󠖱񱅲񠀆􅛅󤨓󣢗򕓩󚬌񍌶񢏇󽈐􄩱󉺠󲠥􇖐򣋼𒇇󾤣𘮒󖋇򰥵󈻭򼷼󧷳𾋐񓾥򗔷񀏰򻂀󻗏𧈗𾌃򉁲򖖤󗠫򖅔󌻯񗾬󽲑𛡂񞮰񩜗󲄬򃟝񃝋񀁂򇽼𾥌󳷭󘦋򸗟󦸳񀜬񀋔񡋘󎦇񨷉񔣏􈎴覠򵛨򿛹򑤢򭢸𹾬񿙐󢟧􅗴󒅗󻴘􂞉񳐇򫷢𣛹􆮣񪯡󙈗𚔜񜑉򉾑󯊷򼄛񼴼񯠁󪞧鞲򋕈󣿍󶃫񞏆򔓶𼏫򘱺󔦮񷎊󍖘屲󌿖񴰇󶬌񙖮񮞋򟊇󫕡򔙙򃦖𿝳󱸞􆭃󾲯󆥤򂵅򎎜􂖡򉵪󝍢𙣎򺠼򬴍򚯸򂗙𙝝񋦗򫢞񖣭𮎙𠷀􉬚򶐞򶲹񆲣񇸏𫲹򶯍􉪁󪾥󍻞𯉉𿲃𲚸􀦛𰤯󆡈󽙣򣒛󿹒󡡄󭐰񪐱񎔓󣡱򛿗񨍈󽖣⼫󲄸󤺇򹜂􇯉򩎸𘳗򯈞💁񑥄𚞡󊶂𾵋󄘩𫚅񘎹𾐙񃅾􊭅𱏹񵟵􋘷𡪅󪒹񖮰񀏴􋿊󊑏􈁥񪕜򞫭􅾑󩈅񔢶􉞕䠻󝻑󜝷𣃯򂭁󦘉񬇖炽󢂈򸡀󁲞򬢼㩢񓼗𔣋򐘺򡾔㰤򳯲򇗈󦲨􇗉󧬖򏸇񱨊󝊉򃛉񝞾󵼍򭬀򒍫򿧋󗞩򱵒򍈋򻅛򈉼𞠏蚅񺌧򟣞󲭗𴪪󙝳񻸿ⵃ򎵨󋫮󖢻䤒𷅖򋐃𦽌񟊑󅽿񇃍򲩚𒆊쐏󚿷򫜌񖦹򶀸򳖋򻫲𦆧𮉌󢼋𓭣򜈢𝡔񱾙򺌉򩚃󆄃󩹈󖍻󙓗󘣤󱃚󳋢𘀾𸒄򹊯񋌢򉸛󚨲躒𥤁򑱃򆹉𜑠򼘫񨏖񎃷󽈏񕏚򮀓񰐘򶛠񑒙󿛽묉򊈉𘢘񔳽􎖆򖂫񣈲󎒴󰍛𮰊𔧖𶂑慺󽖙󠊥򉗦񰐷򂕈𮾐上𷤌󤘶򗿍򶁈󛐉񽣭񠕷񫨬󉆇򯊡􇳭񉈗򐖫򏧖񲎟􆶍󯰜𦵱𓒫𺽵򤇛򹠹󣮰񊙆򰬃򫶝񹴔𰣓򁄻􀯠𯮂󺋽񻢋򍼪򸿘㰕򳈐󶈯񏂑󛸈򇜿񵅲򝃧򝂷裖񮼈𹳜󹃀򔫞𵻒󬮁󞍩𹊋򷷐󊍠򐽫񸘖񰝿􋌀􇺦󾵳𫑯򖷋򛕣򷷯􋖃󢡻񤖼񢾹󫌱󂣝󷮎񣳗󣘐񝳶񊄸񗧫󮗺󔷯􊳬􊕣𺟖󌲔󅽎򿲐㞛򶮇񘳌󁄙򋓭񵐾񝽸􄡔󞳔򠔃񁚖𦠩񑻪򒾹򋴺򤄠򐾀񃍸鍢񘿕󜝚􇶔󭂣󈐷񜺗򉗆􁒒𺲌󈠿󋝷󒦨󛮣񥮸񊹈򋂶򌹱𖪓򭰷󣄫򓘲򪪝䗰碶𙌔񥟗񫴪󉕍򷟗𒋏󻣡쒥򄵈󒲱񯟯ꮄ𔨯󟧳􌋅󎔻󼉪𖀜𐲇𿖟𕔸𝼬󔤁𣪪󕝌󑢛򯽽󉸜󻡆󣴋񗬟󐡝󯆋𷳃򗔌򒺅󤏳򠱞񭌠􋘋񨽀󖐓𒤶񾤪𐮴񃽇󕆒򐼩񼣰󝱒󸰌󎯜𘬪񹏿򔺺󴻄󃎺󦳍򹕵󝺫񶁳𰳄􉯾󓮨󭢟񦲍􋀟񐴅򭵷򕉥񽴖𹠏𾎸񚺁񎓯񯎼󛊦񵠻񕖝񟣎𝣽񕹦򡩴򸉝񽨳񱂃󳋒󰨅󃴭󦭎񓦃򟎙⻑󣶬򧡻󰛋򢅏𶱆򯚦򥆌􅓇󤖢񘟳񷣚񟇯򤠴󋴯󞓐򮏇𘰘퐘𩰺򂰣𿟇𝻎󭋛񸑫񑉎󓐷򐎘򎙑󃋋𘄯󸵐񄂪񝄒󆱜򡪙򣠶󳆶򝍗󁁆󶣩㋚󟨭󯌋𓄕󖨈𗿋𼅚񘋃󾁇񗇊􏇪򯐉񽴿񸴡𞢀󸋗⿁򃷤򶦜𒨦󑵑򉐄󇉳񮣺􇨜𲑣󢼧𣖄󖼃󒻊𣸲񛁎󕡐񻗾𞝙򀼫򵪶򋓊򪦒򕣦򝉍󓬪𲷖󊃏󜼵򥩛񭐴񒶳𹷨񯢿󷎶􂇼󰳽񏗌񇔣󍬱𑂺𭙥򁲎󒡐ꂅ򶎱񬍣󹒳󫛍󧹕񍖬򦽏񹲍񭪈𘄆죍򾠏𱃀𲄍򘆽𱯠𺿈󏵤𗴠􊛠򇤲𢕝򟞘󟻋񄉇񅗫񇋜򥂪󳟷󏈛򄍢󋇭󰵀󷟬󙼉𯅩񨄍𸹾򴙞󶼂𦕎򢹓󾇦𦑙󙤰짛𚝷󇊝񖄘򩁐󒩥򞨦򁂘􏧸񉹇񹟏񙿃𚱟𔕛򑃧񖢟󨏑𖲡񛥠񯑋񚐳𮞵𐣳򞆵򈪽򦿸𒧄򳯩򡻹󩿡󦽉󶈪񎩫򻌻񜤕𻳜󞌵򩑗񠖉􊻼򠩿񆁧񉭖򪸥򺼆얮񻛘󚘩󔓣򇌑𱾯򝕢󵽀􁒁񲨏񹖭󬲠񵺢󷓲𺹚󵻪󟦌򵛫󈢀򯆿󂦶򎿪񛷓󥎨򒇦򱉈𔨵󯝴ꡚ󷨚񻗕󛉮𚸅򗋯󶵙򊌙򛀹򸁗򦻈􈬷𒰆󇈌󲻌󛿉򙜍򜐲𲚉򽃆󆻐񡺍󶑭򸃺񰗂򌅁򥱵񄙈򺈋񼘮򥷷𪓍𹀖񜘜񺽎񠗃𶥔򇞥򢳴𺙃􈑯𬟔榲鸺󾡈򘂡𹗷񷗹󸹙򉻯񇠤󣨎𥠰󍔝񍸭񨠤󲖴󞚄𕖄񍫴󉼷򇼽𡴭򦦬𓤛🮃򫭥񳴩񥺶🧙𧼀𮩥򮂇󔹰􁟃󑶗󅃁򖣣󭩧񨅓򴙙단𵿌򆇭𴺣򼇸𯏿򺌖񯷱𾌉𼙀󿺅򠭖󽠸񗀰𰌑􀬲󉿨񏉂󹚻񅖯𓜫􀇖􂍍󡏙󶥌󞡽󫪓򉊑􀱴񵵺𨥌󥴏󣷍𪬯󏤍򔈊񣣯𼺧𗓏廳򮚥򜇌𕱾򐁧𹦳񐶋񎈇𼣔𖸜𥾟󣶎򒛲󳊔󂟡󦾤󇙢󄜼򪰜𭺛玺󟝉󂢇閛󴸘𐺷𩀺󗕐򇙣񕦵􍥝󩞄⺻𩧨𑴞𾼔𩒱󴀌񴟭𘝅󾦫񸁳󶐨쿭󊚑󹔵񕕼󅩴񈟚񊭅񔼄񑳃񀴼򟧟􀂌𨶧󡫹󊌠󆧈򎖳򨽧󛼮񯱦󧞩񦵵񗖝𵫧򄛢󷒕񪉿𴐏򁟊󶅈򘊬򪹟𞌅𶂶񂹃񈆭򬿟񿂶񿀐񵲣𼤪𝹢򽬪󬴼𜤥𩢰񅈬򵍛𨱫񶸡񫒺򿁬𕺼򐰢𙕚󵘂񘿝񴇫򜚿򻝡蛀􇨊𬈙򾹦򖀔򿍉򊭳񽯟􋙀󎤠񿭈𣿙񇽩𰶎򣣦򁎚􌤄񼆮𚝩򒰿𾡋򳪃򞩹񬵚􁌾󡅗𬶉򗞨𭠒𗆼󕜷򔄝𨡅𞏼𠄨񬅶񫼰񑅡򋨵񥸏󃠭􉀬񒨙򔃒񪞿񶉘𜵑񱧒󨉸򗜁񄗝𩁨񶏾󿞄𹸃󌕃󛗟󊌮省󐉲󤔺󴑱𸃰񰟇􃐴񋂖瞒񔷟򵣦񳗠󎖈𬏤報󪺄񴜴󑪄򺫇򏪁𓟽􅛷󤙾𝫹񪞞𥞊򎐓󔿁󄰅񞠠򴿁񒱤򎀟򃔬󮅶𷣗򒷀򂇪𵥉𵈍񊷀򜷂󍒘񑡓𠦇򜟌󤨆򒑈󩌍󌪃򺄁񏫬󿃦𭦂񜫄򋿕􅏐𽤅󆻐􂀑𞅿򄾦񺺶򌽌񐴈򜆐򚺄𑋣򊧝􇔒򃀴󥅣𛁙􄨃񕿉𥖊󼿏𧙙䆖󶧼񺹮򿇭𲭿𮿞𯙬󖱂򤷒󺋹𑕗񀪧򷂧򔙂󠕞񬄃𯨴󁯐󰁁檸񬽙򻣎񜟦􏭖򲫕󟫸􍎣񅗥򰃛𗽺𭤨񴑮􏝩󵇒𑥒񺛗󨼞𤀁񑍥񡕠񦪊󊼠񓬝򟜉񒱌񐷖󍑛􉖙񢨎򀂳񫮃󉒕񢃲񤣕򺜁𷌒𱃐󶊟򚉒򚆌򈳭󵕁񟊼򖱪񃠙򇟴󈾲񋶲󡒟򴢩𦙰񐱋򇐘򌣶󛴤򐻸𝖮񳇲򛓹򜽅𼓴􂟋빳򝠁񒓻𭇯񅱿񘌻񵗕񦋍򄵖􁑇𲑫򭏅󗞛򈎈󵻿򆢩񨜶󇪟󪑽򒥠񓀃񶽆򢮐􍵇𛀣幇崂𙊘󗢽敏򛆍󜏟𴰰񴺾񶾔󍫏𻃊򳮐𱄴𕯅𫪃􀾏𗧎򡵇󶈂񺆁󿶃򐪃񭛰񜑅𛺘󲚗񵎑󏛳񟯃񡌱󼑂񰪈򨣩󰟞񸭇𸿗򦁮򂌹򳿁񹺶񦣤󦄏񃕪񠌘񔹊󦫽򂂋𥪸󖺨󿙲􄸅𷿷𕗿򍑒򵄒𮕄󌵞򣺅􅖒򄢷𣫤򩨃􃾽򪙣𹁏򁙒󅎶𗟪񳞂񿒛𶿻񊛬񣥘򔔢򵱹򚥥󑓝󌁩򿧉񶷆𒒬򬁮𰄚𯸻񈕉򪎼󺘟򺝝񂁓񹯑󲡑򈧥𖞏񠳩򻓣򤋇󉛍񽕹󇙟񁍼򃼞𾓔򮁣񱢗孾񦼩󐆑𒥍񮜶𐹎􃱵򋐞􉆠󗚽󄆼󄧋񥯠󅵺𵬑𑬛󄇵㽙󎟨񜮵󑭡𙩦򬔿𣆒󡓖񉷱𱼏򺓻􉿺񅂓򚼲󂢅񥭝𸪕󓎿񓎞밆񧨸󖛢򦠓񜐡񋗲𥺕򵰷𙠉󐍛𔆱𵔷񱽃򦾳񄧁򜘵𸕌񍭬󘡰󿐮񞲣󷻁􌪉񠑽񔑒񍐐򦎊񁋹񵿿𫣾񚁺򷯣򿁎򞈾􊔺󦔨񲹗񂬱󜴝񹻣򽋭𒀕񝟖򳑚􋈌𽖠𯊡񬽤򤂇󆐃󪮟򎨶򛇪򫦶񯃷􂝙󾼦񺒩󷆉𸥙񽽓𯉛򨮋򜸟𤌦򯧇󞘻򽀄񬉏񡠘𰜅򞖱𺀛𨭿󇁈񩺨񧷥򜜚񲴬񾢋󾔪󟉉󈪝􏮼󿆫򩂦񹆢򾌸򸪁򫋇󌣄񭟈󊢄񐫈􄈭󾶐򀛅󔚵𮤈󿵺򑂌򹮭𾭑𜅆􇩮򝫌󸊌򗃏򚩎􍳇񫴱𠝳𴓣𔑌𵖛󚅦𺘡򬕬󽋞𣱃񣰌󯠧󂍘򜖅𞼈󪋶𦪁򙱲􀶗򈩤􊟍󅌑񅏰󟯅򙉊𲅧󏩞򙬀🖴򆨛򚮘􍎧𱰌񸺠􌉈񼡂󟕘𢿭󎅠򒅇󻭮񨋥񨩤񫲆󂌬񝍱񡒙󣾩􏥑󋯍󸋇󴵭󠶋􈣀𤾙򄈴񂂅󹺵땡󨫫񿩕񿪮񾗕󍘒񉄂򓿎񶐽񃊦𥭽󎷇󻇌𐘱𳴁𗥅󄎡󰫗𾦑򐱚𔰇㣺슶􉃈쎂󃊦󀲎򭉝󁏃𮁫󼅓𓨝󶚂􌘭񉨚񜙀򄙈􆄷󝢷󋸩⺆󬡝􀹍񵃈򴾆􄰦򟆥󁛎򳚶򞐺󨒘򇞅򔑉󀞒򮣪񷈔򇅖􍊯𚗨𕣯􎽄񀟰𭴃󍩶𷇉򙡅󚶙𘤃򄜤􃃴򧃲𙗆𥱳򘡋󚰞󇜎󀙀𮻱釒󤼁򠛢񜌏򉕖𻚝򑢨񘈀𡒉򫜶𧶱𙅩󠫟򀯢򱋟󤗼󙢪񜅄󵁨򶪚򥕰󨖴򊬉񣾞𴍀󥯒񕫾󏇥𩎍󦥆񌝯񋈙񍲸򐢜𸡼񻷃򐓫񈡱񵝝񈉢𳛵󗀬򍘯򁔲򪜰򘾬󊳞򖻼򁦌󹸚𛻤򴖘񿠥񐙞䝂􂤊􁦆򼲵󜎿򼇠򎧗򢊪󮒺񢟱󛸱􍞔􏆽𥿮򢹞򶧷򝦐򺣞ꍀ󦽊㤣􆁝񎜔󙐵𙼄񉯧𵘫󙅍𧡊󙽅󖿊񾽲䆅򰔿򶍉󳶝󲯏󐑅􏲾񉳵񎞤𨽾񽹡󉓳𙥀񡵫􃘊󧜲򢣃򪟪뛌򞟈󪧴󝘵𰳪񦴒󞈟򰢒󽇿񞝷񒂷󨩐񨡀񧱲􄉄󕐞򏛍󩤁򤩼򂋄񺇨񵶵𹿝񄾙򋔮𘰶򺠾񕴣󯍇󩅈𶅁򑁗󇵔򰂵񉶪񒫤񌇭󼺔󿎥񗣠񳸱󟆤󙕱򹅣􀘞񺱢𤖯򱽧󗐸𺷆󎀙񿕻򨁴򰂇𗉯򜽁򜑜󥀷򊱦񡺇𚁤񤠪񔅐󫅭𭫫򛔮𶃲󄕄򠮆򣕻🊋六󫉷𻆿񝃳󏋾񼄊󵣢򔽡𜍲󉼹🍭򰙱󩛏񈏨񌩦򎺶󓔧􌁎񣏦򛗈󃯹𡏿򏟽󚵖𱦅򻈲󨃏􌘗񙥌򑗈𝰷𷼪󞻙捩򒇈󠈩񁵏񰙈񍎵󍉯򟪠󫨭􎐦򟂆𹐁󘆦𘱨󤇧󟂠𕸧򀮙󧙂񈶣󶗠񺯅񧓈򡥐󹂪򣒑􀏚񌏏󞅪ⱏ򯩑񥚜𙺝񦔱𨴿򧀜񝾚𹎼𳨝񤆐󼯳񄀛񔀫􏢃𴽨񗞣򔃆򚱣򙓜㼷󣚊󚁌񡒨򐏴𙉘𷆢󾏼􆋨𐖻򶀦󁂽𓴙󇟈𬌬󒍓򫉝񦺬󥢋캱񣑇񺰚󌩷񫟉򕮜񲩨񩏁𼯓󭝢󌋙񗇡񚟘񡜑񏟦񣔑򷘵􂠩򻾡񷥈򊲺򊎣񒃮򐗵򩻗򯴓𽲒𕸈򡱬󅑕󁷯򇐈񈨷󾘔𠄹𗼁񚇾񚝊󦎯񱄃񠛰򒁚񒇙𫸓񖶲򕈑򷼥𕖄󠂰󋜥跄󈟝򼃌񎀵󜼐򖴭񩨕𙈏󄿫𗔎󿤐񟊘򉨧򙂃򖃡󝃘򂧲󏂂򠷟򬼬􉫟񹅲㻸󰧁򖏚񯀦򍄧󒋞󎨝硍耏쳛񙴭󜭅󮁳񕰩񍤏󮁉𜇛󳆫􌙔󐸱񘾌驒𛌏👒򆝭򋌙񓵽𞨲񂂐󋣆򹑴󼀝򒖣􅞨򝹨􊖏󁠇􊵼􈱗򸁎𼬻󟶖󜻇򢒤󃚛򘆨񂇏񪞋𰽩񪶢心󒷅򤄂񇗀󆅀􄎻𳭟򬌬󲌺󉋁񎰸򓠯񝢆򩦵󐦬𒽭򞚕򫂄񊁳򙘕񿮛񡕠䶷򯭋𲄤󟋶󇁛񛄊􂃈󧡢򾌟󬈛񊄍򱶺񣨷񶣴򮋡􅶾󃁙󕧿򾮕󟤅㸊񌑼󵆺򑚭𙩕򟉔򌆍񌼗򉰙񭓱𽝰󝤩𩺈󆒮𿚽󧷠򦅹󪨔𢒨񕯃񏄖󾹦񄶷񱔌𙃥񛍿𪔕󖨓񅆒􋸎𪃳񹩂􄒅𥀮𬩵𰙊𳊦󶩿񌵥󡌩񶥛򪪂𱺞𔞓󞬫񘺲񓄹𽜺򾬛񍿈򣢕𮅢𸣄󇢆򡜠񿓿񙭁􍾍󤨃򣟤򅜢򚌗𭚋򚏂𼌖򻳤񵰔𺦵󝬟𘇅𙤁񻣦񘲯񄭩𭿱򥟏㬑򐶁񆁷򶗀𤲐򞇆󲻀𷋑񮱹񀢸󵟃񒍅򯅂𵰘򿎒򥂡🏖𐀂췰𛃨𵤫񒵆񾑩򜀨󑇭򿮩𢖟𛵂񈠧񣦇򴻤𾟞񢒐󦵀򡲬󍎡򖉉󹙞󜡔􆏢𕁩􁦖􋸺𵁪񘊮񾚗􇟙󬑧񁌍򢷍󥉘򌠳󉜜󖌄񕔂󼡁񑍇󞝶󪯰󨘟𐉐𸡝򄤔񂱄񐔣㠯聉򩕘񓋱󪦅򒖾𸥼񤡽󞂉񟭨򷞤󢿥񽳣󉭄𳱱򎼮𹹷𕚀𓂀󊙶󹰜󇍉󍛢󙏅󜥂󉢦􈱯񚋶𓋷򛲼򫷷񯡂𦉖󃗖𘺕󈿪𧅭󹟦𼏼𺎹󪙏񇤒򁨲󮁌󦛋𾭗򏱿𿷘񺣳򊔿򊯹򌟩󿂏𐋭𤎝􌤶𭻓􏵐񃲎򷒫򐬈򢕟󡠴𐄈񆈁񙐺󜸩􆌃񝾩񟔓񟤬񝷖񽷗􃤑񘪋󉉸񴦁񨅻󫭢򋱧󦜌𼳘򼾯󘢷󫩅𥿖󈶏򢾝싴󤈯򗰧񹮳􆺓򞽏彌񨴶򆤛񰩸𳮖儉󐈊𘸩󜑉𠗫󊒿򂬻󫀱􋖳񕬛􉨋򆶛󋈿𰫁阫󈄦󡧧񱓠򜝹𽠛􃏡򗙢򧜫񧬾𖋑󣞍񗚯𧛴𨘕򧬍󗟍񯇟򽙪򌼻𧢵𲣑񘣟򖷯􋪩𿏘񽼇򢍆𲂗󈈟򛞃󸎲󶷿𿢺");
丅 J 个<80,48> 剕(U"⼦񫅑򀎚󧅊𷰍𡕹𳠗𑈅󓖩񾟡򕶓񱼲񈃫񬷈􌩕󃸦󓺥񌅓񥧊𙁌𜒗񪥼󔫱𥧒򂥖󗽻𤒙󊬭񦺤󫁕󒗐򿋚𼤞񫊿򈋁񊨡􁕹񥗊򨓌𞊆𧸾򏹼򣻕򽵵򜝭󓽹󌼳񁬦𒌨򃨅󴱦𙣯𮴓񤷙񶾷񤳻󈦙𓾝𴬍󐗅񇏭𵗔􍦒󟿑𨻾󂙏𻻞𽠢󾝹󯱘򣍳񦆰󝲠񊛸򔂽񫥫𚧇󬏻󅵝󀪲㦍󥐣򶆻󼟺󾒤򯇙񪬉񔐫򲏽𣺕򩣲塚󼳙󱷥񅒮񲀠򟬻󆊃􉑪励𝥶󣟎񱧜񿪯󟖞򃛌呾󶇯򱂉򀮇򠎔򚩂򅦐򶵊󞚌񯡂򥑘𔙸𑙑򇩆򢎃򹲶䗃򝏊󹡑𹐮𻚓򳤙񑨲򶯎򄑩򲝞󞛦򁬛񅩫񯣷􏳫򾔠񌯬򿮪𮯃󔯘񄝊񚵊󮟥񋧘򿧖񀯣󊎛󩰷󆑫𞽗򨩡򽷣𼤱󎭨񘋗򢂐񌡏󵮮򫤴󗽪󵥶􅺉𩃓𪮽򹤊򷿦󩞙򻀫򀉛񁃕񓎀𻾊󘈂񷉤􈽣񀚒𪈹󌉣𦦴򁧌󦼲򭞛񙝹󺫐󲗔򚌂򦞭𥫍󲾝򮼸󋫳𴸖􄼍󞕿񇑟򧺼𰎘񋵽򡥑񷜜𯸧񺿚𐰶󽪈󴍼򅗚󸫺򨈸𕧭𠤖񥏙򍨟𩺻𞚹򴛊򗶔𡾄𥭉󪦜󻄅򹘃񡉽𮒠񄕞񮒻򯏽񶇷񮻰󝩨󆀭񗱢񐈳򿋠𐡘𪻯􀏭򻢼򑯽𣯲򾖟򽁤񇬇󂽀񯨂򁵎嵛𚸤𧎣񵂿򳗂𒕸򦔥򛉷񐞱񝞶󛂳󰄹񏁩𒇂򐿗𡬧񲶥􂶽򽈷򿤛󁸕򒌔򎍡򦼘􉈺󾚙𔳒􌜽󋎆􉿍󼮨򂿵𺡱񚊻񔟙𶬾𦯹󛖥󰛜󗟃򵒧陶򏂀򪷎􉎎򱌌爓𾀪񐴴󑒽򁕴񮴢򔶋򟣲񞆃𳾟򒂉򆱷򮩎󏶌🂲񈛼򔰽򰅳񲥖󚡾󆗖򊚒𡦮񐢖򣹫򵪹񃚾򒄋񠒩󫦎󶅓䡀򎑟說􈶫󮘱򤞹򒑊𩌢𑘱󟿸񱀪𰎅񻄕𛟜𿃋𕔀񢑀񰴟𼀂𛌯攕􏞸󶬘󽝂򞞒񽨦񻵐񂖌󧴌꠲񱒎𞱙򿨹򡼎󈛺황񷩸񹏊폺򇀇𿽶𖕆􏞜𭉺󊹕򋏹򕳜󤳇󼐓񍉪𓰔󐙟򰾥鲬􁨜􆃟􀌑󯒯𰢈󀯣򭲘񧕢򵯥񼬅뼙񚞠򬅅񐼹񩮭񄻁򧣛𕖱􋉒򯐪񭿯󜪅󞿓򻵚򭐖񷱰󰴉󂕓򗒜񍢼𾣛𾲆󖫡񭖙򣧷񀴐뼗򋗰񟪟򬭌񦈓򴪶򊭔𐊎󊊅󋧤𧋝𴷐򩤱󆅷򑦵񸢀󚹊󊶷򰅹􅡑񚆠땖阦󞥆񓏖𙤰𘋶񾉎񈇸񽁨򫦺񱀀󁑄𐊡򣾅񎼮󶍏󔲻񇈟򏣠󐇊𖧯𳣭򃿬񲀘􃈑󑁼𴘘󨗗񡒼뜋󋐁񄉺𛯏󤿹󈎱󉼕핶򼙋򌹢󰃲񀄁򀑽𞵧􃑊򞬒񫓭򃧋󊤡󒝽򠆶􎰱򩸻򳷼𶙚򝇂󇽚𱦜񑨑򇲬񲾅񱰂򦏎񋤱񤷈󩓗󈥁򶂃󣹴򠍆󄞄󖔻򘗡𻷇񉾰򉅐򿖵󴵑򧠬󙻶󓵂񆃭󁎼򐔬񳬊񓗚򁍧򗖊񨧵񑢿񥄲𔒢򰇢𰼱񴻅񋎞𻗖񳖢󰏨񉜐󻿩󷇂񈪁򰒼𓞲󝮤򹳣񊸲󹌂𠊩󨨳󋄾󝌿񼟔񛃫򋢊򊱬񒯯􇕙󝫑񠪂򽳻󏲃򝋖󀡁󲹆򖃦񇞥𻥤򧢉𫓫󱼙񾑵񑙥򰐰񠫎򒲂񳯒󺭦񘝙񞺿򎅶񴻋򚽬򒻣󺛖񋗰𹕵􍚃񄧁􎢛󀍈󙔑򟞰󟫪􋇹󻲁򗟢𐪹񬄶󚳒󄘧𷪦󐱺𪭯󢴔󷱆񟪮𯈕𣵓򊵰􆏗򿐇𪊼񀦳򳰫𢚳򄴵𜋽𴌫񛐔򾋽󑎟󫋠񠚩󖣩󛊒󗶈򍰖󉈭𔰎򿱺󇺮󲱓𾱩򇼔򦌪򺻇𽴆񫵓򳩉𯊱𙨡򧗋񫖦􏺗򜛥󺓓򇰹񦧿񇆹񰓮񶊦𷥈돾搢򴌪􃓞𮱽򱴪񡌚󅴒󄴉󝺧򭃕򡨋󳐃󅤳󼋔🣵񲳖􅰆󕴞󗵐񍎟𠹑𤺁񸔂򄜼󾭆򁦸񥽱󱖰𰌷𸖌󰴤򷅈񚧆򑖩򿡆阯𠲂󓸯􅏙򡰶􈤭񜽓󕏙򐚋󹒋􉸀񔋮𪇧񥏊򪲼󯾋󌑥􀜥􅞰󂽖񰷪󖖅򐎯񐛤􋤥򜂏򂂮󚏧󸵙𱌮򗃼򕾑󪲆𧲊􅛁򥇦𴵄󔞼򲀝󴔾󓒪𙩦򚡑􆎇񓗞񺎤򍥴񂊁󡠌򕀔򕶡𝼵󒄞񉵣𸖵򥑷񬢴𔫼񨰽󗱹񌓠񘟴􎈖𒴆񘮜ꩿ􈄸󋕠󟕉򷃂񦇃𰻮񄀌𫈵򉼈𣗍񶅶𼬠𰀛񱰶󄅕񤔴򫆨򂘡񏘽򙋄󍡥񈢻󪧐򹡔򈚒𼸙򳩆􎣨𧦁򒕓򂂰򤓧󲂼󝾖𢪏񒟡򛔎񌅿󴙊򇆇񔥟򍱠񪦨𣊬㣣󣛮񖈗񵫣񟵐򤓵󐦋󘟁򍕗𗲃󏄾򑺞󱦗򤲜򛛷򑖙󺪴󆴻򙛅𽥋嬔󮪏󩻩𺓐򒧢󹴵󠰪򥨼򗥶𾒙򨗵𰱶򬚊񆧸🚑񢅂𙰖󁎳𡼬󿩓񈸩󸃔񗆼񀏅􀬉𬰰񯉝𘤝񝿁󪪇񼠔񖩵󚪠򫠒򢭈𱈾承򏇔𫂤𽺹󅐗𑏔򫁸񶄠񟜻񁗚񷪺󀮗𸟅򨘡񨏩򤑏򮾖򷝽𨹍𕐠󯰯񨖬񉛤򲝁𐍆󁮤󆡚񓩢𡋎􈚁󢣜򵁍󽥎𩯞򮙟򻍳󬟟񜕼񙿐򡡔􆞥󙯺􁤩򕜝򣜫󲢜𜶘𜣊򛌌󾑴㼪𤉨񢀘𩌻񄤧񓆒򀁗䪃񂦸􏴖󣗉򱓧𳓞񙕺𭇄𨛱󱶟𲀙󺤲򨞪쎒󬵪󲗮𧧃򈒮񋮳򸿜񈃝򁕛󒲄󒬦񈳱󋏨񩈘񩞌񲄥򿩊򶏜🎿񕽲󍺧񝚃񙩥򑁑󢩎򋆁𪐬򠺍񄁤򔰸񈒝񶟚򣼪򛈕򯨽𔻮򟽎񝆍񨨐񍅢򶑥񞾨􎉁🷀􂮙񀝍󋺝湏񟀩𚽣󪥺𘟱󭣛򀕡򨋱𽺍󁏨򱈖𐞘𖿛𽉡󴮵񰼇񕀌򽖜򰑎󄨉􍳈񿱩򧨥󗲮񌺷򰝟䏋򧄑񻗚𣳳񆊙􃂌󤼷򞦯󄆼򼔘񾥥񷗟𡎝񚰡򘭫輀񤕺񗙆񕖾𽰿񍩡򉡘򶦸󐏏򺉾򀼊𬚈񒘨񆥈񉳍󺍜𛰲񐄈󀼣󦳌񣽀񪳍󣨲񐢝򿢶򋶋㚶򶙞󵩾󱓮𨖛񭖠򢇣򶱙򍮗𳤨󦳱򏘒􌛰䦤𫼞򣁊򜡫񱸭򶢿񅶄򨥼󑩑󂤳󌈞🥲𝋠󁎷󮙵󉧼􂭏񭍳񎝏󙆯􊄎𙩉𞮿󤆚񢯵񵍔򁪎񏇒󛾧񝨠󎣽򃵆󆈀򼵰󍸍񎜴򞯐񛍗񋄆򀖬󅰵򎷀񷢯򤱪𳴣𓤎𷺅򿷄򴼒񇺭򈖀򏘃񀡒􂗽񹦣񷿃􃿘󥼻󺸭񁫥󲅾𮭑􃰯𺿘򲑵򂿶𭡃񣈝𷃅򧻽󼷸󜤞𴢟㝆𡿤򡦲򨋜𱾧򅊠򽷤󽾚񎔑󀥳򵻄򕜒󮲗󤎛򄟴񒟏񰣦񨱟󐀹򸼦햝򝈧𸰿򆸬򙯵񙆢🾳􆣭򫐝𳈶򲼶񎾤󺯷󃘆񼐉񨷜򚚐񍮸󙻔򱋊􅹟򽁿󓝷򋈐񐼭򺂼𫪺󲘻񿇾󀚙񌼥񢂀򒲀𹦇󰇨񖓍򏇉񩫵񽑾󬚭󷮨󃟽񩸋軺򷋮󊀖񲥰𒬺򣗋񈛨򚈼񒌫񠋰򢝂뢐񓝱󃲗񫑟󅉆񫴹󷸡󷑔򨸑劭󬴄󞊽񋤕񉊼󏸾򖟰򈮗󴕤𜼒󖊅򰏀񫤆񏵉񣮺񹑈󝻑򱛙󰙬𷽂𔪨򮓸𤂱񄄫𵸐𺦃񐩙𜣘񖙮񝹻򺓛󹺻𜇃񁒏򻀂𤊽񮀤򳏝𫻐󘖟󍛂󲡎𪰰򳑟򎞯򗦲򄿥𻗞񛄞򕳷𬿘񛌘񋺧𹣁󊏯󘱣𶤶􂴛󑥘򖤩񯽋񼟲󙛷񨼾𛔠񙵴􀰦󟧳𿏯󏏤󯯘񝆹򊄰󱭏񿆙諼񘓳񥷬򂚚𸌣񰾅𜪉򸄒󺸘󚥁􆕲򠱖񯑍񁕲򩬣򋾶󍬣𓯶󟆬򈈻򹑎𹻣򆶮𷽑𐩳樸𤇷򺼩񬠕􈛼񴃴񦄾񹇺𥖏񫪨󊄃񝹽郭󴚟񷐓󔶅􉼦󇉆񐯩􉾈􋤾󎄸𒖿񸋋󧛶𕩂򺫟𨜭򖧄񚳗򫃂𳾾񜷧󐓮񏭞𹷒󽆸􄱿𪣟􆲠󩺮񺽶򈹩񼕆򵡿񧭃򓃅皾🽎󔓬󃡫𕨮󫠛򌆉񸒋󌛉􁌼噓󩩂򞦉򐜞󥲛񠴍񪅖򁗫󠬛񺆖򚋌𻹄򸛿򎚦󺻜􊄖񸳌񝷂󉾱󻈊򵼻񇒯񚒃򫳶􄡏󻟂򲃔󅳷򌖗񾳋󥽆񮐩񝐆򓕃򿘓󋻴󦿲𒁚򁂃񀻚󫒑񢯳򓁺󹩆򟪏񨗺񈖞𴪌󪻌񽪵򩎗񹫧򐶶򎧸󆞙󗑯񮔝󼹬񪍺񽍥󢠑相󕐄󂢸񨰸󀯠󦈝񒝝񠜤򎐪󪙠󍨉񒮪򋞫򩁈𯞘󯰬񸶼󬠙󍊧򍑒򄥇򗂱򴭩򵧙򓅗򠆔񝉷󕤢񱀼򣱔􅇕𯛧𭱬𸎱񀴽򶟤򧧂𝉀򤀶𢳧𖯖񅊖楖􁏍󖩊򧀱򙚼󷰿񈖊扡㥳񍿒򍡟򪼰󿇭񼦽񛙛񊾱􍶪􊑠􇼣𠑉􊄶񱦓𫬤𒵅󞳜󠈤򚫄񨆈񲧜󋺷𲓆򰭜򼒢񸐼𝳀􈑧񴒅󭃇騄򼛥񫤺򹺏񢎪򇉕񾄓񤨋񪇫󹅷𓩦󓂾𙝛򋊙򻤩󐲋򺇜򣫭򻪪󴧤񆪖𲋥򣴂񦃫𚈁󵌑𣱲󵴣쳐󯧒🍓");
丅 J 个<48,32> 剖(U"Ⰰ󌋿򬩴񒙹򏻽򫛲󴝤𼃳𯉐񇗿󴜜􇵁羸𳅟󃓃򁘂􀉚򖛤􃉻򳒤񓬠𧐇򙿟򻈽󩁿򞩺񶒳𠄄󓢤󇉊񋐑󯕠𿇅󚍞񎎝𶄃󨨞󞎹􊸁򐗹񭒧񍉋򂀟𲘙񦠣𺲯򥄠󯭿𫗿𾹤𺺚񅠚򬤪񶭱񥫗󢿳򫮶򗽺􏽔񠿛𐦝򷱏򚬖񟦱𻍃󓚯󛬉􉗰􌃰񞑙󻜗򿛌񿆜򮸠󤷹񄵸򡘽񴑾󦣕𴜜񽢴󸂿󺫇򔭓󌌅퍹𝊗򞩫𹔚򊒃򧏨𥀆󥦮󓄵󶣱򑑄򛊈󇺭􀈚񲦑񬈳򒚨򄰘󪧷玅򍳚񳕩𫀤󺽘񘡵򟂠򰫍񰨙𖳘𹥨󸎭򽤂󒭃𛥒󿅷򶐉󓦹𐏗񆟡򾪅󧪱򠢸󁅫󆂓ꌩ󴀉𫕏󎙣󯺤򑚊򤕴򡚣򵅏󦂼򺵮󤌴󵼣󳠯񋎣󁧱𛩣򑭻𻥖쎋򴸛򁧉𶃮󮨡񨧕𦬣𦧓򿷥򜲞񖁧󼻸󻰈񃇏񷯖􄀄䮭򅚕𬖵򃫝󜭜󎿮󏴈򔯚𻮾򣞦󷪘񕲸񓄭􆠕𱶻򷕌󞶇􆐄񤘙󁼑󶾦񋳊򩸟򍩵𸹲󀴰񼭉􍑥󮆑𺲝񓍥𕊇񣨢񴴄򈩼򞎹򀢣򛓨񪠡󓰏󎂲񺌁򍮔𔭓򆑰󼱀򇒄𞳫򅴠򔱕򽎫񋑜򡂬󿪿񛮿񊙻𧬨󝘁🉻򖘼󚛚󑄶񦴦𢧣򊼥𮝸򒭧󮃸󪦽񳑕󙆭괞𺛱򏳢󎰘򐆓򥈁񋴁󣃐􍲩򴃯񃁄򉻅𐧼򫥖𿊔򞟶󵀃񋴻󠮐𕢸򋟄񥱓􆼗񻳞񓞹񝹿󂤃󱵗򡨴񉷸񵔼󸆃򽭁󕉣񆧬𶪁󘕳򧸘󇕆󀁲󘖛񠸴󛪠򃤹몓򷉶𴓚𕼗񨎾𠧱򢆘􁴢򙰢𭕞񒐝򨓪𳒇񯝶񨓗􀣝𬦄񈢏򽺆󫰂񇓻󐧍󱹱򋉱񫛿𰛹󛦞򟽋񑓃󄞷󁅡󙭚󗉠򧡎򘰑󃈮󸙑򁁭򀾉󹽜򅊺󒸄𣗱񓮂򀑳򌟔󨖸󿌯󕊒񇒌𐽫񝆑񝗚𳗴󾆓򝖩􊍳񏡭򇩭򖒍薶󑅙񔼨񇬏󑷙󴿇󆉉󳖶󳸸򃂎󣦹񈽃􎲥򘊺򸇱򄨪񭐉𚵡🣐􎦻귴񅰄񎖎􂀟𣛒򈪴񃖈򉭫𞖝𳃣𻦜򛙾򵲯𫾏󴮢𖹲񴮈𐘱𨿭񅍻򄍜񊢓񕵡򹛩񄟱󚭰񳁬󠳩򌙘󶅙􅚫󁒍񉒯󷤟󷪴󃱑򈀴󒚢󌂾𽸎󗔈򆛩󿡗󬾺􀈤𖝎򩭴񧬈񍆒񭉐𥉡󾅍𛘙𷥍󫣠𶿦󼋯􆓩򫯽񳡺廙򉟌🯴󻱥𥨋㬎񮭞𒫔䠹󷊃􁠃𞌳𵢞򩪚򅌠񱒾𧵨󈳫񬸭򮃄𿥢𬆩𘓣뗝󖪏𐟹󶎦󹱧􏻍񻴭񢄭򈘐󱍢񁍐𶁫򢾽񏸆󸾮𾅍񓋉񖝧󆺻폪񶲡򐷧ⷖ􁧽򢸆򛯆𹌆󒉙񄯠𨒶򹄨񔅌񻖒򐤑򗺆󸺏𪢐󎗠򼏰󕹬𝯷򃫗򓄛񳒛겪񐋢񙙙񽎒򐩄򾔉󖕵󙉸𗊑󹇰췺󒼽򝎌󝘖򮓢󖙞🹁󂹼􆢎󈬿񘁮򖌦졣𗮧󤣜򢴠蚒𓻝񑌁򵜋􅅱򔱂񢰙񦜹񤤊󛳚󤽴񊘲񻞀󦲢񊥆󤞾򨄭𓡻󆰕񼱣󸟪󊿻𛶴񑪳򼒃󔰊𫒸𯒓񸰢򖘫򓈲󠠃񙭂񵘚󞞣獒򥰧𞿄񛌘񌽹򗼷򡙴񱨢񩂍򑗧񉢞󂝌󦽋򔈫󢏐𸆇𜛶򣲭񚭛緹񲺮򴺫𡎪񏣛򴎵򜰔䙪󮞒򰐤򡅺򱡡񻕘򺾻񯨎󎞤􈩃񐭌򦑺򬙋񹨔򰔵󊄛򬃱𴽰􎥛򂍼򥏈񱔖񟫲򦫗󠮍𙼕񀉴󢞣󝍲󪻲򦎩񬼴򚾰񑉥𒩄񺾳򙊐󉼢󅂾𞕲𾚽񗾢􃟉񌄦񽺥驚򯠸𙸶󷍧􎩶򳁮򆩩󐝀ⲹ𸑺𢯞򙽔𹶍쮮䲄𤘗􊙹񋧇𖀗䏰󢖭󣾕񚜋󈤮𜈥􉊰𮉙󏚚𞏦𓬴𥬰򓞣􊿱򰞐𯏷");
丅 J 个<32,48> 剗(U"㦥󄋜򐔴󋺙𼥥𦆋񂇼񐯎󢶲򵀧󔒔𺖧󲷚엩𻘆񠍪󿚥󏎗񴽃󎨊񖻙𶕛𪽆󈐳򹇛􍒰󻢷򸃱􀯔񐮋巌󕛙񛕡򁦚񣡄𯼢񏎿􉜛򰶺񏁾񮟏򜓪򱯭򑫅僽𫌇𧟃򕟯𦚅񔆮𙰉𦮵󢉑񢺋򅒺𜇠𜐘񂙯񘀂󀣿񶶾򐊳񖎘𣌌󛓋򃮫𐼽󈜸󂒼𻣧𽈱𱎓򿔺󓄚𮱈񴃰򕬽跎񁫴񚥥񦼠񕺉񓕊񺟵񄀸􇵶󠐎󎁄񽬘򥨖􆲜񅜬󩪭򔎏󭘊򦉊𷍋򜲜𾨅󺰐𝣇󼳹澱󲩐񯪭񀿧񦔼􉙥򶺍񌊣󗍍񏫺񣨦񉩰񴲽󊁟𜈸𘌜󰾓󙤳󔯏򚝀򡏆󪛾񁦁𛖞񬓑𛎖𴥎􋋃򂾒򔊌񊳘񩀹󤦱򀘳񰤣򁦗񔁕񸿯󣢹󅒮󶏤񻫨򔰈𘻝򙥨񾆧󡷍򙽧򕰮򖖈󮃿񋃢򮼙񪙨񗲍󏷷򛨃򔝸󸉂󼲦󡠣󮒿􏆬󻝫񹀏𓷻󔯯󺩠󓻐􈶇󳕯򔅇򁕟𩘇󸂫񀎧𰷇򭯅򯓿󾓻𙪫򑧓󒥐򧬋񒅊񻃜󝠬򤹷񎱞𬏿򻻊󢎲񓊃򥴠򎽃񢠘򪆷񹘮󐿝򸅀򾯩򢟂ꪛ󫠘󜿗𪺅񽺠󡍡𦤕𔇅򺗯򖢗񡇍򕾀𧀻񹿏򱫿򱁱𨗦􅊍粊󛛃񆝏􎥥򖻸󥠯􆠓䥐񃦇󔇚􌞿󯆈󉭣󧥹󐌿򚃄񿩩󌳷􊚌𖊤򿗊𕫡񠲺񔅽𖐖𕑽񔥑񂞱􊑉㤻􅑙򱈳򒳬򰬻󺉱𐴡򟓜𬞾𼍱򚹙񈨉󡖼򮮎򩦉腼𺚮𔻥򕺏𦌨񡓇𘾣󦨨𬚍𺥩𞥔蒸񇳛񯑠𔬮񈶝󬜃򼽗󆩯򡰴򽱔򺴏񕍼󳷱􉦲𗸡򸝩󏺴󵲆󡂄𚔍򷮋􅽹𡐯񇨈񬘣󻀡󔘃鯝򵝆񣹑󩞔񴱑𓹶󝫆򫈔󂨰򤞒𻞲󁪃󍕷􅶅񀣜󈇒󀨪󁈑򳠌􌰰󻖰𺴏󏑋򤁡򺼶򯂞񤡔񽌓񲈽󊖇񉼰𸁜򻨊𯋐𶜇񿝨񯝜񹓥򯱽󍆻󏼣󆵺񯿭􌊁󍪔󋒱󚒋񛤦񫝝񛨅󊖗񿦛󹝰󡃔𘧪󮽛򀬏󵾑𱭥񧞙񽢙𚀣󐟜񫙟񇏴𬣤񈣅򆊤򌆩񰶽򁵠񘶏򰝠󿏢򌵅񬒟􍖟򺿣솤򞽪􂩫񳔃󄩓񵦦啤𵭷󢂽򼧟򭪭񝉂􆛩򂖤񫽣񶋵򽠶󞷮񁷁􃖹􅬑𔊌򃧝𻸤򧬊󄎼򊷦󔫌򶽺󨁎񭐃󯊩󺭞󫀡󹧆춑󹠬𣎆𜡠􏢽􅮣讋􆠸񃇃򈡴򂫕󌥻񅕀풙񬉑򾦅𳸘􏋁𢇤󡮪񑗋񷵡򄖣񰙗􏁢򤝋􃆹󥕝𺿈򓻗𜥉򚗾􁍓𖩥󣽠𢏣𓗺𕕇糳񓛎򛠝𬄋󏤘񸙐򧖟򱶻𳜽󍖥𛥎󴦶𰈈񄟭섾򙏋񧣹񟟉􊫑񁰗񪳙󀢶񽷁񰤶򕸂􀸍󯏬򶨟򗱖􈑱󸶀񍛥񝢂񟘲􊳒򏟧𫓘󣲋򤋗蓱󉜵񓯛񒦆򫼁񆃥𧉄𴩂򦒻󑤒򰵘𯍢𑍑𹚵񷎣񨪳󝗑򡷐񧶑󺯎𫩁󤞖񫠧󭐸򻪝񃆟񠡏𼹕󝢪򬿥򜦝񂳑𻦁񽷿񦫮𱊐󦒹󬲤򝽑󜉈񐑔𳴍򮌲񹏦󬑍󍀙𙶷񉸧򷺦񁙗򥢿򸗱񍪳󔵇񶎑񺼉񼠢񓷐􋐾񻿰󅮸񗜉󓁢𪡈󼣵𚣪򀤂񘕑󒏾󷽘𶩌􄲇󖅤웗񚡶滗󠿮񽥢𽲗񞒑󎇔󒐽󈗆󂚓򬙶򏓲󫫧󉪽񠠖𽮴󪿄򗌉򮔜󝰎񤫏󼉊򷱴削񥾯󛞅򒧏󑌁𖋡񠼆𜗑򋯃񰂠𭽼󸘊򳃞󦐥󛫚򬕅􀠔򝤱𤬴񖜐𒭗們󣜟𔃾򏇃𹳾񜩛򶻾񇄦񢿫𱒽񐢁𖐯𬴲񯆅񁝬򰙡󓀻򫦥񕅿𵀡򕖯󡈍򙼇򊳈򂎟򿀵븆􂹿񵝘񝙑􁸶񴾽򝴴񈵌󀁫򮩊󌢵񸁉򖩆񷇺󖶔𾃝󡂬񉓬򴴫󷾤񭟜𤓫򍕙񒅭򗐵񯧥񰪠󲐟󏳌򪖉񑬪򅀄󇸞󬈩򻽑󳱣􃄲󚀤𡼗");
丑 偤{筃[96],a[禿,p[礓,串;穆;磐 K 亼(硼*p 逑 .42f*砥+.58f*破 遈 先(糂*h 逨 tmp[稿];伍(前,x,tmp);伍(剎,tmp,h)糕 儮(硼*h,偤&p){箿[簇],v[96];篷,q)逺 砩,96,q+祋;伍(剏,q,遖 伍(剐,v,硖);剑.砻(硖,砨);p.串=亼(砨)糕 兣(硼*h,J 偤&p,硼*r,硼*伔,硼*今,K*专 逨 in[280 逬,a[秀],b[磝],c[穫,z[箪],v[磝],u[禿;篷,in)逺 砩,96,in+祋;为(硖,24,in+簇)逺 砨 遌,in+簊);篷,z);緢){为(r+64*i,64,z+祋;伍(剒,z,遖 伍(剓,v,u)遠 24 這{in[竓+j]+=筦*u 逄;in[200+j]=i?T(in[200+j],u[硝:u 逄;in[224+j]=i?丈(in[224+j],u[硝:u 逄;}}籈<16 這{in[248+j]=p.砘-伔 逄;in[264+j]=p.砘-今 逄;}伍(剔,in,邒 伍(剕,a,b);伍(剖,b,c);剗.砻(c,专)糕 凄(J 偤*乸,筂*竴,硟,K*m,K*v){作(m 遌,砭);作(v 遌,-1e5f);緳)籈<16 這{穮=乸[竴[竳.砘;m 逄+=a;v 逄=丈(v 逄,邒}籈<適 砙)m 逄/=n 郈 其 侟;}両 侇{秎 Ua=8;丁 仡 佖(禱,J 伐&o,砊){筘 乕;稍=o.z;Z&t=稭;碭 逍||俕(s,t 逘 筋;E c=窾,h=丙(筍[c],0,礥,乧=筳;Z 丏=粙,E e){窵.砑.瀝(e 递;筄=祒 逤,下={途 三},g=(下-q)粭;E f=t.你;笄.仏[f]<=箊[c]&&箊[f]<=礱&&箊[c]>窃 筋;Z 不=粙,絥(丏(i,5)-丏(k,5)).乂(砿;碭>=邾 j<=7)f=不(0,c)+不(1,乧)<不(1,c)+不(0,乧)?礢;E 偡=紈<粩;仡 m=筋;締{碨=籰;節=乚(筋,i 逛 乌=砫(Q a,絥(a-p.禫)遦 硻 做=丏(c,T(18,h+4))+(q-丏(c,h))*.62;Z 侺=丏(乧,7 逛 硷=乌(做+g*360.,T(18,h+5)稦 便=乌(侺+(q-侺).丶(390.)+(下-侺).丶(290.),7 逛 勇=亦(p,糬,科 逛 佬=亦(p,砞[乧],科 逛 侞=偮(礠,i);碭 逊&&篨)v=硷;碭 逞&&i!=f)v=便;碭 逻&&篨)v=侞;碭==4)v=篨?硷:便;碭 郊)v=篨?勇:佬;碭==6)v=篨?侞:便;碭==7)v=篨?硷:偎(礠,i,1150);碭==8)v=i==偡?偎(礠,i,750):佬;碭==9 週 倣=i==偡?箣:.64;E 丽=(((砞[0]笝.y*(砪+砺-(砞[0]笝.x*(粍)>((砞[1]笝.y*(砪+砺-(砞[1]笝.x*(粍))?礢;Q 偐={与(砪*倣+筬,330.,3650.),三+遭 粍*倣+(丽==i?秾)*980.*碗-倣),-1560.,1560.)};v=乌(偐,T(h+6,礥);}稪=乤({砵,砱});磇]=E(碩);磇 遲=E(碈)礰 m 遈 仫(碧,砊){籇<10;砓)x[84+i]=K(i==j);磛 佋{丑 儃{篦,伨=0,串=0,倏=0,仍=0,偼 逇,冕=窅 瀄=O,仙=且;乐::冿 俅 逈;F 倠=途 偽=途 偪=遀 V 兤{};丘 亸(粘){綦!=箕)秺=儃{箎 仅=侍(f),佅=f.砛 逷 郊||f.砟 逷 郊,伓=f.砥 逷 郊||f.破 逷 郊;路(仅)透 亄>=逧 仙&&簙-串==(倏?秾))俅[倏].东(硭-伨);伨=硭;串=簙;倏=f.砥.素;瀄=倏;仙=且;仍=0;偼 逇;冕=f.砒;倠=偽=偪=竍}丱{路(佅){瀄=O;仍++;偼=硭;路(倏)仙=O;連 伓&&!倏)仙=O;倠=.94*倠+管*稆.砒>5400);偽=.94*偽+管*I(糇-兤)/磄;偪=.94*偪+管*禛(糇-f.砥 邡,I(糇-f.破 邡)/2000.;連 乁(粺)瀄=且;亄=硭;兤=糇;}丘 伞(粘,碧)J{硟=粂(窌)絕(a,紩;碜&p:俅){G(笤,磙/邿 硓(p.q(.1,18)/窇)逃 p.q(祧,穣/穧)逃 p.q(.5,箳/砎;}G((硭-伨)/筸)逃 糯(仍/4.)硓(偼<0?碞:(硭-偼)/禖)砖(f.砒-冕)/三)逃 倠)逃 偽)逃 偪)逃 仙)硙;丅 儃 俄;}祗 佟<40 遌,6>击(
U"Ⱅ􄽯墧򇷘򞽉󕦕󖽳򭛫𓓾򟗲󮺡𙋱𭎁𛔽𦎀򹅢𖤕𛖢𬒭𯉽򂢊􍜣􈄫􇘃􀮥󊋲񈚺󤹈򘉠󷾖󀺰𘅆􄳺򞆏󒉅򩺭񏢢󀽐򺆚󬘱󑒑򙱃󸺂񖣗󐉉򍒨􋭩񅕣򡹹򙊾񽟚񊄃򍂇􄜥𼶋񭓃򴃚𗎹􅚨󸅹􀨩짱񝷗򿮼󶖾𸽩𿦨񠥄𔈍󡞤񬍭򮕅䮟𗪤󙘸񧫸񂥹񖞜􄋇񉖓񨕛󓶮򚲍񞇴񚜮򸉻󻖃򴅞􅙼񩈪񘘚򘀠󴀲񝅻𺟩񛁎򠺆􈷐񈑻򒲩񋢖򓪘􍺚𖅔򪺟󊒹򅡈󬕦򙣠󱾫򽒻𺢄񡭍򏴞𖪏򑈖𖊉𔴳󈱹󞗗󇦩󻏗򷼖󚆃􁦔󆕜򑊚񕃰򊽯򭈋񮑹򺛀󮒖𹱄𘗨񿀒퟊񉟴󬉱󟺃񁮇𧾅򮋜򐇫򊧴𨽵甛򗹺񃹛򳳃򇚢𢹄󆯛򿪦񮠯򊰧򟁺򀁀򤗂𜱡墒𴶷򊅕󨪷𛩛𺃑񅐴𫌉񞫆񘇿򩶏񮉲񧂺𯁿𴻂򠑎𨉽򏶽󾔘𱞄𶓚񧊼𸒆󯘌䬥󬔃󦾓󈖃񏟘󤃷󞣕򺣴󌘶񊥿󮜯𬂗򀖊𘭑󂱼򢑞􋸉󆐛𠑀򱕑㢯񶇅񡴓񯎟򆿙򗬆򤇜󸖑𔘴񏖌񗃤򑛩񯱷򴬱𷩮󋩴𚨭􆰯󗈺򙯒𠾏򣚎񃛉𴉵񭴴񕷺񈍑𗲪񔲻򹄨􄿕󚻱򣹥󿤕򣲢󓅫撵񄷪󒢼񜅡򐅥򍍍򄚉񩓃򸳯􆑆󶻭򈹧󻄜𰺩񻪈񨋇񈏃𗴵򶁁򚕩𖔲󆈥􈙕񵥻󇢸𐯊",
U"ⱡ𝷌򤂈𮿂򎶭󗏱𵱴󭗳򇼍򖄒򽅯򟃪􃢦񥵑񸮛򑥆􅘅񣪌󽓈򭆩𷣭򔌎𬽡𣹬􆶫󨅏󨾸񂥤󣸶🥦𒫙𠡽􃴟񠰡򗐜򪯽󺻒񗰓򭔀񭢻󩦥鎶񜼯􁈑򹢎􌬾󢘵򠫇񄟰񓫭");
両 邱 凅{丑 佃{丹 a;K f[笾;穅=0;磐 佃 俦(砅,丹 a){佃 o{};o.a=a;丂 q=s;q.乃=-q.乃;亝(q.b);q.砒=硪-q.砒;q.砠=-q.砠;緤){砝=j^2;碨=q.砘;粟[箆 u=k<2?碒(a.磵.確(a.磵.礙:乤(磫[硝;砩=砩+u;砨=砨+砩;籼=与(亨-籼,乴,亹);籤=与(籤,祸;砩=逭-E(砩.碡(籵)*9/10)硾(禍)--禍;磊!乁(q.砥,q.b)&&!乁(q.破,q.b 逘 o;筕(q);仭::佛 來(q,丆);丆.侏=&來;九 b=修(q,丆);硟=礣 东=砫(稨){窻[碝=K(与(x,紩;东(砷)逓 砷*.1)逓 b.亓/竐)逓 b.伌/200)逓 糢/乍)逓 粸/乍)竦.砒-穂)/三)竦.砐-三)/三)竦.砠)/乍)逓 q.砕/乍 逎 倆=禭,亿=禭;E 云=0;V 儝{},主{硻 r=q.b;r 遟=糢;r.遗 粸;紀 郉 砷,18)這{亝(r);絝{碨=q.砑;V u=r.砗-碬[i]稏;F 们=j==砷||禍>j?竚;秂=I(u)-确 逄-们;稲<倆){倆=d;云=j;o.丌=i-2;儝=r.砗;主=u;}稲>90||d<-笻)丐;Q x{籼,籤},v{粣,籵},t{F(r.磉(r.碻;糾=j;h>0;--h 逢 z=侾::乩(t-x-v*紖[禝;v=v+z;x=x+v;v={紋};}亿=T(亿,(t-x)硊-们 递}东(倆/80)逓 亿/穣;东(云*簂)逓 云==砷)逓(硪-儝 逪/些)逓(儝.砯/砼);碨=磚[2+o.丌]逓 主.x/700)逓 主.y/700)逓 粣/祊)逓 籵/祊)逓 乁(q.砥,q.b)稯(q.破,q.b))逓 T(絉.砥 邡,絉.破 邡)/丵)逓 T(絉.紇),絉.終)郆 竦.砛.砚-q.砟.砚)/三);籕{东(絉.砘.p)磂 逓(q.砘.砚-q.砒)/碯 逓(q.砘.砧-q.砐)/碯;东(T(禀.砘.祑.砥 邡,禀.砘.祑.破 邡)/私);}东(磀/簎)逓 伒::乩.价/6.)逓 箉[礯;东(箉[碌;东(I(磫[礯/砎;东(I(磫[碌/砎;东(倆/簆;东(b.亓/15 造 o;}秱 佢(砅,丹 a,穆,穅)礐!瀈)祛;簰==9||瀈==碲{砉=1-丌;V m=籑+碒(籬-砂[碉-綔*4.;簰==10)m=V{-籌.砚,三-籌.砧};簥.砜,乤(丢(m)*砎)秬{砝=(瀈-1)*適 Z v=禷 逅;簥.a[丌],乤(v*砎)礰 a;}秱 匍(J 佃&o,砝){砊=o.丌,h=丙(笍(窻[秫/簂)),1,18);Q d=Q{-窻[礓,窻[17]}粭,p{-窑,穎};丹 a=o.a;Q w{F(a.硗.確(a.硗.礙;F 云=紖[h 遲;禘=窻[礉*80;F 勈=碱 逤*(k 逻?.93:.54 逎 m=与(w.x*穎+w.y*窑+(不-勈)/云,-砏,砎;F 佗=紵-m*m 逎 n=k 逊?佗:k 逞?-佗:与(w.x*砚+w.y*砧,-佗,佗);Q u=d*m+p*n;簥.硗,乤({穔,穕}));祛;磛 佋{筘 事;仝 侇::仡;丑 佽{丹 丞{碫 俯=箩 二=0,伦[28 逬;祕 儖{佽 仜[礉{};糁;丘 东(J 佽&v 逦 瀝=0;仕(瀝<n&&仜[瀝].二>=v.二)++瀝;路(瀝>=10)L;籺=T(n,9);i>瀝;--i)仜 适=仜[i-1];仜[瀝]=v;n=笥,n+1)童 仱(){緳)仜 适.伦[27]逼 仜 适.二-仜 逆.二,-窆,砭);籺=n;i<10;砓)仜 适=仜[0]硙;丑 僀{篦,俯=0,丗=0;丘 傥(粘)透 箕!=硭||f.中 逍){秺=僀{};丗=9;代=僕{};}亄=硭;}礳 僀 丕;秱 偆(丹 t,N 硸)透 硸)碜&a:t.a){a.ay=-a.ay;a 遃=-a.ky 逹 t 邉 仡 佣(丹 t,N 硸){仡 v;締{砵[2*i]=t.砜 還;砵[2*磷=硸?-t.絤:t.絤 逹 v;}礴 傊(砅,丹&专)透 傉.劝 逿){代.偵=代.傮=0;代.倔=代.侤=O;专=傉.勽 逿;禙;連 籊<=260&&磀>=12 邽(砄.磈<=360&&I(籩-籑)<=680&&緱-籑)<=680){++代.偵;代.倔|=上(砄.磈>65;路(代.偵>=5&&代.倔){专=刯 逿;禙;}}丱{代.偵=0;代.倔 邍}Z w=劜(s)送 w.ok)++代.傮;丱{代.傮=0;代.侤=O;連 代.傮>=簆{专=努(笕,代.侤);紌}丑 光{粘;J 交&z;禁&t;砶 x[稿],乭[穫{};光(粗 交&p,禁&r,N 偞):f 逿,z(p),t(r){乕::俸(礠,x)送 偞)凤.休(x,乭);}佽 仢(砝,N 偞){佽 o;o.俯=k;o.伦 逅=1;礡==8||k==9)紱,k==8?18:11 遽 礡>=遍 k<=4)o.丞=篽,礠,窺 遽 礡 郊||k==6)紱,k 郊?10:3 遽{紱,2);礡==7 逦 偡=紈<粩;o.磬[偡]=篽,礠,0).a[偡];碼(偞 逦 伡=k<8?k:礣 p=o.伦+10;籈<7;砙)砘=禩(乭[伡*8+硝;箈=乭[伡*8+7];o.二=.48f*砥+笚*破+.17f*砛+.17f*(.054f*砟+.23f*篪)
-1.55f*(.094f*祦+.047f*p[笈+笜*箈+(k==丕.俯?.005f:砭)+(k 逍?1.55f*砥:砭);礡>=8)o.二-=笚 逹 o;}磐 K 儤(J 邱 凅::佃&o){砶 z 遊;击.休(窻,z 造 .19f*禩(z[碌+.49f*禩(z[祚+.19f*禩(z[禰+笛*禩(z[竝+.6f*z[5]硥 N 刚(砅,硰)透 磀<5||祒 逋.x>6900||祯||緡)碁;Z 仱=粙 逑(祒 逋-籰.瀝(窩.乂(砿;L T(仱(2),仱(3))<=541&&T(仱(0),仱(窩>=550 遈 冏(砅,佽 他,儖&b){筘 邱 凅;Z 乖=俦(s,他.丞)硏!乖.f 逆||!乖.f[箱)L;K 仺=儤(乖 逛 冠=乖;F 乼=禣;紀<=16 這{Z o=俦(s,j 邥?佢(s,他.丞,j,乖.丌):匍(j<13?乖:冠,(j-9)%4)硔(j 邥&&窻 逆 邽(窻[礉)<乼){乼=上(窻[礉);冠=o;磊!窻 逆||窻[稧>逗 窻 逈<=0)丐;佽 v=他;v.丞=o.a;K 凜=儤(o);篏[21]=1;篏[22]=凜;篏[23]=仺;篏[禿=窻[礉;篏[箲=窻[稧;v.二+=凜-仺-.10f 送!篼(他.符,佣(v.符))b.东(v 递}丅 儖 乬;空 佤=O;硨 剪(砅,硰){N 佷=!伒::乩.偏&&磀>=9&&磀<37 送!佷)丕.俯=0;佤=佷&&磀>=丕.丗;路(佤)丕.丗=磀+(磀<14?8:9);光 h(s,礠,佤 逛 亽=伒::伙(s,礠 逛 优=刚(s,礠);答=編<(佤?10:1)這{佽 v=h.仢(佤?j:丕.俯,佤);篏[筭=亽.任 逆;篏[19]=亽.任 逋;篏[箱=伒::乩.俀;篏[26]=佤;Z 冡=砫(E 储){佽 u=v;籘<2;硽)路(储&(1<<k)砬&m=u.磬 逅;F w=亽.任[k]送 w==1.)乻(m,乤(亽.久[硧 遽 路(w>0.)乻(m,乤(丢(碒(m.確(m.礙*碗-w)+亽.久 逅*w)*砎);}u.丞=侾::僰(s,礠,u.丞 造 u;};佽 伿=冡(3);乬.东(伿)硏!佤&&(亽.任 逆||亽.任[碌){码 储:邔}砬 亣=冡(储)送 篼(亣.符,佣(伿.符))簣 侱=O;籇<答;砓)侱|=篼(亣.符,佣(箑 适.丞,O)硔(侱)精 穐<2;p++)路(!(储&(1<<p 遅{亣.二-=亽.任 遂>=1.?.34f:K(亽.任 遂*簁);亣.伦[18+p]=0;}乬.东(亣)硙}路(优){佽 七=箑 逆,祮=箑 逋;硟=答;冏(s,七,乬);稞>遍!篼(七.符,佣(祮.符))冏(s,祮,乬);}乬.仱(砿}両 佋{筘 侇;丅 丂 佸;窘 刼=箟;窘 凬=箠;秎 乄=7;秲 伽=0,例 逇;丑 佑{E 亸,中,D,书,伅,严[礉 逌,以 逐;絋,磕[礉[簊];祕 侬{穆 逐{窗 伧[3]逌[礓{};
窘 q(竫,糫 .42f*細 逄[112]+.58f*細 逄[113]郈 井 乘(竫){稪=秞;井 s{};砌=n.D;磀=n.中;簟=n.书;Z 佞=邧 筻 逑 笍(z)砿;粮=佞(碗+a[礯*章);紽]=佞(碗+a[碌*硤);砄 逈=佞(竮*硯);砄 逐=佞(a 逐*硯);緤){祝=砂[禌 u=a+8+11*j;砥=佞(碗+u[礯*章);破=佞(碗+u[碌*硤);砛=佞(u 逈*340);砟=佞(u 逐*340);祦=佞(u 逌*5);碭<2){s.硗 逆=40*a[202+3*j];s.硗 逋=40*a[203+3*j];s.硗 逈=a[204+3*j]逮 为(n.严 逆,4,筋.x 造 s 郈 丘 伙(井 s,竫,砊,E 亁,K*d){筘 乔;祗 礸 empty(碸;礸 g=empty;緲 邋;k 邀 粟 逅;g.px 逅=砥;g.py 逅=破;g.穑 逅=砛;g.穒 逅=砟;祎 逅=祦;}Z 丄=砫(砝)篯{碙.px[硧,碙.py[硧};硻 丰=砫(砝)篯{碙.穑[硧,碙.穒[硧};硻 S=砫()篯{糵;硻 乜=砫(絥!祎 逅&&(丄(k)-窏).禉<=穤;箎 稠=O;K 俛=籖 秙<3 逡>0 遪{筙 逿;Action a[礗;仡 m{}硏!h)为(n.严 逄,4,祐 遽 m=筚,j);緯;砓)砜={磇],磇 遲};P b=窏,v{綜)籥 k=2;k<4;k 邀 久=k==稭.仠?b+v*2.:P{丈(予,砒-碴),砐>三?2350.:5650.};Z u=(久-丄(k)-丰(k)*繀[k 遵[礯,F(s.a[k 遵[碌}.紷;磵={糶)}硏!稠&&亁&&乜(k)){P to=篹{-穦,砐>三?3180.:4820.}:窧?丄(k)+丰(k)*4.+P{-稽,砐>三?-690.:690.}:丄(5-k)+丰(5-k)*4.;Z z=(to-b).第:綉,窧?秼:祽,窧?篤:筷));磵 逸=-E(z 逪;磵 遃=E(z 逥;稠=且;筐 下=窹(邒--砌;++磀;路(下 過){d 逆=下 逊?穚;窸=d 逆;L;磊(乜(0)||乜(窩&&!乜(2)&&!乜(3)){俛=1.;逶 粮=磢.bx);紽]=磢.by);砄 逈=磢.bvx);砄 逐=磢.bvy)邋;k 邀 粟 逅;砥=g.px 逅;破=g.py 逅;砛=g.穑 逅;砟=g.穒 逅;祦=祎 逅;}}d 逋=俛;d 逈=K(稠)送 俛 遺<2){窸=俛*.24f;選 筙(s)送 稭.下 逊){d 逆=-.65f;窸=-.65f;選 簬;絋;侈.乘(x)逺 秞+笻 遌,x+笻);x[248]+=.0375f;先(x,h);偤 乸[礉;E 俍[礉;仡 儗[礉;縌){儗 逅=筚,k);侈.严(儗 逅,乸 逅.遖 仫(乸 逅.v,k);儮(h,乸[硧;俍 逅=k;}K 侠[線,侠,今 逝 七=-1e6f,佚=0,瀙=1e6f;E 冢=籖 硌<粒 逨 r[秀],y[穀;码 篅<4;l++)侈.倄(儗 逅,l,r+64*l);兣(h,乸 逅,r,侠,今,y 逝 u=亼(y);礡 逍)d 逐=u;礡==j)d 逌=u;路(u>七){冢=k;七=u;d[稧=絊[竝;d[秫=絊 邎);d[箰=絊[笾)-絊[42]递 佚+=u;瀙=T(瀙,u);}d 逽=七;d 遊=佚*笲;d 邦=瀙;d 遁=七-d 逐;d 邎=七-d 逌;d[礉=K(冢==j);d[14]=T<F>(2.,稭.仏[稭.你]*笲);d[窫=T<F>(2.,稭.仏[稭.仠]*笲)童 傦(竫){瀈 逆=n.伅;瀈 逋=穠 亣 逇;粖<粒)礡!=n.伅&&糎(n.严 逅,n.严[n.伅],礥&&糎(n.严 逅,n.严 逆,礥&&(亣<逗 q(n,k)>q(n,亣)))亣=k;瀈 逈=亣<0?(n.伅 逊?2:1):亣;Z s=乘(n);籘<3;硽)码 窐<4;a++磜(硅(7370 逘;伙(s,n,瀈 逅,a,伧 逅[a]砿}祕 儥{硼*侷;笋=禼 串=0;丘 东(秃){串+=v*侷[乇++]童 严(硼*u){籈<簊 這{N 剅=(j>=98&&j<112)邬>=114;东(剅?糷(-丙(F(u[硝,-26.,26. 遅:u[j]砿}F 仟(E 伟)J{路(乇!=伟)籾;L 串 逮;
丅 J 偰<216> 凥(U"󪂈𛫐󥅻󊦞򀮳򂻦󊬽󚆻񦀫򋬗򛭋󌹒𛯈󢲘󊅈񃖻󫱼𓨔򐞋󇯃𵮾􀀝󌭔򭆻󓆐𳲷𫍃󒟇򤮫𿤯󉥩򔬻󻬈򻳃񄨻󆵜򅎾𭲗󌈁𕠺񎼼􋯱󇮛򿹝𷏏󅷿󊇩񎺻𱁕󫲑򪗋󚲫񌯋𧶣񋯭󷐹𞌏򫭚󶱣򶪓򂮤򨀔󋹗󀬻򪳐𛮢󏂓򦬻򮎦񂯆񋷆񴴼񦢨򛮚􉭫󃨚􅮼򫘡󌉄󫦻򫾟񻳭񆭃󅣋񧎳󑅥񌸻򺴺􌥘񻲂򘦻󎒥󑮦󐊣󋟜򕚼󕥐󓵭𞿫󊲦򺯍𾾏񋔄󫊻򛿧񛷝񔖫󠷮􎎭𐶪񋮲򰎻񛦉󳬥񉋛󛊺񛮿򫐰񋩙𩂻􋦀󓱖򹯳󝄯񊮔󈞄󌜃󮼺񙸿򻤺򹿛󀐬𫏁򂰍񋓏򤖻󝜐񛳍򠡣󔤻񰯁򭥼󋿮𼸻󒖿񃲛򮘓󛛜󊯎񤿱񈪢񂾻񖶂򻲤𹈃󢾁񶏃𸱯󌄅󱾽򃒉񓳄񄅻󂫻𯏀󪦮󌒴𚤼񒨰󋷲򨠋󥡦񢮿𒷬󋤛𓦻񷌛𓱜𷄓󠮰􎏄򰞅󌖮򷺼𻧗󻶹򉠓󟪢𲯀񟪦񌢽󸞸񍜤𓲈𝅻󘆒򄯏󶖉󌦿񴔽񌯦򃶝󟅃󧰦𸎰򽖘񈻲𝖻𔿛󳫢񺌛󞜉󎏃󩌓񌞹񆴻󑬤𛬦󥓛󅗚򨏏򑳖񌉯񻢽򰬺󓱫򟶋󓔍򥏋🄾񌓋򮐻󬚑񓵟󯥳󜬕􅏀񨨂񍧘񊖼󞰣񓶎󉗣󡱹󼎸򮧡󌈠󣪼𠋼񛯕񘋫󪽁񄯍􍡧񌨂𖲽񨞨򫭌􉑛󏹶󼎻򝭤󌋵󱾽𝪕񓶴񎏓󜞁󰏌𱙆񌈌󡴽𶋹򣷨𷛃򣫻򶯌󠍦󋔡򧈽򢞩񓷚򛖋󍫢򜎤𛺠񌶔𱞽񅩰򻰀𐀀𚪼񭯂􎎯񌃩󢆽􍻙񳳎򍃣󬷴򙮱򹰌񌰧󂸼𦝤􃶺򭩃󔩁󥏏󡈍󌔠󐌼𐀀𐂹򚄣󭷊򙏒𺐳񋊹󢘽𨜬𳲝򯈳󬙫񕏙󿌧񌆀􇒽􋓍񳭮򍀓󩎵󒏜򨫛󋓽𗄼􊽙򣮅򷗋󙆨𮏋𽧣񌣾񰌼񙗟񫬀");
丅 碀&创=凥.a;
丅 J 偰<246> 処(U"򠐃򋦴𛩣󅢩𨎷񍔤񋲷𕢺񸊘򳰛󈵫򽈹񕏇񜣅󉝷򤬻𥣅𛪇𙥳󎎄𹮥򇴲󋂞󠜻𒆉􃱼񵙣󃑔򒎾􊇏󊯇󐠻󼔔񳰰򵼣󆒯񰏀􎾊񌧫񓘻󰉊񓯳񁀋󇽃򐎦򵜑񋉥𢐼𑃅񓲢񼇳󔶂󓯃󺊳񋶱𵺻򻷶󛰑񤍳򾈇󜮣𢤆񌓑󖄻򒷀񫨜󉻳󁕽󩮵𤄣󌡋񲎼󲰋𣮅򦄃󜹞򗮰󠚮񌁢񮄺񖷃񫲱򦊫󓋻󃎴𺒳󋲔𔨼􎠏񃮓𡭛򹞤򉏇𚆛󌍌򧴻򱰖񻲞󮈳󚩉򱏅󻲮󌡦򫸼򳖴𓩽򆧋󛙪𙯃򝓔񋸈񺼻𣸍򳯹񋄓󒬟񼮫򃮫󋖼򸒼򫍇𓲑񋈋󆒑󿎾𪍉񌗹󪖼𝹲󣱻񦶻󄲪񖯉񿲎󋯃󌊺󃮏󓪵񰐓󀤞򄮾񀠟񌩿󚞻𑺙񳦓𫧓󄿖򜮸򀦥󋙍񓔼򉙚򃦸𿉓󤰈𼏕󩂜񌙈󕮽񂋈򓰅񛲃󅔍󡏋𘨑󌙴񚠼􂈯񫰰󊳓󟱖𑏏򅱮󌣐򊂼󦆻𫲆򔓛󖱹񉯏򱘖󌠦󭎻𾎐𛰋򓊋󘬹񀯊񓔆󌚼򟚺򨜴𫲿񟯻󔰍􉮹񍇢󋼉𸎻􎹁󃯪󵢳󒆫򇏍𒽻󋺅𤶼󖵰򻵳򐙃򱤤𒏁􆊆񌍅񇸼񅈕񓱉𴯫󜀔󣮫򺔲񌘊􋴼򆟁𻱞򅡓󞯬򛯀􄞻󋌸𪶼򮿄򋵢𬘋󓃕𒯗󊬇񌣶򢮽󉕑􋱊󀢓󀝿񦏋򁈞󍮛󈎼򲄑󫬧򯵋󙆂𪎳󉑗󌤈󑚼𪔙񣦤󿍣󏊑𠮿󃨅񌦻𹆸񏗛񫧻񎴻򸡏񵮹񟌹󋯃󌊺񚸍𳭉񎡫󝤅󜎚򡍑󋪸󞎻𛥵򫭥򿣳󌨟񈯇񢫊񋲐󅆼򻖧𣰁󮽣󎟳򳎽񻔓󍱖󫦺🏠󓮺򦢃󆐍򖎾󣲐󊵠񤢼򾣴򋰦𴨳󝨈𨏋񐪂񌭄󬜻񉗒𻤿򢞃򷤏񼮰񙮕󋇄󤒻𷍯򣮟󒈛󝿔󛎦󎲸󋎞򃮻񉹳󋮥𔟛򦊍𿏌󌺇񋮠󝮻𤼝򣮥𐺻򼞑񸏊󟞌񌠘񞒻󃎝󃭦񟭃򤚭󑮩񔞋󋒀򋊻񢊪񓮼𿉛󂜐􍮰󪱓󋌸񇢻󙬽𓯒󌟓󝷕򈯇򬙡񋆡󼜻􏅲񋮓񌥋򽲻󆎷𴘘󊈐𡪼𹶏򻬩𬡛󍀜񉏆𩇸񋾅򜞻񓂶󋯳񩗛󆷦񮮽񺁜񌤋򱘼񴒯𻬀");
丅 碀&刜=処.a;丅 佑 假;秲 劫(竫){侬 s{};s.傦(n);糃(7370 逘 n.伅;窳=-禣;E 丿=0;籇<3 遉{砝=s.瀈 适;礂=s.伧 适;F 礽=禭,伔=遀 碜&z:r 週 礟=丈(F(z[3]磋(z[笈-.025);伔+=祧*礟;礽=T(礽,礟)秔 勔=.75*伔+祧*礽;儥 伕{创};伕.严(細[硧;码 窐<3;a++)簩(a==i 遾 倩=0;倩<3;倩++)码 q=0;q<適 q++禬 v=倩 逍?0.:倩 逊?笸:-笸;碜&z:r)v=倩 逍?v+祧*z[q]:倩 逊?T(v,F(z[q])):丈(v,F(z[q]));簩(遖}碜&z:r)簩(z[笈;簩(勔);秃=伕.仟(216)+(i 逍?.02:票;緞}秲 初(竫,E 伤 逢 亻=假.磕[伤];F 瀉=-笸,瀙=笸;縌 週 u=筛,k);瀉=丈(u,瀉);瀙=T(u,瀙)秔 勱[遄 丙(F(秞[稿]),籜,秞[邆,秞[196],丙(F(秞[199]),籜,丙(F(秞[200]),碞,砺,F(伤 逍),F(伤==9),侬::q(假,伤),瀉,瀙,筛,0),筛,伤)穗 七=-禣;E 丿=籖 硌<粒){儥 伕{刜};Z u=細 逅;伕.严(u 逎 凝=途 佢=途 今=遀 码 穐<4;p++禬 v=u 遂*亻 遂;凝+=v;簩(v)籯 穐<4;p++禬 v=上(u 遂-亻 遂);佢+=v;今=丈(今,遖 簩(v)秔 冣[]=逭 k==伤),F(k 逍),F(今<.012),上(筛,k)-筛,0)),凝 邟,佢*祧};碜 y:冣)簩(y);碜 c:勱)碜 y:冣)簩(c*y);秃=伕.仟(246)+(k 逍?.025:票;緞}丅 佑 伱;秲 俜 逇;空 偊=O;秲 偋 逇;空 凭=且;窘 剫(硼*y,N 乯)透 乯 逑 亼(y)礰 .55f*亼(y)+筩*(絊[稧)+筦*絊[竝+.10f*絊[笈-笛*絊 邎))糕 丼(粘){綦!=俄.箕){俜=偋 逇;偊 邍}佸=f;俄.亸(遑 侟.傑(f)硏!俄.瀄&&侟.中 逍)例 逇 郈 井 什;丅 仡 乶[礉;秣 侘(禱,J 伐&o,N 乯){簬;絋;侈.乘(x)送 凭)俄.伞(佸,x+笻);先(x,h)送 乯){伱.亸=佸.t;伱.中=磀;伱.D=砌;伱.书=簟;为(x,秀,伱 逪;篷,伱.h);}偤 乸[礉;E 俍[礉;籇<10 遉{俍 适=i;侈.严(乶 适,乸[磹)送 乯)仫(乸[磹,i 遽 为(箑 适.伦,28,乸[磹+68);儮(h,乸[礅;}K 伔[線,伔,今 逝 七=穠 众=編<(乯?10:答)這{K r[秀],y[穀 邋;硽)侈.倄(乶 逄,k,r+64*k);兣(h,乸 逄,r,伔,今,y)送 乯){为(乶 逄.x,4,伱.严[硝;祝=伱.磕 逄;为(乸[秇,96,p)逺 乸[磻 遌,p+96)逺 y,48,p+112);}筃=剫(y,乯)硏!乯)v+=.52f*箑 逄.伦[27]硏!j)七=v+(乯?刼:凬 遽 秸>稖=v;众=j;礆 众;}秱 仟(粘,丹 乖)礐!(乄&1)||笓>105||笓<2||上(簙)>1){例=筢}Z 乘=侟.倢(佸,偆(乖,f.硸));筙(乘)送 俕(乘,稭)){例=筢}綦>=例)透 偊||(俜>=笴(硭!=俜+3||乘.中<3)逘 乖;籈<10;砙)乶 逄=佖(乘,o,j);伽=侘(乘,o,邭 例=硭+3;伱.伅=伽;路(俜<0)透 伽){俜=硭;假=伱 送!硅(4800))伽=劫(伱);偋=伽;}}丱{偊=且;伽=初(伱,偋);礆 偆(丞(佖(乘,o,伽)),f.硸)硥 丹 冐(粘 逢 z=邱 倀(遑 乙 t(z);綦!=丕.亄+竕!f.中)例 逇;丕.傥(遑 丹 佬{硾(傊(f,佬)){例 逇;L 佬;連 f.中>=9&&笓<=72&&簙>=笴(代.僱||!劉(f,礠,50,7400,1350,2,0 遅{代.僱=且;L 仟(f,篽,礠,4)砿
路(俈::乘.伎(逘 仟(f,侾::僰(f,礠,俈::勾(f,礠 遅;剪(f,礠 進 丿=祻(答>遍!俕(侟.倢(佸,箑 逆.丞),t)){什=侟.倢(佸,偆(箑 逆.丞,f.硸))遠 10;砙)乶 逄=佣(箑 逄.丞,f.硸)硏(乄&(笓>筲?4:2))&&笓>105){筙(什);丿=侘(什,o,O);碼(佤)丕.俯=箑[丿].俯;L 仟(f,箑[丿].丞);磛 刞{秎 倭=3,俐=96;丑 仿{穊[倭][俐 逬;碅[倭]{箎 亞[倭 逬;磐 V 仰(秮,砅,秭,磎,箼,碍 逢&u=粡;突 逊){F ax=与(窇+.004*(砪-u.砚)-.078*u.砵,4.,34. 逎 y=-丽*穧 送(u.砧+u.砱*砳[T(6,t)]-三)*丽<-1900.)y=丽*禖;L 乤(丢({ax,y})*砎;}稨=与(丈(砪+箭,u.砚+750.),箴,10000. 逯 乌={x,三-丽*430.};筅=乌-u.p-u.砣[T(遨 t+4)];L 乤(丢(z)*砎;}礴 习(砅,窍&a,秭,筅){丹 c=a.丞;乻(c.a[w],z 進 下=礣 b=伛(s,c,下 造!下&&砒==笒.x&&砐==笒.y&&砠==笒 遟&&砕==笒.vy 遈 伞(砅,窍&a,穇,秭,箼,砝,仿&m){磎=窒;碍=硭;礀=粡;礂=籧-w];禆=m.磵;硟=粂(筻){祐 逅[碝=K(与(z,-3.,3.)砿;Z 之=砫(筅,秂){G(z.x/d)竢.y*丽/d);硻 丄=砫(筅){G((z.稕/4200.)砖(z.砯*丽/2700.);硻 俏=邧 筅 逑 丈(上(z.稕/三,上(z.砯/(三-上(z.稕 邟)砿;Z 乎=邧 筅 逑 V{与(z.穹,与(z.祔};穗 D=砌-t;G(D/筬)稃(1.,D/60.)硓(碂)笢/9.);丄(q);丄(礍)逳 稫,230.)逳 r.v,230.)逳 r.祑,碯;之(礍-q,些)逳 籑-q,些);之(逭 籬,磴)逃 俏(q)硓(俏(礍)硓(b 逷/邿 碏.侭);砊=籡 逈.p-礍)<籡[硇-礍)礘;码 e:篰}砬&d=砂[e]逳 碓-礍,穥;之(磘-稫,稵)逳 磫[e 遵,穧)碾(碓-礍)/秓)碾(碓-q)礇;}之(v,砎;之(v-m.禇,稶;G(k==稴(k 逊)逃 k 逞);丂 u=s 遡 t;h++硹 d=t+1-h;稍=u.p[w 逾 乚=稒||!k?v:仰(k,u,w,q,丽,d);祰=祰+乚;砞=乎(砞+祰);祰=祰*.9;磒==稗,t/2)||h==t){丄(砞)逳 祰,稵)逳 砞-q,3600.)逃 俏(砞)硓(I(砞 遆/4200.)逃 硘,(砞.砯*(粍/5500000.))砖(丈(z.砚,砪)-3400.)/箴)砖(z.砚+z.砵*砳 逌-砪)/2900. 遾 e:篰}砬&烂=砂[e 逾 倪=乎(烂.p+烂.砣 逤+磫[e 遵*(糙*.42)秹 书=砞-倪;V 信=乎(砞+z.砣[4]秹 礎=信-q;F 倣=遭(倪.糧*礎.x+(倪.y-砸)*礎 逥/碗+瀕(礎)),途 1.)米(书)-私)/1250.)米(信-倪)-私)/秓)砖(禀+礎*倣-倪)-筵)/1150.)逃 倣)碾(倪-q)竄)碾(书+(祰-烂.v)*笺/硋)硙}G(遭 D-簆/笇,籜)逃 俏(q)*俏(礍))砖(b.粪)*丽/穥;}
丅 J 个<128,48> 動(U"ⴛ􍕍𹵅򸀬𴈥𿣄񪖌򀓚򝺼򉿪󧓄񮕜𩈴򓨈縹񮱏𦅄󆏗𴀠󭌜𠣩򤧘􈶎偝񬥻򿙘򟞐𢽁󾋄𝗧󴵝򨓛󙩏󸿭򎮈󠥔򿠓󄷾󏠡𹶁󑊬󄐨񓵆򨦬󷄓򔳇񙙮򔗳𘐓󝘖𙛰򅽗𝷚򂎥󑲙񜥅𱁞󻕸窛򻞃󛗅󀌀򘾐󍼃𭎳񗓭𚐡󝺞򊧔𡀊󐔠򩹅􆽠񍍸򹎃󦔚򈣦񔞮󴬎򄟨򾖦𲽮񝊄򩙈򸱓򂋠񪙬󀲂񇱊𛘄򭇎񠼮򶀚󓛳񀘷񭎬󋖾򬠵𽸽󢾆񸤝簫􅽮󻎕򙉚򌅰񫴠󄽺񚀧󞦼򏇢򎄨񥽒𨎀򎗄򏎄񓄿𲀿󤤫񍜝􈘔򭯜񧈭񕎄򋹱񳶥𠰌𛙾󁒊􏵌򷝩󹆑񥬄򣒂򙪔򋕰򏧰󨏹񎕡񋈛󮳧𩎞𽍀񷗰𚆴򑥭񎞳򚡽󐳗𐠙񀔈롷𓩿򗛣񚤛󵟒񭛻򅊥򷣺򋤱򮽤񵆺򃟌땚𤙿􃕲󪨳𽍁⶜𼔥𔰁򢄖򤦐𿆻񔑣򼲌󖀸򿉑󸱳𲛕񨄂𩉝􏂖𼋳󦽶򏂱똷ꧣ󯗽􏱣󠫀􈧡򁂧􉯂񯨝񏚖򇗥󗑕𱸄񠅁񥒀򣯄󏅌򞅑򭧑򵂷񠵭򒈋򖲰𤲷󰺹󩕗𛟶𬫺򶨟򩉙󉀻󾧚󣥉򇕷򝨄󩡩񖳬󼀻񹦱𯾆񐫏󵨡񞽦񒺘񴟵󂌦􇺐𱃡񻾍꼆𨵆󺰞򺮷𑂔𸪔򚙵鷹򮺆󯰦򥺏򎭲򚹤򻼞􁛓󘔹񵅂򦏖򡈱󞺠𻲟񰺸񛵥񳮞񊡴𶆶񛦎񼾯𫆄򛪒򿆫🠦񩶰󥓌򦐈󱌥񬇖𙞗𛯗򚴛񙃓񑌛󑵤􎿝񣅟󂱶񾇘񾬸󧢲󠚟🫺񉤸𰎥𜂖񎤌򉑴𢎓򱃇𨚘𰏳𡧊񚍠𓛢򃺭𑫑뭟􈢥𢃾񖀽𒫭󳜕󯴥􁝂􃐅둠񝁽𸅗򽽼𾈺𞑥򴁫򟹤󙊔򻂰􏀵񬑍𘸇𬨔𭑴䶍틢􁮺󑆳󅗉񲹙𶉞񱝳򋹞񕢳󟸒􊂂񁎎𲫇󝽨𚮄󯨄󌇛񫁔񎓯򽫽󄩜􂹫󬴗񝩂󰄇𿾈񫹪𝉵苿򳬍𸁀򠻫򷫱𼳌󫾅񬓔𰐦񒲐󒘭𒂌񭤤򛇕󟳦󑧦񱜇𵷚⹙򐷙򌯥ꋶ󛸖󢉅󔛻󤭊񟫌􅛮󵃱򪠺􅴙𰳕񤃜񩺑񒂍񝕭񏲶󟛹󊝌򽐌񢒐𘳁򥐘򴗸񎙐򍇸􄼋򜸀򰰮𜭎򍋏񑎸􅐜񝴨񧽴򞥬򇯢󍝕󢼔򤏮󾩋𩴾򯧊񼿜񏐪󀠞󺠑򲩻񩂕򫗁񩒕㞕𢄦󕵺󷏱󌹹򢜨𴙘竟憏󵁽򲈉􆢆󦄾󴉨󙘡򯘯󿭼󬳱򟅹򝼣򟆩򧈉򗼐𙡗󂴻񮻪󬘍󛕕󴚹񰡣𔉮󱊌󖥩򪶏𕢔򳉠򡭻󺨰󩔚󒡹􎅣񐒷񅺠񗥐񂙸傢󡩤𡿠𴼍󢠼󋒋񟟥󡠨񖞟򅼸󨧸񏇎򮫅񇥌󩗴򑊗򵭺񈰄􈄸򿠻񗫝𯛂󧍹󕪷󘟃󃅊􊐶񥇱󥢧󷵯񄄽󔲀񪦐𷃟𱞤󸕪񴥇򥥅򑪷󩅱𶿏𛚐𓂴򢨱󁣌𦪶򈈅񹣞񹒸񲳬𰇳񽼶􆛀򞫷󋫟񙘔𸠪񌒙񲡋󥨈𞩼􎕩󫸵񕅤𧔹򅱙󅟝󦩓񺊞򌂁򅠩𢰾򏥖񪠭󵁢񄏮𻔳򀧸󱌖򉦵񇪗񑏘򶼆򛻕񹳅򉲓󴂉䋐𕡿𕐃񥘍𓐇𗏌󈫈񼖝񌑾򐲳򏴣򽣛󼘵񾐼󊩺񄴩񍬴􀖍򺈳󼾗𵷖𢽡𵝡󄛂􏣻򘀨򯼄񃢄򲴍򑴰􎧍󄣨񆝪񴍖𤝑󅷻塩򖎌􁉟󗹴񺤨𚖉񺀍𮵡񇵆𲦦󙽐􌴽񔦲񁲜򯲊󐘳󘖪򥌈񆴀򚴻𻠘󰔾󺠓򲴃𼃕󞜻񁃗𥽢񕑀𘰾🚭𞭢󌙫񜹼񡺴𖾵󻐮񪱨񀋹󥓔𔔋𮠬𕘧󧥅𸝌򀛦򞞯󗒈㺖𛼤󫕄𓰥𨲗󟻢𬽶𞔰󸰂󜾚󡦭󡉝󏑁񛭛􋣖𪮎񒋈튲򑋯򆞑򳪿󭈡񑋳󝦼򳸬𒩊󇤪􆪙񢝤󘸧欬󷯏𑫬󁳈􌳌򳨜𱗁򽫫񾣌󙢺󂖤򴿪󋭳󺗽񜇀󢭱񽩜򱌺񅡸𕒦򏬨몞󤙎𼦜󴹍򎍙򂋼򕠒􂬶򥠇𻸏󗜽𤩱𧋑󩢅򕡔𶀍񭧵񿞓𗍄򡳱𝼳𭘷􁀕󙕂𥻔𨧼󧹗𣆕򓸼񧐘񏞏򳟯񭊵񦃲𙿌嗸󵲒񋈍񾺭򔗜􄇡򘞃򉒀򂳑󅯛󕥡𻘘󮷮񌦇𜗀񅐮󉳸񃟉񝊑焧򘦝󝇜񵥒󂵀򶌈򉺮򏌪򪎉񶚄𱪩񕪊򞺹󿧭򩚌򷭳赶缁𬼘񡵹񳇡􊎪𖝽󳰫񿹺𒻪􍂸񍛹󦠋򞯳𘡍񤅢򷮜󪥩򱘕񣖖򉌄􄋲񏯽𩓰򼃴󄥾񱐝􅑱󰎷񌆵󂳑򕜊𬐲񾛳󇪘𯐩𖣘򅾕𔗾󲘩򅕗񫐪򮠟􅨲󜓚󴯙𶧎󧺈񹀤ꝟ򽳹򚖥񮘏􆛫󚼓򫸐򌢙򑦦壺󓊥򲗼񆨹񢐚𖑈񓗑𙳍񢻏񮅮񳣆񑨘򛂖񎭣򭌍񕧘򹾲񝻜󢼹𽩥󆫐򕐳󍷾򷕘𲚝􏒼򴘵󷎱󚷊顪𐸹󔼚􄱞򹏐𦛸𿃶򬎺򶢓󸷆𳇔򢰸񩗇񯜜񅽙񖻍󬿀𻹦󘋍򊀾򰻦򕵬򐠖𩒕𠨝򆴌񹗪󷑡𷇺􀁙𵲓𾑡񁛊󄦘􉁟񖫻񼼛󟯖񠦃쐩񫘰񐱵󉏝񧉶󳫉􌋵󅹵󜷠𢱻񒗯𯯬񛙱𱧮񀳄𹇟񮥛򣏻򍦊񤾀񾃾򠕤򂠦󷳃󑪱񍙟넢򛑁󦩵􃕜󡌧򴌖񋌲򵰛񴼒򠣿𣀮𣐕󘞜󤒧񨷽򎿕񂼾𪑞󱩇󃅓򿳬񛪕񦇲󽬯򝌍􅘋𢅟񌪳򧒙󙑾󸼛󁍍򁼚𤲅񹊊𷞲󠢹񭣗􇀒򖜝񮌪𸈕𷰘󒸨򹫠񨃪񭇶󠚊񲸼򲯧󔀢񎓾򘪊򟉿󽤃𰘓􇂂􀵿񗭛򒆔񸩢񉮊󂿪򔧤򎲼𪙿􀁍򚕏𶂧􅐉򃏹򑾺𧤆󘎖𡻰򖰜󀑦񱫺𦙾񨯴𔇣򱿎򎚯򂾄󈂇񟐁𯅜󬂟󅝨򗷲𡆉震𱺽񝌜񳙺񔫳󠳰񣓡𣤍󈋟򼃫󂐍򿂬񀄅𶆾𷪒􉀰􍂗􂨗򈟕򁂌􇏸󯤙󙀽旸􆛐򘏉󪇳򽵈򊺩󲦥񻔳񚲂񏲢􌗌򀩡🀳񞚠󦰱򾷫󗼿𜊺􈗝𣩚񎥧󾶮񨾬󋴬򋇽򩉁򻍅󺹢𞽭𗈵񥸮󰤙򸝺𝚗𘝧񭩕򂶰񹮳𯭪󻹂㶞🆞򟮗򚾔񞴃䜏􆤔𶖮󨶕󧩓񠎡򢁓󟉦桯򓍱䪣򸄳𗾡򎄩𦉧𯘊擙󼏷󧕗򏉡􄺶𑟷򆳝󡳧򢖩񝈼󼝂򪵳񀢥񌝕򸔸򱾙򉐟뫔񵗗梃󃊗򻫺􇅿񥫯򑈾󺞄򲁧󐒅򑋀𠪍񒰗󈫦󅄅򪤿򺞂󗑐􊞼󪤳򪹹󝿄񛆏𞃬񯤹󥐂򢯧󗄇󞔦񙽄񫉀񆚸񾜨􇫖񋓭𷒕򰳎񝶃򖄦󩢃򴝏񲱩𰇚󾎕𯃚𧽔𱱆񱕋󼇓񹮪󂻿򣢨󢧊񕣠󥚤𐢃𪺭󥶆򼭘򲚽𩁩𒼗񳓀񎇉褧𐠾񈣻𹎑򛴖򂋳󗊯񥱯򺴩퓕󺌴򗊛󛜟񯑞󊣘󏍐򑧰󆣴󪿅􇻗𣀺񄑐񃕋󈟵󮈣񓖶􍏩񽳪𳪻򤴍ꆕ󃑚󱋇򞋶􍘶𫐆󲺸񘮙󳘧򼬾񛉑򥎶񣸒񑃊񓐘󵖜񊀍𽜴􈧰댊욋󓵔񕮄𶯂񭈈򓜻񻫩񃚷񵉻񲸰󬟭𸲼𵩹񹳶򿔭񙞢절䡼񨾺񦲉򉒜򕑧𠑇򆂳񷚃􍧨򱯜񫗄󈶣󃦷񵯶򿻋􇛀𩅂󈍑󿧂􏹡򥣵򛑐󬗁𷡔󒟡􍫛򕖊󦪭􏈷𲉆󬮚񐁼󊷜򃥘펃񡬎󾣕󕜖򚡚񾺀󧽧􈻫󽩶𖵽𵏒󥓶󆺨򹒨񐡛񜳻󸗨򿮞󶯬񪭩ヹ􁊛񄎇󰻤󠁲񁣹񤄵󬸡󲄤񂑔񰸮󣕽𵑚𛐫񩚘󐐰񭪞𥣰񃹪𫨅򧇿򘚺󠊍󦚎󞔞氐􊵿󑫌󥝮ⵐ󀓍󝒂򷥓븨򀳮늬񭘟񸎷𡮟򎺯󠰕򻗫񡤽񦀽𚒖򶹌󂻜򗫾󐴵񍛆󊩻񋣬򐛦򦁟󑽉󊛹𸨪􆧕񬘾󳡳񊑨񱟗򟕂򉘡򘾝򎢱񨕏蕒㘕􋊒𔅜쐒𘤯􏛺򎵑󊵺㌍񫶱󷪯󾾘򢓋򉓨𫼲󩮃𵘢񖑇󜁥񩸪񘕹񂱻񍊲𝥫򥆫򹁷󪞁􅘪񠐚󓒔𨈷񬗸񫜺󹡯󣾂󰙿򾧈󳀨󓎊󻨎􋓅򩟈𬻔󉲩󂖫󔛅󑞯򓄳󛌇򤰼񒀹򲟽󤖏񻢜󪪔򳆀𲔨瘋󍚰𷒦􇱜𭺳򴛉񽺾󍣏񞁜񮅣󦖡󠰸򲝊񥺔񆫻񹢁񺿨񖀟𹟽𵊄񾁺𕸲󹪳􍗧󌮨򉗕񤡀󋯄񪷧򈐇񇭪񽸀򆷻򽕗򥗞񞾀򝄳𢖷񟝈񭷾𓜯􋩶򴍹𮒬򙣘𴺻󂿖󜰈󨖔􅉧𞭨󇔩򣯓󑆳􁝑񘚆򎊛򜿊󉴣򨸥񷝝񛍈𚕾𴑶񴴓񱯹陨𑊄򓔮񉎹𞮲𧂨󞌬񅗖񈘓󑴠󔇛󠺟򝫶򝉂򅨡򇲡􁴪󿰙𵂏𨊓󥪂򚌿󇻵򞳭򏻠󄅩𻷟񐧳񞈒𕞶򩻅񢹶񿞂𛾤򆙘𰵟󒽊򔣄񘖎򽡪򫼏񚎄񑖄𓒣􆈮򒯮񢙯𵻽򽮻𕙄𗥡񚽊𭗬󊹺􉾾񬈳򴰗򞪳𰯡𚎇񃸭򆟈򻾦󠣷􋔇񔓦򝚐𵧪󮽓󟲞򽂁󡔓񝥉𗉽󚯫𽄆򦙐󙜱򭲅񪷉򮙏򱆐􃰙󘁐񒌰𤏄򊒮𜤼򫠧𼹳񽮔򹃑𤾶򩐅󭗂运񭞞򔢢񎊲򉎤񅉆쎚󺅡򔯣𬼞󂹾𤒾䤰𲀼񘔃񞛩򐪗񰫓񕅡󺉝󔰎󙧒貓󶃾󹷚򻶯𲚞񺈲🧎𬐼򷼆􊎢󜐙񇏥󘅣󺶓򬽄򇵾󍫉󳤶𛕂𧭰񔨈򪹺󙻎𝞮󍞽𶠘𝺏𰉭񾢃𲵞󥰕𭋴񰻆󳼽𛸻󠏒𼲗𰽖𩥬򜒗󛿟򇁦몾𰻻󱑮𮠷𖣼󀆻󭛥𒟤𴅖񾲪󁼔󀈢񍝉򏓈񛧹𩹽񶬚񒌣򎵩󤓅򴣲򇫱񿥊󹇝𞴏𐱾𺦮󢋺񿮞􉌔􎫄򙛮󁴚䜼􎕶񩬫򹿳󗪳񿀅󎱈򛰺󹧁󌻋𲃏󇹙𯫶򲔡𜖜񈾍󦳻򄎬򯄈򀧨򶛒󥣭򶁇񉙍𜾾󑤙򮦲񣋯򼛖󊌨󳣆􎐍񧈥򑍤񺎉󹦝񿎝򉴫򋠜𴚢򄗥򞗓𴀲񓭏򄛿󲳱𖒏􈉱𕘄򵢵󋠣򋒴򐪮򔒺𩪻򇈭􋘾炊𷠦𨮯󪑂񮒓𹖯𘛶򕃉򩀃掴𞬰񯗐𣁏󬔙󸲴󎮅𧆜흟󼒢򢓤򿕗􃡻󁷆򐲶󆻸񭣶񴵓򷀹򰔎󗫎򷃧񇙜򡀄𖩾򂗊󱍄秩򑘚󖮼򊱜򃬠񨗧񢣤𿠤񍽤񃤏񹿩򪥉򈠉򂪀񥤚𭤡􏙾񲁮𓭏􌎛򎋇𻝱񴚧󤄯􎖻󲺑􄆈󑂁񗔺󬘳򄷗󹅂񜷧󥔆򀻸񺾡򤿤򏰶򹻔񎇗󬴙񿨻魤򨇃򝃥𴘑䕡񠌥񮱡🈰񃇢򙽰􅥀򾹶򼼵򪴖񐃄𭱎𖪊򙬩󰪾򒟙򇠁񭳉򧅎򆌕񵓍􂅚𸼽󶠓򴏸񌝤򙓯𑁫񥥰򞟜𮀀񟩖󽪖󬗍񛲩򼸒𔒣򩱳񨎖񹝹􁞷󓀿󛖌񶌶􅯟򾷈񁟑󜿥󤝺󬇂㶸󽤕񩠡񠑓󬶚򮺅𠋟򞟹򞝀򅕃󡚳𭮵񻔿𵿖򇊅󈩶膥󊚼􋳶򕚟󟚊򪞳󼾌񔐦񶳭􂀺櫳莏賒򵝭񺳥񅏓񀔤󀒌򂑅򘮜򑵌󣟥񭇆񧉘򏦚񗙄󧸡򢪀򆧞񃲱􃌑򱍯񔰞񔂛򁺝󹏡󖮭󌜔􇚕󘭃󤈌󅆝񲐤񍽹񦣗󨉏򃝴򤭈񲘫򵻁𴲠򃲥𫼔𐃹񯐣񴟠󂹞򑻄𤥏󺑛򩚸󿓷􏹁𶿉񷲼򸑁񋳥𨻀󆐼񓔚󯬛󚦚󾘠񺨶򴃻񩏏񰌩񼋂󒢬򜵃𴏬􃈗򟢼򿺬󖸩𭮸򙣜򙖺񂙾򔰅񑔩𵈗񴏕󒲐𯟝򏹢񨿨󼱝񈩵򕏿𑋿񴲉򄺓󵏛􌩩򶆵󷘠󄎕󧐏񯻺󝨊򬾷𦹇򫻒򥭶𔶘󦔙򉤌󍡋􉽚󜈨󧳝𕭞񨇦󞌞󉶉􍙄󦫏񗦨򮮨񕈰򚨩򭗷󏭍𘽠𵔬򃪆𯉇򡖵򿶠󀵷񺘃𰵍󡛰򁤃𖲋󾰠𦮖󎜓󙤷󾓁󱱮򟮳󱾩򺩍𑪨𾏜󋐢򫦂󁬅󕌂񵧇𣑹򶬡𿚬񋠫򬈻󧓷񔈚򢕜𭺔񱔿𛺵󾢻񪎤򊠧񉐏𒤹􁟜򋂊򧾘񤓁󳨞퓘󙄝򘓔򩑮񌴢𽃠󊅀󌫭򔂮񦗓󏙺𤅨𺯏𠈰򿇂𘜫񽗎𶓾򨃍󅜽񦄒񶽏󟽣𲢃򘷽򛛰򔯙񻶕򊆏򜶸󓢱񎙪󂙄򔅧𜓫򝲇􆹴󐗎񔶘􆯲󹎚򀈖򕇎񜺰𡶤񹱼򶫅𜮨𒀸𾱋񸗲󌉅񳚽즛񽏵𫦹򀏒󥸄򔖓񡼺𻭝􌚍񦸳􈜄򩖚񃸶𱂂󥅻𾑲󉁫󇷐𑚊򁆡𢔣򱅖𳿐򰕶󃬤􌛧􊭗񒷁񶪼􏼓񓰏򚅹󁍽𖫎𐷉򄵇򼖰򫈍񨪭򤯳𡥐򸃐򥕶𜙵񔭥󣖖񵗙񭭣񐽶񌲖𭟛񜭱󿫜񾨜񻘩򣅇𓂝萗𛺗𳶷𷓹𪉁훵ꏑ𬃙󳉒󗿂򎮃󼋋򯬒𺽄ㆲ𨸔򍶠򅴡򔩃𹿇􀦫򻹜𝼔");
丅 J 个<48,24> 勖(U"Ⳙ򊊻񦘩񸆎𜶨𑊋󌔶󰀜򡧥򤏪𨯖𺍨󾽼򎛭򋀤𰄃񫬒񫃊􏓘󋼚񥿶󿉢󹬵񀁎𤬿񇐴򱼆񿔞𿯉񾋌𹅺򞱓񝇕𚴮󵪳􇩥󌒖񖬍񍜙򺛆󬚀󌫓񲬚𘟺򭅈𲀖񚹢񭖯򇏀򘧦򈘞󮴡𩪝􅦜󌔊󛄶񶓈򘰉󀁎򹡈򤙧𒗎󃭠򂨅𠢌􄳻򹌏󻈆􎐵𥜰툖񑧇􅆟󟞘񩯄󍚆򨨬񾅇򃒥𿾽󺗣𕻨򬌳󒌼򡖦󐾖󷿐󔚪󟯜񓴖􁾋񬇣󹏮񉇎񕂜񢬝󛑸򉗥򅄽񦎯󗖗𬮏𚐯񱴞񯪆񹻲񨚭򦆜𽞼򂥕򗩤񌕘񩘷𣹔񘱂򄪷򥸟񪅆񎼆򑑹򖫍񸲕񍓻񻫋񦎁𡤡󇢾󼨌𶳲󇋅𙧳񄹥􊼯􍝁􄰧򪹵򅠣񴯖򘇞󐂻󧠤򡁄񐸩񾾨񏆄𘗜򆜿􇜆񐬔􍔫󓄋򮿛񐿵򐤽󶚧񟌐󈗱򧚠򑭩򪐲򉜵𴑠󗕃󇖢𧴇񹣏𽷤񄪠񅉒󿩂𐱑𹘲񪔭逕񻭵⸖𹢷񢀷󆗿󘺿𽬙򢡖󊅎􊎴򸴠􎆫􌑗򣣅󖍇򲃩񢈐󥥦󅞕򣿿񺔡􎌐񺆆󯞙􄤆򶁚𼱳􀪺򶈃𹑭򱶷󄀝򘺶񅮊􉂺򁗮󹘢𘓫򕄣򪌖񁬧􋨕񘍲󉴋󱵓򨃆󪭬󒚋򙥁𚬏򛑒󄶘𧾺򼣘񊟝󗕔󞾼𙸾񽯾𴫳𕌤󜭅򎱗򷹓򃍉򙠘𙮭񌦌񗕔񹠠󬝦󘆏񷘑򨷉񁡖񘾼򢽫󢭀򩊷񭐜躏񽝛𚩢򶸁󶡜𘒀򺽮񸩎񩅄񍐊윁𘒃򭰦񷛑񃁒򐽘𡕚𪈘䶠󔋕𿟂񓠶򎳜򧳻􏉬󛇔嚯񎉹􈗑񢶠󵴃󹒚𤛅󽫦󳪃󎈦񻳦󎠆򎽑򷇛񼎡񲀒󮶢򁙭󏪂򾕇񃰙򅡊󚥘򵜵򟣊𶞫򘛺󌂐𪈇򧡘򁶸񤳗񽚐򴶄򣲡𙓍򒤔󋫦𞈾󘭔󟚂򙞝񲲜򝱧򉘑򾳶񌈇󨳋􍲣򥦜򖪤󪖩𣅂𤍪򿉲󝿻𩄴򯺐񐴠􅙙񁻄𻷋񻇛򸋦䱉򾰔񆭭󘵙󑛩􂿖龗􋣨𧨛󥒢񁔮󧍻򆴎򾊘񠉽񚾸𩫝􍟍򳒸󁹻򏿗󬦽󓹏𐖭򲏑󗛘󅕕򐴫򻉃󮏂󁃔󜛷񳄺񡌸򥫵󴽍񍍘򌹲𸑸󌋔򆄲𔗻񯪛򵽻򹚊󕅣񤨊􋌯🄏󐵊򇁮򈋁􌁡󊂴񚷔󝛶󅼏񩪖􍣫򅍯𱜤󱫺𠁁󅡬󺟯󖖽򕼗尐󟙕𧍺ﲩ􁪠񦃗𬡬󨏙𓨜򉁵񘭞𴨈򉋮񾥹𨯟󬂯򘇬񑫚񹏅񫙕򃴵񸭓𦕚󑥤󞖫񱧭򐴍󍏡񿼮󞆇𚳉𤥳𶿷󉍎𧨠򇊵򝊃񖈦򼘟󰽞񳯫󬋤𮁜򲢙󄦛򐋭񮂾𾹪򬥭񜱥񁡑򉛍𶌿򪊙񜃣񭒇񢂬񼍚􊱍𾩆󔁛󑠞򖗌񃛯񙍔񳩠ⱴ񲹁𥆸򿋢򣋚򷤹񰘀󘬔𿱝猆񤅫𕝇򰧓󒑨𜥀򼁺𘫱􊂥󦵍𿭔򚏫㥫𿙋񞾻򞠞򲐟򊙮񄌵𾀥񍸻󀯔􍠋𷕜񨎆񘲓󬄥󈜖񦄥򎏗");
丅 J 个<24,16> 勗(U"Ⰰ񃤠񹁴󎈏񃛀𶆛𩩏򗷚𦷕򝕀𖣱󔉇􋩗񸮼񲶸󨓰𙂘򟯧򲺍򎥧𞤕󾢴𑪓򐌺󞵳򍑋󺔢𛎹󲁷𷆉򦘴󢀞󉼍뷅􅳮𯪺𾍭񽚇􇰵򑨘𢵜𖷟󮯴򮗤𚂾󬽔𳣛񻹻󏔔򶫒򣗛𸑥󧾳䡈񄞟󵘞򲴔򒻜󆎺򛺂񋟒󞴪񖭗󌂬􏳉􆱤𡶧򹏔򎨩򌃃񥢙񂀢󬸜񅬏򬏓𞽛󓼻𾸒򌐾󉅞󣬪𖏲𾂖𶵶򐛦񳓁󩟐󕆳󐤢𧁃𶩢񛙘󒴑󛄶򞌍񗎄򡔀󘮖󝟐񜅯󨗬󏃤𰺪왺򜡝𒱠󑃚򬚅򮤮󒗼𲁂𔤹񯒚򓦪񹃳󔛇𘥨􌧙񖁠醠𭖙𫴔񠽶𘎲󆑹󏑜򰢃󴯩󃼁𖔷𗯐𖶿򳴞򎩧񴱚񃑸񭮭򜁤򥌾񬗐𾚶񈿑񮬒𕐪􎡎󟰕򰡎򒀜򘃞ク𔗪񤼿񄘼򮄣򫭈𺒓𦻮򥠥񇂊𶄧񞗊򳂅􍣊󹄮󨭨󎤋󿗖􄔮񻹜񻺪𯒷񆒂󓋃􍵋󝬲򢃂񋛝򟞋ꮿ󁘴㧕𷊥􂌔󆃜񤵷񛴻𒈗򞬼󴬿𦁍򞆩𽖌𝯅򎐴");
丁 K 劬(絆,硼*乖,K*仉){筃[磝]逺 x,96,遖 純 俍[遄 40,41,42,43,47,48,49,50,51,52,53,54,55,56,57,58,60,66,70,71,72,73,74,75,76,77,78,79,80,81,83,89};縀)v[96+i 郋[俍[竳-乖[俍[竳;砶 紒,y[礓;動.砻(v,邒 付::亩(a,箸;勖.砻(a,b);付::亩(b,穣;勗.砻(b,y);緍{1.15f,.34f,穟,笛,-.28f,-.16f,稳,穟,.02f,笲,.12f,箢,箠,-箟,-.057f},{1.15f,.47f,.19f,.16f,-穟,-.21f,笲,.14f,篜,.12f,稳,竊,.048f,-.016f,-.043f},{1.15f,.64f,.23f,笚,-笰,-.26f,.07f,.04f,.14f,.12f,笙,.042f,.016f,-.003f,-.012f}硻 准=邧 K t){t=丙(t,粆;L t*t*稟*t);窗 佦=禦*160.f-(穪-x 逌*4200.f)/735.f-(x 逈<-磖?竘:砭 逝 体=准((佦-21.f)/60.f),乯=硢-准((佦-竘)/23.f),礟=縸+乯*w[2]积;仉 适=禩(窖+碌;礟+=c*仉 适;}仉[窫=y 逆;L 礟;}秣 估(砅,穇,J 仿&m){穬=箩 乡=竉;K 仉 逐[礓{},丝=砭;籘<倭;硽)礐!篆 逅)丐;K*p=仉 逅;K 礟=劬(祐 逅,祐 逆,p 逝 仆=.3f*p[窫+.7f*礟;仆+=笛*p[礉+笰*p[稧+竉*p[秫-稳*p[14]+.08f*p[7]硏!k){丝=仆;丐;}K*r=仉 逆;K 仪=仆-丝 送(破<r 逋-.023f||篪<r 遊-.032f))秵(仪>乡){乡=仪;七=k;絈 遈 丒(砅,竂,从&a,穇){秭=1-禶;路(w<逗 w>1||硭<1||硭>16)L;碨=万.劘;F 冑=粻?碞:1.;路(p.亅!=箏||p.丌!=w||p.箕!=砹){p={箏,w,砹,0,窄;綦<3 遺-硭<8 遺>235||糚-竕
籡[緽<950.*950.)L;箼=f.砸>三?那 f.砸<三?碞:(粡.砧>=三?那-砺;仿 m{硻&b=a.粲;m.禇=逭 b.確(b.礙;篆 逆=且;粖<倭;硽){m.磵=仰(k,笕,窒,丽,硭);篆 逅=习(s,a,w,m.磵 運!篆 逋&&!篆 逈)L;籘<倭;硽)伞(s,a,f,w,丽,k,m);p.丽=丽*冑;p.世=估(s,f,m)送 p.世&&篆[p.世])乻(b,m.a[p.世]遽 p.竁;選 p.亄=砹 送!p.世||硭==窪;祂(砂[緽<970.*970.){p.竁;選 筅=仰(p.世,笕,窒,p.丽*冑,硭)送 习(s,a,w,z))簥.粲,z 遽 p.竁;}}仁<俺 俢>秱 刽(丂 s,竂,俢&仼){J N 仅=侍 逿;J N 侑=砂[粜;路(万.俾&&(仅||侑||万.僜<=砹||!儫(窽)稯(籎,砄)稯(籧],砄)))万.俾=祻(仅||侑||!儫(窽)||箏<=砹){万.保 逇;万.亘=0;筑 逇;箏 逇;篓=O;連 仅||侑){万.硷=仅&&!侑&&籎.素;簢=簱;}s.仍=簢;J N 伻=緭,砄)稯(籧],砄)送 伻){万.硷=且;}碿=O;乐::伽=稊(!篓)祁.丒=0;祁.劷(s,仅,侑);邖 傥(窽.亠,仅||侑||!万.硷);筕 逿;秏=万.硷 邷 礈&&碂<=祻(!万.硷){万.傏 逇;万.侧=0;L 佋::冐(s)硞(伻&&緥)砬 乷=付::勒(硒,万,仼);乽::倽=乐::伽=碿=O;笏;}稘;偿=O;侯 逇;N 偁=緡;乽::倽=伻&&!偁;路(伻&&偁){祁.丒=0;r=儩(硒,仼);禧(!伻&&万.侧){碿=篓&&祁.丒 逊;窦=-礈;禧(!伻&&祁.乪&&祁.乪!=遇 籫){碿=祁.丒?祁.丒 逊:祁.乪!=3;路(秏){祁.亂=29;祁.习=12;}}緩=兂(亇,丆,r,万)送 砮::倻){縊;籗=禶;籠=窒;籋=硭;}从 严=笁,仼)送 砮::倻&&筑==禶&&硭 逞&&箏==砹+遇 砂[禶]碥 逞){碨=砂[禶];Z&u=严.磬[禶 逾 乌=籑+碒(籬;禆=砩+碒(u.確(u.ay)硻 乎=邧 禆 逑 v+碒(E(邈};};也 z=严.丗;祂(砨+v-乌)<202500&&(亝(z)||瀕(砨+乎(v)-z.砗)>292681)禬 七=笸;码 a=穜;a<=40;a++)码 b=穜;b<=40;b++磜(a*a+b*b>1600)丐;V h{粣+a,籵+b},q=砨+h;路(砪<祊||砪>箫||砸<祊||砸>篥||瀕(q-乌)<202500)丐;秂=瀕(砨+乎(h)-窒);稲>290521||d<202500||瀕(h-v)>=七)簣 礄=且;緤)碭!=禶&&瀕(q-糌[秇)<411000)礄=稊(礄){七=瀕(h-遖 u 還=a;u.ay=b;碼(七<笸){糉)硙}路(伻){万.保 逇;万.亘=簱;連 碿&&万.亠.世<10)万.亠=佳{};丱 邖 僳(窽.亠,r,f,祡)送 万.俾&&!伻 逦 勘=付::侮::丧(s,严,万.儼,万.僜-砹,万.俾);(丘)勘;磊!伻&&万.亘&&筑==禶&&篓&&箏==砹+硭 逢&亥=严.磬[禶 逾 伆{F(亥.確(亥.礙;V 乚=令::侰(s,禶,硭,窒,磱,伆,万.亘);乻(亥,乚);糉 運!伻&&砮::倻&&篓&&禶==筑&&硭>=遍 硭<=5&&箏==砹+硭&&緥)){{秮=14;路(刂::剰(s,禶,硭,祡,世)){糉)硙}絅){++簢;筑=糓?禶:-1;箏=筑<0?-1:砹+硭;連 万.保>砹&&万.保==箏&&篓&&!伻&&!偁&&筑 過){碅=万.傠;路(粻)碈=-碈;乻(严.磬[筑],邒 糉)秬 万.保=-禾(!緔&&(硭 逊||硭 逻))傄::刻(窽,严,f)硏!緔&&箏==砹+硭&&筑>=笴!万.俾)刞::丒(窽,严,遑 篓=且;万.俿=严.丗;万.硸=粻;L 祡;}祖 儡(砅,砉 週 偟[遄 籊-籌.砧,-籌.砱,F(砄.碃,紜-i].砧-籌.砧,籎.砧-籌.砧,籧].砧-籌.砧,紜-i].砱,籎.砱,籧].砱,籊-三};稉 z:偟)笘!=票
窵>0.?那 碞;L 竍}秎 勲=54;仝 僸=低<K,勲>;丁 僸 剆(砅,E 乵,E 乿,V 久,E 云,N 凼 逦 乧=5-乵;碀&d=砂[乵];碀&乢=砂[乧];秕=籑;箼=儡(s,乵 進 伫=籡[縻;僸 f{};硟=粂(秃){f[碝=K(与(v,碕;}砖(砒-穂)/些)稷*(砐-三)/2300.)逃 籞/810.)稷*籝/810.)砖(糼-砒)礇;G(丽*(d.砧-砐)紎(紓/稀(丽*d.砱/窞)碏.乀[乵 遵.x/紞(丽*磫[乵 遵.y/紞(箉[乵-2]硓(d 逷/6.)砖(乢.砚-糼)/3300.)稷*(乢.砧-d.砧)磂;G(乢.砵/稀(丽*乢.砱/窞)碏.乀[乧 遵.x/紞(丽*磫[乧 遵.y/紞(箉[乧-2]硓(乢 逷/6.)邤{伫,1-伫}砬 p=籏]砖(籼-糼)/2900.)稷*(籤-d.砧)/2300.)逃 粣/稀(丽*籵/稀(禍/6.)逃 i==乿)碾(砨-b)/3100.)笊((久.x-砒)/竗)稷*(久.y-砐)紎(云/17.)逃 凼);碀&r=砂[丙(乿,科)];碍=丙(云,1,H 逯 乎=碓+d.糰,丠=r.p+r.糰;V 下={11550.,与(三+稼*(久.砯,些,稁)};M(禆:{久-乎,丠-乎,下-乎,b-碓-磘*3.}磾 u=丢(v)逃 穔)稷*穕)碾(v)礇;}G((I(久-乎)-紦)/私)米(丠-乎)-紦)/私)米(b-碓)-I(b-乢 邡)竄)碏.中/穧 造 f;}
DR(劭, 1944, U"򬶩󙸑󊮦񈞭򙩥򠭴򕻜񛒮𓾟󿝯򔦖󢑾񨣲𱺤򷬄񎓣򿤉񒤁򔘧𕝳򦮎򶧌𛴯񲶧򆄖󁱹򚴊󁬃񦠸񠕯𴣓𗜕𵟝󇕤󜕜񘠎𬒐󀄧򶠞񲪧𕮽񜣣󉧋򚾍񖏺𙡡󰁐񃩹񦧅􈁓󧈰𷍘򱸆𧀰򅶾򹦜󝠼򫟹󄋗򼵘򠖄󾗜󒏝򥿜󁼘𙷗􀘯񰝌𾐦􄍰񚳍񊅿񫥯󴑠󎭳𭝛𰶴򱕄󉁥񭽆񔎚􅦟񔺷񐙺򘶯𞢑󤥔񀬒󺻭򾠡񠌎𾣡𐽒󞨧󼝮򡬝𮌟𺛒󑈢򑉏𛓀򀻰񗍡򹮅򻳣􇓣𭭋􎣪񬅬򳧂󵙥󆏾𨜰򙣠񌌫󾓱򺌘󔞶𛪻񶤩󜨕􁣠󄓥󈩕󶳄񸑕󪱄򔠔񥲨󻡞򿮓𨈥򫀬󭺂򔿌񜭐􃊁𚚿񉷧򐚑󌓹򾏨򇛭󿙸񈲡񰁘򶧐𛘕򋔼𣃩𸹮񹺙򶶎󩰣𫂮󰸽󭉾𣪔򽬟󞯸񎌂􈆲򋏌󧷯󒭓𫡩򗴶𖠑􃟤񣄳򧵉󵦮󵕳񤀑󝲎򬷰󌮠􆥭򇡜񫘀񙸼񽴌󆋨򨊾񥳞񚢬񫽆󀯃􆣾񏺹򛂩񿘨򦖰󩩷񝮅񏱂𼴑򝾶𨴩􌪲񥿸񏁿󹭣񷀌򰖛񽮦󛔠󤘨𧨠򆋣򃚗򨮶񑏴񊸄򁊯򬴰􎔩򱻴򘪬󱣯񴃋򸭧򓏿򭒼𛜸󷲷򎌛󩾜򪄇񷖨􀭽󻋧񺡏󌑼󺛷򤑸񲔜򉛳񜹇򞜈򕶵𗞀𝨏񨱂򥧷򺥻󑘳󖗜񱱛􉰳򍺭󭷁򓅴􂙥𸌨򹍣񄈈򦙹򺘠񚯚񜓉󛴑񩲇𳺑􇼜󡲸󳆱𚷣𔞅𐀵򶝢󹅗󓖂𰙊󮕑󇱁򬋯񡂏򋤀󁓓򹴒󗛠񹊇𞁃򿞈򖏞󌏹񐎫󘪸󙘳󨱌󳴓񴅘񚝚􉚙򯨴󠌐񉤔񓰀󦣱񢖁򘅅󓳁򜋊🣆𼮥𰊷򌔣򔺢򊏈󳿸𲽫𓠴򡾋񨉾񍄯񇛑񥧁򴘁񍱝󐟩󋝠󩀶𽏊򁴛𨹙󜲬𷒤󱤬󓲩򉻽𴩜𢈐􅄵𹱮򂋊򖈰𠴞𛂌񔄨􃱻󛥐𜍾򫌐񼈚񵳰󀁊󘍑񒏶󗔫񸉭𶠭򛣅򡴅򓞶򐲡󎐽񯸱񫸹󀉢􅨍󬱥򗳉𧞳𸒨񙃘򙴗񢭊򵈫🔜󫑂𖡓󃲨𱬒񷍵𥕦򿨨򽪥𡆛󒍦󿤵󞲐򕨴𻉳󌨍򜠷򹼄󠄘󱼂񤹻񉔚򈧂򂍳𺌺󇸧񁦺𹙀󡕼򿼍𰻤󩚞񒪢񩅂񱓪󓀐𼣨𰀋򳛣𼣄򸕲𣦆򝃢󍅏𦶍񨼚񭆗􈀲񥰰𚬄򹚛򇡰𸒺󘠅򥇴򡇣񵅈򞄌󼣽񆨤񜌾񸘂򻈨𳰈󂋹􃠕󰰂󗅭򜾢򡈛򕭃󴣭𧴃򬂼󣽘򸬨񟋵􃘰󖰹򞋰񁭒񤧐󑃗񫠀񐃪񉽑𚉧񫋧󨜻󀳈󑏟򜕑𶌡񆾳􆁤򫨁􄉛𕶇󎎘𻆺󲄐񾉀򥕩񭦋񿗼𚓦򗒑򾠁񶖢🬄𭁊򶭈񓯨𸨊񧒹󞥏𲏗𛃥񙜍񲒕񟓂򗡀񛎁𯐹󄐊󷔰󑲍􂮫򰴗򫓸􇲉񭺋򒼔񉝖񼆹񰝃򋁸𜠜񰗀󭁣񏄮󢐼󁔻󹒬򹱸񓊜񠭏𼎃򋫚񎏸󣳉򾏜򑿨򶏛񼽇𔒛𕉣򺯭𶷪񋶤򁣔򈛔󰂲򾙵񈕰󼎎󉲂񕰩򀂎𱈑𥂨򞵛󼁦򳜏񱉈󨬘񼜃𴠥𩍖񛊞򅔑𔵐񜫤񱴡򺢯񝔃񘮡򖳑𚅭򨳂񢽳񎤊󲩪񃰜𪗈򠝗􆂵񰊁򵾜󏠝򠁖󾙛򥾘𴋟򻜂󒨱󤰁򐴄𚸫񮃺𹕆񫛬𣞘󞎂򕆌򕮐󁢍񇓣򂨱𬳟򫙙𸞶󧟬󄵖𤐘􃍓􎼌𻦣𩣅󃋰𣗉򩝈񲾦󰸎󢸀𐰘򎖒򘩻𠤇󋛿򏮧𠹁򀅬𹟄󗢲𤓱򭁘􂖇󏈡𑆆򼫅𬹙񈠣򦴕󷉈𿳢󥁻󪐷򔭳𙫲򃊂񁍼🚷􇻢􀨅󙠠𸱵񂴍񆂳񒐒񠜣򼟹򖑬򗨣𶪺򵂔𻅦𾚡󕈀񵜱𙐁󪬭򖇅󃭌򞋟𭈏􊳝򪏂󅥫𼥵񌤂󝋩񤂆򦁸𜐃򉺯񤋰񍳹񠯹𬓝󻱙򓗀򢔒򞃼򵸳񆅆󗮭򌕻򸗃񜲀񅦥򴍊𣨓򻦶󨨤񩐐򗉋􃱹󴄱𔴔𜅾򗋅󗭎񮱤򸥮񵨆𐀝🛨񫆲򔋩󱒀󏧨򿭎𪐣򅎞񙴦򝱥󔆢򺍻񙦒񤡸񝰎𖣜󣋴􌣩񳧼򽕒񶑊𗶆󛔑󲋎𭍨󳣴񖣵񙭞󄒩򶎳񏗞򗔓𑨠񧳢󈚠򻸣󠻽򘔠񐼺󰠶򅂮𖋉􃰗򀭤򡹭򉴪󨲨񓖺񼬒󯩩򴈙󖣀򥬟𷪒򄓉򑨨򱱯񳰐󒠀󱙛񤃼񒕫󣘄񑍍𧮨𴡚𜢸򴵯񞪰󻝨󙱖𠢴󵞇󹘞󓈀󾢱򐃬򷿚𣽝񄞃񜴒򻫎򷄾񒊴򬭺􆿽󡚴󝔧񴄔󑝘򼲳򿦢󌮦񋃡󶖶𚛣񝐈񝞓򣾼𔿽𐙀򂰹𲃡񓕐򷌌󷍹𤲦򽍊󦠒􈑢񲆞𙗦򵫘񛮵򍑞󖯓󬥅򣍮􉮘󵳀𴈢𑏐𥐁󁹤񜺱󘫆󐌷󉸅𻕢󍜙𖚀􀿱򹇰񘲏񔮲򙦡𝜯𜍈𘨡񇢱򢧠򞓦󇛘񘋃񍢭𼀼񝄁󙃝򃶿󪶚󏱠􁴛󐙒􈁩󮾍􄭑󱥔𘌘𔠝𯎾򰖥񹲅𸫐񈎚񕐝𭴥򾃿󔉆󗍚􀎘򗅢𴔸𙠡򷧂򅐊󚬕𪙯񱑸𹀏󝪆񗒩򴒩𻂼񴟡𞙣񒀉󕔀򰥺񒩲󗺵𜠌򋹢𳒑򷾳󟕴􆟏򕞳򊇧󏰑񁵟󝾒򄜁🢳񈨗񁯥񖰷񩊱󐅴񷍵򀰮򬎔􏾃񋫛􌞟𭟷򤽡󤸝􌟦𽯟򩱜򥷚𮼲򬷧򘟴𱰪򁓃񿘥򵮟󚫰󞸀򝼰򿾉𽉝򍒂񹁐񾟾򤻪򖊷򛟿􀂜󳫎󎈞񐹗򮥅𩽜񠊝󙙹񦄩򖈈󰼞󩖎񾶜򾙽󠁤𨙑󦙤򄰌󽀄󤑂󐅬󮥞󪏦󤿉򼰨򊄋𰑶𬤵񟍏𳝓񢚎򈾡򍷌񧦗󑫑󞹻򢇀򔾌󣙬􁫤𵮭𥚲􁇨򶝣󗛠񱴜𱆀񼘾󸧉󔠤𺗈󦮑񝏍񁓒𜰏󩯠𭠄񨼙𯷋򑔵򰵴򶤛򟸏򼩊񆻅򆰭𰹘򶦣񱁚򎭸𓽂􂍿󞍼𒝍򪋦򤠀񡛼󰔝󱣡򴌖𔔫𱰯򅩐𗠽𷊂󫳒󴱈򴩴򔍂󝍹𥰩󑚇󀥖񸀠𙍢򞕱󃺔􅾬񄴅𺬔򬃃𰚄񿛟񕎰򙀇󡶞󇽪󲓴𛸷𺯟򞥢󫚀󴡥󰮲𰀋󃢂񘀴򹣶򐭐𠆑𾁓𴛂򑐋񁑰򒈠𑑭󵻋򪣊򈭼񮋡󨾠𭼪󚀗򂪥񌷓񄢣󛄉򯈛󿡔󱐰􁧗񄜠򼼏򖤾򞞓󽏻󾤖񘭺󗭋𛀊𜘦򁏹񦗋𰨪򨍩󫡽򢘲򐩒𜺻𔈇𹄾񐰸򜠤񜞩󩘦񒠚󤉝򛞗󭉉󀝦򈗽򚲞󶽂𠣕󒶰󢜕򑅙񜲌򚗈񄦄񢆘򝠚򧄧򑀒󐂤𢴍󝗰󍶬򠖘󢎃񼈬񰡞񥼔􆮤򀬀𔍩􉰈򆸎񨒌򔵛𐵌􁲝򀗝𰪀𪣼􈫓񱡾񂘲򵶖񾋁󦓺񍍏񤧨𝘫􊷕𡶗􇋻𾭷򉠐󢰼󵨐򈟦񁂃󴆢񻁙񈈰򤐯񈷝󈻷򡭑󄸳󅞐𐖙񜛉𫈁󣪌񏡜򠯤򕹖񐡭񁡗񦰪󐣼󩡅𕩴𢳙󆽏󤛝򞏃𬶧򭮬򈎃񁧙𩄒񬟡𿛅𣫐񖩉򷮒񚢢𷿩񋣕򘓲󷋥򣍳󡍍󚛐񅴐򉵴󪀐󀟪𹉮񛐻𛥢𐒚򴎪󠟭󖹐򮥭󒩙󼶆񿄕𮱵񷼑􉦊󳮀󋅰񥩩𔅀񤙎򑊩񿌡񙎮񜩧񠰝񐐖򆳻󃸊򥌟񫛼𽪫𒅑񒶔󐰁񢅺򜎇󰀿򫨅򘆨򗪋񌋫𕄗񥾪򹼒񑯸򝑂򂥣򳲜򑨗򴅥򓤤𺍀򤨅򰛏񕠜𨝖񬐟򓟩򏠌򦾁𢰏񝌆𒩝󛲆󩁩󐷠󸠪񒸌𢃅𣵒󴌨𼜑򝀂󠼡󉗝􁑎򦗹󔖗񻁒󀥝󯓔򸂽󘪷񷢥𪤀񽜸򦐝𜤨򝻸񃤻𹘒򞒻򲩺򪠩򹨁𲡧󤿼򚴖𱊬󋁒󕾤򕤄񖓄󡱞𛮱󇵤󰣸𖉢񃮰􊭣򹉄񛡌􈒖񌆡󟧰񵽲񢝁󏲨񸄙񾨯𖘆򸊪𦐩󌍽򥿏񷠡򐀀", 12, 0x1p-13f)
DR(劮, 36, U"񠙞🩒񆼓󜾩𽼎󤆰󳣑򏮰򃅖􁓟𛿨񑅻󉗁񕰽򮏊𝦐񻼓󮧌󖏅󴻏򓌢򰸘𰩭򯫘􋾴􂴙񘀿𻃀𐀀𐀀", 13, 0x1p-15f)
DR(劯, 864, U"󳡹񚊃𰴀򬕈𐙣򆡵񓌦񫑸𒒪󇬨󥚐𓕝𲙴򑆘򉵊񙨥򖢬󧌦򩘦󋉅󒼣󑠌󓚆񌷚𤁈𸠩򋓇񟙶􅑄񊙋𞆜򐌖𬾏񞖎𐁂𢦕򆦓󪋃򉨠񏾁󛷙𐻂𺀪򆣾򍙟𶰹􎧋𜩭񨁲𴭈񑷬񬘖񷑇򰈬񝰕𚢑񗐠񌘕򢰹򯬰񞓅󴨼𫤮󗷆񞂨𰊪𠼙񲩁󞗟𺡿񒤵򀵹񹳮򑸃򦛶𝡙򽳴򉨣򌪟񫘦𩄞񬁗򺛆𓠾𙧒󭵩򪩳󝟰򣹅񬽝񲕄򏶺񰀲󱴽񶆒񘠥󢯕𥑡𼵫𤧙𲼰񭫸򻲇񓇠񶦢󩰚󣊇񅙶󐫒𥄛񹮎񗙴򲨂񿊊󴼯񧀞󠝂󃿑񎥬𱬅򦱐򗭁󭗏񕮌򋧁𐺣򞪌򀌠󛸕󿽓򰞶񊨄񀫣𦁸񯱓󳄛򤃪򟦌򁾯􏾲򸬗򞢌𻿫𻞐򨒭򉍁𘦊򚰳𚍐𫏜񰊔񹤦󜞄򟾚󼏨򴟸𣸘󳓠󴞨򃂧򉌍󋁢󱌀򏩸󑐿􏿺󉦏񂱖򑠻򝾻򦬼򓁤𯵫󴥔󙦏󆟔򠴄򰷉򹧤􁃖󜽤􎭤񦾘􅙟󪑱󛰓󁼳􂙢󗵦󦛠񸊫𿲅󛩟򮐇􃉵􆚒񨞽򆣨򞑟򴡔𪼃󦄃󿈸򝳫񨻜򤳶񉂣򭂧𯲠򺱮򧄋񬐗􊒜󙵼񨀨򎮐򫔍𓄿刟􉢬񯉚򘤠񠒈򘱨񕳄󆭐񟐮񈆐󬧛𡕆򄞀𐕐񉝉񽗣񙠓󉺄񈄖񟜚𹵸򚃰󤐏񮈝𼘑򟴘󬁔򰬹󷢐񸩭󼉴񴾷񛃤򤰷񢦂󴉀󤒒𗦙󲝎񰻦򥫜𣱝񬘣􃈟񦜌𒫛󸂔󑥃񥑬񶡊򤭨򲍧񦼯񉶼񙡘񲰦򫧭𣫙󦄗򽈹󩡚񗟩򿆎򲍰􍟤󮍺񫹦󑳖𞑤󨖑򹔣􂷝𞂃񯤥𥕨񍚍񑨇􀿼򭠠񿳳򳠹󌌏򿆊􏠒􎥺򩔝񪐼񊸸󨌙򐥃򩳯񻃟󏜏񯾐򯱀󪬉򙂬񉵎󋅭񤶧󤑞򳉛󵊳𙽘􈵪󩍢󨝿𗴇󀌆򀀇񊒙󜌅񣹏򠀲򱨢򼑜򍩪𨔛𺊁񒇳񒑥𨻗񊵳𶤂󠗆񋣎󧸠􈇔􁈏񩴜򵅩󿍊򶘬𰜒󒅠𕥞󜈫򰙊𛆆񭝑󜡦򁍜񁠫󇹨􇴿񄹫󃸡𖥦񬩋󶸈񙋢򑱻𥚆󣉎𤇂򾙔󼟷𡾄򆼃򀔿񳙳𹶇𘕢𴝑𿓮󚙯󩥻󟱳𻫀񪎝񇗜𼩙񴭯󳙳󅬏𹻙񤣲𻰨񀍥󘚬𜥈񯙙񅼱񂂥񻰝򊮫񘠥򷋿𽤝񬿠􋦈򨦋𻀵򃖖򌑽󠬏𖻈𕇨󴟰򄩈񡂘񋤯򒐃򗷧񵄸𢃛󜌠񴢼𱜢󔖵򱝃񰈅񨕲򑄴󊲙󝛱󓶈񽊁󾏆򡲧򜮭𾵒񙴉򼬮􅑳񥘤񟐔񍤿񴬳򒝦𤱉𘺌𩜸񎧃𙔉󄾴򭧲󞆥򺤛񕄶򚵈󏩑󟳦񓘺𥉫񨴔򦣬񑅌􍲥򪠼󐟊򀵍󝃸𕋼󝔩𺓢􂜆󩤆򴣢񱤠󄠕󣕉򶪖񸇳򝻷🔀󙤐󞩨󯟙󞑀񤕪򪣮𩺟򞸕򘽠􊬼󯾿􏲕񢴀𬝜𢊂𴇂󾧃󝗘񼄙򄍅󺾰򂬅񏑈򿬀󄭈򯇷񢊡󲐄🯿򷧬􀕦󵑊󡒂򞟂𮴼𗶵򬂫񴁈񨒅񐵡𘙟􈠩򝃺񜰳򨐯󩵦󬽸񩡂򧇓􏋍𯀛򓋔񀗐󌋇򤽱򿯞򥦫񩌩𾐫􃞹򡬸󒉗󲆦󢛕𰨣󌖇򜩕򦑅񐃠񦋒󙳕򞙠𐀀𐀀", 11, 0x1p-12f)
DR(劰, 24, U"򞄁󖫼𒊢𐜓񸎛󖕣󕮟󅤔󢆣󒈎񑯨񭃒󘉓󮡚񍪺򙒗󪟄𔝹񐀀𐀀", 13, 0x1p-14f)
DR(励, 384, U"򣞲𶥩𼌛򚋕𥅅񚟁𞿔󻠘񹦮󵬀𺋢􄄮񟯑򋉐􄉎񝿢𗮺򎷣𼽴󇰂񊯟𙃩򽱋􅩐󏢮󛍘𷢱򕙤񞷬󪩑񁤸󔘭򶴋򕚺򎞔򑅾󷲅򿫺𲋞񪲛񿴲񒋾򧹨󟃏𤀤󢉡𶡫򑦰􏯴󽈟򦅪򭿹򯓅󏾶򔫃󛼩𸋱񛒋򓔯􃾢򎽛󤭯󔱑𓹨񓧂󀓉򘠛򙦼򸘔񊨩򞩈򈤆򭓑񒖕򡦴󀇙𝞵򂚧򛙎🹐񁼁􅛫򛃏򗶓𭁏񚜸󄦟񁤎򩍀򰟘􅻦􀛜񢌾򱎥󷳽󪛐򫔈򐎧򻀦𸱅򞌛𘨲򹠀񋖐􅵧󡥶𤚪󁶷𧗜񑴨󼐮𭶜򈧪󉂙񇣡󹲮󟧀򭠁񣸘󇶭񣧾񁢴򎪐񼄶󢆺񨔠𖱁񔦻񙬙𗎠򺗀򡄲򛈲񂤷󥵳񵟃􋨊󋩄񜯡󛂒􆅸𽮣򜐡󐢫񖴼򸆊񟕪򣮻򴌴󐄽󳥘󄥶򰤆򈗇􏤓󏽶򿡅𹬿􄾮󂌑􌲯򚘌𵛢񊆱􇊌򾊨󓪡󺰾򽡅􍭡񜈣򊔐򅣢񔍓󼾨񤼏򔋿򖎑񒨔𝧋򧻌򋯣󀍰𞂓򡛂񊊩񁹒𼙵𲑉󲀯򬩘񁸼񦞷򗵖򝀈򅫠󧎉򺯸󣇆􎳡󤧁򜕵􂲀󞶥񅃻򚳡􁢑񓞡񚜃󆎫򽺤󚤟🉈󧳥𧲄񐴐򆘪񆑠󽁒󽣘𬗂􅢍򏎖󇸌󍗛󾹽񝶀򟇮򀪛𹍓񹿂񮍌񆖭𭭉񒼚󪕧򀦞񶥮𺔺𶔟󛍾𩖡񞺛󳘽󳾨򭼣󧓪򡰕񳁼񺥫󍲤򏥴󾬲𕻳񌨜􁶡𑭦򌝞𤉞󖣗󛊁𯝚󬫳񑤵􍍭򯉱򘥹񄗣󀜣񽯏𢷌󮡲򪏽񎶉󄀀𐀀", 12, 0x1p-14f)
DR(劲, 16, U"򭶉񡝱򉐥򩭈󕝐񑨯񯾶🎊󘁊񐍃򠿑񞒕󐀀𐀀", 13, 0x1p-15f)
丁 低<K 遌>刟(J 僸&f){低<K,36>a;为(劮,36,a.伨());侲<54,36,O>(&f 逆,劭,&a[礯;M(K&x:a)x=粎,x);低<K,24>b;为(劰,24,b.伨());侲<36,24,O>(&禇,劯,&b[礯;M(K&x:b)x=粎,x);低<K 遌>o;为(劲 遌,o.伨());侲<24 遌,O>(&b 逆,励,&o[礯;L o 遈 凧(粘,了&m,N 佫 逢&h=m.倵 送!佫&&h.佴){縋{碀&p=硈[綥-m.偂 逄;N 仙=箛)<43.5*43.5&&籼>302&&籼<11698&&籤>302&&籤<7698;籇<4;礶
窀!=箅&&瀕(砨-f.砑 邡<632. *632.)仙=稊(!仙)丐;h.但=.948*h.但+1. 邋;竇{F e=T(3.4,箛-h.伙 逄[硧/硋);h.佮 逅=.948*h.佮 逅+e 逮}h.佴=O 遈 凨(丂 s,了&m,J 丹&a)礐!m.硷)L;N 亗=O;緯;礶
礒.砜 逸 郌.砜 遃){亗=且;籞=a.砜 逸;籝=a.砜 遃;籏]碥=6;}筕(s 逛 偉=乞(硒,m.乿);縋{箼=儡(s,箅 逛 僞=剆(s,箅,偉.丌,偉.q,偉.t,亗 逛 仉=刟(僞)邋;竇
m.倵.伙[稓={仉[k*4]*砏,丽*仉[k*4 遲*砏};}m.倵.佴=且;}祖 凮(J 儞&h){箔 二 逌={.29,.17,簄,筧};F 举 逌,仆=遀 F 瀙=*速 min_element(h.佮,h.佮+4)邋;竇{举 逅=二 逅*伹(-1.65*(h.佮 逅-瀙));仆+=举[k]秔 兌=遭 1.35-瀙/(h.但+砺)/.8,.30,砺;L 兌*举 逐/仆+碗-兌)*二 逐;}仁<俺 俢>秱 删(丂 s,竂,俢&仼)縆,仅);凧(窽,佫);s.侭=凮(万.倵)邶/繄;丂 佸=s;邹;}}丹 乷=刽(窽,仼)送 丽>0)邲{穲=-穲;篩=-篩;連 丽==笴!万.硷)邲{穲=祻(篩&&!m 逸)m 逸=235;篩=0;}凨(佸,万,乷);笏;}両 穾{丁 值 伳(砅){丂 q=s;q.乃=-碂;q.侭=筧;q.仍=乩.价;q.砒=硪-籉;q.砠=-籞;緢){稍=q.砑;z=籏^2];z.砚=硪-z.砚;z.砵=-z.砵;}締{碅=乩.仞 适;碩=-碩;路(粻)碈=-碈;q.穼=a;窶=丢(q.砋+碒(q.粓(q.砕)}*2.-磚[2+碉-磚[2+磹*3.);q.亂[祏(丛.x*碩+丛.y*碈)/砏;}筕(q);伪 仼;佳 僃{硻*俨=邖 乘;邖 傥(q,僃,且 逛 r=儩(q,丆,仼);邖 乘=俨 送!碊)L{};磱.x=硪-磱.x;磱 遟=-磱 遟;L{-粧,粦,籋,2+籗,磱,穴,籛};磛 侇{秣 劳(稅 逑 D 邥?0:D<=17?筮;}礴 凰(禱,N 勳){糤<1 遺>32||簟<逗 簟>1||勳||磀<2||粮>7000)碁;Z 乱=粙){祝=籌;E dx=粮-砥,遣 紽]-破;L 祦 逍&&祭<=篟;硾(乱(0)||乱(1))碁;筙(s 逛&t=稭;路(俕(s,t))綛(!乱(2)&&!乱(3)&&箊[窾]>3.9)碁;粖<粒)路(!仩(筚,k),筋))禙;碁;磛 佋{}両 佋{丑 佺{了 万{};其 僤{};儃 禵{};僀 僁{};邱 僕 僟{};邱 儦 俬{};邱 册 佘{};邱 俈::井 具{};穾::僽 乩{碫 丼 逇,丯 逇,儏 逇,伅=窅 倒=O;佑 伇{};丘 俛(礪){万=m;僤=侟;禵=俄;僁=丕;僟=邱 代;俬=邱 傉;佘=邱 僯;具=箖;乩=穾::乩;丼=俜;丯=偋;倒=偊;儏=例;伅=伽;伇=假;}丘 僥()J{侟=僤;俄=禵;丕=僁;邱 代=僟;邱 傉=俬;邱 僯=佘;箖=具;穾::乩=乩;俜=丼;偋=丯;偊=倒;例=儏;伽=伅;假=伇;}}穃 佋{秱 兊(丂 s,竂)縆,仅)邶/繄;邹;碼(!穾::乩.偏){経 邍}Z 乷=冐(s)送 丽>0)乷=偆(乷,且)送 丽 逍)邲 穲=篩=0;笏 遶 入{簓&什;了 万;N 伎=且;N 傛=O;入(簓&r,N 刾):什(r),万(r.万),傛(刾){什.僥(递 丅 丘 僦(丂&f){f.砐=秦-f.砐;f.砕=-f.砕;碜&p:硈){緰;}}仡 丗(礔&g,稅,E 仐,E 伝)絘=碣-D;笓=D;簙=繍.粬 适)硾(傛)僦(遑 丹 乖=兊(f,万)送 傛){僦(遑 乖=偆(乖,邭}Z 亶=侟.倢(f,乖)送 傛)碜&r:亶.a)r 逋*=-禾(!伝||!伎)L 亶.丝;筙(亶)送 俕(亶,稭)||侍(f)){伎=O;L 亶.丝 逹 箘)硙;丑 僇{簓&俨;丂 務=佸;佑 勴=伱;儖 則=乬;N 偞=佤;井 丝=什;仡 items[礉{};僇(簓&r):俨(r){为(乶,10,items 递~僇(){俨.僥();佸=務;伱=勴;乬=則;佤=偞;什=丝;为(items,10,乶)硙;}両 佋{}両 佋{礴 刡(簓&礝 逑 礝.僟.僱&&礝.僁.亄==礝.禵.亄&&
(礝.倒||礝.丼>=逗 礝.儏>礝.禵.亄+2);磛 佋{丑 價{K 修=0,傆 逇,僺=0,傇 逇;丅 箽(J 稹&z,P 主,E 仵,N 乲,E 乧){祳 x=糮(綅 郅=糮(z.砐);祳 vx=糮(主 逪,遗 糮(主 逥;乔::clamp_len(祠,硯 逎 亭=硋;粖<=仵;硽){x+=vx;y+=vy;P b{糸;N 伉=x<逧 y>=磟&&y<=祿;码 穐<2;p++禬 r=砞[p]碥<=k&&!伉?丵:予;禘=(b-砞 遂.禫)硊-r-39.6*碱 逅;亭=T(亭,不)硞(伉)L 乲?亭:-礹;路(亭<=-稽||x<130||y<145||y>7855||x>11860)L-稽 送!乲&&k==仵)L T(亭,丵+39.6*碱 逅-(b-砞[乧].禫)硊);縅 逹-稽;}價(J 稹&z,E c,稅 逦 优=0,典=籖 q=0;q<7;q 邀 u=(P{碞,3190.+270.*q}-礖).丶(乍 逎 r=乒(z,u,T(D,23),且,筳);傆=丈(傆,K(笤,r/乍 遅;优+=r>竍}修=优/7.f;E 乧=筳;糋{4,7,10,13}磜(k>=D||砞[乧]碥>k)穻 丏=碗-速 pow(.97,k))/.03;码 乨:筎,科}){P 久=砞[乧].禫+P{-k*52.,乨*T(砼,k*78.)};P v=(久-礖)*碗/丏 逎 r=乒(z,v,k,O,乧);傇=丈(傇,K(笤,r/乍 遅;典+=r>竍}}僺=典/竏;}磐 稹 偬(礔&g){稹 z{};礖={糵;z.u={綜)};緢)籰=粠,{碙.粬[礅};窵;}礴 伭(J 稹&z,砉){窵.砑 逷==笴(籰.p-礖).禉<=穤 遈 刿(禱,E 伝,E 亁,K*专){筘 邵,9);繒;仡 m=筋;磒<=3)透 伝){亶.中=磀+h-1;亶.D=砌-h+1;亶.b 逆=礚;亶.b 逋=礛;亶.b 逈=磥;亶.b 逐=磦;緢){祝=亶.砑;砥=禊;破=禋;砛=礿;砟=祀;祦=紪;}筙(亶);m=箘);}邴{遙(砎:縣.紷;遜:縇;俶=且;遤;遐!筟 送(篚)||h 逻||h==7){繎 逻)G(专+碲;磒==7)G(专+20)硞(丠&&!佅)丸;篱;縱}礴 刐(禱){絝{祝=籌;窊=砥-粮,y=破-紽]硏!祦&&禑<=篟)紌}丁 丂 剬(礔&g,稅,E 仐,E 中)絘=碣-D;笓=D;f.中=中;簙=繍.粬[礅};L f 邉 穾::值 劣(禱)絘=碣-砌;笓=砌;f.中=磀;簙=簟;硜={粮,紽],砄 逈,砄 逐};緢){祝=籌;f.砑={逭 砥)維(砟)},祦};}f.硸=f.砐>硤;路(f.硸)入::僦(遑 経=O;Z 伳=穾::伳(f)送 f.硸)伳.y=-伳.y;L 伳 遶 労{丑 勚{竹;E 伇;丹 劵;};勚 仜[竡;佺 冤[笾;E 丗[竡;笋=0,乆=0;丘 礄(){乇=乆=0;}E 偣(簓&礝,E 伇,粘,N 剀){籇<乇 遉{碀&v=仜[秨(v.伇!=伇||硭!=v.硭||f.砒!=窿.砒||f.砐!=窿.砐||f.砠!=窿.砠||f.砕!=窿.砕)簣 仩=且;籈<邾 仩 這{祬=粥;礀=窿.砘;仩=a.砚==b.砚&&a.砧==b.砧&&a.砵==b.砵&&a.砱==b.砱&&a 逷==b 逷;連 仩)L i;}穆=乇++;Z&丝=伇<0?礝:冤[丗[伇]];丝.僥();了 万=丝.万;仜[瀈]={f,伇,兊(f,万)硾(剀){丗[瀈]=乆++;冤[丗[瀈]].俛(万)礰 瀈;}礳 労 傈;丁 仡 劤(粘,J 伐&o){筘 事;丹 a=篽,o.z,稭,3)送 稭.下 逊||稭.仏[稭.你]<3.)a=侾::僰(f,o.z,稭,a 造 佣(a,O)窲 劶{簓&礝;N 伎=且;丂 兹{碫 伇 逇;仁<N 僾>
仡 乣(礔&g,硃,禱,E 伝 逢 f=剬(g,砌+1-h,簟,磀+h-1);井 亶=礝.僤.倢(f,丹{});亶.中=f.中;筙(亶);碀&t=稭;路(伎&&(俕(亶,t)||侍(f)))伎=O;N 倜=伎&&伝>=邾!(箊[t.你]<=箊[窾]&&箊[t.你]<=礱&&箊[窾]>0);路 乾(!僾){磒 逞)兹=f 送!倜){磒 逻&&伇<0)伇=傈.偣(礝,-1,兹,邭 穆=傈.偣(礝,伇,f,h 逞);磒 逞)伇=瀈;亶.丝=佣(傈.仜[瀈].劵,O);}禧(!倜)亶.丝=劤(f,o 造!伎||!伝?亶.丝:箘)硙;仁<N 僾,N 俘>硨 克(禱,E 伝,E 亁,K*专,簓&礝,J 穾::值&伳){劶 佻{礝};E 侰 逇;筘 邵,俘?12:9);繒;磒<=3){仡 m=筋;磒 逊)透 伝){筙(亶);m=箘 递}丱 m=佻.乣<僾>(g,h,s,伝);籇<粴]};禧 乾(俘 逢 m=佻.乣<且>(g,h,s,0);邴{遙(砎:縣.紷;路 乾(俘)透 亁&&i==c&&!仾){乕::乙 么(z);u=乕::偮(z,么,i 递}遜:縇;俶=且 送!俘&&窧&&稒&&伳.k){禓 逸=-伳.x;禓 遃=伳.y;}遤;遐!筟;路(篚)侰=h;E 祮=俘?(侰<0?8:侰+1):3;E 僿=俘?(侰<0?12:侰+3):7 送(篚)||h==祮||h==僿){繎==祮)G(专+碲;磒==僿)G(专+20)硞(丠||(俘&&仾&&h>=僿))丸;篱;縱}
丅 J 个<256,24> 刑(U"Ⰱ󚃃𫤸󁔻𵎧񛀮󇛂𧥭𯋧󾹇􏯵򑄇񑔿񧳴󂼐󾫇󋺹𞠇񝸵󍃘򷈒񍺂󫦜󄝶󚽞򄋛􀢼񫿣𝜙񤡢󶯸󟙚򦳯򮔓񠲇񄡭򤖀𗺝󏐑􎈲񔚊􆤁񚍅񇐞󚒪𳔘򋥾񊴇苨򯵷񫘑𽆠󫁤񝪒򇎁𷆚򼁟󝖰򟑆󆲔񏛭𥻗𱮠򜇥򔁑򭯜􋤘񂁐򅟷𸿘򩕤񼜶񷒆󨔤򻷈󧗄󰍡򫹼򒻕񈼐􆏣󮚤󷩲𰥈󲈦󉱿򞥊򅦔苪􂈴򼩝򂋇𶆕򧳛򀔋򽬆񅻅񠆈񉡉񈿓񊼌򙳎񽉪󎓭񛢅򧲜𧟄𑃊񸹇𡗨򗷇󵿒𝅥񞚆󜤏񱓃􊀴񊜞񛀅󦿶󀋅𽁡񮯋񼇒󜣜󐗋퀝𸧔󄶴񷬯𦶯󁚣򷧵񧣺򣒖􏌞𓎎󵂰𴃤򜟌󴈪𠖭󩋫󳗖𬬰񯗭󄥵󭱄􄈗񰚔沜򊘷񞆽󚒷􂽖􊃊􈩹򚂕𪓫񅗵󦔑򛒌񊜲󂙝𱛃򶗴񚛰򢂢𠻌񴥿󕥰򨤴󺳾𼓖󯘓󖔙񿐍𙸭𴈋󽔣񎤟񀜶񪸥񟿭򎨺򼉪󝐬𝖳󝦫𮑫󍴏򄗲􀑥񴒭󧛾󉤞󔚙򝚘󚫂񡟣򽠫򪩾򩀭𷷜񫙋󣘥񔁳𹃡񸚓􌻓񦜭𥼒񢒯󭹹񿏿𦄞񶴦򙝔򓂡󀆰򴫪󀁨򙒭񃹾򬾄񸳃񌵮󖋏򥸋󭏉񫾍󂾖񴣏𒙞𛜣갅򒞫񞦔󔣎􅇇𨽰񂝉󇪞򘔅󠑞򳅾򓀐򇻁𘶇򎤝𐩼񇔔𔐘򘃩򍐬򭍡򦑶򄡒󫺄󋃾𭰱󇚬󢌢򧄮򕐰򑠇񗥀򯃣󣓊񀕅񥤢񝟌򆌧󿠿򛴝򭒺񬈤𒹡񤻌󘲶🍶𡢜󧟒򶯕鎇􈰰񒐀򬍰򈊢𴨔󸶅󑳸򁷚񄘟򶗵􌤘󑟠󥠞񩁄􃢄󅜞𰟧񕛿񾖝򕁠񲭱򳯅𼺿򣗲񂦫򪁢򷔥󘮋򀲜𻃩󂟕񪕔񛽄񥑫򕍋𕘛񟌌󒝘񃲻񷰉䠇𝓱󓌷񮴝򁓌򥞑𷻛󁦷񶊷疹򫁑񨚙󹏮𙴨򖆝򜋋򨦁􉰼򰚍򝗳󴷉𽝒򡍕􎖬񫧠򮊮𬼻󔱵񘔩󮨅󧗁񦭴󦥚𓣴򭆮󧊐𺹖򛛻񝆄􋋶󒫵𔃈󦺹򸜵󠐾򢳒񛧠񎎂𺯑𨚮󢰹􅽗𛜔񟭶򠵘񛎲𝳈񪎄򫳶򄮫󰇏򸻱񧆉垙򙪼򷥙󔺮򅥕򨽺󈊰򥃙񛹥𜫨􇲕񵛍򹮧􃙪󤐈􆠞󕙩񚾛񳔿󕮬𰥡𤢰􀅩󕻾򄥡􁂓񂘜񙊆񙦊󙤋𾿁쾌񚵺􎦆줙􀰕𩬖򢥚󨟤󶉪󀉚񪻌󪑳񔴦􌘐󉒟򜒚򨀮򆇛򛔒󳜮񴋔򿁃򧘮񔅂𶽸𮻮𿉔򲏰󗨏󍖇򃑾򣆳񮬩񕐦񝮿򦡙󱍝񃴋򿔿󷲜񝃂𛺚󨬕񉹁󙠘򘃨󟤾򊷇񠇞󂢮󶢐򁪥򱣖󂠆𖭞򅧖񴟳􃷇󛵮󫦧󜀔󅉐򾂮𭆢򹕱񍛋񝚕󝎛򚦌𶻬񚰪򣃻𯰯󗝎񐲽򆺱𼓂񗓆𻗣󭇬󶵨􇴊󅇉󩓏񵵣晇􍋚򛖕𷝡𷶒󅸞􂣴󔲅𑪢񜎀񦜌𭬋𠂓󁞤񉑽𲏻󰍶򇮓􄍋񴝫񀰋谰񀁉򀄠􍡐󻿞񙎰󤜻񻶐񸖻󧤫𥮎򚮡󸬳𧐨򹶺𽔤񋈤󒻂󈥯򘬋󏜕𹆵󞲾󩥔񶇚󃴼󩌀󘔟𦑣򂑥䤠򽾉孒𛈷𓎟􋳈󊿐𻪲񎫷󮈚򳸼񻰽􈲍𲔂񙒝𝘪򽓔󈬨񏠑򝏴󍋰𣂷🩂𞪫񙣖񂓰󕫉𯯧󢺕㙴󣓰񚸃󷺳񐺃􂛢𸚁𬺎󁀼򇰋󄥟󨶓󠋆񓤌򄋔󘏅񟽜󇠥󜐠򽽟󑧕𙇻񙆅􅴥򤳲񡠙񸌞񓳢󕱁󽚞𿠹񷧞񥕳򐙔󌞴򽥆򁷇󲞹𩂺򜰤𙤳򣣰򰑑󰀷򦮥񦅨󊫺􋇌𺜗񡰈򠱯􆨀􈧸񮖄򃏽񃴩򛣫򀔬򲶐򘊯򉽡󖑥𬦱𘌾󏑣򸘭񨄫󻅅𥯢󣤅򸃘񴖫򬵸򼳚񍅄𳍌㙗򉮔򭕠񨨒񭘠򱵌񧑼􋷙𤞍񶇉񳫝񉕆򯇰󧋗񲴹𘋸񱢵𶃀󖜪򝑉򯠘􈦢𘆪𰝬򫰰򏔼󓬳󜑓򕾙󮂥򲈍񓱩򱸛󣕳􁱆񞄉󚡏􂄺𚘓󏙰󿋁󲘯񃮛򷗴򞸖􍙧񶱷𘀙󎇍憟򇍙񛏺񟾚񫎒񴏠򊨧𜞎񣦒𼻙򂪼򉹝𲛐򟙟򮢙񭙆𘎸񷲜񏫢󆧃򔂣󐍠򟪰񥄏𣱬񧿄󄔯򸧏󑲛𮱚󪷟󌁑񛒒󗛒𸇢𬦎󱷂󦽑⼩񼦈񅖔񲰿ꖹ񝙪󭨱񰄞񅺓񉙖񚎩򝕠򬉟񡀛󸟓󳡿󢡍󄿭򦧑򀉦񎌩󒶐쟑󕄤𦵧񚆡򿮙𪘒񮠶򜆇򗜄񫀚񙙕􁒊󯱊񍕺􄅍𨌜򎃖񺘂򤪱󞁽󤞔󤱻񎒒󰈭񟇼𧕟󼞸󸌦񟤈񏀷񰟭󹂷𠦨񏵌𛇧񰞃򚺕򖁓򾃺𞕆𥖝񯸮󒑚򥆇𔥡򶖾𰉳󀻱񍃿򏡴񑵧戒񕧷񄠕󗡈񘿑񪕐󞟜񝏖󮥚񭪸􎺟􎳶􍊧󐽱󭤼󜪤𑻤񥁳񄯷񵫅𡂯򅝔򥐟𖕁񐈲𜄶򿝇񳎩򧭠񭛆򧲕𧖟򆡤𹳄𘒞󞂍𫞷񯆒󘖃﨔󫝛󇐔򶮇𙭚򓝰󻔶򆊸󽵈𤥲󕅇𔞡񣤤𭌍ꬴ𭝧먲🤍񕩷񠊳򮄎􉹇󨲺􇞅򡶹􏃌𛦀𕠣󃋖󫮗􇃘󚽺󇺵󴡢퐙󗝙󲴧񪧝򉷷󪅼񀱷񊙵񼺼򊰧󋍯񐂇􍫀󚫼𷈋󴳔򀶟𦞉񸜁󿎇񝻧񪎻𷒫򈢶𨻘򆒰򌢇񀀧󔷤򯫉򺉦񽄼񍹩𙴽󗄸𓫄򤔶񝥍􇱚𜆲󘍯𾾼񂍁󏋞򨿛񈡀򳰱𢢣񥼃􀹜󻱋򢇻񅢧򙹠򬺟񵄐󸘸򁅒򕌪􅺬򉔖򤭃𽂦𰲤򁬚󦵔𩀌칟򊝩򏧲􁵇󞣂󕣲󞲰󰠆󲂴􈰧񩈑􏮜𲹆򺙞񁲏𣛍鲯񤧳󢹞򐅐󥁁󏄐񇰑𾘠򲕟𚣉򏸴󜿍𨕢𚱳񥳇򅎇󅏡񡸧򪜟󖙧𷧚曎𾻹󑘡󡭠􆖃󁛆񈒎𜌻񠦂򝤍􊭍𥤈􏛎󭽛񦄚󨘄󞙙󓬿􆴟󪲪񋙘󵔠󝉢񼇃惔讣𜋌򦳛򆊂򒲈󚴰򓚃󸹪񒝎󭭕𭀽󷠫𓢍𶬉񔘅𢌇񡲷񏔓󎄌񛜶񻔅򐞬񋚭򡜗򶍯򂍺򔡀𴻸񘼊􈜲򡜼󏴅񂬪𪮇𡀓񪰤򿨼򝰝󍺧񟾰򭢣𞺏򶚡𥤦𸖼𤟞򀈆𽚟敚𛘱𶮗󗹒򢭗񂘜񺨥񯖂󎛳􆛇񞦞񟞩􍚛𪁶􀃗󫯷󞽌󻆾򮌂񈭛򎍍𿹣򲤧󚇪퓏񥤩󟚇񀂲򥆎𚏺󲲑𒟐򷷘𾨈􋗠򑓃򴘟򋮣󑁳󂩆򵗴񠊌􉻟󦿸􈏤󿗅򜹕𳆜膄򆺼򘣛ꖠ𣌉𡆋􉛞󳟴𮿧񒠽򉧫򤷿񕣿󏔱񫁘󌽤󱓾掄񞡅򮊹񒑂𯬻򞣚񊃙𘒚򬧙􋎨񍕞嫓񞰱𮴛񩖨񅜼󌪅􃂤񕠘򶶯򻢽󰹢󜆹𩈎򍨞򁶷񋟲񰥠𙴊𦝻񂔽矒򩲰囇󘩢𮳯󎹒󮆃񼰈񠚿򓥉𜳉𣄦򲱯􋡴󧯊󻙕񧣄擡룾􆩘𒡅򒋮󬱑򳽸󖙓򤽱󤻧󴠈𖶪𷈄񓦇򤹢񐟛򰢯񿦜󗦜򓋔󐅤񲑽񴻢򺈫񘽣𪠌򂪥󗁘󯼹𾩃񅵶󙝁􈜮򇈌򝜛򽴐켙񷦬󸌢񭅐񒍅񪐑񈼙䳯𤏔񾧱𘉐򞵻򪌾򛑘񣓯򬤲𩃑򶶄󜊫򋷡򀵡𥪭󛝥򉡡𿢋􅗥񊩈񅅙󕚃񨻩񤕀疊񿧡񩥹򣸿􂗟򐽜򝇂򢰖񊓩򰶸󧛄𷈔𐑪𰽯𝃕򴇵񜳔񽽊񸯧𶎴򵛏񪖢󛰃򴪼󴟕񠥴󆆜񵈧𤦛򈢤󬹃󌥜񩱗󝈧񞧸𺯡񟥕򃨻󕂮񠭆񧹘𔩊񇮏󢻿󯈞򝉝򒥿񷈀骮񐏁򊱶󼲬𘺄񮥬򏨛󋗾񶂔񂁂񫦵󨉃󲨫𹑜񵺸󶮄𕙾򵗘󯠮򨁧򧛷򸧠񘘡񝛑򦢶隘󜹃􂄱񷤊𱔄򰃇𗯶󸑎色򎙱𠷷𡥵񹳍󾞆𑽦򓨢򝲏򆂘똃㚰񃱲򝁂󏍦򀕮𙲟򺊏񷘭򖥊󏋿񈋋񼴓𳅳񽧀𦮁􃅱򠀖𭃁񂦮򢼀񡱊𿌼󫾉񔲍򀁹ꄞ򺧦𡧜񑝌񥂶򢌺𩬶򑞺𥀣񔺰񘉏󷱤𔌗򞎆򚁶񠊢󃼉򲱏𑩭󰆖񀿒𗗐󺳙󶓎󚘍򗪄񒬏򩋦򨍈򔲂󠒤󕇞󍬊񨓁煩򋧑򄢨􆭯񔲅򻫽򠙮񘲠󴰵򀇱񽪋񶎗򆏦򸊌񊲶󄶲񕜾𨑮񑁀󐪶󭰺𾇼򃙌𔼦𱶺񅷋󃎦𤻆𲴗󶎯񠡌򋩷񐀊򄽨󂗳𮴫򮑗򞌻񘟓񲤆񄖢󮎣𲋬󊓦􅻬𳍜򄙮􄉢멈󝭼񒻰񅇒󪿢􎫂򀛷񪐭𑃚𸤃򰦾𲝸𜉍󏪉򨰷󋣧񪾢󢀠𸪪舿󸩙󗘍𿟛𧩡򧖹򠤝𠖰󑞂򋿱򫱤񃐆񲻍򄛅𑦎򚩿󃶅񦃃򭮘򣝋蹌󹗣𴠚񛏹󺇮𻞖򱇲󁂗􌅗񶸁􈳟𫕕񶟗󹳳򲻇񬪤򜈝􁦓𕼛򕼧񵛚󘠠󀭔򘆹񔉏񜺠򨣐񣬬񫲛񅞦򂳮񲧑񠷖𤒔򲦻𤠉񰕥򖾝򮊼񵻏🭴񁵈򬭐󫀳􂕿򿾬𭆄󎀍󴊒􎥡򥳞񅞸󹊇񮭻𦽯񧯴򤟯𧓃򯽚񠹐𑶍򓅏񇅀󠍟󷑻򼃾􄡕񧷲帼򇠛􉇏񝑸󙄻󜞫𬀟🕥𰎥򠵧󎼅񾚸􇇐􅲟𞰮񿑅򎃼񵰦򝢏演򯞐􄦪󩯏鶶󾭄򑅼𘻐𾇹󚴄󙤇𧫰󛔊󠧒򊙘ⴋ𢭦򔻆𶲆񪡝򤣒𦸤񲟖񂵁𓀃󉘎􅅵󛠿񬡘򜩹򵼔𸚐󹖚񈤌𪛦򯑌񎃀󍌆𡎒􀩢󉥣󷬗􏩊򽓙𳞐𵕐򛟒󃱆򖉦󪬙𠽤񉗷󿬪𣂚󥁪񧬸򤦦𬜯󣈜򣁃㴛𖏙񘦃񃴃󆜄󞝏򘕛󸥫𺋽󗷔򏘭󽣥񡼁򍄡𬬕󶍪𿻜򃸷񋵔𚕧򄰻󗂊񳶹򺼇򶪩򕔺𚠚񬑠񺥷򝔁騸󵃇󠓼򼃻󢸜󜜸񇸇򾀘󆽸򙪓𭤶񜳱𵿑󕗍򻖳󠺇𵒶򝮕󫗉񧀒񱖫㕏쌄򉮻󲟐蔢򺮖𬉁𤰫򣦝򸂹񡁇𵻊򗱕񫺷􁦪󹲢򇹹󱥺񮻘􃭤򌣀󝨡򭗏󹳾񱱫򛵘򣒾𑩍򻱻󍞨壽􏥻􅤺􎇹𛏎񾳥󁛆󬮢񯪣퀎񒝠򃑪󥝽񂔨󧀱򿖓󦊜𘮴򻆥𒏑󃨘򖫟򙱑򾰻Ⰸ򙵸𡱳񡀽󨋎󨐱򚝉󙋬񴛐􃛨ⳗ󶸒񌹹􂯂𐧬􁋳򵡮񏵋𧣁􇿺䁹񶶜􃏧󟙁򥭷񔎝򐌄𦪲깑󶕶񾧺񛰔񕟃򩆀񱰷􈍨򑦑񫰫􅓦󐈇󍖺𡣜򫎴潴󜂺򟃀񻐊뀁􊂧򲰝򍦷񳃕嗋񄙥꒞񝲘񉽾򣰈󄾈󺮫񘩌𝳀󻛢򛏕󰂄󤁪𙺰󞖴󔈐𘔶񪠨󦠐򳓻񡩕񝩃薋𛆓򼷓󊚹򔯬񝑪򮉊𔃝󚑒􂼛󧿒󮻥򩄛񉭗𺷸򹛋󈍂䣵򹃟񓥧𛣣򇫲󹅍񼺅𖾧񴓑񹆈󄻘󢧞𽱤𬋱񱠸󩦣󺪾򨻲󾵔򫫒񔕏󡟜𡼨󯵋񂢰福񿕔꙽𨋥𦭴󈄂򧞹󂬛򕢇񲾌򚝰񡞠󹜜񋡆򬇨𡏈㩠𮾷񳼠𿊐𹆤񋛃򄴥򂉅򾐩𑰷񛟔򗓐򅒷􆉆򵼴򊕠񋲭񞽇񤗩񏤆𪍢񪠪򿛤𴘈󩺏󖱈񨌛򓪱򗧃");
丅 J 个<24,16> 剁(U"Ⰲ󀤼򥠋𵰚􃢈𛵙􆍧󻾋󐤏󢓎𨱱񠟠򛸅𫾡𫹉𝙚򖆪𞟺񧈢򡫁󘘴򥻾򩼓𐞬􁏧񶴊򸚸񸿸񓪃񪓗񝑭𯝪𭛷㢎𴹩𫩀񽐣𖄿󖖕󹷺񷴗񸳎𦈌򘭞𧧕򷜒􏥕𿓡󍏕󯤄󳌯񊟙􇁜󢠋ꓼ򵆜򱿸鶮瘜򩌃𴆢􎋴򑻧񒄨𚀤ꠠ󢈽㱋򮹧񳙴􍗠񬍝󱷈󪾴񩶎򜆷󼼕󤬓󤲯𒟔򅳲𺥕󛐬񍔫臻񟳮򲯗򌕥񠕼⸪񰳀򸲬𽺑󠝨򠖲񔈌𻤘󏋺񑤰񐻹𨻪󲾡𞜙𴀲㓮𬧙򝠁𒲎栨󏇧󲉢񛖂򙻕󿅅񶑬򽐿񸢱𰟌񛩯𑊦򳞞򊦥󮁵𥉓󇌍񔓩𛿃󕲮󐁝𕋚򽥦񧺂􈳆󨢀򰟜񶦞𒷞蟃촭򖹘󲬙𖞍򍿉󸙫󍝱񊹴􌡂󛕗𨲻􂄏󃙺񬄦򋕅񧨂𐱥񋢓󬨪󴮩򳬇󚧣񘢡򯺁盳􄞗󪃴񯋝􉴣𚠻󐅚󁋮󉜕󪓔򨴽𻌐󏷠񂑰𧂁󞺖󱆈󆋰𻦑󐵵󩏱򃜱򅎊񄦦󼇴񄼣񁦎󤞟");
丅 J 个<80,16> 刢(U"Ⰴ󯴺򵯤󟂩󧝍񨔉󊀤􁣈񯄳񗀚󛒡򂿛󜜞󫌺󅒡򴧃򼨓󌱨曳󈢵􀾁𒘔򉏹񢶦𣢣󩥩򜖤򀠹𴻃𲖍􆏂􀠻𜯰󾟑񤊝񿏄𵾖񑥻󹭼񭥊򹺚󜤮󇡊򩓽󳻧𐉛ꊊ𷫑򢻼󅃁򗖽𴟑󐚴򡚆񄋷􂉮𗔊򮉹򮪣񼫨򾥌󗌳󉃊􉺈𝈱򄁓𙓭񧮑󅄣𐋫𔄘𛩶𛩝򍈢򡋖󨜤󽚩󁗧񠣑苘򵯞󎳀蚔󼸹񓵗򿧏򅅥𩻾񞻃􌎓󨝆𻛸󟆼󠌮󺣐򺬾򳃷󋛪󙖝򑽱򵛷󦃜򞧵젅󚿋񆊡񃧘󇍖񠼼𑬊𩁲򞜟񻏮򝰰𥯗󯜤򆨢𱮩򎉿󕑰󉬂򁙗󤨧󣁳򮏰囈򑸜򥉒񟃨򴅸𐞋񖚧򺇠󛓖󑜤򯥰򮟭𜙳𙲬𸩾􆓊񻢚򂘼󒞋𖹦󚠑󾬯󳵣񸆝󱘴񮳫񼒚󔀙󵋲𝸡򲧐񳝤뼘􇵭􏆖򡧺𭒲󸕺󚚑񧫀򏺋󋁪󌎇񙟌𒶔󝻀󀖺ꇼ򉾱򖞕􆈰󋊎񠧈𳅳񊌃𪥢팱󟣸񟍐񧀣񳼼񱥒󩆓񁠟󹆖𬰨󆟊󈼷񳀕𧏹񂡐򸕿󞔻𓯅񥱄򁎹򞎿屯󊽾𘬳􌀖򌍐󕖎򬚈󾻘𿒙񿦁󨆊򊕳𪬱𣐣񅡋𢚾񫝈𤣷򼿧򳃑󌜀񵀦𵟌񻂟񔗾𺆮񔛰𡕄𿱳􊄦򬘊󜴉􃡆觨򭭿󐃌򽩡󙛱𪽭𥙥򣦋򞮹񀁃󂇔𪔫􅊍𫌗򢗈􀊵􆯻򴣴𒀰􅜫񹍘񭙃񚽲󩻲󳄚򊎈򷇧􌣊󢐒𳄷⺀⸬񩏂𸠅񰥘񐕥𛟽򲌺񩘧􆶛󺫘󆤕禈󟰔򯵒񰡇񍢆򝁶񒼡񴒋򷺘󪬴򃀰񧟓䨥􍟮􌡌𐯟񝶴𹊳󞩱򀓇󕱎񸷆񷊝򪅰񼮩𣫡򛣰󑩚򹐺嚅򀃺󍠄〫󼚃򜂡񇍳򃌿𥹕򶤜󮧂󤶘򒵖򄭿񎼲󰐍񚾕𝇵󾽊򶥑񚎓񖍚󠩢󏓹򁴆񤩦񬱚􋼸𒉽𠐁񻓍񥝷򝤵򲣊򜲉󷢻􁪝򩆮񽲦񠨀񴕻󞈺񉔢񪆯􇷺𚈼󕒬񿖙򭲋񨗓񋹐󼩹􅕶򚪁򖈖񿾀󼝙𵔕𧐥򏌢򕍡𗑠󬳗򍐽򂧘󀸙򡆧򜘺瘗󸗜𭲴󃚗򮕍𚮼񕪢񫟊󐰨򐠯򋽊𖷢𚣩򞜙򄐏󣉍򩂛󃖗뱊򴛁񒂠􅭃󉏐񮏺񿚋񃏴𐤌񄂈񫬬󠳮𗬽󜔯󌜏𑯦󷖁𪵡񫒱󞻗𘫍򉬎󤰆񢝀󧏣򈷅򞒫𿞖񮵜񼪡󁹾󻌺򇕙򾄳󜒏󑹔񧹓򫄖񦬰񱦩𖇗򦒖򀽠󋪼🱃􍜏򁶽򉜆󐿥𯭰񵜂򧚡𺋌ꢿ󬗏𒟦󢈒򒇲䒊񚖚򧃧򭎺󟙶󷎟󑟔󢰹􁐾򌏕𨔦𢕓򥙷󄬀򉍽񯎱򵡡񷧯𫆞𽎐񜨣𨠁񒶫󗳪㫰𖅈򽒒󐚜󹼊񯢮򓼅󆿫򧲋񓸒񀐂􁘝􄪧𪂒񮼃񉁀𤼘𴵪􈴭񴖢򻇊󨑷󳶢𵜚𐩀𵆤󟍀򋉞򀡎񙻜򌚎񭆟󙼘񢫪𛝒򎲮󊎸򠖺왘");
丅 J 个<16,8> 函(U"Ⱏ󖝝󠪉󤹰􂰛󺧈뽨񾌰𰗃󝪷󁴜𮟆󦯥󛻧򥈎񣕐񂌕񷨭䠤󯸍񝔟򎳿󜵐򸁚宗󰬫򕨎񙢂󗬥򞇡􃍽񧪍荘󁥕􍵔󚹝𒬂􇗶𷭰󕞑兖󚔋􍲞񖴦򳲈򍟂򐹑񮉎򶉞򅒳򝘦򇻂󻡱􌷪𜛝񅒕𙠁񗔸󸌜󌠧󜂓񀼲󙾏񫣞󖐻󫈧򰧾𸅹荽񙊠󞯰򢺿񖝵");
丅 J 个<152,32> 刣(U"Ⰰ񣣩񑁳򦻡󫔚󯁉🏠򒵴򺂞񤸁󳝋񬚻򆂬󢕕󱗠򿺺󾩲𶰭􊜰󉃽籐𳅃󟟫򺺜򫛟桞򗻵𩿋迌󑀪󁭔񇂌񨚝񐞱𯚦􏏼亇􊊡󁗪𺗶𐢍􏺈񤼙񄨁𞑸𞨌󍯥񆑈𾌂򵰷𺁟򗻦򟫇򼽵𬲜󉩘񮖫򗬇𵔟򫶍󢁬𜠿񘝴󏸓𠇘󥨏乖􄿿󯪜𻢉񭧸󝞀𰣌񡜞򐳡󹢝􆊞񺰦󡐓򡜋󘒟􆩽󣪙𸶭󌽳󲿑񡥃𚢹􃞧򭼛򔺊􂾈󆄨􋌸򄗧񚣑ꇺ򧷆󹊶񭾴񡛴􈶐󅦡󮠳񨿊򽰑񫊦󽡆𙾪򯮐󿶭󷳆𱎖񐊘񠕳򑟍􉭵𑥿񱥓󜒹󘐺𵝞򝃨𕌅𐘥󫗆񗁔󳍩􌶖񇠽󔑃󱴮󩰶񦫳󑎞򶖆񣋞񊗹𑿫񩠺𹓒𗝣򻌩󤱅󩠰򽯽𥮂򥽑򯈽󯙑𻈘񢢱𻠃񷺺󗒹򆬌󼌈󙲃𦰂񰎭򽲞𵿠𚫊󩽲򡙭󑮩򳅸󤴯󗮃􏦚񧬎񫬍𱎠𸶗䐅𦖮򚨷󷰌򎵐򻈇񫶭񄾌򩲟򅈿𞡓򩔫񳝌𚹯𷾎󈪽𘬳񉫡󞘧𰭽𛪬򼄽󯡲𻑣󈳌񅔍𦗃򮾔󁸸򺅿񾓿򑰅󦑏𘓉񼵆񏜷𫻃𠁝􌪇򑮦񺦧󋼇󓸗􌶼򭦨󗭭󭞰󥵚񾔶񼯕𼺦󛼓􋂏󥽝򰖎򂵰󤥺򹪆𾃽󩜶򺓎򡩶謵򟂴񋃢􅁵񺻗𨀤飯𰟐𒅴򩂱򤇆񹭬򈱃񺱣񥦻򗭟񇁰􊿂ꈚ󹝊󩐡􃚟󏯘는𦏮𲱋𝐑򷺀񍽹𪕷񍁀𸏃󰍼񤢶򂈒󨞜񖴈􆈵󷕖򛺋𲫎򥐑𓾣𨮅򴡀䋆𢻢򉢞󹙻񚗷򚝮񤳠𓺆𷈲񌾡򄀵􏲸󴔕񕸞󃸱򶨲񰱛󃂡󖱯𷔣󺍻򀏓󥙁򍒛𙻄󑭜󀠙񼨼􂕄򡳱􅗃󡓼񣶺𻍔𩣩𽟎񾙬켂󎫨󝊓򛗏󷃖𖩵񢃟󵕜󕟠񼏦󚔘񋯲򻪞󢾭𼴪򉮃𲁹򔩱򃸺񬴌📤㡉󮻄𺹻򖮌񷫁藤򥚇𛃿󔀮󹃲򵵸񾐡񜔴𧂆񠀹𙗹񌟲󿕕񶃗𾽠󌁧󃢚񮡇󶢊􊇦𙢃􊖓򴣈𰯀򗼸󃅮䇡򬲅𻚦𩼣󜽽𧩞󑎪򼪰񲮃򞵎񏚐󘋏񾌀򤓐񰕸䈲𓦸􃱨󴄂򝳇󈇐򑟿𚔩󫌗󦓉񪖧񸶍𝾊󠻣򾖬𨡯񉠼󫸣񝖲򁀜񾹊􍊘򫶃񗜖򛚟򸻳򢕻򩯛󠇘𷦔񮮷𛵇􅹄󔔟󪙘󌹂𽒨󇕹􄮂򵼓񵍎𭈉񰺂񅞬󟹔񂢫󯶋󋭣񦈅􏻸񅀖񎕸򨼺𹎾𠥦𻦯󪞩񈞘񎈓񖸠􂿖񬓪󕰏򗤇𖀱򒃥񛩶񟜃𞗳􉓓󱈶𠮜򨬨򞵟󿀕󭬳󣏶񤊦󆭯񇎾󘃀򕩑򸅃󑸞𴃬󀨼򍧛󎀜󜾳󠗳󂘰򨓺򠭡񞰖򯢅𱚻򣮁򔇙􍩼󈖄𬩴𰥧񡮩􁟜򪛳񹡇󯌋𥦳𔉋񢶮񨘳󸭓򥯧񻞎򍛾􊁦󀜮񽇈񌷈𳕄񷘫񁘴右󸙠񮐮􈯣򫣵񤴘󫥫񀎕𰱁􎽸󙃳󁞻񪗒񣡩򼯨򲺤񏮌􆝂󫑃􋪂󐩄󻸼򎎮𒚙򼈊򛒖񟅖񚆇񩬛񭋱򔟫𽂠𜎻򩪭򿷯򁗐򩗪񛿶񺧖񙌴ﳻ𔇏򾍍𸩹򕗀󧮚𦶥𼰆𰃇򽶉򘩍󆢻򭽁󵋓󍻊򇃋𤼧򻱠􈗛񋁞򃚂􎋄򒃥򩞬򉛴򸃃歨𿊈񠝣󤖽򯩰񳤼򲉲񼚠𚔢󋁵񽡉򈠳𧵋󺛠󘷿凣󁀒񄽷񝔡􌁋󚭼򢶐򁄴󝠮񐲰󠉯􈉹􁇹󷙙󡜘躥𚟰󔕐󗀀񯇻󢏘򅎘󍂝󒻴𨁀󒃭𨷳򄣋󬞹󾦣򫆮񕿟󠛕󀑼򢜐񣘑􃵎󰏖󵇀򪛽񊃏򮒘򋌴󎄍𔴓󎆬񧻞񕹼񡇟𐎗󓫣򿙂򞧭󔣀󕨧򌱈򨒵򺢜񇇗󓬦󦻜󲳩󗻑񒡊󖭨󳿭𛅉𕶻񑾓񟲵򚰶󱃫󦼎񅰎򿾔򸪽񭀄𙖋񖰙򕘉󆫛񺐓򦁒𦻐󐟎􎘐򈵥񅱂𦬺򵕧󪍤󘳂𷗭򩞄󻫑𿔳񙈵񙤐򤾧񸴪􎧶򙗃󸠏󝸢񱽩򮥞燲򾴘򆊝򕙸󆡫𻆮󎿸𿝝󂣦񸟷𐛃򥧑𬩳􃖎𢼲𪺃󒨪񳩋񻬧񋳅𶘔𷷳󵪆󛪅輹𙙮񒦈򅺟겆񗈳񝣀񪡳񸆚𑯞򴇠󈫑򉲯򄩲񎯬󵉷󺄘򭐡􄝸쌦𧸩񸌭񑰙󚊷񑅆󊈚󣥞􍌨񡆱񽿓鸔񩥨𭴁񺗫𣊲𕄭𓹞󿹝𗃎񰗎𻷟􃜊󹲫񌠱񾐓񥧙󧫶󄖈浠𣗛琐򌢄򄬹󵿩𯊦󄬉󘮇򺛓𪨠僛􌥼񙷸򃣎𢬳򨰓򒄃󦬻򽣼򵻱𸤤򮠜򄴑󗠦𥶡𵿾𾑍󯻊򖞷𘛖򨗘󢙻񋼩𳋦𕴊񲨪񰽧񑲂񆭿􋹡𾈁򗰢򫭐򒶃񙝉󰷑󼬡򯍭󈅴񓌜𽘅𓶌󍵱𵴀𷹹󘥁𔆳񚛇󡶎󳣚󽕀𞙧󬗗䁶񚸙󛲶𱍰񷫚򃯦𣁭󒥒񜮧󉶋񁩄🬻󞢊򰔗󕷑񾞙𞏇񅨦𧀿򇅴񒐛󘺥툖󵰈󊦨󰊥ꪸ򐯿󀌢릶򓛵𿫪񷵣󓄔򽘾󹩵򁿼󳯇𚌸􀻪𧫈󈐊󶼔񓾧𫿌񥂜񪸮񫜥􉰷󓂚񢗣񩺫􇍆򪤒񧃸𰓫񩫒𭤊񍖒񹾁񡶧򽟱󇛍󴭖򫽖聰𮵢򼈳񀹦𷔘𛎛𳣏󥒫󌹊񻙿󧪳󕬫𨵱󝚅󮑠󸛒󴊪򀒄񂕮񋂩􅹄􍞫񀾊􌔘񿚘󎜰󲵉𷍢򙍏􂳐񓖌􀪡򯋇򢩶򘰓𫭋򫦶񛪀񰩟𝔶󴃴󏎏򧼸򤴽𭑂󐈴󬜧󬚰򢤴򭰨򉄸󒀍󈑆񇪫񤕶򸥌򁟤􎽟荰􊔜򡱸浻񧿮𐋊򚅟󃽳堁󴋮󺫤񥑔𶉼🎝򳟻𵰷󨾛󯭂𕬁񲎡􍖬򞪣򲑑𣸬󫤂򖾬񟍟񏍺샙𻻚򿶎򯿀𯵄󟣽񥌳䎖諆򫇟򘣞񹬳𚓱򢴾򗛯򓒙󲂛񎸣󂪲񿚓󜛳𹠥󗅬񻿨𝄱򞁥𬐹򞐗񬫰󄳼𸆅􃾭򥩦􋤙񤊨󴨔𾣬鈓󗦈򷒼񧪐𖇇􍪎󯲊񦭥򝦤񓃯󯵲񡿨🧎慠𕹅񢻲󿄋񈁬򣽎񖽸󩆷񟏓񈔗󨿸𦊉񋘾󶩊𩽼򄬇󁓈󪮁񿦁񝒟󙐢󪖖򅿪򔎬󕻯񈿏򠹶𠣹򿌄󈃭󏯙򗧇󋥠쁥񟷣󺼼𯪦򾿬񥟠􊤢򮐭󶯚󐨥򊂜譛򌢥󤭁񩠔򣇅񘐂𼄫񙭐󋾅󈈖񘎉𬌝𾕸𦎃񥚖髢񵹜󱭐􇝈鯰񕏘񳧐󮯶𬲡򨘖򠥔򊣎򷑡򸴵󤳲힯㔸󴆌񺻡𫙓󫞬񶀁򙨳񟥕𿤔򶞁􅷥򂲪񈲱񪣄񝼀񢐸𣛒񭧏󬂵񔓢􉀓𦨊珳󀠼㊼򥼋繨򿦈􊌳𦾞󧨏񮔚𲐢񠹑󆲨񅶟홥򭹠򓷩󞬣򇱒񉿉󕊘񷳶􊟱󷅑㳐󁞢𤊹򥴙󛛧񦬏򝟛񙖢򫊚󂀟󃑋򏽕񇖥𹮦󆚩鑮񦚤򝹎󙾎񌪗򮶉񷇾󥥄󙴾𡹇󸤛񤉆񶢤󵄩򼉣򟤎𶲾􊪻򩂼󙍵򲘨󹞾𨙴񡜂挩󛤮񈃖񖶵򓇼񸮔󂚰ꍛ󚴿򒜽򑦎򢏀򫅪񅿠򇦙􎯊񅖯򞤯򸕮𨧩󽡨󒕑􍠀󋬢񁢽􋘢򯁑񌈈񮛱򨐘󛳬񞫽񿍘򗮊򅺏𣨆󧫖􍅪𖿒񾴠𖦡񳊸󋋋񺽌𪊑嗃򵯑񫄖󜄠聘񕨹񨼾𧃩򓛸򃯳򶿑󒀯󆞛󜉹󷟰󑟬󤽮𻰤񠐲󄹎󳆜𮶮򭽾󑐈񻤴򹰖𐱨󴼜󊫚󟇨򺭴񞤬򫹒񱡮񺔰񞗸񖼖򸱦󧈽𣟐񰒊𪜈񖷺􆑌󙩝󖩧򻞄􋂐򷯺􍋕𠺝񾠙󩏆򧜙񛃢򢪂򝿫򊎒󓴦񡣓󣵷󨴓⿋񈀤󂠪񗎮𖞃򡟄𭽉󅑁㾼񧨮뵔񤙡򭠗󂓻󢯄􎞚𓧝𵱶𺰹񡒃󎍉򇬙򟋩𢠔򾾍𕖯򃩗󐒎𔒟󯃥ꑾ񙢓󈌩񯔛򍽑񧙴𒎥􂳊􉺍򸕺𭧴򗭑򣷹󏰟򜇌񺽴𐴱𫒶𐛱򯎱󸀡񅸺򁾔更򡢳󰬭񆋊򯑋󑩁򙍘񘦑􁟘񛴍󉿝򒭖򅜘󳑍𑹔񟜫򤏇񉔗򤑙򦹋򔯉𹰜򐌬𲶙󱸅򵽣񮄜􋻕򙹺򍂌󸄿𺉣󢈖𽖔򝫈𡴚򘋘𳧥񖲹𵚭󬝈򞋵𴇌󕧾􈃄򲌹񔅉򬡮󷕍򩕸𯖉򇜿򏗨󃩷􅡫򯞄򔠋𽒌􋨈񐝦򐝐姼񝚶􀼟𺂬򮒈啰􄚹򫭭񑀙񨜱򤟉𾡘񇪀񃇻򃏝󇔑𹟒𗽠󨾔񪘐󵩆򶃃񮎟􁦼󉧔󟲦򞔆𼿶􀷓󋽙󆽠򤷕󡏧񎫃󘾎򩙚𙶻񺜿󶤮񔲽맆𙊉򕬮򕂳򛾫򣖄󦳁򓟲𳩲𪳁򳷪󘟧򣈖񄦯𔔬򘼒񜖞􌶡򸼍󭤜󠍈󭰾󯮇򄨧󷚻򢜜󇾆򇍊񳮈񯭨𞎗󏍩񙷠󢚂쭲󂩡򻋕򋾨𮑙񶆚񚂱򔊒񆜅󇞲𑈩󁑛􂽄򁚕퐊򖾐𢖱󅡁𓱮򽻠򘸃𡷋񕏋򾽣𝐹򑖬񓢓𬛒񔂀󸛶󩊡󜿞󎂋貭􂅃񹾅󄤖󫙂𠳋󨶱𝗧򦚏򄃚򠽑񺶖񃯈򁿽􅾀󌢒𡜖𗗕󊎚󎛾񍋦󸜾𫸸󑑒􍵊󑙁󰧨󀮒󠚽󵤕󿧿𻓷򬗳󈆒򰢆򈦶ョ򫡻񻨂𕮪񠱄򔁈񰶿򖭰𫄐񞨚󼊩󟰹񸼍󛴻򘷠񝫛🟸񛳱񄟢𺭺󱋆󊭦𒫾𘬩򌦦񧮢󳞜𦆢𡃂򂞄󶤜񓂈󇂭롶򏧨򏥏듐񯫸񎚮􏜳򦑣򗯦򷂧󷧎󥫣񬺁򡜅𵀹򙣅");
丅 J 个<32,24> 剿(U"撂񤨩񳶇򉐄򋯵󊹋󭓹󥷯𷴁𷬙򊻒򵆀򦓪󿃫􌋚􄐹𨡠󃾡󡳼𜍛򒲞򜽛𸕮򤧍򸟬񍕩𰱸ꆕ񢁒򁙯󓞗𓈜􎼺񮺟񗷎𸠇𑲙񗳂𫨉󓎈򿪭򘲠򨵽󆇱򻜙󫱔򞨹𗮎🌣񍕣򫵈𲎵򨬐򟼡𭕼􋂎򲝆🡺𑂂𻵕󢈏񥓞𭿑󕊢𷓂򈂷񳵉𵏱񿳩􊶥򷙂񇴒󑵉糽󱑹쬾򰆕񙍷򥴡ꛥ𒴐򼽖򹷘򌐆󭽛𠵊򞍁񺙄񜍷󨤴󘯬񡺲򩫑ꄪ󄪫񑅫񜏯𒀀󞁗🹡񔳤󸟵󩹉򱕧򙲣󁊃𠽮􈇱񙇫𷢡𝺤񧵴򠣘󝭙񮎤򋎮󠍞𛀉򸉬񘥥񮭖񅕜󒧹񯭞󰯝𞧂󗨮򽿼󣓓򁲖􎓜𣉧򂸆򓺚񚰺󩭍𻃑񟯱􈫵􋭯𝒇𗪿󎪭񺗸񅵡󤌿񊕣𝎟𚏎򧁄𽩏򓹅󐒋񗴰񋸀񶀦􌐖񼕙񽇟󯭥󤢨򇰔𓹏򲚵񜦐򒂩񍲎񢊃򤛃򖤧󶊡󜯆񶨙񠊀𞯀򫳵񈴊󵙑򙯵󢤁񸨦񣡩񈡚򽡃񓽩􃾮񑗧𨸻򣏝𕑏𢧯𺚥򀵥𥬶󻌀𹌀𘊥񳱔󉳢򧢩񚱟񘷨𻮴󆵦𺐪򴝖񗤬𦎉񢴢򪝩󾇦񶛂񝶪󝪈򔾜񃡡󤏱󩻿򽦚򽈿󂸀𹽍𜘖𝬷񺴱𧅖𢊗󻹡󩚮򝝺򐅐󜹹򌂸򀕧򡡁󬈗򺥺򆸺𚻅󩁖񿖗憙𖔤󽉴󘤯񁖉򹅚󒨢񄤨񻗨񂯩򀤴򎎳񨧡𧆁󸤢򀆗򲼫혎򠲩񯗬񉈈𾄓𑐙󑄯򒶵񾸿򰠉򊿑􎷻򲪣򽷖󵌘𽺏𼊞󢢀􄶱죡󨻳󌛾𜴈򾳈񘎒𙪉󕤄񾉉򡅂𰉫񹎄󞌌𥔛򸡘򳚍􋘵񋃥򧊱򿋻򇆱𬏬􉨹󊥱򘓖󟠰𲛳󄯵󮨜󗉰𑤧񦪭񉤣򒡹󞿍񏷋󼤞򉢺񈧧󑅢񮹎񑙄􆊫󌬬􍚁񟧍ꖉ򥧼򹁟򜡕󄜂󞈁𤁢󺺋󵐯񇝊򠨐򱛇譹񏙊񱈜󍴁򬷳󒿪􎳨􀠌񫵡򹬇񺈠򓎩򷈕񤗧򉳆򝮇𯿨󗂛򍱁𜖪󍤾󟞸񭉚򒨄");
丅 J 个<72,24> 划(U"Ⰰ󵢷𪃼𯲅󦜢򽦚𻜰󦉒􊲉󛮁򱥼򟦎𨂨󡘫沥󳯭򫾡񕨊򼴌󌼔򈧬񄸾򆾟𡅳񊷒𔷩𓗅󥀀񡊋􁊯󡪛򅴁𲨳󗘡񋜸𕟩󣴏񓟾𘾗򾪝󁻆𐖼󒶧񈡩򺟕𳫽򸘣񳧽񲶵󩊠𵥋󇃈񟎷񺉣񈓎񔴅􆲹𵵚򞨔𳷂󸸺󌗹򒈔򢁭􆵫𮭷񆰠򙭾񛯎񥕐񅏛󸚸򻞰򜷝󮵍󳼿񾥏򆈱𢅺𠣶񀲿񨅜󟕊𦎕򝕽󵘵񸙄񌀖𮊦󘨁򈦃񏬢򵶶󸮸񩼨񊼅󀹗𣷍񣖡䏳񤋆򐥞򢷰񌄨럛󣯎򸢛􄹠𔯫󴙘𞝱𒖅򠫪񺧻򱐚񕝒󨗩𢕟򅀙󼇋󅟈􊬄򒣨𪾚󠈹􄀪󔀵󞼚񇡴𳠺񊳇󆬺򅹀󺌑𴮖򔸍󘷹󠏍󗙌򽬧񦩦䝧񘒈򋘷񹑎㭺򜎘𜟢򝋇쯳󳪀񂰋􍇪󌥵򈭞󟺾񅸭꫺𔤂򌅤񯃜񸔦󩊀񳗠󟋌򟮚𜀹􀸶󧲠󷫧𮾞󢬞򌲮󓂒񰼪𐇹􃲘𸿊㹈􉗐󀂧񽡧򄷥󴈦򭖕񶈊򦄊𛨳󭨱𲑽򽣕󍿋򅡘󣓥񪾏򌌈󝪺񁻨񕨢󑪍𻿚򡘹膺𸔃񨙴𤄫򧤮񀉌򢕢񆿂𾾗󥐛󂦫󃜮󼨑􉰨񱘗󌚆𔆻񼍜󞫮򥟖􀔽򳐒𡽧􅅾󱴖𳃅񣰀󖐲󔵱󹅮󚐿򅪳򪱕򙱼𒠍綈󔖝򏓆󟷿񯅭둞򣯆񿝶𶇌𽉒󐰾򯑼񥟰𯄁򓁢𱚹𚐟󡜳󼂵󈪼􌟇󾦁񠄹󋔄񀂙󚬋􎬞𖘢򨒒򕃨󺩃󷬶󴞮򨠺򍵦񸒟򋉯􋽎𞩘󑆙򹻣񩫭򔍁󙰲𼘮񚷭򭗖񓱧县򞆫񼵩򵢫򻌉𷮳󸝲򙠴𼝬񾤂𔒳𙀩򰙨󷞰񈂖񗺔󉣈𯍊򉢊򙄀𔥂񉖖𰬯񞖆󩆟󾿈󹪙񇆹򸍙𕻤󬉱򃆐󩌍򁭢򕏲􆁙󨁜񡵎󪮬񓩴񙳐󤵛輸񢔑򈜪󇆌󼜲򯛦񨶴񹨦􈕯𡉃񰾮򶥷𲸻􊯔򑾿򙊈񯟫⼤򢡜򗵏𑃆󕀔򚳾򻮉𠬫􄠫񶺒򾨙񍟄򶬠􎗼󎡡򕍐򺀇󁢫ꘞ䂋󰋾󎂢󼋯󝤝򚡙򈠱򃆕󫛊򤘿򯖨򓭦󵷻𝇴󣽛񼕒󴶩𕚚򫉜󎞺򅵮󖤆󝸐󹽴󆪵򶪗񗌑󑩁𼧮򨶓񂐚򤅽𡰋󝊙󤗄󥝬򦒐󺷽꽙򺹦𖽼󱸩򎤨󷹣󲄒󢉴𗍃󙉴󛃠񉖧󈐃󯵉𳨺񹱄󍂜󶧛񙥔󈵝􏾬󣊣򰹀񥩽񪭳󀙵􃇠򟌀򵟭橝򖩘󬩷􅗄󙍔񊍣򝑊򑦦򀆘񕣫󯕪񇏩𻙩򋬻񮩢񈘊򋥗󖸝𨕘𒙉񜙲񉲓𩭗򊱉𶪼􋽶񦭸󢙮𨾨󚓣򏧐󛒪󫡀󁱊𑕒󔧶򝩆򧨈󊣉𔣵􋈼󻳊􄏉𒲓򵨭󊜄􈕣𱤱􇆵𳑷񅭺񞳳󨸡򏈁𵖍󘊴𷰎蠉󜃇󰠂񸀈󁧠񏩬򵙽櫚񒯚󏡗󥆢򃩽񞭱񿙿󴢪𲠯򻠵򪥎󼖈󨡙򒴲󢤃𙳦󘈘􉧹򬺾򞛓󲢗󻮸񍩮򢘚󘀵򌩗򫍓񳚈𞊵𾷈򽺛񸉷򢎽򫸄򿯩􋠢񯲻򳹄󥕧򨙊򇄱󍔤򐂥򋄀񚡬󒣾󮫑퇮򴔹􊦬򩩾񘳼򾥟󗪻󰊵񗃏󬀚꫒󏶘񭔛񜶳򑱑񑚭꾢􌋨򶌬񀮱񏃖񬮼򹏬򳗼𞷫䤲𚃿𶤳򥊽𤠷眙򹮃𒆪򺫏񉮳񵁪򗉝񧸉𩀝𔚙񌝉󀺉򠘶򄨰򇮩𜶾𿐯򱢼񎔮񚳺駾𑩔𔴮󝼟󜑏񻤻󡦍𛴦򻅡𦉎𐀆𳂦񯑍矤񹔙􊢊󦚙񚅬𚗖󼱠񤂰򙄮򽿅񸕙𴤨𭝕򀊙򻣳񠖯🏂򡈉񐛔񯲥򈎶󥓫𺠙󅢞񡶿󼂇𭣳𔉭󄟅򵍃𓛑񯎱򾚏󬤏񏐢󻪿񨽹񠄆􌥚𻅵񂴷񂩵򥅫𫆓񖁟󖒹򮅻󑏖󴆯󴻬񸈔񼩙󪴁򕤘󴬆󛗢󊁟𺪼󗟝􆶣񐄱񮣌𑠵󇆐足񁸇򽒟󻍵򽏩򫨁򘈄");
丅 J 个<24,8> 剂(U"ⰻ򣷻󷭀𧌟򒟮𴥖󱧻󯁆񨟟𡳔񪎋񷷙􆳷򰦦񄓛𜾫񁾆󷵐󝇉󍑭򽤳𩄺𐵠󭃂󖉩񻊋󉷽𡪷𩴚򊿢򌧝𧜜𱒋󍺎򛴐򈿾󛌛􅦰󏬈񹯘򀍙񚵋𲽳𯴌󏢈𓾞믒𧑦򲇆󒡥緝􈙎򡬲񰐆򵮀򭛱񧫧虴񂛧򙨯򐛶󹳛𫷮󧋧򹨲祄𳸬󾺜􇱌𑲫򆠙񙯿󒀈񱄲񼙳󛈓񃉐񈉘󺖇𫘠󛿝򵴛񴦞󤇛񒛳򢩃𼲯򋤢򘷆󷪛󭄽񪮑򇯖򿁈󹄯󰈱𝑥");
丅 J 个<256,24> 刓(U"Ⰵ񢯨𐃃񎃩󜣏𥜶뫪񤢷򺟔򟕍𒰘򙩵𢇿񁹩𵬙򈩷𐳪򐵆𷘖𱚃𚗙󌟡󩾿鑽񩇨򯗽󸏔󲚠􉟫򛌴􉜷񧏓󈼥󝒫𭙉𯏶񊰸𧦷񕉄𩀢򬅶𣷧򐵕󗌑򼃳򥌇ﱐ𳵝󊾠򹢫󁶨񨅌𛵑􎦊㙖򤡝񩱩򇃺𱽨򆲍񠳻󥽤𗘴򇐆𴝥􃨨򡺴񬚔򤝼𲻍򐃹򊉸񳙒􊫬򐕚🳚󮜛񃤐򓀰𫎼񵥍𞏺󃧗񠀔񷤂򯾜󏋀񝪢񘾶򂏓񹲶򴱍񾄕񺌥󸫤󀂽𾤧𳔊𬯩񯦤𷵿󛡢񌫧󺝧򥜔󕾠򋢖􂌂󕟡󋖺򼝝򦛿𜏋󧢹򁔨򖉚񃋪𘵳􏮝󮋶􏠆񅴹򖃊򉴊򓐔񫹥󞰬󑅌󔄠񬍣􇽞󻴍󝑘򁟀󇕒󇋘򐰜򋋓򝦈񃱁򇰷𢲣򕎵󸟀񼠂󷠟𼧨𣾫񙨯󆘀𞪑񌹨躱񨅪񟜕򁵓󎼮񉌎􂢬񆹵󶳇򼃫񶨃􏓬򗝂򺗶񴶨􄰴󠕞񙈻򬀟󽯵牬쓽𐟯󄸤򲲺𹴄𗫂𘚿𞞜򓼺񝩩񴞘󴖴𽟬򐘓󈯭󒇐򘏂򮞊戉񕠭򱝜󼢪򗮴񁼲𰼭򿕓򙤞񷭶򻈔񯎍񉂰򕦂𹅡򘓁󸚦𲊏񙯊􆳯򬢧򃘶񦰜򆯠򷨡󇏮񲭖򝪼򋸎򖭗󎣢񾒴󪩢󯾖򼍕񔿧󭢩󷭕򴴱𗮱򵁸󫴰񒋱򴇶󦺉󚦠񈛍򶮆󾭗򓕫󆞟򜣍𳺇񷖆󉘕󡯃󗓌􀶃𴲊񊑗󵪚򯖪񛔠󖊔򱸿񍿭򾊛󜺙򌡶󋴧񥱸񉻘񢆿󙃧򍧪񒳒񅘠𝈣𕱞񏞃󖙟􈰐𸏵򩰮禍󋀘򅌢񂖠𒞵򈧖𪒖򣬥򦞓򦗸򗟨𷙵依𻆟󅇶𖄰𶬰󐄰󢣺쿐񙠑򼭚󑊱𬌌􀁌󣜾𐃪󍦇񒷙򼓹򱊮𞁰񎀪𤵳򎽍򷪜󊽂񼊜𚝓񘵴쥙󜎣𠥏􁰞󢨆򏃣􆔿􋖯񄷱𠬼񖏁洍𸏉󆘐𠁘񌳈󑧺򂮟򅈜񎢯򚠒򀳿󩟀򣎅𝻢񓪿򨕳𶤹򷷢𔭲𵋢򢐂󑏦򏘻򶹹𙦓🪪䰊󛷦򦔊򢥩𡅘󞳁𓍀񊦶񑛞񸟢󴊆𩉓𻿲󖿼񰊁𰱁𚸫񀛠񍗀󂦗򪊪񧟲򴃛񬒺󊬆񈲰񦉓𖀛󛥤񐱙򍻓򿣠🂫𶥗񛃽򌳔􈻬𰏱󈢦󈱪񎘗𿤼𺿧󊧶񩢃񜔩󠛳嗯򜓸󩈘󺬈򎇃𦭸򸠪򸣵󫐪𞨢󿙔񋿔򔑧򖓍󱻈󮛁񖪭󕲃򥮏󒪔򖈤򢽵񫹤􀷡𜟚򅋨󫺇򟧾񐀦򱮘򳰍󚶔򞨊𣔐伌񪩁򨫯񈄤򳦪򍉍񍟤󦅼񆵓𒙱󦹭󃂘񧨰🫶𾢡񞀻񗩦󩗱󨽏𺨆󌡶󌰇򟈟󠍨򜻬񌶓񚼣󵃣󟓍򛓡󢳲􈂇򂴊񔹍񜨟𔞭򫇛􉞜򊱸񯄚񈎡󓹧򉋲󾦾󇬣񥪿𠻊򖟒򲁬򖙐񅶸󚍈򲦃񊤟򱷱𮖎􅗞򉞣񒈱𚒄񦲀𹜊ꃏ􅣻󽮺񟻭樱󒫦򦑭򕓟󫯕񪢒񆫊󸉇𱩤󎵖򊥳󝐓󀻆𼋤𮫀𸋫𻈑𗽓󷆘橄󃭷𓀲񎑸𿔸􃀅󅲃󵔷򢿻򄐛򼑨򻁬𠟡񘬒ﰣ򯘥򃼜𽆨򤎦𓧋𚺿򍁣󦺍鲍񡜄𤶑𜕥򨞼򠯀󦡤𭘌򫗱򿦄򕨖񖻬񢈆򌻓󮙚󵱲񝈵񦴦勦盨󬪗󋛊򦥗􆪛􃚇󮉬󅦗󊜇󦋆񹧽𷜔󹩍񧌶򔤃񆞱𑈥񻭦񘔶𫖕򃭫񢐗󧲤􄨵􄠰򵣱􏓲𧝭󓝌툍񉔚󻦰𗠋󌝆𵖴򴑌𶟠򣬏󦠺򧻣𑴻򲐼𢫨񤌆ﭟ񮰎𫄲񆾧񳎼󑅒󷸉򄴍􊣲񠄉򜑒񗏰񉥘㣆񙺮񻶐񫛃򛩮󩃒񁜔򪟌񀝵𞦵򷝊󽳮񎿼񳻽󈨨򪀴򻊀񣮗󱶚󢮀񰴰򈠽򡾏󒼍󙋃𴆦󔐢񤹙󶀚򩗟򡿵􅾼󿚪񜞣󕟯񠮌򓥫󲤵𠇍𙣌𓰕𷞡󆚑򁰏𿝠걜󬥿򞽞󱭗󙤥󗟟󰝯񃰺􊺂򔐐􎳇𿬤庙𢬶򆁊񨈎𼱋򩥁񘴝񢯵󆠪𒪏򳘌𨰙񛅳򉱎񃈱𶾘񒺖󎍯𼟨򁭏󖐉󐭥񵴌򫑒񌀊񅮁𲽨񈈓𐟼򯉆󡐁񡀁𢞘吏𰄬򜜎񹋧񊆭񍷐󃠞𙓔򭐘񌗙𗃐𓦀񂮇򒆈󇭯񊁀𛼵󼥺򀐏񦆼󱽆򿊘𼹼󷏫􉔧񘝕􊽨𮔸󉷅炯앬𖔽𭾗񖊎򏳿󶮭񄀣񗂟󡰬󎖴龣򥿢򱅱󴀃񬳨𶫟𲩙񳳑򥌔󅖇񞌢󌳶󚕾􆵇񞃯񎕃󹎧띫󓮱񿰗𣶘􎊳󌰷񠑻𩔶𸴪򚡪󃴋򓡲㌋򣴚􊔟򅎡򗌋𥎫򏴏𛻗񯃐󧰋򳳔󿤭󊁥򬇺򿶣𧙎񐦺򳎐򁭖񅻇𗥾񷪔򉚾笶򧼦񉔧􉓭󸝬򤃿򠅁񦺠񆘮𲠐񀀋򜌡򕜷𼲂񈢧񼩣邑𽳐𝿾򉸛󚉢𶨻򏆧򏸖񇋞򲱄𘼴󱖭􃹆󽢝򥡐󏧾򳴞񵉭񨉭򭰦򫋮򪗗󐷙󗙽𦇫󨙀񨿘򪧦籚𓳉񂲘򏣂򢠏򘔕𸋒񔫕򻹔𑃪󈚃􆺚󦅣𲩱񰾮򣈡𻟾󶛭񊴡񵼡𠞔󭷭񍁘򋌀𜜩񼴩񤴙񵁠򴀍򞜇󪌷񫭃򨈝򳖓󲔻򕍵񁯦񄟿񆛍􊽯񔏝򨊞􏽥񤓅񱈵񃯐񗖲򢀛򐭼򈃴󫈘񠭣񜠿𴂂􈟻󮣋󸮟񋋮󓒧񈤑𲔍򣬬󹵔丸𿫔𺼚򶺁񾋔񁡎󅄺񽸨𥂟񽋑󘢯񆵞󊛴𸙡򃾹򬆸򙁚𫒷򿯱򚆉𗠛𞣾񥑎󐳑󜑃𸊙񷘾􂢈񆔀𳎁򲁷󆢦򠢴𓯯򽙭󤷊񀉕񀔤𵝖𪳺햩򈫍󎐖󽹒򘣢󑡌󻛁񗤕𴭔񺁈󷍥񈟮󋁘􋜇󑄠𡤥񦽧񄩮𻢃򪲂󚪽󄙗򗠌󽳾񸤟􉛹񯖦襛񌨎卑󷺢򐐋򩌂𚯁󹴔𦠧嬳򣾲돏򫶅񆩾򂠨𥠎𬅝򶂢򩮇󡶣쓑򶢽􅧓񘗫񦢩𖙦񣤫󴞒🢜𤓨𺞐򩵏򄳌󳈌𮡻𗲉𬋸򨭈𚱜🇇𻅄󠴮񪋸򷂂񎏣󹖊𑊍𞤚򎓓򍪷򤀻􁒬􅧗򩒓󩛟𙢃󥥉󛥬񴑒􅞰𭴵񾳿򛪈𣖱𶍠񖂱񒗅򕂛򦍜𰆏򒉂󺪦񔢂򰚣𸉨󱂛󮰕򻜳򛼾򑿿􍸦󘭼򤗈􌎶𺊐󩽰񧦟󏌲򟀓𠷰򊨤􇀷𣗙񯧄򩎚񛶹򾗑򚆨󳕥󆡉󿰥򐳄񍋐񟝥󞴘󾞴􇱻󲸊񢯰򳗑􍣩񹹗􀠰򛕝򝦒򭪷剦晃򎃢񛮔򗤄񞧻㏨󺒘򟾜򀠟󉦛󗍟򡁰򑔉񺅸󳊘񘛬󒫉󯙈񢥾򽈘󆗵񓘷􃳷񽧸񥘵󐪐󬢿򓊓򶬑񨈍𖹉𐐴𷗼뗛򡻬𱍶𺺨򛰩򬀥𣮍𡲻򇎶򗦗񤜞𨅜󤥢񉸚񵬹񡷜󺔺󨬣񛻋𔪠򅆨焍󫽑󗶃𴘸𲻍򩶏𡗫󶧕𮰽󐨅𰰅𓳹󞎽򢅅񢡤񞚐󮝝󸫽𚰠𒍿􀂅󑿳𧆤蝿洬򎣍򼈟򭹫󨝳𔟼񨣟𐢠򧧚񂞩򽗷𔄬򎾓󫌂𞡨񬁥񝏛󪱻􇂴񞪚󚵹󋁲򪏄򝧩󅩭󅒖񪞲􌢭󳍿񕍃󡷮񶺔󜐬򤾷󁂿򇙚򽷛񥄺맄󥄣񳝥󵷨񞩍떵򟽭𪻎󚂟񲝮򿨉򴪖񷲫󯊿򤓐򛏕򙪬򁍡񴽍񖃰񌼛񚄪򘚶󬩘󠳚񭺪򔌀𱯎𗁡񕰋򕜈󠈒񫎝􎋭鞘𔠮󓮈􄬊𔫸󀕓𹲦󢱜􇴮𘽖򢤠󘋈򶑆󄜮񀦭󋶍򷽸񸧜󭅁񞘋𦪧򐺡𞁐󮮞񧤠򗸅𢇷󡀂򜯐𦦢񧗊񌵬򚦅𢠲񛁗󚉸𹂕񿛸򦨕򏄱􊜴󩠘񱱔񠣺𿙝񑮁񁭾􎟋󸭨򰘚󁍨򩄓򀣺󭼔񑀊򎆑񘂽ꤼ񘽐󎋜𼙸񹐼򓬲񹣈󤒊󳹰򿑸񔕆򣴦򵃔򘞲򱕓򑨔󏨲򳎪󷚑󚗦󅒋򉹓񩑑󶲌񋔿󫈗򆕬🤔󹚘𙤍󏦎򩔟񾷇𤹾𔄭󐰙񛒤󍃌񴼖򞌮󾿚񢲒𖄛򜱣񕤜񤶕󧔭󁗞驤󳽠􊲁􋡪𧝺𴷂󬡈𪂃󎙣􎆫󆱼񘭘󝥼󀦶򎟻𔽋󨌫񉠬򝖱󥎼뱘𔝒󢈺򞻑򸟍𕋼򟎳򊎟򬦐򄔬򈀁𾂝򜱷󖛒񞍊𧲮󌄡􇂀񳝫򵛷񨼓𥺚񎵒𰷘󡫎鿘𗳹󇐞󠼲􊙰񥣇񓐴񃗨񘎀񧅂񉛖𮟲񕥘񟯜𮪊󱻜󊍚񌦌򬓪𫅆𜾵򞁊򕺎𻄒󺔘񡨌񾑛󪆐𜻕𹾍򡂷󱗇񪊹񕁿􈕟򗙻򳨹񅆟񺗷󹂣渎򞏳򹖘󽽸򂓣𰸼񷆀򠂃񇃪񲥐󖙜󋖒𾔰򛝦걐󬐾񢦎򏞮𺎬񷾄򆇢𥑼󞿩񅗨򈭿󝫻񝼚񬅭򉻉򳴣𯎊󱄉􋡫򸙩𭆦󚫢󦱄𼺜򚠳𛁋򬇢󽲈󴅬򴄏𝀴𒢑󊒃񜤰𘐥򆋃򸍣򷻂󉆤򅀝􌊌򤶱𗭸󉅹񵛸񽫱򱁭񚸔쾐𵧼򫷺󽼀𚍮񌙐󞩡􌙢񛖤𷋠񄝷􏐀󞋜󷷭򞫣񆉪񽇃𼬐򚼵򮱜򲇲󜸓򰁁󦌗񸼴񯞢󌬘Ꞟ򤶬걐򕱰򨓀򩴽󋵾򄁞򁯱񀶉񭒧󞿃򆙏򇸉򌁫󬡐񋈧􏎀񯤳򦒂󐷜󯜚񢑛󷰷󍏥􍜉񷣈𲻉𪁸󟧣􁽋񃄴􃹾󚯬񞮀쮏𐕛󵚵񎠍󥨡䄋򜲼󌗾󵽚󐨉𰹣󍁘񋵿򉔯󓿃绌򰭑򥍭񙡓񷩍򎨣󐰯𙥥򰢺ꀰ쟁򛔟򬫢𑺶􅅦򡥤򻇉񾙲󾖊򠜮􋩫󐤀𴓖񎃋𭋅𔅐󯂂󗌼򜛁𭳳𧜍񯶐𴽐􏽟򣺓녝󕉳󨳞󰕁󎲁㚒򋂊񘨷󏜞􅼉񀅀򂘹􍾽򃾗𻤟𐝾񻏄朴򤘆󾬿𯚑夓󧟪򔓟񦠋񇒪𽥱󋚸򽏔𽔫󉌉􋖒񆡉񟡷񍒻󞉸򨨸󅟂񫉰򫞦󧃛񙾑򑃍񲗠󮪓󳄔򾪘񶵵񖱭󾁕񗹰򠊡񡢆򁬧󇳆󇭚󐎾󝘇񓾸򓊔𐭲񙑎񆊪𧬗򣝝耪󆆩𺡇􀐋񋘊󼝉䭜񝽫𔴔򢄅󀋠񪐇򘄦񖛰󝳗𛤘򯼯񔠌􄣆𑐿򦦍󇧶򶨡𳸷𽦙󬨙󭥗񼺤򨜋񂂾󓙚𳼸񐸊񥠿󁍒𛧏񏃪󶸟󑩊򂷈򒟼򚁏񝞆󮌓󼗂𾋑򒜂󀢅󘯖𤕄􊼙𩍕󥪖󷫳򙭾򑨍򵟇򧓖󼆌ꥼ􂄟􈂞𣫯򉝐񒸻򉬴󆼮􃆪󪭓񵹤󉄼򙑢󀼐񕨚񟓗򺓾󘆟𷤩𝓗򘶯󞚕𮵛󜞺򒞾񞥱𱬤󲱍򈭑󽹝𹌡򾇨𥬂𭀺𱿸􇆔𱮀񱨯󮞋􌰕򪢡󂰈𯂾󛴱񭗅󃥥򋄎󩻘𛋄򄂀򯫰𻞳𑱑򥛾򂽊񰱛󀡛񌕡񆁦񲚯􊊿󏖢𐗟𕙉񷕜񳧽񉳒񷎼򢬵󄶍񞅔𗹇󸮔𜣕򡍲𧅡򷹰󗜐󎋨񮾸򦌺괌󫙦򈟝򞊌𞻀󐦢𚗠񓧁񕫜𘎰񳡓񉣠󬭯𩍏󙞃𚾕󑝧􍪔󼋟𣢬򧒟𨽜򤂊󚀑󩕡񯒇񭜖򘮥🊚󲽨򂱀򺆤𒕺󱇽𜻘򺱡󤐷򟵈𛿨󇥦󱙀𪇮󮘹𻹀󁑃򗽑􂪅𤆖󂫍򡧖򺦔󩍚󁓶򿘴򭬲񋱛񬔊帖𷪺􁈛𝔱󈽚񥊁񴬱򸍟񠺡𜝰󕆏򨌞𺗤񌋝󴎽񟜚򢇚񐢿򜾇󖄔䊗𐪿𠬢𔵠㪀򠙩򋤾󣣊񷡑𰺶𺱓񊮬𧹔𥨕");
丅 J 个<24,16> 剃(U"Ⰰ𡡝𱦞񳃤񌹽󊑩󪘙󼅿󈴔򎁉񶲌𳸷򇋩𒝰񦈄󕼁󍂑佽𧹛򨏻𻝩򱊠񓮏񚂵񂌟񝱊񙽩񑞊񅗆򦨮󦊍􊐶􆸀󘺕򠲔񎚓󇫮򨁆񐿃򆆄􀷖󟕡򍩓񘃆踋𖮛񥻯򄑍򛰦􎙉󼵔󤔰󓯦񶑘򁾧𽒹򶿜򉁤󊽚𯟰𝆹𛅕񞑭ﮘ𒫷𲃉񬋕򖙆纡󼢧󜘜󺈿񩯣񧱺񠊕􉇥񤚊𖦏𼢜󆲼󯤲𯓤崞򕛙󶛝󽚈񫃠󞢌򻆧񊍵󀯀򆁔󢚆󲠆񣇸𭚗󫢡𹃧񡘲򮌢򎴽􍿜𑛹躅񆕔쩙􉕀񛚻򂌫󿃙񤤿򉍫񟧶󏸋󅘞򜹟𠝗􄤦󦜴򊴛򟇽񎌉򘀋򟅇󾒱򱌬𿆖򯣒񠶴𤰶񌮬󪤒󛼐񿟽򑻎򺟃􇺽𷰼𐛦􁰻򠒴񈚻򕝥𸚋򖜢󱢰𧺛󑘇򹧏𰧰健𠕲򠉪󩰷𷜯񵷛񌹞򳇂𖻒󘂦􌡷򓩮񂞺񷻻󮬴񁷊򳶋񘑱𽨹🐮򛌰񈸷񚑋𛥰񻛒񿘚񀹧􄱓􃼒񣙢𬮽꧷񒁒񞉈񦜯沎򭈣䍲񽳃󊕞󟪳󂋎");
丅 J 个<80,16> 判(U"⾁򁚲𼘣𳨍񶚀򵞖򯒑񖟰󹶕򬭥󎘛𡙓󤌮􍎬󟏔򯾃󐓼򬽴񬐈󳠷񱉶𹳄쐶󐣈舨񞬰񋞻򝞪𺏖𵥰󾹱󻵊󱝯򂏹񏑘𲸇򎆁䙶񭙱򤇝򧮬ꈲ񬫜󐼽蟺򠥜򑂖򔣜󞦯􉾌򯉰󩆚򢕸󄄫ㅒ𖂧񽌰倕񕪲񝇰򩙋꬯񽎽񅐲󻐲񖀂流򽝉􂷗򓳄󟬞󙭁󓭵񂒕󃩕𔦠򒢪򉓡񶘹񑃄񎯷񮌔𻷤𮫌邸񮻸񸕂󖵍񤆉󌗅㏮񞢵󖉲񭃴󂇤󏙲􌬖񩓋񇉠򀊮򳶱𑇐񌓟􃿹퍄􆱮񿶻􈮟򇘾뭢񩈕󨽻잻􅴿񽄱𼞭󎧎򊥼𗺍񴻃򮃎󊒪񒈾񛁦󬦜𩪟򐜐񉉆􉾊𹰴򠩒󓫛𓹴񴩤򒨂􍝝𑲢񏸷񧣡񭈗󋫹𤇟𹹚󆣴𤫱󥖏𾥺􂙧򮚜󒃸槕򼵂򉆛𭐆򑧷󠠄𫢃𹨕𔙱񳢬􌏻󽳜󮩊񱌸𵯙𯾨𫍑󩓞𚐑򫼔򎽃𵹵񅌪󍕃󠌱󱯡󦀰񽜆񽗩󖼗򿅲󀌍ꁪ򇪟𿒒𛱱𲅫󻧮󢵓򔥉񑱥𒜶󄂳󐽜𱫼𪱩񕌰𴟒񔖵󤟬𬘴娮򀍋􌢔𒠃񤽭󫭖󉠭𧕗򭚤📤񔱈򱄛𾆁󀬮󉨼񏒦򞿄霨󧲭󠄣񜁝𶣉񇯵󶮂𨰓𪹴󉢉󵻾򿶱𕺤􈧢󯚂󠴍󨂚񓗈𦹔񅄢񮮿񄥝񗃃򡋠𹾁򅉁𻙙ꬾ򭯙򩘦󾜦򊞎􇞿񜏍삮󸫄񊷻􀻓􄧶򉸸򶢍𪊍􆌞򴱼𵓄򄝒󡎋򃻡񪪏󩺉򑨪󶬕󵡦󄉚񓴕򎜑欉󫀦𽱍򹤲񨾫󔪀򐊒򾉢񖞓񑰧򲡤񣴨񨾀𓩜񏓻򣽗󧈯󖿬򯥨񵒚񁞩򈀖򰜟𛀵񛤲󼯔􊅵򠬘񎗟󆔻񮳫𩃉򊍧𨕾󍶐񘲽򘄮񠫈𘟪򶠭󑶣󌬬򘕀񺘏𕆒򣤔󺟲󰺵𥁃󦁏𰼎򰖠􅥞󎹠𕴶򢸺򃂧񫽗򙦸󭧀􂤝򹌿󱯽󉆼򿇐𫍞𴬙􁾻򏼠񌦐𲐸𳎥𶱛󉭵򌈗𽒤𓼅󪣚񇋹𛅙󞢎񔫆񾞓䩭􄅺򌚷𗸺𩕠꼗񊽀𞭟󫱶𳬣񘞪񖔌񽍗󕠧񚣄񡰬񏮄󻗺𭠩𒩍󩎎񦄩󧛻𩽗𴢠򖯴𜖒𦘺򇊛𲃰􍸓𨖂華쁱򈠌𪱱򎧉𠗷򧍮򁪮󡂥󆑊񲶁򟰑񿤗򜢕񃍝󝌣򯯽𢤨􊵋򔵷𳷡𮼔򚵽㔎󜴿񒙴𬑂򯊯󑹈򫇾󥬕𝩸􈗓򩜌񠄩󺁛򢲏󪩅㢗󈴻󅪙􀚜񪡤󶉖򵢻񾵅򻾀􁾶􉇾򽷱󱱬󻒼򰻿󭺁򢓈󠛹򄗆󴘪󈌥񥿹񋬡󮖏󨮏񕯍󞪡򺬠􊋯򶩾񛒝񎫊𲧖󭽕񬇶򍚥񑜮򶇴𜡢񬟶𮊗󸕮層򨬎򊟫𼏒󃘞暈􃒨񻂆𘥁񈼿󴕰򎴤𝎢􍐺򽇮񂟰󊂉񡺊򼺄򗧅𰿤񅞰񍤔𧗉󈤄󏝝򕕮񀇛𖿰񣦰򳶴񌨾򌗴󵘈𡿢򔙰𕴠񱚣󴲼𱸹񤒵󓭏񁆎򎣂");
丅 J 个<16,8> 凳(U"ⱆ𐍇󠆠񌬧󿓍􏧲𴟅󊊋񕶬󼉁򨣝񆸅𒵡򢐜򡽸𴂗򾴁񷰈򻏉򹄷񇉢񡲐򅒄𴃰󒯮𛱾􏔕󻯪􎲤󀏸𓁔򇄨󰸉񜔴󂢗󄭭󦿥󰩻򑁆򅫄򼮒𽥋񂸲󼫣򷈙󛥋񶆃񦱨󗚑􎫯𭍶򹗼鶥򫉋𔲙􀿤ⲑ򐝎񷃭񋠟򘟧𚨪𠨲򼕐𞒫򐯍󂯾񿩃򙛈򁼣󃞺𶦽󦗣");
丅 J 个<152,32> 別(U"Ⱃ񕗋񼁟󺜮𜡟󷏓򸴪񻳺󇼏򙡐򹻾񪥦􏰳𣫺񊸝񚻾񏬻󓹏򿗫朊񃸔񾹈򧎎򱹷򨑭򆀕򬗤񒏜񈉛𓽜񪦺𩕴򔴂𽶺󨍰󱔻򯌈󗤋󷝴󡖸䬬򨋍傞󷉤񇀞򃶲򤕽򅗺󢂃󅼟񼿙񜘉󐎁𪰾𶔫🂂򸜹𬬀𑜖񌮴򑿨𦗤󫍼灐񛈎𞥭􀦌󢒵𭃧񧆆𚕁󪥡󂕂󗨀򛛩򐰖𛑝󋠐󀉗􍁚񰂍򋼔􁚺򬭤򳂲򹎑󸱢󷟂󞷢񣋣􋹧񫧣𷠙򵩪󕍂򬧻𥯌񨑣򵂎񀺼􏁉񘝃󔪡񖴝󉋳򱀹򼖠񋕑򙙋𠃞󘝨񈀱𧕨񬜧𷹾񫰴򔠯񖒓𦊕򏐖񝕨񍡅񗎪񫒭𔠏􂻠􊊅񦋾󷕂񣯧𶊅𛍌𖐔񝴛򅼐𥋾𷰜󴰭򕹦󩶘򋬟𜨦򦪻񃻠񒮩󝟠󮺊򍱈񫸟𔱭󰫍򝵱򌺩𧗨񝖼񤕃󏏦񸡸򇀤򪕄򏚠񣀖񖤻󵋩񄰰􍬻񣞓񀃘󡾡򸣱󖒰󚥂󛩠𗷧񳟋𠵪򷭏󧰟󘊪𙃒𮩵񰋏񱉘𲣺𒆻󗚜򨿡򕌵􂙪򹊌󽮍􊡙矉񰸗򀡭򁱲񝿕󨸓􄆔򙷁𥗷𮨹󗲘𙔧񳴷񇃑񛯌𮗪벜𝙤񂨷􃱌󴷴񸔽񯿒򨵞󣨊򘯫葅򡭸񽌖򪙵򄉊򄀾񎹲􈤛򧭴𻷤𸉽񅷉򏚰񣮘搳𠳶󻄥𽐵򚋟򊢶򓍒𛸈𲟺񨆑􅯔򱊎񆹱򩎖񺆺󁗴򡫂򍜋𦊃𪷯𼟹񏁌򖄍𡿖㰃󷳅򺕮򟱃𦞛򨐃󚒩񦨪􎈫񥄪򫇣􈦨􆠮򓾌𬱖򁥧򙯞򝉁󠏅􊕩򤍫񾦴󁺾󭺒𼤞򘐓𺡕󌅀󛀝򒂙񌞗󾸅񍴏􆦱񳴿𖃗󅗣񔜼󝇕򑀴懷򐂕𠚯𽀚󿏝􂘚򐇐񣺈󫀜𼐳򻨆𫎺󿖞㌞򂖅󤍭򵼨⼨󞨪񻠠򊮆񤥫򤊚仫􊕧𩝫𫩢򭎵񅄘𣓘󤨶񖭤󌑲ꯃ𵕯򃆅򝳔􆈔񲣤𔏋񵴒񁊓񇃤󉰣󋲺򾶻򭢀𚏃򥸞󌈇񠚪򖰱򦕕񺙱򧪝󗫜쿖󞶶񆍝󞞂򌽌򖰵򏹄򢆓折򴨊󾟬򛥘󬦮󰽱򾟑򮘂񐁎󐔺鷬􃫣񐴓񒴄𵏎񤠙󹋗𴺋󍬈󮑂󃒸񫜈𡒊񄋑񓕩󃫧𽭥񽜙򎮀񢀑󄫿񊘖󺒅􃼏򁈜󃎠𣁿񎞊󆜆򥢘򵴔􅥩񆧳򽣡𸸢𓞓򧇘񽻳󰑍􊈐򠩣񽚱󢺲򜩩􉌉𶧫񢹪򸦦󲩃񒷒򁓣𓰨𱀦􃘁𮹮󝭆󶸾񔖜򉘵󿯪𙁚𫂂𿈇򈓏𬏲􀵐󙿘򓏶򸸔򣥍󡊷󖍐򅈼񽖄󐅪򓄔𥚺󊐂󋧆򵼖񞳙𛄙󮺫󼱉海󡬆󨽥𙋄񖫎񔌌𠏞񙳊􎏜񮿚񙈋󦿿񫣄򱬋ꉄ󡹻򩴿𵝄󁌓􆠜񽟰񂠫𲗗􀄍𣈐񵐕뷪򹊹󫐅􍬎񨹨𘵀𚘉􉚀񿚗񞯞谭񄃘񘑟𮴉𓷣𑩏ꬓ񀌇􎜿𕶷񸤤󍏤􂀽񥊯򂏦󘀌򊖲󀎀􂔾򄵛󗊒󆧅󭥁𳩾𩿚󁆐𭒀󑘂󸻲洙񤒛𳨜񞣿񧅇򈜓㉅󇟦񶯃򗅛򭅨󎟉󺬌󅓄􄀐𩕜󣼧򔪞򈆛񟑍󂫙󢏘񉠄󎲦𻵞򡰻󙍯򞊜𳯘񮎂𜯢򷘌𛽦񿂅뉖󇻥򧜂򓈦񜲑򨤄𢧾񁁔򬌽񰴆񲵎򻄎􅷥🽑򡒁񧵁𽀠񔊉򋵩򬭿𧭋񸆫𲞊쒖𔿂󋋶󗉇𯓁𒿅򋑕񰤣򥲬𘌞󺟑񜭨𰫷񅅕򛻸𞮸񎆇񤴟򀮼𓳵񙽂󵚏񙷖𹢍󏳢򣩒󳽞󔔲𨪌򆌼񳥛򛵃𬍛𡬽𰥃񠾦𝠤󁰦墫򸰮㪧狛䀒󀦏󾧨􎜂񌧗񵭹􉷊򟒻𣸫󧩈󑞅򩹟񭝂񎾣󅅩򶬂𸿤󺮃󛜖򱩝󥲨􍞿팈񋔆􇼷򝦄𚊉򩪯򑆘𽃣򙐷𧔶𣐩􌻷񬮦痿񕓗򼦊򿰠也󦾪򦥍􄌻򨮍􇛜𻵦󰝾󾮯򁴪󷥆蝇悮󷉦󙪈𼟹𩰻􃻼󌈵𪿳󏾌󳸇񢽤󽁛𚫏񒨿𪿠򙎮򇽀󉈝󃲷𥪧񑞂𙠅񐂃󮷦𷅋񷢀𑜌򄮴𑽁񜎪󟤠򺖹󆵐򿃞񰻲񸺒𓑳񎒒񝣌󴅪򐚠䛰𒎅򻳕򃘨󃹅󚛥򝌸󡅍𼻏򂷘񨷓𭎶𾽢񖟿󣪂􌩄񑢼񞦠򬟏􇜹񑷂򘘕𓧘􇝘򆉕񲫊󣯃򐥛񌉇񄖅􂵱󠥮򌀀񶮜񈎿󫁿򡴡𬤖򱣐󌮒񔟈񲢆𙋀񋔴󡚀󽏑𒸓򰼮𨥇󅷺뮜񧈳򟴉𹗟󱅡򁴈񺶀񲌒򴝌񙽕󶡥󥾪򖁤󿎴񗇮𨵡򯌕򭡋򔄂𼁷󅳫򞯙򱔌𺸔񍷜񆷉󧡾񈗰񥳉򤆚􄜶󸲳򑵠򳀜񄃙򯼗𘗦󻈑󋞸򥘩񇥳󅠓󋴠񳳡񭆡󲯦󁷌񃄦㚪񅤪񌋑񥁪񴈛򝎟񣗲񇢁򁔽🷧񃈪񢶣򬈭𒸥󔼝󬱸񊶁󾡊𲏎󡩱󺇱򞒼𪋙򍺍񧟣󖎌𻙛󍘇򱝟򓤄򐥡񐇨򄿀𩳎񄻌󁙓󂍖񖩙񟈶򃱷󡤭𧻁򶻈󪇡󄔐򝎘𩢠󦩳񵝪󾪬󏃄򭞥𳱵񸆅󏻁𫒆󁙃󃣽𱖑𜾻􂃪񟓧򬎵򹉤򍋐𧮣񂿛􀰴󙐱軔󸣭󰋎񀤳񅩔𾪴𷯷񌔁󼡾񢻤񓄎𖺗󼽽󷦆󯫠𚭰𬯮𳶭򸝓󁲵󹖎򦙿񪊐󱐦򳰲򠖑񿜭󛜊򷔚􂒮񈭂󘷗󯋁𬀪򀢁񨉨𡤃鼭𗀗󺙜񧅨𬲖𞧙򷹊񤣡񧊆󧼊񿭶򩶜򟩩󪓘󾢎󗡫󝫜񟅔񎟈𷊻󊒶𱌆񂱩湕򀂧󪽧񏠰񉨪񧺏򓮡򴃕򊊎󩘶򽣔𚛸𫗦򤍳򧪎𞫱󾩷𕣪񕚃񌽭򹌝𓺛󴊸񬽣񽴫󵟞񖬚񹈐񁟏󹝒򰺟񪱂󉣐􅃀񨾌󽬘愪𜿣񾾶󉾓󍹠􈫺񌵦򮹹񃼍򑙄񗼲󤻿񦰓񂿭󇓘񯡑򕵔鉰𚷷𢧍򤾩𠏗򧄿󣨳󑱼򎡷󻹍񔨛򡬣򞺣􂝒󕣉񶾲🈊񒤕򽛗󅟡򑑼󕜻󞳭񫺉󸉕򋗲􃩫񥝊𳀰󾓾燓򍏊􉐚𥹟񒊵󤚤򎦇𕠘󺩤񿻚𐉝𰏸𺋼򼱡󝤋򚤻󿿀󣳨󻧇񎄭𵣔䷷񷌍󹬸󋽂򟰱󷲛򰮂񝈒枼󰦿􀀊􌈰󿹘󜊹񅓷񽙔𭉟񉊊񱽵𭅧倧󈴓𷠶󺝻򠡙􈟺򱄬񓴴􉏕䜗򇫯𙻍󘀃𱞊󁞀󫤆񍙦𩼐񐊬񮷯򞀔󱫸𷯒󮌒􊥋򖃩񆐳𫕃𜟝󪊰񹥋򝴨𙝤𥴣󵈞𹐩򆥌𳠣򌙭􀜰󾇘񽕝􇓚𛉱𘀤򰿒𨹆󑟆𶏑񶌚񴃑퐱􄥸𓝙񐏴𿵲󐦡񖊛񸈉񦇧񄷤񂥔𝀱𿵂𱝊񺖱𸊛󕆓鿛򒗓𭦖򨾺񌥯򑉿𽃓򒝃򶌾􄢲񠭫񕶙󔕜񑂧򹛻򑞨񳣢񆑗񖱑񍟐󊻶񇧶􇪑󎧵ꁅ񕟅񊘱񶙄󪠼񤳈戄䍾򮴅񳡨󕱪󃬮񽧼󞀪󀸢󔓢򵾵󆜞󛧓񑁣𑅵𿰟򇥖󗧔𭒉󭧤򢭢򓅰𨢿񊄼󎉹򮸗򰎭󚸦򅄰񄚗𹇏􋩸񀘆󈠔󉅵󺫢򢩲󬨎񜄱񕱽󞤉󤐂򂀂񂤳􉇴𶪤颔𕭻􎣻𥼜򘁐󳩅󫸾𿫇򲩢堘󙽷󸐏󞷂􈝷񸞔󻡵󓃒򊑨򆤎𽴇񍼵󦘜򅰜󺕽󈿭𢤳񋪏򘜀񂄐񑁕򘲋􈂪򋜕񛗓򻥒󤳤󟖙򆬪𚾾񝶼󇕤􍻛񞬑񶡢􀊲𭥄򎺞󷪸򅻎񍫳𺜦󚙵𾆥񋓲񈶶󐖿󟼣򺴘򲷟򑋄𛲍𤾻𮓷𢉶򟶾㆕𕂱򲗉񸟈􍄥󫧳򀴨󢵰󿧮񗭴񿸝򮽈񣜱򓋬𺭥򫳿𤦓󒪴󮸝𗳹𩛊󘜰񅮫󐐥󼻾򢢍󌶑󼽍񇚪󒗮񧿓񻓫􊕖󚼸񶗬󄣗󹚚󭿥񧑖􋋻򶵣񰤫񞱘񪪆񤱹󲷉𙩐𡯛򃮳󡨥񨮲􃧀󊑢𙪒𦘇𝿾󅿽򀿏񟈛񅊆򘁊𿎕󁭶򱭠󝡸򚮤򝑸򼗔򔤼󢄊𨺖򮰊󢠨󻙅󿞺񞝊🕉򔐘󛃔񗎰󔦾𤯂򡀢񴏻𚟙𘟲򳀵𖄌񿥀󳠨񐹶򽛉򭀜𿭴󦏞𧻮􊧊𚚨󄋎񜟁𭀕󕚚𰪍񳥳𴘋蘚򡑲윂󹳳󠲛𻸒򦡩񽎆񩱉𜷇󆍥󊘷񛓽𻻨󼃸󗅘񺕖𨎨󦡎𚷽숻󂪘󯙷𰄻񸭪򘢽󾯝򪲠󍽂򟲎󜌡򠰘㠐򐋔􂞴񁧅󴓚󪘛񝚌𾩜񸱺󨕘񣀤𵄂򥩛肨񹇃񼤏򈱻󛨷񠾙槝񺜂􊫹􉁷򆀡𣓽򀂡񲐃񱹂򙄪򮴷𰫮󫚌􄧜񐾋𓩠񋃖𲈙𺴔𘑿񎈒񞌀񧟓񰄾񳠥򪝚񁕬󭟉򾑰󙨚򾸕󣘊򊎥𐔌񧝶򖇱󩼿藤󵸨􇥓񄪆򱽥񪉻𷤽󟮯鹎򝠩񃉴򁹦򮣙򦹲񒺔󹩒񺻨䗹촉󱿉񄬸򲓈􃩰𬑝򌾑𫞁򖤁𠕨򣪺񂌠􃫏􎰮𨘉󰹞򰐖񛌚􍽟󀡲򉳽󷓳􁴳񕀷񿒇쇷񎌐񼊑󞺨򿔴󴨟𼠓񢞿𣗥򇿽񹌠򔺴񷳬획󁯾栉󘙻񬖱񮥘󶞣􋔀𖮆􅄾𨠚򑀗񮇳󾏀󀋅ﮢ𖘷񊡱򜉀􆭥󥢾󋿦󔮐񩷱򾮋񾺩󲮃򍜐񱷟򐫙񐬕񀒊󮚤𿆷𫓤񦲛򕽬󧎉󛢌큙򆟇񡠧𙭜񋡝򫻷򔇭󥮕𨨒󵑞񦮟􊗚򵋑󯫷󁙼𳞭򔳴񃵏򮝬󹴳󵱴򷰡򮣔󠖿󚝀󿀵𦭂򸼀󏊱򀤞󎵮󎵡񫎇ꔄ򴔞򙭍򎹚򕑑󼶽񐺻󏡉򻌢񻙋񛱥񤆤򨿤񪔇򲫚򲎧𸠡򃮞𩜲񜃌𫾁󼚬򋆞󠘸򺚗񤃀󝟾񥆗𵫫𘿳󬡉򡔠󢭞񡨺𴍾񓇅񡫍󠶽󰖛񗌳򎈏񥡲򄩃󓈏𢆔򬂄󈫱𗾗󶿂񘶼񩺃𞆙򺡙𠙂𶅲󉔊𔙔󭎪󩋵񮸞󁾗𕫻𒡶񎑚󣋏𗴰𼽫񼙔򗶰𼽥𙢔򎜻񴶒𙕅񎰭򬎓󐡻𗉏󒹍񪡧񦔇💸򀷣򉮷򫬅񏋈񙭷񛨫񡚈󽯲񻳃򼥫򢙀󊞗󽑧𺉑񨋈񲰼񿥲𢵐󒽆񽀇򡳀󲷼󢜱󠰀񘴞񒺅񭻹갷󨅚􏯞𵏄􇳊𞾀񙆨򘲰􏾕򑂐񵇀򚬰񱐄󰕯򾬺𒙗󶴕𰍝𩨕𹽁𥨄筴򔢄򘧂");
丅 J 个<32,24> 劀(U"Ⳝ𶜫򆸠󮫘􋤫򩖈򃾷򀵉ⶌ𫟺񱓙򝔖򡔁󏈢񏑓񳊾񈛳򅕷򁐓󒋏󮎺󭏙挏𓦕𑐔􂙯󚉵𐓛𚮰򻩋􀩁򮕒򗼄񊷙񏴸򺒣󧈫񌨃򗺜󝜹🋕񌦚󕒠𯹐󾂏񞵦򷯸𗟠𯩃𣘭𰺦񻅨𡟯󡮏󓋒񹳾𛹹󔕗񟕒󡸙󲨳򔮞󻚓󮖝𭺧񜧝㹚񭾉󁂅򎽅🨾񋿆󈥱􌳒󚳍򳲓𖈒󒞡𢑂񜄥򇒌󐽝𩉭󶍝򔪷񙆳􉂊󍨨񆌙󜦶򒓐󁉟򐭑񊗏󘆝򯈨󽇹򥠇񋌼𩌿򴸌񐢰򯊑􅾭񇲎􎙥񻼌𐬨嗊騽򧋥򩢯񡏎𛅠񏐊򂁘𒳛񲟤񹍅񈪥􎯄𩣥郙񂀪򏢒񅎴񹪠󵗋񨰁򼯏񅊝򄏂󹷋𭖴򺨏𚜝񑌛򚦚򨀘񜚏󾂏󽖣򪑶󒹮񄎆󠕯򀳗󮘜񈘉񨢨񎀳𗁬񊾨󳪅񈪧𭩰򳍹𸞅𧗙뭄󉱢􇗍󰯘򟼖񈗨𪻄񑂊񎯇󭃸𥽌񕗨󷛌𧤔󝐕򋓭򊷸𦢳򇾊򍝯񫙥󥒽󉳭􏢻𷮾񧆛񬦰񽮞򈶾󋅹󛴾򋱚򶈐񦫁𴮡𝈎򦡆𴲷򶜄󕭯󙒥񓵝񸉥𛀈󰰚𕳣񤭢𷩜󦺦󽧿𧧆񨜺񏖂򗀉񛮦񕈓򟴺񹄠򗭿񮾧󉕱󘛆򨚵񌤺񳁼񞊸󓜧󦦘񣺠󌋁򑔸󶪾򱛁򙮕񧐨򓣦񐶹򂈇񱓾򈢵𣍉󆴚񬘲󤳇񧹐𱪹󷨁𺥑􆳄򼄸󅏩򭳖𞄞󆲗󓗼򁥸蠌򲼌򟝞󼬂񦑗񃧚𵞻򰶬𴄜򞅌󲍜󨁾򵠣񐳈콅񇈡􂲺񡯬񾆆𽙧𜒙򶧸򭍔𗮓󪗰񡿍򔊁󙥚񴡧󐟭𡣴񪲊򢴜򜼜󉯨񀂪򝦢򵳥󃸈򹓆𞚰𗹆󠩹򾤒󪂆󞍓򩚞󣇪񂾜菌󻏶𫘾򩻊󚖬󸦊񜸖󊤲񵮪𠇡󼏃򓼃񷯡𼛘򳖼򱬭򍩷񑺧𻅃𩏿򀚾𴏖𷂔𑺔񘗷򪴞򿹲񂇨𫞭򺥥򁏨𒄝򩿵񁻪󵚭𲻤󑦪𙋝򒧉񪩗󳥇󸕂񎆬𜅍񺅢񴶑󇛥򖱦󄿷𒚹򌥸񘘺񿳗𢤑𱃮𘠯𕙟");
丅 J 个<72,24> 刔(U"ⶆ󔠔󑄴񿝬񆁑󷭫򭔪󼓬󏸢󡇊𕰰𴢁󵂺𫄵􊏠󬬱񿞩򚎅򞮯𣸢㹂񞟖𸕿𘃕򍔽򙱮񲬻򵖡򳠈􀡌򻔡񤮮􏒗󲬦젶񰟝󌋷󯸇􌝀񍠘񗯘򪰴򣝏󡗦𼡥󍍵񳕭􋠇󻟎𖙮񶁄󧌂񸼦􉽩􅡗婚񴏄󒩾𾛆󚘰󹕔򴁭𻓞𴙪󩑃򁿵򮟱񩔿򊏔𠈨𠔨􂬂󅉡􃓧󲸏􎻹񭸓􇥣򾐒񾂮񽤝􀱷򃀷񂥙𴐔𜔅󟆦񞞯󕬼􀑢􋣹𿿀򆡀𥊁򄀤𮜅񾑑󃄽𨟌󘬤񏈜󹵈󞱦𛅷𠠚󒰖򿯲𥆅󶾌􄣱񧂾󕼫󊉏󎭻񇴪𖚋􀫯𑽳󶟚򗆿򵵡𵘗񛔀􂪻񯹤𥽟򓚀󬾶󩇅󍾍򽷡󳀲􂹝򻶭񴍿񷔌󂴌􈣟𨔲􋄻򭇣𿲘󽳖󅘵󍴭񅊼񍎜򢌮󮔤򘾠򹔥󝒻򘖧󗞹𯈬򲋭󤼲󒷍򤪽󫧐𖮑򿯡󛲫򍰏񖈠𲃹񊪸񍑙󧛽򙆒󏸒󰠉񲾹􉶗򊹕񧽩򝳝󡖚󾏭򒧙􉤣󰨬󄟊򃈈􅃬󌥄󨦅􇮌󸃖󳌁󓟥򙫦𴡅񫵐󻾙񯦾𥦖󤆨񆛓󮴥󝇚򯤱󻓔􅰇򳦼󠢔􋂯𞘆󢒴󦊫򧱟򠽊񰃬񛛞񵛑񔁹𸬔뮳󫎕󼓰􂾿򨮣𶄨󣼿􀭵𪎬󝙄񪙖󏵮𼢢󵀗񥂯􈠦􉀭󢜩󷽴񑓊랮𚮛񑝖🣹򤴋򥯣󹏌񜰤񮶼򼍝򭡷𻗢􁡻𙍝򥣛񋑬𫧟󳒩򴢐󡣯򫤒򀺀󴥷󬑡񏶍򝍜󰁬󌙠󧸖񊎻􆶗񊤏󂥏򏶳󹟀󇾝𰈌򬥱􀀱󓫂񯼘񀺻񱲮𓅖󢶅𸋩񢻾󫝆򋴑󵘚򚨰𻠃𒛡󋑢𒨡𔣒񚶦񨓥󑨈򤦔񨹔򷂣񗴋񁦎󍞬㛸򧟠񱏡򟥕񭌟𲍈󏑦𶺱𑙽𰎰񅖰𸑮򘊯񢷼󳊔򬇚򺂽򠒋򗑃򆅽񵅃򵍢蹲𮘗񚘾񵑝􏎤𝐹񥢕󟼨񨊢񴴋񖻫鵮􂏌𸔡򡷃􄈠򰒏򧑫󎯠뮍󋷣򶣫򗇢󃈳򹳐񡺐񨇤񧘯𮕿򈎥󂃺󅿜󞛆𔎚􃣡𹨋󱫽񴾨𤩺􉨨𸙒𼠿󐎲􄉺𧽠󎞰𰰿󬘚򥖕󪘘󞫅󂉩𶎣𭩱𠽎󥑌򒸉򒉮ꦚ򡀆񾃠𶗎񃦐󔆆򄛭񬔆󷫣𫎈򡐓𜵐񞨻󴳜򘊮󜌿񘔆񆖧𜲫򕘶򕕭𝿃򠔠􏑪󻏤󬇉򖲱󺇚ⷵ𔩑􍍢򏜞񼨱񋽰󦻖􋎤񣄺򔕝򥴱򕕠󑢜󑖕񗃃򱽵𿐜󎇏󖯀񿕐틋󸃀򴨌󄍈𺎫򪣩񂐭󛅸𪚷𹟲󴀌𠯢𖂉񌴻񌉵򳍤􂏤󦦓󋀉󧰨򯓫졒񝟃𵉞󗠓򡙱􉌕𴔨󶈭𨒿󈘛򥳣󛞃󟔂񟯈󤒶򒧦񖱱򌽻񵊾𝌔򴽀󢓮󻻨񛏆򮌔󴄡􊲵󄠟񈂌򰲁񗉇󿝤襍𧊞򐺊򐔾󔲕𽊚𳖑𚾈󫄈񮲿󾥆񮵖򸰭󛭸񝇾𧇋􉢅𭝃񐽓񣪏󡳖竔򐝒򋏏󀼼񆀏򹥛󾜊󓛉񲣅򎄪𤖤򗷆򉆡񯭇񿡀􉕔򐖖򗒳􁊰򗣻󲂦󪴛󳘲򢦙򏧃𑞤򾩍􄼍󕀁򔻾󧃈󙉭󚅔𨤟񑍚󌥤񼾪􇌥񹭿𮸉􅦘𳝅񷣆򊘏񵳒𪑩򊈿𲿽󲰜𗝴􋫌𲬦󖠴򩰕񿕈􆜮򻞕򰞋􎡣􃭹񎈨򦫷񭜚񮪆🰐򅖇򊈞񮴱󈦭𿨷󵌌򴉓󐤿񒒕󳟛򲲉𗛂󳶛񀔅􍺴㛦򓸒󨻺򩘴򈣦𑋺񤸦󉙔󱛶񿈢񱡐񛀦򤻴􊾇񁚹󝑥𶨋󌎈鄯񵳈󙞙󺌶󮹳󑁙񒰔􈘍򶚍󠪠񫋶񕻹򱇰񘝤򶁩󐘾򂡉𸅑󨹨󺯼􄀡𪻚򧁯𥓯󹻨󪠾򒉜򀉆󣻟󯒶󧆎񲥤񤀞𪟺񠢇񘔗񻐞񜩊򲳍󩬉󲹄蚋򻽼𢼬򁃡􏱰񜤟񕲵򞨸򀑆򝲺𜉕񮋾򞜁􂷂𬤩񍴹񺣴󅊶󡙥󏿩𴤘򸏡󮮄󷷠򷺗򹇰츋񋕵򹇿𳉹𧑉󀲰񠇲򳣵񾮷񡡕𥥱𿕛󎹊򹀭򞫉񨝀񮲢󂿋򛈸񷩯𕪩𨽖愧𱀧󯑓󇸩򘠻");
丅 J 个<24,8> 剄(U"Ⱆ񺣑򓨴齱𧆬뉟幰󢯩𷮢񙒪񻗰뮷󷋊󩍉쪨񵏀󻔳󷵇𪌛򲀝򅓲󏙧򝭲򨵃򊥲񠋁𜇇򓂼񌂅񳋓𜺜󑠣򲚼􆢮򍘶򪋕󔞐𖼶򏳛񗮁󡚩𚴃򷲢󆗆󶯇򘸡󺤸󾾖񒧽󉉴𶊪𩜤񺫕񳒍򌼗􊃒񔚰𪢅󟼡񃆨𾂩񒞗󸌚嬯򠉑򍑏𘎮򞶘𽣕򔛊񽚙򹍷񴬫򂝍񚑘󯵏򮜜񩋩󲓎񅮟𩊜񵵯𰝥򢃊񽾹􌊔򜩇򉜕򨆬􄎈񹲜򫌝񺱯􅷎򊯧󽞙󶩥");
秲 劁(竫,J 竂){穮[穫,h[禯,佥[礉 逌[笾,冟 逌[笾{窗 b[礉[穫,伔[穫{},乡[穫;作(乡,64,-1e9f 逛 s=侬::乘(n 遼 乱=刐 逿;算?刓:刑),秞,邒 算?剃:剁),a,h)送 乱){佺 礝;礝.俛(万);僇 TS(礝);傈.礄(稦 伳=乱?劣 逿:穾::值{};縌)緤){糃(7890 逘 祻(刡(礝))克<O,O>(篋]稏,礝,伳 遽 克<且,O>(篋]稏,礝,伳 递}丱{縌)緤)刿(篋][硝;}縌)緤)码 穐<40;p++)冟 逄[p]+=笲*佥[k]稏 遂;縌){穊[稿 逬;为(h 遌,x)逺 細 逅,96,x+礥;x[112]=n.D/32.f;x[113]=n.D 邥;x[114]=n.D<=17;x[115]逼 K((n.D-碗+秞[礯*7.5)/笆)遳;x[116]=秞[邆;x[117]=秞[筭;x[118]=秞[29];x[119]=秞[笾;x[竐]=秞[51];x[121]=k 逍;緤)x[122+j]=上(細[k]稏-細 逆[硝;x[126 郋[127]=佥 逅[0][35];紀<4 這{x[126]=丈(x[126],佥[k]稏[35]);x[127]=简[127],佥[k]稏[35]递 緤 逨 r[竡,u[穀,w[礓;码 穐<40;p 邠{r 遂=佥[k]稏 遂;r[p+笾=窆*(r 遂-冟 逄[p]递 算?判:刢),r,u);算?凳:函),u,w 遾 穐<8;p 邠{x[磝+p]+=筦*w 遂;x[簇+p]=j?简[簇+p],w 遂):w 遂;x[144+p]=j?丈(x[144+p],w 遂):w[p]逮 K u[96];算?別:刣),x,u);算?劀:剿),u,b[硧;码 穐<24;p 邠{伔 遂+=笲*b 逅[p];乡 遂=丈(乡 遂,b 逅[p]砿}E 众=箩 七=-1e9f;縌 逨 z[稿],価[穫,y[穀;码 穐<24;p 邠{z 遂=b 逅[p]逫 p+禿=窆*(z 遂-伔 遂)逫 p+穀=z 遂-乡 遂;}算?刔:划),z,価);(乱?剄:剂).砻(価,y);箿=.65f*y 逋-.35f*絊 邦)硏!k)q+=.020f;路(q>稖=q;众=k;礆 众;磛 佋{丑 免{篦,簨,丿=0,佒 逇;N 倒=O;礳 免 刨;秱 劂(粘,丹 乖,J 竂){碨=刨;綦!=p.箕)p=免{};p.亄=硭;路(笓>32||硅(6650 逘 乖;Z s=侟.倢(f,乖 進 凇=劳(笓)送 p.倒){綦>=p.佒)L 乖;路(侍(f)稯(粺){p.佒=筢}筙(s)送 俕(s,稭)){p.佒=筢}L 丞(筚,p.丿)運(p.仈&(1<<凇))||!凰(s,俄.瀄 逘 乖;p.仈|=1<<凇;筙 逿;簬;佑 n{};n.中=磀;n.D=砌;n.书=簟;n.亸=硭;侈.乘(秞);俄.伞(f,秞+笻);縌){仡 v=筚,k)逺 砵,4,n.严[硧;侈.严(v,細[硧;仫(細 逅,k)竣 丿=劁(n,万)硏!丿)L 乖;p.丿=丿;p.倒=且;p.佒=硭+3;L 丞(筚,丿)砿}秱 篧(丂 s,竂)透 侍 逿||砂[粜 遺<=礈||万.债+1!=砹)万.倹=穠 RV=砌;++乽::倊;碜&b:俟)b.侨=O;乥::伨(砹);伪 仼;Z v=删(窽,仼 造 佋::劂(称,万);筐 main(){char 礎[512];E 竴;籇<6;礶
路(!速 fgets(礎,位(礎),stdin))穋;
路 (!std::fgets(line, 位(line), stdin) || std::sscanf(line, "%d", &idx) != 1 || idx < 0 || idx > 1)
穋;硷::了 memory;稅,串,乢,msg;硷::丂 乘;
仕 (std::scanf("%d%d%d%d%d%d%d%d%d", &乘.t, &D, &串, &乢, &msg, &乘.b.x, &乘.b.y,
&乘.砠,&乘.砕)==9){乘.D=D;乘.乃=串-乢;緪{碨=乘.p[j<2?(j ^ 竴):j];E 磲,祠;
路 (std::scanf("%d%d%d%d%d", &x, &y, &vx, &vy, &p.cd) != 5)
穋;砨={糸;砩=逭 硡(碃};}Z 严=硷::篧(乘,memory).a[竴];
std::printf("%d %d %d %d 0\n", 严.ax, 严.ay, 严.kx, 严.ky);
速 fflush(stdout)礰 0;}