# Lean method, best practices and dictionary (AG(2,5) rectangle cover)

How we turn a computer result (a certificate checked by our C++ checkers) into a Lean proof that the hub's judge
accepts. It builds on methods that already passed the judge, mainly michaelreaton's L-meta-171528 proof and toolkit
(PR #222332; generator `emit_capped.py` / `emit_tiered.py`, build `build_lean.py`) and the merged desk proofs
L-meta-10024 (lvndrpup) and L-meta-10027 (JusLarsen). Written by Piraco01 and Claude, 2026-12-10; please improve it by
pull request.

## 1. What the judge accepts (the target)

- One file that compiles on the pinned library: **Lean 4.36.0, Mathlib `fc4f59e577feb1a4956671bc04ac18aaaf8cd842`**
  (the `lean/` project of open-goat/pequalnp-proofs).
- It contains the theorem the task names, stating **exactly** the recorded statement, and changes no definition it uses.
- Axioms: only `propext`, `Classical.choice`, `Quot.sound`. So: no `sorry`, no own `axiom`, and **no
  `native_decide`** (it adds an axiom); use `decide +kernel`.
- Limits: 1800 s and 12 GB per check (3600 s for a split proof), and a size limit.
- **Memory is the binding limit, not time (found 2026-12-11).** Our file with the area-48 certificate checks in 261-314 s
  but peaks at **17.7 GB** of memory (measured: peak working set of `lean`), over the 12 GB limit. The kernel keeps
  everything it reduces inside one `decide +kernel` proof, so one big check is expensive in memory even when it is fast.
  This will get worse at higher levels (area 49 / 50 certificates have 10-100× more profiles), so every certificate
  check must be **split into many small theorems** (chunks of profiles), and big certificates into several files run
  as separate processes (michaelreaton's `build_lean.py` route; 3600 s allowed for a split proof). Measure peak memory
  on every check, not only time.

## 2. The workflow (one stage at a time)

1. **Statement first.** Write the exact statement with `sorry` (our `ours/AG25_cases_statements.lean`) and propose it.
   Every later stage must end in that statement, unchanged.
2. **Maths first, then Lean.** Each stage starts from a written derivation (for us `maths/frame14-maths-L-meta-10025.md`)
   with the exact constants, re-checked numerically (Python, exact rationals) before any Lean is written.
3. **Reuse an accepted proof as the template.** Copy the structure and tactic scripts of the closest accepted file and
   change constants; credit it in the header and in each adapted lemma's docstring.
4. **Small lemmas.** One fact per theorem; a long proof is split so a failure or timeout points to one lemma.
5. **Check after every stage** with `check_lean.py` (section 5). A stage is done only on `RESULT PASS`.
6. **Keep the previous stage.** Copy the passing file before adding the next stage (we keep it in the scratchpad and in
   git history), so a regression can be bisected.
7. **Record it.** Hash (sha16), lines, compile time, axioms in `lean/ATTRIBUTION.md` and `02-status.md`; push.
8. **One file at the end.** The judge takes one file: stages are sections of the same file, not imports.

## 3. Proven patterns (use these, in this form)

| Need | Pattern | Where it comes from / example |
|---|---|---|
| A finite fact about the matrix (counts, dot products) | a `Bool` checker over `List.finRange` with `List.sum`, proved `= true` by `decide +kernel`, plus a soundness lemma via `sum_finRange` | michaelreaton `geomCheck` / `geomCheck_sound`; ours `checkP`, `checkL`, `point_block`, `point_dot`, `line_dot` |
| Avoid slow kernel checks | do **not** `decide` statements with `Finset.sum` or real numbers; reduce to `List` sums over `ℕ`/`ℤ` first | same |
| An embedding with a known Gram matrix | a linear map into `EuclideanSpace ℝ (ι ⊕ Unit)` (centre blocks, add a weighted total), a closed formula `inner_embed…`, then `gram…` from the matrix facts | michaelreaton `embed`, `inner_embed`, `gram`; ours `embedP`, `embedL` |
| Frame upper bound | write `v = ∑ aᵢ vᵢ`, compute `‖v‖²` from the Gram matrix, then Cauchy–Schwarz `real_inner_mul_inner_self_le` | `frame_upper`; ours `frame_upperP`, `frame_upperL` |
| Rank / residual lower bound | `stdOrthonormalBasis` of the subspace, `starProjection`, `Submodule.starProjection_minimal` | `frame_lower`; ours `frame_lowerP`, `frame_lowerL` |
| A cover has rank ≤ K | span of the rectangles' indicator vectors, `finrank_span_le_card` | `row_error_bound`; ours `point_bound`, `line_bound` |
| Best scalar fit | pick λ = c/d explicitly and use the generic identity `fit_eq` (n − 2(c/d)c + (c/d)²d = n − c²/d) instead of `field_simp` on a large goal | ours `fit_eq` |
| A score in closed form | define the closed rational form, prove `_eq` linking it to `n − c²/d`, and a monotonicity lemma | ours `scoreP_eq`, `scoreP_anti`, `gRow_eq` |
| Exact score tests on integers | `decide` an integer inequality (`scoreOK e q u`) and prove it sound once (`scoreOK_sound`) | michaelreaton `scoreOK`, `coarse_check` |
| Large certificate data | store as a balanced `if`-tree over codes (`chargeCode`), check leaves with `decide +kernel` | michaelreaton `chargeCode`, `checkBranch` |
| Proofs too big for one check | split leaves round-robin into modules compiled as separate processes, then one final module | michaelreaton `build_lean.py` |

## 4. Rules that prevent the errors we hit

- **`simp only [...]` with named lemmas** on anything built from `Finset.filter`, casts or our matrix; a bare `simp`
  there unfolded too far and timed out (`whnf` timeouts on 2026-12-10). Bare `simp` is fine on small closed goals.
- **Mark real-valued definitions `noncomputable`** (`noncomputable def`), or the file fails to compile.
- **Casts:** state ℕ facts, then move to ℝ with `exact_mod_cast` / `push_cast` / `Nat.cast_sum`, `Nat.cast_mul`.
- **Heartbeats per theorem:** `set_option maxHeartbeats N in` on the one theorem that needs it, never globally; a
  theorem that needs more than 4,000,000 should be split.
- **Zero warnings:** the linters (unused `simp` arguments, `<;>` that could be `;`) are fixed, so a new warning is
  always visible.
- **`decide +kernel`, never `native_decide`.**
- **Memory budget per theorem:** keep each kernel check well under 12 GB (target ≤ 6 GB, to leave room for the rest
  of the file); split a `List.all` check into chunks (`(l.drop i).take n`) with one theorem per chunk and a short lemma
  that the chunks cover the list.
- **Split a sum with an explicit equation** (`have h := Finset.add_sum_erase univ f (mem_univ x)`) and finish with
  `linarith`; rewriting with `rw [← Finset.add_sum_erase _ _ _]` (function left open) and `nlinarith` on large goals
  timed out (stage 3).
- **Generated data:** emit certificate sections from the certificate file with a script (`lean/emit_cert.py`), check the counts
  against the C++ checker with `#eval`, and test tampered copies evaluate to `false`, before any `decide +kernel`.
- **Nested namespaces:** `check_lean.py` follows `namespace X` / `end X`, so `#print axioms` gets full names.
- **`push_neg` is deprecated** at this pin: use `Nat.lt_of_not_le` / `not_le.mp` (or `push Not`).
- **Finite tests with a parameter** (`capOKP xmax emax`): one `Bool` function over `List.range`, a soundness theorem
  for all parameters, and one `decide +kernel` per instance (`capOKP_48`).
- **Docstrings** on every definition and main theorem say what it is in maths terms and point to the maths note.

## 5. Checking: `check_lean.py`

```
python -I lean/check_lean.py lean/ours/FILE.lean        # from the bundle; uses D:/pnp/pequalnp-proofs/lean
```

It prints sha16, lines, theorems; any `sorry`, `native_decide` or own `axiom` (static scan); compiles a copy with
`#print axioms` for every top-level theorem; lists errors and warnings with line numbers, the wall time, and every axiom
outside the permitted three; and ends `RESULT PASS` or `FAIL` (exit code 0 / 1). Tested: our frame file passes
(45 theorems, 35 s); a file with `sorry` and `native_decide` fails with both named.

## 6. Dictionary (our Lean names, the maths, the certificate)

| Lean | Meaning | Maths note / certificate field |
|---|---|---|
| `M`, `zero i j` | the 25 × 30 matrix (bit j of row i = point i on line j); a zero = point not on line | statements file |
| `LIx`, `lj` | lines as (direction, index), line `5d + c` | 6 directions of 5 lines |
| `zz p l` | 1 if point p is not on line l (a zero), else 0 | |
| `checkP`, `checkL` | kernel-checked matrix facts | 4 zeros per point per direction; dots 24/19 (points), 20/15/16 (lines) |
| `embedP`, `flagP`, `gramP` | point rows, centred per direction + total √(1/2880); Gram = 5I | frame note §1 |
| `embedL`, `flagL`, `gramL` | line columns, centred + total √(1/2400); Gram = 5I − [same direction] + 1/6 | frame note §1 |
| `frame_lowerP`, `frame_lowerL` | rank ≤ 14 leaves squared residual ≥ 55 per side | "need 55" |
| `mult`, `GoodCover` | how many rectangles cover a cell; rectangles all-zero and covering | cover |
| `ex` | cell excess: multiplicity − 1 on zeros (0 elsewhere) | "excess" |
| `EP p`, `qP p`, `SP p` | point excess E, Σ excess², Σ over directions of (excess per direction)² | e, q, class sums s_d |
| `FL l`, `qL l` | line excess F, Σ excess² | e, q (column) |
| `scoreP E q S`, `dP` | point score (14400q − 2880S − 120E²)/(14400 + 1200E + 2880q − 576S + E²) | class-aware point bound |
| `gRow_eq` | `scoreP E q (E²/6)` = (2880q − 120E²)/(2880 + 240E + 576q − 19E²) | g_row, frame note §2 |
| `scoreL F q`, `dL` | (12000q − 600F²)/(12000 + 1200F + 2880q − 114F²) | g_col, frame note §2 |
| `scoreP_anti` | a lower bound on S gives an upper bound on the point score | MINSS in the certificate |
| `point_bound`, `point_bound_row`, `line_bound` | 55 ≤ Σ scores, per side, for any 14-cover | the two frame rows of the certificate LP |
| `scoreP_mono_q`, `scoreL_mono_q` | scores grow with q | |
| `rowLin`, `colLin` | g(e, e²) ≤ (1380/1397) e, ≤ (950/1061) e | frame note §3 |
| `excess_total` | Σ areas = 600 + Σ point excess (= Σ line excess, `sum_FL_eq`) | X = area − 600 |
| `capOKP`, `capOKL`, `point_cap`, `line_cap`, `caps48` | excess caps from the linear route | `emax` (21 / 14 for cap 48), verify14 "excess cap valid" |
| michaelreaton: `embed`, `gram`, `frame_lower`, `score`, `scoreOK`, `row_error_bound`, `chargeCode`, `checkBranch` | the same steps on the 25 × 25 board, K = 13, need 40 | L-meta-171528 |

## 7. Plan for the area-48 proof (P1), with status

| Stage | Content | Status |
|---|---|---|
| 1 | frame lemmas on the 25 × 30 board (both sides, ≥ 55) | **done** (`AG25_Frame.lean`) |
| 2 | cover → scores per point and line; class-aware point bound; g_row, g_col | **done** (same file) |
| 3 | monotonicity in q, linear bounds, total area = 600 + excess, excess caps (21 / 14 for area 48) | **done** (same file) |
| 4a | the area-48 certificate as data (15 shapes, λ, pays, 292 charges as a balanced decision tree, bases as exact fractions) and Lean functions that redo chk14 / verify14 in integers; counts match chk14 exactly (924 / 1,166 profiles, 35,646 / 18,544 patterns); tampered copies (base −1e-7, one charge +0.05) evaluate to `false`; all checks `= true` by `decide +kernel` (about 5 min). Point scores use S ≥ max(q, E²/6): only 352 point patterns need more than E²/6 and all have ≤ 6 cells, where the packing minimum equals q | **done** (`AG25_Frame.lean`, `lean/emit_cert.py`) |
| 4b | the point bound used: S ≥ q (`SP_ge_q`, square of a sum ≥ sum of squares) and S ≥ E²/6, so the score at S = max(q, E²/6) bounds the real one (`point_score_max`, `point_bound_max`); the kernel's integer pairs are the real scores (`Cert48.score_point`, `score_line`) and a passed integer test is the real (P) (`ineq_of_int`) | **done** |
| 4c | heavy cells (next): the rectangles through a cell all contain its point and its line, so their tag is part of the point's profile and their heights fit the line (≤ 20 + 14) | |
| 4d | completeness and the sum: each point's / line's real profile is in the enumerated list (shapes of maximal rectangles of area 39..48, deficit budget 9), then Σ(P) + (S) + (F) with `point_bound` / `line_bound` gives a contradiction | |
| 5 | the area window: our Lean frame gives total excess ≥ 62 by itself (`line_bound` + `colLin`: (950/1061) X ≥ 55), and the area-48 case closes at xmin 62 (certificates/whole_case/cap48_k14_x62.json, 53.38 < 55, VALID; also passes with S ≥ max(q, E²/6) in Lean `#eval`, counts 1,167 / 1,505 = chk14). Next: swap Cert48 to this certificate and prove X ≥ 62 in Lean | certificate **done**; Lean next |
| 6 | the final theorem in the exact proposed form (`no_cover14_largest48`), checked against the judge's limits | open |
