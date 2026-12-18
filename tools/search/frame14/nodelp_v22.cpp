// v22 (2026-12-18; v21 kept as nodelp_v21.cpp): one optional row, off unless asked for. "H456" on a node line (needs
//     COUNTS, so the total area W is fixed): TheLarkInn's hub-proved 873472d9c326 (verified 2026-12-15), for any 14
//     all-zero rectangles covering every zero: 1441300 + 1275 D <= 2100 W + 5162 H4 + 946 H5 + 2074 H6, where
//     D = cells of positive even multiplicity and Hk = points (the 25 rows of the table) with a cell of multiplicity >= k.
//     At a point with largest heavy part w (multiplicity w + 1) the pattern adds [w >= 3], [w >= 4], [w >= 5] to H4, H5, H6
//     and its even cells (ones + odd heavy parts, as EVENMIN) to D; each cell lies at exactly one point. One row on the
//     point side, scaled by 1/1000: sum over points of (5.162 [w>=3] + 0.946 [w>=4] + 2.074 [w>=5] - 1.275 even)
//     + 2.1 sum_i area_i x_i >= 1441.3. Penalty slack as the other rows. Certificate line "HROW y" (the row dual, 1e-6 units).
//     Without H456: identical to v21.
// v21 (2026-12-14; v20 kept as nodelp_v20.cpp): two optional additions, both off unless asked for.
// (1) "EVENMIN k" on a node line: every cover of the node has at least k cells of positive EVEN multiplicity (premise
//     from outside: TheLarkInn's affine parity result, hub task 8585aff928e8, verdict pending: k = 20 for any 14-cover).
//     At a point the pattern's even cells are its cells covered twice (ones) plus its heavy cells of odd weight w
//     (multiplicity w + 1 even); each cell lies at exactly one point and one line, so one row per side:
//     sum over points of (ones + odd parts) >= k, and the same over lines. Penalty slack as the other rows.
//     Certificate line "EVENMIN k y0 y1" (the two row duals, 1e-6 units).
// (2) With MCELL, a LINK between the marked point and the marked line: the marked cell is ONE cell, so the heavy cell
//     the marked point uses for it and the one the marked line uses carry the SAME rectangles, hence the same tag
//     (shape-count vector). The marked point's pattern designates one of its parts of weight >= 3; for each tag T one
//     equality row: [marked point designates T] - [marked line designates T] = 0 (created when first used, penalty slacks).
//     Pricing takes, per pattern, the best designation. Certificate block "LINK n", lines "y c_1 .. c_n".
// Without EVENMIN and MCELL: identical to v20 (and v19).
// v20 (2026-12-14; v19 kept as nodelp_v19.cpp): MARKED CELL (TheLarkInn's suggestion, #222671 discussioncomment-20397745).
// A node line may carry "MCELL p l" (point p not on line l, i.e. a zero cell; only for nodes with NO fixed rectangles).
// Meaning: the node covers only covers in which cell (p, l) has multiplicity >= 4. Premise, not proved here: for the
// area-50 profiles (total area <= 699) every 14-cover has a cell of multiplicity >= 4 (TheLarkInn's affine parity result,
// hub task 8585aff928e8, verdict pending: max multiplicity <= 3 forces total area >= 700). With nothing fixed, the
// affine group (transitive on zero cells; the checker verifies this) moves that cell to (p, l) and keeps the shape
// counts, so the restriction loses no cover. Model: point p and line l get their own classes (rhs 1); there only patterns
// with a heavy cell of weight w >= 3 (multiplicity w + 1 >= 4) are allowed (partitions are non-increasing, so: first part
// >= 3). Certificates get a line "MCELL p l"; chk14node v11 applies the same rule. Without MCELL: identical to v19.
// v19 (2026-12-13; v18 kept as nodelp_v18.cpp): SETUP ONLY, no change to any LP, bound or certificate. (1) The score
// table of the point partitions (SCORE0) is filled on demand, entry by entry, with the same exact function and memo
// (v18 filled all 285,300 x 58 entries of the area-54 a = 2 case before any node: unfinished after 900 s). (2) Compact
// profiles: the shape counts are a fixed 36-byte array (the packing already limits a case to 36 shapes) and the
// feasible counts a 16-entry array of uint32 saturating at 2^32 - 1 (they are only compared with small counts of seen
// patterns, so saturation changes nothing); no heap lists per profile (v18: about 300 bytes per profile, 20.3 M
// profiles = 6.1 GB at area 54). Results must equal v18's on every node.
// v16 (2026-12-12; built on v12, which it equals on COUNTS nodes): BOXES of shape-count vectors. A node line may
// carry "CRANGE n lo_1..lo_n hi_1..hi_n" instead of COUNTS: the cover uses between lo_i and hi_i rectangles of
// shape i. One LP (and one certificate) then covers every count vector in the box. The local caps use hi; the x
// columns get bounds [max(lo, fixed), hi]; the pair rows bound the number of rectangle pairs N(x) linearly
// (McCormick): i < j: x_i x_j <= hi_j x_i + lo_i x_j - lo_i hi_j (variant 0) and <= lo_j x_i + hi_i x_j - hi_i lo_j
// (variant 1); i = j: x(x - 1)/2 <= ((lo + hi - 1) x - lo hi)/2 (secant). Certificates: "CRANGE ..." and
// "PAIRSB k" lines "s i j v z". The degree rule and saturation do not depend on the counts.
// v18 (2026-12-12; v17 kept as nodelp_v17.cpp): ones row PER SHAPE PAIR (ours, extending coolman-377's ones row).
// A cell covered exactly twice, by rectangles of shapes i and j, is counted once at its point and once at its line, so
// for every pair i <= j: sum over points of o_ij - sum over lines of o_ij = 0 (row R_O2[i][j]). A column now also
// says how its "ones" split into pairs. At a point, the doubles of type ij lie on lines shared by two rectangles of
// shapes i and j through it, so o_ij <= pairs_ij(cfg) * M_lines(i, j) (M = the largest overlap of two distinct
// rectangles of those shapes, the v11 facts; a cover may be taken with distinct rectangles); lines alike with
// M_points. Pricing: the split maximising the duals under these caps (greedy, exact for this box); a pattern whose
// ones exceed the caps is skipped. Certificates get "ONES2 k" lines "i j y". Env NODELP_NOONES2: off (= v17).
// v17 (2026-12-12; v16 kept as nodelp_v16.cpp): diagnostic only, default behaviour = v16. Env NODELP_MIP=SECS: when a
// node ends OPEN, its final master is solved again as a MIP (column weights and shape counts integer, every penalty
// slack fixed to 0, time limit SECS) and the JSON line gets "mip" (best integer t found) and "mipbound" (the MIP's dual
// bound). The columns are only those generated, so mip <= the integer model's optimum: mip >= need means no rounding
// (integrality) cut on this model can close the node. Test for option 4 (rounding cuts).
// v16 (2026-12-12): boxes of profiles (CRANGE, PAIRSB), see CHANGELOG.
// v12 (2026-12-12; v11 kept as nodelp_v11.cpp): (a) saturation per THIRD SHAPE: at a point (line) with exactly 3
// rectangles, a pair meets nowhere else on that shore if no rectangle of the third one's shape k contains the point
// and S(v, w) for any w (S as in v11); the profile names k, so the degree-3 term counts only those pairs;
// (b) local facts per shape (pair), shared by all cases and computed with the board's automorphism group x -> Ax + b
// (built and checked here: every map sends lines to lines; transitive on points and on lines): the largest overlap
// M(A, B) is the max over orbit representatives of A against all rectangles of B; which 1- or 2-rectangle profiles
// occur is decided at point 0 / line 0 (transitivity). Same rules as v11 otherwise.
// v11 (2026-12-12; v10 kept as nodelp_v10.cpp): coolman-377's two further cuts (discussioncomment-20341647), both
// checked from the board itself (the board and its maximal rectangles are now built here too):
//  * degree rule: a profile with at most 2 rectangles through the point / line is allowed only if rectangles of exactly
//    those shapes (distinct, maximal, shapes of the case) can cover all zeros of some point / line;
//  * saturated pairs, only with pinned counts: for each shore s and shape pair i <= j one row
//      sum_v pairs_ij(cfg_v) * (1 + (M - 1) [cnt_v = 3]) <= M N,   N = x_i x_j (i < j) or x_i (x_i - 1) / 2,
//    M = the largest overlap (points for s = 0, lines for s = 1) of two distinct rectangles of shapes i and j. The
//    degree-3 term is used only if the shore is SATURATED for the case: no rectangle of a case shape contains a point p
//    and the 5 lines through another point p' that miss p (lines: a line l and the points of another line l' off l);
//    then two rectangles meeting at a point of degree 3 meet nowhere else on that shore (the third rectangle through it
//    would need such a shape). A cover may be taken with distinct rectangles (replace a repeat by any other rectangle of
//    its shape). Env NODELP_NODEG / NODELP_NOPAIRS switch the cuts off. Certificates get a PAIRS block.
// v10 (2026-12-12; v9 kept as nodelp_v9.cpp): local count caps (coolman-377's suggestion, discussioncomment-20341647):
// with pinned counts (COUNTS), a point or line may only take a profile whose count of each shape is at most the pinned
// global count (a point lies on at most x_i rectangles of shape i when the cover has x_i of them). Sound; chk14node v4
// applies the same cap. Without COUNTS: identical to v9.
// v9 (2026-12-12, item 5: any order q; v8 kept as nodelp_v8.cpp): an optional first line "BOARD q" sets AG(2,q)
// (q^2 points, q^2+q lines; need q(q^2-K); the general-q residual frame of maths/frame14 "General q"; class packing
// q+1 bins of q-1). Without BOARD, or with BOARD 5, every formula is the v8 one, so q = 5 results are unchanged.
// Certificates of a q != 5 run start with "BOARD q".
// v8 (2026-12-12, 7b classes): optional "COUNTS n c1..cn" after a NODE pins the shape counts x_i = c_i (a CLASS: every cover of
// the case with exactly these shape counts); the certificate gets a COUNTS line. Without COUNTS: identical to v7.
// nodelp: the frame profile LP at engine NODES (some rectangles fixed), C++ + HiGHS 1.11 (static, ../../highs_cpp),
// multithreaded. L-meta-10025 step 4 ("LP at engine nodes"), v1 2026-12-10. v6: a running node re-reads the cores file each
// pricing round (v5 fixed its threads when the node started; v5 kept as nodelp_v5.cpp).
// Model = lp14 / price14 (class-aware point bound, heavy-cell tags matched between points and lines) with, per node:
//   * one convexity row PER point and PER line (the whole-case LP has one per side);
//   * point/line v only takes a profile cfg >= F_v (shapes of the fixed rectangles through v), whose free part covers
//     its bare zeros (width(cfg) - width(F_v) >= u_v) and uses <= L = K - #fixed free rectangles;
//   * shape counts x_i >= fixed counts; sum x = K; area in [NZT + xmin, NZT + xmax]; alo <= #area-cap <= ahi.
// Every real cover through the node of the case is a feasible point with t >= 5(25 - K), so a node is CLOSED when the
// LP value is below that need. Column generation; the value of a node is bounded from above at every round by the
// Lagrangian bound t <= t_master - sum_v min(0, least reduced cost at v) (convexity rows, rhs 1), so a node can close
// before the LP converges; it is OPEN as soon as the master (with zero tag slack) reaches the need.
// Tag rows carry penalty slacks (cost 1e3) so a restricted master is never wrongly infeasible; the bound above holds for
// the penalised LP, which is a relaxation of the true one. A true infeasibility (no slack can fix it) closes the node.
// Floating point: exploration and engine cuts; an exact node certificate is a later step (as cert14/verify14).
//
// Modes:
//   nodelp gen RECTS ANCHOR K CAP C2 XMIN ALO AHI DEPTH COUNT SEED     -> node file on stdout (engine-like random dives:
//        anchor, then repeatedly a bare zero with fewest admissible pieces and a random piece through it)
//   nodelp solve NODEFILE CORESFILE OUT.jsonl [maxrounds]              -> one JSON line per node, summary on stderr
// Node file: "CASE K cap c2 xmin alo ahi nsh h1 w1 ... " then "NODE id nfixed pm lm pm lm ..." (pm: 25-bit point mask,
// lm: 30-bit line mask); several CASE blocks allowed. Threads: one node per worker; with fewer nodes than workers the
// spare threads price in parallel inside a node. Cores file re-read every 2 s; stop file = OUT.jsonl.stop.
#include <bits/stdc++.h>
#include "Highs.h"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef long long ll;
static int Q = 5, ZER[2] = {24, 20}, NV[2] = {25, 30}, NZT = 600;
static double CROW = 2880, CCOL = 2400;
static void setBoard(int q) { Q = q; ZER[0] = q * q - 1; ZER[1] = q * q - q; NV[0] = q * q; NV[1] = q * q + q; NZT = q * q * (q * q - 1);
    CROW = (double)q * (q * q - 1) * (q * q - 1); CCOL = (double)(q * q - q) * (q * q - q) * (q + 1); }
