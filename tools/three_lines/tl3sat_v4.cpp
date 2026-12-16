// tl3sat.cpp v4 (2026-12-15: type profiles for t = 1 and t = 4 too; four-line type order 0 1 2 3 01 02 03 12 13 23 012 013 023 123 0123 as in lizthegrey's case lists; t = 2, 3 CNFs unchanged) v3 (2026-12-15: split + symmetry for t = 3 profiles, see "v3" below; v2: type profiles for t = 2 too, types 1, 2, 12; v1: memory gate and disk gate added before the first real run): rows of t parallel lines of the 25 x 30 AG(2,5) non-incidence matrix.
// Encoder, symmetry checks, type profiles, and a threaded batch runner: CaDiCaL with LRAT proofs, each proof checked
// by drat-trim's lrat-check, every SAT answer checked as a cover by our own bit-mask checker.
//
// Authors and roles:
//   - Question and the c(U) table: lizthegrey (#222671, discussioncomment-20413236, 2026-12-15), building on Fabnil's
//     read sets S(p) (#37904). The type split and normal form: lizthegrey (discussioncomment-20414093).
//   - Open obligation this tool serves ("checked refutations"): lizthegrey, coolman-377, TheLarkInn (#222671).
//   - This encoder, checks and runner: Claude (AI), working with Piraco01 (lead). Written from the definition, not from
//     anyone's files. We run every profile (no filters), so the result does not use the two-line bound or any census.
//   - v2, two-line profiles (1,1,8) etc.: the two-line rule is lizthegrey's (found by computation over all 302 two-line runs, 13:29 UTC post in
//     their thread), hand reductions coolman-377, (1,1,8) flagged by coolman-377 and refuted by lizthegrey's solver run (20426123).
//   - v3, the split on the first rectangle's row sets on two of its lines and lex-leader symmetry breaking with maps
//     that also permute the lines: method described by lizthegrey (#222671, discussioncomment-20426123, 15:40 UTC).
//     Our implementation and soundness argument are written from that description, not from their files.
//   - Tools used: CaDiCaL 2.1.2 (Biere et al.), lrat-check from drat-trim (Heule, Wetzler, Hunt; Kiesl-Reiter et al.).
//
// Board: ROWS5[p] = mask of the lines through point p (bit set = incidence = a one entry). A zero entry (p, l): p not on l.
// U = the points of t lines of one parallel class (the first t lines of the class of line 0, in index order).
// Normal form (lizthegrey step 1): a rectangle is a row set S inside U, with columns = every line that misses S.
// Variables per rectangle k < K: x[p,k] (p in S_k), m[l,k] (l is a column of k; only m -> "l misses S_k" is forced),
// y[p,l,k] (k covers zero (p,l)): y -> x, y -> m; per zero (p,l): OR_k y. With a type profile (t = 3): rectangle k of
// type T has a row on each line of T and none on the others; equal types in non-decreasing lex order of row vectors.
// Padding: a cover with fewer than K rectangles is padded by repeats (allowed: equal row vectors are allowed).
//
// Build: g++ -O2 -std=c++17 tl3sat.cpp -static -pthread -o tl3sat.exe
// Commands:
//   tl3sat.exe selftest                          S3 maps, triple isomorphisms, profile counts (exact checks)
//   tl3sat.exe cnf t K [c1,..,c7] out.cnf        write one CNF
//   tl3sat.exe jobs K out.jobs                   one job per S3 orbit of 7-count profiles summing to K (t = 3)
//   tl3sat.exe batch jobs outdir coresfile       run jobs: resumable (outdir/results.csv), stop file outdir/STOP,
//                                                cores file re-read every 5 s, below-normal priority (inherited by
//                                                the solver and checker processes)
#include <bits/stdc++.h>
#include <windows.h>
using namespace std;
typedef unsigned long long u64;

static const unsigned ROWS5[25] = {34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,
    68227344,138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,
    553914433,538452098,539017476,541132296,545392688};
static const int NP = 25, NL = 30;
static unsigned LINEPTS[NL];            // 25-bit mask of the points on line l
static vector<int> CLASSES[6];
static string SOLVER = "D:\\pnp\\runs\\symsearch\\sat\\tools\\cadical_stack1g.exe";
static string CHECKER = "D:\\pnp\\ext\\drat-trim-build\\lrat-check.exe";
static string SHA = "\"C:\\Program Files\\Git\\usr\\bin\\sha256sum.exe\"";
static string GZIP = "\"C:\\Program Files\\Git\\usr\\bin\\gzip.exe\"";
static const unsigned TYPEMASK[7] = {1, 2, 4, 3, 5, 6, 7};   // types 1, 2, 3, 12, 13, 23, 123 as masks over the 3 lines
static const unsigned TYPEMASK2[3] = {1, 2, 3};               // t = 2 (v2): types 1, 2, 12 as masks over the 2 lines
static const unsigned TYPEMASK1[1] = {1};                     // t = 1 (v4)
static const unsigned TYPEMASK4[15] = {1, 2, 4, 8, 3, 5, 9, 6, 10, 12, 7, 11, 13, 14, 15};   // t = 4 (v4): 0 1 2 3 01 02 03 12 13 23 012 013 023 123 0123

static void initBoard() {
    for (int l = 0; l < NL; l++) { LINEPTS[l] = 0; for (int p = 0; p < NP; p++) if (ROWS5[p] >> l & 1) LINEPTS[l] |= 1u << p; }
    int zeros = 0;
    for (int p = 0; p < NP; p++) { if (__builtin_popcount(ROWS5[p]) != 6) { puts("board error"); exit(2); } zeros += NL - 6; }
    for (int l = 0; l < NL; l++) if (__builtin_popcount(LINEPTS[l]) != 5) { puts("board error"); exit(2); }
    if (zeros != 600) { puts("board error"); exit(2); }
    vector<int> seen(NL, 0); int c = 0;
    for (int l = 0; l < NL; l++) if (!seen[l]) {
        for (int j = 0; j < NL; j++) if (j == l || !(LINEPTS[j] & LINEPTS[l])) { CLASSES[c].push_back(j); seen[j] = 1; }
        if (CLASSES[c].size() != 5) { puts("class error"); exit(2); }
        for (int a : CLASSES[c]) for (int b : CLASSES[c]) if (a != b && (LINEPTS[a] & LINEPTS[b])) { puts("class error"); exit(2); }
        c++; }
    if (c != 6) { puts("class error"); exit(2); }
}
static vector<int> chosenLines(int t) { return vector<int>(CLASSES[0].begin(), CLASSES[0].begin() + t); }

