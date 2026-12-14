# general-q frame floors: q = 3, 4, 5, 7 (q = 4 uses the same formulas; board structure only enters through q)
import subprocess, sys
for q in [3, 4, 5, 7]:
    out = subprocess.run([sys.executable, '-I', 'floor_q.py', str(q)], capture_output=True, text=True, creationflags=0x4000).stdout
    open('floors_q%d.txt' % q, 'w').write(out); print(out, flush=True)
