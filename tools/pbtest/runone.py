# runone.py: run one solver at BelowNormal priority with a time limit; print 'name answer seconds'.
# Claude (AI), working with Piraco01. Usage: python -I runone.py NAME LIMIT_S OUTFILE cmd args...
import subprocess, sys, time
name, lim, out = sys.argv[1], float(sys.argv[2]), sys.argv[3]
t0 = time.time()
with open(out, 'w') as f:
    p = subprocess.Popen(sys.argv[4:], stdout=f, stderr=subprocess.STDOUT, creationflags=0x4000)
    try: rc = p.wait(timeout=lim)
    except subprocess.TimeoutExpired: p.kill(); p.wait(); rc = 'TIMEOUT'
dt = time.time() - t0
ans = 'TIMEOUT' if rc == 'TIMEOUT' else ({10: 'SAT', 20: 'UNSAT'}.get(rc, f'rc{rc}'))
if ans.startswith('rc') or ans in ('SAT', 'UNSAT'):
    for l in open(out, errors='replace'):
        if l.startswith('s '): ans = l[2:].strip()
print(f'{name} {ans} {dt:.2f}', flush=True)