// ---------- v3: split + symmetry ----------
// Split(tau, Sa, Sb): tau = a type with >= 2 lines (index into TYPEMASK); a < b its two lowest lines, c the third.
// ORD = the 15 points of U: line a's points, then b's, then c's (each ascending). In split mode every lex comparison
// (inside a type, and the symmetry rows) uses ORD. k0 = the first rectangle of type tau (rectangles are laid out in
// type order), so k0 is the ORD-lex smallest tau-rectangle. The piece fixes k0's rows on line a to Sa and on line b to
// Sb (bit j <-> ORD[j], resp. ORD[5 + j]); Sa, Sb in 1..31, so the 961 pieces are exhaustive (a tau-rectangle has a
// non-empty row set on each line of tau).
// Symmetry (sym = 1): G = all row bijections of U that map the three lines onto themselves and keep the sub-table
// (some column bijection maps it onto itself; checked exactly). G_pi = the maps whose line permutation keeps the profile.
// Rows added: for every g in G_pi (g != id) and every rectangle k with g(type k) = tau: R_k0 <=_lex g(R_k) (in ORD).
// Soundness: take any cover C; over its orbit {g(C)} pick C* whose smallest tau-rectangle (ORD-lex) is least, and
// sort C* inside each type. Then R_k0(C*) = key(C*) <= key(g(C*)) <= g(R_k) for every tau-image g(R_k). So C* meets
// every row, and one piece contains it. Checked by the "symtest" command on planted covers (an orbit representative
// must be SAT with all its rows fixed).
struct Split { int tau; unsigned Sa, Sb; bool sym; const vector<unsigned>* fix; };
struct Aut { array<int,25> rm, inv; int pi[3]; };
static vector<Aut> GROUP;
static void buildGroup();
static unsigned typeImage(unsigned m, const int* pi) { unsigned r = 0; for (int i = 0; i < 3; i++) if (m >> i & 1) r |= 1u << pi[i]; return r; }
static int typeIndex(unsigned m) { for (int u = 0; u < 7; u++) if (TYPEMASK[u] == m) return u; return -1; }
static void splitLines(int tau, int& a, int& b, int& c) { unsigned m = TYPEMASK[tau]; a = b = c = -1;
    for (int i = 0; i < 3; i++) { if (m >> i & 1) { if (a < 0) a = i; else if (b < 0) b = i; } }
    for (int i = 0; i < 3; i++) if (i != a && i != b) c = i; }
static vector<int> splitOrder(int tau) { int a, b, c; splitLines(tau, a, b, c); vector<int> L = chosenLines(3), ord;
    for (int i : {a, b, c}) for (int p = 0; p < NP; p++) if (LINEPTS[L[i]] >> p & 1) ord.push_back(p); return ord; }

// ---------- CNF ----------
struct Cnf { int n = 0; vector<vector<int>> cl; int var() { return ++n; } void add(vector<int> c) { cl.push_back(move(c)); } };
struct Enc { Cnf f; vector<int> U; map<pair<int,int>, int> x; int K; int symRows = 0; };

