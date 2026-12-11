# Source parts of the area-48 proof (Piraco01 and Claude, 2026-12-11)

The proof itself is the single file `../AG25_NoCover14_Largest48.lean` (sha16 91af6c6242ded4d2, 3,584 lines, 285
theorems). It is these three parts joined in order, with the two internal `import` lines removed:

| part | sha16 | what |
|---|---|---|
| `../AG25_Frame.lean` | 645e7b6945df093c | stages 1-4b: residual frame, scores, excess caps, the certificate at total area ≥ 662 as data with its 16 kernel chunks, the point bound and the link to the real scores |
| `S4cB.lean` | f93a3f938a54c0fd | board facts by bit masks: common zero lines of 1-4 points, common zero points of 1-4 lines; 110 small kernel checks (alone: 225 s, 4.20 GB) |
| `S4all.lean` | 9163f965c6e43017 | stages 4c-6: the board facts for any set; `classify` (every maximal rectangle of area 38-48 has a certificate shape); `mem_profiles`, `mem_subs`, `bestTags_ge`, `mem_pats`; `vertex_ineq` (inequality (P) at one point or line); `no_cover_core` (the sum); `excess_ge_62` (stage 5: X ≥ 62 from the frame, so no outside floor); `no_cover48_frame`; stage 6 `no_cover14_largest48` in the hub's exact form |

For development the parts compile separately: `S4cB.lean` starts with `import FrameBase` (AG25_Frame.lean compiled
as FrameBase, its 16 chunk theorems may be stubbed) and `S4all.lean` with `import S4cB`. Run from the hub's `lean/`
directory with `LEAN_PATH` extended by the folder holding those `.olean` files:
`lake env lean --root=<dir> -o <dir>/S4cB.olean <dir>/S4cB.lean`.

## Checks of the single file (2026-12-11)

- `check_lean.py`: **PASS**, 698 s, peak 8.02 GB (judge limits 1,800 s and 12 GB), 0 errors, 0 warnings, no `sorry`,
  no `native_decide`, only the three standard axioms (propext, Classical.choice, Quot.sound) in all 285 theorems.
- The definitions the statement uses (matrix, rectangles, cover, maximality, area) are copied verbatim from
  `../AG25_cases_statements.lean`; the theorem statement is identical to the proposed one.
- No `axiom`, `opaque`, `unsafe`, `extern`, `implemented_by` or custom syntax; options only raise
  `maxHeartbeats`, `maxRecDepth` and `synthInstance` limits.
- Tamper tests (each one changed line; both files must fail, and both did):
  - one certificate base lowered (`bn1` −166411027 → −166411397, i.e. 10 below on the line side): 7 errors, the
    line-side profile chunks `chunk1_0` … `chunk1_6` fail;
  - one board-mask bit flipped (first entry of `LZ`, 32472030 → 32472031): 5 errors, `LZ_ok` and the board facts
    built on it (`lns1`, `lns2`, `lns3_0`, `lns4_0`) fail.

## Authors block (2026-12-11)

An `Authors and roles` comment block was added after the imports of every file here and of the single file (rule:
`../../LEAN-METHOD.md` §0). It is a comment only: removing it gives back the checked files byte for byte (checked by
script), so the PASS above holds for the code; the full 698 s check was not re-run on the new hashes.
