# count_profiles.py: how many shape profiles (multisets of K maximal-rectangle shapes) have total area >= FLOOR on the
# AG(2,5) board, in all and by largest area. Sizing only (no LP). Shape-profile casework: coolman-377.
# Builds the 360,905 maximal all-zero rectangles of the 25 x 30 matrix itself (incidence rows as in chk14node).
# usage: python count_profiles.py K FLOOR [K FLOOR ...]
import sys, collections
ROWS = [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625,
        142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433,
        538452098, 539017476, 541132296, 545392688]
co = [sum(1 << p for p in range(25) if not ROWS[p] >> j & 1) for j in range(30)]
closed = {(1 << 25) - 1}
for j in range(30): closed |= {S & co[j] for S in list(closed)}
sh = collections.Counter()
for S in closed:
    L = sum(1 << j for j in range(30) if co[j] & S == S) if S else 0
    if S and L: sh[(bin(S).count('1'), bin(L).count('1'))] += 1
assert sum(sh.values()) == 360905 and len(sh) == 33
areas = [h * w for h, w in sh]
def count(K, floor, allowed):
    dp = [collections.Counter() for _ in range(K + 1)]; dp[0][0] = 1
    for a in allowed:
        nd = [collections.Counter(d) for d in dp]
        for k in range(K + 1):
            for ar, v in dp[k].items():
                for t in range(1, K - k + 1): nd[k + t][ar + t * a] += v
        dp = nd
    return sum(v for ar, v in dp[K].items() if ar >= floor)
args = list(map(int, sys.argv[1:]))
for K, fl in zip(args[::2], args[1::2]):
    per = {}
    for c in sorted(set(areas), reverse=True):
        n = count(K, fl, [a for a in areas if a <= c]) - count(K, fl, [a for a in areas if a < c])
        if n: per[c] = n
    print("K %d floor %d: profiles %d; by largest area %s" % (K, fl, sum(per.values()), per))
