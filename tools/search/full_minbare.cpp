// FULL-BOARD MIN-BARE / EXISTENCE SEARCH (step 4, made 2026-12-10 by make_full_engine.py from cone_minbare2.cpp
// hash 9a6332bbdabfbf54; the cone engine itself is unchanged). Model: state/full_model.bin from full_model.py (every
// zero its own orbit, every maximal rectangle its own piece, W = 10). Bare counts are zeros. The text below is the
// cone engine's description; "orbit" means zero / piece here.
// MIN-BARE cone search, v2 (2026-12-07: run mode shares heavy branches between threads; see "v2 run mode").
// v1 (cone_minbare.cpp): the fewest bare zero orbits any cone set of at most K pieces can leave.
// Same model and same branching as cone_search.cpp (branch on the uncovered zero orbit b with the fewest live
// candidates; candidates grouped by their intersection with R, the smallest member tried; earlier groups banned in
// later siblings), plus ONE more child, last: "b stays bare" (every candidate of b banned, b counted bare).
// Bound: bare + forced + max(0, |R| - best[left]), best = the same knapsack bound on coverage as cone_search.
// A node is cut when its bound >= INC (the incumbent: fewest bare orbits found so far, or the start value).
// Every node is also a solution ("stop here": the orbits chosen so far), so incumbents come early.
// With INC = 1 the tree is exactly the existence tree of cone_search (same node count): that is a check.
// usage: cone_minbare MODEL from K INC [k1,k2,...]     single thread from the root (or from kept orbits); prints min
//        cone_minbare MODEL brute K                    every orbit set of size <= K (small K): the true minimum
//        cone_minbare MODEL est K INC PROBES SEED      Knuth estimate of the tree with INC fixed
//        cone_minbare MODEL run K INC THREADS LOG [STOPFILE] [forcesplit] [cores=FILE]   resumable run, work shared between
//                                                      threads (v2); FILE holds how many of THREADS may work, changeable live
//        cone_minbare MODEL remain K INC LOG          root children a run log has not finished
// Logging: "cutlog[=MAX]" writes cut bounds to LOG.cuts (see CUT-BOUND LOG); run mode writes a provenance line to LOG.prov.
// Cuts (any mode): "lag[=ITERS,MINLEFT]" (overlap-aware bound, idea 36b), "cross" (cross-branch symmetry, needs sym=; from the root only), "fool" and "room" (the room cut, idea 32 in the search), both need zeros=state/cone_zeros.bin.
// Any mode takes sym=PATH (state/cone_gl.bin, from cone.py exportgl): the 120 maps fixing O (GL(2,5) mod the
// scalings) are used to skip children equivalent to an earlier sibling (see the symmetry block below). Without
// sym= the tree is the plain one (INC = 1 node counts equal cone_search).
// Every improvement goes to LOG.nearmiss as {"K","pieces","bare_orbits","bare_zeros","orbits"} (same format as
// cone_search, so cone.py ingest stores them with rects); "pieces" = total orbit size = pieces of the cover.
#include <cstdio>
#include <cstdint>
#include <climits>
#include <ctime>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>
#include <random>
#include <cmath>
#include <set>
#include <deque>
#include <condition_variable>
#include <unordered_set>
#include <unordered_map>
#include <functional>
#include <memory>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
using namespace std;
typedef uint64_t u64;
#ifndef WORDS
#define WORDS 10
#endif
static const int W = WORDS;   // 64-bit words per zero set (10: up to 640 zeros)
struct Bits { u64 w[W]; };
static inline int pc(const Bits& a) { int s = 0; for (int i = 0; i < W; i++) s += __builtin_popcountll(a.w[i]); return s; }
static inline bool any(const Bits& a) { for (int i = 0; i < W; i++) if (a.w[i]) return true; return false; }

int NZ, N;
vector<uint16_t> ZI16; vector<uint8_t> T0; vector<int> AREA;   // v2: 16-bit zero lists, T at the root, piece areas
int FLOOR = 0; atomic<long long> FLOORCUTS(0), FLOORKIDS(0), LEAF1(0);
#ifdef RULESTATS
static atomic<long long> COPYCYC(0), COPYN(0), DROPCYC(0); static atomic<long long> SLACKH[16][100];   // v8: floor slack per node (area units) by left   // v7: state copy + restore per descent, and dropZeros
#endif   // v2: area floor (0 = off)
vector<int> SZ; vector<Bits> MS;
vector<int64_t> ZP; vector<int> ZI;     // orbit -> zero orbits
vector<int64_t> CP; vector<int> CI;     // zero orbit -> orbits
vector<int> BYS[5];
Bits R0;
string STOPP;                           // stop file (run mode): checked inside the search too
static bool stopfile() { if (STOPP.empty()) return false; FILE* f = fopen(STOPP.c_str(), "r"); if (f) { fclose(f); return true; } return false; }

double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
// ---- v9 2026-12-10: CERTIFIED BOUNDS (words bounds=FILE anchor=C; anchor branches only). FILE lists cases closed by
// exact certificates (frame14: lp14mt.py + verify14.py), one per line: "K c a VERIFIED certfile sha16" = no K-cover whose
// largest area is c with exactly a rectangles of area c. In a branch with anchor area c (pieces > c removed), a cover
// holds a = 1 (anchor) + #chosen of area c; a node in cover mode (inc <= 1, no bare zero) is cut when every a it can
// still reach (na .. na + left) is closed. Only certified VERIFIED lines count. The file is re-read every 10 s, so new
// certificates apply to a running search (bounds only remove impossible covers; a withdrawn line is reported loudly,
// since done-logs written while it was active rely on it). A cover found with a closed a is reported as a contradiction.
extern int KC;
static string BOUNDSF; static int ANCHORA = 0; static bool AREAL = false; static atomic<unsigned> BMASK(0); static atomic<long long> BOUNDCUTS(0), BOUNDBAD(0), NEXTB(0);
static unsigned readBounds() {
    FILE* f = fopen(BOUNDSF.c_str(), "r"); if (!f) return 0; unsigned m = 0; char line[1024];
    while (fgets(line, sizeof line, f)) { int k, c, a; char st[64], fn[512], sh[64];
        if (sscanf(line, "%d %d %d %63s %511s %63s", &k, &c, &a, st, fn, sh) == 6 && k == KC + 1 && c == ANCHORA && !strcmp(st, "VERIFIED") && a >= 1 && a <= 30) m |= 1u << a; }
    fclose(f); return m;
}
static void maybeReloadBounds(double tn) {
    if (BOUNDSF.empty()) return; long long ms = (long long)(tn * 1000), nb = NEXTB.load();
    if (ms < nb || !NEXTB.compare_exchange_strong(nb, ms + 10000)) return;
    unsigned m = readBounds(), old = BMASK.exchange(m);
    if (m != old) fprintf(stderr, "bounds reloaded: closed-a mask %x -> %x%s\n", old, m, (old & ~m) ? "  WARNING: a closed case was WITHDRAWN; done-logs written while it was active rely on it" : "");
}
static vector<int> CAPIDX;   // pieces of the anchor area (true area)
static atomic<long long> BOUNDSCAN(0);
static inline bool boundsCut(const vector<int>& chosen, int left, const vector<char>& banned, const vector<uint8_t>& T) {
    // a completion found by the search adds only pieces that are live here (not banned, covering >= 1 zero still bare:
    // children branch on a bare zero, and T only falls). So the final a lies in [na, na + min(left, live area-c pieces)].
    unsigned m = BMASK.load(memory_order_relaxed); if (!m) return false;
    int na = 1; for (int c : chosen) if (AREA[c] == ANCHORA) na++;
    int hi = min(na + left, KC + 1), aopen = -1;
    for (int a = na; a <= hi; a++) if (!(m >> a & 1)) { aopen = a; break; }
    if (aopen < 0) return true;
    int need = aopen - na; if (need == 0) return false;   // an open case is reachable with no more area-c pieces
    BOUNDSCAN++; int live = 0;
    for (int k : CAPIDX) if (!banned[k] && T[k] > 0 && ++live >= need) return false;
    return true;   // fewer live area-c pieces than needed to reach the first open case
}

void load(const char* path) {
    FILE* f = fopen(path, "rb"); if (!f) { fprintf(stderr, "no model\n"); exit(1); }
    int h[3]; fread(h, 4, 3, f); NZ = h[0]; N = h[1]; if (h[2] != W) { fprintf(stderr, "W\n"); exit(1); }
    SZ.resize(N); fread(SZ.data(), 4, N, f);
    MS.resize(N); fread(MS.data(), 8, (size_t)N * W, f);
    ZP.resize(N + 1); fread(ZP.data(), 8, N + 1, f); ZI.resize(ZP[N]); fread(ZI.data(), 4, ZP[N], f);
    CP.resize(NZ + 1); fread(CP.data(), 8, NZ + 1, f); CI.resize(CP[NZ]); fread(CI.data(), 4, CP[NZ], f);
    fclose(f);
    for (int k = 0; k < N; k++) BYS[SZ[k]].push_back(k);
    memset(&R0, 0, sizeof R0); for (int z = 0; z < NZ; z++) R0.w[z / 64] |= 1ULL << (z % 64);
    if (NZ > 65535) { fprintf(stderr, "too many zeros for 16-bit lists\n"); exit(1); }
    ZI16.resize(ZI.size()); for (size_t j = 0; j < ZI.size(); j++) ZI16[j] = (uint16_t)ZI[j];
    T0.resize(N); AREA.resize(N); for (int k = 0; k < N; k++) { T0[k] = (uint8_t)(ZP[k + 1] - ZP[k]); AREA[k] = (int)(ZP[k + 1] - ZP[k]); }
}
vector<uint32_t> RPM, RLM; int ZT[25][32]; bool RECTS = false;   // v5: rectangle masks, zero index of (point, line)
void loadrects(const char* path) {
    FILE* f = fopen(path, "rb"); if (!f) { fprintf(stderr, "no rects file\n"); exit(1); }
    int n; fread(&n, 4, 1, f); if (n != N) { fprintf(stderr, "rects file does not match the model\n"); exit(1); }
    vector<uint32_t> pl(2 * (size_t)n); fread(pl.data(), 4, 2 * (size_t)n, f); int zt[25 * 30]; fread(zt, 4, 750, f); fclose(f);
    RPM.resize(N); RLM.resize(N); for (int k = 0; k < N; k++) { RPM[k] = pl[2 * k]; RLM[k] = pl[2 * k + 1]; }
    for (int p = 0; p < 25; p++) for (int l = 0; l < 32; l++) ZT[p][l] = l < 30 ? zt[p * 30 + l] : -1;
    for (int k = 0; k < N; k++) {   // every cell is a zero of the model, and the cells are exactly the piece's zero list
        vector<int> a; for (int p = 0; p < 25; p++) if (RPM[k] >> p & 1) for (int l = 0; l < 30; l++) if (RLM[k] >> l & 1) {
            if (ZT[p][l] == -1) { fprintf(stderr, "rects: piece %d covers a one\n", k); exit(1); } if (ZT[p][l] >= 0) a.push_back(ZT[p][l]); }   // -2: covered by the anchor
        sort(a.begin(), a.end()); vector<int> b(ZI.begin() + ZP[k], ZI.begin() + ZP[k + 1]); sort(b.begin(), b.end());
        if (a != b) { fprintf(stderr, "rects: piece %d cells differ from the model\n", k); exit(1); } }
    RECTS = true;
}
void loadarea(const char* path) {   // v2: true areas of the pieces (a branch model holds only the zeros still to cover)
    FILE* f = fopen(path, "rb"); if (!f) { fprintf(stderr, "no area file\n"); exit(1); }
    int n; fread(&n, 4, 1, f); if (n != N) { fprintf(stderr, "area file does not match the model\n"); exit(1); }
    fread(AREA.data(), 4, N, f); fclose(f); AREAL = true;
}

struct State { vector<char> banned; vector<int> cnt; vector<uint8_t> T; };   // v2: T[k] = |MS[k] & R| (right for live k)
State fresh() {
    State s; s.banned.assign(N, 0); s.cnt.assign(NZ, 0);
    for (int z = 0; z < NZ; z++) s.cnt[z] = (int)(CP[z + 1] - CP[z]);
    s.T = T0;
    return s;
}
void ban(State& s, const vector<int>& orbs) {
    for (int k : orbs) if (!s.banned[k]) { s.banned[k] = 1; for (int64_t j = ZP[k]; j < ZP[k + 1]; j++) s.cnt[ZI[j]]--; }
}
// v7 fix: undo ban() (the node-entry state of a "rest of this node" task: the siblings tried before were banned)
void unban(State& s, const vector<int>& orbs) {
    for (int k : orbs) if (s.banned[k]) { s.banned[k] = 0; for (int64_t j = ZP[k]; j < ZP[k + 1]; j++) s.cnt[ZI[j]]++; }
}
// v2: R goes from Ro to Rn (Rn inside Ro): every piece through a zero that leaves R loses one. Banned pieces may keep a
// stale T (zeros stripped with cnt 0 lie in banned pieces only); they are not read while banned, and un-banning only
// happens by restoring a saved State, whose T is right again.
static void dropZeros(State& s, const Bits& Ro, const Bits& Rn) {
    for (int w = 0; w < W; w++) for (u64 u = Ro.w[w] & ~Rn.w[w]; u; u &= u - 1) { int z = w * 64 + __builtin_ctzll(u);
        for (int64_t j = CP[z]; j < CP[z + 1]; j++) s.T[CI[j]]--; }
}
static void recomputeT(State& s, const Bits& R) {
    s.T.resize(N); for (int k = 0; k < N; k++) { int t = 0; for (int w = 0; w < W; w++) t += __builtin_popcountll(MS[k].w[w] & R.w[w]); s.T[k] = (uint8_t)t; }
}


// ---- DEBUG / MEASUREMENT BUILDS (2026-12-08, the user's request). None of these is compiled into the production exe.
//  -DMEMCOUNT   : counts live heap bytes (global new/delete); run mode prints MEM lines (base, every 60 s, end).
//  -DVERIFYCUTS : every VEREVERY-th lag / cross-bound cut is re-checked by a sub-search with those two bounds off
//                 (knapsack + cross entry only) at target lb: finding a set below lb = the cut was unsound.
//  -DRULESTATS  : per-rule calls, cuts and CPU cycles, by pieces left, printed at the end (rule hit rates).
#ifdef MEMCOUNT
#include <new>
atomic<long long> MEMLIVE(0), MEMALLOCS(0);
void* operator new(size_t n) { void* p = malloc(n + 16); if (!p) throw bad_alloc(); *(size_t*)p = n; MEMLIVE += (long long)n; MEMALLOCS++; return (char*)p + 16; }
void operator delete(void* p) noexcept { if (!p) return; char* q = (char*)p - 16; MEMLIVE -= (long long)*(size_t*)q; free(q); }
void operator delete(void* p, size_t) noexcept { operator delete(p); }
void* operator new[](size_t n) { return operator new(n); }
void operator delete[](void* p) noexcept { operator delete(p); }
void operator delete[](void* p, size_t) noexcept { operator delete(p); }
#define MEMPRINT(lbl, extra) fprintf(stderr, "MEM %s live_bytes=%lld allocs=%lld %s\n", lbl, MEMLIVE.load(), MEMALLOCS.load(), extra)
#else
#define MEMPRINT(lbl, extra) ((void)0)
#endif
#ifdef VERIFYCUTS
static thread_local bool VERIF = false, NOLAG = false, NOCROSSB = false; static thread_local int VMIN = INT_MAX;
static thread_local long long VCOUNT = 0; long long VEREVERY = 10, VERMAXN = 3000000;
atomic<long long> VER_TRIED(0), VER_OK(0), VER_BIG(0), VER_BAD(0);
#else
static const bool VERIF = false, NOLAG = false, NOCROSSB = false;
#endif
#ifdef RULESTATS
#include <x86intrin.h>
enum { R_CENTRY, R_KNAP, R_FOOL, R_ROOM, R_CROSSB, R_LAG, R_NR };
static const char* RNAME[R_NR] = {"cross_entry", "knapsack", "fool", "room", "cross_bound", "lag"};
struct RStat { long long calls[R_NR][16] = {}, cuts[R_NR][16] = {}, cyc[R_NR] = {}; long long expands[16] = {}, leaves = 0,
    stripped = 0, groups = 0, groupsCut = 0, kidsSkip = 0, bareKidCut = 0, childPrune = 0, expCyc = 0;
    void add(const RStat& o) { for (int r = 0; r < R_NR; r++) { cyc[r] += o.cyc[r]; for (int l = 0; l < 16; l++) { calls[r][l] += o.calls[r][l]; cuts[r][l] += o.cuts[r][l]; } }
        for (int l = 0; l < 16; l++) expands[l] += o.expands[l]; leaves += o.leaves; stripped += o.stripped; groups += o.groups;
        groupsCut += o.groupsCut; kidsSkip += o.kidsSkip; bareKidCut += o.bareKidCut; childPrune += o.childPrune; expCyc += o.expCyc; } };
// one fixed slot per thread (a thread_local object with a destructor misbehaved under MinGW's thread storage)
static RStat RSLOT[64]; static atomic<int> RSN(0); static thread_local int RSI = -1;
static inline RStat& RTS() { if (RSI < 0) RSI = RSN.fetch_add(1) & 63; return RSLOT[RSI]; }
#define RS(stmt) do { stmt; } while (0)
static inline int LB16(int l) { return l < 0 ? 0 : (l > 15 ? 15 : l); }
#else
#define RS(stmt) ((void)0)
#endif

// ---------------------------------------------------------------- min-bare
atomic<int> INC(1 << 30);
int KC = 0;
mutex gmu; FILE* NMF = nullptr; vector<int> gBest(64, 1 << 30);   // fewest bare orbits per piece count (global)
vector<int> bestSet; int bestVal = 1 << 30;

static void report(int pieces, int val, const vector<int>& chosen) {
    // called with a set of `pieces` pieces leaving `val` bare zero orbits
#ifdef VERIFYCUTS
    if (VERIF) { if (val < VMIN) VMIN = val; return; }
#endif
    if (val < INC.load(memory_order_relaxed) || (pieces < 64 && val < gBest[pieces])) {
        lock_guard<mutex> g(gmu);
        if (val < bestVal) { bestVal = val; bestSet = chosen; }
        int cur = INC.load(); while (val < cur && !INC.compare_exchange_weak(cur, val)) {}
        if (pieces < 64 && val < gBest[pieces]) {
            gBest[pieces] = val;
            if (NMF) { fprintf(NMF, "{\"K\":%d,\"pieces\":%d,\"bare_orbits\":%d,\"bare_zeros\":%d,\"orbits\":[", KC, pieces, val, val);
                for (size_t a = 0; a < chosen.size(); a++) fprintf(NMF, a ? ",%d" : "%d", chosen[a]);
                fprintf(NMF, "]}\n"); fflush(NMF); }
        }
    }
}