static double Hfit(double n, double a, double t) { return (n * t - a * a) / (n + 2 * a + t); }   // scalar-fit residual
static double aco() { return Q / (double)(Q * Q - 1); }
static double gRowPlain(double E, double q) { if (Q != 5) return Hfit(Q, aco() * E, q - E * E * (1.0 / (Q * (Q + 1.0)) - 1.0 / CROW)); return (2880 * q - 120 * E * E) / (2880 + 240 * E + 576 * q - 19 * E * E); }
static double gColPlain(double F, double q) { if (Q != 5) return Hfit(Q * Q / (Q + 1.0), aco() * F, q - F * F * (1.0 / (Q * Q) - 1.0 / CCOL)); return (12000 * q - 600 * F * F) / (12000 + 1200 * F + 2880 * q - 114 * F * F); }
static double gRowCls(int E, int q, ll m) { if (Q != 5) return Hfit(Q, aco() * E, q - m / (double)Q + E * (double)E / CROW); double t = q - m / 5.0 + E * (double)E / 2880.0, a = 5.0 * E / 24.0; return (5 * t - a * a) / (5 + 2 * a + t); }
static double gCol(int F, int q) { if (Q != 5) return Hfit(Q * Q / (Q + 1.0), aco() * F, q - F * (double)F / (Q * Q) + F * (double)F / CCOL); double t = q - F * (double)F / 25.0 + F * (double)F / 2400.0, a = 5.0 * F / 24.0, n = 25.0 / 6.0; return (n * t - a * a) / (n + 2 * a + t); }
// ---- class-packing minimum (as price14), global memo behind a mutex
static map<vector<int>, ll> MINSS_MEMO; static mutex MINSS_MU;
static ll fillOnes(vector<pair<int,int>> bins, int ones) {
    for (int r = 0; r < ones; r++) { int bi = -1;
        for (int j = 0; j < Q + 1; j++) if (bins[j].second < Q - 1 && (bi < 0 || bins[j].first < bins[bi].first)) bi = j;
        if (bi < 0) return LLONG_MAX; bins[bi].first++; bins[bi].second++; }
    ll s = 0; for (auto& b : bins) s += (ll)b.first * b.first; return s;
}
static ll minssRec(const vector<int>& heavy, size_t i, vector<pair<int,int>>& bins, int ones, map<vector<int>, ll>& memo) {
    if (i == heavy.size()) return fillOnes(bins, ones);
    vector<int> key; key.push_back((int)i); vector<pair<int,int>> sb = bins; sort(sb.begin(), sb.end());
    for (auto& b : sb) { key.push_back(b.first); key.push_back(b.second); }
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    ll best = LLONG_MAX; set<pair<int,int>> tried;
    for (int j = 0; j < Q + 1; j++) { if (bins[j].second >= Q - 1 || tried.count(bins[j])) continue; tried.insert(bins[j]);
        bins[j].first += heavy[i]; bins[j].second++; best = min(best, minssRec(heavy, i + 1, bins, ones, memo)); bins[j].first -= heavy[i]; bins[j].second--; }
    memo[key] = best; return best;
}
static ll MINSS(const vector<int>& heavy, int ones) {
    vector<int> key = heavy; key.push_back(-ones);
    { lock_guard<mutex> g(MINSS_MU); auto it = MINSS_MEMO.find(key); if (it != MINSS_MEMO.end()) return it->second; }
    vector<pair<int,int>> bins(Q + 1, {0, 0}); map<vector<int>, ll> memo; ll v = minssRec(heavy, 0, bins, ones, memo);
    lock_guard<mutex> g(MINSS_MU); MINSS_MEMO[key] = v; return v;
}
static string CORESF; static int HW = 1;
static bool FULLLP = false; static bool ONESROW = true;   // env NODELP_NOONES=1: v2 model (no ones row)   // env NODELP_FULL=1: no early 'open' (to compare optimal values)
static int readCores() {
    int c = HW - 1; if (!CORESF.empty()) { FILE* f = fopen(CORESF.c_str(), "r"); if (f) { int v; if (fscanf(f, "%d", &v) == 1) c = v; fclose(f); } }
    return max(1, min(c, HW - 1));
}
static atomic<int> NACTIVE(0);   // v6: nodes being solved now; a node's inner threads follow the cores file every pricing round
static int innerNow() { return max(1, readCores() / max(1, NACTIVE.load())); }
static void parallelFor(int n, int th, const function<void(int)>& fn) {
    if (th <= 1 || n < 2) { for (int i = 0; i < n; i++) fn(i); return; }
    atomic<int> nxt(0); vector<thread> T;
    for (int t = 0; t < min(th, n); t++) T.emplace_back([&]() { for (;;) { int i = nxt++; if (i >= n) break; fn(i); } });
    for (auto& t : T) t.join();
}
// v7 (2026-12-12): bitwise pricing filter. A shape-count vector is packed into 5-bit fields (4 bits count + 1 guard
// bit, 12 fields per 64-bit word, 3 words) plus a 64-bit support mask; "every count of the tag <= the profile's" is then
// one AND (support) and one subtract-and-mask per word (SWAR), instead of comparing up to 33 counts. Same answers.
typedef unsigned long long u64;
static const int PKW = 3, PKF = 12; static const u64 PKH = 0x0842108421084210ULL;   // guard bit (bit 4) of each of the 12 fields
static void packCfg(const vector<int>& c, u64* pk, u64& supp) {
    pk[0] = pk[1] = pk[2] = 0; supp = 0;
    for (size_t i = 0; i < c.size(); i++) { if (c[i] < 0 || c[i] > 15 || i >= (size_t)(PKW * PKF) || i >= 64) { fprintf(stderr, "packCfg: out of range\n"); exit(3); }
        pk[i / PKF] |= (u64)c[i] << (5 * (i % PKF)); if (c[i]) supp |= 1ULL << i; } }
static inline bool fitsPk(const u64* P, const u64* T) {
    for (int w = 0; w < PKW; w++) if ((((P[w] | PKH) - T[w]) & PKH) != PKH) return false; return true; }
// ---- v11: the board, its maximal all-zero rectangles, and the local facts the two cuts need
static const unsigned ROWS5[25] = {34636833u, 35719234u, 37884036u, 42213640u, 50872848u, 69345793u, 71581730u, 76022852u, 83921032u, 68227344u,
    138938625u, 142643714u, 151068708u, 135413832u, 136578192u, 276906113u, 285345026u, 269748740u, 271061032u, 272670800u,
    553914433u, 538452098u, 539017476u, 541132296u, 545392688u};   // as chk14node: point i, bit j = point on line j
static vector<unsigned> BROW, BCOL;   // BROW[p] = lines through p; BCOL[j] = points NOT on line j
static vector<pair<unsigned,unsigned>> MAXR;   // all maximal all-zero rectangles (points, lines)
static bool NODEG = false, NOPAIRS = false, ONES2 = true;   // v18: ONES2
static void buildBoard() {
    BROW.assign(NV[0], 0); BCOL.assign(NV[1], 0);
    if (Q == 5) for (int p = 0; p < 25; p++) BROW[p] = ROWS5[p];
    else { auto add = [&](int a, int b) { return Q == 4 ? (a ^ b) : (a + b) % Q; };
        auto mul = [&](int a, int b) { if (Q != 4) return a * b % Q; if (!a || !b) return 0; int lg[4] = {0, 0, 1, 2}, ex[3] = {1, 2, 3}; return ex[(lg[a] + lg[b]) % 3]; };
        for (int x = 0; x < Q; x++) for (int y = 0; y < Q; y++) { unsigned r = 0;
            for (int m = 0; m < Q; m++) for (int b = 0; b < Q; b++) if (y == add(mul(m, x), b)) r |= 1u << (m * Q + b);
            BROW[x * Q + y] = r | 1u << (Q * Q + x); } }
    for (int j = 0; j < NV[1]; j++) for (int p = 0; p < NV[0]; p++) if (!(BROW[p] >> j & 1)) BCOL[j] |= 1u << p;
    unordered_set<unsigned> cl; cl.insert((1u << NV[0]) - 1);
    for (int j = 0; j < NV[1]; j++) { vector<unsigned> ad; for (unsigned S : cl) ad.push_back(S & BCOL[j]); for (unsigned S : ad) cl.insert(S); }
    MAXR.clear();
    for (unsigned P : cl) { if (!P) continue; unsigned L = 0; for (int j = 0; j < NV[1]; j++) if ((BCOL[j] & P) == P) L |= 1u << j; if (L) MAXR.push_back({P, L}); }
    sort(MAXR.begin(), MAXR.end());
}
// ---- v12: automorphism group and cached facts per shape
static vector<vector<int>> GP, GL;   // point and line permutations of x -> Ax + b
static map<pair<int,int>, vector<int>> BYSH;   // shape (points, lines) -> indices into MAXR
static void buildGroup() {
    auto add = [&](int a, int b) { return Q == 4 ? (a ^ b) : (a + b) % Q; };
    auto mul = [&](int a, int b) { if (Q != 4) return a * b % Q; if (!a || !b) return 0; int lg[4] = {0, 0, 1, 2}, ex[3] = {1, 2, 3}; return ex[(lg[a] + lg[b]) % 3]; };
    map<unsigned, int> lineOf; for (int j = 0; j < NV[1]; j++) lineOf[((1u << NV[0]) - 1) & ~BCOL[j]] = j;
    GP.clear(); GL.clear();
    for (int a = 0; a < Q; a++) for (int b = 0; b < Q; b++) for (int c = 0; c < Q; c++) for (int d = 0; d < Q; d++) {
        if (add(mul(a, d), mul(b, Q == 4 ? c : (Q - c) % Q)) == 0 && Q != 4) continue;   // det = ad - bc
        if (Q == 4 && (mul(a, d) ^ mul(b, c)) == 0) continue;
        for (int e = 0; e < Q; e++) for (int f = 0; f < Q; f++) {
            vector<int> pp(NV[0]); for (int x = 0; x < Q; x++) for (int y = 0; y < Q; y++) pp[x * Q + y] = add(add(mul(a, x), mul(b, y)), e) * Q + add(add(mul(c, x), mul(d, y)), f);
            vector<int> lp(NV[1]); for (int j = 0; j < NV[1]; j++) { unsigned on = ((1u << NV[0]) - 1) & ~BCOL[j], im = 0; for (int p = 0; p < NV[0]; p++) if (on >> p & 1) im |= 1u << pp[p];
                auto it = lineOf.find(im); if (it == lineOf.end()) { fprintf(stderr, "FATAL group: a map does not send lines to lines\n"); exit(3); } lp[j] = it->second; }
            GP.push_back(pp); GL.push_back(lp); } }
    vector<char> sp(NV[0], 0), sl(NV[1], 0); for (auto& g : GP) sp[g[0]] = 1; for (auto& g : GL) sl[g[0]] = 1;
    for (char c : sp) if (!c) { fprintf(stderr, "FATAL group not transitive on points\n"); exit(3); }
    for (char c : sl) if (!c) { fprintf(stderr, "FATAL group not transitive on lines\n"); exit(3); }
    BYSH.clear(); for (size_t i = 0; i < MAXR.size(); i++) BYSH[{__builtin_popcount(MAXR[i].first), __builtin_popcount(MAXR[i].second)}].push_back((int)i);
}
static inline unsigned imgMask(const vector<int>& perm, unsigned m) { unsigned r = 0; while (m) { int b = __builtin_ctz(m); m &= m - 1; r |= 1u << perm[b]; } return r; }
static mutex FMU; static map<pair<int,int>, vector<int>> REPS; static map<array<int,5>, int> MC; static map<array<int,5>, char> RC; static map<array<int,3>, char> SC;
static vector<int> repsOf(pair<int,int> A) {
    { lock_guard<mutex> g(FMU); auto it = REPS.find(A); if (it != REPS.end()) return it->second; }
    vector<int> reps; set<pair<unsigned,unsigned>> seen;
    for (int a : BYSH[A]) { if (seen.count(MAXR[a])) continue; reps.push_back(a);
        for (size_t g = 0; g < GP.size(); g++) seen.insert({imgMask(GP[g], MAXR[a].first), imgMask(GL[g], MAXR[a].second)}); }
    if (seen.size() != BYSH[A].size()) { fprintf(stderr, "FATAL orbits of shape %dx%d do not match its rectangles\n", A.first, A.second); exit(3); }
    lock_guard<mutex> g(FMU); return REPS[A] = reps;
}
static int Mof(int s, pair<int,int> A, pair<int,int> B, int th) {   // largest overlap on shore s of distinct rectangles of shapes A, B
    array<int,5> key = {s, A.first, A.second, B.first, B.second}; if (A > B) key = {s, B.first, B.second, A.first, A.second};
    { lock_guard<mutex> g(FMU); auto it = MC.find(key); if (it != MC.end()) return it->second; }
    vector<int> ra = repsOf(A); const vector<int>& lb = BYSH[B]; atomic<int> best(0);
    parallelFor((int)ra.size(), th, [&](int x) { int a = ra[x], loc = 0; unsigned oa = s == 0 ? MAXR[a].first : MAXR[a].second;
        for (int b : lb) if (b != a) loc = max(loc, __builtin_popcount(oa & (s == 0 ? MAXR[b].first : MAXR[b].second)));
        int cur = best.load(); while (loc > cur && !best.compare_exchange_weak(cur, loc)) {} });
    lock_guard<mutex> g(FMU); return MC[key] = best.load();
}
static bool realOf(int s, pair<int,int> A, pair<int,int> B) {   // B = {0,0}: one rectangle. At point 0 / line 0 (transitive)
    array<int,5> key = {s, A.first, A.second, B.first, B.second}; if (B.first && A > B) key = {s, B.first, B.second, A.first, A.second};
    { lock_guard<mutex> g(FMU); auto it = RC.find(key); if (it != RC.end()) return it->second; }
    unsigned Z = s == 0 ? (((1u << NV[1]) - 1) & ~BROW[0]) : BCOL[0]; int nz = __builtin_popcount(Z);
    auto thr = [&](pair<int,int> S) { vector<unsigned> o; for (int a : BYSH[S]) { bool in = s == 0 ? (MAXR[a].first & 1) : (MAXR[a].second & 1); if (in) o.push_back(s == 0 ? MAXR[a].second : MAXR[a].first); } return o; };
    bool ok = false; vector<unsigned> oa = thr(A);
    if (!B.first) { for (unsigned o : oa) if ((o & Z) == Z) { ok = true; break; } }
    else { vector<unsigned> ob = thr(B);
        for (size_t x = 0; x < oa.size() && !ok; x++) { if (__builtin_popcount(oa[x] & Z) + (s == 0 ? B.second : B.first) < nz) continue;
            for (size_t y = 0; y < ob.size(); y++) if ((oa[x] != ob[y] || A != B) && ((oa[x] | ob[y]) & Z) == Z) { ok = true; break; } } }
    lock_guard<mutex> g(FMU); return RC[key] = ok;
}
static bool satOf(int s, pair<int,int> K) {   // no rectangle of shape K through v contains S(v, w), any v != w
    array<int,3> key = {s, K.first, K.second}; { lock_guard<mutex> g(FMU); auto it = SC.find(key); if (it != SC.end()) return it->second; }
    bool sat = true;
    for (int v = 0; v < NV[s] && sat; v++) for (int w = 0; w < NV[s] && sat; w++) { if (v == w) continue;
        unsigned S = s == 0 ? (BROW[w] & ~BROW[v]) : ((((1u << NV[0]) - 1) & ~BCOL[w]) & BCOL[v]);
        for (int a : BYSH[K]) { bool in = s == 0 ? (MAXR[a].first >> v & 1) : (MAXR[a].second >> v & 1); unsigned o = s == 0 ? MAXR[a].second : MAXR[a].first;
            if (in && (o & S) == S) { sat = false; break; } } }
    lock_guard<mutex> g(FMU); return SC[key] = sat;
}
struct CfgA { uint8_t c[36] = {0}; uint8_t n = 0; int operator[](int i) const { return c[i]; } size_t size() const { return n; }   // v19
    vector<int> vec() const { return vector<int>(c, c + n); }
    bool operator==(const vector<int>& v) const { if (v.size() != n) return false; for (int i = 0; i < n; i++) if (v[i] != c[i]) return false; return true; }
    void set(const vector<int>& v) { if (v.size() > 36) { fprintf(stderr, "CfgA: more than 36 shapes\n"); exit(3); } n = (uint8_t)v.size(); for (size_t i = 0; i < v.size(); i++) { if (v[i] < 0 || v[i] > 255) { fprintf(stderr, "CfgA: count out of range\n"); exit(3); } c[i] = (uint8_t)v[i]; } } };
