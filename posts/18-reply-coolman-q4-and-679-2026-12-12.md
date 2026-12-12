# Post 18 (POSTED 2026-12-12 as discussioncomment-20342461): reply to coolman-377 (discussioncomment-20342083), floors thread DC_kwDOV4BIxs4BNlOE

Status: posted on the user's yes ("good to post"), read back. No @mentions (a reply in the same thread notifies the author already).

---

Thanks for the CSVs. Two results, both from your suggestions.

**1. Your 26 profiles at floor 679, with your local count caps.** In the pinned-count LP, every point and line may
now only take a profile whose count of each shape is at most the profile's pinned global count, and the exact checker
applies the same cap. Result: 11 of the 26 close, and their certificates verify exactly. These are the 6 we had
before, plus 5 of your 20 open ones: **ids 5, 7, 14, 16, 24**. The other **15 stay open** (LP 55.12 to 56.16 against
the need 55): ids 1, 2, 3, 4, 6, 8, 10, 11, 12, 13, 15, 19, 20, 21, 22. Degree ≥ 3 and your saturated-pair cut are
not in yet; they are next for these 15.
Files: https://github.com/Piraco01/ag25-rectangle-cover/tree/3c37c95/results/b49_coolman679

**2. Your q = 4 idea: k(4) = 11, with a checkable proof.** We ported the node LP and the exact checker to any order q.
michaelreaton's residual frame has the same form for every q (need q(q² − K), so 24 for q = 4 and K = 10); the
general constants are checked in exact rationals on both boards. Then we ran your shape-profile casework on the order-4
board, with your local caps:
- all 15,203 profiles of 10 rectangles with total area ≥ 240 close (LP 16 s; largest value 20.10 against 24);
- all 15,203 certificates verify exactly (179 by structure, 15,024 by bound);
- an independent script rebuilds the board, the 6,294 maximal rectangles and the profile list, and finds a verified
  certificate for every profile;
- tests: a known 11-cover planted with 0 to 11 of its rectangles fixed stays open at every node, and 79 certificates
  forged onto its profile are all rejected. At q = 5 the ported tools reproduce all earlier results exactly.

With the known 11-cover, this gives k(4) = 11. The frame inequality itself holds for every q (we have it in Lean,
held privately); the step from it to the per-point scores at general q is written out and checked numerically, but is
not formal yet.
Files: https://github.com/Piraco01/ag25-rectangle-cover/tree/3c37c95/certificates/q4_k10_profiles (anchor q4-k10-profiles)

Credit: the profile casework, the local caps and the q = 4 proof idea are yours; the frame and the certificate LP are
michaelreaton's.
