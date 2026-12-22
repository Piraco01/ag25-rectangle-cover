// L2 part 6 (main session, own code): exact grouping optimizer for coolman-377's exact-686 kit (682-BASE-PROOF.md 2).
// Shore with N positions, gain t, histogram h (stock of marks). Every position's residual is at most its score s(g),
// and the shore needs total residual >= 55e6, so with all marks as singletons on their own positions and groups
// replacing singletons: sum over groups of loss(g) <= R, where incr_j = s((j)) - s(()),
// loss(g) = sum_{j in g} incr_j + s(()) - s(g) (> 0), R = N s(()) + sum_j incr_j h_j - 55e6.
// Positions: (number of marks) - sum (|g| - 1) <= N. Remaining singles must be admissible ((j) in the domain).
// Maximize savings = sum over groups of sum binom(j+1,2) over all but one largest entry: min M = P - max savings.
// Search: depth-first over a multiset of groups (repeats allowed, groups in a fixed order), pruning with the suffix
// maxima of savings/loss and collapse/loss (an upper bound even for fractional groups). Exact, no node limit.
// Input: grp file (group_prep.py), histograms "H h1..h13" on stdin. Output per histogram: "savings" or -1 (infeasible).
// Usage: grouping grpfile threads < histograms
#include <bits/stdc++.h>
using namespace std; typedef long long ll; typedef __int128 LL;
int N; ll THR = 55000000LL; ll emp;  // env THR / NPOS change threshold and positions ONLY for control_group.py
ll sg[13]; bool adm[13];
struct G { int size, sav; ll score; int c[13]; };
vector<G> groups;
struct Solver {
  int h[13]; ll R; int need; vector<int> idx; vector<ll> loss; vector<int> sav, col; vector<int> bs, bc; // suffix argmax
  ll best; long long nodes = 0;
  bool better(int s1, ll l1, int s2, ll l2) { return (LL)s1 * l2 > (LL)s2 * l1; } // s1/l1 > s2/l2
  void dfs(int i, ll Rl, int sv, int cl) {
    nodes++;
    if (cl >= need) { bool ok = true; for (int j = 0; j < 13; j++) if (h[j] > 0 && !adm[j]) { ok = false; break; } if (ok && sv > best) best = sv; }
    for (int k = i; k < (int)idx.size(); k++) {
      // bounds from suffix k
      int a = bs[k], b = bc[k];
      // savings bound: sv + Rl * sav[a]/loss[a] must exceed best
      if (best >= 0 && cl >= need && (LL)(best + 1 - sv) * loss[a] > (LL)Rl * sav[a]) return;
      if (cl < need && (LL)(need - cl) * loss[b] > (LL)Rl * col[b]) return;
      if (best >= 0 && (LL)(best + 1 - sv) * loss[a] > (LL)Rl * sav[a]) return;
      const G& g = groups[idx[k]]; if (loss[k] > Rl) continue;
      bool fit = true; for (int j = 0; j < 13; j++) if (g.c[j] > h[j]) { fit = false; break; } if (!fit) continue;
      for (int j = 0; j < 13; j++) h[j] -= g.c[j];
      dfs(k, Rl - loss[k], sv + sav[k], cl + col[k]);
      for (int j = 0; j < 13; j++) h[j] += g.c[j];
    }
  }
  ll solve(const int* hh) {
    for (int j = 0; j < 13; j++) h[j] = hh[j];
    R = (ll)N * emp - THR; int marks = 0; for (int j = 0; j < 13; j++) { R += (sg[j] - emp) * h[j]; marks += h[j]; }
    need = max(0, marks - N); best = -1;
    if (R < 0) return -1;
    idx.clear(); loss.clear(); sav.clear(); col.clear();
    vector<tuple<int,ll,int,int>> cand; // ratio-sorted later
    for (int k = 0; k < (int)groups.size(); k++) { const G& g = groups[k]; bool fit = true;
      for (int j = 0; j < 13; j++) if (g.c[j] > h[j]) { fit = false; break; } if (!fit) continue;
      ll l = emp - g.score; for (int j = 0; j < 13; j++) l += (sg[j] - emp) * g.c[j];
      if (l <= 0) { fprintf(stderr, "nonpositive loss\n"); exit(3); }
      if (l > R) continue; cand.push_back({k, l, g.sav, g.size - 1}); }
    sort(cand.begin(), cand.end(), [&](auto& x, auto& y) { LL a = (LL)get<2>(x) * get<1>(y), b = (LL)get<2>(y) * get<1>(x); if (a != b) return a > b; return get<0>(x) < get<0>(y); });
    for (auto& t : cand) { idx.push_back(get<0>(t)); loss.push_back(get<1>(t)); sav.push_back(get<2>(t)); col.push_back(get<3>(t)); }
    int n = idx.size(); bs.assign(n + 1, -1); bc.assign(n + 1, -1);
    for (int k = n - 1; k >= 0; k--) { bs[k] = (bs[k + 1] < 0 || better(sav[k], loss[k], sav[bs[k + 1]], loss[bs[k + 1]])) ? k : bs[k + 1];
      bc[k] = (bc[k + 1] < 0 || better(col[k], loss[k], col[bc[k + 1]], loss[bc[k + 1]])) ? k : bc[k + 1]; }
    // node with no further groups: handled inside dfs (loop does not run)
    if (n == 0) { if (need == 0) { bool ok = true; for (int j = 0; j < 13; j++) if (h[j] > 0 && !adm[j]) ok = false; return ok ? 0 : -1; } return -1; }
    dfs(0, R, 0, 0);
    return best;
  }
};
int main(int argc, char** argv) {
  if (argc < 3) { fprintf(stderr, "usage\n"); return 1; }
  ifstream in(argv[1]); in >> N >> emp; for (int j = 0; j < 13; j++) { string s; in >> s; adm[j] = s != "X"; sg[j] = adm[j] ? stoll(s) : 0; }
  G g; while (in >> g.size >> g.sav >> g.score) { for (int j = 0; j < 13; j++) in >> g.c[j]; groups.push_back(g); }
  if (getenv("THR")) { THR = atoll(getenv("THR")); fprintf(stderr, "CONTROL threshold %lld\n", THR); }
  if (getenv("NPOS")) { N = atoi(getenv("NPOS")); fprintf(stderr, "CONTROL positions %d\n", N); }
  int threads = atoi(argv[2]);
  vector<array<int,13>> H; string tag; while (cin >> tag) { array<int,13> a; for (int j = 0; j < 13; j++) cin >> a[j]; H.push_back(a); }
  vector<ll> res(H.size()); vector<long long> nd(H.size()); atomic<size_t> nx(0);
  auto w = [&]() { Solver S; while (true) { size_t i = nx++; if (i >= H.size()) return; S.nodes = 0; res[i] = S.solve(H[i].data()); nd[i] = S.nodes; } };
  vector<thread> th; for (int t = 0; t < threads; t++) th.emplace_back(w); for (auto& t : th) t.join();
  long long tn = 0; for (size_t i = 0; i < H.size(); i++) { printf("%lld\n", res[i]); tn += nd[i]; }
  fprintf(stderr, "groups %llu histograms %llu nodes %lld\n", (unsigned long long)groups.size(), (unsigned long long)H.size(), tn);
}