struct Prof { CfgA cfg; int e, W, cnt; unsigned availMask; uint32_t nfeas[16] = {0}; u64 pk[3] = {0, 0, 0}; u64 supp = 0; bool degOK = true; };   // v19: no heap lists
struct Part { vector<int> parts; int a, len, q; unsigned mask; };
struct Case {
    int K, CAP, C2, XMIN, XMAX, BUDGET, ALO, AHI, NSH, EMAX[2], XMAXO = -1; double NEED; int LIM[3] = {-1, -1, -1};   // test-only caps: emax0 emax1 max heavy weight   // v5: XMAXO = window top from an XMAX line (floor tests)
    vector<int> H, W, COST, TOP; vector<Prof> PR[2];
    vector<vector<int>> MPAIR[2]; bool SAT[2] = {false, false}; set<vector<int>> REAL2[2]; size_t NCR = 0;   // v11
    vector<char> SATK[2];   // v12: saturated per third shape
    void localFacts(int th) {   // v12: from the per-shape caches
        NCR = 0; for (int i = 0; i < NSH; i++) NCR += BYSH[{H[i], W[i]}].size();
        for (int s = 0; s < 2; s++) {
            MPAIR[s].assign(NSH, vector<int>(NSH, 0)); SATK[s].assign(NSH, 0); REAL2[s].clear(); SAT[s] = true;
            for (int i = 0; i < NSH; i++) { SATK[s][i] = satOf(s, {H[i], W[i]}); if (!SATK[s][i]) SAT[s] = false;
                if (realOf(s, {H[i], W[i]}, {0, 0})) { vector<int> c(NSH, 0); c[i] = 1; REAL2[s].insert(c); }
                for (int j = i; j < NSH; j++) { MPAIR[s][i][j] = Mof(s, {H[i], W[i]}, {H[j], W[j]}, th);
                    if (realOf(s, {H[i], W[i]}, {H[j], W[j]})) { vector<int> c(NSH, 0); c[i]++; c[j]++; REAL2[s].insert(c); } } }
            for (auto& p : PR[s]) p.degOK = NODEG || p.cnt >= 3 || REAL2[s].count(p.cfg.vec()) > 0;
        }
    }
 vector<Part> PARTS[2];
    // v19: SCORE0 on demand. Flat table of bit patterns; UNK = not computed yet (a NaN payload never produced by the
    // score function, whose impossible value is the standard NAN). Two threads may compute the same entry: same value.
    static constexpr u64 UNK = 0xFFF8DEADBEEF0001ULL;
    unique_ptr<atomic<u64>[]> SC0; vector<size_t> SC0OFF; vector<int> SC0LEN, SC0MAXON;
    double score0(int pi, int ones) const {
        if (pi < 0 || ones < 0 || ones >= SC0LEN[pi]) return NAN;
        atomic<u64>& slot = SC0[SC0OFF[pi] + ones]; u64 b = slot.load(memory_order_relaxed);
        double v; if (b != UNK) { memcpy(&v, &b, 8); return v; }
        const Part& P = PARTS[0][pi]; v = NAN;
        if (ones <= SC0MAXON[pi]) { ll m = MINSS(P.parts, ones); if (m != LLONG_MAX) v = P.a + ones == 0 ? 0.0 : gRowCls(P.a + ones, P.q + ones, m); }
        memcpy(&b, &v, 8); slot.store(b, memory_order_relaxed); return v; }
    int width(int i, int s) const { return s == 0 ? W[i] : H[i]; }
    int members(int i, int s) const { return s == 0 ? H[i] : W[i]; }
    void genProf(int s, int k, vector<int>& cfg, int w, int cost, int cnt, int nt) {
        if (k == NSH) { if (w >= ZER[s]) { Prof p; p.cfg.set(cfg); p.e = w - ZER[s]; p.W = w; p.cnt = cnt; packCfg(cfg, p.pk, p.supp); PR[s].push_back(p); } return; }
        int wk = width(k, s);
        for (int v = 0; w + v * wk <= ZER[s] + EMAX[s] && cost + v * COST[k] <= BUDGET && cnt + v <= K && nt + v * TOP[k] <= AHI; v++) {
            cfg.push_back(v); genProf(s, k + 1, cfg, w + v * wk, cost + v * COST[k], cnt + v, nt + v * TOP[k]); cfg.pop_back(); }
    }
    void genParts(int s, int rem, int mx, vector<int>& acc, int a) {
        Part p; p.parts = acc; p.a = a; p.len = (int)acc.size(); p.q = 0; p.mask = 0;
        for (int w : acc) { p.q += w * w; p.mask |= 1u << w; }
        if (p.len <= ZER[s]) PARTS[s].push_back(p); else return;
        for (int w = min(rem, mx); w >= 2; w--) { acc.push_back(w); genParts(s, rem - w, w, acc, a + w); acc.pop_back(); }
    }
    void feasCounts(int s, Prof& p) {
        int o = 1 - s, lim = ZER[o] + EMAX[o];
        vector<vector<ll>> dp(K + 1, vector<ll>(lim + 1, 0)); dp[0][0] = 1;
        for (int i = 0; i < NSH; i++) { if (!p.cfg[i]) continue; int wo = width(i, o);
            vector<vector<ll>> nd(K + 1, vector<ll>(lim + 1, 0));
            for (int m = 0; m <= K; m++) for (int x = 0; x <= lim; x++) if (dp[m][x])
                for (int v = 0; v <= p.cfg[i] && m + v <= K && x + v * wo <= lim; v++) nd[m + v][x + v * wo] += dp[m][x];
            dp.swap(nd); }
        for (int w = 0; w < 16; w++) p.nfeas[w] = 0; p.availMask = 0;
        for (int m = 3; m <= K; m++) { int w = m - 1; if (w > p.e || w >= 16) break; ll acc = 0; for (int x = 0; x <= lim; x++) acc += dp[m][x];
            p.nfeas[w] = acc > 4294967295LL ? 4294967295u : (uint32_t)acc; if (acc) p.availMask |= 1u << w; }   // v19: saturating uint32
    }
    int emaxLin(int side) const {   // linear route (lp14.Model.emax_lin), with a margin that can only make the cap larger
        double sl = 0; for (int e = 1; e < 300; e++) sl = max(sl, (side ? gColPlain(e, e * (double)e) : gRowPlain(e, e * (double)e)) / e);
        int best = 0;
        for (int e = 0; e <= XMAX; e++) { double g = side ? gColPlain(e, e * (double)e) : gRowPlain(e, e * (double)e);
            if (!(g + sl * (XMAX - e) < NEED - 1e-9)) best = e; }
        return best;
    }
    void setup(int th, bool lp = true) {
        NEED = (double)Q * (Q * Q - K); int xfull = AHI * CAP + (K - AHI) * C2 - NZT; XMAX = XMAXO >= 0 ? min(XMAXO, xfull) : xfull; BUDGET = xfull - XMIN;   // v5: the budget never shrinks with the window
        COST.resize(NSH); TOP.resize(NSH);
        for (int i = 0; i < NSH; i++) { int ar = H[i] * W[i]; TOP[i] = ar == CAP; COST[i] = TOP[i] ? 0 : C2 - ar; }
        EMAX[0] = emaxLin(0); EMAX[1] = emaxLin(1);
        if (LIM[0] >= 0) { EMAX[0] = min(EMAX[0], LIM[0]); EMAX[1] = min(EMAX[1], LIM[1]); }
        for (int s = 0; s < 2; s++) { vector<int> cfg; genProf(s, 0, cfg, 0, 0, 0, 0); }
        if (!lp) return;   // check mode: profiles only
        localFacts(th);   // v11
        for (int s = 0; s < 2; s++) { vector<int> acc; genParts(s, EMAX[s], min(LIM[2] >= 0 ? LIM[2] : K - 1, 15), acc, 0); }
        int n0 = (int)PR[0].size(), n1 = (int)PR[1].size();
        parallelFor(n0 + n1, th, [&](int j) { if (j < n0) feasCounts(0, PR[0][j]); else feasCounts(1, PR[1][j - n0]); });
        { size_t np = PARTS[0].size(), tot = 0; SC0OFF.assign(np, 0); SC0LEN.assign(np, 0); SC0MAXON.assign(np, 0);   // v19: sizes only
          for (size_t pi = 0; pi < np; pi++) { const Part& P = PARTS[0][pi]; SC0OFF[pi] = tot; SC0LEN[pi] = max(0, EMAX[0] - P.a) + 1;
              SC0MAXON[pi] = min(EMAX[0] - P.a, ZER[0] - P.len); tot += SC0LEN[pi]; }
          SC0.reset(new atomic<u64>[tot ? tot : 1]); for (size_t i = 0; i < tot; i++) SC0[i].store(UNK, memory_order_relaxed); }
        if (getenv("NODELP_EAGER")) parallelFor((int)PARTS[0].size(), th, [&](int pi) { for (int o = 0; o < SC0LEN[pi]; o++) score0(pi, o); });   // v19 test: v18's eager fill
    }
};
struct Tag { vector<int> c; int m, oppw[2]; double y; u64 pk[3] = {0, 0, 0}; u64 supp = 0; };
struct Best { double val, rc; int pi, sq; vector<int> chosen; vector<pair<int,int>> o2; int dk = -1; };   // v21: dk = designated part (marked cell)   // v18: o2 = (pair index i*n+j, count)
static bool containsV(const vector<int>& cfg, const vector<int>& sub) { for (size_t i = 0; i < cfg.size(); i++) if (sub[i] > cfg[i]) return false; return true; }
// best pattern of profile idx: max beta*score + sum of tag values (price14.priceOne with cnt = 0)
// v22: a point pattern's coefficient in the H456 row (scaled by 1/1000); parts = heavy weights (multiplicity - 1 >= 2)
static double hcoef(const vector<int>& parts, int ones) {
    int mx = 0, ev = ones; for (int w : parts) { mx = max(mx, w); if (w & 1) ev++; }
    return 5.162 * (mx >= 3) + 0.946 * (mx >= 4) + 2.074 * (mx >= 5) - 1.275 * ev; }
