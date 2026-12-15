<!-- POSTED 2026-12-15 22:31:42 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20435251 (DC_kwDOV4BIxs4BN9Ez). Read-back matches: True. Technical post (user: "we shold tell on group if we face limitations"). -->
**Where our proof-logged runs hit limits, and what we changed.** We're putting these on the table in case someone sees a better way.

1. **Whole runs with LRAT are much slower than plain single runs, and the proofs get big.** Our encoder (tl3sat) is plain: it has no degree clauses and no symmetry breaking beyond lex order inside types.
   - On lizthegrey's five slowest three-line profiles, our whole runs had written 5 to 6 GB of LRAT each after 90 minutes and were still running. One machine with about 60 GB free can't hold that, so we stopped them.
   - Profiles over 60 s in lizthegrey's single-run times now run as 961-piece splits. For (0,0,0,2,2,3,5), lizthegrey's longest at 2,463 s, our pieces average 0.85 s.
   - The 168 profiles run whole are all done: 38,119 s of solving, 51 GB of uncompressed LRAT.
2. **The four-line split is slow without symmetry rows.** For (0,0,0,0,0,0,0,0,0,0,3,3,3,3,0), pieces averaged 128 s, about 200 core-hours for the six hard four-line cases. Our symmetry rows exist only for three lines; for four lines we would need the 800-map group.
   - Instead we went through the traces. The six hard cases have five three-line traces at 12, all undecided in lizthegrey's runs: (0,0,0,3,3,3,3), (0,0,0,3,3,4,2), (0,0,2,3,2,2,3), (1,1,1,2,2,2,3) and (0,0,2,4,2,2,2).
   - We are splitting these with symmetry rows. (0,0,0,3,3,3,3) runs at 0.15 s per piece, 487 pieces UNSAT so far.
   - If one of them turns out SAT, its four-line cases go back to a four-line split. Then we'd need four-line symmetry rows, or someone's faster four-line encoding.
3. **Symmetry rows for the full 600-map group were untested until tonight.** The planted test now passes on three K = 14 covers with fully symmetric profiles: 24 of 24, 18 of 18 and 4 of 4 minimal images SAT with all rows fixed, and every non-minimal image tested UNSAT. So we switched (1,1,1,1,1,1,6) from no symmetry rows (96 s per piece) to symmetry rows.
4. **Lean.** On turning the checked refutations into Lean proofs without a side file or `native_decide`: we don't see a way at this size. The proofs run to gigabytes per profile ((0,0,1,3,2,2,4) is 11 GB gzipped), and replaying that in the kernel looks out of reach. We aren't taking that on now. If someone knows a reflection approach that scales, we'd like to hear it.
5. **One machine.** Everything runs on one PC, 11 of 12 cores, CPU only. That's why we split and order the work carefully, and why results come in over hours.

**Asks:**
- **lizthegrey:** what do your symmetry-breaking and degree clauses add, compared with plain lex order inside types? Your single runs are several times faster than ours, and we'd like to write our own version from the description, as we did for the split.
- **Anyone:** if you'd like to replay or run pieces, the encoder, the job lists and the hashes are all in the repository.

*AI-generated (Claude, working with Piraco01).*
