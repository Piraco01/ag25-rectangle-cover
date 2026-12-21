// L2 (main session, own code): completeness of the weight-26/28 binary searches in coolman-377's exact-686 kit.
// Board: points p = 5x + y of AG(2,5); line c = 5j + t is {p : f_j(p) = t}, f = x, y, x+y, 2x+y, 3x+y, 4x+y.
// Z(p,c) = 1 iff p is off line c (600 ones). A cover by 14 rectangles whose odd-excess cells are E (|E| = T) gives
// S = Z xor E of GF(2) rank <= 14, with E on ones of Z. d = number of lines (columns) carrying edits.
// For a set A of d lines (all edited, the others clean) we list EVERY such S:
//   pi = reduction modulo the span of the clean columns, r = 14 - rank(clean); need dim span{pi(new col a)} <= r.
// Singles phase: each column is either "exactly one edit, image already in V", "exactly one edit, image in a new coset
// of V" (V grows), or "two or more edits" (deferred, at most T - d of them). Multi phase: each deferred column is fixed
// by the class of its image modulo the current space (DP over cosets for all edit sets of size 2..2+X). Final: list every
// edit choice whose images lie in the fixed spaces, with exact total T. A solution follows exactly the branches its own
// images dictate (V stays inside its true span), so none is missed. Every listed matrix is re-checked (rank, weight).
// Orbits of A under AGL(2,5) (order checked = 12000): union-find over all binom(30,d) line sets, 5 generators.
// Modes:  complete layouts T threads  < lines "mask"        -> search the given line sets
//         complete orbits  T d threads                     -> own orbits, search every representative
// Output (stdout): "L T d mask orbitsize r leaves matrices overflow" per layout; "M T d mask c0..c29" per matrix.
#include <bits/stdc++.h>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
static int RK = 14;  // rank cap; env RK changes it ONLY for the positive control (control.py)
static u32 LN[30], ZC[30]; static const u32 ALL = (1u << 25) - 1;
struct Basis {
  u32 v[26]; int piv[26]; int n = 0;
  u32 red(u32 x) const { for (int i = 0; i < n; i++) if (x >> piv[i] & 1) x ^= v[i]; return x; }
  bool add(u32 x) { x = red(x); if (!x) return false; int p = 31 - __builtin_clz(x);
    for (int i = 0; i < n; i++) if (v[i] >> p & 1) v[i] ^= x; v[n] = x; piv[n] = p; n++; return true; }
};
static int rank_cols(const array<u32,30>& c) { Basis b; for (int i = 0; i < 30; i++) b.add(c[i]); return b.n; }

