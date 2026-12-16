# valbatch.py v1 (2026-12-16): run pbenc + RoundingSat on a tl3sat jobs file, compare with known answers, cover-check
# every SAT model. 8 parallel single-thread runs at BelowNormal. Claude (AI), working with Piraco01.
# Usage: python -I valbatch.py JOBS KNOWN_RESULTS_CSV MODE LIMIT_S OUT_CSV [WORKERS]
import csv, os, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); RS = os.path.join(HERE, 'build', 'roundingsat.exe')
jobsf, knownf, mode, lim, outf = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4]), sys.argv[5]
W = int(sys.argv[6]) if len(sys.argv) > 6 else 8
known = {r['id']: r for r in csv.DictReader(open(knownf))}
jobs = [l.split() for l in open(jobsf) if l.strip() and not l.startswith('#')]
tmp = os.path.join(HERE, 'tmp'); os.makedirs(tmp, exist_ok=True)
def one(j):
    jid, t, K, prof = j[0], j[1], j[2], j[3]
    opb = os.path.join(tmp, f'{jid}_{mode}.opb'); out = opb + '.out'
    subprocess.run([sys.executable, '-I', os.path.join(HERE, 'pbenc.py'), t, K, prof, mode, opb], check=True, capture_output=True)
    t0 = time.time()
    with open(out, 'w') as f:
        p = subprocess.Popen([RS, '--print-sol=1', opb], stdout=f, stderr=subprocess.STDOUT, creationflags=0x4000)
        try: p.wait(timeout=lim); ans = None
        except subprocess.TimeoutExpired: p.kill(); p.wait(); ans = 'TIMEOUT'
    dt = time.time() - t0
    if ans is None:
        ans = 'UNKNOWN'
        for l in open(out, errors='replace'):
            if l.startswith('s '): ans = {'SATISFIABLE': 'SAT', 'UNSATISFIABLE': 'UNSAT'}.get(l[2:].strip(), l[2:].strip())
    chk = '-'
    if ans == 'SAT':
        chk = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'checkpb.py'), opb + '.map', out], capture_output=True, text=True).stdout.strip()
    kn = known.get(jid, {}).get('answer', '?')
    for f in (opb, out): 
        try: os.remove(f)
        except OSError: pass
    try: os.remove(opb + '.map')
    except OSError: pass
    return [jid, t, K, prof, mode, ans, f'{dt:.2f}', chk, kn, 'AGREE' if ans == kn else ('-' if ans == 'TIMEOUT' else 'DISAGREE')]
with ThreadPoolExecutor(W) as ex, open(outf, 'w', newline='') as fo:
    w = csv.writer(fo, lineterminator='\n'); w.writerow(['id','t','K','profile','mode','answer','rs_s','cover','known','cmp'])
    for r in ex.map(one, jobs): w.writerow(r); fo.flush()
