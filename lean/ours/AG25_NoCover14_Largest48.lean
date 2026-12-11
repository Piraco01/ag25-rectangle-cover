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

set_option maxRecDepth 4000

namespace PEqualNP.Outside.AG25Frame

open scoped BigOperators

namespace Board

/-- Zero lines of point `p` as a 30-bit mask (bit `j` set when `p` is not on line `j`). -/
def ZP (p : ℕ) : ℕ := (M.getD p 0) ^^^ (2 ^ 30 - 1)

/-- Zero points of line `j` as a 25-bit mask (checked against `M` by `LZ_ok`). -/
def LZ : List ℕ := [32472030, 31389629, 29224827, 24895223, 16236015, 16510910, 31973245, 31407867, 29293047,
  25032655, 25083774, 16644861, 32241147, 30928855, 29319087, 28833534, 25128445, 16703451, 32358327, 31193967,
  31317502, 29081565, 24640443, 16742263, 32435951, 33554400, 33553439, 33522687, 32538623, 1048575]

def andAll (n : ℕ) (xs : List ℕ) : ℕ := xs.foldr (· &&& ·) (2 ^ n - 1)

def popc (n m : ℕ) : ℕ := ((List.range n).map fun j => if m.testBit j then 1 else 0).sum

theorem LZ_ok : ∀ p : Fin 25, ∀ j : Fin 30,
    (LZ.getD j.val 0).testBit p.val = !(M.getD p.val 0).testBit j.val := by
  decide +kernel

theorem testBit_andAll (n : ℕ) (xs : List ℕ) (j : ℕ) (hj : j < n) :
    (andAll n xs).testBit j = xs.all (fun x => x.testBit j) := by
  induction xs with
  | nil => simp [andAll, Nat.testBit_two_pow_sub_one, hj]
  | cons x xs ih =>
    simp only [andAll, List.foldr_cons, Nat.testBit_and, List.all_cons] at ih ⊢
    rw [ih]

theorem zz_one_iff (p : Fin 25) (l : LIx) : zz p l = 1 ↔ (ZP p.val).testBit (lj l).val = true := by
  have hj := (lj l).isLt
  unfold zz ZP
  rw [Nat.testBit_xor, Nat.testBit_two_pow_sub_one]
  cases (M.getD p.val 0).testBit (lj l).val <;> simp [hj]

theorem zz_one_iff' (p : Fin 25) (l : LIx) : zz p l = 1 ↔ (LZ.getD (lj l).val 0).testBit p.val = true := by
  rw [LZ_ok p (lj l)]
  unfold zz
  cases (M.getD p.val 0).testBit (lj l).val <;> simp

theorem card_bits (n m : ℕ) :
    (Finset.univ.filter fun j : Fin n => m.testBit j.val = true).card = popc n m := by
  rw [Finset.card_filter, popc, Fin.sum_univ_eq_sum_range (fun j => if m.testBit j = true then 1 else 0),
    Finset.sum_eq_multiset_sum, Finset.range_val, Multiset.range, Multiset.map_coe, Multiset.sum_coe]

def ljE : LIx ≃ Fin 30 where
  toFun := lj
  invFun j := (⟨j.val / 5, by omega⟩, ⟨j.val % 5, by omega⟩)
  left_inv := by
    rintro ⟨d, c⟩
    simp only [lj, Prod.mk.injEq]
    constructor <;> ext <;> simp; omega
  right_inv := by
    intro j
    ext
    simp only [lj]
    omega

theorem card_LIx (P : Fin 30 → Prop) [DecidablePred P] :
    (Finset.univ.filter fun l : LIx => P (lj l)).card = (Finset.univ.filter P).card := by
  rw [← Fintype.card_subtype, ← Fintype.card_subtype]
  exact Fintype.card_congr (ljE.subtypeEquiv (fun _ => Iff.rfl))

/-- Common zero lines of a list of points. -/
theorem comL_eq (ps : List (Fin 25)) :
    (Finset.univ.filter fun l : LIx => ∀ p ∈ ps, zz p l = 1).card =
      popc 30 (andAll 30 (ps.map fun p => ZP p.val)) := by
  have h : ∀ l : LIx, (∀ p ∈ ps, zz p l = 1) ↔
      (andAll 30 (ps.map fun p => ZP p.val)).testBit (lj l).val = true := by
    intro l
    rw [testBit_andAll _ _ _ (lj l).isLt]
    simp [List.all_eq_true, zz_one_iff]
  simp_rw [h]
  rw [card_LIx (fun j => (andAll 30 (ps.map fun p => ZP p.val)).testBit j.val = true), card_bits]

