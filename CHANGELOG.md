# Changelog of the tools (newest first)

Each entry: date, tool and version, what changed, and how it was checked (same answers, gain and loss). The version in
use of each tool is in [VERSIONS.md](VERSIONS.md). Entries before 2026-12-12 were rebuilt from the source comments and
our work log; their dates are the day the version was first used.



## 2026-12-22: 686 audit part 8d-2 (partial), geometry tables

- New `geo8d.cpp` (`triples` / `grams`): the excess-two triple keys and Gram records from the text, by unordered
  triples. Both byte-equal to the kit. Results: results/audit686_l2_joint_1222.

## 2026-12-22: 686 audit part 8d-1, SG4T2 local scores

- New `local8d.py` (local8b.py with the SG4T2 seed and the separation terms of 682-PROOF §5; env TAMPER, LIMITG),
  `chosen8d.py` (groups the Clique survivors need), `extract_y2.py` (SG4T2 seed) and `cmp8d.py` (key-by-key
  comparison). Results: results/audit686_l2_joint_1222.

## 2026-12-22: 686 audit part 8c, Clique stage

- New `clique8c.py` (the Clique certificates recomputed: Hall cuts and their deficit check, tight-cell profiles,
  duplicate count, intercepts and margins; env SHARD, LIMIT, TAMPER) and `clique8c_merge.py`.
  Results: results/audit686_l2_clique_1222.

## 2026-12-22: 686 audit part 8b, local group scores

- `base8a.py` v2: asserts that every eligible group is in the kit's union, writes our_union.json, and with env OURS=1
  uses our own group scores. On the kit's scores the output is unchanged.
- New `local8b.py` (item scores per group and degree from 682-BASE-PROOF §§4–6; env LIMITG/TAMPER for tests),
  `dp8b.cpp` (exact-size, exact-count best k items; threads, BelowNormal) and `cmp8b.py` (key-by-key comparison).

## 2026-12-22: 686 audit part 8a, Base price stage

- New `base8a.py` (the Base stage recomputed: eligible groups, shape and pair bounds from our own catalog, affine bounds
  with the saved slopes, margins; env TAMPER for tamper tests) and `extract_y.py` (the inherited S254T2 coefficients and
  shape order). Results: results/audit686_l2_base_1222.

## 2026-12-22: area 687, odd weights

- `domain.cpp`, `screen.cpp` v2: the excess (W - 600) is a compile define `EXC`, default 86. With the default the five
  part-6 outputs are byte-identical.
- `analyze_weights.py` v2: optional job-file argument; the output on `weights.jobs` is byte-identical to v1.
- New `inputs687.py` (the 687 inputs from the kit) and `indep_check.py` (a check of the rank-14 matrices from the
  definition, sharing no code with complete.cpp or factor14.cpp).
- Results: results/area687_rank_1222.

## 2026-12-22: repository review

- README, 02-status (new "Where things stand" on top), 06-open-tasks (new priority order), CUTS, INDEX (every results
  folder) and the explainer brought up to date. No tool changed; `build/make_explainer.py` has new text only.
- The explainer listed symmetric covers as closed; corrected to pending (the control run has not passed).
- A Windows path was removed from results/audit686_l1_1221/run2.err; the rest of that log is unchanged.

## 2026-12-22: shapes, pair catalog and shape envelope for the 686 audit, level 2 part 7

- **tools/floor_replay/l2/rects.cpp v1 (new), ours:** all inclusion-maximal rectangles, their orbits and all
  pair-intersection types. **envelope.cpp v1 (new), ours:** the shape envelope for a given area with the exact maximum of
  shared positions per disjoint pair; coolman-377's formula, stronger constants.
- **cmp_rects.py, check_envelope.py, find_env.py, cmp_env.py v1 (new):** comparisons with the kit, a naive recomputation
  (92 of 92 equal) and 4,000 random families.
- **reg16.py v1 (new):** the effect of the stronger envelope after each grouping gain and on the 16 regression cases.
- Results: results/audit686_l2_envelope_1222. Shapes and catalog equal the kit's; the kit's envelope is confirmed valid.

## 2026-12-22: first screen and grouping for the 686 audit, level 2 part 6

- **tools/floor_replay/l2/domain.cpp, domain.py, screen_params.py, screen.cpp v1 (new), ours:** the local groups, their
  residual scores and the first screen of coolman-377's exact-686 proof, recomputed. **group_prep.py, grouping.cpp,
  run_group.py v1 (new):** exact grouping optimizer per histogram and shore (depth-first, ratio bounds, no node cap),
  chunked and resumable. Env THR and NPOS are for the control only.
- **check_math.py v1 (new):** exact checks of the metric identities, residual formulas, gain map and pair double count.
  **control_group.py v1 (new):** brute force over set partitions, 576/576. **extract_inputs.py, cmp_domain.py,
  cmp_full.py v1 (new):** kit input extraction and comparisons, with tamper tests.
- Results: results/audit686_l2_grouping_1222. All 304,259 records and the 12,159 survivors equal the kit's.

## 2026-12-21: GF(3) search for the 686 audit, level 2 part 5 (ternary rank bound)

- **tools/floor_replay/l2/complete3.cpp v1 (new), ours:** the GF(3) version of the exhaustive search. Vectors are pairs
  of bit masks; single edits have both signs (40 per line). It has the singles / new-direction / deferred multi-edit
  phases and the projective coset bound (3^(r-k) - 1) / 2, and re-checks every listed matrix. Env RK and NOBOUND are
  for the checks only.
- **control3.py v1 (new):** a restrictive brute-force control on parallel-class line sets, with caps below rank(Z) = 25.
  It replaced a first version whose caps were mostly >= 25 and so tested little.
- **nbcompare.sh v1 (new):** results with and without the coset bound must be identical. **runjobs3.ps1:** the job
  runner for complete3.exe.
- Results: results/audit686_l2_ternary_1221. No rank-14 matrix with <= 19 changes mod 3; control 28/28; bound check
  36/36.
- **screen_counts.py v1 (new):** a DP over all histograms. It reproduces the first screen's binary-rank (5,310,524) and
  ternary-rank (124,603) counts exactly.

## 2026-12-21: rank / transfer conclusions for the 686 audit, level 2 part 4

- **tools/floor_replay/l2/complete.cpp v3:** new `listall` mode, which dumps every orbit level once (sizes checked
  against binom at every level), and `layouts` input that accepts an optional size column. The search itself is
  unchanged from v2; the control was rerun on v3 with 45/45.
- **tools/floor_replay/l2/factor13.py v1 (new), ours:** the maximal-rectangle obstruction for rank-13 matrices
  (Sylvester: span C = Y or span R = X; case (b) allows one extra coset of Y), plus matrix-orbit counting under the
  line set's stabilizer.
- **tools/floor_replay/l2/analyze_weights.py v1 (new):** a per-(T, d) summary, a check of the clean-span formula
  24 - d + D on every representative, and the factor test on every matrix.
