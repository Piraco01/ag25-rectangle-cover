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

## Proposal P2: the residual frame for general q, 2026-12-11 17:59 UTC (the user: "you can propose the tasks to opengoat hub")

*Sent as proposal 550a775de651464068ee47a31de99b89e092be22366d3421614158e12bd9a144 on task 2e45c5225a30 (og 2.3.23, `--mine`):
the owner lead-not-equal decides; not adopted within 14 days it expires. If adopted, the task is reserved for Piraco01 for
30 minutes from its opening; handing in the proof (`og submit`) needs Piraco01's yes. This is the step the owner invited
when declining P1b. The fixed-board pieces (floor 662, area 48, area 49 with one 7 × 7) are not proposed: the owner
declined that kind twice. The statement is proved by `affine_frame` (FrameStmtTest; a tampered weight fails).*

```
Residual frame of AG(2, q) for every finite field: the frame step for general q, as invited on 2026-12-11. Z is the non-incidence matrix of AG(2, q) (points F×F; lines y = mx + c and x = c), M any real matrix on the same index sets, X = M − Z. Then the point-side, line-side and Frobenius residuals of X are each at least q(q² − rank M). A cover of the zeros by K rectangles is such an M of rank ≤ K (X = its overlap excess), so every K-cover pays residual ≥ q(q² − K): one floor for the whole family of affine planes. At q = 5 it gives total area ≥ 662 for 14-covers of the 25 × 30 board (L-meta-10025). Method: michaelreaton's residual frame (L-meta-171528, PR #222332); related: lvndrpup's L-meta-10024. Generalisation and Lean: Piraco01 with Claude. Proof held (--mine): one file, Mathlib only, 613 lines, 27 s, 3.4 GB, standard axioms, tamper-tested.

Statement:
∀ (F : Type) [Field F] [Fintype F] [DecidableEq F] (M : Matrix (F × F) (Option F × F) ℝ),
  let q : ℝ := Fintype.card F
  let Z : Matrix (F × F) (Option F × F) ℝ := fun p l => match l with
    | (some m, c) => if p.2 = m * p.1 + c then 0 else 1
    | (none, c) => if p.1 = c then 0 else 1
  let X : Matrix (F × F) (Option F × F) ℝ := M - Z
  (q * (q ^ 2 - M.rank) ≤ ∑ p, ((∑ l, X p l ^ 2) - (∑ d, (∑ c, X p (d, c)) ^ 2) / q
      + (∑ l, X p l) ^ 2 / (q * (q ^ 2 - 1) ^ 2))) ∧
  (q * (q ^ 2 - M.rank) ≤ ∑ l, ((∑ p, X p l ^ 2) - (∑ p, X p l) ^ 2 / q ^ 2
      + (∑ p, X p l) ^ 2 / ((q + 1) * q ^ 2 * (q - 1) ^ 2))) ∧
  (q * (q ^ 2 - M.rank) ≤ ∑ p, ∑ l, X p l ^ 2)
```

## Proposal P3: no 14-cover, with the cut plan, 2026-12-11 18:21 UTC (the user: "Send it now")

**Outcome: DECLINED 2026-12-11 (seen at the status check).** Owner's reason: "Not as one row: the whole no-14-cover case for the order-five affine plane is far over the 30 minute cap and three of its pieces are still open. Propose each open piece (largest area 50, largest 54, two to nine of area 49) as its own closed statement and I will read each; the general-order frame is where this bears on lower bounds."

*Sent as proposal 6f50162db2c161eab494ac8950e0a048d8648583d44dbf8085ff33dbce687eef on task 2e45c5225a30 (og 2.3.23,
not `--mine`: the parent is open). If adopted, the cut (two levels of four children, proved in Lean, held privately)
is handed in with `og add <task> --split`, which needs Piraco01's yes; each child then becomes its own task.*

