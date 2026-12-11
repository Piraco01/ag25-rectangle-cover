# Status: no 14-cover of the 25 x 30 AG(2,5) matrix (updated 2026-12-11)

All results here are computer results. "Exact certificate" = a list of numbers that an independent exact checker
(integer arithmetic, written separately from the solver) verifies; "search" = an exhaustive search whose log can be
resumed and re-checked. The Lean proof of the area-48 case is under way (stages 1-4b proved, see below); every other
result here is a computer result, not Lean (see 06-open-tasks.md).

## Work in progress now (WIP, Piraco01), 2026-12-11

- **Lean proof of the area-48 case** (lean/ours/AG25_Frame.lean): stages 1-4b proved; next 4c (heavy cells), 4d
  (completeness and the sum), then the area window (X ≥ 62, proved from the frame itself) and the final statement.
  The proof will use the certificate at total area ≥ 662 (certificates/whole_case/cap48_k14_x62.json), so it needs
  no floor from outside Lean.
- **Lean memory**: the file peaks at 17.7 GB, over the judge's 12 GB (line-side kernel check alone 12.9 GB). The
  kernel checks are being split into chunks (emit_cert.py v2: 8 + 8 chunks for the 662 certificate); being measured.
- **Nothing else is running.** Area 50 at floor 669 halted 2026-12-11 00:41 (results below); Probe C done; the
  direction-type trial (dirprof) is parked (its exact mode is too slow; it needs a redesign).
- Open defect, not being worked on now: the engine crashes about 1 run in 20 with the bounds file and several threads
  (06-open-tasks.md 7a); crashed runs are repeated.

Premises used everywhere: the area floor 663 for a 14-cover (michaelreaton; rechecked in exact rationals by Piraco01
and Claude), raised to 669 (coolman-377; reproduced by Piraco01 and Claude with exact certificates, see below), and
the per-line score bounds g (derived by Piraco01 and Claude, in maths/frame14-maths-L-meta-10025.md; checked on random lines and on 702 real
covers).

"Whole-case LP" is michaelreaton's charge-certificate LP (profile LP), adapted to the 25 x 30 board by Piraco01 and Claude (class-aware point bound;
coolman-377's matching of the cells covered twice). "Node LP" is Piraco01 and Claude's extension of it to search
nodes. The exact certificates follow michaelreaton's integer certificates; our checkers are chk14 and chk14node.

"Credit" names who established each result and who validated it independently. "Piraco01 and Claude" is our side.
If anything is credited wrongly, please say so in the megathread.

## How the work is split

A 14-cover's largest rectangle has area 48, 49, 50 or 54 (54 = 6 x 9 is the largest all-zero rectangle). Fixing the
largest area and mapping its rectangle to an orbit representative (the "anchor") gives 15 branches:
9 with area 48, 2 with area 49, 3 with area 50, 1 with area 54. "a" = how many rectangles of the largest area.

