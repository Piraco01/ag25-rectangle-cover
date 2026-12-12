# Bitwise pricing (nodelp v7) against v6 (Piraco01 and Claude, 2026-12-12)

v7 changes only the inner filter of pricing: a shape-count vector is packed into 5-bit fields (4 bits count, 1 guard
bit; 12 fields per 64-bit word, 3 words) with a 64-bit "which shapes" mask, so the test "every count of the tag is at
most the profile's" is one AND plus one subtract-and-mask per word instead of up to 33 comparisons. Nothing else changes.

Sources: nodelp.cpp v6 (sha16 59a30ab17c43e401), nodelp_v7.cpp (sha16 b83ff841f54cffb0). Both built with the same command
(g++ -O2 -std=c++17, HiGHS 1.11 static): exe sha16 69809cb1f17d95b8 (v6) and 5ee3db1a9321d0d4 (v7).
Run: branch b49_1 of this benchmark (7 nodes), 4 threads each, one after the other, same machine and load.

| node | status | v6 s (pricing) | v7 s (pricing) |
|---|---|---|---|
| c2_a2 | closed | 0.00 (0.00) | 0.00 (0.00) |
| c0_a2 | closed | 0.00 (0.00) | 0.00 (0.00) |
| c33_a6 | closed | 11.53 (3.63) | 6.76 (1.60) |
| c29_a5 | open | 25.23 (2.20) | 24.45 (1.04) |
| c45_a9 | closed | 17.15 (11.59) | 9.37 (5.44) |
| c17_a9 | closed | 171.03 (40.96) | 112.63 (14.54) |
| c14_a9 | closed | 176.93 (58.86) | 154.46 (20.41) |

| phase, all 7 nodes | v6 | v7 |
|---|---|---|
| pricing | 117.2 s | 43.0 s (2.7 times faster) |
| LP (HiGHS) | 278.8 s | 259.5 s (unchanged code; the difference is load) |
| total node time | 401.9 s | 307.7 s (1.3 times) |
| wall | 180.6 s | 156.8 s (1.15 times) |

Same answers: every node has the same status, value, upper bound, rounds, columns and tags; the certificates are byte
for byte identical; chk14node verifies all 6 closures for both. Loss: 32 bytes more per profile (48 MB for the 1.5
million profiles of the area-54 case); none measured here.

Where it matters: in whole-case runs pricing is most of the time (area 54 at 669: 1,488 of 1,583 s), so v7 should
help there most; at depth-2 Probe C nodes the LP is now the larger part.
