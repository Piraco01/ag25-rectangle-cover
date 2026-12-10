"""Anchor branches for the full-board search (step 4, 2026-12-10).
A cover whose largest rectangle has area c contains a rectangle of some orbit (kind) of area c under the 12,000 maps of
AGL(2,5); a map sends it to that kind's representative (the anchor), so the branch (c, j) may assume:
  - the anchor is in the cover (its cells are covered: they leave the zero set),
  - no rectangle has area > c,
  - no rectangle is of an earlier kind of area c (those covers were the earlier branches' job).
Writes, for branch (c, j), into state/branches/:
  b{c}_{j}.bin        model (same format as full_model.bin; zeros = the uncovered ones; W = 10)
  b{c}_{j}.area       int32 n, then n x int32 true areas
  b{c}_{j}.rects      int32 n, n x (uint32 point mask, uint32 line mask), 25 x 30 int32 zero index
                      (-1 = a one, -2 = a zero already covered by the anchor)
  b{c}_{j}.map        int32 n, anchor (full index), then n x int32 full piece index
  b{c}_{j}.json       summary: cap, kind, anchor, pieces, zeros, anchor area, floor for the rest
The rest of the cover then has K - 1 rectangles and total area >= FLOOR(K) - area(anchor).
usage: python full_branch.py list | python full_branch.py make CAP J | python full_branch.py all CAPS(comma)"""
import os, sys, json
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import cover_model as M
OUT = os.path.join(HERE, '..', 'state', 'branches')
FLOOR = {13: 669, 14: 669, 15: 657, 16: 651, 17: 646}   # 14: 663 -> 669 on 2026-12-10 (coolman-377's floor, reproduced by us:
# frame14/certs/floor668/cap{48,49,50,54}.cert, all verified by chk14node; premises floor 663 + g bounds). Old: full_branch_floor663.py
W = 10
_B = None


def board():
    global _B
    if _B is None:
        _B = M.Board(5); _B.kinds()
    return _B


def kinds_of_area(B, c):
    kind, rep, sz = B.kinds()
    return [k for k in range(len(rep)) if B.area[rep[k]] == c]


def make(c, j, K=14):
    B = board(); kind, rep, sz = B.kinds()
    ks = kinds_of_area(B, c); assert 0 <= j < len(ks), (c, j, len(ks))
    anchor = rep[ks[j]]; earlier = set(ks[:j])
    P0, C0 = B.pool[anchor]
    acells = {(i, t) for i in range(25) if P0 >> i & 1 for t in C0}
    zeros = [z for z in B.zeros if z not in acells]
    zid = {z: n for n, z in enumerate(zeros)}; nz = len(zeros)
    keep, cov = [], []
    for u, (P, C) in enumerate(B.pool):
        if u == anchor or B.area[u] > c or kind[u] in earlier: continue
        cells = [zid[(i, t)] for i in range(25) if P >> i & 1 for t in C if (i, t) in zid]
        if not cells: continue
        keep.append(u); cov.append(sorted(cells))
    n = len(keep)
    Mb = np.zeros((n, W * 64), dtype=bool)
    for a, cl in enumerate(cov): Mb[a, cl] = True
    masks = np.packbits(Mb, axis=1, bitorder='little').view(np.uint64)
    cand = [[] for _ in range(nz)]
    for a, cl in enumerate(cov):
        for z in cl: cand[z].append(a)
    assert all(cand), 'a zero no allowed rectangle covers'
    zp = np.r_[0, np.cumsum([len(x) for x in cov])].astype(np.int64)
    cp = np.r_[0, np.cumsum([len(x) for x in cand])].astype(np.int64)
    os.makedirs(OUT, exist_ok=True); base = os.path.join(OUT, f'b{c}_{j}')
    with open(base + '.bin', 'wb') as f:
        np.array([nz, n, W], dtype=np.int32).tofile(f); np.ones(n, dtype=np.int32).tofile(f); masks.astype(np.uint64).tofile(f)
        zp.tofile(f); np.concatenate([np.array(x, dtype=np.int32) for x in cov]).tofile(f)
        cp.tofile(f); np.concatenate([np.array(x, dtype=np.int32) for x in cand]).tofile(f)
    with open(base + '.area', 'wb') as f:
        np.array([n], dtype=np.int32).tofile(f); np.array([B.area[u] for u in keep], dtype=np.int32).tofile(f)
    zt = -np.ones((25, 30), dtype=np.int32)
    for (i, t), z in B.zid.items(): zt[i, t] = zid.get((i, t), -2)
    with open(base + '.rects', 'wb') as f:
        np.array([n], dtype=np.int32).tofile(f)
        np.array([[B.pool[u][0], sum(1 << t for t in B.pool[u][1])] for u in keep], dtype=np.uint32).tofile(f); zt.tofile(f)
    with open(base + '.map', 'wb') as f:
        np.array([n, anchor] + keep, dtype=np.int32).tofile(f)
    info = {'cap': c, 'j': j, 'kinds_of_this_area': len(ks), 'kind': ks[j], 'kind_size': sz[ks[j]], 'anchor': anchor,
            'anchor_points': bin(P0).count('1'), 'anchor_lines': len(C0), 'anchor_area': B.area[anchor],
            'pieces': n, 'zeros': nz, 'K_rest': K - 1, 'floor_rest': FLOOR[K] - B.area[anchor]}
    json.dump(info, open(base + '.json', 'w')); print(json.dumps(info))
    return info


