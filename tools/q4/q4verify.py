# Independent check of a cover reported by q4cover: rebuilds AG(2,4) from scratch (own GF(4) arithmetic, own line list)
# and tests every cell. usage: python -I q4verify.py RESULTFILE   (Piraco01 with Claude, 2026-12-12)
import json, sys
B = json.load(open('q4board.json'))
rects = B['rects']
# own plane: GF(4) as polynomials over GF(2) modulo x^2 + x + 1
def gmul(a, b):
    r = 0
    for i in range(2):
        if b >> i & 1: r ^= a << i
    if r & 4: r ^= 0b111
    return r
pts = [(x, y) for x in range(4) for y in range(4)]
lines = set()
for a in range(4):
    for b in range(4):
        for c in range(4):
            if a == 0 and b == 0: continue
            lines.add(frozenset(i for i, (x, y) in enumerate(pts) if gmul(a, x) ^ gmul(b, y) == c))
assert len(lines) == 20 and all(len(l) == 4 for l in lines)
mine = sorted(lines, key=sorted)
theirs = [frozenset(l) for l in B['lines']]
assert set(theirs) == set(mine), 'line sets differ'
txt = open(sys.argv[1]).read().split()
assert txt[0] == 'RESULT' and 'FOUND' in txt, 'not a FOUND result'
idx = [int(t) for t in txt[txt.index('cover:') + 1:]]
cov = set()
for k in idx:
    P, L = rects[k]
    for p in P:
        for j in L:
            assert p not in theirs[j], 'rectangle %d has a one at point %d line %d' % (k, p, j)
            cov.add((p, j))
zeros = {(p, j) for p in range(16) for j in range(20) if p not in theirs[j]}
print('rectangles', len(idx), 'distinct', len(set(idx)), '| zeros', len(zeros), 'covered', len(cov & zeros),
      '| VALID' if cov == zeros else '| NOT A COVER')
