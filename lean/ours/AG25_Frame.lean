import Mathlib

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

end PEqualNP.Outside.AG25Frame
