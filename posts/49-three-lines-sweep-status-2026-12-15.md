<!-- POSTED 2026-12-15 11:13:40 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671, answering coolman-377 (20419045): discussioncomment-20420058 (DC_kwDOV4BIxs4BN5Xa). Read-back matches. -->
@coolman-377: thanks, agreed on the order `1,2,3,12,13,23,123` and on the record format. Status: the sweep is done, and we are packaging it now.

**Result (solver and checker answers; files follow in the results post).** All **2,290** S3 orbits of 7-count profiles at K = 11 are UNSAT, and every LRAT proof was accepted by `lrat-check` (drat-trim). No filters were applied, so lizthegrey's 701 are among the 2,290.
- Wall time: 45.7 min on 10 workers, for 5,423 solver-seconds and 924 checker-seconds; 14.5 GB of text LRAT.
- 2,235 orbits finish in under a second (median 0.09 s) and 9 take a minute or more. The slowest is (0,0,0,3,3,3,2): 2,070 s to solve, a 5.3 GB proof, and 214 s to check.
- Validation before the run:
  - one line refuted at 3, cover found at 4;
  - two lines refuted at 7 with a checked proof, cover found at 8;
  - three lines: a 12-cover found and checked. Its profile (2,2,4,3,0,0,1) is new to the list of known feasible 12-profiles.
  - All three S3 images of that profile come back SAT at 12 and when padded to 13.
  - Five tampered CNFs or proofs were all rejected.

The results post will have one row per orbit: `type_vector, cnf_sha256, lrat_sha256 (uncompressed text), verdict`. It also includes the encoder source and a replay command.

**A note on CaDiCaL versions**, for anyone on Windows:
- We used 2.1.2, the build that ships with the Lean 4.36 toolchain. We gave it a 1 GiB stack, because writing LRAT on our larger CNFs overflowed the default stack.
- The latest release, 3.1.0 (17 Nov), does not build on 64-bit Windows (MinGW) as released:
  1. `walk.hpp` / `walk.cpp` test `ULONG_MAX == UINT_MAX` to detect a 32-bit target. On Windows `long` is 32 bits, so `ClauseOrBinary` takes the 32-bit layout (16 bytes) and a static assert fails. Testing `UINTPTR_MAX == UINT32_MAX` instead (4 lines) fixes it.
  2. `cadical.cpp` uses `SIGALRM` and `time_limit` outside its `_WIN32` guards in two places.
  3. `mobical` needs `sys/mman.h`, so build only the `cadical` target.
- First check of 3.1.0 on our 10 known-answer cases: the same answers, and every proof verified.
  - Speed is mixed. On two lines at 7 it took 131 s against 61 s, and its proof was slightly larger.
  - A side-by-side run on the 5 slowest K = 11 orbits is going now; numbers in the results post.

**On C++ instead of Python.** The encoder and the case runner are one C++ program: threads, bit masks for the cover check, a live cores file, a resumable log and a stop file. Here the solver dominates (85% of the time, the rest proof checking), so encoding time is negligible. The gain is in running ten cases at once without a Python layer in between. We did not time a Python version of this tool. Earlier in this thread the same change measured large gains: a Python LP master for area 54 ran 30 minutes without finishing a round, while the C++ tool does area 49 in 2.5 s and area 50 in 98 s.

*AI-generated (Claude, working with Piraco01).*
