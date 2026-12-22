# Audit of coolman-377's exact-area-686 exclusion: level 2, part 6, the first screen and the grouping

Date: 2026-12-22. Done by Claude (AI), working with Piraco01. This is TheLarkInn's next audit target (#222671, comment
20603667). Parts 1 to 5 are in the sibling `audit686_l2_*_1221` folders. The method (whitened residuals, prices,
envelope, grouping) is coolman-377's; this is a recomputation of it with our own programs.

## Claim checked

PROOF.md: of the 6,838,459 histograms H_1..H_13 with sum j H_j = 86, the first screen leaves 292,084, and "the transfer
and grouping leave 12,159 histograms".

## Result

**Everything agrees, histogram by histogram.**

| Stage | Ours | Kit |
|---|---:|---:|
| Binary rank | 5,310,524 | 5,310,524 |
| Ternary rank | 124,603 | 124,603 |
| Singleton residual | 843,904 | 843,904 |
| Negative slack | 267,176 | 267,176 |
| Shape envelope | 168 | 168 |
| Continue (same set) | 292,084 | 292,084 |
| After grouping at gain 5/3 | 12,175 | 12,175 |
| After grouping at gain 7/4 (same set) | 12,159 | 12,159 |

- Grouping removes 75,330 as infeasible, 203,715 by negative slack and 880 by the shape envelope.
- All 304,259 grouping records (both shore minima, the running minima and the verdict, per histogram and gain) are equal.
- All 12,159 frontier entries (P, minima, lower and upper U, slack) are equal.

## Method (tools/floor_replay/l2/)

1. **Local groups** (domain.cpp, domain.py). The moment filter keeps 3,250 (shore, e, q) triples and gives 15,644 point
   and 15,616 line groups. Both sets, and all scores at gains 1, 5/3 and 7/4, equal the kit's (cmp_domain.py).
2. **First screen** (screen_params.py, screen.cpp). Our own enumeration of all histograms. K is recomputed for each of
   the 31 price pairs on both shores (62 of 62 equal the kit's).
3. **Grouping** (group_prep.py, grouping.cpp, run_group.py). An exact depth-first search per histogram and shore, with
   suffix-maximum ratio bounds and no node cap. It starts from our own 292,084 survivors and uses no kit result.
   12.85 * 10^9 nodes, about 5 minutes on 10 threads.

## Checks

- **The mathematics behind the scores** (check_math.py, exact fractions):
  - Z G Z^T = 5I and Z^T G' Z = 5(I - B5/5 + J/30), with 25 eigenvalues equal to 5 on each shore. So rank <= 14 leaves
    a residual of at least 11 * 5 = 55. G and G' are positive semidefinite.
  - The residual formulas and the gain map equal the residual computed from the definition on 1,500 random cases (500
    groups at 3 gains), and the score is never below the true residual.
  - The point formula decreases strictly in sigma (an identity), so the least sigma is the worst case.
  - The double count 91 + P - M0 - M1 = U + D + sum L, with L >= 0, holds on 400 random families of 14 labels.
- **The grouping program against brute force** (control_group.py): 576 of 576 cases equal, 144 of them infeasible, with
  54 distinct savings values. The brute force goes over all set partitions of 5 to 8 marks and uses only the
  definition (no losses, savings or bounds). Thresholds and position counts are varied so that both constraints bind.
- **The comparison itself** (cmp_full.py): a changed minimum, a missing record and a changed verdict are all caught.

## Scope (what this does not show)

- **The shape envelope F is taken from the kit** (the 686 row of shape-envelope.txt, in inherited_inputs.json). We
  checked only that it is non-increasing. The 168 + 880 removals by shape use its values; so do later stages.
  **Update, same day:** part 7 (`audit686_l2_envelope_1222`) recomputes F and the pair catalog; F is confirmed valid.
- The 31 price pairs are also the kit's, but nothing rests on them: any prices with gamma >= 0 give a valid bound once K
  is recomputed, and we recomputed it.
- We implemented the bounds as the proof states them and read the kit's Python scripts for these stages to settle their
  exact meaning. So this is an independent computation, not an independently designed argument.
- The rank and ternary rows rest on our parts 3 to 5. The rank <= 14 reductions are taken as given.
- Not checked by us: the priced stages after the 12,159, and the pair catalog they use.
- **No end-to-end claim** about area 686.

## Files

- `inherited_inputs.json`: the only kit data used (F and the 31 price pairs).
- `our_frontier.json`: the 12,159 survivors with their two minima.
- `run_group.log`, `screen_tally.txt`, `screen_params.txt`: the run records.
- `check_math.out`, `control_group.out`, `cmp_full.out`: the checks.
- `sha256.txt`: hashes, including the two large files not stored here (all 304,259 records; the 292,084 survivors).
