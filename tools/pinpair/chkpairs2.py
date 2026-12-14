"""Independent check of the area-50 and area-49 pinned-pair classes (mkmanifest.py), in the checker's ROWS labelling.
Shares no code with the builder: the group is chkpairs.py's (affine frames found from M, every map verified on all
30 lines, 12,000 maps), rectangles are enumerated here from M by closure. Checks, for one node file:
(1) every node fixes the same 6x9 rectangle A and a second maximal all-zero rectangle B of the stated area;
(2) the 1,000 6x9 rectangles are one orbit, so fixing A loses nothing; Stab(A) is computed;
(3) the Stab(A)-orbits on all maximal rectangles of that area: the nodes hit every orbit exactly once.
usage: chkpairs2.py FILE.nodes AREA   (Piraco01 with Claude, 2026-12-14)"""
import sys, itertools
sys.stdout.reconfigure(encoding='utf-8')
ROWS = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625,
        142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433,
        538452098, 539017476, 541132296, 545392688]
LS = [frozenset(i for i in range(25) if ROWS[i] >> j & 1) for j in range(30)]
LI = {L: j for j, L in enumerate(LS)}
def maxzero(pm, lm):
    if any(ROWS[i] >> j & 1 for i in range(25) if pm >> i & 1 for j in range(30) if lm >> j & 1): return False
    rows = sum(1 << i for i in range(25) if all(not (ROWS[i] >> j & 1) for j in range(30) if lm >> j & 1))
    cols = sum(1 << j for j in range(30) if all(not (ROWS[i] >> j & 1) for i in range(25) if pm >> i & 1))
    return rows == pm and cols == lm
AREA = int(sys.argv[2]); pc = lambda x: bin(x).count('1')
pairs = []
for ln in open(sys.argv[1]):
    t = ln.split()
    if t and t[0] == 'NODE':
        assert t[2] == '2'
        pairs.append(((int(t[3]), int(t[4])), (int(t[5]), int(t[6]))))
for a, b in pairs:
    assert maxzero(*a) and pc(a[0]) == 6 and pc(a[1]) == 9, a
    assert maxzero(*b) and pc(b[0]) * pc(b[1]) == AREA, b
assert len({a for a, _ in pairs}) == 1
A = pairs[0][0]
print('(1) %d nodes; A is a maximal all-zero 6x9 shared by all; every B is maximal all-zero of area %d' % (len(pairs), AREA))
# all 6x9 rectangles of M: rows = 6-sets of points with no three on a line of M, cols = lines missing them
def coll(a, b, c): return any(a in L and b in L and c in L for L in LS)
arcs = [P for P in itertools.combinations(range(25), 6) if not any(coll(*T) for T in itertools.combinations(P, 3))]
big = []
for P in arcs:
    pm = sum(1 << i for i in P); lm = sum(1 << j for j in range(30) if not (LS[j] & set(P)))
    if maxzero(pm, lm) and bin(lm).count('1') == 9: big.append((pm, lm))
assert len(big) == 1000
idx = {r: k for k, r in enumerate(big)}
# group: maps fixing coordinates found from M itself: choose an affine frame (o, e1, e2) and every image frame; the map
# x = o + s*(e1-o) + t*(e2-o) is built from M's parallel classes (lines through points), then verified on all lines.
def line_through(a, b): return next(L for L in LS if a in L and b in L)
def parallel(L, p): return next(M_ for M_ in LS if p in M_ and (M_ == L or not (M_ & L)))
def meet(L1, L2):
    s = L1 & L2; return next(iter(s)) if len(s) == 1 else None
