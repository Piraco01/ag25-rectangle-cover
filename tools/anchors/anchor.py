# Anchors: saved, self-describing checkpoints of finished work (Piraco01 with Claude, 2026-12-12). See 09-anchors.md.
# An anchor never asks to rerun a search. "check" re-verifies it from what it saved: every file hash, the tool hashes,
# and its own check command (an exact checker over the saved certificates), whose result line must equal the recorded
# one. Parents are checked the same way (an end-to-end check walks the chain, never the tree).
# usage (from the repository root; BIN = folder with the built checkers, default D:/pnp/.claude/skills/pequalnp/search/frame14):
#   python -I tools/anchors/anchor.py make NAME --claim TEXT --file PATH ... [--tool PATH ...] [--parent NAME ...] --check "CMD"
#   python -I tools/anchors/anchor.py check NAME [--no-parents]
#   python -I tools/anchors/anchor.py list
import sys, os, json, hashlib, subprocess, datetime, re, shlex
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
BIN = os.environ.get('ANCHOR_BIN', 'D:/pnp/.claude/skills/pequalnp/search/frame14')
def sha(p):
    h = hashlib.sha256()
    with open(os.path.join(ROOT, p), 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()
def run_check(cmd):
    c = cmd.replace('{BIN}', BIN).replace('{PY}', sys.executable + ' -I')
    r = subprocess.run(c, shell=True, capture_output=True, text=True, cwd=ROOT)
    lines = [l for l in r.stdout.splitlines() if l.startswith('RESULT')]
    return r.returncode, (' | '.join(lines) if lines else 'NO RESULT LINE (exit %d) %s' % (r.returncode, r.stderr[-300:]))
def mpath(name): return os.path.join(ROOT, 'anchors', name, 'manifest.json')
def make(a):
    name = a[0]; opts = {'--claim': [], '--file': [], '--tool': [], '--parent': [], '--check': []}; k = None
    for x in a[1:]:
        if x in opts: k = x
        else: opts[k].append(x)
    files = [os.path.relpath(os.path.abspath(f), ROOT).replace('\\', '/') for f in opts['--file']]
    tools = [os.path.relpath(os.path.abspath(f), ROOT).replace('\\', '/') for f in opts['--tool']]
    for p in opts['--parent']:
        if not os.path.exists(mpath(p)): sys.exit('parent anchor %s not found' % p)
    cmd = ' '.join(opts['--check']); rc, res = run_check(cmd)
    if rc != 0 or res.startswith('NO RESULT'): sys.exit('check command failed: ' + res)
    m = {'name': name, 'made': datetime.date.today().isoformat(), 'claim': ' '.join(opts['--claim']),
         'files': {f: sha(f) for f in files}, 'tools': {t: sha(t) for t in tools}, 'parents': opts['--parent'],
         'check': cmd, 'result': res}
    os.makedirs(os.path.dirname(mpath(name)), exist_ok=True)
    json.dump(m, open(mpath(name), 'w'), indent=1); print('anchor %s made: %d files, result: %s' % (name, len(files), res))
def check(name, parents=True, seen=None):
    seen = seen if seen is not None else set()
    if name in seen: return True
    seen.add(name); m = json.load(open(mpath(name))); ok = True
    for group in ('files', 'tools'):
        for f, h in m[group].items():
            if not os.path.exists(os.path.join(ROOT, f)): print('  MISSING', f); ok = False
            elif sha(f) != h: print('  HASH DIFFERS', f); ok = False
    if parents:
        for p in m['parents']: ok = check(p, True, seen) and ok
    rc, res = run_check(m['check'])
    same = res == m['result']
    print('%s %s: files %s, check %s' % ('OK  ' if ok and same else 'FAIL', name, 'ok' if ok else 'BAD', 'same result' if same else 'DIFFERENT: ' + res))
    return ok and same
if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    if sys.argv[1] == 'make': make(sys.argv[2:])
    elif sys.argv[1] == 'check': sys.exit(0 if check(sys.argv[2], '--no-parents' not in sys.argv) else 1)
    elif sys.argv[1] == 'list':
        for n in sorted(os.listdir(os.path.join(ROOT, 'anchors'))):
            if os.path.exists(mpath(n)): m = json.load(open(mpath(n))); print('%-24s %s  %s' % (n, m['made'], m['claim'][:90]))
