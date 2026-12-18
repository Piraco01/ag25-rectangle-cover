// lratcore.cpp v1 (2026-12-18, Claude with Piraco01). Used original clauses of a text LRAT refutation.
// Reads a text LRAT proof (CaDiCaL --lrat=true --binary=false) on stdin. Lines: "id lits... 0 hints... 0" (addition) or
// "id d ids... 0" (deletion, ignored). Forward pass: every addition's hints go to a binary spool file as
// [hints...][count][id] (uint32 words), so the file can be read back to front. The empty clause is the addition with no
// literals. Backward pass: mark the empty clause, then for every spooled record from last to first, if its id is marked,
// mark its hints (LRAT hints always name earlier clauses, so one backward sweep reaches every used clause).
// Output (stdout): "EMPTY id", "USED_ORIG k" and one line "O id" per used original clause (id <= NORIG), increasing.
// Usage: zcat P.lrat.gz | lratcore NORIG SPOOLFILE > used.txt      Exit 2 on a format error or no empty clause.
// Not a checker: it trusts that the proof was verified (lrat-check) and only reads its dependency graph.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <string>
using namespace std;

static char ibuf[1 << 22]; static size_t ilen = 0, ipos = 0;
static int gc() { if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof ibuf, stdin); ipos = 0; if (!ilen) return -1; } return ibuf[ipos++]; }
// read next token: returns 0 at EOF, 1 number (in v, neg flag), 2 the word "d"
static int tok(int64_t &v, bool &nl) {
    int c; nl = false;
    do { c = gc(); if (c == '\n') nl = true; } while (c == ' ' || c == '\n' || c == '\r' || c == '\t');
    if (c < 0) return 0;
    if (c == 'd') return 2;
    bool neg = false; if (c == '-') { neg = true; c = gc(); }
    if (c < '0' || c > '9') { fprintf(stderr, "format error: char %d\n", c); exit(2); }
    int64_t x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    if (c == '\n') nl = true;
    v = neg ? -x : x; return 1;
}

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: lratcore NORIG SPOOLFILE < proof.lrat\n"); return 2; }
    const uint32_t NORIG = (uint32_t)strtoul(argv[1], 0, 10);
    FILE *sp = fopen(argv[2], "wb"); if (!sp) { perror("spool"); return 2; }
    vector<uint32_t> wb; wb.reserve(1 << 20);
    auto flush = [&]() { if (!wb.empty()) { fwrite(wb.data(), 4, wb.size(), sp); wb.clear(); } };
    int64_t v; bool nl; uint32_t maxid = NORIG, emptyid = 0; uint64_t nadd = 0, nhint = 0;
    vector<uint32_t> h;
    while (true) {
        int t = tok(v, nl); if (t == 0) break;
        if (t != 1 || v <= 0) { fprintf(stderr, "format error: line must start with a positive id\n"); return 2; }
        uint32_t id = (uint32_t)v;
        int64_t w; t = tok(w, nl);
        if (t == 2) { // deletion: skip ids to 0
            while (true) { t = tok(w, nl); if (t != 1) { fprintf(stderr, "format error in deletion\n"); return 2; } if (w == 0) break; }
            continue;
        }
        if (t != 1) { fprintf(stderr, "format error after id\n"); return 2; }
        if (id <= NORIG) { fprintf(stderr, "format error: added id %u <= NORIG\n", id); return 2; }
        int nlits = 0;
        while (w != 0) { nlits++; t = tok(w, nl); if (t != 1) { fprintf(stderr, "format error in literals\n"); return 2; } }
        h.clear();
        while (true) { t = tok(w, nl); if (t != 1) { fprintf(stderr, "format error in hints\n"); return 2; } if (w == 0) break;
            int64_t a = w < 0 ? -w : w; if (a >= id) { fprintf(stderr, "hint %lld not earlier than %u\n", (long long)a, id); return 2; }
            h.push_back((uint32_t)a); }
        for (uint32_t x : h) wb.push_back(x);
        wb.push_back((uint32_t)h.size()); wb.push_back(id);
        if (wb.size() > (1u << 20)) flush();
        nadd++; nhint += h.size(); if (id > maxid) maxid = id;
        if (nlits == 0 && !emptyid) emptyid = id;
    }
    flush(); fclose(sp);
    if (!emptyid) { fprintf(stderr, "no empty clause\n"); return 2; }
    vector<uint8_t> mark(maxid + 1, 0); mark[emptyid] = 1;
    FILE *rp = fopen(argv[2], "rb"); if (!rp) { perror("spool read"); return 2; }
    _fseeki64(rp, 0, SEEK_END); int64_t sz = _ftelli64(rp) / 4;
    // reverse word reader
    const int64_t CH = 1 << 22; vector<uint32_t> buf(CH); int64_t bstart = sz, bpos = 0; // buf holds words [bstart, bstart+blen)
    int64_t blen = 0;
    auto prevw = [&](int64_t &pos) -> uint32_t { // pos = index of word to read (moving down)
        if (pos < bstart) { int64_t ns = pos + 1 - CH; if (ns < 0) ns = 0; blen = pos + 1 - ns; bstart = ns;
            _fseeki64(rp, bstart * 4, SEEK_SET); if ((int64_t)fread(buf.data(), 4, blen, rp) != blen) { fprintf(stderr, "spool read error\n"); exit(2); } }
        return buf[pos - bstart];
    };
    (void)bpos;
    int64_t pos = sz - 1; uint64_t recs = 0;
    while (pos >= 0) {
        uint32_t id = prevw(pos); pos--; uint32_t cnt = prevw(pos); pos--;
        recs++;
        if (mark[id]) for (uint32_t k = 0; k < cnt; k++) { uint32_t x = prevw(pos); pos--; mark[x] = 1; }
        else pos -= cnt;
    }
    fclose(rp);
    if (recs != nadd) { fprintf(stderr, "record count mismatch %llu %llu\n", (unsigned long long)recs, (unsigned long long)nadd); return 2; }
    uint64_t used = 0, usedadd = 0; for (uint32_t i = 1; i <= NORIG; i++) used += mark[i];
    for (uint32_t i = NORIG + 1; i <= maxid; i++) usedadd += mark[i];
    printf("EMPTY %u\nADDED %llu HINTS %llu USED_ADDED %llu\nUSED_ORIG %llu\n", emptyid, (unsigned long long)nadd,
           (unsigned long long)nhint, (unsigned long long)usedadd, (unsigned long long)used);
    for (uint32_t i = 1; i <= NORIG; i++) if (mark[i]) printf("O %u\n", i);
    return 0;
}
