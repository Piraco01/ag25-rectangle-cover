// lratrenum v1 (2026-12-12, Piraco01 with Claude): renumbers a TEXT LRAT proof so that added clauses get consecutive
// ids m+1, m+2, ... (m = clauses of the CNF), as Lean's LRAT checker requires (it numbers clauses itself).
// Untrusted step: a wrong renumbering can only make the checkers fail, never make a wrong proof pass.
// usage: lratrenum FILE.cnf IN.lrat OUT.lrat
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    if (argc < 4) { fprintf(stderr, "usage: lratrenum FILE.cnf IN.lrat OUT.lrat\n"); return 2; }
    long long m = -1; { FILE* f = fopen(argv[1], "r"); if (!f) { perror("cnf"); return 2; } char line[4096];
        while (fgets(line, sizeof line, f)) if (line[0] == 'p') { long long v; if (sscanf(line, "p cnf %lld %lld", &v, &m) != 2) { fprintf(stderr, "bad header\n"); return 2; } break; } fclose(f); }
    if (m < 0) { fprintf(stderr, "no header\n"); return 2; }
    FILE* in = fopen(argv[2], "r"); FILE* out = fopen(argv[3], "w"); if (!in || !out) { perror("open"); return 2; }
    static char buf[1 << 20]; setvbuf(out, nullptr, _IOFBF, 1 << 22);
    unordered_map<long long, long long> mp; mp.reserve(1 << 20); long long next = m + 1, lines = 0;
    auto mapid = [&](long long id) -> long long { if (id <= m) return id; auto it = mp.find(id); if (it == mp.end()) { fprintf(stderr, "unknown id %lld at line %lld\n", id, lines); exit(3); } return it->second; };
    // tokenizer over the whole stream
    auto rd = [&](long long& v, bool& isD) -> bool { int c; do c = fgetc(in); while (c == ' ' || c == '\n' || c == '\r' || c == '\t');
        if (c == EOF) return false; if (c == 'd') { isD = true; return true; } isD = false; bool neg = false; if (c == '-') { neg = true; c = fgetc(in); }
        if (c < '0' || c > '9') { fprintf(stderr, "bad char %d\n", c); exit(3); } long long x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = fgetc(in); } v = neg ? -x : x; return true; };
    long long id; bool d;
    while (rd(id, d)) {
        lines++; long long v; bool dd;
        if (!rd(v, dd)) { fprintf(stderr, "truncated\n"); return 3; }
        if (dd) {   // deletion: id d ids 0
            fprintf(out, "%lld d", next - 1);
            while (rd(v, dd) && v != 0) { long long n = mapid(v); fprintf(out, " %lld", n); mp.erase(v); }
            fprintf(out, " 0\n");
        } else {    // addition: id lits 0 hints 0
            long long nid = next++; mp[id] = nid; fprintf(out, "%lld", nid);
            while (v != 0) { fprintf(out, " %lld", v); if (!rd(v, dd)) { fprintf(stderr, "truncated\n"); return 3; } }
            fprintf(out, " 0");
            while (rd(v, dd) && v != 0) { long long n = mapid(llabs(v)); fprintf(out, " %lld", v < 0 ? -n : n); }
            fprintf(out, " 0\n");
        }
    }
    fclose(out); fprintf(stderr, "lratrenum: %lld lines, %lld added clauses, ids %lld..%lld\n", lines, next - m - 1, m + 1, next - 1);
    return 0;
}
