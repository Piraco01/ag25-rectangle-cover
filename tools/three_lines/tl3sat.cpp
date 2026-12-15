// tl3sat.cpp v2 (2026-12-15: type profiles for t = 2 too, types 1, 2, 12; v1: memory gate and disk gate added before the first real run): rows of t parallel lines of the 25 x 30 AG(2,5) non-incidence matrix.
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

// ---------- CNF ----------
struct Cnf { int n = 0; vector<vector<int>> cl; int var() { return ++n; } void add(vector<int> c) { cl.push_back(move(c)); } };
struct Enc { Cnf f; vector<int> U; map<pair<int,int>, int> x; int K; };

static Enc encode(int t, int K, const vector<int>* prof) {
    Enc E; E.K = K; vector<int> lines = chosenLines(t); unsigned Um = 0;
    for (int l : lines) Um |= LINEPTS[l];
    for (int p = 0; p < NP; p++) if (Um >> p & 1) E.U.push_back(p);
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
        int nty = t == 3 ? 7 : t == 2 ? 3 : 0; const unsigned* TM = t == 3 ? TYPEMASK : TYPEMASK2;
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

struct Job { string id; int t, K; bool hasProf; vector<int> prof; };

static int batch(const string& jobsFn, const string& outdir, const string& coresFn) {   // no time limit: this CaDiCaL build has no -t; STOP works between cases
    SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
    CreateDirectoryA(outdir.c_str(), NULL); CreateDirectoryA((outdir + "\\w").c_str(), NULL);
    vector<Job> jobs; { ifstream in(jobsFn); string line;
        while (getline(in, line)) { if (line.empty() || line[0] == '#') continue; istringstream s(line); Job j; string pr; s >> j.id >> j.t >> j.K >> pr;
            j.hasProf = pr != "-"; if (j.hasProf) { for (char& c : pr) if (c == ',') c = ' '; istringstream q(pr); int v; while (q >> v) j.prof.push_back(v); }
            jobs.push_back(j); } }
    set<string> done; string resFn = outdir + "\\results.csv";
    { ifstream in(resFn); string line; while (getline(in, line)) { if (line.rfind("id,", 0) == 0) continue; done.insert(line.substr(0, line.find(','))); } }
    { ifstream test(resFn); if (!test.good()) { ofstream o(resFn); o << "id,t,K,profile,answer,solve_s,check,check_s,cnf_sha16,proof_sha16,proof_bytes,cover_uncovered\n"; } }
    mutex mu; size_t next = 0; atomic<int> active(0); atomic<int> finished(0);
    auto stopNow = [&]() { return GetFileAttributesA((outdir + "\\STOP").c_str()) != INVALID_FILE_ATTRIBUTES; };
    auto worker = [&](int w) {
        while (true) {
            // core switch: run only while active < cores file
            while (true) { if (stopNow()) return; int c = readCores(coresFn); { lock_guard<mutex> g(mu); if (active < c) { active++; break; } } Sleep(5000); }
            while (freeDisk(outdir) >= 0 && freeDisk(outdir) < 20 * GiB) { if (stopNow()) { lock_guard<mutex> g(mu); active--; return; } Sleep(30000); }   // disk gate: wait
            Job J; { lock_guard<mutex> g(mu); while (next < jobs.size() && done.count(jobs[next].id)) next++; if (next >= jobs.size()) { active--; return; } J = jobs[next++]; }
            string base = outdir + "\\w\\" + J.id, cnf = base + ".cnf", prf = base + ".lrat", sol = base + ".out", chk = base + ".chk";
            Enc E = encode(J.t, J.K, J.hasProf ? &J.prof : nullptr); writeCnf(E.f, cnf);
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
    if (cmd == "batch" && argc >= 5) return batch(argv[2], argv[3], argv[4]);
    puts("usage: tl3sat selftest | cnf t K [c1,..,c7] out.cnf | jobs K out.jobs | batch jobs outdir coresfile");
    return 1;
}
