// q4cover: is there a cover of the 240 zeros of the AG(2,4) non-incidence matrix by K maximal all-zero rectangles?
// Exact depth-first search (Piraco01 with Claude, 2026-12-12).
//   * Rectangles: all 6294 maximal ones (any cover can be enlarged to maximal rectangles), from q4rects.txt.
//   * Node: uncovered set U, r rectangles left. gain(R) = |R ∩ U|. Prune if the r largest gains sum to < |U|.
//     A rectangle used now needs gain >= |U| - (sum of the r-1 largest gains) ("threshold").
//   * Branch on the uncovered zero with the fewest rectangles above the threshold, over those rectangles by gain.
//     Sibling rule (option forbid=1): inside the k-th branch, the rectangles of branches 1..k-1 are banned, since
//     every cover using one of them was searched in its own branch. forbid=0 switches this off (cross-check).
//   * Threads: the root's branches are tasks (each with its own ban list); the live cores file says how many
//     workers may run; a worker above that number waits. Progress and the result go to OUT.
// usage: q4cover RECTS K CORESFILE OUT [forbid=1|0] [order=0|1] [root=FILE]
//   v2 root=FILE: the root branches are one rectangle per orbit of the stabiliser of zero 0 (file from q4sym.py:
//   count, then per orbit: representative, size, members); branch k bans the whole orbits of branches 1..k-1
//   (a cover using an image of an earlier representative maps onto one found in that branch).
//   order=1 picks the zero with the MOST candidates instead (a different search tree, for a cross-check).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <string>
#include <atomic>
#include <thread>
#include <mutex>
#include <chrono>
#include <algorithm>
using namespace std;
typedef unsigned long long u64;
static const int NZ = 240, W = 4;
struct BS { u64 w[W]; };
static int N, K, FORBID = 1, ORDER = 0;
static vector<BS> R;                 // rectangle zero sets
static vector<vector<int>> RZ;       // zeros of each rectangle
static vector<vector<int>> ZR;       // rectangles containing each zero
static string CORESF, OUTF, ROOTF;
static atomic<long long> NODES{0}; static atomic<int> FOUND{0}; static atomic<int> NEXT{0}, DONE{0};
static mutex MX; static vector<int> SOL;
static vector<long long> DEPTHN(32, 0); static mutex DMX;

static inline int pc(const BS& a) { int s = 0; for (int i = 0; i < W; i++) s += __builtin_popcountll(a.w[i]); return s; }
static inline int pcand(const BS& a, const BS& b) { int s = 0; for (int i = 0; i < W; i++) s += __builtin_popcountll(a.w[i] & b.w[i]); return s; }
static inline bool has(const BS& a, int z) { return a.w[z >> 6] >> (z & 63) & 1; }

static int readCores() { FILE* f = fopen(CORESF.c_str(), "r"); int c = 1; if (f) { if (fscanf(f, "%d", &c) != 1) c = 1; fclose(f); } return max(1, c); }

struct Ctx { vector<char> ban; vector<int> gain; vector<int> cnt; vector<int> path; long long nodes = 0; long long dn[32] = {0}; };

