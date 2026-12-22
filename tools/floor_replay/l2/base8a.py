"""L2 part 8a (main session, own code): the Base price stage (S254T2) of the exact-686 kit, recomputed.
Ours: P, u0, b from our frontier and the kit envelope row F; the eligible local groups per histogram (from our scores in
domain.json, rule of 682-BASE-PROOF 2 / PROOF "Grouping"); the shape bound (14-step knapsack at total deficit 70); the
pair types from OUR catalog (rects.out); the features; the affine upper bounds with the SAVED slopes; the required value.
Inherited (data, flagged): the 442 S254T2 coefficients y, the per-group local scores (certificates/group-scores.json,
part 8b will recompute them), the saved slopes (certificates/dir-seed-S254T2-e-cases.json, the certificate under test).
Writes base8a.out: margin per histogram, then a comparison with the kit's base.json and cases.json.
Usage: python -I base8a.py <kit dir>   (env OURS=1: use our_group_scores.json from part 8b, writes base8b.out; env TAMPER=pair|score|slope with LIMIT=n: tamper tests on the first n)"""
import sys, json, collections
from math import comb
kit = sys.argv[1]
import os
TAMPER = os.environ.get('TAMPER', ''); LIMIT = int(os.environ.get('LIMIT', '0'))
def ceil_div(a, b): return -((-a) // b)
# ---- inherited data
Y = json.load(open('y_S254T2.json'))  # list of [key, value]; written by extract_y.py
def tkey(k): return tuple(tkey(x) for x in k) if isinstance(k, list) else k
y = collections.Counter({tkey(k): v for k, v in Y})
assert len(y) == 442
SH = [tuple(s) for s in json.load(open('kit_shapes.json'))]  # kit shape order (data), 33 shapes
ds = [54 - h * w for h, w in SH]
kdom = json.load(open(kit + '/domains.json')); kscore = json.load(open(kit + '/certificates/group-scores.json'))
if os.environ.get('OURS'): kscore = json.load(open('our_group_scores.json'))  # part 8b: our own local scores
GS = [{tuple(sorted(g)): kscore[a][i] for i, g in enumerate(kdom['groups'][a])} for a in (0, 1)]
if os.environ.get('TAMPER') == 'score': GS[0] = {g: (v + 1 if v is not None else v) for g, v in GS[0].items()}
cases = json.load(open(kit + '/certificates/dir-seed-S254T2-e-cases.json'))
F = json.load(open('inherited_inputs.json'))['F']
# ---- ours
front = json.load(open('our_frontier.json'))
dom = json.load(open('domain.json'))
SC = [{tuple(sorted(r[0])): (r[5], r[6]) for r in dom[str(a)]} for a in (0, 1)]  # scores at 5/3, 7/4 (millionths)
I = collections.defaultdict(set)
for l in open('rects.out'):
    x = l.split()
    if x[0] == 'I': v = list(map(int, x[1:])); I[tuple(v[:4])].add((v[4], v[5]))
CUTS = (1, 2, 3)
# shape bound: value of one label of shape s, then best 14 labels at total deficit exactly 70
vals = []
for s, (h, w) in enumerate(SH):
    vals.append(y['labels'] + h * w * (y['area'] + y[('stripe', 0, s)] + y[('stripe', 1, s)]) - h * y[('use', 0, s)]
                - w * y[('use', 1, s)] - 13 * y[('pair degree', s)] - (70 - ds[s]) * y[('neighbor deficit', s)])
NEG = None
dp = {0: 0}
for _ in range(14):
    new = {}
    for d, v in zip(ds, vals):
        for e, w in dp.items():
            if d + e <= 70 and (d + e not in new or v + w > new[d + e]): new[d + e] = v + w
    dp = new
hmax = dp[70]
# pair types: for every unordered shape pair (both endpoints counted, also on the diagonal) and catalog (a, b)
best = {}
for s in range(33):
    for t in range(s, 33):
        for a, b in I[SH[s] + SH[t]]:
            p = a * b; u = int(p == 0); d = (a - 1) * (b - 1) if p else 0
            v = (y['all pairs'] + p * y['pair area'] + u * y['lower disjoint'] - (d + u) * y['intersection budget']
                 + a * y[('aggregate projection', 0)] + b * y[('aggregate projection', 1)])
            for k, o in ((s, t), (t, s)):
                v += (y[('pair degree', k)] + ds[o] * y[('neighbor deficit', k)] + p * y[('overlap mass', k)]
                      + (1 + p - d - u) * y[('local partners', k)]
                      + a * (y[('shared projection', 0, k)] - y[('upper projection', 0, k)])
                      + b * (y[('shared projection', 1, k)] - y[('upper projection', 1, k)]))
                for shore, count, length in ((0, a, b), (1, b, a)):
                    for z in CUTS:
                        val = count * min(length, z)
                        v += y[('lower length', shore, k, z)] * val - y[('upper length', shore, k, z)] * val
                v += a * SH[o][1] * y[('stripe', 0, k)] + b * SH[o][0] * y[('stripe', 1, k)]
            key = (p, u, d); best[key] = max(v, best.get(key, v))
if TAMPER == 'pair': best.pop(max(best, key=best.get))
def majorant(rows, values, totals, n, nsigned, prices, MULT=1000):
    assert len(prices) == len(totals) and all(type(x) is int for x in prices) and all(x >= 0 for x in prices[nsigned:])
    inter = max(v * MULT - sum(x * p for x, p in zip(row, prices)) for row, v in zip(rows, values))
    return ceil_div(n * inter + sum(p * t for p, t in zip(prices, totals)), MULT)
# local domain bookkeeping per shore
Z = [SC[a][()] for a in (0, 1)]
INC = [[[SC[a][(j,)][k] - Z[a][k] for j in range(1, 14)] for k in (0, 1)] for a in (0, 1)]
OPTS = []
for a in (0, 1):
    o = []
    for g, (s0, s1) in SC[a].items():
        c = Counter = collections.Counter(g)
        cost = tuple(Z[a][k] + sum(n * INC[a][k][j - 1] for j, n in c.items()) - (s0, s1)[k] for k in (0, 1))
        gain = sum(comb(j + 1, 2) for j in g[:-1])
        assert len(g) < 2 or min(cost) > 0
        o.append((g, c, cost, gain))
    OPTS.append(o)
def eligible(H, minima, u0, a):
    room = [(25, 30)[a] * Z[a][k] + sum(x * v for x, v in zip(H, INC[a][k])) - 55000000 for k in (0, 1)]
    poss = [(g, c, v) for g, f, c, v in OPTS[a] if c[0] <= room[0] and c[1] <= room[1] and all(n <= H[j - 1] for j, n in f.items())]
    from fractions import Fraction as Fr
    ratio = [max([Fr(0)] + [Fr(v, c[k]) for g, c, v in poss if len(g) > 1]) for k in (0, 1)]
    goal = u0 + minima[1 - a] - 91
    return [g for g, c, v in poss if all((room[k] - c[k]) * ratio[k].numerator >= (goal - v) * ratio[k].denominator for k in (0, 1))]
def feature(a, g, kinds):
    m = comb(max(g, default=0) + 1, 2)
    return [g.count(j) for j in kinds] + [m, -m, -SC[a][g][0], -SC[a][g][1]]
out = []; diff = collections.Counter(); UNION = [set(), set()]
kterm = json.load(open(kit + '/frontier.json'))['terminal']
kidx = {tuple(r['H']): i for i, r in enumerate(kterm)}
for H, minima in (front[:LIMIT] if LIMIT else front):
    H = tuple(H); i = kidx[H]; cert = cases[str(i)]; pr = json.loads(json.dumps(cert['prices']))
    if TAMPER == 'slope': pr[2][0] += 1000
    P = sum(comb(j + 1, 2) * n for j, n in enumerate(H, 1)); u0 = next(u for u, z in enumerate(F) if z <= P)
    b = 91 + P - sum(minima); B = b - u0
    opts = [((p, u + d, -u), w) for (p, u, d), w in best.items() if p <= P and d <= B]
    pm = majorant([r for r, w in opts], [w for r, w in opts], [P, b, -u0], 91, 1, pr[0])
    bounds = [hmax, pm]
    kinds = tuple(j for j, n in enumerate(H, 1) if n)
    for a in (0, 1):
        el = eligible(H, minima, u0, a); UNION[a].update(el)
        assert all(g in GS[a] for g in el), 'eligible group outside the kit union'
        gl = [g for g in el if GS[a].get(g) is not None]
        rows = [feature(a, g, kinds) for g in gl]
        ts = [H[j - 1] for j in kinds] + [91 + P - u0 - minima[1 - a], -minima[a], -55000000, -55000000]
        bounds.append(majorant(rows, [GS[a][g] for g in gl], ts, (25, 30)[a], len(kinds), pr[a + 1]))
    lb = (14 * y['labels'] + 686 * y['area'] - (91 + P - u0) * y['pair'] + 91 * y['all pairs'] + P * y['pair area']
          + u0 * y['lower disjoint'] - (91 + P) * y['intersection budget']
          + sum(55000 * y[('fit', a)] + 55000000 * y[('scalar', a)] for a in (0, 1)))
    margin = lb - sum(bounds)
    out.append((i, margin))
    diff['required'] += lb != cert['required']
    for k in range(4): diff['upper %d' % k] += bounds[k] != cert['uppers'][k]
print('eligible union ours', [len(u) for u in UNION], 'kit', [len(g) for g in GS], 'same sets', [UNION[a] == set(GS[a]) for a in (0, 1)])
if not LIMIT and not TAMPER: json.dump([sorted(map(list, u)) for u in UNION], open('our_union.json', 'w'))
kb = {r['index']: r['margin'] for r in json.load(open(kit + '/certificates/base.json'))}
if LIMIT: kb = {i: kb[i] for i, m in out}
ours_excl = {i for i, m in out if m > 0}; kit_excl = {i for i, m in kb.items() if m > 0}
with open(('base8b.out' if os.environ.get('OURS') else 'base8a.out') if not TAMPER else 'base8a_tamper_%s.out' % TAMPER, 'w', newline='\n') as f:
    for i, m in sorted(out): f.write('%d %d\n' % (i, m))
print('histograms', len(out), 'excluded (margin > 0) ours', len(ours_excl), 'kit', len(kit_excl), 'left ours', len(out) - len(ours_excl))
print('excluded by us only', len(ours_excl - kit_excl), 'by kit only', len(kit_excl - ours_excl), 'margins different', sum(m != kb[i] for i, m in out))
print('components different from the saved certificate:', dict(diff))
print('smallest positive margin ours', min((m, i) for i, m in out if m > 0))
