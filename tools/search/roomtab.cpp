// Local tables for the room bound (roombound.py, idea 32, 2026-12-07). Input (binary, from roombound.py):
//   int32 nshapes; per shape: int32 id, int32 dim, int32 count, uint32 masks[count]
//   int32 nneed; uint32 need; int32 nconfigs; per config: int32 len, int32 shape ids[len]
// Output (stdout): one char per configuration, '1' possible / '0' impossible.
// possible(T): sets of the shapes in T (one per piece) whose union is the need set. Overlap budget is implied:
// remaining capacity - uncovered count. Memo on (uncovered set, remaining multiset) shared by all configurations.
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <thread>
#include <atomic>
#include <chrono>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
int NS; vector<int> DIM; vector<vector<u32>> SETS; vector<vector<vector<u32>>> BYEL; vector<unordered_map<u32,char>> HAS;
u32 NEED; int NNEED;
#include <string>
// v2 (2026-12-08): threads. Each thread has its own memo (key: 4 bytes uncovered set + one byte per remaining shape,
// sorted), cleared when it passes MEMOCAP entries so memory stays bounded; configurations are handed out in
// consecutive chunks (neighbours share most memo states). Progress -> the file given as argument 3.
typedef unordered_map<string, char> Memo;    // one per thread, passed explicitly (thread_local crashed under static MinGW)
static size_t MEMOCAP = 6000000;
static string enc(u32 unc, const vector<int>& r) { string k((const char*)&unc, 4); for (int s : r) k.push_back((char)(s + 1)); return k; }
static bool superset_exists(int s, u32 unc, int budget) {
    // a set of shape s containing unc (size dim = |unc| + budget)
    if (budget <= 3) {
        u32 free_ = NEED & ~unc; vector<int> fr; for (int e = 0; e < 32; e++) if (free_ >> e & 1) fr.push_back(e);
        int n = fr.size();
        if (budget == 0) return HAS[s].count(unc);
        for (int a = 0; a < n; a++) { u32 m1 = unc | 1u << fr[a]; if (budget == 1) { if (HAS[s].count(m1)) return true; continue; }
            for (int b = a + 1; b < n; b++) { u32 m2 = m1 | 1u << fr[b]; if (budget == 2) { if (HAS[s].count(m2)) return true; continue; }
                for (int c = b + 1; c < n; c++) if (HAS[s].count(m2 | 1u << fr[c])) return true; } }
        return false;
    }
    int low = __builtin_ctz(unc);
    for (u32 m : BYEL[s][low]) if ((m & unc) == unc) return true;
    return false;
}
static bool dfs(u32 unc, vector<int>& rest, Memo& MEMO) {
    if (unc == 0) return true;
    if (rest.empty()) return false;
    int cap = 0; for (int s : rest) cap += DIM[s];
    int nu = __builtin_popcount(unc); if (cap < nu) return false;
    int budget = cap - nu;
    if (rest.size() == 1) return superset_exists(rest[0], unc, budget);
    string key = enc(unc, rest);
    auto it = MEMO.find(key); if (it != MEMO.end()) return it->second;
    int low = __builtin_ctz(unc); bool res = false;
    for (size_t j = 0; j < rest.size() && !res; j++) {
        if (j && rest[j] == rest[j - 1]) continue;
        int s = rest[j]; vector<int> r2 = rest; r2.erase(r2.begin() + j);
        for (u32 m : BYEL[s][low]) {
            int ov = DIM[s] - __builtin_popcount(m & unc);
            if (ov > budget) continue;
            if (dfs(unc & ~m, r2, MEMO)) { res = true; break; }
        }
    }
    if (MEMO.size() >= MEMOCAP) MEMO.clear();
    MEMO[key] = res;
    return res;
}
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "rb"); if (!f) { fprintf(stderr, "no input\n"); return 1; }
    fread(&NS, 4, 1, f); int maxid = 0; vector<int> ids(NS), dims(NS); vector<vector<u32>> sets(NS);
    for (int k = 0; k < NS; k++) { int id, dim, cnt; fread(&id, 4, 1, f); fread(&dim, 4, 1, f); fread(&cnt, 4, 1, f);
        ids[k] = id; dims[k] = dim; sets[k].resize(cnt); fread(sets[k].data(), 4, cnt, f); maxid = max(maxid, id); }
    DIM.assign(maxid + 1, 0); SETS.assign(maxid + 1, {}); BYEL.assign(maxid + 1, vector<vector<u32>>(32)); HAS.assign(maxid + 1, {});
    for (int k = 0; k < NS; k++) { int s = ids[k]; DIM[s] = dims[k]; SETS[s] = sets[k];
        for (u32 m : sets[k]) { HAS[s][m] = 1; for (int e = 0; e < 32; e++) if (m >> e & 1) BYEL[s][e].push_back(m); } }
    fread(&NNEED, 4, 1, f); fread(&NEED, 4, 1, f);
    int nc; fread(&nc, 4, 1, f); vector<vector<int>> CF(nc);
    for (int c = 0; c < nc; c++) { int len; fread(&len, 4, 1, f); CF[c].resize(len); fread(CF[c].data(), 4, len, f); sort(CF[c].begin(), CF[c].end()); }
    fclose(f);
    // argv: input [max threads] [progress file] [cores file]. The cores file holds one number: how many threads may
    // work now (1..max); it is re-read every 5 s, so cores can be given or taken back while it runs. Threads above
    // the number finish their current chunk (64 configurations) and wait.
    int TH = argc > 2 ? atoi(argv[2]) : 1; const char* prog = argc > 3 ? argv[3] : nullptr; const char* coresf = argc > 4 ? argv[4] : nullptr;
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    atomic<int> allowed(TH);
    auto readcores = [&]() { if (!coresf) return; FILE* cf = fopen(coresf, "r"); if (!cf) return; int k = 0;
        if (fscanf(cf, "%d", &k) == 1 && k >= 1) allowed = min(k, TH); fclose(cf); };
    readcores();
    vector<char> out(nc, '?'); atomic<int> next(0), done(0); const int CH = 64;
    auto t0 = chrono::steady_clock::now();
    auto work = [&](int id) {
        Memo memo;
        while (true) {
            if (id >= allowed.load()) { this_thread::sleep_for(chrono::seconds(2)); if (next.load() >= nc) return; continue; }
            int c0 = next.fetch_add(CH); if (c0 >= nc) return;
            for (int c = c0; c < min(nc, c0 + CH); c++) {
                vector<int>& T = CF[c]; int len = T.size();
                if (len > 200) { fprintf(stderr, "config too long\n"); exit(1); }
                int cap = 0; for (int s : T) cap += DIM[s];
        // distinct pieces: each shape needs as many different sets as its copies in T (fix 2026-12-08)
        bool enough = true; for (size_t j = 0; j < T.size(); ) { size_t k = j; while (k < T.size() && T[k] == T[j]) k++;
            if (T[j] >= (int)SETS.size() || SETS[T[j]].size() < k - j) enough = false; j = k; }
                out[c] = enough && cap >= NNEED && dfs(NEED, T, memo) ? '1' : '0';
                done++;
            }
        }
    };
    vector<thread> th; for (int t = 0; t < TH; t++) th.emplace_back(work, t);
    if (prog || coresf) { int tick = 0; while (done.load() < nc) { this_thread::sleep_for(chrono::seconds(5)); readcores(); if (++tick % 2 || !prog) continue;
        double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); int d = done.load();
        FILE* pf = fopen(prog, "w"); if (pf) { fprintf(pf, "%d of %d configurations, %.0f s, %d of %d threads working\n", d, nc, el, allowed.load(), TH); fclose(pf); } } }
    for (auto& t : th) t.join();
    fwrite(out.data(), 1, nc, stdout); fflush(stdout);
    fprintf(stderr, "roomtab: %d configurations, %d threads, memo cap %zu per thread\n", nc, TH, MEMOCAP);
    return 0;
}
