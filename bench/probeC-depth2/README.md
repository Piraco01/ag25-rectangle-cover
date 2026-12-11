# Probe C depth-2 benchmark (Piraco01 and Claude, 2026-12-11)

Asked for by coolman-377 (#222671, discussioncomment-20321350): a small reproducible set of depth-two nodes, both
quickly closed nodes and expensive tail cases, with the commands to reproduce them, for work on cheaper exact
prefilters and on reusing verified dual certificates between related nodes.

## What it is

14 nodes from Probe C (largest area 49, branches b49_0 and b49_1, two levels below the anchor, total area ≥ 669; see
`../../certificates/probeC/` and 02-status.md), 7 per branch, picked by their Probe C cost:

- 2 that close with no LP round (the node's fixed rectangles already make it infeasible),
- 2 mid-range (about 8 s),
- 2 of the slowest that close (123-175 s; all a = 9),
- 1 of the slowest that stays open.

At depth 2, about 70% of Probe C's 768 node LPs close with no round, and the 90th percentile is 33-38 s; the cost is in
the tail, almost all at a = 8 and 9 (35-90 rounds, 60k-100k columns).

| file | what |
|---|---|
| `b49_0_bench.nodes` (sha16 bf3a6c1983add403), `b49_1_bench.nodes` (sha16 07608336f82a94bf) | input: `CASE` lines (K, cap, c2, xmin, a range, shapes) and `NODE` lines (id, number of fixed rectangles, then point mask / line mask per fixed rectangle: 25-bit and 30-bit) |
| `b49_0_expected.jsonl`, `b49_1_expected.jsonl` | Probe C's result for each node (status, value, rounds, columns, seconds) |
| `rerun/` | the rerun below: result lines, solver trace, certificates (`*.certs`) and the checker's report |
| `timing.md` | the table below |

## Commands

Tools (sources in `../../tools/search/frame14/`; build lines in `../../08-tools.md`): `nodelp.cpp` v6 (exe sha16
f6ad7da4a5cf81d1; C++ and HiGHS 1.11, multithreaded; LP design is michaelreaton's charge certificate, our code) and
`chk14node.cpp` (exact integer checker, written separately from the solver).

```
echo 10 > cores                                   # threads; the file is re-read while running
nodelp solve b49_0_bench.nodes cores out0.jsonl 300   # one JSON line per node; summary on stderr
chk14node out0.jsonl.certs cores                  # exact check of every closed node's certificate
```

(the same for b49_1). One node per worker; with fewer nodes than threads the spare threads price inside a node.

## Rerun, 2026-12-11 (10 threads; Probe C itself used 5 threads shared by 48 nodes)

Every node gives the same status, value and number of rounds as in Probe C (the solver is deterministic for a fixed
node file), and the exact checker verifies all 12 closures (0 not verified). Wall time per branch: 81 s (b49_0) and
52 s (b49_1); checking: about 1 s each.

| branch | node | status Probe C / rerun | value Probe C / rerun | rounds | seconds Probe C / rerun | certificate verified (rerun) |
|---|---|---|---|---|---|---|
| b49_0 | c0_a2 | closed / closed | -inf / -inf | 0 / 0 | 0.0 / 0.0 | yes |
| b49_0 | c3_a2 | closed / closed | -inf / -inf | 0 / 0 | 0.0 / 0.0 | yes |
| b49_0 | c30_a6 | closed / closed | 52.1890 / 52.1890 | 28 / 28 | 8.2 / 4.2 | yes |
| b49_0 | c36_a5 | closed / closed | 52.5484 / 52.5484 | 18 / 18 | 8.2 / 5.3 | yes |
| b49_0 | c6_a9 | closed / closed | 52.2168 / 52.2168 | 58 / 58 | 174.8 / 80.8 | yes |
| b49_0 | c3_a9 | closed / closed | 49.2569 / 49.2569 | 43 / 43 | 155.4 / 73.6 | yes |
| b49_0 | c5_a9 | open / open | 55.2612 / 55.2612 | 49 / 49 | 147.1 / 71.4 | - |
| b49_1 | c0_a2 | closed / closed | -inf / -inf | 0 / 0 | 0.0 / 0.0 | yes |
| b49_1 | c2_a2 | closed / closed | -inf / -inf | 0 / 0 | 0.0 / 0.0 | yes |
| b49_1 | c45_a9 | closed / closed | 48.2834 / 48.2834 | 16 / 16 | 8.0 / 4.0 | yes |
| b49_1 | c33_a6 | closed / closed | 52.5406 / 52.5406 | 21 / 21 | 8.3 / 3.1 | yes |
| b49_1 | c14_a9 | closed / closed | 46.6385 / 46.6385 | 57 / 57 | 136.4 / 49.6 | yes |
| b49_1 | c17_a9 | closed / closed | 51.0166 / 51.0166 | 37 / 37 | 123.3 / 51.7 | yes |
| b49_1 | c29_a5 | open / open | 55.1414 / 55.1414 | 14 / 14 | 11.7 / 6.5 | - |
