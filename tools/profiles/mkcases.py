# Case files for the shape-profile route: one CASE line per (largest area cap, count a), with the shape list the exact
# checker derives (chk14node: shapes of area == cap, or c2 - budget <= area <= c2, budget = a*cap + (K-a)*c2 - 600 - XMIN).
# Piraco01 with Claude, 2026-12-12 (first version written inline lost the a = K case: it listed every shape there and
# the checker rightly refused those certificates). Shapes: the 33 maximal-rectangle shapes of the board, from
# certificates/floor669_cap54/cap54.nodes.
# usage: python -I mkcases.py CAP C2 XMIN A_LIST OUTDIR      e.g.  python -I mkcases.py 50 49 79 1-14 cases50
import sys, os
cap, c2, xmin = map(int, sys.argv[1:4]); spec = sys.argv[4]; out = sys.argv[5]; K = 14
A = []
for part in spec.split(','):
    lo, _, hi = part.partition('-'); A += list(range(int(lo), int(hi or lo) + 1))
here = os.path.dirname(os.path.abspath(__file__))
base = open(os.path.join(here, '..', '..', 'certificates', 'floor669_cap54', 'cap54.nodes')).read().split('\n')[0].split()
n = int(base[7]); sh = list(map(int, base[8:8 + 2 * n])); SH = list(zip(sh[0::2], sh[1::2]))
os.makedirs(out, exist_ok=True)
for a in A:
    xfull = a * cap + (K - a) * c2 - 600
    if xfull < xmin: print('cap %d a=%d: empty by area' % (cap, a)); continue
    lo = c2 - (xfull - xmin)
    shapes = [(h, w) for h, w in SH if h * w == cap or lo <= h * w <= c2]
    f = os.path.join(out, 'c%d_a%d.case' % (cap, a))
    open(f, 'w', newline='\n').write('CASE %d %d %d %d %d %d %d %s\n' % (K, cap, c2, xmin, a, a, len(shapes), ' '.join('%d %d' % s for s in shapes)))
    print('cap %d a=%2d: %d shapes (areas %d..%d and %d)' % (cap, a, len(shapes), max(lo, 1), c2, cap))
