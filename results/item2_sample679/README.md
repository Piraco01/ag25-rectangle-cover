# Item 2 timing sample: area 50 and 54 shape profiles at floor 679 (2026-12-12)

Credit: shape-profile casework, local count caps, degree rule and saturated-pair cut: coolman-377; LP and charge
certificates: michaelreaton's method; floor 679: coolman-377's (replayed by them, not by us). Run and checks:
Piraco01 with Claude. Tools: nodelp v12, chk14node v6; case files as tools/profiles/mkcases.py writes them,
profiles by tools/profiles/mkcounts.py; random sample, seed 20261212; 10 threads, below-normal priority.

**Area 50** (`s50.nodes`, 15 random profiles for each a = 1..14): **183 of 210 closed, all verified exactly, 27 open.**
Closed share by a: 93, 87, 80, 80, 60, 53, 80, 93, 93, 100, 100, 100, 100, 100 % (a = 1..14). Time per profile
0.1 s (a = 1) to 2.7 s (a = 8). Weighted by the profile counts (120,849 in all): about 102,000 would close and about
18,600 stay open; about 63 node-hours, i.e. about 6-7 h on 10 workers, plus case setup (up to about 6 min, a = 14).
The first run's 15 a = 14 certificates were refused by the checker ("shape list differs from the case's own shapes"):
the case file had been written by an inline script that listed every shape when a = K. The checker's rule (area =
cap, or c2 - budget .. c2) gives 29 shapes; with that file (`c50_a14_fixed.nodes`) all 15 close and verify
(`s50_a14fix.*`). mkcases.py now writes every case file by the checker's rule.

**Area 54** (`s54.nodes`, 67 random profiles each from a = 1, 5, 8): **no result**: the 25-minute cap stopped the run
while it was still setting up its first case (a = 1: 647,953 point and 722,214 line profiles, 360,820 case rectangles;
`s54.log`). One profile at a time is out of reach here; next: boxes of profiles (one LP for many count vectors), with
the first split on whether a box uses any small shape, so most boxes set up quickly.
