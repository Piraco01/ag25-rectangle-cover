# Node LP (v1, 2026-12-10): the frame LP of lp14.py at an engine node, where some rectangles are already FIXED.
# Changes from the whole-case LP (each is a constraint every real cover through this node satisfies, so the LP stays a
# relaxation and a value below the need still proves "no cover through this node"):
#  * one convexity row PER point / PER line (the whole-case LP has one per side: "25 points" / "30 lines");
#  * a point/line v may only take a profile cfg that contains the shapes of the fixed rectangles through v (cfg >= F_v),
#    whose free part covers its still-bare zeros (width(cfg) - width(F_v) >= u_v), and uses <= L free rectangles;
#  * shape counts x_i >= the fixed counts; the a-range / area range / K as in lp14.Model.
# Scores, heavy-cell tags and pricing are lp14's (class-aware rows). The per-cfg pricing value does not depend on v, so
# it is computed once per cfg and then compared with each allowed v's own convexity dual.
# Floating point; exploration only (an exact certificate for a node is a later step, as for cap 48).
import os, sys, json, time, itertools, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lp14
from lp14 import hi, np, ZER, NV, SCORE, score_cells

class NodeLP:
    def __init__(s, M, fixed, minm=3, verbose=False):
        """M: lp14.Model (shapes, K, cap, c2, alo..ahi, XMIN); fixed: list of (points, lines) of the fixed rectangles."""
        s.M = M; s.minm = minm; s.mode = 'min'; s.v = verbose; s.t0 = time.time(); n = M.n
        s.status = None
        idx = {sh: i for i, sh in enumerate(M.sh)}
        s.F = [[[0] * n for _ in range(NV[0])], [[0] * n for _ in range(NV[1])]]
        cov = [[set() for _ in range(NV[0])], [set() for _ in range(NV[1])]]
        s.fixcnt = [0] * n
        for pts, lns in fixed:
            sh = (len(pts), len(lns))
            if sh not in idx: s.status = 'fixed shape %dx%d outside the case (deficit budget)' % sh; return
            i = idx[sh]; s.fixcnt[i] += 1
            for p in pts: s.F[0][p][i] += 1; cov[0][p].update(lns)
            for l in lns: s.F[1][l][i] += 1; cov[1][l].update(pts)
        s.L = M.K - len(fixed)
        if s.L < 0: s.status = 'more fixed rectangles than K'; return
        s.u = [[ZER[0] - len(cov[0][p]) for p in range(NV[0])], [ZER[1] - len(cov[1][l]) for l in range(NV[1])]]
        s.prof = [M.profiles(0), M.profiles(1)]
        # allowed (side, v) for each profile
        s.allowed = [[], []]
        for side in range(2):
            Fw = [sum(f * M.width(i, side) for i, f in enumerate(s.F[side][v])) for v in range(NV[side])]
            Fc = [sum(s.F[side][v]) for v in range(NV[side])]
            for cfg, e in s.prof[side]:
                W = e + ZER[side]; m = sum(cfg); A = []
                for v in range(NV[side]):
                    Fv = s.F[side][v]
                    if all(c >= f for c, f in zip(cfg, Fv)) and W - Fw[v] >= s.u[side][v] and m - Fc[v] <= s.L: A.append(v)
                s.allowed[side].append(A)
            if any(not any(v in A for A in s.allowed[side]) for v in range(NV[side])):
                s.status = 'infeasible: some %s has no allowed profile' % ('point', 'line')[side]; return
        # rows: inc side0 [0,n), inc side1 [n,2n), conv side0 [2n,2n+25), conv side1 [2n+25,2n+55), then the rest
        s.N = n; s.R_INC = [0, n]; s.R_CONV = [2 * n, 2 * n + NV[0]]; b = 2 * n + NV[0] + NV[1]
        s.R_SUMX, s.R_AREA, s.R_CAP = b, b + 1, b + 2; s.R_SC = [b + 3, b + 4]; s.nrows = b + 5
        s.slots = {}; s.cols = []; s.seen = set(); s.nslack = 0
        H = s.H = hi.Highs(); H.setOptionValue('output_flag', False); H.setOptionValue('threads', 1)
        lo = np.zeros(s.nrows); up = np.zeros(s.nrows)
        for side in range(2):
            for v in range(NV[side]): lo[s.R_CONV[side] + v] = up[s.R_CONV[side] + v] = 1
        lo[s.R_SUMX] = up[s.R_SUMX] = M.K
        lo[s.R_AREA] = 600 + M.XMIN; up[s.R_AREA] = 600 + M.XMAX; lo[s.R_CAP] = M.alo; up[s.R_CAP] = M.ahi
        for r in s.R_SC: lo[r] = 0; up[r] = hi.kHighsInf
        H.addRows(s.nrows, lo, up, 0, np.zeros(s.nrows + 1, dtype=np.int32), np.array([], dtype=np.int32), np.array([], dtype=float))
        for i in range(n):
            h, w = M.sh[i]; nz = [s.R_INC[0] + i, s.R_INC[1] + i, s.R_SUMX, s.R_AREA]; c = [-M.members(i, 0), -M.members(i, 1), 1, h * w]
            if h * w == M.cap: nz.append(s.R_CAP); c.append(1)
            H.addCol(0, s.fixcnt[i], M.K, len(nz), np.array(nz, dtype=np.int32), np.array(c, dtype=float))
        H.addCol(-1, -hi.kHighsInf, hi.kHighsInf, 2, np.array(s.R_SC, dtype=np.int32), np.array([-1., -1.]))
        s.ncol0 = n + 1
        # heavy-tag options per profile (as lp14.CG)
        s.opts = [dict(), dict()]
        for side in range(2):
            o = 1 - side; lim = ZER[o] + M.em[o]
            for cfg, e in s.prof[side]:
                Lst = []
                if e >= s.minm - 1:
                    for sub in itertools.product(*(range(v + 1) for v in cfg)):
                        m = sum(sub)
                        if s.minm <= m <= e + 1 and sum(x * M.width(i, o) for i, x in enumerate(sub)) <= lim: Lst.append((sub, m - 1))
                s.opts[side][cfg] = Lst
        for side in range(2):
            for j, (cfg, e) in enumerate(s.prof[side]):
                for v in s.allowed[side][j]: s.add(side, v, cfg, e, e, ())
    def obj_w(s, side): return 0.0
    price = lp14.CG.price   # same pricing (uses opts, slots, R_SC, M, minm, obj_w)
    def add(s, side, v, cfg, e, sq, tags):
        key = (side, v, cfg, sq, tuple(sorted(tags)))
        if key in s.seen: return False
        s.seen.add(key); ent = collections.Counter(tags)
        for h in ent:
            if h not in s.slots:
                s.slots[h] = s.nrows; s.nrows += 1
                s.H.addRow(0, 0, 0, np.array([], dtype=np.int32), np.array([], dtype=float))
        sc = score_cells(side, e, tags)
        if sc is None: sc = SCORE[side](e, sq)
        nz = [s.R_CONV[side] + v, s.R_SC[side]]; c = [1, float(sc)]
        for i, x in enumerate(cfg):
            if x: nz.append(s.R_INC[side] + i); c.append(x)
        for h, k in ent.items(): nz.append(s.slots[h]); c.append(k if side else -k)
        s.H.addCol(0, 0, hi.kHighsInf, len(nz), np.array(nz, dtype=np.int32), np.array(c, dtype=float))
        s.cols.append((side, v, cfg, e, sq, dict(ent))); return True
    def run(s, maxit=300, tol=1e-7, stop_below=None):
        """Returns the LP value (max t), -inf if infeasible. stop_below: stop early once an upper bound shows value < it."""
        if s.status: return {'value': float('-inf'), 'status': s.status, 'secs': round(time.time() - s.t0, 2)}
        H = s.H; val = None; it = 0
        for it in range(maxit):
            H.run(); st = H.getModelStatus()
            if st == hi.HighsModelStatus.kInfeasible: return {'value': float('-inf'), 'status': 'LP infeasible', 'rounds': it, 'secs': round(time.time() - s.t0, 2)}
            if st != hi.HighsModelStatus.kOptimal: return {'value': None, 'status': str(st), 'rounds': it}
            val = -H.getInfo().objective_function_value; y = list(H.getSolution().row_dual); added = 0; worst = 0.0
            for side in range(2):
                for j, (cfg, e) in enumerate(s.prof[side]):
                    A = s.allowed[side][j]
                    if not A: continue
                    tot, sq, items = s.price(side, cfg, e, y)
                    if items is None: continue
                    cinc = sum(x * y[s.R_INC[side] + i] for i, x in enumerate(cfg))
                    for v in A:
                        rc = -tot - (y[s.R_CONV[side] + v] + cinc)
                        if rc < -tol:
                            worst = min(worst, rc)
                            if s.add(side, v, cfg, e, sq, items): added += 1
            if s.v: print('  it %d value %.4f cols %d tags %d added %d rc %.2e %.1fs' % (it, val, len(s.cols), len(s.slots), added, worst, time.time() - s.t0), flush=True)
            if added == 0: break
        return {'value': round(val, 6), 'status': 'optimal', 'rounds': it + 1, 'columns': len(s.cols), 'tags': len(s.slots),
                'secs': round(time.time() - s.t0, 2)}
