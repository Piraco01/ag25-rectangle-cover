// q4cover3 (v3, Piraco01 with Claude, 2026-12-12; v2 = q4cover.cpp, kept): is there a cover of the 240 zeros of the
// AG(2,4) non-incidence matrix by K maximal all-zero rectangles? Exact search with the cuts of SEARCH-METHOD.md:
//   * CASE SPLIT by a = number of rectangles of the largest area (30 = 6 points x 5 lines; one orbit of 48). Every other
//     maximal rectangle has area <= 24, so a cover in case a has total area <= 30a + 24(K-a): cases with less than 240
//     are impossible (area floor), and the typed gain bound below is tight (for K = 10, case 0 is an exact tiling).
//   * TYPED GAIN BOUND: with rA area-30 slots and rB other slots left, the rA largest fresh gains among area-30
//     rectangles plus the rB largest among the others must reach |U|; the threshold for a rectangle used now follows.
//   * ANCHOR (symmetry): case a >= 1: the first rectangle is the area-30 orbit representative (every cover of the case
//     maps onto one containing it). Case 0: if 22K < 240 the cover has an area-24 rectangle; the anchor runs over the
//     area-24 orbits (largest first) and branch k bans the members of orbits 1..k-1. Otherwise no anchor.
//   * BRANCHING: the uncovered zero with the fewest admissible rectangles; siblings banned (forbid).
//   * TASKS: anchor + DEPTH more levels expanded serially (with sibling bans) into tasks; threads follow the live cores
//     file; below-normal priority. Progress in OUT.progress; one RESULT line per case in OUT.
// usage: q4cover3 RECTS ORBITS K CORESFILE OUT [cases=a,b,..|all] [depth=1] [stopfound=1]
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
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef unsigned long long u64;
static const int NZ = 240, W = 4, AMAX = 30;
struct BS { u64 w[W]; };
static int N, K, DEPTH = 1, STOPFOUND = 1;
static vector<BS> R; static vector<int> AREA; static vector<char> ISA;
static vector<vector<int>> ZR;
static string CORESF, OUTF;
static atomic<long long> NODES{0}; static atomic<int> FOUND{0};
static mutex MX; static vector<int> SOL;

static inline int pc(const BS& a) { int s = 0; for (int i = 0; i < W; i++) s += __builtin_popcountll(a.w[i]); return s; }
static inline int pcand(const BS& a, const BS& b) { int s = 0; for (int i = 0; i < W; i++) s += __builtin_popcountll(a.w[i] & b.w[i]); return s; }
static inline bool has(const BS& a, int z) { return a.w[z >> 6] >> (z & 63) & 1; }
static inline BS minus_(const BS& U, const BS& r) { BS V; for (int w = 0; w < W; w++) V.w[w] = U.w[w] & ~r.w[w]; return V; }
static int readCores() { FILE* f = fopen(CORESF.c_str(), "r"); int c = 1; if (f) { if (fscanf(f, "%d", &c) != 1) c = 1; fclose(f); } return max(1, c); }

struct Ctx { vector<char> ban; vector<int> gain; vector<int> path; long long nodes = 0; };

