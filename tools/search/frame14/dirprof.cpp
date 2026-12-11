// dirprof: trial of idea "direction types" (ideas-L-meta-10025.md) on the point profiles of one whole case.
// A point p has 4 zero lines in each of the 6 directions. A rectangle through p with direction split (w_1..w_6)
// (lines per direction, fixed by the geometry of its points; see dirtypes.cpp) covers w_d of p's direction-d zero lines.
// So at p: cov_d = sum of w_d over the rectangles through p must be >= 4 for every d, and the per-direction excess is
// s_d = cov_d - 4 exactly, S = sum_d s_d^2. The current certificates only use S >= max(q, E^2/6) or the packing bound.
// For every point profile of the case (same enumeration rules as chk14: widths in [24, 24 + emax], deficit <= budget,
// at most K rectangles, at most ahi of area cap) this computes, over every orientation of every rectangle (ALL 720
// relabellings of the directions: a superset of the real symmetries, so infeasibility and the minimum S are safe-side):
//   feasible  = some orientation covers all 6 directions (cov_d >= 4 for all d);
//   minS      = the least S over the feasible orientations (exact integer).
// It compares minS with E^2/6 and with ib(E) = least sum of squares of 6 naturals summing to E.
// Method: DP down the profile tree; state = the coverage vector (sorted only with --allperm, where that is valid).
// Checks: (1) board / 360,905 rectangles; (2) a brute force over all orientations, unsorted, on the first BRUTE leaves
// with at most 2e6 orientation combinations, must agree with the DP exactly; --tamperdp makes the DP use only the sorted split (no
// relabelling): the brute-force check must then FAIL.
// v2 default: the exact splits of the rectangles through a point (in its own direction labels); --allperm = all 720.
// Usage: dirprof CORESFILE cap c2 alo ahi xmin xmax emax0 [BRUTE] [--tamperdp] [--allperm]
// Rules: C++, threads from the cores file (read at start), below-normal priority, exact integers.
#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef unsigned int u32; typedef unsigned long long u64;
static const int K = 14;
static int CAP, C2, ALO, AHI, XMIN, XMAX, EM0, BUD; static bool TAMPER = false, ALLPERM = false;
struct Shape { int h, w, cost, top; vector<array<int, 6>> splits, perms; };
static vector<Shape> SH;
static u64 enc(array<int, 6> v) { if (ALLPERM) sort(v.begin(), v.end(), greater<int>());   // v2: sorted only when every relabelling is allowed
    u64 x = 0; for (int i = 0; i < 6; i++) x = x << 8 | (u64)v[i]; return x; }
static array<int, 6> dec(u64 x) { array<int, 6> v; for (int i = 5; i >= 0; i--) { v[i] = (int)(x & 255); x >>= 8; } return v; }
static int ib(int E) { int q = E / 6, r = E % 6; return r * (q + 1) * (q + 1) + (6 - r) * q * q; }
struct Stat { long profiles = 0, infeasible = 0, above_ib = 0, bruteN = 0, bruteBad = 0; long double gainIb = 0, gainE6 = 0;
    size_t maxStates = 0; map<int, array<long, 3>> byE;   // e -> {profiles, infeasible, minS > ib}
    map<int, long> hist; };   // minS - ib -> count
