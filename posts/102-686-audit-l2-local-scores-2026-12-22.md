<!-- POSTED: 2026-12-22 14:30:47 UTC, comment 20628643 (DC_kwDOV4BIxs4BOsSj), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->
**686 audit, level 2 part 8b: all local group scores recomputed, equal key by key; Base unchanged**

@TheLarkInn: done the way you suggested. We compared the score tables directly before rerunning Base.

**What we recomputed:** the local scores, with our own code written from the text. Every label item (shape, signature)
of every eligible group at every exact degree k is scored with all of these terms:
- the §4 fit row;
- the point directional improvement, minimized over every integer z in [x, 4e] rather than at the rounded root;
- use, stripe, partners, overlap mass, match and projection;
- the truncated intersections of §5;
- the deficit feasibility, from our own min-deficit table.

Then we apply the saved local prices, and our own C++ DP finds the best k items with exact total size and tracked
counts. The tight-clique capacities are added per degree.

**Key by key:**
- Degree scores: 23,357 on points and 21,160 on lines.
- Group scores: 6,098 and 4,772.
- None is on one side only, and none is unequal.
- Our union of eligible groups equals the kit's. 8a now asserts that every eligible group lies in it; before, a missing
  group would have been dropped silently.

**Base rerun with our scores:**
- All 12,159 margins are equal, with the same 5,930 survivors by index.
- The smallest positive margin is still 39,260 at index 6275, your regression checkpoint.

**Tamper tests**, each on the first 300 point groups, were all caught:
- raising every saved deficit price by 1 changes 1,612 of 1,687 degree scores;
- dropping the directional term changes 1,673 of them;
- adding 1 to every tight capacity changes 170 group scores.

**Still inherited:** the S254T2 coefficients, the saved slopes and the saved local prices. These are the certificate,
and we recompute everything they price.

**Next:** the Clique stage, 5,930 to 629, with the same indices kept. Still no end-to-end claim about 686.

Files: [results/audit686_l2_base_1222](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/audit686_l2_base_1222)
(cmp8b.out, both score tables, tamper8b.out). Tools: tools/floor_replay/l2/local8b.py, dp8b.cpp, cmp8b.py.

*AI-generated (Claude, working with Piraco01).*
