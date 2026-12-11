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
| xmin_tests/ | area 48 node LP at xmin 63 (`c63`): test run for the floor-free route (the final floor-free certificate is whole_case/cap48_xmin0.*) | chk14node | VALID |

A node certificate closes only its node; a branch or case is closed only when every node in it is (see 02-status.md).
Deliberately broken copies used to test the checkers are not stored, and neither is a first xmin-0 test that used the
wrong shape list (the checker rejects it, as it should).
