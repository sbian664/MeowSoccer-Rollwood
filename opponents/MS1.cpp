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
namespace attack {
#define DR(n, l, text, k, v)                                                                                 \
alignas(32) float n[l];                                                                                  \
const int init_##n = expandRice(text, n, k, v);
#define DB(n, l, text, v)                                                                                    \
alignas(32) float n[l];                                                                                  \
const int init_##n = decodeByte(text, n, v);
inline unsigned weightWord(char32_t c) {
if (c >= 65536)
return unsigned(c) - 65536u;
unsigned id = unsigned(c) - 0x5200u;
return ((id / 2) << 16) | 65534u | (id & 1u);
}
template <std::size_t N> int expandRice(const char32_t *encoded, float (&out)[N], int k, float scale) {
std::uint32_t word = 0;
unsigned remaining = 0;
auto get = [&]() {
if (!remaining) {
word = weightWord(*encoded++);
remaining = 20;
}
return (word >> --remaining) & 1u;
};
for (auto &v : out) {
unsigned hi = 0;
while (get())
++hi;
unsigned u = hi;
for (int i = 0; i < k; ++i)
u = (u << 1) | get();
v = (u & 1u ? -(int(u) >> 1) - 1 : int(u) >> 1) * scale;
}
return int(N);
}
template <std::size_t N> int decodeByte(const char32_t *in, float (&out)[N], float scale) {
unsigned bits = 0, word = 0, at = 0;
while (at < N) {
word = (word << 20) | weightWord(*in++);
bits += 20;
while (bits >= 8 && at < N) {
bits -= 8;
int b = (word >> bits) & 255u;
out[at++] = (b < 128 ? b : b - 256) * scale;
}
}
return int(at);
}
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
static inline bool simdReady() {
static const bool ok = (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma"));
return ok;
}
template <int I, int O, bool RELU>
__attribute__((target("avx2,fma"))) inline void gemvAvx2(const float *__restrict x, const float *__restrict w,
float *__restrict y) {
if constexpr(O%8==0&&O<=96){
    __m256 sum[O/8];
    for(int j=0;j<O/8;j++)sum[j]=_mm256_loadu_ps(y+8*j);
    for(int i=0;i<I;i++){
        float xi=x[i]; if(RELU&&xi<=0.f)continue;
        __m256 v=_mm256_set1_ps(xi);
        for(int j=0;j<O/8;j++)
            sum[j]=_mm256_fmadd_ps(v,_mm256_loadu_ps(w+O*i+8*j),sum[j]);
    }
    for(int j=0;j<O/8;j++)_mm256_storeu_ps(y+8*j,sum[j]);
    return;
}
constexpr int V = O & ~7;
for (int j = 0; j < I; ++j) {
float xj = RELU ? (x[j] > 0.f ? x[j] : 0.f) : x[j];
if (RELU && xj == 0.f)
continue;
__m256 vx = _mm256_set1_ps(xj);
const float *r = w + j * O;
int i = 0;
for (; i < V; i += 8)
_mm256_storeu_ps(y + i, _mm256_fmadd_ps(vx, _mm256_loadu_ps(r + i), _mm256_loadu_ps(y + i)));
for (; i < O; ++i)
y[i] += xj * r[i];
}
}
#endif
template <int I, int O, bool RELU>
inline void gemvAdd(const float *__restrict x, const float *__restrict w, float *__restrict y) {
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
if (O >= 8 && simdReady()) {
gemvAvx2<I, O, RELU>(x, w, y);
return;
}
#endif
for (int j = 0; j < I; ++j) {
float xj = RELU ? (x[j] > 0.f ? x[j] : 0.f) : x[j];
if (RELU && xj == 0.f)
continue;
const float *r = w + j * O;
for (int i = 0; i < O; ++i)
y[i] += xj * r[i];
}
}
constexpr int H = 48;
constexpr double pi = 3.141592653589793;
struct V {
double x = 0, y = 0;
};
inline V operator+(V a, V b) {
return {a.x + b.x, a.y + b.y};
}
inline V operator-(V a, V b) {
return {a.x - b.x, a.y - b.y};
}
inline V operator*(V a, double c) {
return {a.x * c, a.y * c};
}
inline double sq(V a) {
return a.x * a.x + a.y * a.y;
}
inline double norm(V a) {
return std::sqrt(sq(a));
}
inline double clip(double v, double lo, double hi) {
return std::clamp(v, lo, hi);
}
inline V unit(V a) {
double d = norm(a);
return d > 0.001 ? a * (1. / d) : V{};
}
inline V limited(V a, double cap) {
double d = sq(a);
return d > cap * cap ? a * (cap / std::sqrt(d)) : a;
}
struct Ball {
int x = 0, y = 0, vx = 0, vy = 0;
V pos() const { return {double(x), double(y)}; }
};
struct Player {
V p, v;
int cd = 0;
};
struct Frame {
std::array<float, 26> fingerprint{};
int exchanges = 0;
double adaptive = .26;
Ball b;
Player p[4];
V acc[2];
double press[2]{};
int t = 0, age = 0, left = 1200, scoreDiff = 0;
bool flip = false;
};
struct Move {
int ax = 0, ay = 0, kx = 0, ky = 0;
};
struct Team {
Move a[2];
};
struct ResponseMemory {
V forecast[2][4];
double loss[4]{}, mass = 0.;
bool pending = false;
};
struct Signatures {
std::array<float, 24> mean{};
double weight[2]{};
bool pending = false, contact = false;
V towardsBall[2], towardsFlight[2], towardsMate[2], towardsGoal[2];
V oldVelocity[2];
double depth[2]{}, spread[2]{};
int afterKick = 0;
};
struct Memory {
int proofUntil = -1, proofWho = -1;
bool proofFlip = false, provisional = false, attack = false;
V proofTake, proofRun;
Signatures signatures;
ResponseMemory opposition;
V lastVel[2], smooth[2];
double pressure[2]{};
int lastTick = -99, age = 0;
int receiver = -1, due = -1;
Ball expected;
bool valid = false, flip = false;
int exchanges = 0;
};
struct Kick {
int x = 0, y = 0;
};
inline Kick impulse(V direction, double speed = 800) {
V v = unit(direction) * speed;
int x = int(std::round(v.x)), y = int(std::round(v.y));
if (x * x + y * y > 640000) {
int d = int(std::sqrt(double(x * x + y * y)));
x = x * 800 / d;
y = y * 800 / d;
}
return {x, y};
}
struct Tables {
double drift[H + 1]{}, act[H + 1]{}, radius[H + 1]{};
V dir[128]{};
Tables() {
for (int t = 1; t <= H; ++t) {
drift[t] = 1 + 0.9 * drift[t - 1];
act[t] = 10 * (t - 0.9 * drift[t]);
radius[t] = act[t] * 39.45;
}
for (int i = 0; i < 128; ++i)
dir[i] = {std::cos(2 * pi * i / 128), std::sin(2 * pi * i / 128)};
}
};
const Tables tab;
namespace danger{struct Map;}
struct Path {
mutable danger::Map *preview=nullptr;
V center[4][H + 1];
int impact[2]{};
V offset[2], impulseAfter[2];
void contacts(const Frame &s) {
for (int j = 2; j < 4; ++j) {
int b = j - 2;
for (int h = 1; h <= 4 && !impact[b]; ++h) {
for (int i = 0; i < 4; i++) {
if ((h > 2 && i < 2) || i == j)
continue;
V d = center[j][h] - center[i][h];
double d2 = sq(d);
if (d2 >= 360000. || d2 < 1.)
continue;
V dv = (s.p[j].v - s.p[i].v) * (1. - .1 * tab.drift[h - 1]);
double dot = d.x * dv.x + d.y * dv.y;
if (dot >= 0.)
continue;
double l = norm(d);
impact[b] = h;
offset[b] = offset[b] + d * ((601. - l) * .5 / l);
impulseAfter[b] = impulseAfter[b] + d * (-.675 * dot / d2);
}
}
}
}
explicit Path(const Frame &s) {
for (int j = 0; j < 4; ++j)
for (int k = 0; k <= H; ++k)
center[j][k] = s.p[j].p + s.p[j].v * tab.drift[k];
contacts(s);
}
};
inline double enemyGap(const Frame &s, const Path &path, V q, int k, bool goal, int lag) {
double g = 1e8;
for (int j = 2; j < 4; ++j) {
const double r = (goal || s.p[j].cd > k) ? 450 : 500;
double m = norm(q - path.center[j][k]) - tab.radius[std::max(0, k - lag)] - r;
if (q.x > 11700.) {
V center = path.center[j][k];
double rad = tab.radius[std::max(0, k - lag)];
double dx = 11700. - center.x, dy = q.y - center.y, d = norm(q - center);
if (dx >= 0 && dx <= rad && d > 1 && center.x + (q.x - center.x) * rad / d > 11700.) {
double span = std::sqrt(std::max(0., rad * rad - dx * dx));
double lateral = std::max(0., std::abs(dy) - span);
m = std::max(m, std::hypot(q.x - 11700., lateral) - r);
}
m = std::max(m, q.x - 11700. - r);
}
g = std::min(m, g);
}
return g;
}
inline double extraGap(const Path &path, int j, V q, int k, double r) {
V c = path.center[j][k];
double a = 1e10;
if (c.x > 11700.)
a = norm(q - V{11700., c.y});
int h = path.impact[j - 2];
if (h && k >= h) {
V z = c + path.offset[j - 2] + path.impulseAfter[j - 2] * tab.drift[k - h];
z.x = std::min(11700., z.x);
a = std::min(a, norm(q - z));
}
return std::max(q.x - 11700., a - tab.radius[k]) - r;
}
inline void enemyGaps(const Frame &s, const Path &path, V q, int k, bool goal, double &full, double &lag,
bool check = false) {
for (int j = 2; j < 4; ++j) {
const double r = (goal || s.p[j].cd > k) ? 450 : 500;
V c = path.center[j][k], delta = q - c;
double d = norm(delta), m0 = d - tab.radius[k] - r, m2 = d - tab.radius[std::max(0, k - 2)] - r;
if (q.x > 11700.) {
double dx = 11700. - c.x;
auto bounded = [&](double rad, double m) {
if (dx >= 0 && dx <= rad && d > .1 && delta.x * rad > dx * d) {
double v = std::max(0., std::abs(delta.y) - std::sqrt(std::max(0., rad * rad - dx * dx)));
m = std::max(m, std::sqrt((q.x - 11700.) * (q.x - 11700.) + v * v) - r);
}
return std::max(m, q.x - 11700. - r);
};
m0 = bounded(tab.radius[k], m0);
m2 = bounded(tab.radius[std::max(0, k - 2)], m2);
}
if (check) {
double g = extraGap(path, j, q, k, r);
m0 = std::min(m0, g);
m2 = std::min(m2, g + tab.radius[k] - tab.radius[std::max(0, k - 2)]);
}
full = std::min(full, m0);
lag = std::min(lag, m2);
}
}
inline double kickDistance(const Player &p, const Ball &b) {
return sq(p.p - b.pos());
}
inline bool available(const Player &p, const Ball &b) {
return p.cd == 0 && kickDistance(p, b) <= 250000;
}
inline soccer::i64 exactRoot(soccer::i64 n) {
if (n <= 0)
return 0;
if (n > (1LL << 51))
return soccer::isqrt(n);
auto d = static_cast<soccer::i64>(std::sqrt(double(n)));
if (d * d > n)
--d;
else if ((d + 1) * (d + 1) <= n)
++d;
return d;
}
inline void exactClamp(soccer::i64 &x, soccer::i64 &y, soccer::i64 m) {
auto n = x * x + y * y;
if (n > m * m) {
auto d = exactRoot(n);
x = x * m / d;
y = y * m / d;
}
}
inline V roundedAccel(V a) {
soccer::i64 x = std::lround(a.x), y = std::lround(a.y);
exactClamp(x, y, 40);
return {double(x), double(y)};
}
inline void assign(Move &m, V a) {
m.ax = int(std::round(a.x));
m.ay = int(std::round(a.y));
}
inline unsigned finishBall(Ball &b) {
unsigned hit = 0;
if (b.x < 150 || b.x > 11850 || b.y < 150 || b.y > 7850 ||
std::min(b.x, 12000 - b.x) + std::min(b.y, 8000 - b.y) < 1212) {
struct Field {
soccer::Wall walls[8];
int count = soccer::make_walls(soccer::Config{}, walls);
};
static const Field field{};
soccer::i64 x = b.x, y = b.y, vx = b.vx, vy = b.vy;
hit = soccer::wall_collide(field.walls, field.count, 3000, 5000, true, 150, 4, 5, x, y, vx, vy);
b = {int(x), int(y), int(vx), int(vy)};
}
b.vx = b.vx * 97 / 100;
b.vy = b.vy * 97 / 100;
return hit;
}
inline int ballStep(Ball &b, unsigned *walls = nullptr) {
b.x += b.vx;
b.y += b.vy;
if (b.y >= 3000 && b.y <= 5000) {
if (b.x > 12000)
return 1;
if (b.x < 0)
return -1;
}
unsigned hit = finishBall(b);
if (walls)
*walls |= hit;
return 0;
}
inline Ball previewBall(const Frame &s, const Team &a, int &goal) {
static const soccer::Game blank(soccer::Config{}, 0, 0, false);
auto g = blank;
g.bx = s.b.x;
g.by = s.b.y;
g.bvx = s.b.vx;
g.bvy = s.b.vy;
soccer::Action actions[4]{};
for (int i = 0; i < 4; ++i) {
g.px[i] = int(s.p[i].p.x);
g.py[i] = int(s.p[i].p.y);
g.pvx[i] = int(s.p[i].v.x);
g.pvy[i] = int(s.p[i].v.y);
g.cd[i] = s.p[i].cd;
if (i < 2) {
const auto &m = a.a[i];
actions[i] = {m.ax, m.ay, m.kx, m.ky};
}
}
const int scorer = g.step(actions);
goal = scorer < 0 ? 0 : (scorer == 0 ? 1 : -1);
if (goal)
return {};
return {int(g.bx), int(g.by), int(g.bvx), int(g.bvy)};
}
inline double releaseClearance(const Frame &s, Kick kick, V a0, V a1, int rivalStyle) {
V center[4], vel[4], adjust[2]{};
V raw = {double(s.b.x + kick.x), double(s.b.y + kick.y)};
for (int j = 0; j < 4; ++j) {
V a = j == 0 ? a0 : a1;
if (j >= 2) {
a = s.acc[j - 2];
if (rivalStyle == 1) {
int i = sq(s.p[j].p - s.p[0].p) < sq(s.p[j].p - s.p[1].p) ? 0 : 1;
a = unit(s.p[i].p + s.p[i].v - s.p[j].p - s.p[j].v) * 40.;
} else if (rivalStyle == 2)
a = unit(raw - s.p[j].p - s.p[j].v) * 40.;
}
vel[j] = s.p[j].v + roundedAccel(a);
center[j] = s.p[j].p + vel[j];
}
for (int i = 0; i < 2; ++i)
for (int j = i + 1; j < 4; ++j) {
V delta = center[j] - center[i];
int n2 = int(sq(delta));
if (n2 >= 360000)
continue;
int pen = 601;
if (!n2) {
delta = vel[i] - vel[j];
if (sq(delta) == 0)
delta = j < 2 ? V{0, 1} : V{1, 0};
} else
pen = 601 - int(std::sqrt(double(n2)));
int d = int(std::sqrt(sq(delta)));
V push = {double(int(pen * delta.x / (2 * d))), double(int(pen * delta.y / (2 * d)))};
adjust[i] = adjust[i] - push;
if (j < 2)
adjust[j] = adjust[j] + push;
}
double gap = 1e6;
for (int i = 0; i < 2; ++i) {
V p = center[i] + adjust[i];
p.x = clip(p.x, 300, 11700);
p.y = clip(p.y, 300, 7700);
for (int sx : {1, -1})
for (int sy : {1, -1}) {
double x = sx > 0 ? p.x : 12000. - p.x, y = sy > 0 ? p.y : 8000. - p.y;
if (x + y < 1424) {
int correction = (1425 - int(x + y)) / 2;
p.x += sx * correction;
p.y += sy * correction;
}
}
gap = std::min(gap, norm(raw - p) - 450.);
}
return gap;
}
inline bool tightRelease(const Frame &s, V raw) {
for (int i = 0; i < 2; ++i) {
V coast = s.p[i].p + s.p[i].v;
if (sq(raw - coast) < 501. * 501.)
return true;
if (sq(raw - coast) > 850. * 850.)
continue;
for (int j = 0; j < 4; ++j)
if (i != j && sq(coast - s.p[j].p - s.p[j].v) < 675. * 675.)
return true;
}
return false;
}
inline bool feasibleRelease(const Frame &s, Kick kick) {
V raw = {double(s.b.x + kick.x), double(s.b.y + kick.y)};
if (!tightRelease(s, raw))
return true;
V away[2];
for (int i = 0; i < 2; ++i)
away[i] = unit(s.p[i].p + s.p[i].v - raw) * 40.;
for (int style = 0; style < 3; ++style)
if (releaseClearance(s, kick, away[0], away[1], style) < 4.)
return false;
return true;
}
struct Shot {
Kick k;
double score = -1e9, guaranteed = -1e9, reactive = -1e9;
int t = 0;
};
namespace danger {
inline double price(Map*,Kick,Ball,bool,int,double);
}
inline void rateShot(const Frame &s, const Path &path, Kick kick, Shot &best) {
if (!feasibleRelease(s, kick))
return;
Ball b = s.b;
b.vx = kick.x;
b.vy = kick.y;
double worst = 4500, react = 4500, own = 4500;
for (int k = 1; k <= std::min(35, s.left); ++k) {
V pre = {double(b.x + b.vx), double(b.y + b.vy)};
int end = ballStep(b);
if (end < 0)
return;
V q = b.pos();
enemyGaps(s, path, q, k, end == 1, worst, react, true);
if (sq(pre - q) > 1)
worst = std::min(worst, enemyGap(s, path, pre, k, true, 0));
if (k <= 4)
for (int j = 0; j < 2; ++j) {
double gap = norm(pre - path.center[j][k]) - 450;
if (k == 1)
gap -= 24;
own = std::min(own, gap + std::max(0, k - 1) * 55.);
}
if ((k & 1) && end == 0 && best.t) {
double bound =
.80 * std::min({700., worst, own}) + .20 * std::min({650., react, own}) - 3.2 * (k + 1);
if (bound <= best.score)
return;
}
if (end == 1) {
double safe = std::min(worst, own), realistic = std::min(react, own);
double score = std::min(700., safe) * 0.80 + std::min(650., realistic) * 0.2 - 3.2 * k;
if(path.preview&&score>best.score)score-=danger::price(path.preview,kick,Ball{},false,k,safe);
if (score > best.score)
best = {kick, score, safe, realistic, k};
return;
}
}
}
struct BallisticTable {
static constexpr int angles = 1024;
int distance[801][H + 1]{}, velocity[801][H + 1]{};
Kick shot[angles + 1]{};
BallisticTable() {
for (int v = 0; v <= 800; ++v) {
velocity[v][0] = v;
for (int t = 1; t <= H; ++t) {
distance[v][t] = distance[v][t - 1] + velocity[v][t - 1];
velocity[v][t] = velocity[v][t - 1] * 97 / 100;
}
}
for (int i = 0; i <= angles; ++i) {
double a = pi * (i / double(angles) - .5);
shot[i] = impulse({std::cos(a), std::sin(a)});
}
}
};
const BallisticTable trajectory;
struct TravelInverse {
static constexpr int distanceLimit = 22000;
unsigned short first[H + 1][distanceLimit + 1]{};
TravelInverse() {
for (int t = 0; t <= H; t++) {
int v = 0;
for (int x = 0; x <= distanceLimit; x++) {
while (v <= 800 && trajectory.distance[v][t] < x)
++v;
first[t][x] = static_cast<unsigned short>(v);
}
}
}
void arrivalTimes(int dx, int *result) const {
if (dx >= 0 && dx < distanceLimit) {
int high = 801;
for (int t = 1; t <= 36; t++) {
int low = first[t][dx + 1];
std::fill(result + low, result + high, t);
high = low;
}
std::fill(result, result + high, 0);
return;
}
int k = 36;
for (int v = 0; v <= 800; v++) {
while (k > 1 && trajectory.distance[v][k - 1] > dx)
--k;
result[v] = trajectory.distance[v][k] > dx ? k : 0;
}
}
};
const TravelInverse exactTravel;
struct WallTimeTable {
unsigned char lower[801][482]{};
WallTimeTable() {
for (int v = 0; v <= 800; v++) {
int t = 1;
for (int i = 0; i < 482; i++) {
while (t <= H && trajectory.distance[v][t] <= 16 * i)
++t;
lower[v][i] = t;
}
}
}
int hit(int v, int n, int room) const {
if (room < 0 || room > 7700)
return int(std::upper_bound(trajectory.distance[v] + 1, trajectory.distance[v] + n + 1, room) -
trajectory.distance[v]);
int t = lower[v][room / 16];
while (t <= n && trajectory.distance[v][t] <= room)
++t;
return std::min(t, n + 1);
}
};
static const WallTimeTable wallTimes;
inline int inverseTravel(double distance, int t);
inline double verticalAt(const Ball &b, int vy, int n) {
int sign = vy < 0 ? -1 : 1, speed = std::abs(vy), origin = b.y;
for (int hit = 0; hit < 3 && n > 0; ++hit) {
int room = sign < 0 ? origin - 150 : 7850 - origin;
int dist = trajectory.distance[speed][n];
if (dist <= room)
return origin + sign * dist;
int k = wallTimes.hit(speed, n, room);
n -= k;
origin = sign < 0 ? 150 : 7850;
sign = -sign;
speed = trajectory.velocity[speed][k - 1] * 4 / 5 * 97 / 100;
}
return origin + sign * trajectory.distance[speed][n];
}
struct VerticalFlight {
int ticks[4], origins[4], speeds[4], count = 1, firstSign;
VerticalFlight(int y, int vy, int horizon) : firstSign(vy < 0 ? -1 : 1) {
int sign = firstSign;
ticks[0] = 0;
origins[0] = y;
speeds[0] = std::abs(vy);
for (int i = 0; i < 3; i++) {
int left = horizon - ticks[i], room = sign < 0 ? origins[i] - 150 : 7850 - origins[i];
if (trajectory.distance[speeds[i]][left] <= room)
break;
int k = wallTimes.hit(speeds[i], left, room);
ticks[i + 1] = ticks[i] + k;
origins[i + 1] = sign < 0 ? 150 : 7850;
speeds[i + 1] = trajectory.velocity[speeds[i]][k - 1] * 4 / 5 * 97 / 100;
++count;
sign = -sign;
}
}
int at(int n) const {
int i = 0;
if (count > 1 && n >= ticks[1]) {
i = 1;
if (count > 2 && n >= ticks[2]) {
i = 2;
if (count > 3 && n >= ticks[3])
i = 3;
}
}
return origins[i] + ((i & 1) ? -firstSign : firstSign) * trajectory.distance[speeds[i]][n - ticks[i]];
}
};
inline void spectrum(const Frame &s, const Path &path, Shot &best, const int *times) {
if (best.guaranteed > 22. && best.t <= times[800] + 2)
return;
struct Slot {
double priority = -1e30;
Kick k;
};
Slot cells[4][2][8]{};
for (int vx = 295; vx <= 800; vx += 13) {
int t = times[vx];
if (!t || t > s.left || t > 32)
continue;
struct Probe {
int verticalTick;
double dx2, y, radius, body, wallGap;
bool wall;
};
Probe probes[6];
int total = 0, nt = 0, used[6]{};
for (int j = 2; j < 4; j++) {
int tick = std::clamp(
int((path.center[j][std::min(t, 7)].x - s.b.x) / std::max(80., vx * .88) + .5), 1, t);
for (int k = std::max(1, tick - 1); k <= std::min(t, tick + 1); ++k) {
int ix = 0;
while (ix < nt && used[ix] != k)
++ix;
if (ix == nt)
used[nt++] = k;
int bx = s.b.x + trajectory.distance[vx][k];
double dx = bx - path.center[j][k].x;
double body = (k == t || s.p[j].cd > k) ? 450. : 500.;
probes[total++] = {
ix, dx * dx, path.center[j][k].y, tab.radius[k], body, bx - 11700. - body, bx > 11700};
}
}
int vmax = int(std::sqrt(double(640000 - vx * vx)));
for (int vy = -vmax + ((vmax + vx) % 16); vy <= vmax; vy += 16) {
VerticalFlight flight(s.b.y, vy, t);
double gy = flight.at(t);
if (gy < 3000 || gy > 5000)
continue;
double ys[6], uBound = 3300.;
for (int a = 0; a < nt; a++)
ys[a] = flight.at(used[a]);
for (int a = 0; a < total; a++) {
const auto &p = probes[a];
double d = ys[p.verticalTick] - p.y;
double m = std::sqrt(p.dx2 + d * d) - p.radius - p.body;
if (p.wall)
m = std::max(m, p.wallGap);
uBound = std::min(uBound, m);
}
int branch = trajectory.distance[std::abs(vy)][t] > (vy < 0 ? s.b.y - 150 : 7850 - s.b.y)
? (vy > 0 ? 2 : 1)
: 0;
if (branch && trajectory.distance[std::abs(vy)][t] > 11300)
branch = 3;
double priority =
std::min(950., uBound) - 3.3 * t + .018 * (s.b.x + trajectory.distance[vx][t] - 12000);
auto &slot = cells[branch][t & 1][std::clamp(int((gy - 3000) / 251), 0, 7)];
if (priority > slot.priority)
slot = {priority, {vx, vy}};
}
}
for (auto &branch : cells)
for (auto &parity : branch)
for (auto &slot : parity) {
if (slot.priority <= -1e29)
continue;
rateShot(s, path, slot.k, best);
if (best.guaranteed > 31. && best.t <= times[800] + 3)
return;
}
if (best.t && best.guaranteed < 38. && best.guaranteed > -210.) {
Kick k = best.k;
for (int x : {-7, 0, 7})
for (int y : {-9, 0, 9}) {
Kick v = {k.x + x, k.y + y};
if (v.x <= 0 || v.x * v.x + v.y * v.y > 640000)
continue;
rateShot(s, path, v, best);
}
}
}
inline Shot shots(const Frame &s, const Path &path) {
Shot best;
for (int y : {3015, 4985, 3180, 4820, 4000}) {
for (int x : {12125, 12490}) {
rateShot(s, path, impulse({double(x - s.b.x), double(y - s.b.y)}), best);
if (best.guaranteed > 94. && best.t <= 12)
return best;
}
}
struct Angle {
int id = -1;
int error = 200000;
};
Angle byCell[3][28][2];
const int dx = 12000 - s.b.x;
int times[801];
exactTravel.arrivalTimes(dx, times);
for (int j = 1; j < BallisticTable::angles; ++j) {
Kick v = trajectory.shot[j];
int t = times[v.x];
if (!t || t > 35)
continue;
int sign = v.y < 0 ? -1 : 1, ay = std::abs(v.y), room = sign < 0 ? s.b.y - 150 : 7850 - s.b.y;
int dist = trajectory.distance[ay][t], y, wall = 0;
if (dist <= room)
y = s.b.y + sign * dist;
else {
int hit = wallTimes.hit(ay, t, room);
int refl = trajectory.velocity[ay][hit - 1] * 4 / 5 * 97 / 100;
int after = trajectory.distance[refl][t - hit];
if (after > 7700)
continue;
y = (sign < 0 ? 150 : 7850) - sign * after;
wall = sign < 0 ? 1 : 2;
}
if (y < 3000 || y > 5000)
continue;
int cell = y < 3020 ? 0 : (y > 4980 ? 27 : 1 + (y - 3020) * 26 / 1961);
int target = cell == 0 ? 3001 : (cell == 27 ? 4999 : 3020 + int((cell - .5) * 1961 / 26));
int error = std::abs(y - target) * 20 - (s.b.x + trajectory.distance[v.x][t] - 12000) / 32;
Angle &z = byCell[wall][cell][t & 1];
if (error < z.error)
z = {j, error};
}
for (auto &wall : byCell)
for (auto &cell : wall)
for (auto &choice : cell)
if (choice.id >= 0) {
rateShot(s, path, trajectory.shot[choice.id], best);
if (best.guaranteed > 100. && best.t <= times[800] + 1)
return best;
}
if (best.t) {
V v = {double(best.k.x), double(best.k.y)}, perp = {-v.y, v.x};
for (double delta : {-.003, -.0015, .0015, .003})
rateShot(s, path, impulse(v + perp * delta), best);
}
if (best.guaranteed < 55 && s.b.x > 8200) {
int fastest = times[800];
for (int t = std::max(1, fastest); t <= std::min(12, fastest + 4); ++t) {
for (int targetX : {12002, 12158, 12320, 12500}) {
int vx = inverseTravel(targetX - s.b.x, t);
if (s.b.x + trajectory.distance[vx][t] <= 12000 ||
s.b.x + trajectory.distance[vx][t - 1] > 12000)
continue;
for (int ty : {3003, 3070, 3320, 4000, 4680, 4930, 4997}) {
int vy = inverseTravel(ty - s.b.y, t) * (ty < s.b.y ? -1 : 1);
int speed2 = vx * vx + vy * vy;
if (speed2 > 640000 || speed2 < 480 * 480)
continue;
rateShot(s, path, {vx, vy}, best);
}
}
}
}
spectrum(s, path, best, times);
return best;
}
inline int inverseTravel(double distance, int t) {
int lo = 0, hi = 800;
distance = std::abs(distance);
if (distance < TravelInverse::distanceLimit) {
int di = int(distance);
lo = std::min(800, int(exactTravel.first[t][di + (distance > di)]));
} else
while (lo < hi) {
int mid = (lo + hi) / 2;
if (trajectory.distance[mid][t] < distance)
lo = mid + 1;
else
hi = mid;
}
if (lo &&
std::abs(trajectory.distance[lo - 1][t] - distance) < std::abs(trajectory.distance[lo][t] - distance))
--lo;
return lo;
}
inline int railLanding(int start, int vy, int t) {
int sign = vy < 0 ? -1 : 1, ay = std::abs(vy);
int room = sign < 0 ? start - 150 : 7850 - start;
if (trajectory.distance[ay][t] <= room)
return start + sign * trajectory.distance[ay][t];
int hit = wallTimes.hit(ay, t, room);
int post = trajectory.velocity[ay][hit - 1] * 4 / 5 * 97 / 100;
return (sign < 0 ? 150 : 7850) - sign * trajectory.distance[post][t - hit];
}
inline Kick targeted(const Ball &b, V q, int t, int wall) {
double dx = q.x - b.x, dy = q.y - b.y;
int vx = (dx < 0 ? -1 : 1) * inverseTravel(dx, t);
if (wall == 0) {
int vy = (dy < 0 ? -1 : 1) * inverseTravel(dy, t);
if (vx * vx + vy * vy > 640000)
return {};
return {vx, vy};
}
int sign = wall == 1 ? -1 : 1, rail = wall == 1 ? 150 : 7850;
double unfold = std::abs(b.y - rail) + 1.25 * std::abs(q.y - rail);
if (unfold > trajectory.distance[800][t] + 590)
return {};
int est = inverseTravel(unfold, t), limit = int(std::sqrt(double(640000 - vx * vx)));
int best = 0;
double miss = 1e9;
for (int diff : {-36, -16, 0, 14, 28, 45, 65}) {
int vy = std::clamp(est + diff, 1, std::max(1, limit));
if (trajectory.distance[vy][t] <= std::abs(b.y - rail))
continue;
double error = std::abs(railLanding(b.y, sign * vy, t) - q.y);
if (error < miss) {
miss = error;
best = vy;
}
}
return miss < 440 && vx * vx + best * best <= 640000 ? Kick{vx, sign * best} : Kick{};
}
namespace tc {
struct S {
Kick k{0, 0};
int ax = 0, ay = 0;
double sc = -1e9, guaranteed = -1e9, re = -1e9;
int t = 0;
Ball nb{};
unsigned firstWall = 0;
};
inline bool safe(const Frame &s, const Path &pt, int u, int ax, int ay, long long &x1, long long &y1,
long long &vx1, long long &vy1) {
if (ax * ax + ay * ay > 1600)
return false;
const auto &p = s.p[u];
vx1 = (long long)std::llround(p.v.x) + ax;
vy1 = (long long)std::llround(p.v.y) + ay;
x1 = (long long)std::llround(p.p.x) + vx1;
y1 = (long long)std::llround(p.p.y) + vy1;
if (x1 < 303 || x1 > 11697 || y1 < 303 || y1 > 7697 ||
std::min(x1, 12000 - x1) + std::min(y1, 8000 - y1) < 1428)
return false;
V q1{double(x1), double(y1)};
for (int j = 2; j < 4; ++j)
if (norm(q1 - pt.center[j][1]) < 646.)
return false;
return norm(q1 - pt.center[1 - u][1]) >= 646.;
}
inline void rate(const Frame &s, const Path &pt, int u, int ax, int ay, long long x1, long long y1,
long long vx1, long long vy1, Kick kk, S &bs) {
if (kk.x * kk.x + kk.y * kk.y > 640000)
return;
long long x0 = (long long)s.b.x + kk.x, y0 = (long long)s.b.y + kk.y, dx = x0 - x1, dy = y0 - y1,
d2 = dx * dx + dy * dy;
if (d2 >= 202500LL || d2 < 64LL || (kk.x - vx1) * dx + (kk.y - vy1) * dy < 0)
return;
long long d = soccer::isqrt(d2), pn = 451 - d, bx1 = x0 + (pn * dx) / d, by1 = y0 + (pn * dy) / d;
bool g1 = by1 >= 3000 && by1 <= 5000 && bx1 > 12000;
if (!g1 && by1 >= 3000 && by1 <= 5000 && bx1 < 0)
return;
V v0{double(x0), double(y0)}, v1{double(bx1), double(by1)};
int mt = 1 - u;
double ow = std::min(norm(v0 - pt.center[mt][1]), norm(v1 - pt.center[mt][1])) - 494.;
if (ow < -20.)
return;
double wr = std::min({4500., enemyGap(s, pt, v0, 1, true, 0), enemyGap(s, pt, v1, 1, g1, 0)});
double rc = std::min({4500., enemyGap(s, pt, v0, 1, true, 2), enemyGap(s, pt, v1, 1, g1, 2)});
Ball b{int(bx1), int(by1), kk.x, kk.y};
unsigned firstWall=0;
if (!g1) {
int ox = b.x, oy = b.y;
firstWall=finishBall(b);
if (b.x != ox || b.y != oy) {
V vw{double(b.x), double(b.y)};
wr = std::min(wr, enemyGap(s, pt, vw, 1, false, 0));
rc = std::min(rc, enemyGap(s, pt, vw, 1, false, 2));
}
}
Ball nb = b;
if (g1) {
double sf = std::min(wr, ow), rf = std::min(rc, ow),
sc = std::min(700., sf) * .8 + std::min(650., rf) * .2 - 3.2;
if (sc > bs.sc)
bs = {kk, ax, ay, sc, sf, rf, 1, nb, firstWall};
return;
}
V kp{double(x1), double(y1)}, kv{double(vx1 * 9 / 10), double(vy1 * 9 / 10)};
int mT = std::min(22, s.left);
for (int k = 2; k <= mT; ++k) {
V pr{double(b.x + b.vx), double(b.y + b.vy)};
int e = ballStep(b);
if (e < 0)
return;
V q = b.pos();
enemyGaps(s, pt, q, k, e == 1, wr, rc, true);
if (sq(pr - q) > 1.)
wr = std::min(wr, enemyGap(s, pt, pr, k, true, 0));
if (k <= 4) {
ow = std::min(ow, norm(pr - pt.center[mt][k]) - 450. + (k - 1) * 55.);
kp = kp + kv;
kv = kv * .9;
ow = std::min(ow, norm(pr - kp) - 450. + (k - 1) * 55.);
}
if (!e && bs.t &&
.8 * std::min({700., wr, ow}) + .2 * std::min({650., rc, ow}) - 3.2 * (k + 1) <= bs.sc)
return;
if (e == 1) {
double sf = std::min(wr, ow), rf = std::min(rc, ow),
sc = std::min(700., sf) * .8 + std::min(650., rf) * .2 - 3.2 * k;
if(pt.preview&&sc>bs.sc)sc-=danger::price(pt.preview,kk,nb,true,k,sf);
if (sc > bs.sc)
bs = {kk, ax, ay, sc, sf, rf, k, nb, firstWall};
return;
}
}
}
inline S search(const Frame &s, const Path &pt, int u) {
S bs;
V p1 = s.p[u].p + s.p[u].v, rl = p1 - s.b.pos();
if (norm(rl) > 1290.)
return bs;
const double gy[5] = {3045., 3420., 4000., 4580., 4955.},
ph[9] = {-1.35, -1., -.68, -.35, 0., .35, .68, 1., 1.35}, ds[2] = {30., 130.};
for (double y : gy) {
V G{12060., y}, ub = unit(G - p1);
double ba = std::atan2(ub.y, ub.x);
for (double dp : ph) {
V uf{std::cos(ba + dp), std::sin(ba + dp)}, ug = unit(G - (p1 + uf * 451.));
if (ug.x < .2)
continue;
for (double d : ds) {
double so = (p1.x + d * uf.x - s.b.x) * ug.x + (p1.y + d * uf.y - s.b.y) * ug.y,
sp[2] = {clip(so, 420., 800.), 800.};
int ns = (so >= 785. || so < 380.) ? 1 : 2;
for (int si = 0; si < ns; ++si) {
Kick k = impulse(ug, sp[si]);
V rA = roundedAccel(
limited((V{double(s.b.x + k.x), double(s.b.y + k.y)} - uf * d) - p1, 40.));
long long x1, y1, vx1, vy1;
if (safe(s, pt, u, int(rA.x), int(rA.y), x1, y1, vx1, vy1))
rate(s, pt, u, int(rA.x), int(rA.y), x1, y1, vx1, vy1, k, bs);
}
}
}
}
if (bs.guaranteed < 40.)
for (int wl = 1; wl <= 2; ++wl)
for (double ty : {3100., 4000., 4900.}) {
V G{12120., wl == 1 ? 150. - 1.25 * (ty - 150.) : 7850. + 1.25 * (7850. - ty)},
ub = unit(G - p1);
double ba = std::atan2(ub.y, ub.x);
for (double dp : {-.9, -.4, 0., .4, .9}) {
V uf{std::cos(ba + dp), std::sin(ba + dp)}, ug = unit(G - (p1 + uf * 451.));
double so = (p1.x + 50. * uf.x - s.b.x) * ug.x + (p1.y + 50. * uf.y - s.b.y) * ug.y;
Kick k = impulse(ug, clip(so, 500., 800.));
V rA = roundedAccel(
limited((V{double(s.b.x + k.x), double(s.b.y + k.y)} - uf * 50.) - p1, 40.));
long long x1, y1, vx1, vy1;
if (safe(s, pt, u, int(rA.x), int(rA.y), x1, y1, vx1, vy1))
rate(s, pt, u, int(rA.x), int(rA.y), x1, y1, vx1, vy1, k, bs);
}
}
if (bs.guaranteed < 90. || bs.t > 3) {
const int ac[5][2] = {{0, 0}, {40, 0}, {-40, 0}, {0, 40}, {0, -40}};
const double sp[3] = {800., 680., 560.};
double a0 = std::atan2(2650. - s.b.y, 12000. - s.b.x), a1 = std::atan2(5350. - s.b.y, 12000. - s.b.x),
at = std::atan2(rl.y, rl.x);
for (int ai = 0; ai < 5; ++ai) {
long long x1, y1, vx1, vy1;
if (!safe(s, pt, u, ac[ai][0], ac[ai][1], x1, y1, vx1, vy1))
continue;
for (int m = 0; m <= 16; ++m) {
double a = a0 + (a1 - a0) * (m / 16.);
V dr{std::cos(a), std::sin(a)};
for (double sv : sp)
rate(s, pt, u, ac[ai][0], ac[ai][1], x1, y1, vx1, vy1, impulse(dr, sv), bs);
}
for (int m = -5; m <= 5; ++m) {
double a = at + m * .08;
V dr{std::cos(a), std::sin(a)};
if (dr.x < .15)
continue;
for (double sv : sp)
rate(s, pt, u, ac[ai][0], ac[ai][1], x1, y1, vx1, vy1, impulse(dr, sv), bs);
}
if (bs.guaranteed > 120. && bs.t <= 3)
break;
}
}
if (bs.t && bs.guaranteed < 120. && bs.guaranteed > -120.) {
S sd = bs;
for (int k = 0; k < 16; ++k) {
V av = tab.dir[k * 8] * 40.;
int ax = int(std::lround(av.x)), ay = int(std::lround(av.y));
long long x1, y1, vx1, vy1;
if (!safe(s, pt, u, ax, ay, x1, y1, vx1, vy1))
continue;
for (int dx : {-14, 0, 14})
for (int dy : {-14, 0, 14}) {
Kick kk{sd.k.x + dx, sd.k.y + dy};
if (kk.x > 0 && kk.x * kk.x + kk.y * kk.y <= 640000)
rate(s, pt, u, ax, ay, x1, y1, vx1, vy1, kk, bs);
}
}
}
return bs;
}
}
struct Catch {
int who = -1, t = H;
V q;
double error = 1e9;
};
inline Catch flight(const Frame &s, const Path &path, int fixed = -1) {
Ball b = s.b;
Catch best;
for (int k = 1; k <= H; ++k) {
int end = ballStep(b);
if (end != 0)
break;
for (int i = 0; i < 2; ++i) {
if ((fixed >= 0 && i != fixed) || k < s.p[i].cd)
continue;
double d = norm(b.pos() - path.center[i][k]) - tab.radius[k] - 485;
if (d < best.error)
best = {i, k, b.pos(), d};
}
if (best.error <= -8)
break;
}
if (best.who < 0) {
int i = fixed >= 0 ? fixed : (kickDistance(s.p[0], s.b) < kickDistance(s.p[1], s.b) ? 0 : 1);
best = {i, 3, s.b.pos(), 1e6};
}
return best;
}
// The last step uses the judge's integer wall projection, also in simulated receptions.
inline V catchPoint(V p,int k){
    if(k!=1 || (p.y>=300.&&p.y<=7700.&&p.x>=300.&&p.x<=11700.&&
        std::min(p.x,12000.-p.x)+std::min(p.y,8000.-p.y)>1426.))return p;
    static const auto walls=[](){
        std::array<soccer::Wall,8> h{};
        soccer::make_walls(soccer::Config(),h.data());return h;
    }();
    soccer::i64 x=std::lround(p.x),y=std::lround(p.y),vx=0,vy=0;
    soccer::wall_collide(walls.data(),8,3000,5000,false,300,0,1,x,y,vx,vy);
    if(x==std::lround(p.x)&&y==std::lround(p.y))return p;
    return {double(x),double(y)};
}
inline V catchAccel(const Frame &s, int i, int k, V q, Ball initial) {
k = std::clamp(k, 1, H);
const Player &p = s.p[i];
V c = p.p + p.v * tab.drift[k], best;
double value = -1e18;
Ball b = s.b;
V before[H + 1];
before[0] = b.pos();
for (int t = 1; t <= k; ++t) {
if (t == 1)
b = initial;
else
ballStep(b);
before[t] = b.pos();
}
V closest = unit(c - q);
for (int j = -1; j < 16; ++j) {
V offset = j < 0 ? closest : tab.dir[j * 8];
V target = q + offset * 475;
V a = limited((target - c) * (1. / tab.act[k]), 40.);
V landing = c + a * tab.act[k];
double distance = norm(catchPoint(landing,k) - q);
double score = -std::abs(distance - 475) * 2.0 - std::max(0., distance - 497) * 6. -
std::max(0., 451 - distance) * 8.;
score -= 0.25 * norm(a) + 0.023 * (landing.x - q.x);
for (int t = std::max(1, k - 4); t < k; ++t) {
V pp = p.p + p.v * tab.drift[t] + a * tab.act[t];
score -= 2.3 * std::max(0., 465. - norm(pp - before[t]));
}
if (score > value) {
value = score;
best = a;
}
}
return best;
}
inline V secureCatch(const Frame &s, int who, int k, V q, Ball initial) {
V baseline = catchAccel(s, who, k, q, initial);
if (k > 30)
return baseline;
k = std::clamp(k, 1, 30);
const auto &p = s.p[who];
V coast[4][31];
for (int j = 0; j < 4; ++j)
for (int n = 0; n <= k; ++n)
coast[j][n] = s.p[j].p + s.p[j].v * tab.drift[n];
double exposure = 1e6;
for (int n = 1; n <= std::min(k, 15); ++n) {
V own = coast[who][n] + baseline * tab.act[n];
for (int j = 2; j < 4; ++j)
exposure = std::min(exposure, norm(own - coast[j][n]) - tab.radius[n] - 610.);
}
if (exposure > 90.)
return baseline;
bool threat = false;
for (int n = 1; n <= std::min(k, 7); ++n)
for (int j = 2; j < 4; ++j) {
V running = coast[who][n] + baseline * tab.act[n];
V rival = coast[j][n] + s.acc[j - 2] * std::min(tab.act[n], .55 * tab.act[n] + 5.);
if (sq(running - rival) < 680. * 680. ||
(n <= 3 && norm(running - coast[j][n]) - tab.radius[n] < 605.))
threat = true;
}
if (!threat)
return baseline;
V ball[31];
Ball b = s.b;
for (int n = 1; n <= k; ++n) {
if (n == 1)
b = initial;
else
ballStep(b);
ball[n] = b.pos();
}
int first = std::min(k, std::clamp(k / 3, 1, 4)), remaining = k - first;
V best = baseline;
double bestScore = -1e30;
V tangent = unit(V{-baseline.y, baseline.x});
V a1s[9] = {baseline,
limited(baseline + tangent * 17, 40),
limited(baseline - tangent * 17, 40),
limited(baseline + tangent * 33, 40),
limited(baseline - tangent * 33, 40),
{40, 0},
{0, 40},
{0, -40},
baseline * .52};
V rivals[2][31];
for(int n=1;n<=k;n++)for(int d=2;d<4;d++)
    rivals[d-2][n]=coast[d][n]+s.acc[d-2]*std::min(tab.act[n],.30*tab.act[n]+9.);
for (V a1 : a1s) {
V pos = coast[who][first] + a1 * tab.act[first];
V vel = p.v * (1. - .1 * tab.drift[first]) + a1 * (.9 * tab.drift[first]);
V center = pos + vel * tab.drift[remaining];
V natural = unit(center - q);
// Every aiming point shares the first part of this run.
double w0=1200.,l0=1200.,e0=1200.,b0=1200.;
auto update=[&](V own,int n,double &w,double &l,double &e,double &b){
    if(n<k)b=std::min(b,norm(own-ball[n])-454.);
    for(int d=2;d<4;d++){
        double margin=norm(own-coast[d][n])-tab.radius[n]-600.;
        w=std::min(w,margin);
        double gap=norm(own-rivals[d-2][n])-600.-.30*tab.radius[std::max(0,n-2)];
        l=std::min(l,gap);
        if(n<=4)e=std::min(e,margin);
    }
};
for(int n=1;n<=first;n++)
    update(coast[who][n]+a1*tab.act[n],n,w0,l0,e0,b0);
double prefix=.19*clip(w0,-780.,240.)+.32*clip(l0,-620.,130.)+.25*std::min(0.,e0);
for(int j=-1;j<(remaining?12:0);++j){
V offset = j < 0 ? natural : tab.dir[(j * 128 + 6) / 12];
V target = q + offset * 475.;
V a2 = remaining ? limited((target - center) * (1. / tab.act[remaining]), 40.) : V{};
V land = center + a2 * tab.act[remaining];
double ring = norm(catchPoint(land,k) - q);
double value = -1.10 * std::abs(ring - 475.) - 8.5 * std::max(0., ring - 496.) -
8.5 * std::max(0., 452. - ring) - .22 * norm(a1 - baseline) -
.012 * (land.x - q.x);
if(value+prefix+1.85*std::min(0.,b0)+1e-8<bestScore)continue;
double worst=w0,likely=l0,early=e0,body=b0;
for(int n=first+1;n<=k;++n){
    if(n>5&&n<k-1&&(n&1))continue;
    V own=pos+vel*tab.drift[n-first]+a2*tab.act[n-first];
    update(own,n,worst,likely,early,body);
}
value +=
.19 * clip(worst, -780., 240.) + .32 * clip(likely, -620., 130.) + .25 * std::min(0., early);
value += 1.85 * std::min(0., body);
if (value > bestScore) {
bestScore = value;
best = a1;
}
}
}
return best;
}
inline V positionAccel(const Player &p, V target) {
double dist = norm(target - p.p);
int k = std::clamp(int(4 + dist / 380), 4, 16);
return limited((target - p.p - p.v * tab.drift[k]) * (1. / tab.act[k]), 40);
}
inline int advance(Ball &b) {
b.x += b.vx;
b.y += b.vy;
bool mouth = b.y >= 3000 && b.y <= 5000;
if (mouth && b.x > 12000)
return 1;
if ((!mouth && (b.x < 150 || b.x > 11850)) || b.x < 0)
return -1;
if (b.y < 150) {
b.y = 150;
if (b.vy < 0)
b.vy = -b.vy * 4 / 5;
}
if (b.y > 7850) {
b.y = 7850;
if (b.vy > 0)
b.vy = -b.vy * 4 / 5;
}
if (std::min(b.x, 12000 - b.x) + std::min(b.y, 8000 - b.y) < 1212)
return -1;
b.vx = b.vx * 97 / 100;
b.vy = b.vy * 97 / 100;
return 0;
}
using P3Row = std::array<float, 54>;
inline P3Row p3Features(const Frame &s, int who, int t, V q, V u, V v, int action, int phase) {
P3Row f{};
int n = 0;
auto put = [&](double a) { f[n++] = float(clip(a, -4., 4.)); };
double sign = s.b.y <= 4000. ? 1. : -1.;
put(.5 * phase);
put((s.b.x - 6400) / 3100.);
put(sign * (s.b.y - 4000) / 2200.);
put(s.b.vx / 650.);
put(sign * s.b.vy / 650.);
put(t / 13.);
put((q.x - s.b.x) / 2100.);
put(sign * (q.y - s.b.y) / 1800.);
put(u.x / (phase == 1 || phase == 3 ? 40. : 750.));
put(sign * u.y / (phase == 1 || phase == 3 ? 40. : 750.));
put(v.x / 40.);
put(sign * v.y / 40.);
int front = s.p[2].p.x < s.p[3].p.x ? 2 : 3;
for (int j : {who, 1 - who, front, 5 - front}) {
const auto &p = s.p[j];
put((p.p.x - s.b.x) / 3000.);
put(sign * (p.p.y - s.b.y) / 2300.);
put(p.v.x / 355.);
put(sign * p.v.y / 355.);
put(p.cd / 5.);
}
put(std::min(6, s.exchanges) / 4.);
put(s.age / 32.);
put(0.);
put(s.adaptive);
put(s.p[front].p.x / 11000.);
put(norm(q - s.p[front].p) / 3100.);
put(s.press[front - 2]);
for (int i = 0; i < 7; ++i)
put(i == action);
return f;
}
DB(p3w0, 3584, U"𑿐𾧻𓁏򰤀􅁠񟨃􋿠󐇿𑿀𰔊𖀏򟳺􉀽񰔃􎻐񀜅𔁐򀌇𘁠񐠇𗂠񐠅𛁐򀔄𖁰򠛨􍾐򠌃􌼰򐈇𖂀𐌁􀄞򰗼𤾰󠌐󹃟󟨐􈁏򠧲𡂰򠔃𗀏󿷼𕁯󟰄􍿀𰔈𛁀🜏𒿯󰛳􍆠񑓺𛄑񯷮𔃰🷲𤾐񏬐𗼟򰫽𕆁𠣰𙃿񟗯𙽾󰌀􏿠𰀁𑀠𰀄𓿰񠋿𑿰񏷿𐿐󀧯𓀰񰏶􋾟񯟽𓁑𰳽􍀯󑔊𙂏򏸌􌿀񯼑􏼿򀐅􍿯򠈆􏁀𯷾𔁯򰌃𑀟򰛿𒀠񯸆􍾯񠃿􌁟󠣰𔿟􏰄􏾿򯷼𓀯򟴄𐀿􀤂􍀟􏳼𙁟󰯻𑂯󰔁􉀠񯼌􍿀𰣺𖁟󀀊𔾯󿬂􍃯𯴅􌂱񏬈􉿠򯏮󽼏𯏾􈼠𠯟􂃿񿼃􋼰𑀎󼽀򀐉𐿟􀇿𑁀񏰀𕿠񀈆𒀏򰋼𗂰𠰆􋂟󠔆𘁏񠜉􄾑😄􎿀𞨃𢃑🨈󚅐񠘍􄽿󰇹𖿀󰀂􎁠񐈋𓀐🨆𖁰𰃿𔀏􏼇􏀟􀤂𜄐𠐃𦂱򰓫𚄿􏯪𜹀򠟲𗹐񐜉𚂠󯴂𛁟򀷭𑂞򰀂𐀏􀀃𑿀񏼁𓀐𯼀𐿿󿴂𐀏󟳵𕿀򐼉􅀀򯻸𘁯󟗿𕾰񰌆𖁐򟄌𘀰񰗼􏽞􀏺𚁰񟷿𐀏󯳾􉽠򠇽􊿯󠇹􌽯􏳾􌿏򀓼􉂐򿳵􍁿񰟷􉀰򀄌𒃠񀋱𐿠񐟯􇿠򠋼􏃰􀋿𕁠񟻾𔀰񟸃𓁰򀈄􌂏󰜁𔿿􀟻􍿾󿴑𦼯򰫽𔼟򿼋𑼾􁈄􂆾񿘈𡼿𡌃𐃏󏗴𘾿򏃿􃀠𐓰𚾿􀄂𑀀񰃼􇿯󠤄𜀏򀌀􈻰񏗸󾾿󯴄􅿿򀛼𙺡🧽𧻐𿰙𔄟󐯾𚿡🏼􏼿񠜄𔀰񀄆𖀀򐠂𑁐󐀁𑁠𠐈𔂀𑐁󴿾󿳽􌁏󏘂𔀑򯻳𧾰񏫯𘃎󰴍󽻏򰄌𛁟􀄗𐽰񰓿􈿠𯼋𗾟󯻻􊿐񐴇􉾯񠄄􋾾􏿯𔀟񰯽𐽠񁃸􌿑񁗫𑽿󎜅􊀀񯐋󺃐򐏽𒀐𱄏􎄟󠃽𑿠񐄁􍀏󐀀􍿰𿿼􌿐𯿼𑀟򠿮􎁿󀇱􉻰򏿯𝀐񐛾􌼀񁏷􆁱󟳼􇂟𠰌𓁀󠫺𔿠򟻾􋿰𰌄􏀏󠇼𑾰񐏻􌂰𠃾􋄠􁓽􌽱󢏩𤾟򰇶🽯򏜊􃼯񰔉􅿀🼐𞀰񠸂𘸐𯬐𔁀򀔇𐼠򠘀𕄟󠏾􌃯􀨂􁾰󠄁𒻰򰣢􇻀񱘇🾏򀔈𐂯󁓼󡱏񿠍𠀐񠜝􌷠񐏳􍺏𯫭􌿿󠋸𑀞􏇳􆾿򿓺􇿯𐃷􀾰񠗽𔼀򐋽􎿀񠘁􋁀𠌂𔿟󟯿􈃠𰋿􋀐򀔂􌽿򠧹𗿐󰟵􊁏񟰃𔼿򟷺􉿰򀐈􍀏򠀃􄿀񟸄􆀯󀄍􆁠򠤅􋃟󀀃𛁏􀯲𒾐񠛷𕾯󀐀𒂏򿠂𓀿󯻼􏀐񏴄𐿟󯿽𐀀𐛿刟򰇿𐂀񐀁𔁰񐐅𞂐򰇽􆃀󯫽𕀰񮯶𚂀󀨃𗿐𿻾􈀟󰤄𝁠𯳾􎿐𰛻􌂐🧸􏁰񿧿􈃀🰂🀠񏿽􎿰򠌄𚂿󠈈𕀐񯠈𒂀𐣶􌿐񿻸􏁿󏬈𒁏𠜆􍿿󰄄􎾿􀓺􇀐𠠄𒁏􀇻𓿀򟈁𝄠򜻹𑻽󏸀􌻡🠁􅁐􏔋󶅟𰫿󷽑𯿬𙻿􏿶􃹐𐿻􎾠🏽󱀏򟃺󿿯򠃩􈽏򟣹𜽮󽨎􈾝񰈇􂂿򯬇􇂠🤂𢿲񠛺𓼏󯴆𑁯񏿻𒾑񾼄𕿏򠈁𑀯􀃽􎿏󟧻􍾿󟨀􏾿󀐁􋿐񐔃􌀰󀘄􏀟󿰀􋿡😀􍿀𐐁𘂀򯘍𘾏򀗵􊽿𿯵𖀠🼃𐿰񀋿􍀀𿼄𑀯󟰂𐿰񀓻𓹑򟯴󻼰򯄅𑂯򏴁𝁿򠤂𪁏򠇿𒼿򐯸􅃐򏿺𝺯񰗯􋀠򀈀􏀟󰓹𐁀𠐀𓿿󠏽𑀟󠈅𘿐󟫸𣂠򰼍􏿰𐫷𩂁󰬆𝁠񐤂𝃠􀠂𖼏񟸊􃀰񰈀􉽯󟯷𒿿󰫿🿀񀤍􉽐񠔇𖁀񯐏𕇐񡘒󷾜񝔓󺿁󿔛𕭱񜠎𮃀򯔞𗾾򞃺𛼾񀀂𕾀􎿴𔿰񿫼􊀿󯟶􊾰𠏭𒿀𿏽􄾠򯘃𕁀񰃮𓾯򏼁􎁿􏴇􆀿󐛵􋽟񠈅𔀐񯠋𗾰񿧽𔽯󯤂𒿐𿷺􋁏󯸇𐿯򯣻􍀀🫻􊀀򐠂􏀀🯺𓀰𯯹𑼞􀄉𞀟󀫾􆁐򰟵􊄐󟷸𐿟󠜏𑀟񰄂𐿐𯯼𑿿󠃼􌾟􏨀􏂏򏤀􏾐󡣽𗿰񿛻𒁐𿼃𒀠𐘇𗃿􁀀􆀠󑣹􉽁񰋹𠽀񟗽􋻿𐇽􅿰􀧷􉽏񿨄𓿐𠇸􊀿񟤉𔽏򟼐􈿞􀳿􋁯򀜄􈾠󟜁􌄑𯬀𖿿򟌊𘂿򐐃􅾯𰐃𞼿󰯼𒃱򿯴􀼏🜇𙅿򟏮𲿏򏸅󪻿򟟷𖲠𯜐𝀿󿐍󶯏𿓊𤂈𠦴􄰟򮷤𥭌🀋𜇊𾧾􆁿򿀂􍽯𞫸􅿿󏷽𖾾󿣻󾽏󮻱􍀠򏜁􋽐񯼇𖀿󐌁𖀟󯯾􈂟򰧾􉼰񠀋􍁀񯬁􅀿󯸀𒀠🿹𐿟󯬀𒀯󀃾𓿿􀀂􏿟󐇴􉀟󯟻􁾐򯇷𘻐񯿵􄼠𿨄􈿰𐃽𒾟򠀇􈂯򯳼𐀰񿫸𑽿󐌀􌼿򠇹𑀠񐈁􈼐󀗼􋁰񟋫𗃟񐜋𒿯󀤍𞂐򏨃𖁀񿫶􎀀𞯣𒀀񯟽󸀭􍌇𚀠𠗿􎿰򏼆𓾐񯸈𔿿򀓿𑁠𐳴􎿿񠏺𒂿􏔁𚻠𯐉􇀿󿴂𙾿󏓳􏿠􏬇𔁀񿧲􎿟󰃿𐁀񀌁􈿐񟯹𗿏񾼀𛾏𿳼𓁟񑤁􏾰𯼃𗂀񿴆􋀯􀛹􌿏􀀂𔿯󠃸𕾐𰀂𐂐𿰀􃾐𿴂􍀰𠄃𑀐񠀄𓿰𰌇𔀠𯰄𑁟󰌆􏀀񞿷􏿠刃𔿠𐤃𒀰𞻸􆾀񟷹𒿠𯯸􌽰🸊𔀐񐌀𔁏􀈁𔀀𠋾𐁀𰄃􎿠𰌂𓀀񿨂𒿐🨂𚀠򀈂𒽯񯓺𕀯󐤂𓁠񯳹𐁏󰈀􍾰񰐂𗁰𐇽􌀟󰀈𑾀𰇾􊀀򰗽􎽰𐓿𔺍󠷽𞂰򽛦󽄏񟃲󶼐򁘬񊺒񟴋󴼾􎧴󵾾򎇻􃿰𱏠􆂿󏐁𝾐񡧿󲿏󏸅𘿾󯸄𐵠𰬃𒿠󎈇𘸑񠘎🿰󿸇𘾿􏬄􎿿򀃾􁾿󰸅𑀏󯼁𞻮򰳺􈀠𐓻𙿟򏠃󺿟򯿹􂀯􀈂𑁐𠜄􉀯🴍𑺟󡈄𑅠𐜉𔃏󠴂𗿠🷺𑀿󐜂𐁰󯴈􌁰񟟻𕀐񠇵􋿿󠄇𔾰񏛿𒾀🴁􆿠𐇶𖆰񐐀𔀐򀧼􍁀񐘀􄁟򠣹󽁀񯓸𘁑񯧽􆃿򀰅􃻱🼆􎀐丽􄁟􀏺􋾏񿬉􆁯򯷿􌿀򯨊􍵀򞌂􇾰󟐚􍃠𰧶􋿯󿯳𐿀񀫻𓁠򀣴󊽐򿳴𗿿򿬂𒁟󏳽𐀟񯻽􊽀𠈂􉿀󏫹􎀯󰏶􏁰񯨃𗼏򟧼𔾡𯷿􇂿񯏴􎁯󠌇󿷰󠴄𔁰񐰇𔀯󰇸􎿐񠘆􉀐񯿽𗁯󰋺𒁐򏜊𔀐󠤄𒿯􏰃󻀰𯸍𒂿󀯽􇿠򏻶𑿿󰋳􁼀󏯽𗼟󟸍𖿿󠌁􋾟󯟢𑿟򯴈􉽯񯿶􅀰񏗸𗀯󐀉𓿯󀇽􎿀򡧿𖁟񿮽𑿀񠻿𝀯􀄀󿺿󀄇𗀟񐃾􏿠𐏼𒾠𠓽𐿠𠀂𑀿刞􎀯󰗳𐀯󰇼􌂿􏨃𓀞򯴂𐾀񏈃𕀿󠟹􏁐򐨊𓀟򾰂𖾏󿷼𐀠𰈄𗿠𰇿􎿠񠄃𓀀🴂􍀠񏃻􏁐𯴂𓀠𰋽𓽐𐈅𒿐񀀅𒾰🯿𑁏򯼂𓀿򰇱􍀠򏿽􋾿􏼃􍿟򏼂𒁀刐刟򿐂􉀾􀏾𒿠󰃰􎾿򯨁𐁀𐈄𚁠񐤁􋿰񀇹􈂠𠃿􋀟􏨃􇾏􀠌𖁯񟯼􈽰󐋾􈾯򯠇𐾿򀓷􊁠񯤂􏃯󿃿􏂀󀤁􍿏􏗻𗁟󯿲􊀏􀌅𔾠񐇿􇀀🨂􁄀󏛼􎽿󏴋􂾰򠋬󶻏󐠋𙿐𠃻𛀿󎼃󺽰򱓴󿹐񏳖𘼟񀣱𙻿򠠃𒶞򞧾󴺿󯛪𩼯󯘇􆄰򯴔􁽀񐐄𒽰󀸇𑁠񀓭􌄟򀃶􉁠𰋿􌀟󿴃􏀿򠟺𓿀𰌀𐿠𿴄𖿠𐐄🿯󐌁􏀟󟯻􏿰𠇺𔿿򯻽􊿿򠐀􊾿􀔋􈀟󰔇􌃐𢘄􈿏􏟿􊂏𿬫􋁏𿓴𘂐򐀆𐂐򀛺𝾯󀌅𓾯򿬁𑿟󠐋􆿏򏯸􊿿􀫻􅽀򯻹􍁠񠇺􋾁󏳾𒀐񀯽𗾀𰧺􍾐򠗹􌿠񰏨𒁏󀀁􈼿󯘂􊽠񀐉􍿀𯿹􍽠񰗿􆂯󟼁􎾯󟰅􍽀𿫳𒽿􀌃𐿏򀓵𔾮򟜅􅿠񿗼􎿯󏛼􈿐🟿𐿿󟫾􅀯󯣹􈀐󯷺𖀀񏴀𐁰𿏱𦁿󯜀", 4.291567465e-02f)
DB(p3b0, 64, U"򏂀𳇪󴹭󞳒򎿁𝸻񉻬􂏐𥪁򮍋􈺮𡜲󫍲򿣡񋻎􀯓󡷭󍛕󣯍򍗒󶷍𼏄󣳭𝃑󷸬󎐀", 7.151535177e-03f)
DB(p3w1, 2560, U"𗇁󯂷􋆲񟟩𞼋󰓖򪈎񠋲𐆐򟏹􇁏򏻲􉂟񠇿􀂰񐯾󻿿򯷮􄻏󀨑􍻽񟗺𦼜􏴋𝽟򿴁𘽠񾴆􄿀񿼆􉹐񮰈􆄞󠬉𜀡𑏭𘄀򰃫󳂟󿛻𝿏򿣿𐻯󯄔􀿞򐘀𳽐𯿺𗩭𰠫𓸮󯿆󽺏񰷸𗀞󈇗𦃾􀣩􈹏񽣮󦆞򰘃󶶯􍤉𚿎񠫮󜀁񝓡􌄜󟬚𔽐㰘􈂿󏳰󿃎򟗨􏼯󎇲𒀟񎬂󫽿򠤀􄁀🴊􄃏􀟯𣁯𐈉􀀿򯐀􉀀🠀𖁏񟷾􇿯򯜁󸿏򠌎􇽐񐟬𓆯􀈄𖆐𠸆𗻠񰇿𕺯򰇴𚻰񀀋󧼀򎫯􄁡贛𧁾􀛿􆂱𿤒􏼑򬄐􄽰󰔁􍿿󠛥􎾾􏃼􋾏󐣺𦤏򏫯𣁞񏜐􉃰񿋼􊽾񽰍󼽯󏤍𘿁𐓽𒾰򀜊􀽡񰀆󲽁𬯳𮿍􏀂𞿡𝤐󎺟񌘖􀻽󐈅􋂯􀈃􂁠򯼉𐁠񰜄𙱀񠢺􄾁񰣒􋾾񰄆􁀏𽇩𛿀𯓭􉼿򿏿𒁀𯬄􏼯򾴀􅿀𠏴􁂐񰠈𓃠񰓻􀀡񐰖𓄑񏰄􏽀𐣻􇿭򟫶􌼠񿟹􀵿🨁􋿏񯘌𑂠񿸀􅁟򿨙𝿏󮸃􎁠𐌅􉃏󐄅􉾠𠜁􏁎󰈊􃼀􀓳𚼠򯜁𑿝򿳸𜂠𿧿􁀏󟿼󿀟򰓻􇁟󰇻󽄒񰣨󾾐󁗭𘃁񰫬𴅏󟸊𒃾򟯆󖃏񮸃󐂾򐔆􈇐𐤅𚀰󀐐𒁰񱤀𘹿񰮼𘀱񟿲𗂿𿻯􅂏󟬅󻾟𠐁􁾰𯫿󾂞􀗸𞽱🻶𐁐𐌄𠿁򀿬𜻑򟐁𐿰🴌𛀿󏗺𡀐𯻻󻃯󮄄􎂎󟬉𚽰򏀄􂺫񍿺􆂞񐀅󼁿򿬃󕿟󀐇􁀟󱛷󺼱󀼋􍂞󰓳􈂱񀃯􍃁򟓻󻂿򟌁􈼀𠟹􇹾񰐂󺼠𯼁􎃰򟼘𜾱𿘎􃷿􀫴􋄌򎻥􊃏򟘁𖀰񯫹􏀠򰟾􁽀𿻻񀾡񡀄𓃏􏨝𮀀򮌐󩻠򰔋󾿰񏛻󼳯􀫥󳺰񀔃󉻀𿿮𦈠򟸆󵆡򐴇𙸎򠠒𨿐𡋫𭄐󰇥󷸠񰓰􋽠򀌀󮄠𱃴􏷠򯃾𦺏񎻢􃁠𰗱􍾀𮴒􃿿򏷼𑽯󿳪𝾁𿼈󅀯򯇳􃻯򍰂󵂎񟋽􋸰𠯯󼾀򐛶𔼀󏟷𔀏򿯽𐂮򮋰􄁿𰣮􂇁𡀋􈀁򐧶􁁰򁀁𭃾𡻲𔂰򠌆𐀿􀰅𖀯񰋳􃁿󠬃𣾟򰣷􃀐􀗼𑼀񀓮􏀏󏛰𓂰򰋾𒂀𰃿􎿠񏧼􋂀𐌅𡿰򮟻􇃟񮼌𝽰񏠛􊿫󀸎𑼰򠯿𔿐񀌅𘼿󿫼􍿀🰄𞀏񿻾𔂁򿧹𘃠񠋿𡃎󯰑𚁠򟓴􌀀𰈅􆿯󏿼􍿠񐘈𙴐𰟹𔁐򏤁𚼮򟜉𙂮𮟰􏻐𐯝󹺐🠌󿾯񿳽𔿏􏈉􍻏󠟾󰅐񐧿𚺮񁇴𑅀򮼏𜄟񯓻􌾟򿫶􍂏򰔀𙿐𐗽𢀿򽜈𒁿򮬔􎁑𿪩𐽀󞫾􌿟󀃷󱻰򍧠􍽞񟴉󓿀񎸅󭃯𿷮𗁏𐇽𗿀񯿷􁾐󯏫􍺠򞬃𕿠򏳼𔂏丽􊀰🴄􋴏󯼉𠄾󀫝𨆑񟛥𐾑򭐌􈿏𮯱􆵮󾌂􅼰񟇬􈷟򟯿𓁰񿟪󲵐񿳷󺁠󏀕􀾯󮻶󼶏󯼁𓾏򠔇𝀁𠴎𝾿򐗹𗳏򐈃􁄐􀟺𡿟󐗯𥀐􀀇𞂠񏯳􌼰𐋻􀿀🿽􂀐򀫾𝼮􀸎􌅱𱀌􎶫𢈀􈂟󻳻🅡􀄉󽹾􏳢􅽮󠀄󗵏🟺􅻁򏫡􌂰󰇱􄀐󞬎􆾰򣌄󵺠󏣐󝹿󌿯󅻐񐟰󸄰𰐁􏃯󰜈󿁏󽤐𔾮򿿺􇿠񿔀􂾯򏛿􎀐𿼉𕅐򯯿𝻏򏤀𧁿򀴍􇀯񐈀𠀐󯄇𑻰󐜃􆿠񎸁􎂏󰗱􆾯󏯾󫀰񀋺𛂟􎜟󝂟🄊𖾎򿷻􊾀𠌆􎁏𿬃􎾰󀀂𜽠񰀀􄿰𠃿􍀐񐘎𤁀𐄀􋾟򡄎𓿿󿓲𔁟񰀊𘃁𐚼𝸁񑐗󃀡򟟱𖿯󰃽􊀀𐄇𑀟􏴆𓀐񀀄𑀀񐃵􁿯󞠏􅀀񀌃𞀰𐐇𑁿󯿽𕿀刁𒀠𯻹𓀯򯰁𑁀𐀀𑾿􏨃𑁟􏠀𢃯󀜆𒼏󀇾𒾰𠛼􎁐𰀃𕿯񟠀􈀏󀃾𖄯򠨆􉁀𯬄𖂠𰰃𖿠󰄃􎿏󰇾􌾿󟸆􈀟򠃻𑀐𰀋􌁐𐈈𞃀📻𗀯𰐆􊼟􀈁𗾰𐃷􌾟󐈃𓿯񯻻𑀐𐀃𑁿󀧼𖁡🠁𢂯󰴀􊾑񿔍󻁝󟿺􇺀񀄆􍽏򎗽􄿿󀀂􈾠𰓳𔿐񡓿󶿡󰔃􍾟򯫻􊀿𿛷𓾰񀣼􄀿򠋺𘁯󐀋𓽁𿧙𡿠􀴒󢁁𰘇􎆐񀇿𒀿򯯯𒽯򿗿􏁞􏨌􏀰񠃿􆿟𰀊𖾮􀐂𡃟򰈏􌄠񿬋𗾟򠣸􎻏󿘌􉽀𰀅􆿀򐀉𕁏򀄏𖀠񾳽𤁾񀧼􈿀񏧰𖁯􀃷𑁰񏷼􆁯򀘅𓁠񀀐𚻠󡃺𒂯򁘅󐿰𰜃􋾐🷼𑿿󰃸𐀠𐓺𑿏󠈀􋁏􀀐𞂯򐨏𘁰𠣽𠀮􁀂􇽱򰄃𑿏󠜂􍼟򿿽𓾐𐏺􍀀񀀇𓃏󿼉𗾿󯻻𛀏󀟽󺿐򿴂􆿿񿴇𐽿󰓼𕾟𮷾􍿰񐀅𕂠򠔋𖁀􀀊𘁐𐌇􃾰񠳶𤂏򏸅𑾿󰯸􂄏򿤄􎀟󀀈𜂐򠋫𝽠󟸆󨃑񠄈􃾁𾳻􅀯񯯱􍁠󟟭􋾟𐛺𛀏𠀚𣂰񑇲𘁟򐷶󪄰񡀇𐽰𐠌󸁀𠇻􍻟􏼈𑾿򁇷𑿏󰀀𐿠񰳨𔾠񀠆󕁰𐴁􇿿򏨊󻿟󀇶􊹠𿟻􍻿񿗾󾀀񐃺􈀯󿤈𗁏󀏸𝃠򰳾􋾠𰄁𐀰𰃿𕿏󯻶􌿠𐀉􉿰𰃻􌃯󁈎𕀰񿰃𢁿󰌅􆿿󠘁𕾿򠟾𔿏󠔋􋾰򀐍􏾐򐃭󲂿𽜛󿅐𿐄𪇮򱈒𔁠񀌃𕁀𐀉𕀯󠇼𑀏󯰂𔀰񠀁𒾠􀫈􊽿󠧾򟀀񟧿􏾰🸅𘁀𿴃􊾀𰄄􉁏􏸁𖀏􀀊𘼠󯷻𜿀򠐋󖾐󿗹󲿟򟿼􍀟񯨀𐿐񏻻􌿿񏠁𑁀񐀉𙁰񠜈𤀠򟨉𛿟򟸁𘃠򏷷􏿯􀃰𐁰򯨀􅁏𰔁􎀯󠀗𨿰򁧢􏁠󑔃󞻰󐳱", 2.659428026e-02f)
DB(p3b1, 40, U"򖹒񢇈𝂢𡧏𙄃򓇵󘐟󏰞񄄄𮃼􁻐񽴀􄾟󏌂􉽏󟏵", 7.660570107e-03f)
DB(p3w2, 320, U"󿟰𐋾򂀐򠑗𒀯򥫾󾿍刁𒷰𠓺󷀐𝣒𐀲񌨀􏈍򏰈󇇰񠇑𒀀󞰔𕀎󑜃􋻭񏸀􀸏􀣑𒀀𞗼𐿰󌿽𐁬񟻰󺀿󠃮𥿯󢐙􎀂𡃾􃯠򐈀󗁀🠍􀾐𮳻􍀬񌓸􏽹󯨁󟼰𠀣񍀟󭻻𒀍򞋿𑻴󿴁􇒏􏏁񧁀𽑗𗀑񑸃􏁑򠗸􁸐񰀒󴁯􌛫𒀞𿄀𑅞񰃿𙸯󿿲𧺐񡃸󫁮񞐂𒾭󯜃󻺿񐌂𬀠󀯣􊀢񯨇𕻐𐀀􌿿󿗳𪽟󴿿𣁳𐓿􏂯刎󽆀񀏟𨂀񠣼𒿿󏜆𔱝󐠁󵽟󿼣𕿰𐈈􌁮󟤀𑿀񠃿񸾟󠌁􎁑򑰞𔿠񁏼𗇰񠄀𔂀🜓𞿠𐬊􉁰𠈀􏼟򯻻", 1.423119842e-02f)
DB(p3b2, 8, U"󴲯򰆁򞿟󀀀", 3.935833850e-03f)
inline void p3Raw(const float *fp, float *z) {
alignas(32) float a[64], b[40];
std::copy_n(p3b0, 64, a);
std::copy_n(p3b1, 40, b);
std::copy_n(p3b2, 8, z);
gemvAdd<56, 64, false>(fp, p3w0, a);
gemvAdd<64, 40, true>(a, p3w1, b);
gemvAdd<40, 8, true>(b, p3w2, z);
}
inline double p3Price(const float *fp, int phase) {
alignas(32) float z[8];
p3Raw(fp, z);
if (phase == 6)
return z[0];
auto prob = [](float a) { return 1. / (1. + 6. * std::exp(-clip(a, -19., 15.))); };
double x = prob(z[0]) - 1.22 * prob(z[1]), y = prob(z[4]) - 1.22 * prob(z[5]);
return 240. * (.36 * x + .34 * y + .30 * std::min(x, y)) - 17. * (.50 * z[2] + .50 * z[6]) -
12. * std::max(0., .5 * (z[3] + z[7])) - (phase ? .30 : .70);
}
inline double p3Price(const P3Row &f, int phase) {
float g[56]{};
std::copy_n(f.data(), 54, g);
return p3Price(g, phase);
}
inline int p3Select(const P3Row *rows, const bool *legal, int n, int phase) {
int choice = 0;
double best = 0.;
for (int i = 1; i < n; ++i)
if (legal[i]) {
double z = p3Price(rows[i], phase);
if (z > best) {
best = z;
choice = i;
}
}
return choice;
}
constexpr double weights[16] = {0.27420254, 0.89626686, 2.2117297,  2.0028413, 0.61973035, 0.12,
0.56286913, 1.2484025,  0.38684874, 1.664081,  1.0261094,  0.26788347,
1.3407868,  1.202644,   0.93280093, 1.5775758};
inline V support(const Frame &s, int runner, V q, int t) {
int mate = 1 - runner;
double side = q.y < 3960 ? 1. : (q.y > 4040 ? -1. : (s.p[runner].p.y < 4000 ? -1. : 1.));
V best;
double value = -1e18;
for (double x : {q.x + 1100., q.x + 2500., q.x + 4000., 10700., 11200.})
for (double lateral : {-1400., -650., 0., 800., 1650.}) {
V target = {clip(x, 3800, 11200), 4000. + side * lateral};
double sep = norm(target - q);
V ray = target - q;
double openness = 3000, unmarked = 3000;
for (int i = 2; i < 4; ++i) {
V def = s.p[i].p + s.p[i].v * tab.drift[std::min(t, 10)];
double at =
clip(((def - q).x * ray.x + (def - q).y * ray.y) / std::max(1., sq(ray)), 0.08, 0.95);
openness = std::min(openness, norm(def - (q + ray * at)));
unmarked = std::min(unmarked, norm(target - def));
}
double arrival = norm(target - q) / 650.;
int horizon = std::clamp(int(t + arrival + .5), 1, H);
double attainable = norm(target - s.p[runner].p - s.p[runner].v * tab.drift[horizon]) -
tab.radius[horizon] - 460.;
V enemy[2];
for (int i = 0; i < 2; ++i)
enemy[i] = s.p[i + 2].p + s.p[i + 2].v * tab.drift[std::min(t, 12)];
int chase = sq(enemy[0] - q) < sq(enemy[1] - q) ? 0 : 1;
enemy[chase] = enemy[chase] + limited(q - enemy[chase], tab.radius[std::min(t, 12)] * .65);
double lane = 4000, shot = 4000;
for (V def : enemy) {
double at =
clip(((def - q).x * ray.x + (def - q).y * ray.y) / std::max(1., sq(ray)), .05, 1.);
lane = std::min(lane, norm(def - (q + ray * at)) - 12. * at * at * arrival * arrival);
V targetGoal = {12230., def.y > 4000 ? 3060. : 4940.};
V jump = targetGoal - target;
double along = clip(
((def - target).x * jump.x + (def - target).y * jump.y) / std::max(1., sq(jump)), 0., 1.);
shot = std::min(shot, norm(def - (target + jump * along)));
}
double d = norm(target - s.p[runner].p - s.p[runner].v * 5.);
double score = weights[7] * .00066 * target.x + weights[8] * .00065 * std::min(openness, 1800.) +
weights[9] * .00045 * std::min(unmarked, 2200.) - weights[10] * .00024 * d -
weights[11] * .00060 * std::abs(sep - 2850.) +
weights[12] * .00044 * side * (target.y - 4000.) -
.0013 * std::max(0., 1500. - norm(target - s.p[mate].p)) +
weights[13] * .00049 * clip(lane, -1100, 1900) +
weights[14] * .00039 * std::min(1500., shot) -
weights[15] * .00035 * std::max(0., attainable);
if (score > value) {
value = score;
best = target;
}
}
return best;
}
inline V supportDrive(const Frame &s, int runner, V receive, int time) {
auto &p = s.p[runner];
V q = support(s, runner, receive, time);
double deficit = receive.x - p.p.x;
if (deficit > 1700)
q.x = std::max(q.x, std::min(11170., receive.x + 1700. + .17 * deficit));
int k = std::clamp(int(3. + norm(q - p.p) / 410.), 4, 15);
return limited((q - p.p - p.v * tab.drift[k]) * (1. / tab.act[k]), 40.);
}
struct Stopping {
int travel[601]{}, allowed[2401]{};
Stopping() {
for (int v = 1; v <= 600; ++v) {
int s = 0, next = v;
while (next > 0) {
s += next;
next = next * 9 / 10 - 38;
}
travel[v] = s;
}
int v = 0;
for (int gap = 0; gap <= 2400; ++gap) {
while (v < 600 && travel[v + 1] <= gap)
++v;
allowed[gap] = v;
}
}
int cap(double room) const { return room > 2400 ? 600 : allowed[std::clamp(int(room), 0, 2400)]; }
};
const Stopping stopTable;
inline V corridor(const Player &p, V a) {
double left = 340., right = 11655.;
double sideRoom = std::min(p.p.y, 8000. - p.p.y);
if (sideRoom < 1550)
right = std::min(right, 12000. - (1535. - sideRoom));
double endGap = std::min(p.p.x, 12000. - p.p.x);
double near = std::max(1040., 1540. - endGap), far = 8000. - near;
double axLo = -stopTable.cap(p.p.x - left) - p.v.x, axHi = stopTable.cap(right - p.p.x) - p.v.x;
double ayLo = -stopTable.cap(p.p.y - near) - p.v.y, ayHi = stopTable.cap(far - p.p.y) - p.v.y;
V desired = {clip(a.x, axLo, axHi), clip(a.y, ayLo, ayHi)};
if (sq(desired) > 1600 && (desired.y != a.y || desired.x != a.x)) {
if (desired.y != a.y && desired.x == a.x) {
desired.y = clip(desired.y, -40, 40);
double cap = std::sqrt(std::max(0., 1600. - desired.y * desired.y));
desired.x = clip(desired.x, -cap, cap);
} else if (desired.x != a.x && desired.y == a.y) {
desired.x = clip(desired.x, -40, 40);
double cap = std::sqrt(std::max(0., 1600. - desired.x * desired.x));
desired.y = clip(desired.y, -cap, cap);
}
}
return limited(desired, 40.);
}
struct FirstControl {
int who = -1, steps = 0;
V take, run;
};
inline double insideField(V p) {
return std::min({p.x, 12000. - p.x, p.y, 8000. - p.y,
(std::min(p.x, 12000. - p.x) + std::min(p.y, 8000. - p.y) - 1000.) * .70710678});
}
inline bool controlWitness(const Frame &s, const Path &path, const FirstControl &choice) {
if (choice.who < 0 || choice.steps < 1 || choice.steps > 12)
return false;
Player p[2] = {s.p[0], s.p[1]};
Ball ball = s.b;
int who = choice.who;
if (available(s.p[2], ball) || available(s.p[3], ball))
return false;
for (int t = 1; t <= choice.steps; ++t) {
V raw = ball.pos() + V{double(ball.vx), double(ball.vy)};
if (advance(ball))
return false;
for (int i = 0; i < 2; ++i) {
auto &a = p[i];
a.v = a.v + (i == who ? choice.take : choice.run);
a.p = a.p + a.v;
a.v = {double(int(a.v.x) * 9 / 10), double(int(a.v.y) * 9 / 10)};
if (insideField(a.p) < 302.)
return false;
if (sq(a.p - raw) < 450. * 450.) {
if (i != who || t != choice.steps || insideField(raw) < 152.)
return false;
int dx = int(raw.x - a.p.x), dy = int(raw.y - a.p.y), d = int(exactRoot(dx * dx + dy * dy));
if (!d)
return false;
int pen = 451 - d;
ball.x = int(raw.x) + pen * dx / d;
ball.y = int(raw.y) + pen * dy / d;
if (insideField(ball.pos()) < 152.)
return false;
}
}
if (norm(p[0].p - p[1].p) < 602.)
return false;
double radius = 41. * tab.act[t] + 14.15 * (t - tab.drift[t]) + 1.;
for (int j = 2; j < 4; ++j) {
V c = path.center[j][t];
if (insideField(c) < 301. + radius)
return false;
if (norm(c - raw) <= radius + 451. ||
norm(c - ball.pos()) <= radius + (s.p[j].cd > t ? 451. : 501.))
return false;
for (auto a : p)
if (norm(c - a.p) <= radius + 601.)
return false;
}
if (norm(path.center[2][t] - path.center[3][t]) <= 2 * radius + 601.)
return false;
}
return s.p[who].cd <= choice.steps && sq(p[who].p - ball.pos()) <= 499. * 499.;
}
inline V outlet(const Frame &s, V q, int who, int t, int action) {
int runner = 1 - who;
auto p = s.p[runner];
double side = q.y < 4000 ? 1. : -1.;
if (action == 0)
return roundedAccel(supportDrive(s, runner, q, t));
double x = q.x + (action == 3 ? 900. : (action == 2 ? 3050. : 2150.)),
y = 4000. + side * (action == 3 ? -1100. : (action == 2 ? 1650. : 760.));
if (action == 4) {
x = std::max(q.x + 1300., p.p.x + 2300.);
y = clip(p.p.y + p.v.y * 4., 2150., 5850.);
}
return roundedAccel(corridor(p, positionAccel(p, {clip(x, 1600., 11050.), y})));
}
inline FirstControl firstControl(const Frame &s, const Path &path, Memory &m) {
if (m.proofUntil > s.t && m.proofWho >= 0) {
auto v = m.proofTake, u = m.proofRun;
if (m.proofFlip != s.flip) {
v.y = -v.y;
u.y = -u.y;
}
FirstControl old{m.proofWho, m.proofUntil - s.t, v, u};
if (controlWitness(s, path, old))
return old;
}
if (available(s.p[2], s.b) || available(s.p[3], s.b))
return {};
Ball ball = s.b;
for (int t = 1; t <= 12; ++t) {
if (advance(ball))
break;
V q = ball.pos();
for (int who = 0; who < 2; ++who) {
if (s.p[who].cd > t)
continue;
V center = path.center[who][t];
if (norm(center - q) > 492. + tab.radius[t])
continue;
V relative = unit(center - q);
if (sq(relative) < .4)
relative = {-1., 0.};
V tangent = {-relative.y, relative.x};
V runner = outlet(s, q, who, t, 0);
for (double spread : {0., -.64, .64, -1.45, 1.45}) {
V target = q + unit(relative + tangent * spread) * 474.;
V take = roundedAccel(limited((target - center) * (1. / tab.act[t]), 40.));
FirstControl result{who, t, take, runner};
if (!controlWitness(s, path, result))
continue;
P3Row rows[5];
bool possible[5] = {true};
V moves[5];
moves[0] = runner;
for (int k = 0; k < 5; ++k) {
moves[k] = k ? outlet(s, q, who, t, k) : runner;
auto v = result;
v.run = moves[k];
possible[k] = !k || controlWitness(s, path, v);
rows[k] = p3Features(s, who, t, q, take, moves[k], k, 1);
}
int sel = p3Select(rows, possible, 5, 1);
result.run = moves[sel];
return result;
}
}
}
return {};
}
struct TensorBytes {
const char32_t *src;
unsigned word = 0, bits = 0;
unsigned byte() {
if (bits < 8) {
unsigned c = unsigned(*src++), d = c - 0x5200u;
unsigned n = c >= 65536 ? c - 65536 : ((d / 2) << 16) | 65534u | (d & 1u);
word = (word << 20) | n;
bits += 20;
}
bits -= 8;
return (word >> bits) & 255u;
}
float real() {
unsigned u = 0;
for (int i = 0; i < 4; i++)
u |= byte() << (8 * i);
float r;
std::memcpy(&r, &u, 4);
return r;
}
};
template <int A, int B> struct Tensor {
alignas(32) float w[A * B], b[B];
explicit Tensor(const char32_t *src) {
TensorBytes r{src};
float sc[B];
for (float &v : b)
v = r.real();
for (float &v : sc)
v = r.real();
for (int i = 0; i < A; i++)
for (int j = 0; j < B; j++) {
int v = r.byte();
w[i * B + j] = (v < 128 ? v : v - 256) * sc[j];
}
}
template <bool R> inline void run(const float *x, float *y) const {
std::copy_n(b, B, y);
gemvAdd<A, B, R>(x, w, y);
}
};
namespace field {
constexpr int width = 42;
double param[width] = {0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.,
0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0., 0.};
struct Trace {
static constexpr int L = 41;
V q[L];
int n = 0, end = 0;
int eta[4]{};
double miss[4]{};
int closest[4]{};
explicit Trace(const Frame &s) {
soccer::i64 x = s.b.x, y = s.b.y, vx = s.b.vx, vy = s.b.vy;
static const soccer::Config cfg;
static const auto walls = []() {
std::array<soccer::Wall, 8> w{};
soccer::make_walls(soccer::Config(), w.data());
return w;
}();
for (int j = 0; j < 4; ++j) {
eta[j] = 60;
miss[j] = 1e8;
}
for (int t = 0; t < L; ++t) {
if (t) {
x += vx;
y += vy;
if (y >= 3000 && y <= 5000 && (x < 0 || x > 12000))
end = x < 0 ? -1 : 1;
if (!end)
soccer::wall_collide(walls.data(), 8, 3000, 5000, true, 150, 4, 5, x, y, vx, vy);
vx = vx * 97 / 100;
vy = vy * 97 / 100;
}
q[t] = {double(x), double(y)};
n = t;
for (int j = 0; j < 4; ++j) {
const auto &p = s.p[j];
V c = p.p + p.v * tab.drift[t];
double rad = tab.radius[t], d = norm(q[t] - c);
double err = d - rad - (end ? 438. : 490.);
if (end)
err = std::max(err, std::max(300. - q[t].x, q[t].x - 11700.) - 442.);
if (p.cd <= t && eta[j] == 60) {
if (err < miss[j]) {
miss[j] = err;
closest[j] = t;
}
if (err <= 0.)
eta[j] = t;
}
}
if (end)
break;
}
}
};
inline V drive(const Player &p, V q, int t, double offset = 0.) {
t = std::clamp(t, 1, 40);
V c = p.p + p.v * tab.drift[t];
return limited((q - c + unit(c - q) * offset) * (1. / tab.act[t]), 40.);
}
}
namespace bastion {
constexpr int modes = 24, F = 80;
static int selector = 0;
static std::array<float, F> lastFeatures{};
static int decisionTick = -1;
struct Lane {
double depth, spread, swing, lead;
int front, back, intervene;
};
constexpr Lane scheme[modes] = {
{310, 500, .00, 0, 0, 0, 0},    {320, 500, .22, 0, 0, 0, 1},    {420, 520, .65, 0, 0, 0, 1},
{350, 380, 1.05, 0, 0, 0, 2},   {420, 510, .90, 1550, 1, 0, 1}, {310, 480, 1., 600, 2, 0, 1},
{540, 530, .9, 900, 3, 0, 1},   {380, 510, .75, 2300, 4, 0, 1}, {610, 390, .80, 1800, 5, 0, 1},
{410, 570, .80, 1000, 6, 0, 1}, {530, 500, 1.0, 800, 7, 0, 1},  {850, 540, 1., 1750, 8, 0, 2},
{340, 490, .90, 1300, 2, 4, 2}, {610, 500, .60, 1800, 3, 2, 1}, {400, 490, 1., 1500, 5, 3, 1},
{900, 480, .7, 1900, 4, 2, 2},  {350, 490, .70, 1550, 6, 1, 1}, {320, 520, .30, 1000, 0, 0, 2},
{1250, 425, 1., 600, 0, 0, 1},  {410, 550, .95, 2500, 7, 4, 2}, {320, 500, .2, 0, 9, 9, 2},
{560, 510, .55, 700, 10, 0, 2}, {400, 500, .7, 1350, 11, 0, 2}, {370, 490, .6, 1900, 12, 0, 2}};
inline V fast(const Player &p, V q, int horizon, bool crash) {
if (crash)
q.x = std::min(q.x, 300.) - 220.;
int h = std::clamp(horizon, 2, 24);
V v = p.v;
V c = p.p + v * tab.drift[h];
return limited((q - c) * (1. / tab.act[h]), 40.);
}
struct Situation {
const Frame &s;
field::Trace ray;
int opp, dt, near, lo;
V hit, off, body;
double side;
explicit Situation(const Frame &f) : s(f), ray(s) {
opp = ray.eta[2] < ray.eta[3] || (ray.eta[2] == ray.eta[3] && ray.miss[2] < ray.miss[3]) ? 2 : 3;
dt = std::min(ray.n, ray.eta[opp]);
hit = ray.q[dt];
const auto &op = s.p[opp];
auto free = s.p[5 - opp];
V c = op.p + op.v * tab.drift[dt];
body = hit + unit(c - hit) * 420.;
int k = std::clamp(dt + 7, 1, 32);
off = free.p + free.v * tab.drift[k];
off.x = clip(off.x, 300., 11700.);
off.y = clip(off.y, 300., 7700.);
double cost[2];
for (int i = 0; i < 2; ++i) {
auto &p = s.p[i];
cost[i] = .65 * norm(p.p + p.v * 4. - hit) - .32 * p.p.x + 22 * std::min(42, ray.eta[i]);
}
near = cost[0] <= cost[1] ? 0 : 1;
lo = s.p[0].p.y + 2 * s.p[0].v.y <= s.p[1].p.y + 2 * s.p[1].v.y ? 0 : 1;
side = hit.y < 4000 ? -1. : 1.;
}
std::array<float, F> features() const {
std::array<float, F> f{};
int i = 0;
auto add = [&](double v) {
if (i < F)
f[i++] = float(clip(v, -3., 3.));
};
add(s.b.x / 6000. - 1);
add((s.b.y - 4000.) / 3500.);
add(s.b.vx / 780.);
add(s.b.vy / 780.);
add(s.age / 45.);
add(s.t / 1200.);
add(dt / 24.);
add(near);
add(s.b.vx * s.b.vx + s.b.vy * s.b.vy > 440000.);
add((hit.x - s.b.x) / 4200.);
add((hit.y - s.b.y) / 3300.);
add(off.x / 6000. - 1.);
add((off.y - 4000.) / 3500.);
add(norm(off - hit) / 6800.);
add(ray.end);
add(ray.n / 40.);
add(opp - 2);
for (int j : {near, 1 - near, opp, 5 - opp}) {
auto &m = s.p[j];
add(m.p.x / 6000. - 1);
add((m.p.y - 4000.) / 3500.);
add(m.v.x / 355.);
add(m.v.y / 355.);
add(m.cd / 5.);
add(ray.eta[j] / 36.);
add(ray.miss[j] / 3000.);
add((m.p.x - hit.x) / 4400.);
add((m.p.y - hit.y) / 3600.);
add(norm(m.p - s.b.pos()) / 6800.);
}
for (int j = 0; j < 2; ++j) {
add(s.acc[j].x / 40.);
add(s.acc[j].y / 40.);
add(s.press[j]);
}
for (int j = 0; j < 16; ++j)
add(s.fingerprint[j]);
return f;
}
V intercept(int j, bool bodyFirst) const {
int t = ray.eta[j] <= ray.n ? ray.eta[j] : ray.closest[j];
t = std::max(1, t);
V q = ray.q[t];
return field::drive(s.p[j], q, t, bodyFirst ? 60. : 420.);
}
Team action(int m) const {
const auto &st = scheme[m];
Team team;
const auto &carrier = s.p[opp], &runner = s.p[5 - opp];
V goal{0., 4000.}, ahead = unit(goal - hit), line = unit(off - hit);
for (int j = 0; j < 2; ++j) {
const auto &p = s.p[j];
bool front = j == near;
int job = front ? st.front : st.back;
double sign = j == lo ? -1. : 1.;
double depth = st.depth + (front ? st.lead : 0.);
double angle = clip(depth / std::max(500., hit.x), 0., 1.);
V post{depth,
clip(4000. + (hit.y - 4000.) * angle * st.swing + sign * st.spread * (1. - .65 * angle),
2450., 5550.)};
bool urgent = false;
bool lineShot = ray.end == -1 && ray.n <= dt + 2;
if (st.intervene && (lineShot || (ray.eta[j] <= dt + (st.intervene == 2 ? 2 : 0) &&
ray.eta[j] <= ray.n && ray.eta[j] <= 21))) {
auto a = intercept(j, lineShot);
assign(team.a[j], a);
continue;
}
V q = post;
int h = std::clamp(int(3. + norm(q - p.p) / 530.), 3, 13);
if (job == 1) {
q.x = clip(hit.x * .26, 420., 3200.);
q.y = 4000. + (hit.y - 4000.) * clip(q.x / std::max(500., hit.x), 0., 1.);
h = 7;
}
if (job == 2) {
q = body + ahead * 370.;
h = std::clamp(dt + 1, 3, 14);
urgent = true;
}
if (job == 3) {
q = off + unit(goal - off) * 420.;
h = std::clamp(dt + 4, 4, 16);
}
if (job == 4) {
q = body + line * 615.;
h = std::clamp(dt + 1, 3, 17);
urgent = true;
}
if (job == 5) {
q = off * .58 + hit * .42 + ahead * 680.;
h = 7;
}
if (job == 6) {
q = hit + ahead * (hit.x > 6500. ? 2050. : 1150.);
h = 7;
}
if (job == 7) {
q = runner.p + runner.v * 4. + unit(hit - runner.p) * 450.;
h = 6;
}
if (job == 8) {
q = hit + line * 950. + ahead * 760.;
h = 6;
}
if (job == 9) {
q = {310., 4000. + sign * 495.};
h = 6;
if (hit.x < 2100 && std::abs(hit.y - q.y) < 680.) {
q = body + ahead * 230.;
h = 3;
}
}
if (job == 10) {
q = body + unit(carrier.p - hit) * 400.;
h = std::clamp(dt, 2, 14);
}
if (job == 11) {
q = hit + ahead * 360.;
if (s.age < 10 && hit.x > 5000.)
q = {6300., s.b.y + side * 270.};
h = 6;
}
if (job == 12) {
q = hit + ahead * 600.;
if (s.age < 16 && s.b.x > 6000.)
q = {3500., 4000. - side * 1600.};
h = 5;
}
V a = fast(p, q, h, job == 0 && depth <= 350);
if (urgent && dt < 3)
a = unit(q - p.p - p.v * 2.) * 40.;
assign(team.a[j], a);
}
return team;
}
};
inline Team defend(const Frame &s) {
Situation state(s);
lastFeatures = state.features();
decisionTick = s.t;
return state.action(selector);
}
}
namespace coverage {
constexpr int groups = 18, horizon = 34, maxActions = 21;
struct Flight {
V q[horizon + 1];
int last = 0, first = 1;
bool shot = false;
double weight = 0;
};
struct Set {
Flight path[groups];
int size = 0;
};
struct Action {
V a{};
double value[groups]{};
};
inline double sigmoidGap(double z) {
return .5 - .5 * z / std::sqrt(1. + z * z);
}
inline Team plan(const Frame &s, const Set &set, const Team &prior, const double *x, int fixedWho = -1,
V fixedAct = {}) {
if (!set.size) {
Team o = prior;
if (fixedWho >= 0)
assign(o.a[fixedWho], limited(fixedAct, 40.));
return o;
}
Action candidates[2][maxActions]{};
int count[2]{};
for (int j = 0; j < 2; ++j) {
auto &opts = candidates[j];
int &n = count[j];
const auto &p = s.p[j];
auto add = [&](V v) {
v = limited(v, 40.);
for (int i = 0; i < n; ++i)
if (sq(opts[i].a - v) < 20.)
return;
if (n < maxActions)
opts[n++].a = v;
};
if (j == fixedWho) {
add(fixedAct);
} else {
add({double(prior.a[j].ax), double(prior.a[j].ay)});
add({});
for (int m = 0; m < set.size; ++m) {
auto &f = set.path[m];
double best = 1e30;
int pick = f.first;
for (int k = f.first; k <= f.last; ++k) {
double d = norm(f.q[k] - p.p - p.v * tab.drift[k]) - tab.radius[k] - 470.;
double price = std::max(0., d) + (21. + 14. * x[0]) * k + .08 * std::max(0., d + 250.);
if (price < best) {
best = price;
pick = k;
}
}
if (f.first <= f.last)
add(field::drive(p, f.q[pick], pick, f.shot ? 90. + 90. * x[1] : 320. + 150. * x[2]));
}
for (int dir = 0; dir < 8 && n < maxActions; dir++)
add(tab.dir[dir * 16] * 40.);
}
int commit = std::clamp(int(5. + 2.6 * x[3]), 2, 10);
for (int k = 1; k <= horizon; ++k) {
int c = std::min(k, commit);
double first = tab.act[k] - tab.act[k - c];
double radius = tab.radius[k - c] * clip(.72 + .26 * x[4], .26, 1.05);
double discount = 1. / (1. + k * std::max(.008, .035 + .025 * x[5]));
V coast = p.p + p.v * tab.drift[k];
V pre[maxActions];
for (int i = 0; i < n; ++i) {
V z = coast + opts[i].a * first;
pre[i] = {clip(z.x, 300., 11700.), clip(z.y, 300., 7700.)};
}
for (int m = 0; m < set.size; ++m) {
auto &f = set.path[m];
if (k < f.first || k > f.last)
continue;
double reach = radius + ((p.cd > k || f.q[k].x < 0.) ? 445. : 492.);
double width = std::max(100., 245. + 105. * x[6]) + (5. + 4. * x[7]) * k;
for (int i = 0; i < n; ++i) {
double miss = norm(pre[i] - f.q[k]) - reach;
if (f.q[k].x < 300.)
miss = std::max(miss, 300. - f.q[k].x - 445.);
double u = sigmoidGap(miss / width) * discount;
opts[i].value[m] = std::max(opts[i].value[m], u);
}
}
}
}
double most = -1e30;
int best[2]{};
double mass = 0;
for (int m = 0; m < set.size; ++m)
mass += set.path[m].weight;
for (int i = 0; i < count[0]; ++i)
for (int j = 0; j < count[1]; ++j) {
double total = 0, worst = 1e8, spread = 0.;
for (int m = 0; m < set.size; ++m) {
double a = candidates[0][i].value[m], b = candidates[1][j].value[m];
double c = std::max(a, b) + (.13 + .12 * x[8]) * std::min(a, b);
total += set.path[m].weight * c;
if (set.path[m].shot && set.path[m].weight > .012 * mass) {
worst = std::min(worst, c);
spread += set.path[m].weight * std::max(0., .31 - c);
}
}
double cost = 0;
for (int p = 0; p < 2; p++) {
auto a = candidates[p][p ? j : i].a;
auto b = candidates[p][0].a;
cost += std::max(0., .022 + .021 * x[9]) * sq(a - b) / 6400.;
}
double u = total / std::max(.0001, mass) + ((worst < 1e6) ? (.23 + .21 * x[10]) * worst : 0.) -
.3 * spread / std::max(.0001, mass) - cost;
if (u > most) {
most = u;
best[0] = i;
best[1] = j;
}
}
Team out;
for (int j = 0; j < 2; ++j) {
if (j == fixedWho)
assign(out.a[j], limited(fixedAct, 40.));
else {
double mix = clip(.89 + .32 * x[11], 0., 1.);
assign(out.a[j], candidates[j][best[j]].a * mix + candidates[j][0].a * (1. - mix));
}
}
return out;
}
}
namespace fan {
inline Catch opponentFlight(const Frame &s, const Path &path, int fixed = -1) {
Ball b = s.b;
Catch best;
for (int k = 1; k <= H; ++k) {
int end = advance(b);
if (end != 0)
break;
for (int i = 0; i < 2; ++i) {
if ((fixed >= 0 && i != fixed) || k < s.p[i].cd)
continue;
double d = norm(b.pos() - path.center[i][k]) - tab.radius[k] - 485;
if (d < best.error)
best = {i, k, b.pos(), d};
}
if (best.error <= -8)
break;
}
if (best.who < 0) {
int i = fixed >= 0 ? fixed : (kickDistance(s.p[0], s.b) < kickDistance(s.p[1], s.b) ? 0 : 1);
best = {i, 3, s.b.pos(), 1e6};
}
return best;
}
constexpr int releaseDim = 60;
using ReleaseRow = std::array<float, releaseDim>;
struct Spread {
int x, y, drive;
};
constexpr Spread releaseProfiles[] = {
{116, 154, 0}, {157, 761, 0}, {33, 167, 0},  {40, 196, 1},  {24, 711, 2},  {40, 148, 1},  {128, 699, 0},
{136, 736, 2}, {36, 680, 2},  {120, 745, 0}, {146, 226, 1}, {58, 752, 0},  {145, 650, 0}, {33, 733, 0},
{28, 169, 1},  {30, 187, 0},  {57, 730, 0},  {91, 588, 0},  {15, 717, 0},  {196, 603, 1}, {47, 146, 2},
{58, 756, 2},  {169, 668, 0}, {191, 730, 2}, {132, 111, 0}, {33, 138, 0},  {53, 634, 2},  {195, 749, 0},
{140, 131, 1}, {167, 746, 0}, {49, 163, 2},  {151, 243, 0}, {45, 555, 0},  {83, 737, 1},  {25, 167, 2},
{215, 614, 0}, {128, 778, 2}, {16, 140, 0},  {12, 193, 1},  {28, 170, 0},  {38, 234, 2},  {18, 245, 0},
{67, 174, 2},  {75, 218, 1},  {95, 150, 0},  {90, 245, 0},  {129, 186, 0}, {148, 696, 0}, {106, 775, 0},
{18, 770, 0},  {106, 588, 2}, {172, 713, 0}, {3, 195, 2},   {26, 287, 0}};
struct CandidateKick {
Kick k;
Catch target;
int motor = 0;
ReleaseRow f{};
};
struct OpeningSet {
CandidateKick options[142];
int n = 0;
};
inline bool analyzeKick(const Frame &s, const Path &path, int who, const Shot &shot, Spread k, int side,
CandidateKick &o) {
bool base = k.y == 0;
int sign = side < 0 ? -1 : 1;
Kick impulse = {k.x, side * k.y};
o.k = impulse;
o.motor = k.drive;
Ball b = s.b;
double full = 2000, lag = 2000, actual = 2000, early = 1500, margin = 1200, being = 1500;
int bank = 0;
Catch target{who, 0, s.b.pos(), 0};
if (!base) {
if (!feasibleRelease(s, impulse))
return false;
Frame f = s;
f.b.vx = impulse.x;
f.b.vy = impulse.y;
f.p[who].cd = 6;
target = opponentFlight(f, path, who);
if (target.t >= 29 || target.error > 48 || target.q.x > 11670 ||
std::min(target.q.y, 8000. - target.q.y) < 1010.)
return false;
b = f.b;
for (int n = 1; n <= target.t; ++n) {
int y = b.y + b.vy;
if (y < 150 || y > 7850)
bank = 1;
if (advance(b) != 0)
return false;
enemyGaps(s, path, b.pos(), n, false, full, lag);
if (n <= 4)
early = std::min(early, full);
for (int j = 2; j < 4; ++j) {
int l = std::min(2, n);
V c = path.center[j][n] + s.acc[j - 2] * (tab.act[n] - tab.act[n - l]);
actual = std::min(actual, norm(b.pos() - c) - tab.radius[n - l] - 500.);
}
}
for (int j = 2; j < 4; ++j) {
double gap = norm(target.q - path.center[j][target.t]) - tab.radius[target.t] - 500.;
margin = std::min(margin, gap);
being = std::min(being, norm(target.q - s.p[j].p - s.p[j].v * 3.) - 510.);
}
if (early < -650 || actual < -1550)
return false;
}
o.target = target;
auto &row = o.f;
int i = 0;
auto put = [&](double x) { row[i++] = float(clip(x, -5., 5.)); };
put(base);
put(s.age / 5.);
put((s.b.x - 6000.) / 700.);
put(sign * (s.b.y - 4000.) / 900.);
put(s.b.vx / 280.);
put(sign * s.b.vy / 280.);
for (int j = 0; j < 4; ++j) {
auto p = s.p[j];
put((p.p.x - s.b.x) / (j < 2 ? 2300. : 2700.));
put(sign * (p.p.y - s.b.y) / 1400.);
put(p.v.x / 300.);
put(sign * p.v.y / 300.);
}
for (int j = 0; j < 2; ++j) {
put(s.acc[j].x / 40.);
put(sign * s.acc[j].y / 40.);
put(s.press[j]);
}
put(s.adaptive);
put(shot.guaranteed / 700.);
put(shot.reactive / 700.);
put(impulse.x / 340.);
put(std::abs(impulse.y) / 800.);
put(k.drive == 1);
put(k.drive == 2);
put(target.t / 15.);
put((target.q.x - s.b.x) / 1800.);
put(sign * (target.q.y - s.b.y) / 1900.);
put(full / 680.);
put(lag / 680.);
put(actual / 680.);
put(early / 680.);
put(margin / 680.);
put(being / 1200.);
put(target.error / 320.);
put(bank);
int t = std::max(1, target.t);
V near = path.center[who][t], tow = unit(target.q - near);
put(tow.x);
put(sign * tow.y);
put((target.q.x - path.center[1 - who][t].x) / 3300.);
put(sign * (target.q.y - path.center[1 - who][t].y) / 1600.);
for (int j = 2; j < 4; ++j) {
V d = target.q - path.center[j][t];
put(d.x / 2300.);
put(sign * d.y / 1700.);
}
put(sign * (target.q.y - 4000.) / 2450.);
put((target.q.x - 7000.) / 2400.);
put(sign * (s.p[2].p.y - s.p[3].p.y) / 1400.);
put((s.p[2].p.x - s.p[0].p.x) / 2150.);
put(norm(s.p[2].p - s.b.pos()) / 2000.);
put(norm(s.p[3].p - s.b.pos()) / 4500.);
return true;
}
inline OpeningSet openingChoices(const Frame &s, const Path &path, int kicker, const Shot &shot) {
OpeningSet r;
analyzeKick(s, path, kicker, shot, {}, 1, r.options[0]);
r.n = 1;
for (auto k : releaseProfiles)
for (int side : {-1, 1}) {
if (r.n < 142 && analyzeKick(s, path, kicker, shot, k, side, r.options[r.n]))
++r.n;
}
return r;
}
DR(cutModelW0, 2880, U"񟫡󖏼񫏦񑋴򴒤󓿺􀱿񨄈󃟪𣈏􋣮򐹟𒖍񪭁󩚅𣾯􁋅󥼸򤱷񎼱󫪩􃘸񀟿􅍊􍺙󝋦򤵫򖟠󨃿򦓝󉾞򤼂󽰌󏀡󽿿􏫈􈗖􀫿񾍏􌌊􋸞򉓡󊤍󯕾󈄲񏒉򨝥𱙤򇀽񴸎򾩀𺀹󩱢򣱋𛓲󫳎󅨃󲠘󕸤򈿿刟񦗨򦂿񟢗򷿻򼦜󓁇􍏿􏾒􏃯񣋿򾩿󻅏󛾟􍃛􍃿󿻁🡈򚭏􏱗􎶏􏽋󧯂󏼯󹋿󀣼񚥤𘍌񾓑𘦜𜳎񵀥𐄔𹰌󬔕񘀎𺖔񊞗𵨝򝴭󟽕񃽪򏩹𐟾񸊟񵿶񏖛򌭇𿼯򱽿󗢴󾺼񸄨񿻊򂠔􄈭򓘀𙿔𔱁􂣯򶮠񚒔񃔼󱀞񞯞񋉊񧪿𐴚𪜠𓤂񛡼򖠝򖀇􂢚򂔺𒠋𔥀󐗎򾋑𑡌𙧎𤐆򬅜򑡖񞁀򷅬񖚨𚵨󐑄򩮜񲠅𠍄𒲨񕢹񞂽񥔢򓥅𳦧󟱃񢨇𨥮򈱾𲵎𶟢𰵧􏿼񘃿򮇇񨚷񹅿񊿯􁉜􃀇󇟏򻥯򨎒񆧿񃄞🇽򃿿􌟩􅖅򰗿󗓼񣢁񀅀󞕑񔎜󼉐񠁑򉠃𤷑󐐝𝨀𐛆𡂉󌚑񀖘󨀲򝭷񵜂𦟜򼽛󺠆󧞖𒘙񺎢򇀯􄊻񒊎񝎆񠈭񸐕񇺣󅩥򢀳򤨯򧎰񄼵􀄂󦟎񃳄򿳆򺌚󊘞󅶟󹾦򂈖򮋞𒑨򖓘񴛓𣀖񒝀𓈷𨆁𹁇𕦪𡀑򡪊򔲎󖽢𲘣򃊤􀪀򢢊𒦖򪳕󰄑𻰪𺻜􆛚򭜏󊿁򚯰𧈯򓤙񚪡򤘹󧼏񭫰􏴭𽏃񁇹򪟿󲷃󓴶󖛸񷿿򐿿򬔥򷿿򟀵𽓐񛙏򗿽􏏽򟟲𔸉􌶾񳹤򶵬򿱡􃉱񧌰󘨳򇉥򄢘􌲸𔒿򈶪򐪰򨖇򁞌𮛜𫼵񣀡򕂙񞀡򥩫򔘏󕲰󬮠󴭵󖳠󯹋񳆑񳂓򑈁𹥁񐦚󮶼񼋀񗖟𠐔񳣈򉵰򿦶󂳃񠀱򂀀񆅠𒺬򯅂󾠻򿆦򑲝򆡑򵼘􌠿񫟲🷄󈓿󠤐𰤄񑕿󵼯񞈆򄠗󕒅򸮡𬇒񏶎񿌃򑄍󔷄󡄪𵰩󗹓򧥺򘇯񚡀𫲭򦔕򌠷񾙜𡍄𡑂𢀝𪆏򭚼󽉙񴐍􊠨񎴃𐤭𰛀񆀘򜸊򒱄򐔬󙁔񠈎󨡈򬀞񀦢񌉈񼂬񲘕񰌂򁁅񑤁󨢖󚛎𥣐𵁄𲘂󶆬񝋨񄠸򳳗󟇩𡂀𔂅򸎢򼣪򙀂򓀪򭁂𰈁񶐈󞘁򤂌𑐄򔦨񰊦𰀄𐀀𐉂𴁀򐢄񖠢𐀂𔀀𜈀𐈀𔁀𐐆񘑢𔁀𴐎񺀠𐈂𐈠𢁡𸨘򐌐򓑁򓄘󁑢𕈐񉢸𙢉𢠲򹌕𵢸򳀚񀢔򝲙򥆠𷆡򵸉𣂩𚃜𒎪𛌺󉨐󘣈򕰜𪙧򘨢򬕲򻀂𲂨򳀈𐼱𚖐򫊚𹡜񼀛򰷐񺺂󧁂񣎩𠐱񊮅􊬍򤒉񡲄񴙨𸶒𘬓򔻱𢔘𒀙򠠂򔱆򀪀𙢤𜦍𡐐񨡙񘐄򨬑𧁵򫹱񖕒񰌱񴄤򝰈񰸈󡍂񃰄򘒖򐰎󑍤񢧤񩖌󥠐򁍰𓉧񽅁𨧦𦖋񔑈񜧖𲤓򸌡𓦪򘠱򙵐򰊣𙄦򢈃𴕄𔞣񘖌𨅅򐢈񐂶񐀐𙈋򠂂򴠀򨷀𨑑񠤩񳰈񚅵񀱜𗺊򸃕񓋦򑚬󜡄񨰠򆎉󁸄񔭷򩑀򰭨𫎠𛃍󑱆􄙠󨥄򂙆󬪠񤚀󉰝򔲐񛙰򁣙񳡉󕴍򘶘󐵎񜢠𼙐򀝥򡣑򴣱񙄬𘅬𶨰𩊌𰑉𒁔𹀸򸪩󘴔𩘊񢝡󊃀񤧨󲘠󔩈𐑤𰔶򳨴񯔃񑰩𡌈󑣎񠀪󇋙𩙠𗧄򹯄򐕆򰐈񚘉𒆊𮋥򅈉򡣑𜥙򐒕򐀌񔣠𡳣𑶑񔢂𗎉󡖉񨁄񤘗𢔈򜃤򲐊􄮁򙃀񘈦񾠻򑷈񠐌𸙁𓐸𓆤𔁀𶝲򉋑𠡅󑰑󔾈𔣢𳙑򑤠𒃉𕃝򙓑񀥫򓴚򃱇񙘕񽨀𓍥𬭡󞕻򰶵򘼸󑁀򵉜󘨎𴾬𘓈򱮤񠳄򪉨򂔋򡈺󩍀𘔠񲱢𔭄𐧁񞡦򶂣𥁗򇔠񠐔񇎀𘹈񠇕򴩣𠂮򒕁򑰈󕲍򃘉򰰦󺱠𰩦񛤴𴌘򩪢򓠙򹨛󀤁󙧦𚺂𡄚򠢀𐀀", 3, 8.0443614173e-02f)
DR(cutModelB0, 48, U"󝍥𣹫𕘆󝸸񉾗򇠸񨻗􁶈𐃗󵹠𴟢􉈁򖞗󅵴򥉷񚒤򉼨򧐴𖵒󂗊񯖿򞘱񠿢􇲣񡇏򖵿򕘞򣪇󝥴򒕜􋳇󕻭񥐠򽚶񼤄񋗬򠷡򽀀𐀀", 13, 0x1p-16f)
DR(cutModelW1, 1344, U"󤟲𚫑񐡀򐐫𰚼􏷜𻁿􉱙򫎗𯈟򂁇򬢨􉵥򾋆𞇬򒝕􂃬񸕕𪤝򵡱񂫢񧘣𯗚𴤙󌗓𽠐񽢉򉽻󀉹񬦸񖓁󚚚񫍖򮡌򮹇󭄈𬳿󭊋򰈥򡆍񡰰󬰱𥰲񦵘򈱕󤎿𐴪񡢜򵺓𐜈􏣫􉠼򏽮񏿻򟶟򯺵🿹􏽾񳢞切򊾳񆫁𘡁󐕂𑀦񐳻񨔾𾒙򌢑󬱬񿲒򳹐򷓥򢑩񖨤󓨰𠿎󟩹񨉃򈷨򱓈􉸜򕁌򁥃񜮣𨐵񞜃𢎎񯔮񾃓򑆟𨌷𥪌􈜾􇷆󷃲󝱼󌖙󻐇񦷌񁂙򵌩𨠳𽊄𹀸󀥲񔼄𓵠򙣒򠌁𐔖򊞚󗀳񗡝󔐴𞿇󆎂񒡙񨎈󻤻󴵫򻈨񿏔󢉜𻍉󁻊􊕸򽁼񶟒򢿡󧅇񯿦񍜻񠸆򤃀񊊃񡈡𤂵𘊢𪀂򠢀󥴬𺉠񤊺񖖐򓘧񗐵𨍚􇓪𜂲򶊜󐻆🼿񩝆򚠎𬒨𚨬򐄸񰶑𙒐𠃌򨀀񔒌񖄣𡸢𐜟󶽅󬚞𦏲򚬁󚞨𢭂񰡟􏦣𢬲􊀣󉠭񠹋󔘌󯟘􁼕󈿿񹜱𪂇􉨇򅣲𺯿􌵡򇹤򟎽𙇁񧪯󛶰񁼙󎟏󅼧񁤝򜈪󦇏󾸽򷑢񁿿򥫸󹜇򓽜􌩃򃿹򨱿󡦪񒄴񱔈󔈠󻅝򴄁񂈨𛭌󼴅𓁌񔌿񢹎񲿉󁾍񳆍􇿁񳯜򥿿􏼾񄱿򟺏󲌏󪿿刟刟􏹅􏱣刞񮥯󻅕𥔶𸳙󊩀𴪣𪨘򏳗򫑨󹀑𱸀󀺡񜙦򘢩򜆆𬚞𙿾񭒩񮡝𸼓𯑉󻚧󼕇􃓱򟛚􊃎񰦀𙣔񉇉򙟣򝹷󐸦񜢒򼣆񵐸񭵮𢛨򸚄𖶨򲢤𕯠󤳋򮙄򙣂𽔨𧁀𐀀𐀀", 2, 1.1122987402e-01f)
DR(cutModelB1, 28, U"󞦅򺣠󒘡󑆶𕱕򫭞󠓋񧩉􉯌󶢪򯂵񷥷񯈜񪿑򀄂򃠣񧶼󔽪񣖵𢎪򓧋󤀀𐀀", 13, 0x1p-15f)
DR(cutModelW2, 140, U"󯳡𜏿􃟿󺄛򁞔񔡿򻿺𒇜𳌦򽴡𘓛򼀈񷧀𓀩󢆷񗌈򨁆󘭔񺄒𺲇򠆯򬐡񰷀𒯺􏺑𚧁򨀐󕔀𡐋񉽟񇌀񨏿􉟿􋑀󱽟󦄌𴄙񬖿󢄌󌇐𐄳򍰐򒦬𐋧𐐮𐀀𐀀", 4, 2.5681833858e-02f)
DR(cutModelB2, 5, U"𛘃𪮆񋙿򭽀𐀀𐀀", 12, 0x1p-12f)
inline std::array<float, 5> cutModelPredict(const std::array<float, 60> &f) {
alignas(32) float a[48], b[28];
std::array<float, 5> z;
std::copy_n(cutModelB0, 48, a);
gemvAdd<60, 48, false>(&f[0], cutModelW0, &a[0]);
std::copy_n(cutModelB1, 28, b);
gemvAdd<48, 28, true>(&a[0], cutModelW1, &b[0]);
std::copy_n(cutModelB2, 5, z.begin());
gemvAdd<28, 5, true>(&b[0], cutModelW2, &z[0]);
return z;
}
inline int preferredRelease(const OpeningSet &opts) {
double best = -1e30;
int chosen = 0;
for (int j = 0; j < opts.n; ++j) {
const auto &o = opts.options[j];
auto z = cutModelPredict(o.f);
double normal = 1. / (1. + std::exp(-clip(z[0], -16., 12.))),
hard = 1. / (1. + std::exp(-clip(z[1], -16., 12.)));
double risk = .46 * normal + .54 * hard;
double value =
-350. * risk - 32. * z[2] - .92 * 17. * z[3] - 5. / (1. + std::exp(-clip(z[4], -15., 12.)));
if (!j)
value += .85;
if (value > best) {
chosen = j;
best = value;
}
}
return chosen;
}
inline void add(coverage::Set &set, const field::Trace &tr, int eta, V at, Kick k, int duration, double w,
bool shot) {
if (set.size >= coverage::groups || (!k.x && !k.y) || w <= .01 || eta >= coverage::horizon - 1)
return;
auto &f = set.path[set.size];
f = coverage::Flight{};
f.weight = w;
f.shot = shot;
f.first = 1;
int start = std::max(0, eta);
for (int i = 0; i <= start; ++i)
f.q[i] = tr.q[i];
f.last = start;
soccer::i64 x = std::lround(at.x), y = std::lround(at.y), vx = k.x, vy = k.y;
static const auto walls = []() {
std::array<soccer::Wall, 8> w{};
soccer::make_walls(soccer::Config(), w.data());
return w;
}();
for (int t = start + 1; t <= std::min(coverage::horizon, start + duration); ++t) {
x += vx;
y += vy;
bool goal = y >= 3000 && y <= 5000 && (x < 0 || x > 12000);
if (!goal)
soccer::wall_collide(walls.data(), 8, 3000, 5000, true, 150, 4, 5, x, y, vx, vy);
f.q[t] = {double(x), double(y)};
f.last = t;
if (goal) {
f.shot = x < 0;
break;
}
vx = vx * 97 / 100;
vy = vy * 97 / 100;
}
if (f.last >= f.first)
++set.size;
}
inline Team defend(const Frame &s, const bastion::Situation &scene, int fixedWho = -1, V fixedAct = {}) {
auto &x = field::param;
auto &tr = scene.ray;
auto normal = scene.action(int(clip(5. + 4.9 * x[12], 0, 12)));
coverage::Set set;
int eta = std::min(scene.dt, 28);
if (tr.end == -1 && tr.n <= scene.dt + 1) {
auto &f = set.path[set.size++];
f.last = std::min(tr.n, coverage::horizon);
f.weight = 5.;
f.shot = true;
for (int n = 0; n <= f.last; ++n)
f.q[n] = tr.q[n];
} else {
V src = tr.q[eta];
int shooter = scene.opp;
auto mate = s.p[5 - shooter];
double distance = norm(src - V{0., 4000.});
double shotWeight = (.45 + .4 * x[13]) + (.9 + .75 * x[14]) * clip(1. - distance / 10500., 0., 1.);
for (int j = 0; j < 7; ++j) {
double target = 3020. + j * 326.;
double v = (j % 2 ? 790. : 700.) + 30 * x[15];
auto kick = impulse(V{-150., target} - src, v);
add(set, tr, eta, src, kick, 32, shotWeight * (j == 0 || j == 6 ? 1.1 : 1.), true);
}
auto b = Ball{int(src.x), int(src.y), 0, 0};
for (int player = 0; player < 2; ++player)
for (int wall = 0; wall < 3; ++wall) {
auto man = player ? mate : s.p[shooter];
int t = wall ? 16 : 10;
double side = man.p.y < 4000. ? -1. : 1.;
V target = man.p + man.v * tab.drift[std::min(40, eta + t)] +
V{-(player ? 700. : 1950.) - 800. * x[16], side * (wall ? 840. : 620.)};
target.x = clip(target.x, 380., 11620.);
target.y = clip(target.y, 450., 7550.);
auto k = targeted(b, target, t, wall);
if (!k.x && !k.y) {
if (wall)
continue;
k = impulse(target - src, 760.);
}
add(set, tr, eta, src, k, t + 2, player ? (1. + .7 * x[17]) : (.65 + .55 * x[18]), false);
}
if (eta > 0 && tr.n > 0) {
auto &f = set.path[set.size++];
f.weight = 1.2 + .9 * x[19];
f.last = std::min({scene.dt + 2, tr.n, coverage::horizon});
for (int n = 0; n <= f.last; ++n)
f.q[n] = tr.q[n];
}
if (s.age < 5 && eta < 2) {
Frame atk = s;
atk.b.x = 12000 - s.b.x;
atk.b.vx = -s.b.vx;
for (int n = 0; n < 4; ++n) {
atk.p[n] = s.p[n ^ 2];
atk.p[n].p.x = 12000. - atk.p[n].p.x;
atk.p[n].v.x = -atk.p[n].v.x;
}
Path path(atk);
Shot idle;
if (available(atk.p[0], atk.b)) {
auto options = openingChoices(atk, path, 0, idle);
int w = preferredRelease(options);
if (w) {
auto c = options.options[w];
add(set, tr, eta, src, {-c.k.x, c.k.y}, std::min(30, c.target.t + 2), 2.2 + 1.8 * x[20],
false);
}
}
}
}
return coverage::plan(s, set, normal, x, fixedWho, fixedAct);
}
}
namespace posts {
struct Stepper {
soccer::i64 x, y, vx, vy;
explicit Stepper(const Player &p)
: x(std::llround(p.p.x)), y(std::llround(p.p.y)), vx(std::llround(p.v.x)), vy(std::llround(p.v.y)) {}
void step(V v) {
soccer::i64 ax = std::lround(v.x), ay = std::lround(v.y);
soccer::clamp_len(ax, ay, 40);
vx += ax;
vy += ay;
x += vx;
y += vy;
if (x < 300) {
x = 300;
if (vx < 0)
vx = 0;
}
if (x > 11700) {
x = 11700;
if (vx > 0)
vx = 0;
}
if (y < 300) {
y = 300;
if (vy < 0)
vy = 0;
}
if (y > 7700) {
y = 7700;
if (vy > 0)
vy = 0;
}
vx = vx * 9 / 10;
vy = vy * 9 / 10;
}
};
inline V postDrive(const Player &p, V target, int arrival, bool wall, double blend) {
auto &w = field::param;
int h = std::clamp(arrival, 1, 30);
V a = field::drive(p, target, h);
if (wall && target.x < 600.) {
double along = clip((target.y - p.p.y - p.v.y * tab.drift[h]) / tab.act[h], -40., 40.);
double desired = -std::sqrt(std::max(0., 1600. - along * along));
if (p.p.x < (560. + 160. * w[22]) && p.v.x < 20.)
desired = clip((target.x - p.p.x - p.v.x * tab.drift[h]) / tab.act[h], -40., 40.);
a = limited(V{desired, along} * blend + a * (1. - blend), 40.);
}
return a;
}
struct Save {
V a{};
double merit = -1e20;
};
inline Save rescue(const Frame &s, const field::Trace &ray, int j, int end) {
Save best;
const auto &man = s.p[j];
auto &w = field::param;
for (int t = 1; t <= end; t++) {
V ball = ray.q[t];
bool final = ray.end == -1 && t == ray.n;
int src = std::max(0, t - 1);
V incoming = unit(ball - ray.q[src]);
for (int m = 0; m < 5; ++m) {
double off = m == 0 ? 0. : m == 1 ? 333. : m == 2 ? 460. : m == 3 ? 385. : -230.;
V coast = man.p + man.v * tab.drift[t], target = ball + unit(coast - ball) * off;
if (m == 3)
target = ball - incoming * off;
target.x = clip(target.x, 300., 11700.);
target.y = clip(target.y, 300., 7700.);
Stepper p(man);
V first;
for (int l = 0; l < t; ++l) {
Player temp{{double(p.x), double(p.y)}, {double(p.vx), double(p.vy)}, 0};
V v = postDrive(temp, target, t - l, true, .83);
if (l == 0)
first = v;
p.step(v);
V q = ray.q[l + 1];
double d = norm(V{double(p.x), double(p.y)} - q);
bool atGoal = ray.end == -1 && l + 1 == ray.n;
bool legal = man.cd <= l + 1 && !atGoal && d <= 499., body = d <= 448.;
double u = (legal  ? 8.
: body ? 5.
: 0.) -
std::max(0., d - (atGoal ? 445. : 495.)) / 650. - .026 * (l + 1);
if (body) {
V n = unit(q - V{double(p.x), double(p.y)});
double offset = incoming.x * n.x + incoming.y * n.y;
double after = incoming.x - 1.5 * std::min(0., offset) * n.x;
u += after * .36;
}
if (u > best.merit)
best = {first, u};
}
}
}
return best;
}
inline Team defend(const Frame &s, const bastion::Situation &z) {
const auto &tr = z.ray;
auto &w = field::param;
Team team;
V src = z.hit;
int close = std::min(30, z.dt);
bool shot = tr.end == -1 && tr.n <= z.dt + std::clamp(int(2.5 + 2 * w[0]), 0, 5);
int eta = std::min(tr.n, close + 4);
V mobile = tr.q[eta];
double f = clip(src.x / 7500., 0., 1.);
int order =
s.p[0].p.y + s.p[0].v.y * (2.5 + 2 * w[1]) <= s.p[1].p.y + s.p[1].v.y * (2.5 + 2 * w[1]) ? 0 : 1;
double spread = clip(510. + 170. * w[2] + 90. * w[3] * f, 240., 780.);
double center = 4000. + w[4] * 110. + clip((src.y - 4000.) * (.03 + .09 * w[5]), -340., 340.);
for (int j = 0; j < 2; j++) {
const auto &p = s.p[j];
int sign = j == order ? -1 : 1;
double depth =
clip(380. + 320. * w[6] + (1. + w[7]) * 220. * f + (j == z.near ? 220. + 300. * w[8] : 0.), 300.,
2250.);
double angle = clip((depth + 80.) / std::max(420., src.x + 80.), 0., .93);
double y = (center + sign * spread) * (1. - angle) + src.y * angle;
V dest{depth, y};
int h = std::clamp(int((2.7 + 1.7 * w[9]) + norm(dest - p.p) / clip(320. + 130. * w[10], 190., 510.)),
3, 19);
V a = postDrive(p, dest, h, true, clip(.82 + .25 * w[11], 0., 1.));
int our = tr.eta[j];
double near = norm(p.p + p.v * 3. - src);
bool meeting = our <= tr.n && our <= z.dt + int(.4 + 2.1 * w[12]) && our < 18;
bool contest = (z.dt <= 4 && near < clip(850. + 490. * w[13], 300., 1500.) &&
src.x < clip(2400. + 1800. * w[14], 500., 4800.));
if (meeting || contest) {
int t = std::clamp(meeting ? our : z.dt, 1, 24);
V toward = tr.q[std::min(tr.n, t)];
double ring = clip(300. + 170. * w[15], 60., 465.);
V press = field::drive(p, toward, t, ring);
a = limited(a * .12 + press * .88, 40.);
}
if (shot) {
auto save = rescue(s, tr, j, std::min(21, tr.n));
if (save.merit > -1.6 + .9 * w[16])
a = save.a;
} else if (j == z.near && w[17] > .1) {
double reach =
norm(p.p + p.v * tab.drift[std::max(1, close)] - src) - tab.radius[std::max(1, close)];
if (reach < 730. + 480. * w[18] && src.x < 4750. + 2000. * w[19]) {
V press = field::drive(p, src + unit(V{0., 4000.} - src) * (380. + 250. * w[20]),
std::max(2, close + 2));
double amt = clip(.55 + .32 * w[21], 0., 1.);
a = a * (1. - amt) + press * amt;
}
}
assign(team.a[j], a);
}
return team;
}
}
namespace student {
constexpr int N = 176, O = 40;
struct Past {
Frame f[12];
int next = 0, length = 0, last = -1;
void observe(const Frame &s) {
if (s.t <= last ||
(s.b.x == 6000 && !s.b.vx && !s.b.vy && s.p[1].p.x == 2000. && !s.p[1].v.x && !s.p[0].v.x))
length = 0;
last = s.t;
f[next] = s;
next = (next + 1) % 12;
length = std::min(12, length + 1);
}
const Frame &before(int k) const {
return f[(next - 1 - std::min(std::max(0, length - 1), k) + 24) % 12];
}
};
static Past past;
inline std::array<float, N> encode(const Frame &s, const bastion::Situation &scene) {
std::array<float, N> f{};
auto common = scene.features();
std::copy(common.begin(), common.end(), f.begin());
int n = 80;
auto add = [&](double a) { f[n++] = float(clip(a, -4., 4.)); };
double flip = s.flip ? -1. : 1.;
for (int k : {1, 4, 9}) {
const Frame &h = past.before(k);
double by = 4000. + flip * (h.b.y - 4000.);
add((h.b.x - s.b.x) / 2300.);
add((by - s.b.y) / 1900.);
add(h.b.vx / 800.);
add(flip * h.b.vy / 800.);
add((h.b.vx - s.b.vx) / 880.);
add((flip * h.b.vy - s.b.vy) / 880.);
for (int j = 0; j < 4; ++j) {
auto p = h.p[j];
const auto &cur = s.p[j];
double py = 4000. + flip * (p.p.y - 4000.);
add((p.p.x - cur.p.x) / 1400.);
add((py - cur.p.y) / 1300.);
add(p.v.x / 360.);
add(flip * p.v.y / 360.);
add(p.cd / 5.);
add((h.b.x - p.p.x) / 4700.);
}
}
add(s.scoreDiff / 4.);
add(past.length / 12.);
add(s.left / 1200.);
add(std::min(1., (s.t - past.before(9).t) / 9.));
add(s.b.x < 1500.);
add(std::abs(s.b.y - 4000.) > 3150.);
return f;
}
}
namespace events {
constexpr int N = 192, O = 115, K = 7;
struct AttackStats {
int last = -1, start = 0, latest = -1, shots = 0, rounds = 0;
bool enemy = false;
double sx = 0, sy = 0, rush = 0, wall = 0, light = 0, interval = 0, forward = 0, depth = 0, side = 0;
float feature[16]{};
void observe(const Frame &s) {
if (s.t <= last) {
*this = AttackStats{};
}
last = s.t;
bool opening =
s.b.x == 6000 && !s.b.vx && !s.b.vy && s.p[1].p.x == 2000. && !s.p[1].v.x && !s.p[0].v.x;
if (opening) {
enemy = s.p[0].p.x == 4500.;
start = s.t;
latest = -1;
if (enemy)
rounds++;
}
if (enemy && (s.p[2].cd == 5 || s.p[3].cd == 5)) {
double v = std::hypot(s.b.vx, s.b.vy), k = shots < 5 ? 1. / (shots + 1.) : .11;
auto avg = [&](double &x, double y) { x += (y - x) * k; };
avg(sx, s.b.vx / 800.);
avg(sy, std::abs(s.b.vy) / 800.);
avg(rush, v > 530.);
avg(wall, std::abs(s.b.y - 4000.) > 2580.);
avg(light, v < 160.);
avg(interval, latest >= 0 ? std::min(1., (s.t - latest) / 28.) : 0.);
avg(forward, s.b.vx < -360.);
avg(depth, s.b.x / 12000.);
avg(side, std::abs(s.b.y - 4000.) / 4000.);
latest = s.t;
++shots;
}
}
};
static AttackStats bank;
inline void observe(const Frame &s) {
bank.observe(s);
student::past.observe(s);
}
inline std::array<float, N> encode(const Frame &s, const bastion::Situation &z) {
std::array<float, N> out{};
auto b = student::encode(s, z);
std::copy_n(b.data(), 176, out.data());
auto &r = bank;
float e[16] = {float(r.sx),
float(r.sy),
float(r.rush),
float(r.wall),
float(r.light),
float(r.interval),
float(r.forward),
float(r.depth),
float(r.side),
float(std::min(1., r.shots / 12.)),
float(r.latest < 0 ? 1. : std::min(1., (s.t - r.latest) / 30.)),
float(std::min(1., r.rounds / 6.)),
float(z.hit.x / 12000.),
float((z.hit.y - 4000.) / 4000.),
float(s.b.vy / 800.),
float(z.dt / 36.)};
std::copy_n(e, 16, out.begin() + 176);
return out;
}
}
namespace proto {
inline Team lockFan(const Frame &s, const bastion::Situation &z);
inline Team lockPost(const Frame &s, const bastion::Situation &z);
}
namespace jointppo {
constexpr int N = 192, K = 10, O = 51;
static const Tensor<192, 128> d0(U"򐺘񛯌񩃳󧑙񃯆󷋸񋙽񓸼񁴂󳵓𶨻󒦡񎏆󏂼񌃙񥐼𗒑񣲼𤐃󎥴𱯈􋀩񍊲񋴼󌅠񓳗񉏣󫝸𤏟񷬅󋂻񁈼󶽑񋲶񙦳󓈠񷏘𮃓󌧹󿈼󸖇󃲾󗎓󕇇􃮱񰍌󈝇𭤻𜠏󃧁󃧳󟦍𸎾򄓿󋵕򍔼󑹼󋫻􍭳󑳆񠎾򽗸񌢤𷴼򖒑򛴿𦓻򾝎􈮪򦺖񊋷򛂼񟺘򣳛񹄳󝖷򓎷󂀴󋸇􂢼񔎞󓰛𿎛󙱷򔯎𱬈񍒚󤎼􉝮򋮚󵮓󕒢􇏌񧘝񍐼򬌼񏖦򣳌񖑓󬸻𜏐񲢠񌞙񻘼󗶠𳱷񩁳󫁿򴎹򽽺񌝡񽶻󙧀𻳘󘫃󃈟񚎮󃾶񊉞󱄽𸜷𓰊𽰳󕣧񖎢򣷔񊍸񪠼󷱳𻱬􁶳󎰅󳏉𧧶񌱟𤘼񕗸򫬌󋣣󒨴񄯈񈜡󌀶󈬼􎍵󛱣𞧣򵆾񒏇𵫨󉐶󼠼񉎻򓱫𩅃󥿯򓯂񣘓󉫩򑠽󊬔𻯈򜂣󀌟𳏘𶡨񌮨󵄻𬠫󳧋𙞫󖻧񄎯𓝫񌍮񏰼򌊀򻷆򜉋󐒷𿏞𫏍󋏞𽄼𯙘󣭔񲪛󟘤󏏄󞓸񌏏򾜼񷿷𻱧𹨳󞒉𑏌񿘋񌃰𗌼򜷐𣷵񅄣󓁭𓏂󽨠񋃳񂄻𽺁񃮞񡏳󁏟𻎲𑅈񋑼󂸻񁼳󳯥򮏓󎣊𸎹򻠶񋟱𲤻󽘱򣭆񈘃󈛺𹎲񽸡񋜉󃘻􃜡򃯹򑆣󇌯񄎼񚈗񋎓𔄻򨉣򳬣𺋃󎊄񏎽񀌕񋇍𲀻񪙴𳭮񟋃󂡌򆎱􅄬񋫴󒼻񂥒𣯽𩌓󉠩񪎱󄤭񋂩򤐻󩔒񓯂򴎳󄥁񄎶򾌓񋚣􄌻󆳑𣮃􎚓󉤻𠎹򜝅񋮌򑘻񷘒􃬸򂔃󌝍𱎶𝀨񋵐󣌻򍫳򓮫򩊃󊰩񞎸񳑉񋵬󳸻򗻁󃯨𧋣󂶷񩎵󩨨񋬢󄬻򜻱𣯨𷋳󁇜𿎷󟔿񋸍򠤻򾓶𣬵󂋳󋑨𩎲񅐙񋚐𒔻񜣗񣭟񫈳󊡸𻎶􇄜񋈣񁸻󩌒򓬇򜅳󈏶񞎱𪜌񋲐񆄻􏓂򃮏󔋣󇮑񔎾񣔠񋥪򤔻󡪁󓬤򑄣󃂲𳎸􀌣񋷇󁸻󕨡󣮌򀓃󉀗񰎻򊰠񋖎񖀻󟨂򳬬򝓃󃹯𯎽󬘚񋙑󒴻󭿢񳬩򅄳󁧐񙎿򏴷񋢡󃼻򘡃󳯛𮗃󀠩򃎾񢀰񋈚󰐻񙞦󳬁򔐃󋆲𿎻󒤮񋇀𴜻􁲃򓭘𘏃󀿽𻎲󧝂񋜼񲘻󍆤񃮕򏊣󁯮񀎵򙠥񋵬􃼻󳧴𓬔𞽏󿯡󽂾󃰊𺺯򜠠󓶻򑅑񈄴򽛤󲰬􁜢𒇏󏏝󡽭𯸐󩱎𵫳􀼮𓻦󵊘󍔑𸃭󢃥𑼭󵠜󣁐񊈠𖽾񭜕򻀞󝿾􃸎򐘠𑳽󋾺𨃰񱎃𐀬򟺪񭾱󔓕󝁮򰟟񱁡𜀯𝌠􇋫𪀼򿌒𡊢󒫧󽽞󁐄𳣃򞴆􋻝񫬌􊳑񠈓󮇒􀰆򻲠𪺽𡽏𮟩󺅐􁠃󒉿𑸻𲄪񟃩󶅟󯷧𡺟󀛈񒻑𴄍𴾔󒗝􆆆󢸖𔧝񠋩􈃺𿳥𓵾񎃲󣿻󑃺𑀪񝳝𠁲򮐣𥼂򏯳𞮐񀟼󗽋󡄑󵌰𜫈󖺌󱃳𙇳򍴾𽾒񎻳󢜝򵷯󳑎򭻥𞘀􀬈󗶎􍼝󽄑򑬪󻷠񲀕񃀜򐄅󺃿򑜆󛂰򓀂󽁲𲘰𠶿򄆚𰻿򚈨񆉒𛳭񸑰򿰧𔘌񎄈񎽍󾷜𺆀򭗞񄼬򂟻􂷲񳔙𠂏𰼌󷶏󃠢񀼾󱠕񑎬񡨭񉵾򕟻𼲽󤐖񙆽򾏝󐰽򿣿𒿠𢆽𣻾𐫤𠃲񞼁񛹏򰰉󔀬𞬖𑮌򪗼𴐽򎣼󧼡񯿼򉿱񔋿󹻑򩃵􀁏󋀃𐁽񀸞񙾠񝤚𝕲򚗹𐷡𠓦𰌲򰛟񀞑𐨆𛽞񻇐􈻷񝠎𐺭𽘥􃲁񈯽𐸽򐻹􁂯𿌖𩢀򟜩󹆐򾭇񖺐򄀏󴦝򏌛􍆰񏧹󶱔񿬑𿒿򛻼𒾩񕄙󸵝󓛫𬆀򻣹𭸀񚏋򌌝󚤏񂺟򐥜𷳐򿧜󪀗􀭿񣷮򭃚𞱍􉫂􍍟𔇰񃌼𻫆𸰑𭼑𪇾򁄗񒰮򑧳񩿢񎰳𡵒󂇲𽾑󯛗􍂀𐣼𱿐󀳽𼱢񌄖󜸿򰇮󪾂𬴭󀽣򏣱𺻹󑐩𨊂󍘢􊉁󏔤𚺡󯀦􉸞򠐫򳄇󒞮𨅂󎟨𳺇􎬣􄴫󠊖󚆾񑻸󄃟񐽒󉰑񎿲𘶁񠻿𜇿𰘤𼆳񿴒𣺰􎜨𔹝񳈔񍊝􂫔𵾎𜋡󷬓񐟉𭂓𲄁𨽛򴧚𣪬񤓜󿇦􎕞𐐖񉽣󭻋󍛋􇳜񂋞󹋫񱠄𷆑񡻪󢇋󦨝򣀒񲌕𺂡𾻢񑽏򰦁𕇱󂃮򳂌󐠍􄟾󃀃򡂀􋄱򏟾󟳎𵔏𦈌𲌟𑉐󿿲񝲁𹺽󯄞𯍬񨥀󛂁񱀜򯽯󏓄񎼃򢿉𩁃󯧭𼋏򯍍󥃓𠃝𜬁򣔀󻄖𞻮񯾜󱗻𔺂񎄠𭳳񡓧񐂁𑴔􂿮򀬃𰃠󽸜󿆠𡻝􃍰􁗵󝄈򸸘񜇎󮤪𚊼񷄟􄅍񌧦񜿣򒙠񯊽𙬇󣺎󎀦􃔯񀼈򵩳񰷚􀀃񴗾𗐏󃫿𼽃򂋺𦉜􏮁𗿯񦘊𛅿񭔪􇻓􎨥𦲀󾶴󼽣򎀗򕱿𵫤󧀢󏈂򄊠򒓤񸌮񙐏򿼱󀗭󲊠󱗓𶶕𥋵𢆐򕞱󜷍🠪𹖡𠷠􄫾󐸊򑄯򠋯񣳳񐠎𔌞􎢶󆁰񑁧𴅒񁓴񙾃󾴶𲰥򰻾𞲄򃫤󚶌򡳰𧍮𹟎󴴲𿡓󸃏󒏍𝩻󮏳𝻾𺫧񂌁򢄃𖾼򱌇񫿟򳶢񒹼𐳩𨁮񠴡󣃮𮔣𐆀󍣑񁇽󬟉󇓭􅏱񦻱򼴳񅂋􀗙񠸔𝃇𺴑󔫪􃍜󮷜󑃁򝔂𹸟𓇫󸋎󀙇󭈠󾤔󺄢𓄌󲨊򒏠􅂰񲥀󖄯񋓽󴑁򮼹𤶾󔕍􌆭񾸇𴇍󀓏񀾰񲗽􆃾򅓳􀾎򝼎𯼑􏯐𼻻󰈤򯂀󂫯󅂐󷟂􇹭񎠰󢶄🬛𡵠󑤉󢅉򞦗𡼭󡄃񇍎򑚨𪆢񢭅𥼽󞳺񖷝򭼏󨂼򓏊󥈮𑜄􉻘񿂈󾒞񭼁𮊰𫂴𠂍񊏻𛈯𲟮𰽾󝁶󖆟𲷊󠂎򬷑􎅲򯳙𕊝𳃶𵾡󔋫󦾒򌐱񵸤򀛣𓃑𫇓񧿜񾯲󝇟񑢫𪽍󋛓󪹢򡧚򻾄񒨛󭸫𾯶𐶾񾴬󴆎򂓇􀽏𷔼񐳴𱤄𲎱𝔄󿦠񮔂󄚇𐐥􌾱񎸖𥎏򡻮𓢾󟈎𔵻򼟙􊵎􏳭󱉍򿦻󱅮򢓾𾈯🗞𨾏􏘅񔹿𣃚󴉾󰏕󐂢񂫲𮸜񏴌𝼎􌌎􇇽򿛩񌂁򭻯󶸭󓛈𖿾򡿼󰈏𿫞𜉎򻫨󶅐󰜲󹇮򬐀򭁡󝻺𺸍󹣸󩄾񝡘񅂞򠬚𠅁󠨉󶹔󒊙􂿎􄈌𣷟񞠤󠻌򡏡􁯯𯇲𘯣􀜇򨀚񞬩􇍐󃤕󟌀񿜙񙇑񐸤𘼯󰷅𲲀򑌚󵽽󽥽󅀾󹋽𐀎򭴀񌉟񀸐𹻾򁿽󔷏򐳬𕆒񋏘𯽰񍐐𦃏𲣐󿿳󠽃𔽭𜽄󸆎󾞩𓻝񾏎񤱯𪅹򩀲󐳜𩴯򞼭􋄢񰸆񀾡󑋪𩴬󴿥􉮟𒠫𾋡򞀿󾈱򯼃𝾭􀟰󟖣򯛚𖆿񳜵󛿬󐤜𺻤𲔙󿅟񐁅󸵏񐺬󸱪񏗜𰻫󑠏󫦎򤟏󳄫􃃩񊅡򠯭󱂑𛯙􏉮򝾥􌂎񀠂񯮏񰔚󞆑񰯟𕮡𼟷򲼒񡸿󸃲𐬷󽑏󡘊󰺂𔤐􏺴򓇿􇺭󱸶􋿀𾆛󻑃𑄉𤱾񞿽𘦁𾄳񒃲򯠓􊺀󃾺𡂐󿬓󺸝󠇯󗭃򮜚󽏿𿰚􂉲𕃇󣊣𽻟󨸂󯬆𕋀𠈣􍵍󂠁𠮎򿳳󴋞򯈕𼈞􎐦􇼐򯻷𴊂򃇸𵲝򰃽𑀏񀤪󰾏򀘃󲃌󐑅󱆿񿐋􃋰􋱡𡂎󼴾𠾬򾓋󹯎򁴭𿈁񑳨𛈭𮔛󠑓𿛺􆈐󱅎𛇐񡈧􈈑񎿍𒂑򑷪򷐻񯻤𳼑񰨍𫸐򟋗𖅀󃳻𻇟򣘄𬼰񀔖𵴡󲐑𫀏𢅌􎁛󝖸񕏲񯢁񣎯𿇷󛸞񮀭𒊪񟀊􎶢򑧿𽱮򌣁󸐱񮻾𡁈󭧹󴪔󚤙􅯍󿫷𙮒򵁏󣷠򍇢𥻑󑠚񒇰𽀾𕰂񺬨𫿍򋳧󴇐󱈍𡺟񟆓𓄰񟄆𤀎󀃌񎇞󐷷􂺠󧿞𠂒􎄇𰄢񽻮󼔼󯃗󚫡򳈺𽷡򴸜񛎔󮋪󰼢𾆬򖿞󼄐󵀠򎲁󝷬񎣹𽵱񠳠𫠑񾼈􆼢򠟻𧩏󮔦𳤳󒄋🸜񞊲󴵯𖘐󸆯򾐍𻰪󼋯􌷾󝌒􊄏񮀀􀱠𾈴𝊿򦠏󾆤󿿫񅇲񰏹𮿡񴀉􌇰򡓰񐃯񐫀񀆰󝗠􉾭𹙝𤉽󎠨𕺰􏓬􁻡򱹟󸷮񚶸󝵭񰠏𫂋󐠒񎏏󑧠🨐𲐷󼈀󍜑𡾕󲄱𲴑󐧽􆴣񁌼𩍟򞘨󮏯𫴲𨉑󻰂𥌿󟋅🲀󡥉􊻿𾳱𫵟󱯂󛷝􂔷𿈙񐛱𧎢񽸗􉁭񿅕󿿢𠄹󪀐󞇯󢇒򪧪򏱂򐋼􎲂񬠫􅰋𱻍󬺤𰈣𻸐𮷡𐕮󍀴󽊜򍸟𠮠𡞗𿿀򂇡𮅾򄓔򩻮񌅾𼚡񢣀񈺂񾌵󚎒򀇭񚆱򎴄🋾󬗜􈃦񟢞󾷿񠧬񪲰񟬆𑾌񱀆􆬑񞠸𷹯񽗵􍂬򏓞𻾓򤘍𙂎𲧮􀾫򭗫𤂃󞌲𪄎񐟿􊿼󼱜󼾲𞧔𗀏􋅽𢄱򲛎󥒣󰜉𓱐𞤔󸺟򢏃𨶄񻰙󼸀𻬲𭸿򰳜񣺱𽌰𓇄񐳫󱋲񩫞􎸔񲻵󚂀񟨘󸻕𣈗𠼻󤇏񆂣𝈟󸭭󞌘񥰧𓷛𨓁󭫠󻕣𮰅򏃃󬠸󻅌󞫟󰃺𱫰򝨰󑘂򪐃𕘋󲏪򡗝󹂇񢯕􊹠񳧡󤸾񎼢𕀢񱀤􎸐󊑚𴷯𥟛𚼯󥗴󞽪񫔝󡮄񼤇򽌜󿎡񰂭🛅𔎈񕜊󱂯񂳹𳓾𠧣򲹠󜰸񂓔𓩿񵍞򣄳󈺟񡷻󵳾򣯼󼸾𿄞􂰺򢈧𑂓񼿣󥾐򿨙􏻈𡳗񨂎𿧞򽁡򡧖𓽍󢋜𛪣񋷨𦵀򑐤􈲽𼢭񖇥򎁁􍁝򺰈𣴜򲨙􋏝񠬰􅱐𲪴󝁽򵴗𒁛񱗆𺀡󮾻𠗐􌔐󐈡򀘩𧋓񓰉𢹰󞏚𰀪򔜀𚸀󂔏񉅪󐔨􈈺򑣪󴍝򭋪𱾳󁓞􄃃򯘛󈾯󂌻𔙏񭄎󮈀񟠭󀇄򲿥󫃂𐗷𠃐𣸝󹑓􏟢𣁿񟫫𮲝򌻠𭿓񑺔𗿱򂝘𑾞򪿵󷀒󲨠𓐞󄓫𦻟󏧳􌁲𰏝󛴐􂬑󴈡򺽐𶊱󠈧񤖔𑸰𦬏󎔞󞹲􀤥􅿱򲴠󪇃󠸞򹃜򔪶𱂍񠫏󴑝򟀴𳾐𐏷􃊻񰅎𨄭񣃄󴘎򏤲𠗜󟋒󺳾򄈘􆻂𮞡𔊂𽧢𣷯񎛨󶣿򓬉𗺾􁧱𙯌񿼀𞺚򞬬􎋑𲝚󏺎󏤠񐆓񎗯󋹏򮣪𜍀󀄕𞠐󍋪𫬠򴸐𭷾񯀮񖃂񵟾󋼻򜫽𷺺򃿵󫵱񿧏𓄫򲗽􈆭󞧷􇀟񂨻󯏁󑓺􋼜𠝓𥽑򌋶𧺉񰻽򺵱𓷋􀀎𽋨𷻒򀜬󝉭򝬈𠄀򑐤󦽽𳷛𽅝򭠄𷽅񱣦󫁮򠔬񛂿𳀄􍁽񁔝󼏲𞨙󾈝񿳸􊄒󏼵𭆡𠘳󮸌󔗱󬵠󏔛􀻏񝃣񙀡򁗜􃇒򮋽𧵟󑷕𱄱𿬂𞵼􎄙𑵵񞍙󆯬񅗋󼱞𪛸𫔭􏠫񱋭𐋺󇀲񀴞󜶰󞰆󽂾򏗸􌔮񿷖𢸢񢞽񐉐񎐜󛈲򀗺󘌛󃄰򩾡񢯙𹎃񒸖󳹾񠼳𕊣󯷒񊄡𲜛󧺋􂯕􊀼񰻕𯃠񢐘󮫐򾧐񮋐񌋎􂆝򐬢𩍎񟜶𼍲󂓝񽯼񎻋􋀽򄈅𖾀𱟙񈵏􂋯􏿮񂐇𖔂񟘝𨉾򏿨𜰾𤰎󇽪򰘃􂹀񟊒𲳝򫧭󓿱񴋫𜺏􏚹𪺔򢳫񆄎𰓧𳸋񍼗󷳾󯶇𓽯񷿵𴵒𣪍𗁰򾣲􏋍񲰄􋾟𫓘𣿟񱲹򅃲񏳤󹵭󑠗􀹑򮠛🄹񦠎󳻽󀏵󡽓󒃡󠫿󠐴􅌿󝣀󚽳򎌄򺌓򱼃󘮺򂠸𱖀𿬜񅮁򾏴𯺝𔫧􎊂񭓰󨏌񽵉󏲰𑧮𔍽񍔇󙓢󲺎𭅁󑅓􀐜򿌖󮴻򝿾🊾򡞴󹽕񏰵󴐟󾬪򍇧􄜠򶯁󱔫𓅜򰯗𤐋󼨁󲂿񳉆𳱡🁁􆴻𠡏𐆳򰳠󽻟󻸒󷅯񓣦􆻰󂱕𬭽񾳒𫾍񰀫󏆰򞦻𺸀󯟪󨂁𛴈𗆑񡊴𓸯񝨍𡄀򞋥𩾍󀚥󄽚𥟴🾝񳙥𻲇𩸂񄌬򎸜󫒏𭔣񅿑􀓱󱽍𾕇󈀼󲔏𹮏򏩧󴵠𽐰𡻪󐐏󈶏𽫹𰻳򎊿􄆠򱛕𖴲񂔢󶾊񳝒񝁢𰿀񕄂𒣷󠾎򑬕𑴼񿰨𷎄񎋧񅼋򍿴󬎒񎌐񄌮󄛱𖄑𮓮𫻴񑀥􊌀򼋩󪳾𡜦𢲯򬻜󧌹򳪒𳾁𭀅𦷄𿾰󾿍񔓉𢸳󑭑𒷬󯘙􉊾񃖚󿻜𼴄􆼂󒛻󮌀񰿴󧺳􏇪𣾎񽻯􍊐󾠂𿳞𣰪🲯𿘐􏐵𑘲𘀟󣤦󡖬󞺿𛀱򽎼󻋀󏴻󏲓𻼉𔹽󀨱𙹍󑌞􋍞󼐖򾄿󤌮𛲏񜱭񏏻󡜔񟀳􎇑𨼍򴛾򝸿񜜈𣿐􂓜󀼿򾳝𵂠󋵷󣀀𣘯񊸯򐽁𔎡񰗠𴁯򫯞𮵜􋺾󁿰󂴉񝔝񀀴󮈠񰵰􅿟󯘡󳻒񒩇𹫍􁨐𠷭􁏴󦁴󰫗𦽌񂌨񵑮󝈎𡂫򯄩𞷰󱛺󳾅󞨨󌾿󟈣􋐁񣀩󖽽򁧽􊼤򄇚󽺑򯣧񔉍򣿳󜊽󾐱󋿢񿍎񅶏񾷬𮂰𱧬󈰟򣳀􉩪󬌱􍻞񿘁󑌴𾃧󙳠󁇖󦫯𯗰󲇝򎄈󈹝󽗺𿰟񞬊󻆝񲼏񢃡󒏲󙶏񼈮󀼝򰇺􌋬󺟭󟼀򀄍󋆐󀇢𷾐򀴅𫵠񟜓𳷁𿣨󶃰񏰄󣕼󀇐􄼾󐨅󻅏􀜲󱃳񞓪񬂮󞼎󣥾󰳡􋷲󾵊𴸂󟓚󽩌󊟸󝵾𝋬􈺾󰨬򯊐򊯞𻍂򮗱󿻮󀛼󐖫𹴓𦬐񀏞񙿐񰖢𔆱򎓴󮻢𪛎𛂎򲫾𤰯񲧼񹎃𒟳󔏊񰳖𕒃󄛍󨿼􂘔𝀯񑬑𦁼𐐿󔿁񸋟󶎮𱓐󀁟򆋾𫅜󔓡󿈢񁳸󜍲􂟡􋹢󰓍󟽳󮓵󹐭񒀍𞉝𣃿𣉰򱌊󠽑𼖼𐻟򄘀󯵒򐐡𜼼򿻎񶸾񁏣󝶱𮋺􅰑󌗢𗃑򑘄󣅍󀜅󡅷򮐍񎺐񾗱𘅮󀫭𡄵𱄑󥃅򋤦񍸒򴣤񷶲󏀚𭭬񲎁񒭞򱈪򧁜󒌨𤹟򚵦𑽂񟘨󙻫􋜣򿆱򱃮𧹲򫻺󍶛򍼘🅿󃋖󡷮򰀙󈆟򏷥󮹯򲘛𖿎󑿮󘄡􏜡󴋮󠡀󔁒򭧺􋾠򼏠􃁪󢷢𐆎􂌋󷹅񟫼𫋟򮲿𲲼󢈲󡯋󍠉󥻡򜛭􄻡񊆸􏴰𓫆􃏃򼈃𩼌򑇮􍸐򑗱𩍠𿤣𔃄󯬇󹏝򌄧􋴰𱟑𮆃򑁊𵂤󎟪𔭢􀵈󤁱𔷝𦋋𫰙𓇏򐯩󣽎𳿤􆂿𭴛󺹔񲷮𤂡󰐒𒵰𒲝񐫟𞨏􀄬񚢸񬫠򳘵񙻔񢃚𝻿󫨀󬺼򽃘󲵱󯕝𲏮񲫮𥵞򖄕󶈟򡳴񛭏󣼚󻆬󀯹𙻳򀲹𩂰򓌅🫼󍀛𖾰񁨆􏶰􁛠𯬠򿾋𳀁􀋺󙭰򲿗𗭑񢃸𠻀򯳹𙹨犕󮾏𢑺𦭡𾿥𓷮񐘃􈃂󢌦𤳽񿏊󣁣𰨄𬂫򏧣񏅲񡄤𐿿񌛥񜅜񦋳𧮳򝯧𵷽󿏨󱹂󁘮󓳍􊳥𠃭򑼀􆇳򏐆󵼟򏓤􁵰𳛆􎲍􁃧󺌰򍬻𗵌󔨚𪺏󾓗󶸎🜈񈏳򞋯񂼷򁷉󷿲񝯋􏹣񽨍􅐭򂈅󺷯񮦇󈼍򲔢𒧥񊧥󖿎󲑝󶑲񮋾􋌬򡔊򏍨𿧤𽁠򏧲򇼒񍴇𝆋񋱀􁼰񓻣􇪑𝸞𮆫񁏤𩠞󯻞񂴼񴟡𥗾򰸝󽃜򒨩𥿿󡬂󩐯򀇖󾂫򵗈𧖕󞈅񙓍􍣈󕅯񽴜󧍭󝪷񇷃򍳢򑳝񡀴񋓂񟻌󢶮򎁑񎖝􍻥󘽐󈇱󮀢𛰆񟬠􁖳𰘻򌶲𸷡񉌺𯼯񿼊󹈾񢃤𷍞񢰺󏂛󢡖𳹓񋏲󋿦󮃴󜗻򰱏󈂿񠯿󹈁򠸆𰄍򊵿󯻏򾬷󩉢󫔷𾿋󢪜􂇭񜜾򹪚񉔃󃳀򰬘򮳑𮼶󴐓𲼧𩴩񯛱𛮣󓯜󊸭񝲸򞶲񭇸񌻒񑾯􉅮񁁋𣶝󐫲𬆠񻰈󮀡򝫱𜹳񒔹𩊼񭷨󶯌􇸫󧵎𜏯𔼯񯣕𝻯񋸭𠒮񝿠𢺒񐸞󭀍򔗯󷱏󯛧󎊭򧿿󢆿󂈳􃷒𒄑󰌁򶣓􋈽򳇡􎯞𭨱𕅟򁎠󍍔񙔔𓆏񱗣􁳧򑧁𷵾󭤱󽔣𐨮󀄁𽋣𧾾񹬄𗸼􎷵󂀰𐶅󺶀񢤗񘉰𿄌񦏯񝠚񛿡򇮁𙃟𾣡򏺿񎤁󫺁𤌚􋾚𡟭󥁮󐬘󞴬󑛩󳸀񒰀򚽴񎴹􊧀󎣰󱐅񞲵𚺰񣀤󺹒򞭜󹻏񲃕𲸵𑰩􇸩𐨐𳄀󟐊󚊗𑗘򢹡𾻾𥽯򞛒􉰬󐈐􁸌󁴅𑍞񐸱󓉒񣟢𫱰񻅿𠴭񺂁􆽂񡏴􊍀󮋻𢉷񓮲󟇼𯇊𒂁񯗦􁺠񌘛󯊭𯄏𢻲󎰚񅻡󁫔񿌝򌔑𵿓󑧧󹆴𲌓𔍵󍈜󳄍🠙󛻮󞛹􊆐򡿯񓈠󲄍𖀀𘼂𬃽𽤋􁺃򐟬𖰾􀗚񐄡󯘇󳇳󠞬񅋯򡇢󼆤󿫣񝵓𰬉􆎚򰇶𞶑򮇲𩷯񌨡󼕽󓤞􅀍𰠧󣹫񃨰󩮝𢜐􋭝򾊲񈺮𭣳𕯑򯐐񐹬𿗣󴄀򞄞𤁱󍱢򸆀򃔬𾳞򛧑𡽱򐗡󬽜񲋠󖣯򷇥𕅲򒂪󶌮􁟧󸏐𠈙𕆰򪬕񩌯󿘒󃀐񢄏󪬐󌟸󤈎󴣸􃓯򃎶𒶕񃟺𔏞󠃓𶓡񌄵򏍓񍐯󕀂󁊿󳋭𡪁󺿀󯛁񖾒񑔲󜉌񌩦񗇿𛣿𳀢𿯡𵺞򔤬􀃑񿰸𗄿񁯕񳄽󬗲𕅎򱉷󲂗􍬗􉹿𾜰𣨎𓫱󬯮򰰌𓋽󜘑𪀽󫃽𒹠񱫋􃇿񽹊𜏰򀌩󬳽󭫀🧭򏷹𙬁󀯒𰽌󡙿򡇑򟌄󷻃𾫥󲰛󚄝𐂂𽟐󱋍󰟽𒋮𲫻𩿛󿨖񀴽󱣙򳆬񳤀󠻾􂼅񣉱󑺊􇷮󴣾񃯙󞼂𠎧􏫲񙏐󏿼𞥲򭐜𥫓󎂽󦂡񐃶񃋰񠟼𗀯񝐭𣋾󓇥󭭋󞽟𧈱򴰗񖼲򀬖𑎜󮤫󴿀񭅊󪊍󞙩񇁌򡣮󵍾􂁊𜰲󬲹󀌎񮚏󥳏󠘪𢇏򋯷񫍁󱲌󗄏𞄊􏷂𑃘𜹽򼣄󕒁󮹅𯻑󕼂󒲾𠴘𭱛󀳓􆵤򀿦󢼟󎛴󷴓􏴖𥶱󯗬񁆀򡯡񋾴󖇼󷄾񑌊􁿢򮫰񉮩𲇚񜂫􎨆𚶬񋔃񉌎𢠩𕂞􂠈𞙐𭵁𔉼􀀤𼆟󒾪𹸄𰠙𦎫񊳗􀆞񳌾󔏜󡛸󾅏󛫻􄂐󞤳􇹏󦼓󹒂𽈀𶿳𛇧􄈠򢜝󚄤򬸉𺽰􏧦󔽏󱂻􊳱􄈠𴱟𡯒󏈒񌯇𠺍󟨤󹍀񐜮𺇰񡀢􆆑񽤖񇱁򐺺򇉟􌥀𐂀􁏷󺻻񏔞񞌿򂏽􏀌򰸁􌑵𢤜𱋁񁯰󊽿󼓼􂆾񑣫󴽿墬󮸁󡬨󈶢𞸤󱆏򝶴𚂯󱧮󍽌􏧑𺾾򜻪񌿢򣟥󻅜󁯯򽆲󟟯􃩡𱯫󶋀򤌲󮽟𠬨􏑛􌘲𥐑񎨃􏾍񞟭󴾍󡰵𲸄𮣾񐴒񮈏𽈾񲘎󴶃񌂹񛫏񢍄󵊋󢷎񭾑񼧥񤱐񟯚🃡񐷩󱴿𤷽𬽁񌤓𵿕󂨵𢓯񎸚𴻛񍸳󱆏􁸺𥂠񭩿𠿑𔸂𧃊󴇶󚇣󂬁𕏽񠴜󰗁򯻩񓴿𘘫󩱼󑿚𬑓񻫙🀣󑼥􋷽󠔦𵃠񀘈𕽞򑸇󚆽􂇐􏁐򱨝𣄡􏤘􋆠󃯚󐸯󽔈🿢񉬪󛷰򠟢􇈅񜳾𫇝󝌭󺪠򠊼𮡣򎣤󶅮𑗾𣐄򲈠򱼃󤍒𿴱󑳺𐻲򢷸񉽭𡴼𶼾󱏻񀼫󋿈􌴑𞠄񊱼􎵏𠒤𑿤񖀱򠘢񤪔𢴘򯄰򠘥𸏁򑇸󵿖󽻪𲺑𰼪𛿫񐤊񋽰񯜺𨾡򖜒􂊰񀈝􂂰򢖮𦀭򰸪𐉱򒻶𞵏󽭝𲀞񮿢𣅑񌿋𐠝󢚮𪆏𯟑􏇋񃌋񆨚򽧊𕻮񰠶󢀾򯠫𗆁􎠃􀀑򟄱𘄍񄛏𺍼􃯿󿸽𒀣𻒂𞳿󃈟񝼣𢲎𞇡𣻰񢯜󬵎񕋾􉸐󜗳󿂾񥣝󰪿񞐟򃻠򰄓􋇺򳸃󣈡𣨊󇅒󟏇񂱫𑐅󰃆񎐩􉉠󏇪𰪒󯛲􄄬񒧢󁳏񝘕򺂠񡀘󿊬𰨸𜂢󡓶𨄠񰄑󟹐񠗧󡹐󮷀񉒲򔘂􈍡󣏮𦽟򛳾󑉈񡨒𓻁񿛘􁎫񋌁󦋫󾲳󡹺󞰮󱸃𾣴󸹟򡶫񣑞􊑿􃇐󡌓𷹎񃋟񃏟񮓽󢓞񫝿􎺠򃔙𐳜󥫒򟴬򀴓𕻓𒓐򾋏𶔕򾃏񾏟򶍞򎵁􃉰􂳻󩯮𞧸򾃲󭚩򰇭󖈱𰂍󾨹󨀑󫧯􆖮𻹚🻏􂐤󩻝񿇑󱅾򢌓󲺻𡠫􊳛󾻳󢿲򣌄񭷍񘐑𐽟񾴃񩂐󣏖𶮝򑺦󟯃󌙂󑵜􄔍󿶮󼈸󙌘󯿟󞖓񭰞󭃿񏐍󭂁󐻶󡴯𱾫𬁯򻼐򑉮񟤰񊂹󡏸󾃞򏛣􈃞񐈙񳻽񀈡𬅲񃐬𣩡𺬤󼃽􏌄􌊫𓘓񔅑􁐔󟵬񈇲򳋑񂈈🂓򱼪𸼃𕰙𻃭񟌢󬄛󁝀񓧟󡌗𧱍󌐯􏾬񣫔𩵡񿟯󖠰󮈅𢮰򢯂񡋎󔼙󞸍󯬈𫡴􎡅􈁌񖽔𓦃󑌋􂿮󟫩񅷏􁡿𻆴񲏿񢉲𣸛𬅒򻌞󛺋񁏭񥵰󎍛񏶌񐗻򻦁򢸲𳉱𺋾򢴑󆿡񐁜􎼘񑸃򀆕𒻡󱬄󵽎򍱂򀾯𰣰􎲁𠃾󔄠񲖳󽎯𰿵􋵌񂷧􂃍򣈫􁰎񀿮󆍌􌇲𑄟𠣈󰁠񧿨󆆊󜷮񇸂򬰉󈡟򠃡􋉀񢀆󾠒񎒮󬄩󼶲􋭐󲜌􇿁𤔭񪈳񄤊񖼜𣲰𩌯򳠻🵝󏗮󮸑𰄕󉷰򱴓󪈻󳬬􌛀󭜤𿁚򅿗𳂎𲹀󳭐񌴁𝯬󛒫󾽂񮒡󻷟󕯣񉾐񿗘𴎺򮀤􂯑񞉆􈹞򖘵󞐅񠼯𑸌򣱉𹌑𾫿񉱿𔜄􋁱򰷜󵒤񑕐􃑏𐌒󗈪񝊸󉹐񁗰𿷓򐜔𬋀񓨠󷸰񳛟󤿡񃽀𼉴򜣇􈔒񍺰𖮡𳠎𪦡򯗞󴷠򏔵𥻾򝇳񆄏𡬯􂽞񒑦𡮣򠔕񠸑󑏦𝞏󡜘𶴓񑴜񗴎񕋵𗾫𒃝󵵂򝛈𤲒񎃬󞴮􍻿𘶁􌸊𯀰򄼝󾴯񀌿𗅎񡬂𵅾򍈕𘈑񡛝󮃆񕧐𝀠󰇲𼻡򯏯𒿢𑠮򽃻􂘎󴀠򀾬𪅯𑌦񋷀󐄂𺌏򀠃􂍓𓕿󝅰𣹌𢸿򰱃󻎿󫒦󞆁𱃳񚼀󳡋󘹾򱟻𲷀𱫿󋹭󋫦𻵛𯘅􊃂􀺮񟆰󢀘񋁒򲄡𜟴𿦻󕁋󒐄𽃀񠳵𙳰򣄎󺼟򱚗𠐑񟣋󣼯򰭿􎄱󏿙񨽥𡓰𝐟񡠵􏶯󝷿􀆤󾔕󇄥𾤄𛻿󡌒󸿀񂄠􄀤򀨃𮆟󬼯󹎐񱟾󜴼򡳦󸲁􁟧󇚀򁇧􌀟𡦨𗻒󲌤􎯱󢌀󪒏󽐓󠴤􎬁񎩾􂫺𷓯񭐀􋿠񂇷󹈢𯟪󱄤𢻜􉶀󎽅􅅰􁿮𯽒򂃌𹌁󯇍󠆤򳠶󕽯񎛾𐁙􍻽𣼑󮿫􀽬񮜇󣹏􄬄𱉰󍻺󴼠񼫻𭿳񟈂񒫏񿄆𝃌𓃓󲼿񟤔𡺰𓭆𡹏򢤐􋹍񑿱𑉠󛏵񃊅񑧞򱁍􏣴񆓉𢃰𒫟󌈪𺄴􃧶𵃣𐳸􃅯񠼌󍄡򌏨󺏱񂇺𪄕񿈹𡀤𑝸𚈍󣓦𓫌󽿁󯿂󢟾񇬄񜏊󮺡𾻢󲹐򞻜񫖬󰤲𠿏򍸝𩦊󯮓𣼣􂴩󯆳󚗕򾔝􂣰񛶊󐵂𐸲𯻼񈸲󬬻􏑠𑋿𲏁𼮻􁿐󏈾􏏜񁋋񹇢𮄋󪻿􂬖𯽱󜯠🾾񎳢󆁐񝀇𾈂򋣬󣉒𠴔𦹡񢣴󦁑􁠈󾁌񝫴򊹓򁗡𞨲󂇼𧌰򰃬𧃀󑯡􍸌󴀇𓾯󰗫󓸣𡋸􊆮񎧃𴌢𡘀񊊽󬬹񔆭󾇿𝂮󎓳񁩃󮯟󿺐􋏽􍅽򏸋󍿛󭟯𝿀񀓆󻇏򀌯񅾐𒤪􈺯𿸠󲁾񠛫󏾠񘇼𤀽𽣢󷨎󘐁𒿏򻨀񩸝󬙟􋿔򏳿𢹎񠐁􋆂󁣫𪁯񀼅񄌏􎰃񍁉󕋟𨉞񝳑𭁳񱛨󐏞򑊢񜾻󣨎񜁛𓿪􏷽򳟲󺂑񱣚񒿒𩔄񘽞𑈪򥃾񡈤􋿏󑛪󧉐𴸪󑿾𿯶𶭰𑼀񆸰񪏟󣃯񭯬𪹊󖯖󋼯򀤐󴑎񠗄􃗒񯌏𞿼򽃶𘏎󑏻󶔭𽤺󫀰򞛏𑂛򂜁󶆑𿰘𵾎􎷨󻬠󲼒𨃌􀰯𺁾򱋿𚻾𑰹󹃔򾳻󔺟𝦂𙍢򾗝񀀐🇂󪾒򍃙𶹣󟔚𵰝򁿃𢊏󱈄𷺠𼬑𤾭򽀎𕺡򱋞𱊿󮰤􊳽򞃩𞇴񋛁񗖎񯀹𠹯򎤫𩶮񁜔𢌒🯯􄳣򔗴󲼡򳸽󾈂򢈊󄷑񐜁񓑯򵘏񒶿𬸸񇊲𤗑񏺯𠈌񷺑􁀃􎔝󟳘𾈣🜴🴄򃯝𧁠󰒱񀹜񇛐󥵮󣟪􎄽􃄟񉍓򕧕𦽝򱬖􏳻򏵐󙉂񜷳𷋰𢟲􁭺􅘛񁃯򘇨󐶓񩸣𡑮󅟣􂺂񮈂􎽢񨋒􌴞􏜎񇡀𿛓𗈐򐼎􆅵񱈈񓹀󢩍񡵑󗄚𣿣񤡒𙹢󏥌𘌋򳠶𨧃𾻘򑂑󦇮󓠜򒓰𷄮󮛟򑑂󃭀􎶁򭈍񛍏񗿴􀅝򻋄𮀮󌛞󿁂󌗺𙿾𐷮􀅾񿣣󺸝􂍀𞳰򰠷񌲑񲃆􈇁󿂷𖨜󒏘򍄡􏦦󟆯󴇘𤁫񓫜󣀿󾫬񐍡𤠚󸇿𳫴𹁰󐨒𛅂󟴡􇼀򯿬􆄿𢯱󅻑𾤧񇐴󂇙񬓞󑍄󝈜񍋸𹺁񞘜􇭰􍠥𑨐󰜁𻯱򌧍񯲲󃤡󃽮󢆷񔀱񞦫𴀰򠧊𹓞񧿯󺂬𽷌𾊿󏟰󴃓򍔷󿺬𿔳񤑑򽨉󺂟󰋸񏋡刎󧄲󯔠󙀐򲐝󞊽񊤩𒛉򻰖񘑽򢏔𴊮󟠈󤯟񎫟𛻢󜟷􋈞񐏧󩲡𐟤󕋏𷗙󹇳򍿣𐆯򲔗󹂹􂇸𯹮񴷭𣁜򬧋𕰲𑫹񇵰񀼑􍂜𬌐􇶕🬢󁅭󟬓󟩰𐈫􋐾󕼉󿌭򂏨򱲟󮣲🧬𼬎󰏽𠮸𛭲񂍜󷲠𜣟󨸏򯈞𨴏󬬢𽆲󿏵􆳿𮰙􇶎󟟃󤺃񏠻𠄠򽙏􄳑𞌍𚇏𑋧𧌽򰶝􍐱򰍃񒮠󌣼𯀝򞠤𳂀񂋺𱃐򌤎󹒟򡳲𨽯򦇫󳄑񑀞󯊿񯔛񃀟󲼰󭘬󃟝𗻰񆀖󜷃񏾔򱅿󁃋𡾟󝴜񹺵񼠩􅥄򖽔𮷲񎷱󙺡񁇖𕄮󄯌𢊀򡬉􎃔򠃴􎺫󏗯󢅳񡽈񢍍񥪝񁉬󰌍𒌬𱤻󻂢񒔋󲅐󐀔𔷾󮋲󸎒񎬦𫰟􏌊󝑎𫼧󛂝󎼇𽏄󥀴񠁯򍼒􁍁󸴗󔑎𱇨򄊮񋜙𜄩񾤔𸳍󲆱𺾍󮵋􇊎󐷑𲁁񵀃􎉀󑛪𺿑򎤥󷆸𢰔󰇲򛫿򧯤񞛯񜆮񔔞󡈲򵭇𛂎􃘗􎍽𠧔󲳎򱐇𺲣󑂬􋻟񢇹󥷢񠲮𨄎𠋮𧷣𿳓񨋎񝙋󞅡𰹊𠇞𱴇𻪯󟃒󾶠𑷕􌎑񤏦󧩯𠃟𗵂󡌭􌷓󞊺𜒢񭤣󰋱𢘑󱱞𠤖񗵮󒚰􆃏򯯫𻷀򐈢󭹪󞐄󲚢񣨘𻹏񴚖񗿍񝫫󊂝𰠗𴐟𡼵󅰰񴷷𦇞𾂽󪉟𰿽󹈎𒌺􋿢󱓯𚁓򼹏񂀄񔐭󼇮𬓘𸿟򃓳􏱡񽰀󠵏򂬓񆯐򲔲𥋞򑿧󬬠񀰐𷓭򡐇𞴮󔛓𪂱󴭦񞺠񔌃󨫃񝗚𣃞򰊵񜆭򐤘𳽠𭳼󲚂򠣔𧐏򯨈𧱓񍼥񁼀𭻼𨺢􁋚󦄍󑳲𮂀􏃎􈷽񟠗󰆠򭜍󲁡񠃡󺋾򮀂􅵒񟔷𱋰𢔚𒀐􎀷𤋿𞣢󔬠𒯄󬭎󱃨𙅿򀥑񂈾󰫚𩼼𡄻􆻋󯣬򫃬􊯊𧿰񒏰񂺏򢒂𓹱𱥓󾀟󋧽􆌁񝤊񑁰񀨛񀹝𮔡񍇒􏀈󗾽􂫓󘏐񯯪򽉑󀄽􍼎򿋡񓀭𮗇𯊟󪃃􏴫󁤬󯈁󬤠񘻨𠯏󫇏񑐝󯎪󁔦󨫕񀌩𨫞񱫿𥇯󮳠𐃠򡔓𞀲񽟓󏌝󍷛󏒅񯓦􀽓򀓭􋏭񣄡𻄱󎿷񂚡񥇹𫄣񏦧􊓯󎉕򮃸񁻶񛾑򐻧𽆰򍳜𹂌򱨇󤁂򡯹󾇲񐳬􃐐􋬧󳊱𮅚򧐁񏌡󜑰􈒫𙈾󀀥󠮢򊑅𧿳𔏽𗳒󱦃𒯬򟘓𫁮𳅁𷔻񅠌𓼖򶓂𶐞򢈀􅾋󲋨𿁾񠴓򦮴󍈤񋆛򰬻𵔁𝼓󊎍񰖤𙶹󀜗𻻀󜯻񎾀񒠟󮊂𜳘𮉬򯠀􏻒𯜠񐃀𰻯󬌐󎔾􅸿򏅊􅶭󟇉󢸍󎐙󌶎󌳶􊸒񡬁􉎳񞘜󷉽򚘑𞸔󛛽𝍰򞱈񱆑𹸰𞽑򲊉󬿱󀤜􉰌𬠺󹲰􃔝󦏯𢈞󨻐񏃻𕁿󃋠󞇫󐰝𔛿󳣘񆹠񎬢𠢽򠖸𢈬򍈐𑁂􉧰𧳒󼹌󽵾󯸅􍁾𿏳󝷳𬸛𖈣񼸦𮼯󜣘􆷲𝬈𛋏𮝝񨺞񝄁󛾟񢸂򑅝򠳦𕼎󌫮񔳐󫬌񇀦򟨑𙸎򝧾󤴍򮛜𗯐񠸑𚷟󒁎􆮡󢕚󬰟󞵂򀊮󯃩󺏠𰸉𔸻󁔅񢼣򱏩󋈭󳐼󷉯򩢖􉍑󷔦𩶳󪋈𹱓򲓝󮏫󬨫󾺞󭀕񨭏🯞􌿿򾓒􍼢񉻷􊃡񛨏󊇞󿷴𕇌􁓊𔉲񞘞􆻃𕨣񇤁𢔆󷽽񳋰󟀲񐠗􆴰򯈞𜹭󰀀񒄽񐷾𖻎򞸔𚆝𽿵𸿤񲨁񓃭𐷺𵄜򠨃𬷬􌟱񂂔󬲬𑹾񡔁𦆞񏐺󺆌񀯤񭿭󟔐𾇛򝈆􋴽򴜀𭲡𞋬𯱑𻽪𦂍󟔞􉀕𴣟𞈾򯓻򽼎󮌈󠁯񑫧󵃠󝭂􃈭􁈦𩉮󎮇񊳙󟗓󷽠򐀖􏑯󠳼𮟃􄪳󀽮𰼅􊇐򯯰𨒰񮋴􉔏𒄹󮨒󓀟񚌿󕨧𝠜񽥽󯸔񀴩󑙐򼫯𢭣𞏖򙃑񮷿󹵣񯓛򙆢􁄌􎶟񱊩񇊎掃􋇟򎘊𾃠󯬑𒆦󽌄󜾮󂃟󼘣򍺴򺷟󯶺񝵽󊸙󿑍󀑃󔗐𲥎󲿏𑬊󧁞񼜕𣹎𾛔󦃡򐛠𓔾󞟰󧢓󠰤󲄋𰁐𰷯򭻛񗏲񂯹𐻻񠧯󟶡򒛥򵨱𰳖𽌯󮃅󑗽󿿺𩒒𝨐򻶿򍗼󜴙𠜆􁺄򟤽󧷰򏼭𷁞𭨒𻈁񿧔󪍎󠀏𚇁󭀉􌄮􂧥󑷊󯄉𹷭􎓦𵳐򟩌񌁜񐤨󐅱񽳠󩇫񣨬𯅻򯸞𙀣󳈚󅎣񵃕񐁵򯓰󱾂񓬉󟃋𞂵𛇰񀄹𘌰󭏾󬃬򰐈𚺱񀻦𩹟󞣾𣳼􂏠𲵎󜇜񅶡򾻾󤄭򾰆𣔛𔛃𠶪󱣬󲊎𿆿𧳾򮵮􂹿򃅐񀅯񟏚󎇒𐤴񄌟񌱗𒏵򏳜􅗽񏋢󵈝󝐛𷋐󿴘􂃯󴨅􎊑􏷊񓇐򪀴󓏿󑇓𣱯󓆉𩻎򾎻󥄟󴽄𻈫񑟱󆆎򯴋𥌭󀟰𖼡􏌜󴽱􏸚􆽑򏛕􈻫򐪩󖯒󽁈𾹽􂜅󩷫󼼊󬰱񒄺󥉑􀬱񯮝􁖁𙿐񿳾𝸿󟻌􉿄𰌆𰃜򝢤𪴬񑘱󷸁򪧅𗈮􅎛􈽁𯛶󿿞󮠅􄏌򘨞𶁻𓄝𶄭󟌕󼃐󊨓󤈲񤫧􍀃񞨎󨌌񞔌󦋫󀧴󚁰󀐽𢀟󰼏𲖱򻰃𯵋򍐘𲀱􁰨񄹯󾨈􎿀󰒥񃺠􍐥𥽏🟚􏦮󏧒􅹰𝘲󴀐󐋺􁆰򜻼𽔃򚠎𖰫􎇺󯽮򢏩𒄞񮼗񘈏񴫳񏶍󃷜𴅀񰨇􏴁𙟪􏅚𲔧𗼍𒿎􁋌󿏢󘷒񼟷𞲿󛸚𳌌𠓴󮏹񏣡𒬍󏬚񱎏󍏥𺺣񐀲𛼡󠯱􁱜󝋣񅃬񎤒􊲄򀢭􅽏򑛧􉅿𓔂󳹏󮰋𥖺𾘹󼆥򓟼򞄮񏐠􂁮𺜑􂴿󀇍𞻮򌧚󸴁񄯗𗼮񫰿𒊾񂜈𧁞󯰘𧀁򜐿𗁠𑧮􃽎𽠄𥋁񱃴󈈽𞖧􄕯𑴆󢾤󅄧󧂠򐂽􇲐𓗠𚵃񠳮􃎮񽴱𶼜􀛯󖋿󏅡􇱀񑗱𴁰󲲽󯻫򀀩󤸢񟽟󧼮񐛥𖁱򻠤􌃿𴀦񎮀񋫮𾇯񄧠񅮏𒴫󢿮񾾁𦂔𔕁󾒝󐪺񁌼򓬊𻀑򜃴𙔃򤬟󾀹𳄔𢋞򦟳򑫰󽶑𕎎󳇶𖼿򪳝􃏌򞸘􌓝򦸩󺁱𱸉𮊱񽷛񒐠􂛾񔾥򮘃􍑯𑇱𛈮󰘰󫉾󻏴𮈯􍷗󔵎𦄰􁈿񜸋󖔌𽱤󗓳򠒠𼽮򾓊󮼊򢀯򰀀򂐇𵏀🰋𛷮🜅𵋠񒳀󻼰򳛰󣆏󝫾𩍐𭄓󋁀񐤩󾇿𢘔􀾂򒒋񨴒𒿳𥩼񎀘񡴢𱸨𑂂񒥅􉵝𯷙񏀟򰣹󣼮􀓁󐎱󣐭񍲌񀤣𻿏񢗅󽫤񿓳󫅂񵃝𜗒𫨐󬇑򝸉󤂻𰘞󝈡񲷲𯹟򓌗󷆠񞔇𢠛𞅿𚥂񟤚󽹀𞽚󹄒񽰨􌃾󬼮􅍞񐤘𸼀򚸥𠲓񭨫𥷜𚨏𿇗񔋍􃹭􎷒󥉊𝳮񂋲򠼠񫃡򡀁􉒬򒬊󳄤󡴯󆴛򳬔񅽏򎠕񄿠𞨉􊍌򟔊񇅁񄓰񗀏򜐵𱯱򠙄𱳷􏌆􎼡󌃳񧻮򿟳􍈬򃋵󓆱񞔅󪆯񮬳񅑄𞜷񹧱𺫢󺿿󂏁󺎒񟸀𪄏򔌆𫆦򺠦󪳼󜀶󦃀򡋿􄆙𽐹󦵁򌿿𘀁󡐢󨉏𮈶𝢲󐤄󹹾񏈩񄆏󝇃󏸀񢏍𛇂򓧞񥋂򰷝􉓡񉔩𥨑񓤇𢽀򑈫𖴏󴈓񳂔򞧖򠺭򽧠𰴰򏮦󃉋󔌃𱹎򯧻􇳛𒐂󵿄󹴖𹉜񢨆񠿯򳃍񄺓𾛦𲌁񃬛󢸱󏏨󳄲񱇳𑇾򝠊𛍔񡄂󅂃񟡂𖼞􌠉񉐑򏛥􎲾𪇵𿷵󎨞񞭿򿾸󷴓򞬪𨅐򼰠󾳰񐨬񆻐򑜫𓏏󟜉󩳎񠍆𖀄򾿁􃗝󃼁󲕽𛗝𙪝򭽊𓇽𲄳񜲺򤛾𜅭򒷰􇏮򪣜񪼌񢏲󆽐󱛞󍈲󡼋󜻟󯸝󵲜􁉁󬾜򲈏񗄍򿛶񆿠󑃽𱂌򝜋󺿠񿘗𞍐𢛠􁵮𔮩񈿽񯸒񅺀󮻨𣫠𲴉󦠱󵃆𼼀򐘠󌏐񍫬𩒎񐝀𰊋񦷃􈇡󣗿񍀐𿳜񧂱󰉙𪱑򡸤𭎴𡿂𖉠󑌒񇷌󠼶🋟󤸖𘽰󎃨󾀾񿐀𼽱󟸚🷀󓈜󮿎򁤛􌼌𔴷𥽔𳔣񧮯𝾿󳶛󜟐󼈞򐘇󳌰􂸇𺅄񱞷󻼐𭄌󍉱򽋏󖼜򧷜󛶤􃘅𚰭󭈾􋽫𰈠񏄦񊤱􌚐򼠶𓎁򴳠󩂄񣞣𫂸𠯢񇼤𭫧𜁮򃀲󜼍򱳉􎅁򺨁􀁢񒌕𕻑񐮸𺹁񃻑𬍟񣃨񔿃񡇦󏺱􁼉󙿡𱏶𑃰񞃯𨑰񕀒𕼜󿬕􄆚𭣲󏋭򢆦󪾴񭯛􇽀𯏢򺽞󯈆󳻁򂣷􆶶𯏍󵊜񞧼􈄑񴬃𝐱󪣱𩸍򦒿𦌂񺨦񷈐𳀓􇇢񣇺󐽆򲪵񇶍򁿷𕻏􏼦𦌻񲀒𞍎񡑕𫋰󕓨𠄱򁷚󟋜𰻮𻾀񽔠𛃄񀄕񈷁񱠡𐂾򡛷􅁣񱼅𝮯𙸎񃋃򒌁􀾽񭿶𚀱𬿸𴈢𣔧𑃓񜑀􌂑󃳳󹄑񋔌𛳮񡣜􄼣񲀢𚍣󡀤󶴱񱠔𗾮𿄃񬮍񁜚􎄽򬿣🂎𐗄񄇐򿤍􇓬򎋺𔷎򎼚󜷎𑬞򃆏򓀖𯷑󞾈􁓀󳤀􄽡򡧗􋵿􍜱󉼐𮽿𽄿񓀉􁀶󢏻󜺰󱇻󹆐󡌟𠊯𛃯󏅀󳄑󼅁򐄓􇽴󢚔󵍮򿳪􂋐󽳓􀬢𿿛𬀲򾯍󥂑񱣵􏀿񢰣􅻋󑘄󎀭񭫛􃎱󝵄󽄽󟈇𢄒򃐖𥼒󬟰𢨟򟯌񐊵񿧲񃅁򓡜󫳡󠌛􍂏򁸐󧦾󡇅󛄟򋏔𙪠񰈿𥻑𯄗󽵢𓁐𢹡𽬦򑪭􎤨𨆁𲿬򺌲񁡙􉄱󐻣𫷟􁸙𒺭򃼑􍄰񐀚󊷹񽐃󭃞񿟥󦹁󂻀𦲐𞐡񓍮𱄑񕻑󳸛󪹰𡤣􉸼󏕃񢽲􏟬􉹮򺔌𺎚򲠒󉉂񽑇󠃾򰯪􌐢󄰗􇎁򋨨􍲂򯨀𘸱񴀚𹻎򓧹👚􉰰􎹀񄧧𞍝󡏃𒴩􁛕򯐡𾨕󆂲􎸐𓉔񝿖𕀟񯃤񂄏񡁛𥊜񢼜𴺐𾬽􈼄򢯨󿐝􄯰󟑿𯟵𜩐􏠟񖼬󠡏􇬞󁧽􅯁󑞰𑂒𓧭𑳐򑈯񝇠񱟢𞅾𣜑􇈱򏙏󪼎򢄪𶄎񺃱񓉫񎤶𿗫򰄺󚮬󓈏𙜿򏏦󤃋򯂸𛯱򳄖𪽑𠰌𚂟򑣵󦒭򅏧󀇏򼈉󩳱𽧊󴽮󑬲𧀮󟷚񠊠򃏭󺺍􀛓𑌰񣌢򼼵󀟃󉂶𐷏𖉿򡰫󼼑񟀻𑈢𾓐𴅪󝜓򻄟򯠜𥾇񮷒𜾰򃟯󯵓𡬳􇽬󐌺􆲠򃜠𐶣􌳁񨵝󐳱񞾠𬸋𑸴򅏥󶇓񳀡󞀊􍳬𺍼󁚡󬌏𮂁𛽦󟋷󸁔񑓿𽈆򏌸󽓝򠏚󮑿񑻔𚶁񲷺𘒬󁌤𫾲𰜲𒯭󟜫񃵾󃓳󯾏񑿊񠼾񩟲󨌿𑀑񒀎𲰩󔵠򊯣󦼎󢓚􁵳󯳞𹟼􁸂􄂑񼘫󪼱󝏫𗄯񊋭𓀨򭁍𳶾򭧻󢈏𫇾񛆽𼟭񁿰񻟞𷧱󂠉񇾠򐩒񌼲񮼟𝼝񉬃􋲒򯯮񌱀󱌺􏶪񐓑󫼢󂳮􄱳󐰏𭇐󠘱𶺎󼷯􉂬𳧹𵫲򟈖񀽏󂏜󪓽󠏪󲺹􍬀𧐞񑤈󉾒񓷦𓊻񭓺𖸭󲛟𖿭񾈋𰪾𚇋􌊀󣑀𨐽񭰗񄼂򁛵񄁭󟳸󡇽􁛙󩈟򎨽𐽞𲨞񏷠񐙂󱺒󭫞񈻇񭫻񊄡􏟶𲋻󼛂񂂡𑘥񎄭𯰬󥹟𞑜󿖐󏕝񚉡񀗩󺀐󮰊𹻯򝌍𠼔򼰟𕽓󑻜󸔧􋏼󊽑𞠥󯄰񁀙󴖥𳓽񈇐򿗬񂇞󻸻󨅎񂇶􇿢򞧪󵈂񵇽󀇯󟛩􃁃񾳺󪶀󏐍𬻢񝷹󊉭🌵𑊣򎿫󺵾򲫯􋉕򬛣󾁡򭋹𛶡󒄔􌾏󟛍􃾀򄋘𚔌𰢁󥓝󍀺󼼓򢳣󸵿􅓮񵺀񮣥񊯱􁧿􍋒􀨫𣀒𽸋𯈺򠧣󱻂𮘸񇊿򃟣𝰼󞀭􄪐񂿌񇂁񄇺𭄠𾼌󗃬󱤤󙒺􀏦󨿑񄔛𵹒򮗽񝱶󑷳󜔮𢌿󼽲𑯫񌆠𐰤󿾡񯨂󀮭򏤓􀌁񮗃𼐾񜟮𫕠񽫽󗀾򐮴𣫃񊏻􂺄𴼆𡽾񬮾񈹯򞦁𮁫񯩧𰽾񽃽𨍎𿿯󏹿򢷆𓷂󮋽𠋡􋧵𢆃񁬯󖶮󿷴􋺮񟇰𱅰򝓧􌺯𠬀𧋏񭤁􍊳򾴘󣍮󢟑󾴭󢨟󵉼󮷥󴉑񯇭󮼲񣟹𭭠񱸑󵼬🜏􌃱𲠙𛺏򠕙򂺟񮳡􉲨𬄉𣀢󂠏󀮒𒳺󷼺𾅗𦿰񲼖𞎗񀷩𭁠󯈊𺫾򱐀󧬾🯿􄷲򭼂󗸽򯬱𻄌󃇏𑱾􂻥󼉯񠃢񐊌򻷴􈷷񣟔𩼡𯴋􎃯󯧌󊄂󢷫􃅑򼰍򏽕򲊧󴂳割󿗮񓔋󶱟􃸙񏷬󚳈􅷁񯣣𸁁󂺽􆀓􍿘󬋍򃬞󳇡𠋃󿯓𔏁𞴝񿈓𓄛􏔊񬾞󯻡󾾱🄴񆲎񲀚󦎍🴛񀀎񂔝󅵹󖸈𝼿𠉷򽑒򮝓𤎋󐧯􇄳𲦾𣃓𝔂􊽓񢜔𓿐𑸽񕂰򶗬𹃡􀃅󝀄具􎂀𡏲󙍳񐯤󌃓󟴤􁋱󱸃𓵬򁯸󉇜򠴥󏊰󏐖𝃯򭿳򯿃񡯣􈺏󂗹𛂍򔓞􅿜񟜡𛥻򀛨󪛐𛰱󬲜񈢱󨽽񳚠𼽡񫷻󫆁󎬰󬌟񏳣񠄢񎷌񂻙򯘞𝁓񐻸󫏭򰓣𴺢񒽍󾋢𞼘𳂢񠄞󊞮󍜜񎉳񯲕󅇳󡻙󦂞󰴉򷕻􎣪񏴢򟬞􇃮򠾽􁃆𯟵񡨎򁣙󈇰񡌋𓒌𠼚񽪞𴄖񴻭񅯲􅆠򮧌󝱼𐴯񁹟񟳺󍙽𿼌𞅢𲐹󤻐񁆾𣷁𻯤𛾞󍐀󊇁񫼛󻯟𳺤𦊓񭛌󦾐񰐘󗌣񢽄𭇤󯠱񌇏򂜅󚆢𭐋􂃐򬗸𞱳񒈖􇵮񡇡𼀴򏗔񛙑򀀤􎽏񐷭􂼼񒯫𮶠򾻮󠳓񅇼𒼫󽟵𫽂󡠚􀼡𶇤𩶾𐴄𱗡򪳯􁺄𲣼𠿿󨨹󣅢🛢􀽼񫴇󷿉򒔚󼷡󞗄􈷛󢐄󑀍𽣻𝎏𠏠🂽򽝉𾸋󎐍𑍟򭼄𶇍󡜥𠆌򣀅𧿐𲓲􀺣򄄱󯇠𑈃񄟵񭯡󛧰󁌖󍻄𢯴󰀠󱿑󫶑񡷟􆾑򳫩󡱫󩽀𩄎򭀁񉆉𯀒𙵎򰌲󝍍򏻩􋩲񱋳󠐰򏜞񦊁𷯭󳹎󤀔𮆠𲟑󠻎𯷢󽶭򟷔񌽐򰨏󉌼򼈬󪻠󲻶񋂫𲫗󼀞򽸉𤯠򗯵󝈾񏈗񕌾񐤚𺻰򽳼𚹳񡔅򑱀󑄔􁷏񒨓𣈀𰐗𓾂񤣴󴪏󲓇񂭝򀋪𧷀񝸖𠊡򞗛􈇂𑄚󵳑񞰸𚵎񏤓􂋞󑁻򿺯󮬦􀇄󑀚𗑮񮿪𫅑񏗾𗷹񎧧󣼿񟠕𕑍񑴊󃈲򀋿𘅓򀘦􁳬𭳷󭉲򂬱󧄑񏘦𞋐󮨠񱀾𲸵𑷟򰤄𨲰󅀐񌾬򎗐𹌄򳼓􉺍􂜔񖔿򟈠񌿤򀧱󿿺󟠇𻺻򰰶󮈞򲴐􄉕򡿶𞺠񭀴󾂡񌟎𕈺🏮􊃭󿵠𰁯󞻻񗼁𣜂𷀄񄟳򟃜󊬳񂮞򒰀𱾿򳖵􊿠𱰄󄂯񝯣󈴮󁜅񾻒񿌡󥽓🸬󤶲򓰸񚺾򮯗𗇼󠜀򶺠򐘄󧱰𝮶󙭓񭫴􀆯񢘹򴀽𲨀􇂞򢈒􋻁򝷧񂵯񿨖󼅿󿰅󢃡񟙌􀄑𑠘󴲐􂘅󑍝󱋍񄳝𰬋򑳝􂘯𼻲𻟲𜉰򽧖𑻝񬄈񅏞򍘝𗒁󑞲򲮬𳯴󆽎򰏵񀶟򜨄󾉱񬗕󧸢󕫷񣫝𺘰𩂎􃻰𺾞𞸛󭉫񞖩􋊣򢼟𨷠󎫱􋽫󞳟񈧐򐜛􆏝򠔼򽿾󏷿𝅗𝅥񨄟𨿀򾂼󣾞񐡨񙹛򞓗󢔒񑰕󩍞𝀚񌻬􎿖𥭲񐙄𒸾󁌅񃑌񭯿􆈫𡼞󝒢񀟤𣼟󍷳񞼤򿷞󴾾񴡂󯊁􉴴𕼿򃇤󲐷񌼽򯮒񫇶𳵯𰷊󙈅򝛘􀅰󧽞𜻝򞗞􎫒𢸘󌂾𐟦󹳟񟠠􉆀󿯩򳶠􄔭𲉓𘌋󫻯󑈧𠿵񠠛󺌌񿃧󠲞򠘔𞁮򽰠󨼬򔬸𔻏𰄌􅊮􁸒𱯏𲺽􃽟񯣴󡍞񣨋󺸀𾐴𣈭򲬆򑫏󳤱򺇅𴌜񇍼񑤧񑉱󴜢󞃂🬛𔁁󭗦𰈟񃋊󶇤񏿣𔆏񏷊𬿯򰟋􌇒򂩀𚣀񣏴𫿑񠻯󡬠򿟘𨅮񚧟󼏎􀯹𚁰񁗑󎢮󓣟򷯽򠃶񊽿򾤇󁓀󓟙𼾁񄈏􆻟򾬒󰯢󟋃𬇲񣴦𬂁𾠝𧰼𾏡𬻎󾳰򋾑󯸕􁯿􁴌󹻡􏴀󪼼񭈾𼳅𠾩𥂱􎬹񌿁񑀌𨽢񟎸𵼐𓹓󢲿󒤃􄎟𫫺񨻡񿛌𘄤򽡭𙁳󌋱􆶿򋌛󷼽𽄀󣽎󮿵𞇱𠓽󫊀𱤘􁂾󂀜󬋰󟈎񅌯򪼏􎈲񂟍󦿏󍐢𰻑򀺨𰗓𽆜󱐟𞀩􎏋񰷔𪶒𣛶񮾢􌰊𦾥𞶺񉶄🟦󐀝򰠦𲫓󄓡􎸼󓃢𶃢񰪺􎺞𐤀􅌞󠛾𾍗􀃿󳼏򮓣𧈠񏐣𝱂𠈂􏺟񐄾񀷁󑣬𛹡񒷛񁼡񟑉󥙯𞗐󬁫󽄮𕁡򰓼񖊑򂿍𔮠󏸜󻅯񟩽􃈲𣈔𡴢񀄘𴅡𯴃򰆮򬇽󴰆󑇝􍹼񜋯𻐌򺫱񤀬󸯣󊍴񋵈𕫫󣻔𢹐򂐠𨓐󑌇𔂏񤗰𯄿􀋼𳈠󲘏𩑏󡴇􁂔𱈜󨂎񓣧𰅁򮝑𿹡𽷄󡫲񞔕󱉬𾳓𿈲🋝𨮠񑙑𙽿𮋑􄯑򐼔󟾐𠤹𿴓񠐔𑭢𾷺𫅢𱓺񅺽󱮺􍖤𲟏񆴒򓻈򢀵󝈢󖾫󿫪𫅳񎌄󥶢򁜟񅮠򾐽𲐼𠉋𺉰򫤃󿌦񏿨󗀠󯫩񘮮򞛴𧯔񝃧󾽯򭣳𒼎𓧺𜮝󟨶𱐠񼿇􄈠򓬪󭁝𢬮𲹀򏲩󙅮񠒾𖳳𱘐𰅮󭤵󥳫񽟧􋝳󎘒񃵱񯯝󧓠𐜴񐁎򔐘􂄍󎸖􀀵󣟣𝴂򲶣𕱐󽃊򮠾򡪎󤰬򑷼􏒻󓄥󮉑򽧞􊃿󐴎􏾾񝯹𥵜򃀙󹂭򕤘􈅲򓷉􅽀󰸏񀷾񫘦󭆕𪓕񋃡򡐕󻿏񿄧𳕾󀼏𽾳򱸄󮻐򠠫󚑽򬕕󠨭򍈅􆈱󒘞󼺾񣙰𘊀𾯫🺏󻫻𒏏􍟹􏃌򑜊􍽀󀘙󸰾󠸗􉷒󠋈񕎷󖗯󽷏𰔕󟇢񫬲󏸁񱇸𰀠񠅁𫒬򡸰􃃄𱇢󮿀򾗸𸾡񮜛󪹁󠠔񥬀񑄹􁕑󌏥󸽯󍸙􏽱󊠦􈾳񔣤𬶠񯤙𨸽󐫤󧽣𠜓􄿻񎨣𘾾󤛬𹹎𾠠򟼮򼸉􇊰򄻳󻑑򯢺𚂿𦣚􍍰𯏓􊫴򿀟􃳰񀤥􂀳􎯠񈸎𐴤󫯯򾍙𽃀𱛨󝐖󡸕󗸀򽧶񉼃񐃇󩻑󟥑𔽭񁗡𞇝𒅆󰒀򒅀󖼞𦤥󪁄񡣂󑍍󾮜𩍫򹔵󖒛򿼀󬉌􏼗􅼒󑷣𢿱񔷳𩹐􀐻􌽺򓗷𽰞󕓢񃲠򠃳􍎃򯔮󰈞󓋯􍅿󐼯󷀂񥨣󓄯𾍕𣇊񞼚򿽮񤀊􆻁񼴀􉇏󑈄𛮁򤐨񐂾󰚵􅊓򁤁𗐮駾󬾌񡨲𯆾񨄳󹈰񱈋󛇎󞠦𗉒𒬍󩊃񬽀􃿒򠂺񉊮򏪴󪃄󃟷𑹎󌠂𐼯󣄴󈣽򰣵󥔓􎄆􁺾񿸌󨈜󎪶󌼣𲷨󫌢򏍌󯋠󱤇󬸃򯉞𞖏򂀸𭒟𭷹󻁽񡃲𘿱򍐄𣵽𞷟񁃱󿻖𕊱򞭌󯹓򬠂󾄠񋠛􆁢򮨒󖿮󟠎􈆮󠾫𕈐򛷻𨖟񒤜𠮏𰼫􋀽񡨓𐍡񮗱󶭢󳼸􆷜􍀷󧆐􀛌𞉏򑟸񗅿󩸐𷲟𰴧󞰐򒻠𮃡񯧓𛃎򠃥񆇁𐼇󯃑򞬷󥯂򡿮񒋟񒺾򩇽󬸒𴌺򁻥񟁙􏴆󍼲󰘅󶀐󍤪󯵘𪄘񏽇􎖤񄇮𪼭𣑟񱟤𫴾𹤹񁈲󑇫󷉎񟻚𢁀􃢞򑋲󯬆􆭤𰼋𹻥񂔁󸿐󂘃𐊐􀤪󀎱򁏲𭿁񡣳𖈁񴓭򉋯􀰼𜀒𱸬󱼺𒧙𝱛􀳭𩇌򝗽󅿯🯧񅿰񟭎󼽎򅨜󏽲򠿎𤋡򲐇𧊂𿸂񬇀򢢱􍹰񭌁𙺐􀊫􄶏񀤆􃴟񍟽󖿀񦴭񅂢󑬃𤔰򹇯󑿬󡐬󯿒𽼞󇈰򍱕𬺢򶧩𞌯󲍎󅳊𶀥𜽮𡈚󎊢񝳳􀌕𕫑򾔎񸽔𙂍򋐂󰑮񞯪􁿏򎜶𴸝𳄄𣵠𝸆🅍𞬑𣽭򿐠󧠐񶌛񒾡򝘌􈄟򁐖񄯂󝈽󤺾񞘋󻮁򝐂󬻡󌼎𷅯񫐋𣒿𽭉󵰮󽾫􀯻򝧌𯁮򿧘󦹰󿗩񓺐󥋷󱆤񢜬𐈰𴏼𢷂𛯓𜬫𱬂󇑌񯇌򾴭󜋖󤁿󮬘񃖏󾸌𘂁󝷼𓺿𑈣񊀑𡔅󺆀󝿮𰇯񌨻􉆏𓘱𘎓򋌊񀄎򰨑󩸱񣜬𦶞񍃮󴀎򭟡񂀐𓟯񠲝󳻱񇹁𱈀󶋯󤼢󁼜񎀄򑃊󝰖𛄎󡇋􊃂𼯧󍃡򳀈󐊮򢿒𮵲񁫱񃰡򠻢󳺝򔽃𔻿򍗋󔅿􍩀𡄄򭖻󷅼􌼘𦃲󡇢󭉃񒔮񋗎󍧤𒼮񲎫󽺯𼔥𿧲򞊝󝃵𮬛𖏄򢨒𴁏򂏔𕈞󀋔󶿠򓐫𹋬񟷔󷶰񱟰󛷱򑤇򑰰򣈡󩇣󍤥𰿞𽯢񳿀򮺞𿇱񏃢🰎񎯒𷛑񐜏𝁀𲄅󭃡񀟻󿀏񢰌󲄖𮨫𙍐󁰢񀵾𞳰񍿴󞔒􈺀񐷥󚃯򏧿𠀴󂀉𜄠􌟋󼴅󳧶󪷭𠧄󹳕񃿝󱇬񡨡󼷵𯏳󚯌򀇤󡱝􎛹𬃱􀿈󿺣𑰇𣃿󞐽󘉞򱼮𷴟񫸎񎶑󎌆񩇀񼟛񍌞􌏛򑹢𲧳𒉌􀷲􇲎񽇩󛿛󍦷𙉱𠂁󜂃򎳾󥈜󜬋󼆲𯭖𴽻󒜯􁴱򯉱𧘯𞣕󪍮򒞽𓽑򢛒􇎱񎣫󱼋򼃦𩺳񑼬󼾍񞆱󴼱񁇢𩏜񠻽󬳋򐴻򦋩󝀍򵒯򯬩𾹐󳣗󲀾𮝓𭶲񟧱􎃤򀓔񄸌񜃲􏎮𲄇􂱂󹫑񒇾񏀁𵄯􃬰􆀟󣐄𥆤𡰈𲄎󯔋񐐰򏈥𥀮󋿼󈷾񠛵𧼍󤒁𫵞򢽃󵾁󭔩🹓󳯡󹉞򐄝󂵲򿞹𒽬񟪫󘿂򠯣󣰫򣬆󭑑򃛦󾹐񀣸󸾑񁡜𞃑򳔕󃈟󲀪񖮭񲐳􏁳񲜊𞿿򒡞󞢝󝐡򧽃򥀃𧮂𞗇𬼠򒎒󱱀񤛁񟰢񔱈񈆏򫯪􌎢񝻙􌀋󿁁󋴁򲹃𣰃񯢪󞽮𴪼𥆻𡀳􇅐򯐯𱻾򻻩𥽬񄜨󌆲򭈠𿻮񃳳𘓼󀴄񐆟񠄻񏍏𰝿󹽼󥇡𱃾򁗭𢠐􍘠󺿣󯻶󬅬򏹦𙲠񠗡𾼾񝰋𰻟򝿫𗽱񌳏𜔬𝗦󢼿򁷟𛊍󀛑󃫾𰏽𢊱񍈃𥅯򍫸󥄏󜿚􆕂򒏶󩻀󏜸􌀖򎣺𵃬񫳊􋀀񠙿𨄌􌷨񒁂𯘱􄮺𬰖𬲞򡠱􀐋񰘦󫸅򓟊󙰯󰀍󬫞󭛰𩾀򳭔𚃓󑸩􂍼񎉇󦄑򢌨􉹲񝴙𬻁󰨨򽏍󎯿􂉡𽳼𕒕󫋃􍅄򛐰񻌜󲇥􆇭󡸳󰈟󳬋󥷒󠤙񡀰񂟿󮀑񧼏􏍯󵥗󱈲𢸘𯇰󗓳𰒏󮔛󐼬򞻵󾿍󤓨󸉌𜫏񍻁򡁸􆀱񮸇񤀁򃜈𬧃񮋔􌾞񠇐􇸂򤔫󷄝𰟳􊋃򒘎𪈣􇔈𪀑򓴂󩨡񵌨𻆝򬫭󱺁򑓬񅰵򯖽󮿂򁄔𒂪𫾁򏆻𲧪𥺾𿧧񀎛򣣷𝄭񗿺񓁂𓇍󢇈󫹃񎀁򎄾𔋛򀔬􆻢󞗪󌎲򣀘𮗆񟳠􍔬򍋠􈳬󼘆󉱪󪤝󌘋򂳨􁀝𾐧𵆳𒘡󣘝򤫰𑾖󄫛񇘳𿌜񶶜𼯩󯄍򱌶󳸮󁁝񬂢󗄃񌂀񁣑󿾀򑫃𮎏񒛢󚰡򭌶􀀑󄋶𦅿𻾚󞽚𠯷񈫞𭷱𙸳󱓩󄪮򂓛󷐜󔷆񎉂򓢮􃅟󠀧񃺐񎿞󶿯󭴗򸉲򣬿񄸎𥌍𝶂󭨞􂑠󓛆𫶠񋨘񑂷𝗫𗵢򯼃𣴍񁗀󕎀󡈒󾀡񠬖􋾾񂠴𱇱񧆰󥈐󢤊󾼭򿏅𘴢񛧭􋋡󰧅󘀡󀠇񛻅🧦󾳵𑠢󰕑󟱕񇰎򝃅󴨾󫘆𸅀󑟒𬮿񝳴𽻡񟋡󔄒󝴊򑇟󄣃􃲽򿷦𶳠󿳷󱶡󡆺󾏐󂫨񚄭󲣴􆼁󾠜񂃾񯋩𢶽􏄉󡲟򾄉𒷑񂇐􆠟󁉥󞂍򀫵󷹓󡐆󬍞򁘉󮀀򾸄󕾯󯼣󶸣򒜓𖒚񲧜񔄲󕯥𞎺򆗾𻆽򋳵񳿐򯄊󣶞򴧙𩵀񢓶󸄜𾘛󻖃󹬭򶆱򒗿􈀿󾜏󝽐򪣿𝥁񯹧𬃿󌎁񑷠󔌣󀁲񐯿󛄣𘛙󹯑򟷻󴌞󐼏󬺡򊳴󯑄󾴉𚯿񑀗󢃰򱃡𡮯򢃜򸈷􏓜􎁍񺳰𠴍󻀐𯐾𣨕󲸮򡿧􌆱򏒤𭾁𑜝򥾀󃰭𥿝񆃸􍷐򡲜𖃚󉯡𚉭򾷍󪼌򲗭𗎐󂤻񇁰񾓨󰏠򁛦𯯢󡯜󃻭󽰠𱾀񿫿𵥱򭯆󰿎񡝗󾊏𛰍𸸢󝓦􋽓󡐀񄈄񥩑􀫱󋤐󵠟􂘟𝳻򧽿񄸜򞨳𽉐󀛉󵹀򾷯󸺌􏀀􉀤򫟮𮺂󫏝𢻻񁷩􅾺󲄍􏹌򿍌􍸽򱌖𠐱𾈣𠒤𞱒󆆿󀈓􈔎𢧁𘺀񿿶󢸏󏠎𰅵񭯺𣈱𻬛𤴹󠷃󙋝󱤒􅲿򱃃󵌬򎻩󥵼񾵉񂳂񚄍𵹇񒄩󏼬󰝅𡺯񐘆􌃀󀸖󼉬󍄲𘅾򯓡􉄰􎏺󞍱򒰠󰻭򜌯􌾠󿤨񦁠򡧾𑾣󑣅󫉍񑓈𦽟𠣒𡓐񐻲󒂎񽪛𜑑򁧔񁓲􅄠𙁿񭐲􅭭񎭄󱵟򂴦󥌲򍄂򹐮񁐿񖺯񠟧􀹂󍀩𓃒񀜿𣂍𜌜󶆮򂨏𯿝󆷸󆳠򀿩𚎾󛿐𑍰󱌪𧔫󑄃򴳾𞻽𩑯󑌄𔾞􀁄󻲽󌌧􌾾򿏫𦸯􄃽񊶁󐤕𜺠𣬖񎄒󣫮𯃂𨛟􆵹𯌄􄂼𯿅􌱤񎼺󕌱𑄆󷷼򣗪󰭱󯠗𧆟􀨮󃳜𮫠󍄠󏟵󝿝򿤕𑂾󳧲𷶥򮟲𿿎𭋘𝉱򀔊𾈎𾯬𨸍􌤭󟊱𺇈󿲂𑧽󺾝𪛣􈷢򟃾񈋂񓔯񀟒򡰵𘾳𰞺󝁒𫼛􏷐򭳵񌽁𠷩𼿾񀴋󙅍󓏼򗼓񰍆𐼱񠸔🿰𚓽𞺐񾫾󶌂𶛷񑵏𓰕󰆏񜜘􆉐񴞦𸸑󭷾𛂱󾸲󠼁򀨢𫋮􄷿􋊽􃛵񥭀𞐓𺉀󰘾󱄫񂓐𰷮񬴺󤳭𣘖𶶐򂔓🰄񒇣𫅼􀓂󠄝􊤑󛾝񔷱𔅽󎧖󽃾󢿈󒽯􏿳𔷶򾨲𗋡󒻴􁂯󽟙󡵡񑔰𪁮򂆰񄸡򞯎𦿠񀋓񍶴𭔕񈀱󔞥󹼒񠠵󽹤񕰶󤙏񲿥𶀑򒬋𻊮󑤽񋳽󒿘󡺂񟷂𾬑򽠣𶏡𝓞􎳾󭷫􂽿􎀚󱲳񏚳𴴽󌦄󶇃񤫙􆻼󢏘𼀌񀪽𲶑񯫭𒇓󯙔􊸏򮀁􇐄󑔷𥃍񎈆􂍝򫘌𛶾򑑫󖹳𰛜𞻿󜧝􂶔񐁐􄾱򝓡𚅐𓘁󻈐񑈊𱏠𡄏󵪭򠯽𤌰󟐇񋴳򛘇𯜠񰿉𹄱񲱑򿻠󳶧󷲟𻀍𜜱𔘨𧺽󡬚𠄕𴨺𡨒𹡎𥃐򑳚󱆫񟐗𗇲󀗺󛾐𠎸𑪁񵬗󃃬𿉿􎾁򬟠𴂠򐻶𩓢󀤈𙴑񡇥󻾋󂏺𕇾񼪿󷻟򟀓󨻟󁷴񂔭򾓜􀎃🫰𲅕󃜴𿰰􎟕󲱣󒌲𿂞𔫪𘺱𐔅񋵍𛞤񕲞󁵪󪿒򱇏􆍐󖳛􆂬򤇕󇃂󬌣󨀡𰟋𖀱񊘗󮂰򏓟󪁰򟋗􃵟󓨞󱈼񾌠𰹍򢇕𨆡𒧿𵫭񃰩𒇽􏜏𗾕󟔱􊬻򒳰󪾓𾼑𸽢񎿞󘋟􂔉󉾃𝳺𽸂󒷦񳷷󾤬񁛢𕉍􏱂񏰓𗃓󽌨񟲓񐔜􌽩󬈘𸋊񲷋𫿿󍫚󺗤򔜖򢾃򀄾󻇯󂳞󭁞󠼖󩶱􎌐񈋁򿳃􌸼򁲿𗾽򒙖𽄫󯅊󢇱񟷳𽶮󏓳􃃏򟤢􆃱򠨉󟾻󿜬𑶲󌛍𾽰񚧐𝆟𴚯𼬡󡋛񉀒򬰒𝴠񃧈񃰮򡨏𦅽򫈠𧳯񒓺󍯿򾾜𳺭󷯕𝒜񌣀󸈎󼐔𵾲񯄥𕷢򋷸󲄞򰗬𝾍󜥐𢅁򿔻􋽐񀿡󸋡񸳋󼽓󲊁􏎒򼋠𢊗􏓥𒳏󇴩󬻼󠑳󍖼򰜎񞶡󽧥󴖻󡘵􉀃񀃹𐌎󟏫􇶀򀒠󲊾󠠆񉀠񽈀𛶀򵗑󸒏񀯧󙨬􊰗𜳬񯤉󻉿󠕎􇔞󠿽𖺮񮷫󢎮񲈔󷃏񢣤𯷼򑋨𚒿𑓳󐈐􏤚󹦾򏻡𔄜򜏂𯇚򒓂򝀐򬸦򏐻􌯕򷶐򲇝񘏭󼐓󘂞󯱉𔂽򋄈񈺐🤬󩲟𑏴󚁰򄐛񬇒򌪙򰋀𓠄񃗎󀠇𳀰𛧝𰴏𐀁􅆯𮸩󦴰򏑌󼿽򠚉󼺃񟗷𚊁򱌁񎂰󡯂񈺋񬣙􌒿򠝍𮊞񏗑𥁞󌇹󇶼򞌈􂀠𜿚񈼎𴶷󷁠󰕋𓆇􀟅󌊂򴷝򴱀񽋠񈵡🌟𚔒󑴴𗍮󌸡񍷏󌤣󯭯󐷋𚸀򮏯􎿏󱐒𜂑🠝󾃒񐜝󦸟񰠎񤸠󁀋󾁤𧌝󟋿񿘩󦂭񿏧󻼎􏃑𴇾𔃽󪼖򠐢󒁱񅀸󪐓𲿤򿆂󮏱󸺁򟫳󢀭􁠖񝍿򀳊􃷳󳜪󍃐񏏹𑷞𐤋𜍓񡠤򑼲󠔚񇉟񡂰𜱭񁬤񆻳󝠓󞴰񁳽󥂐򎰏𔄇𕗖𲁣𣃈𨴝𒻪𐎟񮠛󟏯𭿰􏸏񜧯𙿠󸿅񆄊򴽂󴊔󯷉𴃯򠌿󭊱񰟮󶂠𿫹𸒐򢛭𰋢𝠰󿿄񟗹񍄽򔓧𻾞񁮥񏺎񝏱񂱑򠴕󾫒􂠵􀼌񜶁𛅌񿎢󦻍𪔒󷧁𬈛􅉡􁀁񂼱񮳠𵾐󞷱􅽌􏥌𨟀𠬒򏋷􏃴􃄂󢯛𙅑󟕌󰀏󍌖󟺜򜇸𳾟򟃩󾇾𵧛𗽰󟍃𩠓𾓑󨱑📢􀌏򞡨󞺁򐬈򰍀񜏳𾄢𡰓󺊏򟤳𬸯𒢍􍲏𑧹𛳠򑗗𛱼󃗁𜁯񎺑󤬯󋩃𢰞𣣢񍧺򱃐𴆑񓫢𠻰𮨂􎼲񌌯񄴰񼐝𐯏󿰏񎸭󦒻󵌒񯰟򵃪򍻨񘋀󺳫𪊀򓻎𡿯񯸴𭽟𻽛񶺐򁓡𚺾񯀴󊺰񾺬𭝀񀸒򸃡򒝂𳪊󴣟񦌸򱛢󮷫􍬤񀺢󟛸𲿵𔆌󬎜񳜞󼰀򎢷󳅣񏨳󋄝𐬁􆻡񮢵󊧮򯰝𕾔򠔖󴨉󠃯񯵞󁸛𮇰򲟞􆷁򂋭🹎񺠩𛟱󞸟񆾁𿪕󕐞󠛮󾷲􎰄󶿴򍴲𦻆򡐣񩲽󱿌󦑠񢬬󟄂򠴤񭄡𓤈𑇠񀗐󜻑򐀏񞍒󏷹𙑋󭷙󿴷󞯶󍑠򮤡󡱓򊏘񉃔򀛙𢉮񠿭𑶝󭯷􇍬񽻻𳇟񹬚𒋎𐷸𚄠𝠋򾎌𮠯󾻱򕏺󮺒𒐀򲌱󠓸󠂡򮌈🿮򯼀𰾤񾌠􊾞򮷬󯾸򭘊􄳜𿜐񙍢񍛻󧿮󥈋􆘥񀇳𽗟񠌂𮉐🅁󔈮􀰀󤸑𳷢󉃴𔤋𖻥񀋔𫻌𿘪󶵞󞠐𴻬򞨭󸅿򾿨𨒺𓻪󼾲󅸨🽏𔌐􇽢񼫋𵯾񮀛񄸎񀜜𜻱򁛣𡄷􌟯𐵮񱈬󿎃򰨜𵽠񀳶􂹝󱟚󼁑򀸕􏉢󴄜𖵿񰈨񡺏󼴮񂼰򑘛𘁓𒏙􊲴󯟾񑂿򡟾􉀽󭣑𱸾򄜥󿁒񮴢񀊾򐏽󭄤񋇻󸄀򾿡񁀳򜸡󤻱򂈔🵺󖈝󋁎󟬜刃􃿸󋰲𭰻񂅼򢻤𩇅򿋲󢳂򐇽𥾰󝻒𵾌􀌧򤟱򍨆􅽑𶷣𭽓򌒮󗫱𬯅𒄞񿵄𪙕𠻀𬆺􌈉𚶁򏁐𶎍𪓛𦺭񾈨𬇱񡑿󗷀񡰶𚋭򒸦􂳉򞻱􅸢񾼆􎐱󯈦󵮯񐼔󌎐󟌷񥿳𣠌󴻚񁗼𿺁򞡇𐻜󝁦󾕯򌸶񐂲󂛪򏻌򍭈𘓏𽵃򬉯𜵤𓳟򝃗񱾓􏈊󷳏􁰞򸶳򌼭􆱤򑊱𭀑򢟬𽺯𱣬󥻀񎓹󘁭􌸑󛦢򺬤􄅛󢜄🴀󟨪𳃔񒏨󌂽󠐰𷂟󰰈𩷁󳷱𧀒򰨃􌀞񲨮𱃎񾿵􀇝󠐱𛀔𓼋𦿜󠓎󏿰񏍉򳶢򠣪𙼾󩷳󞱽񮵁󢈁򟛖񒸢𿡸􉄍𬜣𿖑񯳣󼺾󲗪𚀾󾕖𡴛󑻷󨃮󿧥𰔼󱋬🲰򐫱𾄤񴛣􍅠񣿲𺴄񜤖󽌡󛿯󼊒󏏃󹉒𔯖񖅇񀓱󵵃𒠆𒀠󀐑𯼍󮋬𚰯񐄞󫆮򨇜𛺁𿟷𸆡򲻾󠺮󭥃񆐲񯬔󼸀򿧷󋠔򏯵􌐭򢴭𬽎򮳎󵁭𡀣󷵐򵫉󔻽񎋴񖍀􁫦󷄸𬧥󣷱򮳫􏀁򡈁􈓐􌒫􃏒򏗨􏰝򹤈󾟽󽨋󞈠󠴌𺏉񾇕𒹳򀴅􏁠󗝅𤁡򒤊񮳽􌻺𥿜𾳮􀳟𮕂𐇣󱻹񍼤򮘬𿯢𑰿𯫠򠒼𢼮񡻸🻔𮿺󴲮󬻆򏪐𞟦󔏁󱌚𧌣񁿈󰉭񎏀󳷄󾘃򼕯򑘋𱶒󃢵󧭠𓨕󴉽􂃹𤼝񜴽񍇤񀔵󲻽󁯥𡸽󁸶􉎭򲼋񜻯𞗧񎎟𜠡􇂢񮛼𣾡󕌲񜵝񎏿񎆌𲣧󹼟񱋻󩳐󢣵𿉓𼔗󼄠񥈄񣽀񴰃𰳐񏀝𚣊򒗦󮽯𭀠𤄐򝰃􇄃𠉃𗋴󒧻𫃟򐗸񓺪鵧􉹛򂳼𶂓𿓷򈀡񡰂𔋡󑸣􀅕󕃴􂐐򽛣𳍺𐻚񑊒󽷿𲻯󒋬􆋁󤰶󊈒󮖞񀉰𾷷𞺟򭨄󾁳񀅏𻂑󳫚󪽻􁉞𮿴򋻤𒀁񞟫󓂳򀀝񻹢򛏥󨅝🹼􏳐𾰾𐃒񭤂𕿮򠃲􋍎󁏍󧻀񡫩񎺓񮆫󏸮󅀵󱥮񬛻󺀏󬣟𴅰򀰦𒿳򯒻􂶭𼡓󴸏󿷞𕽑񒯩􁅐􁓯􃆍򏟷𕂬󻙊􈆮򁄔𓴌򿀆󲍼􂼇􋏍񍿯𩺞򳏎󕳠󼦵󪵫󓐮󽌝򺯛􂯀򟼘􌄲🧦𛏘󁄲󺾎𣋷󿽾󼜁𕼐򽴀𖌅𝼐􍴬򛿨񗇮􂬇𓏟񯠟󑿀񞿵󾀲󏣜􀏀􁟷󦂭􏴡𵽑󀠒󩋛𿿊􌁡򀘶󮸳󍻦𑅟𑼒􈼐𠌂􈉐񠸁󤼝􍳼𲼢󽫅􎹬򢏍󿉣򯓷𒽢𾭤􏈄򟌊𫀞򣄒󮍰򟟰𫿐񏘋񈯣񿷏󷳾򟷧󷿱񾬈󶽑󁯚󴶐𠰰􆴞񾔡񄀮󿛒􂊝񒰭󪳏󏶳񆾀򏖽𔵾򭠩񶺡㺬𓹜󞼄𱽀񠓙􊈻􎬊𞕠𡯈󎆠􊨰𬊝񎳊𷸱󛄲󿛂󎿚􉸜󢬧􅄭􂇕򤾁񂤜𙶜󮶴񑂬򠢻𹼰񼾱𗫳򌤰𜵰򐧙󝁤򂫰𒆡򩗒񟴾񂜗􊈽󟜃󧺓񲞶񈆪􏶱󹶬𯰈񁅡򟇸𕼣򡟞𠩯󑧗󨑏򝰁󠺣񁰏򽿛񜔤𖷄𳻴𱇙򀔧𸸐󯋰󧁜𠄡󶘑񞌦𾳂𲻦𪺁񒘰𓷲򒌭𒴞򭔣􎔰񽪦𫼀򤃫𒁾򀜎𶾧񽲣󌻋򣯡󸽡󔄞󼂢񡈟𙦐񼨔􋿡񾜴𥆮񟌿󿋒񱗲񽄑򒌌󎉡򶫉󷃟𿔗󴾍񹷿򰉛𞧯񆸫򞌘󭍌𒚿𙍏񓔘񕺠𛡁󰏓򀫀𔲕򠨉𰩣𔼗󥥢𰄽𹯋󜛀𪁂󝰊􅳓𼼤󯺏񃷌𨆑𡨎񌁏󭜊􏴳򍳰󱵒󒰆􂷂􍗨𘅎𡚄󚺊񢯽󽀰򑴯󬿍𠼍􅇛񛳋􋆝𐠔𵐓𲋡𪴀󔟏𬳽𠤁􌊏𢙑􀻴𫸓󳺂󞵄𜁜򛳻𳲐򱒗󜾟򔈾𿽌𞳫񙸮򱋫󟑂󯳬𠼐󑗵𫃎񀸖󴵢򭫶𫿪􍠏𑺯𢿤𦌕𯷕𹄓𳄊󝒁񿰰𓀐񓜗𛎏񒨑𜉐񛏓󿺠񎺿𖾷􁣳󱐏󢚼𳑔򀟲􂿾򤃧𞀿󁣯󊃟𳌆󱹰򝟓򱁒󑌖􀹿񰋡򁃼񄋎򁶶򭃚𱇯󏗉򜻎󟞩𩺐򓅅󘫃󎈬𛩳􏕐𳷼򕋺󿹞􄄄󪅏򾗮𾺲򢌃𯂞󴰞𸾁󛐩𩳟𠿽𪗓󥧥󧬯󓇻𔅀񼨇𒲱󮏺񃂿󢔾󦆱򽓷󫬓񴼨󴵏󱓮񤁲񮰖􄺑򑄎󤌝𓇍񤃞򜔍󷿂𻮻􇆄🗳󿾀񽫐𯺰𱅄𝁯󢟨󺹟򟓜𤽞򂼅􅻋󽼯󻀏򮼇󹐡󐐏񄲨򰰷񁾡򯓸󷀿󞗰􃶭􏟅󗺾򾏗𨄟𡓦𪁑򎸦𴒐𛈍󰽬􏄤󆾮󢠂􄆱񿔞󾇏񮯻𐵱񟃦󆆁󲏹􆼐򻰙𑡢򃳗󠉟𢔡𾏮󵿝𺺱𿠆񅸞񻢁󪼇򒟻𵆐񰷴󴼣󝇸𞶼󖗰𣈒򎇬𙊂𦐪𮼐𰿮󩿡񋣳𭿢󢓎񟼾󽶤񷐽񀄊𤊾񀿵𓸬򾯩󭊞󡀦𼅯𬘄񪼱򂗄𝬄񐱉𝺞𜓱󽃏𐘥􊹏󱈋􌁂󯼞𠀝󏚤𒯒𝬥񏌢񜖡󾺯񁔺𫵭򬕘𢸍󐜰𮻿񣟥񅂃񠴐󒽝󯺺𛽵󎻧𴛐𱯡󎮎񮼷𡳃񞿭󸭾񐈢󶀱񀔩󫈎􃧼𩂱󜃸󪁁񾮜􃛟񯷳񁊰򯭀𶌡󼟿󬾐􎣃𚀑񪛵𦽻񝰼𐾱𞺻𖊫򮛄𬳝𞔗􈓥񼼗𑹾𐮸󸈜󒐄񙀂󡔜񥾞򆗙𣁓󱓱󷁀򒓀􆳿𡻛");
static const Tensor<128, 96> d1(U"􂩊󳰒񛳓󑺮򰎼𖶅󋜤󓴻􋵋󣰁󎚣󜬩򲏀𣛉󊦤𥨼񂄥󓱫𬊓󑷻񯏞񯐑񍭉񀸽󎓃򃱮񘆳󋶸򾯁񂙝񌡑򑠼򌃸􃲛𞇓󤍭񶮡񰀋󍛷𿄼𞙨򓱽򤚋򪠐𗎱򽌴񍆁󴘽𲜐󃵫񁊃󥫎񺏁򶨈񌵨򀦻󘰆񣲉񝛛󆙢𛏛񵂑񌏧񷜽􂮟򳱙󓀳󣕎򘯇󡪍񌃱𜔼􎋐񓳶񛹻󁮂𤏔񰦙񌃈􏨼򣢷󃱏򫆳󠓛񮎺𵸢񋭀󏬻􀁘󻳹񷷫󘶏򼏉񦳕񋯪򪬼񳹁𛰡򣠣󃤪񋯉𽨤񌃷󃆼򸪰𫴁􀠳󓹾򦎨񶎅񋽇󑀽𤠎􃮇􃰳󇆤򽎜󊠨񍭚򖶼񺞵񛳌򂀓󨧎󳏀󜜚񌘷򚈻򟑹󃰪􅚃󤖓𠏒𞍫󊶑򸜺󋅪򳭑񫤋󍥫𺏚񪄯󋣲𨸼󓼍񳪻񄶣󙛃𰏓񩒂񊋽򤤽󨍱󣩖󔘃󊋒񯎰񬹌񋋽񳈻󭼧񃯣𽗳󏔃񊎼𿤰񋠣󥨻񧎥򳬮𪉃󊜟񹎳򀼾񋧄𵨻򥇤򳯡򺊳󂺏񙎺񽕔񋈯𥤻􊚴󓬕𡝳󏭔񔎻񳮅񋪥󃬻🻕񓬗󮑳󉽶񅎼󜝜񋬞򶼻񗠳񳭙򩔳󍺋񀎻𙕠񋊥򢔻𘰴򓬎񇖃󆺣򖎽򐅖񋝓􄰻򟶃񣬼򇓳󌳄򀎻󂔬񋸋񥔻򼙅𳬳󖎣󂤃񃎺񏙤񋞄򴈻󡭤𓭏򻌣󀰐򒎰񾠺񋌦򓬻񋐇񓮷󄏣󀳔𶎴󂅆񋴥򲼻򎠥𣬈򰗣󊽿񑎵񍪘񋮉󓀻𮋧𣭳􍑃󌳨򇎶𽥏񋕻𨀻󵍵򃯰򧘃󆎏𺎵𮙜񋗊󄨻󏮔򣭥򪔳󋶃񽎶󾽘񋯼󥌻򫥳󓬔󟗃󂰱񄎺򤑠񋟋񅬻򸬣񓬇󚚓󊰘򊎹𕦁񋻪𣈻󫁄􃮞񽝃󎾐񱎹󐵼񋱵񅤻񛻓􃬍󘜣󀑠𯃮󀄪󿽠𾀜򩸤𬻎𶿲񀿷󊄯󏃾𴽚򬃩񇉯񋨢󬽯򮴁󆈯􀋙𬿭󠗨𑃰񑄜􀔮󭣯􄙟򛻫􊺳񏰜𭸫󎛹𘌍򅤌𩍑򲗷󽐉􏊰񁿟󔀯񐎢𢅒𓄠󾴩󐁓򆅟🫒񀐝󅰎򑋲󥊆񯓖󰏐𲧗􊇃𠧱󯁡򽨖󾉎󛷇񜸯񿖵􅱰񲰚񴃱𾨌􉽿򱐹󽸳񍛇󵆲𳽘󲹏𰟍󯁟𖆵𖂉󻷟𝂯󐌞􀼰󮪨񆈽𐻢󀀲񭏧𲀱򴙅󪘅󐈌󰑿񒊔󢼋򶃠𗋞𰼒󻯭𛦴𳁤򀰮􍈑򮣷𲻽򯇰𪹢򶌇󰁞񋄯𫽾򬮐񚄲󓈵󴅞󿠁𫀟򞳦𫉞񾓟𧋯􄄪򻊾񮂳򤷞󿛙􊹣򣍨񍸜񰨛𠈾󠘞𖾰󽳸𡆃򨼜򔉠򀱂󵱐𺐡𔻃򓐆񆃰𿄨񊊎󍀉񖵽򀂽􈽂󠷶񒗿񝜫󭏽󱘢󪌿񝿍󆼢򡕌𱵡򛳭򙅝𬴸􇇳𐯼򀀀񞇼󚉟򀳥񠽟𲄒񆽀𝋆󇍯𡷩𹺍𕃮𒯞𡷝󬹑􁄓󣍰󺫨󶇎񮄟𠻡򢃺󦀏􃁏𜼟񽿩󬩎󏧧𹅎􀬶񃌱򍱏󳈱󜻨򿄒񍳇𴋱񰇚𗑏񞜡𚄰񾏴󭇮􍥄𲷹󓫧󝔉񐃽𕾂󃰛𞅂򭏹󃍻򓧾򺳱󸇿􋾗􁼃󢋽𞣜􎆒󫐹𴆡򟤶󵽥󰀤𞸀򓈃􄻀𱗜񛌎󂈲􏉝񄔲𲎐򁠫󵆰􋵑𸿞򍷩𕷭􂴛􃇒𺜓𶯿􂗝𓹆򽗼󯉡񉍇󜿞򐿣񠿽􎐗󬳒󳤦𢱢𯈪𨌋򦗖𽄋񓬢󖷡򕆩𧺐򹄒𠱑󏇧񷄯񠴅󚌡񮕑􂃯􏿠󥻿񀰚񆾀󌃧𴽿񍯨𒅒񓨑𓶃񎌃񲄠󾈔𲶤𾿱򿈑񭀌𗶫𠐦𼳰𐧯𛽎򠍙𨄃񂌦󼈅󾏣􌫡󟴞𸻿򽇩𫼿󇿹󛾮񮠈񊳞𬏻󒽛󏔝𣾂󾔼󙲐𢼆𜃀𾄝𭸕򟓏󣉀񊞁񌾀󭋚􎏮񫳹𺵰򭔙𦋃򯽛􌯪􀔖򽄦󯝌𽋒󀜦𾻜􂏗􆀺􏜐􊸋󠶢󶊃𞿹𱵣򏓝񌋝󄙘󬌭𯎹􍁲󓔐񐼩󞼙􁄎񭓶𮫣𕼔𯰁򽴣񇲘𡓅𿾞𶃘񁭠򓘻򚪝񯒰󖙮𻯣󶹖𰌀񂶼󞧵𜲑񓄦󰌍󮸤􆾍񋷵𬄽󿐬󸏠񢊷󱻐󼜻󎰝󀛺􂫍𯱑񬰤񑯾󻿢򣰆𖿱󽣛󸀚󋭀󈆌󅈷󐃄񴴮󟍆𨠥󱿏􃤼󿑀󭬐𓾐񆀐𫾮򑧢򑊝󱰈񝃒񰦬񂒓𰓻🐑󁄜𢲰񃤥𭅞򢷲𧫲򢡖󊄽󞥿򪺝𣳮󽈂񞷴𑋀􏟤󐶓򰔯󱽶󼅌𳼼򮻶󣃕򽔛󙱿񼗷𔲑𜋂𢃠񄝕𰼿򽈞􁂻񁇘񃃟󃜭󘅝󳬽󮺌󑫹􆋍񟜕񪀃􀄌󰈽򰔎𴨡󰋌𶧮𡟔􂾴𬱸󢾮🴶􋺲𝇳𢍿񞋳𽿫𯬨𨋾􀛌񇼠򒁇󛺏󊐹󒌤񾤥󆾳󾠊􉊛󽼏􇹞󼉨򆈎򿔯񋍑𽿻𳉁򭬃񖹞񼧿𯐁𒅆𙲿򐄞𣲍򼀄􆠟󰛇󸷿򡳨󝨒񏜒𑳣􍌄񊂏󼼔񎍟󣣘󖄆𯳞󽭺󰲉󲋰󜬷𘺢򰜚𞶶򽴲𜃐𮓈񠹒򝈂𬪀󰟶𙊁񼨉𰴢󰸇󣣡񐔗𪆀󾜡񬾵𑜇󃶳򱃫󫐯􄇼􅍼򧿥󪿏𡣵􎌭񯯻񁰡񫗷􋋟󝻫𚲮񐿭𽱂񒗵𸁭󿷕􉋐񥅧🺿􄬩󺀯񰌝󛂃򮄀𯺡񀿨􍒝󽧧󾵀󞮶𡐠󀼬򘁦񍞚􂄕򡜮𘆀𡍊󽈥򍇳􆅭𾟾󶷕󰬌𶃴󍎮𗀯󡟶󝑃򄗮󍃼򏮶𦴢󾔞󮶔򌾕𤂴򮼄򛂎𿞾򏇏󿹌𐦪񾧂𘼾񠯩􇿔󐸰񮹁𑙗󍈣򒁚󵉒🧶򿃶񒷜𞺏𓀺𨿽󠓲񥂎񿹏󺺢𱛉񀻂򼿃󯟿򼑆𣒠񅌞򲌢񀣐𕮁󋧥󾼗🇜􏪼􍗴􈷘𯌋𞇱󮵉𣂟񌻢򷽝򌛊􂉤򀜭𶆃󮃪󢯞󏟵􎪽𻓴񃽬򃘉𱊒񔷨񄆯񏭁󧌟󾌘򼘿󳼉𘇑󓣘򂄿򌧩񙼎񣗸𣫔󡻷񫺓򂫠𰋢򐰩󫴤򁰊𖂑🄤𜃮򌨧𚱠򺌏𼈲򠫼𤏭𑰁񱷴𱿬􎍿񾠍󦼝򐬽𪽴󋬪𑆰򟰣󼏏񾞯󰿹󛧸󗪱񱻋󽾩󁀵󦄂𢬞񨹼󱜼󥻱󍐜𪱯􌬚񅋃󳘜𠊍񁞰󰷂󭳜𣈱󲠥𔹔𐙰󺏀򍠸𾼐󞓵􂵯𢘄򑍐󭰸𐅎󲿒𦫞󲌡󽐠񢃏񘼋󭠐񁴔򾱋𗊵󫂯񍀃򂀥񱌍񱯣𜃱𱗩􁵱񰇯𧴿􀗷󻂐񏲾󃾌񁄍󺄄򎼨𦸣󽱐񓀝򐬓񛹰𰄴𓉿򂬨𲋀𞫴𣊐񁋨𹋒񑔒􂾌𐟽󹾮򎮭򹂲򠏡󨨮𵌆𐱡򰞡􍂠𠯺򩄮󍜗󚹀񶰏𲿯𠿏𬺢𮓾𝑗񢿡𬪕񃨄󭅎𻥬󭼯򮷍񒈽󯸨𬾍󎐪𙿜𮏯󧳯򞟣󜅰𾘻򑍀𛜉󳋩򪼣􊍬񋲄󖷿򱣄𑾠󡷆󻃫򂨊𚃠󽥿󤃒񂳷𠁛򝮁󴮺󯤛𝇿񔐗􋂞򎻬𻩎󲼫𞏏󲬨𡌥𐳇񆃸𯚲𓽳𮣹𭉯󡜨􊂏𬓡󵃁񱫯𪾟򁘨󑻡𔬄󯆀򑰓𖝢򱈑𧵰񱣱󜾅򎥫𧚎񰔊🉯򎨭𐀾𬟢񤀟񱧝󷵣𛃯򑻰𩶝𓾳󵏅􉒡󿰢􍗯񰼩񌀰򜿙􋶚򰽡񂅯򍌯𜼑񓃫󴐢𤣺󙳟򣛔𽿰󑼕𨁼󐸘󸖂񭰀􋺓𼃺󯄾񐓬󻋁񡱎󲦮򲔜𑗀𢸑𙁰񞣱𩈀򍩖󐽿񥳹󑵝𝠳󪉰𤘨󺹭񛘇𪻟򊒶񼉑𜠤񕼐򑨠񅋟󍾬󻀽񬗡𥬀񬗸󗿑󔜲񿠑򍯲򑾂🴥󯃒񜗎𼇿􍫠񈈐򪟱𝯂𓍅򏅀񮻌🟍𬙧󱀮𑿔񄼬򲬦񐆿󑜳󲌐󃏼􇷱󡰡񉹑󢾰󗎅񞿴𘹏򎈭󭾿𢿂󰄽󑍞𰝑򲧅𲋏򀃵􃹠򽐳񄇎🔈򹿱􀓠𹓓􎼨𣀓򿈱󰍑󔨎􄺯𲬃𥅯򠣍󸏮𰉎􉺍򼣹󨾓𝟛𣌫󿄞𙊞𑀭󜵬񳟒􋼁󄼝🂃𑙱󑂲򳤆𝅰󎿖󧹠󾷜􍀍𾸶󷐑򯇗󘳿򂐀󼏡󽲽󑂒򀳞󃇀󰽖󬁡𭳄󱀡򬀈񮃌򉘎􇶔򐘃󘾏򌄃𯨼򮇎𛃥𐐢𪀢𠼇𡂮𰗼􄌧􊴌򦏾񿕪򏲲񡄷𞳎򁜩𖶰񋩂𯽎񳃰𡀟򠣁񈇮񠱱􅁃󾠌󟐽񍃒񠀏񝡿󼸓񒯸􃃁񁧮󊻡򬤓󾍼򣬉𕳜􃿁򧐒󔀋󮃢񒌃񎂏󏙐𒏭񮝏󩳐򂏓󰇤񜪁𱷼󍚲󘂐򡔐𺫯𑣹󗆬󀜙𦼭򡋪𱂗񢐦򩶐򠴳𙺎򯤋𕅡񠸺𮋋􏬉󵄢񟬾󯆿򬨺󼱟󎦱𰼠𐙈𡄑󳫪𡋀󭢽󡫚󗿛󟁯񐆺𘃄򿜞𛿝񂼄􄛝򜫶􏵢򲔲􇂠𯶶󙻞򬋕񠍲򿒰􍄄𢄈𪽏􀿸𭚯򐐆𕂨𫵷񙓍򐒵󬂟򒙜􍌻񞜭􃹀񔜤𹀍򫘇󶻔𾨔􎂖򋈛󫷟񜨩󾵍𯫝𗇒󡘀󬵜􍘏󪿝򔹄󯱹󟝧𭉯𑌇􄵧𱌿􃿡󰼴𓏀􏧝󳶝󞬂󬏔󱿽𺽟󂘟􇾭􀾗񓼍񪗨󪰎񛿔񋻽󭃮󏈣󑷡󺁌󠿲񂽄񀄣󢎑񀬸򱺯񣻻򬐳󥍈𧺄󠨇􅴢򏣳􄶡𠈩󆰴󐧉𗁝󟫼𜺢􌔞󛿐𡗃􃇯􏧚𧢁󐴔򃎑򐮻𕔂󼷡𑆏򳓷񓘠󫜽򿜁򕫏򯋟𬛀𪶓𼷛󳇟򍸜󲅡򑟛𫷲񞈟𗂏󰫯𻐐􏔘􇹮󌋏𹆞񑨄􊗐𭿾𗽄񱫡񄾝󽲔􎸟񑫞󰲑򁠌񁇢􋀏򶭡𡄍󾂂򍢩󶗮񐜝󣎁󿈌𫹞󀜀󢍠񟘘𛀱򁅧񙳬񌯛􈾁򯱕󘽥򟪸񊻴񝀶󮷩򒫁𛾕񠰀󫏀󁨻󔼢񾩒򣉝񑽉𳋽󠟔𣯑𶏣𫌁򾃮𢃥򅣦񔃜𮇴􋺕񟟂𾀓𣰩񉈳򽄣𭂎򡢵𧶵򄔚󏳏򁧬󉅁󻼄󩾎󾄖򔱎񢜔𼽄򏻕𓼛򲣨􈨐򺠉𝂁𿤭󋺮𰏻񖴁𾰫󿺺򳠚񖂔󐏑𹑏󭤴󽿢񴯋𨻼򓠂𩭁򑛯􄵒򤠍𼴫򽬣󧎁񠭋󥹢󉯱𔈽󍷭󾁡򑘌􀇟􀳿󓶑󌲦󨂞򴯰𤅚𲀟󷀯򏬘𥶵񐪼🹁򑜬󶯨򒓫𳆡񄜒𹲁򱛇𿿠󓈓􆽜񀧍󳆓򌣼񑹡񿤝𸳢𵟮󬭀񯃍󳋟󊸋񄆛򰞡󴿭𒡄񈃟󱿙󷸁𒷕󧵯𝷙󿼀򞬹󿸠󣝬󳀵駂󴈝񄳵𙀡𺌷񈆝󸄈񏸍𰼇𗴡񏭿󠄂񕃅􅱵🇥𾮤𕡋򷽁񳎻𞴰򪨒󏇎󳋦𘺏򀻳񒼴񮤙󈁯򆈕𶫸𮐫􋹎񏓯󹂐󓱊􀅯𞧎󽻑񵷐󫁓򌣝􋯯󟿜𕆤򏨄𡌝򑠞𩄮󰶾󘷴񧈯񠹲񹷕𗷐򍬐񱄛򳤌񩹬򙏦𳌠𗼰󕪂񞫙𥤫򾯌􎽟𾠉񡹿󌔽𹃼񞛐𮔆񿈆󯿫򱛼𼃬󁞥𮿟񁷵􎿏񯜖󣾲󤐒𝼌񟵄󇐰򄼙􄫌񯼶󵆁𻔝󸩏񊟒􀛝񾢭􈌿󮈷󺇽򾐳񫴡󿶵𚇱󳘆𡾌󟀟󭼱񯐁􉼆񠨉򏸬󋄋𙴰񁧕󿈟򌜝𦂏򱐑󩉯񒯖𒆝򏅅󵁰񡼧󨻠򭒩󱇀󳄶񗷠򏫹𚍽򯫗􍻿𾜄𗭮򝘁􄽠􎝞𚶻񠰕񣂿񽐅􋂱񀻇󤉒򣟹󏼾󄇹𔃮󳴮􎇐򍌰𮋐񜻟󛼟𾿯󨺰🄱𶁀򑏭𹄿򳬊󽃢󻟟𩳬񿈉󋆼򊋶􏚼򞫹􄿷󑰕􍲂𵠌󖶾󢐓񅵪񲟬񍲣񝸖򗸍򏰙󲇞󓐨𫂯󠀁𩋰󔏝𽳑𣜃񚑑󔤰𓄰𲯞󷷰􁟮񴂏򶛳󽺵򠿪񵐫􏣖񡆑򜘁𡘭󣔓𫓟񊸨󣹓󍚶􍀟󫄔󽆁򺘏􌐛򝖮񣻝􀃼񁪢𐽟􇈍􀸚𫂡󜻸񍂢񰹀󧁓񌳫󖈏񠫃􏁎󱘲􋼰󟿳􅻾𶼔𛆎𤏋􍟽򐳹𵶾񜙎𠆟􁐎򩴰󲾸􈑍򟊺򋁏񭬁􅋎󛴢𼂻񭄮𥱁򻧪󦀑񁃬󂸃󞋫𭷓𛑎􊒾򡀟񑂍𵇺󺌿󎔇򻉰񯇩񨋑􍌨􆉎񮒶𿫡󁀈򳀌򤨮󹴭򟇽𭈒񺇉􏧌󐇣𔅣𚄓𯸟񿏽󼹐񟈖􆴃𦓺񗆌򝨡𰁳񨱚􁯁򒓳𗾮򮫚𨃀􏸥𳵠񒫍𐺿򐓳󫠼򲧠󤈜􀍘󪳂񁳱񇴒󽧱􇋣󿴎󣵝󀔴𪲛򉣢𘏠𲵿񉁯􁐁󡃤𼀠󹃭򌸹𨍐𝺲􂔱󱜉􌸰񍋷􅻃𐷙𺇝񤜈򆈁󝪿󲶠񿨗󼭒򀀓𱬰򼟻𪿬󡯱􇸬􎒩𭾢񀰣󶻬񞗝󥫀񲌟񝃢񿌄􏅂򂈘󟀣󲃇𤿚󟄇󍊩򰲎􂷡񾜸򑺏𱸣𶱳𽌊񬁄񂔥񗺝񓕿󴽎󆻑󢓠􎠔􋉟󬫘񆀼򤄖󿍴򔸃󘼀󪴲󍎝񁟇𤉫񡠖𐷍􏀀𱺼򞘴𠊒񒧑󹆟񁙖񘻎󥏛𰹰񅀀𹄌󬃪𳄍𜐚񂾶𾬧񁒟򱲾𮻲󕨲𐽿󱘈񢶢򜴄󤁜񅶁𔴟󐈦𜄁񎫨􊿕􍺤󣉞𣙒𔲟񟇮񈩯򝚁𯿌􃻾𡆑􎣳󨁔𡣷񜲡󝨮𽀽󼺥𳀰񻷡𷆏𐓩𧊟𐷼𒙌񂣣󎆣🈗􅆝񲵍𰺯򣗿󲶕񬌙𒆗𤜫󎿲񽿛𠺯󽿩񼉺𼘣𧁜񮡥𹹼𞮢𓀍𭼷󮄟𡃹󮄿򭳵𡳭񮅆𩰂񏬇󖩓򌿐𿭿𮨐𒶍󏙅􏃬󻀖򶶣𾗰󒇃󡗳󫁂𢬧󭏠񎸂񀍾􏴊󈍭򞳱􃯰񾳸󙄰񮠕񎟿󱐤􄀂񟼂𦿢𼣋󫿬񴭿𵿠񢭬򑸏󺟛𷃌򀞾􀄓𼧾𥓎𘇵𕼫🟗𲻲񇼩񰅞󟤎񡿑񁸜󯸠񽇑􀺏񣰰􂾯򎏁󟻁񁐡𠊊򞛣𲱫󝿭𖼇𱍔􁊎󭇩𩅃𮆊𦆬񎄭􌻲򁳞󽳟򃣨󝹰񲘒􋺿𫮴𽡽𿸼𵸭󂜙󎥯򿨒󽯾񢃓󼂑򟋮󼃖򜘷񬴎򐖯𣀨𡓧󹀢𛷲񎂘󝳯􀳞󁘇󑐾󾛺𘷞𾄞񖶜𐤑񢿁󝌅𻼒𭃬󤏍🸎􉄴񎋰󜿲񍿷󕺑򱧴𸺱𖑜􎹀􀷾󡳯𗡆𙉄񽴠񈵔򑤢󔿠򯭅𛷾򵎰𛆀񞨘𮇯񾤅󐄫򏻰󧹥𲜊𫾡򟜓񕃱񦀗󹅎󮳦𯎔𠫽󒫃񡺝𷳭򂘱󼿰򁘸𴊭󬳺􀃹􃈭𱎮𓮺󫣒􂏯󞋡􃐴󦆒򖌄󺬲򠣣󭎰󂚡􁉳🖺򷹮򱸆𖫈򱓊𧄑񃜥񛀀򋻥𜌟򿜀𡹂򭛹𱾮􎐴񍱾󭷟󽇴􏛰󺻍􏋵𷊱򣃫񃗢򵟽󷽯񒿵𧀢񁹑󬊍򯛫􆂡𐕕󿄒񍄍򊻽􏔚񖶑􇼙􆺯񾻞󷴠󡗺񛺂򭞽𤗺򮌡񯽠񒇧󠿌񣁟𦿟􎗅𐃌󿴅􄈁󯧽񊺞򁯿𶾻񔤀􅷣𕰏񁃓􁤍񐵔񰻡񏹀𡐚􊿲𿴰󚇀򡄞񎍑񿋽􎹒񯿳𤷑񭫖𲬑򰜈𘂐򡣣󵼾🜤􏑥򜵏𜽐򐍀𪂅񟸃𺃂󎐂􊴠󓿎󣸱󁐍𷂔𘸪𜱟󧼜󖅯򾋸􄉓𯗩󻬳򲢽𩽪󫌈𝂢󋬀󁄎򾇾𦵞󐻨𥈟򟜮􃽮񣌾𗴱񴐬󹿞򒠰𹰁񥫠𓵤𛀬񃊬򧼼𗏞񃀙􏗰󳬱􃀰󌗟􄀾򏽄󼍜󓐚𪩁󄼹񧼮򐤆񆅏񯺽𣾮󮐒󯆔򿫶󻟚󞿡󨼢򾗝𲩌󿜕􌋂𯓯􅂒󑰺􈳯򓧙򹽁􁃦󜜯󁀓󕼀񱏱󘬛􂕇񖉽񭔉󥈞󵗸񓃋񄇡񺂂𝤃󋅠𢟞򳴐󲋲𰸬𱂽𷷲󱣶􃬞󄫤񟺛񿴆𗿲𶈕𞵠򃯒􁅰󮢲󶾤󏽕񨾿񋩺􃀮񍻞𳉯􋓛𦁒𽈖󻿐󣑈󼓯󣳈󐬎򲩄𿭏񏼟󘵮𬸡󷸀򮀏񅾠󟐃􇼔񂮞󀿃󽏗򫿲𐀿󾺲􏀪𙖋󟬃󞇟񀗹𔮑𝓛󀵰󬧗𤌏򭤎𜆠𽫕🼢񍀓𞽝𔰫𪸒񃻹󍛠񃲸񉼭󃇲🁯󾋷𗴼񟡕󬳞𿐃𑳄򯫞񤓏񿸟􋈍򳸥􄯾񡧰򃋢򎌙𚾁򁌌񡇾󠔙𹹴򣋜􆙞򼧴𯐴񭿭𢜠𒕚􅶭󃌦󐔒󡏠𤹤󤻓򴈿򄴇𣰁󂬢򉴚󄜩🌰򳯢􎺌򀨫󦅳󄯝􎓂񭃔󡇭󟣑󭐴󰈘𼸾񢻞𱸑򏀣𑦻󡗔󩸯򿶿򏂎𑰍􎉯􎌛𐂵񟀎𓉘𠛫򧴵𬌳􃅰𠥇𾽒󒟸𭉿򾬓𪁱񭔆𕌩𾔼񇾾񣰇𒈍񱋮󐃪𔈎􀶢򢧈𝀟󬏜𒋮򂜃󼹢򌴗𾉢󁘂𱌠򯈞󌽿􂕦􍆐󺵃􌺂𽨈􁺓񡫤󵆟󾴇􅆃􍼟𑻐򏈓𶠲򭃰򸇠򂿹𖾐􏃸𴏯󃜫󺣼􂋛𥿔񵘥񠥎􍏀󼃟𰃪󼷼򯀁𰀭𿏾󚎞󜠤󳸾󽕄𸈱򟪲􄷧􏷵𣁯󮏯󫋿񎇰񎋡𬋠񴊐򡗨𚐛󾜚񊀮򎷢𥬂󠖁󹷅񽌇󂼎񒻲𔹳𿜚𒶃񒠔𶾑𵔫󪽵񝇻𫈀󟈅𕅞𐡈󾺻񓃼󔀠񬻳񇋐󏄈󌷍󁜃𹱽񱻽񆅔򣌆𿺁󀄀𹀯󜰝󗅼򝜆􏀱򶜑𗊔񜠉󦫎򑰉􀆂򱿔󣺱򀟕􂑿󓓬𛔒󎨻􁓎𮘋􅆾򅜈𦸉򯸃􀉱򭋯𮸑𿌜𤆎򮤗𫫢񡬑𡺀󡤱𤅢򜧰󥄞󲏾𢹣񭠜􈷿󲐨𗄮񀳻󓻁􀴾񥏀򝳀𮳐󄀝𩁲󠼦𩎒򯫡󷂢󞒭𯐞󒈧񠺱𿓼𤈿򢟅󦿠򓀐󙻁󋓱𻶜𢛀𙋿򸄴󬋏򰏠򠒂򠛣𷸢񎯓򵷬򸿤󐇮󠛁򻄿󄧮񄂱𾤘𖺑󔠵􏿰𓋏􆪣󪍊𤻛񰔊󕅂񮘥󠾍󐄼󋋣񳓤󴿫􍨨󕴌򲼊🿯񮳤𭆔𾬙𧐓􁨟󸵾񂐑𤾓񏿤󳅿񗠷𞹯򌸗𷇯񟬪󪂤񽈰񟾀򼯞􎊟򖬁񚏼󃔛𠘠򬏯󱀊񱃻󖏀𶛭𭄔􋄒􍈎򋏒𚆒𢣺󌀃򡓏󸼍󼎠󲂾𰿠𧻡𠒿󗌱􀘬󥿎􂣣񇒞󹆓񄆏񲫞󹌁򾁀󺓝񁷷󯁠󁻸񎾹󼧭􉴾񟬑񠀽򞨙𭇀񿣣𮈤򲣒󿈱𫨛򏁠񌸟񠂽𮐚𴏻󼸃𛈳󌯖𘂃򮬡􍺽򜠟񛅄󐰉󥅲򒨂𐷒󮰤򼸫𝳽񕀍𱈆󶶟򡺣񒳱򝻗𕻢󽔜󓅝𫧔󷼢𼳵𖆶񒸇􍂿񓄋񗃍񲇺􊄎󃀾𖩯񼖁𡆑򾇾񁈗􍴧񊀽񲛥􍀟򁻧𖁠򢘐󜐚󯛷󩟴󎈓𾐀򡌑󥿌󌈫􊏎􈈆󫉁󴈯𕋟򂀍􂌀󟸕𘉎񴯮𒏥񑇰򼹟𽔶񀆳񟤐𚾽󠯸󺍰򂹘𝀮񮔆񛵽𿘠􄳌󄸍󤮮𝧐󄼾𿈃𱷎񼫷񚁞󝚼󡁿𐰒񈹑󿧽𡁑󏐉􉼾􁠈񆬴𠌏󒇁򐵛𝷡󮿘𢺁𿍊𳹒𑠭􁿤𲯚󖠜󭬣󛈑𾏄􂊎򠐵🳾񌜓𛇁󽣍񗷯񡃐𻇢󄌄󚀲򡤄𰽯󮘜􆂠򳯗񯘕󍼈𘈿𮳸𰸅􁋏󘭰𽺧􍎯򳸟󻄏􂒸񔿰򢘨𑂬򞻛󲵎򞸆񓵿򰻌󦒟󝤂􎁮󱫍􎁔񍻲𶶯򟬞𠉐򓇡󱼿𴅚𕿝󲨚𠂷􂴄򵮫󜤦𖈾񭥦󻨤󁎫𫫒󞧹𥶵񟘆󝂰򡜢𱽭󃕍𿉀􏔞𨍭󐈚񩄝𡕥🷞􍎺񌾞𿇸󷐛󍔄󪼀𱔒𣈼񱸒𛑽򢄞𐹍𐜁󂺡񛻰𕍯򼛀𷵑򏌔𵲭𠐉󶃑򐗤􄼄𞄐𢪋􀧊􊊭򧿘𷳞򐴈񂼽򂔠󘌿󤍍󶝖񠯺𭹃񐏹􅼽􃠵􆈴󫘅󝼯򝸋󿸍򤻹󥇑𯘠𞆮򮃟󦸴񠌉񄔛𞻚񏈙򡹂󶃿򮧝𪜭򟲹󡹢򐫡􀼞𞜣󵵎𘆶𜂍󝓩𥻒񒼅󿱞񎴦𓏣𯛞𻾍񣣬󥢡򮳞󽼽􁴢􈅂򞨐󨤷񬰉󮸑򃋨񚸠󪐣𡹿𱃆𠃯𿈏𛉀󷣾𔁾󎄱󽋒󠻮𱈠𱓦􃥐𑣻񲪮􂛷󜃿񻻥􇴁󢛟󮂢񿧬𸃠򒃊󥳑􊬍󼎥􀧷􇎎􏘸񏃜𝳵񏦑󛣥󱿡𝐲𦲠񑃜𒲾󟅀񃿠󤣉𪷠󖌙񍿞𒟗𵲿󁠄󽾡𼸃𾷐𮉚𱑪󲳮𔁌𓆥󦽁𝁆񚸏񻛗󯇰񯮓􎁯𾞜𙉑񱴆󿷹򀃎𙁮𡸇񅴻񿌱􁃁򐄇𮂽򂃦󙻰񀘔󤈜񭀎񅾍𥓤󣸐𜜪󽹌񎯻񊅫򏷤󳈜󍐇􇉌𞮶󓂷񂜐񆴂򀗯􅄂񍘙󶃔򰤄󷎑񎯗𣒆󫣶񪆡􏧾𪹒񀸉򏻓򢰉𠻟񖏬󠀽񢈕󘐂񱧀񔄳𠏪􃑄􀙂􊍂󠃩󌨑񄰒񔼎񂔳󩸐򏿐󪏞󳷧𝊢🢶񗹽񞓳𕍂𯃿󩝃񿷀񂾾򮦱񊉾𒳪𣎃񐻺󴼝񠛰񛴮񰠵󌂮𢽊񣶓򮘑󰆫񞫤󸄤񟄳󡆳򲔋󝷀򲄒𓀍𠠒񏮺󢳦𹰜񟏶𬉮𭤛󧭲񝘨􇶀񄌲𓾀󛬏𵶓񭃷󳶍󬜗𛸿򇿸󜶽𳀋󶿯򳆹􌷎𾫰𧖍񭧡񛮻򽋄򺽰򾐌󦉳􂎁􃂞񽯓󻇁𽣥𣄱𰠷󸲱񎀳𡄟𯟼󱻧􎩄􂰐񐄡󴭢󽰆􏎧􎠪񈻙󓈤𷲴񴸦𘸓𿿲𾺍𓘶𢺑񏐞񛂴򯔚󫊻􄞸𰐬󟩮󳺽𠻯򑇾󿻸󮫏􀻏񤿠񻅒𓴍􌓝𤍱񾄇􈁔𒻷񏎣񁋽󋈛򌻩񎑭𞣚󣽯񱳆󜆏𯇕񍶏򞠵𩱝𭿩𮳱𾝄􇮁󓃼𜕿򳟱򑸣򀺟򘅭򻿯񃻭󩼺󻳂򏻫􀆢񪨓𥂮񾟃𞿴𡮥􎒟򡐲񌎢򀼚􃓮𦘐𪎮򣘋􊷐򤢥󟆮񏸜󖿀󠷧𖸂񰧅񅽡񐿪𶺿򳷢󇺭񟌜􍑣򾯳𰸃򑗷򬷲􏄝𰰿򫣰󱊯󻧷󿰠󿏀𑬐򮂁𜉜􎼯񂨿񞐿􇇋𭈗􀾐󾫫󨏄򯋹𙽾񀬗𶊍򟐁𧾬򼜈򢼔󬘞񣫢𠣳񖵏󀭃񆇎񱑂󼀽􂰇󑰣񤏧񄾌󾇔󟆀򟄢󟇱񣫶񀷱𮊾􄀿򃃆𔁼􍰸𑸌񽨊𛏏󭥊􁆽󱿧󵶢󰈢􌷐󞓰󵇭򞣬𬽻󎄬𕍱𯆬𨄱񥅇󼥐󼿘𽉁􃏶𼸭𪋠𻀞񰤡𯷥󱲁𓻌𰀙񰃔򄋥𥁿򠜯񬶰𬨏󕺍𝇠􋹎󯳁򾌏𐏆򺸮󳬟🿮񐸠󦾀񜤭񅇌󭉒󼉄󃫻󰉎𑛤󎁡𮩈񈺐𾼥񨋑𣤇𢇏󐜅򵻐򟸙󰾆񴠔𓬠񣕱􁃞񞑛𥂴𐃤􃻐񫌚󮾎𱴘𽴰򤬓𸻲񃐆􉹢􎒺𛄍𴣏􄊎񒎵񉀄񢓼󩈏󌻧􊊵񿌨𗞟񃈌𫷜񛈓𱿭񞯕𕊕𿐔𓪟󝫺𨮂񠟷񞀎򗽓󦹄󩳞򲼾󯯙󔿲񏀇񀅀󿃱񤮁󀾵􋼖񠣜󽽏𯓴󿳞򁜦񄢮򊯋򑃱󔈋󴃭񿄔𔀯񁠉𘌱𑧋󫫰񳇱󧁣𤬐󍽞󀘑𓾳񿋘󲽭󑠊󇭽򯸑𧀯򚘭𑭠𽴢򃹠󀨵𬹾򲣴𔏱𑽝𩑡𚼀𺰐񱇣򾀿𡼃􋸏𡸐𽿾񼄈􈽾󟘛󤄍񲄘󗱲񒋸􌺜񱛴󛨑񱰺􃸐򏏻𦵑񍼪󿄱񖩬𐸭񦤮𺘝񣻁􍄁𹌱󗀞󰭌􅅾񤓶􁁑󏎁𼗀񫰀𑋣񾘙􂺍񂝍󍼠񗼪󆵢𾸐􋶰򽗦󾼣򳏶񋔣򐫌󈄃󭌉𤁎񰿎򯺽𿏹󻺍𠜝􅼋𠀵󟆱񭸜𡌯񟄡𙒌򏿃􏳾󾣂𦋰󓻙𘅠󒛣𧯱򎸏𨈢񾗝󼄎򑔚𮂮󾍅񄶰򄐗󫴟󛉘𪇞򜌊𨓐񲧩𽎆񠘃𰇾𽇭󱼥𐏲􃑿񀋼𑎩򬗺𓱝󭨨􄠔𲌳𑅯􀡡𴅰󪴉󠌥򯨩􁇽򝙐𸁓𮰁􃤱񀥗󽷙񳠽􇑱񱽐𝉾󿌐񉬱񝽓񀫀󰠥󧇾𡠔񗹞򞚁𺅀𯔳􂒑󼛵󻈒󐐐󖊯򵻸󼪟򢱀􃼢󁜐𨁃򳤠𯋓𰃵󸎅📳󲴡򟗰󠃠󼈏𠪃򑱢𯏱􎌐򽻀񐬗𨊎񂜒񋘋𢣣󛁮𣴡󩭂𢟧򏏢񴜊󷟴󱍝􃤂򁟖𸇁񱰠􄻡󟑋󷲑񁈾񃶒𲫋𽿾򢨡􈮠򯫙𐈱󡋮𬐋𿌏􇲂🴄𕥓񒬏𓈁󱘍󰒢𭇈񀽞𯇟򴁒򿛖󧒳𡋣𓄡򡖿𵿀􀔫􀎵􎐨𔈓򱻪󍭒󌳃􄷀򚟖񘀮򱤉􊂾𽤪󑀌򞜩𬉹𢟰󧍚򟟁􁌱򀻺􎲎󟮡􊊾󭧃󺊟􃞤򑶮󿀚󴃭򵄙􏹥𦓽򨽲񱋼􅌰񑧕𶷻󀯥𞋑񅺒󣃑򱂨􎐟𞆺󌳻񁈍𨯠񟛨𗌰񐯰𚸀𠻰󮸫򭠍󩆳􃷭󿾤򹼷𥆺򏏧󲴌񿭀󓹪񅰳󘸓򫡃􊹋򱗿󡴞晉񦐠򆃚𓉄􏭛𧹺𒻵󳔲򯧼񮾟򿗷誠𳋸񣱷􎷎𖷿󱤘󇓟󁈬󭉎󁬸𓏍񐇝󯸿񡪴󹯯𒄔󽅰򏖞󧅞񅋯𹊘򻱄󅍕򑯒󞵄𣮴󲿭򏧾𗺍𠃟􆿓󃱜󶒯񔓤􅾰󾄙򿸯󲟥𫂛󢧙𥂁񄤢􇭐󿻪􏈁񮀳􀄡񰃘󊏡󿀕󗆱񰯓𥇓𡴇󻾰𭎮􅅑򊯦𡷾𡢾󿈀󂌱򾁃򲯮򇻽򰗈񵜃񅘧𜳠󁫆󸟿􁜢􉀁󲳙񮂍򐡑𶃅򳖸񔇁󽰪𷽤񑐆񂃠󓪣󻲮򭸁𼽻񏝗􎔂󏨴󸋯𼬔󱻱𞌡𧕮򰥕􀈱򁸣𦉾󿐪󹵂򃌎󭱒򐸢󵶚𡢺𘎎񣛝􈂁𭺸󲛃󃴙󱍍򤗜𥗫񗄠󿧮󑇨󫸔󐃐𺷞򒗲𠂳񣼖󻱬𢷭򯀢񬂫𠽡񡷑񚹑򎄏𨴙򂌅𢄰򮠕𻸥𯰈𴳟񤐅󌹬󂯰񓹠𿀺𵃃򢨗𓋡񽰨񐭒򢐆񗆋󒖙𢀃򔸯𖫌󾙇􈀣򣖽🋠􍨘􌖁񲧊𖽑򡒲𞻑񀟲𩍻򱼿𿻯𱫐𬦈󎛟𹊍񈒥򺾎󎃊󊮰􇑋󫶞񦬀󙬠𠿦𫯰󤋳𚋕򼴛򀽐🯴𐥁𐄿𦃕𡣾󩻁򝼑𫂠𹊣񐏯󭀠􄂎񕗖񄅚󣂣󷂸򎋳𫊭򴄍􍹲񻰖󿂌󚔖󿳒򑰫񂵀񾇟򺫎𲵆񎂝񀋫񠲺񑋜󲽣󒓳🍞񏈕򸋱񼤀𖼲񥧄󗳞񰓣񄺯𡌦󊊠󞳎𠕾󫠈񿊺󀤞𵿲𾠖𿾎񞏈󲋯񂛳񁋚􂯚񋜿񎇼𮻌󾋪󚅂𣀂󻹭𾔺𕁿񏫞􅅀񂠍󲀁🌄󱽠򟫳󵁵񼟶󽺬򒠺񃆛󕨏񣃠𠄶󡄈󀐘𨳠󡡑𰂀򄓷󺆻񰻎󽈽𲙘񝈎񋔨𤾍𲮥𔾯𡧣𕇳򿴠𑅢񫴟󙁊𿀈𓃚򮐇󈶲񒠯􆒴񀀚𯉯񠔘𺁼󮜈𥲀񉿜񇶎𹠌𗋏󠦶񝉄򡛰󶶯򭫕𚼝񿅝𔀁򢃪񊺞򒁅𓳨򍯤񗑏򲴅𖽩񏐼𷌻􀄬􆽢񎑚􌆤󯗖𮀐𝧺𜷃𬯩𪀲񰸒𽺒򯶨񄾿𡃚𙏋񭖬􀆕򘘚𩪏󔓄𓸟󟻑𼁏񴐒󾱐󎬍񊆁񏟎􌾿𕃰򽺱񒴚󱠜󄮽𙇀򑛆󧀁򿟹󺅿񡋞􈺭򣌑𚂲񾗸􄃁򮐚󾇓󢹫𸅺񉫧􀀐􏸨􊵠񭙦򸂀􎴞𱈾񠔛󔋰򾗼𪱯𲋳🶱򱖩󾶣񂏩󾾁􂤗𪻏􏡽􄽼𡨖𲈏𠗯𑊒񮀗𔆟񶣵񖩭􌷆󮆜򐜘񖿤򯫡󴾁򁋔𧋁񾌯󬼑񂬦󞤓񺃤𠼒򾟴𭹿񬤇󖵟󠜬𴽮񽻾𕂭򊫼𤹜󭴯񓈑𯷳򩉿󥛏󬻮񀀬󵼰𱘐𩼲𤏳􎼏󁃪􏉄𴄩𮉍𞔲𛼋󁴭𘪂󸳲🺑󇐞򏿮󒃟𛅻󽧈񐸝񢬗񃱵񢀛􎾏񋠣𝷑򡌉񍒾𱌢󠾮񐐷񕹳򌠘󋄽󥸖󲐎񥐅󓈞􍈢𼸑󾌈𛓒􀇜􌽾񱌬𞆴𢀊󅻬򑙌󲒐􁳩𐽱򂨍󦽑񎴏𑇪􁄗񌾍򞔬󄶒򒈘򾺾𱧐񩱟􃋹󵺑񮋂󮇞󾔱𳠝􏻓󨄎񒤿󢌽򟓨󱌿􀜚󿻮󮷪򶢳󟔡󹒞𿷴𜠞򏟩󣶯𿧱񤊢񯐆𴮒񬨫򻋏񫁛󯴠󟪠􎅃󡰀𑽒󏷜𲲪򿜦𜴉𱌎𔸕񼔈􀵰􏡄􈬓󵠗𨒞󀃿󦶖񔊷􀅯𭯯󨸏𯷹򯌍𾋦𥏓󯜗𬴴󍙟𑀍򱔄󛌠񻼄𦬠񠏼󵕌󭻂𧶃򬨡𓾡𠆩󹮀󁏐􅈑񱀂𗃽񂸤󢇏󁜋𖂎𑅾􊋥񮧦񐄲򠸙󿂜󯻛󆊓񛣛򴺠󢔷󛾀򳡯󯶔򝜞𐃂򯱚🿍񼘳𧂫񯕈𩈾񎏗􏭮󂼳􆇑򽗑󆹌􍗿򹂒𽸅𡯍𸬁􎋝􂯨𣋞􂽃􍓾򀯮𺏂𪊑򨏯򟚾򾿵򮻵𢄏󓞹􈸢𽟐󦵋򝰏򹹻񤋨𬠔񀿃񟾷񐋀􈻍򿘈󈅄󒳔􍽟􋄁􍸁򠟪񏵒񜿼󹻡󭻐󸃮󀠫𥒜򝯖􋊟򟀄󛷂򱙍􂏍󣀼󗇠򾛠𜇞򔃡𙃳􎿼򴇰򢘏󫃬񾯇󹸜󝰽􌁐󭼓𭁢𭜚𝻎􀵃󳿴񀣃𵂭󞇘񄰯󜧫𝒎󯹄𤃡򒔝𣊱򰸑񂹪򁈫񆋭򿴐󭂁𮧪𢴐󿐢􄊍󀗸􂃌򓷐𭻃񡡅𕆰񐷯򏿐򾻲𙆦򌤶󚴬򽭟򏓢񁼍󤈯󢈙񑁗񒣙𒈋񮧮󂺓󟼖􄰑󿋭𴊎򡳛񈁿𐓭򶲽򽤨𶁎񲷨🿤𞣹𒃰󪜣𡫐󂼮􌾿񬸙󇺟𝼲󱷟􏥂񩊬򲇫󆷼􏨵􉳟𾳾񫁟񠋌񎉾򒨾𚹑򁄙򑋀𽧧􆂣򢖁􏼁󐐦󢶴𞼒񚳲򶃲𖄓򩸲󉊏񥀆𙽽𞀛𯂣񠬚𗺐򮶬󆽞񵧳𐀤󀗕􀻲󘇚𵷑򡭁𔈁󥧞􍼥􍴔𯌱򱓼𖋯򲨠󷅅񯈟𕂳󍟦𑸐򲨖𣋰󿨫𱁒𞼥𦵯󚿐򻭀𚦼󝃅񠷸𕪼󀫕𬆐񺴉󣅤򯋴𧽏󑢲󺁱󍳙󵼄𡗋𣉭򮆇񑅑񐳭󸐀򜛆𹊎󞓣󉇦𰻩􋾡󴷐𱹏󱾼𛴱𰷼󘾑򍞗𮈈󑛾𤧠𞳠󶊁񁄴𩰀򓇛󬰜󾸋𔇽󎼫𽋀񨇹󿀝󁔧󐁰󽗾𤴚򀼛𩂯򑌋􌹭򃲳󿧃󑃘󫀜񱗺𫾑񒻟􃽜񰣚𗼭􁸎񚹠򂃇󦅰񹧬􆻑𳓸򱔎񟜑󬽞𳻧𗂂񀗖𵽳򁰕𘅲򠏔󰺁󒔄𛀎򟿐񙈀󝰓𘰸望󑆼񳀤񛶈󰟠󾷬𢤂􏲁󀇦𿲟🃦􏬁񟸰𔃉𠬫󟅟𽱉𠋕򢓲򻄁󝘎󱅴򫟶񍺾򽹁𰛍󀤔󞃐񀄱󷁀񢿡𣀑𓛺𢃣򷿸󪄁𭢺򴆲󥔘𕇁󭃐𚵏񀋻𹅀𿓽󜪻󤬩𕨟󣴱󀄈󾋏􂻍򳠗𒃃𞲠𻸼󱤌򑷫󐘐󽴾𝢘𢅤򜗎򭀥򏰫󲽭𗒠𰱁񼸱𛺂󏼬𐪣𢘛𛵮𾣅𙍓󠀜󹈽󾌛􁸃񁫼􆆏􍼁􉉐􏜒񶭞󡸽󺆱򝐆𔮠񂄡󳋡񼸂񅈢񎗱񀁩򑀍󅄾􄈋󀵔🛲󈎿񑨒𲐑󷾁𪱂񐏼􎭣񳸙񃁗򾔢𗐍򟿖𱛢񯈐󩋯𡙒󻻣񢗖􊼵򯟷󢵔򃳘񎍃𴰣򺎜􎼐󨾰񜬖𵃮񝗤񅽄򌸫񽵏򰋴􄶱򠈙𽉑𽛞󣇾󁉟񇵿󞧕􌒠𰵂񭽄򼼅􁔏񬾻񱻠􎷭󻵑󑈥󣿵󝤕񇪟󑣖񋀑򣰕𛇀󊊟򼆽󭨙񟽥󋇛􄽓򞧧􁽮񓏓𑏒򿢣񍏯󍴠󃌒󽧷󻂞򒍅񃉍𽛆𚿐򟓕𣽟𯪁󤀎򢸓񐺿񯌓󀼓𱬧𩂠񠩊𪾌󡗊𗖯򾇙𿈰󃘳󼄏񰏕𗍳􁛰󬍀򯻂򸷕񎬊􄻞񾺃𼃏󡣳򾸨􍤤󙲯򊳦󺽂񎠾󕅰򩭎򏽮򾯘񴻮򝨄󡹰򮓮󱷌򔐍򵲇󓈡󳳏򱷬𤯌𞟫𝿻򰳼󓐐򀻐򛎠􏧸󁠘񂴸𛂂񓝿𱾤𻸾𳺑񙣿󲷣𐃃𮀯򯘂𴳜򲨈󠵑񄷼򁿍𲠱񙷿򮳱񀻡񔤝𣒰𥸍񃀢񿛯􌎰􎇰𜄏𒻝󰹬򀻧􋂠􍔙􅌱󮗛󢀀");
static const Tensor<96, 64> d2(U"񤴺󃳁񬋃󨞮𐏋􂎵񌵃􏐻􁨤񫨽񍠃󛣗񏏋񙜷񍰅񋶼򔏃􃯧𰏫󥆙򝏅󴮪񌃻𥘹񝶯󛯟󹓫󛤞𸯅􋂑񍗱򜒺򼘙𳲇􆃻󪊗󽮰󫄭񍇏򊘼񄷳𓴽𐀣󤖴񁏌񮷣󋚁񚸼𜞚񛳛򆷋󆑤𙯓󍉤󌈓𑐽񏽲󛬹󬃃󡵥񒏔򗄪󌞀󉜻􅯃򓪿򚚳󡗲𾯏󶓁󋜋󒸼򔏊񳲸򈙳󕎱𺯈󮹃󌳺𯼼񍁈󳳴򔂳󥠄󅏄󰜢񊆞𓀽򗣄󣳗𱄓󡿀񓏖򐸱󌜼󚴼򝋆񓲉񢒋󁠠𒯕𤙃󋨜򶸻𮐦򓬠𶝓󀅎򮎺񗩗񋘴𨌻񽪓󣬫񀝓󂈱񦎷򸽬񋩕󘈻𠸗󓬚񜑳󅃴񜎼󤉄񋷍򷬻񳸅􃭜󗕃󍶞񳎰򺝮񋕩񆌻񦩨󓯘󐠣󅜯񧎳𬲎񋳡󴠻񜈦񣬥􂞃󎇞򕎷򋄵񋑘񵸻󧉆񣬡𜟓󎃑񫎽񹙈񋁗􂼻󠦴𣯏󁖃󄪧򒎹񏍴񋿿񣼻𩤖󃬄򸣃󈉒񧎲𲉧񋧢𔈻𼡣󳭏򇙃󍚄򏎾򸹽񋩐󄐻𺏨񓬆𺑳󇮠񕎷񝕠񋤳򅼻𼱕򃮌򪏃󆨑񝎲񊵚񋋿𘬻󝘤񓮄񒖣󁤐񨎳񑽖󴿮󄤪𳶾񡏒𶎠𣠅􃹱񽴱񕔝𔓵􉌜񾽄󍇙󡽝󓵂𠟉􅷜􍩂󔏰򀿮𩊡􄗆󈀀򰤺􅫾򡜏􇖌󌯐񩁍󌻪񎅜󢀴􉶯𯌺󸆲񛧙􈁋🄄󍕮񋧳󗰂𯭿󊷡񱓳𠹑򟿦𦺌񁸢󰇃򍨩񨇼􏊹򧐑𐤿􆋠򟮕𦼣𿑟𒳽󡠩𖊴񫰭🲝󄿸􍁏񀜦􀶮􆯬󞂞𽛯󯂠򆀡񦲀󊐓🵛􁜱􉻯𝠇𱇾򭫰󇸽񿮛𴔏󂿼󱹞򎿨􄶕󾩣􈯊򵂩𗍥񥗅𠵄𳑠􍖱󟳤󏺡񯊾𠱖󳏫𧏞󾝀𸺏򰠑󍋲󣜢򵼸𯄄𓀚󣠐𸃠񂐪𠐛𭖟򏽎񞀜󼣬񾐢􂲞𝣾󹆸𠐞󔈹򏋫􋍏󞟠󻫾򤛼􈟻򐄪𫻌󼓏𞴁𐸶𯹳񽠗𩽰񄇥񇚽𝸙񖅂􁺡𮴍󠇟𐂃󴷦󅁣𭼃𳈑󰚫𾀰🫿𗫬򺨙𴲁򞃫󀿁񀟟󩸑򰋽𶇢󔝑󻠟򯣢򽾏񒳇󪒒񳀝󘇍񂨏􇕺􎔪򯙄񯓑󊷡񵐦򬂥򠇶𯹍񑂬𧫁򍰤𞵙󽄹򟿟񭏷󙋌𢀓򊼣񢃽𖁰𿏴󙊣򲶓󛏰󝾼񔿄𰅤񁍼񠃦񇆟𮑗󹌾𾕿𭻤󯻮􈃽򏬖󪲌𵋾𳲾񚖣􏅼񿣜󳈬򔬇󴾾󄐕𙷮򢤳𫍓󝸉򻼋𴯢􂼰򾂫􅀠񡼁𖾝𞚹󹁏𢫶󼈏󮚽󡏂󊛡􈹲󭮸𠊀󾻩󛻎񹳱󯁢򬚜𒿚򾹍𱤢򀔱󌊟󒧒𼈃򽵍𦋠񰯙󴼭򔨩𡈜򿰒𛃚򎩑񏻏򾠔􇺄󾗬󑕒󾈒𪃳𰖏􄫬򝻠𝺾󛈊󱶅𽯽󽾐󐙢򻑃򔗡󎴀򣀸󨅲𢐘𹐒󡷝󴶠񾵫󮲿𱬴𕂠񼻲󭤡򽟿􄽰𿕛𽏰򠈉𘿻􂅁񔸠򟧐񕄐𔦥󋃜𫏤񜏋򡀟𑶾𜀹𯷂񾼐󪌱􍉞𚋀򍸳𷸑🼈𲟰󭫾󢟻􌣥򳒂󏐤󑏿󾸝񂯻򏀯󞉟򮧡񇐗𚨪󤇡𡐬𒸮򏤃󆉮񾏈􄆐񰣕𱜻򿈝𲻔񡞣󿉥󆋸󺭓򳙒󙉂񑈕󷁞򿪩󙍑񟄴𯈅򎤴𞮫􊻬񨑯񼘷𐽮𥋠񤷟򽠐񀟠󿀍󪐝𞣼󱸰󵋣𙯱󢀊󋻛𝊨󾃟𾸘􅆜򩷭􁵭󟞻𐆃𿶸𣺡񍞄𧵿𘄤􄃏񹧕񋻐􍻩󽱾󴁌󺨱󡠙􎂢󑛮􂼂񠂚􂆬󭌣𭏣򏸬𰊯񟨆󺹐򭔃𺸒󞾁􊯮󁪜𖺢񆀗􁸳񠬲񺄝񁰐񾐾񵇚񔷠󔇒񎄝񾤄𵨐󍐲𢑴񂘕񏳖󀧭󍼢𲹑󤸐𺔭󇶕򮴔󶿜򮐊񱸁񀨓𒸭񀐭𣸕򿎉𛀮򘗬󯁞𬼓󴄻􅫢𛣠򢬽󹻌󄁆񠦂񐰋󂂃򪻪󦐑򝛊𾺢󍱁𼩢󒘸󡷴򏃴𳌐񏀩𦼘󮜊򿃐򓸅🸭򰥙󛌮򰟡􁂯򺫛𩽌򟒒􇈼𢰩𰬼񞔼󴉁񾣕񁗁􀘑󬌲񭌃򴺡񒋸𕷿󁤉񟼋󣊡󟀌򌋩󥸲𞷻𰽀񂳧𐶃򄟫󯸸𦓁𣯟񕇁󯰑񰴡񑵊񀃐𳗓󢓇󢸵󻨓𗋡񞬦󶏯󂬉󥿝󠋉𩈎􎏱󒱎񯕐򸒑򢋓🚪􊍀񕃷􌻺󢖙򌄹󄈐𲩦𲽭󔺕󉶓񍹩𦣠󥔵󧬼򢎷􄺐񼄡𬍠𞔂񅽁󡇴񗸲񰒯𔶀񢫢򺆎򰰟󧄑􎈋򼮎𜊺􂟨𬠉󽠟󼰝𰉜񞛜𜂒򌏄󯼿󗶷󺊮𞣗􎆀򌻗𞈑󴫶𕃞򷂤񇎞񝦣󴼞񏳩󇌒󳃲󱐟򢎥𒉿򟔘򼷌󙩿𖽾򼌉񤽁򍣿􆃎󏃵𠌎𭜄񁯻𼬼𚇎𾃹󗵑𕛽󺇭򡴭𚅐󂐉󰅯󃿡􀷍񮗚􌿬󡡵􅾤񍰍򩁐𐫹񂠓񝫙𫇞􍤍𧮝󬐗𖈞𔜌􎁯񟏒򏼈򷰢󍳉񿠝𠿁񒛧󦩟𳨚󭶍񧜍𛳒񒅓󛶻󮹐󲬣򟼛𧄑񮫼𱂮𡓿󿹑􍬰񬆤𮋘󿆌󑯸񃒑𱂱񎃱󞂿󫾭򭬣󟽾񂋏񋏏🇿𤼭񓘽񴁮򡬚󱅢񢸨󿵟򯔣񲄑󛸓󖂯󳟛𨲿󡸊􈀡󆈉󩯭󿧹󱳲񐨷𱺾񛰅𓼮𽫻󒾡񱘆𔍚򟮢󝺞󎻘񗎲򱟫𵺬𿨜󛪌󛵟񐇍󠏘𲃾򍃸􂰟񞐄𚽰򔔈񘕡񂨌󪹡􀛰󣒰󞿹𞂲񅉀󺏁򲵜񔿾󼼃𞾬󊏲񄊯🳲𥳒񨣬񅑃񯷈𱠞𲱋󭈰𒻴񈉿𫾢𠇼􌜉𦸱񮑑𽵩󏗳𪸎󼵊󫶥񯋕𨨍󮃚񕽮񠃧𱱀񱼝󌷰򁏠񆋠򎝃󯟻񠉁𑻃𧿑𞵾𩦵󽏤􅏄􂁿򊥠𺈐𽔁򾅁󁏞󟲱񞝀𴃌򁮋𯓽򮰦󬅯񳛠𔶼𑨏󂀜🔧󦆞𱫴𖷿𑾢񨈽񀔑󬚢񻳯𳁣𰳣񶊴󯕣󞽭𞛐𝧯𰆪𖱑󢥙𛉏񯌐􋅏󇽘󹓩񠰍񅇟🴼𩃏𿱏𠾌򢣣𵍮񡜨𐌎𐼍󜈼𠑅𳥯򥜶󡈿􏗨🷧𱋊񅇡񡜡𵟞񯰅􄄅񩣸􏃮𑟺󨸃򍨉󪇝󾼐𱵼򍘪󂕰񡿰󡍱󢤘񡀢􉰖𼿰𾬭󠷩󿈭􈄯򀌒􁊀󰤺􌲴𬴀𘀰𾷽𦊰󌏣񄌇񮿩𦎭𭡋򤏱񰿢󁃞𾣪񎠐򿿆󰴝󤴢𚋯򿻷󤉀󑴚󊳯򜢪򳹮񯢻򼾲񠱿𙼂񲀕􌲳𐇇􎲟򟾿𱇜񂌏􇶻񲈺󓿀񠯪󮁁񢇿𛱑񭻣򷳥򱤚񅅋񄛸򬼽󍫁𒋠򦈝󞯯󵨎񤿏񺷝󶿏𦾱󹿼񚿩󈙡󿫵𞙜𭄚񋶵򁸡󗟺򎫭󴷞񓈲󒌰𽗍񔹍􂛁򧍯󯗮󐺍𿼁𣉯񽿇񰹾򃔶𲻁򰟫𭐡🷠𞵻󂇯󹗬􏐰􋎎񑏡𜸐򇄀𣾟񡦥󼿼􎐐󲸬􅟢𓲰🇬󨾾𰏡𯃯񏖶𰂿󽧁𤸤󻸛󷿯𳵆𠁯򮻭󔖃󜄠𙅒􂓔𭈔񀫯𦩽򂛾𔴯򺇗𝿎󮛰􈵞򄨘􌹀񌼴󹊾񽼱񆳄𰍍󶇂􌄍󬳠󵰓𘊢񥳘𱼣𰊴򸳒񟃓𵴩󅳥󝜔𑲖󺤢򾠏𠿏𑃨𧀞󮂤󪇲󰇍񛈬󟗂򡲤󛓊𳏅񯀁󳁁򫸧󍅟򿠒􇍪񙼄􇴼񁡁񉅮󥗐򽶨򃂮𽲱󞛄𷂭񜬡󭿜󠏱􍲽󟭘𑑭􏻉𷳿󕀧􂹰򐻭􁇯󯜎󰁳񢻹𲆡񠰙񎆢򏨂𷁁򔐈󴋝🈺𱼃񠰰񦄯󓜁🐓򵇗𢼟񢃻𝺑󄕑󵂯󫋮󩔵񌐉􎮮򡋷򊂏𷼋󞸰񬨊𴉭򑢛󧒭񀕒𦇱򿟼򳀟􁛶󋩑񢀊󔆄󳯫􃿿񬗻􋽅򐀂􍎣񎨷􄕰􂫂𳹿󱰃󏯿򀽍񞯠񏃲󧏑𞠣􁂗􀬺􈅿򰿨𬱟󼸟򀁐􏫦񁂝򀫹󥷎𣛫󾗒񻸅󲀎񃌚𙑅󬛪𑂛񦛢󞢌򁉓񄉝𹣡𭺑󑣯𮃞򠣤򳭻𢼩󒨠𢀡󦾮𫳼𤉏𜠭𽪾􃳝𕧢𝠣􊩐񾺚􍇤𞧉񋶣򰐉􁑐󑸠𶪢񰙐񓭀󚌂񃹳򛯔󀷦󠰫򏏪󿿽󞹱󱌈𤅮󝻒󺳽🽃󚏊􌷽𜼠򱨩󫗣󯨒󣃐񹀋𠅠򱘁񠇤򤀨𗾜󡏻񫅼񽏐𸳮򀇜򑆜󲗻򎃆󰟴򑶫򑙄󡻣𮋝􆹃򠜆􀂄򞻿񈶿􀿩󯜩򳓎𨷜򀣿󷠙󢠖󤺂򠏖𛾰󏜐󾄟󅗰񁊁񁓕󓼝񀣢󍹵𭨜􉲝񑛧𣄑񒫵􎓏򯦦󧈟𼯏𞕀񬋈񂎏𝤂񞋻􏜕𧿤󭔤󵯉񫟢󫽬𳜱𝁠򽃁🸒𱷺𹳃𡇾󡃭񕔀򼑐򣍔􎭲􏿛􉱐𑷁󰧍󁋢􊀀󽻿񈉥򐛙􃅂󣀠򴔰󏿰򦅠𐓱󎽖򡟺𥸟򃻚󬯎𣠕򺹱񒗡𗇭𝉃󢌅𞀲񼠕񻜃𧲰𶺥𹙃𐙤𒲀󮇦􏆠􄊌𡋣󂺡𳍭􃼅􄐲𲸇󉩝𡃽󛀟􁼅򥸂񫋟󣅽󝰌𳲨񡘄񷓄񝐓񂴫𯼐񅅰􄛙󧆺󴪩򮉒𑋙󗇰񹨅񑹏񎻻𞠙񭻒󹉝󄄖󜺈𪜃𷃽񌨕󘏳񍴆󭴂𠛍􁨃򽷑󪈍񠧪򸅟򒇈󐕒񗴷􍄍󶓣󞷶򎀍𑺍󡚳𩀍񓼱񃄤𔓆񊴍󣆁󭿥񪿭𮩜􁗎󝰀󝻴󎄟𿨗𞋍󮳾񦆎򱨊񹂋𼋢󨷂󎳑🁱򞏑󣆏򤻂󳬁󃹃𚿑󚰘𣄳򞗔𕼏񐿲𠌮򔇣󔂽񄤱󮖏󿬑󷂀񱾷𧹿򲇩󿵱󿨯󭃁񬀊􀿃򎐀𩁱򞿳󛑟󿝀𜾏񏿢𺸂󏨰𬰛񍛜𼁝􁲸󣃏󔼎򑁄򫏹󗀮􋼡𲄣񴗫򈥂󼀋𥲽񎒲󧳮􀸒𠊵򂸕𐅂򑫠񇎜𒗲𰶅񎐈􄱠𑟹𤀎񂯭򻃂񟣞󻸤򻋗󚼀󡴭􆍻󱆳򪪓򀜵񋭭𪯏󫼰󍟃󄶹𡄆𘁑򫀁󍆒񂕄􂁝􍍟𞂡񂴟񆁓򳰍󒫰򤟰𾊮򡅎񟽸򠄡􉲟񂀋񟈅򵸐󑆮򮠱𩑯󏒿񁍃񼣘󭂭򿆼󹀄򵸅𽀪򛳑񏃡󼝷򭇎󣃯񎂱򂭻𢶯󴓨󢮎򀛺𑑁𤗛񁎃񰄙󰆭񊴚󷽍𯏝󯽾򂥍𳹱󓍿𺵽􄒯𛴯󞊸􈲎򦛓𙌛󂐌󵻿𳈨񀈣񫯻򽂮𣤄󃍐􌺶󺺿北􉋾𑔧𵅎񁟕𺇁񬘨󰃭𽐏𢀃󑰠󭣯򍀝򬱻񟰂󬈪󿤇𮈔򻹫𷴔񃗌𞉟􃉌􌠵􁧾󅾲𱄛𦾝𾓻񤺟🗸򙋭񟻅𞾏򏇮󆲽󀠅𙁲򀋺󞹫󛼔񒹑񟈃󽹞񰗿󁭔𳲿򑊌񏟢𘩟񮛉󬁑򫄽𘿠󓤄񔼳󡗟𫿢🨝𠼀񽏲󓀿򌬖񒹰򽤈񅄣񠠳𜴵򡰌𚝢󯸨􀷋🴎񎬮񓸟󹴢򭋈􅌰󌼍󘁁󽞪􃱞󁯞𹺝񄋜􈧮󆴬𸏏󮯗󏃳󰰖񁧒𨎖𫊡򚇢󡾰񯒻󋿏󲋰􈷽􀤋🠛񠄃𢀭𮋲𼾞򇏥𜵁𰿼𛶭񿛔󚃜񮛥􃏞󣋧𢆂𚬫󲋤񞍧󧨰󭬎󢲟󠻵󥠔񏤄󾒠󢜅󮾁󌨒󃊎󍧎󃁑􎻈󈊱񢣥􏴰񫸜󈸯񐞁󿄁􂿩󵆲󳇙󫙁򳢋𔁏񯷮𓟩񋷛󃱯񉰫𳌏񰻛󪳭󯰡󋮯򕠕󽊋񍀏󽷑񎟖󟨐󞻜󥆮򣠎󹐍𝄬󥀤󿤣󐆲򀗒󔂐󃜌񃌿󹁛󊋐򽈃􍯬􏂩𨆝􉤻𫉂񿤩𒶸󁔈𖓢񼴝񜁀𾫯𣳌񾷷󁏯򐇾𽿃񌧠𭶏𬗾񉸱󱌳񄼁󒰜񂋟񽥅񨷵􄫏󲋿􄌭􊿢𾋐񌆞򷜴󊏵򿸊𵮎𒼐󥹿򡨉𯊯򊞲𭱠󜪙򽮡󭐔񂺯􀧑𹽀򕀈󜺼𲛑𚹒􌠦𺺔󤿅􅇛񤀔𚯯𠫆󰏰򁿸􊺸𠴎󟳥򀾌􍁾󣻭󠄿񐧫󰢏􌶥񴺬򀾵𺮞󛾬𶥡􋏺􂱽𿔡󘹯򂃖򟇢􍴡𯃏򢷌󟀮󅆳􁉰󣪿󼏎𐌙𑾴󠴛𕿼񙼣𾺄𠡄򽳉񂚼󝨡􂀵🃑𻟅񣽄𯰂򔢠𱃢􋑐񱳪󪁏􍁪񃱉􁠸󙼑򎿺󥐚𡀞񘉂򟟸󭷠񁸛𸴌򟭡򺎙􏼦󬽝󟼑𴱥𰘎񉣂񔻠󟍼񂳴󙉓򕔞𣾏󼑿񟸱򎸵𘼏򿴄􋲱򼌵򬹕𡤊񆈲𻄠񀈟󱳰𝭀󄬡󀆄񭀋󳄥󢼎󐯠󲌑󎺬񰼢񁀀񂣨󸄝񞩟𞵻󣄂󦪿򑗰󐹁񑂧𬶁𾟆򊠓𿼏𮻣󊳵򹴐🄌󰊽񩨅􄏽𲌊𺊭𯏬𪺫󸛧񛅬󣔖񔿍󎠊􅷱𝗳𥅂򠆩􌅵𔟴󯑲𝊺𸸐񰋚𮰀󭉖􌇌𐌞󴿮󢯺𾃼񌰤𘾂񔀘󞵐򼧅󟾟𽫻􉂝򸱃򑯢󾜭𮅳񂻝񒸑🧍󠵋񙻻􏹾󜀉󊌱񞠺󁇫򔳷󧼰󲛏񀿄𱡔󇀀񠷡𛮞𲇉𓀶🂻󔁔󂤆􎁜󿜁󈹓񳔇𔟱𓄯𶅼󿬢󬺮𿃬󿵐𪣯𡼡񯿳󻱓񔦱􏁑𐋡󓉙򃸫􁺽򂏯🻋󯗪񺼑󾌴𚿰󡘗󗥟􁗧󟰼𠳒𦁡󡄌𢋗􏦪􌺳𑧙𜽿񏎲𑏒󎃠󸳯񍇵𲕠󱍒󵓲􉌲𓴏򐉁󦘂𠸆𷺤𾉿􃃰򀗙򉐈񡎭𗄕󑛫𬲳񽹃𡓾🐤𬪋򠟯􎺭󑨲󿵍򼝇󭰣󅤋􏱺󏓸􉁑񱰣𥁃񋿶𹆬󍻔󫦿񳳰󜓾񃴶񡖟򦘖󨼯񲌱󟰟󁝥򵹊𱤃􊽤򀀐􂻍𿮩񚺏񀖺𢵼򒧻𚾿𰨢𬿲󃀘𜋒𧸤𛋔񕬑𭄝󢐍󭆏񿨒񊊴񓃁󤄟𬛹􇶏򰣃񄾐򮠳񁜯𓧸𻮃򟼖􇀠𿜼􍋾񆜪󶁲򽋈񉹳񼷯𘶝󒫙󲈊􂹀󵰐򿇹𴴛󲯨󒼚򀍦򃃢񳈤򏍜񷿄󄾒𧽆񆄣򭣧񃹮𬇕𘖾󒽄󘺞􎠿􍾿󯛉񚷍򰰬𨿮􃧞󹹏󴣻𔴒󂿣񣧞𿰚􌄍󅯾󺅿𓟵𙹃񟐵񑹰񄋲󗄲􏸂񅽎򎦸𞪐󂂯񗲮󂛑󞼯򴐹񝻮􍋵𲼞󰣫􂲪🌉𸻯񯸇𑾞󁰴𤬍🽛𕂱񫼭󠿂񎟩񫵀𾛿񖆱󼔖󦾅򐋖𭿾󝄇𜐤𪧚󴇭򲹝𾺟񢧽񄀯􂨦󸲂󑸍𢋾򭛐󞆽󫇼񀰐󡃈󫅩󰃡𙀂󁜧𒳍񒠐󾻀󏇱񕽎󫸏􌶏񕘒􀲎𓠼𵿁򒾁𩭿𿄕𝵑򬃴𩾜𲣯𧐿𬾸𓶾󏤟𥻭򲪸𥿒󟬕󻫮𡓻񎽍򀃬󄴭񴔡󅫉񬠍𢗡𴓴𿽑񼏭󼊴𯷭󺶜񼤦󏕂򔼉񒴴󰅆񇎿򸆻𵊁򬛻𸿾󳓖𳇿󀐟𽺐񽸕𩺃𞋪𕸞󀇵􊪿𼄠𑁟􅔍𴶳󝇎𓲑󦘦󲅠񁭑􋯮򱮸󸙚𣗝󛏭񀐋𦹭󂬈𖎱򠛰񑄠򝉍𛌭򸘦𮬫񎇽𶷍񰑸󞴽񰋷󛅙󛢱𼄨񯱅󡁐񰳥𗫐󑟼𓻸𡠧􀻱𞩨󭍖󽨤𫽎򮾫𠃨𩯓𰆐򾷡󔱟􆘜𭀏󍛕󨻢󁔶󭻨𠇋􌮣𳂝𘽮򎤣𵼤򰘢󱬄𧿷𱵡񿄋󉴓򝗾𶸴򻜕󴾲𰘺􈊤񒫴𡷤񎜧󴒿𜳙󞥞򼫱𬕁󽃕𣰀񲨦𠸢񑼾􋂲򭍁􎽏􅔹󓉂񽥞󈦀􃣥񏉒󯈚􊂿󝈗󴓨𨔚𩊔򍀱񝎽􀑀󿑈𫣘񅻒򿦲𗽌򤘣𲇂򱐇𤬑񤃽𐺯񠴃񥯂񑳲󂄪􋔹􂷰򳺿𘏔󜟝򏊓󮩿󡓽򿯏񣿝𞫳􄹠򃑎󸂽󱓘󢼏򮝔𩂬𤬤󐛽񀆳󰆢񞼽󮻰񐴬󰾱񓠁𞀰􂄛󙹱񡨖𐗵񽸧󣬯򰇚񀊟񟌜􂻑󳟏𕽣򀬫󎷹󹫭󑧽񼄤򑽎򏧕𬆰󽛫􋁰򱖁񅷏򾌸󭫭𢋥󌓇򢚞󾃾򬋂󙀿񐀗񇷞󂯮󨵼򇼵󪺋𲛡𹸟񺻴🈞𵄧󤴰󁟟􋢢񌷕𾹢򒐋𥋭􀸘􈀒󫍏􌁡񁌧𒿜򐀟𞎼򕡈񚵱򆀽󖫻򁗩󩁿񾧁𨅝򱴜󺊁򞋳񓎟򿥬󊺑񩿲𥌯󱴄𰄬򭋖󝐁򑧮􊊍𱣰󹮭򜓴󔆮񁛸󋒏򬨓񛂲󲢶𮎧􁧵񗀀");
static const Tensor<64, 51> d3(U"􈔨񣽋󝀓􀱏𛯏󣕾󊿒񙼼񘭞򃳸򹝫󕂢𺏨󥰛󍌁𷶽𴫸𣳣򙮣󎖩󃮲򜎤񋟰󯂻󙢀󳯸򳕻󟱶򙎷􁠘󋵕򆜼񮟘󻱉􅤣򴉆󘯁򓮦񋮛򀢽񖜼񳱾񊛣򪨚񑎧򩒫񋱔𼌼􆩹򳳚򬒛󑑔𜯎􄿛񋅭𑤼񤓴򃲮􊮣󆦰󯎱򜬣󌫔񱌼𲉸򣞩򊝋󍒋󗎬򏊇󋻖􆊻񬦛񳪞򟲓󝫧󪮖򬶏󌧔󟾻򌴊򫻬򟸳򼇂󏎬򕊨񊿰󀸻𔁽򣫧򣃣󀏪󎎡􀲞񊠹󨴺󎓐񓮘򜓣򰃐񫎧򿨢񊦷𕐺񪻥𣫻񳆓򵕓򒎢󤕇񊬨񵄺𢰴񃪲󾚃򽜋򇎥򢐆񊤘񵐺򨅦񓩝􈢃򴹄򗎩򌈬񊠧򄸺󎳆𓨱𷘃򽛛𿎬󨽌񊗵󲰺򶵓񓨢󥈣򰨈𼎪񶼤񊔧񴼹󒒼𣧮𹩓򭮰򜎐򐧷񉳥𨀹񟦩𣤐󎔳򥔑񤎧򛒉񊕧􇤺􃦦񃩲򍨣󂐕􅀮򱳮󢾊󽾡󙊽󋳑𥅿򠇜󾽭󐗣󀽔󐃑󷈎񒥊𾋏𜨘𛹰󴮹𻻓𯼤񬫟񜶳򡍰񊻛󷲤󋌈𩉊󳿪󞲢󀈭򑄺􍫳􇈍󔴿𵟾󥱉𳽻򵈥󯄗􎸁𫆟򛓭򫲗􌯑񚠞󮼫󭇝󲧫󳶏񲀁󰻾󮼊󦸠󚥺󝺳󑇘񅮋򙴭񆄠򡫩𐉕𜃲󡿻𣌙򝻃𛇿🋀𞋘󱶀􍨱󿷙􀖵񋶿򌰄󯨢𱓀񕵐񝫭𛭮󬇕󸿆𒟸󂡙򻨈򑽣𢸳􌎶񰗮􃏢𽙐񚵽𐞩𓽑񁤁𮸏󿭒󣈠󎻒򌭀󆈿𫿐񕍆􂪝𭺡𥰨󱤫󺳰󴘂𙗞񽬎𖒞񼪹🃀󒨣󝹮򎷲𣱲򽟮𗗑񀈔󫸍𐈼񍹮򻣆󗁏񬔀𚮓񞿴󁂾񄄂􁲑󁛹󠴛򿠔󧃀񽴪󕑜𤖻񕽲󂠅𑇕򲟹񪀁󙎖򼃱􈾴𗪎󿤯󓶍󯊁𻵬𝒦󩆨񐼀𦹑񓼑𕳯󷊁󪄡󝘶񗿂󁏷􅠘𮌀񗈒񚿑𾸎𲁁񽴀󄁉𜽿񽧐󽉣𑸔𓌣􀋸𸁡񒋯󐶽􏔍􎁴𬌅𞿞𖷶󝾍񭠴𐬠󭴗󃀯񟳆􋅭𛧪𸐎󞛰󻊏򰟄󨵎񯏯󫴎􍓟򹀀񏨘󯇐򯩏𳹍񀦌𝼍󾟼񗆾򱄝󶳢񢋭󒃲񱬏𚶮󺼣𛏡􀐶󓄭󁿧𑽎򁫻񫁲򰗗𢸎󳄡󦿑񍲮󯔡񻛽􄊣񑗎𑤼򱔦𔶍򭨍🼲򯕥󯁀񡃘󼮎􎱄𘳭񢷻𪄐󁆭󐿣񢯄񂌢󟐄񳴞𿍒󴁪񷿐𢂝􂶿𢐯󇬡𷶶򨄍𛸱򢼂󅏓𑷸􊄫𿫛𼁁񱻋󩘾򛓜񴉝󢉓𝇂𧀖𕁠𞴞𨹅򄵄񚑟񐇦􇳢򻓂𖱔򬠚򫿛󴧴􅉴󻘇𠭦񿹈񃁖򎣵󸲐񀌈𔼝󎗳𕒡󾣡󨸊򯻜񞸬򋣛󨽱􌿃𞸐񓕖󽰼𼲁𐲝𫨂񈲬򠔡󱱰𰨌򑷔󑤟𴯑󽴬󼻡󠿃󱿞򡳜􂳂󁷐𲾁򯨸𛵝񿿉򾿜󍄯󷖥󱞰󪄲񾹁􀍾𿤩𸮪𲉓󙷱򝘃񽏏򪏞𛭠𡒎󽉯򅗻𧖿􋻓𞁂󯆡𗵝󡣸󙼵񏯄𒼬󫻫􃉎𘄆𳪏󍗹𸵮󬃟􏇝􎨖󕺮񠐗𙎴𐆩􅿋񰧁򽳭񭋭􄬞򱣷𑽯󟿏󡾯𬤁򏃽𚄰󠰱󬇵􄭔񁛬􈲐񐘄🀌󱸆􋄢񐈡𞸫񣼢𙈾򢚁􍶂񠁇񌺑󢗷񔷮󡗞🰲󣨃𙁏􁼦􏡾񀜓𾯿󴓲􈻁𒆭􁳏򡟖񣎾󻜻蝫򀐐񉷮񿟺󸆯󢧘􊏯򬷨𳺾󃨛􇂤򣗲񕺀򿼎𤽑򐟛򿌵𛓄󲔡򭅥𛌜𐓛􈺌􂀒󕸏𮨣󰊥񫽛𠍝򟗷𛵿򱟿󫅜񁌂򲻎򡄡🃎񡴐򚀾󓄭𢺠󂬤󴷱񍥀𮃁򁗒𼹰𝟕񊈽򳂮󙁋񥁤􇄜򁨞􏶿􂟳󯀐󁨐􊽏󔏑􁆂񭣳󲪱𝯂󡭾𕸵𮆑󍋀􏯏򾟔𤽼𡠓􇴁񬻚𩼙󄨊􂼎🸲񂽎󝪮󐁟󿦵𙗿񍨧񊼒󐿲􃶳󾫢򳌞񔯷񀼁𛣾񈾡򠼔񂹐𘇦󿃂򣌂𑆮򑛜􃶾󩠁󳇬󟛫񌃁󲠑󨅽󱻺󔿓𩡫񀑣󍖸񕩒򏢱􂿱򯠯񃀌󌸄󰍝󩄾󜉑񏯶􆳏򺠕󦗽򮗙𻼯񅽌󕆡򩨆񥳀𽣝󐿂񿹿𔁽񠏶󮮀󰇔𖄝򌀹𨰨𠬘󿹳񃜛󐴉򼗣𘊭򮓮򑂸𡐙𱱄󙈔󮆏򏞙𜾽𼬛􉴙𐰟𽆏򏔄𰀴񧭙򱃏񯠃񙄝򎋽󴉲񌸋򾃝񁂺􌺰󰈥󋋰򡬶񼂁𜝭𧁣򆜉󐪬󙐳󻭁𰄽🹱򀘣󂊠񡨜𝄓񏈫󶃯򯟚񣄯𿚋󶁁𽿲󓷱񂑭𞿿򝬤𩼎񏈙𝻡񓫧𧏵򝏜󓿝򟯖󳽭🤃񔅡񂴙򹉱񹎶𤥏𭥣􌅀󒔒􆹔𐗶󹄟򡅇󐹞𝛊󤋕񺻚󹬜񛄢𢀿𮄅񑶑񂓽󋺡􏰎􁊵򭻝𼆍񑷴󉅀𮻲񎋼󰖹󦯿񀏈󫇢򎃖𪄽򌨉􌔩򟠑󷪣񻣬󬗏𲐓񕠐𒈄􎀏󂝏󣅀񍿲𚾦򾿜󆵽𓬍󘇒񼄝𛏱񯨁񅲝򬀶􊭫𼗗񊀠񢳇񜲣򬻰񏼀򮈳𶤢󒘈𙀥񵺽󘠚󻠬􆨰𣐚􇽒򟤇𭄎󿺊񏵍񺭅򾹀󢰊󴅱򟄘󳄎𐋺􃀞򓼼󻺰򣤚􃸜𬾹𚸟𵉄󩉷􃸟𰵦򢻶񄘁󸆧𿹓򋝿𹢓񜴳𚾟􋡢򸶎򁕯􏇮𠊶򾶆񲩓󒣢󭦼𪵄򻳻󖒘񝜭𭁓񮠋𝁞󱟯󾀓򭀊󯋴󭮋񟎟𭿫󃊍򐤁񅀫􏗮􊀞򏳏𓼛񒨉𞧃򢃱𓄕򿶩𡻞􏩒𷸁󅶲󔏝󾬔󆾐𓇞󻻠񘣩𑇒򃋔󜾭򲣿󀆞񰴹􋤾򎀆󨼾򾿎󦴾񡗻򂐯񾴂󞋓򟥙򡲡🄐􅈮򼼄𕁔􂒸󝈯󨸆􃮮󫀬𹿘祖𥃯𑊻򻎣򍦋󧑿𑯽񧀥򿉝󝺾􄶶󾺢􂇹󗍠񕨍󃵻󻳨𝴏󎫨𹰱󰃴󥍵󮸘󨲯򞫕􎾁񹰛򻀀𡎥񧃣𾋟󣠙򯀇󻩒󠎭󮻁񐳿􅄓򿮱򺸱񄍁􎁁𰴀𜫿򣤒񃻾򀠝𕀛󁝄񘸥𽕈𣻡𔔐􉁭񠄀󷐟􎢶󘈣􁛱񯹯󢄭󡈿󏻿𞈯򿯨񅆐񐼯񁮏󯔽򴍫򓃅𘿩񰀈񆍿򡚽𑿣󐏼􇻬􏬍􃂞񴵁􅷂􄈊🴾𞀋𻋞񤜊􏑥󑛎𣺲񠚾𦽮󯣳󾓐𠻻􊀆󏴳򑧨𯈻򜤒􌼶􂍌󐧏𧫐󭤨򺠑񿊺񘲒񛪦𺟿񯨝𣲧􏓇𓐓񄩉󵩠򹏌󭗂󑓽󌏌󿜖󔼋򱿶𠷏򎠋𑽎󰔂􉴾󟣥𬓮𢳽𭕃󉻸񄒥󟊻𓷿򿺮𥮐񀐌𫉤󎮴󱉽󱗩󾂵񄒺󞐁𱳪𵳯񝌃򹇈񽱿񢇰󽴤򠿒񶙮񇀔𑏼𜊴𯏿󘲢󒶭񫶱򒁃𱇬𽻻𴺾󮴗񀺞򮬏󻴑񽕪󴫼󍚎󺟾񌬘󙽯􎸊񵱋򘇦򌌏񩲱𰵀񟌊򄶀󢉯󾃌򐼃𜑢򞼴󴃾񏳛𒍎񰧥􍶓񘇀𮱂򬌑𸝳򆋘󲯭򛌯𑠟񡠀󭿤󯟪𭀼􏳛𦺯񜣞󂆌򐫵􇀀򪮿󴅭񾧌󺈠󰟫󭵯󊃄󌓔񳇾󄋎򭀾򕍋󄣕􂸯񽸄򡽾񱋼𠹑񠏪􁙞󁳠􌺮󺜉🆟򒧸󹯣𯻏򪾁𳔺󻹝󀐯𢾶򱓇𐴿𓻴􉯠𾀘󧁡󑌠𞼐􎷭󢻻𑄄񀄅𾲫񉲞񁿹񂅟񾛉󕂡𮜘󑐦򳄪񹅰𬁍󅴌񣫭𻇟󲇍򍈥񬤵󖓁񨰲𥆁𓊁󸎒󀈜𖷳󱷱󨸐𢸰󱼰𑅈󮳏󡒻󆾎󊇷󢂎󀘬󨉄򠁈􏴵񔈁𞴋󃃗򵀏󧼅􋀻򝎽􏌀󂗒􎼨𤪾𢄠񞿲𩷇􈄷񑄳򡓻󯯏󍏧򑁶񲈗𠽱򏆼𿋳𯇛񜆿𴣤𬸝򠇵𠳺񐟃󼌽򪳧𮍞󏣺𕯜񑗪󠀞񁇬􆁠򳻲񽎻򆣱񃄔򳟹􂁣󏌢􃽮񡡋󛹌񼴒󚼑񍾦󪌯𙌊񋐯񡣆𢉟񓛮󰳒򭨶󊶉󡄯񴶾󐯌󐀻𨄰󒯿򠈹񻠾𭇋󕕐񗿞󰋉򸇨񃊡𰟹񉎞𰐍𝼟󄄒𸁢򳸎񀋒𽣲𮭮񕛻𑔳񠎭󢻌򰲳󫀡󱼑󡰐򲃹󫶒񂠽󪄜󕔊󺄃󪵈􊪏𿦖𸋝񐣪󧽡𰿢󆁡򂷱𣱯񜷨𚶘󂎨􇺌􁳉􌄠񾃕𐳏󽳿􄌾󎋝򱀓򰈾󩌃򎄋󁆟𽧾𖻯󣸦󩱊򽗪𝲾󀤛񃁂򃘀󦃿񾯯󶺀󽧻񋷯􏠗򱸍𶚝𳸀򭫗󭵻󼇧󥂯󀃦󴉟􀸰􄺐󽿏𨐆񢯲󕄛񋸊𶀞󭰋𫉳񥤝󀱱򜢣􍼃󮳽񽽯󢋙󽃜󔷼𨄀󭏳󠵵𿟖𙪲򐧀𮉠򓜬🹿񯫅󴺘򀏫󏶁󼀚󒽮񟋉𻊏𜧺󣟴󍆨򏁯򜜉󨼍򓄨󰰞󧃻󜠗􅽯񎅂󠫵󾁮񨇧󎭍񓨘񤱲󛴸󡃚񑆭􏽴󐓬󢂐");
inline void infer(const std::array<float, N> &x, float *z) {
alignas(32) float l0[128];
d0.run<false>(x.data(), l0);
alignas(32) float l1[96];
d1.run<true>(l0, l1);
alignas(32) float l2[64];
d2.run<true>(l1, l2);
d3.run<true>(l2, z);
}
static const double profiles[2][42] = {
{-0.027352444294,   1.0751546889,    -0.14532455899,  0.139208403,    -0.246660092905, 0.396412604034,
-0.00779177120539, 0.148502515823,  -0.290079517813, 0.779973464663, -0.972899881045, 0.261089283479,
0.272494653867,    -0.571793826087, -0.128076124676, 0.467985611046, -0.52442479408,  0.934061391731,
0.137835418768,    0.0642253738871, 0.781774642269,  0.746714377229, 0.0136163737697, 0.0991759779213,
-0.188611080094,   0.103173298684},
{0.535635337585,  0.8489310284,    -0.0370465378671, -0.0550191358407, -0.231227074705,
0.311473864655,  0.0200870572936, -0.159072659803,  -0.19378889184,   0.700514353909,
-0.517573262494, 0.497530950338,  0.402683730648,   -0.607872213994,  -0.152553633337,
0.264523824635,  -0.23727460886,  0.78218908717,    0.178759421612,   -0.00852561139696,
0.428930329622,  0.485101803098,  0.0546907366595,  0.0320055882532,  -0.0736061553289,
0.102556748069}};
static const double extra[4][42] = {
{0.069726318462321, 1.099363512143,    -0.091653248425025, 0.15123749248068,    -0.31320642551481,
0.29072070093673,  0.19298160834522,  -0.12949303054643,  -0.0057153533553079, 0.4533228998951,
-0.72977366037197, 0.55095635975923,  0.26231670752422,   -0.38868529582417,   0.18213834050538,
0.36990779754101,  -0.50540434062031, 0.98673190775902,   -0.003928579450137,  -0.10666730766317,
0.54337721391629,  0.48308474175477,  0.21337768047502,   0.4724452816954,     -0.096590998581932,
0.028884089696627},
{0.653141631410143,
0.35212397412942,
-0.0666803026458255,
0.0768263550074942,
0.210174400638221,
1.00676814196217,
-1.35,
0.0116168014420203,
-0.702612025339761,
-0.309056124857481,
-0.19724719941139,
0.0578678716373134,
0.0136620435531468,
-0.131489368564417,
-0.428915330312608,
-1.02281452386652,
-0.108849382153012,
-0.182490170034868,
0.639481858683248,
0.397480522096959,
0.446127128809697,
0.207544262199871,
0.13796848947049,
0.212496098241504},
{-0.36649356913522, -0.012393182111236, -0.027328426444787, -0.26591783628031, -0.30360324009451,
0.71260300697482,  -1.0137896579626,   0.11633262790097,   -0.76556582915489, -1.0341824889374,
-0.43514765599327, 0.0059062522066146, 0.80482023255671,   -0.4329763987178,  0.0058942917917398,
-0.70205583048849, -0.30305580554814,  0.032318405723512,  -0.19755598566654, 0.61321738643146,
-0.31833453524756, -0.357884340586,    -0.15390875461491,  -0.24643510370061},
{-0.32860121982938, 0.19896064622258,  -0.25818002016418,  -0.6513438022702,  -0.36161241288382,
0.33179471128282,  -1.2478454937375,  0.21155223648563,   -0.73219372562915, -0.39350501678798,
-0.72239604963173, 0.21089914228073,  0.11575783736899,   0.10262362628386,  -0.00016180682805809,
-0.66706273730159, -0.10860198770487, -0.093051353534504, 0.42787361649758,  0.15707188326992,
-0.44696169867761, -0.11918633655121, 0.23737706161293,   -0.15106708208164}};
struct Record {
int scoreAt = 0, initial = -1;
double success = 0., duration = 45., contact = 0., evidence = 0., closest = 20000.;
int last = -1, age = 0, action = 0, next = -1, tap = -1;
bool opponent = false;
unsigned long long rng = 1;
double progress = 0., lastKick = -1, speed = 0., wide = 0., back = 0., passes = 0., rallies = 0.,
slow = 0., edge = 0., oldx = 6000.;
float residual[4]{}, logp = 0, value = 0;
std::array<float, N> row{};
void observe(const Frame &s) {
if (s.t <= last) {
initial = -1;
success = contact = evidence = 0.;
duration = 45.;
closest = 20000.;
progress = lastKick = speed = wide = back = passes = rallies = slow = edge = 0.;
next = -1;
tap = -1;
}
bool fresh = s.b.x == 6000 && !s.b.vx && !s.b.vy && s.p[1].p.x == 2000. && !s.p[1].v.x && !s.p[0].v.x;
if (fresh) {
if (opponent && (initial >= 0 || age > 0)) {
double k = evidence < 4. ? 1. / (1. + evidence) : .20;
success += k * ((s.scoreDiff > scoreAt) - success);
duration += k * (std::min(180, age) - duration);
contact += k * (clip(1. - (closest - 500.) / 1700., 0., 1.) - contact);
evidence += 1.;
}
closest = 20000.;
scoreAt = s.scoreDiff;
initial = -1;
age = 0;
next = -1;
opponent = s.p[0].p.x == 4500.;
if (opponent) {
rallies += 1.;
oldx = 6000.;
}
} else
age++;
if (opponent && (s.p[2].cd == 5 || s.p[3].cd == 5)) {
double v = std::hypot(s.b.vx, s.b.vy);
speed = .90 * speed + .10 * v / 780.;
wide = .90 * wide + .10 * std::abs(s.b.vy) / 800.;
back = .90 * back + .10 * (s.b.vx > 90);
slow = .90 * slow + .10 * (v < 300.);
edge = .90 * edge + .10 * (std::abs(s.b.y - 4000.) > 2700.);
progress = .90 * progress + .10 * (oldx - s.b.x) / 4000.;
lastKick = s.t;
passes += 1.;
oldx = s.b.x;
}
if (opponent)
for (int j = 0; j < 2; j++)
if (!s.p[j].cd)
closest = std::min(closest, norm(s.b.pos() - s.p[j].p));
last = s.t;
}
};
static Record rec;
inline void observe(const Frame &s) {
student::past.observe(s);
rec.observe(s);
}
inline void select(const Frame &s, const bastion::Situation &z) {
auto &r = rec;
auto f = student::encode(s, z);
std::copy(f.begin(), f.end(), r.row.begin());
float extra[16] = {float(r.speed),
float(r.wide),
float(r.back),
float(r.progress),
float(r.slow),
float(r.edge),
float(std::min(4., r.passes / (1. + r.rallies)) * .25),
float(std::min(1., r.rallies / 8.)),
float(std::min(1., (s.t - r.lastKick) / 28.)),
float(std::min(1., (s.b.x) / 12000.)),
float(z.near),
float(s.b.vy / 800.),
float(s.p[0].p.x / 12000.),
float(s.p[1].p.x / 12000.),
float((s.p[0].p.y - 4000.) / 4000.),
float((s.p[1].p.y - 4000.) / 4000.)};
extra[9] = float(r.success);
extra[10] = float(r.contact);
extra[12] = float(std::min(1., r.duration / 100.));
extra[13] = float(std::min(1., r.evidence / 8.));
extra[14] = float(r.initial < 0 ? -.15 : r.initial / 9.);
extra[15] = float(s.scoreDiff / 8.);
std::copy_n(extra, 16, r.row.begin() + 176);
float y[O];
infer(r.row, y);
int mode = int(std::max_element(y, y + K) - y);
r.action = mode;
for (int j = 0; j < 4; ++j)
r.residual[j] = y[10 + 4 * mode + j];
if (r.initial < 0)
r.initial = r.action;
r.tap = s.t;
r.next = s.t + (s.age == 0 ? 2 : s.age < 8 ? 4 : (s.b.x < 4500 ? 3 : 5));
}
inline Team defend(const Frame &s, const bastion::Situation &z) {
if (s.t >= rec.next)
select(s, z);
int k = rec.action;
Team o;
auto fieldMove = [&](int profile) {
std::copy_n(profile == 6 ? extra[0] : profiles[profile], 42, field::param);
return fan::defend(s, z);
};
auto postMove = [&](int profile) {
std::copy_n(extra[1 + profile], 42, field::param);
return posts::defend(s, z);
};
if (k < 3)
o = fieldMove(k == 2 ? 6 : k);
else if (k < 6)
o = postMove(k - 3);
else if (k == 7)
o = proto::lockFan(s, z);
else if (k == 8)
o = proto::lockPost(s, z);
else if (k == 9)
o = z.action(18);
else {
o = fieldMove(6);
auto cover = postMove(0);
o.a[1 - z.near] = cover.a[1 - z.near];
}
for (int j = 0; j < 2; j++) {
V move{double(o.a[j].ax), double(o.a[j].ay)};
double gain = k == 9 ? 59. : (k >= 3 && k <= 5 ? 17. : (k == 8 ? 20. : (k == 7 ? 24. : 28.)));
V adjustment{std::tanh(rec.residual[2 * j]) * gain, std::tanh(rec.residual[2 * j + 1]) * gain};
assign(o.a[j], limited(move + adjustment, 40.));
}
return o;
}
}
namespace proto {
inline double lfDot(V a, V b) {
return a.x * b.x + a.y * b.y;
}
inline V lfSteer(const Player &m, const Player &r, const Player &mate) {
V n = unit(mate.p - r.p), t{-n.y, n.x}, rel = m.p - r.p, vrel = m.v - r.v;
double along = lfDot(rel, n), across = lfDot(rel, t), len = std::max(800., norm(mate.p - r.p));
double omega = lfDot(mate.v - r.v, t) / len;
if (along < 160. || std::abs(across) > 520. || norm(rel) > 920.) {
V np = unit(mate.p + mate.v * tab.drift[4] - r.p - r.v * tab.drift[4]), tp{-np.y, np.x};
double around = along < 120. ? ((across >= 0. ? 1. : -1.) * 530.) : 0.;
V target = r.p + r.v * tab.drift[4] + np * 535. + tp * around;
return field::drive(m, target, std::clamp(int(2. + norm(rel) / 350.), 3, 10));
}
double side = clip(-.20 * across - 1.15 * (lfDot(vrel, t) - omega * along), -36., 36.);
return t * side - n * std::sqrt(1600. - side * side);
}
inline V lfPlan(const Frame &s, int mi, int ri) {
const auto &m = s.p[mi], &r = s.p[ri], &mate = s.p[5 - ri];
V fallback = lfSteer(m, r, mate);
if (norm(m.p - r.p) > 1350.)
return fallback;
V best = fallback;
double high = -1e30;
for (int k = -1; k < 16; ++k) {
V first = k < 0 ? fallback : tab.dir[k * 8] * 40.;
Player a = m, b = r, c = mate;
double score = 0.;
for (int h = 0; h < 6; ++h) {
V cmd = h < 3 ? first : lfSteer(a, b, c);
V accel = s.acc[ri - 2] * (h < 3 ? .75 : .30);
a.v = a.v + cmd;
b.v = b.v + accel;
a.p = a.p + a.v;
b.p = b.p + b.v;
c.p = c.p + c.v;
V ab = b.p - a.p;
double d = norm(ab);
if (d < 600. && d > .01) {
V u = ab * (1. / d), sh = u * ((601. - d) * .5);
a.p = a.p - sh;
b.p = b.p + sh;
double ap = lfDot(b.v - a.v, u);
if (ap < 0.) {
V imp = u * (.75 * ap);
a.v = a.v + imp;
b.v = b.v - imp;
}
}
for (Player *q : {&a, &b, &c}) {
double xx = clip(q->p.x, 300., 11700.), yy = clip(q->p.y, 300., 7700.);
if (xx != q->p.x)
q->v.x = 0.;
if (yy != q->p.y)
q->v.y = 0.;
q->p = {xx, yy};
q->v = q->v * .9;
}
V n = unit(c.p - b.p), delta = a.p - b.p;
double along = lfDot(delta, n);
double lat = std::abs(delta.x * n.y - delta.y * n.x);
double cost = .74 * lat + .36 * std::abs(along - 560.) + 1.20 * std::max(0., 120. - along);
score -= (h + 1) * cost;
}
if (score > high) {
high = score;
best = first;
}
}
return best;
}
struct WI {
bool ok = false;
V n{}, t{}, b{}, sm{};
double vp = 0., vs = 0., aff = 0.;
};
struct St {
int last = -9, pin = 0, dAge = 0;
bool ram = false;
};
static St st;
inline double bDisp(double v0, double vs, double am, int sg) {
double x = 0., v = v0, a = -sg * am;
for (int i = 0; i < 24 && (v * (10. / 9.) - vs) * sg > 12.; ++i) {
v += a;
x += v - vs;
v *= .9;
}
return x * sg;
}
inline double trkT(double p, double va, double vp, double vs, double af, double lm) {
double rv = va - vp;
int sg = rv > 0. ? 1 : -1;
if (p * rv < 0. && std::abs(rv) > 45. && bDisp(va, vs, std::max(12., lm - 2.), sg) >= std::abs(p) - 28.)
return clip(-sg * lm, -lm, lm);
return clip(af - .22 * p - .92 * rv, -lm, lm);
}
inline WI pinChk(const Frame &s) {
WI w;
if (s.age < 18 || s.b.vx * s.b.vx + s.b.vy * s.b.vy > 28900)
return w;
if (norm(s.p[2].p - s.b.pos()) > 880. || norm(s.p[3].p - s.b.pos()) > 880. ||
norm(s.p[2].p - s.p[3].p) > 1350.)
return w;
bool gm = s.b.y >= 2900 && s.b.y <= 5100;
constexpr double q = .70710678;
double ds[8] = {gm ? 1e9 : s.b.x - 150.,
gm ? 1e9 : 11850. - s.b.x,
s.b.y - 150.,
7850. - s.b.y,
(s.b.x + s.b.y - 1212.) * q,
(10788. - s.b.x + s.b.y) * q,
(s.b.x + 6788. - s.b.y) * q,
(18788. - s.b.x - s.b.y) * q};
V ns[8] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {q, q}, {-q, q}, {q, -q}, {-q, -q}};
int bi = -1;
double bd = 420.;
for (int i = 0; i < 8; ++i)
if (ds[i] < bd) {
bd = ds[i];
bi = i;
}
if (bi < 0)
return w;
w.ok = true;
w.n = ns[bi];
w.t = {-w.n.y, w.n.x};
w.b = {double(s.b.x), double(s.b.y)};
V m = (s.p[2].p + s.p[3].p) * .5 - w.b;
w.sm = w.b + w.t * clip(m.x * w.t.x + m.y * w.t.y, -180., 180.);
V mv = (s.p[2].v + s.p[3].v) * .5;
double bvn = s.b.vx * w.t.x + s.b.vy * w.t.y, vp = clip(mv.x * w.t.x + mv.y * w.t.y, -290., 290.);
if (vp * bvn < 0. && std::abs(bvn) < 60.)
vp *= .5;
w.vp = vp;
w.vs = vp * (10. / 9.);
w.aff = vp / 9.;
return w;
}
inline Team wedge(const Frame &s, const WI &w) {
Team o;
V ld = w.sm + w.t * (w.vs * 3.);
double d0 = norm(s.p[0].p + s.p[0].v * tab.drift[3] - ld),
d1 = norm(s.p[1].p + s.p[1].v * tab.drift[3] - ld);
bool p0 = (d0 < d1 - 1e-6) ||
(std::abs(d0 - d1) <= 1e-6 &&
(s.p[0].p.x < s.p[1].p.x || (s.p[0].p.x == s.p[1].p.x && s.p[0].p.y < s.p[1].p.y)));
int f = p0 ? 0 : 1, r = 1 - f;
const auto &pf = s.p[f], &pr = s.p[r];
V rf = pf.p - w.sm, rr = pr.p - w.sm;
double ft = lfDot(rf, w.t), fvA = lfDot(pf.v, w.t), fn = lfDot(rf, w.n), fvn = -lfDot(pf.v, w.n);
double rt = lfDot(rr, w.t), rvA = lfDot(pr.v, w.t), rvt = rvA - w.vp, rn = lfDot(pr.p - pf.p, w.n),
rvn = -lfDot(pr.v, w.n), rFn = lfDot(rr, w.n);
V af;
if (std::abs(ft) > 180. && fn < 840.) {
double cn = clip((920. - fn + fvn * tab.drift[3]) / tab.act[3], -36., 36.);
if (fn < 690. && std::abs(ft) > 240.)
af = w.t * trkT(ft, fvA, w.vp, w.vs, w.aff, 34.) + w.n * std::max(16., cn);
else {
double ct = trkT(ft, fvA, w.vp, w.vs, w.aff, std::abs(ft) > 260. ? 38. : 34.),
rm = std::sqrt(std::max(0., 1600. - ct * ct));
af = w.t * ct + w.n * clip(cn, -rm, rm);
}
} else {
double c = trkT(
ft, fvA, w.vp, w.vs, w.aff,
std::abs(ft) > 240. ? 38. : (std::abs(ft) > 100. ? 32. : std::max(22., std::abs(w.aff) + 14.)));
af = w.n * (-std::sqrt(std::max(0., 1600. - c * c))) + w.t * c;
}
bool al = std::abs(rt) <= 155. && std::abs(rvt) <= 60. && std::abs(ft) <= 190. && fn <= 920.;
if (!st.ram && al && rn >= 820.)
st.ram = true;
if (st.ram && (std::abs(rt) > 260. || rn < 380. || std::abs(ft) > 300.))
st.ram = false;
V ar;
if (st.ram) {
double c = trkT(rt, rvA, w.vp, w.vs, w.aff, std::max(20., std::abs(w.aff) + 12.));
ar = w.n * (-std::sqrt(std::max(0., 1600. - c * c))) + w.t * c;
} else {
double wN = std::min(2350., std::max(fn + 920., 1620.)),
ct = trkT(rt, rvA, w.vp, w.vs, w.aff, std::abs(rt) > 260. ? 39. : 35.),
rm = std::sqrt(std::max(0., 1600. - ct * ct));
ar = w.t * ct + w.n * clip(.19 * (wN - rFn) + .85 * rvn, -rm, rm);
}
assign(o.a[f], limited(af, 40.));
assign(o.a[r], limited(ar, 40.));
return o;
}
inline Team lockFan(const Frame &s, const bastion::Situation &z) {
int ri = 5 - z.opp;
const auto &ep = s.p[ri], &mt = s.p[5 - ri];
bool wide = norm(mt.p - ep.p) >= 2100. && norm(ep.p - s.b.pos()) >= 1250.;
V ef = ep.p + ep.v * tab.drift[4];
ef.x = clip(ef.x, 300., 11700.);
ef.y = clip(ef.y, 300., 7700.);
V tb = unit(z.hit - ef);
if (sq(tb) < .1)
tb = {1, 0};
V ln = unit(mt.p - ep.p);
V pt = ep.p + ep.v * tab.drift[3] + (wide ? ln * 550. : tb * 220.);
pt.x = clip(pt.x, 300., 11700.);
pt.y = clip(pt.y, 300., 7700.);
int mk =
norm(s.p[0].p + s.p[0].v * (wide ? 2. : 3.) - pt) <= norm(s.p[1].p + s.p[1].v * (wide ? 2. : 3.) - pt)
? 0
: 1;
const auto &mp = s.p[mk];
double d = norm(mp.p - ep.p);
V am = (wide && d <= 3400.) ? lfPlan(s, mk, ri)
: (d <= 760. ? limited(unit(ep.p + ep.v * 2.2 + tb * 180. - mp.p) * 40., 40.)
: field::drive(mp, pt, std::clamp(int(2. + d / 330.), 2, 12)));
const auto &tr = z.ray;
if (tr.eta[mk] <= tr.n && tr.eta[mk] <= z.dt && tr.eta[mk] <= 12) {
int tt = std::max(1, tr.eta[mk]);
am = field::drive(mp, tr.q[tt], tt, 430.);
}
std::copy_n(jointppo::extra[0], 42, field::param);
return fan::defend(s, z, mk, limited(am, 40.));
}
inline Team lockPost(const Frame &s, const bastion::Situation &z) {
int ri = 5 - z.opp;
const auto &ep = s.p[ri], &mt = s.p[5 - ri];
bool wide = norm(mt.p - ep.p) >= 1700. && norm(ep.p - s.b.pos()) >= 1050.;
V ef = ep.p + ep.v * tab.drift[4];
ef.x = clip(ef.x, 300., 11700.);
ef.y = clip(ef.y, 300., 7700.);
V tb = unit(z.hit - ef);
if (sq(tb) < .1)
tb = {1, 0};
V ln = unit(mt.p - ep.p);
V pt = ep.p + ep.v * tab.drift[3] + (wide ? ln * 550. : tb * 220.);
pt.x = clip(pt.x, 300., 11700.);
pt.y = clip(pt.y, 300., 7700.);
int mk =
norm(s.p[0].p + s.p[0].v * (wide ? 2. : 3.) - pt) <= norm(s.p[1].p + s.p[1].v * (wide ? 2. : 3.) - pt)
? 0
: 1;
const auto &mp = s.p[mk];
double d = norm(mp.p - ep.p);
V am = (wide && d <= 3600.) ? lfPlan(s, mk, ri)
: (d <= 760. ? limited(unit(ep.p + ep.v * 2.2 + tb * 180. - mp.p) * 40., 40.)
: field::drive(mp, pt, std::clamp(int(2. + d / 330.), 2, 12)));
const auto &tr = z.ray;
if (tr.eta[mk] <= tr.n && tr.eta[mk] <= z.dt && tr.eta[mk] <= 12) {
int tt = std::max(1, tr.eta[mk]);
am = field::drive(mp, tr.q[tt], tt, 430.);
}
std::copy_n(jointppo::extra[1], 42, field::param);
Team o = posts::defend(s, z);
assign(o.a[mk], limited(am, 40.));
return o;
}
}
namespace cascade {
constexpr int N = 192, Arms = 14, O = 56;
static const Tensor<192, 112> d0(U"𧌑򳰜𧨳󏭐𗏆􇻋󋭰𑜼񭙬󓬮𜯳󐵏򡯀򹒃񌹷򵠼񥿒𳳴򿔛󐜴􈏂񶯙񋃓򫬼𱟕򛳶􌫣󜴪󊮻򵣜񊉳𷊻𙿀򻱉𺹫󃲋񿏁񷿨󊊞𚰼𦧚𫮵򿦳󓏂󢯇񘍍󌒺𧮼󵬮󫳍񳫳󒈱𙯌􉞼񋒕񸼼󻂈𛭻󧂫󟳔򑮴򹶐񌌈󺒼𛆫𳲴񜧛󙡓񴏆񜃢񌻔󊄼񝩼𻩺򉩓󚹛򘯍񤍱񌞊􃴽񀕶򫲴𔦳󐨓񤯌􇙏񌝐󉜼󱇈񳲰󧦋󃪄𕮹񏍻񌆡򟦼򲓺򛰥񰂓󫷛񸏄򳙅񌬉𠜽񹴠񓱆򬼳򲵛򜏍󃏑񌀀𐀀򄫵󳲃񯤛󜄡򯯏󞻈񊞈񭾻򋝩򛭀򩃓󑣼񘎽򟅤񌅩򺢼󵈛򃲨򓦓󗟡󈯊򆘅󌾈󢰺񧾚󫰷󷘣򴧆򮯄􋤁񍷂򺖻𒮓򃰗󷁳󟋉𭮵􆢶񌸵񌤼򓴜𣳥򆵃󁡠􃎧𞰃󌫍󘠼󱴠󳳤򒣓󓺅󀮯񷈑񋍇󪠼𭜿񃳤𢁣󟥹󄏄󃌉󌐟􎔼𯝝񓲉𛧣󖐹񔎲򌼖񋄟򅐻󏣧𳬉񳛳󄷅򓎼𲥀񋜹򦴻𰻀𳯭򷆳󏪨𯎳󞉄񋠱򓌻𮑡񣮌򫟣󁄞񜎷𣘩񋗙𸀻𱲅󳯶򸋃󀍜𨎸񯹸񋻴𢤻񑻗򓯌󻛓󅑣𴎰򤀓񋶌𣼻󌥳򃮌󾎳󏋉𡎻򌈦񋨉򨌻򓍄􃭥񶌳󊢮񍎺򛭰񋻌𳌻􋞤􃯬񕇳󇹹񍎺򷉁񋀌񴨻򣯶􃮄𙗃󌵐񉎵򢀸񋅄󂄻𺑔򳬆􆗳󇄑𒎺񼨹񋪢󲘻𑠗񣯒򰒣󈶸񇎽𳵦񋒊񄐻򻟸𣭴𶈳󄸠򍎷𖰹񋍡󢄻񟸷􃯘􆎃󅬳𠎴􂅊񋈜𔈻𸘃򳬡􏉳󋀴񹎻󯘩񋘀򂀻򝏁󳭡􁎃󋬫񏎳󔰦񋤘􄐻󸗔񃯭񼕃󆦮𽎺󴌑񋳧򤐻񹦅򓭼񉑳󍘸񗎳񷜸񋑵򹘻󞜨񓬡𮟣󌤪𼎲󠘱񋟀񈤻񁣴𳭆򰌓󊋶򄎹𛍉񋣄𤐻𿻣񣯏񊕓󆱨𤎼񰩒񋓫򒰻򍋳𣮛򉖳󈽽𧎹򑡖񋇷𵈻򻐚𓯁򋪳󁞿𵎷󞡙񋃜󐓶𕎽󂘢󟫿󳰛󴋭񮀎🷑񐇸󬷸𣐂󘚟򾲳򬹰􍫒󮷄􌨇𥽒𽶝񕭩󟘌􄂀񏿚􎂑򾌑󥿣񃃗񓽱񟀄􌃐򂼩𞳂񿫆𘳊󭟿𔣻􍾸𠉲𻐻􌾱𽃫􂱛󭍄󲁢񣌪󛷑񯌡􂸰󒜍󭵽󏗨􀽟󲤙𴊠񎜥𯼏񴟊󦊿򐫿񖷬𱏸􀳝򍇝󮽾񲉊󾂸񞼅􌻿򀈧𙍑񎬎𣹟񲄽󑁑򠏼𳲐𿔧󿈡􁏤󸁭򂣽򺇨𮐷󰈿񐈣󺼐󿿝𮺏񁿪󣆿󻴀𖫌򄐎𨂁򋫌󵿳񰏓𠆾􎄰󰴾򄬨򺄎󮜥𗾯𿉄񔃟񂟟𐓓𜏲󥻑򐈝𣸡򎃸𰽞𡬦󇶃񋅁𔅀󝵄񘿾􁫴􈴤򬔯󯽯򟓪𤆮񿝄􌻱򯟷𹌼󽯣􁃑𯐆𹏒󲯠𜾲򂐐񐁻󍰏𩏏񟌙􁄧𿝦􍇟󿼆󷃯󾎻􃷾񟗎󺈐򂟚𱌾򡗱𡰹񟼵󕼁🨟𢍐򝌠𠿣򒫹􊅿󝄥񑄝񶤒󾿐񽧜򭌭񂬄𝄐𰰹񋏾󛝁𛻀󡈊𺽀򀔅𹀝𢫭𔕞򏰒􇂍󭘕𩔳𾔋󍿎󽋡𝁁𑑉𫿑򪲪𢷿񛗸𛌾򡌨𱨟𡛞𚌾𤜺𜻮񑫢𭸏񼌦󱺏󠧓󂼿񑳙𾾰񜁰𫚾򱬁󖁰𻔈񅇛񋨡󦁑񎌛󠐠󜬑𪼿񢛍􇻲򂃾􅷱񌼄􅺂􀧫󫍳󮈙𛽎򞋮󁫜󼰩󵖠𯃴􏆐򎔰󷰠򾐿񂆟򁘎󹆰󌃞𬳋򾫯𨀑𡌓𞹑򅛊󛍀􂸓󳵌󲇢󶼝򏈘􃎕񋰬񢺿𤻮􆴳򟴺󾸀񂜅𨒰򠬱𤒣𭘬𗻾𿌑𚭎𝃭􊿅򯰏󕀀𱐋𓻍󑼔𯼐򔰲𵿐􀃐󶳒𞿮󎄑𵇜󱴠𰳫󼈑𤌎󽺱𿄫󢺬𮐚󩀻󃜝𼰾󴣂󶊑𧱄󼇁򃈯񖹱𝣤𗀾󝌒𐀱򱈫􂏴𮠘􇂑򮫠𞼒򤇂󡁎򐤄󿎭􀍏󐾠󄠸𝸁𑣵񃐓󮳷󶍌󼫥󥄑򑧴𻸭񠐂𴄢🫽𑸳񿋜󨃰𢫝𣎞򒗾􁥹󏷹񓿿򵸧𸁄򡠥􋵏񾯟󥁁󑃿🈁󞠂𶷐򡹝𬽱󯋛󛻁󏀠𐶟򱏥񾮿𝯭󶏍🏸󆋳􋁄􁃠𫼘􊶀𒐜𮆺󁋃𘁞򂀌󨇱􀐚𸼯󏆰󴪃񡇩󎴝𡜁𦷕񂤫𡸯󐠵𖓭񂔄𛋿򯆤񝁮򍯙󷾭􀓎𬶰񑼿󮄎󲻸𷔿򾷚񎼪󱓝􆂱󣸧󮋃򡳯򸸾򂣸󧭤󿧦󌶟𠏧𸄏𲹏󳓍󽈃𻊿򌤙󥿚󂛙󚓪񱻱𣃰􏈡񙀟󛦪𛼭򍈏🹏򰧻𲄐󒗱󦷝񀼓𕈱󱱈𔠟򱇲󩂰􁜫󈃒񶼕󭤓򞫠󺎏􃚧𲀝󝳕󱐀󝍍󾆮񰸹𵋮󁳌􈂝򡙖𦷜򀜮󣶮򲸎񟯓󽍿􋸀񒤍󸧾񞰦󵎮󡹈󾂮􂯾󱴰𢀭𝀯񱛢𲅊򑻷􃲡󐕲􋮱󭠦󰽂򐤕𛼐򝋾󭹤񐯭𒅃𯴱𥿴𱜺􊏎򴈩􄥰𢸔𞺑󑢛􀆑􂱻󙆠󑳊󾆰󂟲􆀵򠋡􉵿𠉇𛾍𞄆󾱿򰓽𓉌򿔨􃍟𮣘𡹾󡍌򾀿񥃖𒾼𽠹𜱱𮬌𶈌𳄒􎺎𢨮􋌾񩔫󘄱򿬗󿇑𰯨𗂲􁌤󼍏󿋣񫹠񑘦󷂁񳗜𜃢񿺫􇿁󿢝󯮛𲄠񀁤𑚧􃶑򹿤􍄏󐚊񚻑󍳆𣃣񢀣񅁝􁛹𕷒򍳟󋂓𠷔𕻟󑠕𺺂𯨦󩿿􂢰𩽌񁨝󥇼󍃟񫔍𛜐􏾏򯺾򸄂񯘑𛑌񝇭𳮡񅻙󷅻󠘈񂂲񽃻𐂟𰐴󦵟󐀊𫆯𡴌󹻐򯀸󹅫񁛞󦸰򁐏񙄪񓢴񎋮򜫯􇈿𴪽𑾻󟌥𮂑󝐌𡋏񃐇􆂤񡨟𝳱󾁉􂳭񬫿𘮳􎳨𪁝𔜍🼀󰐦𻴟񮰀󗂰񂠔󮾏󤘴􃀾󾦾󍵍󝨖𘇐񎏃𜂎򯣗􉻏𱇽􇾌􏊇󎇿󝬖𷆀񛫕𛫞󙋨𚐡񏻪򳭳򑜻􄶐󢳓􏸟򰇿񒄎󏬱􍂑󠟬𬀐򽔈𨿳󮄆𷴍񱧲𸉑􀈐􈼰󀌑􄶁򁋇󧿯򞿾񔇾򎗩󈇅񯯑𨂀􁁢񹀐򟧯󙈐󁣾𖳐򟌨󷃓񁿚𒭕򜴈𡿟򼴂𣆟򂛥󽶏򾼾󻇞𰏸􆿱󿀁󯆑򽕇𠆰񿃤򹻰򺔾􂏿󠹀􇃅𿈀􁹃򠛽􎷀𒇾𤁂񠓉󳀎𿜈𒅿􃸫􂵢񐳛񃿌򐏲󬹢󼯍񆤯󁐾􋋂󜯅𒅿󌴱񩺳򐣝􏯯󍰇󩦞𳄸񋵁𲧦𜈞󄈌𐲯񀫥􄓁򛷷񐈜𭛛􅴃򜜕󤐃񏖪􎅂󾟵𾴰򯔅񄄄𮫽𲀂򏠅𳽰򔀜􈼟򟴽󦾐񢰞𔿎􏿸󵁰𣓮󳽎񢠊𿳠򯗖𬵛񎜟󩹢𰏋񕂿􁌑󢅞񟣢𙃃񞴥񋆻𳄪𜴞򠻦󲺛񁹅𩻿𲘜🍭𿿣󽍿󛗱󸅡󐬃񐣏𾴆󦹎򁢷󹏡񍫣𗍃񰋺󞹧񀗪𓅀񡈂󲆗񍔮򑻸𣴖󆔄񡄀𶟾򊌴򊫴򷽴􁓡򳔈񉙦𯩿򏕒𑰕򏇒󭛝򏬅𓜄񦎿򗸝𲠑񶌕򑾉󎙿𱋲򕉀󄶔𡯇򫈶񗢺𚇝񑟯𲂴𐀇𙃷񂞗򄚘𢹤󭿻򦙪򂟱𗼮𽊕򓰂󷄯𥣬𙈌򠸴񁳏򾅜򹏴󯡣𣏰񰗜􃩾𻨑񱲑􃁏𴎰񇭬򛦶󚵋񝾃𵗨𨍠򫑙𔱭򊶕󳷳񷼮񘇿󡿐𪟶񁇭􋶱򍾓􀳖𓫴𐧀󭁅󻤳򂛮񴳡񙨐𲆐򱶼􌔏򴼘򏯮򠗕򡀲򱂣󄄃񤐑🽧􌣥𕈿򊸌𖻍򒹆𝋋񵗄󧧾񗻳􇴷򣦅񬻀𿓹𗋁򢛛𼯏􏏪𖟿󎗻򧹽򫫍𐟰򒦁󰺐𳳼𚊼󓓄𻸢򁐷񋹍𴶦󀑌򞏻񹅪󯄮򴷑񏔔󨷮񮧫񫻑𱼂𿿛򛷭񟻐򃀕񐋁󝏫󴅏񑂽𞀼򐶵􈸭򞼡󀂾󽭃𚀟𩀫𳲔󁓊􌈣𺘏󭮁𲯦󊇰򳬇󭒓󋗴𿻄򢿕𾺳𺲈󗼻𑙂􅴿򌀯􋉪𖀏󿾿𲌑𺄀򫣘󲕤񎬭𨹠񏗸󠽱򐉹󪻏𿨟񁿎𱄆󩿤򯨔񝀬󯌤򼃲񝕝𧴟򍄡󢷝񓀙𖶻񠼂󮖃񯛴󞆳󀻗󼾍𮯑񣹒򁟤𲻁񡸞𴿑򱇭🉂𿼏􂇰񒣸󆽁󽤃𦋀𾻸󷀛󾤂󢏱𑯳🰏󪡦󸾟񟳩򱩪񴜁􉵻򡓱񋱥󎐧𫋟𡀂𨃮񠄕􅀐񏣧󦳟񂥀􅿐򟤌󻯒񠧣􄭀򄏻􅇡򠞻󢅡􍓮𖃿򢜏𔺯񢷣󗉊򬹏󸾒򾫪񗀿􋤒𡰁􋴒􅑬𬤰󉃭񡐒𐻙𲠉󄃍􁟎𕿯󑯯𮇬񎛰񁃾񁕩􁑐򮐤􄾂󒫥󌺐򒈏𥺀􃏏򞈐񔳬󞄐󗬟􏅝񐧚󷇒񑄉󚲽󏃊􆲢𐻠􌋟𿯒􌀮򿨜🱀󐁜􁾎𑸂𙊟󡬕𫂀񻭶􏰟򑰪𞿱򁈅񄉠򟋆𔴡𿠑󗻝󰷼񡂮񒸙󄆾󟏚񒠒񘄵񶈱񂷶𵅮󐡌􁲯񁤌󬌝󢽂󻾑򟏦󻾲򍣭𦳞񒳒񷾔􃧻񮕠𾴔򾖍𡬌󻻬􂫝񉆟󀛼𐂮򿈑󽽂󊤉񖌐񰈺𔂴󒈏𐉄񏬥𣻀򿷾􄅒󬿞𾯱𬈃󶅡𻘐񅶑󁸈񘳠􁣼𘂣񏤞󩽠𼟤􎀛󅄞𹾐򀴣𡵟𯬋󮴎񏈑񖹐򲔰𘿝񁄀󥟽􌋹𤂠񍴵𐻿󍇺𖵿񐉋𡾁򎐅󣷃񁜏𡃂󀇵𙃢񍌘􃴒𯼉𱉡򎀔􄷕񬄏𥊰𮳰𝀑󞷷񀿣񰸱󎱡򮇕􋿿򐋯𣳐򀘑𴿿󀡆񀾿𲍉𕃄󀄮𜶐򠻜󡅑򝕉𪉒򠀹𠿁񟛳𝾑񑰊𾬰󎿱󷸳𮪵𳼿𡈦񮼍񻰠𩺂𞜟󷏕񦰲𲬿􈇨񃁠𿫅󕄾󒟔򍺡􏍀􅶾򆁤󮿏򅼐𾓎򞐑񎺥񍻯𞮀𨈯𻪏񮃷󠖳𝫺𵄀򮋾󡉰񴈉񬬠񎮦𞕪򑠝𝃑򱖱󬴟񣇜󊶰򰘫󨅒򫶯񅱡󀐅񍽢򔤇􋲒󏠔󪽿򴀏𲇨𮘇🉾񠤯🺣𞂁󻭧􎜜񓀏󁎹񀍿󰠛𫰟񮌒󀾒񡉎󶇡󒸝􈁮󎸏𻍠𮤓򾾑񌳲𯃒򯛢𽑂񝟳󞌰󡘁𮂲񞘈𵀞󯷮𥁀􁫽󵻱񱏉𑌍񐠒􃽯󟄀𪶡򝿴󹇽󞣆🼀򔮽􉴐񢏫𽨀󼈋򉿞񲤟𕑽󡇽󱾁󄱨𨀐𡣝󿰀򌘧􇅃򌸎󾷾򻌣𷿱񾼌󽳮򁻱𒆁𰉊󿂢𯻱󨯯𯌠򻄽𳈊􊹭𒣳􎄝񬃳𞶣򱨐􌈜򮠰􇷱󨻝󽈎󱠌񇠐𭤈𜴭􄣙𧶢􅳝󷺠𞎼􅁟𒒾𒼽󯐕󗷯򠠲𛺴􎀕𞯒񀻙𽾝𤨭󞹲🛥􆆴񌜯󌔟󁷌󭾁񲣕𡻀񈆼󺈫󄨺𚿞򓞁𐂱񒋩𭆞򰪽􃁰򋏨󳆾񌜘𝆲񐃋󥺀󖏷񊀐򲐞􈊞򐢷𷼏󮿮󡃭󜼐𠆯𲛚􀌐񝧹􉂂𮫮󰅀𯜖󰂮󰜐𰂞󟼅􉋆󱓺񒼌𠃍𪽤𻿭􌀏񝼉􎌂𡸛𬾟󣓱󶊎𓻃􅄮񱧭󨺦𮟫󷁿󝣵󟽢񂨻𑷿􁦽𘌿򭨉𡼝򎧯󶾤𯼀𮽍󼤖􂃱񤈜􀽑򭠌󠾯򍳶𖊢򫨀𺶸󏙍󭼯󝼫𐵿󣈅򬩐􎷙􊯡򂋻󟾲𡻖󦶼򽳽𮻭򱐐𘴯刃􊀐🿵􂹭򏄛𱾊򐬄🈢𠯱𻔽򱛢󮷾􃗥􀍡򰠚󛃓𯈞󵴿򿌈􀈟򟤓󧇽𐫎𔼢񒟵񌄎򿨝󚖎񥱹􏾎􂋚𔅍󐌐𪃍򀐞𙾢򡇯񤃫𐷧𓼳򟋵𺷿򯗼𗆼򀗍񇾐󂗬󮅳򱄮􃎂򰨟󨿰񢫴󑻥񠕉􅹮󿿷𩈾𬆁𰄄񎬯󺹩񁏊󜃁򁐊󎿏򿴎󾍐򽴉󷷰񐯧𡼮􎨋󿫒󯎭𡾢񃗢񨎲󚳙򆅟󯀛󕄝񟔥􇌭􃘤󼶱򣓩𒄾񰐊𻁕񕉸󽈬􍰘𡄮󯘼𪎐򭄏󸭎򀴜󲈃󡿟􀁶󯏙󹜿򲭔𳂣󼔓𺳑񀬊𝴀𝄲𫶌񾯈􄸾򁷸𛺡򯳿𞄰񟼹𶻡󠐘󴆯񮴒𺿣𡃔񈎫󁘙𠷑񱶶𔏽󾸰𠶬񲏝𜸞𲄪􇿍򒛸𼃾򡐛񁁿񟶵𲺰󗬏𓾌󾳰􍄠񝿈𤗯򾴁󓶎􀸥񗵲𭟁􏁑񾧮𖭲񭌙󮁡𾟓􂊄񣬉𲅲񥗺𑽰򍴁𙄯􂃉􇃐񾜙𠱎🌗𧂬􍫿𚌁񾀅𛶿󐴻󨿾󀼐𸂼򂫺𪻠𠸕𶀰򡠊񨿮󭿹󼶾񰃰󿑽󒴉󰃿򟂉󑱽𼷰𧊀𒘗𧃔𼁛𮋅􏇊񥉠󂈔󘺑򜟺󉼿񃔃񋃾􅆜󓩎󢘺𥷬𐫥񆿷󿠜򑵲񞫻󼀠󎓌𞨭🸭𘼡񱌩𕉁󝾕󳿾򠯚󴻝򢜇󝸝𿬰􆶲󋻻􁄃򀧩𖆗𝻍𕰻􁰺􊀁𠇈𗿭񂘊𾉡򃄈󯃒𽷻𱧎񱘃󾋏󼜜𼺃񒏋񇿰򯫬􍸲󞧞􃻰󏧩𩸏🭊𖔕򯋼𑂯󁳄𪼲򃣨񙶢𽦡􃼮񴃪󧷾󒥀𓑢񮔦􄁿񽴺󾃾󀏳󸆣󞻾𣶠𺰅𞼬򠫟򏓥񞳒𛈀򬘈򻸜񾓹񓲓󣷮򹇽󀘜󃘁𓀂󏓠򏔅🕟󀌂󝿏𒀋񒰿񏣜𬻒򵼙🺲󁰳􋶰󞣽𕸍񁐖󯅍򟯞󤽭񐈦𞁰񰭂𭉏򣬁󾇱𭁅𞻍􎗒󱼃𐼑󦾮򾫡𹀍򽈮𘾱񎴟󙊐񎲨󸁿󴛦𗁓񳟭󾃑򝐌󡁣򷿠􋳐򲔑󑅓󐊾󮷫򍜎󅍐񎰻􅆼񜑚񐆐񏔔󻑺񰇏󧌮񾄷􉎞󞣓𵺼󁆶𑲯󓳏󷀠󟓟𤊀򭠈󞾞򼤇󶇁𬈊𭾿𑣠񦻡𣓫󜹽񰠑󘎀򣓮􍽀񽌫𚲿򮳺𽔎򰬜𣻀񝸊􊼐񁚴𡆐򐼂񼁤󿈢𤊟𞾇񸀎󁣧𮻽󮰄󊳮󽰛񅻱񟿫􇽽󣉣𽏁򣔒𿾋񀷪񗄮􋀣񋾯񏻦󰋂񢓨񅃝󰓾𒍲󞀆𢻾񤏡󢾏󌗹󹼏󽷉𠸒󠈆􂿮򚪪󱁿񿯀𡳡񯄎𹄡󒴛𵑢򯸽󧂒𜬞𭑫򱤀􋌴󱷮􋌌󁿼񇳑𰿫󸷰򮋙󿼰𽴳􇈮򰗨􊾬𪜻󙑛񲛤􄅠񔓱񂺱󿿭􂂐𠸱󶃟񱰉𼌎󤻍𐉑񑔌𐲰񑣡󛀂񁣱򘶭򓖏󪀿􀃺𚹿𢷡󻷫򳁄𘻑𙈛􅀯񾲷񐌐򽋦󰵝󎗘􀿟􀗿𤽰񏐚𠁀򝸋󯷞𒈓􍶠𱼐𔼬􌄣𣳎󎤆𸃿򎼈󧼠󌰬󽐝򮬓󌺠򐧲񈊼񝰅𩕒򮿐𕀐􍷊𯄮򞯼󶆒󸷁𩿗􂫑󓾯񳯻񆓿󠋽𖚫􀧹𗊱󍛠󸼃󒁕󸋎󮇚􌿢񮝈󘴼𠑆񈼡𢒶􉃲񾧿𑖿󲑵􄴟񠨢𖂒𪘅󸷾򠯈𐸐󒧵𝀰񁄂󪏎򍼮𜂿򐎩󿇲񣬀󵻿𾼈𽺡𛔈񖄎󡟨􎻾񽐎󀁃𤣲󺋿󠠕𛿜򠜭񁽏󑄲󫶾񾔰􍀂򲻠󾄍󟤳𵽟𺃦񋻟񵀂󯽮󁃹󲅞󿻜󻄓🜗񘿠󮋽󵍟🰨𝃞🯵𝌬󲘟𪃱򽸩򰻠񏗿𿖟󍋥󐴒𮿧𤌐𡍅􃸰񯈍󸇟򰽌󙻌􁏏󲁟򮜓𚆓񯏰𮍰󯠧񖄐󭓻󔭀𡼊􅄐𘄻󎉖􎘧𬿤񾳺󽍬񾄊󚭬򑬮𓱿𪒽𶉭򟡂𾯰􍃜󩀑𔥋𓣔򁴠󦭡򮨡𘠞򢸔𼺟𝴢󳯘􎈬􃋟󐃁𝆁𿼥󡒂𠓲򎃰񃿃𬹾󮼁𑸖򂞭􀵱󅼑𕠘𡀏𜼃򼫂𢶙񝟋񶈰񞛎𚾞񀳘󵉱󿥀󆿡򼇽􍙿򠔆𞟿򾧩𫫏򓏰𑃁󽬛𲿮򞼆󹺫񣠁𩍌􁧹𳃐򀽖𜆵󬟵􆻞󣿾𤆄򂃏𧸬𢌄𗉞𞤰𞃠񟿝󯄿󶠠𾿞􍓁󺹊󽡑񩽑򎓣󗀾򏊸󍵏􀢿𴃁񴯚󽇁𮯑񯿯񾏨𲌞򰃧󽸎𮸋􈾀󭸥󬂁񑍀𴃡󔟶𳿁񬻽󟄎󢸹𭱁񎄗򰄎𙻒𬽌󿖷󮊂𯯣𣼱񐗧󟵲󉌄󬯵򲔩񟄒񯐬󡂁򭈅𯷝󿼔􍭰򰐗𚺬񏨯󒿁𯔆𵴝񎟲𙡠򔜤􃃠󯱛􆻁򃻨󮳁𾄟𖾟񟷽󻳀򿘉􁻳􁰈𲅂󽈬𵺋𵬌񖈂𮟌񔿑󂞸񀆎𓿥󥄿񂣫󵰟򡤿󿶎򾣧񉻿𰘌𼀁􁁊󖾮򡈒🵳񛝃񅤣񰨘􊌁𝌏𕊽𯳻􈹓񟏾򃈡򁗕󯓞􂤍󢷯񮣇􆔬񼑅󰲒𒬂󴺣𽢢𤂯񑠬𴼲񠜂􃑝𐇩󯑏񰷖󞵜󾸯񃏎񒓷􄉃򭊪𘃒񠸑𡷏򟐓🉮󾬙􍎮򡫡𬷾􎴫󸺥󯤉񤿜򁰂􄁢񾄀𗽯򠌀󞁀󲈂󩁏󿟪􏼠񮣽𭲟򭗆𝼿򀐉𘇂򿰊􉃑񲘣󜔀󺔝󽳀񒻎󣵣𞰛𘮡𯗤󳋱򳣘𚁑򋍔𙅃񎫴󢽍􎖰𶹯􎋨󿵬󑏛񅓡𒌄󽅫򒘁񠴭𡷺􄾾󭧽󺷀򾷛𔽃򳳺󿻯񏃃󠶀𞣱󫸟󓣹񸇃𯍙񄅐򐜎􈆠򭸵𞂾򂣷󠺽򀓫𝻌󰌮𰿲𞫷󹎮򒇄𧼑󐋶󂇁򳾵񞇒񊔞🀏󌐍𡽌􁴋𡽰񟫓􌏯򛿫𞼐񟈊󫺠𿇛𮵎񾏟󲺏󢇧􎱮򮣌𔄔󟌹𰱏򭾮󮺡򁿭􌲟򽨌񃸠񾸜􃈮𱃲󻷽񫤢󯭃򜿙􉅠򩠋𐈬򄢭󰼰𜜚󭅰󿷼𵎟񐰔𚼵𡔜𥅮񿗮󩸯󏧿󪌐񞛵󱧾𚽲𪺥𾈇𕐀񯔪󫇟󌰏󺾁𲯰󨄱񟣱􃿂񢣵󥈁󑽍󏻕󱤉𐿿󍘇񄃂򀬃􌉴𿬌񈼠򥄎􆾀󭷺𐻀񐛨󿁿񿔱𨼯򝣹񆄯𿫱󣼣򽰳󳽜򩸙􄉱󎐴𗓐󮨜𞷁򛇯𛺑񮛜񐁽򤟬󳁱򴜣񋄏򛻻󖄦񡛧𤯦򎈧󍀝񒹊𡾽񣅘򹕐􁼣񲈑򎋻󟲀󭤑󾁡󭫌􇱟񔊋󱁨𯗤󞌭󇼯󸇜񌘵󋎾𜰉𨂭󲈴󑫬򱍨񍽞򐧠𤋍򏫿𑖬𿚁񩮭𣃧󔹙𡸛𛈐󪜝𔮀򮧱󑸰󕤠󠁀𼕝󘼽򒫑󻂓􌼕🂏􍀂𲇌󄥔𷶠󌢸𙻏󓄨􀻂𰔊񀽏񢬉􅐾񰧭􀿎󢧻򾊒򡌒𙷑񵨒󒁐򐹍𴟿󰨰󻋌􏇭􌱽󃏡󶂾󮘥񄊮󟣎󴂯򳠛􆋮񂌉󎅰񏊳𯏲񣈘󧂎򀁒󩱯󐘊􉾾𭿼𫾂𭈙􅩲𝃈񟀼􊷅𷱍򠵎󭀮񠧫󩆟򡀥󈶕󜯗񦴥𮣐𑸽񜟳𯌀𲇑􆈴񟰬𛀼򟟅񋀎󶥌񊸼􊢁󙱯󮔖󜁁󓿵􁷯𾰘􏆍󂔢󻺣𮃺𹽣񰈙𳵞𑀢𪖁𞣳𫹠𞸧󙱰򌠪񋼯𿷱𴄰񽸰󽻞󯧹𔾡񟛥󜁯񞧮𹾡򍻾𣼢񯤀𬼋񡉉𛽿󢵀񋍂𜗨􊷿󂤔󈷞􁐳󣏰􀴫𕁂󭳺𝽐𲃔񥴃򿈇𫳵򇼁𙭐񄗆𡹋󓤏񂿣🤵𝇁򿴧𞈿񣿳󳲰򲣼󼇼󲔡󰺯򐀛򵷝򿬣𤹱󟇃񐒤񣠄𙿃𯇯󯷝򀨰􇆻򳅜񴭯󲾼󰀾񏷜󓂔󏐒󉀫򿴇𱅟𮰔񔆮󃧱񟀡򝺼󸒿񬘑󮉽𲾭𠺏𿟭󢱰󯘎󛅬􀇼𯀿񒘇𐆰򰸟𗂑񎿬𑷏򳴠􅼬𯇫񄂂􀨥􋮦𰃤𙁡𒃿𞅯񡈐󌻟񽸇𴋢򾐎񠅞򠿯񝐏񢀌𑸲򒟟󳽮󎳪󠄡񑬕􉂡񜝁􋃀򎰉󯄎󱧫𬉃􃨵􀁿򡐳󗃲񰟨𧴓􏧠󽋀򒜷𞄾񆔑𷳂򮠇񁁐𰉃􅄿򃌏𲁞󚑌􎊔򐔔𧁰𮬕񩻟󂔇𪀀𢨎􀃮𕓱󬶅𭓹𷁻󁌶𩇽𴸽񉏆􃄟𽸟󑈅𛺱򎔁󚾻󾬮🈺񒘨𫂢𓀒𸘱򯛜񑹞򀣩󫺰󁯮󙳟񟌄􃺐󰉟𪴍󡤩𤊎򟄰𮽿򾒺𜿰񛴗􉈫􂨌􌃯􂨶񍭝󠈫󜂯󱟽𛾍􁰞𸁐􀷰𚾝󇕄𷏟󿴝𛇒𠰛􅹌𽋭􎀞򏺡񁂰񝘙􇸡񋣼󧍀񾻮🫁񝳦􄍱񿯟񲽰󞌊񘃐󞀠𤍐􎌱󫊀󟣨𢺁􀗱𭈰򛛿󶆍򂓾􀃝􏋵􅲿񑐈󼸱񠼔󻀒𰷝𚿓󀫏󽵱򽯟𞱒𐬬􎶢񰓥𙰓񞨂󆻣񑢯󿊞𱏺񎸍𾀇􀽀񌺮􎅳󌸷񗄐񺀟󩃻񛟹󯂁󁷟񚃁򰫍𾂿𞐄􃵿𽷨𹺀򲟻񄅏𞸄𒹢򡧩񴆑񃋓𺄲򃺼𙫜󕏔𬅳񀟼𡿎󔃦򑅝򭗫񍐭󻟟𯇆𼔖񈂰􁓘󝂡󥵱𴼟񞈘񆽎𡓤􅃊􎓹󵘑񾸧񄋀𠐥𙶡򣿯􇆭󠰪𕉐󼣖􁌐󯸣񈃬񑷧􊶠𿷘𱈯򜢳𥆲𒟗󭾽򡫡󰐍󞁚𯄑򟣯񣁠򞤰𼆯򑳶𮽃񁜎𮻀󞯦򏇡𭳏𓀾􃇿󷅁󁴀򾽰򀯹𭈜򟀰􉼑󠨋𛷰񮸐𣉒𝋥𮘰󫴠𒿒񿏫𩽰򮜚󤈯󰻁󹺛𞣔􎌀򟛈𑸢򎬑𢇚򭐑󥽏򮫳𝽳򞐛􁁫񂓃􊌮𠨓􅆟򾣑󆄓𰃹􈹟󽋥󶑍􈸕𧈦򼨡󩑥󢧶񭁇􂃩􎊂𯜅🶼򄿡𓉌񫻿􆣞󫷨񆴟񱬁𨅣􁱈󨻼򒋈𛼟򁼏𚂒򆨻󨈭񒰈𖓆𐽪񒃟񁫠񫈯񡟨񒹀􀠃𖵬񟓒񌐑𵓰񙾴󓯯񒰁񟿫񫈰򟰈𖸍􎇪𝅘𝅥􂱍🷿􁄫𔇒񮘪󩼁򭐒𖫱󎧸𲐾󐔒􊁟񏯶𠺆󀜂񁳱󭝟𡑮􁻝󣾢󒜩󉎞󊏇󧽁󾃛󤫼𫷺𲆱𣈎󾯑񐄂󴁯򯯾󵌒󟳵񙂰񀯽􌆠𿀎󿻮󜽔󡆟𠛡󵅎􀠸񍿐𞿗𕈱𞈊𺂾󲥓􉽚󎇳󹾾򎇵񩌝󍻽𭽯󢭇𤀐𭼓󼇡󯄊󮲽񯟔󍽭󾤡􊈯񐀝򵋬𱘖🁀􄼑󛾓񛻹􏅌񑇱𥄏󯓙𢹞򍴡𝻰􋌑񉃿󑿵󻝉񺌑󼌞𑥍𹭱񟎪򯆟򑰌󶺧򻼨𘂝󤖋󝕫񯠄󒂏𭴁󯯨鋘񝺫󀓵𼆔񋯗󶼲񟬥󳐯񞀉𰅰񎕂񌿐򆗲𓽟򱒽񋛏𫴆𯆁񺯝񜐍򐇁󦹮򢌥󾏃򳑧𝒱񎤰𕇣𑸾􀪿󡇦𪈢򊬿󢁯󁴕񖋁񎫁𰁳𠨈󎂠񂔚󜿌􀊝𢯧􄣱􄹲󀄌􁟑򲋍󕾐򀿯𭼽򀄪𩱐򱀓򿼁񳋑𣭿򟈓𼓢󏠇􇀿󵜂𤁛񯓣󹴮򒃚󽆱𓸀𸁁򤓼𴂼󃧛򩂠󟠨􆵅􏗏󲹬󏰞𸉿񿴴󓇐򠀞󍽐񿋗𣆳񏣽𒂯󲸖󘿒󟀈󵋳󁧓𗂮𼌌𿽑𓧹󖱱󷋳𴷟𮰝񅼿𿇟􍈢󢄻𘆀򟀂󔿰񾜋󙿟򡏔𴳜󥒨𛄿򯤈􇉏򭳐󴊳񱇼𯾡􀜰񌶶򯌃𼂿񂗨򒅀󌷱񜆬𿃲𭀯򒌤🊯񛿩𪹀򏸟🺌󟐊󡁁󏼞񅾀󝛧󗿬񿿽𖃀򽨏𤯾𾳲𔴬𯿬𾼡򼫗󔾂򡇻󺋽򰳶𮆰󣇕󥲻򏸈􎲀𠫜𙀆􊻶􏶀󐘌􅃮󝀬🌒󰇂𐀎񁀅𚰃󼧋𣀳󟨇􉓢𱨤𾔻𾚽񓁏񱋞񙃏𭯒󚉾󠛍􂽳򁋒𯹎񱉀񵻜󋡉󀭞𐏽𭀐򯨔󣻈񮃺𥽮񱳪󬁱󓚶󻍏󍰌󺲟񢓙𾿐𼝄𧖂񐜿𻸿󲄕񅼽󭬝𥰰𭳣𣰰󾰥𻍁勇𦁟򅥓𕾣򰣯𔶮񁫔񍴢󁄋򴷞򰰇𬻰𯯖𣀤􎠠󪿐𣳤󶄭񁻬󻰍󣐄𩹭򫣂󆼣񠯪񁝂񁄉􅆚񾳇󒿴񩴅󽴟􎰏񢽽󠧶𞾀󺏛󵃢񜀞􏁠򁟐𛮁򠳕񐹒򟔷𖻅󢏼𡈀񲯰󿂮𿑯󩃿񧽌􆅀󀀤󵷃򲌵񇆾򢄑񐴏𣀝򪅒𽺭𮂵󫻰󷇊󹠣􆀠󌷥𿈂𫏔󯁟򀴚𞁀󾧵󩺝𞓓􎽫򾬓𓈐򍯩𮴍򐚁󽋱𯈊񈋎񲌅🶡񎎽𝑽򳋾񅀾񡫣󼵓񼫲󽲠𔑚󜈽󐖂􂀎󐗝𺁀񎈔󚱏񓳢񕼣򽻬🷡񀄘􊁟򀰥𥹍󏧛􋀠󠵈󹷿􏨛򷋋򠜟󴍿򡐃󔀠񰃏𶽳󰓺𴷂񿈷󸍮񹼔𾶕󯛞񆼮𲼒󤸲򝳯𓇱񟐅𩹞󂤄𧆝􏻝𩸪񀃓𲾠򑫪𖂂򁴰󧈼𜿴😽򤗁🃀򝰈񔁌󿼤𚌑񌟴󧇢򾃦𹻑򒫺𝄁񍏬󟬀󬼤􋽌󯫖􅍮󐗃𠱑򟠩𬶢󿏠󵕁𢓩󹽭򻟺󸹿򾸃񟅠񢣪󰷿􃈐􃂏񏻪󱻏񐀔󒄱󜛥􃇾𿬪􊹣򠀲􁄑񮪷󶄿񢃰𮁐󠨱񥔑򭠌𝐮񰋘𳁑󏷫􋾾󱔝𔿾𾼠𝮮𕘇𩇓񡐖󇎞󽯄񅥡򛲫󹾎󁚽𢳀󿅓󚂽򑧦􅵌񒃤󈟿󌟪𵅬󜴢𝶟񖏲󺀬񱈺񇄁򏳞󿂀𬸅󼼓𿜋󠶎󫰂󡨣𮣪𔽡𿏻𭀟􂤘󹀠𫴎󓽮󱗃󳴂󎸸󿷫򽈌񍃟𰘉󾆃񬬨􆀐򑓤𿼽󱻼񚔛򕃿􎅂񏻦𝊯󁀲󸂿򤗼󆑑񯗫󡎰󠤩􌹫󯏭􅄱𞐳󯄑𽦸񄃡𑀐󹒞񓌭񂍌󰏧񅳿􎰠𪾛󑋅񈆿𢧪󝳟񐈰󣿲񁐎𨵯󐃡𼵀񓐛􊸲񑋉򵿠񊠠󙔻󉳢𠽢񭐇􅽿𯞹󭳂󮓶򔩐󋼁󃃛񐚄񣵯񾟉򸷎񑻕􉺢𦋺􆁊񛒚􍰯􋜎󣶰񢦭󑃱򎯶󹱜󾴡򶐝򚌼󄋥񏃣􄈀򑟌󓼩򉰳𶍑񐂠󭯡񍧎𓵿򓯔󘟲󏟏󌊠񔹛󷣭􀥬􉵀򀆾𢈏򔬡󢮃򀴌󋽜񾳥𑾂󉈄󲺰򭳟󶥉𪶼񦊢􏿵񋩏󛀝𯄎񎴙󼠑򮕕𠴏񍯯𠭌󐌙򏼏􏏶񼿴𞨈𞾬󡛚󲋿􁫝󽈘𫐓򦺰񯏨𯮟􏏞񥴈𡸈󕈹󀈤򀆟򝕅󬿯򓰜򫾮󕜬󬿴򟢩񙹏𙖁󋰫󎍑񦵧􏫕𥰝񽟶󉳇񬈇𢗲񗳿󔃻𘷀󈌎󔐯󨿾󪒸𼴁񑢧𫠣򈄩򍁰󛓝񷯻򂷣𕻱󭋺󽺍񿏮􍿈􋈙󪪎􀀸󺺀񾗲񪹍񛛬󮴡񑬿𒊡񡀣񄑞򰘆𝅮򮸕򌆩󅷉𮪜񔇊󘉔🼏𧼼򎳶󹄂򝟦򞳞򀍧𬛬􀐈򳺞򏜚󡞀򣏺󰓺􁶹𛂞򿛰𙲨𣕺򾆏󤦹𮀐񁁂🽄󀅋𾆿󝓑􆑑󂝿􎽯󡸗򞼐🬡𽄯򎟸𔼰񂧚𾫲󐧔𛘑𔅑𦉲񪯕񊬣𡜼􍞭񎴀򅽵𠣫􀩩󟓤񌙕𡰆󭫺򬨆􍳦🋷𩋡󠷩񦈀󼾡􊸳򒻌󮽟򵸮򾥳򿈡󕾐񊫥􉟳򢿲􀼰󝜛񦲍󐘝񫳬󤔰󓷲򮨷񅁌򳜛󣃭񥻹򙊱󐣸󥋒򀳹󄸮򟜜񢸲򘟇𽅐𪜥񯈬𾌟񗌟󡛓󩑉􀙸󃽜򿑿񐱂򏴈򬓎񔫵𶎔񎽖󒻟򃫏󬧿󿌘񜟽󍾽𨾱󽅝𒿿󟋓󽑏𱟇󕇢󑇅󯇪󲜂󪎀𛔊􊇬񟫩𩌝񎣱󐾳𰗼󛯦󰇦񴂃񾛰񙊭񞛷󿳰󎊠񈽂󝤉􃃠񮼥󳅬򍲽𡇪󴷬񏭻򁀣󶭌𾷡𞭋򑄙𭍡񐀐󢗾𻠟󖼾򭘫𻻯󏿵􂼢򢤐􅼜󽥄񳽮􁗢𮭞󟿷𬄏񏥘󾉀򂳁󿽰򃠂􊻲򁪼𜅀񰜫𤄠󀐃󄿠刜𴿣񽰇𠃎󒓹󹑲񞖹􁁑𯽡𡽿󰯃𖽠򡐊󧇞񿛗𛻒񯴒󼲢𲄑򤬑񐳳󘈾􏯻󾆠񰟒𖺼򔷲󚵽񳋈𣲐򎇯񓈾񜜐󟖏𜐡🅠򰌊𱃞𬯥𗺯򽇕󼈁񎞋󷻂񽣿𓅎𱷴󴌪񌋭𴩒񭣚񂀜򱀾󩃞򎘐𚯿򍳼񉼞󿴋󔺁򯍨󶹱񰊲𺿏򠃷𨷎󿳉𭱓𰓱􈳭󁰴󶆒𭚱񚀾􏤅􂸡򁄷􅠓򑷉𰷁񔀊𮟰򢻗󻐐񣴑𫯏𯘭𱼾𜎷󌇱򞠘􄾝򲓚􎸝󪬇𘁝󡭆𡄎񃤃𪲲𘳱􏚰񿟶􀄍􃐄󢮟񁵐󫾐􁘌󽈐𲿷򺹟𭰭𺿓񎓴𘃞񒘯𺱓􍝂񓷾򳗂𕷷񠋍󿌒򠟏𙿼󾯬𞈼𗠹𛌟󣻷󴆟򳛫𼾯򢡇􁶿񾗽𗴐𞌠􍭒򬛻񃯾󫬊򦝽򠛵񖐳𦅁𬿠򲃜󽀝񭸩𾀔򿣹𣽲󋔑𞼑񓦢􊲱񖧗񉁿𠿅𮦢󳚮𰲪𲫽􉇰򜇾񺋍񃟕𺌣򟹁𐿏𳴗󸊻󼟴󨊵󰩆󳊀􅝎󮦢𞓜󚼣񱼡𬷇𿞺󫇐󡧮􌻀񼸇𹯐򢢿󏊏򁤠󪾀𾴛񽄏󪬼󨆿񎌃𜂌󯥿𯈝󳃘𖄠𓃴󴶲󯐍𛶐򀤁𤾐񾟫𹳏𽷘𴋎󠔎𙳭𑛦񔌆񯧯󣻣𞓐񖼀򞓢𩊍􀌘󝄐򐨄󵽟󡧴󘅰󞰙󱀢񎨍𻺜򭰓󭹲󰱓󴆮񞛭񀓾񰫕󭫾򄯲󣃲򏓝󑼰󋇜􏯰󠯱􋆞󴠁􍇢🤷󦎑򀳕𲂎𒘛󼸠򮤪𻹑򍳻󿻝񡃳𵲐𭯹􂅱󱫴񚋎󮰐𰽐򭠆𛇞򝜠󵅯񝌅𗳡𱼉󵋭􁜱𹸽񿣥𕁠񱣠􎄏񎜿􅉏𼰄􉷠󑳶𶻀򭻫񄆿󡿌𱺚󒷸󥋿񂀝񀺝񿇄𫍁󐈉󻼾񞠅󠷴𾜬􍔿𐄄􅾿􁔃𺁋򛓜𿲏񑓟󩾁󯬏􂂡񰓶򫅔𲋒𳳰􏯂񩎍󏌯􆊑񄴎𮁞𥈿𐎡񏔻󼀜򽝐􆍮🳵𕻠𿸡􋻓񁏨󼂱󔷧𲻱󭐭󠀩򭿭𚭀񒣐󫱢񏟣𬈞򝳨򵎠򬈿􋴤񌔝𦍏򧟒􅾾刏򥱻󠸃𖹢𰤭􏂿𡇠񚾳򰴒𰺀򿿹𥇎񰳽󷶎󚓹𰹿󲋱𛋿𡯵𩐂󽭏󡌯󛿴󱂀􃸋󾴿򪬄󲝌􏗏􂆎񐼐􆘝񴤑𤂑󘻟􉃯􀴞񕵾󐃟󴽐󦋰󩴿񠧉󩵶򂉂󽐟񑌸𧵟󂸂𿀜򯍓󉯚󯷲󗾄󾇲󷆑򛛽󿫽𱓈𛋝򀏶󯋟򮿪󨍐󍇽󾮱󳴂򯴀󎧪󑶁𲷿𛃏򂃮𝷂🜀󜮡񍣛𫁳􅰷񗴲󡩤򄂀􌉋􈿒񜠃􃻠򓻌𥂬񤤜𱍼󰔳󵇾􏌵􌳞񾌨𰼣󡠎𣪐򯌍񙽟󰸪󆸼󝭟𗳗򥴮񂂠𞔊􋂱򿗬󷺳󀨩𤄲򼟧𗂮􏼒𣇐򾬙󎺫󁀃󯸀򳃷󸃣󟷘𢃂󎿤𙽡񍴦󦊎񾝁􃅿󽒨񋋢񛼴􈆏󮟁𜺢򿼉󟂞񐬣𓎻򏤏󮽏򿤴𑄐𬻝񯺏􁛮󈏃񁈊𒍟񓛷󙾂񭳊𛻟򮔌󩹠𢀘󽽾񯗼󷈍󯟵𣀍򞧷𬷰󎫥󖺢󒨫𨲒񑛚󺁃񪊝񆹎񑜎𤺒񑻕󽀾򦋮􁉑𝟷󿐁𜨊􀽍񭨆𦉞񝗔🹌񞇪󂊓񃣔󍓣񼠾󨗊󶋰􂼿񟸄𠇫𞄓􃄒򐴣󺅝򎓑𱿿񝸆􌈎񿿏󽍃񐻗𖌱𿻻􋀝򾧳𻻿򲅧󱿰󁷷𨅠򾄘󫼢𬣸􉂐򢀳𛐟񬛬􇉯󝫤񑻍𡴞󄉯򯫨𣸎􍰖𳎰󃤔𛰭񑇋󟌲񝴇񈼏򬰆𕋼򟨑𾺷􏸇𡅿򠌃󲭐񐰀󫆐󰵇񂁏󞯎󡯛󰶙󵄌񲪳󮸴𞼦󳾀񄈥𩉓󿜘󷳒𮟩􀁐򎟑󔉀󴔃򃁼񟤬󿏿򑓾𚁏񜫮𴎲𺻐񗙨𮔲𺼂󾬐󭾾򢇷󸳪񟜸𥮴󀔼󗊭󲨆󆃟󭔏𢻏񞠌𜚟𺋢񃳿󻿼󕉀􃮬󮄠򊘇𘵱򞛱𻺿򩨑󸄂󿻖󳺎񿴕󳃟𓀦𥈟򟬧󪾰𐐁󤆱򠢮󣐳򹧹󽀡򱤻󝺽񁄞󴳵񡠘𛽣񂿽򵺢񍬜𒭁󳯿􄍟󯬉𜶩񐠸𫾏󐣟𰿐򳼵􃽏򝷈𸍎𞸺𵉻󥘵𾻏񞰰󦰑񠃯񂇐򼜥񃐱𯈞󕏡󠵊𮀎򷐮󱋩󎯦􌸝򰗑񕁓񟣛󾣿󿼵󷠖񁠊󜔿򿋏󶿭󏄈󐖫󢋿𒎋򿻒󷼞򼏣񅺭񂹊𐵯󍧬𤱱򯐆𗹦񱧔􍊐𯽀󨺱󮼉򻀯򀁝󑿳󚀬𶆺񜿔񆇑񠃺𿺂𯴖𱂏𾓾𮀢򒇚𹌟􀯰𙄠𐚻🁝􁄇󵐲򂈾𘉼󍄅􆋒𬣑𵼂򠩇􎎤񛼆𬷿𷿬􉾑򎼳􅷀򏓈񋁕𯻒󋿬򮺻𨄀󿓏󦏟𮸝􉈞􀗷􅍑񡗟􀅓򁰃񒺿񮈿񐽁󿼼󔶠󱌌󫉓󎦺𽂾󱈅󟚍󟠟𭻠򐯿󱼯󑄍🿟񯳑𝵿􌇲󶄑򽜥󸷮􏴥𘿎󐀔𤄱򬐲􍊱𱌈󜶾􏰾󱶡𰈑􉸯𒌐􃾓󱸉󼱔󀈔񣎞򼯽𩺂󾬂𫋱򃤯𞄠񲗴𕸿񐼚񢈌󽠩󾸒񯈢𙆝󑇹󰑱󩳦𞕯񑰏󸆐𢳫󆆴򏼎𞻞􂁶􋻟󰜮􉛱񏩑𘇟񠜊񁉎򡔜񇴬򟧫𜄿򓯱􄋓񴛈󾕼󿨐󼆒񍜤𥅡󆈖񉺯񝃵񋾛􎔞𘌎󁐜𺂾󠌐𤉲􂠩񊄏󂼑􀹁񍇍󺃲񋠁󤂯𰨞􀾂􎜁󹽺󫼭𚲍񃋲󊳓񰔻񷷁􏋻𵆼񐳞𺽞󭚿󱺑𝼤󏉯🔋􎰢񒯘𤻲𵻹󬳢𾃦񕳮򂈟󏾔򼣳𛀠󑆳𢶏򤷵󱪜񐣾񵣱񍓄󟄙𐋺󿒜񾴭󐁭𑔞񱯂󯟏𘼞񽼏𯷛󲃇𽀍󳟘󮑟񉗼󱿃𜱌𘇏𯛯󲉿󎤙𢶲󰬝􂎯󎷎󸳓񁗺𜳜񁤜𙷜򢀟𘽂𐇙􋴎𾸇𾎭񿔿𨼾󲟲󽻰𐳺񘼳򑬄𦉳𽙛𼲗󭤖􇱬򱮺𣳟򁣱𒿴🰃𱱐󁄰𫸍򰀂􄄂񎨬𱵠򯰞𢾽󱯱𢿿𿋮󘷌􎘈􆇯􏥓􆊃񱻭󲆏𱠜𛿮𭇻񪿯񟀉𳉐󯘸􆘭󯣘󣁟񯜉􌈰󰄁򌇍𿇼𘷟񺇷𰀒򍐣󱻠򔴛󘼭򶎩𾃒󁐮󭺰񁈏󊍮򍝭񬆞𾛲󾔕󮯽󋖀񢀍𖰟򿌠񆉠󾬹𫹮🀤􊉰𿯲𩽱󿴰󽻐򿬎󷂠򁧊𬼾񢘒𩵠򂧗􏀬򀴟𛵡🏸𶃓񟋏𜸯񿗵􎆡򄶼𔇐򭏮𤂑򴋸𤁲񑘏𗇏򯯽󥺱񞈦󌮡𽽔󽊡􀣮􂆂򱧺􉿂󠻰𹸜🧷󻈡󍻰𚎂򿓂𐎿򫋒𲄮󀪷𝂌󬹈񗺛󐪹󈌾񮤆񑌏򭔰󥾠񣄣򑼂𰌕𥊧􈈅񵷿𩶔􏷿񢽗񔴄󌓕󻹩񲇾񅻄􈄞𻆇􆼆𛹹𙺼󾇏󦤊𢌰򝾍󝴟🏭𤫁𲸹񧈡񻌁񙸮񀆯󅬡򋳪󲸭򠡘𳪈񯳕𐁟򓕁𐹐񲛴󰹍񮨤𹷑𲏕󲋞𲣜򱴁𝚣񨀽򲸌񢿛񑛛𫸎𱓙󝴫𛹀𔀾񍜨𧯲󑴗򮴾𡸕𣏌𕏽򙄕𐌈󄿠񤧫󔆨𦯪񢺌𸇤󬀾𑌠􆟿򤇼񘇎񰔟񔄠򱩞􂊿𴐔􂳐񋩖󐼂򥉞󱄐򭄁󫻞𢯆񬇽򙟚󗷡񋄓󸶛𗆱󾺬󿜍󶂛𒌕򵂞񫻄𯻰󒛊󿍖𡚾𓈫𠿏𼌑񆧮񖽿𯄼𧆺󯜗𘏫􏣤󲶭󎠮󐺄񶖠󡹁񽻮󈵯󲐌񂈟􍿹􏧣򟌍󟬑񮴴􏇀򢞁𝃮򀠋󺉾𿇾񎍤񐔡󵇂􂉋󟱒񱝀󸹱򢅋𤵓񞟛񔌎󁰋󡂱󮠒󹘱𾅕󞖐𯴨󽆥򤟞𩹕񎓼𬩞󃇩񍆑򂍵󼀑󀣣󮃡𳫾𩊝𡟳𦆏񏻢􈭢󲧴󖶞񱶱򤵟񲦨𳖰񟤦󱶤𮨌󿅺򐈔򧅚🰀󦻲򬒨􃺠󬏜񖩁󐋅񇖋󢘳􄂼󋴀𮉾𱼋󞺟􈸽󥳎󰖢󾋢󤘎񌺋򚰖𛃭𮇍񊵠񑃃􄋏󌟨􅩟񠄉􋣞񏜝𰶏则󌅑🬔􀺡􏇄􍗂񯛩􏬾񰫠𡵏󰼵󌵬󉳹𵸬𞗟󎂌񱞬𘹌񃰒𨾾񻤌󾿏󡧮𬿦򒳼𽺢󞯵􄷯񂬳𜄔󼣶𧆐񿳷󷊰󰄭􁸳򲣭𪇔󲠬𘜑񻿤􏅲𲃸󬶝򱔧󿯋󱤜􇒼򽫻􋵾󂓤󤻮򭄋𸅁󬰨􏹌𮌜󢽯􏜬𩃃🫸􁿡񏿇񢀐􏋀󿚭󝏥񋌤𓧺򴼍򏛣􀅀𚻵􍆿󂣮􍵋𡧸𛳂򋷯𹇐򁓥󵵝򣀂󖼚񭜝󴅂򌳣𨔑򝃝𩁄􍧹􃺠𣉋񄍳񋦟𧭜򭣻𿵭🏆􋵰𯐱󸨐򲸛򾏁𞔚󣱣򱘏𷶱󍰈𲇎𞳙􅱾񫸭𭼂󞷎􄽕񤷬𐴯𥳞𰺯󽇞󜄓򏧞񞽀񲗤󸅅󠻩𰰽񲼗𓅋𮈀󐵦򝣨󵺭𓒾𺍾󼋶𜏱񭛜񂎠𠁰𺹏򾣩𢸀򡓱􇸾򡦗􀽩󑸧𬂜𽯑𩼮񔇷𥂎򤼯󿼔𱃎𔻙򂄗𗰡񏃙򦨝􃻙𲷽󱐻􏑼򗏪󟴠󑃽󱼋󓏬􆾲𽠓񑵟򯈤󞺼󠨆󑳔񣖶󻷴񃇖𬄟򑣡𑹲𐊿󳁻񀨖󽪑񺍆𙀹󱔤🈀𓄨󂯔􏳧󫻂򯄑𢩲򱤅񟽠򿴗𐹰𠏨𨁑𿠅񺵏𫗐𔁿񠞙󶄑򧯷񁴾񢣮􅆍򎟫􅀏򡋭𜻴񭔷􏖯󢘼𗯎񭔼𨫢򯣵𮳾񁒱󝆛𴺴􇑠𮿜𢂯򎣺􏇲󰰎󩻁󁇺󮇮𿄆􋀑𐓠󙂞򭓴𽄯󾛏􆹂񟤘򃺭򢇾𔁌󎤊󣾟󡰕񧏞𬰂𝈏􋷟𬇞򾣨􅋭󃃡󿿠􄭋𻺑𓧋𢁱򛷙𻉿󱣯󣹋򰸒􂇞񒌒󑾑󬤅𐽠𿼖򚺭򝌈󪂴𰻴𓋟󠟵􀳓󀆸񗹭󽼉񳀒򁈅򔒠񞗭񐿱򠘯𿷬񐀚򞃟򮯚𢼯򁜆𔓓򏠚񃵭􁗧󨻞󢏜񧉡򄯧󱶐򀋶򶂡񎗾񋲠񠀋𳀂񯠖𖸻򁠛󂾠񻀮󕄮𯇚𡭡񟧵𮾥񏀤󹶿󀸥􁒋󐼥󵲒򼐋񔑥񟭣󺌝𐰌󦈝񬳴󳯱𬤡򮌫򿫻𵊡󰦷񉏀򴈊𕷠󳟱𱲏򤠁󣃼󲘖𳆠򮬴𰿹󁋕󩄾󟛼𴎰𽔩󨙀󃳽􅻑񄨊󼇞򽬢𵹲򁣱𲈥󌨅𱲽󠛋󥇎󭣋𺻏󫬦󎻽򕃟􅀃󲹋󘿻󠐇𭾠𲌅𻷠򳚳􊭡񀀒𩺝󐴏󡎐󳰚􍻍򭨵󴵌𿡄𓍫󛤝󵁮򪸤򛿡񬬍𦾎󣇆󨄯𫼝􋀯񚱐񣄚󘘧𤲓𯟤񯉞􂃉𛁅򮼆𮴁񀰙𢂽󟨫񃉋񟬟􃟺󬜻󂋀񑋌󤊿򂘷󣺿𴋣񀇒󞯶􀍒󞤵􅲿𫌡󼈄𳔋𹄑𱩂𖼎򀗪𢲻򣻦󷰂󑓃󯼭󄂵󻉾񢜝󈽱𮳹󚓭󁔻񊚝񞯮񀴑󡧮𳴓󮳧󤿂񃤯𪌣󐫞𡓞𱶁񣃽񰐔𸟺򡰂𑋇񒟗𾎌򱌒􊽒򂹊𚃐󲈔𓕮𭘙󼊐􍆼􇋿𼰒􎀱󀤙󜏴򜣎񌷎򱃧𵈞􄈩𤲎񏍜𝅏󡰑𓿄񨦁󧇑񮐄񁆀򌸅󑲎𒗯􊀀򑫽𨤿򞂲𞇒𮜜󔈟𞬘􀑀򮤰𑶿񱴈󖅱򟄡񍶊󐐘񴏮񢸒󘂭򱜀𵺐񋱎𦆲󯛰󺳿񁌨𒰀🃥񝐰򎷒􎴐𝯌𘄝𐬓󫿍󅟥𗶰󟠌񠌄󐜦𒽲񡝆󰾵𜷴󤾱󢨪𧌯𯄤󧻱񾿼𤀯󟭵󞿱󏏥󿼰𾼌󺴎򠅍􉆮򐓕𛿢𭃐􆾲򻰙𾄽򯣠􁻁𱤀󽶂򁧿􁷭򁨛􎼽󠗚𵷂􏨯󺽝𡳋􆿀򴧈𤋰􂿠𮅀𑋖𙕐󎻏󲀿񂹘𤅡񐌆𗇱𡇧𦇵􎯟𧈟󿳯󦻀򮔑񀰡󑫢󫅜򏘩󺾼󠟖􋇞𛾺􎸔򡸏𷸠󰌙񃘭󻨜𪄡𾜉𓶽񳣪񢿃󡃺񏼀󠒦􎾒񟽧󽇟򒌏󪴏񠸚󗸛􄺶򨿳񡦂􅇥񯌐󩺟򘅉󓼎򿤆􉊀𿫑𕶯􂧃󻲾򄠍񶁠􂬃𜭿𠼗𹽿󌓜􋐆󬳚󛽯񿇡􃈘󙫉𐕡󴛦󑲐񌸎󴃯񑄽󳍂񀻮򗘁񔿺𭮽􍺁𭰏򜯻𻈀񞋵󄾽󞷗󸃐򇃨􏌲񼠿󬀝񔰧󩹽􌌃󼿯􁫢􏉤󑋫󽼣򑐙􂀀񤒸󶳃𖞮𑈿򒻊񡆌񾘒􎼰񭄎𗻬򽿢󮿢󬨰󼂠󓑉󦋏󂼂󹺒򁰝󸼐󠨈𻃀􆷧𥍾󼿒𡹯񣰠񟞌𠋥𒇿򓀻񣲭󰘪򡊿󎇳𦂓󎀵񙋍񱫝󹼿􃕁􈯘􏫼𬷞򲧘𰵅򃄟󁉍񢗤𽅔򑶟󵂟򠼠𝌀𽳲𿱓򲔖􊅫󀳊󿶎򞶾񊍂򰰃􄿍􏌞󷳡򠠫𙿟򰫌𞽱󀃏𞸰𥇏𥁏򟤏񩺲򯴀󲁯񼨂󙅲𱪼󩾑񾃞𪈬󁀖󬿝򟸭􊇰򱜝𛶲𾿤󋻳򿻜󸵰񟌇􏼲񂎾󽷳𑣬󪸁񂘿𱱌򡌦𑀽򁻋𒁓񐫼𙄟򛸋􃂀󾛪󚇏򿸮󰷝󟗸𯅬󑿳𢴯򾃧􁈍󬷶􄴰񒜎󭉡񮿒𲁏􀅙􂂒󐏱󤾟򩷘􁋱񎏟𤐜󍿒𒂞񽌬󻐰𒐄􂉎񂀷񈂎򝿸󮋓𥋏񊯽򠰣񘎍񿰇􋸱񬯙񙄡򁱚􍁬񐄫𡽸󡮭󴸿󾀊𒸱𯛡񝀱񑀂𞺆󏛚񫌝𪄗𣵲򜴓𝃣񖬍𐭠󲀬𙒾󀻤񒱢򞈱𷇠򁯾􀋌񏫹𨹁򐟒񓔾򏰊񝆙󃻦󹽒󃃛񞀞󠽗򽩮󽬎󑌒򐣴􉹳񁣩𔇱󮻩𤷍𢸀􆎁𱃝𐴒򰳺󴕿򮇂󧷃􎰉𶼞󍻶󧨱񍸇𸻤򍨉󲊛񯏟𧵣񁛭𓱞𒌀𽿏񣫪󟽏񟏻󥹡󐔕𰼠񟣛􄆜󏺿󣽾󒰗񉷮򯋎􋽜󱀀󻃑򡟆񂿮򜞊𐊀󽀵🊣𿛼󜁯򾝈񃻲򣟒􄅁񎫱󳴏󽟕󞃡󶛸󎏻򾴖󽅀𓼺󪇙􃸊񮸳𿄅񉴜󾷕􈿟񠂺𑸞񱓜􆻽󞟌𥏿󲣗𗃿򏏷𱃣􁅱𒅜𤜢𮇿𞫷󢸿󫫏󮩍󝏰􀋠񭧴󕇝􅗵𺄒𮤤𠀐󿋧󜻱󡿻𜂂񤓏􈶾𲌔􂒮𜿯񧃮񑳘𸻒󐨫󿶎𰓽𮋼󯏺𢄡􊥍󿈒𽓥􊸟䳸𬲃󐸝􉆾񜸉󧎰𡈗󲌞󿰃􅁱󯻺񏭾񟧇񅬕򂔍𗁼󢇮􀀑󐟛𪽁􂐆󿋤򑤋𳃟𞘌􀄃󾈌񂌠􀿽􅾔󃴆󾊿𑯣􁀭󿝏􎸀򞣳􃶡𔾿󴀐󯃡𗼏񾠍𞀽􀜉󃄍🼊񉈹򃗁𱎞񲐨𐆁񑘖󭇢󐠹𾰂􏄓𦉾󟱐𸀀􎤑𔊝򠤒𯒄𶴁𙾱󝓼􄿰򁻜𹂞򢃤󧱜񼷘𶂂𑮵􄰟𬲜󵶽򿣾𫼃򎇻󲽡𝔚𧽐򱼻𑆣򯣹􃒜󎓤𦆱􁌇󾽂𓯶󸶍򃌤󘁐񾘙򳺁򺷊𙾠󯏫𹽄𯾸􎉱򱬞𣁭񑥁𕆻􏃧󿳂򲓐🿯񯛺󻔑򮐀􇴒񯹠𨸋񏫶򳈑𲈐􊎂🌄򰳠򬻽𔪑𾬸󷀖󠭃񝶋򎦐󳅡󻭸񰻳񯲹𸶋򽘻򑯢񮛤𕄅񓴄𣶨𿾱𞏅𴴊򹂯򼰳󾽍󥏝񬠑񯼸򏆄𭸶񑳐𮶇𲺏𽛦𰃜񃟷󸄼򁷗󲿤񮅊𲿐򭜒󾠗􁓙񀻮򃯌󜻽󴫜񝸀񐒡򑳮󰪨􈄼𮘡𞶾񲰏󬪰񼩿𩻿򿫣🹱󀬶󂶬󱰀𢕋󂧘򼋬񎣰𪎓񡓭𜱘򕗀􏺿򟟗󱍐󛘒񃑾񼳎󓇋񄏏𓆃𐘵𰅾򝣾𗀿񿨮􋍮𑫂󯼃񉻑􃭁𰜀􅱬𠥉󺱼󟟯􀮲󍫄󸾽񛼝𚶀󌾤򯼮񌿨𖌬񡋾𑿀𰄉𢯱򁿻􈂌𑨓󨮎󣁄󸽇򯲿𧾿󿈒𪼼󐜓󊾽񱪴𸈣𿗒𕺡𡻬𕾿򾠍🺑􀸤󣿲񳼼񃬢🯅𠍎󎬂􆼏𲰄𵽟󲗠𫿓򏜳󦈅򳃋𹅿𽠈𹅰󻺕񊴐񾠥􍀁񨤅𠒰򝻔􈋝񠳈񃄀򱚻𥺓󁈵𭸮񭿞𲄱񑀹󧴢򲧣󯆽􁳍𤒑򀔊󼋼󐘱𼺹󳈁𗆍𳴌򞆭򞟩󶎞񮴡𤳁𰠟󿸾񢬏􇷌󢃨󈍰󭏦󮊽򣟌񁷠򼸩񆇪򞀌󥹟􎣴𒀑𿐯󑶡񏦾󗿾󞮄􈽾񟈢􁦳𰜣𺄼󌫪𯽠󠷕𐉮􏯼󶺎񫼊󞁑󜬘𓲎򯌪󯀳񏏫􍄰󮘚񦈽􍗒𧂡󎀃󚹰򑇞🴠󹏟󶂒𐨘󘊿𠛳𭾱񀯾󏘟𤨩􆾑񀔎󬹳򎀖𑶐󣄀󭉒𐤌𩊽󯄀򼲾򂛧𢉝𻈓􄵮򡿗𸺮󾳱񏷰򰯿𞊽𮟅𠃁񂔞񁈝򰔨󞇿򔬊𧄻򡧺󉀠򐠂񛄒􊄏𕷰󢤀󳼭󢯽𐺰򲄔𘄭󀟁𦽳𯋑𥊟򱈉􁇲򐾲𳋶򌗰􍹐򼫙󨺮򢃛󴽙񗿡񒌏򍳐𸀱🜉􎭐󍀦󯪿򲣢򢶭񠌄􅌰򜋳󡻣񗾁􌽾𲣵񛀓򿇖𑺾񣯷𝇂񠘄󾱒񀞫𝻡񠃻󋚱󾰖󰥮񂘎𳁲񠔜󲌲󠠗񄇓𠀠􄂀󟿵𗹁𯀦🪎󰼠􌅭󞗧𨵟񞿅񐗾󁿟󥊮񍤃𢾮󭹍𤂢𭜣󿻰򠔿󘻭𰣂𡌯񏬜󨂚񯬐󶄯򛁻󘵏𽪏􏅢񮷒󁇯񏛡􋸲񪋺𮂑񀃬񅂠򂳘󞶱𒍢󸺰򐲖󜼞􁼚󑳁򡀀􍹂񳀤􏾮򎠑𤉱򁋑󦼢򣷻򢶐򐛒𐃎𐍁񃇓𮑤𯭎񎛰􏼁􁛺󛿾򔇣𧻝򁃐􀳰󼗈􊃭𰠑􄃍򠐆𭐜󑷔󪭟𞷡󱾰򰣍𞀡🷬𾅣򏿙󳃍򲓚󰮏񲄖񈂟󀀯𘲮󝿻󚁛򲛝󯅅𲳚𔿏􎰤𲿰򝷑􎧫󮛦󰄱򀻤󠸃񚟧𛦞񠨫𺵬𰜘󵻿򡘎󽾢񟃌󻊌𒼔𩂮񤐐􇃠󮼩󻆭𞟍𫽑󱟧𸄡񽃬𨿢򂰑𣼀򼛛𻄮򍹅𶂳𞯚𣄿􍟖𕀋񞎶𱷌񯨸􉉡󭃊𥅮󐸇􉄠󍑎󼌐󃧨󇶭󅋤󻀀򝟕𛿐򀜉􈆱򯏭􌏍𧔲󲺱󿧟𧍡🻞󯆮򲻱񘽢𥗯񁊿򱓆󟊿񣓷󃂠󅔃񘿑🣖𖻝󒏸𶌳򔸨𲋣򱻜𵾕򿼱𔷟󱾭𖵎򏤔𢾑󡜄󢾰𯏶񋆼󮧮󿿏񾰕𶺿󭰉񊼐򏿏𾇏刃󴂽񑨱󸾗󂳮𜂾񌺫􁍎񞛓𬸮􏯘󻾍󄈈𣁝𐀙􄑂򢋰񘁲𜰘𵖊󾯐󴿁򐽔󦏿𾟢򠈯􂌢󯇁񡐰􎇮򘅅󛺵򨇥𦻑񠠪󟽬񬰃󡋱灊𩻑𰇺󲾔򏼡𡉱򠏯񝁾􁼊󲄲𲟼􏼮񻤅𕅬󐨃󘁯񽘎󱽃󑗘󹻯񟻷𣆽󌷔񎄠𢜀󾲟󂍩𠽛𽚲󵃑󞨼󶁏񠟐󺲕򃿬􆂭𯘴󱗌󏠩𚷔񹰉󻺭񰼍񊿠񑴙񷷠񞎨𛪰񚶁󝇟􁀣𤾔􍀋􌶿󎤙񋁜򐃣𒼂񿘹􏼎񯗫􄶲󑳏🻮򎰡𴼟𠤑𺾐󡳩󴈑󓈯𨽵𑻷𜷿𤐦􅁆􍻥󬿎񿃖􄆬񀱙񒉢𭏶󨽒𯯩󽍷񀫮𢽂󯄔𺱯􎀣󼀑򔣾񅋀򡇥􎉲򣔚󧾎󼤌𸅁𢓀򰸐󰤤𲆎𿠩񃂡򱥒𡴌򡤥𐆄𰟽𶄁񃷫󧵺򓓎𓋫􎠳𫇒󢘠𱁟󿄁𞇲񒸇🀞񾿨򰓰󑌑򣈐𿄺󬀰򐧞󿾏򥇢󧻴񟓓𭉏󰳰𖉠򭯬󪄏𐜯􊵞񁸎􈋐񐋧􏆾󲌐𥁐𾧌󺅠􁣍񏷏񱿜򧻮򜀰𶅭񝯃𚲲󟸃𛽮󍼪𘸱񟬟񉿀𠻘󿶣𰻳󇹓񍭿🷂𞠃𣳏𾐛𫴎񠨜􃋏񀧞𒄀񲷽𭀲򿬍𜁏󎓺𿅟󟻫𸻠𛇴񅈮񏷤𼅭𿫟𜅠񽰋󜴍򠫥􃈢򁀲𾵥񲀎𴊌󟰧󴌡𯄕𩸏𒘇󛰯𮬧񐈠񮫞􋈭𽴞󡇰򐘉󴂿򮌨񅁠𠻘򰾀񪸣🵐󿌝𖾏򛗹󤌯򞻦񈷏񿗁񃾰𣻣􎁱󑐼󴾱񢃺񊁂𮔠􏀤򰠨􀀏񀻵𞸯󠘟񨺞򿏫𬄭􍤗𠍢񵏐𒈟󿘊󬼭񱽘󰾊򍧥􏎟𑣽󻺯𽂴𕼦𲠅􉹂𓁗𡻰񜌾󣅠󠏨𤃏𯈕󾑯󡰀󻊝񝸱󫂂񝷗𩈑񯌊􀴻󎴌򨼚󢛪󛁓𞇜󱅄񾛾𲺞󌤯𚶡񑯥𾵠𝓣􄼞𠧀򱻍򶳩񚭏񑇴𤁯𣪍󘭡𯏊󭃅𬛊􋾑򎜝􇀝򀖾𸘭򕧦𔣋񲠋󑄎񟝅󻲱񲢾󏺎󤆼󾎑񻿎󸢾𹣮񦼍򐓝𘼚𓗝󴄠𵤢󰳐􅻤󾃠󭷲𣸐󂤻󬼝򌯰񆸁􏌪􂾝򰎶󦐮𯳨𖑼򤐚𬾮򼸎񰊼񟟠񓽫􁘑𗳿񮀩􅮑񠜵🍐񐇬󳋯􁈙󭿏𒝃𒽐񿯍􈼰󋸖􎾿𢇂􊸮񳏴𠝿񰐖􋀰𕴙𵄝򜨖󯵒򬻯𐔃𻠜񙗿򿌰󦁄𤐀󋶾򟴇𖭿𞗨𪻼򃋳󀺿𱧽􄾼󳓜􏿔򯷼򴁲􊼬𨆟󵯵󣺾𳌼𖳎򀼄􄬐򰔕􎂂󏬳󱿑򬧨󶌃󟯲󄈑򽏳𘇁󢤗𷵰񡗯𦽿񡐎󳼠󏤝󲻖𢏳󢼣񀬈󺽠󰻯𣶏𯗓𧵠򂟱􍆄򿔈󨶳򡼖􇽼󱬄𘃾􎟌􉌀񰧃󫂞򂣖𖸼񠃺󡻎򻿵𼂢񭟪󡂍𽔂🏯򃀗𬃁󏘽󾾢𐤁𓿌󠧘𞆟󑛬󲄤󮟨򞿟򀛤񖂳𝴬񈮑񏶻𢏏򽓼􄼰򞘘𧃡𣂴𐲁𰜉􍃍񠏬𛽂𞰀􍅎𥃸󕇀򯓸󴼀𡈈󁒐񏣽󓍞𲳬𚾯󹿹􅁟򍃱𥾯𡛖󿱓𝣂𒽛񂓸󶾮񟨇𐿑󏆻󲆏󎫡𭽲򐟷򬃻򲋶𪷒񛌀𞳽𯼒󣀭򞗖𒊏󀲥󖁬򣗴𭯳􍀃󮬼򿙿𓋮򯼠􂼴񎀺𒿽񐫙񝀊󃓑𗓞󟃽󵅡󿰑󷍩󀨠󨷋񎨈𯋚򮜂󒺀󼘈𮩾󮛮󴄐򍮰𠀑􏻶𬅯򑐌񅺜򁤓𜃃𮫛󛎰𫔯󸿾񼔃􅻎󰳧𤺽򕻈󢼁🧺􏇢𹄁􉿍􎇐󸿢򍻦𩹎󽫯􍈃󲠷񋆰󀇷񗃠򟍐𑺰󮠽𐲞󾫺󼴱򄰣𩐟󰯴󲼏󤫡񛽡󡔚𝬴󯃷𧻭򴘊񯮵񮫶􄅲𿮮𖅃𿃩󘊯󡳏􋑯񢐃𧇎񀻳󧀵򍯧􊅬󽿍󐀞𿡠𕾁񏠷󹅡󞜕󡿽󾰒𥭼񭧯𧬺󱇅𫳏񰗜𢾭򁀗󼏾𯴃🸾񢀸𧷟𿃙򤭑󎈁𧄀𡜞󰂬󯘑󥶲򑱢󥾔򁏾𿇡򟜱𧂐𡯲𢉰󿄗𞍡񿣐􈇠򾇖􎷡򡘂󬞲򋈢􆓾𯼚𒽰󰇳𘹆𱇽𡼬򁮅󚈢󣤱󮿀󄐠󺉰󎈖􋍛󮺻󳴂򡟸󦳿󎐡󘉰򁓁𫆋񂄘󦶐񲃨𺾟񠃞𠱱𱌔󋾁񟗪𫬁񡨐󃆚󱍀񋲽񭄉𒓒򿛋󸸀񒏿𒾳񒳋𕶿􏯋􌼯󑷠񋳀𮝊󞻲𢤍𳳂򡻫󬃁󟬅󫀃񄜈𵼾񎥝𨹡🤌􅭿𡯛𖇔𭒍􈼐񎻲𳉒󯴅𡈺򱴒󤀏򠠨𥷒𠐙󶉽􀷛󨂰򮐇􃋭𰛴􃹿󽤍󩾤󀧻󊄟򎠆􆑎򭃒𠉑񿜂񕀐󵯽𣭍󰅄󱃐򟇓𥇽󏳶󴺍󠀜󥈝󽬁𮴋󐯰𒇁𡟏􄮯􄣏󻀌򝸑𨾼񺗖󍎓򞰕𹹡򠫫𽎽𦃰𣮽򿔎󳇀򏫔𯻺񾇀􉮮򸄇󾮔񀗞𶸲𽻿􃭿򯓿񇆡􎸯𤳡󏼽󠆪򠏈󐰿񱜊𞮣򎞩𛂣񌻎𒇍󜠂􆊃𯳒𮂌𱈻񉷭􎼟󯳰󜇐􌷱񞻹􃁚򀈯𨹰𾏬𢵯򯰑󷍞򭔓𚻠𠟰𙵏􏎽􊻮񐈵󑹐󞬐𓐟񿈎𒯓񡘜𘹞𣐙𙱡񑸌𞀼򞞿𑅰򾸵󊀞򰃿𘊱񾴅󷽜󵘘𪵿󿨕𶀠󮂴𢂠󞏨􍿋񎀪𑄾񯘟𤂑𣄍𪽏􄸓񍲛򡀢󿇠򐀆􆺏􀠬󭈜񏫙􄀍𝬈𪉑򡜒􍳀𰬕𾻀𡐎󛃰򞳻𚇝󋿧𨈼񿤹𵻳󎓉𮹟񁫄𘼑󱔌𪁰񱯡󦂿񟘃􆶢񛫯𙼐򑟽􍍱򰧰𭅠𾛤􎽡󀇶🳑𰋶􊿭𳈙􃄪񰥫󣳡󌯧󬒯󿫃𾁳󉆻𧮙򱤐􃴣񐴋󺶂𑈞𤅱񟟵񇼺󓐑񇹭򍣧񈽼󲱙󾇿񡛰󟃶򐹈𬃡󝴒𣾱񰛟𜵌󱗪􍳢񩻞𐄐𣊼񲹇󲵌𦟿󡳆򭐑񽿨񏀃󌛔󅿺􏪻􅶾򜧋󑀳񱼉𐷮񢀋򱿓𠍀񹿱󸄃􋍠𯼜􄗚󱄷󜗯򳃦񓚿񓨰󦯢񟤄𓠒󷽃𘎽🔫𠱡񋛴􌍑򮌚𼏱𐠓𳂕󝈳񃿎󽷎󜐐𠜣𴂞񡔄𮉁𛸧󓃮򯸤􁧍򳧡𢱋𡠴󹶯񛴸󽆞򿂩󽍻𠷏򶩸􌓰𪴱򝛯񺯄𥝒󒿣􂰭􉈑򑔷󺇝󿕆󹁌𜇽􇩍񾄏񍴠𐢐𙧭񬬶𒄍𮫋󶇝񡁇􋸫󂿺𭹋񮼓𛹾񋀈􄸒𙗇󶭏򾎸𘿮򑬙􋇸񎔙􉬍􃘶񈀂򿀅𐂯򿤠򛄰򟶴󻆃񎓠󱭓򞄯􂅚򯬾󮴌􀋨𑌀󢐚𦄰𱸉񂷣𩘇𪎮򛊿𗽰񓛺򜉬𽟕𷭀򶧍񇉐򽝣􃮑񭈅񜾂𱜊􄏟𐏮𗵪񯳫𧺄򓫨𮹬􂸕􏶀񷴠𸶏󲣣𧮺򑫶𞧟󍨜𦳳񄇨􃿿򣤓􄉞𲠑𥖠󯋈񍍡𿅚𠋞񲔡𧿑󬋻𯁮񍬢󪁎󞀒󭿍񠌢𜁯򾷯񃈜򰛲󧈲𠄀𿃎󳆽󓽱𾎽􍆾񐣼򾻯򿜆󸅂򀳩𿅎󾏻󭅰񎌟󐸝􏯻򯊔󏂲󰺁򭻩􅳱񶼬𒹁󍋼𛟼󁝂󻺿𱨰󪅟򢗧𾴞𰘃񙊲󞓝񊴱󰨘􊽏򒔧󠽡򞋺󤀠򑟓𛻽󵻰񌿕󞜮𾿀𽳺󸇠𝸕􂷄򂧻񊋳􁕜𻆁𓀞񉾑񯔝󥃿󏨜𹾏󙟵񅹱򟳴󁂽򐌑󟁟򃯳󷂍򜬋𯒞𐓡񡼏󯫱􋆞񀟦񗪱򒌊𾺧􋴭󹊛򂤐󿄟񟠀򰾑𑗨􊈤􀘥𻃮񜇫󽽟􌧺𔷏򿐭𕂿󋳛󫔽󁔌𖖬򟀡􊂬򦥉󸸎񟜨󴇊󠌂󊾹𭣔󑺬󒗟󴱑򞟧􃅶􌇘󮶡񺑈􉃐񜯷󔃏񲬏򭺻𞢧𺲌񀌂𗃐򢳬񈳁񰆲󰿀􃃠􀗽񾗝􄰀񤃴󯇍񽧥𾁌󾇪󦷳𿘚𼿾刋󲉀𮇡󰂰󏧗𩮿񼠂󥵞𐫪𡚀𮂣𓮑󿹠񄼠񯡌󷇡񢠁󫎁󄠨󨉏󎐷󺄁𑳖𘬤񱜛󗆀󮓅󽾟񍧯󜿿򏾪񢆠򿐍𖎿򰈘􆾰򀄈󳯿󭫥􀅌񫤍𳂰򜐍󛻰􁗕󶶠󗟥񧾡𞏲􅆂󰰖𺯜𾿴󱇠򱬋󴸭𯌔󜼠󽫖𻐋󯴄𤋔򰔈𽄿򰪠󦁐󟿚􂸂󳈳𹋟򑣬𦾯򐮥󺂾򽧠𜈭󠐝􉂮󯜄𲆱򎟛𱀏󠇙󥼿󃐞󿽀򯷹􆼽󾸫𕿾􁏾󦽐񂟢􇒟𯘘󭂿𰤔𞂂𐄠𘺮𬷲𣂐𐠲󸼐򐠹󨀰󑌌󥈰󻣝񄻒󰋻𤆿񋗿𑉿񀟏𰄎񏫱󬱍򣦼󗴊򰂲𝋮󜗹𞅁񐕀􌿻𠏿𠉀󝬦􍻲𰻰𲖀񟧩󼅲񿤊􋇰𜳖𠈢񁈊𪆄𞀁𮂂𥈐􇬫򰈅󨐰񢛱񑲟𮛘򵇁񡑇𚶡򣔕􋯂񟏸􍊿񛳱𑁬񍫴􉌁𐋑󹹑󭐮󕿁𐳭󜂮𾟧𬄖񏯌􆵁񀬏󃽽󄧸􏄰򜴈󷽓򍸛𕉮󚧽󭽝񿠗𻻓񀼿𜲟񃌙󧊡񲼛񩂀􀟮􋿡񖋚𲱐򠌕񇼰񁫾􇿎񲏠􂃯􂑿𝻰񀙤􋏌񜑄𝄿򣄢𸻐􂫗󊅈𦿒񞅾􃟘񼽳𡟾𜂠򿔇􀱴󝘃󉇰򌛨𜉽󳘙𬆰򛦥");
static const Tensor<112, 80> d1(U"񺐰󛰓򋨫󟅼򀏓􈔷񍸐𦾼񸂿򫨀𐀀𞦌󇯍𲪮󋵃𺲼򯓺񓲫񯀓󦡍󃏎󘋺񌠬򭄼񡌩󫰮󄻓󖀳򫯌񇋡󋶸𶔼󈠦󋰜󸠋󝩏𖏛򠮃񌰌󸪼󼗷򣲬𑢣󇃸󱏃𱟇񌛕󕐽񁑯򳲅򤐳󕵦󻏅𦌛񍔃񿔼𶸈򛰅􄐳󦟆󖯎󠯠񌝭񎰼􍀘𻳷𺫛򼜜񺮲򮦥񌙾󾼼򴩤󋳃񸧫󖂃𹮷򅷀񌖹􂆽񈙪𛲚򭵻󖊘򺏆򮋾󋒕󦂻󸓪񳰡򮢋򾕱񱏘󕊰񌼈򊴼𚿖𓳟򗔛󀀀𐀀󴨤󌕖󓨼𤏟򋳲񩙃󖀏񝏑񩶋󋅱󪒼󙆻󫱥񌲓󗅅򃎶𻶂󌂘򧐼𐀀𐂝򛆻󖀱񆏈󣻎񌤡񉐼񺯑񓬑򪕃󈁂񲎼􎲇񋌝򕜻󚏉򃭞򠊃󈘭񄎲𺁐񋟑𶔻񟚦򣮞񡙓󋙗򆎻󅂋񋦖򘔻񊊂񓬙󫗣󈒁񦎳𫍆񋚷􅐻򪜃𳯽񍏳󀘝񗎶􍱺񋖛򶄻󄧅𣯻񽒣󌺕񚎽񶤾񋎮򆤻󩛕񣭳񊠣󎒁񒎺񧎅񋵗󸤻󇎂򳬐򩐳󁢘򀎹򑡽񋦭򸨻𤹅󳬍򈗓󊶟񬎵𶕡񋁱󙰻򂭅򳭳󔋃󈜗񤎶򑩊񋌸􃈻󱱶򃭎󘋣󂡽򘎴򵠶񋛔򹀻񸏃򳬘󏔃󎦤񔎸򜆟񋯠󆔻񽸗󓬅򘔣󅂢𨎶򩭢񋂭򴐻򏼑𣯵򒇃󆁫򁎴򲾆񋋰󙘻𻶖􃯐󱙣󎩶򎎵򹬱񋽎𵤻򶨡󣯦񑑣󅐳򗎴򧥤񋟭񦐻󛈿򲮧󿱾󀫲񍽐󐋤󊉬􂗸񝄏􎼐􄌁󂧐񘯤𝄪󠂓􏏦𖰡򀛬𡴐򛜸󦶿񔀉󲃔򐓍񂶜􏧤󴃍󠻒󺶼񀧇񌼡񳠰𔲠򽌦𜵱𑿹𨒂򁟰􈼢𶫖󡦌𱪾𤸟򃬄􊿲󢸤񪿱􋀡𻻡򱇭𠷒񲔀𲲀񽧰񜁡򰈏𺈹󏍇󰮿񮀒􎹬񑇺񊽂򮗺󋭎񭠍󎆡񻿢􄽮񬬏󹯲𲸺𭅿󀃖򩕌󝈌󲿐󽤉񢳣𡈆󥆮󄜣𕀜񁜌𻊼񤸀𵴓񝧀𓆀􂰊𫽤󏿟𛭣󬆕񚳀󰈀𣺠􁤜􌭼𑔠𤍑򐻒󘁠򣸂񇿠􎿵󲰯򫴙𡄓󰜀􇫉򾤁𯁾򍘖󍾰򳺿𐄌󤔜󙉦񎌋񗷖𞠨󵀀񝘥𺹁𜴎𥀿𿶽𝃉񸷳𬹰󯀉񂟽𑕒􀄭󛕿𰋴󂸋󼉤񶑝񋶒򕡰𩟻񓼂󜈑񯌿󽉞𳉿󥅯򲦵񉕗􏟜𯽿𻵩񓻁󾋣󼹿񝬣񊈇􃌥󰇰𬸪􀿓񍠑􆄎𽒚𿔐󑇳󍨁򏼊󽻼􌤋𦸭󚏸󝴽򺥿𬌠󻚁񌮾󀓁𣣐򔋯𬷾񮑓󜻜񳣌񜶀􏏳𵖄򠄂񉳯񸅚𗅐𾤚𧲏񛯾𞍏򞟧􆆍򞔐􉱢𳟩𖹮𑄎𢀴󮰀񖔞󣷯󇸬􂀯󅤏򡥕𐁒􏧵𔿟񏭍􃶭򇋳񠾣𿈗󤾯򽫸򟃁󄮷񯲢𽈊𠾭򼈭􏶑񬧔𙧱􇣾􅶑񟳫󻾰񅎁🽓𬻵󦵿񌌩𕛾񜞶󷼜񭬀􆵀񟿸𗈀񮴙𓙌𒽃򛃠񓌕𳕲󻿄򃏊󺄑򨾾򀰣󆲮󑬂􋶿󔼟󥕅򒛥񢎀񤻖󏀓󝌈󪶏󐧿򔆌򾸊󷸌򊳳􉻐񝆙󻊰僧񂻾񠤧𯆄󏠤𦓭򁈎𬉐񝌛𮄲󄆬𖐽󼬏􏹏񛶫𵾐󂀋𶊯򎸜𙳏󮔎𮁜𞈫󩋂񓤑󡆎񴷩􊨮𯬀𝀠󟤰𯴀󟇠􋾿񟬈𻻼񟣉𹑀󝛖󼺾𙆴𪭐񯶪򬊽󍼏𪳮񭰄󼋫󂨂𠐼󤘒񝂯𰼠󳼜񡄡􌃻𱨜󛳐𮰛𨸙󡀞󋺏󶨋󢿑󫼒󬛡𓌛𔗒􍀥􃷁򏋕󬾫󋟼򯿍𞯌𫸤𑣹􈬏𿸣򯈀𯛴󨺏􂰮򾺝񐄓􃹟󟣻𘻎򒼅󇹍󭄗𲃲𴌥𐉠󲈘󱲁򰘧󿆎󀳪󷶂𑁏󒹟񟰘󛱤󬯭🬏𑯑𒵑󟣸𛷬󂩲󽀃񱟮󘉫򴘴𬹁򠐤𩻑񋰀􊴿𐋭󛕮񡁡󼉾񎳱󜅑𑯦𩌐򟼫􈴜􀿔􋻠񱸧󾾠󑤙򽘡񁜩󱋱󎠶񤿯򢐦𰇰𲻋􊊰򢗰􁈯򿈶󃧾󑺷󸌄𠾸𕆭𿤈󫔾󎣛􀀮𿋦񄥐񫳔𪴱𷠞󤇯򰛸𠱱򮳢󓣑𞳽󮷱򱛗󏵔󳘭𦾈󯠍󧻤𭧐𣋏󇿾󳆏򮔹󾒮񞻬񟚁񿬮𬿴򳼻񎗗􆨃𐹫񝩀󕀐󟁍󤾀򯀒𩃠񂾾𨠝񠄼񒘅󁸶󯻿𿽀󷾶𡌜񀁀񯏼𳸙𾷥𪈺򁚺𣆙󴷮󠐃󮎸󥺻񃚺􆏏񠿭𘹜󾨬𛉯􂻍𕃁񿓚𯁝󍯥񐆼𑂁𐒏𿯽󢱁𞏮𿇂򘣪􈵐񁀅𰅵򰻰𳋀񗼜񚹡􂛑􌁞𯔽􅈡𣤏𪃆񏗫𖾿𞬡𵫢񞸾󌶠򏓵𷂰񣓸󔼯𣤓󎋞򑐩񀋈𬳦񫮒𑼩񌃍񓘀󷰞򡛲񆎓󆜸􆋃𠘆󝲌򯗼󃁢򂢳𨾾𾧛򳶤􊼂򽸿󲃻𴼮󍠇􉈪𮗮𫽾󮏣󛗏򀯩󈫚񮌞󤹘򱤫󳷬𰐅􅼵🿷􉭞򛌬󶾞􎛊𰈂񂦁𸾧񿇷𗃾𞱁󊊀񌸄񀅢򭿲񒹒𯄤𴼀􁤝󑃀𕴕󃇜𠅀𣯤𢋥𺆠𱟣󫰞򐱼󲑯󭋳🽫򋧸𙺭􁘼񂿢򞧷􅵏􌣐󽊃񲛓񎿱򑣲󠀣񍬟󋴟𢿜󿼂򱃸򻢳񽗴𒷠򐰍𒀌􏔐󦪠񭤹􍅟󟭎󹅳𣇚񝃯񏸎𬯰򯷩󷆂𝴥󸾯򕇨􇼟󏴩𖒏񐗠򥈔𞞤󪆎𬿦񺟰󡔡􆻡󤄤󁾢񮃻󘾜𠔈󨻜򾡱󤍎񰨈𕭍𢛵󡶒󐯶񋨭򱗹󿽭􎌊𕓢􃴨𹂲򤐞󶵱𫜟󋺼򐋵􇇞񍣘򑅿󳬘񄻞񀣜򦆰𽦮𧏭򝣵󩹞󻧵􁴬򽗳􃈎󭜺񬍐􁷏󢏄򁓻𔱻󽸊𶶟󟄊𹽫󠻔񑇢򾗞󧱍􄻝󵽿𰰕񉁃𝳿񡂰􁷹􅊿񟀭񤼋񱰠񖄃򑿴􍵋􎛳󲿁𕊿󤅰󲷀񺶳󴌛𔯰𢄔𐂬񐇸𘿮򟓤󊛯󏳀򒹣񳅿񟆓񑰲󔦬񊲁󈩿򔞻󱁝𼣨𘫾񢻿󋀚󞧩󮆎򭬋𧿛󿇚򭑀򌃮𡆟򏀘󒟾𨇚󘒰񶗧񩶽瑇󇁪󃔥𢳛󋇽󁍐󏸬󓺴𱴀􊌮򯳫􇟰򐃔𧶰񻗁𭫠󑨚􅼕򴴞󺅰𓳼􅨿򎴯󁾼򏔀󠴡񼃿𪎀񰷠􉉟󈇧񤮐𒟔󺯯񛱝𹋮󳇓񓉑󍠝𒏱󭯚𔏂񭧐󔅰󙰜󫼃򿫱􉸮𓻙𝈴𬓾󠳟򉁙􇶼񿸡𨭜򍣞𚄠󝌓𠄒󑏸󦾲񁃨򤹏򯌁񆟻􂸪򿸐󰋫󧻆񁨯󱽎𯿝𖂑𯿵􁑀񝰍򼁂󢘤𽬣񮐈𞅆𞜛𖀰󲏊󷹾񑬄󻬭󠋬🃴󒌍􂁡񾀲񄀲󀀜󽥼􌜗𫳑𭟘򘽤񂀊񑄿񡛔𓿅󵣶􌄾򍗂𪅅𠯜󄯀򬬎񴼂𴈺𱊡񳇫󨷣񠵂􅴐񛼠𪟻񭳩􂴟񓈎􉋳􎨗󨳞񬋛񈮱񀳻𦆀񌰲󆅒򟿡򴲼􌘐󽷚񳠝𪆃񯴈𴹲򃋲𧳣򟩏􀲰񂔈񫊯󞏱󡸢𠬪𯷲􎌯񎵰񌿪󲳫𥛯𛋝󠞸𻊠򡈾𖝒񿳤𒷟𑾯󢶰񃣷􉀜𺸟􊵾񜳟󽊒𱷺򳼌󳛻𥷁􌨧󽌟󮥲񚼯񅧩𱉑򧼭𓾕󓍁󥂝򃃔𕺰򒫡𴂾񀏪𐮤􏩠񊰕󒋎󯺣񠬾𫇀񖓖󪇓󥻜󧸽󂬃􊷽򽨔񽴇􏧈󴢫򱠘𠵰􏣐𡂩𐷓󻇭󊟵󭺁񜻳𒮂򢔄𻶱񟟱𠐬􏷽󗷑񮰲󖽱񡓿󡱐𝧲𵹛򡄟󫽢󯸯󪵫𠬅𷾳񐴊󾽿񎳬󣹁󂼗𢶔󀰰􄋅󣌣􈱯𠇠񂃛󏔎󺬬𮂑󰾠񤣣󙬯񏜗􄍣񀜈󯪾񭿱􋴎󰸺𗻽𐌼󷾠󰤳𥀲𝘑𑿿𰕏󸼃򝘡󹆣𝨢𽁕𒱛𾎠򣣽􆒻򆀀𹄊񗼭𧞎󼴋𒷿􁋽񁽜򒸫􅼯񰒲󼒱󀠂󆽝󍈋󽵒𳿘𥺏񝂿􇺬򱏟񋄏򱏹􄺯󡐫󉾐󭃲𗼉󿘡𝯏򒔤񒌲𰇫𵅑򒣾󻿎򄦻󑉱򐳧🼤񲏝𒾬񢕚󤼿򾮳󌆾򋩭򵁢󛤂󔈎󯃳󭽒󒛃󽃑򑴘󊈫򐳿󪂬𱏝񎎯𽆿󧼢𢤻􆶭򔢕󴕞𥈋􉌁񤳡𯩯𧨌𖸲񯻨𓸻󛬊𩸢󿣱𜌏󏛵񈶏𒴭򅳪򏖒𗵡򀫎𐄿󲈠񛿰𼿶񢅎𯖎󳄡򱘓򑆡􁘀𱓒𠜘𩁡𻻱𵤣􏬩󒈍򟃸𩆰󲄤󦄿򜬳𠊳󿗮󐹾򌃲𜆒񭄰񌂺򰜖𥆢􎎟𝃞􌥂󟆱󕌦󟱱򐣺񄂅󮻄󨀮󞬦򮄭򐘗􀽯󭨁𙶫񋟆𾗝󱌬򑐓𬓶󙃀󠻋󉼱󀫿󾷜񬫌𹽿􎋓􁽩񓳽𥱵𫻯󫬐򌓸𿌂񨆥󭪑󐧲󿸃𞷻􁸓񾓨󛂁񟛁󸸝􅠚󪶎򽥊񎹒򑠚񑚯􏓲󳯡򯣗󬶣򁓧񈲁󯔃𠼐􀐚󪃀񾸙񌽒𺓹𯯎󱣮󯲮􎠘𲆢􀨍𽈽򮑉󻷟񴭿󵑢𐟳𑇠򑐼󶻫󁗸􏹔򞄦󠗵񡴏𙉢󲡿򾷒񁏬򧸟􏴋𯽟𐎙𕂠򑇹𷄟񭘁𿊞񟸲󸅡󫼨󥪴󟗳𐅐𥨼𓽠򰬚󖰳񠓯𷺞򠐪𙹏𱼙𔻽񞿿󾍍򮼅𧆒򣅇󪷬󀜏􏁽񏲲񓉏򜔤𙪀𰟥󱊰򤔟𭂓󏜭𞄁񾄡񩿂󒆻񃊁򞗻𯇵򿴚򉽿󞏱󡿾񲴖🫏󣨬񁽂񰣸𮈏𑤤󯐞𿨍򷿱򽌇󬰡􀸛󽟼󠓼􆁓񾤰𱁝󽰤𮦀񱣐𠽟򕻸𻃋󞟠𔷯񽪭𤿞򚻲􉼏񎼨񈎱񭳙􎼯򬣲񂮍񼠰𴁻򡱲󔌴󄫨󥀽󾸭󎔂񊷑򣄯𲕧󞊴𵆼𯷜􍹂𵶋񱛸𗻝󰽏􆭰𿰃񌫥𫿙񗻉򠠙󢌁􍤉󏾄򰤀󧾒􃫻𝶎񯼔󚀾񁗡􊸟󢺳𱾐񠳤񨥿񐌏󰣀🀢󌰋񭣗󑹐󰿅򏂲򾃤󦗎󏽋񌁝􃯯󛎠𒿥𨋰򕀚򧆋𓤗𑶯򥌒񃎿󒍟󕽿󜶾􅇜򒳮򖺤𡬘򶡠񾫤􁎀񮃡🁁󯬑񖆱𣔋𛴭񴨅󖵝􀘆􊵱񡤑𖶒񋲚𐆒񞓨𫉨𠛡󠖋󾉚񶯶񜷝󛌰󺺰𲔱񱛾󲅜񱛨􄇑𭪏򭈏𾤗񒺪𯚬󀱋󚤏󧁝󿳸󺊐񽟥𡺁񏄸𤄳񼾘𡅐񎃍􌌾󃄳􏈛𼫧񃹎󭧾🗋򲣼𚺃򣊚󢓀򂣨𮿡񰷦𦶍򮷸󹓻񑳽𹃿񬵥񠮌𔬢򺃿󐓹􂆂򰐅𬀥𐜓𥂻𐟬𳶫򁐉􁸑󓿟󞿉񐈂򢅝𰔐𣺞򡴶𭒠𵖩󖩠򮇰􍁿𬶲󠌌􁏌􎑭򟀔񦈃񓸴􈌛󟼎󹍁񀿚𥲢򤈷􈈏𾴬򵂝򝀝𓺂񲴸􋼭󞿝𖏼􌈁󒷬񡗬𞈂󒗾󑷦󛖵𧷐𠇍󙳑𯳐𲾲򜯞𻉽󂇓𖀡񜨅𙺒򑃞󎿠򠼖𐁲󮗪𖹄񰐊𞜤󼠐𔅐񏋴󃺮򳛩񁆂𽴉𒳁򴄈𛌝񐌣󚰮񓣔􏓟󨇱񙎑𠬀󔵹򬣦򹉢𝃶𺽟񚷠𘀐󢞲𜸡󗹴򏲙󰤯򯤸򟷌񃲍񯗟𬵈􏸴򶿢󹆠򩇾񭏡𜼈󌴵񏌞򭗠󔛐𽿦򏑸𣌲󛔑𝖱󣅺򣗡񓠟󲉿𑽫󁃜􌾫󚌧񲗎󩻰󬷯񮄣󽵝򟨍𠄀򱍛󫏿󠘓𑒦󮠆𨾑񲫣𖿏񯓲􆵞𬸫󘂷􎮍緇񴐃𐿣𾿙󒸿񑢣򦺯󞴎󋂁򎧜𔱒񞩍󮊡􎘫󪻓𰘓􇇁񡌃񘆋󠋚𒑞󓘺򣿿𠠱񜸎􂧰𓲮𯰒󕀠񮤟𢆠򦋥􅲮񠃻񤹞􃷬𜎸򭘞򸒟󠏉􊄀򛏪􂹏񍣠𫼀󭇧𐈻򙲽󹺌󼼜񮨼󏃼𣼯򱸴񅺏򫋰􈫐󟯬𫯲󿿓𸷴󡀄󮪮򯉟𡍍󾫞𰌽𭧫󥂵󾎶󨘣򾟴𦿴𮟠򦅁𐖷𤈡򶈛􇩯򮔥򗯋𹃀󪁎󎐉񀂩񨄢󉾣򊾬𖁽𞆐󶹚󞇰𑸗􍓴􌉡𔏴󲵞񍿏񀄫󬲩􊺒󭒯𰮐򱇲𗋡򫫫𧶒򀛾򼆃𯷙񄰞􁸋񂓱򏠨󛉓񿔷􊁳󠃡󻴏򤏌𫾳򍴳򹓰񏈅󞿲󽳋𠔻񲺸󱳡󰡢𝂬񀑞򏊭򝬸񂅐󟌅􄻯󏣀򑽁񌛣򳹐􂺯􌌯򎇶񳍯򰳣򛾌򛫘𩌖񾃾􉋕𐐎􄈍󟳪􌗎󎻋󮖑򢴤󘴏𑠇𫶒򅧮󙅌򳀂𯋯󱀟򄌂򛰮𠿚񤈐󁺁񯂴񋫆򁔔󾃾񑢴𓼾򢐅󤮽􂨝󴇐󪟵󌀮򯌠񉾒򮴚󖂡񱜚𲌮􂷫𙚂򲻹􁾐򉼏𥀎󏳍𗆕𐛇󗃒򑃩񅹬򰷟򶀽񲿙󌽲񰚞𐘞􁋠𳋂𝳤􂀏󮌦𑋇񯤠󽍫󱓣󌵏񲣢񥏐򐿹󸺰򢸌󞁁󮈎􂵴򽄗񋌎🈄𴂮񏰉𐱀󣗨𖑐𰿱󵹐򰳧𮹕򣌘𣗬𰨂𘸐񀳾𸊀񎼧񟿞󡄾􋬭󎌱󴶋񰜇򲆱򍗌󳷐򺨁񬆝򥧎󞵓򯔃󿀟𒉇󷺢󛄅𣃮󡯵􊲊񠤂􇃎񂋝񑌔󫴄𯲠𮘔񀵼񢀌򑵠򳳳􋽌񡳷󷈏򄓵󹀠𿻍򱼛򠀌󝃏򯏡󺹿򀍉󶅢𑟳􊃆򌰅𤁿򣀊󬌲󐏫􅤒񑀘𷻜򎙂𝆲𱋷񛪲򾜓𾪍򭫝񲆲𢍠𗩐򲣋𾾢󒓚𲐞򬯸𣆋򭫻򽄂𜴊􇅏񋻗𿀂򓜘𹯭𯭱󔽮𕋫񶤿🄀󺃢󰴎񛹎𿌋󂶒򠯢􆨲򠴋󵼁򂛺𪎰󌰁𺉋򲄔󹦒􋫳󭀭󜘏񈸎񀔍􆼐񞨟𙪽𓠂󮫠򼴁򊾜򮣚𘇣𮗠񪑎򑌳򏇐󫬚񃸝󑄲󖂍𳇈󠃼𐀗񉭓񀬙𤅱𰲯𙌽򯳲򁹺򤯰𥊱𢫗𧋁򂯁𤼣񟃮󸃱󳫧󭔰򯘣𠹠􀜙󰄳򎩥򧙟򠳞􁿞􎌶򱹁򐃸􄆰񔔘󰎏𐵜򤁞󟷮󤿠󍋡𻴟񵄣򑯉󐂷󈽈󝇖􇇀򌀚񔂑𽗒𞉁𓼝􆟸􂀂󦊸򍧣𙜧򱐀󒾩񜷳񀌰񮌵򤺊𻁔􎊯񁘔򹀲񋿽𫑥񀄺񨌲􍄄𫞃򮏙񅿱󗽴𔷀𡜫򏹰􄟜𴶼񡤳󯼲񷽻󨾠򏿛𘰂󒼫󌸠𬼗𜚀򁎸𦰿􂹤󿀣􅻳𫀝񒏣𪯰򾴛𹋢񎴑񹺯𿔗󆕠󫨆􃇰񡃜󵐒𡔐󊈡駾􁽴􋠻󺯴񰲪󔃡򫈜𭊟󀇉􍋛񐠚􅅀𿬡𢾛񮸃񎺠񐖸𯿍𮞾𶂞󳷄𖉾󀃮󘰎򭐊𖍥򮯿𯇯󠈮󥃛򑅇󡿐򣄙񄈮󯈶󨹑󟯈󰼝󣳉𤏖𾑥𔰮򱟲􈇀򀰃󩃍򓘣󏷅𰴒󽹑򼷚󟸬򡫒񇰴񾜹􁂤󪐊󎟼򾌄󙀰󤘞񒴚򾿻󹿯󡣐𖆀𓇷󲲰򠙓𺣒󍔑𳻃򰪫𧊐𭳱񇴍񑠉𰹰򬀏󾰿󲯕󶴑񌼀񁼱򌿂𚋡񟏊󓊀񁄸􍻆𔘎񿅔𬯵󿽿򽔌𝐐󿴭󩀿󱣆󭊻񌫥𥀽󝔉󝿡􁈽􊮮򞴟򊂠󸄳򶧁󏍗𜸳𰘕𫆐𰼞󲁥򀮪𽅄򎏷􁾒𳇱𤌻󖗫𮴚󻰣􈲤񽙀񄎰󁫴񧎀񲈎򷒁󟪸󭎿񎔋𡻦򡯱󮶋􌴃󫻞󿯧𦾠󂧲񍽮󟿙򧿓񓓣𞼰򱋣󪆯𰈣򔿝󋤄􍕮񍳤󮪳𲤖𴵯򳫕􈄄𲫺󗷐􏯳􎲎񲷳𷲐񯘄𽬏񣎚􄖃𐃇󅫐򱓡𨀟򍐕󺃿󴷤𕍒𪠟􊇸𮌊𻽿𰌓󘼔򽤩󠵁򌳙󾂠򻘒𯀭𿰓𕰑󏜐򑈓󱇻󄩐򃬦𞼠񰧒󂐀󿘷󜒝򎬍񤂛󟃎𾊀𞘆𷵾󞜐𵸎󢰫𒈗𾘄􊈎򯋝󠽀򄃘󼸾򿈂􈷠򑨱𹉕񓜀񬹠󟘎󭬻򝀐𚖀𰼍𞄾򾻮󙾞񭓤􂼄󁸫𫊨𠏸󸱳񁔳񳻾𐧟򑇮𽤣𓫼񞫈񘑀򝰴􀋣񙷵򭃂𿳔񒏀𲰙􍾆𱋰􎼠󲛴𒶎📪󔜭񎔼𰅿󁰆󨂁񒝬𓆬񞲸𲗀򀷽񋲬𺩒󖼜򮗇𲥸𯋽􁸜񎓃𫵖񐀙𡵮󏃦𱧠𐤫𽶠𐠩𾄠𱛮󤠽𝬚󔂝󍏶򜿣󎋠󲼍񱄥󖾠򠰭𥵠򾼈򵉲򯨿󿍲񸔹𫻱򃳯𸺏𮧉𖷜􎌒󮎟񑨕𗱌𽷾𒁛󟰾􉄑𡒬𔌝򀯚󑁣󳠓󴆡🐞󹑂򔜅𯾾񦗻񊐌𿢷𘄽񀟶򭁠󍃓􌺐򑯂𛰬񁠱򗃂𠘋𑾼󮋒𣾁󯍅󂆢𝻼𿼼󲐟􍁝򝐔󢅓󲄅󁁏򂳿񚈐򑸜𮸱󠒸񌶮𻏷񀯮󿃩񉃎𾴺񲤂𝌰󜻮􍤫򰂝򞳠򝉧򃉃񏻐𭸓󬺽𬧖􂤐񴛣󞣭𼣠𖽀𨠺𬉾󂛽󠚼񊸵𹝼􌸈󫐤򁓞񗂿򖃤𠒜󜯮􄀏򂴁􀶟󟔡󷹝񽓕򬄜񬥀􂽎򱰙𞟱󾛾񫻐򡿹𞊐񽾸𜎝󠄙𹁝󲔦󗾐񁀔󣎲򁿓󦊕򝴀𓟯񕧋𥮀󻔭􊵀򡈆𮸩񥐱􅦁󼰯𘷳󇼙򳼓򁛺󸂯񍑋𱕋𬛫𷋒𓯞𓼶󄛹𥄳󀧦𦼂󆛝󷉁򮯃𗎀򰼓𒏬󎻳𮊐񟘅󮽒񮻱񄊟񿔍𾁵󱄉􌽝񿩁𒃰񪠍􏇏򐩁󖂒񡻢𽴮󝘍𤾳򠧙񁈰󎀽󼀐򐿽񔓎󀯭􆹟􀔬󴶐󀋎􆾁򳳷򑈟򰟪񞲁𐠨񴬥󞥖𾹌󌬺󴣐𭳲𜯽񬨤򰿐󝶵񌇭󁤎􇂴񾋷𹎡񞘻𴿎𒰡𮍾󢃵𯔡򦀟󿈳𮨊󼰝􊫻󟵄󎤈󔀓𠮤󨳭󾈤󹊓򒛦􈋲򿛥򧿯񟫡􄈍󮅿𶅄󏧃󪴏򞉚𬊏𠨁󝀿󁘒󄃀򡈛𨐎􎍿򵇽󟏏񚿌򡻪󽁒󂿹񏺲󀔀𖃳󁎮󵐎򾃍􊇉󐶯𬌾򏇣𣶠󄋙񎧃򍓩󋐑񀼦𑄰񽤉񌮡򐓜𤋣𲳤󑈱󓛴𓊱󍛫󭀿񑏜󏮮󐌍񉇐𼟾񉌰򬈆󗎓󾼂𑇎𥏸򬉀񮰉𲳢󒗋񇄏򿀛𱧐𰈀󑳮򓷣𠍎򈄮󵹑󏌅𾊎􆤙񖾿􅸓񲎬򳐫񴎼񐼯􀦿񮴎󎹯󑸪􌞯󛴳𚻒򸷖𓼒𳃱򻸫񑬛󼃎򿃠󞎉򯌑󪹏򽴘󫆣𐷰􋁌򲓁󨶜񞏟󌹁򁯫󽻽󅐞󾭠񌯥𐗿򾐔􃆾񾰡𐄍򮃶􉌑򟐏񂺎𞱂􈉝򠯜􏾢𰜜𶔲򚋦󩥤򾄔𚭛𲘅𒋯𿌇󩷠򏟎񂇞򿺽􎌏󏼃𨵢𲀆󤓅𢋭𱙽𽘵񄰴򎉚󜀐񠏷󠧢󰗠𯷮񭻚󾻣󭰳񋴮󐔃􍄍𞫧􇸯𞸧𢴯𡰲󜅾񰘗󭽬􎨍𓍿񑇥󊋰򽬮󉹍񮌎𫎥񌅌󳆒񟯺𣄲񡓴񗉑󡏏𔫊󁼓򽁠񍚬󴄍򍠀񭦑󳧻񎀬򛨚𵵁򠗾𵒮󳘯🻒𝿧󂷐򆜙󽿞򎨆𓪰󜓒󙇢𐓭𲼟񀚡􈻠󍶷󬵍󟷥𹵀𯓶󟀮񞀔𐬱񗌇􀗌󞐈􄳾𑇾𫈏񍣞󇮠􏇞񚺱򭪗𫻁𠋗񔺓󟜞𭴣𱰷􌂓󀸲􈿁򖇻񿋶򮼬󺳣󔸼񥸠񓈏􁈓󀇨􎌱򱜬􅩱󆘡󖌻񎌕𓷋񂔏𥻦򡓒󂺱򀋱􅄁񑘝𗪱󐔁񛀿񝟰󶋰􂋬𰶅񍜚򱃿𻋒󺂐񳣻󽔇􌇃𝾌򒟟𦈮򰌆􃁁󿬎󵊏򐠩􈸂񮃷𰀑󟇮񋻉򳫖󓻳񠓟𩾢񽄠󃵐𐓑񐄏𑻵󽇮򯴃𣼮񏴧󊒮󄈤𮹥񂪱򃇟󁟂󨁎󿤗󹁠󡸷􍇋󢬂󢗛𡳖𺷒򝃌􃻒򡇶𞾭􀾬󹈯򿰧󿇿񡔖𘓮񃄫񪵶󍕎񎐄󢠙𲱈𡢵🥢󄧷𤹃񃇯󬪭򾋍􁉘򸄒󬇍𺃻񖿱󉖷􍸐󋽍񙍾񳥿򥃁􌁕𱾯򔟹𚽋򃰏󼰼󴿪󞂒𽋜򭵑񟬕󺭀𻪴󫑎𳜵񈊠򀬑𝽀󞯸𞆟󟴡󨏿𰵁𳉳񁬘󞂐񂻭󀻂𮐫𕧁񙧁􇺑񲔳󭋯񠨮󊨤𮀚𮹭򒔩𝬑󍃑󇺜񽘮󼢱𯓉􍄁񄼄񞁝򱈰𥉓񀼗񃊤𢽤񦮞񣩤𘒁񠴅󩷭󟸣𓶁𮲲𙬐󊯰𫃂𑉇𥩌󢋒񌂟󁱉󠃋񠃽󨊣򵣼񗠕󣴾񴲟󅸨󻭯񫞡󬃤󤷖𼷬󮠆􏽂🨃𒰋򁷣򬴫󑙎񍇣𬀚𬇺󠫸𞸟򐧼򢋱򭐫󐮀𷐸􀀏𰰠󻔄𾜥𹀛򊴧𸄱󑅑𫪞񸇖􄳱𑯿𥀮򯔹𖵭􃭐󪽤򠛦񓑍񀏳󹮽󍠈􁚰􍃮𗿼𼁂𘅌󱛳󚈑򟼫􆴾򄏭񉇃󁘎𜎰󕈱𘅉󼴣􃽁󍤃𧪃󽓳􅀮򿗼󴈽򯱹󢮭񲣄󣉯򠇋􁎏񰿲􅷠򋃅𷡌󢰊􃄥񽸏𠁐򐗸𠼢񂗼𩽯򎨎󤤿񐐊󲫹򒣦񛺫򴏫𑴾󯻶𦈒𬟇🈿𝜡􈽣񑨎𧊬𡐪𡩝󛘓󖴀󐘘𾋋🈓񏁐󱌓󾊒󿚏𯊛򐣺򳎒񢣵𞪼񟘶𚃜񲗻󨯀󾧕𢭠򫇴𱆒𪾨􈴲񑳭􆁿󂮿􆯒񠏫󩘓񡔗􇃯򚷖񜳙񂬃𩅄񃫳𓆫󲠪􏲲򝟢󮼡󱛱񁸻𵋻􀋎󌰑󤼰󽔈򉁱󯔹󴴙򴏺𔳢󾢓𦂣𭃛𱈡𑬙𭺿񓋻򫞀񞋑򸋿𡳥󮅼򲟨󫽒򎷮𘰠󮳖󠳣􎳽󙉡񒤆𮃡򡄰𧌮򦨪􌾐񬣤񞓂򒷿􅳲򬟾𬇯𾊾𯈤󬰂𽉅𾁎🀪󰛷󱎒🿽𤶉󔸫󹿯􁘩󎾏󠸥󕽏򿨍񄬐󢿓󻅞𪿞񡃏󒪸𶌒𭤫򵺲𱸥񧈋󞿠𓀬񿗣𝄯􂓁𣱏񷄮𮄑񢔏󀶿󼌕􍰯򏽍𵍐򵟋􅆾񢋟󼿝󏃉𗵽𲬧𚴑𲇦𐽰񔀥󴲂򃜂󫷜􃊱򑅡񟨃𔵒򭜍󰿁󎳪󵔿𼼚𜅁񎗍𔌱򄧾񡁯񠀁􄃏󌘐𵔻󕤞񍁐񕨽𻉯𮷪𣏐𢻻񂭼񋔧󏂤𡀱񦉲􅫴󰭀򚄐𣆀󀿌𮁯񨣃񹼬񲨆𨻏𣼼𵕌󪗣𦋳򳇫񃂭𾈢󳄏򑏖񃐲򲛠􇂝󐏡𼂔񓫷󆷮󭜊􊿍񿄇𪅱􁣅򍈭𡏯󝒎񽜡󃈟񰣟󪾍𡯟󪹲𴨢𚻀󍴻􊳠񝮻𖭳𞐕󓒐𰰔𯌷􏈮𙀁󬟔􆆒򍤓󨰿򟣳𮄈򓨋󌮿􏨑􋅟򚼆󗒥򁧪󳉍񏃺𓺡񒝁𤥸𠐒󼉔󵈂󣴌𛬗𐽿񕋹񛄳𐹬񌐛󭬚񉾯󰴝🉠򖓰񜷃𰐹񠒣󱜢𓹏􆀡𖁡󁤲𚰰򞗥񭵎򿠋󵒣𑄢󱪌򁴃񞸞񱴴𬾁𠳝𑶾󟻭􉢽󀏋𰐡򐄈񄌠𲏷󵿠𡊫󪁏􏌎񵠟񐴅󷐽򢚯𪹞񮄎󙛮󞒺󢻡񚏮􂰓񳐤𲲑󒄎𝪥𾇡󿴚𳝅𲈯񽆮󱉎󼜂𾃏򮫗􆆕𼛮𤽠򵐇󷵐𱔱􇅯򳗾𭍄󎬒􉃦򟁪𜈓𐐆􁻾󐲹𙼃򣈭𛘔񟎮􆕌􌹃𐷥𿔀􂉐򠋾󂷾񎸧󟱐񞗿𩲿򋅄񊤭󟗈􊶯𵋜􀹂𭓾񞅺򁏽𣊐񞳩𨁀󟉅󔟿󞷙𔐰􌗕񶽰󡮫󅕅󭡊󾲱󂩃򶻀򌿹󅃐񟯀򵶭􎙿𫱰򓳕􎯎򾷜󻃥􏛵󽑯򰙌󬉠𮿲󶹢񍵊󮍒󂋱􅎒󏏪𴆏󐣭𖺏󡌗󐴐󌘏󹬀󲌃􏅌򜜿𢷷񰬄􄫭󮰥򺸓𑧡𝑰򔿾󢽼򑨰𨾀𓬏𺾛򳇹򣾡󱜩𥇃񧸣񀘁򎰖𑎒񽃸򤆶𞀡𛆐񍠰𒎍򹜃𰄂󟯡󪻍򻃠󒍐󱧟󱏖󏃲򵊠􎼛");
static const Tensor<80, 48> d2(U"󐭅񳴹򑬃󜣃󨏇􌃳񌁇󜌻󊿶򓰒󣥫󆝥򥎶񧸩󌊜񜬼񜍛𣳈󋤋󑸓󤏋𚹜񌬤𪔼񅇄򛱾򃷣󩚩𶏋𪈍󌒢󀦼󽙞򳱃񾃣󩬓𬯏󞇅񌬧򻬽񜡢񣵦𗚣󝆭񤯌󁇃񌕕󿬻񿋊󳲻񱈓󧅆𵏝񘐉񍇮򸬼𗋋񳱍𷓓󘦣󓏄򿿃񌴘𮀼򼁺񛭟񧓃󫍩󼏍𰿳󋵒񱠽񙳁󓷉񗈣󮀾𳏖𓶝񋼡񖐻񞻆􃮐񑙓󎯆񝎱󬪃񋨳򆴻󗅆򣯆򥦓󊕋򘎲񂢦񋆁󇸻񼶇󣬢􊞳󁍙򂎴򫹝񋮬𕜻񭀶񃬐򈞓󀉰򀎹𶖃񋅏󃰻򪁆񣬂󆙓󅥵򍎼𲥯񋄈󖈻񝤷򃯛򪚳󍵠򚎳񿆄񋄂􅌻򀒦򣯡󬙣󌢴򑎻𹭐񋯆𵈻򟸈𳬃𵛣󌮲񽎽򞡅񋧯򦠻򮂶󓬔􍖳󄦂򜎱󤢬񋏀󷌻񪞖򓬫󾄴򽴛𠪿򛬆󠬯򠻣𭔫򅌝򮃁򟬓𥯎󄿂񂊲񀏺􆀾􏿼򼊃񐕀􏁝𤔗󔂞򌽍󿉏񏰀􁸔򿘮󍇰󃤝򩼠󒈍󹺭񟜺𜲢򘄔𢄃򛰋􎁽󲋫𛇩𛢫𰅎󼯓􂄼󮇋󠷴򌭀󈛐󍱞󓹎򢒵𨕏󱨐𺵎򣨈􈔢𳴔󜿠񎎟󑫐𮳓󽰮򿃄󿽟󌜕𐻓󅯤򭒁򌡮𯽊񑰛􅑱󄄞󥯾򭔔󶹴󿗝򥹿𱿖𰉌󞋦񁄠񑳎𺁆󳗗񞰼򕲶𫏰􁫺🹪󟔈񃉜􌤪𵯁򯏩󑃁򯇳󐭚򅜖񜃲񝫌󟼯򮴕񺷨𢧤󂃏񓂧񕲋󻾦󤪢𾯷񚈚񕑀񇭕򝟂𘁱𲭐􎰱񜉗𻊟𢨋𴵀񽁙􉋑𻄬𐏠􏣳􊷠󮗜𸻰𫻷􅴤𞒤𵾯񏖹𸉎󅯩𔧐𡘌󠍾󢿞𖋼񋴪󠌀򟤒󡽰򏧺𷉒󊘄𭬂􍣍󛌌𻇒󽃲󬠟󊱛񿠇񍸴񽊱󻻞򶟥𡃟𭨋􉃘𫰈𺼲󍱐񽑟𴏞󊷣񚡯򖀞𑛊𼌓񡃜𲐫򝯽𶿠򼃎󓉂񃢙󶳛􀟈𳂣𮂔󅰏򯛽𾼋󳗛󧈽󈇴񉇱򱴗󕎍𭳝󆁭񰔪𢻀񱋿󥪲􁒇󷁱򟓱󶇤𣰸􅄔򂇔𣔑󠓽󅉝񯯘𼟱񲏱󠿝󃀿󬊲󾘍𐆟򭸆𱁂򍤩󨾂󋿢𗔟򏰷𓶁񌤠𓯊󲰑𭵏󠤦𓓣򏜂🹂𝅑𑒃𠼡􋃾󓇜𐅁󀠉􌆡񗼬𥷎񎴹񆚀󃀠񪈢􀻿𬿭񁁿󥇑򙨤𫹃󰀊󭲟󑖸񒀬𫅉񎍁񢇤𯸃𔫗𦂿󣕬𽌡򻼗𝾑򐓗𦹔񜀓󿷬򀇼󝖭񁸿󫺢𻜘𼀂󑟲𬀌󟬤󯲮򤼓񅀡񃐃𬸢񰚙􃂮󍻠󭃢񣃱􉶠󀛉𢂰􏭄󷼝𑘙􇂑񞋷򙻱󟃠𳃰򝄮񀂮𭿄󔻠򤨀󵉟𾜫𻊊𩰴𠼠𲜔𐅅򨅈󦽃󇠝񑈮𑀏󺺱𠋈􂋖򲵊𿹘󁻦󃗢򠜩􋼻𻬖𹋢򾌒𜷮󛈅􋵀򀀙󨇂񮌷􊵀󏇴󖾾󠓨𛹐󮓎񹵂񌯛􆵾󱣬󳁑󠄤𜰛󯵎􂱍󩽮𻍃򁕿􊲿󰀋󼽰🆽󁇁򆈠􄱜򐂰𶾰𿟷񯉐񏐢򵀍򰬊󍽑񰸑򄴀񱈽񦫑𾘋󻼟񌄲𛼔񽿗􊷞񣘅􇁠𭳐􆁎񅜕𩲡򽄕𥱂򠧟󣋃󀶭򳾝󞯞𖏔򠕒𕎁񐔟񤱒񟨎󱲎񍻲􌳯񜨆􉉍񀄈󩾍􉾫𞇾󜌈𓾃񨷇򄰻𒻞𵬐🿵𷷳𜐜􌶍񡫁𥶬񁳴𶫿񂬡󹋯򴂐𑶼򾨐􉐃󬤙󠁱󎷪􏓞򆌈󯻜􎇶𾉭󯠒󲸒𪱊񐄿򯟰󿿯󲘬􎑺񏤘󡳑󏻶𮽢򎺵󯂭񿹅󵇢񡌀󆂎𔖰󛕐󽟊𿽴򼏍􌲒𭶏񷃠򿟿𩽂򬇇󨀑򐄄𙇮򦌸𥨿󍜏񏿏񄟛𪳐󏗟𝟼󲗙𻓼񮈎󻷐򀳖􇻯񸻺𕆾򲓪𐆰򅔬񹮱񮄬󍠓񐡒󾅀𰓿򪷒񋟏󨎍󄜤􅚁򿤉񜌲󴓤𖻄𰔂񇊒󲸍󵮛񃹃󕐏񟸣𙮁𜘑񟇌񏷻󧁐񹛨󦾭񐉅𙸓򆠛󴃷􀔯𶝬󘄖󽵾񭬜󈐒񏃘𡋰񯠛𡽱񿓴𡵲󰾿𫼯񯀎𢖵񿬵􋍏񱔄񣑡񳄕𩻠񰈗񸹟񑷈󇾠􍸌󾶝􀨞𔓿񐙀󦊒񤸁𡸁񼨙𼉮􏤛󨼂󲕋󔃿󣦴򎌪򀐚񔽪󯑧񙲣񦄪𲊿󛐼􋼳󐬙𠙔𢨪𕕯򞆢󿍞񲸇󭊠󓈟󶻂񡠾𓊂𗿙𧾞🋇񡮡󀁔󀠐󂌖񀉬񣨰񂽬󡿌􉽌񘄔𰏄񞗦𢓴񵄆󼃡񜿼󬗿󶔁𖁯𝷠𝶟񮷒󬆁𬙀񒍽񽈛𒮳𿻵󍘮𰓓𶇯󅒺󟆻󀧭𤼤󳣣󦸾􂀣󨚬񐜙𐀏򢈚🃑񑌓𪪵񝰟𻅏򴣭𛋬𠰡𚌢󏃪􂁳𿯉𑍓񠿄􏼐󳝖󞁳󝨠𘯁򔼳񽽲𭅗􀾡񒫻𪊞򑱧􅀓󽙿􍐳󃬇񃈃󄅘󹐟񒔬󿰒򛯕􃎼񎛙񃓾񝄡󉽃񥳭򣴠𲘛󦯠򢸑󎃰񿗔𯌠𾚢󎶁𯌾𩸾󮯲𙑞򰴉񋇾򯭍󕃾񠔨𲆦󑮆􄵁񡫬𕸡񐀋󷍿񠯛𢬞󌵐񫉑󱷿󫔅𽷡􂒢󜻪􍃲񳇝񎾮񟨎𻋢󞄡􆉣𡌂󩁢𱓯񊂱񼓬𔾬𓴐𗤓򓯢󷎵󁮷񃸄򀫤􍵓𣢿𝘀󊡅􄑕񞣻񊛲𝨤𤑡􌸌𨊐󑠎󿙶򼨘񹅌𮋔󳘀򑗔𧝆򴑹󵱎򔄟󳾯񠧱𓰰򐧪󔖏񘚆𷛞􊿓𒱀󍳗𕲗򀬆𻀘񻊁񢀽򓯶󽠑󞏯󨅍􀐹󺃪𹛀𛭌𤫶𣲒񖴌󩴾񛿤񀻎𝳙󐈿񦚾󧷭󟄬𳼑𱃭𬺛򻣏󸇀򏋢􄂽򜤓𬱑񳤺𛓡񿻞󺻡򣗮򺫑𲭵񀛾񔇋󬼤򔜯󀱎򋇟񒆯󭋏󸷌𫏷󻉰󞹹󶍡񒨗􈾱񤣨🟲񓠵󹆏򏧝𤑟􍎿􋍐𴈪𯈟􀜓󍶏񃑿񑔿󟪹􎟾󧼁񆺠󽬐𬁝𵗩􂟲𹩢􍑿𱔛􋃡󌥡󱁓񀛑𔾬󯜾𚁡𯴢𻒒𱔒󷀅򅷹󽑠񔄎􌊣񟤚𛢯𜰝􋈜𞽃󫂡򠠊񒁳󂃜𨋾󽈥𺀃񽘂𖿴𿳷󎶶𮤪𴺟󺣯󝿠򯬱𺽜񪘰󾅁𣃚󹂀񼟱󓇂𰰆򾁯񿷲𑉏󒗼𡄴񫼧󶘑񾿒񐎬𭯭𐊀򳫎󦐎񠏆󹽼󬐐񖿰񼕩𜴟𣓯񈧬򏤯󽇀򟐥󭓀񲮯􁸭𞜕󼄯򮴭􆺀􂳛𤆳񁌖􄮑􍤪󺩢𛈽𒌿𑏮𪵟𰻆􎷑񭐇𦭌񯼯󭊰󞠕𣀮󚜩􈲪񟟟􍆱򰋬𥻤󔘪񵨒󡌶󛟾卿񜖢𡌥󊂢𿇺󜊐󼤧𼕿򌌻𩎴򎯶󵴤𠯁𾫎𠧎􉻁𼼳󮙈󝟣񂪝󣊁𒺱򁼏󝇙󇿲􂕌򀇑𰁹򽠎󎻀󑠹𕀞񐧯󮁏󍓅𤱁򳣏󩾚􄷩󗸡񫷿󣯿񭴨񎊐𐃕𒔟򡔂󻂇􍐍𭈬򵿠𮽕𳜧𹍟򁘮𸺪󵪬𢴤򞘰󼷠󋸃󺥿򐂿󪋴񰐢𤹣󞤶󫂏󢢾𵏏𭧋𲶻򲬎𷆁񣌑󷦳󳳿󢽛󣋏񝅓𢴵󶾷񰸚񈊭񼷤񿉮󃫊󺳜󃎼󡀼𢊺􆸐𿤖𮨎񯈽􎏾񉈹󲷽󿰭𤻓󬌋𢻋󙔈𒻒񡲬􅊏􎆙󺠐򰀼񐧐򐞢򬶜󏉗􅾻𞛵󬟼󡽐󣁏𾋪􀅏󟧨􆸒򲄗񪁇򂗾𒭰𼀎𜰻򌎳󒃿򡨭󙏿񀃿𶽤󯁛񓂏񀴍󨉴󐟚𰍐􎕫󢷌񢐙􏷀񡂎󐘬􍌚󸶑񥫮𜇿􁼉𰊵𸯣񑽰򺯬𚢍񰅙񐍎󭇛񀂰񱩐𺉭񌤌񃍱򾈑𷱂񀤘󽲬񒯼񌼠򴛹𠸇񽃆󇂕򑊨𺆑󝸞񧕒󨄈󸹰򡸖񎒢񏒼𕂬𐗮󨇜󠸛𕉟󃅿񊵀􎰅􏂕𜻽􍶬򟷷󽩳򮔯􁃂􎘔󇀎󲧚𰁍󽉊򑄵񛀄񠋱󃟋𿀂򀅂򏈲𓣖󕜎򛼾󥵞𖴛􌆰󩃯􆇝􎰽𛷫󐪼𥊂𠀥􀅄񜒌𜒞􌡩𑈎򵯸􆈱󏙂𔉻􎻖𥁃󳳪񀉮񍾓􅁞𽸌𮃰򵯘􁃠񭰮񖎍𢈫󬆰󻿳𯀋𢓒𙺿񷼬􇊙󋻗𡍆𿧬󪳽򿈗󽹿󱢼𿴵􎨣򲊳򿳉񄍭󿦙🼽򐷱񙿐񾧑𦤝𓐮􁻃𳮯𨽣򳤵𸻁񮳩􅃞󄨬𲻶񠷚󑮯򑏔󳨾󬷆񁿾󰰫􌊍򡾳𤊍𢟟􈄫𯜇􌅯񍣞󫀞󲴳񝅾򩗦􇶞񐘉𝅽󠓭𮆌񲘖𖿛􏷶􆮰󿘍󢐎򅄝񛪯󿼙󰈞𿇰𔲃򃳇􊾢􍾳򀑼􀋥񑽀򬼐񄫞󮧵񩰳򑄤󰾝򤌑󰉯񯜡󲀐𜏞𘔭􂘮񇍀񍠋󈾢󣇦񂏏򱧨󳊰񕣪󸅾󯐍󮄢󎼝񉓐񐧞񉄲񂅰𙯟񟰆𶼀񑯘𝈶򬡩𯏬󂸇𭌾𰗆󴉣񏄓􄰞湮󎇌𛴜񞽏񩧔󗏑񰧐􄎮񌯲󾺄򞳴󊹊񃂐󼄳𻓮🖏񾴯𝳡񛠧𱋂񛮺󯾢񐏞򵎀󛧰𪊰򾴫󪄀󾷍𫀅󈄱󦂱󲣊񃉎𺷐𨂎󍴔󯵻󲫵𱘝𯀇󁲋󱫳󬀆𛤥󡠞󱔺𙪴𓹃𥼰򟠄򬃴𠛍𱹑󀃭𱄃񝻼󱣒򂃬𽮲񿎁󏭳񬤌󐈒􎟻𝠓􎟇𙆽󁞺󤈑󱪉󭄗􁘟󍸏򎟌񐀫񛠊𫊂򀔣󰓳񍙖󷧻𞣺𧶀񏻸𴀳񉓏𡤀𱴓𖅂󯈟񀨟𫜳󾀟󑳲𦨲𽿒󢢲񌥨𰁐󐃫𩈁𯳚񂃿񰃜𚆲𮿒𾀾񢌟𐭰񮠿𘐱򲌎𙬱񆡀󙎜񽀅𛴲𓈚𠁠𳫵󨀲𼻼󬻌刔󣂞򢈌򭈓󂽂󺚽򁭕󳁦񼔦󥐵򯨸𞌌񞀆󪍐򁍅􆆢󅓩󐿀𾷹𚊠󄻢򴅂𫏾𶍟򽳖𮓏󀸗񢆱񭻻󠻁󞈗󭿯񲔧󡀡􆋯󌷑򣃴𧸟񿓹򶤀񀸇𴀡򑇪𚃟󭬓󌵿񍄌򖉞򑥅𮂡􏇫񚵰򮻋򼂿񟻠𭠑􏘈𔴄򢻒𤪚򢏡񛍇򞳼𞟿􌀁𙮧􍔹񍋧􂃿򿱵񻼉𱏮򟬦𶎠󾶾񈆾򢯩򏽓𰻙󚎋򴧔󲒬񃦚􂎃񏸕󻅱򰨕󳋾񯡏񁮛𢏐𬍍򝇯𚽫󞕘󷠕򿫁򠵡񌚷𧷐򭪟񑎾򃾡򑸬򛕿󮾸󞏢󂅚񜃝񔻲񐨀");
static const Tensor<48, 8> d3(U"񢦊𛰮񋨋󗁂򑏌𓻏񌻽󶦼򏈧򛲹򩦓󗦌򭏌󆋤񊢙򔴻󋸏󓨧󣍓򱹟񍎹󅧝񊛔򀌻񁞴𳫋񆄐򾥷𪈭󞘉󙀾񱐉󹽿򯇴󵼓񝇬𝶯󍧹𪲧􀳢򑉀񚓞񂽝񠅬􄶀񐓱𕿀񀬳𖼿񳇵󯾒󀯷󿿀􏴆𐿏񀰋􅻑񃛦󶄯𾃛𭼾񟴒􏿐󿣶󠽀򰋰𐾾𿐈􃬬𹏨󢹏󏤚􁷐󍿽􊾅󰃻𕂮󔋽񔴗񿍈􏿗􃫫󷟲򜓾𡹏𞳮򷥳򟳐󣟿򾼽𽂵򞧌𗌎񏈆񊁮󱌋𗂐򂌁𪸯񟓫𛔏񎔎􆰞󀥿𯗐􇾹󸿀򯛭􂻂򠫎󙳯򎈄𑿁𓨎􍁮񯓶􆎮񞋽􀿟𮤆󺻀񿫩󸂳􏧘􎖐򟠑𾹮񿵉𒁑񲟱󭃞󼣱🋐󁣼񉀮򿔰􆃟𓿺󾾴🟳𣎐🷸􏹽򀌏󒶰򏨄𜀓񞌇𨖏񾰘񄻿󏠹󯾟𠔙𕃕🬆🴠񀫹𨬹󏹟󫹮򯧶􃽮󯸁𞻏󁓵􀟴𑈾𾌁򣺺󣻺󬮟􇳞𾯳𚹮򾐏󐹞𠰆𙿠񠀀");
inline void infer(const std::array<float, N> &x, float *z) {
alignas(32) float l0[112];
d0.run<false>(x.data(), l0);
alignas(32) float l1[80];
d1.run<true>(l0, l1);
alignas(32) float l2[48];
d2.run<true>(l1, l2);
d3.run<true>(l2, z);
}
struct History {
int tick = -1, started = -1, which = 0, part = 0, when = -1, readAt = -1, before = 0, period = 0;
bool training = false, enemy = false, claimed = false;
unsigned long long rng = 1;
double minGap = 20000., benefit[Arms]{}, count[Arms]{}, nextBenefit[Arms]{}, nextCount[Arms]{};
int earlyArm = 0;
int locked = -1;
std::array<float, N> input{};
double pastLength = 0.;
int games = 0;
void observe(const Frame &s) {
if (s.t <= tick) {
std::fill_n(count, Arms, 0.);
std::fill_n(benefit, Arms, 0.);
std::fill_n(nextCount, Arms, 0.);
std::fill_n(nextBenefit, Arms, 0.);
started = -1;
games = 0;
enemy = false;
pastLength = 0.;
readAt = -1;
}
bool restart =
s.b.x == 6000 && !s.b.vx && !s.b.vy && s.p[1].p.x == 2000. && !s.p[1].v.x && !s.p[0].v.x;
if (restart) {
if (enemy && started >= 0 && s.t > started) {
double won = s.scoreDiff > before, age = s.t - started,
near = clip(1. - (minGap - 500.) / 1400., 0., 1.);
double value = won + .18 * claimed + .13 * near + .085 * clip((age - 14.) / 90., 0., 1.);
auto update = [&](double *v, double *c, int a) {
v[a] = .94 * v[a] + value;
c[a] = .94 * c[a] + 1.;
};
if (when >= 0)
update(benefit, count, earlyArm);
if (part)
update(nextBenefit, nextCount, which);
pastLength = .82 * pastLength + .18 * age;
games++;
}
enemy = s.p[0].p.x == 4500.;
started = s.t;
before = s.scoreDiff;
which = earlyArm = 0;
part = 0;
when = -1;
minGap = 20000.;
claimed = false;
}
if (enemy) {
for (int j = 0; j < 2; j++)
if (!s.p[j].cd) {
double gap = norm(s.p[j].p - s.b.pos());
minGap = std::min(minGap, gap);
claimed |= gap <= 500.;
}
}
tick = s.t;
}
};
static History cache;
inline void observe(const Frame &s) {
events::observe(s);
jointppo::rec.observe(s);
cache.observe(s);
}
inline int choose(const Frame &s, const bastion::Situation &state, int phase) {
auto &c = cache;
c.input = events::encode(s, state);
c.readAt = s.t;
c.input[185] = std::min(1., c.games / 12.);
c.input[186] = std::min(1., c.pastLength / 100.);
c.input[187] = phase;
c.input[184] = phase ? c.earlyArm / 13.f : -1.f;
float v[8];
infer(c.input, v);
double rank[2]{};
for (int g = 0; g < 2; g++) {
float *z = v + 4 * g;
auto sig = [](float x) { return 1. / (1. + std::exp(-clip(x, -16., 16.))); };
double prior = sig(z[0]) + .17 * sig(z[1]) + .09 * z[2] + .10 * z[3];
double corrected = 0., n = 0.;
for (int j = 0; j < Arms; j++) {
bool post = j == 1 || j == 2 || j == 6 || j == 7;
if (post != bool(g))
continue;
double w = j <= 1 ? 1. : .4;
n += w * (phase ? c.nextCount[j] : c.count[j]);
corrected += w * (phase ? c.nextBenefit[j] : c.benefit[j]);
}
double blend = .36 * prior + .64 * (prior * 3.2 + corrected) / (3.2 + n);
rank[g] = blend + .021 / std::sqrt(3.2 + n) + (g == 0 ? .006 : 0.);
}
return rank[1] > rank[0] ? 1 : 0;
}
inline Team defend(const Frame &s) {
auto &c = cache;
bastion::Situation state(s);
if (s.t == proto::st.last + 1 && s.age > 0)
proto::st.dAge++;
else {
proto::st.dAge = 0;
proto::st.pin = 0;
proto::st.ram = false;
}
proto::st.last = s.t;
if (state.ray.end != -1) {
auto wi = proto::pinChk(s);
if (wi.ok)
proto::st.pin++;
else {
proto::st.pin = 0;
proto::st.ram = false;
}
if (wi.ok && proto::st.pin >= 12)
return proto::wedge(s, wi);
if (proto::st.dAge >= 120 && s.b.x >= 3200.)
return proto::lockFan(s, state);
} else
proto::st.pin = 0;
if (c.when < 0) {
c.which = c.earlyArm = choose(s, state, 0);
c.when = s.t;
} else if (!c.part && s.t - c.when >= 2) {
c.part = 1;
c.which = choose(s, state, 1);
}
if (c.which == 0)
return jointppo::defend(s, state);
std::copy_n(jointppo::extra[1], 42, field::param);
return posts::defend(s, state);
}
}
struct Pass {
Kick k{};
int who = -1, t = 0;
V q{};
double full = 0, lag = 0;
};
enum class Intent { Pass, Shot, Coast, InFlight };
struct Route {
 double clearance=-1e6;
Intent intent = Intent::InFlight;
int kicker = -1;
Pass ball{};
bool contact = false;
V required{};
Ball next{};
unsigned walls = 0;
int banks = 0;
double own = 0., gap = 0., slack = 0.;
bool kicks() const { return ball.k.x || ball.k.y; }
};
struct Motion {
Team team;
int goal = 0;
Ball next{};
};
using RouteRow = std::array<float, 66>;
using MotionRow = std::array<float, 81>;
inline RouteRow routeRow(const Frame &s, const Route &r) {
RouteRow x{};
int i = 0;
auto put = [&](double v) { x[i++] = float(v); };
put((s.b.x - 6000.) / 6000.);
put((s.b.y - 4000.) / 4000.);
put(s.b.vx / 800.);
put(s.b.vy / 800.);
for (auto &p : s.p) {
put((p.p.x - s.b.x) / 4000.);
put((p.p.y - s.b.y) / 4000.);
put(p.v.x / 400.);
put(p.v.y / 400.);
put(p.cd / 5.);
}
for (int j = 0; j < 2; ++j) {
put(s.acc[j].x / 40.);
put(s.acc[j].y / 40.);
put(s.press[j]);
}
put(s.exchanges / 10.);
put(s.adaptive);
for (int t = 0; t < 4; ++t)
put(int(r.intent) == t);
for (int j = 0; j < 2; ++j)
put(r.kicker == j);
for (int j = 0; j < 2; ++j)
put(r.ball.who == j);
put(r.ball.k.x / 800.);
put(r.ball.k.y / 800.);
put(r.required.x / 40.);
put(r.required.y / 40.);
put(r.contact);
put(r.ball.t / 30.);
put((r.ball.q.x - s.b.x) / 4000.);
put((r.ball.q.y - s.b.y) / 4000.);
put(r.ball.full / 1000.);
put(r.ball.lag / 1000.);
put(r.own / 1000.);
put(r.gap / 1000.);
put((r.next.x - s.b.x) / 800.);
put((r.next.y - s.b.y) / 800.);
put(r.next.vx / 800.);
put(r.next.vy / 800.);
for (int j = 0; j < 8; ++j)
put((r.walls >> j) & 1u);
put(r.banks);
put(r.slack / 500.);
return x;
}
inline MotionRow motionRow(const Frame &s, const RouteRow &x, const Catch &f, const Motion &a) {
MotionRow y{};
std::copy(x.begin(), x.end(), y.begin());
int i = int(x.size());
auto put = [&](double v) { y[i++] = float(v); };
for (const auto &m : a.team.a) {
put(m.ax / 40.);
put(m.ay / 40.);
}
put(a.goal ? 0. : (a.next.x - s.b.x) / 800.);
put(a.goal ? 0. : (a.next.y - s.b.y) / 800.);
put(a.next.vx / 800.);
put(a.next.vy / 800.);
put(clip(f.error / 500., -4., 4.));
put(f.t / double(H));
put((f.q.x - s.b.x) / 4000.);
put((f.q.y - s.b.y) / 4000.);
put(f.who == 0);
put(f.who == 1);
put(a.goal);
return y;
}
inline V shadow(const Frame &s, int i, const Catch &f) {
const auto &p = s.p[i];
const auto &m = s.p[1 - i];
double u[] = {(p.p.x - 7000) / 3000,
(p.p.y - 4000) / 1500,
p.v.x / 300,
p.v.y / 250,
(m.p.x - p.p.x) / 3000,
(m.p.y - 4000) / 1500,
m.v.x / 300,
m.v.y / 250,
(f.q.x - p.p.x) / 3000,
(f.q.y - 4000) / 1500,
f.t * .1,
double(s.exchanges == 1),
0,
0,
0,
0,
0,
0,
0,
0};
int l = sq(s.p[2].p - p.p) < sq(s.p[3].p - p.p) ? 2 : 3, k = 12;
for (int j : {l, 5 - l}) {
auto d = s.p[j];
u[k++] = (d.p.x - p.p.x) / 2500;
u[k++] = (d.p.y - p.p.y) / 1800;
u[k++] = d.v.x / 300;
u[k++] = d.v.y / 250;
}
for (auto &x : u)
x = clip(x, -3., 3.);
const char16_t *w =
u"澴炃溲溦沤歈漤漌榡滭焃灙穄殄狏煝溥烬烠犋统瀹湓濁班爁湸焙牯溞磶樫秴濠熵涐楓瀳溓熨畖災狨犵獛炊犌敕灧滶櫰熟欽胳昦疞濭焒烖欬燳沮熟廮畔犴滑珟熫焮歄燺泮盥泆皙潜熥瀲满潿猝甀羲牪潍犁檸烥煗溍涺棧敱樻攠玾渕潖烕玁渺片投灴煠狁玆浯澵爁漉揸葮枸籢灶濭潽灞瀛榌樜揈灻潝溿沲瓱澀疀瞍栿淂珣滂瓢熳璻璞紝猀樦紁琜甮清潥特狸湤殿瀂滨瀤秋滬梌爡渗烸沁瀏沭殠橤焸梣炽瀲昸猉甅渼犍暵淽相浀爱澐澡歌淑浍溤眳櫜櫌櫘湱澅检稌澿瓏氜漌溩烗濪眇滠篕漧椈煌沜焇檊瀌熂洪牮浱焇爂溪痩泣浟漀漿缫櫶玹疧獌溗璐湑焯电暩烟毬焦照沐橩瀟灛眆梦瀋潬疢疸煃氯狉狿砢甔粋笷瀖湁烧枖熥水猐烣碖澙甃煤畬渨氿瓥慉栭栜涔烗洗焸滟狳濎眩汉潆湸璟湋棐研樶渚榯祄梇爸犗獅殶榒汆癉焋糘癃洲狄溎溣滛涉淝瓠殂瞸炟涉海渰歂皍漛瀋爴糐濯獄琺磌灚氱洶涌挩猁杭獊熡漑瀑烕炁濜爽玀洠瑍煻瘭玽漣汱抿祇涸猎猰瀶濿犀杞焂泊瑍湊溷濺澶点溧犾痣紫摀絽攺焻渔烼焿派濱瀽熘珎皱熼灨珏泖泆疷櫾抉璸樝玏滮橒滕瘧殘泟煔沖牪檝潵暢烅畐淦怀梞歭汯濄涏潛濿灅猫犅罭猱焀法漵漬溥灪燬攒榪渍擞猣潰涟獙燀箄熧缶瀗涽漨炥溶殲狞术漡汸淐欯洒澕瓨泈澾椈碖楎瀻滾甴瘽灂燺狴坿眫杈炜獩桗漤瞻欓熆湚槹毐漣灋炴汄测煩犝玄磯窼粌瞆濔煿炲瑄治猃烝犿焍玩痼笩父澤槚熙沠濟皩琙狤潪渺樰牃殥漮爄潙殪爠狌炙漚湿禂沍皂毶渳珗炱犃漾橴爬炭翰潓狔獠璞枸瑑疶挷涌笞犏桫樗泺焇檑症滦桜熧橰氀氳猷檝熜爷泣维略珫痟焗洄溒浲樦暓瘷淦狆皌牺界潦潸瀂獌犨烡癜燛煋滘溊椺熷癣濛矠竛櫂氜椙狣止煐沐梱漇澍濓滁添浏洦淒琾擔煴殗猢痺癑爝濵沈濍瑹瘖巇癸炷汲爏水瀴桺牼皩淔浪淇涏焗濣瘘熆照痒焒疶泄瀜渒燋滕甕烿瘒燂潁犑溽煝洝椧溂潪滫涅煊滆温漜涤炙泅灘涸炤溪溥濳浙瀗瀁熹潬泜煶涺熕炇涫漄涁泂浍洖瀺瓖球檍滁皑欌澨烟濄渠檻涅瀣湖歎歐滹怠溈熍碔淵獸澓獳狔磑澔浵沓猊焀擰瀋瑯瓼淖焄溚瓬棩潟牑洊瓛欹澉滋熥烑灸椐狮澙矝渗烋皨欮浔潍淊獥狌洪淫潀灵椖潧狞焪烏洙欏猩玬矗橎溡玝燏津桳欗簞棕永溘渰涮澠灻漇牀漚捤熻牚灔澳猺檹毬櫳浚炨犺漸燧洓濯淣瀶狍椣潳烻瑩爤沜焠楯琄溩焚璽烹犮炅櫁焖浄珹禚瑑眠濠獎牾獜熴淑眽沊犓淟珰滑櫔汥炞璅瀒材澈獐潀盲昛皁渭漾掹炣浆煪甭瀂灹獄源毈曨潘椳溢晚瑦瑐漦滊爭爂款潢獗碛熷杂晆燯矠毟沇瀆憉燗磿歕矗熷瑔炐殩泬瀿獵梢瀇烙琭浆殓瀰汚煔獁涥濞滏玃森歐皂濚楳炕眾硍狱焚犖瑳殂潁滯癘琼篌毸扼桹煱痈欪璍滎殝溦秚焸漞棢歂樶棢珀瀜灑珎畗珠氫洑滦氞池疘烺瓿烷涹旅涵磃猢澊皦滳獂獞洧座流渕熔炙殾濆燵弝硵炔滯瘔瑋獉珥焝氘潐沅溯潞煣氻攰牨澲灡漍淫瀚昡琌瑁础汈牘毂炾狯湐浱歛沊煸檒當犾溈淿琙灂璣瑂瀸瓭涓瑖渝桴泤溕煪絿煝珉漥歷淗溍炴瀁澩洰浌濮熢溘濥渾湦涛源浊灂潳漯潍爨溄灊潌瀸瀫点濣洷焢濋灨漀滓栋瞜熞橃澴炻焲痔熯濡瑟洜滁燋焅淹泘珶懱琦烮桜玃溯濋毉滷澏湵樯浥孑瞃濆爼猇熂曘淮浙濳珡猸搤煯瑬狈犉獇犾枑沦檮甅牮獥灒濁淡溱癗滬珔澇汙澠珺嶎焤癞様盂爿狺濙澨瑐氶瀲漛漕煀犢晷淭湏澻煾煅欝爰歵改浡栥楿甖柠炙猽漲澴灷歙牪槰沮盇灿睠煰濂母瓿畄琬烚痃焬灁漥挿洟濗掽洭熏獇抨砲潡昦琐泐泡硲珵甆淠槇瀀氂焞演潓焤焤灁燹煃杂焀滏癝浖櫊狫梾瓅癊瀛歎牉渨癶焿桙琛渴爬甯涧溻櫂氘梷椪灁瞼爲炁瓯朽瘃洤硵瀲枔碄漀燸洎穙皋眃漩棳瀅母攂洶烩痮痘瀘浸獄珄由猯澷爑炪棩玙瓺泅歀櫍涆琰椕熢揅櫀炚玝滬焑煝溮瀸灵炒溡烖猫猯熑班湯烤洇猷焙灕煞滞獐栴殻牍沠泮烷礵眮洲瀐椄爭犲攫瘆烿溂泤浼猟滃沗澙燛礨禠晅猾甤栺枤爀皒煳柌棐牗犔棘犜瀳殂燀犅琎湊氂猊牄洍瀎濸炭睲癑牀濁楡炑槠沶漵漳狁礧爵煵淣煏滁檠瞟猶犌牱滁歿泪瓥榴烬煬淝游椭汞浆璖猄攂洬曚灪甭澵爣猊獑溓潙煖炶燺烪疯爹渄猎瘒烨澡湊烹湗獮滹焣湧犫焲漴湀滼瀷珫浵澃玩矞甯朼纎疱扽筜毺猕湧砃瘡湐痥戹挘樲牋糡玈瓼熗挂氿懚瀢湸玷歁皩殝稑瘘瀒牛珋暤糍擣止梔毢硣痃檢煱烽";
double a[32], b[24], y[2];
auto nn = [&](double *x, double *z, int n, int m) {
for (int j = 0; j < m; j++) {
double t = int(w[n * m + j]) - 28672;
for (int h = 0; h < n; h++)
t += (int(w[j * n + h]) - 28672) * x[h];
z[j] = (m == 2 ? t : std::max(0., t)) / 4096;
}
w += n * m + m;
};
nn(u, a, 20, 32);
nn(a, b, 32, 24);
nn(b, y, 24, 2);
return limited({y[0] * 47., y[1] * 47.}, 40.);
}
struct SeedPolicy {
double route(const Frame &, const Route &r, const RouteRow &, int) const {
constexpr double speed = 400., turnover = 2. * 12000. / speed;
double margin = .5 * (r.ball.full + r.ball.lag);
double risk = 1. / (1. + std::exp(clip(margin / 150., -30., 30.)));
if (r.intent == Intent::Coast)
risk = 1. / (1. + std::exp(clip(std::min(margin, r.slack) / 150., -30., 30.)));
if (r.intent == Intent::Shot)
risk = 1. - std::exp(std::min(0., r.ball.full) / 150.);
double remaining = r.intent == Intent::Shot ? 0. : norm(V{12000., 4000.} - r.ball.q);
return -(r.ball.t + remaining / speed + turnover * risk);
}
double motion(const Frame &, const Route &, const Catch &, const Motion &, const MotionRow &,
int slot) const {
return slot == 0 ? 1. : 0.;
}
};
inline double runnerGap(const Frame &s, const Path &path, int i, V q, int k) {
V a = limited((q - path.center[i][k]) * (1. / tab.act[k]), 40);
V towards[2] = {unit(q - path.center[2][k]), unit(q - path.center[3][k])};
double g = 2000;
for (int t = 2; t <= std::min(k, 9); t += 2) {
V runner = path.center[i][t] + a * tab.act[t];
for (int j = 2; j < 4; ++j) {
V rival = path.center[j][t] + towards[j - 2] * tab.radius[t];
g = std::min(g, norm(runner - rival) - 600.);
}
}
return g;
}
template <class Emit> inline void passRoutes(const Frame &s, const Path &path, int u, Emit &emit) {
const int horizon = std::min(30, s.left - 1);
if (horizon < 1)
return;
const V kickerCoast = path.center[u][1];
auto trace = [&](Kick k, bool contact, V required) {
if (!(k.x || k.y))
return;
Ball b{s.b.x, s.b.y, k.x, k.y};
const V raw = s.b.pos() + V{double(k.x), double(k.y)};
V start = kickerCoast + required;
const V velocity = s.p[u].v + required;
V drift{double(int(velocity.x) * 9 / 10), double(int(velocity.y) * 9 / 10)};
Route r;
r.intent = Intent::Pass;
r.kicker = u;
r.contact = contact;
r.required = required;
r.ball.k = k;
r.own = norm(raw - path.center[1 - u][1]) - 450.;
V shift{};
if (contact) {
const int dx = int(raw.x - start.x), dy = int(raw.y - start.y);
const int dd = dx * dx + dy * dy;
if (!dd || dd >= 450 * 450 || (k.x - velocity.x) * dx + (k.y - velocity.y) * dy < 0.)
return;
int d = int(exactRoot(dd));
shift = {double((451 - d) * dx / d), double((451 - d) * dy / d)};
r.own = std::min(r.own, norm(raw + shift - path.center[1 - u][1]) - 450.);
} else {
r.own = std::min(r.own, norm(raw - start) - 450.);
if (r.own < -40.)
return;
}
double full = 4500, lag = 4500;
int seen = 0;
for (int t = 1; t <= horizon; ++t) {
V pre = b.pos() + V{double(b.vx), double(b.vy)};
if (t == 1 && contact) {
b.x += int(shift.x);
b.y += int(shift.y);
}
unsigned hit = 0;
if (ballStep(b, &hit))
break;
if (t == 1)
r.next = b;
if (hit) {
r.walls |= hit;
++r.banks;
seen = 0;
}
if (hit || (contact && t == 1))
enemyGaps(s, path, pre, t, true, full, lag, true);
enemyGaps(s, path, b.pos(), t, false, full, lag, true);
for (int w = 0; w < 2; ++w) {
if ((seen & (1 << w)) || t < (w == u ? 6 : s.p[w].cd))
continue;
const bool locked = (contact && w == u);
const V center = locked ? start + drift * tab.drift[t - 1] : path.center[w][t];
const double reach = 500. + tab.radius[locked ? t - 1 : t];
if (sq(b.pos() - center) > reach * reach)
continue;
seen |= 1 << w;
r.ball.who = w;
r.ball.t = t;
r.ball.q = b.pos();
r.ball.full = full;
r.ball.lag = lag;
r.slack = reach - norm(b.pos() - center);
r.gap = runnerGap(s, path, w, r.ball.q, t);
emit(r);
}
}
};
std::array<Kick, 32 * 5 + 2 * 6 * 3> tried{};
int n = 0;
auto ordinary = [&](Kick k) {
for (int i = 0; i < n; ++i)
if (k.x == tried[i].x && k.y == tried[i].y)
return;
tried[n++] = k;
trace(k, false, {});
};
static const auto grid=[](){
    std::array<Kick,160> out{};
    int n=0;
    for(int d=0;d<128;d+=4)
        for(double speed:{175.,280.,420.,620.,800.})
            out[n++]=impulse(tab.dir[d],speed);
    return out;
}();
for(Kick k:grid){tried[n++]=k;trace(k,false,{});}
for (int w = 0; w < 2; ++w)
for (int t : {3, 6, 9, 12, 16, 21})
if (t <= horizon)
for (int wall = 0; wall < 3; ++wall)
ordinary(targeted(s.b, path.center[w][t], t, wall));
const V lock[] = {{0, 0}, {40, 0}, {-40, 0}, {0, 40}, {0, -40}};
for (V a : lock) {
long long x, y, vx, vy;
if (!tc::safe(s, path, u, int(a.x), int(a.y), x, y, vx, vy))
continue;
V offset = kickerCoast + a - s.b.pos();
double angle = std::atan2(offset.y, offset.x);
for (int i = -8; i <= 8; ++i) {
double theta = angle + .12 * i;
const V v{std::cos(theta), std::sin(theta)};
for (double speed : {420., 620., 800.})
trace(impulse(v, speed), true, a);
}
}
}
// Reach of the defending side only. Positions and velocities are intervals in
// integer judge units. Every pair uses the same pre-collision snapshot.
namespace danger {
struct I {
    double lo,hi;
    I operator+(I b)const{return {lo+b.lo,hi+b.hi};}
    I operator-(I b)const{return {lo-b.hi,hi-b.lo};}
    I operator-()const{return {-hi,-lo};}
    double absmax()const{return std::max(-lo,hi);}
    double gap(double q=0)const{return std::max({lo-q,q-hi,0.});}
    I decay()const{return {std::trunc(9*lo/10),std::trunc(9*hi/10)};}
    void expand(double d){lo-=d;hi+=d;}
};
struct State {
    I x,y,u,v; bool free,peer,wall;
    void load(const Player&p){
        x={p.p.x,p.p.x};y={p.p.y,p.p.y};u={p.v.x,p.v.x};v={p.v.y,p.v.y};
        free=true;peer=wall=false;
    }
    void advance(){
        u.expand(40);v.expand(40);
        x=x+u;y=y+v;
    }
    void axis(I&z,I&w,int hi){
        if(z.lo<300){
            w.lo=z.hi<300?std::max(0.,w.lo):w.lo;
            w.hi=std::max(0.,w.hi);z.lo=300;z.hi=std::max(z.hi,300.);free=false;wall=true;
        }
        if(z.hi>hi){
            w.hi=z.lo>hi?std::min(0.,w.hi):w.hi;
            w.lo=std::min(0.,w.lo);z.hi=hi;z.lo=std::min(z.lo,double(hi));free=false;wall=true;
        }
    }
    void bevel(int a,int b,int limit){
        const double p=limit-(a>0?x.lo:-x.hi)-(b>0?y.lo:-y.hi);
        if(p<=0)return;
        free=false;wall=true;
        double dist=std::ceil(p*.5);
        double rate=std::max(0.,std::floor((-(a>0?u.lo:-u.hi)-(b>0?v.lo:-v.hi))*.5));
        if(a>0){x.hi+=dist;u.hi+=rate;}else{x.lo-=dist;u.lo-=rate;}
        if(b>0){y.hi+=dist;v.hi+=rate;}else{y.lo-=dist;v.lo-=rate;}
    }
    void finish(){
        axis(x,u,11700);axis(y,v,7700);
        constexpr int limit=1424;
        bevel(1,1,limit);bevel(-1,1,limit-12000);
        bevel(1,-1,limit-8000);bevel(-1,-1,limit-20000);
        u=u.decay();v=v.decay();
    }
};
inline void pair(const State&a,const State&b,State&m,State&n,bool peer){
    I x=b.x-a.x,y=b.y-a.y;
    double dx=x.gap(),dy=y.gap(),d2=dx*dx+dy*dy;
    if(d2>=360000)return;
    I u=b.u-a.u,v=b.v-a.v;
    const double d=std::floor(std::sqrt(d2));
    const double pen=std::floor((601-d)*.5);
    // Impulse component is bounded by (1+e)/2 times the relative speed.
    double vel=std::ceil(.75*std::sqrt(u.absmax()*u.absmax()+v.absmax()*v.absmax()));
    auto separate=[&](I delta,I&pa,I&pb,I&va,I&vb){
        if(delta.hi>0||d==0){pa.lo-=pen;pb.hi+=pen;va.lo-=vel;vb.hi+=vel;}
        if(delta.lo<0||d==0){pa.hi+=pen;pb.lo-=pen;va.hi+=vel;vb.lo-=vel;}
    };
    separate(x,m.x,n.x,m.u,n.u);separate(y,m.y,n.y,m.v,n.v);
    m.free=n.free=false;
    if(peer)m.peer=n.peer=true;
}
struct Window{
    I x,y; double radius,freeMargin,wallMargin; V coast;
    bool free,peer,wall;
};
struct Map{
    static constexpr int cap=12;
    Window w[cap+1][2];
    const Frame &s;const Path& path;
    State p[4]; int built=0;
    explicit Map(const Frame&f,const Path&b):s(f),path(b){for(int j=0;j<4;j++)p[j].load(f.p[j]);}
    void step(){
        int h=++built;
        for(auto &q:p)q.advance();
        State prior[4];std::copy_n(p,4,prior);
        for(int j=0;j<3;j++)for(int i=j+1;i<4;i++)pair(prior[j],prior[i],p[j],p[i],j==2);
        for(auto &q:p)q.finish();
        for(int j=2;j<4;j++){
            auto& q=p[j];auto& a=w[h][j-2];
            a.x=q.x;a.y=q.y;a.free=q.free;a.peer=q.peer;a.wall=q.wall;
            a.radius=41.*tab.act[h]+1.272793*(tab.act[h]-tab.drift[h]);
            a.coast=path.center[j][h];
            a.freeMargin=a.radius-tab.radius[h];
            a.wallMargin=std::max(0.,std::max({300.-a.coast.x,a.coast.x-11700.,300.-a.coast.y,a.coast.y-7700.}));
        }
    }
};
}
namespace danger {
static double conf[6]={12,0.22,14,29,1.0,0.0};
struct Review {
    double hard=1e6, likely=1e6;
    void visit(Map&map,int k,V q,bool kickable){
        if(k>Map::cap){hard=std::min(hard,0.);return;}
        while(map.built<k)map.step();
        for(int j=2;j<4;j++){
            const auto&a=map.w[k][j-2];
            double r=kickable&&map.s.p[j].cd<=k?500.:450.;
            double x=a.x.gap(q.x),y=a.y.gap(q.y);
            double cut=std::sqrt(x*x+y*y)-r;
            double direct=norm(q-a.coast)-r-a.radius;
            if(a.free)cut=std::max(cut,direct);
            hard=std::min(hard,cut);
            double peer=0;
            if(a.peer){
                int h=k;while(h>1&&map.w[h-1][j-2].peer)--h;
                double speed=norm(map.s.p[2].v-map.s.p[3].v);
                peer=conf[1]*(std::min(300.,tab.radius[h])+.75*(speed+82.*tab.drift[h])*tab.drift[k-h]);
            }
            double soft=std::max(cut,direct-a.wallMargin-peer);
            if(!a.free&&cut<=0.)soft=std::min(soft,std::max(cut,direct-a.wallMargin-conf[2]));
            likely=std::min(likely,soft);
        }
    }
    void apply(Map&map,Route&r){
        double old=r.ball.full;
        r.clearance=std::min(old,hard);
        // Classification and soft price are separate: a broad reachable set can
        // invalidate a guarantee without forcing a low-value pass.
        double revised=std::min(old,likely);
        if(hard<=0 && old<conf[3])revised=std::min(revised,std::max(hard,-conf[0]));
        r.ball.full=std::min(old,std::max(old-240.,revised));
    }
};
}

namespace danger {
inline double price(Map*mp,Kick v,Ball next,bool contact,int t,double old){
    if(conf[4]==0.||old< -350.)return 0.;
    Ball b=mp->s.b;b.vx=v.x;b.vy=v.y;
    Review u;
    for(int h=1;h<=t;h++){
        V pre=b.pos()+V{double(b.vx),double(b.vy)};
        if(h==1&&contact)b=next;else ballStep(b);
        if(h<t)u.visit(*mp,h,b.pos(),true);
        if(h==t||sq(b.pos()-pre)>.1)u.visit(*mp,h,pre,false);
    }
    double risk=std::max(-250.,std::min(220.,u.likely));
    return conf[4]*std::max(0.,std::min(220.,old)-risk);
}
}
namespace exits {
static double cfg[5]={1,12,2000,1.5,24};
inline double edge(double y){
    return std::max(0.,std::abs(y-4000.)-cfg[2])/(3700.-cfg[2]);
}
}
struct Shortlist {
    Route r[16],reserve[8];
    double score[8],rank[8]{};
    int n=0,mask=0;
    static bool same(const Route&a,const Route&b){
        return a.kicker==b.kicker&&a.ball.k.x==b.ball.k.x&&a.ball.k.y==b.ball.k.y&&
            a.ball.who==b.ball.who&&a.ball.t==b.ball.t&&sq(a.required-b.required)==0;
    }
    void offer(const Route&u,double value){
        if(exits::cfg[0]>0.&&u.intent==Intent::Pass&&u.ball.full>=45.){
            int i=4*int(u.kicker!=u.ball.who)+2*int(u.contact)+int(u.ball.t>=12);
            // Reserve distinct route types without displacing the first eight candidates.
            // Prefer a non-overlapping receiver path before ranking by the policy.
            double priority=value+.003*clip(u.ball.full-120.,-75.,240.)
                +.008*clip(u.gap,-400.,0.);
            if(mask&(1<<i)){
                bool clear=u.gap>=0.,held=reserve[i].gap>=0.;
                if(clear!=held){
                    if(clear){rank[i]=priority;reserve[i]=u;}
                }else if(priority>rank[i]){rank[i]=priority;reserve[i]=u;}
            }else{rank[i]=priority;reserve[i]=u;mask|=1<<i;}
        }
        if(n==8&&value<=score[7])return;
        for(int i=0;i<n;++i)if(same(r[i],u))return;
        int k=std::min(7,n);
        while(k>0&&value>score[k-1]){score[k]=score[k-1];r[k]=r[k-1];--k;}
        score[k]=value;r[k]=u;n=std::min(n+1,8);
    }
    void expand(){
        int original=n;
        for(int k=0;k<8;k++)if(mask&(1<<k)){
            bool found=false;
            for(int j=0;j<original;j++)if(same(r[j],reserve[k])){found=true;break;}
            if(!found)r[n++]=reserve[k];
        }
    }
};
template <class Policy> inline Route chooseRoute(const Frame &s, const Path &path, Policy &policy) {
Shortlist top;
danger::Map reach(s,path);
path.preview=&reach;
int count=0;
auto offer=[&](const Route&r){
    top.offer(r,policy.route(s,r,routeRow(s,r),count++));
};
auto shot = [&](int u, Kick k, bool contact, V lock, Ball b, int t, double full, double lag,
unsigned firstWall = 0) {
if (!t)
return;
Route r;
r.intent = Intent::Shot;
r.kicker = u;
r.contact = contact;
r.walls = firstWall;
r.banks = int(firstWall != 0);
r.required = lock;
r.ball.k = k;
r.ball.who = u;
r.ball.t = t;
r.ball.full = full;
r.ball.lag = lag;
if (!contact) {
b = s.b;
if (k.x || k.y) {
b.vx = k.x;
b.vy = k.y;
}
}
danger::Review safety;
for (int h = 1; h <= t; ++h) {
unsigned hit = 0;
V pre=(h==1&&contact)?s.b.pos()+V{double(k.x),double(k.y)}:b.pos()+V{double(b.vx),double(b.vy)};
if (h > 1 || !contact)
ballStep(b, &hit);
if(h!=t)safety.visit(reach,h,b.pos(),true);
if(h==t||sq(b.pos()-pre)>.1)safety.visit(reach,h,pre,false);
if (h == 1)
r.next = b;
if (hit) {
r.walls |= hit;
++r.banks;
}
}
r.ball.q = b.pos();
safety.apply(reach,r);
offer(r);
};
const Shot direct = shots(s, path);
bool coast = false;
for (int u = 0; u < 2; ++u) {
if (!available(s.p[u], s.b))
continue;
if (!coast) {
coast = true;
Route r;
r.intent = Intent::Coast;
r.kicker = u;
r.ball.who = u;
r.ball.t = 1;
r.next = s.b;
ballStep(r.next, &r.walls);
r.banks = int(r.walls != 0);
r.ball.q = r.next.pos();
r.slack = 500. + tab.radius[1] - norm(r.ball.q - path.center[u][1]);
r.ball.full = enemyGap(s, path, r.ball.q, 1, false, 0);
r.ball.lag = enemyGap(s, path, r.ball.q, 1, false, 2);
offer(r);
Shot natural;
if (s.b.vx || s.b.vy)
rateShot(s, path, {s.b.vx, s.b.vy}, natural);
shot(u, {}, false, {}, {}, natural.t, natural.guaranteed, natural.reactive);
}
passRoutes(s, path, u, offer);
shot(u, direct.k, false, {}, {}, direct.t, direct.guaranteed, direct.reactive);
const auto push = tc::search(s, path, u);
shot(u, push.k, true, {double(push.ax), double(push.ay)}, push.nb, push.t, push.guaranteed, push.re,
push.firstWall);
}
path.preview=nullptr;
return policy.pick(s,top);
}
// The feature prefix is identical for every proposal of one decision.
// Cache its affine contribution before adding the action-specific suffix.
template<int N,int H1,int H2,int Prefix>
struct ValueHead {
    static constexpr int count=N*H1+H1+H1*H2+H2+H2*4+4;
    alignas(32) float w[count]{};
    ValueHead(const char32_t* s) {
        unsigned long long buf=0;int bits=0;
        for(auto &f:w) {
            while(bits<32){buf=(buf<<20)|weightWord(*s++);bits+=20;}
            bits-=32;
            std::uint32_t v=std::uint32_t(buf>>bits);
            std::memcpy(&f,&v,4);
        }
    }
    double eval(float *x,float *cached,int slot)const {
        const float *b0=w+N*H1,*w1=b0+H1,*b1=w1+H1*H2,*w2=b1+H2,*b2=w2+H2*4;
        alignas(32) float a[H1],b[H2],z[4];
        for(int i=slot==0?0:Prefix;i<N;++i)x[i]=std::clamp(x[i],-4.f,4.f);
        if(slot==0){
            std::copy_n(b0,H1,cached);
            gemvAdd<Prefix,H1,false>(x,w,cached);
        }
        std::copy_n(cached,H1,a);
        gemvAdd<N-Prefix,H1,false>(x+Prefix,w+Prefix*H1,a);
        std::copy_n(b1,H2,b);
        for(auto& f:a)f=std::max(0.f,f);
        gemvAdd<H1,H2,false>(a,w1,b);
        std::copy_n(b2,4,z);
        for(auto& f:b)f=std::max(0.f,f);
        gemvAdd<H2,4,false>(b,w2,z);
        auto prob=[](float v){return 1./(1.+std::exp(-std::clamp(double(v),-24.,24.)));};
        return -3.*prob(z[0])-.30*prob(z[1])-.32*prob(z[2])-z[3];
    }
};
static ValueHead<96,64,32,40> routeNet(U"񍷔򒐾򳌤􋴜󍾳󰩒𿏐񏄃񌧲󀌾𻓰󣹽󞆻󯇑𑯗򡘡񎂌򐜽򪤫𣶚󠡣󹍑󻏛􂽔󍤩򵬽񳅍򓷱򟝣󲞆󚯏󆔉񎕈󪈽񴟒󃲨񨃃󙍍򤏨𷉄󍧍򿺾𪮬𓸤𺕣󮶟𮯞򸋜񍻍򅊾񿄩򓴔􂒳󲮯򽏌𯕿񍙜󩴼󣼽𳶸񏤋󣃓򙏛򔾹񌞱񟸼񉲻󻶵򂰳󹆗񼏓򜑆󎌈󷦽񇩪𳶗󡜻󘥆򁏑򪍡񍣍򴐽󐠒󛶄𥲣󻯙󍯥򿻠󍲕򜨼򢚋򋹈󨽋򭃻󃯤󹗙񍅚񶊽󸨴򻲮򟹛󠑘񾯙򱈛󍎬𩄽򬪄𫸏𹙫󪍘򕯘򵳢󍘞񴌽򔻀𳴠𵲓󩼨񏏑񩲁񍝯򑤽򌩡𫱗􇵋󢙌󽯕񏌪󋄷􅺼󥎋򛴪󞗛󺕻񲯚񼭸󍣑󮮾񮖧𫷖󋑫򬧐񃯠񏇝񍍇񳌾𱠗򓹌񢡓󜰬􊏚𔒞񍣀𢂼򩪯򳴼񇉫󎢋񲏞񼷺񍔲򓢼򲝈󛵟𬎃󨳲򄏝𝗐񍫫񉶽𳁼񋫇񙞻󒬓𿮓󷌂󍋞𣘾򐭢󳷒񩄳󨺍󳯣󈬛񍭡􇚽󋌨𓲝􋚳󢌞𨏞󭆀󌀩󅨽򍑥󃸭󋙣󟁨񀯝𦼲񍅯򆠽𹡓򫸨󸑓󹌝𳏝󞡹󎜂񰈾򙳉򋺪󘘃󝧫󗎼󍅼񌿧򽸾𸔋񣹙򩂋󯶁󀯣𩾣󍥾򀨾񧦍􋲓󛵫󨧒󲏡𙘑񍲕􁠾򂐐򣷊𙦣󴹛𱯡􄯸󌩿񯆾󀳪򣵊񳛓󴞂󪏗𙢍񍀅򭞽󽣉񃷁񀴛󻕽𼯠𗃒󎹎􄎾򯊌򓵪󸐻󬿥􌏐񺶭񌀎񬦽󫯨񛹌󮷋󡣀񴯩𐑻񎦡񯰼󂕪󋶸򝣋󭃬𦯚𽩄񎛻󉚼𷧑򃶎𝚛󭚩񭏣򛊾󎘍󸤽􊌏񣳇񛜛󲻅󀏗􈥯󋯇񞆽񃌍񋽀򐭓󴤪􎏙򯞦񍕢󍸹񝘷񣸑󄬫󩟶򀎲󥽦񎙿񟨽󊙴􃴯򸡃󨺕񏯀󵞿󍅴󨴽𭐷򃴎𭀳󗆢􊏤􀡉񌴘󊜽􂴃񃱽󞳛󓀝󁯏𴝵󌟬񏸾𘶴𻶝󚬛󒄫򘏧󩖪󌵪򑠾𗐤󫶂򲝛󋷲򞯘󬶂󎦎󂎽񺢫򫳌񽛃󪐍򗯖򯙝񍍸󵆽򹇮񣴛񊞋󝹁􂏟󛥙񍄌򸾽𝬅񓸘𪭋󥱋񜯆򨞺󍄹󱜼󗜠󋬭񖷻򼍺򔯜𣒮󎄁򾤼󠳶𳷊񬰋󪫲򍏃𧚩󌾰󊜽򝺫񳶸󵕣򰗘񅯥򭸝󍶰󾾽𗾻𫵞򄊳󳌹񽯌􈣦񎅍񋦽󗹥񛬵򗿋󬀊𺯠𜨺󌨆񳮽򰘗𫸷𰔛󲊫񯏝򭢓󍼠􂞽𒺸򳸑󄘃󣼢񓏔򅒣񌍎򯊽򧺘򻸦𹘳󌂮󏯮򦱒󍷒󒖾񟞜񓥓񖮫󣥐󠯓󛐻󌳷𞺾񕯓򫷎𷮋󶟂򸯒󓇆󎓡𺤽򜥐񫵲󮤓󰙣򔏡󯚁󍠋􊚾򌝙󫷀􇮻󡔒􅯒𚑤󎀪򇂽󲻊𫲅󈕛󴼱𬯚󂄈󍛬񃲼󈏾򻶛𺫫󲜉𜯜󄞦񌷠󔮽񴛷񻸟𘅫󭽄񽯀򩬫󍾅𹺾𦛛񻹭󡟋󴫰󒯣񘃥񍊏񅚾𛖵𳱽򱩻󨖂󂯡񭡏󍒪򔲽򮼣󫵫񬯣󱥊򧏖𙈐󍭞𞜼򵇩󻰀񥾃󉭊򉯏򶝇󌭇򮠽񬁎󫹅񷑛󢨶􎏁򗵻󌩢񁴽𜆺􋯏𼞳󄪁񏏧𯻏󍞈𳨼󴒮􃴮񌢳󤙃򏯏𿃞񍭭񊪼񿪢󓴾򒱛󢾖񖏓򜱯񌐥񋖽򞒑𻲒񡜳󤀑񑏚𤑍񍔡񎎽񱜝󓵆󝝣󢂭񲯛񠤵񍺰񴜼􌯤󫵏񢟛󝌴񃏈񸰒񌽂񞶽򘖩򻶮𮬓󝙁򱯁󉆤񍓧𠂺󳊉򋳼񆑫󡨈󋯘񺛉󍦲񋊽򌏞𳷦񂨛󪔍񛯐񨅺񍃀󿢼񴢷󋴹񊉳󬤰򪏞򝓓󎉽򝤼𷍤􃹖񃛃󶍹񆎺󣓈󌶄񙾾𕑇𻴈񣉫󢈇󇯡򇝈󋡫󁨾𫓊񋶶󗷓󫀊򭯘򛷧󍾬򻬾񴑗򫳌󠠻󪲣򮏡򌖳񍂪񣞽򩇆񻸻𕯓󦺒򿯛󕄅񍤄𫶼𤠠𣶓𕫋󏸻𨯨󊢴񍌣򨊽򨶲󛳚󆩻󭺙𓯑𨴄񎂲򪤽򾊨񻵼󢖳󂦉򋏌򬲰󌟴𯨽򾯹󳸓񅌓󨈄񩯞򣣍󎇖񨸾򛏹𳶝񳇳󬨀򉯑񪢙󍪃񊦾񟮓󃴖򕫫󨿶🯄𴬆񌷭񭦽񃾡󃷽􆯳󚉌𚯍򰞇񋮎񧊽𑽆𳶔򲠛󷇿𔯣򒅋󌤞􌢼󡻍򓵥򀭃󞺒󃏘򀙐󊌡񅐼򻱂􋶣󎻫󩣂񫯓򫅡񍰇򻜽𛺾񋱡󱷃󩀥򆏖󋟮񍧡򠠽񾳻􃷯􀹋󧙢򢏒􂐕񎏓󹜼򞸰򻳎󸙃󝚐󈮲񝽌񍵞񾨾𰣙󣶺򥷋󑐡󽎸󇌄󍖦񏀽𑵾񛵊𖃓󬞦𭏚𛲈󎃫󘔼󖳘򣸐񌑃󥝽񭯚񦃂񌼼𪈼󞎮򳸟򕭫󯸃󘯎󋐠񌗥𸊽򛲍󋲇񵠋󬻺񛏟󊷸󋐑󝈽􎞘󫺟񎘣󷀥򥯔󕣭񎟬򾾽󵈬𓲆𨅻󢽀󻯣򀥢񌱇񠸾𬩚򳲿𐒳󶧁򱯨񑀝󍠔󔲾𡇙𣴕񡰣󫬒𬏓𖅑󎊦𷴽􎖃𛺵􇑳󺤨𠯚񩩩񍗉󺶾𛽜򃴬􃺃󴊞񒏦񪫺󎀧󊜾𓠫򫶓򷿫󲱧񠯱򾝴󎉎񋜾𛁅򃶱򜣋󧧁𻏦򜎪񍥒񶲼󲂌𛴳򠩻󫾟𚯙񫥅󎇒󨪼𼲂񋷝󊘋󡌩򣯢򤢻󍴆󸚾𔌩򓸆𽡛󰤙󰯠򆡁󍨯񀨼񨾟𻶓񲘣󾈍򉏖򿝯񎗿󁠽򓿊򓸺񄘣󦁃𓏮񵱒񎑡􀚾񋮶򃹝򣱃󙱹􀯖򸘶񎌀󔶾򘂆񃷗󘞫󰠸򄯎􈧌󎌞𦲾𖦘򣬰𿫫󭻼𦯠𸁙󋒑𭖽򝋃򻷙򞥫󰹖򴏞񦅼󎆤󬞼򜹬󳸁󀻃󤿦񑏓𸟠񌟚𠖽򽎳𫸚񂷻󏮚򽯭񼔺󍬈򈦾򓬪򣮖𬇛󤳞󎯘񋴀󍀢񱮾𧷮񻷙󲽻󶸸󿯒򥤟󎜹𦜽򜖌󫷪񎢓󰵖񖏠󡥊󍈅􊲾򍓃񛶏񊦻󟤙𲯖񓌊󎀺񩶽􎂔񋴐𬊫󴫋󄯘􍆌񍂎󞮼󮡑𻶨𼌋󭭵񚯡󦺥񌐰򐢽񊸛󋸔򯾫󫞎񳯎񷯱󎁨򰖾𚖙񫹊𿉻󳣶򃯢򱺕񌲸𸎽􌑀򣮏򫓫󡪕񄯟󢹃󍎣񢚽򬍲􋵮񪦓󴬶󐏘񂍫󍨞󆚻񻱨򻰈𱵳󌵻񁯈𪳯󌴯𨌽񭿫򋹋󼐫󣜶󪏆򥣛󌝜𥜽𲩩򣪁񅙳󋹺𩏦𲐅󍤯󹨼􁋝񣴣񣉓󤣭󃮱󅒠񍶚򯎼򇉣񓴩򒱋󤇄𫯋򢟾񌡑󕪽󂥵𫲘񄠣󤙴󬏙񹮯񍘴򻆽񟫡􃵑򾺳󢆝񦯜󚘻񍳈󇨼􋣰𛵢󯺋󜀎򍏑򁙑񌹠񨞽򚒥򛸃񕳃󒏔񭯁􆠰񍗟𹘸󭴧𛳴񣭻󠢝򊯘񭏬󍧥񭒻󷾆𣷢񪊻󪟥񫯐񐜗񍅑󵊻󩣑󛵝򒤃󬷍𱏐򈼠󎆣󾎼򚇱󓷠򸌣󶇴􉯐󹱰񍉀򥖽򾰯𻴜󠋛󣓴򜯙򹽨񌫧򶌾𛬻񛷐􈿳󔲖􇯓󴘭󍰴𖤾񈡕򛵀򺏋󡏘񵏜󛛛񍬍񠮼򭇇􋹣򈁳󕈘񼯚򾳗񍯵󛶽򘗀𳲙򛤋󯘫򇯨񙡷񌾅񭒽񩷮󻷊񐆻󣧬񂯓𛜼񍩿򎸽󐙘񫷁񜁣󚢧񘏖𽥰󍦁𘄽󿙀󓸨񾋛󯰒򶯢򗗳󎇭󪐾򦩇􃸹󵾃󧭸򬯔󻬾󍵄򖖾񆕦󫰾󤩋󫋀󣏉🁀񌗬򼲽󑸰񣷚𒢛󎤓𮯑񯁵󍇝𭀽򤘿򓸍􄟻󷹯󖯣򈈵󍄽𢞼񄔂󣶈󢚣󤧴󂏌򭜪񋡠񯤼򏛅񛸉󱨫󩌰򵯓򾸐񍩩񓸽🰷򋳙󉾓󦆖񥏖񒊧񍘔􁤽󃲾򣶪𦶋󪽤񳏓󧘲񎏞񵔼󁏱󫲢񂂳󢍨򍯆𻚖񍲮򁐾𧷺򣰝񭻃󚡱򀏌𮜟󍥛񹘽𦾨􋵇𦉓󜐑𹎾􄮫󎂾򕼻𜯘񃸟󃧳󫸫𓯚򋦏񌮴󨈼򚻜􃸞𓥫󭐠󋯒􋤚󌄏򹀽󇒦𛱢򯓛󭌟򽏞򒟠󋙈󀰾𯾦󛺝󨥣󷕟𱯃𣢸񎠦𣺽󷁑񃳰򔫋󥌢򆯣𰽬񍭴􆌾𫨟𣶞󦛃󶓥񹯧񴄟񌠉𜊾𹳘򋴍򨊳󦞧󝎿񔪽󎋂󰔾𯖘񛺷𸄓󻀜򕯕򬈪񍓈󤦾񕸹󳶗򴇃󳹀򮏧񘨤󍴻🬾񦥈򛴋󍟛󬼉񬯰򀧼󍯳󯴽󚛟𓸥򉝫󩠡𠏤𨕱񍉄𺀼򶪶񋴽򙚛󪀞􉯕򎛺󎈝󴰽򺗍򛷠󥤻󱀅󕯤񥜣󍸴򯪽􎳉򣷰򒐋󱡉𜯟𔆵󍷅񭸽𨍦񻷘𭢣󽜠𲯓򯥖񎊝򌬽𻨴𓷜򯎻󠊕󽏭􆶫񎙱󆾾𸐨𳸵𖪛󨖂𤯟𮖋񎊽񋾾񰄑񃸋򚴫󲡎򕯝򪸤󎉉𫤽𖎭񣸞󥊛󡠖󠏘򐴬񍚐󐔽񠦫񃳞򟑣󫋞𳯔󄱡󌠤񞊽󱍗𓹬񀖓󟼈񞏣𖼐󋩽񽈾𶀣񫲭񨉳󰺠񧏓𾫉󌑹🠾򦦁󣷢񏇃󬱣𠏭🀵񎂶񤌽󙨜񣹻򱂛󱥉򪯗🫖󍒈󏠾𓩙򻶾񩨫󬻺󨏥򗕄񍷥򋸾𔄝񳳗򸗋󵜅񵯔򰊱񌩏󊤾𔮓򣶠򘃣󝧰񓏈󵬐󍹼󳢾񞫚򋴚󡡳󲩑񗏢񲗈󎣶򭖽𓥿󃲑󬰋󘈄𡏛𺍛󍧔󂲾𧜁󫵑󒲓󩬏󆏌󃓞񎙰񆆾񩣈󣹓񾫣󰆧𙯛𥳱񍤄򮴼𿫒񃴫񔑃󚭆򸏘󄽠󋾘𢊽򘌢󋬷𷚣󎮱󰏌񅰜󍄀𩴼󈟗󛷷𫹣󛪵񈮬􊛺󌃶󶐽𚯨􋳹󫍋󰝞񉏢𣜡񌛽򻢽𜺅󃶸򄉻󠤨󩎳󎦝񍧹󡒽𔻛򓶪𘌫󡥤񝯕򩉬󌁰󞬽򎽛𫲃񯫃󟗬􍏆󵷳񋇊񃨼򸧻󻩵񐑫󖧢󚯖򑓑󍝅򛈼򏽿񻴇󑂋󂬂𦏋󬁀񋲭򨘽񂾬򋴲򦽓󠟁𹏘񣈹󍦮󎨼񫩚󛬫􉌣󝊉􆏎󡋿󌷥𙸽񤧔򳵑𢝣󪔑󶏋𣅋󌜒񚾽񅻹񃵕𿶻󩚶񊏚󊮮񎔜𽀽󸰋󻸺󕙛󹍟𯏛򎺫󎄖򽼽򑙛򓲙󆺻󵐨󰯓򌻊󎤨󉘽񷂞򳸪󅈃󠈴񼯤񉇰󍧺󚞽󫘻񣺈򏰛󷯽򜏜󿧕󎙏􅌾𖽥󃻒񤄃󴓾򝏚񅜠󎍆𹊽򻣘򃳊􌆣󴍕󞏨󣸢񎈴񈀽󊢇񳹦򆆛󬳩򵯛󮧌񎉾񣮽󍥉򃷔񜼫󢩎򍏖󹞽񍵘񵈻򣞺񃹴񺀳󧨄򙯢𪢏񎵤󮬾𦉰󋹴򕳃󹻄򎏞󷺵󎓮󕘾𶾍𓺺񅸛󲡠󤯣𫩉󌺾󥞽񞥳򫺨􀱃󼜏񩯐򦏡񍩂򖮽𥦠򋷥𯰛󒁱򜯁񁉽񎃤񇲽򶕙󫵖󅃫󝻮򟏕󭸟󌀘󼀼򾖵𳳆􄳓󧥉񧯞󋓡񎅟񩸽򨄠𳶍𩧣󜴸𰯑𭰙󌗍𖬽򩼱𛺫񰋻󤭞󹯘򯴒񍨪򻌾𻶕񻸛򑟋󬚒𜯗񃌆󍠦𘈽󝕬𣴮𚏃󗢊󀮸󭖨񋣴􏸽򣇙򛭁񄙣󬘫򍏓򫮈񍅺􏰽򙠟򫵓󑹋󚭷󞯉󮚰󌹘􈤽𖰪􃵤􁎳󝀿򚏘񁛿񍻮򏠽򗎤񻵶񉔻󸱞񼏡𜙗񌿋񌐽󡙨񫹦񔋃󸡎񮏙𰽬񍞱񴴾󀎅񛬁󛬫򼥭󚯙󆩵󋧱񠊾񦟪󃺍󮆣󹎳󔏦󏟧񎛭󆴾򺰔󋸜򳥃󻻕󀏖񾜭󎶛򅴾񼤤𣺱񔿻󺅹򆯘񆝽񍜽󮢼󩎶𓺗񸿫󹣱򝏪𷢄󎪐󮸾񁬆󛷳󷈛󼪊񊯡󐪢󎱭𒾿񖯋񫸿񿧋󱔒𖯧󒸹񎙶𕢾𒭆򋻪򫭳󭦨򍯲񽕀󍾶􀜾󬀁񛸵󙂫󲗚򧯨񽞶󎸶񖾾񸏴𳸇󧡫󽊥򨯮󈟶󎶦󥊾🖗񻼝򎐋󽋤𳏡򜝯󎤒򐪽񌨋񃷷񷷣󶬊󸯥򩴱񎩔𥠾񆬶򣺚􄼣󺹝򑏛󤪇󍺷񈂾񁊮􃺑󰃳󟅗𱏛𷩳񎵣𴬽򰍮𣹈󈦫󪺖򃏘򞢞󋪟󗞻󣓙򳶍񢓓󮼅񮯖󳹅󌄙񟲽󜳮􃹠𼃃󢳼򋏣򲱴󋀛򥤽􈿹򋵿򿰃󱨁𩏔󿌇󉗰򯐾򯕜󃷽𳝓󧄕񸏭𿂺񎗩𘠼󳴘􃹤󚍫󰣂񂯕𫚙񍪓𻤽񼝽󃮁񥯻󩕻󖏢񧅾񍰢򗄾𓑦󓳚􃋛󴍇󚯗򷈦񍌿񄌾🀥𳶈򷈃󞍰𰏍𪶿񍎲񻆾񋅷𫳹񡛣󱙤􏏠􄑰󎢅񝢽򭸑񫱿񉞋󐾩񐏠񮸂󍊹󧦾𚥇𓵜򭓣󧈬𬏔󚯑񎣰􋢾񈯯򃹈𔍓󪰇𓯑𖱌񍧉򬰼򣼩󳳲𱥛󥇈𸏘񆣑񌾑񋮽򴀘򃭢񦡛󈕡񕯍𿩋󍘩󇈽𰨸𻵹𼎃󣔪󵮺𹶮񌷚񯄼󺀖򫰁򏫫󰪘򿏡󨇫󍄉񧊽򒉎񣶯𪉋󡚰񰏐򜠈񍒻􂢻򤙅󃶈󚫋󦂒򃏙񥡽󌪈񠔽񕣔򣰌󺶣󢿯񥯕𲃺񍠝󽨼𝤌󓴅񢋫󖜰󶯛񬷩󍐅󐐼𵖡󳮤񔄣󈺈񳏚񐊹񍈡󍴽񰛜񻶼񴘫󜂔򻏖򲇠󍃷񄌽󉻓񃧳򌳓󨳽򵏎򯄷󍎉񽤽􇌓𳮟􃍓󩫰𺮨󺅞󌯻񈊽򿰮󃶝𒀛󣳵𦮻󉯩񎍘򨼽􅓏􋷏򶋻󷈹񥯔񻤕󍚃󥔼񀨍𓴖𩫫󲝂󃯅􋽇󎗱񋶻󫂄󳹓񦢳󧈤򫯨򿭒󌊉񐪽󰏩𓺊񲮛󵼰񘏠󤜁󎆼򱰾񲵱񳻐􇛣󲂨󠏛𞹮󎂍򼮽󝏱󳳖򝊫󝪧򖏭𖌪񍂏𬈽򚢨󃺗񥭋󲺦󝯘􆾛񎟟񣊽򱩤򓲳🭛󰟦򋏘󦒥񎋐󞐽񁎅򳹙󍷫󰑎󆯏򴘲񎳥򤬼𫁌񫹿􌭣󼔾򱏥򲂜󎏛𒤾𛏅򃹵󺍛󳼮󮯦񸉘񍜂𸎽񋊌򛻆񲀣󻗜󜮹򽬁񍪋򷊾𳍄򻸐򊼣󝸢񦏡񹜏񎄨򢲽󙃁򫵓򁳋󅺱𺏁􋀖󌷆󥸽𛦀􋩡󅨣󱁦򳯀󩨣񍊐񩦽𷚿𛴋󿙋󢓪𼮪􉹛󍂂򸴼󭵵󫻖񁆳󃬜񀯒𕣽񍡷񇬾񈐑􋵽󨎛󰞹󇯕󋬀󌢌𝔾𯌅򃧎񲏫󨌝󻏘򆡄󋨚򖼼򽎚񻬉򯿛󟒦󭯘򪺇񌏷󊈼򱘸򋴯󜭣󉯩󵏔򷘔񍏗󭜼󡳴񋵨򏋛󉺢񨏗󫮝󋳖񫦼󹗯𳶀򡤫󻒘𚏢򃨜󌗳󷬾🧮񫺉򱕃󲮎򉯈򢅖񎈚󅌾򢫻񻴜􈧃󩔾𩯂򉄳󌟓򝂾񝌌񋶓𘢳󷄺󒏤󥼁񍮠𥄾򩦦򻸒􎖃󽾝𯏙򅎺󎺲򆜾󃰂󃺸􅥛󲠄񖯝񋊔񎕒󉮼񥵿򳺹𝪫􀁶󋏬񹑝󍉭񯼾𝺺򛸿򃫻󾳖󔯨󍆩󎵞𖒿𿂰򋹼󆤛󹵡󻯩󖬝񎭚󟺾򁙱񻼟񡐫󰈛񦯳􊠀󍋕򥬾򸲋񋸿􍪋󲗟񫯤򊒺󎮣𽞾𰇥񳷆񢊻󼼝򡯪򟉠󎶾𹪽󙳊򻼨񙙋󻇅񬏡򚄜󎛝𳸽񋟎򓲇򪥣󶮫󭯤󅽑񎗨򍀾񭧷󣺘𦞓󷎇񈯐󹫓󎆺񒂾򣇏𣸡􃦓󰮆򆏞󠉀񏁙󐂽󪤫񛸳󒀳󶤚񌯇򬦍񍑶򲢽𲲁󋶸𨵫󣻗񶯅󾎆󎆈􊼽𢍿񛺥󍸓򸾭񧏚򧨣񌵗򍪽񞵌򋶱񣕋󳀡򦏟𶺌󍘤򹴻􈀾񣸈𮯓󫃈󘏜򠽉󍦁󂼽󡯍󫴚򻞋󶀌񔎹󞚓󎆼򌴼󣲞󣸧񲮃󪓕󍏌򌀦񍮭򘄽󷦯񣸎򰫓󦻡𑏞򡍢󍺁󀮼򲘪󫴅񺐳󪩶񑏙𽕰󌦜򋎽򂟼𣷆󫒣󹏎򸏝𸟵񎙷󦸾𡈂򋴕󌲃󰍃򧏩򦠸󎀦󒒽򷝺󻶘𾺋󢏎񧯝󈅜񎃽𝸽󜏯񋫇򑴻󩗹󬏔񓘈񎥧𺒼󗯗𻳬񿎳󴱑󱏥󃌀󍂑񠆽񚐘󫮪񕘛󠀅򴏙򘇀󋩾򢤽򩉺􋹤𚗻󦞕񆏋􋄊󍌉󫴼󽦘񛴟񘎃󥗊󏏠򶑞󌌓񤰼𹱙񫶆󆕋󢃋񂏆򏯝󍓲񙬼򡴛𫸵󤳫󴔘򯏔𥇹񋐌񲎼􈵢򳵋򯉳򿆯𜏢𤅆󍝿򇪼񦼁򳸃񺍫󍬬󠯖􉖋󎜯𶦻󇕲󛲙𾆫󘾂󃯖𨆯񌢂򈺻򵉜𳴎񨥫󰟷񩏑񑗆񍃅񉦼􉪫򫫶񡦋󧹼󷏙򿳰󍃯򼚽𓶊𻹝񡯓󩧧󤮻𫪇񍰏򋠾񐊓򋯍􅋻󰑊𮏚񜇦񋨼񳮾񎐼񓹷򡳃󴮜򃏙񊺪񍺅񮪽򔧠􋶞𯟳󱝼󬯠􁿾񍫔񰊽󳝋񫷵󢖋󐇞򈏢񫱹󎃜󢬾𘂷󃸂񩨳󻉬󸏆􇲉񍹨񵖽񨺏񻶌򡯣󱄨򜯙򞢩񍠱򚢽򁲵󣸞𽁛󠿃򟏈􋝴󍴧󿎾𝾾񻹩񔵳󬜠􅏣򮆞󍆶񈀽򈠗𳷍𥈋򲄓񡏢򒷹󍣯񐊽󿑫󫲬󣦋󦜧󘏘󀜘󎊬򓎽𒐮𻴐󎠃󠝺񍯩񏆒񎠙𒾾򨃃򓶋󳘳󼇔򄯎񁃾񋪗𥜽򧻸򓸐򛫫󻄝󡏙􄙹񍤄󂔽󴗞򃸥󣷋󆝽򛯡񒧲񎐊󎾽򑴝񣰲𑱋󑞑𻯙􍘾񋿋󚊽񀴥򛸢򾿳򸍲񼯫􅵧񌈁𢨽򖁜𫴩𮰫󩋂򕯢񵳜󎋾𖸾𼸋񫴯񩔳󣚥򳏟𸤗󋪩񋈾𙗥󻲇󻑣󤦓󬯗󈞿󎒵񎰼񽦳󣵹񈛫󫣰𳏠񲂢񎁾󰆼􄆍񋶍񁓣󭄔򰏤𾤒񍦌󎘾𢛗񛵨򱐻󦰴𬯙񪗆񍯢𯸽󔤻󓰈󦑛󮣶󿏜򩾕񎟠󹄼񺀌򣸵񒓣󩌳𕯑􈤡񎄢𬤾򮴉𻷁𖪻󜡥𵏌񏄳󍜠󿺽𩀇󃸨񴬃󮪇񴯎򒱢񌀊񙔽󀄧򓹮򆅫󥟰􆯍𴔑񎥊򨈾򁧎𛴉󩴛󡖖󴎪򯻼󍃏􏄼󜹴󛴕񳧫󏟹񷯥񘦀󌍆󈌽񚮪󋶎񃧫򙸕񆏂󥮠񌷪𚘾𩺴𳶇񌀓󍷂󎯗󊖱󍈼񽜼񚎯񛶆򫒻󜫧򴯣򃵿󎗟򻠾𣛵𳴌𕎋󪯫󢏗񀌖񌱼񍐽򂯎𫲥𝑃󥊼񚏟󬱟񋿆𮖽񺆓𫹨𐲻󜂵򱯓󝲀󌠌󟲽𦩁𣰒󚉛󏋹򗯡󣻩󍠘𨒼񍃪󣶚􄿛󥥿𬎼􇚥󍯲󂔽󛋡񛯤󄨳󧺍򰯨𛳙񍱕󧚻񨒀񓴜𨠣󱞠񉏑󣣱󍺅񘀽􄄝򃴀򜺋󷕐񨏢󢫥񎎝򚼽󑚎𳸉𞅫󡗚񶯜󹛈񎓛𚚾𜂗򃷭󸚛󰉈󡯛񨨬󍄼󱔽𺎳򋸱򲁳󯒴𠏣񩨉񎫱򭪼󻍿􃷞򖈛󬗽񏯈򽍞񎍱󒊽򩹮򃶃񯒛󨧚􎏤񋏒񌧐󦲸򹱀𛴏󔝋󰞶򕯧􂏲񎒄𻨾񄖷𣵁򜟃󭷬񯏚􅚿񍏴񝨽󝽅𻶌𯄻󭺇󹯄􌋽󍳅񴤾𔟢󋸥򎹣󰄄􅏐𲎠񍓇󌞾򢫰򓺏𔏛󹡣󝏘󋦦񎲥𖼽𕫔󣷬񣶳󨡐򒏢𒵓󎦦񙄽􌫫𳴿񴆳󩍽󊏤󜯳񊾼񤸼򌼞􋶩􊨳󞥁񴯐󐆐񍿛񈤻򭮖󫷆𒋻󱝱򽏂𪉎񎝇􏺽󏧈򣲜򷊣󱄥񆏓𐏔񎈼򮢾񱮳񻴳󉐫󥆉𱏑𩟋󎏐𠬼򕞷󛮴󼱓󘵡񗯞򤷦񎊡򂚾򴺫񃷫𮽃󄔑񐏚𘻴󌞷󜞽󡩻󻸐󜶃󎏬񭏙𳡖󎩦򪌾𐞑󃳓𖨋󢄵󾏘񳸟󌳘󴚾򈄄􃩇󜀣󮤊򆯠𠝙񌃢񅐽򮟗򫶀󥫋󲠑𵏁򾂀񍞻𘲽򐲋򓳎򛓳󹛗񎏁󖸫񌭬򃐾񢖕񳸈񤞫󲺹𾯧𺱡񎎑𭌾𨸯񛶤󿣻󱧕𫯏񋵬󎐬񿖾𷬎񳴋󒀃󵽭򿏨򶑶󋵶񕒾𕑫񃹤򻃛󩘆𻏛󣱱󎔏򣲽􎇚􃴄󤙣󮞺󽏝􊞻󎅠򽢾񂧨񛹨󜸋󟨓򓯬򵛚񍁞񾢾񿚾󻸅򾬃󠖽𡏜򌐲󎛜򞖾𭫄񓵿🢫󯁠󽏚󙟬񎃘󰜽󸝘򳭘𜑋󆓵񡯬󀎋񎿀򑌽񋜨􋹇󠫛󹎺򡏐𿛆󎲭󤰽񂽺񻵪񊕫󯷳􆯎𙊉񎛩򒼽𜫝󻺚󫯃󷜈򣯦񻚥񌍥𞬽񭕅󃺞𗶳󪱯󔏖񻞃󍨠󞸽󊀓𛷕𼾣󰗬񤏢򅦆񌳎񻶾𳸾񋵕򥳛󢴞𬯕󲎂󍭨𼼾𨂓򃵦򝧻󳵯𷏚󩌪񋺍񐺽􋄬򳶵𸜋󩦠𐯎𼭲񋂱󄠾𝟭򻱐𡂳󮀁󿯪𣱖񍀴񋠽񵿭𻶹𗡳󰿠󗯫򧠘񍻪񍀾񫋁󫰡𜆫󨸪𪏀򃟤󋽮􎶾𲜺󋷦𚞋󦀓񕯃񀕺󎽆򐪽򎮁󳸜󠲫󜨪򘏠񸃑񍖐򅖾񓪣󛹉񝓣󩡀􆏘񦆸󎒘𹖽򖎘򫶀󇓫󯸱񠯝񖄉񍽼󽜼󼑣􋶱򤻋󝙕񪯞񗚹󌺓󤆽򎶕񛴵򝲃󤴊󜏢𭧷񍊫򷆽򴨀񻸎𣱃󰤛𘏜񼗮񋺵􎮾򚬕󻸴󢻋󽼇򁏢󒵷󎅥򫜾򷎤񓷯􁸃󠡭𛯰񯚀󌶗򰠾񥨎󓻮򻛋󲎮󽏜񵻕󎠯󦴾󀜫󃹟𝅛󯝇񓯨󢭥񍼾񃐽󰚦񻷶򺗣󳔦𝯐󦴿󎮅񙖾𕾆󋳓󤒛󢭢򥏡󒛭񎤰񝈼󻣝򛼈򾰓󰕞򌯕񺺇󌦷񰜽𨩁𓸟򚴳󹸣񦏟󁈭񎑸󨄽󝟏򫶽󚢳󣤎򑏄󆇫󎔿񵎼𲋏򣺝𞐃󰀀𭯧𐊱񍀥𗠽󳺝􋶩𛏓󶧇񈯪񱪸񍝒񁴾🣐򳹇򪢛󍓄󝯑񄃅񎂔򪨽𦦘𣹓񖦋󒴽󳏐𠊧񎞳𽜾񯿓񣲔񎘃󙃩󏯡򩁢󎢈񅚾򱳭򃸐򙟃󩺦򄮸򡑥󌰰󭀾𢈂򋳃󙾻󸞄𷏩󪘿񌑑󀦽𜷔󳹈𽪃󰠞񫏩򏐙󎂩񣘽􉇎󳳛󐍻󻰷򐯠󄔙񎳖񻌾񆕔񃷮󒯛󱬼󪯨𻈿󌮵򉴻󦓸򃹆󓱓󱌟򱏡󎞓񍅈𒲽󴵃񛴫𢺓󶅮𧯪󸗲󌉃󝊽򛗹󋺼󀂳󸳃􅏨򵚡󌪰󉞾𓵑𳶇񊽫󭶡򧏠󱇙񍛧񸬽󌱧𳵲򌺻󷍳򂏝𤖧񌮭󄄾𻷶󳶕򜡃󵭺󃯕􊅮󍥠񓨼𥀛󋸱󕦓󪗶񻏦􁨌󍷳𠾺񊂀񛷞򚩓󮰝󸎸󵇶񍠬񸔽󳦐򃶗𴵫󖙩󉏅񑊜񋡗󟚽󘱾򋲅󉺓󫖜𠯛񨁤󍤝򑠽󞅧򳶕󛅻󟜼񐏙񌯕󍸕򩰽𵟮𓵤𞂫󣻟񝏐򏣧񌣌񆦽򷶽󳱒󀌋󙋸򏏑񎐬񍲇񒮽򙮼򳷑򪄻󧯢󃯜򛉶񍠥񌰽󖣰𳳆򤺃󢉹󱯓󬶇񋜁򤴽󌺴𻴑񟌛󙸡񉏝񃶦񍡰𑴻􌋓򳶹𺔋󭶛򩯝󮴀󍪪󆢽񝏳򓶧󩁛󨆦񒯓󘅬󊢍򱊽󣫒񛲲񩬳󬽞񖏞򧫟󍨲𸊽󐎯𣲎𢋫󧖢󑏙񃀍󌼨𱘽𽞮𣶇򗜣󭈍񥯙򆀥񍗭𝌽򀿟𻶾񑄣󨰶󆏗񍳢񍌜𐞼񊢈󃸐񕽓󰬼󛏙󱲋񋟙񷤽𲘿𣳇󧝓󎪎򠏐򌁂񍭫􅀽񷒹󫱠𘠳󪮼𯏖󱷬񌫂󫴼󆏛򓴾󛴃󮜿𫯝󘕘񍼵򀊾𘊩򣷎򻤳󱣯𞏊񤤇񎅤󯖽򕨧󫵎􊤋򺬎𡏎򷴁󍏙𪺽򕹛􃷙򊆋󮤑󾯌񅀸񍼿򘞻򴽞񓷰񤇫󢯇񕯎𰏟񌳗񟾽񰴢󳸡󚈓󬣃򠏙򳝡񎉛񓘼󊯡񃷾򏠛󫧁򚏜𺁄񍲫𪖻󓑔򣵎󂍣󭒔򟯐󂹂񍑦󈐼󩑕񳶕򌈛󭯗򩏠񩬒񍖘𘞽󊗧󳶶򭧣󧶘񃏖𨱿󋽀򹘾𖗘򓸌󍞳󢀚񖎩󅵆񍆸񱌼񣮢󃰟𖩓󥐂񳏜󫄩񍧨󀤼𝮽𓳕𫻣󭸂񦏉񖥰񌠠󷴽񁼈􃷑򽞫󬋉񋏠򔁖󍎢񧄽󢢈𓸏򻘳󗟲򍏝󢆢󍤰񁾽񛤲󃫡򣊓󟢪󠯔񌑓󍙛󿸽󉳮񛵣𛞛󠕏񵏟􁃝񌩛񦌽󍗆񻵉򚡛󢳁𐏀񢛣󍚛񀄾𼾱񓷏󯎓󪂣񑏞򚍲񋾅𠸽􇠢󋶟򽩃󫘤󞏛񳼂񍄦򌔽񼫇򳳖󔏳󧸶񪏄񺲍񌧹򓘽򺷬𫶂񧾳󲼟𡏘򅄂󌩄𾌾𻅟󻵽򌓫󄤞󦏐񰱼񎐕񐠾𖪫򳸈򰷛󤾺𵯘󂯁񍖝𯼽𣽌򛰾񑏣󣻦󴏚𪖱񍬠򎨼𢚈􃵊󥥓󧝥񖏒񅺱󍙻󇾼󩆧򫶝񠢓󠊷򩯔𡯃񍜟񿐽󝗏󣶑􉹳󔆘󬏆򛇊󍤗󁪼򓟒򓶈򔣻󈲳󍯓񾧑񌥞𴈼򝉩󻱜򑳓󥸠񣏞𖦏񍽸񈤻󗓣񛰙򃐓󬙰󖯙򺋔񌷓񹔽󹻤𣵼򼁣󠾵􎯈񬉴񍳢􌢽򝣩񃶶򋀃󨲢񼏘򮃹񍓻򬒻󐨴򣵾𥿓󈩬򼏘󥔀񍶉󟚽񓆟𓷵𺺃󨢓񼯌򕄡񎉁򵪽򐲛𛩯򜧓󠉴󯏤󑪥񎃻󞸾񉯱𛵠񜅻󨘘򻏛񷴰񌶠񤦽񄴋𳴶󱼳󩅔󵏘򽛂񍠕񱘻􎊶􃵺񲰃󡃾񃯖𒯕񌲢򩎽󉼨򣲡򙖛󰛢򕏗񂧿񍴋􅨽򧗑򓴔񋋳󗴈񗯘𤇂󌐅򤀽򤎆򋯃􀴛󤪄􍏍𻇚󍰏񏾼򡶯󳴺𤹃󨤅񰏞󈏓񌠼𚢻򧹺񣷑𸑛󩶤𨏊𶷸񍹤𕄽񴙱򓶑񌙫󘩗񹏜񼿧󍦤󄰽󄝍񃶞򰬳󔠞񐏓𤊒󎔱𸮼񴰒𣺃𪪫󩦅𤯙󧵣󍪒󣤽񮛈𻲯𣘳󯄔􎏡񇒋󎧥񮶽򺝓򫳛񽐋󸏱򙏨񍎑񎄏󽲼򱠆𫶰󈦣󰵆񼯠񯂠󎄉󙼼򰸐򣸎󴲋󷪼󺏞񴙴񍃮􊂾񻃻񣶮򚧋󫶯󋏚󳢥󍸡𑔾񉝶򃶏𓑳󸚊􅏙򍇪񎨒󹐾򮱖񳸗󛬃󦱱񳏡񊃩󍻓󥮾񫪡󋶊񮕻󶕑󧯗𐐟񌮢򐾼󳓭񫸅򊫣󰘂𨏤񏚥񍔣񌚾𑅼񓳅󵮻󫉽𯯖𫣾񍫚󞲽𕉓󓸉񩛃󡤋󣯔􎜡񍧟󝘽񳵎񓱎𳚃󲰱񡯖񷆍󍗸򾎽𜬢󳸓󧁣󱫌󐏘򋆰񎀭򕊽񋤪𛵚𲡓󴇩󂯥򈸐񍟈򻾾񋫵󛱝򊰳󢓣󆯜򌶼󍇢񖲽􏬻񋷮󥗣󶌙𖯠󿴃󌗯񖔽𸆓󃳄𒋛󫝮򣏢򘎰󌎧񥂾򍟼𛹘󓝣󭺫󟏖𐗩񍇑񊔽񬘢򛵜󢖫󨌶󽯒𶀆󍯹𛀼񺠘􃴷𩤃󜻺󺏝𠺡񍦜󌦽𿗁𛳽󻥫󜉱􍯏󚪉񍃏򩊽򱩥򻵴򶫓󊜊󹏘򋫍󍳌𞴽򟼦򻶹񖑓󤀔򢯧󙐀󍌃񡊾񎾖񛺅򲕛󠵏򞯐񰸽󍡗򣄽񰜑􃹇𹿻󩭻󷯆򫦢񍀎𣠽򘧼񫵡񣈓󡺒򮯙񔋍񍧥󭤽𾵆󋶝񃨓󮉽򣏝𜈵񌤍󎾾𸎅񻴧񯳣󪔘򓎹򞒪񍧖𑺼􀔂󋶈𔴻󰙍򯯓򱢤󍴗򊆾𜼅򻸢𖷻󨋭󄏚􅘿󌖙󅰽򗍖󫶝񉊫󺵣𹏖򮦑󍐕񏘼񳋱񻺁򡓋󯀩𷏨񨂸󋥆򦬽񂚩𻴽򃟻󱘇󦏏񞚻񋻫𭺽򎢒򫭗򳊓󐌾񰯣􈠅񍝸򦞾񣐰򋳡񰠋󫋣򬯃󧲄񍌽񄂾𲉒𓸃󯳣󬙷򟏙񑠲󍼎𴮼󕜹񫺠򨟳󸊥𔏡𥩸󍁶򏤽󃮁򋸡򘶫󘸆󦏊󠴍񍅦򧶽󣬢𛲒𬱛󠆕򚯋󧢑󍩉󀢽󳶲񫮛􈞛󀲎󩯨򓦗񍅁󏘸򪰱򛵀򽍫󝌮򮏉󖕐󎉬󂂽󾍁󳸧򓓳󃥅򮯜𓄕񍜦󰚼󂓼򛸶𛴋󑁎𲯑񲻶񍱾񔪽񎼛񳵤򋋓󭋌򞎲𞗔󌷉󠊽򴣡򓴪񵫫󩃸𹏙󰪳񋰲񿲼񔄳򓸤󋔳󢀧򸯑񾛩񍴷񒬽񘩼𓮦񃮋󗗅񳏒𭷦񍾛񷦼򎾺񳸵񘋓󯧾󣯓󲺔񌍮􇜽򝝪򣴕񺚳󠸑𰯑󺄰񍤒񺜻􇞑󃰙񋰫󪽂򅏎񴙎񌔼󙲽򻮂򳸣񓗃󮄃򳏞𑛚񍿆򺒽񘛳񻸤񵴣󨒵󗏚򚗲󎐘𲄽𬏃󃵂񞿋󥛂󅯠󕇦󎮉𕶽𨞗􋲯𧓓󵮠󾏨񳘿񌥽󺐻󤼊󫶩𔂛󷡎𷏉𕱧񍗵򀾾𞨵򋷆󸪛󩳬🏤𜎌󎜨񕊽򻩄𛸟𸋛󬟁񹯣񆶸󎅅򍀾򸄎򳱁񤁻󩜄񿯈򽰮󍴳𕆾򕭃𓶼𷲫󬿹񳯧󇺤󍹃񿆽򄖅󣶛􃖃󪻁񦏜򡰃󌒌򛊽􆚥񫷏𰐃󮅔򅯠񡛂񎅝󔖽򌦜𛵉򞬫󥉣򙯔򿛖󎏷򨂾񤼴򃴡񚮛󡷫𚏃񡚝񍶳󆌽򇄢􃴲򖆳󤉜𗯚񷭘󎧸򮐾𼒤𓹢򮇻󨑜񅯒𮖻󎀎󚸾򍶕򋷧򘷓󿱀񎏤𖬸񎩷𬾾𛐕򓸬𓘳󬱧򼯤𵄁񎲨򄊾򠄿􃹉󛓃󼯤񩯠󟋕񎉓񱈾񼉁󋹬𛟋󦿺򨏠򣆊󋥰𺄾񧠩󋹊𻔃󸂫𹏥񊳵񋉏񻠾񐈾󃺡󦷋󪣲󑏣񅦼񍮆񝲽񯴉񋷫󛮃󱻴󧯟򔨎󍊻񊞾𚬏򋶟򌅫󳦦𥯢񖵻񋼤򈢽򸺶򫸞񆏻󳰎󖏤𳸵󍥌𙴾񉅗񃹠󊼛󰯟񶏘򢀭󍀧󌘾򼔲񃸯򄭫󬋦򎯦򾞭󎪙󊌾򝇥󻹁𙻣󱉤󯏔򜕧񍃥󚆼󋸢𳸽𶿃󱽉򟯟􃉣󍬣𘐽󿡉񫻏򺹓󲵌𖏤󛜯󎆯󎊽􎬟󋺑񳱛󡶧𨯤񆒜񍸏󷌾𗦎񋺬񆑛󂷜𜏧񎨳񎐏􂾽󡙝򫰇󽀃󸰘򨯧􉣈񎘝𪶾🗮󋻈𐠓󩣿󋯨񤷅񎇏󮠾𡚄񳷼򅘃󲣰󶏝򝘩񍏺󙬾𢦠􋹡򬟣󣱤򻏢񤲴󎚛𹢾񪦉󻴘󚬓󯇮򅏘𒇤񎃚𰀻󶅄񳵋򙫃󷓔􌏦𺗲񎎮򣬾񚙫򃷇󻆫󴭟􎏢񣸷񋲳񘜾򵿮񣶬𥤫󫥸򏯙򦓥񍍫𦘾󠹃񃺩򝜓󪑢𛏣𢤚񍗖󼸽򙊔񃶮񮁳󨗊񋏛󋪴󎢺񸘽𙔿𳴱򘏻󨽦񇯚𵅯󍾖񥤽򛯃󃸙𼗫󥧶􀯋𴟠񎣣񣚾𥯱򳹬򛃓󹶘𶯓􎶤󍔾򖊾򝶿򛴬󵢻󡃢󠯋󕗬񍤺񚸽󀿙󋸉󨖋󘁵񵯣񣑌񎪥򉞽񿏯򻺡󖘛󨗳󈮷򥧴󍌡򽞽𫜢򋶄󳆃󮩹򍯞񕵈󎙦󡢽󡱦󃸐񮑃󺃆񦯢񊮨󍚇󕊽󧧘𳸰􉮛󹹔󬯅񾳳󎤌󀂾򠑽򛵑􎬓󯯡񤏏󮭒񎀋򪌾𮹾򻷒򈩳󖼃󮏎򣓶񍸐󃼾𐸀󻼖􇶛󌦟𯏈󲏺󍺳򉬽𺐬𛹌󆣃󪙷󷏖񑜂󎥮𵐽󭌬񻵆􈩋󢌂𷯒􉺖󌾋󾼽𺟨򣷏󔯻􅶼𝏛򞳍󋋨򹤽򼱀򓲍򡲳󦱔񥯨𪝜񌤏󩨽󉊚򓵇󘍻󨁞󩏜󻫢󍻖񲚽𓾻򃶣󫶣󭕇󿯬𨀌󏁃񕦾󁁫󛭦򴹓󳃱𦯑𪱓󎯇򽬽򘳆򛺂󹅓󠄋􋏟󢷅񍬧𹔼񪥼񳱢񦝫󝹈򙏤񿑆񍖶񳨾񪉆󫶐𤘻󙺐󊎯񿙌񋨩񐚽􎀻񣴾񅬓󠪊𛯊򒱸󌗣񴒽􇟃񣶋􀝻󘔦򭏙񳐮񌬮򌒾󇧋󓸶𓒓󩈍񳯨򣵓񍂫󎪽񾘳򣷕󍯳󮪣򔯟󲧹󍽒󿘽󙊚󻸵񫤛󝛧򄯞񟄈񍮘􅨾𒪣󫼟󇑛󙢒􈯘򽒑񍩶󝜽񫔄𫲤񁭻󹳦𸏚񃆔񎂐񘬾𑋲􋸆񍪣󫖥󯯈񧟱񍼏𰤻󈴲򳷷󫻫󷨥𼯨񛂾󎧟𬚽򅄛󳮌򊰛󹌋󅯘񎛓󍮏񇒾󐲸𛷏񕋃󬁒󝏢򃱿󎔖񞪽򘜢󋸱񖣣󲕆񃯒򊏦󌼬𕄽񩲶򣶬󻑋󨋶󵏞𑮜󌉎򖎽񽚫񣵥񀀫󨴑𡯗񫺴񍝎􅊽򊪅򻶎󝃫󹧞񈏒򂮇񌌡񯄾🁩񋶑񃏣󐟊󠏠񢯁񍘯𜞽񎙽󃴬󛠃󰂡󓏛􋌝󍪄񔲽񕦹󫺏򌭃󟅃񀯙􁫫񍦟󴺾񘪇򣹁񜤓󬑖𼏝𧔰񌵹򸶾𙺥򫶕򍓋󫹪񌏗𡣊󌷽󾀽𶍸򻹆󶦣󣎿񰏙󘖿󍁩񱸽󟈥񣴡󿹋󲁅󪏠񘆏񍽌𻜽󯟷񫴁🀛󩉔񢯙𫩃󌴯񱸾𪓀󛸕񀥛󙪅򩏃򪥶󍅒𩐼򐌗􋴳򳊳󱕺𖯘񱪇󍄼򐨽󹡐򣴔􏤻󦀔񕏠󔺘񍷯񗐾𔺿𳶁򧝛󐲋񊯕񧹓񍩖󀠻񰷮𛶼򃑳󨢁򙏚󒹍󍋎𸺽𦣈񫺶󟌓󢦚𤏡󦳳󎁉𞂼𻴇񓶀򃼫󣶋𧏟񭟹񍭌𒎽󍼒󳵦𧚣󪈌򯎱񃨖񎥳񜪼򱧟򳸛󜜓󠽷𶯤𹪂󌏿񰶽񅉺󳸧𙮃󘖥󄯜񈿹󍣩𞺾󼆕􋳯򾣳󧀼񥏝󓝼񎀓񘖽򏕸󫲹𾒫󱩲􅏟􉱫񍧚򉶿𥒼򣲦񭨛󬄒򁏩󘳚񍊸𰴽򑡊󻯟𔪃󫬭񅎰񡢜񌹼󠌽󭝭񳵖򩑋󣾑򥯙𠖱󍜺󞲾񅸢񣴖񡅻󮅮򄏠󘎉񍒹򡆼󚪍򓱌󨐫򼈮񣯑򜴊񎊇񷺽򯋢򣸶𖢓󒙷𴏏􏘚񌫰񰘽񳷑󣷐򂧫󴊻񆯟𲌤񊛟񈴼󏄯򃳙𙦃󶓽񽯟򃊉񎆦󲲼򏦆𛶱򌐋󩛕񊯝򔡄񍏢󥲿𡞮󳵂򾑣󶥢񼯨󳔊󍠬󉺼񎬱𓷺󙧛󯥿󤏏򤟎󎮳󬢾𑝢𣷕􍧻󰚟𞏩򡎑񍤙𩨽󚙎򫷔񁆫󩦟𽯨񈥝񎪧󳊾𚙡񻲲񴨳󮱥򒏣򑬒󌱛􍞻򯵳񓸀񽚃󵀕񸏗񣓆󍷘󔸾񸵳񛬺𑩣󵔾󃏡󘰐񎌺󮨽𥈰򋺋񶉣󳺒󅏍򄒳񎒖򗈽󨪀񳯗󸂫󐼵򣯚񞓅񎑫󚨽򖉦𻷤񕛃󎈞🏘󏙖󈸆󂼽񸌰􃮉򉂛󰿈󫯪𛬏󌯁򃦽󮐑򋵲񓿳󘘙񉏗󮲥󍐵򑎻󍥙񻵁𙭫󤄃򀏕􉂏󌡀󹘻󝉆󃴚􈎣󩺈󽯙񹏍󎧗󛜽񄋩򳶓􇩛󤕤񐏘𻧇񍔼󝺽􊬆񓶉􅕻򿫮򐯅󓘵󍩛񩐽򶻔򣶱񆊛󨁸򿎾񥳉񍠔񢴽񂸍󛲊񏔓󟷿􈯢򈒘󍚨򹦻򮔄񳹋򒰋󯎪󹏘򰶨񍋒񼐾񒓺𻻁󹴳󠄖🯡􀲩󍠤󟖺󭨤󛭃􈰓󷜟𐯗󵅻񎅓񩖽򪙽񓳏񞚳󴚮񄯥󑟭񎉫󏖼򪪟󓵩󿴋󵏞𭏦񰢔񍮙󶲼򝷐𛹈𳨣󱾲򁯑􅜾񎕺􏀽򘈯𻶡񻣣󴾹򣯔󋖌񍧃򻆾𶔣𳴨񅙣󬥘񙯰򩄓󍢚򍐾𲨩󛺅񤲻󲐳򕯞𶊖񍴉򳶾򨶃󋴉񻥫󽣳񐯡񓽺񌿾󋊾󓼿񳸇󎚻󭖐񃏐񧬲󍢤򝘽􌎪򛹶󺊃󳻄󠯛򨬇񍦀𢂽󟍓􃹎򦆛󴞠𼮩󝁒񎡞񩠾𨪑􋴧򾰋󲸫𤏦󢇦󍶫򗘾񲾀󳸂򹒓󪰅򶯢􊋡󎭾󌔾𫲻󣸜򎅣󱉕򂏚󢴤񍴃񮸻򴁏󣶖􆆓󵿈𭏡󝕧󍃶󮚼󡵯𛵀󹟃󠲽󩏓󋸟󍀯񰾼񟆞󫺽𥟓󞩴𓯚𗑵󌊒򖚼🵓񃱨󁭳󀯥𸏨𵆄񍢆򤼽򁣈𛶊񶝋󥻓򮏗񠈄񎄿򔎻􈕴𫹓󅢻󸭸򓏝񱾯󌾋򝀼񀴿𻵒򋰻󩇾𤎣񐄅񌧭򭀾𑕗𻷁𗓳󫪓񯏜󺢹񌘻􈞼󹙃󣷛򱓫󄑉򡏚𪙽󍯮􂮼󻞿󫹄􎨻󮚠𯯙󟋩񎤛򥦾񕳌񻶦𣢫󓍦𷏡󫥯󎳚񵾽񸹬򫸡񵮫󶷙󬏄𕎥󍧬񷨾񂗒󃬶򫽃󯃔򮎳񍤐󎩡𞾿𗂓򫵴𤶋󴬖򔯦񹻸󎱆򓖾񇚴򣴎󧣻󣙦𞯨򗔵󎁫􏎾񒤫𓸱𹰻󰮊򛯨󢄶󎵇󀈽􁰉񫼖􋻛󯨎񝯦񫰻󎺹󋺾󋰁򻺙󳊋󿫡𫯧񏲝󎶌񴰼򘻶󣱉񘎋󵠙𽯩򢬫񍼠󻠼񇱭𫳿󦎛󳀿𝯬񭖕󎾽􀔾񘜏񣷗󻙣󗬈򷯢򶘳󏋴󳴻򫟋𛺰򰗫󝤣𙯭𽙊󍩵𖌽󧫰𫼎󃗣󺅹𙯉񆂿󎽖󗚽󅩖񻺫񇝛󸵘򴯠󏪷񍵬𖺾𨁑𻶵󟍻󷂫󺮾򏫱󎛘󼶽󦰘𛵅񄮃󵔊𮏉􌣁󍵃񧀾𨢁񋹚򃢛󬑥󉏡񫙞񎃭󩆽񖯧󓴕񼃫󵕣򱯧󓴤񎉇󓴽󠧦𫸗񛓛󬠔񐯢􁆥󎥟񉂾񜪴󻹯𚞃󍴔򹏘􊥏񌑹񱾽𽈫񃸶󽟓󰹖򣯛򆐮񌼹𽎽𪇴𓹉𵃓󢻋񮏜򗄶󎎌񐘽񁨉󣶁󮃳󴼕񒯚􇣝󍦉񱪾𩽣񫸢񄄓󪅀󍏟񤖂󎶙򲲾󃌘񃪚󲡋󜘓񂏕񵗳󍑋񓐻򕨟󻹩󀮓󪬂􊯨𡞻񎗢񂴽󏏣𛸽򣼋󷑔񊯜󗠻񎅖񜲾𜩿񛶧񺓫򹟔󬯨򳎖񊼮򤔽𹨹󳵚򔯓󬺻򘯩𮔪󎳺󷬽󱫈󛹴򡫻󇢲񣯢𲲓񍳞󦊽󌬧𛷱󞿛󮓞򢯤񢎿󎂴񹤾𯺪𻲡󎷓󱕄񗯠𨡼񍿸񺒼󒏂񃴸󭊛󸂷򿯡𠃲󌫧򌼼񐄘󓷿𒉻󮣘󃏄򾓕󋯿🬽򉢎𫸎󒺃󦛲񎏬𔦍񎕀򥀽񥸆񃴁򠛣󵆡􅏛𸻺󍜷񀌾𓇌𫺇򁓋󖋷񾏙𾕫񍆈󍒽𐓮󃲾򚵻󲹁󚏑𽲾󍩢򃨽񉎣􃹧󩪣󠩦򪯛󬙻񍁏󂆾𘌧󋲵󅢃󴽉򐯘򉚐񍢛򋴽𔚤𓸉𯉋󛎩򻯓𞀍񍚪򋦾𫦆񫪀󰃻󲧁𔏕񪶖󎠭򃶾򳟃𳶸򢱫󫼠񑏕𴹉񍡓􉀽󤶁񣶅󺀃󞵁񘯨𢁝񍆸򋼼򭋫󃸝𾹫󨺹𲯙򋖡񎄢򳖽􏲒񛸊񉑋󧺡򔏐򒄩񍄽񔴽򮒻󻹲񋧛󵄠𓏢񛭻񎅕򁶽􇉻񓸈򸱓󵗅𸏟󐉞󍫸񼲼񅆪󃷡񵧫󞕷񈯙򠝉񍳨񭐾𢁷򻹤󻗣󪃃𱏔񙕜󍇝󺔼􍘨𫷫󒼻󻅘򘏖񷪭񊭣򀞽􂙢󓸓򯉋󬂴􂯔􊥹󎈌󙂾񛙵𣷡񟔻󭆷𨏖񕔮񍌛񆸻󵕈򋸝񧛋󰴒񮏃𫢿񌛄񋢾񞓺񣺐𳱃󐇌󜏡񝳳񎝒񨲽򎬖򋸫󘘋󣸎𻯚𳿵󌸆񘌽򧐬񳷉􆟃󭱬󻯥󳓿󍈃󱦾񍒽󋳾񞞻󭧟񵯞򞑀󎔦🜽򚐖򛻏𠵋󶪁𖯧󡏳񍧞򹚼򰫟􃹇򰹣󶎞󃯚񅥣󎆓󚌾񜔲󳲊𪛋󩏘򻯟󇪇󎣓򍎼񈝁򛶁󊯫󢘀񕯚񇂦񍯿𡢽񝪹𻯳󯰃󫛥𣎸򟹐󎭊󆢾򊯖𣴨󟅃󟩄󽏎򁔦񌺚򁲾𰾵􋸳𹏓󨈗񂯑󼊃񎟓񟸾𹅤􋵪𡝻󡼠􉮲򖷮񎒁񑚾𖫤𓶗򝓋󴧝󷯕󴺌񎃃󰶾𼞸󃱧𐵣󸵩𶯜𪪬󌠣񪈼󊣎񻵟𛘓󩮾񱯡򛉉󏂈򈔽󏦬􋵍󸄋󨬍񝯗򣮆񍛝񒌾񴮷򓺉𫪋󦾣𭯛󘡀󍉐񕀽򗐕󻻣𳱃󬚧򟯎𖞎󎋍򊤻󏣨󛹂񾭃󍣓󊏣򫬀󎪳𛘼󿎊񳴗򷈓󡖽󿯢𜨭񌐏񉲻򟱌󻸞򰊳󠷗󣯗񬨓񎡜󑶾𹛢𓶉𢔫󢗍􀯚󐛄󎆓𐢼𴤂񃶨󴬛󨳮򧎹󺡩󎥃󓺽򿈺𣶨󴞃󓀆򀯩󦴍񍶉񺌻𓀃񳵌󘯓󵍙򃯞𼨓񍪣񳨽𜭗𓶳𖼳󸒖󼯞𩁘񎭵򲐾򗠞򳸔򽷳󜞵񤏑򛴎󎠞󓀽󏥀󳷓򧼻󡲫𨏖𙓵󎑸𺾻󀠤𛺝򗭛󫽼񧯦𼠂󎊞񨂾󑮀𓭞򍋋󷸣񰏚񸗑󎪥񺊽򑡳򻵨񅪛󈝩󨏜򀿯񌿃🨾񆪷򋶯񄫛󀕒󁏕򶐋񍮻򝾼𿍴􃶛񹠋󷉜𔯠𞳅󎔤񵔽򭣫񳵍󅺣󲛃󒏣𪔇󍵯򹄼􌹑򋴍󯸛󡒷򃯡󲺩󎞡𑐾񨂨񣸰񑻣󯥴𽯜󲬝󎌰𝶽󙋳󛸏󚤳􀕁򆏙󭂳񍟂񩶽񄥇򛹔񦹃󹏌򠯎񖅦񍶭􈴾򞌫򫸹򣶓󬪄󢯅𗶠񎞯󞎽𻦊􋸔򝕋󰛥󆯔𺲯󌩛󽪽򴱫􋷯𑵋󽕇񟯬򹀌󍴖񩢽􃽍򫷡򓽃󧵉󔏟𖿶񍺁񱂼𕴥𫹠򸈳󉗷𻎳򲙰󎑌𼀽󪻘񓴭𚐫󸓎𔯝񠙏񎘲􁸽󚕰򳷝󙽋󺴂󞏕􅡿񊈙󑬻񱋯񋴯󮢻󪓽񨯘󃹠󍯻򱊽𢞸𻰑󕾃󵴏򻯡󟿲󌲗𣦽󅤒񫸉򉳣󌎞񐯞񯰎󍥁𩚽򊀧󛸚񠏋󢚽񕯙򔒲񍥋򪺾򒿹򛵅򫒃󫩋򒏑񾟭󎖑󌸽󭋈񛸤󞠃󶫉󔯑􄐞󎁽𠮼󺛞𫵙𑷋󾎓𜯝󡑮󎇟񉺾򶲞􃳻􃄛󡍖𗏕𵞐󌡆󛾽򡼱󫴧𸎛󯇂򚯦񟗢󍤢򏔽򿼧󋶏񏉫󌦭󑏔󝘬󍅨𗀽𳊛򛸢𽭫󫱊󧯧񤈄񍧎򊴽󢨪򛹼򙟛󩧡򰏉󐬬񍳙񜒾𠹯󳸱򡺓󼦳􄏟𹒦󎆧񚴽󉌮񋷢񶬋󙭲񽯞񈇏󌻥𜲾𒠑񳱳󤞻󬚢𫯢􃰧󉯀񾖾𧍢𛸣򔪻󤎒󦏛􈈩󌶔𛦽𽅚񋹽󒈫󶩎𸏖󝙛󎦇󜪽􀾧򓸷񗿻󯠹󤯚󕦬󍌡􀴾񆘀𻹏󡔋󗲈񃯌񹠒󌖋𨶽򇅚𳷘􇭫󴒵򡏝񓩔󎂽𛺼򩍲󋶿񆐫󵍩􀏩񶇝񍼠󴄽𵟷񛹟񢚓󖮋򝏯􂹺񎰍𲮽򋢗􋻱򓭃󷩣񚏙񺃸󎞾𷠾󠯂򓴀𥞓󥏨񅯙􃘋󍙧󗼾񖬝𳹸񔍓󚈅򤯚񋝱󏁪򧴾򁝴𫴚񥆳󣚪󓏥𾮭񎉙󇼾󲺷񻺀񑨓󸄦򣏜򅙜񎇣󅔾𐅫󻶒󴷫󴛡󲯊򷳔񎧔򅄾񩢰񻻇򵝣󰥼𮏡󒾂񎔴󅂾𤟒񛷽񛈣󸉶𴯒𽤠񎖬𐼾𒉕𣺉򷉣󥿇󱏨񳬏񎀘𲮽򙅏󳺩􈲓󬰓󟏡󺼸󎦉󓜿𷆏󋺏򗁓󷘷􇯰𬯆񍫜򩺾񪬓򋻣󇟓󻨔򾏭󔇤󎉱񸐽󱉫򣷔񹗃󿠏򎏠񣔸񎑺󇪿𸁊􃶐񰠓󼸝񜯨񱫟󏂒񘸾𾖄񓶑𖪓󩖅򶏣𮱽񎒨񡚾򪮐򃺋󾭓󋊊񳯟򟡊񎁫󓠾𕸗𛷿𑄓󴥏󟏥򪿄񎕻􄊾󮣊򛼍񈗛􀗇񕏕񆾠񎨝󥮾󖄜𓸜𲒓󱱓󘯬􀴧󎸋􆪾񦤢򣺳򹪣󷑊򅏪𸼘񎔗󻈾𐺱􃷬󶂳􀺊򘏬𧮱󌓄򈌾񓗦񳺱𾨳󺒏𵏨񃷕񍷠񖠾󒅑󃼌򔜓󪄦񨯡𤅀񍣗𲜽񤆪󋴋󷈻󓵥𫏂򳨲񍫧𘸻򿤈򃵓񲠋󠦈𙏣󹳫󎖆񝌾𭠁񛱡򂣣󵅜񐯘򲥢󍼦󁂻󴇬򣵣񦘳󲲸񙯎𲘯󍎒𺀽󇵚򋶼򬒃󥦻񗏤󊩶󍼯񑮼󹪵𫶅򙈻󬫜𒏡󞆴󎍀񗼾𠝎󓶃𼂣󮡡𦏣󊕼󎅱򧚾񊠀񛳲򂠣󮒽𘯙򗱴󎧽򨌽󒩴󳵛򸅻󫣗𭏠񃌠󋯩􏰼񯼥𫵋򟁫󳋝􈯂򎊷󍢯𶮽󈫵󣸮񰚓󠒁𱏡󙼽񋥌򐀽񟿵񳵑򋪻󤓒􀏣𴒻񍠇򾆽񅻺𣵨𤃃󧾊󢯝󨽮񍽰𕂽񶣊򓷦󌘣󱹊🎽񹔊󌉙󃜽󴈭񳸖󮁃󰦴򂯖獺񍣇񠄽󜻼򋶶񛄓󩖲􂮽񺐷񍑁󕦽񆶨𓶸󳧃󊛕񍯖𞒫󎜮񓜽󥀸򳸖񤗃󦬅󢏛񨁦󍊓𕰽󍜙󛶞𴾓󦺩񙏉𳟅󎬨􆌽򶑔󳶓󝌃󵳜󡏐𷼘񍥽󁊽򭇣𓷓񽪣󭽑𑏘󗧉񍋴𞺽󉆸𣳣򞀣󟋶򌏝򣯤󌘴򦬽󨴏򳷷񊯣󫡨򻯛𸊈񎛳󋼼򋗄򃱮󄹛󛚗򓏑𦰑󍯀񒂾𠌐򳷨󙜫󜼗𿏙󨆀󍯵򟚾򯛦􋳒𾫻󮐂𾏨񅜒񎃴񠤼󫻵򳷓􁲻󨗔󶯆􂦏󌻉򓆾𺾲𫱕򠗫󻥻𧏘𧋴񌝇򹂼򩭑󃷋򗛛󏗵󭯣𳞺񎃯𙊾򬮼񳵚񯬳󸶸򓯃𗬌񍍘󓀾𢞽򫴰󎫫󲳦񰯬򜫪񍪃󾒽󊸞񃷟𳍣󠽟񸏚󰤾󍢛񰐼򶪭񫷐𵿳󳃑𐎰񭵈󎭿𝤽􄺠𓷰𘢋󱹽򁯍󠗸󍃽񢌾𾠲򋲿𲳫󫞎򻏡񲩬񍚀񬴽񈆕𛺩𳸓󥽩𘯄񯛠񎢈򅊾򋕕񫰵􋐻󵹾󹯦񩾳󍘚󽸽򚥼𓷰𨱛󨒣󮏔󙓥񍚏𣢾𙵳𓷆򺹃󨍁򓯧󧟝󌆴񯄽􈔠􋲇󹎛󲾸󌏟񣨬󍠶𛂾򓵄񋯶󺖋󲸏󫯓򧀠񌁡񍐽𬍊󋶛󛋻󵟴𧏟񼄑񎍘󍀽񢁕򛸸򙉋󠭶𣯤󬈯񎘂􈔾𥸪򳹻𪷫󪴹􉏢򌛾񌲚𖎽񠣏󫶐󦪓󱝧򾏍𓷲󌠒񼰽𷱫𳹻񐫃󠘴󸏞󼑄󎂜򡌾񙬙񃪱򣄃󦊔򟮺񖉍񌈡򌶾򒈬򳶒󝷣󯨩𯯟򛟞񎎠񔬽󖙟򃶧󎜳󫃤𚯡񧭌񎎲󄼾𭑷򛳠򔳓󱂷򍏦򅳚󍄪򇒽󤖡󃶌󡾋󔱽󝏒񬫭񍋓򹼽򤉜񓹀𥮻󖰆󨯝񷾼󍺕񜄽򥕴򋽳񀇫󡮮򺯗񎞝񍡫􅾽󺗬𫹒񘻻򽋉􉏒򟟌󍗠򻊽􌺎󳶗􍻋󤉾𭏡򌽹񎦡󆦾𥥪󓷼񕑃󢬅񂏎񔂷񍦓𭠽񠊕򫵟񗀋󵿰󘯛󥰤񍦅񈖾򺞾񻶘򑪣󈖓򀏜񢏇񍭲󑎾򞾕񛼉󨌋󾗛󸏞󕳨񎑍𜢿񴒛󫹥􄋛󰃪򰯖󇝪񎆨񓬽򪈏󣶑򴀋󤿦𕏙󙖍󎍻򋬽򤟄󣶎򗿓󱈚󘏒񩮸󎀕񞲾񣩠𛴡𹉃󩗱񔯙񒚶񍷄􃔽􂈑򛹨񫃃󡾀򯯋򛯓񌾷󹮼򩴋󃰳󲜓󥒳󿏚򖺧󍌻􍐾񨙺𣵶򒨋󃛆򍯖󈓃󍤿􄨼󵇛񃰿򠜛󥅖𨏠񗴟󌢣𭴽񸾁򋳑󍏃󡅳񄎯􁓧񋢸񉊽򴞿󓷑𸂳󧣪󁯚򄣺񍑾𖜽񱢚󋱈󗉫󩭓񐏗𐢈񍓯󌎼󊊎񻲅񵞓󉈷򛯊􈭼󌹱򕼽񕩧򫵖򳴋󁱔𮯕񁸩񍪿򝬼󑳐򓬓󘫳󱜥𮏖񻤾󍏿𙸽󚯻񃶟񚥳󣷘򗏊򉉀񌛎𴞼򹟂񣴫򑨃󦛗򳎍򭮅󍆍򎠼򴱐􋬕򟄋󜜑򉯖򃼥񌯅󅴽򣤒􃶆𑠃󣬬𱏞󦑏񍌥󞎽󋟑𣴲󷴃󜲿􁯍򿱩󍦩󳎽򄯡򣶌񗩓󤀷𨏗𷨇󍛀򟺽𝛦򻰼򴙃󗿺󻯎򫙐񍅋󿜽𢓳񋶙󏲳󤏺񋯖󦢪񌷴򕊺󢰱򣱓򵗃󬔵񶏖􊂛񌦈񱈽񜱐񳴯򉼣󑎑𚏐񁭫󌋌񂀻򓄾򳸜񶪫󨊃򌯋𹞚󋟤򀾽𓴱􃮤󝱣󲆜𠏕򟹇񌶰񣤼񚺙󃰻𴱳󢕥򗏙􃻟񌬿񟂼󆬪󣶯򠮳󜜃񛯥򣷊󍑿􊦼󇸻򳱤󷕫򺄏񏯅𒒯񍦎𕼽􈢙򃲹𡄛󘙍񴏋񞦾񍵊󋚼󖵕󻴒񣸣󩇰𯏌񠼒񍒐񂄾𠗳򋵯󡳻󩖏𰮒񂺞󍹻񺢻񹱏򳶅񼑣󦰇򯯇𪙍󎀁󙒽򘵈񃳉𛽣󱨉󂯑򩮨񌂁򝰽񻩤󓵿񪳻󭮣񝏚򟐞񎆸󼠽𘖻𛵘󤵓󂸣򥏘󹞐񍉪򬌾򶺥󻴮񻿳󭦁󽯙􀺻󍀫𖎻󣝐𫸿𭘫󡙽𼯈𼅄󍥁񣞼󑠫󫱪򩅋󙃞򶏖򪹘񌍢􏚽񏮘𳳭񌫃󵳣󊏄񛾲񋕙񒆼𠰾򣷥𸋃󫕐򁯠񂌶񍇒񡾼𬘦𫮂󖸓󔻙􄏍򯁎󎥬񿒽񴀢𳵜񔹻󪄎򇏓󀊫󍦉񶚽񳪧񣵪򖫫󣜨񈏊񒜦󌴢򀆽񈤇񃶺򖏣󠣄򋯍񼗸񌴹񍐽򡎢񣩿󋄋󧌟񡏕򍳘񍞃񭚽𖻜󋵃􋖻󤔼𨯐񙳆񍜕񪶼񡿶𣶌񖛃󱥁򂯆󐷖󌸀򁸽򹚆񓲳󸔣󑊆񼯋󝳹󌷴󢐽񷄓񛸚􎆃󖅓񾏆𘢮󍓙󶴽򑋐󣵩򻛣󨚺𒏛񁴅񌳷򵈽󦚑񻶜򽂛󝦐񢯄򷨼񌥶𯲻𝾏򻸀򧖻󪒴󭏅󳣳񌲳񈌽򮴦𫷮񫠛󥍢󣏚򒁷󌐏񧸽񷈜󓶾򟛓󞐹󜯚󩳫󍈘򚔽򤛶񃭂𛆳󟗉񝯔󳤰󍗸𶦼󒧩𳶹򃛓󤝼𘯕񖯖󍖵򩶽򾴿򫷨񀼋󧹩񮏓􂎤񌑛󅲺񡧅񛵓󥥋󪪑𳯘󤢶񌹚􁜽󨋅򻷛񸶛󕃎򊏋򢓡񋌲􈂾𵍷􃶟񋯋󯊀򡯔󴗴񌮽񋲽𒉲񓫧򋇣󖀗񉏏𑲆󍫏񛄼𴩂񃱿򽼋󧼂񁯔󲌶󍋖񬸹𚹘񫳫񵗫󑧖󅯓󑁭񋺈񴦻󥔱󻶂򃨋󔞋񊯙􆇔󌟒󴔽򲰭󃴡󁩫󫈴𙯙󱬏󍁣񍴾𸚊񛱼󐱻󪳢󢯜񱇓񍅮󘾽񨘵񫶁󄔫󖇻򟯙񷌩󍍬𵺽󋃗󻴿􄓃󩔈􋏘𬁍󍎫󣘼󜄁􋵢𽦻󡬹򐏕󓚝񎀊򫰻􂰙𣷗񚉫󨎧򵏗򎐍󎀐󮨽򡘆􃲅󭎓󪣖򚎾𹍂񌀲󢖽񏳶𻲛󊸃󩖦񗏆򫿀󋶶󹎽𰜜󣴮󮀳󉮀򆏐񐶉󌺿󻶽񱐊󋱰򇻋󦟄񯏖񉙓󎕔񌬽򣒕򓶅񛃛󚅦𭏠𳆉󍡢򁨽𳃃𣴥򐗓󭁗󊯌񵟱󍗢񡞼񴹐󛱎𮱃󥏵󗯚𓐀󌌉񞰽𫦰񣴡򡳻󩥵񍏅򔾲󎏦󥂽𤗉򓱊𴀫󙯩񔏑󃵊񍣺񙒼򭴒󋭆񨏳󡎺󡏌󶴻񍵖𺾽𬐫񛸄𡊫󴎝񉏠񗯎󍳱򔔽𞜞󃳔𗟣󚺛𗯠󑺃󋻮󓒼􉔿𓵋󜊳󬯘񂏙𿐚󎅤񟜾򐊈𻵔򊶫󘧸𔏛򒱾󍠣􆦽򑤢𓲒𽪻󜓞񹯂񝺳񋣍󃮽󙮥󓲗𜕫󤎘򽯚񷆌񎄙𝮻򊙥󳶲񆼓󭠓𴏥񷶬񍴏𱼼𐌟𣸆򭜋󩆕򌯗񲁺񋭪𗚼𯻆󛲮􉓳󒲖񛯢򐖈󍸩𛮼񘃨񻴑󤚫󯡶󬯘󎐏񍍊𗀽񎘷򓷂򉬛󦒪񃏛󳔯󍥬򂄼𼊆򳶱񜥳󨐠񑯊󷏊󍪭񨤼򅔚𛳝𺏣󑊫񴯘𩺮񍵢𬲽򦯄򛺋􇔋򷳭𚯘񧚜󌗌򋚽򢭨򳶍񝶫󡐉򎯒􅓷񍳞򠠽󌄮󃴻󃠋󮶂𺯖󃌗񍂽򵼽𜶰𫷁𛨳󡒕񀏄𦕐񌥒󚴻򿾧򃸁󙻓󠹈𪯨󓻾񎂟򏰼𔝗󛸷򟃣󖄥󅯜𯟜󍧚󨎾񒛡񣶢򥶫󴆱𝯠󓪌󌍫𴚽🧐򳸈񴀳򿃟󖯘󱅇񍦓񙤽𯫏𛳝񆙫󛪨񦯡􅻃󌓦𼠽󎝮򋲮򷠻󣧫񻏙򁚯񍹡򑒺𙝆񛷯򨾋󘟫򵏢􊱷񊔰񄐽񣮳򛲒󈣓󓚚񎏒򸅛󎩙񯔽񱐙񋴃𗗃󨝹񼯓󈷇󍫠󜲾򞋉񓰇򁢛󯿊򀏕󓹶񌒺􌼼򭊵􃸦􏗃󫙕񽏛󓒣񍫆󤈾𕷨򋴝𿹻󨀓񟯔𷥩󍁌󏬽􆺋󓶴󴼻󯜦񞏐󃢉󌃉􋤽𢬧󫺑񓠛󸵠󡏘򎞐񍕩򾒾𔉹񫴀򔷫󪚬񱎼򰂡󎖮򰰽򙵟񻲧󴯓󨬢񫏜򾑜󍱪򪢽򦰲󫲤󵩳󞇧򽏔󌤅񍍽𸒼󕊛񋵬򡹻󢊫񗯅𶆥񎌼򂎼򺥛󳲿񭉓󀬏𧏠򜒹񍷰򤈼𛙚󋶫񃗣󘃝󚯛򳇋񎝙򋀽񿖁􃶷􃺃󘦄񺯣񨼤󌎽󮚼󬅲򳷸󯄃󪹤񤏐񹜓󎂶򺼽󦾰񋸆􄊫󉺭񕯁򅌆񋓰񰊽񈡒񃶥𪠋󨄑򀯪𩫒󍴫񝾽𐂛򛸀𵒳󯔼𴏖򎽲󎋙󯾾񩊝򣸵󘨣󬮀񈯛𭐜񌧝􌸼񲯲󛹆𳈓󝑱򖏖򠑛񍥯𶘽򫆽𓵳􁧫󓰇𹏐񙱯񎗿򄎾𰌐򋲚񇑛󨞁󤏪󃎒󍦴󤤽򥮇򛳜󈕳󔥣𤯋񛹲񍧩񡚾񐃘𫸐𕪫󕂊𳯀񸵅񍢢𞺾򢟚󣵔񖍓󸇁𘏒󰕊󍉨𦤽󌏔􋷙򵐋󠸂񺏈𘟣񍖰󪼼󜗫􃹄𘌳󁩔񏯐񉳣󍔡򪎼򸏬𣶶󱧃󗻤񴯊񼣩񌾽򒲽񧋵􋳐򏧛󘡣𡏒󎙥󎀪񕊽򝿼񛴮􂨣󰑀🎹󰐋񍙨󙴼󓀫񫶁񯉻󢀶󯏒󃡵񍢪𨐽񉏱򫳭󦭋󕠂󋮹𸁑񌣂򲜽򧟢񫷘񖳣󪭂񒯛𿱃񍍀𵌼󒑘򃶌񤱃󡣫񧏘񫣹񎢴򃖽𙸘񓯼􏱻󳍄򗯕𭪜񍨌󶤾򍗏򳴞𺇳󏢌򚏟񊪇񍪧󙼽𹭓򋱏񬟓󫱹󬏡󒠫󍒻񋆽񽿾񻴍񝕓󧕈󀏓𼟒񍞖򔊽𧌆򃰨𥈳󡨃񛏜􃅷󍃱𬐼󄻲󋹂񊒣󛴳򓯋􏚭񊦇񒒽񬉝󛷅󠆫򹐖񤯜񋂮񍑝񱦾񲁴𓶞𤡻󵗷󼏑󂙻񎐤򭺾𔍪𛶓󎿣󐣆񤏔񈅡󎒧񸈾𖛞􃳚򃭃󽧫󨯒񹎵񎊾󕨽򕳲񳴽򛭋󪯴򙯚񐳾󎠊󢨼󖼶񓴋񒇻󞆕򜯛񕡹󎊶򡔾񎛙򃸅􉫳󫜼񒏬񍓤󍊷𽦾񾓈򃹧򭖓󺰑󚯟񮅤󍠴񟂼􃮃񛸒󃕫󸞛򂏦򪝓󎓧򯔼񟠲񛵎񞏣󧵭󿏓𾇭񍳷񔸾򬖩򛱼󕡣󵇿򮏜󶑔񍂖𒀾񝆏𳸁𗳫󥄼򝏦򐼋󌪾򼺾񒍉򃸈򜣋󙭅񲯚򇎥񎑂񡰽󼜳𳸟񻡻󛼭򈏝󾋠񍻶𖼾𗰁󣶗󊠻󹾏򜯠񹓣񌱳񔠽𲭜󫴚󅭣󨥠񎏘𥍏󎎘񽢾𪊡󓳩򮌃󯿳𔯨󹨬񌰚󡜽򲅡񋸀􂋫󭺻􊏘񚀘񍽜󎺾𸄊𫹀񚗓󆖻󱎧󝊞󍫾򳲽󚸱񋸻򔶳󶞔񼏇򮪹񍄰񝌾𑲻󋺟򅩳󳷖򅏝󎯦񎆓򠄾𓂩󫴡򩈛󪿌𭏡󃥹󌑏򋮾𱑮􋸣񶡃󷷂򥏛򷃟󍌺򉌽󤋌񫹂󛁫󳃄򋯌󴆗󎰞󣂽񆒷󻳇򄲻󨊬򄯙󡴫󍁶򤦾񄒖𫵤󦼻󮤾𹎜𖋈񎜼󭬻򝙊򓲴󩟻󾠊򜯬򾘤񎠺𗨽𒰭𫬓񤞓󻒒󆏦򳵋󍣀𕼾򫙙󋺩󽀓󥍛𔏤𰵺󍙪􁘿𼐝򻶼󂿣󣸴򐯧򴏌񎖿򃞽􆍝𣼝􃄣󹎧󯏰󁔐񎩝𓾾󪬴񳵄𬵛󶍝򑏢𽼡񍓊򨒺𭄱𓶅򫎓󢦯򤏐𶷈󎢋𢴾򞃋񫵐򴋃󵻟𯏠󫤲񎄷򎈾🆗򻳑򵔋󳽮򛎺𚥅񎤼󨞽󹅀􋸁񣧻󷲮򀏯񟊣񎊅񚾾𽧆𻹢󠀳󪼚񓯧󪇵񎠙񣪾򚀯𣳎򪐳󩌊񕏱򾯖񎀯򳸽򻩼􃺹󶟓󪽼󚎹󘫓󌽧𾀼񧯯򣶪𗞋󳫄􋏅򶙲񋎚򥪽󹍌򋷇𖘳󝕃򶏐򋓯󍲭𖞾񂟌󻹑󆱻󶷤𤯏󧆗񎀬򞬾򑰦򳴔򑁃󬄦󎏠򺀑񎁡𹲽򢛷󋴲𚵫󽖫󆏎񃙥񍲎򉦽󍻿񋷌󜀓󨋟󓏣🂳󌾠򾄾񱄿󳲲򜐫󬖾󐏞񅳽󍍧򍊽񅳧񃷥񪌛󮷟򑯥􊪳󍫔򗮾򝂥򳸁𘐓󕎮񆎾􃥔󎝞𼘼􍔺􋰊򃄻󠌙򋏏򲁖񍕢𝔼񥠂𻶶񨌓󴻟󈏡󫕔񍨭򳒽󠬝񻲽􏞳󲒈񏯕񙮤񎅎񔮾𞞻󛵊񣬋󟤥򟏍򄟮󍄲񃾼󥏚󣲸񬅋󕌀񯯚󤻚󍺉񚼾񑴷񛲘􀒛󜻢򿏕񐝶󌝴􎺽񞬖񣷣򏅻󜆁򥯞򴏂󍨳򹜽𚂝󛵸򑲻󢙣򄯘󵞸񊽔𶒾񊟮𳱸򚜫󭸟󈯦󹴬񍇖𔼻򎢾𛶓􌎻󸌋򱏛􀤕󎪄򯔽򆵄򫦕񛓳󚈋􊏟󔾨󌒢𤜻񊞅􋰆򎃻󛅑񹯝򱐗񌴀󓊾𹽂񫱒󫺓󢹨𣏋񹑍󍤎򡞽򧌩񓶽󌢋󬵊󍯚𵩉󎒖򙸽񦻑󻸄񾩫󯮔񧯎󇉏󍨄𢾽𑉯񻺌񎿳󨥪񚯕󖀳󌰲򨾽󇉕󣶖򶱣󰟄񴎸􃍉󍶺򿔽򧭌󃵸𲈃󋘭񉏝򧭛󋗳񋰼򦾅򓰂򊐓󨣱񑎩򋮫󌨲𫄽󑱞󣵐񪎫󱕍򮯎񴼜񌯥󵎽􇸵􋳺𰲣󭚤􇏚𦥈񍯫𜔽𣗠񻵮񮙻󬱔􀏖󯒖񌪋􇾼󥋖􃴿𔳣󬈞𚯡򐪴󍓢򹜽򰙿𫴯󠾣󱐙򋯖򡢳񌌔􈜽񏂮󳶾􎤓󓢄񍯝񌇂񌿬򪖼񙶥񓶟􀏣󪊿򯯟򘲗󎉅񕰾𤼜򫬢񜮃󛕋򪯠𣧲񍎡𖒽𵟇󻷦񻷣󠸴񮏄𡞯󎄤󺚾򴕁򓯵󼺣󰗶𺏍󬓾󌸎𪺽􂽎񻹛󿈃󕁞񿏚󇒩񍼞󯶽𮸟񻶾򻰋󱁙𪏕𦀿󍜨񝶽󋵇񳰅󢢛󄠴򬯜󿳠󎍧񼠽񨾤򫺄𒔳󥷻򮮅󕌽񋽸􈶾𹈻󫶄񭐻󱺨򀯧򛩧󍸭򰎽񽥩򃵅򴞳󠈉񔏚𪯟󍶧򯾽񈴖𣴙󢾫󼔛󪯝𛚝󎂍𲔽󟅱򳸋􀝃󚒕󟎹󪎙󌭒󲮽󂔑󋸔񋋃󯙪񹯖󨜚񌎣𷺽𿵇󫸸񚆳󩦒򞏒󟷶񎏌񯞼򲆀򃲮󙺳󟒤󄏚򬤩󍗲􋮺򠧊򣫴𧶛󩛈򑏙􀝸󎛴񚄼򽧲󃳓𷓻󧱂󼯔𦷚񎈊򰼾񃺭𓲻񦃓󪍇򅮹𰿿󍉕򵬼򝇖򣶯𵧫󨟶􏏙򫉊󌄟񂮼󇋇񋵟󘥳󪻬􌯌񾴏񍽮񭔽􎪌򛸋񧹳󵎝񮏜񊵧񌸖򉂼󯖢󳵔𼱣󷭶𰏛񴸉񌽜񀸽󚯓󳵏򉸓󮁷񠏆󹞡񌫵񖬽򟍗񫶴򎋣󑃟𺯋񟂴񍿧󈈽񽸇󃮟𑥳򧎡󒯔񒺄񍶰򤜽󿛖񣶴𵳃򡛣󃏄󲬑󍄄񓈼󬟔񣴅򯈳󠪩𕏙񅋇񌇉񈐼񙻃򫹞𔲳󩶎򴏌󩵚󍚩򻖼򧔒󳴞򦇃󧭂𨯇񅝜񎁙󌄼􊑠󓶢񾞃󢉨􇏋𧀖񍧰򢴽򟮝𓳏𘺳󈭽𬎿򍵻󌧤𿒾𣇨󻰝񿏫󏣚򩎲򨍌󌹀򶖼󲈣񫪂󽲻󄎃񊏄񥴒񎅉􉺽󑧜񃶰󵉋󢇘񔯌𠆲󍢰󈊽𽰙򣷸񚄛󒺬򁯒󗾎󊣴󢜻񆒥󓷀󏩛󠢚򫯓򼈡񊐌񩴾𣭏򛮂򼈋󨁿󰏤񛗞󎑍󯤽񼋿󃲼󵁋󒜪𿯈񔈿񍧶񍪽񚙚𻳩򹓫󔉾𝯃𰑍񍆸򶴻󤦕𛲬𠶋󫎦󏏋񉭅󍄛𢨼񃊘򻶀򒌋󔄨򔯉񼬦󍃊􌤻򭌚򫷓񂭣󬭻񸯂󭟻󍢐󯢽򱲵󳶀󏅫󩎒􎯋󙦂󋰴򉤼򖝪򳰠񲸋򫼥󺯑𦠕񍁮󶄽򡑺𫵤򏗣󧘷󣯝􌢥񍨈𔔼򗣡񃴟󭭋󩂀񑏙򳶣󎄫󾘾񃗉񋮶򇘣󦸼񹏈󪑨󍒡񊌼򬐱򃲳񉰳󌡙񢏡񻗱񍑛󱂽񏫰󳰏󎎃󒨡󢯐񌨲񍫴𡊻󋏥󫴭󱬳󖖍򩏒󅾋󌳣􃢼𵊣󃴍񅰛󪬯󲯛𕷦񌎟򽼽󽂹𻱙𔸣󑑈񘏓󔒙󋻁񁞻򳣒񛵸𛠋󪼖򊏡󒢝񎆞򩦽񦕋󳶧򧋣󉩸򐯎󏭗񍖷񠰽򚦗񣸶𼊻󙉆􍯍񖅰󍘛򊸼򤰊󻵶򽧋󱏽󞯣𧹉󍚭𺢾𢢻𣷓񔻛󙮀󴯠󰴜񊭰򳘽񲛫𣸨􏯻򽘃񥯘򰿡񍩣𕨽𖑠󃴼񵑋󭱃𾏡𺛱󎨋𱺽𔄉󫸢󕔳󡡆󕯦򟻹񎉛󒒾򙪅󫶧󴼫󤑇񱏊򫍯󎟋񺮽񽹝񻳕𤒋󢸺󽯥񏙟񎛬񳊻򯹂򫺂𢂓󪽦𦏜񄒾񎕫􂈼󇎸񻴄򩲃󯂝񘯚򓺙񍨲񘂼񞓓򛲴󯬋󸲌𢏖񞆾󎆒𣊽󢞭򛲶򚩛󳟣򺏑𓋆󍩌򶚾𙵪󛵮򔶃󣓓񧏘󸡶󍘅󲌼𖾯񳶰󢨻󩿵򑯑񕑮󍶴𡢻𫿹𓴣񿘃󨌟𾏍򰦈󌙐󒺿𚫟󃴺󛟳󜛷򅏗󷇶񋫠񣰽򖖝󛴔򥦋󡊓񴎿🯎񍏀򶮻򥝤􃶴󴯫󥁿􏏓𸋳񌌁򌄽󔄜󛼗􃬣󭈳򤯉󉀥񍻏󎈽񞟉񃴱𡖣󦟏򘏑񅗤󌧝󆼼󒕒𛲒񙣳󜳯󯏉𩤢񋯠񏰽򠞮򋶈𵘣󤴆񍯤󒶼񌩧󯼺󆞎񫰯󫀣󩊍𸯁򈁐񊨲􉈽򀌰񓲤𫝻󓟺𤏚􆹪񍫿񌴽𙳕򳳗󺮓󗡒򌯉𑻷񍈎򺬼􍇃󫴔󸂛󘴼񈎽򴝓񎋸󁮼򨝙񃬳𯝳󐿆񋏔􍓙󌬣򍢻󌓜󣯳񮊣󞪇򲯚񇸱󍼪󃐼𷋴񛲊𢲓󏚙򁯊𻮗񌯳񝈽񊒎􋴶񘞃󄫸􀏎򮴯񋮡򚜼󎏸󣰘񢨋󦤅󾮲򌌇񍣋񺮾񒓷𣴉𸬳󖤰𷏏𝹴񋇱񤐹򱛊򣰍󼏫󣍜򐯕񋏥񌡳򦖼􈼼򣭽𥪳󩅛𱯋󬾏󌘥򐖽񼕤򓴱󁷳󧌥򮏁􄧏󍆚񍖼򙍱򓲲󳮻󒁌􏎜󔖸񍆓󊦽𪬑󣴈󻐃󘷶󺯊񊲯󌻃󐪼񫟶򳰦􂅫󣦚򴎸򻧺󌹖񿚼􌈘񋱦񛪻󝩤𰏟񼮴󌱵򍺼󴝟󋲙󦘻򽜾𗏇򒚕󍳔􉦽򜌇𫲕󹘫󬪆򛯛𾱶񍠥򉠾𗭡󋴼򱩳󪣒𺯓󽇆󌢣񫒾𩤽𳸎򰤃󱦢򀏔𗥐󍽪򎼽񝲚񓶹󺶋󣩇󞯉񄢡󍙧񲊼󋃉󫴷񊦣󦢹􁏏񰚗󍈹󼚽򃧝󳵥󥁃󯻊𡏙􁪐񍗎󯂾𤦴𻵝𚃫󠬛󠏖򯏔񎇡򨮽󻞈򋶡򉨋󐺠򓏇𠾮񍈟󟚽򹻣󳸡􆙫󮽺񿯠򴌜񍚊򣼽𿅱򣳱񊰳󝌃󁯉򄌧񍈓򽮾𛯇󣲐񈉫󅔩򉏡󦰞񌀓򚜾񇐀󋲼󅯫󲉟🏟򻺖񍲤󙠽񧴡󣳚򯂓󴿛򆏟󐙾񎇩󳘾񅩽󓹑򜘳󲤛񔏪𑇻񎐇𥠽󏄠򻸬񃏓󥃬񫏤󒥱󍷼󦼾𲄴𓸱򢱫󯡚񑯠񭵔󎈄򃜾򟻍򓷛􍙋󳭏񃏕󲿽񌤑񈰽􏟷򃯮𳀣󫎄󨏚򓿜󍳛򸠾򝊡󳻉󫣫󪣷󔮸񿆮󍖭𳒽򹣥𳸸񉙣󮅋󋯗󠾘񌄣򑬾􉙴񛸛򄎛󯮿񠯚󭵘񍺯򠸾񞎜𣹞􀮓󸹄񠏪􊖽󎑬򣜼󲃶𳶐񱴳󹶬󹏨򐂐󍾥󪴿𝢂񓷞򧶓󯿯𡏍𮟻󌶣󨌽򟯻񋷜򪀣󣰙󏏃򟎋󎊅󢶽󕞪񃺆󍙃󾁁񝏥𷛋񎪇􂰾򞟟򃻍𭉻􅵦񓏕񒎲񎣥񐼽򜫂򃶻񉉳󵣤󞯰򚷊󋩂񃐾𵶐󣶞򳿳󑮖򩏖􃷂󍉤򗼽򔝮򻽴񛯋󼔋𒏭󜗜񋒒󩠾𴬝򃹀񄮃󲜩󛯡񽹗񎷌􏜾𩻩𓺈󥦻󝢷􄯢򙵌󍠤򊴼󴮷󫵥󷩻󦭸񺯞񷛢񎊩򪞾񠒜򻷔􌆫󥔑𓯢񵔤󍟞򩼾󊬢򋰟󊨓󰝬񩏔񍹔󍝥򹈽򓬴򳸼񈃛󘷵􁏪󥀔񍜣𗺾񰑛񋸇􋥫󪲺񸯝񕑱񌫨𡘼󊹼𻶞򱔫󥥪󄏕򪅏󍶄𩼽󼡷񓳇򑊣󱠦𡏦𲉄񎔗򦠾򓛞򋶍񑖫󐐮񜏢򘵒񍝡󄤾򈁹𳸏򜽋󹖴󥏤𡴐񎙪񾆽󥌆􋶔񟛳󡶆񳏗𠉷󍣻񗖾񶬐𛹥𭅣󵦦򁏞􁅱񎁆󻀾򺉨𳶶񆶻󪁃򴏦򃢓񎜁􇸾򚢂􃭬𙩫􀔖𪯯񤸰󎿌򩞿𖰽򋼒𛡋􃻃󜯞󾯖󎗊󒒾󲟵򫵌󳉻󿭊񅯕򥺼񏂇𚖾򣎄𻷜򕇫󩱊􏏒𖻗󍦢󜬽򰩺񫸒󈥓􀜬񴯤񇠿󎘴򮆿𕼐𛺍􉍫󾼐񳯱𬚺󋣯𒆾򱽥񫺲󟠫􀝺򬯙󻬓񍩳񘐽󸖌󳸝𷍓󈵽񁏢󑤤񎆚𳔾񹳞򋶨󜥣󧜿𥯟𯏣񍀎𡎼􏜰𓸸󫄃󫫂󉏘񹸜󌺎򺞽񢳅򃲨𠓳󸱁򝯝񁱥񊷾񮪽󬃮񫴸񅔋󬞦񢯖񪫰񎃩񅈼󸩫󛸖񟥃󳅢񄯒򴑓󍥳𢶽󻴢𛶬򃲛󢬾񗯚󃋚󎔄񫢾𶭜񫸡􀐓󫴏򣏓򑓓󎌐򥞾𞸄􋷩􊑃󷢏񻏪񍂱񎂣򎐼񐖙𻶖񖇋󩕁🯑򳬌󍅯󥌾񴙰򣶢󥉋󣀲󉯚򶉠󍖼󠮽򘾺򣱥񮐫򺘣񬯅𞟪󎄱󼊾񟹿񫹰󚁻󝱒󓯲񍧑󏆒󮲾󩮻𻼏𽇋􂥼󷯲򗈰󎕠񳒽󁘿󫻲򫃳󟰘𐯰񯊯󎘧򜼿𺿯󫻝򛙻󡃦򻯌󷩕󍝀󂚽򢞩󓷗􉾻󷾢񷏰򘢔񎣣򱲿𦯲򫽃񡸛󹈨򪯰򷘌󏄶󞂺𧖰󻻫󙘋󾂉󲯮𠓒񌑵򴈾򌏃󣶬񿱓󷎴𹏣񕰸񎌛񖜾𡯂򫶦񅍳󴏋􌏥񋌠񍣛􆬽򿸢񫰃𡠻󳂺󙏡𓝖񍄅𛮼󒗢򓴕󬊋󮾻󸏡𥻷󍌒􀎽򔅴𛱠𲜓󱊉񀏨󎉁񍢽򿬾񅙌􃶝򑙛󦼟񃏣򘡣񎊯𻰽򌾜򃯤𛲣󷇁𥏗򞕟񋑲󂘾򮩷󣺛󡘣󻃆𲯳𘬠󍆝󎜾񌧎𛷔󱝓󭇤󎯡𮓬󌦒󭰽󆪐񻼞򕾫󢲰𯏛𫍚񍢰򰦼􌥜򋶟􄍫󴟗񀯰󄵄󎖙𭼽𭻫󳷕򀀳󰱱𳏌𦔥񌢽񴜽󳵹󃹭󁺣󳎔񀮰𦮯󍼌񘪾𜖥񛹃𯌋󲪂򫯥񂠒󌗖򦬾𓑰󋸴𬥫󞷓􉯠񋞍󎢈󕪽󕯼񃻆󷞻󑤥򐯚򏵦󎀴󎺻񦑒񋸉󌦋󸾟򿯈󠹡񎝦𡾽󲦎򫶞󬚫󭪢󙯉􉒅󌲺񲞽񛃇򻷗񎪋󪅣򋯜񴲾󎑌󝞼󕉗򣺇󩸣󴱐󀏞󠓓񎠈􋠾򲩰𳺅󆪃󱷆󨏫񠐏񎃬򦄼󈤩𓺬􅆓󺶬𮯨򱭃񎕝񁴾󬶬󳮥񃶣󉷕񡏖񥋙񍴤𧖽򐀫񻻱񟒃󩄲򭏩󯵏񎳮񨬽񓯬󣺆𑁃󮍆󄏜𫻉񎓣𭀾􄩮񣲗󩸛󮡄󶏩񒃌񎈗󀤾󗘎󃺋񡭳󹈜󪏱򒖲񍾁򁔾𵚃񓹇𝦫󙚎򕏪𸵘񎬫𣖾󛱵󃺡򵜃󶎉𥏍򗴑󎇛𞰽򟻡󳺍񶌣󫁄󔯯󌨟󎅞񸐾񹭰󳺠𑙃󫮥򦏣󶼩񎒸򪦽񡊛񃺰󚩣󿅲򼏞󃚜󍖜򇠽񛸋𛸋𹝓󛛡􄏃𜶃󌮰􅢹󫪆󻽝񫫻󪏚󯏡𑠰󌢒󲨽󥲔򫯽󛚃󬜒񿯗򕉰󏂡򶞽򽞓󋴸񌘳󝁚󩯠򜶮󍡩󦊽𜆟󛹝󛒳󴍑񛏨𿌊񋠹񶠽򜴐𻶱񝏻󱸲򄯈𥳣񍌭򓰾𹖸􋵁󈲣󞧉󢏑𿤒񎏑𭀼򡌨񻵢󻖳󦕱񁏠񏪙񍂙󸠽򞻗򳴐񾋣󥲽󂏗񺑟󌵤񻔾𵢋񣳆򲙋󞩩􇎺󇀹󍛇󣜾𱤩򣴴񫥋󶚳񩏛𮴈񍑠􇊻񚉔𳶬򀞣󵏳𨏆񩱚󎈝򑺽󆸠񣷷򬶃󥦃𶯚򊦌񎞼񶄾񟂘񓷥𣌃󱍐񔏫󽩕񎩷𯲾򪐸𣺺񼠓󴕾򼯠񷄢񎻨򥀾򱦈򛸰􏘃󰙛󷏱󺨤󌯆𳚽𦽝󋷲󡚃󹻢񑏞񚓋󎸆𫒻𻡗򳻹󝹓󼞅󵏧񖠟񎤋􄴾𔶹􃲭񢵣󽓍𮏧􀩊񎥰𓘽򚶷𛺆󮨻󸆩󂯩𪚗󎬷񃦾򀭠񫺬𥠳󿝋􃏒󓉘󎦇񰶾𶯮𻻛󡥛󫽳򐏲𸪼󎦇󲰾󠘍򛷔򡜫󯥄𤯝񐬍񎺅򂊾񂼳󓼱񈍳󾜮􊯤󌘴󍭟󪎾񒥰󛺡񎚻󶦠򠯙󰊁󎥠񛶽􁈀􋻏򫩫󨽦􂯘󷖍󍺇񵄽􃕟򃷗󚵳󬖥󫏙󆎉󎞣򐶼񫲫񋲿򀀫󨚝񒯈󁢪󍹾򕨾񦾿󃷂򮵫􀱩񴏆򍪻󍯧򘾽򉿼󋼸񖇣󘌌񤏨𠖦󍳙񱨽󀆦򃵑𤌃󧍆񆯚󬙇񍅷񸾽򈨃󛱟񞬣󒵈򖏛𾧤󍿴󌘽󞽰󳴄󸴣󒱴񺯐򅻍󌩾򋜻􆹮񫼄𬅫󲶢򤏘󡘱󎅍򴀼󣆏򻸒񏛓󗴶񕏙􂄄󎼟񢄼󪎺򻳸򻍳󧮃𢯡񴐒󎅖𚐾񳴜񛺁󇘻󑹮򇯠򍆍󍣞򭮽󂘣𳭨󢕣󥦜񯯢󪝄󍷡򛌽􈄻𛮌򨩛󩆷񐯁𽴦񎁩􊲽򁇅󋸐񌓛󬿕𩯊񄕀񎃾񝬽򹃴񋵾􌚣󫱼𗏏󻪿񎪀󏘽񨮧󓷕𑧃󤗔𕯛񩳯񍖀󦈾𰡪񣶄񹚃󹎊񮯙𔰠񎄳𝬽񤅆򃷻򒵳󛻟򜏒򂹪񍑗򡂽򵂓𫴮񮭓󪤰񦯆󀟵󏖜􎚿𦭭𫼟󶆻􆛄󕯱𷢺󏚟񶎽򹞣򫵌򃵋􃧉󯏈󆎶󏒮򁂾𰠫񃼍򆎋􀋶𑯐򳽄󌠶􊮽򫇞󛴿𡏣󴞘񆯁򂰃񎲟򥴾𳡚򻻔󠢋󹱵񌯰􇶩󏕤􌺾􆈸󓷳𵑻􀐔񮯮󖖂󏏫򱎽𪚬񻺋𬻛󺎟󑯦󹙙󍠫񂪾򔛤󛸗񊷫󛮁򳯱󠐈󍬆򑞽򊢙񻸟񩒋󳋧򰏯񓘀񌮴򞖿𬵽񫸰􃧳󠻊󾯡󫎶󍸏񃀽􏱦𣷄􂶻󱮫􎯰𦃅󍔊񅖾񋒺񫸕𸘋󲴥򥯖񦢖󎴄󶮾񅜏򋹝􌞃󘟥󸯂񓀏󎭟󪦽񈥸򃸊򂍋󰍒򶏥󊽩󎓇񟮽򚙆󃸐򔣻󫦙񃏦󪖴񎁄󠄾񉪫񣷹􈋻󾑭񠏓򬔘񍪐𵊽󢸮􋻗򌢣󶮃󌯱򋞠񍈥𗜾򧠿񣺵񰥫󬃳񡏟񇳮񍯟򘆼򒪽񣶮򄺳󷖈󤯁򢵸󍼟񁘾𚝰􃶌󤎻󳞦𦏤򄼑񋨫򟬽󛷴򳺪󻒻󭩌񊏣󿂑󍫓򛌽󳕀󫵽𼆃󱦒񯏏󡿑񍗲𣜽𻘳󋷎򻚫󱤊򾯪󾿶񍖯񡼾񛆸񻷗񇥳󱖬򅏣򨤃񍫬񞪻򚄷𛳁񒤛󫹄𜏚񺺮񍆜򳢽򈵡򫷏򇀣󴄳𞏢򏯁񎅊󫀽򰯿񃸈󫓣󴆨񽮩񕸊񍾺🸽󧟪򫲁𴺃󭢦񎏖󱓌񍸊򦴽󚪹򣹄񁤓󐒱𿮻󼃬񍏋򊈽󙸰󋶎󸮣󨨭󊏑򍊑񍠋𿄾𺄮󣶫󆏣󳲈󨏢􃋐񍖂󢴾𛢤񓸋󋋣󷋃򠏚󮙼񍅃򘰽񊣗󛳔񽯳󯻘񿯝񳋺󍡒󒺿񠷑𫳹򗜳󢔒񡯙𾜂󍪏𷊽񉇝򳺪󳟣󯡘񵯰󱊨󍣾񈈽𚣁񋶽򝏛󸠘񵏚򛗟󌎄򎆿𥔴񫴫󶡳󟴠􋏌𚉴񌧅𵆽򠷲𛵇򜕣󪍙𜯣򾽘󍂟񟨽񂙠𫺨󃶫󻔦󦯡񎃾󎰛󲦾򰊁񻻒󬮃󩳮򻯡𑤔󎕲򛎽򮷫𛻿򝴋󳽣򼏦𘭗󎧕򹊼򚭝񋵠񸝳󣉍򱯔󱦬񎣔𥦽󉅆򣺌𳛣󸻹󲯱񒖂󏀇򭺾򦇄𛺍󇔋󮜢񿏜񇍘󍰆򫶾򝘟񫻜𾻳󞰞𭏣󙚣񎄹񥨾򗊕񓸞󨳃󰝡𔏦󪏥񎃑𮞻򣴑󓷱𹊻󪲿񶏦񞮆񍿋󦚾򇃅񓶛񁼓󸔼򃏓򒺡󌋘򷘼򽧲󻹋𙈛󰚥򷯧򃷼󎛇񆀾񤱺񛱤񴦳󱭄󟏨󴦀񌧮򩖽𐠲򳷑򺿣󲇠񈏤􂯈󍩴򴈽򸬆󃴠𶺓󮃤𖏈𠧕񎉪񩮼򌄝񋸦𮰓󲢉񮏑񲁝󎁊𛬾񀏒򣸪􇕋󢙬󄏘󊈮񎲚𼚾𣂂򫶗񔌃󨱪񦏕󺪨񍞊󝮻񢭭򳶱󹓣󔉵𓏚򹣑񌸶񯸽񯴲򃵴򘇻󦏀󶏣򆢜񎅵񊈽򶹲𫸕򧮓󹺌󧏪񦆪󊯼𓴾򖛨𳲧񪐃󸅪󮏕󀄺񎌋󾚽򙾓񋶒􄱳󸅱󎏬򱴽񍥄򟤾𪀬𳼜򢀓󢩮򋯡񜨍󍦒󗆾񢴹𓺞𚯫󼤲񮯭𵆠񎱚󠠿𝇯򳸺򖽃󶿽𨯘𴊂񌨞󞄾񯂓𳹢𽵣󪯲𳯛񴸀񍠖󀜽󏴯򓶻񗶫󤋓󟏞򏼍񍥝򭚾𺥒񓹅򰻋󞝘񊯜񿮒񎠚񮄽򺐧󳶱񕇓󞂗󇯯񴟎󍥨򇖽󝯌򻸓𒳻󶘽񀯜𔋟󎀒󞌾𼲩󃳞􏍻󧥤񄏡𻑀񎖰򹤽󂿴򻶬񶉓󲧂󤏞򞱫񍸠񜶼󟧞󓼊󣞳󾖘𡏧񟊅񏀑𱜾󈡹󓻍򂈓􂌣󢏮𛞛񎠣󫺽󴊍񳻏󄆳󼖬𒯰򻃇񎐝򏂾򃘛󛷼𜍳󫾢򉏔񁼽󎠄񱪻󱃯󋼘񒢫􃭶񎏯󔒃񏃱𧬾򦝣񣻉񂃓󲆄񰯛􄃿񏁴󟔾󱚋󳺖񱪣󣧝􆯂􌋘󎊷򊐾񇘮򛸄􅄓󪧻񽏓󳙡񎉸򋈽󥝍𻷃󦨣󣃠񵯎񸛵񎝽򓸽񵉧񣸟񪡫󭖰󶏊񫅕񉂱𷦽򳈙󃬾򪈃󳄴򠯲򖔗񎌼󷰾򄿌򋷿򂼃󯖲󳎷񣟙󍓧􇨽񷉥𻵦򶇻󭠍󳏗񖛜񌒲󤰾𖮔𻷜󺝃򩩏񽏜𫤓񍃓񜄼񙋘𣶅򘬃󞙿򰏠󃺀󍫼񩲼򀔷򓸆􎼣󩿳𴏜񇒁񍿦󐾽򓡴􋶦򛅫󬘿򧏧󔌔񎀪򵦽􋰁󋸢񽏓󝯈򯏔򧦮񍰐򐘾񆩲󳷇򏶫󱪡񍯈񏶔󍀔򰲽𳸃򣩾𲥫󩘪󰯛򉫓󍮹񤰽󷡀񃲈󲷻󱀵򕯋񧵨󍬡𿲽򴫯󻶷򂫫󕯣򘯚򥵡񎄷󝄻󜾸򻺮񫼋󫤔񴏛񑄁󍫯򒲿񤀐􋸉򖑳󳵎񣯩𺞰񉬘񐮾𐾍𓴮񙉛󋐬󸏒􁆪󍴯󻀽𙡷𫲷󉺛󚺑򋯠󿲁񌼐󔊽𤺩󻷦󝙫󣄛🏚񩵈񍈞𿂿𧷞򛸝󧏻󙩇򠯖􉉂󍤡򺄽򿬸񃹸󇕳󦁉񫯸񇽹󍳬󻾽񓼩򛷒񾇋󚯭𲏚򭅸󍙗񒾽􅏶󋵁󜢫󣐮󨯘󵵱󎎀󠠽𬉔𓴝񊾻󱮨􎏛󮞇󍢞񜂽󞭯򋻿󆉛󻥀𰯠𓼐󎼬򨦾󸊴󋻅򻻓󱹠򣯕򔬻󎘉𾨽򴚽򻼓𳵳󩎂󒏩󿱊󎧛󜖽򾍏𻸎󶈣󦂀򪏜𗔪񎩙𕈽󆓧񃺃󭧳󾛒򩯯𝘵󎸛򕶾򕏓𛺥󧱻󼬼񦯠𠚈󎫸񊪽􉑕󋻳񩯋󫪬򈯫򇏓󏉾򊆿𚱡𻻸򨼻􀵙򁯳񅸏󍠑򊼼􇂁񋼦𧘫󭵴򌯱𣢎󍱡𞤾򡕘񛺔񄠳󮎆񖯒𑃌󍕆񵪽𑵌򳻴􃭫󶨈񑏡񣘔񎦒񃮿𡳎󫽫󸽋􁽿󴯴񱁬󏃆𻺽򣵺򻽓񢞻󶖂􋯰𗹚񌚑񥚾󇧶󻹨򰚋󩈋󞯬󐥰󎨘󈎾􁙽󃮷񅗃󴳸񨯫񭕮󍭿򠦾򞿁񻶧󇞃󸤒􊯨򲵳񍪐򫖼󛬶򳶊󷷣󢸪񁏩󆤙񍭸񍬾󊷢󃺤񺒫󺼖򭯲𷈏󎊏񿆿𚃄񛻵󦃻󫚓񀯣󓺊󎅏𻦿𛖯񳶰񚿓󲶳󈯢򗥚񍣤𯄽񳷍𳷤񸤃󷕂𿯓􇁮񌪠𥠼򖗥𛸄򪒃󴟧񌏐󁹒󋍬򣘾񎽬𫮬򁒫󠉞𸎴󤃿󍣪󱒽󴸝񓹌􋶋󳩄򧯚𐐈񍾴𚠾򼾏񳸂𽭓󵼍񒎰󙝟󌋾񏔽򟵢󳺀􏞻󤳶𿏈񈅳񍵀򉚽𪿼󣴦򊁣󳙱򁏝𹫧񎛏𿤼򐒔񣸨񝢣󳄻򖯐򌶽񎦊󱘽󄞟𛸙𭣳󴘤󭏨󁣷󍻇𫠽򚻋򳴈򨄣󻴬񅏔򤧥󎳤򦚾󫏘򫳇򤅓󰽗󣯎🋗񍰚򞼾𞉓𳶋򒚓󵄏𖏥񗩭񎠻󡈽󖑭󫻜񥳋󸴃񪯬򈓒󎴇𢦾򯕗𫼗􁩳󾗃𜯪򠴸󏀿󧊾𡃳󛼅񒡻󷜖򴏮񎌞󎧾񃎽򭌵񳶡󰌻󯛩󉏕󰜳񎯍򝨺򁤫񳻻򾲓􄊦􈯮𰁭󎸺𝚾󒶟󛻺񡊻󹌺󋏗􃈂󎠏󬚾𾾛󛼣򚾛󮯴򩏯󢠊񎪬𔸾򺏶𣸞𰓳󽻠𕏮󬔝񎁚󦈾񩒟񃷂􍛋󩔑񏏛򑡧񎚰𕂾󅝤󃷾򎪓󛁳򯏕𲙢󌭫󶪽񳗥𓺳󄓓󰨯򅯴𜣡񍖩󒘾󊞔񃼂񜃓󰻎񱏓񻐯񎓐𘸽񥺛𳻏󊨃􁐙񈏙􀏼󍟓򅠽򜷤򣷺򣒫󋭳򤯀𯰣󍂾𼜽򋚨𣶳򛏋󓈰񅯕􏴸񍠓󢲽񘟷񳷾󐲻󥄶𞯖𖟮󍔊򖶼󛣡񃩕񉐋󫎂􌯂񕈫󍖚𹰽򄭐󃲆򴒳󘦔𦏙􄴋󋃛󄦽񐗋󓰉򭯛󡾥􉏐񸾋󍘨񖦼󽪞򓴽󛟋󾶫󜯫󁧌󎔒򵂿𞢂򋼝󏳋󼏆󝯏􃪐񍅎󩊾񐻳񣶌򽕋󿻷𐯥󁣌񎧅󸆾񏢷󣷆񄠻󰟡򣯚򘜑󍬩򭐾򴶸򫷯򇮃󹺡󔏏񊯳󏄈񴆿𜂨𛺥󇟛󾊢򟯯򤣶󍢵󖆾󷶮𛺣񨘛󿯃򏯅𙬹󎟈󌆾𼫼𻹄񱶋󳂶򘯥񨀾󎫞񸎽򰾏𻺜󈹫󺗔󖯔𛲹󎱇񳎾𽙴򓽊񾺋󰄦𖯌𝒹󍹼𒴼򮮔󋸙򹯛󾸁򈯔󮵹񏔚򻄾󽘅𛻳󧫋󸳹񕯡򱇞󎂸򸶾𙊼򛷭𮻋󵈪񽯥􍓌󎷩򭤼񞁽𛸧󈅫󰡴󅯠񂬴󍠑򧐽𩜺񫸨񓢳󴐿𪏑򠝶󎇢󓦽򛺇􋶫򠯻󳹻򵏬𯰂񌒚񁬾򮠂󓵁񇘫󰴏󲏐󙡧񎕞򭴼󟒩􃺕򥁓󧢯򩯝󺝈󌾽񑂾𖱟􋷒񇘣󥭳𮏒򶪊󎋎𫺽򩵐󋵘󥅫󮉲򩏎󉮉񍋏򼬽򳒀񓷱򟮳󤁩񍏓􀀛󍦉򇦼𠱶𣶋𒮋󑞆𲯕𛎛󍗂񆌾򓃚񻴷񸕫󵐲󯯢񥭒󋀶򜶻􇞇򛴴񺅛󡳿󌏦𱽧󎃆񃚽񞧓󋷼򜢳󡡘񣯖𐐰󍧺󨄼񤵂󣸊󗷻󭆻񋏟񸱼󍸙𴬾򚜋񣻱󨇣󸪊󗏤𴲿񎱀󹔾򪡲򓽁󻉣󵥿񨏦𑪡󍸥󁀾󁋊򣺉𕺛􀬖𨏨򴚟񎖁򋂽񿥜󓷌􂾻󱨭𛯡󎰫󎂧𓦿𛄇􋹃򟿃󰁝񯏤񭊋񎠞􌈾󍽜󳺍񽬓󠇋󚏤񔵷񎣆񘜾񬄎𓶁𻸣󶗃񯏧􅂛񍲯𠸼򇻞񓺈󵰣󵆽񀯖􍖚񎐌񯤾񹴕􋶋򫉳󳝶񌏟󓃂񋎬𤀾𪠥󃴾򋴓󠽦򨏚􊹷󍟒􉞿𥇹򛹡󢇋󳿺򖯠񋪺񌂜󯨻򇞏𳫅򪄣󨓘󶏜󩾜󌛗򞸾򪹈󃸹󧡃󫔫󂏞񓛫񋽖񖬽򿦨𛵿󯌓󹘉󰏧񢒱񌜝󊰽񳼬󻴻𷕳󨔄𤯁𓚳񍿅򉘾𳲊𛹢󤕃󭝜󪏒򴧴񌽊򾰽򫒃󋶦񀌣󲓨򑏖􎵭󎗠򲲽򈣠򳹕񟤓󸑇񶏟𑲄񍺵򦼽򻩈󳭀򮴳󤒳󩏩𳤮񎞌񙢽󀲐񃸻󆵳󸍏򧏠񝑾񎄤񿀾򣓍򣻛򃩳󬢾񪏨𝱱󋭞񣠼󹚨𣻭񿑳󶖹𘯯񬚇񍱂񅒽󪳏𓴩񱌛󫋵󧯓񎻔󎭷񯰽𔢽򻽾򘬫􇿬𔏰򛠐񎳃򎘾񕩻񃺂𚓣󩳦򽯈񢐉񏄽􇔾󏑩񃺒􏍣󝿶񼏚򧚁󎂬󾢾𢘆򫴇񁌛󣨻򌯏󘅗󎶠𾒾𭹪󻸐󯆋󢋙󽯝󚶹󍩓񵈾񣊜񛶠𩕛󺏆󓯇򻍛󍼞󧆽􁭽򻶚𦅳󉌗򈏧򲰕񍾞􈚾󓰯󛺆񗟛󴧅򟯢򀎩󎝃𿊼򬴣󋵠𶡣󰙖󶯤񋀖񌂒񓴽􆔟𳺛󥜓󷏥󍏦񥗃񎫸򗬾񞔾󻸔󣦣󥻃󽏣񜫺󎅯񺠾򛌛󃮜򙼛󽆷􅏣񤹵󎊬󆺽𫇎񋷧񯎋󮗎󺯪𔲜󍐇𛦾󪷁󫹣󛳣󶩜𚏣񇓄񍨬񿄾𩟈񓹇񋌓󞤜񦏨򋾀񎂙򠰾򢭅񫶏𮰳󸘠􏏨񴡰񎞃򚸽񖺵񣺂􅗃󸗡󸏁󟾤񍿮󵰾񝈸񛶄񀠳󰻰񣏌񕠶󎈢󱴾𫃹󻴚򞽛󮿬󸯝𗡁񌝽􄂾𻰌򛵿򌁻󡬡𛏒􈺀񍴌𦜽򯗩𣴢𪝳󵸻򠏥򷢍󍺮􄸾𡼢򣹠򰂃󷝅󯯒󔝒񋬠􌌽󖏙񳰈򬒛󰈲󔏢󭑡񍵂𛪾򬨐󃷈񢏛󪹻񌏀𫱛󍯅𦼽󷐉򣵐󺮓󱞖񵏠󡎎󌶪񋆽񱠟񳶁򖳣󺕥򅎴󯈋񌴌􍌾𫇞􋶖􉙛󵨔񻏠񗸉񍭡󶮼󐫣񣰝񙹛󓷿񞏝󡒳񍮭󑢽񪮄𣵮񔒃󰉫󩯍򬩮񎟽󒠾񣊳􃸓񜢣󣃴󢏞񉟬񎂷𕊽𫔼𳺈󀀓󬈱𮯠󧯠񎒞󒌽󙔫򫷋𼃫򼎽򜯜󁲧󍷢򄔾𰲀񛻉𤸫󨉑򌏦񣩥񎥩򰀾𑍭𓺃𝗣󯨁񵎣񢪧񎅹󼸾񹹬󳸃𪼃󅵐񦏘񦰌񍣘󾞾𛎀򳶾񬾃󣾾🏢𺘗󎮦񫮽󄅥񳸝󜮫󪨝򦏝񐛟󍸉񏄾𺕣󳴊򺲻󹇬󈏌󍷻󋛝򗌽񆰂𛸛򁪋󬷽򵏥𲱋󎈍񵎽񘮙񣲯򴿣󨞡󞯖򃅒񌴆񲐽򸀭񃷄򪦛󪰝󣏚􌿞󍥢񙶽𗰄򫺦򜑋󳊙򼯛񩓏󍼙󂦼򚼄򫻾񳩫󱰔񀏢􂆒󍬵󘨽񴚐𣸿񌬓󷐝󼯐񧟥󎲛𙖾𧊤񻶗󩨋󫛦𶏩񯨡񍾉񳲿󒇍񻼉󧚓󺈛򧏨󮿡񌫧򐞼񱩈򓯫鏹󯣣󃏞󜮸񍶿𢌽񔈛򋴃򮙣󤶱񶏠󾠐񎃍񵄾񀐆􃺈󏔃󬡞򶯙񂹲󍬇񘢽𣀑񓴳򢋳󄓅񀎳󛫀󎊕𭤼򳘆񻸀򊹻󯵠񝯓񯄃󎃾𶖾𪣺𓶢򅼛󩘊󪏗􋓷񍤞򴜽󮑺򣶆򋀻󚝰𼏜񐷈󍪔񈄽󔚦󓺓򆉃󵈖򔏘𻧂񎉊󺀽򯏫񳵧򪍃󧔢򵯐򾏻󌦕򢚼󶣺񣷲򞷳󫡱򓏔񡊚񎎁򠴽򢅕򣵟𧵣󫃛򎏨򋻎󎁼󯂽󷞑򃶂󀹃󨶨򲏦񆱸󎦍񯬽􎿳󃹮񙮳󲲎򠏠񯕏󌗪𘰽񹊟򻵼󚗛󩍲񴏞񄁹󋁹󥬼􎊳󳵪򾶃󰆔񣏟񶥢񍠁񾲽𿣴񓷨񠟣󰵐􃏝􂣧񍺓󑂼􆄶񃸉򼊳󥄧򧯒򀚖񎎓򴮾񛮆𣴻􁎫󰣄󼯠󫩖󍎥񳌽򦰹󻸛𨞋󩀟񳏞􇎭񎶑󤴾𠐕󃷔󹄣󰷰򸯟񻚊񌰥󎈾񊌐𓸊𘺻󩡚񫏜󴘔񎝌򔨾𖱥𣹄󥙓󵁬󬏣񧹩󎫈𒀽񠿮󃹇򥯛󫛄򍏪𻥾񍧙򾪾򤯠񫱜򵒫󴌱󥯏񹋢񍛦󌐼򤰏􋺭󐢋󠞧󔯥󉱶󍙾􌄾򆧄𣹃򉣃󲀍󿏧񊘩񎐿𤲼򒥱𳷍𪟃󵫼𱏫𣸟󍈾򑄽򫆸󳶎𘎃󴢞󹯙򖊋񍯥🨽𼭇󓸦񙸳󙚇𢯚񎞳󌳤󗀽𒂵򓷤󑺳򳒷󇏙󽒟񍌣􀊾𱸭𛸂򒙋󮲿񝏜𭞧񍳞񥾼򪇺􃶿򼅛󨠴󵯞򛗞󉉤򤾽𱴹𳸩󵊫󯩈򫯘󻽤񍍺𼦽򁼥򃱄񀟫󺓻𐯬𯕹󎕽񰪽򤬞񛼝𰙫󷿱񯯩񮐔񌠮񘒾󦟵񛶡􏴛󼭁񠏞񄚟󎬄񃮿𜙲𫺎󓋫󫮁񂯭񖽿󎂓𾾾󟅥򫴨񭗫󹄘񥯯򎧥󎠈򑚼򸽋򫼚򹳛􀫔򉯲񉲫񏈏𗆿𱾀􋼅󺩫􂬰񧏋򧏽󎟬񟮿񣩸󋻹𺭫󰽅񟯇󅜔񍗛񒘽󔚾񳶢򽾻󶇅𓯴󢶙󎰵𩞼𵵃򓲹𺳻󹈰񀯨􍚃񍱭󮸾󴂸󓼚𳱣􀾼񳏔򐅗󎎉񠎾񪊷􋶻󼮓󱴐󷯸󑦸󏦪򑮿򠞴񫼁򾹻󤃡𨮺񁤸񍑁󶚽򒏪񣷢󙥫󚹏󘯗򗗱񎆜񛦼󞴧񃶏򨤃󙮸𦯛񥷙󏈗𞖿𸷦􋼯񓑫󆠻􀏡󳂒󎣰񂜽𩱱􃸣񘛣􇱔񬏶򩰱񏗶𑠻󽔼𛺇񆜻􀑍🯩􅏯񎅥񅔼󰙉󋼫򘜋󿞴󈏋󇖢񍢹𔎿򲪽񻹨򡫋󝕀𜯩𚰷󎘌񕆾񛓂𣸍󇖫󺺩𧯱񔹵󏀤𘌽󻼼򻻂񯟻󸆶𘯤򦤦񍺀󘞽󰂎󓲦򸒣󯚰󛏒񳁏󎶷󷖾􈯷񻽀󄄛󦰥󙯟𸦵󎺾򍚾򂔆򛶄񻞛󾼠󪯬񀨛󏁠󹆽񧩯󛴸񡍣󱯊𤯜񥚧󎂜𱲽󩙾󃺭󁸳󩬍񭎿񐫳");
static double gate[4]={38,11,7,14};
struct Trained : SeedPolicy {
    double review(const Route&,const Motion&,const float*)const;
    alignas(32) float rh[36][64];
    std::uint64_t populated=0;
    double route(const Frame&s,const Route&r,const RouteRow &x,int slot){
        double prior=SeedPolicy{}.route(s,r,x,slot);
        return routeCore(x,slot,prior);
    }
    Route pick(const Frame&,Shortlist&);

    void prepareRoute(const RouteRow&x,double prior,float*y){
        std::copy_n(x.data(),66,y);
        y[66]=float(prior/60.);
        y[68]=x[0]*1.5f+x[46];y[69]=x[1]+x[47];
        float dx=1.5f-y[68];
        y[67]=std::sqrt(dx*dx+y[69]*y[69]);
        y[70]=x[36]*x[38]+x[37]*x[39];
        y[71]=std::min(x[48],x[51]);
        int k=std::clamp(int(x[45]*30.f+.5f),1,48);
        double dr=tab.drift[k], reach=tab.radius[k];
        auto v=[&](int i){return V{double(x[i]),double(x[i+1])};};
        auto center=[&](int i){return v(i)*4000.+v(i+2)*(400.*dr);};
        auto product=[](V a,V b){return a.x*b.x+a.y*b.y;};
        auto dir=[](V a){return a*(1./std::max(.001,norm(a)));};
        V q=v(46)*4000.,goal={6000.*(1.-x[0]),-4000.*x[1]},g=goal-q;
        int w=x[38]>.5f?4:9;
        V c=center(w),b=center(13-w),a=center(14),d=center(19),r=q-c,vel=v(w+2);
        auto nearest=[&](V t){return std::min(norm(t-a),norm(t-d));};
        auto margin=[&](V t){
            V delta=t-q;double inv=1./std::max(1.,sq(delta));
            auto lane=[&](V e){return norm(q+delta*clip(product(e-q,delta)*inv,0.,1.)-e);};
            return std::min(lane(a),lane(d));
        };
        V toGoal=dir(g),toCatch=dir(r),launch=v(40);
        int i=72;
        auto put=[&](double f){y[i++]=float(f);};
        put((nearest(q)-reach-500.)/500.);put((nearest(b)-reach-500.)/750.);
        put((norm(r)-reach-500.)/250.);put(norm(r)/2000.);put(nearest(c)/1800.);
        put(norm(b-q)/4000.);put((b.x-q.x)/4000.);put(std::abs(b.y-q.y)/3000.);
        put(product(toGoal,dir(b-q)));put(margin(goal)/1000.);put(margin(b)/1000.);
        put(product(toCatch,toGoal));put(product(vel,toGoal));put(product(vel,toCatch));
        put(product(dir(launch),toGoal));put(norm(launch));put(norm(q)/5000.);
        put((norm(goal)-norm(g))/2000.);put((norm(goal-b)-norm(g))/3000.);
        put((4000.-std::abs(g.y))/1500.);put((4000.-std::abs(goal.y-b.y))/1500.);
        put((clip(y[49],-4.,4.)-clip(y[48],-4.,4.))*2.);put(y[48]*5.);put(y[49]*5.);
    }
    double routeCore(const RouteRow&x,int slot,double prior){
        float y[96];
        prepareRoute(x,prior,y);
        if(!slot)populated=0;
        int intent=int(y[33]+2*y[34]+3*y[35]);
        int key=9*intent+3*int(y[36]+2*y[37])+int(y[38]+2*y[39]);
        auto bit=std::uint64_t(1)<<key;
        double model=40.*routeNet.eval(y,rh[key],(populated&bit)!=0);
        populated|=bit;
        return prior+0.55*(model-prior);
    }
};
template<class Policy>
inline Motion chooseMotion(const Frame &s,const Frame &after,const Route &r,const Catch &f,Policy &){
    int w=f.who,b=1-w;
    Motion a;
    auto &u=a.team.a;
    V take=(r.contact&&r.kicker==w)?r.required:secureCatch(after,w,f.t,f.q,r.next);
    V run=(r.contact&&r.kicker==b)?r.required:shadow(after,b,f);
    assign(u[w],roundedAccel(take));
    assign(u[b],roundedAccel(run));
    if(r.kicks()){u[r.kicker].kx=r.ball.k.x;u[r.kicker].ky=r.ball.k.y;}
    a.next=previewBall(s,a.team,a.goal);
    
    return a;
}
// Predict completion of one concrete leg using the same integer judge.
// This does not recurse into the route chooser. The only forecast of later
// offensive movement is the receiving policy in free flight.
namespace arc {
struct Track {
    V pre[33],q[33];int end=0;
    explicit Track(const Frame&s,const Route&r){
        Ball b=s.b;
        if(r.kicks()){b.vx=r.ball.k.x;b.vy=r.ball.k.y;}
        q[0]=s.b.pos();
        const int limit=std::min(32,std::max(1,r.ball.t));
        for(int k=1;k<=limit;k++){
            pre[k]=b.pos()+V{double(b.vx),double(b.vy)};
            unsigned wall=0;
            int finish=ballStep(b,&wall);
            if(k==1&&r.contact)b=r.next;
            q[k]=b.pos();end=k;
            if(finish&&!(k==1&&r.contact))break;
        }
    }
};
struct Race{
    double room=4000., miss=4000., contact=4000., drift=0.;
    int steps=0,goal=0,actor=-1,ready=0,deflected=0;
};
inline Frame nextFrame(const soccer::Game&g,const Frame&old){
    Frame f{};
    f.t=old.t+1;f.left=old.left-1;f.exchanges=old.exchanges;
    f.b={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
    for(int j=0;j<4;j++){
        f.p[j]={{double(g.px[j]),double(g.py[j])},{double(g.pvx[j]),double(g.pvy[j])},int(g.cd[j])};
        if(j>=2){
            V a=f.p[j].v*(10./9.)-old.p[j].v;
            f.acc[j-2]=sq(a)<49.*49.?old.acc[j-2]*.48+a*.52:old.acc[j-2];
        }
    }
    return f;
}
inline soccer::Game initial(const Frame&s){
    static const soccer::Game zero(soccer::Config{},0,0,false);
    auto g=zero;
    g.bx=s.b.x;g.by=s.b.y;g.bvx=s.b.vx;g.bvy=s.b.vy;
    for(int i=0;i<4;i++){
        g.px[i]=int(s.p[i].p.x);g.py[i]=int(s.p[i].p.y);
        g.pvx[i]=int(s.p[i].v.x);g.pvy[i]=int(s.p[i].v.y);g.cd[i]=s.p[i].cd;
    }
    return g;
}
inline V raceTo(const Frame&f,int d,int who,int passed,const Track&b,int mode,bool shot){
    auto p=f.p[d];
    if(mode==0&&!passed)return f.acc[d-2];
    int left=b.end-passed;
    if(left<=0)return unit(f.b.pos()+V{double(f.b.vx),double(f.b.vy)}-p.p-p.v)*40.;
    double best=1e12;V dir{};
    if((mode==2||mode==3)&&!shot){
        auto q=f.p[who];
        V planned=limited((b.q[b.end]-q.p-q.v*tab.drift[left])*(1./tab.act[left]),40.);
        for(int k=1;k<=left;k++){
            V base=p.p+p.v*tab.drift[k];
            V receiver=q.p+q.v*tab.drift[k];

            V delta=receiver+planned*tab.act[k]-base;
            double gap=norm(delta)-tab.radius[k]-600.;
            if(gap<best){best=gap;dir=delta;}
            if(gap<0)break;
        }
        if(best<0||mode==3)return unit(dir)*40.;
    }
    for(int k=1;k<=left;k++){
        int h=passed+k;
        V center=p.p+p.v*tab.drift[k];
        for(int j=0;j<2;j++){
            auto delta=(j?b.q[h]:b.pre[h])-center;
            double gap=norm(delta)-tab.radius[k]-(j&&p.cd<=k&&(!shot||k<left)?500.:450.);
            if(gap<best){best=gap;dir=delta;}
        }
        if(best<0)break;
    }
    return unit(dir)*40.;
}
inline Race trial(const Frame&s,const Route&r,const Motion &m,const Track&b,int style,int&budget,Frame *leaf=nullptr){
    auto g=initial(s);
    Frame f=s;
    Race a;
    int who=r.ball.who;
    bool fire=r.intent==Intent::Shot;
    int limit=std::min({s.left,b.end+2,22});
    for(int h=0;h<limit;h++){
        if(--budget<0)break;
        soccer::Action actions[4]{};
        if(!h){
            for(int i=0;i<2;i++){
                auto&v=m.team.a[i];actions[i]={v.ax,v.ay,v.kx,v.ky};
            }
        }else{
            int w=who,k=b.end-h;V q=b.q[b.end];
            if(fire||k<=0||a.deflected){
                Path path(f);
                Catch t=flight(f,path);w=t.who;k=t.t;q=t.q;
            }
            Ball first=f.b;ballStep(first);
            V recv=roundedAccel(secureCatch(f,w,k,q,first));
            V run=roundedAccel(shadow(f,1-w,Catch{w,k,q,0.}));
            actions[w]={int(recv.x),int(recv.y),0,0};
            actions[1-w]={int(run.x),int(run.y),0,0};
        }
        for(int j=2;j<4;j++){
            V u=roundedAccel(raceTo(f,j,who,h,b,style,fire));
            actions[j]={-int(u.x),int(u.y),0,0};
        }
        int sc=g.step(actions);
        a.steps=h+1;
        if(sc>=0){a.goal=sc?-1:1;break;}
        f=nextFrame(g,f);
        if(!h&&r.kicks())++f.exchanges;
        V t=f.b.pos();
        if(h<b.end){
            double dif=norm(t-b.q[h+1]);
            a.drift=std::max(a.drift,dif);
            if(dif>1.)a.deflected=1;
        }
        for(int j=2;j<4;j++){
            double gap=norm(f.p[j].p-t)-(f.p[j].cd?450.:500.);
            a.room=std::min(a.room,gap);
            a.contact=std::min(a.contact,norm(f.p[j].p-f.p[who].p)-600.);
            if(!f.p[j].cd&&gap<=0.)a.ready=1;
        }
        for(int j=0;j<2;j++)if(!f.p[j].cd){
            double gap=norm(f.p[j].p-t)-500.;
            a.miss=std::min(a.miss,gap);
            if(gap<=0.)a.actor=j;
        }
        if(a.actor>=0||a.ready)break;
    }
    if(leaf)*leaf=f;
    return a;
}
}
// All descriptors are invariant to reflection and exchange of teammates or defenders.
// This inexpensive survey samples exits at the *projected next contact*. It never
// decides whether a kick is permitted; the same inputs are used in fit and play.
namespace arc {
inline void survey(const Frame&s,int w,float*y) {
    auto put=[&](double v){*y++=float(clip(v,-4.,4.));};
    Path path(s);
    const auto &p=s.p[w];V ball=s.b.pos();
    int n=0,open=0,late=0;
    double safe=-1200,reactive=-1200,flight=35;
    for(int gy=3100;gy<=4900;gy+=300){
        Shot q;
        rateShot(s,path,impulse(V{12000.,double(gy)}-ball),q);
        if(!q.t)continue;
        ++n;open+=q.guaranteed>0;late+=q.reactive>0;
        safe=std::max(safe,q.guaranteed);reactive=std::max(reactive,q.reactive);
        if(q.guaranteed>0)flight=std::min(flight,double(q.t));
    }
    put(open/7.);put(late/7.);put(safe/400.);put(reactive/400.);put(flight/12.);
    double quality=-1200.,front=-1200.,other=-1200.,retain=-1200.,forward=-6000.;
    int availableRays=0,safeRays=0,mateRays=0,advance=0;
    // Use a deterministic, symmetric pilot grid. Do not enumerate the entire
    // trained menu inside another route evaluation.
    for(int j=0;j<128;j+=8){
        int valid=0;
        for(double speed:{200.,460.,800.}){
            auto k=impulse(tab.dir[j],speed);
            Ball b{s.b.x,s.b.y,k.x,k.y};
            V a=ball+V{double(k.x),double(k.y)};
            if(std::min(sq(path.center[w][1]-a),sq(path.center[1-w][1]-a))<430.*430.)continue;
            double full=1800.,lag=1800.;
            for(int h=1;h<=9;h++){
                if(ballStep(b))break;
                V q=b.pos();
                enemyGaps(s,path,q,h,false,full,lag);
                if(full<-240.)break;
                for(int z=0;z<2;z++){
                    if(h<(z==w?6:s.p[z].cd))continue;
                    double slack=tab.radius[h]+485.-norm(q-path.center[z][h]);
                    if(slack<0)continue;
                    double own=norm(a-path.center[0][1]);
                    own=std::min(own,norm(a-path.center[1][1]))-450.;
                    double val=std::min(full,slack*2.)+.12*std::min(slack,400.)-.6*std::max(0.,30.-own)-6.*h;
                    quality=std::max(quality,val);
                    if(q.x>=ball.x-100.)front=std::max(front,val);
                    auto &best=z==w?retain:other;
                    best=std::max(best,val);
                    if(val>0){valid|=1;forward=std::max(forward,q.x-ball.x);}
                    if(val>125)valid|=2;
                    if(val>0&&z!=w)valid|=4;
                    if(val>0&&q.x>=ball.x+150)valid|=8;
                }
            }
        }
        availableRays+=(valid&1)!=0;safeRays+=(valid&2)!=0;
        mateRays+=(valid&4)!=0;advance+=(valid&8)!=0;
    }
    put(quality/400.);put(front/400.);put(other/400.);put(retain/400.);put(forward/2200.);
    put(availableRays/8.);put(safeRays/8.);put(mateRays/8.);put(advance/8.);
    V vel=p.v;
    put((norm(p.p+vel-ball)-475.)/250.);
    put(std::abs(ball.y-4000.)/3000.);
}
inline void project(const Frame&s,const Route&r,const Motion&m,float*out,double&bias,int&biasCount){
    Track b(s,r);int budget=100;
    Frame leaf{};
    bool surveyed=false;
    std::fill_n(out,64,0.f);
    for(int i=0;i<3;i++){
        auto a=trial(s,r,m,b,i,budget,&leaf);
        float *y=out+16*i;
        auto put=[&](double v){*y++=float(clip(v,-4.,4.));};
        put(a.goal);put(a.actor>=0);put(a.actor==r.ball.who);put(a.ready);
        put(a.room/500.);put(a.miss/250.);put(a.contact/300.);put(a.drift/800.);
        put((a.steps-b.end)*.25);put(a.deflected);
        if(a.actor>=0&&!a.ready&&!a.goal){
            if(exits::cfg[3]>0.){
                double ballSide=exits::edge(leaf.p[a.actor].p.y);
                double support=exits::edge(leaf.p[1-a.actor].p.y);
                bias+=ballSide*ballSide+.35*support*support;++biasCount;
            }
            V q=leaf.b.pos(),p=leaf.p[a.actor].p;
            V mate=leaf.p[1-a.actor].p;
            V enemy0=leaf.p[2].p,enemy1=leaf.p[3].p;
            put((p.x-q.x)/500.);put(norm(p-q)/500.);
            put(std::min(norm(q-enemy0),norm(q-enemy1))/1200.);
            put(std::min(norm(mate-enemy0),norm(mate-enemy1))/1800.);
            put((mate.x-q.x)/3500.);put(norm(V{12000.,4000.}-q)/4000.);
            if(!surveyed){survey(leaf,a.actor,out+48);surveyed=true;}
        }
    }
}
inline void rebuild(const float*x,Frame&s,Route&r,Motion&m){
    auto read=[&](int i,int scale){return int(std::lround(x[i]*scale));};
    s.b={6000+read(0,6000),4000+read(1,4000),read(2,800),read(3,800)};
    for(int j=0;j<4;j++){
        int i=4+j*5;
        s.p[j]={{double(s.b.x+read(i,4000)),double(s.b.y+read(i+1,4000))},
                {double(read(i+2,400)),double(read(i+3,400))},read(i+4,5)};
        if(j>=2){
            int z=24+(j-2)*3;
            s.acc[j-2]={40.*x[z],40.*x[z+1]};s.press[j-2]=x[z+2];
        }else m.team.a[j]={read(66+2*j,40),read(67+2*j,40),int(x[36+j])*read(40,800),int(x[36+j])*read(41,800)};
    }
    s.exchanges=read(30,10);s.adaptive=x[31];
    r.intent=Intent(read(33,1)+2*read(34,1)+3*read(35,1));
    r.kicker=x[36]>.5f?0:1;r.ball.who=x[38]>.5f?0:1;
    r.ball.k={read(40,800),read(41,800)};r.contact=x[44]>.5f;
    r.required={double(read(42,40)),double(read(43,40))};
    r.ball.t=read(45,30);r.ball.q={double(s.b.x+read(46,4000)),double(s.b.y+read(47,4000))};
    r.next={s.b.x+read(52,800),s.b.y+read(53,800),read(54,800),read(55,800)};
    m.next={s.b.x+read(70,800),s.b.y+read(71,800),read(72,800),read(73,800)};
    m.goal=read(80,1);
}
inline void features(const float*x,float*out,double&bias,int&biasCount){
    Frame s{};Route r{};Motion m{};
    rebuild(x,s,r,m);
    project(s,r,m,out,bias,biasCount);
}
}

struct ContinuationHead {
    static constexpr int N=192,H1=64,H2=32;
    static constexpr int count=N*H1+H1+H1*H2+H2+H2*6+6;
    alignas(32) float w[count]{};
    ContinuationHead(const char32_t* s) {
        unsigned long long buf=0;int bits=0;
        for(auto &f:w) {
            while(bits<32){buf=(buf<<20)|weightWord(*s++);bits+=20;}
            bits-=32;
            std::uint32_t v=std::uint32_t(buf>>bits);
            std::memcpy(&f,&v,4);
        }
    }
    double eval(float*x,const double*coeff)const {
        const float *b0=w+N*H1,*w1=b0+H1,*b1=w1+H1*H2,*w2=b1+H2,*b2=w2+H2*6;
        alignas(32) float a[H1],b[H2],z[6];
        for(int i=0;i<N;i++)x[i]=std::clamp(x[i],-4.f,4.f);
        std::copy_n(b0,H1,a);
        gemvAdd<N,H1,false>(x,w,a);
        std::copy_n(b1,H2,b);
        for(auto& f:a)f=std::max(0.f,f);
        gemvAdd<H1,H2,false>(a,w1,b);
        std::copy_n(b2,6,z);
        for(auto& f:b)f=std::max(0.f,f);
        gemvAdd<H2,6,false>(b,w2,z);
        auto prob=[](float v){return 1./(1.+std::exp(-std::clamp(double(v),-24.,24.)));};
        return -40.*(coeff[0]*(3.*prob(z[0])+.30*prob(z[1])+.32*prob(z[2]))+z[3]);
    }
};
// Only public observations, this candidate, and its executable first motion.
// Predict a race to the next touch twice, against pursuit and against marking.
inline void continuation(const float *x,float *out) {
    auto read=[&](int i,int scale){return int(std::lround(x[i]*scale));};
    static const soccer::Game blank(soccer::Config{},0,0,false);
    auto start=blank;
    start.bx=6000+read(0,6000);start.by=4000+read(1,4000);
    start.bvx=read(2,800);start.bvy=read(3,800);
    for(int j=0;j<4;j++){
        int i=4+5*j;
        start.px[j]=start.bx+read(i,4000);start.py[j]=start.by+read(i+1,4000);
        start.pvx[j]=read(i+2,400);start.pvy[j]=read(i+3,400);
        start.cd[j]=read(i+4,5);
    }
    int who=x[38]>.5f?0:1;
    int eta=std::max(1,read(45,30));
    V point={double(start.bx+read(46,4000)),double(start.by+read(47,4000))};
    for(int mode=0;mode<2;mode++){
        auto g=start;
        int tick=0,end=-1;double pressure=4500.,body=4500.;
        auto pos=[&](int j){return V{double(g.px[j]),double(g.py[j])};};
        auto vel=[&](int j){return V{double(g.pvx[j]),double(g.pvy[j])};};
        auto ball=[&](){return V{double(g.bx),double(g.by)};};
        auto ready=[&](int j){return g.cd[j]==0&&sq(pos(j)-ball())<=250000.;};
        int horizon=std::min(eta+2,16);
        while(tick<horizon){
            soccer::Action a[4]{};
            int n=std::clamp(eta-tick,1,16);
            for(int j=0;j<2;j++){
                if(!tick)a[j]={read(66+2*j,40),read(67+2*j,40),int(x[36+j])*read(40,800),int(x[36+j])*read(41,800)};
                else if(j==who){
                    V c=pos(j)+vel(j)*tab.drift[n];
                    V v=roundedAccel(limited((point+unit(c-point)*475.-c)*(1./tab.act[n]),40.));
                    a[j]={int(v.x),int(v.y),0,0};
                }else a[j]={read(66+2*j,40),read(67+2*j,40),0,0};
            }
            for(int j=2;j<4;j++){
                int m=std::min(n,4);
                V v0={double(g.bvx),double(g.bvy)};
                V predicted=!tick?V{double(start.bx+read(52,800)),double(start.by+read(53,800))}+V{double(read(54,800)),double(read(55,800))}*(m-1.)
                                :ball()+v0*double(m);
                V dest=mode&&x[33]<.5f?pos(who)+vel(who)*tab.drift[m]+(point-pos(who)-vel(who)*tab.drift[m])*(double(m)/n)
                                      :(m==n?point:predicted);
                V chase=unit(dest-pos(j)-vel(j)*tab.drift[m])*40.;
                int i=24+(j-2)*3;
                if(!mode && !tick)chase=V{40.*x[i],40.*x[i+1]};
                V step=roundedAccel(chase);
                a[j]={-int(step.x),int(step.y),0,0};
            }
            ++tick;
            end=g.step(a);
            if(end>=0)break;
            for(int j=2;j<4;j++){
                pressure=std::min(pressure,norm(pos(j)-ball())-(g.cd[j]?450.:500.));
                body=std::min(body,norm(pos(j)-pos(who))-600.);
            }
            if(ready(0)||ready(1)||ready(2)||ready(3))break;
        }
        int ix=16*mode;
        auto put=[&](double v){out[ix++]=float(clip(v,-4.,4.));};
        bool live=end<0;
        put(end==0?1:end==1?-1:0);
        put(live&&ready(who));put(live&&ready(1-who));put(live&&(ready(2)||ready(3)));
        put((tick-eta)*.25);put(pressure/400.);put(body/300.);
        put(live?(norm(pos(who)-ball())-475.)/250.:0.);
        put(live?norm(point-ball())/800.:0.);
        put(live?norm(ball()-V{12000.,4000.})/4000.:0.);
        put(live?std::min(norm(pos(1-who)-pos(2)),norm(pos(1-who)-pos(3)))/1800.:0.);
        put(live?(std::min(norm(pos(2)-ball()),norm(pos(3)-ball()))-500.)/800.:0.);
        double clear=0.,late=0.,best=-1200.,reaction=-1200.;
        if(live && (ready(0)||ready(1))){
            Frame f{};
            f.b={int(g.bx),int(g.by),int(g.bvx),int(g.bvy)};
            for(int j=0;j<4;j++)f.p[j]={pos(j),vel(j),int(g.cd[j])};
            Path path(f);
            for(int y=3100;y<=4900;y+=300){
                Shot sh;
                rateShot(f,path,impulse(V{12000.,double(y)}-ball()),sh);
                if(!sh.t)continue;
                best=std::max(best,sh.guaranteed);reaction=std::max(reaction,sh.reactive);
                clear+=sh.guaranteed>=0.;late+=sh.reactive>=0.;
            }
        }
        put(clear/7.);put(late/7.);put(best/500.);put(reaction/500.);
    }
}
static double follow_coeff[3]={1.2,0.0,0.39};
static ContinuationHead finishNet(U"񎅯񕐾򲗵񋷈􎌃󱡶񂏗񔣓񌓘򗼾񜓯񃹷򁃛󫩛򎯃󘰠񎊳𙨼󭬹󣸂􂉣󸵼򂏠𵫗󌑼𚐼􏡏󣸔𡡃󯓪򷯘񳻾񎎈𔜽󎨃񫳒󺋳󲯎򿏨𲮚󍫛񹊾𪼥𓷸򍼳󲹝𧯝􀤼񎀘񂚾𦤳򓰓񶞃󶅏񨏠򥡽񍣸𹐼񆟰򣶖𪴻󪹓򽏒񄿃񍮶󈌽𭷓񻴴􏹃󸦿򟏔󘉁󎢵򏲽򾏬񳶰򄢋󨳟񰏑񹽡񍬺𾀽󡖑󛷞𒽳󻎕򫯣񶅚󎀔󐴽򑈊񛹂󔧋󢐶𪯠󋇝񍞿􈊽򓨊󛶓󞽻󠼷🯖򈸲󍒨𒌽񢏳􋸒🹻󠃓󓯔򮊮󍟊򀈽򗁲𓴗񘢃󬙒񭏙򠦿񍫌򑎼񯔹򻰂𞧛󜉞򺯘򩗭񋆉񯪽𰣫𛴍񄣋󹃸󄯖񳗸󍝴񚢾𜋡󻸚󷿓󢈒𲯢𬚻񍖆󇨾𚅐򃹖󴀃󈠷𭏚󈺢񍢞􀺼򛥨񃴹򬡳󐵬򂏝𼑇񌶇񒖼򼑆񻴡񿃣󨱋򥏔񵀰񍞟󄂼󎢿𓩗𙱋󊑑񪎺󠨭󍃃񆜾񺷵񳶺󆖣󨺏񧯠𴸴񍵾󮾽򛦤򣲌𘨃󗗧񷏟󰼟󌯖󺨽򒦚񃷺񖗃󠒍󢯚񍳦񍑮򘼽񱔞𫷀󌜳󹥘򏏣񋻦󎂚򑠾𻾍󋺸󠂻󬎨񩯝󒺉񍙯򓀾𫭥󃶄󑲛󯦸󻯣񊂐󍕿𩰾񂳢񛷦𗈻󪌲󕏥򶧡񍠒𳬾󋉊񳸀񞆣󲴡񥯢󩡴񎍷𙺾񖐘󫵌􅐣󱹥񶏣񌏉񍢘􅆽󐍯𣵏񧤻󺋧񿯣򗠷󎺏󵮾򄕇򳲘񶅫󤄚𼏚󳀙񌯊񀢾𪟅􋷒􀃋󲜷🯪򛋅񎪹񄤽񺣄򻶮񒔣󫐉򞯛򡭣񍮱󇮾𫶩𣹊󣴛󅓸󌏦󍧨񌾳𳤽󔿂񃴾񊤛󵯗򐯚󬤓񋧘􆼼񊁛񛼤񄋣󶦰􆏣񖫶񌚰񝐽񟷯􃶿򂴛󜝥򍎳򠻴񎚛󡤽򽬿󣴮򘋃󬮏􍎡򦹳󌧁󹸽𐢐𻴄𝦣󚸩񜏢񦴍񌯆򫘽󑜝򻰒򓟋󐌰𺎩󰒄󌸂𪸽󆇈򋵤󢠻󚎸򿏟􍝃󌌼򒜽񲶢򫶚󼘻󛈝𻯔򓴖󎡋𱚼󧪯񻳰􈓳󯥨𳯖𵼰񌝐𙂽􄏽󓴦󵿛󩄖𡏙򊓿󋶊𼒻􍟩𣹕񺭻󫖄񈮴􊧌󌧚򿴼󫾢󣱁􎙣󝍗󩯙򮬹󍸏𬄼󈐍󣳚󭡋󥄅񕎭󕘡󍆿򁘾𯁴𣵀񲭃󖚱򊯤򠬰񍠅𿾼󢳗񻴧񀝃󶦝񊯅񯟪񍭂󇮾𑢁򫲜𥽫󫥓񶯜򏾤񍪷𻒽񌽝󫹄󠯛󣞒򅏡󁝘󎋐񾤻􊰙󣸘󡯋󚼅򖏘󕌗󍓗񧾽󧘚𛸥󯸃󢂉󏯭𷇏󍹐󙪽􅼹󃴜󣸣󕸣򥮳񖋦񌱉󥞾񜉦𛷁񪱻󴫚񭯋񐉫󎖸𶔽򨘇򛶯󴫳󰧌򖏞󁯭󍼶󔾾񄑞󻷫𲡃󛓖󐯘񾴌󍯶񟾽󴢸􋵯򦂻󳹮򯯜􍚻󍛻򽌽񸺬񻴵򐔋󲲸򊯒񾟠񌚥񁦽񗱒𫹄󰿋󱊇𦏑􍆾󎈏󯶾񠼤򛹀󭗋󸄤󱯢񲑊󍬔󵾾𷛶򳪇񼴛󮻩𛯤񲩖󌲽󦾽򐛤􋴨𒱃󲇢󞏐󖸈󍣶񿀼򛵔𓭑𑳃򮻵󲯐󥖗󌨵񫸽𽍨󛸱񪰫󣽂񼏈򼕕󌘜򍜼󕽟򛱔򘏫󐊃񐏛󉝊󍑮􄴼󾷳򫭕񧎣󙇄򄯔򹓒񍮯򽶼򑦷𳵞򀹋󰬛𷏏󶽰񌌿󟾽򛮆􋮥𥶃󞅕񅏌񄹾񍅩򎆽𦇯񃴢򂬣󙾤𫯜򨖄񎅤􆪼𶬄𻵏򧕛󑜻𗏄𢪞񌮚񒒽񠐑𻷈󗴃󡰥򓮿򺯤񌯘񾎼󤸽𛳙񸸫󟏲񠏈󃏷󎁚񘲼󳊎򃶷𵸻󢋺󴯍򵺶񌣎򝈽򃒴󫴴񑦳󩛁􉏝􇉅󎆡󻼽񠾠𣸻񥓓󱺔󜯘񲞽󌌬𗆽􃗐򋵀󗵋󖎌𤯠򾢺񋭼򋌾𗡟򫷳񰒃󭘿񎯑򋎫󍼫񧜾񢥇􋴳񽏻󥣂󨏝򋳷񍂒𹊽򧌖󋺦񿢳󨑥󶯗򠄲񍔠󆨻򜘼򓳉񴽋󘝖􌯥𮚼񍺺򤊽򏧸𻲟󔅋󦩛񃮒󮵝񎏠򃤽񷅶񻵂򠊓󂮷􀎥񆪣󍀄񀘽𱌱󓸔񬾳󨁭򞯢򌘽󎎨񷸾򕖟󳳯𡚃󢦋󑯘񘿲󌼣𜖽󚽽𣬊񤚫󑇋񁏆󵔏񍎟𡞽񓓵󓷾򃇋󕝙򚯓񽝺񌠗򵄼򒎎򃷩𓂻󴎓󓯓񁑹񌖏򑲽􇗭𫬶􅸃󠏵󖏚󁄠󋴙𸌼򏊙򫵍󖐋󚳅𣯋򺜹񍰦񗬽򈐵񋲄𙑣󨗢󡏐􂝠񍕡󦸼񧬟򋸢𫗫󢷺򎏓򃋇񍾫󾨽𖝭󳴁񑵳󞛜񠯋󵍒񎁴󉤽򭈕򃵆󗸻󧝬𾎼򔚇󍙡𦎻򷮭򋲾󯚃󣊊򕏑񯑑󎃐󢆼󪄡𣷺񑢃󭈖𗯠󪸰񍔝񧰼򛛔􃸢򠌛󮦓𔯊󰚥󍎗􋆽𗉔󻰀􄨓󙴀󗏘񵁒󌠆򦨽󏐉򋹟򋮳󰸏𹯖񈺥񎙹򔦽󬛛󃲩𙈋󈧎񁯡🭓񍊷󜴾񠣴󓰶󇘓󳩔󮯦򱡒󍨩򌞽򙼋𣶥򖱣󨑃󎯋󛬂󎑺񛸾񮙭򋸷񋿣󹾯󼯓򄆁񍨳𘞽򖻜󓷝𧷓󧐭󕏢􁽧񍨺񙸾򖸛򣷱𗗛󢗢𝯮󻸸󍟻󖤾񀙙󓶦񯷳󨍱򂏣񋱤񍼡򟖽񱡄񛷴򢆋󩈻󵯥􄩺󍼼󓈽𵮨􋶸񦸫󄍘󨯢󴳿󍣼񣆾𚠣񳹮񧸛󩯒񫯞𸣴󍋩񬌼񦾞򻷫򉮳󾻷񭯚񛗧񎣯󸦼򒸱񳸟񨀣󈫪󕏯􎴤񎞷򟊽󑸛񃺀򶛣󪐧򌯝𤊽񎟤򴢾󅇟𳸀𼊫󨵣񎏜𛂐󎓆񸪾𸾽󋱣󕏛󬼅򿯝󿟴񍯐񥚽𾕙󫸒󽶫󠎂󕏡󻷌󎑈􈄼񛺴򳸔񙕻󚯃󕏘򖹏󍖏􍢽󍨜񻸝󀅳󜩗򑯬򂃖󍴖󉢾𧙺𳴝򿛳󓂌򪎺򚦾񍆋񠚾񎸜󫶳򷥫󴞉󔯌򹒼󎞜񚨽򣫫񻷨򰛳󰠣񷏜󒼚󍺇򱂾񉨼􋶿󈉃󟐬󏯙񘡸󍱊򑪽󵉙񋶖񫰫󳱄񹯛񅭽񍀍񖬽񝅄񛵇𑛋󰐷􅯗󈰢񋲋򌢽𶂓󋸲񟧫󰶊󍏋󟞡󎈥􈮾񒸐򋸩򖸋󷧖𠯡򼸏󍱁𸮾𪤍󫯱󉉋󬸪􇯣񠶶󌹫񾦽򋔘򫴱񸥣󳽆󺏎􃭓󍣻񆚼𛺒񳭐𐙓򵓇򫯋󥿉󌪀򠐽񄯜󛸵󔀋󣣆򨏈𯬈󌔵𽰼󠩼򛰺񕒫򻠣󲏛𚽒󍔜񄨼󾹆𫦀󼕃󚺀񿯏󈵁񍷠񫮼򔝆󣵡𲮋󱝥򛎴񡝪񌊋𼮽򧞳󛮀񥮃󟙕󳏈񿨀񍂙󓺽񀘛𳴤𮮣󚈦񢯜󞶅񎄫󲒻􂢦񻵍󥺛󕏠񜏐󎠻񌨆򪦽񧭏򻷹𓚓󛮌񖮿񂀒񌬧򋂼󉍟񛳉󓽛󠥑󂏉񑤲󎂳𦈹󧊙񳶻򒘻󡞀󨯍򑴦񌦍񶈽򁠁𻴯񼞃󩠶󥏓񳼛󎄽򜨼􂜿󳶬򻖣󱡦򔯛󰁧񍏅񡊽󌑖𫵡󡽛󞕓򎯟򞸮񌱦􍤽􉷗񛸁򟆓󨌣𞯏𬶧󍭬󅼾𻓇𫶍񧁋󙖾񟏐񿄬񍠹󴂽𙲵򛺮򯑃󝰖󨯖񺇏񍢬񃮽𹲢𻲉񐎫󮕱󊯣󊏓񍮨񅾽񊛯򻵖򕾛󙷊󈮼󔁒񎃳򟌽򇰜𫶕򜰃󓮆󊏊񨭹󍤃𖜽򗆹񣸦𬻛󯄾𠯣􅐯󎐺񔴾򝨭񳷺𐣃󑍅򿯙񃲫󍊦񼞽󂄲𻴗󔮫󝑂񹏐󞥄񍀉񮪽󅠷󓷭󸉋󜡹󵯓󴹝󋼓񤤽򰫳񓸰񡟻󴏁򤯓񲘈񋨁󇮽󼧘𣰄𯕣󟋸􇏖򒅻󋰘񖜼򐗜򻶣󠫻󚑔𑯍񹠜񍭴񣼽񿑃󫲔񗸳󦣏󑏐𧵘񍎅𩤼򥥰󻸨􅪛󫂓󴏔򠙪񍾱󿔽𜎌񣴩򰢳󡤝𲯐򊅴񎁥𓰽򺡣򳢉󲢫󥺸򟏆󚎒󍠈򇺻򢻔񻰝󙟃󙉽𢮲𪩡󎃸񭚼󽬪񣸄񱓓󰒆񤯠򩶌񍓗񚀼񓇃񣸟󤏫󬹣󼯏򼵲󍎄񘨽񪭟򋲎򓠃󕅼򓏘󮢆󌟳񆼽󱉱󻹙񒅓󱥁򚯍򧀢񎙻񖢽󻮥𳲘򦧻󌬮𮯟񌇰񍝫򛨾񛜗񣵘󿳣󳋙򻯥󔒎󌸸򋮽򰻁􃳇򋋣󞮁􋯒񂢅󎓳𼀾򒿱𫸬󱴓󺓐𽯃񔎑񍦉󒎽򢋏񣷦󦄃󦪘񣏣򽒲񍧽𮸾򧮽􃸍򿥣󎒙󏯭񺥈󍃇񗤽󼁨󳸥𺨳󨅆𬏡񿁀񍮬𥎼􉁢񫷠񖺛󣄦򓯤󗦈󍼻󲬽򹪐򫷒񬰻󭘦򝯣󉎣󍧜󌺾𖳙󣹝񧵋󩢫𩯜򯰙󍖤𕔽𦳺񋸊򦉣󾦶񼯡󩋝񎜯󺎼򵻜󣷱𭓋󥋛򓏯򵦂񎥁𼺽򫅟񳹚󎡃󇰢𡯡񫈷񎝑𵢾򷌶򓸒񓎛󫀃򱏗𧄵󎔡򣨽𜨾񳹎󱬻󣏈򟏘󢚷񍎕񇨼𖧥񳶂񹹳󫥖񡯠񆭭񌸄𒆽򩟡􃹙𾘛󈍴񶏤𶅳󍉞򯀾񄖸򻰞񨩃󫳎񣏗􁨆󌠌𶈾򪲗𳷜򽭳󭪍𼏫򅲚񎡊󜌽󼓍󓹱򠩋󳃋򸯐𛺺󌿝򴈽􈷛񛶑󇥋󤩖򍏢𒶎񍟇񇜽􎻓񓱆񮣫󷣯󶯘򙇴񋚴󾬾𦕲󃵡񸭛󢟤򝏋񺯍󍷮񮢾򗲟􋴤𣣳󰞈󎏣񫟡󎚩񡐼򪱃𓰣񏜣󓞖􀏠񑲍󍌑󆢽󨎡󋳪󳚳󦊺󾎻𱰤񎄜񛶾𱯕𣸵𾶃󮯉󅏉񺦂񍡨󟒺񍼲󃴡񿀛󘾥򻏊񚛂񌩜񤖽򀚢𫯔􅏋򹠽񜏌򌮙󌫚𴘼򫇌񋵹񿹣󐻴񖎺񐅩񌎬򂈼󚐫󛴄󀉻󰴭򇏚񐆢񌋟󆪼󟾬􃵂񖰛󠧵񎎫񺚸񍦫򏚼󵅓󳶟𳥛󨔽򼯏𥒭󌕿񖤽񑮘򛭩򠽓󘷕񈯙򕽝񋍭󥀽񞜐󣰟󌯻󚶎𚯖𫗐󌕓򑀽𷌋󋳂󱥋󆸕򙏈󭾏󌣒򤬽𽼑򛶁򖆳󢅍񁏙񉑏󎄣𒒼򣇓񋫄􅤃󛺛𲏘𵠊󍧘󚨽򈖶𳵈𹻃󭾤񽏐󜇶󍃕񩦽𺥽񓵻񙢫󫎿򜏎󷵊񍯆𦄽򮡳󋸙󸂋󸬎􆏝򚎣󍻈󽘽􈂕􃵃񏢻󵻆򹏘񐦇󎸊򼬽򲑯󓸙󕚓󴥓􆯢򱻩󍉗򺦾𕹽񣺯򾇫󶵉򹏢񎘀󎞕򉌾񈛻󳻱򣇳󸒆𵏐򵝤󎕛󗔽𕺡𳳪񃏃󵞂𖏩󎰠񍫅񸜽󄷷􃺜󦰻󱽢󄯝󖧴񎌣򩪽񼷆򛷶򰸓󜈖𓏘񐶐񍣨񸨽򻛿񳸿󎈳󧘰򰯙񎌇񎯃󒐽󞬵񛺣󈷣󸉝􉏢򡨁󎈷񦌾𥳸󃻂󢯋󰼀𸯥򻮫󌣳󜢽󒳾󋺜󨻣􀅸򜯎򨼗񎄅򑦽򙁽𻶬򓢫󜔔򻯎񓏰񍹁𭪾𢋲􋶪󑶋󐯐󉏘𵜳󌥁򊶼񋮋󣭨󱼃󤚲󑯔򨋃񍄳󘈽򊜎򣴋󖜓󤂶𚯕󤥱󌫔󫠽򲪀򛻓􎌻󓽼򪯑󤱾񍠎򕐾𰞢򋷼𦊫󦿙򼯘򂙷󍙆􄌽󥌩󃶇󽰳󗂌𛯂򑄳񌈝򿴼󒎰𫲤𫑃󯻀񗏆󤝚񍒣򽀽񼺯􋲐񁍃󇤖𬯗񁥟󌕨񄠼򡔭򣵤󆘃󆧘𞏖𿠍񍧸𞌼򴫝񫴑򑎫󶁵𚏞񦿵񌭨󹐽򶏪𻸷񄷓󵃱𝏔󽂆񍝸󜤾򠰀󓳂𰏫󣁌󜯢񊴆񌥭򬒽􀮗򳺅󰀓󹯴񷏨񡴫񎟏𜴾󳪝󫱙򦐓󽙇𤏢󨰘󎮲񗜾򗷾򓼵񀦻󻼜𼏟𩦓񎓡򩄽󏱓􃻖񉅋󩒽󣏯𛋷󎎟󚄾򙷶𫷨򃂋󻳡񵯛𰶎󎮗򠚿񐺙򻹜𶁛󠰼𢯧󻄫񎌒𞖾񽜥󛹴󎈃󸄄𧯰򆱇񍀄򄘿𣾻󋷌𷏋󓾨𝯡󕑥󏆷󎮾򛖨󓺔󲏻󹎦򓯲񷬧󎭩񖪾𞁼򋾚񱶻󾍑󳯜󼳈󎏃򕺽󑱙񓶫򷲣󱷳𭯢􊆗񏋊𝜽򹪲𓺆𑷳󹰑󪏖򒁿󉞑󸶽򂄾󓺗򤼓󡉶񀏧񡉇񏂭𷘽򑌍𓹒񳱫󨪄򜏘𚵷񌰰񦖼󊍭𣶿񫙳󫼏񪯠񬗄񍀸񅢽򎼁󃹕񨎋󒢸𬏤򡸠󍃫󙔾𝳭󋴞򶔳󫕺򸏙𤿔񋀆󲸾򱂁񃷛򨈃󫘞񴏬񐕍񎨐򫸽񢛒񳹪🵋󲫮󪯋󡵪񍞧򼨽󍍔򋳙󟪋󛡇򨏠򪣶񍟎򈘽󻑰񳲽񂵛󶬪󆯙񊤘񌣆񙼾𤧱𳴪󉖫󡌔񼏍󭎪񍊻򕶾򘊆󫴤񍆓󯶒𘏡򑗙󎘕򤀺񳊧򋭖򺚳󕽘񚏡򎠃󌰚󱞽󍗯򳵇󀨣󤁖􇏋󎸈񎋹򙞾𗵔򃸭􌔣󬈿󿏓򩕙񍝉􊞼𝕀􃴭󮊛󨤳􂏎􅕗񍅮򷶽񭩔󋬏򫑫󐻋󕯄򣤓󍄌񲜼򩜿񫴖󒌃󟔠𓏉𐹨񌷲򒬼𠞱򫣡񫃛󰞾󛏚𵸾󌱘񰂽𣝩󃴒񖾛󤠀񪏑񕵈񍠭󗆼򉠟򃵸򅹋󪇀𛏕񅠍󌭉񵄼󙊫򣱬󚢃󗙹󡯔򢉵񍈴򿸽𷝍󳵔򃠛󛋻󝯚𹝱󌤫򹤽𰝋𻰃𵺻󆯠󿏙򫻑󌜠𬌽񧡝򫷛󇵳󕯯󷏗񒕆󍻚񹘽𗢘󳮌󞼃󥐟𣏙򷊏󍦦􌠽󷤷𳪐𓲣󭯊򁏑򝍸󍗏򰢽򭓋𳶉򭙛󨴗𸯙𺔽񍩏󩌽򨡦񻶌򛱫󵝻󣏉󴨄󍢠󱨽󺤣񳵲󈻋󳟩󾏙𦎢󎯨򿀼󼮩򓸳󠜓󴭖񽯥񫩳񍄿񖮾𘤞򳺳񯵻󷔛𧏤񐩩󎓙񐤾򎝳󃻳񥍓󵷻􉏓򹚚󎊽𢈼󯽞􃴉𪥫󖆔򞏬󳭪񍇬񔈽񗆹񓺯򇙫󪾡𶯛󽹭񎟣󌞽񚾉򛸝𿬋󌹳𒏛򡢒񍯺񮔽󣞲񓸢򧨋󯴽񁎱񷆧񎮸󓼽񘜧𫺕󳑳󺐧񜏦񧦬󎂄򛜾𜣷񳺏񒎫󱆹󤯨򰹹񍙭􄾽򿿳𻺺񶛳󿵙񜮺񵨆񎆡󄆾𧼛𻷢󷳃󟼥𤏘𩥋񍻈𹂾𿛛񻷆򜸓󒊈򜏒񷭋󍌀󢔻򴶦򃰠𨦣󰂳򊏒󲯒󍌆񵊼􉈫󫴌򏮻󘰐󙯌񃳏󍡡󾜽𺩝󛻶󞖳󗽭󀯆󲥩񍘗򦠾𥒇򻵢򘃻󩯕𑯔񀺗󌧹𯴾𯌢򫯎󆞛󦈛󢏔򯦿󌋫񯒼𬑔𣴟𵝓󚊷򸯚𬊱񍎍𣸼򹄣􋰯󣱣󠬖񠎹𖷿񍐂󪸼񯃫􋵖𾐻󉜣󿏔𝢜񍁬𶶽򓴩򓵟򑁛󹖰񶏞􅛡󋙀󥌽󵞄񋹎𖰓󭦳򲯎񠧩񎄷򌌾򆃊𛯞󖽓󠌣񯯛𤖕󌶗󴮽􃋊򋳪𓲳󸾃󃏧󖅓񍸾񙈾󟾲󣫤󬞓􀔢󞏣񫢀󎰪񚄾󗣎򃽅򕧋󱉠򝏞󧗤񎭽󷸽򜤲񣻮򋺫󷟾񏏰􍅳񎋓򟴾񝧭󫸐󩣛󾋥񃯤󌑑󎭵󞂿񃀫񋹻𮙫󱡵񳯫񙻺񎩌񌮾򸆒󛻉򄎓󤁷𥯲񽫎񍽅𪸿𗍬󫷽󾧛󅓏󪯜󃽨󏃀𫢾񚔓񳺐󠳫󹧂󍯮񇩩󎭸񷚽󗼌󫾮񉠻󻮘𖯜󪡽󎌕􅦼𺿑󻴛񖙃󱗏󠯢񜟁񏅱񻄾𯵍𓺘𴶓󷥏񴯖􁄩󍊳񯦾񰐎󃸲񗋳󰅬󺏨򢆔񏈍񰪽򽤿󻸓𪙃󳫺򻯇󲜱񍆾򲘽򒗬򓰯򝧋󜨡񵮦󕜝󍾋𼬽𧪥𛻌򻯫󫎅𜏙򴣌󌳣𹀽𺠺􋵜𯭻󱠋򃏅𛴀󍢹񵬽𢢥򃹤񙼃󩽍󂏞򣟞񋵸񕬽󧝺􋸈📻󵣓񜯏򞸆󍶟󓒹񞞐񳶨񩰳󤻺󤯖򪶚񌽹򹼽󾥋򣸀󲲃󪒨񼏘񦣤󍽶􄦼󚡌󻸇𙵳󫀠􀏞񈉽󌭟񁎼𲃘󓷴𻟣󶃪󚏄󒯵񎒯򻔽󑲏𳴈󐼃󋧓𞏧񑫒󌲇󘆽򱫶򛷜򊇃󄙅𣯟񂛇񍸂񨔽󠡚󋲵𲢻󈛈񭏗񋑪񎠻񈢼𒙙򛴋󐹳󳝭󙏧񙫉󍀸󋺽񐺳򫰫𤐻򷢬󑏐󂅻󌁀򉠽򫈓򛺩󆵋󡇯𝮽񗃷󍕢򠘼󊚚򫱓􎔳󩺞􁏪𩬼񋸮򟼻𱸍򋶅򂴫󚈇򮯆򰔏󋳾򈴼𭴵򫸑𚧋󭍎񅏛󚉇񊸻󡂽񫲡񓴊򲨃򽏵󰏠󑛿󍎱􂶽𼜡񃶨򤂫󏴹񝯏󀘳󎛚򡼽򆲗𣬬󂓫󒹜󐯕🳙񍣋񌾼󜬁񓴢𞡋󱘎򩏄񽞝񍡷򄶼򮗑𫰏񨕫󤏏񑏜񃎀񊻺񐶼򴸠򛹓󎏣󣄌񁮿򨎖񍊝򛤾𦸏󓫉򳼫󦲧񉏡􍋁񍼣𦞽󶂭𓹎􋚳󴔪񸏟󗔟񍹇􌆽󥙋𛷶񤘳󰹆󙯩񯝺񍕢🖾񈬓򫶬󉧓󴍙񟏛􏜸󍌂𧴼𿪗򃶣񵩳󵇅𫯜򿯷񎎳󀨻󐐻𫰌𯺳󴜭􍮸򕺺󍤢󔨼𺮍򳸶𷟫󃟜򺏣𠗒󍨁􆢼𹕬񋹨򻣓󬃚𛮪󪔛󎒀󦠽󽎞񓱠򷤳󨘷򙏟𖕝񍗖󸮽󅤏󣶔󴌋󧅽򂏘𑺮󎊽񫼽𪨼񛴡򃍳󯺃򂯨򛭆񎪍􈎾񷄙񣲥󉟓󼧖򷯙𯯑󍟇𩀾𚚘􃷨򢊛󽩻󆏜񗀓󌾧񙀾𩆠񣸒񍳛󓱤󵯠𣱔񎉆񨊽򔒈񣬶󏛣󭌍󕏎񩽹󌒫񮾼𤧊󛸋򾴃󚥖󚯭򯨼󍥀񹐽򖾓􋴜򾖣󁩲񹯝񯃓󎆋𹘽𽼬󫵪񮘓󡹺𚏤󯿖񌮲󹌾𭶄񣶊񥬣󤴐񛯢𰴏󎖛􈒼񩟶񣶎𼘛󩛿󔏜𷇰񍰣򯢽󃏔򛳉򼲓󭤅񈏡󀘖񍯣󎜽򸭺𛷗򞦫󥉝񭯡򒩠񍫳񽠽􏂉􃱙𣜋󣶴󏏟󘄿񎠲񻾼󹝞𓸫񊈳󧵬򘏐񑎳񌚟򂘾򔃐􋦺𾵻󡨄򖯏򌨬󌜶򖚽򢫌򓸋򏺓󮝖𥯓􄃝񌢨򃐽󂟯񣹥񊜋󡏏𯯒𔈬񎝴񲐾򐗮󻳬򖌛󡴂𬮽񅽏󌓋񾘼񙄤󛴸􉘓󛮥󔯪񂚄񋢌򉼼񁐠񛵠򖔣򲃆񒏄𕘕񍛗񩤾򼻀򣳸𑂛󈀐󍯗󝒄󋵢𼊼񣆓򋴃󽛛󍄰񲯢񋠝󎁆򊤾𥀴𣱥󤨛󫧐񷏒򄯑񌫔򒘽񳢅󫰲󓡃󕖅򾏞𢊧񋅍𦞽񒞀󋹖񾩓󢬐󨯆󜏼󌊠𫖼􏰌𓶊󢑛󛾤󌯓򠟱󍳫󄢼񀫏򃷠񟲫󢬓򢎤󬢊󍧩񡤽􆦧󃲀񴙳󢍑󤯦򽐵񍓄􀎺󞿶󳱼򼛣󮀜򤏊񫪳󍒽󎰾񌎾񃸓񒔋󱚎򺏠󤄡񎋔򫐾𝄊񳷻𗜻󫝃󙯠򦠻񎋺򠶾򨯚󓶓󍟛󳭳􎯗󖃦񎉰󖨺򕩹𫶣𱸃󓖄񗏠𜍑񎑥򂶽󢜺𣸿񶻫󜰇󚏑򩿶񎚢񍲼𥊊񫶭𧩃󉍂񊏥󘚿񍠮񪠾𖹛򻳋𛣃󆨶󨯨𥢮񎀭𫤺𵈙񛸈񜢃󱸂򏏊򎬩񍮥򧬽򏦼󳵴􉜛󪨰󎏚𤒚󍵕񇘽򧰨񋸮𴄃󱋋𦯊𨺙񎁮󵆾򫑭󃺴󚐋󷐑𹏁򁫝񎴿󹾼񎣡󓴦򌸳󰝲𞏠𜱻󎲑􃜽􍦀񫴙󗦓󮸆𦏣򃬱󊖈񚞽󜗄򫴉񝸓󧀤򍏘򊹬񍱰􇒽󄣩𻲱򈢻󯶕򱎹􄚋񎖓𦺽񆱓񳷊񞬣󯕎򢏛򄊒񎊠􁾾򚬁򻴢􂀃󕹘󖏃󄾺󍋇𫔽򙬑𓵕󺿃󷃙󤯔󖼤񍷷􎖾򏎂񃷍񌨣󪓉𝏘񊠠󍰩𨶽򵊎񻹊򻠃󂃶𭏙񉟌󎥷򁈽򢤂񣶓􌫛󬘢򀏖󻲊񍟻񡾾񴪕𳱤򠕃󠼫􏯟􊷾󍬍񛰽򶐴򫷱򌏛󭘈󀏓𥫈񍎾󛖽󙁚􋵞𫜓󺬖񥏌򗼣󍠆󂘾񡿬򃷵𩢋󴢖󅯨񑘛񎊪􊀾񘒮񫷥𑗻󲈸񾯃񺩓󎑢𒾾񨸧񓸍񊨃󷎢񋏨𙥯񍰎񽐽𥃙󳺄򸊋󫿈󷏈𽀇󍠾𖦼򧉅񳳭񯪣󥎞𪏕󿘫񍤭񠪽񆕷𫷣􋱛󫈰񸯫󔬥󌤬􍆾𠂰񫹜𾊋󴊫󳏠򀤟󎉝𽪾𕣺𳴃󼂋󫕆𓏠򰋤񍔴􌴽񥁝𳴻𶂓󘲘񱯭󅳵񎯬򰴽򈇷󻷁𕡋󳿒󻯘񜟮󎲄𕈾𲽈򛶍𠹋󯮝𯯃󬭷񎋁򎔽󥛘󻺄񔴃󸹯𕯨򽹏񌸡󔜽񸎱󣺍񼡣󴦏񓯒󣴜󌿵󅸽􊆃𛳓񲌳󕏙񫏛񤁄񍗻򐜽󠺯񻸍𛣻󧷬򩯔񿱰󍓋񯜽􉵟򃵉򸱋󵰂󄏠񞪰󌄘𯲾񄽇򓸃񮴻󩆖򅯐򛀠񌩷𲤾𐽈𫭳񘼓󰅮򀯩񻃗񍻚򎀽󰾒󫷹񅰳󯡲󫯪񢠘񎀍񼴾򐣅񋭮𱺻󡶆󉏐󕴾󍄨𯪾񅍸򻸊򐳋󱃉񏏀𖍯󎻀񒲽򪠿򣹄󉍛󝋻󏏛𬼲񍝮󁢾򃘂񫹧𫔳󬦷񏏕󾼓󎯗񕦽󔔘򻶊󈗻󰂊󅯜󱢂񍥝𑨼󐟦󻸃򘐋󚘴񕯜𒫾󍄵𘒽򟒞󫮩񂝳󪷱򳏠󞄲񍇖􋮼񆍑񻸓񏡓󴜘򙏚򺬈񊄊񲆾򐢉򋸄񽂛󱝋򇏡򿒋󎂊𖤾򲢎󣸅򈆃󪥑񐯲𦩾󍝯󼴾񡹘𓻯񼘛󰏭󇏚񤶞󎋛񬸾񫅻񃹲𝼫󰥭󑯩𮖝󍼣򒰽񈫙󋸐􋁣󳞊񭯃󸎀󎟲𹆽󍚻󋴒񙙛󲉻󫏡񱸼񎣎𳤼𤐑𫻣򮧣󪣽򅏡󟺀񎈩󜼽򰯲򓹄𯋣󷻛󒏟󈪃񎚓񼸽󟭧񻷺󝓳󪏮򝏒􂣹󎌃𭢼𰫠񃺃񓫓󯽲򦯦򢯅񍉀󵰾𤦋񋸑󬶳󸭡󫯨񐠊񉋩𯸾𭚌󣹎𖝻󖇸󴮺񵐯񍼶񧰹󀨛𣹞󰞻󣆺񀏑􁠇񎕞񲬾񭭕񻴋򝮛󢡏󫯝𵀲󎍸񍒼򣈙򃷪𯎓󰠁񏏊𡒵󎂦񈰾𱣣󻲂􏈛󹺪򸏩󃽜񍇩򰖽񂻘𳸶󦹳󯠄𳏩񩠿󎂋󎐾򐪌񫷝󰺛󻃣󀯣𔳉񎯣󉐾𲽠󳷬򞡛󪰧񰯧𖚝󋰾񨴽𑔙񣸤򄻓󰜬󜏣𖳲󌵯񱒽󭚄󛴞󱿣󵖽򍯩𮶁񍚿󌺽򔲫𛻁𑔓󺂸򐏧󮅘󌪗򀖽򇾟􃶔🡛󠀄𘏠򩯑񍠰󡠽󞰋񃳪󚀫󶊾򻏠𴰂󌫃񂜽􄱂𳶴𚹓󴯸󟯙𾅗󍠣񤶽򚢵񫸅𐒳󬸋򚏦𗿢󍷒𻖺񈔖𛷜򎅣󮧱𺎸󠉩񍠙𹰽󱠆򳶕󐖛󖑊񇏅𱸧񋡄𸪽󖻫򻲄򎰣󫏮󓯛񍍖󍤈𘨽󜌊򳶔񺅋󟓵񖏙𶾎󍷴񵬽𳾄􃵡􄍫󣴜򿏐񻡏񌢷򍺽򶔀𳱐󏁛󙆞󲏑𸞵񍱩󋖽򘝵񓷏򻚫󧦐򷯜񽥫񍠒𜸽󔮥񣳄󐌃󢃺񎯓󐵯񋛞񂈽󋋒󫴏􈳛󙲬򾏝𤭎񍡜𫐻􉶥󓶷򅗫󭮑򧯝󎉡󍪑򋎽񛖰􃶦񝋻󨁴󘯓򼑓󊡹򅺽󡮘􋲰󄷳󬵵𨏞򅏼󍨚𦶽󎝖󃲌󓓫󧍟񧏙񻼰󍔶󋠽𫆴󃶁􈜣󫈣򪯛򪚮񍣸񤈽򉴞𛶻𘌣󩗺󄏘𛟸񍒉򬶼񟨘򳸇􌠳󲇁򟏘󒞂󋞕􉸽𼠰򳱘𯉻󒆮򔏒􉇃񍮝𒠽򬴈񳯉򍒳󩀉🏙𚠪񌭛𩸼􂟫񃴶򙚳󭅰󪯛󴛮񍻟􆞾𚆃􃷐򋖓󰧇򧏈𮘙񎂥𕚽񰂕󫵡􃆓󉶼𯏏󪾅󍙳󦢽񯮴򣶠񝏻󮛬𺯋󅀫񎀆񴰼𙁀񣷅񃔫󤤇󵯐􁩻񌨹񙒽򁭴򓸪򃗃󭕌🏘􊲟񎆌򛐼񳣗򃷪񤮫󪫩񂏜񻓓񍮰񕰻󅝁񳴶󊎓󬒨󸯕򿁄񍏖򛸽񐡽򃶧򲣫󬥹񆏞󾟆񍙕񩞽󎃩񳶯󐜃󨖰򩏖񡫈󋵾􃴾𒧈𣸘󢔓󤎡𣮺򴏈񍇠򗴼𑿰򓫞󵯃󨦋󶏛󞺠񍯜𕐼󂿦򓴨󶦣󫔐󝏊󌩆񌱀񃰽𺧆񳷣񍖛󫏤񄏠𾄝󍝍򉘽󨃒󃸉򼱃󖴋񡏜򍁫󍛾𸎽񪕍󣰁񷎳󡋘񢯖󋊘󍐹𾠽򦪨򛵷񤬛󜈊󙏠񣀨񊞸󽌽󜨇𛵑󯅛󣔼򛎻񡗢󍡠𚠾񇟖𳷓𐖳󨺩󇏟񃖱񋢿󽀽󹩵񛶖򮂓󬪋򚏛򾼠󊳪󮰽𾦦󃱐󹍃󢣁񚎼􇧰񍇭󇄽󈒂𛵾􊏳󲦕򠏘􀑻󌭋񎄾𵗛񋵰񘲃󇵛򪏐񰉵񎏬񺰾𩅆𳸗󟯫󦺆󾯘򴮚񍙥𽔼󋮊򻯀񍉣󢾩򑏜񃇢񍳎󎸼󤂑𣴊񬦓󧬧𰏓󷊶󍘓񣆻󑍰򛶏󠵳󛻞󿯗򘠨񍞱񙔽󃧁񓶒􉡣󍕈𰏍𰦀󍤉񒶻􍿥𳶗򛋫󘇚􏯑𮂡󆨅󾬼񎌟𛰈񌣳󧅼󛏛򀉬񍹃󳐻򌰝􋱗񻮳󬃴𕯚򸑥񍅅򕰽󽧰񳵝𲮣󢄭񋯋󃀅񍯲񍆽򑟠񃷅򑉓󨻊񻏎򗐵񍅷񞤻񦔛񓴥񣚃󉯟򑏘󃍫񍯓񸊽򇞿񃷾򝊣󨦓𢯋񺜝񎊓𢖽񻻇𛧼𹔣󟉯񂏤𞝴񎇽򨈾𸧩񛵵򾬻󧝑󂏘􁼰񌚱󩲼󟵡𓴶󞧣󫼶򀏛𛝫񍔲񯐼򍞨󳶂𲟳󣨡󘯗𥬌񋡒񬲽򪽰򓲼򈡫󰦪򶏗󌵝񍰇𐴽򛃒񣲭𡡳󝙗𦯘󬚣󌀠񿼽򢘝򫱯򘠋󢊔򤎠򴝰󍯲󞞼𲀮󣵞򩚃󪇫󸏝􇂜񋿻򿲼񅧨𓷄󃌋󪗸򹏐񒝹񍼙𶌽񗃦𳵵񃄋󛚫򟏛񨇿󍢇񩸽󌥉󃶔󜒃󜬇򐏑񧸍󎗖𔤽􅲵󳹺󏕛󱡬򚯙򎴭󍠾🤽񰰒󋷗󮧳󬁌𵏥󖜊󎨱񢒽񫲢𛰭񾟻󳲇𨏨𧯞񎉈𫼼񌀛򋵕򎰳󮷜򸯨𠁃󎆛򛔼񬯀󓹓􇲛󟳼򀏢򹣾񌫆󋢾󓲉󃵡񕷫󰣘򁏘󀬤󍮆򖴾񐖂򃷗򒖣󹘄򽏝򨵭񎥹񞘾󀓀󃷘𔨃󒫮𶏛񤙞󍡌񓺾񁈗񋵿񩢫󳋺􉯕򾣷񌿡򊺽󥉡𫹋񟤳󭷔򵏠񞺨󍆞􌪽􀘏󣶌򅐛󮸰򴯗񒨧񍢜􍪽򷂀򃷆򦪃󤾝򼯎򙌷񍦠󣴽󌇩𻭽򊇳󯔮󖯏򂬊󍉗𘢽𦜶󳸢󋢳󩟶𸏙𦰮񍻽񞾽񘭟򫵪񏂓󰹿񣯠񱙑񍑉󯢾񊯕󃬘𯍳󫇈򪯖󶨪󍔒󝮽󜼆򻹏󓣣󳡫񰯢󎦴󌳮򐰽񢢗񃰥񜈛󭇙򠏝񎊐󍉏񱦾񞈠񻸷򰛳󮋾𣏓􃁀񍤅򄰼񗧎򻬰񮯋󟣝󦯕󅵨󍞪񇤺򥠻򓴕󞷓󢉭򒏛򫩏񍱳􂺼󆿁򫳸𰑛󞥚񓯈򩀶񌱩򈲼󌧕𫶬󜱓󛣇񤯙𩴡󎅞񑐽񜐦𫶐񹫓󰥬󤯨𠣆󌣅򕒾񗦌򛸔򔅋󓁃󀯍󥡺󍧙󾜽𖈨򣹋󐫛󔵆򆯄𪭱񌥱󟀽򹾈򣷓񋽛󪞅񋯘󋈙񍋛򁌽񍞦𛳗򱀳󰜘󟯍򂖘񍯼񸲾񆱂𫶱𻂣󳨱򂯛𷾿񌧍񥀼􎟴𛳞󇦻󯭺򡎸𛏮񌜳􆚽󬓉򫳬𫉫󱇓򑯡򲧨󎀙񫌼󷽹󛷯򆓋󾖟񫮱񬒹񍻪񹼼񵓊񻸐򻶫󩒌񴏪𢀄󌷎񹈽󚧥𻴝󚤋󭛥򦏘򤗛񍈀𳢽񅲦󋭕򶟛󫀊񚯛򽖝񎎪󳆽󐾓򳳉󂴛󯙬󣏙񽳠󍵵􋆾򔸢򓵊񹤫󡇳󸯏􅩦󍙪򂢻󷖎􋺘󶎓󳄢񫏘𣐘񌍷󉰾𱥻񻹃򑞓󜜸󝯕󒖜񎈔󨒼󳚐󣲤󼫻󥁼􎯆􊿽󌉶򚚾𰂆񛲷𒍋󅺀𚯦󘔷񌆳􇖽񠩋󻱣񛌳󍱳󏎸󈘴󎣌񃮽󏱥񓸊𘃋󐙸𱯘𸔐񌣀񟤻񭤷򛹠󆀋򹂧𮯚򻁋񎂶󟠽򐟏򣶠򥆋󘼧򍏝󇆆󌄂򀒼󩗣󣴭񅵻󯔋򈏛򻿰񉼦􏚽񲂥򃶲񉸳󤛈񘯄􎿋񌾺𚸽񖳬񓴏󓜣󍿚񫏌󢓶󌭘񣌼򙔽񓸈񈙓󸪍􈯔򃄬񍕻􀔾𛗀񛲣񎯣󌿺񥮼󃼡񎫨󃨻􉴯𛭏򞫋󯐹𸏇󂗁񍃙𱾽􋎟𓷧󈽃󥈽󼏑񂝭񎁅󒚽򹰦񛸣񡌻򢙴󍏜񽧧󎣶򥸽󈢪񋴩󵛻󪞻󪯛񸨔󎳖򯊽🞤󣲮𖚓󻋥𮏦򈃶󍐀򽒼񂡆񫶧򐓋󱘵􎏐񋕾󍢎󌪾񣱚򫹄󭗋󤚋򶏦򞭗󎗑􂢽򬝖򛷾򕑫󣴗򳯘񀰡󍤨񚀾󡣉􋲤򭷋󫩘򌏙𻟼󎀌𔢾񙋐񣸪񼲛󷴖򦯢򑬙󍸡󝪽󋚏󳴈󸀓󠕞󌯁󪭢񍭕􇂽򃁓񋵜񪙳󊲢󡯜𫸜񎇪󄒽󑶿𛴔񼶻󉭎𽯏𕠪󎗤󴂾񰢧񃰾𘻋󖴗􎏡󈎮񍿡󜆼򦗸񓴧򹬃󣆎򕯗򹣴󎮛񑄾񤝡񓹽𫘛󦿾񂯓򸳾󍾁🴾񆩽󫷪󴰓󿲐򂏧򮛙񎴉񭲾𩠟񓹛󞾃󭫺󲯧󕖃񏂄򷶾򵰦󓹏򅺳󽧤𱯪񣚈񎈮󩀾򦌕󋺆󩙋󢤼𮏟񵡺󍨛񧤾򲺓򛹎𘀃󹟤򟏩񇇖󍙫򾴾򃂏󳺡񤲻󯩻𢏣𜋾񎄩򦎼򛌴򫸤񲑓󱗁򓯟򲃗󍑳򺊽󿣅񻷉񋺋󹞵񠯣򺽗񌑦򯮾𗕰񫷃𭿋󲽞󹏤򜫆󍏬􎼾򹏶􃹎򅒫󲧣񝏙󂒪󌧪󇄾󘀶񳹳񀥛󫴅򗯨󒉦󎠎󥴾򶠐󫸡🠣󳇕񟏔󯃳󍁟𯸽𱲡򃸓򄿓󰿄򜯥񄣵󌪳򋬽򹁑񛻢𑺓󱓩󆏢񁓈󎐉󣺾𢩝󋹧𞭋󣅜񼯤􋄕񍽰𢸾񢱂򛺘򑑳󪮾񹏤񕒚񎃵󰪽񹒌񫱑𙘳󶷠򄯩𼙖񎓱𶖽򺢧󋻾𞙋󧗄󈯝򚃨񎑟򫸾񗢋󓸬񄞃󴪕񪏎𥄐󌻬񤼾𘝷񛹇󥯃󤕣𯏣󽠛󎣞𗞾񯡁󋲤􋠣󩉼𧏗󲿍񎂚󒴽򲏒򃷥򆪳󶽉󺏤򩎩񎁉񔬾𳆘󳷎񺉛󻜌񆏠󟶞󍡲󪄾򮻤񓶆𺺋󯖓񓯐󚮬񍻢󐰾󋎹񳺎񁾃󢽬񟏘𻍀񍢿󳰽𢕺𳵒󵈳󭉕򘏗𑽎󎟲󿘻򏁾򃶒󽘛󪉁󶯚󀠁󌏨񫌻񿹐𣷓􈐫󗈫􊯏񨿟񎎸򦦽󝙓􃸢򏻓󹄚򨮾񌙊󍟲󭮾򔂧𻪌򹼛󠥦򅯋񂝶񍖡򨘽𴺇񻵇󺠋󙌞񼯡򁈇񎧒򕒽񂝤󻹦􍣛󌀸𴯊񻂙񌐌􃞼󋄪󻶌񠏓󢧇򓯓􎽹󎛈񃺽𸀕󳷡񸱃󰈞򬯕󞇫󍡤񏒽򳑬򣸜󫝋󶾒򮏁񙵉󎢷񼆽󨂽𫳇󸣣󭊗򬏊򅈏񎀯򀌽򾵈󫷨򴔻󝭞󙏈򈙬񍶡񡜽󤗃󛼨񡊋󓎸򞎿󶙵󍢮񑴼􈸜򋸍񍝳󫜐򉏘񞢿󎦏񳤾𻦡򫶬򚓻󥈱􌯔񘋩񌗽񞠽򳀇󳶟񙰋􄠎󆏜𾊹󍒎񲘽󗇅򣨋𚐃󫥐󹯨򃽰񌯨򚘽򱺥򣴙􌉛󪦦򻏛񱾥󎂍󶪼񂗋򳷚񛪃󲚰󱯫󶷚󎾝󎺾򰉞𓱈񍸣󯢖𶯇𳖭󎴨򑐽򎳌񻹭񅑓󚸀񑏜󁐝񍸖󝾺􅃍򫳛񦉋󨴦񁏥򳁴񍤸󢀾񋐈򻶚򖤋󠅯񝯅􇲜񌉣𽂾񖈧󳰥񨕣󟙰󡏃񥖀󌾖򖢾𛙩󳳢񁏛󟠩󁏙󞷪񋵪񑎾󐢓򓸯񕵣󩹲񒯦󠗜񍁣𖲻򽽵򣷢򘱓󯓒򛯡𦚛󍓢񢌽򊬰󫹀󘼋󛦎󙯗𞂽񎀃󒌽󲵔𛼌񜆫󔘣󂯝򞫥񍰽򛬽𸪛󳲊􄉋󺖐󟏚񭊚񍼪񋸽󷄫񛸃򨵣󪀼𦯒񏆃񎁲񟸼󧕢𳸸􊤛󷛇𾯧􈿖󎦹󖆽񙓴򛵐򴁋󸟌򭯝󗅬󍰇󣒾󪁏􋷄񈲓󪧃򞏣󎔊󎘢񲚽󧗾񋹝𐥣󲾲򆯂󪙐󍜛𻈽񖻳񓶠􊪋󪞜򓏞򻴿󍦴񨲽򵭔򃴾򂘛󞪖󸯘񲼆󍀜𩶽򭮅򓱚𚓋󸿺􀏕𠉰󌡴󆌾񅯨󻶿񘋃󩰐򖏚􇬎񍖄󗚽򢼚􃷇򞚳󮐟𹏙󨟪󍴉󖞽񷢂𫶗񉼻󄦯𺯉񶌐񍨟񵪽򯶫󃸍𢇃󩬑򥏕󝳍񌫼򅾾򧣋󛲽󦫻󢖋򬏙򥖕󋞀󰌼򘭈󛸱򐍳󩭅򔏙󎢤񋽝𗸼󅺼󳴞򲨳󚊎󒏥򲁲񍴋񅈽󁊆񋸯𼽳󤴝򫯙񺏝󍬿󟴾𰺪򫹔󝙫󨕸񺮰򡁖񍑂󐲹󩋣񛴷󥴳󲶼񚯚󄫀󌙊󥔼􀔠񓳣񝷫󤱴񍏚񌑃񍽪򃴾𝰃󣲎񣦳󎣕󓯞򊃾񍫴񈊼񂰠󫲀𰍫󯝫𜏢񲴒󍍿񱲽󟋥󫻈𚔛򼞔򌏞🜙󌭠󙎽򘝮񳰿󿒫󲖤󹏠񒕑񌴾񹞽󙯸񻵶񤢣󣹝񳏎𜆦񎙋𾦼󬂂󓵮𵢫󇰒𯯦𥱸񍂏򓂼򖿍򃶾󜝃󃭴򁯞󷄊󍫸󾆾򓒇𫷅𮡣󬟁𼏝𥕲񍛴򇄼򆑷𛳞󮞫󱣓񎏠𸖙񍷄򳒾򳕲󻳀򟹋󫞾񤏨򓐛񍋶񷀽򳫡󓲡󺋣󞧱񐮺񑛀󍐃񰌼󥓙򃷜񭩛󭪴𣯚򃿥󋦳񈶾񝶃򃳆󑇋󳙅󤏡񷍎󌀠񌺽𡀗񋷶򾒛󛹉񷏘𞃆񎉠𓖽󵷵󳹁󤽳󗖚򟏋񁬜񌢼󟴽𽲷𣸫񍱛󵉵𪯙򑈪񌏵񻀽򘂌󋵶򖿣󷱌𕯟𤳒񎄏𹼽񲮄񻶘򷃋󠘁񆯠񨲈񎂱򉪿🀺򣶫󱭃󶳨􄯨񏾠󍏡󑞽𲎞򃷿򂨛󭣎򇮲󲛲󎬤򆖾񀖚󃸄􄄫󭩐򫏫𜈢񍇟򅈽񟗩񻷱𐞋󣐀𢯩󇍧񎳲򕾽󞺺񋲋񮟃󱑔󿏠󊓅󍄝𼖽򓷈𳸚򀲳󰪳􎏛񒞧󍪸𮸾򃐊񻵧󥤣󴑿񹏢񦣅񎆄󕬽􍿁􋻈𼪃󵐆񣏛𸫼񎉊􂰽򠉲􋯢񠣣󛧦񰯛􁿤񎒑򋴼𦵮򫷉󇎣򽁟񼏚𿈖񅹩򺐺𑟞񣵩󟙛󰍃񾯩𫰸󌽳񈲽󌙝򋴤񥻳󙽳򧏔򮪂󍧮𔎼򜐚𫳷񆼋󥗃򒎰򥜩񌣜񛜼󸫖򃱝󺴣󨼷򚯔󠁆󎤩󓔼򒡺򣶁򈏓󔳥􎏘񉆩񍒌򻞽󰠳򓴰𱙋󡃁󙎢򵧴󍯙󛈽򘭃񣷹󮿫󪈍񨯐𛡠񍓼񠬽𬰥񋯭󓝣󘾤󬯠𯷕󍦹񫔻򭌚򃷪𺾋󰸑򑏔񣴬񍀝􌤾򝪌񛺸󵶓󞔸򊯝򈆪󋊡𵬹󐉭񛱝𢹃󶀵􅯔󚺨񍬯򳪽󡴙􃷞𛏳󴑁򺯨񢧿񎎟񤚼𛸔󃶅𓆋󸟃𷏦񰰱񎁥񣖼󔥸𛸛򬮃󲡎𐏋񚏠񍶶򳌽󞲒󻶆𭁃󳶞񖏔񾐂񍱦򴺽󋊱񣴂򽾓󱓥񙯰􅌌󋥡􌐾񃏗񛹹𽴛󰍊򰯡𑇀񍱿󳪾򤩞򛵀󬕛󽆚񺯦񉹠񍨂򁂾򸂟񣸥򑏫󰟃󹯂񱱶󍧝򃬾𽉘󋺅񚉳󸶎𡯕𜛉񍧔򃮽򕠖򃸩򴋫󶣗񪯏񋿔񎣩󺜽󜥫𛲻񁖋󬑙𱏧񡑿󎅍񫰾񢟵𣸖󻝳󦃺񕯚񫼏󏃢񮄾𱉽󣹙󥢳󮬕𳏒򒇊񍥄񏸽񉆝򳶤򶈣󵂆񆏠󻆂󍌶𸶽𥳰𫳛𛸣󞘜񷯃򽆗񍘻򶺼𽨆󛺰󾿃󋣴􅯘񆊕󋹩􇶼񆳃򣮅󘟻󜫆󯏦󇹛񍉨𗰽𺝚􋷢򆼻󖀭򁏗󜭏񍿨􁮼𽍴򛹁򑇋󷣸򼏚񚒾󍋑󲨽𳄃󻵋𦾛󪺄𰮽󫽷󊵠󡠽򿲒񻶒񾬣󨌀򢏘򉈏񍐀󝊽𺊭𳵓򱸋󓿎򽏙񥎎󍢏󧢽񗏣󻸫󂌻󰚦񬯘򀟥񎘃򾖾񖿜򻷆󱔋󓚫𜏧񯳜󎰾󔶽򗀚򫷆󛷫󲷅򰎿􋖘󍥍񙌾𔤩󻳋󖨃󦱤򻯑󵦱󎑻񁲿𔅵𻸑󅵋󢐕񺯢󜪯󎹎򣒼􍫬񣴘򶩋󰸮򹯬􁴊󎓯񙘺򙊈򣸲𨳫󘸡󸯧񊴀󏀦򳺼󊚅􋻥󌅫󳃞񈏈򮈀󏁝󍾿𧭆򫸑񼰛􀩌򍯨򮡉󎺻򕴽򵻔𣱸񧤋󷯈󚯨𗶇񎒭󯬾𜲯𓬝򘕛󰗋􈯫򺍶󏅄򪈾񷫙󻱑񨆫󘰯𞯟󃨊󏊤𤦽򁑫򻺴𽜛󝜢򔯩򇨑󍕺󖌽􉷇񻼸􊍣󸆙𪯝𳉧󎽂򀒽􃥢񋺊􃣋󬲑񺏉񋾅񍍈񐒽򮧨𻸩󛸛󷱑񖏏󤦻󍻌򈲼󐓖𳳈򶺓󴁪󏏌𮓩񍇥𙠽󸁼񛸓񆥫󱚘𥏘𬿸񍴬􈤼􄈬򳵓򛐃󣞁󮯥񽉦񎊀𐨽󆥾󫷂󸮫󮾱񋯦񑘠󎒦󢶽󧠅󋷘򃈋󑢂󅎯򟹠󍴷򐈽󑾽󃸊񝦓󱇁󩯤񶦇񋫤󏊾񘆝񳹧񚰓󬎩󀏤􇣜󍮶񎈺򁀝󣴕񮇳󴢦󢏌򧅙󍕖𲖾󜜅𛸿𝄃󨭦񽏠񛭿󏈸󲊾򯋁󣪙򅇳󰉬󅏓𩰒󎟓󇬼󃀠󻺋𶃓󮫯󐯤񹸕񎓱𛤾𕗲󻺂񠖻󵊏􇯣񙟔񎂘󧖽򣛴𓵓񺵳󩋌񥯨򷏑󍘆򚤾𙹧󣵸󠅣󥹽򹯣𭈁󎶼󕨾𪊫󋺰𣓳󣴿񽯝񸓘񍕣򦢽򙘽񛶕󞎻󑋼󝯛􏎪󎐋񱈽򿻌􋵃🉣󵷛󺯑􎄼񎑖񷺾𺺐򣴄򣣫󺋵񴯢󣝆񋡧󸢽򣨟񓸔򺠛󰩅򏯒𯆳񍇕󞜽𔒔񃴴򵀣󚃲􋏪󫁄񎋎񀐽󋜧򃷃𓲣󲮩𭏑񴠎󉕑󞨾𛪦񫹹񦸻󠢥🯔񐉶񍹕򝚼􎐉𫭫򻁛󰷏𹯞򥨨󍯕򁸽򌨌𓺒𫨳󮧋󷯍񠬫񌥸🮾򕠺򛴳𿽃󲝗򋯜𝨘󎂜𷨾𤎢񳸝򂪛󲍓񂏄𗦈񍨣񅒾𜇻𫳙񲖛󮉿򈏞񩫈󎥣񈮾󢽭𣸒𓌻󩕯𹏑򠬠񍁀򨖽񝩓𳷊񪿋󤱊򋯩񒶼󌌓񦼽𷆡󓺏𒬫󡀜򘯘񦥋񍢞񞂽񆮎󋹪𸘛󢵏񑯘󊤼󍝑𮤽򶋛񫹧󙕻󹀓򨏨𪸘񎆽􊨽󔷐񓷑󴪣󶍼󹏡򬎝󍋷񹤽󆻏񳸢󫙫󡚽􁏉񩂲񎀫󤨽􃭾􋸳񍘃󔂗򠏛𱎕󍇆򻠽𣎈󫶣񏉻󺟓񓯈󁚐񍤠󭎾񲇜󃸥򺬋󐻈򳮡󡍀󍓼򆚾񷸥󣷿𡃋󣇓񮏝񸓐񎇇򉤼𤹢𫹂򥡻󨲹󄏠򏼕󍨒򼂾𷝵𳻺󜆋󰅠𷏩񟻨񎛸򙺾𩬏񣳾󏖫󌄇񆯞𒅬񍨒󾼽󲞛󣺨򨨃󨈲􉯣􇬘󍥦󏒾񋣍񫺙񕿳󫭫򩯤򾹅󍘵󔦽𚄅􋼕􍂻󳼡񤯥󮗵󌠼񨮽󾾮𳹧򚟳󰡿𵏩񁉀󎌻󠰾񁶰󓵤򀵫󥨕󖯡𡳯󎉎𡪾𫂐􋶾󘭻󵬰񥯕񀐘񍬆񑄽􅠝󫯱򰱣󴅛󋎛񨜹󎇵񹺾񟳽񋺁𞻋󥝯񒯜𢕱񍅟󲎾񖄵󫺉󌖻󦣒񣏣󸌪񎠄񦈽񹻊𫲽񢋋󭿓𱏓𑀞񎄆𙊽𤢛򃶗󆓛󴠁󨯛𪜚񎧍􋒾󈢌󣸖𷜣󻟽󒯡򭝲񍨵򓘽񂷏򋸯񩕣󰖑󒯏򣃁󎹶򂄾񼨬𻲅𬎻󜤌𜯘󾭒񍮔󤜽򦩳򓹪󲢻󶵼򂯎򻩬󍏖󋾼򧤬󫻮𒟋󏔒𗯕񔫠󎈳񀔼󄘬򋸝󘺳󗯎󄏧𳮳󎥀󅼽󹮅񋲆򥨣󰂖񺯫𮶺񍎷󊂽򫃽󋶼򦿓󨎩󖯢򳗶񎒿􋚾񸐒񻷪񂵻󢑆󪏙򨥇󎤯𼮽񏮈󓴥򴶳󦻟𧏘򿵶󎱐𯴽􆅎򓷗񒝣󪥚񄯧򯞙񎑘򷮽񌒾񳵽򠍣󷢄􌯡򬞠񎧵󼪽򣻊򃷥񽱣󳅄𞏌򴩱񏄑𰘾󋅠򳷨򻅳󜗞񹯓𞫍󍣳󷈽󼎹󋳳󋨃󤵂󴏚󆄽󎑚󑒽񊵄񫹙􀔛󱢅󎯦𛄰󎳠򟖾񃝮򃷘𝊻󛘼󍯍󏁏󏁜󂦼򋑻򋶶󮮃󍧺񎏋򦓺󎕙򌜾񇴉񛵐򉣻󈭇󘏄򋇽񎕴򦒽񝗞򣷨𞛛󮏿𡯨񅝿󎝑􂚽󳳶󳲉󒾓󬐳󺏩𘦿󍵏􌔽򮍃󫴌򡦓󬷎񷯛򱵥󎺄񭈽󎥆𳴬𜲳󼼢񌏂񻖁󎦤𷎼򫯸𛸇򳮳􃓛󱯃𲭕񎄼󠲾𡗠񛸜񈐃󴽮𐏃𺁊񍝨񬤾󦷸𫶽𘩳󺡾񤯨􀑣񎡒򳨽𵺏𛹈󪦋󤛃򝏑񆱃󎋗𢺽򔹇򣳝󃴫󼁜򨯫򚶔󍨱𖺼󥑑򛷷򽀳󫱧󺯁󋲈񎏏񰖾𼽟󫸬򉍫󨮥󽯖򸉦󎑽󑠼󛢟񃭿𺾛󹪽򻏅𡤁񎣰򃜽򤊸󓷆􏸫󶭏󳏠񠢪񍈾񳘻󽧾񋸿󒲫󩮩󋯓򙘠󍬵񼢽󆬀򃴔󎛓󫤓􂯤񈤊󍫱󾦽󃸾􃰿𔮛󳍁𴏇𠨪󍮕󄼽񘻅󫵺򲨋󩠲񒏠󮺗񍾵񗞾󉟧𫺓򋕓󰼜𿏈🄑󎰲󓬾򔖌𻸫𰐳󳈃򤯣􏵓񍝓򕲽񱹗񻳁󮫛󼹝􂯗𓘭󍷏񃾾󶧑򃵗󊔣󨓏􋏔򇯌󍜈񸦽񶁎򳯭񜠋󣐇񛯨󀯙󌵎􃄽񪊉񣴬򰃋󘪛󇏢򄎤󎆫􎴽􍄓􋺝𙟻󱙸𫯦񛒜󍊴򁌽򕂚򫺝񐨫󪿯򑏈󴐍񍞼󀰺󔉎񃸾򊒣󽄽򋏜񩾥󍷄򖄾𦨑򛴛󷠛󓭱򺯠𫎡󌪠𽮾𣡨𛴅𰡛󸣱󤯣񥗴󋢀򊀼𣖑𫸩񵒛󳃵󔏖󐞠󍆖񒊽򝜺􋹗򉩻󲦀񓏠񧷶󎥆󲾾𗰝򳸅󭒫󰰙򸯥򢖖񍢼𒘾񎧍򻹱񑙋󣠲򞏖󚀀󍂒𾶼󫈗󳷵󃢋󰯑󦏛󿑳󍔉󊒼򼏢򋴪󋭻󸑝򠏥𯾠󊧊󊀽𢪃󛹅󹎋󐍡󲏯󎁧񎫸󝶽񩌻񫻫𺸳󵽧񆏕􃩄󎞰񉘾󈿤󣶥􉌃󫼪𵏛𲕲󌶹􎌾𺏭񓺍񑯓󤱆򞯑󄐐󎾯񅄾򃣂󳴩𧁣󜤑􇏞󂹷񎇷􆐾򶯜󛺍󊯓󺣆󳏘򡨌񎀴񘸾𐴅򻴗𜩋󰾧򘯋􁌗񎡞􃼾񂣆򻻃򣭣󫹘􌏢󃞿񎃤𭒼񐛊򻸻󔏃󶴷񕏄񪈪񎎨򨴽𾧟𳺋򲡳󫷚󽏊󋤇񎘯񦶽𶽨󓺫􇸃󰘮󕏠񺰈󎛜󘸿𺚋񫹹󡀓󵉶񌯮𶶕񍡖󣢾𴍋򫻫𪳳󺒷񚏪󲐉󎃟󽼽򷋔򳶠󁯃󿒇𨏠𙘳񎓧򨮿𰣍򳷁𐻓󽔗􌯥󈂡󎺚𱬾񋥜򳷎񱁣󳆺򂏣𵙒񎗬񎺾򧝞򓹺󨈋󋋏򄯡񥑛񎄎􍘾𡳲􋷹򔿳󳲾񟏨𓳽񎐆𶦾󣦒𫼒򷎫􀐼􍏋󃮩񎨲񥖾󕖒󣸩򓊣󲀄񫯬󟱰󎴠󟢾񌺋􃺻򚃃󶔱󽏩򗝞񎓲𞘽󸶑𓷅𣘣􀣾򥏫򃹟󍋰򥬾񃈏󣺿񗏣󸅫򽏨񶨚񍨕񤘾󬭾񓼐򻭣󥜠𱯤񆣾񍚯𣴽񝏝󛶼󕼛󘗉񻮿𿿑񍩺𡀼𗚂񳳄򖬋󜖳򍏦񓔪󎝿𨔾𡚣󳳝󚷣󲹶򴯙񺊹󍹊񮀼򼼱񳶏𤐳󵔠􏯜񍦾󋸿񛴼󦍥򋸝񦫣󥶄򺏦򨮋󍨄󶢽򥣙󫶂񌔻󩢤𥏟𾞺󎏧􅠾𕶕򓳵񔃳󨡷󡏥򋷋󎃏󒦾񶶥󳱯󙎃󬵋􏯜󚡹󎨾󞀽𨯊򃵁𢵛󤨠𢏢񘍏񋜞󤌽񆣫󛶩𾭻󶚏𥯔򗁟󍛻𵾽򐪟􃸕񉅓󢙡򝏠򯏓󌓾񺜽򳉸򃴔񄆛󥱺󃏢𤕇񍤸򃊽򶘊𣶡󏯳󩑼򋯟󲄂񎅽󬲼򔕛񃷗􃅓󲤜򐏎򅙐񊟽򠜾𢦣񃸚𣶳󭮗򜯑𡃂񍒵򋴽􎷬񫵒𹜣󣪠񄏄𧳨񌣻񮢽򮠘􃶁󍧃󠒪󘯔󡉸󍢏󩼾𪐖񳷼𕛣󣧴򔏚񒩣񋠡􊠽򷏰󛶍񩀓󮴓􄮳󚡌󎪚󄴾𚕺򃸁𻦣󵘦󑏕󽍼񍩂񋺽󌴤􃸋𬍃󭯊򝏜􋵚񍁭򚾽򻸿𻴜󟪻󚼜򢏞񿈤󍘆󢸽󈾲򳸆򭺓󬐂򥯛򯥾񎜞󩈽񀂸򫱤󭆋󊫒󯏌𦵤󍾋󭢽󤬿𳷾𞸛󕱣񷏑򘜅󍴜𮊾򫮌񫰴󰒻󩽚󖏦𢾁񍼥񽈻𐔚񃱐򝇋󣭼񂯑򻉮󍐜𰖽󌪓󛰚򺛋󼏡󯏑󸨹񍐠򌲽񌤵򳷌򃞓󤄿􆯤󟵣񎌶򰖾򋗂򣵑􎰣󸗿񟮾򸿝񌨰񓜽󐃑񋮔򜝫󴿅󕯫𽃙񍬻󄦽򷩞򃷡󟼃󞻷򄏓󼿃񌨌󼼼𰽜𻷪𖯣󲗋򶏒򚘲󎢷󽰽􄓝񃶠񄒻󮴜񆯈􀢅󌽒󾰽򶖣񳴔񀕻󯋦򼏢󌤮񍃦𙲽񩠊󻹷󂭃󧟰򪎾񟴌񎖮󄆾𾪒􋯪񏍻󵇜󀯣󔗅󍂽󷐽򙺑𳸈񰃛󥀹򩏙󋖋񍡀󿮾𳰪𓶗򧡣󤸲𣯧𺷓񋥤񊈾𚊷𛰤󭜋󯘖򕏟񼹱󍬦򂾾򮅲𻳩򏠛󲧗񤏓򣪉󌠺󕈼󘏌񋶩񲥫󴩫𯏜𷑍񎐇󴐼񽅾𛹉𳂫󑦯򸯞򩐄񎚀󆸾𯼼󣺋󴏋󭤳򹏡􋽞񍂏򆚼񓲯𛶦򄣓󭍈򽎹򫍷񌣈󻄽𱉍𳹥𛔃󙃸𠏟򂥰󎃁󆘾񞫶򳲌󋟣󛎨񷮺𽺀񍰚񰮾򔲈򃵄􇵣󯏪򫯟򈷆񎕘򞌽󄇿򣴿󒨃󬗢񡯞󇿡񎏚􍄽󭭡󻲞򤵓󱂧񡏪􉵵󍈷񊖽􌆡򣷠򻤣󍌸򠏌𬢁񍉎󡌾𨬡񃸛񹣫󲁺򵯙񏷡󍠷𩐼􁹌񫽢񪽓󈺳񪯖󌋷񍞯񑲽󧒳𻹈񩌋󨁬󺏗򤵤󍱭󷂾𻌰򋱗񚃻󰒇󛏞𖦍񎾶󏦾񂹫𳶫򄴣󭒟񛏔𵏩񍋈󪂹󳸖񫴏򏅻󴚱񽯞􌜮񌢯􊚾򲴞󋵽𨏃󮌴󹮾󅆿󍡯󁶾񠐇􋼇񹠻󾓜񭏣𠃃񎝍𭲿𻼥򋹤򃗋󯟨󶯠򤃪񍋻􀶼񰿈󳸇𧩫󰝢򼏔򟑉󎠒󕨽򫄥򃷅񕾣󰆆󞏑󥭫󎁀􂊾񐀇𳮱􃶣󲕭񹯉𘾷񍬄򯤽󣰮񋻩𧣃󜕉𠯑񮧺񌾉񙺼𖲰󳴸󸛻󛸊񽏘󄒘󍐠򕈾񾙇򃵢򺴃󌤺򨯑𸒚󍈚򾤼򁌑󛬁򭯛󦚹󃏞󺉷󌥷򓜽򢦃򣲄󂱓󣬒򶮻񙋖񍀝󮎽򥻻򓷒𦮃󢛈𳯑񽏁񌯶󂠽񶲾򫳋𮥫󬰮􇏐󷎗񍂥󠺼󼋀􋫿񈤳󠔩􈏈𑺲󍓤𓢽𷃉󻶢򆟻󓯖򸯓󁐍񍧘𨒼􉒺󻬭󃿓󯯑󙏔󼔰󍎢󣄽􃙨񃵩񺤳󠟨񏎲􈰟񍀽𢮼򯙐􃴙𙜃󡢴򛏁𞜝󌸳񂜽𑾶򋶆򹝫󢡺𿯘󨻨񍃑󱼽񒣒򳴱񥍳󣬝񿏝𮱕񍋎񥒽󕎼󣴡򄠣򪬬𥯂𰍜󍠐񙎼󌢨򳷎򐊃󨗫򦏙򮈭󍙧򰼼񥩺󋲇񙭣󛪸􆯎𴿬񍞌򗰽򽯡򋶰𓊓󩫏򚯚򰋸񊪔󦄽𤳬򃨖񡌓󭕗𵏔󓮶󌍈􌔽񏃦󣵺򛓣󝦮􅏎󜬭񊶭󇼽𤚯񣸲򂝋󢉣𺯋򸿵󍃄񴖼􅶃󳯰񆰣󱲴񫏘𬞡񍓇𖤻􊨕󛵇󍓃󚩵򃏙󲊁񍟐񯢽񨋿􃷷󚄋򾄟󿯦񦫈󌽒񂒽񯕲󃴉󫰫󦡅򾯈񠕿񍸡󅸽񮐥򳲛𐾫󠑹򔏉􅮚񎇤󿆺󱮶񛳜𐞣󪜳􋮲򭓘񍠽𦼾𜬠񻶩􃃻󩿺򬮶󐒿󍙋񗈼􂯏󣶲񟞳󡗼􂯁󵔇󎌡񗦽񯛫񃰆񠓓󰑷𮯑󨌽񌃲񇘽񅈤𳵵񖳛󪂓𫏗󓞧񍠆󛆻𗉶􋵀񊱳󔃹🏐󵤤󌅪󫌾򰆬򫵟𭺓󝭯򊯋󅝤񍘯􅐼񴸉󛶬򑖻󋓂򲯌򼔦󍖦𢚼􎠼𛵀󥄫󟆡󏯍񛒨񌜪𦆽򔫒󃵤󽠣󴽷򆏓򟂀񋴷񒺼򵌹𣶦󎻣󲰍񼯞󪾽񍥩򠤼񞯓񳴨񉱓󔆦򚏁򴐤󍢅򂦽󯞯𣳽𐛛󨮯􉏑𡆟󍏢𛦽󝱀𓴮򽒋󨈓򔏀򽉓󌷱򗊼򡚒􃷀񣠣󨍰񐯔󆘾񍛵񿌽񢍳󻲴𼩛󡼉􃏡񻩽񍬒󤲽򕫴󋱭񎋫󨡛񓯕򑽠񍽌򔞼򺍾󳶬𠤓󲧣󮯝󜀢󍛺󞌽󭿊􃳿󡚛󆎸𯯘񹳏󍛬򕀽󲗻򋸶񟬣󨨑󻏙􃈕󍞸􄤾𙰘󃶏𹦳󩀭񉏜󽄵񍝲񂰾𛎢󫷐򍵻󨲋𙯈񬈐񌩾򷀻󠲿񛸌󉄛󭯒򦯊򤮆񍌚󄔼񅯝󋶬򱏫󉋿𭏚񒩒󌠆󼠾𗔅򣶏򺟣󧽇񞯏񫺩󍛶󉬽􉟗𓳗󾘣󘻌񓯕񸂔󍠇𮊼򥣃򣷼󣒃󝵤򌯘򅷡󍫔񔖽򯇷񋷣񝿫󫟬򕏜𜳘񍋨򦾼󼚱𛶇򯌫󫟃򱯖󟂱񌼑󞀽󬙞򛷍󻊳򰧬򪏖񭂠󍁨󏆾񋩓󓶯򵛫󯷒𨯙򮥇񍀛𞆽򕌳󋬛򀜃󍒍񟏊󱝺󍕩񼀼񣼗򣵣񥽻󨆑􉯒􏻤󌔠􌰽𙒀񫵁򟞫󠛢𤯏񐒕󋷞񯾻򶢀󋶒󦱛󗻲񐯣󛂵󌡑𖐽򖺀􃴧󥮛󪝔󩯔𽛫󍃨𸠽󩳝򃰘񡌫󰉣󄯙򼌧񍔉񑶽񱡁򋶙򟐋󦤔򉯔󕋽󍎠𲲽񽃐󛳿󜩓󪍁󭏛򞦰󍍾𶸼󊄟󻶂􆞫󩥚􏏁򑇈񎄳򘸼򡻅󳶉򭊛󲸒𶏒󞢗󍮫󞔽򀦋𓷧򂴃󭉣􉯆񘻞󍅩󻶽򑳃𻝃𣰳󮚰𤎶򆨨񌮤򒠻񌺮𻴑􂖋󟋺𗏛񾔕񌂽𯲽򑠤𫴽󌪋󩢓𶏘󄞾󎕱򏨽󋴂񃷍󧒛󜭴򞏡󔹒󍥔񔌽񟰙􃶜󂂳󯖾񆯐򈨡󍙊򾊼򺂝𫲇𳨳󨵒𩯛𵗍񋠫󽔽𜖫򓲆񎣋󩀕􍯁𫌼󎕕󮶽񍓧𻱫򣨛󡔦򋏖񻗓񍦳𘶼󸔟󛲏󾪃󟸕󐏓􈍹񍺗򟞽񆯽󋷾𤍫󷇰񍏟񕭓󍼖𴎺𔸴󳴽𵗣󜗪󷯚򸿄񌢰񺒽𓟐񓶵󒦣󰡢󙏓򐶩󎅥񼘾񗚬񫵩󛁻󑧜񸏝񆓦󍵤򣖽󌭨򳷄𷉛󘢓񤯊􋣾񍀉󲞽󴄭󃴏𔿻󛟝𺯟󥣗񍸮󁄻𴐨􃷽󏄳󰆈򉏤􊿪񎂭𣘽񉝎󃷈󃳫󮚸􎯙󕔩󌤵𓢼󗵕𻬗򬙫󁂃󈯤𸍷󍷔󮶼񿨨򋴋𕛛󤠶񎯜򪆺񍲕񝔽񹬎򃷌񲩋󤬎􌯋񕡤󍭞񆜼򄣔󓶁򰳣󰌼󞯒󨔰󍨀񶚼򾣨񻲮񢱓󤽳񪯙􌥌񍹢񇊽򧏣𛺢򧈛󂎱񾯞򵡺󍜷􇶽񩤄񳷫𩓛󳵴򩯘򮼲񍿝󔈾񔛐񛲦󒷫󯻚񹯑򧉽񎄻򞤽𶿈𫶮񍊫󡙟􉏈𻺱񌶴􅜼񋆗󓸖񼙳󪧧󣯪򪧢񎎬𷼽񋅽𫸽񤴣󝀎񒯛𷺀󍱆󸾾𴦫񃷫񵶻󱽆𢯥񠇮񋮴󭾼󹘺񓸊񥨫󍦂󊯛񌣋񍲁񨠽򒡩񛳡𗏻󤫻򝯡񂊗󌢙󴼽񩷒񫵍𑓫󩎊󷏞񅗩񍡆񨴽񓉝񛸉􁳳󦫁𨏠󽌒񋹇񴘽󀔄񋳗񂣓󘱉𒏙񒃈󎥾򪀽򔮷󣬅򳓓󪶛󯯐򙚲󍣙𗾽򹐈񛴧񬣫󯳉򆏓𳹰񌦉󄔽􋱐𣹙񧫣󫯮򞏕񙁃񍾷򞤽򣳗񫲌𚏋󪓃󋯋񔀔񌆘𣄻􊔌𣳱񲸻󸧚󕏊񨊨񍔔𴘽𢜮󋺐򩇛󴮴򡏠󷠞񍵱󛊽󸞶󋬸󇡫󩽆𳯒􊶬󍶎񊈽𥾾󋲦󒁃󖯊񞏤񹍧񋩼𖊼󤴅񻶈񭱣󦹭󂏒𤈄񍦥􂮼􏩯񛶣󊳫󙳋󥯈񯇣񎕛񺊽󳖎󻱋𿌫󒼘򊏋򯻽񎃔򚆼񀏘󫵈󨦛󯐜󏯛񕾫񎙠𿔽𗗌򣵙󅬳󙐄񲯤򍖢󌰅񜨽𾾡𫰡򹘃󢊛󔏟󅁭񌢭񂴾𜮻𫸔𺋳󤳭򶏀𿯈󍋾𢬼񟕂󓴻󦰫󨟫򟯪򛖈󎊆󜐺󼙉󫶹񃚓󸙓󗏔򳼻󎕓񜂾􉞽󳸔򕻓󪜎􇯘񹳿󍍆񒌼򭌇񋹃󦟋󦳅򆏋𳇝񍡅󟔽񬹕񃶔򥾣󊓭󬏌𔜮񎕚񾎽򫒝򻵴𠰻󰳚򛏨򵝪󍽽󴄽𺓸񛳍𭷣󔅸񛯒񽌨񎉼񴎾򎶦𛶇𧳫󘩵򲮷󁥞񍹣񝢾򝆏􃴸􇽣󸜲𨏂񥡮󌎦񏀽񝸧񻷁𸖛󛸉𫯂𳬘񎂂򓰽򔋿񣸍𝷛󻤽񽮽򺀍󌾃򨰼󈍌򳶴𘧫򼞝𶯏򅁁󋨛󖂽񜼸򋱇󕲛󣏛򽏛򆃫󎍻񂚽󀖜򋱇񕘓󸑃󣯉𾥗񍂇󎀽𨷸񛱮𜵋󢕩񋏘򋔱񍢀򻐽򌶻򛯬󍷛󓨹򟯘򠃪񌢆𿐽򟠠򻶿󙸳󬊠𗯚򯂲񌑾󌌽𪳍󳶥񛚣󨻯𖏖𵨋񎧕񵺽񭈓󓲪񔕫󴟱󡯎񼥝񍻉𴠾𶃥񓵢񠧃󠂭񔏠𴾃񍲁򴀽𺻳򫲑񽵳󩔏󋏠􌙀󍑒󊦽񼵦򛳯񹄓󮗕򻏃񌲰񍬘𘲻򲼀󋳭򵋃󣰂񣏝𜯺󍌇󚀼󙡡󋺊񾂣󞛔󵏆񩧱󌅹􌆼󆤽񛶟󠕣󦕕񊯌񢸔񍨹񠶾񜡚򃸉򹜛󹭳򷏐񮛜񎗾󒖾𘜅񫹙񉢻󝂄򙏜򾐔󎑿𻢼񡐼񃲃񌃓󿇤򏯙𓴫񎃑􊠽𠿖򳲯󒜻󮙹򎯡񨕲󎧯򎢼񼃵򫦪𭴻󩚧𷯘򨱍󍻄򬀾񖛅𳷱񑾃󓒏󚏬򂷪񌄃󕺾򻑂󣹎􋤳󷍍񘯓􃈼󌾱󀊺󆵹򋹠񿅋󶙼򿏧򛅎󎄒򫌼򢹎񋰑􃘓󫷎󩏛󨵼񍣮󡄾󋿛򻶝󃳳󶱶𴏈󵦉񌜖򜠾񦫻𳵥񩁫󬕜𶏦򲮖󌿆󦀽󐸷񣸞񇐻󨫨󑯌󼕁񎕟𡄼𘞞򳶍𭁳󙥤󐏚񒓖񎊣􅸼􏊐򫮴󅴋󲲒􊯞𳯓񍰪𠸼򖐥󛵨򇻓󳜏񈯆񌼶󍤿󋒽򘙊􋲣򫽓󱽎򨯣򜒻񎎩򤸽󧓧􋳡󖹻󵷱󘯋𗿽񍟰􆶾񇓷󻷠𖖣󢜪򳯕􉻚󎈲󵆾𸶲񣷚򄡳󱋾򻏘򓓷񍜫𓘾򒯺𫺍򪃓󶿼𫏥򐢳񍮔􌼾𚈦𻳶󸑛󩧛򋏜񃳲󌉙򃮾𿉅񋶾򅆓󶱚򃏖򂡣󍽀򈀻򸠭񻹍𭦋󮆱򣮳𣆩󎡈񻾽𖻍󳳚򳪻󬔣󙯂󟤲󎉠􃎾񜾈񣶈𺝳󮱡񪏔񊏌񎉷񷎾򜓊󣵱󮽛󾔵𲯣񗬶񎚠򟆻󷖬򻶬𛫃󻿁񼏬񎺦󍥕󣨾򘆐򛸖񤢓󜃔󦏣򛶽󍬁󪰿𨉏𫸬𛛳󷯱򇯛𮪴񎏌󰮾򇓕󓼗𿌓󒜎󰏮󘹴񎣓󦂾򎺩񃶓𭖋󱱧󀏖𭯎񌤐򅀼򊨯򋵧𭎣󪏓󶯍򊯴󍪹򩤾󣸓􃵓􁣃󠄣񼏠𪨄񍴡󷜾𭓃񃳮񆤋󸉬𗎼񦃣񎑍򻶽􍚌󻸥񎢛󸃾𩏩𤣗񌿕󐶾񩌾񋷒򮾓󤁸򐯠󄲤񎡒󃶾񈶚󻰽򲃳󳛖𺏰󣈶񍬧򪘼󖋈󣻤򐌣󭳔𙯗񕿓󌆗󲀽򮀘򣴾񍐛󰏘𹏖񁐊󍣢󡺽򓲉𓲃󵇓󱟆񸏂𐆾󎕇󥾽򼿝񋸩򱘫󱋧𣮿󁗽񍾠𒌾񵄜𳷒󸽳󩹕󃏚򽰾񍜤򼞽𾏄򃰙񯅫󺵖񧯎񟟛񎁵􀖽󛢽񛶮󯎳󨙷񪮕򂞮񌪌𡈾񟞔󳵡򑰋󬔒򂏑󯺃񍧉񃺽񥕃𓵤򑷫󵈑󷯠󄟊󎇚򊎾񜬴𳺅󭅃󘯨򘯇񊰖󎈀񚎼󚈨򛶉򧱋󰏸񻏐𔾞󌢤򅂽񞟻򋳱򬝃󯃿󴏢𵹇񍮴򾪽򋨝򳶼𧠳󺋲򂯘񠑤񎚻񭮽󑫰𛵲񁔋󩷿󯏢񸋴󍖧򵢼񏹟򛴞񣵓󙊾󷯋𮛦󍿖𜼾񨳟򫰎񖙻󡶓򤏚󉆏󋪟򎂽򊪅󛯣񹀋󞒱𔯡򟀎󍠚򂔽𑒫󫵱𻷛󡻂󔯔򶗲񋧻񒎾񅷼񣵃񙼋󬉝󲯤򨸐񍪵򸲽򮠉󛷤񦧋󹮑𤏖𥉵󎪳󝤽󄠋񳳁񃽓󦚑󋏒󦕛񌨲􃊼󹒁񛴖񶶫󡋑򛯞򥹄񌽺󪖾𾄽򋲔򗀣󲝙󫏜𨁥󍤙󔚼󆚩󓱖񌖫󮭦𪯝󏕄󎓃򪰽𼙕񛸝񌑻󰟯򕯜􀨧󍿱󐶽򶄳𛻓󩘳󮢭򟯠򝧑󍡒򁎽􈐫񓶘򬚣󭛀򾏊󿠍󍭉􎀽򌜥𓵔󖵃󙎿󪏜󫄽󍇾񛚼񄬬𣭚񮆃󩣒񵮡򺾬󌐏򄴽𵼤󣶬􆋛󴾁󠯍򏚧󍢪󌾽􈱻𫲨񮣣󰾲󞏟𴹥񍢟񠎽񬶼󛷩󚃋󬶩񅏙󹥍󋫗򟢽򽮹𣯶𒧳󪋾򌯢𰽷񋥒󺄽󢻚󫵹񹾓󰾍򙯍񥺐󌇃򷄽򕯉􃶮񛀓󎶍򮯡򦅓񍃰󌺼򔮅򓶚񤗃󫳦󔯙񴦵󎓴򡠽󒋲򫰷񍸻󝂬𚯝񶲹񍥾󠒽򣐿𛸏񀃓󭏼𿯏󔈣󍿰򅺾󓽵򓱗󦍳󱦟󢮾𹝃󍟼󷦽򓕷񻹈񢪓󣿹򸏜񔒓񎌫򹐻𹎓򫵄𠬛󪇟􈏘񒥟󋬩򿚽􁙢𻲃񏮻󞶮󔎜𰔑󎥏􈜽򾘆򫸒󮶳󣳝񕯃􇬏󍢳󮎽󣯃򛴱򿢫󳇳𤯦󳬞񌨱򿦽𨡇𛴪񎙣򳚏󥏡򳫗󍺹𑲻􀵵񓶞񈙋󹐪򦯛𻏘󎔁񊰾񋆢񣶿󤸳󥺉𞏗򮔀󌱬𞎽󂨬􋸃򒴳󮁀󴏖􃿑񌕓򹪽񇞟񻹗񺘳󠰰򕏑񄲿񎏼𻌼򀙨򃴌󛅃󭂒󝏝𒂇󍑯񊎼򮀂󛮍񆅻󨜈򡏛񏉧󍥀󰰼󴸄󛰩󐸫󊨗􋯑󫝓񎀈𛄾񁗶󳵘񯭓󯈪񝏐򰻎󍎩񃪼󇫊򣵺􀿫󫰌𜏕𰃈󍵠𭖽𿆨򋲍󰱓󬴀񫏛𤐿񎀴򝨾𐥪񋹙񩷃󸷓񑏡𲵋񍖞󴪼󃄭񳶈񄒳󴙯󦏢󷜦񋿑􈠽򵷶򃶿򒦃󰼡󧯄𲰆󍝯񜤽򏒸񛵝򈼃򽻪󄯜𖺯񎊯񧼽𖲌󣴴󾡃󛴈󥯈򌭷񍜝󣜽󘕛񣷨򃋳󢭜󇏆򉩻󌔟󆸽𦨉񃵩𛥣󙾳􌏚󕕚񍂮󡰼񝚼񻸴𐡳󰂈򷏍𣝉󍑅򬒽򥂒󃶊􍨣󢹾򷎥󩅂񎀏🶽𙵤򣷋󝇳󨝤󿏊􁍳񍛔󖐽򡔋𣶆󶽣󗮥񄏔𣼑󌆧𓶽󊷭򫴙򟆋󂃺𢯋񉐗󍐕𱲽𤜯󣯢𿈛󥠺򵏐􆺓񎂄򜶾𐈅󃵶򷒻󦨐򋏘𴉄󌖫𰢽𕾝򓶻񭢓󜺰󜯑󂻘󍠐󊜼󈳇􃶜𦚫󝍶򊯓򅔚󌭳򨄾𘈃򣮱𓆻󩠺󞏥񢫁󎦵󐘽򲊊򃳍򑽫󞅕򭯑񣁆񍞿򨂼󙥕𓮪񩀻󘹩󞏖𤐺񍩋𵨼򿚖𻵎𥭛󦇹򣎬􀷜󌚛񡖼󊭽򛵫񋕋󁀞𾯔򢢬󌮈󭂻򦭯𫸡򚄓󫌂󍮣񝮲󍭁򣖽󾎵󳶔󓳫󩢽󎯎𻔌󌱹񉰼󌰨𣯗𮑋󟤒􉮼󓕨񍁲𨨽󋣰򫲘󻸃󩂀󐯟𘗰񍬰󩨼񰤱􋲣񪎫󨆝󠏔򦉻󍯰񗘾𞃫𫲣񊡻󚪾󶮬񬁇󍥊𒜽񩱩󛵗򈥓󁖼𿏢𫴊񍍫𕮽񖹕򳴇𥑳󞍺񻯖򚉷񍑊𢈼󘰦񛴣𶄛򼡚񫏗𶲇󌠃񖎼򦐖󃮘􂩫󨱡􀯛񻸱񍏩𠨼򦖬𛲔𪁳󔻀󮏐󄧸󌖚񷺼򦬨𻵄򱸫󯼆񆏡򿈸񎆫񘦽𩟟񳶕𻺓󘕗󶮺󅯆񍔕𸬽򸖮𓸺󲞫󗹁󔮓򌌳󍞩𻮼󳧻񻷒𸿛󲡵󭯥񠖦󌷮󽺾𝲆򓸞𳈻󚔟򬯙󇖇󍭌򙌽򶙐𳹂𼜛󑋭򸯔󂇞񌆟􉄾𢨣򳳧󡨻󯔂򝏦񅯄󎕡񸲽񵚫񋸊𶊣󫊏󖯥򾟖񎔦򶒾򟮾򻶀򻠛󊐨𐮭􅻻󎦕񦪽󨌏񻵭𷶣󖹬𭯢𸞽񎓼򚨺򬇃󻺘񄮳󰚡򠏜򓉡񎖴𜊼񨕊󛴀󎘃󥊾򻯘𐿪񍨳󽎼򖂝򻹽񐢻󴇜򩏜򁬾󎌦󷞾𞛔򫴰򅽋󶭑󞏙񻀱񌢮󐮾𪣵𛵥񙃳󧾥򡏒򹰹󍂷󭰼𴆄񃷭󌤻󬩱𖏎񦼘󍙳򽴻󡨸򳲘񳶃󡺒񂏍񘺉󍃡򹒿𰩢𳶆𑘣󙌸򲏜򠞯񌄯󝬽򥙾󫴚񐚻󤋛񰏇񺴌񍉦𵎺񛑤񓶒򒟫󣽭򦏄򘸓񌦘󰼽󤤓𻼀򍉓󮣸񔯐􇚌񍭳􄌽򓇄񃴃񛿳󩵾𔏉󿐃󋿇󩼼󗼊𻳧󧨣󏮍󌎺󢊿񌐷򤬽󀫦􋶗񵺃󨆚񩯣򽧵񍳅񃐼򰶟𻲗𶥓󫌭𺯃򕮲󋤓𭰽򲊞󓲉񺌻󓚛𴏛򖸌񍱹񜨼򍩨󣱶𣔳󠡖򖯑𢴥񌷎񢼼򡃭񛮷𶑻󚂾񊏈򟇐񎖸󵊼󇤱󓰳򑜃󠻉𒏋𴵚󌤎𯶼򰬿󓮧򔶃󡗄񫯙􉯱󎈞𢴼򸝐󛲜򪅓󝵀񐮻𰵥񍁛񜀽𦳢𻴵򉡫󅅣򵏓🰡񊑜󷔼񲂣𓲱󠹫󨸤󘮐񪙍񍦡񱺽􎹻󣵂򴻣󒄰񔏍򮁐񌜐󛤻󣢜􃯜𯪛󥄣󀯒𽴯񌧝𻒼􁞍򫰡󈫃󥇏𾯐󨦧󌘩񑞽򀅾񣵃󘹃󩅣򄏒𣙲󌹜񓢽𕬪򃴛񱌛󒊬𣮻񈐖񌖡򹶽𘼳򓴗񧕓󘫩𔯋󎰈󍉝򜦼󱓿񳲞󌷛󣙜򤯁🲷󍄁񀀺𙑉𻲸򸴋󜬃񛏢򁟡󌪑𵊻򼱳𳱊򨭫󈕟󟏊򝋢󎢃🌽𙽿󣬧𩂣󔻝񦏍񼖩񍝊򹶾𭩅񫳘񐌣󕞊𫎾񘀷󋬻񒪽𞨺񓵆􀃣󛙟󣯏󏲱񍡡򨤼񫪵򫹓򐺓󞁔󒯎񖟢󋐕𚸻󹄯񻸩𠱋󢔧򹏌򺞦󍇮򼜼򭃁󫯎񋉻󇒼򖏙𦮨󍓶󨬾񬊒񃴻񀤻󥧚󄯊󲲒󌣾򼖼򼠯򣲼񗎃󓢭𒯚񐉆񍙎𿚺񌨼񣳙񁏐𐀀𐯌𒛒񌤋򖾼𹑴󓶢񾠓󖤉𷯎񼘸񍀖񲬽󮟔𻳍𩶣󞨣񨮧𰛄񍀏񑰼󔐙񻰿󒕋󼇟󻯉𻄺󌦄򘴼򊕺񫰞𳳳󐩫󍏇󮒒񌶠􉄼򟪔󃴠󨊻󠄌􂯉𒈚񍅕𬶾񛲠𳯃󽕓󔠱󙯒񅀌󌋿󮪼񜄙󃵸𞘃󌴃󘏑𨹜󎉕򓘻򨌧󃴀𫌋󦼈񕏗񷇊񍚇򏠽򳫳󫲂򞀳󛕼񾏈󖢬񍇓򷀼񔅲񓳌򗃓󱵓󢯌򐰃񍑦񿢺򸑎𻳊󆮳󃬘􍎙󫈘񍍾󜾻򪘲򣶊󗎓󙐷󟯘􆔢󌧳𝸼󶨧􋮠󾏳󢣃𐯎󔴙񊿂𨒾𰪍񓳓𘢃򷋹񧯆𱦮󌙳󪶽𚄯򋯃𶑋󣾀񣯏𷭁󌘉򓊼񸛚񛳁􌁣󠵌𯏉𢸘󌗃򶘽𜸿󣴼󂓛󸍤񤯜򌞅󎁬񩠾𲸦󫷒򃞣󢣛󰯗􂻟񎐂񏢽𑕡򓵼􇀣󭱵񹯋𚀙񍮄򛨽񋼉𻭖񤥃󩙈򐏠󎫄񍇘򺒻򦅄򻶨𕏋󷪵񂮹񭵔񎃡񌨼𝺃򋸻󠀻󫌬𺯝򘖽񍳑񍰽󇺖􋷳󌤋󲌞񢏝𝱣񌣾􏈽󧢗󃷂𹂫󝽸񁯑󌎗󍁇󭴼򫫠󣷕􂀃󙛏򐯔𫩰񌧁󬰀𐀀𓷂󛛻󱊙񀯢򮬗񍷶򃐽󟑱򻪀􀤣󩉢򖯘񦕐󍖏𛶼󈫜󻸎𐑋󈶺򰏜񴪙󎚍򗦽𬠹񣱢󦼓󩏠򟯒󈱓񎊋􊠼񯑚񋺅򑜣󎩓򅏒񰲅󎆎񽨼𥄱􋶣򿣳󡻎󽯑𷩄񍟨򎜻򹬶򋶵񝐫󬁣񍯞򎷤񎓠𧎽񍅬𣰚񜋻󕄷󙏙񺱥񍓉񉲼񊳺򳵀􀸣󘴄𐯐񔼊񌿟򈼼𱩤𓰂󆓃󤖖𒯙𐔂񌶾򨐼󉽼󃵓򅌻󡗲𤏚􅙲񌳌񫘽򩢗񣹚􌉻󦕠񤏁󱚸󍣻𥐽𴙹󳷐𑖓󱿬򳯤󄓛𐀀𐀺󽞭򓸧򹦳󌪜򣏐񔐭󌩅𡀼󀙢񳱛񖕛󩡎򘏟򐅾󍁻򤠽򎆋񛴆񱶃󟁌𔏐𴼥񎊷󫎼򽟏񋶃𽕃󰇣󏯟񄞳󌤿񉰼󈋳󃴺󑡫󦝇򥯥񌃾񌍍󌺼󰫏𓲝󺅓󘱕򬏒𱧚󍲩񫼽󗑽񻶴򣜫󘀄񂯘𞖛񉖅򑌻𩒥󻱱󦍋󡽂򼯒񍫹󍬢򛄽񝂵񳴋򘲃󝲟񩯕󧧬񌠥󵒼򟮋񻶢񟵛󮅀󱏁񵩪񋮊񦂾𴁫򛲅󁇻򼦧𒎮󃶩󍜒򚮽𨚝󓵥󀱫󤫐򎏓򄠘󍠷󹬽񨭓𻳪𦅛󗪊󡮷𴃐񍅄򛾻󈣾򛶠􆼛󠘧󴯍𰁄񌩁􁼼򦕨𳨅􌥛󛍨󖏍񛔺񌲛񣦽񔇯􋳀񼏻󧣤򳏏𵄺󉋒𽼼󟖫󫰟𴸫󌥳𼎬򯷧񌣌񓌼􂚮񻲩񜡫󟦦󒯖󙠹񌮠􃠽𵇈񫴳񍩋󛛧󴯖򏛆󋉫󉢼󤃰񓰔򙑻󥎸𔯀𘆄񋮽򡒼𘠲𫲤􁛛󙖾񧯑󓁆󎏴𱪼񍫳񣷆񋷫󍖄򣎹򺽕󌯮🎽񇛰򻫦򬱳󑄆󒎾򗣺󍕼𪸼򭾟𣲁򳢛󙬍􍯘𠉧󍝬󏘼𝇩􋴫󽅫󫄙𐮼񊫙󌭬򿂹󅨉󳲮򅷻󋕴򳯟𫎒󊧺򫐼󵇩򻱯򫘣󙡡􏏑񍽻󉠿󙬼󪬴󣯧𷷻󔳚򋯆򔙶󌖆򓌻򗃴򫰲񙕓󤪫񈎾򴗡񋌦񎊽񊘘𻰏𱩓򳉥𢮰🸚󌥻򩐼󀐻򳵑𶂣󍙍󑯆񹚴񋂪񝚻𔢲򻱝񵨣󖐃򖏊𖔋󋠛󌞺󎁑򓱘𣠫󜉯𓏈򏟡󋬑󱾼񷦎񳲇򫹣󛾣򘮾񵾶󍣋􋄼񢒎񋳣󌃛󔔫򭎺𛜇񊪹󁌼򗵫񓬺򣨛󅄻𭏏𶽒񌋞󋼽𗆆󋳖𻞳󕀜𮏆񸖞󍃾􅶸񙼕𛲽󧣻󍲨􏎈󦃰󋳺𽔻󰓛𣞚򒽫󁱕𰏆񼟢󊓄񤘻򰍟󃲃󶫓󜸏󹎼󢋉󍁚􈌼򄶭󻳅򲛻󌌉𢏒󪄺󋡁񾠻󖳽𛴻󅸓󇯂񓯄񦳃󉩫񠼽𔧐򃬚򁵣󓖀񧯄񦙖󋦅򝞽򲐿󣱦򐕫򹠺󂯂󜑽񌐓򒖽򴸹󛷁񣑃󛉖𪯍񏝳񊣈񟆽򓼢񃱀񘈓󜳳򍮾􇬄󌹓񣂽񣍸𣳰󬧋󙎹򒏏򈎱󊥇󇴺󒹖򋱏𑌻󝯻򧯏𙈱񌖊􂠼򝙃񣲒󃲋󢼼򟏏񊯐񌦨󶾽񻔛򛵯󊢛󡽉򽏊𧾢󌽭񑨻򣰥򻴬򣀣󦤟􍯈򗖾񌣆􃂻󉝍򃴮񎷃󁽍𷏌񾕠󍀝򀬽𬪰񓶅󼳣󘱢𾯛󩫠󊢣􎲼󈙷񛲯𞶋󒹄󡏂򄊼󌳠𐘼󃢐󣲫𠄫󤥊񩯙􇿌񍒕􅸻􁱗򛬨򦊫󟮣󊏅󏁉񍇒񹦽򡮕𛯰𓾻򸇪񾎵񉸴󍊡𗒽󪵞𫲙򖂓󠬗󠏊𓛒󍍠򳂼󙪇򫬫󧊳󥐩𬏁񒗡񋴢󖘽󂉼󫲡𹀫󤰈񛯖󞿩񊒋󅒽񜣔򃳴𽹛󏳃򭏈󔅎󍋍􁪼񰄼򛰁󭪳򘈙񾯓􏥎󍢩󼖻򴓌𻴫𺾓󠖂򉯛󄗋񍈫񆆽🀑񃳄󧽣򮄕򌮽򻙌󋪈򕢽񄦓𣯃𠆃󛈆󱏋󘣶񍒒񍸽𬮡񓲷񫳛󩷬񼏁󗤋񌊏􉐺󻵽򣲛󲹫󑊄󎏏񪰽󌠈𳀼񜤏􃫊𪯛󯱣򁯎󵍴񌓎󡤼򐢪񋯕򕫛󣘥񛯖􆻡󌣴𹔽񵛶𛲉񵔓󐬴򲮼󳬔񌑁􃞼񽻙𣤽􅜓󡝾𕮵򔅺񍌵𛞼򷘠񋳧򏕓򏭮򊯀𞤊񍀄𞲽󁗷𳳴󝗓󦔴򌏍󀌢񌠼𳆸򀖑򳰠񳪋󑡡򩮩򴐴񌢿󘖻􊈂󫱅񼗃󦈣𦏘􊊤󍄯𒠼򢺌򳰔𣢋󣊆󵯂𪹓񍣜🔼𚁺򫨉񨓛󣍦򆮼񙻱񌐯𧖼𠅛򫴎񹦣󓛾󐯗򥹒󍡆򌖼󢘨񣴑񾾫󢃟򌏋𻑼񍂍񭦽𽌱򋰞􋿣󗩣񗯋򆟖񌘥󄈼󴸏򳱈𧩻󩑔􆏍򰊛񍊩񮢼𙘏𛰥󟍛󫀫󏯚񷠩󋫁񉔼𓪲򛵏󵸋󠃡󴎪𦩅󍄲􆆽񾕨򣰖󪀓󩰤􁏌🄮񌦉򚂽񲈫񓲠򧭳򻁝𮏈𞆨񌦃􎼽񏠃񋵔򬖓󨦦񚏄𓿪󌹲򈸼򇢤񳯐𥷳󍱻𐎻𗯦񌆃􎤽񧇨򛶬򩣣󒬈𝯊󐧷󍂋񷮽𽄧𛲗򷳓󠡯񂏊򠚰񌜊󣢽񢍨񓵓𿠻󉑅񑮶򻬺񊚙󒖼󰐽񋴿􃜣󞙛񐏇򹘧񌎿񠖽񣆡󫯼񂶣󗴩󡏋񌔈󍒑򝄽𢚞񫴧𞇛󫂈򣏊񇱈󍑿񋨼񈾳󓶛񉋛󐈵򇏏򻱎񌇪🲼󀷆󃯾􉀻󗢨񝏙񻀵󌩗񿖼󏆿񫯒򓅻󌛿𗯉󆓎󍇂񱄼򨳞񻴯򛺣󢅦򮎪󣞽󍒦𼦼𣩚󫯴󮉛󥡖񒎚񧚜񌹄򙤽𲇞󃶒򏇛󏗢𴯈𴗭󌠅󿺻󏍻򋪻󃞃󏅑􆯔􁃚񋏈󒲹󊶬񳵮򚺫󫀒󚯊򒝝󌢪󊢽񓇝񻶸󮡓󛯷񽯔󗃍󍟙󢰼􅫖򛮵񗏃󛾮򝮾񇪭󌠉󇠼𜗎񋵅񞔫򺌸񛯀󩋪񍝾󐒼󰐬򣲖𽤃󏵀􈯈򕂧񌌚򆘼󟁚󓳝񏧣󋭥񡮸񎠂󍠑򡞽򎊛񛴄𸥻󳛖򔯑򻋓񌇥􇜽𔩣𳷌􇼣󧁅󟏍񸃱󌃜𬚽񄁶񫲲񓞃󭸇񾏑󆩪󍄁򕘼񊷇򻴜󁾛󦠯񎏣󪡛󍁑򌺽򥄗󫯳𯽣󍍵𓯒􍖯񌰝򙬽񘼞򣴓񃔣󲩟򄯋򖤭񌰜󱌾𱮃񃹋񗁓󨁱򊏜𾄼󌢸񤚽󕄙򳶭񈯛򺤋󎯖򅡸󍑼𫔽򔶸𫶄񳔃󫁡󇎭𩤤񍩺󂒻򙏴򛱛򓮓󢄠񮯊󭁄񎑗񃠼􏨅񃶤򺘻󛆗󹯛󅟌󌣿򐞽񷪟󃴺󝺳󏹽񨏐􃋶󍝕􈶾𑦐򣵉򧵓󢴖𝏘򇾢󍬝󿖽񣟂􋶖񧈛󠈤󌏐񄂥񍃽󰼽򹖪󳶅򭄳󣉕򈯑򉖱󍁓󶴼򟩧󓶍򯼃󦸬󨯐𭋭󍂸􇶽𜭓𻶵񸞣󲀓񢯎񇏄󍹲򾶽񊁶󻴨򾉫󝋇𴯌񤱩񍜆񭀼񰒈􃸒𑕛󝻎􁏉񀧋񍙔񄘽󲃬񳴚񡆻󖔊򍯊𶼀󌸯񝀽󐘏􃯥𤓋󛤙􆯋񼑶񍔩񤲽񓺔󓵥򂸳󬉤񑯖􂆚󋢓􄢼󢅑򳴐򠊣󢈉򬏜𨇰񌠛󐤽򡌾򋵹񲟋󤒴񁏙񿤼󍇂󔘽𙏺󛥭󛽃󡮄񢯕򃍼󍱛󃴽񚀭􃴇񤾣󤸭𩯛􈩭󌛱󿂼򿙄󃲯𡄫󀕒􀏊򕹑񌘨𹈼񨣂񫲓󂱻󜘣𴯀򫩂󊺥𞾼𣽒𣰹󀛻󅄞􎯄񣓼󌝄񹔼𒢃񻰷򤻣󈹆􅏊􊎟󍫐򀸻𵁬򫮠򚹫򻀞򎏉񡆞󊷅􊌻򏍿򳰍񢼃󅑬򁯄󇾕󋈜󷦼􏿆񓱘񉩛󊮄𬯅𴛃񌸻򙤼񀔈򛲇򛑛󇞱򉏉􌎯󌴹􅖼񥀷𻯒򃛓󚄰𠎺􈩧񍍏𚢼񋄼򓭲󚜛󖳓񧏆𴀄󋼨󲎺򵇋򻳷񪟫󗳘򀯄񞣴󌠂􎞼򂾫𛭐񭛃󊋙񚯎󋮹񋲿򵀼񩌊𛴆񕁃󅢋󕯂򗕾񌻭񣰼𡻹񳡦󂫓󞠆񄏆򮃰񌕌􈸼󫺤񋳷󪼫󀨋􎯑𢿇󌟘񸴼򻨺򓰅򨆻󘨣񕎻􌞋񌡴􎊼򕪑񳯽򋔓󘅶򱯕񕸴󋜯𹠼𜥓𣴣𠶳򷅌򯎳򸫅񋓗󾤻񄁦􃯘󷴫󌸸򴮴򖁑󋏡򿸼񳥯􃳰􃴣󍝋񴏋𤁹񌌉򙦼𯸑򓪚🷃󛁽񗮷𱶰󌬣򙂼𥀫𓲢􃽳󊻂򉏌𗏒󌢁񼴼񤄝󫳑񅴣󕧢󉯀񨅟󋋛𠦼򉑘򫲕򴡻󑗦𻯈򽚞񊧿󠠻򃍴󫲒񳦋󞾩񏎾񏭴񌾣󆈻󐲦򓰿񈴣󐕴򀯤񀫍񍁯􈐼򈱑򣲩򩅓󚾖񞏗򠿋󎐂򥾼񮙨񃰞񺛣󙙧񶯓󗚎󌆫򹨽򴔐𳵊񤴋󠕛󥏕򄽬񌨂񽮾𵇥񓴌򦼛󇦣򃮿𹲪񌜎󗀺򫮦񫯙񤙃󙷪񙏁򚁼񋬁𐞹󞩟򛮳񩒳󧂌􀯔񟕺񎗂򢎽󈍤򳬥􏂛󚫔򧮾󊋳󌟯𕤼󅸱񳯲򈘫󧓵񶏝򀱹񌋆򣖼󯖐𰀀𐀃󅅠󂎰𾚣󌩂𒘽򏰍򓮄򯌻󝟪񟏑򘇵񍯄𺾽𣵍򳲿󈟣󋦰𚏉󴐗񌘟򣦺񩧚񛻄𥖋󘈕񏯇𹑶񍍲󠶼𪪑󓯶򅯳򠾥󀎪𿞠񋹼󡈼􂫼󓲉􋠻󖜀񪏏񗁉󍱩𺈻𞖣𳱷򮌛󡊮𻯖􄕙󌞪󬌼󐐝𳰺󬡓󜆄𣯥𻀮񌡁񕊼󺜝񋵚򒸓󫁮񌏘󁆘񍳓􅦻򐲪򳲘󜍣󚫠󪏑򈧢񉺖𜸼󘷌񳸛񲷻󢘔󌏓񜸙񋦇󍺻򫡔󫵈򬤛󡔆񬏚򂚏񌾊񸔽񸚶񓳙򡨛󨍚򫯎񊨻񍐤𦢻󃀫򓴫񚤣󐿙򏎿񮟟󍿄𛶼񙚺񣱬򨘳󍿄򬮻򪵐󍀅𥪼𚟱򋳊󃰫󚹞󀯏񵖟񌲜񺚼񣞢􃳩󴻫󠢛򰯉񝋸񌀵􇀽󊉌򻸸􀄋󩸑򂯡𨆂񎁈򍞾𛍏𫳯񂥃󥩋񽏑󳜛󍧏򤖽󽋧𳸏𬭻󛢷񶏏򊚩󍊁򬬻󅭘򓷈񭱃󳹳򴯏򫗅󍄬󕂽򷙧󛺣򥀓󟇢񛏓𐚰󍍴򞪾򏲚񻴕񫽻󫩥񼏒񗦅񍑞򯒾𕰡򛸹񒎳󭋠󳏁񧎨񍟖󡈹񒃩񛷯󰿣󨃽󡏞󑚟񍯘𞼽򝃕󛰩󍥣󢃷󢯐򑾡𐀀𐂽򒬞񛰳󫁻󡀭󴏐񗯻񎖖񧾽򸷓􃳹񬐋󰠤񸯖򂴕󍦬򬾾񆒿񫯉򏠃󪏯󑯨𦃶񌋦񠪽𫙮𓶧򞕓󠇮󙏩񅿑񍄶𱺾󐃒󃱱𹊛󤜇󏯨𚡃󍦖򋢽󷌰򻴺񇽫󛾿󇏒􌗈󌭜񂢼𷌝󫶚񸚋󨎹񧏚񦯴󌓜򊺽񲐱󻷈󂝣󥍗𔏚񛁛󍱖𦪽𲴂񃶏􂗻󬰙𾯔񄹻󍉝𫜼򝔽󃲲󻈫󰢌𴏎􂈱󎗈􀼼𰘄𛷝󇹣󬙟񵯖􏗎񌺦񳤾񉨜񓬍𻗓󯁼󅯙񺅕񋸯񮼽𴖎󳧐𬯛󩗄𹀀𐀀󌦵򢤻򜝤򫴞񪳫󢏔𮯊򬳁󍍹󫾽𭡻􋶊򇖣󯤴􂏇𺃽񌺀𩜽񆜸򃵃򊮣󚬱󱏝򵈑񌮅󶸽򖯸񃵖򜓛󟙋񉯀򮓲񍄊󶼽򧳩񻯢󎣋󳙷𮯌󣃁񊤃𿮼󐺕󳳘񝚃󦻆򯯜򖪛񍸸󃶽񁣷𣯪򟌫󫔾󊏉󻍩񌕫󦸽𭵯򻵀󏐫󠓡򌯘򀫝󌭴񄦽񇊀񣰸𔫋󬹆񄏐񌻉󌻗򦦽򡺁񋷛󃝣󓒁񷏄󎈨󎉉򴚼򗑭􃵔򩣓󚯲𾯖񡰩󌻮򰨽󃬫򫸹󟪣󢣺򢯎򁍸񍣬󃂽𰊪񫱂󼡀𐀀𐏈󶑆󌨊񼊽򧱼񫲌񓏋󖭽񾏃򿖻񋫻󟨻񰭻􋲳󤃋󍅶󢏔󑃪񌷌񥎽𰤃󛶌񯶳󘁿򚏉󚸈񌩇󮊽𜭜𛳰𣥫󛚎񉯃󱇤񌆙򩼼񴅚񓰥񥊃󡇅򡎹񬩼񌡙򤚽񐍄𫲩񮽋󥃮񃮲󗻙󍌬򈒼𛪓􋳙񗆛󖦄񦯀󘟟󌡘򲬸򵱪󫮭񤰻󘠾󟯛􌥍񌎡񷘽󗺡󻳫򜅫󕻐񈮽𷋽󊢦񝖼𿤍񋝄򺂫󃡏􂯕񾆍񋭭𖸼򆾃򛯊򀤋󤎗򮯒𛥦񌻲񣪽񼤣񛴊򓠛򥄗񫯓󾳲񍀇𽴼🇼󫮵󘍫󢲪󽏊󆽌񍔭򘄻􏗏񫲱􄓓󙭾􎯏򓝨񌌴񿌻󳚢򻳖􌺛󙸺􃯉񺽉󊹂𽮻򓛥𳴺𳛻󟪳򘎶􁑸󌶋􎆽򨷂򻭟𓺛򳎬󔯓򏮪񌤸򿬽򛫞󫬸󓪛󜴞񂏋󬠊󋩷󭂼򣄉񃬻򵤳򸂲󶏉򓺩󋷛򿘼󖤙򋴁󲃳󘟩񵯋𤧫󌒁􏤻󴿙񃲹󇎫󙃎󹏐𙜱񌾆򑔹󔓞𛲀𿎛󉌜𹏉񤊆񌶇򊦻󈑋򳫰􀩣󝢑󣏉𕊧񋃸򀦼󖸛񣲇󙱃󙽹񠯓󤀆񌫽󷾼񇋊񻲈򨔛󗋄򰎺򷶴󌦢򀮸񞰊􋴵񳷓󗉔𳎱󩷼󋦰񷔼򑕟𓯸򎚣󝝐󨯀􂲔񌂉󉚼񑘧𫳩󗚻󘽡򫏁򥀆񋉿򑞼󩀱󻬺󄡫󝥎􅎰󖗚񌞀񓶻󈨫󃱒𢦋󔛩󇎱񈑁󊠹񝪽𡕄𓯼񍆓󈱛񘯄񘡱󍚵򹞽򻻅񓲴򍼋󕕥𳮲󽱃󍍨򄌻񏉎󳲞𣵣󅺓񢯐󞨷󍐷򁤽񑺃𛰰񯾣󛤔򘮻񱢐󋞞񹢺􏯸򻳷􂠻󗛑𱏄򀀖񌬓򛼼򭵍򛳳󢣓󟚺󍏁񮸙󍣠񰂽񍕛􋴉􍡫󔃂񊮷󠭈񌱜􎞽񳷧񣲈񘖛󏿂򥏂󡊮񊰵􃜼󞀭򓰡񌀣󣭀򽯍򌅌񍎽󺄽񷔒󣲢𐡛󪄕𥎹􅑌񋝓򅎼򢃴񫱣󛭳󐒺򅯐𔢄񌯃󄨼񜆂񛯡𠶛󧺓􇏏񨻃󋖝󦄼񢨙󛵗򗓳󡮸𘏌𐸾񊦌򁌻񞺣񓲉󬝛󘝒񺯋𞻎󍾆󤠺󵊑񳬿𘘋󌑯򙯒󧴭󌩃򒺻󚆣󓵰򋃋󎖺󃎸򖆉񍯺󿐼򶕍򛶅򭡛󮅄򌯁󨤺󍅜񰌼󋊄򣱽󪗣󒕵󝯈󝥽󌖫񔲼򼔟􃥒򎼻󝶼󶯘𺁊󋊾򽊽𳳄򃴔򼘻󥚓񏏘񀺚󍗭񳄺򙑯󓰛𳇫󎦓񙮮𛦄󍙛򂀼󱫝󳵵󇘃󝔱􂏓𧌲񌧕񲸼򺈄𫶇𺬓󗙑𾎵񙉳񌪅򄰼򰍭󋰃񛭣󗎞򳯊񯺃󋹔񁄻񽿚𻶹񷼛󡖵󾏊񹙛񌥘򹾺򈽳򻵄򕪻󥶔񏯃󍰂񍜟񄂼򲬯򫭇󣑛򴚉􁏆𔘗󌎂󁦻󲷤󃴙󻏋󒵗󹏔񥜴󌥗񈺼􃇮񫰠􋛫󓕃򶏌񱎋󍪧򭔼򲗂󣵑󂧣󙞌󩏉󔌌󋂈󇔼𻨼󋮼򩭣󌛘󹏉񘊷󋝦񬞼񐮍񣵻񯬓󩈆򢯔򖾭񌔭𫼻🮫󫶠򸺫󙉈󰏙򙒈񌟚񙶻󟥣򻴝񿏛󌒂񋏃񽻴󌙙򫺽𩆸󣰅󘱛󥒡󔯘𕈏󌮔𳘽𑅘𫴸񳰓󙳪򂏑𑧮󍄥󨂼𒋞𳲍𐮋󙹡򤏊񃚰񌼥򶸼򢦎񛵿񯺓󘤛򯏒󶚎󋻺𥲻󷕙񛶠󋬋󡐔򡯏󃁁񍑠񑾽񂬂􋵨𡦛󡶺񋯈򇽖󍓵񸎺󒌧󓶄񡡓󡶮𻏅񬭰󍓍󒬼󳚻򃭆񬡳󥇝񥏂񔝑񍗅𱠼󽢍򣱰󒰣󎦝򹯅򂽢񌸺򋌻򃖧򳮉󓭳󀐄𛏕񟑯񍒀񐎽𗩥񣲕񲼻󐡆󭯋򶰧󍑼󌂺󍲠񃵚񃎓󠲻򋏃󃃉󍋿򺀽𻄓񫮜󗨫󓃪󩏃􅌾󌱝󜆽𱞼񓲍򕂛򅸸񚮼򪍙󍊠򝾼񟐋򓱗󡌣󓙄󎯇󼦱񌰭񮊽񆟫򻶭񡚳󗙪񭯋򧆄񌞖񇔽򠇕򛱥򿿃󢖝򉯂򍕡󉻙󷠽򂟿𻯪򷠃󧃒󲯊󬫌󍖉󇲺򴯵𛱐񃷫󘝋񿯎򇖟󊵅򑪼񣣠𓴏󞊫󐲏񗯓򿅂񌈊𼠼𛲿򻲻򡗋󣰍񵏏𿳙񌵇򼰽𝕭𫱽񗓃󑡏􏏋񜀲񋂗򱼺񿢂󣭶񯲛󠩜򠮻򦳯񋔀󧔽񍄞󛶵󹦣򻝛񀯑󯢰󍶫𲞽򱼒񣲮󘥻󨌀󻯒􋝬񌕮󷺻򴒵񣴊󢴫󈸇󞮰𭨂񌱜񘾽񤘔򛲫񶄫󙻬񽏘񶠡󌠇򖰼򕆬𓯦񟺓󉇮񐏆񼁀񌫴񐐻񌹢񛲠󺖫󊫄􃯏򗄬󍨕󟚽򐶱񋴿󷜋󛒾򮮣򘡝񌷠񚘽􍳈󳸷򸊻󟥀񮏒򭓞󋊐󦜼񖖟𻲼𾳳󦲰򥯔𘎳񍄥򇢼󬁼𣶝񌫣󯣳󰯛􁩗󍈫񫰼󄚉񣶯𹜓󘙗񙯛򠵫񍭌򹜼󰰃󃵢󁺋󍮟򖯈񜊄񎁪񝌽󰚙󃰣򒰃󱺶򴯈󡅢񌀝󀤽򼝺󋴗𛸃󠨄󻎹񰕔񌙒򺪽񁎧󓸗񮛋󮢲󷯙񰉵󋢓􄢻󒏫𣶲􇿋󚳲򛏤񽻢񍂚󀄾𤻘񋴇𻫫󢁷󎏍𡏷󍏎􆠽򚳤󃶃𬁋󗾁𳯜򫵰󎀫򠰼񨪜򓱔󇻃󡞸𞯘񱫴󍖼󫐾𻟁򫵼񧾫󚱄򁏒񃜘񍨥񳨾񍽿󫪧􅋳󣆝󖏒𐘹񌃲󢾽󠒜𳷿򇠫󠒫𬏖𷆫󌳣􆘽򔹚󣵉򈣛󪻫񿯝󱘻󍪵񒀼󹱵𣱚󙤫󣉀񄎽򝢆񌨁񿴼󷕊󫴅򗋋󇢼𛏛򖬂񍔷񌌻󠋬󻪄󣝫󞧶񿏍𷒺񌮐􉮽򔠶󓨐𼭻󙟩񙯎𼆮󌔺򔜽󇚋񃷚񞪻󮴝򗮸򣽈󍙨󵔽򠊉𓮫󑝳󡟴󷏘񢷎񎒛񥢽񵲼󣴛𱅳󫮵󸯊􋙗񍥸􂘽𕦜򓯦󓟋󫰙󫯔򠴂񍍵􏈼󖆯򃴤򋳛󡞌󨯂󅼨񌨹򬢺񙎡𫯋񂸓󗠦󰏐򺔙񌧪󊾽𨙋򫬓󞝋󁶑󾏇􆖌󌅡񇲼򬡉𛱝𾱻󍟅񨯅򳙛񌌹򎆻󤓞𣬥򓒣󕙿𙯚𾮶񍋮񍼻񠈢񳱚󂰓󚃾󰎆񑎬񋡈𲮻󕨟􃫣𷬋󒩱󸮻𽹪󍅠򋘼򇬣񋲌򺛓󑨺򕏀񩨷񊮛򜦼𳵩󳲀􍁻󚎫򿯁𤁉󋐈𘎻󺲽򃲙󠌫򴂰񠎸򽝂񌒭񰬼񠕁򛱖񪶓󐗼򶏊򓷋󋧱񆒼񕚨󻱛񢰋󚼊󛎻󙲳󌤊򦎻󵈯󳱙񟿋󕕝𑎳񀀆󌄧񫪼򊦯񳮻򊢫󌥻񺏚񞔎󌅫񐺻򼒌𓲧򵼳󠩹񜏅򫖂񌻋󧶻󳛕򋢚񔽛󢀀𵯄𔿹󌄲􉦻𺈓𫲂򿶣󘡿򎏌𢐙󌑨񪤼𛙊񳮼𢪫󛽤񱏏󡊛񌐓󪀽򖕧񛲗󇿃󋛤򰎼񌔪󌡴񟼻򝳸𳪲򲉛󏇎񦎻򳋪񌟻񖐼􋅇󃴫󥵃򺅧󈎛𭤦󋩑𗈼𲚄󋰳򴂣󚆫󹯁򈾇󌑧񜬼󖴢𫬋򋺻󙢢򁏀񈾼񌝉񁪼󴪟񃰄󗏣󜆓🮹򲫃󋄩𹎼񻖮󛲤񐣣󊝗􃏃񬘐񋉇𪎼񕴂󋱑򻁣󅼴򙏅󊿅񍃇󅠼򥜷񋴘񬺋󰄤򙏄𹋘󌫗𾘼󿆏򣳞񂰋󑒙𥮮𷀥󌎤󩐼󩤂󋲾󄧫󞶗𜯆󻁬󍠅񰴽𞱦𫴄󯞣󘖤󭏆􈚞󍹃򁐽􆧚󻶓𚑫󑰘򜯏󧬢󍷉򦞽󚂔󫯋󙆫󥃑𸏒󐐱󌰓򓴼󨽯𛵲𥫫󢐲🏈𯃍󍩜󮶼򢫊򋶮򆣳󞔼󈮴񮬜󌈥򤄼򹆆􋴲󡻻򼄳󄎲򺱡񍆾󡜀𐀀𓴥󬇃󈋿𪏓󆽾󊰽򢬼򾏜򋴯􀰣󤬗󱏞򤭤񊂲󫼺񳸲𻰂򆑣󦲜򵏃񵅋񍰁𦺾𱴀󃰣񌖳󎻴񔏔󉷲񌦗󙨼򉷳񫴧󅤳󄧒󿯎񼪑񋀳񨄼񺱘󻮜𙤋󑇎𣏃񸖷񌫨𑴼󕈠񣮗񰫛󝍝𲏇󳵞񍍾󯖻򲂔𣭮򽫃󒈰𹏁󿟔񍙃򟞼񠼕񓳅􂮳󙷴񮏉񇶏񋔝򲞺􁷓񋲈񽷻󌪰򖏇򎁾񊴳򘈼񵵈񳲜󾼣󝹳򎏈𶐪󌳣񒀻󇎚򓯫򼛳򒼭󳯐󈉥󌂄񽼼񐀝􃲦񡅫󞞝󄏅񕛏󋬰𻠼񄽶󻬼𘰛󕐈󁯐𣴫񌰞󭌽𓺔񻲮񣗋󏨀󲏈򾿍񌟢󶊼𷰚󳲉񭁓󉰷􃏄𜥼󌞑𜼼􃋘󃲔򚼛󗻪񢯋𤧒񌭾򡮼􆻞򻯼􉗻󦢫𼮿󭦨󌋖򁨼󉩻򻴥󀟳󋰸󞏓񂝀񌹳𬲽𿆦񻴵󢡳󠢴󏏖󆾡󋲍󚴻񬰺򻱉򣪫󥘺񇏗󋲜󍆖󌼼󎃏񳰵񁯛󕆒񼎵񆆀񌜂񥪽񛤈󻰔򺌃󙔈򘯀񤯁񌰀񘔻򱳬􃯊󪼳󊦄𸯉󹶼񌇑􄪼𳡔񛲅񽫳󓾊𳯊򾰪񌥾󌔽𔰙󫲘򲰓󑜓􄮻񀊸񋲶󢪼󙞭𻮨𙯋󞀁󡏓𶭂񌌣򬔻񜱡󣳛󒎳󙾟󽏗𹤚󋏔󊨼򝍈󓲯򰺳󗹽򓏒򳽾񍆴𼸽𰛊𛲫񴉛󝠧𝏘򇳨󎘒򾂽󦲃򣶠𽮫󰠡򅯉󿜳󋥛󩐽񈵀񻯼𳃛󞎁𷏆󛻙񌽆򨖽󽣓򫸙񏦳󫏶𚯛𞰖󎦄򖸼򔵖򣴝󊙳󩳜􄏜򞇂󍞼񤌼񸕎𫷀󿒋󨓁𫯕󔀒󍌈𾨽񀫲񋹗􎦋󛒣񠯛󲛌󌳕􉀽󉈒򃴢򌼣󙘆󉏏򺫬񍹓􋐼󆂿󻲧򠑳󩭴򃯕񧃞󍈱򮴼򇽖󳷂􁀠𐀀𐏝𰆮񍻵򮚼󞬰򳷎񸐫󨣎򄯚񬐍󎄢􋲽𑴚򓶰󖰋󦾳􃎽󅙤󌉯􂨽񂝻𻸸񟳳󦾝𿯝󩶠󍈌򯮹􉉌򳴊󳚫󊚳𼮪󞼪񍉧𘎼󞗨󫱞􃆫󦁥𗮹󴺩󌐜񘺼󶇩񓲤򴰻󐙐򨯏􆅈󊐫󃘼񊏔󫲼򝬛󕤗򎏂򽣤󌩅򛘻򆟜򻰯󿣫󠂠򻏚󭗢󌉍񤠼󌃨𫳁󮆃󔗍󙯈􉊱󍁕򛀺󺶺񳯶𪇳󏖳󁯑񗅿񋬙𒴺𵃗􋨭􆦋󨿲񵯒󎈙󌫀􏔼򓪣򫴯𧤫󎾕󠎴󐘷󌋯򑸼󐀱𻮯򪺻󕙑􉯎񄼚󉯧󨆻𖸕񓴁𥗃󘓀򣏉򻢕񍁮𖲼𩞁򣬿𛟳󄭍񇏊񟹘񋳹򃦺򞯳򳲤􀪃󛞹򙎼󓻵󌼪𿢼𘥐񫲩𖟣󥡤񟏈󗩑񋹘򽠻򃸱񃩄𪸣󦒑󨎾񂔂񌳼󇪼𼽫񋴒􀁳󕏎𩏐󘸕󋠳񓮽򰢾񓭇񴰫󘠗󛯈󩰣󋇃򴆻􆵡񳴷𪑻󜫹񔯒󄙎񌝔񊤽򢠈󣰂𮦳󑧯񖯌󽍦񋮬􎂼󁪼񋴖񾄛󁘞񹯋򱓅󍔖񓐽򄍻󳳌񑌓󜉩񛯋𖲠񌇣򑺼򂡘򃱤򛮃󚉖󍏏񬷨󌭛󰈻񊉫򋵭󐐋󛄗򾯂򀤛񌳦󡦼򻌷󫰵󹮻󒏰򀯇𕲎񋦞񉮼򟬸󣴃񸧛󣮾󁯊񀽲󋾪󞄼󬖎󫴎򿌻󐳅򢯄򧻱񋫢𹪺󬒥󳰳𔠓󛅝񶎲􈛊󌀢󥤼󰡣򫲄􂾣󌗋󤎳𐟻񋍊񲰼򼏃򓱓򖍳󚃓󘏂󢲙󋱼򚂼𠓍񓰨񄈫󋼊𩮶񘜸񋤸󶰼󈱙󣴏𞋋󡛣񜏄𠟱񌍁󼮹񧘲򋮳򉓛򼪐񣮸𶆈󌑭𻾼𑛗򃱜񦙳󊆕󮏃󂢤󌧂򟐽𝨫񣯄򺀻󓊛󔏄𘓾񌆰󅌺򤷎󓲸𭍻򾅼򍎿󅾍󈬏򺴼򷹴󛰞𒿛󠬦򐎼󵌼󌃱🈼񒍮𳰮𒯛󔷯򶎱󞽜󌀔𫬼񃈄񃰣󌴋󌽹񕮹󐱜󌭚񟬻򅧿𣲝񒅣򸟎񋎸񩉱󌶡𺬽𗶌򣴑󦋣󠴭򥯡񹃨󍪎򑐼󐕐𣳯𮑫󡾺򞮯򤒑󍵮𷊻󅴷􃴰𘘻󛶊񔯓򧍈󌣥񝒽􄐞񣴁󒵫󐰂򴏐񟆬񍸱򎮽󒛪򫶜𔎫󒠌󸏘𑉛󍄟񝐽󸬉󻦑򗙳󠓏򣯗󰖠񍋻󣆽򾴊𛶞񸋫󤘅󮏍򂜻񍠕󋊺񠛍򳲮󔰣󰄪󶏙󼖊񋦈󣸼󅡼󣳴򇣫󋺓򻮬󗟛񍤥󢺼𬙡񫴛𱘫󄏈󣯉򐌚񌳺򐦼򙠽񫱇󚪫󑵛𣏉񄰁󋗷񵪾𘏘󫶂􎂛󰞫𲏏𫪕󍈤񪴼󊬏򋷱񇊋󢼰񸎸򥢨񌽁󄂽𲫐󋶨𞙻󪟗󤯒񈟙󌥆𐄽󏻝񋴌񮿓󟹞񜯎򼱿񋃄󠲽𔲊󓲢򬢛󫙽񉏝󹁓񌊆񟌽񧻫𫳙󨴛󔷗󊯋󱪱񍑉󨼼󷑛򃶄𡶻󣑁𑯅􁺏󍁡𚌺󫣼򛴡󊫳󊣭𞮭񊈸󌭈񼦼𫠤󋳖󭕳󨹭񪯙𱞤󌷖􍖻򐈙񻳴𩾻󧈓򬏙򜨔񋄊񁀻񷥈񻴘𿶐𐀀𐮾󌴧󉵇񁾽𒂱󻴳󟶃󑥲򧮹󃧔񌵆󆈽𗉲􋮳񝮓󢣒񌏈񧲠񋁮򸠼򝓛󻴩񂠃󡁙󑏖򧰦񌭋󪴽󳘈񳭲󲄳󢺝񟯊򎉉񍉺󄘼󶫚󋶚󀝳󱤓򅏑􋍁󌮎󲎻󪁗𣫟򲢃󩋯𽏃󬼷񋓌򤬺򱷮񫳊񬑛󣯡񻏉𗾛󍜸󴠽񳳯𛶭𱗓󫨲𣯕󄤓󍣼𿂼򜝙񳸑򋢃󄿓򴏒󢄖󍈠򼒼񠿻򓰴󎏓󧰄񿏀򠔘󍡚𕖼񹊽􃭒񥐣󍨈򽯘񫱍󍆑󶬽񕨆򓰇񕻃󉖐򤯋󂹍󌞹𯈽򩆷񛮫򝪻󦢧𒯍󓀊󍾟𕘽󗙌񫱚𜻃󌨈󩯒񇓨񍡫򋄽𓸇𳴄󕕣󛺯򥯗񬔆󍤥󶤽򜘗𓲂񙰻󠠳􉮻􀕜񌔽򳎽񧬠򓵕񺣋󠺭񱯇񋝰󌨹򖞻񽴟𛯐񨡛󢊰񦯒򬱢󌶳𥪽񴗻񋴿򅶳󕚋񟯌𲂫񌴷򔢼𒘐𛲚󷟓󎊱򘏋􋓦󍑶򘜾𛵭󻫱񳸛󡞫􇯁𵏤󌯊򤠻󌉶󃳙񝅫󣶭򱎷񵧭󍕧񀚼򓽝񃶬񃼋󙙡󾏗𗇧񍓁򮊽𡤸󻲤󯇋󊫌򣏌񊬋󍂹󧈼򽖝􋲊򰐓󤗴򘯛𔠔󍄞򏞻򼘈󃬸𮽣󌸌𭎸񭷿񌇂󦤼󛣿񳥙󾙛󖔫󎎷񶇐󌑷񂆼񗢅𓬇𫣓󍭄󘏇񿤥񍗸󵶼񕼅򛳼􂁓󪖴􉯒񲕹񌘵𽪺񰷰󛴤񚭓󑮻򿯋𹸵񌣩򼦽򒷠􃬑򦞫󟐍򚯏񼟊񍎊򎬼񛆮𳳾񍇃󔼊𰏈􁌔񍈭󠬼𤭪򣰧󋨃󅂦򝯕󍫫񌐹􉆼􏭀𳲦𐀻󞎶󸮹𜧦񊲕򘜼󬗔񳴟񞋻󊓅򇏑񹟠񌷆򗠻󢐬񣴈𥰳󚲀򷏎𬬾󌪇󣈻񬁭񻲜򻲻󓻿𳏁񺌬󌾄񷔼󂀹񃲳򎤳󢈷򟮿򘷧󋬔󱚼󽆌򛬡򾎓󘏷񽯍󮙍񍘒񚌽򐧈򛮓󻉛󜏫󈎺􇰙󌄉񌢻𾈠𓳫󡠓󍏍򖏋񶚠񌘪󤐽񪑐𓰡􃘓󒗜𲯃򷣖󌪡񞾼򏷑󛬫򤐓󙆘󒮾񫺶󋒜󎎼󰋭򫭄򥡣󢢫񿮺󡬄񍃼󝤼򧴁󓱾󭏻󖗜󥏑񠷟󌀞򑜼𿎂򓫉𴵻󒲖􏯃􀡳񊳿𣜽󝀌𓲧񽺻󏦓򂯄􇓡񊹘󜀼󳰦񃲁񺂻󈇩񸏂󪣶񋣯񀘼󼱨򻯳𝡣󋎗𡯅𷭗󌸽򑼼𑲊󓯎𼌃󒈒񡏌𔩥󌓛𙌻󃸄񳰝𒒋󐑉񈮺󯯏񌠛񥒻󋭍𫮠񤹻󔒓󎏇񷾞񌉃򍄼򶈃󛭕󌈓󛉥񕮾񪹲󌲨򝰼𱢥𣨳񟨛󕣘󟏌񕃢񌦀򦤼󂕥򣳪𖕻󡥩񯎱񙬗󋨈򌸽񾎠񣰭򣔻󃨬򜯌𼵦񌄠񮺼򹣗񳳦񒦓󢑠󼏂𥧨񋝋😼󤁑󳰟󜀃󟫳𸮻򶙆񌛽󲺹򁓆󋵸􆹋򨶫񖯂񈼌󌥉󮌼𿍟򻲳󰳋󆱪𚏈򎨬񍜪򲞼𺑁󣮜򙞛򬰣󡏌󧌟񌉨񎄽𝾃񓴙𓈫󙊦򉮨🚒񌘤󌚼󣮌񻰦𙫣󈙏򎮼𡥇񌐚󛈼򙗪𻳪񙼻󉨞򏏃𞒐󋪄󔔼󫠀󳪧𪻫󝲿󯏀󢜡󍐟󈲻򛿨󫫕􀀫󡤛𛯀񮞆񌑶򙞼񅊾󻯙󑳫󕳿𬏋񷃛󌫶󙔻򔍝󳨢򴠳󘁛񪏐𳊒󌴏򌢽򝟠򋶩򱾓󨒫􏯑񾲵񍣊󃈼𠃯𫴨򰒋󓚾񍯓𹛱󌤰򄊽񔈽򻱏􇍓󓎡񾯃󾝇󍽁󞆼򣤶񋶁󍰋󛎲򦯉򈝍󌘊󐾺򿞲񃵰񩰫󜳘𣯔񋽨󌙞󒐻񰹹񻰯񧳛򸦖񄎿򕒄󋡼񄒽𘯱򓦉򐫫󤱜򠏇𜹷󌢂򡘼𯟌򫲟򫐓󑑆󘏘򇠞󍃁󟮻𑜚򋬷򤫋󌩷􆎻𯝺󍭌񢘽𑔫󃱃󗉳󝘔󙏓񂆱񍝱򶈽񁓠􃲎򼾣󈻃񿯉󍸍񋢱𱐽𻰬򃵨񧘓󑛋򲏐򶳢󍎾󙰽񏰝񳮙򏍻󖸋𽎺񇷥󌮶󶦽𥒔𫴻𠺳󕨈𿯋񀢔󋬶򇨼򪶂󳳜񙫓󃨋򬯄𧇣񌁀𶔽𴭤󋪳򥌃󙋸򫯒򧊵󌚁񯼽񞵙򻰱򎟛󨓈򔯅򓔗񍇵𓤼𚿆󃲔򮔫򸉱񓮳񢇋񌠚􈬼򣖆󃵊𝣃󠨏򩎵𞉗񋇩񝢼񕕆񛦉񙶻󙌎򟎳򉁗񍀊󺪼񔩱󳳁񗴃󜆷󯏗𼻶󌮒򵮻󔠚𣮠񇜋󏝗񄯀񷗴󋚮򄌺򲚐󻲠𹮓󛸅񎏑򚳍󌇈𭔼򐙣𓲑󛷫󜁑𖏃񈐍󋯃񏲼𓕩򓵏򔵳󒒴񾏌񚓶󌦝򗨽񁡹񻶆󭹳󡴕󅯏񺤱񍄠񁜼򀮑𣴌󫀋󫖽𿯐𩔰񍉚򟲽񎝇񋴕𳨳󩖇򪯏󿮒񍔰򾊽𘸶𓲩򙻳󬯡񝏗󜜙񍣐񬶽񙸲񫳌󁇻󒓂𠯘񒇞󌖧񺰽𦒑󃭋򡕃󊌴񿏉򴕌񍣗𥾽򘀙򓳴򢇓󘇰󝯡򮂛󌷫򷚼񟀎񃱲򂘫󦂡󒯖􍊦󍛑񛸼񘍡񓷆򴥋󡚕󘏓񑢅𐀀𐀽𶆇󛧡𩲓󧝘󷏠𮖙񌺪􆪼𭉂󣴋𛊣󨶠𿮹򚄇񍈢󻐽񆓺󣳩򓀳󡢅􊏞񾫏󎈝𐬽񆙓𫶧򧐃󧪍񶏖𡄳󌠊򊒼򕷎񓧼򘘃󐦢񞏏􇢄񋹞󹔼񈸋򣰽򞰋󜳄򃏆񥮱󋡾𪜼𯉽󛱸󘹋󐫤𙯅𣈫󊶖񒴼󄰒􋱡󊅳󡃑󉯀󬄛񍀵񑌼󑄱򣳏􃒓󚖴򨏊񰼠񋡠𐬼򧯂򋰒񭦳򶕥򛮿񎿈񌝲򪰻𿭇򣲋򬩃󎅍󋮾􌗍񍙡񨺺񺮄򳫔񂲣󒨷󝮻󨯘񉋷𞜺񸚜򋳆󕏳󥞀򿮻񀊸񌊎󬤼򹈚󛲧񒵋󖨖򳏍󱝏󌂽󈬽𖼲󃯶􋫛󃮶򖮱𽎺󋁅򶄼񢔉򻰃𺨋󎹝񅏎񄤩񋣎񮌼򧭹񋱾𶦓󂬁򯮸𢕫󋵻󿪼񡛿󻱓񺊓󠣔򛯍󿥾񍏍𽎼󀾘򻴂󒙳󠺐𫎼􋢕󍈞񼾼󿣲򓰞𘡣󑓶󴮻􉅃񌩯𼺽񭔘񻳚񜵛󋄤򈏄򠁲񌨛񥸼򵲋𛱻󦞓󛄧򠏋󠣽󋵪𰦼񨮾𳮄𩉻󛱙򡏑􋠧󌊩񡬻񄖂𫱦񷂣󄒈󼏘󹪃󍀁𫪼󬲋𳵓򱨫󞪏򹎼􁬽񌋯򲲼򂯿􃵠񂬛󋌂󈏁󊬲񋛺𭶼򗟦񫬬򶒓󡓁󮯑𛃖񍜰𯔽񡨀󫧓󭈳󡿺󡎺񦽍񌇃𮔼񫦿𓭏񥤃󩷓𧏁󶛉񌼴񭶼򪷆𫮼񢱛󖭞􂯨񫸨󍛋񡈻򊚙񋷛󅢳󚞔񞯜򫂏񌼟󼊼򹩣𛰎򼾓󩍥𨎨񼺎󍊲򠮽󜽅􃴦𾒋󙪏󹯑򺦳񌼂󲴼򰧺𓸐񷝋󱮹󗏚򖪶񍥡󰸽𠱪񋵶󫮻󩐢𰮸𼁯񌖬񨺽󁬟󣲊񾊓󉈰𴏘򖣣񍘢񷰾𐅗񫵰򂉓󖩬🏚򥒿񍓀󝰽򣏂󓳤􉈫󡔐񹮸󣀻񍢴𴆼򕹀򀀀𐀃󢕛񓏘񨘜󌇯񟪽󂳳򃮄򎬳󐬚󜯝򜮞󍣝􄐽󗓝񻴨򌅫󟄪򴎾󔄶񍉖򵊾𛧌󫮓񠛳󕕴򛯒󼚒󌩳𗞼򚝐􋰭򧴻󄺇𹏉򻎡󌔩𝦼󲅓񳱯􄲛󌷄򡯆󍮜󌚔󡈼򤳭񻳛󚖛󠦆򖯋񅁝񋵆𤶼󴞽𛱫􌞓󉄹򷯋𤊗񌜸𴂻񩯠񫱔򂆫󰁎򡏇򡠤񋽉񪢽񅶈𳰍򪑛󝋁󔯋񱇤󌎑򈌻񬞣񣮆򌨋󦛱򘮫򳤧񋨚򕰼𥏺򫶋򹏻󠾏򨯇𹷏񍁁𹆼󎃶񻰷󌎻󖺐󛎱񨂡񍅬󓊻򿱹򓲃􅴫󛂍󒯀𒼘񋷕򎬻򽗐񻮁𤍓󙒯􎏎􄒴󌐋񲰻󉛥󳨹򱹳󠴭󧎸󷈂󌁅􂴼󙤑𫬋񮫣󑿬󢯊򥾠󍄓񢖼󵩰񓳊󴂳󚛶񂯉󎾷󊧏󀶼򅁙󋫺򞱫󝬬򍏐򘌎󌶵񈠼󽕁𳲫򫃣󍡨񷏂󣠣󍎆򮼼񖋹󻳏􍗓󎤯􀎸򽁧񋸣󽾼󘎩𳭧𯺣󙛿󇏛󁾤񍎌𭲻𙩔𻰭𔱳򻸡󖏈򥼒񌁅񏂼􇴆󳵓򵣋󚊍񱮞񊁏󋭄􂶽🇿󓳃𚯛󒐸򺎹𔼯󌑁򄌼򜺌򓴺򆔃󡩚񷯊􋫾񋐅𙒼󧃢󫴍𦕻󋦰񝮍󢂕󌴃򘌽𙥐𫫃󉡫󗌉𯏂󈋦󋫽񌸻􃑕𛵚𻏫󑓹򩯀񇘣󌥑􂲻񼶺󻮧𺂫󠑹󡮼񧎢񊧌󅼼𘭉񓮕􃃛󁕆󎯉󠵴񋾆󖂼򜱈񓮪򡃣󂻏󾎻񤘴񌟟󋰺򼑼󣱝𡼣󒩑񿮼򖂴󊧠𐬻󮟅򻰺򎮛󏇃􍎩񒞘񌬪𢸼󾐟󛰉򇂫󚝢񳎺򐌼󉮰󟒼񆃮󃪐𵧋󊟕󽯁򛝉󋲌󝄼򝒦񓯰񴭣󙸎񊏁񍑖񌹹𬐼𡠳𫮅񇾫󘧛𑏊􈧋񋊰񟸼󑭘򓭝񷲋򾿿􁮄󼂯񍃦􍪼񕔐󫳓󭼫򈗞󒮿󝁋񌊢󕄼򴛪𻯊󘒛󈎯󩮲򜌒񋮪𠘼񑲲򻫴󄁛󊏡𑯈񋞞񋃜𶘼󭣳򃲋򷙳󂛏󏯑󎧩񌬕􎐼􈒑򓴍򚱋󱜥򣯜񣉔񍁸񤈼󶕙𻱴񡾣󙖟𼯜񐉮󌈘󞀽𛹡𛲳𮶛󡯕򛯋񁴟󍭃򚤼򵇶񫲨󫨃󥭳𨏜􃎐󍸑󶾽򦛆𻱽򺔃󦰖򬯅𒚘񍰳􏤼񳒐򓳁񿚫󡅼󜏓𥧅󍱲󋆽󎣶񛳎򿉣󡜯񙏖􃪖󌥼𚰼󱽫񳸎􋚣󪻊󔏃񚀖񌻆󷄽򀏮򻲑𝽻򽵧󽏉𶗙󋼒򥺼󯸠𛰬􈚻󂡒񥏋󙶮󌉇󂊼񲛥󋰔𾺃󀺥􈮲􆍱󍼨󕚽򓨾󋸑򢢓󠨣񏯒󣊺񍈹񱢽򋄉񻷐􄝃󃈿񉏇򂬹󌮤򉖽񴰪𛳘񿵳󓹾󎏘񦉒񌿙򸨻𩭺񓴕򫋫󟻕𘏑񪆙񌻍񼼽񨈲󋴿򪰃󧎑򙏀󪲋񍃽򸲻􋜦𫬤򏴳󩢦񸯚򞍯񉩐񆰼𫜜򓴴􅅳󏛾񼏉󼑷󍈵𗖽𒒶򋳍󿽻󊤕񵯃񑧘󌇥򁆼󮺾󳶿􈊛󑎾򂯋𮯡󍛋񞶽򳍸򻷄񓖓󧭑󁏇񨅭󋷨񽚼𙁀􀀀𐀋󦁥򒯎񽚊󍮛񒘽񉈦󋰓󢖃򾬒񛯊𮲌񍆸򫲻󨝉񻰁򞷳󤇥򥮱񰛥󋚈󻐼񵗖񳳎󳬳󙜙򋏁򜴕񍹻󨚻񴖪񓳼𥔓󙖑󿏐󹚺񌠥򠺽񈳉񃴌􃆻󖷻򺎿򻡽󍡏𑆼𔻰󛨍􈶣󠉖񊯁󵽜󌲭𳚼󁗏񻵉􁀣󓷹񗯍򒤍񌃣򃒽𮿻򃴪񸘻󫸍񱮱󦸤񋀅򂨼򐞊򻲎󰢃󢄕򪯐򲮺󍣗󇼽񆴜󣯚񽬋󝐬񜯛𘐇񌴦򙒻򕏖񻶎􃊋󠤱󐏋󓼌񍕱򪤽𹡚򻳠󕒻󠆰񛮼򪰻񍒖󻂻򻣚󋳒𭉫򵱲򜯓󊛱񍓠񕔽𓋖񻴢𷯛󢌿󶏉󧩊񍀅񚜺󭸋򋭜򊾻󦋸󥯕򟅧󌿉𧘼񃌭𫴝򅺣󘩑󁏏󲠰󍔱򐰻𔠂󛱎𫈳󊪖񦯓󠾕񍓟򶴽󹚡񛨫򴃛󥲼򙏕񎎰󍀵󣦼󘣧󋲮񲆳󫍏𴏉񇐥󍀘񉤺𣼓񋱊󍟻󮌚𝮵󪂡񍏺𝊼򷆏򻲊𢹛󃿫񣯋񾨉󍗼򧜼󬔽󋴵򍯫󟋆𻯒򜜘񋾰𸈽򧸩򳱰񐱓󨼒񣏘򍏰󌘞󿠼󷆪򣶊񴛣󟓋􎯓񚓷񍌦򲊼񻜊񃱦򧑳󪠩𭯏󻦠󋪷򌤽𮸭𳲛񱟳򽐣󃯐􏞔񍖋󕘽򞴫񫵄򪏋󛌴󮏅񣻐󌛏󪔻񘁼𣴋򥀣󤶼𷏏󪲕󍈡𫜻򾉋󣷆󬛫󤿷󻯍𩷋񌢨򩶻󻂻𛫤󶛛󘄙󉏚𩽂󍽶񀴽񅂕򛲿򂶓󔹸񻏘񖶤󌪲񸰽𑽊􃴆񳵓󤰝򜏊񔆿񋽍򡈼𺦗󓬟􃂻󪐑𺯚򌄕񌗕򧢾򈂗􋵭󳄳󑹃􍯉򱈙񍕭󝪻􎍄󻳌􀉓󥫱񖎿򠒿󍎣򋴺򶴗򃱓𰲫󖮥󫏂񇡗󍭇򭎽񈋣򫵳􊁻󪳀𮯖򌡞񍃆񝌼񐻈񫶂􇷣󨎊񐮻𣈧󌿦􇞼򫤉󓪰􀉫󝱶񂏘󓩓񍁈󛸽򸠾񃮳񘙻󧵅򀏅󽠊񌏿񕸻󰑃𳬦򒰃󖡅񠏙𿧺񌾛􏔽񔐗񓲵𙊣󙂟񁮾񥹏󋥼񷖼󕁗򓲉􃜳󣾱򞯀􅘛񌀏󈂼񄘜𓯇𿬳󜬹򊏆񈾆񊖦񣘽򷲁񳪓𓫣󜮐􇯄򺔉񋅛򊲽𡈚򋰫񳕫󦢳󚏂􍙾󍑹񉪻򍮁􋳡󫟋󘯫񍏈򚳀񌠜𡪻򔾸򣩉󻜣򺼖𳎮񙉙񋢘򪮺񨥭񋱞󂖻󀊻𑯘򺨼񊻲򜎽񎬥𻴻򅩣󖄥􇯃򼗩󋧰򛦼󽧰񳳒𪫋󊶊𓎹𘻷󌢍񸢼򤀫􋯮񿎣󢭑񾮹򂓇񍭄򕦻󣄡𛱓򀍣󑡲򙯂􏜅񋖄򰨼򺑠𫱼󏾓󦡊󽏅󣯯񍁢󺄽𮫵󃩡񌛳󐩬򙏌񯘣񌲫񖼽򑳔򳴳񡧋󦩔𣎮𡨂񋠇򋄽񪤲򃲺􆚻󡽿󁏔񛭭񌩒򶘺򕽫񣲙𤬻󛘪񀏅𔡳񍋣󢂽󐕲􋵙򗵓󙆥󣯧𚭍񌮩񔞼򾌩񫱂򋤓󕓽񕏊񤼅񌤈􊐼񿗩󛳔𥌻󪇕𹯊񑩬񍃐򐘼𭎑𻱠񆪫󭠖􉏏򴲐󌿉𴔼򔪾򳰹񻘋󑸴󷯌򤥁󍛡񸜼󝌅򻮜򭴳󛙲򻏊񳜈񍀕򆰻𴀿𳯣򸅫󡦘🮢𚸆񍂟򣮽𪢦󫵁𞒋󖒜󈯁򹮎󍜚󣲼𕹉򓴻󷷻󙹻󂯈󁄚󋕔􅀻􇼵򋳥񾅣󆣎򘏈񫿎󍢎򞞽󑟩󣷌򓦛󤫯񢏗󟅱󍖿򴆽򆫄󓮌񱺓󞇭𛯖񐦈󍥽󆖻󑂏𳲪􁆋󘛨󡯘񜘑񌢠𱢼񇼢򛳱򥐃󲁫񎯓󎺎񋭮𼨽񺖢񛴲񮆃󡀶񫮺􆝜󌢗񑶻󘖜񳴭𼺓󢬘򀯎񗴎󍁥󈂼󗂂򣮇󹀳󞥺󰯗𸱄󍠘򣮻򉄒􋲆󢿃󥡦󬏜򉡃󍩯򢢻񈏺񛦟𢳫󜏜򯯙򒜺񌹁󩒻󴚞򳰝񣜻򿃸󮏒𙅆񍧯򩀽𶫈򫲜񣯛󘺂񗏐񉥏񍅼񤔻񮠁񳳱𥟓󘿔􃯘𢁀񋸧򼞼񗫧𓰴󩢻󐭥򥯀󬕼󌭼񪎼󭐙󋱲򠇋󗐋򗏌񨉞񋫫𖆻򗧪𓴰󠧫󙞅󟯉򡢵񍡝񊮽𡧯򳴓󸫃󍦷󟯑򙠃񌓨𔘼𩪌𫸳񁡋󀡟󴏗󮈱񌏯󣨻󰑱𳯎񱗃󞌳񒮧􋦂󌉠򢮻󨈡򛲴򪰻󙆋󙯕󪩦󍎊𮊽𾣴󫭭󲻓󔐏𠯚񵆂񌳈󀂺󢹚񛴃󳫫󩼦򽯆𫬾󋱈𳬼򛎷񃱗񏳳󔵐񂎿񂿕񋸫񢤼񽼜񃶦񣼃󣉊􄯕􆎷񌡒񚸻𥧬􋶪񽖫󜮿񰏅򐙖񍣫񔌼𤭒򣱚񠡛򮤗򃏉󞫙񍐢򺊽򐇷򳴯򡫋󣈵򴏑򎿴񌚾𠴼􉏦򋵻󖃫󡯉󬏓򔂀󍏮𠪽𰍝𓶗񕄋󓖧򗏓򧴑󍀘񣐼򠺗𳷎񫦣󩁳򗏗񒒬󍒡񋺼򤻕𻰒򻖛󢊹󬯂񞩢񍇮󪶼󌾭󳬌񐍓󙟎񃏘􀲪󍢁񴤼􊅩𳲁􀳛󧥚󺯏𥐬񌭽󛼼򐔓󻵢𻙋󥎜򸯖񣌭񌧆񶰽󑭁񛴩𯀃󕪠򢀀𐀀񍃥򑶻󬇍򳶇򻼓󯝝􈏊𸶐󌒃񰔼󸀖𳶹󧻻󇷗񚏔򌗟񍍦񣴽🉗𳴖򩒓󬵯󃯡􊾷񍐄𗾽򭩣󣵤󳍳󥽺򻯁􋵦󌯭򐺼񷣟򻱉񌇓󉚘񬏍󞥑񋺯󭞻󤮢𣱼󨮓󒬓񇎚󙱌󌼈񴔼󖲅򋱞񊌳󞸸򜮰򓖙񋽍񏈽𢍄񓶁𖫣󢰸󨮫󟱎񍡌􁾼񃊥򳳜򺖃󜀣򍮺򋻻񌒙󤠹􎌇񓱤򽨋󏶔󣎘񗃔񌘣񌈼򷮓𓭹󧛛󓺋𷏒򘞘񌣉󄖻󥨞􋱓򾧻󛘔򄏇򖸚񌳘񞔼󀰨򛳏󇪫󋌂󈮩𖍃񌁐󎞼𬆠񫴈񏬓󛹐𵏑󊸽󋌌񓾻񄴱􃭿񯪳󕔩񠯁󂾬󋦡𒤼򙣙󓟤񎕃󗅜򷏈򆴟񌧖񦂻򮶏󃲺򆙣󐷠󠯂󟵍󌹶񤺽🟎񣫬񢛫󐵠􎏒񖈕󍁐𒌻􌸩󃳝񾨳󍂙𞯘򾳣񌱣򐼼񆆓𳳼󰥣󁶫󕎻񲩶񌶸񕆻񄱐𣵙𖀋󛫺򈏗򬻺󌛐󇮼𬑷򳲵􏇃󓋔󙯌򃖦󋽖𡀼򴏘򫱙񍝃󒴃􀎰񄔎񋪦𿖻󕴏񣭩񓑃󢾛񶮾񳞤󌿅򰼼񿎻󫴮󔀃󜭜򄏒񔖬񌽨򵺼񬀊򻮳𒮋󉇱􄯉𹼫󌕋񲂽𓊙񳴃󷂳󝁸򻏌򟘺񌭇𧦺񆳾󓵂𙿓򲰎񣎷񹰍񍇿񡌼𰢩񓶑򔖓󞐺󠏑򺷑󋼷𺌼񼫔󻵞󦰻󴡖񟯙🚱񋿯򺞽򐼓󓲦񜷛󭅼𹎠󍒬񌤴򼒼񨕬􃷵񈯣󠑰򸯛󑁬󍧳󋴽􅆩󓬃􇢋󙖣񷯆󕛥񍪙𮴽􄇊󛶈񢹫󔱄񑏌󚻗񍩣󷢾𕃃򫷆􊷋󤃕󟏃󮀉󍓓񃨽񖯣񋷖􉈓󨲰󽯓򵾓񎂁𮎽񂀫񻶏򴌓󱔟𞮬𿦎󌬺񥸽񫂆𣭟𹤛󥂧󠏗󒙷񋫼򔄀𐀀𛤔񰭃󜖪򻯕󳕻񍘾󁤼󺠠󓳑򏿫󰮇𨎿񩂝񍨥򗪽򡑱𫰜񟥳󠺈򦏑񇤯󍣌𳀽񌪝𳬩񧘋󕯍򔯏񖱡󊡝􄶼򭮍󋰃𹔛󇆘󷮢񯦝󌿱󤀼򷣛򫴚򋧃󠕢􍯌𦒥񌕁𒚽񸹕򫱭񶕻󙉩񫯐񜊀󌅫򴖼򾬜𣮵񁃳󕒨󲏑񿺡󌅿򰐻𛤣񣰨񅚓󡵺񓏒󀫩󌸭򓌼񧖅󛰦񝤛󚛁򋯉󌭵񌑂󑄺󭠾񫱅󓤫򯢚򴮳󫂛󌋖󹎽򧼱򫳡򳠓󐂘򽯒񐇛󌅯󀺼󤕔򫰕񕮋󊼌򥎹񾟗󋬁󭺺𻅷󣳳򇀣󛙇򟮬񫀢񋥯󷞼𾶯􃯕󧦓󙀨񸎧󻶍񌅵򾦻򩢊򣱦𺯃󃏚򘯋񛔆񋊨𼦺󭃎𫱲󫹃󞤫񓮸𘬨󌺟񠜻𷬏򃳤𵉻󓸓򋏈򙪱󌂱󱢼󢨈򳰨񺤓󑁳􃏇򯑜񌤲𦀽𔑃񻱲񼌋󞌦򻯒𽁂񌆪󿂼򠻧񣭡󇞣󛣇񮯄󄤥󋸕􏆼󙆁򓲉𷯃󨥲𤏙𺣤񋇮𻀻󈷘𻳲󝬣󑵹󖮹𱱈󍃝󨤽񼾠𻳁𪄋󟣈󯯑𺡧󌲞𼐽𓸰􋱱𵉳󜶤񙯄􊳘󉫽򹆼񅱁󳱢򏘻󚍡򍎴򁝪󍓐򄎼򾲀񋱁򢚃󍃥񏮺񔞿󌫀򈶹󷣢󋦭񬽃󘱴򺎹򂵏񌖢񕪽񬋂񃨺􇼛󗣵󶎣𷎗󋙂񚂼󱚱𫯂󾂃󕚾󚎩󮅰񋺟򑜹򾛾񳧬󀵳򼝆󆭜󏜪󌣂򵮻񫹕𛭋򭟣󚒚𨏃򂩐񊴁򘴼󰧜󣮾򝌫򴶈򇯃񋓈񋺘𫆻󜾼󋮗󾊳򹂒󢏃󊠙񌀦򩲻󺤏󻴄򔙓򱭓󓎲򺄽󋧆򽨻򲇼󋬫񀗻󗙢𦮴񵻅񋣟񑨻􁘈򋪿񬏫󐾐񶏌󈩬񌈔󠢻󄑽񫳆􃍓󞪅񺯁򙐮񋮚񕌻񗪋𻯜򎯫򖖋񺏊󐇶󋶶􃮼򌂻𻬑󘞻򩌜􎎽񌦿񌵦󥦼򑗼򻮭򱆳󈀐򅎳󭈹󌎔󕺺󕱏򻩢򋌻󏬈򡎯򕜠񌧥򯌼񱭉򣮝𷸋󟍸񘏌󽞞񌽗򪰽𛳋񋸩񁠫󧶧򉏔𧩕񌣴񬎼󸆛򃳧򳤛󬴭󆯄󶦱񍀁򛊼򂇯󻴔򓦋󙦪򇯛񺉅񌻕󠶼􋴊򃴳𵴳󮤾𼯛𞢹󍧳󯒼󺆰𣵐􄖻󒳼􍏜󵈮񌒟􊐼󟟷􋴏񑷃󥺰󆯜񧡉󍳉󦶼󏥑󃴰񻪳󨻬𒯋񟠊񌥽󴀾𢼧𣶬𐟃󏒖򧏎𗕲񍞲񦶼𚗱񋫠񻝳󣯞򴎲𽤤󌷩񼆻󝙿􋯧򩒣󙼦񀮿񩵑󌥲񉪼򁨈񃰇񙆛򹄁󧯛󁇤󍘕𲺾𝂝򓵒󌽛󣂙򝏏𽀤󍣅𞪽󅑞􋳏󼲃󝚻󱯚𒂣󍇫򪎽򶻂򋨪𵌃󗻉񮏙򚈱񍀉𮺽򖡜򛶹𼣳󦤃􌏏򂵗񌇉󠊽򉺲𳯌򄗋󂠳񟏓􇔤󌱄񖘻񓢇򃱹񚿋󠸨񑏝򚠷񍃯񌬽𤹄𛵛񥵻󍶴񖏓󺈢󍀤񼒽𱌼񛩊󮮋󫉆🯀򇚹󌣴󖦹񑕑𓰸񟏻󕓁񅏏񧸂񌩈𭊻󆊌󻳝󉜻󕗅񢏑󪐴󌥘񤰀𐀀𛰭󦃃󆴹򟯓򥢱񌾟􇮼񤀛񣲜񐲛󙔍󌏑񫨚񌽯𹖼󻂹񋳌򀺛󦉹򋯒򇦦󊊼󷀽🩫򫰐𢼫󒂊򰯕񶺆󍑒򰈼󊠻􃴝򋵓󙋺񫏌񞎒󍾲􊬽󐷻򓱉󐍫󚠖󹯐򈞳󌖣򔬼򓯊񫰹󀜃󑟋󃎺󠨾󌿗񧺼򚻤򃳲󃼋󧬾񚏑񓔑󍩅񽰽􍦯𫱀𓕻󜹡򊎸󸵎񍔍񁦼񹑕񳵓򩭻󖙸􄯐񧤏񍆍󩶻򹊼􃯎󀂻󫏺򝏎𴋀񍌼𞲼񮊘𻵩򫺫򾫷󢏑񱡄񍀩􀼻񝏥򋳽񱏃󊿇󿏅񭯒󋪸󪬼򝴳𻳁󹇫󭵱񜏖񽙑󌱚񱎼󡾽󫶠򍲣󨆅𴏋񬚋񌦦񂨼𱗼􋲁󨤫󩓧𿏃񧕭񌦁󬮽񖔍񳰳򧄣󑎉񐯙񄛼󋖀𙠻𒟰񻯛򃉻󟆛򤯐󗃅󌰹𮊼󅗋񫵻󦓛󟋫񂯗𥨃󌪄󗶼񆪈򳴮􉩓󢩞󖯑𰃟󌍨񎤼񹘩񳷓򇂋󧛨𰏚󚕅񊂷􁜽򍸮񳰒𿬫󢀌򕯘𱜻񌮨񎢽򭍌𳮐󩎛󡬯󛎴򡊘񍟟掃򖄣𣷅񭋓󣅀񅯐𭿥󌆢󯐽𱹠񳴱񪐻󪿻򓏖􂑄󌨆񯖼𘕊򋴏󏴓󙋺𶮺󆮧񌺥񼮼񄈐󻫮󙊃󜙰򌏘񂧉񌺼𪠼𓮏󣵓򖸓󘎳􍯑򲟄񍉚𼔼򚾝󋯴𥣣󤰂񧏕񌇙󌠑񓌽񫂬􋵁𑬫󓄳󈎨񀒑󌸥񔌼񡺡񣰅򒸓󣇉򢯌􈵆񌤑𹎼򣪵񻰚󈽳󚹽󽯉򗛅񌳒𮠼𔘘𳬞򬨣󜢰񾯁񺷿󊫨񛬼󁴏𳯴򊎳󘿁򜮧𽪠񌾣𯆽𧖵𻵳󮇣󗸀󴏉󘨐񍏲񎤻򊝿𣮛򟘛󝈺𽯅򜻽󋣁򽬽𚅨񻲚𷽫󌃲𾏒󪢻󌌎򓨼򀿐󳴳𫟫󣾿󱎼򎷐񌑠󐺼񾈇񫬒𐴫󋄏󕯍𲇦񋯁񷘼򖴉𛰕򁘃󙬞򷏈񄝿񌶋򃂽𺈅󳩺񱊃󑥹󣯋󠴉񋟄񙌻򓷛񳰲񋪻󣲤򔏁𻐲񌜾󘞻򫷡󣮞􂄛󙀩𝯆󞞼󍃏񢘼򫗝򳴝񥬳󧖰󳏉񉉭󌞱񥢽𤔔򃲥𠞋򧰍򥯎񃗈񍧗򱾻򚡎񓴌򶲫󓲴򦎾񰂘󌶾􃸼򞹾񋲝񳧃󄎝𚏑󍃠󌦗򧾽򀫯󛱌𰬣󔂔󹏓񟛣񌑏𼢻󔪿񛯏􆻣󔝁󦏇􄩏񌡾򝪼򄺌󳮨󟙋󙬻򤮺𽬌󌝻𛶽𗲸񋭀𹓫󈃶󟏁򨨢󍉘󉚽🂍𛮭󜬛󁙰𯏄󯟰󋪜񹮻񘙁􃳪󰩛󒷤񰏒򁑱󋆰򍔻𪡭𳲫𪳋󖏖𬏈򶙂񌮓򐊼񏧧𻲃񪅣󘕇𝏌򰙰񍅣򻴼򡯒򻩮򇑫򲉔񰏕񾶱񍄖򇼽򕼨󫷡񂭳󍰈󼏂𦼩񌗂𐴼򋌙񋲽򙂓󝶜񯏗󬄶󌇵󙠻񓂈󻭝򗏳򝲯󥏛𳗥񌋂󳮻󕖼󃯴񤬛󛨜󯎫񦳿󌪴𩰻򥯭𳲡󎂣󤆖𸮺񉣠񋄊𴞼򐐆𫯫􄿃󑟫񡏒򼴏񌳦򚺼𖋮򳭓򗫃󚬵󎮿񺵙񍁶󡢼򾢸񫯨󚍓󔝱򪯁𹏞񌑅󻞻򭘢𣱦􂅃򶕯񸮘񏛒񌅧򝾼򕹇򋴛򸈛󙷦𤯌񜍣󌅉𡺼򭬓򛳩𽿓󏵰򭯀𓪑󌥔󬞽񣲛򳮊𽞃󂂄򔎶򓚔󌏹񿨽𶌁𳳍񗗻󒭸񷯙􌜑󎄋񜈽򙚆𛱝򢴃󣍪𕯐𜜐󌵱󲦼񠭏򛴊򿫛󎫩򘯈𥗷󍉧􃼼򮆑򋮬󎲻󫼄󯯡򫤏󍨅𝾼󸤠񳶅򐉛󡶸񀯖𻈉񌌵򐮼󀮏񻳉񬮛󒩽𲯆𳳮񋰔󞾺񋵃񻲩󿖋󗂻󱯆򷝷񌢀񯖽򶉿󣱡򜁛󤽅򓯍󦔠񌀖񨜻􅵞򣵇򶳛󑱻򚯇𼀠󋎇񝠼󡀟𻴝𮷫󣒙򰏐񠈘󌜕񳢼򥁢񣴖򖘳󢸠񱏐񿡕񋨖󤬼񾖫󣲮򪫣󚒩񽏗񌍇񍧬𚔼󟷰𳬚򳿫󢫷񥏍𬧉񌊧󄲼񺫋𳬟򎏻󝦞󛯏𖝢񌕅󳨼񮡆񻲃𢼻󇼔𽏂򻍦񊨔񁞼򒳌𫰮𻀳󎛙񽏐𕵛󋠂񭼼􎏇򫰸󣥫򩝕򩏔󫣲񌂄򿖽𠟰𛳫󾦓󗒬󝮶򣂚񌝟򾸻󶁶򳭋򻠋󓜝󔮊񞎚񍃨񶌼🃕󣤻򰨻󘙫𑎸񅨶񌊁򳒼򝗱񳰪𖆳󑒦󩯍󡹿񌱩󋜼󊅅񓫢򲫛󚒧􈮼񘈻񌟸󷚻󚚢񋮻𪶃󖮽󮯌󨢮󌳄󔸽𷠁򓳑󱋻󜫾򾏑񔴛񌍒򐂼󧈫󃳐𩳛򺃾􊯏񧆖񌾞𫔽𱿊񳳶񞃻󌸡󢏌􉛺񋷶􎪽򓅠𛱋񊴳󨬀񗯑񶱎񌋧󸲽􌎔񳲊􂁋󀾩򕏝𾜴󌚇򋴽񠳵񳲸󲒛󄘣􍯓􏇃󌎫􌘾𔱥򻰥򬿻󓣸𿯟򪢖񋔌𭦹񡇧󋴥𮷣򵅼𐯈򔙳񌣴񃮺󞻎򳳒󛊛󟊃򿏘񡻂񌡳𝜽򑪐􋯥񅨛󢲐񛯊񻫾񌄓󄜽𸍊󓵴򩙃󜙈󲯏򛼾񍂘񆄼􁓦򛴡𒛋󈤿񘎯򡃸󌤓񳺼򒠢񳸏򺶳󠠎򽏞𖨽񋺊򾮽𻹵󣴏񲬻򽱆񾯉򴑆󍞏򬢻򹛩󳵐󬁛󦤦򠏑󖗗󌯔񝸼򼯛𫶫󢇃󠌀𕯑򳮫󍤎𥒼󉈋󳳡󙸛󡅈򗏈򾼪񌖬󖐻󍾐񣰝񲰓󖂳􊯒񤶚񌳺𷄼򱲆𻶯񼸃󚔫򈯌񥦔񌀏򎪽𖕔𫳆򧏫󤕶𙎹𼥚񋟂򺞼󚟥򫵳󸴋󖨞򞮭򛕜󋈿󂨼𖄆󛰹񍖃󘜑󉏐󂞋񍄶򝨽򷥞񣴞󖇛󑐧󦏁񥓃񍔰򥨽򂬰󳴅󧀃󋖪򓏕򆏧񍂂󊎽񖰸󛮉񏒋󏳴𥮽򯏓񊍬񞐽񺕗񃲿󌦃󥲨𓮹􀖭󍥺򽸽𞶶񳰒󪽛󚙔򋏏񱟕󋱋󗚻𐻎񻶎󥈃󟗎򵏎󦉗񍗳􃪽򦺄񋳡񬇫󯣟𘏓󠋳󌹈𥞻󠚏􃴃򙬳󦴎𪯋󔻕񌄏򺘼󞦾򛬛񊦻󔾣𨎡󂼨󍀝󰾽𦬥𻳄򦆣󚬾򭏓􅯚󌞂󕨼𪣦𫯩󶢓󃵖񏯐𖀱񍎍𡤽򳞟񫴁󰼻򵫓󑯇񯠧󌝁򥾽򭲯𳮤𣻓󉧪󫏊𐐚񌟂񛨼򐛔𓴽񆭓󝍳򎯀𡚬󍓵򠞽𫠄􋴱񝞃󋗈󕏋𩉄󋵨𙰻򮲬􃳨򼢃󙨮񾎯񹳉󍄯򞌽񕏋󛵎򙯣󡴯񒯛򰨲񌄧񅰽񤰕򫱁򸧋󙗧򌯓󴞉񍠫􆾼󈣓𻲕󮓃󢹚􄏀񗜳󍔈򪒼𧙜𣵃򖾫󊧏񗮽򩙚󌦁𰔽𒆌򃷁󂔻󑆳𠯉􌢲񍏌򮐼󚲘򛲃􉄓󢈱󨯍󹷄󍍓𒂼򔬮򃶫󭻓󌓶󎎵𽞽󍛮򧒻􋘜󣨸񾉛󓪪󆏖񮨢񍿔񡂼𼃎󻳍򎫋󖉞𤎡񙁶󍌏򁚼򤶧񳴯󉙳󜔃򖏐𒊦󌗟񪨼񭺅򣳞񼫛󝸇񧯐򓹱񌥿󴆽񎭬򣲊񰼓󫌻󚏒񱦠񋦦񗔼󉎠𣰓񶲃󑁘𩯘򏣾񌭹񟖽𑺒󓴹󷰛󩵔𵏐򦩮񍭾񳂼򢘛񫲵󧩛󢇡󍯔򵭒񌞖򘞼𻃜򣵊񉛣󢗂􋯑𚺺󌄂𰺻󷫒𓯦򌀛󈈠񓯀򙫮󍱙򕒼󴇎𓮕񠜃󡕆񻎿񘁎󌀍󳰼󴀉󋳣󓄓󉔧񘏃򬚑񌨻󼴼𝮛𻮿󈠻󙊆󬏒񏬙󌤖򯘽𙰚򻱆􈗫󣄰󙯕􏥝񋩻򝲼򂰪򻮇𠡻󘵃󷏏󗋤󍞕򳠺򾌣𛵪􆘓󙛉𶯆󨻓󋐝񰊼􍲠򓲏𩻓󖞅򽮯􄻫񌬹󫄼𘊊􃲗򥴋󜒍󎮼񁊆󌦴𓄼񻃃񛲍𤵳󒶙򐯋񮊼񋘿򛢼򘘃􋴌򮪻󞟤񐯐򃥛󌄤𧐽𗻄󃴞򣥓󢊼񨏘򦏆񌱙󯸻񾣝񋴒򚻻󔽌󭎽󝦴񌖡񊸼󄀙􋰐󊆛󠦘𪯚󂰦󌿯򼼻􃽃󃲇򻏻󘘇򻏏𗻏󌆭񞶼򣞂򋱂𞧋󀧃󫮬𶊺񌻕󬸽𾷲󛲩񭢛󨴲򢯊񥰪񌿷񥘹򓸓𓳣򟤛󢪤𨮷󢁙󌓯򂌼򠂀𻴄񭆛󏗓򨯆񶥽񋿥􁾽񵄂𣵂󒶻󚓲򒯏󟗱󋁐𤺼𖞑𫲜򵧫󡃼󑯋񰟂󌙼򛲽񔰈򳵖񩌫󋘝򗏊󢬀񉫏􉺼󶓞񛴵񼸻󡾥󇮚𫟘񋲢󉤼񮚻򃰢󕯫󘽋󨏇󃽢񋷂󦔻񠅈񃰺񽙳󥰸󌏋󜕸񌭨𿰻󇽋򋳡򯍣򻠘𪎾񝔎󍅣򠮻񉄟򣰑󙜋󗢐򋏎񎆕񋮕񞒺򉻡􋲠󶏳󔾑󞮰򗲇󌐷𷂽𣋟񳬍򩍃󗺕󞯌򯻌񋲝񻢽𩅽󛧡񖌻󎍃𳯑򀚌󍀤𝬻񚚹󓲤񼽣򹬊󯯋󝖂󌳎󫌼𯸺񫭤󫏓󝒏񳎽𓧠󌧴򜚼򼝔𳳱񴜛󢑊򁎼󋻄󋲶񭸽񟘱򋱻񲞻󗳬󥏑񌺥󍈗󌐻󗆺򋮧􅴋󠄢򟏀􆄤󊐚𸊼𷛾𻳒󖡻󊹢𸯕񬌥񍌍򰌼󋱞򻳄𥿫󖏯󗮾򹘨񋭺򎰺򓲴򳳍󱔋󜕄𙯁󏒟󋽪򋠽򊜤񣴚􅹫󒺱򭯃󙂠񌯽󌈽񹝵򻴰󻠳󠺷򖯃𞾞󋫒񛀼𬃉񃰱𝬫󠶪򢯓񏦻񌾎򲎽𾪨󛰃񼪣󨘴򊏈𖄧񌝘󗆾𒄉󃴋򾝫󛐌񶯉𖥔󌞺󫖼𹃮򻳖򝬫󘡀񩮱𖳲󌸠񮢼򎍲𳵅񨷓󒓐󬯞򑘪󍁻󩰼𣸤񃶳󿿋󊒟󋮲񕰾󍃇󱰻󵩺􋴷󒣻󝮄񃏍򸠂񌮑󳊻򷾹𻲗񫣃󇶼򏏐󉦮񍇈򂐼󷣻𻶟򴫣󠛽񔏑񐿠񋣫򮜻𽲤󃰧򃱛򴉖򮏔񗱶󌅤􈾽񳭅򋳡󭱫󝣖񶎲𺖐󌁙􌐼􁡩𻱯񡙛󊔒򭯏򴵕󍒳򭌻𜖪󳲋𖊋󈠃򪏉򺼵󌇶񸲼񗺯񻵖󞇻󕈠򟯃񵟒񌊾󴚼򺋸򋰶󴺃󏹬񘎲򏣔񍪸񭮼󦢡񻲃󁎻󠱱񪎷󎿫󌝁𑌽𑛊򫳟򆉳󏤵򝯔񀛈񌑰񐘼󘀱󓲦򗁫󫽪󊎹򁅔񌘩􍘼󖇡𓫘󎨃󦠖򍏁𲒱󌸅񪲼򔠣򣳝򩙫󧬚󬏇􈡅󋭡󨞼󂠢𣳅󮞛󖢋󜯐𾮢񍋮򆢽𚥬𣬓񮴻󠓲󱏊򾜔񍈹񙬼񘵷򫲨򵂛󅏡򜮹򸁹񌂭𔆺򦷰𣴀𷝓󖀆𒯑󹘽񌅀񓀼񷺸򫳺𫅋󜐔򑏓󬏙񍦬󁌽򣦍𻳒𙳫󘣹󻯅𽋅񌶒𼒽𷃕򻯦򢔫󟖞񳮽񓹲񌧦𿢽𢸦򋳗𨻫󝨊󮯖񚧡񍔺񋌻񮉠󳰗𙺓󩫓􀏒񣈱󊗠󆚼𲜜񋲙򔶻󌡒񡯛񙒐󌬘𮴽񟻃𣶉񴲫󠟾񗮯񔧊󌸿񏂽𹓻󳪕򘨣󟮋󥏆񧁐󌴀򝆼𜣁򃴷𳛣󨡵󻮶􀉰񌗱󨬼󎷴󫶳􄭓󖇽𻏘񝨛񌎇򫖼񪇁򣳜򦿃󩝂򇎷󣉚񍅫𞐼񉋯񳮴󟕳󘞘򑏚񈱄󍝁󋜽󂛺󛲲🚳󫀴󦏉􌲌񋭃󣘼󔒍򫴦򗀓󟁺𶏆󈋽񋿪򴚻􍋓񣮜򖑳󡲟򘏅𙇺񌐉𪈻򷤆񋠈󲕃󟺺󁮢򋔑񌵕󢈽򢡄򃴕򚀳󠕀󁯊􅄑񍆮󼆽𿻔񣴪󻟛󣜗󡏍󊓜񌛥󞠼򋦪󻭍񼩳󨂍򹯊𒻺񌮽􆄽𸐣𳲐򵅛󠃚🏎򙀁󌃸𹰺򾿋򃬔񐂳󆭱񶎨𫅺󋓪򂰼򱎵𳴛󸎻󊫁󸏆󔿓񌢅󤖼𡻍򛱴񍠻󝘍򙏘𾵄󋢢𙠼򰁫򃮍󺦳󜻤񤏐񃜵񌿻󺢼񹆇򫳳򘮛󨤉񷏌򧲮񌀉񂲻𱤀􋵍򆠻󊓧񏯁􁑚񌒕񘢼󦋭򋱝򪡫󃃳񾯐񿫻񋽊󿸼򚑐󣳦󂗣󕉧󠏐񙡙񌩁򆶼򘈨󣴢񧹫󗌡𽮴򭙋񍢼𜴽񞬱򣵼𼾛󠃃󴏔񟲇󍄾󠸽򘅰󻳳󀧳󓧜󔏈𯃺񍄑󃂼󡀃񃶊􏾫󄺩򒏄񍌺񌈬󮤼򙱟󛵝򔣓󣖓򂎵𵀄󌳇򟌼􂪟򣮆򈙻󙜡򺯅򆞘󌴳񻜼󾼜񻮣𦵣󦣸򗏏񸑺󌆚󮼼񇌲򫵪󟖓󦁹񦯉򛦎󍁠񝮼𵯗󣱠󝞃󛶞󢏇򙠼󌥃򿪼񭰷򫷟󟶣󙖥𦮰󤠄󈣬񥞽񧜲𳵪󹬃󲁕񉏓򛟂񌣑򱆽򪞟󛶑񈘋󙟄򛮬񘜓񌤺򌨼򧘞򋶻󌴣󬚆𜯠𤈾󌢩򅾽񍍹򋲢󿸃󪼉򦯄􄌂󋥭񗈼𫘟񫳭񣰃󤐺𷯚𻠿񍢆򏦽򜐽󛲛󋵋󡹞򾎿󲈝󍉾󂔽𦰳񣴹𔎻󫳁󸏖􇨠񌭺򬖽񽀌𻲃󹐓򻁻󓏐򹈾󌨥񕒼񊿊򛳟󬆫󍑛󸯓􁌧񍎊񘺻򪇒񋲖󉱓󣰉󭮼𧳐񋴘񗜽𵕊򛷇񆢃󙌩𴎻򴩝񌖡󎔼򛩀󃵗󜖻󗚸𻮾𕠸񋥇񋠼򥤠򓴪񪥳󡙿򗯞󦻽񌮎񃾻𘭘񋷏𔳋󠠈򇏐񶙺󋣎񿄽򅊷󳪤򹘓󩰮򀯖򍏺񍍌􄆼󃚠򫴍򰺃󬶜򱯓񀎼񍝁𨂻򑽟򋴄𖗃󧫉򇯊򐖰񊭱𕢼򒿈𓫆񕋻򴻥򬮾񴋤񊰤𑞼󄛣򳲆򱓳󠴍󨏈򿙟񌨨򈮼򦵶񣰉򴳓󠇈򌏁󤓷񋵒󃊼󥗉󫮯񩌃󩛸􅏛򖕢񋡕󯊼𨏎򣮆񾫃󬒪񭯎𮜨󋐲󟲽𱹖󻳐𗞃󝕡򛯁󵬷󍈞򁚾𹧌􃰺򩵛󦅻񾏗󩾛񍄕󴔼񆅣󳴬󙎛󞅣󱏐󈣚󍒰󱪽🚣򛮀񀲋󐊧󸯚󚍖񋧵񇾽򁠮􃭟򔏋󢗢𺯗񬧧񌠎򕠻󫢏󣭰𻫋󢞶􊎺񋅉󍔄񓐽񦳋񓬒񢘣󔯘󓏐󨞒󍅓􈊻򐍗񋷓񒍋󡞼񩯏𫷾󊔺񦆼򳳒򃯪󺦣󨊿𾏊󟽶񍌡󇖽񰱜򓯩𑞋󠝱򒏔􁭽񍡦󖞽𔫨񳴿󵲫󕡅򉮪󢚂񌄕􏾽򡄳𫮠񞡛󟌳򖯒𱞈󌲵񲪽𒿑񛳁򸷃󐚵򝎶򧐉󍗽򭞼򖃟򳳭𲰓󪸢󞏐󢖑񌲖󿬽󲬲󳮻񵜫󘳽񉏘􆏈񍃆񑺽񆍹򓴨󪅋󙞪𼯖򗅥󌳾𚬼󿫺󣯥񯐣򼛹󿯊񽱏󌧦󽦽򮦒󋳗󄰫󪘪񮯋򗝟󌢄󣊽򳷗󛶀􃐣󚫐򽯋񬋧񍥄򞺻􂑄񻱙𾌓󢅡􂏏򕐸󍦲򮼽򣡌񛴀𾀋󬕦򝯘𽙺󍧦𙌽񣙭񣸀򽲫󪯫񱮿񦗴񍀘򸜺򆈇􋱒􎗻󋂧󅯕񉣤񍁓􄊼򨘹񣴀𸿣󒊆𢯊󼊱񌩽𐂻򂞳󓲾򙿣󕕱򞏕􂥚񌕙𥈽𲿉𫷂򛓛󊣅򄯛򱊎󌡁񸜽𷒂𣲚󽘃󤞆󋏗𒂨󍐵򺪼󲶀𫱊򦲛󝢈򯮶񝌘񌠡򲤼󝁀򃩼򿉛󝍏򗏖󶧴񌮹𞀽񘲭򋴮򸊓󕡈󶯟󬔂󍣝򠎻􋙋󻷎𺜻󫲲󹏘񕕘񎂙𠶽񎪍񓶪򶟋󢱰􌯅򧃲󎆑򲐾𗹮񣸮󣡓󣻦򀯠𷐯񍖂򇤽򷬫􋵶󉑻򦩕󓯖󯌏󊉻񊂼󃅩𳵴񌽃󝰙􎯑򄵮󍒱𽈽񮪀󣷽󛅣󫝈󤏔󚹷󎇢蝫񝏊􋴷􅷃󦔮𨏡𝢤󍳲񄦽򺽱𻬗󇘳󙫮򡏍򂫦󍤝􇤾𕞣󋷸򆋋󰄼𪏘񔹄񍈂񐈼󎑏񃲧𕀫󜊇񏏐󵊩󎄴󞈼􉗘񃬒򙗣󱒵񇎸񼟒񎋩򣞼􎽙󋸘􂆃󰓓󸏜񌆻񍇆򘤼򀆹𓹬񵢓󨒴󓏟𘶱񎘘򥀾񔓤󣶯𯹃󸪷񡏡󍦀񋼈󟎾𺧂𳵨􍛓󲞰򚯜󛥟񎀏􁴽􊓹󫷶𡇻󰒡󓯚𔄂񎃟򶠽󨹫󛹚񦚓󜮍񹏗􃀉񎋱􏺼񦋢􃳿𱤳󧔇󿯜󍕶񎘝񛐾󝂊򫷋񼮻󈖳񲯙𰜝󎃙򆸾𥞀񃶿󿵛󧔘􃯞𺊠񏆹񗢾𪺆𫹆򿧛󪱂􊏙񐊛񎘘𷴾񣓇󣹼󴯓󼭻􂯤񟐊񌷿򵴾򷖱񓹲𠗳󹶔𚯨񁽱񏉆򦈾񷽪򣸣󂰋󜜓𳯠󔌧񌲹󥺽󪤠𣵆򔽓󢋆🯩𐋆󍰺򔜾򐭑𣻾󗀳󴜏󫏫򼏽񎤢𪤾󛩐𫻙񝠋󫷬򹏩򠘀񍢶🼽􉁹񳸴򍱋󿥝󀏀񔶯񍩰𘈽򭋥񃰚𷩫󱇥񼏋𑯾񍐲񳖿򘁰󛺳򒼳󼾈񹯏󞮔񎋶򷈾񦸹𳹐񬍛󱕺򶏭󀧍񍧦𢨾򹋩񫳖󈭋󰍐򖯖򏀩󋻐񞆽񲓲񛵛򨫛󱐈󓏤񭃕󎌓𹊽󖂑񋵓𪦻󳛍񒯘񏴈񎬡𫎽𮂳󳸉򲫓󤈏󖯗񑗌񍓽񤀾𧠘󫳏󨜳󺑨񊏕򞖽󎐂򺲾񪃤񫶺𓿋󰤆񁯂򵤝񌮒󽚽򇔂񋮥􆓃󠜕򨯝񴍣񎁳񾀾𠖽񳸆󕭓󹅈򌏣󺫥񎩞񯮾𼦭𫵚󹑃󶎎𹏗񍜆񎣿񼴽𫧷񋺜񯺃󲳎󢏝􁻲󍴳򭞽򢼝򳸖򸽃󳳕񌯖󻒷󎳅񇚾򕙓󣹢􂶛󦥾󖏠򁖺񎫨𾄾𖪺󫶞󙻓󸚌򍏥򉮌񎰩񿈻񹷑󻼴𲬫􃘵򴯱򯱗󏌄񅪿񙲞𛽷󽼫󮳪򑯬𝱕󏇜񝂽񛀀𻼸􊲛󣉱񺏱񼲻󎃲򭢾񂝇򛶚󪘳󡻴󈯢񋋘񍒯󈔼󪄼𳻿􌴛󱐜񟯨􎾁󎶂󂂿𙚒򋼨񱓫􃥞񷮸󩽍󎽻󊊾򮕏񫼛󏬫󩵅񓏞񪸮񍽆񌐾𡵸񛲉򅳃󲰬񴏡񿻔񎢆򚪽򣤘񓶌󝎋󮾹󆏏󨡲󍅴𙔾𿴊򓶣򻦳󤾊򋯎񼔮󍔍򿢺􀮾󓺣򈽻󱚯򜏋򪏳󍽋𚞽򒮳򻷱󘤋󨚙񗏞񀛪񋲟򿒾𤻑󳸹񩠫󚔯󉯟񅜀󍺚񳀻񶥺𛶣򩽛󡢑򂯦𮟱󍥰𮲾𧦼󃷕󼗓󬻉𬯢󾿿󎃘􉪾𙃑񃹽􀇳󹸮񞏡𾀞񍓍񚞽򤸽𻶓󱐳󔁕򷯗𜜧񎣰􇰽񅏢񋳗󷄻󱷛󓯥򦌭󍑊񆰻󞺗򋴑󈉻󔻺􎯢𜽟󎎅򅎾򯊀󛳚񛔛􃙔𐯳񚊑󏁟𳶿𴧬󻽁򃂫􂂁񁯪񾀹󎉔􂾾􂞍󳳹󕒋􂊞򓯦񅋉񏋢🊾󡚩񋹀𶿋󜲓򛯗𬮽󎒭󰤾򠖤󛳎򩪳󿤛𯏢𤳌󏚳񨞿򚷽󫺏򍱋􁂏𓯲󪯽󊅟񯶿𙰪𫻭𒑻󽓋􈏄񨐁񎡯􁰽󉌭򓹓򽾳󲓣򽏢򂥻񍿍𤐼𮷕򳷊󓡳󶃅𵏘󗅨񍯦򮚻󻅲󋹧򍿓󯒀񞏔󢣒󌰉񋸽𤞰𻵅򢢓󶯓𿯜򬈉󍼜򴐼񦷚򃸠󯜃󹡋򘏕񫧞񎆻򋴽򫦘򋵬󻒃󳾘󑏥󤦬񌨲󟤻󱼟򣹷򦆓󺿫󭏎󹑒񎢦𹄾򯷶󳻀񸪛􈲲𷯨󒔭񎎡𘖽󢺵󛰡񿆫󰦲򜯅񙅋񍷻􏖿󑙙𫴫𧻃󫀏􇏖󕁃󎗻񠢾񧔻򣸟𚴻􂠪򟯪򞱶񍠛󸀽􌏺򣸩󀶃󡩯󉏈򸵖񍍡𽄾񡻗򣸙𤜻󀀺򨯠񵠰󎗪󎮾񕵷󋹘󞀛󷔍򾯖󬔧񍎿𲞽󧉽𻵥򏱛󰊁򽯩󮹌󍷑񺔾󥢻𻴝򭠻󰉎񒯠𱚶󋕄󎖾𣋝𛺙񅦣󇈤򊏫𽃘󎌓𞖾𚜗𻹫𓢋󡊵򡯖𸇁󎃊񴺽󥐳񫶟򜊋󰁧󁯨󨽯󌰵񍌾񿾱򃹟񸢓󪶓󹏧򂲗񎧹𮜾򌏸񳹨񷑓󼈄񐏜󿌃񌭭󼰾򒰆󃺕򕗋󸬄򡏢񣟾񎰴􆬻򳫢񳮜񱞫󭝠󳏦󞸌󍩑󱖿𬷇񳶦򝟓󸤉񹏧󝾕񌔎񴘾򀟫𳸘􆝣󫿵󦏢􊋱񎿥󁈻򤃀􋷦𱈳󺒯񻯏𠓿񎲎񝬾񀭿𓺨񉮓􁘤𭏟󗾘񍴒􌀾񏮀󛲕𻜓󹇈񨏪񨧓󎱗󭄾򣱟󳹧𱹣󝙾񲯡󓵉񎆸򵬾񢱕񃴅񰎻󿙹􎯣񹦿񎢋򀜾񰱚􃶙􉡓󱣲򺏢򛗱󍓳󒌾󁟂񓻪󭙣󣯉񶯕򌖏񍚙񻮾𷭐󫩞󙗓򸂘󦯑󙗿󌾑򕪿򛂃󋸿񟎳󰕵񄯈򎪺񍳚񔺼󡎢􃶽񛆛󩈞𫯵򿲝󍪽􇶽񆢔򓶯򮪛󱎻񐯚𗟮񌶌󇆾򁌝𣷁񔀃󸭢򇎱𛫗񍎏𹎽󂃬􋸜󍬻󤖍􆏓𵊺񍲊󕞽񏻾񣴯󅈛󓍫󀏤󁢼񌅋񬞽񞣏𳴈񩌣󸥽򷏋򨖔񍡈𕨽🆚񓵌𫅃󬒟󜯐􆪈񎐟񋼾𙃡󻳨񐶳󊧚򱮝􊿱񍌳󦘽𯿗𻸟񉍳󯕵򎏀򆿂󍝴􄴽󖂭򓹋𞡳򱞿񋯢𕨜󍪝񰈽󘎌񓴗򔾛󪘞񔏨𞹌񎅗𦀽󘌓񣸘𲢳󻗝􎏨󳅧󎠌򴰾󔆴𣸔󪉋󰔴񈏯񇗩񎣾󰚾𹝗󣷕󃐃􁻷󠯋򺕨󍅙𮚽󳲻󃺕񹇣󮇥󿯭򷣏󌽍􄜿𕮞􃻰񥶓󵏿󹏥󱋷񍰒󯰼򻮕񣻉𡮳󸜎𩏨򇞴񍢙񙚾򤖣󛻁򀌻󸼾񅯯󝺪󎦌𞶾󉁓򣻛򣍳󣗳񿯦𥆲󎉓񬚿񄕠򫶊𜞳􂷳񜯩񋘲񎦛󟢽󢧀󛷶􈹣󤔲𓏯󡴗󍙊𨄿񃑟󳺨󕜛󷷾𽯱񮈟󎪗𧺾򪄾𻻾𓼋󩲎񪯪񪀭󎆁񽚾񵹨򛶎𥋋󦧴􏯟󴦐񎁖𪌽󭡍񃷯񒗳󥧐򂯤򚍴󍈿񰖽򻄪􋶅񯬻󡯀򠯘񪆅񎇲􎸽󢐔󛼆򓱣󖖸𞯛󛛗󍡀񣎿񡯼󓴁򃘓󴮮𡮶􈸦񎂥񫂽򣹞񃴼󀜛󭒡񿏌񃯍󍝥񶊽敏򣵐𬵣󭵚󱯟󟇥񎀙򷰼򓁸𳠈񺚻󞦚񾎫򏥻񍅵𑊾󿝲󻹡󡅣󚡭󐯡񇭴񍩰󘢽󢊋񫯓𖦳󪱄󐯯􌩆񌶃򝞼􆘔򓴓񜖫󹅑𦯝󣰄񎧞󒮾򨰇𳶽󶩋󪺁󤯐񱟑󍣕𼨽񖻒𓵗򪷫󲱂򸯜󠶥񎋫򫖻򛓚򋳊򜍫󕸒𾏡󌳶󍡫񟂽󨈱𫶢񮉫󢴆񨏡󙤩񍺖񋶽򌨲𓶳󳔳󥆊𝏪𫘄񍣈󊘽󶮮󓵄𐧻󫏯򱏞򴯀񎋐򱰽󞹵򳺚𱓛󨞱򰏟𶯽󌭰􌼾𙶉񃴇򘍳󚻨𦏔񊚵󍣬񼢼򂉺񣴢򄘋󖣝򬯵񳷤󏐑󈎿𢟸𫾊󦳫􁸐񎯷󶫘񋻭򈚽𮤸󻽐񓤓󘨛򶯸𴹶󍮫𠘾􅪽񫻈󰆋󨓁򼯈𳨷󍦛𑎽􅌏񣺗񛉛󭷥񒏩󪃎񎨮󴲾󗋷򛺟񻣛􄕡𐯷񞇋󏋎񌤽􀺁􋼪󘶫󸸿򷯵𰤠󍆏󺢾񻀧󛻞񀄫󵝪򨯡򼀤󎙍􍾾񐗘򻺰󿝫􂟕󼯟񭪏󍞃򿎾񅦓򫸛񦆃󾚉󷏊񭫞󏊨󅚾𿔜򃴍򊘫󟮤򖯙󋚨񍪱􇈽򹬌򫵂󪽛􁜡򹯣򀸁󎕆𕂾񈸋򫹒򀢋󦍋򤯰򾰒󎒏𖺾򔳚𓲆򵜻󖺍󐯰񸅤󌈮󡀽򔼖򋷈𠦃󴏓򲯣󉽙󎅺񻜽􈭓𻶷󳜳󰏆񙏟𰨕񎔺󈌾𙏄󋼿򾉃󣠎􊏚򇍙󍶙󣾿𘮚񃹃𷀛􁽳𐯄󛻮񎑫󩰾򥀆𛶹񥙃󮂠񛏝򷼆󌠗򓄽񄱏𳹃𭮛󤄻𝯞􋣩񎂂򟼽񴩱𻸮󟊳󴣡򷮽򺜼񍧴򣜾󍚠񻷁򲚣󯇦󅯚󉽳񍬃򍖽򲶻񣸪񏦳󟱏𪏔򲜕񍊜󭆽󜱁򳭄𱕋󺤥򓏐򜳻񎚝𯲽􄏿򣸱򤐃󫂷򏏜򽺤󌰧򨆼󷢵񫶼򒲳󪇧򻏉𗚽󍼌񺮽󝣚򳹈񖽃󱗁󌏟󄹑񍰭񀼽󙊣񣸪򻏻󌃬󍏟򭅓񍭑򨺼򏺈񳷍򪾣󨗄𢏞񠉐񍵗񙀾񒊜򓰃򉏋󋳾򬏙򳙓񎁑񺪽򎒨󣶩򗆓󢧲򼏠򞞚񎔾񄔽򤯝񓸘󙶳󲅗񮏕񲼠񍽒񼀾𡲧񃹶󱲣󪱌🮳񉽻񍳄񔚽򡛎󳷈𠥛󳇖𕯟򸀒󏒟𺐽񍹢񛫗񬶻󩆍򍯡񲗹󌿜􈀾󗙗󳷢󤄻􀂽񣯘󹀰񍂔񯼼򹭜󛺉񳻣󯙶󩏇󠽛󏇇󛲽򼬠򃵟񚼳򮢦򡯆񮰍󍸷󂖽񕭚󓲏󜏛󶓛𛯊𭃌񍌌🺾򪎾򛻘𺈻󰌼񊯬𘊼󎤪򱢾󗆹𻷡󅱫󹠓󶯣񈖡󍧖򘲾􆑑󋸨𞧃󳷿񇯨󻸈󎘐򤆽񮕲򃴰򸿻󒷐𐏪񝃅󍅡񻰾򨄩񓹄𷐫􀵺򶯰򶾋󎣨𺶾񾢫򫶉􋪃󬆥􋯜򪐎󎠢񡦾򎽸񃳩􁗳󳌱񻏢򟨭񎝲󴴽󶺘򓷍򭝃󷢺𺏚򢩯󍨫󱈾𫼤򫶫𷆣󵊱󦏛􉼞󎛌򳀽񷇙񳸼𑂣󣙻󇯂󏂛񍰹𔞾񨣍񻸡󇼫󵥁󟯤󁓫񍼐򀎽𿱁􃸖򬯓󷬔󙏅򱏂󌿪򗬽󿺷򳸭󘲳󰌰񈯚񫿷񍟠󟨼򡬃򃷜󭋣򯶻𥏠򹜫󍌼񘮾𮦋񓸺𦦫󎼾󬯠񆣪񎋔􁰾񧤏󛴩񩣳󬠯🏫󟉕󎄚󵪽򥷷򫸄󊾳󛝭񺏞񍞪󌗉񯜽󪞕򣶁򌈣󩼋󳏑󑍀񍧢񀘽򃦯󋵡򷲃󯼙𫏡󖢂񍵾󵲾𤍲񃺷𪝓󸞉񞯒􊥇񎑺񾐽󐝍𓺨񈫫󧴃􂏢󧧬񎌷󠪽򡦲􃶳𣰃󹁀򸏙񹉭󌩅񴼿𐀌򣴨󫩋󱍫򈮳󃙏󍯟󝼽󒫹𛻎򜹛􀃒󼏩𘩒񎼆𘌽򓘇󣹏񂰫󶸐񽏊𖺜񎜗󞌾򛁆󣸬𥇋󫒞􈏓𯓣񍫏򇐽򝿺񛴛𹺳󪍭󎏘򋦴󎛝󧬽󶼛󣰗򴁋󬔦𡏥􉪲񍹨񎀽󻈏󃶅򿨫􄽜󳯙񢒈󍲽򋔼󳐃񛺙󟬻󣿴󦯜􃺐񎊘򝦽񸒏𛺂𣣓󰵳񮏥񏶇񍬤𰾽򺳩􃷈󅖓󩨟񀏝򎛭󌳛񓰾􉚱𳻧𦺃󲄦򆏬𢨓񎩕𢠾򁕅򓼤񬀓󻫝򔏞򴹷󍸠󽌾򇕞󃺠򭯛􀊷𞏞񇂼󎣲󩪽􉮚򳶽󮊃󉗭􍯛򘩏󌼹򘂿𵇥󛼮󵈃󼗠񨏱񿓳񎚕󷴾򰍑𣶉򢘫󫵽򮏯󖈿񎷆񡄾񤰐򣴸𷫃󩬇𸯤򃚬񎔣𩾾𨼚񣸹񒰣󪳀𽏪𐣝񍲓򱊼򜨁򃴯񎬛󢅵򸏧󎂢񌽾񂴾𶜷򛵧󼳃󚐪񽎐򬫾󎊽􁄽𑐖𳸶񮾫􃏗򰏣󛹕񎆨󶞾𥭤򣶧𸘋󤞓򭯙񮢸񍙐񢼼󹍑򫴋𓁳󤵼񹏄򤷶񎈪󘾾𸻓񳬬񿃓󙢾򗏉󐆔񍈂򸈾򱟗𻳤򃗳󰳏𨯚󲙙󌞻򷘾𘺾񃴾񝣓󬅃𹏝򁿆󍠥𫶽򵀤󋸏񩏓󽅳󤏠𞔮󎝚񙾽򙤫𛵗񤞓󰋹񚏝򧕹񎑝󜌽򨫫󻸙񄤛󠋫𤎺󪲩󎎉󪈺򋲶􋶳򉔫󏪜񸯡񃓢񍼔񅘼𖇑򫹛🌻󨧄𤯡򂲡󍾛󷎽󅰒񫵣򁣋󪥟󋏡𳨶󌪋󿦾󏌄󻶷񯥣󫉧򩯥򏬔󏞤񨾾񊶺􃺁𩷋󷰋򉎺󂯕󎐹򃄺𳞶󋶊󔻻򞈒򎯝𠳚񍉝񛚼񝗙􋯞󥍛󰶫򨏒𥛻󍛄򿲾𠛇񋳙𾢳󪮟򙏋󔄕󏀃򂎾򯌶򛪏񂝛󦵝򄯛𑩨񍭮𥰾񬴴񓴵𚩫􈾡򉯜󞜯󍐢񍺾򩋲򫸆󵸣󨷁󀯙񡯮󍬥󵾾𤄓󋵷򀶻󪽕󷯣􏶋񌈜𧈽𫲂𻹶񭮳󮫸򑯚􊇹󍳌􉂾󭙿򋼟󽋛󳎾𯯳𓥘󎴐򇂾󊿼𣲍󞷋󮱧𚯣򳄵񍨮򎒿𿆸𳴛񝏃󹫫񢯩𹄻󍵖񚖾𝥕󣵞񿆛󭊀񇏩󘄮񍿠񜴾񾈻𣻒󏹛􄔺󩯲𱆎󎢗󴚾󈷸񛻫𠫋󯾬񛯪𚮖󍯨𚂿𔟔𫶸􄆛󼍡򆯲򷠰󏂉𮢿𦵓𫼖򣿫􃮡񶏊򵅪󌋐󢢿𩩂𫷛񺭻􀪟󏯒򌭗񎣘𕊾𓝣񳳼𖂋󡺗򕯕𷅘󍝘🌾󺺁򫶞󒲣󪁓𚏫񷧼󏚲񄦿򷈵𻼛􅬫􅷁󩯱񧿹󍤧󄦿򊟃񻹻񱋫􂤭򲏆񾾌󎨯󢢿𯈞񛷍񗆛􂘕󏯫𹘾󎺽񻺾򁿻𓸺򕢛󷸃󄯛񴙾󎭻󆎽񢅞򳺔򍭋󶟩򊏓󏻢󌲝𺐽򙨍򣲧𗆣󺔝򁏢󃸔񎲟򑔾򕠖񋼔󙨫􂁽𬯢󌛺󎺐񓦿𗡓򻶴󳩋󺠁󳯡򚼳󏅆󃼽򾪨𣹜󷔛󵊻񕏝𛇌񍐶񢨾𳛀󳹯򀆳󴂊󾏙񞾍񍅀𪦾𓘧􃹂􆿣󥕓񳯚򚞢񎐾򬸽񞏨􋴁𻆓󄭜󡯔򡝴󌮷󔄾񈕌񋺒𭬣󫶾򨏠򏘘񎩓򤬽􃬔񃹆󂁻򸱗񧯂󴑣񍔕󪔾򨜕𫶉𶶣󘉋󷏟򊲞񎡑󪈽󷬖򳸜󑫣󳁟񍏨󨦹󍵤𸨾񦛖𣸭󙯻󠚍򎏩򽍂񎇎񏲾񯤴𓹾󴚓󽬳𸯞򴐥񍢚񪰼󽠉񣺤𨼣󨞊󂯰񎵒󎤅󍾽󊟉򓳘򏳃󚇴󛏢󘈰񎍂󯬽򚎢򣸬󚨳󵻟򩏧񃛭񍱇𺲾󬾘󋺢򛎫󼰈󐯬􉢺󎩽󤎿𼊅󳻾󧎫󺓷󨯲􎾀󎃻򥮿𑃸󛺍󼑳󽬝𱯪񜔺󍧰󲨽򰘡󻷴򳭫󩇹󂏭񕕳󍧸󳸾􁶶򳽉򰜻󾓟򼯱􉇨󎸙񏦿𧏫􋺜󖴳󧳘񱯨󓓞󎈧񋾿𾩖򫷩󘓃􀕉􊏣򘉍񎪟񾌽򕆉񳻛񫩃󾺟񓏞񼈵񍠻󲀽񠇑񻶓󁷋󂷓󐏨񏇴󎣋򧸾𚭖󣸎𽸃󥀶񱯋񠺊񍲬󖐾򃠻񣹃񜲛􃎟񶯉𨟥񏀎󘀾󗀬񃷸􉞳󒩟񊏣󍢭񍔿𧐾󾮑񣼊􋕓󇘛󡯗򾈱񍤲󑘽􈑉񛧊󫡻󉤆𤯏𺕲񍡞񗐽󁸲󋰰򛱫󤵨𥏘𐱾󍌞󣄾𓍊󻵣󒚫󤤰𳯔󻰣󌲚󬐺񣐩򋶱󪿻󊷥񏯔񇀟񍜧񔜼򕙫𳲭򓂳󩷕󿎴󨽺󍊃񞨼񯀹򻴞𽶃󡨄􃯕𿺷󌺷򧐽񌂶򋼈𗳻󻜌򁯥򛬘󎿵񆒿𺫇𻻵񢭓󶴉򒯐񄺈󎥊𓜽򛘢򻻽𔽋󶘬񿏩򸗓󎈪񙬾𮺻񛸆򱉛󪛹񴯪󾌆񎷫􍠽񵝤񳺑򟌣󬸨򛯲񇶢󏓞򹾾󓈙񋼒𩦫󿃰򿯘򱑚󎿒󀲾󌤸񛼁󫟋󔺯𦯦񌍱󎔲󢞾񋥙񛸒𦂋󱁟񾯪𖖁󍦪񠒾򤂨󻺤񖀫󣻵􊯬𔠪󎋔󭨿񑼧򻸑󽄓󛇕󝯞񩶬񌧔񇰽󨕚񛻓򫆻󧉒򒏴󦰝񎽱񀺾󕊳񻺰񇶻󲃬񲯡𓑃󍾾𒢽󺻼򫸧󢿫󴠍𙯬󇯬񌓂𱲾𰌫󫸏񵑋󯤔򹯗󑅫񍇌󐦾񖲴󣹗󀏣󜝮󅯡򯕼󍢩􇎽􄤕񋹋񩈓󼈓򙎿񯋔񎦫𲸽񏛾𛸋󓪫󘆢򢏤񕖤񋾸񿀾򜉃𓴯򷈛󯧑𑮵򖇦󎆕򂆾𗙲𓴢򍡣󢣗󉯢󦐚󍠄􍢼󻸶󫷠񬥓󛃽𪏞񰕄񍭵򥈾𶐲􃳲򏳃󔺼񵯙􏫡󌴅񣀼󣥟󋰖𰪻󠣲􄯓񂩋񎢔􋂽񊔷􋹒񳰫󲏕𽮰𳍪񍈻򄚽񎇔񫴌򱍓󸢶򺯡󃊑󍆘񞾾𫾦󓴝🤛󩡪񹯚𧛲񌔭󲤾𭱰󛷠𴠓󮵁𳯝􇺊񎝫𵜾􀰷􃹔񛽓󷛗񊏩󓹨񎘣󪬿񃮽􃹷񠖓󰐻񘯞𔕚񎢷󄨾񦊘񋼈񸭳󸋄󆏭򾞋󍛖🠽󛃹󋹃󑧫󬁛󰯠𞑩󏇽𕖾񔉱񓶶򼤓󳛇򣏥򠂥񎟆󁼾򁯼򃴀򪄃󷢥񙏨񽐬񎊛򽠽򏽦򓺆򦣣󹻤𖏞𥵙񍫵􉤾򠳛򓹨򇨛󡘮󈏢𻯑񎠑񒚽򚔪򃹉񕭃󯍯񝯉𔙐񎈣񗤽񤠡􃴎𤴳󪸏񰯚󘄂󏃩𻢾󂢠􋸙𧃋󨮇𮏋󙜃󍁈󺄻󇠭򃸣򘝓󱜲𰯆󄣣񎠷󡬾񗝙𓷼򇒣󮈜󤎽򄩟񍣐򨖽񣼕󓹭󊊳󷹝񁮘򗂩񍞹񪞼򟠴񫳱򉭛󐻢󋏛񓪩񎀬󲢾򕾊񳸆񵉃󱬖𼏏𶨼񍦝򰾽񦪪𓺁𭐫򼹁󍯩󣟿󍃶􃌾񆞈񳹺񍱣󯣺񠏕񚙕񍸥󍄻񎶅󣶴𙡳󹷚񸏧󸉳󍫲򇜾𪯮𣺼򑮓󬍏𑏗񦪟񎠁󫔾󓖻񛳾򙚓󰃆󈏊񝅆񌹴񍔾󈸮񣸿񥹋󼔖󊏙򉚿󎓿󇠽𷴒񛶱񟏛󲊴񤯯𱑓󍖍𵲿򤪤򛾜򋑓󽛓󐏫󶡪񎍏𯼾񸽃򣶏𼔻󘏪󿏰򑅱񎨩𹼾𮩠񣳝󶑓󦔲󁯟𶝒󎈯𕎼򨋋􋵶𰦻󨖢񷯪𓌷󎕞𮎾񯆂򋴡񩗛󯂀􅯖𬧕񎘍򎂽򩲋𛹹𧿫󗡤񯯞􋍐󌢰􅾾񑐠𻯣򢦣󹔬򹏡􍠔󎭡񬶾򡜤𫸯𘇛󲴚􁯤󎗒󌦶𔪽򐲄󳷣󦢫󹈛򸏀򎃮񍳮򸘾񿊞񣸻񝧳󲎽񪏩򾤴񎅡󲚾𐄐󳷌򥒃󫙾񜯡񩊱񎖩󛐺󨤪򻺸󔧳󲾤𼯦򯯱󍆚􀶽󵏙񫸀𞸻󼆱𼯟󣏍󎯴򊖾򷓕𳸙񴎣󥋍󊏛񾎋񍾋򎴾񄀵򳳦􆙳󸞢񃏙󁞰񎝦򙦽򝳗󳹔𻲣󶑤󤏦󣿲󌮮񎔾񗣭𣹇󠌃󩦣𪏜􅡁񎉣𣆽򒾛񃷱򰅃󥃏񢯢񊄢񎃑󫾼񠒡󻷭󇎻󬺌󗏜񟎚󎀗񫊼񍨰񻶖򻇃󡷍򦏎󛱨񎞩􅘽𴗹󣹈񟏳󳎁𺯞򜔟񎄴񪼾򅓅􃷣󊸫󢪯􏏗򴌈񍩉􁺻𾸕𻸳􏱃󳵿𰏜򃖤󎰆򪠽򪤸񋴛񆴣󐂊󍯝񡍕񍻎򜸽𶹛𣸢𪙳󰱻󍯍򙿞󍗶󶴾𥔨󃺐񶸻󃲥򤏐󧆈񎄐򹮾𤌰󛹦􌭃󭬄򞏑󲳈󍎥񢐼𫵯񫲣򍒃󰩕󒏖󐹦󍖋񔜽򖷽򓸠􋞛󤍾򤏥񸥂񎑱𹤽󑶌򳵪򈥃󦇺򊏝񈂧󍆞񨌾򛔋򃶭𡮛󮫎񂏥񲔺񍰶􁾽󙓋􋫁󿓫󤜁񲯤􊝇񍤦𥒾󠵛𻷘󬟓󵃼󂏥򓑮񍰃𡤾񅲤񣷄􉫃򳍾򻏠񠘜񎐫󵠾񴢭𓭛񖹳󝊥򆏗񇘕󎊼򪬽򶍎򻲠𲌃󯻌򁯮򝙨󍹜𒜾𚸌󻶨򛜳󯋲򁯡񄸤񎙤񜄼󻯶𫺾񺰓󜧼󹮶󊞐񍕓󪾾񵙜𛷭𓑃󸏸񩯩𾦂󍫬񧸽󤝒𓵘𭀋󨹉𓏉𖠭񍩧񸈼񖷃󻸞󌓣󯢢򚯙񜋢󍎰򌒾񣋫󫹌󥡫󩖞󅯠񵎤󍋣󌞽񅊊󫸪󲯳󲿙󓯛𫓻񋅘򰐾񀽂򃹫󳁻󥎤􂯡񛞷󎅜񫺽򦜹𻺎򖝣󿼳񝏜񾠨󐀉񞆾򪭡󣹘􇳣󸮫񰯂󫭖󌺌򊶽𡗘񋷶򩛃󰰐󙏠𝯤񌼒񆖽𒚊󓵏𤬣󯩳򣏟󦥽񎐊񤄾򖼵􃵠򫝣󲅧񄯠𰊻󍩯􉐽񁺡𓮁󗍓󠚩󟯤􉗬񍂦򼨾🜧򫷻𚶫󣑂󦯣𪹣󎐵򭸽񭞔񫸍򞴓󫕫􆏜􈍯񎂲𢠽񵲍򋵚𮈣󰸙𕯚򋏎񍳚𕀾򬵣񣸺򑎳󨆆𗏢񏄪񍛙𼠽𑟠􋴨򃴋󩺑󊯘𱟗󎑅󴰾𻼠󓷝𭟓󤍁𬏤𚚪񍩯񇈽񥬅󣶅񯀳󲆱򝯠񸶭󍹕򄔻򩮄󃲗󍭣󳧿񧯭󐵳񍾅򜸾򆀤񣸶򤳳󰜓񉯊𔌕񌍥􃆽򊝡𫴛󢪣󯟆񀯝񙅡񌾽񐠽񹘢񳸈񒂣󲕛򓏖􂚀󍗄򔈽򢗎󛺦񧅣󨀃򌏜񈛤󌼼􃄾𖂓򃷒񣺻󨺧𚏦󱾣󎢵󰐽񊍞򛸇򒜳󢼂񓏜񰹙񎀟򲖾򹦽򳶄󧯃󱡩􈏮򃀻񎋝𤨾𑌶򳸹򁑻󯑰󤯕􀜾񎊰󰈽󌸱󋶖􃖣󴏐򨏨􂢤񎒵𧈾򔰽񳺆򋾃󸚪񃯧􁌏񍰚𲬾񨘓􋶵𤤣󼹴󴏞񷊎󎭡򓨽񭠵󋶷𘵻󟑍򤏖󓦨󍆧󹪾󌼧򫤨񤢻󷫗󐏍񂕾񎮨񣼽􃘕񃹝𔄓󸤫򭏨󴓽󌠖񉀾𑫲򓺋𱜓󽲪򍯒𶕋񍭼󇼽𮭻󓹁򆈋󭥨󻏜򂆊񌲔󨄾񓺮񣲣񀹻󬉠𩯌󖘞񋻤󔔾𕜪𫰏𾍓󫦚󇏕󒑪󎈆񛚾𑓱򻸐󚽳󧨨𛏛񷯿󋨈񐼽󓼓񫶶􇚋󳩦򜏂򝬈󍗵󴄾𴷨󛷷􊱫󨑵󖏘𑺎󍮰򰤼񒘐򫺢𣩛󼊘򈯧񛁒󍢿򔰀𐀀𐀀𐀋􉗚򶯮񳊵󏉬󾰼򿉦򠀀𐀀𐀀𐯭󍰹󎉭򶺾󩷎񓷑񮬠𐀀𐀀𐀀󎶈򙂿𪨼򫻤󨤛󩾖񊀀𐀀𐀀𐂾󥂼򻸧󐖻󼃎𠯓򭝳𐀀𐀀𐀀𛺫𤬛󻏄񡯩𿘌󌮞𝼀𐀀𐀀𐀋􂊾񓯲򯒕󏍏𒄿𮈿󀀀𐀀𐀀𐯳񬬦󏎗󘲿𹐢𫱊𜃀𐀀𐀀𐀀󎨰򮚿񔂉𻻤򃽫󰹙󅀀𐀀𐀀𐂼򉁧󣵛򹹃󬊛󯏚𢷗𐀀𐀀𐀀𛺅򻤫􅰴򥯭􇧩󋭫󪤀𐀀𐀀𐀋󛾂󎯥񍊧󎣁􄤽󟢜𰀀𐀀𐀀𐏮󊮫񏅹􎸿𘜏󳴸􆏰𐀀𐀀𐀀󎓩񆂾񕿧󫷻񵘃󱦎󂀀𐀀𐀀𐂿򫋬𫾥𐦻􉁜󜯰🟯𐀀𐀀𐀀𛴿𪇫󊆘񀏔𴼴󍠐󌤀𐀀𐀀𐀃󮂲󓯊󛑭󍝢󘬾𨖫𰀀𐀀𐀀𐯎񒖅󍄆𶾼񴇩񋺥𴟀𐀀𐀀𐀀󏔵󙲿񮐋𫽛񐨃󉗅񘀀𐀀𐀀𐀽􌟇򛹌񄄛󘇭𚏤񋑕𐀀𐀀𐀀𓾌𾪳􇈴񸏸𔆵񋻁񛀀𐀀𐀀𐀋󽎧󹯭􉖶󎮡򡔽𮋡𰀀𐀀𐀀𐏙򨿩󏒶󦾿𡘝󃬲񀺐𐀀𐀀𐀀񎖲𺒿󠖆𳶰𺝫󕰾򶀀𐀀𐀀𐂾򹎔񫺐񃵛󵡐񔏟󏡓𐀀𐀀𐀀𛻎񤞻􀂉򺯯𹗒񍱷𞤀𐀀𐀀𐀋󽅝󲯪󿦜󎣄򂜽􍾃󐀀𐀀𐀀𐯝󯢚񌩑􅀽􄚲򃴤򸙐𐀀𐀀𐀀󎼄𼪿𪻏򛽈􂄫󤓤򙀀𐀀𐀀𐂾𰯅򋻓񔯫󸍐򊯘𲪽𐀀𐀀𐀀𛼄򙎛󿊦򪯱􍣕󍇛񬜀𐀀𐀀𐀋󣚝􉏡򵫅󍰸񚖾𘟙򠀀𐀀𐀀𐯞򣦳񎧕󾌽󀶝񓲿󹍐𐀀𐀀𐀀");
// Reuse the predicted states computed for the network. Neither the score nor the
// contingency ranking gets to query a defender or access an unreleased command.
inline double Trained::review(const Route&r,const Motion&m,const float*y)const{
    if(m.goal)return m.goal==1?0.:100.;
    bool shot=r.intent==Intent::Shot,wait=r.intent==Intent::Coast;
    bool exact=m.next.x==r.next.x&&m.next.y==r.next.y&&m.next.vx==r.next.vx&&m.next.vy==r.next.vy;
    bool tight=r.ball.full<45.||r.gap<120.||wait||r.own<100.||r.slack<60.||!exact;
    bool wide=gate[3]>0&&r.intent==Intent::Pass;
    if(!wide&&!tight)return 0.;
    double toll=0.;
    for(int i=0;i<(shot?2:3);i++){
        const float *v=y+128+16*i;
        bool scored=v[0]>.5,hit=v[3]>.5,arrived=v[1]>.5,alternate=v[2]<.5;
        bool ok=scored||(v[0]>-.5&&arrived&&!hit);
        bool late=v[8]>0||(!scored&&arrived&&alternate);
        toll+=gate[0]*(.7*(!ok)+.3*hit)+2.*clip(1.-v[4]*500./85.,0.,1.)+4.*late;
        if(shot&&!scored)toll+=9.;
        if(wide&&v[9]>.5&&!scored)toll+=gate[3]*(late?1.:.5);
    }
    return toll/(shot?2:3)+(!exact&&!wait?gate[1]:0.)+gate[2]*clip((45.-r.ball.full)/120.,0.,1.)*(shot?.75:1.);
}
namespace relief {
static const Tensor<192,96> layer0(U"𶍚󋱂񁛃󓫟򭏁񈴖󍗚񴊼񴑲񃶵񫱓󮕎򮯆򕖤񌮧򧒺􏆨𳶞􊁻󦷳򱏒𾦑񍒆񖄽𺜷𛭉򅡣󯖕𞏙񽛓񍪃𮜽􌮹󋷅򼰣󔒩򘏊񹖋񍒠񰤻𵈼򛰥񈉃󮬾򨏟𷥲񋔨𫄽􂟘񻴏򴹫򸏆𶏛􎈊񎜎󾀼󤢛򫲷󑜣󫥮󭏆𫖀󌽨򬔻󛂬󓶪򑝻󯔥𪏚񗆉񍞽𒼽񇼚𳴶򱰳󍳎󘮺𫄟󍌳󨀽𠢢𫲫񖌋󦼍񟯊𴺇󉤴򀈼󫈉󳵑򰱳󧪚򻯁􂲖񍮴󰂽񨌧񋵫󇆣󚂿񟏚򴌆󍰌􉜽𭁲󫷨􎑓󞰀𧯔򂯷񍲋󉈽􆑌񃵚󛂋󦓅򚏙񟪷󋅰󗦽󂉞񃶉򩆋󨝇񵏔󟠯񎙬񇮽󑈭򻰀𣈛󤂱񘯈񱺡񍁖󛐼𞏈󫮀󬀣󢘈𴏗򹁝󍂲𘘽񂴊󋶩󖊛󪡐򬏐򢭇󍼧򨾼󋢧򃴜򞢣󇤣𡎻𠭵񋘒󌤻􆏴򳬰𡟳󌼙𑎱񡺔񋛍򶤻𼸷򓬴􁟣󍡦򦎽񅰍񋕈򶔻󅤸񓬹𤎃󏽿񰎳󝸟񋥐𑨻򗐴𣭝򍐳󌾞񕎼򿞖񋆂𢸻𤚦򓯅񾟳󈪉񝎵򱦈񋐠𥼻𖆆𣯲󩍓򱡽򑎺𐼅񌧙𒬻򰡆󓮻󫃳󋞠񅎻􄽖񋝇򉜻񚷀󃭋𙋓󅭡𫎸𥆌񋅉𣼻񖥂򓬣򿠓󎭃񅎺󎆅񋛸󢔻󲩘𓯠񹝣󏊊񅎴򼌙񋑗񜄻񕪁󃮫񦔓󈨐񦎲񎐰񋆏򴈻󑶔񃭃򭓓󃸏𻎶𞱡񋛱񳌺󅥸󃭨񁛣󂪜򣎵򽹨񋽰󒸻𹮓󳯅񖎣󍗞򖎻󋪕񋼽򲀻񷮕󳬺𪍃󈞧􋎠񢵙񋁉𘄻􌊁񳯦򰞣󃍿𽎢񠘻񋚺󬀺𺣀񓭏󀆣󍿕񻎽񊪃񋢆򤠻򨼈򓭝𷌣򿘒񂎽󛬪񋷌󆼻񢹁򃬵򩢣󀳽𓻑񰋨󭁞񞈇𻓿򕛒🹾􁪵𰉠𿁃􂄑񺤠􍱝򾬉񤻞𥎙𾻼𱈀󛴎򏠄𸼏󥀌󙷯񽓸򽧠󱗏􋟾󏯚􋁟􂓴𠔲񛁋𖏄񯓀𞷯򲢝𶱝򮏹􅃐򐈀􁃐𠛻𐅯񟬑􍿎𱤜󹀐񀓻􀀿񏟌𖀰󏀉􌿯𠷲􈿏𑴆􏿟򯼐􅃏󠔒􈄐򏏻􏃣󰌋􇽐𯸎𞾯񏓬𡻐󏫼󙁢󾓸𒿀𠃊𙀯󰛳𾍑񀌐𕾾񢯑񀪶𲁊񘎒󗿶󵘱󯔝򑏳򀠝񘯠𞋮󏰽񾯥󤙪􄝔𮟳󠽆𛏟􄒮𧗗􇼈𛙰𝈯󋐰󳝍𨢐󾂁𭜠񕋠򏅢𳕿𷟱󏵃𛂎𑿳󁂰񰋾􍾯񯸌􄾏򾻽􌾮󠷸􃇐󀇦𗾟񀃳􃑰򿿷󼁿򠈌𚀱󀓱𕽟󰌆𖼡򠏹𠅿򀈓􌅠𠕗𐂏􀻣𞹐񐈐𑂃񰰃𱀳󿛳󻆟􏿴􏙯󁴄􅁀𠷱𭃡򱯼𗃐𑣍󯾞􏾳􆃒򀳲󼊱񀦿𒀖򎏻󶊟𮏮𩆳𐟣󮒐񽔢𑇱󞘈𞁮󿛟􋱓󉜀񷁲򑲼𣂽񳔨􉔑񰯯󻠓𰛯𓺏𲼅𕊕򁣙𺋱𐫹𐀠򏠅𐿰𠇻􉀰򁌂𒽀𿯸𔽰򰔁􍾰𞴁𒾟񰌇𙿟󏴀􍿠󟫿􎾿􀛿􇀏󀤌􋺯񠌉𘵐𿴀􇿿񀰈􊾀􎯹􏁐𿷛􄁾򯀊𕿏󌔉􈀠򰧫􏨮𝀋󟹯򌰈𣾄񴍽𣄽򏋬𽃲󈤭񌌡򭧬󺄘􍯧񑶭𿏫󻃿񽤘𥯰򯜉𜲱𩻾𡊯𞃨񣼓󜳻􇓏򲜂󥴬󜟑𹼠󒷜􀾮򅜌🍟򟞈󤅛񾬤𓂀񰀋𒹰񀃺𚿰򿘄􂇀􏌀𢃰🏽􃅀񏠅𽂟􀃲􊁟򟠌𚿟򟸁𜽯󠧿􅀮𐏽󿿰􀋿𐃐󅄃𐀯󱇴󻿏򯤁🺐🿺𑇯󁷼𝻠𯷺􉄐򯟲𕺂󃌋𛋲񳵆􌈡񱇜􃀠񥄾񑀁𑃜󑷮󀜨𮇏𰠂𘺛񌴩󹂾󞇮򏁃򄣺𮳂񐸊񫾐󒅈󛃝񞌹𲌾󟼜𙈍񒁇𲒝򀏏󚬝񁥿𳃑񿓷􈧲񍨌􉀐𱟺𳽑񢃽𕃿󡳳󩿞񱏂󸆱􁛳󿉰󁊼􃿖􎏻󿅐𞫳𰎑󮿙󫔰򮀞􀌁򐇾𞂮􏏖󴲳󈿷𴂒򱪽𳂭򲸪󲑐𠓲󻥳𴟢󧁠񡔈𙊖񃓟𽊱񠈅𕁀𿣷􏁰𿻺􉿠񱀇𚹰񟘈𔿰򿼀􌽐񞄇𒾿򰼁􋾿󿳺􍾀󠜄􏾯󰏺􇀐𐫼𢽿񰐄𖄀𿴀𐁠򿠉􌺰󰔒􈀰𯶣􋻾󯋲𖿯򠴈𝀐󐟣𧫞𛜖󪸞󭓰𖾣󔁣𵇟򾗱𯄲𨠮񅍀򝏬􅄙󏧊𵻭𞌉𙃀񮜂𘴎󀈜􂺁񫟰𙐽𾏻񰺯󌗹􅒠񓓸󠰽򫗚𡽒𔗚𙺿񒟺𞎿󟺻󲊻򞨞🺿󰄏𑽀񰿷𘁏🯿􈿰񞛲𥽰񀨂􇿰𠰂򪂠𠻸𒂐󀳳􅄀򏫴𕿿򰸈􅃽򠋰􂾀񏏰􏇰򯌁𔿿񰧽􀀟󎬄􆅑򠛻𔿯򐄁𗄐🬆􊃿񟌇𓹡񔛾𾎢󳙃𕅠󟿊􋌰񃝈񈇁𠫕󰺾󱄗𜴞󀴑𰴨󍈔𒿝􎈆񲽕󔤁𥴑񿳷𾸲򃹅􀂽򜰎𭍮򯏲𢈮󡙃𠑿񰗐󘫵򁴼𷆑🣻󻅣򌘠􌾐񽌃𩉰󕃹􆋭􁄛񊀞񮦿􌽠𱛨𷸑󌻹󬸩𡜅𡺱򾃏󹷒򋀌􂼭󐴅𷼎񐡋𜼲󁄣􈲲󒔌򹇲󰜙񡺱񠬐𗎰󮳺𮖱򓏧󓐮󟾬𥃌𲄚𚅡򠗟􌿏򰗧𔁟􏸁􁁯򟬁􋅐𱄍􇀟񀄃𒂯󮻾􍂏񀇸𞾐󯔇𓀿񟧹𓃠𐜈𙿰򠗸𜿰𰇮􋉿򰳿𒁠𰧹𛀿𰣩􁿟򠉓𘇞񑀋􌀠򼗽􈁰䬳󄿱󤬉񔄏򃓨󻅶󕟬􇰫𻐭􌂑򋜁񒃈󿸊𕽏򡐪𤁝󖡡񅔐򄄾󪋎򢈴󈂓󴀡𥂝񎀌𻬂򧿫𮿔𢄁󨎍򿫀􍊃񔴘򴩉󟫑񣫾񾬄󵌘񁺳𔼰򟸆𜿀󯰅􃀟򿨄􏼰􏜆􍄰񯄄𠼐򟠅󂽀񏯷􃃰󀈐𭾐񏨅􃿏񰀆𐽟𠏸𐻿򐀒𐅯󕌁􀀠񿷰􋽟􏏵𦺰򯯾􄕀򞫿􏁐񰧷󳂏򰀖􏀟𰐋􍄐𠗭􃼟𾯯􎿰򁴐􊃑𯌛𖂟𯸃𓌏󏠃􉃮󟿻𤃟񿣻􇾮􀻭𔄎󮟾𑿰𞻫𜅠񯚻􏁿񠤙󺆏񀯯🾰񟄍􉄦񟈯𓾿𿼕𜓑򮿹𓀀񏟹𩏀򶇺􃊭󱐭𶀞󎞻𒼰򎻦𤹑򽯸󱶿񁤆𮿱򟋏󸸒򛘑󸼭󰠅𻼮𡙍𜾲򀘴􅲢򲄎󨇢󰬝񣷏􀠍𣋿񿴄𮙡򌷱􄊯𱒭𞂝󡈸𚄡򰏳𘿟򰓸𗀀𿸀𖾯񯨍􁿠󠣭􉀿򿤄𕁯󾯻􌿰𐯷𙼠󟤀𗀏򰜅􎄏󏿽𓀑񏘆􅃐󯘁􋊟󐤀􎂀򿟻𐀏󀄃􄿮󿹋𡇯𰴈𐁠򯔀󿁟󿤎󕾡󲠒򀄠򓣪󮅇􅫦􄲉򪼩􈄢󋗿񊃘𡗲𤽐򁀵𺁭񖍊񕔞􅤶󱍀񢌯󟈄񵄡𴅼󭨎𯪮󇫰𨹔𐃶󣊝񯿆󷍤𔀒򾨫𰌉񑮿򿌢􊍸󣂻􅾠򯴐𘿏󰘃􃁮𰻴𑽏󿃺􄃀𰫸􈿏򐠓񹀐𐿨𔃐񰄂𒄿򯿲􊂿󀈁𝀠𿸐􌼾􁀅𔼐򻛶󸁀򿜅𜽠򰀃𝃞󟨏𘀠𾏧􏽯󏼉򔁀󀇲􂾡𠌂𖻱򏰉𚂀򯈑🻿􏨜􏼿򰯮􌻮󱃾𢀁𠜎􏆠𑗾󼽎󟈎𝾮󏫴𗼡񮐇𨿞􁌑􀿎򠤖􁿯򰈖𛁀򀫦󾽁򯌀󽼣񿄒𓻰񟌆𐕏񎤊􇽮񾏔􆺫񂅕􋳬𫿘񳿵񲊞򥺮𰰈𕏼󖄆󐼐񎫼󖂯򒻄󨍦򱅀󦞲񾴇򼌧񎯌󿌞𮪭󌳱󁟶񘑿񞤃񏒞𱷽򩺚񱗹𾹖𭗆򹄯􃯨󷐕򓈀򰆛󯨉𛿠𿨀􆾰򏜁􇾏󰈅􆻀󾇮𐆐񟬂𐁱𬳽􎀠􀨍􎾯󟏻𙿐񏤋𔁏󐤘𕀠򿠈􀃰򏼃𐵟􀐁􍿡񟼉𑀐􏓲􋀀򀜢􌿟󿇷𐀠򃧺𙀏򏽎􎊄󣸪󅊀񟠤𧾝󔒊󚴎񯛴󸈬񲐕򧻞򲧋􌃶󑛼򲈡𬒖􂱼񐬇􍔟𿪽󸯮򨧙󷹏򬓖󅬽򛔥򄤼񜃌𞿒𾨩󂿍􉇐󕓬𿇪􆘛񟠤𜣄𽩬󷹭񿗻򽊅󏯍󘮝񅧹񚅊󺓚󹁀񠔺󠖀𬛹𶷏󋫺􊐛􍠾򍃣󾝰𻷰񍬯򏿌򾨰󵸼񛳍𪈯𔍈􁻡񤵢󬇰򈋤򼍾򑳗񷠜񍸪􁍮񞌳񸇐􊄊󚁞􏨀􏀮򠀇𒀟󿴀𗁠󠓸𔼟󟿬𑂠񠐇􋰏򯸅𕃠򀘃𛽿񰴉𣽯𐔀􊁏񿸁𐂐򱗰􎀐󰄅𐁠😄􅀐񠀆􏃰𮻾𒿾󯼔󺺰񀐅𐯿򠻼􌀵񁨭񠈲򬔱𠾢򀣫󸐈𭃝𨽟𽜤󠇁񹓰󵋞񯤎񾁰򨄨𫵚󾧐󜀯󿍍󸿌񍷅󼥽򮷠󹶝𫮴򒬲񇢛󜫛򐷸𓹣񺀀󩬭񮡕󂶿񎹡󅺿󡺁񡸇􃏑󲾞򰂪􈻾򎣵𐃍󼬆􍴟󾿸􂹲󭘄󷾡񈳣𞍀򽓛􈂍󣫉􀻠򾸎􀸰𰻿󅽯𰯦󐿑󰧓󜋀󎏳󞈰񏄊􏲑񾐎𐌛󡖡𿹿񿏸𔳏󡇰󜿎񟡎󷔤𤳎񥒤񾰹𘘝󂃵󢳵𧗄𕾮𲛺񴄱񳈞𧃳􂘽󐗁򃩃𽿝򤼩񇓃𯷸󣯋񳰮𻂔񼢦󉸰󝂲𵳀𽯷􀍓񟀖󧇑󱄍󠓦󯘅󷉯󲻇񩷆􁡍𒽡𯴐𓂿􁄗􏂡򁬂􉀑򠴞𜼁𒈅𖃀򑌟􉄯򯬀𐇁񀬩𚾀򁐅𣇟񑧽🂟򠸀𭉯񏤇󺅱𼀗􉻯󐏯𞂰󢸖𐽡𒌗󻨟񴇴𴽯򞗶􍄡񿰄􍶤񟂁𦷁󟁁󮆱𲗬􈈂𺘝񇃔񐐕󱂰򑤒󳣼򲋙􎐢񑈆񆟿򠐉􈌒𮻞񕁂򟗇򺻰򲘝􁖱򐣥󸌐󒈢𹉭񞐞􉶓򏴵􈏵񐑧񀑢󙩚㬙􂇿򏴲𴗺󗵧􉦢􊠐򡫵𞼴񄏠񗩟🵃󣈫򏒗󾶃񩠁񡲽򨠄𓶾󏪽򕾍󠸌􉾾񲬕􌭽🻄🆾󁘋󂲋𠘬𚂬𨆱󝶏񔋤񰷑񫁿򟾝𰡫󓟾𭴓􎿢󠴌𣂟򰧥􉿰󟳶𗽰򡌈􎃰񞨕􇻠😃􎃏񛟲𓽐𿿷􋂰𑈉𖾮󮿾􇽰򟐍𤾞󏠕𡿟󰈈𢷯🣼𚃏󾰋􅾱𡀊􈀟񠳝𡶰󟌇􉃿󂻮𨻡򀸓𫃏󿘁􈿠󀐀𘇁򐓾􇂲𲣪𗁿񐬎𑃐򀪎𙁱󀜚􁅡𡌃𝿐󱌏𳼟󰄌𫊠𿌆𒆏󯛺􏿏񿳺􄂢𯬝󾃐񯈑𵄱𐷫򽀂򑀫𑁿򏴃󾉀򡬏𛀱򯰀𓄐𠨇𑁰񑸁𝻠𑈥􄀀񠨍𡀀򠴋􊀰򓀁𔂑򡌋𗆐񐬍𗇏񐻻𑀢𰯫𙄡𒓮􈀏򽣹􉽀󐰋𕻠򠛼𥂠񰸐󹆏󰨕𽄐򏗺򼾑򰬑𛃡򁳿𕀢𠐈𖽿򒔁􈇯񟸂𬂯󐈝􌃰򰔈𝴀񀜔􏃟񁐋𛃟󿬓􄁁򠈀𚾁񰸉􍽡񀬦􍁑򐐭𕀟񡌜𤁰񀈍𜇡񲀧􏼲򟘐𙈿򏓺􉵠󐠀𓽱񏸖𐀐𰔁𜿿󯘜􍽱򐋺𺅐񡔁𗿡𱌇𘄯񰠉𚃟򯼊𙿠񿜄𕼠𱿾􄁟񟼔􎾯򠨙𩾐򂈌𡃏􏠍𥾠􀌊𷂀򟰜𼻏񑯷𸁡󿳱􊿂򏔞𐄯񠇩񊿮󟠞󪽭􏠋󝾭񃷳󖹂𯫼𦂮򱑊𤶠񤗐􌹱󠀳󶁝󱳱𯹏򿚸󯾃𮾸󅿴𞴇𠵋󪠃􋎁𐛾𮰲𱗞𷁀򏸏𤂜񾺬󵋒򡘂𡑾􂄉􁿮󀈎𒀀񐐀𖁟񎰂􏷠񠇿􁽰򯿎􉂀𯷻𑿰󿷮𓿏􀨅𦁟󀿾􋂰𠐃𝼠򯷽𜼰񡠅𚀐򑋫󽁡󰌑􇀏򐯴𓀯󏜖𢻯򐬃􁾐󯼁􀀿𠽎𖁠򠤊𒹿󱟣𶁡𰠑𘌋𜴑𥺎𜟯񝰽󾠅􏹀󍤂𴂐񐤕󩬀󱵿􍆠󀇹𴼀񯘕𩮏򏜪󶻮򟄗𜢫񾤋󿺍񎷷𚂯󿹒𜣰󰗩𐭀𞧄󫹎򑓨󮷛󌞽𭾰򐜁􏿑󟿴𑀑򯛹𛿑歲􅉀󿼀𓿰򿬂𓻠𰀌󽂏󯰋􎀐𿼒𔀿򏰈𔽁😁𔿀𰄂􀿐񀌀􌀀𠣽󺀰񠋬􈇐𐐂󾿡🰪𨼰񯸍𓐀񾬁𚽰򑤆􊂑󲣸􇄮󐤢𡹱𠟞𠾎󠏤􉷼󑓼𢷭𯐅𩽰𾴱𜕤񃋤󹷏񯃔𛃞󏐾􃇒𡱀􍁑񏣺򑃯򟇹񄾿󬌋􀖿򁴗𚚟񟝁𫎀𑃆󑺤񏋕𒶍󠣵𴀁񟨽𷿠񠣮񒃯񰈇𨁃𞇷􄇿𯔔𡷡𮠌𘊠󣈨􅂠𮜐𬍂󠐢􈿠򑐑𕽱򢔛𗇀󏼡𓿾󭏽􏺰򱼁𭾑󏻺𒃰񮪖􁑰򑻸󥁏񤜦񆻁󭰍𪾃񯫫򜽍򃣣􎱠󀀧𱮎񟟠𷇮򃄊𔱀񽥁󟃮󾗬􇴏򓳐󔴼񒓳󜺾𯍀󸹳󭗏𓵽𭘛􎄮𲌖𢌭񥈅󸂋񳛧񜻠򼨱󳽠񞬊𠅒𯓵𩶎򰿹􋁯򰠉𛾠򰄑𐂁񏻺􍼀򎘉󪿰󑷽􋺐𿫼𑾀񯘇􂽠񐗾𘃀񏴋􆿏󿌇𖾿󯫧𐻰򰬀󿀀򲤀􀽏刕􃂯󟼄𥂐񀜑􎊀򽛺󼿿򏼂𡂐󿫬𑂡𐠌􍽿𞯲󿂮󟷺𩺑񁏣􎅀񟳪𚽏󀏦􋍀񯳩􂼾󝴀𜹀񟯵󯿐𐿱􀃒𮘁􊁀􁄇󰾱󿔼􅀏򟈛𪅜􀋮􈾢򐸎🷿𡔅𠅱񑔍𐅁󱗹󹀀򠸃􇄭񰤂𔂀󽧢𗀯󐧷􎿞𐯫􎾿󏬄􅁣󀚰𐃱󎨆􃸯𿫰𡀏󾄑􂾀񞷨􉂯򎼅󼂟򀜄𶽮󟣴𘇿󞧶󼽰񰤌𜹠󞜀𒂯򠨑𒀼򠯷𤼑𡐚𕽠򲏾𜾀􏬬󰻯򏧾󩾠򀬍􄻿񭓶󵂚󛔇􊌰𲏮𥄰􃔫􉷰񿛰󳅏񯠩𩽭򀓻𲃁󾼙𫯞񏣠𒅞򰳹􇄣򡀖𞷟񰫴񈸰𽼛𐬀𼴉󝀽򿇿􌻠􏷧󵿿񎋩󲽟񟈐𯸾򮃹𛎟򼘛󩽎򏜼𠄏𮈅𭹯󛻝󩀭󞤈􃾮񠻿􍾿񞏢󽽭񯄏􅄫򿫽󿆡𿐍􌽏񾳱𽀜򱄱󩂐󠼂􏂰󯇾𒅐󱓖𨺲򡗓􋄍񠟘𠅜󀏞𮿻󒄟􇈑󌼘𚅟𬳬𧯯򲿴󳂬񡃃𯾀𼜦󴯏󭤊󳻊󰸅󎁬񜿑󫾭񕄗𕿡񜤞𓺐򒘒𕅑𯾫𴕀󐤙􌃁󁳪󉾟񀧊𠽰񠣿𒂟򿤂𕻟򞬂𒄀򱧞𗀿𯷺𖾯󰛶𤺠􀔏􁅐󐨉􆀰񏛳𖿮󐋺􉿟򑗿􂁮򠤎󺄐󠜫􏼀𐏸􍁟􀣽𔾡򿸍𐾃備𖀰񀐌􁒡𠣹􌾁󚼲􇸠񔫙􉲯𱯵𒺓󀧃􃍎񣴻󟂠𒿶𒻣񼫲􎁞􀷈𜵱񮓦󠆯𽟨􎅎􎎰𩇛򀳽􂺯򟓶􊄒񿴶󯐑🴎𥉠򑘙𖿓񋗳񘁍󢀪񍴎󰓟𷺏𿣻𔿀񟨊𔃰𿤋𥀟􏔁󹆀𰯱􍼠򀘆􎀟񏓵􏽰񯟿􀽟򟗻𚀰񐜑𘿰񠣿􂀁𿌑􊼠𡣹󿶠𰔋􈼐𠌈􅄿󏈊𝽐񐘁𗹞򐛵𒂟񡣢𝽐󟐑񼁠𑷼󸹯񑓾󜠘􏴦󥉻󟇄󍁮񲼎򑸏񴂘􊾲򿒚򱳍􅥘󴻋󍿜񂁪򝿸򭮳򖷕󦯹񈍿򩅿𞷂󬷞򎻥𨶛􍗮򛹨𨌙󂆲󋤡򨜝󭺪󟰱𽼛𚳂񻄟󰟜𠣈󺿟򡗬󝠙񠌰󬠒򾃒𥾣󹛳򦁾򤰚𣿑򢆌𽯁󾦪􃢿񹄍򧴺𻉿𛂮󋺬󑈚񏋸󷲡𼃅𦾢󗼂𽣰󯫚𱓱󀞹󣴫󠗧𗟱󇾷􋇟򀠉𳽡򐘆􎃀򣼟𥱏𽳽𯼂򂔌􃁯󾻯􎥰񮨏𭍳𣔘𣱱󾧔𴾟𱘔󬾡򊰈𼇡򐬺󜽰🮺󥄐򏛗󸅐𠈆󼿿򑘙񕶹󰌊𑹂񡣝􏔣󒤝𰴡񾻻𓆟񐘎􈅁񰜖𱄛󿫒𼅯񂌠𭼀󀋡􍻰񰏨𛅲􀨳𞂭񁟣󴇯񞰞𯺿򟧏𖇲򂔌񋸐񿛸󒲰󠣰󷽑񯬏𔂏򂈅𭄽򬟢𝈯񡘐󭿿򳳳𱈽󱰈􃅁󒆨􅻠񮃶𩅡𴔸􇍯򦟡󾵤𢶥󻯾񴛻𜇡񁜉𴼺󘶬󽭭񞋖𼇑𲱋𖽒󎇯󸃬򯉂󣎡񫰒󭱢񽾿󬅢􎣝󳉭񝀶􎸽񀄆𗥂𛸋􋇭񁧼𙄏󏣫󕬐􁇕𛮞򘄄󑅻򲟭󸃽𭗤󥃜򁖿𠀟󃏛󕀎񮋇򹁽󁜇󦸞򓜘򕁲𒇹𣇍󐢻󮋾􁺚󜹫𠛳􁀝𭷐򣃛𐄔𵷡𻋐𫵉󞬏󦩟𼯮𗂮񠴅𩦏󞨉󱂯󐐒񋅰񁃞󘶯򿩀񄮏򌏦𘿐򐠊𤈏󾢷򾮮񜷡󾹲򢼃𭕢󏐥󿺞񏷇󧎬򋘛󅁼𽸵󚲾𡠔𘦀𑟋󑄡󞫫𑁿󺔠򮻞򢊦刟񠧷􇴭󌜁𢶐􊟭򜼬󰣃𼿎𰿳󡶜󰇉􊖲񿷫𾸍񀫡󬰼󀗨🂾𬪰񇂘𡸥𚽀󿿮𗲜񱖒𬣝򭮟󪃟񀛡􌰩󠊿󱅮񝯰􂼀󽪨󪥭񻳿󥁳𾼘􆃍򝻺􁂀򟟦𣅪󎆷𑋝𾔧󹷐򋻕󫄑񿇮𩄱񝼓󽺩򾃟󀅿񏘍󝽽񟆶󳕯󐿾𐳭񿻯󺰏򀏷󇀱𱛼𛾿񾷰󶀐􎴋𯸮􀄦󖸜𤓪𾁍򰛹𘀁󡨥𐿱𰻱𯇝𿤙󺼱򏨆𶄼񯔈󥅡𣋲𞆟􀨟􅂕񒌍􌉁𢌝􄼀򰳹􃺰򠤄𑾯񁰀𞺮󐤇􆽀򾸇𔼀񎀅𦀢𰾥𞂰񀄖􅺀𱯱𞺯񟖺񋽿򼬐󵿠󰟻󻿾󡩀𰋎򂌏􊈱𱯺𩌴򀳯𕼨𡧲𬇐򣘈𱿀󀼊񎶡򐷽󿺿󝯿𥊿򁬕󺿮󠁁󼂿񐰔􂿟񰔘󰈫􀰆򺱅򑰜􁉃񾹇󟆀󞯵𴉒􀼪󾓑񒨋𚼐񾠈󱄃𰤨􀃍󟨌􀸠񯓼󖽀񳈧񇽠󑔷􆏰򳼜𩆡􀗱􋼑𑈔𖆲𒫼𺆁򳌏󲇮񾈜𹾒󰫤𦁱󱬑𞬟󰛶𰅿񠸎𐈏򐌰𑂏񯏭󬹋򼋾󯽱񡤿𒏏󍈆󴾍򡸩𷁄򍄽􋈿􀆴󶄎󲏾󭓪󱋔󝉐𻣟􉅏𱬐󸋠󌏪󯹁󍺽𩂌򀽇􎿽􀗪𳻭򱝜􀴽򾀇􊹞񲛢󰹌򿾘𨽠󐈀􉾟󟛴𦽰򯟼𣀰򐋿􈿀􁫶􃿀񀔄􏿴񏫺􎿠򿜋􏂯򁠁𓺿򯸀𒾀񀿰𓇏񠛵􃿯󿣷𤾰󐤆🾯𯘆𐾁񑌘􉂯􏰋󺻁񏨆􎀠󠣶𤄀򰌼񀄯񟋼𕉢򢳹󴺁󠔘񕂱򝼓􊃿󑸗󷉰񟟰􃆱𝤫𱆣𐨥𐃱򂠝𜇯򂐋󞀜󎌐𣂟񮼆񋦀󰄖𦂁𢃢𓷐𣼲􏇪𼨋󻌳񣻴𔾟󌣑𕄏񮳻𨼀󿐡𔻯򏗹􋷁񐗤𒿿󰜤􀄂󎴛􇆌񱁦𧂞񱋾􍶀񐯡󭃱𰔀󱿡𐏺𮀠򴿹𓶿󯄎􀉽񿿰𒻡󮠄󴁠򯌁𽅾񁐠󮴟񲈐𮿐𮶚􅃯򁳗𢼱񿰅󻁠񠫹􁹾򯼡􈄟𰌈𲿰򀼧𘄟󟻿󍁡񎄕𐿎󑃲򺾞򒐈🀿񑣮􆆰򿯲􎉰󮸃󖾟񢼂𐄑󎳵􉷠𑧒􈾑򮜪󣰎􃈞𖂡񰯹󠄢񞗼󪳞󎳙񋈒𯛴𼶑򾘓󯹯󽧽󥃡󯃹𩽝򿰨𓳡񟌗󹸾򽟗🆽󰛳􆸠𐻤􄻡񣼌𛽎񾸀󦎱𯔶𿎍򑬷𜷟󮀩􁳟򍯤񏼔起𩄀򐕃𣕁𰼈𵉎󑟶􄿿𠓷𜼑𯻿󨾃󰿪󷁟🄍􊄰𯴴󬾡󿔆􍂏𿛾􉀭󌠅󾼿🈀𞀭򀐆𕿑򰃹󵀡񱃈𨁑𠐝𒼟򠳱􇁎󏏷𪾰𮔆󻄑񯋺𰃑􀛹􋄠􀸔𣁐𾅟𞇁򠧵񋇏񱧸𕎣󎓸􂉟񐻾𑴠𝠑𗅑󡜟𛂒􏨔𺌏󠇾𕀰񟼒𺸲􀌈𑊟񟸵󭉟𾜐𣿿򲻾𝂱𯰛𰈃񞳘󽀢򡳯󩇞񁴥𠳂򿐀𢻰򁫞񈄟򮻭󻈢𮰋𛾎򠳲𠂀򾔎𩸮򯼰𤻏󿼀􄶰󎸟󮀟􏿼󮃎򏬌􆁿񄰜􄅑򮬖𰀻󀴉􇾁𞳱𚼯󟐄􊅱𑫱򞂽򿗟􉺿󿜟􋃠🷤𩺡񰘓􁾀񟐁𚁐񏇻􈅟𿣞􁈎󁬊𞾑𾫫񙀀򑰍𘃑񿯭󫸐𯔔􈽲򠏟󿾲񑸣𛼮󀧲􇻿􄔎􂁱򟟼𜁿𰿼𯻟򐌤𐪟񯛽𞺐񾼃𫶰񯣻𖻭􎇨󡎒򀤎󩸀򟃜𒋿򱐀𛂍󿰁󴂐󡻡􆽎󯿩󽺝𡿯󲑏󰈩𜀟򏔌𪶓񮟦񳈿󐠦𗄠򎾳󾊯񍵀󪻂񏐉𑀐򐜄𜷡􏋔񂵐򑳴𐕑񀰜󪃡񢤐𛺟򡓧𬽰򑧾𑯠󱜴􁀂󒨂񋉟𯻪􆅌򰔀𐅜򒸗𔄾򱼊🻡򡬆𖸾񿋶𰗭񁜛𚱰𞇼􄿡񿨉􍂃򏬂𘀐򡌔𐊠󈛹𨅒󱌛𜃯󮌐󧻟󴋖󍀼󟾴󳃱򎌏􈀾񿴔𬪟񰼕󠁓񞔬􋊏񭗔𔻡󾇔􍾢񾐠󱺴񀬊𛊰񰛭􀏬򟜍𝻽􎻌𝍒𳀍󪍀񬗶𞡟򮈁𒎱򉳝񏨣󰈪􇿀򠇗󱅾񭟰񢀲񞟻󶇁򟻵󢶏󠸠􋁏𣟚󹁂򡗢􍅮񲷁𨀃𿯷񋈡񒯞󪇏󟤙󙆰򠰖𳩞򢏡𙳰񂏚𗮋񾫷𲾠􎸞𕉞󎐠􎂀򍏧𫄂񳤖𓿝񽨄􏼞𾶹򑶘𫃅𷄡򟃾􌿎򢜉񽉏򏐢􆎋󠋑󰺱񃆙􊁑󟷓𓔋𝯣󿃳𿬒󧶞󐇳񋋀򘆶󯺐򾐔𹗰񪷖􁳕򎙅𪌬񭋱򑖎󸄈𽷶񞬐􌁑򥋃𶇅񎠼🆷􍨃󓁹񮓩򿺍󯜓󢔑𑀲􍛲򽐯𖃁񼈻󢷎򯗖􁊠𛛲􃯡񍈂򳱪񘇧𱍢񞻧𹴼󍴮𻄶񳓖􍳱𑏳򏺢񬸉򧷵󿯨򿫽񡷬𩸑𡓅󙋰򤫿󢫐󿆵𰇀򠼁􄸯􌧴񇂳򱤈򹻽󐧶𥵱񖔮𱃋򐨁򼃀󱊫󟕆򰬪񺼑󒓜𦾠򯈡􁠱󱘮𞯞􃸓򱸰𱈔񮿯򪋬󩬫󠄕󛐘񠫆󓎲񓠈󠊪򱼬򱍐򟗸󴾿󔘱􎿯򾔒𗷏𤌯󭋟󡐝𔱎򀬈􏁞򯛃񂿾𜣳󤽯󃻷󳮂񞿩𧻎򯴉𨄠󽴙𢂁񠌐񊭠􄝿񇍣񰑓𪊉󰵉󾊌󁴞񺏳񐬋􍚰󭿛󴰭򲘓󸈁󠇩񰰀󎫼𒆟򽉣🿂񎋒󯷐񰘖񒺡𿀹𲃀𮧛𑬡𬝟𤅁񛘉󨸍񆫿􆸿򧔖𫍡򭻳􉂦򰞼􇉭󯘤􏿁𔈐񑀊󮨄󇧄񏛉𖈬𜿎􂈡񍌃􍼜򮓍𢁐𾧇󶌯󰓧􎁭򎿰󴁔򰲰􄉯𡣻򿽠󐋮􀀀򀎭􉸎𭰃󸄾􀻼󺌫򮿞􍾱򠏽􃄍򜪑􆻠𰻹􋅍󰏬􉋿𡄓􌋔🸬􈃣񭨂󭍭򝴐𗅽򎸄𚃣𐷾󸁐񐷽􀿏􍈲𑃀󾈃󮀮𠓄󿩿󐈲𕌡󮠂󼁍􀴔𑾌񿧯󼾒𕗪􎽠𱰞𚿂񭸨󾹰򁣠𘾀򑈫󼾂񞸏𵽯񲳆󽻑񭴜󰶒𰿍𨼰򂄈􏂰󌟱𒆀𭟫𴄃󠬏𕉰𱴞𿽠􂷘񉂺񎨍󜶑񑯍􈗤񁇴𑄟񟃏􉿢󌷼𲻾󀫯󽸓򁤠򽼤񏸟񐋒򯤚􄊟򔃽񘻳򮖷񗃞򢔎𯻁󰴏𒅾񀀑𭀐󯄙𛸐󀟠󼋎󭐎𙻛󏄋𯇿򡋙󨀿𠰥𞇿񿠹􀂡򯷫𡺻󾷑󼽼󠀑𔃲񾿣􇵿🍃𗧎󼓮񊸡𓯎󽎡񯘯󲂃󔓌𩁮񐧬𦁞򏳵𣵞󿧷𽽀򑠽𢅿򝿬󛈢򝸌𔆓񠟬𚇠𩜎𵊁𰖢𥄑򿸻𘼿񁬳􅅾󏛥󵃯󏘊񏒽򬐸𐷒򟗛񂻃򏣸🽕𯰂񑾂򁈙𹻞𡳝󉆑𑧩𖃐򐮵𓅮􏗪􊉂𐌔􄸿𡀖𔃃󒔄񨁎񂠐􏅁񟯝𐍞򲠜󼉟𾋭􋂣🄐𾿰󿯉𐒭񾰥𥇎񋪖𼀑󓏝𘍏􊬏􎾀󱘀𔆠񲤍𖻏򣀾󅭳𐠰𖺀񁗥򽌮򍸏𝃾𞬊𣴭򡘉􉂭󼷯󯾀򎘅􀯠󎯮󼸀񿳱𒹡𼰖􆽠򟰐󹆐𒓤𗃮󯨂𘼰𼈇󤃠𰏽𐃿򞃮􅹠񐨎𫁡򏲩󰼿󑏢󧄾󿠄𪃭񟠐󼨝񭷰󪀏𮤃𚼠񎯵􁃯􏘖􇆑򡓵􏽁𿤂𦿰򯬋􊿰󿗰􅅠񁐀󽂾𰯽􍀏󀓵𬀐򏯬𕽟🛭𖽞񢜖󝽞𠗽🄎󽘄𑸟󐿸􊹝􉤟󵊲񱘖􊾻􁈡𒻰򠓵󶿠󯃠􅾡𠣔􌼀󎯶𮅐𾜀􉄞󏏲𑀟򈄅󂃁񯌌󾾟􀴏𒂯񰫝𞁡𠐗󳁀񎯲𝼁񟼏􏧯񯠉􉹯򠐃􍸯𮫳􌂱𿷞🸰񲀐􌅠񡤈𑂰󯷫𙄝򍚕𙠒󿜞񃑠񜇽𦱡󒳱𽄢𱃄񍎣񾏅󔊝򰵥񌃑󓄶󋆂񊘸񭵯󅌄񋀭򯨘𨓂󀸬𻲄񘭔􄌃𥔭󇀢󀣓𷅤󐲒񀾅𲴼𖂵񂑅􌁵񵳧𖆑𰐃𔾿򠫲𖁁󐸄𔿱񢜁𦽐󢄞𫂑󯨢񜽯󟤀𕃂񱧰𣈁𑼩􃂿񐗮􆼒󏰈𶂂򐄂𢈟򊘒𓼡𡀃􊺀򀜖𙆏󣐫𕲏񄈫𢃏񿀅򨹀񁔕󻼺򲴱񲶾򲑿𪟰𴜘􅊹򇼽򏸺񱥿𻈓󒋅򏈇󑧪򏟿𗕿񍙃񧽿񨟴𮃖򏐮񄰶󫟷􀤅󟩘𪷂𻧮􊽒󹟽𗼠󷝻򗿓󁊀󹅍񨅍򠇂󼭵󣧙񺥢񂌘𘺭򼻖𢅟򲿩󑡑𱅐𚍮󟻸􁆍󯏸𘈓񰻽𻿈𮗔𧑎󤇴􌥲򏏚򑨠򌚭𝀋򠳘󽐭񉸊𭺲𾧠󜆠򿜐󹽢񬷹𖲀񫈭󫊠􍳯󻆫񚆹󦣓𞅅𪌣񢄘𧅡󏯔􊂐󂇹񎋑򏼫𓉰󂜖𹂱󎬊󾻏󯨙𱁂􁛶𞕢񐴸𩁏􏄡𭾂񀌟𩈥񒘜𦏢񢜏𶁗򡐆𬾔򲁐𣀟򿳞􇌐򱀓󼁮􄐰𔽒𿻲𡀏󾻻󽂁񀧽󶁯򯈎􃽠񑌃𛾲𑯯􏂠򱽎􉡟񰻧𬅀𲨭􏄿󠌃𘄿񮜋􁈟򁐉󹸯󐔃󴂈󑌜􁾐󟠃𨁏񮈑𒁾񯘙򹶲𲔀𔃏🔹󸂏򟣴𐉠򯿮􆋏񐸄􆀡󠰀𠾀󂗯􅂰󢃣􍁾򏈋򪽯󡸑􄷑𿃣􎷰񭐏󴄏󯼏󻅀🨭𣼍򰬃񃼠𙷽𕼀󰋵𙩰񁬃𕀟񰫽𲩭𱈥􃃟󐌘𴅱󯫵􄄮󟣳󨺲򠜕󸽎񏐈􅀱􀧶􋃁񎿺􏾐񰘘󧿠󐘊󶾟𯬂󹄠񠼐𛼀񐴂𣿾򿸄󓅰𰬂󩄏򞲷􎿀񱠀􆆯󀌞𧼑𯸃𬉨𰰘𗿏󰋧􁏡󠧶𑵱򻬗󵈭򎿲𑀟􁏘󱆌򡟵𕅁𞼄􄾮𞨓􀲽󞗹񇁞󡓿𝲼񀨃􂼏𑬆𙈎񯟭􏺟򐳹𖔜🃸񅽿񐻙򺆐񟠅𣸿𡄏󽺏񐨹󰹞񐸢𐹈󏻱󷼁𐔍𾂑󏈛𤊀󱗯𪀡񭠍𰌣􎬗􀄀𯰇𧻢𼇷𡐑񒨔𮃲򿨾𓍁󰌴𼀠򰗪𬄠󏼘𪈠򒏺𵯡𿘅󸃏󰴂𳄿𣜅𬄯񰟇󵏾󣨘󦽟򲣳𢄏󁧪𓁌󎇛󙽁򏯶󽿎񮼴􎀐󠋛𘺏𞟹󿻀🷄􄃯򯗒􀶏󮰏󴽂񟄉𠽟򑏾𛂮󰷸𥆯󍴅􈄚󿠄󹉟𠨉񀿠𰋑󸁯򁟼𛄮󎤕𢅿񠤖𗾾🻾𑃀򿓬󲑡𮴑𗴯򢰗􄄝󡔑󚀮󰼤𨆐򾯫򮄰𢈂􊇽󰤙􆶱󀴖􉼁𿴆􅿂򮯟𧼰󿀁󫂠󈋫𚂐򡯷𪀰񯜄􈄰񯐳𛠰񀔫􏀟󾛺󀀐񯄯󼽒񭫺󐿒񒓒𐷑󰸗𐓔񼐋𢄴񯓺𯏢򽼚󷳽񟷚󧶱򓣤󒉾񯷺󹹌󼻺񄂕𺴇􍸝󞟻𫉳򈎴𴹞򓨐񮽌񍧳󠳗􎉐󫳴𣫇񃁓򲣀󘻾񐿪𠽞󠸎𓿏󧔖􊋐􀌥𗀠󯇯􌇑𱐙􍌁򰫦􂋽􏏱𠁒🙅𔄦񜜛󶊱󎃷󲇑򓇻𢃒񟧮𐂱𯶌񑊮񟰋񫻐򝌕𞴱􀧷񌄎󬹔󱏁􏨔𖯿𞤡𝇠򟻙􌂑󂰡𱹀󐫵󱃐𯋦󰁀𰬂𡃟򑓫􄹀񠣦𓿐𒯭𔼯󮼓􎽲򿻹􋅣򱗬􊾄𰘃󰀂󡣯󮎿񀰇􌼾򐗸􋂐󯓐𕇎񾼕𛺏𰰂𹅏򴷯𣑁򠰂󧽮񠔏𫃯񀔌𝆮􎴕􋿀󠓼􋀞󯌣󽾎𠍑󯀞񟌐𔿯񍏮𝻐򄛸􄺀񄠒􇆰𱄈𔃰𳄜𚻒񮻻𔾁񠨍􄻯󮗫󹂑𞬏󃀌󾘗𓼏񟙡󻆀󿠅󷃟򎫾󏁸򂬏􋏳򯃟𙽚񑸫𠒐󁈫󧄲򡛞򭺂򰋬񚋿𠀌񊠑𱆽񈉞􌀿𚈢򼤓𦼳񣘐񘌋񔎁񥂑󯘻񈵯񒩋󇕁񣇼󱎔򁃖𽂰𤈠󏁎󶍁󽅠񏷿𨀁񰴋􂽟󂰈𕂱񁄡𙼟򀸆𪿠򠄫􈃠𑔃𪆁򁇽𒽱󟸍􍁣𰔆󾁲񟇺􇁁򒰖󭼡󏴰􂁠𰤊􋁲񿜣𧇿򁤴𚽚𡌋􈉞󿷱􈴐𐓲𛽀򮋀񨕏𑄊񥐕𮭂񒋝𸥇󶐵󘄌񟊾󡃮󔒾𧼥󽙄󝽿񤼇񳉞񃌶񯯸󌒥򭴫񛁗򓯥󿱹󈺗񡈸𡦁𐺒򯱛󽿢𬡈􇖽򒆨򛼨𬓗򶮂񖷊󟉨󐴎􉃡򍎭𝻑򿈦󁱪򬬉񃅠󡨎𔳞󑻪󣿿󼛩􃊍􌋊󑁍󎰩󹎐񰤆􇭪𿻀񃁜񛯼𗃇񲇙񏋎򻤦󿸀𮨅𣳞𯆢󶁜򢉎񏸐󿬃𑉀򛻢򿳎󀬋􀀄񂩈𣃾􀣦󃼑𯷰󬽢񐸤󼀿񅜅𧇱𮴜󜾴𾠌񄽞𢈀󿴟򎗟􊉎󞛸񅄝􁿦𡵰򑐠񓸅􄙋𛶻𷿜􉂁􃓹𡽁􌀷󼀍񠃖𧂓🎡𢿡򝸁􌃟򯈇𯆑🯳𤿏񡃙󼃠𾰔󮼑񁃼􂃯󀜆𣅪򰻳𥄐𑤀𶀀󟈅􎽠򾿻𒄟􏴀􎿠󠓩􌻟򌠆𠻰𿰞􂀏򾼀󻊏񿓾𦱏񰯿𐽟𠫫󟿂񏐘􌁀𠠐𖽾𐻾󳾑򾀄󼾱񠴡􎼾󾨌򑸰񭫩􍩡񟐅𛄐񠇸󦷰󐋾􀃠񀘊𛾀󏸀󿺮򯟷󼂞󱁈𗺏󞘅𗻾񯏽𘃮򐐃󳾲󮌩􂾰򀌕𤰎򀨇󹿲񭗟󹶏󾼄􉀏򜣺𖿍񀳭􎾡򁌆􆅁񡘕𩵱󿧷񕸱󐠌􁼲򾳮𖈾󁈈𫂾󯸛􃬰🟽𖴱񤋰𯂲𠸈𒾟񀣪󲹽򱬊𛄱󋔛𖊟򐠙𞼉🬳􃅍󲇄􆻱𞧵􍿾򀬘𩀲򜜇𹎰򒌊𫂎򜣪𠸮𹻣􆅐򯯦𚀭𻿼󹂡􎬚􃒁񞼰𒻠񾷵󿿓񊔯󝡐򟷽􋺁𭳭󼾮񠬔𛌍𝇘𼲮􀀖𔀮򼼃󹲽󱴍񔉀򒇾񈇡񰸝􋂞𰧩🍀򄋺𤹀𿜎􂄞򒖦𘁣􁴛𥁀򴐓𪅃񤈡𥋾񟿺􃈀񒠃񋌒󾘨􀊟󐸃𜿁򱐩􀅣񎐧𸈀󰜊񙀆򢁂𨶐𠏎𪇑񓋷󾽑򍿽󩹱𠻲󸿏񐟴𩂡𱸠󮄿𑧙􈻠񏰣򽿟𡔌𹁿򿐃𖇀𢼋𗇰񎃹𡀑𾈕🁑𠻰𙃂񹰌𚽁򠴋𯾡󠻴󻿯𮸕𓑐󳛹􅽟󟈂󿃑򑘗𠃀񰗺𢽡󐳼🻿󰀙􅂰󎨁􅴠󱃵񁾯򑏩𡋟󐌔𛅡𿏼󯁎򐛨􎃏򐈌𖿀񑬆󺅑񱷺􆀡񎬌􉁰񿴕𬻽󠰞􍿀𯓬񎂘򏴤𕀠𐳴􈉠󱳩􏁮𦷳𩭝򭨒􍇁򀫝􎂥􂳘󛌮򵇶𜁑𣌁𺹍𠈞򷇞􆅙󿶝𽠋􇲃񍤈𑍳򟾁󰬛򑳭󒇱󁲚󋂁򯤑􏎯򂛔񄄭󣜘𞂂񔛾𭝳򲉇򺅹𢗯𝋾򟽈𥉳񁑖𾅓򟟕𤃱񽿾󏻯𑣚𵈵򁳹􆺲𒸚􊿲񲻣𲄾󡎚𩷠򲻶񟷰񲴑𮺯󓀂􀼰򓋔򣻂󁰯󬒟򐌔𨅒𿇰𙄤𣸒󲲒𱌚𗠝񈵉󴂐񰰇𫀡󢨉𛅐򰰐􁻯󀯠􊵱📦􀂑򯻩󮿾񯑁􎀞򒀫𩺰򀻫󹂀򀯨󪇂񀰕􁿰񐰒𑶐񯟭􇸕𐈕𻻭𿻫􌿰񲛪󮼠򭳶𗼻󍿱󸋐󿚾􂃳􏳪󿽿𐇽𕀠򠤁𢀠򟬄􊼾󰓰󹵰𑻿􇽞򰴄󥄀🄎𡿏񀻝􇷏񎏳𑹀󑴡􌼎󏜈𬽏𿰃􉀰񐃽􂂿񾟥𖆀𱧿𗳀򮋪􇾭󿯿𚻠🈀􄸀󢷸𒷳􁳵򏰅󏨼𭄱𲣪򼉢𰀰񅌒󄈦󸸤򢕍𙇾􁲸𧗴􁸱񧹯񐀋󜆳򌳰񖽢󂏗𣁣􆁇𗊐󟨫𣝟򡸡𴋟񲍓񅋴򱤺𪵬񽙉𛗠򭙦𪭠򿣺𧿏􏃻􄀾񱄉𘃰񞘢𣃠򀬎􎿯񱬂󺈡񟗇𜆛𰸖𥄿񟓶􋐰񠃮𪆟𐿯󽾑󀏲􏱀󠇱𩀿򑄥񋀎򐧴񂄁򰯷𩾐𲀑𣂀򵌃𻻿𠈆𙂭󾐕𤽟񏬩􈀱򿈆𑅁𾿹􉃐񰤊𑇯򀜈􅄀󰴊󲌑򁠉𬽡𞷴𑽳𐼝󽾁񐬱󺅠𡠪􍀚򠌃􃇯񠯾𽉐𮷻𕍡𰃽􌿞񀸷𤁎󏢵𖃢󐋷𕿮􉄋􃃢𐴦􆿞󫬡򑹽񟟠𛺞􎳦󅶮򮤀󜀟󓅐󴿊򭹀􃾶𬏖󖹾󺲪󪻽񜇾򶁌񐗎󣱀𲎺󰲮񟤁󔩝𯏪󱰹𾻜󀽸􁋽򡹓𜘖󃏫񠶩󦳪񳌆򻷠򛐣󸋁😋𥻠񁐑􆯾񠓮𡿎󏠌𩅐󿘙󽈐򡌓󰿸𮰏􍆁󱔁𴾱🜍􏅯񿴉􅼟񠓩𜃯򞿿𛷱򎷽𲿐󑐃􀄿󲃚𤃐􎟧󽊝􁄔𨂿󠃺󊻐񐄦􉅯񯻩􇋳񟓥􃿝񜋪𧋾򯣳𼂯𑃥𢀟򠔎󘶿򰬎󥺑𐘗򿒡򾄊􁆌󣃾𙺝􏰃𰸞󟧟򷼱򈆸󭈰𓋸󾽰𿫹𻽞򏫽𓿫󣄖􂄑󠜙񁼁󠛦󬀿󏓰𘾭𒤇𛽁񋨗𖂏󡗵𪽯񰷷􋨎🗻􆻓泍𑃱󯠉𘶐򠬍􃂞򞰇􏀯󁼄𛊐򟈈􊾐󁠇󸁀򠜇􁅰𠷶􋻑򾸒􁻮󵋓󣄯򯳹𘽱񯬆􂀐񂘋􈃳򲓱𹻂򏅁𥼏􃗺𐸏񰴦󹽎󍷮𣁠󾃧􈉠񠓺󉁥񢐔󹵿򠃱𤭾􎐆🾁𬓙󻵢󭨅𾦣󢔦󢃾㒞􉋐𜄄􂀿󭒺񜳫򌜪􋐱󨇇󖇡󑧿𻊰񃴔𶈁򄐲􇁰󁟙󐏲򱬙𤾐򭜓􂔁󔱑􄀂􀣹𧿯񧧮𥁲􏯣񌇒񿟅𯌏򰔅𑅒򂬿𴼒򯬗􆉎􀴘𠅅򏬭񑆞󍨀􉁢󎍙󿰑񽻛𺇾񢤊𲇏󐴥񙀠񯧰􊃠𠊧𝻡򍐒𙼭𮗵𽸑󠐣󮻀󂷲🼝󯋶󬻮􎢼𓵮󘻩􁿠􏏜󲀽򭘔𺁏񉬆􇁿񌠣𑴟񟿸󱺠𾢥򻷲񁜈󱂐󢐠𨱾󡘈𤁼𰷻𗿝񏠃􋼳򝫞𺹀𯯯񃅏𿟬􇲿𓐂𓉾󯨛𚷿󐇷􊼮򐘌𰼐򁬓𢵯𮨒􇵍񯇖󲁌񽁍󥓽򯇒󾵃񡋜񫃍􎓑󒹑򡸋󻷀󏙑􇂀񞰄󱂯󏻹􍽯񒛬𫽟򠸕𮂰󱣲𺽁򐻵𪼞󲋲񂃡𡄑󭾑󮬜𚌁񠘕𼆱񓏿𞼁􁀈𕰢񱜢𠂮󡌘𾀯𯼚񋂁񏌐𒁡󢿺𮺯񏗗񂈢񠬘𘻻󯇽􏁟򿠯𓾠󏘊􀂿񰏨󸁂𐸄􂺑򢐘𑁿􁰊󭇠𚳺􈶠󒀎󽽏򿜆􈁞򟸏󹻐򯿳𞽋𐐖􁻐򎐘𔎏𡇮􌀐򠷜􎻾񀠬􅷁񠘼􅇡􏌐𛼠򬋵🹒󮯇󮼍𾓪󔂏􀔉􍶰𿼠𨇑󁨃𝽏񽈄􂹃񡐈􈅠񯓿􍱿󀳠𪀱🐒𺀿󰻿🻾񬄈𴌠󾋴𪈙𠄡󲆐񎼆𻀝󀐆𣁯񃣛󞁒𮠍𧆝𯊄𠽽󀋻󦄮񭏒󲽏󀋣􎈝󾭉𻀀󏔫𒾠񑰛󿉭򠘭󀺠򮯚󆺁𝋟𚂰򐻵𞁮󀔐􀅺񞹘󭿡􏓪𖸍񡒿񈺯𓟨􊍟򽜀𝶀𱽃󽻰𾘇􏅱󮟿񱑠𱿎𵀑󁸓𺾢򀔞𜄀󿰂􊼞󐔋𳹑𝻬􅺎񭀎𘬰󰔮𮃰򰃻񢷁񏜵𢀰󲧿𘿀󒐐󮂱񂐮𓃾󟷕𩄱󟌍𛅑񑘏􎅣񐇶󵇿󀐻𬉿󮼂𑇑󀨦𡂝𰄨𢜚󔯲񂍡񁍞𲷄򰨰𮋢􁭏񄻎󃘢񲾞񯘣󼾵𳉀𻊍󎷾󿈢򒲲󥊑򳝌􈌑񁘯񀰜𑠌󨋕𞔥􉔣𯼪𺋅𣐹򉀇񲫜񜉥󑰻񘊹󮬧𓑲򯳼𥾁񮜡􀿿򱘎𙃏񠜌􌅏󎐢𲽑򿤕󂇀𸰂𨽰򿨞𛀠񲃴𕀰򀈊􃺀🴌𪿠񿸗􏂑𿐫𠨐􀘅􉃯򯃾􏇞񏜉𜁲񏫚𢁓񢘈􌺐񔼏􇁂𡗳􆀟򿷡􍁀𯈎𘁯򿰤𦅿󡌌🅀񁸅񁱂񾪼𩇽򰻿𑁰􂤙𐃱򡴑𢿞🨘𕂿󡨑𗿠𯰂𧅢􏼏𓃰󠔉󽆑񿠦𼀠򟇵󯼞񡨂𑃀𐵈𗀮񑌠𮁐𞓙𣦎򿴌󾄮򭧻󢲁񑄝𧁯񾟽񆻍򭯜򝷿񵇫󢁭􏃻󵂏󡪲𭀁󱟘󪳐񱤏󪆝𿓵𫻀򼼆󅁎񜧩󮶠򍌘󪭞򒟥𘷓󾫩􄶾񜸋󚹫򰗔𧂰侮𕂢򰗵󾼾󰌄󼃰𞿳󱺟䵖𘷀󰇺𧡡𻣼󻀀󮬉𘆝􀐁􏻾򏿢󲿰􁛾󵁎򞣶󳾀󀋉🁰򾿹𓷒򐔌􁀲𐳭𮼔𲛬𦄁񠸔𜯀󐨎𺅀󾬏𖽓󑬁𑸏󯴒󶄂󎀚󵈂󮠛􄂎󿼉󴈲񀈄𑄟𠴤􃿝򫿹􌂐󑈏𞂽񟼪􈏞򢄋𨵟򑚝󾹂񐌯󹴲𠤏񊀰򎜍𓃠񛐜􋃰񮻽􎆺񲌍񃂢󯠣𝃿򟀣􎄞򐷆􎼿󟀂􈻟􏳷𤃹𮻶𪁏򜣿􌾰񱰓􊾏򞠗𔽟𰠍􆁰򿴜󿀣𐤋𣅠񑴕𔉰󰐀𛾀󀫯𚅰񀰕𢻮񎡐󳊯󠤃􈽰󌌛􍀿󏬚󤽰󃄁󟉎󢧶𴀿󏰙󵿻󽣺𫱮򯷏𖄡򑈡􄾁򎟤󾺿򒬑𘷯󿃫󶂪򏃑􎂏𝚼󞺭񢷜󺊬񂅉𱳠򝷥󶾀񠣨𘁱򉴀󓑚񝳺𬺓򁌿󅱽񑘤𠻟􎋪􎉲񯠼𡶠򟘟󴽀󿠈􈼍􏓯🺃󭓡󴽟񁯺󾹯󀋧𐂯󿧟󮾠󐓸󗽭򢋇𥂟񽸱𤾟򲇿𫹓𭨥󾊠򟯿󺀞򯋎𣌁򏿓𸫮󲷬򸮾򜬄𭂟🔁𡃲񯣽𭾞򏔠󎼞񑸆🿯񟋿𠇞򲀄𥃒🍁𗅞򾓴𔃎򯳰󴀰񟆺􈿠𑐃񈀰𾷢􇊑󾢞𖺁񟳡𦺠򏫷􋄐󀐋𙁂𲔖𰲟򐰋󿢝򭛉􋁐󏬚𜽯🫻􁾯󓯿󽽏񞴯􊉟񿓶􀶿򿠄𧁍񏣪𕾱󬯩𥈑񀟿𙽟򿘡􎉞𯗐𠶽򿛸􉾐􎧑𱼔񎘎􆷭򮄚􋋠𽃨󶹿󱨃􀳱𐇻񚽗񰼀􌾰󾼒𫂡𿜸􇇏񡤄􁇏򲳿𰈿𾰖𮿐󭼯󳅰𿄒𠽠󓌆𙅰񴛮𐂠󡰐󿸐𡔈􌽲󒄌𝾾򾨕􍯰󟠈𓋟󏗸𗀯񑘧𙁑񰸟󈑲󱔑𪹰򹳾𷁰򀣽􎻀񾷳𮁀񰨇󭄟􏨙𦾿𞫫𰄏򀄏𪲰򮨒𤂏򏘞𢽐񁨂𛿀𿄁𐿏󡀘􌃰򰬈􅃮򑏾𨻘񏋻􂂁򁋱􄿱󞿵𫄿񑬉򾻰󡓾𬃟󠂉𠇯񲇻󹆟𞰁󷄡𑘃𒁠󰠘𡄁񏜝􀂀󡃮󹇾򲈤󮅁񭬂𫃿򠨬𧃏򂬗𞌟󏼍𜾟𾜓𯃱􂃨􈀰򱻹𝼑񞌈𥾐􁬗𫂿򱄲󮊮񯜝𲄠󍏯򢇐􎴆𦽞򽫨􈴱𱴊󮻂󍫶􇿟𠋹񁁎󾀃􎶁񾋴𓐮𠏮􏰍񒗇󬽾񀈖􃽎󾃼𧷱򻐋𹂏񐰂񂑟󮇁󘄏񞸒𜵠󠳜󸵝󁘤񗹠񂌆􀷁򁂮𙂳򞌚􌁏򑠒𨎏𳀉𜄑􏳻􉹮󿴌􊅾񰓷􍃞񯫠􈀊񑛷𣉒򟠕𯓯󒤄񉎠󠀦󼾠󞔞𕀰𒘨𶺾񏗱􇅏򀣦𤿿󞘙𢼟󡟹󽻰󡛥𽃱򑃦𙼂𑴉𭀑󍌗𼁵󊹒󺊒𢴖񷉭򵠉𵉴󡴱񣐭󮱋𷛠󄌔𱶐񦘞񍊿󭟭􇃰񱠪󐷓𒐢񆿃񁠚𯇫񜌜󹆂𶛌𭾵𑷺𵗔񔕦񂝁񵣌󿌳󶈍񋓒񫿷𶹲򑠁𻆀𯋺𫻟󯘋𖌟𾰎𗈑򏻣𫀿󱟴𺺐񏣵𫀮🳰𠾰𒌭𞾠𠔋𳽀򿜍𕆯񯜙𔿐񎨘𰿻񀯱􆁲񟣰󼀠󠠋𖃠򏔛󩼳􁗭􀄠񀢍󫇮􎨎􁄒𠐖􎂯󑨏𡾠񐟯𵾠󑗾󼆀򠤓🇎񲀉򻃑𾟱𤿰󏰮𗾱񏷻􍈯𿛬𔾰񟐀􉁟󑨇𺻐򢛵󴺿񰈎𤻠򾸕𻅡𡟿𣽮𳘄􎀑𮜐𪾁󰠒􆇣󿯔񽈽񭇺􇷒񡴃󼐼񰈦𹟿󒫰􀾟󨄁􈱎򿱏𕄠󏟿􊺰򮫽󤆟󂇿󮽡󟤩𺷁🭉񘆾󳂊𴇏𝇻󭻠𱤄𦃬򯹍􃌑󂗠𙶮󰲹𮴮򝬈󏏯󀫽𗄁񟷵􅿁𾄉𐷞🏪󼂍񰧢𪂏󐨍𦉝󀓈􉼞񎸆𚅟񡔎􌸮􁀐𦽠񐋥𚲏򐯪𠺮񟻺󲅑𰤋􂈰󟋿𘾠񐃼󼆰􊗳󻻐򐃰𪾭𠌉􍁮󲄧􆾑𰯏􁾏🇁󕆑𒗚𞿡𢋺𩀯󏳑􏸰򃷻𞇰񝻳𤼀󺧘􉵾𐻗𹼮򽇩􎿢񯠌􋼈𠨊򬃎󠴐𸺿񟛰󺊠󾻒󹅾򿗳𼽎𾈊􂿢񭨟𐌽򿠌𔃏󐛹𜂠񮬌󔁯𿣮𛾡򿣭􉂟򪀇􅉏󟶰𘿏􀈒󽄁񰠊𬂟𰀈𢽰򱄁𡻠𱌉🾑򐰖𒂀𐔕􋁟񮴝􏽡𾤁𫁿𠋾󟸞􁔒𧾒𐏩􃂑񐿬𤾾􀜠𛾒򀴴󵏭񏓲𹿯󀛪𨻭񠤒󗼲󴐶𖸰󑸋󪿏񿥱𨿿񏗯󨁑󉯨󹾿򮣩󬶞񝄞󽾲򀌞񍂞󳓐󹼏򞫵𐽾􁚥􄪳𭗽𛿏񓬞𓱮🌓𰂻񲇣󽂁󂜐𢁏󟳭𛴰󒝂𗹐񎿰􋐿򴟥􀇯򏭀󞁍󯠎􁼃𮳲𗷁󠰒󿲾󞨘󠹎󯗭񾺯򾸝􄂮򳛑񈅳刏𩄣𽿦󞽕񑐦󡌝𽐺􀪌񟇗𱄀񴤃􋇣󏟯􃅀񾌤􆰤񠜪󲉯􏌆𳈢񀔘𱍈刟􏇀򐜌􈀎󝌂􆶰񑻤򾹮𑓿􍄐󑋵􁂱󏧾񀁮󏨏𐁑򞔏󽺀𿤂𡯯􀣣񉎢񟜉𼁳𝄕𘾟𱋇𞾿񳬯𘿮👿󼴐🫧𛼂󱄇𗀉󾔱𾁑򬋵𞼟𯯵󾄞󃗸𐇿󰰑𢇀򞨎󳄲𝏤󳄢𒋌󦯟𓟸󾵏񮴌𬼖񎐅𔷍𾙮𖴽򀀓􀎐򡗸􍂞󣏺𪾀񿈆𠿠𐯸󾀏򽸌𘃱𭣳􌂯𑣠𞼿󰼁􈁿񾷦󳂏󝴆􊀿󿸁𢾐🄖𥿀򱌊𔄰􍔏􁶞𠗯􊽐򟔊󰼑🷽􏄰󯴓򧼒򟯽󿄰񀈿󨈏򾷾𚃯񟔓𭿐𐣻𞾠𐻽􋿏󍿪𐆀񏐔󻾐𡃜𣃀𝠁𞂍󀃵𝿱񯻿𜼀𰯵𡾑🸋􈹰𿧹󲿯񃋭𢂱򏤉󻰟򯷿󿿏򮤖𢥂𐃾𯽠󏛨񉀑󐀃􂾐𠋡􊅞𱐂󻼞𞠏􈃟񲛳􊼀󽌉󬃀🔄𞱯𿌊𞆁󎌄􇫢𞬕𣺡󏳛𜺾󏃵𦿀񿬂󉃲򟜿𘀞򁫪𳻾􀈈𑈒󠫻𩻲򠫥𰀐󀻊󼲮󯏯𤾿𢏔󲂓󱐙􅺞򂻛𓄂񯌠𚏠򡗸􏼠򲓗𬷦򾤋𞴌󝷽󻹳􏜌󾻏􍷰󵆰𠂾􃌾򮐞𒄂񝻰񗱔𮯵𼷾􂋵󱸮񯗹񟇟𖨢𕸏񱛿󤸭󣃋𙻟򱃻𞃳񱜯𢅯􏋷𢀞𯏷󿁑񟬂󴁐󾠄󶺏򍈀𜌱񒗹􅀱񠌩𐾒𿀔𷀰󐠃𔂿𠛭𐅍󢻴􏮑򰄛󺿯򐋹𚈿􁀄𕾎󑆟𱊀򲔀󧃀򀗷􆇠񁄀􅽍񚃤󰄿󍛘󤴠񞔼񍆡򿁐񛽠򃛵𒵴񾚬󰹽򐛱񑸾򱤷󼼐󋷴􋵿󀨘𻧞񑷏􉲝󔔷񈹝㫤󨐡򓼉󁺮򭓸񸼅󋳲𡓠𡓾𲓽𝬏􉂝񂛒𩇡󐔡𞁐󿨜𕺁𐓺󵿾󒋎𲻮󿸵􏳮򑈘􂺟󣏶󻲾񍳓񂲠񍬆󸀰󂔟𖽾􀫷􉹏񽰢𧷽􁜊󛽾󂓾󽢠􏫖𱸯񑸍𓸤򌈦𗁐򢋟󰸠󰣺𒈱񡴌􈿏񲏸𭃠򏣞􊵏󏔔񇿟𳀝􎾰𭻐𡫰󠤷𙇯񾷺􀁮􀓶􉾞񃳻񌃁󯌀𼿠󽯸񃽮񏄍󞺳󜧋𽇜𑰬𷿎򐀬󓺿򶌚󏇑𷼍󐃯񡔂􈀎򲇚𐾯񝄉𞂏򠧌􊽞𿧱󖃽󟠕񍂏🃧󻂄󟬇𫸾𒻫􁻲󊌡𮳞󬤉􎏀􎻪𛌐􁓠󪂁󑓧𵸐񱃵􉒑񼧿󺁑񭠌𒍟򛝝񆄠򾄾󕩋񮄿󦃀𰰌󻁏􁇚􂀐𱋵􂽾󡤓𓏎󰗾󦺞󀋽󳄾𡜀𜾟𡼡􄃟򰬏𚾀򿯮􎹟񡬑𭿩򐯨􏅟􏄬𪼞󰿾𢁠𿼉𒽯󀷻𒶬󐣝𛷏򁌁􋿿𸻵􆾂𾻡󷁯񠄏𰀟򠤖𕀑𱧽𬅐󱛢𜻰𫐈𣂂򎘎𗁱񠓸􊅠𽗯󷀂󠋴󭁁𐈜𽺿񎌇𕀟󟿡𮹄󞨖􂅏򁜊󸀁󑐒񃹟􏇖􄎑񎐥𗂏󎶮𭿏񁻲􅸐𰧨𛽿񰌃𕼲񒟩𕿒𱟙󴉐󁤥􈽮񠐁𻿯򁌇󯌎򎸑𧼀򲷏𖽏񰔁𛿼򰔐𠻡󁴃𣈀󔫳󯿰𾨒𨻭򭿨􋇏򳈝𤊟񣄉𮹟󻈊𕿞󮗼󽃏񎃨󽻠󿫥𘂿𒠕񝉀󟈠񸻒򍏎󵈳򮇦𛌿񟼘􎈿󠸻𬻱󟷔񕃞󏟸󉅤񟷯􈻠򞓹󚂎񒈏𑂰󀨎𼷏󞐃񈶒􀗯򟄑򐧢𽿢𒛤𝅝򰧥𲃯򌤈𢹎򐔈𕆐𿳩𣀮󟤈􁀭𱈍𺾁𡼐𳸰񐈂􉾲񂠆𞻔󰄒𨶐񎌑󭇮󐠕􁅐򞛥􂄼󰌖񛂒􏫾􈁠􍰋𩴱󱛪𕺠󋟠󈌂񠬀􊄿󿯮􆿐󢄮𚃡󍱁𐀁񿇪𤂎񑼢񚁃𠴼󻽭򡳷󏊠􁀪􂴏񁨒𣿏𽤚􊏟񏐋󤺀񟇴񂽢􏘃𿄀񏴁𻽠𡼍𰳯󢌆󴼑󟔠󻽄😰𒈱񁃳􉻯򋬊󶅏򠓻􎽀򿇴𜽿󡌐𸼠򰿸􅿐󰟴􁆒򠈗􏁞򰠂𖃃񠓲𛾏󮘰󷇿𠯶󥿠򲳿𜄀򐴎􌽰񞸅𑀱🷽󲿠񏻲𑾀􀴁𭀟󀛱󻁑𿇾􈄺􁓧󶈏򏌉􄽏򐣷𠌰򯤏𤉒𰠍􃅭򠃼􎅢𠔍𔀿򿳥𬽟󱌉􋆝󟯃𶾱󯨎𑪀򿰲􇅠񿿱𖼿򞻃🼱󞌅􏺟񏸟􅾟򏧻󭾰񾟱𢲠򝰈𱅱󫬠𧁲򐄦𒼎񫧅􍻁򑫣󩺞񁬢􈈯󱠴𸽢𨇇𣃢򩴆􇈽񁻙􌇝񬌈𳮰򍓶񧷮񐓜󱅱􄋈򿸐𰜍𚇔򢭆󦱐𱐓񂵞󮯨񞷓󠚹􎽴񄟅𻼱򳏌񎳒𱫥𜵳򡷤𥻍󝀃󧇠񈛪􎯎񱃅󯶐򠸐􊀑򽢶󔹺򐣯𰼽񠿞󣰢򮟻󱲀򺨈󯅟󂋚𜊝󚯜􃹁񁻩򗂁񁏼󨀎󃲸󽷍򂫣􋁡󝜲󻺿񟧽󭄁𞻯󯶏򀣚􋁠񌟆􆹿񞰖󴁿񚇵󴼎𯗏񰺡򠣹􉀽񯜌􉆞򞋳𓁭򬿡󱷎񭓘󺃰񰌑󤷬󿗃󺼐􁏱󻎟񲛏󦳠󌔱󮂒𬏯󪳿󮿸񎪞񬧪􆾽󲤪󨅝󀬠𕈀𐟊𜹠󐇷🀐𐳮􇈡󠈞𶵠𢴌􊴀񰗌󭿯򑗪􂈰󂓶𝺐󟼓񈽾􎼏󲺁񁇟𑁠򾌿􀁳󱧫􍈝򟜝󫂀񭴇􉄔򞓻􅂑񲐉𢿢񠄭􂅡򏈍");
static const Tensor<96,48> layer1(U"񨸑񓷘񅃃󣞲󲏒񭄅񎢭𩘽񁊻𻴦󠕛󈑞򫯎􊧊񍭤􉆽󍡾󻰠𤦻󦇕򫯙񰼁󌨢𸤽񤜪󣴶򜱣󚜣󊏒󌵞񌜪󣚽񭧈񓸃🔻󏫕󎏖򜔷󌦪񷴽򱲹󃵪𖡳󥮔񾏇񞎇񍜴򒜽󂃀񣳜򄺋󝔁򩏒򾴫񌪍񭦽𣊟񃰢󦎻󄵝򨯛񝯌񍆇򉾽򈿌񫳫󄨓󫯈𱯔򏦴񌕚򁼽񚥂􋲸񮞳󮃅󓮻􄉹񊛃񞈻򼦨󣭛񗓣󇸞򐎿𘑬񊹭󘨻򌭇񃬽񹳳󀕼󈎬󱔘񋠴򵬺𺼖󳯃𠯃󆂁񾎵𯋧񊷜󴨻񛟩򳭨󇽓󆡹򱎢𤢮񋟂𞤺󅀈񓬭󻒓󎂐𡏀󟪂񊐧񗼺򮚢򳭍𾢳󆸵񹎼򠍾񋩈򘸻𽿇󳨰򘯳󉴉񺎤򟝵񊁗󩐻󧣆򳪇򢐳󄤏򺎰𶰆񋀷񷸻󎅸񳯿񉤃󀘞򰎳򈬖񋔺򶴻򚡚􃮘𔿟󽿦𒁐􂕩򑁿🆧𜁡򛰘񔽭󱗡𤋾򯰛󽩱񱔲𯻍򟯇𿺬󰇌𺿴񡀗𭀒򁠎󾭎􉟾􏁲򲜓𙳠􁻾􈾽󣼆􌴍􀇄􋶙𮍊𰹡򿠟𔽠则𑾠񰸅󠱐󿬵𻽯򟬛󩃲󠺡󠏐󽷼󊑃򐟦𡿩𱤙󁿾󠟲򲆀񎈚󷺡𳀛󎭨𤎾󴂋򶪪󹇑񥓿􅆿󐵿󶃐񼘬񶱞𝆏񕇺򙣿󯤒񰸳񁶾񵯨󕊁񿫝󯥹򡻶󶓓򲐎𾃱񱠓𼿰󀤉􄹫􏘌𧸽񱈑󅉀󽷌􄱒򯷜𗁯𞠽󰃕񄛬𺙚􏺝󦍾󗿒򏗋􊯅񛅸󎹋􁴱򱒝񬏧􅮋򑅧󫘋󀟱򇽨􈸄􏻪𺿣򜯦𜾒񉳣𙋰򲇻𜰬񭔡󼀹򠔍𞃯󿛅𗱨󀾓􄼻󀨏𔾲񮠉󻿽򐫖𝄽𠪳𲡭󀛩􆅠񱆑􉸱󞓓𕍯񡀗𞸟𑨒󪃟򡔠𣆁񝄅𦁎񈄃󼉠򐇩𪽼󒜎𙁰򳤧𫾑񞣣𢀯𬋱𮃿񾣲򽃐򚰌󢄯򘨔𨽑𰂩􊏰󐤄𜧘𯃀󼇕𑳴𡻱󐄍򟮏􁐎𥯢󑧾􌻟󡣺𞍠󤣻󬹾򀼂󼈌򰀽􊃁񲑳𬻍򡠡󿆏򱴰𪄰𫛈𷂀𿡃󸊰򀛨􏮿󲋪𔓁󾓃𞄏񱤙𜂮񜢁򩭎􏦚񝺱񚊳񕩒𹆲񀱇񽣥򏎅󘼫󓐷􋓂󈿟񅷱򑟾𥣨𖰻񇋮𦀠򠼒󪷠񑏁􊯱񿔏𑈏󯻿𗈠򒴆𶿑􏰇󼂽󰫒񒃮󑄙􏅰񠸆񆄀򃬇󿃱񴏺􌁭󏢚𝄒𞀧󽁁񁨕𔂱𰯭󤽍󀗾񝻼󿷻􆹟񑘏𳇏𣜢􅌮󣰹𰐎𴻻󠱖򣧱𼻢󖆾򽢏񟎺𓆡󲈅󰴴𔈍񓪊󍔾􀽌򿼥񔻬𰷉𴄣񅗴𭙰򋎶򗿂𱔹􉾮򠠋󻉣󀨦򰅰󰷧𻃞񉛯󴄗𐸮󱓓𔄈𾻺򟜈𮅜񐀗𩍽񜘊𐅃񿓱𗧱񽃶𶿛񁬈𬹿򐪈􏁽󯉉􉹯򾜍𮀁񿐛򩿁򢸆𭾰񀀱𗩑񏰂󩁲񎨔󾂰񿿝񃐂󒘎𐆋𯺇򥀈𡌕󾂠񁄜󴼠𸓸𢿁򎷽𫄌󑊏􋼎󲀝𙂬򒰆𰽠𙻴񂄞󠓺𰾐񈿶򵄱񍨚𨀱򀜅􆅠򓐮񋤢񍬁󿇎󟠌𩯰􂓺򮽏񔛨󷢹󒘡􏂟󯌝􄶏񟅅𗀡񲔃񄱟🄹𛄒򀗅𦏞񍫷𧉿􀷠񁔽𼋇𝼽🇅𥂱򠳣𥎀񸊸󣼒𞸨󡁀򒼨󾸢򯜄񁈎򟠊𑺑򣰈𐾎񎷴𜻠󞄒񂾴󂃼𦀾󱣴􋽂񀰸𳀂󞠒𪾡󲇯󈊒󇽄𫎧𯛮󘘄󐔯򀄤򝧺󡮰󵷾󣶮󡯔󳗽󪵐󈄲𗀪󩱐򤬮񙹑򡠊𑇿󍀏𐀻󟴝𦽡𰸦𝾽򏿟𮻠󍳏󭁀񮠗򑾲􀓹򷇏󛳽􀀏󓳾𡊀򿫯󩙇񱃂󓣎񯶁󬎭񲧚󅦁򈇼󼠔򟂐򑰑񥲰𛋼򕳥󚽫󚧵󞴪񾠪󼒲󂉟𖿿򮤦󻹀󄦉񈎍񋋸󗔩򭙖󢽡򱰀񋔡󬤑󦓲󞉿󩁴󤾸𺵑𑇱𼍅򡵅𘔞𳸃𱅡񠋙󻼟𮜥𰁎𬣰􇿢񒇄𣵵𑍉񌁃􂅉𧃖񣌊𖶣𳀾򡄏󮰒𯵏񞰳򘉢񾟿􁕄򟛯🴏󴔡𢒴񴃔򳼟񧃶􄄄󼱟􀁢񭄆􁇱򬏤𾱎𞄩𝼰󧼕𷺒񍓲𹎯𼆕𿈏󼐻󟺵𻏜򸄀򪻺񜁑򥏛􈸁򟟰𘠟𒓹𚀵򀈄􂀐􁫰򻳟򏻢􆵢𲘊􅀡񛴔󈷾𘯱𓺀񠧰𒔊􁊞􆁯𠩙𣁐𡿢񭆀󟳸𢼠𿫮𳽰󠈾𐹀򿫵𓅿󏱊󺅍􀧹𦺠𡃺󹁏񀛯􅆯󎗺󢃏𺫳􇂒𡔑𝫝񓬆𯂫񢈉𥁯􁄟𐊠򯦄𞶽񏴡􏿔𩨌򰟽񚆮񀲤򷼂򄂷􁒽𲹌򀦁𶗾򖅿􁪱󨅤𙉍󬖻񧔬󬠹𨟰󈇪򏊗􏓶􏳮󑼢󭁸𡢑𢸏􊸉𮄁򱼡𞿑񂣳񋂰𑌎򻁰񢄮󠃠󎴔𖱑񙠙􄳿񰀭􋭀񟳮𘇛򟫻𛵑񟷶󓻑񏛼􇵺򟠕𡽡񺰔󌭾򸼋􂽑𰫶󾼜󰢷𗃠𰖘𞻁񜀨񭼏񠸑𘀐𳛖𸇲򠜼񅷡򎳥􅾑𸄽󶆱𠓯𣅀󿜞􁸮󟜇🾸󡬌􂃮򳃥𕇀񾫲𑬏􃈔󽁋󪗞𮿮򁇦󿃚󠨷𖃎𐴀𩾁􏔁𞿿񁘦󒿣𯌧󠀲𠰌𷁲򎠤𐆀󣸙󂱲񟏿􍆵𝯜񛹎𲰇𞻳򯸦𣾯􍧺𕀲񂴨𴾯󃋈􁶐񯄄􊾢򼸪𓇾󪇧𾈱󀨉򷃈𢗪𪹬򙀚𓇡𳖁𙂀񡴩􋭯󑳝󯂒񏬕𳳐󿇴𭯐򰠜􂧏󎀓󪃰󺨊𦀮򌷨󞃀򿗲􊈞񀎧𝸀🮶􌈜󓟾󹿁񣄿𹸞󯞢󥇟𐚮򞄐𡔊􍩟𰿍𖅏񋜨𦅟󐝔󑿌򀀚񀿸򢰋􄼑򒠛𙾭򠴇􏯟򯴂𷷴򨿲🿁𐎘𑧮􀋄𬃰🰐􇀀򰏻𓂁񁯽򞿏񞟡􉭾򟤡􊊎󀄓󬹐󏴊񋄟򠔄􈺲𯇨򠀩򁫹󶀠󿳽𸶰񜇹𤅏񥘉􌿮򐲱𯸡􎠕𝀸󽨥𭂿🩋󬊠𯔢񗽢󺨅􂼟􀄑𰾐񲚗𧱀򁏰󿒎򐳰󥆩󟜘𰍢򮘆򤳱􁗮󠥓𓬝󰾏򉔇񪂏񚌊𘅠󏈟𠷯񿔜𙀰񁤷𕂿𣀙𚃐󲟿𻀀񪏋󬾟𿌼󭃞򠯮🴏򪲁𗎠𰴎󼁑𑋾𒽑𑤏𣿸󚀢􌮞򟸈􏂴󠨟󶊮򣫽𸸥𩘹􍿞􁟹𓊘򰼃􇁫󑧺𓅯򙻾򬂯򬫬𴄞󟯈񍤁𐓽󕃐𱫦𬎰񠔍󒤵񯿲𴱣񓆿򢄏񟸆򲆡􊣼󿂐򵐏􏿀񭟺𕇀𡺳󽻱𓄡𵶺󺸳𙊎򕂹󳃰񐀤񕽎񙌏񘂠򰼈􊼿򾬂𬎞𯜙𩊃񰔖󠾓𡛤𩹯򓋣򻱿򡳸󣄘󎷿𨀱򌴒􋂟󌰲􋲿򿨅􏷮񁟀𕃠񯲫𧇡𜇟𝃁򏸿𥸐򳗴񁼾󟥘𑀑򎇩𩶎􀁕󵶲򁣯􋁟􀰣𴼲񠫬𮈏󀰉􋷐󲯥󺃮򠃳𗷢򯰕𥂩򰄞𜷠񡔚􉢴񰻚𣅿𿤜􋼠񀌊񏁡򑠙񢩎󀛞𿤮􀰌󨂡󡃛󬕰󢄑󵐚󰃿󻾄󡢗󾄠󰃽󪄏򐬟񆼰򿣸𸷯򟗘󞇀򖳮􉾍񾐑󇒙󤸁􌹞񡲢򑼏񡸀񌋉񱿺𸸯񠸬𓁐卉𘪕𢔔𝔋򢸜󮍁󔓧𑂱򑃺񚼥𯰆𘖑񮤁􍷰󂘞󺪟󱟺􄾂򁃥𙇏󡰱􌺯򒃋󲽯񁧬󊅏𒄯𭽿񱳮񌄂󐞭񀃟񯳭𧻯󁪲󽏞󾸙𢄏񐵂􅽼󰠄𹇁򮓴􊸲􊬆𞃰񁴏􂽟𯔥􌽤򘇭𞺏𱾙𗎮񀏻𠁝򰇿𐀯󀣵󛀏񱔑󷵑򟌭𩪀򏣷􉼑򯯅𓊁󢏳󕷞𰸒𘽃𿀏񉃊򐫱𤀯񀤒񉂏󣰈􅂲𬷢􁃽񱮪𧹰򤸐𛁍򲀾𢉟𹙊𳆁񰄐𷿛󠟭𷺡򲈎𱽠󰏈􊷒񞻤𖃰񍀪񇋨򎬅􃷾󋤣𧐳񡭏󰯤𑏴􆃰򾻻򵌣󡫡𭋏􀋻󛀂𮼹􎅣򁪨󾍮񝈍򮉞񒏠𐄬󌊥󵽞􍵡򛬑񑳥񛒢𭾷󧫑𮣬󲽑󂳰󗂪䳭􃉊񠏧􎆬􄿻𘄓󱗸𙎣󎨗𑃡𡗌𢾑𑻈􃺋򑏔􃂀򰰆𩀢􁟵򰂑󂗻򿋿󮴡𡅐񾸬񌾐󿌞򑹏󞰄𩩝񂣭󩄞󐴟󧻛񀬍𬁿񂇴񁯎󬻼􅿯𚗫􂼬񰎌𑾐񑟩󼾬򠔐🼏󎐠􃅀󁣳񕂵񒰏𽀰򞔇􎅠󾣴𝒣񑗒򾃩󣤓󽔗𡀘񆦣􍜢􈇖񀒩􍆿񨷝􂹎󻴴󻅿񄚪􇨃𭯖􈕀󽲜𒃴󒠾𧓟󒈚򓄠񂘩񋙍񯒯󤀓󯙪񊾡𰼁𻼮𿂄󯏄򏳾󖆢򖊭󢂂󲇯󽿘񮳻􉳃򐄓󻺾󱻃𧫳񡰕󼾺񛸇𕺀𝪤񁄔򡀨𑂮𣈗󪃡񟋿󖿰𲜗󬼎𐏭󛱯򱻥􈷰񀞷𬮁󟰋𜅎򢐑𝂐󎎄󨇲򑏳񉂀򂋿󵆟򍼒􃀠󌃦񇼼򐗏𓂀󲤮􀼛󰓙𐄠󠾏􉻐󀘝򟃡񒗘񩌌񴷮𜃐򳯋􃳿񯰣􉪑󾬈񂴯񠔁󻅀񾘈󬄂򲏵􋺛󾰐􏼰𐄁񃰁𸼘􍶎􁘖🈴򾳆􉈲򡵃󼹱񐣿𕁀򂌘𭅠񍇦󡇞􏴴𓽂󀀛𕪯𚐣𓳢񏏷𚂟񟨥󚁓󞗛򵫺𿒁󧊅𤫒𱮙𚏀𦃑󾇪𷀢񿋎󩆆񍔐𾣜񅀥򚇾󤚺󜮼󘳆򓆢򍿵򿄡𰯊𡨐򒘗򞉠񀜯󱞿􍋼򮥂񱻷𙁉􂌦󗃈򁋔򤎐򞄡𚭏󚸄􇾂𚯽🀾򑞭𘼏򰋰𨂻򞰰𮅐򪭈𩆞𱃴񖄹𛨌񃼿񜯺𬇀򮖙􁁡񞜑􄴞𯜒󅀯󣌂􃊱򝷔󫦞򰭔𡫴񏻠𢃏񙇶󆕰򊳶󪄱񲋣􈎌򁎰􌿡󐬈𔃐󢤴񶺿򡼉𬉟𾜇񂄟󰒒𮐐򮷵􁻀󓯥𛌠򠓇🁿񟼩󠂓🷲𽉁󠨝𪹌􀀈𕂰񾣭𝨐󭼗𽀢𩳱𳼏􀬡𛅜󐚞𩿮𯴂𥽱򱰗𺄯󱤓򾻱󿌵𧯑𰄕󧈏󿋆󾇁񠇽𭲿󁋶𘾁􀞲𳁤󿼋󙽀󰴅􁅁񘱛𨈿񺰛񌇠򦁟𿂰񣬲􆃭򡉭𨄁􍠲𺲑𝐽𺃯򝬓򾇡񢽑񃾂𰄝󺽑񯣮􃧬𱃼􀴟򰰍􊁟𑸃𺺁󱐐􏥑󛔏􂇱󘣧򡼀򓀕󲂯򡠈􁑠񯩏󪻶𔼄񐈎򂪁򛭐𴪘񏉛񏧴򱼾󞡰𳓒󿷞𜍝򊞫򿐖󍈭򞐃𣄢󟂅𰬔􃾯􎻰􄎠󶸕􅀾򐣷𔔀򱳳𭀍񏿠𒸰򟹃𜍫󀿈𧂑󞨇𝂾󰴌񟺠󟫭𭏾񱐀񳊀񑓏򞷏􁪧𰀠񳻺򾯰񎌑𱃺󟆅򰌼􏘊𩇏𼸌󟁯򥋾𤾲𐫱􏀲񏆈􊁟𐬡𠾏򞧙􈾟񕆧𷅰🠈󼀓𫼔􈃞󰴇𨾑󃛭􉿠􎤭𕹀𑫲񇂽򎸀𥍑򀗼𯄱񁐓𙹈𿼑𒅱񌟼𰂎󜘝🀎򀜞􆇱򀗜𐂠񡥂𢄎󭰠󡿠񟝅𶂯򋯰􄅮򿫒􍃒𯻱𛻐𬐈􊯢򏛇󺾐񿧷𓂙򠠏񀇍񠐠𛃠􆛸􋽿󟻷𞸁򑇸𔽢񿫝􌺀򏘭𣧼񿆼𢺝򭰑𨽑𡘒𿺏󶹃񖟱󡯗󛴞𰖥񰯿󎄒𙬠򧴅󜫴񑯶𾟻򋞝򾍴򣰡󨰐󣯶𪋁󂏭􈁮񊛶𤽻󜒽򧆭􀜗񟳍𫿶𔺏𴈜񎿑󏣾𨵒񁇼򺂿򮳖𒍲򼒔񂁔񎗯􌏏񱘟󊿑򂘊􇐯񞄯򽉀񮴬􎓚񍘆𜾑񬜧񦀀🛫𐀏󏫿󾷡򯼲􎿎󱋫󾽿𜳥𕽟񯓣𣅏󒧿󯻑󐐹𺺑񿃭𐫟򲊈𧘏𠈨󽾿🸁󼁰򿟶􆂛𭐗󷆃􅷨􃅳󑷯𪮣𲫵𚻥񠦾􍺰󿐌𧹥񱅌􅼠𑴆𤄁􍳴󀿡򟔠񝿁򏨍󢫏刘𔅿񰏳𝿂🄌󼌞𢇻𑁢󟵁𐹔󒣫𝺱񰜙𪂀􍜅󩔣󮐙񮺏񙎘􏴑󳨗𸠚󭒭𯋠𻳮񱼜􍻩񢴩񥈀񡑀񬋣򅅑𾋚𣉁𡄪𱴰𰃲􎀵񾫲𮃡񮠃󞶑󐴬𐨃񞜑𰄯󲜆󂼟򨟯􊁰񯘑𚋟񾾠񇭽󏋐𡻔𡣝󝷳򍈹󇠕񽙎񕼡𡐒򩰐񿇯􆂐򯿽𑷞񑠒𰃾񠁉𚀀");
static const Tensor<48,24> layer2(U"񀥞񻰗󿟣󤈖𽏬󁳀񌾃򀶾񼺇𣶪񠺫󯴌󧏙𲈇󎣻񢊾󛴴򫰔򜤋󟺁𞏡򙎣󍾈򿺽󈩳󛵄򖰣󅞡󃏎񉑲󍪦򅲽񹍁򳻯󈻳󧤂󈯎𿧜񍛭𙤺򰱣𓮖񷥓󎫈񪎾󥿙񋟜󧘻󚪸򣨞񕢳򸵵򨎬󚽎񋱹󊌻󪏛󓩬򺸳򳑳󐎸󋙊񋹲񙠻􋕜񓯏򨢳򾈀򳎼򩏉񊮖𹬻󕓭𣭠􃪳򳤂󹎬󍳣𘀾򶫦󤀾󼫡𢆏񎽍󹄠󀓍󿽂󀞯𗺨򣤖𴆰󰤞𑁂𿀓𶊀񡜾򑶞󞬌𘦲𲣏🵝񰻟𳽌򮧦􄽒񼢷󠉞񀸣񆶨񁠒󈵠󮨨𑒀󎛩􅯠󪄁𡆰󢚁󐘡񑖽𫄑򂷿񬹊󀟼򘅄񲤇􃀏񀝅񼇱򘳘𙺎򿬁󳻏󎻷󕋢󄿭򏞽򛢙򑼈񿻚𣟸𤌫𼫟􏣸񁄡񽇿𞾈򮄜𬄓󱫨􉄊񾿘􊼯󾃁򰀲򫞸򺦉񡗕􊕡񃃱񜕍𭑿𾿃󋐢􄆀󏭨𓖂򯎤𚇭򿰈򸈅񏏵󂍻󐏳􂺍󰾦󡱢񓜸􆄀𱚉𛆰󱘌𬉰򡀇𤆴𔰠𮾠񰸊􊅿򉈖𛸱񐌇򽵿𿣽󭞀𚗢􍎑𱳡𬊋󾌡􁃭򔞢򏃓񮘌󾙂𱬀𶚾􍓪󭼶򂸄𯾳􍿬𦿐򁯩򆪒򱵓􆼓񏠙𳄁𾇠𛆟󞰃󼻲򛌅򑊀󅔩󻼠󀔄􈺠󿠎󪖱򏃥𑊘󠝎󿇘𬀙𨃑򹄝󢹮􅃍񃸲󯽕񪰪󴼔􈩮񂺩񗶼񀯿󒶒򁨚􎨂󌢠󥘪􉏯򽭻񶪾󼲡󱄷񨼢󦨭󼆏󡱭񰌑񿛅񣀑𿳶𱿏􀓨񄆊򡾁񖅈𭺥򚺘𫿆󨃨𻣪󎵷􇾘𒰿𲈤􃽙󻄗󿇫𿓸🼡򪜌󡈞󲋒󁀀󏴆🐋󋬋𫶫򠬦𯿇񑖶𔇢񻎑󝀒򯠋򳜪򲿶𹉐􁘡􏏞򯰘𾢙񉧮򹈫󚵮𷈅򮢟򏎰򨍛󩿭󇰡󅵼󰓫􏽿𑄖񮅑󛬉𗿠񎲠𥲝󐌨𛍡󰣨󾼈򒑜􌀌𔴉󪾮򦰂󐿟򥥂񖒡􀆸𰕞󜹸󥂓񁾖𝁚򠰥􍄭򽀓􍉟󠀎񐰫񰌚򥏎򒼟􈿎򞛳􆌏򯘚󶽮񡆷󐙤􏀯󆏚񟨺񹽽򟿰񒺦𴋦𫼿󸸝󅮡񱀌󨃎򍧜𤠑򐪟𹯜񑴈𤅬򸧄􎆳񋄠󷃐򌧳𻂀񄴝𪵞򏨂𕨵𺬀𐈯򠄳􋻺𞝓󽀕񮰭񭸎񝈄򾉔󼔦𫼿񕼓𗭒񢸌􉢲񒇠𨂱񎭦񙶿󮪻񕀐񞔔󫻲񏣬񇍪󁬂󽾁񈸊񣺿򑸧􀀾򏙶󬒾􏠬󘴎򞄓𤻈񹹇󉅱񼯴𦻝򃐘𮓳񜗫󻆀򟤆𒈘𯜐󺉐񞜱𮀇􀹢󰾝򎸂􇽒𰐫󄋌流򞇐򎼬𨦱󏇷𓻋󂴨󅒝􋠑􆑫󮋝􂫦񊣘򞣃񦠸򠈅񐈓􁋀񤄜񅓟𵨎𳼤򟎎𯋪򌜊𼃃󯔋󬾌𮷄󼉂򮜁𳾰񛳾󜋂񉸘󭍐󰻮𼺺񋴧𤫽񠐣𣂝󰎅𦁐򈆢󦄎𑜻𮖋󂐄󕶯󝔘󽧌􄯦󫳫񹕌𨉿󑀽󭂍񑟳𲈟𲬕󙂻󰋽򭷭񎬇􅾑򹃭񾊠񻀎􏋰򐿆􃱑󾶁򶊉򼝿𩲶𥓸󘰜򟪁򏱙򈺁𻗵􄮰􀨟򾃶󋰕򠇵𬡠𱮫󙎔񼠪񍆭񺠀");
static const Tensor<24,4> layer3(U"򇴮񛴻􋑫󰐒𠏟󺢈񍫝򄄻󘫈𣬈󹣃󋚁󮎮󾌅򹾱𪿩󮯽򍍁𘻗􋀚򫻍񭧚󾐾񑹡􄵎򋣷𑅫𼳃🬊􌸒񻵟򯦾󹂮𱺃󯅮󅇄𚊺򻣉𢺻񳇻󟳢𕪿𘱱񜯇󹛷􃵿𦞇􂣆𹀀򂊹􂅩򀀀");
inline void infer(const float*x,float*y){
alignas(32) float q0[96];
layer0.run<false>(x,q0);
alignas(32) float q1[48];
layer1.run<true>(q0,q1);
alignas(32) float q2[24];
layer2.run<true>(q1,q2);
layer3.run<true>(q2,y);
}
}
namespace outplay {
static double weights[4]={0,0.23,0.0,1.0};
inline double blend(const Frame&s){
    double closest=1e5;
    for(int i=0;i<2;i++)for(int j=2;j<4;j++){
        V rel=s.p[i].p-s.p[j].p;
        closest=std::min({closest,norm(rel),norm(rel+(s.p[i].v-s.p[j].v)*1.9)});
    }
    return weights[0]+weights[1]*clip((1550.-closest)/870.,0.,1.);
}
inline double value(const float*y){
    float z[4];relief::infer(y,z);
    auto prob=[](float v){return 1./(1.+std::exp(-std::clamp(double(v),-24.,24.)));};
    return -160.*prob(z[0])-22.*prob(z[1])-5.2*prob(z[2])-40.*z[3];
}
}

namespace outletNet {
static const Tensor<192,80> layer0(U"򱡯󛬬󫳣󓌇𽏑򲐳񍇉񱮻󏜴򃵂񿅻󩋯򮏁􏑕񌾽􈐽򺭱𫰦򪂣󙣑򫏇󹁾񌇲𖘽𜲅𓷮򴬣󢊕􃎰󇴼񍏘򐖽𩙎񃵫򘠛󉔻񇏗𹜬񍒧􊚼񑴤򳵬󄬓󩶤򏏅󌱪󌷵􉤻򡓹󛰣󛇳󦎲򧏟󶨽񍸫񼚽󈼂􋴲򛘓󥽶󃯄󝋩񌒽񱞽񮵋򳷘𞡓󨋅򢯓𢔸󍺻򋐺򄤨󛣴񥒻󧥠򅏕򈩒񍛂𿜼񒉋񳵴𫑣󧉿𰏔󸯾񌯮𕰽𓪘򃷺𕨣󭗃񗏜𹔽񌦹򳪼򙹗񛶾𷭓󢏧󞯋􍢒񌗀򕾼𾈬񳷑󑤣󩘯򄏇󙄍񊴁񯾼򣵈𛳓𭭣󛢂􉏉𣅮󍺘𡆼򰿔򓶧𞵳󙼫򼏚򒌖񍼁򵰻􂐐𳮘񹠓󆘭򉎸󒄸񊖿󙈻􏀄񣬙𐪓󏧆󤎼󧀯񋥤􀈻򔨒򣬷𿌃򶉘𑎲􎸛񋗂񗜻𩆚񃮿𸈃󏥸𩎼񏸖񋴨󶈻𮯤󳬜𫡓󈋐򜎰󯘳񊂓񵰻󼓖񳬩󷆳󅜟񟎩򷫸񊯅򕐻𼆢򓬑𭄓󃻷𸎴򢠣񊙚𖌻񏟡󃮔𔪓󃘰򦎲󵱌񋁶􍰻񇌤󳬧򯋃󄊿񆎥􀩴񋥑󢜻𕨓򳬐򏊣򾟗򔎲򝺊񋶫𫼻󰴑񓭆򆊣󄛆񬎨񼗢񊆹𠨻񹙑򣭑򢂳󋃯𒎲򸯩񊍑񳔺󾅺𓬳񳎓󍄟𥎹򈐢񋰖󼰺􎄳򓮤񴎣󁦾𺎺𗢓񋴳򠸻𦿬񃯌򻔣󆃭񦎺򥲏񋂂󹬻󹆥󃭝񗔣󏨰𓎿􆨳񋫩򴰻񰁡󺳶𰀠𰈎􀱐񁴉𧸑񾌓󻁾񎬥󹸎󾬆𯲞󎓨𔀂𲷳𘹑􏴙􉈀򰫱󢷞񾈦􋒟򊲵􊹽򒻔󾂞󿄒𜈐󎸝񘉰󙜒􉽠󔔁󿿯􁃻𘨏򟈁𖿁򐳼􍀰򠯿𐾠󏐁𡿰񕘈𑂏򯤀𖂃􀈍𜶟񟸆𖿔󑈄󻃀𽸦􄼑𯛿𤆀􀄘􈃿򯏶􎾠𿸇𔊬񋪷񑵀񣬵񈨲񾻾􂽐򐸡𴁏񬴏𳇎𔗗󱂉𘛜𙀿􍓁󿁼􉨢򃻿򁼄􏹏񿸭𣄀🪮󎼲𼨥𚁡𐇩󼈱򗿫􅔼􂇕󸁐񳻺𥿟򠋰􋓠񐳼􏁯󰰉􃀏󤰇􈽤򐟺𤄀󮠅󭀠򿫼􊾖񟴕𒅀񰏸󷺌𲨡𤸡񑄑𑻾񿠮𫂐𠨔􊁯񠄂𞀯񯻱󦼴𐰦𑿐󟷟󸟐񟤵𚹢𭜇󶿲𑴋􋲕𮯿󫻲񵫤󥄰𓧩𒇵󢷥𕀞񯀒𝆗🠐󧻯󍐵𝵾𕄜𢳿􀏪𖴀𭀝􋿮􀯾􂀀𵸀􆿯򠌌𝷟򀜃𚃏󎰁󹾟􏀕𖁀񿸅𠻰𝼋𤿏󐔂􍿴򰐜􋆟񯛽𕽡𐼓􁄟🠳𐃏񯯣􁽰󰴖𓾿򟠁𖃟򑃶񒼞𯏄𼇰𿷾𤀱𢜐􏻞􏼮𑒿򏤋󽺺󠼛𴀿𥫘󹇡󁘁𻿪񟠋𜣠𰠈􇀲񀸎󳆝򭺑󵽏󃊺􎁠󏈔𜶟񏳣񋄁򿼤􏁰򀀂𣁀񡯞􎒿􁋰𕹮􏓻𡀏񫻱𚃞񎨁󸁐󸣻𔿯񠯸􎁩򀧻􉖯򐠁󶂰򑯺𓹰򍯆􈻀􏸇𑁑򯟧𝿏󑇻􂁂𐛲򶂁󌧚󫻎򐠫󾷎󿏾􊿓𠻗𚊣񙻨􎾑𠿪􌽳􏥈󫷟񐓻󼅍񮣇񒆠񿌲񂕿񃜀𵬀񄵁𹂂󮐯􍄒򱓶𜼟񮾞𦤟󯴋󵃄𭐙𔾠􀟞𖃀򮘴𠂏󯀋𒀱󂣺􋳌򑿺󶹂𚷡􄄿򔋲𘅼񒧡􍲞񞨑𙆥񐓞󸁭򰟃𡹝􄛙𖶟򑇡𖱞񎐜🀎򑋸𚀐񑿿􈿟󀼘𓺟𰠂𐿀𱈀𗿯򹰉􍿱󿰃𞼠򎘉􄿏񰘁􇀍󰌗􊑏󿗾􎻢񾤙􉿰񰿸􎽀􏴈󸼎򐫫􏾏򿬀􇃽󱀑񸼭򌇁𴅏򱨎𚵟󲄗𦷀𞰮𞗰񬐔󶽡񢀏𴇾󡇙􈆁񢗾𑻄񰠨𨁀񱄎􎻊󐐟𢇟򎓺󶳮򲷩𑊁񀃡𓱯󰧯񅁀🸊𐂀𰤆𞀯󟼙󿬁󱫱𓁾󎿸􂀿򰔈󽄬𞃷𔿿񓨀𠀀񀌄􈁮備􊎐󯼁𑁍􏤢𛻢񏁮𑁯񟫾􇼾󐸎𛀰󟸀𒿂򠓺򤀡񎧵󳽮󒔕􃨯󝿼𑀲񐷒𴇃󰜏𢄑򁤃𠼒򺩇󲶏򯟼󥁛򮋓񐯟򡄫񗏌򠣹􄥁𥃽𿆔򮉄􄄓񡈐𠼎񞒤𡤃񟘝󈀏񮼓󢂝򐔜󾰭𠧸🄾󟀞𬍱񻃺𲆍񐈩􅂟𩟴𔴠񍛭󶂄򐃙􌏏􁄒𦈂𞠎󱴽󑺆🿳􏋵󰻯򰈙𘁯򟛛􄲢򒔇𒿰򁿿􎁠𐼀𘔯󐰁􌽟򐀄􁂐𑛱􊽃󿄃𖀏󝷽󾁠󏤂𑾿򯴊𓵠󏬄𞄑󿻽󹺯񮷁􈃰󿬂𨽠򐣻􎀟󠈀𔽐􏋱𮂡񰨌𿽮󯳨𰻽򟏬𗮣򞧰𦃱򽬘􄶒򠟻󱴎𲢚𜍑𵳲𐧍󟤎󧯟򑧽󺱯񑌔󯼝񎷲􎷜򤇣󜅟󀴀𗸏𯷚񊸱򪰏𦾟𵘈􋁟󡜍𧏭󏐅􉿮𯿲𙿐󎐊𖀛󟻺𚀯󘰁􍂐𿜊𡁰񯄁𔺠󐄀􃿳򭜔􂁱򍱌𚁱𑇯𝽰𰧣􎿰񠈇􈾮􀨃󰼰𜫸𒁐𐋯󸅟򎴈􌆀񾴓𘼟󎌍𙁳򞷵􏻎򉏷𠿿񏓿󽂫򏰇🚏򿠀􄆅🠕􃈁󮗣􄁮񱯫𠀰񠓴􆄱𠠍𛾎򿫳󠁟񐴕󚁭򁗵􅊾񡧹𜂮󏜤𱋁󡔍𳂳򟜪􃄿񿧸󻴟򽛶󿂾򠟁􉊰񠴖𞊞򀀈󬼏󀂜𡄳𮰛󷹡󀄂𘁎􏟢􋱁򲜂􍀯󿌃𖁰𡸠􇱐񾼇􊁀񰟾􃾰𲨁􍄁񀀇􍄟򿯷􍁐🌂􊁻󟷵𡢐􀈇𚆏񟼅􆁱񟙔𔾯𐸡􁃠𰫷􎃠񿻼🼡񟨅𐃠󪠂񚻿񱇳𐇎񀗺𙮑𝳡􉿒񿸤􇼠򞻯򻱎򀮟𜏀򴟭􉣓𠫶󭂐񂋼󱸭󐇭󪆍񜜫𑳍􄃒􉅰😂𒼭󠗙𳻰𜌗𞀰𑰋󶂀񀯶􆆯𯟾􊇏񂋼􉀀󏠀􁅎𮋳𐿐󋀇􁁀񠏸􍀚󰏴𓜀򐰋𙂵񱠍􄀑󞜟𗄯󯤉𚂎򞼠𑀟񟰅𔀐򯏼􄃏𡇿󹃏񰋧𜰐񾏺𕀞񀳶􅾰𣻹𔼟󐔅𒇯񩐈𡿐񠰈􃻐񯨍􅬯􏧶􇺟󱈔􃸏𞃀􎁏𐘉𧺎򟛼􍂑𐰅𥾯񀸕𔃄󂠓𔯟󡯬𯂀𢣀󷷲񡫨𓶁񃰩𨁭免򮶽𚳋𙀁򁋉𜅚󏣺񀔏񯼈􍬿񝬡𖅏񎒸𠺯򯯋􃄒񱻝𓏾񓋑𬪁󌗪󾁯󭜂􎿠񑏝􀄀𡤄𔆮󯰆𑀿󌬁􂃂񐀂𕿠𓄁󽾏񰠁𓁜񀯬𖇠򟤂𬼐񜈚󻅀򝘔𓀰򯼜􃼰󏣭𕾟󰗻𜿏򐄀𳄃򬌺񼂿󀯸󿁡𮥿􏵲𝜻󤂯򳯳󞽬񀋐񁁬򯍒󤂲𗌥𵾀񯛭򬊍񐐘𕸭𡏘󩁺􎪪􍸎󢃡􌾯󯴂𧻭󲁘񏴐󝸦񌊅𠘞󿯿󃏭񁽡􂒶󷻠󰗪􍷀򲼟𨂜󐈌󉹍񫓉𯽠򒃓𑉻󟯰𼾠𰀌𑫉𯬨𤆯🎱𪴯򿻧󥃓󑈍𕋿򓗔𿦃𫧹𯃏󭃼𔿐🏠𘆠𠴂𖁟𞐆􏀿󠗺􏿮񰰈𝁀𝴀󻿏򠌇𚀮񯸆𗬐񯣾􋃀񝣿󴻏򭜛𒂰𐇴􈻁󰓡𖾐񰇾𐾁󠣯􋅳򫠽񷂿󐯞󴌑🱿􈲿񠕁􉂯򍈏󑹝󏿚񊅬򮽕󱃠􇐨𱾲󯜐򯈝񯴛􅽲񮯖󠁌𽧭􊺀𱜊󼿀򀷑𢺾𒁞񒳎􎌪𞻰󯔗󴈮􏨞𒇏󲜢𞹓🔆􉱠󣬞󟰟񽣑󸽁򉓻􌴠􎏻𒄒򣄔𞣏񰈉󺴯𠛽󿈟󎟲𪺯񯃊􉼯򰳣𪺾񿀔񛹰񮠘󶌑򾨔𒃠񿤡񃢢𯝵𩺏􍰢𪳓󩔩𠬏𣮤񳮿򐬶󺉐󵳺𙺜󠧗𑑱󃘔𧑀󱨅𒀟𳔰𘼏񐏳𠁑𰓩𢶡󊼔𗲃󹤍𢺯𓓹𓄀񏔪􁢲򠬆􇾐򀘎𘿿񸘄𩂠񟈐𝇟񵋮􈿀󐘊𦈱󰈀􌧀񱋺􎽛􁘃􇍒򒋙𑄠𱘵𡁠󐗲𐿠󏐑𘂞󿰏򻻂󍔃󦹤􃸙񃧳񲼋򊔒򓜚􋒣𭯈򏄽񁤥󭆎󯣷􇇱􀘜𹼩󁌿􍒂񭰇𼝒񳐶񄄓񢈛𮁥򁑜񍌇􁸑񨽵🹇𞘂񏐘󋍰󰜾򏃲򓌓񇐡󎟕𢂺򁝚􂏰󑼣𑇫򲪤򍃡񯋤󝾁𾳢𜠟𔴸򂵿񝼥𣍞񎬑𛈰󮐆􉃽󡐍𫀿򱷣𤚂𺮧𽦯󌈗𑽰򒋵𡁀𐏩𦴠𠬉􂂐򁬂𤁏󊠐𓃄󽬑󿸰󑃻󴂟򏴆𞻽􀃨𥵰𰈇𫀫񢔃𩹯󯄿􆺁󟷦􎄰󟟱𚁾󐄃𛿠񟨅𲀏񻰅𑿐򡠔𯔏󯬊𛃱򏼗􍂯򋐄𠃐򡐉𙅀򡇾𰿏򑌇􋄄񿴂􅵁񐸎𘀡񒇻𦿀󲨯𖀰񐨆􎆰񰤍𘅀𯰂􈂯󟠔𞽯񠤋􏿰󏐡𫫱󐰋𛁮󡜒𩁯򸠔𞅪🸈𚄀򐓾𐿐𱈅🅢񟼄􉡑𠼍􌿺򾿷􃼯󟿽𛃰񡄺􍃿񱀇􍆀󿠄􊂰򯔉𠿰𻈑𚀐򐔈𱮂򂤃𙾰񰔉𮿰򫘝􉇻񒌋𐼰󈣨𸁟󑜅𞁩񯫺𝤐򏨉𧂛򾜓𧀠򟋏􊉱󟳵􏿏󟜦𚄱򿨏𧇏򀄕𓁐𝔒𜀀򀋹􉼏񱨂􍇿􏄆𕀀񙤝􋃐񁠍𒿐󫏪𥁠񡔅􎂐񏴗𝵠󯬍𖂀🬭𵈿𞶕􍇢򿿨𰅐񯫹𜄱򟜍𒆂򐄎񔽀󊫰🼑񯸽󥁁𳷸􉆀󢨁𻶲𯜉󰂥𴳡􅎵󇋖񂁡􀼭󯊞󍌢𦹐񟋭𠁩򞈛󻏂𿣟𘋲񡸑󻇟󿭅𘼁򀋧𔍿񏻳󹁟󙤀𓿠𰫿􄭽󾤌􏼯򱌇𕿰𞀀𦽫󱀊𖄰򡷼𗾿􀏿󺽭🠍𜆀񿣿􋁠𝨕󼾏񀈆𝻐𿯪𝽟󎬠𚁐򯿱􏁁񎸋𠋑򍃟􈽏𰋶􀫏񯋳󲵟򰏀􃆰򢀜󶇎񄸪򳄳󓯯𽽀󳔣􏈢󎯥􏯛񐐉󨠼𡯟󫯊򲇗🂑𣻰𥺒𠗳􊺯򔯮𓰎𐬓𨻰𲰁𡁏󱄉𓉠𯀃􄻾񠬀𡿐񭸆𙹿󰌀􇻞󙼂􈿯񟬅𝁱󐔆􀗯񿇹𨾿󿷗𙼐񂨋𓺟񐗯􈺮񯿖𙁿񰛿𕁡𰇷󐶡񃈗󱂭񰨌􏻞򱐷𝶐񐆷𭼑񱄛𡼜񾴚𦿼򱃡𒽿󎌚𛅐򋃐󥥐󡘗𶺏񟇵󩁐󤒐𱅂򰨢𛾂󐔏􉂠򟈌󼲰󐰆􍺟񁷳򭁮񑯵𨅟𡆬𔼿𮣸𙀮񸼭𣃰񽼘𤄾򔌈𘷰🀌𕾒󿄡𐫿򀻼󣵬𱰠𖂐񞆽󷂠󝐀􍂐󐋢𘃯󠻦𒁢񰨙󾹭󢧖𗊰𯓇󟪿򢌸𨷐󬏵􊈡򼿵󴾌󲗫􋸇􀊽󺃐󮧽󾾭񯳒𩯟򾷽󯯮񪳰􄉽󫫏𡽰𱊵󩸬񟳫𖰬󁓣𿀝󞠞􌾠򽿾𓾐񐣟􍚮󐇸𔃎򁛸􇀐𡄄􁼫򟏳𖽰񢠇𠁯򠃿𒂬𿰒𙆟􀜅𒀙󐻞􇁾󀠑􋾡񿈕𣄟󐇶􋀯󠓹𘽁𰬈𛽟񾴄􍆡񀸠𝨾񟠈𘄟𒏲𲹠󡣽𑆰򿨏𓄯𞷨🃿񰳹𖿸򍃲񙆰򡃺󴁮😕􈹡򃞚𒃞􏤲𑃯󯤪􌺀򟛹󾁟𿛳󻀎񼬌􊀿󠄏𖋯󀄃𔾏𰓷𔹀񎈁𨂋󱠍𗅐𔈇𥿰󰤁𠀲򾟲𴨏򡄀𥷿񡜪𩁐𡐸𝁯𯐬󿆑󰸕𗀏󟬈󾀒򏗯𕺰򄠒𢂀񟴃􉹀𿤅𗁞򰃺􇼰򤫤􌉭󿐀𾆍񽼤􉺐򰸄𤀮򊬏𕢾󒤔𨾎񲗢󨿞󟏩𘆀񮴠􃶱𡄋𞁏񰌍󳿝󐗿𜿒𳟣𝺿󡳷𩑑󯼍􍈿򲋩𚁐󘐇𣀿򁇪񐇾񘣰𤹎󲳭􋆪򿷰񇁐𡼌𡀊񠘆𝁱򿒷𜼠񀔋𝅐򟷴𗈰􏣛𜻐򿜗􄺀􎰂𞂰􍰌󒁯򐿱𛿁􂏾𯅡󑸃𔂱񅫥𕊴𴛜􎺯􀄪󾉒𞄎񐪯򾋗󹂼򽏼􏒲񞨮􂌞񁳃􋿯𯗻􈾁󰃨𩁿򎧢𪽰񣰉󽿯󀳴𣼐򠔄􏾮󱟵􎄏򁄗􅄐🇱𔁎򯰂𗀟򏟿𓄒򏼑󽲾􀴉𪽤񍏻𦻀񠃿􈄏򁃳􉿱򟋹􍂠󀀆􉼠򯠂𚰱򀯷𧿰򍨵􂻠񐣜🈢񯛴𫏡򚠎􅄻󄐴󦇶򬿛𥹰󠴞󼂺񏼗𐏁򭯢󨿣񝘢󿒡󿯅􂊰󰧘󪁮򎤀􆁰𡓨𞁮򎿨󷀏񀄅􏂐񰐥𖳮񞿮𑾐񡌂𕾰𐬍𑀠񏐄􍸰򷀄𯀀󐠅󹾮󠬒𓺀񏧺􆀞𑧾𴾀򎴨􆿯󯯻􃁑󏄎􋻯𯸈𖃾󡀓񛇜񫯅𽧎𧄌򌳅󑃫󩄡󃸒𒈲󿄡󾶒񰘅򛁰򛬹󼽂􂴋򏧢󞀶󷒀𯅛󫂪򕌾󳟰󯷪𒲰񑴾񮌁񢐘񚅏𽻛򏈡򝵺񲃢𑳃𱃿󾗹󹸃򔼤􂺰񏜉𦁰񚘭󷊍򷆾𘍉𝌊𒾑󍄾𤺩󞠛񀆍󿗱𥉝򥔒􈗲𡗁􂋟򶙁𓽡󀜴􈀰󡤒𩾤񹐢󴿟񐀍􍅰􀓧􀵀򟿅𘽞򢔄𔺾𙫿󷽻󝇥񁿍󡓿𦆞󭻺𕱊򯨇𓐟򐯺𥳰񾔨􆻰񾖁𖺰󎗼𜵮񠐢􅂡𱤊󪹌򣻍󨿟󳓿𨃰򿤛􊩰򏪽􌺞񱌙􈷞񎀄󽾿𭳩𰁾𴔀󮇿񭣸𔰄🜠𛐿񰟹𛱸𣇲𑽟󎷍􋁞񍷮𕸾򿀉𓄰񁈊󯼾𴣜􎽷򣓩𳵐򑄐񟽾򰯻􏋅𠃈򏻝񺝮𽏞𙝲򡾮󕻂񬁰󣻻󱈯񝗿􊧻󏏼􉵎򗽞󶈰󆼟񎊓񳈜𭁿􎬊󸌑󎰶󊰟񧗓񁲴󐃚󷼏񠴈𛁱򰀔𳼰𐓼𗾱򨿨𖆮􏣫󧸀򭔌􏵠󰯿𧍢򡜑󠓱񝔅𠤼󮛭񒍤񽞒󽃏𒧽𦊾򏰊𔟰񏛝񅿡𯔢𡺖󼤁𴵡񮤲񺆁𡌐𞐴󠣚񲿬󏹌񑌞𛽷󉂯󗋔򏁏󴟾􇄻􍐊󴈛񏋻򼁣򴱚󵹟񄼝񛈢𔇌𚼂𞤤􃐑񰝎󛶐򶇫񐹔󐓝𑻮󱏶𜃀𰬝𯆀񐣪󸾡񄃜𥅯񟛤󬺰񕸟􈴑󰈄񇍺𑻻󎻿􍿾𢥱𐋲񀌥𯝍􈾿𠭏𲌟󐀐􍞏񿇜𰁐󰄘􋂠𒋷􍿐񏛑􋼟򱷝𞷍𿼋𑽞󭷟󰾮񿒿𠿉򽜓𘿀񌔕𹱔𠣿􉼮𯄀􉫞󲓪􁂰𮷷􇀾󠸙􂿯󠋼𚇡𿫳􍼯𣠙񇇐񛳩󯯲򢬒𤳱򢛓𪅰񱘄􇉂𨓤𜼐𾠙󡌠󮠜􋀒𑄏񇋿􄬖󺲠񙼫񃶳𰈶𷇁񠞻𧄟󏌲𦎲󁄩𮈢󮴔񊅒򂌛𖀠񒛻𹷢鱀🾏𝴲􈈿🧬𔀑򦧋𗀬򰫲󕀿󥸉󴀿󒀈𞑀𞗼𕼮򮔍𜂄򾟳􌾰􎭿𝾰򐀛􌽑񁋤􉄀򿴘􇇿󏀇𰾏𒸄􏂟񐌎𝈱󂻳􊃰󐬍𢀯򜘏𨽋򿤟󦀝󁓹𚂀𭤄𦅉𿬔󶴡񁜌􉾙򠸢𬂞󿶻􍾿򭸶𭃯򯳺𘄰󠛫𣷠򁇯𷺰󝯧񇇐򍫰􆣞󒀓𜴡𯛯𝁏󁄪󪴣񭏲􎻒󓊱𛿒𴠊𢷿󠴀𙫯􀃪󱸱󏠌􀉰񎦳􇽼𰏢󻂾򠏧𓄀鵧񚋓𘰢𢄟􏣿􏁿󀌌𙑟񿄆􆼯񡄉𘿟󉿮􋾿􀨌􍾯󬟼󹿟󠔁󿾍󠃾􋹑񏏹𞁽񡗭𠾏񑋟𗂯𠓶𣾎󰈓􉽟􀘉𜀡列􌿾󟻲𖷱򀘑􉢢󿿠􃼂񿜏𫼏񜐁􆿙򟠩󥃱񣇭𓽡𿘊𓄏􍠵󿠐𞘈𣻐󠜙𹌯񑰱𢅞􏷠𸿱𰬷𑅑󠴖𖂀󍰆􂽯􈤏􌽡򁌲𗹰򀈁𕄰𐳴𧁰򉗖𧈢􀏞𙂑򭛻𭾯󢏫􉹟歔𽯯󯰋𱄌򒗩𘴣𒌈􎆰𮠍󾽑򟜌􏳰񼯠󹻏񫐆􃿰󟔉𙄯񀬉𩄢🿤􋃀󢄐𔁐򓀉𙂰󞨄񈊭򤿺𣿰𱧕􎁒򊄃𺠿󡗲𕺽񰌭𖻣򰊬􀉿񐜲􂀡𐣲􏁮񾇢􉾟𐟯󺿁򒘏𠿁򏴋􄀿󾤲􋾼󮻹􋃑򌧣󼆂󸬤𓉤񜈎𢀀񞤈􇹲󀏫𣽂񁃺􌃮񎳵󿀞򽼜𣳎𞴆󷆠񰫿􎬱𯐟𗻞󮗽󃺱󾴦𦉍󬻳􌺛󿀘𑻠󏫽􆽿𔌎􇅔񟈝􎃰򠏜𙃍𐄖󝮒򝯢𒉡򳟍󹐀󁇬🃟􀛙󻼰򑜂􈼯𽷮󾽯􂓶󘹯򮣋𫿐񄏷򩃾񁛳𨇮𲦣𑽮񾏴𷼾𰜳𓆉񾼫𘁾򊏾􎵞򎸈􍳻񞛹󰰀򂿫􋵏񟣹𒊯󏋤󲅎󞇎𚃞󟫯􄃟🛏𖁮񱏵𞀱񼻼􎽏􁛷𥂎􀣱𖀏𡓫𤷠򀃹􋹓𝯦𘾝􈨆󹼠󐃬􌷭𐀊𮤿􁼃􇺞𡔭𛄎󯌬􅼑򮐰𦂀󰳾𝆏򡳸𑵀𿠋🀏򒃾􄁟󁼟􇄮􁯝𒂿򿘂􁆀󻐉􍼃򾄚󩈐񻬈𤷯󭏷𹈯󰟵𕇯𐌉󯾬󲄁󼿀𢐿𜽰񯇳𦃓񑄥𚺏󑇿𤀐𾈄𓋒󌬘󗼞􁳶𡸽󻻒􃂱🄞𐂐񐈛𼻔򞤮𙀰󓃢𠃯񣷲𓽵𒤠󥳏񿐋񁾞򣟾󪁑􁀻󶾐𳳩􇲭񟴈􍇐񿘏𘽏򢋠󺀰򸿽𠁍󿠁󾫰󲳷􃂏刘􉄯񁃿󾆀𾐞𙽎󙻃𖁐񻋹􋒑񏰤󵺮򮼊𥳢𭛱􎅱񱷘𤺂񾠃􂊐񟤂𡹯󠤉𠄑񑸕󺃲󎗳𹋬􍸞󰢎󀩁􍷠󱔨􄌏󄏴󨰏򭻲񊬾򫒫𚊀򁠆𞈍𳌍󃔭󍿧􏾛񐏼􋃌񜶼􏯏򾷣󔁠񏌁𛀬򿻻𞿃򬘅񁺮󼠃𻁐񞫾𥁿𮑏𕆐򁋺𝀟󫔏󽎪񏼗𨈠󴡑𐇠󂫻􈴀򿄊󆺠󱯺𕪿򟌝𔄀󂗮󼃮񂴀􂷍񏌇􄷮𮰂𣂲󰯴񃹱󱷹𔽱󽷻𑉁򯧳􄇻󒓶𣺽󋌧𤶊󭴪񡇰򿼑𫈏򲘏𙹪󲌟񉧲񴗲󹃿𒤪󷍢򐚢󜾞򒐪𨿼󾛗􈂡񋗝𞃬񯧸󥅮񌸟󏆯񞃻󱻰󁃶󿊯󿍐􁹎󊫤𣂒򱲲񠿕𛄀𑊍𫿍󶿅򍷪􀐠򡋦𵮭𿧪𳈣𱌀󾌿􉔛𡼎󏷰􂴟󱋯󒃝󚫿񩾒񩇐󖽒󟔜𙼐򲬯𨾞񱃪𐗯􌗿𜍊򁀶􊖕񌺟𜳑󒓺𩖽􀼭񛦱񟰒󷂢򏸦𕇒򞣲󥉾򓸶􁇮󎰉𥁝󯷨𺆐񾘚􇾝󌻕𱂐𿴐𚵠󑱌󾿯𯿪𬏞򜵎󺁪񗢕󮷥󤃔􋈱񝸅𑅝񋷮򿨑򏀂󮹋񾇬𔓟񮱂󼵱򛇎󸽱󰀅󸠐𞤊𗻠򂜝󣹭򕣪󮻰񡐂󯻰𐲓󾊜󯨱𺸂󢈶𺋎𷐝𔂃􎳮𚴏񎠀󕾽򾏢񸊟򀿯􁒄񂃣󯃣񕤀󺋁񌸸𾽠񿴍󹳠𽺮𝀁󑗬𿾃񩜜񥀲󠰗󲅿􁵵🌲𐔱󻈐򊗇􏉓񱻓񢍚𾔻󮋰򃘇𓅓󏘦𲭟𿴓񋆛𱳤𘄯𾆠􄏡񂌤𞄎􏜧𞀰󏕆𗙡򱛻𓃠󪧬􁿏󡈏􉣀󿬉𥇯򯓴𒁿񹼚🃀󿯫􀌑𣑅𲅰񓔀𧁯𮋵󵶏񡄅𐳬󢃯𘌑󰈪󷄀󏄱􎾁򠈡𚂟񠗻𦅾򠸈󰀏󻸟𖊁󰫵󴼱򐯋𬖞𑬩􇶯􎣏𴎣񇪴񌆲򶈉󴁿򯛠󌺾🠜񆡢󠧧𳬋򏧨𭈂򿪠􂈿򋬼𣱻󏐥𙾡󏫛󏷨󹛝󛸾𲜭󶂀𰌟󪛡󐸎𠇑󐰇􊀏󎪵􃕬򢋠𹐡󛄵𛹎𝃶􏊮𭠟񖓑򀠃𶱎󂯩񊱳󲔞𲍕񔍋􉌃򀐳􌹡󿄒󱏭򢰆􌅰󎴑𒻂򰰉🺱󠨜𚅮󑘪𝀠򀯾🿱򏠀񄉠񌴨􆿱𳟮𔽪񟴩𶸏񣜇𓃙𡋰𖄾󁠨𐊞񐐵𛀯񀰤𖺱򾘖𲷀𠐞𮂭𳴑𷾒򀐁𪪣񢜉𗄞񐨨𠀀򬐓𰽠񰫸𴊀󞄁𕄁񁼒􎷭􀔌􏍱񿘅𡅭񂔽𝿣򤄧􋉁񛐠􍀯򰼩􊺑󎻻􆃯񿨓𒁍𸴇󙻰𾫮𐮢򒇯󼾡󠨨􃱏󯿹𒃊󒫱􈺟񨸉􀀏󯐊𩵭󂀍􀅏𑻵􊰼󐤤𔂐򞤪𝁠󝛠𜈁󿘢𚁡򀸌𕶲񣈋󬀟󐠎𥇐򞴮𑨮􀿷𜁠󯰅𯻰񳬇𮿁󒬀󶼿􎷽𓿐𰣸𑾩񬠕񏔡刁􃴌󟤰𦅏򃐲𘃡󯜦󼾏𰗻𙾾􍻲􅾠򾄙􁽏󈣸𒂰򁤂𝄀򯳧􅀁𑤈𮶿򙘃𔁞򐼈󱼏󺌐󿃰󲟺𑾭񟄕𰺑𰧻􎿀􀏳􁆰򿹊𗾢𐋺𠄡洖𑾏񎤋𘿲񾛰󦅗􁜩􉭶񂰬𸃱󥸮򆒗􅌁󾲁󻾁􌋌򲏾󊒾񄃺󣍰򒵄𰈱񽸢𙖿󼃽񕹒򤜩񑄿򲏮𧈅󢨫񓖕𱕵򊄗􀹇􌆄򐜵􀾟󏄏󼃡𡔠􄶰򱳰𠽡򁀆𑿾󿼛􍈊􏜴𓀡𞇴󺿰𰣽𒽬󒘄𜐏󿈋󿆰󟧵􏀠򯃨󻇿􂫴𓃿󯳹􎻀򎸀𲇒񱄟󧎾򫬚󥋮𹿠􏑫񪰎󏼯􍐐𛬛󕈎􆽫􌇱𞷢𐖱󼟼𐌰򷄞򱾰𰃰󑎺󙠟𮫯󞺮𛓻󕼼񆓒󰬹󼎼󮯐󍀛򾾪𷾵𗿮󪋁󸿢𠄦򳿐󞃦𒀱񓬮𑐀󽿭𑷠򅋎𾁿񴋯𖻽񮏽󾭜񡘁󖺟󀿵󒐤􎠅𐵠񿳤􁃍󈇍𑹟򏫙󴎒󎿡􄠛𞰈􋃞󏚜󷀞󼣦󀼠􏯆󸊓񎻕􀳾𒳖𬻞󫴧􍿬򟣣􊮏􏤲󠈭󎋯􈷔󁓨󲄰򼄃𯁌󽎴􈅀𯃺󟌞𭰃󽺒𞨓󽵎􃂧󫼞󃤏𑅏򱳻🹎󰐇𓇑򓃩𝹠򮗳𝆱򠏽󓌑𐗮𖾾􍠈􄄮򀫾𧼠񐫴񊻫𱇿𓂱𑠞🅂󎱇𧀢񐰗𚽀򰧿󰇂𮧟󱺰󡿴𑁐򑀧𦪡񐛹𑊯󐤍􄁟󰔇􋆼񑧥𙂐񯏱𔂯􏻼𐇡򟧱𪐱򑀊𥾣񓌮𲈣񰗾𚉑򭰋𚂑񠀣𒃑𠈃􉅎􀛸𥶿򿳻󍼑񡐏𑻾󐃽􋂱񱬞𑶱򂐇󸾓򑤄🆰𵂵􏺰񑻱𫽚򍰌𒦿􏨋󛰪󌼝𖴾󐒕𢇑𽫉𩄐𑛳𩄰󿗻󢄢񝰊󤽞򀲚񘊻󯫱󩸺󌗹󜺡󾼙􅻍󃼁􄇤𝷯񀻢󫮸𓵙󾇥󰺻󏗦񐌿󂿝󦃢󁧜󾺞򀷬󛃿􎔌󲷼𝠇𙼭򿻮󈁻󽛉𰀯𪤈󼽟񟠪𙊑򁏰􈁱񐌔𨼐񂰑𥻒󠌱󑃱񋈘𓿰񾳶𝆋􀓽󦡡򰐋𖆏􁻻𛿏𣪓𤆀򟸻🆡񱐎𔾏򾟯􋀑𱼋󾃞􂨁󤀟󿸀𔱀𿃷􅈍񡻎􍶀򙴒𙄙򫼞󰈑񂠁􍀿򝬉􍶳񼌉𣶐𡨎𓿮򁀕􉽐򐒫𑅱󽏱𲽀򏼀􍹱򱃲󻸱􀌓􀀏􍗶􏾯񑼃𱺱򞟮􆆐򀼉􍱯𤤊𛅿󾈑󗇎򳻯𬼰񡬀𘿊򬈛󖃐󠠈􎶬󠨜􁼒𢟈𕽐𿀂􇀡񟏧𛃐񐫬𪄡񮄃񞁒򊅅🇁򒼫𨁔񢘧𚯐􀨴𑂑򤘚󘲊󎃪𮺍񝴦𧈂󑔇𻶟񱸓󸲎񱌆󄻪񯴠󹏜򋡄𙅯򔫶􅅯󏬌𷮯󏠞񟄁𜈭𤀟󾔏󦈭􏣺􆋐󀜘􆽏򡀳𔃠𴯭󴻒󿴔𫾭񼄈󽃀񰌃󾋃󀟴􊃀󁔊𒾀󯧶𩼀󁗂􅻢𳬫􅈁𰌖𜶠󮗦𨀑𐰑𞂾򻬉􌂏󯜆󵔠񀜰􇺑񿠇􇸠󤓩󻺒򁼁􅅝󳰷𓏰񰸒󼉕𯋲𜳐򏓻𵾀񲿵𢃱𒣑􂁟󔘩󸼿󏜗𖸀🜤𙎯񠃲󝈾񏋾􇽟񠷲󵱯񡘚􉁁𒋚𘽿󎳜󸼴񿿼𜻏󗌤󶉟􏄓􏄾󿬊􅄿򏜃􉸂􁔓𱵠񯅒􎸳𓄙󽻂򠜕􋵯󏔇􃾞򰏿𥒴񼁗􉵗􄈱𰶇􅸎򏛃򕘊󷎑󻶧𾺨𣱄󬑽󠌕󾏑񰭨𙼹򯥐􀎐򬀈񺝌򴰯򈉡񁿁𱋧򤕁񒝦񲉿񾈖𿽿𚄵򾴗𶀀񁔇𘂰񲈩𓷒􀻫􍹿񟴌􈂟󊈖𕅀񯴮􏅁𺌗􃽠򱳿𡀑𑿮𱣠𐃺𪹢򐀚𕅿򮛁𒆐𑜌𐼏񀃹𝀏񟜀𣄎򀐥󄇢򤃵􆇮򛧷𚯊񨅗󀾾򿛹􉀺􃴽𡾍񛷭𦅐򔮮󸜽򂸙򿸀񤏘񀵢򑆽󆇓񝟨󨾡󼾯󎻾󡃋󩠜򋧉󦳀򏐛򼳩𢾘񀀺񚒘󛃱򭈃򑑰󿼗󺄐򒀉􎼁𫜐􈹩򲋳𳼟򽐦􀋟񬛲󵵬񡘚󿊑񣃻󠐎񞌙𜃎󰒇􇃯𘟝󺲎󮇤󺃳󀳱󜩭򏗔𨀠󌲰󌁾򮣜󈌾򿟖󋷁󮷵󾹾𞓎􄀎󭠢𒶃󡣍𡵽򑤷󆿍򭫩𴆕񣷲􇹞񍗒􌻼𝰜𠆀󽃋󣇽󬸥󲻔𾠿󚽍󢒧𢀏󫐋𥀠񟰆𔱏񀜏𝄰𡰙􁳰󁷵𜂼󞫄󩾁򚻚􁺯󽛹𞼬񰫪񂼟󠟹􈺏򠧭𧄲󲒏𐇀𲓨􌀢𰜭𝀏񑴅􄻿򐔄󷄀񩳫􍀰𮴃􊔾󠀇𣆰󢛱􃻟򋿮󾾛򒗕𙺝񣿶𘀮󠃶􅹘󠜔𞷟񱤑𬃪󞫮𡆟𮗹𕾿񟔔󿂿𡇴􈽟򑠊𒁁𠼀𘃏񣫪󒁐󑈬󜠑𭏯󹁠񱴻􄺂򨇂𕺑񮳠𠾼󭨋􈃎򞳶􁄉򠨤𑓮񐠨󽿁𭓞𥶯򱐶𭆐𫻬􎀀񱨄𭹑񯻲󸉟򞛻󠃠𭞟𣈌󑃯󲻞󮏄󆓁񿠐𤿏񁫫񂇫𡃸𧿠񍫬𱳻򠓡󡐡󰃾𭸠򯟟𝂫񯨇􄷱񏿂󬏑񍴘󧶎񬯷􊆍󀷭󒄉񮞭󼀿󚇸􇁯򯸞𱥟𱿸􏀟𯬈𨻀񝼛𧁠󟄲󘽿𣠌􅿏󯣸􅼻󐣷󡳡񑀊𬀛򀜦𠻱񒻘𗃂󞨆🇲񏴛􍽿󎛾􎼯򑃿𫽯񿐍򾃿񠃨🆐򎿮𔾠򱏟𪼐󁌠𜆌򎠒𝼯𹠀𬿿𭋸𛶲𝿸𺈱񑘀𭹁񿄉𦊲򎹌􋀰񞻶𨽑򏳨􏸐򠏴𕿏񟼖𨽰𞗱􆹮𡤝􋄭󰴝🽾򰜌􏻠𑐑􃆼񐈟󥽯󻗥𑂐𿬏𲃊𬼛󝏠񱨎𒱡󀠟𙉱󡥂􂄯񰐠􆂯򐨋􇼐򟓺𮀰􀈣򏲃􍦽񝊣񡐢𕿓򃥃𨈂򃴔𚁱񚴅􂍋򇊩񄏼󼄪𮎠􇿭𳂿󳔳󳋐􏨑𲳲򞘣􎌓𜾲𘍂𡨁𪉑򿬐𰂀񜴚𨔠򁠦󰵽򢳀𕎰󡼔󭇰򂴑𯺠󿈛𛽀􉼙𗀲񑇎񃀮񤨝𞅑󕋰𓸜򠌄󾤀󁀌𯹰󁤌􊺲𥀓𫉤𞅃𚊠򐄣𑯡𭋽𖈃󓔔󣽁򗼫񶃀񀯚𘄿򰀆𕹰򠴐󻁞򛫯𜿓󑛵𨃭񱬼􆇟򱻷𦈾󟫦𫽐𠋶󰶐񮃿𩹮󁜕󼶐𯻷𖾰𿫿􍾁񏣥󵋍򯄢󡻁𢐧𲂟𱓦𰽠񟬅𥷞򯫸𞿾󦟶􏊜򎻸𚇍󞘍󼽿𿓹𥃢񿫻󤛞񿿶𤷣򯀙󻼱񰩥𖾡򿯴􍸿󑇱𑺟𿋞𝽐󢸠􅃇𤤸􅱆􃤩𥈕𣌞񾎥􆫲󡱃򏦗𢏌󱘚󧓿󌧿󳋑񲬽𤉣𝰽􂉿񋜁񓷬󆔥񪇟򂼲𠅷􃑌񉏶󡝙򏄧󰑖𘊓󯼶𯺰󞰇🾁𞿴𔑑􀓨􎊏򑣵𴂏򼐌𩂮󲗫󻽌񎼍𵾀􀷷𪼤𐌂󠄱𯰁􈌜򐤠𰃐򿎠􆆱󱼲􌽯𠇻𖅠󭀁𚀳񏘎􏽐򿘝𓀠򱰝𺯳𑗧􊽰񀌋🁀𜔣𘹯򀌁󴽎󘔓􏼀򳜇􎿨򯨓󽽰񯇿𖃼󁫶𚍱𰋞𤊀񱠠􇄏𿤔𓃿𿄀𣅃򏈢򶿻򖮶󲿰򞿂򪬱󻋝􅰏􏸑󶏯񢺬󦀓󭗺񊆣򠷪󻺛󻰉󐠤󂻱𠷟󢓨󊉽󌇝𝷫󛶪󑺰𘜘󛬻񽏾󲹐򠏽𚩘𪛠𚂏񛀏􅺡𑰨󶿑🯽􉃰񱎧𣸠󁜇𫉍򠌖򕀰𮼌𸂏󒀅𛆎񐿹󲮁񞛿𦲑򓈤𘹀󤇩𠊿󞸻𛀐󿜋𑄱󁐁󿀂󞘃󱄮󭯵󏁟򑋗󙌍󂠰􈻢񽘧𐿰𵸓󨹞􀻝𸾂󲏠󟂬󯫵󛬤򡘆𝼼󁃠􄿒򒃫󓇾𮜆􈄀󩜁𙿱򝛴𩳯𠧽𓺏𝿊󨄟񭸁𚾠򿠓𝍏򀰇𝉐󁇲􆀐𮟩𭅪𮤗𐉡򈄞𤿟򮟩𚀟񑟭𡨟󱴐𪀎𡯷𑃢񟜊𐀀򎀾􁻰󏠑𞁐𿼃𜵲󑨊򜪏𲋝񞇯򚏚򻆌𜄕󽿟􏬒󴵍񡣘󸽾󺼋񟻴𫣊𒄜󿨢󘫲󁋈񂈀򢳛򧇏𼷬󫲬󟘯󱻞򾛐󂻊򽻅􃱼𯔓󩫬򼿠󂇮𱺥󭉉񈆢󫐘󾜉󐿯󻇯𩴨𦭖􍿰򼅿𑱀񦿎𰸈𠀖򪇞񝆁󫀇𴮁򸸽󝃜򿚮󽖡򑃬󾺩򑧹󨇉󍄊񍸚󖂪񱾁񋠐𜣾𩆰󟟥𼋏񑿵􀶰񎸊񇻾򣽨𣇛򾈿𻽂򑟘𿼀򢌢󫴟򡿺𮵢􀔀󠌰󮴔󮒡𱂹𚇑󂼂𔿿𰄁󾸀򠳽󵈢󰫊𗁾򐠣🊱񟋵𧃟񟬣𓽭潮𘉐󫓺𝈟򯎵򏺁񐠝𐈐񖳪󱭕񗄑񸲯󢋻𾉵򿌌􍺁򯰞𖻠򒨫􂷎🐔􁄀򮿴󮽏񟷤𳿀񜼝􁼁𿤣𿲂򢐚𒾏􁋭􌾰򰴄𡂬🻨󺾾򡋨􊁁𒃯􌂢񐌆󚑡򯬇𳂲𲀉􁄀򀫙􉊎򰨆𔇿򀟶􍄯򽫸𐇁󿌘󶼐󏄆󬂟󿸗𣑱󞰐𛁁򾣱𐿿򿰃􃹡񰫣񎽀񿫭𝁏󭷫𧾌󾸉󱦡𐻳𘀉󏿺􇾡񑜐􈂱򐃣𙿡񐓺􋼐򮟸𚻮􀘀𬹟󁌐󿺿񑤏𘂱򡠆𐆾򀞬𘸰򝔅𸄫𓤪򻆟󘏵𳁿󣛠􇹁󛘇􉌡󟋶𭽂𒋿𯆣󒛸𐇯񿽁𤀱􏜏􅽰񁃲󶄮󀣽񣆓󍨒󶅿󡏞􎉮󬿱􌶀󏬾􅿀𜐅􅼬󞯘񮿠񒿈󲹁񼤓𒄂󡐧𣚰𑯽􆿃󏇤󱇭񾯖󱼌𓃻𪷽򰟁􈼀𐴥𣿑򟨃󼾯󂨃󼂿󁀐񁊀񯐙𑄏😁𯾀𸰘𬿄𢄣􀆿򪬘􁄑񍣪𘇝򝰏󔿠𠌌𵎲򢔀𤀰񐧚𜺢򿼱𲅑𰠃􆽿󿈅𞻯򣐁񤍓󲽾𒥅􄡿𽸵󂭰񊝶򄶁񄌱򍣳񂟼򕉎򚟶󃨑񙓐򗽿𻄲򽍋󐦑񘇩򈳝󥕺򏀥򗾵𬟵𡅿񀍳򁹞𫗓򦱖🂡󀐨𯿑𞸉𝾿􏃩𸆑󂘇􏈮𠇭𨿟󲸋𖾀񓆏󧿝𘯽𩀀񡿿􌁓󀜗󻈁񾏽刂򾼨𒆁􃆳􈇀񂴢𙅿򏸌𐅑𾤉𯃒򞼄𝼰񪠆𑿠󡘥𩺀󀀅􋆠󾰉𖃏򱘅􍀍򑆦󒉬򟯬􋀯򱘂𭁰񾄁􂀱􎔍𖂊񂘗𘃐񾴚𛂿󒰩𓀯򠔪􄁯񏬍𖿢󾬁𗅍𫓙󍄏󾐝򬿴񌿱𓾐𲌜􅅬񚪿􍃭򫥐񊿵𔛬𜼬򌸋󌬻𿌤󵍿󏷞󤓁񁤋𽾎𐖒󴈑󿄉󓸜񬸐󱈲󿼅󞪸󀇘𤾞򭰂𖼠򟜅􁿠󁼕􎾐󠟚𡶏󲤍𐸱󱿢󂺏󑷫𰺀򬯻􀸑󠿺􄻐򰔃􍹁񡋵󶄢񝿩𖂱􀈠􆀱𯜈𓽏򮓾𒾟򝃸񂇠𙜏󻁏򮜀󴤯󿤟􆹳񀃿𖾝􌨥􅌒򟐐𗂴󭟸􋾮󐐁󱶪򰌙󽬭󏫴𡇙񢬏󪂮󎮺􏀯񎈈󟷾􋼎𛃽񢘕􌂼󛣰󧄠󄧳𜽑񰌌􏤏񿔍𣀂񐗩𙾡򈬆𨁬񏗩􏃎𿧸𪃟񞈀􌹩򐏼𕁰𒧺󸾱򁿹𖂀󁖳𞁿󑨮󻾰􏜟􋾿󐔃􀻾򿌙򘹮󜿟𫅯񩳵󕁜𜀒􉹡𬠖􎲜􏄙􅄁󚉁񅶔🢫𩾜󲄉󨭘􀗀𸋾򱷎󡐎򎧲󈨰򯒖󧂭򬆁򻼍񾚼󻰝񏴄󝵋񺗟󡃀􇿈󥉟򫻮𷄜𱇯󜈬򞋧𧾬񾔠𲁍򬹉󺶎󀛡𕾌󡇥󫸐󿓚𕎤򓯏󼹭󞃚󴓏󠜄󟁍񌶮󬸜󫈏󷆞􎏺􆃮󳺬𬷑񽐅𒂐񡬍𽄴񓸗󼺲𡃠񁸿𤍓𛀏񮸮𓽢򘓲񓺢򐇹􄰝񯴚𕉀􏘕􊄘򮤆𠗎󯳫𭅓󢰮𕆢󀀨􈃟󃇼󿿵𜏞󩂝𥨋𕇁򯟤𘺽󐐃􌽿󰗪󻹠򠤇𤿍񬨥񤆰󖈝󵁐񃳦􈥔󣟽񫹿󓗷𦼤󮏩𑿑򡜄𕹞񐯸󻷏򎨋𓊐񞓭􃷞񞿨􍀱򨄜𚾐򑴉𜂱􀄄𙅾𱏩𹆡񻬮𭿫🮹󃻠򿤀𖾠𲃻𣃨򠸘󳺱󾈅𻸠񟼧𗂃򓜉𝾀򱳾𒅁󰨔𗄱󐌌􏋢𡄑𲹐򋌇󶻰󁄆􊫞󿄘𢺑󑿶􎿑򐰚𚅳򑷠𻿑򿛺𦁐񯫩𛆍󟸛󹺠𠄂𮂎򃈘𙅿򢇅􍄡󀔥􋆁󐇿􇷰𝣲🿀򏰒𵾿񡈎󳽿񰴃𯍿񠓮𖉍󯪭𧁱𐬑𭉭񿯲򱉀򀋱𐃐񁫬𒁓󮯫𕿠򿯺𛽪򢸕𦈲󀿓󽿱񌘖𔂿𐌗􄳏򎫫🊢𑋯񚻳󎬍𚀡񡗳𕮐򎠡𢸭󞡊􈺐󐈅𘃃񳬹򌀓񞟂󲺠񝈗􎄒񱔙􄑿򢔓󳀌򟴍󨅰򎷧󵶝𓻤𗂌򏋦􉉟󏌆𓼑򡄂🹮􈔊􀇟򰃷𶭒𠿶􉆎򁈈𢽟󁼒𫿜󣓞𤼀񈨕𭼰󛻷𧼌򀻥󱶲𠄅𣽟𑿳􆂁󑀾𢺟𝄖𨁰󯿳􃿱򀟧𙽑󲏽񝍣񤍿󾠖񅌿𛁷򃽿񈟳򷾘𲍒񚟸𦚟񇹈򝖷󡼔񖐑􇽸𗇚󻭬󟧑򸣪򏰞𔹿񥎧􅸒𯞄􁑮𳍃񰡾𳙢􆁂𜀴󡈏𭾁􎨌𥃯򯼇𖍞􀷨𞇿򯃾􋁰򑀔𗿯񱇶𕁐򸔈􊽐󁴌􃽓󮻿􏽀󿈈𨼠🬊𝌢𢏜𝾟򁯪􌆟񀸫𐉡񯜏𤃡򑤍񈾁򨼗􃀐񀤪𥰠𲀅􋂑󑳧𨂡𙫾𣃬𡗙󖃽򍬂𧾑𒨀𠀣󞟿􄰐򮌀𧄉􀬑􅀰𡂊𘇀񰰧𨁢񀼇􈄿󀳹𩇁󀄛󠃝󇈁󺂡󠄊󯁀񰧢󺻐񰜯󾉭򰯷𓸻򼫰𖆍󄓋􊇼󼄖󩭯񝘇𵒯򀫫󰎭񮼤𜆏󾢜󯄁񡧴􄻀񬔆􂊡𰌍󢭝𱳝𬾾󁤈􇾯򡧩𢥁򏗱􌇐𿫽𦀀񛷽􁇽󞼓𜹑󟈆𭻰󯛪􏽡򢻸􅴀򑛿𵷻񯐡􋹟򟠶𘂀󠳱􅄁񯜈􋃮󯄎𦿃𞿯𔂾𳓷󻂯񎷅𒗎򱜗􁲒񾌋𙽎𽌚􆀻񌸃𦂑򽏴𔀝𲌃􋽑􀫳􅅝򰷨􊆡򭰂󷂯𑁠󽁮􋏾󤶰󫠎𗂽󐿿󺳎񫷥􉺡񉘀𗻠󞬊􌪏󯇪􊁢񱿮𡺁񄏰𨻺򿈄􀿎񙸂󼃿򏣿𣷋򟌞􁐁򱘇𱁛󀷻𤇲󣄕􉻐񞗫􃂁򠨁𙿐󐼑𠳂򁨐󃱿򃘭񑇀𻷩󻬬󝏵􍽯򍄘𚼏𜜏𝺫𨄰񉰃򖖁𓺠񳃭󕯙󒟚𥓟􁗝󟎻񎌍󠺠񯐢󼾬񮖱򾹬󽷓󫻜󏠃𘼟󞬤󊅠󞫐󳈎󊫰𪹊򏐁󕊮󜧍𢽭󖸿𽃦񞹎󝾣򴷳𷅌󯿳򺸣𑆸𘖗􃯇󾵬񭋒󘞟򠤁󭽏򩯲󷷍𛬪󩼀񞿲󛁞񯺧񴷠񰷹𘸲𡜓𼫱𳋤󻰢𾳸𶴀񊵺􊸁񠠪󫷒񪣦􆾂󠇻𡸌򟿣􋱀󞈜󲒀񬴟󯗡򁾹🽠󰣽񅃢𡜌􋷟󠣯𖄕򀗵𪾏𡰃𘅁🸘𕄍󭃮􃼯򎯌🽏󳿴𦀟🨝񕁮򻈇􅃠𣏗𘣕򅳪񝬏𱼀𘀟򑳽𐻡򃄽𐺭򟨊𚺿󐓠𒌱󍄊󴼀򏿥𭼂𸠋󾿀񱼰𬯠􁯱􉃎򡇱𫼯򝛻􈂹󢇎󱽁𩈍􁾱𡗷𤁍񯸚𡢐󾠌񇵑󯜖𳂡󿗲􎂢🠴𘉱󐄨􍅟򑼃𥂂󒈗𥹯󱇰󫀏򰐉󻐾󀐊𠼱򲓩𚼟򁤈􊃁󎘂񘉑񚧱􌀿򽬏𦻙򎔕󦫯󡟸𒿊𣘃􉁡󢗱􆺾􀨞𓂿򠨣𘾰򰸄𣄑𑬍𐾡𝧴󒅏񰈘𘏰𠃁𛄠󑼊􈽿񬠙𡂡򏃦𚽠񎧸𞾰򠿿𨷈򞣳𳥐򂘅񁰬𞼧􆽡𭼁𒀱􋜯𳈾󠐘𝹐𱃦􁄾񰌔𭅣󎀔􌻰󡏠󻗿󽛛􍄐𾿴𞽠񟴎𥂟񡨢񷁣򼷓𗸰󭇹𔃍󐈆𒭀񠨌􌮯󎃱󹈟򡩵􊁮󮴚􋷼󿗩🆱񠤁􄀠󍘈𳻎󾠊󜂞󠴉𦲎󐯺𘽟򯿲𬼑󉳽􍃂񰘍𥼞񉈢𜀑𛤁𥅌񽨕􋳰𑐊𨸀򠰐􃉰󐯘𧂯󼄙𩂡󡄈𔃱󀼉𝴠񑠈񱂀򙈇𝃔𠨡𫨣󒜜𯂐񐔏󶠐򿘏󬹭󀧖𿉗󾛺􄀢񓸃񁱂񬌼󩹠򒤛􏿜󐋸𪎑񌪟𠂮􅫞𸊿𐗦𫴢񮼌𴔦񟐵󡁟񌯙􀉐򁘙𧼠򰠊𜅟񐸉𗃡󔏥󾀂񎗜񂀖𿀂𲽏󰄅􅼰򏋛󒑂򱨔𝁁񞠐𲂍􏋮𦁀𒣷𛿱󏗳􍬠􍻨𚿣󑳺󼈏򎯩􎼐󑠅𔭏󠌫􂾰񢰕􃍯󡛠𛍾򓼂񩓐󜗪𐂿񢰁󰽳𝯿󭏡򑿸𜲼񲳬񀿱򡋶𑁁󗤅󾺿񟇰𐴱𠸻󽍢𐳷𛀟򤣉􄽾񳴥𔁍󡔾𖀂𰌘􇎁򭧻󯆒𯘨𡍓𳇲𜴐󽟶𜁬񽫵򟄾򑤕𤷑𱋓𐿞𰵄񂁔򴄢󺎔󢏵𤡟񁼜􃽓򿜧𝿯򫐍𓁯􀨠𡡏󂯨􌀯񁛵𗆏򊼌􌷬򏇷􈺭񱣩󸀀󰛶𱼋󾬅􀩏񯤄􍹮󐬎􏄿򀆪𓁡񏀉𠇑󰐏🅑񰛼𑀢񡘘􍽁񰜕𠆐񏰍􊾮󁻾𢅀񟴗𨈱񤋵􌻡񍇘񈸿򛨗𑿟񟿯𒀌񽄉𩷑𢬄𲾜󰤗𠷡򐿕𝃡򰀯𤅐𰨦􍃁񀤠􄳐𮤖񘃢򟤕􁽏񱜌􁬠󏌑􇶢񠔈𠸰𮧩𗎮󑐋󴏏񒠈𥻐򮫽𙋲򟐗𨱰𒜇𪊐𰘴􏹟򂛆𜼏󜑁𙃰򐬀𑂟򐿸􀇂񞤑񎄰񊧨𯴰𯰐𴊡򠻸𧊉񐘋𣋮󄔻𺴴𑐘􀹀򣗒􂊰󟣽𮯞񰌗𯽠󁼄𓀝򠬠󦍵𯎶󛾞񑏶𦈎󮳘􄁏󀨊􀿏򛰀𒈱񯀑𒾯󎛷𛾠󞤣𑻑𮣫𒆐󊋖􌋜󛬒񃂑񧘴󿷿񎻾𔎮񯨥𿷯񿻻𣎃򿣚𚾁򯰅𢋁񐄣􁄑𑠘🂯􀴒󪇰򾸜񄆲򎗴𫄏򒤅󻊢򐿓􅆴򀝏𝶰󳲜𞂪􀳨𙂤򹻸􏀮񮻼𳌎󍬧󨎀򳼖𯏽񤃴񁹁򯵈𢉲򡬐𖏣󀣷𐻱򱬔􃂮🠖􆼞򌐆𱵱𡌕󷆿𾳖𖈀󏠐𜿟򑻻􊁳󾆼񹊠񊴚󾽟񾛭􈁽񞤖𖠠𲄆􊁃𢳱𡁱񟚙🅢򿐧𨿿󟨄𙀱🴇􊍁򯨙𮄍򊟩𩹀󯜚􍲢򎯶𓾐󲃝𡈱𯟢𛽮𣎢񡈔𑠀𖀰򎗿􍺯𝟾󿫟󢧼𴁺𰴓𓈠󯐋􌉞󿐈􅃑񠔎𑸐򁸌𢉂񌳵񈀜񯘌󂺐󯰌𒆠󰯩𐅽󟴷𰾐𽈥𢹯𱓾𨻷򿏍𙍁𲤅𢡿𭻼𥕀񢼆𘍯򳰭􃏢񎲏󲽟𿇡𴁾򐏳􋮠󡾾𒐢𾿶𓼟󢻟𒃏񏔒󞶱򏜇􉾡򏬠󯵠󠧆􆆎񣖐򂽴𝛓􍹯𼇽􅔿񭃰򑱿򞠃𝀲󭯸𛳽󟜒𣑓񍓫􊆰󡀅𥯞󐯣􀓱򎸎󃀐󳋵𹄏󞣫󭜍􍤢􂽐􏠧􉿞􍳖􆋽񎜦񹁻􅕁𓆎򣇺􀿧􇿥񖹐񱗥𨂢򐈄𣺽򝗢󼊾򀫭󶷾񮔉􍃾񯰝􄁯󑛛𝿏򑫿􆆯𑘙󾌑񃞺𑀐𑔖𓁟󃨒𘌊󾫩󾾰󭣒𾄐񽸀􅊞󐸆󔮱񼼀𙿣𡻹𝄡񾾗𐀰񠴥🆐󠸙􊀁򀔂𢌒𲃬");
static const Tensor<80,48> layer1(U"󤇫󛳁󄪋󠥷𺏟񊡅󍈂󬰽񭈢񳩃񏇛󥿿򖏑򬚺󋳡򞀽񅏙𓵮󯼳󢹁񢏝𵈽󍉯󻾽𙩫񳵅񲝛󣐀񗏚򫽹󌠠󝢽򷴻𓵅򜶳󯆜󃏞򓇭񍝛󠐽󃈽񓶷󯟓󧚊񟯍񅧈󍮌󭾽񢷎𓶳󁣳󬡩򙯙򷧵񍇢񞦼𐐖􃴓񷦳󓢑򢏐񜞥󍂣񿨽󅞛񣴽񪀳󼿗񅯟󶘲񍾮񨞽􄫵󃶺򹲳󣓔𰏭􏅔񋩝𘄺𢒌򣮐󘡣󇣘񔎼􇔞񋔔􉠻򺱋񓯳􆭓󂚩򘎵񓂋񊙎󨀻񕪖񃭊𻒃󏺭򕎤񌉙񋝖񓨻󘮻򳮆𵚳򳼛򑎨󜮐񊖱򶨻򄶇򓨫󗑣󂷅𷎹󶂧񋜟􃨻򺗚񃨨򸙣󋂪򅎬󂔐񋥽𒀻򸀪򳬔󋛣󎝸񽎵󬙋񋚳󹈺񑨸󃨂񽉣󇶆𵎵󹐶񋉛򪤻򗬣򃯮򪥳򶍄󮎧󗊦񋏵򘼺򱯘򣯣𒀿󱔀𛿠񑲕𙿑🔋𿃨򲏄􎉾𽋽𓤒𣧧𒾀񰬀󽀝󱴦𢹫򵔙󯋐󵤳񈂃𳀨񓉴򱈫𖗿񾔃󑔒񱯫𶑎񋸣𘎡󂔛𸈏󵈞􇉎􎸏󤌲󹸛󽨓񠨲𠇴򯴒𒀠򏞷𡵁񹦬񥏝񂔁󛳺񾶁󽐠𓰒𙎾󮄌𿪢𿺩𔨁򏴇𐀎񟛼𐿮򫗼𑹤󿬍𞃂򅌆󀈱򟃲󕂵񽬊􈻐򁨴񠂰񠈌󽩃򀼍􏞝􃐴􁍕򓜩񋺵񂱶򩕗􃣄򪑒񱤮𛪛󝨻𛁵񧽿񎜁􀺺񄈎󕗘󧇳񁤧𠕣𒼝𨖯𿫯􋍐􀓴𚅁􊔶𓬂񴏯󝑑򒋣􄽓񐼕𧄾󿌈򛁒𾟶󖆊𨫡􅰪򌷸􇮫񾨁򘹉񔖙𤬾񟟉򑹳􃬹򹑕󚆏󇿊󪊨𳮜򤾁󇐭񴘀򏋁󣣔𮟰󡭷񅇓𡢞򏬗􏳈򰎍򂧥𷏶󓘴𯻕󅵫򏓍򒘗􏇡𑒲򏮑񿝉􄂠󠜝𓾁򳜖󫇿񱫳𣣘􁳬􋿰🛟󊼤𞐪𣈟󰾁󕸎򠘌𻋒񐉇𯆬🠌𬃀񡛵𙍡񁰝񀀀􁗪􊦮󿨌𥾯񄈕󎺑񱏵𧻰𿰜𹀰󁜯󥃤򐛭󊽠􀈰𚾑򎺙𰺟򤳿𘾓򹼣􍨱򱷲󣯡򓇨󾃏󯼗𻨬󱐱𘼺󌃿𜇀򨠑𥄢񠳰𓃅𮯰𒱑񐳼򜃾󑂁𙉯񑼵󾡮񏳰󷆾󥁀󭂂򠋤񅌀񲷬𜹰󯳪𖇀𐰛𫃀𲱑𵋰񙸬񝆢𿘝􍈨󱂭􊎟񀀏𕌎񝐖𨅀򙌲𦦱򲯳𖂒򀫽𔅎󌈉󳁊🇱𜠿񫯮񙾝򡧱򡄘򱔺􇄂𢂂򖀲󀸗𕖿𾵠𐂘񖷷򏓠򆿒񓳟􇽊򛽃󀔜񠅭򿉧򎵇򱀟򟆗𒈸󶈑𬌕𹇚񕋩򿺊򿜢󎃏򭨊𮷞󠎡𝾱􋤍󬉥򤿾󲺐񾘄񵾢򸳱􀉠󁤭򩴳񢄔𕋻򼠜𳷐񓠐𖾎𐔤􃆪􁋠􁹱󯃷򕌳𢏤𮷾􁣥􆄽񽬠􇇏򋵉𙉱򏴪򴽾􋏳𥅟򯸨𒄿񯐂򫼑􎻋􏄏𸄧🺨򏼚􈰚𽢓󸃏򾳶󻄂󀜩𡁂󚾁𜭐񰮞𣃯󏤔𑿀񠄏𪈡􏓨𨆠򛃸񎇯򰘈󖁛򏀨𑿁󮦜񙹮𒓾𨉢񁐑𜴥󭯽􇁞󽳡𡇍򝧗𰹆󼷱𢎟򩃷󱉤򽂁򺊠󭳢󗣛񊫯󒵤򟸓𬃽򞴕򼾿񒈦􇄢🯎𞿢񓣰𓾍𜞵󿢀󲘐󯒐󩋽𫄟𱻮󇴱󀤒􊷳򂫹𤉏󪃎󍻚񂞧򭇚􈚼򜋏𽈉󚈱񻌟󦠔򔮠󙀬򏃝󑴫򢧮􁠜񇿎򽐿𹲁𣻯򎨆󯀮󰐃󽾢𡿹𒱠򳪻󷁤򱀃󲻡򡅑󷅂򁷹𧁀񾼀𢾳𼺢𝳿𡖝𘃯򑔐𓼮򔳺𖹵񐯣𜔯񬛱󋻎򟬞󗀫𢄣󿆐񯦟򵄞𯃽𼸀򐀓𗂈𮴄𳽯򑀤󭹢𯌞󋷠􏎶򕴰󻄂𦂯򩤟򓇀򀓩𻅏򻬃󱂐򝺧􋺝𐤝𫀿𾤍󷉒򏌑𔁱󐤗󩿮򓑁𳣟󯯭𲏰񁠠𷅁򡟶򭳝򏼜󿂃𞃴𫀡򬸞𔊓񏔍􈂲򑰇􊳟󝿾򓹫󀂧𪄾񭭞􃩲򯋴𓾾󃗯󨿠󮈅󢂏񙴒󺊏󏸕𪿰񟓫𧆐򎺷𓂀𘙙󳺹򐯜𘅐󱦬𑽯񰈊􉩢򰣝🽞󼤀𓍑󂉀𝉐񲜓𡁐󩣾𛁛􂈭𧵉򅈰󪹓򌦱񆃮󽣿𦃀򑔑𾿰񂻟𵉯𯲘񀎣󓑊𧆓񥀯𰥢򑄍򹽺󍔇󡬶𓈧񹵭󠈅󐀵񱩄񏁟񱷇񜅋񒣌𑉿򴯟󻾾󭏏󋸮񾄞󥉘󀦓𵺀򯂏󥇛򯬦񑹻𱻛󷷞񭞦􀥪󬓙񎰨𣓒򑱰񜨒𮾂򐰔􍾨񡟰􃎢򰷾󎾨𠮫􋉏󓙳🯯𾣽𻾒𠰎𦊰󑜳􁈀򌃿񓇃𠽓񙈴񣠳񗑰񣃄𰅁􍃞񞂒򢉒𢽖𭋷󩜁𴰵𨮓񭽥𹿕𰯦𽮃󱀭􄽟𽜙𚼑𝐜𩄠􁧶𑯯򝸓𧄍󯣝򷅰񎟝𦆯񿯽񴺱򟼊𘑁𐣵𐽳􌻝򼱲񋿤󮹌󭐂򰅪𐧁󪒯򈷘󬟾񤄀򗻝򰊸𬅭󬯨󑶷𮗂񜾜󚧻󼂿򰯒𑾠򟮱𬂰𳳱􄻹𩮗󾨍򒄆󥾁􌈃𜼎򯼌񁽢񎴫􇇃𡠈񕃿𩅅񊆗􄙙𙍡󤌌񎹐񎀣򛑤𣯊񉐯񰌚𬖐򏰪񰈃񀂬􀈑񞼶𤻢𔬱𨣯񞼉􄃏𒰙􅊏񑙆𼴡򝓠񣽆𮓳𕊎􄒂􌿰񲜴񆌪񁰪𥃞񮯀𗫀󂶐񐛂𦠪񙅰𳩞񑌾򯺟󔇓󃉿𱌒󯽀򁭸򟽈𥒐򠰑󻄤󗿂񘳼􁐤񮈚򆱿𧜖𕼆򏦷􇕋񬂥񏠽󹌢񀅇񗱼񓏨񏻂󾥘񭉛򮛼񜾈󕺧󪙻񀷾🽰􁃻𭾱򐴍𧶑򱤘🆒𐨖󻔡򠓲􃍰𱬤񆼰󏠙􌫰􀈒𬺲򂈕􍻏򊌲󶊃񿘌􄃼򞘕􋓾􌫯񢶊񝰽񉁑򐐮󯸭򓣳𛳠􈠁󫆢󝬹񮅎𴬌􋫰𮴝𢿐񀣩񤼯𐝃󵁟񱛗𩁉򞐦􌄛򮷄󿃀󮟻󵔕򍐠󱼰򟳊􉸀𪼣󜥊󮊆󡠚𲇄󀴂𻗟򿇏󲆁񧶼𢑈𻰋񾏍󅤘𭤭򦽺󊙙󩩓򋄆򕉓򐼌𠵱񀼍𡿡󀛤𓉳󀒽𗪐򢠔󺀿𜃽򩺰񠜨􊇑򩋺𵷢񀨭󲄌񿖛􁹝򾎠󨾠𮊿􁾉󣃵󻽎񡳩󗮍𹜨򏕢𱲁򑷽󼫵󝄝򭳂𷧲򀗽𐽾󲏺𞺰񰬅􀅯򐫨𥈮󐀅򛥜򎹜𒉠󱧸𗼱񝿼𣇲񕝏𭼏􁐈󨷟򅇪󳯡򏜰𮷲񡫦󪆱񠂳􀅮񻏙򔁋򍬫󬹗􎬥􁼍󭛱𛼞񽼓𼁝񐯉󻫂𩟎󷿮񻏗􄀫󻟘凵񭚶󦴎񼜂󆪎򁙂𥨛󑷊򾱟򨌠񢪪񞼧򲋔򟴞󷇾񿟰𜋣񯔆𪽎󝠚𚈾񲔀􌋰𬘜🽃񩐦􁽁򤈪𤅾򲧐􌹁񳟗𮂜򿌆𐂏񁟬􍄐𑐢󺽡󣫾𗅩𚶠𮖂򏫽𰴑񢤇􏈱󀐠𶽭򂬏􂀌𼗶񉿲򲯛󑺽򁗄󩅥𝫸𡹱򰌀󔆲󜥗󮯢򱺣󸥃󏿲󳸎󥟎􇻾𤳳􎷮򔂷𞔐󯣲𔼮󮴛𘽁墬􆽀󴊿𵉎󠏾𚼽򱫵𡇏񞟭󿱔񯇺𢁱𔏟𚬡򞽂𛁽󑗰𑆯񭸠𒀘𡌈􈗱򊼞􇊂񏈃򯃊𝐢𙇡򐇻􈅰򢈄𸎃𐯟􃆩񿻶󷸑󡔣𜏁򐐘󈺐򟚍𛲠򫀜𛾯󬌞𯂱󞼊𑀚񃟸􂿿󑆧󵄁񡌔󾅱򀀩𠿎򢄑𓅂𺣻󪅄󙀔􊶠񲏷𡹰󭨟󺽿񠠔󍏑򡐛𔁯󀇱񞽀򋳱􋁡󱈒𖽠𑴒𝡞𞜀򿲏򱟈󮀡󠢩𗯽𯟩󼉰󍲵󷅲񐻺󣆱񪘌𢹀󰋡􃽑򏷶񅇞򠨅𕲡򞐩󐅰򒘑􀿝񰚂􋌐𰜦􀁽𲫶𿽯🻁𖮡𑙗𕾡󲣫􍇁𫋪󺄴𑿰𒒋𕄚󸁮󾻫𾈝󐷭𨃿񡿆𣄟򑿱􌃯𞼔𭽊󿜠𺍀🴆󽬱𢄂񗻿􀇕􋻲񯔑󶄀񏧤򶸾󏓯𞁮󒗲􆄐񏦮󍆮󏄤񂁯򓀧􏺏𠠀󵽟𠠞󮂲󅜤􀩀򠓹󊊂񾟕񇇯􀤄󺲑򡀧𐾮񮀄𴿰򐤣𡉔򑄳𕊋񎨐􀀞􀓳𭪄򢪚𡏀񢜳􁒿񳋯𴲍񏃇񞂂򐌸󕉠󟌆𬔰𾔔𫃰🇷񃻝򡜟𪺯򉨹󉹄񲐞􇷚񞵗󢋀󯯷𔮸𯄟𻾐􎛉𕾡񁼇򏂣񴤃򏽑􂨛𣂾𯰒𝐼򽬣𞅓🠇􆸮񭻯􏋞󲖣񄂣󑚵𱸃򰪗񊅻𠬍𶁐򯴌􇄠󟰊򑄮򡃵𲅠𲰑𯀰򮟰񸀒𑰕􁂢􀛩𷻾󢜃󥆉򱈍󾾡󞈔𡿠򞱊𚸀𤛿񏁈񃠸𥣰𐋱𚄢󌧧𜆀􀨲󩮟򒰭𜄢󤨙󐉱󮜓󽈱񡇽🅯񟗮𬆡󎇸񁨻󏒶􉷾󮟾𞨒򰐌􈅱򒸽󡈂򡤓򭇏󍰐𭉐񮴔􅿟򟬌󠇭􁋋𛁐󲕁񏷰󒐏󳯎𠌙𰆱󟬚𞿓򰴳𙁎󾫓󽌮󑶉􈁾􏈝󽾏󌣱󳉜𐜉𚿘𣄈󬈾󎗖񁃁󾠷􎂀𢸠􁺯񱇿𧸍򿽌𔈋򁐗𥅟񿬕􇊰񠄏򞅿񐳮𗻮򏷦󶄮󚏲򝳒񰄐􊅀󝸊􊄠򱨑󓽹󯀘򝀁󟘉𚼏𡟦𗇞󘸠🄲𾜏󯤳񽨏𖒿򣶽𧅢󿓺򖢲񾄇𳋺򼰊𭂐󹘣𾼱񐡖𛾄򁜃𮵐񓓬򯿘􃂒𶋱󁸐𘸣񡨝𮊾􌓀𿽐񭐦󌅑𞬸𱐠񱯥𷇐𡌑󸀐𰵓􅊐􄹏򮉉󀐌󏽯󀲎𹉠򂗻󿍀񭨪𘽑񀼩𫾂񑤻񚍠󀳽񗃱𪐶񐼩񼕄󺾚􄑁𠿑񮗡󲯬𠌇􌽿򾕙񏸑񀧰񍩁񐃌𛁾𶠤񓋐𓓥𭭯􁠡񧈂󿐾𥲱򵤣񀾲𬛹񕇱􂡊𗂍󰓿񜈺񂆤𶽙󑔑𗻿𠧚𵺂𐊁􆃾񨜊𤃱𚏬􂀾񽼢𥃡񌛰𦽎񢌋򵸏󰌌񃂏󓈇󲁼򴩍񍂳󳐿󠉮򑩉𙺻񇬐򶿃󴴒𺀳򏒳󩡃򯢜𢿡𱟐򏐱񐄬񄊢󍄎􈿯򾠥󰻯򠄛󻇠􃀥􂺀󥨼𒀢󯴡􈸬󂐡󠈠󯄡𹈓򿴱𪄟󍔙󽷠򰔻񍍐􁋷񨇿񸿼􇼥񏲯􏋩򂩡􋈑򰶻󈃨񒰃𦋰󣁀񓎡򂫀𯪯𰧑񊇃􏔏󸀯􎳽𙰮󾰖򢇀𐗻𿴏􍴌󽾲🠟󪋲񰻱𙆲񌸘􋈡󟸳𖆲󏘀");
static const Tensor<48,24> layer2(U"񣰃򋻒񰂫󳀅🏬󜖻󍗩򝪼񎴗񣷝򅂣󿨗󁏖𖾰񍰐񆠽󚩠􋻥𾔛󢸲񛏜󓻟񍄄􂂽𰢹𳵹򺩛󤼔𢏡񖗐񍋆񀰾񐫵򳴚𰬓󡯹񏏜򩴦񎽄򲌻򬕋󣫫𥛣󃥉񘎳񷰏񋻅񐴻𙲀󣬌󇢓󂇰񅎸󖴍񋉹􉔺񖋸򳪴󇟓󋙜𚎸򘉄񋪽񹈺񠖗񓯑񪔓󍕲𑎶򻱭񋸰񕼻󪅛񳫆񉫓󄌁񬎼󮸂󨼄𳌋󻆨󤸡𞇒񂬙񀀯򚇣𥾕𠃡󴈽򡈌󸇘󯳣𙰮񑏹􍂙󟟢򏑜񫠳򬎄󽩿񭤍󔽿򧐖𼟵򏠓󝇥򑮃󞈮򉅪򓕕𙶀􂯐𚋋󊄕񚄲󁉛𑻡󃃬󹁡󠫊𕺲񌰮󳰰󓄭𜺏񟗩􉊞𾷯󏋾񽛝񞃮𲈟𚅡􂣮𑆳󲈺𚗀󐰃񚪛򑤖􃔎󓬨𦈹󠕛񏭬񭋨𮿱𛰛𰀼󴘱񞟷􍳢򀹧򈆑򵼑𐩿𦶣򻸘𩀞񰗨𾄫񽛽􌊡񄨙𰅤󲐸𝃃󉠡𫍃􋸃󽹌󮫰􃄀򱗵𡈡򭓴󛲟𾸖𣿅򏧽󍾎𡠄𦀲𭨈􍙢𰇾󚣙򎔿𖡣򳜏𐿋򁸋񗇍򭌊󳎑󀸷򬂨𣏺𭈲򢫊𚉱񀴙񥹎񄨱𯶟𣛱򱁤󮕝𫉃𓃮񠁲􁌈󿅜󑇻󺵠𻣻􇻟򡄌􊵍򐸢󿄽􎃛􄆁򃌚𧹛􁰩𕌚𱐠񑄾󿰇񨭟񾾄򭙑𼊶🶏򩱄􃾒򠯨𑃢󷾁𝕑󁔄𳒂𑌟󽷀󲤛󃂀󬔬􀕞񶛓󔃿񁴌𠽲񾖴򤻜􁳷􌆍򟼊𝿢򿯷𦃒񀟓􄳁󵬵𚸽򰤦󸱞𠳛󿽎񶬢𚳓񐏣𶆆󚳘󦁸󿤧񑵿򱤁􈆍𛱒𖿒񯺟󏠟󿀩𫷑򏷨򿊛𒫵𡾾񟸡󺋿󀣏𰥿􀴚񼂯󑏷􈱀𯌁󵱠򴛝񃿰򴋢򞻭𳮊󹉿𯀦󓺣񏔽󫷞񱻑𖵰񩮤􉸁󓔓𸮜􃀖􌁏񓔨󦼏𙿅𰇜𙁉􅹋񿗍񾒁񢣳񭜮񳢡򇼈𨄴񈎴񁲯􈠟󼩦񅸶𼑟񘁝󘇾𽌎󬫹򊕝􍟟󚆾񲌑𚒱򊏟󚄁򵥩񊇒󞽖񃁒󝯘𴽮񍴔𖹕񠯔𡋓񬻹𞆏󣸂𑳟󼄎𩺮򯏘𢸱󟛭󲐲񎈏򮐻񉚷󷋲񯴔򴠞􂀇􈰁򱨘񡎜󾠂񏨌򏨭􄷐󟏓𫊙񀈔󡻏𰑞􊆾񬤕􍂁񱋸󩀢󡯑􈌎󄄄󝶐𣁥񾺝񴾨񭂓󑝕􀂮󻼧𧀦󝲸𥋟򓔓􏁌򈮛𠄑򽄫𴲡󾿿𦊯򂨍𭏅𾠠󮄽򤴠񠻈󡰒󜳀󴤎񜊂𐛫􅷍򀄒񈁜񀐺󳃀񯚻󨊢𠌏󝾽󎇑𕋐𞠬񽳝󞏲򲹎󑧽𛣐񡖔􅄁򼼰􁄂񬘇񮏲񐿅𤾱𓻞񁃱򽤠􇀁򰻝􃉏򦧙󼔂󫐳𱌠󢽊󸀎򳃹􆃯񔃽󟋉𕐅𫴬󢤪󧌂򻜔󰊊񧽋򑭏𱑿򸼬𷆁󩢼񛥍񨰎𯸼𞛏󎁒󣋀󼩖𲈯񰼽󍃢󝟛𳾍󳧠𨵯򠐇񅂍񮴓𶿭𢊑𷁣󲇦󣃮򄭈􁯳򞧦𷆳򉜋󺉑𰿪𗌒𓣫󵂓񟋚񠻢񶀒𽏫񝼞񊃥򯠈𤵏򘸒𩃭񠈓󯁮𠌩𥙤󝸠󯱡󑨷􊇒񯟳𹉏􁻺񛶎񟐃󖠞򾟵񥍐򨇕𰫱󂄀");
static const Tensor<24,4> layer3(U"򅉂􃸩􋇳󳀜򊏔񄡅񍬾󪐻𮉹񓭛򦠃󏙀󿎽𫐠􃺠𰋻񥔦񎨴󶺜􍬑󹵰󀂿􃂮򭿘𦵀򝱩񨕞𝓧𓸏򰿿𛇐񱨙񊒇􈇰󷴾𮋡􎸀򝷹𜹠񌄙􆹬􏄢񛏏򗽿򎷝󮿫𙂭򂠈𐹭񓬈𚽺򐀀");
inline void infer(const float*x,float*y){
alignas(32) float q0[80];
layer0.run<false>(x,q0);
alignas(32) float q1[48];
layer1.run<true>(q0,q1);
alignas(32) float q2[24];
layer2.run<true>(q1,q2);
layer3.run<true>(q2,y);
}
}
inline Route Trained::pick(const Frame&s,Shortlist&top){
    if(top.n<2)return top.r[0];
    double base[16]{},cost[16]{};bool blocked[16]{};
    const double blend=outplay::blend(s);
    auto grade=[&](int j){
        auto &r=top.r[j];auto x=routeRow(s,r);
        Frame after=s;
        if(r.kicks()){
            after.b.vx=r.ball.k.x;after.b.vy=r.ball.k.y;after.p[r.kicker].cd=6;
        }
        Catch f{r.ball.who,r.ball.t,r.ball.q,0.};
        auto m=chooseMotion(s,after,r,f,*this);
        auto inputs=motionRow(s,x,f,m);
        double prior=SeedPolicy{}.route(s,r,x,j);
        alignas(32) float y[192];
        prepareRoute(x,prior,y);
        continuation(inputs.data(),y+96);
        double bias=0.;int biasCount=0;
        arc::features(inputs.data(),y+128,bias,biasCount);
        cost[j]=review(r,m,y);
        double val=finishNet.eval(y,follow_coeff);
        base[j]=follow_coeff[2]*prior+(1.-follow_coeff[2])*val;
        if(blend>0.){
            double v=outplay::value(y);
            double a=blend;
            if(outplay::weights[2]>0.&&r.intent==Intent::Shot)a=0.;
            if(outplay::weights[3]>0.&&r.intent==Intent::Coast&&s.exchanges>0)
                a=std::min(.65,a*1.8);
            base[j]+=a*(v-base[j]);
        }
        if(r.intent==Intent::Shot&&cost[j]<.001&&r.ball.full>10.)
            base[j]+=danger::conf[5];
        if(r.intent!=Intent::Shot){
            if(exits::cfg[1]>0.){
                float z[4];outletNet::infer(y,z);
                auto p=[&](int h){return 1./(1.+std::exp(-clip(z[h],-18.,18.)));};
                double pressure=.58*p(0)+.42*p(1)+1.25*p(2)+.16*p(3);
                base[j]-=exits::cfg[1]*pressure;
                // Reconsider the fast path when an independent survey and the learned return agree.
                if(r.intent==Intent::Pass&&p(0)>.40&&y[176]<=0.f&&y[187]<=0.f){
                    blocked[j]=true;
                    base[j]-=exits::cfg[4]*(p(0)-.40);
                }
            }
            if(exits::cfg[3]>0.&&biasCount)
                base[j]-=exits::cfg[3]*bias/biasCount;
        }

    };
    int win=0,seen=std::min(top.n,4);
    for(int j=0;j<seen;j++){
        grade(j);
        if(base[j]>base[win])win=j;
    }
    bool weak=blocked[win]||top.r[win].intent==Intent::Coast;
    if(cost[win]<.001&&!weak)return top.r[win];
    double best=base[win]-cost[win];
    int safe=-1;
    auto compare=[&](int j){
        if(j>=seen)grade(j);
        const auto&r=top.r[j];
        if(r.kicks()&&r.ball.full>=45.&&cost[j]<.001&&!blocked[j]&&
           (safe<0||base[j]>base[safe]))safe=j;
        if(base[j]-cost[j]>best){best=base[j]-cost[j];win=j;}
    };
    for(int j=0;j<top.n;++j)compare(j);
    if(safe<0){
        int before=top.n;top.expand();
        for(int j=before;j<top.n;++j)compare(j);
    }
    // Compare a verified alternative with the actual risk at stake.
    // The maximum concession in tempo is 15% of a turnover (160).
    if(safe>=0&&top.r[win].intent!=Intent::Shot&&
        top.r[win].ball.full<45.&&cost[win]>.001&&
        base[safe]+std::min(24.,2.*cost[win])>best)win=safe;
    return top.r[win];
}
inline bool matchesPlan(const Frame &s, const Memory &m) {
if (!m.valid)
return false;
Ball b = m.expected;
if (m.flip != s.flip) {
b.y = 8000 - b.y;
b.vy = -b.vy;
}
return b.x == s.b.x && b.vx == s.b.vx && b.y == s.b.y && b.vy == s.b.vy;
}
inline Catch targetFor(const Frame &s, const Path &path, const Route &r, const Memory &m) {
if (r.intent == Intent::Pass || r.intent == Intent::Coast)
return {r.ball.who, r.ball.t, r.ball.q, 0.};
if (r.intent == Intent::Shot)
return {r.kicker, r.ball.t, r.ball.q, 0.};
int t = m.due - s.t;
if (m.receiver >= 0 && t > 0 && t <= H) {
Ball b = s.b;
for (int i = 0; i < t; ++i)
if (ballStep(b))
return flight(s, path);
return {m.receiver, t, b.pos(), norm(b.pos() - path.center[m.receiver][t]) - tab.radius[t] - 500.};
}
return flight(s, path);
}
template <class Policy> inline Team canonical(Frame s, Memory &mem, Policy &policy) {
const bool reset = s.b.x == 6000 && !s.b.vx && !s.b.vy && s.p[0].v.x == 0 && s.p[1].v.x == 0 &&
(s.p[0].p.x == 5500 || s.p[0].p.x == 4500) && s.p[1].p.x == 2000;
const bool stolen = s.p[2].cd == 5 || s.p[3].cd == 5;
if (reset || stolen || !matchesPlan(s, mem) || mem.due <= s.t) {
mem.receiver = -1;
mem.due = -1;
mem.valid = false;
}
if (mem.provisional) {
mem.provisional = false;
mem.attack = false;
}
if (reset || stolen) {
mem.attack = reset && !stolen && s.p[0].p.x == 5500;
mem.exchanges = 0;
if (reset)
mem.proofUntil = -1;
}
s.exchanges = mem.exchanges;
const bool canKick = available(s.p[0], s.b) || available(s.p[1], s.b);
if (canKick) {
mem.attack = true;
mem.proofUntil = -1;
}
Path path(s);
if (!mem.attack) {
FirstControl witness = firstControl(s, path, mem);
if (witness.who >= 0) {
mem.attack = mem.provisional = true;
mem.receiver = mem.proofWho = witness.who;
mem.proofUntil = s.t + witness.steps;
mem.proofFlip = s.flip;
mem.proofTake = witness.take;
mem.proofRun = witness.run;
Team team;
assign(team.a[witness.who], witness.take);
assign(team.a[1 - witness.who], witness.run);
return team;
}
mem.proofUntil = -1;
return cascade::defend(s);
}
Route r = canKick ? chooseRoute(s, path, policy) : Route{};
Frame after = s;
if (r.kicks()) {
after.b.vx = r.ball.k.x;
after.b.vy = r.ball.k.y;
after.p[r.kicker].cd = 6;
}
Catch f = targetFor(after, path, r, mem);
if (r.intent == Intent::InFlight) {
r.next = s.b;
ballStep(r.next, &r.walls);
r.banks = int(r.walls != 0);
r.ball.who = f.who;
r.ball.q = f.q;
r.ball.t = f.t;
}
Motion action = chooseMotion(s, after, r, f, policy);
if (r.kicks()) {
++mem.exchanges;
mem.receiver = r.intent == Intent::Pass ? f.who : -1;
mem.due = mem.receiver < 0 ? -1 : s.t + f.t;
}
mem.valid = true;
mem.expected = action.next;
mem.flip = s.flip;
return action.team;
}
inline double verticalBasis(const Frame &s, int i) {
double cues[] = {s.b.y - s.p[i].p.y,
-s.p[i].v.y,
double(s.b.vy),
s.p[5 - i].p.y - s.p[i].p.y,
s.p[0].p.y - s.p[i].p.y,
s.p[1].p.y - s.p[i].p.y,
s.p[5 - i].v.y,
s.p[0].v.y,
s.p[1].v.y,
s.b.y - 4000.};
for (double z : cues)
if (z != 0.)
return z > 0. ? 1. : -1.;
return 0.;
}
constexpr int NDyn = 54;
using DynRow = std::array<float, NDyn>;
inline DynRow dynState(const Frame &s, int actor, int receiver, V target, int eta, bool observedKick) {
int mate = 5 - actor;
const auto &d = s.p[actor];
const auto &other = s.p[mate];
V b = s.b.pos();
double sign = verticalBasis(s, actor);
int nearest = sq(s.p[0].p - b) <= sq(s.p[1].p - b) ? 0 : 1;
DynRow f{};
int n = 0;
auto put = [&](double v) { f[n++] = float(clip(v, -4., 4.)); };
put((b.x - 8000.) / 3000.);
put(sign * (b.y - 4000.) / 2300.);
put(s.b.vx / 810.);
put(sign * s.b.vy / 810.);
put((d.p.x - b.x) / 2400.);
put(sign * (d.p.y - b.y) / 2000.);
put(d.v.x / 340.);
put(sign * d.v.y / 340.);
put(s.acc[actor - 2].x / 40.);
put(sign * s.acc[actor - 2].y / 40.);
put(s.press[actor - 2]);
put(d.cd / 6.);
put((other.p.x - d.p.x) / 3300.);
put(sign * (other.p.y - d.p.y) / 2500.);
put(other.v.x / 340.);
put(sign * other.v.y / 340.);
put(s.acc[mate - 2].x / 40.);
put(sign * s.acc[mate - 2].y / 40.);
put(s.press[mate - 2]);
put(other.cd / 6.);
for (int i : {nearest, 1 - nearest}) {
auto p = s.p[i];
put((p.p.x - d.p.x) / 2900.);
put(sign * (p.p.y - d.p.y) / 2300.);
put(p.v.x / 340.);
put(sign * p.v.y / 340.);
put(p.cd / 6.);
put(i == receiver);
put(norm(p.p - b) / 3100.);
}
put((target.x - b.x) / 2200.);
put(sign * (target.y - b.y) / 2000.);
put(eta / 17.);
put(observedKick);
const auto &r = s.p[std::clamp(receiver, 0, 1)];
int t = std::clamp(eta, 1, H);
V coast = d.p + d.v * tab.drift[t], own = r.p + r.v * tab.drift[t];
V goal = {11550., clip(4000. + .35 * (target.y - 4000.), 3000., 5000.)};
for (V v : {target - coast, own - coast, goal - coast, b - d.p - d.v * 3.}) {
V u = unit(v);
put(u.x);
put(sign * u.y);
put(norm(v) / 2400.);
}
put((norm(target - coast) - tab.radius[t]) / 900.);
put((norm(own - coast) - tab.radius[t]) / 900.);
put((norm(b - d.p) - norm(b - other.p)) / 2100.);
put(s.age / 32.);
return f;
}
DR(modeW0, 1944, U"򬶩󙸑󊮦񈞭򙩥򠭴򕻜񛒮𓾟󿝯򔦖󢑾񨣲𱺤򷬄񎓣򿤉񒤁򔘧𕝳򦮎򶧌𛴯񲶧򆄖󁱹򚴊󁬃񦠸񠕯𴣓𗜕𵟝󇕤󜕜񘠎𬒐󀄧򶠞񲪧𕮽񜣣󉧋򚾍񖏺𙡡󰁐񃩹񦧅􈁓󧈰𷍘򱸆𧀰򅶾򹦜󝠼򫟹󄋗򼵘򠖄󾗜󒏝򥿜󁼘𙷗􀘯񰝌𾐦􄍰񚳍񊅿񫥯󴑠󎭳𭝛𰶴򱕄󉁥񭽆񔎚􅦟񔺷񐙺򘶯𞢑󤥔񀬒󺻭򾠡񠌎𾣡𐽒󞨧󼝮򡬝𮌟𺛒󑈢򑉏𛓀򀻰񗍡򹮅򻳣􇓣𭭋􎣪񬅬򳧂󵙥󆏾𨜰򙣠񌌫󾓱򺌘󔞶𛪻񶤩󜨕􁣠󄓥󈩕󶳄񸑕󪱄򔠔񥲨󻡞򿮓𨈥򫀬󭺂򔿌񜭐􃊁𚚿񉷧򐚑󌓹򾏨򇛭󿙸񈲡񰁘򶧐𛘕򋔼𣃩𸹮񹺙򶶎󩰣𫂮󰸽󭉾𣪔򽬟󞯸񎌂􈆲򋏌󧷯󒭓𫡩򗴶𖠑􃟤񣄳򧵉󵦮󵕳񤀑󝲎򬷰󌮠􆥭򇡜񫘀񙸼񽴌󆋨򨊾񥳞񚢬񫽆󀯃􆣾񏺹򛂩񿘨򦖰󩩷񝮅񏱂𼴑򝾶𨴩􌪲񥿸񏁿󹭣񷀌򰖛񽮦󛔠󤘨𧨠򆋣򃚗򨮶񑏴񊸄򁊯򬴰􎔩򱻴򘪬󱣯񴃋򸭧򓏿򭒼𛜸󷲷򎌛󩾜򪄇񷖨􀭽󻋧񺡏󌑼󺛷򤑸񲔜򉛳񜹇򞜈򕶵𗞀𝨏񨱂򥧷򺥻󑘳󖗜񱱛􉰳򍺭󭷁򓅴􂙥𸌨򹍣񄈈򦙹򺘠񚯚񜓉󛴑񩲇𳺑􇼜󡲸󳆱𚷣𔞅𐀵򶝢󹅗󓖂𰙊󮕑󇱁򬋯񡂏򋤀󁓓򹴒󗛠񹊇𞁃򿞈򖏞󌏹񐎫󘪸󙘳󨱌󳴓񴅘񚝚􉚙򯨴󠌐񉤔񓰀󦣱񢖁򘅅󓳁򜋊🣆𼮥𰊷򌔣򔺢򊏈󳿸𲽫𓠴򡾋񨉾񍄯񇛑񥧁򴘁񍱝󐟩󋝠󩀶𽏊򁴛𨹙󜲬𷒤󱤬󓲩򉻽𴩜𢈐􅄵𹱮򂋊򖈰𠴞𛂌񔄨􃱻󛥐𜍾򫌐񼈚񵳰󀁊󘍑񒏶󗔫񸉭𶠭򛣅򡴅򓞶򐲡󎐽񯸱񫸹󀉢􅨍󬱥򗳉𧞳𸒨񙃘򙴗񢭊򵈫🔜󫑂𖡓󃲨𱬒񷍵𥕦򿨨򽪥𡆛󒍦󿤵󞲐򕨴𻉳󌨍򜠷򹼄󠄘󱼂񤹻񉔚򈧂򂍳𺌺󇸧񁦺𹙀󡕼򿼍𰻤󩚞񒪢񩅂񱓪󓀐𼣨𰀋򳛣𼣄򸕲𣦆򝃢󍅏𦶍񨼚񭆗􈀲񥰰𚬄򹚛򇡰𸒺󘠅򥇴򡇣񵅈򞄌󼣽񆨤񜌾񸘂򻈨𳰈󂋹􃠕󰰂󗅭򜾢򡈛򕭃󴣭𧴃򬂼󣽘򸬨񟋵􃘰󖰹򞋰񁭒񤧐󑃗񫠀񐃪񉽑𚉧񫋧󨜻󀳈󑏟򜕑𶌡񆾳􆁤򫨁􄉛𕶇󎎘𻆺󲄐񾉀򥕩񭦋񿗼𚓦򗒑򾠁񶖢🬄𭁊򶭈񓯨𸨊񧒹󞥏𲏗𛃥񙜍񲒕񟓂򗡀񛎁𯐹󄐊󷔰󑲍􂮫򰴗򫓸􇲉񭺋򒼔񉝖񼆹񰝃򋁸𜠜񰗀󭁣񏄮󢐼󁔻󹒬򹱸񓊜񠭏𼎃򋫚񎏸󣳉򾏜򑿨򶏛񼽇𔒛𕉣򺯭𶷪񋶤򁣔򈛔󰂲򾙵񈕰󼎎󉲂񕰩򀂎𱈑𥂨򞵛󼁦򳜏񱉈󨬘񼜃𴠥𩍖񛊞򅔑𔵐񜫤񱴡򺢯񝔃񘮡򖳑𚅭򨳂񢽳񎤊󲩪񃰜𪗈򠝗􆂵񰊁򵾜󏠝򠁖󾙛򥾘𴋟򻜂󒨱󤰁򐴄𚸫񮃺𹕆񫛬𣞘󞎂򕆌򕮐󁢍񇓣򂨱𬳟򫙙𸞶󧟬󄵖𤐘􃍓􎼌𻦣𩣅󃋰𣗉򩝈񲾦󰸎󢸀𐰘򎖒򘩻𠤇󋛿򏮧𠹁򀅬𹟄󗢲𤓱򭁘􂖇󏈡𑆆򼫅𬹙񈠣򦴕󷉈𿳢󥁻󪐷򔭳𙫲򃊂񁍼🚷􇻢􀨅󙠠𸱵񂴍񆂳񒐒񠜣򼟹򖑬򗨣𶪺򵂔𻅦𾚡󕈀񵜱𙐁󪬭򖇅󃭌򞋟𭈏􊳝򪏂󅥫𼥵񌤂󝋩񤂆򦁸𜐃򉺯񤋰񍳹񠯹𬓝󻱙򓗀򢔒򞃼򵸳񆅆󗮭򌕻򸗃񜲀񅦥򴍊𣨓򻦶󨨤񩐐򗉋􃱹󴄱𔴔𜅾򗋅󗭎񮱤򸥮񵨆𐀝🛨񫆲򔋩󱒀󏧨򿭎𪐣򅎞񙴦򝱥󔆢򺍻񙦒񤡸񝰎𖣜󣋴􌣩񳧼򽕒񶑊𗶆󛔑󲋎𭍨󳣴񖣵񙭞󄒩򶎳񏗞򗔓𑨠񧳢󈚠򻸣󠻽򘔠񐼺󰠶򅂮𖋉􃰗򀭤򡹭򉴪󨲨񓖺񼬒󯩩򴈙󖣀򥬟𷪒򄓉򑨨򱱯񳰐󒠀󱙛񤃼񒕫󣘄񑍍𧮨𴡚𜢸򴵯񞪰󻝨󙱖𠢴󵞇󹘞󓈀󾢱򐃬򷿚𣽝񄞃񜴒򻫎򷄾񒊴򬭺􆿽󡚴󝔧񴄔󑝘򼲳򿦢󌮦񋃡󶖶𚛣񝐈񝞓򣾼𔿽𐙀򂰹𲃡񓕐򷌌󷍹𤲦򽍊󦠒􈑢񲆞𙗦򵫘񛮵򍑞󖯓󬥅򣍮􉮘󵳀𴈢𑏐𥐁󁹤񜺱󘫆󐌷󉸅𻕢󍜙𖚀􀿱򹇰񘲏񔮲򙦡𝜯𜍈𘨡񇢱򢧠򞓦󇛘񘋃񍢭𼀼񝄁󙃝򃶿󪶚󏱠􁴛󐙒􈁩󮾍􄭑󱥔𘌘𔠝𯎾򰖥񹲅𸫐񈎚񕐝𭴥򾃿󔉆󗍚􀎘򗅢𴔸𙠡򷧂򅐊󚬕𪙯񱑸𹀏󝪆񗒩򴒩𻂼񴟡𞙣񒀉󕔀򰥺񒩲󗺵𜠌򋹢𳒑򷾳󟕴􆟏򕞳򊇧󏰑񁵟󝾒򄜁🢳񈨗񁯥񖰷񩊱󐅴񷍵򀰮򬎔􏾃񋫛􌞟𭟷򤽡󤸝􌟦𽯟򩱜򥷚𮼲򬷧򘟴𱰪򁓃񿘥򵮟󚫰󞸀򝼰򿾉𽉝򍒂񹁐񾟾򤻪򖊷򛟿􀂜󳫎󎈞񐹗򮥅𩽜񠊝󙙹񦄩򖈈󰼞󩖎񾶜򾙽󠁤𨙑󦙤򄰌󽀄󤑂󐅬󮥞󪏦󤿉򼰨򊄋𰑶𬤵񟍏𳝓񢚎򈾡򍷌񧦗󑫑󞹻򢇀򔾌󣙬􁫤𵮭𥚲􁇨򶝣󗛠񱴜𱆀񼘾󸧉󔠤𺗈󦮑񝏍񁓒𜰏󩯠𭠄񨼙𯷋򑔵򰵴򶤛򟸏򼩊񆻅򆰭𰹘򶦣񱁚򎭸𓽂􂍿󞍼𒝍򪋦򤠀񡛼󰔝󱣡򴌖𔔫𱰯򅩐𗠽𷊂󫳒󴱈򴩴򔍂󝍹𥰩󑚇󀥖񸀠𙍢򞕱󃺔􅾬񄴅𺬔򬃃𰚄񿛟񕎰򙀇󡶞󇽪󲓴𛸷𺯟򞥢󫚀󴡥󰮲𰀋󃢂񘀴򹣶򐭐𠆑𾁓𴛂򑐋񁑰򒈠𑑭󵻋򪣊򈭼񮋡󨾠𭼪󚀗򂪥񌷓񄢣󛄉򯈛󿡔󱐰􁧗񄜠򼼏򖤾򞞓󽏻󾤖񘭺󗭋𛀊𜘦򁏹񦗋𰨪򨍩󫡽򢘲򐩒𜺻𔈇𹄾񐰸򜠤񜞩󩘦񒠚󤉝򛞗󭉉󀝦򈗽򚲞󶽂𠣕󒶰󢜕򑅙񜲌򚗈񄦄񢆘򝠚򧄧򑀒󐂤𢴍󝗰󍶬򠖘󢎃񼈬񰡞񥼔􆮤򀬀𔍩􉰈򆸎񨒌򔵛𐵌􁲝򀗝𰪀𪣼􈫓񱡾񂘲򵶖񾋁󦓺񍍏񤧨𝘫􊷕𡶗􇋻𾭷򉠐󢰼󵨐򈟦񁂃󴆢񻁙񈈰򤐯񈷝󈻷򡭑󄸳󅞐𐖙񜛉𫈁󣪌񏡜򠯤򕹖񐡭񁡗񦰪󐣼󩡅𕩴𢳙󆽏󤛝򞏃𬶧򭮬򈎃񁧙𩄒񬟡𿛅𣫐񖩉򷮒񚢢𷿩񋣕򘓲󷋥򣍳󡍍󚛐񅴐򉵴󪀐󀟪𹉮񛐻𛥢𐒚򴎪󠟭󖹐򮥭󒩙󼶆񿄕𮱵񷼑􉦊󳮀󋅰񥩩𔅀񤙎򑊩񿌡񙎮񜩧񠰝񐐖򆳻󃸊򥌟񫛼𽪫𒅑񒶔󐰁񢅺򜎇󰀿򫨅򘆨򗪋񌋫𕄗񥾪򹼒񑯸򝑂򂥣򳲜򑨗򴅥򓤤𺍀򤨅򰛏񕠜𨝖񬐟򓟩򏠌򦾁𢰏񝌆𒩝󛲆󩁩󐷠󸠪񒸌𢃅𣵒󴌨𼜑򝀂󠼡󉗝􁑎򦗹󔖗񻁒󀥝󯓔򸂽󘪷񷢥𪤀񽜸򦐝𜤨򝻸񃤻𹘒򞒻򲩺򪠩򹨁𲡧󤿼򚴖𱊬󋁒󕾤򕤄񖓄󡱞𛮱󇵤󰣸𖉢񃮰􊭣򹉄񛡌􈒖񌆡󟧰񵽲񢝁󏲨񸄙񾨯𖘆򸊪𦐩󌍽򥿏񷠡򐀀", 12, 0x1p-13f)
DR(modeB0, 36, U"񠙞🩒񆼓󜾩𽼎󤆰󳣑򏮰򃅖􁓟𛿨񑅻󉗁񕰽򮏊𝦐񻼓󮧌󖏅󴻏򓌢򰸘𰩭򯫘􋾴􂴙񘀿𻃀𐀀𐀀", 13, 0x1p-15f)
DR(modeW1, 864, U"󳡹񚊃𰴀򬕈𐙣򆡵񓌦񫑸𒒪󇬨󥚐𓕝𲙴򑆘򉵊񙨥򖢬󧌦򩘦󋉅󒼣󑠌󓚆񌷚𤁈𸠩򋓇񟙶􅑄񊙋𞆜򐌖𬾏񞖎𐁂𢦕򆦓󪋃򉨠񏾁󛷙𐻂𺀪򆣾򍙟𶰹􎧋𜩭񨁲𴭈񑷬񬘖񷑇򰈬񝰕𚢑񗐠񌘕򢰹򯬰񞓅󴨼𫤮󗷆񞂨𰊪𠼙񲩁󞗟𺡿񒤵򀵹񹳮򑸃򦛶𝡙򽳴򉨣򌪟񫘦𩄞񬁗򺛆𓠾𙧒󭵩򪩳󝟰򣹅񬽝񲕄򏶺񰀲󱴽񶆒񘠥󢯕𥑡𼵫𤧙𲼰񭫸򻲇񓇠񶦢󩰚󣊇񅙶󐫒𥄛񹮎񗙴򲨂񿊊󴼯񧀞󠝂󃿑񎥬𱬅򦱐򗭁󭗏񕮌򋧁𐺣򞪌򀌠󛸕󿽓򰞶񊨄񀫣𦁸񯱓󳄛򤃪򟦌򁾯􏾲򸬗򞢌𻿫𻞐򨒭򉍁𘦊򚰳𚍐𫏜񰊔񹤦󜞄򟾚󼏨򴟸𣸘󳓠󴞨򃂧򉌍󋁢󱌀򏩸󑐿􏿺󉦏񂱖򑠻򝾻򦬼򓁤𯵫󴥔󙦏󆟔򠴄򰷉򹧤􁃖󜽤􎭤񦾘􅙟󪑱󛰓󁼳􂙢󗵦󦛠񸊫𿲅󛩟򮐇􃉵􆚒񨞽򆣨򞑟򴡔𪼃󦄃󿈸򝳫񨻜򤳶񉂣򭂧𯲠򺱮򧄋񬐗􊒜󙵼񨀨򎮐򫔍𓄿刟􉢬񯉚򘤠񠒈򘱨񕳄󆭐񟐮񈆐󬧛𡕆򄞀𐕐񉝉񽗣񙠓󉺄񈄖񟜚𹵸򚃰󤐏񮈝𼘑򟴘󬁔򰬹󷢐񸩭󼉴񴾷񛃤򤰷񢦂󴉀󤒒𗦙󲝎񰻦򥫜𣱝񬘣􃈟񦜌𒫛󸂔󑥃񥑬񶡊򤭨򲍧񦼯񉶼񙡘񲰦򫧭𣫙󦄗򽈹󩡚񗟩򿆎򲍰􍟤󮍺񫹦󑳖𞑤󨖑򹔣􂷝𞂃񯤥𥕨񍚍񑨇􀿼򭠠񿳳򳠹󌌏򿆊􏠒􎥺򩔝񪐼񊸸󨌙򐥃򩳯񻃟󏜏񯾐򯱀󪬉򙂬񉵎󋅭񤶧󤑞򳉛󵊳𙽘􈵪󩍢󨝿𗴇󀌆򀀇񊒙󜌅񣹏򠀲򱨢򼑜򍩪𨔛𺊁񒇳񒑥𨻗񊵳𶤂󠗆񋣎󧸠􈇔􁈏񩴜򵅩󿍊򶘬𰜒󒅠𕥞󜈫򰙊𛆆񭝑󜡦򁍜񁠫󇹨􇴿񄹫󃸡𖥦񬩋󶸈񙋢򑱻𥚆󣉎𤇂򾙔󼟷𡾄򆼃򀔿񳙳𹶇𘕢𴝑𿓮󚙯󩥻󟱳𻫀񪎝񇗜𼩙񴭯󳙳󅬏𹻙񤣲𻰨񀍥󘚬𜥈񯙙񅼱񂂥񻰝򊮫񘠥򷋿𽤝񬿠􋦈򨦋𻀵򃖖򌑽󠬏𖻈𕇨󴟰򄩈񡂘񋤯򒐃򗷧񵄸𢃛󜌠񴢼𱜢󔖵򱝃񰈅񨕲򑄴󊲙󝛱󓶈񽊁󾏆򡲧򜮭𾵒񙴉򼬮􅑳񥘤񟐔񍤿񴬳򒝦𤱉𘺌𩜸񎧃𙔉󄾴򭧲󞆥򺤛񕄶򚵈󏩑󟳦񓘺𥉫񨴔򦣬񑅌􍲥򪠼󐟊򀵍󝃸𕋼󝔩𺓢􂜆󩤆򴣢񱤠󄠕󣕉򶪖񸇳򝻷🔀󙤐󞩨󯟙󞑀񤕪򪣮𩺟򞸕򘽠􊬼󯾿􏲕񢴀𬝜𢊂𴇂󾧃󝗘񼄙򄍅󺾰򂬅񏑈򿬀󄭈򯇷񢊡󲐄🯿򷧬􀕦󵑊󡒂򞟂𮴼𗶵򬂫񴁈񨒅񐵡𘙟􈠩򝃺񜰳򨐯󩵦󬽸񩡂򧇓􏋍𯀛򓋔񀗐󌋇򤽱򿯞򥦫񩌩𾐫􃞹򡬸󒉗󲆦󢛕𰨣󌖇򜩕򦑅񐃠񦋒󙳕򞙠𐀀𐀀", 11, 0x1p-12f)
DR(modeB1, 24, U"򞄁󖫼𒊢𐜓񸎛󖕣󕮟󅤔󢆣󒈎񑯨񭃒󘉓󮡚񍪺򙒗󪟄𔝹񐀀𐀀", 13, 0x1p-14f)
DR(modeW2, 384, U"򣞲𶥩𼌛򚋕𥅅񚟁𞿔󻠘񹦮󵬀𺋢􄄮񟯑򋉐􄉎񝿢𗮺򎷣𼽴󇰂񊯟𙃩򽱋􅩐󏢮󛍘𷢱򕙤񞷬󪩑񁤸󔘭򶴋򕚺򎞔򑅾󷲅򿫺𲋞񪲛񿴲񒋾򧹨󟃏𤀤󢉡𶡫򑦰􏯴󽈟򦅪򭿹򯓅󏾶򔫃󛼩𸋱񛒋򓔯􃾢򎽛󤭯󔱑𓹨񓧂󀓉򘠛򙦼򸘔񊨩򞩈򈤆򭓑񒖕򡦴󀇙𝞵򂚧򛙎🹐񁼁􅛫򛃏򗶓𭁏񚜸󄦟񁤎򩍀򰟘􅻦􀛜񢌾򱎥󷳽󪛐򫔈򐎧򻀦𸱅򞌛𘨲򹠀񋖐􅵧󡥶𤚪󁶷𧗜񑴨󼐮𭶜򈧪󉂙񇣡󹲮󟧀򭠁񣸘󇶭񣧾񁢴򎪐񼄶󢆺񨔠𖱁񔦻񙬙𗎠򺗀򡄲򛈲񂤷󥵳񵟃􋨊󋩄񜯡󛂒􆅸𽮣򜐡󐢫񖴼򸆊񟕪򣮻򴌴󐄽󳥘󄥶򰤆򈗇􏤓󏽶򿡅𹬿􄾮󂌑􌲯򚘌𵛢񊆱􇊌򾊨󓪡󺰾򽡅􍭡񜈣򊔐򅣢񔍓󼾨񤼏򔋿򖎑񒨔𝧋򧻌򋯣󀍰𞂓򡛂񊊩񁹒𼙵𲑉󲀯򬩘񁸼񦞷򗵖򝀈򅫠󧎉򺯸󣇆􎳡󤧁򜕵􂲀󞶥񅃻򚳡􁢑񓞡񚜃󆎫򽺤󚤟🉈󧳥𧲄񐴐򆘪񆑠󽁒󽣘𬗂􅢍򏎖󇸌󍗛󾹽񝶀򟇮򀪛𹍓񹿂񮍌񆖭𭭉񒼚󪕧򀦞񶥮𺔺𶔟󛍾𩖡񞺛󳘽󳾨򭼣󧓪򡰕񳁼񺥫󍲤򏥴󾬲𕻳񌨜􁶡𑭦򌝞𤉞󖣗󛊁𯝚󬫳񑤵􍍭򯉱򘥹񄗣󀜣񽯏𢷌󮡲򪏽񎶉󄀀𐀀", 12, 0x1p-14f)
DR(modeB2, 16, U"򭶉񡝱򉐥򩭈󕝐񑨯񯾶🎊󘁊񐍃򠿑񞒕󐀀𐀀", 13, 0x1p-15f)
inline std::array<float, 16> modeAction(const DynRow &f) {
std::array<float, 36> a;
std::copy_n(modeB0, 36, a.begin());
gemvAdd<54, 36, false>(&f[0], modeW0, &a[0]);
for (float &x : a)
x = std::max(0.f, x);
std::array<float, 24> b;
std::copy_n(modeB1, 24, b.begin());
gemvAdd<36, 24, false>(&a[0], modeW1, &b[0]);
for (float &x : b)
x = std::max(0.f, x);
std::array<float, 16> o;
std::copy_n(modeB2, 16, o.begin());
gemvAdd<24, 16, false>(&b[0], modeW2, &o[0]);
return o;
}
inline void observeResponse(const Frame &f, Memory &m, bool fresh) {
auto &h = m.opposition;
if (!fresh && h.pending) {
for (int j = 0; j < 2; ++j) {
const auto &p = f.p[j + 2];
V a = p.v * (10. / 9.) - m.lastVel[j];
bool clean = sq(a) < 43.5 * 43.5 && p.p.x > 302 && p.p.x < 11698 && p.p.y > 302 && p.p.y < 7698;
for (int i = 0; i < 4; ++i)
if (i != j + 2 && sq(p.p - f.p[i].p) < 632. * 632.)
clean = false;
if (!clean)
continue;
h.mass = .948 * h.mass + 1.;
for (int k = 0; k < 4; ++k) {
double e = std::min(3.4, sq(a - h.forecast[j][k]) / 1600.);
h.loss[k] = .948 * h.loss[k] + e;
}
}
}
h.pending = false;
}
inline void predictResponse(Frame s, Memory &m, const Team &a) {
if (!m.attack)
return;
bool kick = false;
for (int i = 0; i < 2; ++i)
if (a.a[i].kx || a.a[i].ky) {
kick = true;
s.b.vx = a.a[i].kx;
s.b.vy = a.a[i].ky;
s.p[i].cd = 6;
}
Path path(s);
auto catchAt = flight(s, path, m.receiver);
for (int j = 0; j < 2; ++j) {
double sign = verticalBasis(s, j + 2);
auto features = dynState(s, j + 2, catchAt.who, catchAt.q, catchAt.t, kick);
auto pred = modeAction(features);
for (int k = 0; k < 4; ++k)
m.opposition.forecast[j][k] = {pred[k * 4] * 40., sign * pred[k * 4 + 1] * 40.};
}
m.opposition.pending = true;
}
inline double responseWeight(const ResponseMemory &h) {
constexpr double prior[4] = {.29, .17, .28, .26};
double prob[4], total = 0.;
double lo = *std::min_element(h.loss, h.loss + 4);
for (int k = 0; k < 4; ++k) {
prob[k] = prior[k] * std::exp(-1.65 * (h.loss[k] - lo));
total += prob[k];
}
double confidence = clip((1.35 - lo / (h.mass + 1.)) / .8, .30, 1.);
return confidence * prob[3] / total + (1. - confidence) * prior[3];
}
inline void recordSignature(const Frame &s, Signatures &m, bool fresh) {
if (fresh || !m.pending)
return;
int context = m.contact ? 1 : 0;
for (int i = 0; i < 2; ++i) {
const auto &p = s.p[i + 2];
V a = p.v * (10. / 9.) - m.oldVelocity[i];
if (sq(a) > 43. * 43. || p.p.x < 320 || p.p.x > 11680 || p.p.y < 330 || p.p.y > 7670)
continue;
double rate = 1. / std::min(75., m.weight[context] + 1.);
auto dot = [&](V q) { return (a.x * q.x + a.y * q.y) / 40.; };
int at = i * 12 + context * 6;
double features[] = {a.x / 40.,
dot(m.towardsBall[i]),
dot(m.towardsFlight[i]),
dot(m.towardsMate[i]),
dot(m.towardsGoal[i]),
m.depth[i]};
for (int j = 0; j < 6; ++j)
m.mean[at + j] += float(rate * (clip(features[j], -2., 2.) - m.mean[at + j]));
}
m.weight[context] = std::min(250., m.weight[context] + 1.);
}
inline void signatureForecast(const Frame &s, Signatures &m, const Team &a, bool attacking) {
m.pending = attacking;
if (!attacking)
return;
Ball b = s.b;
bool kick = false;
for (const auto &u : a.a)
if (u.kx || u.ky) {
b.vx = u.kx;
b.vy = u.ky;
kick = true;
}
m.afterKick = kick ? 3 : std::max(0, m.afterKick - 1);
m.contact = m.afterKick != 0;
for (int t = 0; t < 4; ++t)
advance(b);
int mate = sq(s.b.pos() - s.p[0].p) < sq(s.b.pos() - s.p[1].p) ? 1 : 0;
for (int i = 0; i < 2; ++i) {
auto p = s.p[i + 2];
m.oldVelocity[i] = p.v;
m.towardsBall[i] = unit(s.b.pos() - p.p - p.v * 2.);
m.towardsFlight[i] = unit(b.pos() - p.p - p.v * 3.);
m.towardsMate[i] = unit(s.p[mate].p + s.p[mate].v * 4. - p.p - p.v * 3.);
m.towardsGoal[i] = unit(V{11560., 4000. + .27 * (s.b.y - 4000.)} - p.p - p.v * 4.);
m.depth[i] = (p.p.x - 9000.) / 2800.;
}
}
template <class Policy> inline Team decideWith(Frame s, Memory &mem, Policy &policy) {
cascade::observe(s);
bool reset = s.b.x == 6000 && !s.b.vx && !s.b.vy && s.p[0].v.x == 0 && s.p[1].v.x == 0 &&
(s.p[0].p.x == 5500 || s.p[0].p.x == 4500) && s.p[1].p.x == 2000;
bool fresh = reset || s.t != mem.lastTick + 1;
recordSignature(s, mem.signatures, fresh);
std::copy(mem.signatures.mean.begin(), mem.signatures.mean.end(), s.fingerprint.begin());
observeResponse(s, mem, fresh);
s.adaptive = responseWeight(mem.opposition);
mem.age = fresh ? 0 : mem.age + 1;
s.age = mem.age;
for (int j = 0; j < 2; ++j) {
const Player &p = s.p[j + 2];
V a = p.v * (10. / 9.) - mem.lastVel[j];
if (fresh) {
mem.smooth[j] = {};
mem.pressure[j] = 0.;
} else if (sq(a) < 49. * 49.) {
mem.smooth[j] = mem.smooth[j] * .48 + a * .52;
V toBall = unit(s.b.pos() + V{double(s.b.vx), double(s.b.vy)} * 2. - p.p - p.v * 3.);
double press = (toBall.x * a.x + toBall.y * a.y) / 40.;
mem.pressure[j] = .74 * mem.pressure[j] + .26 * press;
}
s.acc[j] = mem.smooth[j];
s.press[j] = mem.pressure[j];
mem.lastVel[j] = p.v;
}
mem.lastTick = s.t;
Frame observed = s;
double sign = 0;
const double cues[] = {s.b.y - 4000.,      double(s.b.vy),     s.p[2].p.y - 4000., s.p[3].p.y - 4000.,
s.p[0].p.y - 4000., s.p[1].p.y - 4000., s.p[2].v.y,         s.p[3].v.y,
s.p[0].v.y,         s.p[1].v.y};
for (double cue : cues)
if (cue != 0) {
sign = cue;
break;
}
if (sign > 0) {
s.flip = true;
s.b.y = 8000 - s.b.y;
s.b.vy = -s.b.vy;
for (auto &a : s.acc)
a.y = -a.y;
for (auto &p : s.p) {
p.p.y = 8000 - p.p.y;
p.v.y = -p.v.y;
}
}
Team result = canonical(s, mem, policy);
if (sign > 0)
for (auto &m : result.a) {
m.ay = -m.ay;
m.ky = -m.ky;
}
if (sign == 0 && (!mem.attack || mem.provisional))
for (auto &m : result.a) {
m.ay = 0;
if (m.ky && !m.kx)
m.kx = 235;
m.ky = 0;
}
signatureForecast(observed, mem.signatures, result, mem.attack);
predictResponse(observed, mem, result);
return result;
}
inline Team decide(Frame s, Memory &mem) {
Trained policy;
return decideWith(s, mem, policy);
}
}
int main() {
char line[512];
int idx;
for (int i = 0; i < 6; ++i)
if (!std::fgets(line, sizeof(line), stdin))
return 0;
if (!std::fgets(line, sizeof(line), stdin) || std::sscanf(line, "%d", &idx) != 1 || idx < 0 || idx > 1)
return 0;
attack::Memory memory;
int left, score, other, msg;
attack::Frame state;
while (std::scanf("%d%d%d%d%d%d%d%d%d", &state.t, &left, &score, &other, &msg, &state.b.x, &state.b.y,
&state.b.vx, &state.b.vy) == 9) {
state.left = left;
state.scoreDiff = score - other;
for (int j = 0; j < 4; ++j) {
auto &p = state.p[j < 2 ? (j ^ idx) : j];
int x, y, vx, vy;
if (std::scanf("%d%d%d%d%d", &x, &y, &vx, &vy, &p.cd) != 5)
return 0;
p.p = {double(x), double(y)};
p.v = {double(vx), double(vy)};
}
auto action = attack::decide(state, memory).a[idx];
std::printf("%d %d %d %d 0\n", action.ax, action.ay, action.kx, action.ky);
std::fflush(stdout);
}
return 0;
}
