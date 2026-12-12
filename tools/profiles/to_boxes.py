# Turn COUNTS nodes (with COVER lines) into CRANGE boxes that contain the counts: lo = c - W, hi = c + W (clipped).
# Soundness test for nodelp v16 boxes: a box holding a real cover's count vector must stay open.
import sys
src, W, out = sys.argv[1], int(sys.argv[2]), sys.argv[3]
K = 14; res = []
for l in open(src):
    t = l.split()
    if t and t[0] == 'CASE': K = int(t[1]); res.append(l.rstrip('\n')); continue
    if t and 'COUNTS' in t:
        i = t.index('COUNTS'); n = int(t[i + 1]); c = list(map(int, t[i + 2:i + 2 + n]))
        lo = [max(0, x - W) for x in c]; hi = [min(K, x + W) for x in c]
        t = t[:i] + ['CRANGE', str(n)] + list(map(str, lo)) + list(map(str, hi)) + t[i + 2 + n:]
        res.append(' '.join(t)); continue
    res.append(l.rstrip('\n'))
open(out, 'w', newline='\n').write('\n'.join(res) + '\n')