// returns true if a cover is found below
static bool dfs(Ctx& C, const BS& U, int r, int depth) {
    C.nodes++; C.dn[depth]++;
    if ((C.nodes & 0xFFFF) == 0) { NODES += 0x10000; if (FOUND.load()) return false; }
    int u = pc(U);
    if (u == 0) return true;
    if (r == 0) return false;
    // gains and the r largest
    static thread_local vector<int> top; top.assign(r, 0);
    for (int i = 0; i < N; i++) {
        if (C.ban[i]) { C.gain[i] = 0; continue; }
        int g = pcand(R[i], U); C.gain[i] = g;
        if (g > top[r - 1]) { int k = r - 1; while (k > 0 && top[k - 1] < g) { top[k] = top[k - 1]; k--; } top[k] = g; }
    }
    int sr = 0; for (int k = 0; k < r; k++) sr += top[k];
    if (sr < u) return false;
    int th = u - (sr - top[r - 1]);          // gain needed by a rectangle used now
    if (th < 1) th = 1;
    // zero with the fewest candidates
    int best = -1, bc = ORDER ? -1 : (1 << 30);
    for (int z = 0; z < NZ; z++) {
        if (!has(U, z)) continue;
        int c = 0; for (int i : ZR[z]) if (!C.ban[i] && C.gain[i] >= th) c++;
        if (ORDER ? c > bc : c < bc) { bc = c; best = z; if (!ORDER && c == 0) return false; }
    }
    if (best < 0 || bc == 0) return false;
    vector<pair<int,int>> cand; cand.reserve(bc);
    for (int i : ZR[best]) if (!C.ban[i] && C.gain[i] >= th) cand.push_back({-C.gain[i], i});
    sort(cand.begin(), cand.end());
    vector<int> banned;
    for (auto& pr : cand) {
        int i = pr.second;
        BS V; for (int w = 0; w < W; w++) V.w[w] = U.w[w] & ~R[i].w[w];
        C.path.push_back(i);
        if (dfs(C, V, r - 1, depth + 1)) return true;
        C.path.pop_back();
        if (FORBID) { C.ban[i] = 1; banned.push_back(i); }
        if (FOUND.load()) break;
    }
    for (int i : banned) C.ban[i] = 0;
    return false;
}

