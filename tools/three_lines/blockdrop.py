"""blockdrop.py v1 (2026-12-18, Claude with Piraco01). Rows and columns that every cell core of a cnf7 instance must touch.

cnf7 instance (lizthegrey's cnf7.py, gist 7b9a8330): 330 zero cells (p, t), p a point 0..14 (x + 3y), t a line 0..27.
Blocks: the 15 rows (all cells of point p: 22 each) and the 28 columns (all zero cells on line t: 12 or 10). For each
block, remove the cover clauses of all its cells and solve (CaDiCaL, cap T s). A SAT answer is checked against every
remaining clause (exact). Checked SAT for a block means: the cells outside the block contain no core, so every core has
a cell in that block ("needed block"). Rows are pairwise disjoint, columns too, so any core has at least
max(#needed rows, #needed columns) cells. UNSAT: that block is not needed. TIMEOUT: unknown.

usage: python -I blockdrop.py CNF OUTCSV T P [SOLVER]      Output CSV: kind,index,cells,answer,secs,model_check"""
import csv, os, subprocess, sys, tempfile, time
from multiprocessing.pool import ThreadPool

B = []
for m in range(5):
    for c in range(5):
        B.append(sorted({x + 3 * ((m * x + c) % 5) for x in range(3)}))
B += [sorted({x + 3 * y for y in range(5)}) for x in range(3)]
SOLVER = 'D:/pnp/runs/symsearch/sat/tools/cadical_stack1g.exe'


def main():
    global SOLVER
    cnf, outcsv, T, P = sys.argv[1], sys.argv[2], float(sys.argv[3]), int(sys.argv[4])
    if len(sys.argv) > 5:
        SOLVER = sys.argv[5]
    L = open(cnf).read().split('\n')
    hdr = L[0].split()
    nv = int(hdr[2])
    cls = [l for l in L[1:] if l]
    K = 12
    ntype = 0
    while all(abs(int(v)) <= 15 * K for v in cls[ntype].split()[:-1]):
        ntype += 1
    cid, ids = ntype, {}
    for p in range(15):
        for t in range(28):
            if p in B[t]:
                continue
            cid += K * (1 + len(B[t])) + 1
            lits = list(map(int, cls[cid - 1].split()[:-1]))
            assert len(lits) == K and all(v > 15 * K for v in lits), ('layout', p, t)
            ids[(p, t)] = cid
    assert len(ids) == 330
    blocks = [('row', p, [c for c in ids if c[0] == p]) for p in range(15)] + \
             [('col', t, [c for c in ids if c[1] == t]) for t in range(28)]
    assert sum(len(b[2]) for b in blocks if b[0] == 'row') == 330 and sum(len(b[2]) for b in blocks if b[0] == 'col') == 330
    parsed = [list(map(int, l.split()[:-1])) for l in cls]
    tmpd = tempfile.mkdtemp(prefix='blockdrop_', dir=os.path.dirname(os.path.abspath(outcsv)))

    def one(b):
        kind, idx, cells = b
        rm = {ids[c] for c in cells}
        path = os.path.join(tmpd, f'{kind}{idx}.cnf')
        with open(path, 'w', newline='\n') as f:
            f.write(f'p cnf {nv} {len(cls) - len(rm)}\n')
            for i, l in enumerate(cls, 1):
                if i not in rm:
                    f.write(l + '\n')
        s = time.time()
        try:
            r = subprocess.run([SOLVER, '-q', path], capture_output=True, text=True, timeout=T, creationflags=0x4000)
            ans = {20: 'UNSAT', 10: 'SAT'}.get(r.returncode, f'rc{r.returncode}')
        except subprocess.TimeoutExpired:
            ans, r = 'TIMEOUT', None
        secs = time.time() - s
        chk = '-'
        if ans == 'SAT':
            val = {}
            for line in r.stdout.split('\n'):
                if line.startswith('v '):
                    for v in line.split()[1:]:
                        v = int(v)
                        if v:
                            val[abs(v)] = v > 0
            ok = len(val) == nv and all(any(val[abs(v)] == (v > 0) for v in c)
                                        for i, c in enumerate(parsed, 1) if i not in rm)
            chk = 'MODEL_OK' if ok else 'MODEL_BAD'
        os.remove(path)
        return kind, idx, len(cells), ans, secs, chk

    with open(outcsv, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['kind', 'index', 'cells', 'answer', 'secs', 'model_check'])
        with ThreadPool(P) as pool:
            for row in pool.imap_unordered(one, blocks):
                w.writerow(list(row[:4]) + [f'{row[4]:.2f}', row[5]])
                f.flush()
    os.rmdir(tmpd)
    R = list(csv.DictReader(open(outcsv)))
    nr = sum(1 for r in R if r['kind'] == 'row' and r['model_check'] == 'MODEL_OK')
    nc = sum(1 for r in R if r['kind'] == 'col' and r['model_check'] == 'MODEL_OK')
    print(f'needed rows {nr}/15 needed cols {nc}/28 lower bound {max(nr, nc)} '
          f'unsat {sum(r["answer"] == "UNSAT" for r in R)} timeout {sum(r["answer"] == "TIMEOUT" for r in R)} '
          f'model_bad {sum(r["model_check"] == "MODEL_BAD" for r in R)}')


if __name__ == '__main__':
    main()
