# Audit of coolman-377's exact-area-686 exclusion: level 2, part 5, the ternary rank bound

Date: 2026-12-21. Done by Claude (AI), working with Piraco01. This is TheLarkInn's next audit priority (#222671,
comment 20601428). Parts 1 to 4 are in the sibling `audit686_l2_*_1221` folders.

## Claim checked

PROOF.md "Scope and inputs" uses the inherited ternary theorem: "The ternary theorem through 19 edits gives
sum over j not divisible by 3 of H_j >= 20." That theorem is from exact680, Section 3, and is quoted in 682-BASE-PROOF.md
as ruling out "at most 19 nonzero changes modulo three, allowing both signs". The PROOF.md table credits it with
124,603 histograms.

As a matrix statement: there is no S = Z + E over GF(3) with
- E supported on the ones of Z (off the incidences),
- every nonzero entry of E equal to +1 or -1,
- at most 19 nonzero entries,
- and rank_GF(3)(S) <= 14.

(A cell with excess j has S = 1 + j, so the cell changes mod 3 exactly when 3 does not divide j. j = 1 mod 3 gives +1
and j = 2 mod 3 gives -1, so both signs occur.)

## Method (our own code: tools/floor_replay/l2/complete3.cpp)

This is a GF(3) version of the part 2 to 4 search, written for this part:
- **Vectors** in GF(3)^25 are pairs of bit masks.
- **Reduction** is modulo the clean span in reduced echelon form; r = 14 - rank(clean).
- **Branches:** each edited line has 40 single edits (20 points times 2 signs). It is fixed as a single with its image
  already in V, a single whose image spans a new direction of V, or deferred as a multi-edit column. Deferred columns are
  fixed by their image class, enumerating every edit set of size 2..2+X with both signs. The final listing has exactly
  T changes.
- **Pruning (projective coset bound):** take unmet columns, no two of which have images equal up to sign modulo V. They
  need distinct projective points of W/V, of which there are at most (3^(r-k) - 1) / 2, or else deferral.
- **Re-check:** every listed matrix is checked for GF(3) rank <= 14, changes only on ones of Z, exactly T changes and
  exactly d lines.
- **Orbits:** AGL(2,5) preserves Z, so the problem is invariant, and we reuse part 4's cached orbit levels. Their sizes
  add up to binom(30, d) at every d.

Over GF(3), rank(Z) = 25 and the columns are almost independent: 11 clean columns already have rank 11. So r >= 0 only
for d >= 14 or so, and with T <= 19 there are at most about 5 extra edits.

## Checks of the program before and alongside the run

1. **Restrictive brute-force control (control3.py, control3.out): 28/28 cases equal, 488,750 matrices.**
   - Since rank(Z) = 25, a rank cap of 25 or more lets everything through. So the cases use parallel lines, which
     leave clean rank 24 (2 lines) or 23 (3 lines), with caps clean - 1, clean, clean + 1, all below 25.
   - The brute force is independent: itertools over point subsets and signs, with its own echelon rank mod 3.
   - These caps let through small fractions, for example 25 of the possible matrices at r = 0. The cases have
     T = d, d + 1, d + 2, so the single, new-direction and multi-edit paths are all exercised.
   - An earlier version of this control used one-line sets; it passed 54/54, but its caps were mostly >= 25, so it
     tested little. It was replaced by this one.
2. **Coset-bound cross-check (nbcompare.sh, nbcompare.out): 36/36 identical.** With the cap raised on sets of up to 12
   lines from 2 or 3 parallel classes, the sorted matrix lists with and without the bound (env NOBOUND) must have the
   same sha256.
   - 8 cases have solutions, from 24 to 1,331,514 matrices, all identical.
   - 1 case hits the 3,000,000-matrix listing cap both ways and is inconclusive.
   - The other 27 have none either way.

## Result (tern_summary.txt; run 2026-12-21 17:5x UTC, 190 jobs, 10 threads, BelowNormal)

T = 1..19 at every d = 1..T: **no matrix at all.**
- 472,106 orbit representatives were examined, 101,267 of them with r >= 0 (searched in full).
- Every job exited 0, no representative hit the node cap, and the orbit sizes add up to binom(30, d) everywhere.
- At T = 19 the representatives with r >= 0 are at d = 14..19, and the projective coset bound settles almost all of
  them at the root node.

So **any 14-cover has at least 20 cells whose excess is not divisible by 3**, the kit's ternary input, now by our own
code.

## Follow-up: the first two rows of the first screen

PROOF.md's "First screen" table removes 5,310,524 histograms by binary rank and then 124,603 by ternary rank. Our DP
over all histograms (screen_counts.py: partitions of 86 into parts <= 13, tracking T = sum over odd j of H_j and
t3 = sum over 3 not dividing j of H_j) gives:
- 6,838,459 histograms in total;
- 0 with odd T;
- **5,310,524 with T <= 21**;
- **124,603 more with t3 <= 19**;
- 1,403,332 left.

**Both counts equal the kit's.** These two filters now rest on our own bounds (parts 4 and 5) and our own count.

## Files

- `tern_summary.txt`: per (T, d), the representatives, sizes = binom, overflow, matrices, r range and nodes.
- `tern_raw_sha256.txt`: sha256 of the 190 raw outputs.
- `tern_rpos.txt`: one record line per representative with r >= 0.
- `control3.out` and `nbcompare.out` / `nbcases.txt`: the two program checks.

## Scope (still outstanding)

- The reductions themselves are taken as given: a 14-cover makes S a sum of 14 rank-one matrices, so rank <= 14 over
  every field, and the mod-3 change pattern is as stated. These are short arguments in PROOF.md.
- Not checked by us: the grouping and the priced stages.
- **No end-to-end claim** about area 686.
