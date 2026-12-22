"""L2 part 8c (main session, own code): the Clique stage of the exact-686 kit (joint clique, pair-surplus and mixed-peak
LYM test; PROOF.md "Signed prices and geometric models", 682-BASE-PROOF §5, 683/684-PROOF), recomputed for the 5,930
Base survivors with the SAVED slopes (certificates/clique.json, the certificate under test).
Ours: P, minima, u0, B (our frontier); eligible groups (same rule as base8a.py); degree scores (our_degrees.json from
part 8b); rational scores at 5/3, 7/4 (domain.json); pair values from our catalog; the shape bound; the Hall cut list
and its deficit test (our own tables); the tight-clique profiles (counts with the LYM sum, the peak caps and the
surplus label). The kit's audit.py was read to pin the meaning of each slope name; the code here is ours.
For each histogram: the pair, point and line intercepts (maxima over all items with the saved slopes), the upper
value L, the required value and the margin; compared with the certificate (intercepts, upper, need, margin).
Usage: python -I clique8c.py <kit dir>   (env TAMPER=hall|dup|ell, LIMIT=n, SHARD=k/n)"""
import sys, os, json, collections
from math import comb, isqrt
from fractions import Fraction as Fr
from functools import lru_cache
kit = sys.argv[1]; TAMPER = os.environ.get('TAMPER', ''); LIMIT = int(os.environ.get('LIMIT', '0'))
SHARD = os.environ.get('SHARD', '')  # 'k/n': only certificates at positions = k mod n; merge with clique8c_merge.py
def tkey(k): return tuple(tkey(x) for x in k) if isinstance(k, list) else k
y = collections.Counter({tkey(k): v for k, v in json.load(open('y_S254T2.json'))})
SH = [tuple(s) for s in json.load(open('kit_shapes.json'))]; DS = [54 - h * w for h, w in SH]
F = json.load(open('inherited_inputs.json'))['F']
front = {tuple(h): m for h, m in json.load(open('our_frontier.json'))}
kterm = json.load(open(kit + '/frontier.json'))['terminal']
union = json.load(open(kit + '/domains.json'))['groups']
UIDX = [{tuple(sorted(g)): i for i, g in enumerate(union[a])} for a in (0, 1)]
DEG = json.load(open('our_degrees.json'))
dom = json.load(open('domain.json'))
SC = [{tuple(sorted(r[0])): (r[5], r[6]) for r in dom[str(a)]} for a in (0, 1)]
certs = json.load(open(kit + '/certificates/clique.json'))
UNIT = 10 ** 6
# ---- shape bound and pair values (as in base8a.py, ours)
vals = [y['labels'] + h * w * (y['area'] + y[('stripe', 0, s)] + y[('stripe', 1, s)]) - h * y[('use', 0, s)] - w * y[('use', 1, s)]
        - 13 * y[('pair degree', s)] - (70 - DS[s]) * y[('neighbor deficit', s)] for s, (h, w) in enumerate(SH)]
dp = {0: 0}
for _ in range(14):
    new = {}
    for d, v in zip(DS, vals):
        for e, w in dp.items():
            if d + e <= 70 and (d + e not in new or v + w > new[d + e]): new[d + e] = v + w
    dp = new
SHAPE = dp[70]
I = collections.defaultdict(set)
for l in open('rects.out'):
    x = l.split()
    if x[0] == 'I': v = list(map(int, x[1:])); I[tuple(v[:4])].add((v[4], v[5]))
PV = {}
for s in range(33):
    for t in range(s, 33):
        for a, b in I[SH[s] + SH[t]]:
            p = a * b; u = int(p == 0); d = (a - 1) * (b - 1) if p else 0
            v = (y['all pairs'] + p * y['pair area'] + u * y['lower disjoint'] - (d + u) * y['intersection budget']
                 + a * y[('aggregate projection', 0)] + b * y[('aggregate projection', 1)])
            for k, o in ((s, t), (t, s)):
                v += (y[('pair degree', k)] + DS[o] * y[('neighbor deficit', k)] + p * y[('overlap mass', k)] + (1 + p - d - u) * y[('local partners', k)]
                      + a * (y[('shared projection', 0, k)] - y[('upper projection', 0, k)]) + b * (y[('shared projection', 1, k)] - y[('upper projection', 1, k)]))
                for shore, count, length in ((0, a, b), (1, b, a)):
                    for z in (1, 2, 3):
                        val = count * min(length, z); v += (y[('lower length', shore, k, z)] - y[('upper length', shore, k, z)]) * val
                v += a * SH[o][1] * y[('stripe', 0, k)] + b * SH[o][0] * y[('stripe', 1, k)]
            PV[(p, u, d)] = max(v, PV.get((p, u, d), v))
