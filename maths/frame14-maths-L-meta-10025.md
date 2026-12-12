# Frame constants for the K = 14 charge certificate on our board (L-meta-10025), 2026-12-10

Board: 25 points (rows, 24 zeros each) x 30 lines (columns, 20 zeros each), 6 directions, 600 zeros.
Goal: adapt michaelreaton's residual-frame charge certificate (capped 13 on 25x25) to close the cap-48 branches of 14.
Scripts: .claude/skills/pequalnp/search/frame14/ (frame.py = embedding, g14.py = checks of 1-3, caps14.py = 4-5).

## 1. Frame (done earlier today, re-used)
- Rows: centre each of the 6 parallel classes (5 lines each), append row sum / sqrt(2880). Gram of the 25 rows = 5I exactly.
- Columns: centre over the 25 points, append column sum / sqrt(2400). Gram has 25 eigenvalues exactly 5 (norm^2 25/6 each).
- A cover by K rectangles has rank <= K, so each side leaves total squared residual >= 5(25 - K): **55 per side for K = 14**
  (his board: 40 per side). Checked tight on 1,532 real covers (margin 0.00).

## 2. Per-line residual bound in (excess e, q = sum of squared cell excesses)
Scalar fit of the line's covered vector: residual <= H(n, a, t) = (n t - a^2)/(n + 2a + t), dH/dt = (n+a)^2/den^2 > 0.
- Row (point): n = 5, a = 5E/24, t = sum_d (q_d - s_d^2/5) + E^2/2880 <= q - 19E^2/576 (uses sum_d s_d^2 >= E^2/6):

      g_row(E, q) = (2880 q - 120 E^2) / (2880 + 240 E + 576 q - 19 E^2)

- Column (line): n = 25/6, a = 5F/24, t = q - 19F^2/480 exactly:

      g_col(F, q) = (12000 q - 600 F^2) / (12000 + 1200 F + 2880 q - 114 F^2)

- Denominators > 0: q >= E^2/24 (row) and q >= F^2/20 (column) give 576q >= 24E^2 and 2880q >= 144F^2.
- Checks (g14.py): g = H at the t bound in exact rationals; the true residual <= g on 3,000 random rows and columns;
  g_row(24,24) = g_col(20,20) = 0 (uniform excess 1 = the line scaled).
- Possible sharpening later: the row bound drops the per-class sums s_d (a profile knows them).

## 3. Linear bounds (his 0.806 e)
g(e, e^2) <= s e for every e (q <= e^2), with s_row = 1380/1397 ~ 0.9878 and s_col = 950/1061 ~ 0.8954 (max at e = 2).

## 4. Per-line excess caps (one line with excess > cap pushes that side below 55 by the linear route)
| cap c | X <= 14c - 600 | row total, linear (need 55) | col total, linear | row excess <= | col excess <= |
|---|---|---|---|---|---|
| 48 | 72 | 71.1 | 64.5 | 21 | 14 |
| 49 | 86 | 85.0 | 77.0 | 35 | 29 |
| 50 | 100 | 98.8 | 89.5 | 49 | 43 |
| 54 | 156 | 154.1 | 139.7 | 105 | 99 |

## 5. Area budget and shapes
The frame needs X >= 63 (floor 663); cap c gives X <= 14c - 600. So the deficits from c over the 14 rectangles sum to
<= 14c - 663: 9 for cap 48, 23 for cap 49, 37 for cap 50.
Cap 48 shapes (points x lines), areas 39..48: 6x8, 4x12, 8x6 (48); 9x5, 5x9, 3x15 (45); 11x4, 4x11 (44); 3x14, 6x7, 7x6 (42);
5x8, 10x4, 8x5 (40); 13x3 (39). Thin shapes (1x24, 20x1, 2x19, ...) are excluded by the budget, unlike in the capped floor test.

