# Open tasks and the work split (trimmed 2026-12-12; the split merged in the same day)

Only what is still open. Finished items, word for word with their history, are in
[06-open-tasks-done.md](06-open-tasks-done.md); item numbers are kept, so older links still match. The split
of the search and LP pieces is the section "Work split" below (merged in from 05-split-proposal.md). Everything here is free for anyone to take; please say in the
megathread if you start one. Floors: 02-status.md, "Floors at a glance".

## Work split: the search and LP pieces

(Merged in from 05-split-proposal.md on 2026-12-12, word for word, with a status note after the table.)

This is a proposal, not a claim: we claim no case or area. Items marked **WIP (Piraco01)** are running on our side right now, so you can avoid duplicating them. Please mark your own long runs the same way, **WIP (your-handle)**, in the megathread or in 02-status.md (see CONTRIBUTING.md). Anyone can take any piece. Please say in the megathread
which piece you are running, so two teams don't do the same work, and post what you find, closed or not. We keep working
on the pieces too.

### Why it splits well

Every piece is defined by its path: the case (largest area c, number a of that area), the anchor, and the rectangles
fixed below it. A piece is done when either the search under it finishes (log lines) or each node in it has an exact
certificate that the checker accepts. Pieces don't overlap, so the results add up, and anyone can re-check anyone's
piece with the same tools.

### The pieces

| Piece | What | Tools | Size (what we know) |
|---|---|---|---|
| P1 | area 49, a = 2: nodes 2 levels below the anchor in b49_0 and b49_1, each closed by node LP + certificate | full_minbare (export), nodelp, chk14node | sample at floor 663: 140 of 144 nodes close at depths 1-3; engine nodes about 10^4.1 at depth 1 and 10^8.3 at depth 2; Probe C (done 2026-12-10) measured the closed share at floor 669 |
| P2 | area 49, a = 3 .. 9 (a = 10 .. 14 are closed at floor 669) | as P1 | whole-case LP at floor 669: 55.44 .. 56.35; included in Probe C (done; see 02-status.md) |
| P3 | area 50, three branches | as P1 | coolman-377 is working from the cap-49 side; we hold back to avoid duplication; our whole-case LPs at floor 669 are halted (a = 1 .. 4 open, a = 5 and 6 undecided, a = 7 .. 14 not run; certificates/floor669_cap50/) |
| P4 | area 54, one branch | as P1 | too large as a whole case at floor 669; node route not started |
| P5 | floor 669, independent checks | nodelp (whole case, XMAX 68), chk14node | done by us for all four caps (54: 54.8068 < 55) |
| P6 | re-check of any closed piece | chk14, chk14node, the engine logs | every certificate file is small; checking is minutes |

**Where the pieces stand (2026-12-12; details in 02-status.md):** P1 and P2 moved to coolman-377's shape-profile route:
area 49, a = 2..9, at floor 669: 8,614 of 8,647 profiles closed with exact certificates, 33 open (results/b49_cuts669).
P3 (area 50) is item 2 of the agreed queue: 120,849 profiles at floor 679 (92,921 at floor 680), full run under way. P4 (area 54; a = 9..11 closed by coolman-377 only up to total areas 665 / 670 / 678,
higher totals open, 250,488 inventories at floor 680): 8,625,783 profiles at floor 679 without them, needs a pre-filter first; coolman-377 runs SAT pilots there.
P5 done. P6 open to anyone.

**Coming: work packets** ([11-work-packets.md](11-work-packets.md), design 2026-12-12, not built yet): the pieces
below become claimable packets with a lease, a fixed check and a ledger per case. Until the tools exist, report as
below.

### How to report a piece

One reply in the megathread with: the piece (case, anchor, path), the tool versions (sha16 of each source), the
certificate files or logs, the checker's output, and the run time and cores used. Results that are search only (no
certificate) are welcome too; just say so.

### The same frame for 15, 16, 17

Nothing above is specific to 14: K is a parameter of every tool. Once 14 is settled, the same split, with the
floor and the case list for K = 15, is how a refutation of L-meta-10025 (no 15-cover) can be shared out.

