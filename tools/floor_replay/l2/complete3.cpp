// L2 part 5 (main session, own code): the TERNARY rank condition. coolman-377's kit inherits (exact680, Section 3):
// no matrix S = Z + E over GF(3) with E supported on ones of Z, every nonzero entry +-1, at most 19 nonzero entries,
// has rank <= 14. (Excess j at a cell gives S = 1 + j mod 3; nonzero change iff 3 does not divide j.)
// For a set A of d lines (all edited, others clean) we list EVERY such S with exactly T changed cells:
//   pi = reduction modulo the clean span (GF(3)), r = RK - rank(clean); need dim span{pi(new col a)} <= r.
// Same scheme as complete.cpp (GF(2)): singles phase (one edit: image in V / image spans a new direction / deferred
// multi), multi phase (each deferred column fixed by the class of its image: in V or a new direction; all edit sets of
// size 2..2+X with both signs enumerated), final listing with exact total T. Coset bound: unmet columns no two of which
// have images equal up to sign modulo V need distinct projective points of W/V: at most (3^(r-k) - 1) / 2, or deferral.
// Every listed matrix is re-checked: GF(3) rank <= RK, changes only on ones of Z, exactly T changes, exactly d lines.
// Vectors: GF(3)^25 as two bit masks (ones, twos). Input layouts: "mask [orbit size]" per line on stdin.
// Usage: complete3 T threads < layouts      (env RK: rank cap, positive control only; env CAP: node cap)
#include <bits/stdc++.h>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
struct V3 { u32 a = 0, b = 0; bool operator==(const V3& o) const { return a == o.a && b == o.b; } bool zero() const { return !(a | b); }
  bool operator<(const V3& o) const { return a != o.a ? a < o.a : b < o.b; } };
static inline V3 add(V3 x, V3 y) { V3 r; u32 nx = ~(x.a | x.b), ny = ~(y.a | y.b);
  r.a = (x.a & ny) | (nx & y.a) | (x.b & y.b); r.b = (x.b & ny) | (nx & y.b) | (x.a & y.a); return r; }
static inline V3 neg(V3 x) { return V3{x.b, x.a}; }
static inline int at(V3 x, int p) { return (x.a >> p & 1) ? 1 : (x.b >> p & 1) ? 2 : 0; }
static inline V3 normp(V3 x) { u32 m = x.a | x.b; if (!m) return x; int p = __builtin_ctz(m); return (x.b >> p & 1) ? neg(x) : x; } // projective rep
struct Basis { V3 v[26]; int piv[26]; int n = 0;
  V3 red(V3 x) const { for (int i = 0; i < n; i++) { int c = at(x, piv[i]); if (c == 1) x = add(x, neg(v[i])); else if (c == 2) x = add(x, v[i]); } return x; }
  bool addv(V3 x) { x = red(x); if (x.zero()) return false; int p = __builtin_ctz(x.a | x.b); if (at(x, p) == 2) x = neg(x);
    for (int i = 0; i < n; i++) { int c = at(v[i], p); if (c == 1) v[i] = add(v[i], neg(x)); else if (c == 2) v[i] = add(v[i], x); }
    v[n] = x; piv[n] = p; n++; return true; } };