# ---- Hall cuts: for j, j+1 labels sharing a cell; tables of (sum h, sum w) with least deficit <= 70
@lru_cache(None)
def sums(n):
    """{(sum h, sum w): least deficit} over n labels, deficit <= 70"""
    cur = {(0, 0): 0}
    for _ in range(n):
        nx = {}
        for (h, w), d in cur.items():
            for (x, z), de in zip(SH, DS):
                if d + de <= 70:
                    key = (h + x, w + z); nx[key] = min(nx.get(key, 10 ** 9), d + de)
        cur = nx
    return cur
@lru_cache(None)
def cuts(j):
    """list of (a, b): row extra <= a and column extra <= b cannot occur together (same construction as the kit's list,
    which the slopes index)"""
    T = sums(j + 1); rec = []
    for a in range(j + 1 - 14, 86):
        b = min((h for h, w in T if w <= 24 + j + a), default=104 + j) - 20 - j - 1
        if b < j + 1 - 14: break
        if rec and rec[-1][1] == b: rec.pop()
        rec.append((a, b))
    return [(a, b) for a, b in rec if min(a, b) >= -3]
@lru_cache(None)
def least_def(k, h, w):
    """least total deficit of k labels with sum of heights <= h and sum of widths <= w (our check of each cut)"""
    best = 10 ** 9
    for (hh, ww), d in sums(k).items():
        if hh <= h and ww <= w and d < best: best = d
    return best
@lru_cache(None)
def hall_test(name):
    j, u = map(int, name[4:].split('.'))
    if u == -1:
        assert j == 3 and 2 * least_def(4, 23, 27) - max(DS) > 70
        return j, None
    a, b = cuts(j)[u]
    assert least_def(j + 1, 20 + j + b, 24 + j + a) > 70, ('cut not valid', j, u)
    return j, (a, b)
@lru_cache(None)
def profiles(g, k):
    """tight-cell counts c_j <= f_j with: c_j = 0 if k = j+1 and f_j > 1; c_j <= C(k, j+1) - C(peak+1, j+1) for j < peak;
    sum c_j / C(k, j+1) <= 1 (one antichain). Surplus label ell = largest j with c_j > 0 and (j < peak or f_j > 1)."""
    f = collections.Counter(g); js = sorted(f); peak = max(g, default=0); out = []
    def rec(i, cur, lym):
        if i == len(js):
            ell = max([j for j, c in cur if c and (j < peak or f[j] > 1)], default=0)
            out.append((tuple(cur), ell)); return
        j = js[i]
        for c in range(f[j] + 1):
            if c:
                if k == j + 1 and f[j] > 1: break
                if j < peak and c > comb(k, j + 1) - comb(peak + 1, j + 1): break
                if lym + Fr(c, comb(k, j + 1)) > 1: break
            rec(i + 1, cur + [(j, c)], lym + Fr(c, comb(k, j + 1)) if c else lym)
    rec(0, [], Fr(0))
    return out
def smaller_side(p, d):
    """a = the smaller of the shared point and line counts, from p = ab and d = (a-1)(b-1)"""
    if p == 0: return 0
    z = 1 + p - d; r = isqrt(z * z - 4 * p); assert r * r == z * z - 4 * p
    return (z - r) // 2 + (1 if TAMPER == 'dup' else 0)
# ---- eligible groups (our rule, as in base8a.py)
Z = [SC[a][()] for a in (0, 1)]
INC = [[[SC[a][(j,)][k] - Z[a][k] for j in range(1, 14)] for k in (0, 1)] for a in (0, 1)]
OPTS = []
for a in (0, 1):
    o = []
    for g, (s0, s1) in SC[a].items():
        c = collections.Counter(g)
        o.append((g, c, tuple(Z[a][k] + sum(n * INC[a][k][j - 1] for j, n in c.items()) - (s0, s1)[k] for k in (0, 1)), sum(comb(j + 1, 2) for j in g[:-1])))
    OPTS.append(o)
def eligible(H, minima, u0, a):
    room = [(25, 30)[a] * Z[a][k] + sum(x * v for x, v in zip(H, INC[a][k])) - 55000000 for k in (0, 1)]
    poss = [(g, c, v) for g, f, c, v in OPTS[a] if c[0] <= room[0] and c[1] <= room[1] and all(n <= H[j - 1] for j, n in f.items())]
    ratio = [max([Fr(0)] + [Fr(v, c[k]) for g, c, v in poss if len(g) > 1]) for k in (0, 1)]
    goal = u0 + minima[1 - a] - 91
    return [g for g, c, v in poss if all((room[k] - c[k]) * ratio[k].numerator >= (goal - v) * ratio[k].denominator for k in (0, 1))]
