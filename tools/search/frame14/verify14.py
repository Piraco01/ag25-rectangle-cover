# Independent exact checker for certs/capC_kK.json (made by cert14.py). Standard library only, no code shared with
# lp14.py / cert14.py. Rebuilds from the board: AG(2,5) lines, all maximal all-zero rectangles (concepts), the frame
# identities (exact), the per-line excess caps, every profile and heavy-cell option, the class-packing minimum, and
# checks every inequality of the certificate in exact rationals.
#
# Claim checked: no K maximal all-zero rectangles with all areas <= cap cover the 600 zeros, GIVEN the area floor
# (total area >= 600 + xmin; for K = 14 xmin = 63 from floors_exact.json (exact rationals, not Lean), and since 2026-12-10
# xmin = 69 from frame14/certs/floor668 (our certificates at area <= 668, which themselves use xmin = 63)) and the scalar-fit
# residual bounds g (frame14-maths-L-meta-10025.md; derivation checked numerically, closed forms below).
import sys, json, itertools, functools
from fractions import Fraction as Fr

def fr(s): p, q = s.split('/'); return Fr(int(p), int(q))
# v3 (2026-12-11, after motoki317's review): the engine must be 'cpp' or 'py', checked before anything else; an unknown
# name used to skip (P) and could still print VALID. Every exit is nonzero unless the certificate is VALID.
ENGINE = sys.argv[2] if len(sys.argv) > 2 else 'cpp'
if len(sys.argv) < 2 or ENGINE not in ('cpp', 'py'):
    print('usage: verify14.py CERT.json [cpp|py] [CORESFILE]; engine %r refused' % ENGINE); print('RESULT: NOT CHECKED'); sys.exit(2)
C = json.load(open(sys.argv[1])); K = C['K']; cap = C['cap']; need = C['need']; xmin = C['xmin']; xmax = C['xmax']
c2 = C.get('c2', cap); alo = C.get('alo', 1); ahi = C.get('ahi', K)   # split: alo..ahi of area cap, the others <= c2
ok = True
def check(cond, msg):
    global ok
    print(('  ok   ' if cond else '  FAIL ') + msg, flush=True); ok = ok and cond

print('1. board')
F5 = range(5); pts = [(x, y) for x in F5 for y in F5]
dirs = [(1, 0), (0, 1), (1, 1), (1, 2), (1, 3), (1, 4)]
lines = []; cls = []
for d, (a, b) in enumerate(dirs):
    for c in F5: lines.append(frozenset(p for p in pts if (b * p[0] - a * p[1]) % 5 == c)); cls.append(d)
zero = [[0 if pts[p] in lines[l] else 1 for l in range(30)] for p in range(25)]
check(sum(map(sum, zero)) == 600 and all(sum(r) == 24 for r in zero) and all(sum(zero[p][l] for p in range(25)) == 20 for l in range(30)),
      '600 zeros, 24 per point, 20 per line')
check(all(sum(zero[p][l] for l in range(30) if cls[l] == d) == 4 for p in range(25) for d in range(6)), 'every point has 4 zero lines in each of the 6 classes')

print('2. frame (exact rationals)')
# rows: centre each class block, extra coordinate = row sum / sqrt(2880): Gram entry = sum_d <c_d(p), c_d(q)> + s_p s_q / 2880
def cen(v): m = Fr(sum(v), len(v)); return [x - m for x in v]
Rv = [sum((cen([zero[p][l] for l in range(30) if cls[l] == d]) for d in range(6)), []) for p in range(25)]
G = [[sum(a * b for a, b in zip(Rv[p], Rv[q])) + Fr(24 * 24, 2880) for q in range(25)] for p in range(25)]
check(all(G[p][q] == (5 if p == q else 0) for p in range(25) for q in range(25)), 'point Gram = 5I -> rank-K residual >= 5(25-K) = %d' % (5 * (25 - K)))
Cv = [cen([zero[p][l] for p in range(25)]) for l in range(30)]
Gc = [[sum(a * b for a, b in zip(Cv[l], Cv[m])) + Fr(400, 2400) for m in range(30)] for l in range(30)]
G2 = [[sum(Gc[i][k] * Gc[k][j] for k in range(30)) for j in range(30)] for i in range(30)]
tr = sum(Gc[i][i] for i in range(30))
check(all(G2[i][j] == 5 * Gc[i][j] for i in range(30) for j in range(30)) and tr == 125,
      'line Gram G: G^2 = 5G, trace 125 -> eigenvalues 5 (x25), 0 (x5) -> rank-K residual >= %d' % (5 * (25 - K)))
