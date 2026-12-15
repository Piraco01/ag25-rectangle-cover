# Three parallel lines need 12 rectangles (K = 11 refuted, LRAT-checked)

Main session (Claude, working with Piraco01), 2026-12-15. The question, c(U) and the type split are lizthegrey's
(#222671, discussioncomment-20413236 and -20414093), building on Fabnil's read sets; the "checked refutations"
obligation was set by lizthegrey, coolman-377 and TheLarkInn; coolman-377 asked us to run the full sweep and chose the
record format (discussioncomment-20419045). Encoder, runner and checks: ours (tools/three_lines/tl3sat.cpp).

## Statement

Let U be the 15 points of three lines of one parallel class of AG(2,5). The zero entries of the 25 x 30 non-incidence
matrix in the rows of U (360 of them) cannot be covered by 11 all-zero rectangles. With the 12-cover found below,
c(U) = 12 for three parallel lines.

## Why the cases are exhaustive (no filters)

1. *Normal form.* Replace a rectangle by (its rows in U) x (all lines missing those rows); it covers at least as much in
   the rows of U. Drop rectangles with no row in U. Repeats are allowed, so a cover with at most 11 rectangles pads to
   exactly 11.
2. *Type profile.* The type of a rectangle is the set of the three lines it has rows on (7 types, order
   1, 2, 3, 12, 13, 23, 123). Every 11-cover has a profile (7 counts summing to 11): 12,376 profiles.
3. *Symmetry.* For every permutation of the three lines, tl3sat finds a bijection of the 15 rows and the 30 columns
   that maps line i to its image and every entry to an entry of the same value (all 360 zeros checked exactly;
   `tl3sat.exe selftest`). So one profile per S3 orbit suffices: **2,290 orbits** (Burnside's count agrees; 1,506 at
   K = 10, 3,393 at K = 12). lizthegrey's 701 profiles are among them.
4. *Inside a case* each rectangle of type T has a row on every line of T and none on the others, and rectangles of equal
   type are in non-decreasing lexicographic order of their row vectors (any cover can be sorted so).

No two-line bound, four-touch lemma, census or equality filter is used.

## Result

All 2,290 orbits are UNSAT with CaDiCaL 2.1.2, and every LRAT proof is accepted by lrat-check (drat-trim, commit
2e3b2dc). Run 2026-12-15 10:11:57-10:57:41 (45.7 min, 10 workers, below-normal priority): 5,423 solver-seconds,
924 checker-seconds, 14.5 GB of text LRAT. 2,235 orbits take under 1 s (median 0.09 s), 9 take 60 s or more; the
slowest is (0,0,0,3,3,3,2): 2,070 s, a 5.3 GB proof, 214 s to check.

**k11_certificates.csv**: one row per orbit, `type_vector` (1,2,3,12,13,23,123), `cnf_sha256` (the CNF that
`tl3sat.exe cnf 3 11 <vector>` writes), `lrat_sha256` (uncompressed text proof), `verdict`, plus solve and check
seconds and proof bytes. The proofs (4.1 GB gzip) are not in the repository; they are kept on our machine, and are
**deterministic**: rerunning the same binary on the 5 slowest cases gave byte-identical proofs (cadical_310_vs_212.csv,
v212 rows vs run_results.csv).

## Validation before the run

| Check | Expected | Got |
|---|---|---|
| one line, K = 3 / 4 | UNSAT / SAT | UNSAT (proof verified) / SAT, cover checked |
| two lines, K = 7 / 8 | UNSAT / SAT | UNSAT (61 s, proof verified) / SAT, cover checked |
| three lines, K = 12 | SAT | SAT, cover checked (cover12_profile_2243001.txt: row masks) |
| lizthegrey's feasible profiles 4,4,4,0,0,0,0 and 2,2,4,4,0,0,0 at 12 | SAT | SAT, covers checked |
| planted: all 3 S3 images of the found profile (2,2,4,3,0,0,1), at 12 and padded to 13 | SAT | SAT, covers checked (planted.csv) |
| 5 tampers: empty clause removed, a hint changed, a lemma literal flipped, a CNF clause weakened, a CNF clause removed | NOT VERIFIED | NOT VERIFIED |

The found 12-cover has profile (2,2,4,3,0,0,1), not among the two feasible 12-profiles listed before.

## CaDiCaL 3.1.0 vs 2.1.2 (the 5 slowest orbits, both versions at once, same load)

Same answers, every proof verified; 3.1.0 is not faster here: 6,114 s vs 6,058 s in total, proofs 3-19% larger.
3.1.0 does not build on 64-bit Windows as released: `cadical-3.1.0-win64.patch` (pointer-width test in walk.hpp /
walk.cpp; SIGALRM and time_limit guards in cadical.cpp; build only the `cadical` target, mobical needs sys/mman.h).

## Replay

    g++ -O2 -std=c++17 tools/three_lines/tl3sat.cpp -static -pthread -o tl3sat.exe
    tl3sat.exe selftest
    tl3sat.exe jobs 11 k11.jobs
    echo 10 > cores && tl3sat.exe batch k11.jobs out cores

CaDiCaL: the cadical.exe of the Lean v4.36.0 toolchain (2.1.2) with a 1 GiB stack reserve (tools/symmetric/pe_stack.py);
lrat-check: drat-trim commit 2e3b2dc. Paths are set at the top of tl3sat.cpp. out/results.csv then matches
run_results.csv (hashes are sha16 there; full sha256 in k11_certificates.csv).

## Files

k11.jobs (the 2,290 orbits, run order), run_results.csv (the run's own log), k11_certificates.csv, validation.csv,
planted.csv, cover12_profile_2243001.txt, cadical_310_vs_212.csv, cadical-3.1.0-win64.patch.
