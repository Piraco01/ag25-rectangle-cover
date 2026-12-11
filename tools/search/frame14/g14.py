# Frame constants for L-meta-10025 (25 points x 30 lines, 6 directions), K = 14, in michaelreaton's (e, q) form.
# Row p (a point, 24 zeros): u = T z_p, |u|^2 = 5, a = 5E/24, t = sum_d [q_d - s_d^2/5] + E^2/2880 (q_d, s_d = sum of
# squared / plain excesses in parallel class d). Since sum_d s_d^2 >= E^2/6:  t <= q - 19E^2/576.
# Column l (a line, 20 zeros): n = 25/6, a = 5F/24, t = q - F^2/25 + F^2/2400 = q - 19F^2/480 (exact).
# Residual <= H(n,a,t) = (n t - a^2)/(n + 2a + t), increasing in t (derivative (n+a)^2 / den^2), so with t's upper bound:
#   g_row(E,q) = (2880 q - 120 E^2) / (2880 + 240 E + 576 q - 19 E^2)
#   g_col(F,q) = (12000 q - 600 F^2) / (12000 + 1200 F + 2880 q - 114 F^2)
import sys, itertools, random
from fractions import Fraction as Fr
sys.path.insert(0, sys.argv[1]); exec(open(sys.argv[1] + '/frame.py').read().split('G=U@U.T')[0])
import numpy as np
def H(n, a, t): return (n * t - a * a) / (n + 2 * a + t)
def g_row(E, q): return Fr(2880 * q - 120 * E * E, 2880 + 240 * E + 576 * q - 19 * E * E)
def g_col(F, q): return Fr(12000 * q - 600 * F * F, 12000 + 1200 * F + 2880 * q - 114 * F * F)
# 1. closed forms: g equals H at the t bound (exact), and the true residual (float) is <= g, on random integer excesses
random.seed(5); worst = 0
for trial in range(3000):
    p = random.randrange(25); zc = [l for l in range(30) if Z[p, l]]; e = np.zeros(30)
    for l in random.sample(zc, random.randint(1, 12)): e[l] = random.randint(1, 13)
    E = int(e.sum()); q = int((e * e).sum())
    assert H(Fr(5), Fr(5 * E, 24), Fr(q) - Fr(19 * E * E, 576)) == g_row(E, q)
    u = Trow(Z[p].astype(float)); w = Trow(Z[p] + e); true = u @ u - (u @ w) ** 2 / (w @ w)
    assert true <= float(g_row(E, q)) + 1e-9; worst = max(worst, true - float(g_row(E, q)))
    l = random.randrange(30); zr = [x for x in range(25) if Z[x, l]]; f = np.zeros(25)
    for x in random.sample(zr, random.randint(1, 12)): f[x] = random.randint(1, 13)
    F = int(f.sum()); q = int((f * f).sum())
    assert H(Fr(25, 6), Fr(5 * F, 24), Fr(q) - Fr(19 * F * F, 480)) == g_col(F, q)
    v = Tcol(Z[:, l].astype(float)); w = Tcol(Z[:, l] + f); true = v @ v - (v @ w) ** 2 / (w @ w)
    assert true <= float(g_col(F, q)) + 1e-9
print("1. g_row/g_col exact = H at the t bound; true residual <= g on 3000 random rows + columns (max gap %.2e)" % worst)
# 2. edge checks: uniform excess 1 on all zeros of a line = the line scaled -> residual 0
print("2. g_row(24,24) =", g_row(24, 24), " g_col(20,20) =", g_col(20, 20))
# 3. linear bounds g(e,e^2) <= s*e (michaelreaton's 0.806e analog), cells <= 13 (K-1)
for name, g in (("row", g_row), ("col", g_col)):
    s = max(g(e, e * e) / e for e in range(1, 14)); print("3. %s: max g(e,e^2)/e over e=1..13 = %.4f at e=%d" % (name, s, max(range(1, 14), key=lambda e: g(e, e * e) / e)))
