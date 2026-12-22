// L2 part 6 (main session, own code): the first screen of coolman-377's exact-686 kit, recounted over all histograms
// H_1..H_13 (sum j H_j = 86; our own recursive enumeration). Test order as in PROOF.md: binary rank (T = sum odd H <= 21),
// ternary rank (sum over 3 not dividing j of H_j <= 19), singleton (some shore: sum_j single_j H_j < 55e6),
// then shore minima m_a = max over price rows of ceil((C + sum p_j H_j) / 1e9), b = 91 + P - m0 - m1:
// negative slack (b < 0), shape bound (F[min(b, 91)] > P), else continue (written to stdout as "H h1..h13").
#include <bits/stdc++.h>
using namespace std; typedef long long ll;
#ifndef EXC
#define EXC 86  // excess = area - 600
#endif
ll sing[2][13]; ll F[92]; vector<pair<int, pair<ll, array<ll,13>>>> rows;
map<string,ll> tally; int H[14];
ll cdiv(ll a, ll b) { return a >= 0 ? (a + b - 1) / b : -((-a) / b); }
void test() {
  int T = 0, t3 = 0; ll P = 0; for (int j = 1; j <= 13; j++) { if (j % 2) T += H[j]; if (j % 3) t3 += H[j]; P += (ll)j * (j + 1) / 2 * H[j]; }
  if (T <= 21) { tally["rank"]++; return; }
  if (t3 <= 19) { tally["ternary"]++; return; }
  for (int a = 0; a < 2; a++) { ll s = 0; for (int j = 1; j <= 13; j++) s += sing[a][j - 1] * H[j]; if (s < 55000000LL) { tally["singleton"]++; return; } }
  ll m[2] = {LLONG_MIN, LLONG_MIN};
  for (auto& r : rows) { __int128 v = r.second.first; for (int j = 1; j <= 13; j++) v += (__int128)r.second.second[j - 1] * H[j];
    ll c = cdiv((ll)v, 1000000000LL); m[r.first] = max(m[r.first], c); }
  ll b = 91 + P - m[0] - m[1];
  if (b < 0) { tally["negative slack"]++; return; }
  if (F[min(b, 91LL)] > P) { tally["shape bound"]++; return; }
  tally["continue"]++; printf("H"); for (int j = 1; j <= 13; j++) printf(" %d", H[j]); printf("\n");
}
void rec(int j, int left) { // assign H[j..13]; H[1] takes the rest
  if (j == 1) { H[1] = left; test(); return; }
  for (int k = 0; k * j <= left; k++) { H[j] = k; rec(j - 1, left - k * j); } H[j] = 0; }
int main() {
  FILE* f = fopen("screen_params.txt", "r");
  for (int a = 0; a < 2; a++) for (int j = 0; j < 13; j++) fscanf(f, "%lld", &sing[a][j]);
  for (int u = 0; u < 92; u++) fscanf(f, "%lld", &F[u]);
  int a; ll C; while (fscanf(f, "%d %lld", &a, &C) == 2) { array<ll,13> p; for (int j = 0; j < 13; j++) fscanf(f, "%lld", &p[j]); rows.push_back({a, {C, p}}); }
  fprintf(stderr, "rows %zu\n", rows.size());
  rec(13, EXC);
  ll tot = 0; for (auto& kv : tally) { fprintf(stderr, "%s %lld\n", kv.first.c_str(), kv.second); tot += kv.second; } fprintf(stderr, "total %lld\n", tot);
}
