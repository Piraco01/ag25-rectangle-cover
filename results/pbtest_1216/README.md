# Counting-solver test (2026-12-16): RoundingSat with a native pseudo-Boolean encoding

Piraco01 with Claude (AI). **A measurement, not a certificate:** no proof logs were checked.

## Authors and roles

- **The question** (change of technique; design our own encoding): Piraco01.
- **The separation counting idea** and the advice that a counting-native solver should help: lizthegrey
  (discussioncomment-20462190).
- **RoundingSat:** Elffers, Nordström and others (gitlab.com/MIAOresearch/software/roundingsat, commit d4edbf79). We
  built it with Boost 1.86 headers and without SoPlex; the executable's sha16 is d5a89077becf9a13.
- **Encoder, checker and runner** (`tools/pbtest/`): Claude (AI), working with Piraco01.

## Setup

- **`pbenc.py` v1** writes the t-line restriction as OPB, using the same model as tl3sat v1 (types, lex order inside a
  type, cover). There are two modes:
  - `plain`: the model only;
  - `cut`: adds two counting constraints, both implied by the model. Every ordered pair of points on one chosen line is
    separated by some rectangle. A rectangle separates at most s(5 - s) <= 6 ordered pairs of a line.
- **Checks:** every SAT model is checked as a cover by `checkpb.py`, and an empty model is rejected. Every answer is
  compared with our checked LRAT results.
- **Runs:** 8 single-thread runs in parallel, BelowNormal, with a 900 s limit.

## Results

| Set | Agreement with known answers | RoundingSat time | CaDiCaL time (LRAT runs, 12-15) |
|---|---|---|---|
| Two lines, all 183 jobs (`val_two_*.csv`) | 183/183 in both modes (124 UNSAT, 59 SAT, all covers OK) | 37.6 s plain, 30.9 s cut | 206.5 s |
| Two lines at K = 7 | UNSAT | 0.08 s plain, 0.10 s cut | 179 s (45.9 s rerun without proof) |
| Three lines at K = 11, all 2,290 orbits, cut (`val_k11_cut.csv`) | 2,280 agree, 0 disagree, 10 timeouts | 12,422 s (timeouts counted at 900 s) | 5,423 s |

**On the three-line cases:**
- RoundingSat is faster on 2,021 of the 2,280 cases it finished; the median time ratio is 0.56. Those are all easy cases.
- The 10 timeouts are exactly the 10 hardest cases for CaDiCaL. Their CaDiCaL times are 28 to 2,070 s, including
  (0,0,0,3,3,3,2) at 2,070 s and (0,0,0,2,2,2,5) at 861 s.
- The same RoundingSat on our tl3sat CNF of two lines at K = 7 did not finish in 300 s. The native encoding is what
  helps.

**Reading:**
- Counting inside one line makes the two-line cases easy.
- The hard three-line cases need counting across lines, as lizthegrey's MUS data suggests, and this encoding doesn't
  give it.
- We have not separated the effects of the PB lex constraint and the cut constraints on three lines (only `cut` was
  run there).

## Test 2: cross-line counting (pbenc v2, mode `xcut`)

Suggested by Piraco01. Mode `xcut` adds counting constraints to `cut`, all implied by the model. Each bound is a
brute-force maximum over every row set S of the rectangle's type:
- **Area caps:** on a rectangle's covered cells, in total, per line and per point.
- **Cross-line separation:** every ordered pair of points on different lines is separated by some rectangle, with a cap
  per rectangle and ordered line pair of max s_i (5 - s_j).

The `cut` output of v2 is byte-identical to v1.

| Set | Agreement | xcut | cut | CaDiCaL |
|---|---|---|---|---|
| Two lines, all 183 jobs (`val_two_xcut.csv`) | 183/183 (all 59 covers OK) | 59.6 s ((1,1,8): 49.8 s) | 30.9 s | 206.5 s |
| K = 11: the 10 hardest cases (`k11_hard10_samp300.jobs`, first 10) | 10 timeouts (900 s) | - | 10 timeouts | 28 to 2,070 s |
| K = 11: 300 random other orbits (seed 20261216) | 300/300 | 507 s | 549 s | 82 s |

**Reading:**
- The cross-line constraints change little: median xcut/cut 1.24 and xcut/CaDiCaL 0.75 on the sample, yet the totals are
  dominated by cases where RoundingSat is much slower.
- None of the 10 hard cases is solved, including (0,0,1,4,2,2,2), which CaDiCaL does in 28 s.
- Area and separation counts are aggregate (LP-like) facts. lizthegrey's data (discussioncomment-20463644) says no
  aggregate separates the hard cases, and this test agrees.
