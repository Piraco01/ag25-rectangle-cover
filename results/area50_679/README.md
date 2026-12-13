# Area 50 at floor 679: the full profile run (started 2026-12-12 18:08, pushed case by case)

Methods: shape-profile casework, case split by largest area and its count a, local caps, degree rule, saturated-pair
rows, and the floor 679 used as premise: coolman-377 (the floor replayed by them, not yet by us). LP with charge
certificates: michaelreaton's method. Per-third-shape saturation, the any-q tools and the run: Piraco01 with Claude.
Tools: nodelp v12, chk14node v6 (exact). Profiles: results/item2_split679 (120,849). Order: easy cases first.

"Closed" = the LP closed it; "verified" = chk14node re-derived the bound exactly from the certificate. Open
profiles are listed in each c50_aA.jsonl.gz (status "open"). Real-cover violations must be 0 in every case.

| a | profiles | LP closed | verified exactly | open | setup |
|---|---|---|---|---|---|
| 14 | 15 | 15 | 15 | 0 | 6.2 min |
| 13 | 378 | 378 | 378 | 0 | 4.4 min |
| 12 | 2,743 | 2,743 | 2,743 | 0 | 3.2 min |
| 11 | 8,652 | 8,613 | 8,613 | 39 | 2.8 min |
| 10 | 15,532 | 15,258 | 15,256 (2 NOT verified) | 276 | 1.8 min |
| 1 | 656 | 592 | 592 | 64 | 0.1 min |
| 2 | 1,563 | 1,351 | 1,351 | 212 | 0.2 min |
| 3 | 3,240 | 2,496 | 2,496 | 744 | 0.2 min |
| 4 | 5,775 | 4,015 | 4,014 (1 NOT verified) | 1,761 | 0.4 min |
| 9 | 20,030 | (not yet) | | | |
| 8 | 20,988 | (not yet) | | | |
| 7 | 18,064 | (not yet) | | | |
| 6 | 13,559 | (not yet) | | | |
| 5 | 9,654 | (not yet) | | | |
| all so far | 38,554 | 35,461 | 35,458 | 3,096 | |

Files per case: c50_aA.jsonl.gz (one line per profile), c50_aA.certs.partK.gz (certificates, 5,000 per part; check
with `chk14node_v6.exe FILE CORESFILE` after gunzip), c50_aA.log. published.json holds the same numbers.

"Open" counts every profile without an exactly verified certificate. Notes: a = 10: two profiles the float LP closed
are open because their exact bounds are 55.000033 (v7696_a10) and 55.000057 (v10674_a10), not below 55; its nodelp
process hung on exit after writing every result and was stopped, and its result lines were entered by hand from
c50_a10.jsonl. From a = 1 on, the driver (run2.sh) runs each case's exact check in 4 certificate parts in the
background while the next case runs (same checker; part results summed).
