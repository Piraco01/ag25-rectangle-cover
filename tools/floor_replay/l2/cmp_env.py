"""L2 part 7 (main session): our envelope rows, areas 673..698, against the kit's 673 shape-envelope.txt (minimum side 1)."""
import sys, os, json
from math import comb
src = open('find_env.py').read().split('z = ZipFile')[0]; here = os.getcwd(); exec(src)
L = member(raw, P + '673/shape-envelope.txt').splitlines(); K = {}
for i in range(0, len(L), 8): a, n = map(int, L[i].split()); K[a] = (n, list(map(int, L[i + 1].split())))
os.chdir(here)
for l in open('envelope_673_698.txt'):
    v = list(map(int, l.split())); a, n, f = v[0], v[1], v[2:]; assert len(f) == 92 and K[a][0] == n and all(x >= y for x, y in zip(f, K[a][1])), a
    print(a, 'multisets', n, 'equal to the kit; ours >= kit at all 92; strictly larger at', sum(x > y for x, y in zip(f, K[a][1])), '; largest gain for u <= 20:', max(x - y for x, y in zip(f[:21], K[a][1])))
f = list(map(int, open('envelope.out').read().split('\n')[1].split()[1:])); G = K[686][1]; F = json.load(open('inherited_inputs.json'))['F']; assert F == G
gone = up = 0
for h, m in json.load(open('our_frontier.json')):
    p = sum(comb(j + 1, 2) * n for j, n in enumerate(h, 1)); b = 91 + p - sum(m); assert G[min(b, 91)] <= p
    if f[min(b, 91)] > p: gone += 1
    else: up += next(i for i, z in enumerate(f) if z <= p) > next(i for i, z in enumerate(G) if z <= p)
print('686 frontier of 12159: removed by our F', gone, '; of the rest, least number of disjoint pairs rises for', up)
