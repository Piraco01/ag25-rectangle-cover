"""L2 part 6 (main session, own code): parameters for the first screen from OUR domain (domain.json) and the inherited
pairs/envelope (inherited_inputs.json). Checks the gain-one singleton majorant on every local group, recomputes
K = min over the domain of 1e9 m(g) - gamma f_t(g) - sum_{j in g} p_j for each of the 31 pairs and shores (f_t = our
score at the pair's gain), and writes screen_params.txt for screen.cpp:
  line 1: singles shore 0 (13), line 2: singles shore 1 (13), line 3: F (92 values),
  then per pair and shore: "a C p_1..p_13" with C = 55e6 gamma + N K (M_a >= ceil((C + sum p_j H_j)/1e9))."""
import json
from fractions import Fraction as Fr
from math import comb
dom = json.load(open('domain.json')); inh = json.load(open('inherited_inputs.json'))
exec(open('domain.py').read().split('out = {}')[0].split('kept = {0')[0])  # imports only
def score(e, q, s, shore, t):
    if shore == 0: r = Fr(14400 * q - 2880 * s - 120 * e * e, 14400 + 1200 * e + 2880 * q - 576 * s + e * e); n2 = Fr(5)
    else: r = Fr(2000 * q - 100 * e * e, 2000 + 200 * e + 480 * q - 19 * e * e); n2 = Fr(25, 6)
    c = 1 - r / n2; c2 = c * (24 + t) ** 2 / (25 * (25 + (t * t - 1) * c)); v = 10 ** 6 * n2 * (1 - c2)
    return -((-v.numerator) // v.denominator)
singles = [[score(j, j * j, j * j if a == 0 else 0, a, Fr(1)) for j in range(1, 14)] for a in (0, 1)]
for a in (0, 1):
    for g, e, q, s, f1, f53, f74 in dom[str(a)]:
        assert sum(singles[a][j - 1] for j in g) >= f1, ('majorant fails', a, g)
print('singleton majorant holds on all', len(dom['0']), '+', len(dom['1']), 'groups')
lines = [' '.join(map(str, singles[0])), ' '.join(map(str, singles[1])), ' '.join(map(str, inh['F']))]
Ks = []
for p in inh['pairs']:
    t = Fr(*p['tau'])
    for a in (0, 1):
        v = p['shores'][a]; gam = v[0]; pr = v[1:]; assert gam >= 0 and len(pr) == 13
        K = None
        for g, e, q, s, f1, f53, f74 in dom[str(a)]:
            ft = f1 if t == 1 else f53 if t == Fr(5, 3) else f74 if t == Fr(7, 4) else score(e, q, s, a, t)
            val = 10 ** 9 * comb(max(g, default=0) + 1, 2) - gam * ft - sum(pr[j - 1] for j in g)
            K = val if K is None else min(K, val)
        N = (25, 30)[a]; Ks.append(K)
        lines.append(f'{a} {55_000_000 * gam + N * K} ' + ' '.join(map(str, pr)))
open('screen_params.txt', 'w').write('\n'.join(lines) + '\n')
print('pairs', len(inh['pairs']), 'K min/max', min(Ks), max(Ks))
