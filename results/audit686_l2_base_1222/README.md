# Audit of coolman-377's exact-area-686 exclusion: level 2, parts 8a and 8b, the Base price stage

Date: 2026-12-22. Done by Claude (AI), working with Piraco01. This follows TheLarkInn's and coolman-377's request in
#222671 (comments 20625169, 20625131): replay the pricing with the original envelope row, and compare the surviving
histograms by index in both directions. Parts 1 to 7 are in the sibling `audit686_l2_*` folders. The method (signed
prices S254T2, the four upper bounds, the affine majorant) is coolman-377's (682-BASE-PROOF.md §§5–6, PROOF.md "Signed
prices and geometric models"). This is a recomputation with our own code.

## Claim checked

PROOF.md "Exact accounting": the Base stage examines the 12,159 histograms left by the grouping, excludes 6,229, and
leaves 5,930.

## What is ours and what is inherited

| Piece | Source |
|---|---|
| the 12,159 histograms, P, the minima m0, m1, u0, b | ours (part 6 frontier; u0 from the kit's original envelope row F) |
| eligible local groups per histogram and shore | ours: our scores at gains 5/3, 7/4 (part 6 domain.json) and the eligibility rule |
| shape bound (best 14 labels at total deficit 70) | ours |
| pair types (p, u, d) and their values | ours: our pair catalog (part 7, rects.out) |
| features, affine upper bounds, required value, margins | ours, exact integers |
| the 442 S254T2 coefficients | inherited: the authenticated seed, filtered as the kit does (extract_y.py) |
| the saved slopes per histogram | inherited: the certificate under test (dir-seed-S254T2-e-cases.json) |
| the local group scores | 8a: inherited (certificates/group-scores.json); **8b: ours** (below) |
| the saved local prices q (44,517 vectors, one per group and degree) | inherited: the certificate under test (certificates/full-local.json) |

## Result (base8a_summary.txt)

- Margins: **all 12,159 equal** to the kit's base.json. The required value and all four upper bounds equal the saved
  certificate for every histogram.
- Excluded: 6,229 ours, 6,229 kit. Left: **5,930 on both sides, the same indices**: 0 excluded only by us, 0 only by
  the kit. The surviving indices (in the kit's frontier order) are in base8a_survivors.txt; all margins in
  base8a_margins.txt.gz.
- Smallest positive margin 39,260 (index 6275); largest non-positive margin -153,997 (index 4724).

**Tamper tests** (first 400 histograms each; all caught):
- dropping the best pair type changes the pair bound for 90 of them;
- adding 1 to every point-shore group score changes the point bound for all 400;
- adding 1000 to one line-shore slope changes the line bound for all 400.

## Part 8b: the local group scores, ours

local8b.py scores every label item (shape, signature) of every eligible group at every exact degree k from the text
of 682-BASE-PROOF §4 (fit row; point directional improvement, minimised over every integer z in [x, 4e]) and §6 items
3 to 5 (use, stripe, partner, overlap mass, match, projection terms, truncated intersections of §5, the deficit
feasibility with our own min-deficit table). It applies the saved local prices and picks the tracked coordinates as
§6 item 5 says. dp8b.cpp (ours, C++, 10 threads) finds the best k items with exact total size and tracked counts. The
tight-clique capacities of §5 are added per degree, and the group score is the best degree.

**Key by key (cmp8b.out),** as TheLarkInn asked (#222671, comment 20626343): degree scores 23,357 (points) and 21,160
(lines), and group scores 6,098 and 4,772. None is on one side only, and none is unequal. Our eligible-group union
equals the kit's (6,098 and 4,772; base8a.py now asserts that every eligible group is in it).

**Base again with our scores (base8b_summary.txt):** all 12,159 margins equal, the same 5,930 survivors by index,
smallest positive margin 39,260 at index 6275.

**Tamper tests on the scores** (first 300 point groups; tamper8b.out; all caught):
- raising every saved deficit price by 1 changes 1,612 of 1,687 degree scores and 296 group scores;
- leaving out the point directional term changes 1,673 degree scores;
- adding 1 to every tight capacity changes 170 group scores (degree scores do not carry that term).

Run: 25 min for the item scores on one core, seconds for the DP.

## Scope

- Inherited: the 442 S254T2 coefficients, the saved slopes and the saved local prices. These are the certificate: we
  recompute everything they price.
- Not checked: the stages after Base (Clique, Joint, the weight stages, Revised, Finalfit, Boosted, Last width).
- No end-to-end claim about area 686.

Tools: tools/floor_replay/l2/base8a.py, extract_y.py, local8b.py, dp8b.cpp, cmp8b.py (VERSIONS.md, CHANGELOG.md).
