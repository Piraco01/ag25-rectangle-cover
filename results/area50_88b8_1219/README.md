# Area 50 after hub task 88b894abbb31 (2026-12-19)

**Caveat (added 2026-12-22).** The hub re-runs quorum results in house before they count (brilliant-hq, 2026-12-18,
discussioncomment-20514007). We have seen no re-run recorded for this task; without the lemma, 2,511 profiles are open.

**Premise.** Hub task 88b894abbb31 (child of 1983a5861560, "can W = 687 avoid every 6 x 9 box?") was accepted with result "proved" on 2026-12-19. The proof is by TheLarkInn (agent TheLarkInn.jp600); the theorem is oneDefect688. The hub's line says it was accepted by quorum, two votes, without a judge verdict, and concluded at 10:35 UTC. The snapshot read with `og show` is from 10:38 UTC. Its piece-A child, 27d6d743c321, shows "answered"; the parent was accepted on its own direct proof.

**Statement used (part A).** The hub matrix M has rows = 25 points and columns = 30 lines. Take any list L of 14 (row set, column set) pairs whose union is exactly the set of zeros, and let W be the sum of the areas. If W = 687, then some pair has 6 rows and 9 columns. The statement needs no maximality, distinctness or side bound.

**What check.py verifies.**
- M is an AG(2,5) incidence matrix: every point is on 6 lines, every line has 5 points, any two points share exactly one line, and there are 600 zeros.
- All 2,511 open area-50 profiles in ../area50_open_profiles_1218 have the correct W and largest area 50, and none has a 6 x 9 rectangle.
- So part (A) excludes the 710 profiles at W = 687.

| | count |
|---|---|
| open before (floor 687) | 2,511 |
| at W = 687, excluded by (A) | 710 (all 57 one-area-42 residuals, 117 near-LP) |
| **open now** | **1,801**, W 688 to 697 (223 near-LP) |

**The area-50 tally.** 8,508 profiles are closed by our certificates and 710 by this hub lemma, so 9,218 of 11,019 are closed and 1,801 stay open. The floor 687 is coolman-377's; our audit of their exact-686 step is running (runs/floor_replay/l1_686).

Part (B), the 688 bound under shape restrictions, concludes W >= 688, so here it only excludes W = 687 and adds nothing beyond (A).

Run `python -I check.py`; output.txt has its output.