## 6. Where this stands against his solved cases
| | his a=4 | his a=13 | ours cap 48 |
|---|---|---|---|
| X budget / frame | <= 54 / 50 | <= 72 / 50 | <= 72 / 63 |
| target (both sides) | < 80 | < 80 | < 110 |
| linear route (both sides) | 87.0 | 116.1 | 135.6 |
| reduction needed | 8% | 31% (LP found 37%) | 19% |

## 7. Next (not started)
Profile LP for our board: a row profile = multiset of the shapes through a point, widths (lines) summing to 24 + E,
E <= 21; a column profile = heights (points) summing to 20 + F, F <= 14; deficit <= 9; heavy cells (r >= 2) charged by
shape signature, +c on the row side and -c on the column side. Then round the dual to an integer certificate, check it
exactly, and later emit Lean. If the LP value is < 110, all cap-48 branches of 14 close without search.
Caps 49/50/54 have much larger budgets (X up to 86/100/156); not expected to close the same way.

## Node LP (2026-12-10): the frame LP with some rectangles fixed

Setting: an engine node fixes rectangles R_1..R_f (the anchor and the pieces chosen so far); a cover through the node
adds L = K - f more. For a case (K, largest area c with a in [alo, ahi], others <= c2, area >= 600 + xmin) the
whole-case LP has, per side, ONE pool of 25 (30) profile slots. The node LP keeps every row of it and replaces the pool
by one convexity row per point p (line l): sum_cfg y_{v,cfg} = 1. Point/line v may only use a profile cfg with
  (i)   cfg >= F_v componentwise (F_v = shapes of the fixed rectangles through v),
  (ii)  width(cfg) - width(F_v) >= u_v (u_v = zeros of v not covered by the fixed rectangles: the free rectangles
        through v must cover them, each covers at most its width of them),
  (iii) |cfg| - |F_v| <= L;
and the shape counts satisfy x_i >= (fixed count of shape i). A real cover through the node gives, for each v, its true
profile and pattern (allowed by (i)-(iii)), so it is a feasible point with t >= 5(25 - K): value < 5(25 - K) closes
the node. With nothing fixed the node LP equals the whole-case LP (average the per-v solutions: the LP is symmetric
under any permutation of points/lines, and the whole-case LP is exactly the averaged form).

Column generation bound: the value is the max of t; with master objective -t*, duals y and least reduced cost m_v <= 0
of a profile column at v, every column outside the master has reduced cost >= m_v in its block, and each block has
sum y = 1, so t(LP) <= t* - sum_v m_v (Lagrangian bound; valid at EVERY round). Tag rows carry penalty slacks, which
make the master a relaxation, so the bound stays valid; a node can close before convergence.

## Node certificate (2026-12-10, item 4; design, not built yet)

Goal: a closed node must come with numbers anyone can check exactly, as for the whole-case certificates (cap 48,
cap 49 a=1, floor668_*), without trusting the LP solver or nodelp.

Data in the certificate: the case (K, cap, c2, alo, ahi, xmin, xmax, shapes); the node's fixed rectangles as
(point mask, line mask); multipliers lam_0, lam_1 >= 0 (score rows), pay_i^s (shape-incidence rows), charges c_T
(heavy-cell tag rows), mu (cells-covered-twice row), A (area row), anc (cap-count row); all on the 1e-6 grid.

The checker recomputes everything else itself from the rectangles: F_v, u_v, L = K - f, the classes of points/lines
with equal (F_v, u_v), and each class's allowed profiles by rules (i)-(iii) of the node LP.

Inequality. For any cover through the node, with t = min(point score sum, line score sum):
  (lam_0 + lam_1) t <= sum_s lam_s S_s, and adding the identities (each = 0 for a real cover)
  sum_s sum_i pay_i^s (sum_v cfg_v,i - members_i^s x_i),  sum_T c_T (points with tag T - lines with tag T),
  mu (cells covered twice, point side - line side)
gives (lam_0 + lam_1) t <= sum_v B_v(cfg_v, pattern_v) + G(x), where B_v is the per-point (line) bracket
  lam_s * score(pattern) + pay^s . cfg (+/-) charges of its tags (+/-) mu * ones
