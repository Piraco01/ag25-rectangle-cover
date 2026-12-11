import S4cB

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

end PEqualNP.Outside.AG25Frame