/-- Common zero points of a list of lines. -/
theorem comP_eq (ls : List LIx) :
    (Finset.univ.filter fun p : Fin 25 => ∀ l ∈ ls, zz p l = 1).card =
      popc 25 (andAll 25 (ls.map fun l => LZ.getD (lj l).val 0)) := by
  have h : ∀ p : Fin 25, (∀ l ∈ ls, zz p l = 1) ↔
      (andAll 25 (ls.map fun l => LZ.getD (lj l).val 0)).testBit p.val = true := by
    intro p
    rw [testBit_andAll _ _ _ p.isLt]
    simp [List.all_eq_true, zz_one_iff']
  simp_rw [h]
  rw [card_bits]

/-! Kernel facts on sorted tuples, one small check per first index (memory). -/

def all1 (n : ℕ) (P : ℕ → Bool) : Bool := (List.range n).all P
def all2 (n : ℕ) (P : ℕ → ℕ → Bool) (a : ℕ) : Bool :=
  (List.range n).all fun b => !decide (a < b) || P a b
def all3 (n : ℕ) (P : ℕ → ℕ → ℕ → Bool) (a : ℕ) : Bool :=
  (List.range n).all fun b => !decide (a < b) || (List.range n).all fun c => !decide (b < c) || P a b c
def all4 (n : ℕ) (P : ℕ → ℕ → ℕ → ℕ → Bool) (a : ℕ) : Bool :=
  (List.range n).all fun b => !decide (a < b) || (List.range n).all fun c => !decide (b < c) ||
    (List.range n).all fun d => !decide (c < d) || P a b c d

theorem all3_sound {n : ℕ} {P : ℕ → ℕ → ℕ → Bool} {a : ℕ} (h : all3 n P a = true) :
    ∀ b c, a < b → b < c → c < n → P a b c = true := by
  intro b c hab hbc hc
  simp only [all3, List.all_eq_true, List.mem_range, Bool.or_eq_true, Bool.not_eq_true',
    decide_eq_false_iff_not] at h
  rcases h b (by omega) with h1 | h1
  · omega
  rcases h1 c hc with h2 | h2
  · omega
  exact h2

theorem all4_sound {n : ℕ} {P : ℕ → ℕ → ℕ → ℕ → Bool} {a : ℕ} (h : all4 n P a = true) :
    ∀ b c d, a < b → b < c → c < d → d < n → P a b c d = true := by
  intro b c d hab hbc hcd hd
  simp only [all4, List.all_eq_true, List.mem_range, Bool.or_eq_true, Bool.not_eq_true',
    decide_eq_false_iff_not] at h
  rcases h b (by omega) with h1 | h1
  · omega
  rcases h1 c (by omega) with h2 | h2
  · omega
  rcases h2 d hd with h3 | h3
  · omega
  exact h3

def LM (j : ℕ) : ℕ := LZ.getD j 0

def P3 (a b c : ℕ) : Bool := [14, 15].contains (popc 30 (andAll 30 [ZP a, ZP b, ZP c]))
def P4 (a b c d : ℕ) : Bool := [9, 11, 12].contains (popc 30 (andAll 30 [ZP a, ZP b, ZP c, ZP d]))
def L3 (a b c : ℕ) : Bool := decide (popc 25 (andAll 25 [LM a, LM b, LM c]) ≤ 13)
def L4 (a b c d : ℕ) : Bool := decide (popc 25 (andAll 25 [LM a, LM b, LM c, LM d]) ≤ 11)

theorem pts1 : ∀ a : Fin 25, popc 30 (andAll 30 [ZP a.val]) = 24 := by decide +kernel
theorem pts2 : ∀ a b : Fin 25, a < b → popc 30 (andAll 30 [ZP a.val, ZP b.val]) = 19 := by decide +kernel
theorem lns1 : ∀ a : Fin 30, popc 25 (andAll 25 [LM a.val]) ≤ 20 := by decide +kernel
theorem lns2 : ∀ a b : Fin 30, a < b → popc 25 (andAll 25 [LM a.val, LM b.val]) ≤ 16 := by decide +kernel

theorem pts3_0 : all3 25 P3 0 = true := by decide +kernel
theorem pts3_1 : all3 25 P3 1 = true := by decide +kernel
theorem pts3_2 : all3 25 P3 2 = true := by decide +kernel
theorem pts3_3 : all3 25 P3 3 = true := by decide +kernel
theorem pts3_4 : all3 25 P3 4 = true := by decide +kernel
theorem pts3_5 : all3 25 P3 5 = true := by decide +kernel
theorem pts3_6 : all3 25 P3 6 = true := by decide +kernel
theorem pts3_7 : all3 25 P3 7 = true := by decide +kernel
theorem pts3_8 : all3 25 P3 8 = true := by decide +kernel
theorem pts3_9 : all3 25 P3 9 = true := by decide +kernel
theorem pts3_10 : all3 25 P3 10 = true := by decide +kernel
theorem pts3_11 : all3 25 P3 11 = true := by decide +kernel
theorem pts3_12 : all3 25 P3 12 = true := by decide +kernel
theorem pts3_13 : all3 25 P3 13 = true := by decide +kernel
theorem pts3_14 : all3 25 P3 14 = true := by decide +kernel
theorem pts3_15 : all3 25 P3 15 = true := by decide +kernel
theorem pts3_16 : all3 25 P3 16 = true := by decide +kernel
theorem pts3_17 : all3 25 P3 17 = true := by decide +kernel
theorem pts3_18 : all3 25 P3 18 = true := by decide +kernel
theorem pts3_19 : all3 25 P3 19 = true := by decide +kernel
theorem pts3_20 : all3 25 P3 20 = true := by decide +kernel
theorem pts3_21 : all3 25 P3 21 = true := by decide +kernel
theorem pts3_22 : all3 25 P3 22 = true := by decide +kernel
theorem pts3_23 : all3 25 P3 23 = true := by decide +kernel
theorem pts3_24 : all3 25 P3 24 = true := by decide +kernel

theorem pts3_all : ∀ a < 25, all3 25 P3 a = true := by
  intro a ha
  interval_cases a
  · exact pts3_0
  · exact pts3_1
  · exact pts3_2
  · exact pts3_3
  · exact pts3_4
  · exact pts3_5
  · exact pts3_6
  · exact pts3_7
  · exact pts3_8
  · exact pts3_9
  · exact pts3_10
  · exact pts3_11
  · exact pts3_12
  · exact pts3_13
  · exact pts3_14
  · exact pts3_15
  · exact pts3_16
  · exact pts3_17
  · exact pts3_18
  · exact pts3_19
  · exact pts3_20
  · exact pts3_21
  · exact pts3_22
  · exact pts3_23
  · exact pts3_24

theorem pts4_0 : all4 25 P4 0 = true := by decide +kernel
theorem pts4_1 : all4 25 P4 1 = true := by decide +kernel
theorem pts4_2 : all4 25 P4 2 = true := by decide +kernel
theorem pts4_3 : all4 25 P4 3 = true := by decide +kernel
theorem pts4_4 : all4 25 P4 4 = true := by decide +kernel
theorem pts4_5 : all4 25 P4 5 = true := by decide +kernel
theorem pts4_6 : all4 25 P4 6 = true := by decide +kernel
theorem pts4_7 : all4 25 P4 7 = true := by decide +kernel
theorem pts4_8 : all4 25 P4 8 = true := by decide +kernel
theorem pts4_9 : all4 25 P4 9 = true := by decide +kernel
theorem pts4_10 : all4 25 P4 10 = true := by decide +kernel
theorem pts4_11 : all4 25 P4 11 = true := by decide +kernel
theorem pts4_12 : all4 25 P4 12 = true := by decide +kernel
theorem pts4_13 : all4 25 P4 13 = true := by decide +kernel
theorem pts4_14 : all4 25 P4 14 = true := by decide +kernel
theorem pts4_15 : all4 25 P4 15 = true := by decide +kernel
theorem pts4_16 : all4 25 P4 16 = true := by decide +kernel
theorem pts4_17 : all4 25 P4 17 = true := by decide +kernel
theorem pts4_18 : all4 25 P4 18 = true := by decide +kernel
theorem pts4_19 : all4 25 P4 19 = true := by decide +kernel
theorem pts4_20 : all4 25 P4 20 = true := by decide +kernel
theorem pts4_21 : all4 25 P4 21 = true := by decide +kernel
theorem pts4_22 : all4 25 P4 22 = true := by decide +kernel
theorem pts4_23 : all4 25 P4 23 = true := by decide +kernel
theorem pts4_24 : all4 25 P4 24 = true := by decide +kernel

theorem pts4_all : ∀ a < 25, all4 25 P4 a = true := by
  intro a ha
  interval_cases a
  · exact pts4_0
  · exact pts4_1
  · exact pts4_2
  · exact pts4_3
  · exact pts4_4
  · exact pts4_5
  · exact pts4_6
  · exact pts4_7
  · exact pts4_8
  · exact pts4_9
  · exact pts4_10
  · exact pts4_11
  · exact pts4_12
  · exact pts4_13
  · exact pts4_14
  · exact pts4_15
  · exact pts4_16
  · exact pts4_17
  · exact pts4_18
  · exact pts4_19
  · exact pts4_20
  · exact pts4_21
  · exact pts4_22
  · exact pts4_23
  · exact pts4_24

theorem lns3_0 : all3 30 L3 0 = true := by decide +kernel
theorem lns3_1 : all3 30 L3 1 = true := by decide +kernel
theorem lns3_2 : all3 30 L3 2 = true := by decide +kernel
theorem lns3_3 : all3 30 L3 3 = true := by decide +kernel
theorem lns3_4 : all3 30 L3 4 = true := by decide +kernel
theorem lns3_5 : all3 30 L3 5 = true := by decide +kernel
theorem lns3_6 : all3 30 L3 6 = true := by decide +kernel
theorem lns3_7 : all3 30 L3 7 = true := by decide +kernel
theorem lns3_8 : all3 30 L3 8 = true := by decide +kernel
theorem lns3_9 : all3 30 L3 9 = true := by decide +kernel
theorem lns3_10 : all3 30 L3 10 = true := by decide +kernel
theorem lns3_11 : all3 30 L3 11 = true := by decide +kernel
theorem lns3_12 : all3 30 L3 12 = true := by decide +kernel
theorem lns3_13 : all3 30 L3 13 = true := by decide +kernel
theorem lns3_14 : all3 30 L3 14 = true := by decide +kernel
theorem lns3_15 : all3 30 L3 15 = true := by decide +kernel
theorem lns3_16 : all3 30 L3 16 = true := by decide +kernel
theorem lns3_17 : all3 30 L3 17 = true := by decide +kernel
theorem lns3_18 : all3 30 L3 18 = true := by decide +kernel
theorem lns3_19 : all3 30 L3 19 = true := by decide +kernel
theorem lns3_20 : all3 30 L3 20 = true := by decide +kernel
theorem lns3_21 : all3 30 L3 21 = true := by decide +kernel
theorem lns3_22 : all3 30 L3 22 = true := by decide +kernel
theorem lns3_23 : all3 30 L3 23 = true := by decide +kernel
theorem lns3_24 : all3 30 L3 24 = true := by decide +kernel
theorem lns3_25 : all3 30 L3 25 = true := by decide +kernel
theorem lns3_26 : all3 30 L3 26 = true := by decide +kernel
theorem lns3_27 : all3 30 L3 27 = true := by decide +kernel
theorem lns3_28 : all3 30 L3 28 = true := by decide +kernel
theorem lns3_29 : all3 30 L3 29 = true := by decide +kernel

theorem lns3_all : ∀ a < 30, all3 30 L3 a = true := by
  intro a ha
  interval_cases a
  · exact lns3_0
  · exact lns3_1
  · exact lns3_2
  · exact lns3_3
  · exact lns3_4
  · exact lns3_5
  · exact lns3_6
  · exact lns3_7
  · exact lns3_8
  · exact lns3_9
  · exact lns3_10
  · exact lns3_11
  · exact lns3_12
  · exact lns3_13
  · exact lns3_14
  · exact lns3_15
  · exact lns3_16
  · exact lns3_17
  · exact lns3_18
  · exact lns3_19
  · exact lns3_20
  · exact lns3_21
  · exact lns3_22
  · exact lns3_23
  · exact lns3_24
  · exact lns3_25
  · exact lns3_26
  · exact lns3_27
  · exact lns3_28
  · exact lns3_29

theorem lns4_0 : all4 30 L4 0 = true := by decide +kernel
theorem lns4_1 : all4 30 L4 1 = true := by decide +kernel
theorem lns4_2 : all4 30 L4 2 = true := by decide +kernel
theorem lns4_3 : all4 30 L4 3 = true := by decide +kernel
theorem lns4_4 : all4 30 L4 4 = true := by decide +kernel
theorem lns4_5 : all4 30 L4 5 = true := by decide +kernel
theorem lns4_6 : all4 30 L4 6 = true := by decide +kernel
theorem lns4_7 : all4 30 L4 7 = true := by decide +kernel
theorem lns4_8 : all4 30 L4 8 = true := by decide +kernel
theorem lns4_9 : all4 30 L4 9 = true := by decide +kernel
theorem lns4_10 : all4 30 L4 10 = true := by decide +kernel
theorem lns4_11 : all4 30 L4 11 = true := by decide +kernel
theorem lns4_12 : all4 30 L4 12 = true := by decide +kernel
theorem lns4_13 : all4 30 L4 13 = true := by decide +kernel
theorem lns4_14 : all4 30 L4 14 = true := by decide +kernel
theorem lns4_15 : all4 30 L4 15 = true := by decide +kernel
theorem lns4_16 : all4 30 L4 16 = true := by decide +kernel
theorem lns4_17 : all4 30 L4 17 = true := by decide +kernel
theorem lns4_18 : all4 30 L4 18 = true := by decide +kernel
theorem lns4_19 : all4 30 L4 19 = true := by decide +kernel
theorem lns4_20 : all4 30 L4 20 = true := by decide +kernel
theorem lns4_21 : all4 30 L4 21 = true := by decide +kernel
theorem lns4_22 : all4 30 L4 22 = true := by decide +kernel
theorem lns4_23 : all4 30 L4 23 = true := by decide +kernel
theorem lns4_24 : all4 30 L4 24 = true := by decide +kernel
theorem lns4_25 : all4 30 L4 25 = true := by decide +kernel
theorem lns4_26 : all4 30 L4 26 = true := by decide +kernel
theorem lns4_27 : all4 30 L4 27 = true := by decide +kernel
theorem lns4_28 : all4 30 L4 28 = true := by decide +kernel
theorem lns4_29 : all4 30 L4 29 = true := by decide +kernel

theorem lns4_all : ∀ a < 30, all4 30 L4 a = true := by
  intro a ha
  interval_cases a
  · exact lns4_0
  · exact lns4_1
  · exact lns4_2
  · exact lns4_3
  · exact lns4_4
  · exact lns4_5
  · exact lns4_6
  · exact lns4_7
  · exact lns4_8
  · exact lns4_9
  · exact lns4_10
  · exact lns4_11
  · exact lns4_12
  · exact lns4_13
  · exact lns4_14
  · exact lns4_15
  · exact lns4_16
  · exact lns4_17
  · exact lns4_18
  · exact lns4_19
  · exact lns4_20
  · exact lns4_21
  · exact lns4_22
  · exact lns4_23
  · exact lns4_24
  · exact lns4_25
  · exact lns4_26
  · exact lns4_27
  · exact lns4_28
  · exact lns4_29

end Board

end PEqualNP.Outside.AG25Frame

namespace PEqualNP.Outside.AG25Frame

open scoped BigOperators

namespace Board

/-- Common zero lines of a point set, and common zero points of a line set. -/
def cl (X : Finset (Fin 25)) : ℕ := (Finset.univ.filter fun l : LIx => ∀ p ∈ X, zz p l = 1).card
def cp (Y : Finset LIx) : ℕ := (Finset.univ.filter fun p : Fin 25 => ∀ l ∈ Y, zz p l = 1).card

theorem cl_sort (X : Finset (Fin 25)) :
    cl X = popc 30 (andAll 30 ((X.sort).map fun p => ZP p.val)) := by
  unfold cl
  have h : (Finset.univ.filter fun l : LIx => ∀ p ∈ X, zz p l = 1) =
      Finset.univ.filter fun l : LIx => ∀ p ∈ X.sort, zz p l = 1 := by
    ext l
    simp only [Finset.mem_filter, Finset.mem_univ, true_and, Finset.mem_sort]
  rw [h, comL_eq]

theorem cp_sort (Y : Finset LIx) :
    cp Y = popc 25 (andAll 25 (((Y.map ljE.toEmbedding).sort).map fun j => LM j.val)) := by
  rw [← card_bits]
  unfold cp
  congr 1
  ext p
  simp only [Finset.mem_filter, Finset.mem_univ, true_and]
  rw [testBit_andAll _ _ _ p.isLt]
  simp only [List.all_eq_true, List.mem_map, Finset.mem_sort, Finset.mem_map, forall_exists_index,
    and_imp]
  constructor
  · rintro h _ j l hl rfl rfl
    exact (zz_one_iff' p l).mp (h l hl)
  · intro h l hl
    exact (zz_one_iff' p l).mpr (h _ (lj l) l hl rfl rfl)

theorem list_two {α : Type*} [LinearOrder α] (L : List α) (hl : L.length = 2)
    (hs : L.Pairwise (· < ·)) : ∃ a b, a < b ∧ L = [a, b] := by
  rcases L with _ | ⟨a, _ | ⟨b, _ | ⟨c, t⟩⟩⟩ <;> simp at hl
  exact ⟨a, b, List.rel_of_pairwise_cons hs (by simp), rfl⟩

theorem list_three {α : Type*} [LinearOrder α] (L : List α) (hl : L.length = 3)
    (hs : L.Pairwise (· < ·)) : ∃ a b c, a < b ∧ b < c ∧ L = [a, b, c] := by
  rcases L with _ | ⟨a, _ | ⟨b, _ | ⟨c, _ | ⟨d, t⟩⟩⟩⟩ <;> simp at hl
  exact ⟨a, b, c, List.rel_of_pairwise_cons hs (by simp), List.rel_of_pairwise_cons hs.of_cons (by simp), rfl⟩

theorem list_four {α : Type*} [LinearOrder α] (L : List α) (hl : L.length = 4)
    (hs : L.Pairwise (· < ·)) : ∃ a b c d, a < b ∧ b < c ∧ c < d ∧ L = [a, b, c, d] := by
  rcases L with _ | ⟨a, _ | ⟨b, _ | ⟨c, _ | ⟨d, _ | ⟨e, t⟩⟩⟩⟩⟩ <;> simp at hl
  exact ⟨a, b, c, d, List.rel_of_pairwise_cons hs (by simp), List.rel_of_pairwise_cons hs.of_cons (by simp),
    List.rel_of_pairwise_cons hs.of_cons.of_cons (by simp), rfl⟩

theorem sort_len {α : Type*} [LinearOrder α] (X : Finset α) : X.sort.length = X.card :=
  Finset.length_sort (fun a b => a ≤ b)

theorem sort_lt {α : Type*} [LinearOrder α] (X : Finset α) : X.sort.Pairwise (· < ·) :=
  (Finset.sortedLT_sort X).pairwise

/-! ### Points: common zero lines of 1, 2, 3, 4 points -/

theorem cl_one (X : Finset (Fin 25)) (h : X.card = 1) : cl X = 24 := by
  obtain ⟨a, rfl⟩ := Finset.card_eq_one.mp h
  rw [cl_sort, Finset.sort_singleton]
  exact pts1 a

theorem cl_two (X : Finset (Fin 25)) (h : X.card = 2) : cl X = 19 := by
  obtain ⟨a, b, hab, hL⟩ := list_two X.sort (by rw [sort_len, h]) (sort_lt X)
  rw [cl_sort, hL]
  exact pts2 a b hab

theorem cl_three (X : Finset (Fin 25)) (h : X.card = 3) : cl X = 14 ∨ cl X = 15 := by
  obtain ⟨a, b, c, hab, hbc, hL⟩ := list_three X.sort (by rw [sort_len, h]) (sort_lt X)
  have hk := all3_sound (pts3_all a.val a.isLt) b.val c.val hab hbc c.isLt
  rw [cl_sort, hL]
  unfold P3 at hk
  simpa using hk

theorem cl_four (X : Finset (Fin 25)) (h : X.card = 4) : cl X = 9 ∨ cl X = 11 ∨ cl X = 12 := by
  obtain ⟨a, b, c, d, hab, hbc, hcd, hL⟩ := list_four X.sort (by rw [sort_len, h]) (sort_lt X)
  have hk := all4_sound (pts4_all a.val a.isLt) b.val c.val d.val hab hbc hcd d.isLt
  rw [cl_sort, hL]
  unfold P4 at hk
  simpa using hk

/-! ### Lines: common zero points of 1, 2, 3, 4 lines -/

theorem cp_one (Y : Finset LIx) (h : Y.card = 1) : cp Y ≤ 20 := by
  obtain ⟨a, ha⟩ := Finset.card_eq_one.mp (show (Y.map ljE.toEmbedding).card = 1 by rw [Finset.card_map, h])
  rw [cp_sort, ha, Finset.sort_singleton]
  exact lns1 a

theorem cp_two (Y : Finset LIx) (h : Y.card = 2) : cp Y ≤ 16 := by
  obtain ⟨a, b, hab, hL⟩ := list_two (Y.map ljE.toEmbedding).sort
    (by rw [sort_len, Finset.card_map, h]) (sort_lt _)
  rw [cp_sort, hL]
  exact lns2 a b hab

theorem cp_three (Y : Finset LIx) (h : Y.card = 3) : cp Y ≤ 13 := by
  obtain ⟨a, b, c, hab, hbc, hL⟩ := list_three (Y.map ljE.toEmbedding).sort
    (by rw [sort_len, Finset.card_map, h]) (sort_lt _)
  have hk := all3_sound (lns3_all a.val a.isLt) b.val c.val hab hbc c.isLt
  rw [cp_sort, hL]
  unfold L3 at hk
  simpa using hk

theorem cp_four (Y : Finset LIx) (h : Y.card = 4) : cp Y ≤ 11 := by
  obtain ⟨a, b, c, d, hab, hbc, hcd, hL⟩ := list_four (Y.map ljE.toEmbedding).sort
    (by rw [sort_len, Finset.card_map, h]) (sort_lt _)
  have hk := all4_sound (lns4_all a.val a.isLt) b.val c.val d.val hab hbc hcd d.isLt
  rw [cp_sort, hL]
  unfold L4 at hk
  simpa using hk

/-! ### Shapes of maximal rectangles -/

/-- The facts that fix the shape of a maximal all-zero rectangle. -/
theorem shape_facts (R : Finset (Fin 25)) (C : Finset LIx)
    (hrect : ∀ p ∈ R, ∀ l ∈ C, zz p l = 1) (hmax : ∀ l, (∀ p ∈ R, zz p l = 1) → l ∈ C) :
    (R.card = 1 → C.card = 24) ∧ (R.card = 2 → C.card = 19) ∧
    (R.card = 3 → C.card = 14 ∨ C.card = 15) ∧ (R.card = 4 → C.card = 9 ∨ C.card = 11 ∨ C.card = 12) ∧
    (4 ≤ R.card → C.card ≤ 12) ∧ (1 ≤ C.card → R.card ≤ 20) ∧ (2 ≤ C.card → R.card ≤ 16) ∧
    (3 ≤ C.card → R.card ≤ 13) ∧ (4 ≤ C.card → R.card ≤ 11) := by
  have hC : C.card = cl R := by
    unfold cl
    congr 1
    ext l
    simp only [Finset.mem_filter, Finset.mem_univ, true_and]
    exact ⟨fun hl p hp => hrect p hp l hl, hmax l⟩
  have hsubL (T : Finset (Fin 25)) (hT : T ⊆ R) : C.card ≤ cl T := by
    apply Finset.card_le_card
    intro l hl
    simp only [Finset.mem_filter, Finset.mem_univ, true_and]
    exact fun p hp => hrect p (hT hp) l hl
  have hsubP (T : Finset LIx) (hT : T ⊆ C) : R.card ≤ cp T := by
    apply Finset.card_le_card
    intro p hp
    simp only [Finset.mem_filter, Finset.mem_univ, true_and]
    exact fun l hl => hrect p hp l (hT hl)
  refine ⟨fun h => hC ▸ cl_one R h, fun h => hC ▸ cl_two R h, fun h => hC ▸ cl_three R h,
    fun h => hC ▸ cl_four R h, ?_, ?_, ?_, ?_, ?_⟩
  · intro h
    obtain ⟨T, hT, hc⟩ := Finset.exists_subset_card_eq h
    have := hsubL T hT
    rcases cl_four T hc with h' | h' | h' <;> omega
  · intro h
    obtain ⟨T, hT, hc⟩ := Finset.exists_subset_card_eq h
    exact (hsubP T hT).trans (cp_one T hc)
  · intro h
    obtain ⟨T, hT, hc⟩ := Finset.exists_subset_card_eq h
    exact (hsubP T hT).trans (cp_two T hc)
  · intro h
    obtain ⟨T, hT, hc⟩ := Finset.exists_subset_card_eq h
    exact (hsubP T hT).trans (cp_three T hc)
  · intro h
    obtain ⟨T, hT, hc⟩ := Finset.exists_subset_card_eq h
    exact (hsubP T hT).trans (cp_four T hc)

set_option synthInstance.maxSize 2048 in
set_option synthInstance.maxHeartbeats 400000 in
theorem classify_check : ∀ h : Fin 26, ∀ w : Fin 31,
    (h.val = 1 → w.val = 24) → (h.val = 2 → w.val = 19) → (h.val = 3 → w.val = 14 ∨ w.val = 15) →
    (h.val = 4 → w.val = 9 ∨ w.val = 11 ∨ w.val = 12) → (4 ≤ h.val → w.val ≤ 12) →
    (1 ≤ w.val → h.val ≤ 20) → (2 ≤ w.val → h.val ≤ 16) → (3 ≤ w.val → h.val ≤ 13) →
    (4 ≤ w.val → h.val ≤ 11) → 38 ≤ h.val * w.val → h.val * w.val ≤ 48 →
    (h.val, w.val) ∈ Cert48.shapes := by
  decide +kernel

/-- Every maximal all-zero rectangle of area 38 to 48 has one of the 16 certificate shapes. -/
theorem classify (R : Finset (Fin 25)) (C : Finset LIx)
    (hrect : ∀ p ∈ R, ∀ l ∈ C, zz p l = 1) (hmax : ∀ l, (∀ p ∈ R, zz p l = 1) → l ∈ C)
    (hlo : 38 ≤ R.card * C.card) (hhi : R.card * C.card ≤ 48) :
    (R.card, C.card) ∈ Cert48.shapes := by
  obtain ⟨f1, f2, f3, f4, f5, f6, f7, f8, f9⟩ := shape_facts R C hrect hmax
  have hR : R.card < 26 := by
    have := Finset.card_le_univ R
    simp at this
    omega
  have hCc : C.card < 31 := by
    have := Finset.card_le_univ C
    simp at this
    omega
  exact classify_check ⟨R.card, hR⟩ ⟨C.card, hCc⟩ f1 f2 f3 f4 f5 f6 f7 f8 f9 hlo hhi

end Board



open scoped BigOperators

namespace Cert48

/-- `Σ cᵢ f(shapeᵢ)` over a count vector and a shape list. -/
def tot (f : ℕ × ℕ → ℕ) : List ℕ → List (ℕ × ℕ) → ℕ
  | v :: c, hw :: shs => v * f hw + tot f c shs
  | _, _ => 0

theorem mem_fold (s : ℕ) : ∀ (shs : List (ℕ × ℕ)) (c : List ℕ) (acc : List (List ℕ × ℕ × ℕ × ℕ))
    (pre : List ℕ) (w d n : ℕ), (pre, w, d, n) ∈ acc → c.length = shs.length →
    w + tot (wd s) c shs ≤ zs s + em s → d + tot cost c shs ≤ budget → n + c.sum ≤ 14 →
    (pre ++ c, w + tot (wd s) c shs, d + tot cost c shs, n + c.sum) ∈
      shs.foldl (fun acc hw => acc.flatMap (extend s hw)) acc := by
  intro shs
  induction shs with
  | nil =>
    intro c acc pre w d n hm hl _ _ _
    rw [List.length_nil, List.length_eq_zero_iff] at hl
    subst hl
    simpa [tot] using hm
  | cons hw shs ih =>
    intro c acc pre w d n hm hl hw' hd' hn'
    rcases c with _ | ⟨v, c⟩
    · simp at hl
    simp only [List.length_cons, Nat.add_right_cancel_iff] at hl
    simp only [tot, List.sum_cons] at hw' hd' hn'
    have hstep : (pre ++ [v], w + v * wd s hw, d + v * cost hw, n + v) ∈ acc.flatMap (extend s hw) := by
      rw [List.mem_flatMap]
      refine ⟨(pre, w, d, n), hm, ?_⟩
      unfold extend
      rw [List.mem_filterMap]
      refine ⟨v, List.mem_range.mpr (by omega), ?_⟩
      dsimp only
      split_ifs with hc
      · rfl
      · exact absurd ⟨by omega, by omega, by omega⟩ hc
    have h := ih c _ (pre ++ [v]) (w + v * wd s hw) (d + v * cost hw) (n + v) hstep hl
      (by omega) (by omega) (by omega)
    simp only [List.foldl_cons, tot, List.sum_cons, List.append_assoc, List.singleton_append] at h ⊢
    convert h using 2
    refine Prod.ext ?_ (Prod.ext ?_ ?_) <;> dsimp only <;> omega

/-- A count vector with total width in [zeros, zeros + emax], deficit ≤ budget and ≤ 14 rectangles is a profile. -/
theorem mem_profiles (s : ℕ) (c : List ℕ) (hl : c.length = shapes.length)
    (hw0 : zs s ≤ tot (wd s) c shapes) (hw : tot (wd s) c shapes ≤ zs s + em s)
    (hd : tot cost c shapes ≤ budget) (hn : c.sum ≤ 14) :
    (c, tot (wd s) c shapes - zs s) ∈ profiles s := by
  have h := mem_fold s shapes c [([], 0, 0, 0)] [] 0 0 0 (List.mem_singleton.mpr rfl) hl
    (by simpa using hw) (by simpa using hd) (by simpa using hn)
  simp only [List.nil_append, Nat.zero_add] at h
  unfold profiles
  rw [List.mem_filterMap]
  refine ⟨_, h, ?_⟩
  dsimp only
  rw [ite_eq_left hw0]

/-! ### Sub-multisets, the best tag per weight, and the patterns -/

theorem mem_subs : ∀ (c t : List ℕ), List.Forall₂ (· ≤ ·) t c → t ∈ subs c := by
  intro c
  induction c with
  | nil =>
    intro t h
    rw [List.forall₂_nil_right_iff] at h
    subst h
    simp [subs]
  | cons v c ih =>
    intro t h
    rcases t with _ | ⟨x, t⟩
    · simp at h
    rw [List.forall₂_cons] at h
    simp only [subs, List.mem_flatMap, List.mem_range, List.mem_map, List.cons.injEq]
    exact ⟨x, by omega, t, ih t h.2, rfl, rfl⟩

/-- `x` holds a value at least `u`. -/
def oge (x : Option ℤ) (u : ℤ) : Prop := ∃ b, x = some b ∧ u ≤ b

theorem oge_omax_self (b : Option ℤ) (u : ℤ) : oge (omax b u) u := by
  cases b <;> simp [omax, oge]

theorem oge_omax_mono {b : Option ℤ} {u' : ℤ} (h : oge b u') (u : ℤ) : oge (omax b u) u' := by
  obtain ⟨a, rfl, ha⟩ := h
  exact ⟨max a u, rfl, le_trans ha (le_max_left _ _)⟩

theorem upd_length : ∀ (bs : List (Option ℤ)) (i : ℕ) (u : ℤ), (upd bs i u).length = bs.length
  | [], _, _ => rfl
  | _ :: _, 0, _ => rfl
  | _ :: bs, i + 1, u => by simp [upd, upd_length bs i u]

theorem upd_self : ∀ (bs : List (Option ℤ)) (i : ℕ) (u : ℤ), i < bs.length → oge ((upd bs i u).getD i none) u
  | [], _, _, h => by simp at h
  | b :: _, 0, u, _ => by simpa [upd] using oge_omax_self b u
  | _ :: bs, i + 1, u, h => by simpa [upd] using upd_self bs i u (by simpa using h)

theorem upd_mono : ∀ (bs : List (Option ℤ)) (i j : ℕ) (u u' : ℤ), oge (bs.getD j none) u' →
    oge ((upd bs i u).getD j none) u'
  | [], _, _, _, _, h => h
  | b :: bs, 0, 0, u, u', h => by simpa [upd] using oge_omax_mono (by simpa using h) u
  | b :: bs, 0, j + 1, u, u', h => by simpa [upd] using h
  | b :: bs, i + 1, 0, u, u', h => by simpa [upd] using h
  | b :: bs, i + 1, j + 1, u, u', h => by simpa [upd] using upd_mono bs i j u u' (by simpa using h)

/-- One step of the `bestTags` fold. -/
def btStep (s : ℕ) (e : ℕ) (acc : List (Option ℤ)) (t : List ℕ) : List (Option ℤ) :=
  if 3 ≤ t.sum ∧ t.sum - 1 ≤ e ∧ wsum (1 - s) t ≤ zs (1 - s) + em (1 - s) then
    upd acc (t.sum - 1) (tagVal s t) else acc

theorem bestTags_eq (s : ℕ) (cfg : List ℕ) (e : ℕ) :
    bestTags s cfg e = (subs cfg).foldl (btStep s e) (List.replicate 14 none) := rfl

theorem btStep_length (s e : ℕ) (acc : List (Option ℤ)) (t : List ℕ) :
    (btStep s e acc t).length = acc.length := by
  unfold btStep
  split <;> simp [upd_length]

theorem fold_length (s e : ℕ) : ∀ (L : List (List ℕ)) (acc : List (Option ℤ)),
    (L.foldl (btStep s e) acc).length = acc.length
  | [], _ => rfl
  | t :: L, acc => by rw [List.foldl_cons, fold_length s e L, btStep_length]

theorem fold_mono (s e : ℕ) : ∀ (L : List (List ℕ)) (acc : List (Option ℤ)) (j : ℕ) (u' : ℤ),
    oge (acc.getD j none) u' → oge ((L.foldl (btStep s e) acc).getD j none) u'
  | [], _, _, _, h => h
  | t :: L, acc, j, u', h => by
    rw [List.foldl_cons]
    apply fold_mono s e L
    unfold btStep
    split
    · exact upd_mono _ _ _ _ _ h
    · exact h

theorem fold_hit (s e : ℕ) : ∀ (L : List (List ℕ)) (acc : List (Option ℤ)) (t : List ℕ), t ∈ L →
    3 ≤ t.sum → t.sum - 1 ≤ e → wsum (1 - s) t ≤ zs (1 - s) + em (1 - s) → t.sum - 1 < acc.length →
    oge ((L.foldl (btStep s e) acc).getD (t.sum - 1) none) (tagVal s t)
  | [], _, _, h, _, _, _, _ => by simp at h
  | a :: L, acc, t, h, h1, h2, h3, h4 => by
    rw [List.foldl_cons]
    rcases List.mem_cons.mp h with rfl | h
    · apply fold_mono
      unfold btStep
      rw [ite_eq_left ⟨h1, h2, h3⟩]
      exact upd_self _ _ _ h4
    · exact fold_hit s e L _ t h h1 h2 h3 (by rw [btStep_length]; exact h4)

/-- The best tag of weight `t.sum − 1` is at least the tag of any fitting sub-multiset `t`. -/
theorem bestTags_ge (s : ℕ) (cfg : List ℕ) (e : ℕ) (t : List ℕ) (ht : List.Forall₂ (· ≤ ·) t cfg)
    (h1 : 3 ≤ t.sum) (h2 : t.sum - 1 ≤ e) (h3 : wsum (1 - s) t ≤ zs (1 - s) + em (1 - s)) (h4 : t.sum ≤ 14) :
    oge ((bestTags s cfg e).getD (t.sum - 1) none) (tagVal s t) := by
  rw [bestTags_eq]
  exact fold_hit s e _ _ t (mem_subs cfg t ht) h1 h2 h3 (by simp; omega)

/-- Patterns: every non-increasing list from `avail`, each entry ≤ `mx`, sum ≤ `rem`, length ≤ `f`, is listed. -/
theorem mem_pats (avail : List ℕ) : ∀ (f : ℕ) (L : List ℕ) (rem mx : ℕ), L.Pairwise (· ≥ ·) →
    (∀ w ∈ L, w ∈ avail ∧ w ≤ mx) → L.sum ≤ rem → L.length ≤ f → L ∈ pats avail f rem mx
  | 0, L, rem, mx, _, _, _, hl => by
    rw [Nat.le_zero, List.length_eq_zero_iff] at hl
    subst hl
    simp [pats]
  | f + 1, [], rem, mx, _, _, _, _ => by simp [pats]
  | f + 1, w :: L, rem, mx, hs, hw, hsum, hl => by
    simp only [pats, List.mem_cons, List.mem_flatMap, List.mem_filter, List.mem_map]
    right
    rw [List.pairwise_cons] at hs
    have hw0 := hw w (List.mem_cons_self ..)
    simp only [List.sum_cons] at hsum
    refine ⟨w, ⟨hw0.1, by simp; omega⟩, L, ?_, rfl⟩
    apply mem_pats avail f L (rem - w) w hs.2
    · intro x hx
      exact ⟨(hw x (List.mem_cons_of_mem _ hx)).1, hs.1 x hx⟩
    · omega
    · simp at hl
      omega

/-! ### One vertex (a point or a line), from the kernel check -/

theorem sum_le_of_forall₂ : ∀ {t c : List ℕ}, List.Forall₂ (· ≤ ·) t c → t.sum ≤ c.sum
  | [], [], _ => le_rfl
  | _ :: _, _ :: _, List.Forall₂.cons h hr => by simp only [List.sum_cons]; have := sum_le_of_forall₂ hr; omega

theorem checkSide_ok (s : ℕ) (hs : s = 0 ∨ s = 1) : checkSide s = true := by
  rcases hs with rfl | rfl
  · exact checkSide0_ok
  · exact checkSide1_ok

theorem bd_pos (s : ℕ) : 0 < (if s = 0 then bd0 else bd1) := by
  have h := checkMeta_ok
  simp only [checkMeta, decide_eq_true_eq] at h
  split
  · exact h.2.2.2.1
  · exact h.2.2.2.2.1

/-- The inequality (P) at one vertex. `ex` are its cell excesses, `z` its zero indicator, `tv i` the shape-count
vector of the rectangles through cell `i` (needed only on heavy cells, excess ≥ 2). -/
theorem vertex_ineq (s : ℕ) (hs : s = 0 ∨ s = 1) {ι : Type*} [Fintype ι] [DecidableEq ι]
    (ex z : ι → ℕ) (tv : ι → List ℕ) (cfg : List ℕ)
    (hz : ∀ i, z i = 0 → ex i = 0) (hzs : (∑ i, z i) = zs s)
    (hprof : (cfg, ∑ i, ex i) ∈ profiles s) (hcnt : cfg.sum ≤ 14) (hE : (∑ i, ex i) ≤ 26)
    (htag : ∀ i, 2 ≤ ex i → List.Forall₂ (· ≤ ·) (tv i) cfg ∧ (tv i).sum = ex i + 1 ∧
      wsum (1 - s) (tv i) ≤ zs (1 - s) + em (1 - s)) :
    ((if s = 0 then lam0 else lam1 : ℤ) : ℝ) *
        (((score s (∑ i, ex i) (∑ i, ex i * ex i)).1 : ℝ) / ((score s (∑ i, ex i) (∑ i, ex i * ex i)).2 : ℝ)) +
      (((∑ i ∈ Finset.univ.filter (fun i => 2 ≤ ex i), tagVal s (tv i) : ℤ) : ℝ) -
        ((dot cfg (if s = 0 then pay0 else pay1) : ℤ) : ℝ)) ≤
      ((if s = 0 then bn0 else bn1 : ℤ) : ℝ) / ((if s = 0 then bd0 else bd1 : ℤ) : ℝ) := by
  set E := ∑ i, ex i with hEdef
  set H := Finset.univ.filter (fun i => 2 ≤ ex i) with hH
  set bu := bestTags s cfg E with hbu
  -- the best tag of each heavy cell's weight
  have hbest : ∀ i ∈ H, ∃ b, bu.getD (ex i) none = some b ∧ tagVal s (tv i) ≤ b := by
    intro i hi
    have h2 : 2 ≤ ex i := (Finset.mem_filter.mp hi).2
    obtain ⟨hf, hsum, hw⟩ := htag i h2
    have hle : ex i ≤ E := Finset.single_le_sum (f := ex) (fun _ _ => Nat.zero_le _) (Finset.mem_univ i)
    have h := bestTags_ge s cfg E (tv i) hf (by omega) (by omega) hw
      (by have := sum_le_of_forall₂ hf; omega)
    rw [hsum, Nat.add_sub_cancel] at h
    exact h
  -- the pattern
  let pt := Multiset.sort (H.val.map ex) (· ≥ ·)
  have hpt_perm : (pt : Multiset ℕ) = H.val.map ex := Multiset.sort_eq _ _
  have hpt_sum : pt.sum = ∑ i ∈ H, ex i := by
    rw [← Multiset.sum_coe, hpt_perm]
    rfl
  have hpt_len : pt.length = H.card := by
    rw [← Multiset.coe_card, hpt_perm, Multiset.card_map]
    rfl
  have hpt_mem : ∀ w ∈ pt, ∃ i ∈ H, ex i = w := by
    intro w hw
    have : w ∈ (pt : Multiset ℕ) := Multiset.mem_coe.mpr hw
    rw [hpt_perm, Multiset.mem_map] at this
    obtain ⟨i, hi, rfl⟩ := this
    exact ⟨i, hi, rfl⟩
  have hsplit : E = (∑ i ∈ H, ex i) + (Finset.univ.filter (fun i => ex i = 1)).card := by
    rw [hEdef, ← Finset.sum_filter_add_sum_filter_not Finset.univ (fun i => 2 ≤ ex i)]
    congr 1
    rw [Finset.card_eq_sum_ones, Finset.sum_filter, Finset.sum_filter]
    apply Finset.sum_congr rfl
    intro i _
    by_cases h2 : 2 ≤ ex i
    · simp [h2]; omega
    · by_cases h1 : ex i = 1 <;> simp [h2, h1]
      omega
  have hcells : H.card + (Finset.univ.filter (fun i => ex i = 1)).card ≤ zs s := by
    rw [← Finset.card_union_of_disjoint]
    · rw [← hzs, Finset.card_eq_sum_ones]
      calc (∑ i ∈ H ∪ Finset.univ.filter (fun i => ex i = 1), 1)
          ≤ ∑ i ∈ H ∪ Finset.univ.filter (fun i => ex i = 1), z i := by
            apply Finset.sum_le_sum
            intro i hi
            have : ex i ≠ 0 := by
              rcases Finset.mem_union.mp hi with h | h
              · have := (Finset.mem_filter.mp h).2; omega
              · have := (Finset.mem_filter.mp h).2; omega
            by_contra hc
            exact this (hz i (by omega))
        _ ≤ ∑ i, z i := Finset.sum_le_sum_of_subset (Finset.subset_univ _)
    · rw [Finset.disjoint_filter]
      intro i _ h2 h1
      omega
  have hsq : (∑ i, ex i * ex i) = (Finset.univ.filter (fun i => ex i = 1)).card +
      (pt.map fun w => w * w).sum := by
    have hm : (pt.map fun w => w * w).sum = ∑ i ∈ H, ex i * ex i := by
      rw [← Multiset.sum_coe, ← Multiset.map_coe, hpt_perm, Multiset.map_map]
      rfl
    rw [hm, ← Finset.sum_filter_add_sum_filter_not Finset.univ (fun i => 2 ≤ ex i), add_comm]
    congr 1
    rw [Finset.card_eq_sum_ones, Finset.sum_filter, Finset.sum_filter]
    apply Finset.sum_congr rfl
    intro i _
    by_cases h2 : 2 ≤ ex i
    · simp [h2]; omega
    · by_cases h1 : ex i = 1 <;> simp [h2, h1]
      have : ex i = 0 := by omega
      simp [this]
  -- the pattern is one the kernel checked
  have hchk := List.all_eq_true.mp (checkSide_ok s hs) _ hprof
  simp only [checkProfile, List.all_eq_true] at hchk
  have hmem : pt ∈ pats (((List.range 14).reverse).filter fun w => 2 ≤ w ∧ (bu.getD w none).isSome)
      E E (14 - 1) := by
    apply mem_pats
    · exact Multiset.pairwise_sort _ _
    · intro w hw
      obtain ⟨i, hi, rfl⟩ := hpt_mem w hw
      have h2 : 2 ≤ ex i := (Finset.mem_filter.mp hi).2
      obtain ⟨b, hb, _⟩ := hbest i hi
      have h14 : ex i < 14 := by
        obtain ⟨hf, hsum, _⟩ := htag i h2
        have := sum_le_of_forall₂ hf
        omega
      refine ⟨?_, by omega⟩
      simp only [List.mem_filter, List.mem_reverse, List.mem_range, decide_eq_true_eq]
      exact ⟨h14, h2, by rw [hb]; rfl⟩
    · rw [hpt_sum, hsplit]; omega
    · have : 2 * pt.length ≤ pt.sum := by
        rw [hpt_len, hpt_sum, mul_comm, Finset.card_eq_sum_ones, Finset.sum_mul]
        exact Finset.sum_le_sum fun i hi => by simpa using (Finset.mem_filter.mp hi).2
      have : pt.sum ≤ E := by rw [hpt_sum, hsplit]; omega
      omega
  have h := hchk pt hmem
  have hones : E - pt.sum = (Finset.univ.filter (fun i => ex i = 1)).card := by rw [hpt_sum, hsplit]; omega
  rw [hones, ite_eq_left (by rw [hpt_len]; exact hcells), ← hsq] at h
  simp only [Bool.and_eq_true, decide_eq_true_eq] at h
  obtain ⟨hg, hineq⟩ := h
  have hreal := ineq_of_int hg (bd_pos s) hineq
  -- the actual tags are at most the best ones
  have hU : (∑ i ∈ H, tagVal s (tv i)) ≤ (pt.map fun w => (bu.getD w none).getD 0).sum := by
    have hm : (pt.map fun w => (bu.getD w none).getD 0).sum = ∑ i ∈ H, (bu.getD (ex i) none).getD 0 := by
      rw [← Multiset.sum_coe, ← Multiset.map_coe, hpt_perm, Multiset.map_map]
      rfl
    rw [hm]
    apply Finset.sum_le_sum
    intro i hi
    obtain ⟨b, hb, hle⟩ := hbest i hi
    rw [hb]
    exact hle
  have hU' : ((∑ i ∈ H, tagVal s (tv i) : ℤ) : ℝ) ≤ (((pt.map fun w => (bu.getD w none).getD 0).sum : ℤ) : ℝ) :=
    Int.cast_le.mpr hU
  linarith

/-! ### Count vectors of a cover, and their totals -/

theorem tot_ofFn (f : ℕ × ℕ → ℕ) : ∀ (n : ℕ) (g : Fin n → ℕ) (shs : List (ℕ × ℕ)), shs.length = n →
    tot f (List.ofFn g) shs = ∑ i : Fin n, g i * f (shs.getD i.val (0, 0))
  | 0, _, _, _ => by simp [tot]
  | n + 1, g, [], h => by simp at h
  | n + 1, g, hw :: shs, h => by
    rw [List.ofFn_succ, Fin.sum_univ_succ, tot, tot_ofFn f n _ shs (by simpa using h)]
    simp

theorem wsum_eq_tot (s : ℕ) : ∀ (c : List ℕ) (shs : List (ℕ × ℕ)),
    (List.zipWith (fun x hw => x * wd s hw) c shs).sum = tot (wd s) c shs
  | [], _ => by simp [tot]
  | _ :: _, [] => by simp [tot]
  | v :: c, hw :: shs => by simp [tot, wsum_eq_tot s c shs]

theorem dot_cons (v : ℕ) (c : List ℕ) (y : ℤ) (p : List ℤ) : dot (v :: c) (y :: p) = (v : ℤ) * y + dot c p := by
  simp [dot]

theorem dot_nil (p : List ℤ) : dot [] p = 0 := by
  simp [dot]

theorem dot_ofFn : ∀ (n : ℕ) (g : Fin n → ℕ) (p : List ℤ), p.length = n →
    dot (List.ofFn g) p = ∑ i : Fin n, (g i : ℤ) * p.getD i.val 0
  | 0, _, _, _ => by simp [dot_nil]
  | n + 1, g, [], h => by simp at h
  | n + 1, g, y :: p, h => by
    rw [List.ofFn_succ, dot_cons, dot_ofFn n (fun i => g i.succ) p (by simpa using h), Fin.sum_univ_succ]
    simp

theorem forall₂_ofFn {r : ℕ → ℕ → Prop} : ∀ (n : ℕ) (f g : Fin n → ℕ), (∀ i, r (f i) (g i)) →
    List.Forall₂ r (List.ofFn f) (List.ofFn g)
  | 0, _, _, _ => by simp
  | n + 1, f, g, h => by
    rw [List.ofFn_succ, List.ofFn_succ]
    exact List.Forall₂.cons (h 0) (forall₂_ofFn n _ _ fun i => h i.succ)

section Cover

variable (sh : Fin 14 → Fin 16)

/-- Shape counts of the rectangles with property `S`. -/
def cntS (S : Fin 14 → Prop) [DecidablePred S] (i : Fin 16) : ℕ :=
  (Finset.univ.filter fun k => S k ∧ sh k = i).card

theorem sum_cntS {M : Type*} [CommSemiring M] (S : Fin 14 → Prop) [DecidablePred S] (a : Fin 16 → M) :
    (∑ i, (cntS sh S i : M) * a i) = ∑ k ∈ Finset.univ.filter S, a (sh k) := by
  have hc : ∀ i, (cntS sh S i : M) = ∑ k ∈ Finset.univ.filter S, if sh k = i then (1 : M) else 0 := by
    intro i
    unfold cntS
    rw [← Finset.filter_filter, Finset.card_filter]
    push_cast
    rfl
  simp_rw [hc, Finset.sum_mul]
  rw [Finset.sum_comm]
  apply Finset.sum_congr rfl
  intro k _
  simp [ite_mul]

theorem sum_ofFn_cntS (S : Fin 14 → Prop) [DecidablePred S] :
    (List.ofFn (cntS sh S)).sum = (Finset.univ.filter S).card := by
  rw [List.sum_ofFn]
  have := sum_cntS (M := ℕ) sh S (fun _ => 1)
  simp only [Nat.cast_id, mul_one, Finset.sum_const, smul_eq_mul] at this
  rw [this, Finset.card_eq_sum_ones]

theorem tot_cntS (f : ℕ × ℕ → ℕ) (S : Fin 14 → Prop) [DecidablePred S] :
    tot f (List.ofFn (cntS sh S)) shapes = ∑ k ∈ Finset.univ.filter S, f (shapes.getD (sh k).val (0, 0)) := by
  rw [tot_ofFn f 16 _ shapes rfl]
  exact sum_cntS (M := ℕ) sh S (fun i => f (shapes.getD i.val (0, 0)))

theorem dot_cntS (pay : List ℤ) (hp : pay.length = 16) (S : Fin 14 → Prop) [DecidablePred S] :
    dot (List.ofFn (cntS sh S)) pay = ∑ k ∈ Finset.univ.filter S, pay.getD (sh k).val 0 := by
  rw [dot_ofFn 16 _ pay hp]
  exact sum_cntS (M := ℤ) sh S (fun i => pay.getD i.val 0)

theorem cntS_mono (S T : Fin 14 → Prop) [DecidablePred S] [DecidablePred T] (h : ∀ k, S k → T k) (i : Fin 16) :
    cntS sh S i ≤ cntS sh T i := by
  apply Finset.card_le_card
  intro k
  simp only [Finset.mem_filter, Finset.mem_univ, true_and]
  exact fun ⟨h1, h2⟩ => ⟨h _ h1, h2⟩

end Cover

/-! ### The sum: no 14-cover with these shapes, caps and deficit -/

theorem zs0 : zs 0 = 24 := rfl
theorem zs1 : zs 1 = 20 := rfl
theorem em0 : em 0 = 21 := rfl
theorem em1 : em 1 = 14 := rfl

theorem payS_ok : ∀ i : Fin 16, pay0.getD i.val 0 * ((shapes.getD i.val (0, 0)).1 : ℤ) +
    pay1.getD i.val 0 * ((shapes.getD i.val (0, 0)).2 : ℤ) ≤ slot := by
  decide +kernel

theorem meta_facts : 0 < bd0 ∧ 0 < bd1 ∧ 0 ≤ lam0 ∧ 0 ≤ lam1 := by
  have h := checkMeta_ok
  simp only [checkMeta, decide_eq_true_eq] at h
  exact ⟨h.2.2.2.1, h.2.2.2.2.1, h.2.2.2.2.2.1, h.2.2.2.2.2.2⟩

theorem F_real : 25 * ((bn0 : ℝ) / bd0) + 30 * ((bn1 : ℝ) / bd1) + 14 * (slot : ℝ) <
    55 * ((lam0 : ℝ) + lam1) := by
  have h := checkF_ok
  simp only [checkF, decide_eq_true_eq] at h
  obtain ⟨h0, h1, _, _⟩ := meta_facts
  have h0' : (0 : ℝ) < bd0 := by exact_mod_cast h0
  have h1' : (0 : ℝ) < bd1 := by exact_mod_cast h1
  have hr := (Int.cast_lt (R := ℝ)).mpr h
  push_cast at hr
  have key : (25 * ((bn0 : ℝ) / bd0) + 30 * ((bn1 : ℝ) / bd1) + 14 * (slot : ℝ) - 55 * ((lam0 : ℝ) + lam1)) *
      ((bd0 : ℝ) * bd1) = 25 * bn0 * bd1 + 30 * bn1 * bd0 + 14 * slot * bd0 * bd1 - 55 * (lam0 + lam1) * bd0 * bd1 := by
    field_simp
  have hneg : (25 * ((bn0 : ℝ) / bd0) + 30 * ((bn1 : ℝ) / bd1) + 14 * (slot : ℝ) - 55 * ((lam0 : ℝ) + lam1)) *
      ((bd0 : ℝ) * bd1) < 0 := by rw [key]; linarith
  have := (mul_neg_iff.mp hneg)
  rcases this with ⟨_, h2⟩ | ⟨h2, _⟩
  · nlinarith [mul_pos h0' h1']
  · linarith

theorem sum_filter_mem {M : Type*} [AddCommMonoid M] {α : Type*} [Fintype α] [DecidableEq α]
    (R : Fin 14 → Finset α) (a : Fin 14 → M) :
    (∑ p, ∑ k ∈ Finset.univ.filter (fun k => p ∈ R k), a k) = ∑ k, (R k).card • a k := by
  simp_rw [Finset.sum_filter]
  rw [Finset.sum_comm]
  apply Finset.sum_congr rfl
  intro k _
  rw [← Finset.sum_filter, Finset.sum_const]
  congr 1
  congr 1
  ext p
  simp

/-- The core of stage 4d: no cover by 14 rectangles with certificate shapes, total deficit ≤ 10 and the caps. -/
theorem no_cover_core (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C)
    (sh : Fin 14 → Fin 16) (hsh : ∀ k, shapes.getD (sh k).val (0, 0) = ((R k).card, (C k).card))
    (hdef : (∑ k, (48 - (R k).card * (C k).card)) ≤ 10)
    (hcapP : ∀ p, EP R C p ≤ 21) (hcapL : ∀ l, FL R C l ≤ 14) : False := by
  -- the cover's totals
  have hmultP (p : Fin 25) : (∑ k ∈ Finset.univ.filter (fun k => p ∈ R k), (C k).card) = 24 + EP R C p := by
    have h1 : (∑ l, mult R C p l) = 24 + EP R C p := by
      simp_rw [mult_split hc p, Finset.sum_add_distrib, point_zeros, EP]
    rw [← h1]
    simp only [mult, Finset.card_eq_sum_ones, Finset.sum_filter]
    rw [Finset.sum_comm]
    apply Finset.sum_congr rfl
    intro k _
    by_cases hp : p ∈ R k <;> simp [hp]
  have hzL (l : LIx) : (∑ p, zz p l) = 20 := by
    have h := flagL_tot l
    unfold totL flagL at h
    exact_mod_cast h
  have hmultL (l : LIx) : (∑ k ∈ Finset.univ.filter (fun k => l ∈ C k), (R k).card) = 20 + FL R C l := by
    have h1 : (∑ p, mult R C p l) = 20 + FL R C l := by
      simp_rw [mult_split hc _ l, Finset.sum_add_distrib, hzL, FL]
    rw [← h1]
    simp only [mult, Finset.card_eq_sum_ones, Finset.sum_filter]
    rw [Finset.sum_comm]
    apply Finset.sum_congr rfl
    intro k _
    by_cases hl : l ∈ C k <;> simp [hl]
  have hcell (p : Fin 25) (l : LIx) :
      (List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k))).sum = mult R C p l := by
    rw [sum_ofFn_cntS]
    rfl
  have hzz (p : Fin 25) (l : LIx) (h : 1 ≤ ex R C p l) : zz p l = 1 := by
    rcases zz_cases p l with h0 | h0
    · have := ex_support hc p l h0; omega
    · exact h0
  have hdefS (S : Fin 14 → Prop) [DecidablePred S] :
      tot cost (List.ofFn (cntS sh S)) shapes ≤ budget := by
    rw [tot_cntS]
    simp only [hsh, cost]
    exact (Finset.sum_le_sum_of_subset (Finset.filter_subset _ _)).trans hdef
  have hcntS (S : Fin 14 → Prop) [DecidablePred S] : (List.ofFn (cntS sh S)).sum ≤ 14 := by
    rw [sum_ofFn_cntS]
    exact (Finset.card_filter_le _ _).trans (by simp)
  have hlen (S : Fin 14 → Prop) [DecidablePred S] : (List.ofFn (cntS sh S)).length = shapes.length := by
    simp; rfl
  -- one point
  have hP (p : Fin 25) :
      (lam0 : ℝ) * scoreP (EP R C p) (qP R C p) (max (qP R C p : ℝ) ((EP R C p : ℝ) ^ 2 / 6)) +
        (((∑ l, if 2 ≤ ex R C p l then chargeOf (key (List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k))))
            else 0 : ℤ) : ℝ) - ((∑ k ∈ Finset.univ.filter (fun k => p ∈ R k), pay0.getD (sh k).val 0 : ℤ) : ℝ)) ≤
        (bn0 : ℝ) / bd0 := by
    have htot : tot (wd 0) (List.ofFn (cntS sh (fun k => p ∈ R k))) shapes = 24 + EP R C p := by
      rw [tot_cntS]
      simp only [hsh, wd]
      exact hmultP p
    have hprof := mem_profiles 0 (List.ofFn (cntS sh (fun k => p ∈ R k))) (hlen (fun k => p ∈ R k))
      (by rw [htot, zs0]; omega) (by rw [htot, zs0, em0]; have := hcapP p; omega)
      (hdefS (fun k => p ∈ R k)) (hcntS (fun k => p ∈ R k))
    rw [htot] at hprof
    have hprof' : (List.ofFn (cntS sh (fun k => p ∈ R k)), ∑ l, ex R C p l) ∈ profiles 0 := by
      have : 24 + EP R C p - zs 0 = ∑ l, ex R C p l := by rw [zs0]; unfold EP; omega
      rwa [this] at hprof
    have h := vertex_ineq 0 (Or.inl rfl) (ex R C p) (fun l => zz p l)
      (fun l => List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k))) (List.ofFn (cntS sh (fun k => p ∈ R k)))
      (fun l h => ex_support hc p l h) (by rw [point_zeros, zs0]) hprof' (hcntS (fun k => p ∈ R k))
      (by have := hcapP p; unfold EP at this; omega)
      (by
        intro l h2
        refine ⟨forall₂_ofFn 16 _ _ (cntS_mono sh _ _ (fun k h => h.1)), ?_, ?_⟩
        · rw [hcell, mult_split hc p l, hzz p l (by omega)]
          omega
        · show (List.zipWith (fun x hw => x * wd 1 hw) _ shapes).sum ≤ _
          rw [wsum_eq_tot, tot_cntS]
          simp only [hsh, wd, one_ne_zero, ite_false]
          have hsub : Finset.univ.filter (fun k => p ∈ R k ∧ l ∈ C k) ⊆ Finset.univ.filter (fun k => l ∈ C k) := by
            intro k hk
            simp only [Finset.mem_filter, Finset.mem_univ, true_and] at hk ⊢
            exact hk.2
          have := (Finset.sum_le_sum_of_subset (f := fun k => (R k).card) hsub).trans (le_of_eq (hmultL l))
          have := hcapL l
          rw [zs1, em1]
          omega)
    have ht : ∀ t, tagVal 0 t = chargeOf (key t) := fun t => rfl
    have hl0 : (if (0:ℕ) = 0 then lam0 else lam1) = lam0 := rfl
    have hb0 : (if (0:ℕ) = 0 then bn0 else bn1) = bn0 := rfl
    have hd0 : (if (0:ℕ) = 0 then bd0 else bd1) = bd0 := rfl
    have hp0 : (if (0:ℕ) = 0 then pay0 else pay1) = pay0 := rfl
    simp only [ht] at h
    rw [score_point] at h
    rw [dot_cntS _ _ rfl] at h
    rw [Finset.sum_filter] at h
    exact h
  -- one line
  have hL (l : LIx) :
      (lam1 : ℝ) * scoreL (FL R C l) (qL R C l) +
        (-((∑ p, if 2 ≤ ex R C p l then chargeOf (key (List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k))))
            else 0 : ℤ) : ℝ) - ((∑ k ∈ Finset.univ.filter (fun k => l ∈ C k), pay1.getD (sh k).val 0 : ℤ) : ℝ)) ≤
        (bn1 : ℝ) / bd1 := by
    have htot : tot (wd 1) (List.ofFn (cntS sh (fun k => l ∈ C k))) shapes = 20 + FL R C l := by
      rw [tot_cntS]
      simp only [hsh, wd, one_ne_zero, ite_false]
      exact hmultL l
    have hprof := mem_profiles 1 (List.ofFn (cntS sh (fun k => l ∈ C k))) (hlen (fun k => l ∈ C k))
      (by rw [htot, zs1]; omega) (by rw [htot, zs1, em1]; have := hcapL l; omega)
      (hdefS (fun k => l ∈ C k)) (hcntS (fun k => l ∈ C k))
    rw [htot] at hprof
    have hprof' : (List.ofFn (cntS sh (fun k => l ∈ C k)), ∑ p, ex R C p l) ∈ profiles 1 := by
      have : 20 + FL R C l - zs 1 = ∑ p, ex R C p l := by rw [zs1]; unfold FL; omega
      rwa [this] at hprof
    have h := vertex_ineq 1 (Or.inr rfl) (fun p => ex R C p l) (fun p => zz p l)
      (fun p => List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k))) (List.ofFn (cntS sh (fun k => l ∈ C k)))
      (fun p h => ex_support hc p l h) (by rw [hzL, zs1]) hprof' (hcntS (fun k => l ∈ C k))
      (by have := hcapL l; unfold FL at this; omega)
      (by
        intro p h2
        refine ⟨forall₂_ofFn 16 _ _ (cntS_mono sh _ _ (fun k h => h.2)), ?_, ?_⟩
        · rw [hcell, mult_split hc p l, hzz p l (by omega)]
          omega
        · show (List.zipWith (fun x hw => x * wd 0 hw) _ shapes).sum ≤ _
          rw [wsum_eq_tot, tot_cntS]
          simp only [hsh, wd, ↓reduceIte]
          have hsub : Finset.univ.filter (fun k => p ∈ R k ∧ l ∈ C k) ⊆ Finset.univ.filter (fun k => p ∈ R k) := by
            intro k hk
            simp only [Finset.mem_filter, Finset.mem_univ, true_and] at hk ⊢
            exact hk.1
          have := (Finset.sum_le_sum_of_subset (f := fun k => (C k).card) hsub).trans (le_of_eq (hmultP p))
          have := hcapP p
          rw [zs0, em0]
          omega)
    have ht : ∀ t, tagVal 1 t = -chargeOf (key t) := fun t => rfl
    have hl0 : (if (1:ℕ) = 0 then lam0 else lam1) = lam1 := rfl
    have hb0 : (if (1:ℕ) = 0 then bn0 else bn1) = bn1 := rfl
    have hd0 : (if (1:ℕ) = 0 then bd0 else bd1) = bd1 := rfl
    have hp0 : (if (1:ℕ) = 0 then pay0 else pay1) = pay1 := rfl
    simp only [ht] at h
    rw [score_line] at h
    rw [dot_cntS _ _ rfl] at h
    rw [Finset.sum_filter] at h
    have e : (∑ p, if 2 ≤ ex R C p l then -chargeOf (key (List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k))))
        else 0) = -(∑ p, if 2 ≤ ex R C p l then chargeOf (key (List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k))))
        else 0) := by
      rw [← Finset.sum_neg_distrib]
      apply Finset.sum_congr rfl
      intro p _
      split <;> simp
    rw [e, Int.cast_neg] at h
    exact h
  -- add everything up
  have sP := Finset.sum_le_sum (fun p (_ : p ∈ Finset.univ) => hP p)
  have sL := Finset.sum_le_sum (fun l (_ : l ∈ Finset.univ) => hL l)
  simp only [Finset.sum_add_distrib, Finset.sum_sub_distrib, Finset.sum_neg_distrib, Finset.sum_const,
    Finset.card_univ, Fintype.card_fin, Fintype.card_prod, nsmul_eq_mul, ← Finset.mul_sum] at sP sL
  push_cast at sP sL
  have hch : (∑ p, ∑ l, if 2 ≤ ex R C p l then
      ((chargeOf (key (List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k)))) : ℤ) : ℝ) else 0) =
      ∑ l, ∑ p, if 2 ≤ ex R C p l then
      ((chargeOf (key (List.ofFn (cntS sh (fun k => p ∈ R k ∧ l ∈ C k)))) : ℤ) : ℝ) else 0 := Finset.sum_comm
  have hpay0 := sum_filter_mem (M := ℝ) R (fun k => ((pay0.getD (sh k).val 0 : ℤ) : ℝ))
  have hpay1 := sum_filter_mem (M := ℝ) C (fun k => ((pay1.getD (sh k).val 0 : ℤ) : ℝ))
  have hS : (∑ k, (R k).card • ((pay0.getD (sh k).val 0 : ℤ) : ℝ)) + (∑ k, (C k).card • ((pay1.getD (sh k).val 0 : ℤ) : ℝ))
      ≤ 14 * (slot : ℝ) := by
    rw [← Finset.sum_add_distrib]
    calc _ ≤ ∑ _k : Fin 14, (slot : ℝ) := by
          apply Finset.sum_le_sum
          intro k _
          have h := payS_ok (sh k)
          rw [hsh k] at h
          have hr := (Int.cast_le (R := ℝ)).mpr h
          push_cast at hr
          simp only [nsmul_eq_mul]
          linarith
      _ = 14 * slot := by simp
  have hF := F_real
  have hfP := point_bound_max R C hc
  have hfL := line_bound R C hc
  obtain ⟨_, _, hl0, hl1⟩ := meta_facts
  have hl0' : (0 : ℝ) ≤ lam0 := by exact_mod_cast hl0
  have hl1' : (0 : ℝ) ≤ lam1 := by exact_mod_cast hl1
  have m0 := mul_le_mul_of_nonneg_left hfP hl0'
  have m1 := mul_le_mul_of_nonneg_left hfL hl1'
  rw [hpay0] at sP
  rw [hpay1] at sL
  linarith

