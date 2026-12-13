"""Check facts the fleet posted on hub task e69ce9fa40a1 (exact integer/bitmask arithmetic, 1 core).
Facts: (a) the hub's bitmask table M is an affine plane of order 5 (so it is AG(2,5): that plane is unique);
(b) Z Z^T = 19J + 5I; (c) 360,905 maximal all-zero rectangles, top areas 54:1000, 50:7200, 49:12000, 48:35000
(ChihweiLHBird); (d) every area-54 rectangle is 6x9 or 9x6, with its 6 rows (or 6 columns) an arc, no three collinear (Fabnil);
(e) Fabnil's line-count identities sum c = 6a, sum c(c-1) = a(a-1) on every point set tested.
Runs on M and on our own AG(2,5) built from coordinates; both must agree."""
import sys, itertools, random, collections
sys.stdout.reconfigure(encoding='utf-8')
M = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625,
     142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433,
     538452098, 539017476, 541132296, 545392688]
NR, NC = 25, 30
def own():
    pts = [(x, y) for x in range(5) for y in range(5)]
    lines = [[(x, (m * x + b) % 5) for x in range(5)] for m in range(5) for b in range(5)] + [[(c, y) for y in range(5)] for c in range(5)]
    return [sum(1 << j for j, L in enumerate(lines) if p in L) for p in pts]   # bit j = 1: point on line j
def check(name, inc):
    ok = True
    def say(cond, msg):
        nonlocal ok
        ok &= cond; print('  %-4s %s' % ('OK' if cond else 'FAIL', msg))
    print('==', name)
    rows = inc
    cols = [sum(1 << i for i in range(NR) if rows[i] >> j & 1) for j in range(NC)]
    say(all(bin(r).count('1') == 6 for r in rows), '(a) every point on 6 lines')
    say(all(bin(c).count('1') == 5 for c in cols), '(a) every line has 5 points')
    say(all(bin(rows[i] & rows[k]).count('1') == 1 for i in range(NR) for k in range(i + 1, NR)), '(a) two points share exactly one line')
    par = all(any(cols[j] & cols[k] == 0 and j != k for k in range(NC)) for j in range(NC))
    say(par, '(a) every line has a parallel (disjoint) line -> affine plane of order 5')
    zr = [((1 << NC) - 1) & ~r for r in rows]          # zero columns of each row
    zc = [((1 << NR) - 1) & ~c for c in cols]          # zero rows of each column
    zz = all(bin(zr[i] & zr[k]).count('1') == (24 if i == k else 19) for i in range(NR) for k in range(NR))
    say(zz, '(b) Z Z^T = 19J + 5I (diagonal 24, off-diagonal 19)')
    # (c) closed row sets = intersections of column zero-row sets; rectangle (R, C(R)) maximal iff R closed, R, C nonempty
    FULL = (1 << NR) - 1
    closed = {FULL}
    for j in range(NC):
        closed |= {X & zc[j] for X in closed}
    rects = []
    for R in closed:
        if R == 0: continue
        C = (1 << NC) - 1
        for i in range(NR):
            if R >> i & 1: C &= zr[i]
        if C == 0: continue
        # closure check: R must equal rows zero on all of C
        R2 = FULL
        for j in range(NC):
            if C >> j & 1: R2 &= zc[j]
        assert R2 == R
        rects.append((R, C))
    areas = collections.Counter(bin(R).count('1') * bin(C).count('1') for R, C in rects)
    say(len(rects) == 360905, '(c) %d maximal all-zero rectangles (claim 360,905)' % len(rects))
    top = sorted(areas.items(), reverse=True)[:6]
    print('       top areas:', ', '.join('%d: %d' % kv for kv in top))
    say(areas[54] == 1000 and areas[50] == 7200 and areas[49] == 12000 and areas[48] == 35000, '(c) 54:1000, 50:7200, 49:12000, 48:35000')
    say(max(areas) == 54, '(c) the largest area is 54')
    # (d) area-54 shapes and arcs
    shp = collections.Counter(); arcs = True
    for R, C in rects:
        r, c = bin(R).count('1'), bin(C).count('1')
        if r * c != 54: continue
        shp[(r, c)] += 1
        if (r, c) == (6, 9):
            P = [i for i in range(NR) if R >> i & 1]
            arcs &= all(bin(rows[a] & rows[b] & rows[d]).count('1') == 0 for a, b, d in itertools.combinations(P, 3))
        elif (r, c) == (9, 6):
            L = [j for j in range(NC) if C >> j & 1]   # dual arc: no three of the 6 lines through one point
            arcs &= all(bin(cols[a] & cols[b] & cols[d]).count('1') == 0 for a, b, d in itertools.combinations(L, 3))
    say(set(shp) <= {(6, 9), (9, 6)}, '(d) area-54 shapes: %s' % dict(shp))
    say(arcs, '(d) every 6x9 has an arc as rows; every 9x6 has 6 lines with no three concurrent')
    n6 = sum(1 for P in itertools.combinations(range(NR), 6)
             if all(bin(rows[a] & rows[b] & rows[d]).count('1') == 0 for a, b, d in itertools.combinations(P, 3)))
    say(n6 == shp[(6, 9)], '(d) number of 6-arcs = %d = number of 6x9 rectangles (every arc gives one)' % n6)
    # (e) Fabnil's identities on 20,000 random point sets
    rnd = random.Random(12345); idok = True
    for _ in range(20000):
        a = rnd.randint(1, NR); P = rnd.sample(range(NR), a)
        cs = [sum(1 for i in P if rows[i] >> j & 1) for j in range(NC)]
        idok &= sum(cs) == 6 * a and sum(c * (c - 1) for c in cs) == a * (a - 1)
    say(idok, '(e) sum c = 6a and sum c(c-1) = a(a-1) on 20,000 random point sets')
    return ok, len(rects), dict(sorted(areas.items(), reverse=True))
r1 = check('hub table M (statement of e69ce9fa40a1)', M)
r2 = check('our own AG(2,5) from coordinates', own())
print('AGREE' if r1[1:] == r2[1:] else 'DISAGREE', '| ALL OK' if r1[0] and r2[0] else '| SOME FAIL')
