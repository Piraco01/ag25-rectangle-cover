"""Pinned-pair classes for area 54: orbits of the board's 12,000 symmetries (AGL(2,5)) on pairs
(a 6x9 rectangle, a second maximal rectangle of each shape). Exact; 1 core. Estimate only, no LP.
Method: the 6x9 rectangles form one orbit (checked), so pair orbits with a fixed 6x9 = orbits of its stabilizer on the
second rectangles; for 6x9 + 6x9 the unordered count uses the swap (Burnside over {id, swap})."""
import sys, collections, itertools, time
sys.stdout.reconfigure(encoding='utf-8')
t0 = time.time()
P = [(x, y) for x in range(5) for y in range(5)]
LINES = [frozenset((x, (m * x + b) % 5) for x in range(5)) for m in range(5) for b in range(5)] + [frozenset((c, y) for y in range(5)) for c in range(5)]
LI = {L: j for j, L in enumerate(LINES)}
inc = [sum(1 << j for j, L in enumerate(LINES) if p in L) for p in P]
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
shape = lambda r: (bin(r[0]).count('1'), bin(r[1]).count('1'))
# group AGL(2,5)
G = []
for a, b, c, d in itertools.product(range(5), repeat=4):
    if (a * d - b * c) % 5 == 0: continue
    for e, f in itertools.product(range(5), repeat=2):
        img = [((a * x + b * y + e) % 5, (c * x + d * y + f) % 5) for x, y in P]
        pp = [5 * u + v for u, v in img]
        lp = [LI[frozenset(img[5 * x + y] for x, y in L)] for L in LINES]
        G.append((pp, lp))
assert len(G) == 12000
def act(g, r):
    pp, lp = g; S, C = r
    S2 = 0; C2 = 0
    i = 0
    while S:
        if S & 1: S2 |= 1 << pp[i]
        S >>= 1; i += 1
    j = 0
    while C:
        if C & 1: C2 |= 1 << lp[j]
        C >>= 1; j += 1
    return (S2, C2)
big = [r for r in rects if shape(r) == (6, 9)]
R0 = big[0]
orb = {act(g, R0) for g in G}
print('6x9 rectangles: %d; orbit of one: %d (one orbit: %s)' % (len(big), len(orb), len(orb) == len(big)))
stab = [g for g in G if act(g, R0) == R0]
print('stabilizer of a 6x9: %d elements' % len(stab))
# orbits of stab on all other rectangles, grouped by shape; record overlap and union
seen = set(); classes = collections.defaultdict(list)   # shape -> list of (orbit size, overlap)
for r in rects:
    if r == R0 or r in seen: continue
    o = {act(g, r) for g in stab}
    seen |= o
    ov = bin(R0[0] & r[0]).count('1') * bin(R0[1] & r[1]).count('1')
    classes[shape(r)].append((len(o), ov))
# unordered 6x9 + 6x9: an ordered class (R0, X) is swap-symmetric if some g maps X -> R0 and R0 -> into X's stab-orbit
cl54 = []
done = set()
for r in big:
    if r == R0 or r in done: continue
    o = {act(g, r) for g in stab}; done |= o
    gs = [g for g in G if act(g, r) == R0]
    sym = act(gs[0], R0) in o
    cl54.append(sym)
n_ord = len(cl54); n_sym = sum(cl54)
print('6x9 + 6x9: ordered classes %d, swap-symmetric %d -> unordered classes %d' % (n_ord, n_sym, (n_ord + n_sym) // 2))
byarea = collections.defaultdict(lambda: [0, 0])
print('\nsecond rectangle shape | area | rectangles | classes with a fixed 6x9 | overlaps seen (cells: classes)')
for s in sorted(classes, key=lambda s: (-s[0] * s[1], s)):
    L = classes[s]; n = sum(x for x, _ in L)
    ovs = collections.Counter(ov for _, ov in L)
    byarea[s[0] * s[1]][0] += len(L); byarea[s[0] * s[1]][1] += n
    print('%-8s | %3d | %7d | %6d | %s' % ('%dx%d' % s, s[0] * s[1], n + (1 if s == (6, 9) else 0), len(L), ', '.join('%d: %d' % kv for kv in sorted(ovs.items()))))
print('\nby area of the second rectangle: ' + ', '.join('%d: %d classes' % (a, v[0]) for a, v in sorted(byarea.items(), reverse=True)))
print('total classes (fixed 6x9, any second maximal rectangle): %d (vs 360,904 raw); time %.0f s' % (sum(v[0] for v in byarea.values()), time.time() - t0))