struct Search {
  int T, d, r; Basis C; vector<int> A;
  vector<array<u32,20>> pimg, s; vector<array<int,20>> pts; vector<u32> za;
  vector<Basis> Vl; vector<int> st; vector<char> mflag;     // st: -1 unassigned, -2 multi pending, >=0 fixed level
  long long leaves = 0, nodes = 0; set<array<u32,30>> found; bool overflow = false;
  Search(int T_, u32 mask) : T(T_) {
    for (int c = 0; c < 30; c++) if (mask >> c & 1) A.push_back(c); else C.add(ZC[c]);
    d = A.size(); r = RK - C.n;
    for (int a : A) { array<u32,20> pi, si; array<int,20> pp; int k = 0; u32 z = C.red(ZC[a]);
      for (int p = 0; p < 25; p++) if (ZC[a] >> p & 1) { pp[k] = p; pi[k] = C.red(1u << p); si[k] = z ^ pi[k]; k++; }
      pimg.push_back(pi); s.push_back(si); pts.push_back(pp); za.push_back(z); }
    Vl.resize(max(r, 0) + 2); st.assign(d, -1); mflag.assign(d, 0);
  }
  long long cap = 4000000000LL; bool budget() { return ++nodes > cap ? (overflow = true) : false; }
  void dfs(int k, int sleft) {
    if (overflow || budget()) return;
    // reduced single images of every unassigned column modulo V_k, sorted and deduplicated (computed once per node)
    u32 R[30][20]; int nr[30]; bool inV[30]; int un[30], nun = 0;
    int best = -1, bb = INT_MAX, u = 0;
    for (int i = 0; i < d; i++) if (st[i] == -1) { un[nun++] = i;
      u32 t[20]; for (int j = 0; j < 20; j++) t[j] = Vl[k].red(s[i][j]);
      sort(t, t + 20); int n = 0; for (int j = 0; j < 20; j++) if (n == 0 || t[j] != R[i][n - 1]) R[i][n++] = t[j];
      nr[i] = n; inV[i] = R[i][0] == 0;
      int nc = n - (inV[i] ? 1 : 0); if (k >= r) nc = 0;
      if (!inV[i]) u++;
      int br = nc + (inV[i] ? 1 : 0) + (sleft > 0 ? 1 : 0);
      if (br == 0) return;
      if (br < bb) { bb = br; best = i; } }
    if (nun == 0) { leaf(k); return; }
    if (k == r && u > sleft) return;
    // coset-incompatibility bound: unmet single columns no two of which can share a coset of V need distinct nonzero
    // cosets of W/V (at most 2^(r-k) - 1), unless they are deferred multi columns (at most sleft).
    if (u > sleft) {
      int fam[30], nf = 0;
      for (int x = 0; x < nun; x++) { int i = un[x]; if (inV[i]) continue;
        bool ok = true;
        for (int f = 0; f < nf && ok; f++) { int o = fam[f]; int p = 0, q2 = 0;   // sorted intersection
          while (p < nr[i] && q2 < nr[o]) { if (R[i][p] == R[o][q2]) { ok = false; break; } if (R[i][p] < R[o][q2]) p++; else q2++; } }
        if (ok) fam[nf++] = i; }
      if (nf > (1 << (r - k)) - 1 + sleft) return;
    }
    int i = best;
    if (inV[i]) { st[i] = k; dfs(k, sleft); st[i] = -1; if (overflow) return; }
    if (k < r) for (int j = inV[i] ? 1 : 0; j < nr[i]; j++) { u32 x = R[i][j];
        Vl[k + 1] = Vl[k]; Vl[k + 1].add(x); st[i] = k + 1; dfs(k + 1, sleft); st[i] = -1; if (overflow) return; }
    if (sleft > 0) { st[i] = -2; dfs(k, sleft - 1); st[i] = -1; }
  }
  void leaf(int k) {
    int mu = 0; for (int i = 0; i < d; i++) { mflag[i] = st[i] == -2; mu += mflag[i]; }
    int X = T - d - mu; if (X < 0 || (mu == 0 && X != 0)) return;   // mu = 0 needs T = d (all single edits)
    leaves++; mdfs(k, X);
    for (int i = 0; i < d; i++) if (mflag[i]) st[i] = -2;
  }
  struct Comp { int nf; int pos[25]; };
  Comp comp(int k) { Comp c; c.nf = 0; u32 piv = 0; for (int i = 0; i < C.n; i++) piv |= 1u << C.piv[i];
    for (int i = 0; i < Vl[k].n; i++) piv |= 1u << Vl[k].piv[i];
    for (int b = 0; b < 25; b++) if (!(piv >> b & 1)) c.pos[c.nf++] = b; return c; }
  static u32 gather(u32 x, const Comp& c) { u32 y = 0; for (int i = 0; i < c.nf; i++) y |= (x >> c.pos[i] & 1u) << i; return y; }
  static u32 scatter(u32 y, const Comp& c) { u32 x = 0; for (int i = 0; i < c.nf; i++) x |= (y >> i & 1u) << c.pos[i]; return x; }
  void mdfs(int k, int X) {
    if (overflow || budget()) return;
    int i = -1; for (int t = 0; t < d; t++) if (st[t] == -2) { i = t; break; }
    if (i < 0) { final(X); return; }
    Comp cp = comp(k); size_t N = size_t(1) << cp.nf, W = (N + 63) / 64; int M = 2 + X;
    vector<vector<u64>> R(M + 1, vector<u64>(W, 0));
    u32 g0 = gather(Vl[k].red(za[i]), cp); R[0][g0 >> 6] |= 1ull << (g0 & 63);
    for (int j = 0; j < 20; j++) { u32 g = gather(Vl[k].red(pimg[i][j]), cp);
      for (int m = min(M - 1, j); m >= 0; m--) { const vector<u64>& src = R[m]; vector<u64>& dst = R[m + 1];
        for (size_t w = 0; w < W; w++) { u64 b = src[w]; while (b) { int t = __builtin_ctzll(b); b &= b - 1;
            size_t v = ((w << 6) | t) ^ g; dst[v >> 6] |= 1ull << (v & 63); } } } }
    vector<u64> cls(W, 0); for (int m = 2; m <= M; m++) for (size_t w = 0; w < W; w++) cls[w] |= R[m][w];
    if (cls[0] & 1) { st[i] = k; mdfs(k, X); st[i] = -2; if (overflow) return; }
    if (k < r) for (size_t w = 0; w < W; w++) { u64 b = cls[w]; while (b) { int t = __builtin_ctzll(b); b &= b - 1;
          size_t v = (w << 6) | t; if (!v) continue; u32 x = scatter((u32)v, cp);
          Vl[k + 1] = Vl[k]; Vl[k + 1].add(x); st[i] = k + 1; mdfs(k + 1, X); st[i] = -2; if (overflow) return; } }
  }
  void final(int X) {
    vector<vector<u32>> opt(d); vector<vector<pair<int,u32>>> mopt(d);
    for (int i = 0; i < d; i++) { const Basis& B = Vl[st[i]];
      if (!mflag[i]) { for (int j = 0; j < 20; j++) if (!B.red(s[i][j])) opt[i].push_back(ZC[A[i]] ^ (1u << pts[i][j])); if (opt[i].empty()) return; }
      else { int M = 2 + X; u32 rp[20]; for (int j = 0; j < 20; j++) rp[j] = B.red(pimg[i][j]); u32 z = B.red(za[i]);
        function<void(int,int,u32,u32)> rec = [&](int j, int m, u32 img, u32 e) {
          if (m >= 2 && img == 0) mopt[i].push_back({m, ZC[A[i]] ^ e});
          if (m == M) return;
          for (int t = j; t < 20; t++) rec(t + 1, m + 1, img ^ rp[t], e | (1u << pts[i][t])); };
        rec(0, 0, z, 0); if (mopt[i].empty()) return; } }
    array<u32,30> cols; for (int c = 0; c < 30; c++) cols[c] = ZC[c];
    function<void(int,int)> go = [&](int i, int room) {
      if (overflow) return;
      if (i == d) { if (room == 0) { if (found.size() > 3000000) { overflow = true; return; } found.insert(cols); } return; }
      int c = A[i];
      if (!mflag[i]) { for (u32 v : opt[i]) { cols[c] = v; go(i + 1, room); } }
      else for (auto& pr : mopt[i]) if (pr.first - 2 <= room) { cols[c] = pr.second; go(i + 1, room - (pr.first - 2)); }
      cols[c] = ZC[c]; };
    go(0, X);
  }
  void run() { if (r < 0) return; dfs(0, T - d); }
};