// knapsack bound: best[l] = most zero orbits of R that live orbits of total size <= l can cover (upper bound)
static thread_local long long TOPA[65];   // v2: sum of the l largest areas of live pieces with T > 0 (only when FLOOR > 0)
static void bestcov(const Bits& R, int left, const State& st, vector<long long>& best) {
    int m[5] = {0, 0, 0, 0, 0}; int top[5][64];
    for (int s : {1, 2, 4}) { m[s] = min(min(left / s, (int)BYS[s].size()), 64); for (int i = 0; i < m[s]; i++) top[s][i] = 0; }
    int AH[256]; bool fl = FLOOR > 0; if (fl) for (int a = 0; a < 256; a++) AH[a] = 0;
    for (int k = 0; k < N; k++) {
        int s = SZ[k]; if (st.banned[k] || s > left || m[s] == 0) continue;
        int v = st.T[k];   // v2 (was a popcount of MS[k] & R)
        if (fl && v > 0) AH[min(AREA[k], 255)]++;
        int* t = top[s]; int mm = m[s];
        if (v <= t[mm - 1]) continue;
        int j = mm - 1; while (j > 0 && t[j - 1] < v) { t[j] = t[j - 1]; j--; } t[j] = v;
    }
    vector<long long> tops[5];
    for (int s : {1, 2, 4}) { tops[s].assign(1, 0); for (int i = 0; i < m[s]; i++) tops[s].push_back(tops[s].back() + top[s][i]); }
    best.assign(left + 1, 0);
    for (int a = 0; a <= left / 4; a++) for (int b = 0; b <= (left - 4 * a) / 2; b++) {
        long long base = tops[4][min(a, (int)tops[4].size() - 1)] + tops[2][min(b, (int)tops[2].size() - 1)];
        for (int c = 0; c <= left - 4 * a - 2 * b; c++) {
            int l = 4 * a + 2 * b + c; long long v = base + tops[1][min(c, (int)tops[1].size() - 1)];
            if (v > best[l]) best[l] = v; } }
    for (int l = 1; l <= left; l++) best[l] = max(best[l], best[l - 1]);
    if (fl) { TOPA[0] = 0; int a = 255, c = 0; for (int l = 1; l <= min(left, 64); l++) {   // v2: TOPA[l] = l largest areas
        while (a > 0 && c >= AH[a]) { a--; c = 0; } if (a > 0) { c++; TOPA[l] = TOPA[l - 1] + a; } else TOPA[l] = TOPA[l - 1]; } }
}


// ---- symmetry: the 120 maps of GL(2,5) mod scalings (they fix O and commute with the scaling), from cone_gl.bin.
// A node carries H = the maps known to fix its whole state (uncovered R, banned orbits, bare count). Root: all 120.
// Skip rule: child j is skipped (and banned for later siblings, as usual) when some h in H maps its rep into an
// earlier sibling group: any set through child j maps under h to a set as good through that earlier group, which
// the earlier branches already cover. Child j's own H: the h in H that fix b, fix group j, and map the earlier
// groups onto themselves (h then fixes the child's R and banned set). Bare child: the h in H that fix b.
int NG = 1; vector<vector<int>> GO, GZ;     // GO[h][orbit], GZ[h][zero orbit]; h = 0 is the identity
vector<int> HALL{0};
void loadgl(const char* path) {
    FILE* f = fopen(path, "rb"); if (!f) { fprintf(stderr, "no gl file\n"); exit(1); }
    fread(&NG, 4, 1, f); GO.assign(NG, vector<int>(N)); GZ.assign(NG, vector<int>(NZ));
    for (int h = 0; h < NG; h++) fread(GO[h].data(), 4, N, f);
    for (int h = 0; h < NG; h++) fread(GZ[h].data(), 4, NZ, f);
    fclose(f); HALL.resize(NG); iota(HALL.begin(), HALL.end(), 0);
    for (int k = 0; k < N; k++) if (GO[0][k] != k) { fprintf(stderr, "map 0 not identity\n"); exit(1); }
    // v7 (2026-12-10): every map is a bijection on pieces and zeros and carries each piece's zero set onto its image's
    for (int h = 0; h < NG; h++) {
        vector<char> seen(N, 0), seenz(NZ, 0);
        for (int k = 0; k < N; k++) { int g = GO[h][k]; if (g < 0 || g >= N || seen[g]) { fprintf(stderr, "sym map %d: not a piece bijection\n", h); exit(1); } seen[g] = 1; }
        for (int z = 0; z < NZ; z++) { int g = GZ[h][z]; if (g < 0 || g >= NZ || seenz[g]) { fprintf(stderr, "sym map %d: not a zero bijection\n", h); exit(1); } seenz[g] = 1; }
        for (int k = 0; k < N; k++) { int g = GO[h][k]; Bits img; memset(&img, 0, sizeof img);
            for (int64_t j = ZP[k]; j < ZP[k + 1]; j++) { int z2 = GZ[h][ZI[j]]; img.w[z2 / 64] |= 1ULL << (z2 % 64); }
            if (memcmp(&img, &MS[g], sizeof(Bits)) != 0) { fprintf(stderr, "sym map %d: piece %d's zeros do not map onto piece %d's\n", h, k, g); exit(1); } }
        if (!AREA.empty()) for (int k = 0; k < N; k++) if (AREA[GO[h][k]] != AREA[k]) { fprintf(stderr, "sym map %d changes an area\n", h); exit(1); }
    }
    fprintf(stderr, "sym: %d maps checked (bijections, zero sets, areas)\n", NG);
}
atomic<long long> SKIPPED(0);

// ---- fooling-set cut (idea 30, 2026-12-07; on with the word "fool" and zeros=state/cone_zeros.bin from cone.py
// exportzeros). A fooling set = zeros no two of which fit in one piece (zeros (p, L), (p', L') fit together iff p is not
// on L' and p' is not on L). Every piece holds at most one of them, overlap or not. Take F inside the uncovered zero
// orbits R, one zero per orbit: the `left` pieces still to place cover at most `left` zeros of F, so at least
// |F| - left orbits of R stay bare. Node bound: bare + max(knapsack part, |F| - left). Greedy F (a lower bound on the best F).
bool FOOL = false; int ZPT[150][4], ZLN[150][4]; uint32_t ROWS[25]; atomic<long long> FOOLCUTS(0);
void loadzeros(const char* path) {
    FILE* f = fopen(path, "rb"); if (!f) { fprintf(stderr, "no zeros file\n"); exit(1); }
    int nz; fread(&nz, 4, 1, f); if (nz != NZ || nz != 150) { fprintf(stderr, "zeros file does not match the model\n"); exit(1); }
    int buf[150 * 8]; fread(buf, 4, 150 * 8, f);
    for (int z = 0; z < 150; z++) for (int k = 0; k < 4; k++) { ZPT[z][k] = buf[z * 8 + 2 * k]; ZLN[z][k] = buf[z * 8 + 2 * k + 1]; }
    int rows[25]; fread(rows, 4, 25, f); for (int i = 0; i < 25; i++) ROWS[i] = (uint32_t)rows[i];
    fclose(f);
    for (int z = 0; z < 150; z++) for (int k = 0; k < 4; k++) if (ROWS[ZPT[z][k]] >> ZLN[z][k] & 1) { fprintf(stderr, "zeros file: not a zero\n"); exit(1); }
}
static inline bool clash(int p, int L, int p2, int L2) { return (ROWS[p] >> L2 & 1) || (ROWS[p2] >> L & 1); }
static int foolgreedy(const Bits& R) {
    int fp[32], fl[32], n = 0;
    for (int z = 0; z < NZ && n < 32; z++) if (R.w[z / 64] >> (z % 64) & 1)
        for (int k = 0; k < 4; k++) {
            int p = ZPT[z][k], L = ZLN[z][k]; bool ok = true;
            for (int a = 0; a < n && ok; a++) if (!clash(p, L, fp[a], fl[a])) ok = false;
            if (ok) { fp[n] = p; fl[n] = L; n++; break; }
        }
    return n;
}


// ---- ROOM CUT (idea 32 inside the search, 2026-12-08; on with the word "room" + zeros=state/cone_zeros.bin).
// Zero (p, L) belongs to point p and to line L. At a node, U_p = the uncovered zeros of R at point p (a set of lines).
// Each live orbit k brings at p its restricted trace t = {L : (p, L) in R, covered by k}. The future orbits cover at
// most sum of |MS[k] & R| zero orbits (that sum <= best[left], the knapsack bound) = 4x that many zeros, minus the
// zeros they cover twice. If no set of live traces PARTITIONS U_p (pairwise disjoint, union U_p, total orbit size <= left),
// p is "hard": either a zero at p stays bare, or two future orbits meet at p (>= 1 zero counted twice). With
// D = 4|R| - 4 best[left] and H hard points, s of them fully covered: bare zeros >= max(D + s, H - s) >= max(D, ceil((D+H)/2)).
// Same over the 30 lines (U_L = uncovered points on L). Bare zeros of R come in whole orbits of 4. Valid for every
// completion of the node, so it is a plain cut (it never changes a sibling list: logged (i, j) numbering stays valid).
// A partition search over its step limit counts as "possible" (safe).
bool ROOM = false; atomic<long long> ROOMCUTS(0), ROOMCALLS(0), ROOMOVER(0);
static const long long ROOMSTEPS = 20000;      // traces looked at per element; over = treat as possible
vector<int> ZAT[2][30];                 // ZAT[0][p] = zero orbits with a member at point p; [1][L] with a member on line L
void roominit() {
    for (int z = 0; z < 150; z++) for (int k = 0; k < 4; k++) {
        int p = ZPT[z][k], L = ZLN[z][k];
        if (find(ZAT[0][p].begin(), ZAT[0][p].end(), z) == ZAT[0][p].end()) ZAT[0][p].push_back(z);
        if (find(ZAT[1][L].begin(), ZAT[1][L].end(), z) == ZAT[1][L].end()) ZAT[1][L].push_back(z); }
}
struct RoomTL { vector<int> stamp, idx; int cur = 0; vector<pair<uint32_t,int>> ms; vector<int> byBit[30]; unordered_set<uint64_t> fail; long long steps = 0; };
static bool partRec(uint32_t U, int budget, RoomTL& T) {
    if (!U) return true; if (budget <= 0) return false;
    if (T.steps > ROOMSTEPS) return true;                   // give up = treat as possible
    uint64_t key = ((uint64_t)U << 6) | (uint64_t)budget; if (T.fail.count(key)) return false;
    int bb = -1; size_t bc = SIZE_MAX;                       // branch on the element with the fewest traces
    for (uint32_t u = U; u; u &= u - 1) { int b = __builtin_ctz(u); if (T.byBit[b].size() < bc) { bc = T.byBit[b].size(); bb = b; } }
    for (int i : T.byBit[bb]) { T.steps++; const auto& e = T.ms[i];
        if (!(e.first & ~U) && e.second <= budget && partRec(U ^ e.first, budget - e.second, T)) return true;
        if (T.steps > ROOMSTEPS) return true; }
    T.fail.insert(key); return false;
}
// hard elements on one side (0 = points, 1 = lines); stops early once `want` hard ones are found
static int roomHard(int side, const uint32_t* U, int nel, const Bits& R, const State& st, int left, int want, RoomTL& T) {
    int H = 0;
    if ((int)T.stamp.size() != N) { T.stamp.assign(N, 0); T.idx.assign(N, 0); }
    for (int e = 0; e < nel && H < want; e++) {
        if (!U[e]) continue;
        T.cur++; T.ms.clear();
        for (int z : ZAT[side][e]) {
            if (!(R.w[z / 64] >> (z % 64) & 1)) continue;
            uint32_t bit = 0; for (int k = 0; k < 4; k++) if ((side ? ZLN[z][k] : ZPT[z][k]) == e) bit |= 1u << (side ? ZPT[z][k] : ZLN[z][k]);
            for (int64_t j = CP[z]; j < CP[z + 1]; j++) { int k = CI[j]; if (st.banned[k] || SZ[k] > left) continue;
                if (T.stamp[k] != T.cur) { T.stamp[k] = T.cur; T.idx[k] = T.ms.size(); T.ms.push_back({0u, SZ[k]}); }
                T.ms[T.idx[k]].first |= bit; }
        }
        // distinct traces, smallest orbit size each
        sort(T.ms.begin(), T.ms.end()); size_t w = 0;
        for (size_t a = 0; a < T.ms.size(); a++) if (w == 0 || T.ms[a].first != T.ms[w - 1].first) T.ms[w++] = T.ms[a];
        T.ms.resize(w);
        uint32_t uni = 0; for (auto& m : T.ms) uni |= m.first;
        if (uni != U[e]) { H++; continue; }                  // some zero at e has no live orbit at all
        for (int b = 0; b < 30; b++) T.byBit[b].clear();
        for (size_t a = 0; a < T.ms.size(); a++) for (uint32_t u = T.ms[a].first; u; u &= u - 1) T.byBit[__builtin_ctz(u)].push_back(a);
        T.fail.clear(); T.steps = 0;
        if (!partRec(U[e], left, T)) H++;
        if (T.steps > ROOMSTEPS) ROOMOVER++;
    }
    return H;
}
static inline long long ceil2(long long x) { return x >= 0 ? (x + 1) / 2 : -((-x) / 2); }
static inline long long orbOf(long long z) { return z > 0 ? (z + 3) / 4 : 0; }
// true = cut. r = |R| in zero orbits, cap = best[left]
static bool roomCut(const Bits& R, int r, long long cap, int left, int bn, const State& st, int inc) {
    long long D = 4LL * r - 4LL * cap;
    uint32_t U[2][30]; memset(U, 0, sizeof U); int ne[2] = {0, 0};
    for (int z = 0; z < 150; z++) if (R.w[z / 64] >> (z % 64) & 1) for (int k = 0; k < 4; k++) { U[0][ZPT[z][k]] |= 1u << ZLN[z][k]; U[1][ZLN[z][k]] |= 1u << ZPT[z][k]; }
    for (int sd = 0; sd < 2; sd++) for (int e = 0; e < (sd ? 30 : 25); e++) if (U[sd][e]) ne[sd]++;
    // least H that cuts on each side; skip a side that cannot cut even with every element hard
    static thread_local RoomTL T;
    for (int sd = 0; sd < 2; sd++) {
        if (bn + orbOf(max(D, ceil2(D + ne[sd]))) < inc) continue;
        int need = -1; for (int h = 0; h <= ne[sd]; h++) if (bn + orbOf(max(D, ceil2(D + h))) >= inc) { need = h; break; }
        if (need <= 0) return true;                          // (cannot happen: the knapsack bound passed)
        ROOMCALLS++;
        if (roomHard(sd, U[sd], sd ? 30 : 25, R, st, left, need, T) >= need) { ROOMCUTS++; return true; }
    }
    return false;
}


// ---- CROSS-BRANCH SYMMETRY CUT (2026-12-08, the user's yes; word "cross", needs sym=). The root branches on zero
// orbit b0 (at O). Root group ranks: RANK[c] = place of c's group in the root's sorted list (before the bound filter);
// a set S lies in the branch of the smallest-rank piece of S covering b0 (earlier groups are banned in later branches).
// MINRANK[c] = least RANK of g(c) over the 120 maps g (g(c) covering b0). In branch with rank rr, a set S holding a piece
// c with MINRANK[c] < rr is redundant: g(S) is as good (same pieces, same bare count) and holds g(c), a cover of b0 of
// rank < rr, so g(S) lies in an earlier branch (searched), or contains a piece of a root group cut by the bound (then
// every set with it has bare >= the start value, so S cannot improve either). The lexicographically least image of any
// set is never cut by this or by the existing skips (each rule sends a set to a strictly earlier place), so no value is
// lost. Used two ways, both leaving every children list unchanged (logged paths stay valid):
//  - entry: a node whose newest piece c has MINRANK[c] < rr is dropped;
//  - bound: orbits with MINRANK < rr are left out of the knapsack, and zero orbits that only they can reach count as bare.
bool CROSS = false; vector<int> MINRANK; atomic<long long> CROSSENTRY(0), CROSSBOUND(0);
static thread_local int CUR_RR = INT_MAX; static bool CROSSB = true;   // v9: word nocrossb keeps the cross entry cut, drops the cross bound
static void bestcovX(const Bits& R, int left, const State& st, int rr, vector<long long>& best, Bits& cov) {
    memset(&cov, 0, sizeof cov);
    int m[5] = {0, 0, 0, 0, 0}; int top[5][64];
    for (int s : {1, 2, 4}) { m[s] = min(min(left / s, (int)BYS[s].size()), 64); for (int i = 0; i < m[s]; i++) top[s][i] = 0; }
    for (int k = 0; k < N; k++) {
        int s = SZ[k]; if (st.banned[k] || s > left || m[s] == 0 || MINRANK[k] < rr) continue;
        for (int i = 0; i < W; i++) cov.w[i] |= MS[k].w[i];
        int v = 0; for (int i = 0; i < W; i++) v += __builtin_popcountll(MS[k].w[i] & R.w[i]);
        int* t = top[s]; int mm = m[s];
        if (v <= t[mm - 1]) continue;
        int j = mm - 1; while (j > 0 && t[j - 1] < v) { t[j] = t[j - 1]; j--; } t[j] = v;
    }
    vector<long long> tops[5];
    for (int s : {1, 2, 4}) { tops[s].assign(1, 0); for (int i = 0; i < m[s]; i++) tops[s].push_back(tops[s].back() + top[s][i]); }
    best.assign(left + 1, 0);
    for (int a = 0; a <= left / 4; a++) for (int b = 0; b <= (left - 4 * a) / 2; b++) {
        long long base = tops[4][min(a, (int)tops[4].size() - 1)] + tops[2][min(b, (int)tops[2].size() - 1)];
        for (int c = 0; c <= left - 4 * a - 2 * b; c++) {
            int l = 4 * a + 2 * b + c; long long v = base + tops[1][min(c, (int)tops[1].size() - 1)];
            if (v > best[l]) best[l] = v; } }
    for (int l = 1; l <= left; l++) best[l] = max(best[l], best[l - 1]);
}

