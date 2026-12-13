# Universe for the planted test: the rectangles of one known cover plus a random sample of maximal rectangles,
# closed under GL(2,5) (the normalizer of x -> 2x) and under x -> 2x itself. usage: mkuni.py COVER.sat.json NSAMPLE SEED OUT
import json, sys, random
q, P, L = 5, 25, 30
Fl = [[x * q + (m * x + b) % q for x in range(q)] for m in range(q) for b in range(q)] + [[c * q + y for y in range(q)] for c in range(q)]
lm_of = [0] * P
for j, l in enumerate(Fl):
    for p in l: lm_of[p] |= 1 << j
def Lof(pm):
    r = (1 << L) - 1
    for p in range(P):
        if pm >> p & 1: r &= ~lm_of[p]
    return r
def Pof(lm): return sum(1 << p for p in range(P) if not (lm_of[p] & lm))
cover = [tuple(r) for r in json.load(open(sys.argv[1]))['covers'][0]]
random.seed(int(sys.argv[3])); n = int(sys.argv[2])
seeds = set(cover)
while len(seeds) < len(cover) + n:   # random maximal rectangle: closure of a random small point set
    pm = sum(1 << p for p in random.sample(range(P), random.randint(2, 6))); lm = Lof(pm)
    if lm: pm2 = Pof(lm); seeds.add((pm2, Lof(pm2)))
G = []
for a in range(q):
    for b in range(q):
        for c in range(q):
            for d in range(q):
                if (a * d - b * c) % q: G.append([((a * (p // 5) + b * (p % 5)) % 5) * 5 + (c * (p // 5) + d * (p % 5)) % 5 for p in range(P)])
assert len(G) == 480
uni = set()
for pm, lm in seeds:
    for g in G:
        t = sum(1 << g[p] for p in range(P) if pm >> p & 1); uni.add((t, Lof(t)))
with open(sys.argv[4], 'w') as f:
    for pm, lm in sorted(uni): f.write('%d %d\n' % (pm, lm))
print('universe', len(uni), 'rectangles from', len(seeds), 'seeds')