check(need == 5 * (25 - K), 'need = %d per side' % need)

print('3. maximal rectangles (all concepts of the zero relation)')
rowmask = [sum(1 << l for l in range(30) if zero[p][l]) for p in range(25)]
FULL = (1 << 30) - 1; intents = {FULL}; todo = [FULL]
while todo:
    L = todo.pop()
    for rm in rowmask:
        J = L & rm
        if J not in intents: intents.add(J); todo.append(J)
shapes_all = {}
for L in intents:
    P = [p for p in range(25) if rowmask[p] & L == L]; w = bin(L).count('1')
    if P and w: shapes_all[(len(P), w)] = shapes_all.get((len(P), w), 0) + 1
print('     maximal rectangles with points and lines: %d' % sum(shapes_all.values()))
check(sum(shapes_all.values()) == 360905, '360,905 maximal rectangles (matches the engine model)')
check(1 <= alo <= ahi <= K and c2 <= cap, 'split: %d..%d rectangles of area %d, the others of area <= %d' % (alo, ahi, cap, c2))
check(all(not (c2 < h * w < cap) for (h, w) in shapes_all), ('no maximal shape has area strictly between %d and %d' % (c2, cap)) if c2 < cap else 'plain cap model')
xfull = ahi * cap + (K - ahi) * c2 - 600
check(xmin <= xmax <= xfull, 'X window [%d, %d] inside [xmin, %d*%d + %d*%d - 600 = %d] (xmax < %d: a floor test, the claim is only for X <= xmax)' % (xmin, xmax, ahi, cap, K - ahi, c2, xfull, xfull))
budget = xfull - xmin   # sum over the non-top rectangles of (c2 - area) <= a*cap + (K-a)*c2 - (600 + xmin) <= budget
want = sorted((h, w) for (h, w) in shapes_all if h * w == cap or c2 - budget <= h * w <= c2)
check(sorted(map(tuple, C['shapes'])) == want, 'deficit budget %d; shapes = area %d plus areas %d..%d = the certificate list (%d)' % (budget, cap, c2 - budget, c2, len(want)))
check(all(h * w < c2 - budget for (h, w) in shapes_all if h * w <= c2 and (h, w) not in want), 'no other shape fits the budget')
check((K - 1) * cap - 600 < xmin, 'a cover by fewer than K such rectangles has X <= %d < %d: impossible by the floor' % ((K - 1) * cap - 600, xmin))

print('4. per-line bounds and excess caps')
def H(n, a, t): return (n * t - a * a) / (n + 2 * a + t)
def grow_plain(E, q): return H(Fr(5), Fr(5 * E, 24), Fr(q) - Fr(19 * E * E, 576))
def gcol(E, q): return H(Fr(25, 6), Fr(5 * E, 24), Fr(q) - Fr(E * E, 25) + Fr(E * E, 2400))
emax = C['emax']
for s, (g, nz) in enumerate(((grow_plain, 24), (gcol, 20))):
    # slope: g(e,e^2) <= 5 always (H < n <= 5), so g/e <= 5/e; check e = 1..E0 exactly where 5/E0 <= slope
    sl = max(g(e, e * e) / e for e in range(1, 60)); E0 = 1
    while Fr(5, E0) > sl: E0 += 1
    sl = max(g(e, e * e) / e for e in range(1, E0 + 1))
    check(Fr(5, E0) <= sl, 'side %d slope %.4f holds for all e (exact to e=%d, beyond g/e <= 5/e)' % (s, float(sl), E0))
    capok = all(g(e, e * e) + sl * (xmax - e) < need for e in range(emax[s] + 1, xmax + 1))
    check(capok, 'side %d: a line with excess > %d forces that side below %d (excess cap valid)' % (s, emax[s], need))

