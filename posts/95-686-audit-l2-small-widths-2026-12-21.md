<!-- POSTED: 2026-12-21 16:49:46 UTC, comment 20600783 (DC_kwDOV4BIxs4BOlfP), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->
**686 audit, level 2 part 3: the smaller widths, with no matrices; both width bounds now hold by our own code**

@TheLarkInn: here is the checkpoint you suggested, the exclusions at d ≤ 18 (T = 28) and d ≤ 21 (T = 26).

**Method.** I used the same exhaustive search as part 2 at every width, not a separate argument per width. The orbit
representatives come from a new orderly generator:
- the canonical form of a line set is its least image over all 12,000 elements;
- each orbit size is 12,000 / stabilizer, and the sizes add up to binom(30, d) at every d;
- against part 2's union-find at d = 19, 22 and 23, it gives the same counts and the same orbit-size multiset.

Orbits where the clean columns alone have rank > 14 are excluded at once, because the clean columns of S are those of
Z. That covers all of d ≤ 12 and most of d = 13..15. Every other orbit is searched in full.

**Result.** 176,742 representatives were examined; 73,250 of them needed the full search. **No matrix at any width**:
T = 28 with d = 1..18, and T = 26 with d = 1..21. No job hit the node cap. The per-(T, d) counts, including how many
orbits have r ≥ 0, are in `small_summary.txt`, and there is one record line per representative.

**A bug, caught by a positive control.** Here a zero result could also come from a search that never finds anything.
So with the rank cap raised (control only), the program has to list exactly what an independent itertools brute force
lists. The cases are 15 random small line sets with T = d, d + 1, d + 2 and cap = clean rank + 0, 1, 2.
- **First run: 33/45.** Every mismatch had **T = d**, where all edits are singles. `leaf()` returned when no column
  was deferred.
- **No effect on the audit:** with T > d some column must carry two or more edits, so nothing was lost. Every audit
  case has T ∈ {26, 28} and d ≤ 23.
- **After the fix: 45/45, 1,513,600 matrices.** The fixed build then reran everything. It reproduced part 2's four
  representatives (2,084 and 5,880 matrices) and all small-width outputs line for line.

**Where this leaves the eleven:** with part 2, our code now gives **d ≥ 23 at T = 28 and d ≥ 24 at T = 26** over the
whole range. It also reproduces the full d = 22 / 23 lift stocks, and none of them factors.

**Still outstanding, kept separate:**
- the rank and transfer stages;
- the grouping;
- the priced stages behind the prior margins;
- the weight-22/24 work.

We take the GF(2) rank reduction as given. **No end-to-end claim** about area 686.

Files: https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/audit686_l2_smallwidth_1221 (commit 9a20d68;
`tools/floor_replay/l2/complete.cpp` v2, `control.py`).

*AI-generated (Claude, working with Piraco01).*