static Enc encode(int t, int K, const vector<int>* prof, const Split* sp = nullptr) {
    Enc E; E.K = K; vector<int> lines = chosenLines(t); unsigned Um = 0;
    for (int l : lines) Um |= LINEPTS[l];
    if (sp && t == 4) {   // v4: four-line split, no symmetry rows (sym must be 0): tau indexes TYPEMASK4; a < b = its two
        // lowest lines; ORD = line a's points, line b's, then the other two lines' (each ascending). Pieces Sa, Sb in 1..31.
        if (!prof || sp->tau < 0 || sp->tau > 14 || __builtin_popcount(TYPEMASK4[sp->tau]) < 2 || (*prof)[sp->tau] < 1 || sp->sym || sp->fix
            || sp->Sa < 1 || sp->Sa > 31 || sp->Sb < 1 || sp->Sb > 31) { puts("split error"); exit(2); }
        unsigned m = TYPEMASK4[sp->tau]; vector<int> li; for (int i = 0; i < 4; i++) if (m >> i & 1) li.push_back(i);
        vector<int> ordL = {li[0], li[1]}; for (int i = 0; i < 4; i++) if (i != li[0] && i != li[1]) ordL.push_back(i);
        for (int i : ordL) for (int p = 0; p < NP; p++) if (LINEPTS[lines[i]] >> p & 1) E.U.push_back(p); }
    else if (sp) { if (t != 3 || !prof || sp->tau < 0 || sp->tau > 6 || __builtin_popcount(TYPEMASK[sp->tau]) < 2 || (*prof)[sp->tau] < 1
                  || sp->Sa < 1 || sp->Sa > 31 || sp->Sb < 1 || sp->Sb > 31) { puts("split error"); exit(2); }
              E.U = splitOrder(sp->tau); }
    else for (int p = 0; p < NP; p++) if (Um >> p & 1) E.U.push_back(p);
    Cnf& f = E.f;
    for (int p : E.U) for (int k = 0; k < K; k++) E.x[{p, k}] = f.var();
    vector<vector<int>> m(NL, vector<int>(K));
    for (int l = 0; l < NL; l++) for (int k = 0; k < K; k++) m[l][k] = f.var();
    for (int l = 0; l < NL; l++) { unsigned on = LINEPTS[l] & Um;
        for (int k = 0; k < K; k++) { if (!on) f.add({m[l][k]});
            for (int p : E.U) if (on >> p & 1) f.add({-m[l][k], -E.x[{p, k}]}); } }
    int nz = 0;
    for (int p : E.U) for (int l = 0; l < NL; l++) { if (ROWS5[p] >> l & 1) continue; nz++; vector<int> ys;
        for (int k = 0; k < K; k++) { int y = f.var(); ys.push_back(y); f.add({-y, E.x[{p, k}]}); f.add({-y, m[l][k]}); }
        f.add(ys); }
    if (nz != 24 * (int)E.U.size()) { puts("zero count error"); exit(2); }
    if (prof) {
        int nty = t == 4 ? 15 : t == 3 ? 7 : t == 2 ? 3 : t == 1 ? 1 : 0; const unsigned* TM = t == 4 ? TYPEMASK4 : t == 3 ? TYPEMASK : t == 2 ? TYPEMASK2 : TYPEMASK1;
        if (!nty || (int)prof->size() != nty || accumulate(prof->begin(), prof->end(), 0) != K) { puts("profile error"); exit(2); }
        int k = 0;
        for (int ti = 0; ti < nty; ti++) { vector<int> g;
            for (int c = 0; c < (*prof)[ti]; c++, k++) {
                for (int i = 0; i < t; i++) { vector<int> rows; for (int p : E.U) if (LINEPTS[lines[i]] >> p & 1) rows.push_back(E.x[{p, k}]);
                    if (TM[ti] >> i & 1) f.add(rows); else for (int r : rows) f.add({-r}); }
                g.push_back(k); }
            for (size_t j = 0; j + 1 < g.size(); j++) { int a = g[j], b = g[j + 1]; int e = f.var(); f.add({e});
                for (int p : E.U) { int xa = E.x[{p, a}], xb = E.x[{p, b}];
                    f.add({-e, -xa, xb}); int e2 = f.var(); f.add({-e, xa, xb, e2}); f.add({-e, -xa, -xb, e2}); e = e2; } } }
    }
    if (sp) {
        int nty = t == 4 ? 15 : 7; vector<int> start(nty + 1, 0); for (int u = 0; u < nty; u++) start[u + 1] = start[u] + (*prof)[u];
        int k0 = start[sp->tau];
        for (int j = 0; j < 5; j++) { f.add({(sp->Sa >> j & 1) ? E.x[{E.U[j], k0}] : -E.x[{E.U[j], k0}]});
                                      f.add({(sp->Sb >> j & 1) ? E.x[{E.U[5 + j], k0}] : -E.x[{E.U[5 + j], k0}]}); }
        if (sp->fix) for (int k = 0; k < K; k++) for (int p : E.U) f.add({((*sp->fix)[k] >> p & 1) ? E.x[{p, k}] : -E.x[{p, k}]});
        if (sp->sym) { buildGroup(); int nrow = 0;
            for (auto& g : GROUP) { bool id = true; for (int p : E.U) if (g.rm[p] != p) id = false; if (id) continue;
                bool keeps = true; for (int u = 0; u < 7; u++) if ((*prof)[typeIndex(typeImage(TYPEMASK[u], g.pi))] != (*prof)[u]) keeps = false;
                if (!keeps) continue;
                for (int k = 0; k < K; k++) { int tk = 0; while (k >= start[tk + 1]) tk++;
                    if (typeIndex(typeImage(TYPEMASK[tk], g.pi)) != sp->tau) continue;
                    // R_k0 <=_lex g(R_k) over ORD: position q of g(R_k) is x[g^-1(q), k]
                    int e = f.var(); f.add({e}); nrow++;
                    for (int q : E.U) { int xa = E.x[{q, k0}], xb = E.x[{g.inv[q], k}];
                        f.add({-e, -xa, xb}); int e2 = f.var(); f.add({-e, xa, xb, e2}); f.add({-e, -xa, -xb, e2}); e = e2; } } }
            E.symRows = nrow; }
    }
    return E;
}
static void writeCnf(const Cnf& f, const string& fn) {
    FILE* o = fopen(fn.c_str(), "wb"); if (!o) { printf("cannot write %s\n", fn.c_str()); exit(2); }
    fprintf(o, "p cnf %d %zu\n", f.n, f.cl.size());
    for (auto& c : f.cl) { for (int v : c) fprintf(o, "%d ", v); fputs("0\n", o); }
    fclose(o);
}

// ---------- independent cover check (bit masks) ----------
// rects: row masks inside U. Columns of a rectangle = lines missing its rows. Returns the number of uncovered zeros.
static int uncovered(int t, const vector<unsigned>& rects) {
    unsigned Um = 0; for (int l : chosenLines(t)) Um |= LINEPTS[l];
    int miss = 0;
    for (int p = 0; p < NP; p++) if (Um >> p & 1) {
        unsigned zeroLines = ~ROWS5[p] & ((1u << NL) - 1), cov = 0;
        for (unsigned S : rects) { if ((S & ~Um) || !(S >> p & 1)) continue;
            unsigned cols = 0; for (int l = 0; l < NL; l++) if (!(LINEPTS[l] & S)) cols |= 1u << l;
            cov |= cols; }
        miss += __builtin_popcount(zeroLines & ~cov); }
    return miss;
}

