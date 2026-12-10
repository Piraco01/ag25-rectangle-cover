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

end PEqualNP.Outside.AG25Frame
