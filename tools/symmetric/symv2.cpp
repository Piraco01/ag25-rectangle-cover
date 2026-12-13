// symv2 v1d (2026-12-12): v1 + budget mode (v1b), bound before dominance (v1c), certified node splitting of open cases
// (v1d). Older versions kept as symv2_v1a_splitonly.cpp, symv2_v1b_budget.cpp, symv2_v1c_boundfirst.cpp. Soundness: REDUCTIONS.md.
// symv2 v1 (2026-12-12, Piraco01 with Claude): symmetric-cover pipeline, builder side. Idea of searching covers that are
// invariant under one affine map on this problem: motoki317 (#37904). Board, maximal rectangles and orbits as in our
// symcnf v1 / cone engine (Piraco01 with Claude). New here: zero-orbit bit masks, strict dominance, the normalizer of
// <g> as symmetry, a case split by the first orbit class, per-case dominance relative to the zeros the fixed orbit
// leaves, an exact weighted top-n bound with integer weights (certificate), and a short-clause CNF per open case.
//
// CLAIM decided: is there a set C of g-orbits of maximal rectangles, at most n_s orbits of each size s (SYMSPLIT),
// whose rectangles cover every zero? (A g-invariant cover with at most sum s*n_s rectangles and this split exists iff
// such a C exists: an invariant cover is a union of orbits; replacing each rectangle by a maximal one containing it,
// and so each orbit by the orbit of that maximal rectangle, keeps coverage and does not raise counts.)
// Reductions, each sound (proof sketches in REDUCTIONS.md, every one re-checked by symcheck from scratch):
//  R1 strict dominance: an orbit A with cov(A) a proper subset of cov(B), B of the same size, is never needed
//     (replace A by a maximal element above it). The kept set is invariant under the normalizer N.
//  R2 case split: N = collineations h with h g h^-1 in <g>; h maps g-invariant covers to g-invariant covers and
//     orbits to orbits of the same size. Classes = N-orbits of kept orbits, ordered by (popcount desc, size asc, min id).
//     Case i: C contains rep(i) and no orbit of an earlier class. Every C maps into exactly one case.
//  R3 case dominance: in case i, an allowed orbit A whose coverage of U = zeros not covered by rep(i) is contained in
//     that of an allowed B of the same size (strictly, or equal and B has the smaller id) is not needed.
//  R4 bound: integer weights y >= 0 on U; any C in case i satisfies sum_U y <= sum_s (sum of the top n'_s values
//     w(O) = y(cov(O) & U) over the case's kept orbits of size s). If this fails, case i has no cover.
// Every open case gets a CNF over its kept orbits only: one clause per zero orbit of U, at most n'_s per size
// (Sinz counter). UNSAT of every open CNF (LRAT, checked) + the checks of R1-R4 = no cover with this split.
//
// usage: SYMSPLIT=s:n,... symv2 q a b c d e f OUTDIR CORESFILE [STOPFILE]
#include <bits/stdc++.h>
#include <cstdarg>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef unsigned long long u64;
static const int W = 10;                         // up to 640 zero orbits
struct BS { u64 w[W]; };
static int Q, NP, NL, ZW;
static int ADDT[5][5], MULT[5][5];
static vector<u64> ON;                           // point -> mask of lines through it (bit j = line j)
static vector<pair<u64, u64>> MAXR;              // maximal all-zero rectangles (points mask, lines mask)
static inline int popc(u64 x) { return __builtin_popcountll(x); }
static void fieldInit() {
    for (int a = 0; a < Q; a++) for (int b = 0; b < Q; b++) {
        if (Q == 4) { ADDT[a][b] = a ^ b; int lg[4] = {-1, 0, 1, 2}, ex[3] = {1, 2, 3}; MULT[a][b] = (!a || !b) ? 0 : ex[(lg[a] + lg[b]) % 3]; }
        else { ADDT[a][b] = (a + b) % Q; MULT[a][b] = a * b % Q; } }
}
static void buildBoard() {                       // same board and closure as symcnf v1 (lines y = m x + b: id m*q+b; x = c: q*q+c)
    NP = Q * Q; NL = Q * Q + Q; ON.assign(NP, 0);
    for (int x = 0; x < Q; x++) for (int y = 0; y < Q; y++) { u64 r = 0;
        for (int m = 0; m < Q; m++) for (int b = 0; b < Q; b++) if (y == ADDT[MULT[m][x]][b]) r |= 1ULL << (m * Q + b);
        ON[x * Q + y] = r | 1ULL << (Q * Q + x); }
    u64 allL = (1ULL << NL) - 1, allP = (1ULL << NP) - 1;
    auto linesOff = [&](u64 pm) { u64 l = allL; for (int p = 0; p < NP; p++) if (pm >> p & 1) l &= ~ON[p]; return l; };
    auto pointsOff = [&](u64 lm) { u64 pm = 0; for (int p = 0; p < NP; p++) if (!(ON[p] & lm)) pm |= 1ULL << p; return pm; };
    set<u64> closed; vector<u64> st;
    for (int p = 0; p < NP; p++) { u64 c = pointsOff(linesOff(1ULL << p)); if (closed.insert(c).second) st.push_back(c); }
    while (!st.empty()) { u64 c = st.back(); st.pop_back();
        for (int p = 0; p < NP; p++) if (!(c >> p & 1)) { u64 lm = linesOff(c | 1ULL << p); if (!lm) continue; u64 d = pointsOff(lm); if (closed.insert(d).second) st.push_back(d); } }
    for (u64 c : closed) { u64 lm = linesOff(c); if (lm && c && c != allP) MAXR.push_back({c, lm}); }
    sort(MAXR.begin(), MAXR.end());
}
static u64 permMask(const vector<int>& g, u64 m) { u64 r = 0; while (m) { int b = __builtin_ctzll(m); m &= m - 1; r |= 1ULL << g[b]; } return r; }
static inline u64 rkey(u64 p, u64 l) { return p | (l << 25); }