// ---------- symmetry ----------
// A row bijection r of U (as an array) is valid for the sub-table iff the multiset of column masks (ones of each column
// inside U) is mapped onto itself; then a column bijection exists and maps zeros to zeros (checked explicitly).
static bool tryMap(const array<int,25>& rm, unsigned Um, const unsigned* srcCol, const unsigned* dstCol, vector<int>* cmOut) {
    multiset<unsigned> pool(dstCol, dstCol + NL);
    vector<int> cm(NL, -1); vector<int> used(NL, 0);
    for (int l = 0; l < NL; l++) { unsigned img = 0; for (int p = 0; p < NP; p++) if (srcCol[l] >> p & 1) img |= 1u << rm[p];
        auto it = pool.find(img); if (it == pool.end()) return false; pool.erase(it);
        for (int c = 0; c < NL; c++) if (!used[c] && dstCol[c] == img) { cm[l] = c; used[c] = 1; break; } }
    if (cmOut) *cmOut = cm;
    return true;
}
// map lines A (3 lines, with U_A) onto lines B (a permutation pi applied): search value perms per line, threaded over
// the first line's 120 permutations.
static bool findIso(const vector<int>& A, const vector<int>& B, array<int,25>* rmOut, vector<int>* cmOut) {
    unsigned UA = 0, UB = 0; for (int l : A) UA |= LINEPTS[l]; for (int l : B) UB |= LINEPTS[l];
    unsigned srcCol[NL], dstCol[NL]; for (int l = 0; l < NL; l++) { srcCol[l] = LINEPTS[l] & UA; dstCol[l] = LINEPTS[l] & UB; }
    vector<vector<int>> PA(3), PB(3);
    for (int i = 0; i < 3; i++) for (int p = 0; p < NP; p++) { if (LINEPTS[A[i]] >> p & 1) PA[i].push_back(p); if (LINEPTS[B[i]] >> p & 1) PB[i].push_back(p); }
    vector<array<int,5>> perms; array<int,5> q = {0,1,2,3,4}; do perms.push_back(q); while (next_permutation(q.begin(), q.end()));
    atomic<bool> done(false); mutex mu; array<int,25> best{}; vector<int> bestCm;
    unsigned nt = max(1u, thread::hardware_concurrency() - 1); vector<thread> th;
    for (unsigned w = 0; w < nt; w++) th.emplace_back([&, w]() {
        for (size_t a = w; a < perms.size() && !done; a += nt) for (auto& b : perms) for (auto& c : perms) {
            if (done) return;
            array<int,25> rm; rm.fill(-1);
            for (int j = 0; j < 5; j++) { rm[PA[0][j]] = PB[0][perms[a][j]]; rm[PA[1][j]] = PB[1][b[j]]; rm[PA[2][j]] = PB[2][c[j]]; }
            vector<int> cm;
            if (tryMap(rm, UA, srcCol, dstCol, &cm)) { lock_guard<mutex> g(mu); if (!done) { done = true; best = rm; bestCm = cm; } return; } } });
    for (auto& t : th) t.join();
    if (!done) return false;
    // exact check of the found map: every entry of the rows of U_A keeps its value, line i maps to line B[i]
    for (int i = 0; i < 3; i++) for (int p : PA[i]) if (!(LINEPTS[B[i]] >> best[p] & 1)) return false;
    for (int p = 0; p < NP; p++) if (UA >> p & 1) for (int l = 0; l < NL; l++)
        if ((ROWS5[p] >> l & 1) != (ROWS5[best[p]] >> bestCm[l] & 1)) return false;
    vector<int> s = bestCm; sort(s.begin(), s.end()); for (int l = 0; l < NL; l++) if (s[l] != l) return false;
    if (rmOut) *rmOut = best; if (cmOut) *cmOut = bestCm;
    return true;
}

// v3: the full group (all row maps of U onto itself keeping the sub-table and mapping lines to lines), each checked exactly.
static void buildGroupOnce();
static void buildGroup() { static once_flag fl; call_once(fl, buildGroupOnce); }   // thread-safe: workers wait until it is complete
static string GROUPFILE = "D:\\pnp\\runs\\three_lines\\tl3sat_group.txt";   // cache; every loaded map is re-checked exactly
static bool checkMap(const array<int,25>& rm, unsigned UA, const unsigned* col) {
    vector<int> cm; if (!tryMap(rm, UA, col, col, &cm)) return false;
    for (int p = 0; p < NP; p++) if (UA >> p & 1) for (int l = 0; l < NL; l++) if ((ROWS5[p] >> l & 1) != (ROWS5[rm[p]] >> cm[l] & 1)) return false;
    vector<int> s = cm; sort(s.begin(), s.end()); for (int l = 0; l < NL; l++) if (s[l] != l) return false;
    return true;
}
static void buildGroupOnce() {
    vector<int> A = chosenLines(3); unsigned UA = 0; for (int l : A) UA |= LINEPTS[l];
    unsigned col[NL]; for (int l = 0; l < NL; l++) col[l] = LINEPTS[l] & UA;
    { ifstream in(GROUPFILE); int n = 0;   // load: soundness needs only that each map is a symmetry (checked here); a subset is still sound
      if (in && (in >> n) && n == 600) { vector<Aut> G; bool ok = true;
          for (int i = 0; i < n && ok; i++) { Aut g; g.inv.fill(-1); for (int j = 0; j < 3; j++) in >> g.pi[j]; for (int p = 0; p < 25; p++) in >> g.rm[p];
              if (!in) { ok = false; break; }
              for (int p = 0; p < NP; p++) { if ((UA >> p & 1) != (g.rm[p] >= 0)) ok = false; else if (g.rm[p] >= 0) { if (g.rm[p] >= NP || !(UA >> g.rm[p] & 1)) ok = false; } }
              if (!ok) break;
              for (int i2 = 0; i2 < 3; i2++) for (int p = 0; p < NP; p++) if (LINEPTS[A[i2]] >> p & 1) if (!(LINEPTS[A[g.pi[i2]]] >> g.rm[p] & 1)) ok = false;
              if (ok && !checkMap(g.rm, UA, col)) ok = false;
              for (int p = 0; p < NP && ok; p++) if (g.rm[p] >= 0) { if (g.inv[g.rm[p]] >= 0) ok = false; g.inv[g.rm[p]] = p; }
              G.push_back(g); }
          if (ok && (int)G.size() == n) { sort(G.begin(), G.end(), [](const Aut& x, const Aut& y) { return x.rm < y.rm; }); GROUP = G; return; } } }
    vector<array<int,5>> perms; array<int,5> q = {0,1,2,3,4}; do perms.push_back(q); while (next_permutation(q.begin(), q.end()));
    int pi[3] = {0, 1, 2}; mutex mu;
    do { vector<vector<int>> PA(3), PB(3);
        for (int i = 0; i < 3; i++) for (int p = 0; p < NP; p++) { if (LINEPTS[A[i]] >> p & 1) PA[i].push_back(p); if (LINEPTS[A[pi[i]]] >> p & 1) PB[i].push_back(p); }
        unsigned nt = 2; vector<thread> th; int pc[3] = {pi[0], pi[1], pi[2]};   // 2 threads (first build only; then the cache)
        for (unsigned w = 0; w < nt; w++) th.emplace_back([&, w]() {
            for (size_t a = w; a < perms.size(); a += nt) for (auto& b : perms) for (auto& c : perms) {
                array<int,25> rm; rm.fill(-1);
                for (int j = 0; j < 5; j++) { rm[PA[0][j]] = PB[0][perms[a][j]]; rm[PA[1][j]] = PB[1][b[j]]; rm[PA[2][j]] = PB[2][c[j]]; }
                vector<int> cm; if (!tryMap(rm, UA, col, col, &cm)) continue;
                bool ok = true;   // exact: every entry of the U rows keeps its value; cm a bijection
                for (int p = 0; p < NP && ok; p++) if (UA >> p & 1) for (int l = 0; l < NL; l++) if ((ROWS5[p] >> l & 1) != (ROWS5[rm[p]] >> cm[l] & 1)) { ok = false; break; }
                vector<int> s = cm; sort(s.begin(), s.end()); for (int l = 0; l < NL; l++) if (s[l] != l) ok = false;
                if (!ok) continue;
                Aut g; g.rm = rm; g.inv.fill(-1); for (int p = 0; p < NP; p++) if (rm[p] >= 0) g.inv[rm[p]] = p;
                for (int i = 0; i < 3; i++) g.pi[i] = pc[i];
                lock_guard<mutex> lk(mu); GROUP.push_back(g); } });
        for (auto& t : th) t.join();
    } while (next_permutation(pi, pi + 3));
    sort(GROUP.begin(), GROUP.end(), [](const Aut& x, const Aut& y) { return x.rm < y.rm; });
    if (GROUP.size() == 600) { ofstream o(GROUPFILE); o << GROUP.size() << "\n";
        for (auto& g : GROUP) { o << g.pi[0] << ' ' << g.pi[1] << ' ' << g.pi[2]; for (int p = 0; p < 25; p++) o << ' ' << g.rm[p]; o << "\n"; } }
}

