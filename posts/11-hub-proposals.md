<!-- Proposals for the P vs NP hub. brilliant-hq in #222671 (2026-12-10 19:29): "propose each closed case as its own
     Lean statement under the not-equal direction, og add 2e45c5225a30 --propose "<the statement as a task>", naming the
     open cases as open in the same proposals." The user (2026-12-10): send P1-P4, "make sure the proposal are dully
     atributed per author that validated those." P5/P6 are other people's results: only with their OK, or left to them.
     Statements: lean/ours/AG25_cases_statements.lean (type-checks with Lean v4.36.0 + Mathlib; only sorry warnings). -->

# Proposals for the hub

Each entry is the text of one `og add 2e45c5225a30 --propose "..."`. Statement file:
https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean

**Outcome (seen 2026-12-11): all four DECLINED by the task owner.** Reasons: one fixed 25 × 30 table split into sub-cases; no Lean text in the proposal itself (links are not read); they rest on floors the house record does not hold; no step towards a floor that grows. The owner asks instead for one closed, Mathlib-only statement written into the proposal, together with the growing family it serves (for example a cover floor for the family of affine planes).

## New proposal, 2026-12-11 (Piraco01 and Claude; the user: "draft and send")

**Outcome: DECLINED 2026-12-11 16:00 (two minutes after sending).** Reason: one branch of one fixed 25 × 30 matrix, with its own definitions and a proof of about 8 GB, is beyond a single statement row and the judge, and one finite case does not move the asymptotic question. The owner's invitation: "the frame step, stated for general q as one self-contained Mathlib statement. Send that and it is read the round it arrives."

**P1b. Largest area 48, with the proof held.** *Sent 2026-12-11 as proposal f0aedbe108f730d3 on task 2e45c5225a30
(og 2.3.23, `--mine`): the owner lead-not-equal decides; not adopted within 14 days it expires. If adopted, the new task
is reserved for Piraco01 for 30 minutes from its opening: the proof must be handed in (`og submit`) within that window,
or it opens to everyone.* It answers the decline of the four: the Lean statement is in the text (Mathlib only), no
floor from outside (the proof proves total area ≥ 662 itself), and it names the family (k(q) for AG(2, q)). The hub
limits a proposal to 2,000 characters, so the prose is short; the proof is lean/ours/AG25_NoCover14_Largest48.lean (held privately since 2026-12-11).

```
CLOSED, PROOF HELD. No 14-cover of the AG(2,5) 25x30 non-incidence matrix (L-meta-10024/10027) by maximal all-zero rectangles of area <=48. Mathlib only; Lean below. Our proof: one file, no outside floor (total area >=662 proved inside); 698 s, 8.02 GB, no sorry/native_decide, standard axioms; tampered copies fail.
Family: k(q) = fewest all-zero rectangles covering the zeros of the q^2 x (q^2+q) non-incidence matrix of AG(2,q). At q=5, 14<=k<=18 in Lean; this closes 9 of the 15 largest-area branches, a first Lean step to k(5)>=15. The frame part (Gram qI, rank<=K) has the same form for every q; its general form is not yet proved.
Credit: first closed by coolman-377 (not Lean); Lean proof Piraco01 and Claude; method adapted from michaelreaton (L-meta-171528).
import Mathlib
namespace PEqualNP.Outside.AG25
def M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032,
  68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032,
  272670800, 553914433, 538452098, 539017476, 541132296, 545392688]
def zero (i : Fin 25) (j : Fin 30) : Prop := (M.getD i.val 0).testBit j.val = false
abbrev Rect := Finset (Fin 25) × Finset (Fin 30)
def IsRect (r : Rect) : Prop := ∀ i ∈ r.1, ∀ j ∈ r.2, zero i j
def IsMaximal (r : Rect) : Prop :=
  IsRect r ∧ r.1.Nonempty ∧ r.2.Nonempty ∧
  (∀ i : Fin 25, (∀ j ∈ r.2, zero i j) → i ∈ r.1) ∧ (∀ j : Fin 30, (∀ i ∈ r.1, zero i j) → j ∈ r.2)
def IsCover (L : List Rect) : Prop :=
  (∀ r ∈ L, IsRect r) ∧ ∀ (i : Fin 25) (j : Fin 30), zero i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2
def rarea (r : Rect) : ℕ := r.1.card * r.2.card
theorem no_cover14_largest48 :
    ¬ ∃ L : List Rect, L.length = 14 ∧ IsCover L ∧ ∀ r ∈ L, IsMaximal r ∧ rarea r ≤ 48 := by
  sorry
end PEqualNP.Outside.AG25
```

