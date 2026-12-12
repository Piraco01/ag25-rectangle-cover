# Open tasks NOT covered by the work split (updated 2026-12-12)

The split (05-split-proposal.md) covers the search and LP pieces. Everything below is also needed and is free for
anyone to take; please say in the megathread if you start one.

## Proofs and Lean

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
1a. **Next Lean case: largest area 49 with exactly one 7 × 7** (2 branches; closed by certificate cap49_a1_k14.json,
    but at total area ≥ 663). Step 1 **DONE 2026-12-11**: it closes at total area ≥ 662 (certificates/whole_case/cap49_a1_k14_x62.json,
    sha16 36eead90e8ba10b1, 54.085139 < 55, VALID; tampered copies rejected; cert14.py v4). Step 2: the area-48 pipeline with the new certificate (classification for areas up to 49, the
    one-7 × 7 class, chunked kernel checks). If it does not close at 662, it needs item 2 (floor 663) first.
1b. Lean for largest area 49 with 10 to 14 rectangles of area 49: rests on floor 669 (item 2); re-certifying at 662
    probably fails (bounds up to 54.99 at 669).
2. Lean for the area floor 663 (michaelreaton's floors are outside the Lean proof of L-meta-171528) and later 669. For
   area 48 it is not needed: the case also closes at xmin 0 (2026-12-11), and our Lean frame gives xmin 62 by itself.
3. Lean for the per-line score bounds g: **done** for K = 14 (stage 2 of AG25_Frame.lean: point scores class-aware, line
   scores g_col); derivation in maths/frame14-maths-L-meta-10025.md.
4. Lean for the symmetric case (cone): today the proof is the search log plus the engine.
5. A Lean statement of "no 14-cover" (not a desk row today; twin of L-meta-10024).
6. SAT / cube-and-conquer with LRAT proofs as a Lean-checkable route for the search pieces.

## Tools

7. Probe C (area 49 by node LPs below the engine's nodes). **Done so far:** depths 1 and 2 (2026-12-10: about 97% of
   the weight closes two levels down) and **depth 3 (2026-12-12): every sampled node closes, 768 of 768 node LPs, all
   certificates verified** (certificates/probeC_d3, anchor probeC-depth3). **Gains 2026-12-12:** node LP v7 (bitwise
   pricing, 2.7× faster pricing, same answers); a shortcut store (node LP results by canonical key, reused certificates
   re-checked exactly; a replay runs 19× faster); anchors (09-anchors.md: results re-checked from their certificates, never
   re-run). **Still needed:** the node count, about 10^8.3 per branch at depth 2 and 10^12 at depth 3, is far out of reach
   one node at a time (about 5.5 thread-seconds per node LP at depth 3). Open, anyone welcome:
   7b. close nodes in **classes**: an argument or certificate that covers a whole subtree or a family of nodes at once
       (for example by the shapes the fixed rectangles leave, rather than the rectangles themselves);
   7c. **certificate transfer**: a certificate often still closes a related node (tested: one closed its parent node,
       recomputed bound 54.04 < 55); try neighbours' certificates before solving; **WIP (coolman-377, pilot on the benchmark; 2026-12-12)**;
   7d. a cheaper LP solve: after v7 the HiGHS solve is about 85% of node time (warm starts from the parent's columns);
   7e. a bitwise pass on the search engine itself (ideas in the work log: bit-sliced counters in the lag bound).
7a. **Open (nobody on it now)** Engine crash: with the bounds file and several threads, full_minbare crashes about 1 run in 20 (heap corruption)
   before printing a result. Not seen without the bounds file or on one thread. Find the race; until then re-check
   search logs made with the bounds file by a second run.
8. Port the last single-thread Python parts: verify14.py's Python path (the C++ path is the default), collect.py and
   cone.py (no cores file), the CP-SAT scripts (fixed worker count).
9. Retire lp14mt.py (Python master) for nodelp with nothing fixed (done for the floor runs; caps 48-50 match exactly).
10. chk14: re-read the cores file during a run (it reads it once).
11. Audit: full_branch.py timing, roombound.py priority.
12. Independent review of every tool by someone who did not write it; please report leaks and fixes.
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

## Write-up

12d. **Layer-stack shape of covers (queue rank 4: after closing area 48 in Lean, the new hub proposal and the two
    small floor checks of 12b).** Nerve of a cover (rectangles, overlapping pairs, triples, ...) and its holes, with
    persistence over layers 1..K. Cheap first test: the 702 real covers and the best covers at q = 3, 4, 5. Goal: a
    construction recipe across orders q (upper side of the conjecture, and a growing family for 12c); a long shot: a
    non-area lower-bound obstruction. Needs Piraco01's yes to run. Ranked above the parked search work because it is
    minutes of computing and feeds the hub's request for a growing family.
13. A paper of all findings and methods, including what did not work (the "no gain" list in 04-priority-list.md):
    paper/paper.md, kept current with every result (last update 2026-12-11); final version waits for its authors.
14. Keep the megathread status table current.

## Repo management (Piraco01/ag25-rectangle-cover), one bundle, started 2026-12-10

15. Repo management, all at once when the user says go:
    - a. **Done except the LP tools:** LICENSE (Apache-2.0) and NOTICE.md are in; the tools adapted from michaelreaton's
      toolkit and the paper are exceptions until michaelreaton (tools) and all authors (paper) agree. Ask michaelreaton
      (the message is a post, so it needs the user's yes).
    - b. CITATION.cff with the four authors (Piraco01, michaelreaton, coolman-377, Claude), for GitHub's "Cite" button.
    - c. **Done (2026-12-11):** post texts in posts/ (with the posting log), INDEX.md lists every file, maths/ holds
      the derivation, every certificate is stored and re-checked (certificates/README.md).
    - d. Settings: wiki off, topics (lean4, combinatorics, linear-programming), README line: questions go to the megathread.
    - e. Tags: v1 for the posted state; a new tag at each milestone (a closed case, the cap-50 results).
    - f. Watch issues and pull requests at each report; every reply is shown to the user before posting.
    - g. **Done:** CONTRIBUTING.md (pull requests, contrib/<handle>/ folders, what to include, Apache-2.0 inbound, review).
