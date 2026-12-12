# Boxes of profiles: nodelp v16 and chk14node v9, tests (2026-12-12)

Boxes are our extension (Piraco01 with Claude) of the profile route. The shape-profile casework, local caps, degree
rule and saturated-pair cut are coolman-377's; the LP with charge certificates is michaelreaton's method. A box
`CRANGE n lo.. hi..` stands for every count vector between lo and hi. The local caps use hi, the pair rows use
McCormick bounds (`PAIRSB`), and the exact checker maximises the count part over every integer vector in the box
with a dynamic program. So one certificate closes all the profiles inside the box.

| test | result |
|---|---|
| v16 = v12 on ordinary COUNTS nodes (coolman-377's 26, our 33, q = 4 sample of 101) | same status and value on every node; certificates identical one by one |
| boxes of width 1 and 2 around 19 real covers (76 nodes, run to the true optimum) | 0 closed, 0 real-cover violations, gap at least 19.8 |
| q = 4, the planted 11-cover's case (6,188 profiles) split into 612 boxes of at most 16 | 155 boxes (1,701 profiles) closed in the 25 min limit; all 155 certificates verify exactly (v9) |
| forged: those 155 certificates with the box set to the planted cover's counts, or to a box around them | 310 of 310 refused (bound about 10^5.2, not below 20) |
| malformed: lo > hi, short CRANGE, CRANGE with COUNTS, PAIRSB without CRANGE, negative z, bad v, v = 1 on the diagonal | 8 of 8 refused, each by its own check |
| v9 vs v6 on all 32 certificate files of the bundle (about 25,000 certificates, tamper files included) | identical verdicts on every file (`regress_v9_vs_v6.txt`) |

**Speed (measured on q = 4): boxes are slower than single profiles here.** A box of about 10 profiles took 41 s on
median (up to 552 s), against well under a second per single profile. A box has wider local caps, so its point and
line profile lists are much larger. Boxes are sound, but they don't help unless they close with very few LP rounds.
They do not shorten the area-54 case setup either, because the setup is per case. That needs a narrower case split
instead (see 06-open-tasks).

Files: `q4k11_case.nodes` (the profiles), `level0.nodes` (the 612 boxes), `level0_partial.jsonl` and
`level0_closed155.certs.gz` (the run, stopped at the time limit), `tamper/` (the forged files), helpers
`tools/profiles/to_boxes.py`, `tools/profiles/tamper_box.py`, driver `tools/profiles/boxdrive.py`.
