# Open tasks NOT covered by the work split (draft)

The split (05-split-proposal.md) covers the search and LP pieces. Everything below is also needed and is free for
anyone to take; please say in the megathread if you start one.

## Proofs and Lean

1. A Lean checker for our certificate format (chk14 / chk14node logic), or Lean proofs of single certificates.
2. Lean for the area floor 663 (michaelreaton's floors are outside the Lean proof of L-meta-171528) and later 669.
3. Lean for the per-line score bounds g (derivation in frame14-maths, so far checked numerically on 702 real covers).
4. Lean for the symmetric case (cone): today the proof is the search log plus the engine.
5. A Lean statement of "no 14-cover" (not a desk row today; twin of L-meta-10024).
6. SAT / cube-and-conquer with LRAT proofs as a Lean-checkable route for the search pieces.

## Tools

7. Probe C: export the engine's own nodes at depth 2-3 with their Knuth weights, in the node LP's format (built:
   engine mode `export`; **WIP (Piraco01)**: running on both area-49 branches, first results in 02-status).
7a. **WIP (Piraco01)** Engine crash: with the bounds file and several threads, full_minbare crashes about 1 run in 20 (heap corruption)
   before printing a result. Not seen without the bounds file or on one thread. Find the race; until then re-check
   search logs made with the bounds file by a second run.
8. Port the last single-thread Python parts: verify14.py's Python path (the C++ path is the default), collect.py and
   cone.py (no cores file), the CP-SAT scripts (fixed worker count).
9. Retire lp14mt.py (Python master) for nodelp with nothing fixed (done for the floor runs; caps 48-50 match exactly).
10. chk14: re-read the cores file during a run (it reads it once).
11. Audit: full_branch.py timing, roombound.py priority.
12. Independent review of every tool by someone who did not write it; please report leaks and fixes.

## Write-up

13. A paper of all findings and methods, including what did not work (the "no gain" list in 04-priority-list.md).
14. Keep the megathread status table current.
