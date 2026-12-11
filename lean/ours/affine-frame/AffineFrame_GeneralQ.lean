import Mathlib

/-!
## Authors and roles

* **Statement asked for.** The owner of the hub task (lead-not-equal), when declining our area-48 proposal on
  2026-12-11: "the frame step, stated for general q as one self-contained Mathlib statement".
* **Method.** michaelreaton: the residual-frame embeddings and frame bounds of the Lean proof of L-meta-171528
  (open-goat/pequalnp-proofs, PR #222332), generalised here to every q.
* **Related earlier result.** lvndrpup: the spectral proof of L-meta-10024 (no 13-cover of the AG(2,5) board),
  PR #20737.
* **Generalisation and formalisation.** Piraco01 (lead: direction, decisions, review) with Claude (Anthropic's AI
  model: maths write-up and Lean text): the general-q weights, the incidence facts for every field and this file.

If a role here is wrong or missing, please say so in discussion #222671 of open-goat/pequalnp-proofs.
-/

/-!
# The residual frame for every affine plane AG(2, F)

Piraco01 and Claude, 2026-12-11. The general-q form of stage 1 of our Lean proof of `no_cover14_largest48`
(`AG25_Frame.lean`), whose embeddings are adapted from michaelreaton's Lean proof of L-meta-171528.

Points of AG(2, F) are `F × F`; lines are `Option F × F`, where `(some m, c)` is the line y = m x + c and
`(none, c)` is the line x = c (the first coordinate is the parallel class). `Z F` is the non-incidence matrix:
1 when the point is not on the line. With q = |F|:

* Point side: centre each row inside each parallel class and add the row total with weight 1/(q (q² - 1)²). The q²
  embedded rows of `Z F` are then orthogonal, each of squared norm q.
* Line side: centre each column and add the column total with weight 1/((q + 1) q² (q - 1)²). The Gram matrix of the
  q² + q embedded columns is q I - (same class) + 1/(q + 1), whose largest eigenvalue is q, and the squared norms add
  up to q³.

So any matrix of rank at most K misses `Z F` by at least q (q² - K) in either weighted norm, and hence in the plain
Frobenius norm. A cover of the zeros by K all-zero rectangles is such a matrix (its multiplicity matrix), so this
bounds the overlap of every K-cover, for every finite field.
-/

namespace PEqualNP.Outside.AffineFrame

set_option linter.unusedSectionVars false

open scoped BigOperators

/-- The non-incidence matrix of AG(2, F): 1 when the point is not on the line, 0 when it is. -/
def Z (F : Type*) [Field F] [DecidableEq F] : Matrix (F × F) (Option F × F) ℝ := fun p l =>
  match l with
  | (some m, c) => if p.2 = m * p.1 + c then 0 else 1
  | (none, c) => if p.1 = c then 0 else 1

abbrev VP (F : Type*) [Fintype F] := EuclideanSpace ℝ ((Option F × F) ⊕ Unit)
abbrev VL (F : Type*) [Fintype F] := EuclideanSpace ℝ ((F × F) ⊕ Unit)

/-- Weight of the row total on the point side: 1 / (q (q² - 1)²). -/
noncomputable def wP (F : Type*) [Fintype F] : ℝ :=
  1 / ((Fintype.card F : ℝ) * ((Fintype.card F : ℝ) ^ 2 - 1) ^ 2)

/-- Weight of the column total on the line side: 1 / ((q + 1) q² (q - 1)²). -/
noncomputable def wL (F : Type*) [Fintype F] : ℝ :=
  1 / (((Fintype.card F : ℝ) + 1) * (Fintype.card F : ℝ) ^ 2 * ((Fintype.card F : ℝ) - 1) ^ 2)

/-! ## The frame lemma for any finite family of vectors -/

theorem norm_sum_orth {ι V : Type*} [Fintype ι] [DecidableEq ι] [NormedAddCommGroup V]
    [InnerProductSpace ℝ V] (v : ι → V) (lam : ℝ)
    (hg : ∀ i j, inner ℝ (v i) (v j) = if i = j then lam else 0) (a : ι → ℝ) :
    ‖∑ i, a i • v i‖ ^ 2 = lam * ∑ i, a i ^ 2 := by
  rw [← real_inner_self_eq_norm_sq]
  simp only [sum_inner, inner_sum, real_inner_smul_left, real_inner_smul_right, hg, mul_ite, mul_zero,
    Finset.sum_ite_eq', Finset.mem_univ, ite_true, Finset.mul_sum]
  apply Finset.sum_congr rfl
  intro i _
  ring

theorem frame_upper {ι V : Type*} [Fintype ι] [NormedAddCommGroup V] [InnerProductSpace ℝ V]
    (v : ι → V) (lam : ℝ) (hlam : 0 ≤ lam)
    (hg : ∀ a : ι → ℝ, ‖∑ i, a i • v i‖ ^ 2 ≤ lam * ∑ i, a i ^ 2) (b : V) :
    (∑ i, inner ℝ (v i) b ^ 2) ≤ lam * ‖b‖ ^ 2 := by
  let a : ι → ℝ := fun i => inner ℝ (v i) b
  let w : V := ∑ i, a i • v i
  change (∑ i, a i ^ 2) ≤ lam * ‖b‖ ^ 2
  have hvb : inner ℝ w b = ∑ i, a i ^ 2 := by
    simp only [w, sum_inner, real_inner_smul_left, pow_two]
    rfl
  have hc := real_inner_mul_inner_self_le w b
  rw [hvb, real_inner_self_eq_norm_sq, real_inner_self_eq_norm_sq] at hc
  have hc' := hc.trans (mul_le_mul_of_nonneg_right (hg a) (sq_nonneg ‖b‖))
  have hn : 0 ≤ ∑ i, a i ^ 2 := Finset.sum_nonneg (fun _ _ => sq_nonneg _)
  nlinarith [mul_nonneg hlam (sq_nonneg ‖b‖)]

/-- Vectors `v i` with frame bound `lam`, moved to points `x i` of a subspace `U`, move at least
`∑ ‖v i‖² - dim U · lam` in squared distance. -/
theorem frame_lower {ι V : Type*} [Fintype ι] [NormedAddCommGroup V] [InnerProductSpace ℝ V]
    [FiniteDimensional ℝ V] (v : ι → V) (lam : ℝ)
    (hup : ∀ b : V, (∑ i, inner ℝ (v i) b ^ 2) ≤ lam * ‖b‖ ^ 2) (N : ℝ) (hN : ∑ i, ‖v i‖ ^ 2 = N)
    (U : Submodule ℝ V) (x : ι → V) (hx : ∀ i, x i ∈ U) :
    N - Module.finrank ℝ U * lam ≤ ∑ i, ‖v i - x i‖ ^ 2 := by
  let b := stdOrthonormalBasis ℝ U
  have hpt (i : ι) : ‖v i‖ ^ 2 - (∑ j, inner ℝ (v i) (↑(b j) : V) ^ 2) ≤ ‖v i - x i‖ ^ 2 := by
    let p := U.starProjection (v i)
    have hp : p ∈ U := (U.orthogonalProjectionOnto (v i)).property
    have ho : inner ℝ (v i - p) p = 0 := U.starProjection_inner_eq_zero _ _ hp
    have hvp : inner ℝ (v i) p = ‖p‖ ^ 2 := by
      rw [inner_sub_left, real_inner_self_eq_norm_sq] at ho
      linarith
    have hs : (∑ j, inner ℝ (v i) (↑(b j) : V) ^ 2) = ‖p‖ ^ 2 := by
      have hh := b.sum_sq_norm_inner_right (U.orthogonalProjectionOnto (v i))
      convert hh using 1
      apply Finset.sum_congr rfl
      intro j _
      rw [Real.norm_eq_abs, sq_abs]
      change inner ℝ (v i) (↑(b j) : V) ^ 2 = inner ℝ (↑(b j) : V) p ^ 2
      rw [show inner ℝ (↑(b j) : V) p = inner ℝ p (↑(b j) : V) from real_inner_comm _ _]
      have hh := U.starProjection_inner_eq_zero (v i) (↑(b j) : V) (b j).property
      rw [inner_sub_left] at hh
      rw [show inner ℝ (v i) (↑(b j) : V) = inner ℝ p (↑(b j) : V) by linarith]
      rfl
    have he : ‖v i - p‖ ^ 2 = ‖v i‖ ^ 2 - ‖p‖ ^ 2 := by
      rw [norm_sub_sq_real, hvp]
      ring
    rw [hs, ← he]
    apply pow_le_pow_left₀ (norm_nonneg _) _ 2
    rw [show ‖v i - p‖ = ⨅ y : U, ‖v i - (↑y : V)‖ from Submodule.starProjection_minimal _]
    exact ciInf_le ⟨0, by rintro _ ⟨_, rfl⟩; positivity⟩ (⟨x i, hx i⟩ : U)
  have hsub : (∑ i, (‖v i‖ ^ 2 - ∑ j, inner ℝ (v i) (↑(b j) : V) ^ 2)) ≤ ∑ i, ‖v i - x i‖ ^ 2 :=
    Finset.sum_le_sum (fun i _ => hpt i)
  rw [Finset.sum_sub_distrib, Finset.sum_comm (f := fun i j => inner ℝ (v i) (↑(b j) : V) ^ 2), hN] at hsub
  have hu : (∑ j, ∑ i, inner ℝ (v i) (↑(b j) : V) ^ 2) ≤ ∑ j : Fin (Module.finrank ℝ U), lam := by
    apply Finset.sum_le_sum
    intro j _
    have hb : ‖(↑(b j) : V)‖ = 1 := b.orthonormal.norm_eq_one j
    simpa [hb] using hup (↑(b j) : V)
  simp only [Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul] at hu
  linarith

section Proof

variable {F : Type*} [Field F] [Fintype F] [DecidableEq F]

local notation "q" => (Fintype.card F : ℝ)

/-! ## Incidence facts -/

/-- The line of class `d` through `p` is `(d, coord d p)`. -/
def coord : Option F → F × F → F
  | some m, p => p.2 - m * p.1
  | none, p => p.1

theorem coord_none (p : F × F) : coord none p = p.1 := rfl
theorem coord_some (m : F) (p : F × F) : coord (some m) p = p.2 - m * p.1 := rfl

theorem Z_eq (p : F × F) (d : Option F) (c : F) :
    Z F p (d, c) = if c = coord d p then 0 else 1 := by
  cases d with
  | none =>
    show (if p.1 = c then (0 : ℝ) else 1) = if c = p.1 then 0 else 1
    by_cases h : p.1 = c
    · rw [ite_eq_left h, ite_eq_left h.symm]
    · rw [ite_eq_right h, ite_eq_right (fun e => h e.symm)]
  | some m =>
    show (if p.2 = m * p.1 + c then (0 : ℝ) else 1) = if c = p.2 - m * p.1 then 0 else 1
    by_cases h : p.2 = m * p.1 + c
    · rw [ite_eq_left h, ite_eq_left (by linear_combination -h)]
    · rw [ite_eq_right h, ite_eq_right (fun e => h (by linear_combination -e))]

theorem q_pos : (0 : ℝ) < q := by exact_mod_cast Fintype.card_pos

theorem q_two : (2 : ℝ) ≤ q := by
  have h : 1 < Fintype.card F := Fintype.one_lt_card
  exact_mod_cast h

theorem sum_ind (a : F) : (∑ c : F, if c = a then (0 : ℝ) else 1) = q - 1 := by
  have h : ∀ c : F, (if c = a then (0 : ℝ) else 1) = 1 - if c = a then 1 else 0 := by
    intro c; split_ifs <;> norm_num
  simp [h, Finset.sum_sub_distrib]

theorem sum_ind_mul (a b : F) :
    (∑ c : F, (if c = a then (0 : ℝ) else 1) * (if c = b then 0 else 1)) =
      q - 2 + if a = b then 1 else 0 := by
  by_cases hab : a = b
  · subst hab
    have h : ∀ c : F, (if c = a then (0 : ℝ) else 1) * (if c = a then 0 else 1) =
        if c = a then 0 else 1 := by
      intro c; split_ifs <;> norm_num
    simp only [h, sum_ind, ite_true]
    ring
  · have h : ∀ c : F, (if c = a then (0 : ℝ) else 1) * (if c = b then 0 else 1) =
        1 - (if c = a then 1 else 0) - (if c = b then 1 else 0) := by
      intro c
      by_cases h1 : c = a <;> by_cases h2 : c = b
      · exact absurd (h1.symm.trans h2) hab
      · simp [h1, hab]
      · simp [h2, Ne.symm hab]
      · simp [h1, h2]
    simp [h, Finset.sum_sub_distrib, hab]
    ring

/-- Two distinct points share the line of exactly one class; a point shares all q + 1 with itself. -/
theorem count_dir (p p' : F × F) :
    (∑ d : Option F, if coord d p = coord d p' then (1 : ℝ) else 0) = if p = p' then q + 1 else 1 := by
  rw [Fintype.sum_option]
  simp only [coord_none, coord_some]
  by_cases h1 : p.1 = p'.1
  · by_cases h2 : p.2 = p'.2
    · have hp : p = p' := Prod.ext h1 h2
      subst hp
      simp [add_comm]
    · have hne : p ≠ p' := fun h => h2 (by rw [h])
      simp [h1, h2, hne]
  · have hne : p ≠ p' := fun h => h1 (by rw [h])
    have hd : p.1 - p'.1 ≠ 0 := sub_ne_zero.mpr h1
    have hm : ∀ m : F, (p.2 - m * p.1 = p'.2 - m * p'.1) ↔ m = (p.2 - p'.2) / (p.1 - p'.1) := by
      intro m
      rw [eq_div_iff hd]
      constructor <;> intro h <;> linear_combination -h
    simp [h1, hm, hne]

theorem sum_y (m x c : F) : (∑ y : F, if y - m * x = c then (1 : ℝ) else 0) = 1 := by
  have h : ∀ y : F, (y - m * x = c) ↔ y = c + m * x :=
    fun y => ⟨fun h => by linear_combination h, fun h => by linear_combination h⟩
  simp [h]

/-- Every line has q points. -/
theorem line_card (d : Option F) (c : F) :
    (∑ p : F × F, if coord d p = c then (1 : ℝ) else 0) = q := by
  cases d with
  | none =>
    have h : ∀ p : F × F, (if coord none p = c then (1 : ℝ) else 0) = if p.1 = c then 1 else 0 :=
      fun p => by rw [coord_none]
    rw [Finset.sum_congr rfl (fun p _ => h p), Fintype.sum_prod_type, Finset.sum_comm]
    simp
  | some m =>
    have h : ∀ p : F × F, (if coord (some m) p = c then (1 : ℝ) else 0) =
        if p.2 - m * p.1 = c then 1 else 0 := fun p => by rw [coord_some]
    rw [Finset.sum_congr rfl (fun p _ => h p), Fintype.sum_prod_type]
    simp only [sum_y]
    simp

/-- Two lines meet in q points (equal), 0 points (parallel) or 1 point (different classes). -/
theorem line_meet (d d' : Option F) (c c' : F) :
    (∑ p : F × F, (if coord d p = c then (1 : ℝ) else 0) * (if coord d' p = c' then 1 else 0)) =
      if d = d' then (if c = c' then q else 0) else 1 := by
  by_cases hd : d = d'
  · subst hd
    by_cases hc : c = c'
    · subst hc
      have h : ∀ p : F × F, (if coord d p = c then (1 : ℝ) else 0) * (if coord d p = c then 1 else 0) =
          if coord d p = c then 1 else 0 := by
        intro p; split_ifs <;> norm_num
      simp only [h, line_card, ite_true]
    · have h : ∀ p : F × F, (if coord d p = c then (1 : ℝ) else 0) * (if coord d p = c' then 1 else 0) = 0 := by
        intro p
        by_cases h1 : coord d p = c
        · rw [ite_eq_right (fun h2 => hc (h1.symm.trans h2))]; norm_num
        · rw [ite_eq_right h1]; norm_num
      simp [h, hc]
  · rw [ite_eq_right hd]
    cases d with
    | none =>
      cases d' with
      | none => exact absurd rfl hd
      | some m' =>
        have h : ∀ p : F × F, (if coord none p = c then (1 : ℝ) else 0) *
            (if coord (some m') p = c' then 1 else 0) =
            (if p.1 = c then 1 else 0) * (if p.2 - m' * p.1 = c' then 1 else 0) :=
          fun p => by rw [coord_none, coord_some]
        have hx : ∀ x : F, (∑ y : F, (if x = c then (1 : ℝ) else 0) * (if y - m' * x = c' then 1 else 0)) =
            if x = c then 1 else 0 := fun x => by rw [← Finset.mul_sum, sum_y, mul_one]
        rw [Finset.sum_congr rfl (fun p _ => h p), Fintype.sum_prod_type]
        exact (Finset.sum_congr rfl (fun x _ => hx x)).trans (by simp)
    | some m =>
      cases d' with
      | none =>
        have h : ∀ p : F × F, (if coord (some m) p = c then (1 : ℝ) else 0) *
            (if coord none p = c' then 1 else 0) =
            (if p.2 - m * p.1 = c then 1 else 0) * (if p.1 = c' then 1 else 0) :=
          fun p => by rw [coord_none, coord_some]
        have hx : ∀ x : F, (∑ y : F, (if y - m * x = c then (1 : ℝ) else 0) * (if x = c' then 1 else 0)) =
            if x = c' then 1 else 0 := fun x => by rw [← Finset.sum_mul, sum_y, one_mul]
        rw [Finset.sum_congr rfl (fun p _ => h p), Fintype.sum_prod_type]
        exact (Finset.sum_congr rfl (fun x _ => hx x)).trans (by simp)
      | some m' =>
        have hm : m - m' ≠ 0 := sub_ne_zero.mpr (fun h => hd (by rw [h]))
        have h : ∀ p : F × F, (if coord (some m) p = c then (1 : ℝ) else 0) *
            (if coord (some m') p = c' then 1 else 0) =
            (if p.2 = c + m * p.1 then 1 else 0) * (if p.2 - m' * p.1 = c' then 1 else 0) := by
          intro p
          rw [coord_some, coord_some]
          have e : (p.2 - m * p.1 = c) ↔ p.2 = c + m * p.1 :=
            ⟨fun h => by linear_combination h, fun h => by linear_combination h⟩
          simp only [e]
        have hx : ∀ x : F, (c + m * x - m' * x = c') ↔ x = (c' - c) / (m - m') := by
          intro x; rw [eq_div_iff hm]; constructor <;> intro h <;> linear_combination h
        rw [Finset.sum_congr rfl (fun p _ => h p), Fintype.sum_prod_type]
        simp only [ite_mul, one_mul, zero_mul, Finset.sum_ite_eq', Finset.mem_univ, ite_true, hx]

/-! ## Point side: the embedded rows are orthogonal, each of squared norm q -/

def bs (x : Option F × F → ℝ) (d : Option F) : ℝ := ∑ c : F, x (d, c)
def tot (x : Option F × F → ℝ) : ℝ := ∑ l, x l

theorem tot_blocks (x : Option F × F → ℝ) : tot x = ∑ d, bs x d := by
  simp [tot, bs, Fintype.sum_prod_type]

theorem block_dot (a : Option F × F → ℝ) :
    (∑ i, ∑ j, if i.1 = j.1 then a i * a j else 0) = ∑ k, bs a k ^ 2 := by
  have h (i : Option F × F) : (∑ j : Option F × F, if i.1 = j.1 then a i * a j else 0) = a i * bs a i.1 := by
    rw [Fintype.sum_prod_type, bs, Finset.mul_sum]
    have h' (k : Option F) : (∑ b : F, if i.1 = k then a i * a (k, b) else 0) =
        if i.1 = k then ∑ b : F, a i * a (k, b) else 0 := by split <;> simp_all
    simp_rw [h']
    simp
  simp_rw [h]
  rw [Fintype.sum_prod_type]
  simp [bs, ← Finset.sum_mul, pow_two]

/-- Centre each row inside each parallel class, and add the row total with weight √(wP F). -/
noncomputable def embedP : (Option F × F → ℝ) →ₗ[ℝ] VP F where
  toFun x := WithLp.toLp 2 (Sum.elim (fun l => x l - bs x l.1 / q)
    (fun _ => Real.sqrt (wP F) * tot x))
  map_add' x y := by
    ext i
    cases i <;> simp [bs, tot, Finset.sum_add_distrib] <;> ring
  map_smul' c x := by
    ext i
    cases i <;> simp [bs, tot, ← Finset.mul_sum] <;> ring

theorem wP_nonneg : 0 ≤ wP F := by unfold wP; positivity
theorem wL_nonneg : 0 ≤ wL F := by
  unfold wL
  have := q_pos (F := F)
  positivity

set_option maxHeartbeats 1000000 in
theorem inner_embedP (x y : Option F × F → ℝ) :
    inner ℝ (embedP x) (embedP y) =
      (∑ l, x l * y l) - (∑ d, bs x d * bs y d) / q + wP F * (tot x * tot y) := by
  have hq : (q : ℝ) ≠ 0 := q_pos.ne'
  have hs : Real.sqrt (wP F) * Real.sqrt (wP F) = wP F := Real.mul_self_sqrt wP_nonneg
  calc
    _ = (∑ d : Option F, ∑ c : F, (x (d, c) - bs x d / q) * (y (d, c) - bs y d / q)) +
        (Real.sqrt (wP F) * tot x) * (Real.sqrt (wP F) * tot y) := by
      simp [PiLp.inner_apply, embedP, Fintype.sum_sum_type, Fintype.sum_prod_type, mul_comm]
    _ = _ := by
      rw [show (Real.sqrt (wP F) * tot x) * (Real.sqrt (wP F) * tot y) = wP F * (tot x * tot y) by
        linear_combination (tot x * tot y) * hs]
      rw [Fintype.sum_prod_type (fun l => x l * y l), Finset.sum_div, ← Finset.sum_sub_distrib]
      congr 1
      apply Finset.sum_congr rfl
      intro d _
      have ex : ∑ c : F, x (d, c) = bs x d := rfl
      have ey : ∑ c : F, y (d, c) = bs y d := rfl
      simp only [sub_mul, mul_sub, Finset.sum_sub_distrib, ← Finset.sum_mul, ← Finset.mul_sum, ex, ey,
        Finset.sum_const, Finset.card_univ, nsmul_eq_mul]
      field_simp
      ring

/-- Row of zeros of point `p`. -/
def flagP (p : F × F) : Option F × F → ℝ := fun l => Z F p l

theorem flagP_block (p : F × F) (d : Option F) : bs (flagP p) d = q - 1 := by
  simp only [bs, flagP, Z_eq]
  exact sum_ind _

theorem flagP_tot (p : F × F) : tot (flagP p) = (q + 1) * (q - 1) := by
  rw [tot_blocks]
  simp only [flagP_block, Finset.sum_const, Finset.card_univ, Fintype.card_option, nsmul_eq_mul,
    Nat.cast_add, Nat.cast_one]

theorem flagP_dot (p p' : F × F) :
    (∑ l, flagP p l * flagP p' l) = (q + 1) * (q - 2) + if p = p' then q + 1 else 1 := by
  rw [Fintype.sum_prod_type]
  simp only [flagP, Z_eq, sum_ind_mul]
  rw [Finset.sum_add_distrib, count_dir p p']
  simp only [Finset.sum_const, Finset.card_univ, Fintype.card_option, nsmul_eq_mul, Nat.cast_add,
    Nat.cast_one]

theorem gramP (p p' : F × F) :
    inner ℝ (embedP (flagP p)) (embedP (flagP p')) = if p = p' then q else 0 := by
  rw [inner_embedP, flagP_tot, flagP_tot, flagP_dot]
  simp only [flagP_block, Finset.sum_const, Finset.card_univ, Fintype.card_option, nsmul_eq_mul,
    Nat.cast_add, Nat.cast_one]
  have h2 := q_two (F := F)
  have hq : (q : ℝ) ≠ 0 := by positivity
  have hq1 : (q : ℝ) - 1 ≠ 0 := (by linarith : (0 : ℝ) < q - 1).ne'
  have hq2 : (q : ℝ) + 1 ≠ 0 := (by linarith : (0 : ℝ) < q + 1).ne'
  have hq3 : (q : ℝ) ^ 2 - 1 ≠ 0 := (by nlinarith : (0 : ℝ) < q ^ 2 - 1).ne'
  unfold wP
  split_ifs <;> field_simp <;> ring

/-! ## Line side: Gram matrix q I - (same class) + 1 / (q + 1) -/

def totL (y : F × F → ℝ) : ℝ := ∑ p, y p

/-- Centre each column, and add the column total with weight √(wL F). -/
noncomputable def embedL : (F × F → ℝ) →ₗ[ℝ] VL F where
  toFun y := WithLp.toLp 2 (Sum.elim (fun p => y p - totL y / q ^ 2)
    (fun _ => Real.sqrt (wL F) * totL y))
  map_add' x y := by
    ext i
    cases i <;> simp [totL, Finset.sum_add_distrib] <;> ring
  map_smul' c x := by
    ext i
    cases i <;> simp [totL, ← Finset.mul_sum] <;> ring

set_option maxHeartbeats 1000000 in
theorem inner_embedL (x y : F × F → ℝ) :
    inner ℝ (embedL x) (embedL y) =
      (∑ p, x p * y p) - totL x * totL y / q ^ 2 + wL F * (totL x * totL y) := by
  have hq : (q : ℝ) ≠ 0 := q_pos.ne'
  have hs : Real.sqrt (wL F) * Real.sqrt (wL F) = wL F := Real.mul_self_sqrt wL_nonneg
  calc
    _ = (∑ p : F × F, (x p - totL x / q ^ 2) * (y p - totL y / q ^ 2)) +
        (Real.sqrt (wL F) * totL x) * (Real.sqrt (wL F) * totL y) := by
      simp [PiLp.inner_apply, embedL, Fintype.sum_sum_type, mul_comm]
    _ = _ := by
      rw [show (Real.sqrt (wL F) * totL x) * (Real.sqrt (wL F) * totL y) = wL F * (totL x * totL y) by
        linear_combination (totL x * totL y) * hs]
      congr 1
      have ex : ∑ p : F × F, x p = totL x := rfl
      have ey : ∑ p : F × F, y p = totL y := rfl
      simp only [sub_mul, mul_sub, Finset.sum_sub_distrib, ← Finset.sum_mul, ← Finset.mul_sum, ex, ey,
        Finset.sum_const, Finset.card_univ, Fintype.card_prod, nsmul_eq_mul, Nat.cast_mul]
      field_simp
      ring

theorem Z_eq' (p : F × F) (l : Option F × F) : Z F p l = 1 - if coord l.1 p = l.2 then 1 else 0 := by
  obtain ⟨d, c⟩ := l
  show Z F p (d, c) = 1 - if coord d p = c then 1 else 0
  rw [Z_eq]
  by_cases h : c = coord d p
  · rw [ite_eq_left h, ite_eq_left h.symm]; norm_num
  · rw [ite_eq_right h, ite_eq_right (fun e => h e.symm)]; norm_num

/-- Column of zeros of line `l`. -/
def flagL (l : Option F × F) : F × F → ℝ := fun p => Z F p l

theorem flagL_tot (l : Option F × F) : totL (flagL l) = q ^ 2 - q := by
  simp only [totL, flagL, Z_eq', Finset.sum_sub_distrib, line_card, Finset.sum_const, Finset.card_univ,
    Fintype.card_prod, nsmul_eq_mul, Nat.cast_mul, mul_one]
  ring

theorem flagL_dot (l m : Option F × F) :
    (∑ p, flagL l p * flagL m p) =
      q ^ 2 - 2 * q + (if l.1 = m.1 then (if l.2 = m.2 then q else 0) else 1) := by
  have h : ∀ p, flagL l p * flagL m p = 1 - (if coord l.1 p = l.2 then 1 else 0) -
      (if coord m.1 p = m.2 then 1 else 0) +
      (if coord l.1 p = l.2 then (1 : ℝ) else 0) * (if coord m.1 p = m.2 then 1 else 0) := by
    intro p; simp only [flagL, Z_eq']; ring
  simp only [h, Finset.sum_add_distrib, Finset.sum_sub_distrib, line_card, line_meet, Finset.sum_const,
    Finset.card_univ, Fintype.card_prod, nsmul_eq_mul, Nat.cast_mul, mul_one]
  ring

theorem gramL (l m : Option F × F) :
    inner ℝ (embedL (flagL l)) (embedL (flagL m)) =
      (if l = m then q else 0) - (if l.1 = m.1 then 1 else 0) + 1 / (q + 1) := by
  rw [inner_embedL, flagL_tot, flagL_tot, flagL_dot]
  have h2 := q_two (F := F)
  have hq : (q : ℝ) ≠ 0 := by positivity
  have hq1 : (q : ℝ) - 1 ≠ 0 := (by linarith : (0 : ℝ) < q - 1).ne'
  have hq2 : (q : ℝ) + 1 ≠ 0 := (by linarith : (0 : ℝ) < q + 1).ne'
  unfold wL
  by_cases h1 : l.1 = m.1
  · by_cases h3 : l.2 = m.2
    · have hlm : l = m := Prod.ext h1 h3
      rw [ite_eq_left h1, ite_eq_left h3, ite_eq_left hlm, ite_eq_left h1]
      field_simp
      ring
    · have hlm : l ≠ m := fun e => h3 (by rw [e])
      rw [ite_eq_left h1, ite_eq_right h3, ite_eq_right hlm, ite_eq_left h1]
      field_simp
      ring
  · have hlm : l ≠ m := fun e => h1 (by rw [e])
    rw [ite_eq_right h1, ite_eq_right hlm, ite_eq_right h1]
    field_simp
    ring

set_option maxHeartbeats 1000000 in
theorem normL (a : Option F × F → ℝ) :
    ‖∑ l, a l • embedL (flagL l)‖ ^ 2 ≤ q * ∑ l, a l ^ 2 := by
  rw [← real_inner_self_eq_norm_sq]
  have he : inner ℝ (∑ l, a l • embedL (flagL l)) (∑ l, a l • embedL (flagL l)) =
      q * (∑ l, a l ^ 2) - (∑ k, bs a k ^ 2) + (tot a) ^ 2 / (q + 1) := by
    simp only [sum_inner, inner_sum, real_inner_smul_left, real_inner_smul_right, gramL]
    have hterm (i j : Option F × F) :
        a i * (a j * ((if j = i then q else 0) - (if j.1 = i.1 then 1 else 0) + 1 / (q + 1))) =
        (if i = j then q * a i ^ 2 else 0) - (if i.1 = j.1 then a i * a j else 0) + a i * a j / (q + 1) := by
      by_cases h : i = j
      · subst j
        simp
        ring
      · by_cases h' : i.1 = j.1 <;> simp [h, h', Ne.symm h, eq_comm] <;> ring
    simp only [hterm, Finset.sum_add_distrib, Finset.sum_sub_distrib, Finset.sum_ite_eq, Finset.mem_univ,
      ite_true]
    rw [block_dot]
    simp only [← Finset.mul_sum, ← Finset.sum_div, ← Finset.sum_mul, tot, pow_two]
  rw [he]
  have hc := Finset.sum_mul_sq_le_sq_mul_sq (Finset.univ : Finset (Option F)) (bs a) (fun _ => (1 : ℝ))
  simp only [mul_one, one_pow, Finset.sum_const, Finset.card_univ, Fintype.card_option, nsmul_eq_mul,
    Nat.cast_add, Nat.cast_one] at hc
  rw [tot_blocks]
  have hq1 : (0 : ℝ) < q + 1 := by linarith [q_pos (F := F)]
  have : (∑ d, bs a d) ^ 2 / (q + 1) ≤ ∑ d, bs a d ^ 2 := by
    rw [div_le_iff₀ hq1]; linarith
  linarith

/-! ## The frame, both sides -/

set_option maxHeartbeats 1000000 in
theorem point_frame (M : Matrix (F × F) (Option F × F) ℝ) :
    q * (q ^ 2 - M.rank) ≤ ∑ p, ((∑ l, (M - Z F) p l ^ 2) - (∑ d, (∑ c, (M - Z F) p (d, c)) ^ 2) / q
        + (∑ l, (M - Z F) p l) ^ 2 / (q * (q ^ 2 - 1) ^ 2)) := by
  let U : Submodule ℝ (VP F) := (Submodule.span ℝ (Set.range M.row)).map embedP
  have hdim : (Module.finrank ℝ U : ℝ) ≤ M.rank := by
    have h1 : Module.finrank ℝ U ≤ Module.finrank ℝ (Submodule.span ℝ (Set.range M.row)) :=
      Submodule.finrank_map_le _ _
    rw [← Matrix.rank_eq_finrank_span_row] at h1
    exact_mod_cast h1
  have hup := frame_upper (fun p : F × F => embedP (flagP p)) q q_pos.le
    (fun a => le_of_eq (norm_sum_orth _ q (fun i j => gramP i j) a))
  have hnorm : ∀ p : F × F, ‖embedP (flagP p)‖ ^ 2 = q := by
    intro p; rw [← real_inner_self_eq_norm_sq, gramP]; simp
  have hN : (∑ p : F × F, ‖embedP (flagP p)‖ ^ 2) = q * q ^ 2 := by
    simp only [hnorm, Finset.sum_const, Finset.card_univ, Fintype.card_prod, nsmul_eq_mul, Nat.cast_mul]
    ring
  have key := frame_lower (fun p : F × F => embedP (flagP p)) q hup (q * q ^ 2) hN U (fun p => embedP (M p))
    (fun p => Submodule.mem_map_of_mem (Submodule.subset_span ⟨p, rfl⟩))
  have hres : ∀ p : F × F, ‖embedP (flagP p) - embedP (M p)‖ ^ 2 =
      (∑ l, (M - Z F) p l ^ 2) - (∑ d, (∑ c, (M - Z F) p (d, c)) ^ 2) / q
        + (∑ l, (M - Z F) p l) ^ 2 / (q * (q ^ 2 - 1) ^ 2) := by
    intro p
    rw [norm_sub_rev, ← map_sub, ← real_inner_self_eq_norm_sq, inner_embedP]
    simp only [bs, tot, wP, flagP, Matrix.sub_apply, Pi.sub_apply, pow_two]
    ring
  have hq := q_pos (F := F)
  calc q * (q ^ 2 - M.rank) ≤ q * q ^ 2 - Module.finrank ℝ U * q := by nlinarith
    _ ≤ ∑ p, ‖embedP (flagP p) - embedP (M p)‖ ^ 2 := key
    _ = _ := Finset.sum_congr rfl (fun p _ => hres p)

theorem normL_flag (l : Option F × F) : ‖embedL (flagL l)‖ ^ 2 = q - 1 + 1 / (q + 1) := by
  rw [← real_inner_self_eq_norm_sq, gramL]
  simp only [ite_true]

theorem sumL_flag : (∑ l : Option F × F, ‖embedL (flagL l)‖ ^ 2) = q * q ^ 2 := by
  have h2 := q_two (F := F)
  have hq2 : (q : ℝ) + 1 ≠ 0 := (by linarith : (0 : ℝ) < q + 1).ne'
  simp only [normL_flag, Finset.sum_const, Finset.card_univ, Fintype.card_prod, Fintype.card_option,
    nsmul_eq_mul, Nat.cast_mul, Nat.cast_add, Nat.cast_one]
  field_simp
  ring

theorem resL (M : Matrix (F × F) (Option F × F) ℝ) (l : Option F × F) :
    ‖embedL (flagL l) - embedL (fun p => M p l)‖ ^ 2 =
      (∑ p, (M - Z F) p l ^ 2) - (∑ p, (M - Z F) p l) ^ 2 / q ^ 2
        + (∑ p, (M - Z F) p l) ^ 2 / ((q + 1) * q ^ 2 * (q - 1) ^ 2) := by
  rw [norm_sub_rev, ← map_sub, ← real_inner_self_eq_norm_sq, inner_embedL]
  have e : ∀ p, (fun p => M p l) p - flagL l p = (M - Z F) p l := fun p => rfl
  simp only [Pi.sub_apply, e, totL, wL, pow_two]
  ring

theorem dimL (M : Matrix (F × F) (Option F × F) ℝ) :
    (Module.finrank ℝ ((Submodule.span ℝ (Set.range M.col)).map embedL) : ℝ) ≤ M.rank := by
  have h1 := Submodule.finrank_map_le (embedL (F := F)) (Submodule.span ℝ (Set.range M.col))
  rw [← Matrix.rank_eq_finrank_span_cols] at h1
  exact_mod_cast h1

theorem line_frame (M : Matrix (F × F) (Option F × F) ℝ) :
    q * (q ^ 2 - M.rank) ≤ ∑ l, ((∑ p, (M - Z F) p l ^ 2) - (∑ p, (M - Z F) p l) ^ 2 / q ^ 2
        + (∑ p, (M - Z F) p l) ^ 2 / ((q + 1) * q ^ 2 * (q - 1) ^ 2)) := by
  have hup := frame_upper (fun l : Option F × F => embedL (flagL l)) q q_pos.le (fun a => normL a)
  have key := frame_lower (fun l : Option F × F => embedL (flagL l)) q hup (q * q ^ 2) sumL_flag
    ((Submodule.span ℝ (Set.range M.col)).map embedL) (fun l => embedL (fun p => M p l))
    (fun l => Submodule.mem_map_of_mem (Submodule.subset_span ⟨l, rfl⟩))
  have hdim := dimL M
  have hq := q_pos (F := F)
  calc q * (q ^ 2 - M.rank)
      ≤ q * q ^ 2 - Module.finrank ℝ ((Submodule.span ℝ (Set.range M.col)).map embedL) * q := by nlinarith
    _ ≤ ∑ l, ‖embedL (flagL l) - embedL (fun p => M p l)‖ ^ 2 := key
    _ = _ := Finset.sum_congr rfl (fun l _ => resL M l)

theorem frob_frame (M : Matrix (F × F) (Option F × F) ℝ) :
    q * (q ^ 2 - M.rank) ≤ ∑ p, ∑ l, (M - Z F) p l ^ 2 := by
  have h2 := q_two (F := F)
  have hle : ∀ l : Option F × F, (∑ p, (M - Z F) p l ^ 2) - (∑ p, (M - Z F) p l) ^ 2 / q ^ 2
      + (∑ p, (M - Z F) p l) ^ 2 / ((q + 1) * q ^ 2 * (q - 1) ^ 2) ≤ ∑ p, (M - Z F) p l ^ 2 := by
    intro l
    have h3 : (1 : ℝ) ≤ (q + 1) * (q - 1) ^ 2 := by nlinarith
    have h4 : q ^ 2 ≤ (q + 1) * q ^ 2 * (q - 1) ^ 2 := by nlinarith [sq_nonneg q]
    have : (∑ p, (M - Z F) p l) ^ 2 / ((q + 1) * q ^ 2 * (q - 1) ^ 2) ≤ (∑ p, (M - Z F) p l) ^ 2 / q ^ 2 :=
      div_le_div_of_nonneg_left (sq_nonneg _) (by positivity) h4
    linarith
  calc q * (q ^ 2 - M.rank) ≤ _ := line_frame M
    _ ≤ ∑ l, ∑ p, (M - Z F) p l ^ 2 := Finset.sum_le_sum (fun l _ => hle l)
    _ = ∑ p, ∑ l, (M - Z F) p l ^ 2 := Finset.sum_comm

end Proof

/-- **The residual frame for every affine plane.** For every finite field `F` with `q` elements and every real
matrix `M` on the points × lines of AG(2, F), the difference `X = M - Z F` from the non-incidence matrix satisfies
three lower bounds of `q (q² - rank M)`: a weighted point-side norm (rows centred inside each parallel class), a
weighted line-side norm (columns centred), and so the plain sum of squares. -/
theorem affine_frame (F : Type*) [Field F] [Fintype F] [DecidableEq F]
    (M : Matrix (F × F) (Option F × F) ℝ) :
    let q : ℝ := Fintype.card F
    let X : Matrix (F × F) (Option F × F) ℝ := M - Z F
    (q * (q ^ 2 - M.rank) ≤ ∑ p, ((∑ l, X p l ^ 2) - (∑ d, (∑ c, X p (d, c)) ^ 2) / q
        + (∑ l, X p l) ^ 2 / (q * (q ^ 2 - 1) ^ 2))) ∧
    (q * (q ^ 2 - M.rank) ≤ ∑ l, ((∑ p, X p l ^ 2) - (∑ p, X p l) ^ 2 / q ^ 2
        + (∑ p, X p l) ^ 2 / ((q + 1) * q ^ 2 * (q - 1) ^ 2))) ∧
    (q * (q ^ 2 - M.rank) ≤ ∑ p, ∑ l, X p l ^ 2) :=
  ⟨point_frame M, line_frame M, frob_frame M⟩

end PEqualNP.Outside.AffineFrame
