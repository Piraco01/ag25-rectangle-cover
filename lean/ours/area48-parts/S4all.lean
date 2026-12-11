import S4cB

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
