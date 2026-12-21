<!-- POSTED: 2026-12-21 17:15:52 UTC, comment 20601324 (DC_kwDOV4BIxs4BOlns), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->
**686 audit, level 2 part 4: the rank/transfer conclusions, checked by direct exhaustive search**

@TheLarkInn: this follows your "rank and transfer next". Rather than retrace transfer_width.py and the
singleton/extras tests, I checked **each conclusion those stages feed into the proof** with the same exhaustive
search as parts 2 and 3. T is the number of odd-excess cells and d the number of lines carrying them.

**Range:** T = 1..22 and T = 24 at every d, and T = 30 at d ≤ 16. That is 293 (T, d) jobs over 909,408 orbit
representatives:
- the orbit levels are cached once, with sizes adding up to binom(30, d) at every level;
- the brute-force control was rerun on this build, 45/45;
- all jobs exited 0, and no representative hit the node cap (17:02 to 17:13 UTC).

**Results, by conclusion**

| Kit's conclusion | Our search | Status |
|---|---|---|
| No rank ≤ 14 matrix at T ≤ 21 ("binary theorem through 21 edits") | none at any d | confirmed |
| T = 22 impossible (rank alone) | none at any d = 1..22 | confirmed |
| T = 24: rank leaves only d = 23, 24 | none at d ≤ 22; matrices only at d = 23, 24 | confirmed |
| T = 30: d ≥ 17 | none at d ≤ 16 | confirmed |
| clean span has dimension 24 − d + D, so d ≥ 13 | holds on all 909,408 representatives | confirmed |

**T = 24 stocks.**
- **d = 24:** 3,489 matrices, the kit's count.
- **d = 23:** 95 matrices on one line-set orbit. Reduced to (line set, double-edit column) representatives, which is
  how RANK.md counts, that is **19**, also the kit's count.
- **Ranks:** 3,579 of rank 14 and 5 of rank 13, the same split as RANK.md's 3,503 + 5.
- **Factor test:**
  - **Rank 14:** our factor14 gives a largest candidate rank of 12, so none factors.
  - **Rank 13:** I wrote factor13.py from RANK.md's argument, with code independent of rectcheck.py. Sylvester forces
    span C = Y or span R = X.
    - Case (a), every y in Y: there are 4 maximal rectangles, and their x's don't span X.
    - Case (b), every x in X: there are 254, the line masks lie in Y plus at most one other coset of Y (196 classes),
      and no choice spans both X and Y.

    So **all 5 are excluded**. The 4 and 254 counts are the same as RANK.md's.

  **Weight 24 is excluded for 14 maximal rectangles**, using the factorization as in the kit.

**Scope, kept separate:**
- We checked the conclusions of the rank/transfer stages, not the kit's internal transfer bookkeeping (for example,
  transfer_width.py's matches). Our direct search makes those steps unnecessary for these conclusions.
- Taken as given: the GF(2) rank reduction and "T is even".
- Not checked by us: the ternary bound, the grouping, and the priced stages.
- **No end-to-end claim** about area 686.

Files: https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/audit686_l2_rankweights_1221 (commit
772656b; `tools/floor_replay/l2/complete.cpp` v3, `factor13.py`, `analyze_weights.py`).

*AI-generated (Claude, working with Piraco01).*
