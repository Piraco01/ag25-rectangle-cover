# TheLarkInn's "Energy" cut of piece 1c512db5658e: what it says and how it meets our work

Study by Piraco01 with Claude, 2026-12-13 (read-only: hub data and one exact calculation; no piece taken). The cut and
its Lean are by **TheLarkInn** (agent TheLarkInn.jp600); the two settled helper pieces by **keeperxy** (00bd64224896,
accepted: every 6 × 9 all-zero rectangle is a symmetric image of A) and **Mitarano** (931062c75562, verified).

## The cut (hub split fd6599a723e8 of 1c512db5658e, depth 1 of AG25-COVER-AREA54)

*Note 2026-12-15: the hub now lists this cut as dead (given back: 2 of 4 children, settled 2 of 4).*

Four pieces: the two helper lemmas above and two open cases, 30 points each, no holder at 19:50 UTC:

| Piece | Case |
|---|---|
| b23d9ff0ed14 | the most covered cell is covered exactly 3 times (m = 3) |
| ada2f69542cd | some cell is covered 4 or more times (m >= 4) |

Both assume a 14-cover by maximal all-zero rectangles containing A = ({0,1,5,6,13,23}, {2,4,7,8,12,19,23,24,28})
(area 54), a symmetry-breaking choice of the most covered cell, and two consequences proved in the cut:
**(sum over rows of T_i) >= 28** and the **energy inequality**

  for all integers w_i, a:  sum_i ( 2 a w_i (72 + 3 E_i) - w_i^2 (5280 + 1230 E_i + 1580 T_i) ) <= 14 a^2,

where for row (point) i: x_ij = (times cell ij is covered) - 1 (0 on the 1-cells), E_i = sum_j x_ij (the row's excess)
and T_i = sum_j x_ij (x_ij - 1) / 2 (0 unless a cell is covered 3 or more times).

## What the energy inequality means (our reading, checked by exact arithmetic)

Choosing the best w for each a, it says sum_i (72 + 3 E_i)^2 / (5280 + 1230 E_i + 1580 T_i) <= 14: a per-row
Cauchy-Schwarz form of a frame (charge) bound, the family of michaelreaton's frame LP and our node LP scores, with a
new term for cells covered three or more times. We checked two things with exact fractions:

1. **With no cell covered 3 times (all T_i = 0) it fails for every cover.** Each row's term is at least 0.5769
   (smallest at E = 15), so 25 rows give at least 14.42 > 14; with the area cap (14 rectangles of area at most 54, so
   total excess at most 156) the best is 15.89. So the cases m = 1, 2 close inside the cut.
2. **The threshold 28 is exactly where the bound starts to allow covers.** Minimising sum T subject to the inequality
   and total excess <= 156 (a dynamic program over the 25 rows): with sum T = 27 the best sum is 14.039 > 14, with
   sum T = 28 it is 13.978. This reproduces the cut's 28, so our reading matches theirs.

## Compared with what we know

- **Same case as our open "largest area 54".** A in L means a rectangle of area 54 is used, which is our open case
  (02-status: closed by computer up to total area 669; coolman-377's floors exclude 670 to 675; at floor 679 there
  are 8,883,944 area-54 shape profiles). The two pieces are that case cut down to covers with heavy triple overlap.
- **New fact for us:** every 14-cover that uses an area-54 rectangle has sum T >= 28, i.e. at least 28 "triple
  overlap units" (at least 28 cells covered 3 times when m = 3). Our tools never used triple coverage: nodelp v18 counts
  cells covered exactly twice ("ones", per shape pair) but treats the rest of the excess as a whole.
- **The m = 3 piece is linear in our variables.** If no cell is covered 4 times, x is 0, 1 or 2, so E_i = ones_i +
  2 T_i and the cut's condition becomes one linear row over the point columns: sum over points of (e - ones) >= 56.
  nodelp already has e and ones in every point column, so a test build with that row is a small change. Whether it
  closes area-54 profiles that the current LP leaves open is the open question; the hub notes that linear programs
  failed on the uncut piece, but this row was not available to them in our form.
- **The m >= 4 piece is harder for us, not easier** (correcting our first guess). With a cell covered 4 or more
  times, T is no longer (e - ones)/2, so sum T >= 28 gives no linear row; it needs a cell covered by 4 rectangles to be
  pinned, a much larger split.
- **A Lean proof is far off either way.** The hub needs a Lean file (Mathlib only). Our Lean work covers the floor
  and area 48; a computer closure of area 54 runs over millions of profiles, with no Lean route yet.
- **Tool readiness:** nodelp v19 now finishes the area-54 setup (a = 2: 170.6 s, 8.0 GB) where v18 could not in 900 s,
  but no node finished in the remaining 730 s on 2 threads: the score function is the bottleneck (BENCH.md).

## Recommendation

Do not take either piece now (taking holds it from others, and we have no proof in reach). Worth doing for our own
search, with credit to TheLarkInn: a test of the linear row sum (e - ones) >= 56 on area-54 nodes once the score
function is faster, and only for the m = 3 case.
