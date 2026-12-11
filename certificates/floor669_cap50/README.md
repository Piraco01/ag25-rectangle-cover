# Area 50 at floor 669: whole-case LPs (Piraco01 and Claude, 2026-12-10/11)

Each case: 14 rectangles, a of them of area 50, the others of area ≤ 49, total area ≥ 669 (floor 669, coolman-377;
reproduced by us). One whole-case node LP per case (nodelp, LP code adapted from michaelreaton's toolkit), round limit
600; a case closes only if the bound drops below 55. Files per case: `aN.case.txt` (input), `aN.result.jsonl` (result
line), `aN.trace` (round-by-round log). No case closed, so there are no certificates.

| a | Started | Time | Rounds | Cores | Result |
|---|---|---|---|---|---|
| 1 | 12-10 18:50 | 21 s | 45 | 10 | open: LP value 55.22 ≥ 55 |
| 2 | 18:50 | 2 min 40 s | 129 | 10 | open: 56.39 |
| 3 | 18:53 | 1 h 16 min | 501 | 6 | open: 57.45 |
| 4 | 20:09 | 25 min | 267 | 6 | open: 56.35 |
| 5 | 20:34 | 2 h 13 min | 600 | 11 | no verdict: round limit (value 30.49, upper bound 99.58) |
| 6 | 22:47 | 1 h 53 min | 404 | 11 | no verdict: halted 12-11 00:41 on the user's word (value stuck at 3.57 since round 78; no result line) |
| 7 .. 14 | - | - | - | - | not run (halted) |

"Open" is a final answer for this method (its best value is above 55); closing those cases needs a stronger method
(case splitting, a higher floor, or new constraints; see 06-open-tasks.md and the ideas list).