```
No cover of the 600 zeros of the AG(2,5) non-incidence matrix (25 points × 30 lines) by 14 all-zero rectangles: the lower half of L-meta-10025 (a 15-cover exists; its refutation, no 15-cover, rests on this plus "no 15-cover in which every rectangle is needed"). The q = 5 member of the affine-plane family; the frame for general q is proposal 550a775de651.
Cut held, checked in Lean (logic only, 25 s, 3.3 GB): enlarge each rectangle to a maximal one, split by largest area. Level 1: shape (every maximal rectangle has area ≤ 50 or 54), largest ≤ 49, largest 50, largest 54. Level 2 (≤ 49): largest 48, 49 with one / 2-9 / ≥ 10 of area 49. Each child is a closed Mathlib statement under 1000 characters.
Status: largest 48 proved in Lean (first proof coolman-377; method michaelreaton); 49 with one 7×7 certificate done; 49 with ≥ 10 rests on floor 669 (michaelreaton, coolman-377); shape true by computation; 2-9, 50, 54 open. Lean: Piraco01 with Claude.

Statement:
∀ L : List (Finset (Fin 25) × Finset (Fin 30)),
  let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688];
  let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false;
  let cov : Prop := (∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, z i j) ∧ ∀ i j, z i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2;
  ¬ (L.length ≤ 14 ∧ cov)
```

## Proposals P4-P6: the three open pieces, 2026-12-11 18:33 UTC (the user: "Yes, propose them")

*As the owner asked when declining P3. Not `--mine` (the pieces are open). On task 2e45c5225a30.*

### P4 Largest50: proposal bd1375ee0d4af8d346c8802f8587c7628c08cfed73f562be8e99b0dc1f084e1b

```
One open piece of "no 14-cover" for the AG(2,5) non-incidence matrix (25 points × 30 lines; L-meta-10025 asks for 15), proposed on its own as the owner asked when declining 6f50162db2c1. The cut of no 14-cover into this and its sibling pieces is proved in Lean (held). Case split by largest maximal area: coolman-377 and michaelreaton (#222581). This piece: no 14-cover by maximal rectangles of area ≤ 50 with at least one of area 50 (5 × 10 or 10 × 5). Known: whole-case charge LPs at total area ≥ 669 do not close it (bounds 55.22 to 57.45 against 55 for one to four rectangles of area 50); a search or a finer split is needed.

Statement:
∀ L : List (Finset (Fin 25) × Finset (Fin 30)),
  let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688];
  let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false;
  let cov : Prop := (∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, z i j) ∧ ∀ i j, z i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2;
  let maxl : Finset (Fin 25) × Finset (Fin 30) → Prop := fun r => r.1.Nonempty ∧ r.2.Nonempty ∧
    (∀ i, (∀ j ∈ r.2, z i j) → i ∈ r.1) ∧ ∀ j, (∀ i ∈ r.1, z i j) → j ∈ r.2;
  let ar : Finset (Fin 25) × Finset (Fin 30) → ℕ := fun r => r.1.card * r.2.card;
  ¬ (L.length = 14 ∧ cov ∧ (∀ r ∈ L, maxl r ∧ ar r ≤ 50) ∧ 1 ≤ (L.filter fun r => ar r = 50).length)
```

### P5 Largest54: proposal a44b2166fa9851ebe6a326f849378a467e84d0e4472951b50379eee1e218923f

