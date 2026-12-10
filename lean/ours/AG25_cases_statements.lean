import Mathlib
-- STATEMENTS ONLY, NOT PROOFS (Piraco01 and Claude, 2026-12-10), drafted as proposals for the P vs NP hub
-- ("propose each closed case as its own Lean statement", brilliant-hq in the AG(2,5) megathread #222671).
-- Every `sorry` is an open proof obligation. The matrix and the statement shape follow the merged
-- L_meta_10024.lean (lvndrpup, PR #20737) and L_meta_10027.lean (JusLarsen, PR #15900): row i of M is number i of
-- the list, entry (i, j) is binary digit j of it, a 1 means point i is on line j.
--
-- "Exact (LP) certificate" below = michaelreaton's charge-certificate LP, adapted to this board by Piraco01 and Claude,
-- rounded to an integer certificate and verified by an independent exact checker.
--
-- Every cover can be enlarged to a cover by maximal rectangles, and a 14-cover's largest maximal rectangle has area
-- 48, 49, 50 or 54. The case statements below split "no 14-cover" by that largest area.
--   CLOSED by computer (exact certificates, not Lean): floor 663 (michaelreaton), floor 669 (coolman-377; reproduced
--   by Piraco01 and Claude), largest area 48, largest area 49 with exactly one or with 10..14 rectangles of area 49,
--   and the symmetric case (exhaustive search).
--   OPEN: largest area 49 with 2..9 rectangles of area 49, largest area 50, largest area 54, hence no_cover_14.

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

/-- The scaling v ↦ 2v about point 0, on points and on lines (order 4; it maps zeros to zeros). -/
def scalePts : List ℕ := [0, 2, 4, 1, 3, 10, 12, 14, 11, 13, 20, 22, 24, 21, 23, 5, 7, 9, 6, 8, 15, 17, 19, 16, 18]
def scaleLines : List ℕ := [0, 2, 4, 1, 3, 5, 7, 9, 6, 8, 10, 12, 14, 11, 13, 15, 17, 19, 16, 18, 20, 22, 24, 21, 23,
  25, 27, 29, 26, 28]
def σ (i : Fin 25) : Fin 25 := ⟨scalePts.getD i.val 0 % 25, Nat.mod_lt _ (by decide)⟩
def τ (j : Fin 30) : Fin 30 := ⟨scaleLines.getD j.val 0 % 30, Nat.mod_lt _ (by decide)⟩
def scale (r : Rect) : Rect := (r.1.image σ, r.2.image τ)

-- Closed by computer -----------------------------------------------------------------------------------------

/-- Area floor 663 for 14 rectangles (michaelreaton: residual-frame bound, exact rational computation). -/
theorem area_floor_663 : ∀ L : List Rect, L.length = 14 → IsCover L → 663 ≤ area L := by
  sorry

/-- Area floor 669 for 14 rectangles (coolman-377; reproduced by Piraco01 and Claude with four exact LP
certificates, one per largest area 48, 49, 50, 54, premise the floor 663). -/
theorem area_floor_669 : ∀ L : List Rect, L.length = 14 → IsCover L → 669 ≤ area L := by
  sorry

/-- No 14-cover by maximal rectangles of area at most 48 (exact certificate 53.38 < 55; coolman-377 closed it too). -/
theorem no_cover14_largest48 :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ ∀ r ∈ L, IsMaximal r ∧ rarea r ≤ 48 := by
  sorry

/-- No 14-cover by maximal rectangles of area at most 49 with exactly one of area 49 (exact certificate). -/
theorem no_cover14_largest49_one :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ (∀ r ∈ L, IsMaximal r ∧ rarea r ≤ 49) ∧
      countArea 49 L = 1 := by
  sorry

/-- No 14-cover by maximal rectangles of area at most 49 with at least 10 of area 49 (five exact certificates,
a = 10 .. 14, premise the floor 669). -/
theorem no_cover14_largest49_ten :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ (∀ r ∈ L, IsMaximal r ∧ rarea r ≤ 49) ∧
      10 ≤ countArea 49 L := by
  sorry

/-- No cover by at most 14 maximal rectangles that the scaling about point 0 maps onto itself (exhaustive search
over the 150 zero orbits; every symmetric 14-set leaves at least 56 zeros uncovered). -/
theorem no_symmetric_cover14 :
    ¬ ∃ L : List Rect, L.length ≤ 14 ∧ IsCover L ∧ (∀ r ∈ L, IsMaximal r) ∧ (L.map scale).Perm L := by
  sorry

-- Open --------------------------------------------------------------------------------------------------------

/-- OPEN: largest area 49 with 2 to 9 rectangles of area 49. -/
theorem no_cover14_largest49_two_to_nine :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ (∀ r ∈ L, IsMaximal r ∧ rarea r ≤ 49) ∧
      2 ≤ countArea 49 L ∧ countArea 49 L ≤ 9 := by
  sorry

/-- OPEN: largest area 50. -/
theorem no_cover14_largest50 :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ (∀ r ∈ L, IsMaximal r ∧ rarea r ≤ 50) ∧
      1 ≤ countArea 50 L := by
  sorry

/-- OPEN: largest area 54. -/
theorem no_cover14_largest54 :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ (∀ r ∈ L, IsMaximal r) ∧ 1 ≤ countArea 54 L := by
  sorry

/-- OPEN: no cover by at most 14 rectangles (the twin of L-meta-10024 one step up). -/
theorem no_cover_14 : ¬ ∃ L : List Rect, L.length ≤ 14 ∧ IsCover L := by
  sorry

end PEqualNP.Outside.AG25
