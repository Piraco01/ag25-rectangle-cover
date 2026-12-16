# cert12_record.py v2 (2026-12-16; v1 + the cnf7 leader-root source): per-case certificate record for "four lines need 13" (hub 11ebbf1c29b3,
# lizthegrey's split: two-line table, three lines need 12, 187 three-line profiles, 83 four-line cases).
# Authors and roles:
#   - The statement, the type cases, the trace argument and the certificate route: lizthegrey (#222671,
#     discussioncomment-20429316 and 20429558). The request to record the omitted line AND the retained line order:
#     coolman-377 (20446145). Four-line symmetry group (8 permutations keeping {0,3},{1,2}): ours (sym4.py), verified
#     on the hub by TheLarkInn (73fc2ebbc334).
#   - The cross encoder cnf7.py (orb6, 600 maps, leader roots) used for one K = 12 profile: lizthegrey (gist
#     7b9a8330, shared in discussioncomment-20453746); read in full and validated by us before use (lizenc/).
#   - This script: Claude (AI), working with Piraco01. Reads only our own job lists and results tables.
#
# What it does (exact integer arithmetic, no floating point):
#   1. Reads every three-line run at K = 11 and K = 12 and every two-line / four-line run, keeping only rows with
#      answer UNSAT and check LRAT_VERIFIED. A whole run refutes its profile; a split refutes its profile only if every
#      one of its 961 pieces (i, j in 1..31) is listed in the job file and verified.
#   2. Three lines need 12: the S3-closure of the 2,290 verified K = 11 orbits must be all 12,376 profiles of sum 11.
#   3. For each of the 83 four-line cases (80 direct + 3 extras) and each omitted line o, the trace on the other three
#      lines IN INCREASING ORDER (the retained order) is computed. It is refuted if its sum <= 11 (three lines need 12,
#      with a dominating K = 11 profile and map cited) or if it equals the image of a refuted K = 12 profile P under a
#      line map pi (P's line i -> retained position pi[i]); every such (P, pi, certificate) is listed.
#   4. A case is SETTLED if it has a verified whole four-line run or at least one refuted trace. Pending pieces are
#      listed, never counted as done.
# Usage: python -I cert12_record.py OUTDIR [BASE [CNF7]]   BASE: folder with the job lists and results (default: our
#   run folder; the bundle ships a copy as results/cert12/base); CNF7: path to lizthegrey's cnf7.py (sha256 72a50d78...)
import csv, itertools, os, sys

BASE = sys.argv[2] if len(sys.argv) > 2 else 'D:/pnp/runs/three_lines'
TM = [1, 2, 4, 8, 3, 5, 9, 6, 10, 12, 7, 11, 13, 14, 15]   # four-line types 0 1 2 3 01 02 03 12 13 23 012 013 023 123 0123
TM3 = [1, 2, 4, 3, 5, 6, 7]                                   # three-line types 1 2 3 12 13 23 123
IDX3 = {m: i for i, m in enumerate(TM3)}
S3 = list(itertools.permutations(range(3)))

def parse_prof(s):
    s = s.strip()
    if s == '-' or s == '':
        return None
    return tuple(int(x) for x in s.replace(':', ',').split(','))

def read_jobs(path):
    jobs = []
    with open(path, encoding='utf-8') as f:
        for line in f:
            if not line.strip() or line.startswith('#'):
                continue
            p = line.split()
            jobs.append({'id': p[0], 't': int(p[1]), 'K': int(p[2]), 'prof': parse_prof(p[3]),
                         'split': p[4] if len(p) > 4 else None, 'file': path})
    return jobs

def read_ok(path):
    ok, bad = {}, {}
    with open(path, encoding='utf-8', newline='') as f:
        for r in csv.DictReader(f):
            if r['answer'] == 'UNSAT' and r['check'] == 'LRAT_VERIFIED':
                ok[r['id']] = r
            else:
                bad[r['id']] = r
    return ok, bad

def img3(P, pi):
    w = [0] * 7
    for t in range(7):
        m = 0
        for i in range(3):
            if TM3[t] >> i & 1:
                m |= 1 << pi[i]
        w[IDX3[m]] += P[t]
    return tuple(w)

