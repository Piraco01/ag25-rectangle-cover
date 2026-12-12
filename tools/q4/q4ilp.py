# Independent cross-check of q4cover3: minimum number of maximal all-zero rectangles covering the 240 zeros of the
# AG(2,4) non-incidence matrix, as an integer program solved by HiGHS (through scipy.optimize.milp). No case split,
# no symmetry, no cuts of ours: only the covering rows. Piraco01 with Claude, 2026-12-12.
# usage: python -I q4ilp.py RECTS TIME_LIMIT_S OUT
import sys, time, numpy as np
from scipy.optimize import milp, LinearConstraint, Bounds
from scipy.sparse import csr_matrix
rects, tl, out = sys.argv[1], float(sys.argv[2]), sys.argv[3]
L = open(rects).read().split('\n'); nz, n = map(int, L[0].split())
rows, cols = [], []
for j in range(n):
    for z in map(int, L[1 + j].split()): rows.append(z); cols.append(j)
A = csr_matrix((np.ones(len(rows)), (rows, cols)), shape=(nz, n))
assert (A.sum(axis=1) > 0).all()
t = time.time()
r = milp(c=np.ones(n), constraints=[LinearConstraint(A, lb=np.ones(nz), ub=np.inf)], integrality=np.ones(n),
         bounds=Bounds(0, 1), options={'time_limit': tl, 'disp': True, 'mip_rel_gap': 0})
dt = time.time() - t
sol = [j for j in range(n) if r.x is not None and r.x[j] > 0.5]
with open(out, 'w') as f:
    f.write('ILP status=%s message=%s; objective %s; dual bound %s; %.1fs\n' % (r.status, r.message, r.fun, getattr(r, 'mip_dual_bound', None), dt))
    if sol: f.write('RESULT K=%d FOUND cover: %s\n' % (len(sol), ' '.join(map(str, sol))))
print(open(out).read())
