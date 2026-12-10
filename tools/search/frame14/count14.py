# Profile counts for the K=14 LP split by the largest area c and the number a of rectangles of that area
# (others <= the next area c2). Counting DP (no listing): state (count, deficit, width). L-meta-10025 step 4.
import sys, os, time
from fractions import Fraction as Fr
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import lp14
K, XMIN, NEED = 14, 69, 55;   # floor 669 (was 63 = floor 663; see frame14/certs/floor668)
ZER = (24, 20)
def slope(g): return max(g(e, e * e) / e for e in range(1, 300))
SL = [slope(lp14.g_row), slope(lp14.g_col)]
def emax(side, X):
    g = (lp14.g_row, lp14.g_col)[side]
    return max(e for e in range(X + 1) if not (g(e, e * e) + SL[side] * (X - e) < NEED))
def count(c, c2, a):
    X = a * c + (K - a) * c2 - 600; bud = X - XMIN
    if bud < 0: return None
    top = [s for s in lp14.ALL if s[0] * s[1] == c]; rest = [s for s in lp14.ALL if c2 - bud <= s[0] * s[1] <= c2]
    em = [emax(0, X), emax(1, X)]; out = []
    for side in range(2):
        W = ZER[side] + em[side]; dp = {(0, 0, 0, 0): 1}   # (count, top count, deficit, width)
        for (h, w) in top + rest:
            wd = w if side == 0 else h; cost = 0 if h * w == c else c2 - h * w; istop = h * w == c; nd = {}
            for (m, t, d, x), v in dp.items():
                k = 0
                while m + k <= K and x + k * wd <= W and d + k * cost <= bud and (not istop or t + k <= a):
                    key = (m + k, t + (k if istop else 0), d + k * cost, x + k * wd); nd[key] = nd.get(key, 0) + v; k += 1
            dp = nd
        out.append(sum(v for (m, t, d, x), v in dp.items() if x >= ZER[side]))
    return X, bud, em, len(top) + len(rest), out
t0 = time.time(); print('cap 48 check (a = all 48s up to 14, others <= 45): see lp14 for the real cap-48 model')
for c, c2 in ((49, 48), (50, 49)):
    print('largest area %d (others <= %d):' % (c, c2))
    tot = [0, 0]
    for a in range(1, 15):
        X, bud, em, ns, out = count(c, c2, a); tot[0] += out[0]; tot[1] += out[1]
        print('  a=%2d  X <= %3d  deficit budget %2d  excess caps %s  shapes %2d  profiles %9d points / %9d lines' % (a, X, bud, em, ns, out[0], out[1]), flush=True)
    print('  total over a: %d / %d' % tuple(tot))
print('%.1fs' % (time.time() - t0))
