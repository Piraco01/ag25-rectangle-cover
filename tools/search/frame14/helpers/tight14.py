# Exploration of tightenings for lp14 (cap 48): (a) DP per-line excess caps; (b) heavy tags must fit with an opposite
# profile in one cover (union count <= K, union deficit <= budget, opposite excess >= m-1).
import sys, json, itertools
from fractions import Fraction as Fr
import os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import lp14
from lp14 import Model, CG, SCORE, ZER, NV
def emax_dp(M, side):
    g = SCORE[side]; X = M.XMAX; nl = NV[side]
    s = [float(g(e, e * e)) for e in range(X + 1)]
    best = [0.0] * (X + 1)            # best over j lines with total <= x
    for j in range(nl - 1):
        best = [max(best[x - e] + s[e] for e in range(x + 1)) for x in range(X + 1)]
    return max(e for e in range(X + 1) if s[e] + best[X - e] >= M.need - 1e-9)
M = Model(48); print("linear caps", M.em, " DP caps", [emax_dp(M, 0), emax_dp(M, 1)], flush=True)
class CG2(CG):
    def __init__(s, M, mode, joint):
        s.joint = joint; super().__init__(M, mode, verbose=False)
        if joint:
            P = [dict(), dict()]
            for side in range(2):
                for cfg, e in s.prof[side]: P[side].setdefault(cfg, e)
            drop = 0
            for side in range(2):
                o = 1 - side
                for cfg, L in s.opts[side].items():
                    keep = []
                    for sub, w in L:
                        ok = False
                        for oc, oe in P[o].items():
                            if oe >= w and all(a <= b for a, b in zip(sub, oc)):
                                uni = [a + b - c for a, b, c in zip(cfg, oc, sub)]
                                if sum(uni) <= M.K and sum(u * c for u, c in zip(uni, M.cost)) <= M.budget: ok = True; break
                        if ok: keep.append((sub, w))
                        else: drop += 1
                    s.opts[side][cfg] = keep
            print("joint check dropped %d tag options" % drop, flush=True)
for em in ("lin", "dp"):
    for joint in (False, True):
        M = Model(48, emax=None if em == "lin" else [emax_dp(Model(48), 0), emax_dp(Model(48), 1)])
        for mode in ("min", "sum"):
            r = CG2(M, mode, joint).run()
            print("caps %s %s joint=%s mode %s: value %.4f (need %d) profiles %s" % (em, M.em, joint, mode, r['value'], r['need'], [len(M.profiles(0)), len(M.profiles(1))]), flush=True)
