# 12d (Piraco01's layer-stack idea, measured; Piraco01 with Claude, 2026-12-12): nerve and cell-multiplicity
# statistics of real covers of the 25 x 30 board, as given (not made maximal). One core, Python, minutes.
import sys, json, itertools, collections
ROWS = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344,
        138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800,
        553914433, 538452098, 539017476, 541132296, 545392688]
co = [sum(1 << p for p in range(25) if not ROWS[p] >> j & 1) for j in range(30)]
ZERO = [(p, j) for j in range(30) for p in range(25) if co[j] >> p & 1]
pc = lambda x: bin(x).count('1')
def rank2(rows):   # GF(2) rank of a list of int bitsets
    piv = {}; r = 0
    for v in rows:
        while v:
            h = v.bit_length() - 1
            if h in piv: v ^= piv[h]
            else: piv[h] = v; r += 1; break
    return r
def nerve(masks, K, top=3):   # simplices up to dimension top: vertex sets whose masks (tuples of ints) share all parts
    simp = [[(i,) for i in range(K)]]; cur = {(i,): masks[i] for i in range(K)}
    for d in range(1, top + 1):
        nxt = {}
        for t, m in cur.items():
            for v in range(t[-1] + 1, K):
                mm = tuple(a & b for a, b in zip(m, masks[v]))
                if all(mm): nxt[t + (v,)] = mm
        simp.append(sorted(nxt)); cur = nxt
    return simp
def betti(simp):   # b0..b(top-1) over GF(2)
    idx = [{s: k for k, s in enumerate(L)} for L in simp]
    rk = [0]
    for d in range(1, len(simp)):
        rows = []
        for s in simp[d]:
            v = 0
            for y in s: v |= 1 << idx[d - 1][tuple(x for x in s if x != y)]
            rows.append(v)
        rk.append(rank2(rows))
    return [len(simp[d]) - rk[d] - (rk[d + 1] if d + 1 < len(rk) else 0) for d in range(len(simp) - 1)]
KMAX = int(sys.argv[3]) if len(sys.argv) > 3 else 24
out = []
for line in open(sys.argv[1]):
    c = json.loads(line)
    if c.get('q') != 5 or len(c['rects']) > KMAX: continue
    R = []
    for pm, cols in c['rects']:
        lm = sum(1 << j for j in cols); R.append((pm, lm))
    K = len(R)
    mult = collections.Counter()
    for p, j in ZERO: mult[sum(1 for pm, lm in R if pm >> p & 1 and lm >> j & 1)] += 1
    if mult[0]: continue   # not a cover
    area = sum(pc(pm) * pc(lm) for pm, lm in R); E = area - 600
    S2 = sum(pc(R[a][0] & R[b][0]) * pc(R[a][1] & R[b][1]) for a, b in itertools.combinations(range(K), 2))
    S3 = sum(pc(R[a][0] & R[b][0] & R[d][0]) * pc(R[a][1] & R[b][1] & R[d][1]) for a, b, d in itertools.combinations(range(K), 3))
    full = nerve([(pm, lm) for pm, lm in R], K)
    pts = nerve([(pm,) for pm, lm in R], K, 2)
    lns = nerve([(lm,) for pm, lm in R], K, 2)
    fv = [len(L) for L in full]; chi = sum((-1) ** d * f for d, f in enumerate(fv))
    out.append({'k': K, 'E': E, 'S2': S2, 'S3': S3, 'mult': dict(sorted(mult.items())), 'f': fv, 'chi': chi, 'betti': betti(full),
                'f_pts': [len(L) for L in pts], 'betti_pts': betti(pts), 'f_lns': [len(L) for L in lns], 'betti_lns': betti(lns)})
json.dump(out, open(sys.argv[2], 'w'))
print(len(out), 'covers measured')
