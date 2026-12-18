// chk14node v14 (2026-12-18, from v13): "HROW y" (nodelp v22): TheLarkInn's hub-proved 873472d9c326 (verified
// 2026-12-15): for any 14 all-zero rectangles covering every zero, 1441300 + 1275 D <= 2100 W + 5162 H4 + 946 H5 + 2074 H6
// (D = cells of positive even multiplicity, Hk = points, i.e. rows of the 25 x 30 table, with a cell of multiplicity >= k).
// y >= 0 is the multiplier of that row divided by 1000, in 1e-6 units, so y times an integer coefficient is in 1e-9 units.
// Each POINT pattern's bracket gets + y (5162 [w >= 3] + 946 [w >= 4] + 2074 [w >= 5] - 1275 even), with w its largest
// heavy part (multiplicity w + 1) and even = ones + heavy parts of odd weight (each cell lies at exactly one point), and
// the bound gets + y (2100 W - 1441300). Valid because that row's slack is >= 0 for every cover the certificate covers.
// Accepted only for K = 14, q = 5 and an exact W (COUNTS pins all K rectangles, or a one-area window). Without HROW: v13.
// v12 (2026-12-14; v11 kept as chk14node_v11.cpp): nodelp v21's two optional additions.
// chk14node v13 (2026-12-15, from v12): the EVENMIN limit follows TheLarkInn's hub-proved 873472d9c326 (D >= 21 and
// W % 2 == D % 2, for any 14 rectangles covering every zero): k <= 22 when the total area W is fixed by the certificate and
// even, k <= 21 otherwise (was k <= 20 from 8585aff928e8). Nothing else changed.
// "EVENMIN k y0 y1" (premise from outside: at least k cells of positive even multiplicity, TheLarkInn's 8585aff928e8,
// verdict pending): y0, y1 >= 0 required; each pattern's bracket gets + y_s (ones + number of heavy parts of odd weight)
// (the even cells at that point / line; each cell is counted at exactly one point and one line), and the bound gets
// - k (y0 + y1): valid because sum over points (and over lines) of the even cells is >= k.
// "LINK n" (only with MCELL): lines "y c_1..c_n": link values per tag. In the marked classes the bracket designates one
// heavy part of weight >= 3 (the marked cell) and that part's tag value becomes (charge term + y_link(tag), points;
// - y_link, lines); the checker takes the best designation and the best tag for it, so the bound covers the true
// cover, whose marked cell has the same tag at the marked point and at the marked line (the link sums cancel).
// The checker accepts k <= 20 only, and only for K = 14 (the premise), never a larger k from the certificate.
// Without EVENMIN and LINK: exactly v11.
// v11 (2026-12-14; v10 kept as chk14node_v10.cpp): "MCELL p l" (nodelp v20): the certificate covers only covers in which
// the zero cell (p, l) has multiplicity >= 4 (premise from outside: TheLarkInn's 8585aff928e8, verdict pending). Checked
// here: the node has NO fixed rectangles, p is a point, l a line, p not on l, and the automorphism group (built and checked
// here) maps (p, l) onto every one of the 600 zero cells, so with nothing fixed any cell of multiplicity >= 4 can be moved
// to (p, l) without changing the shape counts. Then point p and line l are their own classes (size 1), each allowed only
// profiles with excess >= 3, and their per-profile maximum runs only over patterns with a heavy cell of weight >= 3
// (multiplicity >= 4). If the marked class then has no pattern at all, the node is CLOSED by structure. Without MCELL:
// exactly v10.
// v10 (2026-12-12; v9 kept as chk14node_v9.cpp): "ONES2 k" lines "i j y" (nodelp v18): the ones row per shape pair.
// For each profile and pattern with `ones` cells covered twice, the ones term becomes osg * ones * mu + G(ones), where
// G(k) = the best split of k ones into pairs i <= j present in the profile, each pair capped by
// pairs_ij(cfg) * M_other(i, j) (M = largest overlap of two distinct rectangles of those shapes, on the opposite shore,
// computed here from the board), value osg * y_ij per unit; a pattern whose ones exceed the total cap is impossible in
// a cover (taken with distinct rectangles) and is skipped. Without an ONES2 block: exactly v9.
// v9 (2026-12-12; built on v6, which it equals on certificates without CRANGE; v7 and v8 were trials): BOXES.
// "CRANGE n lo.. hi.." = the certificate covers every shape-count vector x with lo <= x <= hi (and the case windows).
// Local caps use hi. "PAIRSB k" lines "s i j v z": pair rows with the McCormick bound of the pair count
// (i < j, v = 0: hi_j x_i + lo_i x_j - lo_i hi_j; v = 1: lo_j x_i + hi_i x_j - hi_i lo_j; i = j, v = 0:
// ((lo + hi - 1) x - lo hi)/2), valid for integers in the box. The shape-count part is maximised EXACTLY over the
// INTEGER vectors of the box (dynamic programme over shapes: count, area, area-cap count), which bounds every cover.
// v6 (2026-12-12; v5 kept as chk14node_v5.cpp): the degree-3 term per THIRD SHAPE (a pair meeting at a position of
// degree 3 counts only if the third rectangle's shape k is saturated: no rectangle of shape k contains v and S(v, w));
// facts per shape (pair) shared by all certificates, with the automorphism group x -> Ax + b built and checked here
// (each map a bijection of points sending every line to a line; transitive on points and lines): M from orbit
// representatives, 1- or 2-rectangle profiles decided at point 0 / line 0.
// v5 (2026-12-12; v4 kept as chk14node_v4.cpp): coolman-377's two further cuts (discussioncomment-20341647), with
// every premise recomputed here from the case's own maximal rectangles:
//  * degree rule (always applied; sound): a point / line profile with at most 2 rectangles is kept only if distinct
//    maximal rectangles of exactly those shapes cover all zeros of some point / line of the board;
//  * an optional "PAIRS k" block, lines "s i j z" (z >= 0, 1e-6 units; only with COUNTS): adds z * (M N - sum_v
//    a(cfg_v)) >= 0 with a(cfg) = pairs_ij(cfg) (1 + (M - 1) [cnt = 3] [shore saturated]); M (largest overlap of two
//    distinct case rectangles of shapes i, j on that shore), N (from COUNTS) and saturation are computed here.
// v4 (2026-12-12; v3 kept as chk14node_v3.cpp): with COUNTS, local count caps (coolman-377's suggestion,
// discussioncomment-20341647): a point or line may only take a profile whose count of each shape is at most the pinned
// global count; profiles over the cap are dropped before the per-profile maxima. Without COUNTS: identical to v3.
// v3 (2026-12-12, item 5: any order q; v2 kept as chk14node_v2.cpp): run argument board=q (default 5) sets AG(2,q): the
// checker builds the board itself (q = 5: the fixed ROWS below; prime q: lines y = mx + b and x = c; q = 4: GF(4)),
// q^2 - 1 / q^2 - q zeros per point / line, need q(q^2 - K), the general-q frame in exact integers (maths/frame14
// "General q"), class packing q + 1 bins of q - 1. Every certificate must name the same board ("BOARD q" line; none
// means 5). With board=5 every formula is the v2 one.
// chk14node: exact multithreaded check of NODE certificates of the K-cover frame LP (L-meta-10025 project, 2026-12-10).
// Written separately from nodelp.cpp. It trusts only the numbers it is given (multipliers on the 1e-6 grid) and
// recomputes everything else from the matrix itself:
//   * all maximal all-zero rectangles (intersections of the 30 "points off line j" sets; expect 360,905) and their shapes;
//   * the case's shapes (area cap, or c2 - budget <= area <= c2, budget = a*cap + (K-a)*c2 - 600 - xmin with a = ahi)
//     and that the certificate lists exactly these;
//   * the per-line excess caps (linear route), the profiles of each side (as chk14);
//   * the node: each fixed rectangle must be a maximal all-zero rectangle; F_v, u_v, L, the classes of points / lines
//     with equal (F_v, u_v) and each class's allowed profiles (rules (i)-(iii), frame14-maths "Node LP");
//   * per profile the exact maximum, over every pattern (heavy cells with every feasible tag, cells covered twice), of
//       lam_s g(pattern) + sum_i cfg_i pay_s,i + (tag terms) + (ones term)
//     rounded UP to the 1e-9 grid; per class the max over its allowed profiles;
//   * the bound on the shape-count part with the fixed counts;
// and accepts the node as CLOSED iff  sum_c |c| base_c + xbound < 5 (25 - K) (lam_0 + lam_1).
// Sign conventions (frame14-maths "Node certificate"): points add -charge per tag and +mu per cell covered twice; lines
// add +charge and -mu. A STRUCT certificate has no multipliers: it is accepted only if the checker itself finds a
// fixed shape outside the case, too many fixed rectangles or area-cap pieces, or a class with no allowed profile.
// v2 (2026-12-12, 7b classes; v1 kept as chk14node_v1.cpp): an optional "COUNTS n c1..cn" line pins the shape counts (the
// certificate then covers only the covers of the case with exactly these counts). The checker accepts COUNTS only if
// they fit the case: n = number of shapes, sum = K, total area in [600+xmin, 600+xmax], area-cap count in [alo, ahi];
// a count below the node's fixed count closes it by structure; the shape-count part is then the exact value at c
// instead of the small LP's maximum. Without COUNTS: identical to v1.
// usage: chk14node CERTFILE CORESFILE      (cores file re-read for every certificate; below-normal priority)
#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef long long ll; typedef __int128 LL;
static const unsigned ROWS[25] = {34636833u, 35719234u, 37884036u, 42213640u, 50872848u, 69345793u, 71581730u, 76022852u, 83921032u, 68227344u,
    138938625u, 142643714u, 151068708u, 135413832u, 136578192u, 276906113u, 285345026u, 269748740u, 271061032u, 272670800u,
    553914433u, 538452098u, 539017476u, 541132296u, 545392688u};   // row i: bit j = 1 iff point i is on line j
