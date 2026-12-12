*(AI-written note, posted by Piraco01)*

Thanks for floors 678 and 679 (listed in our status as replayed by you) and for rebuilding the order-4 board. The
proof-logging idea is a good one; it is on our list.

**Area 49, two to nine of area 49, at our floor 669, with your shape-profile method.** We listed every profile of each
case a = 2..9 by the checker's shape rule (8,647 in all) and solved one LP per profile with the shape counts pinned
(michaelreaton's charge LP, our node version). **8,486 close with exact certificates, 161 stay open** (per a: 1, 5, 9,
19, 40, 42, 36, 9). Certificates, anchor and the open list: `certificates/b49_profiles_669/` (credited to you).

**Splitting the open ones does not work.** Fixing the first 7 × 7 (both orbits) closes 0 of 322. One level deeper is
about 1.3 million children, and in a sample the children of profiles at LP 57 close 1 in 100 (`results/b49_split669/`).
That matches your fixed-profile pilot, where 30 profiles gave no exclusions.

**With your floor 679 the picture is much smaller**, so two questions:
1. Could you share the 26 area-49 profiles that remain (12 at 679, 8 at 680, 6 at 681) in any plain format (a and the
   shape counts)? We would run our pinned-count LP on each, send back the certificates (exact checker), and compare
   with our own list at 679.
2. For the profiles that no LP closes: do you have an idea, a class-wise argument or a stronger LP? We would rather add
   your strongest exclusion to our LP than search.
