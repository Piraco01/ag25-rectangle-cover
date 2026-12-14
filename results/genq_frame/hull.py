# Concave-envelope form of the floor: best(X) <= L * ghat(X / L), ghat = upper concave envelope of the integer points (e, g_col(e)).
# X_hull = least X with L * ghat(X / L) >= q (q^2 - K): a closed rule in q (valid floor, never above the DP's).
from fractions import Fraction as Fr
import sys; sys.path.insert(0, "."); from floor_q import g_funcs
import math
A = {3: 10, 4: 30, 5: 54, 7: 160}   # biggest rectangle; q = 7: the oval (8 points x 20 lines), ASSUMED largest
out = []
for q in [3, 4, 5, 7]:
    gr, gc = g_funcs(q); L = q * q + q
    E = 6 * q * q; pts = [(e, gc(e)) for e in range(E)]
    hull = []
    for p in pts:  # upper hull (Andrew's monotone chain)
        while len(hull) >= 2 and (hull[-1][0] - hull[-2][0]) * (p[1] - hull[-2][1]) >= (p[0] - hull[-2][0]) * (hull[-1][1] - hull[-2][1]): hull.pop()
        hull.append(p)
    def ghat(x):
        for (e0, v0), (e1, v1) in zip(hull, hull[1:]):
            if e0 <= x <= e1: return v0 + (v1 - v0) * (x - e0) / (e1 - e0)
    dp = {int(l.split()[1]): int(l.split()[2]) for l in open('floors_q%d.txt' % q)}
    diffs = []
    for K, Xdp in dp.items():
        need = Fr(q * (q * q - K)); X = 0
        while L * ghat(Fr(X, L)) < need: X += 1
        diffs.append(Xdp - X)
    Z = q * q * (q * q - 1)
    kfr = next(K for K in sorted(dp) if K * A[q] >= Z + dp[K])
    karea = math.ceil(Z / A[q])
    print('q=%d: hull vertices from e=%d on: %s...; DP minus hull rule over all K: min %d max %d; '
          'k(q) >= %d by area alone, >= %d with the frame' % (q, hull[1][0], [h[0] for h in hull[:5]], min(diffs), max(diffs), karea, kfr))