res = []; diff = collections.Counter()
todo = certs[:LIMIT] if LIMIT else certs
if SHARD: kk_, nn_ = map(int, SHARD.split('/')); todo = todo[kk_::nn_]
for cert in todo:
    i = cert['index']; H = tuple(kterm[i]['H']); minima = front[H]
    P = sum(comb(j + 1, 2) * n for j, n in enumerate(H, 1)); u0 = next(u for u, z in enumerate(F) if z <= P)
    B = 91 + P - u0 - sum(minima)
    s = cert['slopes']; c = s['joint']; bud = y['intersection budget']
    assert all(type(x) is int and (n == 'p' or n.startswith('H') or x >= 0) for n, x in s.items())
    assert all(w <= s['duplicate'] for n, w in s.items() if n.startswith('select'))
    T = sum(H[::2])
    need = UNIT * (14 * y['labels'] + 91 * y['all pairs'] + P * y['pair area'] + 55000000 * y[('scalar', 0)] + 55000 * y[('fit', 1)] - SHAPE)
    hall = [(*hall_test(n), w) for n, w in s.items() if n.startswith('hall') and w]
    if TAMPER == 'hall' and hall: hall = hall[1:]
    pair = max(UNIT * (z + bud * (u + d)) - s['p'] * t + s['-U'] * u - c * (u + d) + s['duplicate'] * smaller_side(t, d)
               for (t, u, d), z in PV.items() if d <= B and t <= P)
    L = 91 * pair + P * s['p'] - s['-U'] * u0 + c * (91 + P)
    L += sum(n * comb(j + 1, 2) * s['select%d' % j] for j, n in enumerate(H, 1) if n)
    L += sum((H[j - 1] + int(ab is None)) * w for j, ab, w in hall)
    L -= s['dirty'] * {22: 21, 24: 18}.get(T, 13)
    inter = [pair]
    for a, N in ((0, 25), (1, 30)):
        fa, fb = s['-F%da' % a], s['-F%db' % a]; mp = s['-M%d' % a]
        Hs = {j: s['H%d.%d' % (a, j)] for j, n in enumerate(H, 1) if n}
        L += sum(Hs[j] * H[j - 1] for j in Hs) - 55000000 * (fa + fb) - mp * minima[a]
        best = None
        for g in eligible(H, minima, u0, a):
            m = comb(max(g, default=0) + 1, 2)
            base = (bud * UNIT - c + mp) * m - sum(Hs[j] for j in g)
            if a == 1 and any(j % 2 for j in g): base += s['dirty']
            if g: base -= m * s['select%d' % max(g)]
            base += fa * SC[a][g][0] + fb * SC[a][g][1]
            for kk, zsc in DEG[a].get(str(UIDX[a][g]), {}).items():
                k = int(kk)
                loss = g.count(k - 1) * s.get('tight%d.%d' % (1 - a, k - 1), 0)
                for j, ab, w in hall:
                    if ab is None: loss += w * int(g == (3,))
                    elif sum(g) - k + 1 <= ab[a]: loss += w * g.count(j)
                for terms, ell in profiles(g, k):
                    if TAMPER == 'ell': ell = 0
                    if ell > B: continue
                    reward = sum(x * s['tight%d.%d' % (a, j)] for j, x in terms if x)
                    v = base + zsc * UNIT + reward - loss - c * ell
                    best = v if best is None or v > best else best
        inter.append(best); L += N * best
    margin = need - L
    res.append((i, margin))
    diff['intercepts'] += inter != cert['intercepts']; diff['upper'] += L != cert['upper']
    diff['need'] += need != cert['need']; diff['margin'] += margin != cert['margin']
if SHARD:
    json.dump(dict(res=res, diff=diff), open('clique8c_shard_%s.json' % SHARD.replace('/', 'of'), 'w')); sys.exit(0)
out = 'clique8c.out' if not TAMPER else 'clique8c_tamper_%s.out' % TAMPER
with open(out, 'w', newline='\n') as f:
    for i, m in res: f.write('%d %d\n' % (i, m))
km = {c['index']: c['margin'] for c in certs}
oe = {i for i, m in res if m > 0}; ke = {i for i, m in res if km[i] > 0}
print('histograms', len(res), 'excluded ours', len(oe), 'kit', len(ke), 'left ours', len(res) - len(oe), 'kit', len(res) - len(ke))
print('excluded by us only', len(oe - ke), 'by the kit only', len(ke - oe), 'margins different', sum(m != km[i] for i, m in res))
print('differences from the certificate:', dict(diff))
if oe: print('smallest positive margin (margin, index)', min((m, i) for i, m in res if m > 0))
