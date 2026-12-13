# symv2: what is claimed and why each reduction is sound (2026-12-12, Piraco01 with Claude)

Authors and roles: the idea of searching covers invariant under one affine map, on this problem, is motoki317's
(#37904, kissat with orbit splits). The weighted bound below is our own use of the LP / charge-certificate idea
(michaelreaton) on orbits. The pipeline (symv2, symcheck, symrun, leanchk, lratrenum) is by Piraco01 with Claude.
Lean's LRAT checker (`Std.Tactic.BVDecide.LRAT.check`, with `check_sound`) is by Henrik Böving / Lean FRO;
lrat-check.c is by Marijn Heule; CaDiCaL is by Armin Biere and others.

## The question
Board: the q^2 x (q^2 + q) non-incidence matrix of AG(2, q); its zeros are the pairs (point, line) with the point not on
the line. g: (x, y) -> (a x + b y + e, c x + d y + f), a collineation of order r. A set C of g-orbits of maximal all-zero
rectangles is *admissible* if its rectangles cover every zero and
- split mode (`SYMSPLIT=s:n,...`): at most n_s orbits of size s, sizes not listed are not used; or
- budget mode (`SYMSPLIT=K=k`): the total number of rectangles (sum of orbit sizes) is at most k.

A g-invariant cover with at most k rectangles exists iff an admissible C exists in budget mode (an invariant cover is
a union of g-orbits; replace one rectangle R of each orbit by a maximal M containing R: the orbit of M covers the orbit
of R and is no larger). In split mode the same holds per split.

## R1: strict dominance (whole board)
A is dominated by B if cov(A) is a subset of cov(B) and B is no more expensive (same size in split mode; size(B) <=
size(A) in budget mode), with cov(A) != cov(B) or size(B) < size(A). Replace every dominated orbit in C by a
non-dominated orbit above it (the relation is a strict partial order, so maximal elements exist above any element):
coverage does not drop and the cost constraints still hold (in budget mode the per-size caps are only consequences of the
budget). So an admissible C exists iff one exists inside the kept (non-dominated) set. Equal coverage and equal cost:
both are kept, so the kept set is invariant under every symmetry below.

## R2: case split by the normalizer
N = all collineations h of AG(2, q) (affine maps, and at q = 4 also the Frobenius map) with h g h^-1 a power of g. Then h
maps g-orbits to g-orbits of the same size and admissible sets to admissible sets, and keeps the kept set (coverage
inclusion and sizes are preserved). Classes = N-orbits of kept orbits, ordered by (coverage count descending, size
ascending, smallest orbit id ascending); rep(i) = smallest id in class i. Case i: C contains rep(i) and no orbit of a
class before i. For any admissible C: let i be the first class it meets, O in C of class i, h in N with h(O) = rep(i);
h(C) is admissible and in case i. So "no case has an admissible C" implies "no admissible C".

## R3: dominance inside a case
U = zeros not covered by rep(i). Allowed = kept orbits of classes >= i, other than rep(i), that fit (size within the
remaining caps / budget) and meet U. A is replaceable by B (both allowed) if cov(A) & U is a subset of cov(B) & U and B is no
more expensive; ties (equal on U and equal cost) are broken by smaller orbit id. Replacing every non-maximal A by a
maximal B above it keeps C in case i (B is allowed, rep(i) stays), keeps the cost, and still covers U (rep(i) covers the
rest). So case i has an admissible C iff it has one inside the kept list.

## R4: the weighted bound (exact, integer)
Weights y >= 0 (integers) on the zero orbits in U. Any admissible C in case i covers each zero orbit of U at least once, so
sum_U y <= sum over O in C \ {rep(i)} of y(cov(O) & U) <= max over counts c_s (c_s <= remaining cap of size s, sum s c_s
<= remaining budget) of sum_s (sum of the c_s largest values y(cov(O) & U) among kept orbits of size s). If this max is
smaller than sum_U y, case i is closed. symcheck recomputes the max by an exact dynamic program over (size, budget).

## Node tree (symv2 v1d): splitting an open case further
Each case is the root node "r" (fixed set F = {rep(i)}). A node that the bound does not close, with more than
SYMLEAF (default 2500) kept orbits and depth below SYMDEPTH (default 4), branches on a zero orbit z of U (the one with
fewest kept candidates): cand = the kept orbits covering z, in kept-list order; child j ("path.j") fixes cand[j] and
bans cand[0..j-1]; its allowed set is the node's kept list minus cand[0..j], then filtered as usual (fits the caps /
budget after fixing cand[j], meets the new U). Sound: an admissible set of the node (by R3 inside its kept list) covers
z with some kept orbit; take the first in list order, cand[j]: the set lies in child j. Each node then runs R4 on all
allowed orbits ("kept ALL"), else R3 + R4 on the kept list, else becomes a CNF leaf (variables = its kept list, the
same encoding as below, with all of F fixed). symcheck re-derives each node's allowed set from its parent's kept list
and branching line, checks R3/R4/CNF per node, requires every child of a BRANCH, and rejects unreachable nodes.

Test hooks (never used for a claimed result; both tools print when one is on): SYMTEST_NOBOUND (no node closed by R4),
SYMTEST_NOGREEDY (greedy covers not used), SYMUNIVERSE=file (only orbits containing a listed maximal rectangle; the
file must be closed under N, which mkuni.py ensures; symcheck reads the same file).

## Open cases: CNF + LRAT
Variables 1..m = the kept list. One clause per zero orbit of U (the kept orbits covering it). Split mode: Sinz
sequential counter "at most n'_s" per size; budget mode: weighted sequential counter "sum of sizes <= remaining budget"
(S(i, j) = "the first i + 1 sizes sum to >= j"). Any admissible C gives a satisfying assignment (the counters set to their
intended meaning), so an UNSAT CNF closes the case. symcheck rebuilds each CNF from the kept list and compares it byte for
byte. CaDiCaL writes a text LRAT proof; lratrenum makes the ids consecutive (untrusted); the proof is accepted only if
both lrat-check (C) and leanchk (Lean's proved-sound checker, compiled) print VERIFIED.

## Answers
- SAT: a cover (from the greedy completion or from a SAT model) checked by checksym.py (own board code: all-zero,
  covers every zero, count, invariant under g). Needs no proof.
- UNSAT: symcheck CLAIMS CHECKED (R1-R4 and every CNF) + every open case UNSAT with both LRAT checkers VERIFIED.
- Otherwise UNDECIDED.
