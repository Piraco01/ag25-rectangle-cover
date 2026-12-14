# Frame floors for every q: q = 3, 4, 5, 7 (2026-12-14)

Method: michaelreaton's residual frame and charge certificate. A cover by K rectangles has rank at most K, so each
side leaves a residual of at least q (q^2 − K). The per-line scalar-fit bound g_row / g_col caps how much residual one
line can supply for a given excess. Constants for general q: maths/frame14-maths-L-meta-10025.md, "General q", and
maths/tools/frame_q.py. Rebuilt for any q by Piraco01 with Claude. Item "General q" in 06-open-tasks.md.

## Files

| File | What |
|---|---|
| `floor_q.py` | exact-rational floor for each (q, K): the least total excess X for which both sides can reach the need (a knapsack over the lines, exact DP) |
| `floors_q3.txt` .. `floors_q7.txt` | its output: `q K X floor`, with floor = q^2 (q^2 − 1) + X |
| `pattern.py`, `pattern_out.txt` | test of the "even spread" rule (every line gets X / lines, rounded) |
| `hull.py`, `hull_out.txt` | test of the concave-envelope rule and the bounds on k(q) it gives |
| `run_genq.py` | the driver used for the run (1 core, BelowNormal, under a minute) |

## Results

**Check against q = 5.** The rebuild gives 669 / 662 / 656 / 651 / 645 for K = 13 .. 17. That is 669 and 651 as in
michaelreaton's floors, 662 at K = 14 (the floor proved in Lean, private repo), and 1 below his 663 / 657 / 646 at
K = 14, 15, 17. So his certificate uses a little more than this rebuild; the rebuild is the plain frame bound.

**The pattern in q.** The column side always binds. The floor is one rule for every q and K:

> X(q, K) = least X with (q^2 + q) · ĝ_q(X / (q^2 + q)) ≥ q (q^2 − K)

where ĝ_q is the concave envelope of the points (e, g_col(e, e^2)), e = 0, 1, 2, .... The envelope is a straight line
from 0 to e* and then follows g_col, which is concave from e = 2 on. e* = 2 for q = 3, 4, 5 and 3 for q = 7; for large
q, g_col(e)/e ≈ q e / (q + e^2), so e* ≈ √q.
- Small excess (large K): put e* on some lines and nothing on the rest; X ≈ q (q^2 − K) / s(q), s(q) = g_col(e*)/e*.
  s = 45/88, 264/361, 950/1061, 4018/3543 for q = 3, 4, 5, 7.
- Large excess (small K): spread evenly.

The rule matches the exact DP for every K at q = 3, 5 and 7, and is at most 1 below it at q = 4 (rounding).

**What it gives for k(q).** Take the smallest K whose floor fits in K biggest rectangles:

| q | biggest rectangle | k(q) ≥ by area alone | k(q) ≥ with the frame | k(q) |
|---|---|---|---|---|
| 3 | 10 | 8 | 8 | 9 |
| 4 | 30 | 8 | 10 | 11 |
| 5 | 54 | 12 | 13 | 14 to 18 |
| 7 | 160 if the oval (8 points × 20 lines) is the biggest; not checked | 15 | 17 | unknown |

At q = 3 and 4 the frame alone lands 1 below the true value. So for every q it gives about 2q + 1, not k(q) itself.
For large q the frame adds about 2/√3 ≈ 1.15 rectangles to the area bound.

## What a Lean proof would need

The rule is a single statement with q as a variable:
1. the frame for general q (Gram = qI for rows; eigenvalues q for columns);
2. the scalar-fit bound g_col;
3. Jensen for the concave envelope;
4. a bound on the biggest rectangle for every q.

Step 4 is where it is weakest: the biggest rectangle is known only for small q, and the oval is not always the
biggest (see maths/cover-size-guess.md, "Correction: maximal arcs"). The q = 5 Lean proof of 662 (private repo) could
be the template if it is this argument.
