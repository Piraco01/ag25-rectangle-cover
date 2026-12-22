// L2 part 7 (main session, own code): all inclusion-maximal rectangles A x B of the 25x30 non-incidence matrix of
// AG(2,5) (A = all points off every line of B, B = all lines missing A, both nonempty), their shapes (|A|, |B|), and for
// every pair of rectangles the (common points, common lines) by shape pair. AGL(2,5) preserves Z, so one representative
// per orbit against all rectangles covers every pair. Output: "R count", "S h w count", "O orbits", "I h1 w1 h2 w2 a b".
#include <bits/stdc++.h>
using namespace std; typedef uint32_t u;
u off[30], miss[25]; // off[l] = points not on l; miss[p] = lines not through p
u pcl(u L) { u r = (1u << 25) - 1; for (u m = L; m; m &= m - 1) r &= off[__builtin_ctz(m)]; return r; }
u lcl(u A) { u r = (1u << 30) - 1; for (u m = A; m; m &= m - 1) r &= miss[__builtin_ctz(m)]; return r; }
int main() {
  for (int m = 0; m < 6; m++) for (int c = 0; c < 5; c++) { u on = 0; for (int x = 0; x < 5; x++) for (int y = 0; y < 5; y++) if (m < 5 ? y == (m * x + c) % 5 : x == c) on |= 1u << (5 * x + y); off[5 * m + c] = ((1u << 25) - 1) & ~on; }
  for (int p = 0; p < 25; p++) for (int l = 0; l < 30; l++) if (off[l] >> p & 1) miss[p] |= 1u << l;
  // closed point sets = intersections of off[] sets: close under intersection with one more line
  unordered_set<u> seen; vector<u> st; for (int l = 0; l < 30; l++) if (seen.insert(off[l]).second) st.push_back(off[l]);
  while (!st.empty()) { u A = st.back(); st.pop_back(); for (int l = 0; l < 30; l++) { u B = A & off[l]; if (B && seen.insert(B).second) st.push_back(B); } }
  vector<pair<u,u>> R; for (u A : seen) { u L = lcl(A); if (pcl(L) != A || !L) { puts("BAD closure"); return 1; } R.push_back({A, L}); } sort(R.begin(), R.end());
  map<pair<int,int>, long long> S; for (auto& r : R) S[{__builtin_popcount(r.first), __builtin_popcount(r.second)}]++;
  printf("R %zu\n", R.size()); for (auto& s : S) printf("S %d %d %lld\n", s.first.first, s.first.second, s.second);
  // generators of AGL(2,5) on points; orbits of closed point sets by union-find
  vector<array<int,25>> gen; int M[4][6] = {{1,0,0,1,1,0},{1,1,0,1,0,0},{0,1,1,0,0,0},{2,0,0,1,0,0}};
  for (auto& g : M) { array<int,25> a; for (int x = 0; x < 5; x++) for (int y = 0; y < 5; y++) a[5 * x + y] = 5 * ((g[0] * x + g[1] * y + g[4]) % 5) + (g[2] * x + g[3] * y + g[5]) % 5; gen.push_back(a); }
  unordered_map<u,int> id; for (size_t i = 0; i < R.size(); i++) id[R[i].first] = i;
  vector<int> par(R.size()); iota(par.begin(), par.end(), 0); function<int(int)> fd = [&](int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; };
  for (size_t i = 0; i < R.size(); i++) for (auto& g : gen) { u B = 0; for (u m = R[i].first; m; m &= m - 1) B |= 1u << g[__builtin_ctz(m)]; auto it = id.find(B); if (it == id.end()) { puts("BAD orbit"); return 1; } par[fd(i)] = fd(it->second); }
  vector<int> rep; for (size_t i = 0; i < R.size(); i++) if (fd(i) == (int)i) rep.push_back(i); printf("O %zu\n", rep.size());
  set<array<int,6>> I; for (int r : rep) { int h = __builtin_popcount(R[r].first), w = __builtin_popcount(R[r].second);
    static bool hit[26][31][26][31]; memset(hit, 0, sizeof hit);
    for (auto& q : R) hit[__builtin_popcount(q.first)][__builtin_popcount(q.second)][__builtin_popcount(q.first & R[r].first)][__builtin_popcount(q.second & R[r].second)] = true;
    for (int a = 0; a < 26; a++) for (int b = 0; b < 31; b++) for (int c = 0; c < 26; c++) for (int d = 0; d < 31; d++) if (hit[a][b][c][d]) { I.insert({h, w, a, b, c, d}); I.insert({a, b, h, w, c, d}); } }
  for (auto& i : I) printf("I %d %d %d %d %d %d\n", i[0], i[1], i[2], i[3], i[4], i[5]);
}
