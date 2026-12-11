# Area 50 at total area ≥ 676: whole-case LPs (Piraco01 and Claude, 2026-12-11)

Asked for by coolman-377 (#222671, discussioncomment-20321350): measure what a stronger area floor does to the area-50
LPs. Same method and tool as `../floor669_cap50/` (nodelp v6, exe sha16 f6ad7da4a5cf81d1, LP code adapted from
michaelreaton's toolkit), with XMIN 76: total area ≥ 676, **coolman-377's reported floor, not reproduced by us**.
One run, 10 threads, below-normal priority, round limit 600, 2026-12-11 16:02-16:06 (212.5 s wall for all four).

| a | shapes | profiles (points / lines) | rounds | time | result | at floor 669 (`../floor669_cap50/`) |
|---|---|---|---|---|---|---|
| 1 | 19 | 6,766 / 7,593 | 37 | 9.6 s | open: LP ≥ 55.45 | open (55.22), 45 rounds, 21 s |
| 2 | 19 | 15,085 / 16,894 | 56 | 28 s | open: LP ≥ 56.54 | open (56.39), 129 rounds, 2 min 40 s |
| 3 | 23 | 27,134 / 30,069 | 177 | 3 min 12 s | open: LP ≥ 56.59 | open (57.45), 501 rounds, 1 h 16 min |
| 4 | 25 | 43,533 / 47,592 | 140 | 3 min 21 s | open: LP ≥ 56.39 | open (56.35), 267 rounds, 25 min |

**Reading.** The higher floor closes none of a = 1-4. The value is where the LP stopped: it is declared open as soon as
its restricted master reaches 55, so each value is a lower bound on that LP's optimum, not the optimum itself, and the
small differences from the 669 run are not a trend. What the floor does change is the cost: fewer shapes (19-25
instead of 27) and about 6 times fewer profiles, so each case runs 2-25 times faster. Whole-case LPs still do not close
area 50; it needs the node route (or new constraints), as at 669. Files: `aN.case.txt` (input), `aN.result.jsonl`,
`solve.trace`.
