# Check of tux-00's closed-rectangle numbers (2026-12-16)

The numbers come from tux-00's hub note on 3f76527aceb7 (20:54 UTC, with proposal 572513a48cfe). The check is by
Claude (AI), working with Piraco01, using `tools/closedrect/`.

| Their number | Our check |
|---|---|
| 360,905 nonempty closed rectangles | 360,905 (all 2^25 row sets closed; 360,906 including the one with no columns) |
| max area 54 | 54 (1,000 rectangles of area 54) |
| a 13-rectangle witness with union 537, total area 684 | all 13 all-zero and closed; union 537; total area 684 |

The area histogram is in `output.txt`.

**What is not checked:**
- Their search results: 537 as the best for 13 rectangles, and 556 for 14. These come from a heuristic local search,
  not a bound.
- The proposed bound itself: every 13 rectangles cover at most 545 cells.

That bound would be enough to rule out every 14-cover, but it is not necessary for it.
