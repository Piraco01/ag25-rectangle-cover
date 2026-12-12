# Cut options 1, 2 and 4 (2026-12-12): what each gave

Piraco01 with Claude. Premises and methods: floor 679 and the shape-profile casework are coolman-377's; the LP and
charge certificates are michaelreaton's method; the ones row (cells covered twice, matched between points and lines)
and the cell-excess histogram idea are coolman-377's.

**1. Overlap-level rows (S2 - S3 <= E <= S2, from the 12d layer-stack measurement): implied, not built.** The node LP
already matches the whole cell-multiplicity histogram between points and lines (charge tags for cells covered 3 or
more times, coolman-377's ones row for cells covered twice). E, S2 and S3 are linear in that histogram, so these rows
follow from it. The pair form (shared points with shared lines) was v14, with no gain. What would be new: matching
the cells covered exactly twice by shape pair (a ones row per pair). That would be a larger change to the LP and pricing; it isn't built.

**2. Floor 680 with our LP: out of reach.** Total area exactly 679 (XMIN = XMAX = 79), one case per a, nodelp v12,
run to the optimum (`x679_4950.*`). Area 49: 3 of 14 cases open (a = 7, 8, 9: 57.32, 57.11, 55.87). Area 50: 10 of 14
open (55.83 to 57.55). Needs < 55. Raising the floor stays with coolman-377's histogram method.

**4. Rounding (integrality) cuts: test, nodelp v17 (`NODELP_MIP=SECS`).** Each open node's final LP is solved again
as a MIP with whole-number column weights and shape counts, every penalty slack fixed to 0. Only the generated
columns are used, so the MIP value is a lower bound on the integer model's optimum. On the 33 open area-49 profiles
(`o33_v17mip.jsonl`, 60 s limit, all solved to optimality):
- 10 of 33 have MIP value >= 55 (55.18 .. 55.85): **no rounding cut can close these**;
- 23 of 33 drop below 55 (53.80 .. 55.00): inconclusive, since other columns could raise the integer value. Closing them
  this way would need branch-and-price with checkable branch certificates, which is a large build.
