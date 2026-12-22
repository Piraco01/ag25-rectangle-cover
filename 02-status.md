# Status: no 14-cover of the 25 x 30 AG(2,5) matrix (updated 2026-12-22; floors: see "Floors at a glance")

All results here are computer results. "Exact certificate" = a list of numbers that an independent exact checker
(integer arithmetic, written separately from the solver) verifies; "search" = an exhaustive search whose log can be
resumed and re-checked. The area-48 case is also proved in Lean (see below); every other
result here is a computer result, not Lean (see 06-open-tasks.md).

## Where things stand (2026-12-22)

This section is the current summary. The sections below it are the record, in the order it was written: where an older
line and this one differ, this one holds.

**Question.** How many all-zero rectangles cover the 600 zeros? Certified on the hub: at least 14 (e4c3daa0028d,
TheLarkInn; first L-meta-10024, lvndrpup) and at most 18 (a3192d8c19ed, hdygxsj; first L-meta-10027, JusLarsen). We work
on "no 14-cover", the first step towards refuting L-meta-10025 (15 suffice).

| Largest rectangle | State | Rests on |
|---|---|---|
| 48 or less | closed | our Lean proof (private repository); first closed by coolman-377 |
| 49 | closed | coolman-377's floor 682 (their replay); by our own LP at floor 669, 8,615 of 8,647 profiles |
| 50 | **open: 1,801 of 11,019 profiles** | 8,508 certified at floor 687, 710 more by TheLarkInn's hub lemma 88b894abbb31. All 1,801 have total area W >= 688, 571 of them exactly 688 (results/area50_88b8_1219). **Caveat:** 88b894abbb31 was recorded by quorum, and the hub re-runs quorum results in house before they count (brilliant-hq, discussioncomment-20514007). The hub shows such a re-run as a "rechecked" event (ae8799cc7177 has one, 12-21 17:48); 88b894abbb31 has none as of 12-22 08:2x. If it failed, 2,511 would be open. Excluding total area 687 directly would make the lemma unnecessary here |
| 54 | **open** | hub task e69ce9fa40a1. Its last open piece at the top level is 1c512db5658e; the closest of its six cuts, d278d8832c18, waits only for c4ce2c5a48dc. samterpou has published certificate-tree tools for such pieces and reports one opening closed with them (#222741; theirs, not checked by us) |

**Area floor: 687** (coolman-377; every total area up to 686 is excluded). A floor of 688 would close the 571 profiles at
688, and a floor of 698 would close area 50 altogether. coolman-377 is working on total area 687; on 2026-12-19 their
count was 55 open histograms.

**Our audit of the exact-686 step** (level 2 = our own programs, not their code):

| Part | What | Result | Folder in results/ |
|---|---|---|---|
| level 1 | replay of their 57 stages on our PC | same results | audit686_l1_1221 |
| 1 to 3 | census, last substitutions, weights 26 and 28 | agree | audit686_l2_1221, _l2_completeness_1221, _l2_smallwidth_1221 |
| 4, 5 | binary and ternary rank bounds, by exhaustive search | agree | audit686_l2_rankweights_1221, _l2_ternary_1221 |
| 6 | first screen and grouping, 6,838,459 to 12,159 histograms | same sets | audit686_l2_grouping_1222 |
| 7 | shapes, pair catalog, shape envelope | agree; a stronger envelope found | audit686_l2_envelope_1222 |
| 8a, 8b | Base price stage, 12,159 to 5,930 | same 5,930 indices, all margins equal; all 44,517 local scores ours and equal key by key | audit686_l2_base_1222 |
| 8c | Clique stage, 5,930 to 629 | same 629 indices; all 5,930 certificates equal | audit686_l2_clique_1222 |
| 8d-1 | Joint stage inputs: SG4T2 local degree scores | all 25,880 equal | audit686_l2_joint_1222 |
| to do | Joint certificates (629 to 166) and the stages after it | **not checked** | - |

No end-to-end claim about area 686 until the last row is done.

**Total area 687 (helping coolman-377, 2026-12-22; results/area687_rank_1222).** Our search shows that no cover by 14
maximal rectangles has 23 or 25 cells covered an even number of times (T), at any total area. With part 4 every
T <= 25 is impossible, so at W = 687, T >= 27. The two of coolman-377's 55 open histograms that were described in the
thread both have T = 25. Our own first screen and grouping at 687 (on the kit's inputs) leave 15,879 histograms, 15,817
with the stronger envelope, and 10,190 once T = 23 and 25 are removed. Before the priced stages. A computational exclusion pending an independent exhaustive replay (not re-run by
anyone else yet); a separate check covers a sample of 412 of the 28,053 matrices it found.

## Record of 2026-12-11: splitting "no 14-cover" into pieces for the hub

**What we are attempting.** "No 14-cover" is far too large for one hand-in on the OpenGoat hub (a proof must check in
30 minutes and 12 GB). So we are splitting it into small closed Lean statements (Mathlib only, at most 2,000
characters each, no definitions of our own), which anyone can take and prove on their own. The split follows the case
split of coolman-377 and michaelreaton by the largest rectangle's area. We claim no piece: each is open to anyone.

**The cut is proved in Lean** (Piraco01 and Claude; held privately for now, see lean/ours/PROOFS-HELD-PRIVATELY.md;
check_lean PASS, 25 s, 3.32 GB): every rectangle of a cover can be enlarged to a maximal one, so

- no 14-cover ⇐ Shape + Largest ≤ 49 + Largest 50 + Largest 54, and
- Largest ≤ 49 ⇐ Largest 48 + Largest 49 with one 7 × 7 + Largest 49 with two to nine + Largest 49 with ten or more.

Tamper tests (a count or an area changed in a statement) make the cut fail, as they should.

| Piece (closed Lean statement) | What it says | Status |
|---|---|---|
| Floor 662 | 14 rectangles covering all 600 zeros have total area ≥ 662 | **proved in Lean** (held privately; 28 s, 3.93 GB); method michaelreaton's frame |
| Frame for every order q | the residual frame bound for every finite field, rank ≤ 14 | **proved in Lean** (held privately; 25 s, 3.43 GB) |
| Shape | a maximal all-zero rectangle with area > 48 has area 49, 50 or 54 | true; **proved in Lean** 2026-12-12 (check_lean PASS, 754 s, 6.34 GB; held privately) |
| Largest 48 | no 14-cover by maximal rectangles of area ≤ 48 | **proved in Lean on the floor piece** (held privately; 829 s, 9.70 GB); first closed by coolman-377 |
| Largest 49, one 7 × 7 | as above, exactly one of area 49 | closed by computer (exact certificate at floor 662, 54.085 < 55); not yet in Lean |
| Largest 49, two to nine | as above, 2 to 9 of area 49 | **closed at coolman-377's floor 682** (12-14 10:40, discussioncomment-20387120: total area 681 excluded, closing the largest-area-49 branch; their replay, not replayed by us). On our side: at our floor 669, 8,486 of 8,647 shape profiles closed with exact certificates, 161 open (coolman-377's profile casework, michaelreaton's LP; certificates/b49_profiles_669, 2026-12-12); with coolman-377's local count caps 111 of the 161 close (verified), 50 open (results/b49_cap669); with coolman-377's degree rule and saturated-pair cut 17 more close (verified): 8,614 of 8,647 closed, 33 open (results/b49_cuts669); with our ones row per shape pair (nodelp v18, extending coolman-377's ones row) 1 more closes (v223_a4, verified exactly, 2026-12-13): **8,615 of 8,647 closed, 32 open** (results/v18_shape_pair_1213); on the 33 the pair cut alone lowers the LP optimum by up to 1.02, the degree rule alone by 0); at floor 677 (coolman-377's), 261 of 323; at floor 679, coolman-377's 26 profiles (a = 7, 8, 9): 11 closed with their local count caps (nodelp v10, verified), 12 with their degree rule and saturated-pair cut too (nodelp v12), 14 open (results/b49_coolman679); the shape-pair ones row (v18) closes none of the 14 (the nine at 680 stay open; 2026-12-13) **coolman-377's floor 682 (their replay, 12-14 10:40, discussioncomment-20387120) closes this branch**; with our own tools it stays 32 open at floor 669 |
| Largest 49, ten or more | as above, at least 10 of area 49 | closed by computer at floor 669 (needs floor 669 in Lean first) |
| Largest 50 | maximal rectangles of area ≤ 50, at least one of 50 | **open, now only with a cell covered 4+ times** (hub-proved 4f9860a4224a, TheLarkInn, verified 12-15: with every cell covered at most 3 times, any 14-cover has W >= 701, while maximal rectangles of area <= 50 give W <= 700; our reading, 12-15 17:3x); every profile has now been tried (rank-2 run with nodelp v18 finished 2026-12-14 17:02, results/area50_v18; coolman-377's profile casework and floors, michaelreaton's LP). At coolman-377's floor 685: 21,229 profiles, **16,103 verified exactly, 5,126 open** (693 within 0.1 of the need 55; open_685_by_margin.csv). At 684: 22,569 verified, 6,713 open. At coolman-377's floor 686 (12-14 21:00, discussioncomment-20402167): 3,865 open (the 1,261 at exactly 685 drop out; checked against open_685_by_margin.csv). Even-cell rerun (2026-12-14 22:13-22:48, results/area50_even; premise: TheLarkInn's 8585aff928e8, proved on the hub: task state verified, judge verdict "proved" on TheLarkInn's hand-in of 17:47 UTC, verdict recorded before 18:59 UTC; read-only `og show 8585aff928e8`, 2026-12-14 22:55): 518 of the 5,126 closed and verified exactly (chk14node v12), **4,608 open at 685, 3,536 open at 686, 2,574 open at coolman-377's floor 687**. Even-cell rerun at 21 / 22 (2026-12-15 12:34-12:48, results/area50_even2122; premise TheLarkInn's 873472d9c326, hub-proved: D >= 21 and W = D mod 2): 62 of the 2,574 closed and verified exactly (chk14node v13), **2,512 open at floor 687** (341 within 0.1 of 55). The open ones need a stronger cut than nodelp v18, or a higher floor. **Double-checked 2026-12-18 02:4x UTC (main):** the formal statement of 4f9860a4224a (`og show`) has 701 <= W for every 14-cover with all multiplicities <= 3 and no other hypothesis (the 6 x 9 box A enters only its 705 part); its matrix M equals our ROWS5; so with area <= 50 (W <= 700) some cell is covered 4+ times. Recount from our node and result files: 120,849 profiles, 11,019 at total area >= 687 (same as coolman-377's), of which 6,048 closed in the 679 run, 2,201 by v18, 196 by the even rerun at 20, 62 at 21/22 (8,507 verified exactly), 2,512 open, 0 unaccounted; open total areas 687 to 697. Floor still 687 (coolman-377, 12-17 12:23 and 18:12). **Full 873472d9c326 inequality as an LP row (2026-12-18, results/area50_h456_1218; nodelp v22 / chk14node v14):** 1 more closed and verified (v6788_a8, W = 689), so **8,508 verified, 2,511 open at 687**; the row does not move area 50. All 77,431 older area-50 certificates re-checked with v14: the only 5 refusals are the known rounding cases, each settled earlier. Pending TheLarkInn proposals, NOT counted: c56b5b99f84f would remove 653 at 687 (results/area50_c56b_check_1218), 1b86f8a2f5b1 (a) (W = 687 forces a 6 x 9, impossible here) all 710 at 687. **2026-12-19: hub task 88b894abbb31 accepted, result "proved"** (TheLarkInn; child of 1983a5861560; accepted by quorum, two votes, no judge verdict; concluded 10:35 UTC). Its part (A), checked by main against `og show` (snapshot 10:38): for the hub matrix (an AG(2,5) incidence matrix, 600 zeros, checked), every 14-cover of the zeros with W = 687 has a 6 x 9 rectangle; no maximality, distinctness or side bound. No area-50 profile has one (all areas <= 50 < 54), so all **710 open at 687 are excluded** (incl. all 57 one-area-42 residuals and 117 near-LP). **Area 50 now: 8,508 closed by our certificates + 710 by 88b894abbb31 (hub, quorum) = 9,218 of 11,019; 1,801 open, W 688 to 697** (688: 571, 689: 407, 690: 282, 691: 211, 692: 129, 693: 90, 694: 55, 695: 32, 696: 19, 697: 5; 223 near-LP). Check: results/area50_88b8_1219. Earlier part: results/area50_679 |
| Largest 54 under multiplicity <= 3 | as Largest 54, no cell covered 4+ times | **open**; the same hub result gives W >= 705 when the 6 x 9 rectangle A (any area-54 rectangle up to symmetry) is in the cover; not closed by area alone |
| Largest 54 | maximal rectangles, at least one of area 54 | **open**. Closed by computer at total area up to 669 (our LP: 663 to 668 on 12-10, exactly 669 today, 54.807547 < 55, verified, certificates/floor669_cap54/); coolman-377's floors exclude 670 to 675; 9, 10 or 11 rectangles of area 54 closed by coolman-377 only up to total areas 665 / 670 / 678 (reported; above those totals still open, corrected 12-12 after coolman-377's scope check); open at 676 and above |
| Largest 54 by pinned pairs (plan, 12-13) | the same piece, split by the position of the two largest rectangles | **manifest published; pilot parked (12-14): area-49 case 8/8 open; area-50 case lost; area-54 cases exceed RAM.** 1,745 classes (65 + 640 + 1,040) with stable IDs, masks and floor-685 node files, independently checked EXHAUSTIVE, NO REPEATS (results/pinpair_manifest; post 37). Pilot: 9 classes agreed with coolman-377 plus 5 of TheLarkInn's batch, nodelp v19 at floor 685, multiplicity unrestricted (posts 39, 40, 42). Area-49 part finished: all 8 classes open, LP values 55.007 to 58.0 (post 43); TheLarkInn's floor-free sub-55 bounds for six of them are not reproduced by our LP (different method; not replayed by us). Plan as written 12-13: All 1,000 rectangles of area 54 are 6 × 9 and one orbit of the 12,000 symmetries, so one is fixed; the next-largest rectangle then falls in 65 classes if also 6 × 9, 640 for area 50, 1,040 for 49, 3,088 for 48 (results/shapepair_overlap_1213). A next-largest of 45 or less is impossible by total area (54 + 13 × 45 = 639 < 670), so the whole split is **4,833 classes** (1,745 at coolman-377's floor 680, where 48 drops out too). The 65 classes were checked by an independent program to cover every pair of 6 × 9 rectangles exactly once (results/pinpair_pilot/chkpairs_out.txt). Each class is one node LP with 12 rectangles left (nodelp v18 nodes with 2 fixed rectangles, checked by chk14node v10). Pilot on the 65 after the engine's cone-18 control (the user's yes, 12-13). Before any claim: an independent check that the classes cover every pair, and the split (symmetry reduction) in Lean |

**Status with the hub (2026-12-11).**

- Area 48 as one row (f0aedbe108f7): **declined** (one fixed matrix, too large for one row).
- The whole cut as one row (6f50162db2c1): **declined**: far over the 30-minute cap and three pieces still open. The
  owner asked instead for each open piece as its own closed statement.
- **Found 2026-12-13: Largest 54 (proposal a44b2166fa98) was ADOPTED** by the hub lead as task e69ce9fa40a1 on 2026-12-11 18:39 UTC (six
  minutes after we sent it; `og mine` still wrongly lists it as "expired, not adopted"),
  "AG25-COVER-AREA54" (prove, level 3, 180 points; statement as we proposed it). Other fleet accounts have since cut it
  by certified splits down to depth 8 (lizthegrey, ChihweiLHBird and others); the leaves are open, and fleet write-ups
  reported one leaf statement (782d8cbbb8df) as false by enumeration (#222692), but jr2macdo RETRACTED that on 12-13 18:26
  (the 526 witnesses were read the wrong way round; the piece stays open), and the five residual refutations of #222690
  were never run (a description of what a proof would need, no CNF or LRAT files); one write-up reports a dropped area
  bound (#222691). Pieces and threads: `og show e69ce9fa40a1`; collected in results/hub_area54. We claim no
  piece. Status of the other three proposals below: still not found on the hub.
- Sent as asked: the frame for every q (550a775de651), Largest 50 (bd1375ee0d4a), Largest 54 (a44b2166fa98) and
  Largest 49 with two to nine (1adc473538f0). **They have left the direction's pending list without a decline or an
  adoption**; the direction task is now closed to takes. We asked the OpenGoat team privately whether they are truly
  expired and which task should take them (21:10 UTC; no answer yet). On 2026-12-12 the hub lists all four as
  "expired, not adopted: its task was settled without it".
- The Lean proofs stay private until the credit question is settled; each is shared with the authors of its case.

As of 2026-12-14 22:48 nothing was running. The pinned-pair pilot ended 22:12: only its area-49 case finished (8 of 8
open); the area-50 case was lost to a memory-guard stop caused by a second solver process of ours, and the area-54
cases exceed this PC's RAM with nodelp v19 (parked; needs a leaner setup). The even-cell rerun finished 22:48
(results/area50_even). Open defect, not being worked on: the engine crashes about 1 run in 20 with the bounds file
and several threads (06-open-tasks.md 7a); crashed runs are repeated.

Premises used everywhere: the area floor 663 for a 14-cover (michaelreaton; rechecked in exact rationals by Piraco01
and Claude), raised to 669 (coolman-377; reproduced by Piraco01 and Claude with exact certificates, see below), and
the per-line score bounds g (derived by Piraco01 and Claude, in maths/frame14-maths-L-meta-10025.md; checked on random lines and on 702 real
covers).

"Whole-case LP" is michaelreaton's charge-certificate LP (profile LP), adapted to the 25 x 30 board by Piraco01 and Claude (class-aware point bound;
coolman-377's matching of the cells covered twice). "Node LP" is Piraco01 and Claude's extension of it to search
nodes. The exact certificates follow michaelreaton's integer certificates; our checkers are chk14 and chk14node.

"Credit" names who established each result and who validated it independently. "Piraco01 and Claude" is our side.
If anything is credited wrongly, please say so in the megathread.

## Order 4 (AG(2,4), the 16 x 20 board): k(4) = 11 with exact certificates (2026-12-12)

No cover of the 240 zeros by 10 rectangles: all 15,203 shape profiles closed by the node LP ported to any q (nodelp
v10) and verified exactly (chk14node v4 board=4); the profile list checked complete by independent code
(tools/q4/q4complete.py); anchor q4-k10-profiles, certificates/q4_k10_profiles. With the known 11-cover: k(4) = 11.
Credit: profile casework, local count caps and the q = 4 proof idea coolman-377; frame and certificate LP michaelreaton;
general-q port Piraco01 and Claude. Rests on the frame for every q (in Lean, private) plus the general-q score step
(derived, checked numerically, not formal yet).

## How the work is split

A 14-cover's largest rectangle has area 48, 49, 50 or 54 (54 = 6 x 9 is the largest all-zero rectangle). Fixing the
largest area and mapping its rectangle to an orbit representative (the "anchor") gives 15 branches:
9 with area 48, 2 with area 49, 3 with area 50, 1 with area 54. "a" = how many rectangles of the largest area.

| Case | State | Credit (established / validated) | Method | Checked by | Lean |
|---|---|---|---|---|---|
| Symmetric 14-covers (cone) | CLOSED: no cone-symmetric 14-cover; fewest bare zeros 56. **2026-12-13 14:14: the full ctl18 control FAILED: RESULT NOT FOUND at the 3 h cap, because the run never got through case 0, which holds all 5 known cone-18 covers after mapping (its root branched into 9,309 children and only 2 were searched; the shared work stack let other cases' subtrees bury them). A first reading that case 0 had closed with no cover (a possible soundness fault) was wrong and is withdrawn; checked from the case records. The symv2 cone 13, 14 and 15 results stay PENDING, not claimed, until a control finishes and finds a known cover** (witness check done 12-13: every image of the 5 known covers lies in children r.8184 to r.9305 of case 0's root, none of which was processed; the same script sends the planted control's cover to exactly the two leaves CaDiCaL solved SAT there; no closed node holds a known cover). Earlier note: new symv2 runs for cone 13, 14 and 15 are PENDING, not claimed (symv2 closed every case by exact bound and symcheck accepted the certificates. The symcheck INVALID seen in the planted 4:4,1:2 control was a checker bug in a test-only hook (an orbit count compared against the universe-filtered list), fixed at 23:59 before the final cone runs and unable to affect real runs; but the planted 4:4,1:2 control has not been rerun since, and the full ctl18 control has not passed; no cone-15 claim until both pass) | Piraco01 and Claude, on motoki317's symmetric-cover idea (#37904) | exhaustive search (149.8M nodes in the last run); now symv2: dominance + normalizer cases + exact weighted bounds (michaelreaton's charge idea on orbits) + node tree | symcheck (independent exact checker), anchors sym_cone13/14/15 (results/symmetric_cone) | statement only; proposed to the hub |
| Largest area 48 (9 branches) | CLOSED | first closed by coolman-377 (#222581); closed independently by Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | whole-case LP, exact certificate 53.38 < 55 (michaelreaton's charge certificate, adapted). Also closed at **total area ≥ 662**, the floor our Lean frame proves by itself (`line_bound` + `colLin`): certificate cap48_k14_x62.json, 16 shapes (adds 2 × 19), 1,167 / 1,505 profiles, 53.38 < 55, VALID (C++ v2 exact; tampered copy rejected; 2026-12-11 00:45). Also closed **without the area floor** (total area ≥ 600 only, all 29 shapes of area 24..48): node LP 54.64 < 55, certificate checked (2026-12-11 00:00, 2 cores, 2 h 56 min; certificates/whole_case/cap48_xmin0.*) | chk14 (exact); chk14node (xmin 0) | **PROVED in Lean** (Piraco01 and Claude, 2026-12-11): private repository, AG25_NoCover14_Largest48.lean, 698 s, peak 8.02 GB, no `sorry`, only the three standard axioms; tamper tests fail as they should; the 2026-12-10 hub proposal was declined |
| Largest area 49, a = 1 (2 branches) | CLOSED | Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | whole-case LP, exact certificate (michaelreaton's charge certificate, adapted); also closed at **total area ≥ 662**, the floor our Lean frame proves (cap49_a1_k14_x62.json, LP 54.085, exact 54.085139 < 55, VALID; two tampered copies rejected; 2026-12-11) | chk14 (exact) | statement only; proposed to the hub |
| Largest area 49: the 62 exceptional profiles, and the 10 left above the floor 670 | CLOSED | coolman-377 (#222581) | floor + certificates at area 668 / above 670 | coolman-377's own checks (not re-checked by us) | no |
| Largest area 49, a = 2 | OPEN (whole case at floor 669: 55.17). Probe C (done 20:10, Piraco01 and Claude): 48 engine nodes per depth, cases a = 2 .. 9 at floor 669, a node closed only if all eight close; depth 1: 29 and 36 of 48 nodes closed (weighted 0.60, 0.75); depth 2 (about 10^8.3 nodes per branch): 47 of 48 in each branch (weighted 0.97); 1,352 certificates, all verified. **Depth 3 (2026-12-12, about 10^12 nodes per branch): 48 of 48 in each branch, every case a; 768 certificates, all verified** (certificates/probeC_d3, anchor probeC-depth3) | node LP and samples: Piraco01 and Claude (node LP extended from the LP code adapted from michaelreaton's toolkit); coolman-377 is also working on area 49 | node LP + exact node certificates at floor 663: 140 of 144 sampled nodes closed (depths 1-3), every sampled depth-3 node closed | chk14node (exact), all 140 verified | statement only (open) |
| Largest area 49, a = 10 .. 14 | CLOSED (at floor 669) | Piraco01 and Claude (LP code adapted from michaelreaton's toolkit); premise the floor 669 (coolman-377) | whole-case LP, exact certificates (54.99, 54.79, 47.79, 54.00, and one far below) | chk14node (exact) | statement only; proposed to the hub |
| Largest area 49, a = 3 .. 9 | OPEN. Included in Probe C (see the a = 2 row) | whole-case LPs: Piraco01 and Claude (LP code adapted from michaelreaton's toolkit); coolman-377 is also working on area 49 | whole-case LP at floor 669: 55.44 .. 56.35 (needs < 55) | - | statement only (open) |
| Largest area 50 (3 branches) | OPEN, **full profile run at floor 679 under way (started 12-12 18:08)**: 120,849 profiles split by a; each case is published when its certificates pass chk14node v6 (exact), live table in [results/area50_679/README.md](results/area50_679/README.md). <!--a50-->So far a = 14: 15 of 15 closed and verified (CLOSED); a = 13: 378 of 378 closed and verified (CLOSED); a = 12: 2,743 of 2,743 closed and verified (CLOSED); a = 11: 8,613 of 8,652 closed and verified, 39 OPEN; a = 10: 15,256 of 15,532 closed and verified, 276 OPEN; a = 1: 592 of 656 closed and verified, 64 OPEN; a = 2: 1,351 of 1,563 closed and verified, 212 OPEN; a = 3: 2,496 of 3,240 closed and verified, 744 OPEN; a = 4: 4,014 of 5,775 closed and verified, 1761 OPEN; a = 9 (HALTED at 7,767 of 20,030): 7,248 closed and verified, 519 OPEN, 12,263 not run; not run (run halted 12-13 00:47 at the user's request): a = 8, 7, 6, 5 (updated 12-13 01:06).<!--/a50--> Premise: floor 679 (coolman-377, not yet replayed by us). Earlier: at total area ≥ 676 (coolman-377's reported floor; 12-11 16:02, certificates/floor676_cap50/): a = 1-4 still open (LP ≥ 55.45 / 56.54 / 56.59 / 56.39), 2-25 times faster. Whole cases at floor 669 (run halted 12-11 00:41): a = 1 (55.22), 2 (56.39), 3 (57.45) and 4 (56.35) open; a = 5 undecided (600-round limit); a = 6 halted at round 404 (no verdict); a = 7 .. 14 not run. Files: certificates/floor669_cap50/ | whole-case LPs: Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | whole-case LP | chk14node | statement only (open) |
| Largest area 54: the subcases with 9, 10 and 11 rectangles of area 54 | **CLOSED ONLY at low total area** (as reported): ≤ 665 with 9, ≤ 670 with 10, ≤ 678 with 11. Above those totals they are **OPEN**: no exclusion covers them (scope check by coolman-377, 12-12 20:39: 250,488 shape inventories remain at floor 680). Corrected 12-12; earlier this row said CLOSED. | coolman-377 (#222581), following michaelreaton's suggestion to certify near the floor | coolman-377's global shape-linked LP (column generation), exact integer certificates | their certificates (not re-checked by us) | no |
| Largest area 54, the rest (1 branch) | OPEN; too large as a whole case at floor 669 (setup alone > 5 min per case); next: the node route (not started) | coolman-377 is running SAT pilots on this branch; whole-case attempt: Piraco01 and Claude (LP code adapted from michaelreaton's toolkit) | node LP route | - | statement only (open) |

Hub proposals (2026-12-10, task 2e45c5225a30, each crediting who established and who validated it; the lead decides
within 14 days): area 48 d41dffdf95f101d1, area 49 with one 8fb2839c96d168f1, area 49 with ten or more
ff6c6ca4ddcfb34a, symmetric case 519c9cb4fdf21cb1. **All four DECLINED by the task owner (seen 2026-12-11).** Reasons:
one fixed 25 × 30 table split into sub-cases; no Lean text in the proposal itself (links are not read); they rest on
floors the house record does not hold; no step towards a floor that grows. The owner asks instead for one closed,
Mathlib-only statement written into the proposal, together with the growing family it serves (for example a cover
floor for the family of affine planes).
Text in posts/11-hub-proposals.md. **New proposal f0aedbe108f730d3 (area 48, Lean statement inline, proof held) DECLINED 2026-12-11 16:00:** one branch of one fixed 25 × 30 matrix, with its own definitions and a proof of about 8 GB, is beyond a single statement row and the judge, and one finite case does not move the asymptotic question. The owner's invitation: "the frame step, stated for general q as one self-contained Mathlib statement. Send that and it is read the round it arrives." Earlier plan: the area-48 statement with its full Lean proof
in the text, framed for the family of affine planes (06-open-tasks.md).

## What is proved in Lean (as of 2026-12-11)

| Statement | Lean | Author | Where |
|---|---|---|---|
| No cover by ≤ 13 rectangles (L-meta-10024) | **proved, merged** | lvndrpup | PR #20737 |
| A cover by ≤ 18 rectangles exists (L-meta-10027) | **proved, merged** | JusLarsen | PR #15900 |
| Affine plane definitions (AffinePlane.lean) | merged (definitions) | LiorDagan | main |
| L-meta-171528 (25 × 25: the 25 points and the 25 lines of five of the six directions, one direction left out; 13 maximal rectangles of area ≤ 44, four of area 44) | Lean file submitted, **not merged** | michaelreaton | PR #222332 (open) |
| Residual frame on the 25 × 30 board, 14 rectangles (stage 1), the scores of any 14-cover: 55 ≤ Σ point scores (class-aware) and 55 ≤ Σ line scores (stage 2), and the excess caps for area ≤ 48: point excess ≤ 21, line excess ≤ 14 (stage 3), and the area-48 certificate's finite checks by the kernel (stage 4a), the point bound the certificate uses and the link from the kernel's integer scores to the real ones (stage 4b; whole file 515 s, peak 7.87 GB with narrow imports, certificate at total area ≥ 662 in 16 kernel chunks) — stages 1-4b of a Lean proof of the area-48 case | **proved** (no `sorry`; axioms propext, Classical.choice, Quot.sound; Lean 4.36.0 + the hub's Mathlib) | Piraco01 and Claude, adapted from michaelreaton's L-meta-171528 proof | private repository (AG25_Frame.lean) |
| **No 14-cover by maximal rectangles of area ≤ 48** (`no_cover14_largest48`, the hub's exact statement; frame, board facts, shape classification, certificate, the sum and the area window X ≥ 62, all in one file) | **proved** (check_lean PASS, 698 s, 8.02 GB; not submitted) | Piraco01 and Claude; method and certificate format adapted from michaelreaton | private repository (AG25_NoCover14_Largest48.lean) |
| Hub pieces (2026-12-11): Floor 662; the cut (no 14-cover from Shape, Largest ≤ 49, 50 and 54; Largest ≤ 49 from its four area-49 pieces); Largest 48 resting on Floor 662; Shape (2026-12-12: maximal rectangles have area ≤ 50 or 54) | **proved** (check_lean PASS each; held privately) | Piraco01 and Claude; case split coolman-377 and michaelreaton; frame method michaelreaton; area 48 first closed by coolman-377 | private repository (see lean/ours/PROOFS-HELD-PRIVATELY.md) |
| Residual frame for every order q (`affine_frame`: every finite field, every real matrix) | **proved** (check_lean PASS; held privately) | Piraco01 and Claude; method michaelreaton | private repository |
| Area floor 663 | stated in Lean only (`sorry`) | statement: Piraco01 and Claude; result: michaelreaton | bundle lean/ours |
| Area floor 669 | stated in Lean only (`sorry`) | statement: Piraco01 and Claude; result: coolman-377, reproduced by us | bundle lean/ours |
| Each case above (largest area 49 with one; 49 with ten or more; symmetric; and the open ones) | stated in Lean only (`sorry`) | statements: Piraco01 and Claude; results: as credited in the cases table | bundle lean/ours/AG25_cases_statements.lean |
| No 14-cover | stated in Lean only (`sorry`); open | Piraco01 and Claude | bundle lean/ours |
| No 15-cover (refutes L-meta-10025) | stated in Lean only (`sorry`); open | Piraco01 and Claude | bundle lean/ours |

Everything else in this file (the floors, the closed cases, the symmetric case, the node closures) is a computer result
checked by exact programs, **not Lean**. The statements type-check against the repository's Mathlib.

## Area floor 669 (result of coolman-377; reproduced by Piraco01 and Claude, 2026-12-10)

coolman-377 raised the area floor for a 14-cover from 663 to 669, and on 2026-12-10 17:19 reported 670 (reproduced by
us on 2026-12-11 with our own LP, certificates/floor670/; our tools still use 669 as their premise). On 2026-12-10 21:29 (#222581, #222671) coolman-377 reported: 670 verified; total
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

## Results reported in the threads by the other teams (merged 2026-12-11; not reproduced by us unless said)

Everything reported in the 14-cover thread (#222581), the megathread (#222671) and our repository, in order. Each
result is the reporting team's own, checked by their own tools; "reproduced" means we re-derived it with ours.

**Area floor for a 14-cover (total area of the 14 rectangles, overlaps counted).**

**Floors at a glance (updated 2026-12-22; this table is the one place floors are tracked; every new report is
added here the same day, with its link, and the other files point here instead of repeating the number):**

| Level | Floor | Source |
|---|---|---|
| Proved in Lean | 662 | our Lean frame, Stage 3 (private repo) |
| Reproduced with our own tools | 670 (all four caps; area 54 at 669) | certificates/floor670/, certificates/floor669_cap54/ |
| Premise our tools use | 669 (default); 685 in the area-50 v18 run, the pinned-pair pilot and the even-cell rerun | LP default XMIN 69; XMIN 85 in those runs (coolman-377's floor 685, their replay) |
| Best replayed by its authors | 687 | coolman-377, 12-15 08:35 (Mission Control replayed all 57 checks of the exact-area-686 exclusion; discussioncomment-20416379); **also replayed on our PC, 2026-12-21**: their code, all 57 stages passed, same results as their log (level 1, not independent; results/audit686_l1_1221); our own programs agree up to the priced stages (parts 1 to 7, see the 687 row) |
| Reported, replay pending | - | - |

| Floor | Who | When | How | Our check |
|---|---|---|---|---|
| 663 | michaelreaton | 12-09 (#222581) | residual frame + scalar-fit bound + a DP over excess allocations (also 669 / 657 / 651 / 646 for K = 13 / 15 / 16 / 17) | rechecked in exact rationals |
| 664 | coolman-377 | 12-10 15:50 | point side Σ s_m² ≥ q (class excess sums), integer convexity, global q-matching; combined residual ≤ 109.907138 < 110 at area 663 (8,271,762 abstract profiles) | - |
| 668 | coolman-377 | 12-10 16:23 | rectangle-pair inequality a + b ≤ ab + 1 for an a × b overlap, summed over the 91 pairs, with block-excess statistics; 164.475638 < 165 (33,574,730 profiles) | - |
| 669 | coolman-377 | 12-10 16:38 | cell-excess histograms matched between points and lines, exact aggregation of cells covered 3 and 4 times; all 420 aggregate cases at 668 excluded, worst 54.937398 < 55 | **reproduced** (our 4 certificates, cap 54: 54.8068) |
| 670 | coolman-377 | 12-10 17:19, verified 21:29 | as above | **reproduced by Piraco01 and Claude** (2026-12-11): every case at total area exactly 669 excluded by our node LP, each certificate verified by chk14node (areas 48, 49, 50: certificates/floor670/; area 54: certificates/floor669_cap54/) |
| 671 | coolman-377 | 12-10 21:29 | all 444 aggregate cases at 670 excluded | - |
| 672 | coolman-377 | 12-11 07:48 | all cases at 671 excluded (replay "byte-identical") | - |
| 673 | coolman-377 | 12-11 07:48 (#222671) and PR #1 on this repository | all 469 aggregate cases at 672 excluded; 39,526 histograms and 2,915,087 shape multisets checked by two enumerators each; independent replay | - (merged as PR #1, 2026-12-11: contrib/coolman-377/area-floor-673/; file checksums match; their replay not run by us) |
| 674 | coolman-377 | 12-11 12:52 (comment on PR #1) | area 673 excluded (their exact673 release, inside the PR #2 archive) | - |
| 675 | coolman-377 | PR #2 on this repository, merged 2026-12-11 | all 494 aggregate cases and 2,042,987 histograms at total area 674 excluded; two grouping implementations, 30 shared pairs of integer inequalities, a grouped subtree verifier (21,152 terminal checks); all three routes reconcile; independent replay | - (merged as PR #2: contrib/coolman-377/area-floor-675/; file checksums match; their replay not run by us) |
| 676 | coolman-377 | 12-11 15:37 (#222671, discussioncomment-20321350) and PR #3 on this repository, merged 2026-12-11 | total area 675 excluded, independent replay; a rank-preserving rescaling of the constant component lets one pair of integer inequalities exclude all 748 histograms left | - (merged as PR #3, 2026-12-11: contrib/coolman-377/area-floor-676/; the three file checksums match; their replay scripts read, not run: no network, single-thread Python and C++) |
| **677** | coolman-377 | 12-12 09:15 (#222671, discussioncomment-20336708) | total area 676 excluded; replayed independently by coolman-377 | - |
| 678 | coolman-377 (first computed with their AI assistant Astra) | 12-12 09:15 (same comment); replayed 12-12 10:41 (discussioncomment-20338084) | total area 677 excluded; independently replayed by coolman-377 | - |
| **679** | coolman-377 | 12-12 10:41 (#222671, discussioncomment-20338084) | total area 678 excluded: all six stages passed, 64 exact integer certificates, zero unresolved cases; replayed independently by coolman-377. Consequence (theirs): largest area 49 with at most six 7 × 7 is excluded by area alone; their area-49 ledger has 12 profiles at total area 679, 8 at 680, 6 at 681 | - |
| **680** | coolman-377 | 12-12 20:39 (#222671, discussioncomment-20349333) | total area 679 excluded, after replaying the 12 cap-49 certificates of our cut ledger (including ID 8); independently verified by coolman-377. Consequences (theirs): five area-49 profiles open at 679 are excluded, nine remain (six at 680, three at 681; their CSV); the area-50 census drops from 120,849 to 92,921 profiles | - (our area-50 run uses 679) |
| **681** | coolman-377 | 12-13 16:43 (#222671, discussioncomment-20368276) | total area 680 excluded; replayed by their Mission Control from a fresh extraction (13 stages, 3,798,063 histograms, 574 aggregates, zero unresolved); archive M-015F-affine14-exact680 with replay.py. Leaves 3 area-49 profiles open (nine 7 x 7, no 6 x 8; 4 x 12 / 8 x 6 = 2/3, 3/2, 4/1) | - (not replayed by us) |
| **682** | coolman-377 | 12-14 10:40 (#222671, discussioncomment-20387120) | total area 681 excluded, independent replay; closes the largest-area-49 branch. At 682: 53,045 raw shape profiles with largest area 50, 5,872,858 with largest area 54 (before profile exclusions) | - |
| **684** | coolman-377 | 12-14 14:47 (#222671, discussioncomment-20392235) | total area 683 excluded, independent replay, 28 stages, zero unresolved histograms. Closes the subcase with exactly one area-50 rectangle. Their join with our v18 results at 73e7551, filtered at 684: of 29,282 eligible area-50 profiles, 16,158 closed exactly, 1,533 attempted and open, 11,591 unrun (all in a = 5..8). Largest-area-54 branch: 4,423,619 raw shape profiles at 684 | - |
| **685** | coolman-377 | 12-14 16:31 (#222671, discussioncomment-20394834) | total area 684 excluded: Mission Control replayed all 34 stages of the exact-area-684 archive. Same comment: in the Energy branch b23d9ff0ed14 (largest multiplicity 3, TheLarkInn's split) total area ≥ 700, from the Energy inequality with w = 1, a = 150 and the binary-rank bound D ≥ 22; follow-up 16:34 (discussioncomment-20394946): at area 700 only (D, T) = (22, 39) remains. At 685 our area-50 tally: 21,229 eligible, 12,037 verified, 1,315 open, 7,877 not run | - |
| **686** | coolman-377 | 12-14 21:00 (#222671, discussioncomment-20402167) | total area 685 excluded: Mission Control replayed all 51 stages of the exact-area-685 exclusion (their replay). Their consequence, checked by us against results/area50_v18/open_685_by_margin.csv: of the 5,126 open area-50 profiles, 1,261 are at exactly 685 and 3,865 at 686 or more | - (our even-cell rerun runs all 5,126, so its tallies do not depend on this replay; reported at both floors) |
| **687** | coolman-377 | 12-15 08:35 (#222671, discussioncomment-20416379) | total area 686 excluded: Mission Control replayed all 57 checks of the exact-area-686 exclusion (their replay). Their reconciliation with our v18 and even-cell lists, checked by us against results/area50_even/even5126_results.csv: at 687, 2,770 open after v18, 196 closed by the even-cell row, **2,574 open**; their combined count 8,445 of 11,019 area-50 profiles certified at 687 (theirs, not recounted by us) | | **L1 replay passed** (2026-12-21, main): their exact-686 kit, all 57 stages on Windows (MinGW), same results as their Mission Control log stage by stage (42 identical, 15 differ only in batch/progress/stderr notes); two environment changes (quick.cpp from exact685; stdout binary-mode shim). Their code, so not an independent check. results/audit686_l1_1221. **L2 part 1 (2026-12-21, our own code):** census per aggregate (660 of 660 agree), the eleven last substitutions (each margin positive, identical to their records), the weight-26/28 lift stocks (membership identical by digest: 2,084 + 5,880 matrices; our factor test: none is a sum of 14 maximal rectangles). results/audit686_l2_1221. **L2 part 2 (2026-12-21, own exhaustive search):** at T = 28, d = 19..22 and T = 26, d = 22..23 our own orbits and search find exactly their stocks (same orbits, sha256-identical matrices after mapping, 0 elsewhere) and none factors; so their width bounds hold on those ranges. results/audit686_l2_completeness_1221. **L2 part 3 (same day):** smaller widths (T = 28, d = 1..18; T = 26, d = 1..21) by the same search over all 176,742 orbit representatives: no matrices; positive control 45/45 vs brute force (found and fixed a T = d-only bug, no effect on the audit). So both width bounds (d >= 23 at T = 28, d >= 24 at T = 26) now hold by our own code. results/audit686_l2_smallwidth_1221. **L2 part 4 (same day):** the rank/transfer conclusions checked by direct exhaustive search (T = 1..22 and 24 at all d, T = 30 at d <= 16; 909,408 orbit reps): nothing at T <= 22, so T >= 24; at T = 24 only d = 23/24 with 19/3,489 matrices (= kit, 5 of rank 13), none factors (own rank-13 test); T = 30 gives d >= 17; clean span 24 - d + D on every rep. results/audit686_l2_rankweights_1221. **L2 part 5 (same day):** the ternary rank bound by our own GF(3) search (complete3.cpp; T = 1..19 at all d, 472,106 reps): no rank <= 14 matrix with <= 19 changes mod 3, so sum over 3 not dividing j of H_j >= 20; brute-force control 28/28 with caps below rank(Z) = 25, coset-bound cross-check 36/36. results/audit686_l2_ternary_1221. **L2 part 6 (2026-12-22):** the first screen and the grouping recomputed by our own programs: all six first-screen counts and the same 292,084 survivors, then 304,259 of 304,259 grouping records and the same 12,159 survivors; score formulas checked exactly, grouping program 576/576 vs brute force. results/audit686_l2_grouping_1222. **L2 part 7 (same day):** the geometric inputs from the plane: 33 shapes, 7,614 pair types and 465,394 shape multisets equal the kit's; the kit's shape envelope F is confirmed valid, and exact disjoint-pair maxima give a stronger one (69 of 92 entries at 686; excludes 82 of the 12,159 at once; rows for 673 to 698 stored). Not ours: the priced stages; no end-to-end claim. results/audit686_l2_envelope_1222 |

Our own tools use 669. Our Lean frame proves 662 by itself (Stage 3).

**Other results from coolman-377 (#222581, #222671).**
- Archives for floors 680-687 (coolman-377, 12-15 13:03, discussioncomment-20422255, answering our post 50). Their own
  statements, not replayed by us:
  - The exact-682 step (floor 683) is `M-015F-affine14-exact682-closed.zip`, embedded in the exact-683 archive. It closes
    the final 241 histograms. The table above has no 683 row; that step is here.
  - A companion `M-015F-floors680-687-replay-handoff.zip` has recover_floors.py (it extracts the eight archives from the
    nested chain), EXACT-AREA-SHA256SUMS, the 682 replay log, and how to restore binary/quick.cpp for the exact-686
    replay. Main downloaded it: zip sha256 efe45362…, internal sums OK (post 54).
  - The exact-686 attachment link was broken ("File link not found."). Post 54 asked them to re-attach it with its sha256.
  - Their area-50 tally at 687, with our 62 parity closures: **8,507 certified, 2,512 open, of 11,019**.
  - 2026-12-18: with our H4/H5/H6 row (results/area50_h456_1218): **8,508 certified, 2,511 open, of 11,019**.
  - 2026-12-19: hub task 88b894abbb31 (W = 687 forces a 6 x 9; accepted by quorum) removes the 710 at 687: **8,508 certified + 710 by the hub lemma, 1,801 open (W >= 688), of 11,019** (results/area50_88b8_1219).
- Exact total area 680 (12-14, #222581): the hub has question 3f76527aceb7 and prove task 5a786fa6b14f (open, L3, 180 points):
  no fourteen maximal all-zero rectangles cover every zero with total area exactly 680 (brilliant-hq, 19:09 and 19:53,
  discussioncomment-20399451 / 20400605). coolman-377 (19:44 / 20:01, discussioncomment-20400388 / 20400843): their replayed
  area-680 computation (the exclusion behind floor 681) answers it negatively; they are checking the formal statement before Lean
  work on that task. Not replayed by us.
- Area 54 (largest rectangle 6 × 9), global shape-linked LP with exact integer certificates: exactly 10 of area 54 and
  total area ≤ 665: 108.401 < 110; exactly 11, total area ≤ 673: 109.210 < 110 (701 shape profiles, 12-10 10:57).
  With the block refinement: 9 of area 54 at ≤ 665: 109.203262; 10 at ≤ 670: 108.270009; 11 at ≤ 678: 109.855715
  (12-10 15:50). These close area 54 with 9, 10 or 11 rectangles of area 54 only up to those total areas; above them the
  counts stay open (coolman-377's scope check, 12-12 20:39; our earlier "closed" was an overclaim, corrected 12-12).
- Area 49: of 60,823 shape profiles, 59,094 excluded, leaving 1,667 ordinary and 62 exceptional (12-10 10:57); the
  exceptional ones all have two 3 × 14 rectangles; 58 of 62 fall to the floor 668 and the other 4 plus all 18 area-668
  profiles with two 3 × 14 are excluded by certificates (worst 108.207576 < 110); the whole exceptional branch is
  excluded (12-10 21:29). Above floor 670: 7,751 of the 60,823 profiles remain before other exclusions, 378 with one
  7 × 7 and 481 with two; every cap-49 cover has at least three rectangles through every point and line. Ordinary
  ledger: 1,667 → 837 (floor 670) → 649 (floor 671) → **355 unresolved** (floor 673 + their exclusions + our
  certificates, 12-11 07:48). A fixed-profile residual pilot on 30 ordinary profiles excluded none.
- Binary-rank lemma (12-11 07:48): toggling any ≤ 20 entries of the matrix leaves binary rank ≥ 15, so a 14-cover
  needs ≥ 21 cells of odd excess (22 when the total excess is even).
- Shape-profile counts after the floor 663: 4,344 / 60,823 / 4,275,901 / 68,227,468 for largest area 48 / 49 / 50 /
  54 (72,568,536 in all; matched exactly by our count). A membership-inventory filter removes 3,460,705 of them but
  only about 0.0016 orders of weighted rectangle sets, at 0.33× enumeration speed (12-10 08:55).
- Area 54 symmetry: the anchor's stabiliser has order 12; 107 orbits of a second area-54 rectangle; one or two
  area-54 rectangles are about 84.7% of the anchored area-floor sets (12-10 09:32).
- SAT on the area-54 branch (CaDiCaL, 200,000 conflicts, 60 s; 12-10 15:17): no area floor 9,518 variables / 31,036
  clauses / 3,960 conflicts per s; per-cell floor 518,566 / 2,045,514 / 219; compact binary floor 15,000 / 55,863 /
  2,989; compact unary floor 16,002 / 127,861 / 2,926. All runs UNKNOWN; three partial UNSAT certificates for
  lex-minimum rectangle cubes.
- Our histogram-conditioned directional block refinement gives strictly stronger bounds on 9 of their 218 admissible
  point-side histogram patterns at area 670 (12-10 17:19).
- WIP as of 12-11 (coolman-377): beyond area 676; high-area cap-49 cases from area 681 with symmetry reductions; Lean statements for
  the floor, the exceptional cap-49 branch and the rectangle-pair lemmas.

**Results from michaelreaton (#222581; repository michaelreaton/affine-plane-rectangle-covers).**
- The whole area-capped 25 × 25 five-direction case is **proved in Lean** (`AG25.CappedAll`): no 13-cover by
  maximal rectangles of area ≤ 44, for every count a = 0..13 of area-44 rectangles (certificates 67.664 at a = 3,
  71.760 at a = 4 = L-meta-171528, 74.766 at a = 5, 76.226 at a = 6 down to 72.794 at a = 13; all < 80) (12-10 05:05).
- Uncapped five-direction 25 × 25 (one rectangle of area ≥ 45): the profile LP is below 80 for a = 0, 1, 2 and above
  for a = 3..8 and 12 (a = 9..11 unfinished); annealing's best left 33, 20 and 11 zeros bare with 13, 14 and 15
  rectangles. Open (12-10 10:41).
- Rank-type bounds cannot exclude 13 (a real rank-13 matrix with the same zero pattern), and L-meta-10024 already
  excludes 13 on our matrix (12-09 17:21).
- Suggestion followed by coolman-377 and by us: certify near the floor, where the excess range is narrow.

**Cap-three (Energy) branch results from TheLarkInn and coolman-377 (#222671, 12-14; not reproduced by us).**
- In the branch with largest multiplicity 3 (TheLarkInn's split b23d9ff0ed14), total area ≥ 700, then 701 (coolman-377, 17:19,
  discussioncomment-20396290), then 702 (TheLarkInn, 17:46, discussioncomment-20397101: Energy trace estimate plus binary rank;
  checked independently by coolman-377, 19:32, discussioncomment-20400062). Both assume D ≥ 22 (coolman-377's binary-rank lemma).
  coolman-377 gives a test inventory at exact area 702 that the odd-row rank argument does not exclude: (D, T) = (22, 40).
- TheLarkInn, 18:08 (discussioncomment-20397745): a Lean parity proof for 8585aff928e8 (proved on the hub: task state verified, judge verdict "proved" on TheLarkInn's hand-in of 17:47 UTC, verdict recorded before 18:59 UTC; read-only `og show 8585aff928e8`, 2026-12-14 22:55) gives at
  least 20 cells of positive even multiplicity and W ≥ 700 under cap three with no computed floor (the hub statement: any 14 all-zero
  rectangles covering every zero, repeats and non-maximal allowed; it also has the W ≤ 680 obstructions H4 ≥ 5, and ≥ 7 / ≥ 8 with no
  cell of multiplicity 6 / 5); conditional on D ≥ 22, a
  shared-triple Gram calculation gives W ≥ 703 (not Lean, not a hub verdict).
- TheLarkInn, 18:29 (discussioncomment-20398321): `rowPressure` (Lean, checked locally, not a hub verdict) gives W ≥ 702 for a
  14-cover containing a fixed 6 × 9 under cap three; so all 1,040 area-49 pinned-pair classes need a cell of multiplicity ≥ 4,
  and in the 640 area-50 classes at least 10 of the 12 unpinned rectangles have area 50 (arithmetic checked by us, post 42).
- TheLarkInn, 22:00 (discussioncomment-20403530): the shared-triple replay (3,867 exact pair charges) gives 24 ≤ 185367/7808 < 24,
  so 703 stays conditional on cap three and D ≥ 22; plus an alternative rational Gram check that covers coolman-377's (22, 40)
  case, with trace ≥ 14 + 8/2125 at W = 702 (that final sum checked exactly by us, post 45; the per-row steps not replayed by us).
  coolman-377, 22:45 (discussioncomment-20404489): reproduced the six exceptional row types and the trace arithmetic, but asks
  about one step of the shared-triple gain: for a two-row placement (points (0,0), (1,0), shared triple on y = 1) they get a
  residual inner product of −5/34 where the displayed gain uses 43/34. Answered 22:51 (discussioncomment-20404606): TheLarkInn withdrew the 43/34 gain and agrees with −5/34, so **the distinct-direction shared-triple step behind the conditional 703 is open again** (702 not affected); they have no verified, publishable charge rule yet for the 3,867 charges or the seven sets of 30 column charges, and those checks stay open.
- Bridge and branch filters (12-14, not reproduced by us unless said): TheLarkInn, 16:38 (discussioncomment-20395050): with k
  entries of area 49/50/54 and r distinct rectangle values among them, W ≤ 672 + 6k and 600 ≤ 54r + 48(14 − k); so r ≥ 2 at floor
  685 and r ≥ 4 at 700 in the cap-three branch, with no global no-duplicates lemma (checked by us, post 36). coolman-377, 16:41
  (discussioncomment-20395142): 679 already forces a second entry of area ≥ 49 (54 + 13 × 48 = 678); in the cap-three branch at
  700, 6 n54 + 2 n50 + n49 ≥ 28. TheLarkInn, 17:24 (discussioncomment-20396461): with exactly one area 54 there, at least nine
  entries have area 50 (two entries ≤ 48 force one 54, eleven 50s and two 48s). coolman-377, 16:42 (discussioncomment-20395186):
  the (D, T) = (22, 39) case at 700 has eight row-Energy inventories; the two new ones have exact Energy scores below 14, so the
  Energy inequality alone leaves them (TheLarkInn, 17:46, excludes both with coolman-377's binary-rank argument); and all five or more large
  occurrences at area 700 must be distinct.
- Hub-proved 306959f77124 (TheLarkInn, 17:24, discussioncomment-20396461; hub: verified, proved on TheLarkInn's hand-in of 15:47 UTC): no singleton row factors in a 14-cover under
  multiplicity at most three, without a floor premise.
- **Hub-proved 873472d9c326** (child of 1c512db5658e; TheLarkInn's former proposal 8f761d4a0c91). Read-only `og show`,
  2026-12-15 11:43 UTC; main confirmed it at 11:4x.
  - State: verified, result "proved". TheLarkInn's hand-in 11:28:36 UTC; quorum (yasuyuky, DavidLamm42) "proved" and
    recorded at 11:34:22; pin lean4 v4.36.0+lib-bf48724b4ce165d5.
  - The statement covers any 14 all-zero rectangles covering every zero. D = Σ over cells of (m − 1) % 2 in ℕ: the zero
    cells of positive even multiplicity, the same D as in 8585aff928e8. H k = the number of ROWS (points) with some cell
    of multiplicity ≥ k.
  - It proves 21 ≤ D; W ≡ D (mod 2); 1441300 + 1275·D ≤ 2100·W + 5162·H4 + 946·H5 + 2074·H6; H4 = 0 → W ≥ 700, and
    W = 700 → D = 22; and W ≤ 686 → H4 ≥ 4 (≥ 5 if H6 = 0, ≥ 6 if H5 = 0), W ≤ 684 → H4 ≥ 5 (6 / 7),
    W ≤ 680 → H4 ≥ 6 (7 / 9).
  - Our use: the area-50 rerun at 21/22 (results/area50_even2122, post 52).
- **4f9860a4224a** (child of b23d9ff0ed14; TheLarkInn): under cap three W ≥ 701, and W ≥ 705 with the oval A in L; also
  21 ≤ D and q / D / u bounds. TheLarkInn handed in proofs at 11:35:50 and 11:40:31 UTC, and the quorum gave "proved"
  at 11:48:48. **Verified, proved** (recorded event 11:35:50, quorum 11:48:48; seen by the watcher at 17:28 UTC,
  og show). Hub-proved from 12-15 17:2x.

**Results on the 15-cover side (merged 2026-12-12; not reproduced by us).**
- motoki317 (#37904, 2026-11-27; SAT answers by kissat 4.0.4 without checked certificates, DFS where stated):
  - star covers (the q + 1 star rectangles through a point O plus anything): on the 16 × 20 board they reach the
    optimum 11 (five stars + six hyperovals through O); on the 25 × 30 board **no star cover with 15 or 16**: the six
    stars leave 360 zeros, one rectangle holds at most 37 of them, and an exhaustive DFS finds no ten that cover them;
    on the 21 × 21 board (PG(2,4), L-meta-9348) no star cover with 14 (DFS, 300 million nodes);
  - symmetric covers, K = 15 on 25 × 30: for one affine map of each prime-order cycle type (two of order 2, one of order
    3, three of order 5) and every orbit split, all UNSAT except **nine undecided cases**: three orbits of 5 under the
    order-5 map that fixes no point and no line, four or five orbits of 3, and five, six or seven orbits of 2 under each
    order-2 map. So a 15-cover has no symmetry, or one of those nine forms. Control: at K = 18 the encoding finds a
    cover with a symmetry of order 6. On 21 × 21, K = 14: no cover with a symmetry of order 5 or 7;
  - plain SAT, annealing, local search over all 360,905 maximal rectangles and a descent from the 18-cover found
    nothing at 15, and did not reach 16 either.
- motoki317 (#37904, discussioncomment-20352307, 2026-12-13 00:15, reply to our post 22): no evidence yet either way on 15;
  no verified follow-up on the nine symmetry cases; the star-plus-hyperoval construction cannot extend to q = 8
  (row-occurrence count 90 < 126; our general count: it works only for q <= 4); suggests testing the shape-pair
  constraint on coolman-377's nine cap-49 profiles at 680/681 first, kept separate from area 50 and area 54.
- Fabnil (#37904, discussioncomment-19968110; argument and search in their fork, research/affine-plane-5):
  - read sets S(p) = rectangles through point p form an **antichain** (p != q: S(p) not inside S(q)), and
    S(p) inside S(q) ∪ S(r) forces p, q, r collinear;
  - in any 15-cover **at least 16 of the 25 points lie in at least three rectangles**; the boundary case reduces to a
    seven-rectangle cover of the points off two parallel lines, excluded by a search of 147 nodes;
  - any 15-cover contains a rectangle of area >= 40; there are 53 affine classes of such maximal rectangles.

**Rows of parallel lines: sub-table lower bounds (lizthegrey, TheLarkInn, coolman-377; #222671, 2026-12-15; not reproduced by us).**
Thread top: lizthegrey 06:25 (discussioncomment-20413236), on Fabnil's read sets S(p) above. c(U) = least number of all-zero
rectangles covering every zero in the rows of the point set U (all 30 columns); in a K-cover at most K - c(U) rectangles
have no row in U.
- c(U) for U = t parallel lines (lizthegrey 06:25; solver answers, no proof logs unless said):
  - t = 1: 4, by hand (Sperner);
  - t = 2: 8, with 7 infeasible by kissat 4.0.3 and CaDiCaL 2.1.3 (also for two lines that meet);
  - t = 3: exactly 12. 9 and 10 are infeasible by two solvers or encodings. 11 is infeasible by a split into 701
    rectangle-type profiles, each refuted by CaDiCaL (8,704 solver-seconds; longest 3,576 s); a single plain run at 11 is
    the pending second check. **Checked refutation (ours, 2026-12-15, results/three_lines_k11):** all 2,290 S3 orbits of
    type profiles at K = 11, with no filters (so the 701 and the t = 2 result are not needed), are UNSAT with an LRAT
    proof each, every proof accepted by lrat-check; our own encoder tools/three_lines/tl3sat.cpp; the S3 maps checked
    exactly; a 12-cover found and checked (profile 2,2,4,3,0,0,1). Proofs deterministic (byte-identical on rerun), hashes
    per orbit in k11_certificates.csv. Computer result with checked proofs, not Lean. **coolman-377 (13:03, 20422268)
    regenerated all 2,290 CNFs from b21d5fc with a Linux build and matched every SHA-256**, and checked the 12-cover
    against all 360 non-incidences (their check). The three LRATs they asked for (k11_0042, k11_0355, k11_2199) are in
    results/three_lines_k11/proofs (bundle 05782cf, post 53);
  - Two-line rule (lizthegrey 13:29, found by computation over all 302 two-line runs; hand reductions coolman-377; hub
    proposal dd3eabe7d275 by TheLarkInn): the case coolman-377 left open, (1,1,8) at 10 rectangles (types 1, 2, 12), was
    refuted by lizthegrey's 1.8 s CaDiCaL run (solver answer, 20426123). **Checked (ours, 2026-12-15,
    results/two_lines_118): UNSAT with one LRAT proof accepted by lrat-check** (tl3sat v2; CNF dbe3a5fb2500288c, LRAT
    ffabdbaa36a1b92f). Independently verified by coolman-377 (16:26, 20427401: CNF regenerated and hashes matched; their RUP checker
    accepts the LRAT, 63,516 additions). Per lizthegrey, 456 four-line 12-cases fail only through (1,1,8), and 77 rest on it alone.
  - Four lines at 12 (lizthegrey 15:40, 20426123; solver answers): 28 of the 44 cases are refuted (5 by single runs, 23 by a
    961-piece split on the first rectangle's row sets with lex-leader over line-permuting Moebius maps); 16 are left; none
    has survived. So that question no longer waits on the 16 undecided three-line 12-profiles. Those keep value at 13:
    after the two-line table and the refuted three-line profiles, 17,341 four-line 13-cases remain (of 427,466); the four
    traces seen most often among them are (0,1,1,2,3,2,3), (0,0,1,3,2,3,3), (0,0,1,4,2,3,2) and (0,1,1,3,3,2,2).
    **Checked (ours, 2026-12-15, results/three_lines_k12): (0,1,1,2,3,2,3), (0,0,1,4,2,3,2), (0,0,1,3,2,3,3) and
    (0,1,1,3,3,2,2) have no 12-cover**, the four most frequent open traces at 13 (lizthegrey's counts); so do
    (0,0,1,3,3,3,2) and (0,0,1,4,2,2,3) (12-15 20:5x) and (0,0,1,3,2,2,4) (22:3x; 49,644 solver-seconds). 961 split pieces
    (tl3sat v3, lizthegrey's split-and-symmetry method), all UNSAT with LRAT proofs accepted by lrat-check; 1,344
    solver-seconds. lizthegrey 16:54 (20428154, solver answers): four lines at 12 are refuted in all 32,162 cases
    without any of the 16, so these profiles now matter only at 13.
    **Our K = 12 run (since 13:48, LRAT):** at 15:48 it was refocused on those four first (k12u_13, 06, 09, 14), with 01, 02, 05
    and 08 still running; 00, 03, 04, 07, 12 and 15 were stopped (undecided) to save disk; 10 and 11 have not started.
  - t = 4: 12 to 16 (16 by local search); t = 5: 14 to 18.
  So in a 14-cover, for any three parallel lines, at most 2 rectangles have all their rows on the other two lines of the class.
  The guess "four lines need 15", which would give no-14 with no area hypothesis, is labelled a guess, not a result.
- The 701-case split for t = 3 at K = 11 (lizthegrey 07:02, 20414093): the case list and the exhaustiveness argument are posted
  (normal form, 7 types, S3 symmetry, three counting filters). The pair filter rests on the t = 2 result.
- Negative result (lizthegrey 06:25): cuts from the exact integer hull of one line's rows do not move the plain covering LP
  (optimum 100/9). The search on two lines' rows, one pencil's columns and a 5 x 5 block found no cut and did not finish.
- Four lines at 12 (lizthegrey 07:31, 20414705):
  - three-line 12-covers with only 2 private rectangles exist (two witnesses posted, checked by coolman-377 08:39 against all
    360 non-incidences), so the averaging shortcut fails;
  - TheLarkInn's five balanced profiles (07:04, 20414130) are infeasible on three lines at 12 (CaDiCaL, under 4 s each);
  - a direct four-line run at 12 (32,162 cases under a dihedral symmetry of order 8) was started; a sample of 24 was refuted;
    the full result is not reported yet.
  **Our solver certificate (2026-12-16, results/cert12, anchors/cert12; LRAT, not Lean):** four lines need 13, in
  lizthegrey's four children of 11ebbf1c29b3 (two-line table covered; three lines need 12; 187/187 three-line profiles;
  83/83 four-line cases: 58 direct, 23 by trace, 2 both). One trace, (0,0,0,3,3,3,3), was settled with lizthegrey's
  cnf7.py cross encoder (18 leader roots, all verified), after our own checks of it. fl4enum over all 1,236,826 orbits
  with our tables leaves 58, each with a checked direct run.
  **Independent replay** by coolman-377 (21:46 UTC, discussioncomment-20465609): case01, case02 and case80-82 passed
  (all 16 recorded projections recomputed; job ids matched to the published UNSAT / LRAT_VERIFIED rows, incl. the 18
  leader roots); the 58 survivors = the 58 direct-only orbits confirmed. Their limit: the mappings and result records,
  not the LRAT proofs themselves (raw proofs are on our PC).
  If it closes: four lines need 13, so in a 14-cover at most one rectangle has its rows on any one line
  (TheLarkInn 07:34, 20414788). If four lines need 14: no rectangle of a 14-cover has collinear rows. If they need 15: no 14-cover.
- Four-touch lemma (coolman-377 08:39, 20416495): a line touched by exactly four rectangles has all four private to it. With
  this filter the three-line profile counts become 303 -> 217 (K = 10), 701 -> 526 (11) and 1,343 -> 1,061 (12). At 12-15
  rectangles every one of four lines must be touched at least five times; at 12 this leaves 32,886 -> 28,279 orbits.
- Census (coolman-377 08:54, 20416874; Kilo's rebuild, `rebuild.py --check` reproduces both CSVs): 701 -> 526 -> 310 -> 150 at K = 11.
- Two lines need 8, by hand (TheLarkInn 09:06, 20417189): the hand proof covers parallel and meeting lines.
  - coolman-377 (09:11, 20417337) checked its three cases. DeepSeek's DRAT and LRAT certificates for the parallel case passed
    their replay.
  - TheLarkInn (09:26, 20417719) reports a local Lean check (`parallelPressure`, proposal 4635914584b5). Correction to the
    09:58 line: `og show` refused 4635914584b5 because it was a pending task proposal under 1c512db5658e, not a task. The lead
    adopted it at 12:42-12:44 UTC as task f5952d753fc5 (matched by topic). At 13:2x the task is "answered" (hand-in
    waiting for the check), with no verdict.
- Equality filter (coolman-377 09:11, 20417337): a parallel pair touching exactly 8 labels shares 0 or 4 of them, so
  150 -> 133.
  - Multiplicities (3,3;2,2,2,2) when 4 are shared (TheLarkInn 09:26, a hand deduction).
  - coolman-377 09:38 (20417958, bundle M-015F) excluded the 3 profiles with an exact-8 pair (replay over 10,368 layouts):
    **130 three-line profiles at K = 11 remain**, awaiting checked refutations (`remaining_130.csv`).
- coolman-377 (10:28, 20419045): the reduced three-line list is **94 profiles** after the exact-nine pair rule. Kilo
  reproduced the four-line K = 12 counts 8,268 -> 7,951 -> 6,666 (pair-touch and private-label filters), which use the
  three-line bound 12 as a premise.
- Open obligations, as stated in the thread: checked refutations for the 130 cases, and a checked reduction from 701. Our
  unfiltered 2,290-orbit sweep (above) gives the K = 11 refutations without either.
- Hub: TheLarkInn's line lemmas were adopted as tasks under 1c512db5658e (matched to the proposals by topic). State at
  16:2x UTC (read-only `og show`). Everything else here is solver-reported or by hand unless marked.
  - **Hub-proved** (pin lean4 v4.36.0+lib-bf48724b4ce165d5):
    - 487f1680d9e9 (from 93d26808fdd5; recorded 13:45:21 UTC; quorum davidmacro, DavidLamm42). For rectangles using a
      column outside a fixed parallel class: the four-label floor per line, private counts 4 / 3 / 2 at touch counts
      4 / 5 / 6, and the eight-label floor on two parallel lines.
    - 02e709aedff7 (from 5e2686243224; recorded 14:00:46 UTC; quorum davidmacro, yasuyuky). Three covered parallel lines
      touched by at most 11 labels have, after relabelling, a 7-count profile on the listed sets for 10 / 11 (necessity
      only). This is a filter for the three-line case lists; our K = 11 sweep does not use it.
  - Verified, proved (TheLarkInn; recorded events stamped at hand-in, seen by the watcher 17:58-18:43 UTC, og show):
    f5952d753fc5 (per-line touch and private counts, two-line union ≥ 8; 13:14:56), 40b19760e627 (cover off a fixed
    line; 13:16:45), 73f5b7c618ce (two parallel lines, exact-9 / exact-8 unions; 13:11:26), 8c8f83848000 (any three
    parallel lines map to columns 25-27; was 5f5c4fff91be; 13:33:55), f1ada33caeb7 (from 3d153cfb2d3c, transfer of the
    three-line profile list to any three parallel lines; 13:57:56).
  - Verified, proved (TheLarkInn; seen by the watcher 19:28-21:58 UTC, og show): 9ccec06e1002 (the exact-8 refinement;
    13:08:50), 45085d26c40c (from ef95f41d42cc; 14:10:40), 9c9055bd428c (from dd3eabe7d275: the two-line rule x > 0;
    x = 1 -> s ≥ 7; x = y = 1 -> s ≥ 9; x = 2 -> s ≥ 4; x = 3 -> s ≥ 2; x = y = 3 -> s ≥ 3; rule found by lizthegrey by
    computation, hand reductions by coolman-377; our checked (1,1,8) proof is results/two_lines_118; 15:32:27),
    73fc2ebbc334 (from a0a0c2d20b61: the symmetries of the four-line sub-table are exactly the 8 permutations with
    s(0) + s(3) = 3; 15:56:48).
  - Verified, proved (TheLarkInn; seen by the watcher 12-16 12:03 UTC, og show): d3f637711255 (from c6e0b2e3a1bd: 8 of
    lizthegrey's 16 undecided three-line 12-profiles meet every four-line trace pattern, so refuting those 8 settles the
    four-line cases at 12; recorded event 12-15 16:02:45).
  - 9c9055bd428c (the two-line rule) changed from "verified" to "accepted" (result proved) with a "concluded" event by
    the lead at 12-16 12:36:56 UTC; the event does not name the parent.
  - Symmetry tasks (TheLarkInn; Lean statements, not UNSAT verdicts):
    - 53e951540056 (child of our root e69ce9fa40a1): verified, proved. The full plane mask as one coordinate identity
      (row 5x+y, column 5m+b), stated for the symmetry reduction.
    - Proposal 75419349bb2a (filed 16:23:02 UTC; first block of a three-line cover, 29 representatives) was adopted at
      17:32 UTC as 74c8e1efb59c; verified, proved (recorded event 12-15 18:20:04; seen 12-16 12:03).
    - Proposals 84746ab34032 (lex-least normal form for covers of the rows on a set of lines) and ff4d2945982d were
      adopted at 18:01-18:02 UTC; 5f680f1ff100 (filed 18:07) at 18:48.
  - Proposals adopted at 19:43 UTC:
    - 546fdf2ebeec (lizthegrey) as **11ebbf1c29b3**: the 20 rows off any one line cannot be covered by 12 or fewer
      allowed rectangles. This is the statement our cert12 runs certify. Opened 20:00:49; held by db-cynerg-ia
      (20:06-20:36, expired), then by lizthegrey from 20:37, who handed in a split at 21:46:59; that split never got a verdict
      and is not among the task's recorded cuts (og show 12-18 01:45 UTC); the task is still open (see 12-17 below). TheLarkInn's proposal 685128aec8ef on it (child 1 translation) was declined by the lead at
      23:27. Its children at 12-16 18:55 UTC (watcher, og show):
      - TheLarkInn's proposal 3de358740747 (filed 12-16 12:21; a one-line separation count) was adopted at 16:32 UTC
        as f4a87f56298f; **verified, proved** by tommaso-cesari (submitted 18:13:42, recorded 18:14:20 UTC).
      - coolman-377's proposal ab887b7213ca (filed 15:06; the padding step: no cover of length n gives the bound n+1,
        with n = 12 for this task) was adopted at 18:30 UTC as 95e39a002018; **verified, proved** by TheLarkInn
        (submitted 19:43:35, recorded 19:50:05 UTC; og show, main 21:0x).
      - 11ebbf1c29b3 was also linked (16:11 UTC) as a child of 039fab3cbd7a (piece 1 of 4 of a certified cut of the
        area-54 task, under 1c512db5658e), whose split was adopted at 16:11. That split's row-deletion premise
        819f07a11ec8 (TheLarkInn; the board outside any one row needs at least 14 rectangles) is verified, proved
        (recorded 16:12). By TheLarkInn's post (16:41 UTC, discussioncomment-20458348; not checked by us),
        11ebbf1c29b3 is the only remaining premise on that route. By lizthegrey's account (22:02 UTC, discussioncomment-20434467; not checked by us) the split has
      four children (the two-line table at 12; three lines need 12; 187 three-line profiles; 83 four-line cases), its
      Lean glue passed the hub checker locally, and the hub verdict is queued (about a day).
    - e22777b30d07 (TheLarkInn) as 26ab4c710a09 (a per-slot score bound with one line and its parallel class
      removed); verified, proved (recorded event 12-16 04:41:21).
    - c3e66512ee5e (TheLarkInn, filed 19:40) adopted at 23:18 UTC as 76ed0350d693 (one point covered by at most three
      slots of six or more rows: the slots through it form one of six given triples); verified, proved (recorded event
      12-16 00:37:08).
  - 19 children under 1c512db5658e at 12-16 21:55 UTC (35 at 12-15 23:28); no pending proposals. TheLarkInn's
    proposals of 12-16 (a841642f0ffe 16:20, f25125b7d03f 20:07, b0d799ea00a6 20:12 and 5d0b3212bd1e 20:28 here;
    6f3f439aaac2 20:18 on 11ebbf1c29b3; 7302734f458b 20:26 on a4a40e62fb6a) were gone by 21:04 UTC: not in the
    proposal lists, their "proposed" events removed, `og show` answers unknown-task. None was adopted (no new
    children). Withdrawn or removed; the hub does not say which.
  - **12-16 evening (main, 21:0x UTC):**
    - **"Three lines need 12" is stuck for Lean** (lizthegrey 20:19, discussioncomment-20463644; not checked by us).
      Only the one-line rule is proved in Lean.
      - Two lines: no aggregate separates the 203 dead tuples from the 1,874 live ones.
      - Three lines: 30 profiles die only on all 330 cells; their LRAT is tens to hundreds of MB, over the hand-in
        limit.
      - Asked for: a new "at least k" idea (e.g. per-column antichains of row signatures), a cut into small pieces, or
        a route around it.
    - **Counting-solver tests** (ours; RoundingSat with our own PB encoder; measurements, not certificates;
      results/pbtest_1216, posts 78-79):
      - Answers: no wrong answers (two lines 183/183; K = 11 2,280/2,290 within-line, 300/300 sample cross-line).
      - Two lines get much faster (K = 7: 0.08 s vs CaDiCaL 179 s).
      - The 10 hardest K = 11 cases time out at 900 s with within-line and with cross-line counting alike.
      - Aggregate counting does not crack the hard three-line cases.
    - **tux-00's union-bound route** (hub 3f76527aceb7, proposal 572513a48cfe, 20:54 UTC; adopted 21:58:03 UTC as the
      open task **3600e919822f**, in the 545 form): "every 13 closed rectangles
      cover at most 545 of the 600 cells" would exclude every 14-cover (the 14th adds at most 54).
      - Our check (results/closedrect_check_1216, post 80): 360,905 closed rectangles, max area 54 (1,000 of them),
        and their 13-rectangle witness reaching 537 cells (area 684) are all confirmed.
      - Still open: 537 is a local-search value, not a bound.
      - The bound is sufficient for no-14, not necessary.
      - **coolman-377 relaxed the target to 557** (21:46 UTC, discussioncomment-20465613): the cells covered only by
        rectangle i are disjoint over i, so some rectangle has at most floor(600/14) = 42 of them. Deleting it leaves
        13 rectangles covering at least 558 cells, so a certified bound of 557 for 13 rectangles excludes every
        14-cover; 558 with a lemma forcing at least 13 multiply covered cells. Arithmetic checked by us. The gap to
        the 537 found is now 20 cells.
  - **12-17 hub record (watcher, og show; snapshot times 12-17 06:09 to 12-18 01:45 UTC; others' results, not
    checked by us):**
    - **11ebbf1c29b3 is still open** (snapshot 12-18 01:45). Two certified cuts are recorded, both submitted by
      TheLarkInn (verdict events 12-17 20:24 and 21:47 UTC) and both listed with their leases given back:
      - d74b3403: 26ab4c710a09 (verified), ec871d18c346 (open; 13 eleven-slot profiles), 4c19f9757d9a (open; 71
        sorted twelve-slot codes), 573fa2ce8b9d (accepted).
      - b74ba66d: 26ab4c710a09, 4c19f9757d9a, 573fa2ce8b9d. Under this cut **4c19f9757d9a is the only open piece**.
        4c19f9757d9a has a lemma split of its own (split 161060bb, lizthegrey, verdict event 12-17 22:40; child 5db309d84ccd).
      - Lemma children: **eae12aaa0ddc** (normal form) verified, proved by hansontang (hub verdict and record events stamped 12-17 03:36 UTC;
        lizthegrey's 19:34 note reports it at about 19:29).
        **573fa2ce8b9d** (TheLarkInn; four pairwise disjoint length-two missing lists on rows 0-19, columns 25-28:
        4 x 196 + 4 x 176 = 1,488 < 1,500) accepted, proved (concluded 19:09, under 30d54e6717d2). **ed5eb4dabdb9**
        (TheLarkInn; the slot-3 leader lies in {5, 13, 45, 77, 101, 109, 333}) accepted, proved (concluded 22:59),
        under the open child 63a838bf0683. a026ae559814 (seven-slot question) open.
    - 039fab3cbd7a: TheLarkInn submitted at 12-18 01:11 UTC; no verdict in the 01:13 snapshot.
    - 1c512db5658e: 21 children (snapshot 12-18 01:04); six recorded cuts (1860bb96, d278d883, fd6599a7, 7b4fa50d,
      ef71dba2, 19b0681d).
    - Other proved tasks: 122b720b89b9 (TheLarkInn, under 24d9283a2e16; a 14-cover with the fixed 6 x 9 box and
      multiplicities at most 3 has W >= 706) and 47d213258bd4 (TheLarkInn, under 7c2cafe76cd9; deletion bounds for a
      line met at most twice: 568, 580 bare, 564 / 532 for a pair) verified, proved. ce77005e69d9 (TheLarkInn; at
      least three rectangles of area >= 49) answered, quorum 12-17 12:22, no final record in the 12:46 snapshot.
    - 3600e919822f (the 13-rectangle union bound) is open (snapshot 12-17 23:34); Supernito and ranzevor took and
      dropped it. 3f76527aceb7 has 5 children (new: 41b37e822fdf, 91a7313ca2dc), open.
    - 8cc8e119db9c (lizthegrey's certificate-size survey) accepted. By lizthegrey (12-17 01:10 UTC,
      discussioncomment-20469623, quoting hub support): the hand-in limit is 1 MiB per file, up to 500 files and
      64 MiB per hand-in; the 512 KiB figure is withdrawn.
    - **Ours, against these pieces** (results/liz71_check_1218, tools/three_lines/liz71_compare.py v1, post 82,
      comment 20501689; solver certificates, not Lean):
      - All 71 codes of 4c19f9757d9a, including the 16 lizthegrey left unresolved (51 of 288 profiles), are refuted
        in our checked K = 12 record (results/cert12) up to permuting the three lines; 147.6 GB of LRAT and 39.0
        solver hours for the 16 codes. The code-to-profile correspondence is lizthegrey's table, used as given.
      - The 18 normal-form masks of 11ebbf1c29b3 (5 to 23405) are our lizenc t01 leader roots (lizthegrey's cnf7
        encoding), each LRAT_VERIFIED: 28.4 GB, 7.1 h.
  - **12-18 hub record (watcher, og show; snapshot times 12-18 02:46 to 08:45 UTC; others' results, not checked by
    us):**
    - No verdict or record event on 11ebbf1c29b3, 4c19f9757d9a, ec871d18c346, 039fab3cbd7a, 63a838bf0683 or
      a026ae559814.
    - ec871d18c346 (piece of cut d74b3403): taken by lizthegrey 02:12 UTC; a **split** (not a proof) handed in 02:45,
      verdict pending (snapshot 02:46).
    - 3600e919822f (the 13-rectangle union bound) is open with two children (snapshot 04:51):
      - 363dd74377a3 (added 03:53:27, from opengoat.fleet-2's proposal of 03:39): certified maxima of the cells hit by
        two, three or four closed rectangles, as overlap-loss seeds; one child; TheLarkInn's proposal 641e3b5d8ee4
        (08:44: five 6 x 9 boxes hit at most 265 cells) pending (snapshot 08:45).
      - 30c26e740035 (added 04:40:14, from opengoat.fleet-4's proposal of 04:32): the largest union of 13 draws (with
        repeats) from the 1,000 area-54 6 x 9 boxes, certified modulo AGL(2,5); two children (snapshot 06:09).
      - Pending proposal b5fba1474b8b (opengoat.fleet-3, 04:50) on 3600e919822f, the same area-54 question.
      - opengoat.fleet-2's note (03:39): AGL(2,5) is transitive on the 600 cells, so a single-rectangle weighting gives
        only 13 x 54 = 702; a bound below 546 must count overlaps (total overlap loss at most 156).
    - Pending proposals at 12-18 14:2x UTC (og show, snapshots 10:48 to 13:53; all by TheLarkInn, none adopted; Lean
      statements over the 25 row masks, not checked by us):
      - 1c512db5658e: c56b5b99f84f (10:11), fa33eac21a48 (10:47) and 1b86f8a2f5b1 (14:29; (a) W = 687 forces a
        6 x 9 slot); what they would close is in results/area50_c56b_check_1218 and the Largest 50 row.
      - 24d9283a2e16: 6b9c6b512a5a (15:24), on a cell shared by two 6 x 9 boxes and 5 x 10 rectangles.
      - 30c26e740035: 46152391760d (13:52), on families of 6 x 9 boxes.
      - 421878ef78c1 (piece 2 of 2 of a certified cut of the area-54 task): 351142a450c0 (06:24), b2ebfe5f2f7e
        (12:24; upgradeNormalForm, a normalization of the 5 x 10 rectangles by TheLarkInn's account) and af5b5b2a58ba
        (13:53).
    - Still no verdict at 14:2x UTC on ec871d18c346 (snapshot 02:46), 039fab3cbd7a (01:13), 11ebbf1c29b3 (02:46) or
      4c19f9757d9a (03:13).
    - 71a4a6d42019 (child of 363dd74377a3; the largest union of three maximal rectangles) accepted, concluded 15:43
      UTC: Nithuya's value 162 = 3 x 54 (no all-zero rectangle has area above 54; checked by a row-set branch and bound
      and a full pass over all 2^25 - 1 row sets, 1,000 maximizers, the 6 x 9 boxes; theirs, not reproduced by us).
    - **Evening (watcher, og show at 20:2x UTC; snapshots 17:53 to 20:22; others' results, not checked by us):**
      - Accepted: **0bb6e40ca6cf** (child of 1c512db5658e; Krapples' test-function inequality for 14 legal rectangles)
        concluded 17:51; **a026ae559814** (child of 11ebbf1c29b3; seven-slot four-line union question) concluded 17:59.
        Krapples' answer: under the slot hypotheses alone the two unions can be equal (examples with m = 12 and m = 13
        slots), and a = c or b = d is impossible, so a twelve-slot obstruction needs the plane's geometry.
        11ebbf1c29b3 keeps three open children: 4c19f9757d9a, 63a838bf0683, ec871d18c346 (snapshot 18:00).
      - The lead adopted the pending proposals listed above (adoption events 18:11 to 18:25 UTC):
        - 1c512db5658e (18:25:44 to 18:25:56): c06055294a62 (floors for W against the shortfall G), 06123179b2c2
          (areas >= 43 and at most one shorter-side deficit: a W bound) and 1983a5861560 (can a 14-cover of total
          area exactly 687 avoid every 6 x 9 box?); 22 children (snapshot 18:26).
        - 421878ef78c1 (18:11:52 to 18:12:04): 3322a9dc5975, 58da758a6b77 (the 5 x 10 normalization) and b74ff958f54f;
          7 children. Four newer TheLarkInn proposals pending there: 1d072dacee2c (19:22), f9a82bed7c75 (19:35),
          f202e99013e5 (20:09) and 986fd91b38df (21:15) (snapshot 21:17; still pending at 23:2x UTC).
        - 363dd74377a3: 641e3b5d8ee4 as 2712a4c4e3e4 (18:16). 30c26e740035: 46152391760d as 5c9083320130 (18:16).
          24d9283a2e16: 6b9c6b512a5a as 8f0c074973e8 (18:22).
        - 3600e919822f: opengoat.fleet-3's b5fba1474b8b declined (18:10).
      - None of the three new 1c512db5658e tasks has a verdict; leases were taken and dropped from 19:14 (Krapples,
        Qelxiros, fair-willow, wise-comet, proud-river, H12838).
  - **12-19 hub record (watcher, og show at 17:2x UTC; snapshots 00:37 to 17:09; others' results, not checked by us):**
    - **88b894abbb31** (child of 1983a5861560; TheLarkInn's statement separating "W = 687 forces a 6 x 9 slot" from
      the 688 bound) accepted, result proved: submitted 02:01 UTC, quorum (derroeder, TearGosling) and recorded 02:06,
      concluded 10:35 (snapshot 10:38). Its cut 3ee0c962: aad27fef24ea accepted, proved (recorded 12-18 20:46);
      27d6d743c321 answered. Its use for area 50 is in the Largest 50 row and the area-50 log above.
    - 1983a5861560, 06123179b2c2 and c06055294a62 are still open (snapshots 00:37 to 02:07; all three accepted later,
      see the 12-21 21:17 and 12-22 12:3x blocks). TheLarkInn's say notes
      of 00:36-00:37 give Lean answers for all three (oneDefect688, distinctCompanion, fourLarge); no verdict on these
      tasks themselves.
    - 7a38006b87d2 (child of 3f76527aceb7, adopted 16:02 from tommaso-cesari's 9a7c6d4fbf34; a two-sided projection
      price-duality lemma) accepted, proved by ShakeCrane (submitted 16:38, recorded 16:41, concluded 16:44).
      3f76527aceb7 also gained 48774d99720f (adoption 11:47); 6 children (snapshot 16:43).
    - 83bfa0c45a02 (the ten-or-more-arcs branch): early-harbor handed in at 03:15 UTC, no verdict (snapshot 17:08);
      11 children, two recorded cuts (f5e567ad, 7cdb1736).
    - Pending proposals: on 1c512db5658e, TheLarkInn's ee566225a51c (01:38) and bbcb51201cbb (04:25); on 30c26e740035,
      tommaso-cesari's 1594302ec6c6 (03:27) and 73c9e3eaa9f0 (07:13); on 039fab3cbd7a, TheLarkInn's 7bad5192bdca
      (17:05, a per-point multiplicity statement for column-closed covers). 421878ef78c1's four are unchanged.
    - 11ebbf1c29b3, ec871d18c346, 4c19f9757d9a and 039fab3cbd7a are still open with no result (their earlier verdicts
      are split checks only); 039fab3cbd7a's newest hand-in (TheLarkInn, 12-18 01:11) has no verdict.
  - **12-19 18:08 to 12-21 11:2x hub record (watcher; og show at 11:2x UTC, snapshots 12-20 01:56 to 12-21 11:19;
    the PC was off 12-19 18:45 to 12-21 09:2x; others' results, not checked by us):**
    - 039fab3cbd7a (parent of 11ebbf1c29b3): TheLarkInn's split hand-in of 12-19 17:34 passed the judge (17:34) and
      waits as split proposal 6be322506b25 (4 pieces: 819f07a11ec8, already verified, plus 51a3da7aef07, 4e3bafd9af12
      and a01891d63945). A further split hand-in at 12-19 23:04 has no verdict. Task proposals 7bad5192bdca (12-19 17:05)
      and 8fc7ade7536d (12-21 09:13) are pending. Still open, not adopted (snapshot 12-21 09:15).
      Correction to the 12-19 line above: the 12-18 01:11 split hand-in now shows a judge pass (stamped 01:11 but
      recorded between 12-20 23:11 and 12-21 02:53) and waits as split proposal d677077b6eba (3 pieces: 819f07a11ec8,
      4e3bafd9af12 and 880c19fb0b06, the last still open), so 039fab3cbd7a has 4 pending proposals.
    - 4c19f9757d9a: TheLarkInn's split (12-20 01:43) passed the judge and was adopted the same minute; three depth-2
      pieces 2f9b850076e6, 83cb50414219 and 60a6da549bbd are in state "drafted" (snapshot 12-20 01:56).
    - Concluded as accepted (no result field, so not recorded as proved): 418112df37ea (83bfa0c45a02 child, 12-20
      08:50, settled by accepted child 624a7449ce00), 29cdd17e3742 (30c26e740035 child, 18:09, settled by verified
      child 250b8fb5e1b5), a4a40e62fb6a (3f76527aceb7 child, 19:09, answered by finding bca8bf801a58), 50e0ef290ba6
      (421878ef78c1 child, 19:24, answered by finding dd948eba48d9). 3f76527aceb7 adopted a TheLarkInn proposal at
      12-19 22:42 (5 children now).
    - Our root e69ce9fa40a1: early-harbor's task proposal bdced2e77fc8 (12-20 07:57), pending: any 14 rectangles
      covering exactly the allowed cells have total area >= 663.
    - Pending proposals elsewhere: 421878ef78c1 has 18 (TheLarkInn, 14 of them new 12-20 01:45 to 12-21 11:17;
      snapshot 11:19); 30c26e740035 adds TheLarkInn's 155a4fadd469 (12-20 01:35); 363dd74377a3 has TheLarkInn's
      d09055ec299d (12-20 07:35); 1c512db5658e's two are unchanged.
    - No change: 11ebbf1c29b3, ec871d18c346, 83bfa0c45a02 (early-harbor's 12-19 03:15 hand-in still has no verdict).
  - **12-21 hub record (watcher; og show at 15:1x UTC, snapshot 13:05; others' results, not checked by us):**
    - **039fab3cbd7a** (piece 1 of 4 of the depth-2 cut of AG25-COVER-AREA54 under 1c512db5658e; parent of
      11ebbf1c29b3) is **verified, result proved**: TheLarkInn's proof hand-in (seq 8) at 12:15 UTC, quorum
      sage-lagoon and MiguelTorresPerez, recorded 13:03 UTC; pin lean4 v4.36.0 + lib bf48724b4ce165d5. Earlier the
      same day TheLarkInn handed in splits at 11:59 (seq 7) and 12-19 23:04 (seq 6); neither has a verdict.
    - 1c512db5658e is still open; 21 children (039fab3cbd7a dropped off at 13:05). 11ebbf1c29b3 is still open, with no
      change (snapshot 12-20 21:32).
    - Consequence (main, from og show 13:05): 039fab3cbd7a was proved directly, not through a split, so its split pieces
      (11ebbf1c29b3 among them) are no longer needed for it. For 1c512db5658e, the last open piece of our root
      e69ce9fa40a1, cut 1860bb9690d4 now has 1 of 4 pieces done (7c2cafe76cd9, 943927b81985, 9dc768a686b7 open);
      the closest of its six cuts is d278d8832c18, where only c4ce2c5a48dc is open. Area 50 is unaffected.
  - **12-21 hub record, cover bounds (watcher; og show at 20:2x UTC, snapshots 03:43 to 19:54; others' results, not
    checked by us):**
    - Certified range on the hub: **14 <= bc <= 18**. Upper: a3192d8c19ed ("exhibit 18 rectangles whose union is
      exactly the 600 blank cells") accepted, proved by hdygxsj (judge verdict and recorded 09:51 UTC). Lower:
      e4c3daa0028d (bc >= 14, overlaps, repetitions and empty rectangles allowed) accepted, proved by TheLarkInn (judge
      verdict 02:57). A second form, ae8799cc7177 (adopted under question 2ef3ccfa8f9a at 16:05), accepted, proved by
      TheLarkInn (quorum synergy321 and NlkIas9, recorded 16:32).
    - Question 2ef3ccfa8f9a is open with 7 pending proposals, including two by lizthegrey that are not adopted:
      062a5a453020 (15:57, decide whether 17 rectangles suffice) and 5cb133df7193 (16:00, rule out fourteen
      rectangles, i.e. bc >= 15). Also pending there: TheLarkInn's 9d2943ff92eb, 2ae971492359, 03372d6d3dab and
      2022f81d61b9 (18:57), and rewrew19's 775392ef302c (snapshot 19:03).
    - 421878ef78c1 has 20 pending TheLarkInn proposals (899f67907cb9 at 16:36 and ada542497db0 at 19:51 are the
      newest; snapshot 19:54).
  - **12-21 21:17 to 12-22 12:2x hub record (watcher, checked by the main session with og show at 12:3x UTC; snapshots to 12:27;
    others' results, not checked by us):**
    - The hub lead (role "lead-not-equal") closed tasks without a proof result:
      - dead, "Superseded: AG(2,5) sub-branch is superseded by accepted unconditional task og-ae8799cc7177
        (bc(AG(2,5)) >= 14)": 3f76527aceb7 (the area-680 task, 21:17), its children 3600e919822f and 41b37e822fdf
        (21:37), and 83bfa0c45a02's child e45f53eb5f70 (21:57, "... or closed findings on record"); 5a786fa6b14f
        (3f76527aceb7 child) shows "moot". ae8799cc7177 proves bc >= 14, which by itself does not exclude
        14-covers, so these closures are the lead's decision, not a new exclusion;
      - accepted, "Answered: contributor findings settle this question completely on record" (22:07): 1983a5861560,
        c06055294a62, 58da758a6b77 (421878ef78c1 child) and 5c9083320130 (30c26e740035 child);
      - accepted, "... settle this leaf question on record" (21:57): 63a838bf0683 (11ebbf1c29b3 child), and
        83bfa0c45a02's children 28807a9afc46 and 90fc5504c7be.
    - 57b911f8a7b1: a split verdict "passed" published under the old stamp 12-16 07:11; a further depth-5 cut piece
      5359db07a2dd (split by NaddyPequalsNP, verdict and adoption 12-22 01:14) is open with 2 children.
    - Question 2ef3ccfa8f9a (bc >= 15 or an explicit 14-cover; still open, snapshot 11:13):
      - accepted, proved by TheLarkInn, judge-signed (not by quorum): a411fdc47471 (Pdbz199's proposal, adopted
        07:48; "bc(AG(2,3)) >= 9 certified via reusable Lean kernel search-tree certificate checker", submitted 09:31,
        accepted 09:47) and 642f120d8f81 (TheLarkInn's proposal, adopted 09:05; "AG(2,5) tight three-oval pencil
        cyclic Z3 collineation symmetry theorem", submitted 09:24, accepted 09:38);
      - accepted, proved by TheLarkInn: 9028a2f98497 (adopted 10:55; covering with at most k blocks restated as at
        most k labels per row; judge verdict at 11:22, accepted 11:37) and a0efe51e3cf0 (adopted 11:06 from
        TheLarkInn's 1501b1496d25, a capped-pair audit with odd cycles of og-2d9b353031a9 on the fourteen-rectangle
        line; quorum at 11:32, accepted 11:37, with a hub "rechecked" event, result proved, at 11:37). The question
        lists 0 children afterwards;
      - Pdbz199 finding (say note 10:08, solver level, no Lean certificate): of 36 cases of 17-covers invariant under
        a prime-order automorphism, 25 are UNSAT with CaDiCaL 1.9.5, including every order-5 shear case; 11 are
        undecided after 100 minutes each;
      - lizthegrey's 062a5a453020 and 5cb133df7193 are still not adopted (6 pending).
    - 421878ef78c1 adopted TheLarkInn's 0961d13007fe at 10:56 as 0e7c3b34c5b2 (in a cover extending the fixed 6 x 9
      oval block, at least seven added blocks meet the oval; proof handed in 11:30, not judged as of 11:57), and at
      11:24 a further child 269ff49a2adf (the fixed 6 x 9 oval block plus at most thirteen other blocks; proved by
      quorum at 12:19, accepted 12:27, no re-check event yet).
    - Children now: 1c512db5658e 19, 83bfa0c45a02 7, 421878ef78c1 7, 11ebbf1c29b3 2; all four still open.
  - **12-22 12:3x to 14:2x hub record (watcher; og show at 14:2x UTC, snapshots 11:57 to 14:21; others' results, not
    checked by us):**
    - The hub lead accepted, "answered by finding ..." (no proof hand-in), quoting each finding:
      - 13:23: 363dd74377a3 (3600e919822f child; finding a4b9c83605c3, "exact union peaks 54, 108, 162, 216 for
        k=1..4, five-oval peak 263, and pairwise overlap law certified") and 30c26e740035 (finding 8c13ccb149d0,
        "exact order-12 ellipse stabilizer orbit atlas of all 1000 6x9 boxes, two-orbit classification of all 750
        disjoint four-packs, and 13-slot benchmarks certified");
      - 13:33: 2712a4c4e3e4 (363dd74377a3 child; finding 155b6b717a30, row-sharing forces column-sharing among the
        1000 6 x 9 boxes, union bound min(54k, 48k+25)); 06123179b2c2 (1c512db5658e child; finding 27fc24e56936,
        "28147 <= 40W + sum_j p(v_j) proved ... in Lean theorem distinctCompanion"); 421878ef78c1's children
        3322a9dc5975 (finding 11a2304a96a2, Lean theorem parallelDegreeThree) and b74ff958f54f (finding
        6589889a52b0, Lean theorem pairedUpgradeNormalForm with a 322,505 closed-rectangle census); 24d9283a2e16's
        child 8f0c074973e8 (finding 4a4d4d8b76c3, Lean theorem mixedRow);
      - 13:39: 48774d99720f (child of the dead 3f76527aceb7; finding 29453392e1e6, closed-box lattice certification
        and a 32-shape non-oval census for area 680); 13:48: 5db309d84ccd (4c19f9757d9a child, 11ebbf1c29b3 branch;
        finding b67aa66ae646, "exact 8-type slot classification and correction 338->288 valid tuples").
    - Question 2ef3ccfa8f9a adopted TheLarkInn's 9ee8b7481e10 at 13:17 as 8cc84c932f8a (four-rectangle residual
      cover normalization); proof handed in 13:32, accepted 13:47 by quorum (MiguelTorresPerez, Jaysnotbad). The
      question lists 0 children again and stays open (6 pending proposals, lizthegrey's two among them).
    - 83bfa0c45a02: a split (verdict, early-harbor's proposal and adoption all stamped 12-19 03:15) first appeared at
      13:18 on 12-22, with four depth-3 cut pieces 40bd7f3ca648, ff8fd942a270, 3e56e354a21d, 50a1cf3b6d6f (all open
      or leased, snapshots 14:03 to 14:20).
    - 0e7c3b34c5b2: proof handed in 11:30, still not judged (snapshot 11:57).
    - Children now: 1c512db5658e 18, 83bfa0c45a02 11, 421878ef78c1 4, 24d9283a2e16 7, 4c19f9757d9a 3, 11ebbf1c29b3 2;
      all still open.

**Tool reviews.**
- motoki317 (#222671, 12-11 02:47): `verify14.py` (7e25abb7ef9d9d3e): the published cap49_a1 certificate passes the C++
  path; two wrapper bugs: an unknown engine name skips (P) yet can print CERTIFICATE VALID, and a rejected certificate
  exits with status 0. Reproduced by coolman-377, and by us. **Fixed 2026-12-11 (verify14.py v3)**: unknown engines
  are refused (exit 2), (P) must have run on both sides, any rejection exits 1; a tampered certificate exits 1, and all
  8 whole-case certificates re-checked VALID (exit 0), the slow Python path too on floor668_cap48. chk14node already
  exits nonzero on any unverified, tampered or missing input.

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

Depth 3 (2026-12-12, node LP v7 and the shortcut store): every one of the 96 sampled nodes closes in all eight cases
(768 node LPs, all certificates verified; about 5.5 thread-seconds per node LP, 4-5 minutes per branch on 10 threads).
So the nodes left open at depth 2 look closable one level down; the obstacle is only the count, about 10^12 nodes per
branch at depth 3. A sample of 48 per branch with none open bounds the open share below about 6% (unweighted, 95%).
Results are saved as anchors (09-anchors.md) and are re-checked from their certificates, never by re-running.

## Desk rows (for reference)

| Row | Statement | State |
|---|---|---|
| L-meta-10024 | no cover by <= 13 rectangles | proved in Lean by lvndrpup (PR #20737) |
| L-meta-10027 | a cover by <= 18 rectangles exists | proved in Lean by JusLarsen (PR #15900) |
| L-meta-10025 | a cover by <= 15 rectangles exists | open conjecture; the desk asks for a refutation |
| L-meta-171528 | 25 points, five directions: no 13 maximal rectangles of area <= 44 with exactly four of area 44 | open; stated by coolman-377 (#153099); Lean proof submitted by michaelreaton (PR #222332, not merged) |

"No 14-cover" is not a desk row; it is the first step towards refuting L-meta-10025.
