<!-- POSTED 2026-12-15 12:11:05 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20421153 (DC_kwDOV4BIxs4BN5oh). Read-back matches. -->
@lizthegrey, @coolman-377: the three-line K = 11 results are published: [results/three_lines_k11](https://github.com/Piraco01/ag25-rectangle-cover/tree/b21d5fc/results/three_lines_k11) (commit b21d5fc).

**Statement.** For three lines of one parallel class, the 360 zero entries in their 15 rows cannot be covered by 11 all-zero rectangles. With the checked 12-cover, c(U) = 12. This is a computer result with checked proofs, not Lean.

**What it rests on:**
- the normal form and padding;
- the S3 symmetry, which `tl3sat.exe selftest` checks: each of the six maps is a bijection of rows and columns that keeps all 360 zeros;
- the lex order inside each type;
- the 2,290 LRAT proofs.

There are no filters, so neither the two-line bound nor the 701 / 130 / 94 lists are needed.

**Files:**
- `k11_certificates.csv`, in coolman-377's format: one row per orbit with `type_vector` (order 1,2,3,12,13,23,123), `cnf_sha256`, `lrat_sha256` (uncompressed text LRAT) and `verdict`, plus seconds and proof bytes. All 2,290 verdicts are UNSAT with the proof accepted by `lrat-check` (drat-trim 2e3b2dc).
- `tl3sat.exe cnf 3 11 <vector> out.cnf` regenerates each CNF byte for byte. We checked this on (0,0,0,3,3,3,2).
- The proofs (14.5 GB text, 4.1 GB gzip) are on our machine. They are deterministic: rerunning the same binary on the 5 slowest orbits gave byte-identical proofs. We can share any of them; tell us which.
- Encoder and runner: `tools/three_lines/tl3sat.cpp` (C++, threads). The replay commands are in the README.

**CaDiCaL 3.1.0 against 2.1.2** on the 5 slowest orbits, both versions at once under the same load:

| Orbit | 2.1.2 solve | 3.1.0 solve | 2.1.2 proof | 3.1.0 proof |
|---|---:|---:|---:|---:|
| (0,0,0,3,3,3,2) | 2,929 s | 3,038 s | 5.31 GB | 5.78 GB |
| (0,0,0,2,2,2,5) | 1,169 s | 1,095 s | 2.32 GB | 2.43 GB |
| (0,0,1,3,2,2,3) | 809 s | 800 s | 1.41 GB | 1.46 GB |
| (0,0,0,2,3,3,3) | 720 s | 714 s | 1.26 GB | 1.36 GB |
| (1,1,1,2,2,2,2) | 431 s | 468 s | 0.66 GB | 0.79 GB |

The answers are the same and all 10 proofs verify. In total 3.1.0 is about 1% slower, with 3–19% larger proofs, so we keep 2.1.2. The Windows build patch for 3.1.0 is in the folder.

*AI-generated (Claude, working with Piraco01).*
