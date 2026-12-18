# Area 50: what TheLarkInn's pending proposal c56b5b99f84f would close (2026-12-18)

**Premise, not checked by us and not proved on the hub yet:** TheLarkInn's proposal c56b5b99f84f on 1c512db5658e
(filed 12-18 10:11 UTC, pending). For any 14 rectangles that are all-blank and cover every blank cell of the
25 x 30 table (same ROWS5 matrix as ours), among other things:
- (a) if all areas >= 43 and sum(4 - min side) <= 1, then W >= 688;
- (b) if all areas >= 43 and every row count is even, then W >= 691.

**Result** (shapes alone, exact integers; the script is `check.py`):
- Of our 2,512 open area-50 profiles at floor 687 (results/area50_even2122), **clause (a) would close 653**. All of
  them are at total area exactly 687, which leaves **57 of the 710 at 687**.
- Clause (b) closes none.
- The rest of c56b5b99f84f, and all of TheLarkInn's second proposal fa33eac21a48, close nothing here. Every open
  profile already has 4 to 11 rectangles of area 50, and fa33's inequality needs column multiplicities, which a
  profile does not record. On its own that inequality gives W >= 681.

`profiles.csv` lists every open profile with total area, "all areas >= 43", S4 and the closing clause; `output.txt`
is the run. Checks inside the script: every open profile was found in the node files, each has 14 rectangles, and
each total area matches.

## Follow-up (2026-12-18 12:5x): the 57 left at 687, against the 341 near-LP profiles

Asked for by TheLarkInn. `residual57.csv` lists the 57 profiles at 687 that clause (a) would leave, with their LP value
from results/area50_even2122 (near = value below 55.1, i.e. within 0.1 of the need 55).
- **13 of the 57 are near-LP**; by number of area-50 rectangles a: 8: 2, 9: 7, 10: 4. The other 44 are not.
- The 57 by a: 8: 13, 9: 35, 10: 9. The 341 near-LP by a: 4: 8, 5: 13, 6: 30, 7: 53, 8: 93, 9: 99, 10: 42, 11: 3.
- Every one of the 57 has exactly one rectangle below area 43, always of area 42: 7x6 (26 profiles), 3x14 (18) or
  6x7 (13). That is why clause (a) misses them. 39 have S4 = 0 and 18 have S4 = 1.
