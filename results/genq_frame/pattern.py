# Pattern test: is the knapsack optimum always the "even spread" (every line gets floor or ceil of X / lines)?
# If yes, floor(q, K) has a closed form: the least X with  (L - r) g(b) + r g(b + 1) >= q (q^2 - K)  on both sides,
# b = X div L, r = X mod L  (L = q^2 rows, q^2 + q columns).
import sys
from fractions import Fraction as Fr
sys.path.insert(0, '.')
from floor_q import g_funcs
def even(g, L, X):
    b, r = divmod(X, L); return (L - r) * g(b) + r * g(b + 1)
res = {}
allok = True
for q in [3, 4, 5, 7]:
    gr, gc = g_funcs(q)
    dp = {int(l.split()[1]): int(l.split()[2]) for l in open('floors_q%d.txt' % q)}
    for K, Xdp in sorted(dp.items()):
        need = Fr(q * (q * q - K))
        X = 0
        while not (even(gr, q * q, X) >= need and even(gc, q * q + q, X) >= need): X += 1
        side = 'col' if even(gc, q * q + q, X - 1) < need else 'row'
        if X != Xdp: allok = False
        res[(q, K)] = (Xdp, X, side)
    # concavity of g_col(e) on integers e >= 1 (what makes the even spread optimal), and the best ratio g/e
    gcs = [gc(e) for e in range(0, 4 * q * q)]
    conc_from = next(e for e in range(1, len(gcs) - 2) if all(gcs[i + 1] - gcs[i] <= gcs[i] - gcs[i - 1] for i in range(e, len(gcs) - 1)))
    best = max(range(1, 4 * q * q), key=lambda e: gcs[e] / e)
    print('q=%d: g_col concave from e=%d; best ratio g_col(e)/e at e=%d (%s = %.4f)' % (q, conc_from, best, gcs[best] / best, float(gcs[best] / best)))
print('even spread equals the DP everywhere:', allok)
mism = [(k, v) for k, v in res.items() if v[0] != v[1]]
print('mismatches:', mism[:20])
print('binding side:', {q: sorted(set(v[2] for k, v in res.items() if k[0] == q)) for q in [3, 4, 5, 7]})
