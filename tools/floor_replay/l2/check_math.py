"""L2 part 6 (main session, own code), exact arithmetic: the claims behind the scores used by the first screen and grouping.
1 metric identities and PSD; 2 per-position residual formulas and the gain map, from the definition, on random placements;
3 sigma is the worst case (formula decreasing in sigma) and scores bound every placement; 4 the pair double count
91 + P - M0 - M1 = U + D + sum L with L >= 0 on random label families; 5 the envelope row is non-increasing."""
import json, random
from fractions import Fraction as Fr
from itertools import combinations
from math import comb
random.seed(686)
pts = [(x, y) for x in range(5) for y in range(5)]
lines = [frozenset(p for p in pts if p[1] == (m * p[0] + c) % 5) for m in range(5) for c in range(5)] + [frozenset(p for p in pts if p[0] == c) for c in range(5)]
Z = [[int(p not in l) for l in lines] for p in pts]; assert sum(map(sum, Z)) == 600
cl = [i // 5 for i in range(30)]
G = [[Fr(i == j) - Fr(cl[i] == cl[j], 5) + Fr(1, 2880) for j in range(30)] for i in range(30)]
H = [[Fr(i == j) - Fr(19, 480) for j in range(25)] for i in range(25)]
mul = lambda A, B: [[sum(a * b for a, b in zip(r, c)) for c in zip(*B)] for r in A]
T = lambda A: [list(r) for r in zip(*A)]
assert mul(mul(Z, G), T(Z)) == [[Fr(5 * (i == j)) for j in range(25)] for i in range(25)]
Q = [[Fr(i == j) - Fr(cl[i] == cl[j], 5) + Fr(1, 30) for j in range(30)] for i in range(30)]
assert mul(mul(T(Z), H), Z) == [[5 * x for x in r] for r in Q]
assert mul(Q, Q) == Q and sum(Q[i][i] for i in range(30)) == 25
# PSD: G = (I - B/5) + J/2880, H = (I - J/25) + J/2400, sums of a projection and a positive multiple of J
B = [[Fr(i == j) - Fr(cl[i] == cl[j], 5) for j in range(30)] for i in range(30)]; assert mul(B, B) == B
assert Fr(1, 25) - Fr(19, 480) == Fr(1, 2400)
print('1 identities exact; 25 eigenvalues 5 on each shore, so rank <= 14 leaves residual >= 11 * 5 = 55; G, H PSD')
dom = json.load(open('domain.json')); gains = [Fr(1), Fr(5, 3), Fr(7, 4)]; n = 0
def resid(c, z, M, t):
    d = len(c); mean = Fr(sum(c), d); c = [x + (t - 1) * mean for x in c]
    Mc = [sum(a * b for a, b in zip(r, c)) for r in M]
    return sum(z[i] * M[i][j] * z[j] for i in range(d) for j in range(d) if z[i] and z[j]) - sum(a * b for a, b in zip(z, Mc)) ** 2 / sum(a * b for a, b in zip(c, Mc))
tight = 0
for a in (0, 1):
    rows = random.sample(dom[str(a)], 250)
    for g, e, q, s, *sc in rows:
        i = random.randrange((25, 30)[a]); z = Z[i] if a == 0 else [r[i] for r in Z]; M = G if a == 0 else H
        cells = [j for j in range(len(z)) if z[j]]; random.shuffle(cells); c = list(z)
        for x, j in zip(g, cells): c[j] += x
        if a == 0:
            tot = [sum(c[j] - z[j] for j in range(30) if cl[j] == k) for k in range(6)]; sg = sum(t * t for t in tot); assert sg >= s
            r = Fr(14400 * q - 2880 * sg - 120 * e * e, 14400 + 1200 * e + 2880 * q - 576 * sg + e * e); N2 = Fr(5)
        else: r = Fr(2000 * q - 100 * e * e, 2000 + 200 * e + 480 * q - 19 * e * e); N2 = Fr(25, 6)
        for k, t in enumerate(gains):
            true = resid(c, z, M, t); cap = 1 - r / N2; form = N2 * (1 - cap * (24 + t) ** 2 / (25 * (25 + (t * t - 1) * cap)))
            assert true == form; assert 10 ** 6 * true <= sc[k]; n += 1; tight += sc[k] - 10 ** 6 * true < 1
print('2-3 formula = definition and score >= true residual:', n, 'cases; score attained (within rounding) in', tight)
# 3: numerator of d/dsigma of the point formula is -(2880 den - 576 num) = -(72000 + 6000 e + 125 e^2) * 576 (checked as an identity)
for _ in range(2000):
    e, q, s = random.randrange(87), random.randrange(1119), random.randrange(3000)
    num = 14400 * q - 2880 * s - 120 * e * e; den = 14400 + 1200 * e + 2880 * q - 576 * s + e * e
    assert -2880 * den + 576 * num == -576 * (72000 + 6000 * e + 125 * e * e)
print('3 point formula strictly decreasing in sigma (identity)')
for _ in range(400):
    lab = [(set(random.sample(range(25), random.randint(1, 7))), set(random.sample(range(30), random.randint(1, 8)))) for _ in range(14)]
    S = [[[k for k, (A, C) in enumerate(lab) if p in A and l in C] for l in range(30)] for p in range(25)]
    P = sum(comb(len(c), 2) for r in S for c in r); U = D = 0
    for (A, C), (A2, C2) in combinations(lab, 2):
        x, y = len(A & A2), len(C & C2)
        if x * y: D += (x - 1) * (y - 1)
        else: U += 1
    M = L = 0
    for shore in (S, T(S)):
        for r in shore:
            m = comb(max(map(len, r)), 2); u = len({pr for c in r for pr in combinations(c, 2)}); assert u >= m; M += m; L += u - m
    assert 91 + P - M == U + D + L
print('4 double count exact on 400 random label families')
F = json.load(open('inherited_inputs.json'))['F']; assert all(x >= y for x, y in zip(F, F[1:])); print('5 envelope row non-increasing')
