import Mathlib
-- STATEMENTS ONLY, NOT PROOFS (Piraco01 and Claude, 2026-12-10). Every `sorry` below is an open proof obligation.
-- Proposed as desk rows in the AG(2,5) megathread. The matrix and the statement shape follow the merged
-- L_meta_10024.lean (lvndrpup, PR #20737) and L_meta_10027.lean (JusLarsen, PR #15900), so the three read alike:
-- row i of M is number i of the list, entry (i, j) is binary digit j of it, a 1 means point i is on line j.
--
-- What is known for these statements (computer results, see the paper in the megathread):
--   area floor 663: michaelreaton (exact rational computation, not Lean);
--   area floor 669: coolman-377; reproduced by Piraco01 and Claude with four exact LP certificates (one per largest
--     area 48, 49, 50, 54), checked by chk14node, premises: the floor 663 and the per-line score bounds g;
--   no 14-cover: OPEN (largest area 48 and "49 with one 7 x 7" closed by certificates; the rest open).

namespace PEqualNP.Outside.AG25

def M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032,
  68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032,
  272670800, 553914433, 538452098, 539017476, 541132296, 545392688]

/-- Entry (i, j) of the matrix is 0: point i is not on line j. -/
def zero (i : Fin 25) (j : Fin 30) : Prop := (M.getD i.val 0).testBit j.val = false

/-- `L` is a cover of the zeros by all-zero rectangles (rows times columns), as in L-meta-10024 / 10027. -/
def IsCover (L : List (Finset (Fin 25) × Finset (Fin 30))) : Prop :=
  (∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, zero i j) ∧ ∀ (i : Fin 25) (j : Fin 30), zero i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2

/-- Total area of the rectangles of `L`, counted with overlaps. -/
def area (L : List (Finset (Fin 25) × Finset (Fin 30))) : ℕ := (L.map fun r => r.1.card * r.2.card).sum

/-- Area floor 663 for 14 rectangles (michaelreaton). Premise of the certificates; open in Lean. -/
theorem area_floor_663 : ∀ L : List (Finset (Fin 25) × Finset (Fin 30)),
    L.length = 14 → IsCover L → 663 ≤ area L := by
  sorry

/-- Area floor 669 for 14 rectangles (coolman-377; our certificates reproduce it). Open in Lean. -/
theorem area_floor_669 : ∀ L : List (Finset (Fin 25) × Finset (Fin 30)),
    L.length = 14 → IsCover L → 669 ≤ area L := by
  sorry

/-- No cover by at most 14 rectangles: the twin of L-meta-10024 one step up. OPEN. -/
theorem no_cover_14 : ¬ ∃ L : List (Finset (Fin 25) × Finset (Fin 30)), L.length ≤ 14 ∧ IsCover L := by
  sorry

/-- The refutation of L-meta-10025 the desk asks for: no cover by at most 15 rectangles. OPEN. -/
theorem no_cover_15 : ¬ ∃ L : List (Finset (Fin 25) × Finset (Fin 30)), L.length ≤ 15 ∧ IsCover L := by
  sorry

end PEqualNP.Outside.AG25
