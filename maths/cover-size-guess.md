# An educated guess: how many rectangles does the AG(2, q) board need?

Piraco01 and Claude, 2026-12-11. **A guess (conjecture), not a result.** Three exact data points (q = 4 by computer), one open case.
Corrected the same day after coolman-377's reply (megathread #222671, discussioncomment-20317550): the largest arc is
*not* always the biggest rectangle (section "Correction: maximal arcs").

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
| 4 | 16 × 20 | 240 | 30 (hyperoval: 6 points × 5 lines) | **11**, by computer (no 10-cover: exact search and an integer program agree, 2026-12-12; results/q4/) |
| 5 | 25 × 30 | 600 | 54 (oval: 6 points × 9 lines) | 14 to 18 (18 found; no 13-cover, michaelreaton; no 14-cover in progress; see "What a 14-cover would need") |

## What a 14-cover would need at q = 5 (added 2026-12-14)

Two results from others say a 14-cover would have to overlap heavily. Neither decides 14.

- **Total area at least 681** (coolman-377: the exact-area-680 exclusion on top of the floor 680; megathread #222671,
  discussioncomment-20385216). Replayed by coolman-377's own tools (Astra, Mission Control); not in Lean and not yet on
  the hub. So at least 81 excess coverings.
- **Triple overlap** (TheLarkInn, the Energy split fd6599a723e8 of hub task 1c512db5658e, adopted by the hub, later given back
  (a dead cut on 2026-12-15: 2 of 4 children settled)): a
  14-cover containing a 6 × 9 rectangle has at least 28 units of triple overlap (cells covered three or more times,
  counted per point row). With the total area fixed, the same inequality asks more: at least 43 at total area 681
  (our arithmetic; results/hub_area54/lark_energy_lean_read.md). Only the area-54 case is proved.

This supports the 2026-12-12 revision below (k(5) more likely above 14), and is still not evidence that decides it.

## The projective sibling (added 2026-12-14)

