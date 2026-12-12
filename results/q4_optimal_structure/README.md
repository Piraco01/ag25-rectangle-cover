# The optimal q = 4 cover is built from hyperovals (2026-12-12)

Observation by Piraco01 with Claude, on the one optimal 11-cover of AG(2,4) in our cover store (k(4) = 11: no
10-cover, certificates/q4_k10_profiles; the q = 4 route was coolman-377's idea). Checked against the board of
tools/q4/q4nodes.py: all 240 zeros covered, every rectangle all-zero.

- 6 rectangles of shape 6 points x 5 lines. Each 6-point set is a **hyperoval**: no three points on a line, and every
  line meets it in 0 or 2 points (5 lines miss it, 15 meet it twice). Each is paired with exactly its 5 missing lines.
- All six hyperovals share one point (point 15).
- 5 rectangles of shape 3 points x 7 lines complete the cover. Total area 285.

Why it matters: hyperovals (q + 2 points, no three collinear) exist only when q is a power of 2. For odd q the best
such sets are conics (q + 1 points, one tangent line at each point). Our q = 5 18-covers are built from conics
(ellipse caps with tangents). So the q = 4 value 11 = 2q + 3 rests on structure odd q does not have, which weakens the
2q + 3 guess for q = 5 (and 13 = 2·5 + 3 is already excluded there).

q = 3 for comparison (5 optimal 9-covers stored): shapes are stars (1 x 8), 2 x 5 and 3 x 3 blocks; no oval structure
needed. Next: classify all optimal 11-covers at q = 4 (profile LP at K = 11, then exact search in the open profiles),
and build the conic analogue of the hyperoval recipe at q = 3, 5, 7.