def refuted_groups(jobfile, resfile, label):
    """Return {profile: [cert dicts]} for profiles refuted by a whole run or a complete verified split,
    and a list of pending/failed groups."""
    jobs = read_jobs(jobfile)
    ok, bad = read_ok(resfile)
    out, pending = {}, []
    groups = {}
    for j in jobs:
        if j['split'] is None:
            key = (j['id'],)
        else:
            key = (j['id'].rsplit('_', 2)[0], j['prof'], j['K'])
        groups.setdefault(key, []).append(j)
    for key, js in groups.items():
        prof, K = js[0]['prof'], js[0]['K']
        assert all(x['prof'] == prof and x['K'] == K for x in js), key
        if js[0]['split'] is None:
            assert len(js) == 1
            j = js[0]
            if j['id'] in ok:
                r = ok[j['id']]
                out.setdefault(prof, []).append({'src': label, 'group': j['id'], 'kind': 'whole', 'pieces': 1,
                                                  'K': K, 'proof_sha16': r['proof_sha16'], 'cnf_sha16': r['cnf_sha16']})
            else:
                pending.append((label, j['id'], K, prof, 'whole', 0, 1))
        else:
            ij = set()
            for x in js:
                f = x['split'].split(':')
                ij.add((int(f[1]), int(f[2])))
            assert len(js) == 961 and ij == {(i, j) for i in range(1, 32) for j in range(1, 32)}, (key, len(js))
            done = [x for x in js if x['id'] in ok]
            if len(done) == 961:
                out.setdefault(prof, []).append({'src': label, 'group': key[0], 'kind': 'split961', 'pieces': 961,
                                                  'K': K, 'proof_sha16': '', 'cnf_sha16': ''})
            else:
                missing = sorted(x['id'] for x in js if x['id'] not in ok)
                pending.append((label, key[0], K, prof, 'split961', len(done), 961, missing))
    return out, pending