// Admissible candidates at node (U, rA, rB): returns false if the node is cut. Fills cand (sorted by gain, desc) for the
// zero with the fewest admissible rectangles.
static bool expand(Ctx& C, const BS& U, int rA, int rB, vector<int>& cand, bool& done) {
    int u = pc(U); done = (u == 0); if (done) return true;
    if (rA + rB == 0) return false;
    int tA[64] = {0}, tB[64] = {0};
    for (int i = 0; i < N; i++) {
        if (C.ban[i]) { C.gain[i] = 0; continue; }
        int g = pcand(R[i], U); C.gain[i] = g;
        if (ISA[i]) { if (rA && g > tA[rA - 1]) { int k = rA - 1; while (k > 0 && tA[k - 1] < g) { tA[k] = tA[k - 1]; k--; } tA[k] = g; } }
        else if (rB && g > tB[rB - 1]) { int k = rB - 1; while (k > 0 && tB[k - 1] < g) { tB[k] = tB[k - 1]; k--; } tB[k] = g; }
    }
    int SA = 0, SB = 0; for (int k = 0; k < rA; k++) SA += tA[k]; for (int k = 0; k < rB; k++) SB += tB[k];
    if (SA + SB < u) return false;
    int thA = rA ? max(1, u - (SA - tA[rA - 1] + SB)) : 1 << 30, thB = rB ? max(1, u - (SA + SB - tB[rB - 1])) : 1 << 30;
    int best = -1, bc = 1 << 30;
    for (int z = 0; z < NZ; z++) {
        if (!has(U, z)) continue;
        int c = 0; for (int i : ZR[z]) if (!C.ban[i] && C.gain[i] >= (ISA[i] ? thA : thB)) c++;
        if (c < bc) { bc = c; best = z; if (c == 0) return false; }
    }
    vector<pair<int,int>> cs;
    for (int i : ZR[best]) if (!C.ban[i] && C.gain[i] >= (ISA[i] ? thA : thB)) cs.push_back({-C.gain[i], i});
    sort(cs.begin(), cs.end()); cand.clear(); for (auto& p : cs) cand.push_back(p.second);
    return true;
}

static bool dfs(Ctx& C, const BS& U, int rA, int rB) {
    C.nodes++;
    if ((C.nodes & 0xFFF) == 0) { NODES += 0x1000; if (STOPFOUND && FOUND.load()) return false; }
    vector<int> cand; bool done;
    if (!expand(C, U, rA, rB, cand, done)) return false;
    if (done) return true;
    vector<int> banned;
    for (int i : cand) {
        C.path.push_back(i);
        if (dfs(C, minus_(U, R[i]), rA - ISA[i], rB - !ISA[i])) return true;
        C.path.pop_back();
        C.ban[i] = 1; banned.push_back(i);
        if (STOPFOUND && FOUND.load()) break;
    }
    for (int i : banned) C.ban[i] = 0;
    return false;
}

struct Task { vector<int> path; vector<int> bans; BS U; int rA, rB; };

// serial expansion of the first levels into tasks (sibling bans recorded per task)
static void gen(Ctx& C, const BS& U, int rA, int rB, int lev, vector<Task>& T, bool& foundNow) {
    if (lev == 0) { Task t; t.path = C.path; for (int i = 0; i < N; i++) if (C.ban[i]) t.bans.push_back(i); t.U = U; t.rA = rA; t.rB = rB; T.push_back(t); return; }
    vector<int> cand; bool done;
    if (!expand(C, U, rA, rB, cand, done)) return;
    if (done) { foundNow = true; lock_guard<mutex> lk(MX); if (!FOUND.exchange(1)) SOL = C.path; return; }
    vector<int> banned;
    for (int i : cand) {
        C.path.push_back(i); gen(C, minus_(U, R[i]), rA - ISA[i], rB - !ISA[i], lev - 1, T, foundNow); C.path.pop_back();
        C.ban[i] = 1; banned.push_back(i);
    }
    for (int i : banned) C.ban[i] = 0;
}

