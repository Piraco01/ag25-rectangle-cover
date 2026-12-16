# Group closure + independent leader enumeration for a profile/root type, using OUR group file. Own code.
import sys, importlib.util, itertools
spec = importlib.util.spec_from_file_location('cnf7', sys.argv[1]); c7 = importlib.util.module_from_spec(spec); spec.loader.exec_module(c7)
ours = []
with open(sys.argv[2]) as f:
    f.readline()
    for line in f:
        v = list(map(int, line.split())); img = v[3:]; m = [None] * 15
        for p in range(25):
            if img[p] >= 0: m[p % 5 + 3 * (p // 5)] = img[p] % 5 + 3 * (img[p] // 5)
        ours.append(tuple(m))
G = set(ours)
comp = {tuple(a[b[q]] for q in range(15)) for a in ours for b in ours}
print('closure: compositions', len(comp), 'subset of group:', comp <= G, '; identity in group:', tuple(range(15)) in G)
prof = list(map(int, sys.argv[3].split(','))); rt = int(sys.argv[4])
T = [1, 2, 4, 3, 5, 6, 7]
ty = []
for i, k in enumerate(prof): ty += [T[i]] * k
def lineset(m):  # induced permutation of lines as a dict
    return {q % 3: m[q] % 3 for q in range(15)}
def maps_type(m, t):  # image type of type t under m
    d = lineset(m); return sum(1 << d[l] for l in range(3) if t >> l & 1)
ok = [m for m in ours if sorted(maps_type(m, t) for t in ty) == sorted(ty)]
selfm = [m for m in ok if maps_type(m, rt) == rt and m != tuple(range(15))]
print('profile-preserving maps', len(ok), '; self maps of root type', len(selfm))
def typ(S): return sum(1 << l for l in range(3) if any(S >> q & 1 for q in range(15) if q % 3 == l))
mine = []
for S in range(1, 1 << 15):
    if typ(S) != rt: continue
    if all(sum(1 << t for t in range(15) if S >> m[t] & 1) >= S for m in selfm): mine.append(S)
theirs = c7.leaders(ty, rt)
print('leaders: mine', len(mine), 'theirs', len(theirs), 'equal', mine == theirs)
print(' '.join(f'{S:04x}' for S in mine))
