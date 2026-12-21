"""L2 (main session, own code): membership of coolman-377's weight-26/28 lift stocks (exact-686 kit).
For each saved hit space V (binary/hits2822.json, hits2623.json), our own lifting lists EVERY binary matrix S = Z xor E with
  - E inside the 600 ones of Z (points off the line), only in the d affected columns of the representative, each >= 1 edit,
  - |E| = T exactly,
  - every edited column's projection in V (projection: parity against the all-points mask and, in each affected
    direction, against line(level) xor line(last affected level); RANK.md 'Symmetry and complete projection').
The sorted matrix list is hashed as in their lift files and compared (digest and count) with lift2822.json / lift2623.json.
Matrices are written for our own factor test (factor14.cpp).
Their code is used ONLY to map a representative index to its line layout (binary/orbits.py build, read in full).
Usage: python -I lift_check.py <kit dir> <out dir>"""
import json, sys, hashlib
from math import comb
from itertools import combinations_with_replacement
from pathlib import Path
kit = Path(sys.argv[1]); out = Path(sys.argv[2])
sys.path.insert(0, str(kit / 'binary'))
from orbits import build as orbit_build          # index -> layout only
ALL = (1 << 25) - 1
def line(j, t):                                   # forms x, y, x+y, 2x+y, 3x+y, 4x+y on points i = 5x + y
    return sum(1 << i for i in range(25) if ((i // 5) if j == 0 else ((j - 1) * (i // 5) + i % 5) % 5) == t)
# sanity: AG(2,5): 30 lines of 5 points, any two points on exactly one line
L = [line(j, t) for j in range(6) for t in range(5)]
assert all(bin(x).count('1') == 5 for x in L)
for a in range(25):
    for b in range(a + 1, 25):
        assert sum(1 for x in L if x >> a & 1 and x >> b & 1) == 1
def layouts(d):
    if d == 22: stock = json.loads((kit / 'binary/stock2222.json').read_text())
    else: stock = [[(1,) * x for x in row] for D in range(4, 7) for row in combinations_with_replacement(range(1, 6), D) if sum(row) == d]
    rows = [(n, t) for g in stock for n, t in orbit_build(g)]
    assert sum(n for n, t in rows) == comb(30, d)
    return rows
def span(vs):
    S = {0}
    for x in vs:
        if x not in S: S |= {y ^ x for y in S}
    return S
def lift(g, T, V):
    masks = [ALL]; dirty = []
    for j, row in enumerate(g):
        act = [line(j, t) for t, z in enumerate(row) if z]
        masks += [x ^ act[-1] for x in act[:-1]]
        dirty += [5 * j + t for t, z in enumerate(row) if z]
    proj = lambda x: sum(((x & m).bit_count() & 1) << k for k, m in enumerate(masks))
    base = [ALL ^ line(i // 5, i % 5) for i in range(30)]
    clean = [base[i] for i in range(30) if i not in dirty]
    assert not any(proj(c) for c in clean)            # projection kills the clean columns
    extra = T - len(dirty); assert extra >= 0
    # options[i][m] = list of (column after m edits) whose projection lies in V
    opts = {}
    for i in dirty:
        pts = [p for p in range(25) if base[i] >> p & 1]; assert len(pts) == 20
        pimg = [proj(1 << p) for p in pts]; z0 = proj(base[i])
        per = {}
        def rec(k, m, mask, img):
            if m == 0:
                if img in V: per.setdefault(cnt[0], []).append(base[i] ^ mask)
                return
            for q in range(k, 20 - m + 1):
                rec(q + 1, m - 1, mask | (1 << pts[q]), img ^ pimg[q])
        for m in range(1, extra + 2):
            cnt = [m]; rec(0, m, 0, z0)
        opts[i] = per
    found = set(); cols = list(base)
    order = sorted(dirty, key=lambda i: sum(len(v) for v in opts[i].values()))
    def visit(k, room):
        if k == len(order):
            if room == 0: found.add(tuple(cols))
            return
        i = order[k]
        for m, lst in opts[i].items():
            if m - 1 <= room:
                for c in lst:
                    cols[i] = c; visit(k + 1, room - (m - 1))
        cols[i] = base[i]
    visit(0, extra)
    return found
report = []
for T, d in ((28, 22), (26, 23)):
    hits = json.loads((kit / f'binary/hits{T}{d}.json').read_text())
    theirs = {r[0]: r for r in json.loads((kit / f'binary/lift{T}{d}.json').read_text())}
    lay = layouts(d)
    allm = []
    for idx, (stop, sol) in hits.items():
        i = int(idx); assert not stop
        g = lay[i][1]
        spaces = {frozenset(span(h)) for h in sol}
        mats = set()
        for V in spaces: mats |= lift(g, T, V)
        m = sorted(mats)
        s = ''.join(' '.join(map(str, v)) + '\n' for v in m)
        dig = hashlib.sha256(s.encode()).hexdigest()
        th = theirs[i]
        same = (dig == th[3] and len(m) == th[2] and len(sol) == th[1])
        # weight / support checks, our own
        for M in m:
            E = [M[c] ^ (ALL ^ line(c // 5, c % 5)) for c in range(30)]
            assert all(E[c] & ~(ALL ^ line(c // 5, c % 5)) == 0 for c in range(30))   # edits only on ones of Z
            assert sum(bin(e).count('1') for e in E) == T and sum(1 for e in E if e) == d
        print(f'T={T} d={d} rep {i}: hits {len(sol)} distinct spaces {len(spaces)} matrices ours {len(m)} theirs {th[2]} digest match {dig == th[3]}')
        report.append((T, d, i, len(m), same))
        allm += m
    (out / f'mats{T}{d}.txt').write_text(''.join(' '.join(map(str, v)) + '\n' for v in allm))
    assert set(theirs) == {int(k) for k in hits}
print('ALL MATCH' if all(r[-1] for r in report) else 'MISMATCH', report)
