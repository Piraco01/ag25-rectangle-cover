# q4complete.py: independent completeness check for the q = 4 profile route (item 5).
# Rebuilds AG(2,4) from explicit GF(4) tables (lines as point sets, not taken from q4nodes.py), all maximal all-zero
# rectangles and their shapes, and every multiset of K shapes with total area >= 240 (each cover by K rectangles can be
# taken with maximal rectangles, so its shapes form one of these); then checks that each has a certificate that the
# exact checker reported CLOSED (checker output file) with exactly these COUNTS.
# usage: python q4complete.py CERTFILE(.gz) CHECKEROUTPUT K
import itertools, re, collections, sys, gzip
cf, co, K = sys.argv[1], sys.argv[2], int(sys.argv[3])
M = [[0,0,0,0],[0,1,2,3],[0,2,3,1],[0,3,1,2]]
assert all(M[a][M[b][c]] == M[M[a][b]][c] for a in range(4) for b in range(4) for c in range(4))
assert all(M[a][b ^ c] == M[a][b] ^ M[a][c] for a in range(4) for b in range(4) for c in range(4))
pts = [(x, y) for x in range(4) for y in range(4)]
lines = {frozenset(p for p in pts if p[1] == M[m][p[0]] ^ b) for m in range(4) for b in range(4)}
lines |= {frozenset(p for p in pts if p[0] == c) for c in range(4)}
lines = list(lines); assert len(lines) == 20 and all(len(L) == 4 for L in lines)
assert all(sum(1 for L in lines if p in L and q in L) == 1 for p in pts for q in pts if p < q)   # an affine plane
closed = {frozenset(pts)}
for L in lines: closed |= {S - L for S in list(closed)}
shapes = collections.Counter()
for S in closed:
    T = [i for i, L in enumerate(lines) if not (S & L)]
    if S and T and frozenset(p for p in pts if all(p not in lines[i] for i in T)) == S: shapes[(len(S), len(T))] += 1
assert sum(shapes.values()) == 6294, sum(shapes.values())
need = {c for c in itertools.combinations_with_replacement(sorted(shapes), K) if sum(h * w for h, w in c) >= 240}
ok = {l.split()[1] for l in open(co) if l.startswith('CLOSED')}
txt = (gzip.open(cf, 'rt') if cf.endswith('.gz') else open(cf)).read()
have = set()
for block in txt.split('NODECERT ')[1:]:
    if block.split()[0] not in ok: continue
    sh = list(map(int, re.search(r'\nSHAPES (.*)', block).group(1).split())); sh = [(sh[1 + 2 * i], sh[2 + 2 * i]) for i in range(sh[0])]
    cnt = list(map(int, re.search(r'\nCOUNTS (.*)', block).group(1).split()))[1:]
    have.add(tuple(sorted(s for s, c in zip(sh, cnt) for _ in range(c))))
print("RESULT maximal rectangles %d, shapes %d, profiles needed %d, verified %d, missing %d"
      % (sum(shapes.values()), len(shapes), len(need), len(need & have), len(need - have)))
sys.exit(1 if need - have else 0)