// ---------------- shared state ----------------
static vector<int> gp, gl;                        // the map g on points, lines
static int ORD;
static vector<int> ZP, ZL, ZID;                   // zero -> point, line; cell -> zero id
static int NZ, NZO; static vector<int> ZORB; static vector<int> ZOSIZE; static vector<int> ZOREP;   // zero orbits
struct Orbit { vector<int> rects; int size; BS cov; int pop; pair<u64, u64> canon; };
static vector<Orbit> ORB;                         // ALL orbits, sorted by canonical rectangle
static int need[64];
static vector<char> kept;                         // R1 result (only orbits of needed sizes can be kept)
static vector<int> clsOf, clsPos; static vector<vector<int>> CLS; static vector<int> CREP;   // classes in case order
static string OUTD; static const char* CORES = nullptr; static const char* STOPF = nullptr;
static int readCores() { int c = 2; FILE* f = fopen(CORES, "r"); if (f) { if (fscanf(f, "%d", &c) != 1) c = 2; fclose(f); } return max(1, min(c, 64)); }
static bool stopNow() { if (!STOPF) return false; FILE* f = fopen(STOPF, "r"); if (f) { fclose(f); return true; } return false; }
static inline bool subsetOf(const BS& a, const BS& b) { for (int i = 0; i < ZW; i++) if (a.w[i] & ~b.w[i]) return false; return true; }
static inline bool equalBS(const BS& a, const BS& b) { for (int i = 0; i < ZW; i++) if (a.w[i] != b.w[i]) return false; return true; }
static inline int popBS(const BS& a) { int c = 0; for (int i = 0; i < ZW; i++) c += popc(a.w[i]); return c; }

// run f(i) for i in [0,n) on the cores-file thread count (re-read each chunk)
static void parFor(int n, const function<void(int)>& f) {
    atomic<int> next(0); int T = readCores(); vector<thread> th;
    for (int t = 0; t < T; t++) th.emplace_back([&]() { while (true) { int i = next.fetch_add(1); if (i >= n) break; f(i); } });
    for (auto& x : th) x.join();
}

// ---------------- nodes (v1d: certified deeper splitting) ----------------
// A node: case ci, path ("r", "r.3", "r.3.10", ...), fixed orbits F (rep(ci) first), caps nd, budget kb.
// allowed = (root: kept orbits of classes >= ci other than rep) or (base minus cand[0..j]): base = the parent's kept list,
// cand = the parent's kept orbits covering its branching zero orbit (in kept-list order), child j fixes cand[j] and bans
// cand[0..j-1]. Sound: an admissible set in the parent (inside its kept list, R3) covers the branching zero orbit with
// some kept orbit; with j = the first candidate it contains, it lies in child j.
struct Node { int ci; string path; vector<int> F; shared_ptr<const vector<int>> base, cand; int j = -1; int nd[64]; int kb; int depth; };
static bool BUDGET = false; static int KB = 0;
static string SPLITS; static int MAPA[6], KTOT;
static int DMAX = 4, LEAFMAX = 2500; static bool NOBOUND = false, NOGREEDY = false, ALLSAT = false;   // NOGREEDY: test hook (SYMTEST_NOGREEDY=1), greedy covers not used
   // NOBOUND: test hook (SYMTEST_NOBOUND=1), closes nothing by bound
