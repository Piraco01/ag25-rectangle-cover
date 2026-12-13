import Mathlib

theorem OG.Split.Sf20ae0c6748db9fd0c6fdb4df19d3266 : ((let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688]; let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false; let a : Finset (Fin 25) × Finset (Fin 30) := ({0,1,5,6,13,23}, {2,4,7,8,12,19,23,24,28}); let s : Fin 6 → Fin 25 × Fin 30 := ![(2,18),(11,7),(12,12),(14,24),(17,27),(20,9)]; let cols := fun (S : Finset (Fin 25)) => Finset.univ.filter (fun (j : Fin 30) => ∀ i ∈ S, z i j); ∀ (R : Fin 12 → Finset (Fin 25)), (∀ k : Fin 12, (0 : Fin 25) ∉ R k ∧ (R k).Nonempty ∧ (cols (R k)).Nonempty) → ((1 : Fin 25) ∈ R 3 ∧ (0 : Fin 30) ∈ cols (R 3)) → (∀ h : Fin 6, (s h).1 ∈ R (Fin.ofNat 12 h.val) ∧ (s h).2 ∈ cols (R (Fin.ofNat 12 h.val))) → (∀ (i : Fin 25) (j : Fin 30), i ≠ 0 → z i j → ¬ (i ∈ a.1 ∧ j ∈ a.2) → ∃ k : Fin 12, i ∈ R k ∧ j ∈ cols (R k)) → (((1 : Fin 25) ∈ R 0 ∧ (3 : Fin 30) ∈ cols (R 0)) ∨ ((1 : Fin 25) ∈ R 1 ∧ (3 : Fin 30) ∈ cols (R 1)) ∨ ((1 : Fin 25) ∈ R 2 ∧ (3 : Fin 30) ∈ cols (R 2))) → False)) → ((let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688]; let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false; let a : Finset (Fin 25) × Finset (Fin 30) := ({0,1,5,6,13,23}, {2,4,7,8,12,19,23,24,28}); let s : Fin 6 → Fin 25 × Fin 30 := ![(2,18),(11,7),(12,12),(14,24),(17,27),(20,9)]; let cols := fun (S : Finset (Fin 25)) => Finset.univ.filter (fun (j : Fin 30) => ∀ i ∈ S, z i j); ∀ (R : Fin 12 → Finset (Fin 25)), (∀ k : Fin 12, (0 : Fin 25) ∉ R k ∧ (R k).Nonempty ∧ (cols (R k)).Nonempty) → ((1 : Fin 25) ∈ R 3 ∧ (0 : Fin 30) ∈ cols (R 3)) → (∀ h : Fin 6, (s h).1 ∈ R (Fin.ofNat 12 h.val) ∧ (s h).2 ∈ cols (R (Fin.ofNat 12 h.val))) → (∀ (i : Fin 25) (j : Fin 30), i ≠ 0 → z i j → ¬ (i ∈ a.1 ∧ j ∈ a.2) → ∃ k : Fin 12, i ∈ R k ∧ j ∈ cols (R k)) → (1 : Fin 25) ∈ R 3 → (3 : Fin 30) ∈ cols (R 3) → False)) → ((let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688]; let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false; let a : Finset (Fin 25) × Finset (Fin 30) := ({0,1,5,6,13,23}, {2,4,7,8,12,19,23,24,28}); let s : Fin 6 → Fin 25 × Fin 30 := ![(2,18),(11,7),(12,12),(14,24),(17,27),(20,9)]; let cols := fun (S : Finset (Fin 25)) => Finset.univ.filter (fun (j : Fin 30) => ∀ i ∈ S, z i j); ∀ (R : Fin 12 → Finset (Fin 25)), (∀ k : Fin 12, (0 : Fin 25) ∉ R k ∧ (R k).Nonempty ∧ (cols (R k)).Nonempty) → ((1 : Fin 25) ∈ R 3 ∧ (0 : Fin 30) ∈ cols (R 3)) → (∀ h : Fin 6, (s h).1 ∈ R (Fin.ofNat 12 h.val) ∧ (s h).2 ∈ cols (R (Fin.ofNat 12 h.val))) → (∀ (i : Fin 25) (j : Fin 30), i ≠ 0 → z i j → ¬ (i ∈ a.1 ∧ j ∈ a.2) → ∃ k : Fin 12, i ∈ R k ∧ j ∈ cols (R k)) → (((1 : Fin 25) ∈ R 4 ∧ (3 : Fin 30) ∈ cols (R 4)) ∨ ((1 : Fin 25) ∈ R 5 ∧ (3 : Fin 30) ∈ cols (R 5))) → False)) → (let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688]
let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false
let a : Finset (Fin 25) × Finset (Fin 30) := ({0, 1, 5, 6, 13, 23}, {2, 4, 7, 8, 12, 19, 23, 24, 28})
let s : Fin 6 → Fin 25 × Fin 30 := ![(2,18),(11,7),(12,12),(14,24),(17,27),(20,9)]
let cols := fun S : Finset (Fin 25) => Finset.univ.filter (fun j => ∀ i ∈ S, z i j)
¬ ∃ R : Fin 12 → Finset (Fin 25),
  (∀ k, (0 : Fin 25) ∉ R k ∧ (R k).Nonempty ∧ (cols (R k)).Nonempty) ∧
  ((1 : Fin 25) ∈ R (3 : Fin 12) ∧ (0 : Fin 30) ∈ cols (R (3 : Fin 12))) ∧
  (∃ k : Fin 12, k.val < 6 ∧ (1 : Fin 25) ∈ R k ∧ (3 : Fin 30) ∈ cols (R k)) ∧
  (∀ h, let k := Fin.ofNat 12 (h : Fin 6).val; (s h).1 ∈ R k ∧ (s h).2 ∈ cols (R k)) ∧
  ∀ i j, i ≠ 0 → z i j → ¬ (i ∈ a.1 ∧ j ∈ a.2) → ∃ k, i ∈ R k ∧ j ∈ cols (R k)) := by
  intro c1 c2 c3
  dsimp only at c1 c2 c3 ⊢
  rintro ⟨R, hR1, hR2, hR3, hR4, hR5⟩
  rcases hR3 with ⟨k, hk, hk1, hk3⟩
  fin_cases k
  · exact c1 R hR1 hR2 hR4 hR5 (Or.inl ⟨hk1, hk3⟩)
  · exact c1 R hR1 hR2 hR4 hR5 (Or.inr (Or.inl ⟨hk1, hk3⟩))
  · exact c1 R hR1 hR2 hR4 hR5 (Or.inr (Or.inr ⟨hk1, hk3⟩))
  · exact c2 R hR1 hR2 hR4 hR5 hk1 hk3
  · exact c3 R hR1 hR2 hR4 hR5 (Or.inl ⟨hk1, hk3⟩)
  · exact c3 R hR1 hR2 hR4 hR5 (Or.inr ⟨hk1, hk3⟩)
  · norm_num at hk
  · norm_num at hk
  · norm_num at hk
  · norm_num at hk
  · norm_num at hk
  · norm_num at hk
