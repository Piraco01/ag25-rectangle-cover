# q4nodes.py: node files for nodelp v9 (BOARD 4) on AG(2,4): the item-5 profile route for k(4) >= 11.
# Methods: shape-profile casework by largest area and its count a (coolman-377); node LP with the residual frame
# (michaelreaton), general-q constants in maths/frame14 "General q". Board as chk14node v3 builds it: point (x,y) =
# 4x + y; line y = m x + b = index 4m + b, line x = c = index 16 + c; GF(4) with xor addition.
# usage: python q4nodes.py profiles K OUT      (every shape-count profile of K rectangles with total area >= 240)
#        python q4nodes.py planted COVERFILE OUT  (one root node pinned to the cover's counts, with its COVER line: test)
import sys, itertools
Q = 4; LG = [None, 0, 1, 2]; EX = [1, 2, 3]
def mul(a, b): return 0 if a == 0 or b == 0 else EX[(LG[a] + LG[b]) % 3]
P = [(x, y) for x in range(Q) for y in range(Q)]
LINES = []
for m in range(Q):
    for b in range(Q): LINES.append(frozenset(4 * x + y for x, y in P if y == (mul(m, x) ^ b)))
for c in range(Q): LINES.append(frozenset(4 * c + y for y in range(Q)))
assert len(LINES) == 20 and all(len(l) == 4 for l in LINES)
NP, NL = 16, 20
co = [sum(1 << p for p in range(NP) if p not in L) for L in LINES]
def linesOff(pm): return sum(1 << j for j in range(NL) if co[j] & pm == pm)
def pointsOff(lm):
    pm = (1 << NP) - 1
    for j in range(NL):
        if lm >> j & 1: pm &= co[j]
    return pm
closed = {(1 << NP) - 1}
for j in range(NL): closed |= {S & co[j] for S in list(closed)}
RECTS = [(S, linesOff(S)) for S in closed if S and linesOff(S)]
assert len(RECTS) == 6294, len(RECTS)
pc = lambda v: bin(v).count('1')
SH = sorted({(pc(p), pc(l)) for p, l in RECTS}, key=lambda s: (-s[0] * s[1], s))
AREA = {s: s[0] * s[1] for s in SH}
def case_for(counts):   # counts: dict shape -> n; returns (cap, c2, a) and the case's shape list
    ar = sorted({AREA[s] for s in counts if counts[s]}, reverse=True); cap = ar[0]
    a = sum(n for s, n in counts.items() if AREA[s] == cap)
    rest = sorted({AREA[s] for s in SH if AREA[s] < cap}, reverse=True); c2 = rest[0]
    return cap, c2, a
def case_line(K, cap, c2, a, xmin=0):
    xfull = a * cap + (K - a) * c2 - 240; budget = xfull - xmin
    shapes = [s for s in SH if AREA[s] == cap or (c2 - budget <= AREA[s] <= c2)]
    return shapes, "CASE %d %d %d %d %d %d %d %s" % (K, cap, c2, xmin, a, a, len(shapes), " ".join("%d %d" % s for s in shapes))
MODE = sys.argv[1] if len(sys.argv) > 1 else ''
if MODE == 'profiles':
    K, out = int(sys.argv[2]), sys.argv[3]
    profs = []
    def rec(i, left, area, cur):
        if i == len(SH):
            if left == 0 and area >= 240: profs.append(dict(cur))
            return
        s = SH[i]
        for n in range(left + 1):
            if area + n * AREA[s] + (left - n) * (AREA[SH[i + 1]] if i + 1 < len(SH) else 0) < 240 and n < left: continue
            cur[s] = n; rec(i + 1, left - n, area + n * AREA[s], cur)
        cur[s] = 0
    rec(0, K, 0, {})
    groups = {}
    for c in profs:
        groups.setdefault(case_for(c), []).append(c)
    with open(out, 'w', newline='\n') as f:
        f.write("BOARD 4\n"); nn = 0
        for (cap, c2, a), lst in sorted(groups.items(), key=lambda g: (-g[0][0], g[0][2])):
            shapes, line = case_line(K, cap, c2, a); f.write(line + "\n")
            for c in lst:
                cnt = [c.get(s, 0) for s in shapes]; assert sum(cnt) == K
                f.write("NODE c%d_a%d_%d 0\nCOUNTS %d %s\n" % (cap, a, nn, len(shapes), " ".join(map(str, cnt)))); nn += 1
    print("profiles", len(profs), "cases", len(groups), "nodes", nn)
elif MODE == 'planted':
    cover, out = [tuple(map(int, l.split())) for l in open(sys.argv[2]) if l.strip()], sys.argv[3]
    for pm, lm in cover: assert linesOff(pm) == lm and pointsOff(lm) == pm, "not a maximal rectangle"
    cov = set()
    for pm, lm in cover: cov |= {(p, l) for p in range(NP) if pm >> p & 1 for l in range(NL) if lm >> l & 1}
    assert len(cov) == 240 and all(p not in LINES[l] for p, l in cov), "not a cover of the zeros"
    K = len(cover); counts = {}
    for pm, lm in cover: counts[(pc(pm), pc(lm))] = counts.get((pc(pm), pc(lm)), 0) + 1
    cap, c2, a = case_for(counts); shapes, line = case_line(K, cap, c2, a)
    with open(out, 'w', newline='\n') as f:
        f.write("BOARD 4\n" + line + "\n")
        for j in range(K + 1):   # the root and the nodes with the cover's first j rectangles fixed (tests the node rules)
            f.write("NODE planted_f%d %d %s\n" % (j, j, " ".join("%d %d" % r for r in cover[:j])))
            f.write("COUNTS %d %s\n" % (len(shapes), " ".join(str(counts.get(s, 0)) for s in shapes)))
            f.write("COVER %d %s\n" % (K, " ".join("%d %d" % r for r in cover)))
    print("planted cover K", K, "case cap", cap, "c2", c2, "a", a, "area", sum(AREA[s] * n for s, n in counts.items()))
