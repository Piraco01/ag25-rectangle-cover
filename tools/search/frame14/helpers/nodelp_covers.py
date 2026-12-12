# Writes a nodelp node file for the soundness test on REAL covers (state/solutions.jsonl, full 25x30 board).
# For each cover with k rectangles: one CASE = the case the cover itself lies in (K = k, its own shapes, cap = its
# largest area with a = how many, c2 = its next area, xmin = its own excess), and NODEs fixing random subsets of its
# rectangles (sizes 0, 1, 3, k/2, k-2). The cover is a feasible point with t >= 5(25 - k), so nodelp must NEVER
# report one of these nodes "closed". (File writing only; the solving is nodelp.exe, C++.)
# Usage: python -I nodelp_covers.py NCOVERS SEED > nodes.txt
import sys, json, random
ncov, seed = int(sys.argv[1]), int(sys.argv[2])
covs = []
for line in open('D:/pnp/.claude/skills/pequalnp/state/solutions.jsonl'):
    c = json.loads(line)
    if c.get('q', 5) != 5: continue
    cells = set()
    for pm, cols in c['rects']:
        for i in range(25):
            if pm >> i & 1: cells.update((i, l) for l in cols)
    if len(cells) == 600 and 18 <= c["k"] <= 20: covs.append(c)   # near-minimal covers only (small excess)
rng = random.Random(seed); rng.shuffle(covs)
for j, c in enumerate(covs[:ncov]):
    R = [(pm, sum(1 << l for l in cols)) for pm, cols in c['rects']]
    sh = [(bin(pm).count('1'), bin(lm).count('1')) for pm, lm in R]; areas = [h * w for h, w in sh]
    k = len(R); cap = max(areas); a = areas.count(cap); rest = [x for x in areas if x < cap]; c2 = max(rest) if rest else cap
    X = sum(areas) - 600; shapes = sorted(set(sh))
    M = [[0] * 30 for _ in range(25)]
    for pm, lm in R:
        for i in range(25):
            if pm >> i & 1:
                for l in range(30):
                    if lm >> l & 1: M[i][l] += 1
    e0 = max(sum(M[i]) - 24 for i in range(25)); e1 = max(sum(M[i][l] for i in range(25)) - 20 for l in range(30))
    mw = max(max(row) for row in M) - 1
    if max(e0, e1) > 30: continue   # tables too big for a quick test (class-packing minimum over many heavy cells)
    print('CASE %d %d %d %d %d %d %d %s' % (k, cap, c2, X, a, a, len(shapes), ' '.join('%d %d' % s for s in shapes)))
    print('LIMITS %d %d %d' % (e0, e1, max(mw, 2)))   # the cover's own maxima: still a case containing it (test only)
    for d in sorted(set([0, 1, 3, k // 2, k - 2])):
        fx = rng.sample(R, d)
        print('NODE c%d_d%d %d %s' % (j, d, d, ' '.join('%d %d' % r for r in fx)))
        print('COVER %d %s' % (k, ' '.join('%d %d' % r for r in R)))
