"""L2 part 6 positive control (main session): grouping.exe against a brute force that uses only the definition.
Random small stocks (5 to 8 marks), N positions, threshold THR: over ALL set partitions of the marks into at most N
nonempty positions, each position's multiset in the local domain, total score (empty positions included) >= THR,
take the least M = sum binom(1 + max, 2). No losses, savings or bounds. Must equal P - savings (or both infeasible).
Usage: python -I control_group.py"""
import json, random, subprocess, os, collections
from math import comb
dom = json.load(open('domain.json')); random.seed(17)
def parts(ms):
    """all multiset partitions (as sets of sorted block tuples) of the list ms"""
    out = {()}
    for x in ms:
        nxt = set()
        for p in out:
            nxt.add(tuple(sorted(p + ((x,),))))
            for i in range(len(p)): nxt.add(tuple(sorted(p[:i] + (tuple(sorted(p[i] + (x,))),) + p[i + 1:])))
        out = nxt
    return out
tot = bad = inf = 0; dist = collections.Counter()
for ti, tn in ((5, '53'), (6, '74')):
    for a in (0, 1):
        sc = {tuple(sorted(r[0])): r[ti] for r in dom[str(a)]}
        for _ in range(12):
            ms = sorted(random.choice([1, 1, 2, 2, 3, 3, 4, 5, 6, 8]) for _ in range(random.randint(5, 8)))
            h = [ms.count(j) for j in range(1, 14)]; P = sum(comb(j + 1, 2) for j in ms); allp = parts(ms)
            for N in (len(ms), len(ms) - 2, 3):
                feas = [(sum(sc[b] for b in p) + (N - len(p)) * sc[()], sum(comb(b[-1] + 1, 2) for b in p))
                        for p in allp if len(p) <= N and all(b in sc for b in p)]
                tops = sorted({f for f, _ in feas}) or [0]
                for thr in {tops[int(len(tops) * fr)] for fr in (0.3, 0.7, 0.95)} | {tops[-1] + 1}:
                    want = min((m for f, m in feas if f >= thr), default=None)
                    r = subprocess.run(['./grouping.exe', f'grp_{tn}_{a}.txt', '1'], input='H ' + ' '.join(map(str, h)) + '\n', capture_output=True, text=True,
                                       env=dict(os.environ, THR=str(thr), NPOS=str(N)))
                    v = int(r.stdout); got = None if v < 0 else P - v
                    tot += 1; bad += got != want; inf += want is None; dist[P - want if want is not None else 'infeasible'] += 1
                    if got != want and bad <= 5: print('DIFF', tn, a, ms, 'N', N, 'thr', thr, 'brute', want, 'ours', got)
print(f'control: {tot - bad}/{tot} equal; infeasible {inf}; distinct savings values {len(dist)}')
