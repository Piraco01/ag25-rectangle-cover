# symrun v1 (2026-12-12, Piraco01 with Claude): orchestrates one symmetric-cover question end to end (Python only
# orchestrates; the heavy work is in symv2.exe, symcheck.exe, CaDiCaL and the LRAT checkers, all native).
# Idea of symmetric covers on this problem: motoki317 (#37904). Steps:
#   1. symv2: model, reductions, cases, per-case CNFs (cores file).
#   2. a greedy cover found by symv2 -> checksym.py -> SAT verdict.
#   3. symcheck: independent re-check of every reduction claim and every open CNF.
#   4. every open case: CaDiCaL (1 GiB-stack copy, text LRAT). SAT -> decode -> checksym -> SAT verdict.
#      UNSAT -> lratrenum -> lrat-check (Heule, C) AND leanchk (Lean's proved-sound checker); both must say VERIFIED.
#   5. verdict.json: the claim, every case's status, hashes of inputs, tools and proofs; LOG.prov line.
# usage: python -I symrun.py OUTDIR q "a b c d e f" SPLIT CORESFILE [CASE_SECONDS]
import sys, os, subprocess, json, time, hashlib, threading, gzip, shutil
sys.stdout.reconfigure(encoding='utf-8')
HERE = os.path.dirname(os.path.abspath(__file__))
FRAME = 'D:/pnp/.claude/skills/pequalnp/search/frame14'
CADICAL = 'D:/pnp/runs/symsearch/sat/tools/cadical_stack1g.exe'
LRATCHK = 'D:/pnp/ext/drat-trim-build/lrat-check.exe'
LEANCHK = 'D:/pnp/runs/symsearch/leanchk/.lake/build/bin/leanchk.exe'
BELOW = 0x00004000
out, q, mp, split, cores = sys.argv[1], sys.argv[2], sys.argv[3].split(), sys.argv[4], sys.argv[5]
csec = float(sys.argv[6]) if len(sys.argv) > 6 else 3600
os.makedirs(out, exist_ok=True)
log = open(os.path.join(out, 'run.log'), 'a', encoding='utf-8', buffering=1)
def say(s):
    line = time.strftime('%H:%M:%S ') + s; print(line, flush=True); log.write(line + '\n')
def sha(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()
def ncores():
    try: return max(1, int(open(cores).read().split()[0]))
    except Exception: return 1
def run(cmd, timeout=None, env=None):
    p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout, creationflags=BELOW, env=env)
    return p.returncode, p.stdout, p.stderr
tools = {n: sha(p)[:16] for n, p in [('symv2.exe', os.path.join(HERE, 'symv2.exe')), ('symv2.cpp', os.path.join(HERE, 'symv2.cpp')),
         ('symcheck.exe', os.path.join(HERE, 'symcheck.exe')), ('symcheck.cpp', os.path.join(HERE, 'symcheck.cpp')),
         ('lratrenum.exe', os.path.join(HERE, 'lratrenum.exe')), ('cadical', CADICAL), ('lrat-check', LRATCHK), ('leanchk', LEANCHK),
         ('checksym.py', FRAME + '/checksym.py'), ('symrun.py', os.path.abspath(__file__))]}
t0 = time.time()
verdict = {'tool': 'symv2 pipeline v1', 'q': int(q), 'map': [int(x) for x in mp], 'split': split, 'tools_sha16': tools,
           'credit': 'symmetric covers on this problem: motoki317 (#37904); pipeline: Piraco01 with Claude'}
def finish(result, extra):
    verdict.update(extra); verdict['result'] = result; verdict['wall_s'] = round(time.time() - t0, 1)
    json.dump(verdict, open(os.path.join(out, 'verdict.json'), 'w', encoding='utf-8'), indent=1)
    open(os.path.join(out, 'LOG.prov'), 'a', encoding='utf-8').write(json.dumps({'when': time.strftime('%Y-%m-%d %H:%M:%S'), 'q': q, 'map': mp, 'split': split,
        'result': result, 'wall_s': verdict['wall_s'], 'cores_file': cores, 'tools_sha16': tools}) + '\n')
    say('RESULT %s (%.0f s)' % (result, time.time() - t0)); sys.exit(0)
# 1. symv2
say('symv2 q=%s map %s split %s' % (q, ' '.join(mp), split))
env = dict(os.environ, SYMSPLIT=split)
rc, so, se = run([os.path.join(HERE, 'symv2.exe'), q] + mp + [out, cores, os.path.join(out, 'STOP')], env=env)
for l in se.strip().split('\n'): say('  ' + l)
if rc != 0: finish('ERROR (symv2 rc %d)' % rc, {})
summ = open(os.path.join(out, 'summary.txt'), encoding='utf-8').read().split('\n')
verdict['summary'] = summ[1]
# 2. greedy cover
cdir = os.path.join(out, 'cases')
KTOT = int(split[2:]) if split.startswith('K=') else sum(int(a) * int(b) for a, b in (t3.split(':') for t3 in split.split(',')))
sats = sorted(f for f in os.listdir(cdir) if f.endswith('.sat.json'))
if sats:
    p = os.path.join(cdir, sats[0]); rc, so, _ = run([sys.executable, '-I', FRAME + '/checksym.py', p])
    say('greedy cover %s: %s' % (sats[0], so.strip().split('\n')[-1]))
    if rc == 0: finish('SAT (cover found by symv2 greedy, checksym VALID)', {'cover_file': p, 'cover_sha16': sha(p)[:16]})
    finish('ERROR (greedy cover failed checksym)', {})