end Cert48


/-! ## Stage 5: total area ≥ 662, and the area-48 theorem in the frame's terms -/

namespace Cert48

/-- Lines alone give total excess ≥ 62 (55 ≤ Σ line scores ≤ (950/1061) X), so total area ≥ 662. -/
theorem excess_ge_62 (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C) :
    62 ≤ ∑ p, EP R C p := by
  have h1 := line_bound R C hc
  have h2 : (∑ l, scoreL (FL R C l) (qL R C l)) ≤ ∑ l, 950 / 1061 * (FL R C l : ℝ) :=
    Finset.sum_le_sum fun l _ => line_score_lin l
  rw [← Finset.mul_sum] at h2
  have h3 : (∑ l, (FL R C l : ℝ)) = ((∑ p, EP R C p : ℕ) : ℝ) := by
    rw [← sum_FL_eq]
    push_cast
    rfl
  rw [h3] at h2
  by_contra hlt
  have : ((∑ p, EP R C p : ℕ) : ℝ) ≤ 61 := by exact_mod_cast (by omega : (∑ p, EP R C p) ≤ 61)
  linarith

/-- No 14-cover of the zeros by maximal rectangles of area at most 48 (frame form). -/
theorem no_cover48_frame (R : Fin 14 → Finset (Fin 25)) (C : Fin 14 → Finset LIx) (hc : GoodCover R C)
    (hmax : ∀ k l, (∀ p ∈ R k, zz p l = 1) → l ∈ C k) (harea : ∀ k, (R k).card * (C k).card ≤ 48) : False := by
  have hX := excess_ge_62 R C hc
  have hA := excess_total R C hc
  have hdef : (∑ k, (48 - (R k).card * (C k).card)) ≤ 10 := by
    have h : (∑ k, (48 - (R k).card * (C k).card)) + ∑ k, (R k).card * (C k).card = 14 * 48 := by
      rw [← Finset.sum_add_distrib]
      rw [Finset.sum_congr rfl (fun k _ => Nat.sub_add_cancel (harea k))]
      simp
    omega
  have hrect (k : Fin 14) : ∀ p ∈ R k, ∀ l ∈ C k, zz p l = 1 := by
    intro p hp l hl
    apply (hc p l).mp
    exact Finset.card_pos.mpr ⟨k, by simp [hp, hl]⟩
  have hsh (k : Fin 14) : ∃ i : Fin 16, shapes.getD i.val (0, 0) = ((R k).card, (C k).card) := by
    have hlo : 38 ≤ (R k).card * (C k).card := by
      have := Finset.single_le_sum (f := fun k => 48 - (R k).card * (C k).card) (fun _ _ => Nat.zero_le _)
        (Finset.mem_univ k)
      have := harea k
      omega
    obtain ⟨i, hi, he⟩ := List.mem_iff_getElem.mp (Board.classify (R k) (C k) (hrect k) (hmax k) hlo (harea k))
    refine ⟨⟨i, by simpa [shapes] using hi⟩, ?_⟩
    rw [List.getD_eq_getElem?_getD, List.getElem?_eq_getElem hi]
    rw [Option.getD_some]
    exact he
  choose sh hsh' using hsh
  obtain ⟨hcapP, hcapL⟩ := caps48 R C hc harea
  exact no_cover_core R C hc sh hsh' hdef hcapP hcapL

