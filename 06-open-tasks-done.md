# Finished open-task items (archive)

Moved here from 06-open-tasks.md on 2026-12-12 (Piraco01: "Yes, trim it"), word for word, with their old numbers. What is
still open from each one is in 06-open-tasks.md under the same number. History: git log of 06-open-tasks.md.

00. **Hub proposals (2026-12-11):** P2 the residual frame for general q (550a775de651, `--mine`) and P3
    no 14-cover with its cut plan (6f50162db2c1): **DECLINED** (over the 30-minute cap, three pieces open). The owner
    invited each open piece as its own closed statement: **sent 2026-12-11** as P4 largest 50 (bd1375ee0d4a), P5 largest
    54 (a44b2166fa98), P6 area 49 with 2-9 (1adc473538f0), not `--mine`. **Status 21:00 UTC: P2, P4, P5 and P6 have left the direction task's pending list (the task is now
    closed to takes, `open: false`) without being declined or adopted**; newer proposals by others are listed there.
    2026-12-12: the hub gives the reason for all four: "expired, not adopted: its task was settled without it".
    So none of the four will get an owner's decision; re-sending needs a task that takes them and Piraco01's yes. The
    megathread is updated after the outcome (Piraco01).
    coolman-377's PR #3 (area floor 676): **merged 2026-12-11** (reviewed: checksums match, scripts read, not run).

