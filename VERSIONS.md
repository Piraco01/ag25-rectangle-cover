# Version tracker (current version of every tool)

One row per tool: the version in use, the sha16 of its source (first 16 hex digits of SHA-256) and where the older
version is kept. Every change to a tool adds a line to [CHANGELOG.md](CHANGELOG.md) and updates its row here, in the
same commit. Older versions are never overwritten: the old source stays next to the new one, or in git history.
Build lines and usage: [08-tools.md](08-tools.md).

Last checked: 2026-12-12.

| Tool | Version in use | Source sha16 | Older version kept as | Status |
|---|---|---|---|---|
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
| tools/profiles/count_profiles.py (profile counts for sizing) | v1 | 6e0cfafe02fe0a7e | - | in use (10-plan-15.md) |
| search/frame14/nodelp_v11.cpp (node LP + degree rule + pair rows, all-shapes saturation) | v11 | b0dd19baed2e5104 | nodelp_v10.cpp | replaced by v12 |
| search/frame14/nodelp_v12.cpp (node LP + degree rule + pair rows, saturation per third shape, symmetry) | v12 | 5ccd8de9ac3b6694 | nodelp_v11.cpp | in use (area-49 profiles) |
| search/frame14/chk14node_v5.cpp (exact checker + degree rule + PAIRS, all-shapes saturation) | v5 | 8e0417e6540c7130 | chk14node_v4.cpp | replaced by v6 |
| search/frame14/chk14node_v6.cpp (exact checker + degree rule + PAIRS per third shape, own automorphism group) | v6 | f5a8d3b6fcb2893a | chk14node_v5.cpp | in use |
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
| tools/anchors/anchor.py (anchors: make, check, list) | v1 | b79c7a70e189ff6c | - | in use |
| tools/probeC/validate_probeC.py, store/check_store.py (re-check from saved files) | v1 | d71bcca32713d183, 23c228481271b1b2 | - | in use |
| Lean proof files (Floor662, Cut14, Largest48, Shape, ...) | see lean/ours/PROOFS-HELD-PRIVATELY.md | - | private repository | held privately |
