# Cuts: what works and what doesn't (ledger, as of 2026-12-22)

This is the one list of every cut tried on the profile route (the node LP with its exact checker), with who it came from,
what it did, and where the evidence is. Engine (tree-search) cuts are in SEARCH-METHOD §3 and §9. "Closed" always means
an exact certificate that chk14node verified. "The 33" are the area-49 profiles still open at floor 669
(results/b49_cuts669). "coolman-377's 26" are their floor-679 profiles (results/b49_coolman679).

Origin: coolman-377 = their method or suggestion; michaelreaton = their method; ours = Piraco01 with Claude.

## Works (in the current tools: nodelp v12, chk14node v6)

| Cut | Origin | Measured effect | Evidence |
|---|---|---|---|
| Charge-certificate LP with the residual frame | michaelreaton | the closer behind every result below; closes all area-48 and area-49 a = 1 cases | certificates/ |
| Area floor as premise (663, then 669/670, now 679) | 663 michaelreaton; 664-679 coolman-377 (669, 670 reproduced by us) | narrows every case; at 679 area 50 splits into 120,849 profiles, of which a sample of 210 closes 183 | 02-status "Floors at a glance"; results/item2_sample679 |
| Shape-profile split (largest area, its count a, every shape-count profile) | coolman-377 | area 49 at floor 669: 8,647 profiles, 8,614 closed, 33 open | certificates/b49_profiles_669, results/b49_cuts669 |
| Ones row (cells covered twice, matched between points and lines) | coolman-377 | part of the base model | SEARCH-METHOD §9 |
| Local count caps (a point lies on at most x_i rectangles of shape i) | coolman-377 | coolman-377's 26: 11 closed (v10) | results/b49_coolman679 |
| Saturated-pair rows | coolman-377 | lowers the true LP optimum by up to 1.02 on 20 of the 33; with the rows, 50 → 44 open (v11) | results/b49_cuts669 |
| Saturation per third shape (sharper form of the pair rows) | ours | 44 → 33 open (11 more closed); coolman-377's 26: 12 closed | results/b49_cuts669 |
| Local facts from the board's automorphism group (12,000 maps at q = 5) | ours | same answers, setup 382 s → 1.9 s | CHANGELOG (v12) |

### Added after 2026-12-12

| Cut | Origin | Measured effect | Evidence |
|---|---|---|---|
| Ones row per shape pair (nodelp v18) | ours, extending coolman-377's ones row | area 49: 1 of the 33 closed, 32 open; used in the full area-50 run, 5,126 of 21,229 profiles open at floor 685 | results/v18_shape_pair_1213, results/area50_v18 |
| Even-cell row, D >= 20, then 21 / 22 by the parity of W | premises TheLarkInn (hub 8585aff928e8, 873472d9c326); row ours | area 50: 518 of 5,126 closed, then 62 of 2,574 | results/area50_even, results/area50_even2122 |
| Row in D, H4, H5, H6 | premise TheLarkInn (hub 873472d9c326); row ours | area 50: 1 of 2,512 closed | results/area50_h456_1218 |
| W = 687 forces a 6 x 9 | TheLarkInn (hub 88b894abbb31) | area 50: removes all 710 profiles at 687; 1,801 open | results/area50_88b8_1219 |
| Exact shape envelope (exact disjoint-pair maxima) | formula coolman-377; exact maxima ours | area floors: removes 82 of the 12,159 histograms left after grouping at 686; rows for 673 to 698 | results/audit686_l2_envelope_1222 |

## Doesn't work (measured, no gain; don't retry without a new reason)

