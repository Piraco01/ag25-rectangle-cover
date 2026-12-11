// dirtypes: measure idea "direction types" (ideas-L-meta-10025.md): how the lines of each maximal all-zero rectangle
// of the 25 x 30 AG(2,5) non-incidence matrix split over the 6 directions (parallel classes).
// For a maximal rectangle (P, L), L = all lines missing P, so in direction d it has 5 - (lines of d that meet P) lines.
// Output: per shape (h points, w lines): number of maximal rectangles, and the distinct direction splits
// (sorted descending, i.e. up to relabelling the directions) with counts; plus the per-direction coverage rule check.
// Usage: dirtypes CORESFILE [MINAREA] [--tamper]     (--tamper flips one incidence: the 360,905 check must then FAIL)
// Board as in verify14.py: points (x,y), directions (1,0),(0,1),(1,1),(1,2),(1,3),(1,4), line (d,c) = {b x - a y = c}.
#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef unsigned int u32;
int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 2) { fprintf(stderr, "usage: dirtypes CORESFILE [MINAREA] [--tamper]\n"); return 2; }
    int minArea = argc > 2 && argv[2][0] != '-' ? atoi(argv[2]) : 0; bool tamper = false;
    for (int i = 2; i < argc; i++) if (!strcmp(argv[i], "--tamper")) tamper = true;
    const int A[6] = {1, 0, 1, 1, 1, 1}, B[6] = {0, 1, 1, 2, 3, 4};
    u32 rowmask[25];   // zero lines of point p (bit 5d+c set = p NOT on line (d,c))
    for (int p = 0; p < 25; p++) {
        int x = p / 5, y = p % 5; rowmask[p] = 0;
        for (int d = 0; d < 6; d++) for (int c = 0; c < 5; c++)
            if (((B[d] * x - A[d] * y) % 5 + 5) % 5 != c) rowmask[p] |= 1u << (5 * d + c);
    }
    if (tamper) rowmask[0] ^= 1u << 7;
    // board checks
    bool ok = true; int zeros = 0;
    for (int p = 0; p < 25; p++) { zeros += __builtin_popcount(rowmask[p]);
        for (int d = 0; d < 6; d++) if (__builtin_popcount((rowmask[p] >> (5 * d)) & 31) != 4) ok = false; }
    printf("board: %d zeros, 4 zero lines per point per direction: %s\n", zeros, ok ? "ok" : "FAIL");
    // all intents (line sets) = closure of FULL under intersection with point rows
    const u32 FULL = (1u << 30) - 1; unordered_set<u32> seen{FULL}; vector<u32> todo{FULL}, intents{FULL};
    while (!todo.empty()) { u32 L = todo.back(); todo.pop_back();
        for (int p = 0; p < 25; p++) { u32 J = L & rowmask[p]; if (seen.insert(J).second) { todo.push_back(J); intents.push_back(J); } } }
    // per rectangle stats, in threads (cores file)
    int hw = (int)thread::hardware_concurrency(), th = max(1, hw - 1);
    { FILE* c = fopen(argv[1], "r"); if (c) { int v; if (fscanf(c, "%d", &v) == 1) th = v; fclose(c); } }
    th = max(1, min(th, max(1, hw - 1)));
    struct Acc { map<pair<int, int>, map<array<int, 6>, long>> split; long rects = 0, bad = 0; };
    vector<Acc> acc(th); atomic<size_t> nxt(0);
    auto work = [&](int id) {
        for (;;) { size_t i = nxt++; if (i >= intents.size()) break; u32 L = intents[i]; if (!L) continue;
            u32 P = 0; int h = 0; for (int p = 0; p < 25; p++) if ((rowmask[p] & L) == L) { P |= 1u << p; h++; }
            if (!h) continue; int w = __builtin_popcount(L); acc[id].rects++;
            array<int, 6> v; for (int d = 0; d < 6; d++) { v[d] = __builtin_popcount((L >> (5 * d)) & 31);
                // consistency: lines of direction d in L = lines of d missing P (maximality)
                int meet = 0; for (int c = 0; c < 5; c++) { bool hit = false; for (int p = 0; p < 25; p++) if ((P >> p & 1) && !(rowmask[p] >> (5 * d + c) & 1)) hit = true; meet += hit; }
                if (v[d] != 5 - meet) acc[id].bad++; }
            if (h * w < minArea) continue;
            sort(v.begin(), v.end(), greater<int>()); acc[id].split[{h, w}][v]++; }
    };
    vector<thread> T; for (int t = 0; t < th; t++) T.emplace_back(work, t); for (auto& t : T) t.join();
    Acc all; for (auto& a : acc) { all.rects += a.rects; all.bad += a.bad; for (auto& s : a.split) for (auto& v : s.second) all.split[s.first][v.first] += v.second; }
    printf("maximal rectangles: %ld (expected 360905: %s); direction counts = 5 - lines meeting P: %s; threads %d\n",
           all.rects, all.rects == 360905 ? "ok" : "FAIL", all.bad ? "FAIL" : "ok", th);
    vector<pair<int, pair<int, int>>> order; for (auto& s : all.split) order.push_back({-s.first.first * s.first.second, s.first});
    sort(order.begin(), order.end());
    for (auto& o : order) { auto& m = all.split[o.second]; long n = 0; for (auto& v : m) n += v.second;
        printf("shape %2dx%-2d area %2d: %6ld rectangles, %zu split(s):", o.second.first, o.second.second, -o.first, n, m.size());
        vector<pair<long, array<int, 6>>> vs; for (auto& v : m) vs.push_back({-v.second, v.first}); sort(vs.begin(), vs.end());
        for (auto& v : vs) printf("  [%d %d %d %d %d %d] x%ld", v.second[0], v.second[1], v.second[2], v.second[3], v.second[4], v.second[5], -v.first);
        printf("\n"); }
    return (ok && all.rects == 360905 && !all.bad) ? 0 : 1;
}