print('5. class-packing minimum (independent method: DP over classes)')
@functools.lru_cache(None)
def minss(cells):   # cells: sorted tuple; place into 6 classes, <= 4 cells each, minimise sum of squared class sums
    @functools.lru_cache(None)
    def go(rem, k):   # rem = multiset (sorted tuple) still to place, k classes left
        if not rem: return 0
        if k == 0 or len(rem) > 4 * k: return None
        best = None
        # choose the subset (as a sub-multiset) that goes into this class, containing rem[0] (canonical)
        cnt = {}
        for c in rem: cnt[c] = cnt.get(c, 0) + 1
        keys = sorted(cnt)
        for pick in itertools.product(*(range(cnt[c] + 1) for c in keys)):
            if sum(pick) == 0 or sum(pick) > 4: continue
            if pick[keys.index(rem[0])] == 0: continue
            left = []
            for c, v in zip(keys, pick): left += [c] * (cnt[c] - v)
            r = go(tuple(sorted(left)), k - 1)
            if r is None: continue
            v = sum(c * v for c, v in zip(keys, pick)) ** 2 + r
            if best is None or v < best: best = v
        return best
    return go(cells, 6)
def grow_cls(cells):
    E = sum(cells); q = sum(c * c for c in cells)
    return H(Fr(5), Fr(5 * E, 24), Fr(q) - Fr(minss(tuple(sorted(cells))), 5) + Fr(E * E, 2880))
check(minss((2,)) == 4 and minss((1,) * 24) == 6 * 16 and minss((1, 1, 1, 1, 1, 1)) == 6, 'minss spot values')

print('6. certificate inequalities')
sh = [tuple(t) for t in C['shapes']]; n = len(sh); lam = [fr(v) for v in C['lam']]
pay = [[fr(v) for v in p] for p in C['pay']]; charge = {tuple(h): fr(v) for h, v in C['charges']}
A = fr(C['A']); anc = fr(C['anc']); base = [fr(v) for v in C['base']]; slot = fr(C['slot'])
check(lam[0] >= 0 and lam[1] >= 0 and lam[0] + lam[1] > 0, 'lam >= 0, not both 0')
cost = [0 if h * w == cap else c2 - h * w for h, w in sh]; topf = [1 if h * w == cap else 0 for h, w in sh]
def width(i, s): return sh[i][1] if s == 0 else sh[i][0]
ZER = (24, 20); worst = [None, None]; nprof = [0, 0]
# ENGINE (set at the top): default 'cpp' = multithreaded C++ (rule: no single-thread heavy steps); 'py' = slow reference path
CORES_DEFAULT = __import__('os').path.join(__import__('os').path.dirname(__import__('os').path.abspath(__file__)), 'chk14.cores')   # live cores file when argv[3] is not given
if ENGINE == 'cpp':   # exact C++ check of (P) (chk14.exe, multithreaded; cores file = argv[3])
    import os, subprocess
    grid_ok = all((v * 10 ** 6).denominator == 1 for v in lam + pay[0] + pay[1] + list(charge.values()))
    check(grid_ok, 'lam, pay and charges on the 1e-6 grid (needed by the C++ path; else use the Python path)')
    if not grid_ok: print('RESULT: CERTIFICATE REJECTED (C++ path)'); sys.exit(1)
    def units(v, d): return int(v * d)
    inp = sys.argv[1] + '.chk.txt'
    with open(inp, 'w') as f:
        f.write('%d %d %d %d %d %d %d %d %d\n' % (K, cap, c2, budget, emax[0], emax[1], n, alo, ahi))
        for h, w in sh: f.write('%d %d\n' % (h, w))
        f.write('%d %d\n' % (units(lam[0], 10 ** 6), units(lam[1], 10 ** 6)))
        for s in range(2): f.write(' '.join(str(units(v, 10 ** 6)) for v in pay[s]) + '\n')
        b6 = [v * 10 ** 6 for v in base]   # v2: exact fractions, no rounding (chk14 v2)
        f.write('%d %d %d %d\n%d\n' % (b6[0].numerator, b6[0].denominator, b6[1].numerator, b6[1].denominator, len(charge)))
        for t, v in charge.items(): f.write('%d ' % units(v, 10 ** 6) + ' '.join(map(str, t)) + '\n')
    exe = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'chk14.exe')
    out = subprocess.run([exe, inp, (sys.argv[3] if len(sys.argv) > 3 else CORES_DEFAULT)], capture_output=True, text=True); print(out.stderr.strip())
    for line in out.stdout.split('\n'):
        if line.startswith('SIDE'):
            v = line.split(); check(v[6] == 'ok', 'side %s: all %s profiles x all %s heavy-cell patterns satisfy (P) exactly (C++; worst LHS - base %s; %s threads)' % (v[1], v[3], v[5], v[8], v[10]))
    check(out.stdout.count('SIDE') == 2 and out.returncode == 0, 'C++ checker ran to the end')
