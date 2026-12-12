# Profile LP for "no 14-cover of the 600 zeros of the 25x30 AG(2,5) non-incidence matrix by maximal all-zero
# rectangles of area <= CAP" (L-meta-10025, cap-48 branches). Our own version of michaelreaton's residual-frame LP
# (toolkit/rescert.py), with our frame constants (frame14-maths-L-meta-10025.md):
#   side 0 = points (25 rows, 24 zeros each): a shape (h points, w lines) has width w, members h; bound g_row(E, q)
#   side 1 = lines (30 columns, 20 zeros each): width h, members w; bound g_col(F, q)
#   frame: rank <= K -> squared residual >= 5(25-K) on EACH side (55 for K = 14).
# LP variables: shape counts x_i (sum K, area in [600+XMIN, 600+XMAX], >= 1 of area CAP); per side, "pattern" columns
# y = number of points/lines with a given profile (multiset of shapes through it -> excess e) and heavy cells (cells
# covered >= 3 times, tagged by the multiset of shapes covering them; the rest of the excess sits in cells covered
# twice). Incidences: sum cfg_i y = members_i x_i per side. Heavy cells matched: #(row cells with tag h) = #(col cells).
# Objective "sum": max rows+cols score (need 110). "min": max t, rows score >= t, cols score >= t (need 55).
# Patterns are generated (column generation); pricing = small knapsack over (heavy excess used, sum of squares).
# Floating point: exploration only. A value below the need is then turned into an exact certificate (next step).
import os, sys, itertools, functools, json, time, argparse
from fractions import Fraction as Fr
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'pylib_highs'))
import numpy as np
import highspy as hi

def g_row(E, q): return Fr(2880 * q - 120 * E * E, 2880 + 240 * E + 576 * q - 19 * E * E)
def g_col(F, q): return Fr(12000 * q - 600 * F * F, 12000 + 1200 * F + 2880 * q - 114 * F * F)
ZER = (24, 20); NV = (25, 30); SCORE = (g_row, g_col)
# v3 row bound with the classes: a point's 24 zeros are 4 lines in each of the 6 parallel classes; t = q - sum_d s_d^2/5
# + E^2/2880 exactly, and sum_d s_d^2 >= MINSS(cells) = least sum of squared class totals over all ways to put the
# excess cells (one weight per cell) into 6 classes with <= 4 cells each. H increasing in t -> valid upper bound.
@functools.lru_cache(None)
def MINSS(cells):
    cells = sorted(cells, reverse=True)
    @functools.lru_cache(None)
    def go(i, bins):
        if i == len(cells): return sum(b * b for b, c in bins)
        best = None; tried = set()
        for j, (b, c) in enumerate(bins):
            if c < 4 and (b, c) not in tried:
                tried.add((b, c)); nb = list(bins); nb[j] = (b + cells[i], c + 1)
                v = go(i + 1, tuple(sorted(nb)))
                if best is None or v < best: best = v
        return best
    return go(0, tuple([(0, 0)] * 6))
@functools.lru_cache(None)
def g_row_cls(cells):
    E = sum(cells); q = sum(w * w for w in cells)
    if E == 0: return Fr(0)
    t = Fr(q) - Fr(MINSS(tuple(sorted(cells))), 5) + Fr(E * E, 2880); a = Fr(5 * E, 24)
    return (5 * t - a * a) / (5 + 2 * a + t)
ROWCLS = [False]
def score_cells(side, e, tags):
    if side == 0 and ROWCLS[0]:
        ws = [sum(h) - 1 for h in tags]; return g_row_cls(tuple(sorted(ws + [1] * (e - sum(ws)))))
    return None
# maximal-rectangle shapes (points x lines) of the board (from state/full_rects.bin, caps14.py)
ALL = [(6, 9), (5, 10), (10, 5), (7, 7), (4, 12), (6, 8), (8, 6), (3, 15), (5, 9), (9, 5), (4, 11), (11, 4), (3, 14),
       (6, 7), (7, 6), (5, 8), (8, 5), (10, 4), (13, 3), (2, 19), (4, 9), (6, 6), (9, 4), (12, 3), (5, 7), (7, 5),
       (8, 4), (16, 2), (10, 3), (15, 2), (1, 24), (5, 4), (20, 1)]

