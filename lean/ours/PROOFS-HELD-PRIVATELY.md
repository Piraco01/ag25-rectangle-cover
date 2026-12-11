# Lean proofs: held privately for now

From 2026-12-11 our Lean proof files are kept in a private repository until the question of credit on the OpenGoat
hub is settled (the hub ledger credits one solver per task, and the OpenGoat team is checking how the person who
submits affects the credit shown). Piraco01 does not submit these proofs to the hub; a finished proof goes to the
author of the case for their submission.

| Proof | Result | Check | Authors and roles |
|---|---|---|---|
| `AG25_NoCover14_Largest48.lean` (with its parts `AG25_Frame.lean`, `area48-parts/S4cB.lean`, `S4all.lean`) | `no_cover14_largest48`: no 14-cover by maximal all-zero rectangles of area ≤ 48 (9 of the 15 largest-area branches); no floor from outside Lean | PASS, 698 s, peak 8.02 GB, standard axioms only; two tampered copies fail | first proof of the case: **coolman-377** (exact casework); method: **michaelreaton** (residual frame, L-meta-171528 Lean proof, profile LP and exact certificates); related: **lvndrpup** (L-meta-10024); adaptation, certificate and Lean: Piraco01 (lead) with Claude (Anthropic's AI model) |
| `affine-frame/AffineFrame_GeneralQ.lean` | `affine_frame`: the residual frame for every affine plane AG(2, q), every finite field | PASS, 27 s, peak 3.43 GB; three tampered copies fail | statement asked for by the hub task's owner; method: **michaelreaton**; related: **lvndrpup**; generalisation and Lean: Piraco01 (lead) with Claude |

The versions published here earlier remain in this repository's history (commits c889284 to bab8125). The
certificates, tools, checker (`../check_lean.py`), method notes (`../LEAN-METHOD.md`) and the statement files in this
folder stay public.