int main(int argc, char** argv) {
    if (argc < 6) { fprintf(stderr, "usage: q4cover3 RECTS ORBITS K CORESFILE OUT [cases=a,b|all] [depth=1] [stopfound=1]\n"); return 1; }
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    string cases = "all";
    for (int a = 6; a < argc; a++) { if (!strncmp(argv[a], "cases=", 6)) cases = argv[a] + 6; if (!strncmp(argv[a], "depth=", 6)) DEPTH = atoi(argv[a] + 6); if (!strncmp(argv[a], "stopfound=", 10)) STOPFOUND = atoi(argv[a] + 10); }
    FILE* f = fopen(argv[1], "r"); if (!f) { fprintf(stderr, "no rects\n"); return 1; }
    int nz; if (fscanf(f, "%d %d", &nz, &N) != 2 || nz != NZ) { fprintf(stderr, "bad header\n"); return 1; }
    char line[4096]; if (!fgets(line, sizeof line, f)) return 1;
    R.assign(N, BS{{0, 0, 0, 0}}); ZR.assign(NZ, {}); AREA.assign(N, 0); ISA.assign(N, 0);
    for (int i = 0; i < N; i++) {
        if (!fgets(line, sizeof line, f)) { fprintf(stderr, "short file\n"); return 1; }
        char* p = line; char* e;
        while (true) { long z = strtol(p, &e, 10); if (e == p) break; p = e; R[i].w[z >> 6] |= 1ULL << (z & 63); ZR[z].push_back(i); }
        AREA[i] = pc(R[i]); ISA[i] = AREA[i] == AMAX;
        if (AREA[i] > AMAX || (AREA[i] != AMAX && AREA[i] > 24)) { fprintf(stderr, "unexpected area %d\n", AREA[i]); return 1; }
    }
    fclose(f);
    // orbits by area (from q4anchor.py)
    vector<vector<int>> orb30, orb24;
    { FILE* g = fopen(argv[2], "r"); if (!g) { fprintf(stderr, "no orbits\n"); return 1; }
      int A, no; while (fscanf(g, " AREA %d %d", &A, &no) == 2) for (int k = 0; k < no; k++) { int sz; if (fscanf(g, "%d", &sz) != 1) return 1; vector<int> m(sz);
          for (int& x : m) { if (fscanf(g, "%d", &x) != 1) return 1; if (x < 0 || x >= N || AREA[x] != A) { fprintf(stderr, "orbit file: rectangle %d is not of area %d\n", x, A); return 1; } }
          if (A == 30) orb30.push_back(m); if (A == 24) orb24.push_back(m); }
      fclose(g);
      size_t n30 = 0, n24 = 0; for (auto& o : orb30) n30 += o.size(); for (auto& o : orb24) n24 += o.size();
      size_t c30 = count(ISA.begin(), ISA.end(), 1), c24 = count(AREA.begin(), AREA.end(), 24);
      if (n30 != c30 || n24 != c24) { fprintf(stderr, "orbit file does not cover the rectangles of area 30 / 24\n"); return 1; } }
    K = atoi(argv[3]); CORESF = argv[4]; OUTF = argv[5];
    vector<int> caselist;
    if (cases == "all") { for (int a = 0; a <= K; a++) caselist.push_back(a); }
    else { char* p = (char*)cases.c_str(); while (*p) { caselist.push_back(strtol(p, &p, 10)); if (*p == ',') p++; } }
    BS FULL; for (int w = 0; w < W; w++) FULL.w[w] = 0; for (int z = 0; z < NZ; z++) FULL.w[z >> 6] |= 1ULL << (z & 63);
    FILE* o = fopen(OUTF.c_str(), "w"); fclose(o);
    auto T0 = chrono::steady_clock::now();
    int MAXT = (int)thread::hardware_concurrency(); if (MAXT < 1) MAXT = 1;
    for (int a : caselist) {
        auto t0 = chrono::steady_clock::now();
        auto say = [&](const char* s) { FILE* o = fopen(OUTF.c_str(), "a"); fprintf(o, "%s\n", s); fclose(o); printf("%s\n", s); fflush(stdout); };
        char buf[1024];
        if (30 * a + 24 * (K - a) < NZ) { snprintf(buf, sizeof buf, "RESULT K=%d case a=%d: NO (area: 30a + 24(K-a) = %d < 240)", K, a, 30 * a + 24 * (K - a)); say(buf); continue; }
        if (a > 48) { snprintf(buf, sizeof buf, "RESULT K=%d case a=%d: NO (only 48 rectangles of area 30)", K, a); say(buf); continue; }
        // anchors: (first rectangle, bans)
        vector<pair<int, vector<int>>> anchors;
        if (a >= 1) anchors.push_back({orb30[0][0], {}});
        else if (22 * K < NZ) { vector<int> acc; vector<vector<int>> o24 = orb24; sort(o24.begin(), o24.end(), [](auto& x, auto& y) { return x.size() < y.size(); });
            for (auto& o : o24) { anchors.push_back({o[0], acc}); for (int x : o) acc.push_back(x); } }
        else anchors.push_back({-1, {}});
        vector<Task> T; bool foundNow = false;
        for (auto& an : anchors) {
            Ctx C; C.ban.assign(N, 0); C.gain.assign(N, 0);
            if (a == 0) for (int i = 0; i < N; i++) if (ISA[i]) C.ban[i] = 1;
            for (int x : an.second) C.ban[x] = 1;
            if (an.first >= 0) { C.path.push_back(an.first); C.ban[an.first] = 1;
                gen(C, minus_(FULL, R[an.first]), a - ISA[an.first], K - a - !ISA[an.first], DEPTH, T, foundNow); }
            else gen(C, FULL, a, K - a, DEPTH, T, foundNow);
        }
        long long before = NODES.load(); atomic<int> next{0}, done{0}; int NT = (int)T.size(); vector<long long> tn(NT, 0);
        auto worker = [&](int wid) {
            Ctx C; C.ban.assign(N, 0); C.gain.assign(N, 0);
            while (true) {
                bool stop = false; while (wid >= readCores()) { this_thread::sleep_for(chrono::seconds(3)); if ((STOPFOUND && FOUND.load()) || next.load() >= NT) { stop = true; break; } }
                if (stop) break;
                int t = next++; if (t >= NT || (STOPFOUND && FOUND.load())) break;
                fill(C.ban.begin(), C.ban.end(), 0); for (int x : T[t].bans) C.ban[x] = 1; for (int x : T[t].path) C.ban[x] = 1;
                C.path = T[t].path; long long b = C.nodes;
                bool ok = dfs(C, T[t].U, T[t].rA, T[t].rB);
                tn[t] = C.nodes - b;
                if (ok) { lock_guard<mutex> lk(MX); if (!FOUND.exchange(1)) SOL = C.path; if (STOPFOUND) break; }
                done++;
            }
            NODES += C.nodes & 0xFFF;
        };
        vector<thread> th; for (int w = 0; w < MAXT; w++) th.emplace_back(worker, w);
        atomic<int> fin{0};
        thread mon([&] { while (!fin.load()) { for (int s = 0; s < 20 && !fin.load(); s++) this_thread::sleep_for(chrono::seconds(1));
            double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
            FILE* p = fopen((OUTF + ".progress").c_str(), "w"); if (p) { fprintf(p, "K=%d case a=%d tasks %d/%d nodes~%lld %.0fs cores %d\n", K, a, done.load(), NT, NODES.load() - before, s, readCores()); fclose(p); } } });
        for (auto& x : th) x.join(); fin = 1; mon.join();
        long long tot = 0; for (auto v : tn) tot += v;
        double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        if (FOUND.load()) {
            string cov; for (int i : SOL) cov += " " + to_string(i);
            snprintf(buf, sizeof buf, "RESULT K=%d case a=%d: FOUND cover:%s (%.1fs)", K, a, cov.c_str(), s); say(buf);
            if (STOPFOUND) break;
        } else { snprintf(buf, sizeof buf, "RESULT K=%d case a=%d: NO; anchors %zu, tasks %d, nodes %lld, %.1fs", K, a, anchors.size(), NT, tot, s); say(buf); }
    }
    double s = chrono::duration<double>(chrono::steady_clock::now() - T0).count();
    char buf[256]; snprintf(buf, sizeof buf, "DONE K=%d %s, %.1fs", K, FOUND.load() ? "FOUND" : "all listed cases NO", s);
    FILE* o2 = fopen(OUTF.c_str(), "a"); fprintf(o2, "%s\n", buf); fclose(o2); printf("%s\n", buf);
    return 0;
}
