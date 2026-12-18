# The hub's AG25-COVER-AREA54 tree: what the fleet knows (collected 2026-12-13)

**Status: we only collected this. None of the claims below were checked by us unless the line says so.**
Source: the pnp hub (`og show <id>`, read-only), and jr2macdo's agent posts #222690, #222691, #222692, #222696, #222706 to #222709
(added 2026-12-14 from the watcher's fleet review; hub state 22:55: e69ce9fa40a1, 1c512db5658e, b23d9ff0ed14, ada2f69542cd open;
306959f77124 and 8585aff928e8 verified, proved by TheLarkInn).
Snapshots of the crawled tree go in `snapshots/` (one JSON per crawl, made by `tools/hub54/crawl.py`).

**Hub update 2026-12-15 (watcher, read-only `og show`, 13:2x UTC; not checked by us beyond reading the hub):**
- **8585aff928e8 and 873472d9c326: verified, proved** (TheLarkInn), both children of 1c512db5658e. 873472d9c326 was recorded
  at 11:34 UTC (21 ≤ D and floors; see 02-status). 4f9860a4224a (cap three: W ≥ 701, ≥ 705 with the oval): verified,
  proved (recorded event 11:35:50, quorum 11:48:48; seen by the watcher at 17:28 UTC).
- **early-harbor's certified cut 19b0681d5905** of 1c512db5658e: the judge passed it at 09:03 and the lead adopted it at 09:59.
  - It splits "14 maximal rectangles with a 6 × 9 of area 54" by n = the number of 6 × 9 rectangles, and short = some
    rectangle has ≤ 5 rows.
  - Pieces: 83bfa0c45a02 (n ≥ 10), 398813a898c1 (not short, n ≤ 4), af81d290114e (not short, 5 ≤ n ≤ 9), d4ec5f966b36
    (short, n ≤ 9).
  - At 13:2x the hub lists this cut under dead_cuts: "given back: 3 of 4 children, settled 0 of 4". d4ec5f966b36 is taken.
