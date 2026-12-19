"""Area 50 at floor 687 after hub task 88b894abbb31 (accepted 2026-12-19, result "proved").

Its formal statement (og show 88b894abbb31, snapshot 12-19 10:38 UTC), part (A):
for the hub matrix M (rows = 25 points, columns = 30 lines, z i j = zero entry), every list L of 14
(row set, column set) pairs that covers exactly the zeros, with W = sum of |rows|*|cols|, satisfies
W = 687 -> some r in L has |rows| = 6 and |cols| = 9. No maximality, distinctness or side bound.

This script checks (1) that M is an AG(2,5) incidence matrix with 600 zeros and (2) that every open
area-50 profile at W = 687 in ../area50_open_profiles_1218/area50_open_2511.csv has no 6 x 9
rectangle (all areas <= 50 < 54), so (A) excludes it. Run: python -I check.py
"""
import csv, collections, os
M = [34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,
     138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,
     272670800,553914433,538452098,539017476,541132296,545392688]
rows = [[(m >> j) & 1 for j in range(30)] for m in M]
assert len(M) == 25 and max(M) < 1 << 30
assert all(sum(r) == 6 for r in rows)                                   # each point on 6 lines
assert all(sum(rows[i][j] for i in range(25)) == 5 for j in range(30))  # each line has 5 points
assert all(sum(a & b for a, b in zip(rows[i], rows[k])) == 1
           for i in range(25) for k in range(i + 1, 25))                # two points, one line
assert sum(1 - x for r in rows for x in r) == 600
print("M: AG(2,5) incidence, 600 zeros")

here = os.path.dirname(os.path.abspath(__file__))
src = os.path.join(here, "..", "area50_open_profiles_1218", "area50_open_2511.csv")
R = list(csv.DictReader(open(src, encoding="utf-8")))
assert len(R) == 2511
def dims(s):
    a, b = s.split("x"); return int(a), int(b)
for r in R:
    ds = [dims(r["shape%d" % i]) for i in range(1, 15)]
    assert sum(a * b for a, b in ds) == int(r["total_area"])
    assert max(a * b for a, b in ds) == 50
    assert (6, 9) not in ds
at = [r for r in R if r["total_area"] == "687"]
rest = [r for r in R if r["total_area"] != "687"]
print("open before:", len(R), " at W=687 (no 6x9, excluded by (A)):", len(at), " left:", len(rest))
for name, S in (("excluded", at), ("left", rest)):
    print(name, "residual57:", sum(r["one_area42_residual"] == "1" for r in S),
          " near-LP (<55.1):", sum(r["near_lp_lt_55.1"] == "1" for r in S))
print("left by W:", sorted(collections.Counter(int(r["total_area"]) for r in rest).items()))
