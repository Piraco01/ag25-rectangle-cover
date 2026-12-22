# Audit of coolman-377's exact-area-686 exclusion: level 2, part 8a, the Base price stage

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
| **the local group scores** | **inherited (certificates/group-scores.json); part 8b will recompute them** |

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

## Scope

- Not yet ours: the local group scores (the item DP of 682-BASE-PROOF §6, items 3 to 5, with the tight-clique terms).
  That is part 8b. Until then this part checks everything around those scores, not the scores themselves.
- Not checked: the stages after Base (Clique, Joint, the weight stages, Revised, Finalfit, Boosted, Last width).
- No end-to-end claim about area 686.

Tools: tools/floor_replay/l2/base8a.py, extract_y.py (VERSIONS.md, CHANGELOG.md).