// ---------- profiles ----------
static vector<array<int,7>> canonProfiles(int K, size_t* total) {
    int pi[3] = {0, 1, 2}; vector<array<int,7>> tperm;
    do { array<int,7> tp; for (int t = 0; t < 7; t++) { unsigned img = 0; for (int i = 0; i < 3; i++) if (TYPEMASK[t] >> i & 1) img |= 1u << pi[i];
            for (int u = 0; u < 7; u++) if (TYPEMASK[u] == img) tp[t] = u; } tperm.push_back(tp); } while (next_permutation(pi, pi + 3));
    set<array<int,7>> reps; size_t n = 0; array<int,7> v{};
    function<void(int,int)> rec = [&](int i, int left) {
        if (i == 6) { v[6] = left; n++; array<int,7> best; bool first = true;
            for (auto& tp : tperm) { array<int,7> w{}; for (int t = 0; t < 7; t++) w[tp[t]] += v[t]; if (first || w < best) best = w; first = false; }
            reps.insert(best); return; }
        for (int c = 0; c <= left; c++) { v[i] = c; rec(i + 1, left - c); } };
    rec(0, K); if (total) *total = n;
    return vector<array<int,7>>(reps.begin(), reps.end());
}

// ---------- batch ----------
static string sh(const string& cmd) { string out; FILE* p = _popen(cmd.c_str(), "r"); if (!p) return out; char b[4096];
    while (fgets(b, sizeof b, p)) out += b; _pclose(p); return out; }
static string sha16(const string& fn) { string o = sh("\"" + SHA + " \"" + fn + "\"\""); size_t i = 0; while (i < o.size() && (o[i] == '\\' || o[i] == ' ')) i++; return o.substr(i, 16); }   // sha256sum prefixes "\" for paths with backslashes
static long long fsize(const string& fn) { WIN32_FILE_ATTRIBUTE_DATA a; if (!GetFileAttributesExA(fn.c_str(), GetFileExInfoStandard, &a)) return -1;
    return ((long long)a.nFileSizeHigh << 32) | a.nFileSizeLow; }
static int readCores(const string& fn) { ifstream in(fn); int c = 0; in >> c; return max(0, c); }
static long long availRam() { MEMORYSTATUSEX m; m.dwLength = sizeof m; GlobalMemoryStatusEx(&m); return (long long)m.ullAvailPhys; }
static long long freeDisk(const string& dir) { ULARGE_INTEGER a; if (!GetDiskFreeSpaceExA(dir.c_str(), &a, NULL, NULL)) return -1; return (long long)a.QuadPart; }
// Memory gate (waits, never kills): a proof check reserves its proof size in bytes (lrat-check holds the proof as ints,
// about 0.7 of the text size, so 1.0 is on the safe side) and starts only when free RAM minus all live reservations
// leaves 4 GiB. A proof larger than the whole budget still runs, alone (no other reservation live), and is logged.
static mutex memMu; static long long reserved = 0;
static const long long GiB = 1LL << 30;

struct Job { string id; int t, K; bool hasProf; vector<int> prof; bool hasSplit = false; Split sp{}; };

