# floor_q.py: the residual-frame total-area floor for K rectangles on the AG(2, q) board, for any q, in exact rationals.
# Method: michaelreaton's residual frame (rank <= K leaves residual >= q (q^2 - K) on each side) with the per-line
# scalar-fit bounds g_row(E, Q), g_col(F, Q) (constants for general q: bundle maths/frame14 "General q", frame_q.py).
# g is increasing in Q and Q <= e^2 (sum of squared cell excesses <= (sum)^2), so a side with total excess X can supply
# at most  max { sum_lines g(e_l, e_l^2) : e_l >= 0 integers, sum e_l = X, one e_l per line }  (a knapsack, exact DP).
# Floor: the least X for which BOTH sides can reach the need; total area >= q^2 (q^2 - 1) + X.
# usage: python floor_q.py q [Kmin Kmax]
import sys
from fractions import Fraction as Fr

def g_funcs(q):
    q = Fr(q)
    c_row = q * (q * q - 1) ** 2
    c_col = (q * q - q) ** 2 * (q + 1)
    a_c = q / (q * q - 1)
    def H(n, a, t):  # scalar fit residual bound (n t - a^2) / (n + 2 a + t)
        den = n + 2 * a + t
        return (n * t - a * a) / den if den > 0 else Fr(0)
    def g_row(E):  # Q = E^2; t <= Q - E^2/(q (q+1)) + E^2 / c_row
        E = Fr(E); Q = E * E
        return max(Fr(0), H(q, a_c * E, Q - E * E / (q * (q + 1)) + E * E / c_row))
    def g_col(F):  # t = Q - F^2/q^2 + F^2/c_col exactly; n = q^2/(q+1)
        F = Fr(F); Q = F * F
        return max(Fr(0), H(q * q / (q + 1), a_c * F, Q - F * F / (q * q) + F * F / c_col))
    return g_row, g_col

def best_side(g, nlines, Xmax):
    # best[x] = max sum of g over nlines lines with total excess x (exact DP, unbounded per line up to Xmax)
    NEG = None
    best = [Fr(0)] + [NEG] * Xmax           # 0 lines used
    vals = [g(e) for e in range(Xmax + 1)]
    for _ in range(nlines):
        nb = list(best)
        for x in range(Xmax + 1):
            if best[x] is None: continue
            for e in range(1, Xmax - x + 1):
                v = best[x] + vals[e]
                if nb[x + e] is None or v > nb[x + e]: nb[x + e] = v
        best = nb
    return best

def floors(q, Ks):
    Z = q * q * (q * q - 1)
    g_row, g_col = g_funcs(q)
    Xmax = 2 * q * q * q  # enough room
    br = best_side(g_row, q * q, Xmax)
    bc = best_side(g_col, q * q + q, Xmax)
    out = {}
    for K in Ks:
        need = Fr(q * (q * q - K))
        X = next((x for x in range(Xmax + 1) if br[x] is not None and bc[x] is not None and br[x] >= need and bc[x] >= need), None)
        out[K] = (Z + X if X is not None else None, X)
    return out

if __name__ == '__main__':
    q = int(sys.argv[1])
    Kmin = int(sys.argv[2]) if len(sys.argv) > 2 else q
    Kmax = int(sys.argv[3]) if len(sys.argv) > 3 else q * q - 1
    for K, (fl, X) in floors(q, range(Kmin, Kmax + 1)).items():
        print(q, K, X, fl)
