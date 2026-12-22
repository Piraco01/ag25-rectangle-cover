"""L2 part 4 (main session): summarize the weight sweep (complete.exe v3 over cached orbit levels lev_d.txt).
For every (T, d): representatives, sum of orbit sizes = binom(30, d), overflow 0, matrices found; check the clean-span
dimension formula 24 - d + D (D = number of directions with an edited line) on every representative via r = d - D - 10;
run our factor test on every matrix found. Usage: python -I analyze_weights.py [job file, default weights.jobs]   (v2: job file argument)"""
import subprocess, collections, sys
from math import comb
jobs = [l.split()[0] for l in open(sys.argv[1] if len(sys.argv) > 1 else 'weights.jobs') if l.strip()]
rows = []; mats = []; dimbad = 0
for j in jobs:
    T, d = map(int, j[1:-4].split('_'))
    L = []; M = []
    for l in open(j):
        x = l.split()
        if x and x[0] == 'L': L.append(x)
        elif x and x[0] == 'M': M.append(' '.join(x[4:]))
    tot = sum(int(x[4]) for x in L); ov = sum(int(x[8]) for x in L); nm = sum(int(x[7]) for x in L)
    for x in L:
        mask = int(x[3]); D = len({c // 5 for c in range(30) if mask >> c & 1})
        if int(x[5]) != d - D - 10: dimbad += 1
    assert len(M) == nm
    rows.append((T, d, len(L), tot == comb(30, d), ov, nm, sum(1 for x in L if int(x[7]) > 0)))
    mats += M
print('# T d reps sizes=binom overflow matrices reps_with_matrices')
for r in rows: print(*r)
print('clean-span dimension formula 24-d+D failures:', dimbad)
print('all sizes = binom:', all(r[3] for r in rows), ' total overflow:', sum(r[4] for r in rows))
byT = collections.defaultdict(list)
for T, d, n, ok, ov, nm, nr in rows:
    if nm: byT[T].append((d, nm, nr))
print('(T, d) with matrices:', dict(byT) if byT else 'none')
if mats:
    out = subprocess.run(['./factor14.exe'], input='\n'.join(mats) + '\n', capture_output=True, text=True, check=True).stdout.split('\n')
    fr = [list(map(int, l.split())) for l in out if l.strip()]
    print('factor test on', len(fr), 'matrices: ranks', dict(collections.Counter(r[0] for r in fr)), 'max candidate rank', max(max(r[1:5]) for r in fr),
          'factorizable', sum(1 for r in fr if r[0] < 14 or min(r[1:5]) >= 14))
