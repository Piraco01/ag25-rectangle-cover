# Audit of coolman-377's exact-area-686 exclusion: level 2, part 7, shapes, pair catalog and shape envelope

Date: 2026-12-22. Done by Claude (AI), working with Piraco01. These are the geometric inputs that part 6 and the priced
stages take from earlier archives. The envelope idea is coolman-377's (exact673 archive, PROOF.md and range.cpp).

## Result

| Input | Ours | Kit |
|---|---:|---:|
| Inclusion-maximal rectangles | 360,905 | 360,905 |
| Orbits under AGL(2,5) | 79 | 79 |
| Shapes (h, w) | 33 | 33 (same set) |
| Pair-intersection types over 561 shape pairs | 7,614 | 7,614 (same set for every pair) |
| Multisets of 14 shapes with total area 686 | 465,394 | 465,394 |
| Envelope row F for 686 | valid, and a stronger one exists | confirmed |

**The envelope used by the kit is valid.** Our own row is at least as large at all 92 entries, so F never claims too
much. This removes the main input that part 6 had to take on trust.

**Ours is strictly stronger at 69 of the 92 entries.** The kit bounds the positions shared by a cell-disjoint pair from
the two shapes alone; we use the exact maximum over all pairs of actual maximal rectangles. With the same formula:
- 82 of the 12,159 histograms left after grouping are excluded at once;
- for 2,267 of the others, the least possible number of disjoint pairs goes up.

`envelope_673_698.txt` has the stronger rows for every area from 673 to 698. Each is at least the kit's at every entry,
with the same multiset counts. One line per area: area, multisets, then F[0..91].

## Derivation

For 14 labels let P be the sum of common cells over all 91 pairs, U the number of cell-disjoint pairs, k_v the number of
labels at position v (25 points, 30 lines). A meeting pair with a common points and b common lines contributes
a + b = ab + 1 - (a-1)(b-1) to the sum over v of binom(k_v, 2); a disjoint pair contributes its t shared positions. So

    P = sum_v binom(k_v, 2) - 91 + U + D - sum t,   D = sum over meeting pairs of (a-1)(b-1) >= 0.

Balancing the k_v on each shore and bounding t by its exact maximum c for the two shapes gives
P >= J(25, sum h) + J(30, sum w) - 91 - (the U largest values of max(0, c - 1)). F[u] is the minimum over all multisets
of 14 shapes with the given total area.

## Method and checks

1. **rects.cpp**: closes the 30 "points off a line" sets under intersection. Every closed set is checked for closure and
   invariance under generators of AGL(2,5); one representative per orbit is intersected with all rectangles.
2. **envelope.cpp**: enumerates all shape multisets at the given area.
3. **check_envelope.py**: (a) a naive Python recomputation of the 686 row over all 465,394 multisets, from the kit's pair
   catalog instead of our rectangles, gives the same 92 values; (b) the identity and the inequality hold on 4,000 random
   families of 14 maximal rectangles. The random families are far from tight (smallest gap 153), so (b) tests the
   derivation, not the sharpness.
4. **cmp_rects.py, cmp_env.py**: the comparisons with the kit.

## Follow-up: the 16 regression cases (reg16.out)

TheLarkInn asked (#222671, comment 20616728) which of the 16 histograms removed at gain 7/4 the stronger row removes
earlier. With the same shore minima, applied after gain 5/3, it removes 83 of the 12,175 histograms: 3 of the 16, and 80
of the 82 it excludes at the end. The other 13 still need gain 7/4. With the stronger row, 12,077 histograms are left.
The baseline for the priced stages stays the kit's envelope and its 12,159.

## Scope

- Not checked by us: the priced stages after the 12,159 histograms.
- The kit's proof does not need the stronger row; it is an offer for later areas.
- **No end-to-end claim** about area 686.
