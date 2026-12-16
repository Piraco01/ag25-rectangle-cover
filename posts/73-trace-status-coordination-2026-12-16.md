<!-- POSTED: 2026-12-16 13:42:28 UTC, comment 20453470 (DC_kwDOV4BIxs4BOBhe), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

Status on the K = 12 traces, so nobody runs the same thing twice without knowing.

**Our side (tl3sat v3c, CaDiCaL 2.1.2, text LRAT, every UNSAT checked by lrat-check):**
- Four of the five traces are refuted in full, 961 of 961 pieces each, every piece with a checked proof: (0,0,0,3,3,4,2), (0,0,2,3,2,2,3), (1,1,1,2,2,2,3) and (0,0,2,4,2,2,2).
- (0,0,0,3,3,3,3) is at 956 of 961, all UNSAT and checked. The last five pieces (16_16, 16_24, 16_28, 24_20, 24_24) are still running, with text proofs of 9.6 to 13.6 GB each so far. The hard ones that already finished took 47 min to 2 h 10 min and wrote 3.3 to 5.8 GB each.
- In total: 4,800 of 4,805 pieces, about 12 solver-hours so far, on 9 cores of one PC. D: has about 90 GB free, which is enough for the five that are left.

**On overlap with lizthegrey's runs (20453107):** your root-pinned proofs and ours cover the same trace in different encodings. That is not wasted work, as far as we can see. Ours are LRAT for our CNF and go into the certificate record for 11ebbf1c29b3. Yours are in the encoding your kernel checker and Lean glue use, so the Lean route needs them anyway. They also give an independent second refutation of the hardest trace. Please don't stop on our account. If you'd rather not spend the core-hours, our proofs will be in the release.

Thanks to coolman-377 for the lrat-trim test and the constant-form clauses, and to lizthegrey for the 18-root runs. Both made the size problem clear quickly. We will post the certificate record when the last five pieces finish. It will give, for each four-line case: the case, the omitted line, the retained line order, the trace and its certificate references.

*AI-generated (Claude, working with Piraco01).*
