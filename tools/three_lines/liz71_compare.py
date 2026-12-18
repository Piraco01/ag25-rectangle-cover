"""liz71_compare.py v1 (2026-12-18). Compare lizthegrey's 71-code table for hub piece 4c19f9757d9a
(gist 9bc4bd1b990dd80df997bd7deb1209c5, fc_codes_orbits.md) with our checked K = 12 three-line record (cert12).

For every code: is each of its profiles, up to permuting the three lines, refuted in our record by a whole run or a
complete 961-piece split with every piece LRAT_VERIFIED (cert12_record.refuted_groups), or by the 18 leader roots of
(0,0,0,3,3,3,3) in results/cert12/lizenc (all LRAT_VERIFIED)? Prints one line per code they list as unresolved, with
our certificate group, its piece count, total LRAT bytes and solver hours.
Usage: python -I tools/three_lines/liz71_compare.py <path to fc_codes_orbits.md>   (run from the bundle root)
"""
import csv, importlib.util, itertools, re, sys

TM3 = [1, 2, 4, 3, 5, 6, 7]          # type order (1, 2, 3, 12, 13, 23, 123), same as lizthegrey's profile order
B = 'results/cert12/base'
RUNS = [('cert12', 'cert12/cert12_2b.jobs'), ('k12v3', 'k12v3/k12v3.jobs'), ('k12v3b', 'k12v3b/k12v3b.jobs'),
        ('k12v3c', 'k12v3c/k12v3c.jobs'), ('k12tr', 'k12tr/k12tr.jobs')]

def img(P, pi):
    w = [0] * 7
    for t in range(7):
        m = sum(1 << pi[i] for i in range(3) if TM3[t] >> i & 1)
        w[TM3.index(m)] += P[t]
    return tuple(w)

def main(table):
    spec = importlib.util.spec_from_file_location('cr', 'tools/three_lines/cert12_record.py')
    cr = importlib.util.module_from_spec(spec); sys.argv = sys.argv[:1]; spec.loader.exec_module(cr)
    src = {}
    for lab, jf in RUNS:
        rf = f'{B}/{lab}/w/results.csv'
        out, _ = cr.refuted_groups(f'{B}/{jf}', rf, lab)
        rows = list(csv.DictReader(open(rf)))
        for P, cs in out.items():
            for c in cs:
                if c['K'] != 12:
                    continue
                g = c['group']
                rs = {r['id']: r for r in rows if (r['id'] == g or r['id'].startswith(g + '_'))
                      and r['answer'] == 'UNSAT' and r['check'] == 'LRAT_VERIFIED'}
                src.setdefault(tuple(P), []).append((f'{lab}/{g}', len(rs), sum(int(r['proof_bytes']) for r in rs.values()),
                                                     sum(float(r['solve_s']) for r in rs.values())))
    L = list(csv.reader(open('results/cert12/lizenc/t01_results_raw.csv')))[1:]
    assert len(L) == 18 and all(r[10] == 'UNSAT' and r[12] == 'LRAT_VERIFIED' for r in L)
    src.setdefault((0, 0, 0, 3, 3, 3, 3), []).append(('lizenc/t01 (cnf7, 18 leader roots)', 18,
                                                        sum(int(r[16]) for r in L), sum(float(r[11]) for r in L)))
    cl = {}
    for P, s in src.items():
        for pi in itertools.permutations(range(3)):
            cl.setdefault(img(P, pi), (P, s))
    rows, rep = [], {}
    for l in open(table, encoding='utf-8'):
        m = re.match(r'\|\s*(\d{6})\s*\|\s*([\d,]+)\s*\|\s*([\d,]+)\s*\|\s*(\w*)\s*\|\s*(\w*)\s*\|\s*(.*?)\s*\|\s*$', l)
        if not m:
            continue
        P = tuple(map(int, m.group(3).split(',')))
        rows.append((m.group(1), P))
        if m.group(4) == 'yes':
            rep[m.group(1)] = (P, m.group(6))
    codes = sorted({c for c, _ in rows})
    unres = [c for c in codes if 'UNSAT' not in rep[c][1]]
    cov = {c: all(P in cl for cc, P in rows if cc == c) for c in codes}
    print(f'codes {len(codes)}, profiles {len(rows)}; unresolved in their table: {len(unres)} codes, '
          f'{sum(1 for c, _ in rows if c in unres)} profiles')
    print(f'codes with every profile in our checked K=12 record (up to line permutation): {sum(cov.values())} of {len(codes)}')
    print('code | their representative | our refuted profile | our certificate | pieces | LRAT GB | solver h')
    tb = th = 0
    for c in unres:
        P = rep[c][0]
        if P not in cl:
            print(c, '|', P, '| NOT IN OUR RECORD'); continue
        Q, s = cl[P]; g, n, b, h = s[0]
        tb += b; th += h
        print(f'{c} | {P} | {Q} | {g} | {n} | {b/1e9:.1f} | {h/3600:.1f}')
    print(f'total for the {len(unres)} unresolved codes: {tb/1e9:.1f} GB LRAT, {th/3600:.1f} solver hours')

if __name__ == '__main__':
    main(sys.argv[1])
