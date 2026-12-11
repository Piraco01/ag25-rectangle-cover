import FrameBase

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
