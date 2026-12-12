# Tools in the bundle (hashes re-checked 2026-12-11; current versions and hashes in VERSIONS.md)

sha16 = first 16 hex digits of the SHA-256 of the source file. All heavy tools: C++, threads, live cores file,
below-normal priority (see 07-instructions.md).

| Tool | sha16 | Role | Modes / usage | Tiny sanity check | Known gaps |
|---|---|---|---|---|---|
| search/full_minbare.cpp (v11) | 8e0bfa1c1e4fdab7 | the search engine (full board, branches) | run; est / estopen / bench probes (threads=N cores=FILE); bounds=FILE anchor=C; export K INC PROBES SEED DEPTH OUTFILE (Probe C: dive nodes + Knuth weights) | est on closed branch b48_0 with bounds14.txt: mean ~10^3 | **Open defect**: with bounds= and several threads it crashes about 1 run in 20 before printing (heap corruption); rerun a crashed run |
| search/cone_minbare2.cpp (lagfast v10) | 9a6332bbdabfbf54 | the symmetric (cone) search | run, est | - | same TLS pattern as old engine, only if reused |
| search/full_branch.py | 28dfce9ad4131376 | builds the 15 branches (anchor, maps, files) | python orchestration only | - | timing to check |
| search/frame14/nodelp.cpp (v6: a running node follows the cores file each pricing round) | 59a30ab17c43e401 | node LP and whole-case LP (C++ + HiGHS 1.11 static); the LP is michaelreaton's charge-certificate design; code adapted from michaelreaton's toolkit (rescert.py, certgen.py) | gen / solve NODEFILE CORESFILE OUT [rounds] / check; writes OUT.certs | 4 known cap-49 nodes: 3 closed, 1 open | inner threads only when nodes < cores |
| search/frame14/nodelp_v7.cpp | b83ff841f54cffb0 | node LP v7: v6 with bitwise pricing (packed 5-bit counts, SWAR test) | as nodelp | bench/probeC-depth2/v7: same answers, byte-identical certificates | - |
| search/frame14/chk14node.cpp | a8b0065d07d43463 | exact checker of node and whole-case certificates | chk14node CERTFILE CORESFILE | the 3 known closures verify; tampered copies rejected | - |
| search/frame14/chk14.cpp | 531d84b5937bd5c5 | exact checker of whole-case certificates; v2 (2026-12-11): the base is read as an exact fraction (v1 rounded it down to 1e-9 and wrongly rejected certificates tight to the last digit, e.g. cap48_k14.json) | via verify14.py | v2: the 7 whole-case certificates VALID (cap 48 ×4, floor-668 caps 48/49/50, cap 49 a = 1); 2 tampered copies (base −1e-7, one charge +0.05) REJECTED | reads cores file once |
| search/frame14/price14.cpp | f44a3c8c9ff335a5 | pricing helper for lp14mt | - | - | retire with lp14mt |
| search/frame14/verify14.py | 98d85bce0a898421 | runs chk14 on a certificate (v2: passes the exact base fraction; v3, 2026-12-11, after motoki317's review: the engine must be `cpp` or `py` (else exit 2, NOT CHECKED), (P) must have run on both sides, and any rejection exits 1) | default engine cpp | - | Python path is single-thread (not default) |
| search/frame14/bounds14.py | e99e515c916e5f76 | writes bounds14.txt from checker-valid certificates only | - | - | - |
| search/frame14/cert14.py | 0abffff4b99e5c9e | exact whole-case certificate generator (lp14 duals rounded to 1e-6, base and slot repaired exactly); v3: --xmin and --threads; v4 (2026-12-11): --c2 and --a for the split by the number of largest rectangles (reproduces cap48_k14_x62.json exactly) | `python -I cert14.py 49 --c2 48 --a 1 --xmin 62 --threads 10 --out X.json` | cap48_k14_x62.json and cap49_a1_k14_x62.json VALID (C++ v2), 5-12 s | Python master + exact repair (seconds at cap 48-49); uses lp14 (after michaelreaton's rescert.py) |
| search/frame14/lp14.py, lp14mt.py | 3dcb08194ae72ef7, c5df497448f7006f | old whole-case LP (Python master), written after michaelreaton's rescert.py | legacy | - | single-thread master; replaced by nodelp |
| search/roomtab.cpp | def0d608575e6fad | room tables | - | - | - |
| search/roombound.py | 6960d115f38c7789 | room bound | - | - | priority to check |
| search/frame14/count14.py | d1c97f5477657ff9 | counts profiles per case | python orchestration only | - | - |
| tools/probeC/probeC_v2.py | see VERSIONS.md | Probe C driver v2: node LP v7, shortcut store, below-normal priority | `probeC_v2.py BRANCH DEPTH PROBES SEED ALO AHI OUTDIR [nostore] [useopen]` | replay of a depth-2 sample: identical, 19× faster | stored open results are estimates only |
| tools/probeC/store/ (lpkey.py, store.py, check_store.py) | see VERSIONS.md | shortcut store: node LP results by canonical key; reused certificates re-checked by chk14node | used by probeC_v2.py; `check_store.py STORE` | every stored closure verifies | - |
| tools/probeC/validate_probeC.py | see VERSIONS.md | re-checks a Probe C result from its saved files (chk14node + recount) | `validate_probeC.py DIR TAG ALO AHI [BIN]` | reproduces the Probe C tables | - |
| tools/anchors/anchor.py | see VERSIONS.md | anchors (09-anchors.md): make / check / list | `anchor.py check NAME` | a tampered certificate fails the check | - |
| tools/q4/q4cover3.cpp (+ q4anchor.py, q4ilp.py, q4anchor_check.py) | see VERSIONS.md | order-4 cover search v3 and its cross-checks | `q4cover3 q4rects.txt q4orbits.txt K CORESFILE OUT [cases=..] [depth=1]`; `python -I q4ilp.py q4rects.txt SECONDS OUT` | 9: NO; 11: FOUND, VALID; HiGHS agrees at 10 | - |
| tools/q4/ (q4board.py, q4cover.cpp, q4verify.py, q4sym.py) | see VERSIONS.md | the order-4 board and its exact cover search | `q4cover RECTS K CORESFILE OUT [forbid=1] [order=0] [root=FILE]` | K=9: no cover; known 11-cover VALID; planted 11-cover found | 10-cover search slow |
| tools/probeC/probeC.py | 7c7ab9711f2b0754 | Probe C orchestration: engine export -> node LP -> chk14node, Knuth-weighted share | python orchestration only | 8 depth-1 nodes of b49_0: 39 closures verified | - |
| search/frame14/frame.py, g14.py, caps14.py | 56e9d857e5dd901a, 1f739742468a83c8, 9b45627b4c20d30f | the frame embedding and the numerical checks of the score bounds and excess caps (maths/frame14-maths-L-meta-10025.md) | python, small | - | numerical checks, not proofs |
| search/frame14/dirtypes.cpp | 8f9ad628b69dee2e | direction splits of every rectangle shape (how many lines of each direction a maximal rectangle spans); checks 600 zeros, 360,905 rectangles; `--tamper` must fail | dirtypes CORESFILE | 360,905 rectangles | trial tool (Probe C idea 2) |
| search/frame14/dirprof.cpp (v2) | 0aff131d6b963f42 | trial: exact minimum of S per point profile from the direction splits | dirprof CORESFILE cap c2 alo ahi xmin xmax emax0 [BRUTE] [--allperm] | --allperm on cap 48: 924 profiles | **parked**: the exact mode is too slow (state blow-up); needs a redesign |
| lean/check_lean.py | 22c40fb1458870f2 | checks a Lean file like the judge: compile, no sorry / native_decide / own axioms, axioms of every theorem, wall time and **peak memory** (fails above 12 GB) | `python -I check_lean.py FILE` | FAILs a planted bad file | Windows memory poll |
| lean/emit_cert.py (v2) | 17fbad5ee30b998b | turns a whole-case certificate (.json) into a Lean section checked by `decide +kernel`; v2 splits the checks into chunks to bound memory | `python -I emit_cert.py CERT.json OUT.lean NAME [chunk0 chunk1]` | counts match chk14 | - |
| tools/highs_build/CMakeLists.txt | 63e3ab2a39e01e7c | our own plain build file for HiGHS 1.11.0 (static) | - | - | - |

Build lines (MinGW g++ on Windows; HiGHS built from the PyPI sdist highspy-1.11.0 with our own plain CMake list):

```
g++ -O2 -std=c++17 full_minbare.cpp -static -pthread -o full_minbare.exe
g++ -O2 -std=c++17 -DLIBHIGHS_STATIC_DEFINE -I<highs include dirs> nodelp.cpp <highs>/build/libhighs.a -static -pthread -o nodelp.exe
g++ -O2 -std=c++17 chk14node.cpp -static -pthread -o chk14node.exe
```

Data files: state/full_rects.bin (the 360,905 maximal rectangles), state/branches/* (the 15 branches),
search/bounds14.txt (closed cases; in tools/search/). Every certificate is in certificates/, with the checker for each
folder in certificates/README.md (all re-checked 2026-12-11). The 360,905 maximal rectangles and the 15 branches are rebuilt by full_branch.py (2 GB, not included).
