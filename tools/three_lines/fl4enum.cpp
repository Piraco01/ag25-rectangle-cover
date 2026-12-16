// fl4enum.cpp v1 (2026-12-15): four parallel lines at K rectangles, case accounting by traces.
// Authors and roles:
//   - The question (four lines need 13), the type cases, the trace argument and the certificate route: lizthegrey
//     (#222671, discussioncomment-20429316 and 20429558). Two-line rule: lizthegrey (by computation), hand reductions
//     coolman-377.
//   - This enumerator: Claude (AI), working with Piraco01. Written from the definitions, not from anyone's files; it
//     reads only tables of refuted profiles (ours, checked; or, for planning, lizthegrey's solver answers).
//
// A case = counts of the 15 types (non-empty subsets of the 4 lines, order 0 1 2 3 01 02 03 12 13 23 012 013 023 123
// 0123), summing to K. A cover of the rows of the 4 lines with K rectangles in normal form has such a case.
// Trace on a set A of lines: drop the rows outside A; a rectangle meeting A keeps a row set inside A (still all-zero,
// columns = lines missing it, a superset), so the trace is a cover of the rows of A with the same number of
// rectangles meeting A, and its profile is the case's counts merged by T -> T & A. If that profile is refuted the
// case is refuted. Refuted profiles are closed downward: if P is refuted and P' <= P (coordinatewise), P' is refuted
// (a cover with profile P' plus extra rectangles of the right types - one point per line of the type, columns = the
// lines missing those points, always non-empty - would have profile P). And under the line symmetries of the sub-table
// (all of S2 / S3 on 2 / 3 parallel lines: checked for 3 lines by tl3sat's group, 600 maps).
// Symmetry of the 4 lines: the 8 permutations keeping the pairing {0,3},{1,2} (100 row maps each, sym4.py). Cases are
// counted as orbits, representative = lex-min.
//
// Usage: fl4enum K two.txt three.txt out_survivors.txt
//   two.txt:   lines "a,b,c" (types: first line only, second only, both) of REFUTED two-line profiles
//   three.txt: lines "c1,..,c7" (types 1 2 3 12 13 23 123) of REFUTED three-line profiles
// Prints counts; writes the surviving orbit representatives (no refuted trace).
#include <bits/stdc++.h>
using namespace std;
static const int TM[15] = {1, 2, 4, 8, 3, 5, 9, 6, 10, 12, 7, 11, 13, 14, 15};
static int IDX[16];
static int K;
static vector<char> dom2;            // index a*169 + b*13 + c, a, b, c <= 12
static map<array<int,7>, char> dom3; // all 7-vectors with sum <= K
static const int TM3[7] = {1, 2, 4, 3, 5, 6, 7};
static int IDX3[8];

static vector<int> parse(const string& s) { vector<int> v; string t = s; for (char& c : t) if (c == ',') c = ' '; istringstream q(t); int x; while (q >> x) v.push_back(x); return v; }

