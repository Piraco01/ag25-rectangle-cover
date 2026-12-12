# Largest area 49, a = 2..9, at total area ≥ 669: shape profiles closed by pinned-count LPs (2026-12-12)

**Credit.** The method is **coolman-377's shape-profile casework**: split a cover by the multiset of its rectangle shapes
and close each profile (introduced for L-meta-171528; applied by coolman-377 to area 49, 60,823 profiles down to 355
unresolved at floor 673). The case split by largest area and by the number a of rectangles of that area is also
coolman-377's. The LP with exact charge certificates is **michaelreaton's** method (toolkit rescert.py / certgen.py;
nodelp is our node version of that LP code). **Premise: floor 669 is our own** (Piraco01 with Claude; anchor
floor669-cap54), so this table does not rest on floor 677 or 678. Our part: pinning the shape counts in nodelp v8 and in
the exact checker chk14node v2, listing the profiles (tools/profiles/mkcounts.py), running and checking them.

| a | profiles | closed (verified) | open |
|---|---|---|---|
| 2 | 481 | 480 | 1 |
| 3 | 936 | 931 | 5 |
| 4 | 1046 | 1037 | 9 |
| 5 | 1090 | 1071 | 19 |
| 6 | 1359 | 1319 | 40 |
| 7 | 1360 | 1318 | 42 |
| 8 | 1196 | 1160 | 36 |
| 9 | 1179 | 1170 | 9 |
| **all** | **8647** | **8486** | **161** |

So 98.1% of the area-49 profiles at our floor are closed with exact certificates; 161 stay open (open_profiles.txt, with
the LP bound where it stopped). Compare floor 677 (certificates/b49_profiles_677): 261 of 323 closed.

**Checks.** chk14node v2 (exe sha16 858a83f8ec859c9c) verifies all 8,486 certificates (anchor b49-profiles-669). In the
first pass it **rejected two** (v300_a7, v586_a8): the LP had closed them at 54.99994 and 54.99993, and rounding the
multipliers to the certificate grid lifted the exact bound to 55.00004 and 55.00006, not below 55. Re-solved with a
closing margin of 0.001 (nodelp v8, NODELP_MARGIN, retry_margin.jsonl), they close at 54.22 and 52.69, and the new
certificates verify. No other change; the default margin stays 1e-6.

Tools: nodelp v8 (src sha16 54f37b98aab04b78 with the margin option), 10 threads, under an hour for all 8,647 vectors (a 1,800 s run, then 543 s for the last 463).

Files: profiles_aN.txt (the CASE line with the exact shape lists at xmin 69, then one NODE per profile with its COUNTS
line), aN.certs.gz (certificates per a), results.jsonl.gz (nodelp result per profile), open_profiles.txt,
retry_margin.jsonl (the two re-solved profiles).
