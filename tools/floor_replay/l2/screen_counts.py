"""L2 part 5 follow-up (main session, own code): reproduce the first two rows of PROOF.md's first-screen table from
the histogram census alone. Histograms: H_1..H_13 >= 0 with sum j*H_j = 86 (all partitions of 86 into parts <= 13).
T = sum over odd j of H_j (cells changing mod 2), t3 = sum over 3 not dividing j of H_j (cells changing mod 3).
Binary rank fails iff T <= 21 (our part 4: no rank<=14 matrix with T <= 22... the kit's screen uses "through 21");
ternary rank fails (among the rest) iff t3 <= 19 (our part 5). DP over parts with state (mass, T, t3)."""
from collections import defaultdict
dp = defaultdict(int); dp[(0, 0, 0)] = 1
for j in range(1, 14):
    nd = defaultdict(int)
    for (m, T, t3), c in dp.items():
        k = 0
        while m + k * j <= 86:
            nd[(m + k * j, T + (k if j % 2 else 0), t3 + (k if j % 3 else 0))] += c; k += 1
    dp = nd
tot = sum(c for (m, T, t3), c in dp.items() if m == 86)
odd_T = sum(c for (m, T, t3), c in dp.items() if m == 86 and T % 2)
binf = sum(c for (m, T, t3), c in dp.items() if m == 86 and T <= 21)
terf = sum(c for (m, T, t3), c in dp.items() if m == 86 and T >= 22 and t3 <= 19)
print('histograms', tot, '(kit 6,838,459)'); print('with T odd', odd_T, '(must be 0: sum jH_j = 86 is even)')
print('binary rank fails (T <= 21)', binf, '(kit 5,310,524)'); print('ternary rank fails among the rest (t3 <= 19)', terf, '(kit 124,603)')
print('left after both', tot - binf - terf)
