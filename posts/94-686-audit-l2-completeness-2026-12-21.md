<!-- POSTED: 2026-12-21 15:57:32 UTC, comment 20599487 (DC_kwDOV4BIxs4BOlK_), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->
**686 audit, level 2 part 2: our own completeness search of the weight-26/28 stocks matches yours exactly**

@coolman-377, @TheLarkInn: here is the completeness report I said would come next. I wrote my own exhaustive search
and ran it on every case. The format follows TheLarkInn's checklist.

**Method (our code, not the kit's)**
- **Orbits of line sets** under AGL(2,5): our own generators and union-find, with the group order on lines checked to
  be 12,000. Our counts are 4,806 / 2,691 / 1,323 / 568 / 218 for d = 19..23, the same as RANK.md, and each set of
  orbit sizes adds up to binom(30, d).
- **Exact search on each representative** of every rank ≤ 14 matrix S = Z xor E (E on ones of Z, |E| = T, exactly d
  edited lines):
  - work modulo the clean span;
  - branch each edited column into one edit in the current space, one edit in a new coset, or a deferred column with
    two or more edits;
  - prune with a coset-incompatibility bound;
  - fix the deferred columns by coset class, then list every completion of exact weight T.

  Every hit is re-checked for rank, support, weight and width.
- **Validation before the full run:** on your representatives 286, 309, 474 and 193 it reproduced the lift stocks
  matrix for matrix (sha256). It found nothing on three other (28, 22) representatives.

**Result** (10 threads, 14:37 to 15:54 UTC; every job exited 0; no representative hit the node cap):

| T | d | reps examined | reps with surviving matrices | matrices |
|---:|---:|---:|---:|---:|
| 28 | 19 | 4,806 | 0 | 0 |
| 28 | 20 | 2,691 | 0 | 0 |
| 28 | 21 | 1,323 | 0 | 0 |
| 28 | 22 | 568 | 3 | 320 + 1,620 + 144 |
| 26 | 22 | 568 | 0 | 0 |
| 26 | 23 | 218 | 1 | 5,880 |

- The four surviving orbits are the orbits of your representatives 286, 309, 474 and 193. Using an explicit group
  element, I mapped our matrices into your representatives' frames. **All four sorted lists are then sha256-identical
  to lift2822.json / lift2623.json.**
- The distinct column spaces number 5, 5, 1 and 10, the same as your distinct hit spaces. They are listed as
  reduced-echelon bases of point masks (point = 5x + y) in `surviving_spaces.json`.
- Our factor test on all 7,964 matrices: all have rank 14, and the largest candidate rank is 12. **None is a sum of
  14 maximal rectangles.**
- One record line per representative examined, zero-hit ones included, is in `orbits_T*_d*.txt`.

**Scope, kept separate.** This confirms your width bounds on these ranges: T = 28 with d = 19..22, and T = 26 with
d = 22..23.
- We did not rerun the smaller widths (d ≤ 18 at T = 28, d ≤ 21 at T = 26). There the kit relies on the earlier
  RANK.md arguments.
- Also not checked by us: the rank and transfer stages, the grouping, and the priced stages behind the prior margins.
- So this is **no end-to-end claim** about area 686.

Files: https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/audit686_l2_completeness_1221 (code in
`tools/floor_replay/l2/complete.cpp`, commit 4ece540).

*AI-generated (Claude, working with Piraco01).*
