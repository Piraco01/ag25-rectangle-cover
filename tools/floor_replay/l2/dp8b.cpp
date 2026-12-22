// L2 part 8b (main session, own code): best sum of item values over exactly k items (repetition allowed) whose
// sizes add to exactly b and whose tracked counts add to exactly the targets. Input local8b_jobs.txt:
//   N, then per job: b k charge nt target_1..target_nt ni, followed by ni lines "d w u_1..u_nt".
// Output dp8b.out: one line per job, the best value, or -2^60 if no choice exists (charge is applied by the caller).
// Threads: argument 1 (default 10), Windows BelowNormal priority. Build: g++ -O2 -std=c++17 dp8b.cpp -o dp8b.exe
#include <cstdio>
#include <cstdint>
#include <vector>
#include <thread>
#include <atomic>
#include <algorithm>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
typedef long long ll;
static const ll BAD = -(1LL << 60);
struct Job { int b, k, nt, ni; std::vector<int> tgt, d; std::vector<ll> w; std::vector<std::vector<int>> u; };
static ll solve(const Job& J) {
  int R = 1; std::vector<int> mul(J.nt);
  for (int j = 0; j < J.nt; ++j) { mul[j] = R; R *= J.tgt[j] + 1; }
  // decode every tracked state once
  std::vector<std::vector<int>> dig(R, std::vector<int>(J.nt));
  for (int x = 0; x < R; ++x) for (int j = 0; j < J.nt; ++j) dig[x][j] = x / mul[j] % (J.tgt[j] + 1);
  std::vector<int> step(J.ni);  // offset of each item in the mixed radix
  for (int t = 0; t < J.ni; ++t) { int s = 0; for (int j = 0; j < J.nt; ++j) s += J.u[t][j] * mul[j]; step[t] = s; }
  std::vector<ll> cur((J.b + 1) * R, BAD), nxt;
  cur[0] = 0;
  for (int layer = 0; layer < J.k; ++layer) {
    nxt.assign((J.b + 1) * R, BAD);
    for (int h = 0; h <= J.b; ++h) for (int x = 0; x < R; ++x) {
      ll v = cur[h * R + x]; if (v == BAD) continue;
      for (int t = 0; t < J.ni; ++t) {
        int h2 = h + J.d[t]; if (h2 > J.b) continue;
        bool ok = true; for (int j = 0; j < J.nt; ++j) if (dig[x][j] + J.u[t][j] > J.tgt[j]) { ok = false; break; }
        if (!ok) continue;
        ll& z = nxt[h2 * R + x + step[t]]; if (v + J.w[t] > z) z = v + J.w[t];
      }
    }
    cur.swap(nxt);
  }
  return cur[J.b * R + (R - 1)];
}
int main(int argc, char** argv) {
#ifdef _WIN32
  SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
#endif
  int TH = argc > 1 ? atoi(argv[1]) : 10;
  FILE* f = fopen("local8b_jobs.txt", "r"); if (!f) return 2;
  int N; if (fscanf(f, "%d", &N) != 1) return 3;
  std::vector<Job> jobs(N);
  for (auto& J : jobs) {
    ll charge; if (fscanf(f, "%d %d %lld %d", &J.b, &J.k, &charge, &J.nt) != 4) return 4;
    J.tgt.resize(J.nt); for (auto& t : J.tgt) if (fscanf(f, "%d", &t) != 1) return 5;
    if (fscanf(f, "%d", &J.ni) != 1) return 6;
    J.d.resize(J.ni); J.w.resize(J.ni); J.u.assign(J.ni, std::vector<int>(J.nt));
    for (int t = 0; t < J.ni; ++t) {
      if (fscanf(f, "%d %lld", &J.d[t], &J.w[t]) != 2) return 7;
      for (auto& v : J.u[t]) if (fscanf(f, "%d", &v) != 1) return 8;
    }
  }
  fclose(f);
  std::vector<ll> out(N); std::atomic<int> next(0), done(0);
  auto work = [&]() { for (;;) { int i = next++; if (i >= N) return; out[i] = solve(jobs[i]); int c = ++done; if (c % 2000 == 0) fprintf(stderr, "%d of %d\n", c, N); } };
  std::vector<std::thread> pool; for (int t = 0; t < TH; ++t) pool.emplace_back(work); for (auto& t : pool) t.join();
  FILE* o = fopen("dp8b.out", "w"); for (ll v : out) fprintf(o, "%lld\n", v); fclose(o);
  fprintf(stderr, "done %d\n", N);
  return 0;
}