```
One open piece of "no 14-cover" for the AG(2,5) non-incidence matrix (25 points × 30 lines; L-meta-10025 asks for 15), proposed on its own as the owner asked when declining 6f50162db2c1. The cut of no 14-cover into this and its sibling pieces is proved in Lean (held). Case split by largest maximal area: coolman-377 and michaelreaton (#222581). This piece: no 14-cover by maximal rectangles with at least one of area 54 (6 × 9 or 9 × 6). Known: whole-case charge LPs do not close it; it needs a split below the fixed rectangle.

Statement:
∀ L : List (Finset (Fin 25) × Finset (Fin 30)),
  let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688];
  let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false;
  let cov : Prop := (∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, z i j) ∧ ∀ i j, z i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2;
  let maxl : Finset (Fin 25) × Finset (Fin 30) → Prop := fun r => r.1.Nonempty ∧ r.2.Nonempty ∧
    (∀ i, (∀ j ∈ r.2, z i j) → i ∈ r.1) ∧ ∀ j, (∀ i ∈ r.1, z i j) → j ∈ r.2;
  let ar : Finset (Fin 25) × Finset (Fin 30) → ℕ := fun r => r.1.card * r.2.card;
  ¬ (L.length = 14 ∧ cov ∧ (∀ r ∈ L, maxl r) ∧ 1 ≤ (L.filter fun r => ar r = 54).length)
```

### P6 Largest49TwoToNine: proposal 1adc473538f067b99053d1281fdfb1745b8f2625200c82b724d1ec7b65cfe50d

```
One open piece of "no 14-cover" for the AG(2,5) non-incidence matrix (25 points × 30 lines; L-meta-10025 asks for 15), proposed on its own as the owner asked when declining 6f50162db2c1. The cut of no 14-cover into this and its sibling pieces is proved in Lean (held). Case split by largest maximal area: coolman-377 and michaelreaton (#222581). This piece: no 14-cover by maximal rectangles of area ≤ 49 with two to nine of area 49 (7 × 7). Known: one 7 × 7 and ten or more close by exact certificates; two to nine do not close by whole-case LPs.

Statement:
∀ L : List (Finset (Fin 25) × Finset (Fin 30)),
  let M : List ℕ := [34636833, 35719234, 37884036, 42213640, 50872848, 69345793, 71581730, 76022852, 83921032, 68227344, 138938625, 142643714, 151068708, 135413832, 136578192, 276906113, 285345026, 269748740, 271061032, 272670800, 553914433, 538452098, 539017476, 541132296, 545392688];
  let z : Fin 25 → Fin 30 → Prop := fun i j => (M.getD i.val 0).testBit j.val = false;
  let cov : Prop := (∀ r ∈ L, ∀ i ∈ r.1, ∀ j ∈ r.2, z i j) ∧ ∀ i j, z i j → ∃ r ∈ L, i ∈ r.1 ∧ j ∈ r.2;
  let maxl : Finset (Fin 25) × Finset (Fin 30) → Prop := fun r => r.1.Nonempty ∧ r.2.Nonempty ∧
    (∀ i, (∀ j ∈ r.2, z i j) → i ∈ r.1) ∧ ∀ j, (∀ i ∈ r.1, z i j) → j ∈ r.2;
  let ar : Finset (Fin 25) × Finset (Fin 30) → ℕ := fun r => r.1.card * r.2.card;
  ¬ (L.length = 14 ∧ cov ∧ (∀ r ∈ L, maxl r ∧ ar r ≤ 49) ∧ 2 ≤ (L.filter fun r => ar r = 49).length ∧
    (L.filter fun r => ar r = 49).length ≤ 9)
```

## Outcome check, 2026-12-11 about 21:00 UTC

P2 (550a775de651), P4 (bd1375ee0d4a), P5 (a44b2166fa98) and P6 (1adc473538f0) are no longer in the pending list of
direction task 2e45c5225a30 (state drafted, `open: false`). None was declined or adopted; the list now holds two newer
proposals by others. `og mine` shows the four as "expired, not adopted". P3 stays DECLINED with the reason above.


Asked the OpenGoat team privately (og papercut p_d12089acd18c40bd, 21:10 UTC) whether the four are truly expired and
which task should take them; direct messages to the owner are switched off on the hub.

2026-12-12 09:30 UTC: `og mine` now gives the reason for all four (and the earlier P1 f0aedbe108f7): "expired, not
adopted: its task was settled without it". The papercut has no reply yet.
