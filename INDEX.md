# Index: every folder and file in this repository

Updated 2026-12-11. Where to start: [README.md](README.md) (what this is) and [02-status.md](02-status.md) (where it
stands, including the work in progress now). Hashes of every tool: [08-tools.md](08-tools.md); of every Lean file:
[lean/ATTRIBUTION.md](lean/ATTRIBUTION.md).

## Top level

| File | What it is |
|---|---|
| [README.md](README.md) | front page: the problem, where things are, credit, licence |
| INDEX.md | this file |
| [02-status.md](02-status.md) | every case: closed or open, by what method, checked how, who established and who validated it; what is in Lean; the work in progress now |
| [03-pipeline.md](03-pipeline.md) | how the tools fit together (diagram + steps), from the matrix to Lean |
| [04-priority-list.md](04-priority-list.md) | methods and cuts ranked by what they measurably remove, including what did not help |
| [05-split-proposal.md](05-split-proposal.md) | the remaining work as checkable pieces anyone can take (nothing is claimed) |
| [06-open-tasks.md](06-open-tasks.md) | everything else that is needed: Lean, tool ports, reviews, write-up, repository |
| [07-instructions.md](07-instructions.md) | instructions for teams and their agents: C++, threads, the live core switch, Lean memory |
| [08-tools.md](08-tools.md) | every tool: hash, role, usage, sanity check, known gaps; build lines |
| [CONTRIBUTING.md](CONTRIBUTING.md) | how to contribute (pull requests, contrib/&lt;handle&gt;/, WIP marks) |
| [LICENSE](LICENSE), [NOTICE.md](NOTICE.md) | Apache-2.0, and its exceptions (tools adapted from michaelreaton's toolkit, the paper, upstream Lean files) |
| [explainer.html](explainer.html) | explainer for people new to the problem (self-contained; download and open) |
| update.sh | rebuilds the paper and the explainer and commits (`sh update.sh "what changed"`, then `git push`) |

## Folders

| Folder | Contents |
|---|---|
| [maths/](maths/) | `frame14-maths-L-meta-10025.md`: the derivation of the residual frame (55 per side), the point and line score bounds g, the excess caps. `cover-size-guess.md`: an educated guess (conjecture) for the fewest rectangles at every order q, 2q + 3 ≤ k(q) ≲ 3q + 3, with the data and bounds behind it. Corrected for maximal arcs (coolman-377: 52 × 51 at q = 16) and with a check of the zeta-function idea; `tools/maxarc_rect.py` rebuilds the maximal-arc rectangles exactly. Premise of every certificate; its numerical checks are `tools/search/frame14/frame.py`, `g14.py`, `caps14.py` |
| [certificates/](certificates/) | every certificate we produced, with inputs and results; [certificates/README.md](certificates/README.md) says which checker verifies each folder (all re-checked 2026-12-11) |
| &nbsp;&nbsp;floor669_cap54/ | area 54 at total area exactly 669 (window X = 69, premise floor 669): CLOSED, certified 54.807547 < 55, verified by chk14node; node file, result, certificate, check output, trace |
| &nbsp;&nbsp;floor670/ | floor 670 reproduced: areas 48, 49 and 50 at total area exactly 669 closed and verified (area 54 in floor669_cap54/); README with bounds, tamper tests and commands |
| &nbsp;&nbsp;floor676_cap50/ | area 50, a = 1-4, at total area ≥ 676 (coolman-377's reported floor): all still open, 2-25 times faster than at 669 |
| &nbsp;&nbsp;whole_case/ | area 48 (floor 663; total area ≥ 662, used by Lean; no floor at all) and area 49 with one 7 × 7 (floor 663; total area ≥ 662, for its Lean proof) |
| &nbsp;&nbsp;floor668/, floor668_whole/ | the floor 669 (no 14-cover with total area ≤ 668), caps 48 / 49 / 50 / 54 (node format) and 48 / 49 / 50 (whole-case format) |
| &nbsp;&nbsp;floor669_cap49/ | area 49, a = 10 .. 14, closed at floor 669 |
| &nbsp;&nbsp;floor669_cap50/ | area 50 at floor 669: results of the halted run (nothing closed, so no certificates) |
| &nbsp;&nbsp;probeB/, probeC/ | node samples of area 49 (Probe B at floor 663, Probe C at floor 669): node files, results, node certificates |
| &nbsp;&nbsp;xmin_tests/ | an area-48 node-LP test at xmin 63 |
| [bench/probeC-depth2/](bench/probeC-depth2/) | 14 depth-2 Probe C nodes (instant, mid, slow tail, open) with commands, Probe C's results and a verified rerun: a benchmark for cheaper node LPs (asked for by coolman-377) |
| [lean/](lean/) | every Lean file for the problem, with authors in [ATTRIBUTION.md](lean/ATTRIBUTION.md); how we write and check Lean in [LEAN-METHOD.md](lean/LEAN-METHOD.md) |
| &nbsp;&nbsp;lean/desk/ | merged desk proofs: L-meta-10024 (no 13-cover, lvndrpup), L-meta-10027 (an 18-cover, JusLarsen), AffinePlane definitions (LiorDagan) |
| &nbsp;&nbsp;lean/open_pr/ | L-meta-171528 (michaelreaton, PR #222332, open) |
| &nbsp;&nbsp;lean/ours/ | **Our Lean proofs are held privately since 2026-12-11** (the area-48 case, PASS 698 s / 8.02 GB, and the residual frame for every AG(2, q), PASS 27 s / 3.43 GB): results, checks and authors by role in `PROOFS-HELD-PRIVATELY.md`; `AG25_cases_statements.lean`, `NoFourteenCover_statements.lean`: statements only (`sorry`) |
| &nbsp;&nbsp;lean/*.py | `check_lean.py` (judge-like check incl. peak memory), `emit_cert.py` (certificate → Lean data with chunked kernel checks) |
| [tools/](tools/) | sources of every tool in 08-tools.md |
| &nbsp;&nbsp;tools/search/ | the search engine `full_minbare.cpp`, the symmetric search `cone_minbare2.cpp`, branch builder `full_branch.py`, room bound tools, `bounds14.txt` (closed cases, read by the engine) |
| &nbsp;&nbsp;tools/search/frame14/ | the LP and certificate tools: `nodelp.cpp` (node and whole-case LP), `cert14.py` (whole-case certificates), `chk14.cpp` / `verify14.py` and `chk14node.cpp` (exact checkers), the frame checks, the direction-type trial (`dirtypes.cpp`, `dirprof.cpp`, parked), and the legacy Python LP (`lp14.py`, `lp14mt.py`, `price14.cpp`) |
| &nbsp;&nbsp;tools/probeC/ | `probeC.py`: Probe C orchestration (engine export → node LP → checker) |
| &nbsp;&nbsp;tools/highs_build/ | our plain CMake file for building HiGHS 1.11.0 |
| [paper/](paper/) | the paper: `paper.md` (source), `paper.tex` and `paper.pdf` (built by update.sh), `md2tex.py`; `paper_v1_two_authors.md` is the earlier draft kept for the record |
| [contrib/](contrib/) | contributions by others, each in its own folder: `coolman-377/area-floor-673/`, `area-floor-675/` and `area-floor-676/` (the floors 673, 675 and 676: README, checksums, replay log and their proof archive each; their results, not reproduced by us) |
| [posts/](posts/) | texts of the megathread post, its comments and the hub proposals; `00-posting-log.md` = what was posted where and when |
| build/ | `make_explainer.py`, which builds explainer.html |

## Not in the repository

The 360,905 maximal rectangles and the 15 branch files (about 2 GB) are rebuilt by `tools/search/full_branch.py`.
Search logs of the long engine runs and deliberately broken test copies are not stored.
- [VERSIONS.md](VERSIONS.md): the version in use of every tool, with hashes. [CHANGELOG.md](CHANGELOG.md): what changed in each tool version and how it was checked.
- tools/q4/: the order-4 board tools (board, exact cover search, independent checker, symmetry group).