end Cert48

end PEqualNP.Outside.AG25Frame

/-! ## Stage 6: the hub's statement (definitions copied verbatim from AG25_cases_statements.lean) -/

namespace PEqualNP.Outside.AG25

def M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032,
  68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032,
  272670800, 553914433, 538452098, 539017476, 541132296, 545392688]

/-- Entry (i, j) of the matrix is 0: point i is not on line j. -/
def zero (i : Fin 25) (j : Fin 30) : Prop := (M.getD i.val 0).testBit j.val = false

abbrev Rect := Finset (Fin 25) × Finset (Fin 30)

/-- An all-zero rectangle. -/
def IsRect (r : Rect) : Prop := ∀ i ∈ r.1, ∀ j ∈ r.2, zero i j

/-- A maximal all-zero rectangle: no point or line can be added. -/
def IsMaximal (r : Rect) : Prop :=
  IsRect r ∧ r.1.Nonempty ∧ r.2.Nonempty ∧
  (∀ i : Fin 25, (∀ j ∈ r.2, zero i j) → i ∈ r.1) ∧ (∀ j : Fin 30, (∀ i ∈ r.1, zero i j) → j ∈ r.2)

/-- `L` is a cover of the zeros by all-zero rectangles, as in L-meta-10024 / 10027. -/
def IsCover (L : List Rect) : Prop :=
  (∀ r ∈ L, IsRect r) ∧ ∀ (i : Fin 25) (j : Fin 30), zero i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2

