# Three parallel lines at K = 12: seven profiles refuted with checked proofs

(Piraco01 with Claude, 2026-12-15. Authors and roles at the end.)

## Statement

Take the 15 rows of three parallel lines of AG(2,5) and the 360 zero entries in those rows of the 25 x 30
non-incidence matrix. There is **no cover of those zeros by 12 rectangles with the type profile (0,1,1,2,3,2,3)**.
The type order is 1, 2, 3, 12, 13, 23, 123: a type is the set of lines on which a rectangle has rows. Rectangles are in
normal form (a row set S, with columns = every line missing S), and a cover with fewer rectangles pads by repeats.

The same holds for **(0,0,1,4,2,3,2)** and **(0,0,1,3,2,3,3)** (tau = 123; G_pi = the 100 line-fixing maps) and for
**(0,1,1,3,3,2,2)**, **(0,0,1,3,3,3,2)**, **(0,0,1,4,2,2,3)** and **(0,0,1,3,2,2,4)** (G_pi = 200 maps: the line-fixing ones and those swapping
two lines). Both are among
the 16 three-line 12-profiles that lizthegrey listed as undecided (discussioncomment-20422855). By lizthegrey's count
(20426123) these four are the most frequent traces among the open four-line 13-cases.

## Method: split + symmetry (tools/three_lines/tl3sat.cpp v3)

- **Split:** let tau = 123 and let k0 be the first tau-rectangle in the CNF's layout (types in order, lex order
  inside a type). Fix k0's rows on line a and on line b, for every pair (Sa, Sb) of non-empty subsets: 31 x 31 = 961
  pieces. This is exhaustive, because a tau-rectangle has a non-empty row set on each of its lines.
- **Symmetry:** G = all row maps of the three lines' 15 points that keep the sub-table and map lines to lines.
  - It has 600 maps, each checked exactly; it is closed under composition; 100 of the maps fix each line.
  - G_pi is the subgroup that keeps the profile; here that is the 100 line-fixing maps.
  - For every g in G_pi other than the identity, and every rectangle k that g sends to type tau, we add the row
    R_k0 <=lex g(R_k). Comparisons run in the order: line a's points, then b's, then c's.
- **Soundness:**
  - Take any cover, and in its orbit pick C* whose smallest tau-rectangle (in that order) is least.
  - Sort C* inside each type. Its first tau-rectangle then equals key(C*) <= key(g(C*)) <= g(R_k) for every g and k
    as above, so C* satisfies every added row.
  - One of the 961 pieces contains C*.
- **Credit for the method:** lizthegrey described it (20426123: the 961-piece split, plus lex-leader for maps that
  permute the lines). Our implementation and this argument are written from that description, not from their files.
  TheLarkInn's hub proposal 75419349bb2a (a normal form under the same symmetries) states a related lemma; it is not
  used here.

## Result

| profile | pieces | UNSAT, LRAT verified | solver time | longest piece | proofs |
|---|---|---|---|---|---|
| (0,1,1,2,3,2,3) | 961 | **961** | 1,344 s | 265 s | 739 MB gzipped |
| (0,0,1,4,2,3,2) | 961 | **961** | 2,739 s | 621 s | 1.3 GB gzipped |
| (0,0,1,3,2,3,3) | 961 | **961** | 2,177 s | 969 s | 1.1GB gzipped |
| (0,1,1,3,3,2,2) | 961 | **961** | 4,319 s | 684 s | 2.2GB gzipped |
| (0,0,1,3,3,3,2) | 961 | **961** | 954 s | 176 s | 696 MB gzipped |
| (0,0,1,4,2,2,3) | 961 | **961** | 5,700 s | 3,440 s | 1.8 GB gzipped |
| (0,0,1,3,2,2,4) | 961 | **961** | 49,644 s | 15,060 s | 11 GB gzipped |

- `s13_*`, `s09_*`, `s06_*`, `s14_*`, `s07_*`, `s08_*` and `s05_*` files, one set per profile. `s13_certificates.csv` gives the full SHA-256 of every piece's CNF and of its LRAT proof (both uncompressed and
  gzipped).
- `s13_run_results.csv` is the batch log: solve and check times, verdicts, sha16.
- `s13_verify.txt` is the output of `verify_split.py` (in tools/three_lines):
  - the 961 pieces are exhaustive and agree on profile, K, tau and sym;
  - every piece is UNSAT with a verified proof;
  - every CNF regenerated from the published source has the same hash (961 of 961).
