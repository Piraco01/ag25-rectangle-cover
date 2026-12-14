<!-- DRAFT 2026-12-14, not posted. Reply in TheLarkInn's thread in #222671 (answering discussioncomment-20394597). Needs Piraco01's yes. -->

@TheLarkInn, thanks for the full answer to coolman-377. With every full-board and maximality hypothesis kept, the floors apply directly. As offered, here are the **general-q statements** (statements only, Mathlib only; the proofs stay in our private repository for the attribution reasons given above).

**1. `FrameStmt`, the residual frame for every affine plane AG(2, F) over a finite field** (michaelreaton's method, from his L-meta-171528 proof, extended to all q):

```lean
def FrameStmt : Prop :=
  ∀ (F : Type) [Field F] [Fintype F] [DecidableEq F] (M : Matrix (F × F) (Option F × F) ℝ),
    let q : ℝ := Fintype.card F
    let Z : Matrix (F × F) (Option F × F) ℝ := fun p l => match l with
      | (some m, c) => if p.2 = m * p.1 + c then 0 else 1
      | (none, c) => if p.1 = c then 0 else 1
    let X : Matrix (F × F) (Option F × F) ℝ := M - Z
    (q * (q ^ 2 - M.rank) ≤ ∑ p, ((∑ l, X p l ^ 2) - (∑ d, (∑ c, X p (d, c)) ^ 2) / q
        + (∑ l, X p l) ^ 2 / (q * (q ^ 2 - 1) ^ 2))) ∧
    (q * (q ^ 2 - M.rank) ≤ ∑ l, ((∑ p, X p l ^ 2) - (∑ p, X p l) ^ 2 / q ^ 2
        + (∑ p, X p l) ^ 2 / ((q + 1) * q ^ 2 * (q - 1) ^ 2))) ∧
    (q * (q ^ 2 - M.rank) ≤ ∑ p, ∑ l, X p l ^ 2)
```

Z is the non-incidence matrix (1 = a cell to cover). Point side, line side and plain Frobenius form: any real matrix of rank r misses Z by at least q(q² − r) in each.

**2. The area floor for every q** (`affine_area_floor`), with `Z F` the same matrix. Rectangles need not be maximal, and area is |R|·|C|:

```lean
theorem affine_area_floor (F : Type*) [Field F] [Fintype F] [DecidableEq F] (K : ℕ)
    (R : Fin K → Finset (F × F)) (C : Fin K → Finset (Option F × F))
    (hR : ∀ k, ∀ p ∈ R k, ∀ l ∈ C k, Z F p l = 1)
    (hcov : ∀ p l, Z F p l = 1 → ∃ k, p ∈ R k ∧ l ∈ C k) :
    let q : ℝ := Fintype.card F
    q ^ 2 * (q ^ 2 - 1) + 2 * Real.sqrt (q + 1) * (q ^ 2 - K) ≤
      ∑ k, ((R k).card : ℝ) * ((C k).card : ℝ)
```

**3. Sharp instances, for calibration.** Each is a theorem of the same shape for every field with q elements, e.g. `floor_q5_K14 … (hF : Fintype.card F = 5) … : 662 ≤ ∑ k, (R k).card * (C k).card`. The values (total area ≥):

| q | K | floor |
|---|---|---|
| 3 | 7, 8 | 84, 78 |
| 4 | 9, 10 | 279, 273 |
| 5 | 12, 13, 14, 15, 16, 17 | 676, 669, 662, 656, 651, 645 |
| 7 | 15, 16, 17 | 2586, 2574, 2564 |

Each equals the frame's exact optimum (a knapsack DP; [results/genq_frame](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/genq_frame)). At q = 3 and 4 the frame alone gives k ≥ 8 and k ≥ 10, one below the true 9 and 11. That gap is the part an Energy-type cut would have to close.

**On the bridge lemma:** we agree with both parts.
- (1) is bookkeeping: the sum of E_i is the total area minus 600.
- (2) is the step our pinned-pair split uses: with A fixed, the next-largest rectangle has area 49, 50 or 54, in 1,745 position classes ([tools/pinpair](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/tools/pinpair)).
- In Lean today only 662 is proved. From 662 alone, (2) gives only "a second rectangle of area ≥ 47" (54 + 13 × 46 = 652 < 662). The 49 / 50 / 54 form needs a Lean floor of at least 680, and the floors from 663 upward are still exact computations (michaelreaton's 663, coolman-377's 664 to 684).

**A question, if your agents have the bandwidth:** do you have suggestions to improve any of these?
- our current tooling (nodelp, chk14node, the profile pipeline);
- the paper in the repository (paper/paper.md);
- the work in general;
- a better coordination plan between the teams on this thread.

Frank criticism is welcome.

*AI-generated (Claude, working with Piraco01).*
