"""coremap.py v1 (2026-12-18, Claude with Piraco01). Cells behind the used cover clauses of a cnf7 refutation.

lizthegrey's cnf7.py (gist 7b9a8330) writes, in this order: the type clauses (per rectangle r and line l: one clause if
type r meets l, else five unit clauses), then per zero cell (p, t) with p not in B[t], in order p, then t: for each
rectangle r a definition w -> x[r][p] and w -> not x[r][q] for q in B[t], then the cover clause (w_1 .. w_K); then the
root fix and the symmetry clauses. This script recomputes the clause id (1-based) of every cover clause, checks that
the clause at that id really is a positive K-clause of fresh variables, and reads the used ids from lratcore's output.

usage: python -I coremap.py CNF USED.txt [REDUCED.cnf [DROP p,t]]
  prints: CELLS n, then one line "C p t" per core cell (p = point 0..14, x + 3y; t = line 0..27 as in cnf7's B).
  REDUCED.cnf: the same CNF with the cover clauses of all non-core cells removed (DROP p,t also removes that core cell:
  a tamper test). Same variables; the definitions of the removed cells' w stay (harmless: they only constrain w)."""
import sys

B = []
for m in range(5):
    for c in range(5):
        B.append(sorted({x + 3 * ((m * x + c) % 5) for x in range(3)}))
L = [sorted({x + 3 * y for y in range(5)}) for x in range(3)]
B += L


def main():
    cnf, used = sys.argv[1], sys.argv[2]
    out = sys.argv[3] if len(sys.argv) > 3 else None
    drop = tuple(map(int, sys.argv[5].split(','))) if len(sys.argv) > 5 and sys.argv[4] == 'DROP' else None
    with open(cnf) as f:
        hdr = f.readline().split()
        assert hdr[:2] == ['p', 'cnf']
        nv, nc = int(hdr[2]), int(hdr[3])
        cls = [l for l in f]
    assert len(cls) == nc
    # K = number of rectangles: variables 1..15K are x; the type clauses come first
    # count type clauses: per r, per l: 1 or 5 clauses; detect K from the first cover clause below
    cells = [(p, t) for p in range(15) for t in range(28) if p not in B[t]]
    assert len(cells) == 330
    # find K: the type block has, per rectangle, 1 or 5 clauses per line; x vars are 1..15K, so the first clause that
    # contains a literal > 15K is the first definition. Try K = 1..20 and take the one consistent with the layout.
    sol = None
    for K in range(1, 21):
        i = 0
        while i < nc and all(abs(v) <= 15 * K for v in map(int, cls[i].split()[:-1])):
            i += 1
        ntype = i
        cid, ok, ids = ntype, True, {}
        for (p, t) in cells:
            cid += K * (1 + len(B[t])) + 1
            if cid > nc: ok = False; break
            lits = list(map(int, cls[cid - 1].split()[:-1]))
            if not (len(lits) == K and all(v > 15 * K for v in lits)):
                ok = False; break
            ids[cid] = (p, t)
        if ok:
            sol = (K, ntype, ids); break
    assert sol, 'layout not recognised'
    K, ntype, ids = sol
    usedset = set()
    with open(used) as f:
        for l in f:
            if l.startswith('O '):
                usedset.add(int(l.split()[1]))
            elif l.startswith('USED_ORIG'):
                nused = int(l.split()[1])
    assert len(usedset) == nused
    core = sorted(ids[i] for i in usedset if i in ids)
    print(f'K {K} type_clauses {ntype} cover_clauses {len(ids)} used_orig {nused}')
    print(f'CELLS {len(core)}')
    for p, t in core:
        print(f'C {p} {t}')
    if out:
        keep = set(c for c in core if c != drop)
        if drop is not None:
            assert drop in core, 'DROP cell is not in the core'
        rm = {i for i, c in ids.items() if c not in keep}
        with open(out, 'w', newline='\n') as f:
            f.write(f'p cnf {nv} {nc - len(rm)}\n')
            for i, l in enumerate(cls, 1):
                if i not in rm:
                    f.write(l)
        print(f'REDUCED {out} removed {len(rm)} cover clauses, kept {len(keep)}')


if __name__ == '__main__':
    main()