int main(int argc, char** argv) {
    if (argc < 5) { fprintf(stderr, "usage: q4cover RECTS K CORESFILE OUT [forbid=1|0] [order=0|1]\n"); return 1; }
    for (int a = 5; a < argc; a++) { if (!strncmp(argv[a], "forbid=", 7)) FORBID = atoi(argv[a] + 7); if (!strncmp(argv[a], "order=", 6)) ORDER = atoi(argv[a] + 6); if (!strncmp(argv[a], "root=", 5)) ROOTF = argv[a] + 5; }
    FILE* f = fopen(argv[1], "r"); if (!f) { fprintf(stderr, "no rects\n"); return 1; }
    int nz; if (fscanf(f, "%d %d", &nz, &N) != 2 || nz != NZ) { fprintf(stderr, "bad header\n"); return 1; }
    char line[4096]; if (!fgets(line, sizeof line, f)) return 1;
    R.assign(N, BS{{0, 0, 0, 0}}); RZ.assign(N, {}); ZR.assign(NZ, {});
    for (int i = 0; i < N; i++) {
        if (!fgets(line, sizeof line, f)) { fprintf(stderr, "short file\n"); return 1; }
        char* p = line; char* e;
        while (true) { long z = strtol(p, &e, 10); if (e == p) break; p = e; R[i].w[z >> 6] |= 1ULL << (z & 63); RZ[i].push_back((int)z); ZR[z].push_back(i); }
    }
    fclose(f);
    K = atoi(argv[2]); CORESF = argv[3]; OUTF = argv[4];
    BS U; for (int w = 0; w < W; w++) U.w[w] = 0; for (int z = 0; z < NZ; z++) U.w[z >> 6] |= 1ULL << (z & 63);
    // root: branch on zero 0 (every zero is equivalent under the plane's group, but no symmetry is used here)
    // root candidates with the root threshold, in gain order (the same rule as inside dfs)
    vector<int> rootc;
    {
        Ctx C; C.ban.assign(N, 0); C.gain.assign(N, 0);
        vector<int> g(N); for (int i = 0; i < N; i++) g[i] = pc(R[i]);
        vector<int> s = g; sort(s.rbegin(), s.rend()); int sr = 0; for (int k = 0; k < K; k++) sr += s[k];
        if (sr < NZ) { FILE* o = fopen(OUTF.c_str(), "w"); fprintf(o, "RESULT K=%d NO (root area bound %d < %d)\n", K, sr, NZ); fclose(o); printf("RESULT K=%d NO (root area bound)\n", K); return 0; }
        int th = NZ - (sr - s[K - 1]); if (th < 1) th = 1;
        vector<pair<int,int>> cand; for (int i : ZR[0]) if (g[i] >= th) cand.push_back({-g[i], i});
        sort(cand.begin(), cand.end()); for (auto& p : cand) rootc.push_back(p.second);
    }
    vector<vector<int>> rootBan;   // v2: per root task, rectangles banned in it
    if (!ROOTF.empty()) {
        FILE* rf = fopen(ROOTF.c_str(), "r"); if (!rf) { fprintf(stderr, "no root file\n"); return 1; }
        int no; if (fscanf(rf, "%d", &no) != 1) return 1; rootc.clear(); vector<int> acc;
        for (int k = 0; k < no; k++) { int rep, sz; if (fscanf(rf, "%d %d", &rep, &sz) != 2) return 1; vector<int> mem(sz);
            for (int& x : mem) if (fscanf(rf, "%d", &x) != 1) return 1;
            for (int x : mem) if (!(x >= 0 && x < N && has(R[x], 0))) { fprintf(stderr, "root file: rectangle %d does not cover zero 0\n", x); return 1; }
            rootc.push_back(rep); rootBan.push_back(acc); for (int x : mem) acc.push_back(x); }
        fclose(rf); if ((int)acc.size() != (int)ZR[0].size()) { fprintf(stderr, "root file: orbits cover %zu of %zu rectangles through zero 0\n", acc.size(), ZR[0].size()); return 1; }
    }
    int T = (int)rootc.size();
    auto t0 = chrono::steady_clock::now();
    vector<long long> taskNodes(T, 0);
    auto worker = [&](int wid) {
        Ctx C; C.ban.assign(N, 0); C.gain.assign(N, 0);
        while (true) {
            bool stop = false; while (wid >= readCores()) { this_thread::sleep_for(chrono::seconds(3)); if (FOUND.load() || NEXT.load() >= T) { stop = true; break; } }
            if (stop) break;
            int t = NEXT++; if (t >= T || FOUND.load()) break;
            fill(C.ban.begin(), C.ban.end(), 0);
            if (!rootBan.empty()) { for (int x : rootBan[t]) C.ban[x] = 1; }
            else if (FORBID) for (int k = 0; k < t; k++) C.ban[rootc[k]] = 1;
            int i = rootc[t]; BS V; for (int w = 0; w < W; w++) V.w[w] = U.w[w] & ~R[i].w[w];
            C.path.assign(1, i); long long before = C.nodes;
            bool ok = dfs(C, V, K - 1, 1);
            taskNodes[t] = C.nodes - before + 1;
            if (ok) { lock_guard<mutex> lk(MX); if (!FOUND.exchange(1)) SOL = C.path; break; }
            DONE++;
        }
        lock_guard<mutex> lk(DMX); for (int d = 0; d < 32; d++) DEPTHN[d] += C.dn[d];
    };
    int MAXT = (int)thread::hardware_concurrency(); if (MAXT < 1) MAXT = 1;
    vector<thread> th; for (int w = 0; w < MAXT; w++) th.emplace_back(worker, w);
    thread mon([&] { while (DONE.load() < T && !FOUND.load()) { this_thread::sleep_for(chrono::seconds(20));
        double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        FILE* o = fopen((OUTF + ".progress").c_str(), "w"); if (o) { fprintf(o, "K=%d tasks %d/%d nodes~%lld %.0fs cores %d\n", K, DONE.load(), T, NODES.load(), s, readCores()); fclose(o); } } });
    for (auto& x : th) x.join(); mon.join();
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    long long tot = 0; for (auto v : taskNodes) tot += v;
    FILE* o = fopen(OUTF.c_str(), "w");
    if (FOUND.load()) {
        fprintf(o, "RESULT K=%d FOUND cover:", K); for (int i : SOL) fprintf(o, " %d", i); fprintf(o, "\n");
        printf("RESULT K=%d FOUND (%zu rectangles) %.1fs\n", K, SOL.size(), s);
    } else {
        fprintf(o, "RESULT K=%d NO cover; root tasks %d; nodes %lld; forbid=%d order=%d root=%s; %.1fs\nDEPTH", K, T, tot, FORBID, ORDER, ROOTF.empty() ? "none" : ROOTF.c_str(), s);
        for (int d = 1; d < 32 && DEPTHN[d]; d++) fprintf(o, " %lld", DEPTHN[d]); fprintf(o, "\n");
        printf("RESULT K=%d NO cover; nodes %lld; %.1fs\n", K, tot, s);
    }
    fclose(o);
    return 0;
}
