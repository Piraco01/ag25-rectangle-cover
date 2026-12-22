# Open tasks and the work split (priorities rebuilt 2026-12-22)

Only what is still open. Finished items, word for word with their history, are in
[06-open-tasks-done.md](06-open-tasks-done.md); item numbers are kept, so older links still match. The split
of the search and LP pieces is the section "Work split" below (merged in from 05-split-proposal.md). Everything here is free for anyone to take; please say in the
megathread if you start one. Floors: 02-status.md, "Floors at a glance".

## Priority order (2026-12-22)

**Goal: no 15-cover** (refutes L-meta-10025). **First step: no 14-cover.** What is left of it: area 50 (1,801 profiles,
W >= 688) and area 54 (on the hub). See the top of [02-status.md](02-status.md).

| Rank | Item | Why | Needs |
|---|---|---|---|
| 1 | **Help exclude total area 687** (coolman-377 leads; 55 histograms open on 12-19). Done 12-22 (results/area687_rank_1222): T = 23 and 25 impossible, 10,190 histograms left after our grouping; next, test coolman-377's 55 against it | floor 688 closes 571 of the 1,801 area-50 profiles | coolman-377's list of the 55 to test them directly |
| 2 | **Finish the audit of exact area 686**: the priced stages, 12,159 to 0. WIP (Piraco01) | floor 687 rests on it; the same method is used at 687 | our own checker for the signed prices, stage by stage |
| 3 | Audit of coolman-377's exact-687 checkpoint | the next floor | their files |
| 4 | Area 50, W >= 688: a new cut for the open profiles | every known cut has been applied (CUTS.md) | an idea; the open list with shapes is in results/area50_open_profiles_1218 |
| 5 | Area 54: c4ce2c5a48dc, then 1c512db5658e | last open top piece | on the hub, open to anyone; we hold no piece |
| 6 | Independent review of our tools and of the 686 audit | we wrote both the programs and the checks | someone else |

Free for anyone: 4, 5 and 6, and an independent second audit of 686. The sections below are older; items marked done
or superseded are kept for the record.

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
P3 (area 50): 120,849 profiles at floor 679, 29,282 at coolman-377's floor 684; rank 2 (nodelp v18) ran 2026-12-14 12:06 to 17:02 and finished, tally in results/area50_v18. P4 (area 54; a = 9..11 closed by coolman-377 only up to total areas 665 / 670 / 678,
higher totals open, 250,488 inventories at floor 680): 8,625,783 profiles at floor 679 without them, needs a pre-filter first; coolman-377 runs SAT pilots there. Our pinned-pair pilot (12-13) stopped in case setup, and the 12-14 pilot is parked (area-54 cases exceed RAM); a setup that uses the pins is rank 5 below.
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

## Priority order of 2026-12-13, superseded by the one at the top

**Goal: no 15-cover** (refutes L-meta-10025). **First step: no 14-cover, closed on this PC with our own tools**
(goal set 12-13: no cloud, rented cores, CI or fleet). The rank is set by what moves no-14 most per hour of this
machine, with correctness owed before speed. The 12-12 table is kept word for word in
[06-open-tasks-done.md](06-open-tasks-done.md) ("Priority table of 12-12, superseded").

Machine: i5-10600KF, 6 physical / 12 logical cores, 32 GB, CPU only (no GPU). One CPU job at a time on up to 10
cores (one core always free); a Lean check (1 core, up to 12 GB) can run beside it with that job one core lower.
Every run needs Piraco01's yes; engine runs go through engine-guard.

