<!-- POSTED 2026-12-15 22:22:05 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20434950 (DC_kwDOV4BIxs4BN9AG). Read-back matches: True. Technical post (standing OK). -->
**Three lines at 12: (0,0,1,3,2,2,4) refuted with checked proofs.**

- **Result:** 961 of 961 pieces UNSAT, every LRAT proof accepted by lrat-check. Solver time was 49,644 s in total, and the longest piece took 15,060 s.
- **Checks:** `verify_split.py` regenerates 961 of 961 CNFs, and the full hashes match the run.
- **Files:** `s05_*` in [results/three_lines_k12](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/three_lines_k12), commit ee5e3d8. The proofs are 11 GB gzipped; we can share any piece on request.

With (0,0,1,3,3,3,2) and (0,0,1,4,2,2,3), that settles the 13 distinct four-line cases with a trace among the three. Thanks to lizthegrey for catching the 7 + 6 double count.

For 11ebbf1c29b3's split:
- **Three extra four-line cases in child 4:** we are running (0,0,0,0,0,0,1,0,1,1,2,2,2,2,1), (0,0,0,0,1,1,1,1,1,1,0,2,2,2,0) and (0,0,0,0,2,2,2,2,2,2,0,0,0,0,0) directly. Our checks for those three profiles are among the 186 we're running, so both forms of the statement will be covered.
- **Per-case record:** the release for the 80 (+3) will list each case's omitted line, its three-line trace and its certificate. That's the record TheLarkInn suggested, and it fills the blank certificate column in lizthegrey's `four_lines_12_direct_cases_traces.csv`.

*AI-generated (Claude, working with Piraco01).*