P_CHECKED = [False, False]   # v3: set when side s's (P) was actually checked
if ENGINE == 'cpp':
    P_CHECKED = [('SIDE %d' % s) in out.stdout for s in range(2)] if 'out' in globals() else [False, False]
for s in (range(2) if ENGINE == 'py' else []):
    o = 1 - s; sgn = -1 if s == 0 else 1; top = ZER[s] + emax[s]
    def gen(k, cfg, w, c, m, nt):
        if k == n:
            if w >= ZER[s]: yield tuple(cfg), w - ZER[s]
            return
        v = 0
        while w + v * width(k, s) <= top and c + v * cost[k] <= budget and m + v <= K and nt + v * topf[k] <= ahi:
            yield from gen(k + 1, cfg + [v], w + v * width(k, s), c + v * cost[k], m + v, nt + v * topf[k]); v += 1
    for cfg, e in gen(0, [], 0, 0, 0, 0):
        nprof[s] += 1
        bw = {}   # best value per heavy weight of -sgn*charge (cell covered by m >= 3 rectangles, weight m-1)
        for sub in itertools.product(*(range(v + 1) for v in cfg)):
            m = sum(sub)
            if m < 3 or m - 1 > e or sum(x * width(i, o) for i, x in enumerate(sub)) > ZER[o] + emax[o]: continue
            u = -sgn * charge.get(sub, Fr(0))
            if m - 1 not in bw or u > bw[m - 1]: bw[m - 1] = u
        pays = sum(v * pay[s][i] for i, v in enumerate(cfg)); best = None
        # all multisets of heavy weights (partitions of a <= e into available parts >= 2); the rest are weight-1 cells
        def parts(rem, mx, acc):
            yield acc
            for w in range(min(rem, mx), 1, -1):
                if w in bw: yield from parts(rem - w, w, acc + (w,))
        for pt in parts(e, e, ()):
            if len(pt) + e - sum(pt) > ZER[s]: continue   # a point has 24 zero cells, a line 20
            cells = list(pt) + [1] * (e - sum(pt))
            sc = grow_cls(cells) if s == 0 else gcol(e, sum(c * c for c in cells))
            v = lam[s] * sc + sum(bw[w] for w in pt) - pays
            if best is None or v > best: best = v
        if worst[s] is None or best > worst[s]: worst[s] = best
    P_CHECKED[s] = True
    check(worst[s] <= base[s], 'side %d: all %d profiles x all heavy-cell patterns satisfy (P) (max %.6f <= base %.6f)' % (s, nprof[s], float(worst[s]), float(base[s])))
check(all(pay[0][i] * h + pay[1][i] * w <= slot + A * (h * w) + anc * (1 if h * w == cap else 0) for i, (h, w) in enumerate(sh)), '(S) for all %d shapes' % n)
lhs = 25 * base[0] + 30 * base[1] + K * slot + max(A * (600 + xmin), A * (600 + xmax)) + max(anc * alo, anc * ahi)
rhs = need * (lam[0] + lam[1])
check(lhs < rhs, '(F) %.6f < %.6f' % (float(lhs), float(rhs)))
check(all(P_CHECKED), '(P) was checked on both sides by the %s engine' % ENGINE)
print('RESULT:', 'CERTIFICATE VALID: no %d-cover by maximal rectangles of area <= %d with %s of area %d%s (given the area floor and the g bounds)' % (K, cap, '%d..%d' % (alo, ahi) if alo < ahi else str(alo), cap, (' and the others <= %d' % c2 if c2 < cap else '') + (' and total area <= %d' % (600 + xmax) if xmax < xfull else '')) if ok else 'CERTIFICATE REJECTED')
sys.exit(0 if ok else 1)   # v3: a rejected certificate exits nonzero