#ifndef CODEHASH
#define CODEHASH "unknown"
#endif
// ---- CUT-BOUND LOG (2026-12-08, the user's request; word "cutlog" or "cutlog=MAX", run and from modes).
// Every cut that skips a part with a bound records how close that part could get: lb = a proven lower bound on the
// bare orbits of every set inside the skipped part (lb >= the incumbent used, or it would not be cut). A histogram per
// cut type by gap = lb - inc (0..4, 5 = 5 or more) is printed at the end and written every 10 minutes to LOG.cuts;
// each gap-0 cut (the part could at best TIE the incumbent, e.g. another 56-zero set) is written to LOG.cuts with the
// pieces chosen so far, up to MAX lines (default 1,000,000). Gap-0 parts are where the ties live, so they are the
// data the near-miss log no longer sees when a stronger bound skips them. Records only: no change to the search.
bool CUTLOG = false; long long CUTMAX = 1000000; FILE* CUTF = nullptr; mutex cutmu;
atomic<long long> CUTH[3][6]; atomic<long long> CUTLINES(0), CUTNEG(0);   // CUTNEG: lb < inc, must stay 0
static const char* CUTN[3] = {"knap", "cross", "lag"};
extern int KC;
static void cutRec(int type, int lb, int inc, int left, const vector<int>& chosen) {
    if (!CUTLOG || VERIF) return;
    int g = lb - inc; if (g < 0) { CUTNEG++; g = 0; } if (g > 5) g = 5; CUTH[type][g]++;
    if (g != 0 || !CUTF || CUTLINES.load(memory_order_relaxed) >= CUTMAX) return;
    lock_guard<mutex> lk(cutmu); if (CUTLINES.load() >= CUTMAX) return; CUTLINES++;
    fprintf(CUTF, "{\"cut\":\"%s\",\"lb\":%d,\"inc\":%d,\"pieces\":%d,\"left\":%d,\"chosen\":[", CUTN[type], lb, inc, KC - left, left);
    for (size_t a = 0; a < chosen.size(); a++) fprintf(CUTF, a ? ",%d" : "%d", chosen[a]);
    fprintf(CUTF, "]}\n");
}
static string cutHist() {
    string o = "{"; char b[64];
    for (int t = 0; t < 3; t++) { o += string(t ? "," : "") + "\"" + CUTN[t] + "\":[";
        for (int g = 0; g < 6; g++) { snprintf(b, sizeof b, g ? ",%lld" : "%lld", CUTH[t][g].load()); o += b; } o += "]"; }
    snprintf(b, sizeof b, ",\"gap0_lines\":%lld,\"below_inc\":%lld}", CUTLINES.load(), CUTNEG.load()); return o + b;
}
static void cutFlush(const char* why) { if (!CUTF) return; lock_guard<mutex> lk(cutmu);
    fprintf(CUTF, "{\"hist\":%s,\"when\":\"%s\"}\n", cutHist().c_str(), why); fflush(CUTF); }

// ---- OVERLAP-AWARE BOUND (idea 36b, built 2026-12-08 on the user's yes; word "lag" or "lag=ITERS,MINLEFT").
// The knapsack bound assumes the future pieces never overlap each other. Price each uncovered zero orbit z with
// lam_z in [0,1] (kept as m_z / 64, integers, so the test is exact): for any future set F,
//   covered(F) = sum_z min(1, X_z) <= sum_z lam_z + sum_{k in F} v_k,   v_k = sum_{z in k, z uncovered} (1 - lam_z),
// (X_z = pieces of F on z; true for X_z = 0 and X_z >= 1), so covered <= sum lam + knapsack(v). Any prices give a valid
// bound; a few subgradient rounds raise the price of zeros the best pieces would cover twice or more (the big rings
// crowd the same zeros) and lower unused ones. Cut when that bound cannot reach the coverage needed to beat the
// incumbent. With the cross cut on, only non-redundant orbits count and zeros only they could reach are bare (as in the
// cross bound). A node-level cut only: children lists and logged paths do not change.
bool LAG = false; int LAGIT = 10, LAGMINLEFT = 5; atomic<long long> LAGCALLS(0), LAGCUTS(0);
// LAGFAST (v9 2026-12-09, word "lagfast"): same bound, faster rounds. Once per call the live pieces touching R are listed
// per size, sorted by t_k = |MS[k] & R| (uncovered zero orbits touched), largest first. A piece's round value is
// v_k = sum over its zeros of (64 - lam_z) <= 64 t_k, so a round stops scanning a size list as soon as 64 t_k cannot
// beat that size's current m-th best. Same top values each round; only which piece is kept among EQUAL values can
// differ (any prices give a valid bound, so the cut stays sound).
// v10 (2026-12-10): DEFAULT ON. Second pass: counting sort instead of std::sort, zero lists built only for pieces a round
// reaches, offsets kept in the list entry. Same order and same picks as the prototype (node-for-node equal K=1..9 and
// the K=14 fixed tree); lag 62.6M -> 14.8M cycles per call on 18721 (4.2x), ~2.9x nodes per second there.
// Word "lagslow" = the old full scan (for comparison); word "lagfast" still accepted.
bool LAGFAST = true;
// v3 warm start: CURD = depth of the node being expanded (set by the callers); LAMS[d] = final prices of the node at
// depth d on this thread's current path, LOK[d] = they are valid (that node ran lag and was not cut).
bool LAGWARM = false; int WARMSTEP = 8; static thread_local int CURD = -1;
static thread_local vector<vector<int>> LAMS; static thread_local vector<char> LOK;
static inline void warmReset() { if (LOK.size() != 128) { LOK.assign(128, 0); LAMS.assign(128, vector<int>(64 * W, 0)); } else fill(LOK.begin(), LOK.end(), 0); }
static const int LAGLIM = 1 << 17;   // v3 short list: at least this many entries before falling back to the full list
atomic<long long> LAGREBUILD(0), LAGCHK(0);
#ifdef RULESTATS
static atomic<long long> LGS_SET(0), LGS_RND(0), LGS_NR(0), LGS_LIST(0), LGS_VIS(0), LGS_CALL(0);
#endif
static bool lagCut(const Bits& R, int left, const State& st, int rr, int baseBare, int inc, int* lbOut = nullptr, bool tOK = false) {
    int r = pc(R);
    long long need = (long long)r - (inc - 1 - baseBare);          // coverage needed to leave < inc bare
    if (need <= 0) return false;
    static thread_local int lam_tl[64 * W], X_tl[64 * W]; int* lam = lam_tl; int* X = X_tl;   // v4: one TLS lookup per call
    for (int z = 0; z < NZ; z++) lam[z] = 0;
    bool warm = LAGWARM && CURD >= 1 && CURD < 128 && (int)LOK.size() == 128 && LOK[CURD - 1];
    if (warm) { const vector<int>& L = LAMS[CURD - 1]; for (int z = 0; z < NZ; z++) if (R.w[z / 64] >> (z % 64) & 1) lam[z] = L[z]; }
    int m[5] = {0, 0, 0, 0, 0};
    for (int s : {1, 2, 4}) m[s] = min(min(left / s, (int)BYS[s].size()), 64);
    int step = warm ? WARMSTEP : 32;
    struct FE { int t, k; uint32_t pm, lm; };   // t_k, piece, v5: its point and line masks
    function<int(bool)> buildFL; int FLlo = 1;   // v3: FLlo = smallest t in the list (1 = full list)
    static thread_local vector<FE> FL_tl[5]; vector<FE>* FL = FL_tl;
    static thread_local int CNTB_tl[5][64 * W + 1]; int (*CNTB)[64 * W + 1] = CNTB_tl;
#ifdef RULESTATS
    unsigned long long lgs0 = __rdtsc(); long long lgsVis = 0, lgsNr = 0; LGS_CALL++;
#endif
    if (LAGFAST) {
        // counting sort by t_k descending, piece index ascending within equal t_k (the prototype's order)
        // v3: the T source is st.T, or a popcount copy when the caller has none
        const uint8_t* TS = tOK ? st.T.data() : nullptr; static thread_local vector<uint8_t> TCOPY;
        if (!tOK) { TCOPY.resize(N); for (int k = 0; k < N; k++) { int t = 0; for (int w = 0; w < W; w++) t += __builtin_popcountll(MS[k].w[w] & R.w[w]); TCOPY[k] = (uint8_t)t; } TS = TCOPY.data(); }
        int tmax = 0;
        for (int s : {1, 2, 4}) for (int t = 0; t <= NZ; t++) CNTB[s][t] = 0;
        auto live = [&](int k) { int s = SZ[k]; return !(st.banned[k] || s > left || m[s] == 0 || (rr != INT_MAX && MINRANK[k] < rr)); };
        for (int k = 0; k < N; k++) { int t = TS[k]; if (t > 0 && live(k)) { CNTB[SZ[k]][t]++; if (t > tmax) tmax = t; } }
        buildFL = [&, TS, tmax](bool full) {
            int tlo = 1;
            if (!full) { int tot = 0; tlo = tmax; while (tlo > 1) { for (int s : {1, 2, 4}) tot += CNTB[s][tlo]; if (tot >= LAGLIM) break; tlo--; } }
            int start[5][256]; for (int s : {1, 2, 4}) { int pos = 0; for (int t = tmax; t >= 1; t--) { start[s][min(t, 255)] = pos; if (t >= tlo) pos += CNTB[s][t]; } FL[s].resize(pos); }
            for (int k = 0; k < N; k++) { int t = TS[k]; if (t >= tlo && live(k)) { int s = SZ[k]; FL[s][start[s][t]++] = FE{t, k, RECTS ? RPM[k] : 0u, RECTS ? RLM[k] : 0u}; } }
            return tlo; };
        FLlo = buildFL(false);
    }
#ifdef RULESTATS
    unsigned long long lgs1 = __rdtsc(); LGS_SET += (long long)(lgs1 - lgs0); if (LAGFAST) LGS_LIST += (long long)(FL[1].size() + FL[2].size() + FL[4].size());
    struct LgsEnd { unsigned long long b; long long* v; long long* n; ~LgsEnd() { LGS_RND += (long long)(__rdtsc() - b); LGS_VIS += *v; LGS_NR += *n; } } lgsEnd{lgs1, &lgsVis, &lgsNr};
#endif
    for (int it = 0; it < LAGIT; it++) {
#ifdef RULESTATS
        lgsNr++;
#endif
        long long tv[5][64]; int ti[5][64];
        for (int s : {1, 2, 4}) for (int i = 0; i < m[s]; i++) { tv[s][i] = -1; ti[s][i] = -1; }
        long long sumlam = 0;
        for (int w = 0; w < W; w++) for (u64 u = R.w[w]; u; u &= u - 1) sumlam += lam[w * 64 + __builtin_ctzll(u)];
        static thread_local int wt_tl[64 * W]; int* wt = wt_tl;   // v2: weight 64 - lam on uncovered zeros, 0 on covered ones
        if (LAGFAST) { for (int z = 0; z < NZ; z++) wt[z] = (R.w[z / 64] >> (z % 64) & 1) ? 64 - lam[z] : 0; }
        static thread_local int W2_tl[25 * 32]; int* W2 = W2_tl;   // v5: weights by (point, line)
        if (LAGFAST && RECTS) for (int p = 0; p < 25; p++) for (int l = 0; l < 32; l++) { int z = ZT[p][l]; W2[p * 32 + l] = z >= 0 ? wt[z] : 0; }
        static thread_local int S3_tl[25 * 3 * 1024]; int* S3 = S3_tl;   // v6: block sums per point
        if (LAGFAST && RECTS) for (int p = 0; p < 25; p++) for (int c = 0; c < 3; c++) { int* S = S3 + (p * 3 + c) * 1024; const int* w = W2 + p * 32 + 10 * c;
            S[0] = 0; for (int m = 1; m < 1024; m++) S[m] = S[m & (m - 1)] + w[__builtin_ctz(m)]; }
        bool offEnd = false;
        if (LAGFAST) for (int s : {1, 2, 4}) { if (m[s] == 0) continue; long long* t = tv[s]; int* id = ti[s]; int mm = m[s];
            bool stopped = false;
            for (auto& pr : FL[s]) { if (64LL * pr.t <= t[mm - 1]) { stopped = true; break; }
                int k = pr.k; long long v = 0;
#ifdef RULESTATS
                lgsVis++;
#endif
                if (RECTS) { uint32_t l0 = pr.lm & 1023, l1 = (pr.lm >> 10) & 1023, l2 = pr.lm >> 20;
                    for (uint32_t pu = pr.pm; pu; pu &= pu - 1) { const int* S = S3 + 3072 * __builtin_ctz(pu); v += S[l0] + S[1024 + l1] + S[2048 + l2]; } }
                else for (int64_t j = ZP[k], je = ZP[k + 1]; j < je; j++) v += wt[ZI16[j]];   // v2: the piece's own zero list
#ifdef LAGCHECK
                { long long v0 = 0; int t0 = 0;   // v7 check build: the old way (mask of R, prices by zero) must agree
                  for (int w = 0; w < W; w++) for (u64 u = MS[k].w[w] & R.w[w]; u; u &= u - 1) { v0 += 64 - lam[w * 64 + __builtin_ctzll(u)]; t0++; }
                  if (v0 != v || t0 != pr.t) { fprintf(stderr, "LAGCHECK FAIL piece %d v %lld old %lld t %d old %d\n", k, v, v0, pr.t, t0); exit(9); }
                  LAGCHK++; }
#endif
                if (v <= t[mm - 1]) continue;
                int j = mm - 1; while (j > 0 && t[j - 1] < v) { t[j] = t[j - 1]; id[j] = id[j - 1]; j--; } t[j] = v; id[j] = k; }
            if (!stopped && FLlo > 1 && 64LL * (FLlo - 1) > t[mm - 1]) offEnd = true; }
        if (offEnd) { LAGREBUILD++; FLlo = buildFL(true); it--; continue; }   // v3: short list too short: full list, same round again
        if (!LAGFAST) for (int k = 0; k < N; k++) {
            int s = SZ[k]; if (st.banned[k] || s > left || m[s] == 0 || (rr != INT_MAX && MINRANK[k] < rr)) continue;
            long long v = 0;
            for (int w = 0; w < W; w++) for (u64 u = MS[k].w[w] & R.w[w]; u; u &= u - 1) v += 64 - lam[w * 64 + __builtin_ctzll(u)];
            long long* t = tv[s]; int* id = ti[s]; int mm = m[s];
            if (v <= t[mm - 1]) continue;
            int j = mm - 1; while (j > 0 && t[j - 1] < v) { t[j] = t[j - 1]; id[j] = id[j - 1]; j--; } t[j] = v; id[j] = k;
        }
        long long P[5][65];
        for (int s : {1, 2, 4}) { P[s][0] = 0; for (int i = 0; i < m[s]; i++) P[s][i + 1] = P[s][i] + max(0LL, tv[s][i]); }
        long long best = -1; int ba = 0, bb = 0, bc = 0;
        for (int a = 0; a <= min(m[4], left / 4); a++) for (int b = 0; b <= min(m[2], (left - 4 * a) / 2); b++) {
            int c = min(m[1], left - 4 * a - 2 * b); long long v = P[4][a] + P[2][b] + P[1][c];
            if (v > best) { best = v; ba = a; bb = b; bc = c; } }
        if (sumlam + best < 64 * need) { if (lbOut) *lbOut = baseBare + r - (int)((sumlam + best) / 64); return true; }   // exact (units of 1/64)
        if (it + 1 == LAGIT) break;
        for (int z = 0; z < NZ; z++) X[z] = 0;
        auto add = [&](int s, int cnt) { for (int i = 0; i < cnt; i++) { int k = ti[s][i]; if (k < 0) continue;
            for (int w = 0; w < W; w++) for (u64 u = MS[k].w[w] & R.w[w]; u; u &= u - 1) X[w * 64 + __builtin_ctzll(u)]++; } };
        add(4, ba); add(2, bb); add(1, bc);
        bool moved = false;
        for (int w = 0; w < W; w++) for (u64 u = R.w[w]; u; u &= u - 1) { int z = w * 64 + __builtin_ctzll(u);
            int nl = lam[z];
            if (X[z] >= 2) nl = min(64, lam[z] + step * (X[z] - 1)); else if (X[z] == 0) nl = max(0, lam[z] - step);
            if (nl != lam[z]) { lam[z] = nl; moved = true; } }
        if (!moved) break;
        step = max(1, (step * 2) / 3);
    }
    if (LAGWARM && CURD >= 0 && CURD < 128) { if ((int)LOK.size() != 128) warmReset(); vector<int>& L = LAMS[CURD]; for (int z = 0; z < NZ; z++) L[z] = lam[z]; LOK[CURD] = 1; }
    return false;
}

#ifdef VERIFYCUTS
static void verifyCut(int type, int lb, const Bits& Rn, int left, int bn, const State& st, const vector<int>& chosen, const vector<int>& H);
#endif
struct Kid { int rep; vector<int> mem; Bits cR; int sz; int b; bool skip; vector<int> H; int key = -1; };   // b >= 0: "b stays bare"
struct NodeOut { Bits Rn; int bn; vector<Kid> kids; shared_ptr<vector<pair<int,int>>> keyOf; shared_ptr<vector<pair<Bits,int>>> swapT; };

// ---- SWAP CUT (idea 40, v9 2026-12-09, word "swap"). In the stays-bare child of a node nu (zero orbit b left bare), a
// set S = chosen_nu + T is redundant when a piece c of T has a SAME-size candidate c' at nu covering b whose trace on
// nu's uncovered set R contains c's trace on R: S - c + c' covers everything S did plus b (one fewer bare orbit, same
// piece count) and lies in a brother branch where b is covered, searched before the stays-bare child (or cut by the bound
// at a cut value >= the current one). Entry check on the newest piece only, and only for pieces chosen BELOW nu (a piece
// chosen above nu covers nothing in R and would look dominated). Done as a check, not as bans, so the groups and the
// path keys stay exactly as before (an existing log still resumes).
struct SwapCon { shared_ptr<vector<pair<Bits,int>>> tr; Bits R; int chosenLen = 0; };
bool SWAP = false; atomic<long long> SWAPCUTS(0);
static thread_local vector<SwapCon> SWS;
struct SwapGuard { bool on = false; ~SwapGuard() { if (on) SWS.pop_back(); } };

// ---- BROTHERS AT EVERY LEVEL (idea 36a, v9 2026-12-09, word "bro"). At a node nu with maps H (maps fixing its uncovered
// set and bans), branching on zero orbit b into groups ordered by key: inside the subtree of the child with key j, a set
// S = chosen + T is redundant when some piece c of T has h(c) (h in H) in a group with key < j: chosen + h(T) has the
// same bare count (h fixes the uncovered set) and lies in an earlier brother's subtree (explored, skipped as equivalent,
// or cut by the bound at a cut value >= the current one). The root's version is the cross entry cut (all 120 maps).
// Each thread keeps a stack of such constraints for the nodes on its path; tasks handed to other threads carry theirs.
// Pieces chosen above nu never trigger it: they cover nothing in nu's uncovered set, so h(c) never covers b.
struct BroCon { shared_ptr<vector<pair<int,int>>> kof; shared_ptr<vector<int>> H; int j = -1; int depth = 0; };
bool BRO = false; static bool BROCHK = true; atomic<long long> BROCUTS(0), BROCHECKS(0);
static thread_local vector<BroCon> BROS; static thread_local vector<vector<int>> POSK;
static void broPush(const BroCon& c) {
    size_t sl = BROS.size(); if (POSK.size() <= sl) POSK.resize(sl + 1);
    if ((int)POSK[sl].size() != N) POSK[sl].assign(N, -1);
    for (auto& pr : *c.kof) POSK[sl][pr.first] = pr.second;
    BROS.push_back(c); }