and G(x) = - sum_i (pay_i^0 members_i^0 + pay_i^1 members_i^1) x_i.
  * Per class c: base_c = max of B over its allowed profiles x every pattern of each (the checker enumerates them, in
    C++ with threads, exactly as chk14 does for the whole case). sum_v B_v <= sum_c |c| base_c.
  * x part: x_i >= fixed count of shape i, sum x = K, area in [600+xmin, 600+xmax], cap count in [alo, ahi]. With
    g_i = -(pay_i^0 m_i^0 + pay_i^1 m_i^1) - A area_i - anc top_i:
    G(x) <= sum_i fix_i g_i + L max_i g_i + max(A(600+xmin), A(600+xmax)) + max(anc alo, anc ahi).
Closed if sum_c |c| base_c + (x bound) < 5(25 - K)(lam_0 + lam_1).

Soundness rests on: the frame need (premise, as for every certificate), the per-line score bounds, the excess caps and
deficit budget of the case, and rules (i)-(iii). The penalty slacks of the LP play no part: in the certificate the tag
and ones rows are exact identities, so any charge values are allowed.

Build plan: nodelp writes the rounded duals of a closed node (plus a repaired base per class, computed from the duals
the same way lp14mt does); a new C++ checker (threads, cores file) recomputes classes, allowed lists and every base_c
exactly in integers on the 1e-6 grid; a Python wrapper only prints the verdict.
Update (built): the checker does not use the area / area-cap multipliers. It solves the shape-count part exactly as a
small LP (z = x - fixed >= 0, sum z = L, total area and area-cap count inside their windows; an optimum uses at most 3
shapes, all such bases enumerated, Cramer's rule in exact integers). This is at least as tight as the dualised form
and caught a loose first draft (bound 360 instead of the true ~ -230 + ...).

## Premise chain for the area floor (2026-12-10)
1. Floor 663 for K = 14 (michaelreaton; our exact-rational recheck in floors_exact.json). Not Lean.
2. The per-line score bounds g (derivation above; checked on random lines and 702 real covers). Not Lean.
3. Given 1 and 2: four whole-case certificates at total area <= 668 (xmin 63, xmax 68), one per largest area 48 / 49 /
   50 / 54 (frame14/certs/floor668/capNN.cert), each verified by chk14node (exact integers). The largest maximal
   all-zero rectangle has area 54, so the four cases cover every 14-cover. => total area >= 669 (agrees with coolman-377).
4. From here on, every K = 14 LP and engine run may use xmin = 69 (engine: floor = 669 - anchor area in a branch).
   Certificates written at xmin 63 stay valid (weaker premise).

## General q (2026-12-12): the residual frame for AG(2, q)

michaelreaton's residual frame, with its constants derived for any order q (q^2 points, q^2 + q lines, q + 1
directions, q^2 - 1 zeros per point, q^2 - q per line). Checked in exact rationals by `tools/frame_q.py` on q = 4 and 5.
- Rows: centre each direction's q lines, append the row sum / sqrt(c_row), c_row = q (q^2 - 1)^2. Gram = qI.
  n = q, a = qE/(q^2 - 1), t = Q - m/q + E^2/c_row with m = sum_d s_d^2 >= E^2/(q + 1).
- Columns: centre over the points, append the column sum / sqrt(c_col), c_col = (q^2 - q)^2 (q + 1). Gram^2 = q Gram
  (eigenvalues q, q^2 times), norm^2 n = q^2/(q + 1); a = qF/(q^2 - 1), t = Q - F^2/q^2 + F^2/c_col exactly.
- Need per side for K rectangles: q (q^2 - K): 55 for q = 5, K = 14; **24 for q = 4, K = 10**.
- Class packing (heavy cells per point): q + 1 bins (directions) of capacity q - 1.
q = 5 gives back 2880, 2400, 25/6, 5/24, 19/576, 19/480 and 55.
