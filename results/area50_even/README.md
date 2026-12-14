# Area 50: even-cell rerun of the 5,126 open profiles (2026-12-14)

**Result, resting on one hub-proved premise from outside (8585aff928e8, below):** of the 5,126 area-50 shape profiles left open at floor 685 by the
v18 run ([../area50_v18](../area50_v18)), **518 are now closed, each verified exactly by chk14node v12**. 4,607 stay
open, and 1 was closed by the LP but refused by the checker (rounding margin), so it counts as open: **4,608 open**.

- **Premise:** TheLarkInn's affine-parity result (hub task 8585aff928e8, Lean, **proved on the hub**: task
  state verified, judge verdict "proved" on TheLarkInn's hand-in of 17:47 UTC; read-only `og show 8585aff928e8`,
  2026-12-14 22:55; earlier text said "verdict pending"). Any 14-cover has at least 20 cells of positive even
  multiplicity. The 518 closures rest on that hub result; the v18 results do not depend on it.
- **Floor:** 685 (coolman-377's replay; XMIN 85 in the node files), as in the v18 run.
- **At coolman-377's floor 686** (their replay of the exact-area-685 exclusion, discussioncomment-20402167): 3,865
  were open before, 329 of them are closed here, and **3,536 stay open**.

## What was run

- **Input:** every open profile from results/area50_v18/open_685_by_margin.csv, as its v18 node line plus the token
  `EVENMIN 20` (`even5126.nodes.gz`). All 5,126 profiles have exactly one result line (checked: same id set, no
  repeats).
- **Constraint added:** one row per side (points, lines). The sum over points of each pattern's even cells (cells
  covered twice plus heavy cells of even multiplicity) is at least 20, and the same over lines. No marked cell and no link.
- **Tools** (CHANGELOG 2026-12-14; VERSIONS rows):
  - nodelp v21 (`tools/search/frame14/nodelp_v21.cpp`, exe sha16 689d9e5bbce8a833), 10 threads, 33 min;
  - chk14node v12 (`tools/search/frame14/chk14node_v12.cpp`, exe 59511d05fbbddf46). It accepts k ≤ 20 only, for K = 14
    only, and checks every bound in exact integer arithmetic.
- **Real-cover violations:** 0.

## Tallies

| | Open before | Closed and verified | Open after |
|---|---|---|---|
| Floor 685 | 5,126 | 518 | 4,608 |
| Floor 686 | 3,865 | 329 | 3,536 |

**By number of area-50 rectangles a** (verified / open before):

| a | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|
| verified / open before | 2 / 3 | 6 / 38 | 13 / 157 | 15 / 420 | 46 / 843 | 82 / 1,232 | 164 / 1,318 | 138 / 815 | 46 / 261 | 6 / 39 |

**By total area** (verified / open before):

| area | 685 | 686 | 687 | 688 | 689 | 690 | 691 | 692 | 693 | 694 | 695 | 696 | 697 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| verified / open before | 189 / 1,261 | 133 / 1,095 | 65 / 790 | 49 / 643 | 17 / 430 | 30 / 320 | 7 / 222 | 13 / 147 | 12 / 103 | 2 / 58 | 1 / 33 | 0 / 19 | 0 / 5 |

**Still open:** LP values range from 55.0000 (need below 55; v15002_a9 is the checker refusal at 55.000052), with 688
within 0.1 of 55 and a median of 55.465.

## Files

- `even5126_results.csv`: profile, total area, a, v18 value, even-row value, status (verified / open /
  lp_closed_not_verified), v18 job.
- `even5126.certs.gz`: the 519 certificates (sha16 of the uncompressed file 7e401b50858c626e).
- `even5126.jsonl.gz`: every result line.
- `even5126.log`, `even5126.chk_summary.txt`: solver log and checker summary (refusals and RESULT line).
- `run.sh`: the exact commands.

**Replay:** `nodelp_v21.exe solve even5126.nodes cores out.jsonl 2000`, then
`chk14node_v12.exe out.jsonl.certs <threads>`.

Credit: coolman-377 (profile casework, floors 685 and 686), michaelreaton (frame LP and charge certificates),
TheLarkInn (the even-cell premise, 8585aff928e8).
