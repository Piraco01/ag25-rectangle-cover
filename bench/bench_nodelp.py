"""Fixed benchmark suite for nodelp (node LP). Piraco01 with Claude, 2026-12-13. See BENCH.md.

  python -I bench_nodelp.py EXE LABEL [--sets N1,N2,N3,N4,N5,S] [--threads 4]

Every set runs with the same conditions: THREADS worker threads (cores file), BelowNormal priority, no console
window, one run per set. For each set it records wall time, setup time (the tool's "setup X s" line), node time
(wall minus setup), nodes per core-second, peak private memory, the RESULT line, and the identity check against the
v18 reference outputs in ref_v18/ (status and LP value per node; certificate block per node). Results go to
out/LABEL/ and one row per set is appended to RESULTS.tsv. The machine's other core users (D:/pnp/runs/CORES.md rows
with cores > 0) are recorded with each row, since a busy machine slows every number.
Exit code 0 only if every identity check that applies passes and the real-cover set has 0 violations.
"""
import argparse, datetime, hashlib, os, re, subprocess, sys, time
import psutil

HERE = os.path.dirname(os.path.abspath(__file__))
SETS = {   # id: (node file, reference name or None, cap seconds, what it measures)
    'N1': ('nodes/open33.nodes', 'open33', 1800, 'area 49, our 33 open profiles (floor 669): small setup, hard LPs'),
    'N2': ('nodes/coolman26.nodes', 'coolman26', 1800, 'area 49, coolman-377 26 profiles (floor 679): tiny setup'),
    'N3': ('nodes/c50_a13.nodes', 'c50_a13', 3600, 'area 50 a = 13 (floor 679), 378 nodes'),
    'N4': ('nodes/c50_a14.nodes', 'c50_a14', 3600, 'area 50 a = 14 (floor 679), 15 nodes: setup-heavy'),
    'N5': ('nodes/a54_a2.nodes', None, 900, 'area 54 a = 2 (floor 670), 65 nodes: the setup wall (capped 900 s)'),
}
REAL = ['r%02d' % i for i in range(20) if i != 18]   # r18 is outside the packing range (as for v12, v15, v18)


def sha16(p):
    return hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]


def results(path):
    d = {}
    if os.path.exists(path):
        for l in open(path):
            m = re.search(r'"id":"([^"]+)".*?"status":"(\w+)","value":([-\d.naif]+)', l)
            if m: d[m.group(1)] = (m.group(2), m.group(3))
    return d


def certs(path):
    d, cur = {}, None
    if os.path.exists(path):
        for l in open(path, encoding='utf-8').read().splitlines():
            if l.startswith('NODECERT'): cur = l; d[cur] = []
            if cur: d[cur].append(l)
    return d


def busy():
    p = 'D:/pnp/runs/CORES.md'
    if not os.path.exists(p): return 'unknown'
    out = []
    for l in open(p, encoding='utf-8'):
        c = [x.strip() for x in l.split('|')]
        if len(c) > 5 and c[4].isdigit() and int(c[4]) > 0: out.append('%s:%s' % (c[1][:30], c[4]))
    return '; '.join(out) or 'none'


def run(exe, nodes, outp, threads, cap):
    cf = outp + '.cores'; open(cf, 'w').write(str(threads))
    err = open(outp + '.err', 'w'); t0 = time.time()
    p = subprocess.Popen([exe, 'solve', nodes, cf, outp + '.jsonl'], stderr=err, stdout=subprocess.DEVNULL,
                         creationflags=0x4000 | 0x08000000)
    pp = psutil.Process(p.pid); peak = 0.0; why = 'exit'
    while p.poll() is None:
        try: peak = max(peak, pp.memory_info().private / 2**30)
        except psutil.Error: pass
        if time.time() - t0 > cap: why = 'cap %d s' % cap; p.kill(); break
        time.sleep(1)
    p.wait(); err.close()
    return time.time() - t0, peak, p.returncode, why, open(outp + '.err').read()


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('exe'); ap.add_argument('label')
    ap.add_argument('--sets', default='N1,N2,N3,N4,N5,S'); ap.add_argument('--threads', type=int, default=4)
    a = ap.parse_args()
    exe = os.path.abspath(a.exe); out = os.path.join(HERE, 'out', a.label); os.makedirs(out, exist_ok=True)
    tsv = os.path.join(HERE, 'RESULTS.tsv')
    if not os.path.exists(tsv):
        open(tsv, 'w', newline='\n').write('when\tlabel\texe_sha16\tset\tthreads\tnodes\tdone\twall_s\tsetup_s\tnode_s\t'
                                         'nodes_per_core_s\tpeak_gb\tidentity\tend\tother_core_users\n')
    ok = True; esha = sha16(exe)
    for s in a.sets.split(','):
        when = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
        if s == 'S':
            viol = done = 0; wall = 0.0; peak = 0.0; bad = []
            for r in REAL:
                w, pk, rc, why, e = run(exe, os.path.join(HERE, 'nodes/realcover', r + '.nodes'), os.path.join(out, 'real_' + r), a.threads, 600)
                wall += w; peak = max(peak, pk)
                m = re.search(r'RESULT nodes (\d+):.*?real-cover violations (\d+)', e)
                if rc != 0 or not m: bad.append(r); continue
                done += int(m.group(1)); viol += int(m.group(2))
            ident = 'PASS' if not bad and viol == 0 else 'FAIL (violations %d, failed %s)' % (viol, ','.join(bad) or '-')
            ok &= ident == 'PASS'
            row = [when, a.label, esha, 'S', a.threads, done, done, '%.1f' % wall, '', '', '', '%.2f' % peak, ident, 'exit', busy()]
        else:
            nf, ref, cap, _ = SETS[s]; base = os.path.join(out, s)
            wall, peak, rc, why, e = run(exe, os.path.join(HERE, nf), base, a.threads, cap)
            m = re.search(r'^setup ([\d.]+)s, (\d+) nodes', e, re.M); setup = float(m.group(1)) if m else None
            total = int(m.group(2)) if m else 0
            got = results(base + '.jsonl'); done = len(got)
            node_s = wall - setup if setup is not None else None
            rate = done / (wall * a.threads) if wall > 0 else 0
            if ref:
                rr = results(os.path.join(HERE, 'ref_v18', ref + '.jsonl'))
                same = sum(rr[k] == got.get(k) for k in rr)
                cs = certs(os.path.join(HERE, 'ref_v18', ref + '.jsonl.certs')) == certs(base + '.jsonl.certs')
                ident = 'PASS' if same == len(rr) and done == len(rr) and cs else 'FAIL (%d/%d results, certs %s)' % (same, len(rr), 'same' if cs else 'differ')
                ok &= ident == 'PASS'
            else:
                ident = 'no reference'
            row = [when, a.label, esha, s, a.threads, total, done, '%.1f' % wall, '' if setup is None else '%.1f' % setup,
                   '' if node_s is None else '%.1f' % node_s, '%.3f' % rate, '%.2f' % peak, ident, why if rc == 0 or why != 'exit' else 'rc %d' % rc, busy()]
        open(tsv, 'a', newline='\n').write('\t'.join(str(x) for x in row) + '\n')
        print('\t'.join(str(x) for x in row), flush=True)
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
