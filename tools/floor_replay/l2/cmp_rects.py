"""L2 part 7 (main session): compare rects.out (ours) with the kit's shapes and pair-catalog.json; count shape multisets.
Usage: python -I cmp_rects.py <kit dir>"""
import sys, json, os, collections
kit = sys.argv[1]; S = []; I = collections.defaultdict(set); orb = None
for l in open('rects.out'):
    x = l.split()
    if x[0] == 'S': S.append((int(x[1]), int(x[2]), int(x[3])))
    elif x[0] == 'O': orb = int(x[1])
    elif x[0] == 'I': v = list(map(int, x[1:])); I[tuple(v[:4])].add((v[4], v[5]))
shapes = sorted((h, w) for h, w, n in S); assert all(h * w <= 54 for h, w in shapes)
cat = json.load(open(kit + '/pair-catalog.json')); here = os.getcwd(); sys.path.insert(0, kit); os.chdir(kit)
from checkpoint import checkpoint
n, F, pairs, ks = checkpoint(); ks = [tuple(s[:2]) for s in ks]
print('shapes ours', len(shapes), 'kit', len(ks), 'same set', sorted(ks) == shapes, '; orbits ours', orb, 'kit representatives', len(cat['representatives']))
print('orbit sizes: ours sum', sum(c for *_, c in S), 'kit sum', sum(r[2] for r in cat['representatives']))
bad = tot = 0
for i, j, z in cat['intersections']:
    k = {tuple(p) for p in z}; o = I[ks[i] + ks[j]]; tot += len(o); bad += k != o
print('shape pairs', len(cat['intersections']), 'of', len(ks) * (len(ks) + 1) // 2, 'different', bad, 'types ours', tot, 'kit', sum(len(z) for *_, z in cat['intersections']))
dp = [[0] * 71 for _ in range(15)]; dp[0][0] = 1
for h, w in shapes:
    d = 54 - h * w
    for x in range(1, 15):
        for y in range(d, 71): dp[x][y] += dp[x - 1][y - d]
print('multisets of 14 shapes with total area 686: ours', dp[14][70], 'kit', n)
print('envelope table rows', len(F), [r[:4] for r in F])