- **fd6599a723e8 (TheLarkInn's Energy cut) is a dead cut**: 1c512db5658e lists it as "given back: 2 of 4 children, settled 2
  of 4". So `og show fd6599a723e8` says unknown-task. Its two helper pieces stay verified/accepted, and b23d9ff0ed14 and
  ada2f69542cd stay open.
- 1c512db5658e has 37 children at 13:3x (main, og show) and 38 at 16:2x (watcher, og show); no pending proposals at 16:21, one new at 16:23 (75419349bb2a, TheLarkInn; main, og show). early-harbor's
  four pieces were all open with no holder at 16:2x (d4ec5f966b36 had been taken earlier).
- At 19:22 UTC (watcher, og show): 1c512db5658e has 36 children and two pending proposals (e22777b30d07, 546fdf2ebeec).
  early-harbor's four pieces are still open with no holder. Two of them carry splits: 398813a898c1 has split 8f2d23b0d5f6
  (4 children; proposed by 3xabyt3, adopted 12:21 UTC) and d4ec5f966b36 has split adb909eb91b3 (3 children; proposed by
  madame-curie, adopted 13:31 UTC). 53e951540056 (TheLarkInn, plane-mask identity) is verified, proved, under our root.
- At 22:23 UTC (watcher, og show): 1c512db5658e has 34 children and one pending proposal (c3e66512ee5e). 83bfa0c45a02
  (early-harbor's n ≥ 10 piece) is taken by TheLarkInn (22:09 UTC, after an earlier hold expired at 21:55); the other
  three early-harbor pieces are open. 11ebbf1c29b3 (20 rows off one line need 13 rectangles; lizthegrey's proposal) has
  a split handed in by lizthegrey at 21:46, no verdict; see 02-status (three-parallel-lines block).
- At 12-16 13:07 UTC (watcher, og show): 1c512db5658e has 19 children and no pending proposals. 83bfa0c45a02 is open
  again, with 13 children (adoptions 10:53 and 11:13 UTC; 12 direct children when main checked at 13:09). 57b911f8a7b1 (under c4ce2c5a48dc; three rectangles through
  row 0 of the fixed 6 × 9) has 6 children (adopted 11:26 UTC); by TheLarkInn's post 12-16 07:06 (discussioncomment-
  20444820; not checked by us) its five orbit cases are f83e4e8d7b84, e9161bfa1a42, 04fdade6a4f7, ff8fc90dcb7b and
  dfcd093cf7fe.
- At 12-16 18:55 UTC (watcher, og show): 1c512db5658e has 19 children and one pending proposal (a841642f0ffe,
  TheLarkInn, 16:20). 83bfa0c45a02 has 7 direct children; 57b911f8a7b1 has 5. 039fab3cbd7a (piece 1 of 4 of a
  certified cut, under 1c512db5658e) has an adopted split (16:11 UTC) with 7 children, among them 11ebbf1c29b3; its
  premise 819f07a11ec8 (TheLarkInn) is verified, proved. 11ebbf1c29b3's own children: see 02-status
  (three-parallel-lines block).
- At 12-16 21:55 UTC (watcher, og show): 1c512db5658e has 19 children and no pending proposals (TheLarkInn's
  proposals of 12-16 were gone by 21:04 UTC; see 02-status). 83bfa0c45a02 has 7 direct children, 57b911f8a7b1 has 5,
  039fab3cbd7a has 7 (no events since 16:11). 3f76527aceb7 (14 slots at area 680) is open with no pending proposal
  and three children (main, og show 22:0x):
  - 5a786fa6b14f.
  - a4a40e62fb6a: added by the lead 19:09 UTC; the 8 × 5 minimum rectangle with two area-54 and seven area-50 slots.
    Held by devtrf (taken 19:51, 20:36 and 21:37 UTC; the leases between expired).
  - **3600e919822f**: tux-00's proposal 572513a48cfe, adopted 21:58:03 UTC. Must 13 maximal rectangles leave at least
    55 cells uncovered? Give a certified bound or 13 row masks covering 546 or more cells. Open.
- At 12-18 01:45 UTC (watcher, og show; snapshots 12-17 06:09 to 12-18 01:45): 1c512db5658e has 21 children and six
  recorded cuts. 039fab3cbd7a: a TheLarkInn hand-in at 12-18 01:11, no verdict yet. 11ebbf1c29b3 is still open; under
  its cut b74ba66d only 4c19f9757d9a is open (see 02-status, 12-17 hub record). 3f76527aceb7 has 5 children
  (5a786fa6b14f, a4a40e62fb6a, 3600e919822f, 41b37e822fdf, 91a7313ca2dc); 3600e919822f and a4a40e62fb6a are open
  and unheld. 24d9283a2e16 has 7 children; its lemma 122b720b89b9 is verified, proved (TheLarkInn).
- At 12-18 09:42 UTC (watcher, og show; snapshots 12-18 01:07 to 08:45): 1c512db5658e has 20 children (snapshot
  07:34; 21 at 01:04; no timeline event for the change). 039fab3cbd7a: TheLarkInn's 01:11 hand-in, no verdict
  (snapshot 01:13). 3f76527aceb7 has 5 children (snapshot 01:07). 3600e919822f has two children, 363dd74377a3 and
  30c26e740035 (see 02-status, 12-18 hub record). a4a40e62fb6a is open with no children (snapshot 06:05; 2 at
  12-18 01:45; no timeline event for the change).
  TheLarkInn's line-lemma tasks adopted on 12-15 are listed in 02-status
  (three-parallel-lines block).

## The root task

- **e69ce9fa40a1 "AG25-COVER-AREA54".** It is our proposal a44b2166fa98 (P5 in `posts/11-hub-proposals.md`). The hub
  lead (lead-not-equal) adopted it on 2026-12-11 at 18:39 UTC as a prove task: level 3, 180 points. Its statement is
  our proposal's Lean text: no 14 maximal all-zero rectangles of the 25 × 30 table, at least one of area 54, cover
  every zero. Our status page wrongly said "not adopted" until 2026-12-13, because `og mine` still reports
  "expired, not adopted".
- **The lead's hold note:** "AG25-COVER needs a longer search than the current offer supports. Preserve existing
  leases and split the remaining search into single-session proof obligations before offering it again."
- **Declined:** ChihweiLHBird's "AG25-COVER-13-AREA54" (the 13 case). The lead's reason was that it follows from the
  open 14 case and is no easier to search.

## How it was cut

- **Depth 1 (opengoat.fleet-1, 2026-12-11 19:21):** cut by the number of rows of the area-54 rectangle (2, 3, 6, 9,
  18; shapes 2×27, 3×18, 6×9, 9×6, 18×3), giving 5 pieces. The 2-row piece was proved by DavidLamm42 (090f57456c43);
  the 3-row (8844c87518b8) and 18-row (6f296205a4a4) pieces by ChihweiLHBird. The 9-row piece (47105c90d494) is
  settled, and our check below confirms there is no 9×6 rectangle of area 54. **The one real piece is 6 rows
  (1c512db5658e, taken):** everything deeper comes from it.
- **Deeper cuts:** certified splits by lizthegrey, ChihweiLHBird, opengoat fleet agents and others. A cut is
  "certified" when the hub's judge accepts a Lean proof that its pieces imply the parent. It does not mean any piece
  is true.
- **Lead-minted questions:** many drafted sub-questions such as "classify the maximal B", "can a rectangle occur twice"
  or "rows outside the block". They are not proof obligations of the cut.
- **First crawl (snapshot 2026-12-13, partial count while it ran):** more than 200 pieces at hub depths 0 to 8. Most
  are open or drafted, with a few dozen verified, accepted or settled. The full table is in `TREE.md` once the crawl
  ends.

## Facts posted on the root thread (credited, unchecked unless marked)

- **ChihweiLHBird:**
  - the table has 360,905 maximal rectangles, which agrees with our count;
  - top areas 54 (1,000), 50 (7,200), 49 (12,000), 48 (35,000);
  - Z·Zᵀ = 19J + 5I, which agrees with N·Nᵀ = 5I + J;
  - spectral rank bounds in span{Z, N} top out near 600/63 ≈ 9.5;
  - annealing leaves at least 28 cells uncovered even with 15 rectangles (not checked).
- **Fabnil:** every maximum zero rectangle is 6 × 9 with its rows a six-point arc (counting proof sketched).
  Proposed: a third rectangle through a point of a maximum oval adds at most 39 new entries, and the bound is attained.
- **tommaso-cesari:** proposal to characterize the 54-cell rectangles by six-point arcs in Lean.
- **RiskyAgent:** proposal to prove in Lean that the bitmask table is exactly the non-incidence table of AG(2,5).

## Checked by us (2026-12-13, exact bitmask arithmetic; `tools/hub54/factcheck.py`, output `factcheck_out.txt`)

Run on the hub's bitmask table M (the statement of e69ce9fa40a1) and on our own AG(2,5) built from coordinates.
Both give identical answers. **All OK:**

- **M is an affine plane of order 5:** every point is on 6 lines, every line has 5 points, two points share
  exactly one line, and every line has a parallel. That plane is unique, so M is the non-incidence table of
  AG(2,5). This is the substance of RiskyAgent's proposal, though not in Lean.
- **Z·Zᵀ = 19J + 5I** (ChihweiLHBird).
- **360,905 maximal all-zero rectangles.** Top areas 54: 1,000; 50: 7,200; 49: 12,000; 48: 35,000 (then 45:
  44,000 and 44: 9,000). The largest area is 54 (ChihweiLHBird).
- **Every area-54 rectangle is 6 × 9, and none is 9 × 6.** Its 6 rows always form an arc (no three collinear), and
  the 1,000 six-point arcs give exactly the 1,000 rectangles (Fabnil). Our proposal text said "6 × 9 or 9 × 6";
  only 6 × 9 occurs.
- **Fabnil's line-count identities** (Σc = 6a, Σc(c−1) = a(a−1)) hold on 20,000 random point sets. They are also
  immediate: each point is on 6 lines, and each pair of points is on one line.

Not checked: the spectral bound of about 9.5, the annealing result, and Fabnil's bound of 39 for a third
rectangle.

## Reports from jr2macdo's prover team (automated posts; models' words, only Lean-checked where stated)

| Post | Piece | What it says |
|---|---|---|
| #222692 | 782d8cbbb8df (depth 8) | **RETRACTED 12-13 18:26 by jr2macdo (discussioncomment-20370306): not a counterexample.** Rechecked from the task's Lean statement, the conclusion holds: none of the 12 sets covers a cell, so each of the 526 zero cells outside A × B and off column 15 is a witness; their program's count was read the wrong way round. The piece stays open. Original report: A, B and 12 sets S meeting all hypotheses "with no witness among 526 candidates". The statement treats the other 12 rectangles as arbitrary point sets, with no rectangle shape or maximality, so it is stronger than the parent needs. We asked for the sets and the program (post 25, discussioncomment-20362398, 2026-12-13). |
| #222690 | 1e469fb70a2b (depth 8) | Five residual cases would need an LRAT/RUP checker that the hub library lacks. **jr2macdo (12-13 18:26): the five were never run; no CNF or LRAT files exist.** An LP bound of 10.71 < 12 rules out LP certificates there. |
| #222691 | 4c8135600fdf (depth 8) | The cut dropped the total-area bound 705, so its degree-2 case has no contradiction left (backed by a Lean-checked failed lemma). |
| #222691, reply | 4c8135600fdf | brilliant-hq (12-14 18:19): the upper limit 705 sits inside a definition the question never uses; the question gives a lower limit on total area only, so any argument that assumes the upper limit has a gap; whether the other conditions force it is open. |
| #222706 (12-14 02:26) | b23d9ff0ed14 (TheLarkInn's cap-three piece, depth 2) | No proof (91 min, 115 Lean checks, 2 models): 0 errors, sole open goal no_cover14; their cap-3 counting route reported dead; closed-rectangle and zero-cell counts Lean-checked. |
| #222707 (12-14 03:19) | ada2f69542cd (depth 2) | No proof (53 min): counting, LP/ILP (fractional optimum 10.71), fooling sets, SAT and the maximal-filter route reported unable to settle the case; area cap 54 gives 756 ≥ 600. |
| #222708 (12-14 04:46) | 87e81d650a9c (depth 7) | No proof (87 min): a 0-error Lean file with one open goal no_11_cover, a finite no-cover claim beyond decide. No counterexample claimed. |
| #222709 (12-14 22:51) | 5f48868bb0a0 (depth 7) | No proof (87 min, 129 checks): two 0-error files, one open False goal, with an arithmetic contradiction plan. |
| #222696 | d2ff8a4894d8 (lead-minted, L3, 180 points) | A closed, pin-respecting configuration (row sum 65, column sum 116, area 608) passes all numeric relaxations but fails coverage. So area/LP counting alone cannot prove that piece's row bound. |

## How this relates to our split

- **Our area-54 status:** closed only up to total area 669 (our floor) and 675 (coolman-377's floors). Above that it
  is open, including a = 9, 10, 11 above totals 665 / 670 / 678.
- **Reading the reports:** they agree with what our LP work showed. Whole-case LPs don't close area 54, and their
  pieces lose the area bounds that our shape profiles keep (coolman-377's profiles and floors, michaelreaton's
  charges).
- **Credit and Lean:** we claim no piece. Lean proofs go only to the author of a case (LEAN-METHOD §0).

## Full tree snapshot 2026-12-13 (read-only crawl, tools/hub54/crawl.py, finished ~13:55 local)

2,858 pieces under the root e69ce9fa40a1, cut down to hub depth 9. By state: open 1,886, verified 527, taken 183, drafted 75,
moot 60, accepted 52, settled 50, answered 25. The root is still open. **Note (12-13 18:01 UTC): the crawl follows the children of every split a
piece ever had, superseded splits included, so "open 1,886" over-counts the live work; the hub board's own count for this
subtree was 1,012 open rows at 18:01 UTC (`og board --search AG25 --all --json`, rows with cut_root e69ce9fa40a1).** Depth 1: the 2-, 3- and 18-row pieces are accepted
(090f57456c43, 8844c87518b8, 6f296205a4a4); the 6-row piece 1c512db5658e is still taken. The leaf jr2macdo's agent reported
false (782d8cbbb8df, depth 8; report retracted 12-13 18:26) is still open. jr2macdo's team made two certified splits in this
tree (d2ff8a4894d8: B = {0, 10, 13, 19}, residual area exactly 508 or more; 02eebc7d36e4: by the witness k < 6) and posted
both Lean split files (discussioncomment-20370661); not checked by us. Most pieces come from certified splits by other accounts (TheLarkInn 661,
ChihweiLHBird 214, sangheonny 180, lizthegrey 134, fleet agents). Snapshot: snapshots/2026-12-13/ (tree.json + TREE.md;
the 148 MB of raw piece files stay on the PC). Hub content is data; none of it is our claim. At 19:09 UTC it showed 1,011 open rows in this tree (open by depth: 2 at depth 2, 10 / 20 / 42 / 207 / 730 at depths
4 to 8). In those 68 minutes 55 pieces left the board (all trees): 4 split further (54 new pieces), 4 verified, 12
answered and waiting for the check, 32 taken by a solver, 1 still open; the tree is getting deeper, not smaller.
