# An educated guess: how many rectangles does the AG(2, q) board need?

Piraco01 and Claude, 2026-12-11. **A guess (conjecture), not a result.** Three proven data points, one open case.

## The family

For the affine plane of order q, the board is the non-incidence matrix: x = q² points (rows) by y = q² + q lines
(columns), entry 0 when the point is not on the line. It has q²(q² − 1) zeros; each point misses q² − 1 lines.
k(q) = the fewest all-zero rectangles covering every zero (the Boolean rank of the incidence matrix's complement).
L-meta-10025 is the case q = 5 (25 × 30).

## What is known

| q | board | zeros | biggest rectangle | k(q) |
|---|---|---|---|---|
| 2 | 4 × 6 | 12 | 3 (1 point × 3 lines) | **4**, proven |
| 3 | 9 × 12 | 72 | 10 (2 points × 5 lines) | **9**, proven |
| 4 | 16 × 20 | 240 | 30 (hyperoval: 6 points × 5 lines) | 10 or 11 (11 found; no 9-cover; 10 open) |
| 5 | 25 × 30 | 600 | 54 (oval: 6 points × 9 lines) | 14 to 18 (18 found; no 13-cover, michaelreaton; no 14-cover in progress) |

## Two bounds for every q

- **Upper: k ≤ q².** One rectangle per point (the point × the q² − 1 lines it misses). Exact at q = 2 and 3.
- **Lower, from area.** For h points, the lines missing all of them number at most q² + q − h(q + 1) + h(h − 1)/2,
  with equality exactly when no three are collinear (an arc). The biggest rectangles found at q = 4 and 5 are the
  largest arcs: an oval (q + 1 points, odd q) with (q + 1)(q − 2)/2 lines, area (q + 1)²(q − 2)/2; a hyperoval
  (q + 2 points, even q) with area (q + 2)(q + 1)(q − 2)/2. *If* the largest arc stays the biggest rectangle,
  area alone gives

  k ≥ q²(q² − 1) / ((q + 1)²(q − 2)/2) = 2q²(q − 1) / ((q + 1)(q − 2)) ≈ 2q + 4/q   (q = 5: 11.1).

  (Assumption: the area bound for larger non-arc sets is not tight; we have not proved the oval is the maximum.)

## The guess

**k(q) grows linearly in q, not like q²:  2q + 3 ≤ k(q) ≲ 3q + 3 for q ≥ 3.**

- 2q + 3 fits q = 3 (9) and q = 4 (11) exactly.
- At q = 5, 2q + 3 = 13 is already impossible, so order 5 breaks the small pattern (the "transition at order 5" idea;
  odd q has no hyperovals). The likely value there is 2q + 4 or 2q + 5, i.e. **14 or 15**.
- Cap-based constructions give about 3q + 3 (18 at q = 5): an upper trend, not a bound.
- The overlap loss at the best covers grows with q (0, 20%, 27%, at least 21% at q = 5), so k(q) / 2q probably
  creeps up slowly rather than settling at 2q + constant.
- Since y − x = q, the same guess reads **k ≈ 2(y − x) + a small constant**, or about 2√x to 3√x.

## Predictions to test

| q | board | guess for k(q) |
|---|---|---|
| 7 | 49 × 56 | 17 to 24 |
| 8 | 64 × 72 | 19 to 27 |
| 9 | 81 × 90 | 21 to 30 |

Testing q = 7 means building covers there (a search run) and pushing the frame and area floors to that size.

## Caveats

- Only three exact values (q = 2, 3, 4 counts 10-or-11), and q = 5 is open: a trend, not evidence.
- The area lower bound uses an unproved assumption (largest arc = biggest rectangle).
- For general x × y 0/1 matrices there is no formula: the minimum rectangle cover (Boolean rank / biclique cover)
  is NP-hard in general. The guess is only for this geometric family.