static void priceOne(const Case& C, int s, int idx, double beta, const vector<double>& inc, const vector<Tag>& tags, Best* out, double yOnes = 0, const vector<double>* padd = nullptr, const vector<double>* y2 = nullptr, bool big = false, double yEv = 0, const vector<double>* ylink = nullptr, double yH = 0) {   // v22: yH = H456 row dual (points only)   // v20: big = only patterns with a part >= 3; v21: yEv = even-row dual, ylink = link dual per tag (marked classes)
    const Prof& p = C.PR[s][idx];
    // v18: pairs present at this point/line, their caps and dual values; G[k] = best split of k ones (greedy)
    vector<int> o2i, o2c; vector<double> o2v; vector<double> G;
    if (y2) { int n = C.NSH;
        for (int i = 0; i < n; i++) if (p.cfg[i]) for (int j = i; j < n; j++) if (p.cfg[j]) {
            int pr = i == j ? p.cfg[i] * (p.cfg[i] - 1) / 2 : p.cfg[i] * p.cfg[j]; int cap = pr * C.MPAIR[1 - s][i][j]; if (cap <= 0) continue;
            o2i.push_back(i * n + j); o2c.push_back(cap); o2v.push_back((s == 0 ? 1.0 : -1.0) * (*y2)[i * n + j]); }
        vector<int> ord(o2i.size()); iota(ord.begin(), ord.end(), 0); sort(ord.begin(), ord.end(), [&](int a, int b) { return o2v[a] > o2v[b]; });
        G.assign(p.e + 1, -1e300); G[0] = 0; size_t q = 0; int used = 0;
        for (int k = 1; k <= p.e; k++) { while (q < ord.size() && used >= o2c[ord[q]]) { q++; used = 0; } if (q >= ord.size()) break; G[k] = G[k - 1] + o2v[ord[q]]; used++; }
        out->o2.clear(); } int o = 1 - s; double sgn = s ? 1.0 : -1.0; int lim = ZER[o] + C.EMAX[o];
    double bw[16]; int bt[16]; ll seenCnt[16];
    for (int w = 0; w < 16; w++) { bw[w] = -1e300; bt[w] = -2; seenCnt[w] = 0; }
    double bwD[16]; int btD[16]; double lsg = s ? -1.0 : 1.0;   // v21: best value per weight when the part is the designated (linked) one
    for (int w = 0; w < 16; w++) { bwD[w] = -1e300; btD[w] = -2; }
    for (size_t t = 0; t < tags.size(); t++) { const Tag& T = tags[t]; int w = T.m - 1;
        if (w < 2 || w >= 16 || w > p.e || T.oppw[o] > lim || (T.supp & ~p.supp) || !fitsPk(p.pk, T.pk)) continue;
        seenCnt[w]++; double u = sgn * T.y; if (u > bw[w]) { bw[w] = u; bt[w] = (int)t; }
        if (ylink) { double ud = u + lsg * (*ylink)[t]; if (ud > bwD[w]) { bwD[w] = ud; btD[w] = (int)t; } } }
    unsigned avail = 0;
    for (int w = 2; w <= min(p.e, min(C.K - 1, 15)); w++) {
        if (p.nfeas[w] > seenCnt[w] && 0.0 > bw[w]) { bw[w] = 0.0; bt[w] = -1; }
        if (ylink && p.nfeas[w] > seenCnt[w] && 0.0 > bwD[w]) { bwD[w] = 0.0; btD[w] = -1; }   // v21: an unseen tag has no tag row and no link row
        if (bt[w] != -2) avail |= 1u << w; }
    double incs = 0; for (int i = 0; i < C.NSH; i++) incs += p.cfg[i] * inc[i];
    if (padd) incs += (*padd)[idx];   // v11: pair rows
    double best = -1e300; int bp = -1, bsq = 0, bdk = -1;
    for (size_t pi = 0; pi < C.PARTS[s].size(); pi++) {
        const Part& P = C.PARTS[s][pi]; if (P.a > p.e || (P.mask & ~avail)) continue;
        if (big && (P.len == 0 || P.parts[0] < 3)) continue;   // v20: marked cell
        int ones = p.e - P.a; if (P.len + ones > ZER[s]) continue;
        double sc = s == 0 ? C.score0(pi, ones) : gCol(p.e, P.q + ones);   // v19
        if (sc != sc) continue;
        double v = beta * sc + (s == 0 ? 1.0 : -1.0) * yOnes * ones; for (int w : P.parts) v += bw[w];   // v3: ones row (+ points, - lines)
        if (y2) { if (G[ones] <= -1e299) continue; v += G[ones]; }   // v18
        if (yEv != 0) { int ev = ones; for (int w : P.parts) if (w & 1) ev++; v += yEv * ev; }   // v21: even-cell row
        if (yH != 0) v += yH * hcoef(P.parts, ones);   // v22
        int dk = -1;
        if (ylink) { double ex = -1e300; for (int k = 0; k < P.len; k++) { int w = P.parts[k]; if (w < 3 || btD[w] == -2) continue;   // v21: best designation
                double d = bwD[w] - bw[w]; if (d > ex) { ex = d; dk = k; } }
            if (dk < 0) continue; v += ex; }
        if (v > best) { best = v; bp = (int)pi; bsq = P.q + ones; bdk = dk; } }
    out->pi = bp; out->val = best + incs; out->rc = -best - incs; out->sq = bsq; out->chosen.clear(); out->dk = bdk;
    if (bp >= 0) { const vector<int>& PP = C.PARTS[s][bp].parts; for (int k = 0; k < (int)PP.size(); k++) out->chosen.push_back(k == bdk ? btD[PP[k]] : bt[PP[k]]); }
    if (y2 && bp >= 0) {   // v18: the split behind G[ones] for the chosen pattern
        int ones = p.e - C.PARTS[s][bp].a; vector<int> ord(o2i.size()); iota(ord.begin(), ord.end(), 0); sort(ord.begin(), ord.end(), [&](int a, int b) { return o2v[a] > o2v[b]; });
        for (int q : ord) { if (!ones) break; int t = min(ones, o2c[q]); out->o2.push_back({o2i[q], t}); ones -= t; }
        sort(out->o2.begin(), out->o2.end()); }
}
static bool findUnseen(const Case& C, int s, const Prof& p, int w, const set<vector<int>>& seen, vector<int>& sub, int i, int m, int x) {
    int o = 1 - s, lim = ZER[o] + C.EMAX[o];
    if (i == C.NSH) return m == w + 1 && !seen.count(sub);
    for (int v = 0; v <= p.cfg[i] && m + v <= w + 1 && x + v * C.width(i, o) <= lim; v++) {
        sub[i] = v; if (findUnseen(C, s, p, w, seen, sub, i + 1, m + v, x + v * C.width(i, o))) return true; }
    sub[i] = 0; return false;
}
// the real cover's own objective t* = min(sum over points, sum over lines) of the score of its TRUE pattern (the LP
// column it uses): the node LP value, and every upper bound, must be >= t* at any node cut from that cover (test).
static double coverT(const vector<pair<unsigned, unsigned>>& cv) {
    int M[25][30] = {}; for (auto& r : cv) for (int p = 0; p < NV[0]; p++) if (r.first >> p & 1) for (int l = 0; l < NV[1]; l++) if (r.second >> l & 1) M[p][l]++;
    double tot[2] = {0, 0};
    for (int s = 0; s < 2; s++) for (int v = 0; v < NV[s]; v++) {
        int E = 0, q = 0, ones = 0; vector<int> heavy;
        for (int o = 0; o < NV[1 - s]; o++) { int m = s == 0 ? M[v][o] : M[o][v]; if (m < 2) continue; int w = m - 1; E += w; q += w * w; if (w == 1) ones++; else heavy.push_back(w); }
        if (E == 0) continue; sort(heavy.rbegin(), heavy.rend());
        tot[s] += s == 0 ? gRowCls(E, q, MINSS(heavy, ones)) : gCol(E, q); }
    return min(tot[0], tot[1]);
}
struct NodeRes { string status; double value = NAN, upper = NAN, mip = NAN, mipbound = NAN; int rounds = 0, classes = 0; size_t cols = 0, tags = 0; double secs = 0;
    double tAllow = 0, tInit = 0, tLP = 0, tPrice = 0, tAdd = 0; size_t nInit = 0; string cert; };   // v4: per-phase timers (seconds), initial column count
