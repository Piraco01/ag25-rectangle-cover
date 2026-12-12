# Lean proofs: held privately for now

From 2026-12-11 our Lean proof files are kept in a private repository until the question of credit on the OpenGoat
hub is settled (the hub ledger credits one solver per task, and the OpenGoat team is checking how the person who
submits affects the credit shown). Piraco01 does not submit these proofs to the hub; a finished proof goes to the
author of the case for their submission.

| Proof | Result | Check | Authors and roles |
|---|---|---|---|
| `AG25_NoCover14_Largest48.lean` (with its parts `AG25_Frame.lean`, `area48-parts/S4cB.lean`, `S4all.lean`) | `no_cover14_largest48`: no 14-cover by maximal all-zero rectangles of area ≤ 48 (9 of the 15 largest-area branches); no floor from outside Lean | PASS, 698 s, peak 8.02 GB, standard axioms only; two tampered copies fail | first proof of the case: **coolman-377** (exact casework); method: **michaelreaton** (residual frame, L-meta-171528 Lean proof, profile LP and exact certificates); related: **lvndrpup** (L-meta-10024); adaptation, certificate and Lean: Piraco01 (lead) with Claude (Anthropic's AI model) |
| `affine-frame/AffineFrame_GeneralQ.lean` | `affine_frame`: the residual frame for every affine plane AG(2, q), every finite field | PASS, 27 s, peak 3.43 GB; three tampered copies fail | statement asked for by the hub task's owner; method: **michaelreaton**; related: **lvndrpup**; generalisation and Lean: Piraco01 (lead) with Claude |
| `pieces/Floor662.lean` | `Floor662Stmt`: 14 rectangles covering the 600 zeros have total area ≥ 662 (closed, Mathlib-only hub statement) | PASS, 28 s, peak 3.93 GB; statement 663 fails | method michaelreaton (frame); Lean by Piraco01 with Claude |
| `pieces/Cut14.lean` | the cut: no 14-cover from Shape, Largest ≤ 49, Largest 50 and Largest 54; Largest ≤ 49 from its four area-49 pieces | PASS, 25 s, peak 3.32 GB; changed counts or areas fail | case split coolman-377 and michaelreaton; Lean by Piraco01 with Claude |
| `pieces/Largest48.lean`, `Largest48Full.lean` | `Floor662Stmt → Largest48Stmt`, and with Floor662 the area-48 piece itself (standard axioms only) | PASS, 829 s, peak 9.70 GB; against floor 661 it fails | first proof coolman-377; method michaelreaton; related lvndrpup; Lean by Piraco01 with Claude |
| `pieces/Shape.lean` | `ShapeStmt`: every all-zero rectangle has area ≤ 50 or exactly 54 (eleven board facts by a bit-mask search with a proved threshold test, split into 2,215 small kernel checks) | PASS, 754 s, peak 6.34 GB, standard axioms only; a false slice and a false arithmetic claim fail | statement from the case split (coolman-377 and michaelreaton); proof and Lean by Piraco01 with Claude |

The versions published here earlier remain in this repository's history (commits c889284 to bab8125). The
certificates, tools, checker (`../check_lean.py`), method notes (`../LEAN-METHOD.md`) and the statement files in this
folder stay public.
