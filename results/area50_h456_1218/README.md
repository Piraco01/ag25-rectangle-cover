# Area 50: the full 873472d9c326 inequality as an LP row (2026-12-18)

**Result, resting on one hub-proved premise from outside (873472d9c326, below):** of the 2,512 area-50 shape profiles
open at coolman-377's floor 687 (results/area50_even2122), **1 more is closed, verified exactly by chk14node v14:
v6788_a8, total area 689, bound -18.769242 < 55.** 2,511 stay open. Area-50 tally at 687: **8,508 certified, 2,511 open,
of 11,019.**

- **Premise:** TheLarkInn's hub task 873472d9c326 (state verified; formal text read with `og show` 2026-12-18): for any
  14 all-zero rectangles covering every zero, 1441300 + 1275 D <= 2100 W + 5162 H4 + 946 H5 + 2074 H6, where D = cells
  of positive even multiplicity and Hk = rows of the 25 x 30 table (our points) with a cell of multiplicity >= k.
- **Row:** nodelp v22 adds it as one exact row on the point side (each point pattern contributes its indicators and
  even cells; the shape counts contribute 2100 W). chk14node v14 checks the multiplier in exact integers. Tools and checks:
  CHANGELOG 2026-12-18.
- **Run:** nodelp v22, 10 threads, 2026-12-18 12:15:42-12:33:25 UTC (1,063 s); exit 0; 1 closed, 2,511 open, 0 other,
  0 real-cover violations. Pilot on the 50 nearest open profiles (12:04-12:10) found the same single closure.
- **Reading:** almost every open profile leaves room for enough rows with a cell of multiplicity >= 4, so the
  inequality does not separate them in this LP. With the 12-15 single-cell test (MCELL, 0 of 50), multiplicity-4
  arguments do not close area 50 here.

## Re-check of every older area-50 certificate with chk14node v14 (checker changed, so all were re-checked)

All 77,431 certificates in results/area50_679, area50_v18, area50_even, area50_even2122 (and area50_679/refusals_v18):
**77,426 verified, 5 refused**. The 5 are exactly the known rounding cases, with the same bounds as when first refused:
- v7696_a10 55.000033, v10674_a10 55.000057, v1128_a4 55.000171 and v1803_a9 55.000046, all settled 12-14 by
  refusals_v18, whose 5 certificates v14 verifies;
- v15002_a9 55.000052 (even5126), settled 12-15 by area50_even2122, whose certificate v14 verifies.

The 12-13 solver-"Unknown" case v3866_a9 had no certificate to refuse; it was also settled 12-14 by refusals_v18 (bound
53.75). Nothing previously counted as verified changed. `recheck_summary.txt` has every file's result line.

## Files

h456_results.csv (profile, total area, LP value at even2122, LP value now, upper bound, status), h456.certs.gz (the
certificate), h456.chk, h456.nodes.gz (every node line with H456), h456.jsonl.gz, h456.log, run_full.sh, mknodes.py,
recheck_summary.txt. Replay: `chk14node_v14.exe h456.certs cores` on the unzipped certificate.
