# Benchmarks: are the tools getting faster? (Piraco01 with Claude; started 2026-12-13)

One fixed suite per tool, same files and same conditions every time, so every "faster" claim points at the same
numbers. A new tool version is benchmarked once before it replaces the old one; the row goes into the table here
and in `bench/RESULTS.tsv` (the raw rows), in the same commit as its CHANGELOG entry.

## Conditions (all sets)

- 4 worker threads, BelowNormal priority, one run per set, on this PC (12 logical cores).
- Inputs are the frozen files in `bench/nodes/` (never edited; a new set gets a new id).
- The other programs using cores at the time are recorded with each row (from runs/CORES.md). A row taken while
  the machine was busy is marked; compare busy rows only with busy rows.
- Identity: every set with a reference must give the v18 reference results exactly (status and LP value of every
  node, certificate block of every node; `bench/ref_v18/`). A faster tool that changes a result is a FAIL, not a gain.

## nodelp (node LP): `python -I bench/bench_nodelp.py EXE LABEL`

| Set | File | Nodes | What it stresses |
|---|---|---|---|
| N1 | open33.nodes | 33 | area 49, our 33 open profiles (floor 669): small setup, hard LPs |
| N2 | coolman26.nodes | 26 | area 49, coolman-377's 26 profiles (floor 679): tiny setup |
| N3 | c50_a13.nodes | 378 | area 50 a = 13 (floor 679): many nodes |
| N4 | c50_a14.nodes | 15 | area 50 a = 14 (floor 679): setup-heavy |
| N5 | a54_a2.nodes | 65 | area 54 a = 2 (floor 670): the setup wall; capped at 900 s, no reference |
| S | realcover/r00..r19 (not r18) | 76 | soundness: every real cover must stay open (0 violations) |

Headline numbers per set: **setup seconds**, **node seconds** (wall minus setup), **nodes per core-second**, peak
memory. Setup and node time are reported apart because the two improve for different reasons.

### Results so far

Measured before the suite existed, under its conditions (4 threads, BelowNormal; the engine was using 4 other cores):

| Version | Set | Wall | Setup | Node time | Nodes per core-second | Identity |
|---|---|---|---|---|---|---|
| v18 | N3 | 583.8 s | 523.4 s | 60 s | 0.16 | reference |
| v19 | N3 | 491.0 s | 4.5 s | 486 s | 0.19 | PASS (378/378, certificates identical) |
| v18 | N4 | 627.8 s | 625.2 s | 3 s | 0.006 | reference |
| v19 | N4 | 106.8 s | 6.6 s | 100 s | 0.035 | PASS (15/15, certificates identical) |
| v18t (v18 + timers) | N5 | stopped at 900 s, 2 threads | not finished | none | 0 | none |
| v19 | N5 | stopped at 900 s, 2 threads | 170.6 s (8.0 GB peak) | 730 s, 0 nodes done | 0 | none |
| v19 | S | | | | | PASS (76 open, 0 violations; 4 threads, normal priority) |

**What these say.** v19 made setup almost free (523 s to 4.5 s, 625 s to 6.6 s), but on N3 most of that work moved
into the node phase (60 s to 486 s): v19 computes each score entry when a node first needs it, and the 378 nodes of
N3 need most of them. So the real cost is the score function itself (an exact min-sum-of-squares search, with one
shared memo behind a lock), not when it runs. The next speed target is that function, and the lock around its memo.
N4 needs only a few entries, so it gains 5.9x. On N5, v19 finishes the setup that v18 could not (170.6 s), but no node finished in the
remaining 730 s: the same score function, now paid inside the nodes. Peak memory fell only from 8.67 to 8.0 GB (the
compact profiles saved less than the 2-3 GB estimated: the profile lists are not the only large part).

N1, N2 and S still need a run under the suite's conditions; the first full suite row is for v19.

## Symmetric engine (symv2): run by the engine session through the guard, tag test

| Set | What | Headline numbers |
|---|---|---|
| E1 | controls q3K8, q3K9, q3B8, q4B10, q4K11 (SYMLEAF = 20) | verdicts equal to the known answers (must) |
| E2 | ctl18, first 6,000 nodes, 4 threads, capped with the stop options | nodes per core-second, page faults per node, peak memory; verdicts equal to v1f, keyed by case + path |

### Results (rows in bench/RESULTS-engine.tsv, guard run ids there)

| Build | E1 controls | E2 nodes per core-second | Faults per node | Peak memory (WS / private) | Wall | Verdicts vs v1f |
|---|---|---|---|---|---|---|
| v1f | 5/5 correct | 34.1 | 1,836 | 178 / 216 MB | 46.5 s | reference |
| v1f-m | 5/5 correct | 57.7 | 10.5 | 139 / 161 MB | 34.3 s | 86 common nodes, 0 differences |

Caveat: at 4 threads v1f spreads over cases 0-3 (its scheduling fault) while v1f-m finishes case 0 first, so the two
E2 runs process mostly different nodes; nodes per core-second compares different work. The same-node check is the
1-thread comparison: 3,000 / 6,000 / 60,000 nodes, all verdicts identical (engine report, 2026-12-13).

Earlier numbers (not under E2's conditions): ctl18 first 3,000 nodes, 1 thread: v1e 17 nodes per core-second, v1f
46; 6,000 nodes, 2 threads: v1f2 48 (engine memory audit, 2026-12-13). The engine's rows go into
`bench/RESULTS-engine.tsv`, sent to the main session with the guard run ids.