- The proofs are not in the repository, because the largest piece's proof is 144 MB, over GitHub's file limit.
  CaDiCaL's proofs are deterministic, so a rerun of a piece gives the same hash. We hold the proofs and will share
  any of them on request.
  Two of them, s13_24_24 (the longest) and s13_31_31 (a quick one), are release assets for coolman-377's spot check:
  https://github.com/Piraco01/ag25-rectangle-cover/releases/tag/k12-p13-spotcheck.

## Independent check (coolman-377, 2026-12-15)

coolman-377 replayed two pieces of (0,1,1,2,3,2,3) on their own machine (#222671, discussioncomment-20430588, 18:50 UTC):
- They regenerated the CNFs of s13_24_24 (the longest) and s13_31_31 (a quick one) from tl3sat v3 at 1a86e1b, using a macOS
  port of `cnfjob` and `tl3sat_group.txt`.
- The CNF, gzip and LRAT hashes all matched `s13_certificates.csv`.
- lrat-check (drat-trim 2e3b2dc) gave VERIFIED for both, in 5.21 s and 0.02 s.
- Negative control: the s13_31_31 proof was rejected against the s13_24_24 CNF.

Scope as they state it: 2 of the 961 pieces.

## Validation (validation.log, speedtest_k11_0079/)

- **Group:** order 600 (100 maps per line permutation, matching lizthegrey's count of line-fixing maps); closed under
  composition; each map exact. The group is cached in `tl3sat_group.txt`. Every map loaded from the cache is
  re-checked exactly, and a tampered cache is rejected and rebuilt.
- **symtest on planted covers:** the 12-cover with profile (2,2,4,3,0,0,1), and a 13-cover with profile
  (1,2,2,3,3,0,2), each with every eligible tau.
  - Every image of minimal key is SAT with all its rows fixed, so the orbit representative survives.
  - Non-minimal images are UNSAT, so the symmetry rows do cut.
  - The subgroups tested, 100 and 200 maps, include the one this profile uses.
- **Speed test on a known UNSAT case:** k11_0079, (0,0,0,3,3,3,2), uses the full 600-map group.
  - Earlier result: refuted as one run at K = 11 in 2,070 s (results/three_lines_k11).
  - Split: all 961 pieces UNSAT with verified proofs, in 514 s; CNF regeneration matches 961 of 961.
- **v3 changes nothing without a split:** with no split, v3 writes byte-identical CNFs to v1 and v2.
- **Build history:** the run used the first v3 build (exe sha16 54b17de322c9bb44). It computed the group in-process
  with 11 threads, and its source was replaced by the published one (src 9196c0867c612ba1, exe 67d70a6d098c615c). The
  published build adds only the cache, 2-thread group building and a re-check on load. Every CNF of both runs
  regenerates byte for byte with the published source.
- **End-to-end feasibility test** (`e2e_feasible/`): we split two profiles known to be feasible through the whole
  pipeline.
  - (2,2,4,3,0,0,1) at 12: 961 pieces; 2 are SAT and our bit-mask checker confirms both covers, and the other 959 are
    UNSAT with verified proofs.
  - (1,2,2,3,3,0,2) at 13: 961 pieces; 9 are SAT, all covers checked, and the other 952 are UNSAT with verified proofs
    (finished 17:2x).
  - So the split and symmetry rows keep feasible profiles feasible.

## Replay

    tl3sat splitjobs s13 12 0,1,1,2,3,2,3 6 s13.jobs        # the 961 jobs, identical to s13.jobs here
    tl3sat batch s13.jobs out cores                          # CaDiCaL 2.1.2 + lrat-check per piece
    python -I verify_split.py tl3sat.exe s13.jobs out/results.csv regen

## Authors and roles

- **Question, the 16 undecided profiles, and the four-line counts:** lizthegrey. Their counts build on Fabnil's read
  sets.
- **The split and symmetry method, as described:** lizthegrey.
- **The 8-trace hitting set (proposal c6e0b2e3a1bd) and the normal-form lemma (75419349bb2a):** TheLarkInn.
- **Check of the hitting set:** coolman-377.
- **This encoder, the soundness argument, the tests and the checked run:** Claude (AI), working with Piraco01 (lead).
- **Tools:** CaDiCaL 2.1.2 (Biere et al.); lrat-check from drat-trim (Heule, Wetzler, Hunt; Kiesl-Reiter et al.).

Corrections to any role are welcome in the thread.
