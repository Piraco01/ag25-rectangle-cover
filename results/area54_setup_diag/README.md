# Area-54 case setup: where the time and memory go (2026-12-13, Piraco01 with Claude)

Test copy nodelp_v18t = nodelp v18 plus phase timers, memory counters and `NODELP_SETUPONLY` (exit after setup); not a
registered tool, no LP solved. Case: largest area 54, exactly two of area 54, floor 670 (the pinned-pair pilot's
c54_a2.nodes), 2 threads, BelowNormal, stopped at the 900 s cap. Files: diag.err (phase lines), mem.log (memory every
5 s), run_diag.py (the capped runner).

| Phase | Ends at | Memory (private) | Size |
|---|---|---|---|
| emax | 0.0 s | 0.01 GB | 33 shapes, excess caps 57 (points) / 51 (lines), budget 38 |
| profiles, points | 2.7 s | 2.87 GB | 8,873,857 point profiles |
| profiles, lines | 6.4 s | 6.09 GB | 11,458,167 line profiles |
| local facts | 7.9 s | 6.09 GB | |
| partitions | 7.9 s | 6.12 GB | 285,300 / 129,713 |
| feasible counts per profile | 155.2 s | 8.62 GB | |
| score table per partition (SCORE0) | not finished at 900 s | 8.67 GB, flat | 285,300 partitions x up to 57 "ones" values, each an exact min-sum-of-squares search |

**What this says.** Memory: the 20.3 million profiles take about 300 bytes each (a 104-byte record plus two separate
heap lists: the shape counts, which are already stored packed in the record, and the feasible-count table). Time: the
score table, computed in full for every partition before any node is solved, is the wall; most of its entries are
never used by a given node.

**Proposed fix (nodelp v19, not built):** (1) score table entries on demand, with the same exact function and its
existing memo, so every value and certificate stays identical; (2) drop the duplicate shape-count list (use the packed
copy) and store the feasible counts compactly; expected about 6 to 8 GB -> about 2 to 3 GB and setup from hours to
minutes. Before use: identical results on all published certificates, real-cover soundness set, tampers refused,
CHANGELOG and VERSIONS rows.
