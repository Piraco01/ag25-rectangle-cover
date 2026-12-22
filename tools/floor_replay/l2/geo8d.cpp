// L2 part 8d-2 (main session, own code): the excess-two local geometry tables of 683-PROOF.md "Exact local geometry
// for an excess-two cell" (cutoff 70, PROOF.md), written from the text. AG(2,5): points (x,y), x,y in F5; the 30 lines
// are y = m x + c (m, c in F5) and x = c. Normalise P = (0,0) and L: y = 1. A label is a maximal rectangle X x Y
// (no point of X on a line of Y), recovered from either support.
// Own method: list every closed label containing P (then L is in Y). For every UNORDERED triple {A, B, C} of them
// with point sets disjoint away from P, whose line sets cover the 23 lines missing P other than L (the third found
// by its line set: the lines the first two miss plus at most two of theirs, looked up among all labels), compute the
// coverage counts at P: the group at P is the excess list of these 23 cells plus the mark 2 at L; keep the groups
// (2), (1,2), (1,1,2), (2,2). The fourth (private) label on L is the closure of the remaining points off L, which must
// be nonempty and closed. Total deficit 216 - sum h*w <= 70.
// Output 1 (triples): kind, the three sorted common shapes (h, w), the fourth shape (h, w); kind 0..3 = the groups.
// Output 2 (grams): for kind 0, also for each of the 3! orders of the common labels (then the fourth), each label's
// line count w_i, its number m_i of lines through P, then 5|Y_i n Y_j| - sum_d n_id n_jd for j = 1..4.
// Usage: geo8d triples|grams  > file
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>
#include <set>
#include <array>
#include <algorithm>
#include <unordered_map>
using namespace std;
typedef uint32_t M;
int pt(int x, int y) { return 5 * x + y; }
M lineMask[30]; int lineDir[30]; M onPoint[25];
M allLines = (1u << 30) - 1, allPoints = (1u << 25) - 1;
M linesMissing(M X) { M v = allLines; for (int p = 0; p < 25; p++) if (X >> p & 1) v &= ~onPoint[p]; return v; }
M pointsMissing(M Y) { M v = allPoints; for (int l = 0; l < 30; l++) if (Y >> l & 1) v &= ~lineMask[l]; return v; }
int pc(M v) { return __builtin_popcount(v); }
int main(int argc, char** argv) {
  bool grams = argc > 1 && !strcmp(argv[1], "grams");
  int n = 0;
  for (int m = 0; m < 5; m++) for (int c = 0; c < 5; c++) { for (int x = 0; x < 5; x++) lineMask[n] |= 1u << pt(x, (m * x + c) % 5); lineDir[n] = m; n++; }
  for (int c = 0; c < 5; c++) { for (int y = 0; y < 5; y++) lineMask[n] |= 1u << pt(c, y); lineDir[n] = 5; n++; }
  for (int l = 0; l < 30; l++) for (int p = 0; p < 25; p++) if (lineMask[l] >> p & 1) onPoint[p] |= 1u << l;
  int P = pt(0, 0); int L = -1;
  for (int l = 0; l < 30; l++) if (lineDir[l] == 0 && (lineMask[l] >> pt(0, 1) & 1)) L = l;   // y = 1
  M offL = allPoints & ~lineMask[L]; M others = offL & ~(1u << P);                        // 19 points
  M missP = allLines & ~onPoint[P]; M need = missP & ~(1u << L);                           // 23 lines
  // closed labels containing P: point set X with P in X, X off L, X = pointsMissing(linesMissing(X))
  vector<M> X, Y; vector<int> sub;  // sub[i] = list index order
  for (M s = 0; s < (1u << 19); s++) {
    M x = 1u << P; int b = 0;
    for (int p = 0; p < 25; p++) if (others >> p & 1) { if (s >> b & 1) x |= 1u << p; b++; }
    M y = linesMissing(x);
    if (pointsMissing(y) == x) { X.push_back(x); Y.push_back(y); }
  }
  fprintf(stderr, "closed labels through P: %zu\n", X.size());
  int N = X.size();
  set<vector<int>> out;
  unordered_map<M, int> byLines; for (int i = 0; i < N; i++) byLines[Y[i]] = i;
  for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) {
    if (X[i] & X[j] & ~(1u << P)) continue;
    M yi = Y[i] & need, yj = Y[j] & need;
    int room = 25 - pc(yi) - pc(yj); M R = need & ~(yi | yj); room -= pc(R);
    if (room < 0) continue;                                   // the third label holds R; total excess <= 2
    M U = yi | yj; vector<M> extra = {0};
    for (int l = 0; l < 30; l++) if (U >> l & 1) { extra.push_back(1u << l); if (room >= 2) for (int l2 = l + 1; l2 < 30; l2++) if (U >> l2 & 1) extra.push_back((1u << l) | (1u << l2)); }
    for (M E : extra) {
      if (pc(E) > room) continue;
      auto it = byLines.find(R | E | (1u << L)); if (it == byLines.end()) continue;
      int k = it->second;
      if ((X[k] & X[i]) & ~(1u << P) || (X[k] & X[j]) & ~(1u << P)) continue;
      M yk = Y[k] & need;
      // excess list at P
      vector<int> ex = {2};
      for (int l = 0; l < 30; l++) if (need >> l & 1) { int c = (yi >> l & 1) + (yj >> l & 1) + (yk >> l & 1); if (c > 1) ex.push_back(c - 1); }
      sort(ex.begin(), ex.end());
      int kind = -1;
      if (ex == vector<int>{2}) kind = 0; else if (ex == vector<int>{1, 2}) kind = 1;
      else if (ex == vector<int>{1, 1, 2}) kind = 2; else if (ex == vector<int>{2, 2}) kind = 3;
      if (kind < 0) continue;
      M rest = others & ~(X[i] | X[j] | X[k]);
      if (!rest) continue;
      M yr = linesMissing(rest);
      if (pointsMissing(yr) != rest) continue;
      int t[3] = {i, j, k}; array<pair<int,int>, 3> sh;
      int def = 216 - pc(rest) * pc(yr);
      for (int q = 0; q < 3; q++) { sh[q] = {pc(X[t[q]]), pc(Y[t[q]])}; def -= sh[q].first * sh[q].second; }
      if (def > 70) continue;
      array<pair<int,int>, 3> ss = sh; sort(ss.begin(), ss.end());
      vector<int> key = {kind, ss[0].first, ss[0].second, ss[1].first, ss[1].second, ss[2].first, ss[2].second, pc(rest), pc(yr)};
      if (!grams || kind != 0) { out.insert(key); continue; }
      int perm[3] = {0, 1, 2};
      do {
        vector<int> e = key; M sets[4] = {Y[t[perm[0]]], Y[t[perm[1]]], Y[t[perm[2]]], yr};
        for (int a = 0; a < 4; a++) {
          e.push_back(pc(sets[a])); e.push_back(pc(sets[a] & onPoint[P]));
          for (int b = 0; b < 4; b++) {
            int z = 5 * pc(sets[a] & sets[b]);
            for (int d = 0; d < 6; d++) { int na = 0, nb = 0; for (int l = 0; l < 30; l++) if (lineDir[l] == d) { na += sets[a] >> l & 1; nb += sets[b] >> l & 1; } z -= na * nb; }
            e.push_back(z);
          }
        }
        out.insert(e);
      } while (next_permutation(perm, perm + 3));
    }
  }
  for (auto& r : out) { for (size_t q = 0; q < r.size(); q++) printf("%d ", r[q]); printf("\n"); }
  fprintf(stderr, "records %zu\n", out.size());
}
