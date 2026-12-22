"""L2 part 6 (main session): full grouping run with OUR optimizer and OUR survivors only (no kit data).
Gain 5/3 on screen_survivors.txt, then 7/4 on what is left; per histogram keep the larger shore minimum over the gains;
b = 91 + P - m0 - m1: infeasible / negative slack (b < 0) / shape bound (F[min(b, 91)] > P) / continue.
Chunked and resumable (group_run/), BelowNormal, 10 threads, one process at a time. Usage: python -I run_group.py"""
import subprocess, os, json, time, hashlib
from math import comb
from collections import Counter
F = json.load(open('inherited_inputs.json'))['F']; os.makedirs('group_run', exist_ok=True); CH = 20000
exe = hashlib.sha256(open('grouping.exe', 'rb').read()).hexdigest()[:16]
for v in ('THR', 'NPOS'): assert v not in os.environ
def shore(tn, a, hs):
    out = []
    for c in range(0, len(hs), CH):
        text = ''.join('H ' + ' '.join(map(str, h)) + '\n' for h in hs[c:c + CH])
        key = hashlib.sha256((exe + text).encode()).hexdigest()[:12]; f = f'group_run/{tn}_{a}_{c}_{key}.out'
        if not os.path.exists(f):
            t0 = time.time()
            r = subprocess.run(['./grouping.exe', f'grp_{tn}_{a}.txt', '10'], input=text, capture_output=True, text=True, creationflags=0x4000)
            assert r.returncode == 0, (r.returncode, r.stderr)
            open(f + '.tmp', 'w', newline='\n').write(r.stdout); os.replace(f + '.tmp', f)
            print(tn, a, c, r.stderr.strip(), f'{time.time() - t0:.0f}s', flush=True)
        v = list(map(int, open(f).read().split())); assert len(v) == len(hs[c:c + CH]); out += v
    return out
left = [tuple(map(int, l.split()[1:])) for l in open('screen_survivors.txt')]
mins = {}; tally = Counter(); log = []
for tn in ('53', '74'):
    res = [shore(tn, a, left) for a in (0, 1)]; keep = []
    for i, h in enumerate(left):
        P = sum(comb(j + 1, 2) * x for j, x in enumerate(h, 1))
        v = [None if res[a][i] < 0 else P - res[a][i] for a in (0, 1)]; old = mins.get(h, v)
        m = [None if None in (x, y) else max(x, y) for x, y in zip(old, v)]; mins[h] = m
        b = None if None in m else 91 + P - sum(m)
        ver = 'infeasible' if b is None else 'negative slack' if b < 0 else 'shape bound' if F[min(b, 91)] > P else 'UNKNOWN'
        log.append([list(h), {'53': '5/3', '74': '7/4'}[tn], v, m, ver])
        if ver == 'UNKNOWN': keep.append(h)
        else: tally[ver] += 1
    print('gain', tn, len(left), 'to', len(keep), flush=True); left = keep
json.dump(log, open('our_group_records.json', 'w'))
json.dump([[list(h), mins[h]] for h in left], open('our_frontier.json', 'w'))
print('DONE', dict(tally), 'left', len(left), flush=True)
