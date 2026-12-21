"""L2 (main session): summarize the completeness run (complete.cpp orbits mode) and compare with the kit's claims.
For each (T, d): orbits searched, sum of orbit sizes = binom(30, d), no overflow, orbits with matrices and their counts.
Orbits with matrices are matched to the kit's representatives (their layouts via their orbits.py build, see
their_layouts.py) by testing membership in the same AGL(2,5) orbit (our own group closure). All matrices go to our
factor test. Usage: python -I analyze.py <kit dir>"""
import sys, json, subprocess, collections
from math import comb
from pathlib import Path
kit = sys.argv[1]
def line(j, t): return sum(1 << i for i in range(25) if ((i // 5) if j == 0 else ((j - 1) * (i // 5) + i % 5) % 5) == t)
LN = [line(j, t) for j in range(6) for t in range(5)]
def pt(x, y): return 5 * (x % 5) + (y % 5)
maps = [lambda x, y: pt(x + 1, y), lambda x, y: pt(x, y + 1), lambda x, y: pt(2 * x, y), lambda x, y: pt(x + y, y), lambda x, y: pt(y, x)]
gens = []
for f in maps:
    P = []
    for c in range(30):
        im = sum(1 << f(p // 5, p % 5) for p in range(25) if LN[c] >> p & 1)
        P.append(LN.index(im))
    gens.append(tuple(P))
G = {tuple(range(30))}; fr = list(G)
while fr:
    nf = []
    for g in fr:
        for h in gens:
            k = tuple(h[g[c]] for c in range(30))
            if k not in G: G.add(k); nf.append(k)
    fr = nf
assert len(G) == 12000
def orbit(mask): return {sum(1 << g[c] for c in range(30) if mask >> c & 1) for g in G}
theirs = {}
for d, idx in ((22, [286, 309, 474]), (23, [193])):
    out = subprocess.run([sys.executable, '-I', 'their_layouts.py', kit, str(d)] + list(map(str, idx)), capture_output=True, text=True, check=True).stdout
    for l in out.split('\n'):
        if l.strip(): m, i, n = map(int, l.split()); theirs[(d, i)] = (m, n)
lift = {}
for T, d in ((28, 22), (26, 23)):
    for r in json.load(open(Path(kit) / f'binary/lift{T}{d}.json')): lift[(T, r[0])] = r[2]
allmats = []; summary = []
for T, d in ((28, 19), (28, 20), (28, 21), (28, 22), (26, 22), (26, 23)):
    L = []; M = collections.defaultdict(list)
    for l in open(f'f{T}_{d}.out'):
        x = l.split()
        if x[0] == 'L': L.append(x)
        elif x[0] == 'M': M[int(x[3])].append(' '.join(x[4:]))
    tot = sum(int(x[4]) for x in L); over = sum(int(x[8]) for x in L)
    assert tot == comb(30, d) and over == 0, (T, d, tot, over)
    hit = {int(x[3]): (int(x[7]), int(x[4])) for x in L if int(x[7]) > 0}
    match = []
    for mk, (cnt, size) in sorted(hit.items()):
        orb = orbit(mk); who = [i for (dd, i), (m, n) in theirs.items() if dd == d and m in orb]
        assert len(M[mk]) == cnt
        match.append((cnt, size, who, [lift.get((T, i)) for i in who]))
        allmats += M[mk]
    summary.append((T, d, len(L), tot, sum(c for c, *_ in match), match))
    print(f'T={T} d={d}: {len(L)} orbits, sizes sum {tot} = binom(30,{d}), overflow 0; orbits with matrices: {len(hit)};',
          ' '.join(f'[{c} matrices, orbit size {s}, = their rep {w} ({lc})]' for c, s, w, lc in match))
open('all_found_mats.txt', 'w').write('\n'.join(allmats) + '\n')
fac = subprocess.run(['./factor14.exe'], input='\n'.join(allmats) + '\n', capture_output=True, text=True, check=True).stdout.split('\n')
rows = [list(map(int, l.split())) for l in fac if l.strip()]
print('factor test on', len(rows), 'matrices: ranks', dict(collections.Counter(r[0] for r in rows)), 'max candidate rank', max(max(r[1:5]) for r in rows),
      'factorizable', sum(1 for r in rows if r[0] == 14 and min(r[1:5]) >= 14) + sum(1 for r in rows if r[0] < 14))
