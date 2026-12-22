# Index: every folder and file in this repository

Updated 2026-12-22. Start with [README.md](README.md) (what this is) and [02-status.md](02-status.md) (where every case
stands, and the work in progress). Tool versions and hashes: [VERSIONS.md](VERSIONS.md); what changed in each tool:
[CHANGELOG.md](CHANGELOG.md); how to re-check any result without re-running it: [09-anchors.md](09-anchors.md).

## Top level

| File | What it is |
|---|---|
| [10-plan-15.md](10-plan-15.md) | plan for no 15-cover (refuting L-meta-10025): sizing (10^10.4 profiles at floor 657), phases P0-P6, risks, first steps |
| [11-work-packets.md](11-work-packets.md) | how work is shared out to the fleet: packets (about 1 h on 8 cores), claims by issue with a 24 h lease, results by pull request, verified by a second party, ledger per case; tools to build; pilot on area 54 at floor 679 |
| [README.md](README.md) | front page: the problem, where things are, credit, licence |
| INDEX.md | this file |
| [02-status.md](02-status.md) | every case: closed or open, by what method, checked how, who established and who validated it; what is in Lean; the work in progress |
| [06-open-tasks.md](06-open-tasks.md) | the work split (search and LP pieces anyone can take; nothing is claimed; was 05-split-proposal.md) and everything else that is still open: Lean, tool ports, reviews, write-up, repository |
| [06-open-tasks-done.md](06-open-tasks-done.md) | finished open-task items, word for word with their history (moved 2026-12-12) |
| [CUTS.md](CUTS.md) | **every cut tried on the profile route**: what works, what does not, what is untried, with origin and evidence |
| [BENCH.md](BENCH.md) | **benchmarks**: the fixed suites per tool (same files, same conditions) and their results, so speed claims compare like with like |
| [SEARCH-METHOD.md](SEARCH-METHOD.md) | **how we search**: the checklist before any run, the pruning ladder (what to apply first, measured), when not to search, every mistake with the rule it gave, the pipeline diagram (was 03-pipeline.md) and the measured effects of each method (was 04-priority-list.md) |
| [09-anchors.md](09-anchors.md) | **anchors (save states)**: every finished result saved with hashes and a check command that re-verifies it from its certificates, so nothing is re-run to be checked |
| [VERSIONS.md](VERSIONS.md) | every tool: version in use, source hash, where the older version is kept; role, usage, sanity check, known gaps, build lines (was 08-tools.md) |
| [CHANGELOG.md](CHANGELOG.md) | what changed in each tool version, how it was checked, gain and loss |
| [CONTRIBUTING.md](CONTRIBUTING.md) | how to contribute (pull requests, contrib/&lt;handle&gt;/, WIP marks) and the instructions for teams and their agents: C++, threads, the live core switch, Lean memory, tool versions (was 07-instructions.md) |
| [LICENSE](LICENSE), [NOTICE.md](NOTICE.md) | Apache-2.0, and its exceptions (tools adapted from michaelreaton's toolkit, the paper, upstream Lean files) |
| [explainer.html](explainer.html) | explainer for people new to the problem (self-contained; download and open) |
| update.sh | rebuilds the paper and the explainer and commits (`sh update.sh "what changed"`, then `git push`) |

## Results

| Folder | Contents |
|---|---|
| [certificates/](certificates/) | every certificate we produced, with inputs and results; [certificates/README.md](certificates/README.md) says which checker verifies each folder |
| &nbsp;&nbsp;whole_case/ | area 48 (floor 663; total area ≥ 662, used by Lean; no floor at all) and area 49 with one 7 × 7 |
| &nbsp;&nbsp;floor668/, floor668_whole/ | the floor 669 (no 14-cover with total area ≤ 668), caps 48 / 49 / 50 / 54 (node format) and 48 / 49 / 50 (whole-case format) |
| &nbsp;&nbsp;floor669_cap49/ | area 49, a = 10 .. 14, closed at floor 669 |
| &nbsp;&nbsp;floor669_cap50/ | area 50 at floor 669: results of the halted run (nothing closed, so no certificates) |
| &nbsp;&nbsp;floor669_cap54/ | area 54 at total area exactly 669: closed, 54.807547 < 55 (anchor floor669-cap54) |
| &nbsp;&nbsp;floor670/ | floor 670 reproduced: areas 48, 49, 50 at total area exactly 669 closed (anchor floor670) |
| &nbsp;&nbsp;floor676_cap50/ | area 50, a = 1-4, at total area ≥ 676: still open, 2-25 times faster than at 669 |
| &nbsp;&nbsp;probeB/ | Probe B: area 49, a = 2, floor 663, node samples and certificates |
| &nbsp;&nbsp;probeC/ | Probe C depths 1 and 2 (area 49, a = 2 .. 9, floor 669): exports, node files, results, certificates (anchor probeC-depth1-2) |
| &nbsp;&nbsp;probeC_d3/ | Probe C depth 3 (2026-12-12): every sampled node closed, 768 node LPs verified (anchor probeC-depth3) |
| &nbsp;&nbsp;xmin_tests/ | an area-48 node-LP test at xmin 63 |
| [anchors/](anchors/) | one folder per anchor with its `manifest.json` (claim, file and tool hashes, parents, check command, recorded result); `probeC-store/` also holds the shortcut store snapshot `lp_store.jsonl.gz` |
| [bench/probeC-depth2/](bench/probeC-depth2/) | 14 depth-2 Probe C nodes (instant, mid, slow tail, open) with commands and a verified rerun; `v7/`: node LP v7 against v6 (pricing 2.7× faster, same answers) |
| [contrib/](contrib/) | contributions by others, each in its own folder: `coolman-377/area-floor-673/`, `area-floor-675/`, `area-floor-676/` (README, checksums, replay) |

## Results folders

One line per folder of [results/](results/); each has its own README.

**Area 50 (largest rectangle)**

| Folder | What |
|---|---|
| [area50_679](results/area50_679/) | the first full profile run at floor 679 |
| [area50_v18](results/area50_v18/) | every profile tried with nodelp v18: 5,126 open at floor 685 |
| [area50_even](results/area50_even/) | even-cell rerun: 518 more closed |
| [area50_even2122](results/area50_even2122/) | even-cell rerun at 21 / 22: 62 more closed |
| [area50_h456_1218](results/area50_h456_1218/) | row in D, H4, H5, H6: 1 more closed |
| [area50_open_profiles_1218](results/area50_open_profiles_1218/) | **the open profiles with their shapes, as CSV** (2,511; drop W = 687 for the current 1,801) |
| [area50_c56b_check_1218](results/area50_c56b_check_1218/) | what a proposal by TheLarkInn would close |
| [area50_88b8_1219](results/area50_88b8_1219/) | **current state: 1,801 open**, after TheLarkInn's hub lemma |
| [v18_shape_pair_1213](results/v18_shape_pair_1213/) | tests of the ones row per shape pair |

**Audit of the exact-686 exclusion (floor 687)**

| Folder | What |
|---|---|
| [audit686_l1_1221](results/audit686_l1_1221/) | replay of coolman-377's 57 stages |
| [audit686_l2_1221](results/audit686_l2_1221/) | part 1: census, last substitutions, lift stocks |
| [audit686_l2_completeness_1221](results/audit686_l2_completeness_1221/) | part 2: completeness at weights 26 and 28 |
| [audit686_l2_smallwidth_1221](results/audit686_l2_smallwidth_1221/) | part 3: smaller widths |
| [audit686_l2_rankweights_1221](results/audit686_l2_rankweights_1221/) | part 4: binary rank bounds by direct search |
| [audit686_l2_ternary_1221](results/audit686_l2_ternary_1221/) | part 5: ternary rank bound |
| [audit686_l2_grouping_1222](results/audit686_l2_grouping_1222/) | part 6: first screen and grouping |
| [area687_rank_1222](results/area687_rank_1222/) | **total area 687: T = 23 and 25 impossible (so T >= 27), and our first screen and grouping, 10,190 histograms left** |
| [audit686_l2_joint_1222](results/audit686_l2_joint_1222/) | part 8d (in progress): Joint stage; 8d-1 SG4T2 local scores, all 25,880 equal |
| [audit686_l2_clique_1222](results/audit686_l2_clique_1222/) | part 8c: the Clique stage, 5,930 to 629, same indices both ways, all certificates equal |
| [audit686_l2_base_1222](results/audit686_l2_base_1222/) | parts 8a, 8b: the Base price stage, 12,159 to 5,930, same indices both ways; local group scores ours, equal key by key |
| [audit686_l2_envelope_1222](results/audit686_l2_envelope_1222/) | part 7: shapes, pair catalog, and a stronger shape envelope for areas 673 to 698 |

**Area 49**

| Folder | What |
|---|---|
| [b49_cap669](results/b49_cap669/) | local count caps: 111 of 161 open profiles closed |
| [b49_cuts669](results/b49_cuts669/) | degree rule and saturated pairs: 33 open |
| [b49_split669](results/b49_split669/) | splitting by placements: does not scale |
| [b49_coolman679](results/b49_coolman679/) | coolman-377's 26 profiles at floor 679 |

**Area 54**

| Folder | What |
|---|---|
| [hub_area54](results/hub_area54/) | the hub's area-54 tree, collected 12-13 |
| [pinpair_manifest](results/pinpair_manifest/) | split into 1,745 pinned-pair classes |
| [pinpair_pilot](results/pinpair_pilot/) | input files of the pilot |
| [shapepair_overlap_1213](results/shapepair_overlap_1213/) | overlaps and pair classes behind the manifest |
| [area54_setup_diag](results/area54_setup_diag/) | where the LP setup time and memory go |
| [v19_bench_1213](results/v19_bench_1213/) | raw log of the v19 benchmark |

**Parallel lines and other sub-tables**

| Folder | What |
|---|---|
| [two_lines_118](results/two_lines_118/) | two lines, profile (1,1,8): no 10-cover |
| [three_lines_k11](results/three_lines_k11/) | three lines need 12 rectangles |
| [three_lines_k12](results/three_lines_k12/) | three lines at 12: seven profiles refuted |
| [cert12](results/cert12/) | four lines need 13: solver certificate with checked LRAT proofs |
| [core303030_1218](results/core303030_1218/) | small cell cores for one code |
| [liz71_check_1218](results/liz71_check_1218/) | lizthegrey's 71 codes against our record |
| [closedrect_check_1216](results/closedrect_check_1216/) | check of tux-00's rectangle counts |

**Method tests, symmetry, other orders**

| Folder | What |
|---|---|
| [symmetric_cone](results/symmetric_cone/) | covers with a scaling symmetry (pending, not a claim) |
| [pbtest_1216](results/pbtest_1216/) | counting solver against SAT |
| [boxes_q4test](results/boxes_q4test/) | one certificate for a box of profiles |
| [cuts_options_1212](results/cuts_options_1212/) | three cut options and what each gave |
| [item2_split679](results/item2_split679/) | areas 50 and 54 split into profiles |
| [item2_sample679](results/item2_sample679/) | timing sample for that split |
| [stack12d](results/stack12d/) | layer stack of real covers |
| [genq_frame](results/genq_frame/) | area floors for every order q |
| [q4](results/q4/) | order 4: no 10-cover |
| [q4_frame](results/q4_frame/) | order-4 tests of the general tools |
| [q4_optimal_structure](results/q4_optimal_structure/) | structure of the best order-4 cover |

## Tools

| Folder | Contents |
|---|---|
| [tools/search/](tools/search/) | the search engine `full_minbare.cpp`, the symmetric search `cone_minbare2.cpp`, branch builder `full_branch.py`, room bound tools, `bounds14.txt` (closed cases, read by the engine) |
| [tools/search/frame14/](tools/search/frame14/) | LP and certificate tools: `nodelp.cpp` (v6) and `nodelp_v7.cpp` (bitwise pricing), `chk14node.cpp` (exact node checker), `cert14.py`, `chk14.cpp`, `verify14.py` (whole-case certificates), frame and cap checks, trial tools |
| [tools/probeC/](tools/probeC/) | `probeC_v2.py` (Probe C driver: engine export → node LP v7 → checker, with the shortcut store; v1 `probeC.py` kept), `validate_probeC.py` (re-check a Probe C result from its saved files) |
| &nbsp;&nbsp;tools/probeC/store/ | the shortcut store: `lpkey.py` (canonical node LP key), `store.py` (lookups, certificate reuse), `check_store.py`, `seed_store.py` |
| [tools/anchors/](tools/anchors/) | `anchor.py` (make / check / list anchors), `chk_result.py` (checker helper) |
| [results/q4/](results/q4/) | k(4) = 11: no cover by 10 rectangles (q4cover3, all 11 cases; HiGHS integer program, optimum 11), two checked 11-covers, anchor q4-k11 |
| [certificates/q4_k10_profiles/](certificates/q4_k10_profiles/) | k(4) >= 11 with exact certificates: 15,203 profiles closed and verified (nodelp v10, chk14node v4 board=4), list complete (q4complete.py); anchor q4-k10-profiles |
| [results/q4_frame/](results/q4_frame/) | tests of the any-q tools at q = 4: planted 11-cover, tampers, timing sample |
| [results/area50_679/](results/area50_679/) | area 50 at floor 679, the full profile run: one case per a, certificates (exact check, chk14node v6), live table in its README |
| [results/item2_split679/](results/item2_split679/) | the split of areas 50 and 54 at floor 679 into profiles (node files, case lines) |
| [results/b49_coolman679/](results/b49_coolman679/) | coolman-377's 26 area-49 profiles at floor 679 with local count caps: 11 closed, 15 open |
| [tools/q4/](tools/q4/) | the order-4 board (AG(2,4)): `q4nodes.py` (node files for the profile route), `q4complete.py` (completeness check), `q4board.py`, `q4cover3.cpp` (v3: case split, typed bound, orbit anchor; orbits from `q4anchor.py`), `q4ilp.py` (integer-program cross-check), `q4anchor_check.py`, `q4cover.cpp` (v2, exact cover search with root symmetry), `q4verify.py` (independent checker), `q4sym.py` (symmetry group, the known 11-cover), `q4root.txt` |
| [tools/floor_replay/](tools/floor_replay/) | the audit of coolman-377's exact-686 exclusion: replay helpers; `l2/` = our own programs (GF(2) and GF(3) searches, first screen, grouping, shape envelope, controls) |
| [tools/three_lines/](tools/three_lines/) | parallel-line sub-tables: SAT encoder and runner `tl3sat.cpp`, certificate and record checks |
| [tools/symmetric/](tools/symmetric/) | certified search for covers with a scaling symmetry, its reductions and checkers |
| [tools/profiles/](tools/profiles/), [tools/pinpair/](tools/pinpair/) | shape-profile counts and node files; pinned-pair classes and their manifest |
| [tools/hub54/](tools/hub54/), [tools/closedrect/](tools/closedrect/), [tools/pbtest/](tools/pbtest/) | read-only hub crawl; closed-rectangle count; counting-solver test |
| [tools/highs_build/](tools/highs_build/) | our plain CMake file for building HiGHS 1.11.0 |
| [lean/](lean/) | Lean files with authors in [ATTRIBUTION.md](lean/ATTRIBUTION.md); method in [LEAN-METHOD.md](lean/LEAN-METHOD.md); `check_lean.py` (judge-like check incl. peak memory), `emit_cert.py` (certificate → Lean) |
| &nbsp;&nbsp;lean/desk/ | merged desk proofs: L-meta-10024 (no 13-cover, lvndrpup), L-meta-10027 (an 18-cover, JusLarsen), AffinePlane definitions (LiorDagan) |
| &nbsp;&nbsp;lean/open_pr/ | L-meta-171528 (michaelreaton, PR #222332, open) |
| &nbsp;&nbsp;lean/ours/ | statements (`*_statements.lean`); our proofs are held privately since 2026-12-11, listed with results in `PROOFS-HELD-PRIVATELY.md` |
| build/ | `make_explainer.py`, which builds explainer.html |

## Write-up and posts

| Folder | Contents |
|---|---|
| [paper/](paper/) | `paper.md` (source), `paper.tex` and `paper.pdf` (built by update.sh), `md2tex.py`; `old/paper_v1_two_authors.md` is the earlier draft kept for the record |
| [maths/](maths/) | `frame14-maths-L-meta-10025.md` (the residual frame, score bounds, excess caps), `cover-size-guess.md` (how k(q) may grow with q), `tools/maxarc_rect.py` |
| [maths/literature-check.md](maths/literature-check.md) | literature check (2026-12-12): no published value of k(q) found; two sources not readable |
| [maths/compression-ideas.md](maths/compression-ideas.md) | ideas for shrinking the search at 15 |
| [posts/](posts/) | texts of the megathread post, its comments and the hub proposals; `00-posting-log.md` = what was posted where and when (from post 33 on, the first line of each file) |

## Not in the repository

The 360,905 maximal rectangles and the 15 branch files (about 2 GB) are rebuilt by `tools/search/full_branch.py`.
Search logs of the long engine runs, built executables and deliberately broken test copies are not stored. The live
shortcut store grows during runs; its snapshots are in anchors/probeC-store/.
