# Splitting the 161 open area-49 profiles at floor 669 by placements (2026-12-12): measured, does not scale

**Credit.** Profiles: coolman-377's shape-profile casework. LP with exact charge certificates: michaelreaton's method
(our node version, nodelp v8). Anchor orbits and node format: our Probe C tools (Piraco01 with Claude). Floor 669: ours.

**Depth 1** (d1.*): each open profile with its first 7 × 7 fixed, one child per orbit of 7 × 7 rectangles (two orbits,
anchors 2139 and 2265): 322 node LPs, **0 closed**; the lowest LP value is still 55.002 (need below 55), 64 s on 10 threads.

**Depth 2 size** (d2_estimate.json): branching on the uncovered zero with the fewest rectangles of the shapes the profile
still allows gives 1,820 to 6,030 children per depth-1 node (median 3,780), about 1.3 million in all. Branching on the
second 7 × 7 instead gives about 12,000 per profile.

**Depth 2 sample** (d2_sample.*, 100 seeded children from each of 4 depth-1 nodes; seed 12):

| depth-1 node | its LP value | closed of 100 | seconds per LP |
|---|---|---|---|
| v347_a7_k0 | 55.002 | 44 | 5.1 |
| v898_a8_k0 | 55.002 | 59 | 7.6 |
| v365_a8_k0 | 56.929 | 1 | 4.4 |
| v215_a7_k1 | 57.182 | 1 | 2.0 |

So depth 2 alone would take about 1.3 million LPs × about 5 s / 10 threads ≈ 7 to 8 days and leave most children of
the higher-valued profiles open, each with thousands of children of its own. Per-node closing does not fit the budget
(SEARCH-METHOD §4); the open profiles need a class-wise argument or a stronger LP. The sampled closures were not checked
by chk14node: they decide nothing and are kept as data only.