static double CLOSEMARGIN = 1e-6;   // v8: env NODELP_MARGIN (default 1e-6, as v7): close only with this much room, so rounding to the certificate grid keeps the bound below the need
static bool TRACE = false; static int SEEDK = 40, CAPC = 200; static const double PEN = 1e3;   // v5: env NODELP_SEED (0 = v4 full seeding), NODELP_CAPC (0 = no cap)
static FILE* CERTF = nullptr; static mutex CERTMU;   // v5: certificates of closed nodes (OUT.certs)   // env NODELP_TRACE=1: one stderr line per round
// the node rule for point/line v of side s (shared by solve and check)
static bool allowedRule(const Case& C, const Prof& p, const vector<int>& Fv, int Fw, int Fc, int u, int L, const vector<int>& xc = {}) {
    if (p.W - Fw < u || p.cnt - Fc > L) return false;
    if (!xc.empty()) for (int i = 0; i < C.NSH; i++) if (p.cfg[i] > xc[i]) return false;   // v10: local count cap
    if (!p.degOK) return false;   // v11: degree rule
    for (int i = 0; i < C.NSH; i++) if (p.cfg[i] < Fv[i]) return false;
    return true;
}
static NodeRes solveNode(const Case& C, const vector<pair<unsigned, unsigned>>& fixed, int inner, int maxRounds, const string& nid = "", const vector<int>& xc0 = {}, const vector<int>& bxl = {}, const vector<int>& bxh = {}, int mcP = -1, int mcL = -1, int evmin = 0, bool h456 = false) {   // v21: evmin; v22: h456
    const bool BOX = !bxl.empty();   // v16
    const vector<int>& xc = xc0; const vector<int>& xcap = BOX ? bxh : xc0;
    auto t0 = chrono::steady_clock::now(); NodeRes R;
    auto secs = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    double tMark = 0; auto lap = [&]() { double t = secs(), d = t - tMark; tMark = t; return d; };
    int n = C.NSH; vector<int> fixcnt(n, 0); int ntop = 0;
    if (mcP >= 0 && (!fixed.empty() || mcP >= NV[0] || mcL < 0 || mcL >= NV[1] || (BROW[mcP] >> mcL & 1))) { R.status = "error:MCELL needs no fixed rectangles and a zero cell"; R.secs = secs(); return R; }   // v20
    if (h456 && (int)xc0.size() != n) { R.status = "error:H456 needs COUNTS"; R.secs = secs(); return R; }   // v22
    vector<vector<vector<int>>> F(2); F[0].assign(NV[0], vector<int>(n, 0)); F[1].assign(NV[1], vector<int>(n, 0));
    vector<unsigned> covP(NV[0], 0), covL(NV[1], 0);
    for (auto& r : fixed) {
        int h = __builtin_popcount(r.first), w = __builtin_popcount(r.second), i = -1;
        for (int k = 0; k < n; k++) if (C.H[k] == h && C.W[k] == w) i = k;
        if (i < 0) { R.status = "closed"; R.value = -INFINITY; R.upper = -INFINITY; R.secs = secs(); return R; }   // shape outside the case
        fixcnt[i]++; ntop += C.TOP[i];
        for (int p = 0; p < NV[0]; p++) if (r.first >> p & 1) { F[0][p][i]++; covP[p] |= r.second; }
        for (int l = 0; l < NV[1]; l++) if (r.second >> l & 1) { F[1][l][i]++; covL[l] |= r.first; }
    }
    if (BOX) { bool bad = (int)bxl.size() != n || (int)bxh.size() != n; for (int i = 0; !bad && i < n; i++) if (bxh[i] < fixcnt[i] || bxl[i] > bxh[i]) bad = true;
        if (bad) { R.status = "closed"; R.value = R.upper = -INFINITY; R.secs = secs(); return R; } }   // v16
    if (!xc.empty()) { bool bad = (int)xc.size() != n; for (int i = 0; !bad && i < n; i++) if (xc[i] < fixcnt[i]) bad = true;
        if (bad) { R.status = "closed"; R.value = R.upper = -INFINITY; R.secs = secs(); return R; } }   // v8: counts below the fixed ones
    int L = C.K - (int)fixed.size();
    if (L < 0 || ntop > C.AHI) { R.status = "closed"; R.value = R.upper = -INFINITY; R.secs = secs(); return R; }
    vector<int> u[2]; for (int p = 0; p < NV[0]; p++) u[0].push_back(ZER[0] - __builtin_popcount(covP[p]));
    for (int l = 0; l < NV[1]; l++) u[1].push_back(ZER[1] - __builtin_popcount(covL[l]));
    // v2: points (lines) with the same fixed shapes F_v and the same bare count u_v are interchangeable (every other
    // row only sees sums over v), so they form one CLASS with a convexity row of right-hand side = class size. Same LP
    // value (split a class solution equally over its members); with nothing fixed this is the whole-case LP.
    vector<vector<int>> allowed[2]; vector<int> ccount[2]; int mcls[2] = {-1, -1}; lap();   // v20: mcls = the marked class per side
    for (int s = 0; s < 2; s++) {
        map<pair<vector<int>, int>, int> cid; vector<int> rep;
        for (int v = 0; v < NV[s]; v++) { bool mk = mcP >= 0 && v == (s == 0 ? mcP : mcL);   // v20: the marked point / line is its own class
            auto key = make_pair(F[s][v], 2 * u[s][v] + (mk ? 1 : 0)); auto it = cid.find(key);
            if (it == cid.end()) { if (mk) mcls[s] = (int)rep.size(); cid[key] = (int)rep.size(); rep.push_back(v); ccount[s].push_back(1); } else ccount[s][it->second]++; }
        int nc = (int)rep.size(); vector<int> Fw(nc, 0), Fc(nc, 0);
        for (int c = 0; c < nc; c++) for (int i = 0; i < n; i++) { Fw[c] += F[s][rep[c]][i] * C.width(i, s); Fc[c] += F[s][rep[c]][i]; }
        allowed[s].assign(C.PR[s].size(), {}); vector<char> any(nc, 0);
        parallelFor((int)C.PR[s].size(), innerNow(), [&](int j) { const Prof& p = C.PR[s][j];   // v5: in parallel (each j writes only its own list)
            for (int c = 0; c < nc; c++) if (allowedRule(C, p, F[s][rep[c]], Fw[c], Fc[c], u[s][rep[c]], L, xcap) && (c != mcls[s] || p.e >= 3)) allowed[s][j].push_back(c); });   // v20
        for (size_t j = 0; j < C.PR[s].size(); j++) for (int c : allowed[s][j]) any[c] = 1;
        for (int c = 0; c < nc; c++) if (!any[c]) { R.status = "closed"; R.value = R.upper = -INFINITY; R.secs = secs(); return R; }
    }
    R.classes = (int)(ccount[0].size() + ccount[1].size()); R.tAllow = lap();
    // rows
    int NC0 = (int)ccount[0].size(), NC1 = (int)ccount[1].size();
    int R_INC[2] = {0, n}, R_CONV[2] = {2 * n, 2 * n + NC0}, b = 2 * n + NC0 + NC1, R_SUMX = b, R_AREA = b + 1, R_CAP = b + 2, R_SC[2] = {b + 3, b + 4}, R_ONES = b + 5;
    int nrows = b + 6;   // v3: R_ONES = sum_points (cells covered exactly twice) - sum_lines (same) = 0
    Highs h; h.setOptionValue("output_flag", false); h.setOptionValue("threads", 1); h.setOptionValue("solver", "simplex");
    { vector<double> lo(nrows, 0), up(nrows, 0);
      for (int s = 0; s < 2; s++) for (size_t c = 0; c < ccount[s].size(); c++) lo[R_CONV[s] + c] = up[R_CONV[s] + c] = ccount[s][c];
      lo[R_SUMX] = up[R_SUMX] = C.K; lo[R_AREA] = NZT + C.XMIN; up[R_AREA] = NZT + C.XMAX; lo[R_CAP] = C.ALO; up[R_CAP] = C.AHI;
      for (int s = 0; s < 2; s++) { lo[R_SC[s]] = 0; up[R_SC[s]] = kHighsInf; }
      lo[R_ONES] = up[R_ONES] = 0;
      vector<HighsInt> st(nrows + 1, 0); h.addRows(nrows, lo.data(), up.data(), 0, st.data(), nullptr, nullptr); }
    // v11: pair rows (pinned counts only): row k = (side, i, j, M, coefficient per profile computed in pcoef)
    struct PRow { int s, i, j, M, row; long long N; int v = -1; double ai = 0, aj = 0; }; vector<PRow> prows;   // v16: v >= 0 = box row (McCormick variant), x_i, x_j coefficients ai, aj
    auto pairsOf = [&](const CfgA& c, int i, int j) -> int { return i == j ? c[i] * (c[i] - 1) / 2 : c[i] * c[j]; };
    auto pcoef = [&](const PRow& r, const Prof& p) -> int { int pr = pairsOf(p.cfg, r.i, r.j); if (!pr) return 0;
        int sp = 0; if (p.cnt == 3) { int t[3], k = 0; for (int x = 0; x < n; x++) for (int c = 0; c < p.cfg[x]; c++) t[k++] = x;   // v12: the 3 pairs, each with its third shape
            for (int x = 0; x < 3; x++) for (int y = x + 1; y < 3; y++) { int z = 3 - x - y; if (min(t[x], t[y]) == r.i && max(t[x], t[y]) == r.j && C.SATK[r.s][t[z]]) sp++; } }
        return pr + (r.M - 1) * sp; };
    if (!xc.empty() && !NOPAIRS) for (int s = 0; s < 2; s++) for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        long long N = i == j ? (long long)xc[i] * (xc[i] - 1) / 2 : (long long)xc[i] * xc[j]; if (N <= 0) continue;
        PRow r{s, i, j, C.MPAIR[s][i][j], nrows++, N}; HighsInt st0 = 0; h.addRow(-kHighsInf, (double)r.M * N, 0, &st0, nullptr); prows.push_back(r); }
    if (BOX && !NOPAIRS) for (int s = 0; s < 2; s++) for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {   // v16: rows sum_v a(cfg_v) - M (ai x_i + aj x_j) <= M c
        if (bxh[i] == 0 || bxh[j] == 0 || (i == j && bxh[i] < 2)) continue; int M = C.MPAIR[s][i][j];
        int nv = i == j ? 1 : 2;
        for (int v = 0; v < nv; v++) { double ai, aj, c;
            if (i == j) { ai = (bxl[i] + bxh[i] - 1) / 2.0; aj = 0; c = -(double)bxl[i] * bxh[i] / 2.0; }
            else if (v == 0) { ai = bxh[j]; aj = bxl[i]; c = -(double)bxl[i] * bxh[j]; }
            else { ai = bxl[j]; aj = bxh[i]; c = -(double)bxh[i] * bxl[j]; }
            PRow r{s, i, j, M, nrows++, 0, v, ai, aj}; HighsInt st0 = 0; h.addRow(-kHighsInf, (double)M * c, 0, &st0, nullptr); prows.push_back(r); } }
    int R_EV[2] = {-1, -1};   // v21: even-cell rows (>= evmin)
    if (evmin > 0) for (int s = 0; s < 2; s++) { R_EV[s] = nrows++; HighsInt st0 = 0; h.addRow(evmin, kHighsInf, 0, &st0, nullptr); }
    int R_H = -1; if (h456) { R_H = nrows++; HighsInt st0 = 0; h.addRow(1441.3, kHighsInf, 0, &st0, nullptr); }   // v22
    vector<int> R_O2(n * n, -1);   // v18: one equality row per shape pair i <= j
    if (ONES2) for (int i = 0; i < n; i++) for (int j = i; j < n; j++) { R_O2[i * n + j] = nrows++; HighsInt st0 = 0; h.addRow(0, 0, 0, &st0, nullptr); }
    for (int i = 0; i < n; i++) {
        vector<HighsInt> ix = {R_INC[0] + i, R_INC[1] + i, R_SUMX, R_AREA}; vector<double> vv = {(double)-C.members(i, 0), (double)-C.members(i, 1), 1.0, (double)(C.H[i] * C.W[i])};
        if (C.TOP[i]) { ix.push_back(R_CAP); vv.push_back(1); }
        if (R_H >= 0) { ix.push_back(R_H); vv.push_back(2.1 * C.H[i] * C.W[i]); }   // v22
        double xlo = fixcnt[i], xhi = C.K; if (!xc.empty()) xlo = xhi = xc[i];   // v8
        if (BOX) { xlo = max(fixcnt[i], bxl[i]); xhi = bxh[i];   // v16: box bounds and the x terms of the pair rows
            for (auto& r : prows) if (r.v >= 0) { double a = (r.i == i ? r.ai : 0) + (r.j == i && r.i != r.j ? r.aj : 0); if (a != 0) { ix.push_back(r.row); vv.push_back(-(double)r.M * a); } } }
        h.addCol(0, xlo, xhi, (HighsInt)ix.size(), ix.data(), vv.data()); }
    { HighsInt ix[2] = {R_SC[0], R_SC[1]}; double vv[2] = {-1, -1}; h.addCol(-1, -kHighsInf, kHighsInf, 2, ix, vv); }
    map<vector<int>, int> slot; vector<vector<int>> slotKey; set<tuple<int,int,int,int,vector<int>>> seenCol; size_t ncols = 0;
    vector<int> slackCols;   // column indices of tag slacks
    int ncolIdx = n + 1;
    if (ONESROW) for (double sg : {1.0, -1.0}) { HighsInt ix = R_ONES; double vv = sg; h.addCol(1e3, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }   // v3: penalty slacks, like the tag rows
    for (int r : R_O2) if (r >= 0) for (double sg : {1.0, -1.0}) { HighsInt ix = r; double vv = sg; h.addCol(1e3, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }   // v18
    for (int s = 0; s < 2; s++) if (R_EV[s] >= 0) { HighsInt ix = R_EV[s]; double vv = 1.0; h.addCol(1e3, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }   // v21
    if (R_H >= 0) { HighsInt ix = R_H; double vv = 1.0; h.addCol(1e3, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }   // v22
    map<vector<int>, int> lslot; vector<vector<int>> lslotKey;   // v21: link rows per tag
    auto linkRow = [&](const vector<int>& sub) {
        auto it = lslot.find(sub); if (it != lslot.end()) return it->second;
        int r = nrows++; HighsInt st0 = 0; h.addRow(0, 0, 0, &st0, nullptr); lslot[sub] = r; lslotKey.push_back(sub);
        for (double sg : {1.0, -1.0}) { HighsInt ix = r; double vv = sg; h.addCol(1e3, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }
        return r; };
    auto tagRow = [&](const vector<int>& sub) {
        auto it = slot.find(sub); if (it != slot.end()) return it->second;
        int r = nrows++; HighsInt st0 = 0; h.addRow(0, 0, 0, &st0, nullptr); slot[sub] = r; slotKey.push_back(sub);
        for (double sg : {1.0, -1.0}) { HighsInt ix = r; double vv = sg; h.addCol(1e3, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }
        return r; };
    auto addPattern = [&](int s, int j, const vector<int>& vs, const Best& B, const vector<Tag>& tags, const set<vector<int>>& seenTags) {
        const Prof& p = C.PR[s][j]; const Part& P = C.PARTS[s][B.pi]; int ones = p.e - P.a;
        double sc = s == 0 ? C.score0(B.pi, ones) : gCol(p.e, P.q + ones);   // v19
        vector<vector<int>> subs;
        for (size_t k = 0; k < P.parts.size(); k++) {
            vector<int> sub;
            if (B.chosen[k] >= 0) sub = tags[B.chosen[k]].c;
            else { sub.assign(n, 0); if (!findUnseen(C, s, p, P.parts[k], seenTags, sub, 0, 0, 0)) return 0; }
            subs.push_back(sub); }
        map<int, int> ent; for (auto& sb : subs) ent[tagRow(sb)]++;
        vector<int> key; for (auto& e : ent) { key.push_back(e.first); key.push_back(e.second); }
        int lrow = -1; if (B.dk >= 0) { lrow = linkRow(subs[B.dk]); key.push_back(-3); key.push_back(lrow); }   // v21: designated tag
        int evc = ones; for (int w : P.parts) if (w & 1) evc++;   // v21
        if (ONES2) { key.push_back(-1); for (auto& q : B.o2) { key.push_back(q.first); key.push_back(q.second); } }   // v18
        int added = 0;
        for (int v : vs) {
            auto kk = make_tuple(s, v, j, B.sq, key); if (seenCol.count(kk)) continue; seenCol.insert(kk);
            vector<HighsInt> ix = {R_CONV[s] + v, R_SC[s]}; vector<double> vv = {1.0, sc};
            if (ones && ONESROW) { ix.push_back(R_ONES); vv.push_back(s == 0 ? ones : -ones); }
            if (ONES2) { int tot = 0; for (auto& q : B.o2) { ix.push_back(R_O2[q.first]); vv.push_back(s == 0 ? q.second : -q.second); tot += q.second; }
                if (tot != ones) { fprintf(stderr, "v18 internal: ones split %d != ones %d\n", tot, ones); exit(4); } }
            for (int i = 0; i < n; i++) if (p.cfg[i]) { ix.push_back(R_INC[s] + i); vv.push_back(p.cfg[i]); }
            for (auto& e : ent) { ix.push_back(e.first); vv.push_back(s ? e.second : -e.second); }
            if (lrow >= 0) { ix.push_back(lrow); vv.push_back(s == 0 ? 1.0 : -1.0); }   // v21
            if (R_EV[s] >= 0 && evc) { ix.push_back(R_EV[s]); vv.push_back(evc); }   // v21
            if (s == 0 && R_H >= 0) { double hc = hcoef(P.parts, ones); if (hc != 0) { ix.push_back(R_H); vv.push_back(hc); } }   // v22
            for (auto& r : prows) if (r.s == s) { int a = pcoef(r, p); if (a) { ix.push_back(r.row); vv.push_back(a); } }   // v11
            h.addCol(0, 0, kHighsInf, (HighsInt)ix.size(), ix.data(), vv.data()); ncolIdx++; ncols++; added++; }
        return added; };
    // v5: with SEEDK > 0 the master starts small: every class row and every shape-incidence row gets penalised slacks
    // (cost PEN; the master is then a relaxation, so the Lagrangian bound below stays valid, and only the column-free x rows
    // can make it infeasible: that is a real contradiction), and each class gets the SEEDK best columns at zero prices.
    if (SEEDK > 0) {
        for (int s = 0; s < 2; s++) for (size_t c = 0; c < ccount[s].size(); c++) { HighsInt ix = R_CONV[s] + (int)c; double vv = 1.0; h.addCol(PEN, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }
        for (int s = 0; s < 2; s++) for (int i = 0; i < n; i++) for (double sg : {1.0, -1.0}) { HighsInt ix = R_INC[s] + i; double vv = sg; h.addCol(PEN, 0, kHighsInf, 1, &ix, &vv); slackCols.push_back(ncolIdx++); }
    }
    // initial columns: each profile's best-score pattern, for every allowed point/line (v4), or each class's SEEDK best (v5)
    vector<double> zero2(n * n, 0.0);   // v18
    auto inMk = [&](int s, int j) { return mcls[s] >= 0 && find(allowed[s][j].begin(), allowed[s][j].end(), mcls[s]) != allowed[s][j].end(); };   // v20
    vector<double> zeroL;   // v21: no tags yet
    { vector<double> inc0(n, 0); vector<Tag> none; set<vector<int>> seen0; vector<Best> B[2], B3[2];
      for (int s = 0; s < 2; s++) { B[s].resize(C.PR[s].size()); B3[s].resize(C.PR[s].size());
          parallelFor((int)C.PR[s].size(), innerNow(), [&](int j) { if (!allowed[s][j].empty()) priceOne(C, s, j, 1.0, inc0, none, &B[s][j], 0.0, nullptr, ONES2 ? &zero2 : nullptr); else B[s][j].pi = -1;
              if (inMk(s, j)) priceOne(C, s, j, 1.0, inc0, none, &B3[s][j], 0.0, nullptr, ONES2 ? &zero2 : nullptr, true, 0.0, &zeroL); else B3[s][j].pi = -1; });
          auto bOf = [&](int c, int j) -> const Best& { return c == mcls[s] ? B3[s][j] : B[s][j]; };
          if (SEEDK <= 0) { for (size_t j = 0; j < C.PR[s].size(); j++) for (int c : allowed[s][j]) if (bOf(c, (int)j).pi >= 0) R.nInit += addPattern(s, (int)j, {c}, bOf(c, (int)j), none, seen0); }   // v20
          else {
              vector<vector<pair<double,int>>> cand(ccount[s].size());
              for (size_t j = 0; j < C.PR[s].size(); j++) for (int c : allowed[s][j]) if (bOf(c, (int)j).pi >= 0) cand[c].push_back({-bOf(c, (int)j).val, (int)j});   // v20
              map<int, vector<int>> pick, pick3;
              for (size_t c = 0; c < cand.size(); c++) { auto& v = cand[c]; size_t k = min((size_t)SEEDK, v.size());
                  partial_sort(v.begin(), v.begin() + k, v.end()); for (size_t a = 0; a < k; a++) ((int)c == mcls[s] ? pick3 : pick)[v[a].second].push_back((int)c); }
              for (auto& pj : pick) R.nInit += addPattern(s, pj.first, pj.second, B[s][pj.first], none, seen0);
              for (auto& pj : pick3) R.nInit += addPattern(s, pj.first, pj.second, B3[s][pj.first], none, seen0);
          } } }
    R.tInit = lap();
    if (TRACE) fprintf(stderr, "[%s] classes %d, initial columns %zu: allowed %.1fs, initial %.1fs\n", nid.c_str(), R.classes, R.nInit, R.tAllow, R.tInit);
    double best_upper = INFINITY;
    for (int it = 0; it < maxRounds; it++) {
        lap(); h.run(); double dLP = lap(); R.tLP += dLP; HighsModelStatus ms = h.getModelStatus(); R.rounds = it + 1;
        if (ms == HighsModelStatus::kInfeasible) { R.status = "closed"; R.value = R.upper = -INFINITY; break; }
        if (ms != HighsModelStatus::kOptimal) { R.status = "error:" + h.modelStatusToString(ms); break; }
        const HighsSolution& sol = h.getSolution(); const vector<double>& y = sol.row_dual;
        double obj = h.getInfo().objective_function_value; double slackSum = 0;
        for (int c : slackCols) slackSum += sol.col_value[c];
        double tval = sol.col_value[n];
        // duals for pricing
        vector<Tag> tags(slotKey.size());
        for (size_t t = 0; t < slotKey.size(); t++) { Tag& T = tags[t]; T.c = slotKey[t]; T.y = y[slot[slotKey[t]]]; T.m = 0; T.oppw[0] = T.oppw[1] = 0;
            for (int i = 0; i < n; i++) { T.m += T.c[i]; T.oppw[0] += T.c[i] * C.width(i, 0); T.oppw[1] += T.c[i] * C.width(i, 1); }
            packCfg(T.c, T.pk, T.supp); }
        set<vector<int>> seenTags(slotKey.begin(), slotKey.end());
        vector<Best> B[2], B3[2]; double sumMin = 0; int added = 0;
        for (int s = 0; s < 2; s++) {
            vector<double> inc(n); for (int i = 0; i < n; i++) inc[i] = y[R_INC[s] + i];
            double beta = y[R_SC[s]]; B[s].resize(C.PR[s].size());
            double yo = ONESROW ? y[R_ONES] : 0.0;
            vector<double> y2v(n * n, 0.0); if (ONES2) for (int k = 0; k < n * n; k++) if (R_O2[k] >= 0) y2v[k] = y[R_O2[k]];   // v18
            double yev = R_EV[s] >= 0 ? y[R_EV[s]] : 0.0;   // v21
            double yh = (s == 0 && R_H >= 0) ? y[R_H] : 0.0;   // v22
            vector<double> ylk(tags.size(), 0.0); for (size_t t = 0; t < tags.size(); t++) { auto it = lslot.find(tags[t].c); if (it != lslot.end()) ylk[t] = y[it->second]; }   // v21
            vector<double> padd(C.PR[s].size(), 0.0);   // v11: pair-row duals per profile
            for (auto& r : prows) if (r.s == s && y[r.row] != 0) for (size_t j = 0; j < C.PR[s].size(); j++) { int a = pcoef(r, C.PR[s][j]); if (a) padd[j] += y[r.row] * a; }
            B3[s].resize(C.PR[s].size());
            lap(); parallelFor((int)C.PR[s].size(), innerNow(), [&](int j) { if (!allowed[s][j].empty()) priceOne(C, s, j, beta, inc, tags, &B[s][j], yo, &padd, ONES2 ? &y2v : nullptr, false, yev, nullptr, yh); else B[s][j].pi = -1;
                if (inMk(s, j)) priceOne(C, s, j, beta, inc, tags, &B3[s][j], yo, &padd, ONES2 ? &y2v : nullptr, true, yev, &ylk, yh); else B3[s][j].pi = -1; });   // v20, v21
            R.tPrice += lap();
            vector<double> minrc(ccount[s].size(), 0.0); vector<vector<pair<double,int>>> cand(ccount[s].size());
            for (size_t j = 0; j < C.PR[s].size(); j++)
                for (int v : allowed[s][j]) { const Best& bb = v == mcls[s] ? B3[s][j] : B[s][j]; if (bb.pi < 0) continue;   // v20
                    double rc = bb.rc - y[R_CONV[s] + v]; minrc[v] = min(minrc[v], rc); if (rc < -1e-7) cand[v].push_back({rc, (int)j}); }
            map<int, vector<int>> pick, pick3;   // v5: per class only the CAPC most negative (CAPC = 0: all, as v4)
            for (size_t c = 0; c < cand.size(); c++) { auto& v = cand[c]; size_t k = CAPC > 0 ? min((size_t)CAPC, v.size()) : v.size();
                if (k < v.size()) partial_sort(v.begin(), v.begin() + k, v.end()); for (size_t a = 0; a < k; a++) ((int)c == mcls[s] ? pick3 : pick)[v[a].second].push_back((int)c); }
            for (auto& pj : pick) added += addPattern(s, pj.first, pj.second, B[s][pj.first], tags, seenTags);
            for (auto& pj : pick3) added += addPattern(s, pj.first, pj.second, B3[s][pj.first], tags, seenTags);   // v20
            for (size_t c = 0; c < ccount[s].size(); c++) sumMin += ccount[s][c] * minrc[c];   // block rhs = class size
            R.tAdd += lap();
        }
        if (TRACE) fprintf(stderr, "[%s] round %d: value %.4f, cols %zu (+%d), tags %zu, LP %.1fs, price %.1fs, add %.1fs, %.0fs\n", nid.c_str(), it + 1,
                           sol.col_value[n], ncols, added, slotKey.size(), dLP, R.tPrice, R.tAdd, secs());
        double upper = -(obj + sumMin);   // t <= -(penalised LP optimum) <= -(master obj + sum of least reduced costs)
        best_upper = min(best_upper, upper); R.upper = best_upper; R.value = tval;
        if (best_upper < C.NEED - CLOSEMARGIN) { R.status = "closed";
            if (CERTF) {   // v5: certificate (checked by chk14node.exe, which recomputes everything else itself)
                auto r6 = [](double v) { return (long long)llround(v * 1e6); }; string o;
                char b[256]; if (Q != 5) o += "BOARD " + to_string(Q) + "\n"; snprintf(b, sizeof b, "NODECERT %s\nCASEC %d %d %d %d %d %d %d\nSHAPES %d", nid.c_str(), C.K, C.CAP, C.C2, C.ALO, C.AHI, C.XMIN, C.XMAX, n); o += b;
                for (int i = 0; i < n; i++) { snprintf(b, sizeof b, " %d %d", C.H[i], C.W[i]); o += b; }
                snprintf(b, sizeof b, "\nFIXED %zu", fixed.size()); o += b;
                for (auto& r : fixed) { snprintf(b, sizeof b, " %u %u", r.first, r.second); o += b; }
                if (mcP >= 0) { snprintf(b, sizeof b, "\nMCELL %d %d", mcP, mcL); o += b; }   // v20
                if (!xc.empty()) { snprintf(b, sizeof b, "\nCOUNTS %d", n); o += b; for (int c : xc) { snprintf(b, sizeof b, " %d", c); o += b; } }   // v8
                if (BOX) { snprintf(b, sizeof b, "\nCRANGE %d", n); o += b; for (int c : bxl) { snprintf(b, sizeof b, " %d", c); o += b; } for (int c : bxh) { snprintf(b, sizeof b, " %d", c); o += b; } }   // v16
                snprintf(b, sizeof b, "\nLAM %lld %lld", r6(y[R_SC[0]]), r6(y[R_SC[1]])); o += b;
                for (int s = 0; s < 2; s++) { snprintf(b, sizeof b, "\nPAY%d", s); o += b; for (int i = 0; i < n; i++) { snprintf(b, sizeof b, " %lld", r6(y[R_INC[s] + i])); o += b; } }
                snprintf(b, sizeof b, "\nMU %lld\nA %lld\nANC %lld", ONESROW ? r6(y[R_ONES]) : 0LL, r6(y[R_AREA]), r6(y[R_CAP])); o += b;
                vector<pair<long long, const vector<int>*>> ch;
                for (size_t t = 0; t < slotKey.size(); t++) { long long v = r6(y[slot[slotKey[t]]]); if (v) ch.push_back({v, &slotKey[t]}); }
                if (ONES2) { vector<pair<int, long long>> o2; for (int k = 0; k < n * n; k++) if (R_O2[k] >= 0) { long long v = r6(y[R_O2[k]]); if (v) o2.push_back({k, v}); }   // v18
                    snprintf(b, sizeof b, "\nONES2 %zu", o2.size()); o += b; for (auto& e : o2) { snprintf(b, sizeof b, "\n%d %d %lld", e.first / n, e.first % n, e.second); o += b; } }
                if (evmin > 0) { snprintf(b, sizeof b, "\nEVENMIN %d %lld %lld", evmin, r6(y[R_EV[0]]), r6(y[R_EV[1]])); o += b; }   // v21
                if (R_H >= 0) { snprintf(b, sizeof b, "\nHROW %lld", r6(y[R_H])); o += b; }   // v22
                { vector<pair<long long, const vector<int>*>> lk; for (size_t t = 0; t < lslotKey.size(); t++) { long long v = r6(y[lslot[lslotKey[t]]]); if (v) lk.push_back({v, &lslotKey[t]}); }   // v21
                  if (mcP >= 0) { snprintf(b, sizeof b, "\nLINK %zu", lk.size()); o += b; for (auto& c : lk) { snprintf(b, sizeof b, "\n%lld", c.first); o += b; for (int x : *c.second) { snprintf(b, sizeof b, " %d", x); o += b; } } } }
                snprintf(b, sizeof b, "\nCHARGES %zu", ch.size()); o += b;
                for (auto& c : ch) { snprintf(b, sizeof b, "\n%lld", c.first); o += b; for (int x : *c.second) { snprintf(b, sizeof b, " %d", x); o += b; } }
                if (!prows.empty() && !BOX) { vector<const PRow*> nz; for (auto& r : prows) if (r6(-y[r.row]) != 0) nz.push_back(&r);   // v11: z = -dual >= 0
                    snprintf(b, sizeof b, "\nPAIRS %zu", nz.size()); o += b;
                    for (auto* r : nz) { snprintf(b, sizeof b, "\n%d %d %d %lld", r->s, r->i, r->j, r6(-y[r->row])); o += b; } }
                if (!prows.empty() && BOX) { vector<const PRow*> nz; for (auto& r : prows) if (r6(-y[r.row]) != 0) nz.push_back(&r);   // v16
                    snprintf(b, sizeof b, "\nPAIRSB %zu", nz.size()); o += b;
                    for (auto* r : nz) { snprintf(b, sizeof b, "\n%d %d %d %d %lld", r->s, r->i, r->j, r->v, r6(-y[r->row])); o += b; } }
                snprintf(b, sizeof b, "\nUPPER %.9f\nEND\n", best_upper); o += b;
                R.cert = o; }
            break; }
        if (!FULLLP && slackSum < 1e-9 && tval >= C.NEED - 1e-9) { R.status = "open"; break; }   // FULLLP: run to the optimum
        if (added == 0) { R.status = slackSum < 1e-9 ? (tval < C.NEED - 1e-6 ? "closed" : "open") : "open?slack"; break; }
        R.status = "limit";
    }
    if (getenv("NODELP_MIP") && R.status.rfind("open", 0) == 0) {   // v17: integrality test on the final columns
        HighsLp lp = h.getLp(); int nc = lp.num_col_; vector<char> isSlack(nc, 0); for (int c : slackCols) if (c < nc) isSlack[c] = 1;
        lp.integrality_.assign(nc, HighsVarType::kContinuous);
        for (int c = 0; c < nc; c++) { if (c == n) continue; if (isSlack[c]) { lp.col_upper_[c] = 0; continue; } lp.integrality_[c] = HighsVarType::kInteger; }
        Highs m; m.setOptionValue("output_flag", false); m.setOptionValue("threads", 1); m.setOptionValue("time_limit", atof(getenv("NODELP_MIP")));
        m.setOptionValue("mip_rel_gap", 0.0); m.passModel(lp); m.run();
        const HighsInfo& inf = m.getInfo();
        if (inf.primal_solution_status == 2) R.mip = -inf.objective_function_value; R.mipbound = -inf.mip_dual_bound; }
    R.cols = ncols; R.tags = slotKey.size(); R.secs = secs(); return R;
}
// ---------------- node generation (engine-like dives)
static int genMode(int argc, char** argv) {
    if (argc < 13) { fprintf(stderr, "usage: nodelp gen RECTS ANCHOR K CAP C2 XMIN ALO AHI DEPTH COUNT SEED\n"); return 1; }
    FILE* f = fopen(argv[2], "rb"); if (!f) return 1; int nr; if (fread(&nr, 4, 1, f) != 1) return 1;
    vector<unsigned> PM(nr), LM(nr); for (int i = 0; i < nr; i++) { unsigned a[2]; if (fread(a, 4, 2, f) != 2) return 1; PM[i] = a[0]; LM[i] = a[1]; } fclose(f);
    int anchor = atoi(argv[3]); Case C; C.K = atoi(argv[4]); C.CAP = atoi(argv[5]); C.C2 = atoi(argv[6]); C.XMIN = atoi(argv[7]); C.ALO = atoi(argv[8]); C.AHI = atoi(argv[9]);
    int depth = atoi(argv[10]), count = atoi(argv[11]); mt19937_64 rng(atoll(argv[12]));
    C.XMAX = C.AHI * C.CAP + (C.K - C.AHI) * C.C2 - NZT; C.BUDGET = C.XMAX - C.XMIN;
    set<pair<int,int>> shapes; bool between = false;
    for (int i = 0; i < nr; i++) { int hh = __builtin_popcount(PM[i]), ww = __builtin_popcount(LM[i]), ar = hh * ww;
        if (ar == C.CAP || (ar <= C.C2 && C.C2 - ar <= C.BUDGET)) shapes.insert({hh, ww}); if (ar > C.C2 && ar < C.CAP) between = true; }
    if (between) fprintf(stderr, "WARNING: a maximal shape has area strictly between c2 and cap\n");
    auto admissible = [&](int i) { int ar = __builtin_popcount(PM[i]) * __builtin_popcount(LM[i]); return ar == C.CAP || (ar <= C.C2 && C.C2 - ar <= C.BUDGET); };
    vector<vector<int>> through(NV[0] * NV[1]);
    for (int i = 0; i < nr; i++) if (admissible(i)) for (int p = 0; p < NV[0]; p++) if (PM[i] >> p & 1) for (int l = 0; l < NV[1]; l++) if (LM[i] >> l & 1) through[p * NV[1] + l].push_back(i);
    printf("CASE %d %d %d %d %d %d %zu", C.K, C.CAP, C.C2, C.XMIN, C.ALO, C.AHI, shapes.size()); for (auto& s : shapes) printf(" %d %d", s.first, s.second); printf("\n");
    int made = 0, tries = 0;
    while (made < count && tries < count * 50) { tries++;
        vector<int> ch = {anchor}; vector<char> cov(NV[0] * NV[1], 0); int deficit = 0, ntop = 0;
        auto place = [&](int i) { int ar = __builtin_popcount(PM[i]) * __builtin_popcount(LM[i]); if (ar == C.CAP) ntop++; else deficit += C.C2 - ar;
            for (int p = 0; p < NV[0]; p++) if (PM[i] >> p & 1) for (int l = 0; l < NV[1]; l++) if (LM[i] >> l & 1) cov[p * NV[1] + l] = 1; };
        place(anchor); bool dead = false;
        for (int d = 0; d < depth && !dead; d++) {
            int bz = -1; size_t bc = SIZE_MAX; vector<int> cand;
            for (int z = 0; z < NV[0] * NV[1]; z++) { if (cov[z] || through[z].empty()) continue;
                vector<int> c; for (int i : through[z]) { int ar = __builtin_popcount(PM[i]) * __builtin_popcount(LM[i]);
                    if (ar == C.CAP ? ntop + 1 <= C.AHI : deficit + C.C2 - ar <= C.BUDGET) c.push_back(i); }
                if (c.size() < bc) { bc = c.size(); bz = z; cand = c; } }
            if (bz < 0 || cand.empty()) { dead = true; break; }
            int pick = cand[rng() % cand.size()]; ch.push_back(pick); place(pick); }
        if (dead) continue;
        printf("NODE %d %zu", made, ch.size()); for (int i : ch) printf(" %u %u", PM[i], LM[i]); printf("\n"); made++; }
    fprintf(stderr, "gen: %d nodes (depth %d after the anchor), %d tries, %zu shapes\n", made, depth, tries, shapes.size());
    return 0;
}
// check mode: each NODE followed by "COVER k pm lm ..." (the full real cover it was cut from). Checks that every point
// and line of the cover has its true profile among the enumerated ones AND allowed by the node rule (the only new
// constraints of the node LP), and that the cover meets the case rows (sum K, area range, a range).
static int checkMode(const char* path) {
    ifstream in(path); string tok; unique_ptr<Case> C; vector<pair<unsigned,unsigned>> fx; string id; long nodes = 0, bad = 0;
    while (in >> tok) {
        if (tok == "BOARD") { int q; in >> q; setBoard(q); continue; }
        if (tok == "CASE") { C = make_unique<Case>(); in >> C->K >> C->CAP >> C->C2 >> C->XMIN >> C->ALO >> C->AHI >> C->NSH;
            C->H.resize(C->NSH); C->W.resize(C->NSH); for (int i = 0; i < C->NSH; i++) in >> C->H[i] >> C->W[i]; C->setup(readCores(), false); }
        else if (tok == "NODE") { int k; in >> id >> k; fx.resize(k); for (auto& r : fx) in >> r.first >> r.second; }
        else if (tok == "COVER") { int k; in >> k; vector<pair<unsigned,unsigned>> cv(k); for (auto& r : cv) in >> r.first >> r.second;
            nodes++; int n = C->NSH; auto shapeOf = [&](pair<unsigned,unsigned> r) { int hh = __builtin_popcount(r.first), ww = __builtin_popcount(r.second);
                for (int i = 0; i < n; i++) if (C->H[i] == hh && C->W[i] == ww) return i; return -1; };
            int area = 0, ntop = 0; bool ok = k == C->K;
            for (auto& r : cv) { int i = shapeOf(r); if (i < 0) { ok = false; continue; } area += C->H[i] * C->W[i]; ntop += C->TOP[i]; }
            ok = ok && area >= NZT + C->XMIN && area <= NZT + C->XMAX && ntop >= C->ALO && ntop <= C->AHI;
            int L = C->K - (int)fx.size();
            for (int s = 0; s < 2; s++) for (int v = 0; v < NV[s]; v++) {
                auto through = [&](pair<unsigned,unsigned> r) { return s == 0 ? (r.first >> v & 1) : (r.second >> v & 1); };
                vector<int> cfg(n, 0), Fv(n, 0); int Fw = 0, Fc = 0; unsigned cov = 0;
                for (auto& r : cv) if (through(r)) cfg[shapeOf(r)]++;
                for (auto& r : fx) if (through(r)) { int i = shapeOf(r); Fv[i]++; Fw += C->width(i, s); Fc++; cov |= s == 0 ? r.second : r.first; }
                int u = ZER[s] - __builtin_popcount(cov); const Prof* hit = nullptr;
                for (auto& p : C->PR[s]) if (p.cfg == cfg) { hit = &p; break; }
                if (!hit) { ok = false; fprintf(stderr, "%s: %s %d true profile not enumerated\n", id.c_str(), s ? "line" : "point", v); continue; }
                if (!allowedRule(*C, *hit, Fv, Fw, Fc, u, L)) { ok = false; fprintf(stderr, "%s: %s %d true profile REJECTED by the node rule\n", id.c_str(), s ? "line" : "point", v); } }
            if (!ok) bad++; }
    }
    fprintf(stderr, "CHECK RESULT: %ld nodes of real covers, %ld with a true profile rejected or outside the case (must be 0)\n", nodes, bad);
    return bad ? 2 : 0;
}
int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    HW = max(2, (int)thread::hardware_concurrency());
    FULLLP = getenv("NODELP_FULL") != nullptr; ONESROW = getenv("NODELP_NOONES") == nullptr; TRACE = getenv("NODELP_TRACE") != nullptr; if (getenv("NODELP_MARGIN")) CLOSEMARGIN = atof(getenv("NODELP_MARGIN")); if (getenv("NODELP_SEED")) SEEDK = atoi(getenv("NODELP_SEED")); if (getenv("NODELP_CAPC")) CAPC = atoi(getenv("NODELP_CAPC"));
    if (argc >= 2 && !strcmp(argv[1], "gen")) return genMode(argc, argv);
    if (argc >= 3 && !strcmp(argv[1], "check")) return checkMode(argv[2]);
    if (argc < 5 || strcmp(argv[1], "solve")) { fprintf(stderr, "usage: nodelp gen ... | nodelp solve NODEFILE CORESFILE OUT.jsonl [maxrounds]\n"); return 1; }
    CORESF = argv[3]; string outp = argv[4], stopf = outp + ".stop"; int maxRounds = argc > 5 ? atoi(argv[5]) : 200;
    ifstream in(argv[2]); string tok; vector<unique_ptr<Case>> cases; struct Job { int c; string id; vector<pair<unsigned,unsigned>> fx, cover; vector<int> xc, bl, bh; int mcP = -1, mcL = -1, evmin = 0; bool h456 = false; }; vector<Job> jobs;   // v20: MCELL; v21: EVENMIN
    while (in >> tok) {
        if (tok == "BOARD") { int q; in >> q; setBoard(q); continue; }
        if (tok == "CASE") { auto C = make_unique<Case>(); in >> C->K >> C->CAP >> C->C2 >> C->XMIN >> C->ALO >> C->AHI >> C->NSH;
            C->H.resize(C->NSH); C->W.resize(C->NSH); for (int i = 0; i < C->NSH; i++) in >> C->H[i] >> C->W[i]; cases.push_back(move(C)); }
        else if (tok == "LIMITS") { in >> cases.back()->LIM[0] >> cases.back()->LIM[1] >> cases.back()->LIM[2]; }
        else if (tok == "MCELL") { in >> jobs.back().mcP >> jobs.back().mcL; }   // v20
        else if (tok == "EVENMIN") { in >> jobs.back().evmin; }   // v21
        else if (tok == "H456") { jobs.back().h456 = true; }   // v22
        else if (tok == "COUNTS") { int k; in >> k; jobs.back().xc.resize(k); for (auto& c : jobs.back().xc) in >> c; }   // v8
        else if (tok == "CRANGE") { int k; in >> k; jobs.back().bl.resize(k); jobs.back().bh.resize(k); for (auto& c : jobs.back().bl) in >> c; for (auto& c : jobs.back().bh) in >> c; }   // v16
        else if (tok == "XMAX") { in >> cases.back()->XMAXO; }   // v5: floor tests (claim only for X <= XMAX)   // TEST ONLY (real-cover soundness)
        else if (tok == "COVER") { int k; in >> k; jobs.back().cover.resize(k); for (auto& r : jobs.back().cover) in >> r.first >> r.second; }
        else if (tok == "NODE") { Job j; j.c = (int)cases.size() - 1; int k; in >> j.id >> k; j.fx.resize(k); for (auto& r : j.fx) in >> r.first >> r.second; jobs.push_back(j); }
    }
    NODEG = getenv("NODELP_NODEG") != nullptr; NOPAIRS = getenv("NODELP_NOPAIRS") != nullptr;   // v11
    ONES2 = getenv("NODELP_NOONES2") == nullptr && ONESROW;   // v18
    auto t0 = chrono::steady_clock::now(); buildBoard(); buildGroup(); fprintf(stderr, "board q=%d: %zu maximal rectangles, group %zu\n", Q, MAXR.size(), GP.size());
    for (auto& C : cases) { C->setup(readCores());
        fprintf(stderr, "  local facts: %zu case rectangles; all shapes saturated points %d lines %d; profiles with <= 2 rectangles realizable %zu / %zu\n", C->NCR, (int)C->SAT[0], (int)C->SAT[1], C->REAL2[0].size(), C->REAL2[1].size());
        fprintf(stderr, "case K %d cap %d c2 %d a %d..%d X %d..%d need %.0f emax %d/%d: profiles %zu / %zu, partitions %zu / %zu\n", C->K, C->CAP, C->C2, C->ALO, C->AHI,
                C->XMIN, C->XMAX, C->NEED, C->EMAX[0], C->EMAX[1], C->PR[0].size(), C->PR[1].size(), C->PARTS[0].size(), C->PARTS[1].size()); }
    fprintf(stderr, "setup %.1fs, %zu nodes\n", chrono::duration<double>(chrono::steady_clock::now() - t0).count(), jobs.size());
    FILE* out = fopen(outp.c_str(), "w"); CERTF = fopen((outp + ".certs").c_str(), "w"); mutex mu; atomic<int> nxt(0), active(0); int nclosed = 0, nopen = 0, nother = 0, nviol = 0;   // v5: OUT.certs
    int th = readCores(); vector<thread> T;
    for (int w = 0; w < th; w++) T.emplace_back([&, w]() {
        for (;;) {
            while (w >= readCores()) { if (FILE* s = fopen(stopf.c_str(), "r")) { fclose(s); return; } this_thread::sleep_for(chrono::seconds(2)); }
            if (FILE* s = fopen(stopf.c_str(), "r")) { fclose(s); return; }
            int j = nxt++; if (j >= (int)jobs.size()) return;
            int left = (int)jobs.size() - j; int inner = max(1, readCores() / max(1, min(left, readCores())));
            active++; NACTIVE++; NodeRes r = solveNode(*cases[jobs[j].c], jobs[j].fx, inner, maxRounds, jobs[j].id, jobs[j].xc, jobs[j].bl, jobs[j].bh, jobs[j].mcP, jobs[j].mcL, jobs[j].evmin, jobs[j].h456); NACTIVE--; active--;
            double tc = jobs[j].cover.empty() ? NAN : coverT(jobs[j].cover);
            bool viol = tc == tc && (r.upper < tc - 1e-6 || (FULLLP && r.status != "limit" && r.value < tc - 1e-6) || r.status == "closed");
            lock_guard<mutex> g(mu);
            if (CERTF && r.status == "closed" && r.cert.empty()) {   // v5: closed by structure (no duals): the checker must find the contradiction itself
                const Case& CC = *cases[jobs[j].c]; string o; char b[256];
                if (Q != 5) o += "BOARD " + to_string(Q) + "\n"; snprintf(b, sizeof b, "NODECERT %s\nCASEC %d %d %d %d %d %d %d\nSHAPES %d", jobs[j].id.c_str(), CC.K, CC.CAP, CC.C2, CC.ALO, CC.AHI, CC.XMIN, CC.XMAX, CC.NSH); o += b;
                for (int i = 0; i < CC.NSH; i++) { snprintf(b, sizeof b, " %d %d", CC.H[i], CC.W[i]); o += b; }
                snprintf(b, sizeof b, "\nFIXED %zu", jobs[j].fx.size()); o += b;
                for (auto& rr : jobs[j].fx) { snprintf(b, sizeof b, " %u %u", rr.first, rr.second); o += b; }
                if (jobs[j].mcP >= 0) { snprintf(b, sizeof b, "\nMCELL %d %d", jobs[j].mcP, jobs[j].mcL); o += b; }   // v20
                if (jobs[j].evmin > 0) { snprintf(b, sizeof b, "\nEVENMIN %d 0 0", jobs[j].evmin); o += b; }   // v21
                if (jobs[j].h456) o += "\nHROW 0";   // v22
                if (!jobs[j].xc.empty()) { snprintf(b, sizeof b, "\nCOUNTS %zu", jobs[j].xc.size()); o += b; for (int c : jobs[j].xc) { snprintf(b, sizeof b, " %d", c); o += b; } }   // v8
                if (!jobs[j].bl.empty()) { snprintf(b, sizeof b, "\nCRANGE %zu", jobs[j].bl.size()); o += b; for (int c : jobs[j].bl) { snprintf(b, sizeof b, " %d", c); o += b; } for (int c : jobs[j].bh) { snprintf(b, sizeof b, " %d", c); o += b; } }   // v16
                o += "\nSTRUCT\nEND\n"; r.cert = o; }
            if (CERTF && !r.cert.empty()) { fputs(r.cert.c_str(), CERTF); fflush(CERTF); }
            fprintf(out, "{\"id\":\"%s\",\"tcover\":%.6f,\"violation\":%d,\"case\":%d,\"fixed\":%zu,\"status\":\"%s\",\"value\":%.6f,\"upper\":%.6f,\"need\":%.0f,\"rounds\":%d,\"classes\":%d,\"cols\":%zu,\"tags\":%zu,\"secs\":%.2f,\"init_cols\":%zu,\"t_allow\":%.2f,\"t_init\":%.2f,\"t_lp\":%.2f,\"t_price\":%.2f,\"t_add\":%.2f,\"mip\":%.6f,\"mipbound\":%.6f}\n",
                    jobs[j].id.c_str(), tc, (int)viol, jobs[j].c, jobs[j].fx.size(), r.status.c_str(), r.value, r.upper, cases[jobs[j].c]->NEED, r.rounds, r.classes, r.cols, r.tags, r.secs,
                    r.nInit, r.tAllow, r.tInit, r.tLP, r.tPrice, r.tAdd, r.mip, r.mipbound); fflush(out);
            if (viol) { nviol++; fprintf(stderr, "VIOLATION %s: tcover %.6f value %.6f upper %.6f status %s\n", jobs[j].id.c_str(), tc, r.value, r.upper, r.status.c_str()); }
            if (r.status == "closed") nclosed++; else if (r.status == "open") nopen++; else nother++;
        } });
    for (auto& t : T) t.join(); fclose(out); if (CERTF) fclose(CERTF);
    fprintf(stderr, "RESULT nodes %zu: closed %d, open %d, other %d, real-cover violations %d (must be 0), %.1fs, %d threads\n", jobs.size(), nclosed, nopen, nother, nviol,
            chrono::duration<double>(chrono::steady_clock::now() - t0).count(), th);
    return 0;
}