static int RK = 14; static u32 LN[30], ZC[30]; static const u32 ALL = (1u << 25) - 1;
static int rank3(const array<V3,30>& c) { Basis B; for (int i = 0; i < 30; i++) B.addv(c[i]); return B.n; }
struct Search {
  int T, d, r; Basis C; vector<int> A; vector<array<V3,40>> pimg; vector<array<int,40>> pt; vector<array<int,40>> sg; vector<V3> za;
  vector<Basis> Vl; vector<int> st; vector<char> mflag;
  long long leaves = 0, nodes = 0, cap = 4000000000LL; set<array<V3,30>> found; bool overflow = false;
  Search(int T_, u32 mask) : T(T_) {
    for (int c = 0; c < 30; c++) if (mask >> c & 1) A.push_back(c); else C.addv(V3{ZC[c], 0});
    d = A.size(); r = RK - C.n;
    for (int a : A) { array<V3,40> pi; array<int,40> pp, ss; int k = 0;
      for (int p = 0; p < 25; p++) if (ZC[a] >> p & 1) for (int s = 1; s <= 2; s++) { V3 e = s == 1 ? V3{1u << p, 0} : V3{0, 1u << p}; pi[k] = C.red(e); pp[k] = p; ss[k] = s; k++; }
      pimg.push_back(pi); pt.push_back(pp); sg.push_back(ss); za.push_back(C.red(V3{ZC[a], 0})); }
    Vl.resize(max(r, 0) + 2); st.assign(d, -1); mflag.assign(d, 0);
  }
  bool budget() { return ++nodes > cap ? (overflow = true) : false; }
  static long long pw3(int e) { long long x = 1; while (e-- > 0) x *= 3; return x; }
  void dfs(int k, int sleft) {
    if (overflow || budget()) return;
    V3 R[30][40]; int nr[30]; bool inV[30]; int un[30], nun = 0, best = -1, bb = INT_MAX, u = 0;
    for (int i = 0; i < d; i++) if (st[i] == -1) { un[nun++] = i; V3 t[40]; bool z = false; int n = 0;
      for (int j = 0; j < 40; j++) { V3 x = Vl[k].red(add(za[i], pimg[i][j])); if (x.zero()) z = true; else t[n++] = normp(x); }
      sort(t, t + n); int m = 0; for (int j = 0; j < n; j++) if (m == 0 || !(t[j] == R[i][m - 1])) R[i][m++] = t[j];
      nr[i] = m; inV[i] = z; if (!z) u++;
      int br = (k < r ? m : 0) + (z ? 1 : 0) + (sleft > 0 ? 1 : 0);
      if (br == 0) return; if (br < bb) { bb = br; best = i; } }
    if (nun == 0) { leaf(k); return; }
    if (k == r && u > sleft && !getenv("NOBOUND")) return;
    if (u > sleft && !getenv("NOBOUND")) { int fam[30], nf = 0;
      for (int x = 0; x < nun; x++) { int i = un[x]; if (inV[i]) continue; bool ok = true;
        for (int f = 0; f < nf && ok; f++) { int o = fam[f]; int p = 0, q = 0;
          while (p < nr[i] && q < nr[o]) { if (R[i][p] == R[o][q]) { ok = false; break; } if (R[i][p] < R[o][q]) p++; else q++; } }
        if (ok) fam[nf++] = i; }
      if (nf > (pw3(r - k) - 1) / 2 + sleft) return; }
    int i = best;
    if (inV[i]) { st[i] = k; dfs(k, sleft); st[i] = -1; if (overflow) return; }
    if (k < r) { vector<V3> cl(R[i], R[i] + nr[i]);
      for (V3 x : cl) { Vl[k + 1] = Vl[k]; Vl[k + 1].addv(x); st[i] = k + 1; dfs(k + 1, sleft); st[i] = -1; if (overflow) return; } }
    if (sleft > 0) { st[i] = -2; dfs(k, sleft - 1); st[i] = -1; }
  }
  void leaf(int k) {
    int mu = 0; for (int i = 0; i < d; i++) { mflag[i] = st[i] == -2; mu += mflag[i]; }
    int X = T - d - mu; if (X < 0 || (mu == 0 && X != 0)) return;
    leaves++; mdfs(k, X);
    for (int i = 0; i < d; i++) if (mflag[i]) st[i] = -2;
  }
  // all images of column i with m edits (2 <= m <= M): call f(m, reduced image, raw change (a,b)) for each
  template <class F> void multis(int i, int M, const Basis& B, F f) {
    V3 rp[40]; for (int j = 0; j < 40; j++) rp[j] = B.red(pimg[i][j]); V3 z = B.red(za[i]);
    function<void(int,int,V3,V3)> rec = [&](int p, int m, V3 img, V3 e) {
      if (m >= 2) f(m, img, e); if (m == M) return;
      for (int q = p; q < 20; q++) for (int s = 0; s < 2; s++) { int j = 2 * q + s; V3 ee = e; if (s == 0) ee.a |= 1u << pt[i][j]; else ee.b |= 1u << pt[i][j];
          rec(q + 1, m + 1, add(img, rp[j]), ee); } };
    rec(0, 0, z, V3{}); }
  void mdfs(int k, int X) {
    if (overflow || budget()) return;
    int i = -1; for (int t = 0; t < d; t++) if (st[t] == -2) { i = t; break; }
    if (i < 0) { final(X); return; }
    bool inv = false; set<V3> cl;
    multis(i, 2 + X, Vl[k], [&](int, V3 img, V3) { if (img.zero()) inv = true; else if (k < r) cl.insert(normp(img)); });
    if (inv) { st[i] = k; mdfs(k, X); st[i] = -2; if (overflow) return; }
    for (V3 x : cl) { Vl[k + 1] = Vl[k]; Vl[k + 1].addv(x); st[i] = k + 1; mdfs(k + 1, X); st[i] = -2; if (overflow) return; }
  }
  static V3 applychg(u32 zc, V3 e) { // column Z (ones on zc) plus change e: +1 -> 2, -1 -> 0
    V3 c{zc & ~(e.a | e.b), e.a}; return c; }
  void final(int X) {
    vector<vector<V3>> opt(d); vector<vector<pair<int,V3>>> mopt(d);
    for (int i = 0; i < d; i++) { const Basis& B = Vl[st[i]];
      if (!mflag[i]) { for (int j = 0; j < 40; j++) if (B.red(add(za[i], pimg[i][j])).zero()) {
            V3 e{}; if (sg[i][j] == 1) e.a = 1u << pt[i][j]; else e.b = 1u << pt[i][j]; opt[i].push_back(applychg(ZC[A[i]], e)); }
        if (opt[i].empty()) return; }
      else { multis(i, 2 + X, B, [&](int m, V3 img, V3 e) { if (img.zero()) mopt[i].push_back({m, applychg(ZC[A[i]], e)}); });
        if (mopt[i].empty()) return; } }
    array<V3,30> cols; for (int c = 0; c < 30; c++) cols[c] = V3{ZC[c], 0};
    function<void(int,int)> go = [&](int i, int room) {
      if (overflow) return;
      if (i == d) { if (room == 0) { if (found.size() > 3000000) { overflow = true; return; } found.insert(cols); } return; }
      int c = A[i];
      if (!mflag[i]) { for (V3 v : opt[i]) { cols[c] = v; go(i + 1, room); } }
      else for (auto& pr : mopt[i]) if (pr.first - 2 <= room) { cols[c] = pr.second; go(i + 1, room - (pr.first - 2)); }
      cols[c] = V3{ZC[c], 0}; };
    go(0, X);
  }
  void run() { if (r < 0) return; dfs(0, T - d); }
};
int main(int argc, char** argv) {
  for (int j = 0; j < 6; j++) for (int t = 0; t < 5; t++) { u32 m = 0;
    for (int i = 0; i < 25; i++) { int x = i / 5, y = i % 5; int lv = j == 0 ? x : ((j - 1) * x + y) % 5; if (lv == t) m |= 1u << i; }
    LN[5 * j + t] = m; ZC[5 * j + t] = ALL & ~m; }
  if (argc < 3) { fprintf(stderr, "usage: complete3 T threads < layouts\n"); return 1; }
  int T = atoi(argv[1]), threads = atoi(argv[2]);
  if (getenv("RK")) { RK = atoi(getenv("RK")); fprintf(stderr, "CONTROL rank cap %d\n", RK); }
  vector<pair<u32,u64>> lay; char ln[128];
  while (fgets(ln, sizeof ln, stdin)) { unsigned mk; unsigned long long sz = 0; int k = sscanf(ln, "%u %llu", &mk, &sz); if (k >= 1) lay.push_back({mk, k == 2 ? sz : 0}); }
  atomic<size_t> nxt(0); mutex mx; long long totm = 0, over = 0;
  auto worker = [&]() { while (true) { size_t i = nxt++; if (i >= lay.size()) return;
      auto t0 = chrono::steady_clock::now(); Search S(T, lay[i].first); if (getenv("CAP")) S.cap = atoll(getenv("CAP")); S.run();
      double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
      string o; char buf[512];
      for (auto& cols : S.found) {
        if (rank3(cols) > RK) { fprintf(stderr, "BAD rank\n"); exit(4); }
        int w = 0, dd = 0;
        for (int c = 0; c < 30; c++) { u32 ch = (cols[c].a ^ ZC[c]) | cols[c].b; // changed cells: value != Z
          if (ch & ~ZC[c]) { fprintf(stderr, "BAD support\n"); exit(5); } w += __builtin_popcount(ch); dd += ch != 0; }
        if (w != T || dd != S.d) { fprintf(stderr, "BAD weight\n"); exit(6); }
        int n = snprintf(buf, sizeof buf, "M %d %d %u", T, S.d, lay[i].first); o.append(buf, n);
        for (int c = 0; c < 30; c++) { n = snprintf(buf, sizeof buf, " %u:%u", cols[c].a, cols[c].b); o.append(buf, n); } o += '\n'; }
      int n = snprintf(buf, sizeof buf, "L %d %d %u %llu %d %lld %llu %d %lld %.2f\n", T, S.d, lay[i].first, (unsigned long long)lay[i].second, S.r, S.leaves,
                       (unsigned long long)S.found.size(), (int)S.overflow, S.nodes, secs);
      o.append(buf, n);
      lock_guard<mutex> g(mx); fputs(o.c_str(), stdout); fflush(stdout); totm += S.found.size(); over += S.overflow; } };
  vector<thread> th; for (int t = 0; t < threads; t++) th.emplace_back(worker); for (auto& t : th) t.join();
  fprintf(stderr, "T=%d layouts %llu matrices %lld overflow %lld\n", T, (unsigned long long)lay.size(), totm, over);
  return over ? 7 : 0;
}
