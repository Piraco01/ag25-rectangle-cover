"""Smallest and largest overlap (cells) between two maximal rectangles of given shapes, top shapes only. Exact, 1 core."""
import sys, collections, itertools
sys.stdout.reconfigure(encoding='utf-8')
ROWS = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625,
        142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433,
        538452098, 539017476, 541132296, 545392688]
co = [sum(1 << p for p in range(25) if not ROWS[p] >> j & 1) for j in range(30)]
closed = {(1 << 25) - 1}
for j in range(30): closed |= {S & co[j] for S in list(closed)}
by = collections.defaultdict(list)
for S in closed:
    L = sum(1 << j for j in range(30) if co[j] & S == S) if S else 0
    if S and L: by[(bin(S).count('1'), bin(L).count('1'))].append((S, L))
top = sorted(by, key=lambda s: -s[0] * s[1])[:6]
print('shapes:', [(s, s[0] * s[1], len(by[s])) for s in top])
for a, b in itertools.combinations_with_replacement(top, 2):
    lo, hi, dis = 10**9, 0, 0
    A = by[a][:60]                       # sample of the first shape (symmetry makes reps similar; sample covers orbits loosely)
    for S1, L1 in A:
        for S2, L2 in by[b]:
            if (S1, L1) == (S2, L2): continue
            o = bin(S1 & S2).count('1') * bin(L1 & L2).count('1')
            lo = min(lo, o); hi = max(hi, o); dis += (o == 0)
    print('%s x %s: overlap min %d max %d; disjoint pairs in sample %d of %d' % (a, b, lo, hi, dis, len(A) * len(by[b])))
