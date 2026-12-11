import S4cB

namespace PEqualNP.Outside.AG25Frame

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
  rw [if_pos hw0]

end Cert48

end PEqualNP.Outside.AG25Frame
