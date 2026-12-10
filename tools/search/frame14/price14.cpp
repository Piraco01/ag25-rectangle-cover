// price14: multithreaded pricing server for the K=14 profile LP (lp14mt.py drives it). L-meta-10025, step 4.
// Model = lp14.py v3 (class-aware point bound) plus two physical limits: a point has 24 zero cells, a line 20, so a
// pattern has at most that many excess cells; a cell's weight (multiplicity - 1) is at most K - 1.
// Protocol (text, stdin/stdout):
//   start: argv[1] = spec file "K cap budget emax0 emax1 n" + n lines "h w"; argv[2] = cores file.
//          prints "PROFILES s count" then count lines "e c_1..c_n", for s = 0, 1; then "READY".
//   "ITER all tol\n beta0 beta1\n cnt0 cnt1\n inc0[n]\n inc1[n]\n T\n" + T lines "y c_1..c_n" (tag dual, tag counts)
//     -> "COLS m" + m lines "s idx e sq rc ntags {c_1..c_n}*ntags", "END". all=1: every profile's best pattern.
//   "MAXV ..." same input -> "MAXV max0 max1" (max over profiles of best value + sum cfg inc: certificate repair).
//   "QUIT".
// Threads: the cores file is re-read at every ITER/MAXV (min with hardware - 1). BelowNormal priority.
// No thread_local in hot loops (MinGW emulates TLS: slow); per-thread data is passed by pointer.
#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef long long ll;
static int K, CAP, C2, BUDGET, EMAX[2], NSH, ALO, AHI; static vector<int> TOP; static vector<int> SH_H, SH_W, COST; static const int ZER[2] = {24, 20};
static string CORESF;
static int width(int i, int s) { return s == 0 ? SH_W[i] : SH_H[i]; }
struct Prof { vector<int> cfg; int e; unsigned availMask; vector<ll> nfeas; };   // nfeas[w]: feasible tag subs of weight w
static vector<Prof> PR[2];
struct Part { vector<int> parts; int a, len, q; unsigned mask; };
static vector<Part> PARTS[2];
static vector<vector<double>> SCORE0;   // SCORE0[p][e - a] for side 0 (class-aware); side 1 computed directly
// ---- class-packing minimum (generator version: heavy cells by memoised bin search, ones by water-filling)
static map<vector<int>, ll> MINSS_MEMO;
static ll fillOnes(vector<pair<int,int>> bins, int ones) {   // greedy unit placement: optimal for convex sum of squares
    for (int r = 0; r < ones; r++) {
        int bi = -1;
        for (int j = 0; j < 6; j++) if (bins[j].second < 4 && (bi < 0 || bins[j].first < bins[bi].first)) bi = j;
        if (bi < 0) return LLONG_MAX; bins[bi].first++; bins[bi].second++;
    }
    ll s = 0; for (auto& b : bins) s += (ll)b.first * b.first; return s;
}
static ll minssRec(const vector<int>& heavy, size_t i, vector<pair<int,int>>& bins, int ones, map<vector<int>, ll>& memo) {
    if (i == heavy.size()) return fillOnes(bins, ones);
    vector<int> key; key.push_back((int)i); vector<pair<int,int>> sb = bins; sort(sb.begin(), sb.end());
    for (auto& b : sb) { key.push_back(b.first); key.push_back(b.second); }
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    ll best = LLONG_MAX; set<pair<int,int>> tried;
    for (int j = 0; j < 6; j++) {
        if (bins[j].second >= 4 || tried.count(bins[j])) continue; tried.insert(bins[j]);
        bins[j].first += heavy[i]; bins[j].second++;
        best = min(best, minssRec(heavy, i + 1, bins, ones, memo));
        bins[j].first -= heavy[i]; bins[j].second--;
    }
    memo[key] = best; return best;
}
static ll MINSS(vector<int> heavy, int ones) {   // heavy desc
    vector<int> key = heavy; key.push_back(-ones);
    auto it = MINSS_MEMO.find(key); if (it != MINSS_MEMO.end()) return it->second;
    vector<pair<int,int>> bins(6, {0, 0}); map<vector<int>, ll> memo;
    ll v = minssRec(heavy, 0, bins, ones, memo); MINSS_MEMO[key] = v; return v;
}
static double gRowCls(int E, int q, ll m) {   // H(5, 5E/24, q - m/5 + E^2/2880)
    double t = q - m / 5.0 + E * (double)E / 2880.0, a = 5.0 * E / 24.0; return (5 * t - a * a) / (5 + 2 * a + t);
}
static double gCol(int F, int q) {   // H(25/6, 5F/24, q - F^2/25 + F^2/2400)
    double t = q - F * (double)F / 25.0 + F * (double)F / 2400.0, a = 5.0 * F / 24.0, n = 25.0 / 6.0; return (n * t - a * a) / (n + 2 * a + t);
}
static int readCores() {
    int hw = (int)thread::hardware_concurrency(); int c = hw - 1;
    FILE* f = fopen(CORESF.c_str(), "r"); if (f) { int v; if (fscanf(f, "%d", &v) == 1) c = v; fclose(f); }
    return max(1, min(c, hw - 1));
}
static void genProf(int s, int k, vector<int>& cfg, int w, int cost, int cnt, int nt) {
    if (k == NSH) { if (w >= ZER[s]) { Prof p; p.cfg = cfg; p.e = w - ZER[s]; PR[s].push_back(p); } return; }
    int wk = width(k, s);
    for (int v = 0; w + v * wk <= ZER[s] + EMAX[s] && cost + v * COST[k] <= BUDGET && cnt + v <= K && nt + v * TOP[k] <= AHI; v++) {
        cfg.push_back(v); genProf(s, k + 1, cfg, w + v * wk, cost + v * COST[k], cnt + v, nt + v * TOP[k]); cfg.pop_back();
    }
}
static void genParts(int s, int rem, int mx, vector<int>& acc, int a) {
    Part p; p.parts = acc; p.a = a; p.len = (int)acc.size(); p.q = 0; p.mask = 0;
    for (int w : acc) { p.q += w * w; p.mask |= 1u << w; }
    if (p.len <= ZER[s]) PARTS[s].push_back(p); else return;
    for (int w = min(rem, mx); w >= 2; w--) { acc.push_back(w); genParts(s, rem - w, w, acc, a + w); acc.pop_back(); }
}
// feasible tag counts per weight for a profile: sub-multisets of cfg, size m = w+1 >= 3, m - 1 <= e, opposite widths fit
static void feasCounts(int s, Prof& p) {
    int o = 1 - s, lim = ZER[o] + EMAX[o];
    vector<vector<ll>> dp(K + 1, vector<ll>(lim + 1, 0)); dp[0][0] = 1;
    for (int i = 0; i < NSH; i++) {
        if (!p.cfg[i]) continue; int wo = width(i, o);
        vector<vector<ll>> nd(K + 1, vector<ll>(lim + 1, 0));
        for (int m = 0; m <= K; m++) for (int x = 0; x <= lim; x++) if (dp[m][x])
            for (int v = 0; v <= p.cfg[i] && m + v <= K && x + v * wo <= lim; v++) nd[m + v][x + v * wo] += dp[m][x];
        dp.swap(nd);
    }
    p.nfeas.assign(K + 1, 0); p.availMask = 0;
    for (int m = 3; m <= K; m++) { int w = m - 1; if (w > p.e) break; for (int x = 0; x <= lim; x++) p.nfeas[w] += dp[m][x]; if (p.nfeas[w]) p.availMask |= 1u << w; }
}
struct Tag { vector<int> c; int m, oppw[2]; double y; };
struct Duals { double beta[2], cnt[2]; vector<double> inc[2]; vector<Tag> tags; };
struct Best { double val; int pi; double rc; int sq; vector<int> chosen; };   // chosen: per part, tag index or -1 (unseen)
static bool contains(const vector<int>& cfg, const vector<int>& sub) { for (size_t i = 0; i < cfg.size(); i++) if (sub[i] > cfg[i]) return false; return true; }
static void priceOne(int s, int idx, const Duals& D, Best* out) {
    const Prof& p = PR[s][idx]; int o = 1 - s; double sgn = s ? 1.0 : -1.0; int lim = ZER[o] + EMAX[o];
    double bw[16]; int bt[16]; ll seenCnt[16];
    for (int w = 0; w < 16; w++) { bw[w] = -1e300; bt[w] = -2; seenCnt[w] = 0; }
    for (size_t t = 0; t < D.tags.size(); t++) {
        const Tag& T = D.tags[t]; int w = T.m - 1;
        if (w < 2 || w > p.e || T.oppw[o] > lim || !contains(p.cfg, T.c)) continue;
        seenCnt[w]++; double u = sgn * T.y; if (u > bw[w]) { bw[w] = u; bt[w] = (int)t; }
    }
    unsigned avail = 0;
    for (int w = 2; w <= min(p.e, K - 1); w++) {
        if (p.nfeas[w] > seenCnt[w] && 0.0 > bw[w]) { bw[w] = 0.0; bt[w] = -1; }
        if (bt[w] != -2) avail |= 1u << w;
    }
    double incs = 0; for (int i = 0; i < NSH; i++) incs += p.cfg[i] * D.inc[s][i];
    double best = -1e300; int bp = -1, bsq = 0;
    for (size_t pi = 0; pi < PARTS[s].size(); pi++) {
        const Part& P = PARTS[s][pi]; if (P.a > p.e || (P.mask & ~avail)) continue;
        int ones = p.e - P.a; if (P.len + ones > ZER[s]) continue;
        double sc = s == 0 ? SCORE0[pi][ones] : gCol(p.e, P.q + ones);
        if (sc != sc) continue;
        double v = D.beta[s] * sc; for (int w : P.parts) v += bw[w];
        if (v > best) { best = v; bp = (int)pi; bsq = P.q + ones; }
    }
    out->pi = bp; out->val = best + incs; out->rc = -best - D.cnt[s] - incs; out->sq = bsq; out->chosen.clear();
    if (bp >= 0) for (int w : PARTS[s][bp].parts) out->chosen.push_back(bt[w]);
}
// a concrete unseen feasible sub of weight w (for a chosen unseen tag)
static bool findUnseen(int s, const Prof& p, int w, const set<vector<int>>& seen, vector<int>& sub, int i, int m, int x) {
    int o = 1 - s, lim = ZER[o] + EMAX[o];
    if (i == NSH) { if (m == w + 1 && !seen.count(sub)) return true; return false; }
    for (int v = 0; v <= p.cfg[i] && m + v <= w + 1 && x + v * width(i, o) <= lim; v++) {
        sub[i] = v; if (findUnseen(s, p, w, seen, sub, i + 1, m + v, x + v * width(i, o))) return true;
    }
    sub[i] = 0; return false;
}
static void runAll(const Duals& D, vector<Best>* res) {
    int th = readCores(); atomic<int> nxt(0); int tot = (int)(PR[0].size() + PR[1].size());
    auto work = [&]() {
        for (;;) { int j = nxt++; if (j >= tot) break; int s = j < (int)PR[0].size() ? 0 : 1; int idx = s ? j - (int)PR[0].size() : j;
            priceOne(s, idx, D, &res[s][idx]); }
    };
    vector<thread> T; for (int t = 0; t < th; t++) T.emplace_back(work); for (auto& t : T) t.join();
    fprintf(stderr, "price14: priced %d profiles on %d threads\n", tot, th);
}
static bool readDuals(Duals& D) {
    if (scanf("%lf %lf %lf %lf", &D.beta[0], &D.beta[1], &D.cnt[0], &D.cnt[1]) != 4) return false;
    for (int s = 0; s < 2; s++) { D.inc[s].assign(NSH, 0); for (int i = 0; i < NSH; i++) if (scanf("%lf", &D.inc[s][i]) != 1) return false; }
    int T; if (scanf("%d", &T) != 1) return false; D.tags.resize(T);
    for (int t = 0; t < T; t++) { Tag& g = D.tags[t]; g.c.assign(NSH, 0); if (scanf("%lf", &g.y) != 1) return false; g.m = 0; g.oppw[0] = g.oppw[1] = 0;
        for (int i = 0; i < NSH; i++) { if (scanf("%d", &g.c[i]) != 1) return false; g.m += g.c[i]; g.oppw[0] += g.c[i] * width(i, 0); g.oppw[1] += g.c[i] * width(i, 1); } }
    return true;
}
int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 3) { fprintf(stderr, "usage: price14 SPEC CORESFILE\n"); return 1; }
    CORESF = argv[2]; FILE* f = fopen(argv[1], "r"); if (!f) return 1;
    if (fscanf(f, "%d %d %d %d %d %d %d %d %d", &K, &CAP, &C2, &BUDGET, &EMAX[0], &EMAX[1], &NSH, &ALO, &AHI) != 9) return 1;
    SH_H.resize(NSH); SH_W.resize(NSH); COST.resize(NSH); TOP.resize(NSH);
    for (int i = 0; i < NSH; i++) { if (fscanf(f, "%d %d", &SH_H[i], &SH_W[i]) != 2) return 1; int ar = SH_H[i] * SH_W[i];
        TOP[i] = ar == CAP; COST[i] = TOP[i] ? 0 : C2 - ar; }
    fclose(f);
    auto t0 = chrono::steady_clock::now();
    for (int s = 0; s < 2; s++) { vector<int> cfg; genProf(s, 0, cfg, 0, 0, 0, 0); }
    for (int s = 0; s < 2; s++) { vector<int> acc; genParts(s, EMAX[s], K - 1, acc, 0); }
    { int th = readCores(); atomic<size_t> nxt(0); size_t tot = PR[0].size() + PR[1].size();
      auto work = [&]() { for (;;) { size_t j = nxt++; if (j >= tot) break; int s = j < PR[0].size() ? 0 : 1; feasCounts(s, PR[s][s ? j - PR[0].size() : j]); } };
      vector<thread> T; for (int t = 0; t < th; t++) T.emplace_back(work); for (auto& t : T) t.join(); }
    SCORE0.resize(PARTS[0].size());
    for (size_t pi = 0; pi < PARTS[0].size(); pi++) {   // memo is shared (map) -> single thread here
        const Part& P = PARTS[0][pi]; int maxOnes = min(EMAX[0] - P.a, ZER[0] - P.len);
        SCORE0[pi].assign(max(0, EMAX[0] - P.a) + 1, NAN);
        for (int ones = 0; ones <= maxOnes; ones++) { ll m = MINSS(P.parts, ones); if (m == LLONG_MAX) continue;
            SCORE0[pi][ones] = P.a + ones == 0 ? 0.0 : gRowCls(P.a + ones, P.q + ones, m); }
    }
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    fprintf(stderr, "price14: profiles %zu / %zu, partitions %zu / %zu, minss table %zu, setup %.1fs\n", PR[0].size(), PR[1].size(), PARTS[0].size(), PARTS[1].size(), MINSS_MEMO.size(), secs);
    for (int s = 0; s < 2; s++) {
        printf("PROFILES %d %zu\n", s, PR[s].size());
        for (auto& p : PR[s]) { printf("%d", p.e); for (int v : p.cfg) printf(" %d", v); printf("\n"); }
    }
    printf("READY\n"); fflush(stdout);
    char cmd[32];
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd, "QUIT")) break;
        bool isMax = !strcmp(cmd, "MAXV"); int all = 0; double tol = 1e-7;
        if (!isMax && scanf("%d %lf", &all, &tol) != 2) return 1;
        Duals D; if (!readDuals(D)) { fprintf(stderr, "price14: bad duals\n"); return 1; }
        vector<Best> res[2]; res[0].resize(PR[0].size()); res[1].resize(PR[1].size());
        runAll(D, res);
        if (isMax) {
            double mx[2] = {-1e300, -1e300};
            for (int s = 0; s < 2; s++) for (auto& b : res[s]) if (b.pi >= 0) mx[s] = max(mx[s], b.val);
            printf("MAXV %.15g %.15g\n", mx[0], mx[1]); fflush(stdout); continue;
        }
        set<vector<int>> seen; for (auto& t : D.tags) seen.insert(t.c);
        vector<string> lines;
        for (int s = 0; s < 2; s++) for (size_t i = 0; i < PR[s].size(); i++) {
            Best& b = res[s][i]; if (b.pi < 0 || (!all && b.rc >= -tol)) continue;
            const Part& P = PARTS[s][b.pi]; string L = to_string(s) + " " + to_string(i) + " " + to_string(PR[s][i].e) + " " + to_string(b.sq);
            char buf[64]; snprintf(buf, sizeof buf, " %.12g %zu", b.rc, P.parts.size()); L += buf;
            set<vector<int>> used;   // distinct unseen subs per pattern are not needed: one sub per weight is fine
            for (size_t k = 0; k < P.parts.size(); k++) {
                vector<int> sub;
                if (b.chosen[k] >= 0) sub = D.tags[b.chosen[k]].c;
                else { sub.assign(NSH, 0); if (!findUnseen(s, PR[s][i], P.parts[k], seen, sub, 0, 0, 0)) { fprintf(stderr, "price14: no unseen sub\n"); return 1; } }
                for (int v : sub) L += " " + to_string(v);
            }
            lines.push_back(L);
        }
        printf("COLS %zu\n", lines.size()); for (auto& L : lines) printf("%s\n", L.c_str()); printf("END\n"); fflush(stdout);
    }
    return 0;
}
