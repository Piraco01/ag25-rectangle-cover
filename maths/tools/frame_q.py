# Residual frame for AG(2,q), general q (Piraco01 with Claude, 2026-12-12). The frame and the scalar-fit bound are
# michaelreaton's residual-frame method (charge certificate); this script derives its constants for any q and checks:
#  (1) the general formulas give the q = 5 constants in maths/frame14-maths-L-meta-10025.md;
#  (2) on the real boards (q = 4, 5): row Gram = qI; column Gram eigenvalues q (q^2 of them) and 0; scalar-fit inner
#      products a and |Phi e|^2 as stated, on random excess vectors, in exact rationals.
import sys, random, itertools
from fractions import Fraction as Fr
def board(q):
    # AG(2,q) for prime q: points (x,y), lines y = m x + b (m in F_q) and x = c
    P = [(x, y) for x in range(q) for y in range(q)]
    L = [frozenset(i for i, (x, y) in enumerate(P) if (y - m * x - b) % q == 0) for m in range(q) for b in range(q)]
    L += [frozenset(i for i, (x, y) in enumerate(P) if x == c) for c in range(q)]
    cls = [m for m in range(q) for b in range(q)] + [q] * q
    return P, L, cls
def gf4board():
    # AG(2,4) over GF(4) = {0,1,w,w^2} as 0..3 with xor addition and log multiplication
    add = lambda a, b: a ^ b
    lg = {1: 0, 2: 1, 3: 2}; ex = [1, 2, 3]
    mul = lambda a, b: 0 if a == 0 or b == 0 else ex[(lg[a] + lg[b]) % 3]
    P = [(x, y) for x in range(4) for y in range(4)]
    L = [frozenset(i for i, (x, y) in enumerate(P) if y == add(mul(m, x), b)) for m in range(4) for b in range(4)]
    L += [frozenset(i for i, (x, y) in enumerate(P) if x == c) for c in range(4)]
    cls = [m for m in range(4) for b in range(4)] + [4] * 4
    return P, L, cls
def consts(q):
    q = Fr(q); c_row = q * (q * q - 1) ** 2; c_col = (q * q - q) ** 2 * (q + 1)
    return dict(c_row=c_row, c_col=c_col, n_row=q, n_col=q * q / (q + 1), a_coef=q / (q * q - 1),
                t_row_E2=Fr(1) / (q * (q + 1)) - Fr(1) / c_row, t_col_F2=Fr(1) / (q * q) - Fr(1) / c_col, need=lambda K: q * (q * q - K))
c5 = consts(5)
assert c5['c_row'] == 2880 and c5['c_col'] == 2400 and c5['n_col'] == Fr(25, 6) and c5['a_coef'] == Fr(5, 24)
assert c5['t_row_E2'] == Fr(19, 576) and c5['t_col_F2'] == Fr(19, 480) and c5['need'](14) == 55
print('q = 5 constants reproduced: 2880, 2400, 25/6, 5/24, 19/576, 19/480, need(14) = 55')
def rowvec(q, L, cls, zrow):   # zrow: dict line -> value (cell values of one point's row)
    v = []
    for d in range(q + 1):
        ls = [j for j in range(len(L)) if cls[j] == d]; s = sum(Fr(zrow.get(j, 0)) for j in ls)
        v += [Fr(zrow.get(j, 0)) - s / q for j in ls]
    v.append(sum(Fr(x) for x in zrow.values()) / 1)   # scaled below by 1/sqrt(c): keep the square separately
    return v
def ip_row(q, u, w, c):   # inner product in the row frame; last coordinate is the raw sum, weight 1/c
    return sum(a * b for a, b in zip(u[:-1], w[:-1])) + u[-1] * w[-1] / c
for name, (P, L, cls), q in [('q=5', board(5), 5), ('q=4', gf4board(), 4)]:
    k = consts(q); nP, nL = len(P), len(L)
    inc = [[1 if p in L[j] else 0 for j in range(nL)] for p in range(nP)]
    rows = [rowvec(q, L, cls, {j: 1 - inc[p][j] for j in range(nL)}) for p in range(nP)]
    G = [[ip_row(q, rows[p], rows[r], k['c_row']) for r in range(nP)] for p in range(nP)]
    assert all(G[p][r] == (q if p == r else 0) for p in range(nP) for r in range(nP)), name
    # columns: centre over points, append raw sum with weight 1/c_col
    cols = []
    for j in range(nL):
        z = [Fr(1 - inc[p][j]) for p in range(nP)]; s = sum(z); cols.append([x - s / nP for x in z] + [s])
    ipc = lambda u, w: sum(a * b for a, b in zip(u[:-1], w[:-1])) + u[-1] * w[-1] / k['c_col']
    for j in range(nL): assert ipc(cols[j], cols[j]) == k['n_col']
    # Gram eigenvalues: G = (q/(q+1))... check G^2 = q G (so eigenvalues are 0 and q) and trace = q * q^2
    Gc = [[ipc(cols[i], cols[j]) for j in range(nL)] for i in range(nL)]
    G2 = [[sum(Gc[i][m] * Gc[m][j] for m in range(nL)) for j in range(nL)] for i in range(nL)]
    assert all(G2[i][j] == q * Gc[i][j] for i in range(nL) for j in range(nL)) and sum(Gc[i][i] for i in range(nL)) == q * nP, name
    # scalar-fit pieces on random excess vectors
    rnd = random.Random(7)
    for _ in range(200):
        p = rnd.randrange(nP); zl = [j for j in range(nL) if not inc[p][j]]
        e = {j: rnd.choice([0, 0, 1, 2, 3]) for j in zl}; E = sum(e.values()); Q = sum(x * x for x in e.values())
        ve = rowvec(q, L, cls, e); a = ip_row(q, rows[p], ve, k['c_row']); t = ip_row(q, ve, ve, k['c_row'])
        sd = [sum(e.get(j, 0) for j in range(nL) if cls[j] == d) for d in range(q + 1)]; m = sum(x * x for x in sd)
        assert a == k['a_coef'] * E and t == Q - Fr(m) / q + Fr(E * E) / k['c_row'] and t <= Q - k['t_row_E2'] * E * E
        j = rnd.randrange(nL); zp = [r for r in range(nP) if not inc[r][j]]
        f = {r: rnd.choice([0, 0, 1, 2, 3]) for r in zp}; F = sum(f.values()); Q = sum(x * x for x in f.values())
        fv = [Fr(f.get(r, 0)) for r in range(nP)]; s = sum(fv); vf = [x - s / nP for x in fv] + [s]
        assert ipc(cols[j], vf) == k['a_coef'] * F and ipc(vf, vf) == Q - k['t_col_F2'] * F * F
    print('%s: row Gram = %dI; column Gram^2 = %d Gram, trace %d (eigenvalues %d x%d and 0); a, t checked on 200 rows and 200 columns' % (name, q, q, q * nP, q, nP))
print('need per side: q(q^2 - K): q = 5, K = 14 -> %s; q = 4, K = 10 -> %s' % (c5['need'](14), consts(4)['need'](10)))
