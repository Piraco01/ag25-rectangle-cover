# Writes the engine's certified-bounds file (full_minbare v9, words bounds=FILE anchor=C) from the frame14 certificates.
# Each certs/capC_aA_k14.json (and the plain capC_k14*.json) is re-checked by verify14.py; only a certificate the checker
# accepts NOW gets a line "K c a VERIFIED certfile sha16". A plain cap certificate (all a) gives one line per a = 1..K.
# Usage: python -I bounds14.py OUT.txt [cpp CORESFILE]      (default: the Python checker path)
# The file is written to OUT.txt.tmp and renamed, so a running engine never reads half a file.
import glob, hashlib, json, os, re, subprocess, sys

here = os.path.dirname(os.path.abspath(__file__))
out = sys.argv[1]; extra = sys.argv[2:] if len(sys.argv) > 2 else ['py']
lines, seen = [], set()
for path in sorted(glob.glob(os.path.join(here, 'certs', 'cap*_k14*.json'))):
    try: C = json.load(open(path))
    except Exception as e: print('skip (unreadable)', path, e); continue
    K, cap = C['K'], C['cap']; alo, ahi = C.get('alo', 1), C.get('ahi', K)
    r = subprocess.run([sys.executable, '-I', os.path.join(here, 'verify14.py'), path] + extra, capture_output=True, text=True)
    for f in glob.glob(path + '.chk.txt'): os.remove(f)
    res = [l for l in r.stdout.splitlines() if l.startswith('RESULT')]
    ok = bool(res) and 'CERTIFICATE VALID' in res[-1]
    sha = hashlib.sha256(open(path, 'rb').read()).hexdigest()[:16]
    print('%-34s a %d..%d: %s' % (os.path.basename(path), alo, ahi, 'VALID' if ok else 'NOT VALID (left out)'))
    if not ok: continue
    rel = os.path.relpath(path, os.path.dirname(os.path.abspath(out))).replace(os.sep, '/')
    for a in range(alo, ahi + 1):
        if (K, cap, a) in seen: continue
        seen.add((K, cap, a)); lines.append('%d %d %d VERIFIED %s %s' % (K, cap, a, rel, sha))
hdr = ['# certified bounds for full_minbare v9 (bounds=FILE anchor=C): "K c a VERIFIED cert sha16" = no K-cover whose',
       '# largest rectangle area is c with exactly a rectangles of area c (premises: the area floor and the g bounds; see',
       '# frame14-maths-L-meta-10025.md). Written by frame14/bounds14.py; every line re-checked by verify14.py when written.']
tmp = out + '.tmp'
with open(tmp, 'w', newline='\n') as f: f.write('\n'.join(hdr + sorted(lines, key=lambda l: tuple(int(x) for x in l.split()[:3]))) + '\n')
os.replace(tmp, out); print('wrote %d lines to %s' % (len(lines), out))
