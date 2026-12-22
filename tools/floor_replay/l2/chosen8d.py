"""L2 part 8d (main session, own code): the local groups the Joint stage needs: the union, over our 629 Clique
survivors (clique8c_survivors.txt), of each histogram's eligible groups (the rule of base8a.py, copied), as indices
into the kit's group union. Writes chosen_SG4T2.json. Usage: python -I chosen8d.py <kit dir>"""
import sys, json, collections
from math import comb
from fractions import Fraction as Fr
kit = sys.argv[1]
F = json.load(open('inherited_inputs.json'))['F']
front = {tuple(h): m for h, m in json.load(open('our_frontier.json'))}
kterm = json.load(open(kit + '/frontier.json'))['terminal']
union = json.load(open(kit + '/domains.json'))['groups']
UIDX = [{tuple(sorted(g)): i for i, g in enumerate(union[a])} for a in (0, 1)]
dom = json.load(open('domain.json'))
SC = [{tuple(sorted(r[0])): (r[5], r[6]) for r in dom[str(a)]} for a in (0, 1)]
Z = [SC[a][()] for a in (0, 1)]
INC = [[[SC[a][(j,)][k] - Z[a][k] for j in range(1, 14)] for k in (0, 1)] for a in (0, 1)]
OPTS = []
for a in (0, 1):
    OPTS.append([(g, collections.Counter(g), tuple(Z[a][k] + sum(n * INC[a][k][j - 1] for j, n in collections.Counter(g).items()) - SC[a][g][k] for k in (0, 1)),
                  sum(comb(j + 1, 2) for j in g[:-1])) for g in SC[a]])
def eligible(H, minima, u0, a):
    room = [(25, 30)[a] * Z[a][k] + sum(x * v for x, v in zip(H, INC[a][k])) - 55000000 for k in (0, 1)]
    poss = [(g, c, v) for g, f, c, v in OPTS[a] if c[0] <= room[0] and c[1] <= room[1] and all(n <= H[j - 1] for j, n in f.items())]
    ratio = [max([Fr(0)] + [Fr(v, c[k]) for g, c, v in poss if len(g) > 1]) for k in (0, 1)]
    goal = u0 + minima[1 - a] - 91
    return [g for g, c, v in poss if all((room[k] - c[k]) * ratio[k].numerator >= (goal - v) * ratio[k].denominator for k in (0, 1))]
ids = [int(l) for l in open('clique8c_survivors.txt')]; chosen = [set(), set()]
for i in ids:
    H = tuple(kterm[i]['H']); m = front[H]; P = sum(comb(j + 1, 2) * n for j, n in enumerate(H, 1)); u0 = next(u for u, z in enumerate(F) if z <= P)
    for a in (0, 1): chosen[a].update(UIDX[a][g] for g in eligible(H, m, u0, a))
json.dump([sorted(c) for c in chosen], open('chosen_SG4T2.json', 'w')); print('histograms', len(ids), 'groups', [len(c) for c in chosen])
