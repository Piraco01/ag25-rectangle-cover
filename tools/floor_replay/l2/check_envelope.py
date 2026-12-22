"""L2 part 7 (main session): two checks of envelope.cpp. (1) Naive recomputation of F over all shape multisets of deficit
70 from the KIT's pair catalog instead of our rectangles, with a plain sort. (2) The inequality behind F on random families
of 14 maximal rectangles built from the plane: P >= J(25, sum h) + J(30, sum w) - 91 - (sum of the U largest bonuses),
and the exact identity it comes from. Usage: python -I check_envelope.py <kit dir>"""
import sys, json, os, random
from itertools import combinations
from multiprocessing import Pool
from math import comb
rects = [l.split() for l in open('rects.out')] if os.path.exists('rects.out') else []
S = sorted(((int(x[1]), int(x[2])) for x in rects if x[0] == 'S'))   # kit order = sorted (checked in cmp_rects.py)
S.sort(); n = len(S); D = [54 - h * w for h, w in S]
def J(k, m): q, r = divmod(m, k); return (k - r) * comb(q, 2) + r * comb(q + 1, 2)
def multis(k, i, left):
    if k == 0:
        if left == 0: yield ()
        return
    for a in range(i, n):
        if D[a] <= left:
            for t in multis(k - 1, a, left - D[a]): yield (a,) + t
def work(a):
    c = C; F = [10 ** 9] * 92; N = 0
    for t in multis(13, a, 70 - D[a]) if D[a] <= 70 else ():
        t = (a,) + t; N += 1; v = J(25, sum(S[i][0] for i in t)) + J(30, sum(S[i][1] for i in t)) - 91
        b = sorted((c[i][j] for i, j in combinations(t, 2)), reverse=True); F[0] = min(F[0], v)
        for u, x in enumerate(b, 1):
            v -= x
            if v < F[u]: F[u] = v
    return N, F
def init(c): global C; C = c
if __name__ == '__main__':
    cat = json.load(open(sys.argv[1] + '/pair-catalog.json')); c = [[0] * n for _ in range(n)]
    for i, j, z in cat['intersections']: c[i][j] = c[j][i] = max([0] + [x + y - 1 for x, y in z if x * y == 0])
    with Pool(8, init, (c,)) as p: R = p.map(work, range(n), chunksize=1)
    F = [min(r[1][u] for r in R) for u in range(92)]; mine = list(map(int, open('envelope.out').read().split('\n')[1].split()[1:]))
    print('1 multisets', sum(r[0] for r in R), ' naive F equals envelope.cpp:', F == mine)
    random.seed(7); off = []
    for m in range(6):
        for k in range(5): off.append(frozenset(5 * x + y for x in range(5) for y in range(5) if (y != (m * x + k) % 5 if m < 5 else x != k)))
    def rect(near=None):
        while True:
            A = frozenset(range(25))
            for l in random.sample(range(30), random.choice([3, 4, 5, 6, 7, 8, 9])): A &= off[l]
            if A: return A, frozenset(l for l in range(30) if A <= off[l])
    ix = {s: i for i, s in enumerate(S)}; tight = []; big = 0
    for _ in range(4000):
        fam = [rect() for _ in range(14)]; P = U = Dd = t = 0; b = []
        for (A, B), (A2, B2) in combinations(fam, 2):
            x, y = len(A & A2), len(B & B2); k = c[ix[len(A), len(B)]][ix[len(A2), len(B2)]]; b.append(k); P += x * y
            if x * y: Dd += (x - 1) * (y - 1)
            else: U += 1; t += x + y; assert x + y - 1 <= k; big += x + y - 1 == k
        T = sum(comb(sum(v in A for A, _ in fam), 2) for v in range(25)) + sum(comb(sum(v in B for _, B in fam), 2) for v in range(30))
        assert P == T - 91 + U + Dd - t
        lb = J(25, sum(len(A) for A, _ in fam)) + J(30, sum(len(B) for _, B in fam)) - 91 - sum(sorted(b, reverse=True)[:U]); assert P >= lb; tight.append(P - lb)
    print('2 identity and inequality hold on 4000 random families; smallest gap', min(tight), '; disjoint pairs attaining their exact maximum', big)
