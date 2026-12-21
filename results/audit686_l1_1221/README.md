# Audit of coolman-377's exact-area-686 exclusion (floor 687): level 1, a replay of their code on our PC

Date: 2026-12-21. Done by Claude (AI), working with Piraco01. Requested by coolman-377 (#222671, post 89).

**What this is, and what it is not.** Level 1 (L1) means we ran coolman-377's own replay of the
M-015F-affine14-exact686 kit on a different machine and OS (Windows 11, MinGW g++, Python 3.10) and compared every
stage with their own replay log. It shows that the archive is complete (apart from the known quick.cpp gap below),
runs end to end somewhere else, and gives the same results as their log. It is **not** an independent check of the
mathematics: every stage is their code. Independent checks with our own code (L2) are separate and not done yet.

## Inputs

- Kit: `M-015F-affine14-exact686.zip`, sha256 `604941d976b70acddb2e2aa5edb73145e7faaf6c0c390e93f3c9beee98f81070`
  (their 12-15 attachment; the 12-19 re-post is byte-identical). Fresh extraction. Every file was checked against
  the kit's SHA256SUMS at the start of each run.
- Their log: `area686-mission-control-replay.txt` from the floors-680-687 replay handoff, sha256
  `086e610cf26f3cf7f964e7bc4ff4530136d6645068c62ecb14b9112f4c46b628`.
- Before running, all 114 code files were read in full for safety: local g++ builds into temp dirs only, writes
  only inside the kit, no network, no exec of downloaded data.

## Two changes to their environment (neither touches a kit file)

1. **binary/quick.cpp is missing from the kit** (a known packaging gap). Stages 27, 28, 29, 30, 33 and 41 need it.
   As coolman-377's own replay did, we used the copy from the exact-685 kit, sha256
   `0ce6c33333cabbc14ee308a07bf685b6964c1289d062e1852e88727e5b60c48e`. Our driver checks this hash before each run.
2. **Windows line endings.** On Windows, MinGW programs write `\r\n` to stdout. Several stages compare a C++
   program's stdout byte for byte with an LF certificate, so run 2 failed at stage 17 (checktriple: 9,196 bytes
   against 8,768). After `\r\n` -> `\n`, both builds of triple.cpp (orbit and `-DEXHAUSTIVE`) were byte-identical
   to `certificates/triples.txt`, whose hash matches the kit's SHA256SUMS. So this was a platform issue, not a
   mathematical mismatch. Fix: `tools/floor_replay/binstdout.h`, force-included in every build through the kit's
   own `CXX` setting (`CXX="g++ -include .../binstdout.h"`), so stdout is in binary mode before `main()`. Every kit
   C++ build reads `CXX`. Runs 1 and 2 (stages 1-16) did not need it; run 3 (stages 17-57) used it.

## Runs

The kit's `replay.py` cannot resume, so `tools/floor_replay/resume.py` takes the same 57-stage task list from
replay.py (read with `ast`, not run), checks every manifest hash and the quick.cpp hash, and runs the same child
command lines (`python -Bu -S <stage>.py args`) from a given stage. Environment `M015F_JOBS=8 M015F_AUDIT=8`,
priority BelowNormal.

| Run | Stages | When (UTC) | End |
|---|---|---|---|
| 1 | 1-6 (replay.py itself) | 12-19 15:45 to 18:30 | stopped by us during stage 6 for a shutdown; stages 1-5 passed |
| 2 | 6-17 (resume.py 6) | 12-21 09:27 to 12:11 | stages 6-16 passed; stage 17 failed on line endings (above) |
| 3 | 17-57 (resume.py 17, with binstdout.h) | 12-21 12:13 to 13:28 | **"Passed 57 stages"** |

Output, as LF copies: `run1_stages01-05.out`, `run2_stages06-17.out` (+ `run2.err` with the stage-17 traceback),
`run3_stages17-57.out` (+ `run3.err`).

## Comparison with their log (`tools/floor_replay/cmp_log.py`, result in `compare_with_mission_control.txt`)

The script splits both logs by stage and compares the lines as multisets.

- **42 of 57 stages print exactly the same lines.**
- In 14 more, every line we print is also in their log. Their extra lines are:
  - progress and batch notes from their batched or resumed driver (stages 5, 6, 13, 24, 57);
  - stderr lines that their log captured and our stdout file does not (stages 17, 18, 21: "25198 closed anchored
    choices ...", "875642 ordered placements ..."; the same lines are in our .err files);
  - their compiler-wrapper note "Using authenticated predecessor quick.cpp ..." (stages 27-30, 33, 41).
- Stage 12 (audit clique): the result line is identical, "Direct audit clique 5930 comparisons, 5301 strict."
  Only the per-shard progress lines differ, because they ran 2 shards and we ran 8.

Main results reproduced, as printed:
- census: 6,838,459 histograms in 660 aggregates, with stage 4's first-exclusion split identical;
- grouping: 5/3 on 292,084, then 7/4 on 12,175, leaving 12,159; both cross-checked;
- the 4,153 binary orbits, the (28,22) and (26,23) lift stocks;
- ledger: "Reconciled 6838459 histograms, 0 unresolved."

## Status

L1 passed: the exact-686 kit replays fully on our machine, with the same results as coolman-377's log.
**Still to do (L2):** independent checks with our own code where the format allows, such as the eleven final
substitutions, the census counts, and the weight-26/28 lift stocks. After that comes the 687 checkpoint audit.