static int BRUTE = 0;
static atomic<int> bruteLeft;
static void addRect(const vector<u64>& in, const Shape& s, vector<u64>& out) {
    out.clear(); out.reserve(in.size() * 8);
    for (u64 st : in) { array<int, 6> a = dec(st);
        for (auto& p : (TAMPER ? s.splits : s.perms)) { array<int, 6> b; for (int d = 0; d < 6; d++) b[d] = a[d] + p[d]; out.push_back(enc(b)); } }
    sort(out.begin(), out.end()); out.erase(unique(out.begin(), out.end()), out.end());
}
static void bruteRec(const vector<int>& rects, size_t i, array<int, 6>& cov, int& best) {
    if (i == rects.size()) { bool ok = true; int S = 0; for (int d = 0; d < 6; d++) { if (cov[d] < 4) ok = false; S += (cov[d] - 4) * (cov[d] - 4); }
        if (ok && (best < 0 || S < best)) best = S; return; }
    for (auto& p : SH[rects[i]].perms) { for (int d = 0; d < 6; d++) cov[d] += p[d]; bruteRec(rects, i + 1, cov, best); for (int d = 0; d < 6; d++) cov[d] -= p[d]; }
}
static void leaf(const vector<int>& cfg, int e, const vector<u64>& st, Stat& R) {
    R.profiles++; int best = -1;
    for (u64 x : st) { array<int, 6> v = dec(x); bool ok = true; int S = 0;
        for (int d = 0; d < 6; d++) { if (v[d] < 4) ok = false; S += (v[d] - 4) * (v[d] - 4); }
        if (ok && (best < 0 || S < best)) best = S; }
    auto& b = R.byE[e]; b[0]++;
    if (best < 0) { R.infeasible++; b[1]++; }
    else { int d = best - ib(e); R.hist[d]++; if (d > 0) { R.above_ib++; b[2]++; } R.gainIb += d; R.gainE6 += best - (long double)e * e / 6; }
    vector<int> rects; for (size_t i = 0; i < cfg.size(); i++) for (int v = 0; v < cfg[i]; v++) rects.push_back((int)i);
    double combos = 1; for (int r : rects) combos *= (double)SH[r].perms.size();   // v1: brute force only where it is small
    if (combos <= 2e6 && bruteLeft.fetch_sub(1) > 0) { array<int, 6> cov{}; int bb = -1; bruteRec(rects, 0, cov, bb); R.bruteN++; if (bb != best) R.bruteBad++; }
}
static void rec(int i, vector<int>& cfg, int w, int cost, int cnt, int nt, const vector<u64>& st, Stat& R) {
    R.maxStates = max(R.maxStates, st.size());
    if (i == (int)SH.size()) { if (w >= 24) leaf(cfg, w - 24, st, R); return; }
    const Shape& s = SH[i]; vector<u64> cur = st, nxt;
    for (int v = 0; ; v++) {
        if (w + v * s.w > 24 + EM0 || cost + v * s.cost > BUD || cnt + v > K || nt + v * s.top > AHI) break;
        cfg[i] = v; rec(i + 1, cfg, w + v * s.w, cost + v * s.cost, cnt + v, nt + v * s.top, cur, R); cfg[i] = 0;
        addRect(cur, s, nxt); swap(cur, nxt);
    }
}
int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 9) { fprintf(stderr, "usage: dirprof CORESFILE cap c2 alo ahi xmin xmax emax0 [BRUTE] [--tamperdp]\n"); return 2; }
    CAP = atoi(argv[2]); C2 = atoi(argv[3]); ALO = atoi(argv[4]); AHI = atoi(argv[5]); XMIN = atoi(argv[6]); XMAX = atoi(argv[7]); EM0 = atoi(argv[8]);
    if (argc > 9 && argv[9][0] != '-') BRUTE = atoi(argv[9]);
    for (int i = 9; i < argc; i++) { if (!strcmp(argv[i], "--tamperdp")) TAMPER = true; if (!strcmp(argv[i], "--allperm")) ALLPERM = true; }
    bruteLeft = BRUTE;
    int xfull = AHI * CAP + (K - AHI) * C2 - 600; BUD = xfull - XMIN;
    if (!(XMIN <= XMAX && XMAX <= xfull)) { fprintf(stderr, "bad window\n"); return 2; }
    // board and maximal rectangles (as dirtypes.cpp)
    const int A[6] = {1, 0, 1, 1, 1, 1}, B[6] = {0, 1, 1, 2, 3, 4}; u32 rowmask[25];
    for (int p = 0; p < 25; p++) { int x = p / 5, y = p % 5; rowmask[p] = 0;
        for (int d = 0; d < 6; d++) for (int c = 0; c < 5; c++) if (((B[d] * x - A[d] * y) % 5 + 5) % 5 != c) rowmask[p] |= 1u << (5 * d + c); }
    const u32 FULL = (1u << 30) - 1; unordered_set<u32> seen{FULL}; vector<u32> todo{FULL}, intents{FULL};
    while (!todo.empty()) { u32 L = todo.back(); todo.pop_back(); for (int p = 0; p < 25; p++) { u32 J = L & rowmask[p]; if (seen.insert(J).second) { todo.push_back(J); intents.push_back(J); } } }
    // v2: per shape, the sorted splits, and the EXACT (unsorted) splits of the maximal rectangles through point 0 (in point 0's
    // direction labels; every point looks the same: the translations fix the directions)
    map<pair<int, int>, set<array<int, 6>>> sp, sp0; long nrect = 0;
    for (u32 L : intents) { if (!L) continue; int h = 0; for (int p = 0; p < 25; p++) if ((rowmask[p] & L) == L) h++; if (!h) continue; nrect++;
        array<int, 6> v; for (int d = 0; d < 6; d++) v[d] = __builtin_popcount((L >> (5 * d)) & 31);
        if ((rowmask[0] & L) == L) sp0[{h, __builtin_popcount(L)}].insert(v);
        sort(v.begin(), v.end(), greater<int>()); sp[{h, __builtin_popcount(L)}].insert(v); }
    printf("board: %ld maximal rectangles (expected 360905: %s)\n", nrect, nrect == 360905 ? "ok" : "FAIL");
    // case shapes: area cap, or c2 - budget <= area <= c2 (as verify14); largest first
    for (auto& kv : sp) { int h = kv.first.first, w = kv.first.second, ar = h * w;
        if (!(ar == CAP || (C2 - BUD <= ar && ar <= C2))) continue;
        Shape s; s.h = h; s.w = w; s.top = ar == CAP; s.cost = s.top ? 0 : C2 - ar;
        for (auto v : kv.second) s.splits.push_back(v);
        if (ALLPERM) { for (auto v : kv.second) { array<int, 6> u = v; sort(u.begin(), u.end()); do s.perms.push_back(u); while (next_permutation(u.begin(), u.end())); } }
        else for (auto v : sp0[kv.first]) s.perms.push_back(v);
        SH.push_back(s); }
    sort(SH.begin(), SH.end(), [](const Shape& a, const Shape& b) { return a.h * a.w != b.h * b.w ? a.h * a.w > b.h * b.w : a.h < b.h; });
    printf("case: K %d cap %d c2 %d a %d..%d X %d..%d budget %d emax0 %d, %zu shapes%s\n", K, CAP, C2, ALO, AHI, XMIN, XMAX, BUD, EM0, SH.size(), TAMPER ? "  [TAMPER: no relabelling]" : "");
    // jobs: multiplicities of the first two shapes
    vector<pair<int, int>> jobs;
    for (int v0 = 0; v0 <= K; v0++) for (int v1 = 0; v1 <= K; v1++) jobs.push_back({v0, v1});
    int hw = (int)thread::hardware_concurrency(), th = max(1, hw - 1);
    { FILE* c = fopen(argv[1], "r"); if (c) { int v; if (fscanf(c, "%d", &v) == 1) th = v; fclose(c); } }
    th = max(1, min(th, max(1, hw - 1)));
    vector<Stat> R(th); atomic<size_t> nx(0); auto t0 = chrono::steady_clock::now();
    auto work = [&](int id) {
        for (;;) { size_t j = nx++; if (j >= jobs.size()) break; int v0 = jobs[j].first, v1 = jobs[j].second;
            const Shape &a = SH[0], &b = SH[1];
            int w = v0 * a.w + v1 * b.w, cost = v0 * a.cost + v1 * b.cost, cnt = v0 + v1, nt = v0 * a.top + v1 * b.top;
            if (w > 24 + EM0 || cost > BUD || cnt > K || nt > AHI) continue;
            vector<u64> st{0}, nxt; for (int k = 0; k < v0; k++) { addRect(st, a, nxt); swap(st, nxt); } for (int k = 0; k < v1; k++) { addRect(st, b, nxt); swap(st, nxt); }
            vector<int> cfg(SH.size(), 0); cfg[0] = v0; cfg[1] = v1; rec(2, cfg, w, cost, cnt, nt, st, R[id]); }
    };
    vector<thread> T; for (int t = 0; t < th; t++) T.emplace_back(work, t); for (auto& t : T) t.join();
    Stat S; for (auto& r : R) { S.profiles += r.profiles; S.infeasible += r.infeasible; S.above_ib += r.above_ib; S.bruteN += r.bruteN; S.bruteBad += r.bruteBad;
        S.gainIb += r.gainIb; S.gainE6 += r.gainE6; S.maxStates = max(S.maxStates, r.maxStates);
        for (auto& kv : r.byE) for (int k = 0; k < 3; k++) S.byE[kv.first][k] += kv.second[k]; for (auto& kv : r.hist) S.hist[kv.first] += kv.second; }
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    long feas = S.profiles - S.infeasible;
    printf("point profiles %ld: infeasible (some direction gets < 4 lines in every orientation) %ld (%.1f%%); feasible %ld\n", S.profiles, S.infeasible, 100.0 * S.infeasible / max(1L, S.profiles), feas);
    printf("feasible: minS > ib(E) for %ld (%.1f%%); mean minS - ib(E) %.3f; mean minS - E^2/6 %.3f\n", S.above_ib, 100.0 * S.above_ib / max(1L, feas), (double)(S.gainIb / max(1L, feas)), (double)(S.gainE6 / max(1L, feas)));
    printf("by excess e: e profiles infeasible minS>ib\n"); for (auto& kv : S.byE) printf("  %2d %8ld %8ld %8ld\n", kv.first, kv.second[0], kv.second[1], kv.second[2]);
    printf("histogram of minS - ib(E):"); for (auto& kv : S.hist) printf("  %d:%ld", kv.first, kv.second); printf("\n");
    printf("brute-force cross-check on %ld leaves (<= 2e6 orientation combinations each): %s (%ld disagree)\n", S.bruteN, S.bruteN && !S.bruteBad ? "ok" : "FAIL", S.bruteBad);
    printf("max DP states %zu; %.1f s, %d threads\n", S.maxStates, secs, th);
    return (nrect == 360905 && S.bruteN && !S.bruteBad) ? 0 : 1;
}