// ---------- orbits under AGL(2,5) ----------
static u64 BIN[31][31];
static u64 rankmask(u32 m) { u64 r = 0; int i = 0; while (m) { int p = __builtin_ctz(m); m &= m - 1; r += BIN[p][i + 1]; i++; } return r; }
static u32 applyperm(u32 m, const array<int,30>& P) { u32 o = 0; while (m) { int c = __builtin_ctz(m); m &= m - 1; o |= 1u << P[c]; } return o; }
static vector<array<int,30>> GALL;
static vector<array<int,30>> generators() {
  auto pt = [](int x, int y) { return 5 * ((x % 5 + 5) % 5) + ((y % 5 + 5) % 5); };
  vector<function<int(int,int)>> maps = {
    [&](int x, int y) { return pt(x + 1, y); }, [&](int x, int y) { return pt(x, y + 1); },
    [&](int x, int y) { return pt(2 * x, y); }, [&](int x, int y) { return pt(x + y, y); }, [&](int x, int y) { return pt(y, x); } };
  vector<array<int,30>> gens;
  for (auto& f : maps) { array<int,30> P;
    for (int c = 0; c < 30; c++) { u32 im = 0; for (int p = 0; p < 25; p++) if (LN[c] >> p & 1) im |= 1u << f(p / 5, p % 5);
      int cc = -1; for (int e = 0; e < 30; e++) if (LN[e] == im) cc = e; if (cc < 0) { fprintf(stderr, "not a line\n"); exit(1); } P[c] = cc; }
    gens.push_back(P); }
  // group order check by closure
  set<array<int,30>> G; array<int,30> id; for (int c = 0; c < 30; c++) id[c] = c; G.insert(id); vector<array<int,30>> fr{id};
  while (!fr.empty()) { vector<array<int,30>> nf; for (auto& g : fr) for (auto& h : gens) { array<int,30> k; for (int c = 0; c < 30; c++) k[c] = h[g[c]];
        if (G.insert(k).second) nf.push_back(k); } fr = nf; }
  fprintf(stderr, "group order on lines %llu\n", (unsigned long long)G.size()); if (G.size() != 12000) exit(2);
  GALL.assign(G.begin(), G.end());
  return gens;
}
static vector<pair<u32,u64>> orbits(int d) {
  auto gens = generators(); u64 N = BIN[30][d];
  vector<u32> par(N); for (u64 i = 0; i < N; i++) par[i] = (u32)i;
  function<u32(u32)> fnd = [&](u32 x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; };
  u32 m = (1u << d) - 1; u64 idx = 0;
  while (true) { for (auto& g : gens) { u64 j = rankmask(applyperm(m, g)); u32 a = fnd((u32)idx), b = fnd((u32)j); if (a != b) par[max(a, b)] = min(a, b); }
    idx++; if (idx == N) break; u32 c = m & -m, rr = m + c; m = (((rr ^ m) >> 2) / c) | rr; }
  unordered_map<u32, pair<u64,u32>> orb; // root -> (size, first mask in colex order)
  m = (1u << d) - 1; idx = 0; vector<pair<u32,u64>> out;
  while (true) { u32 rt = fnd((u32)idx); auto it = orb.find(rt); if (it == orb.end()) orb[rt] = {1, m}; else it->second.first++;
    idx++; if (idx == N) break; u32 c = m & -m, rr = m + c; m = (((rr ^ m) >> 2) / c) | rr; }
  u64 tot = 0; for (auto& kv : orb) { out.push_back({kv.second.second, kv.second.first}); tot += kv.second.first; }
  sort(out.begin(), out.end());
  fprintf(stderr, "d=%d: %llu orbits, total %llu = binom(30,%d) %llu\n", d, (unsigned long long)out.size(), (unsigned long long)tot, d, (unsigned long long)N);
  if (tot != N) exit(3);
  return out;
}