def coords(o, e1, e2):
    # point grid: on line o-e1 the points are 'x-axis', on o-e2 'y-axis'; label each axis by repeated translation
    X, Y = line_through(o, e1), line_through(o, e2)
    def axis(L, start, step):
        seq = [start, step]
        while len(seq) < 5:   # next = translate: point c with c-prev parallel structure: use midpoint-free construction
            p, q = seq[-2], seq[-1]
            # q + (q - p): take an off-line point z, lines z-p and z-q; parallel to z-p through q meets parallel... use a helper
            z = next(i for i in range(25) if i not in L)
            w = meet(parallel(line_through(p, z), q), parallel(L, z))   # w = z + (q - p)
            r = meet(parallel(line_through(q, z), w), L)                 # r = q + (q - p)
            seq.append(r)
        return seq
    ax, ay = axis(X, o, e1), axis(Y, o, e2)
    grid = {}
    for s in range(5):
        for t in range(5):
            if s == 0: grid[(s, t)] = ay[t]; continue
            if t == 0: grid[(s, t)] = ax[s]; continue
            grid[(s, t)] = meet(parallel(Y, ax[s]), parallel(X, ay[t]))
    return grid
o0, e10, e20 = 0, next(iter(LS[0] - {0})) if 0 in LS[0] else None, None
o0 = 0; L0 = next(L for L in LS if 0 in L); e10 = min(L0 - {0}); e20 = min(i for i in range(25) if i not in L0)
g0 = coords(o0, e10, e20)
assert len(set(g0.values())) == 25
G = set()
for o in range(25):
    for e1 in range(25):
        if e1 == o: continue
        for e2 in range(25):
            if e2 in (o, e1) or coll(o, e1, e2): continue
            g1 = coords(o, e1, e2)
            pp = [0] * 25
            for k, v in g0.items(): pp[v] = g1[k]
            if len(set(pp)) != 25: continue
            try: lp = tuple(LI[frozenset(pp[i] for i in L)] for L in LS)
            except KeyError: continue
            G.add((tuple(pp), lp))
print('(2a) automorphisms of M found from affine frames and verified on every line: %d distinct' % len(G))
assert len(G) == 12000
def act(g, r):
    pp, lp = g
    return (sum(1 << pp[i] for i in range(25) if r[0] >> i & 1), sum(1 << lp[j] for j in range(30) if r[1] >> j & 1))
# union-find over unordered pairs with ALL group elements applied to one pair per step would be slow; use a small
# generating set: random elements until the generated orbit of the frame covers the group (checked by closure size)
import random
rnd = random.Random(1); Gl = list(G); gens = rnd.sample(Gl, 4)
# closure check of gens on points+lines: generated group must have 12,000 elements
def compose(g, h):  # g after h
    return (tuple(g[0][h[0][i]] for i in range(25)), tuple(g[1][h[1][j]] for j in range(30)))
e = (tuple(range(25)), tuple(range(30))); seen = {e}; fr = [e]
while fr:
    nf = []
    for x in fr:
        for g in gens:
            y = compose(g, x)
            if y not in seen: seen.add(y); nf.append(y)
    fr = nf

assert len(seen) == 12000, len(seen)
stab = [g for g in G if act(g, A) == A]
orbA = {act(g, A) for g in G}
assert len(orbA) == 1000 and set(big) == orbA and len(stab) == 12
print('(2) the 1,000 6x9 rectangles are one orbit; |Stab(A)| = %d' % len(stab))
# all maximal all-zero rectangles of M by closure: column sets are intersections of zero-line sets of points
zl = [sum(1 << j for j in range(30) if not ROWS[i] >> j & 1) for i in range(25)]
cl = {(1 << 30) - 1}
for i in range(25): cl |= {C & zl[i] for C in list(cl)}
allr = set()
for C in cl:
    if not C: continue
    pm = sum(1 << i for i in range(25) if zl[i] & C == C)
    if pm and maxzero(pm, C): allr.add((pm, C))
RS = [r for r in allr if pc(r[0]) * pc(r[1]) == AREA]
print('    maximal rectangles of M: %d; of area %d: %d' % (len(allr), AREA, len(RS)))
orbit_of = {}
for r in RS:
    if r in orbit_of: continue
    o = {act(g, r) for g in stab}
    for x in o: orbit_of[x] = r
roots = set(orbit_of.values())
hit = [orbit_of[b] for _, b in pairs]
print('(3) Stab(A)-orbits on area-%d rectangles: %d; nodes hit %d distinct orbits, %d nodes' % (AREA, len(roots), len(set(hit)), len(hit)))
ok = len(roots) == len(set(hit)) == len(hit)
print('RESULT', 'EXHAUSTIVE, NO REPEATS' if ok else 'FAIL')