- Results: results/audit686_l2_rankweights_1221. No matrix at T <= 22, none at T = 30 with d <= 16, and none at T = 24
  with d <= 22. At T = 24, d = 23 / 24 the counts are 19 / 3,489 (the kit's counts) with 5 of rank 13, and none of
  them factors.

## 2026-12-21: complete.cpp v2 and the small widths for the 686 audit, level 2 part 3

- **tools/floor_replay/l2/complete.cpp v2:**
  - **Bug fix:** `leaf()` returned when no column was deferred, which drops all-single solutions. Those exist only when
    T = d. The v1 runs (T = 26, 28 with d <= 23) were not affected, and v2 reproduces them line for line.
  - **New:** orderly orbit generator `orbits2` / `list2` (least image over the 12,000 elements, sizes checked against
    binom(30, d); cross-checked with union-find at d = 19, 22, 23).
  - **New:** env RK (rank cap), for the positive control only.
- **tools/floor_replay/l2/control.py v1 (new):** compares complete.exe with an independent itertools brute force under
  a raised rank cap. It found the bug (33/45 before, 45/45 after).
- Results: results/audit686_l2_smallwidth_1221. No matrices at T = 28, d = 1..18 or T = 26, d = 1..21.

## 2026-12-21: completeness search for the 686 audit, level 2 part 2

- **tools/floor_replay/l2/complete.cpp v1 (new), ours:** our own AGL(2,5) orbit enumeration of line sets (union-find,
  group order checked = 12000), and an exact search of every rank <= 14 edit pattern of weight T on a given set of d
  edited lines. Singles / new coset / deferred multi-edit branches; coset-incompatibility pruning; DP over cosets for
  multi-edit columns; every listed matrix is re-checked for rank, support, weight and width.
- **analyze.py, map_members.py, their_layouts.py, runjobs.ps1 v1 (new), ours:** summary against the kit's claims;
  mapping into their representatives' frame (explicit group element) and sha256 comparison with their lift files;
  canonical surviving column spaces; index -> layout through their orbits.py (lookup only); sequential BelowNormal
  job runner.
- Checked: our orbit counts equal theirs (4806 / 2691 / 1323 / 568 / 218). Before the full run, their four
  contributing representatives were reproduced matrix for matrix, and 0 was found on three other (28, 22)
  representatives. Fixes during the build: 64-bit node counters (Windows long is 32-bit), and pruning that reduces each
  column's images once per node. Results in results/audit686_l2_completeness_1221.

## 2026-12-21: own checks for the 686 audit, level 2 part 1

- **tools/floor_replay/l2/census_check.py v1 (new), ours:** per-aggregate census (partitions of 86 - 2 H2 - 3 H3 into
  parts {1, 4..13}) against the kit's aggregates.json, with the total cross-checked against all partitions of 86 into
  parts <= 13.
- **tools/floor_replay/l2/eleven_check.py v1 (new), ours:** the eleven last-width substitutions one by one: histogram,
  T, width step, new margin = prior + v + 2w, compared with last_width.json and final-eleven.csv.
- **tools/floor_replay/l2/lift_check.py v1 (new), ours:** our own lifting of each saved weight-26/28 hit space to all
  exact-weight matrices, digest compared with lift2822/lift2623.json. Their orbits.py is used only to map an index to its
  layout.
- **tools/floor_replay/l2/factor14.cpp v1 (new), ours:** rank-14 maximal-rectangle factor obstruction (candidate lists
  from X and from Y must reach rank 14). **factor_control.py v1:** positive control with random 14-rectangle sums.
- Checked: tamper tests (aggregate +1, price -1, digest replaced) are all caught; 20 of 20 positive controls are
  accepted. Results in results/audit686_l2_1221.

## 2026-12-21: replay tools for coolman-377's exact-686 kit (686 audit, level 1)

- **tools/floor_replay/resume.py v1 (new), ours:** resumes the kit's 57-stage replay from a given stage. It reads the
  task list from replay.py with `ast` (does not run it), checks every SHA256SUMS hash and the restored quick.cpp hash,
  and runs the same child command lines. Their replay.py has no resume.
- **tools/floor_replay/binstdout.h v1 (new), ours:** force-included through the kit's `CXX`; puts stdout in binary
  mode before `main()` on Windows, so C++ output has LF line endings like the kit's certificates. No effect elsewhere.
- **tools/floor_replay/cmp_log.py v1 (new), ours:** compares our stage outputs with coolman-377's Mission Control log,
  stage by stage, as line multisets.
- Checked: resume.py from stage 6 and from 17 reran stages that replay.py had run, with the same lines. Without
  binstdout.h, triple.cpp output differs from certificates/triples.txt only in `\r\n` vs `\n`; with it, both builds are
  byte-identical, and checktriple passes ("Orbit/Direct 428 triple records matched", as in their log).
  cmp_log.py: 42 of 57 stages identical; the rest explained in results/audit686_l1_1221/README.md.

## 2026-12-18: the full 873472d9c326 inequality as one LP row (area 50)

- **search/frame14/nodelp_v22.cpp (from v21), ours:** optional "H456" on a node line (needs COUNTS). One row on the point
  side for TheLarkInn's hub-proved 873472d9c326: 1441300 + 1275 D <= 2100 W + 5162 H4 + 946 H5 + 2074 H6
  (Hk = rows of the table with a cell of multiplicity >= k). A point pattern adds its indicators for w >= 3, 4, 5 (w =
  largest heavy part, multiplicity w + 1) and its even cells; the row is scaled by 1/1000; certificate line "HROW y".
  Without H456: identical to v21.
- **search/frame14/chk14node_v14.cpp (from v13), ours:** checks HROW in exact integers: + y times the point coefficient
  in each point bracket (1e-9 units), + y (2100 W - 1441300) in the bound; refused unless y >= 0, K = 14, q = 5 and W
  exact. Without HROW: identical to v13.
- Checked:
  - v22 without the row reproduces v21's LP values on the 50 nearest open profiles exactly (max difference 0);
  - v14 gives the same 62 lines as v13 on results/area50_even2122's certificates;
  - five tampered copies of the pilot certificate are all refused (HROW 0, negative, given twice, COUNTS changed, COUNTS
    removed);
  - pilot: 1 of the 50 nearest open profiles closed (v6788_a8, W = 689, bound -18.77), verified by v14.

## 2026-12-18: small cell cores for code 303030 (results/core303030_1218, in progress)

- **three_lines/lratcore.cpp v1 (new), ours:** reads a text LRAT refutation and lists the original clauses it uses
  (dependency sweep back from the empty clause). Not a checker; only for proofs already accepted by lrat-check.
- **three_lines/coremap.py v1 (new), ours:** maps the used clauses of a cnf7 (lizthegrey, gist 7b9a8330) refutation to
  cells (point, line), checking cnf7's clause layout (every cover clause a positive K-clause of fresh variables), and
  writes the CNF with only the core's cover clauses.
- **three_lines/mincore.py v1 (new), ours:** shrinks a core by single-cell deletion (CaDiCaL, time cap), then re-solves
  the final set with text LRAT and lrat-check.
- **three_lines/needcells.py v1 (new), ours:** removes one cell at a time (330 solves, cap), checks every SAT model on
  all clauses; checked SAT = the cell is in every core. Validated on 5b6d (0 needed; consistent with its 7-cell core).
- **three_lines/blockdrop.py v1 (new), ours:** the same for whole rows (15) and columns (28); lower bound
  max(needed rows, needed columns). Validated on 5b6d (0 needed).
- Checked on root 5b6d: core 13 cells; the 13-cell CNF re-solved UNSAT and LRAT_VERIFIED; per-cell drops 12 UNSAT, 1 SAT;
  zero-cell control SAT; shrink to 7 cells, irreducible (every single drop SAT), LRAT_VERIFIED.

## 2026-12-18: lizthegrey's 71 codes vs our K = 12 record (results/liz71_check_1218)

- **three_lines/liz71_compare.py v1 (new), ours:** reads lizthegrey's 71-code table for hub piece 4c19f9757d9a (gist
  9bc4bd1b, data only) and looks up every profile, up to permuting the three lines, among the K = 12 profiles our
  cert12 record refutes (whole runs or complete 961-piece splits, every piece LRAT_VERIFIED; and the 18 lizenc leader
  roots of (0,0,0,3,3,3,3)). Checked: all 71 codes found; tamper test (one profile replaced by (0,0,0,0,0,0,12)) is
  reported NOT IN OUR RECORD and the count drops to 70 of 71.

