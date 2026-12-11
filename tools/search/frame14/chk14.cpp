// chk14: exact multithreaded check of inequality (P) of a K=14 profile-LP certificate (called by verify14.py).
// Written separately from price14.cpp (no shared code): profiles by recursion from the LAST shape, heavy-cell options
// by explicit enumeration of sub-multisets, patterns by recursion over available weights, the class-packing minimum
// class by class (memoised), and every comparison in exact 128-bit integers.
// Input file: "K cap budget emax0 emax1 n" / n x "h w" / "L0 L1" (lam in 1e-6) / 2 lines of n pays (1e-6) /
//             "BN0 BD0 BN1 BD1" (v2: base[s] * 1e6 = BN/BD exactly, BD > 0) / "T" / T x "charge(1e-6) c_1..c_n".   argv[2] = cores file.
// Output: per side "SIDE s profiles P patterns Q ok|FAIL worst W" (W = max of (P) LHS - base, as a double).
// Checked per point / line: every multiset cfg of shapes through it (count <= K, deficit <= budget, widths in
// [zeros, zeros + emax]); every multiset of heavy cells (weight w = m - 1 >= 2, m <= K, each with a tag = sub-multiset
// of cfg of size m whose other-side widths fit one opposite line: <= zeros + emax there), the other excess in cells of
// weight 1, at most `zeros` cells in all. Tag value: -sgn * charge (0 if uncharged); per weight the best tag is used.
#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
typedef long long ll; typedef __int128 LL;
static int K, CAP, C2, BUD, EM[2], NS, ALO, AHI; static vector<int> HH, WW; static ll LAM[2]; static LL BN[2], BD[2]; static vector<ll> PAY[2];
static const int Z[2] = {24, 20};
static map<vector<int>, ll> CH;   // charge per tag (1e-6 units)
static string CORES;
static LL parseLL(const char* t) { bool neg = *t == '-'; if (neg || *t == '+') t++; if (!*t) { fprintf(stderr, "chk14: bad number\n"); exit(2); } LL v = 0;
    for (; *t; t++) { if (*t < '0' || *t > '9') { fprintf(stderr, "chk14: bad number\n"); exit(2); } v = v * 10 + (*t - '0');
        if (v > ((LL)1 << 100)) { fprintf(stderr, "chk14: number too large\n"); exit(2); } }
    return neg ? -v : v; }   // v2: exact 128-bit base fractions
