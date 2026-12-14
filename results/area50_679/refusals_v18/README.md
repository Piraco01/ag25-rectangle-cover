# Area-50 checker refusals explained (2026-12-14, Piraco01 with Claude)

Five profiles of the area-50 run (floor 679) were counted open because chk14node v6 refused them:
v1128_a4, v1803_a9, v7696_a10, v10674_a10 (LP said closed, exact bound 55.000171 / 55.000046 / 55.000033 /
55.000057, not below 55) and v3866_a9 (LP status "Unknown").

**Cause of the four rounding cases.** nodelp v12 stops a profile as soon as its float upper bound drops below the
need 55 (here by only 6e-6 to 1.8e-4: uppers 54.999829 .. 54.999994) and writes that round's multipliers rounded to
1e-6 (`llround(v * 1e6)`). Summed over a few hundred entries the rounding costs about 2e-4, more than the margin. The
checker is right: those certificates do not prove the bound. v3866_a9: HiGHS returned "Unknown" in round 24 (no bound).

**Settled with nodelp v18 (shape-pair row; source sha16 ce2c551502cd0f05) and chk14node v10 (726822dd4eaaa8e4),
1 core, no new code:**

| profile | v18 LP value | v18 upper | exact bound (chk14node v10) | verdict |
|---|---|---|---|---|
| v1128_a4 | 54.315226 | 54.315226 | 54.315408 | CLOSED, verified |
| v1803_a9 | 54.992867 | 54.992867 | 54.993062 | CLOSED, verified |
| v3866_a9 | 49.482102 | 53.747317 | 53.747431 | CLOSED, verified |
| v7696_a10 | 48.313526 | 51.375219 | 51.375206 | CLOSED, verified |
| v10674_a10 | 54.457576 | 54.458698 | 54.458837 | CLOSED, verified |

Real-cover violations: 0. Wall time: a = 4 63 s, a = 9 361 s, a = 10 ~10 min, almost all v18 case setup (the solves
take 1-2 s each). Files: r_aA.nodes (the profiles), r_aA.v18.jsonl(.certs), r_aA.v18.log, r_aA.v18.chk.

Tally change if adopted: verified 42,706 -> 42,711, open 3,615 -> 3,610 (a = 4: 4,015 verified / 1,760 open;
a = 9: 7,250 / 517; a = 10: 15,258 / 274). Suggested tool fix for later (not done): stop a profile only when the
margin is at least 1e-3, or write the multipliers at 1e-9.
