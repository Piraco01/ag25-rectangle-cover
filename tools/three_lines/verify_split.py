"""verify_split.py (ours, Piraco01 with Claude, 2026-12-15): check a tl3sat v3 split result for one profile.

Usage: python -I verify_split.py <tl3sat_v3.exe> <jobs file> <results.csv> [regen]

Checks, exactly:
  1. the jobs file has one job per (Sa, Sb) in 1..31 x 1..31 (961), all with the same profile, K, tau and sym;
  2. results.csv has a line for every one of those ids;
  3. the verdict: either every piece is UNSAT with LRAT_VERIFIED (profile refuted), or some piece is SAT with
     COVER_OK and uncovered 0 (profile feasible). Anything else (UNKNOWN, LRAT_FAILED, COVER_BAD, missing) = open;
  4. with "regen": every piece's CNF is regenerated with the given exe and its sha16 compared with results.csv.
Exhaustiveness of the 961 pieces and the soundness of the symmetry rows are argued in tl3sat.cpp (v3 header) and
tested by its "group" and "symtest" commands; this script checks that the run covered every piece.
"""
import sys, csv, subprocess, hashlib, os, tempfile

def main():
    exe, jobs_fn, res_fn = sys.argv[1:4]
    regen = len(sys.argv) > 4 and sys.argv[4] == 'regen'
    jobs = {}
    for line in open(jobs_fn, encoding='utf-8'):
        if not line.strip() or line.startswith('#'):
            continue
        jid, t, K, prof, spl = line.split()
        tau, a, b, sym = map(int, spl.split(':'))
        jobs[jid] = (int(t), int(K), prof, tau, a, b, sym)
    keys = {(v[4], v[5]) for v in jobs.values()}
    heads = {(v[0], v[1], v[2], v[3], v[6]) for v in jobs.values()}
    assert len(jobs) == 961 and keys == {(a, b) for a in range(1, 32) for b in range(1, 32)}, 'pieces not exhaustive'
    assert len(heads) == 1, 'pieces disagree on profile / K / tau / sym'
    t, K, prof, tau, sym = next(iter(heads))
    rows = {r['id']: r for r in csv.DictReader(open(res_fn, encoding='utf-8'))}
    missing = [j for j in jobs if j not in rows]
    unsat = sat = other = 0
    for j in jobs:
        r = rows.get(j)
        if r is None:
            continue
        if r['answer'] == 'UNSAT' and r['check'] == 'LRAT_VERIFIED':
            unsat += 1
        elif r['answer'] == 'SAT' and r['check'] == 'COVER_OK' and r['cover_uncovered'] == '0':
            sat += 1
        else:
            other += 1
    bad_regen = 0
    if regen:
        with tempfile.TemporaryDirectory() as d:
            for j, (t_, K_, p_, tau_, a, b, s_) in jobs.items():
                if j not in rows:
                    continue
                jf = os.path.join(d, 'one.jobs'); fn = os.path.join(d, 'x.cnf')
                # the cnf command has no split argument, so regenerate through a one-job file and the "cnfjob" command
                out = subprocess.run([exe, "cnfjob", f"{j} {t_} {K_} {p_} {tau_}:{a}:{b}:{s_}", fn], capture_output=True, text=True)
                h = hashlib.sha256(open(fn, 'rb').read()).hexdigest()[:16]
                if h != rows[j]['cnf_sha16']:
                    bad_regen += 1
    if sat:
        verdict = 'FEASIBLE (a piece is SAT and its cover checks)'
    elif unsat == 961:
        verdict = 'REFUTED (all 961 pieces UNSAT, every proof verified)'
    else:
        verdict = 'OPEN'
    print(f'profile {prof} K {K} tau {tau} sym {sym}: pieces 961, results {961 - len(missing)}, UNSAT verified {unsat}, '
          f'SAT checked {sat}, other {other}, missing {len(missing)}' + (f', CNF regen mismatches {bad_regen}' if regen else ''))
    print('VERDICT:', verdict if not (regen and bad_regen) else 'CNF MISMATCH')

if __name__ == '__main__':
    main()
