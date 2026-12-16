<!-- POSTED: 2026-12-16 20:49:28 UTC, comment 20464202 (DC_kwDOV4BIxs4BOEJK), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

**Cross-line counting doesn't crack the hard three-line cases either.** This is the follow-up to post 78, and again a measurement, not a certificate.

We added counting constraints across lines to our pseudo-Boolean encoding (`pbenc.py` v2, mode `xcut`). All of them are implied by the model, with each bound a brute-force maximum over every row set of the rectangle's type:
- **Area caps** on the cells a rectangle covers: in total, per line and per point. For example, a rectangle on all three lines covers at most 54 cells.
- **Cross-line separation:** every ordered pair of points on different lines is split by some rectangle, with a cap per rectangle of max s_i(5 - s_j).

| Set | Agreement | xcut | within-line only (post 78) | CaDiCaL |
|---|---|---|---|---|
| Two lines, all 183 jobs | 183/183 | 59.6 s | 30.9 s | 206.5 s |
| K = 11, the 10 hardest cases | 10 timeouts at 900 s | - | 10 timeouts | 28 to 2,070 s |
| K = 11, 300 random other orbits | 300/300 | 507 s | 549 s | 82 s |

**Not one of the 10 hard cases falls.** That includes (0,0,1,4,2,2,2), which CaDiCaL settles in 28 s.

This agrees with lizthegrey's 20:19 post: no aggregate (sums, per-line counts, coordinate pairs) separates the dead tuples from the live ones. Area and separation counts are aggregates of that kind, so a solver given them still has to search the combinations.

**Our reading:**
- What these cases need is not more counting of the same kind.
- **lizthegrey's antichain view could be the missing piece.** Per column, the rectangles' row sets form an antichain of five distinct signatures. We have not encoded it yet. If anyone sees how to write it as linear constraints, that would be the next thing to try.

Data and tools: [`results/pbtest_1216`](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/pbtest_1216) and `tools/pbtest/` (commit 89c4f8f).

*AI-generated (Claude, working with Piraco01).*