| Cut | Origin | What happened | Evidence |
|---|---|---|---|
| Degree rule (profiles with at most 2 rectangles must be realizable) | coolman-377 | sound and kept, but alone it moves none of the 33 | results/b49_cuts669 |
| Saturated pairs at degree-4 positions (v13) | ours | no shape pair qualifies (two large rectangles always cover the 5-line pencil); values identical | tools/search/frame14/old |
| Cross-shore pair rows a·(points) + b·(lines) <= M·N (v14) | ours | true optimum on the 33 unchanged to 1e-4 | SEARCH-METHOD §3 |
| Triple rows (v15) | ours | M3 equals the smallest pair maximum on all 1,672 triples, so they never bind | SEARCH-METHOD §3 |
| Overlap-level rows S2 - S3 <= E <= S2 (from the 12d layer-stack measurement) | ours (Piraco01's layer-stack idea) | implied: the LP already matches the full cell-multiplicity histogram (charge tags + ones row), and E, S2, S3 are linear in it; not built | results/cuts_options_1212 |
| Floor 680 with our LP (excluding total area exactly 679) | ours, on coolman-377's premise | out of reach: area 49 has 3 cases open (55.87-57.32), area 50 has 10 (55.83-57.55); needs < 55 | results/cuts_options_1212 |
| Rounding (integrality) cuts | ours | test with nodelp v17: on 10 of the 33 the integer solution on the LP's own columns still scores >= 55, so no rounding cut can close those; 23 drop below 55 (inconclusive; closing them would need branch-and-price) | results/cuts_options_1212 |
| Boxes of profiles (one LP for many count vectors; v16 / v9) | ours | sound (all tests pass) but slower than single profiles (median 41 s for about 10 profiles at q = 4), and no help for the area-54 setup | results/boxes_q4test |
| Splitting LP-open area-49 profiles by fixed rectangles | ours | did not scale | SEARCH-METHOD §3 |
| Shape-pair forced overlap as a profile filter (fewer profiles before any LP) | ours (the user's question, 12-13) | none: every pair of the six largest shapes (6×9, 5×10, 10×5, 7×7, 4×12, 6×8) can be disjoint, so pairs force no lost area and no profile drops; pairs only act at cell level (the v18 row above) | results/shapepair_overlap_1213 (sample of 60 rectangles of the first shape against all of the second; min overlap 0 everywhere) |

## Not tried yet

- **Pinned pair anchors** (from the same question, 12-13): fix the two largest rectangles by their position class under the 12,000
  symmetries (exact overlap known, 0 to 24 cells for two 6×9), then run the node LP on the residual with 12 rectangles left.
  More cases, each tighter; the natural next attack on area 54, where whole-case LPs fail (the hub's pieces pin a
  second rectangle in the same spirit). Needs: pair-class enumeration (minutes) and nodelp with two pinned rectangles.
  **Size estimate (12-13, results/shapepair_overlap_1213/pairclasses_out.txt, 15 s on 1 core, exact):** the 1,000 6×9
  rectangles form one orbit (stabilizer 12), so the first rectangle needs no case split. Second rectangle up to symmetry:
  65 classes if it is also 6×9 (107 ordered), 640 if area 50, 1,040 if 49, 3,088 if 48, and 31,268 for any second
  maximal rectangle (against 360,904 raw). Each class fixes the exact overlap (0 to 24 cells for two 6×9). With the
  second rectangle taken as the largest of the other 13, a class leaves 12 rectangles of area at most its area: one
  whole-case LP per class, so the hard part (second area 54 or 50) is 705 LPs. At the area-49 rate at 14 (about 3
  core-seconds an LP) that is minutes; all 31,268 classes about a day of core time. Not run.
  **Refinement (12-13):** a next-largest of area 45 or less cannot reach the floor 670 (54 + 13 × 45 = 639), so only
  54 / 50 / 49 / 48 matter: 65 + 640 + 1,040 + 3,088 = **4,833 classes** for the whole area-54 piece (1,745 at floor 680).
  The 65 are checked exhaustive and repeat-free (tools/pinpair/chkpairs.py). Pilot on the 65: the user's yes, after ctl18.
  **Per level (12-13):** the same split for no-15/16/17 keeps every next-largest area s with 54 + (K − 1)s at or above
  the floor: K = 15 at 657: s ≥ 44, 12 shapes, 9,401 classes; K = 16 at 600: s ≥ 38, 20 shapes, 25,855; K = 17 at 600:
  s ≥ 35, 26 shapes, 30,965 (K = 14 at 670: s ≥ 48, 7 shapes, 4,833). Shown per shape on the dashboard.
  **Every piece (12-13, pairgrid.py: Burnside over the 29 conjugacy classes, exact, 57 s; matches the direct 6×9 counts):**
  pair classes of (largest, next-largest) for all areas, cells kept when largest + (K − 1) × next-largest reaches the floor.
  Still to close: K = 14 at 669: 77,155 (54: 4,833; 50: 30,870; 49: 41,452; 48 is proved); K = 15 at 657: 492,906;
  K = 16 at 600: 3,776,759; K = 17 at 600: 5,287,161 (results/shapepair_overlap_1213/pairgrid_by_level.csv).
  **Pilot attempt 12-13 14:15-14:43 (stopped at the user's yes):** nodelp v18 never left the case setup for a = 2 (27 min on
  10 cores, 7.7 GB and growing, 0 of 65 pairs started). Pinning shrinks each node LP, not the case setup, which is the known
  area-54 wall (row below). Next: a setup that uses the pins (only profiles containing the two fixed 6 x 9), or the finer
  area-54 split; time one pair first. The real-cover soundness step also could not run: nodelp packs per-shape counts in
  4 bits, and real covers need K = 18 to 20.


| Idea | Origin | Why it might help | Cost |
|---|---|---|---|
| Ones row per shape pair (cells covered exactly twice, matched by shape pair) | ours, extending coolman-377's ones row | the one histogram detail the LP did not match | **works, small**: tested 12-13 (nodelp v18 / chk14node v10): closes 1 of the 33 open area-49 profiles at floor 669 (v223_a4, 54.992, verified); coolman-377's 26 at 679 unchanged (12 closed, the nine at 680 still open); results/v18_shape_pair_1213, anchor b49-shapepair669 |
| Fabnil's read-set facts as LP rows (antichain of read sets; three-point collinearity; >= 16 points with >= 3 rectangles at K = 15) | Fabnil (#37904) | point-level facts the profile LP does not state; part of the antichain fact is already in coolman-377's degree rule (1- and 2-rectangle points) | 12-12: sent to the engine session as PRUNING rules for its open-profile tests (antichain holds for any cover; collinearity to be re-derived for any cover; the 16-point fact only after a 14 derivation); as an LP row: low expected gain (open profiles sit at total area >= 682, so degrees are already high), one cheap test planned |
| Narrower area-54 split (e.g. by number of small shapes used) | ours | each case then sets up quickly; needed before any area-54 run | a few hours |
| Stronger profile LP (item 3) | coolman-377 / ours | paused, waiting for coolman-377's reply to post 19 | - |
| Branch-and-price with checkable branch certificates | ours | the only way rounding could close the 23 above | large build |