int main(int argc, char** argv) {
    if (argc < 5) { puts("usage: fl4enum K two.txt three.txt out.txt"); return 2; }
    K = atoi(argv[1]); if (K < 1 || K > 12) { puts("K in 1..12"); return 2; }
    for (int i = 0; i < 15; i++) IDX[TM[i]] = i; for (int i = 0; i < 7; i++) IDX3[TM3[i]] = i;
    // two-line refuted set, closed under swap and downward
    dom2.assign(13 * 13 * 13, 0); int n2 = 0;
    { ifstream f(argv[2]); string l; while (getline(f, l)) { if (l.empty() || l[0] == '#') continue; auto v = parse(l);
        if (v.size() != 3) { printf("bad two-line line: %s\n", l.c_str()); return 2; } if (v[0] + v[1] + v[2] > 12) continue; n2++;
        dom2[v[0] * 169 + v[1] * 13 + v[2]] = 1; dom2[v[1] * 169 + v[0] * 13 + v[2]] = 1; } }
    for (int s = 36; s >= 0; s--) for (int a = 0; a <= 12; a++) for (int b = 0; b <= 12; b++) for (int c = 0; c <= 12; c++) {
        if (a + b + c != s || s > 12) continue; char& d = dom2[a * 169 + b * 13 + c]; if (d) continue;
        if ((a < 12 && a + b + c < 12 && dom2[(a + 1) * 169 + b * 13 + c]) || (b < 12 && a + b + c < 12 && dom2[a * 169 + (b + 1) * 13 + c]) || (c < 12 && a + b + c < 12 && dom2[a * 169 + b * 13 + c + 1])) d = 1; }
    // three-line refuted set, closed under S3 and downward
    vector<array<int,3>> S3; { array<int,3> p = {0, 1, 2}; do S3.push_back(p); while (next_permutation(p.begin(), p.end())); }
    auto img3 = [&](const array<int,7>& v, const array<int,3>& pi) { array<int,7> w{}; for (int t = 0; t < 7; t++) { int m = 0; for (int i = 0; i < 3; i++) if (TM3[t] >> i & 1) m |= 1 << pi[i]; w[IDX3[m]] += v[t]; } return w; };
    vector<array<int,7>> all3; { array<int,7> v{}; function<void(int,int)> rec = [&](int t, int left) { if (t == 7) { all3.push_back(v); return; } for (int c = 0; c <= left; c++) { v[t] = c; rec(t + 1, left - c); } v[t] = 0; }; rec(0, K); }
    for (auto& v : all3) dom3[v] = 0;
    int n3 = 0;
    { ifstream f(argv[3]); string l; while (getline(f, l)) { if (l.empty() || l[0] == '#') continue; auto v = parse(l);
        if (v.size() != 7) { printf("bad three-line line: %s\n", l.c_str()); return 2; } array<int,7> a; int s = 0; for (int t = 0; t < 7; t++) { a[t] = v[t]; s += v[t]; } if (s > K) continue; n3++;
        for (auto& pi : S3) dom3[img3(a, pi)] = 1; } }
    sort(all3.begin(), all3.end(), [](const array<int,7>& x, const array<int,7>& y) { return accumulate(x.begin(), x.end(), 0) > accumulate(y.begin(), y.end(), 0); });
    for (auto& v : all3) { if (dom3[v]) continue; int s = accumulate(v.begin(), v.end(), 0); if (s >= K) continue;
        for (int t = 0; t < 7; t++) { auto w = v; w[t]++; if (dom3[w]) { dom3[v] = 1; break; } } }
    // the 8 line permutations keeping {0,3},{1,2}, as type permutations
    vector<array<int,15>> G; { array<int,4> p = {0, 1, 2, 3}; do {
        auto pr = [&](int a, int b) { return set<int>{p[a], p[b]}; };
        set<set<int>> P = {pr(0, 3), pr(1, 2)}; if (!P.count(set<int>{0, 3}) || !P.count(set<int>{1, 2})) continue;
        array<int,15> tp; for (int t = 0; t < 15; t++) { int m = 0; for (int i = 0; i < 4; i++) if (TM[t] >> i & 1) m |= 1 << p[i]; tp[t] = IDX[m]; }
        G.push_back(tp); } while (next_permutation(p.begin(), p.end())); }
    if (G.size() != 8) { puts("group error"); return 2; }
    // pairs and triples
    vector<array<int,2>> pairs; for (int i = 0; i < 4; i++) for (int j = i + 1; j < 4; j++) pairs.push_back({i, j});
    vector<array<int,3>> triples; for (int i = 0; i < 4; i++) for (int j = i + 1; j < 4; j++) for (int k = j + 1; k < 4; k++) triples.push_back({i, j, k});
    long long total = 0, orbits = 0, by2 = 0, by3 = 0, surv = 0, survCases = 0;
    ofstream out(argv[4]);
    out << "# fl4enum v1: K = " << K << ", surviving orbit representatives (lex-min under the 8 line symmetries), types 0 1 2 3 01 02 03 12 13 23 012 013 023 123 0123\n";
    array<int,15> v{};
    function<void(int,int)> rec = [&](int t, int left) {
        if (t == 14) { v[14] = left; total++;
            // orbit representative check
            bool rep = true; int stab = 0; for (auto& g : G) { array<int,15> w; for (int i = 0; i < 15; i++) w[g[i]] = v[i]; if (w < v) { rep = false; break; } if (w == v) stab++; }
            if (!rep) return; orbits++;
            for (auto& pq : pairs) { int a = 0, b = 0, c = 0; for (int i = 0; i < 15; i++) { bool x = TM[i] >> pq[0] & 1, y = TM[i] >> pq[1] & 1; if (x && y) c += v[i]; else if (x) a += v[i]; else if (y) b += v[i]; }
                if (a + b + c <= 12 && dom2[a * 169 + b * 13 + c]) { by2++; return; } }
            for (auto& tr : triples) { array<int,7> w{}; for (int i = 0; i < 15; i++) { int m = 0; for (int j = 0; j < 3; j++) if (TM[i] >> tr[j] & 1) m |= 1 << j; if (m) w[IDX3[m]] += v[i]; }
                if (dom3[w]) { by3++; return; } }
            surv++; survCases += 8 / stab;
            for (int i = 0; i < 15; i++) out << (i ? "," : "") << v[i]; out << "\n"; return; }
        for (int c = 0; c <= left; c++) { v[t] = c; rec(t + 1, left - c); } v[t] = 0; };
    rec(0, K);
    printf("fl4enum v1: K %d; refuted two-line profiles read %d, three-line %d\n", K, n2, n3);
    printf("cases %lld, orbits %lld: refuted by a two-line trace %lld, by a three-line trace %lld, surviving %lld (%lld cases)\n", total, orbits, by2, by3, surv, survCases);
    return 0;
}