class Model:
    def __init__(s, cap, K=14, xmin=63, xmax=None, emax=None, shapes=None, c2=None, alo=1, ahi=None):
        # split (v4): alo..ahi rectangles of area cap, the others of area <= c2 (c2 = cap: the plain cap model)
        s.K = K; s.need = 5 * (25 - K); s.cap = cap; s.XMIN = xmin; s.c2 = cap if c2 is None else c2
        s.alo = alo; s.ahi = K if ahi is None else ahi
        xfull = s.ahi * cap + (K - s.ahi) * s.c2 - 600   # largest excess the split allows
        s.XMAX = xfull if xmax is None else min(xmax, xfull); s.budget = xfull - xmin   # deficit from c2 (floor test: the window shrinks, the budget does not)
        s.sh = shapes if shapes is not None else [t for t in ALL if t[0] * t[1] == cap or s.c2 - s.budget <= t[0] * t[1] <= s.c2]
        s.sh = sorted(s.sh, key=lambda t: (-t[0] * t[1], t)); s.n = len(s.sh)
        s.cost = [0 if h * w == cap else s.c2 - h * w for h, w in s.sh]; s.top = [1 if h * w == cap else 0 for h, w in s.sh]
        s.em = list(emax) if emax else [s.emax_lin(0), s.emax_lin(1)]
    def emax_lin(s, side):   # one line with excess e: g(e,e^2) + slope*(X-e) < need -> impossible (linear route)
        g = SCORE[side]; sl = max(g(e, e * e) / e for e in range(1, 300)); X = s.XMAX
        return max(e for e in range(X + 1) if not (g(e, e * e) + sl * (X - e) < s.need))
    def width(s, i, side): return s.sh[i][1] if side == 0 else s.sh[i][0]
    def members(s, i, side): return s.sh[i][0] if side == 0 else s.sh[i][1]
    def profiles(s, side):
        out = []; top = ZER[side] + s.em[side]
        def go(cfg, w, cost, cnt, nt):
            k = len(cfg)
            if k == s.n:
                if w >= ZER[side]: out.append((tuple(cfg), w - ZER[side]))
                return
            wk = s.width(k, side); v = 0
            while w + v * wk <= top and cost + v * s.cost[k] <= s.budget and cnt + v <= s.K and nt + v * s.top[k] <= s.ahi:
                go(cfg + [v], w + v * wk, cost + v * s.cost[k], cnt + v, nt + v * s.top[k]); v += 1
        go([], 0, 0, 0, 0); return out

