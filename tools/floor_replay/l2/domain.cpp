// L2 part 6 (main session, own code): the local moment filter for coolman-377's exact-686 kit, recomputed.
// A position (point: 24 off-cells in 6 parallel classes of 4; line: 20 off-cells) carries marks x in 1..13.
// e = sum x, q = sum x^2; for a point sigma = sum over the 6 classes of (class total)^2.
// Gain-one residual ceiling (millionths, rounded up): point (14400q - 2880 sigma - 120e^2)/(14400 + 1200e + 2880q
// - 576 sigma + e^2), line (2000q - 100e^2)/(2000 + 200e + 480q - 19e^2). The point formula decreases in sigma
// (d/dsigma has the sign of -(72000 + 6000e + 125e^2)), so its maximum at (e, q) uses the least sigma: DP over the 6
// classes (each a multiset of at most 4 marks). Lines: DP over 20 cells for the achievable (e, q).
// U(e) = max_q U(e, q); other(E) = best sum over N - 1 further positions with total excess <= E (knapsack).
// Keep (e, q) iff U(e, q) + other(E - e) >= 55,000,000 (ceilings only enlarge the kept set: sound).
// Output: "K shore e q U" per kept pair, then "S shore maxkept_e count".
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#ifndef EXC
#define EXC 86  // excess = area - 600
#endif
const int E = EXC, QM = 13 * EXC, INF = 1 << 29;
ll ceil_div(ll a, ll b) { return a >= 0 ? (a + b - 1) / b : -((-a) / b); }
ll fpoint(ll e, ll q, ll s) { ll den = 14400 + 1200 * e + 2880 * q - 576 * s + e * e, num = 14400 * q - 2880 * s - 120 * e * e;
  if (den <= 0) { fprintf(stderr, "den<=0\n"); exit(2); } return ceil_div(1000000LL * num, den); }
ll fline(ll e, ll q) { ll den = 2000 + 200 * e + 480 * q - 19 * e * e, num = 2000 * q - 100 * e * e;
  if (den <= 0) { fprintf(stderr, "den<=0 line\n"); exit(2); } return ceil_div(1000000LL * num, den); }
int main() {
  // point: class options (s, qc, s^2)
  vector<array<int,3>> opt;
  for (int a = 0; a <= 13; a++) for (int b = a; b <= 13; b++) for (int c = b; c <= 13; c++) for (int d = c; d <= 13; d++) {
    // zeros mean empty cells
    int s = a + b + c + d, qc = a * a + b * b + c * c + d * d; if (s <= E) opt.push_back({s, qc, s * s}); }
  sort(opt.begin(), opt.end()); opt.erase(unique(opt.begin(), opt.end()), opt.end());
  vector<int> A((E + 1) * (QM + 1), INF), B; A[0] = 0;
  for (int cls = 0; cls < 6; cls++) { B.assign(A.size(), INF);
    for (int e = 0; e <= E; e++) for (int q = 0; q <= QM; q++) { int v = A[e * (QM + 1) + q]; if (v >= INF) continue;
      for (auto& o : opt) { int e2 = e + o[0], q2 = q + o[1]; if (e2 > E) break; if (q2 > QM) continue; int& w = B[e2 * (QM + 1) + q2]; w = min(w, v + o[2]); } }
    A.swap(B); }
  vector<char> L((E + 1) * (QM + 1), 0), L2; L[0] = 1;
  for (int c = 0; c < 20; c++) { L2.assign(L.size(), 0);
    for (int e = 0; e <= E; e++) for (int q = 0; q <= QM; q++) if (L[e * (QM + 1) + q]) for (int x = 0; x <= 13 && e + x <= E; x++) if (q + x * x <= QM) L2[(e + x) * (QM + 1) + q + x * x] = 1;
    L.swap(L2); }
  for (int shore = 0; shore < 2; shore++) {
    int N = shore == 0 ? 25 : 30;
    vector<ll> U(E + 1, LLONG_MIN);
    auto val = [&](int e, int q) -> ll { if (shore == 0) { int s = A[e * (QM + 1) + q]; return s >= INF ? LLONG_MIN : fpoint(e, q, s); }
      return L[e * (QM + 1) + q] ? fline(e, q) : LLONG_MIN; };
    for (int e = 0; e <= E; e++) for (int q = 0; q <= QM; q++) { ll v = val(e, q); if (v != LLONG_MIN) U[e] = max(U[e], v); }
    vector<ll> oth(E + 1, 0);   // zero further positions used: residual 0 (empty position has residual 0 at gain one)
    for (int e = 0; e <= E; e++) if (U[e] == LLONG_MIN) { fprintf(stderr, "e unreachable %d\n", e); }
    for (int k = 0; k < N - 1; k++) { vector<ll> nv(E + 1, LLONG_MIN);
      for (int b = 0; b <= E; b++) for (int e = 0; e <= b; e++) if (U[e] != LLONG_MIN && oth[b - e] != LLONG_MIN) nv[b] = max(nv[b], U[e] + oth[b - e]);
      oth = nv; }
    int cnt = 0, maxe = -1;
    for (int e = 0; e <= E; e++) for (int q = 0; q <= QM; q++) { ll v = val(e, q); if (v == LLONG_MIN) continue;
      if (v + oth[E - e] >= 55000000LL) { printf("K %d %d %d %lld %d\n", shore, e, q, v, shore == 0 ? A[e * (QM + 1) + q] : 0); cnt++; maxe = max(maxe, e); } }
    printf("S %d %d %d\n", shore, maxe, cnt);
  }
}
