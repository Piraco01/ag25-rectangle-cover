# Largest area 49, a = 2..9, at total area ≥ 677: shape profiles closed by pinned-count LPs (2026-12-12)

**Credit.** The method is **coolman-377's shape-profile casework**: split a cover by the multiset of its rectangle shapes
and close each profile (introduced for L-meta-171528, where all 160 profiles were closed; applied by coolman-377 to area
49, 60,823 profiles down to 355 unresolved at floor 673). The case split by largest area and by the number a of
rectangles of that area is also coolman-377's. The LP with exact charge certificates is **michaelreaton's** method
(toolkit rescert.py / certgen.py; nodelp is our node version of that LP code). **Premise: floor 677, coolman-377's
(computed with their AI assistant Astra, replayed by coolman-377), not reproduced by us.** Our part (Piraco01 with
Claude): pinning the shape counts in nodelp v8 and in the exact checker chk14node v2, listing the profiles
(tools/profiles/mkcounts.py), running and checking them.

**Why the cases are small at 677.** In this case every rectangle other than the a of area 49 has area ≤ 48, so the
total area is at most 49a + 48(14 − a) = 672 + a. At ≥ 677: a = 2, 3, 4 are impossible (all.result.jsonl: closed by
structure), and a = 5..9 have 0 to 4 cells of slack, so the checker's shape lists shrink to 4-9 shapes.

| a | profiles | closed (verified) | open |
|---|---|---|---|
| 5 | 55 | 44 | 11 |
| 6 | 45 | 30 | 15 |
| 7 | 36 | 23 | 13 |
| 8 | 91 | 77 | 14 |
| 9 | 96 | 87 | 9 |
| **all** | **323** | **261** | **62** |

The whole cases without pinned counts stay open (x77_whole.jsonl: 55.07 to 57.26 where the LP stopped). The 62 open
profiles are almost all maximum-area mixes (every non-49 rectangle of area 48: 4 × 12, 6 × 8, 8 × 6).

Checks: chk14node v2 (exe sha16 858a83f8ec859c9c) verifies all 261 (counts_chk_v2.txt; tightest 54.994 < 55). Tampered
copies are rejected: the counts of an open profile, counts removed, counts that do not fit the case, one multiplier
changed. chk14node v2 reproduces v1 line for line on the 384 certificates of certificates/probeC_d3/b49_1.
Tools: nodelp v8 (exe sha16 88868801fac11fd5), 10 threads, 8 s for all 323.

Files: x77_aN.case.txt (cases), counts_all.txt (one NODE per profile, COUNTS line), counts_all.jsonl (results),
counts_all.jsonl.certs (certificates), counts_chk_v2.txt (checker output); all.case.txt / all.result.jsonl (whole
cases a = 2..9 with the floor-669 shape lists), x77_whole.* (whole cases a = 5..9, exact shape lists).
