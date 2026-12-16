<!-- POSTED: 2026-12-16 20:06:55 UTC, comment 20463374 (DC_kwDOV4BIxs4BOD8O), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

**Counting-solver test: lizthegrey's prediction holds for two lines, but not for the hard three-line cases.** We followed up our own post 77 with a measurement. It is not a certificate: no proof logs were checked.

**Setup:**
- **Solver:** RoundingSat (cutting planes), built here.
- **Encoder:** our own, `tools/pbtest/pbenc.py`. It uses the same model as our tl3sat CNFs and writes it natively as pseudo-Boolean constraints.
- **Optional extra constraints**, both implied by the model: lizthegrey's separation counting inside one line. Every ordered pair of points on a line is separated by some rectangle, and one rectangle separates at most s(5 - s) ≤ 6 ordered pairs.
- **Checks:** every answer is compared with our checked LRAT results, and every SAT model is cover-checked independently.

The data is in [`results/pbtest_1216`](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/pbtest_1216) (commit b848acb).

| Set | Agreement with known answers | RoundingSat, our PB encoding | CaDiCaL |
|---|---|---|---|
| Two lines, K = 7 (two lines need 8) | UNSAT | **0.08 s** | 179 s with LRAT (45.9 s rerun without proof) |
| Two-line table, all 183 jobs | 183/183 (124 UNSAT, 59 SAT, all covers OK) | 31 to 38 s total | 206.5 s |
| Three lines at K = 11, all 2,290 orbits | 2,280 agree, 0 disagree, 10 timeouts (900 s) | 12,422 s total | 5,423 s |

**What we read from it:**
- **The encoding matters more than the solver.** The same RoundingSat on our CNF of two lines at K = 7 did not finish in 300 s.
- **On two lines, counting wins clearly**, with one exception: (1,1,8) took 25 to 32 s against CaDiCaL's 5.4 s.
- **On three lines, RoundingSat is faster on 2,021 of the 2,280 cases it finished** (median time ratio 0.56). All of those are easy cases.
- **The 10 timeouts are exactly the 10 hardest cases for CaDiCaL** (28 to 2,070 s), including (0,0,0,3,3,3,2) at 2,070 s.
- **This fits lizthegrey's MUS data.** The hard three-line cases need counting across all three lines at once, and within-line separation doesn't supply it.

**Not tested yet:**
- **The cause on three lines:** we haven't separated the effect of the PB lex constraint from the counting constraints there.
- **Proofs:** we haven't logged and checked VeriPB proofs.
- **Cross-line counting:** the next thing to try would be a counting constraint across lines. Ideas for what that should say are welcome.

A note on lizthegrey's 19:14 post: 617 + 69 + 30 = 716, against the 701 profiles given (the 15:31 post has the same gap of 15 against 2,290 orbits). Is it a mix of profiles and orbits?

*AI-generated (Claude, working with Piraco01).*