static void broPop() { size_t sl = BROS.size() - 1; for (auto& pr : *BROS[sl].kof) POSK[sl][pr.first] = -1; BROS.pop_back(); }
static void broClear() { while (!BROS.empty()) broPop(); }
struct BroGuard { bool on = false; ~BroGuard() { if (on) broPop(); } };

// expand a node: strip forced-bare orbits (no live candidate), report the "stop here" set, bound, children.
// inc: the cut value used for this expansion. H: maps fixing the node. Returns false when the node is cut or a leaf.
static bool expandMB(const Bits& R, int left, int bare, const State& st, const vector<int>& chosen, int inc, const vector<int>& H, NodeOut& o) {
    o.kids.clear(); o.Rn = R; o.bn = bare;
    if (LAGWARM && CURD >= 0 && CURD < 128) { if ((int)LOK.size() != 128) warmReset(); LOK[CURD] = 0; }
    RS(RTS().expands[LB16(left)]++);
#ifdef RULESTATS
    unsigned long long cy0 = __rdtsc(), cyE = cy0;
    struct ExpT { unsigned long long b; long long* acc; ~ExpT() { *acc += (long long)(__rdtsc() - b); } } expT{cy0, &RTS().expCyc}; (void)cyE;
#endif
    if (CROSS && CUR_RR != INT_MAX && !chosen.empty()) { RS(RTS().calls[R_CENTRY][LB16(left)]++);
        if (MINRANK[chosen.back()] < CUR_RR) { CROSSENTRY++; RS(RTS().cuts[R_CENTRY][LB16(left)]++); return false; } }
    if (BRO && BROCHK && !BROS.empty() && !chosen.empty()) { int c = chosen.back(); BROCHECKS++;
        for (size_t sl = 0; sl < BROS.size(); sl++) { const BroCon& bc = BROS[sl]; const vector<int>& pk = POSK[sl];
            for (int h : *bc.H) if (h) { int k2 = pk[GO[h][c]]; if (k2 >= 0 && k2 < bc.j) { BROCUTS++; return false; } } } }
    if (SWAP && !SWS.empty() && !chosen.empty()) { int c = chosen.back(), sc = SZ[c];
        for (const SwapCon& sw : SWS) { if ((int)chosen.size() <= sw.chosenLen) continue;
            Bits t; for (int w = 0; w < W; w++) t.w[w] = MS[c].w[w] & sw.R.w[w];
            for (auto& pr : *sw.tr) if (pr.second == sc) { bool sub = true; for (int w = 0; w < W; w++) if (t.w[w] & ~pr.first.w[w]) { sub = false; break; }
                if (sub) { SWAPCUTS++; return false; } } } }
    for (int z = 0; z < NZ; z++) if ((R.w[z / 64] >> (z % 64) & 1) && st.cnt[z] == 0) { o.Rn.w[z / 64] &= ~(1ULL << (z % 64)); o.bn++; }
    int r = pc(o.Rn); RS(RTS().stripped += o.bn - bare);
#ifdef TCHECK
    for (int k = 0; k < N; k++) if (!st.banned[k]) { int t = 0; for (int w = 0; w < W; w++) t += __builtin_popcountll(MS[k].w[w] & o.Rn.w[w]);
        if (t != st.T[k]) { fprintf(stderr, "TCHECK FAIL piece %d T %d true %d\n", k, st.T[k], t); exit(9); } }
#endif
    report(KC - left, o.bn + r, chosen);
    if (!BOUNDSF.empty() && o.bn + r == 0 && BMASK.load(memory_order_relaxed)) {   // v9: a cover in a certified-closed case?
        int na = 1; for (int c : chosen) if (AREA[c] == ANCHORA) na++;
        if (BMASK.load() >> na & 1) { BOUNDBAD++; fprintf(stderr, "BOUNDS CONTRADICTION: cover found with a = %d (closed by a certificate)\n", na); } }
    if (r == 0 || left == 0) { RS(RTS().leaves++); return false; }
    if (!BOUNDSF.empty() && inc <= 1 && o.bn == 0) {   // v9 certified bounds (cover mode only)
        if (NEXTB.load(memory_order_relaxed) == 0) maybeReloadBounds(now());
        if (boundsCut(chosen, left, st.banned, st.T)) { BOUNDCUTS++; return false; } }
#ifdef RULESTATS
    unsigned long long ck = __rdtsc(); RTS().calls[R_KNAP][LB16(left)]++;
#endif
    vector<long long> best; bestcov(o.Rn, left, st, best);
    { int lb = o.bn + (int)max(0LL, (long long)r - best[left]); RS(RTS().cyc[R_KNAP] += (long long)(__rdtsc() - ck));
      if (lb >= inc) { RS(RTS().cuts[R_KNAP][LB16(left)]++); cutRec(0, lb, inc, left, chosen); return false; } }
    long long carea = 0; bool flc = FLOOR > 0 && inc <= 1 && o.bn == 0;   // v2 area floor: only a full cover counts
    const long long* topa = TOPA;   // v7: one TLS lookup (TOPA is read per child below)
    if (flc) { for (int c : chosen) carea += AREA[c]; if (carea + topa[min(left, 64)] < FLOOR) { FLOORCUTS++; return false; }
#ifdef RULESTATS
        { long long sl = carea + topa[min(left, 64)] - FLOOR; SLACKH[min(left, 15)][min(sl, 99LL)]++; }
#endif
    }
    if (left == 1) {   // v7 leaf shortcut: every normal child is a leaf, and the stays-bare child can only place one piece
        // too, never beating the best single live piece; so report that piece and stop (was: build ~25k children)
        int bk = -1, bt = -1; const uint8_t* T = st.T.data();
        for (int k = 0; k < N; k++) if (!st.banned[k] && SZ[k] == 1 && (int)T[k] > bt) { bt = T[k]; bk = k; }
        if (bk >= 0) { vector<int> ch = chosen; ch.push_back(bk); report(KC, o.bn + r - bt, ch); }
        LEAF1++; return false; }
    if (FOOL) { int fs = foolgreedy(o.Rn); if (o.bn + max(0, fs - left) >= inc) { FOOLCUTS++; return false; } }
    if (ROOM && roomCut(o.Rn, r, best[left], left, o.bn, st, inc)) return false;
    if (CROSS && CROSSB && CUR_RR != INT_MAX && !NOCROSSB) {
#ifdef RULESTATS
        unsigned long long cc = __rdtsc(); RTS().calls[R_CROSSB][LB16(left)]++;
#endif
        Bits cov, R2; vector<long long> best2; bestcovX(o.Rn, left, st, CUR_RR, best2, cov);
        for (int w = 0; w < W; w++) R2.w[w] = o.Rn.w[w] & cov.w[w];
        int r2 = pc(R2); int lb = o.bn + (r - r2) + (int)max(0LL, (long long)r2 - best2[left]); RS(RTS().cyc[R_CROSSB] += (long long)(__rdtsc() - cc));
        if (lb >= inc) { CROSSBOUND++; RS(RTS().cuts[R_CROSSB][LB16(left)]++); cutRec(1, lb, inc, left, chosen);
#ifdef VERIFYCUTS
            verifyCut(1, lb, o.Rn, left, o.bn, st, chosen, H);
#endif
            return false; } }
    if (LAG && !NOLAG && left >= LAGMINLEFT) {
#ifdef RULESTATS
        unsigned long long cl = __rdtsc(); RTS().calls[R_LAG][LB16(left)]++;
#endif
        bool cx = CROSS && CUR_RR != INT_MAX; Bits RL = o.Rn; int bb0 = o.bn;
        if (cx) { Bits cov; vector<long long> b2; bestcovX(o.Rn, left, st, CUR_RR, b2, cov); for (int w = 0; w < W; w++) RL.w[w] &= cov.w[w]; bb0 += r - pc(RL); }
        LAGCALLS++; int lb = inc; bool lc = lagCut(RL, left, st, cx ? CUR_RR : INT_MAX, bb0, inc, &lb, !cx); RS(RTS().cyc[R_LAG] += (long long)(__rdtsc() - cl));
        if (lc) { LAGCUTS++; RS(RTS().cuts[R_LAG][LB16(left)]++); cutRec(2, lb, inc, left, chosen);
#ifdef VERIFYCUTS
            verifyCut(2, lb, o.Rn, left, o.bn, st, chosen, H);
#endif
            return false; } }
    int b = -1; bool sym = H.size() > 1;
    if (!sym) { for (int z = 0; z < NZ; z++) if (o.Rn.w[z / 64] >> (z % 64) & 1) if (b < 0 || st.cnt[z] < st.cnt[b]) b = z; }
    else {   // fewest candidates per map fixing it (more maps fixing b = more children skipped)
        double bv = 1e18;
        for (int z = 0; z < NZ; z++) if (o.Rn.w[z / 64] >> (z % 64) & 1) {
            int fx = 0; for (int h : H) if (GZ[h][z] == z) fx++;
            double v = (double)st.cnt[z] / fx; if (v < bv) { bv = v; b = z; } }
    }
    vector<int> cs;
    for (int64_t j = CP[b]; j < CP[b + 1]; j++) { int k = CI[j]; if (!st.banned[k] && SZ[k] <= left) cs.push_back(k); }
    int n = cs.size(); vector<Bits> parts(n);
    for (int i = 0; i < n; i++) for (int w = 0; w < W; w++) parts[i].w[w] = MS[cs[i]].w[w] & o.Rn.w[w];
    vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int x, int y) {
        for (int w = 0; w < W; w++) if (parts[x].w[w] != parts[y].w[w]) return parts[x].w[w] < parts[y].w[w];
        if (SZ[cs[x]] != SZ[cs[y]]) return SZ[cs[x]] < SZ[cs[y]];
        return AREA[cs[x]] > AREA[cs[y]]; });   // v2: the group's rep is its largest-area member
    struct G { int start, end, rep, sz, gain; Bits cR; double key; bool pass; };
    vector<G> gs;
    for (int i = 0; i < n; ) {
        int j = i + 1;
        while (j < n && memcmp(&parts[ord[j]], &parts[ord[i]], sizeof(Bits)) == 0) j++;
        G g; g.start = i; g.end = j; g.rep = cs[ord[i]]; g.sz = SZ[g.rep];
        g.gain = pc(parts[ord[i]]); for (int w = 0; w < W; w++) g.cR.w[w] = o.Rn.w[w] & ~parts[ord[i]].w[w];
        long long cb = pc(g.cR);
        g.pass = o.bn + max(0LL, cb - best[left - g.sz]) < inc; g.key = -(double)g.gain / (double)g.sz; gs.push_back(g);
        if (g.pass && flc && carea + AREA[g.rep] + topa[min(left - g.sz, 64)] < FLOOR) { g.pass = false; FLOORKIDS++; gs.back().pass = false; }
        RS(RTS().groups++); if (!g.pass) RS(RTS().groupsCut++);
        i = j;
    }
    stable_sort(gs.begin(), gs.end(), [](const G& x, const G& y) { if (x.key != y.key) return x.key < y.key; return x.sz < y.sz; });
    // v2: all groups are sorted first and then filtered by the bound (same order as filtering first); a child's
    // key = its place in the unfiltered list, which does not depend on the cut value, so paths stay valid on resume
    int nall = gs.size();
    if (BRO && sym) { o.keyOf = make_shared<vector<pair<int,int>>>();
        for (int a = 0; a < nall; a++) for (int i = gs[a].start; i < gs[a].end; i++) o.keyOf->push_back({cs[ord[i]], a}); }
    for (int a = 0; a < nall; a++) {
        const G& g = gs[a]; if (!g.pass) continue;
        Kid c; c.rep = g.rep; c.sz = g.sz; c.cR = g.cR; c.b = -1; c.skip = false; c.key = a;
        for (int i = g.start; i < g.end; i++) c.mem.push_back(cs[ord[i]]);
        o.kids.push_back(move(c));
    }
    int m = o.kids.size();
    vector<int> Hb;                                   // maps in H fixing b
    if (sym) for (int h : H) if (GZ[h][b] == b) Hb.push_back(h);
    if (sym) {
        static thread_local vector<int> posOf_tl; vector<int>& posOf = posOf_tl;   // v7: one TLS lookup
        if ((int)posOf.size() != N) posOf.assign(N, -1);
        for (int j = 0; j < m; j++) for (int k : o.kids[j].mem) posOf[k] = j;
        // skip: some h in H sends rep j into an earlier group
        for (int j = 0; j < m; j++) for (int h : H) if (h) { int p = posOf[GO[h][o.kids[j].rep]]; if (p >= 0 && p < j) { o.kids[j].skip = true; SKIPPED++; RS(RTS().kidsSkip++); break; } }
        // child H: h in Hb with pi_h(j) == j and pi_h({0..j-1}) = {0..j-1}  (pi_h permutes the groups: h fixes R, b, bans, bound)
        for (int h : Hb) {
            if (h == 0) continue;
            int pm = -1;
            for (int j = 0; j < m; j++) {
                int p = posOf[GO[h][o.kids[j].rep]];
                if (p < 0) { pm = 1 << 30; }                       // should not happen; then h is used for no child below
                pm = max(pm, p);
                if (!o.kids[j].skip && p == j && pm == j) o.kids[j].H.push_back(h);
            }
        }
        for (int j = 0; j < m; j++) { for (int k : o.kids[j].mem) posOf[k] = -1; }
    }
    for (int j = 0; j < m; j++) o.kids[j].H.insert(o.kids[j].H.begin(), 0);
    if (SWAP && o.bn + 1 < inc) { o.swapT = make_shared<vector<pair<Bits,int>>>();
        for (int a = 0; a < nall; a++) for (int i = gs[a].start; i < gs[a].end; i++) { int c2 = cs[ord[i]];
            Bits T; for (int w = 0; w < W; w++) T.w[w] = MS[c2].w[w] & o.Rn.w[w]; o.swapT->push_back({T, SZ[c2]}); } }
    if (o.bn + 1 < inc) { Kid c; c.rep = -1; c.sz = 0; c.b = b; c.skip = false; c.key = nall; c.cR = o.Rn; c.cR.w[b / 64] &= ~(1ULL << (b % 64));
        if (sym) c.H = Hb; else c.H = {0};
        o.kids.push_back(move(c)); }
    else RS(RTS().bareKidCut++);
    return true;
}
static void crossinit() {   // RANK from the root expansion with no bound filter, then MINRANK over the maps
    State s0 = fresh(); NodeOut o; vector<int> none; int keep = CUR_RR; CUR_RR = INT_MAX;
    expandMB(R0, KC, 0, s0, none, 1 << 29, HALL, o); CUR_RR = keep;
    vector<int> RANK(N, INT_MAX); for (auto& k : o.kids) if (k.b < 0) { for (int m2 : k.mem) RANK[m2] = k.key; }
    MINRANK.assign(N, INT_MAX);
    for (int c = 0; c < N; c++) { int mr = INT_MAX; for (int h = 0; h < NG; h++) mr = min(mr, RANK[GO[h][c]]); MINRANK[c] = mr; }
}
static void banAllOf(State& st, int b) { vector<int> v; for (int64_t j = CP[b]; j < CP[b + 1]; j++) v.push_back(CI[j]); ban(st, v); }

struct MB {
    State st; long long nodes = 0; double t0 = 0, limit = 1e18; bool top = true; int fix = -1; long long maxn = -1; int dep = 0;
    int I() const { return fix >= 0 ? fix : INC.load(memory_order_relaxed); }
    void rec(const Bits& R, int left, int bare, vector<int>& chosen, const vector<int>& H) {
        nodes++;
        if (maxn >= 0 && nodes > maxn) throw 5;
        if ((nodes & 63) == 0 && now() - t0 > limit) throw 1;
        if ((nodes & 63) == 0) { static thread_local double nextStop = 0; double tn = now(); maybeReloadBounds(tn); if (tn >= nextStop) { nextStop = tn + 1.0; if (stopfile()) throw 3; } }
        bool isTop = top; top = false;
        NodeOut o; struct DG { int& d; DG(int& x) : d(x) { d++; } ~DG() { d--; } } dg(dep); CURD = dep - 1;
        if (isTop && LAGWARM) warmReset();
        if (!expandMB(R, left, bare, st, chosen, I(), H, o)) return;
        BroGuard bg; if (o.keyOf) { BroCon bc; bc.kof = o.keyOf; bc.H = make_shared<vector<int>>(H); bc.depth = KC - left; broPush(bc); bg.on = true; }
        for (auto& k : o.kids) {
            if (isTop && CROSS) CUR_RR = k.key;
            if (bg.on) BROS.back().j = k.key;
            if (k.b < 0) {
                int cb = pc(k.cR);
                if (k.skip) {}
                else if (cb == 0 || left - k.sz == 0) { chosen.push_back(k.rep); report(KC - left + k.sz, o.bn + cb, chosen); chosen.pop_back(); }
                else if (o.bn < I()) {
                    State save = st; chosen.push_back(k.rep); dropZeros(st, o.Rn, k.cR);
                    rec(k.cR, left - k.sz, o.bn, chosen, k.H);
                    chosen.pop_back(); st = save;
                }
                ban(st, k.mem);
            } else if (o.bn + 1 < I()) {
                banAllOf(st, k.b);                         // last child: the caller restores st
                SwapGuard sg; if (o.swapT) { SwapCon sw; sw.tr = o.swapT; sw.R = o.Rn; sw.chosenLen = chosen.size(); SWS.push_back(sw); sg.on = true; }
                rec(k.cR, left, o.bn + 1, chosen, k.H);
            }
        }
    }
};

#ifdef VERIFYCUTS
static void verifyCut(int type, int lb, const Bits& Rn, int left, int bn, const State& st, const vector<int>& chosen, const vector<int>& H) {
    if (VERIF || (++VCOUNT % VEREVERY) != 0) return;
    VER_TRIED++; VERIF = true; NOLAG = true; NOCROSSB = true; VMIN = INT_MAX;
    MB S; S.st = st; S.fix = lb; S.top = false; S.maxn = VERMAXN; S.t0 = now(); vector<int> ch = chosen;
    bool big = false;
    try { S.rec(Rn, left, bn, ch, H); } catch (int e) { if (e == 5) big = true; else { VERIF = NOLAG = NOCROSSB = false; throw; } }
    VERIF = NOLAG = NOCROSSB = false;
    if (big) VER_BIG++;
    else if (VMIN < lb) { VER_BAD++; fprintf(stderr, "VERIFY FAIL type=%d lb=%d found=%d left=%d chosen=", type, lb, VMIN, left);
        for (int c : chosen) fprintf(stderr, "%d,", c); fprintf(stderr, "\n"); }
    else VER_OK++;
}
#endif
// apply child k of a node (state st, the node's stripped R/bare) -> the child's (R, left, bare, chosen, H); then
// the caller bans k.mem for later siblings (normal children only)
struct Pos { Bits R; int left, bare; vector<int> chosen; vector<int> H; };
static Pos child(const Pos& p, const NodeOut& o, const Kid& k, State& st) {
    Pos q; q.chosen = p.chosen; q.H = k.H;
    if (k.b < 0) { q.R = k.cR; q.left = p.left - k.sz; q.bare = o.bn; q.chosen.push_back(k.rep); dropZeros(st, o.Rn, k.cR); }
    else { banAllOf(st, k.b); q.R = k.cR; q.left = p.left; q.bare = o.bn + 1; }
    return q;
}

