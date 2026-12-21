# Audit of coolman-377's exact-area-686 exclusion: level 2, part 1 (our own code)

Date: 2026-12-21. Done by Claude (AI), working with Piraco01. The checklist follows TheLarkInn's suggestions on
#222671 (comment 20595954). Level 1, the replay of their code, is in [../audit686_l1_1221](../audit686_l1_1221) and is
kept separate.

Everything here is our own code (tools/floor_replay/l2/), reading the kit's data files. The only use of their code:
`binary/orbits.py build` maps a representative index to its line layout. We read it in full, and the check that the
orbit sizes add up to binom(30, d) is ours.

## 1. Census, per aggregate (census_check.py, census.out)

A histogram is H_1..H_13 >= 0 with sum j H_j = 86. An aggregate is (H2, H3). Our count for each aggregate is the
number of partitions of 86 - 2 H2 - 3 H3 into parts {1, 4, ..., 13}, from our own DP. Our totals are cross-checked
against all partitions of 86 into parts <= 13.
- **All 660 aggregate totals agree with aggregates.json; 0 differ.**
- The overall total is 6,838,459 on both sides.
- In every one of their 660 rows, the exclusion counts add up to the row total.

## 2. The eleven last substitutions, one by one (eleven_check.py, eleven.out)

For each boosted record with margin <= 0, there are exactly 11:
- We read the histogram from frontier.json, check sum j H_j = 86, and recompute T = H1 + H3 + ... + H13.
- The width bound is raised by one: 22 -> 23 at T = 28, 23 -> 24 at T = 26.
- The new margin is the prior margin + v + 2w, with v = price 'dirty' >= 0 and w = price 'singleOdd' >= 0.

| index | H1 H2 H3 | T | d | prior margin | v | new margin |
|---:|---|---:|---|---:|---:|---:|
| 1093 | 10 11 18 | 28 | 22->23 | -13,339,924,294,607 | 230,124,906,902,841 | 216,784,982,608,234 |
| 1707 | 11 12 17 | 28 | 22->23 | -40,920,589,190,309 | 208,602,625,423,497 | 167,682,036,233,188 |
| 1799 | 11 15 15 | 26 | 23->24 | -40,443,337,077,868 | 793,186,647,025,362 | 752,743,309,947,494 |
| 2415 | 12 13 16 | 28 | 22->23 | -60,611,193,344,604 | 195,288,329,830,924 | 134,677,136,486,320 |
| 2503 | 12 16 14 | 26 | 23->24 | -253,292,138,702,449 | 547,744,557,515,328 | 294,452,418,812,879 |
| 3200 | 13 14 15 | 28 | 22->23 | -75,550,721,960,274 | 183,845,793,166,814 | 108,295,071,206,540 |
| 3282 | 13 17 13 | 26 | 23->24 | -290,138,447,386,425 | 491,244,612,765,700 | 201,106,165,379,275 |
| 4031 | 14 15 14 | 28 | 22->23 | -30,674,667,882,062 | 197,654,487,600,423 | 166,979,819,718,361 |
| 4108 | 14 18 12 | 26 | 23->24 | -282,487,714,549,467 | 420,149,398,019,920 | 137,661,683,470,453 |
| 4970 | 15 19 11 | 26 | 23->24 | -235,905,278,559,918 | 360,201,753,814,065 | 124,296,475,254,147 |
| 5852 | 16 20 10 | 26 | 23->24 | -84,460,225,055,327 | 230,534,872,868,972 | 146,074,647,813,645 |

- All eleven new margins are positive.
- w = 0 in all eleven.
- Each row is identical to certificates/last_width.json and final-eleven.csv.
- All eleven histograms have H4..H13 = 0.

**Not re-derived here:** the prior margins themselves, i.e. the boosted pass's need, upper bound, intercepts and
budgets. We took them from their certificate, so this checks the substitution step, not the pricing. **The eleven
depend entirely on the width bounds d >= 23 at T = 28 and d >= 24 at T = 26**, which is section 3.

## 3. Weight-26/28 lift stocks (lift_check.py, factor14.cpp, lift.out, fac2822.txt, fac2623.txt)

**Checking the listed lifts (membership).** For each saved hit space, our own lifting lists every matrix
S = Z xor E such that:
- E lies on ones of Z, only in the representative's d affected columns, with every one of those columns edited;
- |E| = T exactly;
- every edited column's projection lies in the space.

The sorted list is hashed the same way as their lift files.

| T, d | representative | hit spaces (distinct) | matrices ours | theirs | sorted-list sha256 |
|---|---:|---:|---:|---:|---|
| 28, 22 | 286 | 5 (5) | 320 | 320 | match |
| 28, 22 | 309 | 5 (5) | 1,620 | 1,620 | match |
| 28, 22 | 474 | 1 (1) | 144 | 144 | match |
| 26, 23 | 193 | 640 (10) | 5,880 | 5,880 | match |

So the membership agrees matrix for matrix, not just in count. We also check the support and the weight of every
matrix ourselves.

**Factor test, our own (factor14.cpp).** All 7,964 matrices have rank 14 over GF(2). If S were a sum of 14 maximal
rectangles, the 14 point masks would span the column space X and the 14 line masks the row space Y. That needs:
- the list A = {x in X: the lines avoiding x form a nonzero y in Y} to reach rank 14 in both coordinates;
- the list B = {y in Y: the points off y form a nonzero x in X} to do the same.

No closure is required, so this is a weaker filter than maximality. **On every matrix the highest of the four ranks
is at most 12, so none factors.** The positive control (factor_control.py) builds 20 random rank-14 sums of 14
maximal rectangles; all are accepted.

**Not established here: completeness.** This section checks the listed lifts from their saved hit spaces. It does not
show independently that those hit spaces are all there are, i.e. that their skip searches over all orbits at T = 28,
d = 19..22 and T = 26, d = 22..23 missed nothing. That needs a search of our own over the line layouts. It is the next
step, because the eleven last cases rest on it.

## Tamper tests (tamper.out)

Each check catches its tamper:
- census: one aggregate total + 1;
- eleven: price v of index 3200 - 1;
- lift: the digest of representative 286 replaced.

## Scope

Level 2 so far covers the census, the final substitution step, and the listed lifts with their factor obstruction.
Not covered:
- the rank and transfer stages, the grouping, the priced stages (base, clique, multi, revised, finalfit, boosted);
- the lower width bounds;
- the completeness of the weight-26/28 searches.