def rarea (r : Rect) : ℕ := r.1.card * r.2.card

/-- Total area, counted with overlaps. -/
def area (L : List Rect) : ℕ := (L.map rarea).sum

/-- Number of rectangles of `L` with area exactly `c`. -/
def countArea (c : ℕ) (L : List Rect) : ℕ := (L.filter fun r => rarea r = c).length

theorem M_eq : M = PEqualNP.Outside.AG25Frame.M := rfl

open PEqualNP.Outside.AG25Frame in
theorem zz_iff_zero (p : Fin 25) (l : LIx) : zz p l = 1 ↔ zero p (lj l) := by
  unfold zz zero
  rw [M_eq]
  cases (PEqualNP.Outside.AG25Frame.M.getD p.val 0).testBit (lj l).val <;> simp

/-- No 14-cover by maximal rectangles of area at most 48 (exact certificate 53.38 < 55; coolman-377 closed it too). -/
theorem no_cover14_largest48 :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ ∀ r ∈ L, IsMaximal r ∧ rarea r ≤ 48 := by
  open PEqualNP.Outside.AG25Frame Board in
  rintro ⟨L, hlen, ⟨hrect, hcov⟩, hall⟩
  let r : Fin 14 → Rect := fun k => L[k.val]'(by omega)
  let R : Fin 14 → Finset (Fin 25) := fun k => (r k).1
  let C : Fin 14 → Finset LIx := fun k => (r k).2.map ljE.symm.toEmbedding
  have hmemC (k : Fin 14) (l : LIx) : l ∈ C k ↔ lj l ∈ (r k).2 := by
    simp only [C, Finset.mem_map_equiv, Equiv.symm_symm]
    rfl
  have hr (k : Fin 14) : r k ∈ L := List.getElem_mem _
  have hgc : GoodCover R C := by
    intro p l
    constructor
    · intro h
      obtain ⟨k, hk⟩ := Finset.card_pos.mp h
      simp only [Finset.mem_filter, Finset.mem_univ, true_and] at hk
      exact (zz_iff_zero p l).mpr (hrect (r k) (hr k) p hk.1 (lj l) ((hmemC k l).mp hk.2))
    · intro h
      obtain ⟨q, hq, hp, hl⟩ := hcov p (lj l) ((zz_iff_zero p l).mp h)
      obtain ⟨i, hi, rfl⟩ := List.mem_iff_getElem.mp hq
      apply Finset.card_pos.mpr
      refine ⟨⟨i, by omega⟩, ?_⟩
      simp only [Finset.mem_filter, Finset.mem_univ, true_and]
      exact ⟨hp, (hmemC ⟨i, by omega⟩ l).mpr hl⟩
  have hmax (k : Fin 14) (l : LIx) (h : ∀ p ∈ R k, zz p l = 1) : l ∈ C k := by
    apply (hmemC k l).mpr
    exact (hall (r k) (hr k)).1.2.2.2.2 (lj l) (fun p hp => (zz_iff_zero p l).mp (h p hp))
  have harea (k : Fin 14) : (R k).card * (C k).card ≤ 48 := by
    simp only [R, C, Finset.card_map]
    exact (hall (r k) (hr k)).2
  exact Cert48.no_cover48_frame R C hgc hmax harea

end PEqualNP.Outside.AG25