## 2026-12-16: closed-rectangle check (results/closedrect_check_1216)

- **closedrect/closedcount.cpp v1 (new), ours:** counts the closed rectangles over all 2^25 row sets, with max area
  and area histogram.
- **closedrect/witness_check.py v1 (new), ours:** checks a rectangle list (all-zero, closed, union, area). Used on
  tux-00's 537 witness.

## 2026-12-16: counting-solver test tools (results/pbtest_1216)

- **pbtest/pbenc.py v2, ours:** mode `xcut` adds cross-line counting (area caps per rectangle, line and point; cross-line
  separation need and caps), all implied. The `cut` output is byte-identical to v1, which is kept as `pbenc_v1.py`.
  Checked: two lines 183/183; K = 11 sample 300/300 agree; the 10 hard cases time out.
- **pbtest/pbenc.py v1 (new), ours:** an OPB encoder of the t-line restriction (the tl3sat v1 model). Mode `cut` adds
  lizthegrey's within-line separation counting as two implied constraints.
- **pbtest/checkpb.py v1 (new), ours:** cover check of a RoundingSat model.
- **pbtest/valbatch.py, runone.py v1 (new), ours:** the batch runner, comparing with known answers.
- **Checked:**
  - Two lines: 183/183 answers agree, and all 59 SAT covers pass the check.
  - Three lines at K = 11: 2,280/2,290 agree, 0 disagree, 10 time out.
  - An empty model is rejected.

## 2026-12-16: four lines need 13, certificate tools (results/cert12)

