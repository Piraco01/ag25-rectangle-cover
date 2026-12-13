"""Pinned-pair pilot, node files: the 65 classes of two 6x9 rectangles under the board's 12,000 symmetries, written in
the chk14node / nodelp point and line labelling (ROWS). Each class = one NODE with 2 fixed rectangles, appended to the
area-54 CASE lines made by tools/profiles/mkcases.py.  usage: mkpairs.py CASEDIR OUTDIR
Exact; 1 core; seconds. Unordered classes: one representative per orbit of {R0, X} (swap folded)."""
import sys, os, itertools, glob
sys.stdout.reconfigure(encoding='utf-8')
ROWS = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625,
        142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433,
        538452098, 539017476, 541132296, 545392688]
MLINES = [frozenset(i for i in range(25) if ROWS[i] >> j & 1) for j in range(30)]
MLI = {L: j for j, L in enumerate(MLINES)}
P = [(x, y) for x in range(5) for y in range(5)]
OL = [frozenset(5 * x + (m * x + b) % 5 for x in range(5)) for m in range(5) for b in range(5)] + [frozenset(5 * c + y for y in range(5)) for c in range(5)]
ocol = {}
for L in OL:
    for a, b in itertools.combinations(sorted(L), 2): ocol[(a, b)] = L
def mcoll(a, b, c): return any(a in L and b in L and c in L for L in MLINES)
def ocoll(a, b, c):
    L = ocol[(min(a, b), max(a, b))]; return c in L
# DFS isomorphism own -> M (point bijection preserving collinearity of triples)
f = [-1] * 25; used = [False] * 25
def dfs(k):
    if k == 25: return True
    for t in range(25):
        if used[t]: continue
        ok = True
        for a in range(k):
            for b in range(a + 1, k):
                if ocoll(a, b, k) != mcoll(f[a], f[b], t): ok = False; break
            if not ok: break
        if ok:
            f[k] = t; used[t] = True
            if dfs(k + 1): return True
            used[t] = False
    f[k] = -1; return False
assert dfs(0)
lmap = [MLI[frozenset(f[p] for p in L)] for L in OL]          # own line j -> M line
assert sorted(lmap) == list(range(30))
# own-labelled rectangles and group (as in pairclasses.py)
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
big = [r for r in rects if bin(r[0]).count('1') == 6 and bin(r[1]).count('1') == 9]
assert len(big) == 1000
OLI = {L: j for j, L in enumerate(OL)}
G = []
for a, b, c, d in itertools.product(range(5), repeat=4):
    if (a * d - b * c) % 5 == 0: continue
    for e, g in itertools.product(range(5), repeat=2):
        pp = [5 * ((a * x + b * y + e) % 5) + (c * x + d * y + g) % 5 for x, y in P]
        lp = [OLI[frozenset(pp[p] for p in L)] for L in OL]
        G.append((pp, lp))
def act(gg, r):
    pp, lp = gg; S, C = r
    return (sum(1 << pp[i] for i in range(25) if S >> i & 1), sum(1 << lp[j] for j in range(30) if C >> j & 1))
R0 = big[0]
stab = [gg for gg in G if act(gg, R0) == R0]
reps = []; done = set()
for r in big:
    if r == R0 or r in done: continue
    o = {act(gg, r) for gg in stab}; done |= o
    gs = next(gg for gg in G if act(gg, r) == R0)
    partner = act(gs, R0)                 # the pair {R0, r} seen from r's side
    if partner in done and partner not in o: continue   # swap image of an earlier class: same unordered class
    reps.append(r)
print('isomorphism found; classes written:', len(reps))
def tom(r):
    S, C = r
    return (sum(1 << f[i] for i in range(25) if S >> i & 1), sum(1 << lmap[j] for j in range(30) if C >> j & 1))
def check_rect(pm, lm):   # all-zero and maximal in the M labelling
    zero = all(not (ROWS[i] >> j & 1) for i in range(25) if pm >> i & 1 for j in range(30) if lm >> j & 1)
    rows = sum(1 << i for i in range(25) if all(not (ROWS[i] >> j & 1) for j in range(30) if lm >> j & 1))
    cols = sum(1 << j for j in range(30) if all(not (ROWS[i] >> j & 1) for i in range(25) if pm >> i & 1))
    return zero and rows == pm and cols == lm
casedir, out = sys.argv[1], sys.argv[2]; os.makedirs(out, exist_ok=True)
m0 = tom(R0); assert check_rect(*m0)
lines = []
for k, r in enumerate(reps):
    m = tom(r); assert check_rect(*m)
    ov = bin(m0[0] & m[0]).count('1') * bin(m0[1] & m[1]).count('1')
    lines.append(('pp%02d_ov%d' % (k, ov), m))
for cf in sorted(glob.glob(os.path.join(casedir, '*.case'))):
    base = os.path.basename(cf)[:-5]
    with open(os.path.join(out, base + '.nodes'), 'w', newline='\n') as w:
        w.write(open(cf).read().strip() + '\n')
        for name, m in lines:
            w.write('NODE %s_%s 2 %d %d %d %d\n' % (name, base, m0[0], m0[1], m[0], m[1]))
print('node files:', len(glob.glob(os.path.join(out, '*.nodes'))), '| overlaps:', sorted(int(n.split('ov')[1]) for n, _ in lines))
