"""Check of TheLarkInn's energy inequality (hub cut fd6599a723e8 of 1c512db5658e), exact fractions. Piraco01 with Claude,
2026-12-13. Reading: for all integers w, a: sum_i (2 a w_i (72 + 3 E_i) - w_i^2 (5280 + 1230 E_i + 1580 T_i)) <= 14 a^2
implies (best w for large a) sum_i (72 + 3 E_i)^2 / (5280 + 1230 E_i + 1580 T_i) <= 14, over the 25 rows.

  python -I lark_energy_threshold.py

Prints: (1) the smallest per-row term with T = 0 (so 25 rows exceed 14: no cover without triple overlap);
(2) the smallest total T for which some rows reach a sum <= 14, with total excess sum E <= 156 (14 rectangles of
area at most 54 cover at most 756 cells of which 600 are zeros). Expected: 0.5769 at E = 15, 14.42; then 28.
Search range per row: E 0..39, T 0..11 (wider ranges do not change the answer: the terms grow outside it).
"""
from fractions import Fraction as F


def term(E, T):
    return F((72 + 3 * E) ** 2, 5280 + 1230 * E + 1580 * T)


mn = min((term(E, 0), E) for E in range(157))
print('T = 0: smallest row term %.4f at E = %d; 25 rows give at least %.2f (must be <= 14)' % (mn[0], mn[1], 25 * mn[0]))

best = {(0, 0): F(0)}   # (total E, total T) -> smallest sum over the rows so far
for row in range(25):
    nb = {}
    for (e, t), v in best.items():
        for E in range(40):
            if e + E > 156: break
            for T in range(12):
                if t + T > 60: break
                w = v + term(E, T); k = (e + E, t + T)
                if k not in nb or w < nb[k]: nb[k] = w
    best = nb
low = {}
for (e, t), v in best.items():
    if t not in low or v < low[t]: low[t] = v
first = min(t for t, v in low.items() if v <= 14)
print('smallest total T allowing a sum <= 14: %d (best sum %.3f; with %d the best is %.3f)' % (first, low[first], first - 1, low[first - 1]))