| Case | State | Credit (established / validated) | Method | Checked by | Lean |
|---|---|---|---|---|---|
| Symmetric 14-covers (cone) | CLOSED: no cone-symmetric 14-cover; fewest bare zeros 56 | Piraco01 and Claude | exhaustive search (149.8M nodes in the last run) | log + engine, re-run checks | statement only; proposed to the hub |
| Largest area 48 (9 branches) | CLOSED | first closed by coolman-377 (#222581); closed independently by Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | whole-case LP, exact certificate 53.38 < 55 (michaelreaton's charge certificate, adapted). Also closed at **total area ≥ 662**, the floor our Lean frame proves by itself (`line_bound` + `colLin`): certificate cap48_k14_x62.json, 16 shapes (adds 2 × 19), 1,167 / 1,505 profiles, 53.38 < 55, VALID (C++ v2 exact; tampered copy rejected; 2026-12-11 00:45). Also closed **without the area floor** (total area ≥ 600 only, all 29 shapes of area 24..48): node LP 54.64 < 55, certificate checked (2026-12-11 00:00, 2 cores, 2 h 56 min; certificates/whole_case/cap48_xmin0.*) | chk14 (exact); chk14node (xmin 0) | **WIP (Piraco01)**: Lean proof, stages 1-4b of 6 proved (lean/ours/AG25_Frame.lean); proposed to the hub |
| Largest area 49, a = 1 (2 branches) | CLOSED | Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | whole-case LP, exact certificate (michaelreaton's charge certificate, adapted) | chk14 (exact) | statement only; proposed to the hub |
| Largest area 49: the 62 exceptional profiles, and the 10 left above the floor 670 | CLOSED | coolman-377 (#222581) | floor + certificates at area 668 / above 670 | coolman-377's own checks (not re-checked by us) | no |
| Largest area 49, a = 2 | OPEN (whole case at floor 669: 55.17). Probe C (done 20:10, Piraco01 and Claude): 48 engine nodes per depth, cases a = 2 .. 9 at floor 669, a node closed only if all eight close; depth 1: 29 and 36 of 48 nodes closed (weighted 0.60, 0.75); depth 2 (about 10^8.3 nodes per branch): 47 of 48 in each branch (weighted 0.97); 1,352 certificates, all verified | node LP and samples: Piraco01 and Claude (node LP extended from the LP code adapted from michaelreaton's toolkit); coolman-377 is also working on area 49 | node LP + exact node certificates at floor 663: 140 of 144 sampled nodes closed (depths 1-3), every sampled depth-3 node closed | chk14node (exact), all 140 verified | statement only (open) |
| Largest area 49, a = 10 .. 14 | CLOSED (at floor 669) | Piraco01 and Claude (LP code adapted from michaelreaton's toolkit); premise the floor 669 (coolman-377) | whole-case LP, exact certificates (54.99, 54.79, 47.79, 54.00, and one far below) | chk14node (exact) | statement only; proposed to the hub |
| Largest area 49, a = 3 .. 9 | OPEN. Included in Probe C (see the a = 2 row) | whole-case LPs: Piraco01 and Claude (LP code adapted from michaelreaton's toolkit); coolman-377 is also working on area 49 | whole-case LP at floor 669: 55.44 .. 56.35 (needs < 55) | - | statement only (open) |
| Largest area 50 (3 branches) | OPEN. Whole cases at floor 669 (run halted 12-11 00:41): a = 1 (55.22), 2 (56.39), 3 (57.45) and 4 (56.35) open; a = 5 undecided (600-round limit); a = 6 halted at round 404 (no verdict); a = 7 .. 14 not run. Files: certificates/floor669_cap50/ | whole-case LPs: Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | whole-case LP | chk14node | statement only (open) |
| Largest area 54: the subcases with 9, 10 and 11 rectangles of area 54 | CLOSED (as reported) | coolman-377 (#222581), following michaelreaton's suggestion to certify near the floor | coolman-377's global shape-linked LP (column generation), exact integer certificates | their certificates (not re-checked by us) | no |
| Largest area 54, the rest (1 branch) | OPEN; too large as a whole case at floor 669 (setup alone > 5 min per case); next: the node route (not started) | coolman-377 is running SAT pilots on this branch; whole-case attempt: Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | node LP route | - | statement only (open) |

Hub proposals (2026-12-10, task 2e45c5225a30, each crediting who established and who validated it; the lead decides
within 14 days): area 48 d41dffdf95f101d1, area 49 with one 8fb2839c96d168f1, area 49 with ten or more
ff6c6ca4ddcfb34a, symmetric case 519c9cb4fdf21cb1 (all four still "proposed" on 2026-12-11). Text in posts/11-hub-proposals.md.

## What is proved in Lean (as of 2026-12-11)

| Statement | Lean | Author | Where |
|---|---|---|---|
| No cover by ≤ 13 rectangles (L-meta-10024) | **proved, merged** | lvndrpup | PR #20737 |
| A cover by ≤ 18 rectangles exists (L-meta-10027) | **proved, merged** | JusLarsen | PR #15900 |
| Affine plane definitions (AffinePlane.lean) | merged (definitions) | LiorDagan | main |
| L-meta-171528 (25 × 20, 13 maximal rectangles of area ≤ 44, four of area 44) | Lean file submitted, **not merged** | michaelreaton | PR #222332 (open) |
| Residual frame on the 25 × 30 board, 14 rectangles (stage 1), the scores of any 14-cover: 55 ≤ Σ point scores (class-aware) and 55 ≤ Σ line scores (stage 2), and the excess caps for area ≤ 48: point excess ≤ 21, line excess ≤ 14 (stage 3), and the area-48 certificate's finite checks by the kernel (stage 4a), the point bound the certificate uses and the link from the kernel's integer scores to the real ones (stage 4b; 309 s for the whole file) — stages 1-4b of a Lean proof of the area-48 case | **proved** (no `sorry`; axioms propext, Classical.choice, Quot.sound; Lean 4.36.0 + the hub's Mathlib) | Piraco01 and Claude, adapted from michaelreaton's L-meta-171528 proof | bundle lean/ours/AG25_Frame.lean |
| Area floor 663 | stated in Lean only (`sorry`) | statement: Piraco01 and Claude; result: michaelreaton | bundle lean/ours |
| Area floor 669 | stated in Lean only (`sorry`) | statement: Piraco01 and Claude; result: coolman-377, reproduced by us | bundle lean/ours |
| Each case above (largest area 48; 49 with one; 49 with ten or more; symmetric; and the open ones) | stated in Lean only (`sorry`) | statements: Piraco01 and Claude; results: as credited in the cases table | bundle lean/ours/AG25_cases_statements.lean |
| No 14-cover | stated in Lean only (`sorry`); open | Piraco01 and Claude | bundle lean/ours |
| No 15-cover (refutes L-meta-10025) | stated in Lean only (`sorry`); open | Piraco01 and Claude | bundle lean/ours |

Everything else in this file (the floors, the closed cases, the symmetric case, the node closures) is a computer result
checked by exact programs, **not Lean**. The statements type-check against the repository's Mathlib.

## Area floor 669 (result of coolman-377; reproduced by Piraco01 and Claude, 2026-12-10)

coolman-377 raised the area floor for a 14-cover from 663 to 669, and on 2026-12-10 17:19 reported 670 (not yet
reproduced by us; our tools use 669). On 2026-12-10 21:29 (#222581, #222671) coolman-377 reported: 670 verified; total
area 670 excluded in all 444 aggregate cases, so floor 671 (their replay passed, independent audit pending); the whole
exceptional cap-49 branch excluded; the ordinary cap-49 ledger cut from 1,667 to 837 profiles (649 with 671). Not
reproduced by us. coolman-377 will propose Lean statements for the floor, the exceptional cap-49 branch and
rectangle-pair lemmas, coordinated with ours. Piraco01 and Claude reproduced 669 with michaelreaton's charge-certificate LP (profile LP; LP code adapted from michaelreaton's toolkit to the 25 x 30 board) and their own checker:
no 14-cover with largest area c and total area <= 668, for every c.

| Cap c | Profiles (points / lines) | LP value (needs < 55) | Certified bound | Time (10 cores) |
|---|---|---|---|---|
| 48 | 663 / 718 | 52.4797 | 52.4799, verified | 0.1 s |
| 49 | 11,118 / 8,409 | 52.8893 | 54.5858, verified | 2.5 s |
| 50 | 120,308 / 47,517 | 53.0799 | 54.0268, verified | 98 s |
| 54 | 1,865,272 / 299,684 | 54.2657 | 54.8068, verified | 14.7 min |

So the floor 669 holds on our side too (premises: the floor 663 and the g bounds). Our tools now use 669 (the LP
tools' default XMIN 69; the engine's floor in each branch is 669 minus the anchor's area, e.g. 620 for area 49).
At 669 the cases get narrower: cap 49 with two 7 x 7 keeps 9 of its 17 rectangle shapes.

## Search sizes (engine alone, today's cuts; Piraco01 and Claude)

| Branch | Median | Mean | Note |
|---|---|---|---|
| b49_0 | 10^16.8 | 10^19.0 | heavy tail (one probe 10^21.3) |
| b49_1 | 10^16.8 | 10^16.8 | |
| b50_0 | 10^16.6 | 10^18.9 | |

The engine alone cannot finish any open branch. The route is: search a few levels below the anchor, then close each
node with the node LP and an exact certificate (cube-and-conquer with LP leaves).

Probe C measured that route for area 49 (a = 2 .. 9): at depth 2 about 97% of the engine's nodes close, but there are
about 10^8.3 of them per branch at 70-90 thread-seconds each, about 10^10.2 thread-seconds per branch. Closing them one
by one is out of reach; the node LP has to get much cheaper per node (most depth-2 nodes close on structure alone, the
cost sits in the few real LPs), or nodes have to be closed in classes.

## Desk rows (for reference)

| Row | Statement | State |
|---|---|---|
| L-meta-10024 | no cover by <= 13 rectangles | proved in Lean by lvndrpup (PR #20737) |
| L-meta-10027 | a cover by <= 18 rectangles exists | proved in Lean by JusLarsen (PR #15900) |
| L-meta-10025 | a cover by <= 15 rectangles exists | open conjecture; the desk asks for a refutation |
| L-meta-171528 | 25 points, five directions: no 13 maximal rectangles of area <= 44 with exactly four of area 44 | open; stated by coolman-377 (#153099); Lean proof submitted by michaelreaton (PR #222332, not merged) |

"No 14-cover" is not a desk row; it is the first step towards refuting L-meta-10025.