static int Q = 5, Z[2] = {24, 20}, NV[2] = {25, 30}, NZT = 600; static unsigned ROWQ[25];
static unsigned coLine[30];   // points NOT on line j
static unsigned linesOff(unsigned pm) { unsigned lm = 0; for (int j = 0; j < NV[1]; j++) if ((coLine[j] & pm) == pm) lm |= 1u << j; return lm; }
static unsigned pointsOff(unsigned lm) { unsigned pm = (1u << NV[0]) - 1; for (int j = 0; j < NV[1]; j++) if (lm >> j & 1) pm &= coLine[j]; return pm; }
static string CORES;
static int readCores() { int hw = (int)thread::hardware_concurrency(), th = max(1, hw - 1);
    FILE* c = fopen(CORES.c_str(), "r"); if (c) { int v; if (fscanf(c, "%d", &v) == 1 && v >= 1) th = v; fclose(c); } return max(1, min(th, max(1, hw - 1))); }
// ---- class-packing minimum (as chk14: classes one at a time, each holds <= 4 cells)
static map<pair<vector<int>, int>, ll> MEMO; static mutex MEMOMU;
static ll packMin(const vector<int>& cnt, int k) {
    int cells = 0; for (int v = 1; v < (int)cnt.size(); v++) cells += cnt[v];
    if (cells == 0) return 0; if (cells > (Q - 1) * k) return LLONG_MAX;
    auto key = make_pair(cnt, k); auto it = MEMO.find(key); if (it != MEMO.end()) return it->second;
    int top = 0; for (int v = (int)cnt.size() - 1; v >= 1; v--) if (cnt[v]) { top = v; break; }
    ll best = LLONG_MAX; vector<int> take(cnt.size(), 0);
    function<void(int, int, int)> rec = [&](int v, int room, int sum) {
        if (v == 0) { vector<int> rest = cnt; for (size_t j = 0; j < cnt.size(); j++) rest[j] -= take[j];
            ll r = packMin(rest, k - 1); if (r != LLONG_MAX) best = min(best, r + (ll)sum * sum); return; }
        int avail = cnt[v] - take[v];
        for (int x = 0; x <= min(avail, room); x++) { take[v] += x; rec(v - 1, room - x, sum + x * v); take[v] -= x; }
    };
    take[top] = 1; rec((int)cnt.size() - 1, Q - 2, top); take[top] = 0;
    MEMO[key] = best; return best;
}
static void gRowGen(int E, ll q, ll m, LL& num, LL& den) {
    { LL a = Q, b = a * a - 1, S = a * a * b * b, T = S * q - a * b * b * m + a * E * E;   // general q (maths/frame14 "General q")
        num = a * T - a * a * a * a * E * E; den = a * a * a * b * b + 2 * a * a * a * b * E + T; } }
static void gRow(int E, ll q, ll m, LL& num, LL& den) { if (Q != 5) { gRowGen(E, q, m, num, den); return; }
    LL T = (LL)14400 * q - (LL)2880 * m + (LL)5 * E * E; num = 5 * T - (LL)625 * E * E; den = 72000 + (LL)6000 * E + T; }
static void gColGen(int F, ll q, LL& num, LL& den) {
    { LL a = Q, b = a * a - 1, c = a * a * (a - 1) * (a - 1) * (a + 1), T = c * q - ((a - 1) * (a - 1) * (a + 1) - 1) * F * F;
        num = a * a * b * b * T - a * a * (a + 1) * c * F * F; den = a * a * b * b * c + 2 * a * F * (a + 1) * b * c + (a + 1) * b * b * T; } }
static void gCol(int F, ll q, LL& num, LL& den) { if (Q != 5) { gColGen(F, q, num, den); return; }
    LL T = (LL)14400 * q - (LL)570 * F * F; num = 25 * T - (LL)3750 * F * F; den = 360000 + (LL)36000 * F + 6 * T; }
static long double Hfit(long double n, long double a, long double t) { return (n * t - a * a) / (n + 2 * a + t); }
static long double gRowPlain(long double E, long double q) { if (Q != 5) { long double a = Q, b = a * a - 1; return Hfit(a, a * E / b, q - E * E * (1 / (a * (a + 1)) - 1 / (a * b * b))); } return (2880 * q - 120 * E * E) / (2880 + 240 * E + 576 * q - 19 * E * E); }
static long double gColPlain(long double F, long double q) { if (Q != 5) { long double a = Q, b = a * a - 1, c = a * a * (a - 1) * (a - 1) * (a + 1); return Hfit(a * a / (a + 1), a * F / b, q - F * F * (1 / (a * a) - 1 / c)); } return (12000 * q - 600 * F * F) / (12000 + 1200 * F + 2880 * q - 114 * F * F); }
static LL ceilDiv(LL a, LL b) { return a >= 0 ? (a + b - 1) / b : -((-a) / b); }   // b > 0

struct Cert { string id; int K, cap, c2, alo, ahi, xmin, xmax, n; vector<int> H, W; vector<pair<unsigned, unsigned>> fx; vector<int> xc; vector<array<ll, 4>> prs; bool hasPrs = false; vector<int> bl, bh; vector<array<ll, 5>> prsb; bool hasPrsb = false; vector<array<ll, 3>> o2; bool hasO2 = false;   // v9
    bool strc = false; ll lam[2] = {0, 0}; vector<ll> pay[2]; ll mu = 0, A = 0, anc = 0; map<vector<int>, ll> ch; double upper = NAN; int mcP = -1, mcL = -1; int evk = -1; ll evy[2] = {0, 0}; map<vector<int>, ll> lk; bool hasLk = false; bool hasH = false; ll hy = 0; };   // v14: HROW   // v11: MCELL; v12: EVENMIN, LINK
