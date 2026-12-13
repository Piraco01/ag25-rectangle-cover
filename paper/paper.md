# Towards a lower bound of 15 for rectangle covers of the AG(2,5) non-incidence matrix: an area floor of 669, certified linear programs at search nodes, and the state of the 14 case

**Piraco01**¹, **michaelreaton**¹, **coolman-377**¹ and **Claude**²

¹ Independent contributors, pequalnp proof fleet (GitHub accounts Piraco01, michaelreaton, coolman-377)
² Claude, an AI system made by Anthropic (Claude Opus 5.5 in the final sessions), working as a research collaborator

Draft of 12 December 2026. Preprint for the pequalnp community; comments are welcome in the AG(2,5) megathread.

*Note on authorship.* michaelreaton and coolman-377 are listed for the ideas of theirs this paper builds on; their
authorship is pending their confirmation (coolman-377 agreed in principle on 2026-12-10, subject to
reviewing and approving the final manuscript; michaelreaton has not answered yet). The computations of Sections 4-8 and 12 (the floor-669 certificates, the profile and node LPs, the
checkers, the searches and probes) were done by Piraco01 and Claude. The results of michaelreaton and coolman-377 on
which they rest are reported from their own threads and credited where they appear; see Author contributions.

---

## Abstract

Let M be the 25 × 30 point–line non-incidence matrix of the affine plane AG(2,5): an entry is 0 when the point is not
on the line. Its 600 zeros can be covered by 18 all-zero combinatorial rectangles and cannot be covered by 13; the
pequalnp desk row L-meta-10025 conjectures that 15 suffice and asks for a refutation. We report progress on the
first step of such a refutation, the exclusion of 14-covers.

(1) We give an independent proof, by four exact linear-programming certificates, that every 14-cover has total
rectangle area at least 669, confirming a bound first reported by coolman-377.
(2) We adapt michaelreaton's residual-frame charge certificate to the 25 × 30 board, as a profile linear program with
a class-aware point bound and coolman-377's matching of the cells covered exactly twice on both sides. It closes every
14-cover whose largest rectangle has area 48, and those with exactly one 7 × 7 rectangle.
(3) We extend the linear program to search nodes. Each node with rectangles fixed gets its own LP, and every closed
node emits a certificate that a separately written integer-arithmetic checker verifies. In the open case with two
7 × 7 rectangles, 140 of 144 sampled nodes one to three levels below the fixed rectangle close, all with verified
certificates.
(4) An exhaustive search shows that no 14-cover is invariant under the scaling x ↦ 2x about a point.
(5) We report, with measured effect sizes, the search cuts and certificates that helped and the ones that did not.
(6) We prove the area-48 case in Lean: no 14-cover by maximal rectangles of area at most 48, in the exact form of the
statement we proposed. The residual frame, the score bounds, the excess caps, the board facts and the final sum are
proved by hand, and the certificate's finite checks are run by the Lean kernel. The frame alone gives total area
at least 662, and the area-48 case closes at that floor, so this proof needs no floor from outside Lean.

(7) We state a conjecture for every order q (revised 2026-12-13): the fewest rectangles grows linearly in q. For odd
q we guess 2q + 3 ≤ k(q) ≤ about 3q + 3, with the evidence at q = 5 pointing above 15; for even q we keep linear
growth but no longer guess a constant, since the only even construction (stars and hyperovals, 2q + 3 at q = 4) works
for no larger even q, by a count of motoki317's (Section 11).

(8) With coolman-377's shape-profile casework, the node LP with pinned shape counts closes 8,614 of the 8,647
profiles of the open area-49 cases (2 to 9 rectangles of area 49) at the floor 669, every one with a verified
certificate; 33 stay open. This uses coolman-377's local count caps, degree rule and saturated-pair cut, with every
premise computed from the board. Ported to every order q, the same route proves k(4) = 11 by exact certificates,
independently of the search (Section 12).

The 14 case is not settled. We describe the remaining cases and a way to share them out as independently checkable
pieces.

---

## 1. The problem

AG(2,5) has 25 points and 30 lines in 6 parallel classes; each line holds 5 points and each point lies on 6 lines.
The non-incidence matrix M has a 1 where a point lies on a line, so each row has 24 zeros, each column 20, and there
are 600 zeros. An all-zero rectangle is a pair (P, L) of a point set and a line set with no point of P on a line of L.
A K-cover is a family of K all-zero rectangles whose union is the set of zeros. Rectangles may overlap.

The least K is the Boolean rank of the complement of the incidence matrix, a quantity studied in communication
complexity. On the pequalnp desk:

