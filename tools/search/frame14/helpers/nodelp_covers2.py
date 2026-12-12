# nodelp_covers2.py (v11 test, 2026-12-12): like nodelp_covers.py, but (a) every rectangle of the real cover is first
# extended to a maximal all-zero rectangle (the cuts reason about maximal rectangles; a cover stays a cover), and
# (b) each node pins the cover's own shape counts (COUNTS), so nodelp v11's pair rows and degree rule are active.
# The cover is a feasible point, so no node may close and no real-cover violation may appear.
# Usage: python -I nodelp_covers2.py NCOVERS SEED KMIN KMAX > nodes.txt
import sys, json, random
ncov, seed, kmin, kmax = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
ROWS = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344,
        138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800,
        553914433, 538452098, 539017476, 541132296, 545392688]
co = [sum(1 << p for p in range(25) if not ROWS[p] >> j & 1) for j in range(30)]
def linesOff(pm): return sum(1 << j for j in range(30) if co[j] & pm == pm)
def pointsOff(lm):
    pm = (1 << 25) - 1
    for j in range(30):
        if lm >> j & 1: pm &= co[j]
    return pm
covs = []
for line in open('D:/pnp/.claude/skills/pequalnp/state/solutions.jsonl'):
    c = json.loads(line)
    if c.get('q', 5) != 5 or not (kmin <= c['k'] <= kmax): continue
    covs.append(c)
rng = random.Random(seed); rng.shuffle(covs); done = 0
for j, c in enumerate(covs):
    if done >= ncov: break
    R = []
    for pm, cols in c['rects']:
        lm = sum(1 << l for l in cols); assert linesOff(pm) & lm == lm, "not all-zero"
        P = pointsOff(linesOff(pm)); L = linesOff(P)   # a maximal rectangle containing (pm, lm)
        assert P & pm == pm and L & lm == lm and pointsOff(L) == P
        R.append((P, L))
    cells = {(i, l) for P, L in R for i in range(25) if P >> i & 1 for l in range(30) if L >> l & 1}
    if len(cells) != 600: continue
    if len(set(R)) < len(R): continue   # repeated rectangle after extension: skip (the cuts assume distinct)
    sh = [(bin(P).count('1'), bin(L).count('1')) for P, L in R]; areas = [h * w for h, w in sh]
    k = len(R); cap = max(areas); a = areas.count(cap); rest = [x for x in areas if x < cap]; c2 = max(rest) if rest else cap
    X = sum(areas) - 600; shapes = sorted(set(sh))
    M = [[0] * 30 for _ in range(25)]
    for P, L in R:
        for i in range(25):
            if P >> i & 1:
                for l in range(30):
                    if L >> l & 1: M[i][l] += 1
    e0 = max(sum(M[i]) - 24 for i in range(25)); e1 = max(sum(M[i][l] for i in range(25)) - 20 for l in range(30))
    mw = max(max(row) for row in M) - 1
    if max(e0, e1) > 30: continue
    cnt = [sh.count(s) for s in shapes]
    print('CASE %d %d %d %d %d %d %d %s' % (k, cap, c2, X, a, a, len(shapes), ' '.join('%d %d' % s for s in shapes)))
    print('LIMITS %d %d %d' % (e0, e1, max(mw, 2)))
    for d in sorted(set([0, 1, 3, k // 2])):
        fx = rng.sample(R, d)
        print('NODE c%d_d%d %d %s' % (j, d, d, ' '.join('%d %d' % r for r in fx)))
        print('COUNTS %d %s' % (len(shapes), ' '.join(map(str, cnt))))
        print('COVER %d %s' % (k, ' '.join('%d %d' % r for r in R)))
    done += 1
print('covers written', done, file=sys.stderr)
