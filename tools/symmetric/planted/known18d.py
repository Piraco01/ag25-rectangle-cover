# Known cone-18 covers from state/solutions.jsonl (rects = [point mask, ROWS5 line list]; ROWS5 points = field points,
# its lines are field lines as point sets). Check each piece is all-zero as given, close to maximal in the field
# board, check the cover, find its scaling centre, translate it to 0, write checksym input.
import json, sys
sys.stdout.reconfigure(encoding='utf-8')
ROWS = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344,
        138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800,
        553914433, 538452098, 539017476, 541132296, 545392688]
q, P, L = 5, 25, 30
Fl = [[x * q + (m * x + b) % q for x in range(q)] for m in range(q) for b in range(q)] + [[c * q + y for y in range(q)] for c in range(q)]
lm_of = [0] * P
for j, l in enumerate(Fl):
    for p in l: lm_of[p] |= 1 << j
def Lof(pm):
    r = (1 << L) - 1
    for p in range(P):
        if pm >> p & 1: r &= ~lm_of[p]
    return r
def Pof(lm): return sum(1 << p for p in range(P) if not (lm_of[p] & lm))
def ncov(rects):
    cov = set()
    for pm, lm in rects:
        for p in range(P):
            if pm >> p & 1:
                for l in range(L):
                    if lm >> l & 1: assert not lm_of[p] >> l & 1; cov.add((p, l))
    return len(cov)
want = [k[0] for k in json.load(open(sys.argv[2], encoding='utf-8'))]
for line in open(sys.argv[1], encoding='utf-8'):
    r = json.loads(line)
    if r.get('k') != 18 or not any(r['key'].startswith(w) for w in want): continue
    key = r['key'][:8]; want.remove(key)
    for pm, cols in r['rects']: assert all(not ROWS[p] >> j & 1 for p in range(P) if pm >> p & 1 for j in cols)
    rects = [(Pof(Lof(pm)), Lof(pm)) for pm, cols in r['rects']]
    n = ncov(rects); cen = []
    for cx in range(q):
        for cy in range(q):
            for a in (2, 3, 4):
                gp = [((a * ((p // 5) - cx) + cx) % 5) * 5 + (a * ((p % 5) - cy) + cy) % 5 for p in range(P)]
                if {sum(1 << gp[p] for p in range(P) if pm >> p & 1) for pm, lm in rects} == {pm for pm, lm in rects}: cen.append((a, cx, cy))
    if cen:
        cx, cy = cen[0][1], cen[0][2]
        tp = [(((p // 5) - cx) % 5) * 5 + ((p % 5) - cy) % 5 for p in range(P)]
        rects = [(Pof(Lof(t)), Lof(t)) for t in (sum(1 << tp[p] for p in range(P) if pm >> p & 1) for pm, lm in rects)]
    print(key, 'pieces', len(rects), 'covered', n, 'of 600; scalings (a, centre):', cen, '-> after translation covered', ncov(rects))
    json.dump({'tool': 'known18d', 'source': 'solutions.jsonl ' + r['key'], 'split': 'K=18', 'q': 5, 'map': [2, 0, 0, 2, 0, 0], 'K': 18, 'status': 'SATISFIABLE', 'covers_found': 1,
               'covers': [[[pm, lm] for pm, lm in rects]]}, open('known18_%s.sat.json' % key, 'w'))
print('not found:', want)
