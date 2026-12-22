# Version tracker (current version of every tool)

One row per tool: the version in use, the sha16 of its source (first 16 hex digits of SHA-256) and where the older
version is kept. Every change to a tool adds a line to [CHANGELOG.md](CHANGELOG.md) and updates its row here, in the
same commit. Older versions are never overwritten: the old source stays next to the new one, or in git history.
Roles, usage, sanity checks and build lines: the second section below.

Last checked: 2026-12-16.

| Tool | Version in use | Source sha16 | Older version kept as | Status |
|---|---|---|---|---|
| tools/three_lines/tl3sat.cpp (two- and three-line encoder, split + symmetry, LRAT batch runner) | v3 (build tl3sat_v3c.exe 67d70a6d098c615c) | 9196c0867c612ba1 | v2 a38b1d175ac50ace; v1 fa2c25dfcf2b1b27 | in use 2026-12-15/16 (results/three_lines_k12, results/cert12); v2 made results/two_lines_118, v1 results/three_lines_k11 |
| tools/three_lines/tl3sat_v4.cpp (encoder v4b: t = 1 and 4 type profiles, four-line split) | v4b | f3319a7f94cfb4a2 | v4 b49109779305ea5a (planted tests only; not kept) | used 2026-12-15/16 for the 83 four-line cases (results/cert12) |
| tools/three_lines/fl4enum.cpp (four-line case accounting by traces) | v1 | f67256fc5ba3579f | (new) | in use (results/cert12) |
| tools/three_lines/sym4.py (line orders of four parallel lines) | v1 | a90fae99730ae1a4 | (new) | in use |
| tools/three_lines/cert12_record.py (per-case record of the 83 four-line cases) | v2 | dd58a84087e5602f | v1 (record/ in our run folder, not kept) | in use (results/cert12) |
| tools/three_lines/cert12_check.py (replay of results/cert12 for anchors/cert12) | v1 | 49e846877a911fb3 | (new) | in use |
| tools/three_lines/check_children.py (our tables vs lizthegrey's four children) | v1 | 66edf614e27def9b | (new) | in use (results/cert12) |
| tools/three_lines/liz71_compare.py (lizthegrey's 71 codes of 4c19f9757d9a vs our K = 12 record) | v1 | 85214d5e94a850a6 | (new) | in use (results/liz71_check_1218) |
| tools/three_lines/lratcore.cpp (used original clauses of a text LRAT proof) | v1 | 4ad70567bdc8186f | (new) | in use (results/core303030_1218) |
| tools/three_lines/coremap.py (cnf7 used clauses -> cells; reduced CNF) | v1 | bb9bc213bc7ceacc | (new) | in use (results/core303030_1218) |
| tools/three_lines/mincore.py (shrink a cell core, LRAT-check the result) | v1 | 609553824696013e | (new) | in use (results/core303030_1218) |
| tools/three_lines/needcells.py (cells in every core: single removals, SAT models checked) | v1 | 755b61ab8c103c1a | (new) | in use (results/core303030_1218) |
| tools/three_lines/blockdrop.py (rows/columns in every core: block removals, SAT models checked) | v1 | 1cbbbfc667faf7a2 | (new) | in use (results/core303030_1218) |
| tools/three_lines/lizenc/ (validation + runner for lizthegrey's cnf7.py): validate_group.py, validate_leaders.py, planted_test.py, cover_check.py, run_piece.sh | v1 | f563935e5236baba, c3bc63c5c917a9ea, f48fe989e2f43b5c, d39147dfa5d8287d, 2f2502e8ada13cc2 | (new) | in use (results/cert12/lizenc) |
| tools/closedrect/ (closed-rectangle count; rectangle-list check): closedcount.cpp, witness_check.py | v1 | 84f7a4f7454fd1cf, e3e1b37ff4164386 | (new) | check only (results/closedrect_check_1216) |
| tools/pbtest/ (OPB encoder + checks for the counting-solver test): pbenc.py, checkpb.py, valbatch.py, runone.py | pbenc v2 (others v1) | 92d474f56a610590, bf758efba831249f, ac568cb012362a6b, 76dd7b96acac33d3 | pbenc v1 785229f2ed0b3e56 (pbenc_v1.py) | test only (results/pbtest_1216) |
| tools/three_lines/verify_split.py (checks a v3 split result: exhaustive pieces, verdicts, CNF regeneration) | v1 | af6de17757402b88 | (new) | in use 2026-12-15 (results/three_lines_k12) |
| results/genq_frame/floor_q.py (frame floor, any q) | v1 | 582418126d3f2872 | (new) | in use 2026-12-14 |
| results/genq_frame/pattern.py, hull.py (floor pattern tests) | v1 | 3464f7c1e3a5b969, f62de39d30c17bab | (new) | in use 2026-12-14 |
| runs/area50_679/publish.py (area-50 publisher) | v4 | 3b0eaae66f289a88 | runs/area50_679/publish_v1.py, _v2, _v3 | in use (run halted 12-13 00:47) |
| runs/area50_679/update_open.py (open-profile folder for the engine) | v2 | b6bb1a250f74dd7e | runs/area50_679/update_open_v1.py | in use |
| tools/symmetric/symv2.cpp (symmetric-cover builder) | v1d | 9518b8508199bc3e | runs/symsearch/v2/symv2_v1a_splitonly.cpp, _v1b_budget, _v1c_boundfirst; symcnf_v1.cpp (old encoder) | in use |
| tools/symmetric/symcheck.cpp (independent checker for symv2) | v1d | 7dd7bcb9df372ffe | runs/symsearch/v2/symcheck_v1a_splitonly.cpp, _v1b_budget | in use |
| tools/symmetric/symrun.py (orchestrator) | v1 | 1acb369fc3922dc8 | runs/symsearch/v2/symrun_v1b.py | in use |
| tools/symmetric/lratrenum.cpp | v1 | 42cf110a04ce6dd4 | - | in use |
| tools/symmetric/leanchk/Main.lean (Lean LRAT check) | v1 | afd4fe0235481c3c | - | in use |
| tools/symmetric/check_run.py (anchor re-check of a run) | v1 | 1fd46231117aab1a | - | in use |
| tools/symmetric/pe_stack.py | v1 | 227a132615d5e20f | - | used once (cadical_stack1g.exe) |
| search/full_minbare.cpp (main search engine) | v11 | 8e0bfa1c1e4fdab7 | full_minbare_v9/v10 (local), git history | in use; open defect: rare crash with bounds= and threads |
| search/cone_minbare2.cpp (cone search) | v10 "lagfast" | 9a6332bbdabfbf54 | cone_minbare.cpp (v1) | parked (cone 14 done) |
| search/frame14/nodelp.cpp (node and whole-case LP) | v6 | 59a30ab17c43e401 | nodelp_v5.cpp (local) | in use |
| search/frame14/nodelp_v7.cpp (node LP, bitwise pricing) | v7 | b83ff841f54cffb0 | nodelp.cpp = v6 | in use (Probe C depth 3) |
| search/frame14/nodelp_v8.cpp (node LP + pinned shape counts, for coolman-377's profile casework) | v8 (+ margin option) | 54f37b98aab04b78 | nodelp_v7.cpp; v8 before the margin option 79e37e4412de0843 (git history) | in use (area 49 profiles) |
| tools/q4/q4vipr.cpp (VIPR proof log for q = 4) | v2 (case fixings) | 1f12a61a2fda3228 | v1 (git history) | parked (plain branch and bound does not close) |
| tools/profiles/mkcounts.py (profiles of a case) | v1 | 31a6ee835f5dc952 | - | in use |
| search/frame14/nodelp_v9.cpp (node LP, any order q via BOARD q) | v9 | a4d2634f1a928bd5 | nodelp_v8.cpp | replaced by v10 for pinned counts |
| search/frame14/nodelp_v10.cpp (node LP, any q, local count caps under COUNTS) | v10 | 96c44515618650f5 | nodelp_v9.cpp | in use (q = 4 route) |
| search/frame14/chk14node_v3.cpp (exact node checker, any q via board=q) | v3 | 6f16fd4d9950b375 | chk14node_v2.cpp | replaced by v4 for pinned counts |
| search/frame14/chk14node_v4.cpp (exact node checker, any q, local count caps under COUNTS) | v4 | d58f9d4495a03092 | chk14node_v3.cpp | in use (q = 4 route) |
| tools/profiles/mkcases.py (case files by the checker's shape rule) | v1 | c8a4b6184061ed9c | - | in use |
| tools/profiles/boxdrive.py (boxes of profiles, nodelp v16) | v1 | 4a4e16d39e0af2cd | - | tested on q = 4 (results/boxes_q4test) |
| tools/profiles/to_boxes.py, tamper_box.py (box tests) | v1 | 33ccee1cad31e306, 8980e363fb48124f | - | test helpers |
| tools/profiles/count_profiles.py (profile counts for sizing) | v1 | 6e0cfafe02fe0a7e | - | in use (10-plan-15.md) |
| search/frame14/nodelp_v11.cpp (node LP + degree rule + pair rows, all-shapes saturation) | v11 | b0dd19baed2e5104 | nodelp_v10.cpp | replaced by v12 |
| search/frame14/nodelp_v12.cpp (node LP + degree rule + pair rows, saturation per third shape, symmetry) | v12 | 5ccd8de9ac3b6694 | nodelp_v11.cpp | in use (area-49 profiles) |
| search/frame14/chk14node_v5.cpp (exact checker + degree rule + PAIRS, all-shapes saturation) | v5 | 8e0417e6540c7130 | chk14node_v4.cpp | replaced by v6 |
| search/frame14/nodelp_v16.cpp (v12 + boxes: CRANGE nodes, McCormick pair rows PAIRSB) | v16 | db6c60991c19a12b | nodelp_v12.cpp | tested, sound; slower than single profiles (results/boxes_q4test) |
| search/frame14/nodelp_v18.cpp (v17 + ones row per shape pair, ONES2) | v18 | ce2c551502cd0f05 | nodelp_v17.cpp | tested 2026-12-13 (real covers, coolman-377's 26, the 33; results/v18_shape_pair_1213): sound, closes 1 of the 33 |
| search/frame14/nodelp_v19.cpp (v18 with on-demand score table and compact profiles; setup only) | v19 | 9f77c187c3573ab5 (exe a669db6b545c4bf1) | nodelp_v18.cpp | in use (pinned-pair pilot, 2026-12-14); same results and certificates as v18 (BENCH.md N3, N4) |
| search/frame14/nodelp_v20.cpp (MCELL: marked cell of multiplicity >= 4, relaxation) | v20 | 98e967a1c869e059 (exe d601bfa52e97dd44) | nodelp_v19.cpp | test only (2026-12-14); premise 8585aff928e8 |
| search/frame14/nodelp_v21.cpp (EVENMIN row; MCELL link) | v21 | e11bbbd503622c7b (exe 689d9e5bbce8a833) | nodelp_v20.cpp | test only (2026-12-14); premise 8585aff928e8 |
| search/frame14/chk14node_v11.cpp (checks MCELL) | v11 | 43645c0cb204c337 (exe 6376d4b1d7f3aa56) | chk14node_v10.cpp | test only (2026-12-14) |
| search/frame14/chk14node_v12.cpp (checks EVENMIN, k <= 20 for K = 14; LINK) | v12 | 6e7e1b77b2bce349 (exe 59511d05fbbddf46) | chk14node_v11.cpp | used for results/area50_even (2026-12-14); replaced by v13 for EVENMIN 21/22 |
| search/frame14/chk14node_v13.cpp (EVENMIN k <= 21, or 22 when the certified total area is even; premise 873472d9c326) | v13 | 6e0facf4021b1ffd (exe 124b38504a22a459) | chk14node_v12.cpp | in use 2026-12-15 (results/area50_even2122) |
| search/frame14/nodelp_v22.cpp (H456 row: the 873472d9c326 inequality, needs COUNTS) | v22 | 3a2420a2ff80397b (exe aed82f122536d1c4) | nodelp_v21.cpp | test build, in use 2026-12-18 (area-50 H456 run); premise 873472d9c326 |
| search/frame14/chk14node_v14.cpp (checks HROW; exact W required; premise 873472d9c326) | v14 | 8d2995b6d38c9367 (exe a0a9d84147761ba6) | chk14node_v13.cpp | test build, in use 2026-12-18 (area-50 H456 run) |
| search/frame14/nodelp_v17.cpp (v16 + env NODELP_MIP: integrality test on an open node's final columns) | v17 | d8b537cc028c4c8e | nodelp_v16.cpp | diagnostic; default = v16 |
| search/frame14/chk14node_v6.cpp (exact checker + degree rule + PAIRS per third shape, own automorphism group) | v6 | f5a8d3b6fcb2893a | chk14node_v5.cpp | in use |
| search/frame14/chk14node_v10.cpp (v9 + ONES2: exact best split of the ones into capped pairs) | v10 | 726822dd4eaaa8e4 | chk14node_v9.cpp | tested 2026-12-13: v6 verdicts on old certificates, tampers refused (results/v18_shape_pair_1213) |
| search/frame14/chk14node_v9.cpp (v6 + boxes: CRANGE / PAIRSB, exact DP over the box) | v9 | 5e2c6612210d2e67 | chk14node_v6.cpp | tested: same verdicts as v6 on all 32 bundle files; box tampers refused |
| search/frame14/old/nodelp_v15.cpp (triple rows) | v15 | - | v12 | tried, no gain (12-12) |
| search/frame14/old/nodelp_v14.cpp, old/chk14node_v8.cpp (cross-shore pair rows) | v14 / v8 | - | v12 / v6 | tried, no gain (12-12) |
| search/frame14/old/nodelp_v13.cpp, old/chk14node_v7.cpp (degree-4 saturated pairs) | v13 / v7 | - | v12 / v6 | tried, no gain (12-12) |
| tools/q4/q4complete.py (completeness of the q = 4 profile list) | v1 | 3c1ee0cd26b614d0 | - | in use |
| tools/q4/q4nodes.py (q = 4 node files: profiles and planted covers) | v1 | 92bf33c1246fb371 | - | in use |
| search/frame14/chk14node_v2.cpp (exact node checker, pinned counts) | v2 | 9fc15501e1a699f7 | chk14node.cpp = v1 (a8b0065d07d43463, pinned by older anchors) | in use |
| tools/anchors/chk_result_v2.py (anchor helper: exe=, .gz) | v2 | see anchors/b49-profiles-669 | chk_result.py = v1 (pinned by older anchors) | in use |
| search/frame14/chk14.cpp (exact whole-case checker) | v2 | 531d84b5937bd5c5 | git history (v1) | in use |
| search/frame14/cert14.py (whole-case certificates) | v4 | 0abffff4b99e5c9e | git history | in use |
| search/frame14/verify14.py | v3 | 98d85bce0a898421 | git history | in use |
| tools/probeC/probeC_v2.py (Probe C driver, node LP v7, shortcut store) | v2 | b9f7f26130174312 | probeC.py (v1, 7c7ab9711f2b0754) | in use (depth 3 running) |
| tools/probeC/store/store.py, lpkey.py (shortcut store, canonical LP key) | v1 | 42e776a3ed79eaea, 69d4a5560baaee5e | - | in use; data in a local folder (not in the bundle) |
| lean/check_lean.py (judge-like Lean check) | v1 | 22c40fb1458870f2 | - | in use |
| lean/emit_cert.py (certificate to Lean) | v2 | 17fbad5ee30b998b | git history | in use |
| tools/q4/q4cover3.cpp (order-4 cover search with case split, typed bound, orbit anchor) | v3 | 901d07b10698fa42 | q4cover.cpp (v2) | in use; 10 rectangles: no cover in all 11 cases (2026-12-12), agreed by q4ilp.py |
| tools/q4/q4anchor.py (orbits by area under the full group), q4ilp.py (integer-program cross-check), q4anchor_check.py (anchor check) | v1 | ae7536d982e0f22a, 86e0a1575189e3bb, 705e65d799388f73 | - | in use |
| tools/q4/q4cover.cpp (exact cover search, order-4 board) | v2 (root symmetry) | 548e5a79f7262295 | v1 sha16 e9c9256f97667d40 (local q4cover_v1.cpp) | replaced by q4cover3 (v3) |
| tools/q4/q4board.py, q4verify.py, q4sym.py | v1 | d96bff4a49263b51, 30cf8696e9a4bb1e, 96bc0818fe85ca78 | - | in use |
| tools/pinpair/mkpairs.py, chkpairs.py (pinned-pair node files and their independent exhaustiveness check) | v1 | 76108dc35a38be7e, efc3502e6dc97c12 | - | in use (2026-12-13) |
| tools/pinpair/mkmanifest.py, chkpairs2.py (the 1,745-class pinned-pair manifest and its independent check for areas 50 / 49) | v1 | fb0d2c229a2c992f, f6b363eaa20aeb23 | - | in use (2026-12-14) |
| tools/floor_replay/l2/reg16.py (686 audit: stronger envelope on the regression cases) | v1 | c202f59d27d4f770 | (new) | in use (results/audit686_l2_envelope_1222) |
| tools/floor_replay/l2/ geometric inputs (686 audit level 2 part 7, own code): rects.cpp, envelope.cpp, cmp_rects.py, check_envelope.py, find_env.py, cmp_env.py | v1 | d296fd95d515dc2e, abca785083983c5b, 096d59b56a918f46, c0528aa3d02055d2, bae1fa685bcf1906, ff032c6e72cef794 | (new) | in use (results/audit686_l2_envelope_1222) |
| tools/floor_replay/l2/ first screen + grouping (686 audit level 2 part 6, own code): extract_inputs.py, domain.cpp, domain.py, cmp_domain.py, screen_params.py, screen.cpp, check_math.py, group_prep.py, grouping.cpp, control_group.py, run_group.py, cmp_full.py | v1 | 9bafea25d3817d18, ce52222730a93613, 6c7789d7c27b470b, e389043917a15e5b, 4bd2063e095602c3, 39eb491857e8f171, 219071639f49d728, 12b9bf49166e694a, f395b05b6f370de2, 27a2a1b7ab16c3e8, 7c935825317fa79b, 13a1ded57f2bf29a | (new) | domain.cpp, screen.cpp superseded by v2 (area-687 row, same output at 86); the other files in use (results/audit686_l2_grouping_1222) |
| tools/floor_replay/l2/screen_counts.py (686 audit: first-screen rank counts) | v1 | 900809cf69dd37a0 | (new) | in use (results/audit686_l2_ternary_1221) |
| tools/floor_replay/l2/ ternary (686 audit level 2 part 5, own code): complete3.cpp, control3.py, nbcompare.sh, runjobs3.ps1 | v1 | 044530ea924af950, ddc69447bd174feb, 342cec9c8df69490, 74898a6ede03a7fc | (new) | in use (results/audit686_l2_ternary_1221) |
| tools/floor_replay/l2/ Joint stage geometry tables (686 audit level 2 part 8d-2, own code): geo8d.cpp | v1 | ce6947c404f2d3e3 | (new) | in use (results/audit686_l2_joint_1222) |
| tools/floor_replay/l2/ Joint stage, SG4T2 local scores (686 audit level 2 part 8d-1, own code): local8d.py, chosen8d.py, extract_y2.py, cmp8d.py | v1 | 07edf2e19f467591, 779b46db487ae6f9, 1edae154446dca0c, e982125da72000d8 | (new) | in use (results/audit686_l2_joint_1222) |
| tools/floor_replay/l2/ Clique stage (686 audit level 2 part 8c, own code): clique8c.py, clique8c_merge.py | v1 | 46a40d99632c0d84, 6989daadd69ede12 | (new) | in use (results/audit686_l2_clique_1222) |
| tools/floor_replay/l2/ Base price stage (686 audit level 2 parts 8a, 8b, own code): base8a.py v2 (union check, OURS option), extract_y.py, local8b.py, dp8b.cpp, cmp8b.py | v2 / v1 / v1 / v1 / v1 | 56b9047e9808b0c6, f52d35613ffc6286, daa02038d87a7a46, 6fa387ce42217f6a, 066ff30165caba5e | base8a.py v1 3a953a6adcde6aac | in use (results/audit686_l2_base_1222) |
| tools/floor_replay/l2/ area 687 (own code): domain.cpp and screen.cpp with the excess as compile define EXC (default 86 = part 6 output, byte-identical), inputs687.py, indep_check.py (separate check of rank-14 matrices from the definition), analyze_weights.py v2 (job file argument; same output on weights.jobs) | v2 / v2 / v1 / v1 / v2 | 4e36427b939ce137, d3592f704a8cdfcc, aeed29c284df0473, 52f30159593e253c, 4999c5e6cc1f6504 | domain.cpp, screen.cpp v1 (part 6 row); analyze_weights.py v1 2d11355680bd8c0e | in use (results/area687_rank_1222) |
| tools/floor_replay/l2/complete.cpp v3 (listall, layout sizes) + factor13.py | v3 / v1 | f0c8c042a6579c10, 27176d08d69b4f3b | complete.cpp v2 f47bccf5e565c3e2 | in use (results/audit686_l2_rankweights_1221) |
| tools/floor_replay/l2/complete.cpp (v2: T=d leaf fix, orbits2, RK control cap) + control.py | v2 / v1 | f47bccf5e565c3e2, 5e19f687907ff149 | complete.cpp v1 bcf09a3acb052dcf | complete.cpp superseded by v3 (f0c8c042a6579c10); the other files in use (results/audit686_l2_smallwidth_1221) |
| tools/floor_replay/l2/ completeness (686 audit level 2 part 2, own code): complete.cpp, analyze.py, map_members.py, their_layouts.py, runjobs.ps1 | v1 | bcf09a3acb052dcf, fa99bd689823af8c, e7d0d21ba5f1801a, d01cb78ab47f3958, 2a532592110b6bc0 | (new) | complete.cpp superseded by v3 (f0c8c042a6579c10); the other files in use (results/audit686_l2_completeness_1221) |
| tools/floor_replay/l2/ (686 audit level 2, own code): census_check.py, eleven_check.py, lift_check.py, factor14.cpp, factor_control.py | v1 | 017d31238cc0ae02, 0fcf0ea7534709ac, b637b213c9a231a2, 1a999f9ad9c60937, 95b1054bc7b7b94d | (new) | in use (results/audit686_l2_1221) |
| tools/floor_replay/ (686 kit replay, level 1): resume.py, binstdout.h, cmp_log.py | v1 | 4728404fd7eb76e5, 8bd2a27fa2df49dd, be0a7d44849f3a11 | (new) | in use (results/audit686_l1_1221) |
| tools/hub54/factcheck.py (exact check of the fleet's posted facts on the area-54 task) | v1 | 7562aa352f6de8fe | - | in use (2026-12-13) |
| tools/hub54/crawl.py, patrol.py, summarise.py (read-only crawl, patrol and summary of the hub's area-54 tree) | v1 | 5fac1b381a21b824, b5294ac09f51c825, 86689a472128a9d1 | - | in use (2026-12-13) |
| tools/anchors/anchor.py (anchors: make, check, list) | v2 | c96d0b2520d1a6ae | tools/anchors/anchor_v1.py | in use; v2 runs check commands in bash (Git Bash on Windows), never cmd.exe |
| tools/probeC/validate_probeC.py, store/check_store.py (re-check from saved files) | v1 | d71bcca32713d183, 23c228481271b1b2 | - | in use |
| Lean proof files (Floor662, Cut14, Largest48, Shape, ...) | see lean/ours/PROOFS-HELD-PRIVATELY.md | - | private repository | held privately |

## What each tool does, how to run it, how to test it

(Merged in from 08-tools.md on 2026-12-12, word for word except: its sha16 column is dropped, since the table above holds the
current hashes; those in 08-tools.md were from 2026-12-11. Newer tools not listed below (nodelp v8..v12, chk14node v2..v6,
profiles, q = 4 profile tools) run like nodelp / chk14node: `nodelp_vN solve NODEFILE CORESFILE OUT.jsonl [rounds]`,
`chk14node_vN CERTFILE CORESFILE [board=q]`; their headers describe the options.)

sha16 = first 16 hex digits of the SHA-256 of the source file. All heavy tools: C++, threads, live cores file,
below-normal priority (see CONTRIBUTING.md).

| Tool | Role | Modes / usage | Tiny sanity check | Known gaps |
|---|---|---|---|---|
| search/full_minbare.cpp (v11) | the search engine (full board, branches) | run; est / estopen / bench probes (threads=N cores=FILE); bounds=FILE anchor=C; export K INC PROBES SEED DEPTH OUTFILE (Probe C: dive nodes + Knuth weights) | est on closed branch b48_0 with bounds14.txt: mean ~10^3 | **Open defect**: with bounds= and several threads it crashes about 1 run in 20 before printing (heap corruption); rerun a crashed run |
| search/cone_minbare2.cpp (lagfast v10) | the symmetric (cone) search | run, est | - | same TLS pattern as old engine, only if reused |
| search/full_branch.py | builds the 15 branches (anchor, maps, files) | python orchestration only | - | timing to check |
| search/frame14/nodelp.cpp (v6: a running node follows the cores file each pricing round) | node LP and whole-case LP (C++ + HiGHS 1.11 static); the LP is michaelreaton's charge-certificate design; code adapted from michaelreaton's toolkit (rescert.py, certgen.py) | gen / solve NODEFILE CORESFILE OUT [rounds] / check; writes OUT.certs | 4 known cap-49 nodes: 3 closed, 1 open | inner threads only when nodes < cores |
| search/frame14/nodelp_v7.cpp | node LP v7: v6 with bitwise pricing (packed 5-bit counts, SWAR test) | as nodelp | bench/probeC-depth2/v7: same answers, byte-identical certificates | - |
| search/frame14/chk14node.cpp | exact checker of node and whole-case certificates | chk14node CERTFILE CORESFILE | the 3 known closures verify; tampered copies rejected | - |
| search/frame14/chk14.cpp | exact checker of whole-case certificates; v2 (2026-12-11): the base is read as an exact fraction (v1 rounded it down to 1e-9 and wrongly rejected certificates tight to the last digit, e.g. cap48_k14.json) | via verify14.py | v2: the 7 whole-case certificates VALID (cap 48 ×4, floor-668 caps 48/49/50, cap 49 a = 1); 2 tampered copies (base −1e-7, one charge +0.05) REJECTED | reads cores file once |
| search/frame14/price14.cpp | pricing helper for lp14mt | - | - | retire with lp14mt |
| search/frame14/verify14.py | runs chk14 on a certificate (v2: passes the exact base fraction; v3, 2026-12-11, after motoki317's review: the engine must be `cpp` or `py` (else exit 2, NOT CHECKED), (P) must have run on both sides, and any rejection exits 1) | default engine cpp | - | Python path is single-thread (not default) |
| search/frame14/bounds14.py | writes bounds14.txt from checker-valid certificates only | - | - | - |
| search/frame14/cert14.py | exact whole-case certificate generator (lp14 duals rounded to 1e-6, base and slot repaired exactly); v3: --xmin and --threads; v4 (2026-12-11): --c2 and --a for the split by the number of largest rectangles (reproduces cap48_k14_x62.json exactly) | `python -I cert14.py 49 --c2 48 --a 1 --xmin 62 --threads 10 --out X.json` | cap48_k14_x62.json and cap49_a1_k14_x62.json VALID (C++ v2), 5-12 s | Python master + exact repair (seconds at cap 48-49); uses lp14 (after michaelreaton's rescert.py) |
| search/frame14/lp14.py, lp14mt.py | old whole-case LP (Python master), written after michaelreaton's rescert.py | legacy | - | single-thread master; replaced by nodelp |
| search/roomtab.cpp | room tables | - | - | - |
| search/roombound.py | room bound | - | - | priority to check |
| search/frame14/count14.py | counts profiles per case | python orchestration only | - | - |
| tools/probeC/probeC_v2.py | Probe C driver v2: node LP v7, shortcut store, below-normal priority | `probeC_v2.py BRANCH DEPTH PROBES SEED ALO AHI OUTDIR [nostore] [useopen]` | replay of a depth-2 sample: identical, 19× faster | stored open results are estimates only |
| tools/probeC/store/ (lpkey.py, store.py, check_store.py) | shortcut store: node LP results by canonical key; reused certificates re-checked by chk14node | used by probeC_v2.py; `check_store.py STORE` | every stored closure verifies | - |
| tools/probeC/validate_probeC.py | re-checks a Probe C result from its saved files (chk14node + recount) | `validate_probeC.py DIR TAG ALO AHI [BIN]` | reproduces the Probe C tables | - |
| bench/bench_nodelp.py (v1) | fixed nodelp benchmark (BENCH.md): sets N1-N5 + S, setup / node time, nodes per core-second, identity vs v18 | `python -I bench/bench_nodelp.py EXE LABEL [--sets ..] [--threads 4]` | parsers reproduce the hand-checked v18 = v19 identity on N4 | - |
| tools/anchors/anchor.py | anchors (09-anchors.md): make / check / list | `anchor.py check NAME` | a tampered certificate fails the check | - |
| tools/q4/q4cover3.cpp (+ q4anchor.py, q4ilp.py, q4anchor_check.py) | order-4 cover search v3 and its cross-checks | `q4cover3 q4rects.txt q4orbits.txt K CORESFILE OUT [cases=..] [depth=1]`; `python -I q4ilp.py q4rects.txt SECONDS OUT` | 9: NO; 11: FOUND, VALID; HiGHS agrees at 10 | - |
| tools/q4/ (q4board.py, q4cover.cpp, q4verify.py, q4sym.py) | the order-4 board and its exact cover search | `q4cover RECTS K CORESFILE OUT [forbid=1] [order=0] [root=FILE]` | K=9: no cover; known 11-cover VALID; planted 11-cover found | 10-cover search slow |
| tools/probeC/probeC.py | Probe C orchestration: engine export -> node LP -> chk14node, Knuth-weighted share | python orchestration only | 8 depth-1 nodes of b49_0: 39 closures verified | - |
| search/frame14/frame.py, g14.py, caps14.py | the frame embedding and the numerical checks of the score bounds and excess caps (maths/frame14-maths-L-meta-10025.md) | python, small | - | numerical checks, not proofs |
| search/frame14/dirtypes.cpp | direction splits of every rectangle shape (how many lines of each direction a maximal rectangle spans); checks 600 zeros, 360,905 rectangles; `--tamper` must fail | dirtypes CORESFILE | 360,905 rectangles | trial tool (Probe C idea 2) |
| search/frame14/dirprof.cpp (v2) | trial: exact minimum of S per point profile from the direction splits | dirprof CORESFILE cap c2 alo ahi xmin xmax emax0 [BRUTE] [--allperm] | --allperm on cap 48: 924 profiles | **parked**: the exact mode is too slow (state blow-up); needs a redesign |
| lean/check_lean.py | checks a Lean file like the judge: compile, no sorry / native_decide / own axioms, axioms of every theorem, wall time and **peak memory** (fails above 12 GB) | `python -I check_lean.py FILE` | FAILs a planted bad file | Windows memory poll |
| lean/emit_cert.py (v2) | turns a whole-case certificate (.json) into a Lean section checked by `decide +kernel`; v2 splits the checks into chunks to bound memory | `python -I emit_cert.py CERT.json OUT.lean NAME [chunk0 chunk1]` | counts match chk14 | - |
| tools/highs_build/CMakeLists.txt | our own plain build file for HiGHS 1.11.0 (static) | - | - | - |

Build lines (MinGW g++ on Windows; HiGHS built from the PyPI sdist highspy-1.11.0 with our own plain CMake list):

```
g++ -O2 -std=c++17 full_minbare.cpp -static -pthread -o full_minbare.exe
g++ -O2 -std=c++17 -DLIBHIGHS_STATIC_DEFINE -I<highs include dirs> nodelp.cpp <highs>/build/libhighs.a -static -pthread -o nodelp.exe
g++ -O2 -std=c++17 chk14node.cpp -static -pthread -o chk14node.exe
```

Data files: state/full_rects.bin (the 360,905 maximal rectangles), state/branches/* (the 15 branches),
search/bounds14.txt (closed cases; in tools/search/). Every certificate is in certificates/, with the checker for each
folder in certificates/README.md (all re-checked 2026-12-11). The 360,905 maximal rectangles and the 15 branches are rebuilt by full_branch.py (2 GB, not included).