// Orbits by orderly extension (no binom-sized arrays): canonical form = least image over all 12000 group elements,
// computed with per-element byte tables. Level d = canonical forms of (level d-1 rep + one line). Orbit size =
// 12000 / stabilizer; the sizes must add up to binom(30, d).
static FILE* DUMPALL = nullptr;
static vector<pair<u32,u64>> orbits2(int dmax, int threads) {
  generators(); size_t NG = GALL.size();
  vector<u32> tab(NG * 4 * 256);
  for (size_t g = 0; g < NG; g++) for (int k = 0; k < 4; k++) for (int b = 0; b < 256; b++) {
    u32 o = 0; for (int i = 0; i < 8; i++) if (b >> i & 1) { int c = 8 * k + i; if (c < 30) o |= 1u << GALL[g][c]; }
    tab[(g * 4 + k) * 256 + b] = o; }
  auto img = [&](size_t g, u32 m) { const u32* t = &tab[g * 1024]; return t[m & 255] | t[256 + (m >> 8 & 255)] | t[512 + (m >> 16 & 255)] | t[768 + (m >> 24)]; };
  vector<u32> level{0};
  for (int d = 1; d <= dmax; d++) {
    vector<vector<u32>> part(threads); atomic<size_t> nx(0);
    auto w = [&](int id) { while (true) { size_t i = nx++; if (i >= level.size()) return; u32 R = level[i];
        for (int c = 0; c < 30; c++) if (!(R >> c & 1)) { u32 m = R | 1u << c, best = m; for (size_t g = 0; g < NG; g++) { u32 x = img(g, m); if (x < best) best = x; }
          part[id].push_back(best); } } };
    vector<thread> th; for (int t = 0; t < threads; t++) th.emplace_back(w, t); for (auto& t : th) t.join();
    vector<u32> nl; for (auto& p : part) nl.insert(nl.end(), p.begin(), p.end());
    sort(nl.begin(), nl.end()); nl.erase(unique(nl.begin(), nl.end()), nl.end()); level.swap(nl);
    if (DUMPALL) { u64 tot = 0; for (u32 m : level) { u64 st = 0; bool canon = true;
        for (size_t g = 0; g < NG; g++) { u32 x = img(g, m); if (x == m) st++; if (x < m) canon = false; }
        if (!canon || 12000 % st) { fprintf(stderr, "BAD canon\n"); exit(8); }
        fprintf(DUMPALL, "%d %u %llu\n", d, m, (unsigned long long)(12000 / st)); tot += 12000 / st; }
      fprintf(stderr, "level %d: %llu orbits, total %llu = binom %llu\n", d, (unsigned long long)level.size(), (unsigned long long)tot, (unsigned long long)BIN[30][d]);
      if (tot != BIN[30][d]) exit(3); }
  }
  vector<pair<u32,u64>> out(level.size()); u64 tot = 0;
  for (size_t i = 0; i < level.size(); i++) { u32 m = level[i]; u64 st = 0; bool canon = true;
    for (size_t g = 0; g < NG; g++) { u32 x = img(g, m); if (x == m) st++; if (x < m) canon = false; }
    if (!canon || 12000 % st) { fprintf(stderr, "BAD canon\n"); exit(8); }
    out[i] = {m, 12000 / st}; tot += 12000 / st; }
  fprintf(stderr, "d=%d: %llu orbits (orderly), total %llu = binom(30,%d) %llu\n", dmax, (unsigned long long)out.size(), (unsigned long long)tot, dmax, (unsigned long long)BIN[30][dmax]);
  if (tot != BIN[30][dmax]) exit(3);
  return out;
}