static void brute_rec(int start, int left, Bits cov, int used, vector<int>& ch, long long& sets) {
    sets++;
    int bare = NZ - pc(cov); report(used, bare, ch);
    for (int k = start; k < N; k++) if (SZ[k] <= left) {
        Bits c2; for (int w = 0; w < W; w++) c2.w[w] = cov.w[w] | MS[k].w[w];
        ch.push_back(k); brute_rec(k + 1, left - SZ[k], c2, used + SZ[k], ch, sets); ch.pop_back();
    }
}

static vector<int> parse_list(const char* p) { vector<int> v; while (*p) { v.push_back(strtol(p, (char**)&p, 10)); if (*p == ',') p++; else if (*p) p++; } return v; }

// ================================================================ v2 run mode: shared work (2026-12-07)
// Lesson from the cone 14 run: threads took whole root children, so the last heavy branches ran alone for hours.
// Now every thread works from one queue. When a thread is idle, a busy thread hands over the next untried child of
// its SHALLOWEST node that still has one (the biggest piece of work it holds), with that child's full state.
// Depth 1 and 2 keep the old numbering (i, j: root expanded and root children expanded with the fixed start
// value), so v2 resumes an old run's log. Deeper paths use each child's key (its place before the bound filter).
// Log lines: old {"K","i","j",...} for depth 1-2 (j = -2: whole root child done), {"K","path":[...],...} deeper.
// A subtree is logged done only when it finished in one thread with nothing handed over inside it.
// v9 (2026-12-09, compact tasks): a task waiting in the queue keeps only the list of banned piece orbits (4 bytes each)
// instead of the full State (90 KB banned flags + counts); counts change only through ban(), so unpack() rebuilds the
// exact State. Before this, lowering the cores grew the queue to 5.1 GB.
struct Task { int partD = -1, skipBelow = -1; vector<int> skipPe;   // v7: a "rest of this node" task (see yieldAll)
    Bits R; int left = 0, bare = 0; vector<int> chosen, H, path; State st; vector<int> bl; bool packed = false; vector<BroCon> bro; vector<SwapCon> sw;
    vector<uint64_t> bw;   // bit set instead of the list when more than N/32 orbits are banned (smaller then)
    void pack() { bl.clear(); bw.clear(); int nb = 0; for (int k = 0; k < N; k++) nb += st.banned[k];
        if ((long long)nb * 32 > N) { bw.assign((N + 63) / 64, 0); for (int k = 0; k < N; k++) if (st.banned[k]) bw[k >> 6] |= 1ULL << (k & 63); }
        else { bl.reserve(nb); for (int k = 0; k < N; k++) if (st.banned[k]) bl.push_back(k); }
        st = State(); packed = true; }
    size_t bytes() const { return bl.size() * 4 + bw.size() * 8; }
    void unpack() { if (!packed) return; st = fresh();
        if (!bw.empty()) { bl.clear(); for (int k = 0; k < N; k++) if (bw[k >> 6] >> (k & 63) & 1) bl.push_back(k); }
        ban(st, bl); bl = vector<int>(); bw = vector<uint64_t>(); packed = false; } };
static atomic<long long> PACKN(0), PACKB(0);   // tasks packed, banned entries stored (for the memory report)
struct Frame { const vector<int>* Hn = nullptr; NodeOut* o; int idx; State* save; int left, chosenLen, pathLen; vector<char> don; bool dirty; int broLen = 0, broSlot = -1, swLen = 0;
               vector<pair<vector<int>, pair<long long, double>>> fin; };   // finished children the time filter did not log
static int INC0 = 0, TT = 1, NROOT = 0; static bool FORCESPLIT = false;
static mutex LOGM, QM; static condition_variable QCV; static FILE* LG = nullptr;
static deque<Task> QQ; static int IDLEN = 0; static atomic<int> IDLEA(0); static bool ALLDONE = false;
static atomic<bool> STOPF(false); static atomic<int> NEXTROOT(0), ROOTSDONE(0);
static atomic<long long> NODES_ALL(0), DONATED(0), UNEW(0), YIELDS(0);
// cores (2026-12-08, the user's request): state file CORESF holds how many threads may work (1..TT), re-read every 5 s.
// A thread above that number, at its next node, hands ALL its unfinished work to the queue (its current node and every
// untried sibling on its path, leaves included), unwinds and waits; nothing it had is lost or logged as done.
static atomic<int> ALLOWED(1 << 30), IDLEACT(0); static string CORESF;
static void readcores() { if (CORESF.empty()) return; FILE* cf = fopen(CORESF.c_str(), "r"); if (!cf) return; int k = 0;
    if (fscanf(cf, "%d", &k) == 1 && k >= 1) ALLOWED = min(k, TT); fclose(cf); }
static set<pair<int,int>> DONE; static unordered_set<string> DONEP;
static unordered_set<string> DONEPRE;   // v7: every proper prefix (length >= 2) of a done path, so a node checks its children only if one is listed
static NodeOut ROOT; static Pos P0;
static const double LOGSECS = 20.0; static bool LGDIRTY = false;

static string pkey(const vector<int>& p) { string s; for (size_t a = 0; a < p.size(); a++) { if (a) s += ','; s += to_string(p[a]); } return s; }
static bool isDone(const vector<int>& p) {
    if (p.size() == 1) return DONE.count({p[0], -2}) > 0;
    if (p.size() == 2) return DONE.count({p[0], p[1]}) > 0;
    if (DONEP.empty()) return false;
    return DONEP.count(pkey(p)) > 0;
}
static bool logDone(const vector<int>& p, long long nodes, double secs, bool task) {
    lock_guard<mutex> g(LOGM);
    if (p.size() == 1) { fprintf(LG, "{\"K\":%d,\"i\":%d,\"j\":-2,\"nodes\":%lld,\"secs\":%.2f,\"inc\":%d,\"covers\":[]}\n", KC, p[0], nodes, secs, INC.load()); ROOTSDONE++; }
    else if (p.size() == 2) { if (!(secs >= 1.0 || task)) return false;
        fprintf(LG, "{\"K\":%d,\"i\":%d,\"j\":%d,\"nodes\":%lld,\"secs\":%.2f,\"inc\":%d,\"covers\":[]}\n", KC, p[0], p[1], nodes, secs, INC.load()); }
    else { if (!(secs >= LOGSECS || task)) return false;
        fprintf(LG, "{\"K\":%d,\"path\":[%s],\"nodes\":%lld,\"secs\":%.2f,\"inc\":%d,\"covers\":[]}\n", KC, pkey(p).c_str(), nodes, secs, INC.load()); }
    LGDIRTY = true; UNEW++; return true;
}
// log fix (2026-12-08): a node that is not finished in one piece (it handed work away, yielded or was stopped) is never
// logged itself, so each child it did finish is logged instead; before this, a resume redid those children.
// v9 (2026-12-09, lean log): the finished children of one node go out as ONE line {"K","pre":[parent path],"kids":[keys]}
// (same information as one "path" line per child, ~10x fewer bytes); the file is flushed once a second by the reporter
// thread and at the end, not after every line (a crash loses at most the last second of lines: those parts are redone).
static void flushFin(Frame& f) {
    if (f.fin.empty()) return;
    vector<pair<vector<int>, pair<long long, double>>> deep;
    for (auto& e : f.fin) { if (e.first.size() <= 2) logDone(e.first, e.second.first, e.second.second, true); else deep.push_back(e); }
    f.fin.clear(); if (deep.empty()) return;
    vector<int> pre(deep[0].first.begin(), deep[0].first.end() - 1); long long nd = 0; string ks;
    for (auto& e : deep) { if (!ks.empty()) ks += ','; ks += to_string(e.first.back()); nd += e.second.first; }
    lock_guard<mutex> g(LOGM);
    fprintf(LG, "{\"K\":%d,\"pre\":[%s],\"kids\":[%s],\"nodes\":%lld,\"inc\":%d}\n", KC, pkey(pre).c_str(), ks.c_str(), nd, INC.load());
    LGDIRTY = true; UNEW += deep.size();
}
static void logFlush() { lock_guard<mutex> g(LOGM); if (LG && LGDIRTY) { fflush(LG); LGDIRTY = false; } }

static vector<SwapCon> swFor(const Frame* f, const Kid& k) {   // swap constraints for child k of frame f
    vector<SwapCon> v(SWS.begin(), SWS.begin() + f->swLen);
    if (k.b >= 0 && f->o->swapT) { SwapCon c; c.tr = f->o->swapT; c.R = f->o->Rn; c.chosenLen = f->chosenLen; v.push_back(c); }
    return v; }
static vector<BroCon> broFor(const Frame* f, int key) {
    vector<BroCon> v(BROS.begin(), BROS.begin() + f->broLen);
    if (f->broSlot >= 0) { BroCon c = BROS[f->broSlot]; c.j = key; v.push_back(c); }
    return v; }
struct Worker {
    int id = 0;
    State st; long long nodes = 0; vector<int> path; vector<Frame*> frames; vector<int>* ch = nullptr;
    int partD = -1, skipBelow = -1; vector<int> skipPe;   // v7: set from a "rest of this node" task
    void donate() {
        int want; { lock_guard<mutex> g(QM); want = (FORCESPLIT ? TT : IDLEACT.load()) - (int)QQ.size(); }
        while (want > 0) {
            Task t; bool got = false;
            for (Frame* f : frames) {                       // shallowest node first
                if (!f->save) continue;
                NodeOut& o = *f->o; int d = f->pathLen;
                for (int c = f->idx + 1; c < (int)o.kids.size(); c++) {
                    if (f->don[c]) continue;
                    const Kid& k = o.kids[c];
                    vector<int> p(path.begin(), path.begin() + d); p.push_back(d <= 1 ? c : k.key);
                    if (isDone(p)) continue;
                    if (k.b < 0) { if (k.skip) continue; int cb = pc(k.cR); if (cb == 0 || f->left - k.sz == 0) continue;
                                   if (!(o.bn < INC.load(memory_order_relaxed))) continue; }
                    else if (!(o.bn + 1 < INC.load(memory_order_relaxed))) continue;
                    t.st = *f->save;                       // the node's state with the siblings before idx banned
                    for (int a = f->idx; a < c; a++) if (o.kids[a].b < 0) ban(t.st, o.kids[a].mem);
                    t.chosen.assign(ch->begin(), ch->begin() + f->chosenLen);
                    if (k.b < 0) { t.R = k.cR; t.left = f->left - k.sz; t.bare = o.bn; t.chosen.push_back(k.rep); }
                    else { banAllOf(t.st, k.b); t.R = k.cR; t.left = f->left; t.bare = o.bn + 1; }
                    t.H = k.H; t.path = p; if (BRO) t.bro = broFor(f, k.key); if (SWAP) t.sw = swFor(f, k); f->don[c] = 1; f->dirty = true; got = true; break;
                }
                if (got) break;
            }
            if (!got) return;
            t.pack(); PACKN++; PACKB += t.bytes();
            { lock_guard<mutex> g(QM); QQ.push_back(move(t)); } QCV.notify_one(); DONATED++; want--;
        }
    }
    void yieldAll(const Bits& R, int left, int bare, const vector<int>& chosen, const vector<int>& H) {
        vector<Task> out;
        { Task t; t.R = R; t.left = left; t.bare = bare; t.chosen = chosen; t.H = H; t.path = path; t.st = st; if (BRO) t.bro = BROS; if (SWAP) t.sw = SWS; out.push_back(move(t)); }
        for (Frame* f : frames) {
            if (!f->save) continue;                        // processing its last child (the bare one): nothing after it
            NodeOut& o = *f->o; int d = f->pathLen;
            if (!BRO && !SWAP) {   // v7: ONE task = this node again, skipping children up to idx and those already handed
                // over (was one task per untried child: ~25k per level on the full board, each packed by a scan of all
                // pieces; lowering the cores then stalled the run for minutes). Its children are logged one by one.
                bool any = false; Task t;
                for (int c = f->idx + 1; c < (int)o.kids.size(); c++) { int pe = d <= 1 ? c : o.kids[c].key;
                    if (f->don[c]) t.skipPe.push_back(pe); else any = true; }
                if (!any) continue;
                t.st = *f->save; for (int a = 0; a < f->idx; a++) if (o.kids[a].b < 0) unban(t.st, o.kids[a].mem);   // v7 fix: node-entry state
                t.R = o.Rn; t.left = f->left; t.bare = o.bn; t.chosen.assign(ch->begin(), ch->begin() + f->chosenLen);
                t.H = *f->Hn; t.path.assign(path.begin(), path.begin() + d); t.partD = d;
                t.skipBelow = d <= 1 ? f->idx + 1 : o.kids[f->idx + 1].key; sort(t.skipPe.begin(), t.skipPe.end());
                for (int c = f->idx + 1; c < (int)o.kids.size(); c++) f->don[c] = 1;
                f->dirty = true; out.push_back(move(t)); continue;
            }
            for (int c = f->idx + 1; c < (int)o.kids.size(); c++) {
                if (f->don[c]) continue;
                const Kid& k = o.kids[c];
                vector<int> p(path.begin(), path.begin() + d); p.push_back(d <= 1 ? c : k.key);
                if (isDone(p) || (k.b < 0 && k.skip)) continue;
                Task t; t.st = *f->save;
                for (int a = f->idx; a < c; a++) if (o.kids[a].b < 0) ban(t.st, o.kids[a].mem);
                t.chosen.assign(ch->begin(), ch->begin() + f->chosenLen);
                if (k.b < 0) { t.R = k.cR; t.left = f->left - k.sz; t.bare = o.bn; t.chosen.push_back(k.rep); }
                else { banAllOf(t.st, k.b); t.R = k.cR; t.left = f->left; t.bare = o.bn + 1; }
                t.H = k.H; t.path = p; if (BRO) t.bro = broFor(f, k.key); if (SWAP) t.sw = swFor(f, k); f->don[c] = 1; f->dirty = true; out.push_back(move(t));
            }
        }
        for (auto& t : out) { t.pack(); PACKN++; PACKB += t.bytes(); }
        { lock_guard<mutex> g(QM); for (auto& t : out) QQ.push_back(move(t)); }
        for (Frame* g : frames) flushFin(*g);
        QCV.notify_all(); YIELDS++;
        throw 7;
    }
    void node(const Bits& R, int left, int bare, vector<int>& chosen, const vector<int>& H, bool& clean) {
        if (id >= ALLOWED.load(memory_order_relaxed)) yieldAll(R, left, bare, chosen, H);
        nodes++;
        if ((nodes & 63) == 0) { NODES_ALL.fetch_add(64); static thread_local double nextStop = 0; double tn = now(); maybeReloadBounds(tn);   // v2: was every 4096 nodes
            if (STOPF.load() || (tn >= nextStop && (nextStop = tn + 1.0, stopfile()))) { for (Frame* g : frames) flushFin(*g); throw 3; } }
        if (FORCESPLIT || IDLEA.load(memory_order_relaxed) > 0) donate();
        int d = path.size();
        bool doneBelow = d < 2 || (!DONEP.empty() && DONEPRE.count(pkey(path)));   // v7: one lookup per node, not per child
        NodeOut o; CURD = d;
        if (!expandMB(R, left, bare, st, chosen, d <= 1 ? INC0 : INC.load(memory_order_relaxed), H, o)) return;
        Frame f; f.o = &o; f.idx = -1; f.save = nullptr; f.left = left; f.chosenLen = chosen.size(); f.pathLen = d; f.Hn = &H;
        BroGuard bg; f.broLen = BROS.size(); f.swLen = SWS.size();
        if (o.keyOf) { BroCon bc; bc.kof = o.keyOf; bc.H = make_shared<vector<int>>(H); bc.depth = d; f.broSlot = BROS.size(); broPush(bc); bg.on = true; }
        f.don.assign(o.kids.size(), 0); f.dirty = false;
        bool part = d == partD; int sb = -1; vector<int> sp;   // v7: first node of a "rest of this node" task
        if (part) { sb = skipBelow; sp.swap(skipPe); partD = -1; f.dirty = true; }   // never logged whole: its children are
        frames.push_back(&f);
        for (int x = 0; x < (int)o.kids.size(); x++) {
            const Kid& k = o.kids[x]; f.idx = x;
            if (bg.on) BROS.back().j = k.key;
            path.push_back(d <= 1 ? x : k.key);
            bool gone = f.don[x] || (doneBelow && isDone(path));
            if (part && !gone) { int pe = path.back(); if (pe < sb || binary_search(sp.begin(), sp.end(), pe)) gone = true; }
            if (k.b < 0) {
                int cb = pc(k.cR);
                if (k.skip || gone) {}
                else if (cb == 0 || left - k.sz == 0) { chosen.push_back(k.rep); report(KC - left + k.sz, o.bn + cb, chosen); chosen.pop_back(); }
                else if (!(o.bn < INC.load(memory_order_relaxed))) RS(RTS().childPrune++);
                else {
#ifdef RULESTATS
                    unsigned long long cc0 = __rdtsc();
#endif
                    State save = st; f.save = &save; chosen.push_back(k.rep);
#ifdef RULESTATS
                    unsigned long long cc1 = __rdtsc(); COPYCYC += (long long)(cc1 - cc0); COPYN++;
#endif
                    dropZeros(st, o.Rn, k.cR);
#ifdef RULESTATS
                    DROPCYC += (long long)(__rdtsc() - cc1);
#endif
                    bool c2 = true; long long n1 = nodes; double t1 = now();
                    node(k.cR, left - k.sz, o.bn, chosen, k.H, c2);
#ifdef RULESTATS
                    unsigned long long cr0 = __rdtsc();
#endif
                    chosen.pop_back(); st = save; f.save = nullptr;
#ifdef RULESTATS
                    COPYCYC += (long long)(__rdtsc() - cr0);
#endif
                    if (!c2) clean = false; else if (!logDone(path, nodes - n1, now() - t1, false)) f.fin.push_back({path, {nodes - n1, now() - t1}});
                }
                ban(st, k.mem);
            } else if (!gone && o.bn + 1 < INC.load(memory_order_relaxed)) {
                f.save = nullptr;                          // last child: nothing after it to hand over
                banAllOf(st, k.b);
                SwapGuard sg; if (o.swapT) { SwapCon sw; sw.tr = o.swapT; sw.R = o.Rn; sw.chosenLen = chosen.size(); SWS.push_back(sw); sg.on = true; }
                bool c2 = true; long long n1 = nodes; double t1 = now();
                node(k.cR, left, o.bn + 1, chosen, k.H, c2);
                if (!c2) clean = false; else if (!logDone(path, nodes - n1, now() - t1, false)) f.fin.push_back({path, {nodes - n1, now() - t1}});
            }
            path.pop_back();
        }
        frames.pop_back();
        if (f.dirty) clean = false;
        if (!clean) flushFin(f);
    }
};

