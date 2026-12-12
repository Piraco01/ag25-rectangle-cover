# Soundness checks of lp14's class-aware row bound g_row_cls: (1) MINSS = brute force over all class assignments;
# (2) on real covers (state/solutions.jsonl, K = 18..30) the true scalar-fit residual of every point <= g_row_cls of its
# actual excess cells, and per side sums >= 5(25 - rank).
import os, sys, json, itertools, random, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import lp14
from lp14 import MINSS, g_row_cls, g_col
random.seed(3); bad = 0; n = 0
for trial in range(400):
    k = random.randint(1, 7); cells = tuple(sorted(random.choice([1, 1, 1, 2, 2, 3, 4, 6]) for _ in range(k)))
    best = None
    for asg in itertools.product(range(6), repeat=k):
        if max(asg.count(d) for d in range(6)) > 4: continue
        v = sum(sum(c for c, a in zip(cells, asg) if a == d) ** 2 for d in range(6)); best = v if best is None else min(best, v)
    n += 1; bad += best != MINSS(cells)
print("1. MINSS vs brute force on %d random cell multisets: %d mismatches" % (n, bad))
src = open(sys.argv[1] + '/covers.py').read(); exec(src[src.index('def frames'):src.index('def resid')])
covs = [json.loads(l) for l in open('D:/pnp/.claude/skills/pequalnp/state/solutions.jsonl')]
n = bad = 0; margin = 1e9; gap = []
for c in covs:
    if c.get('q', 5) != 5 or not (18 <= c['k'] <= 30): continue
    X = np.zeros((25, 30), dtype=int)
    for pm, cols in c['rects']:
        for i in range(25):
            if pm >> i & 1: X[i, cols] += 1
    Z = (X > 0).astype(int)
    if Z.sum() != 600 or not (Z.sum(1) == 24).all(): continue
    Trow, Tcol = frames(Z.astype(float)); n += 1; rank = np.linalg.matrix_rank(X.astype(float)); tot = 0.0
    for p in range(25):
        cells = tuple(sorted(int(v) - 1 for v in X[p][Z[p] > 0] if v >= 2))
        u = Trow(Z[p].astype(float)); w = Trow(X[p].astype(float)); true = u @ u - (u @ w) ** 2 / (w @ w)
        gv = float(g_row_cls(cells)); bad += true > gv + 1e-9; tot += gv; gap.append(gv - true)
    margin = min(margin, tot - 5 * (25 - rank)); bad += tot < 5 * (25 - rank) - 1e-9
print("2. real covers %d: points where true residual > g_row_cls: %d; least margin of the row sum over 5(25-rank): %.2f; least per-point gap %.2e" % (n, bad, margin, min(gap)))