static atomic<long long> S_nodes(0), S_closedAll(0), S_closedKept(0), S_open(0), S_branch(0), S_sat(0);
static mutex RECMU; static map<int, vector<pair<string, string>>> REC;
struct CaseInfo { int greedyBare = INT_MAX, greedyBareZ = 0; vector<int> greedyOrb; int maxClause = 0; long long nodes = 0, open = 0; };
static vector<CaseInfo> CI; static mutex CIMU;
static void addRec(int ci, const string& path, const string& block) { lock_guard<mutex> g(RECMU); REC[ci].push_back({path, block}); }
static string ffmt(const char* fmt, ...) { static thread_local char b[4096]; va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof b, fmt, ap); va_end(ap); return b; }
static void processNode(Node& N, vector<Node>& kids) {
    S_nodes++; int ci = N.ci; const int* nd = N.nd; int kb = N.kb;
    { lock_guard<mutex> g(CIMU); CI[ci].nodes++; }
    BS U; memset(&U, 0, sizeof U); for (int z = 0; z < NZO; z++) U.w[z >> 6] |= 1ULL << (z & 63);
    for (int o : N.F) for (int i = 0; i < ZW; i++) U.w[i] &= ~ORB[o].cov.w[i];
    int nU = popBS(U);
    vector<int> src;
    if (!N.base) { for (size_t o = 0; o < ORB.size(); o++) if (kept[o] && (int)o != N.F[0] && clsPos[clsOf[o]] >= ci) src.push_back((int)o); }
    else { unordered_set<int> ban(N.cand->begin(), N.cand->begin() + N.j + 1); for (int o : *N.base) if (!ban.count(o)) src.push_back(o); }
    vector<int> al; vector<BS> pj; vector<int> pp;
    for (int o : src) { int s = ORB[o].size; if (s >= 64 || s > kb || nd[s] <= 0) continue;
        BS b; for (int i = 0; i < W; i++) b.w[i] = (i < ZW) ? (ORB[o].cov.w[i] & U.w[i]) : 0; int c = popBS(b); if (!c) continue;
        al.push_back(o); pj.push_back(b); pp.push_back(c); }
    int n = (int)al.size();
    vector<vector<uint16_t>> BL(n); for (int i = 0; i < n; i++) for (int w = 0; w < ZW; w++) for (u64 m = pj[i].w[w]; m; m &= m - 1) BL[i].push_back((uint16_t)(w * 64 + __builtin_ctzll(m)));
    vector<int> ALL(n); iota(ALL.begin(), ALL.end(), 0);
    vector<int> Uz; for (int z = 0; z < NZO; z++) if (U.w[z >> 6] >> (z & 63) & 1) Uz.push_back(z);
    vector<int> sizes; for (int s = 1; s < 64; s++) if (nd[s] > 0 && s <= kb) sizes.push_back(s);
    auto pack = [&](const vector<vector<long long>>& vals, vector<int>& cnt) -> long long {
        int S = (int)sizes.size(); const long long NEG = LLONG_MIN / 4;
        vector<vector<long long>> best(S + 1, vector<long long>(kb + 1, NEG)); vector<vector<int>> ch(S + 1, vector<int>(kb + 1, 0)); best[0][0] = 0;
        for (int t = 0; t < S; t++) { int s = sizes[t]; int cap = min(nd[s], (int)vals[t].size()); vector<long long> pre(cap + 1, 0); for (int c = 1; c <= cap; c++) pre[c] = pre[c - 1] + vals[t][c - 1];
            for (int bb = 0; bb <= kb; bb++) { if (best[t][bb] == NEG) continue; for (int c = 0; c <= cap && bb + c * s <= kb; c++) { long long v = best[t][bb] + pre[c]; if (v > best[t + 1][bb + c * s]) { best[t + 1][bb + c * s] = v; ch[t + 1][bb + c * s] = c; } } } }
        int bb = 0; for (int b2 = 0; b2 <= kb; b2++) if (best[S][b2] > best[S][bb]) bb = b2; long long res = best[S][bb];
        cnt.assign(S, 0); for (int t = S; t >= 1; t--) { int c = ch[t][bb]; cnt[t - 1] = c; bb -= c * sizes[t - 1]; }
        return res; };
    vector<int> sizeIdx(64, -1); for (size_t t = 0; t < sizes.size(); t++) sizeIdx[sizes[t]] = (int)t;
    auto evalInt = [&](const vector<int>& idx, const vector<long long>& Y, long long& lhs, long long& rhs) {
        lhs = 0; for (int z : Uz) lhs += Y[z];
        vector<vector<long long>> vals(sizes.size());
        for (int k : idx) { long long w = 0; for (uint16_t z : BL[k]) w += Y[z]; vals[sizeIdx[ORB[al[k]].size]].push_back(w); }
        for (auto& v : vals) sort(v.begin(), v.end(), greater<long long>());
        vector<int> cnt; rhs = pack(vals, cnt); };
    auto closeBound = [&](const vector<int>& idx, vector<long long>& Ybest, long long& lhs, long long& rhs, double secs) {
        Ybest.assign(NZO, 0); for (int z : Uz) Ybest[z] = 1; evalInt(idx, Ybest, lhs, rhs); if (NOBOUND) return false; if (lhs > rhs || sizes.empty()) return lhs > rhs;
        vector<double> y(NZO, 0.0); for (int z : Uz) y[z] = 1.0; auto t0 = chrono::steady_clock::now();
        for (int it = 0; it < 400; it++) {
            vector<vector<pair<double, int>>> v(sizes.size());
            for (int k : idx) { double w = 0; for (uint16_t z : BL[k]) w += y[z]; v[sizeIdx[ORB[al[k]].size]].push_back({w, k}); }
            vector<vector<long long>> vals(sizes.size());
            for (size_t t = 0; t < sizes.size(); t++) { int lim = min((int)v[t].size(), nd[sizes[t]]); partial_sort(v[t].begin(), v[t].begin() + lim, v[t].end(), greater<pair<double, int>>()); v[t].resize(lim); for (auto& x : v[t]) vals[t].push_back(llround(x.first * 1e6)); }
            vector<int> cnt; pack(vals, cnt); vector<int> cz(NZO, 0);
            for (size_t t = 0; t < sizes.size(); t++) for (int c = 0; c < cnt[t]; c++) for (uint16_t z : BL[v[t][c].second]) cz[z]++;
            double step = 0.6 / sqrt(it + 1.0);
            for (int z : Uz) y[z] = max(0.0, y[z] + step * (1 - cz[z]));
            if (it % 5 == 4) { vector<long long> Y(NZO, 0); for (int z : Uz) Y[z] = llround(y[z] * 1000);
                long long l2, r2; evalInt(idx, Y, l2, r2); if (l2 > r2) { Ybest = Y; lhs = l2; rhs = r2; return true; } }
            if (chrono::duration<double>(chrono::steady_clock::now() - t0).count() > secs) break; }
        return false; };
    // greedy completion (near-miss data; a cover is a SAT answer)
    { BS cov; memset(&cov, 0, sizeof cov); for (int o : N.F) for (int w = 0; w < ZW; w++) cov.w[w] |= ORB[o].cov.w[w];
        int left[64]; memcpy(left, nd, sizeof left); int bl = kb; vector<int> ch = N.F;
        while (true) { int best = -1; double bg = 0; for (int k = 0; k < n; k++) { int s = ORB[al[k]].size; if (left[s] <= 0 || s > bl) continue; int g = 0; for (int w = 0; w < ZW; w++) g += popc(pj[k].w[w] & ~cov.w[w]); double r = (double)g / s; if (g > 0 && r > bg) { bg = r; best = k; } }
            if (best < 0) break; for (int w = 0; w < ZW; w++) cov.w[w] |= pj[best].w[w]; left[ORB[al[best]].size]--; bl -= ORB[al[best]].size; ch.push_back(al[best]); }
        int bare = NZO - popBS(cov), bz = 0; for (int z = 0; z < NZO; z++) if (!(cov.w[z >> 6] >> (z & 63) & 1)) bz += ZOSIZE[z];
        { lock_guard<mutex> g(CIMU); if (bare < CI[ci].greedyBare) { CI[ci].greedyBare = bare; CI[ci].greedyBareZ = bz; CI[ci].greedyOrb = ch; } }
        if (bare == 0 && !NOGREEDY) {
            string fn = OUTD + ffmt("/cases/case_%05d_%s.sat.json", ci, N.path.c_str()); FILE* f = fopen(fn.c_str(), "w");
            fprintf(f, "{\"tool\": \"symv2_greedy\", \"split\": \"%s\", \"q\": %d, \"map\": [%d, %d, %d, %d, %d, %d], \"K\": %d, \"case\": %d, \"node\": \"%s\", \"status\": \"SATISFIABLE\", \"covers_found\": 1, \"covers\": [[",
                    SPLITS.c_str(), Q, MAPA[0], MAPA[1], MAPA[2], MAPA[3], MAPA[4], MAPA[5], KTOT, ci, N.path.c_str());
            bool first = true; for (int o : ch) for (int r : ORB[o].rects) { fprintf(f, "%s[%llu, %llu]", first ? "" : ", ", MAXR[r].first, MAXR[r].second); first = false; }
            fprintf(f, "]]}\n"); fclose(f); addRec(ci, N.path, ffmt("node %s allowed %d U %d\nstatus SAT\n", N.path.c_str(), n, nU)); S_sat++; return; } }
    string hdr = ffmt("node %s allowed %d U %d\n", N.path.c_str(), n, nU);
    auto weightsLine = [&](const vector<long long>& Y) { string s = "weights"; for (int z : Uz) s += ffmt(" %d:%lld", z, Y[z]); return s + "\n"; };
    { vector<long long> Y; long long lhs, rhs;
        if (closeBound(ALL, Y, lhs, rhs, 2.0)) { addRec(ci, N.path, hdr + "kept ALL\n" + ffmt("status CLOSED_BOUND lhs %lld rhs %lld\n", lhs, rhs) + weightsLine(Y)); S_closedAll++; return; } }
    // R3 dominance
    vector<char> rem(n, 0);
    { map<int, vector<vector<int>>> bucket; auto key = [&](int i) { return BUDGET ? 0 : ORB[al[i]].size; };
        for (int i = 0; i < n; i++) { auto& v = bucket[key(i)]; if (v.empty()) v.assign(NZO, {}); for (uint16_t z : BL[i]) v[z].push_back(i); }
        for (int i = 0; i < n; i++) { auto& v = bucket[key(i)]; int bz = -1; size_t bn = SIZE_MAX; int si = ORB[al[i]].size;
            for (uint16_t z : BL[i]) if (v[z].size() < bn) { bn = v[z].size(); bz = z; }
            for (int j : v[bz]) { if (j == i) continue; int sj = ORB[al[j]].size; if (sj > si || pp[j] < pp[i]) continue;
                bool eq = pp[j] == pp[i] && equalBS(pj[i], pj[j]); if (!eq && !subsetOf(pj[i], pj[j])) continue; if (eq && sj == si && !(al[j] < al[i])) continue;
                rem[i] = 1; break; } } }
    vector<int> K; for (int i = 0; i < n; i++) if (!rem[i]) K.push_back(i);
    string keptLine = "kept"; for (int k : K) keptLine += " " + to_string(al[k]); keptLine += "\n";
    vector<long long> Y; long long lhs, rhs;
    if (closeBound(K, Y, lhs, rhs, 3.0)) { addRec(ci, N.path, hdr + keptLine + ffmt("status CLOSED_BOUND lhs %lld rhs %lld\n", lhs, rhs) + weightsLine(Y)); S_closedKept++; return; }
    if ((int)K.size() <= LEAFMAX || N.depth >= DMAX) {
        // CNF leaf: vars 1..|K|; clause per zero orbit of U; split: Sinz per size; budget: weighted counter
        vector<vector<int>> cls; int mx = 0;
        for (int z : Uz) { vector<int> c; for (size_t v = 0; v < K.size(); v++) if (pj[K[v]].w[z >> 6] >> (z & 63) & 1) c.push_back((int)v + 1); mx = max(mx, (int)c.size()); cls.push_back(c); }
        int nv = (int)K.size();
        if (!BUDGET) {
            for (int s : sizes) { vector<int> X; for (size_t v = 0; v < K.size(); v++) if (ORB[al[K[v]]].size == s) X.push_back((int)v + 1);
                int m = (int)X.size(), k = nd[s]; if (m <= k) continue;
                vector<vector<int>> S(m, vector<int>(k + 1, 0)); for (int i = 0; i < m - 1; i++) for (int j = 1; j <= k; j++) S[i][j] = ++nv;
                cls.push_back({-X[0], S[0][1]}); for (int j = 2; j <= k; j++) cls.push_back({-S[0][j]});
                for (int i = 1; i < m - 1; i++) { cls.push_back({-X[i], S[i][1]}); cls.push_back({-S[i - 1][1], S[i][1]});
                    for (int j = 2; j <= k; j++) { cls.push_back({-X[i], -S[i - 1][j - 1], S[i][j]}); cls.push_back({-S[i - 1][j], S[i][j]}); }
                    cls.push_back({-X[i], -S[i - 1][k]}); }
                cls.push_back({-X[m - 1], -S[m - 2][k]}); }
        } else {
            int m = (int)K.size(); long long tw = 0; vector<int> w(m); for (int i = 0; i < m; i++) { w[i] = ORB[al[K[i]]].size; tw += w[i]; }
            if (tw > kb && m >= 2) {
                vector<vector<int>> S(m - 1, vector<int>(kb + 1, 0)); for (int i = 0; i < m - 1; i++) for (int j = 1; j <= kb; j++) S[i][j] = ++nv;
                for (int j = 1; j <= min(w[0], kb); j++) cls.push_back({-1, S[0][j]});
                for (int i = 1; i < m - 1; i++) { int x = i + 1;
                    for (int j = 1; j <= kb; j++) cls.push_back({-S[i - 1][j], S[i][j]});
                    for (int j = 1; j <= min(w[i], kb); j++) cls.push_back({-x, S[i][j]});
                    for (int j = 1; j + w[i] <= kb; j++) cls.push_back({-x, -S[i - 1][j], S[i][j + w[i]]});
                    cls.push_back({-x, -S[i - 1][kb - w[i] + 1]}); }
                cls.push_back({-m, -S[m - 2][kb - w[m - 1] + 1]}); }
        }
        string fn = OUTD + ffmt("/cases/case_%05d_%s.cnf", ci, N.path.c_str());
        FILE* f = fopen(fn.c_str(), "wb"); setvbuf(f, nullptr, _IOFBF, 1 << 20);
        fprintf(f, "c symv2 case %d node %s\np cnf %d %zu\n", ci, N.path.c_str(), nv, cls.size());
        for (auto& c : cls) { for (int x : c) fprintf(f, "%d ", x); fprintf(f, "0\n"); } fclose(f);
        fn = OUTD + ffmt("/cases/case_%05d_%s.map", ci, N.path.c_str()); f = fopen(fn.c_str(), "w");
        for (int o : N.F) { fprintf(f, "fixed %d %d", o, ORB[o].size); for (int r : ORB[o].rects) fprintf(f, " %llu %llu", MAXR[r].first, MAXR[r].second); fprintf(f, "\n"); }
        for (size_t v = 0; v < K.size(); v++) { int o = al[K[v]]; fprintf(f, "%zu %d %d", v + 1, o, ORB[o].size); for (int r : ORB[o].rects) fprintf(f, " %llu %llu", MAXR[r].first, MAXR[r].second); fprintf(f, "\n"); }
        fclose(f);
        addRec(ci, N.path, hdr + keptLine + ffmt("status OPEN lhs %lld rhs %lld\n", lhs, rhs)); S_open++;
        { lock_guard<mutex> g(CIMU); CI[ci].open++; CI[ci].maxClause = max(CI[ci].maxClause, mx); }
        return; }
    // branch on the zero orbit of U with the fewest kept candidates (ties: smallest id)
    int bz = -1, bc = INT_MAX; for (int z : Uz) { int c = 0; for (int k : K) if (pj[k].w[z >> 6] >> (z & 63) & 1) c++; if (c < bc) { bc = c; bz = z; } }
    auto base = make_shared<vector<int>>(); for (int k : K) base->push_back(al[k]);
    auto cand = make_shared<vector<int>>(); for (int k : K) if (pj[k].w[bz >> 6] >> (bz & 63) & 1) cand->push_back(al[k]);
    addRec(ci, N.path, hdr + keptLine + ffmt("status BRANCH z %d children %zu\n", bz, cand->size())); S_branch++;
    for (size_t j = 0; j < cand->size(); j++) { Node c; c.ci = ci; c.path = N.path + "." + to_string(j); c.F = N.F; c.F.push_back((*cand)[j]);
        c.base = base; c.cand = cand; c.j = (int)j; memcpy(c.nd, N.nd, sizeof c.nd); int s = ORB[(*cand)[j]].size; c.nd[s]--; c.kb = N.kb - s; c.depth = N.depth + 1;
        kids.push_back(move(c)); }
}

