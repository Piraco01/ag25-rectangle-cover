# Area 50: even-cell rerun at 21 / 22 of the 2,574 profiles open at floor 687 (2026-12-15)

**Result, resting on one hub-proved premise from outside (873472d9c326, below):** of the 2,574 area-50 shape profiles
left open at coolman-377's floor 687 by the first even-cell rerun ([../area50_even](../area50_even), k = 20),
**62 are now closed, each verified exactly by chk14node v13. 2,512 stay open at floor 687.**

- **Premise:** TheLarkInn's hub task 873472d9c326 (verified, judge verdict "proved", recorded 2026-12-15 11:34 UTC;
  read-only `og show`): for any 14 rectangles covering every zero, D >= 21 and W % 2 == D % 2, where D = cells of
  positive even multiplicity and W = total area. So D >= 21 when W is odd and D >= 22 when W is even. The 62 closures
  rest on that hub result.
- **Floor:** 687 (coolman-377's floors; their replays). Every profile here has its total area pinned by COUNTS, so the
  checker reads W from the certificate itself.

## What was run

- **Input:** every profile with status open (or LP-closed but refused) at total area >= 687 in
  ../area50_even/even5126_results.csv: 2,574, as its node line with `EVENMIN 20` replaced by `EVENMIN 21` (1,481 profiles,
  odd W) or `EVENMIN 22` (1,093, even W). `even2122.nodes.gz`.
- **Tools** (CHANGELOG 2026-12-15; VERSIONS rows):
  - nodelp v21, unchanged, 10 threads, 2026-12-15 12:34:33-12:48:31 (837 s);
  - chk14node v13 (`tools/search/frame14/chk14node_v13.cpp`, exe 124b38504a22a459). It accepts k <= 22 only when the
    certificate fixes W and W is even, else k <= 21, for K = 14 and q = 5 only, and checks every bound in exact integer
    arithmetic.
- **Checks:** all 2,574 profiles have exactly one result line (same id set, no repeats); the 62 LP closures are exactly
  the 62 certificates the checker accepted; 0 refused; real-cover violations 0.

## Tallies

| Closed and verified by total area | 687 | 688 | 689 | 690 | 691 | 692 | 693 | 694 |
|---|---|---|---|---|---|---|---|---|
| | 15 | 23 | 5 | 8 | 4 | 5 | 1 | 1 |

Open after, by total area: 687: 710, 688: 571, 689: 408, 690: 282, 691: 211, 692: 129, 693: 90, 694: 55, 695: 32,
696: 19, 697: 5 (2,512). By parity: 25 closures at odd W (k = 21), 37 at even W (k = 22).

**By number of area-50 rectangles a** (verified / open before): 4: 1 / 36, 5: 2 / 136, 6: 3 / 318, 7: 4 / 568,
8: 16 / 723, 9: 24 / 547, 10: 11 / 213, 11: 1 / 33.

The smallest open LP value is 55.000004; 341 open profiles are within 0.1 of the need 55. The even-cell row alone will
not close area 50; the open ones need a stronger cut or a higher floor.

## Files

even2122_results.csv (profile, total_area, evenmin, value at k = 20, value now, status), even2122.certs.gz (the 62
certificates), even2122.chk_summary.txt, even2122.jsonl.gz (all LP results), even2122.nodes.gz, even2122.log (tail),
run.sh. Replay: `chk14node_v13.exe even2122.certs cores` on the unzipped certificates.
