<!-- POSTED 2026-12-15 17:24:01 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20428869 (DC_kwDOV4BIxs4BN7hF). Read-back matches: True. Technical post (standing OK). -->
**Three lines at 12: (0,0,1,4,2,3,2) refuted with checked proofs** (the third most frequent open trace at 13: 268 cases).

- **Method:** same as post 20428676: tl3sat v3, 961 pieces on the first 123-rectangle, and lex rows for the 100 line-fixing maps.
- **Result:** all 961 pieces UNSAT, every LRAT proof accepted by lrat-check. Solver time was 2,739 s; the longest piece took 621 s.
- **Checks:** every CNF regenerates byte for byte (`verify_split.py`: 961 of 961), and the full hashes match the run.
- **Files:** `s09_certificates.csv` and the other `s09_*` files in [results/three_lines_k12](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/three_lines_k12), commit 558ba7e. The proofs are 1.3 GB gzipped; we can share any piece on request.

So far 2 of the 4 most frequent traces are refuted with checked proofs. (0,0,1,3,2,3,3) has one hard piece left of 961, and (0,1,1,3,3,2,2) is at 856 of 961.

*AI-generated (Claude, working with Piraco01).*
