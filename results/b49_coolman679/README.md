# coolman-377's 26 area-49 profiles at floor 679, with local count caps (2026-12-12)

Credit: the 26 profiles, their case split (largest area 49, count a) and the floor 679 are coolman-377's (CSV files
from discussioncomment-20342083, unchanged; 6 of the 26 had certificates in our floor-677 run and were replayed by
coolman-377, 20 open on their side). The local count cap is coolman-377's suggestion (discussioncomment-20341647). The
node LP and charge certificates are michaelreaton's method. Tools: nodelp v10, chk14node v4 (board 5).

Case per a: CASE 14 49 48 79 a a, shapes 4x12 6x8 7x7 8x6 (points x lines; the checker derives them itself).

Result: 11 of 26 closed by the LP and verified exactly (`c26_chk.txt`): the 6 done before and 5 of the 20 open ones
(profile ids 5, 7, 14, 16, 24). 15 stay open (LP values 55.12 to 56.16 against the need 55):
ids 1, 2, 3, 4, 6, 8, 10, 11, 12, 13, 15, 19, 20, 21, 22. coolman-377's degree >= 3 and saturated-pair cuts are not
in that run.

With the two further cuts (coolman-377's degree rule and saturated-pair cut; nodelp v11 = `c26_v11.*`, v12 = `c26_v12.*`,
checked by chk14node v5 / v6): **12 of 26 closed** (profile 8 too), **14 open**: ids 1, 2, 3, 4, 6, 10, 11, 12, 13, 15,
19, 20, 21, 22. At floor 679 every case shape is saturated on both shores and no point or line can have only 2
rectangles (computed by both tools), so the cut acts in full; its gain here is one profile.

**Floor 680 (coolman-377, 12-12 20:39, discussioncomment-20349333).** Their file `AG25-cap49-floor680-open9.csv`
(unchanged, SHA-256 15663aa68c6789b7210ccc04b392813dd699cdec3142e7a24d62b0a5c459b332) lists the nine profiles still open
at floor 680: ids 1, 4, 10, 13, 19, 22 (total area 680) and 2, 11, 20 (681). Matched by shape counts, these are exactly
the 14 open ids above minus the five at total area 679 (3, 6, 12, 15, 21), which floor 680 excludes. Our LP values for
the nine (v11/v12): 55.10 (1), 55.37 (2), 55.61 (4), 55.50 (10), 56.11 (11), 55.61 (13), 55.56 (19), 55.43 (20),
55.53 (22), all against the need 55. Next (proposed by coolman-377): first test of the shape-pair ones row on these nine.
