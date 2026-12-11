# v4 (2026-12-11): --c2 and --a for the split by the number of largest rectangles (v3 kept as cert14_v3_pre_split.py).
# Exact certificate generator for "no 14-cover with all maximal rectangles of area <= CAP" (L-meta-10025).
# Solves lp14 (min form, class-aware point bound), takes the duals, rounds them to rationals (denominator DEN) and
# repairs the certificate exactly so every inequality holds by construction; verify14.py checks it independently.
#
# Certificate (all rationals): lam[s] >= 0 (s = 0 points, 1 lines); pay[s][i] per shape; charge[tag] per heavy tag
# (tag = counts per shape of the rectangles covering a cell, >= 3 of them); A (area), anc (count of area-CAP shapes);
# base[s], slot (repaired). Inequalities:
#  (P) every profile of side s (multiset cfg of shapes through the line, excess e) and every pattern of heavy cells:
#      lam[s] * score <= base[s] + sum_i cfg_i pay[s][i] + coef * sum charge[tag]   (coef -1 points, +1 lines)
#  (S) every shape i: pay[0][i] * h_i + pay[1][i] * w_i <= slot + A * area_i + anc * [area_i == CAP]
#  (F) 25 base[0] + 30 base[1] + K slot + max(A*amin, A*amax) + max(anc*1, anc*K) < need * (lam[0] + lam[1]).
# Summing (P) over the 25 points and 30 lines of a cover (charges cancel: each heavy cell is in one point and one line)
# and using (S) for the 14 rectangles gives lam0 S0 + lam1 S1 <= LHS of (F) < need (lam0 + lam1), but the frame gives
# S0, S1 >= need: contradiction.
import os, sys, json, time, argparse
from fractions import Fraction as Fr
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lp14
from lp14 import Model, CG, g_row_cls, g_col, ZER, NV

def rat(v, den): return Fr(round(v * den), den)

def side_max(M, opts, side, cfg, e, lam, pay, charge, sgn):
    """max over patterns of lam*score - coef*sum charge - sum cfg pay  (exact)."""
    best_w = {}
    for sub, w in opts:
        u = -sgn * charge.get(sub, Fr(0))          # term moved to the left: -coef*charge
        if w not in best_w or u > best_w[w]: best_w[w] = u
    const = sum(v * pay[i] for i, v in enumerate(cfg))
    best = None
    if side == 0:
        def parts(rem, mx, acc):
            yield acc
            for w in range(min(rem, mx), 1, -1):
                if w in best_w: yield from parts(rem - w, w, acc + (w,))
        for pt in parts(e, e, ()):
            cells = tuple(sorted(list(pt) + [1] * (e - sum(pt))))
            v = lam * g_row_cls(cells) + sum(best_w[w] for w in pt)
            if best is None or v > best: best = v
    else:
        st = {(0, 0): Fr(0)}
        for a0 in range(e + 1):
            for (a, q), val in list(st.items()):
                if a != a0: continue
                for w, u in best_w.items():
                    if a + w <= e:
                        k = (a + w, q + w * w); nv = val + u
                        if k not in st or nv > st[k]: st[k] = nv
        for (a, q), val in st.items():
            v = lam * g_col(e, q + (e - a)) + val
            if best is None or v > best: best = v
    return best - const

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cap', type=int); ap.add_argument('--den', type=int, default=10 ** 6)
    ap.add_argument('--out', required=True); ap.add_argument('--xmin', type=int, default=69); ap.add_argument('--threads', type=int, default=3)
    ap.add_argument('--c2', type=int, default=None); ap.add_argument('--a', type=int, default=None)   # v4: split (exactly a of area cap, others <= c2)
    a = ap.parse_args()   # v3 (2026-12-11): --xmin (the floor as total excess) and --threads (HiGHS) on the command line
    t0 = time.time(); lp14.ROWCLS[0] = True
    M = Model(a.cap, 14, a.xmin, c2=a.c2, alo=a.a if a.a else 1, ahi=a.a if a.a else None); C = CG(M, 'min', threads=a.threads, verbose=False); r = C.run()
    print('LP value %.6f (need %d), columns %d, tags %d  %.1fs' % (r['value'], M.need, len(C.cols), len(C.slots), time.time() - t0), flush=True)
    y = list(C.H.getSolution().row_dual); N = C.N; D = a.den
    lam = [rat(y[C.R_SC[0]], D), rat(y[C.R_SC[1]], D)]
    pay = [[-rat(y[s * N + i + 1], D) for i in range(M.n)] for s in range(2)]
    charge = {h: -rat(y[row], D) for h, row in C.slots.items()}
    charge = {h: v for h, v in charge.items() if v != 0}
    A = -rat(y[C.R_AREA], D); anc = -rat(y[C.R_CAP], D)
    # exact repair: base[s] = max over profiles of side_max; slot = max over shapes
    base = []
    for s in range(2):
        sgn = -1 if s == 0 else 1
        base.append(max(side_max(M, C.opts[s][cfg], s, cfg, e, lam[s], pay[s], charge, sgn) for cfg, e in C.prof[s]))
    slot = max(pay[0][i] * h + pay[1][i] * w - A * (h * w) - anc * (1 if h * w == M.cap else 0) for i, (h, w) in enumerate(M.sh))
    amin, amax = 600 + M.XMIN, 600 + M.XMAX
    lhs = 25 * base[0] + 30 * base[1] + M.K * slot + max(A * amin, A * amax) + max(anc * M.alo, anc * M.ahi)
    rhs = M.need * (lam[0] + lam[1])
    print('exact: lam %s; base %.6f %.6f; slot %.6f; A %s anc %s' % ([float(v) for v in lam], float(base[0]), float(base[1]), float(slot), float(A), float(anc)))
    print('final: LHS %.6f vs need*(lam0+lam1) = %.6f -> %s' % (float(lhs), float(rhs), 'CERTIFICATE OK' if lhs < rhs else 'FAILS'), flush=True)
    S = lambda v: '%d/%d' % (v.numerator, v.denominator)
    cert = {'problem': 'L-meta-10025: no cover of the 600 zeros of the 25x30 AG(2,5) non-incidence matrix by K maximal all-zero '
                       'rectangles with all areas <= cap, alo..ahi of them of area cap and the others of area <= c2 (premises: frame need per side, total excess in [xmin, xmax], '
                       'per-line excess caps; see frame14-maths-L-meta-10025.md)',
            'K': M.K, 'cap': M.cap, 'c2': M.c2, 'alo': M.alo, 'ahi': M.ahi, 'need': M.need, 'xmin': M.XMIN, 'xmax': M.XMAX, 'emax': M.em,
            'shapes': [list(t) for t in M.sh], 'lam': [S(v) for v in lam], 'pay': [[S(v) for v in p] for p in pay],
            'charges': [[list(h), S(v)] for h, v in sorted(charge.items())], 'A': S(A), 'anc': S(anc),
            'base': [S(v) for v in base], 'slot': S(slot), 'lhs': S(lhs), 'rhs': S(rhs), 'lp_value': r['value'],
            'generator': 'search/frame14/cert14.py', 'secs': round(time.time() - t0, 1)}
    json.dump(cert, open(a.out, 'w'), indent=0); print('wrote', a.out, '%.1fs' % (time.time() - t0))

if __name__ == '__main__': main()
