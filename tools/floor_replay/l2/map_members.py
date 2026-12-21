"""L2 (main session): map the matrices our completeness search found on OUR orbit representatives into the frame of the
kit's representatives (an AGL(2,5) element taking our line set to theirs, acting on points and lines), then compare
the sorted lists by sha256 with lift2822/lift2623.json (matrix-for-matrix membership). Also lists, per surviving
orbit, the distinct column spaces of the surviving matrices in that frame as reduced-echelon bases of 25-bit point
masks (canonical form), for TheLarkInn's request. Usage: python -I map_members.py <kit dir>"""
import sys, json, hashlib, subprocess, collections
kit = sys.argv[1]
def line(j, t): return sum(1 << i for i in range(25) if ((i // 5) if j == 0 else ((j - 1) * (i // 5) + i % 5) % 5) == t)
LN = [line(j, t) for j in range(6) for t in range(5)]
ALL = (1 << 25) - 1
def pt(x, y): return 5 * (x % 5) + (y % 5)
# full AGL(2,5) as (point perm, line perm)
G = []
for a in range(5):
    for b in range(5):
        for c in range(5):
            for d in range(5):
                if (a * d - b * c) % 5 == 0: continue
                for e in range(5):
                    for f in range(5):
                        P = [pt(a * (p // 5) + b * (p % 5) + e, c * (p // 5) + d * (p % 5) + f) for p in range(25)]
                        Lp = []
                        for l in LN:
                            im = sum(1 << P[p] for p in range(25) if l >> p & 1); Lp.append(LN.index(im))
                        G.append((P, Lp))
assert len(G) == 12000 and len({tuple(l) for p, l in G}) == 12000
def mapmat(cols, P, Lp):
    out = [0] * 30
    for c in range(30):
        out[Lp[c]] = sum(1 << P[p] for p in range(25) if cols[c] >> p & 1)
    return tuple(out)
def rref(vs):
    b = []
    for v in vs:
        for x in b:
            if v ^ x < v: v ^= x
        if v:
            b = [x ^ v if x ^ v < x else x for x in b]; b.append(v); b.sort(reverse=True)
    return tuple(b)
theirs = {}
for d, idx in ((22, [286, 309, 474]), (23, [193])):
    out = subprocess.run([sys.executable, '-I', 'their_layouts.py', kit, str(d)] + list(map(str, idx)), capture_output=True, text=True, check=True).stdout
    for l in out.split('\n'):
        if l.strip(): m, i, n = map(int, l.split()); theirs[(d, i)] = m
lift = {}
for T, d in ((28, 22), (26, 23)):
    for r in json.load(open(f'{kit}/binary/lift{T}{d}.json')): lift[(T, r[0])] = r
report = {}
for T, d in ((28, 22), (26, 23)):
    by = collections.defaultdict(list)
    for l in open(f'f{T}_{d}.out'):
        x = l.split()
        if x[0] == 'M': by[int(x[3])].append(tuple(map(int, x[4:])))
    for ours, mats in by.items():
        for (dd, i), tm in theirs.items():
            if dd != d: continue
            g = next(((P, Lp) for P, Lp in G if sum(1 << Lp[c] for c in range(30) if ours >> c & 1) == tm), None)
            if g is None: continue
            m = sorted(mapmat(c, *g) for c in mats)
            s = ''.join(' '.join(map(str, v)) + '\n' for v in m)
            ok = hashlib.sha256(s.encode()).hexdigest() == lift[(T, i)][3] and len(m) == lift[(T, i)][2]
            spaces = sorted({rref(v) for v in m})
            report[f'T{T} d{d} rep{i}'] = dict(our_rep_mask=ours, their_rep_mask=tm, matrices=len(m), digest_match=ok,
                                               distinct_column_spaces=len(spaces), column_spaces_rref=[list(b) for b in spaces])
            print(f'T={T} d={d}: our orbit {ours} -> their rep {i}: {len(m)} matrices, sha256 of sorted list matches lift{T}{d}.json: {ok}; distinct column spaces {len(spaces)}')
json.dump(report, open('surviving_spaces.json', 'w'), indent=1)
