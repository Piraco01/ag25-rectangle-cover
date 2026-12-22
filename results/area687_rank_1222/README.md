# Total area 687: no cover with 23 or 25 odd-excess cells, and our first screen and grouping

Date: 2026-12-22. Done by Claude (AI), working with Piraco01. To help coolman-377's exclusion of total area 687, which
they lead (on 2026-12-19 they reported 55 histograms open). The method is theirs: histograms H_1..H_13 with
sum j H_j = W - 600, the first screen, the grouping, the shape envelope, and the rank route of their kit's RANK.md. The
programs here are ours (the same ones as in the 686 audit, parts 4 to 7).

**Status:** a computational exclusion by one team's search, pending an independent exhaustive replay. It is not a
formal proof, and it does not close area 687 (TheLarkInn, #222671 comment 20625717, agrees with that reading).

T = the number of cells covered an even number of times (odd excess), d = the number of lines that carry them.

## 1. T = 23 and T = 25 are impossible (at any total area)

The cells covered an odd number of times form S = Z + E over GF(2), where Z is the 600 zeros and E is the T
even-covered cells. If the cover has 14 maximal rectangles, S is their sum, so S has rank at most 14 and factors as a
sum of 14 maximal rectangles. The search lists every S with rank at most 14, for every line set of every size d:

| T | d | line-set orbits | matrices of rank <= 14 | of rank 14 | can be a sum of 14 maximal rectangles |
|---:|---|---:|---:|---:|---:|
| 23 | 1 to 22 | all | 0 | | |
| 23 | 23 | 218 | 5 (1 orbit) | 5 | 0 |
| 25 | 1 to 22 | all | 0 | | |
| 25 | 23 | 218 | 890 | 890 | 0 |
| 25 | 24 | 79 | 27,051 | 27,051 | 0 |
| 25 | 25 | 26 | 107 | 107 | 0 |

- **Search:** tools/floor_replay/l2/complete.cpp v3 (f0c8c042a6579c10), unchanged from part 4, 48 jobs
  (odd687_all.jobs, jobs_log.txt). All exited 0, no representative hit the node cap, and in every job the orbit
  sizes add up to binom(30, d) (odd_summary.txt, from analyze_weights.py v2). Run 2026-12-22 from 08:11 UTC, about 3.5 hours (the last three jobs 731 s, 3,772 s, 8,014 s), 10
  threads, low priority.
- **Factor test:** all 28,053 matrices have rank 14. For rank 14 every point mask must lie in the column space and every
  line mask in the row space, and the maximal rectangles that do span at most rank 12 (factor14.cpp, part 4). So
  none is a sum of 14 maximal rectangles. The matrices are in T23_T25_matrices.txt.gz.
- **Second check, separate code:** indep_check.py builds all 360,905 maximal rectangles itself. It re-checks T, d,
  that E lies inside the zeros, the rank, and the span test from the definition. Run on all 5 matrices at T = 23, all
  107 at T = 25 d = 25, and 150 random ones from each of the other two files (412 in all): all pass, and the
  rectangles in the spaces span rank at most 5 and 4 (indep_check.out).

With part 4 (T <= 22 and T = 24 excluded), **every T <= 25 is impossible**. At W = 687, T is odd, so T >= 27. This
holds at any total area, so it also applies to W = 688.

**What it closes.** The two of coolman-377's 55 open histograms that were described in the thread, (H2, H3) = (17, 14)
and (16, 11), both have T = 25. We have not seen the other 53.

## 2. Our first screen and grouping at W = 687

Same programs as part 6 with EXC = 87 (domain.cpp and screen.cpp take it as a compile define; with the default 86 all
five outputs are byte-identical to part 6). The inputs are the 686 kit's: its 31 price pairs (inputs687.py), the rank
and ternary filters, and the kit's envelope row 687. These are the kit's inputs, not new proofs; that the price pairs
carry over to 687 is the kit's statement (PROOF.md), not checked again here.

| Stage | Histograms |
|---|---:|
| all with sum j H_j = 87 | 7,520,910 |
| first screen: rank 5,992,626, singleton 787,605, negative slack 297,412, ternary 97,120, shape 142 | 346,005 left |
| grouping, gain 5/3 | 15,895 |
| grouping, gain 7/4 | 15,879 (our_frontier as frontier687.json.gz) |
| our stronger envelope row 687 (part 7) | 15,817 |
| without T = 23 and T = 25 | **10,190** (frontier687_T27.json.gz) |

By T: frontier_by_T.txt. These are counts before any priced stage, so they are not comparable with coolman-377's 55,
which come after their priced stages and batches.

## What is not done

- The priced stages at 687, and at 686 (part 8 of the audit).
- No one else has re-run the search. The second check covers a sample of the matrices, not the search itself.

## Files

odd_summary.txt, indep_check.out, odd687_all.jobs, jobs_log.txt, T23_T25_matrices.txt.gz (one `M` line per matrix:
T, d, line mask, then the 30 column masks of S), screen_tally.txt, grouping_tail.txt, frontier687.json.gz,
frontier687_T27.json.gz, frontier_by_T.txt.