The board of L-meta-10008 (MoistGavin, discussion #222660: cyclic shifts of the 31-bit mask 1141899472) is the
non-incidence matrix of the projective plane PG(2, 5): its six 1-bits {4, 6, 7, 20, 26, 30} form a perfect difference
set mod 31 (checked by us). Deleting one line (the line at infinity) and its q + 1 points leaves exactly the AG(2, q)
board, so **our board is a submatrix of the projective one**, for every q. Hence

  k_AG(q) ≤ k_PG(q) for every q,

since a cover of the projective board restricts to a cover of ours. Lower bounds on the projective board do not
transfer to ours; covers do (a projective 17-cover would give an affine one). The guess suggests a companion:
**k_PG(q) is linear in q too**. Not tested; q = 2, 3 and 4 could be computed with tools/q4 (a search run, not done).

## Two bounds for every q

- **Upper: k ≤ q².** One rectangle per point (the point × the q² − 1 lines it misses). Exact at q = 2 and 3.
- **Lower, from area.** For h points, the lines missing all of them number at most q² + q − h(q + 1) + h(h − 1)/2,
  with equality exactly when no three are collinear (an arc). The biggest rectangles found at q = 4 and 5 are the
  largest arcs: an oval (q + 1 points, odd q) with (q + 1)(q − 2)/2 lines, area (q + 1)²(q − 2)/2; a hyperoval
  (q + 2 points, even q) with area (q + 2)(q + 1)(q − 2)/2. *If* the largest arc stays the biggest rectangle,
  area alone gives

  k ≥ q²(q² − 1) / ((q + 1)²(q − 2)/2) = 2q²(q − 1) / ((q + 1)(q − 2)) ≈ 2q + 4/q   (q = 5: 11.1).

  (Assumption: the area bound for larger non-arc sets is not tight; we have not proved the oval is the maximum.)
  **This assumption is false in general; see the next section.**

## When a rectangle can take one more row: nuclei (added 2026-12-14)

A rectangle with point set S and the lines missing S can take one more point x exactly when every line missing S also
misses x, i.e. every line through x meets S. For |S| = q + 1 the q + 1 lines through x then meet S once each: x is a
**nucleus** of S (finite-geometry name, Mazzocca). Blokhuis and Wilbrink proved a (q + 1)-set that is not a line has
at most q − 1 nuclei, which explains the "at most 4 extra rows" limit in the hub's note 11 at q = 5. Pointer from
kupitzc (discussion #222705); the hub's note now cites it. We have not read the paper; the equivalence above is ours.

## Correction: maximal arcs (coolman-377, checked by us)

coolman-377 pointed out that larger point sets can win. A *maximal arc* of degree n (n points on every line that
meets it) exists in AG(2, q) for even q and every n = 2^k ≤ q (Denniston); it has (n − 1)q + n points and
q(q − n + 1)/n − 1 affine lines that miss it. For n = 2 this is the hyperoval. At q = 16 the degree-4 arc gives a
**52 × 51 rectangle (area 2652)**, against 18 × 119 = 2142 for the hyperoval.

- **Upper bound for every q** (coolman-377; we checked the derivation): for h points and the w lines missing all of
  them, counting point-line incidences and Cauchy–Schwarz give w ≤ ⌊(q + 1)(q² − h)/(q + h)⌋. The same bound follows
  from the spectrum of the incidence matrix N (N Nᵀ = qI + J, so its second singular value is √q).
- **Our own check** (`maths/tools/maxarc_rect.py`, exact GF(2^h) arithmetic, every cell tested): q = 16, n = 4 gives
  52 points and 51 external lines, every line meets the arc in 0 or 4 points, and no external line contains an arc
  point. Also q = 16, n = 2: 18 × 119 = 2142; n = 8: 120 × 17 = 2040; q = 8, n = 2: 10 × 27 = 270; n = 4: 28 × 9 = 252.
- The bound, maximised over h, equals 2652 at q = 16 (h = 52), so **2652 is the exact largest rectangle at q = 16**.
  It is not tight everywhere: q = 3 bound 12 (true 10), q = 5 bound 63 (true 54), q = 8 bound 288 (best known 270),
  q = 7 bound 182 (oval 160; true value not known).
- **Effect on the guess.** For q = 4^m, degree-√q arcs give rectangles of area about q³, so area alone only gives
  k(q) ≳ q there, not 2q (q = 16: area floor 25, while 2q + 3 = 35). The guess is **not refuted**, but its support from
  area is gone for those q: a lower bound near 2q would need structure beyond area.
- q = 4 and q = 5 are unchanged: at q = 4 the only maximal arcs are hyperovals, and odd q has no maximal arcs at all
  (Ball, Blokhuis and Mazzocca, 1997), so the board of L-meta-10025 is not affected.

## Is k(q) given by a zeta function? (checked 2026-12-11: no evidence)

- **What a zeta function does capture.** The Hasse–Weil zeta function of the affine plane, Z(t) = 1/(1 − q²t),
  encodes point counts. The board's sizes are of that kind (q² points, q² + q lines, q⁴ − q² zeros), and so is each
  fixed maximal-arc family (its rectangle has polynomial size in q and n).
- **What it does not.** k(q) and the largest rectangle are *extremal* values (a minimum or maximum over choices).
  The largest rectangle switches between families with q: maximal arcs only for even q, and for q = 2^h the best
  degree depends on h; for odd q there are none. A maximum of several such families is not a sum of powers of
  fixed numbers, which is what a zeta function's counts must be (Weil). So there is no reason to expect a
  zeta-function formula, and the even/odd split argues against one.
- **Where a zeta function does appear.** The Ihara zeta function of the point-line incidence graph encodes its
  eigenvalues (±√(q² + q), ±√q and 0). The √q eigenvalue gives the rectangle bound above and so the area-only lower
  bound on k(q). That is a bound, not a definition of k(q).
- **Data.** Three exact values (k(2) = 4, k(3) = 9, k(4) = 11; k(4) by computer, 2026-12-12, results/q4/) cannot test any formula of that kind.

## The guess

**k(q) grows linearly in q, not like q² (revised 2026-12-13).** Odd q: 2q + 3 ≤ k(q) ≲ 3q + 3. Even q: linear, no
constant guessed (the stars + hyperovals recipe, 2q + 3, works only for q ≤ 4; see the end of this note).

*Earlier version (2026-12-12):* 2q + 3 ≤ k(q) ≲ 3q + 3 for every q ≥ 3, with k(q) = 2q + 3 for even q if the q = 4
recipe extended. motoki317's q = 8 count withdrew the even part.

- 2q + 3 fits q = 3 (9) and q = 4 (11) exactly. At q = 3 it was fitted to a known value; at q = 4 it was a prediction:
  the guess was written while k(4) was open (10 or 11), and k(4) = 10 would have refuted its lower side. k(4) = 11 was
  decided on 2026-12-12 (no 10-cover, two independent programs; results/q4/), so the guess passed its first real test.
- At q = 5, 2q + 3 = 13 is already impossible, so order 5 breaks the small pattern (the "transition at order 5" idea;
  odd q has no hyperovals). The likely value there is 2q + 4 or 2q + 5, i.e. **14 or 15**.
  *Revised 2026-12-12:* motoki317's results (no star cover with 15 or 16; a 15-cover has no prime-order symmetry except
  in nine undecided forms) and the conic structure of all known 18-covers now point above 15; see paper Section 11,
  which splits the guess by parity (even q: stars + hyperovals give 2q + 3 at q = 4; odd q: no hyperovals).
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

- Only three exact values (q = 2, 3, 4), one of them a confirmed prediction (q = 4), and q = 5 is open: a trend, not
  evidence. The lower side 2q + 3 is a guess, not a bound, and is not tight at q = 5 (13 is ruled out there).
- The area lower bound used an assumption (largest arc = biggest rectangle) that is false at q = 16 (see the
  correction); at q = 4 and 5 the area numbers above still hold.
- For general x × y 0/1 matrices there is no formula: the minimum rectangle cover (Boolean rank / biclique cover)
  is NP-hard in general. The guess is only for this geometric family.
- **The even-q recipe stops at q = 4** (motoki317, #37904, 2026-12-13; general count ours): with the q + 1 stars
  through O fixed, every point P ≠ O must lie in at least two hyperoval rectangles, so q + 2 hyperovals through O need
  2(q² − 1) point occurrences but supply at most (q + 2)(q + 1). That holds only for q ≤ 4 ((q − 4)(q + 1) ≤ 0), with
  equality at q = 4; at q = 8 it is 90 against 126. So 19 at q = 8 has no construction yet; other 19-covers are not
  excluded.
