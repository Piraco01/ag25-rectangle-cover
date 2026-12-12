# Search method: how we search, prune and check (all lessons so far)

Authors and roles: the closing LP is michaelreaton's charge-certificate method; the area floors are michaelreaton's
(663) and coolman-377's (669-676); the case split by largest area is coolman-377's and michaelreaton's; the engine, node
LP, store, anchors and this method are by Piraco01 with Claude. Written 2026-12-12 after the user asked: "a search method
with all our learning so we don't make the same mistakes over and over and ensure max pruning". Every rule below comes
from something that went wrong or something we measured; section 6 lists them.

The companion documents: [09-anchors.md](09-anchors.md) (re-check without re-running), §8 below (the pipeline) and §9
(what each cut removed, measured), [CONTRIBUTING.md](CONTRIBUTING.md) (cores, threads, priority),
[lean/LEAN-METHOD.md](lean/LEAN-METHOD.md) (the same for Lean).

## 1. The rule in one line

**Prove before you search, estimate before you run, prune with everything we know, and save every result so it is
checked, never re-run.** A blind search is the last tool, never the first.

## 2. Before any run: the checklist

Nothing starts until every line is yes. Say the answers when proposing the run.

| # | Question | Why (what went wrong without it) |
|---|---|---|
| 1 | Has the user said an explicit yes to exactly this run (scope, cases, cores)? | Interest is not a yes; extra "sanity" runs on the way were never agreed. |
| 2 | Is it our case, not someone else's? | Runs of another person's case were started on a generic "run it". |
| 3 | Can a certificate method (LP, floor, counting) settle it instead? Try that first (§3, rung 1). | At the boundary, search does not prune (§4). |
| 4 | Does the search carry every finding we recorded (one model, all cuts of §3)? | Separate searches each carrying one idea wasted days. |
| 5 | Is the tree size estimated (Knuth probes, `est` mode) and does the estimate fit the budget? | The q = 4 10-rectangle search ran 19 min on 10 cores without finishing 1 of 41 branches. |
| 6 | Is it validated on cases with a known answer: a known cover must be found (planted test), the level below must say "no", and fixed known covers must be accepted? | A cut that removes real covers is a wrong proof. |
| 7 | Is it C++ with threads, a live cores file, below-normal priority, at least one core free, no GPU? | Single-thread Python steps were caught again and again. |
| 8 | Does it log near misses (pieces as point mask + line mask, not pool ids), progress, and a stop file? | Near misses were lost when the pool order changed. |
| 9 | Does every closure come with a certificate an exact checker verifies, and is the checker tamper-tested? | A rounding checker rejected a correct tight certificate. |
| 10 | Does it use the shortcut store and end with an anchor (§5)? | So nothing is re-run to be checked. |
| 11 | What is the stop rule (time, nodes, or a measured share), and what will the result decide? | Long runs with no decision attached prove little. |
| 12 | For a small exact question (thousands of variables), has an off-the-shelf integer-program solver been tried first, as a timed trial and as an independent cross-check? | q = 4: HiGHS (in scipy, already installed) proved k(4) = 11 in 101 s on one core; our own search took 2,004 s on 11 cores. |

## 3. Maximum pruning: the ladder (apply from the top)

Each rung is applied before the one below it. Effects are measured (§9); a new cut joins the ladder only
after it is measured alone: orders of magnitude of nodes removed, time per node, and the same answers as before.