# 3. symcheck
rc, so, _ = run([os.path.join(HERE, 'symcheck.exe'), out, str(ncores())])
for l in so.strip().split('\n')[-4:]: say('  symcheck: ' + l)
verdict['symcheck'] = so.strip().split('\n')[-1]
if rc != 0: finish('ERROR (symcheck failed)', {})
opens = [tuple(l.split()) for l in open(os.path.join(out, 'symcheck_open.txt')).read().split('\n') if l.strip()]
opens = [(int(a), b) for a, b in opens]
say('%d open nodes to solve' % len(opens))
# 4. solve open cases
res = {}; lock = threading.Lock(); stop = threading.Event(); queue = list(opens)
def solve(node):
    ci, path = node
    base = os.path.join(cdir, 'case_%05d_%s' % (ci, path)); cnf = base + '.cnf'; lrat = base + '.lrat'
    t = time.time()
    try:
        rc, so, se = run([CADICAL, '--lrat', '--no-binary', '-q', cnf, lrat], timeout=csec)
    except subprocess.TimeoutExpired:
        return {'status': 'UNKNOWN (time limit %.0f s)' % csec}
    r = {'cnf_sha16': sha(cnf)[:16], 'solve_s': round(time.time() - t, 1), 'cadical_rc': rc}
    if rc == 10:
        true = set()
        for l in so.split('\n'):
            if l.startswith('v '): true |= {int(x) for x in l[2:].split() if int(x) > 0}
        rects = []
        for l in open(base + '.map', encoding='utf-8'):
            t2 = l.split()
            if t2[0] == 'fixed' or int(t2[0]) in true:
                nums = [int(x) for x in t2[3:]]; rects += [[nums[i], nums[i + 1]] for i in range(0, len(nums), 2)]
        js = base + '.sat.json'
        json.dump({'tool': 'symv2+cadical', 'split': split, 'q': int(q), 'map': [int(x) for x in mp], 'K': KTOT,
                   'case': ci, 'node': path, 'status': 'SATISFIABLE', 'covers_found': 1, 'covers': [rects]}, open(js, 'w', encoding='utf-8'))
        rc2, so2, _ = run([sys.executable, '-I', FRAME + '/checksym.py', js])
        r.update({'status': 'SAT', 'checksym': so2.strip().split('\n')[-1], 'cover_file': js, 'checksym_ok': rc2 == 0})
        return r
    if rc != 20:
        r['status'] = 'ERROR (cadical rc %d) %s' % (rc, (se or so)[-200:]); return r
    ren = base + '.r.lrat'
    rc1, _, e1 = run([os.path.join(HERE, 'lratrenum.exe'), cnf, lrat, ren])
    rc2, o2, _ = run([LRATCHK, cnf, ren]); ok1 = rc2 == 0 and 'c VERIFIED' in o2
    rc3, o3, _ = run([LEANCHK, cnf, ren]); ok2 = rc3 == 0 and 's VERIFIED UNSAT' in o3
    r.update({'status': 'UNSAT' if ok1 and ok2 else 'UNSAT (PROOF NOT VERIFIED)', 'lrat_sha16': sha(ren)[:16], 'lrat_bytes': os.path.getsize(ren),
              'lrat_check': ok1, 'leanchk': ok2, 'total_s': round(time.time() - t, 1)})
    with gzip.open(ren + '.gz', 'wb') as g, open(ren, 'rb') as f: shutil.copyfileobj(f, g)
    os.remove(lrat); os.remove(ren)
    return r
def worker(tid):
    while not stop.is_set():
        if tid >= ncores(): time.sleep(2);
        if tid >= ncores():
            with lock:
                if not queue: return
            continue
        with lock:
            if not queue: return
            ci = queue.pop(0)
        r = solve(ci)
        with lock:
            res[ci] = r
            say('case %d node %s: %s (%s s)' % (ci[0], ci[1], r['status'], r.get('total_s', r.get('solve_s', '-'))))
            if r['status'] == 'SAT': stop.set()
ths = [threading.Thread(target=worker, args=(i,)) for i in range(max(1, (os.cpu_count() or 2) - 1))]
for t in ths: t.start()
for t in ths: t.join()
verdict['cases'] = {'%d %s' % k: v for k, v in sorted(res.items())}
sat = [k for k, v in res.items() if v['status'] == 'SAT']
if sat:
    k = sat[0]; finish('SAT (case %d node %s, checksym %s)' % (k[0], k[1], 'VALID' if res[k]['checksym_ok'] else 'FAILED'), {})
bad = [k for k in opens if res.get(k, {}).get('status') != 'UNSAT']
if bad: finish('UNDECIDED (%d of %d open cases not closed: %s)' % (len(bad), len(opens), bad[:20]), {})
finish('UNSAT: no cover with this split (all reductions checked by symcheck; %d open nodes closed by LRAT proofs verified by lrat-check and leanchk)' % len(opens), {})