int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 10) { fprintf(stderr, "usage: SYMSPLIT=s:n,... symv2 q a b c d e f OUTDIR CORESFILE [STOPFILE]\n"); return 1; }
    Q = atoi(argv[1]); int A[6]; for (int i = 0; i < 6; i++) A[i] = atoi(argv[2 + i]); OUTD = argv[8]; CORES = argv[9]; STOPF = argc > 10 ? argv[10] : nullptr;
    if (!(Q == 2 || Q == 3 || Q == 4 || Q == 5)) { fprintf(stderr, "q must be 2..5\n"); return 1; }
    for (int i = 0; i < 6; i++) if (A[i] < 0 || A[i] >= Q) { fprintf(stderr, "map entries must be 0..q-1\n"); return 1; }
    fieldInit();
    int det = ADDT[MULT[A[0]][A[3]]][Q == 4 ? MULT[A[1]][A[2]] : (Q - MULT[A[1]][A[2]]) % Q];
    if (!det) { fprintf(stderr, "map is singular\n"); return 1; }
    const char* sp = getenv("SYMSPLIT"); if (!sp) { fprintf(stderr, "SYMSPLIT is required\n"); return 1; }
    memset(need, 0, sizeof need); int K = 0;
    if (sp[0] == 'K' && sp[1] == '=') { BUDGET = true; K = atoi(sp + 2); if (K < 1 || K > 200) { fprintf(stderr, "bad budget\n"); return 1; } for (int s2 = 1; s2 < 64; s2++) need[s2] = K / s2; }
    else { string t = sp; for (char& ch : t) if (ch == ',') ch = ' '; istringstream ss(t); string tok;
        while (ss >> tok) { int s2, nn; if (sscanf(tok.c_str(), "%d:%d", &s2, &nn) != 2 || s2 < 1 || s2 >= 64 || nn < 0) { fprintf(stderr, "bad SYMSPLIT %s\n", tok.c_str()); return 1; } need[s2] = nn; K += s2 * nn; } }
    KB = K;
    SPLITS = sp; KTOT = K; for (int i = 0; i < 6; i++) MAPA[i] = A[i];
    auto T0 = chrono::steady_clock::now(); auto el = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - T0).count(); };
    buildBoard();
    gp.assign(NP, 0); gl.assign(NL, 0);
    for (int x = 0; x < Q; x++) for (int y = 0; y < Q; y++) gp[x * Q + y] = ADDT[ADDT[MULT[A[0]][x]][MULT[A[1]][y]]][A[4]] * Q + ADDT[ADDT[MULT[A[2]][x]][MULT[A[3]][y]]][A[5]];
    map<u64, int> lineOf; vector<u64> LP(NL, 0); for (int j = 0; j < NL; j++) { for (int p = 0; p < NP; p++) if (ON[p] >> j & 1) LP[j] |= 1ULL << p; lineOf[LP[j]] = j; }
    auto lineImage = [&](const vector<int>& pp) { vector<int> r(NL); for (int j = 0; j < NL; j++) { auto it = lineOf.find(permMask(pp, LP[j])); if (it == lineOf.end()) return vector<int>(); r[j] = it->second; } return r; };
    gl = lineImage(gp); if (gl.empty()) { fprintf(stderr, "FATAL: map is not a collineation\n"); return 2; }
    { vector<int> c = gp; ORD = 1; while (true) { bool id = true; for (int p = 0; p < NP; p++) if (c[p] != p) id = false; if (id) break; vector<int> d(NP); for (int p = 0; p < NP; p++) d[p] = gp[c[p]]; c = d; ORD++; } }
    // zeros and zero orbits (ids by smallest zero)
    ZID.assign(NP * NL, -1); NZ = 0; for (int p = 0; p < NP; p++) for (int l = 0; l < NL; l++) if (!(ON[p] >> l & 1)) { ZID[p * NL + l] = NZ++; ZP.push_back(p); ZL.push_back(l); }
    ZORB.assign(NZ, -1); NZO = 0;
    for (int z = 0; z < NZ; z++) if (ZORB[z] < 0) { int c = z, sz = 0; do { ZORB[c] = NZO; sz++; c = ZID[gp[ZP[c]] * NL + gl[ZL[c]]]; } while (c != z); ZOSIZE.push_back(sz); ZOREP.push_back(z); NZO++; }
    if (NZO > 64 * W) { fprintf(stderr, "too many zero orbits\n"); return 1; }
    ZW = (NZO + 63) / 64;
    // orbits of maximal rectangles, sorted by canonical rectangle
    unordered_map<u64, int> idx; idx.reserve(MAXR.size() * 2); for (size_t r = 0; r < MAXR.size(); r++) idx[rkey(MAXR[r].first, MAXR[r].second)] = (int)r;
    vector<int> orbOf(MAXR.size(), -1);
    for (size_t r = 0; r < MAXR.size(); r++) { if (orbOf[r] >= 0) continue;
        Orbit O; memset(&O.cov, 0, sizeof O.cov); pair<u64, u64> cur = MAXR[r]; O.canon = cur;
        while (true) { auto it = idx.find(rkey(cur.first, cur.second)); if (it == idx.end()) { fprintf(stderr, "FATAL: image of a maximal rectangle is not maximal\n"); return 2; }
            int k = it->second; if (orbOf[k] >= 0) break; orbOf[k] = (int)ORB.size(); O.rects.push_back(k); O.canon = min(O.canon, MAXR[k]);
            for (u64 pm = cur.first; pm; pm &= pm - 1) { int p = __builtin_ctzll(pm); for (u64 lm = cur.second; lm; lm &= lm - 1) { int l = __builtin_ctzll(lm); int z = ZID[p * NL + l]; if (z < 0) { fprintf(stderr, "FATAL: not all-zero\n"); return 2; } int zo = ZORB[z]; O.cov.w[zo >> 6] |= 1ULL << (zo & 63); } }
            cur = {permMask(gp, cur.first), permMask(gl, cur.second)}; }
        O.size = (int)O.rects.size(); O.pop = popBS(O.cov); ORB.push_back(O); }
    sort(ORB.begin(), ORB.end(), [](const Orbit& a, const Orbit& b) { return a.canon < b.canon; });
    unordered_map<u64, int> orbOfRect; orbOfRect.reserve(MAXR.size() * 2);
    for (size_t o = 0; o < ORB.size(); o++) for (int r : ORB[o].rects) orbOfRect[rkey(MAXR[r].first, MAXR[r].second)] = (int)o;
    fprintf(stderr, "[%.1fs] q=%d map (%d %d|%d %d)+(%d,%d) order %d: %zu maximal rectangles, %zu orbits, %d zero orbits (%d words); split %s (K=%d)\n",
            el(), Q, A[0], A[1], A[2], A[3], A[4], A[5], ORD, MAXR.size(), ORB.size(), NZO, ZW, sp, K);
    // R1 strict dominance within each needed size
    int NO = (int)ORB.size(); kept.assign(NO, 0);
    // test hook SYMUNIVERSE=file: only orbits containing a listed maximal rectangle ("pmask lmask" lines) are used.
    // The file must be closed under the normalizer (symcheck re-derives everything from the same file).
    vector<char> inUni(NO, 1);
    if (getenv("SYMUNIVERSE")) { map<pair<u64, u64>, int> rorb; for (int o = 0; o < NO; o++) for (int r : ORB[o].rects) rorb[MAXR[r]] = o;
        fill(inUni.begin(), inUni.end(), 0); FILE* uf = fopen(getenv("SYMUNIVERSE"), "r"); if (!uf) { fprintf(stderr, "no universe file\n"); return 1; }
        unsigned long long a, b; int nl = 0; while (fscanf(uf, "%llu %llu", &a, &b) == 2) { auto it = rorb.find({a, b}); if (it == rorb.end()) { fprintf(stderr, "universe rect not maximal\n"); return 1; } inUni[it->second] = 1; nl++; }
        fclose(uf); fprintf(stderr, "universe: %d rectangles listed\n", nl); }
    vector<int> cand; for (int o = 0; o < NO; o++) if (ORB[o].size < 64 && need[ORB[o].size] > 0 && inUni[o]) cand.push_back(o);
    map<int, vector<vector<int>>> bk; for (int o : cand) { auto& v = bk[BUDGET ? 0 : ORB[o].size]; if (v.empty()) v.assign(NZO, {}); for (int z = 0; z < NZO; z++) if (ORB[o].cov.w[z >> 6] >> (z & 63) & 1) v[z].push_back(o); }
    vector<char> dom(NO, 0);
    parFor((int)cand.size(), [&](int i) { int o = cand[i]; auto& v = bk.at(BUDGET ? 0 : ORB[o].size); int bz = -1; size_t bn = SIZE_MAX;
        for (int z = 0; z < NZO; z++) if ((ORB[o].cov.w[z >> 6] >> (z & 63) & 1) && v[z].size() < bn) { bn = v[z].size(); bz = z; }
        if (bz < 0) { dom[o] = 1; return; }   // covers nothing
        for (int b : v[bz]) { if (b == o || ORB[b].size > ORB[o].size || !subsetOf(ORB[o].cov, ORB[b].cov)) continue;
            if (ORB[b].pop > ORB[o].pop || ORB[b].size < ORB[o].size) { dom[o] = 1; return; } } });
    int nKept = 0; for (int o : cand) if (!dom[o]) { kept[o] = 1; nKept++; }
    fprintf(stderr, "[%.1fs] R1: %zu orbits of the needed sizes, %d kept after strict dominance\n", el(), cand.size(), nKept);
    // normalizer of <g>: collineations h with h g h^-1 in <g>
    vector<vector<int>> gpow(ORD); { vector<int> c(NP); iota(c.begin(), c.end(), 0); for (int k = 0; k < ORD; k++) { gpow[k] = c; vector<int> d(NP); for (int p = 0; p < NP; p++) d[p] = gp[c[p]]; c = d; } }
    int FROB[4] = {0, 1, 3, 2};
    vector<vector<int>> NP_, NL_; vector<array<int, 7>> NPAR;
    for (int m0 = 0; m0 < Q; m0++) for (int m1 = 0; m1 < Q; m1++) for (int m2 = 0; m2 < Q; m2++) for (int m3 = 0; m3 < Q; m3++) {
        int dt = ADDT[MULT[m0][m3]][Q == 4 ? MULT[m1][m2] : (Q - MULT[m1][m2]) % Q]; if (!dt) continue;
        for (int t0 = 0; t0 < Q; t0++) for (int t1 = 0; t1 < Q; t1++) for (int fr = 0; fr < (Q == 4 ? 2 : 1); fr++) {
            vector<int> h(NP);
            for (int x = 0; x < Q; x++) for (int y = 0; y < Q; y++) { int X = fr ? FROB[x] : x, Y = fr ? FROB[y] : y;
                h[x * Q + y] = ADDT[ADDT[MULT[m0][X]][MULT[m1][Y]]][t0] * Q + ADDT[ADDT[MULT[m2][X]][MULT[m3][Y]]][t1]; }
            vector<int> hi(NP); for (int p = 0; p < NP; p++) hi[h[p]] = p;
            vector<int> conj(NP); for (int p = 0; p < NP; p++) conj[p] = h[gp[hi[p]]];
            bool ok = false; for (int k = 1; k < ORD || (ORD == 1 && k == 1); k++) { if (ORD == 1) { ok = true; break; } if (conj == gpow[k]) { ok = true; break; } }
            if (!ok) continue;
            vector<int> hl = lineImage(h); if (hl.empty()) { fprintf(stderr, "FATAL: affine map not a collineation\n"); return 2; }
            NP_.push_back(h); NL_.push_back(hl); NPAR.push_back({m0, m1, m2, m3, t0, t1, fr}); } }
    int NN = (int)NP_.size();
    // generators: add elements until the generated group has all NN elements
    vector<int> gens; { set<vector<int>> grp; vector<int> idp(NP); iota(idp.begin(), idp.end(), 0); grp.insert(idp);
        mt19937 rng(12345); vector<int> order(NN); iota(order.begin(), order.end(), 0); shuffle(order.begin(), order.end(), rng);
        for (int e : order) { if ((int)grp.size() == NN) break; if (grp.count(NP_[e])) continue; gens.push_back(e);
            vector<vector<int>> st(grp.begin(), grp.end()); while (!st.empty()) { auto a = st.back(); st.pop_back();
                for (int gi : gens) { vector<int> b(NP); for (int p = 0; p < NP; p++) b[p] = NP_[gi][a[p]]; if (grp.insert(b).second) st.push_back(b); } } }
        if ((int)grp.size() != NN) { fprintf(stderr, "FATAL: generators do not give the normalizer\n"); return 2; } }
    // classes: union-find of kept orbits under the generators
    vector<int> par(NO); iota(par.begin(), par.end(), 0); function<int(int)> fd = [&](int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; };
    for (int gi : gens) for (int o = 0; o < NO; o++) if (kept[o]) {
        auto r = ORB[o].canon; u64 p2 = permMask(NP_[gi], r.first), l2 = permMask(NL_[gi], r.second);
        auto it = orbOfRect.find(rkey(p2, l2)); if (it == orbOfRect.end()) { fprintf(stderr, "FATAL: image not maximal\n"); return 2; }
        int o2 = it->second; if (!kept[o2] || ORB[o2].size != ORB[o].size || ORB[o2].pop != ORB[o].pop) { fprintf(stderr, "FATAL: symmetry does not preserve kept/size/pop\n"); return 2; }
        int a = fd(o), b = fd(o2); if (a != b) par[max(a, b)] = min(a, b); }
    map<int, vector<int>> groups; for (int o = 0; o < NO; o++) if (kept[o]) groups[fd(o)].push_back(o);
    for (auto& g : groups) CLS.push_back(g.second);   // members ascending; min id = groups key
    sort(CLS.begin(), CLS.end(), [](const vector<int>& a, const vector<int>& b) { const Orbit &x = ORB[a[0]], &y = ORB[b[0]];
        if (x.pop != y.pop) return x.pop > y.pop; if (x.size != y.size) return x.size < y.size; return a[0] < b[0]; });
    clsOf.assign(NO, -1); clsPos.assign(CLS.size(), 0); CREP.clear();
    for (size_t c = 0; c < CLS.size(); c++) { for (int o : CLS[c]) clsOf[o] = (int)c; clsPos[c] = (int)c; CREP.push_back(CLS[c][0]); }
    fprintf(stderr, "[%.1fs] normalizer: %d elements (%zu generators); %zu classes = cases\n", el(), NN, gens.size(), CLS.size());
    // model file
