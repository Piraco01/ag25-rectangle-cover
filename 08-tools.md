# Tools in the bundle (hashes re-checked 2026-12-10 against the copies in tools/)

sha16 = first 16 hex digits of the SHA-256 of the source file. All heavy tools: C++, threads, live cores file,
below-normal priority (see 07-instructions.md).

| Tool | sha16 | Role | Modes / usage | Tiny sanity check | Known gaps |
|---|---|---|---|---|---|
| search/full_minbare.cpp (v11) | 8e0bfa1c1e4fdab7 | the search engine (full board, branches) | run; est / estopen / bench probes (threads=N cores=FILE); bounds=FILE anchor=C; export K INC PROBES SEED DEPTH OUTFILE (Probe C: dive nodes + Knuth weights) | est on closed branch b48_0 with bounds14.txt: mean ~10^3 | **WIP (Piraco01)**: with bounds= and several threads it crashes about 1 run in 20 before printing (heap corruption); rerun a crashed run |
| search/cone_minbare2.cpp (lagfast v10) | 9a6332bbdabfbf54 | the symmetric (cone) search | run, est | - | same TLS pattern as old engine, only if reused |
| search/full_branch.py | 28dfce9ad4131376 | builds the 15 branches (anchor, maps, files) | python orchestration only | - | timing to check |
| search/frame14/nodelp.cpp (v6: a running node follows the cores file each pricing round) | 59a30ab17c43e401 | node LP and whole-case LP (C++ + HiGHS 1.11 static); the LP is michaelreaton's charge-certificate design; code adapted from michaelreaton's toolkit (rescert.py, certgen.py) | gen / solve NODEFILE CORESFILE OUT [rounds] / check; writes OUT.certs | 4 known cap-49 nodes: 3 closed, 1 open | inner threads only when nodes < cores |
| search/frame14/chk14node.cpp | a8b0065d07d43463 | exact checker of node and whole-case certificates | chk14node CERTFILE CORESFILE | the 3 known closures verify; tampered copies rejected | - |
| search/frame14/chk14.cpp | 531d84b5937bd5c5 | exact checker of whole-case certificates; v2 (2026-12-11): the base is read as an exact fraction (v1 rounded it down to 1e-9 and wrongly rejected certificates tight to the last digit, e.g. cap48_k14.json) | via verify14.py | v2: the 7 whole-case certificates VALID (cap 48 ×4, floor-668 caps 48/49/50, cap 49 a = 1); 2 tampered copies (base −1e-7, one charge +0.05) REJECTED | reads cores file once |
| search/frame14/price14.cpp | f44a3c8c9ff335a5 | pricing helper for lp14mt | - | - | retire with lp14mt |
| search/frame14/verify14.py | 7e25abb7ef9d9d3e | runs chk14 on a certificate (v2: passes the exact base fraction) | default engine cpp | - | Python path is single-thread (not default) |
| search/frame14/bounds14.py | e99e515c916e5f76 | writes bounds14.txt from checker-valid certificates only | - | - | - |
| search/frame14/cert14.py | 71495a8f3ebfe007 | exact whole-case certificate generator (lp14 duals rounded to 1e-6, base and slot repaired exactly); v3 (2026-12-11): --xmin and --threads options | `python -I cert14.py 48 --xmin 62 --threads 3 --out X.json` | cap48_k14_x62.json VALID (C++ v2), 6.3 s | Python master + exact repair (seconds at cap 48); uses lp14 (after michaelreaton's rescert.py) |
| search/frame14/lp14.py, lp14mt.py | 3dcb08194ae72ef7, c5df497448f7006f | old whole-case LP (Python master), written after michaelreaton's rescert.py | legacy | - | single-thread master; replaced by nodelp |
| search/roomtab.cpp | def0d608575e6fad | room tables | - | - | - |
| search/roombound.py | 6960d115f38c7789 | room bound | - | - | priority to check |
| search/frame14/count14.py | d1c97f5477657ff9 | counts profiles per case | python orchestration only | - | - |
| tools/probeC/probeC.py | 1efbc2ab5271663c | Probe C orchestration: engine export -> node LP -> chk14node, Knuth-weighted share | python orchestration only | 8 depth-1 nodes of b49_0: 39 closures verified | - |
| tools/highs_build/CMakeLists.txt | 63e3ab2a39e01e7c | our own plain build file for HiGHS 1.11.0 (static) | - | - | - |

Build lines (MinGW g++ on Windows; HiGHS built from the PyPI sdist highspy-1.11.0 with our own plain CMake list):

```
g++ -O2 -std=c++17 full_minbare.cpp -static -pthread -o full_minbare.exe
g++ -O2 -std=c++17 -DLIBHIGHS_STATIC_DEFINE -I<highs include dirs> nodelp.cpp <highs>/build/libhighs.a -static -pthread -o nodelp.exe
g++ -O2 -std=c++17 chk14node.cpp -static -pthread -o chk14node.exe
```

Data files: state/full_rects.bin (the 360,905 maximal rectangles), state/branches/* (the 15 branches),
search/bounds14.txt (closed cases; in tools/search/). Certificates are in certificates/: floor668/ (the four
certificates of the floor 669), whole_case/ (area 48; area 49 with one 7 x 7) and floor669_cap49/ (area 49 with
10 to 14 7 x 7). The 360,905 maximal rectangles and the 15 branches are rebuilt by full_branch.py (2 GB, not included).
