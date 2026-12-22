// L2 part 7 (main session, own code): the shape envelope F at a given total area (default 686), from OUR rectangle enumeration (rects.out).
// For 14 labels, P = sum over pairs of common cells, U = number of cell-disjoint pairs, k_v = labels at position v.
// sum_v binom(k_v, 2) = sum_{meeting pairs}(a + b) + sum_{disjoint} t, with a + b = ab + 1 - (a-1)(b-1), so
// P = sum_v binom(k_v,2) - 91 + U + D - sum t >= J(25, sum h) + J(30, sum w) - 91 - sum_{disjoint}(t - 1), J = balanced value.
// t <= c(s, s') = exact maximum of (common points + common lines) over cell-disjoint pairs of these shapes (-1 if none).
// F[u] = min over all shape multisets of deficit 756 - area of J + J - 91 - (sum of the u largest max(0, c - 1)).
// Prints "N multisets", then "F ..." (u = 0..91). Usage: envelope [area]
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
  ifstream in("rects.out"); string l; vector<array<int,2>> s; map<array<int,4>, int> mx; 
  while (getline(in, l)) { istringstream q(l); string t; q >> t; if (t == "S") { int h, w; q >> h >> w; s.push_back({h, w}); }
    if (t == "I") { int a, b, c, d, x, y; q >> a >> b >> c >> d >> x >> y; if (x * y == 0) { auto it = mx.insert({{a, b, c, d}, x + y}).first; it->second = max(it->second, x + y); } } }
  sort(s.begin(), s.end(), [](auto& x, auto& y) { return x[0] * x[1] > y[0] * y[1]; });   // deficits non-decreasing
  int n = s.size(); vector<int> def(n); vector<vector<int>> c(n, vector<int>(n, 0));
  for (int i = 0; i < n; i++) { def[i] = 54 - s[i][0] * s[i][1]; for (int j = 0; j < n; j++) { auto it = mx.find({s[i][0], s[i][1], s[j][0], s[j][1]}); c[i][j] = it == mx.end() ? 0 : max(0, it->second - 1); } }
  auto J = [](int slots, int m) { int q = m / slots, r = m % slots; return (slots - r) * q * (q - 1) / 2 + r * (q + 1) * q / 2; };
  vector<int> F(92, INT_MAX); long long N = 0; int pick[14]; vector<int> cnt(64, 0);
  function<void(int,int,int,int,int)> rec = [&](int k, int from, int left, int H, int W) {
    if (k == 14) { if (left) return; N++; int v = J(25, H) + J(30, W) - 91, t = 63, rem = cnt[63]; F[0] = min(F[0], v);
      for (int u = 1; u <= 91; u++) { while (t > 0 && rem == 0) rem = cnt[--t]; v -= t; if (t > 0) rem--; F[u] = min(F[u], v); } return; }
    for (int i = from; i < n; i++) { if (def[i] * (14 - k) > left) break;
      for (int j = 0; j < k; j++) cnt[c[i][pick[j]]]++; pick[k] = i; rec(k + 1, i, left - def[i], H + s[i][0], W + s[i][1]);
      for (int j = 0; j < k; j++) cnt[c[i][pick[j]]]--; } };
  int area = argc > 1 ? atoi(argv[1]) : 686; rec(0, 0, 756 - area, 0, 0); printf("N %lld\nF", N); for (int x : F) printf(" %d", x); puts("");
}
