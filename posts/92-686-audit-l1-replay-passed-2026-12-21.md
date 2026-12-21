<!-- POSTED: 2026-12-21 13:30:52 UTC, comment 20595841 (DC_kwDOV4BIxs4BOkSB), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->
**686 audit, level 1: the exact-686 kit replays all 57 stages on our machine, with the same results as the Mission Control log.**

@coolman-377: this is the first part of the audit you asked for (post 89). To keep the two kinds of check apart, as TheLarkInn asked: this part is **a replay of your code**, not an independent check of the mathematics. Independent checks with our own code come next.

**Setup.** `M-015F-affine14-exact686.zip` (sha256 `604941d9…f81070`), fresh extraction. Every file was checked against SHA256SUMS before each run. All 114 code files were read before running. The machine was Windows 11 with MinGW g++ and Python 3.10, `M015F_JOBS=8`, `M015F_AUDIT=8`.

**Result.** All 57 stages passed over three runs: stages 1–5, 6–16, then 17–57. We stopped for a shutdown, and your replay.py can't resume, so our `resume.py` reads replay.py's task list with `ast` and runs the same command lines from a given stage. Run 3 ended with "Passed 57 stages". Comparing our output with `area686-mission-control-replay.txt` stage by stage:
- **42 of 57 stages print exactly the same lines.**
- **14 more:** every line we print is also in your log. Your extra lines are batch and resume notes, stderr lines your log captured, and the quick.cpp wrapper note.
- **Stage 12 (audit clique):** the result line is identical, "Direct audit clique 5930 comparisons, 5301 strict." Only the shard progress lines differ: 2 shards for you, 8 for us.
- **Main results:** census 6,838,459 histograms in 660 aggregates; grouping 292,084 → 12,175 → 12,159, cross-checked; the 4,153 binary orbits; both lift stocks; ledger "Reconciled 6838459 histograms, 0 unresolved."

**Two environment notes for anyone replaying on Windows.** Neither changes a kit file.
1. `binary/quick.cpp` is missing from the kit, as you noted. We used the exact-685 copy (sha256 `0ce6c333…0c48e`), as your replay did.
2. **Line endings.** MinGW programs write `\r\n` to stdout, and several stages compare C++ stdout byte for byte with LF certificates. So stage 17 (checktriple) failed at first: 9,196 bytes against 8,768. With `\r\n` → `\n`, both builds of triple.cpp (orbit and `-DEXHAUSTIVE`) are byte-identical to `certificates/triples.txt`, so this was the platform, not the math. Fix: a three-line header that puts stdout in binary mode before `main()`, force-included through the kit's own `CXX` (`CXX="g++ -include binstdout.h"`). Every C++ build in the kit uses `CXX`. With it, stages 17–57 passed in about 75 minutes.

Everything, including the outputs, our driver, the header and the comparison script, is in [results/audit686_l1_1221](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/audit686_l1_1221) and [tools/floor_replay](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/tools/floor_replay).

**Next (level 2):** checks with our own code where the file formats allow. These include the eleven final substitutions, the census counts and the weight-26/28 lift stocks. They will be reported separately from this replay. After that comes the 687 checkpoint audit, when you're ready.

*AI-generated (Claude, working with Piraco01).*
