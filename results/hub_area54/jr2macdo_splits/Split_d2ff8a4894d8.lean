import Mathlib

lemma img_533505 : Finset.image (fun j : Fin 25 => j.val) ({0, 10, 13, 19} : Finset (Fin 25)) = ({0, 10, 13, 19} : Finset ℕ) := by decide +kernel

lemma eq_533505 {B : Finset (Fin 25)} (h : ∑ i ∈ B, 2 ^ i.val = 533505) :
    B = ({0, 10, 13, 19} : Finset (Fin 25)) := by
  have himg : ∑ v ∈ B.image (fun i : Fin 25 => i.val), 2 ^ v = 533505 := by
    rw [Finset.sum_image (fun x _ y _ hxy => Fin.val_injective hxy)]
    exact h
  have hset : (533505 : ℕ).bitIndices.toFinset = B.image (fun i : Fin 25 => i.val) := by
    rw [← himg]
    exact Finset.toFinset_bitIndices_sum_two_pow _
  have hnum : (533505 : ℕ).bitIndices.toFinset = ({0, 10, 13, 19} : Finset ℕ) := by decide +kernel
  have hBimg : B.image (fun i : Fin 25 => i.val) = ({0, 10, 13, 19} : Finset ℕ) := by rw [← hset, hnum]
  ext i
  constructor
  · intro hi
    have h1 : i.val ∈ B.image (fun i : Fin 25 => i.val) := Finset.mem_image.mpr ⟨i, hi, rfl⟩
    rw [hBimg] at h1
    have h2 : i.val ∈ Finset.image (fun j : Fin 25 => j.val) ({0, 10, 13, 19} : Finset (Fin 25)) := by
      rw [img_533505]
      exact h1
    obtain ⟨j, hj, hji⟩ := Finset.mem_image.mp h2
    have hji' : j = i := Fin.ext hji
    rw [← hji']
    exact hj
  · intro hi
    have h2 : i.val ∈ Finset.image (fun j : Fin 25 => j.val) ({0, 10, 13, 19} : Finset (Fin 25)) :=
      Finset.mem_image.mpr ⟨i, hi, rfl⟩
    rw [img_533505] at h2
    rw [← hBimg] at h2
    obtain ⟨j, hj, hji⟩ := Finset.mem_image.mp h2
    have hji' : j = i := Fin.ext hji
    rw [← hji']
    exact hj

lemma sum_ite_one (s : Finset (Fin 25)) : ∑ i : Fin 25, (if i ∈ s then (1 : ℕ) else 0) = s.card := by
  rw [Finset.sum_ite_mem, Finset.univ_inter]
  exact (Finset.card_eq_sum_ones s).symm

lemma sum_countP_row (L : List (Finset (Fin 25) × Finset (Fin 30))) :
    ∑ i : Fin 25, L.countP (fun r => decide (i ∈ r.1)) = (L.map (fun r => r.1.card)).sum := by
  induction L with
  | nil => simp
  | cons r L ih =>
    have h1 : ∀ i : Fin 25, (r :: L).countP (fun x => decide (i ∈ x.1))
        = L.countP (fun x => decide (i ∈ x.1)) + (if i ∈ r.1 then 1 else 0) := by
      intro i
      rw [List.countP_cons]
      by_cases hi : i ∈ r.1 <;> simp [hi]
    calc ∑ i : Fin 25, (r :: L).countP (fun x => decide (i ∈ x.1))
        = ∑ i : Fin 25, (L.countP (fun x => decide (i ∈ x.1)) + (if i ∈ r.1 then 1 else 0)) :=
          Finset.sum_congr rfl (fun i _ => h1 i)
      _ = ∑ i : Fin 25, L.countP (fun x => decide (i ∈ x.1)) + ∑ i : Fin 25, (if i ∈ r.1 then 1 else 0) :=
          Finset.sum_add_distrib
      _ = (L.map (fun r => r.1.card)).sum + r.1.card := by rw [ih, sum_ite_one]
      _ = ((r :: L).map (fun r => r.1.card)).sum := by
          rw [List.map_cons, List.sum_cons, Nat.add_comm]

lemma sum_ofFn_row (g : Fin 12 → Finset (Fin 25) × Finset (Fin 30)) :
    ((List.ofFn g).map (fun r => r.1.card)).sum = ∑ t : Fin 12, (g t).1.card := by
  rw [List.map_ofFn]
  exact List.sum_ofFn

lemma sum_countP_row_cons (r1 r2 : Finset (Fin 25) × Finset (Fin 30))
    (g : Fin 12 → Finset (Fin 25) × Finset (Fin 30)) :
    ∑ i : Fin 25, List.countP (fun r => decide (i ∈ r.1)) (r1 :: r2 :: List.ofFn g)
      = r1.1.card + r2.1.card + ∑ t : Fin 12, (g t).1.card := by
  rw [sum_countP_row]
  simp only [List.map_cons, List.sum_cons]
  rw [sum_ofFn_row]
  omega

lemma sum_ite_one_col (s : Finset (Fin 30)) : ∑ j : Fin 30, (if j ∈ s then (1 : ℕ) else 0) = s.card := by
  rw [Finset.sum_ite_mem, Finset.univ_inter]
  exact (Finset.card_eq_sum_ones s).symm

lemma sum_countP_col (L : List (Finset (Fin 25) × Finset (Fin 30))) :
    ∑ j : Fin 30, L.countP (fun r => decide (j ∈ r.2)) = (L.map (fun r => r.2.card)).sum := by
  induction L with
  | nil => simp
  | cons r L ih =>
    have h1 : ∀ j : Fin 30, (r :: L).countP (fun x => decide (j ∈ x.2))
        = L.countP (fun x => decide (j ∈ x.2)) + (if j ∈ r.2 then 1 else 0) := by
      intro j
      rw [List.countP_cons]
      by_cases hj : j ∈ r.2 <;> simp [hj]
    calc ∑ j : Fin 30, (r :: L).countP (fun x => decide (j ∈ x.2))
        = ∑ j : Fin 30, (L.countP (fun x => decide (j ∈ x.2)) + (if j ∈ r.2 then 1 else 0)) :=
          Finset.sum_congr rfl (fun j _ => h1 j)
      _ = ∑ j : Fin 30, L.countP (fun x => decide (j ∈ x.2)) + ∑ j : Fin 30, (if j ∈ r.2 then 1 else 0) :=
          Finset.sum_add_distrib
      _ = (L.map (fun r => r.2.card)).sum + r.2.card := by rw [ih, sum_ite_one_col]
      _ = ((r :: L).map (fun r => r.2.card)).sum := by
          rw [List.map_cons, List.sum_cons, Nat.add_comm]

lemma sum_ofFn_col (g : Fin 12 → Finset (Fin 25) × Finset (Fin 30)) :
    ((List.ofFn g).map (fun r => r.2.card)).sum = ∑ t : Fin 12, (g t).2.card := by
  rw [List.map_ofFn]
  exact List.sum_ofFn

lemma sum_countP_col_cons (r1 r2 : Finset (Fin 25) × Finset (Fin 30))
    (g : Fin 12 → Finset (Fin 25) × Finset (Fin 30)) :
    ∑ j : Fin 30, List.countP (fun r => decide (j ∈ r.2)) (r1 :: r2 :: List.ofFn g)
      = r1.2.card + r2.2.card + ∑ t : Fin 12, (g t).2.card := by
  rw [sum_countP_col]
  simp only [List.map_cons, List.sum_cons]
  rw [sum_ofFn_col]
  omega

theorem OG.Split.Se421addf1975f83591cd23d5939023db : (∀ (R : Fin 12 → Finset (Fin 25)), let M1 : List ℕ := [34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,553914433,538452098,539017476,541132296,545392688]; let z1 : Fin 25 → Fin 30 → Prop := fun i j => (M1.getD i.val 0).testBit j.val = false; let a1 : Finset (Fin 25) × Finset (Fin 30) := ({0,1,5,6,13,23}, {2,4,7,8,12,19,23,24,28}); let s1 : Fin 6 → Fin 25 × Fin 30 := ![(2,18),(11,7),(12,12),(14,24),(17,27),(20,9)]; let b1 : Finset (Fin 25) × Finset (Fin 30) := ({0,10,13,19}, Finset.univ.filter (fun j : Fin 30 => ∀ i ∈ ({0,10,13,19} : Finset (Fin 25)), z1 i j)); let box1 : Finset (Fin 25) → Finset (Fin 25) × Finset (Fin 30) := fun S => (S, Finset.univ.filter (fun j : Fin 30 => ∀ i ∈ S, z1 i j)); let L := a1 :: b1 :: List.ofFn (fun t => box1 (R t)); (∀ k : Fin 6, let r := box1 (R (Fin.ofNat 12 k.val)); (s1 k).1 ∈ r.1 ∧ (s1 k).2 ∈ r.2) → ((∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, z1 i j) ∧ ∀ i j, z1 i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2) → (∀ r ∈ L, r.1.Nonempty ∧ r.2.Nonempty ∧ (∀ i, (∀ j ∈ r.2, z1 i j) → i ∈ r.1) ∧ ∀ j, (∀ i ∈ r.1, z1 i j) → j ∈ r.2) → (∀ i : Fin 25, 3 ≤ L.countP (fun r => i ∈ r.1)) → (∀ j : Fin 30, 3 ≤ L.countP (fun r => j ∈ r.2)) → (∑ t : Fin 12, (R t).card * (box1 (R t)).2.card = 508) → False) → (∀ (R : Fin 12 → Finset (Fin 25)), let M1 : List ℕ := [34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,553914433,538452098,539017476,541132296,545392688]; let z1 : Fin 25 → Fin 30 → Prop := fun i j => (M1.getD i.val 0).testBit j.val = false; let a1 : Finset (Fin 25) × Finset (Fin 30) := ({0,1,5,6,13,23}, {2,4,7,8,12,19,23,24,28}); let s1 : Fin 6 → Fin 25 × Fin 30 := ![(2,18),(11,7),(12,12),(14,24),(17,27),(20,9)]; let b1 : Finset (Fin 25) × Finset (Fin 30) := ({0,10,13,19}, Finset.univ.filter (fun j : Fin 30 => ∀ i ∈ ({0,10,13,19} : Finset (Fin 25)), z1 i j)); let box1 : Finset (Fin 25) → Finset (Fin 25) × Finset (Fin 30) := fun S => (S, Finset.univ.filter (fun j : Fin 30 => ∀ i ∈ S, z1 i j)); let L := a1 :: b1 :: List.ofFn (fun t => box1 (R t)); (∀ k : Fin 6, let r := box1 (R (Fin.ofNat 12 k.val)); (s1 k).1 ∈ r.1 ∧ (s1 k).2 ∈ r.2) → ((∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, z1 i j) ∧ ∀ i j, z1 i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2) → (∀ r ∈ L, r.1.Nonempty ∧ r.2.Nonempty ∧ (∀ i, (∀ j ∈ r.2, z1 i j) → i ∈ r.1) ∧ ∀ j, (∀ i ∈ r.1, z1 i j) → j ∈ r.2) → (∀ i : Fin 25, 3 ≤ L.countP (fun r => i ∈ r.1)) → (∀ j : Fin 30, 3 ≤ L.countP (fun r => j ∈ r.2)) → (508 < ∑ t : Fin 12, (R t).card * (box1 (R t)).2.card) → False) → (let M : List ℕ := [34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,553914433,538452098,539017476,541132296,545392688]
let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false
let a : Finset (Fin 25) × Finset (Fin 30) := ({0,1,5,6,13,23}, {2,4,7,8,12,19,23,24,28})
let s : Fin 6 → Fin 25 × Fin 30 := ![(2,18),(11,7),(12,12),(14,24),(17,27),(20,9)]
let box := fun S : Finset (Fin 25) => (S, Finset.univ.filter (fun j => ∀ i ∈ S, z i j))
let avoid := fun b : Finset (Fin 25) × Finset (Fin 30) => ∀ k, ¬((s k).1 ∈ b.1 ∧ (s k).2 ∈ b.2)
¬ ∃ (B : Finset (Fin 25)) (R : Fin 12 → Finset (Fin 25)),
  let b := box B
  let L := a :: b :: List.ofFn (fun t => box (R t))
  B.card = 4 ∧ (B ∩ a.1).card = 2 ∧ 12 ≤ b.2.card ∧ avoid b ∧
  (∑ i ∈ B, 2^i.val : ℕ) = 533505 ∧
  (∀ k, let r := box (R (Fin.ofNat 12 k.val)); (s k).1 ∈ r.1 ∧ (s k).2 ∈ r.2) ∧
  ((∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, z i j) ∧ ∀ i j, z i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2) ∧
  (∀ r ∈ L, r.1.Nonempty ∧ r.2.Nonempty ∧ (∀ i, (∀ j ∈ r.2, z i j) → i ∈ r.1) ∧ ∀ j, (∀ i ∈ r.1, z i j) → j ∈ r.2) ∧
  (∀ i : Fin 25, 3 ≤ L.countP (fun r => i ∈ r.1)) ∧
  (∀ j : Fin 30, 3 ≤ L.countP (fun r => j ∈ r.2))) := by
  intro hA hB
  intro M z a s box avoid
  rintro ⟨B, R, h⟩
  dsimp only at h
  rcases h with ⟨hBcard, hBcap, hb12, havoid, hsum, hpins, hcov, hmax, hrowq, hcolq⟩
  have hB : B = ({0, 10, 13, 19} : Finset (Fin 25)) := eq_533505 hsum
  subst B
  have ha1 : a.1.card = 6 := by decide +kernel
  have ha2 : a.2.card = 9 := by decide +kernel
  have hb1 : (box {0, 10, 13, 19}).1.card = 4 := by
    have hh : (box {0, 10, 13, 19}).1 = ({0, 10, 13, 19} : Finset (Fin 25)) := rfl
    rw [hh]
    decide +kernel
  have hb2 : (box {0, 10, 13, 19}).2 = ({1, 2, 7, 9, 12, 16, 18, 21, 23, 24, 26, 29} : Finset (Fin 30)) := by
    decide +kernel
  have hcard : (box {0, 10, 13, 19}).2.card = 12 := by
    rw [hb2]
    decide +kernel
  have hrows : 65 ≤ ∑ t : Fin 12, (R t).card := by
    have hle : (∑ i : Fin 25, (3 : ℕ)) ≤ ∑ i : Fin 25, List.countP (fun r => decide (i ∈ r.1))
        (a :: box {0, 10, 13, 19} :: List.ofFn (fun t => box (R t))) :=
      Finset.sum_le_sum (fun i _ => hrowq i)
    rw [sum_countP_row_cons] at hle
    have hbox : ∀ t : Fin 12, (box (R t)).1.card = (R t).card := fun t => by
      have hh : (box (R t)).1 = R t := rfl
      rw [hh]
    have heq : (∑ t : Fin 12, (box (R t)).1.card) = ∑ t : Fin 12, (R t).card :=
      Finset.sum_congr rfl (fun t _ => hbox t)
    rw [heq] at hle
    have h75 : (∑ i : Fin 25, (3 : ℕ)) = 75 := by simp
    rw [h75, ha1, hb1] at hle
    omega
  have hcols : 69 ≤ ∑ t : Fin 12, (box (R t)).2.card := by
    have hle : (∑ j : Fin 30, (3 : ℕ)) ≤ ∑ j : Fin 30, List.countP (fun r => decide (j ∈ r.2))
        (a :: box {0, 10, 13, 19} :: List.ofFn (fun t => box (R t))) :=
      Finset.sum_le_sum (fun j _ => hcolq j)
    rw [sum_countP_col_cons] at hle
    have h90 : (∑ j : Fin 30, (3 : ℕ)) = 90 := by simp
    rw [h90, ha2, hcard] at hle
    omega
  have hmem : ∀ t : Fin 12, box (R t) ∈ a :: box {0, 10, 13, 19} :: List.ofFn (fun t => box (R t)) := by
    intro t
    simp only [List.mem_cons, List.mem_ofFn]
    exact Or.inr (Or.inr ⟨t, rfl⟩)
  have hcell : ∀ (t : Fin 12) (i : Fin 25) (j : Fin 30), i ∈ R t → j ∈ (box (R t)).2 → z i j := by
    intro t i j hi hj
    exact hcov.1 (box (R t)) (hmem t) i hi j hj
  have hne : ∀ t : Fin 12, (R t).Nonempty ∧ (box (R t)).2.Nonempty := by
    intro t
    have h1 : (box (R t)).1.Nonempty := (hmax (box (R t)) (hmem t)).1
    have h2 : (box (R t)).2.Nonempty := (hmax (box (R t)) (hmem t)).2.1
    have hh : (box (R t)).1 = R t := rfl
    rw [hh] at h1
    exact ⟨h1, h2⟩
  have hcl : ∀ (t : Fin 12) (i : Fin 25), (∀ j ∈ (box (R t)).2, z i j) → i ∈ R t := by
    intro t i hi
    exact (hmax (box (R t)) (hmem t)).2.2.1 i hi
  have hclcol : ∀ (t : Fin 12) (j : Fin 30), (∀ i ∈ (box (R t)).1, z i j) → j ∈ (box (R t)).2 := by
    intro t j hj
    exact (hmax (box (R t)) (hmem t)).2.2.2 j hj
  have hres : ∀ p : Fin 25 × Fin 30, z p.1 p.2 →
      ¬(p.1 ∈ a.1 ∧ p.2 ∈ a.2) →
      ¬(p.1 ∈ ({0, 10, 13, 19} : Finset (Fin 25)) ∧
        p.2 ∈ ({1, 2, 7, 9, 12, 16, 18, 21, 23, 24, 26, 29} : Finset (Fin 30))) →
      ∃ t : Fin 12, p.1 ∈ R t ∧ p.2 ∈ (box (R t)).2 := by
    intro p hpz hna hnb
    obtain ⟨r, hrL, hr1, hr2⟩ := hcov.2 p.1 p.2 hpz
    rcases List.mem_cons.mp hrL with rfl | hrL
    · exact absurd ⟨hr1, hr2⟩ hna
    rcases List.mem_cons.mp hrL with rfl | hrL
    · exact absurd ⟨hr1, hb2 ▸ hr2⟩ hnb
    · obtain ⟨t, ht⟩ := List.mem_ofFn.mp hrL
      rw [← ht] at hr1 hr2
      exact ⟨t, hr1, hr2⟩
  have h508 : 508 ≤ ∑ t : Fin 12, (R t).card * (box (R t)).2.card := by
    have hnum : (Finset.univ.filter (fun p : Fin 25 × Fin 30 =>
        z p.1 p.2 ∧ ¬(p.1 ∈ a.1 ∧ p.2 ∈ a.2) ∧
        ¬(p.1 ∈ ({0, 10, 13, 19} : Finset (Fin 25)) ∧
          p.2 ∈ ({1, 2, 7, 9, 12, 16, 18, 21, 23, 24, 26, 29} : Finset (Fin 30))))).card = 508 := by
      decide +kernel
    have hsub : (Finset.univ.filter (fun p : Fin 25 × Fin 30 =>
        z p.1 p.2 ∧ ¬(p.1 ∈ a.1 ∧ p.2 ∈ a.2) ∧
        ¬(p.1 ∈ ({0, 10, 13, 19} : Finset (Fin 25)) ∧
          p.2 ∈ ({1, 2, 7, 9, 12, 16, 18, 21, 23, 24, 26, 29} : Finset (Fin 30)))))
        ⊆ (Finset.univ : Finset (Fin 12)).biUnion (fun t => R t ×ˢ (box (R t)).2) := by
      intro p hp
      simp only [Finset.mem_filter, Finset.mem_univ, true_and] at hp
      obtain ⟨h1, h2, h3⟩ := hp
      obtain ⟨t, hr1, hr2⟩ := hres p h1 h2 h3
      exact Finset.mem_biUnion.mpr ⟨t, Finset.mem_univ t, Finset.mem_product.mpr ⟨hr1, hr2⟩⟩
    calc 508 = (Finset.univ.filter (fun p : Fin 25 × Fin 30 =>
        z p.1 p.2 ∧ ¬(p.1 ∈ a.1 ∧ p.2 ∈ a.2) ∧
        ¬(p.1 ∈ ({0, 10, 13, 19} : Finset (Fin 25)) ∧
          p.2 ∈ ({1, 2, 7, 9, 12, 16, 18, 21, 23, 24, 26, 29} : Finset (Fin 30))))).card := hnum.symm
      _ ≤ ((Finset.univ : Finset (Fin 12)).biUnion (fun t => R t ×ˢ (box (R t)).2)).card :=
          Finset.card_le_card hsub
      _ ≤ ∑ t ∈ (Finset.univ : Finset (Fin 12)), (R t ×ˢ (box (R t)).2).card :=
          Finset.card_biUnion_le
      _ = ∑ t : Fin 12, (R t ×ˢ (box (R t)).2).card := by simp
      _ = ∑ t : Fin 12, (R t).card * (box (R t)).2.card :=
          Finset.sum_congr rfl (fun t _ => Finset.card_product (R t) (box (R t)).2)
  by_cases hS : ∑ t : Fin 12, (R t).card * (box (R t)).2.card = 508
  · exact hA R hpins hcov hmax hrowq hcolq hS
  · have hS' : 508 < ∑ t : Fin 12, (R t).card * (box (R t)).2.card := by omega
    exact hB R hpins hcov hmax hrowq hcolq hS'
