# Stages 4c to 6, work in progress (Piraco01 and Claude) — ON HOLD (2026-12-11)

WIP (Piraco01). Plan and derivation: `../../LEAN-METHOD.md` §7c.

**`AG25_P1_full.lean`** (sha16 091253fd4e84751e, 3,584 lines, 285 theorems): one self-contained file, the frame file
`../AG25_Frame.lean` followed by `S4cB.lean` and `S4all.lean`. It proves the hub's statement
`no_cover14_largest48` (definitions copied verbatim from `../AG25_cases_statements.lean`).
`check_lean.py` on 2026-12-11: **PASS**, 698 s, peak 8.02 GB, 0 errors, 0 warnings, no `sorry`, no `native_decide`,
only the three standard axioms in all 285 theorems.

**Not done yet (on hold):** tamper tests (lower one certificate base; flip one board-mask bit; each must fail), a
second review of the new parts, then moving it out of wip/, updating ATTRIBUTION, status, paper and index, and any
hub proposal (needs Piraco01's yes).

| file | what |
|---|---|
| `S4cB.lean` | board facts by bit masks: common zero lines of 1-4 points, common zero points of 1-4 lines; 110 small kernel checks (alone: 225 s, 4.20 GB) |
| `S4all.lean` | the same facts for any set; `classify` (every maximal rectangle of area 38-48 has a certificate shape); `mem_profiles`, `mem_subs`, `bestTags_ge`, `mem_pats`; `vertex_ineq` (inequality (P) at one point or line); `no_cover_core` (the sum); `excess_ge_62` (stage 5); `no_cover48_frame`; stage 6 `no_cover14_largest48` |
