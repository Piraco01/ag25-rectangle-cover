"""L2 part 4 (main session, own code): maximal-rectangle obstruction for RANK-13 matrices S (25 points x 30 lines).
Suppose S = sum of 14 inclusion-maximal all-one rectangles (x_i, y_i) of Z over GF(2): S = R C^T, R = point masks,
C = line masks. Maximal: y = every line avoiding all of x, and x = every point off all lines of y.
X = colspace(S) <= span R, Y = rowspace(S) <= span C, and by Sylvester rank S >= rank R + rank C - 14,
so rank R + rank C <= 27 with both >= 13. Hence span C = Y or span R = X.
 (a) span C = Y: every y_i in Y. Necessary: the x's of maximal rectangles with y in Y span a space containing X.
 (b) span R = X: every x_i in X, and rank C <= 14, so span C = Y or Y + <v>: all y_i in Y or in ONE other coset of Y.
     Necessary: for the class-0 candidates plus at most one other class, x's span contains X and y's span contains Y.
A matrix is excluded when (a) fails and (b) fails for every choice of the extra class.
Also counts the matrices found on a line set up to its stabilizer in AGL(2,5) (matrix orbits).
Usage: python -I factor13.py <complete.exe output file> ..."""
import sys, collections
def line(j, t): return sum(1 << i for i in range(25) if ((i // 5) if j == 0 else ((j - 1) * (i // 5) + i % 5) % 5) == t)
LN = [line(j, t) for j in range(6) for t in range(5)]
def basis(vs):
    b = []
    for v in vs:
        for x in b: v = min(v, v ^ x)
        if v: b.append(v)
    return b
def contains(big, small):
    B = basis(big)
    for v in small:
        for x in B: v = min(v, v ^ x)
        if v: return False
    return True
def red(B, v):
    for x in B: v = min(v, v ^ x)
    return v
def span(b):
    out = [0]
    for x in b: out += [y ^ x for y in out]
    return out
def lines_avoiding(x): return sum(1 << c for c in range(30) if not LN[c] & x)
def points_off(y): return sum(1 << p for p in range(25) if not any(LN[c] >> p & 1 for c in range(30) if y >> c & 1))
def excluded(cols):
    XB = basis(cols); rows = [sum((cols[c] >> p & 1) << c for c in range(30)) for p in range(25)]; YB = basis(rows)
    r = len(XB); assert r == len(YB) == 13
    # (a) all y in Y
    Pa = [(points_off(y), y) for y in span(YB) if y]
    Pa = [(x, y) for x, y in Pa if x and lines_avoiding(x) == y]
    a_ok = contains([x for x, _ in Pa], XB) and contains([y for _, y in Pa], YB)
    # (b) all x in X
    Pb = [(x, lines_avoiding(x)) for x in span(XB) if x]
    Pb = [(x, y) for x, y in Pb if y and points_off(y) == x]
    cls = collections.defaultdict(list)
    for x, y in Pb: cls[red(YB, y)].append((x, y))
    b_ok = False
    for k in [None] + [k for k in cls if k]:
        cand = cls.get(0, []) + (cls[k] if k else [])
        if contains([x for x, _ in cand], XB) and contains([y for _, y in cand], YB): b_ok = True; break
    return not a_ok and not b_ok, len(Pa), len(Pb), len(cls)
# AGL(2,5) on points and lines
def pt(x, y): return 5 * (x % 5) + (y % 5)
G = []
for a in range(5):
    for b in range(5):
        for c in range(5):
            for d in range(5):
                if (a * d - b * c) % 5 == 0: continue
                for e in range(5):
                    for f in range(5):
                        P = [pt(a * (p // 5) + b * (p % 5) + e, c * (p // 5) + d * (p % 5) + f) for p in range(25)]
                        Lp = [LN.index(sum(1 << P[p] for p in range(25) if l >> p & 1)) for l in LN]
                        G.append((P, Lp))
assert len(G) == 12000
for f in sys.argv[1:]:
    by = collections.defaultdict(list)
    for l in open(f):
        x = l.split()
        if x and x[0] == 'M': by[int(x[3])].append(tuple(map(int, x[4:])))
    for mask, mats in by.items():
        stab = [(P, Lp) for P, Lp in G if sum(1 << Lp[c] for c in range(30) if mask >> c & 1) == mask]
        S = set(mats); seen = set(); orbits = 0
        for m in mats:
            if m in seen: continue
            orbits += 1
            for P, Lp in stab:
                im = [0] * 30
                for c in range(30): im[Lp[c]] = sum(1 << P[p] for p in range(25) if m[c] >> p & 1)
                im = tuple(im); assert im in S; seen.add(im)
        ranks = collections.Counter(len(basis(m)) for m in mats)
        print(f'{f} line set {mask}: {len(mats)} matrices, stabilizer {len(stab)}, matrix orbits {orbits}, ranks {dict(ranks)}')
        for m in mats:
            if len(basis(m)) == 13:
                ex, na, nb, nc = excluded(m)
                print(f'  rank-13 matrix: excluded {ex} (case a: {na} maximal rectangles with y in Y; case b: {nb} with x in X, {nc} classes mod Y)')
