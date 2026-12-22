"""L2 part 6 (main session, own code): the local domain and its residual scores.
For each shore, every multiset g of marks in 1..13 with at most 24 (point) / 20 (line) entries whose (e, q) is kept by
our moment filter (domain_kept.txt from domain.cpp). For a point, sigma(g) = least sum of squared class totals over
assignments of g to 6 classes with at most 4 marks each (own search: marks in decreasing order, memo on the sorted
class state). Scores (residual ceilings in millionths, rounded up) at gains t = 1, 5/3, 7/4 with exact fractions:
  gain one r: point (14400q - 2880s - 120e^2)/(14400 + 1200e + 2880q - 576s + e^2), N2 = 5;
              line  (2000q - 100e^2)/(2000 + 200e + 480q - 19e^2), N2 = 25/6;
  c = 1 - r/N2, c' = c (24+t)^2 / (25 (25 + (t^2 - 1) c)), score = ceil(1e6 N2 (1 - c')).
Writes domain.json: {shore: [[g, e, q, sigma, score_1, score_5/3, score_7/4], ...]}.
Usage: python -I domain.py"""
import json
from fractions import Fraction as Fr
from functools import lru_cache
kept = {0: set(), 1: set()}
for l in open('domain_kept.txt'):
    x = l.split()
    if x[0] == 'K': kept[int(x[1])].add((int(x[2]), int(x[3])))
def parts(n, cap, slots):
    """all multisets of positive parts <= cap, at most `slots` parts, summing to n (non-increasing tuples)"""
    if n == 0: yield (); return
    if slots == 0: return
    for x in range(min(n, cap), 0, -1):
        for rest in parts(n - x, x, slots - 1): yield (x,) + rest
@lru_cache(None)
def sigma(g):
    """g non-increasing; least sum of squared class totals, 6 classes of at most 4"""
    best = [None]
    @lru_cache(None)
    def go(i, state):
        if i == len(g): return sum(t * t for c, t in state)
        res = None
        for k, (c, t) in enumerate(state):
            if c < 4 and (k == 0 or state[k] != state[k - 1]):
                ns = tuple(sorted(state[:k] + ((c + 1, t + g[i]),) + state[k + 1:]))
                v = go(i + 1, ns)
                if res is None or v < res: res = v
        return res if res is not None else 10 ** 9
    return go(0, ((0, 0),) * 6)
def score(e, q, s, shore, t):
    if shore == 0: r = Fr(14400 * q - 2880 * s - 120 * e * e, 14400 + 1200 * e + 2880 * q - 576 * s + e * e); n2 = Fr(5)
    else: r = Fr(2000 * q - 100 * e * e, 2000 + 200 * e + 480 * q - 19 * e * e); n2 = Fr(25, 6)
    c = 1 - r / n2
    c2 = c * (24 + t) ** 2 / (25 * (25 + (t * t - 1) * c))
    err = n2 * (1 - c2); assert err >= 0
    v = 10 ** 6 * err
    return -((-v.numerator) // v.denominator)
out = {}
for shore in (0, 1):
    rows = []
    maxe = max(e for e, q in kept[shore])
    for e in range(maxe + 1):
        for g in parts(e, 13, (24, 20)[shore]):
            q = sum(x * x for x in g)
            if (e, q) not in kept[shore]: continue
            s = sigma(g) if shore == 0 else 0
            rows.append([list(g), e, q, s] + [score(e, q, s, shore, t) for t in (Fr(1), Fr(5, 3), Fr(7, 4))])
    out[shore] = rows
    print('shore', shore, 'groups', len(rows))
json.dump(out, open('domain.json', 'w'))
