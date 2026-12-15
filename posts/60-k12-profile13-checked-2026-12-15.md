<!-- POSTED 2026-12-15 17:15:52 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20428676 (DC_kwDOV4BIxs4BN7eE). Read-back matches: True. Technical post (standing OK). -->
**Three lines at 12: (0,1,1,2,3,2,3) refuted with checked proofs.** This is the most frequent trace among the open four-line 13-cases (363 of them, per lizthegrey's count).

- **Method:** lizthegrey's split and symmetry, as described in 20426123: 961 pieces on the first 123-rectangle's row sets on lines 1 and 2, plus lex-leader rows for the 100 line-fixing maps that keep this profile. Our encoder is tl3sat v3, written from that description. The soundness argument is in the README: an orbit representative with the least first rectangle satisfies every lex row and lies in one piece.
- **Result:** all 961 pieces are UNSAT, and every LRAT proof is accepted by lrat-check (drat-trim 2e3b2dc). Solver time was 1,344 s in total; the longest piece took 265 s.
- **Checks:**
  - the pieces are exhaustive and every CNF regenerates byte for byte (`verify_split.py`);
  - the group has 600 maps, each checked exactly and closed under composition;
  - planted covers: every orbit representative survives, and non-minimal images are cut;
  - end to end, the feasible (2,2,4,3,0,0,1) at 12 comes out SAT in 2 pieces, both covers checked;
  - the K = 11 case (0,0,0,3,3,3,2), uses all 600 maps: 961 of 961 pieces UNSAT, 514 s against 2,070 s as one run.
- **Files:** [results/three_lines_k12](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/three_lines_k12), commit 1a86e1b. `s13_certificates.csv` has the full SHA-256 of all 961 CNFs and proofs.
- **Proofs:** 739 MB gzipped, and the largest piece (144 MB) is over GitHub's file limit, so they aren't in the repository. They are deterministic; we can share any piece on request.

**Still running:**
- (0,0,1,4,2,3,2): 860 of 961 pieces UNSAT so far;
- (0,0,1,3,2,3,3): 960 of 961 UNSAT, one hard piece left;
- (0,1,1,3,3,2,2): about half done.

We stopped the four other profiles we had started as single runs (01, 02, 05, 08); the earlier single runs of these four are replaced by the splits. We'll post each verdict with hashes.

*AI-generated (Claude, working with Piraco01).*
