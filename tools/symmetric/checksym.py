# checksym v1 (2026-12-12, Piraco01 with Claude): independent check of covers written by symsearch.
# Rebuilds the AG(2,q) board from the field formulas (own code, not symsearch's), then for every cover checks:
# each rectangle is all-zero, the rectangles are distinct, every zero is covered, the count is <= K, and the set of
# rectangles is mapped onto itself by the stated affine map. Exit 0 only if every cover passes (and at least one).
# usage: python -I checksym.py OUT.json
import json, sys
sys.stdout.reconfigure(encoding='utf-8')
d = json.load(open(sys.argv[1], encoding='utf-8'))
q = d['q']; a, b, c, dd, e, f = d['map']; K = d['K']
def add(x, y): return x ^ y if q == 4 else (x + y) % q
def mul(x, y):
    if q != 4: return x * y % q
    r = 0
    for i in range(2):
        if y >> i & 1: r ^= x << i
    return r ^ 0b111 if r & 4 else r
pts = [(x, y) for x in range(q) for y in range(q)]
lines = []
for m in range(q):
    for bb in range(q): lines.append(frozenset(i for i, (x, y) in enumerate(pts) if y == add(mul(m, x), bb)))
for cc in range(q): lines.append(frozenset(i for i, (x, y) in enumerate(pts) if x == cc))
NL = len(lines)
zeros = {(i, j) for i in range(len(pts)) for j in range(NL) if i not in lines[j]}
def gpt(i):
    x, y = pts[i]; return pts.index((add(add(mul(a, x), mul(b, y)), e), add(add(mul(c, x), mul(dd, y)), f)))
gp = [gpt(i) for i in range(len(pts))]
gl = [lines.index(frozenset(gp[i] for i in L)) for L in lines]
def unpack(m, n): return frozenset(i for i in range(n) if m >> i & 1)
ok = True
covers = d['covers']
for ci, cv in enumerate(covers):
    rects = [(unpack(p, len(pts)), unpack(l, NL)) for p, l in cv]
    errs = []
    if len(set(rects)) != len(rects): errs.append('repeated rectangle')
    if len(rects) > K: errs.append('%d rectangles > K = %d' % (len(rects), K))
    cov = set()
    for P, L in rects:
        cells = {(i, j) for i in P for j in L}
        if not cells or not cells <= zeros: errs.append('a rectangle is empty or not all-zero')
        cov |= cells
    if cov != zeros: errs.append('%d zeros uncovered' % len(zeros - cov))
    img = {(frozenset(gp[i] for i in P), frozenset(gl[j] for j in L)) for P, L in rects}
    if img != set(rects): errs.append('not invariant under the map')
    print('cover %d: %d rectangles: %s' % (ci, len(rects), 'OK' if not errs else 'FAIL ' + '; '.join(errs)))
    ok = ok and not errs
print('RESULT: %s (%d covers, q=%d, K=%d, map %s)' % ('ALL VALID' if ok and covers else ('NO COVERS' if not covers else 'INVALID'), len(covers), q, K, d['map']))
sys.exit(0 if ok and covers else 1)
