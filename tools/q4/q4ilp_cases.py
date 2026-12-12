# Independent cross-check of q4cover3 per case, by HiGHS (scipy.optimize.milp): is there a cover by <= K maximal
# rectangles with exactly a of area 30? Uses only the case split and the orbit anchor argued in results/q4/README.md:
# a >= 1: the area-30 representative is in the cover; a = 0: one run per area-24 orbit k, its representative in the
# cover and no rectangle of earlier orbits. No other cuts of ours. Piraco01 with Claude, 2026-12-12.
# usage: python -I q4ilp_cases.py RECTS ORBITS K CASES(e.g. 0,1,2 or all) TIME_LIMIT_PER_RUN OUT
import sys, time, numpy as np
from scipy.optimize import milp, LinearConstraint, Bounds
from scipy.sparse import csr_matrix, vstack
rects, orbf, K, cases, tl, out = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4], float(sys.argv[5]), sys.argv[6]
L = open(rects).read().split('\n'); nz, n = map(int, L[0].split())
rows, cols, area = [], [], [0]*n
for j in range(n):
    zs = list(map(int, L[1 + j].split())); area[j] = len(zs)
    for z in zs: rows.append(z); cols.append(j)
A = csr_matrix((np.ones(len(rows)), (rows, cols)), shape=(nz, n))
orb = {}; T = open(orbf).read().split('\n'); i = 0
while i < len(T):
    if T[i].startswith('AREA'):
        _, ar, no = T[i].split(); ar, no = int(ar), int(no); orb[ar] = []
        for k in range(no): orb[ar].append(list(map(int, T[i + 1 + k].split()[1:])))
        i += no + 1
    else: i += 1
assert sorted(j for o in orb[30] for j in o) == [j for j in range(n) if area[j] == 30]
is30 = np.array([1.0 if area[j] == 30 else 0.0 for j in range(n)])
cl = list(range(K + 1)) if cases == 'all' else list(map(int, cases.split(',')))
f = open(out, 'w'); f.write('q4ilp_cases K=%d\n' % K); f.close()
def run(a, fix, ban, tag):
    lb = np.zeros(n); ub = np.ones(n)
    for j in fix: lb[j] = 1
    for j in ban: ub[j] = 0
    cons = [LinearConstraint(A, lb=np.ones(nz), ub=np.inf), LinearConstraint(np.ones((1, n)), lb=0, ub=K),
            LinearConstraint(is30.reshape(1, -1), lb=a, ub=a)]
    t = time.time()
    r = milp(c=np.zeros(n), constraints=cons, integrality=np.ones(n), bounds=Bounds(lb, ub), options={'time_limit': tl})
    dt = time.time() - t
    verdict = {2: 'INFEASIBLE (no cover)', 0: 'FEASIBLE', 1: 'TIME LIMIT (undecided)'}.get(r.status, 'status %d' % r.status)
    line = 'case a=%d %s: %s; %s; %.1fs' % (a, tag, verdict, r.message, dt)
    if r.status == 0: line += '; cover: ' + ' '.join(str(j) for j in range(n) if r.x[j] > 0.5)
    with open(out, 'a') as g: g.write(line + '\n')
    print(line, flush=True)
for a in cl:
    if a >= 1: run(a, [orb[30][0][0]], [], 'anchor area-30 rep')
    else:
        acc = []
        for k, o in enumerate(sorted(orb[24], key=len)):
            run(0, [o[0]], acc, 'anchor area-24 orbit %d' % k); acc += o
