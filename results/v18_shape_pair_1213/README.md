# Ones row per shape pair (nodelp v18 / chk14node v10): first tests (2026-12-13, Piraco01 with Claude)

The row extends coolman-377's ones row: cells covered exactly twice, by shapes i and j, must match when counted at
points and at lines, one row per shape pair. Profile casework, caps, degree rule and saturated-pair cut: coolman-377.
LP with charge certificates: michaelreaton's method. Suggested as the first test by coolman-377 (#222671, 12-12 20:39)
and motoki317 (#37904, 12-13 00:15).

## Results

| Set | Profiles | v12 / v6 | v18 / v10 | Gain |
|---|---|---|---|---|
| coolman-377's 26 area-49 profiles at floor 679 (`coolman26.nodes`) | 26 | 12 closed, 14 open | 12 closed and verified, 14 open | none |
| of these, coolman-377's nine left at floor 680 (ids 1, 4, 10, 13, 19, 22 at 680; 2, 11, 20 at 681) | 9 | open | open | none |
| our 33 open area-49 profiles at floor 669 (`open33.nodes`) | 33 | 33 open | **1 closed and verified (v223_a4, bound 54.992062)**, 32 open | 1 |

So area 49 with 2 to 9 rectangles of area 49, at floor 669: **8,615 of 8,647 profiles closed, 32 open** (was 8,614 /
33). The nine at 680 stay open: the row lowers the LP values of most profiles (every closed profile's value went
down), but not below 55 for any of the nine. Values of open profiles in the jsonl files are where column generation
stopped once the master reached 55, not converged optima, so they are not compared.

## Checks before use (SEARCH-METHOD: control, regression, tampers)

- **Real covers (soundness of the LP):** the 19 real-cover node files from the v11 soundness set (76 nodes; r18 is
  outside the packing range, as for v12 and v15): all 76 stay open, 0 real-cover violations (`realcovers.txt`).
- **Old certificates through the new checker (regression):** chk14node v10 on certificates without an ONES2 block
  gives the v6 verdicts: coolman-377's 26 (v12 certificates) 12 closed, 0 not verified (v6: the same); area 50,
  a = 12 (2,743 v6 certificates) 2,743 closed, 0 not verified.
- **Tampers on the new certificate (v223_a4):** the original verifies. Refused: the ONES2 block removed (bound
  569,870), all its multipliers set to 0 (bound 569,870), a duplicated pair, a pair with i > j, a wrong line count, a
  malformed number. Shifting one multiplier: 10 of the 78 single-row shifts are refused; the other 68 still give a
  bound below 55, which the checker recomputes exactly (any multipliers give a valid bound, so those stay valid
  certificates). This shows the bound depends on the block and that the checker recomputes it rather than trusting it.

Files: nodes, results (jsonl), certificates (gz), checker output, real-cover log. Anchor: `b49-shapepair669`.
Run: 6 threads, about 3 s for the 59 profiles.
