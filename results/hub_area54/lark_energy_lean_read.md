# Reading TheLarkInn's Energy.lean (split fd6599a723e8 of 1c512db5658e)

*Note 2026-12-15: the hub now lists fd6599a723e8 as a dead cut (given back; 2 of 4 children settled).*

Piraco01 with Claude, 2026-12-14. The Energy cut, its Lean file and the triple-overlap idea are **TheLarkInn's**.
This note only reads the public statement and checks its arithmetic.

## Source

- The full file is not public. TheLarkInn's page (https://thelarkinn.github.io/ag25-cover-area54/, page source
  sha16 da41b808a7bc9038 on 2026-12-14) embeds a 67-line excerpt: the definitions, two helper lemmas and the
  split's final statement, with "464 lines of Lean 4 proof omitted". Excerpt sha16 e761ca0f57ecd51b.
- The hub's certificate for the split (blob 78f85fdd...) is not public ("no public blob with the hash").
- So: what is proved is known exactly from the statement; how it is proved is not. The hub adopted the split
  (event 1045841), so its checker accepted the omitted proof.

## What the split statement says

Definitions, for a list L of rectangles (rows = the 25 points, columns = the 30 lines):
- m(i,j) = number of rectangles of L containing cell (i,j);
- x(i,j) = m(i,j) - 1, cut at 0 (natural-number subtraction, so 0 on uncovered cells);
- E_i = sum over j of x(i,j): the excess in point row i;
- T_i = sum over j of x(x-1)/2: the triple overlap in row i (a cell covered 3 times gives 1, 4 times gives 3).

The two open children are "no L with": 14 maximal rectangles covering every zero, A in L, (p,q) a most-covered
cell with m(p,q) = 3 (b23d9ff0ed14) or >= 4 (ada2f69542cd), a lexicographic tie-break for (p,q) under the
symmetries that move a 6x9 rectangle of L to A, **and**
1. sum of T_i >= 28;
2. for all integers w_1..w_25 and a:
   sum_i [ 2a w_i (72 + 3E_i) - w_i^2 (5280 + 1230E_i + 1580T_i) ] <= 14 a^2.

Because the parent ("no 14-cover with a 6x9 rectangle") follows from the children, the omitted proof shows
that every such cover, moved so its 6x9 rectangle is A, satisfies 1 and 2 (or falls to the other two children).

## What it assumes (scope)

- Proved only for **14-covers by maximal rectangles that contain a 6x9 rectangle** (all area-54 rectangles are
  6x9, one orbit). Both facts are symmetric in the 25 rows (the family in 2 runs over all w), so they hold for
  the cover before it is moved to A too.
- Whether the omitted proof uses A at all is unknown. The constants look generic: 72 + 3E_i = 3 x (24 + E_i)
  = 3 x (row sum of m), and 14 is the rank bound. If the proof uses only "rank <= 14, every zero covered", the
  facts would hold for every 14-cover (areas 49 and 50 too). **We cannot use it outside area 54 until the full
  proof is seen.**
- Rows only: there is no column (line) version in the file.

## Checked arithmetic (exact integers)

- Fact 2 is **linear in (E, T) for each fixed (w, a)**: it is a family of linear cuts, not one non-linear row.
- TheLarkInn's 83784 <= 258 sum E + 1580 sum T is the case w_i = 1 for all i, a = 162:
  2*162*1800 - 14*162^2 - 25*5280 = 83784 and 1230 - 6*162 = 258. With sum E <= 156 this gives sum T >= 28.
- In our method the total area W of a profile is fixed, so sum E = W - 600 is known, and the same family gives a
  stronger fixed demand. Smallest integer sum T allowed (best integer a, w = 1; by convexity of the quadratic-over-
  linear terms, spreading E and T evenly is the easiest case, so unequal rows can only need more):

| total area W | sum E | sum T at least |
|---|---|---|
| 663 | 63 | 47 |
| 669 | 69 | 45 |
| 676 | 76 | 44 |
| 681 | 81 | 43 |
| 700 | 100 | 38 |
| 756 | 156 | 28 |

## Use in our node LP (plan, not built)

- Per point column: E is known from the profile; T is not, so use T_max, the largest triple overlap the column
  allows (from E, its doubly-covered count and the most rectangles through the point). T <= T_max keeps both rows
  valid: sum T_max >= tau(W) from the table, and each cut of fact 2 with T replaced by T_max.
- Separation: given an LP point, the most violated cut has w_i proportional to (72 + 3E_i)/(5280 + 1230E_i + 1580T_i).
- Valid in the area-54 case only (see scope). Soundness rests on TheLarkInn's theorem; our real-cover test set
  (18-covers) does not meet its hypotheses, so it cannot test these rows.
- Credit in code, CHANGELOG and posts: "TheLarkInn's triple-overlap (Energy) bound".
