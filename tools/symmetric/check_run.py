# Re-check a saved symv2 run (tar.gz of its directory) without solving anything (Piraco01 with Claude, 2026-12-12).
# 1. unpack to a temp folder; 2. symcheck (independent exact checker) on it; 3. every open node listed by symcheck must
# have a saved proof cases/case_CCCCC_PATH.r.lrat.gz, verified by lrat-check AND leanchk; 4. every SAT claim's cover
# checked by checksym.py. Prints one RESULT line.
# usage: check_run.py RUN.tar.gz   (env SYMBIN = folder with symcheck.exe, lrat-check.exe, leanchk.exe; CHECKSYM = checksym.py)
import sys, os, tarfile, tempfile, subprocess, gzip, shutil
sys.stdout.reconfigure(encoding='utf-8')
B = os.environ.get('SYMBIN', 'D:/pnp/runs/symsearch/v2')
SYMCHECK = os.path.join(B, 'symcheck.exe')
LRATCHK = os.environ.get('LRATCHK', 'D:/pnp/ext/drat-trim-build/lrat-check.exe')
LEANCHK = os.environ.get('LEANCHK', 'D:/pnp/runs/symsearch/leanchk/.lake/build/bin/leanchk.exe')
CHECKSYM = os.environ.get('CHECKSYM', 'D:/pnp/.claude/skills/pequalnp/search/frame14/checksym.py')
tmp = tempfile.mkdtemp(prefix='symchk_')
try:
    with tarfile.open(sys.argv[1]) as t:
        for m in t.getmembers():
            if m.name.startswith('/') or '..' in m.name.split('/'): raise SystemExit('RESULT INVALID (unsafe path in archive)')
        t.extractall(tmp)
    run = os.path.join(tmp, os.listdir(tmp)[0])
    r = subprocess.run([SYMCHECK, run, '2'], capture_output=True, text=True)
    last = [l for l in r.stdout.splitlines() if l.startswith('RESULT')]
    summ = [l for l in r.stdout.splitlines() if l.startswith('cases ')]
    if r.returncode != 0 or not last or 'CLAIMS CHECKED' not in last[-1]: print('RESULT INVALID (symcheck: %s)' % (last[-1] if last else r.stdout[-300:])); sys.exit(1)
    opens = [l.split() for l in open(os.path.join(run, 'symcheck_open.txt')).read().splitlines() if l.strip()]
    sats = [l.split() for l in open(os.path.join(run, 'symcheck_sat.txt')).read().splitlines() if l.strip()]
    for ci, path in opens:
        base = os.path.join(run, 'cases', 'case_%05d_%s' % (int(ci), path)); pz = base + '.r.lrat.gz'
        if not os.path.exists(pz): print('RESULT INVALID (no proof for open node %s %s)' % (ci, path)); sys.exit(1)
        with gzip.open(pz, 'rb') as g, open(base + '.r.lrat', 'wb') as f: shutil.copyfileobj(g, f)
        a = subprocess.run([LRATCHK, base + '.cnf', base + '.r.lrat'], capture_output=True, text=True)
        b = subprocess.run([LEANCHK, base + '.cnf', base + '.r.lrat'], capture_output=True, text=True)
        if not (a.returncode == 0 and 'c VERIFIED' in a.stdout and b.returncode == 0 and 's VERIFIED UNSAT' in b.stdout):
            print('RESULT INVALID (proof of node %s %s not verified)' % (ci, path)); sys.exit(1)
    for ci, path in sats:
        js = os.path.join(run, 'cases', 'case_%05d_%s.sat.json' % (int(ci), path))
        c = subprocess.run([sys.executable, '-I', CHECKSYM, js], capture_output=True, text=True)
        if c.returncode != 0: print('RESULT INVALID (cover of %s %s fails checksym)' % (ci, path)); sys.exit(1)
    verdict = 'SAT (cover checked)' if sats else 'UNSAT (every case closed: bounds/CNFs by symcheck, %d open nodes by verified LRAT)' % len(opens)
    print('RESULT %s; %s' % (verdict, summ[-1] if summ else ''))
finally:
    shutil.rmtree(tmp, ignore_errors=True)
