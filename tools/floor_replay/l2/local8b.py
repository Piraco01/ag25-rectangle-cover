"""L2 part 8b (main session, own code): the local group scores of the Base stage (S254T2, 682-BASE-PROOF §4 and §6
items 3 to 5, the tight-clique capacities of §5), recomputed from the text.
For each shore a, local group g (the kit's union of eligible groups, in its index order; we check that it equals the
union of OUR eligible groups) and exact membership degree k (max g + 1 .. 14), every label item (shape s, signature u)
is scored with the use, stripe, partner, overlap-mass, match, projection, fit (§4 first bound) and point directional
(§4, minimised over every integer z in [x, 4e]) terms and the truncated-intersection terms (§5). Items keep
used <= d <= n - |g| + used, need u_j = f_j when k = j + 1, and need the cheapest k - 1 other labels to fit the deficit
budget 70 (our own min-deficit table). Then the SAVED local prices q (inherited, the certificate under test,
certificates/full-local.json) are applied, the tracked coordinates chosen as in §6 item 5 (product of (1 + target)
at most 65, smallest targets first), and dp8b.exe (ours) finds the best k items with exact total size and tracked
counts. Score(g, k) = DP - charge * binom(k, 2) + constants; group score = max over k of score + tight terms.
Writes local8b_jobs.txt (for dp8b.exe), then, with argument 'collect', reads dp8b.out and writes
our_degrees.json and our_group_scores.json. Usage: python -I local8b.py <kit dir> [collect]   (env LIMITG=n: first n point groups only; TAMPER=q|improve|cap with LIMITG)"""
import sys, json, collections
from fractions import Fraction as Fr
from math import comb, floor, ceil
from itertools import product
from functools import lru_cache
import os
LIMITG = int(os.environ.get('LIMITG', '0')); TAMPER = os.environ.get('TAMPER', '')
kit = sys.argv[1]; COLLECT = len(sys.argv) > 2 and sys.argv[2] == 'collect'
def tkey(k): return tuple(tkey(x) for x in k) if isinstance(k, list) else k
y = collections.Counter({tkey(k): v for k, v in json.load(open('y_S254T2.json'))})
SH = [tuple(s) for s in json.load(open('kit_shapes.json'))]; DS = [54 - h * w for h, w in SH]
dom = json.load(open('domain.json'))
SIG = {tuple(sorted(r[0])): r[3] for r in dom['0']}
SC74 = [{tuple(sorted(r[0])): r[6] for r in dom[str(a)]} for a in (0, 1)]
union = json.load(open(kit + '/domains.json'))['groups']
Q = json.load(open(kit + '/certificates/full-local.json'))
ours_u = json.load(open('our_union.json'))
for a in (0, 1): assert sorted(map(tuple, ours_u[a])) == sorted(tuple(sorted(g)) for g in union[a]), 'group union differs'
T = Fr(7, 4)
def mindef(a):
    """t[k][b] = least total deficit of k labels whose local sizes add to b (only <= 70 kept)"""
    t = [{0: 0}]
    for _ in range(14):
        z = {}
        for (h, w), de in zip(SH, DS):
            d = w if a == 0 else h
            for b, c in t[-1].items():
                if c + de <= 70 and c + de < z.get(b + d, 10 ** 9): z[b + d] = c + de
        t.append(z)
    return t
MD = [mindef(0), mindef(1)]
@lru_cache(None)
def fit_terms(a, g, d, x):
    """(group term ceiling, per-label subtraction floor), thousandths; 682-BASE-PROOF §4 first bound"""
    n, dim, N = (24, 30, Fr(5)) if a == 0 else (20, 25, Fr(25, 6))
    e = sum(g); q = sum(j * j for j in g); b = n + e; A = q + e; rho = Fr(A, b + A)
    w = n - (q - A * rho)                     # n - r0
    alpha = (T * T / 96 - 1) / dim; c2 = ((24 + T) / 120) ** 2; den = 1 + alpha * w
    group = ceil(1000 * (N - c2 * w / den))
    sub = floor(1000 * c2 * (x - (d + x) * rho) ** 2 / (den * den * (d + x))) if d + x else 0
    return group, sub
@lru_cache(None)
def point_improvement(g, d, x):
    """§4 directional improvement, millionths, floor; minimised over all integers z in [x, 4e]"""
    e = sum(g); q = sum(j * j for j in g); s = SIG[g]; b = 24 + e; A = q + e
    D = b + A - Fr(96 + 8 * e + s, 5) + T * T * b * b / 2880
    lam = (24 + T) / 120 * b / D
    cen = (A - Fr(4 * e + s, 5)) / b
    best = None
    for z in range(x, 4 * e + 1):
        gi = lam * (cen * d - x + Fr(z, 5)); v = floor(10 ** 6 * gi * gi / (d + x))
        best = v if best is None or v < best else best
    return best if best is not None else 0
def length_terms(a, s, k, marks):
    v = 0; x = sum(marks); ms = sorted(marks)
    for z in (1, 2, 3):
        v += y[('lower length', a, s, z)] * (-sum(ms[-z:]) if ms else 0)
        v += y[('upper length', a, s, z)] * min(x, (k - 1) * z)
    return v