static int batch(const string& jobsFn, const string& outdir, const string& coresFn) {   // no time limit: this CaDiCaL build has no -t; STOP works between cases
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
    CreateDirectoryA(outdir.c_str(), NULL); CreateDirectoryA((outdir + "\\w").c_str(), NULL);
    vector<Job> jobs; { ifstream in(jobsFn); string line;
        while (getline(in, line)) { if (line.empty() || line[0] == '#') continue; istringstream s(line); Job j; string pr; s >> j.id >> j.t >> j.K >> pr;
            j.hasProf = pr != "-"; if (j.hasProf) { for (char& c : pr) if (c == ',') c = ' '; istringstream q(pr); int v; while (q >> v) j.prof.push_back(v); }
            string spl; if (s >> spl && spl != "-") { for (char& c : spl) if (c == ':') c = ' '; istringstream q(spl); int tau, a, b, sy = 1; q >> tau >> a >> b; if (!(q >> sy)) sy = 1;
                j.hasSplit = true; j.sp = Split{tau, (unsigned)a, (unsigned)b, sy != 0, nullptr}; }
            jobs.push_back(j); } }
    set<string> done; string resFn = outdir + "\\results.csv";
    { ifstream in(resFn); string line; while (getline(in, line)) { if (line.rfind("id,", 0) == 0) continue; done.insert(line.substr(0, line.find(','))); } }
    { ifstream test(resFn); if (!test.good()) { ofstream o(resFn); o << "id,t,K,profile,answer,solve_s,check,check_s,cnf_sha16,proof_sha16,proof_bytes,cover_uncovered\n"; } }
    for (auto& j : jobs) if (j.hasSplit && j.sp.sym) { buildGroup(); printf("group built: %zu maps\n", GROUP.size()); fflush(stdout); break; }   // before any worker
    mutex mu; size_t next = 0; atomic<int> active(0); atomic<int> finished(0);
    auto stopNow = [&]() { return GetFileAttributesA((outdir + "\\STOP").c_str()) != INVALID_FILE_ATTRIBUTES; };
    auto worker = [&](int w) {
        while (true) {
            // core switch: run only while active < cores file
            while (true) { if (stopNow()) return; int c = readCores(coresFn); { lock_guard<mutex> g(mu); if (active < c) { active++; break; } } Sleep(5000); }
            while (freeDisk(outdir) >= 0 && freeDisk(outdir) < 20 * GiB) { if (stopNow()) { lock_guard<mutex> g(mu); active--; return; } Sleep(30000); }   // disk gate: wait
            Job J; { lock_guard<mutex> g(mu); while (next < jobs.size() && done.count(jobs[next].id)) next++; if (next >= jobs.size()) { active--; return; } J = jobs[next++]; }
            string base = outdir + "\\w\\" + J.id, cnf = base + ".cnf", prf = base + ".lrat", sol = base + ".out", chk = base + ".chk";
            Enc E = encode(J.t, J.K, J.hasProf ? &J.prof : nullptr, J.hasSplit ? &J.sp : nullptr); writeCnf(E.f, cnf);
            auto t0 = chrono::steady_clock::now();
            string cmd = "\"\"" + SOLVER + "\" -q --lrat=true --binary=false \"" + cnf + "\" \"" + prf + "\" > \"" + sol + "\"\"";
            system(cmd.c_str());
            double ts = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
            string out; { ifstream in(sol); stringstream ss; ss << in.rdbuf(); out = ss.str(); }
            string answer = out.find("s UNSATISFIABLE") != string::npos ? "UNSAT" : out.find("s SATISFIABLE") != string::npos ? "SAT" : "UNKNOWN";
            string check = "-", psha = "-"; double tc = 0; long long pbytes = -1; int unc = -1;
            if (answer == "SAT") {
                set<int> tr; istringstream s(out); string tok; bool inV = false;
                while (s >> tok) { if (tok == "v") { inV = true; continue; } if (tok == "s" || tok == "c") inV = false; if (inV) { int v = atoi(tok.c_str()); if (v > 0) tr.insert(v); } }
                vector<unsigned> rects(J.K, 0); for (int k = 0; k < J.K; k++) for (int p : E.U) if (tr.count(E.x[{p, k}])) rects[k] |= 1u << p;
                unc = uncovered(J.t, rects); check = unc == 0 ? "COVER_OK" : "COVER_BAD";
                ofstream o(base + ".cover"); for (unsigned r : rects) o << r << "\n";
                DeleteFileA(prf.c_str());
            } else if (answer == "UNSAT") {
                long long need = fsize(prf);
                while (true) { { lock_guard<mutex> g(memMu); long long room = availRam() - reserved - 4 * GiB;
                        if (need <= room || reserved == 0) { reserved += need; break; } } Sleep(5000); }
                auto t1 = chrono::steady_clock::now();
                string c2 = "\"\"" + CHECKER + "\" \"" + cnf + "\" \"" + prf + "\" > \"" + chk + "\"\"";
                int rc = system(c2.c_str());
                tc = chrono::duration<double>(chrono::steady_clock::now() - t1).count();
                { lock_guard<mutex> g(memMu); reserved -= need; }
                string co; { ifstream in(chk); stringstream ss; ss << in.rdbuf(); co = ss.str(); }
                bool ok = rc == 0 && co.find("c VERIFIED") != string::npos && co.find("NOT VERIFIED") == string::npos;
                check = ok ? "LRAT_VERIFIED" : "LRAT_FAILED";
                pbytes = fsize(prf); psha = sha16(prf);
                system(("\"" + GZIP + " -f -6 \"" + prf + "\"\"").c_str());
            }
            string csha = sha16(cnf);
            string pr = "-"; if (J.hasProf) { pr.clear(); for (size_t i = 0; i < J.prof.size(); i++) pr += (i ? ":" : "") + to_string(J.prof[i]); }
            { lock_guard<mutex> g(mu);
              ofstream o(resFn, ios::app);
              o << J.id << ',' << J.t << ',' << J.K << ',' << pr << ',' << answer << ',' << fixed << setprecision(2) << ts << ',' << check << ',' << tc << ','
                << csha << ',' << psha << ',' << pbytes << ',' << unc << "\n";
              active--; finished++; }
        } };
    unsigned nt = max(1u, thread::hardware_concurrency() - 1); vector<thread> th;
    for (unsigned w = 0; w < nt; w++) th.emplace_back(worker, w);
    atomic<bool> over(false);
    thread prog([&]() { int tick = 0; while (!over) { Sleep(1000); if (++tick % 60) continue;
        lock_guard<mutex> g(mu); ofstream o(outdir + "\\progress.txt"); o << "finished " << finished << " + earlier " << done.size() << " of " << jobs.size() << ", active " << active << "\n"; } });
    for (auto& t : th) t.join(); over = true; prog.join();
    printf("batch end: %d finished now, %zu earlier, %zu jobs\n", finished.load(), done.size(), jobs.size());
    return 0;
}