## Priority order (Piraco01 with Claude, 2026-12-12)

**Goal: no 15-cover** (that refutes L-meta-10025). No 14-cover is the first step and the proving ground: a method
that closes 14 only by brute force will not survive at 15, where the floor drops (657 for K = 15) and the LP margins
shrink. So rank 1 is chosen because it is the kind of method that can scale to 15.

The cases themselves (area 49 a = 2..9, area 50, area 54) are in the split ("Work split" below). Constant-factor
speed-ups come last: by SEARCH-METHOD.md they do not bring 10^12 nodes into reach.

Machine: 12 logical cores, 32 GB RAM, CPU only (no GPU). Two kinds of load: **CPU** jobs (search, node LPs) want
all 11 free cores, so run one at a time; a **Lean** check uses one core but up to 12 GB, so at most one at a time, and it
can run beside a CPU job only with that job's cores lowered by one. "Desk" = writing and thinking, no heavy load.
Run times are estimates from our own logs unless marked unknown.
Done 2026-12-12: q = 4, k(4) = 11 (results/q4/; was rank 1); and later the same day **k(4) >= 11 with exact
certificates** by the profile route ported to any q (certificates/q4_k10_profiles, anchor q4-k10-profiles).

**Plan for 15 (2026-12-12): [10-plan-15.md](10-plan-15.md)** (desk plan; P0 = finishing 14 with the cuts below).

**Agreed queue (Piraco01, 2026-12-12):** item 5 (q = 4 proof log): DONE, except 7g below; then item 3 (stronger
profile LP: coolman-377's degree >= 3 and saturated-pair cuts; first measure: their 15 open floor-679 profiles and our
161 open floor-669 profiles, now with local count caps); then item 2 (area 50 / 54 profiles at floor 679); then item 4
(Lean environment gate, LEAN-METHOD 7a+). Item 1 (our own area-49 count at floor 679) waits for coolman-377's list,
which arrived 12-12 (discussioncomment-20342083), so it can start after item 3.