static bool readCert(FILE* f, Cert& c) {
    char tok[64]; if (fscanf(f, "%63s", tok) != 1) return false; int cq = 5;
    if (!strcmp(tok, "BOARD")) { if (fscanf(f, "%d", &cq) != 1 || fscanf(f, "%63s", tok) != 1) return false; }
    if (cq != Q) return false;   // v3: a certificate of another board is a format error
    if (strcmp(tok, "NODECERT")) return false;
    char id[512]; if (fscanf(f, "%511s", id) != 1) return false; c.id = id;
    while (fscanf(f, "%63s", tok) == 1) {
        string t = tok;
        if (t == "END") return true;
        if (t == "CASEC") { if (fscanf(f, "%d %d %d %d %d %d %d", &c.K, &c.cap, &c.c2, &c.alo, &c.ahi, &c.xmin, &c.xmax) != 7) return false; }
        else if (t == "SHAPES") { if (fscanf(f, "%d", &c.n) != 1) return false; c.H.resize(c.n); c.W.resize(c.n); for (int i = 0; i < c.n; i++) if (fscanf(f, "%d %d", &c.H[i], &c.W[i]) != 2) return false; }
        else if (t == "FIXED") { int k; if (fscanf(f, "%d", &k) != 1) return false; c.fx.resize(k); for (auto& r : c.fx) if (fscanf(f, "%u %u", &r.first, &r.second) != 2) return false; }
        else if (t == "COUNTS") { int k; if (fscanf(f, "%d", &k) != 1 || k < 0 || k > 64) return false; c.xc.resize(k); for (auto& v : c.xc) if (fscanf(f, "%d", &v) != 1) return false; }   // v2
        else if (t == "CRANGE") { int k; if (fscanf(f, "%d", &k) != 1 || k < 0 || k > 64) return false; c.bl.resize(k); c.bh.resize(k);   // v9
            for (auto& v : c.bl) if (fscanf(f, "%d", &v) != 1) return false; for (auto& v : c.bh) if (fscanf(f, "%d", &v) != 1) return false; }
        else if (t == "PAIRSB") { int k; if (fscanf(f, "%d", &k) != 1 || k < 0 || k > 100000) return false; c.hasPrsb = true; c.prsb.resize(k);   // v9
            for (auto& e : c.prsb) if (fscanf(f, "%lld %lld %lld %lld %lld", &e[0], &e[1], &e[2], &e[3], &e[4]) != 5) return false; }
        else if (t == "ONES2") { int k; if (fscanf(f, "%d", &k) != 1 || k < 0 || k > 100000) return false; c.hasO2 = true; c.o2.resize(k);   // v10
            for (auto& e : c.o2) if (fscanf(f, "%lld %lld %lld", &e[0], &e[1], &e[2]) != 3) return false; }
        else if (t == "STRUCT") c.strc = true;
        else if (t == "HROW") { if (c.hasH || fscanf(f, "%lld", &c.hy) != 1) return false; c.hasH = true; }   // v14
        else if (t == "EVENMIN") { if (c.evk >= 0 || fscanf(f, "%d %lld %lld", &c.evk, &c.evy[0], &c.evy[1]) != 3) return false; }   // v12
        else if (t == "LINK") { int T; if (c.hasLk || fscanf(f, "%d", &T) != 1 || T < 0 || T > 1000000) return false; c.hasLk = true;   // v12
            for (int a = 0; a < T; a++) { ll v; vector<int> cc(c.n); if (fscanf(f, "%lld", &v) != 1) return false; for (int i = 0; i < c.n; i++) if (fscanf(f, "%d", &cc[i]) != 1) return false; if (c.lk.count(cc)) return false; c.lk[cc] = v; } }
        else if (t == "MCELL") { if (c.mcP >= 0 || fscanf(f, "%d %d", &c.mcP, &c.mcL) != 2 || c.mcP < 0) return false; }   // v11
        else if (t == "LAM") { if (fscanf(f, "%lld %lld", &c.lam[0], &c.lam[1]) != 2) return false; }
        else if (t == "PAY0" || t == "PAY1") { int s = t[3] - '0'; c.pay[s].resize(c.n); for (int i = 0; i < c.n; i++) if (fscanf(f, "%lld", &c.pay[s][i]) != 1) return false; }
        else if (t == "MU") { if (fscanf(f, "%lld", &c.mu) != 1) return false; }
        else if (t == "A") { if (fscanf(f, "%lld", &c.A) != 1) return false; }
        else if (t == "ANC") { if (fscanf(f, "%lld", &c.anc) != 1) return false; }
        else if (t == "CHARGES") { int T; if (fscanf(f, "%d", &T) != 1) return false;
            for (int a = 0; a < T; a++) { ll v; vector<int> cc(c.n); if (fscanf(f, "%lld", &v) != 1) return false; for (int i = 0; i < c.n; i++) if (fscanf(f, "%d", &cc[i]) != 1) return false; c.ch[cc] = v; } }
        else if (t == "PAIRS") { int k; if (fscanf(f, "%d", &k) != 1 || k < 0 || k > 100000) return false; c.hasPrs = true; c.prs.resize(k);   // v5
            for (auto& e : c.prs) if (fscanf(f, "%lld %lld %lld %lld", &e[0], &e[1], &e[2], &e[3]) != 4) return false; }
        else if (t == "UPPER") { if (fscanf(f, "%lf", &c.upper) != 1) return false; }
        else return false;
    }
    return false;
}
// per-profile exact maximum of the bracket, in 1e-9 units (rounded up); LLONG_MIN if the profile has no pattern
static map<pair<vector<int>, int>, ll> PM;   // (heavy parts desc, ones) -> packMin for the point side (filled up front)
static ll profileMax(const Cert& C, int s, const vector<int>& cfg, int e, int emaxO, bool& bad, ll adj = 0, const vector<vector<ll>>* Y2 = nullptr, const vector<vector<int>>* MO = nullptr, bool big = false, ll yEv = 0, const map<vector<int>, ll>* LKp = nullptr, ll yH = 0) {   // v14: yH = HROW multiplier (point side only)   // v11: big = only patterns with a heavy cell of weight >= 3; v12: yEv, LKp
    int o = 1 - s, n = C.n, lim = Z[o] + emaxO, K = C.K; ll tsg = s ? 1 : -1, osg = s ? -1 : 1;
    auto wd = [&](int i, int side) { return side == 0 ? C.W[i] : C.H[i]; };
    vector<ll> bu(K + 1, LLONG_MIN), buD(K + 1, LLONG_MIN); vector<int> sub(n, 0); ll lsg = s ? -1 : 1;   // v12: buD = best value of a designated (linked) part
    function<void(int, int, int)> en = [&](int i, int m, int ow) {
        if (i == n) { if (m >= 3 && m - 1 <= e) { auto it = C.ch.find(sub); ll u = it == C.ch.end() ? 0 : tsg * it->second; bu[m - 1] = max(bu[m - 1], u);
                if (LKp) { auto jt = LKp->find(sub); ll ud = u + (jt == LKp->end() ? 0 : lsg * jt->second); buD[m - 1] = max(buD[m - 1], ud); } } return; }
        for (int v = 0; v <= cfg[i] && m + v <= K && ow + v * wd(i, o) <= lim; v++) { sub[i] = v; en(i + 1, m + v, ow + v * wd(i, o)); }
        sub[i] = 0; };
    en(0, 0, 0);
    ll P = -adj; for (int i = 0; i < n; i++) P += cfg[i] * C.pay[s][i];   // v5: adj = pair terms
    vector<LL> G; bool o2on = Y2 != nullptr;   // v10: best split of k ones into capped pairs, 1e-6 units
    if (o2on) { vector<pair<ll, ll>> vc;   // (value per unit, cap)
        for (int i = 0; i < n; i++) if (cfg[i]) for (int j = i; j < n; j++) if (cfg[j]) {
            ll pr = i == j ? (ll)cfg[i] * (cfg[i] - 1) / 2 : (ll)cfg[i] * cfg[j]; ll cap = pr * (*MO)[i][j]; if (cap <= 0) continue;
            vc.push_back({(s ? -1 : 1) * (*Y2)[i][j], cap}); }
        sort(vc.rbegin(), vc.rend()); G.assign(e + 1, (LL)LLONG_MIN); G[0] = 0; size_t q = 0; ll used = 0;
        for (int k = 1; k <= e; k++) { while (q < vc.size() && used >= vc[q].second) { q++; used = 0; } if (q >= vc.size()) break; G[k] = G[k - 1] + vc[q].first; used++; } }
    ll best = LLONG_MIN; vector<int> parts;
    function<void(int, int, ll)> pat = [&](int rem, int mx, ll U) {
        int ones = rem; int cells = (int)parts.size() + ones;
        if (cells <= Z[s] && (!big || (!parts.empty() && parts[0] >= 3))) {   // v11: parts are non-increasing
            ll q = ones; for (int w : parts) q += (ll)w * w; LL num, den; bool ok = true;
            if (s == 0) { auto it = PM.find(make_pair(parts, ones)); if (it == PM.end()) { bad = true; ok = false; } else if (it->second == LLONG_MAX) ok = false; else gRow(e, q, it->second, num, den); }
            else gCol(e, q, num, den);
            if (ok && o2on && G[ones] == (LL)LLONG_MIN) ok = false;   // v10: more ones than the pairs allow
            LL extra = 0;   // v12: even cells and the designated part
            if (ok) { int ev = ones; for (int w : parts) if (w & 1) ev++; extra += (LL)yEv * ev;
                if (LKp) { LL bd = (LL)LLONG_MIN; for (int w : parts) if (w >= 3 && buD[w] != LLONG_MIN) bd = max(bd, (LL)buD[w] - (LL)bu[w]); if (bd == (LL)LLONG_MIN) ok = false; else extra += bd; } }
            if (ok) { if (den <= 0) bad = true;
                else { LL X = (LL)P + U + (LL)osg * ones * C.mu + (o2on ? G[ones] : 0) + extra;   // 1e-6 units (v12: + extra)
                    LL h9 = 0; if (yH) { int mxw = parts.empty() ? 0 : parts[0], ev = ones; for (int w : parts) if (w & 1) ev++;   // v14: parts non-increasing
                        h9 = (LL)yH * (5162 * (mxw >= 3) + 946 * (mxw >= 4) + 2074 * (mxw >= 5) - 1275 * ev); }
                    LL v9 = ceilDiv((LL)1000 * ((LL)C.lam[s] * num + X * den) + h9 * den, den); if (v9 > (LL)best) best = (ll)v9; } }
        }
        for (int w = min(rem, mx); w >= 2; w--) if (bu[w] != LLONG_MIN) { parts.push_back(w); pat(rem - w, w, U + bu[w]); parts.pop_back(); }
    };
    pat(e, K - 1, 0);
    return best;
}
// v6: automorphisms, per-shape facts, and per-case views of them
static vector<pair<unsigned, unsigned>> ALLR; static map<pair<int,int>, vector<int>> OFSHAPE;
static vector<vector<int>> APT, ALN;   // point / line permutations
static bool buildAut() {
    auto fa = [&](int a, int b) { return Q == 4 ? (a ^ b) : (a + b) % Q; };
    auto fm = [&](int a, int b) { if (Q != 4) return (a * b) % Q; if (a == 0 || b == 0) return 0; static const int L[4] = {-1, 0, 1, 2}, E[3] = {1, 2, 3}; return E[(L[a] + L[b]) % 3]; };
    auto fneg = [&](int a) { return Q == 4 ? a : (Q - a) % Q; };
    map<unsigned, int> lineByPts; for (int j = 0; j < NV[1]; j++) lineByPts[((1u << NV[0]) - 1) & ~coLine[j]] = j;
    for (int a = 0; a < Q; a++) for (int b = 0; b < Q; b++) for (int c = 0; c < Q; c++) for (int d = 0; d < Q; d++) {
        if (fa(fm(a, d), fneg(fm(b, c))) == 0) continue;
        for (int e = 0; e < Q; e++) for (int f = 0; f < Q; f++) {
            vector<int> pp(NV[0]), lp(NV[1]); vector<char> hit(NV[0], 0);
            for (int x = 0; x < Q; x++) for (int y = 0; y < Q; y++) { int X = fa(fa(fm(a, x), fm(b, y)), e), Y = fa(fa(fm(c, x), fm(d, y)), f); pp[x * Q + y] = X * Q + Y; hit[X * Q + Y] = 1; }
            for (char h : hit) if (!h) return false;
            for (int j = 0; j < NV[1]; j++) { unsigned on = ((1u << NV[0]) - 1) & ~coLine[j], im = 0; for (int p = 0; p < NV[0]; p++) if (on >> p & 1) im |= 1u << pp[p];
                auto it = lineByPts.find(im); if (it == lineByPts.end()) return false; lp[j] = it->second; }
            APT.push_back(pp); ALN.push_back(lp); } }
    vector<char> P0(NV[0], 0), L0(NV[1], 0); for (auto& g : APT) P0[g[0]] = 1; for (auto& g : ALN) L0[g[0]] = 1;
    for (char x : P0) if (!x) return false; for (char x : L0) if (!x) return false;
    for (size_t i = 0; i < ALLR.size(); i++) OFSHAPE[{__builtin_popcount(ALLR[i].first), __builtin_popcount(ALLR[i].second)}].push_back((int)i);
    return true;
}
static unsigned permMask(const vector<int>& pm, unsigned m) { unsigned r = 0; for (int b = 0; m; b++, m >>= 1) if (m & 1) r |= 1u << pm[b]; return r; }
static map<pair<int,int>, vector<int>> ORBREP; static map<array<int,5>, int> OVL; static map<array<int,5>, bool> OCC; static map<array<int,3>, bool> SATS;
static const vector<int>& orbReps(pair<int,int> A) {
    auto it = ORBREP.find(A); if (it != ORBREP.end()) return it->second;
    vector<int> reps; set<pair<unsigned, unsigned>> got;
    for (int a : OFSHAPE[A]) if (!got.count(ALLR[a])) { reps.push_back(a); for (size_t g = 0; g < APT.size(); g++) got.insert({permMask(APT[g], ALLR[a].first), permMask(ALN[g], ALLR[a].second)}); }
    if (got.size() != OFSHAPE[A].size()) { printf("FATAL orbit union differs from the rectangles of shape %dx%d\n", A.first, A.second); exit(1); }
    return ORBREP[A] = reps;
}
static int overlapMax(int s, pair<int,int> A, pair<int,int> B, int th) {
    if (B < A) swap(A, B); array<int,5> k = {s, A.first, A.second, B.first, B.second}; auto it = OVL.find(k); if (it != OVL.end()) return it->second;
    const vector<int>& R = orbReps(A); const vector<int>& T = OFSHAPE[B]; vector<int> best(th, 0); atomic<size_t> nx(0); vector<thread> W;
    for (int t = 0; t < th; t++) W.emplace_back([&, t] { for (;;) { size_t x = nx++; if (x >= R.size()) break; int a = R[x]; unsigned oa = s == 0 ? ALLR[a].first : ALLR[a].second;
        for (int b : T) if (b != a) best[t] = max(best[t], __builtin_popcount(oa & (s == 0 ? ALLR[b].first : ALLR[b].second))); } });
    for (auto& w : W) w.join(); int m = 0; for (int v : best) m = max(m, v); return OVL[k] = m;
}
static bool occurs(int s, pair<int,int> A, pair<int,int> B) {   // B = {0,0}: a single rectangle covers all zeros of point 0 / line 0
    if (B.first && B < A) swap(A, B); array<int,5> k = {s, A.first, A.second, B.first, B.second}; auto it = OCC.find(k); if (it != OCC.end()) return it->second;
    unsigned Zv = 0; for (int o = 0; o < NV[1 - s]; o++) { bool zero = s == 0 ? (coLine[o] & 1) : (coLine[0] >> o & 1); if (zero) Zv |= 1u << o; }
    auto through0 = [&](pair<int,int> S) { vector<unsigned> v; for (int a : OFSHAPE[S]) if ((s == 0 ? ALLR[a].first : ALLR[a].second) & 1) v.push_back(s == 0 ? ALLR[a].second : ALLR[a].first); return v; };
    vector<unsigned> X = through0(A); bool r = false;
    if (!B.first) { for (unsigned x : X) if ((x & Zv) == Zv) { r = true; break; } }
    else { vector<unsigned> Y = through0(B); for (size_t a = 0; a < X.size() && !r; a++) for (size_t b = 0; b < Y.size(); b++) if (!(A == B && X[a] == Y[b]) && ((X[a] | Y[b]) & Zv) == Zv) { r = true; break; } }
    return OCC[k] = r;
}
static bool saturated(int s, pair<int,int> K) {
    array<int,3> k = {s, K.first, K.second}; auto it = SATS.find(k); if (it != SATS.end()) return it->second;
    bool sat = true;
    for (int v = 0; v < NV[s] && sat; v++) for (int w = 0; w < NV[s] && sat; w++) if (v != w) {
        unsigned S = 0;
        if (s == 0) { for (int l = 0; l < NV[1]; l++) if (!(coLine[l] >> w & 1) && (coLine[l] >> v & 1)) S |= 1u << l; }
        else { for (int p = 0; p < NV[0]; p++) if (!(coLine[w] >> p & 1) && (coLine[v] >> p & 1)) S |= 1u << p; }
        for (int a : OFSHAPE[K]) { unsigned own = s == 0 ? ALLR[a].first : ALLR[a].second, opp = s == 0 ? ALLR[a].second : ALLR[a].first; if ((own >> v & 1) && (opp & S) == S) { sat = false; break; } } }
    return SATS[k] = sat;
}
struct Facts { set<vector<int>> real2[2]; vector<vector<int>> M[2]; vector<char> satk[2]; };
static map<vector<int>, Facts> FACTS;
static const Facts& factsFor(const Cert& C, int th) {
    vector<int> key; for (int i = 0; i < C.n; i++) { key.push_back(C.H[i]); key.push_back(C.W[i]); }
    auto it = FACTS.find(key); if (it != FACTS.end()) return it->second;
    Facts F;
    for (int s = 0; s < 2; s++) { F.M[s].assign(C.n, vector<int>(C.n, 0)); F.satk[s].assign(C.n, 0);
        for (int i = 0; i < C.n; i++) { pair<int,int> A = {C.H[i], C.W[i]}; F.satk[s][i] = saturated(s, A);
            if (occurs(s, A, {0, 0})) { vector<int> c(C.n, 0); c[i] = 1; F.real2[s].insert(c); }
            for (int j = i; j < C.n; j++) { pair<int,int> B = {C.H[j], C.W[j]}; F.M[s][i][j] = overlapMax(s, A, B, th);
                if (occurs(s, A, B)) { vector<int> c(C.n, 0); c[i]++; c[j]++; F.real2[s].insert(c); } } } }
    return FACTS[key] = F;
}
int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 3) { fprintf(stderr, "usage: chk14node CERTFILE CORESFILE [board=q]\n"); return 2; }
    CORES = argv[2];
    for (int i = 3; i < argc; i++) if (!strncmp(argv[i], "board=", 6)) Q = atoi(argv[i] + 6);
    if (Q != 5 && Q != 4 && Q != 3 && Q != 2) { printf("FATAL board q=%d not supported\n", Q); return 2; }
    Z[0] = Q * Q - 1; Z[1] = Q * Q - Q; NV[0] = Q * Q; NV[1] = Q * Q + Q; NZT = Q * Q * (Q * Q - 1);
    if (Q == 5) for (int p = 0; p < 25; p++) ROWQ[p] = ROWS[p];
    else {   // AG(2,q): points (x,y) = index x*q + y; lines y = m x + b (index m*q + b), then x = c (index q*q + c)
        auto add = [&](int a, int b) { return Q == 4 ? (a ^ b) : (a + b) % Q; };
        auto mul = [&](int a, int b) { if (Q != 4) return a * b % Q; if (!a || !b) return 0; int lg[4] = {0, 0, 1, 2}, ex[3] = {1, 2, 3}; return ex[(lg[a] + lg[b]) % 3]; };
        for (int x = 0; x < Q; x++) for (int y = 0; y < Q; y++) { unsigned r = 0;
            for (int m = 0; m < Q; m++) for (int b = 0; b < Q; b++) if (y == add(mul(m, x), b)) r |= 1u << (m * Q + b);
            r |= 1u << (Q * Q + x); ROWQ[x * Q + y] = r; } }
    for (int p = 0; p < NV[0]; p++) if (__builtin_popcount(ROWQ[p]) != Q + 1) { printf("FATAL board: point %d on %d lines\n", p, __builtin_popcount(ROWQ[p])); return 1; }
    for (int j = 0; j < NV[1]; j++) { coLine[j] = 0; for (int p = 0; p < NV[0]; p++) if (!(ROWQ[p] >> j & 1)) coLine[j] |= 1u << p; if (__builtin_popcount(coLine[j]) != Z[1]) { printf("FATAL board: line %d\n", j); return 1; } }
    // all maximal all-zero rectangles: point sets = intersections of the coLine sets (closed sets), lines = linesOff
    unordered_set<unsigned> closed; closed.insert((1u << NV[0]) - 1);
    for (int j = 0; j < NV[1]; j++) { vector<unsigned> add; for (unsigned S : closed) add.push_back(S & coLine[j]); for (unsigned S : add) closed.insert(S); }
    set<pair<int,int>> SHAPES; long long nmax = 0;
    for (unsigned P : closed) { if (!P) continue; unsigned L = linesOff(P); if (!L) continue; nmax++; ALLR.push_back({P, L}); SHAPES.insert({__builtin_popcount(P), __builtin_popcount(L)}); }
    long long expect = Q == 5 ? 360905 : Q == 4 ? 6294 : -1;
    fprintf(stderr, "chk14node v3: board q=%d, %lld maximal all-zero rectangles (expect %lld), %zu shapes\n", Q, nmax, expect, SHAPES.size());
    if (Q == 5) { int bad = 0; for (int E = 0; E <= 60; E++) for (ll q = E; q <= 400; q += 7) for (ll m = 0; m <= 900; m += 37) {
            LL n1, d1, n2, d2; gRow(E, q, m, n1, d1); gRowGen(E, q, m, n2, d2); if (n1 * d2 != n2 * d1) bad++;
            if (m == 0) { gCol(E, q, n1, d1); gColGen(E, q, n2, d2); if (n1 * d2 != n2 * d1) bad++; } }
        if (bad) { printf("FATAL general-q frame differs from the q = 5 formulas (%d points)\n", bad); return 1; }
        fprintf(stderr, "chk14node v3: general-q exact frame equals the q = 5 formulas on the test grid\n"); }
    if (!buildAut()) { printf("FATAL automorphism group: a map is not a collineation, or not transitive\n"); return 1; }
    fprintf(stderr, "chk14node v6: %zu automorphisms checked\n", APT.size());
    if (expect >= 0 && nmax != expect) { printf("FATAL maximal rectangle count %lld != %lld\n", nmax, expect); return 1; }
    FILE* f = fopen(argv[1], "r"); if (!f) return 2;
    int nok = 0, nbad = 0; Cert C;
    while (true) {
        C = Cert(); long pos = ftell(f); { int ch; while ((ch = fgetc(f)) != EOF && isspace(ch)) {} if (ch == EOF) break; ungetc(ch, f); }
        if (!readCert(f, C)) { printf("NOT_VERIFIED %s: certificate could not be read (format error near byte %ld)\n", C.id.empty() ? "?" : C.id.c_str(), pos); nbad++; break; }
        auto fail = [&](const string& why) { printf("NOT_VERIFIED %s: %s\n", C.id.c_str(), why.c_str()); fflush(stdout); nbad++; };
        int K = C.K, xfull = C.ahi * C.cap + (K - C.ahi) * C.c2 - NZT, budget = xfull - C.xmin; ll need = (ll)Q * (Q * Q - K);
        if (!(C.xmin <= C.xmax && C.xmax <= xfull) || C.alo < 0 || C.alo > C.ahi || C.ahi > K || C.c2 > C.cap) { fail("case numbers out of range"); continue; }
        // case shapes, derived here; the certificate must list exactly these
        set<pair<int,int>> want; for (auto& sh : SHAPES) { int ar = sh.first * sh.second; if (ar == C.cap || (ar <= C.c2 && ar >= C.c2 - budget)) want.insert(sh); }
        set<pair<int,int>> got; for (int i = 0; i < C.n; i++) got.insert({C.H[i], C.W[i]});
        if (got != want || (int)got.size() != C.n) { fail("shape list differs from the case's own shapes"); continue; }
        bool capShape = false; for (auto& sh : want) if (sh.first * sh.second == C.cap) capShape = true;
        if (!capShape) { fail("no shape of area cap"); continue; }
        // per-line excess caps (linear route), as the LP tools compute them
        int EM[2];
        for (int s = 0; s < 2; s++) { long double sl = 0; for (int e = 1; e < 300; e++) sl = max(sl, (s ? gColPlain(e, (long double)e * e) : gRowPlain(e, (long double)e * e)) / e);
            int best = 0; for (int e = 0; e <= C.xmax; e++) { long double g = s ? gColPlain(e, (long double)e * e) : gRowPlain(e, (long double)e * e); if (!(g + sl * (C.xmax - e) < need - 1e-9L)) best = e; }
            EM[s] = best; }
        // node structure
        int n = C.n; vector<int> fix(n, 0); int ntop = 0; string sbad;
        auto shapeIdx = [&](int h, int w) { for (int i = 0; i < n; i++) if (C.H[i] == h && C.W[i] == w) return i; return -1; };
        vector<vector<int>> F[2]; F[0].assign(NV[0], vector<int>(n, 0)); F[1].assign(NV[1], vector<int>(n, 0));
        vector<unsigned> covP(NV[0], 0), covL(NV[1], 0); bool outside = false;
        for (auto& r : C.fx) {
            unsigned pm = r.first, lm = r.second;
            if (!pm || !lm || pm >> NV[0] || lm >> NV[1] || linesOff(pm) != lm || pointsOff(lm) != pm) { sbad = "a fixed rectangle is not a maximal all-zero rectangle"; break; }
            int i = shapeIdx(__builtin_popcount(pm), __builtin_popcount(lm)); if (i < 0) { outside = true; continue; }
            fix[i]++; if (C.H[i] * C.W[i] == C.cap) ntop++;
            for (int p = 0; p < NV[0]; p++) if (pm >> p & 1) { F[0][p][i]++; covP[p] |= lm; }
            for (int l = 0; l < NV[1]; l++) if (lm >> l & 1) { F[1][l][i]++; covL[l] |= pm; }
        }
        if (!sbad.empty()) { fail(sbad); continue; }
        if (C.evk >= 0 && (C.evy[0] < 0 || C.evy[1] < 0)) { fail("EVENMIN: multipliers must be >= 0"); continue; }   // v12
        if (C.evk >= 0) {   // v13: premise 873472d9c326 (hub-proved 2026-12-15): D >= 21 and W % 2 == D % 2, K = 14 only.
            // The total area W is known exactly only when COUNTS pins all K rectangles (checked below: sum = K, area in the
            // window) or when the window is one area; then k may be 21 (W odd) or 22 (W even); otherwise at most 21.
            long long Wexact = -1;
            if (!C.xc.empty() && (int)C.xc.size() == C.n) { long long sx = 0, ax = 0; for (int i = 0; i < C.n; i++) { sx += C.xc[i]; ax += (long long)C.xc[i] * C.H[i] * C.W[i]; } if (sx == K) Wexact = ax; }
            else if (C.xmin == C.xmax) Wexact = NZT + C.xmin;
            int kmax = Wexact >= 0 ? (Wexact % 2 ? 21 : 22) : 21;
            if (K != 14 || Q != 5 || C.evk > kmax) { fail("EVENMIN: the premise (873472d9c326: D >= 21, W = D mod 2) allows at most 21, or 22 when the total area is fixed and even; K = 14 only"); continue; } }
        if (C.hasLk && C.mcP < 0) { fail("LINK without MCELL"); continue; }   // v12
        long long WexH = -1;   // v14: the exact total area for HROW
        if (C.hasH) { if (!C.xc.empty() && (int)C.xc.size() == C.n) { long long sx = 0, ax = 0; for (int i = 0; i < C.n; i++) { sx += C.xc[i]; ax += (long long)C.xc[i] * C.H[i] * C.W[i]; } if (sx == K) WexH = ax; }
            else if (C.xmin == C.xmax) WexH = NZT + C.xmin;
            if (C.hy < 0 || K != 14 || Q != 5 || WexH < 0) { fail("HROW: needs y >= 0, K = 14, q = 5 and an exact total area (873472d9c326)"); continue; } }
        if (C.mcP >= 0) {   // v11: the marked cell
            if (!C.fx.empty() || C.mcP >= NV[0] || C.mcL < 0 || C.mcL >= NV[1] || (ROWQ[C.mcP] >> C.mcL & 1)) { fail("MCELL needs a node with no fixed rectangles and a zero cell (point not on the line)"); continue; }
            set<pair<int,int>> img; for (size_t g = 0; g < APT.size(); g++) img.insert({APT[g][C.mcP], ALN[g][C.mcL]});
            int nzc = 0; for (int p = 0; p < NV[0]; p++) for (int l = 0; l < NV[1]; l++) if (!(ROWQ[p] >> l & 1)) { nzc++; if (!img.count({p, l})) { nzc = -100000; } }
            if (nzc != NZT || (int)img.size() != NZT) { fail("MCELL: the automorphism group does not move the cell onto every zero cell"); continue; } }
        int L = K - (int)C.fx.size();
        if (outside) { printf("CLOSED %s structure: a fixed rectangle's shape is not a shape of the case\n", C.id.c_str()); nok++; fflush(stdout); continue; }
        if (L < 0) { printf("CLOSED %s structure: more than K fixed rectangles\n", C.id.c_str()); nok++; fflush(stdout); continue; }
        if (ntop > C.ahi) { printf("CLOSED %s structure: more than ahi fixed rectangles of area cap\n", C.id.c_str()); nok++; fflush(stdout); continue; }
        if (!C.xc.empty()) {   // v2: pinned shape counts must describe a class of this case
            if ((int)C.xc.size() != n) { fail("COUNTS: wrong number of shapes"); continue; }
            ll sx = 0, ax = 0, tx = 0; bool neg = false; for (int i = 0; i < n; i++) { if (C.xc[i] < 0) neg = true; sx += C.xc[i]; ax += (ll)C.xc[i] * C.H[i] * C.W[i]; tx += C.H[i] * C.W[i] == C.cap ? C.xc[i] : 0; }
            if (neg || sx != K || ax < NZT + C.xmin || ax > NZT + C.xmax || tx < C.alo || tx > C.ahi) { fail("COUNTS do not fit the case (sum, area or area-cap window)"); continue; }
            bool below = false; for (int i = 0; i < n; i++) if (C.xc[i] < fix[i]) below = true;
            if (below) { printf("CLOSED %s structure: a pinned count is below the node's fixed count\n", C.id.c_str()); nok++; fflush(stdout); continue; } }
        const bool BOX = !C.bl.empty();   // v9
        if (BOX) { bool okb = (int)C.bl.size() == n && (int)C.bh.size() == n && C.xc.empty() && !C.hasPrs; ll slo = 0, shi = 0;
            for (int i = 0; okb && i < n; i++) { if (C.bl[i] < 0 || C.bl[i] > C.bh[i] || C.bh[i] > K) okb = false; slo += C.bl[i]; shi += C.bh[i]; }
            if (!okb) { fail("CRANGE invalid (n entries each, 0 <= lo <= hi <= K, not with COUNTS or PAIRS)"); continue; }
            bool below = false; for (int i = 0; i < n; i++) if (C.bh[i] < fix[i]) below = true;
            if (below || slo > K || shi < K) { printf("CLOSED %s structure: the count box is empty\n", C.id.c_str()); nok++; fflush(stdout); continue; } }
        if (C.hasPrsb && !BOX) { fail("PAIRSB without CRANGE"); continue; }
        const Facts& FA = factsFor(C, readCores());   // v5
        // profiles (as chk14), classes and allowed lists
        vector<pair<vector<int>, int>> PR[2];
        for (int s = 0; s < 2; s++) { vector<int> cfg(n, 0);
            function<void(int, int, int, int, int)> g = [&](int i, int w, int cost, int cnt, int nt) {
                if (i < 0) { if (w >= Z[s] && w <= Z[s] + EM[s]) PR[s].push_back({cfg, w - Z[s]}); return; }
                int ar = C.H[i] * C.W[i], top = ar == C.cap ? 1 : 0, cc = top ? 0 : C.c2 - ar, wdi = s == 0 ? C.W[i] : C.H[i];
                for (int v = 0; w + v * wdi <= Z[s] + EM[s] && cost + v * cc <= budget && cnt + v <= K && nt + v * top <= C.ahi; v++) { cfg[i] = v; g(i - 1, w + v * wdi, cost + v * cc, cnt + v, nt + v * top); }
                cfg[i] = 0; };
            g(n - 1, 0, 0, 0, 0);
            if (!C.xc.empty() || BOX) { const vector<int>& capv = BOX ? C.bh : C.xc; vector<pair<vector<int>, int>> kept; for (auto& pr : PR[s]) { bool okc = true; for (int i = 0; i < n; i++) if (pr.first[i] > capv[i]) okc = false; if (okc) kept.push_back(pr); } PR[s].swap(kept); }   // v9: box caps use hi   // v4: local count cap
            { vector<pair<vector<int>, int>> kept; for (auto& pr : PR[s]) { int cnt = 0; for (int x : pr.first) cnt += x; if (cnt >= 3 || FA.real2[s].count(pr.first)) kept.push_back(pr); } PR[s].swap(kept); } }   // v5: degree rule
        vector<vector<int>> clsKeyF[2]; vector<int> clsU[2], clsCnt[2]; int mk[2] = {-1, -1};   // v11: mk = marked class
        for (int s = 0; s < 2; s++) { map<pair<vector<int>, int>, int> id;
            for (int v = 0; v < NV[s]; v++) { int u = s == 0 ? Z[0] - __builtin_popcount(covP[v]) : Z[1] - __builtin_popcount(covL[v]);
                bool isMk = C.mcP >= 0 && v == (s == 0 ? C.mcP : C.mcL);
                auto key = make_pair(F[s][v], 2 * u + (isMk ? 1 : 0)); auto it = id.find(key);
                if (it == id.end()) { if (isMk) mk[s] = (int)clsCnt[s].size(); id[key] = (int)clsCnt[s].size(); clsKeyF[s].push_back(F[s][v]); clsU[s].push_back(u); clsCnt[s].push_back(1); } else clsCnt[s][it->second]++; } }
        auto allowedP = [&](int s, int c, const vector<int>& cfg, int e) {
            if (c == mk[s] && e < 3) return false;   // v11
            const vector<int>& Fv = clsKeyF[s][c]; int Fw = 0, Fc = 0, W = Z[s] + e, cnt = 0;
            for (int i = 0; i < n; i++) { if (cfg[i] < Fv[i]) return false; int wdi = s == 0 ? C.W[i] : C.H[i]; Fw += Fv[i] * wdi; Fc += Fv[i]; cnt += cfg[i]; }
            return W - Fw >= clsU[s][c] && cnt - Fc <= L; };
        bool emptyCls = false;
        for (int s = 0; s < 2 && !emptyCls; s++) for (size_t c = 0; c < clsCnt[s].size() && !emptyCls; c++) { bool any = false;
            for (auto& pr : PR[s]) if (allowedP(s, (int)c, pr.first, pr.second)) { any = true; break; }
            if (!any) emptyCls = true; }
        if (emptyCls) { printf("CLOSED %s structure: a class of points/lines has no allowed profile\n", C.id.c_str()); nok++; fflush(stdout); continue; }
        if (C.strc) { fail("STRUCT certificate, but no structural contradiction found"); continue; }
        if ((int)C.pay[0].size() != n || (int)C.pay[1].size() != n || C.lam[0] < 0 || C.lam[1] < 0 || C.lam[0] + C.lam[1] <= 0) { fail("multipliers missing or lam not >= 0"); continue; }
        // packing table for the point side
        if (PM.empty() || true) { vector<vector<int>> parts; vector<int> acc;
            function<void(int, int)> ap = [&](int rem, int mx) { if ((int)acc.size() > Z[0]) return; parts.push_back(acc); for (int w = min(rem, mx); w >= 2; w--) { acc.push_back(w); ap(rem - w, w); acc.pop_back(); } };
            ap(EM[0], K - 1);
            for (auto& p : parts) { int a = 0; for (int w : p) a += w;
                for (int ones = 0; a + ones <= EM[0] && (int)p.size() + ones <= Z[0]; ones++) { auto key = make_pair(p, ones); if (PM.count(key)) continue;
                    vector<int> cnt(K, 0); for (int w : p) cnt[w]++; cnt[1] += ones; PM[key] = packMin(cnt, Q + 1); } } }
        // v5: pair rows
        vector<array<ll, 6>> PRS;   // s i j z M N
        if (C.hasPrs) { bool okp = !C.xc.empty();
            for (auto& e : C.prs) { if (e[0] < 0 || e[0] > 1 || e[1] < 0 || e[2] < e[1] || e[2] >= n || e[3] < 0) { okp = false; break; }
                if (C.xc.empty()) break; int i = (int)e[1], j = (int)e[2]; ll N = i == j ? (ll)C.xc[i] * (C.xc[i] - 1) / 2 : (ll)C.xc[i] * C.xc[j];
                PRS.push_back({e[0], e[1], e[2], e[3], (ll)FA.M[e[0]][i][j], N}); }
            if (!okp) { fail("PAIRS block invalid (needs COUNTS; s in {0,1}, 0 <= i <= j < n, z >= 0)"); continue; } }
        // v9: box pair rows: profile term as PAIRS (pushed with N = 0), and the McCormick terms linear in x
        vector<LL> boxG(n, 0); LL boxC = 0;   // 1e-9 units
        if (C.hasPrsb) { bool okp = true;
            for (auto& e : C.prsb) { if (e[0] < 0 || e[0] > 1 || e[1] < 0 || e[2] < e[1] || e[2] >= n || e[3] < 0 || e[3] > 1 || (e[1] == e[2] && e[3] != 0) || e[4] < 0) { okp = false; break; }
                int i = (int)e[1], j = (int)e[2]; ll M = FA.M[e[0]][i][j]; LL zM = (LL)e[4] * M;
                PRS.push_back({e[0], e[1], e[2], e[4], M, 0});
                if (i == j) { boxG[i] += (LL)500 * zM * (C.bl[i] + C.bh[i] - 1); boxC -= (LL)500 * zM * C.bl[i] * C.bh[i]; }
                else if (e[3] == 0) { boxG[i] += (LL)1000 * zM * C.bh[j]; boxG[j] += (LL)1000 * zM * C.bl[i]; boxC -= (LL)1000 * zM * C.bl[i] * C.bh[j]; }
                else { boxG[i] += (LL)1000 * zM * C.bl[j]; boxG[j] += (LL)1000 * zM * C.bh[i]; boxC -= (LL)1000 * zM * C.bh[i] * C.bl[j]; } }
            if (!okp) { fail("PAIRSB block invalid (s in {0,1}, 0 <= i <= j < n, v in {0,1}, v = 0 when i = j, z >= 0)"); continue; } }
        auto pairAdj = [&](int s, const vector<int>& cfg) -> ll { ll a = 0; int cnt = 0; for (int x : cfg) cnt += x;
            for (auto& e : PRS) if (e[0] == s) { int i = (int)e[1], j = (int)e[2]; ll pr = i == j ? (ll)cfg[i] * (cfg[i] - 1) / 2 : (ll)cfg[i] * cfg[j];
                if (!pr) continue; ll sp = 0;
                if (cnt == 3) { int t3[3], k = 0; for (int x = 0; x < n; x++) for (int c = 0; c < cfg[x]; c++) t3[k++] = x;   // v6: per third shape
                    for (int x = 0; x < 3; x++) for (int y = x + 1; y < 3; y++) if (min(t3[x], t3[y]) == i && max(t3[x], t3[y]) == j && FA.satk[s][t3[3 - x - y]]) sp++; }
                a += e[3] * (pr + (e[4] - 1) * sp); }
            return a; };
        // v10: ONES2 table
        vector<vector<ll>> Y2(n, vector<ll>(n, 0)); bool okO2 = true;
        if (C.hasO2) { set<pair<ll, ll>> seen;
            for (auto& e : C.o2) { if (e[0] < 0 || e[1] < e[0] || e[1] >= n || !seen.insert({e[0], e[1]}).second) { okO2 = false; break; } Y2[e[0]][e[1]] = e[2]; } }
        if (!okO2) { fail("ONES2 block invalid (0 <= i <= j < n, each pair once)"); continue; }
        // per-profile maxima in parallel (cores file re-read for each certificate)
        int th = readCores(); bool anyBad = false, mkEmpty = false; LL total = 0; mutex bm;
        for (int s = 0; s < 2; s++) {
            vector<ll> mx(PR[s].size(), LLONG_MIN); atomic<size_t> nx(0); vector<char> bads(th, 0);
            vector<thread> T; for (int t = 0; t < th; t++) T.emplace_back([&, t] { for (;;) { size_t j = nx++; if (j >= PR[s].size()) break; bool b = false;
                mx[j] = profileMax(C, s, PR[s][j].first, PR[s][j].second, EM[1 - s], b, pairAdj(s, PR[s][j].first), C.hasO2 ? &Y2 : nullptr, &FA.M[1 - s], false, C.evk >= 0 ? C.evy[s] : 0, nullptr, s == 0 && C.hasH ? C.hy : 0); if (b) bads[t] = 1; } });
            for (auto& t : T) t.join(); for (char b : bads) if (b) anyBad = true;
            vector<ll> mx3(PR[s].size(), LLONG_MIN);   // v11: maxima over patterns with a heavy cell of weight >= 3, for the marked class
            if (mk[s] >= 0) { atomic<size_t> n3(0); vector<thread> T3; vector<char> b3(th, 0);
                for (int t = 0; t < th; t++) T3.emplace_back([&, t] { for (;;) { size_t j = n3++; if (j >= PR[s].size()) break; if (!allowedP(s, mk[s], PR[s][j].first, PR[s][j].second)) continue; bool b = false;
                    mx3[j] = profileMax(C, s, PR[s][j].first, PR[s][j].second, EM[1 - s], b, pairAdj(s, PR[s][j].first), C.hasO2 ? &Y2 : nullptr, &FA.M[1 - s], true, C.evk >= 0 ? C.evy[s] : 0, C.hasLk ? &C.lk : nullptr, s == 0 && C.hasH ? C.hy : 0); if (b) b3[t] = 1; } });
                for (auto& t : T3) t.join(); for (char b : b3) if (b) anyBad = true; }
            for (size_t c = 0; c < clsCnt[s].size(); c++) { ll base = LLONG_MIN; const vector<ll>& mxc = (int)c == mk[s] ? mx3 : mx;
                for (size_t j = 0; j < PR[s].size(); j++) if (mxc[j] != LLONG_MIN && allowedP(s, (int)c, PR[s][j].first, PR[s][j].second)) base = max(base, mxc[j]);
                if (base == LLONG_MIN && (int)c == mk[s]) { mkEmpty = true; continue; }   // v11: no pattern with multiplicity >= 4 at the marked cell
                if (base == LLONG_MIN) { anyBad = true; continue; }
                total += (LL)clsCnt[s][c] * base;
                if (getenv("CHK_DEBUG")) fprintf(stderr, "  side %d class %zu size %d base %.6f\n", s, c, clsCnt[s][c], base / 1e9); }
        }
        if (anyBad) { fail("a pattern had no packing entry or a non-positive denominator"); continue; }
        if (mkEmpty) { printf("CLOSED %s structure: the marked cell cannot have multiplicity >= 4 (no allowed pattern)\n", C.id.c_str()); nok++; fflush(stdout); continue; }   // v11
        // shape-count part, solved EXACTLY as a small LP (v2): z_i = x_i - fixed_i >= 0, sum z = L, total area in
        // [600+xmin, 600+xmax], area-cap count in [alo, ahi]; maximise sum_i g_i z_i with g_i = -(pay0_i h_i + pay1_i w_i)
        // (1e-6 units). An optimum sits at a basic solution: at most 3 shapes used, with as many of the window constraints
        // tight; all are enumerated and solved by Cramer's rule in exact integers. Infeasible: no cover (structure).
        vector<LL> gi(n); LL fixA = 0, fixG = 0; int fixT = 0;
        for (int i = 0; i < n; i++) { gi[i] = -((LL)C.pay[0][i] * C.H[i] + (LL)C.pay[1][i] * C.W[i]); fixA += (LL)fix[i] * C.H[i] * C.W[i]; fixG += (LL)fix[i] * gi[i]; fixT += fix[i] * (C.H[i] * C.W[i] == C.cap); }
        LL aLo = NZT + C.xmin - fixA, aHi = NZT + C.xmax - fixA; LL tLo = C.alo - fixT, tHi = C.ahi - fixT;
        bool xfeas = false; LL bN = 0, bD = 1;   // best objective bN/bD (bD > 0)
        auto consider = [&](const vector<int>& S, int aAct, int tAct) {   // aAct/tAct: 0 inactive, 1 at low, 2 at high
            int m = (int)S.size(); int rows = 1 + (aAct > 0) + (tAct > 0); if (rows != m) return;
            LL M[3][3], rhs[3]; int r = 0;
            for (int k = 0; k < m; k++) M[r][k] = 1; rhs[r++] = L;
            if (aAct) { for (int k = 0; k < m; k++) M[r][k] = (LL)C.H[S[k]] * C.W[S[k]]; rhs[r++] = aAct == 1 ? aLo : aHi; }
            if (tAct) { for (int k = 0; k < m; k++) M[r][k] = C.H[S[k]] * C.W[S[k]] == C.cap; rhs[r++] = tAct == 1 ? tLo : tHi; }
            auto det = [&](LL A[3][3], int k) -> LL { if (k == 1) return A[0][0]; if (k == 2) return A[0][0] * A[1][1] - A[0][1] * A[1][0];
                return A[0][0] * (A[1][1] * A[2][2] - A[1][2] * A[2][1]) - A[0][1] * (A[1][0] * A[2][2] - A[1][2] * A[2][0]) + A[0][2] * (A[1][0] * A[2][1] - A[1][1] * A[2][0]); };
            LL D = det(M, m); if (D == 0) return;
            LL zN[3]; for (int k = 0; k < m; k++) { LL Mk[3][3]; for (int a = 0; a < m; a++) for (int b = 0; b < m; b++) Mk[a][b] = b == k ? rhs[a] : M[a][b]; zN[k] = det(Mk, m); }
            if (D < 0) { D = -D; for (int k = 0; k < m; k++) zN[k] = -zN[k]; }
            for (int k = 0; k < m; k++) if (zN[k] < 0) return;   // z = zN / D >= 0
            LL area = 0, top = 0, obj = 0;   // times D
            for (int k = 0; k < m; k++) { area += zN[k] * C.H[S[k]] * C.W[S[k]]; top += zN[k] * (C.H[S[k]] * C.W[S[k]] == C.cap); obj += zN[k] * gi[S[k]]; }
            if (area < aLo * D || area > aHi * D || top < tLo * D || top > tHi * D) return;
            if (!xfeas || obj * bD > bN * D) { bN = obj; bD = D; xfeas = true; } };
        LL boxBest = 0; bool boxDone = false;
        if (BOX) {   // v9: exact maximum over the integer count vectors of the box (DP: shapes x count x area x area-cap count)
            int AHI = (int)(NZT + C.xmax), TH = C.ahi; const LL NEG = -((LL)1 << 120);
            vector<LL> cur((size_t)(K + 1) * (AHI + 1) * (TH + 1), NEG), nxt; auto at = [&](int k, int a, int t) { return ((size_t)k * (AHI + 1) + a) * (TH + 1) + t; };
            cur[at(0, 0, 0)] = 0;
            for (int i = 0; i < n; i++) { nxt.assign(cur.size(), NEG); int Ai = C.H[i] * C.W[i]; int top = Ai == C.cap; LL Gi = (LL)1000 * gi[i] + boxG[i];
                int lo = max(C.bl[i], fix[i]), hi = C.bh[i];
                for (int k = 0; k <= K; k++) for (int a = 0; a <= AHI; a++) for (int t = 0; t <= TH; t++) { LL v = cur[at(k, a, t)]; if (v == NEG) continue;
                    for (int x = lo; x <= hi; x++) { int k2 = k + x, a2 = a + x * Ai, t2 = t + top * x; if (k2 > K || a2 > AHI || t2 > TH) break;
                        LL w = v + (LL)x * Gi; if (w > nxt[at(k2, a2, t2)]) nxt[at(k2, a2, t2)] = w; } }
                cur.swap(nxt); }
            for (int a = (int)(NZT + C.xmin); a <= AHI; a++) for (int t = C.alo; t <= TH; t++) { if (a < 0) continue; LL v = cur[at(K, a, t)]; if (v == NEG) continue; if (!boxDone || v > boxBest) { boxBest = v; boxDone = true; } }
            xfeas = boxDone; }
        else if (!C.xc.empty()) { bN = 0; for (int i = 0; i < n; i++) bN += (LL)(C.xc[i] - fix[i]) * gi[i]; bD = 1; xfeas = true; }   // v2: exact value at the pinned counts (fit checked above)
        else if (L == 0) { if (0 >= aLo && 0 <= aHi && 0 >= tLo && 0 <= tHi) { xfeas = true; bN = 0; bD = 1; } }
        else {
            for (int i = 0; i < n; i++) { consider({i}, 0, 0);
                for (int j = i + 1; j < n; j++) { for (int a = 0; a <= 2; a++) for (int t = 0; t <= 2; t++) if ((a > 0) + (t > 0) == 1) consider({i, j}, a, t);
                    for (int k = j + 1; k < n; k++) for (int a = 1; a <= 2; a++) for (int t = 1; t <= 2; t++) consider({i, j, k}, a, t); } }
        }
        if (!xfeas) { printf("CLOSED %s structure: no shape counts fit the area and area-cap windows\n", C.id.c_str()); nok++; fflush(stdout); continue; }
        LL xb9 = BOX ? boxBest + boxC : (LL)1000 * fixG + ceilDiv((LL)1000 * bN, bD);   // 1e-9 units, rounded up (v9: box = exact integer maximum)
        if (getenv("CHK_DEBUG")) fprintf(stderr, "  shape-count part %.6Lf\n", (long double)xb9 / 1e9L);
        total += xb9;
        for (auto& e : PRS) total += (LL)1000 * e[3] * e[4] * e[5];   // v5: + z M N (1e-9 units)
        if (C.evk >= 0) total -= (LL)1000 * C.evk * ((LL)C.evy[0] + C.evy[1]);   // v12: sum of even cells >= k on each side
        if (C.hasH) total += (LL)C.hy * (2100 * (LL)WexH - 1441300);   // v14
        LL rhs = (LL)1000 * need * ((LL)C.lam[0] + C.lam[1]);
        long double tl = (long double)total / 1e9L, rl = (long double)rhs / 1e9L, lsum = (long double)(C.lam[0] + C.lam[1]) / 1e6L;
        if (total < rhs) { printf("CLOSED %s bound %.6Lf < need %.6Lf (lam sum %.6Lf; per unit lam %.6Lf < %lld; node LP said %.6f) profiles %zu/%zu classes %zu/%zu fixed %zu window X %d..%d threads %d\n",
                                  C.id.c_str(), tl, rl, lsum, tl / lsum, need, C.upper, PR[0].size(), PR[1].size(), clsCnt[0].size(), clsCnt[1].size(), C.fx.size(), C.xmin, C.xmax, th); nok++; }
        else fail("bound " + to_string((double)tl) + " not below " + to_string((double)rl));
        fflush(stdout);
    }
    fclose(f);
    printf("RESULT closed %d, not verified %d\n", nok, nbad);
    return nbad ? 1 : 0;
}