## Ours (Piraco01 and Claude): all four sent 2026-12-10

**P1. Largest area 48.** *Sent 2026-12-10 as proposal d41dffdf95f101d1 on task 2e45c5225a30 (og 2.3.23); the lead decides within 14 days.*
AG(2,5) 25x30 non-incidence matrix (the L-meta-10024/10027 matrix): prove no_cover14_largest48, that no cover by 14 maximal all-zero rectangles has every rectangle of area at most 48 (statement: https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Credit: first closed by coolman-377 (#222581); closed independently by Piraco01 and Claude with an exact LP certificate (53.38 < 55) and an independent exact checker. Method: michaelreaton's residual-frame charge certificate, adapted to this board. Premise: the area floor 663 (michaelreaton). Computer results, not Lean yet. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54, and so no_cover_14 itself (statements in the same file).

**P2. Largest area 49, exactly one.** *Sent 2026-12-10 as proposal 8fb2839c96d168f1 on task 2e45c5225a30 (og 2.3.23); the lead decides within 14 days.*
AG(2,5) 25x30 non-incidence matrix: prove no_cover14_largest49_one, that no cover by 14 maximal all-zero rectangles of area at most 49 has exactly one rectangle of area 49 (statement: https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Credit: closed by Piraco01 and Claude with an exact LP certificate and an independent exact checker. Method: michaelreaton's residual-frame charge certificate, adapted to this board, with coolman-377's matching of the cells covered exactly twice. Premise: the area floor 663 (michaelreaton). Computer results, not Lean yet. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54, and so no_cover_14 itself (statements in the same file).

**P3. Largest area 49, ten or more.** *Sent 2026-12-10 as proposal ff6c6ca4ddcfb34a on task 2e45c5225a30 (og 2.3.23); the lead decides within 14 days.*
AG(2,5) 25x30 non-incidence matrix: prove no_cover14_largest49_ten, that no cover by 14 maximal all-zero rectangles of area at most 49 has 10 or more rectangles of area 49 (statement: https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Credit: closed by Piraco01 and Claude with five exact LP certificates (10 to 14 rectangles of area 49) and an independent exact checker. Method: michaelreaton's residual-frame charge certificate, adapted to this board, with coolman-377's matching of the cells covered exactly twice. Premise: the area floor 669 (coolman-377; reproduced by Piraco01 and Claude), which rests on the floor 663 (michaelreaton). Computer results, not Lean yet. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54, and so no_cover_14 itself (statements in the same file).

**P4. Symmetric case.** *Sent 2026-12-10 as proposal 519c9cb4fdf21cb1 on task 2e45c5225a30 (og 2.3.23); the lead decides within 14 days.*
AG(2,5) 25x30 non-incidence matrix: prove no_symmetric_cover14, that no cover by at most 14 maximal all-zero rectangles is mapped onto itself by the scaling v -> 2v about a point (statement: https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Credit: closed by Piraco01 and Claude by an exhaustive search over the 150 zero orbits (every symmetric 14-set leaves at least 56 zeros uncovered). Not Lean yet. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54, and so no_cover_14 itself (statements in the same file).

## Other people's results (not sent: only with their OK, or left to them to propose)

**P5. Area floor 663.** Result of michaelreaton (residual-frame bound, exact rational computation); rechecked in exact rationals by Piraco01 and Claude. Statement area_floor_663 in the same file. Premise of P1 to P3.

**P6. Area floor 669.** Result of coolman-377 (670 reported since); reproduced independently by Piraco01 and Claude with four exact LP certificates (michaelreaton's charge-certificate method, adapted). Statement area_floor_669 in the same file. Premise of P3.
