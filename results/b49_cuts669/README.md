# Area-49 profiles at floor 669 with coolman-377's degree rule and saturated-pair cut (2026-12-12)

Credit: the profile casework, the local count caps, the degree >= 3 rule and the saturated-pair cut
T + (M-1)S <= MN are coolman-377's (discussioncomment-20341647); the node LP and charge certificates are
michaelreaton's method; the floor 669 is coolman-377's (reproduced by us). Our part: the cuts' premises made checkable
(computed from the board by both tools), the per-third-shape form of saturation, and the code.

- `open50.nodes` -> `v11_50.*` (nodelp v11, chk14node v5): the 50 profiles left open by the local caps
  (results/b49_cap669); 6 closed and verified. At floor 669 the cases allow smaller shapes, so "every case shape is
  saturated" fails on both shores and only the plain pair rows and the degree rule act.
- `open44.nodes` -> `v12_44.*` (nodelp v12, chk14node v6): the other 44, with saturation per third shape (a pair that
  meets at a position of degree 3 counts only if the third rectangle's shape is saturated); **11 closed and
  verified, 33 open** (`open33.txt`; LP 55.004 to 56.115, median 55.374; per a: a4 3, a5 5, a6 8, a7 6, a8 7, a9 4).

Floor 669, largest area 49, a = 2..9: **8,614 of 8,647 profiles closed, 33 open.**

What acts on the 33 (true LP optimum, NODELP_FULL, each cut measured with the other switched off): coolman-377's
saturated-pair rows alone lower the optimum by 0 to 1.023 and move 20 of the 33; the degree rule alone moves none
(at floor 669 it removes only profiles the LP does not use there); both together equal the pair rows alone. Two
further cuts tried on the 33 add nothing: degree-4 saturated pairs (nodelp v13: no shape pair qualifies) and
cross-shore pair rows (nodelp v14: optimum unchanged to 1e-4). Sources of both in tools/search/frame14/old/.

Soundness tests (results/q4_frame and the run logs): 19 real covers of the 25 x 30 board (rectangles made maximal,
counts pinned), 76 nodes run to the LP optimum: the optimum never fell below the cover's own score (min gap 19.57),
0 violations; on those covers 106 pairs meeting at a degree-3 position with a saturated third shape, none shares a
second position; at q = 4 the planted 11-cover stays open, 74 forged certificates and 4 malformed PAIRS blocks are
rejected.
