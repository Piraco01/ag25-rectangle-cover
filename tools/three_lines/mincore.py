"""mincore.py v1 (2026-12-18, Claude with Piraco01). Shrink a cell core of a cnf7 instance to an irreducible one.

Start from the cells coremap.py found. For each cell in turn: remove its cover clause (with the cells already removed)
and solve with CaDiCaL (time cap T s). UNSAT: the cell stays removed. SAT or timeout: it stays in. The result is
irreducible against single removals among the tested cells (a timeout makes it "irreducible within T"). The final set is
re-solved with text LRAT and checked by lrat-check; only "c VERIFIED" counts.

usage: python -I mincore.py CNF CORECELLS.txt OUTDIR T [SOLVER CHECKER]
  CORECELLS.txt: coremap.py output (lines "C p t"). Writes OUTDIR/min.txt (cells and the verdict) and OUTDIR/min.cnf."""
import os, subprocess, sys, time

B = []
for m in range(5):
    for c in range(5):
        B.append(sorted({x + 3 * ((m * x + c) % 5) for x in range(3)}))
B += [sorted({x + 3 * y for y in range(5)}) for x in range(3)]
SOLVER = 'D:/pnp/runs/symsearch/sat/tools/cadical_stack1g.exe'
CHECKER = 'D:/pnp/ext/drat-trim-build/lrat-check.exe'


def cover_ids(K, ntype):
    cid, ids = ntype, {}
    for p in range(15):
        for t in range(28):
            if p in B[t]:
                continue
            cid += K * (1 + len(B[t])) + 1
            ids[(p, t)] = cid
    return ids


def write(path, hdr, cls, ids, keep):
    rm = {i for c, i in ids.items() if c not in keep}
    with open(path, 'w', newline='\n') as f:
        f.write(f'p cnf {hdr[2]} {len(cls) - len(rm)}\n')
        for i, l in enumerate(cls, 1):
            if i not in rm:
                f.write(l + '\n')


def solve(path, T, lrat=None):
    args = [SOLVER, '-q'] + (['--lrat=true', '--binary=false', path, lrat] if lrat else [path])
    try:
        r = subprocess.run(args, stdout=subprocess.DEVNULL, timeout=T, creationflags=0x4000)
        return {20: 'UNSAT', 10: 'SAT'}.get(r.returncode, f'rc{r.returncode}')
    except subprocess.TimeoutExpired:
        return 'TIMEOUT'


def main():
    global SOLVER, CHECKER
    cnf, corefile, out, T = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4])
    if len(sys.argv) > 6:
        SOLVER, CHECKER = sys.argv[5], sys.argv[6]
    os.makedirs(out, exist_ok=True)
    L = open(cnf).read().split('\n')
    hdr = L[0].split()
    cls = [l for l in L[1:] if l]
    K = 12
    ntype = 0
    while all(abs(int(v)) <= 15 * K for v in cls[ntype].split()[:-1]):
        ntype += 1
    ids = cover_ids(K, ntype)
    for c, i in ids.items():  # layout check, as in coremap.py
        lits = list(map(int, cls[i - 1].split()[:-1]))
        assert len(lits) == K and all(v > 15 * K for v in lits), ('layout', c, i)
    core = [tuple(map(int, l.split()[1:3])) for l in open(corefile) if l.startswith('C ')]
    keep = set(core)
    log = open(os.path.join(out, 'steps.txt'), 'w', newline='\n')
    tmp = os.path.join(out, 'try.cnf')
    t0 = time.time()
    for c in sorted(core):
        trial = keep - {c}
        write(tmp, hdr, cls, ids, trial)
        s = time.time()
        a = solve(tmp, T)
        log.write(f'drop {c[0]},{c[1]} -> {a} {time.time() - s:.2f}s\n'); log.flush()
        if a == 'UNSAT':
            keep = trial
    final = os.path.join(out, 'min.cnf')
    write(final, hdr, cls, ids, keep)
    lrat = os.path.join(out, 'min.lrat')
    a = solve(final, None, lrat)
    chk = 'NOT_RUN'
    if a == 'UNSAT':
        r = subprocess.run([CHECKER, final, lrat], capture_output=True, text=True)
        chk = 'LRAT_VERIFIED' if (r.returncode == 0 and 'c VERIFIED' in r.stdout and 'NOT VERIFIED' not in r.stdout) else 'LRAT_FAILED'
    with open(os.path.join(out, 'min.txt'), 'w', newline='\n') as f:
        f.write(f'start {len(core)} final {len(keep)} answer {a} check {chk} cap {T}s total {time.time() - t0:.1f}s\n')
        for p, t in sorted(keep):
            f.write(f'C {p} {t}\n')
    print(f'start {len(core)} final {len(keep)} answer {a} check {chk} total {time.time() - t0:.1f}s')


if __name__ == '__main__':
    main()