class CG:
    def __init__(s, M, mode, threads=1, verbose=True, minm=3):
        s.minm = minm; s.M = M; s.mode = mode; s.v = verbose; s.t0 = time.time()
        s.prof = [M.profiles(0), M.profiles(1)]
        n = M.n; s.N = N = n + 1
        s.R_SUMX, s.R_AREA, s.R_CAP = 2 * N, 2 * N + 1, 2 * N + 2; s.R_SC = [2 * N + 3, 2 * N + 4]; s.nrows = 2 * N + 5
        s.slots = {}; s.scs = []; s.cols = []; s.seen = set(); s.nslack = 0; s.colidx = []
        H = s.H = hi.Highs(); H.setOptionValue('output_flag', False); H.setOptionValue('threads', threads)
        lo = np.zeros(s.nrows); up = np.zeros(s.nrows)
        lo[0] = up[0] = NV[0]; lo[N] = up[N] = NV[1]; lo[s.R_SUMX] = up[s.R_SUMX] = M.K
        lo[s.R_AREA] = 600 + M.XMIN; up[s.R_AREA] = 600 + M.XMAX; lo[s.R_CAP] = M.alo; up[s.R_CAP] = M.ahi
        for r in s.R_SC:   # sum mode: free rows; min mode: score_side - t >= 0
            lo[r] = -hi.kHighsInf if mode == 'sum' else 0; up[r] = hi.kHighsInf
        H.addRows(s.nrows, lo, up, 0, np.zeros(s.nrows + 1, dtype=np.int32), np.array([], dtype=np.int32), np.array([], dtype=float))
        for i in range(n):
            h, w = M.sh[i]; nz = [i + 1, N + i + 1, s.R_SUMX, s.R_AREA]; c = [-M.members(i, 0), -M.members(i, 1), 1, h * w]
            if h * w == M.cap: nz.append(s.R_CAP); c.append(1)
            H.addCol(0, 0, M.K, len(nz), np.array(nz, dtype=np.int32), np.array(c, dtype=float))
        s.ncol0 = n
        if mode == 'min':   # t: maximize t (cost -1), rows score - t >= 0
            H.addCol(-1, -hi.kHighsInf, hi.kHighsInf, 2, np.array(s.R_SC, dtype=np.int32), np.array([-1., -1.])); s.ncol0 += 1
        # heavy tag options per profile: sub-multisets with >= 3 members fitting one opposite line
        s.opts = [dict(), dict()]
        for side in range(2):
            o = 1 - side; lim = ZER[o] + M.em[o]
            for cfg, e in s.prof[side]:
                L = []
                if e >= s.minm - 1:
                    for sub in itertools.product(*(range(v + 1) for v in cfg)):
                        m = sum(sub)
                        if s.minm <= m <= e + 1 and sum(x * M.width(i, o) for i, x in enumerate(sub)) <= lim: L.append((sub, m - 1))
                s.opts[side][cfg] = L
        for side in range(2):
            for cfg, e in s.prof[side]:
                if s.minm == 3 or e == 0: s.add(side, cfg, e, e, ())
                else:
                    tot, sq, items = s.price(side, cfg, e, [0.0] * s.nrows)
                    if items is not None: s.add(side, cfg, e, sq, items)
        if s.v: print('cap %d K %d XMAX %d budget %d emax %s shapes %d profiles %s tag options %d  %.1fs' % (M.cap, M.K, M.XMAX, M.budget, M.em, n,
              [len(p) for p in s.prof], sum(len(L) for d in s.opts for L in d.values()), time.time() - s.t0), flush=True)
    def obj_w(s, side): return 1.0 if s.mode == 'sum' else 0.0
    def add(s, side, cfg, e, sq, tags):
        key = (side, cfg, sq, tuple(sorted(tags)))
        if key in s.seen: return False
        s.seen.add(key); ent = {}
        for h in tags: ent[h] = ent.get(h, 0) + 1
        for h in ent:
            if h not in s.slots:
                s.slots[h] = s.nrows; s.nrows += 1
                s.H.addRow(0, 0, 0, np.array([], dtype=np.int32), np.array([], dtype=float))
                if s.minm == 2:
                    for sg in (1.0, -1.0):
                        s.H.addCol(1000.0, 0, hi.kHighsInf, 1, np.array([s.slots[h]], dtype=np.int32), np.array([sg])); s.nslack += 1
        sc = score_cells(side, e, tags)
        if sc is None: sc = SCORE[side](e, sq)
        N = s.N
        nz = [side * N, s.R_SC[side]]; c = [1, float(sc)]
        for i, v in enumerate(cfg):
            if v: nz.append(side * N + i + 1); c.append(v)
        for h, k in ent.items(): nz.append(s.slots[h]); c.append(k if side else -k)
        s.colidx.append(s.ncol0 + len(s.cols) + s.nslack)
        s.H.addCol(-s.obj_w(side) * float(sc), 0, hi.kHighsInf, len(nz), np.array(nz, dtype=np.int32), np.array(c, dtype=float))
        s.cols.append((side, cfg, e, sq, ent)); s.scs.append(float(sc)); return True
    def price(s, side, cfg, e, y):
        # max over patterns of beta*g(e, sq) + sum_tags coef_h * y_h  (coef -1 side 0, +1 side 1; unseen tag: y = 0)
        beta = s.obj_w(side) + y[s.R_SC[side]]; sgn = 1 if side else -1
        best_w = {}
        for sub, w in s.opts[side][cfg]:
            r = s.slots.get(sub); u = sgn * y[r] if r is not None and r < len(y) else 0.0
            if w not in best_w or u > best_w[w][0]: best_w[w] = (u, sub)
        if side == 0 and ROWCLS[0]:
            best = None
            def parts(rem, mx, acc):
                yield acc
                for w in range(min(rem, mx), 1, -1):
                    if w in best_w: yield from parts(rem - w, w, acc + (w,))
            for pt in parts(e, e, ()):
                val = sum(best_w[w][0] for w in pt); cells = tuple(sorted(list(pt) + [1] * (e - sum(pt))))
                tot = beta * float(g_row_cls(cells)) + val
                if best is None or tot > best[0]: best = (tot, sum(w * w for w in cells), tuple(best_w[w][1] for w in pt))
            return best
        # unbounded knapsack over (used weight, sq): value = sum of u
        st = {(0, 0): (0.0, ())}
        for wu in range(e + 1):
            for (a, q), (val, items) in list(st.items()):
                if a != wu: continue
                for w, (u, sub) in best_w.items():
                    if a + w <= e:
                        k = (a + w, q + w * w); nv = val + u
                        if k not in st or nv > st[k][0] + 1e-12: st[k] = (nv, items + (sub,))
        bestv = None
        for (a, q), (val, items) in st.items():
            if s.minm == 2 and a != e: continue
            sq = q + (e - a); tot = beta * float(SCORE[side](e, sq)) + val
            if bestv is None or tot > bestv[0]: bestv = (tot, sq, items)
        if bestv is None: return (-1e18, None, None)
        return bestv
    def run(s, maxit=500, tol=1e-7):
        H = s.H
        for it in range(maxit):
            H.run(); st = H.getModelStatus()
            if st != hi.HighsModelStatus.kOptimal: print('status', st); return None
            val = -H.getInfo().objective_function_value; sol = H.getSolution(); y = list(sol.row_dual)
            N = s.N; added = 0; worst = 0.0
            for side in range(2):
                for cfg, e in s.prof[side]:
                    tot, sq, items = s.price(side, cfg, e, y)
                    if items is None: continue
                    const = y[side * N] + sum(v * y[side * N + i + 1] for i, v in enumerate(cfg))
                    rc = -tot - const          # reduced cost c_j - a_j.y of the best pattern (min form)
                    if rc < -tol:
                        worst = min(worst, rc)
                        if s.add(side, cfg, e, sq, items): added += 1
            if s.v: print('it %d value %.4f columns %d tags %d added %d most negative rc %.2e  %.1fs' % (it, val, len(s.cols), len(s.slots), added, worst, time.time() - s.t0), flush=True)
            if added == 0: break
        s.value = val
        # self-check: HiGHS column duals = c - A^T y for the generated columns (sign convention)
        cd = sol.col_dual; bad = 0
        for j, (side, cfg, e, sq, ent) in enumerate(s.cols[:200]):
            sc = s.scs[j]; N = s.N
            r = -s.obj_w(side) * sc - (y[side * N] + sc * y[s.R_SC[side]] + sum(v * y[side * N + i + 1] for i, v in enumerate(cfg))
                                     + sum((k if side else -k) * y[s.slots[h]] for h, k in ent.items()))
            if abs(r - cd[s.colidx[j]]) > 1e-6: bad += 1
        x = list(sol.col_value[:s.M.n]); cv = sol.col_value
        slack = sum(cv[j] for j in range(len(cv)) if j not in set(s.colidx) and j >= s.ncol0)
        return {'mode': s.mode, 'value': round(val, 4), 'need': 2 * s.M.need if s.mode == 'sum' else s.M.need,
                'columns': len(s.cols), 'tags': len(s.slots), 'dual_sign_check_bad': bad, 'slack_left': round(slack, 6), 'minm': s.minm,
                'x': {'%dx%d' % s.M.sh[i]: round(v, 3) for i, v in enumerate(x) if v > 1e-6}, 'secs': round(time.time() - s.t0, 1)}

if __name__ == '__main__':
    ap = argparse.ArgumentParser(); ap.add_argument('cap', type=int); ap.add_argument('--mode', default='min', choices=['min', 'sum'])
    ap.add_argument('--K', type=int, default=14); ap.add_argument('--xmin', type=int, default=63)
    ap.add_argument('--rowcls', action='store_true'); ap.add_argument('--threads', type=int, default=1); ap.add_argument('--pairs', action='store_true')
    a = ap.parse_args(); M = Model(a.cap, a.K, a.xmin); ROWCLS[0] = a.rowcls
    print(json.dumps(CG(M, a.mode, a.threads, minm=2 if a.pairs else 3).run()))
