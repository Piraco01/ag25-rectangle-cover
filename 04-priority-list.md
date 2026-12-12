# Algorithm priority list (draft, measured where stated)

Ranked by what each one removes, measured on our runs; the order is also the order to apply them. Cut = orders of
magnitude (log10) of search nodes removed; "closes" = removes a whole case with an exact certificate.

## Closers (apply first)

| # | Method | Effect (measured) | Checked by |
|---|---|---|---|
| 1 | Whole-case profile LP (michaelreaton's charge-certificate method, our 25 x 30 version with the class-aware point bound and the "cells covered twice" row) | closes all 9 area-48 branches (53.38 < 55) and area 49 with a = 1 | chk14 (exact) |
| 2 | Node LP at engine nodes (the same LP with rectangles fixed: our extension of michaelreaton's method) | area 49, a = 2, floor 663: 140 of 144 sampled nodes closed at depths 1-3 below the anchor; all depth-3 samples closed | chk14node (exact) |
| 3 | Area floor (663 michaelreaton; 669 and 670 reproduced by us; latest reported floors: 02-status.md, "Floors at a glance") | feeds every LP and the engine; as a node cut alone ~0.1 orders | exact rational recheck |

## Search cuts (inside the engine)

| # | Cut | Effect (measured) | Cost |
|---|---|---|---|
| 4 | Largest-area split + anchor | ~3 orders estimated; one branch 10^25.6 -> 10^19.8 | none |
| 5 | Lag bound (Lagrangian cover bound) | cuts 99.6% of nodes with 8 rectangles left; 0.35 orders in the symmetric search | about 94% of node time |
| 6 | Anchor stabilizer symmetry | 0.4 orders median, 1.4 mean (b50_0) | ~0.85x speed |
| 7 | Cross entry (cross-branch symmetry at the root) | with the anchor maps, b50_0: 0.9 median, 2.5 mean | ~1.1x |
| 8 | Knapsack bound | in the base of every number above | 2.0M cycles per call |
| 9 | Certified bounds file (cases closed by 1-2) | prunes nodes whose remaining cases are all closed; closed branch b48_0: 10^20.9 -> mean 10^3.1 | reads a file every 10 s |

## Measured and found no gain (skip)

Capped floor with incidence counts; per-class >= 5 and area >= 48 (both implied by the floor); spectral / quadratic
bound (only excludes 12); brothers and swap cuts; cross bound; warm-start lag; lag below 5 left.

## Speed (no cut, but decides what can run)

| Change | Gain |
|---|---|
| C++ threads + live cores file | 10x on 11 threads |
| Lag speed-ups (counts, TLS fix, masks, block sums) | ~3x, same tree node for node |
| Node LP v5 (seeded columns, column cap, parallel lists) | 5-10x over v3, same verdicts |
| Whole-case LP in C++ instead of the Python master | cap 49 floor: 2.5 s; cap 54: the Python master did not finish one LP round in 30 min (11.8 GB) |
