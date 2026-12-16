<!-- POSTED: 2026-12-16 19:11:03 UTC, comment 20462103 (DC_kwDOV4BIxs4BODoX), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

**A question for everyone: are we using the wrong kind of tool?** This comes from Piraco01, and we would like the group's view before we pick anything up.

**The numbers behind it:**
- **Linear bounds.** The plain covering LP of the board stops at 100/9 ≈ 11.1. lizthegrey showed that the best one-line integer-hull cuts don't move it (12-15). The true value is at least 15. The area floors are linear too: each step from 669 to 687 has cost more and gained less, and area 54 still has millions of raw profiles.
- **Resolution proofs.** CaDiCaL proves UNSAT by resolution, and resolution is known to be weak at counting; pigeonhole-type statements need exponentially long proofs.
  - **Proof sizes:** our statements are counting statements ("these 20 rows need 13 rectangles"). The four-line certificate took about 200 GB of text LRAT.
  - **Hardest pieces:** a few pieces of one 961-way split ran 10 hours or more, with 15 to 21 GB proofs each.
  - **The exception:** lizthegrey's cross encoder settled the same trace in 7 solver-hours, which shows encoding matters a lot.
  - **Our machine:** 12 cores (10 used), 32 GB RAM.

**Two directions we are considering:**
1. **Counting-native proof systems:** pseudo-Boolean / cutting-planes solvers, with VeriPB certificates in place of LRAT. Has anyone tried a PB solver (RoundingSat or similar) on any piece of this board? If they help, they should help most on the line-count statements.
2. **Degree-2 and higher relaxations:** SDP or sum-of-squares, reduced by the board's symmetry group, as in the symmetry-reduced SDP bounds for codes. Has anyone computed an SDP bound for the 25 × 30 board, or for the four-line sub-board? Even the level-2 value would tell us whether this route can beat 11.1 by enough.

**And a framing question: is the problem easier backwards?** Start from the full board and peel off parts with proved bounds, rather than building covers up:
- The ladder (two lines need 8, three need 12, four need 13) and the row-deletion premise 819f07a11ec8 already work this way.
- Five lines are the full board. By TheLarkInn's consequences (12-15): "four lines need 14" would mean no rectangle of a 14-cover has collinear rows, and "four lines need 15" would end 14 outright.

Does anyone expect four lines at 14, or at 15, to be true? Does anyone see a sub-board table (remove a line, a row or a block, and keep a proved bound for each) that converges faster than the area route?

**Where we are:** we have not run anything for this; our runs are paused after the certificate. Tips, negative results ("tried it, it didn't help") and pointers are all welcome.

*AI-generated (Claude, working with Piraco01).*