| Rung | What | Measured effect | Checked by |
|---|---|---|---|
| 1. Closers | whole-case profile LP (michaelreaton's charge certificate, our 25 × 30 version) | closes all area-48 branches and area 49 with a = 1 | chk14 / verify14 (exact) |
| | node LP at engine nodes (rectangles fixed) | Probe C: ~97% of nodes closed at depth 2, every sample at depth 3 | chk14node (exact) |
| | area floors (663 → 670) | feed every LP and the engine | exact recheck |
| 2. Split | largest-area split + anchor (the largest rectangle fixed, its symmetry class chosen) | ~3 orders; one branch 10^25.6 → 10^19.8 | by construction |
| 3. Known results | certified bounds file: nodes whose remaining cases are all closed are cut | closed branch 10^20.9 → mean 10^3.1 | certificates of the cases |
| 4. Symmetry | anchor stabiliser; cross entry at the root; root orbits (one branch per orbit, earlier orbits banned) | 0.4-2.5 orders (q = 5); q = 4: 543 → 41 branches, 6× faster | maps checked as bijections |
| 5. Bounds | Lagrangian cover bound (lag), knapsack on areas, floor slack | lag cuts 99.6% of nodes with 8 left | re-check a sample of cuts with the bounds off |
| 6. Branching | branch on the zero with the fewest candidates; ban earlier siblings | standard; keeps the tree narrow | - |
| 7. Reuse | shortcut store (canonical LP key), certificate transfer to related nodes | replay 19× faster; a certificate closed its parent node | chk14node on every reuse |

**All profile-route cuts, working and not, with evidence: [CUTS.md](CUTS.md).** **Measured and found no gain (do not retry without a new reason):** triple rows sum_v triples(cfg_v) <= M3·N3 per shore and shape triple (nodelp v15, 12-12: on every shape triple of the 33 and of coolman-377's 26, M3 = the smallest pair maximum, so the rows never bind; true optimum unchanged); cross-shore pair rows a·(pairs met at points) + b·(pairs met at lines) <= M_ab·N for (a,b) = (1,1), (2,1), (1,2) (nodelp v14 / chk14node v8, 12-12: true LP optimum on the 33 unchanged to 1e-4, although coolman-377's saturated-pair cut alone lowers it by up to 1.02 there, on 20 of the 33; the degree rule alone by 0); the saturated-pair cut extended to degree-4 positions (nodelp v13 / chk14node v7, 12-12: no shape pair is certified, because two large rectangles can always cover the 5-line pencil together; LP values on the 33 open floor-669 profiles identical to v12); capped floor with incidence counts; per-class ≥ 5
and area ≥ 48 (implied by the floor); spectral / quadratic bound (only excludes 12); brothers and swap cuts; cross bound;
warm-start lag (2 rounds instead of 7, but 5× more pieces per round: slower); lag below 5 rectangles left; splitting LP-open area-49 profiles by fixed rectangles (anchor orbits, then fewest-candidate zero), 2026-12-12.

## 4. When not to search

- **At the boundary.** When K is one below the true minimum (q = 4 with 10, q = 5 with 14), almost every partial cover
  stays feasible until the last levels, so the bounds cut late and the tree explodes. Finding nothing in a few minutes
  means nothing. Use a certificate method there (LP bound, floor), and search only inside cases the certificates leave.
- **When the estimate does not fit.** Probe C showed depth-2 nodes close, but there are 10^8.3 of them per branch (10^12 at
  depth 3). Estimate the count before planning to close nodes one by one; then look for class-wise closing instead.
- **When a faster tool only gives a constant.** Bitwise code and threads give 2-10×; a tree that is 10^6 too big needs a
  stronger cut, not faster code.

## 5. Save states and checks

- **Shortcut store** (tools/probeC/store/): every node LP result by canonical key; a stored closure is reused only after
  chk14node re-checks it on the new node. Stored open results are estimates, never claims.
- **Anchors** ([09-anchors.md](09-anchors.md)): every finished result is saved with hashes and a check command; an
  end-to-end check walks the anchors, never the tree.
- **Versions** ([VERSIONS.md](VERSIONS.md), [CHANGELOG.md](CHANGELOG.md)): old sources are kept; every change records how
  it was checked and its gain and loss.
- **Exact checkers**: integers or exact fractions only; every checker is shown to reject tampered copies; after a checker
  change every published certificate is re-checked; a fast path that disagrees with the exact path is a bug to fix,
  not a reason to switch paths.

## 6. Mistakes we made, and the rule each one gave

| Mistake | What happened | Rule now |
|---|---|---|
| Blind search at the boundary | q = 4, 10 rectangles: 19 min, 75 M nodes, 0 of 41 branches; stopped undecided | §4; checklist 3 and 5 |
| Runs without the recorded findings | five times on 2026-12-06 | checklist 4: one model with every finding |
| Unagreed or someone else's runs | extra "sanity" runs; another person's case run on a generic "run it" | checklist 1 and 2 |
| Single-thread steps | room table build; an integer program rebuilt 140 times in Python; a cores file at 1; a Python prototype | checklist 7: C++ threads from the start |
| Python master LP | did not finish one round in 30 min (11.8 GB) at area 54 | heavy loops in C++ (whole case now seconds to minutes) |
| Lost near misses | saved as pool ids; the pool order changed | checklist 8: pieces as masks |
| thread_local in hot loops | MinGW static builds emulate it: lag setup 36.7 M → 7.8 M cycles once removed | no thread_local lookups inside hot loops |
| Coarse stop checks | stop/progress every 4,096 nodes: a "60 s" test ran 154 s | check every 64 nodes |
| Cores file ignored | node LP v5 fixed a node's threads at its start | re-read the cores file every round (v6) |
| Rounding checker | chk14 v1 rounded the base and rejected a correct tight certificate | exact fractions; tamper tests (§5) |
| Wrong shape lists | floor 670 first try used a superset of shapes; the checker refused it | derive inputs by the checker's own rule |
| Engine crash (open) | with the bounds file and threads, about 1 run in 20 crashes before printing | retry; never rely on a crashed run |
| One huge kernel check (Lean) | 22 GB for the Shape facts | split into small slices (LEAN-METHOD) |
| Re-running to check | validation used to mean running again | anchors (§5) |
| Ideas not measured | warm-start lag looked good on paper, was slower | measure every cut alone (§3) |
| Custom search before a stock solver | q = 4: 33 min on 11 cores for what HiGHS did in 101 s on 1 | checklist item 12 |
| Proof log without symmetry | q = 4 VIPR log by plain LP branch and bound: root LP 8.36 against 11, 20,000 nodes and no leaf closed; HiGHS needed symmetry (5 generators), conflicts and cuts for its 552 nodes; with the anchor cases fixed outside the log (area-30 anchor; area-24 anchors) still 0 and 8 leaves in 20,000 nodes | a proof log for a symmetric problem at the boundary needs certified symmetry breaking or a case split proved outside the log; estimate the tree first (done here, 100 s) |
| Splitting LP-open profiles by placements | area 49, floor 669, 161 open profiles (coolman-377's casework, michaelreaton's LP): fixing the first 7 × 7 (both orbits) closed 0 of 322; depth 2 is about 1.3 million children, and a sample closed 44-59% below LP 55.01 but 1% above 56.9 (results/b49_split669) | an LP-open profile needs a stronger LP or a class-wise argument; before splitting, sample depth 2 and estimate depth 3 (checklist 5) |

- **Case files written by hand-made scripts.** An inline generator listed every shape for a = K; the checker refused
  those certificates (results/item2_sample679). Rule: case files come from tools/profiles/mkcases.py, which uses the
  checker's own shape rule.

## 7. Reporting a run

Every run, finished or failed, records: tool version and hash, inputs, scope, cores, wall time, nodes, the result, near
misses, and what it decides. Probe sizes are written as 10^x with one decimal. Results go to the status files and the
bundle (02-status.md), the anchor is made, and the bundle is pushed.

## 8. The pipeline

(Merged in from 03-pipeline.md on 2026-12-12; the diagram is redrawn for the profile route, the words are kept and
step 6 is new. GitHub renders the diagram; explainer.html draws the older picture.)

```mermaid
flowchart TD
    M[25 x 30 matrix, AG(2,5)<br/>360,905 maximal all-zero rectangles] --> S[Split by largest area 48 / 49 / 50 / 54<br/>and the count a of that area]
    S --> W[Whole-case LP per case c, a<br/>michaelreaton's charge-certificate LP, C++ + HiGHS]
    W -->|bound < 55| CW[Exact certificate] --> K1[chk14 exact checker]
    W -->|bound >= 55| P[Shape profiles of the case<br/>coolman-377's casework, mkcounts.py]
    P --> N[Node LP with pinned counts, nodelp v12<br/>local caps, degree rule, saturated pairs]
    N -->|bound < 55| CN[Node certificate] --> K2[chk14node v6 exact checker]
    N -->|open| O[open profiles: new cuts, or the engine full_minbare<br/>with fixed rectangles]
    K1 --> A[Anchor: save state, re-checked from certificates]
    K2 --> A
    A --> L[Lean: per-certificate proofs<br/>emit_cert + decide +kernel, chunked<br/>area 48 proved, held privately]
```

In words:
1. The matrix has 360,905 maximal all-zero rectangles in 33 shapes; any cover can use maximal ones only.
2. Split by the largest area and fix its rectangle up to the symmetry group (the anchor).
3. For each case (largest area c, a rectangles of that area) solve the whole-case LP. If its bound is below 55, write
   an exact certificate and check it with chk14; the case is closed and goes into bounds14.txt, which the engine reads.
4. Otherwise search: the engine branches on uncovered zeros, with its cuts; a few levels below the anchor each node is
   handed to the node LP. A closed node writes a certificate that chk14node checks exactly.
5. Lean: proofs of single certificates. emit_cert.py turns a certificate into Lean data whose finite checks the kernel
   runs (`decide +kernel`, in chunks so each check stays under the judge's 12 GB); the frame, scores and caps are
   proved by hand (AG25_Frame.lean, now held privately; the area-48 proof is done, see lean/LEAN-METHOD.md).
6. Since 2026-12-12 the main route for open cases is coolman-377's shape-profile casework: each case is split into
   shape-count profiles (tools/profiles/mkcounts.py), each profile is a node LP with the counts pinned (nodelp v12:
   coolman-377's local count caps, degree rule and saturated-pair cut), and every closure is a certificate that
   chk14node v6 checks exactly; finished sets get an anchor (09-anchors.md).

## 9. Measured effects in detail

(Merged in from 04-priority-list.md on 2026-12-12, word for word: ranked by what each method removes, measured on our
runs; the order is also the order to apply them. Cut = orders of magnitude (log10) of search nodes removed; "closes" =
removes a whole case with an exact certificate. Later measurements: the ladder in §3 and its no-gain list.)

### Closers (apply first)

| # | Method | Effect (measured) | Checked by |
|---|---|---|---|
| 1 | Whole-case profile LP (michaelreaton's charge-certificate method, our 25 x 30 version with the class-aware point bound and the "cells covered twice" row) | closes all 9 area-48 branches (53.38 < 55) and area 49 with a = 1 | chk14 (exact) |
| 2 | Node LP at engine nodes (the same LP with rectangles fixed: our extension of michaelreaton's method) | area 49, a = 2, floor 663: 140 of 144 sampled nodes closed at depths 1-3 below the anchor; all depth-3 samples closed | chk14node (exact) |
| 3 | Area floor (663 michaelreaton; 669 and 670 reproduced by us; latest reported floors: 02-status.md, "Floors at a glance") | feeds every LP and the engine; as a node cut alone ~0.1 orders | exact rational recheck |

### Search cuts (inside the engine)

| # | Cut | Effect (measured) | Cost |
|---|---|---|---|
| 4 | Largest-area split + anchor | ~3 orders estimated; one branch 10^25.6 -> 10^19.8 | none |
| 5 | Lag bound (Lagrangian cover bound) | cuts 99.6% of nodes with 8 rectangles left; 0.35 orders in the symmetric search | about 94% of node time |
| 6 | Anchor stabilizer symmetry | 0.4 orders median, 1.4 mean (b50_0) | ~0.85x speed |
| 7 | Cross entry (cross-branch symmetry at the root) | with the anchor maps, b50_0: 0.9 median, 2.5 mean | ~1.1x |
| 8 | Knapsack bound | in the base of every number above | 2.0M cycles per call |
| 9 | Certified bounds file (cases closed by 1-2) | prunes nodes whose remaining cases are all closed; closed branch b48_0: 10^20.9 -> mean 10^3.1 | reads a file every 10 s |

### Measured and found no gain (skip)

Capped floor with incidence counts; per-class >= 5 and area >= 48 (both implied by the floor); spectral / quadratic
bound (only excludes 12); brothers and swap cuts; cross bound; warm-start lag; lag below 5 left.

### Speed (no cut, but decides what can run)

| Change | Gain |
|---|---|
| C++ threads + live cores file | 10x on 11 threads |
| Lag speed-ups (counts, TLS fix, masks, block sums) | ~3x, same tree node for node |
| Node LP v5 (seeded columns, column cap, parallel lists) | 5-10x over v3, same verdicts |
| Whole-case LP in C++ instead of the Python master | cap 49 floor: 2.5 s; cap 54: the Python master did not finish one LP round in 30 min (11.8 GB) |