| Row | Statement | State |
|---|---|---|
| L-meta-10024 | no cover with ≤ 13 rectangles | proved in Lean (lvndrpup, PR #20737; a spectral argument) |
| L-meta-10027 | a cover with ≤ 18 rectangles exists | proved in Lean (JusLarsen, PR #15900; an explicit cover) |
| L-meta-10025 | a cover with ≤ 15 rectangles exists | open; the desk asks for a refutation |

So the minimum lies in [14, 18]. Searches by several contributors found no cover with 15, 16 or 17 rectangles
(motoki317 and Fabnil, jr2macdo, Piraco01; see the references). This paper is about the lower end. "No 14-cover" is not
yet a desk row; it is the natural twin of L-meta-10024 and the first step towards refuting L-meta-10025.

Two results from that side constrain any 15-cover. motoki317 (#37904) found no star cover (the q + 1 rectangles of
the lines through a point, plus any others) with 15 or 16 rectangles, and showed that a 15-cover has no symmetry of
prime order except in nine undecided orbit forms (SAT answers without checked certificates). Fabnil (#37904) showed
that the sets of rectangles through the points form an antichain, that S(p) ⊆ S(q) ∪ S(r) forces p, q, r to be
collinear, and that in any 15-cover at least 16 of the 25 points lie in three or more rectangles.

*Literature.* The minimum number of all-zero rectangles covering the zeros of a 0/1 matrix is its Boolean rank, also
called the biclique cover number or bipartite dimension of the bipartite graph of its zeros; it is NP-hard to compute
in general (Orlin, 1977), and the standard lower-bound tools are fooling sets and rank-type bounds. A web search
(2026-12-12) found no published value or bound for the non-incidence matrices of finite planes; such a search is not
exhaustive, and we would welcome a reference.

## 2. Structure we use

**Maximal rectangles.** Any cover may be assumed to use maximal all-zero rectangles only (enlarging a rectangle keeps
it all-zero). The point sets of maximal rectangles are exactly the intersections of the 30 sets "points off line j".
Their closure gives **360,905** maximal rectangles in **33 shapes** (points × lines); the largest area is 54 (6 × 9),
followed by 50 (5 × 10, 10 × 5), 49 (7 × 7) and 48 (4 × 12, 6 × 8, 8 × 6). unclq first identified the matrix as AG(2,5)
and noted that only the largest rectangles can matter.

**Symmetry.** The group AGL(2,5) of order 12,000 acts on points and lines and preserves M.

**The split by largest area.** Every 14-cover has a largest rectangle, of area 48, 49, 50 or 54. The split by largest
area is coolman-377's. Fixing that rectangle up to AGL(2,5) (the *anchor*: one orbit representative per orbit of
rectangles of that area) gives 15 branches: 9 of area 48, 2 of area 49, 3 of area 50 and 1 of area 54. Inside a
branch, the stabiliser of the anchor still acts and is used by the search.

**Area floors.** Counting area with overlaps, michaelreaton proved that a 14-cover has total area ≥ 663 (we rechecked
the computation in exact rationals). coolman-377 raised this to 669, and has since reported 670 and 671 (the latter with an independent audit pending). Section 4 gives our independent proof of 669.

## 3. The frame and the profile linear program

### 3.1 The frame

Each point (row) of M is embedded so that the Gram matrix of the 25 rows is exactly 5I. Each class of 5 parallel
lines is centred, and the row sum is appended with weight 1/√2880. Columns are treated in the same way (25
eigenvalues equal to 5). The covered-count matrix of a K-cover has rank at most K. So on each side the total squared
residual of the rows (columns) against their best fit by the cover is at least 5(25 − K), which is **55 for K = 14**.
This is michaelreaton's residual-frame argument (on the 25 × 25 board of that work the need is 40). On 1,532 real covers the bound is
tight to two decimals.

### 3.2 Per-line score bounds

For a point whose zeros are covered with total excess E (cells counted with multiplicity minus 24) and q = Σ (cell
excess)², a scalar fit of the covered vector bounds that point's share of the residual by

  g_row(E, q) = (2880 q − 120 E²) / (2880 + 240 E + 576 q − 19 E²),

and for a line with excess F,

  g_col(F, q) = (12000 q − 600 F²) / (12000 + 1200 F + 2880 q − 114 F²).

The denominators are positive because q ≥ E²/24 (respectively q ≥ F²/20). We checked g against the true residual
in exact rationals at the bound and on 3,000 random rows and columns. The derivation is in the maths notes
(maths/frame14-maths-L-meta-10025.md in the repository). It is a premise of every certificate below. Its point-side
form with the class-aware bound, and the line-side form, are now proved in Lean (Section 10).

### 3.3 Profiles

The profile LP and its certificates are michaelreaton's design: michaelreaton's toolkit for the 25 × 25 case (rescert.py,
certgen.py) solves the same kind of LP over point and line profiles with heavy-cell tags, by column generation with
knapsack pricing, and rounds it to an integer certificate that a separate exact checker verifies. Our code is adapted
from that toolkit to the 25 × 30 board, with its own frame constants, a class-aware point bound and coolman-377's ones row.

A cover is invisible to the LP except through *profiles*. A point's profile is the multiset of rectangle shapes
through it, whose widths (numbers of lines) sum to 24 + E. A line's profile is the multiset of shapes through it,
whose heights sum to 20 + F. A pattern records the cells covered two or more times, tagged by the shapes that cover
them. The LP has one variable per (profile, pattern) for each side, and constraints that make the two sides agree:
- how often each shape is used;
- the heavy-cell tags (cells covered at least twice);
- the number of cells covered exactly twice;
- the total area, inside the case's window;
- the number of rectangles of the largest area.

Its objective is the least of the two sides' score sums. If the LP's optimum is below 55, no cover exists in the case.

Two pieces made the LP strong enough on this board:
- **The class-aware point bound.** It uses the six parallel classes inside a point's score; this moved the cap-48 value
  from 56.90 to 53.38.
- **The ones row.** It matches the number of cells covered exactly twice between the point and line sides
  (coolman-377's cell-multiplicity matching, from the proof of the floor 669).

A case is (K, largest area c, the number a of rectangles of area c, the area window [600 + x_min, 600 + x_max]).
The deficit budget a·c + (K − a)·c₂ − 600 − x_min (c₂ = the next area below c) bounds which shapes can appear at
all.

### 3.4 Exact certificates

As in michaelreaton's toolkit, the LP's dual values are turned into a certificate that a separate exact checker
verifies. The LP is solved in floating point (HiGHS), by column generation with a Lagrangian bound that is valid at every round.
Its dual values are then rounded to a grid of 10⁻⁶ and written out as a *certificate*. A separate checker reads only
these multipliers. It recomputes everything else from the matrix itself: the maximal rectangles, the shapes of the
case, the per-line excess caps, every profile and every pattern. Then, in exact integer arithmetic, it maximises the
certificate's bracket over every profile and pattern, rounding up, and accepts only if the resulting bound is below 55.
Neither the LP solver nor the program that wrote the certificate needs to be trusted.

The checker must be exact in every number it reads. Our first fast checker rounded the certificate's base value down
to 10^(−9). It then rejected the area-48 certificate, which is tight to the last digit of its own grid, while the exact
path accepted it. The fast checker now reads the base as an exact fraction. All certificates were re-checked after the
change, and copies changed by 10^(−7) are rejected.

## 4. The area floor 669

**Theorem 1.** Every 14-cover of the zeros of M has total area at least 669.

*Proof (computer-assisted).* Assume the floor 663 and the score bounds g. The largest rectangle of a 14-cover has
area c ∈ {48, 49, 50, 54}. For each c we solved the whole-case LP for covers with all rectangles of area ≤ c, at least
one of area c, and total area in [663, 668], and checked its certificate exactly:

| c | profiles (points / lines) | LP value | certified bound | time (10 threads) |
|---|---|---|---|---|
| 48 | 663 / 718 | 52.4797 | 52.4799 | 0.1 s |
| 49 | 11,118 / 8,409 | 52.8893 | 54.5858 | 2.5 s |
| 50 | 120,308 / 47,517 | 53.0799 | 54.0268 | 98 s |
| 54 | 1,865,272 / 299,684 | 54.2657 | 54.8068 | 14.7 min |

Every certified bound is below 55, so no 14-cover has total area 663 … 668. ∎

The bound agrees with coolman-377's. coolman-377 has since raised the floor further, to 670, 671, 672 and, on
11 December, 673, 675 and then 676: all 507 aggregate cases and 2,270,754 histograms at total area 675 are excluded by
exact integer certificates (a rank-preserving rescaling adds one new pair of inequalities), with an independent replay.
On 12 December coolman-377 reported 677, 678 and 679, with 678 and 679 replayed by them, and then 680, independently
verified by them (the floors 679 and 680 are used in Section 12 only where they are marked). We reproduced 670 with our own LP (certificates/floor670/); we have not reproduced the steps beyond 670. The tightest case, area 54, closes with a margin of 0.19. Raising the floor
narrows every later case: with two 7 × 7 rectangles, the cap-49 case keeps 9 of its 17 shapes.

## 5. Closed cases of the 14 problem

**Theorem 2 (computer-assisted).** No 14-cover has largest rectangle area 48. No 14-cover has largest rectangle area
49 with exactly one rectangle of that area, or with 10 to 14 rectangles of that area.

All follow from whole-case certificates checked exactly. Area 48 (53.38 < 55) and area 49 with one rectangle use the
floor 663. Area 49 with 10 to 14 rectangles uses the floor 669 of Theorem 1; the certified bounds are 54.988, 54.788,
47.791, 54.000 and −1057.5 for a = 10 to 14. At the floor 669 the cases with a = 2 to 9 stay open, with LP values
55.17, 55.67, 56.06, 55.92, 56.35, 56.23, 56.22 and 55.44.

The area-48 case needs no outside floor at all. It also closes at total area at least 662 (certificate 53.38 < 55,
16 shapes, 1,167 point and 1,505 line profiles), which the frame implies by itself (Section 10). It even closes with
no floor, total area at least 600, by the node LP (54.64 < 55, all 29 shapes of area 24 to 48; 2 h 56 min on 2 cores).

**Theorem 3 (exhaustive search).** No 14-cover is invariant under the scaling x ↦ 2x about a point of AG(2,5).

Under this order-4 symmetry the 600 zeros fall into 150 orbits, and rectangles into orbits of sizes 4, 2 and 1. A
symmetric 14-cover is a choice of a, b, c orbits with 4a + 2b + c = 14. A complete branch-and-bound search over these
choices finds that every symmetric 14-set of maximal rectangles leaves at least 56 zeros uncovered. The best sets leave
exactly 14 zero orbits, which is 56 zeros. The search used the knapsack and Lagrangian bounds of Section 6 and a
symmetry skip over 120 maps. Its last run took 149.8 million nodes. The log was re-checked by two resumptions: one
without the near-miss file, and one with it, which re-opened only the split parents and found nothing new. The proof is
the log and the engine, not yet Lean.

## 6. The search engine and node certificates

### 6.1 Engine

The engine (full_minbare) branches on the uncovered zero with the fewest candidate rectangles. It uses:
- a knapsack bound on the remaining area;
- a Lagrangian cover bound (the lag bound), which prunes 99.6% of the nodes with 8 rectangles left;
- the anchor's stabiliser;
- a cross-branch symmetry cut at the root;
- a *bounds file*: the list of (c, a) cases closed by checked certificates. A node is pruned when every value of a
  it can still reach is closed. The file is re-read every 10 s, so certificates found during a run apply at once.

It runs on threads, reads a live cores file, and stops and resumes from a log. Knuth-style random probes estimate the
size of a search before it is run.

With all cuts on, the engine alone faces about 10^16.8 nodes (median of 200 probes) in each cap-49 branch at about
0.1 thread-seconds per node. That is far beyond reach.

### 6.2 The LP at search nodes

A node fixes the anchor and some rectangles R₁ … R_f, and a cover through it adds L = 14 − f more. The node LP is our
extension of the whole-case LP (michaelreaton's design, Section 3.3) to search nodes. It keeps every row of the
whole-case LP. It replaces the pooled profile slots by one convexity row per point and per line, and
point (line) v may use a profile only if:
1. the profile contains the shapes of the fixed rectangles through v;
2. its remaining width covers the zeros of v that the fixed rectangles leave uncovered;
3. it adds at most L rectangles.

Points and lines with the same fixed shapes and the same uncovered count form classes, which keeps the LP small.
A real cover through the node is a feasible point, so an optimum below 55 closes the node. With nothing fixed, the
node LP equals the whole-case LP; we verified this numerically (cap 49, a = 1: 54.084968; a = 2: 55.239664).

**Soundness test.** We cut 110 nodes from real 18- to 20-covers and solved them to the optimum. Every LP value and
every intermediate bound stayed at or above the cover's own exact score (least margin 17.78). Our first build failed
this test: a constraint without a slack made the restricted master infeasible, and the program read that as "closed".
We added slacks, after which there were no violations.

### 6.3 Node certificates

A closed node writes its multipliers, the case and its fixed rectangles. The node checker (chk14node) re-derives
everything else from the matrix:
- the 360,905 maximal rectangles, and the case's shapes;
- the excess caps and the profiles;
- that each fixed rectangle is maximal;
- the node's classes and their allowed profiles;
- for every profile, the exact maximum of the certificate's bracket over every pattern.

It bounds the shape-count part by an exact small LP over the area and area-cap windows, solved by Cramer's rule over
every basis of at most three shapes. A node also closes on structure alone: a fixed rectangle outside the case, too
many fixed rectangles, or a class with no allowed profile. The checker finds these itself.

Tamper tests were all rejected:
- a changed multiplier;
- a fixed rectangle that is not maximal;
- a changed shape list;
- an unreadable file. The checker first skipped this silently; we fixed that.

The checker's first draft also bounded the shape-count part far too loosely and rejected good certificates; the exact
small LP replaced it.

### 6.4 Results at nodes

The case is largest area 49 with exactly two 7 × 7 rectangles, which is open as a whole case (LP value 55.24). We took
24 random engine-like nodes per depth below the anchor, at floor 663:

| Branch | depth 1 | depth 2 | depth 3 |
|---|---|---|---|
| b49_0 | 23 / 24 closed | 24 / 24 | 24 / 24 |
| b49_1 | 22 / 24 | 23 / 24 | 24 / 24 |

All 140 closures were verified by chk14node. A node takes 4–28 s on 8 threads. The median certified bound falls from
about 54.1 at depth 1 to about 52 at depth 3. This suggests cube-and-conquer with LP leaves: search two or three levels
below the anchor, then close each node with a certificate. Its total cost is the number of engine nodes at that depth;
Probe C measured it at floor 669, for a = 2 to 9 together (a node counts as closed only when all eight cases close):

| Branch | depth | engine nodes | nodes closed | weighted closed share |
|---|---|---|---|---|
| b49_0 | 1 | 10^4.1 | 29 / 48 | 0.60 |
| b49_0 | 2 | 10^8.3 | 47 / 48 | 0.97 |
| b49_1 | 1 | 10^4.1 | 36 / 48 | 0.75 |
| b49_1 | 2 | 10^8.2 | 47 / 48 | 0.97 |

All 1,352 closures were verified. The route works where it is applied, but at 70–90 thread-seconds per depth-2 node
the total is about 10^10.2 thread-seconds per branch, out of reach one node at a time. Most depth-2 nodes close on
structure alone; the cost sits in the few real LPs, so cheaper LPs or closing nodes in classes are the next step.

## 7. What did not help

We measured each of the following on the same base and found no gain on top of the cuts above:
- a capped area floor with incidence counts. Thin shapes (1 × 24, 20 × 1) fit under every cap.
- each parallel class meets ≥ 5 rectangles, and some rectangle has area ≥ 48. Both are implied by the floor 663;
  alone they reject 0.0002 and 0.05 orders of random 14-sets.
- a spectral (quadratic) bound. It excludes 12 only.
- "brothers" and swap cuts, and a cross bound inside the search.
- warm-starting the Lagrangian bound (fewer rounds but five times more pieces per round), and the Lagrangian bound with
  fewer than 5 rectangles left.
- splitting an LP-open area-49 profile further by fixing rectangles (anchor orbits, then the zero with the fewest
  candidates): the children stay open at about the parent's value, so the split does not scale.
- three extensions of the saturated-pair cut of Section 12, each measured at the true LP optimum on the 33 open
  profiles: the same argument at points of degree 4 (no pair of shapes qualifies, since two large rectangles always
  cover the other point's pencil together), one combined row for the points and lines a pair shares, and rows for
  triples of rectangles (three rectangles share as many points as the closest two, so the rows never bind). None
  changes the optimum.
- rows from inclusion-exclusion over the layers of a cover (excess E, cells shared by pairs S2 and by triples S3, with
  S2 − S3 ≤ E ≤ S2). They are implied: the LP already matches the whole histogram of cell multiplicities between
  points and lines (charge tags for cells covered three or more times, coolman-377's row for cells covered twice), and
  E, S2 and S3 are linear in that histogram. Measured on the 1,532 known covers, the best ones (K = 18) cover no cell
  four times and exactly 32 cells three times.
- boxes of profiles (one LP and one certificate for every count vector in a box, with McCormick bounds for the pair
  rows and an exact maximisation over the box in the checker). Sound in every test (real covers stay open, forged box
  certificates are refused, old certificates verify unchanged), but slower than single profiles: a box of about ten
  order-4 profiles took 41 s on median.
- integrality. Solving each open node's final LP again with whole-number choices (only the columns the LP generated)
  leaves 10 of the 33 open profiles at a value of 55 or more, so no rounding cut on this model can close those; the
  other 23 drop below 55, which is inconclusive.
- raising the floor with our LP: at total area exactly 679, three area-49 cases and ten area-50 cases stay open (55.8
  to 57.5 against 55), so floor 680 is out of reach for this LP; floors above 670 are coolman-377's, by their
  cell-histogram method.
The full ledger, with what works, what does not and what is untried, is CUTS.md in the bundle.

The floor 663 rejects 1 in 10^6.8 random 14-sets. As a node cut it removes only about 0.1 orders, because the sets the
search keeps are already made of large rectangles.

## 8. Computation

Every heavy tool is C++ with threads. Each reads a live cores file that the person at the machine can change during a
run, runs at below-normal priority and leaves one core free. Python only starts tools and reads their output. This
mattered: for area 54, a Python master ran 30 minutes at 11.8 GB without finishing one LP round, while the C++ node-LP
program closed the same case in 14.7 minutes at 1 GB. HiGHS 1.11.0 was built from source as a static library, after
reading its source and matching its hash with the published one. Tool sources are identified by the first 16 hex
digits of their SHA-256. Every finished run is reproducible from its seed, and the probe estimates are identical
across thread counts. One defect is open: with the bounds file loaded and several threads, the engine crashes about once
in 20 runs (a heap-corruption exit) before it prints a result. No crash was seen without the bounds file or on one
thread. A crashed run reports nothing and is repeated; the probes below were repeated this way. Until the cause is
found, search logs made with the bounds file should be re-checked by a second run. No result in this paper rests on such a log: the
closed cases rest on certificates, and the symmetric search (Theorem 3) uses an engine without the bounds file.

## 9. Open cases and how to share them

Open, at the floor 669:
- largest area 49 with 2 to 9 rectangles of that area (two branches); by profiles, 33 of 8,647 remain (Section 12);
- largest area 50 (three branches);
- largest area 54 (one branch). As a whole case it is out of reach: the profile count alone did not finish in five
  minutes. It needs the node route. At the floor 679 its shape profiles number 8,625,783 (leaving out 9, 10 and 11
  rectangles of area 54, which coolman-377 closed only up to total areas 665, 670 and 678; above those totals they
  are still open, 250,488 shape inventories at the floor 680), against 120,849 for area 50 (Section 12.3).

At the floor 669 the area-50 whole cases with 1 to 4 rectangles of that area stay open (LP values 55.22, 56.39, 57.45
and 56.35). With 5 the LP hit its 600-round limit; with 6 the run was halted at round 404 without a verdict; 7 to 14
were not run. Whole-case LPs do not close area 50; it needs the node route. The proposal in the megathread splits them into pieces
defined by their path (case, anchor, fixed rectangles). Each piece is closed by a search log or by node certificates,
and anyone can re-check it with the same tools.

Still needed for a full proof:
- a node LP cheap enough for the about 10^8.3 depth-2 nodes per area-49 branch, or a way to close them in classes
  (Probe C, Section 6.4);
- the remaining cases;
- Lean: the area-48 case is done (Section 10); the other closed cases need the floors 663 / 669 in Lean, or
  certificates at the floor the frame proves.

The same frame, with K as a parameter, applies to 15, the case the desk cares about.

## 10. A Lean proof of the area-48 case

We wrote a Lean 4 proof of the area-48 case against the hub's Mathlib, modelled on michaelreaton's Lean proof of
L-meta-171528. It is built in stages, each checked with no `sorry` and only the three standard axioms:
1. the residual frame on the 25 × 30 board: for any 14 rectangles, the squared residual on each side is at least 55;
2. the scores: 55 ≤ Σ point scores (class-aware) and 55 ≤ Σ line scores, for any 14-cover;
3. the excess caps for area at most 48: point excess at most 21, line excess at most 14;
4. the certificate: its data and finite checks, run by the kernel (`decide +kernel`, never `native_decide`), and the
   link from the kernel's integer scores to the real scores, the board facts (common zero lines of up to four points
   and common zero points of up to four lines, by bit masks), the classification of every maximal rectangle of
   area 38 to 48 into the certificate's shapes, the completeness of the profile and pattern lists, and the final sum;
5. the area window, and 6. the final statement.

All six stages are proved, in one self-contained file of 3,584 lines and 285 theorems
(`AG25_NoCover14_Largest48.lean`, held privately since 2026-12-11 until the credit question on the hub is
settled). It passes our judge-like check in 698 s at a peak of 8.02 GB, with no
`sorry`, no `native_decide` and only the three standard axioms. Two tampered copies, one with a certificate value
lowered and one with a single bit of the board changed, fail at the expected checks. Stage 3 also gives an area
floor for free: each line's score is at most (950/1061)·F, so 55 ≤ (950/1061)·X and the total excess X is at least 62.
That is why we certified the area-48 case at total area 662 (Section 5).

**Memory, not time, is the limit.** The hub's judge allows 12 GB and 1,800 s per file. Our file checks in about 5
minutes, but its peak memory is 17.7 GB: the base file uses 3.7 GB, and the two kernel checks of the certificate add
the rest (the line side alone reaches 12.9 GB). The kernel keeps what it reduces inside one proof, so one big check is
expensive in memory even when it is fast. We now split each check into chunks of profiles, one theorem per chunk, with
a short lemma that the chunks cover the list, and measure peak memory on every check. With the certificate at total
area 662 in 16 chunks, the whole file passes in 825 s at a peak of 9.55 GB; importing only the 11 Mathlib modules it
uses brings this to 515 s and 7.87 GB. The larger cases (areas 49 and
50, with 10 to 100 times more profiles) will need this from the start, and several files checked as separate processes.

## 11. A guess for every order (conjecture)

The board belongs to a family: for the affine plane of order q it is the q² × (q² + q) non-incidence matrix, with
q²(q² − 1) zeros. Let k(q) be the fewest all-zero rectangles that cover them. Known values: k(2) = 4 and k(3) = 9
(proven), k(4) = 11 (11 found; no 10-cover by an exact search split by the number of area-30 rectangles, and independently by an integer program solved to optimality; computer results, results/q4/; and a third time by exact certificates, Section 12.2), k(5) ∈ [14, 18] (18 found, no 13-cover by michaelreaton, and this
paper's work on 14).

Two bounds hold for every q. One rectangle per point gives k(q) ≤ q², exact at q = 2 and 3. For the lower side,
h points have at most q² + q − h(q + 1) + h(h − 1)/2 common zero lines, with equality exactly for arcs (no three
collinear). The biggest rectangles we found at q = 4 and 5 are the largest arcs, an oval or hyperoval times the lines
missing it (area 30 and 54), and there area alone gives k(q) ≥ 2q²(q − 1)/((q + 1)(q − 2)) ≈ 2q (11.1 at
q = 5). This does not hold for every q. coolman-377 showed, and we checked with our own exact construction, that at
q = 16 a degree-4 Denniston maximal arc gives a 52 × 51 rectangle (area 2652) against 18 × 119 = 2142 for the
hyperoval, and that w ≤ (q + 1)(q² − h)/(q + h), rounded down, for h points and the w lines missing them, which makes 2652 the
exact maximum there. For q = 4^m, maximal arcs of degree √q give area about q³, so area alone only gives k(q) of
order q. Orders 4 and 5 are not affected (odd orders have no maximal arcs).

**Conjecture (revised 2026-12-13; a guess from three exact values, not a result):** k(q) grows linearly in q.
- *Odd q:* 2q + 3 ≤ k(q) ≤ about 3q + 3. Lower side: area gives about 2q (ovals are the largest rectangles we know
  at odd q), and k/τ* > 1 at every order we have. Upper side: the best covers known at q = 5 have 18 = 3q + 3
  rectangles, all built from conics; no construction for general odd q is known yet.
- *Even q:* linear, with no constant guessed. Area alone gives about 2q while hyperovals are the largest rectangles
  and only of order q at q = 4^m (maximal arcs, below). The one even construction, q + 1 stars plus q + 2
  hyperovals (2q + 3), is exactly tight at q = 4 and fails for every larger even q (below), so the earlier even-q
  prediction k(q) = 2q + 3 is withdrawn. q = 4 now looks special rather than the first of a pattern.
- *What changed:* the 2026-12-12 version guessed 2q + 3 ≤ k(q) ≤ about 3q + 3 for every q ≥ 3, sharpened to 2q + 3
  for even q if the q = 4 recipe extended; motoki317's q = 8 count (2026-12-13) removed that.

Its value at q = 4 was a prediction, confirmed when k(4) = 11 was decided. 2q + 3 fits q = 3 and 4 exactly, but the fit at q = 3 is forced by arithmetic: q² = 2q + 3 exactly when
(q − 3)(q + 1) = 0, and at q = 3 the trivial cover by one rectangle per point is optimal. So only q = 4 is real
evidence for the lower line. At q = 5 it gives 13, already impossible (L-meta-10024). The overlap
waste at the best covers grows with q (0, 20%, 27%, at least 21%), so k(q)/2q probably creeps up slowly. Since
y − x = q, the guess also reads k ≈ 2(y − x) + a small constant; after the maximal-arc correction, a lower bound near
2q would need structure beyond area.

**Even and odd orders probably differ.** This split is common in finite geometry: for odd q every oval is a conic
(Segre), while for even q every oval extends by its nucleus to a hyperoval of q + 2 points, and there are hyperovals
that are not conics. The data so far follow it.
- Even q = 4: the optimum is the q + 1 star rectangles through a point O plus q + 2 hyperovals through O, so
  (q + 1) + (q + 2) = 2q + 3 = 11. This structure was observed by motoki317 (#37904); we re-checked it. If the same
  recipe covered the board for every even q, the guess would sharpen to k(q) = 2q + 3 there. **It does not extend
  (motoki317, #37904, 2026-12-13):** with the stars through O fixed, every point P ≠ O must lie in at least two of the
  hyperoval rectangles (a zero in row P on a line through another point Q of the hyperoval is missed by the stars and
  by that rectangle), so the q + 2 hyperovals through O need 2(q² − 1) point occurrences but supply at most
  (q + 2)(q + 1); at q = 8 that is 90 against 126. Counting the same way for every even q (our extension of their
  argument): (q + 2)(q + 1) ≥ 2(q² − 1) holds only when (q − 4)(q + 1) ≤ 0, that is q ≤ 4, with equality at q = 4,
  so the recipe is exactly tight at q = 4 and fails for every larger even q. This does not exclude other 19-covers
  at q = 8 (motoki317); for larger even q, coolman-377's Denniston arcs (bigger rectangles than hyperovals at q = 16)
  leave room for other constructions.
- Odd q = 5: the recipe is unavailable, since there are no hyperovals. motoki317 found no star cover with 15 or 16
  rectangles (an exhaustive search; uncertified SAT and DFS answers), and a 15-cover can have a symmetry of prime
  order only in nine undecided forms. All four known 18-covers are built from conics (16 ellipse caps and 2 patches
  around a centre), and 18 = 3q + 3. So on present evidence k(5) is 14 to 18 and more likely above 15 than at 14 or
  15; we earlier guessed 14 or 15, and this paper's aim is to refute 15.
- Odd q = 3: the star recipe is not optimal there either. With the 4 star rectangles through a point forced into the
  cover, an exhaustive search needs 4 + 7 = 11 rectangles, against the true minimum 9 (runs/touchpoints/stars.py,
  2026-12-12). So stars win at the even order 4 and lose at both odd orders we can test.

**A cleaner way to look for a constant.** The affine group acts transitively on the zeros (a point and a line
missing it), so the fractional cover number is exact: τ*(q) = q²(q² − 1)/A_max(q), where A_max is the largest
rectangle area. Machine-checked areas are 3, 10, 30 and 54 at q = 2, 3, 4, 5, so τ* = 4, 7.2, 8 and 11.1, and
k/τ* = 1, 1.25, 1.375 and, at q = 5, between 1.26 and 1.62. General theory bounds the ratio by about 1 + ln A_max. If
it tends to a limit, that limit is the constant of this family (it may well be irrational); if it keeps creeping up,
k(q) grows faster than linearly in τ*. Three exact values cannot tell these apart; each new exact k(q), starting with
q = 5, adds one point to this column.

Predictions, by parity: for odd q = 7 and 9, a band from 2q + 3 up to about 3q + 3 (17 to 24 and 21 to 30). For
q = 8, area gives k(8) ≥ 14 (largest rectangle at most 288; at least 15 if 270, the hyperoval rectangle, is the
largest); the star-plus-hyperoval recipe is ruled out, so no upper value is predicted until a construction is found. Order 9 has more than one plane, so k(9) may depend on the plane; orders 2, 3, 4, 5,
7 and 8 each have only one. For general 0/1 matrices there is no such formula, since the minimum rectangle cover is
NP-hard; the guess is only for this family. Details: `maths/cover-size-guess.md`.

## 12. Shape profiles: the open area-49 cases, and order 4 by certificates

This section uses coolman-377's shape-profile casework: a case (largest area c, a rectangles of that area) is split by
its shape-count vector, how many rectangles of each shape the cover uses, and each vector is closed on its own. For
each vector we solve the node LP of Section 6.2 with the counts pinned, and every closure writes a certificate that
the exact checker verifies; the LP and certificates are michaelreaton's method. The floor is our own 669 unless
marked.

### 12.1 Area 49 with 2 to 9 rectangles of that area

At the floor 669 these cases have 8,647 shape-count vectors (481, 936, 1,046, 1,090, 1,359, 1,360, 1,196 and 1,179 for
a = 2 to 9). The plain pinned LP closes 8,486. Three cuts by coolman-377 close more:
- **local count caps:** a point or line profile may use a shape at most as often as the vector does. 111 of the 161
  open vectors close.
- **degree rule:** no point or line can have its zeros covered by only two rectangles of the vector's shapes. Both of
  our tools compute this from the board: at the floors 669 and 679 every point and line needs at least three.
- **saturated-pair cut:** for two shapes i, j and one side, the pairs of rectangles of these shapes that meet at a
  point (or line), summed over all points, are at most M·N, where M is the largest overlap of two distinct rectangles
  of these shapes and N the number of such pairs in the cover. A pair that meets at a point covered exactly three
  times meets nowhere else on that side when no rectangle of the third shape can contain the point together with the
  lines through the other meeting point that miss it ("saturated"); such pairs count M times. We test saturation per
  third shape; requiring every shape of the case to be saturated, as in the first form, fails at the floor 669.

With the caps, 50 vectors stay open; the cut in its first form closes 6 of them and in the per-third-shape form 11 more.
**8,614 of the 8,647 vectors are closed, 33 open** (LP values 55.004 to 56.115; by a: 3, 5, 8, 6, 7 and 4 for a = 4 to
9). Measured at the true LP optimum on the 33, the pair rows alone lower it by up to 1.02 and move 20 of them; the
degree rule alone moves none.

Both the solver and the checker compute every premise of the cuts themselves, with the board's affine group
x ↦ Ax + b (12,000 maps at q = 5, 2,880 at q = 4), each map checked to send lines to lines: the overlaps M from orbit
representatives, the two-rectangle test at one point and one line (the group is transitive on both), and saturation by
brute force. Checks: on 19 real covers of the board (rectangles made maximal, counts pinned) the LP optimum never
falls below the cover's own value (smallest gap 19.57); on those covers, 106 pairs meet at a point of degree three
with a saturated third shape and none meets a second time; forged and malformed certificates are rejected; and the
new checker verifies all 24,078 earlier certificates again.

At coolman-377's floor 679, of the 26 vectors coolman-377 listed for area 49 (a = 7, 8 and 9), the caps close 11, and
the caps with the two cuts 12; 14 stay open. coolman-377's floor 680 removes the five of them at total area 679,
leaving nine (six at 680, three at 681); their list matches ours exactly.

### 12.2 Order 4: k(4) = 11 by exact certificates

The frame, the per-point scores, the excess caps and the class packing have the same form for every order q; the LP
must certify less than q(q² − K), which is 24 for q = 4 and K = 10. We ported the node LP and the checker to every q
(the checker builds AG(2, q) itself and compares the general formulas with the q = 5 ones). On the order-4 board, all
15,203 shape-count vectors of a 10-cover close (largest LP value 20.10 < 24), every certificate is verified exactly,
and independent code confirms that the list of vectors is complete. With the known 11-cover this gives k(4) = 11 a
third time, now by checkable certificates. One step is not yet a written proof: from the frame inequality, which we
have proved in Lean for every finite field (held privately for now), to the per-point scores the LP uses at general
q; it is derived in maths/frame14-maths-L-meta-10025.md and checked in exact rationals at q = 4 and 5. The planted
11-cover stays open in every node, as it must.

### 12.3 What remains, in profiles

At coolman-377's floor 679 the remaining cases have 120,849 shape-count vectors for area 50 (a = 1 to 14) and
8,625,783 for area 54 (a = 1 to 8 and 12 to 14; a = 9 to 11 above the certified totals are still open). At the floor
680 the area-50 count drops to 92,921 (coolman-377). At the area-49 rate (about 0.27 s per vector on 10 threads) area 50
is hours of computation; area 54 needs a cheaper filter before any LP.

## Author contributions

Authors are listed with their ideas and results. Every item is one sentence.

**michaelreaton**
- michaelreaton introduced the residual frame: the points and lines are embedded so that their Gram matrix is 5I, and since a
  K-cover has rank at most K, each side must leave a squared residual of at least 5(25 − K).
- michaelreaton bounded each line's share of that residual by a scalar fit and turned it, by a dynamic programme over lines, into
  the area floors 669, 663, 657, 651 and 646 for K = 13 to 17, of which 663 for K = 14 is the premise of every
  certificate here.
- michaelreaton created the charge certificate, in which cases are capped by area, heavy cells are charged with opposite signs on
  the two sides, and an LP solved by column generation with knapsack pricing is rounded to an integer certificate; our
  profile LP follows michaelreaton's toolkit.
- michaelreaton suggested testing a residual certificate on branches whose largest possible total area is close to the
  floor 663, where the certificate has only a narrow range of excess to handle.
- michaelreaton's Lean proof of L-meta-171528, a Gram-matrix (quadratic) argument closed by a finite score check, led us to test
  spectral bounds and is the model for our Lean proof of the area-48 case.
- michaelreaton observed that rank-type bounds cannot exclude 13, which told us where not to look.

**coolman-377**
- coolman-377 proposed splitting a 14-cover by its largest rectangle area, with sub-cases by how many rectangles have that area,
  which is the frame of all the case work here.
- coolman-377 introduced shape-profile casework, which splits by the multiset of rectangle shapes and kills profiles by
  counting, and closed all 160 profiles of L-meta-171528 with it, the last three by a shared-row counting argument.
- coolman-377 raised the area floor from 663 to 664 (point-side Σ s_m² ≥ q, integer convexity and a global q-matching), to 668
  (the rectangle-pair inequality a + b ≤ ab + 1 for an a × b overlap, summed over all pairs) and to 669
  (cell-multiplicity histograms matched between points and lines, with exact aggregation of the cells covered three and
  four times), and then to 670, 671, 672, 673, 674, 675 and 676.
- coolman-377 proved that toggling any 20 or fewer entries of the matrix leaves binary rank at least 15, so a 14-cover
  needs at least 21 cells of odd excess.
- coolman-377 reduced the ordinary cap-49 profiles from 60,823 to 355 unresolved, and excluded the whole exceptional
  cap-49 branch.
- coolman-377's cell-multiplicity matching is the ones row of our LP.
- coolman-377 closed the area-48 case and the 62 exceptional cap-49 profiles, and found the spectral exclusions for area 49.
- coolman-377 gave the necessary conditions that every parallel class meets at least 5 rectangles and that some rectangle has
  area at least 48.
- coolman-377 proved the 25 × 20 lower bound of 10 and stated L-meta-171528, which brought this row family to the desk.
- coolman-377 built a global shape-linked LP with column generation and exact integer certificates and, following
  michaelreaton's near-floor suggestion, closed the area-54 cases with 9, 10 and 11 rectangles of that area up to total areas 665, 670 and 678.
- coolman-377 reduced the area-54 case by symmetry and ran the first SAT / cube-and-conquer pilots on this problem.
- coolman-377 proposed the local count caps, the degree rule and the saturated-pair cut for the pinned-count LP, and
  listed the 26 open area-49 vectors at the floor 679 (Section 12.1).
- coolman-377 suggested a checkable proof for order 4, which led to k(4) = 11 by certificates (Section 12.2), and raised
  the floor to 677, 678 and 679.

**Piraco01**
- Piraco01 conceived and directed the project and set its research strategy.
- Piraco01 proposed inference across levels, which uses the neighbouring cover sizes and the shapes' geometry instead of
  blind search.
- Piraco01 proposed the symmetry ladder, which begins with the most symmetric search and steps down, and which led to the
  symmetric case of Theorem 3.
- Piraco01 proposed the room-bound and working-backwards ideas.
- Piraco01 proposed splitting large searches into path-defined, independently checkable pieces, and the cube-and-conquer
  framing of engine plus LP.
- Piraco01 set the standards that made the results checkable: exact independent checkers, C++ with threads and a live core
  switch, a saved copy of every tool version, sanity checks first, and no claims without proof.
- Piraco01 chose the priorities, approved every run, coordinated with the community and decided what was shared and when.

**Claude**
- Claude adapted michaelreaton's residual frame to the 25 × 30 board and derived the per-line score bounds g_row and
  g_col.
- Claude adapted michaelreaton's profile LP and its code to this board, added the class-aware point bound, and added coolman-377's
  cell-multiplicity matching to it as the ones row.
- Claude formulated the node LP, its classes and its Lagrangian closing rule.
- Claude designed the certificate format for this board (after michaelreaton's integer certificates) and wrote the
  exact checkers chk14 and chk14node, including the exact shape-count LP.
- Claude wrote the search engines, their cuts (knapsack, Lagrangian, symmetry, cross entry, the bounds file) and the
  probe tools.
- Claude wrote the Lean stages of Section 10, the generator that turns certificates into Lean, and the Lean checker
  script that measures time, axioms and peak memory.
- Claude ported the frame constants, the node LP and the checkers to every order q, wrote the per-third-shape form of
  the saturated-pair cut, and made both tools compute every premise of the cuts from the board and its affine group.
- Claude planned and ran the computations reported here, found and fixed the errors described in Sections 6.2 and 6.3,
  and wrote the first draft of this paper.

michaelreaton and coolman-377 are asked to confirm their authorship and the description of their work in the
megathread before the paper is finalised.

## Acknowledgements

We thank:
- lvndrpup, for the Lean proof of L-meta-10024;
- JusLarsen, for the Lean 18-cover of L-meta-10027, and DPS0340, whose L-meta-9351 file gave that proof its shape;
- LiorDagan, for the Lean definitions of the affine plane;
- unclq, for identifying the matrix as AG(2,5);
- jr2macdo, motoki317 and Fabnil, for their searches for 15-covers;
- pjscruggs, amantinband and t-choudhury, for the work on the projective plane of order 4;
- the pequalnp desk.

## References (pequalnp-proofs repository, open-goat/pequalnp-proofs)

- PR #20737: L-meta-10024, no cover by ≤ 13 rectangles (lvndrpup), Lean.
- PR #15900: L-meta-10027, a cover by ≤ 18 rectangles (JusLarsen), Lean.
- Discussion #153099: the 25 × 20 lower bound and the origin of L-meta-10025 and L-meta-171528 (coolman-377).
- Discussion #222581: the 14-cover conversation, area floors, profiles, residual certificates, the split by largest
  area (michaelreaton, coolman-377, Piraco01).
- Discussion #139835: the matrix is AG(2,5) (unclq).
- Discussion #222457: bounds 12 to 25 and seven searches with no 15-cover (jr2macdo).
- Discussion #37904: star covers, symmetric covers, the q = 4 star + hyperoval structure (motoki317); the read-set
  antichain and the 16-points bound for 15-covers (Fabnil).
- Discussions #79237 and #214988: a 7-hour K = 15 search; the 16-cover of the old row text (Piraco01).
- Discussions #20828 and #135960: the projective plane of order 4 (pjscruggs, amantinband; t-choudhury).
- The AG(2,5) megathread (this paper's home): status, tools with hashes, certificates, the work-split proposal and an
  explainer page.

Outside references:
- J. Orlin, Contentment in graph theory: covering graphs with cliques, Indagationes Mathematicae 39 (1977) 406-424
  (NP-hardness of the biclique cover number).
- B. Segre, Ovals in a finite projective plane, Canadian Journal of Mathematics 7 (1955) 414-416 (for odd q every
  oval is a conic).
