"""needcells.py v1 (2026-12-18, Claude with Piraco01). Cells that every core of a cnf7 instance must contain.

For each of the 330 zero cells of a cnf7 instance (lizthegrey's cnf7.py, gist 7b9a8330): remove only that cell's cover
clause and solve (CaDiCaL, time cap T s). If the result is SAT, the model is checked against EVERY clause of the reduced
CNF (exact, in Python); a checked SAT means no refutation can avoid that cell, so it lies in every core (a "needed"
cell). UNSAT or TIMEOUT: not needed / unknown. The number of needed cells is a proven lower bound on the size of any cell
core (given the checked models), for this encoding.

usage: python -I needcells.py CNF OUTCSV T P [SOLVER]     (P parallel single-thread solves, BelowNormal)
Output CSV: p,t,answer,secs,model_check"""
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
    parsed = [list(map(int, l.split()[:-1])) for l in cls]
    tmpd = tempfile.mkdtemp(prefix='needcells_', dir=os.path.dirname(os.path.abspath(outcsv)))

    def one(cell):
        rm = ids[cell]
        path = os.path.join(tmpd, f'c{cell[0]}_{cell[1]}.cnf')
        with open(path, 'w', newline='\n') as f:
            f.write(f'p cnf {nv} {len(cls) - 1}\n')
            for i, l in enumerate(cls, 1):
                if i != rm:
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
            val = set()
            for line in r.stdout.split('\n'):
                if line.startswith('v '):
                    val.update(int(v) for v in line.split()[1:] if v != '0')
            assign = {abs(v): v > 0 for v in val}
            ok = len(assign) == nv
            if ok:
                for i, c in enumerate(parsed, 1):
                    if i == rm:
                        continue
                    if not any(assign[abs(v)] == (v > 0) for v in c):
                        ok = False
                        break
            chk = 'MODEL_OK' if ok else 'MODEL_BAD'
        os.remove(path)
        return cell, ans, secs, chk

    with open(outcsv, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['p', 't', 'answer', 'secs', 'model_check'])
        with ThreadPool(P) as pool:
            for cell, ans, secs, chk in pool.imap_unordered(one, sorted(ids)):
                w.writerow([cell[0], cell[1], ans, f'{secs:.2f}', chk])
                f.flush()
    os.rmdir(tmpd)
    R = list(csv.DictReader(open(outcsv)))
    need = sum(1 for r in R if r['answer'] == 'SAT' and r['model_check'] == 'MODEL_OK')
    bad = sum(1 for r in R if r['model_check'] == 'MODEL_BAD')
    print(f'cells {len(R)} needed {need} unsat {sum(r["answer"] == "UNSAT" for r in R)} '
          f'timeout {sum(r["answer"] == "TIMEOUT" for r in R)} model_bad {bad}')


if __name__ == '__main__':
    main()
