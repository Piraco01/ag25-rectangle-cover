# Anchor check for results/q4 (Piraco01 with Claude, 2026-12-12). Re-runs no search: rebuilds the board in a temporary
# folder (q4board.py), confirms the rectangle list is the one the searches used (sha16 31995c8ae2548ece), checks both
# 11-covers with q4verify.py (its own GF(4)), and reads the recorded verdicts of the two independent programs.
import os, sys, subprocess, tempfile, hashlib, shutil
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
T = os.path.join(R, 'tools', 'q4'); Q = os.path.join(R, 'results', 'q4')
d = tempfile.mkdtemp()
try:
    subprocess.run([sys.executable, '-I', os.path.join(T, 'q4board.py')], cwd=d, check=True, capture_output=True)
    h = hashlib.sha256(open(os.path.join(d, 'q4rects.txt'), 'rb').read()).hexdigest()[:16]
    ok = []
    for c in ('out3_K11c6_cover.txt', 'ilp_full_cover.txt'):
        r = subprocess.run([sys.executable, '-I', os.path.join(T, 'q4verify.py'), os.path.join(Q, c)], cwd=d, capture_output=True, text=True)
        ok.append(r.stdout.strip().endswith('VALID') and r.returncode == 0)
finally:
    shutil.rmtree(d, ignore_errors=True)
k10 = open(os.path.join(Q, 'out3_K10.txt')).read()
no = sum(1 for a in range(11) if ('RESULT K=10 case a=%d: NO' % a) in k10) == 11 and 'DONE K=10 all listed cases NO' in k10
ilp = 'objective 11.0' in open(os.path.join(Q, 'ilp_full.txt')).read() and 'Optimal' in open(os.path.join(Q, 'ilp_full.txt')).read()
print('RESULT q4: board %s; 11-covers valid %d/2; q4cover3 K=10 all 11 cases NO %s; HiGHS optimum 11 %s' % (
    'same' if h == '31995c8ae2548ece' else 'DIFFERS ' + h, sum(ok), no, ilp))
