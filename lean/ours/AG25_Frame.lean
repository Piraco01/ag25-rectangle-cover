import Mathlib.Analysis.InnerProductSpace.PiL2
import Mathlib.Analysis.InnerProductSpace.Projection.Basic
import Mathlib.LinearAlgebra.Trace
import Mathlib.Analysis.SpecialFunctions.Sqrt
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Positivity
import Mathlib.Tactic.FinCases
import Mathlib.Tactic.NormNum
import Mathlib.Tactic.Ring
import Mathlib.Tactic.IntervalCases
import Mathlib.Tactic.FieldSimp

/-!
## Authors and roles

* **Problem.** Row L-meta-10025 of the OpenGoat P vs NP hub (open-goat/pequalnp-proofs): no cover of the 600 zeros of
  the 25 × 30 AG(2,5) non-incidence matrix by 14 all-zero rectangles. The matrix is the one of L-meta-10024 / 10027.
* **First proof of the area-48 case (computational).** coolman-377, by exact casework, before any Lean.
* **Method.** michaelreaton: the residual-frame embeddings and their Lean proof (L-meta-171528, PR #222332), and the
  profile LP with exact charge certificates (toolkit `rescert.py` / `certgen.py`). The certificate here follows that
  design, rebuilt for the 25 × 30 board.
* **Related earlier result.** lvndrpup: the spectral proof of L-meta-10024 (no 13-cover), PR #20737.
* **Adaptation, certificate and formalisation.** Piraco01 (lead: direction, decisions, review) with Claude
  (Anthropic's AI model: code, certificates and Lean text): the 25 × 30 frame constants, the class-aware point
  bound, the excess caps, the total-area bound 662 proved inside the file, the certificate and this Lean file.

If a role here is wrong or missing, please say so in discussion #222671 of open-goat/pequalnp-proofs.
-/

/-!
# The residual frame for the 25 × 30 AG(2,5) board (stage 1 of a Lean proof of `no_cover14_largest48`)

Piraco01 and Claude, 2026-12-10. Adapted from michaelreaton's Lean proof of L-meta-171528 (open-goat/pequalnp-proofs,
PR #222332, `embed`, `inner_embed`, `gram`, `block_dot`, `frame_upper`, `frame_lower`), which does the same for the
symmetric 25 × 25 board with 13 rectangles. Here the board is the full 25 × 30 matrix (25 points, 30 lines in 6
directions of 5) and the rank is 14.

* Point side: the row of zeros of point `p` (over the 30 lines, grouped by direction) is centred inside each direction
  and given a total coordinate of weight `√(1/2880)`. The 25 embedded rows are then exactly orthogonal, each of squared
  norm 5 (Gram matrix 5I), so any 14-dimensional subspace leaves a squared residual of at least 25·5 − 14·5 = 55.
* Line side: the column of zeros of line `l` (over the 25 points) is centred globally and given a total coordinate of
  weight `√(1/2400)`. The Gram matrix is 5I − (same direction) + 1/6, whose largest eigenvalue is 5, and each embedded
  column has squared norm 25/6, so any 14-dimensional subspace leaves at least 30·25/6 − 14·5 = 55.

The facts about the matrix that this uses (4 zeros per point in each direction; point and line dot products) are
checked by the kernel from the matrix itself (`checkP`, `checkL`).
-/

namespace PEqualNP.Outside.AG25Frame

open scoped BigOperators Classical

/-- The matrix of L-meta-10024 / 10027: bit `j` of entry `i` is 1 when point `i` is on line `j`. -/
def M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032,
  68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032,
  272670800, 553914433, 538452098, 539017476, 541132296, 545392688]

/-- Lines as (direction, index): line `5 d + c`. -/
abbrev LIx := Fin 6 × Fin 5

def lj (l : LIx) : Fin 30 := ⟨5 * l.1.val + l.2.val, by omega⟩

/-- 1 when point `p` is not on line `l` (a zero of the incidence matrix), else 0. -/
def zz (p : Fin 25) (l : LIx) : ℕ := if (M.getD p.val 0).testBit (lj l).val then 0 else 1

/-! ## The matrix facts, checked by the kernel -/

theorem sum_finRange {A : Type*} [AddCommMonoid A] (n : ℕ) (f : Fin n → A) :
    ((List.finRange n).map f).sum = ∑ i, f i := by
  rw [← List.sum_toFinset _ (List.nodup_finRange _)]
  congr 1
  ext i
  simp

def checkP : Bool :=
  (List.finRange 25).all (fun p =>
    (List.finRange 6).all (fun d => ((List.finRange 5).map (fun c => zz p (d,c))).sum == 4) &&
    (List.finRange 25).all (fun q =>
      ((List.finRange 6).map (fun d => ((List.finRange 5).map (fun c =>
        zz p (d,c) * zz q (d,c))).sum)).sum == (if p = q then 24 else 19)))

def checkL : Bool :=
  (List.finRange 6).all (fun d => (List.finRange 5).all (fun c =>
    (List.finRange 6).all (fun e => (List.finRange 5).all (fun f =>
      ((List.finRange 25).map (fun p => zz p (d,c) * zz p (e,f))).sum ==
        (if d = e then if c = f then 20 else 15 else 16)))))

theorem checkP_true : checkP = true := by decide +kernel
theorem checkL_true : checkL = true := by decide +kernel

theorem point_block (p : Fin 25) (d : Fin 6) : (∑ c : Fin 5, zz p (d,c)) = 4 := by
  have h := checkP_true
  simp only [checkP, List.all_eq_true, List.mem_finRange, true_implies, Bool.and_eq_true, beq_iff_eq] at h
  exact (sum_finRange _ _).symm.trans ((h p).1 d)

theorem point_dot (p q : Fin 25) :
    (∑ l : LIx, zz p l * zz q l) = if p = q then 24 else 19 := by
  have h := checkP_true
  simp only [checkP, List.all_eq_true, List.mem_finRange, true_implies, Bool.and_eq_true, beq_iff_eq] at h
  have hh := (h p).2 q
  simp only [sum_finRange] at hh
  rw [Fintype.sum_prod_type, hh]

theorem line_dot (l m : LIx) :
    (∑ p : Fin 25, zz p l * zz p m) = if l = m then 20 else if l.1 = m.1 then 15 else 16 := by
  have h := checkL_true
  simp only [checkL, List.all_eq_true, List.mem_finRange, true_implies, beq_iff_eq] at h
  obtain ⟨d, c⟩ := l
  obtain ⟨e, f⟩ := m
  have hh := h d c e f
  simp only [sum_finRange] at hh
  rw [hh]
  by_cases hd : d = e <;> by_cases hc : c = f <;> simp [hd, hc]

/-! ## Block sums over the lines (6 directions of 5) -/

def bs (x : LIx → ℝ) (d : Fin 6) : ℝ := ∑ c : Fin 5, x (d,c)
def tot (x : LIx → ℝ) : ℝ := ∑ l, x l

theorem tot_blocks (x : LIx → ℝ) : tot x = ∑ d, bs x d := by
  simp [tot, bs, Fintype.sum_prod_type]

theorem block_dot (a : LIx → ℝ) :
    (∑ i, ∑ j, if i.1 = j.1 then a i * a j else 0) = ∑ k, bs a k ^ 2 := by
  have h (i : LIx) : (∑ j : LIx, if i.1 = j.1 then a i * a j else 0) = a i * bs a i.1 := by
    rw [Fintype.sum_prod_type, bs, Finset.mul_sum]
    have h' (k : Fin 6) : (∑ b : Fin 5, if i.1 = k then a i * a (k,b) else 0) =
        if i.1 = k then ∑ b : Fin 5, a i * a (k,b) else 0 := by split <;> simp_all
    simp_rw [h']
    simp
  simp_rw [h]
  rw [Fintype.sum_prod_type]
  simp [bs, ← Finset.sum_mul, pow_two]

/-! ## Point side -/

abbrev VP := EuclideanSpace ℝ (LIx ⊕ Unit)

/-- Centre each direction block, and add the total with weight √(1/2880). -/
noncomputable def embedP : (LIx → ℝ) →ₗ[ℝ] VP where
  toFun x := WithLp.toLp 2 (Sum.elim (fun l => x l - bs x l.1 / 5)
    (fun _ => Real.sqrt (1 / 2880 : ℝ) * tot x))
  map_add' x y := by
    ext i
    cases i <;> simp [bs, tot, Finset.sum_add_distrib] <;> ring
  map_smul' c x := by
    ext i
    cases i <;> simp [bs, tot, ← Finset.mul_sum] <;> ring

set_option maxHeartbeats 1000000 in
theorem inner_embedP (x y : LIx → ℝ) :
    inner ℝ (embedP x) (embedP y) =
      (∑ l, x l * y l) - (∑ d, bs x d * bs y d) / 5 + tot x * tot y / 2880 := by
  have hs : Real.sqrt (1 / 2880 : ℝ) * Real.sqrt (1 / 2880 : ℝ) = 1 / 2880 := by
    rw [Real.mul_self_sqrt (by norm_num)]
  calc
    _ = (∑ d : Fin 6, ∑ c : Fin 5,
          (x (d,c) - bs x d / 5) * (y (d,c) - bs y d / 5)) +
        (Real.sqrt (1 / 2880 : ℝ) * tot x) * (Real.sqrt (1 / 2880 : ℝ) * tot y) := by
      simp [PiLp.inner_apply, embedP, Fintype.sum_sum_type, Fintype.sum_prod_type, mul_comm]
    _ = _ := by
      rw [show (Real.sqrt (1 / 2880 : ℝ) * tot x) *
        (Real.sqrt (1 / 2880 : ℝ) * tot y) = tot x * tot y / 2880 by
          calc
            _ = (Real.sqrt (1 / 2880 : ℝ) * Real.sqrt (1 / 2880 : ℝ)) * (tot x * tot y) := by ring
            _ = _ := by rw [hs]; ring]
      simp only [Fintype.sum_prod_type]
      rw [Finset.sum_div, ← Finset.sum_sub_distrib]
      congr 1
      apply Finset.sum_congr rfl
      intro d _
      simp only [sub_mul, mul_sub, Finset.sum_sub_distrib, ← Finset.sum_mul, ← Finset.mul_sum]
      change _ - (bs x d / 5) * bs y d - (bs x d * (bs y d / 5) - _) = _
      simp only [Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul]
      ring

/-- Row of zeros of point `p`. -/
def flagP (p : Fin 25) : LIx → ℝ := fun l => (zz p l : ℝ)

theorem flagP_block (p : Fin 25) (d : Fin 6) : bs (flagP p) d = 4 := by
  unfold bs flagP
  exact_mod_cast point_block p d

theorem flagP_tot (p : Fin 25) : tot (flagP p) = 24 := by
  rw [tot_blocks]
  norm_num [flagP_block]

theorem gramP (p q : Fin 25) :
    inner ℝ (embedP (flagP p)) (embedP (flagP q)) = if p = q then 5 else 0 := by
  rw [inner_embedP, flagP_tot, flagP_tot]
  simp only [flagP_block, Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul]
  have h : (∑ l, flagP p l * flagP q l) = if p = q then (24 : ℝ) else 19 := by
    unfold flagP
    exact_mod_cast point_dot p q
  rw [h]
  by_cases he : p = q <;> simp [he] <;> norm_num

set_option maxHeartbeats 1000000 in
theorem frame_upperP (b : VP) :
    (∑ p, inner ℝ (embedP (flagP p)) b ^ 2) ≤ 5 * ‖b‖ ^ 2 := by
  let a : Fin 25 → ℝ := fun p => inner ℝ (embedP (flagP p)) b
  let v : VP := ∑ p, a p • embedP (flagP p)
  change (∑ p, a p ^ 2) ≤ 5 * ‖b‖ ^ 2
  have hv : ‖v‖ ^ 2 = 5 * ∑ p, a p ^ 2 := by
    rw [← real_inner_self_eq_norm_sq]
    dsimp only [v]
    simp only [sum_inner, inner_sum, real_inner_smul_left, real_inner_smul_right, gramP]
    have hterm (p q : Fin 25) :
        a p * (a q * (if q = p then (5 : ℝ) else 0)) = if p = q then 5 * a p ^ 2 else 0 := by
      by_cases h : p = q
      · subst q
        simp
        ring
      · simp [h, Ne.symm h]
    simp only [hterm, Finset.sum_ite_eq, Finset.mem_univ, ite_true, Finset.mul_sum]
  have hvb : inner ℝ v b = ∑ p, a p ^ 2 := by
    simp only [v, sum_inner, real_inner_smul_left, pow_two]
    rfl
  have hc := real_inner_mul_inner_self_le v b
  rw [hvb, real_inner_self_eq_norm_sq, real_inner_self_eq_norm_sq, hv] at hc
  have hn : 0 ≤ ∑ p, a p ^ 2 := Finset.sum_nonneg (fun _ _ => sq_nonneg _)
  nlinarith [sq_nonneg ‖b‖]

set_option maxHeartbeats 1000000 in
/-- Points: any subspace of dimension at most 14 leaves a squared residual of at least 55. -/
theorem frame_lowerP (U : Submodule ℝ VP) (hd : Module.finrank ℝ U ≤ 14)
    (x : Fin 25 → VP) (hx : ∀ p, x p ∈ U) :
    (55 : ℝ) ≤ ∑ p, ‖embedP (flagP p) - x p‖ ^ 2 := by
  let b := stdOrthonormalBasis ℝ U
  let v : Fin 25 → VP := fun p => embedP (flagP p)
  have hpt (i : Fin 25) : (5 : ℝ) -
      (∑ j, inner ℝ (v i) (↑(b j) : VP) ^ 2) ≤ ‖v i - x i‖ ^ 2 := by
    let p := U.starProjection (v i)
    have hp : p ∈ U := (U.orthogonalProjectionOnto (v i)).property
    have ho : inner ℝ (v i - p) p = 0 := U.starProjection_inner_eq_zero _ _ hp
    have hvp : inner ℝ (v i) p = ‖p‖ ^ 2 := by
      rw [inner_sub_left, real_inner_self_eq_norm_sq] at ho
      linarith
    have hs : (∑ j, inner ℝ (v i) (↑(b j) : VP) ^ 2) = ‖p‖ ^ 2 := by
      have hh := b.sum_sq_norm_inner_right (U.orthogonalProjectionOnto (v i))
      convert hh using 1
      apply Finset.sum_congr rfl
      intro j _
      rw [Real.norm_eq_abs, sq_abs]
      change inner ℝ (v i) (↑(b j) : VP) ^ 2 = inner ℝ (↑(b j) : VP) p ^ 2
      rw [show inner ℝ (↑(b j) : VP) p = inner ℝ p (↑(b j) : VP) from real_inner_comm _ _]
      have hh := U.starProjection_inner_eq_zero (v i) (↑(b j) : VP) (b j).property
      rw [inner_sub_left] at hh
      rw [show inner ℝ (v i) (↑(b j) : VP) = inner ℝ p (↑(b j) : VP) by linarith]
      rfl
    have hn : ‖v i‖ ^ 2 = 5 := by
      change ‖embedP (flagP i)‖ ^ 2 = _
      rw [← real_inner_self_eq_norm_sq, gramP]
      simp
    have he : ‖v i - p‖ ^ 2 = 5 - ‖p‖ ^ 2 := by
      rw [norm_sub_sq_real, hn, hvp]
      ring
    rw [hs, ← he]
    apply pow_le_pow_left₀ (norm_nonneg _) _ 2
    rw [show ‖v i - p‖ = ⨅ y : U, ‖v i - (↑y : VP)‖ from Submodule.starProjection_minimal _]
    exact ciInf_le ⟨0, by rintro _ ⟨_, rfl⟩; positivity⟩ (⟨x i, hx i⟩ : U)
  have hsub : (∑ i, ((5 : ℝ) - ∑ j, inner ℝ (v i) (↑(b j) : VP) ^ 2)) ≤
      ∑ i, ‖v i - x i‖ ^ 2 := Finset.sum_le_sum (fun i _ => hpt i)
  rw [Finset.sum_sub_distrib, Finset.sum_comm (f := fun i j => inner ℝ (v i) (↑(b j) : VP) ^ 2)] at hsub
  have hu : (∑ j, ∑ i, inner ℝ (v i) (↑(b j) : VP) ^ 2) ≤
      ∑ j : Fin (Module.finrank ℝ U), (5 : ℝ) := by
    apply Finset.sum_le_sum
    intro j _
    have hb : ‖(↑(b j) : VP)‖ = 1 := b.orthonormal.norm_eq_one j
    simpa [v, hb] using frame_upperP (↑(b j) : VP)
  simp only [Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul] at hsub hu
  have hd' : (Module.finrank ℝ U : ℝ) ≤ 14 := by exact_mod_cast hd
  norm_num at hsub
  linarith

/-! ## Line side -/

abbrev VL := EuclideanSpace ℝ (Fin 25 ⊕ Unit)

def totL (y : Fin 25 → ℝ) : ℝ := ∑ p, y p

/-- Centre globally, and add the total with weight √(1/2400). -/
noncomputable def embedL : (Fin 25 → ℝ) →ₗ[ℝ] VL where
  toFun y := WithLp.toLp 2 (Sum.elim (fun p => y p - totL y / 25)
    (fun _ => Real.sqrt (1 / 2400 : ℝ) * totL y))
  map_add' x y := by
    ext i
    cases i <;> simp [totL, Finset.sum_add_distrib] <;> ring
  map_smul' c x := by
    ext i
    cases i <;> simp [totL, ← Finset.mul_sum] <;> ring

set_option maxHeartbeats 1000000 in
theorem inner_embedL (x y : Fin 25 → ℝ) :
    inner ℝ (embedL x) (embedL y) =
      (∑ p, x p * y p) - totL x * totL y / 25 + totL x * totL y / 2400 := by
  have hs : Real.sqrt (1 / 2400 : ℝ) * Real.sqrt (1 / 2400 : ℝ) = 1 / 2400 := by
    rw [Real.mul_self_sqrt (by norm_num)]
  calc
    _ = (∑ p : Fin 25, (x p - totL x / 25) * (y p - totL y / 25)) +
        (Real.sqrt (1 / 2400 : ℝ) * totL x) * (Real.sqrt (1 / 2400 : ℝ) * totL y) := by
      simp [PiLp.inner_apply, embedL, Fintype.sum_sum_type, mul_comm]
    _ = _ := by
      rw [show (Real.sqrt (1 / 2400 : ℝ) * totL x) *
        (Real.sqrt (1 / 2400 : ℝ) * totL y) = totL x * totL y / 2400 by
          calc
            _ = (Real.sqrt (1 / 2400 : ℝ) * Real.sqrt (1 / 2400 : ℝ)) * (totL x * totL y) := by ring
            _ = _ := by rw [hs]; ring]
      congr 1
      simp only [sub_mul, mul_sub, Finset.sum_sub_distrib, ← Finset.sum_mul, ← Finset.mul_sum]
      simp only [Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul]
      unfold totL
      ring

/-- Column of zeros of line `l`. -/
def flagL (l : LIx) : Fin 25 → ℝ := fun p => (zz p l : ℝ)

theorem flagL_tot (l : LIx) : totL (flagL l) = 20 := by
  have h := line_dot l l
  simp only [ite_true] at h
  have h01 (p : Fin 25) : zz p l * zz p l = zz p l := by
    unfold zz; split <;> simp
  simp only [h01] at h
  unfold totL flagL
  exact_mod_cast h

theorem gramL (l m : LIx) :
    inner ℝ (embedL (flagL l)) (embedL (flagL m)) =
      (if l = m then 5 else 0) - (if l.1 = m.1 then 1 else 0) + 1 / 6 := by
  rw [inner_embedL, flagL_tot, flagL_tot]
  have h : (∑ p, flagL l p * flagL m p) =
      if l = m then (20 : ℝ) else if l.1 = m.1 then 15 else 16 := by
    unfold flagL
    exact_mod_cast line_dot l m
  rw [h]
  by_cases he : l = m
  · subst m
    norm_num
  · by_cases hg : l.1 = m.1 <;> simp [he, hg] <;> norm_num

set_option maxHeartbeats 1000000 in
theorem frame_upperL (b : VL) :
    (∑ l, inner ℝ (embedL (flagL l)) b ^ 2) ≤ 5 * ‖b‖ ^ 2 := by
  let a : LIx → ℝ := fun l => inner ℝ (embedL (flagL l)) b
  let v : VL := ∑ l, a l • embedL (flagL l)
  change (∑ l, a l ^ 2) ≤ 5 * ‖b‖ ^ 2
  have hv : ‖v‖ ^ 2 ≤ 5 * ∑ l, a l ^ 2 := by
    rw [← real_inner_self_eq_norm_sq]
    have he : inner ℝ v v =
        5 * (∑ l, a l ^ 2) - (∑ k, bs a k ^ 2) + (tot a) ^ 2 / 6 := by
      dsimp only [v]
      simp only [sum_inner, inner_sum, real_inner_smul_left, real_inner_smul_right, gramL]
      have hterm (i j : LIx) :
          a i * (a j * ((if j = i then 5 else 0) -
              (if j.1 = i.1 then 1 else 0) + 1 / 6)) =
          (if i = j then 5 * a i ^ 2 else 0) -
          (if i.1 = j.1 then a i * a j else 0) + a i * a j / 6 := by
        by_cases h : i = j
        · subst j
          simp
          ring
        · by_cases h' : i.1 = j.1 <;> simp [h, h', Ne.symm h, eq_comm] <;> ring
      simp only [hterm, Finset.sum_add_distrib, Finset.sum_sub_distrib, Finset.sum_ite_eq,
        Finset.mem_univ, ite_true]
      rw [block_dot]
      simp only [← Finset.mul_sum, ← Finset.sum_div, ← Finset.sum_mul, tot, pow_two]
    rw [he]
    have hc := Finset.sum_mul_sq_le_sq_mul_sq (Finset.univ : Finset (Fin 6))
      (bs a) (fun _ => (1 : ℝ))
    simp only [mul_one, one_pow, Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul, mul_one] at hc
    rw [tot_blocks]
    norm_num at hc
    linarith
  have hvb : inner ℝ v b = ∑ l, a l ^ 2 := by
    simp only [v, sum_inner, real_inner_smul_left, pow_two]
    rfl
  have hc := real_inner_mul_inner_self_le v b
  rw [hvb, real_inner_self_eq_norm_sq, real_inner_self_eq_norm_sq] at hc
  have hc' := hc.trans (mul_le_mul_of_nonneg_right hv (sq_nonneg _))
  have hn : 0 ≤ ∑ l, a l ^ 2 := Finset.sum_nonneg (fun _ _ => sq_nonneg _)
  nlinarith

set_option maxHeartbeats 1000000 in
/-- Lines: any subspace of dimension at most 14 leaves a squared residual of at least 55. -/
theorem frame_lowerL (U : Submodule ℝ VL) (hd : Module.finrank ℝ U ≤ 14)
    (x : LIx → VL) (hx : ∀ l, x l ∈ U) :
    (55 : ℝ) ≤ ∑ l, ‖embedL (flagL l) - x l‖ ^ 2 := by
  let b := stdOrthonormalBasis ℝ U
  let v : LIx → VL := fun l => embedL (flagL l)
  have hpt (i : LIx) : (25 / 6 : ℝ) -
      (∑ j, inner ℝ (v i) (↑(b j) : VL) ^ 2) ≤ ‖v i - x i‖ ^ 2 := by
    let p := U.starProjection (v i)
    have hp : p ∈ U := (U.orthogonalProjectionOnto (v i)).property
    have ho : inner ℝ (v i - p) p = 0 := U.starProjection_inner_eq_zero _ _ hp
    have hvp : inner ℝ (v i) p = ‖p‖ ^ 2 := by
      rw [inner_sub_left, real_inner_self_eq_norm_sq] at ho
      linarith
    have hs : (∑ j, inner ℝ (v i) (↑(b j) : VL) ^ 2) = ‖p‖ ^ 2 := by
      have hh := b.sum_sq_norm_inner_right (U.orthogonalProjectionOnto (v i))
      convert hh using 1
      apply Finset.sum_congr rfl
      intro j _
      rw [Real.norm_eq_abs, sq_abs]
      change inner ℝ (v i) (↑(b j) : VL) ^ 2 = inner ℝ (↑(b j) : VL) p ^ 2
      rw [show inner ℝ (↑(b j) : VL) p = inner ℝ p (↑(b j) : VL) from real_inner_comm _ _]
      have hh := U.starProjection_inner_eq_zero (v i) (↑(b j) : VL) (b j).property
      rw [inner_sub_left] at hh
      rw [show inner ℝ (v i) (↑(b j) : VL) = inner ℝ p (↑(b j) : VL) by linarith]
      rfl
    have hn : ‖v i‖ ^ 2 = 25 / 6 := by
      change ‖embedL (flagL i)‖ ^ 2 = _
      rw [← real_inner_self_eq_norm_sq, gramL]
      norm_num
    have he : ‖v i - p‖ ^ 2 = 25 / 6 - ‖p‖ ^ 2 := by
      rw [norm_sub_sq_real, hn, hvp]
      ring
    rw [hs, ← he]
    apply pow_le_pow_left₀ (norm_nonneg _) _ 2
    rw [show ‖v i - p‖ = ⨅ y : U, ‖v i - (↑y : VL)‖ from Submodule.starProjection_minimal _]
    exact ciInf_le ⟨0, by rintro _ ⟨_, rfl⟩; positivity⟩ (⟨x i, hx i⟩ : U)
  have hsub : (∑ i, ((25 / 6 : ℝ) - ∑ j, inner ℝ (v i) (↑(b j) : VL) ^ 2)) ≤
      ∑ i, ‖v i - x i‖ ^ 2 := Finset.sum_le_sum (fun i _ => hpt i)
  rw [Finset.sum_sub_distrib, Finset.sum_comm (f := fun i j => inner ℝ (v i) (↑(b j) : VL) ^ 2)] at hsub
  have hu : (∑ j, ∑ i, inner ℝ (v i) (↑(b j) : VL) ^ 2) ≤
      ∑ j : Fin (Module.finrank ℝ U), (5 : ℝ) := by
    apply Finset.sum_le_sum
    intro j _
    have hb : ‖(↑(b j) : VL)‖ = 1 := b.orthonormal.norm_eq_one j
    simpa [v, hb] using frame_upperL (↑(b j) : VL)
  simp only [Finset.sum_const, Finset.card_univ, Fintype.card_fin, Fintype.card_prod, nsmul_eq_mul] at hsub hu
  have hd' : (Module.finrank ℝ U : ℝ) ≤ 14 := by exact_mod_cast hd
  norm_num at hsub
  linarith

/-! ## Stage 2: from a cover to scores per point and per line

A cover by 14 rectangles (`R k` points, `C k` lines) has rank at most 14 on each side. Fitting each point's row of
multiplicities by its best multiple inside that rank-14 space, the frame bound of stage 1 becomes
`55 ≤ ∑ p, scoreP E q S` (points) and `55 ≤ ∑ l, scoreL F q` (lines), where for one point or line `E` / `F` is its
excess (total multiplicity minus its number of zeros), `q` the sum of squared cell excesses, and (points only) `S` the
sum over the 6 directions of the squared excess per direction. Keeping `S` is the class-aware point bound: any lower
bound on `S` gives an upper bound on the score (`scoreP_anti`); with the Cauchy–Schwarz bound `S ≥ E²/6` the score is
`(2880 q − 120 E²) / (2880 + 240 E + 576 q − 19 E²)` (`point_bound_row`, `gRow_eq`).
Adapted from michaelreaton's `row_error_bound` (L-meta-171528).
-/

theorem zz_cases (p : Fin 25) (l : LIx) : zz p l = 0 ∨ zz p l = 1 := by
  unfold zz
  split <;> simp

section Cover

variable (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx)

/-- How many rectangles contain the cell (p, l). -/
def mult (p : Fin 25) (l : LIx) : ℕ := (Finset.univ.filter (fun k => p ∈ R k ∧ l ∈ C k)).card

/-- The rectangles are all-zero and cover every zero. -/
def GoodCover : Prop := ∀ p l, 0 < mult R C p l ↔ zz p l = 1

def ex (p : Fin 25) (l : LIx) : ℕ := mult R C p l - zz p l

def EP (p : Fin 25) : ℕ := ∑ l, ex R C p l
def qP (p : Fin 25) : ℕ := ∑ l, ex R C p l * ex R C p l
def SP (p : Fin 25) : ℕ := ∑ d : Fin 6, (∑ c : Fin 5, ex R C p (d,c)) ^ 2
def FL (l : LIx) : ℕ := ∑ p, ex R C p l
def qL (l : LIx) : ℕ := ∑ p, ex R C p l * ex R C p l

noncomputable def zP (p : Fin 25) : LIx → ℝ := fun l => (ex R C p l : ℝ)
noncomputable def zL (l : LIx) : Fin 25 → ℝ := fun p => (ex R C p l : ℝ)

variable {R C}

theorem mult_split (hc : GoodCover R C) (p : Fin 25) (l : LIx) :
    mult R C p l = zz p l + ex R C p l := by
  unfold ex
  rcases zz_cases p l with h | h
  · have h0 : ¬ 0 < mult R C p l := fun hp => by have := (hc p l).mp hp; omega
    omega
  · have := (hc p l).mpr h
    omega

theorem ex_support (hc : GoodCover R C) (p : Fin 25) (l : LIx) (h : zz p l = 0) : ex R C p l = 0 := by
  have h0 : ¬ 0 < mult R C p l := fun hp => by have := (hc p l).mp hp; omega
  unfold ex
  omega

theorem zz_mul_ex (hc : GoodCover R C) (p : Fin 25) (l : LIx) :
    (zz p l : ℝ) * (ex R C p l : ℝ) = (ex R C p l : ℝ) := by
  rcases zz_cases p l with h | h
  · simp [h, ex_support hc p l h]
  · simp [h]

end Cover

/-! ### Points -/

noncomputable def dP (E q S : ℝ) : ℝ := 5 + 5 * E / 12 + q - S / 5 + E ^ 2 / 2880

noncomputable def scoreP (E q S : ℝ) : ℝ :=
  (14400 * q - 2880 * S - 120 * E ^ 2) / (14400 + 1200 * E + 2880 * q - 576 * S + E ^ 2)

theorem scoreP_eq {E q S : ℝ} (h : dP E q S ≠ 0) :
    5 - (5 + 5 * E / 24) ^ 2 / dP E q S = scoreP E q S := by
  have hD : (14400 + 1200 * E + 2880 * q - 576 * S + E ^ 2) = 2880 * dP E q S := by unfold dP; ring
  rw [scoreP, hD]
  field_simp
  unfold dP
  ring

/-- The class-aware point bound: a lower bound `S'` on the per-direction sum `S` bounds the score from above. -/
theorem scoreP_anti {E q S S' : ℝ} (hS : S' ≤ S) (hpos : 0 < dP E q S) :
    scoreP E q S ≤ scoreP E q S' := by
  have hle : dP E q S ≤ dP E q S' := by unfold dP; linarith
  have hpos' : 0 < dP E q S' := lt_of_lt_of_le hpos hle
  rw [← scoreP_eq hpos.ne', ← scoreP_eq hpos'.ne']
  have := div_le_div_of_nonneg_left (sq_nonneg (5 + 5 * E / 24)) hpos hle
  linarith

theorem gRow_eq (E q : ℝ) :
    scoreP E q (E ^ 2 / 6) = (2880 * q - 120 * E ^ 2) / (2880 + 240 * E + 576 * q - 19 * E ^ 2) := by
  unfold scoreP
  rw [show 14400 * q - 2880 * (E ^ 2 / 6) - 120 * E ^ 2 = 5 * (2880 * q - 120 * E ^ 2) by ring,
    show 14400 + 1200 * E + 2880 * q - 576 * (E ^ 2 / 6) + E ^ 2 =
      5 * (2880 + 240 * E + 576 * q - 19 * E ^ 2) by ring]
  exact mul_div_mul_left _ _ (by norm_num)

theorem fit_eq (n c d : ℝ) (hd : d ≠ 0) : n - 2 * (c / d * c) + (c / d) ^ 2 * d = n - c ^ 2 / d := by
  field_simp
  ring

section PointSide

variable {R : Fin 14 → Finset (Fin 25)} {C : Fin 14 → Finset LIx}

theorem tot_zP (p : Fin 25) : tot (zP R C p) = (EP R C p : ℝ) := by
  simp only [tot, zP, EP, Nat.cast_sum]

theorem sq_zP (p : Fin 25) : (∑ l, zP R C p l * zP R C p l) = (qP R C p : ℝ) := by
  simp only [zP, qP, Nat.cast_sum, Nat.cast_mul]

theorem bs_sq_zP (p : Fin 25) : (∑ d, bs (zP R C p) d * bs (zP R C p) d) = (SP R C p : ℝ) := by
  simp only [bs, zP, SP, Nat.cast_sum, Nat.cast_mul, pow_two]

theorem inner_flag_zP (hc : GoodCover R C) (p : Fin 25) :
    inner ℝ (embedP (flagP p)) (embedP (zP R C p)) = 5 * (EP R C p : ℝ) / 24 := by
  rw [inner_embedP, flagP_tot]
  have h1 : (∑ l, flagP p l * zP R C p l) = tot (zP R C p) := by
    unfold tot
    exact Finset.sum_congr rfl (fun l _ => by simpa [flagP, zP] using zz_mul_ex hc p l)
  have h2 : (∑ d, bs (flagP p) d * bs (zP R C p) d) = 4 * tot (zP R C p) := by
    simp only [flagP_block, ← Finset.mul_sum, ← tot_blocks]
  rw [h1, h2, tot_zP]
  ring

theorem norm_zP (p : Fin 25) :
    ‖embedP (zP R C p)‖ ^ 2 = (qP R C p : ℝ) - (SP R C p : ℝ) / 5 + (EP R C p : ℝ) ^ 2 / 2880 := by
  rw [← real_inner_self_eq_norm_sq, inner_embedP, sq_zP, bs_sq_zP, tot_zP]
  ring

theorem mP_split (hc : GoodCover R C) (p : Fin 25) :
    (fun l => (mult R C p l : ℝ)) = flagP p + zP R C p := by
  ext l
  simp only [flagP, zP, Pi.add_apply]
  exact_mod_cast mult_split hc p l

theorem dP_ge (p : Fin 25) : 5 ≤ dP (EP R C p) (qP R C p) (SP R C p) := by
  have h1 := norm_zP (R := R) (C := C) p
  have h2 : 0 ≤ ‖embedP (zP R C p)‖ ^ 2 := sq_nonneg _
  have h3 : (0 : ℝ) ≤ (EP R C p : ℝ) := by positivity
  unfold dP
  linarith

theorem SP_ge (p : Fin 25) : (EP R C p : ℝ) ^ 2 / 6 ≤ (SP R C p : ℝ) := by
  have hc := Finset.sum_mul_sq_le_sq_mul_sq (Finset.univ : Finset (Fin 6)) (bs (zP R C p)) (fun _ => (1 : ℝ))
  simp only [mul_one, one_pow, Finset.sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul] at hc
  rw [← tot_zP, tot_blocks, ← bs_sq_zP]
  simp only [← pow_two] at *
  norm_num at hc
  linarith

end PointSide

set_option maxHeartbeats 4000000 in
/-- Points: the frame bound of stage 1, in terms of each point's excess `E`, `q` and per-direction sum `S`. -/
theorem point_bound (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C) :
    (55 : ℝ) ≤ ∑ p, scoreP (EP R C p) (qP R C p) (SP R C p) := by
  let g : Fin 14 → VP := fun k => embedP (fun l => if l ∈ C k then 1 else 0)
  let U := Submodule.span ℝ (Set.range g)
  let m : Fin 25 → LIx → ℝ := fun p l => (mult R C p l : ℝ)
  let d : Fin 25 → ℝ := fun p => dP (EP R C p) (qP R C p) (SP R C p)
  let a : Fin 25 → ℝ := fun p => (5 + 5 * (EP R C p : ℝ) / 24) / d p
  have hd : Module.finrank ℝ U ≤ 14 := by
    have := finrank_span_le_card (R := ℝ) (Set.range g)
    have hn := Fintype.card_range_le g
    rw [Set.toFinset_card] at this
    exact this.trans (by simpa using hn)
  have hm (p : Fin 25) : embedP (m p) ∈ U := by
    have he : embedP (m p) = ∑ k ∈ Finset.univ.filter (fun k : Fin 14 => p ∈ R k), g k := by
      rw [← map_sum]
      congr 1
      ext l
      simp only [m, mult, Finset.card_filter, Finset.sum_apply, Finset.sum_filter, Nat.cast_sum]
      apply Finset.sum_congr rfl
      intro k _
      by_cases hi : p ∈ R k <;> by_cases hj : l ∈ C k <;> simp only [hi, hj, and_true, and_false, ite_true, ite_false, Nat.cast_one, Nat.cast_zero]
    rw [he]
    exact U.sum_mem (fun k _ => Submodule.subset_span (Set.mem_range_self k))
  refine (frame_lowerP U hd (fun p => a p • embedP (m p)) (fun p => U.smul_mem _ (hm p))).trans ?_
  apply Finset.sum_le_sum
  intro p _
  have hv : ‖embedP (flagP p)‖ ^ 2 = 5 := by
    rw [← real_inner_self_eq_norm_sq, gramP]
    simp
  have hms : m p = flagP p + zP R C p := mP_split hc p
  have hw : ‖embedP (m p)‖ ^ 2 = d p := by
    rw [hms, map_add, norm_add_sq_real, hv, inner_flag_zP hc p, norm_zP]
    simp only [d, dP]
    ring
  have hib : inner ℝ (embedP (flagP p)) (embedP (m p)) = 5 + 5 * (EP R C p : ℝ) / 24 := by
    rw [hms, map_add, inner_add_right, real_inner_self_eq_norm_sq, hv, inner_flag_zP hc p]
  have hdpos : 0 < d p := lt_of_lt_of_le (by norm_num) (dP_ge p)
  apply le_of_eq
  rw [norm_sub_sq_real, real_inner_smul_right, norm_smul, Real.norm_eq_abs, mul_pow, sq_abs, hv, hib, hw]
  rw [← scoreP_eq hdpos.ne']
  exact fit_eq 5 (5 + 5 * (EP R C p : ℝ) / 24) (d p) hdpos.ne'

/-- Points, with the Cauchy–Schwarz bound `S ≥ E²/6` (the score `g_row` of the frame notes). -/
theorem point_bound_row (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C) :
    (55 : ℝ) ≤ ∑ p, scoreP (EP R C p) (qP R C p) ((EP R C p : ℝ) ^ 2 / 6) :=
  (point_bound R C hc).trans (Finset.sum_le_sum fun p _ =>
    scoreP_anti (SP_ge p) (lt_of_lt_of_le (by norm_num) (dP_ge p)))

/-! ### Lines -/

noncomputable def dL (F q : ℝ) : ℝ := 25 / 6 + 5 * F / 12 + q - 19 * F ^ 2 / 480

noncomputable def scoreL (F q : ℝ) : ℝ := (12000 * q - 600 * F ^ 2) / (12000 + 1200 * F + 2880 * q - 114 * F ^ 2)

theorem scoreL_eq {F q : ℝ} (h : dL F q ≠ 0) :
    25 / 6 - (25 / 6 + 5 * F / 24) ^ 2 / dL F q = scoreL F q := by
  have hD : (12000 + 1200 * F + 2880 * q - 114 * F ^ 2) = 2880 * dL F q := by unfold dL; ring
  rw [scoreL, hD]
  field_simp
  unfold dL
  ring

section LineSide

variable {R : Fin 14 → Finset (Fin 25)} {C : Fin 14 → Finset LIx}

theorem tot_zL (l : LIx) : totL (zL R C l) = (FL R C l : ℝ) := by
  simp only [totL, zL, FL, Nat.cast_sum]

theorem sq_zL (l : LIx) : (∑ p, zL R C l p * zL R C l p) = (qL R C l : ℝ) := by
  simp only [zL, qL, Nat.cast_sum, Nat.cast_mul]

theorem inner_flag_zL (hc : GoodCover R C) (l : LIx) :
    inner ℝ (embedL (flagL l)) (embedL (zL R C l)) = 5 * (FL R C l : ℝ) / 24 := by
  rw [inner_embedL, flagL_tot]
  have h1 : (∑ p, flagL l p * zL R C l p) = totL (zL R C l) := by
    unfold totL
    exact Finset.sum_congr rfl (fun p _ => by simpa [flagL, zL] using zz_mul_ex hc p l)
  rw [h1, tot_zL]
  ring

theorem norm_zL (l : LIx) :
    ‖embedL (zL R C l)‖ ^ 2 = (qL R C l : ℝ) - (FL R C l : ℝ) ^ 2 / 25 + (FL R C l : ℝ) ^ 2 / 2400 := by
  rw [← real_inner_self_eq_norm_sq, inner_embedL, sq_zL, tot_zL]
  ring

theorem mL_split (hc : GoodCover R C) (l : LIx) :
    (fun p => (mult R C p l : ℝ)) = flagL l + zL R C l := by
  ext p
  simp only [flagL, zL, Pi.add_apply]
  exact_mod_cast mult_split hc p l

theorem dL_ge (l : LIx) : 25 / 6 ≤ dL (FL R C l) (qL R C l) := by
  have h1 := norm_zL (R := R) (C := C) l
  have h2 : 0 ≤ ‖embedL (zL R C l)‖ ^ 2 := sq_nonneg _
  have h3 : (0 : ℝ) ≤ (FL R C l : ℝ) := by positivity
  unfold dL
  nlinarith

end LineSide

set_option maxHeartbeats 4000000 in
/-- Lines: the frame bound of stage 1, in terms of each line's excess `F` and `q` (the score `g_col`). -/
theorem line_bound (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C) :
    (55 : ℝ) ≤ ∑ l, scoreL (FL R C l) (qL R C l) := by
  let g : Fin 14 → VL := fun k => embedL (fun p => if p ∈ R k then 1 else 0)
  let U := Submodule.span ℝ (Set.range g)
  let m : LIx → Fin 25 → ℝ := fun l p => (mult R C p l : ℝ)
  let d : LIx → ℝ := fun l => dL (FL R C l) (qL R C l)
  let a : LIx → ℝ := fun l => (25 / 6 + 5 * (FL R C l : ℝ) / 24) / d l
  have hd : Module.finrank ℝ U ≤ 14 := by
    have := finrank_span_le_card (R := ℝ) (Set.range g)
    have hn := Fintype.card_range_le g
    rw [Set.toFinset_card] at this
    exact this.trans (by simpa using hn)
  have hm (l : LIx) : embedL (m l) ∈ U := by
    have he : embedL (m l) = ∑ k ∈ Finset.univ.filter (fun k : Fin 14 => l ∈ C k), g k := by
      rw [← map_sum]
      congr 1
      ext p
      simp only [m, mult, Finset.card_filter, Finset.sum_apply, Finset.sum_filter, Nat.cast_sum]
      apply Finset.sum_congr rfl
      intro k _
      by_cases hi : p ∈ R k <;> by_cases hj : l ∈ C k <;> simp only [hi, hj, and_true, and_false, ite_true, ite_false, Nat.cast_one, Nat.cast_zero]
    rw [he]
    exact U.sum_mem (fun k _ => Submodule.subset_span (Set.mem_range_self k))
  refine (frame_lowerL U hd (fun l => a l • embedL (m l)) (fun l => U.smul_mem _ (hm l))).trans ?_
  apply Finset.sum_le_sum
  intro l _
  have hv : ‖embedL (flagL l)‖ ^ 2 = 25 / 6 := by
    rw [← real_inner_self_eq_norm_sq, gramL]
    norm_num
  have hms : m l = flagL l + zL R C l := mL_split hc l
  have hw : ‖embedL (m l)‖ ^ 2 = d l := by
    rw [hms, map_add, norm_add_sq_real, hv, inner_flag_zL hc l, norm_zL]
    simp only [d, dL]
    ring
  have hib : inner ℝ (embedL (flagL l)) (embedL (m l)) = 25 / 6 + 5 * (FL R C l : ℝ) / 24 := by
    rw [hms, map_add, inner_add_right, real_inner_self_eq_norm_sq, hv, inner_flag_zL hc l]
  have hdpos : 0 < d l := lt_of_lt_of_le (by norm_num) (dL_ge l)
  apply le_of_eq
  rw [norm_sub_sq_real, real_inner_smul_right, norm_smul, Real.norm_eq_abs, mul_pow, sq_abs, hv, hib, hw]
  rw [← scoreL_eq hdpos.ne']
  exact fit_eq (25 / 6) (25 / 6 + 5 * (FL R C l : ℝ) / 24) (d l) hdpos.ne'

/-! ## Stage 3: monotonicity, linear bounds, total excess and the excess caps

* `scoreP_mono_q`, `scoreL_mono_q`: scores grow with `q`; since `q ≤ E²`, each score is at most its value at `q = E²`.
* `rowLin`, `colLin`: at `q = E²` the scores are at most `(1380/1397) E` and `(950/1061) F` for every natural `E`, `F`
  (equality at 2; the frame notes §3).
* `excess_total`: the total area of the 14 rectangles is 600 plus the total excess, on both sides.
* `point_cap`, `line_cap`: if the total excess is at most `xmax` and a finite integer test `capOKP` / `capOKL` passes,
  no point has excess above `emax` (no line, for lines). For area ≤ 48: total area ≤ 672, so excess ≤ 72, and the caps
  are 21 (points) and 14 (lines), both tight (`caps48`; the frame notes §4).
-/

theorem scoreP_mono_q {E q q' S : ℝ} (hq : q ≤ q') (hpos : 0 < dP E q S) :
    scoreP E q S ≤ scoreP E q' S := by
  have hle : dP E q S ≤ dP E q' S := by unfold dP; linarith
  have hpos' : 0 < dP E q' S := lt_of_lt_of_le hpos hle
  rw [← scoreP_eq hpos.ne', ← scoreP_eq hpos'.ne']
  have := div_le_div_of_nonneg_left (sq_nonneg (5 + 5 * E / 24)) hpos hle
  linarith

theorem scoreL_mono_q {F q q' : ℝ} (hq : q ≤ q') (hpos : 0 < dL F q) :
    scoreL F q ≤ scoreL F q' := by
  have hle : dL F q ≤ dL F q' := by unfold dL; linarith
  have hpos' : 0 < dL F q' := lt_of_lt_of_le hpos hle
  rw [← scoreL_eq hpos.ne', ← scoreL_eq hpos'.ne']
  have := div_le_div_of_nonneg_left (sq_nonneg (25 / 6 + 5 * F / 24)) hpos hle
  linarith

theorem rowLin (e : ℕ) : scoreP e ((e : ℝ) ^ 2) ((e : ℝ) ^ 2 / 6) ≤ 1380 / 1397 * e := by
  rw [gRow_eq]
  have he : (0 : ℝ) ≤ e := by positivity
  have hD : (0 : ℝ) < 2880 + 240 * e + 576 * (e : ℝ) ^ 2 - 19 * (e : ℝ) ^ 2 := by nlinarith
  rw [div_le_iff₀ hD]
  have key : 0 ≤ ((e : ℝ) - 2) * (557 * e - 1440) := by
    rcases Nat.lt_or_ge e 3 with h | h
    · have h2 : (e : ℝ) ≤ 2 := by exact_mod_cast Nat.lt_succ_iff.mp h
      nlinarith
    · have h3 : (3 : ℝ) ≤ e := by exact_mod_cast h
      nlinarith
  nlinarith [mul_nonneg he key]

theorem colLin (e : ℕ) : scoreL e ((e : ℝ) ^ 2) ≤ 950 / 1061 * e := by
  unfold scoreL
  have he : (0 : ℝ) ≤ e := by positivity
  have hD : (0 : ℝ) < 12000 + 1200 * e + 2880 * (e : ℝ) ^ 2 - 114 * (e : ℝ) ^ 2 := by nlinarith
  rw [div_le_iff₀ hD]
  have key : 0 ≤ ((e : ℝ) - 2) * (2766 * e - 6000) := by
    rcases Nat.lt_or_ge e 3 with h | h
    · have h2 : (e : ℝ) ≤ 2 := by exact_mod_cast Nat.lt_succ_iff.mp h
      nlinarith
    · have h3 : (3 : ℝ) ≤ e := by exact_mod_cast h
      nlinarith
  nlinarith [mul_nonneg he key]

theorem sum_sq_le_sq_sum {ι : Type*} [Fintype ι] (x : ι → ℝ) (hx : ∀ i, 0 ≤ x i) :
    (∑ i, x i * x i) ≤ (∑ i, x i) ^ 2 := by
  rw [pow_two, Finset.sum_mul]
  refine Finset.sum_le_sum (fun i _ => ?_)
  exact mul_le_mul_of_nonneg_left (Finset.single_le_sum (fun j _ => hx j) (Finset.mem_univ i)) (hx i)

section Caps

variable {R : Fin 14 → Finset (Fin 25)} {C : Fin 14 → Finset LIx}

theorem qP_le (p : Fin 25) : (qP R C p : ℝ) ≤ (EP R C p : ℝ) ^ 2 := by
  rw [← sq_zP, ← tot_zP]
  exact sum_sq_le_sq_sum _ (fun l => by simp only [zP]; positivity)

theorem qL_le (l : LIx) : (qL R C l : ℝ) ≤ (FL R C l : ℝ) ^ 2 := by
  rw [← sq_zL, ← tot_zL]
  exact sum_sq_le_sq_sum _ (fun p => by simp only [zL]; positivity)

theorem dP_row_pos (p : Fin 25) : 0 < dP (EP R C p) (qP R C p) ((EP R C p : ℝ) ^ 2 / 6) := by
  have h1 := dP_ge (R := R) (C := C) p
  have h2 := SP_ge (R := R) (C := C) p
  unfold dP at *
  linarith

/-- A point's score is at most its value at `q = E²`. -/
theorem point_score_top (p : Fin 25) :
    scoreP (EP R C p) (qP R C p) ((EP R C p : ℝ) ^ 2 / 6) ≤
      scoreP (EP R C p) ((EP R C p : ℝ) ^ 2) ((EP R C p : ℝ) ^ 2 / 6) :=
  scoreP_mono_q (qP_le p) (dP_row_pos p)

theorem point_score_lin (p : Fin 25) :
    scoreP (EP R C p) (qP R C p) ((EP R C p : ℝ) ^ 2 / 6) ≤ 1380 / 1397 * (EP R C p : ℝ) :=
  (point_score_top p).trans (rowLin _)

theorem line_score_top (l : LIx) :
    scoreL (FL R C l) (qL R C l) ≤ scoreL (FL R C l) ((FL R C l : ℝ) ^ 2) :=
  scoreL_mono_q (qL_le l) (lt_of_lt_of_le (by norm_num) (dL_ge l))

theorem line_score_lin (l : LIx) : scoreL (FL R C l) (qL R C l) ≤ 950 / 1061 * (FL R C l : ℝ) :=
  (line_score_top l).trans (colLin _)

theorem sum_FL_eq : (∑ l, FL R C l) = ∑ p, EP R C p := by
  unfold FL EP
  exact Finset.sum_comm

end Caps

theorem point_zeros (p : Fin 25) : (∑ l : LIx, zz p l) = 24 := by
  rw [Fintype.sum_prod_type]
  simp [point_block]

/-- The total area of the 14 rectangles is 600 plus the total excess. -/
theorem excess_total (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C) :
    (∑ k, (R k).card * (C k).card) = 600 + ∑ p, EP R C p := by
  have h (p : Fin 25) : (∑ l, mult R C p l) = 24 + EP R C p := by
    simp_rw [mult_split hc p, Finset.sum_add_distrib, point_zeros, EP]
  have hh : (∑ p, ∑ l, mult R C p l) = ∑ k, (R k).card * (C k).card := by
    simp only [mult, Finset.card_filter]
    rw [Finset.sum_comm (f := fun p l => _)]
    simp_rw [Finset.sum_comm (s := (Finset.univ : Finset (Fin 25)))]
    rw [Finset.sum_comm]
    apply Finset.sum_congr rfl
    intro k _
    have e1 : (∑ p : Fin 25, ∑ l : LIx, if p ∈ R k ∧ l ∈ C k then 1 else 0) =
        ∑ p : Fin 25, if p ∈ R k then (C k).card else 0 := by
      apply Finset.sum_congr rfl
      intro p _
      by_cases hp : p ∈ R k
      · simp only [hp, true_and]
        rw [← Finset.card_filter]
        simp
      · simp [hp]
    rw [Finset.sum_comm]
    rw [e1, ← Finset.sum_filter]
    simp
  rw [← hh]
  simp_rw [h, Finset.sum_add_distrib, Finset.sum_const, Finset.card_univ, Fintype.card_fin, smul_eq_mul]

/-! ### The cap tests (finite, integer) and the caps -/

def capOKP (xmax emax : ℕ) : Bool :=
  (List.range (xmax + 1)).all fun e => decide (e ≤ emax) ||
    decide (1397 * 2760 * e ^ 2 + 1380 * (xmax - e) * (2880 + 240 * e + 557 * e ^ 2) <
      55 * 1397 * (2880 + 240 * e + 557 * e ^ 2))

def capOKL (xmax emax : ℕ) : Bool :=
  (List.range (xmax + 1)).all fun e => decide (e ≤ emax) ||
    decide (1061 * 11400 * e ^ 2 + 950 * (xmax - e) * (12000 + 1200 * e + 2766 * e ^ 2) <
      55 * 1061 * (12000 + 1200 * e + 2766 * e ^ 2))

theorem capOKP_sound {xmax emax : ℕ} (h : capOKP xmax emax = true) (e : ℕ) (he : emax < e) (hx : e ≤ xmax) :
    scoreP e ((e : ℝ) ^ 2) ((e : ℝ) ^ 2 / 6) + 1380 / 1397 * ((xmax : ℝ) - e) < 55 := by
  simp only [capOKP, List.all_eq_true, List.mem_range, Bool.or_eq_true, decide_eq_true_eq] at h
  have hh := (h e (by omega)).resolve_left (by omega)
  have hr : (1397 * 2760 * (e : ℝ) ^ 2 + 1380 * ((xmax : ℝ) - e) * (2880 + 240 * e + 557 * (e : ℝ) ^ 2)) <
      55 * 1397 * (2880 + 240 * e + 557 * (e : ℝ) ^ 2) := by
    have := (Nat.cast_lt (α := ℝ)).mpr hh
    push_cast [Nat.cast_sub hx] at this
    linarith
  rw [gRow_eq]
  have hD : (0 : ℝ) < 2880 + 240 * e + 576 * (e : ℝ) ^ 2 - 19 * (e : ℝ) ^ 2 := by nlinarith [sq_nonneg (e : ℝ)]
  have hq : (2880 * (e : ℝ) ^ 2 - 120 * (e : ℝ) ^ 2) / (2880 + 240 * e + 576 * (e : ℝ) ^ 2 - 19 * (e : ℝ) ^ 2) =
      2760 * (e : ℝ) ^ 2 / (2880 + 240 * e + 557 * (e : ℝ) ^ 2) := by ring_nf
  have hD' : (0 : ℝ) < 2880 + 240 * e + 557 * (e : ℝ) ^ 2 := by nlinarith [sq_nonneg (e : ℝ)]
  rw [hq, div_add' _ _ _ hD'.ne', div_lt_iff₀ hD']
  nlinarith

theorem capOKL_sound {xmax emax : ℕ} (h : capOKL xmax emax = true) (e : ℕ) (he : emax < e) (hx : e ≤ xmax) :
    scoreL e ((e : ℝ) ^ 2) + 950 / 1061 * ((xmax : ℝ) - e) < 55 := by
  simp only [capOKL, List.all_eq_true, List.mem_range, Bool.or_eq_true, decide_eq_true_eq] at h
  have hh := (h e (by omega)).resolve_left (by omega)
  have hr : (1061 * 11400 * (e : ℝ) ^ 2 + 950 * ((xmax : ℝ) - e) * (12000 + 1200 * e + 2766 * (e : ℝ) ^ 2)) <
      55 * 1061 * (12000 + 1200 * e + 2766 * (e : ℝ) ^ 2) := by
    have := (Nat.cast_lt (α := ℝ)).mpr hh
    push_cast [Nat.cast_sub hx] at this
    linarith
  unfold scoreL
  have hq : (12000 * (e : ℝ) ^ 2 - 600 * (e : ℝ) ^ 2) / (12000 + 1200 * e + 2880 * (e : ℝ) ^ 2 - 114 * (e : ℝ) ^ 2) =
      11400 * (e : ℝ) ^ 2 / (12000 + 1200 * e + 2766 * (e : ℝ) ^ 2) := by ring_nf
  have hD' : (0 : ℝ) < 12000 + 1200 * e + 2766 * (e : ℝ) ^ 2 := by nlinarith [sq_nonneg (e : ℝ)]
  rw [hq, div_add' _ _ _ hD'.ne', div_lt_iff₀ hD']
  nlinarith

/-- Points: with total excess at most `xmax` and the cap test passed, every point has excess at most `emax`. -/
theorem point_cap (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C)
    {xmax emax : ℕ} (hX : (∑ p, EP R C p) ≤ xmax) (hok : capOKP xmax emax = true) :
    ∀ p, EP R C p ≤ emax := by
  intro p0
  by_contra hle
  have hlt : emax < EP R C p0 := Nat.lt_of_not_le hle
  have hE0 : EP R C p0 ≤ xmax :=
    (Finset.single_le_sum (f := fun p => EP R C p) (fun _ _ => Nat.zero_le _) (Finset.mem_univ p0)).trans hX
  have hsum := point_bound_row R C hc
  have hsplit := Finset.add_sum_erase Finset.univ
    (fun p => scoreP (EP R C p) (qP R C p) ((EP R C p : ℝ) ^ 2 / 6)) (Finset.mem_univ p0)
  have hsplitE := Finset.add_sum_erase Finset.univ (fun p => (EP R C p : ℝ)) (Finset.mem_univ p0)
  have h2 : (∑ p ∈ Finset.univ.erase p0, scoreP (EP R C p) (qP R C p) ((EP R C p : ℝ) ^ 2 / 6)) ≤
      ∑ p ∈ Finset.univ.erase p0, 1380 / 1397 * (EP R C p : ℝ) :=
    Finset.sum_le_sum (fun p _ => point_score_lin p)
  rw [← Finset.mul_sum] at h2
  have h4 : (∑ p, (EP R C p : ℝ)) ≤ xmax := by exact_mod_cast hX
  have h5 := capOKP_sound hok (EP R C p0) hlt hE0
  have h1 := point_score_top (R := R) (C := C) p0
  linarith

/-- Lines: with total excess at most `xmax` and the cap test passed, every line has excess at most `emax`. -/
theorem line_cap (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C)
    {xmax emax : ℕ} (hX : (∑ l, FL R C l) ≤ xmax) (hok : capOKL xmax emax = true) :
    ∀ l, FL R C l ≤ emax := by
  intro l0
  by_contra hle
  have hlt : emax < FL R C l0 := Nat.lt_of_not_le hle
  have hE0 : FL R C l0 ≤ xmax :=
    (Finset.single_le_sum (f := fun l => FL R C l) (fun _ _ => Nat.zero_le _) (Finset.mem_univ l0)).trans hX
  have hsum := line_bound R C hc
  have hsplit := Finset.add_sum_erase Finset.univ
    (fun l => scoreL (FL R C l) (qL R C l)) (Finset.mem_univ l0)
  have hsplitE := Finset.add_sum_erase Finset.univ (fun l => (FL R C l : ℝ)) (Finset.mem_univ l0)
  have h2 : (∑ l ∈ Finset.univ.erase l0, scoreL (FL R C l) (qL R C l)) ≤
      ∑ l ∈ Finset.univ.erase l0, 950 / 1061 * (FL R C l : ℝ) :=
    Finset.sum_le_sum (fun l _ => line_score_lin l)
  rw [← Finset.mul_sum] at h2
  have h4 : (∑ l, (FL R C l : ℝ)) ≤ xmax := by exact_mod_cast hX
  have h5 := capOKL_sound hok (FL R C l0) hlt hE0
  have h1 := line_score_top (R := R) (C := C) l0
  linarith

theorem capOKP_48 : capOKP 72 21 = true := by decide +kernel
theorem capOKL_48 : capOKL 72 14 = true := by decide +kernel

/-- Area ≤ 48 for all 14 rectangles: total excess ≤ 72, so every point has excess ≤ 21 and every line ≤ 14. -/
theorem caps48 (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C)
    (harea : ∀ k, (R k).card * (C k).card ≤ 48) :
    (∀ p, EP R C p ≤ 21) ∧ (∀ l, FL R C l ≤ 14) := by
  have hA : (∑ k, (R k).card * (C k).card) ≤ 14 * 48 := by
    calc (∑ k, (R k).card * (C k).card) ≤ ∑ _k : Fin 14, 48 := Finset.sum_le_sum (fun k _ => harea k)
      _ = 14 * 48 := by simp
  have hX : (∑ p, EP R C p) ≤ 72 := by
    have := excess_total R C hc
    omega
  exact ⟨point_cap R C hc hX capOKP_48, line_cap R C hc (by rw [sum_FL_eq]; exact hX) capOKL_48⟩

/-! ## Stage 4a: the Cert48 certificate as data, and its finite checks by the kernel

Data from `cap48_k14_x62.json` (K = 14, cap 48, xmin 62, deficit budget 10, 16 shapes, 333 charges). The functions
below redo `verify14.py` / `chk14.cpp` in exact integers (units 1e-6; base[s] * 1e6 = bn/bd). Point scores use
S ≥ max(q, E²/6) (enough for this certificate; checked). Generated by `lean/emit_cert.py`; credits: the charge
certificate method is michaelreaton's (L-meta-171528), adapted.
-/

namespace Cert48

/-- The shapes (points h, lines w) of the certificate, in its order. -/
def shapes : List (ℕ × ℕ) := [(4, 12), (6, 8), (8, 6), (3, 15), (5, 9), (9, 5), (4, 11), (11, 4), (3, 14), (6, 7), (7, 6), (5, 8), (8, 5), (10, 4), (13, 3), (2, 19)]
def lam0 : ℤ := 796286
def lam1 : ℤ := 203714
def pay0 : List ℤ := [2307337, 1523914, 1140789, 2904206, 1857153, 1144568, 2532217, 783423, 2613959, 1368308, 1140789, 1783984, 1071392, 783423, 689340, 3226679]
def pay1 : List ℤ := [899520, 1360012, 1816212, 754064, 1193091, 1944495, 899520, 2650142, 754064, 1687677, 1653584, 1044975, 1799039, 2259532, 2844014, 497753]
def slot : ℤ := 20023588
def bn0 : ℤ := (-5039048838)
def bd0 : ℤ := 1369
def bn1 : ℤ := (-166411027)
def bd1 : ℤ := 37
def emax0 : ℕ := 21
def emax1 : ℕ := 14
def budget : ℕ := 10

/-- Key of a tag (shape counts, each < 16): mixed radix 16. -/
def key : List ℕ → ℕ
  | [] => 0
  | x :: xs => x + 16 * key xs

/-- Charge of a tag key (1e-6 units; 0 if uncharged): a balanced decision tree over the 333 keys. -/
def chargeOf (k : ℕ) : ℤ :=
  if k < 285212673 then
    (if k < 2097184 then
      (if k < 131088 then
        (if k < 1024 then
          (if k < 304 then
            (if k < 64 then
              (if k < 33 then
                (if k < 18 then
                  (if k = 3 then (-95689) else 0)
                else
                  (if k = 18 then 37300 else 0))
              else
                (if k < 48 then
                  (if k = 33 then (-117155) else 0)
                else
                  (if k < 49 then
                    (if k = 48 then (-117155) else 0)
                  else
                    (if k = 49 then 92437 else 0))))
            else
              (if k < 273 then
                (if k < 258 then
                  (if k = 64 then (-56762) else 0)
                else
                  (if k = 258 then (-29707) else 0))
              else
                (if k < 288 then
                  (if k = 273 then (-112862) else 0)
                else
                  (if k < 289 then
                    (if k = 288 then (-130035) else 0)
                  else
                    (if k = 289 then 32654 else 0)))))
          else
            (if k < 544 then
              (if k < 514 then
                (if k < 513 then
                  (if k = 304 then (-265110) else 0)
                else
                  (if k = 513 then (-167295) else 0))
              else
                (if k < 528 then
                  (if k = 514 then 96730 else 0)
                else
                  (if k < 529 then
                    (if k = 528 then (-130035) else 0)
                  else
                    (if k = 529 then (-48175) else 0))))
            else
              (if k < 768 then
                (if k < 560 then
                  (if k = 544 then (-533743) else 0)
                else
                  (if k = 560 then 38515 else 0))
              else
                (if k < 769 then
                  (if k = 768 then (-244026) else 0)
                else
                  (if k < 784 then
                    (if k = 769 then (-256523) else 0)
                  else
                    (if k = 784 then (-366360) else 0))))))
        else
          (if k < 65584 then
            (if k < 8193 then
              (if k < 4368 then
                (if k < 4128 then
                  (if k = 1024 then (-536962) else 0)
                else
                  (if k = 4128 then 33790 else 0))
              else
                (if k < 4608 then
                  (if k = 4368 then (-29818) else 0)
                else
                  (if k < 4864 then
                    (if k = 4608 then (-19174) else 0)
                  else
                    (if k = 4864 then (-32245) else 0))))
            else
              (if k < 65553 then
                (if k < 65538 then
                  (if k = 8193 then (-243805) else 0)
                else
                  (if k = 65538 then (-74223) else 0))
              else
                (if k < 65554 then
                  (if k = 65553 then 29929 else 0)
                else
                  (if k < 65568 then
                    (if k = 65554 then (-237912) else 0)
                  else
                    (if k = 65568 then (-117155) else 0)))))
          else
            (if k < 66048 then
              (if k < 65808 then
                (if k < 65793 then
                  (if k = 65584 then 1863 else 0)
                else
                  (if k = 65793 then 18876 else 0))
              else
                (if k < 65809 then
                  (if k = 65808 then (-41219) else 0)
                else
                  (if k < 65824 then
                    (if k = 65809 then 122278 else 0)
                  else
                    (if k = 65824 then (-90391) else 0))))
            else
              (if k < 66304 then
                (if k < 66049 then
                  (if k = 66048 then (-41219) else 0)
                else
                  (if k < 66064 then
                    (if k = 66049 then 7587 else 0)
                  else
                    (if k = 66064 then (-296730) else 0)))
              else
                (if k < 69888 then
                  (if k = 66304 then (-509938) else 0)
                else
                  (if k < 131073 then
                    (if k = 69888 then 19188 else 0)
                  else
                    (if k = 131073 then 59020 else 0)))))))
      else
        (if k < 1052688 then
          (if k < 1048609 then
            (if k < 196609 then
              (if k < 131344 then
                (if k < 131104 then
                  (if k = 131088 then 59020 else 0)
                else
                  (if k = 131104 then 121381 else 0))
              else
                (if k < 131584 then
                  (if k = 131344 then 10618 else 0)
                else
                  (if k < 196608 then
                    (if k = 131584 then (-123433) else 0)
                  else
                    (if k = 196608 then 141710 else 0))))
            else
              (if k < 1048593 then
                (if k < 196864 then
                  (if k = 196609 then (-364562) else 0)
                else
                  (if k = 196864 then 96314 else 0))
              else
                (if k < 1048594 then
                  (if k = 1048593 then (-95689) else 0)
                else
                  (if k < 1048608 then
                    (if k = 1048594 then (-89796) else 0)
                  else
                    (if k = 1048608 then (-14386) else 0)))))
          else
            (if k < 1048864 then
              (if k < 1048834 then
                (if k < 1048624 then
                  (if k = 1048609 then 25475 else 0)
                else
                  (if k = 1048624 then (-472547) else 0))
              else
                (if k < 1048848 then
                  (if k = 1048834 then 155868 else 0)
                else
                  (if k < 1048849 then
                    (if k = 1048848 then (-130035) else 0)
                  else
                    (if k = 1048849 then (-54972) else 0))))
            else
              (if k < 1049104 then
                (if k < 1049088 then
                  (if k = 1048864 then (-456273) else 0)
                else
                  (if k < 1049089 then
                    (if k = 1049088 then (-130035) else 0)
                  else
                    (if k = 1049089 then (-267111) else 0)))
              else
                (if k < 1049344 then
                  (if k = 1049104 then (-137076) else 0)
                else
                  (if k < 1052673 then
                    (if k = 1049344 then (-439100) else 0)
                  else
                    (if k = 1052673 then 91681 else 0))))))
        else
          (if k < 1114400 then
            (if k < 1114129 then
              (if k < 1052944 then
                (if k < 1052928 then
                  (if k = 1052688 then (-8394) else 0)
                else
                  (if k = 1052928 then (-226853) else 0))
              else
                (if k < 1053184 then
                  (if k = 1052944 then 105162 else 0)
                else
                  (if k < 1114113 then
                    (if k = 1053184 then 25386 else 0)
                  else
                    (if k = 1114113 then 38474 else 0))))
            else
              (if k < 1114368 then
                (if k < 1114144 then
                  (if k = 1114129 then 144994 else 0)
                else
                  (if k = 1114144 then (-96601) else 0))
              else
                (if k < 1114369 then
                  (if k = 1114368 then 38474 else 0)
                else
                  (if k < 1114384 then
                    (if k = 1114369 then 56310 else 0)
                  else
                    (if k = 1114384 then (-149088) else 0)))))
          else
            (if k < 1179664 then
              (if k < 1118208 then
                (if k < 1114624 then
                  (if k = 1114400 then 150854 else 0)
                else
                  (if k = 1114624 then (-88014) else 0))
              else
                (if k < 1179648 then
                  (if k = 1118208 then 138691 else 0)
                else
                  (if k < 1179649 then
                    (if k = 1179648 then 38474 else 0)
                  else
                    (if k = 1179649 then (-216446) else 0))))
            else
              (if k < 2097154 then
                (if k < 1179904 then
                  (if k = 1179664 then 78118 else 0)
                else
                  (if k < 2097153 then
                    (if k = 1179904 then (-39405) else 0)
                  else
                    (if k = 2097153 then 73893 else 0)))
              else
                (if k < 2097168 then
                  (if k = 2097154 then 168606 else 0)
                else
                  (if k < 2097169 then
                    (if k = 2097168 then (-144209) else 0)
                  else
                    (if k = 2097169 then (-61182) else 0))))))))
    else
      (if k < 268435473 then
        (if k < 16842769 then
          (if k < 3145744 then
            (if k < 2101504 then
              (if k < 2097424 then
                (if k < 2097409 then
                  (if k = 2097184 then (-61182) else 0)
                else
                  (if k = 2097409 then (-78250) else 0))
              else
                (if k < 2097664 then
                  (if k = 2097424 then (-78250) else 0)
                else
                  (if k < 2101264 then
                    (if k = 2097664 then (-104009) else 0)
                  else
                    (if k = 2101264 then 97983 else 0))))
            else
              (if k < 2162704 then
                (if k < 2162689 then
                  (if k = 2101504 then 53790 else 0)
                else
                  (if k = 2162689 then 113537 else 0))
              else
                (if k < 2162944 then
                  (if k = 2162704 then (-119255) else 0)
                else
                  (if k < 3145729 then
                    (if k = 2162944 then 100658 else 0)
                  else
                    (if k = 3145729 then (-48417) else 0)))))
          else
            (if k < 16777728 then
              (if k < 16777233 then
                (if k < 16777218 then
                  (if k = 3145744 then 97813 else 0)
                else
                  (if k = 16777218 then (-95689) else 0))
              else
                (if k < 16777473 then
                  (if k = 16777233 then 170935 else 0)
                else
                  (if k < 16777504 then
                    (if k = 16777473 then 153158 else 0)
                  else
                    (if k = 16777504 then 99176 else 0))))
            else
              (if k < 16777984 then
                (if k < 16777744 then
                  (if k = 16777728 then (-150910) else 0)
                else
                  (if k = 16777744 then 55579 else 0))
              else
                (if k < 16842753 then
                  (if k = 16777984 then 104900 else 0)
                else
                  (if k < 16842768 then
                    (if k = 16842753 then (-74223) else 0)
                  else
                    (if k = 16842768 then 161904 else 0))))))
        else
          (if k < 17891328 then
            (if k < 17825809 then
              (if k < 16843264 then
                (if k < 16843008 then
                  (if k = 16842769 then (-237912) else 0)
                else
                  (if k = 16843008 then 165382 else 0))
              else
                (if k < 16908288 then
                  (if k = 16843264 then 103406 else 0)
                else
                  (if k < 17825793 then
                    (if k = 16908288 then 265440 else 0)
                  else
                    (if k = 17825793 then 197323 else 0))))
            else
              (if k < 17826049 then
                (if k < 17825824 then
                  (if k = 17825809 then (-89796) else 0)
                else
                  (if k = 17825824 then 212930 else 0))
              else
                (if k < 17826064 then
                  (if k = 17826049 then 199849 else 0)
                else
                  (if k < 17826304 then
                    (if k = 17826064 then 49369 else 0)
                  else
                    (if k = 17826304 then 142851 else 0)))))
          else
            (if k < 18874624 then
              (if k < 17891584 then
                (if k < 17891344 then
                  (if k = 17891328 then (-74223) else 0)
                else
                  (if k = 17891344 then 211515 else 0))
              else
                (if k < 18874368 then
                  (if k = 17891584 then 224088 else 0)
                else
                  (if k < 18874369 then
                    (if k = 18874368 then 234252 else 0)
                  else
                    (if k = 18874369 then 235128 else 0))))
            else
              (if k < 33554688 then
                (if k < 33554433 then
                  (if k = 18874624 then 172684 else 0)
                else
                  (if k < 33554448 then
                    (if k = 33554433 then (-95689) else 0)
                  else
                    (if k = 33554448 then 247921 else 0)))
              else
                (if k < 268435458 then
                  (if k = 33554688 then 253817 else 0)
                else
                  (if k < 268435459 then
                    (if k = 268435458 then (-340844) else 0)
                  else
                    (if k = 268435459 then (-334951) else 0)))))))
      else
        (if k < 268501264 then
          (if k < 268435969 then
            (if k < 268435714 then
              (if k < 268435489 then
                (if k < 268435488 then
                  (if k = 268435473 then (-95689) else 0)
                else
                  (if k = 268435488 then (-117155) else 0))
              else
                (if k < 268435504 then
                  (if k = 268435489 then (-35296) else 0)
                else
                  (if k < 268435713 then
                    (if k = 268435504 then (-460347) else 0)
                  else
                    (if k = 268435713 then (-108569) else 0))))
            else
              (if k < 268435729 then
                (if k < 268435728 then
                  (if k = 268435714 then 46965 else 0)
                else
                  (if k = 268435728 then (-130035) else 0))
              else
                (if k < 268435744 then
                  (if k = 268435729 then (-243644) else 0)
                else
                  (if k < 268435968 then
                    (if k = 268435744 then (-243644) else 0)
                  else
                    (if k = 268435968 then (-167295) else 0)))))
          else
            (if k < 268439824 then
              (if k < 268439553 then
                (if k < 268435984 then
                  (if k = 268435969 then (-443174) else 0)
                else
                  (if k = 268435984 then (-443174) else 0))
              else
                (if k < 268439568 then
                  (if k = 268439553 then 48101 else 0)
                else
                  (if k < 268439808 then
                    (if k = 268439568 then 6586 else 0)
                  else
                    (if k = 268439808 then (-10998) else 0))))
            else
              (if k < 268501009 then
                (if k < 268440064 then
                  (if k = 268439824 then (-23658) else 0)
                else
                  (if k < 268501008 then
                    (if k = 268440064 then (-128672) else 0)
                  else
                    (if k = 268501008 then (-117155) else 0)))
              else
                (if k < 268501024 then
                  (if k = 268501009 then 16173 else 0)
                else
                  (if k < 268501249 then
                    (if k = 268501024 then (-195034) else 0)
                  else
                    (if k = 268501249 then (-68925) else 0))))))
        else
          (if k < 269484288 then
            (if k < 269484033 then
              (if k < 268505088 then
                (if k < 268501504 then
                  (if k = 268501264 then (-484179) else 0)
                else
                  (if k = 268501504 then (-88014) else 0))
              else
                (if k < 268566544 then
                  (if k = 268505088 then (-22347) else 0)
                else
                  (if k < 268566784 then
                    (if k = 268566544 then (-110554) else 0)
                  else
                    (if k = 268566784 then (-176994) else 0))))
            else
              (if k < 269484048 then
                (if k < 269484034 then
                  (if k = 269484033 then (-95689) else 0)
                else
                  (if k = 269484034 then 39786 else 0))
              else
                (if k < 269484049 then
                  (if k = 269484048 then (-318301) else 0)
                else
                  (if k < 269484064 then
                    (if k = 269484049 then (-145662) else 0)
                  else
                    (if k = 269484064 then (-61182) else 0)))))
          else
            (if k < 269549568 then
              (if k < 269484304 then
                (if k < 269484289 then
                  (if k = 269484288 then (-130035) else 0)
                else
                  (if k = 269484289 then (-413341) else 0))
              else
                (if k < 269488144 then
                  (if k = 269484304 then (-137076) else 0)
                else
                  (if k < 269488384 then
                    (if k = 269488144 then 25386 else 0)
                  else
                    (if k = 269488384 then (-134882) else 0))))
            else
              (if k < 269549824 then
                (if k < 269549569 then
                  (if k = 269549568 then 74046 else 0)
                else
                  (if k < 269549584 then
                    (if k = 269549569 then (-75135) else 0)
                  else
                    (if k = 269549584 then 38524 else 0)))
              else
                (if k < 270532608 then
                  (if k = 269549824 then (-88014) else 0)
                else
                  (if k < 270532609 then
                    (if k = 270532608 then 73893 else 0)
                  else
                    (if k = 270532609 then 74020 else 0)))))))))
  else
    (if k < 1099511628064 then
      (if k < 68719481088 then
        (if k < 4296016144 then
          (if k < 536870944 then
            (if k < 285213184 then
              (if k < 285212704 then
                (if k < 285212674 then
                  (if k = 285212673 then 153158 else 0)
                else
                  (if k = 285212674 then (-334951) else 0))
              else
                (if k < 285212929 then
                  (if k = 285212704 then 68459 else 0)
                else
                  (if k < 285212944 then
                    (if k = 285212929 then 113486 else 0)
                  else
                    (if k = 285212944 then (-20251) else 0))))
            else
              (if k < 536870914 then
                (if k < 536870913 then
                  (if k = 285213184 then (-192240) else 0)
                else
                  (if k = 536870913 then (-95689) else 0))
              else
                (if k < 536870928 then
                  (if k = 536870914 then (-13830) else 0)
                else
                  (if k < 536870929 then
                    (if k = 536870928 then (-108569) else 0)
                  else
                    (if k = 536870929 then (-417414) else 0)))))
          else
            (if k < 4294967808 then
              (if k < 536871169 then
                (if k < 536871168 then
                  (if k = 536870944 then (-243644) else 0)
                else
                  (if k = 536871168 then (-108569) else 0))
              else
                (if k < 4294967328 then
                  (if k = 536871169 then (-26709) else 0)
                else
                  (if k < 4294967568 then
                    (if k = 4294967328 then (-60932) else 0)
                  else
                    (if k = 4294967568 then (-155407) else 0))))
            else
              (if k < 4294968064 then
                (if k < 4294967824 then
                  (if k = 4294967808 then (-180779) else 0)
                else
                  (if k = 4294967824 then 7153 else 0))
              else
                (if k < 4295033088 then
                  (if k = 4294968064 then (-86427) else 0)
                else
                  (if k < 4296015888 then
                    (if k = 4295033088 then (-8322) else 0)
                  else
                    (if k = 4296015888 then 77483 else 0))))))
        else
          (if k < 68719476769 then
            (if k < 4563403024 then
              (if k < 4563402753 then
                (if k < 4296016384 then
                  (if k = 4296016144 then (-26) else 0)
                else
                  (if k = 4296016384 then (-93223) else 0))
              else
                (if k < 4563402768 then
                  (if k = 4563402753 then (-46621) else 0)
                else
                  (if k < 4563403008 then
                    (if k = 4563402768 then (-155019) else 0)
                  else
                    (if k = 4563403008 then (-55208) else 0))))
            else
              (if k < 68719476738 then
                (if k < 4563403264 then
                  (if k = 4563403024 then (-90730) else 0)
                else
                  (if k = 4563403264 then (-281895) else 0))
              else
                (if k < 68719476753 then
                  (if k = 68719476738 then 44106 else 0)
                else
                  (if k < 68719476768 then
                    (if k = 68719476753 then (-392832) else 0)
                  else
                    (if k = 68719476768 then (-35810) else 0)))))
          else
            (if k < 68719477024 then
              (if k < 68719476993 then
                (if k < 68719476784 then
                  (if k = 68719476769 then 108952 else 0)
                else
                  (if k = 68719476784 then (-143251) else 0))
              else
                (if k < 68719477008 then
                  (if k = 68719476993 then (-14344) else 0)
                else
                  (if k < 68719477009 then
                    (if k = 68719477008 then (-89573) else 0)
                  else
                    (if k = 68719477009 then (-27653) else 0))))
            else
              (if k < 68719477264 then
                (if k < 68719477248 then
                  (if k = 68719477024 then (-407859) else 0)
                else
                  (if k < 68719477249 then
                    (if k = 68719477248 then (-167295) else 0)
                  else
                    (if k = 68719477249 then (-134664) else 0)))
              else
                (if k < 68719477504 then
                  (if k = 68719477264 then (-615659) else 0)
                else
                  (if k < 68719480848 then
                    (if k = 68719477504 then (-259201) else 0)
                  else
                    (if k = 68719480848 then (-16052) else 0)))))))
      else
        (if k < 68736253984 then
          (if k < 68720525313 then
            (if k < 68719542528 then
              (if k < 68719542273 then
                (if k < 68719481344 then
                  (if k = 68719481088 then (-88087) else 0)
                else
                  (if k = 68719481344 then 52034 else 0))
              else
                (if k < 68719542288 then
                  (if k = 68719542273 then (-28339) else 0)
                else
                  (if k < 68719542304 then
                    (if k = 68719542288 then 15193 else 0)
                  else
                    (if k = 68719542304 then (-20329) else 0))))
            else
              (if k < 68719542544 then
                (if k < 68719542529 then
                  (if k = 68719542528 then (-41219) else 0)
                else
                  (if k = 68719542529 then 91865 else 0))
              else
                (if k < 68719542784 then
                  (if k = 68719542544 then (-176293) else 0)
                else
                  (if k < 68719542800 then
                    (if k = 68719542784 then (-308474) else 0)
                  else
                    (if k = 68719542800 then 97726 else 0)))))
          else
            (if k < 68720525568 then
              (if k < 68720525329 then
                (if k < 68720525328 then
                  (if k = 68720525313 then 38806 else 0)
                else
                  (if k = 68720525328 then (-89573) else 0))
              else
                (if k < 68720525344 then
                  (if k = 68720525329 then 3284 else 0)
                else
                  (if k < 68720525360 then
                    (if k = 68720525344 then (-254808) else 0)
                  else
                    (if k = 68720525360 then 115614 else 0))))
            else
              (if k < 68720525824 then
                (if k < 68720525569 then
                  (if k = 68720525568 then (-89573) else 0)
                else
                  (if k < 68720525584 then
                    (if k = 68720525569 then (-140874) else 0)
                  else
                    (if k = 68720525584 then 54594 else 0)))
              else
                (if k < 68736253953 then
                  (if k = 68720525824 then (-153754) else 0)
                else
                  (if k < 68736253968 then
                    (if k = 68736253953 then 121093 else 0)
                  else
                    (if k = 68736253968 then 143960 else 0))))))
        else
          (if k < 68987912464 then
            (if k < 68987912208 then
              (if k < 68736254464 then
                (if k < 68736254224 then
                  (if k = 68736253984 then 164933 else 0)
                else
                  (if k = 68736254224 then 61257 else 0))
              else
                (if k < 68987912193 then
                  (if k = 68736254464 then (-30324) else 0)
                else
                  (if k < 68987912194 then
                    (if k = 68987912193 then (-14344) else 0)
                  else
                    (if k = 68987912194 then 96624 else 0))))
            else
              (if k < 68987912224 then
                (if k < 68987912209 then
                  (if k = 68987912208 then (-7554) else 0)
                else
                  (if k = 68987912209 then (-121785) else 0))
              else
                (if k < 68987912448 then
                  (if k = 68987912224 then (-589899) else 0)
                else
                  (if k < 68987912449 then
                    (if k = 68987912448 then (-167295) else 0)
                  else
                    (if k = 68987912449 then (-386393) else 0)))))
          else
            (if k < 1099511627808 then
              (if k < 1099511627778 then
                (if k < 68987912704 then
                  (if k = 68987912464 then (-147544) else 0)
                else
                  (if k = 68987912704 then (-259201) else 0))
              else
                (if k < 1099511627779 then
                  (if k = 1099511627778 then (-29707) else 0)
                else
                  (if k < 1099511627793 then
                    (if k = 1099511627779 then (-237912) else 0)
                  else
                    (if k = 1099511627793 then (-104276) else 0))))
            else
              (if k < 1099511628033 then
                (if k < 1099511627809 then
                  (if k = 1099511627808 then (-130035) else 0)
                else
                  (if k < 1099511627824 then
                    (if k = 1099511627809 then 32654 else 0)
                  else
                    (if k = 1099511627824 then (-265110) else 0)))
              else
                (if k < 1099511628048 then
                  (if k = 1099511628033 then (-108569) else 0)
                else
                  (if k < 1099511628049 then
                    (if k = 1099511628048 then (-130035) else 0)
                  else
                    (if k = 1099511628049 then (-48175) else 0))))))))
    else
      (if k < 17592186044929 then
        (if k < 1099512676609 then
          (if k < 1099511693313 then
            (if k < 1099511628544 then
              (if k < 1099511628288 then
                (if k < 1099511628080 then
                  (if k = 1099511628064 then (-486106) else 0)
                else
                  (if k = 1099511628080 then 38515 else 0))
              else
                (if k < 1099511628289 then
                  (if k = 1099511628288 then (-130035) else 0)
                else
                  (if k < 1099511628304 then
                    (if k = 1099511628289 then (-256523) else 0)
                  else
                    (if k = 1099511628304 then (-256523) else 0))))
            else
              (if k < 1099511631888 then
                (if k < 1099511631873 then
                  (if k = 1099511628544 then (-468933) else 0)
                else
                  (if k = 1099511631873 then (-243805) else 0))
              else
                (if k < 1099511632128 then
                  (if k = 1099511631888 then (-29818) else 0)
                else
                  (if k < 1099511632384 then
                    (if k = 1099511632128 then (-260978) else 0)
                  else
                    (if k = 1099511632384 then (-32245) else 0)))))
          else
            (if k < 1099511693584 then
              (if k < 1099511693344 then
                (if k < 1099511693328 then
                  (if k = 1099511693313 then 82559 else 0)
                else
                  (if k = 1099511693328 then (-41219) else 0))
              else
                (if k < 1099511693568 then
                  (if k = 1099511693344 then (-90391) else 0)
                else
                  (if k < 1099511693569 then
                    (if k = 1099511693568 then (-300911) else 0)
                  else
                    (if k = 1099511693569 then 7587 else 0))))
            else
              (if k < 1099512676369 then
                (if k < 1099511693824 then
                  (if k = 1099511693584 then (-296730) else 0)
                else
                  (if k < 1099512676368 then
                    (if k = 1099511693824 then (-509938) else 0)
                  else
                    (if k = 1099512676368 then 19412 else 0)))
              else
                (if k < 1099512676384 then
                  (if k = 1099512676369 then (-54972) else 0)
                else
                  (if k < 1099512676608 then
                    (if k = 1099512676384 then (-456273) else 0)
                  else
                    (if k = 1099512676608 then 19412 else 0))))))
        else
          (if k < 1099780063248 then
            (if k < 1099528405024 then
              (if k < 1099512676864 then
                (if k < 1099512676624 then
                  (if k = 1099512676609 then (-286523) else 0)
                else
                  (if k = 1099512676624 then (-67851) else 0))
              else
                (if k < 1099528404993 then
                  (if k = 1099512676864 then (-312283) else 0)
                else
                  (if k < 1099528404994 then
                    (if k = 1099528404993 then 175899 else 0)
                  else
                    (if k = 1099528404994 then (-237912) else 0))))
            else
              (if k < 1099528405264 then
                (if k < 1099528405248 then
                  (if k = 1099528405024 then 99176 else 0)
                else
                  (if k = 1099528405248 then (-46010) else 0))
              else
                (if k < 1099780063233 then
                  (if k = 1099528405264 then 55579 else 0)
                else
                  (if k < 1099780063234 then
                    (if k = 1099780063233 then (-108569) else 0)
                  else
                    (if k = 1099780063234 then 46965 else 0)))))
          else
            (if k < 1099780063504 then
              (if k < 1099780063264 then
                (if k < 1099780063249 then
                  (if k = 1099780063248 then (-104276) else 0)
                else
                  (if k = 1099780063249 then (-243644) else 0))
              else
                (if k < 1099780063488 then
                  (if k = 1099780063264 then (-48175) else 0)
                else
                  (if k < 1099780063489 then
                    (if k = 1099780063488 then (-121449) else 0)
                  else
                    (if k = 1099780063489 then (-443174) else 0))))
            else
              (if k < 17592186044464 then
                (if k < 1099780063744 then
                  (if k = 1099780063504 then (-256523) else 0)
                else
                  (if k < 17592186044433 then
                    (if k = 1099780063744 then (-468933) else 0)
                  else
                    (if k = 17592186044433 then 12880 else 0)))
              else
                (if k < 17592186044673 then
                  (if k = 17592186044464 then 28487 else 0)
                else
                  (if k < 17592186044704 then
                    (if k = 17592186044673 then 95878 else 0)
                  else
                    (if k = 17592186044704 then (-135075) else 0)))))))
      else
        (if k < 4503599627370754 then
          (if k < 281474976711168 then
            (if k < 281474976710689 then
              (if k < 17592186045184 then
                (if k < 17592186044944 then
                  (if k = 17592186044929 then (-10866) else 0)
                else
                  (if k = 17592186044944 then (-226036) else 0))
              else
                (if k < 281474976710658 then
                  (if k = 17592186045184 then 24193 else 0)
                else
                  (if k < 281474976710688 then
                    (if k = 281474976710658 then 28760 else 0)
                  else
                    (if k = 281474976710688 then 7294 else 0))))
            else
              (if k < 281474976710913 then
                (if k < 281474976710704 then
                  (if k = 281474976710689 then 1083 else 0)
                else
                  (if k = 281474976710704 then (-364754) else 0))
              else
                (if k < 281474976710929 then
                  (if k = 281474976710913 then (-167295) else 0)
                else
                  (if k < 281474976710944 then
                    (if k = 281474976710929 then (-91560) else 0)
                  else
                    (if k = 281474976710944 then (-529449) else 0)))))
          else
            (if k < 4503599627370513 then
              (if k < 281474976711184 then
                (if k < 281474976711169 then
                  (if k = 281474976711168 then (-167295) else 0)
                else
                  (if k = 281474976711169 then (-172992) else 0))
              else
                (if k < 281474976711424 then
                  (if k = 281474976711184 then (-104439) else 0)
                else
                  (if k < 4503599627370498 then
                    (if k = 281474976711424 then (-198751) else 0)
                  else
                    (if k = 4503599627370498 then (-95689) else 0))))
            else
              (if k < 4503599627370544 then
                (if k < 4503599627370528 then
                  (if k = 4503599627370513 then (-29707) else 0)
                else
                  (if k < 4503599627370529 then
                    (if k = 4503599627370528 then (-117155) else 0)
                  else
                    (if k = 4503599627370529 then (-65229) else 0)))
              else
                (if k < 4503599627370560 then
                  (if k = 4503599627370544 then (-460347) else 0)
                else
                  (if k < 4503599627370753 then
                    (if k = 4503599627370560 then 47101 else 0)
                  else
                    (if k = 4503599627370753 then (-108569) else 0))))))
        else
          (if k < 72057594037927969 then
            (if k < 4503599627371009 then
              (if k < 4503599627370769 then
                (if k < 4503599627370768 then
                  (if k = 4503599627370754 then 46965 else 0)
                else
                  (if k = 4503599627370768 then (-237586) else 0))
              else
                (if k < 4503599627370784 then
                  (if k = 4503599627370769 then (-243644) else 0)
                else
                  (if k < 4503599627371008 then
                    (if k = 4503599627370784 then (-48175) else 0)
                  else
                    (if k = 4503599627371008 then (-121449) else 0))))
            else
              (if k < 4503599627371264 then
                (if k < 4503599627371024 then
                  (if k = 4503599627371009 then (-443174) else 0)
                else
                  (if k = 4503599627371024 then (-256523) else 0))
              else
                (if k < 72057594037927938 then
                  (if k = 4503599627371264 then (-468933) else 0)
                else
                  (if k < 72057594037927968 then
                    (if k = 72057594037927938 then 82277 else 0)
                  else
                    (if k = 72057594037927968 then 1387 else 0)))))
          else
            (if k < 72057594037928224 then
              (if k < 72057594037928194 then
                (if k < 72057594037927984 then
                  (if k = 72057594037927969 then (-91023) else 0)
                else
                  (if k = 72057594037927984 then (-528376) else 0))
              else
                (if k < 72057594037928208 then
                  (if k = 72057594037928194 then 7165 else 0)
                else
                  (if k < 72057594037928209 then
                    (if k = 72057594037928208 then 1387 else 0)
                  else
                    (if k = 72057594037928209 then (-340600) else 0))))
            else
              (if k < 1152921504606846978 then
                (if k < 72057594037928448 then
                  (if k = 72057594037928224 then (-103903) else 0)
                else
                  (if k < 72057594037928449 then
                    (if k = 72057594037928448 then 1387 else 0)
                  else
                    (if k = 72057594037928449 then (-511203) else 0)))
              else
                (if k < 1152921504606847248 then
                  (if k = 1152921504606846978 then (-132950) else 0)
                else
                  (if k < 1152921504606847488 then
                    (if k = 1152921504606847248 then (-22253) else 0)
                  else
                    (if k = 1152921504606847488 then (-114136) else 0)))))))))

/-- Width of a shape on side `s` (points: its lines w; lines: its points h). -/
def wd (s : ℕ) (hw : ℕ × ℕ) : ℕ := if s = 0 then hw.2 else hw.1
/-- Deficit of a shape: cap minus its area. -/
def cost (hw : ℕ × ℕ) : ℕ := 48 - hw.1 * hw.2
/-- Zeros per point (24) / per line (20). -/
def zs (s : ℕ) : ℕ := if s = 0 then 24 else 20
def em (s : ℕ) : ℕ := if s = 0 then emax0 else emax1

/-- Extend a partial profile (counts so far, width, deficit, count) by the next shape, every allowed multiplicity. -/
def extend (s : ℕ) (hw : ℕ × ℕ) (st : List ℕ × ℕ × ℕ × ℕ) : List (List ℕ × ℕ × ℕ × ℕ) :=
  (List.range (14 + 1)).filterMap fun v =>
    if st.2.1 + v * wd s hw ≤ zs s + em s ∧ st.2.2.1 + v * cost hw ≤ budget ∧ st.2.2.2 + v ≤ 14 then
      some (st.1 ++ [v], st.2.1 + v * wd s hw, st.2.2.1 + v * cost hw, st.2.2.2 + v)
    else none

/-- All profiles of side `s`: shape counts with width in [zeros, zeros + emax], deficit ≤ budget, at most K
rectangles; paired with the excess e = width − zeros. -/
def profiles (s : ℕ) : List (List ℕ × ℕ) :=
  ((shapes.foldl (fun acc hw => acc.flatMap (extend s hw)) [([], 0, 0, 0)]).filterMap fun st =>
    if zs s ≤ st.2.1 then some (st.1, st.2.1 - zs s) else none)

/-- All sub-multisets of a profile (as count vectors). -/
def subs : List ℕ → List (List ℕ)
  | [] => [[]]
  | v :: vs => (List.range (v + 1)).flatMap fun x => (subs vs).map (x :: ·)

def wsum (s : ℕ) (c : List ℕ) : ℕ := (List.zipWith (fun x hw => x * wd s hw) c shapes).sum
def dot (c : List ℕ) (p : List ℤ) : ℤ := (List.zipWith (fun x y => (x : ℤ) * y) c p).sum
def omax : Option ℤ → ℤ → Option ℤ
  | none, u => some u
  | some a, u => some (max a u)

/-- Raise entry `i` of a list of optional maxima by `u`. -/
def upd : List (Option ℤ) → ℕ → ℤ → List (Option ℤ)
  | [], _, _ => []
  | b :: bs, 0, u => omax b u :: bs
  | b :: bs, i + 1, u => b :: upd bs i u

/-- Value of a heavy-cell tag at side `s`: +charge at points, −charge at lines. -/
def tagVal (s : ℕ) (t : List ℕ) : ℤ := if s = 0 then chargeOf (key t) else - chargeOf (key t)

/-- Best tag value per heavy weight w = m − 1 (index w), over the tags that fit: m ≥ 3 rectangles of the profile,
m − 1 ≤ e, and their other-side widths fit one opposite line (≤ zeros + emax there). -/
def bestTags (s : ℕ) (cfg : List ℕ) (e : ℕ) : List (Option ℤ) :=
  let o := 1 - s
  (subs cfg).foldl (fun acc t =>
    let m := t.sum
    if 3 ≤ m ∧ m - 1 ≤ e ∧ wsum o t ≤ zs o + em o then
      upd acc (m - 1) (tagVal s t)
    else acc) (List.replicate 14 none)

/-- Heavy-weight patterns: multisets of weights from `avail` (descending, each ≤ mx), total ≤ rem. -/
def pats (avail : List ℕ) : ℕ → ℕ → ℕ → List (List ℕ)
  | 0, _, _ => [[]]
  | f + 1, rem, mx => [] :: (avail.filter fun w => w ≤ rem ∧ w ≤ mx).flatMap fun w =>
      (pats avail f (rem - w) w).map (w :: ·)

/-- The score of a pattern as num / den (integers): points with S = max(q, E²/6), lines plain. -/
def score (s e q : ℕ) : ℤ × ℤ :=
  let E : ℤ := e
  let Q : ℤ := q
  if s = 0 then
    (if E * E ≤ 6 * Q then (11520 * Q - 120 * E * E, 14400 + 1200 * E + 2304 * Q + E * E)
     else (14400 * Q - 600 * E * E, 14400 + 1200 * E + 2880 * Q - 95 * E * E))
  else (12000 * Q - 600 * E * E, 12000 + 1200 * E + 2880 * Q - 114 * E * E)

/-- Inequality (P) for one profile and every heavy-cell pattern. -/
def checkProfile (s : ℕ) (cfg : List ℕ) (e : ℕ) : Bool :=
  let bu := bestTags s cfg e
  let avail := ((List.range 14).reverse).filter fun w => 2 ≤ w ∧ (bu.getD w none).isSome
  let P : ℤ := dot cfg (if s = 0 then pay0 else pay1)
  let lamS : ℤ := if s = 0 then lam0 else lam1
  let bn : ℤ := if s = 0 then bn0 else bn1
  let bd : ℤ := if s = 0 then bd0 else bd1
  (pats avail e e (14 - 1)).all fun pt =>
    let ones := e - pt.sum
    if pt.length + ones ≤ zs s then
      let q := ones + (pt.map fun w => w * w).sum
      let U : ℤ := (pt.map fun w => ((bu.getD w none).getD 0)).sum
      let g := score s e q
      decide (0 < g.2) && decide ((lamS * g.1 + (U - P) * g.2) * bd ≤ bn * g.2)
    else true

def checkSide (s : ℕ) : Bool := (profiles s).all fun pr => checkProfile s pr.1 pr.2

/-- Chunks of the profile list (v2): one kernel check per chunk keeps the memory of each check small. -/
def chunkSize (s : ℕ) : ℕ := if s = 0 then 150 else 200
def checkChunk (s j : ℕ) : Bool :=
  (((profiles s).drop (j * chunkSize s)).take (chunkSize s)).all fun pr => checkProfile s pr.1 pr.2

/-- If every chunk of a list passes, the whole list passes. -/
theorem all_of_chunks {α : Type} (f : α → Bool) (n : ℕ) :
    ∀ (k : ℕ) (l : List α), l.length ≤ k * n → (∀ j < k, ((l.drop (j * n)).take n).all f = true) →
      l.all f = true
  | 0, l, hl, _ => by
      have : l = [] := List.eq_nil_of_length_eq_zero (by omega)
      simp [this]
  | k + 1, l, hl, h => by
      have h0 := h 0 (by omega)
      simp only [Nat.zero_mul, List.drop_zero] at h0
      have hrest : (l.drop n).all f = true := by
        apply all_of_chunks f n k (l.drop n)
        · simp only [List.length_drop]
          rw [Nat.succ_mul] at hl
          omega
        · intro j hj
          have hj1 := h (j + 1) (by omega)
          have e : (l.drop n).drop (j * n) = l.drop ((j + 1) * n) := by
            rw [List.drop_drop]
            congr 1
            ring
          rw [e]
          exact hj1
      rw [← List.take_append_drop n l, List.all_append, h0, hrest]
      rfl

/-- (S): every shape's pays fit the slot. -/
def checkS : Bool :=
  (List.zip shapes (List.zip pay0 pay1)).all fun x => decide (x.2.1 * x.1.1 + x.2.2 * x.1.2 ≤ slot)

/-- (F): 25 base0 + 30 base1 + K slot < need (lam0 + lam1), cross-multiplied. -/
def checkF : Bool :=
  decide ((25 * bn0 * bd1 + 30 * bn1 * bd0 + 14 * slot * bd0 * bd1) < 55 * (lam0 + lam1) * bd0 * bd1)

def checkMeta : Bool :=
  decide (shapes.length = 16 ∧ pay0.length = 16 ∧ pay1.length = 16 ∧ 0 < bd0 ∧ 0 < bd1 ∧ 0 ≤ lam0 ∧ 0 ≤ lam1)

theorem checkMeta_ok : checkMeta = true := by decide +kernel
theorem checkS_ok : checkS = true := by decide +kernel
theorem checkF_ok : checkF = true := by decide +kernel

theorem chunk1_0 : checkChunk 1 0 = true := by decide +kernel
theorem chunk1_1 : checkChunk 1 1 = true := by decide +kernel
theorem chunk1_2 : checkChunk 1 2 = true := by decide +kernel
theorem chunk1_3 : checkChunk 1 3 = true := by decide +kernel
theorem chunk1_4 : checkChunk 1 4 = true := by decide +kernel
theorem chunk1_5 : checkChunk 1 5 = true := by decide +kernel
theorem chunk1_6 : checkChunk 1 6 = true := by decide +kernel
theorem chunk1_7 : checkChunk 1 7 = true := by decide +kernel

/-- (P) for all 1505 line profiles (8 kernel chunks of 200). -/
theorem checkSide1_ok : checkSide 1 = true :=
  all_of_chunks _ (chunkSize 1) 8 (profiles 1) (by decide +kernel) (by
    intro j hj
    interval_cases j
    · exact chunk1_0
    · exact chunk1_1
    · exact chunk1_2
    · exact chunk1_3
    · exact chunk1_4
    · exact chunk1_5
    · exact chunk1_6
    · exact chunk1_7
    )

theorem chunk0_0 : checkChunk 0 0 = true := by decide +kernel
theorem chunk0_1 : checkChunk 0 1 = true := by decide +kernel
theorem chunk0_2 : checkChunk 0 2 = true := by decide +kernel
theorem chunk0_3 : checkChunk 0 3 = true := by decide +kernel
theorem chunk0_4 : checkChunk 0 4 = true := by decide +kernel
theorem chunk0_5 : checkChunk 0 5 = true := by decide +kernel
theorem chunk0_6 : checkChunk 0 6 = true := by decide +kernel
theorem chunk0_7 : checkChunk 0 7 = true := by decide +kernel

/-- (P) for all 1167 point profiles (8 kernel chunks of 150). -/
theorem checkSide0_ok : checkSide 0 = true :=
  all_of_chunks _ (chunkSize 0) 8 (profiles 0) (by decide +kernel) (by
    intro j hj
    interval_cases j
    · exact chunk0_0
    · exact chunk0_1
    · exact chunk0_2
    · exact chunk0_3
    · exact chunk0_4
    · exact chunk0_5
    · exact chunk0_6
    · exact chunk0_7
    )

end Cert48

/-! ## Stage 4b: the point bound the certificate uses, and the kernel's integer scores

* `SP_ge_q`: the per-direction sum is at least `q` (the square of a sum of naturals is at least the sum of squares).
* `point_score_max`: a point's score is at most its value at `S = max(q, E²/6)`, the bound the certificate checks use
  (for the area-48 certificate only 352 point patterns need more than `E²/6`, and all of them have ≤ 6 excess cells,
  where the class-packing minimum equals `q`).
* `Cert48.score_point`, `Cert48.score_line`: the integer pairs `score` that the kernel checks are exactly these scores.
* `Cert48.ineq_of_int`: one passed integer test gives the real inequality (P).
-/

section Stage4b

variable {R : Fin 14 → Finset (Fin 25)} {C : Fin 14 → Finset LIx}

theorem SP_ge_q (p : Fin 25) : (qP R C p : ℝ) ≤ (SP R C p : ℝ) := by
  have h : qP R C p ≤ SP R C p := by
    unfold qP SP
    rw [Fintype.sum_prod_type]
    apply Finset.sum_le_sum
    intro d _
    rw [sq, Finset.sum_mul_sum]
    apply Finset.sum_le_sum
    intro c _
    exact Finset.single_le_sum (f := fun c' => ex R C p (d, c) * ex R C p (d, c'))
      (fun _ _ => Nat.zero_le _) (Finset.mem_univ c)
  exact_mod_cast h

/-- The point bound used by the certificate: score at `S = max(q, E²/6)`. -/
theorem point_score_max (p : Fin 25) :
    scoreP (EP R C p) (qP R C p) (SP R C p) ≤
      scoreP (EP R C p) (qP R C p) (max (qP R C p : ℝ) ((EP R C p : ℝ) ^ 2 / 6)) :=
  scoreP_anti (max_le (SP_ge_q p) (SP_ge p)) (lt_of_lt_of_le (by norm_num) (dP_ge p))

/-- Points: 55 ≤ Σ of the scores at `S = max(q, E²/6)`, for any 14-cover. -/
theorem point_bound_max (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C) :
    (55 : ℝ) ≤ ∑ p, scoreP (EP R C p) (qP R C p) (max (qP R C p : ℝ) ((EP R C p : ℝ) ^ 2 / 6)) :=
  (point_bound R C hc).trans (Finset.sum_le_sum fun p _ => point_score_max p)

end Stage4b

namespace Cert48

theorem score_point (e q : ℕ) :
    ((score 0 e q).1 : ℝ) / ((score 0 e q).2 : ℝ) = scoreP e q (max (q : ℝ) ((e : ℝ) ^ 2 / 6)) := by
  simp only [score, ↓reduceIte]
  split_ifs with h
  · have hr : (e : ℝ) ^ 2 / 6 ≤ q := by
      have := (Int.cast_le (R := ℝ)).mpr h
      push_cast at this
      nlinarith
    rw [max_eq_left hr]
    unfold scoreP
    push_cast
    congr 1 <;> ring
  · have hr : (q : ℝ) ≤ (e : ℝ) ^ 2 / 6 := by
      have := (Int.cast_lt (R := ℝ)).mpr (not_le.mp h)
      push_cast at this
      nlinarith
    rw [max_eq_right hr]
    unfold scoreP
    push_cast
    congr 1 <;> ring

theorem score_line (e q : ℕ) :
    ((score 1 e q).1 : ℝ) / ((score 1 e q).2 : ℝ) = scoreL e q := by
  simp only [score, one_ne_zero, ↓reduceIte]
  unfold scoreL
  push_cast
  congr 1 <;> ring

/-- A passed integer test `(λ g₁ + (U − P) g₂) bd ≤ bn g₂` with `g₂, bd > 0` is the real inequality (P). -/
theorem ineq_of_int {lam g1 g2 U P bn bd : ℤ} (h2 : 0 < g2) (hd : 0 < bd)
    (h : (lam * g1 + (U - P) * g2) * bd ≤ bn * g2) :
    (lam : ℝ) * ((g1 : ℝ) / g2) + ((U : ℝ) - P) ≤ (bn : ℝ) / bd := by
  have hg : (0 : ℝ) < g2 := by exact_mod_cast h2
  have hb : (0 : ℝ) < bd := by exact_mod_cast hd
  have hr := (Int.cast_le (R := ℝ)).mpr h
  push_cast at hr
  have e : (lam : ℝ) * ((g1 : ℝ) / g2) + ((U : ℝ) - P) = ((lam : ℝ) * g1 + ((U : ℝ) - P) * g2) / g2 := by
    field_simp
  rw [e, div_le_div_iff₀ hg hb]
  linarith

end Cert48

end PEqualNP.Outside.AG25Frame