static bool rootTask(int i, Task& t) {
    if (DONE.count({i, -2})) return false;
    State st = fresh(); for (int a = 0; a < i; a++) if (ROOT.kids[a].b < 0) ban(st, ROOT.kids[a].mem);
    const Kid& c = ROOT.kids[i];
    if (c.skip) { logDone({i}, 0, 0, true); return false; }
    Pos q = child(P0, ROOT, c, st);
    if (c.b < 0 && (pc(c.cR) == 0 || q.left == 0)) { report(KC - q.left, ROOT.bn + pc(c.cR), q.chosen); logDone({i}, 0, 0, true); return false; }
    t.R = q.R; t.left = q.left; t.bare = q.bare; t.chosen = q.chosen; t.H = q.H; t.st = move(st); t.path = {i};
    if (SWAP && c.b >= 0 && ROOT.swapT) { SwapCon sw; sw.tr = ROOT.swapT; sw.R = ROOT.Rn; sw.chosenLen = 0; t.sw = {sw}; }
    return true;
}
static bool getTask(Task& t, int id) {
    unique_lock<mutex> lk(QM);
    while (true) {
        if (STOPF) return false;
        bool may = id < ALLOWED.load();
        if (may && !QQ.empty()) { t = move(QQ.front()); QQ.pop_front(); return true; }
        if (may && NEXTROOT.load() < NROOT) {
            int i = NEXTROOT.fetch_add(1);
            if (i < NROOT) { lk.unlock(); bool ok = rootTask(i, t); if (ok) return true; lk.lock(); continue; }
        }
        IDLEN++; IDLEA++; if (may) IDLEACT++;
        if (IDLEN == TT && QQ.empty() && NEXTROOT.load() >= NROOT) { ALLDONE = true; IDLEN--; IDLEA--; if (may) IDLEACT--; QCV.notify_all(); return false; }
        // a paused thread must not wake on a non-empty queue: that predicate is true at once, wait_for then never
        // releases QM, and the paused thread holds the lock forever (the 2026-12-08 hang)
        if (may) QCV.wait_for(lk, chrono::seconds(2), [] { return !QQ.empty() || ALLDONE || STOPF.load(); });
        else QCV.wait_for(lk, chrono::seconds(2), [id] { return id < ALLOWED.load() || ALLDONE || STOPF.load(); });
        IDLEN--; IDLEA--; if (may) IDLEACT--;
        if (ALLDONE && QQ.empty()) return false;
    }
}
static void workerMain(int id) {
    Worker Wk; Wk.id = id;
    while (true) {
        Task t; if (!getTask(t, id)) break;
        if (CROSS) CUR_RR = ROOT.kids[t.path[0]].key;
        bool wasPacked = t.packed; t.unpack(); if (wasPacked) recomputeT(t.st, t.R);   // v2: packed tasks carry no T
        broClear(); for (auto& bc : t.bro) broPush(bc); t.bro.clear(); SWS = move(t.sw); t.sw.clear();
        Wk.st = move(t.st); Wk.path = t.path; Wk.ch = &t.chosen; Wk.frames.clear(); Wk.partD = t.partD; Wk.skipBelow = t.skipBelow; Wk.skipPe = t.skipPe; if (LAGWARM) warmReset();   // v3: no parent prices for a task's first node
        bool clean = true; long long n1 = Wk.nodes; double t1 = now();
        try { Wk.node(t.R, t.left, t.bare, t.chosen, t.H, clean); }
        catch (int e) { if (e == 7) continue;              // yielded: all its work is back in the queue
                        STOPF = true; QCV.notify_all(); break; }
        if (clean && t.partD < 0) logDone(t.path, Wk.nodes - n1, now() - t1, true);
    }
    NODES_ALL.fetch_add(Wk.nodes & 63);
}
static void low_priority() {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
}
// v10 (2026-12-10, probe review): the probe modes est / estopen / bench ran their probes one after another in ONE thread,
// with no cores file and normal priority. probePool runs job(p), p = 0..P-1, on TT threads (word threads=N, default all
// cores but one); thread t works only while t < the live cores file value (word cores=FILE, re-read every 2 s); below-normal
// priority. Jobs must use only thread_local search state (the engine's per-search state is thread_local) and their own
// RNG seeded from p, so results do not depend on the thread count or the order jobs finish in.
static void probePool(int P, const function<void(int)>& job) {
    low_priority(); readcores(); atomic<int> nx(0), fin(0); vector<thread> th;
    for (int t = 0; t < TT; t++) th.emplace_back([&, t] {
        while (true) {
            while (t >= ALLOWED.load()) { if (nx.load() >= P) return; this_thread::sleep_for(chrono::milliseconds(500)); }
            int p = nx++; if (p >= P) return;
            job(p); fin++;
        } });
    thread cr([&] { while (fin.load() < P) { this_thread::sleep_for(chrono::seconds(2)); readcores(); } });
    for (auto& x : th) x.join(); cr.join();
}
static uint64_t probeSeed(uint64_t seed, uint64_t a, uint64_t b) { uint64_t z = seed * 0x9E3779B97F4A7C15ULL + a * 1000003ULL + b * 7919ULL + 1;
    z ^= z >> 31; z *= 0xBF58476D1CE4E5B9ULL; z ^= z >> 27; return z; }
static void readLog(const string& logp) {
    FILE* f = fopen(logp.c_str(), "r"); if (!f) return;
    static char line[1 << 24];   // v9: one "kids" line can hold thousands of keys
    while (fgets(line, sizeof line, f)) {
        if (!strchr(line, '}')) continue;
        int k, i, j; long long nd;
        if (sscanf(line, "{\"K\":%d,\"i\":%d,\"j\":%d,\"nodes\":%lld", &k, &i, &j, &nd) == 4) { if (k == KC) DONE.insert({i, j}); continue; }
        const char* qp = strstr(line, ",\"pre\":[");
        if (qp && sscanf(line, "{\"K\":%d", &k) == 1 && k == KC) {
            const char* p = qp + 8; const char* e = strchr(p, ']'); if (!e) continue; string pre(p, e);
            const char* qk = strstr(e, "\"kids\":["); if (!qk) continue; const char* a = qk + 8; const char* b = strchr(a, ']'); if (!b) continue;
            while (a < b) { const char* c = a; while (c < b && *c != ',') c++; DONEP.insert(pre + "," + string(a, c)); a = c + 1; }
            continue; }
        const char* q = strstr(line, ",\"path\":[");
        if (q && sscanf(line, "{\"K\":%d", &k) == 1 && k == KC) {
            const char* p = q + 8; const char* e = strchr(p, ']'); if (!e) continue;
            DONEP.insert(string(p + 1, e));
        }
    }
    fclose(f);
    for (const string& ps : DONEP) { size_t at = 0; int m = 0;   // v7: prefixes of length >= 2
        while ((at = ps.find(',', at)) != string::npos) { m++; if (m >= 2) DONEPRE.insert(ps.substr(0, at)); at++; } }
}

