# Item 2 split: areas 50 and 54 into shape profiles at floor 679 (2026-12-12)

Method credit: shape-profile casework, case split by largest area and its count a, floor 679: coolman-377. Split
written by Piraco01 with Claude with `tools/profiles/mkcases.py` (case files, the checker's own shape rule) and
`tools/profiles/mkcounts.py` (every shape-count profile of a case). Premise: total area >= 679 (XMIN 79).

**Area 50** (largest area 50, c2 = 49): 14 cases a = 1..14, **120,849 profiles** in all:
656, 1563, 3240, 5775, 9654, 13559, 18064, 20988, 20030, 15532, 8652, 2743, 378, 15 (a = 1..14).
`cases50/` holds the case lines, `split50_nodes.tar.gz` the 14 node files (one NODE per profile, ready for
nodelp v12 / chk14node v6), `split50_sha256.txt` their hashes. Regenerate with
`python -I tools/profiles/mkcases.py 50 49 79 1-14 OUT`, then `python -I tools/profiles/mkcounts.py OUT/c50_aA.case FILE`.
Sample run on 210 of them: results/item2_sample679 (183 closed and verified).

**Area 54** (largest area 54, c2 = 50): 11 cases (a = 1..8, 12..14; a = 9..11 left out, citing coolman-377's certificates; **correction 12-12**: those certificates cover only total areas ≤ 665, 670 and 678, so a = 9..11 above those totals are NOT covered and must be added to the area-54 open list (coolman-377, 12-12 20:39: 250,488 inventories at floor 680)), **8,625,783 profiles**.
Only the case lines are kept here (`cases54/`): the node files are about 820 MB and come back with the same two
commands. Not runnable yet: setting up a single case (a = 1) took more than 25 minutes.
