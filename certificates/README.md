# Certificates (kept here for safekeeping and re-checking)

Every certificate our runs produced, with the input and result files next to it. Checkers are in `tools/search/frame14/`:
whole-case certificates (`.json`) with `verify14.py` (exact; C++ path `chk14.cpp`, v2 = exact base fractions since
2026-12-11); node certificates (`.certs`, `.cert`) with `chk14node.cpp`. Re-check any of them before relying on it. Whole-case certificates re-checked again 2026-12-11 with verify14.py v3 (after motoki317's review): all 8 VALID,
exit 0. Re-checked 2026-12-11 01:00 with the current checkers: every node certificate
here closes what it claims (Probe B 71 + 69 nodes, Probe C 279 / 376 / 315 / 382 nodes, floor 668 caps 48/49/50/54,
floor 669 cap 49 a = 10..14, cap 48 xmin 0 and 63).

| Folder | What | Checker | Status |
|---|---|---|---|
| whole_case/ | area 48: `cap48_k14.json` (floor 663), `cap48_k14_x62.json` (total area ≥ 662: the floor our Lean frame proves; used by the Lean proof), `cap48_k14_mt.json` / `cap48_k14_s.json` (variants of the same case), `cap48_xmin0.*` (no floor at all, node LP); area 49 a = 1: `cap49_a1_k14.json` | verify14 / chk14node | all VALID (re-checked 2026-12-11 with chk14 v2) |
| floor668/ | floor 669 for K = 14: no 14-cover with total area ≤ 668, caps 48 / 49 / 50 / 54 (node format) | chk14node | VALID |
| floor668_whole/ | the same claims for caps 48 / 49 / 50 as whole-case certificates (`.json`) | verify14 | VALID (re-checked with chk14 v2) |
| floor669_cap49/ | area 49 at floor 669, a = 10 .. 14 closed | chk14node | VALID |
| floor669_cap50/ | area 50 at floor 669: results only (no case closed, so no certificates); README there | - | open / undecided |
| probeB/ | Probe B (area 49, a = 2, floor 663): engine-like node samples, node certificates of the closed nodes | chk14node | closed nodes VALID (see 02-status) |
| probeC/ | Probe C (area 49, a = 2 .. 9, floor 669): depth 1 and 2 nodes of b49_0 / b49_1, inputs (`.nodes`, `.export`), results (`.jsonl`), certificates (`.certs`), driver probeC.py | chk14node | closed nodes VALID; the branches are not closed (sample only) |
| floor669_cap54/ | area 54 at total area exactly 669: closed, 54.807547 < 55 | chk14node | VALID (anchor floor669-cap54) |
| floor670/ | floor 670: areas 48, 49, 50 at total area exactly 669 closed | chk14node | VALID (anchor floor670) |
| floor676_cap50/ | area 50, a = 1-4, at total area ≥ 676: results only (all open) | - | open |
| probeC_d3/ | Probe C depth 3 (2026-12-12): b49_0 / b49_1, 48 nodes each, cases a = 2 .. 9: exports, node files, results, certificates, summaries | chk14node | all 768 VALID (anchor probeC-depth3) |
| xmin_tests/ | area 48 node LP at xmin 63 (`c63`): test run for the floor-free route (the final floor-free certificate is whole_case/cap48_xmin0.*) | chk14node | VALID |
| b49_profiles_669/ | area 49, a = 2 .. 9, at total area ≥ 669: shape profiles closed by pinned-count LPs (coolman-377's casework; 33 stay open, open_profiles.txt) | chk14node | closed profiles VALID |
| b49_profiles_677/ | the same at total area ≥ 677 | chk14node | closed profiles VALID |
| q4_k10_profiles/ | k(4) ≥ 11: every 10-rectangle profile of the order-4 board excluded | chk14node (board 4) | VALID |

**Certificates stored with their results** (one copy only, in the results folder; listed here so this page is complete):

| Folder | What | Checker | Status |
|---|---|---|---|
| [../results/area50_679/](../results/area50_679/README.md) | area 50 at floor 679, the full profile run, one file set per case a (certificates in parts of 5,000) | chk14node v6 | <!--a50c-->a = 14, 13, 12, 11, 10, 1, 2, 3, 4, 9 published and VALID (every closed profile verified); open profiles so far: 3615; a = 9 partial (halted); not run: a = 8, 7, 6, 5<!--/a50c--> |
| [../results/item2_sample679/](../results/item2_sample679/) | timing sample: area 50 and 54 profiles at floor 679 | chk14node | closed ones VALID |
| [../results/b49_cap669/](../results/b49_cap669/) | 161 open area-49 profiles at floor 669 rerun with local count caps | chk14node | closed ones VALID |
| [../results/b49_cuts669/](../results/b49_cuts669/) | area-49 profiles with the degree rule and saturated-pair cut (v11, v12) | chk14node | closed ones VALID |
| [../results/b49_coolman679/](../results/b49_coolman679/) | coolman-377's 26 area-49 profiles at floor 679 with local count caps | chk14node | 11 closed VALID, 15 open |
| [../results/boxes_q4test/](../results/boxes_q4test/) | box certificates (order 4, planted case), 155 closed boxes, plus tamper tests | chk14node v9 | VALID; forged ones refused |
| [../results/q4_frame/](../results/q4_frame/) | order-4 tests of the general-q node LP | chk14node (board 4) | VALID |

A node certificate closes only its node; a branch or case is closed only when every node in it is (see 02-status.md).
Deliberately broken copies used to test the checkers are not stored, and neither is a first xmin-0 test that used the
wrong shape list (the checker rejects it, as it should).

Anchors ([../09-anchors.md](../09-anchors.md)): `python -I tools/anchors/anchor.py check NAME` re-verifies a folder from its
saved files (hashes + exact checker + recount), without re-running anything.