def main():
    outdir = sys.argv[1]
    os.makedirs(outdir, exist_ok=True)
    log = []
    def say(s):
        print(s); log.append(s)

    # --- three lines, K = 11 -----------------------------------------------------------------------------------
    k11, k11p = refuted_groups(f'{BASE}/k11.jobs', f'{BASE}/k11/results.csv', 'k11')
    assert not k11p, k11p
    closure11 = {}
    for P, certs in k11.items():
        assert sum(P) == 11
        for pi in S3:
            closure11.setdefault(img3(P, pi), (P, pi, certs[0]['group']))
    all11 = [v for v in itertools.product(range(12), repeat=7) if sum(v) == 11]
    assert len(all11) == 12376
    missing11 = [v for v in all11 if v not in closure11]
    say(f'three lines need 12: {len(k11)} verified K=11 orbits, S3-closure {len(closure11)} of 12376 sum-11 profiles; missing {len(missing11)}')
    assert not missing11

    # --- three lines, K = 12: every source ------------------------------------------------------------------------
    sources = [
        ('cert12', f'{BASE}/cert12/cert12_2b.jobs', f'{BASE}/cert12/w/results.csv'),
        ('k12v3', f'{BASE}/k12v3/k12v3.jobs', f'{BASE}/k12v3/w/results.csv'),
        ('k12v3b', f'{BASE}/k12v3b/k12v3b.jobs', f'{BASE}/k12v3b/w/results.csv'),
        ('k12v3c', f'{BASE}/k12v3c/k12v3c.jobs', f'{BASE}/k12v3c/w/results.csv'),
        ('k12tr', f'{BASE}/k12tr/k12tr.jobs', f'{BASE}/k12tr/w/results.csv'),
    ]
    ref12, pend12 = {}, []
    for label, jf, rf in sources:
        r, p = refuted_groups(jf, rf, label)
        for P, c in r.items():
            assert sum(P) == 12, (label, P)
            ref12.setdefault(P, []).extend(c)
        pend12.extend(p)
        say(f'{label}: refuted K=12 profiles {len(r)}; pending groups {len(p)}')
    # --- lizthegrey's cnf7.py (orb6 cross encoding) with the leader roots pinned: a profile is refuted only if the
    # encoder file is the one read and validated (sha256 prefix), the pinned roots are EXACTLY the leader list the
    # encoder computes for that profile and root type, and every root is UNSAT with LRAT verified.
    LIZ_ENC = sys.argv[3] if len(sys.argv) > 3 else 'D:/pnp/downloads/liz_gist_7b9a_20261216T16/cnf7.py'
    LIZ_SHA = '72a50d7864ac3ded'   # sha256 prefix of the cnf7.py we read and validated (gist 7b9a8330)
    for label, rf in [('lizenc', f'{BASE}/lizenc/t01/results_clean.csv')]:
        if not os.path.exists(rf):
            continue
        import hashlib, importlib.util
        assert hashlib.sha256(open(LIZ_ENC, 'rb').read()).hexdigest()[:16] == LIZ_SHA, 'cnf7.py changed'
        spec = importlib.util.spec_from_file_location('cnf7', LIZ_ENC); c7 = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(c7)
        by = {}
        with open(rf, encoding='utf-8', newline='') as f:
            for r in csv.DictReader(f):
                by.setdefault((parse_prof(r['profile']), int(r['rt'])), []).append(r)
        for (P, rt), rs in by.items():
            ty = [TM3[i] for i, k in enumerate(P) for _ in range(k)]
            want = {f'{S:04x}' for S in c7.leaders(ty, rt)}
            have = {r['fix'] for r in rs if r['answer'] == 'UNSAT' and r['check'] == 'LRAT_VERIFIED'}
            if have == want and len(rs) == len(want):
                ref12.setdefault(P, []).append({'src': label, 'group': f't01 cnf7 orb6 rt{rt}', 'kind': f'leaders{len(want)}',
                                                 'pieces': len(want), 'K': sum(P), 'proof_sha16': '', 'cnf_sha16': ''})
                say(f'{label}: {P} refuted by cnf7 orb6 root type {rt}: {len(want)}/{len(want)} leader roots verified')
            else:
                pend12.append((label, f'cnf7 rt{rt}', sum(P), P, 'leaders', len(have & want), len(want), sorted(want - have)))
                say(f'{label}: {P} NOT refuted: {len(have & want)}/{len(want)} leader roots verified; extra {sorted(have - want)}')
    closure12 = {}
    for P, certs in ref12.items():
        for pi in S3:
            closure12.setdefault(img3(P, pi), []).append((P, pi))
    say(f'K=12 refuted profiles (all sources) {len(ref12)}, S3-closure {len(closure12)}')

    # --- two lines (cert12_two) and the fl4enum input tables, from our verified rows only ------------------------------
    two_jobs = read_jobs(f'{BASE}/cert12_two/two.jobs')
    two_ok, _ = read_ok(f'{BASE}/cert12_two/w/results.csv')
    two_ref = set()
    for j in two_jobs:
        if j['id'] not in two_ok:
            continue
        if j['prof'] is None:           # t2_k7: no cover of two lines with 7 rectangles -> every profile of sum <= 7
            assert j['K'] == 7
            two_ref.update(v for v in itertools.product(range(8), repeat=3) if sum(v) == 7)
        else:
            assert sum(j['prof']) == j['K']
            two_ref.add(j['prof'])
    say(f'two lines: {len(two_ref)} refuted profiles from verified cert12_two rows (t2_k7 gives the 36 of sum 7)')
    with open(os.path.join(outdir, 'fl4_two_ours.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('# two-line profiles refuted by our verified cert12_two rows\n')
        f.write(''.join(','.join(map(str, v)) + '\n' for v in sorted(two_ref)))
    with open(os.path.join(outdir, 'fl4_three_ours.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('# three-line profiles refuted: all 12,376 of sum 11 (k11 closure) + K=12 profiles (verified, all sources)\n')
        f.write(''.join(','.join(map(str, v)) + '\n' for v in sorted(all11)))
        f.write(''.join(','.join(map(str, v)) + '\n' for v in sorted(ref12)))

    # --- four-line cases --------------------------------------------------------------------------------------------
    cases = []
    with open(f'{BASE}/v4test/direct_cases.txt', encoding='utf-8') as f:
        for line in f:
            if line.strip() and not line.startswith('#'):
                cases.append(('direct', parse_prof(line)))
    for j in read_jobs(f'{BASE}/cert12_four3/four3.jobs'):
        cases.append((j['id'], j['prof']))
    assert len(cases) == 83 and len({c[1] for c in cases}) == 83
    four_jobs = read_jobs(f'{BASE}/cert12_four/four.jobs')
    four_ok, _ = read_ok(f'{BASE}/cert12_four/w/results.csv')
    whole4 = {}
    jobid4 = {}
    for j in four_jobs:
        if j['split'] is None:
            jobid4[j['prof']] = j['id']
            if j['id'] in four_ok:
                whole4[j['prof']] = four_ok[j['id']]
        else:
            jobid4.setdefault(j['prof'], j['id'].rsplit('_', 2)[0] + ' (split, stopped)')

    rows, summary = [], {'direct_run': 0, 'trace': 0, 'both': 0, 'pending': 0}
    pend_need = set()
    for n, (origin, v) in enumerate(cases):
        assert len(v) == 15 and sum(v) == 12
        cid = f'case{n:02d}'
        refs = []
        if v in whole4:
            r = whole4[v]
            refs.append({'how': 'direct four-line run', 'omitted': '', 'retained': '', 'trace': '',
                         'P': '', 'map': '', 'cert': f"cert12_four/{r['id']} UNSAT LRAT_VERIFIED proof {r['proof_sha16']}"})
        open_traces = []
        for o in range(4):
            kept = [l for l in range(4) if l != o]
            w = [0] * 7
            for t in range(15):
                m3 = 0
                for pos, l in enumerate(kept):
                    if TM[t] >> l & 1:
                        m3 |= 1 << pos
                if m3:
                    w[IDX3[m3]] += v[t]
            w = tuple(w)
            s = sum(w)
            if s <= 11:
                # dominating sum-11 profile: raise the last coordinate, then cite its K = 11 orbit
                u = list(w); u[6] += 11 - s; u = tuple(u)
                P, pi, g = closure11[u]
                assert all(a <= b for a, b in zip(w, img3(P, pi)))
                refs.append({'how': 'trace, three lines need 12', 'omitted': o, 'retained': ' '.join(map(str, kept)),
                             'trace': ','.join(map(str, w)), 'P': ','.join(map(str, P)), 'map': ''.join(map(str, pi)),
                             'cert': f'k11/{g} (and the full K=11 table)'})
            elif w in closure12:
                seenP = set()
                for P, pi in closure12[w]:
                    assert img3(P, pi) == w
                    if P in seenP:      # P symmetric: one map per (trace, P) is enough
                        continue
                    seenP.add(P)
                    for c in ref12[P]:
                        refs.append({'how': 'trace, refuted K=12 profile', 'omitted': o,
                                     'retained': ' '.join(map(str, kept)), 'trace': ','.join(map(str, w)),
                                     'P': ','.join(map(str, P)), 'map': ''.join(map(str, pi)),
                                     'cert': f"{c['src']}/{c['group']} {c['kind']} ({c['pieces']} verified)"})
            else:
                open_traces.append((o, w))
        has_direct = any(r['how'].startswith('direct') for r in refs)
        has_trace = any(r['how'].startswith('trace') for r in refs)
        if has_direct and has_trace:
            summary['both'] += 1
        elif has_direct:
            summary['direct_run'] += 1
        elif has_trace:
            summary['trace'] += 1
        else:
            summary['pending'] += 1
            for o, w in open_traces:
                pend_need.add(w)
        for r in refs or [{'how': 'PENDING', 'omitted': '', 'retained': '', 'trace': '', 'P': '', 'map': '', 'cert': ''}]:
            rows.append({'case_id': cid, 'origin': origin, 'case': ','.join(map(str, v)),
                         'f12_job': jobid4.get(v, ''), **r})
    with open(os.path.join(outdir, 'four_line_cases_record.csv'), 'w', encoding='utf-8', newline='\n') as f:
        w = csv.DictWriter(f, fieldnames=['case_id', 'origin', 'case', 'f12_job', 'how', 'omitted', 'retained', 'trace',
                                          'P', 'map', 'cert'], lineterminator='\n')
        w.writeheader(); w.writerows(rows)
    say(f"four-line cases 83: settled by direct run only {summary['direct_run']}, by trace only {summary['trace']}, "
        f"by both {summary['both']}, PENDING {summary['pending']}")
    for w in sorted(pend_need):
        say(f'  pending case needs a refuted trace like {w}')
    for p in pend12:
        if p[0] in ('k12tr', 'cert12', 'lizenc'):
            say(f'  pending group {p[0]}/{p[1]} {p[3]}: {p[5]}/{p[6]} verified; missing {p[7] if len(p) > 7 else ""}')
    with open(os.path.join(outdir, 'record_summary.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(log) + '\n')

if __name__ == '__main__':
    main()
