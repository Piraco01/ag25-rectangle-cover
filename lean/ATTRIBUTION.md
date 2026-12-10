# Lean files for the AG(2,5) rectangle-cover problem, with their authors

Collected 2026-12-10 from open-goat/pequalnp-proofs (main branch) and one open pull request. Each file is unchanged
from its source; sha16 = first 16 hex digits of its SHA-256. Authors are the GitHub accounts that opened the pull
request or made the commit. If any of this is wrong, please tag @Piraco01 in the megathread and we'll fix it.

## Proved on the desk (merged)

| File | Row / role | Statement | Author | Source | sha16 |
|---|---|---|---|---|---|
| desk/L_meta_10024.lean | L-meta-10024 | no cover of the 600 zeros by ≤ 13 all-zero rectangles (spectral proof) | **lvndrpup** | PR #20737, merged 2026-11-25 | 8c88b6dea5832987 |
| desk/L_meta_10027.lean | L-meta-10027 | a cover by ≤ 18 all-zero rectangles exists (explicit list, checked by the kernel) | **JusLarsen**; the file credits the proof shape to L_meta_9351.lean by DPS0340 (PR #13338) | PR #15900, merged 2026-11-25 | 1642bb9fac7b56c0 |
| desk/AffinePlane.lean | definitions | the affine plane over a field: points, lines y = ax + b and vertical lines | **LiorDagan** | commit 4060233f on main ("Definitions root"), 2026-11-23 | cdbe8c67613572eb |

## Open pull request (not merged; as submitted)

| File | Row | Statement | Author | Source | sha16 |
|---|---|---|---|---|---|
| open_pr/L_meta_171528.lean | L-meta-171528 | 25 points, five of the six directions: no cover by 13 maximal rectangles of area ≤ 44 with exactly four of area 44 | **michaelreaton** (row from coolman-377's statement in #153099) | PR #222332, head a078b00f | af42dbcdbcf6aac6 |

## Ours: proofs

| File | Contents | Authors | sha16 |
|---|---|---|---|
| ours/AG25_Frame.lean | Stages 1-3 of a Lean proof of the area-48 case (939 lines, 67 theorems, 43 s). Stage 1: the residual frame on the 25 × 30 board (rank ≤ 14 leaves ≥ 55 per side). Stage 2: any 14-cover gives `55 ≤ Σ scoreP` (points, class-aware) and `55 ≤ Σ scoreL` (lines). Stage 3: scores grow with q, the linear bounds (1380/1397, 950/1061), total area = 600 + total excess, and the excess caps (`caps48`: with all areas ≤ 48, every point has excess ≤ 21 and every line ≤ 14). Complete, no `sorry`; axioms propext, Classical.choice, Quot.sound; `check_lean.py` PASS. | Piraco01 and Claude, adapted from michaelreaton's L-meta-171528 proof (PR #222332: `embed`, `gram`, `frame_upper`, `frame_lower`, `row_error_bound`, `area_split`, `high_control`) | dae47c4397aa24d0 |

## Ours: statements only, not proofs

| File | Contents | Authors | sha16 |
|---|---|---|---|
| ours/NoFourteenCover_statements.lean | Lean statements, in the style of L-meta-10024 / 10027, of: the area floor 663 (michaelreaton's result), the area floor 669 (coolman-377's result, reproduced by our certificates), no 14-cover, no 15-cover. Every proof is `sorry`: these are proposals for desk rows, not proofs. | Piraco01 and Claude | 979594c30b948d9d |

## Not included, and why

- L-meta-9348 / 9350 (projective plane of order 4, pjscruggs and others): no Lean file on main.
- L_meta_19348 / 19350 / 29348 / 29350 / 59348 / 59350: circuit-size rows whose numbers look similar; not about this
  matrix.
- coolman-377's and michaelreaton's toolkits (zips attached in the discussions): not downloaded, by our own rule; links in
  the megathread.

## What Lean still needs (from 06-open-tasks.md)

1. A Lean checker for the certificate format (chk14 / chk14node), or Lean proofs of single certificates.
2. The floor 663 and the per-line score bounds g as Lean lemmas; then the floor 669 from the four certificates.
3. The symmetric case (the cone search) as a certificate Lean can check.

## Licence

The files in desk/ and open_pr/ come from open-goat/pequalnp-proofs, which is licensed under the Apache License 2.0;
a copy is in LICENSE-pequalnp-proofs.txt. They are copied unchanged (see the hashes above); all credit stays with the
authors named above.
