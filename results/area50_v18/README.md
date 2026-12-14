# Area 50 at floor 679, rank-2 run: nodelp v18 (started 2026-12-14 12:06, pushed job by job)

Methods: shape-profile casework, case split by largest area and its count a, local caps, degree rule, saturated-pair
rows and the floor 679 used as premise: coolman-377 (the floor replayed by them, not yet by us). LP with charge
certificates: michaelreaton's method. Shape-pair row (v18), the any-q tools and the run: Piraco01 with Claude.
Tools: nodelp v18, chk14node v10 (exact). Earlier part of the run (nodelp v12): results/area50_679.

Jobs: the profiles still open after the v12 run (open_aA), then the rest of a = 9 (rest_a9), then a = 8, 7, 6, 5.
"Closed" = the LP closed it; "verified" = chk14node v10 re-derived the bound exactly from the certificate. A profile
the checker refuses stays open. Real-cover violations must be 0.

| job | profiles | LP closed | verified exactly | open | violations | setup |
|---|---|---|---|---|---|---|
| open_a11 | 39 | 0 | 0 | 39 | 0 | 2.3 min |
| open_a1 | 64 | 2 | 2 | 62 | 0 | 0.1 min |
| open_a2 | 212 | 10 | 10 | 202 | 0 | 0.1 min |
| open_a10 | 274 | 7 | 7 | 267 | 0 | 1.6 min |
| open_a9 | 517 | 10 | 10 | 507 | 0 | 1.3 min |
| open_a3 | 744 | 23 | 23 | 721 | 0 | 0.2 min |
| open_a4 | 1,760 | 62 | 62 | 1,698 | 0 | 0.2 min |
| rest_a9 | 12,263 | 11,860 | 11,860 | 403 | 0 | 1.3 min |
| full_a8 | 20,988 | (not yet) | | | | |
| full_a7 | 18,064 | (not yet) | | | | |
| full_a6 | 13,559 | (not yet) | | | | |
| full_a5 | 9,654 | (not yet) | | | | |

**Area 50 overall** (120,849 profiles; v12 part plus this run): verified 54,685, open 3,899, not run 62,265.

Files per job: JOB.jsonl.gz (one line per profile), JOB.certs.partK.gz (5,000 certificates per part; check with
`chk14node_v10.exe FILE CORESFILE` after gunzip), JOB.log, JOB.chk_fail.txt (checker refusals). published.json holds
the same numbers. Driver: runs/area50_v18/run3.sh (not in the bundle).
