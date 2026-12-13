// symcheck v1d (2026-12-12): + budget mode (v1b), "kept ALL", node trees of symv2 v1d (each node re-derived from its
// parent; older versions kept as symcheck_v1a_splitonly.cpp, symcheck_v1b_budget.cpp).
// symcheck v1 (2026-12-12, Piraco01 with Claude): independent exact checker for a symv2 run directory. Written apart
// from symv2.cpp (no shared code). It trusts only the run's claims and recomputes what they rest on:
//  * the board from the field formulas; maximal rectangles by NextClosure (Ganter) over the points, not symv2's
//    closure search; their count must equal the model's;
//  * the map g, the g-orbits of rectangles and of zeros, orbit ids (sorted by canonical = smallest rectangle), size,
//    coverage popcount; every model orbit line must match;
//  * R1: which orbits are strictly dominated (proper subset of coverage, same size) -> kept flags must match;
//  * the normalizer N of <g> (all affine maps, plus the Frobenius map at q = 4, with h g h^-1 a power of g), its size;
//    classes = images of each kept orbit under ALL of N; class order (popcount desc, size asc, smallest id asc);
//  * every case file exists; its kept list is part of the allowed set (classes not before the case, needed size,
//    not the representative, meets U); every allowed orbit outside the list is covered on U by a listed orbit of the
//    same size (R3); CLOSED_BOUND: integer weights >= 0 on U with sum > the sum of top-n' weighted coverages (R4);
//    OPEN: the case CNF is rebuilt here from the listed orbits and must equal the file byte for byte;
//    SAT_GREEDY: reported (the cover itself is checked by checksym.py).
// Exit 0 iff every claim checks. Prints the open cases (their CNFs need checked LRAT proofs for an UNSAT verdict).
// usage: symcheck OUTDIR THREADS
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64; typedef long long ll;
static int q, P, L, NZO, ZWD;
static vector<vector<int>> linePts;          // line -> points
static vector<u64> lineMaskOfPoint;          // point -> lines through it
static int fadd(int a, int b) { return q == 4 ? (a ^ b) : (a + b) % q; }
static int fmul(int a, int b) { if (q != 4) return a * b % q; int r = 0; for (int i = 0; i < 2; i++) if (b >> i & 1) r ^= a << i; if (r & 4) r ^= 7; return r; }
static int THREADS = 2; static int FAILS = 0;
#define FAIL(...) do { fprintf(stdout, "FAIL: " __VA_ARGS__); fprintf(stdout, "\n"); FAILS++; } while (0)
struct Big { u64 w[10]; };
static bool sub(const Big& a, const Big& b) { for (int i = 0; i < ZWD; i++) if (a.w[i] & ~b.w[i]) return false; return true; }
static int pc(const Big& a) { int c = 0; for (int i = 0; i < ZWD; i++) c += __builtin_popcountll(a.w[i]); return c; }
static bool testb(const Big& a, int z) { return a.w[z >> 6] >> (z & 63) & 1; }
static void par(int n, function<void(int)> f) { atomic<int> nx(0); vector<thread> t; for (int i = 0; i < THREADS; i++) t.emplace_back([&] { int k; while ((k = nx++) < n) f(k); }); for (auto& x : t) x.join(); }

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: symcheck OUTDIR THREADS\n"); return 2; }
    string D = argv[1]; THREADS = max(1, atoi(argv[2]));
    ifstream mf(D + "/model.txt"); if (!mf) { printf("FAIL: no model.txt\n"); return 1; }
    string line; getline(mf, line);
    int A[6], ORDM, Kt; char spbuf[256];
    getline(mf, line); if (sscanf(line.c_str(), "q %d map %d %d %d %d %d %d order %d split %255s K %d", &q, &A[0], &A[1], &A[2], &A[3], &A[4], &A[5], &ORDM, spbuf, &Kt) != 10) { printf("FAIL: header\n"); return 1; }
    ll mRects, mOrbits; int mZO, mN; getline(mf, line); sscanf(line.c_str(), "rects %lld orbits %lld zeroorbits %d normalizer %d", &mRects, &mOrbits, &mZO, &mN);
    int need[64] = {0}, Ksum = 0; bool budget = false;
    if (spbuf[0] == 'K' && spbuf[1] == '=') { budget = true; Ksum = atoi(spbuf + 2); for (int s = 1; s < 64; s++) need[s] = Ksum / s; }
    else { string t = spbuf; for (char& c : t) if (c == ',') c = ' '; istringstream ss(t); string tok; while (ss >> tok) { int s, n; sscanf(tok.c_str(), "%d:%d", &s, &n); need[s] = n; Ksum += s * n; } }
    if (Ksum != Kt) FAIL("split total %d != K %d", Ksum, Kt);
    // board
    P = q * q; L = q * q + q; linePts.assign(L, {}); lineMaskOfPoint.assign(P, 0);
    for (int m = 0; m < q; m++) for (int b = 0; b < q; b++) for (int x = 0; x < q; x++) linePts[m * q + b].push_back(x * q + fadd(fmul(m, x), b));
    for (int c = 0; c < q; c++) for (int y = 0; y < q; y++) linePts[q * q + c].push_back(c * q + y);
    for (int j = 0; j < L; j++) for (int p : linePts[j]) lineMaskOfPoint[p] |= 1ULL << j;
    u64 allL = (L == 64) ? ~0ULL : ((1ULL << L) - 1), allPm = (1ULL << P) - 1;
    auto Lof = [&](u64 pm) { u64 r = allL; for (int p = 0; p < P; p++) if (pm >> p & 1) r &= ~lineMaskOfPoint[p]; return r; };
    auto Pof = [&](u64 lm) { u64 r = 0; for (int p = 0; p < P; p++) if (!(lineMaskOfPoint[p] & lm)) r |= 1ULL << p; return r; };
    // NextClosure over points (lectic order, point p = bit p, most significant = highest index)
    vector<pair<u64, u64>> rects;
    { u64 A0 = Pof(Lof(0)); vector<u64> all{A0};
        u64 cur = A0;
        while (cur != allPm) { bool found = false;
            for (int i = P - 1; i >= 0; i--) { if (cur >> i & 1) continue;
                u64 low = cur & ((1ULL << i) - 1); u64 B = Pof(Lof(low | (1ULL << i)));
                if ((B & ~cur) & ((1ULL << i) - 1)) continue;   // new element below i: not canonical
                cur = B; all.push_back(B); found = true; break; }
            if (!found) break; }
        for (u64 c : all) { u64 lm = Lof(c); if (c && lm && c != allPm) rects.push_back({c, lm}); } }
    sort(rects.begin(), rects.end());
    printf("board q=%d: %zu maximal rectangles (model %lld)\n", q, rects.size(), mRects); if ((ll)rects.size() != mRects) FAIL("rectangle count");
    // map g on points and lines
    auto applyAff = [&](const int* M, int fr, int x, int y) { static const int FR[4] = {0, 1, 3, 2}; if (fr) { x = FR[x]; y = FR[y]; }
        return fadd(fadd(fmul(M[0], x), fmul(M[1], y)), M[4]) * q + fadd(fadd(fmul(M[2], x), fmul(M[3], y)), M[5]); };
    map<u64, int> lineId; for (int j = 0; j < L; j++) { u64 m = 0; for (int p : linePts[j]) m |= 1ULL << p; lineId[m] = j; }
    auto linesOfPerm = [&](const vector<int>& pp, vector<int>& out) { out.assign(L, -1); for (int j = 0; j < L; j++) { u64 m = 0; for (int p : linePts[j]) m |= 1ULL << pp[p]; auto it = lineId.find(m); if (it == lineId.end()) return false; out[j] = it->second; } return true; };
    vector<int> gpt(P), gln; for (int x = 0; x < q; x++) for (int y = 0; y < q; y++) gpt[x * q + y] = applyAff(A, 0, x, y);
    { vector<int> s = gpt; sort(s.begin(), s.end()); for (int i = 0; i < P; i++) if (s[i] != i) { FAIL("map not a bijection"); return 1; } }
    if (!linesOfPerm(gpt, gln)) { FAIL("map not a collineation"); return 1; }
    auto img = [&](const vector<int>& pp, u64 m) { u64 r = 0; for (int i = 0; i < 64 && m; i++, m >>= 1) if (m & 1) r |= 1ULL << pp[i]; return r; };
    // zeros and their g-orbits (orbit id = order of smallest zero)
    vector<int> zid(P * L, -1); vector<pair<int, int>> zs; for (int p = 0; p < P; p++) for (int l = 0; l < L; l++) if (!(lineMaskOfPoint[p] >> l & 1)) { zid[p * L + l] = (int)zs.size(); zs.push_back({p, l}); }
    vector<int> zo(zs.size(), -1); NZO = 0;
    for (size_t z = 0; z < zs.size(); z++) if (zo[z] < 0) { size_t c = z; do { zo[c] = NZO; c = zid[gpt[zs[c].first] * L + gln[zs[c].second]]; } while (c != z); NZO++; }
    ZWD = (NZO + 63) / 64; if (NZO != mZO) FAIL("zero orbits %d vs model %d", NZO, mZO);
    // rectangle orbits
    map<pair<u64, u64>, int> ridx; for (size_t r = 0; r < rects.size(); r++) ridx[rects[r]] = (int)r;
    vector<int> rorb(rects.size(), -1); struct Ob { pair<u64, u64> canon; int size; Big cov; vector<pair<u64, u64>> mem; }; vector<Ob> obs;
    for (size_t r = 0; r < rects.size(); r++) if (rorb[r] < 0) { Ob o; o.canon = rects[r]; memset(&o.cov, 0, sizeof o.cov); auto cur = rects[r];
        while (true) { auto it = ridx.find(cur); if (it == ridx.end()) { FAIL("image of a maximal rectangle not maximal"); return 1; } if (rorb[it->second] >= 0) break;
            rorb[it->second] = 1; o.mem.push_back(cur); o.canon = min(o.canon, cur);
            for (int p = 0; p < P; p++) if (cur.first >> p & 1) for (int l = 0; l < L; l++) if (cur.second >> l & 1) { int z = zid[p * L + l]; if (z < 0) { FAIL("rectangle not all-zero"); return 1; } o.cov.w[zo[z] >> 6] |= 1ULL << (zo[z] & 63); }
            cur = {img(gpt, cur.first), img(gln, cur.second)}; }
        o.size = (int)o.mem.size(); obs.push_back(o); }
    sort(obs.begin(), obs.end(), [](const Ob& a, const Ob& b) { return a.canon < b.canon; });
    int NO = (int)obs.size(); if (NO != mOrbits) FAIL("orbit count %d vs %lld", NO, mOrbits);
    map<pair<u64, u64>, int> orbOf; for (int o = 0; o < NO; o++) for (auto& r : obs[o].mem) orbOf[r] = o;
    // model orbit lines
    vector<int> mKept(NO, -1), mClass(NO, -1); int mLines = 0;
    while (getline(mf, line)) {
        if (line.rfind("orbit ", 0) == 0) { int id, sz, pp, kp, cl; u64 cp, cl2; if (sscanf(line.c_str(), "orbit %d size %d pop %d kept %d class %d canon %llu %llu", &id, &sz, &pp, &kp, &cl, &cp, &cl2) != 7 || id < 0 || id >= NO) { FAIL("bad orbit line"); continue; }
            mLines++; if (obs[id].size != sz || pc(obs[id].cov) != pp || obs[id].canon != make_pair(cp, cl2)) FAIL("orbit %d differs", id); mKept[id] = kp; mClass[id] = cl; }
        else if (line.rfind("class ", 0) == 0) break; }
    vector<char> inUni(NO, 1);   // test hook SYMUNIVERSE (as symv2): restrict to orbits containing a listed rectangle
    if (getenv("SYMUNIVERSE")) { fill(inUni.begin(), inUni.end(), 0); ifstream uf(getenv("SYMUNIVERSE")); u64 a, b; int nl = 0;
        while (uf >> a >> b) { auto it = orbOf.find({a, b}); if (it == orbOf.end()) { FAIL("universe rectangle not maximal"); return 1; } inUni[it->second] = 1; nl++; }
        printf("universe: %d rectangles listed (test hook)\n", nl); }
    vector<int> needed; for (int o = 0; o < NO; o++) if (obs[o].size < 64 && need[obs[o].size] > 0 && inUni[o]) needed.push_back(o);
    { int nNeedAll = 0; for (int o = 0; o < NO; o++) if (obs[o].size < 64 && need[obs[o].size] > 0) nNeedAll++;
      if (mLines != nNeedAll) FAIL("model lists %d orbits, %d have needed sizes", mLines, nNeedAll); }
    // R1 strict dominance (recomputed)
    vector<char> kept(NO, 0);
    { vector<char> dom(NO, 0);
        par((int)needed.size(), [&](int i) { int o = needed[i]; int po = pc(obs[o].cov); if (po == 0) { dom[o] = 1; return; }
            for (int b : needed) { if (b == o) continue; bool better = budget ? (obs[b].size <= obs[o].size && (obs[b].size < obs[o].size || pc(obs[b].cov) > po))
                                                                       : (obs[b].size == obs[o].size && pc(obs[b].cov) > po);
                if (better && sub(obs[o].cov, obs[b].cov)) { dom[o] = 1; return; } } });
        for (int o : needed) { kept[o] = !dom[o]; if (mKept[o] != kept[o]) FAIL("kept flag of orbit %d", o); } }
    // normalizer
    vector<vector<int>> Np, Nl;
    { vector<vector<int>> gpw; vector<int> c(P); iota(c.begin(), c.end(), 0); do { gpw.push_back(c); vector<int> d(P); for (int p = 0; p < P; p++) d[p] = gpt[c[p]]; c = d; } while (c != gpw[0]);
        int M[6]; for (M[0] = 0; M[0] < q; M[0]++) for (M[1] = 0; M[1] < q; M[1]++) for (M[2] = 0; M[2] < q; M[2]++) for (M[3] = 0; M[3] < q; M[3]++) {
            for (M[4] = 0; M[4] < q; M[4]++) for (M[5] = 0; M[5] < q; M[5]++) for (int fr = 0; fr < (q == 4 ? 2 : 1); fr++) {
                vector<int> h(P); for (int x = 0; x < q; x++) for (int y = 0; y < q; y++) h[x * q + y] = applyAff(M, fr, x, y);
                vector<int> s = h; sort(s.begin(), s.end()); bool bij = true; for (int i = 0; i < P; i++) if (s[i] != i) bij = false; if (!bij) continue;
                vector<int> hi(P); for (int p = 0; p < P; p++) hi[h[p]] = p; vector<int> cj(P); for (int p = 0; p < P; p++) cj[p] = h[gpt[hi[p]]];
                bool ok = gpw.size() == 1; for (size_t k = 1; k < gpw.size() && !ok; k++) if (cj == gpw[k]) ok = true; if (!ok) continue;
                vector<int> hl; if (!linesOfPerm(h, hl)) { FAIL("affine map not collineation"); continue; } Np.push_back(h); Nl.push_back(hl); } } }
    printf("normalizer: %zu elements (model %d)\n", Np.size(), mN); if ((int)Np.size() != mN) FAIL("normalizer size");
    // classes by images of each kept orbit under all of N
    vector<int> cls(NO, -1); vector<vector<int>> C;
    for (int o : needed) if (kept[o] && cls[o] < 0) { set<int> im;
        for (size_t e = 0; e < Np.size(); e++) { auto r = obs[o].canon; auto it = orbOf.find({img(Np[e], r.first), img(Nl[e], r.second)}); if (it == orbOf.end()) { FAIL("image not a maximal rectangle"); continue; } im.insert(it->second); }
        vector<int> v(im.begin(), im.end()); for (int x : v) { if (!kept[x] || obs[x].size != obs[o].size) FAIL("class mixes kept/sizes"); if (cls[x] >= 0) FAIL("classes overlap"); cls[x] = (int)C.size(); } C.push_back(v); }
    vector<int> ordc(C.size()); iota(ordc.begin(), ordc.end(), 0);
    sort(ordc.begin(), ordc.end(), [&](int a, int b) { int pa = pc(obs[C[a][0]].cov), pb = pc(obs[C[b][0]].cov); if (pa != pb) return pa > pb; if (obs[C[a][0]].size != obs[C[b][0]].size) return obs[C[a][0]].size < obs[C[b][0]].size; return C[a][0] < C[b][0]; });
    vector<int> pos(C.size()); for (size_t i = 0; i < ordc.size(); i++) pos[ordc[i]] = (int)i;
    for (int o : needed) if (kept[o] && mClass[o] != pos[cls[o]]) FAIL("class of orbit %d: model %d, here %d", o, mClass[o], pos[cls[o]]);
    int NC = (int)C.size(); printf("classes = cases: %d\n", NC);
    // cases = node trees (symcheck v1d). Each case file: "case ci rep R ..." then node blocks ("node PATH ...", "kept ...",
    // "status ...", optional "weights ..."). Verified top down from "r"; a BRANCH node must have every child
    // block; every block must be reached. Allowed set of a node, recomputed here: root = kept orbits of classes >= ci,
    // not rep; child j of a BRANCH on zero orbit z = parent's kept list minus the parent's kept orbits covering z with
    // list position < or = j-th such orbit; then for both: size fits caps/budget, meets U (zeros not covered by fixed).
    struct Blk { string kept, status, weights; int line = 0; bool seen = false; };
    vector<map<string, Blk>> BL(NC); vector<int> crepv(NC);
    for (int ci = 0; ci < NC; ci++) { crepv[ci] = C[ordc[ci]][0]; char fn[700]; snprintf(fn, sizeof fn, "%s/cases/case_%05d.txt", D.c_str(), ci);
        ifstream cf(fn); if (!cf) { FAIL("case %d: missing case file", ci); continue; }
        string l; getline(cf, l); int cci, crep; if (sscanf(l.c_str(), "case %d rep %d", &cci, &crep) != 2 || cci != ci || crep != crepv[ci]) { FAIL("case %d: header / representative", ci); continue; }
        string cur;
        while (getline(cf, l)) { if (l.rfind("node ", 0) == 0) { istringstream ss(l); string w; ss >> w >> cur; if (BL[ci].count(cur)) FAIL("case %d: node %s twice", ci, cur.c_str()); BL[ci][cur]; }
            else if (cur.empty()) FAIL("case %d: text before the first node", ci);
            else if (l.rfind("kept", 0) == 0) BL[ci][cur].kept = l; else if (l.rfind("status", 0) == 0) BL[ci][cur].status = l; else if (l.rfind("weights", 0) == 0) BL[ci][cur].weights = l; }
        if (!BL[ci].count("r")) FAIL("case %d: no root node", ci); }
    struct Task { int ci; string path; vector<int> F; vector<int> allowedList; int nd[64]; int kb; };
    atomic<long long> nClosed(0), nOpen(0), nSat(0), nBranch(0); mutex mu; vector<pair<int, string>> openList, satList;
    deque<Task> TQ; mutex tm; int act = 0;
    for (int ci = 0; ci < NC; ci++) if (BL[ci].count("r")) { int rep = crepv[ci]; Task t; t.ci = ci; t.path = "r"; t.F = {rep}; memcpy(t.nd, need, sizeof t.nd); t.nd[obs[rep].size]--; t.kb = Ksum - obs[rep].size;
        for (int o : needed) if (kept[o] && o != rep && pos[cls[o]] >= ci) t.allowedList.push_back(o); TQ.push_back(move(t)); }
    auto doTask = [&](Task& T, vector<Task>& kids) {
        int ci = T.ci; auto fl = [&](const char* m) { lock_guard<mutex> g(mu); FAIL("case %d node %s: %s", ci, T.path.c_str(), m); };
        Blk* B; { lock_guard<mutex> g(mu); auto it = BL[ci].find(T.path); if (it == BL[ci].end()) { FAIL("case %d node %s: missing block", ci, T.path.c_str()); return; } B = &it->second; if (B->seen) { FAIL("case %d node %s: reached twice", ci, T.path.c_str()); return; } B->seen = true; }
        const int* nd = T.nd; int kb = T.kb;
        Big U; memset(&U, 0, sizeof U); for (int z = 0; z < NZO; z++) U.w[z >> 6] |= 1ULL << (z & 63);
        for (int o : T.F) for (int i = 0; i < ZWD; i++) U.w[i] &= ~obs[o].cov.w[i];
        auto proj = [&](int o) { Big b; for (int i = 0; i < 10; i++) b.w[i] = i < ZWD ? obs[o].cov.w[i] & U.w[i] : 0; return b; };
        vector<int> AL; for (int o : T.allowedList) if (obs[o].size < 64 && obs[o].size <= kb && nd[obs[o].size] > 0 && pc(proj(o)) > 0) AL.push_back(o);
        vector<char> allowed(NO, 0); for (int o : AL) allowed[o] = 1;
        if (B->status.rfind("status SAT", 0) == 0) { char fn[700]; snprintf(fn, sizeof fn, "%s/cases/case_%05d_%s.sat.json", D.c_str(), ci, T.path.c_str()); ifstream sj(fn); if (!sj) { fl("SAT without .sat.json"); return; } nSat++; lock_guard<mutex> g(mu); satList.push_back({ci, T.path}); return; }
        vector<int> K; { istringstream ss(B->kept); string w; ss >> w; if (w != "kept") { fl("no kept line"); return; }
            if (B->kept == "kept ALL") K = AL; else { int x; while (ss >> x) K.push_back(x); } }
        vector<char> inK(NO, 0); for (int x : K) { if (x < 0 || x >= NO || !allowed[x]) { fl("kept orbit not allowed"); return; } if (inK[x]) { fl("kept orbit repeated"); return; } inK[x] = 1; }
        vector<Big> PK(K.size()); for (size_t i = 0; i < K.size(); i++) PK[i] = proj(K[i]);
        for (int o : AL) if (!inK[o]) { Big b = proj(o); bool ok = false; for (size_t i = 0; i < K.size() && !ok; i++) if ((budget ? obs[K[i]].size <= obs[o].size : obs[K[i]].size == obs[o].size) && sub(b, PK[i])) ok = true; if (!ok) { fl("an allowed orbit is not covered by a kept one (R3)"); return; } }
        vector<int> Uz; for (int z = 0; z < NZO; z++) if (testb(U, z)) Uz.push_back(z);
        const string& l3 = B->status;
        if (l3.rfind("status CLOSED_BOUND", 0) == 0) {
            vector<ll> y(NZO, 0); istringstream ss(B->weights); string w; ss >> w; if (w != "weights") { fl("no weights"); return; }
            while (ss >> w) { int z; ll v; if (sscanf(w.c_str(), "%d:%lld", &z, &v) != 2 || z < 0 || z >= NZO || v < 0 || !testb(U, z)) { fl("bad weight"); return; } y[z] = v; }
            __int128 lhs = 0, rhs = 0; for (int z : Uz) lhs += y[z];
            vector<__int128> f(kb + 1, -1); f[0] = 0;
            for (int s = 1; s < 64; s++) { if (nd[s] <= 0 || s > kb) continue; vector<ll> v; for (size_t i = 0; i < K.size(); i++) if (obs[K[i]].size == s) { ll t = 0; for (int z : Uz) if (testb(PK[i], z)) t += y[z]; v.push_back(t); }
                sort(v.rbegin(), v.rend()); int cap = min(nd[s], (int)v.size()); vector<__int128> pre(cap + 1, 0); for (int c = 1; c <= cap; c++) pre[c] = pre[c - 1] + v[c - 1];
                vector<__int128> g(kb + 1, -1); for (int b0 = 0; b0 <= kb; b0++) if (f[b0] >= 0) for (int c = 0; c <= cap && b0 + c * s <= kb; c++) g[b0 + c * s] = max(g[b0 + c * s], f[b0] + pre[c]); f = g; }
            for (int b0 = 0; b0 <= kb; b0++) rhs = max(rhs, f[b0]);
            if (!(lhs > rhs)) { fl("bound does not close"); return; }
            { ll cl, cr; if (sscanf(l3.c_str(), "status CLOSED_BOUND lhs %lld rhs %lld", &cl, &cr) != 2 || (__int128)cl != lhs || (__int128)cr != rhs) { fl("claimed lhs/rhs differ from the recomputed ones"); return; } }
            nClosed++;
        } else if (l3.rfind("status OPEN", 0) == 0) {
            string out; char b[700]; int nv = (int)K.size(); vector<vector<int>> cl;
            for (int z : Uz) { vector<int> c; for (size_t i = 0; i < K.size(); i++) if (testb(PK[i], z)) c.push_back((int)i + 1); cl.push_back(c); }
            if (budget) {
                int m = (int)K.size(); ll tw = 0; for (int i = 0; i < m; i++) tw += obs[K[i]].size;
                if (tw > kb && m >= 2) { int base = nv; nv += (m - 1) * kb; auto S = [&](int i, int j) { return base + i * kb + j; }; auto w = [&](int i) { return obs[K[i]].size; };
                    for (int j = 1; j <= min(w(0), kb); j++) cl.push_back({-1, S(0, j)});
                    for (int i = 1; i < m - 1; i++) { for (int j = 1; j <= kb; j++) cl.push_back({-S(i - 1, j), S(i, j)});
                        for (int j = 1; j <= min(w(i), kb); j++) cl.push_back({-(i + 1), S(i, j)});
                        for (int j = 1; j + w(i) <= kb; j++) cl.push_back({-(i + 1), -S(i - 1, j), S(i, j + w(i))});
                        cl.push_back({-(i + 1), -S(i - 1, kb - w(i) + 1)}); }
                    cl.push_back({-m, -S(m - 2, kb - w(m - 1) + 1)}); }
            } else for (int s = 1; s < 64; s++) { if (nd[s] <= 0 || s > kb) continue; vector<int> x; for (size_t i = 0; i < K.size(); i++) if (obs[K[i]].size == s) x.push_back((int)i + 1);
                int n = (int)x.size(), k = nd[s]; if (n <= k) continue;
                int base = nv; nv += (n - 1) * k; auto S = [&](int i, int j) { return base + i * k + j; };
                cl.push_back({-x[0], S(0, 1)}); for (int j = 2; j <= k; j++) cl.push_back({-S(0, j)});
                for (int i = 1; i < n - 1; i++) { cl.push_back({-x[i], S(i, 1)}); cl.push_back({-S(i - 1, 1), S(i, 1)});
                    for (int j = 2; j <= k; j++) { cl.push_back({-x[i], -S(i - 1, j - 1), S(i, j)}); cl.push_back({-S(i - 1, j), S(i, j)}); }
                    cl.push_back({-x[i], -S(i - 1, k)}); }
                cl.push_back({-x[n - 1], -S(n - 2, k)}); }
            snprintf(b, sizeof b, "c symv2 case %d node %s\n", ci, T.path.c_str()); out += b; snprintf(b, sizeof b, "p cnf %d %zu\n", nv, cl.size()); out += b;
            for (auto& c : cl) { for (int v : c) { snprintf(b, sizeof b, "%d ", v); out += b; } out += "0\n"; }
            snprintf(b, sizeof b, "%s/cases/case_%05d_%s.cnf", D.c_str(), ci, T.path.c_str()); ifstream cn(b, ios::binary); string got((istreambuf_iterator<char>(cn)), istreambuf_iterator<char>());
            if (got != out) { fl("CNF differs from the rebuilt one"); return; }
            nOpen++; lock_guard<mutex> g(mu); openList.push_back({ci, T.path});
        } else if (l3.rfind("status BRANCH", 0) == 0) {
            int z, nch; if (sscanf(l3.c_str(), "status BRANCH z %d children %d", &z, &nch) != 2 || z < 0 || z >= NZO || !testb(U, z)) { fl("bad branch line"); return; }
            if (B->kept == "kept ALL") { fl("branch needs an explicit kept list"); return; }
            vector<int> cand; for (size_t i = 0; i < K.size(); i++) if (testb(PK[i], z)) cand.push_back(K[i]);
            if ((int)cand.size() != nch) { fl("children count differs"); return; }
            for (int j = 0; j < nch; j++) { Task c; c.ci = ci; c.path = T.path + "." + to_string(j); c.F = T.F; c.F.push_back(cand[j]);
                memcpy(c.nd, T.nd, sizeof c.nd); c.nd[obs[cand[j]].size]--; c.kb = T.kb - obs[cand[j]].size;
                set<int> ban(cand.begin(), cand.begin() + j + 1); for (int o : K) if (!ban.count(o)) c.allowedList.push_back(o);
                kids.push_back(move(c)); }
            nBranch++;
        } else fl("unknown status");
    };
    { vector<thread> th; for (int t = 0; t < THREADS; t++) th.emplace_back([&] { while (true) { Task T; bool got = false;
                { lock_guard<mutex> g(tm); if (!TQ.empty()) { T = move(TQ.back()); TQ.pop_back(); act++; got = true; } else if (act == 0) return; }
                if (!got) { this_thread::sleep_for(chrono::milliseconds(20)); continue; }
                vector<Task> kids; doTask(T, kids);
                { lock_guard<mutex> g(tm); for (auto& k : kids) TQ.push_back(move(k)); act--; } } });
        for (auto& x : th) x.join(); }
    for (int ci = 0; ci < NC; ci++) for (auto& kv : BL[ci]) if (!kv.second.seen) FAIL("case %d: node %s not reached from the root", ci, kv.first.c_str());
    sort(openList.begin(), openList.end()); sort(satList.begin(), satList.end());
    FILE* f = fopen((D + "/symcheck_open.txt").c_str(), "w"); for (auto& c : openList) fprintf(f, "%d %s\n", c.first, c.second.c_str()); fclose(f);
    f = fopen((D + "/symcheck_sat.txt").c_str(), "w"); for (auto& c : satList) fprintf(f, "%d %s\n", c.first, c.second.c_str()); fclose(f);
    printf("cases %d: nodes closed by bound %lld (checked), branched %lld (checked), open %lld (CNF checked; need LRAT), SAT claims %lld (need checksym)\n", NC, nClosed.load(), nBranch.load(), nOpen.load(), nSat.load());
    printf("RESULT: %s (%d failures)\n", FAILS ? "INVALID" : "CLAIMS CHECKED", FAILS);
    return FAILS ? 1 : 0;
}