0. **FIRST (moved up by Piraco01, 2026-12-11): rebuild the Lean proofs as separate pieces for OpenGoat v2**, so each
   author is credited and cited for their own piece (lizthegrey on Discord: the new mechanism imports proofs piece by
   piece and gives credit/citation for depending on another piece, but the whole hierarchy has to be re-created in v2).
   Pieces, bottom up: the residual frame (general q), the area floors (michaelreaton's 663; coolman-377's), each case
   (area 48, then area 49 with one 7 × 7) importing them, and the no-14-cover theorem on top. Step 1 (read-only): learn
   how v2 imports and cites a piece (og, hub docs) before writing more Lean, so area 49 is built as pieces from the
   start. Nothing is submitted by Piraco01 (proofs go to each case's author); the Lean stays in the private repo.
   **Step 1 done 2026-12-11** (read og's source and the hub's rules; nothing sent): a proved piece becomes a module
   `OG.S<hash>`; another proof cites it by importing it, if the task's owner linked it; each piece's solver earns its
   price, a cutter 10 percent. L-meta-10025 has no task on the v2 hub, so pieces would need proposals (held). Next: build
   the Lean in piece shape now (one closed statement per file, pieces linked only through statements).

1. A Lean checker for our certificate format (chk14 / chk14node logic), or Lean proofs of single certificates.
   **Area-48 case (P1): PROVED in Lean 2026-12-11.** Built in stages (see lean-feasibility). Stages 1-3 done: the residual
   frame on the 25 × 30 board, the per-point / per-line scores of any 14-cover with the class-aware point bound, and the
   excess caps for area ≤ 48 (AG25_Frame.lean, no `sorry`; held privately). Stage 4 is split (lean/LEAN-METHOD.md §7): 4a certificate
   as data + kernel checks (done), 4b point bound and score link (done; whole file now 825 s, peak 9.55 GB), 4c heavy cells, 4d completeness and the sum (**DONE 2026-12-11**: the complete one-file proof of the hub statement no_cover14_largest48, lean/ours/AG25_NoCover14_Largest48.lean, passes check_lean, 698 s, 8.02 GB; tamper tests fail as they should; review of statement and trust surface done); then the area
   window and the final statement. The proof will use the certificate at total area ≥ 662 (whole_case/cap48_k14_x62.json),
   the floor the Lean frame proves itself. **Memory (2026-12-11): was 17.7 GB, over the judge's 12 GB; with
   the 662 certificate in 16 kernel chunks the file passes at 9.55 GB and 825 s; with narrow imports 7.87 GB and 515 s.** Big
   certificates into several files before submission; check_lean.py now reports peak memory and fails above 12 GB. This grows with the higher levels (areas 49, 50). Note: the area-48 certificate is tight to the last digit, so the C++ fast path
   (rounds the base down) rejects it and the exact path accepts it (53.38 < 55); Lean uses exact fractions. Method, practices and dictionary: lean/LEAN-METHOD.md.

3. Lean for the per-line score bounds g: **done** for K = 14 (stage 2 of AG25_Frame.lean: point scores class-aware, line
   scores g_col); derivation in maths/frame14-maths-L-meta-10025.md.

12a. **verify14.py wrapper bugs** (found by motoki317, 2026-12-11, reproduced by coolman-377): restrict the engine to
    `cpp` or `py` before any check, and exit nonzero whenever validation fails; then tamper-test and re-check every
    certificate. **Done 2026-12-11** (verify14.py v3; all 8 whole-case certificates VALID again).

12b. coolman-377's PR #1 (area floor 673), PR #2 (675) and PR #3 (676): **all merged 2026-12-11** (contrib/coolman-377/).
    670 is now reproduced with our own LP (certificates/floor670/, 2026-12-11). Open: re-derive 671-676 with our own LP
    if we want them as premises.
    Note (2026-12-11): our LP has only been run up to 669 (hardest case, area 54 at total area 668: 54.81, margin 0.19);
    670+ needs ingredients ours lacks (rectangle-pair inequalities, the >= 21 odd-excess cells rule, the shape-pair table,
    exact histogram grouping), so "ours is faster" is not established. Two small checks (done 2026-12-11 on Piraco01's yes):
    (a) **our LP closes area 54 at total area 669**: node LP v6 whole case, window X = 69 only (premise our floor 669),
    10 threads, 1,587 s: certified bound 54.807547 < 55, VERIFIED by chk14node (certificates/floor669_cap54/; a copy
    with the window widened to 668 is rejected at 62.03). So the hardest case at 668 also closes at 669; a full floor 670
    of our own would also need caps 48, 49 and 50 at 669 (not run). (b) coolman-377's replay scripts, read not run: at
    most 3 checks at once, each single-thread Python plus single-thread C++; no network, no deletes; no timings logged.

12c. **PROVED in Lean 2026-12-11; PROPOSED to the hub 2026-12-11 (proposal 550a775de651, `--mine`, after Piraco01: "you can propose the tasks to opengoat hub"; dropped from the pending list without a decision, see item 00)**. Earlier: not sent (Piraco01: "dont send to hub please"): `affine_frame` in
    AffineFrame_GeneralQ.lean (held privately since 2026-12-11; see lean/ours/PROOFS-HELD-PRIVATELY.md), every finite field, PASS 25 s / 3.43 GB, tamper tests passed.
    Earlier plan: **Next hub proposal (the owner's own suggestion): the residual frame for general q**, as one self-contained
    Mathlib statement (points and lines of AG(2, q) as vectors with Gram matrix qI; a K-cover has rank ≤ K; the residual
    bound per side). The owner: "Send that and it is read the round it arrives." Our q = 5 frame (AG25_Frame.lean,
    stage 1) is the template. Sending needs Piraco01's yes. History: proposal f0aedbe108f730d3 (area 48) was
    DECLINED 16:00 (one finite case of a fixed matrix; ~8 GB proof beyond a statement row). Earlier: **SENT 2026-12-11 as proposal f0aedbe108f730d3** (area 48, Lean statement inline, `--mine`). Watch for adoption:
    then hand in AG25_NoCover14_Largest48.lean with og submit within 30 minutes (check that the task's
    statement and namespace match the file first). Original note: **A new hub proposal** (the four of 2026-12-10 were declined; reasons in 02-status.md): one closed, Mathlib-only
    statement with its Lean proof in the proposal text, framed for the family of affine planes (for example a cover
    floor that grows with q). Candidate: the area-48 case once its single-file check passes. Sending needs Piraco01's yes.

    - a. **Done except the LP tools:** LICENSE (Apache-2.0) and NOTICE.md are in; the tools adapted from michaelreaton's
      toolkit and the paper are exceptions until michaelreaton (tools) and all authors (paper) agree. Ask michaelreaton
      (the message is a post, so it needs the user's yes).

    - c. **Done (2026-12-11):** post texts in posts/ (with the posting log), INDEX.md lists every file, maths/ holds
      the derivation, every certificate is stored and re-checked (certificates/README.md).

    - g. **Done:** CONTRIBUTING.md (pull requests, contrib/<handle>/ folders, what to include, Apache-2.0 inbound, review).

## Priority table of 12-12, superseded 2026-12-13 (kept word for word)

### Priority order (Piraco01 with Claude, 2026-12-12)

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
