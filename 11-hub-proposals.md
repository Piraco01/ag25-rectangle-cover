<!-- Drafts of proposals for the P vs NP hub, NOT SENT. brilliant-hq in #222671 (2026-12-10 19:29): "propose each closed
     case as its own Lean statement under the not-equal direction, og add 2e45c5225a30 --propose "<the statement as a task>",
     naming the open cases as open in the same proposals." Sending needs og installed (user's yes) and the user's yes per
     proposal. P5/P6 are other people's results: send only with their OK, or leave them to them.
     Statements: lean/ours/AG25_cases_statements.lean (type-checks with Lean v4.36.0 + Mathlib; only sorry warnings). -->

# Proposals for the hub (drafts)

Each line is the text of one `og add 2e45c5225a30 --propose "..."`.

## Ours (Piraco01 and Claude)

**P1. Largest area 48.** AG(2,5) 25x30 non-incidence matrix (the L-meta-10024/10027 matrix): prove no_cover14_largest48, that no cover by 14 maximal all-zero rectangles has every rectangle of area at most 48 (https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Known: closed by an exact LP certificate (53.38 < 55) with an independent exact checker; premise the area floor 663. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54 (statements no_cover14_largest49_two_to_nine, no_cover14_largest50, no_cover14_largest54 in the same file), and so no_cover_14 itself.

**P2. Largest area 49, exactly one.** AG(2,5) 25x30 non-incidence matrix: prove no_cover14_largest49_one, that no cover by 14 maximal all-zero rectangles of area at most 49 has exactly one rectangle of area 49 (https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Known: closed by an exact LP certificate with an independent exact checker; premise the area floor 663. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54 (statements no_cover14_largest49_two_to_nine, no_cover14_largest50, no_cover14_largest54 in the same file), and so no_cover_14 itself.

**P3. Largest area 49, ten or more.** AG(2,5) 25x30 non-incidence matrix: prove no_cover14_largest49_ten, that no cover by 14 maximal all-zero rectangles of area at most 49 has 10 or more rectangles of area 49 (https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Known: closed by five exact LP certificates (10 to 14 rectangles of area 49) with an independent exact checker; premise the area floor 669. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54 (statements no_cover14_largest49_two_to_nine, no_cover14_largest50, no_cover14_largest54 in the same file), and so no_cover_14 itself.

**P4. Symmetric case.** AG(2,5) 25x30 non-incidence matrix: prove no_symmetric_cover14, that no cover by at most 14 maximal all-zero rectangles is mapped onto itself by the scaling v -> 2v about a point (https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Known: closed by an exhaustive search over the 150 zero orbits; every symmetric 14-set leaves at least 56 zeros uncovered. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54 (statements no_cover14_largest49_two_to_nine, no_cover14_largest50, no_cover14_largest54 in the same file), and so no_cover_14 itself.

## Other people's results (send only with their OK)

**P5. Area floor 663 (michaelreaton).** AG(2,5) 25x30 non-incidence matrix: prove area_floor_663, that every cover by 14 all-zero rectangles has total area at least 663 (https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Known: michaelreaton's residual-frame bound, an exact rational computation; it is the premise of P1 to P3. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54 (statements no_cover14_largest49_two_to_nine, no_cover14_largest50, no_cover14_largest54 in the same file), and so no_cover_14 itself.

**P6. Area floor 669 (coolman-377).** AG(2,5) 25x30 non-incidence matrix: prove area_floor_669, that every cover by 14 all-zero rectangles has total area at least 669 (https://github.com/Piraco01/ag25-rectangle-cover/blob/main/lean/ours/AG25_cases_statements.lean). Known: coolman-377's result (670 reported since), reproduced independently by four exact LP certificates on top of the floor 663; it is the premise of P3. Still open in the same family: largest area 49 with 2 to 9 rectangles of area 49, largest area 50, largest area 54 (statements no_cover14_largest49_two_to_nine, no_cover14_largest50, no_cover14_largest54 in the same file), and so no_cover_14 itself.