def make_sym(c, j):
    """v2 (2026-12-10): state/branches/b{c}_{j}.sym for the engine's word sym=: the maps of AGL(2,5) that fix the anchor
    (its stabilizer), as permutations of the branch's pieces and zeros (int32 NG; NG x n; NG x nz; map 0 = identity).
    Each map fixes the anchor, keeps areas and kinds, so it maps the branch's zero set and piece set onto themselves
    (asserted). A branch cover maps to a branch cover, which is what the engine's symmetry skips need."""
    B = board(); kind, rep, sz = B.kinds(); GP, GL, _ = B.group()
    base = os.path.join(OUT, f'b{c}_{j}')
    mp = np.fromfile(base + '.map', dtype=np.int32); n, anchor = int(mp[0]), int(mp[1]); keep = mp[2:]
    assert len(keep) == n
    P0, C0 = B.pool[anchor]; C0m = sum(1 << t for t in C0)
    stab = []
    for g in range(len(GP)):
        P2 = sum(1 << int(GP[g][i]) for i in range(25) if P0 >> i & 1)
        C2 = sum(1 << int(GL[g][t]) for t in C0)
        if (P2, C2) == (P0, C0m): stab.append(g)
    ident = [g for g in stab if all(GP[g][i] == i for i in range(25)) and all(GL[g][t] == t for t in range(30))]
    assert len(ident) == 1; stab.remove(ident[0]); stab = ident + stab
    # pieces as (point mask, line mask) keys, images vectorised
    pm = np.array([B.pool[u][0] for u in range(len(B.pool))], dtype=np.int64)
    lm = np.array([sum(1 << t for t in B.pool[u][1]) for u in range(len(B.pool))], dtype=np.int64)
    key = pm << 30 | lm; order = np.argsort(key); skey = key[order]
    pbits = (pm[:, None] >> np.arange(25)) & 1; lbits = (lm[:, None] >> np.arange(30)) & 1
    pos = -np.ones(len(B.pool), dtype=np.int64); pos[keep] = np.arange(n)
    zeros = [z for z in B.zeros if not (P0 >> z[0] & 1 and z[1] in C0)]
    zid = {z: a for a, z in enumerate(zeros)}; nz = len(zeros)
    GO, GZ = [], []
    for g in stab:
        ip = np.zeros(25, dtype=np.int64); ip[GP[g]] = np.arange(25)        # point i goes to GP[g][i]
        il = np.zeros(30, dtype=np.int64); il[GL[g]] = np.arange(30)
        pm2 = (pbits[:, ip] << np.arange(25)).sum(axis=1); lm2 = (lbits[:, il] << np.arange(30)).sum(axis=1)
        k2 = pm2 << 30 | lm2; at = np.searchsorted(skey, k2); assert (skey[at] == k2).all()
        img = order[at]                                                     # full index of the image piece
        go = pos[img[keep]]; assert (go >= 0).all() and len(set(go.tolist())) == n, 'map leaves the branch'
        gz = np.array([zid[(int(GP[g][i]), int(GL[g][t]))] for (i, t) in zeros], dtype=np.int64)
        assert len(set(gz.tolist())) == nz
        GO.append(go.astype(np.int32)); GZ.append(gz.astype(np.int32))
    with open(base + '.sym', 'wb') as f:
        np.array([len(stab)], dtype=np.int32).tofile(f)
        for go in GO: go.tofile(f)
        for gz in GZ: gz.tofile(f)
    info = json.load(open(base + '.json')); info['stabilizer'] = len(stab); json.dump(info, open(base + '.json', 'w'))
    print(f'b{c}_{j}: stabilizer {len(stab)} maps (12000 / orbit {sz[kind[anchor]]} = {12000 // sz[kind[anchor]]})')


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[0] == 'list':
        B = board(); kind, rep, sz = B.kinds()
        for c in sorted({B.area[r] for r in rep}, reverse=True):
            ks = kinds_of_area(B, c); print(c, [(sz[k], bin(B.pool[rep[k]][0]).count('1')) for k in ks])
    elif a[0] == 'make': make(int(a[1]), int(a[2]))
    elif a[0] == 'sym':
        B = board()
        for c in [int(x) for x in a[1].split(',')]:
            for j in range(len(kinds_of_area(B, c))): make_sym(c, j)
    elif a[0] == 'all':
        B = board()
        for c in [int(x) for x in a[1].split(',')]:
            for j in range(len(kinds_of_area(B, c))): make(c, j)
