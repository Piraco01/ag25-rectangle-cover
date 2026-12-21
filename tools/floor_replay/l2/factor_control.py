"""Positive control for factor14.cpp: build GF(2) sums of 14 random maximal rectangles of Z (rank 14) and check that the
test does NOT reject them (all candidate ranks 14). Also a negative control: Z itself (rank of Z) for the record."""
import random, subprocess, sys
ALL = (1 << 25) - 1
def line(j, t): return sum(1 << i for i in range(25) if ((i // 5) if j == 0 else ((j - 1) * (i // 5) + i % 5) % 5) == t)
LN = [line(j, t) for j in range(6) for t in range(5)]
def rank(vs):
    b = []
    for v in vs:
        for x in b: v = min(v, v ^ x)
        if v: b.append(v)
    return len(b)
random.seed(686); out = []; tries = 0
while len(out) < 20:
    tries += 1; rects = []
    while len(rects) < 14:
        L = random.sample(range(30), random.randint(1, 8))
        u = 0
        for c in L: u |= LN[c]
        x = ALL & ~u
        if not x: continue
        y = [c for c in range(30) if not LN[c] & x]
        rects.append((x, y))
    if rank([x for x, y in rects]) < 14 or rank([sum(1 << c for c in y) for x, y in rects]) < 14: continue
    col = [0] * 30
    for x, y in rects:
        for c in y: col[c] ^= x
    out.append(' '.join(map(str, col)))
r = subprocess.run([sys.argv[1]], input='\n'.join(out) + '\n', capture_output=True, text=True, check=True).stdout.split('\n')
rows = [list(map(int, l.split())) for l in r if l.strip()]
print('controls', len(rows), 'all rank 14:', all(x[0] == 14 for x in rows), 'all accepted (A and B ranks 14):', all(min(x[1:5]) == 14 for x in rows))