static int wd(int i, int s) { return s == 0 ? WW[i] : HH[i]; }
// ---- class-packing minimum: classes one at a time, each takes <= 4 cells; memo on (remaining multiset, classes left)
static map<pair<vector<int>, int>, ll> MEMO;
static ll packMin(const vector<int>& cnt, int k) {   // cnt[v] = number of cells of weight v (v = 1..13)
    int cells = 0; for (int v = 1; v < (int)cnt.size(); v++) cells += cnt[v];
    if (cells == 0) return 0; if (cells > 4 * k) return LLONG_MAX;
    auto key = make_pair(cnt, k); auto it = MEMO.find(key); if (it != MEMO.end()) return it->second;
    int top = 0; for (int v = (int)cnt.size() - 1; v >= 1; v--) if (cnt[v]) { top = v; break; }
    ll best = LLONG_MAX; vector<int> take(cnt.size(), 0);
    // this class contains one cell of the largest weight (canonical) plus up to 3 more of any weights
    function<void(int, int, int)> rec = [&](int v, int room, int sum) {
        if (v == 0) {
            vector<int> rest = cnt; for (size_t j = 0; j < cnt.size(); j++) rest[j] -= take[j];
            ll r = packMin(rest, k - 1); if (r != LLONG_MAX) best = min(best, r + (ll)sum * sum); return;
        }
        int avail = cnt[v] - take[v];
        for (int x = 0; x <= min(avail, room); x++) { take[v] += x; rec(v - 1, room - x, sum + x * v); take[v] -= x; }
    };
    take[top] = 1; rec((int)cnt.size() - 1, 3, top); take[top] = 0;
    MEMO[key] = best; return best;
}
// exact g = num/den: rows with classes, columns plain (see frame14-maths)
static void gRow(int E, ll q, ll m, LL& num, LL& den) { LL T = (LL)14400 * q - (LL)2880 * m + (LL)5 * E * E; num = 5 * T - (LL)625 * E * E; den = 72000 + (LL)6000 * E + T; }
static void gCol(int F, ll q, LL& num, LL& den) { LL T = (LL)14400 * q - (LL)570 * F * F; num = 25 * T - (LL)3750 * F * F; den = 360000 + (LL)36000 * F + 6 * T; }
static map<pair<vector<int>, int>, ll> PM;   // (heavy parts desc, ones) -> packMin, filled before the threads start
static void allParts(int s, int rem, int mx, vector<int>& acc, int a, vector<vector<int>>& out) {
    if ((int)acc.size() > Z[s]) return; out.push_back(acc);
    for (int w = min(rem, mx); w >= 2; w--) { acc.push_back(w); allParts(s, rem - w, w, acc, a + w, out); acc.pop_back(); }
}
struct Res { ll profiles = 0, patterns = 0, fails = 0; long double worst = -1e300L; };
static void checkProfile(int s, const vector<int>& cfg, int e, Res& R) {
    int o = 1 - s; int lim = Z[o] + EM[o]; ll sgn = s ? 1 : -1;
    // best tag value per weight, by explicit enumeration of sub-multisets
    vector<ll> bu(K + 1, LLONG_MIN); vector<int> sub(NS, 0);
    function<void(int, int, int)> en = [&](int i, int m, int ow) {
        if (i == NS) {
            if (m >= 3 && m - 1 <= e) { auto it = CH.find(sub); ll u = it == CH.end() ? 0 : -sgn * it->second; bu[m - 1] = max(bu[m - 1], u); }
            return;
        }
        for (int v = 0; v <= cfg[i] && m + v <= K && ow + v * wd(i, o) <= lim; v++) { sub[i] = v; en(i + 1, m + v, ow + v * wd(i, o)); }
        sub[i] = 0;
    };
    en(0, 0, 0);
    ll P = 0; for (int i = 0; i < NS; i++) P += cfg[i] * PAY[s][i];
    vector<int> parts;
    function<void(int, int, ll)> pat = [&](int rem, int mx, ll U) {   // rem = excess not yet in heavy cells
        int ones = rem; int cells = (int)parts.size() + ones;
        if (cells <= Z[s]) {
            ll q = ones; for (int w : parts) q += (ll)w * w; LL num, den;
            if (s == 0) { ll m = PM.at(make_pair(parts, ones)); if (m == LLONG_MAX) goto next; gRow(e, q, m, num, den); }
            else gCol(e, q, num, den);
            R.patterns++;
            { if (den <= 0) { R.fails++; goto next; }
              LL lhs = ((LL)LAM[s] * num + (LL)(U - P) * den) * BD[s], rhs = BN[s] * den;   // v2: exact, no rounding
              if (lhs > rhs) R.fails++;
              long double v = (long double)LAM[s] * (long double)num / (1e6L * (long double)den) + (long double)(U - P) / 1e6L - (long double)BN[s] / ((long double)BD[s] * 1e6L);
              if (v > R.worst) R.worst = v; }
        }
        next:
        for (int w = min(rem, mx); w >= 2; w--) if (bu[w] != LLONG_MIN) { parts.push_back(w); pat(rem - w, w, U + bu[w]); parts.pop_back(); }
    };
    pat(e, K - 1, 0); R.profiles++;
}
int main(int argc, char** argv) {
#ifdef _WIN32
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
    if (argc < 3) { fprintf(stderr, "usage: chk14 INPUT CORESFILE\n"); return 2; }
    CORES = argv[2]; FILE* f = fopen(argv[1], "r"); if (!f) return 2;
    if (fscanf(f, "%d %d %d %d %d %d %d %d %d", &K, &CAP, &C2, &BUD, &EM[0], &EM[1], &NS, &ALO, &AHI) != 9) return 2;
    HH.resize(NS); WW.resize(NS); for (int i = 0; i < NS; i++) if (fscanf(f, "%d %d", &HH[i], &WW[i]) != 2) return 2;
    if (fscanf(f, "%lld %lld", &LAM[0], &LAM[1]) != 2) return 2;
    for (int s = 0; s < 2; s++) { PAY[s].resize(NS); for (int i = 0; i < NS; i++) if (fscanf(f, "%lld", &PAY[s][i]) != 1) return 2; }
    for (int s = 0; s < 2; s++) { char a[64], b[64]; if (fscanf(f, "%63s %63s", a, b) != 2) return 2; BN[s] = parseLL(a); BD[s] = parseLL(b);
        if (BD[s] <= 0) { fprintf(stderr, "chk14: base denominator must be > 0\n"); return 2; } }
    int T; if (fscanf(f, "%d", &T) != 1) return 2;
    for (int t = 0; t < T; t++) { ll v; vector<int> c(NS); if (fscanf(f, "%lld", &v) != 1) return 2; for (int i = 0; i < NS; i++) if (fscanf(f, "%d", &c[i]) != 1) return 2; CH[c] = v; }
    fclose(f);
    // profiles, enumerated from the last shape backwards
    vector<pair<vector<int>, int>> PR[2];
    for (int s = 0; s < 2; s++) {
        vector<int> cfg(NS, 0);
        function<void(int, int, int, int, int)> g = [&](int i, int w, int cost, int cnt, int nt) {
            if (i < 0) { if (w >= Z[s] && w <= Z[s] + EM[s]) PR[s].push_back({cfg, w - Z[s]}); return; }
            int ar = HH[i] * WW[i], top = ar == CAP ? 1 : 0, c = top ? 0 : C2 - ar;
            for (int v = 0; w + v * wd(i, s) <= Z[s] + EM[s] && cost + v * c <= BUD && cnt + v <= K && nt + v * top <= AHI; v++) {
                cfg[i] = v; g(i - 1, w + v * wd(i, s), cost + v * c, cnt + v, nt + v * top); }
            cfg[i] = 0;
        };
        g(NS - 1, 0, 0, 0, 0);
    }
    // class-packing table for every (heavy parts, ones) a point pattern can use
    { vector<vector<int>> parts; vector<int> acc; allParts(0, EM[0], K - 1, acc, 0, parts);
      for (auto& p : parts) { int a = 0; for (int w : p) a += w;
          for (int ones = 0; a + ones <= EM[0] && (int)p.size() + ones <= Z[0]; ones++) {
              vector<int> cnt(K, 0); for (int w : p) cnt[w]++; cnt[1] += ones; PM[make_pair(p, ones)] = packMin(cnt, 6); } }
      fprintf(stderr, "chk14: packing table %zu entries (memo %zu)\n", PM.size(), MEMO.size()); }
    int hw = (int)thread::hardware_concurrency(), th = hw - 1;
    { FILE* c = fopen(CORES.c_str(), "r"); if (c) { int v; if (fscanf(c, "%d", &v) == 1) th = v; fclose(c); } }
    th = max(1, min(th, hw - 1));
    for (int s = 0; s < 2; s++) {
        vector<Res> R(th); atomic<size_t> nxt(0);
        auto work = [&](int id) { for (;;) { size_t j = nxt++; if (j >= PR[s].size()) break; checkProfile(s, PR[s][j].first, PR[s][j].second, R[id]); } };
        vector<thread> TT; for (int t = 0; t < th; t++) TT.emplace_back(work, t); for (auto& t : TT) t.join();
        Res A; for (auto& r : R) { A.profiles += r.profiles; A.patterns += r.patterns; A.fails += r.fails; A.worst = max(A.worst, r.worst); }
        printf("SIDE %d profiles %lld patterns %lld %s worst %.9Lf threads %d\n", s, A.profiles, A.patterns, A.fails ? "FAIL" : "ok", A.worst, th); fflush(stdout);
    }
    return 0;
}