- **three_lines/tl3sat_v4.cpp v4b (new file, from v3), ours:**
  - type profiles for t = 1 and t = 4 (four-line type order 0 1 2 3 01 02 03 12 13 23 012 013 023 123 0123, as in
    lizthegrey's case lists), a four-line split without symmetry rows (sym = 1 refused for t = 4);
  - t = 2 and 3 CNFs are byte-identical to v3. v4 (b49109779305ea5a) was used only for planted tests; v4b ran the 83
    four-line cases.
  - Checked: CNFs identical to v3 on 5 tests; planted 17-cover split end to end (961 pieces: 60 SAT covers OK
    including the planted piece, 901 UNSAT verified); q20 planted SAT cover OK.
- **three_lines/tl3sat.cpp v3 (unchanged):** `tl3sat_v3c.exe` (sha16 67d70a6d098c615c), which ran cert12 and k12tr,
  is a build of this source (same time stamp, source sha16 9196c0867c612ba1).
- **three_lines/fl4enum.cpp v1 (new), ours:** four-line case accounting by traces.
  - It enumerates all count vectors of 12 rectangles over the 15 types and takes orbits under the 8 line orders. A
    case is refuted when a two-line or three-line trace is in the refuted tables (closed downward and under line
    orders). It writes the survivors.
  - Checked: with lizthegrey's tables it reproduces their 7,326 / 80 split (set-equal, 2026-12-15). With ours it
    leaves 58, all checked direct runs.
- **three_lines/sym4.py (new), ours:** the realized line orders of four parallel lines. There are 8, those keeping
  the pairing {0,3},{1,2}, with 100 maps each. Verified on the hub by TheLarkInn (73fc2ebbc334).
- **three_lines/cert12_record.py v2 (new), ours:**
  - What it does: builds the per-case record of the 83 four-line cases (omitted line, retained line order, trace,
    refuted profile, line map, certificate) from our job lists and results only. It keeps only UNSAT +
    LRAT_VERIFIED rows; a split counts at 961/961.
  - v2 adds lizthegrey's cnf7.py as a source. The encoder sha256 must start with 72a50d78, the pinned roots must
    equal the encoder's own leader list, and every root must be verified.
  - It also writes the fl4enum input tables.
  - Checked: tamper tests on copies, all caught. In the inputs: a flipped answer, a failed check, a missing split
    piece, a SAT piece. In the cnf7 source: a missing root, a failed root check, a non-leader pin.
- **three_lines/check_children.py v1 (new), ours:** checks our tables against lizthegrey's four children of
  11ebbf1c29b3. It decodes their exact text: digit d counts rectangles with missed-line mask d.
  - Checked: tamper tests (a removed child-3 orbit, a removed two-line entry, a removed four-line case), all caught.
- **three_lines/cert12_check.py v1 (new), ours:** the anchor replay of results/cert12 (record byte-identical, fl4enum
  built and run, children check), printing RESULT lines.
- **three_lines/lizenc/ (new), ours:** checks we ran before using lizthegrey's cnf7.py.
  - `validate_group.py`: their 600 maps against our group file.
  - `validate_leaders.py`: group closure, and our own leader enumeration.
  - `planted_test.py`: planted-cover symmetry test, as for tl3sat v3. It now handles covers that have no failing
    images.
  - `cover_check.py`: an independent cover check for a SAT model.
  - `run_piece.sh`: CNF, then CaDiCaL text LRAT, then lrat-check, then gzip. Checks run one at a time; there is a
    disk precheck; SAT answers are cover-checked.


## 2026-12-15: even-cell limit from the hub-proved parity result (chk14node v13), test only

- **search/frame14/chk14node_v13.cpp v13 (new, from v12):** the EVENMIN limit now follows TheLarkInn's hub task
  873472d9c326 (verified, judge verdict "proved", recorded 11:34 UTC; read-only og show): for any 14 rectangles
  covering every zero, D >= 21 and W % 2 == D % 2 (D = cells of positive even multiplicity, W = total area). So
  k <= 22 when the certificate fixes W and W is even (COUNTS pinning all 14 rectangles, or a one-area window), else
  k <= 21; K = 14 and q = 5 only. k is still never trusted beyond that. nodelp v21 is unchanged (k comes from the node
  file). Checked (runs/chk13_test): per-certificate output identical to v12 on all 5,126 even-cell certificates
  (518 closed, 1 refused) and on the six t21 test sets; old tampers give v12's verdicts except k = 21, which is now a
  valid premise and closes; new tampers: k = 22 on an even-W node closes, k = 23 refused, k = 22 on an odd-W node
  (W = 689) refused, k = 30 refused. Gain on a seeded sample of 50 of the 2,574 open area-50 profiles at floor 687
  (EVENMIN 21 / 22 by parity): 1 closed and verified (v3320_a10, 54.901), mean LP drop 0.156, 10 within 0.1 of 55.



## 2026-12-15: split + symmetry for three-line profiles (tl3sat v3, verify_split.py v1)

- **three_lines/tl3sat.cpp v3 (from v2), ours:**
  - The method is lizthegrey's, as they described it in 20426123. Our implementation is written from that
    description.
  - New commands:
    - `group`: the 600 row maps of the three-line sub-table, each checked exactly, plus a closure test. The group is
      cached in tl3sat_group.txt and re-checked map by map on load.
    - `splitjobs`: the 961 pieces of a profile, splitting on the first tau-rectangle's row sets on two of its lines.
    - `cnfjob`: writes the CNF of any batch job.
    - `symtest`: planted-cover soundness test.
  - Batch jobs take an optional field `tau:Sa:Sb:sym`.
  - With sym = 1, each piece adds lex rows R_k0 <= g(R_k) for the maps that keep the profile (soundness argument in
    the source header and in results/three_lines_k12).
  - Without a split, CNFs are byte-identical to v1 and v2.
- **three_lines/verify_split.py v1 (new), ours:** checks that a split's 961 pieces are exhaustive and consistent, and
  reports the verdict (all UNSAT with verified proofs, or a SAT piece with a checked cover). With `regen`, it also
  regenerates every CNF and compares hashes.
- **Checks:**
  - group: order 600, closed under composition;
  - symtest on two planted covers, with 5 choices of tau: every minimal image is SAT and non-minimal images are cut;
  - k11_0079: 961 of 961 pieces UNSAT, 514 s against 2,070 s as one run;
  - CNF regeneration: 1,922 of 1,922 match;
  - a tampered group cache is rejected.
- **Gain:** profile (0,1,1,2,3,2,3) at K = 12, undecided after an hour as one run, is refuted in 1,344 solver-seconds.
- **Loss:** a profile's proofs are large (739 MB gzipped for profile 13), so they stay off GitHub, with full hashes
  published. Without the cache, the first group build takes about 20 s on 2 threads.



## 2026-12-15: two-line type profiles (tl3sat v2)

- **three_lines/tl3sat.cpp v2 (from v1), ours:** with t = 2, a type profile has the types 1, 2, 12 (`cnf 2 K a,b,c`,
  and batch jobs `id 2 K a,b,c`), with each rectangle's lines forced by its type and lex order inside a type, as for
  t = 3. Nothing else changed: for three-line profiles v2 writes byte-identical CNFs to v1 (3 profiles compared), and
  the self-test passes. Checked: planted (4,4,0) at 8 and (4,4,2) at 10 SAT and cover-checked; (1,1,8) at 10 UNSAT
  with an LRAT proof accepted by lrat-check; tampers fail as expected (results/two_lines_118). Gain: two-line facts get
  checked proofs (the (1,1,8) case of lizthegrey's two-line rule). Loss: none known.



## 2026-12-15: three parallel lines (tl3sat v1, new)

- **three_lines/tl3sat.cpp v1 (new), ours:** for the rows of t lines of one parallel class (lizthegrey's c(U)), a CNF
  encoder (normal-form rectangles, one clause per zero entry, optional 7-type profile with lex order inside a type), a
  self-test (S3 maps of the three lines found and checked as zero-preserving bijections; all 60 parallel triples
  isomorphic; profile orbit counts), and a batch runner: CaDiCaL with LRAT per case, each proof checked by lrat-check,
  each SAT answer checked as a cover by a bit-mask checker. Threads with a live cores file, below-normal priority,
  resumable results.csv, stop file, a memory gate (a proof check waits until free RAM covers the proof) and a disk gate
  (waits below 20 GB free). Checked: known answers t = 1 (3 UNSAT / 4 SAT), t = 2 (7 UNSAT / 8 SAT), t = 3 (12 SAT);
  planted S3 images SAT; five proof / CNF tampers NOT VERIFIED (results/three_lines_k11). Gain: K = 11 for t = 3, all
  2,290 orbits, 45.7 min on 10 workers with checked proofs. Loss: none known; CaDiCaL on Windows has no time limit, so
  the stop file acts between cases.



## 2026-12-14: cell rule and even-cell row (nodelp v20, v21; chk14node v11, v12), test only

All four rest on a premise from outside, TheLarkInn's affine-parity result (hub task 8585aff928e8, verdict pending):
any 14-cover has at least 20 cells of positive even multiplicity, and total area >= 700 if no cell is covered 4 or more
times. Not used for any published result yet.

- **search/frame14/nodelp_v20.cpp v20 (new, from v19):** node token "MCELL p l" (no fixed rectangles, (p, l) a zero cell):
  the marked point and the marked line become their own classes, and allow only profiles with e >= 3 and patterns with a
  heavy part of weight >= 3 (multiplicity >= 4). This is a relaxation: nothing ties the two ends. Certificate line MCELL.
- **search/frame14/chk14node_v11.cpp v11 (new, from v10):** checks MCELL: no fixed rectangles, (p, l) a zero cell, and
  the affine group maps (p, l) onto all 600 zero cells; the marked classes use the restricted profiles and patterns.
- **search/frame14/nodelp_v21.cpp v21 (new, from v20):** (1) node token "EVENMIN k": one row per side, the sum over
  points (and over lines) of each pattern's even cells (cells covered twice plus heavy parts of odd weight) >= k;
  certificate line "EVENMIN k y0 y1". (2) With MCELL, a link: the point and the line each designate one heavy part of
  weight >= 3, with one equality row per shape-count vector, so both ends carry the same shape multiset (still weaker
  than the same rectangle labels); certificate block LINK.
- **search/frame14/chk14node_v12.cpp v12 (new, from v11):** checks EVENMIN (y >= 0; k <= 20 and K = 14 only, so k comes
  from the premise and is never trusted from the certificate) and LINK (best designation and tag re-taken by the checker).
- **Checks:**
  - Without the new tokens, v20 and v21 match v18 exactly on open33 and coolman26 (59 nodes; status and values
    identical; certificates identical block for block). v11 and v12 give v10's verdicts on the v18 references (13 of 13).
  - Soundness: real covers with a multiplicity >= 4 cell moved to (0, 1) stay open (5 of 5, v20 and v21, the latter
    with EVENMIN set to the cover's own even-cell count, 224 to 288); 0 real-cover violations.
  - On 50 open area-50 profiles at floor 685 (25 nearest, 25 random), closed and verified: MCELL 1; MCELL + LINK 1;
    EVENMIN 20 alone 15; MCELL + LINK + EVENMIN 20 15.
  - Tampers refused: MCELL removed, an incident cell, a fixed rectangle, a changed multiplier, EVENMIN removed,
    EVENMIN k = 21 or 30, a negative multiplier, a multiplier tripled, a duplicated EVENMIN line.
  - Found and fixed in v12 during the tampers: the first build accepted k from the certificate (k = 30 closed).

## 2026-12-14: nodelp v19 put in use (pinned-pair pilot)

- **search/frame14/nodelp_v19.cpp v19 (built 2026-12-13, now in use):** setup only, no change to any LP, bound or
  certificate: the point-partition score table is filled on demand (same exact function and memo), and profiles are
  stored compactly. Checked 12-13 (BENCH.md): identical status, values and certificates to v18 on N3 (378 nodes) and N4
  (15), real-cover set S 76 nodes open, 0 violations; setup 523 s to 4.5 s (N3). Used from 12-14 18:52 for the pinned-pair
  pilot, one process per case, because v18 holds every case in memory and its area-54 setup did not finish in 900 s.

## 2026-12-14: pinned-pair manifest tools v1 (results/pinpair_manifest)

- **tools/pinpair/mkmanifest.py v1 (new):** extends mkpairs.py to the second rectangle of area 50 and 49: 65 + 640 +
  1,040 = 1,745 classes, manifest.csv and node files at floor 685 (XMIN 85). Checked: the 65 type-54 node lines equal
  the pilot's; 640 and 1,040 equal the Burnside counts; about 5 s on 1 core.
- **tools/pinpair/chkpairs2.py v1 (new):** independent exhaustiveness check for the area-50 / 49 classes (own group,
  own enumeration of the 360,905 maximal rectangles, Stab(A)-orbits). Both files pass; dropping or duplicating one
  class fails.

## 2026-12-14: general-q frame floor tools v1 (results/genq_frame)

- **results/genq_frame/floor_q.py v1 (new):** michaelreaton's residual-frame total-area floor for K rectangles on
  AG(2, q), any q, exact rationals (Fraction), knapsack DP over the lines with Q <= e^2. Checked: q = 5 gives 669 and
  651 for K = 13 and 16 (as floors_exact.json) and 662 for K = 14 (the Lean floor); 1 below michaelreaton's 663 / 657
  / 646 at K = 14, 15, 17 (his certificate uses more). Runs q = 3, 4, 5, 7 in under a minute on 1 core.
- **pattern.py v1, hull.py v1 (new):** tests of the even-spread and concave-envelope rules against floor_q.py; the
  envelope rule matches it for every K at q = 3, 5, 7 and is at most 1 below at q = 4.

## 2026-12-13: benchmark suite v1 (bench/bench_nodelp.py, BENCH.md)

- **bench/bench_nodelp.py v1 (new):** fixed benchmark for nodelp: sets N1-N5 (frozen node files in bench/nodes/) and
  the real-cover set S, 4 threads, BelowNormal, one run per set; records setup and node time apart, nodes per
  core-second, peak memory, the other core users, and the identity check against the v18 outputs in bench/ref_v18/
  (status + LP value + certificate block per node). Checked: its parsers reproduce the v18-vs-v19 identity found by
  hand on N4 (15/15, certificates identical). No suite run yet.

## 2026-12-13: pinned-pair tools v1 (mkpairs, chkpairs)

- **tools/pinpair/mkpairs.py v1 (new):** the 65 classes of two 6×9 rectangles under the 12,000 symmetries, written as
  nodelp NODE lines with 2 fixed rectangles in the checker's labelling (an isomorphism from coordinates to the table is
  found and verified on every line). **tools/pinpair/chkpairs.py v1 (new), the independent check:** reads the node file
  only, rebuilds the 12,000 automorphisms from the table's own affine frames (each verified on all 30 lines), and
  checks by union-find over all 499,500 pairs that the nodes hit every orbit exactly once: EXHAUSTIVE, NO REPEATS.

## 2026-12-13: hub tree tools v1 (crawl, patrol, summarise)

- **tools/hub54/factcheck.py v1 (new).** Exact bitmask check of the facts the fleet posted on e69ce9fa40a1 (affine plane,
  Z·Zᵀ, 360,905 maximal rectangles and top area counts, area-54 shapes and arcs, Fabnil's identities), run on the hub's
  table and on our own AG(2,5) from coordinates; both agree, all OK (results/hub_area54/factcheck_out.txt). The 360,905
  count matches our earlier pool.
- **tools/hub54/crawl.py, patrol.py, summarise.py v1 (new).** They read the hub's AG25-COVER-AREA54 tree with `og show --json`
  (read-only: no take, submit or post), save one JSON per piece, diff two snapshots and list new replies in the AG25
  threads. Checked by hand against `og show` on the root and on 782d8cbbb8df / 1c512db5658e (same state, parent and
  pieces). They compute no results, only collect the hub's own records.

## 2026-12-13: nodelp v18 / chk14node v10 tested; anchor tool v2

- **nodelp v18 / chk14node v10 (ones row per shape pair) tested** (results/v18_shape_pair_1213, anchor
  b49-shapepair669): real covers 76 nodes, 0 violations; chk14node v10 gives the v6 verdicts on old certificates
  (coolman-377's 26: 12/12; area 50 a = 12: 2,743/2,743); tampers on the new ONES2 block refused (block removed,
  zeroed, duplicated or swapped pair, wrong count, malformed number). Result: coolman-377's 26 at floor 679 unchanged
  (12 closed, 14 open; the nine at 680 stay open); our 33 open at floor 669: 1 closed (v223_a4, 54.992062), so area 49
  a = 2..9 at 669 is 8,615 of 8,647, 32 open. No source change.
- **tools/anchors/anchor.py v2** (v1 kept as anchor_v1.py): check commands run in bash (Git Bash on Windows,
  ANCHOR_SHELL overrides), never cmd.exe, and a missing bash is an error, not a fallback. Found while making
  b49-shapepair669: under cmd.exe the ';' in the check commands of b49-cap669, b49-cuts669 and q4-k10-profiles is not
  a separator, so their checks broke. With v2 all three pass again with the recorded results; the q4-k10-profiles
  check gets a `grep '^RESULT' k10_chk.txt` so the checker line reaches stdout (recorded result unchanged). Re-check of all 14 anchors with v2 (2026-12-13 02:30): all OK, files and results the same.
## 2026-12-13: area-50 publisher v4 (runs/area50_679/publish.py), open-folder script v2 (update_open.py)

- publish.py v4 marks a halted, partial case as HALTED with its not-run count, and lists the remaining cases as
  "not run" once the run is halted (run2.stop present). Backup publish_v3.py. Used for a = 9 after the halt.
- update_open.py v2 counts LP errors (status other than closed) as open, as the publisher already did. Backup
  update_open_v1.py.
- The area-50 run was halted at the user's request (2026-12-13 00:47); the partial a = 9 certificates were
  checked in 8 parts instead of 4 (same checker, chk14node v6).
## 2026-12-13

- **tools/symmetric: symv2 v1d, symcheck v1d, symrun v1, lratrenum v1, leanchk v1, check_run v1, pe_stack v1** (new),
  Piraco01 with Claude, on motoki317's symmetric-cover idea (#37904): a certified search for covers invariant under one
  affine map. Replaces symcnf v1 + plain CaDiCaL for this question (symcnf_v1.cpp is kept): v1's zero-orbit clauses
  averaged ~22,000 literals and ctl18 / motoki case 1 / K=16 4x4 ran 2 h each with no answer. New: strict dominance,
  normalizer case split, per-node dominance, an exact weighted bound with integer weights (the certificate), a budget
  mode (total rectangles <= K over all orbit sizes), a certified node tree for open cases, and LRAT proofs checked by
  lrat-check and by Lean's proved-sound checker. Versions on the way, kept in runs/symsearch/v2: v1a split only, v1b
  budget, v1c bound before dominance (cone 14: 519 s uncertified in the cone engine -> 26 s certified), v1d tree.
  Checked: q = 3/4 controls in both modes, forced trees with 53 LRAT leaves, 20 tamper tests refused, planted q = 5
  K = 18 test SAT (tools/symmetric/README.md). Fixes found on the way: text-mode CNF wrote CRLF (now "wb"); stale case
  files (cases/ cleared at start); the checker accepted an edited rhs (now compares claimed lhs/rhs with its own);
  parked threads ignored the stop file (fixed).
- **cadical_stack1g.exe** (ext): Lean's bundled cadical.exe with a 1 GiB stack reserve (2 bytes differ); the 1 MiB
  stack overflowed in the LRAT chain recursion (rc 127). Recorded in ext/README.md with lrat-check (drat-trim commit
  2e3b2dc) and leanchk.

## 2026-12-12

- **area-50 driver run2.sh** (runs/area50_679, from run.sh = run_v1.sh), ours: same tools and per-case commands (nodelp v12, chk14node v6, unchanged), but each case's exact check runs in the background in 4 certificate parts (one checker process per part, 1 thread each) while the next case's LP starts; a balancer keeps LP threads + check processes within `cores_total`. Checked: a = 12 split into 4 parts gives every certificate byte-identical apart from line endings, and 686 + 686 + 686 + 685 = 2,743 closed, 0 not verified, as the single check did. Gain: v6 alone used ~1.6 cores per check and blocked the run (a = 10: 48 min).
- **tools/profiles/mkcases.py v1** (new): writes the CASE lines of the profile route with exactly the shape list the
  checker derives (area = cap, or c2 - budget .. c2). Written after an inline generator listed every shape when a = K
  and the checker refused those 15 certificates (results/item2_sample679). Reproduces all 25 case files of the sample.
- **nodelp v18** (from v17) and **chk14node v10** (from v9), ours, extending coolman-377's ones row: one ones row
  per shape pair (cells covered exactly twice, by shapes i and j, counted at points and at lines must match). A
  column says how its ones split into pairs; at a point the doubles of type ij are capped by pairs_ij(cfg) times the
  largest line overlap of two distinct rectangles of those shapes (lines alike with points). Certificates get an
  ONES2 block; the checker recomputes the best capped split exactly. Built, NOT tested yet; tests (real covers, old
  certificates, tampers, the 33) after the area-50 run.
- **nodelp v17** (from v16), diagnostic only: env `NODELP_MIP=SECS` re-solves an open node's final master as a MIP
  (integer column weights and counts, penalty slacks fixed to 0) and writes "mip" / "mipbound". Default run = v16.
  On the 33 open area-49 profiles: 10 keep a value >= 55, so no rounding cut closes them (results/cuts_options_1212).
- **nodelp v16** (from v12) and **chk14node v9** (from v6), ours: boxes of profiles. `CRANGE n lo.. hi..` nodes, local
  caps from hi, McCormick pair rows (`PAIRSB`), x bounds [max(lo, fixed), hi]; the checker maximises the count part
  exactly over all integer vectors in the box (DP over shapes, count, area, area-cap count). On COUNTS nodes v16 = v12
  (certificates identical) and v9 = v6 (all 32 bundle files, same verdicts). Box soundness: 76 real-cover boxes stay
  open; 155 q = 4 box certificates verify; 318 forged or malformed refused. Slower than single profiles on q = 4
  (results/boxes_q4test).
- **tools/profiles/boxdrive.py v1** (new): driver for boxes of profiles; splits the profiles into boxes of at most
  `startsize` before the first LP (a single wide box covers the whole case and is too slow), accepts a BOARD line.
  Test helpers to_boxes.py and tamper_box.py.
- **nodelp v15** (tried, no gain; source in `tools/search/frame14/old/`; no checker change needed, as no certificate
  used it): triple rows, per shore and shape triple sum_v triples(cfg_v) <= M3 N3, M3 = the most positions 3 distinct
  rectangles share (group-reduced search with two witnesses per pair mask). On all 1,672 shape triples of the 33 and of
  coolman-377's 26, M3 equals the smallest of the three pair maxima, so the rows add nothing; true optimum on the 33
  unchanged, coolman-377's 26 still 12 closed; real covers: 76 nodes, 0 violations.
- **nodelp v14 / chk14node v8** (tried, no gain; sources in `tools/search/frame14/old/`): cross-shore pair rows (two
  distinct rectangles share p points and l lines; the board bounds a p + b l per shape pair, computed with the group;
  certificate codes 2..4). True LP optimum (NODELP_FULL) on the 33 open floor-669 profiles identical to v12; coolman-377's
  26 unchanged. For reference, on the 33 coolman-377's saturated-pair cut alone lowers the true optimum by up to 1.02 (on 20 of them),
  the degree rule alone by 0 (each measured with the other switched off).
- **nodelp v13 / chk14node v7** (tried, no gain; sources in `tools/search/frame14/old/`): coolman-377's saturated-pair
  argument extended to positions of degree 4 (the other two rectangles must jointly cover the pencil). Measured on the
  33 open floor-669 profiles and coolman-377's 26: LP values identical to v12, nothing new closed (no shape pair is
  certified). v12 / v6 stay in use.
- **nodelp v11/v12 and chk14node v5/v6** (new files; v10 and v4 kept): coolman-377's degree rule and saturated-pair
  cut (discussioncomment-20341647). Both tools build the board's maximal rectangles and (v12/v6) its automorphism group
  x -> Ax + b (12,000 maps at q = 5, 2,880 at q = 4; each checked to send lines to lines; transitive on points and
  lines) and compute every premise themselves: which 1- or 2-rectangle profiles occur (none at floors 669/679: degree
  >= 3 holds), the largest overlap M per shape pair and shore (orbit representatives against all rectangles), and
  saturation per shape (no rectangle of shape k contains a point v and the 5 lines through another point that miss v;
  lines dually). With pinned counts, one row per shore and shape pair: sum_v pairs_ij(cfg_v) + (M - 1) * (pairs of
  type ij at degree-3 positions whose third rectangle has a saturated shape) <= M N. Certificates get a PAIRS block
  (z = minus the row dual, >= 0). v11 needed every case shape saturated and computed facts per case (382 s setup at
  floor 669); v12 decides per third shape and caches per shape pair (1.9 s). Checks: real covers (19 covers of the
  25 x 30 board, 76 nodes at the LP optimum, min gap 19.57, 0 violations; the per-third-shape claim re-derived by brute
  force in Python on those covers: 106 pairs, 0 counterexamples); q = 4 planted cover open; tampers rejected (74 forged
  onto the planted 11-cover's profile, negative z, no COUNTS, bad index, bad side); v12 = v11 where both apply
  (coolman-377's 26: 12 closed each; same small-profile facts at q = 4). Gains: floor 669 open area-49 profiles
  50 -> 33; coolman-377's floor-679 set 15 -> 14. Regression: v6 verifies every older certificate set again (floor 669 a2..a9 8,486; floor 677 261; caps 111; v11 6; coolman-377 v10 11; q = 4 15,203; 0 not verified).
- **nodelp v9 and chk14node v3** (`search/frame14/nodelp_v9.cpp`, `chk14node_v3.cpp`, new files; v8 and v2 unchanged;
  item 5, the q = 4 route): any order q. A node file may start with `BOARD q`; the checker takes `board=q` and builds
  AG(2,q) itself (q = 5: the fixed incidence rows; q = 4: GF(4); prime q: y = mx + b, x = c), and a certificate must
  name the same board. Need q(q^2 - K), the general-q residual frame of michaelreaton (maths/frame14 "General q",
  checked by maths/tools/frame_q.py), class packing q + 1 bins of q - 1. With no BOARD line, or q = 5, every formula
  is the old one. Checks: v9 against v8 on the 323 floor-677 profiles and the 322 depth-1 split nodes, every status,
  value, bound, round and column count equal, and the 261 certificates byte-identical; v3 against v2 on those 261,
  output identical; v3 re-checked all 8,486 floor-669 certificates, 8,486 verified (a2..a9 as before); at start-up v3 checks that its
  general exact formulas equal the q = 5 ones as fractions on a test grid. Gain: the q = 4 profiles can be solved and
  checked by the same tools; loss: none measured (7.4 s against 7.7 s on the 323).
- **count_profiles.py** (`tools/profiles/`, new): counts shape profiles of K maximal rectangles with total area >=
  FLOOR, in all and by largest area, from the board itself (33 shapes, 360,905 rectangles asserted). Sizing for
  10-plan-15.md. Check: K = 14, floor 669, largest area 49 gives 10,619 profiles (a = 1..14), consistent with the
  8,647 for a = 2..9 in certificates/b49_profiles_669.
- **Old versions and helpers now in the bundle** (no code change): `tools/search/frame14/old/` (30 earlier versions
  that were kept only locally: nodelp v1-v5, chk14 / chk14node v1, lp14 / lp14mt / verify14 / cert14 / count14 earlier
  versions, dirprof v0-v1, price14 s1), `tools/search/frame14/helpers/` (soundness and exploration scripts:
  check_rowcls.py, inspect14.py, nodelp.py (the Python v1 node LP), nodelp_covers.py, nodelp_sound.py, tight14.py),
  `tools/q4/old/` (q4cover v1, q4vipr v1) and `tools/q4/q4ilp_cases.py` (HiGHS cross-check per case). Copied unchanged;
  every tool in use was compared with its working copy, and all match.
- **q4complete.py** (`tools/q4/`, new): independent completeness check of the q = 4 profile route: rebuilds AG(2,4)
  from GF(4) tables, the 6,294 maximal rectangles and every multiset of K shapes with area >= 240, and checks each has
  a CLOSED certificate with those counts. Check: K = 10, 15,203 needed, 15,203 verified, 0 missing; an earlier inline
  version gave the same.
- **nodelp v10 and chk14node v4** (`nodelp_v10.cpp`, `chk14node_v4.cpp`, new files; v9 and v3 kept): local count caps,
  coolman-377's suggestion (discussioncomment-20341647). With pinned counts, a point or line may only take a profile
  whose count of each shape is at most the pinned global count (a point lies on at most x_i rectangles of shape i).
  The checker drops profiles over the cap itself. Without COUNTS: identical. Measured at q = 4: the planted node with
  4 rectangles fixed went from 141 s (v9) to 1.2 s; all 12 planted nodes 13 s, all open, 0 real-cover violations.
  Tamper tests at q = 4 (results/q4_frame/tamper): 79 K = 10 certificates forged onto the planted 11-cover's profile,
  79 of 79 rejected; a non-maximal fixed rectangle, counts outside the case, a STRUCT claim without a contradiction, a
  missing BOARD line and a q = 5 certificate at board 4 are rejected. Note: changing multipliers is accepted whenever
  the changed ones still prove the bound (the checker recomputes it); 44 of 85 sample nodes close even with all pay
  multipliers zero, because every allowed point profile has excess 0 there (frame score 0 < 24).
- **q4nodes.py** (`tools/q4/`, new): writes the q = 4 node files: every shape-count profile of K rectangles with area
  at least 240, grouped by largest area and its count a (coolman-377's casework), and a planted test node pinned to a
  real cover with its COVER line. Check: 15,203 profiles for K = 10, per a the same counts as the earlier list.

- **q4vipr v2** (case fixings, `case=FILE`; v1 in git history): the symmetry step done outside the log, one VIPR
  instance per anchor case (tools/q4/cases: A = contains area-30 rectangle 0, the single area-30 orbit; B1-B3 = no
  area-30, area-24 orbit k represented by rectangles 48, 49, 50, earlier orbits banned; C = no area 30 or 24).
  Measured with 20,000-node caps on 10 threads: C closes at the root (1 node); A closes no leaf (102 s); B1 closes 8
  (73 s). Route not viable with an LP tree: fixing the anchor does not lift the LP enough. Parked with v1.

- **q4vipr v1** (`tools/q4/q4vipr.cpp`, new; coolman-377's proof-log idea): plain LP branch and bound on the order-4
  covering program that writes a VIPR 1.1 certificate (optimum exactly 11: the known 11-cover, cutoff "at most 10",
  leaves closed by exact integer multipliers, splits by `uns`) for the standard checker viprchk (Cheung, Gleixner,
  Steffy; built here with GMP, see tools/q4/EXTERNAL-TOOLS.md). Measured: 20,000 nodes in 100 s on 10 threads and
  **no leaf closed**; the root LP is 8.36 against 11, and VIPR cannot use the board's symmetry (HiGHS found 5
  generators and needed them, with conflicts and cuts, for its 552 nodes). Each leaf also needs about 6,000 terms.
  Parked: a certificate needs certified symmetry breaking (e.g. VeriPB) or a case split proved outside the log.

- **nodelp v8, closing margin** (`search/frame14/nodelp_v8.cpp`, same version, new option): env `NODELP_MARGIN`
  (default 1e-6, unchanged behaviour) sets how far below the need the LP bound must be before a node is called closed.
  Why: at floor 669, chk14node v2 rejected 2 of 8,486 profile certificates (LP 54.99994, exact 55.00004 after rounding
  to the certificate grid). Checks: with 0.001 both close (54.22, 52.69) and verify; without the variable the source
  path is the old one. Gain: no false "closed" near the boundary when used; loss: none measured (1.4 s for the two).
- **chk14node v2 moved to its own file** `chk14node_v2.cpp`; `chk14node.cpp` is v1 again (the older anchors pin its
  hash). **chk_result_v2.py** (`tools/anchors/`, v1 kept unchanged for the same reason): `exe=` picks the checker
  binary, and `.gz` certificate files are decompressed first. Check: all old anchors pass again (floor669-cap54,
  floor670, probeC-depth3, probeC-store, q4-k11).
- **First full use of coolman-377's shape-profile casework at our own floor 669** (area 49, a = 2..9; LP is
  michaelreaton's method): 8,486 of 8,647 profiles closed and verified; certificates/b49_profiles_669.

- **nodelp v8** (`search/frame14/nodelp_v8.cpp`, v7 kept) and **chk14node v2** (`chk14node.cpp`; v1 kept as
  `chk14node_v1.cpp`): optional `COUNTS n c1..cn` after a NODE pins the shape counts, for **coolman-377's shape-profile
  casework** (one LP per profile; the LP is michaelreaton's charge-certificate method in our node version). nodelp:
  bounds x_i = c_i; the certificate gets a COUNTS line. chk14node: accepts COUNTS only if they fit the case (sum K, area
  window, area-cap window); a count below the fixed count closes by structure; the shape-count part is the exact value
  at c. Checks: v8 without COUNTS gives v7's results (8 whole cases, same statuses, values, rounds, columns; same
  certificates up to thread order); chk14node v2 reproduces v1 line for line on 384 certificates (probeC_d3/b49_1);
  four tampers rejected (other profile's counts, counts removed, counts that do not fit, one multiplier). First use:
  certificates/b49_profiles_677/. **mkcounts.py v1** (`tools/profiles/`): every profile of a case (pruned by the area
  window). Gain: area 49 a = 2..9 at floor 677 in 8 s (261 of 323 profiles closed); loss: none measured.
- **q4cover3 v3** (`tools/q4/q4cover3.cpp`, v2 q4cover.cpp kept; orbits from **q4anchor.py v1**): the cuts of
  SEARCH-METHOD.md for the order-4 board. Case split by a = number of area-30 rectangles (one orbit of 48; every other
  maximal rectangle has area at most 24, so the waste budget is 30a + 24(K - a) - 240); a typed gain bound (the top
  area-30 gains and the top other gains, counted per slot type); anchor by orbit under the full group (5,760): the
  area-30 representative for a >= 1, the three area-24 orbits for a = 0; sibling bans; tasks after one more level;
  below-normal priority, live cores file; built with -march=native. Checks: 9 rectangles: no cover in every case,
  23 s, 172 thousand nodes (v2: 431 thousand, 20 s); 11 rectangles: case a = 6 finds a cover in 4 s, VALID by
  q4verify.py. Gain: the 10-rectangle search finishes (2,004 s, 11 cores, about 10^8.7 nodes); v2 had finished 0 of
  41 root branches after 19 min. Node rate about 3.8x v2 (march=native and the typed bound). Loss: none measured.
- **q4ilp.py v1** (`tools/q4/`): independent cross-check, the plain covering integer program solved by HiGHS
  (scipy.optimize.milp), no case split, no symmetry, no cuts of ours. Result: optimum 11, gap 0, 101 s; agrees with
  q4cover3. **q4anchor_check.py v1**: the check of anchor q4-k11 (rebuilds the board, checks both 11-covers and both
  verdicts, re-runs no search); an edited verdict fails it. (q4ilp_cases.py, a per-case variant, was dropped: HiGHS did
  not find a known 11-cover in 5 min with the case constraints.)

- **Anchors v1** (`tools/anchors/anchor.py`, method in 09-anchors.md): a finished result is saved with the hashes of its
  files and tools, its claim, its parents and a check command that re-verifies it from its certificates; `check` must
  give the recorded result line. Five anchors made (floor669-cap54, floor670, probeC-depth1-2, probeC-depth3,
  probeC-store). Checks: Probe C depths 1-2 re-validated from saved files reproduce the original table (29/47/36/47
  nodes, 279/376/315/382 certificates); one edited multiplier in floor670 makes the check fail (hash differs; closed 2,
  not verified 1). **validate_probeC.py v1** and **check_store.py v1** are the check commands.
- **probeC_v2.py** (`tools/probeC/`, v1 kept) with a **shortcut store** (`tools/probeC/store/`: lpkey.py, store.py):
  node LP v7; engine exports kept and reused; node LP results kept by a canonical LP key (case, fixed shape counts, and
  the multiset of (shapes through v, bare count of v) over points and over lines: equal keys give the same LP). A stored
  closure is reused by writing the new node's id and fixed rectangles into the certificate; chk14node re-checks it
  exactly, and a reuse that fails is just solved. Checks: replay of a depth-2 sample (b49_1, 384 node LPs) gives the
  identical result (380 verified, 46/48 nodes closed, same open nodes) in 29 s instead of 560 s (19×), 239 closures from
  the store, 0 failed; tampered reused certificates (case window, payments zeroed, λ split) are rejected. Store seeded
  from the verified Probe C depth-1/2 results (874 LPs; keys repeat across the two branches). Loss: none measured; the
  store grows about 3 KB per closed LP. Stored open results are never a claim (off by default).
- **q4cover**: the 10-rectangle run was suspended to free cores for Probe C, then stopped (the user): 19 min on 10 cores,
  75 million nodes, 0 of 41 root branches finished, no cover found. Undecided.
- **nodelp v7** (`search/frame14/nodelp_v7.cpp`): bitwise pricing filter. Shape counts packed into 5-bit fields
  (4 bits + guard bit, 12 per 64-bit word) with a support mask; the test "tag fits in profile" is one AND plus a
  subtract-and-mask per word instead of up to 33 comparisons. Probe C benchmark (b49_1, 7 nodes, 4 threads): pricing
  117.2 → 43.0 s (2.7×), total 401.9 → 307.7 s; same status, value, rounds, columns; certificates byte-identical;
  chk14node 6/6. Loss: 32 bytes per profile. Details: bench/probeC-depth2/v7/.
- **q4cover v2** (`tools/q4/q4cover.cpp`): root symmetry. The first branch is one rectangle per orbit of the 24
  symmetries fixing zero 0 (41 instead of 543); branch k bans the orbits of branches 1..k−1. Fixed: the depth line
  printed nothing (loop started at depth 0). 9 rectangles: no cover in 20 s (v1: 120 s), same answer.
- **q4board.py, q4verify.py, q4sym.py v1** (`tools/q4/`): the order-4 board (240 zeros, 6,294 maximal rectangles), an
  independent cover checker with its own GF(4), and the symmetry group (5,760) with the known 11-cover.

## 2026-12-11

- **q4cover v1**: exact cover search for the order-4 board (C++, threads, cores file). 9 rectangles: no cover, 120 s.
- **nodelp v6**: a running node re-reads the cores file every pricing round (v5 fixed its threads at the start).
- **chk14 v2**: the base is read as an exact fraction (v1 rounded it to 1e-9 and wrongly rejected tight certificates).
- **verify14 v3** (after motoki317's review): the engine must be `cpp` or `py`; any rejection exits 1.
- **cert14 v4**: `--c2` and `--a` for the split by the number of largest rectangles.
- **full_minbare v11**: mode `export` (Probe C dive nodes with Knuth weights).
- **probeC.py v1**: engine export → node LP → chk14node.
- **check_lean.py v1**: judge-like Lean check with wall time and peak memory.

## 2026-12-10

- **nodelp v5**: small seeded master with penalised slacks, column cap per class, certificates (`OUT.certs`) for
  chk14node; floor tests (`XMAX`). **chk14node v1**: exact checker of node certificates.
- **nodelp v1–v4**: first node LP; v2 classes of interchangeable points and lines; v3 the "ones" row; v4 per-phase timers.
- **full_minbare v10**: faster second pass of the lag bound (counting sort), on by default. **v9**: `nocrossb`.
  **v8**: floor slack histograms. **v7**: symmetry maps checked as bijections; fix of the state restore after bans.
- **emit_cert v2**: Lean checks split into chunks to bound memory.

## 2026-12-07 to 2026-12-09

- **full_minbare v2–v6**: 16-bit zero lists, area floor, warm-started lag bound (v3), one thread-local lookup (v4),
  rectangle masks and weights by (point, line) (v5).
- **cone_minbare2 v2–v10**: threads sharing heavy branches (v2) through the faster lag bound "lagfast" (v10).
