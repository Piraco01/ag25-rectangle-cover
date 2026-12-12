# Every shape-count vector of a largest-area-49 case at total area >= 600 + XMIN (14 rectangles; exactly a of area 49;
# total area in [600 + XMIN, 49a + 48(14 - a)]), one NODE (nothing fixed) with COUNTS per vector. Piraco01 with Claude, 2026-12-12.
# usage: python -I mkcounts.py CASEFILE OUT
import sys
case = open(sys.argv[1]).read().split('\n')[0].split(); K, cap, c2, xmin, alo, ahi, n = map(int, case[1:8])
sh = list(map(int, case[8:8 + 2 * n])); H, W = sh[0::2], sh[1::2]; A = [H[i] * W[i] for i in range(n)]
xmax = alo * cap + (K - alo) * c2 - 600
MXR = [max(A[j:]) if j < n else 0 for j in range(n + 1)]
out = [' '.join(case)]; cnt = 0; c = [0] * n
def rec(i, left, area, top):
    global cnt
    if i == n:
        if left == 0 and 600 + xmin <= area <= 600 + xmax and alo <= top <= ahi:
            out.append('NODE v%d_a%d 0 COUNTS %d %s' % (cnt, alo, n, ' '.join(map(str, c)))); cnt += 1
        return
    for v in range(left + 1):
        if area + v * A[i] > 600 + xmax: break
        if area + v * A[i] + (left - v) * MXR[i + 1] < 600 + xmin: continue   # cannot reach the floor
        c[i] = v; rec(i + 1, left - v, area + v * A[i], top + v * (A[i] == cap))
    c[i] = 0
rec(0, K, 0, 0)
open(sys.argv[2], 'w').write('\n'.join(out) + '\n'); print(sys.argv[1], 'vectors', cnt)
