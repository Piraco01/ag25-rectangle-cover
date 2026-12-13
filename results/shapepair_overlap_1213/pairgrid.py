"""Pair classes for EVERY (largest shape, next-largest shape): orbits of the board's 12,000 symmetries on pairs of distinct
maximal rectangles, by Burnside over conjugacy classes (exact integers). Same shape: unordered pairs; different shapes:
one orbit count per unordered shape pair. Output: per (shape A, shape B) and per (area a >= area b) grid. 1 core.
Cross-check: with A = 6x9 it must give 65 (6x9 + 6x9), 580 (5x10), 60 (10x5), 1,040 (7x7) ... as pairclasses.py."""
import sys, itertools, collections, time, json
sys.stdout.reconfigure(encoding='utf-8')
t0 = time.time()
P = [(x, y) for x in range(5) for y in range(5)]
OL = [frozenset(5 * x + (m * x + b) % 5 for x in range(5)) for m in range(5) for b in range(5)] + [frozenset(5 * c + y for y in range(5)) for c in range(5)]
OLI = {L: j for j, L in enumerate(OL)}
inc = [sum(1 << j for j, L in enumerate(OL) if p in L) for p in range(25)]
zc = [sum(1 << i for i in range(25) if not inc[i] >> j & 1) for j in range(30)]
zr = [((1 << 30) - 1) & ~r for r in inc]
closed = {(1 << 25) - 1}
for j in range(30): closed |= {S & zc[j] for S in list(closed)}
rects = []
for S in closed:
    if not S: continue
    C = (1 << 30) - 1
    for i in range(25):
        if S >> i & 1: C &= zr[i]
    if C: rects.append((S, C))
assert len(rects) == 360905
shp = lambda r: (bin(r[0]).count('1'), bin(r[1]).count('1'))
SH = sorted({shp(r) for r in rects}, key=lambda s: (-s[0] * s[1], s))
si = {s: k for k, s in enumerate(SH)}
rsh = [si[shp(r)] for r in rects]
G = []
for a, b, c, d in itertools.product(range(5), repeat=4):
    if (a * d - b * c) % 5 == 0: continue
    for e, f in itertools.product(range(5), repeat=2):
        pp = tuple(5 * ((a * x + b * y + e) % 5) + (c * x + d * y + f) % 5 for x, y in P)
        lp = tuple(OLI[frozenset(pp[p] for p in L)] for L in OL)
        G.append((pp, lp))
idx = {g: k for k, g in enumerate(G)}
def comp(g, h): return (tuple(g[0][h[0][i]] for i in range(25)), tuple(g[1][h[1][j]] for j in range(30)))
def inv(g):
    p = [0] * 25; l = [0] * 30
    for i, v in enumerate(g[0]): p[v] = i
    for j, v in enumerate(g[1]): l[v] = j
    return (tuple(p), tuple(l))
cls = [-1] * len(G); reps = []; sizes = []
for k, g in enumerate(G):
    if cls[k] >= 0: continue
    c = len(reps); members = {idx[comp(comp(h, g), inv(h))] for h in G}
    for m in members: cls[m] = c
    reps.append(g); sizes.append(len(members))
print('conjugacy classes: %d (sizes sum %d), %.0f s' % (len(reps), sum(sizes), time.time() - t0))
# fixed rectangles per shape for each class rep; and the class of g^2
def fixes(g):
    pp, lp = g; cnt = [0] * len(SH)
    for r, s in zip(rects, rsh):
        S, C = r
        S2 = 0; i = 0; x = S
        while x:
            if x & 1: S2 |= 1 << pp[i]
            x >>= 1; i += 1
        if S2 != S: continue
        C2 = 0; j = 0; x = C
        while x:
            if x & 1: C2 |= 1 << lp[j]
            x >>= 1; j += 1
        if C2 == C: cnt[s] += 1
    return cnt
FIX = [fixes(g) for g in reps]
sq = [cls[idx[comp(g, g)]] for g in reps]
print('fixed counts done, %.0f s' % (time.time() - t0))
N = 12000
out = {}
for A, B in itertools.combinations_with_replacement(range(len(SH)), 2):
    if A == B:
        tot = sum(sizes[c] * ((FIX[c][A] * (FIX[c][A] - 1)) // 2 + (FIX[sq[c]][A] - FIX[c][A]) // 2) for c in range(len(reps)))
    else:
        tot = sum(sizes[c] * FIX[c][A] * FIX[c][B] for c in range(len(reps)))
    assert tot % N == 0, (A, B, tot)
    out[(SH[A], SH[B])] = tot // N
big = (6, 9)
chk = {s: out[(big, s)] if (big, s) in out else out[(s, big)] for s in [(6, 9), (5, 10), (10, 5), (7, 7), (4, 12), (6, 8), (8, 6)]}
print('cross-check with a 6x9:', chk)
assert chk == {(6, 9): 65, (5, 10): 580, (10, 5): 60, (7, 7): 1040, (4, 12): 598, (6, 8): 1560, (8, 6): 930}
json.dump([{'A': '%dx%d' % A, 'aA': A[0] * A[1], 'B': '%dx%d' % B, 'aB': B[0] * B[1], 'classes': v} for (A, B), v in out.items()],
          open('pairgrid.json', 'w'), indent=0)
grid = collections.Counter()
for (A, B), v in out.items():
    a, b = A[0] * A[1], B[0] * B[1]
    grid[(max(a, b), min(a, b))] += v
areas = sorted({s[0] * s[1] for s in SH}, reverse=True)
print('\nlargest area | next-largest area: classes (all pairs of maximal rectangles, up to symmetry)')
for a in areas[:12]:
    print('%3d | ' % a + ', '.join('%d: %d' % (b, grid[(a, b)]) for b in areas if b <= a and grid[(a, b)]))
print('total %.0f s' % (time.time() - t0))