| Rank | Item | Why now | Needs (hardware / software) | Est. run time |
|---|---|---|---|---|
| 1 | item 2: area 50 / 54 profiles at floor 679 (coolman-377's profile casework; nodelp v12 / chk14node v6) | next in the agreed queue; item 3 is paused | CPU 10 cores; Python only lists profiles | sized 12-12: area 50 has 120,849 profiles (a = 1..14), about 9 h at the area-49 rate of 0.27 s each; area 54 (a = 1..8, 12..14) has 8,625,783, about 27 days at that rate, so it needs a cheaper pre-filter or another method first. **Split done 12-12** (results/item2_split679: area 50 in 120,849 profiles, files in the repo; area 54 in 8,625,783, case lines only). **Timing sample done 12-12** (results/item2_sample679): area 50: 183 of 210 closed and verified, about 6-7 h for all 120,849 (about 18,600 would stay open); area 54: one case did not finish setting up in 25 min. Boxes of profiles (nodelp v16 / chk14node v9) tested 12-12: sound, but slower than single profiles and no help for the area-54 setup (results/boxes_q4test). Next for area 54: a narrower case split (e.g. by how many small shapes are used) so each case sets up quickly. Layer-stack measurement 12d done (results/stack12d). Cut options 1, 2, 4 tried 12-12 (results/cuts_options_1212): overlap rows implied by the histogram matching; floor 680 out of reach for our LP (13 cases open at 679); rounding cuts cannot close 10 of the 33, inconclusive on 23 (would need branch-and-price). Left: ones row per shape pair (not built). Split posted (discussioncomment-20346920) |
| 1b | 7b close area-49 profiles (item 3: stronger profile LP) | PAUSED 12-12: 33 open at floor 669, 14 of coolman-377's at 679; v13, v14, v15 cuts gave nothing; waits for coolman-377's answer to post 19 | desk, then CPU 10 cores | seconds per measure |
| 2 | 1a Lean: area 49 with one 7 × 7 | certificate and pipeline both exist: a sure next piece | Lean 4.36 + Mathlib: 1 core, 8-10 GB (cap 12) | writing about 1 session; each full check 10-15 min (area 48: 825 s, 9.55 GB) |
| 3 | 2 Lean: floor 663, then 669 | unlocks 1b and every piece above floor 662 | Lean: 1 core, unknown memory (the DP over excess allocations is the heavy part) | unknown until sized; likely several checks of 10-15 min |
| 4 | 7a engine crash | the correctness of search logs made with the bounds file | CPU 10 cores, full_minbare + bounds file; no memory checker installed (would need its own yes) | hours: about 1 crash in 20 runs, so 20-40 runs to reproduce |
| 5 | 1b Lean: area 49 with 10 to 14 of area 49 | after 2 | Lean: as 1a | as 1a, after 2 |
| 6 | 12 independent review of the tools | before anything rests on them in a submission | someone else; nothing on this machine | theirs |
| 7 | 12b our own floors 671+ | only if a case needs them as premises | desk (new constraint families), then CPU 10 cores, nodelp | days of coding; area 54 alone took 1,587 s on 10 threads at 669 |
| 8 | 7d, 7e cheaper LP, bitwise engine | constant factors | desk, then CPU 4-10 cores for the benchmark | a day of coding each; benchmark about 5 min |
| 9 | 8 to 11 small ports and audits | housekeeping | 1 core, minutes | an hour or two in all |
| queued (yes 12-12) | symsearch at q = 7 and 8: GF(7/8/9) arithmetic, wider masks, large-rectangle pools; symmetric covers as upper bounds / data points for the conjecture (after the q = 5 K = 16 scaling run) | k(7), k(8) data; even recipe 2q + 3 at q = 8 | desk half a day, then CPU 1-3 cores | minutes per run once built |
| agreed 12-12 (later, engine session) | chk14node v7: parallel across certificates (work queue), cached per-case facts; v6 runs at ~1.6 busy cores (a = 10 check 48 min). Needs identical verdicts on every published certificate, tamper tests, CHANGELOG/VERSIONS | faster exact checks |
| **done 2026-12-13** (proposed by coolman-377, 12-12 20:39, and motoki317) | test the shape-pair ones row (nodelp v18 / chk14node v10) on coolman-377's nine area-49 profiles at floor 680 | none of the nine closes; on our 33 open at floor 669 it closes 1 (8,615 of 8,647); tests passed (real covers, old certificates, tampers); results/v18_shape_pair_1213 |
| **next for area 50** (coolman-377, 12-12 20:39; on the list again 12-13) | area 50: filter the not-run and open profiles to floor 680 (census 120,849 -> 92,921, coolman-377's count and their verified floor 680) before resuming; the run is halted, so no running job changes. Then v18 on what is left | fewer profiles per case |
| proposed (motoki317, #37904, 12-13 00:15) | the nine undecided symmetry cases (prime-order forms) of motoki317's symmetric search: decide each with the symmetric engine and a checked certificate. Keep these results apart from area 50 and the open area-54 ranges (motoki317's advice) | rules out more symmetric 15-covers; asymmetric ones stay open |
| queued ideas (user, 12-13) | compression ideas that cut nodes (maths/compression-ideas.md): canonical forms at every level, transposition and subsumption tables, nogood learning, ZDDs, fail-first branching, fold types (prime-order quotients), resume checkpoints, smaller certificates and proofs. First to test: tables + resume + fail-first, then nogoods; estimates first, each run needs a yes | fewer nodes; no lost work on a halt |
| agreed 12-13 (user) | engine session: planted 4:4,1:2 control rerun, then the full ctl18 control; any engine post or result claim is validated by the main session first | turns cone 13-15 from PENDING into a claim |
| open (scope check 12-12) | area 54 with a = 9, 10, 11 above total areas 665 / 670 / 678: back on the open list (250,488 inventories at floor 680, coolman-377's count); no exclusion yet | closes the area-54 split ledger |
| in progress (engine session, 12-12/13) | symmetric engine v2 (symv2; symmetric search on this problem is motoki317's idea, #37904): cone 13 / 14 / 15 'no' answers pending its independent checker fix and the 18-cover positive control; then the 1,335+ open area-50 profiles (with Fabnil's antichain / collinearity pruning), the cut-testing harness, memory / cache measurements, chk14node v7 | certified symmetric results; help on open profiles |
| goal (12-13) | close no-14 on our own machine with our own tools and lessons (no rented or cloud compute); results and credit shared here as before | independent close |
| watch | 7c (coolman-377's pilot), 0 (waits for a hub task) | others first | nothing here | - |
| ongoing | 13 paper, 14 megathread table | with every result | desk | minutes per result |
| on Piraco01's word | 12d layer-stack shape, 15 repo management | need a yes | 12d: 1-2 cores, Python, minutes; 15: desk | 12d minutes; 15 about an hour |
| parked | 4, 5, 6 | no route yet | - | - |

**Safe in parallel:** one CPU job + desk work; one CPU job (cores 10) + one Lean check; never two CPU jobs or two Lean
checks. Lower or raise a CPU job with its live cores file.

## Proofs and Lean

0. **Lean as separate pieces** (one closed statement per file, linked only through statements; private repo
   Piraco01/ag25-lean; nothing submitted by us, proofs go to each case's author). Done: frame (general q), floor 662,
   the cut, Largest 48, Shape. Open: the pieces still marked open in 02-status.md (largest 49, 50, 54) and the
   no-14-cover top. Hub proposals: all expired unadopted (archive item 00); re-sending needs a task that takes them and
   Piraco01's yes.
1a. **Next Lean case: largest area 49 with exactly one 7 × 7.** Step 1 done (closes at total area ≥ 662:
    certificates/whole_case/cap49_a1_k14_x62.json, 54.085139 < 55, VALID). Step 2: the area-48 pipeline with this
    certificate (classification for areas up to 49, the one-7 × 7 class, chunked kernel checks).
1b. Lean for largest area 49 with 10 to 14 rectangles of area 49: rests on floor 669 (item 2).
2. Lean for the area floor 663 (michaelreaton's floors are outside the Lean proof of L-meta-171528), later 669.
4. Lean for the symmetric case (cone): today the proof is the search log plus the engine.
5. A Lean statement of "no 14-cover" (twin of L-meta-10024).
6. SAT / cube-and-conquer with LRAT proofs as a Lean-checkable route for the search pieces.

## Tools

7. **Probe C** (area 49 by node LPs below the engine's nodes). Depth 3 closes every sampled node (768 of 768,
   certificates/probeC_d3). Blocker: about 10^8.3 nodes per branch at depth 2 and 10^12 at depth 3, about 5.5
   thread-seconds per node LP. Open:
   7b. close nodes in **classes** (one certificate or argument for a whole family of nodes); **12-12: by coolman-377's
       shape profiles** (one pinned-count LP per profile): at our floor 669, 8,486 of 8,647 area-49 profiles closed,
       161 open (certificates/b49_profiles_669); splitting them by placements measured 12-12: depth 1
       closes 0 of 322, depth 2 would be about 1.3 million LPs with most staying open (results/b49_split669): needs a
       class-wise argument or a stronger LP; **12-12 later: local count caps (coolman-377's suggestion, nodelp v10 /
       chk14node v4)**: on coolman-377's 26 floor-679 profiles 11 close (5 of their 20 open: ids 5, 7, 14, 16, 24), 15 open
       (results/b49_coolman679); our 161 open floor-669 profiles: 111 close, 50 open (results/b49_cap669). **12-12 later: coolman-377's degree
       rule and saturated-pair cut DONE (nodelp v12 / chk14node v6; premises computed from the board, saturation per third
       shape)**: floor 669 open 50 -> **33** (results/b49_cuts669), coolman-377's 679 set 15 -> **14**. On the 33, the pair rows alone lower the true LP optimum by
       0 to 1.023 (20 of 33 move); the degree rule alone moves none. Tried 12-12, no gain: degree-4 saturated pairs (v13),
       cross-shore pair rows (v14), triple rows (v15: M3 = smallest pair M on every triple). **Item 3 paused 12-12**: asked
       coolman-377 for certificates closing their 14 (post 19, discussioncomment-20343396); resume on their answer. Next: item 2. Earlier plan text (kept):
       add degree >= 3 on both shores and the saturated-pair cut T + (M-1)S <= MN (per shape pair and shore; coefficients
       from the local shape counts) to nodelp, with the same rules in the exact checker; measure on the 15 and the 161;
   7c. **certificate transfer** (a certificate closed its parent node, 54.04 < 55): **WIP, coolman-377's pilot (12-12)**;
   7f. **q = 4 proof log** (coolman-377's suggestion, 12-12): run the plain covering model with "at most 10 rectangles"
       in a solver that writes a checkable infeasibility proof, so others can verify k(4) >= 11 without our search;
       **12-12: VIPR route built (m4, GMP, viprchk; tools/q4/EXTERNAL-TOOLS.md) and measured: plain LP branch and bound
       closes no leaf in 20,000 nodes (root LP 8.36); with the orbit cases fixed outside the log (q4vipr v2) case A still
       closes none and B1 8 in 20,000. Parked: an LP tree is the wrong engine here; open routes: VeriPB with certified
       symmetry breaking, or a log of our own combinatorial search;**
       **12-12 later: DONE by another route.** The profile casework with the node LP, ported to any q (nodelp v10,
       chk14node v4, local count caps), closes all 15,203 profiles for 10 rectangles in 16 s; every certificate verified
       exactly, list complete (q4complete.py); anchor q4-k10-profiles. Open: the general-q frame derivation as a
       written proof (or in Lean), so the result rests only on checked steps;
   7g. **general-q score step as a written proof** (from the frame inequality, proved for every finite field in Lean as
       `affine_frame`, held privately, to the per-point / per-line scores, excess caps and class packing the LP uses at
       general q): today derived in maths/frame14 "General q" and checked in exact rationals on q = 4 and 5; k(4) = 11
       rests on it. Desk, then possibly Lean (1 core, memory unknown).
   7d. a cheaper LP solve (HiGHS is about 85% of node time after v7; warm starts from the parent's columns);
   7e. a bitwise pass on the search engine (bit-sliced counters in the lag bound).
7a. **Engine crash** (nobody on it): with the bounds file and several threads, full_minbare crashes about 1 run in 20
    (heap corruption). Find the race; until then re-check such search logs by a second run.
8. Port the last single-thread Python parts: verify14.py's Python path, collect.py and cone.py (no cores file), the
   CP-SAT scripts (fixed worker count).
9. Retire lp14mt.py (Python master) for nodelp with nothing fixed.
10. chk14: re-read the cores file during a run (it reads it once).
11. Audit: full_branch.py timing, roombound.py priority.
12. Independent review of every tool by someone who did not write it; please report leaks and fixes.
12b. Re-derive floors 671 and up with our own LP, if we want them as premises (ours is run up to 669/670; 671+ needs
    rectangle-pair inequalities, the ≥ 21 odd-excess cells rule, the shape-pair table, exact histogram grouping).

## Write-up

12d. **Layer-stack shape of covers**: nerve of a cover and its holes over layers 1..K; first test on the real covers
    and best covers at q = 3, 4, 5. Minutes of computing; needs Piraco01's yes.
13. The paper of all findings and methods (paper/paper.md), kept current; final version waits for its authors.
14. Keep the megathread status table current.

## Repo management (Piraco01/ag25-rectangle-cover)

15. When Piraco01 says go:
    - a. Ask michaelreaton about the licence for the LP tools adapted from his toolkit (a post: needs Piraco01's yes).
    - b. CITATION.cff with the four authors (Piraco01, michaelreaton, coolman-377, Claude).
    - d. Settings: wiki off, topics (lean4, combinatorics, linear-programming), README line: questions go to the megathread.
    - e. Tags: v1 for the posted state; a new tag at each milestone.
    - f. Watch issues and pull requests at each report; every reply is shown to Piraco01 before posting.
