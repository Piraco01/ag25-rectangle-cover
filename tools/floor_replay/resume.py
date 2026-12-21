"""Main session's resume driver for coolman-377's exact-686 replay (their replay.py has no resume).
Reads the task list from replay.py with ast (no exec), re-checks SHA256SUMS exactly as replay.py does,
checks quick.cpp (restored from exact685), then runs stages START..57 with the same command line
replay.py uses: [sys.executable, '-Bu', '-S', f + '.py', *args], check=True, cwd = kit folder.
Usage: python -I -Bu resume.py START"""
import ast, hashlib, subprocess, sys
from pathlib import Path
KIT = Path(__file__).resolve().parent / 'replay686' / 'M-015F-affine14-exact686'
src = (KIT / 'replay.py').read_text()
assert hashlib.sha256((KIT / 'replay.py').read_bytes()).hexdigest() in (KIT / 'SHA256SUMS').read_text()
tasks = None
for node in ast.walk(ast.parse(src)):
    if isinstance(node, ast.Assign) and any(getattr(t, 'id', None) == 'tasks' for t in node.targets):
        tasks = ast.literal_eval(node.value)
assert tasks and len(tasks) == 57, len(tasks or [])
start = int(sys.argv[1]); assert 1 <= start <= 57
for line in (KIT / 'SHA256SUMS').read_text().splitlines():
    h, f = line.split('  ', 1)
    assert hashlib.sha256((KIT / f).read_bytes()).hexdigest() == h, f
print('All manifest hashes agree', flush=True)
q = hashlib.sha256((KIT / 'binary' / 'quick.cpp').read_bytes()).hexdigest()
assert q == '0ce6c33333cabbc14ee308a07bf685b6964c1289d062e1852e88727e5b60c48e', q
print('quick.cpp (from exact685) hash OK', flush=True)
for i, s in enumerate(tasks, 1):
    if i < start: continue
    print('Stage', i, 'of', len(tasks), s, flush=True)
    f, *args = s.split()
    subprocess.run([sys.executable, '-Bu', '-S', f + '.py', *args], check=True, cwd=KIT)
print('Passed', len(tasks), 'stages', '(stages', start, 'to 57 in this run)', flush=True)