int main(int argc, char** argv) {
  for (int j = 0; j < 6; j++) for (int t = 0; t < 5; t++) { u32 m = 0;
    for (int i = 0; i < 25; i++) { int x = i / 5, y = i % 5; int lv = j == 0 ? x : ((j - 1) * x + y) % 5; if (lv == t) m |= 1u << i; }
    LN[5 * j + t] = m; ZC[5 * j + t] = ALL & ~m; }
  for (int n = 0; n <= 30; n++) { BIN[n][0] = 1; for (int k = 1; k <= n; k++) BIN[n][k] = BIN[n - 1][k - 1] + (k <= n - 1 ? BIN[n - 1][k] : 0); }
  if (argc < 4) { fprintf(stderr, "usage\n"); return 1; }
  string mode = argv[1]; int T = atoi(argv[2]); if (getenv("RK")) { RK = atoi(getenv("RK")); fprintf(stderr, "CONTROL rank cap %d\n", RK); }
  vector<pair<u32,u64>> lay; int threads;
  if (mode == "layouts") { threads = atoi(argv[3]); char ln[128]; while (fgets(ln, sizeof ln, stdin)) { unsigned mk; unsigned long long sz = 0; int k = sscanf(ln, "%u %llu", &mk, &sz); if (k >= 1) lay.push_back({mk, k == 2 ? sz : 0}); } }
  else if (mode == "list") { int d = atoi(argv[3]); lay = orbits(d); for (auto& p : lay) printf("%u %llu\n", p.first, (unsigned long long)p.second); return 0; }
  else if (mode == "listall") { DUMPALL = stdout; orbits2(atoi(argv[3]), atoi(argv[4])); return 0; }
  else if (mode == "list2") { int d = atoi(argv[3]); lay = orbits2(d, atoi(argv[4])); for (auto& p : lay) printf("%u %llu\n", p.first, (unsigned long long)p.second); return 0; }
  else if (mode == "orbits2") { int d = atoi(argv[3]); threads = atoi(argv[4]); lay = orbits2(d, threads); }
  else { int d = atoi(argv[3]); threads = atoi(argv[4]); lay = orbits(d); }
  atomic<size_t> nxt(0); mutex mx; long totm = 0, over = 0;
  auto worker = [&]() { while (true) { size_t i = nxt++; if (i >= lay.size()) return;
      auto t0 = chrono::steady_clock::now(); Search S(T, lay[i].first); if (getenv("CAP")) S.cap = atoll(getenv("CAP")); S.run(); double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
      string o; char buf[512];
      for (auto& cols : S.found) {
        if (rank_cols(cols) > RK) { fprintf(stderr, "BAD rank\n"); exit(4); }
        int w = 0, dd = 0; for (int c = 0; c < 30; c++) { u32 e = cols[c] ^ ZC[c]; if (e & ~ZC[c]) { fprintf(stderr, "BAD support\n"); exit(5); } w += __builtin_popcount(e); dd += e != 0; }
        if (w != T || dd != S.d) { fprintf(stderr, "BAD weight\n"); exit(6); }
        int n = snprintf(buf, sizeof buf, "M %d %d %u", T, S.d, lay[i].first); o.append(buf, n);
        for (int c = 0; c < 30; c++) { n = snprintf(buf, sizeof buf, " %u", cols[c]); o.append(buf, n); } o += '\n'; }
      int n = snprintf(buf, sizeof buf, "L %d %d %u %llu %d %lld %llu %d %lld %.2f\n", T, S.d, lay[i].first, (unsigned long long)lay[i].second, S.r, S.leaves, (unsigned long long)S.found.size(), (int)S.overflow, S.nodes, secs);
      o.append(buf, n);
      lock_guard<mutex> g(mx); fputs(o.c_str(), stdout); fflush(stdout); totm += S.found.size(); over += S.overflow; } };
  vector<thread> th; for (int t = 0; t < threads; t++) th.emplace_back(worker); for (auto& t : th) t.join();
  fprintf(stderr, "T=%d layouts %llu matrices %ld overflow %ld\n", T, (unsigned long long)lay.size(), totm, over);
  return over ? 7 : 0;
}
