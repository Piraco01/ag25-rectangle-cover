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
