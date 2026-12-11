# The residual frame for every affine plane AG(2, q), in Lean

`AffineFrame_GeneralQ.lean` (sha16 4df1cdf656cd535b; 598 lines, 37 theorems; Mathlib only) proves `affine_frame`:
for **every finite field F** with q elements and **every real matrix M** on the points × lines of AG(2, F), the
difference X = M − Z from the non-incidence matrix Z satisfies

* **point side:** Σ_p [ Σ_l X² − (1/q) Σ_d (Σ_c X(p,(d,c)))² + (Σ_l X)² / (q (q² − 1)²) ] ≥ q (q² − rank M);
* **line side:** Σ_l [ Σ_p X² − (Σ_p X)² / q² + (Σ_p X)² / ((q + 1) q² (q − 1)²) ] ≥ q (q² − rank M);
* **plain sum of squares:** Σ_{p,l} X² ≥ q (q² − rank M).

Points are `F × F`; lines are `Option F × F` (`(some m, c)`: y = m x + c; `(none, c)`: x = c), so the parallel class
is the first coordinate. A cover of the zeros by K all-zero rectangles has a multiplicity matrix of rank ≤ K, so the
bounds give the overlap every K-cover must have, for every q. At q = 5, K = 14 they are the 55 of our area-48 proof.
The third bound is tight (all but one singular value of Z equal √q).

**Why it holds.** Point side: centring each row inside each parallel class and adding the row total with weight
1/(q (q² − 1)²) makes the q² rows of Z orthogonal, each of squared norm q. Line side: centring each column and adding
the column total with weight 1/((q + 1) q² (q − 1)²) gives the Gram matrix q I − (same class) + 1/(q + 1), whose
largest eigenvalue is q, with squared norms adding up to q³. A rank-K matrix lies in a K-dimensional subspace after
either embedding, and a family with frame bound q loses at most q per dimension (Eckart–Young type argument).

It generalises stage 1 of `../AG25_Frame.lean` (q = 5 only, checked by `decide` on the 25 × 30 table); here the
incidence facts are proved for every field: two distinct points share the line of exactly one class, every line has
q points, and lines of different classes meet in one point. The embeddings follow michaelreaton's Lean proof of
L-meta-171528.

## Checks (2026-12-11)

`python -I check_lean.py lean/ours/affine-frame/AffineFrame_GeneralQ.lean`: **PASS**, 25 s, peak 3.43 GB (mostly
`import Mathlib`), 0 errors, 0 warnings, 37 theorems, only the three standard axioms, no `sorry`, no `native_decide`.

Tampered copies, each must fail:

| copy | change | result |
|---|---|---|
| A | point weight 1/(q (q² − 1)) instead of 1/(q (q² − 1)²) | 3 errors: `wP_nonneg`, `gramP` (the Gram identity), `point_frame` |
| B | curves y = m x² + c in place of lines | 1 error at the `Z_eq` bridge (syntactic only, so B2 below) |
| B2 | vertical lines replaced by horizontal ones (every bridge still valid) | 5 errors, all in the incidence facts: `count_dir`, `line_card`, `line_meet` |
| C | point bound raised by 1/1000 | fails at the final inequality of `point_frame` (and so `affine_frame`) |

**Not sent to the hub** (Piraco01, 2026-12-11: "dont send to hub please").

## Authors block (2026-12-11)

An `Authors and roles` comment block was added after the import (rule: `../../LEAN-METHOD.md` §0); re-checked:
**PASS**, 27 s, peak 3.43 GB, 0 errors, 0 warnings (sha16 4df1cdf656cd535b).
