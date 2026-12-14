# Area 50 at floor 679, rank-2 run: nodelp v18 (started 2026-12-14 12:06, pushed job by job)

Methods: shape-profile casework, case split by largest area and its count a, local caps, degree rule, saturated-pair
rows and the floor 679 used as premise: coolman-377 (the floor replayed by them, not yet by us). LP with charge
certificates: michaelreaton's method. Shape-pair row (v18), the any-q tools and the run: Piraco01 with Claude.
Tools: nodelp v18, chk14node v10 (exact). Earlier part of the run (nodelp v12): results/area50_679.

Jobs: the profiles still open after the v12 run (open_aA), then the rest of a = 9 (rest_a9), then a = 8, 7, 6, 5.
**Floor 684 (2026-12-14 15:2x, Piraco01's yes):** after coolman-377 reported floor 684 (their replay, discussioncomment-20392235),
full_a7, full_a6 and full_a5 were cut to the profiles with total area >= 684 (3,368 of 18,064; 2,296 of 13,559;
1,218 of 9,654; filter runs/area50_v18/floorfilter.py, total area = sum of count x h x w). a = 8 had started at 679
and runs in full. Our own tools reproduce floor 670 only; 684 is coolman-377's.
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
| full_a8 | 20,988 | 18,895 | 18,895 | 2,093 | 0 | 0.9 min |
| full_a7 | 3,368 | 1,690 | 1,690 | 1,678 | 0 | 0.9 min |
| full_a6 | 2,296 | 1,034 | 1,034 | 1,262 | 0 | 0.8 min |
| full_a5 | 1,218 | 542 | 542 | 676 | 0 | 0.4 min |

**Area 50 at floor 684** (coolman-377's floor; 29,282 of the 120,849 profiles): eligible 29,282: verified 22,569, open 6,713, not run 0.
This count includes the earlier timing sample (results/item2_sample679), matched to these profiles by shape-count
vector: 7 of its profiles lie at >= 684 and were not yet run here (4 verified exactly, 3 open); found by coolman-377.

**Run finished 2026-12-14 17:02:31**: every job complete (one result per profile, ids match the node files), every LP
closure verified exactly by chk14node v10, no checker refusals, no real-cover violations.

**Area 50 at floor 685** (coolman-377's floor of 12-14 16:31): eligible 21,229: verified 16,103, open 5,126, not run 0.
Open profiles by LP value (a profile closes when its LP value is below 55): 693 within 0.1 of 55, 1,772 at 55.1-55.5,
1,291 at 55.5-56, 1,081 at 56-57, 289 above 57; closest v11671_a9 at 55.000018. All in open_685_by_margin.csv.

**Area 50 at floor 679** (all 120,849; v12 part plus this run): verified 76,846, open 9,608, not run 34,395.

Files per job: JOB.jsonl.gz (one line per profile), JOB.certs.partK.gz (5,000 certificates per part; check with
`chk14node_v10.exe FILE CORESFILE` after gunzip), JOB.log, JOB.chk_fail.txt (checker refusals). published.json holds
the same numbers. Driver: runs/area50_v18/run3.sh (not in the bundle).
