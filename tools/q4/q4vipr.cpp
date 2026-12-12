// q4vipr v2 (v1 kept as git history; v2 adds case fixings: case=FILE with lines "fix j v")
// q4vipr v1 (Piraco01 with Claude, 2026-12-12): a VIPR 1.1 certificate that the plain covering integer program of the
// order-4 board (240 zeros, 6,294 maximal all-zero rectangles, minimise the number of rectangles) has optimum exactly 11.
// Idea of a checkable proof log: coolman-377 (#222671). Format and checker: VIPR by K. Cheung, A. Gleixner, D. Steffy
// (viprchk, scipopt/vipr). LP solver: HiGHS. No symmetry, no case split, no cuts: plain LP branch and bound.
//   upper bound: the known 11-cover (SOL section);
//   lower bound: cutoff OBJ <= 10 (from the solution, { sol }), then branch and bound on x_j <= 0 / x_j >= 1;
//   a leaf whose LP bound is above 10 is closed by exact integer multipliers (duals scaled by 2^32 and rounded):
//   sum_z y_z (cover_z) - D (cutoff) + bound and branching lines = "0 >= R" with R > 0, checked here in exact integers;
//   a leaf where some zero has all its rectangles fixed to 0 is closed by that cover row and the branching lines.
// usage: q4vipr RECTS COVER11 CORESFILE MODE OUT [frontier=N] [maxnodes=N]
//   MODE est: count nodes only (stops at maxnodes); MODE cert: write the certificate to OUT.
// Below-normal priority; workers re-read the cores file between subtrees.
#include "Highs.h"
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <deque>
#include <mutex>
#include <thread>
#include <atomic>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <functional>
using namespace std;
typedef long long ll; typedef __int128 i128;
static int NZ, N; static vector<vector<int>> RZ; static vector<vector<int>> ZR; // rect -> zeros, zero -> rects
static const ll D = 1LL << 32; static const double PRUNE = 10.0 + 1e-5;
static string CORES; static atomic<ll> NODES(0), LEAVES(0), UNCOV(0), MAXN(LLONG_MAX); static atomic<bool> FOUND10(false);
static int cores_now() { FILE* f = fopen(CORES.c_str(), "r"); int c = 1; if (f) { if (fscanf(f, "%d", &c) != 1) c = 1; fclose(f); } return max(1, c); }
static string i128s(i128 v) { if (v == 0) return "0"; bool neg = v < 0; if (neg) v = -v; string s; while (v) { s += char('0' + int(v % 10)); v /= 10; } if (neg) s += '-'; reverse(s.begin(), s.end()); return s; }
struct Fix { int j; int v; };
static vector<int> LO0, UP0;   // case fixings (model bounds): default 0 / 1   // x_j fixed to v (0 or 1) by an asm line at this depth
// A worker: one HiGHS instance; solves a subtree in DFS order; writes the subtree in preorder to a fragment:
//   "B j" branch on x_j (child x_j<=0 first, then x_j>=1), "L p ref:lam ..." leaf; refs: g<i> global index, a<d> the
//   asm line at depth d of the path (whatever its sense, fixed by the path), "c" the cutoff line.
struct Worker {
    Highs h; vector<int> lo, up; vector<Fix> path; FILE* out = nullptr; bool cert = false;
    void init() {
        h.setOptionValue("output_flag", false); h.setOptionValue("threads", 1);
        HighsLp lp; lp.num_col_ = N; lp.num_row_ = NZ; lp.col_cost_.assign(N, 1.0); lp.col_lower_.assign(N, 0.0); lp.col_upper_.assign(N, 1.0);
        lp.row_lower_.assign(NZ, 1.0); lp.row_upper_.assign(NZ, kHighsInf); lp.a_matrix_.format_ = MatrixFormat::kColwise;
        lp.a_matrix_.start_.push_back(0);
        for (int j = 0; j < N; j++) { for (int z : RZ[j]) { lp.a_matrix_.index_.push_back(z); lp.a_matrix_.value_.push_back(1.0); } lp.a_matrix_.start_.push_back((int)lp.a_matrix_.index_.size()); }
        h.passModel(lp); lo = LO0; up = UP0; for (int j = 0; j < N; j++) if (lo[j] != 0 || up[j] != 1) h.changeColBounds(j, lo[j], up[j]);
    }
    void setfix(int j, int v) { if (v == 0) up[j] = 0; else lo[j] = 1; h.changeColBounds(j, lo[j], up[j]); }
    void unfix(int j) { lo[j] = LO0[j]; up[j] = UP0[j]; h.changeColBounds(j, lo[j], up[j]); }
    int asm_depth(int j) { for (int d = (int)path.size() - 1; d >= 0; d--) if (path[d].j == j) return d; return -1; }
    // returns: 0 closed (leaf written), 1 branch on *bj
    int node(int* bj) {
        NODES++;
        for (int z = 0; z < NZ; z++) {          // a zero whose rectangles are all fixed to 0
            bool dead = true; for (int j : ZR[z]) if (up[j]) { dead = false; break; }
            if (!dead) continue;
            UNCOV++; LEAVES++;
            if (cert) { fprintf(out, "L %d g%d:1", (int)ZR[z].size() + 1, 2 * N + z); for (int j : ZR[z]) { int d = asm_depth(j); if (d >= 0) fprintf(out, " a%d:-1", d); else fprintf(out, " g%d:-1", N + j); } fputc('\n', out); }
            return 0;
        }
        h.run();
        if (h.getModelStatus() != HighsModelStatus::kOptimal) { fprintf(stderr, "LP status %d at depth %d\n", (int)h.getModelStatus(), (int)path.size()); exit(3); }
        double obj = h.getInfo().objective_function_value; const HighsSolution& s = h.getSolution();
        if (obj > PRUNE) {
            vector<ll> y(NZ); for (int z = 0; z < NZ; z++) { double v = s.row_dual[z]; y[z] = v > 0 ? (ll)(v * (double)D) : 0; }
            i128 R = -(i128)10 * D; for (int z = 0; z < NZ; z++) R += y[z];
            vector<ll> dj(N);
            for (int j = 0; j < N; j++) { i128 c = 0; for (int z : RZ[j]) c += y[z]; i128 d = c - D; dj[j] = (ll)d;
                if (d > 0) R -= d * up[j]; else if (d < 0) R += (-d) * lo[j]; }
            if (R > 0) {
                LEAVES++;
                if (cert) {
                    int p = 1; for (int z = 0; z < NZ; z++) if (y[z]) p++; for (int j = 0; j < N; j++) if (dj[j]) p++;
                    fprintf(out, "L %d c:%s", p, i128s(-(i128)D).c_str());
                    for (int z = 0; z < NZ; z++) if (y[z]) fprintf(out, " g%d:%lld", 2 * N + z, y[z]);
                    for (int j = 0; j < N; j++) {
                        ll d = dj[j]; if (!d) continue;
                        // d > 0: lambda = -d on an L line x_j <= u (global upper bound, or asm x_j <= 0);
                        // d < 0: lambda = -d on a G line x_j >= l (global lower bound, or asm x_j >= 1)
                        if (d > 0) { int ad = up[j] == 0 ? asm_depth(j) : -1; if (ad >= 0) fprintf(out, " a%d:%lld", ad, -d); else fprintf(out, " g%d:%lld", N + j, -d); }
                        else { int ad = lo[j] == 1 ? asm_depth(j) : -1; if (ad >= 0) fprintf(out, " a%d:%lld", ad, -d); else fprintf(out, " g%d:%lld", j, -d); }
                    }
                    fputc('\n', out);
                }
                return 0;
            }
        }
        // branch: the free variable with the largest fractional value; an integral LP point here would be a 10-cover
        int best = -1; double bv = -1;
        for (int j = 0; j < N; j++) { if (lo[j] == up[j]) continue; double v = s.col_value[j]; if (v > 1e-6 && v < 1 - 1e-6 && v > bv) { bv = v; best = j; } }
        if (best < 0) {   // integral LP point with value <= 10 + 1e-5: check it as a cover
            vector<int> sel; for (int j = 0; j < N; j++) if (s.col_value[j] > 0.5) sel.push_back(j);
            if ((int)sel.size() <= 10) { FOUND10 = true; fprintf(stderr, "INTEGRAL POINT with %d rectangles\n", (int)sel.size()); exit(4); }
            for (int j = 0; j < N; j++) if (lo[j] != up[j]) { best = j; break; }   // numerical corner: branch anyway
        }
        *bj = best; return 1;
    }
    void dfs() {
        if (NODES >= MAXN) return;
        int j; if (!node(&j)) return;
        if (cert) fprintf(out, "B %d\n", j);
        for (int v = 0; v < 2; v++) { path.push_back({j, v}); setfix(j, v); dfs(); unfix(j); path.pop_back(); if (NODES >= MAXN) return; }
    }
};
int main(int argc, char** argv) {
    if (argc < 6) { fprintf(stderr, "usage: q4vipr RECTS COVER11 CORESFILE est|cert OUTP [frontier=N] [maxnodes=N]\n"); return 1; }
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
    CORES = argv[3]; bool cert = string(argv[4]) == "cert"; string OUTP = argv[5]; int FRONT = 64;
    for (int i = 6; i < argc; i++) { string a = argv[i]; if (a.rfind("frontier=", 0) == 0) FRONT = atoi(a.c_str() + 9); if (a.rfind("maxnodes=", 0) == 0) MAXN = atoll(a.c_str() + 9); }
    { ifstream f(argv[1]); f >> NZ >> N; RZ.assign(N, {}); ZR.assign(NZ, {}); string line; getline(f, line);
      for (int j = 0; j < N; j++) { getline(f, line); istringstream is(line); int z; while (is >> z) { RZ[j].push_back(z); ZR[z].push_back(j); } } }
    LO0.assign(N, 0); UP0.assign(N, 1); string CASEF;
    for (int i = 6; i < argc; i++) { string a = argv[i]; if (a.rfind("case=", 0) == 0) CASEF = a.substr(5); }
    if (!CASEF.empty()) { ifstream f(CASEF); string w; int j, v, nf = 0; while (f >> w >> j >> v) { if (w != "fix" || j < 0 || j >= N || (v != 0 && v != 1)) { fprintf(stderr, "bad case line\n"); return 2; } if (v) LO0[j] = 1; else UP0[j] = 0; nf++; }
      printf("case %s: %d fixings\n", CASEF.c_str(), nf); }
    vector<int> cov; { ifstream f(argv[2]); string w; while (f >> w) { bool num = !w.empty() && all_of(w.begin(), w.end(), ::isdigit); if (num && w.find('=') == string::npos) cov.push_back(stoi(w)); } }
    // the cover file is "RESULT K=11 FOUND cover: j1 ... j11": keep the numbers after "cover:"
    { ifstream f(argv[2]); string all((istreambuf_iterator<char>(f)), istreambuf_iterator<char>()); size_t p = all.find("cover:"); cov.clear(); if (p != string::npos) { istringstream is(all.substr(p + 6)); int j; while (is >> j) cov.push_back(j); } }
    { vector<int> c(NZ, 0); for (int j : cov) for (int z : RZ[j]) c[z]++; int un = 0; for (int z = 0; z < NZ; z++) if (!c[z]) un++;
      printf("board: %d zeros, %d rectangles; known cover: %d rectangles, %d zeros uncovered\n", NZ, N, (int)cov.size(), un);
      if (un || cov.size() != 11) { fprintf(stderr, "the known cover is not an 11-cover\n"); return 2; } }
    auto t0 = chrono::steady_clock::now();
    // top part: BFS in the main thread until FRONT open nodes; record the top tree for the assembly
    struct TNode { vector<Fix> path; int kind = -1; int j = -1; int c0 = -1, c1 = -1; string leaf; int frag = -1; };
    vector<TNode> T; T.push_back({}); deque<int> open{0};
    Worker top; top.init(); top.cert = cert;
    while (!open.empty() && (int)open.size() < FRONT) {
        int id = open.front(); open.pop_front();
        top.path = T[id].path; for (auto& f : T[id].path) top.setfix(f.j, f.v);
        FILE* mf = cert ? tmpfile() : nullptr; top.out = mf; string leaftxt;
        int j; int r = top.node(&j);
        if (mf) { fflush(mf); long L = ftell(mf); rewind(mf); leaftxt.resize(L); if (L && fread(&leaftxt[0], 1, L, mf) != (size_t)L) exit(5); fclose(mf); }
        for (auto& f : T[id].path) top.unfix(f.j);
        if (r == 0) { T[id].kind = 0; if (cert) T[id].leaf = leaftxt; }
        else { T[id].kind = 1; T[id].j = j; for (int v = 0; v < 2; v++) { TNode c; c.path = T[id].path; c.path.push_back({j, v}); T.push_back(c); int cid = (int)T.size() - 1; (v ? T[id].c1 : T[id].c0) = cid; open.push_back(cid); } }
    }
    vector<int> fr(open.begin(), open.end()); for (size_t i = 0; i < fr.size(); i++) T[fr[i]].frag = (int)i;
    printf("top tree: %d nodes, frontier %d\n", (int)T.size(), (int)fr.size()); fflush(stdout);
    atomic<int> next(0); mutex mu; vector<thread> th; int nth = max(1, cores_now());
    for (int t = 0; t < nth; t++) th.emplace_back([&, t]() {
        Worker w; w.init(); w.cert = cert;
        while (true) {
            int i = next++; if (i >= (int)fr.size()) break;
            TNode& tn = T[fr[i]]; w.path = tn.path; for (auto& f : tn.path) w.setfix(f.j, f.v);
            string fn = OUTP + ".frag" + to_string(i); if (cert) w.out = fopen(fn.c_str(), "w");
            w.dfs();
            if (cert) fclose(w.out);
            for (auto& f : tn.path) w.unfix(f.j);
            lock_guard<mutex> g(mu); double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
            printf("subtree %d/%d done: nodes %lld leaves %lld (uncovered-zero leaves %lld), %.1fs\n", i + 1, (int)fr.size(), (ll)NODES, (ll)LEAVES, (ll)UNCOV, s); fflush(stdout);
        } });
    for (auto& x : th) x.join();
    double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    if (NODES >= MAXN) { printf("STOPPED at maxnodes: nodes %lld leaves %lld, %.1fs\n", (ll)NODES, (ll)LEAVES, secs); return 0; }
    printf("RESULT tree: nodes %lld, leaves %lld (uncovered-zero %lld), %.1fs, %d threads\n", (ll)NODES, (ll)LEAVES, (ll)UNCOV, secs, nth);
    if (!cert) return 0;
    // ---- assembly: VIPR 1.1 file ----
    // global constraints: 0..N-1 x_j >= 0; N..2N-1 x_j <= 1; 2N..2N+NZ-1 cover rows. DER starts at M = 2N+NZ: cutoff.
    // sizes: leaf 1 line; branch: asm0 + child0 + asm1 + child1 + uns.
    // Fragments are read twice: once for subtree sizes, once to write.
    auto fragsize = [&](int i) { ifstream f(OUTP + ".frag" + to_string(i)); string l; ll n = 0; while (getline(f, l)) n += (l[0] == 'B') ? 3 : 1; return n; };
    vector<ll> fsz(fr.size()); for (size_t i = 0; i < fr.size(); i++) fsz[i] = fragsize((int)i);
    vector<ll> tsz(T.size());
    for (int id = (int)T.size() - 1; id >= 0; id--) { if (T[id].frag >= 0) tsz[id] = fsz[T[id].frag]; else if (T[id].kind == 0) tsz[id] = 1; else tsz[id] = 3 + tsz[T[id].c0] + tsz[T[id].c1]; }
    ll M = 2LL * N + NZ, DERN = 1 + tsz[0];
    FILE* o = fopen(OUTP.c_str(), "w");
    fprintf(o, "%% order-4 board: the plain covering integer program has optimum 11. q4vipr v1 (Piraco01 with Claude);\n%% proof-log idea: coolman-377; format and checker: VIPR (Cheung, Gleixner, Steffy).\nVER 1.1\nVAR %d\n", N);
    for (int j = 0; j < N; j++) fprintf(o, "x%d%c", j, (j % 20 == 19 || j == N - 1) ? '\n' : ' ');
    fprintf(o, "INT %d\n", N); for (int j = 0; j < N; j++) fprintf(o, "%d%c", j, (j % 30 == 29 || j == N - 1) ? '\n' : ' ');
    fprintf(o, "OBJ min\n%d", N); for (int j = 0; j < N; j++) fprintf(o, " %d 1", j); fprintf(o, "\n");
    fprintf(o, "CON %lld %d\n", M, 2 * N);
    for (int j = 0; j < N; j++) fprintf(o, "lo%d G 0 1 %d 1\n", j, j);
    for (int j = 0; j < N; j++) fprintf(o, "up%d L 1 1 %d 1\n", j, j);
    for (int z = 0; z < NZ; z++) { fprintf(o, "z%d G 1 %d", z, (int)ZR[z].size()); for (int j : ZR[z]) fprintf(o, " %d 1", j); fprintf(o, "\n"); }
    fprintf(o, "RTP range 11 11\nSOL 1\ncover11 11"); for (int j : cov) fprintf(o, " %d 1", j); fprintf(o, "\n");
    fprintf(o, "DER %lld\n", DERN);
    ll cut = M; fprintf(o, "cut L 10 OBJ { sol } -1\n");
    ll line = M + 1; vector<ll> asmidx(4096, -1);   // asm line index per depth
    auto leafline = [&](const string& s, ll last) {   // "L p ref:lam ..." -> "0 >= 1" by { lin ... }
        istringstream is(s); string tag; int p; is >> tag >> p; fprintf(o, "f%lld G 1 0 { lin %d", line, p);
        string t; int k = 0;
        while (is >> t) { size_t c = t.find(':'); string r = t.substr(0, c), lam = t.substr(c + 1); ll idx;
            if (r == "c") idx = cut; else if (r[0] == 'g') idx = atoll(r.c_str() + 1); else { int d = atoi(r.c_str() + 1); idx = asmidx[d]; if (idx < 0) { fprintf(stderr, "unresolved asm depth %d\n", d); exit(6); } }
            fprintf(o, " %lld %s", idx, lam.c_str()); k++; }
        if (k != p) { fprintf(stderr, "leaf term count %d != %d\n", k, p); exit(6); }
        fprintf(o, " } %lld\n", last); return line++;
    };
    auto branch_open = [&](int depth, int j, int v, ll last) {   // asm line x_j <= 0 (v=0) or x_j >= 1 (v=1)
        if (v == 0) fprintf(o, "a%lld L 0 1 %d 1 { asm } %lld\n", line, j, last); else fprintf(o, "b%lld G 1 1 %d 1 { asm } %lld\n", line, j, last);
        asmidx[depth] = line; return line++;
    };
    auto unsline = [&](ll i0, ll a0, ll i1, ll a1, ll last) { fprintf(o, "u%lld G 1 0 { uns %lld %lld %lld %lld } %lld\n", line, i0, a0, i1, a1, last); return line++; };
    // fragment: pass 1 = sizes of its branch nodes in preorder; pass 2 = write
    function<ll(istream&, vector<ll>&)> fsizes = [&](istream& in, vector<ll>& bs) -> ll {
        string l; if (!getline(in, l)) { fprintf(stderr, "fragment ended early\n"); exit(7); }
        if (l[0] == 'L') return 1;
        size_t slot = bs.size(); bs.push_back(0); ll s0 = fsizes(in, bs); ll s1 = fsizes(in, bs); bs[slot] = 3 + s0 + s1; return bs[slot];
    };
    function<ll(istream&, const vector<ll>&, size_t&, int, ll)> femit = [&](istream& in, const vector<ll>& bs, size_t& bi, int depth, ll last) -> ll {
        string l; getline(in, l);
        if (l[0] == 'L') return leafline(l, last);
        int j = atoi(l.c_str() + 2); ll uns = line + bs[bi++] - 1;
        ll a0 = branch_open(depth, j, 0, uns); ll i0 = femit(in, bs, bi, depth + 1, uns);
        ll a1 = branch_open(depth, j, 1, uns); ll i1 = femit(in, bs, bi, depth + 1, uns);
        ll u = unsline(i0, a0, i1, a1, last); if (u != uns) { fprintf(stderr, "size mismatch in fragment\n"); exit(8); } return u;
    };
    function<ll(int, ll)> temit = [&](int id, ll last) -> ll {
        int depth = (int)T[id].path.size();
        if (T[id].frag >= 0) {
            string fn = OUTP + ".frag" + to_string(T[id].frag); vector<ll> bs;
            { ifstream f(fn); fsizes(f, bs); }
            ifstream f(fn); size_t bi = 0; return femit(f, bs, bi, depth, last);
        }
        if (T[id].kind == 0) return leafline(T[id].leaf, last);
        ll uns = line + tsz[id] - 1; int j = T[id].j;
        ll a0 = branch_open(depth, j, 0, uns); ll i0 = temit(T[id].c0, uns);
        ll a1 = branch_open(depth, j, 1, uns); ll i1 = temit(T[id].c1, uns);
        ll u = unsline(i0, a0, i1, a1, last); if (u != uns) { fprintf(stderr, "size mismatch in top tree\n"); exit(8); } return u;
    };
    temit(0, -1);
    fclose(o);
    if (line != M + DERN) { fprintf(stderr, "DER count mismatch: wrote %lld, declared %lld\n", line - M, DERN); return 9; }
    for (size_t i = 0; i < fr.size(); i++) remove((OUTP + ".frag" + to_string(i)).c_str());
    printf("certificate written: %s (%lld derived lines)\n", OUTP.c_str(), DERN);
    return 0;
}