def cap(j, g, k):
    t = g.count(j)
    if t == 0: return 0
    if k == j + 1 and t > 1: return 0
    return min(t, comb(k, j + 1) - (comb(max(g) + 1, j + 1) if max(g) > j else 0)) + (1 if TAMPER == 'cap' else 0)
jobs = []; meta = []; qi = 0
for a in (0, 1):
    n = (24, 20)[a]
    for idx, gg in enumerate(union[a]):
        if LIMITG and (a == 1 or idx >= LIMITG): break
        g = tuple(sorted(gg)); f = collections.Counter(g); js = sorted(f); ms = max(g, default=0); b = n + sum(g)
        target = [(j + 1) * f[j] for j in js]
        charge = y[('aggregate projection', a)]
        const0 = (fit_terms(a, g, 1, 0)[0] * y[('fit', a)] + SC74[a][g] * y[('scalar', a)]
                  - comb(ms + 1, 2) * (y['pair'] + y['intersection budget']))
        for k in range(ms + 1, 15):
            if b not in MD[a][k]: continue
            items = {}
            for u in product(*(range(f[j] + 1) for j in js)):
                if any(k == j + 1 and v != f[j] for j, v in zip(js, u)): continue
                used = sum(u); x = sum(j * v for j, v in zip(js, u)); hi = max([j for j, v in zip(js, u) if v], default=0)
                marks = [j for j, v in zip(js, u) for _ in range(v)]
                for s, (h, w) in enumerate(SH):
                    d = w if a == 0 else h
                    if not (used <= d <= n - len(g) + used): continue
                    if MD[a][k - 1].get(b - d, 10 ** 9) + DS[s] > 70: continue
                    val = (y[('use', a, s)] - b * y[('stripe', a, s)] - hi * y[('local partners', s)]
                           + (k - 1) * (y[('upper projection', a, s)] - y[('shared projection', a, s)]))
                    if a == 0: val -= x * y[('overlap mass', s)]
                    val += sum((1 - 2 * a) * v * y[('match', s, j)] for j, v in zip(js, u))
                    if y[('fit', a)]: val -= fit_terms(a, g, d, x)[1] * y[('fit', a)]
                    if a == 0 and TAMPER != 'improve': val -= point_improvement(g, d, x) * y[('scalar', 0)]
                    val += length_terms(a, s, k, marks)
                    key = (d, u, DS[s]); items[key] = max(items.get(key, val), val)
            if not items: continue
            q = Q[qi]; qi += 1
            if TAMPER == 'q': q = q[:-1] + [q[-1] + 1]
            assert len(q) == len(js) + 1 and q[-1] >= 0
            order = sorted(range(len(target)), key=lambda j: target[j]); track = []; rad = 1
            for j in order:
                if rad * (1 + target[j]) <= 65: track.append(j); rad *= 1 + target[j]
            best = {}
            for (d, u, de), val in items.items():
                wv = val - de * q[-1] - sum(v * z for v, z in zip(u, q)); t = (d, tuple(u[j] for j in track))
                best[t] = max(best.get(t, wv), wv)
            const = const0 + 70 * q[-1] + sum(v * z for v, z in zip(target, q))
            tight = sum(y[('tight', a, j)] * cap(j, g, k) - y[('tight', 1 - a, j)] * g.count(j) * int(k == j + 1) for j in (1, 2, 3))
            meta.append((a, idx, k, const, tight))
            jobs.append('%d %d %d %d %s %d\n%s' % (b, k, charge, len(track), ' '.join(str(target[j]) for j in track), len(best),
                        ''.join('%d %d %s\n' % (d, wv, ' '.join(map(str, tu))) for (d, tu), wv in best.items())))
assert LIMITG or qi == len(Q), ('saved local prices used', qi, 'of', len(Q))
if not COLLECT:
    with open('local8b_jobs.txt', 'w', newline='\n') as fo: fo.write('%d\n' % len(jobs)); fo.write(''.join(j if j.endswith('\n') else j + '\n' for j in jobs))
    print('jobs', len(jobs), 'saved price vectors used', qi)
else:
    dpv = [int(l) for l in open('dp8b.out')]; assert len(dpv) == len(meta)
    BAD = -(1 << 60); deg = [{}, {}]; gs = [[None] * len(union[0]), [None] * len(union[1])]
    for (a, idx, k, const, tight), v in zip(meta, dpv):
        if v == BAD: continue
        sc = v - y[('aggregate projection', a)] * k * (k - 1) // 2 + const
        deg[a].setdefault(str(idx), {})[str(k)] = sc
        val = sc + tight
        gs[a][idx] = val if gs[a][idx] is None or val > gs[a][idx] else gs[a][idx]
    json.dump(deg, open('our_degrees.json', 'w')); json.dump(gs, open('our_group_scores.json', 'w'))
    print('degree scores', sum(len(v) for v in deg[0].values()), sum(len(v) for v in deg[1].values()))
