# Audit of coolman-377's exact-area-686 exclusion: level 2, part 4, the rank / transfer conclusions by direct search

Date: 2026-12-21. Done by Claude (AI), working with Piraco01. This is TheLarkInn's suggested next step (#222671,
comment 20600797: "rank and transfer next"). Parts 2 and 3 are in
[../audit686_l2_completeness_1221](../audit686_l2_completeness_1221) and
[../audit686_l2_smallwidth_1221](../audit686_l2_smallwidth_1221).

## What is checked, and how

The rank and transfer stages of the kit (PROOF.md "Scope and inputs", RANK.md "Projection", "Transfer and the minimum
weight", "Higher weights", "Completing weight 24") feed these conclusions into the priced stages. T is the number of
odd-excess cells and d the number of lines carrying them.

1. **No rank-<=14 matrix at T <= 21** ("binary theorem through 21 edits"), so T >= 22.
2. **None at T = 22** ("22 changes are impossible", rank alone).
3. **At T = 24 only d = 23, 24 survive the rank condition**, and the maximal-rectangle factor test removes those.
4. **T = 30: d >= 17.**
5. **The clean span has dimension 24 - d + D** (D = number of directions with an edited line).

We did not retrace the kit's transfer argument (transfer_width.py, the singleton/extras tests). Instead **each
conclusion is checked directly** with the same exhaustive search as parts 2 and 3 (tools/floor_replay/l2/complete.cpp
v3). Our ranges:
- T = 1..22 at every d <= T;
- T = 24 at every d <= 24;
- T = 30 at d <= 16.

That is 293 (T, d) jobs over 909,408 orbit representatives in all. The orbit levels are cached once by the orderly
generator: every level's orbit sizes add up to binom(30, d), and the levels are identical to the part 2/3 lists.
v3 adds only that cache and the size column; the control was rerun on v3 with 45/45 (control_v3.out). The run took
2026-12-21 17:02 to 17:13 UTC, 10 threads, BelowNormal. All 293 jobs exited 0, and no representative hit the node cap.

## Results (weights_summary.txt: one row per (T, d))

1. **T = 1..21:** no matrix at any d. **Confirmed.**
2. **T = 22:** no matrix at any d = 1..22. **Confirmed.**
3. **T = 24:** no matrix at d <= 22. At d = 23 and d = 24 the search lists every matrix (T24_matrices.txt):

   | d | line-set orbits with matrices | matrices on our representatives | kit (RANK.md) |
   |---:|---:|---:|---|
   | 23 | 1 (stabilizer 20) | 95; on representative (line set, double column) pairs: **19** | 19 |
   | 24 | 4 | **3,489** | 3,489 |

   - The kit's d = 23 representatives are orbits of (line set, double-edit column), so its 19 counts matrices on those
     pairs. Reducing ours the same way gives 19 (columns 1, 25, 26, 27 as stabilizer-orbit representatives).
   - The d = 24 counts compare directly, since there the representatives are line-set orbits on both sides.
   - Ranks: 3,579 of rank 14 and **5 of rank 13**. RANK.md has the same split: 3,503 + 5 over its 3,508 = 19 + 3,489.
   - **Factor test:** on all rank-14 matrices, factor14 (ours, part 1) gives a largest candidate rank of 12, so none
     factors. The 5 rank-13 matrices go to factor13.py, ours, written from RANK.md's argument (code not taken from
     rectcheck.py):
     - by Sylvester, 14 maximal rectangles with S = R C^T of rank 13 force span C = Y or span R = X;
     - case (a), every y in Y: 4 maximal rectangles, and their x's do not span X;
     - case (b), every x in X: 254 maximal rectangles, the line masks confined to Y plus at most one other coset of Y
       (196 classes), and no choice spans both X and Y.

     So **all 5 are excluded** (factor13.out), and those 4 and 254 counts are the same as RANK.md's. **Weight 24 is
     excluded for covers by 14 maximal rectangles.** As in the kit, this uses the factorization, not rank alone.
4. **T = 30:** no matrix at d = 1..16, so d >= 17. **Confirmed.**
5. **Clean-span dimension:** 24 - d + D holds on every one of the 909,408 representatives (r = d - D - 10, 0
   failures). It follows that d >= 13 at every weight.

## Files

- `weights_summary.txt`: per (T, d), the representatives, sizes = binom, overflow, matrices, and representatives
  with matrices.
- `weights_raw_sha256.txt`: sha256 of all 293 raw outputs.
- `rpos_T22_24_30.txt`: the per-representative records for every representative that needed the full search
  (r >= 0) at T = 22, 24, 30. Representatives with r < 0 are excluded by rank alone, and the same records are
  reproducible from the cached levels.
- `T24_matrices.txt`: all 3,584 T = 24 matrices.
- `factor13.out` and `control_v3.out`.

## Scope (still outstanding)

- The GF(2) rank reduction itself (a 14-cover gives rank(Z xor E) <= 14) and the parity "T is even" are taken as given.
  Both are short arguments in PROOF.md.
- We checked the conclusions of the rank/transfer stages, **not their hypotheses-to-conclusion bookkeeping inside the
  kit**. For example, we did not check that transfer_width.py's matches are correct; our search makes those steps
  unnecessary for the conclusions above.
- Not checked by us: the ternary bound (sum over j not divisible by 3 of H_j >= 20), the grouping, and the priced stages
  that use these bounds as inputs.
- **No end-to-end claim** about area 686.
