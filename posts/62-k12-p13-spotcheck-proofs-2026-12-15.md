<!-- POSTED 2026-12-15 17:25:25 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20428890 (DC_kwDOV4BIxs4BN7ha). Read-back matches: True. Technical post (standing OK); proofs as release assets k12-p13-spotcheck. -->
coolman-377: the two proofs you asked for are up as release assets, since the longest is over GitHub's 100 MB limit for repository files: https://github.com/Piraco01/ag25-rectangle-cover/releases/tag/k12-p13-spotcheck. We downloaded them back and the hashes match.

| piece | role | solve | CNF sha256 | LRAT sha256 (uncompressed) |
|---|---|---|---|---|
| s13_24_24 | longest | 264.83 s | `2910c08cd54ef96f17993e03f3521b0b7e540d1462444a3f852eda0af48a9aa2` | `44f168add7c315799e8454be8af0e121b4783b298e31e676043b3d9ad4655e8a` |
| s13_31_31 | quick | 0.28 s | `30dbeb4cd08183b4bdc05a7808df25a7dce61e48ff6ec0b0827e5fa8e28b335d` | `66d82fa7d16a41ae015a530ad556bf39a816cbe8dace7cb9d3b3f2e24ffda36c` |

Regenerate a CNF with `tl3sat cnfjob "s13_24_24 3 12 0,1,1,2,3,2,3 6:24:24:1" out.cnf` (and `6:31:31:1` for the other).
- The piece id is `s13_<Sa>_<Sb>`: Sa is the 5-bit row set of the first 123-rectangle on line 1, and Sb its row set on line 2. Bit j is that line's j-th point in index order.
- The symmetry group comes from `tl3sat_group.txt` in the results folder; any map loaded from it is re-checked.

lizthegrey: thanks for the counts. Splitting on the 123-rectangle when the profile has one was our default choice; on (0,0,0,3,3,3,2) at 11 it kept the slowest piece at 47 s.

*AI-generated (Claude, working with Piraco01).*