#ifdef _WIN32
    CreateDirectoryA(OUTD.c_str(), nullptr);
#endif
    { std::error_code ec; std::filesystem::remove_all(OUTD + "/cases", ec); std::filesystem::create_directories(OUTD + "/cases", ec); }
#ifdef _WIN32
#endif
    { FILE* f = fopen((OUTD + "/model.txt").c_str(), "w");
        fprintf(f, "symv2 v1 model\nq %d map %d %d %d %d %d %d order %d split %s K %d\n", Q, A[0], A[1], A[2], A[3], A[4], A[5], ORD, sp, K);
        fprintf(f, "rects %zu orbits %d zeroorbits %d normalizer %d\n", MAXR.size(), NO, NZO, NN);
        for (int gi : gens) { auto& P = NPAR[gi]; fprintf(f, "gen %d %d %d %d %d %d %d\n", P[0], P[1], P[2], P[3], P[4], P[5], P[6]); }
        for (int o = 0; o < NO; o++) if (ORB[o].size < 64 && need[ORB[o].size] > 0) fprintf(f, "orbit %d size %d pop %d kept %d class %d canon %llu %llu\n", o, ORB[o].size, ORB[o].pop, (int)kept[o], clsOf[o], ORB[o].canon.first, ORB[o].canon.second);
        for (size_t c = 0; c < CLS.size(); c++) fprintf(f, "class %zu rep %d members %zu pop %d size %d\n", c, CREP[c], CLS[c].size(), ORB[CREP[c]].pop, ORB[CREP[c]].size);
        fclose(f); }
    // nodes: case roots, children pushed on a LIFO stack (depth first keeps the frontier small)
    NOBOUND = getenv("SYMTEST_NOBOUND") != nullptr; NOGREEDY = getenv("SYMTEST_NOGREEDY") != nullptr; ALLSAT = getenv("SYMALLSAT") != nullptr; if (getenv("SYMDEPTH")) DMAX = atoi(getenv("SYMDEPTH")); if (getenv("SYMLEAF")) LEAFMAX = atoi(getenv("SYMLEAF"));
    int NCs = (int)CLS.size(); CI.assign(NCs, CaseInfo());
    deque<Node> QU; mutex qm; int active = 0; atomic<bool> stopped(false);
    for (int ci = NCs - 1; ci >= 0; ci--) { Node r; r.ci = ci; r.path = "r"; r.F = {CREP[ci]}; memcpy(r.nd, need, sizeof r.nd); r.nd[ORB[CREP[ci]].size]--; r.kb = KB - ORB[CREP[ci]].size; r.depth = 0; QU.push_back(move(r)); }
    auto worker = [&](int tid) { while (true) {
            if (stopNow()) { stopped = true; return; }
            if (S_sat.load() > 0 && !ALLSAT) return;   // one cover answers the question (SYMALLSAT=1 keeps going)
            if (tid >= readCores()) { { lock_guard<mutex> g(qm); if (QU.empty() && active == 0) return; } this_thread::sleep_for(chrono::milliseconds(500)); continue; }
            Node nd; bool got = false;
            { lock_guard<mutex> g(qm); if (QU.empty()) { if (active == 0) return; } else { nd = move(QU.back()); QU.pop_back(); active++; got = true; } }
            if (!got) { this_thread::sleep_for(chrono::milliseconds(50)); continue; }
            vector<Node> kids; processNode(nd, kids);
            { lock_guard<mutex> g(qm); for (auto it = kids.rbegin(); it != kids.rend(); ++it) QU.push_back(move(*it)); active--; } } };
    int TMAX = max(1, (int)thread::hardware_concurrency() - 1); vector<thread> th; for (int t = 0; t < TMAX; t++) th.emplace_back(worker, t);
    double lastP = el();
    while (true) { this_thread::sleep_for(chrono::milliseconds(200)); bool fin; size_t qs; { lock_guard<mutex> g(qm); fin = QU.empty() && active == 0; qs = QU.size(); }
        if (fin || stopped.load() || (S_sat.load() > 0 && !ALLSAT)) break;
        if (el() - lastP > 60) { lastP = el(); fprintf(stderr, "[%.0fs] nodes %lld (closed %lld + %lld, open %lld, branch %lld, sat %lld), stack %zu\n", el(), S_nodes.load(), S_closedAll.load(), S_closedKept.load(), S_open.load(), S_branch.load(), S_sat.load(), qs); } }
    for (auto& t : th) t.join();
    // case files: header + node blocks sorted by path
    for (int ci = 0; ci < NCs; ci++) { auto& v = REC[ci]; sort(v.begin(), v.end());
        FILE* f = fopen((OUTD + ffmt("/cases/case_%05d.txt", ci)).c_str(), "w"); fprintf(f, "case %d rep %d repsize %d nodes %zu\n", ci, CREP[ci], ORB[CREP[ci]].size, v.size());
        for (auto& p : v) fputs(p.second.c_str(), f); fclose(f); }
    int bestBare = INT_MAX; for (auto& c : CI) bestBare = min(bestBare, c.greedyBare);
    { FILE* f = fopen((OUTD + "/summary.txt").c_str(), "w");
        fprintf(f, "symv2 v1d q %d map %d %d %d %d %d %d split %s K %d\ncases %d nodes %lld closed_all %lld closed_kept %lld open %lld branch %lld sat %lld%s\n", Q, A[0], A[1], A[2], A[3], A[4], A[5], sp, K, NCs,
                S_nodes.load(), S_closedAll.load(), S_closedKept.load(), S_open.load(), S_branch.load(), S_sat.load(), stopped ? " STOPPED" : "");
        for (int i = 0; i < NCs; i++) fprintf(f, "case %d nodes %lld open %lld maxclause %d greedybare %d\n", i, CI[i].nodes, CI[i].open, CI[i].maxClause, CI[i].greedyBare);
        fclose(f); }
    { FILE* f = fopen((OUTD + "/nearmiss.jsonl").c_str(), "w");
        vector<int> ord(NCs); iota(ord.begin(), ord.end(), 0); sort(ord.begin(), ord.end(), [](int a, int b) { return CI[a].greedyBare < CI[b].greedyBare; });
        for (size_t t = 0; t < min<size_t>(20, ord.size()); t++) { auto& c = CI[ord[t]]; if (c.greedyOrb.empty()) continue; int pieces = 0; for (int o : c.greedyOrb) pieces += ORB[o].size;
            fprintf(f, "{\"tool\":\"symv2\",\"q\":%d,\"map\":[%d,%d,%d,%d,%d,%d],\"K\":%d,\"case\":%d,\"pieces\":%d,\"bare_orbits\":%d,\"bare_zeros\":%d,\"orbits\":[", Q, A[0], A[1], A[2], A[3], A[4], A[5], K, ord[t], pieces, c.greedyBare, c.greedyBareZ);
            for (size_t j = 0; j < c.greedyOrb.size(); j++) fprintf(f, "%s%d", j ? "," : "", c.greedyOrb[j]); fprintf(f, "],\"rects\":[");
            bool first = true; for (int o : c.greedyOrb) for (int r : ORB[o].rects) { fprintf(f, "%s[%llu,%llu]", first ? "" : ",", MAXR[r].first, MAXR[r].second); first = false; }
            fprintf(f, "]}\n"); }
        fclose(f); }
    fprintf(stderr, "[%.1fs] cases %d, nodes %lld: closed by bound %lld (all) + %lld (kept), open %lld, branched %lld, SAT %lld%s; best greedy bare orbits %d\n",
            el(), NCs, S_nodes.load(), S_closedAll.load(), S_closedKept.load(), S_open.load(), S_branch.load(), S_sat.load(), stopped ? " (STOPPED)" : "", bestBare);
    return stopped ? 3 : 0;
}

