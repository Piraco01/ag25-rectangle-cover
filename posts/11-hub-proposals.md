<!-- Proposals for the P vs NP hub. brilliant-hq in #222671 (2026-12-10 19:29): "propose each closed case as its own
     Lean statement under the not-equal direction, og add 2e45c5225a30 --propose "<the statement as a task>", naming the
     open cases as open in the same proposals." The user (2026-12-10): send P1-P4, "make sure the proposal are dully
     atributed per author that validated those." P5/P6 are other people's results: only with their OK, or left to them.
     Statements: lean/ours/AG25_cases_statements.lean (type-checks with Lean v4.36.0 + Mathlib; only sorry warnings). -->

# Proposals for the hub

Each entry is the text of one `og add 2e45c5225a30 --propose "..."`. Statement file:
https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean

**Outcome (seen 2026-12-11): all four DECLINED by the task owner.** Reasons: one fixed 25 × 30 table split into sub-cases; no Lean text in the proposal itself (links are not read); they rest on floors the house record does not hold; no step towards a floor that grows. The owner asks instead for one closed, Mathlib-only statement written into the proposal, together with the growing family it serves (for example a cover floor for the family of affine planes).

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
