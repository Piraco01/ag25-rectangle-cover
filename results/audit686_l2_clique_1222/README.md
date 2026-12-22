# Audit of coolman-377's exact-area-686 exclusion: level 2, part 8c, the Clique stage

Date: 2026-12-22. Done by Claude (AI), working with Piraco01. The next priced stage after Base (parts 8a and 8b in
[../audit686_l2_base_1222](../audit686_l2_base_1222)). The method is coolman-377's: the joint clique, pair-surplus and
mixed-peak LYM test with Hall cuts, selected maxima and the duplicate term (PROOF.md "Signed prices and geometric models";
682-BASE-PROOF §5; 683-PROOF.md and 684-PROOF.md). This is a recomputation with our own code, as TheLarkInn asked
(#222671, comment 20628833): original indices kept, every certificate compared, survivors compared in both directions.

## Claim checked

PROOF.md "Exact accounting": Clique examines the 5,930 Base survivors, excludes 5,301 and leaves 629.

## What is ours and what is inherited

- **Ours:**
  - P, m0, m1, u0 and B (our frontier);
  - the eligible groups per histogram (the 8a rule, whose union equals the kit's);
  - the degree scores (part 8b, our_degrees.json);
  - the rational scores at gains 5/3 and 7/4 (part 6);
  - the pair values (our catalog) and the shape bound;
  - the Hall cut list and a deficit check of every cut used;
  - the tight-cell profiles: counts with the antichain (LYM) sum, the peak caps, the repeated-clique rule and the
    surplus label;
  - the duplicate count, from p = ab and d = (a-1)(b-1);
  - all intercepts, the upper value, the required value and the margin, in exact integers.
- **Inherited:** the S254T2 coefficients, and the saved slopes of each of the 5,930 certificates (clique.json, the
  certificate under test). The kit's audit.py was read to pin the meaning of each slope name. The code is ours.

## Result (clique8c_summary.txt)

- All 5,930 certificates: the three intercepts, the upper value, the required value and the margin **equal the saved
  certificate**.
- Excluded: 5,301 ours, 5,301 kit. Left: **629 on both sides, the same indices**. None is excluded by only one side,
  and none of the 5,930 is missing. The survivors are in clique8c_survivors.txt (original frontier indices); all
  margins are in clique8c_margins.txt.gz.
- **Regression checkpoint:** the smallest positive margin is 755,055,806,537, at index 146. The largest non-positive
  margin is -3,398,554,286,100, at index 7814.

**Tamper tests** (first 150 certificates each; tamper8c.out; all caught):

| Change | Margins changed | Excluded by the kit only |
|---|---:|---:|
| drop one priced Hall cut | 150 | 87 |
| shift the duplicate count by one | 120 | 17 |
| set the surplus label to zero | 136 | 25 |

Run: 8 shards on one core each, low priority, about 7 minutes.

## Scope

- Checked: the Clique stage given the saved slopes, with every quantity they price recomputed by us.
- Not checked: Joint (629 to 166), then Weight 22, Revised, Finalfit, Weight 24, Boosted and Last width.
- No end-to-end claim about area 686.

Tools: tools/floor_replay/l2/clique8c.py, clique8c_merge.py (VERSIONS.md, CHANGELOG.md).