static void debugReport() {
#ifdef RULESTATS
    for (int l = 0; l < 16; l++) { long long t = 0; for (int x = 0; x < 100; x++) t += SLACKH[l][x].load(); if (!t) continue;
        fprintf(stderr, "SLACK left=%d nodes=%lld cum(<=s):", l, t); long long c = 0;
        for (int x = 0; x < 100; x++) { c += SLACKH[l][x].load(); if (x == 5 || x == 10 || x == 20 || x == 40 || x == 60 || x == 99) fprintf(stderr, " %d:%.4f", x, (double)c / t); }
        fprintf(stderr, "\n"); }
    if (COPYN.load()) fprintf(stderr, "STATECOPY descents=%lld copy+restore_cyc_per_descent=%lld dropZeros_cyc_per_descent=%lld\n",
        COPYN.load(), COPYCYC.load() / COPYN.load(), DROPCYC.load() / COPYN.load());
#endif
#ifdef VERIFYCUTS
    fprintf(stderr, "VERIFY tried=%lld ok=%lld too_big=%lld FAILED=%lld (every %lld-th lag/cross-bound cut, cap %lld nodes)\n",
            VER_TRIED.load(), VER_OK.load(), VER_BIG.load(), VER_BAD.load(), VEREVERY, VERMAXN);
#endif
#ifdef RULESTATS
    RStat a; for (int i = 0; i < 64; i++) a.add(RSLOT[i]);
    long long ex = 0; for (int l = 0; l < 16; l++) ex += a.expands[l];
    fprintf(stderr, "RULES expands=%lld leaves=%lld stripped_orbits=%lld groups=%lld groups_cut_by_child_knapsack=%lld kids_skipped_by_symmetry=%lld bare_child_not_made=%lld child_pruned_in_worker=%lld expand_cycles=%lld\n",
            ex, a.leaves, a.stripped, a.groups, a.groupsCut, a.kidsSkip, a.bareKidCut, a.childPrune, a.expCyc);
    for (int r = 0; r < R_NR; r++) { long long c = 0, k = 0; for (int l = 0; l < 16; l++) { c += a.calls[r][l]; k += a.cuts[r][l]; }
        if (!c) continue;
        fprintf(stderr, "RULE %-12s calls=%lld cuts=%lld hit=%.4f cycles=%lld cyc_per_call=%.0f cyc_per_cut=%.0f by_left(calls/cuts):", RNAME[r], c, k, (double)k / c,
                a.cyc[r], (double)a.cyc[r] / c, k ? (double)a.cyc[r] / k : 0.0);
        for (int l = 0; l < 16; l++) if (a.calls[r][l]) fprintf(stderr, " %d:%lld/%lld", l, a.calls[r][l], a.cuts[r][l]);
        fprintf(stderr, "\n"); }
    if (LGS_CALL) fprintf(stderr, "LAGSTATS calls=%lld setup_cyc_per_call=%.0f rounds_cyc_per_call=%.0f rounds_per_call=%.2f listed_per_call=%.0f visited_per_round=%.0f\n",
        LGS_CALL.load(), (double)LGS_SET / LGS_CALL, (double)LGS_RND / LGS_CALL, (double)LGS_NR / LGS_CALL, (double)LGS_LIST / LGS_CALL, LGS_NR ? (double)LGS_VIS / LGS_NR : 0.0);
#endif
}
int main(int argc, char** argv) {
    string ARGLINE; for (int a = 1; a < argc; a++) { if (a > 1) ARGLINE += ' '; ARGLINE += argv[a]; }
    load(argv[1]);
#ifdef VERIFYCUTS
    if (getenv("VEREVERY")) VEREVERY = atoll(getenv("VEREVERY")); if (getenv("VERMAXN")) VERMAXN = atoll(getenv("VERMAXN"));
#endif
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "zeros=", 6)) { loadzeros(argv[a] + 6); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "rects=", 6)) { loadrects(argv[a] + 6); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "area=", 5)) { loadarea(argv[a] + 5); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "bounds=", 7)) { BOUNDSF = argv[a] + 7; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "anchor=", 7)) { ANCHORA = atoi(argv[a] + 7); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    if (!BOUNDSF.empty()) { int mx = 0; for (int k = 0; k < N; k++) mx = max(mx, AREA[k]);
        if (!AREAL || ANCHORA <= 0 || mx != ANCHORA) { fprintf(stderr, "bounds= needs anchor=C with C = the largest piece area of this branch and the area= file (true areas; largest is %d)\n", mx); exit(1); }
        for (int k = 0; k < N; k++) if (AREA[k] == ANCHORA) CAPIDX.push_back(k);
        FILE* bf = fopen(BOUNDSF.c_str(), "r"); if (!bf) { fprintf(stderr, "bounds file %s not found\n", BOUNDSF.c_str()); exit(1); } fclose(bf); }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "floor=", 6)) { FLOOR = atoi(argv[a] + 6); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "fool")) { FOOL = true; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "lag", 3) && (argv[a][3] == 0 || argv[a][3] == '=')) { LAG = true;
        if (argv[a][3] == '=') sscanf(argv[a] + 4, "%d,%d", &LAGIT, &LAGMINLEFT); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "cutlog", 6) && (argv[a][6] == 0 || argv[a][6] == '=')) { CUTLOG = true;
        if (argv[a][6] == '=') CUTMAX = atoll(argv[a] + 7); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "lagfast")) { LAGFAST = true; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "lagwarm", 7) && (argv[a][7] == 0 || argv[a][7] == '=')) { LAGWARM = true;
        if (argv[a][7] == '=') WARMSTEP = atoi(argv[a] + 8); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "lagslow")) { LAGFAST = false; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "swap")) { SWAP = true; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "bro")) { BRO = true; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "nocrossb")) { CROSSB = false; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "cross")) { CROSS = true; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    for (int a = 3; a < argc; a++) if (!strcmp(argv[a], "room")) { ROOM = true; for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; }
    {   // v10: probe modes take threads=N and cores=FILE as words (run / compact keep their own positional forms)
        string m2 = argc > 2 ? argv[2] : "";
        if (m2 == "est" || m2 == "estopen" || m2 == "bench" || m2 == "export") {
            int hw = (int)thread::hardware_concurrency(); TT = max(1, hw > 1 ? hw - 1 : 1);
            for (int a = 3; a < argc; a++) {
                bool tw = !strncmp(argv[a], "threads=", 8), cw = !strncmp(argv[a], "cores=", 6);
                if (!tw && !cw) continue;
                if (tw) TT = max(1, atoi(argv[a] + 8)); else CORESF = argv[a] + 6;
                for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; a--; }
            ALLOWED = TT; } }
    if (ROOM && ZPT[0][0] == 0 && ZLN[0][0] == 0 && ROWS[0] == 0) { fprintf(stderr, "room needs zeros=PATH\n"); exit(1); }
    if (ROOM) roominit();
    if (FOOL && ZPT[0][0] == 0 && ZLN[0][0] == 0 && ROWS[0] == 0) { fprintf(stderr, "fool needs zeros=PATH\n"); exit(1); }
    for (int a = 3; a < argc; a++) if (!strncmp(argv[a], "sym=", 4)) { loadgl(argv[a] + 4); for (int a2 = a; a2 + 1 < argc; a2++) argv[a2] = argv[a2 + 1]; argc--; break; } string mode = argv[2];
    if (CROSS && NG < 2) { fprintf(stderr, "cross needs sym=PATH\n"); exit(1); }
    if (mode == "brute") {
        KC = atoi(argv[3]); Bits z; memset(&z, 0, sizeof z); vector<int> ch; long long sets = 0; double t0 = now();
        brute_rec(0, KC, z, 0, ch, sets);
        printf("{\"mode\":\"brute\",\"K\":%d,\"sets\":%lld,\"min_bare_orbits\":%d,\"per_pieces\":[", KC, sets, bestVal);
        for (int u = 0; u <= KC; u++) printf(u ? ",%d" : "%d", gBest[u] >= (1 << 30) ? -1 : gBest[u]);
        printf("],\"secs\":%.1f}\n", now() - t0);
    } else if (mode == "from") {
        KC = atoi(argv[3]); INC = atoi(argv[4]); vector<int> kept; if (argc > 5) kept = parse_list(argv[5]);
        MB S; S.st = fresh(); S.t0 = now(); Bits R = R0; int left = KC;
        for (int k : kept) { for (int w = 0; w < W; w++) R.w[w] &= ~MS[k].w[w]; left -= SZ[k]; }
        if (CROSS && !kept.empty()) { fprintf(stderr, "cross works from the root only\n"); exit(1); }
        if (CROSS) crossinit();
        int inc0 = INC; S.rec(R, left, 0, kept, kept.empty() ? HALL : vector<int>{0});
        fprintf(stderr, "FLOOR floor=%d node_cuts=%lld child_cuts=%lld leaf1=%lld | LAG warm=%d step=%d short_list_rebuilds=%lld lagcheck_values=%lld\n", FLOOR, FLOORCUTS.load(), FLOORKIDS.load(), LEAF1.load(), (int)LAGWARM, WARMSTEP, LAGREBUILD.load(), LAGCHK.load());
        if (!BOUNDSF.empty()) fprintf(stderr, "BOUNDS file=%s anchor=%d closed_a_mask=%x cuts=%lld scans=%lld anchor_area_pieces=%d contradictions=%lld\n", BOUNDSF.c_str(), ANCHORA, BMASK.load(), BOUNDCUTS.load(), BOUNDSCAN.load(), (int)CAPIDX.size(), BOUNDBAD.load());
        printf("{\"mode\":\"from\",\"swap\":%d,\"swap_cuts\":%lld,\"bro\":%d,\"bro_cuts\":%lld,\"lag\":%d,\"lag_calls\":%lld,\"lag_cuts\":%lld,\"cross\":%d,\"cross_entry\":%lld,\"cross_bound\":%lld,\"room\":%d,\"room_calls\":%lld,\"room_cuts\":%lld,\"room_over\":%lld,\"fool\":%d,\"fool_cuts\":%lld,\"K\":%d,\"inc_start\":%d,\"nodes\":%lld,\"skipped\":%lld,\"maps\":%d,\"min_bare_orbits\":%d,\"per_pieces\":[", (int)SWAP, SWAPCUTS.load(), (int)BRO, BROCUTS.load(), (int)LAG, LAGCALLS.load(), LAGCUTS.load(), (int)CROSS, CROSSENTRY.load(), CROSSBOUND.load(), (int)ROOM, ROOMCALLS.load(), ROOMCUTS.load(), ROOMOVER.load(), (int)FOOL, FOOLCUTS.load(), KC, inc0, S.nodes, SKIPPED.load(), NG, bestVal >= (1 << 30) ? -1 : bestVal);
        for (int u = 0; u <= KC; u++) printf(u ? ",%d" : "%d", gBest[u] >= (1 << 30) ? -1 : gBest[u]);
        printf("],\"best_set\":["); for (size_t a = 0; a < bestSet.size(); a++) printf(a ? ",%d" : "%d", bestSet[a]);
        printf("],\"cut_hist\":%s,\"secs\":%.1f}\n", cutHist().c_str(), now() - S.t0); fflush(stdout); debugReport();
    } else if (mode == "est") {
        // est K INC PROBES SEED [threads=N] [cores=FILE]   (v10: probes in parallel; probe p uses its own RNG from (SEED, p))
        KC = atoi(argv[3]); int inc = atoi(argv[4]), P = atoi(argv[5]); uint64_t seed = strtoull(argv[6], nullptr, 10);
        double t0 = now(); vector<double> ests(P), psecs(P); vector<long long> pnodes(P);
        if (CROSS) { State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;   // v9 2026-12-10: cross entry in est
            bool ok0 = expandMB(P0.R, P0.left, 0, s0, P0.chosen, inc, P0.H, ROOT); (void)ok0; crossinit(); }
        probePool(P, [&](int p) {
            mt19937_64 rng(probeSeed(seed, 0, p)); double tp = now(); long long nodes = 0;
            State st = fresh(); Pos q; q.H = HALL; q.R = R0; q.left = KC; q.bare = 0; double est = 1, prod = 1; CUR_RR = INT_MAX; int estd = 0; if (LAGWARM) warmReset();
            while (true) {
                nodes++; NodeOut o; INC = inc; CURD = estd++;   // reset each node: report() may lower INC when a probe meets a better cover
                if (!expandMB(q.R, q.left, q.bare, st, q.chosen, inc, q.H, o) || o.kids.empty()) break;
                // only the children that are nodes (not leaves) count as further nodes
                vector<int> live; for (int i = 0; i < (int)o.kids.size(); i++) { auto& k = o.kids[i];
                    if (!k.skip && (k.b >= 0 || (pc(k.cR) > 0 && q.left - k.sz > 0))) live.push_back(i); }
                if (live.empty()) break;
                prod *= live.size(); est += prod;
                int i = live[rng() % live.size()];
                if (CROSS && q.chosen.empty() && q.bare == 0 && q.left == KC) CUR_RR = o.kids[i].key;   // root child's rank
                for (int j = 0; j < i; j++) if (o.kids[j].b < 0) ban(st, o.kids[j].mem);
                q = child(q, o, o.kids[i], st);
            }
            ests[p] = est; pnodes[p] = nodes; psecs[p] = now() - tp; });
        double sum = 0, mx = 0, tsecs = 0; long long nodes = 0;
        for (int p = 0; p < P; p++) { sum += ests[p]; mx = max(mx, ests[p]); nodes += pnodes[p]; tsecs += psecs[p]; }
        sort(ests.begin(), ests.end());
        double mean = sum / P, spn = tsecs / max(1LL, nodes);   // spn: thread-seconds per node (= seconds per node on one core)
        printf("{\"mode\":\"est\",\"v\":10,\"cross\":%d,\"lag\":%d,\"log10_median\":%.2f,\"log10_p90\":%.2f,\"K\":%d,\"inc\":%d,\"probes\":%d,\"log10_mean_nodes\":%.2f,\"log10_max_probe\":%.2f,\"secs_per_node\":%.6f,\"est_hours_1core\":%.3f,\"threads\":%d,\"wall_secs\":%.1f}\n",
               (int)CROSS, (int)LAG, log10(ests[P / 2]), log10(ests[(P * 9) / 10]), KC, inc, P, log10(mean), log10(mx), spn, mean * spn / 3600, TT, now() - t0);
    } else if (mode == "export") {
        // v11 2026-12-10 (Probe C): export K INC PROBES SEED DEPTH OUTFILE [threads=N] [cores=FILE]   (needs rects=)
        // Each probe dives exactly as est does (same RNG per probe: probeSeed(SEED, 0, p)) until the node has DEPTH chosen
        // pieces below the root, then writes that node: "NODE c<p> <DEPTH> pm lm ..." (the branch's own pieces; the caller
        // adds the anchor) and a weight line "W c<p> <reached 0/1> <Knuth weight = product of live child counts on the way>".
        // mean over probes of (weight if reached) = estimated number of engine nodes at that depth.
        if (!RECTS) { fprintf(stderr, "export needs rects=PATH\n"); exit(1); }
        KC = atoi(argv[3]); int inc = atoi(argv[4]), P = atoi(argv[5]); uint64_t seed = strtoull(argv[6], nullptr, 10);
        int DEP = atoi(argv[7]); FILE* fo = fopen(argv[8], "w"); if (!fo) { fprintf(stderr, "no out file\n"); exit(1); }
        double t0 = now(); mutex fm; atomic<int> reached(0); vector<double> wts(P, 0.0);
        if (CROSS) { State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;
            bool ok0 = expandMB(P0.R, P0.left, 0, s0, P0.chosen, inc, P0.H, ROOT); (void)ok0; crossinit(); }
        probePool(P, [&](int p) {
            mt19937_64 rng(probeSeed(seed, 0, p));
            State st = fresh(); Pos q; q.H = HALL; q.R = R0; q.left = KC; q.bare = 0; double prod = 1; CUR_RR = INT_MAX; int estd = 0; if (LAGWARM) warmReset();
            bool ok = false;
            while (true) {
                if ((int)q.chosen.size() >= DEP) { ok = true; break; }
                NodeOut o; INC = inc; CURD = estd++;
                if (!expandMB(q.R, q.left, q.bare, st, q.chosen, inc, q.H, o) || o.kids.empty()) break;
                vector<int> live; for (int i = 0; i < (int)o.kids.size(); i++) { auto& k = o.kids[i];
                    if (!k.skip && (k.b >= 0 || (pc(k.cR) > 0 && q.left - k.sz > 0))) live.push_back(i); }
                if (live.empty()) break;
                prod *= live.size();
                int i = live[rng() % live.size()];
                if (CROSS && q.chosen.empty() && q.bare == 0 && q.left == KC) CUR_RR = o.kids[i].key;
                for (int j = 0; j < i; j++) if (o.kids[j].b < 0) ban(st, o.kids[j].mem);
                q = child(q, o, o.kids[i], st);
            }
            lock_guard<mutex> g(fm);
            if (ok) { reached++; wts[p] = prod; fprintf(fo, "NODE c%d %zu", p, q.chosen.size()); for (int k : q.chosen) fprintf(fo, " %u %u", RPM[k], RLM[k]); fprintf(fo, "\n"); }
            fprintf(fo, "W c%d %d %.6e\n", p, ok ? 1 : 0, ok ? prod : 0.0); });
        fclose(fo); double sum = 0; for (double w : wts) sum += w;
        printf("{\"mode\":\"export\",\"v\":11,\"K\":%d,\"depth\":%d,\"probes\":%d,\"reached\":%d,\"log10_nodes_at_depth\":%.2f,\"threads\":%d,\"wall_secs\":%.1f}\n",
               KC, DEP, P, reached.load(), sum > 0 ? log10(sum / P) : -1.0, TT, now() - t0);
    } else if (mode == "run") {
        // run K INC THREADS LOG [STOPFILE] [forcesplit]   (forcesplit: hand over work all the time; a test of the sharing)
        KC = atoi(argv[3]); INC0 = atoi(argv[4]); TT = atoi(argv[5]); string logp = argv[6];
        for (int a = 7; a < argc; a++) { if (!strcmp(argv[a], "forcesplit")) FORCESPLIT = true;
            else if (!strncmp(argv[a], "cores=", 6)) CORESF = argv[a] + 6; else STOPP = argv[a]; }
        readcores();
        low_priority(); INC = INC0;
        readLog(logp);
        string nmp = logp + ".nearmiss";
        { FILE* f = fopen(nmp.c_str(), "r"); char line[1 << 16];          // resume: incumbent and per-piece bests
          if (f) { while (fgets(line, sizeof line, f)) { int k, u, r; if (sscanf(line, "{\"K\":%d,\"pieces\":%d,\"bare_orbits\":%d", &k, &u, &r) == 3 && k == KC && u < 64) {
                gBest[u] = min(gBest[u], r); if (r < INC) INC = r; if (r < bestVal) bestVal = r; } }
            fclose(f); } }
        NMF = fopen(nmp.c_str(), "a"); LG = fopen(logp.c_str(), "a"); double t0 = now();
        {   // provenance (code hash + cuts + arguments), one line per start, to LOG.prov and the progress stream
            time_t tt = time(nullptr); char ts[32]; strftime(ts, sizeof ts, "%Y-%m-%d %H:%M:%S", localtime(&tt));
            char pl[2048]; snprintf(pl, sizeof pl, "{\"start\":\"%s\",\"code_sha256_16\":\"%s\",\"cuts\":{\"cross\":%d,\"cross_bound\":%d,\"bro\":%d,\"swap\":%d,\"lag\":%d,\"lagfast\":%d,\"lag_iters\":%d,\"lag_minleft\":%d,\"room\":%d,\"fool\":%d,\"cutlog\":%d},\"threads\":%d,\"args\":\"%s\"}",
                ts, CODEHASH, (int)CROSS, (int)(CROSS && CROSSB), (int)BRO, (int)SWAP, (int)LAG, (int)LAGFAST, LAGIT, LAGMINLEFT, (int)ROOM, (int)FOOL, (int)CUTLOG, TT, ARGLINE.c_str());
            FILE* pf = fopen((logp + ".prov").c_str(), "a"); if (pf) { fprintf(pf, "%s\n", pl); fclose(pf); }
            fprintf(stderr, "PROVENANCE %s\n", pl); fflush(stderr); }
        if (CUTLOG) CUTF = fopen((logp + ".cuts").c_str(), "a");
        State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;
        bool ok = expandMB(P0.R, P0.left, 0, s0, P0.chosen, INC0, P0.H, ROOT); NROOT = ok ? ROOT.kids.size() : 0;
        if (CROSS) crossinit();
        for (int i = 0; i < NROOT; i++) if (DONE.count({i, -2})) ROOTSDONE++;
        MEMPRINT("base", "");
        atomic<bool> fin(false);
        thread rep([&] { double last = now(), lastc = now(), lastcut = now(); while (!fin) { this_thread::sleep_for(chrono::milliseconds(500));
            logFlush();
            if (now() - lastc >= 5) { lastc = now(); readcores(); QCV.notify_all(); }
            if (CUTF && now() - lastcut >= 600) { lastcut = now(); cutFlush("periodic"); }
            if (now() - last >= 60) { last = now(); int q, idl; { lock_guard<mutex> g(QM); q = QQ.size(); idl = IDLEN; }
                { char mq[64]; snprintf(mq, sizeof mq, "queue=%d", q); MEMPRINT("periodic", mq); }
                if (PACKN.load()) fprintf(stderr, "  tasks packed %lld, avg bytes %.0f (%.1f KB per waiting task, was ~90 KB)\n", PACKN.load(), (double)PACKB.load() / PACKN.load(), (double)PACKB.load() / PACKN.load() / 1024);
                fprintf(stderr, "  minbare2 K=%d: root children handed out %d of %d, fully done %d (the rest are split between threads), shared tasks waiting %d, idle threads %d of %d, cores allowed %d, tasks shared so far %lld, nodes %lld, best %d bare orbits (%d zeros), %.0f s\n",
                        KC, min(NEXTROOT.load(), NROOT), NROOT, ROOTSDONE.load(), q, idl, TT, min(ALLOWED.load(), TT), DONATED.load(), NODES_ALL.load(), INC.load(), INC.load(), now() - t0); fflush(stderr); } } });
        vector<thread> th; for (int t = 0; t < TT; t++) th.emplace_back(workerMain, t); for (auto& t : th) t.join();
        fin = true; rep.join();
        { char mq[64]; snprintf(mq, sizeof mq, "queue=%d", (int)QQ.size()); MEMPRINT("end", mq); }
        debugReport(); fprintf(stderr, "FLOOR floor=%d node_cuts=%lld child_cuts=%lld leaf1=%lld | LAG warm=%d step=%d short_list_rebuilds=%lld lagcheck_values=%lld\n", FLOOR, FLOORCUTS.load(), FLOORKIDS.load(), LEAF1.load(), (int)LAGWARM, WARMSTEP, LAGREBUILD.load(), LAGCHK.load());
        if (!BOUNDSF.empty()) fprintf(stderr, "BOUNDS file=%s anchor=%d closed_a_mask=%x cuts=%lld scans=%lld anchor_area_pieces=%d contradictions=%lld\n", BOUNDSF.c_str(), ANCHORA, BMASK.load(), BOUNDCUTS.load(), BOUNDSCAN.load(), (int)CAPIDX.size(), BOUNDBAD.load());
        if (CUTF) { cutFlush(STOPF ? "stopped" : "done"); fclose(CUTF); CUTF = nullptr; }
        fclose(LG); fclose(NMF);
        printf("{\"K\":%d,\"mode\":\"minbare2 run\",\"status\":\"%s\",\"inc_start\":%d,\"best_bare_orbits\":%d,\"root_children\":%d,\"new_log_lines\":%lld,\"tasks_shared\":%lld,\"yields\":%lld,\"swap\":%d,\"swap_cuts\":%lld,\"bro\":%d,\"bro_cuts\":%lld,\"lag\":%d,\"lag_calls\":%lld,\"lag_cuts\":%lld,\"cross\":%d,\"cross_entry\":%lld,\"cross_bound\":%lld,\"room\":%d,\"room_calls\":%lld,\"room_cuts\":%lld,\"room_over\":%lld,\"new_nodes\":%lld,\"cut_hist\":%s,\"secs\":%.1f}\n",
               KC, STOPF ? "STOPPED (resume with the same command)" : "ALL UNITS DONE", INC0, INC.load(), NROOT, UNEW.load(), DONATED.load(), YIELDS.load(), (int)SWAP, SWAPCUTS.load(), (int)BRO, BROCUTS.load(), (int)LAG, LAGCALLS.load(), LAGCUTS.load(), (int)CROSS, CROSSENTRY.load(), CROSSBOUND.load(), (int)ROOM, ROOMCALLS.load(), ROOMCUTS.load(), ROOMOVER.load(), NODES_ALL.load(), cutHist().c_str(), now() - t0);
    } else if (mode == "compact") {
        // compact K INC0 INC LOG OUT THREADS [cores=FILE] [sym= cross]   (v9, 2026-12-09): rewrites a run log with the
        // same meaning and fewer lines. It walks only the logged part of the tree (nodes that have a logged descendant),
        // expanding each node exactly as the run does (same keys, same cuts), and marks a node done when EVERY child is
        // done: logged, or with no work (symmetry skip, leaf, pruned at INC, node cut), or itself proven done by the walk.
        // Only the highest done nodes are written. Nothing is guessed: a child that is neither logged nor has a logged
        // descendant counts as open. Multithreaded: the subtrees at depth PD are walked in parallel (cores file obeyed
        // between subtrees), the levels above them twice (collect, then combine) in one thread.
        double tread = now(); KC = atoi(argv[3]); INC0 = atoi(argv[4]); INC = atoi(argv[5]); readLog(argv[6]); string outp = argv[7]; TT = max(1, atoi(argv[8]));
        for (int a = 9; a < argc; a++) if (!strncmp(argv[a], "cores=", 6)) CORESF = argv[a] + 6;
        readcores(); low_priority();
        const int PD = getenv("COMPACT_PD") ? atoi(getenv("COMPACT_PD")) : 6;   // depth of the parallel subtrees (path length)
        unordered_set<string> PREF; PREF.reserve(DONEP.size());
        for (auto& sp : DONEP) for (size_t c = 0; c < sp.size(); c++) if (sp[c] == ',') PREF.insert(sp.substr(0, c));
        for (auto& pr : DONE) PREF.insert(to_string(pr.first));
        fprintf(stderr, "compact: %zu deep paths, %zu old lines, %zu prefixes, %d threads, log read in %.0f s\n", DONEP.size(), DONE.size(), PREF.size(), TT, now() - tread);
        State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;
        bool ok = expandMB(P0.R, P0.left, 0, s0, P0.chosen, INC0, P0.H, ROOT); NROOT = ok ? ROOT.kids.size() : 0;
        if (CROSS) crossinit();
        atomic<long long> walked(0), newDone(0); double t0 = now();
        auto emit = [&](string& out, const vector<int>& pre, const vector<int>& keys) {   // done children of the node at pre
            if (keys.empty()) return; char buf[256];
            if (pre.size() <= 1) { for (int x : keys) {
                    if (pre.empty()) snprintf(buf, sizeof buf, "{\"K\":%d,\"i\":%d,\"j\":-2,\"nodes\":0,\"secs\":0,\"inc\":%d,\"covers\":[],\"compacted\":1}\n", KC, x, INC.load());
                    else snprintf(buf, sizeof buf, "{\"K\":%d,\"i\":%d,\"j\":%d,\"nodes\":0,\"secs\":0,\"inc\":%d,\"covers\":[],\"compacted\":1}\n", KC, pre[0], x, INC.load());
                    out += buf; } return; }
            string ks; for (int x : keys) { if (!ks.empty()) ks += ','; ks += to_string(x); }
            out += "{\"K\":" + to_string(KC) + ",\"pre\":[" + pkey(pre) + "],\"kids\":[" + ks + "],\"nodes\":0,\"inc\":" + to_string(INC.load()) + ",\"compacted\":1}\n"; };
        // the parallel jobs: a subtree root at depth PD with its exact state
        struct Job { Bits R; int left, bare; Task tk; vector<int> chosen, H, path; int rr; bool res = false; string out; };
        vector<Job> jobs; unordered_map<string, int> jobAt; int phase = 0;   // 0: collect, 2: walk the jobs in parallel, 1: combine
        // returns true when the node is done; otherwise appends the done parts below it to out
        function<bool(const Bits&, int, int, State&, vector<int>&, const vector<int>&, vector<int>&, string&)> walk =
            [&](const Bits& R, int left, int bare, State& st, vector<int>& chosen, const vector<int>& H, vector<int>& path, string& out) -> bool {
            int d = path.size();
            if (d == PD) {
                if (phase == 0 && TT > 1) { Job j; j.R = R; j.left = left; j.bare = bare; j.tk.st = st; j.tk.pack(); j.chosen = chosen; j.H = H; j.path = path; j.rr = CUR_RR;
                    jobAt[pkey(path)] = jobs.size(); jobs.push_back(move(j)); return false; }
                if (phase == 1) { auto it = jobAt.find(pkey(path)); if (it != jobAt.end()) { Job& j = jobs[it->second]; if (!j.res) out += j.out; return j.res; } }
            }
            long long w = ++walked; if ((w & 262143) == 0) fprintf(stderr, "  compact: %lld nodes walked, %.0f s\n", w, now() - t0);
            NodeOut o;
            if (!expandMB(R, left, bare, st, chosen, d <= 1 ? INC0 : INC.load(), H, o)) return true;
            bool all = true; vector<int> doneKeys; string sub;
            for (int x = 0; x < (int)o.kids.size(); x++) {
                const Kid& k = o.kids[x]; int key = d <= 1 ? x : k.key;
                path.push_back(key); bool gone = isDone(path);
                if (k.b < 0) {
                    int cb = pc(k.cR);
                    if (k.skip) {}
                    else if (gone) doneKeys.push_back(key);
                    else if (cb == 0 || left - k.sz == 0) {}
                    else if (!(o.bn < INC.load())) {}
                    else if (PREF.count(pkey(path))) {
                        State save = st; chosen.push_back(k.rep);
                        bool r = walk(k.cR, left - k.sz, o.bn, st, chosen, k.H, path, sub);
                        chosen.pop_back(); st = save;
                        if (r) { doneKeys.push_back(key); newDone++; } else all = false;
                    } else all = false;
                    ban(st, k.mem);
                } else {
                    if (gone) doneKeys.push_back(key);
                    else if (!(o.bn + 1 < INC.load())) {}
                    else if (PREF.count(pkey(path))) {
                        State save = st; banAllOf(st, k.b);
                        bool r = walk(k.cR, left, o.bn + 1, st, chosen, k.H, path, sub); st = save;
                        if (r) { doneKeys.push_back(key); newDone++; } else all = false;
                    } else all = false;
                }
                path.pop_back();
            }
            if (all) return true;
            out += sub; emit(out, path, doneKeys);
            return false;
        };
        // the root children to walk: not done, with some logged part
        vector<int> todo; string outAll; long long rootsDone = 0;
        for (int i = 0; i < NROOT; i++) {
            if (DONE.count({i, -2})) { emit(outAll, {}, {i}); rootsDone++; continue; }
            if (PREF.count(to_string(i)) && !ROOT.kids[i].skip) todo.push_back(i);
        }
        auto walkRoot = [&](int i, string& out) -> bool {
            const Kid& c = ROOT.kids[i]; if (CROSS) CUR_RR = c.key;
            State st = fresh(); for (int a = 0; a < i; a++) if (ROOT.kids[a].b < 0) ban(st, ROOT.kids[a].mem);
            Pos q = child(P0, ROOT, c, st); vector<int> path = {i};
            return walk(q.R, q.left, q.bare, st, q.chosen, q.H, path, out); };
        // phase 0: collect the depth-PD jobs (one thread, the levels above PD only)
        if (TT > 1) { phase = 0; for (int i : todo) { string junk; walkRoot(i, junk); } }
        phase = 2;   // a job's own root is at depth PD: walk it, do not collect it again (bug found 2026-12-09)
        newDone = 0; fprintf(stderr, "compact: %zu parallel subtrees at depth %d, %.0f s\n", jobs.size(), PD, now() - t0);
        {   // run the jobs: biggest first is unknown, so in order; each thread takes the next job; cores file obeyed
            atomic<size_t> nx(0), fin(0); vector<thread> th;
            for (int t = 0; t < TT; t++) th.emplace_back([&, t] {
                while (true) {
                    while (t >= ALLOWED.load()) { this_thread::sleep_for(chrono::seconds(2)); }
                    size_t j = nx++; if (j >= jobs.size()) break;
                    Job& J = jobs[j]; CUR_RR = J.rr; vector<int> ch = J.chosen, path = J.path; J.tk.unpack(); State st = move(J.tk.st);
                    J.res = walk(J.R, J.left, J.bare, st, ch, J.H, path, J.out);
                    size_t f2 = ++fin; if (f2 % 1000 == 0) fprintf(stderr, "  compact: %zu of %zu subtrees, %.0f s\n", f2, jobs.size(), now() - t0);
                } });
            thread cr([&] { while (fin.load() < jobs.size()) { this_thread::sleep_for(chrono::seconds(5)); readcores(); } });
            for (auto& x : th) x.join(); cr.join();
        }
        phase = 1;
        for (int i : todo) {
            string out; bool r = walkRoot(i, out);
            if (r) { emit(outAll, {}, {i}); rootsDone++; newDone++; } else outAll += out;
            fprintf(stderr, "  compact: root child %d %s\n", i, r ? "DONE (all its parts finished)" : "open");
        }
        FILE* of = fopen(outp.c_str(), "w"); fwrite(outAll.data(), 1, outAll.size(), of); fclose(of);
        long long outLines = count(outAll.begin(), outAll.end(), '\n');
        printf("{\"mode\":\"compact\",\"in_deep_paths\":%zu,\"in_old_lines\":%zu,\"out_lines\":%lld,\"out_bytes\":%zu,\"nodes_walked\":%lld,\"parallel_subtrees\":%zu,\"newly_done\":%lld,\"root_children_done\":%lld,\"inc\":%d,\"threads\":%d,\"secs\":%.1f}\n",
               DONEP.size(), DONE.size(), outLines, outAll.size(), walked.load(), jobs.size(), newDone.load(), rootsDone, INC.load(), TT, now() - t0);
    } else if (mode == "estopen") {
        // estopen K INC0 INC LOG PROBES SEED i1,i2,...  (2026-12-08): Knuth estimate of the work LEFT in root children
        // i1, i2, ...: each open part (i, x) is rebuilt exactly as the run sees it, logged-done subtrees count 0, and
        // the run's cuts apply (INC, sym=, cross). Prints per part: log10 of the mean / median / max probe estimate.
        KC = atoi(argv[3]); INC0 = atoi(argv[4]); INC = atoi(argv[5]); readLog(argv[6]);
        int P = atoi(argv[7]); uint64_t seed = strtoull(argv[8], nullptr, 10); vector<int> ids = parse_list(argv[9]);   // v10: probe p of part (i, x) seeds from (SEED, i*100000+x, p)
        State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;
        bool ok = expandMB(P0.R, P0.left, 0, s0, P0.chosen, INC0, P0.H, ROOT); NROOT = ok ? ROOT.kids.size() : 0;
        if (CROSS) crossinit();
        for (int i : ids) {
            if (CROSS) CUR_RR = ROOT.kids[i].key;
            State st1 = fresh(); for (int a = 0; a < i; a++) if (ROOT.kids[a].b < 0) ban(st1, ROOT.kids[a].mem);
            Pos q1 = child(P0, ROOT, ROOT.kids[i], st1);
            NodeOut o1; if (!expandMB(q1.R, q1.left, q1.bare, st1, q1.chosen, INC0, q1.H, o1)) { printf("{\"i\":%d,\"note\":\"node cut\"}\n", i); continue; }
            for (int x = 0; x < (int)o1.kids.size(); x++) {
                const Kid& k = o1.kids[x];
                if (k.skip || DONE.count({i, x})) continue;
                if (k.b < 0 && (pc(k.cR) == 0 || q1.left - k.sz == 0)) continue;
                State stx = st1; for (int a = 0; a < x; a++) if (o1.kids[a].b < 0) ban(stx, o1.kids[a].mem);
                Pos qx = child(q1, o1, k, stx);
                vector<double> ests(P); double sum = 0; double t0 = now();
                probePool(P, [&](int p) {
                    mt19937_64 rng(probeSeed(seed, (uint64_t)i * 100000 + x, p)); CUR_RR = CROSS ? ROOT.kids[i].key : INT_MAX;
                    State st = stx; Pos q = qx; vector<int> path = {i, x}; double est = 1, prod = 1;
                    broClear(); if (o1.keyOf) { BroCon bc; bc.kof = o1.keyOf; bc.H = make_shared<vector<int>>(q1.H); bc.j = k.key; broPush(bc); }
                    SWS.clear();
                    if (SWAP && ROOT.kids[i].b >= 0 && ROOT.swapT) { SwapCon sw; sw.tr = ROOT.swapT; sw.R = ROOT.Rn; sw.chosenLen = 0; SWS.push_back(sw); }
                    if (SWAP && k.b >= 0 && o1.swapT) { SwapCon sw; sw.tr = o1.swapT; sw.R = o1.Rn; sw.chosenLen = q1.chosen.size(); SWS.push_back(sw); }
                    while (true) {
                        NodeOut o; int d = path.size();
                        if (!expandMB(q.R, q.left, q.bare, st, q.chosen, d <= 1 ? INC0 : INC.load(), q.H, o) || o.kids.empty()) break;
                        vector<int> live;
                        for (int c = 0; c < (int)o.kids.size(); c++) { const Kid& kk = o.kids[c];
                            if (kk.skip) continue;
                            if (kk.b < 0 && (pc(kk.cR) == 0 || q.left - kk.sz == 0)) continue;
                            if (kk.b < 0 && !(o.bn < INC.load())) continue;
                            if (kk.b >= 0 && !(o.bn + 1 < INC.load())) continue;
                            vector<int> p2 = path; p2.push_back(d <= 1 ? c : kk.key); if (isDone(p2)) continue;
                            live.push_back(c); }
                        if (live.empty()) break;
                        prod *= live.size(); est += prod;
                        int c = live[rng() % live.size()];
                        if (o.keyOf) { BroCon bc; bc.kof = o.keyOf; bc.H = make_shared<vector<int>>(q.H); bc.j = o.kids[c].key; broPush(bc); }
                        if (SWAP && o.kids[c].b >= 0 && o.swapT) { SwapCon sw; sw.tr = o.swapT; sw.R = o.Rn; sw.chosenLen = q.chosen.size(); SWS.push_back(sw); }
                        for (int j = 0; j < c; j++) if (o.kids[j].b < 0) ban(st, o.kids[j].mem);
                        path.push_back(d <= 1 ? c : o.kids[c].key);
                        q = child(q, o, o.kids[c], st);
                    }
                    ests[p] = est; });
                for (double e : ests) sum += e;
                sort(ests.begin(), ests.end());
                printf("{\"i\":%d,\"part\":%d,\"kind\":\"%s\",\"probes\":%d,\"log10_mean_nodes_left\":%.2f,\"log10_median\":%.2f,\"log10_p90\":%.2f,\"log10_max\":%.2f,\"probe_secs\":%.1f}\n",
                       i, x, k.b >= 0 ? "stays-bare" : "piece", P, log10(sum / P), log10(ests[P / 2]), log10(ests[(P * 9) / 10]), log10(ests.back()), now() - t0);
                fflush(stdout);
            }
        }
    } else if (mode == "bench") {
        // bench K INC0 INC LOG ROOTI DEPTH SAMPLES SEED CAPSECS VARIANT   (2026-12-08, rule efficacy; needs sym= and cross)
        // Draws SAMPLES random open nodes at path length DEPTH under root child ROOTI (descent with the knapsack bound
        // only, so every variant gets the SAME nodes for the same SEED), then solves each completely at target INC with
        // VARIANT = none | cross | lag | crosslag, capped at CAPSECS each. One line per sample, a summary at the end.
        KC = atoi(argv[3]); INC0 = atoi(argv[4]); INC = atoi(argv[5]); readLog(argv[6]);
        int ri = atoi(argv[7]), DEP = atoi(argv[8]), NS = atoi(argv[9]); mt19937_64 rng(atoll(argv[10])); double cap = atof(argv[11]);
        string var = argv[12]; if (!strncmp(var.c_str(), "variant=", 8)) var = var.substr(8);
        bool vCross = var == "cross" || var == "crosslag", vLag = var == "lag" || var == "crosslag";
        if (!CROSS) { fprintf(stderr, "bench needs sym= and the word cross (for the setup)\n"); exit(1); }
        State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;
        bool ok = expandMB(P0.R, P0.left, 0, s0, P0.chosen, INC0, P0.H, ROOT); NROOT = ok ? ROOT.kids.size() : 0;
        crossinit();
        int fixInc = INC.load();
        State st1 = fresh(); for (int a = 0; a < ri; a++) if (ROOT.kids[a].b < 0) ban(st1, ROOT.kids[a].mem);
        Pos q1 = child(P0, ROOT, ROOT.kids[ri], st1);
        // v10: phase 1 draws all samples in this thread (descent with the knapsack bound only; CROSS / LAG off), phase 2
        // solves them in parallel with the variant's flags fixed. Before, the two phases alternated per sample and flipped
        // the shared CROSS / LAG flags, so the solves could not run in parallel. Same samples as before for the same SEED.
        struct Smp { State st; Pos q; vector<int> path; double prod; int idx; };
        vector<Smp> smp; smp.reserve(NS);
        double tot = 0, totc = 0, wsecs = 0, wnodes = 0; long long totn = 0; int got = 0, tries = 0, capped = 0;
        while (got < NS && tries < NS * 200) {
            tries++;
            CROSS = false; LAG = false; CUR_RR = INT_MAX; BROCHK = false; broClear();
            State st = st1; Pos q = q1; vector<int> path = {ri}; bool okd = true; double prod = 1;   // prod: Knuth weight
            while ((int)path.size() < DEP) {
                NodeOut o; int d = path.size();
                if (!expandMB(q.R, q.left, q.bare, st, q.chosen, d <= 1 ? INC0 : fixInc, q.H, o) || o.kids.empty()) { okd = false; break; }
                vector<int> live;
                for (int c = 0; c < (int)o.kids.size(); c++) { const Kid& kk = o.kids[c];
                    if (kk.skip) continue;
                    if (kk.b < 0 && (pc(kk.cR) == 0 || q.left - kk.sz == 0)) continue;
                    if (kk.b < 0 && !(o.bn < fixInc)) continue;
                    if (kk.b >= 0 && !(o.bn + 1 < fixInc)) continue;
                    live.push_back(c); }
                if (live.empty()) { okd = false; break; }
                int c = live[rng() % live.size()]; prod *= live.size();
                if (o.keyOf) { BroCon bc; bc.kof = o.keyOf; bc.H = make_shared<vector<int>>(q.H); bc.j = o.kids[c].key; broPush(bc); }
                for (int j = 0; j < c; j++) if (o.kids[j].b < 0) ban(st, o.kids[j].mem);
                path.push_back(d <= 1 ? c : o.kids[c].key);
                q = child(q, o, o.kids[c], st);
            }
            BROCHK = true;
            if (!okd) continue;
            got++; smp.push_back(Smp{st, q, path, prod, got});
        }
        // phase 2: solve every sample, in parallel (the bro stack is per thread and starts empty, as before)
        CROSS = vCross; LAG = vLag; BROCHK = true;
        long long lc0 = LAGCUTS.load(), ce0 = CROSSENTRY.load(); double tw0 = now(); mutex pm;
        probePool((int)smp.size(), [&](int s) {
            Smp& X = smp[s]; CUR_RR = CROSS ? ROOT.kids[ri].key : INT_MAX; broClear();
            MB S; S.st = X.st; S.fix = fixInc; S.top = false; S.t0 = now(); S.limit = cap; vector<int> ch = X.q.chosen; bool cp = false;
            double t1 = now(); try { S.rec(X.q.R, X.q.left, X.q.bare, ch, X.q.H); } catch (int e) { if (e == 1) cp = true; else throw; }
            double dt = now() - t1;
            lock_guard<mutex> g(pm);
            tot += dt; totn += S.nodes; if (cp) capped++; else totc += dt; wsecs += X.prod * dt; wnodes += X.prod * (double)S.nodes;
            printf("{\"variant\":\"%s\",\"sample\":%d,\"weight\":%.4g,\"path\":[%s],\"left\":%d,\"nodes\":%lld,\"secs\":%.3f,\"capped\":%d}\n",
                   var.c_str(), X.idx, X.prod, pkey(X.path).c_str(), X.q.left, S.nodes, dt, (int)cp); fflush(stdout); });
        printf("{\"variant\":\"%s\",\"summary\":1,\"v\":10,\"samples\":%d,\"tries\":%d,\"capped\":%d,\"total_secs\":%.1f,\"total_nodes\":%lld,\"weighted_secs_per_try\":%.4g,\"weighted_nodes_per_try\":%.4g,\"lag_cuts\":%lld,\"cross_entry\":%lld,\"min_bare_seen\":%d,\"threads\":%d,\"wall_secs\":%.1f}\n",
               var.c_str(), got, tries, capped, tot, totn, wsecs / tries, wnodes / tries, LAGCUTS.load() - lc0, CROSSENTRY.load() - ce0, bestVal >= (1 << 30) ? -1 : bestVal, TT, now() - tw0);
        debugReport();
    } else if (mode == "info") {
        // info K INC i1,i2,...: what these root children are (no search)
        KC = atoi(argv[3]); INC0 = atoi(argv[4]); vector<int> ids = parse_list(argv[5]);
        State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;
        bool ok = expandMB(P0.R, P0.left, 0, s0, P0.chosen, INC0, P0.H, ROOT); NROOT = ok ? ROOT.kids.size() : 0;
        int nb = 0; for (auto& k : ROOT.kids) nb += (k.b < 0);
        printf("root: %d children (%d piece groups + %s), root zero orbit b = %d\n", NROOT, nb, NROOT > nb ? "1 stays-bare" : "no stays-bare", ROOT.kids.back().b >= 0 ? ROOT.kids.back().b : -1);
        for (int i : ids) {
            const Kid& c = ROOT.kids[i]; State st = fresh(); int banned = 0;
            for (int a2 = 0; a2 < i; a2++) if (ROOT.kids[a2].b < 0) ban(st, ROOT.kids[a2].mem);
            for (int k = 0; k < N; k++) banned += st.banned[k];
            Pos q = child(P0, ROOT, c, st); int live = 0; for (int k = 0; k < N; k++) live += !st.banned[k];
            int bare0 = 0; for (int z = 0; z < NZ; z++) if ((q.R.w[z / 64] >> (z % 64) & 1) && st.cnt[z] == 0) bare0++;
            vector<long long> best; bestcov(q.R, q.left, st, best);
            printf("child %d: %s, orbit size %d, pieces left %d, zero orbits uncovered %d (already forced bare %d), maps fixing it %zu, orbits banned %d, live %d, bound: can cover at most %lld more -> bound %lld bare orbits (cut at 14)\n",
                   i, c.b >= 0 ? "STAYS-BARE child" : "piece group", c.sz, q.left, pc(q.R), bare0, q.H.size(), banned, live, best[q.left], (long long)q.bare + bare0 + max(0LL, (long long)pc(q.R) - bare0 - best[q.left]));
        }
    } else if (mode == "remain") {
        // remain K INC LOG: which root children a run log has not finished (no search): [i, parts logged done, parts in all, parts skipped by symmetry]
        KC = atoi(argv[3]); INC0 = atoi(argv[4]); readLog(argv[5]);
        State s0 = fresh(); P0.H = HALL; P0.R = R0; P0.left = KC; P0.bare = 0;
        bool ok = expandMB(P0.R, P0.left, 0, s0, P0.chosen, INC0, P0.H, ROOT); NROOT = ok ? ROOT.kids.size() : 0;
        int nd = 0; printf("{\"K\":%d,\"root_children\":%d,\"open\":[", KC, NROOT);
        for (int i = 0; i < NROOT; i++) if (!DONE.count({i, -2})) { int u = 0; for (auto& pr : DONE) if (pr.first == i) u++;
            // the root child's own children (same expansion as the run): total parts, skipped by symmetry
            State st = fresh(); for (int a2 = 0; a2 < i; a2++) if (ROOT.kids[a2].b < 0) ban(st, ROOT.kids[a2].mem);
            const Kid& c = ROOT.kids[i]; Pos q = child(P0, ROOT, c, st); NodeOut o; int tot = -1, sk = 0;
            if (expandMB(q.R, q.left, q.bare, st, q.chosen, INC0, q.H, o)) { tot = o.kids.size(); for (auto& k : o.kids) sk += k.skip; }
            printf(nd ? ",[%d,%d,%d,%d]" : "[%d,%d,%d,%d]", i, u, tot, sk); nd++; }
        printf("],\"open_count\":%d,\"deep_paths_done\":%zu}\n", nd, DONEP.size());
    }
    return 0;
}