int main(int argc, char** argv) {
    initBoard();
    string cmd = argc > 1 ? argv[1] : "";
    if (cmd == "selftest") {
        vector<int> L = chosenLines(3);
        printf("class of line 0: "); for (int l : CLASSES[0]) printf("%d ", l); printf("; chosen lines %d %d %d\n", L[0], L[1], L[2]);
        int ok = 1, pi[3] = {0, 1, 2};
        do { vector<int> B = {L[pi[0]], L[pi[1]], L[pi[2]]}; bool f = findIso(L, B, nullptr, nullptr);
             printf("S3 map for line permutation (%d %d %d): %s\n", pi[0], pi[1], pi[2], f ? "found, checked" : "NONE"); ok &= f; } while (next_permutation(pi, pi + 3));
        int ntrip = 0, niso = 0;
        for (int c = 0; c < 6; c++) for (int a = 0; a < 5; a++) for (int b = a + 1; b < 5; b++) for (int d = b + 1; d < 5; d++) {
            vector<int> B = {CLASSES[c][a], CLASSES[c][b], CLASSES[c][d]}; ntrip++; if (findIso(L, B, nullptr, nullptr)) niso++; }
        printf("triples of parallel lines isomorphic to ours (sub-table, exact): %d of %d\n", niso, ntrip); ok &= niso == ntrip;
        for (int K : {10, 11, 12}) { size_t tot; auto R = canonProfiles(K, &tot); printf("K = %d: %zu profiles, %zu S3 orbits\n", K, tot, R.size()); }
        // cover checker sanity: the empty cover leaves all 360 zeros; one rectangle per point of U (row {p}) covers all
        unsigned Um = 0; for (int l : L) Um |= LINEPTS[l];
        vector<unsigned> singles; for (int p = 0; p < NP; p++) if (Um >> p & 1) singles.push_back(1u << p);
        int u0 = uncovered(3, {}), u1 = uncovered(3, singles);
        vector<unsigned> bad = singles; bad.pop_back(); int u2 = uncovered(3, bad);
        printf("cover checker: empty %d (expect 360), 15 singletons %d (expect 0), 14 singletons %d (expect 24)\n", u0, u1, u2);
        ok &= u0 == 360 && u1 == 0 && u2 == 24;
        puts(ok ? "SELFTEST OK" : "SELFTEST FAILED"); return ok ? 0 : 1;
    }
    if (cmd == "cnf" && argc >= 5) {
        int t = atoi(argv[2]), K = atoi(argv[3]); vector<int> prof; bool hp = argc >= 6;
        if (hp) { string s = argv[4]; for (char& c : s) if (c == ',') c = ' '; istringstream q(s); int v; while (q >> v) prof.push_back(v); }
        Enc E = encode(t, K, hp ? &prof : nullptr); writeCnf(E.f, argv[hp ? 5 : 4]);
        printf("vars %d clauses %zu\n", E.f.n, E.f.cl.size()); return 0;
    }
    if (cmd == "jobs" && argc >= 4) {
        int K = atoi(argv[2]); size_t tot; auto R = canonProfiles(K, &tot); ofstream o(argv[3]);
        o << "# id t K profile (counts of types 1,2,3,12,13,23,123); one per S3 orbit; " << R.size() << " orbits of " << tot << " profiles\n";
        int i = 0; for (auto& r : R) { char id[32]; snprintf(id, sizeof id, "k%d_%04d", K, i++); o << id << " 3 " << K << ' ';
            for (int t = 0; t < 7; t++) o << (t ? "," : "") << r[t]; o << "\n"; }
        printf("%zu jobs written\n", R.size()); return 0;
    }
    if (cmd == "cnfjob" && argc >= 4) {   // cnfjob "id t K profile [tau:Sa:Sb:sym]" out.cnf: the CNF a batch job writes
        istringstream s(argv[2]); Job j; string pr; s >> j.id >> j.t >> j.K >> pr;
        j.hasProf = pr != "-"; if (j.hasProf) { for (char& c : pr) if (c == ',') c = ' '; istringstream q(pr); int v; while (q >> v) j.prof.push_back(v); }
        string spl; if (s >> spl && spl != "-") { for (char& c : spl) if (c == ':') c = ' '; istringstream q(spl); int tau, a, b, sy = 1; q >> tau >> a >> b; if (!(q >> sy)) sy = 1;
            j.hasSplit = true; j.sp = Split{tau, (unsigned)a, (unsigned)b, sy != 0, nullptr}; }
        Enc E = encode(j.t, j.K, j.hasProf ? &j.prof : nullptr, j.hasSplit ? &j.sp : nullptr); writeCnf(E.f, argv[3]);
        printf("vars %d clauses %zu symrows %d\n", E.f.n, E.f.cl.size(), E.symRows); return 0;
    }
    if (cmd == "group") {   // v3: the group of the three-line sub-table, with exact checks
        buildGroup(); map<string,int> per; int fix = 0;
        for (auto& g : GROUP) { per[to_string(g.pi[0]) + to_string(g.pi[1]) + to_string(g.pi[2])]++; if (g.pi[0] == 0 && g.pi[1] == 1 && g.pi[2] == 2) fix++; }
        printf("group order %zu (line-fixing %d)\n", GROUP.size(), fix); for (auto& kv : per) printf("  line permutation %s: %d\n", kv.first.c_str(), kv.second);
        set<array<int,25>> S; for (auto& g : GROUP) S.insert(g.rm);
        long bad = 0; for (auto& g : GROUP) for (auto& h : GROUP) { array<int,25> c; c.fill(-1);
            for (int p = 0; p < NP; p++) if (h.rm[p] >= 0) c[p] = g.rm[h.rm[p]]; if (!S.count(c)) bad++; }
        bool okc = bad == 0 && S.size() == GROUP.size();
        printf("closure under composition: %s (%ld products missing); distinct maps %zu\n", okc ? "OK" : "FAILED", bad, S.size());
        return okc ? 0 : 1;
    }
    if (cmd == "splitjobs" && argc >= 7) {   // splitjobs id K c1,..,c7 tau out.jobs [sym=1]
        string id = argv[2], pr = argv[4]; int K = atoi(argv[3]), tau = atoi(argv[5]); int sy = argc >= 8 ? atoi(argv[7]) : 1;
        ofstream o(argv[6]); o << "# " << id << ": 961 pieces (Sa, Sb in 1..31) of profile " << pr << ", tau " << tau << ", sym " << sy << "\n";
        for (int a = 1; a <= 31; a++) for (int b = 1; b <= 31; b++) { char nm[64]; snprintf(nm, sizeof nm, "%s_%02d_%02d", id.c_str(), a, b);
            o << nm << " 3 " << K << ' ' << pr << ' ' << tau << ':' << a << ':' << b << ':' << sy << "\n"; }
        puts("961 jobs written"); return 0;
    }
    if (cmd == "symtest" && argc >= 5) {   // symtest c1,..,c7 tau coverfile: the orbit representative must be SAT with all rows fixed
        string pr = argv[2]; for (char& c : pr) if (c == ',') c = ' '; vector<int> prof; { istringstream q(pr); int v; while (q >> v) prof.push_back(v); }
        int tau = atoi(argv[3]); int K = accumulate(prof.begin(), prof.end(), 0);
        vector<unsigned> C; { ifstream in(argv[4]); unsigned m; while (in >> m) C.push_back(m); }
        if ((int)C.size() != K) { puts("cover size error"); return 2; }
        vector<int> tk(K); { int k = 0; for (int u = 0; u < 7; u++) for (int c = 0; c < prof[u]; c++) tk[k++] = u; }
        vector<int> L = chosenLines(3);
        { vector<vector<unsigned>> bt(7); for (int k = 0; k < K; k++) { unsigned m = 0; for (int i = 0; i < 3; i++) if (C[k] & LINEPTS[L[i]]) m |= 1u << i;
              int u = typeIndex(m); if (u < 0) { printf("rect %d is empty on the lines\n", k); return 2; } bt[u].push_back(C[k]); }
          C.clear(); for (int u = 0; u < 7; u++) { if ((int)bt[u].size() != prof[u]) { printf("type %d: %zu rectangles, profile says %d\n", u, bt[u].size(), prof[u]); return 2; } for (unsigned m : bt[u]) C.push_back(m); } }
        if (uncovered(3, C)) { puts("not a cover"); return 2; }
        vector<int> ord = splitOrder(tau);
        auto key = [&](unsigned m) { unsigned v = 0; for (int j = 0; j < 15; j++) if (m >> ord[j] & 1) v |= 1u << (14 - j); return v; };
        buildGroup();
        struct Img { vector<unsigned> R; unsigned k; };
        vector<Img> imgs;
        for (auto& g : GROUP) { bool keeps = true; for (int u = 0; u < 7; u++) if (prof[typeIndex(typeImage(TYPEMASK[u], g.pi))] != prof[u]) keeps = false;
            if (!keeps) continue;
            vector<vector<unsigned>> byType(7);
            for (int k = 0; k < K; k++) { unsigned im = 0; for (int p = 0; p < NP; p++) if (C[k] >> p & 1) im |= 1u << g.rm[p]; byType[typeIndex(typeImage(TYPEMASK[tk[k]], g.pi))].push_back(im); }
            Img I; for (int u = 0; u < 7; u++) { sort(byType[u].begin(), byType[u].end(), [&](unsigned x, unsigned y) { return key(x) < key(y); });
                for (unsigned m : byType[u]) I.R.push_back(m); }
            int s0 = 0; for (int u = 0; u < tau; u++) s0 += prof[u]; I.k = key(I.R[s0]); imgs.push_back(I); }
        unsigned best = UINT_MAX; for (auto& I : imgs) best = min(best, I.k);
        int s0 = 0; for (int u = 0; u < tau; u++) s0 += prof[u];
        auto run = [&](const Img& I) { unsigned R0 = I.R[s0], Sa = 0, Sb = 0; for (int j = 0; j < 5; j++) { if (R0 >> ord[j] & 1) Sa |= 1u << j; if (R0 >> ord[5 + j] & 1) Sb |= 1u << j; }
            Split sp{tau, Sa, Sb, true, &I.R}; Enc E = encode(3, K, &prof, &sp); string fn = string(argv[4]) + ".sym.cnf"; writeCnf(E.f, fn);
            string o = sh("\"\"" + SOLVER + "\" -q \"" + fn + "\"\""); return o.find("s SATISFIABLE") != string::npos ? 1 : o.find("s UNSATISFIABLE") != string::npos ? 0 : -1; };
        int nmin = 0; for (auto& I : imgs) if (I.k == best) nmin++;
        int okAll = 1, tested = 0, nonMinUnsat = 0, nonMinTested = 0;
        for (auto& I : imgs) if (I.k == best) { int r = run(I); tested++; if (r != 1) okAll = 0; }
        for (auto& I : imgs) if (I.k != best && nonMinTested < 3) { int r = run(I); nonMinTested++; if (r == 0) nonMinUnsat++; }
        printf("orbit images %zu (G_pi), minimal key %u reached by %d; minimal images SAT with rows fixed: %d of %d %s; non-minimal images tested %d, UNSAT %d\n",
               imgs.size(), best, nmin, okAll ? tested : -1, tested, okAll ? "OK" : "FAILED", nonMinTested, nonMinUnsat);
        return okAll ? 0 : 1;
    }
    if (cmd == "batch" && argc >= 5) return batch(argv[2], argv[3], argv[4]);
    puts("usage: tl3sat selftest | cnf t K [c1,..,c7] out.cnf | jobs K out.jobs | batch jobs outdir coresfile | group | splitjobs id K c1,..,c7 tau out.jobs [sym] | symtest c1,..,c7 tau coverfile");
    return 1;
}