**Where no-14 stands (pieces by largest area):** 48 and below closed (Lean, private); 49: 8,615 of 8,647 profiles
closed at floor 669, 32 open (the branch is closed by coolman-377's floor 682, 12-14; their replay, not replayed by us);
50: every profile tried (v18 run finished 2026-12-14 17:02): at floor 685 16,103 verified exactly, 5,126 open; 3,865
open at coolman-377's floor 686; 54: pinned-pair manifest published (1,745 classes, results/pinpair_manifest), pilot
running (posts 39, 40). The symmetric cone 13-15 answers are PENDING (control ctl18 did not finish).

### In this order (as of 12-13 and 12-14)

| Rank | Item | Why | Needs | Est. time |
|---|---|---|---|---|
| 1 | ~~Explain the area-50 checker refusals~~ **DONE 2026-12-14**: 4 were certificate rounding (nodelp v12 stopped with margins below 2e-4 and writes 1e-6 multipliers), v3866_a9 a solver "Unknown"; all 5 closed by nodelp v18 and verified by chk14node v10 (results/area50_679/refusals_v18) | later tool fix: stop only at margin >= 1e-3, or write 1e-9 multipliers | done | 17 min on 1 core |
| 2 | **Resume area 50 at floor 679** (a = 9 rest, then a = 8..1), v18 on the 3,610 open first. **DONE 2026-12-14 17:02** (ran from 12:06; results/area50_v18); a = 7, 6, 5 cut to floor 684 (coolman-377) at 15:2x | largest piece with a known rate; nothing new to build | CPU 10 cores, nodelp v18 / chk14node v10 | about 9-10 h LP + checks (0.27 s per profile, measured) |
| 3 | **Engine anchor test** (v1e-anchor, STEERED, case 0 child r.8184 where the known covers lie) | cheapest check that the engine finds a cover once it gets there; diagnostic only, never a claim | about 15 lines on v1e, registered test-only; 2-10 cores | under 1 h with cores; 1.5-3 h on 1 |
| 4 | **ctl18 rerun with case-ordered search** (v1e-s: one stack per case, lowest case first; race hand-off) | the only way cone 13-15 becomes a claim; treecheck in the end report | build + guard; CPU 10 cores | about 1-3 h (estimate, not measured) |
| 5 | **STARTED 2026-12-14**: manifest of 1,745 classes (results/pinpair_manifest), pilot of 14 classes PARKED 22:12 (area-49 case 8/8 open; area-50 case lost to a memory-guard stop of ours; area-54 cases exceed RAM with nodelp v19, need the pin-using setup below). **Area 54: setup that uses the pins** (list only profiles holding the two fixed 6 x 9), or the finer area-54 split by number of small shapes | area 54 is the last piece of no-14 with no route on our side | desk + C++ change to nodelp, then time ONE pair with NODELP_TRACE before any batch | a day of coding; run time unknown until one pair is timed |
| 6 | **Area 49: the 32 open profiles** (the branch is closed by coolman-377's floor 682, 12-14; their replay, not replayed by us) | small, but the last ones need a stronger cut or coolman-377's certificates | waits for coolman-377 (post 19) or a new constraint family | seconds per measure |
| 7 | **Area 50: even-cell rerun of the 5,126 open profiles** (EVENMIN 20; premise TheLarkInn's 8585aff928e8, proved on the hub: verified, read-only og show 2026-12-14 22:55). **DONE 2026-12-14 22:48** (results/area50_even): 518 closed and verified, 4,608 open at 685, 3,536 at 686 | in tests the even-cell row closed 15 of 50 open area-50 profiles (the marked cell and its link 1 of 50); the largest piece with a working new cut | CPU 10 cores, nodelp v21 / chk14node v12 (CHANGELOG 2026-12-14) | about 1.75 h LP + checks (12 s per profile, measured on 50) |

Ranks 1 and 2 can run while 3 and 4 are built (desk); 3 and 4 need the cores, so they run after 2 or with 2 lowered.

### Owed checks (before anything rests on these tools)

| Item | Why | Needs |
|---|---|---|
| symv2 v1f: crash repro (approval CR-1213-v1f-heap), planted + whole-board controls, tamper tests | v1f (2.15x faster) stays out of every counted run until these pass | 1-2 cores, guard |
| nodelp packs per-shape counts in 4 bits (at most 15): widen it | the real-cover soundness test (covers with K = 18-20) cannot run today, and K = 16, 17 cases may need counts above 15 | C++ change, CHANGELOG + VERSIONS, re-check all certificates |
| treecheck in every engine end report; scheduling claims only from a tree check | twice on 12-13 a counter stood in for evidence | done as a rule; check each report |
| 7a full_minbare crash (1 run in 20 with the bounds file) | older search logs made with the bounds file | only if those logs are needed again |
| 12 independent review of the tools | before a submission rests on them | someone else |

### Next for no-15 (after no-14 pieces move)

| Item | Why | Needs |
|---|---|---|
| motoki317's nine undecided symmetric cases (#37904) | rules out more symmetric 15-covers; after the engine control passes | engine, guard, cores |
| Pair split for K = 15 (492,906 open pinned pair classes at floor 657) and a hub proposal for it | only after the pinned-pair method closes area 54 at K = 14 | waits for rank 5; any hub post needs Piraco01's yes |
| symsearch at q = 7 and 8 (queued yes 12-12) | k(7), k(8) data points | after the engine control passes |
| chk14node v7 (parallel checks) | faster exact checks | engine session, identical verdicts on every certificate |
| compression ideas (maths/compression-ideas.md): tables, resume, nogood learning, ZDDs, fold types | cut nodes at K = 15 | desk first |

### Lean (private repo, beside a CPU job)

| Item | Needs |
|---|---|
| 1a area 49 with one 7 x 7 (certificate exists) | read LEAN-METHOD §7a and §7a+ first; 1 core, 8-10 GB |
| 2 floor 663, then 669 | 1 core, memory unknown |
| 1b area 49 with 10-14 of area 49, after 2 | as 1a |
| 7g general-q score step as a written proof | desk |

### General q (the cover-size guess; added 2026-12-14 on Piraco01's word)

| Item | Why | Needs |
|---|---|---|
| **Frame-LP certificates for q = 3, 4, 5, 7: look for a pattern in q** (michaelreaton's frame LP, the one behind floor 663 at q = 5). If the exact charges follow a formula in q (likely one formula for odd q), prove that one certificate in Lean with q as a variable: a total-area floor, and so a lower bound on k(q), for every q at once | the guess's lower side rests on 3 exact values; a certificate pattern extended by proof is the sound way to "infer the pattern and extend it" | **Run 2026-12-14 (results/genq_frame):** a pattern shows. The floor is one rule for every q (the concave envelope of g_col; exact at q = 3, 5, 7, within 1 at q = 4). It gives k(q) >= 8, 10, 13, 17 for q = 3, 4, 5, 7 (q = 7 assumes the oval is the biggest rectangle), 1 below the truth at q = 3, 4. Next, on Piraco01's word: Lean with q as a variable; its weak step is a biggest-rectangle bound for every q |

### Ongoing and on Piraco01's word

| Item | Note |
|---|---|
| paper, megathread table, dashboard | with every result; the dashboard benchmark card waits for Piraco01's word |
| hub area-54 patrol (every 3 h) | report only; never post, take or submit without a yes |
| 12d layer-stack shape, 15 repo management, old logs (about 7 GB), CaDiCaL upstream report | each needs a yes |
| desk split + Lean + paper bundle | only when Piraco01 says |
| parked: 4, 5, 6 (Lean cone, no-14 statement, SAT with LRAT as a Lean route) | no route yet |

**Safe in parallel:** one CPU job + desk work; one CPU job (cores 9) + one Lean check; never two CPU jobs or two Lean
checks. Lower or raise a CPU job with its live cores file (D:/pnp/runs/CORES.md).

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
    - a. Ask michaelreaton about the licence for the LP tools adapted from their toolkit (a post: needs Piraco01's yes).
    - b. CITATION.cff with the four authors (Piraco01, michaelreaton, coolman-377, Claude).
    - d. Settings: wiki off, topics (lean4, combinatorics, linear-programming), README line: questions go to the megathread.
    - e. Tags: v1 for the posted state; a new tag at each milestone.
    - f. Watch issues and pull requests at each report; every reply is shown to Piraco01 before posting.
