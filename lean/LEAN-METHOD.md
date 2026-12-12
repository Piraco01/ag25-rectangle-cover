# Lean method, best practices and dictionary (AG(2,5) rectangle cover)

How we turn a computer result (a certificate checked by our C++ checkers) into a Lean proof that the hub's judge
accepts. It builds on methods that already passed the judge, mainly michaelreaton's L-meta-171528 proof and toolkit
(PR #222332; generator `emit_capped.py` / `emit_tiered.py`, build `build_lean.py`) and the merged desk proofs
L-meta-10024 (lvndrpup) and L-meta-10027 (JusLarsen). Written by Piraco01 and Claude, 2026-12-10; please improve it by
pull request.

> **Note (2026-12-11):** the proof files this document refers to (`ours/AG25_Frame.lean`, the area-48 file and its
> parts, the general-q frame) are held privately for now; see `ours/PROOFS-HELD-PRIVATELY.md`.

## 0. MUST: every proof file names its authors by role

Piraco01, 2026-12-11: "add the authors to the proof accordingly to their role. Also add this as a must on all proofs."
Every Lean proof file we write (and every part file of one) starts, right after its imports, with a module doc block
`/-! ## Authors and roles ... -/` that names each contributor with what they did:

- **Problem**: the hub row or task, and where its statement comes from.
- **First proof** of the case, if someone closed it before us (computational or by hand), with how.
- **Method**: whose ideas, tools or Lean proofs ours is built on or adapted from (with PR / row numbers).
- **Related earlier results** the proof extends.
- **Adaptation and formalisation**: Piraco01 (lead: direction, decisions, review) with Claude (Anthropic's AI model),
  and what exactly that part was.
- A last line asking for corrections in discussion #222671.

The block is a comment only: after adding or changing it, check that removing it gives the checked file back, or
re-run `check_lean.py`; then update the file's sha16 everywhere it is quoted (ATTRIBUTION.md, READMEs). Files we
copy from others (desk/, open_pr/) stay unchanged: their credit goes in ATTRIBUTION.md. Credit never goes only to the
hand-in: what someone else established first is named first.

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
  **Fixed for area 48:** the 662 certificate in 8 + 8 chunks → whole file 825 s, peak 9.55 GB, PASS (2026-12-11);
  with 11 narrow imports (michaelreaton's 9 + `Tactic.IntervalCases` + `Tactic.FieldSimp`): 515 s, 7.87 GB.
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
| 4c | heavy cells (next): the rectangles through a cell all contain its point and its line, so their tag is part of the point's profile and their heights fit the line (≤ 20 + 14) | **done** (`area48-parts/S4cB.lean`: board facts by bit masks; `S4all.lean`) |
| 4d | completeness and the sum: each point's / line's real profile is in the enumerated list (shapes of maximal rectangles of area 39..48, deficit budget 9), then Σ(P) + (S) + (F) with `point_bound` / `line_bound` gives a contradiction | **done** (`S4all.lean`: `classify`, `mem_profiles`, `vertex_ineq`, `no_cover_core`) |
| 5 | the area window: our Lean frame gives total excess ≥ 62 by itself (`line_bound` + `colLin`: (950/1061) X ≥ 55), and the area-48 case closes at xmin 62 (certificates/whole_case/cap48_k14_x62.json, 53.38 < 55, VALID; also passes with S ≥ max(q, E²/6) in Lean `#eval`, counts 1,167 / 1,505 = chk14). Cert48 swapped to this certificate (2026-12-11; whole file PASS, 825 s, 9.55 GB). X ≥ 62 proved (`excess_ge_62`) | **done** |
| 6 | the final theorem in the exact proposed form (`no_cover14_largest48`), checked against the judge's limits | **done** (`AG25_NoCover14_Largest48.lean`: PASS, 698 s, 8.02 GB; tamper tests fail as they should) |

### 7a. Lessons for stages 4c, 4d and 6 from michaelreaton's proofs (read 2026-12-11; DO NOT start 4c/4d without these)

Source: michaelreaton's L-meta-171528 proof (`lean/open_pr/L_meta_171528.lean`, submitted to the hub) and their repo
michaelreaton/affine-plane-rectangle-covers (whole capped 25 × 25 case in Lean, a = 0..13; files `METHOD.md`,
`toolkit/`, `lean/AG25_Capped*.lean`, `lean/AG25_Tier*.lean`, `lean/AG25_CappedAll.lean`). Their repo has **no
licence**: we adapt the hub-submitted 171528 proof (credited in ATTRIBUTION.md) and learn from the rest; copying their
newer scripts needs michaelreaton's OK (that question is held by Piraco01).

**Template theorems: adapt, don't invent.** The end game of `L_meta_171528.lean` (lines about 1212-1669) is exactly our
4c, 4d and 6:

| Our stage | Their theorem(s) | Role |
|---|---|---|
| 4c heavy cells | `cellSig`, `cellSig_len`, `entryCredit`, `signedCharge`, `cancel_credits` | each cell's charge, by the signature (sorted shapes) of the rectangles covering it, appears once in its row and once in its column with opposite signs, so the total over both sides is 0 |
| 4d completeness | `localSig`, `local_widths` (`widths side (localSig sh P i) = 20 + exSum …`), `sig_lemmas`, `sig_sum`, `sig_sub`, `ordered_perm`, `ordered_pairwise`, `sum_positiveCells` | the real profile of a point (line) is the multiset of shapes through it, its widths sum to zeros + excess, so it is in the enumerated list |
| 4d per-vertex inequality | `local_bound` (side, sh, B, P, Q, width hyps, excess caps `he`/`he'`) | for every real vertex: score + payments − charges ≤ base, from the kernel-checked profile test |
| 4d the sum | `total_vertex_payments`, `cancel_credits`, then `normalized_impossible` | sum `local_bound` over all vertices, payments regroup per rectangle (slot test (S)), charges cancel, the final budget (F) contradicts the frame |
| shape lemma | `size_limits` (common zeros of 1, 2, 3 points bound the line count: 20, 16, 13 there), `classify`, `classify_check`, `anchor_cost_check` | which shapes a rectangle of the case can have, from small kernel-checked counts, **without maximality** |
| 6 final statement | `raw_impossible`, `pullback_card`, `valid_of_cover`, `dual_cover`, the last theorem | from the hub's Finset statement to the normalised one |

**Differences to handle on our board.**
- Their board is square and self-dual (25 points × 25 lines): they prove one side and get the other with `dual B` and the
  swap lemmas (`mult_swap`, `excess_swap`, `cellSig_swap`). Ours is 25 × 30 and not self-dual: **every side lemma
  needs its own point and line version** (zeros 24 vs 20, caps 21 vs 14, different scores).
- Their heavy cells are the cells covered ≥ 3 times (charges on r ≥ 2); check exactly which cells our certificate charges
  and that `chargeOf` / the tags match the Lean signature definition before writing `cancel_credits`.
- Their frame is 40 per side (combined 80); ours is 55 per side, and our certificate weights the two sides (λ₀, λ₁).

**Memory and size (the same wall we hit).**
- Split kernel checks into many small leaves: their emitter splits along a **prefix tree of shape profiles** (`--leaf`
  fraction; their a = 6 file has 1,594 theorems). Our `emit_cert.py` v2 chunks by list position; a prefix-tree split keeps
  related profiles together and may be cheaper.
- For big certificates: split the file into a **Defs module, K leaf modules (round-robin leaves) and a Main module**,
  each compiled as a separate process (`toolkit/build_lean.py`); their largest modules peak at about 11 GB.
  **`lean -j` does not parallelise kernel checks; separate processes do.** So `Elab.async false` is unlikely to matter.
- Their a = 5 single file: about 400 s, 5.3 GB; a = 3: 40 s, 4.2 GB; full a = 0..13 build: about 30 min on 28 jobs.
- **Tiered checks for large profile counts** (needed for our areas 49 / 50): store charges per signature length;
  `lowAt r` = least charge of length r + 1 bounds every profile's charges from below; `worstAt e` is checked once per e;
  a profile passing `worstAt e ≤ base + payments` needs no partition enumeration; otherwise a partition-free bound
  (least charge per unit excess, q ≤ e²); only the few profiles failing both get the full check. The kernel's profile
  enumeration is also pruned by the anchor and cost budgets (at a = 13: 1.5·10¹¹ → 4.6·10⁵).

**Practices worth copying.**
- The Lean proof is emitted from an accepted file used as a **template**; every textual substitution asserts its
  occurrence count; re-emitting from the committed certificate gives a byte-identical file.
- Each count a has its own file with the **same statement up to the count**; the build asserts this, and the combined
  theorem uses `interval_cases` on the count (`AG25.CappedAll`). For us: one theorem per (largest area, a), combined.
- Every certificate re-checked by a second, independent exact checker (`slowverify.py` = the original pure-Python
  checker), besides the Lean kernel.
- Provenance written down: which generator version made each certificate, and which LP row layout bug the old ones had.
- A small, simple stage first (a = 0, 1 by area budget alone; a = 2 by an infeasible LP with an elastic certificate).

### 7a+. Lessons from a large kernel-checked certificate proof (Google Research, read 2026-12-12)

Source: A. Javanmard, V. Mirrokni, D. P. Woodruff, symmetric q-stability conjecture on [1/2, 9], arXiv 2612.11578, repo
google-research/symmetric-q-stability-lean (Apache-2.0; README and REVIEW_GUIDE.md read, no file copied or run).
No `sorry`, no `native_decide`, only propext / Classical.choice / Quot.sound. What we take from it:

- **One pattern per certificate family:** a computable checker `def check … : Bool` written by hand, one soundness
  theorem (check accepts ⇒ the statement), generated data modules whose acceptance is proved by `decide +kernel` or
  `rfl`, and thin bridge modules that apply the soundness theorem. This is michaelreaton's tier style made uniform; for
  4c/4d prefer one reflective checker + soundness over thousands of separate `by decide` facts (Largest48Full has 2,467).
- **A gate on the elaborated environment**, not only a text scan: walk the dependency cone of the final theorem and
  fail on sorryAx, Lean.ofReduceBool / ofReduceNat / trustCompiler, any axiom but the three, and project constants with
  implemented_by, extern or unsafe. Our check_lean.py does the text scan and #print axioms; a gate command like theirs
  would also catch an `implemented_by` slipped into a helper. Worth adding before 4c/4d.
- **Specs apart:** only two spec files need human reading; everything else is checked. Our Statements.lean plays that role.
- **The scale warning:** their certificate tree is 656,221 files (about 170 GiB), 20.6 h of rebuild runs, up to 103 GiB
  per module, and the single final term needs over 220 GiB, so it was never elaborated in one process. Keep our
  certificates compact (charge certificates, profile classes), never node-by-node trees in Lean.

### 7b. Lessons from their generators, emitters and dead ends (read in full 2026-12-11)

Read: `toolkit/` (core, rescert, certgen, certfast, emit_capped, emit_tiered, build_lean, slowverify), `uncapped/`
(README, certu, peel, cpsat13), `scripts/` (sa.c, brank.py), certificates a6 / a13, the Lean files' structure.
Nothing of theirs was run.

**Design the certificate semantics for the Lean proof, not the other way round (most important for 4c/4d).**
- Their per-profile test is: for every partition of the excess e into cell excesses r (Σ r = e, score at q = Σ r²),
  `score ≤ base + Σ payments + Σ minCharge(p, r)`, where `minCharge p r` is the **least charge over all sub-multisets
  of the profile of size r + 1** (the shapes that could cover a cell r + 1 times). In the proof, a real cell's charge is
  the charge of its actual signature, which is one of those sub-multisets, so it is ≥ minCharge: the real vertex
  inequality follows with no need to know which pattern occurs. **Checked 2026-12-11: our Cert48 already has this form.**
  `bestTags` takes, per heavy weight w = m − 1, the worst signed charge over all sub-multisets of the profile with m ≥ 3
  that fit one opposite line, and `pats` enumerates the partitions of the excess into those weights (verify14's Python
  path does the same). So the real vertex inequality follows from the kernel check as in their proof; no switch needed.
- Charges only on cells covered ≥ 3 times (r ≥ 2; minCharge = 0 for r ≤ 1); ours too (m ≥ 3). The Lean definition of a
  cell's signature (sorted shape counts of the rectangles covering it) must match `key` / `chargeOf` exactly.
- **Profiles enumerated structurally in Lean** (`enumProfile side m lo cap`: sorted shape lists with width ≤ cap), not
  as an opaque list; the split lemma `checkFrom_split` shows a prefix's check follows from its children's. So
  completeness (every real profile is checked) comes from the shape of the enumeration, by induction. Our
  `profiles s` is already a structured fold; prove completeness against it, or rebuild it as `enumProfile`.
- Budgets in the profile test: anchors (count of largest-area shapes) and a deficit cost, both bounded per profile,
  prune the enumeration hard (a = 13: 1.5·10¹¹ → 4.6·10⁵ lists).

**Memory: three more levers.**
- **Narrow imports**: their files import nine Mathlib modules (inner products, projection, trace, sqrt, linarith,
  positivity, fin_cases, norm_num, ring), not `import Mathlib`. Our base file alone uses 3.7 GB with `import Mathlib`;
  narrowing the imports should cut that baseline. Try it first: it is free.
- **Adaptive leaves**: the split is by estimated work (a work tree over prefixes: profiles × partitions), each leaf at
  most a fraction `--leaf` (0.01-0.05) of the side's total, so leaves have similar cost. Ours split by list position.
- Charges stored per signature length as binary search trees (`CT`), so the proof can use the length of a charged
  signature (needed for the tier bound) and lookups stay cheap.

**Generation and checking.**
- Generator semantics mirror the Lean definitions line by line (stated at the top of `certgen.py`); `check_score_formula`
  asserts the integer score equals the real formula for all e < 60 before anything else.
- Scale 1000 (we use 10⁶); after rounding, bases and budgets are recomputed exactly from the rounded numbers (as our
  cert14 does).
- Fast generator: one warm-started HiGHS model with appended rows and columns; minCharge from charged signatures plus a
  vectorised count of uncharged admissible sub-multisets (no enumeration); partitions as a fixed matrix; up to TOPK
  violated columns per profile per round. Every certificate is also re-checked by the slow original checker.
- Infeasible LP → elastic LP (penalised slack on the count rows) still gives a valid certificate (their a = 2).
- Dense profile × signature caches blow up (hundreds of GB at a = 10); keep them as sparse hit lists (density ~0.2%).

**Dead ends they measured (don't repeat).**
- Sharper per-vertex bound with block excesses (Q ≥ balanced split): valid, LP barely moves (83.078 → 82.980).
- Peeling the big rectangle (rank ≤ 12 on S − B, Ky Fan threshold): the LP gets worse (109.97 / 101.78).
- CP-SAT on the uncapped 13 case: no answer in 35 min on 48 workers. Annealing: best 13 / 14 / 15-sets leave 33 / 20 /
  11 zeros bare (25 × 25, five directions).
- The profile LP does not close their uncapped case above a = 2: "a stronger lower bound than the residual-frame
  profile LP" is needed there. Expect the same wall for our areas 50 and 54.

**What this changes in our plan.**
1. Our certificate already has their form (see above), so 4c / 4d can follow their proof almost line by line.
2. Try narrow imports and work-based leaves on the 662 file; keep measuring peak memory.
3. For areas 49 / 50 in Lean: tiers (7a) + Defs / leaf / Main modules as separate processes.


### 7c. The 4c / 4d derivation (written 2026-12-11, before any Lean)

Given: 14 maximal all-zero rectangles `(R k, C k)` covering the zeros, each of area ≤ 48, total area ≥ 662 (stage 5).

**Shapes (4c, part 1).** Each area is ≥ 662 − 13·48 = 38. Board facts (checked by computer, to be kernel-checked on
sorted tuples): one point has 24 zero lines, two have 19, three have 14 or 15, four have 9, 11 or 12; one line has 20
zero points, two have 15 or 16, three 10, 12 or 13, four 5, 8, 9, 10 or 11. So with area 38 to 48 the shape (h, w) is
one of 19 candidates, and three of them are not certificate shapes: 3 × 13 and 4 × 10 are never maximal (a maximal
rectangle with 3 points has all 14 or 15 common lines, with 4 points 9, 11 or 12), and 12 × 4 does not exist (4 lines
leave ≤ 11 points). So every rectangle has a shape index `sh k : Fin 16` with `shapes[sh k] = (|R k|, |C k|)`.
No new certificate is needed; the hub statement already assumes maximality.

**Cells (4c, part 2).** Point profile: `cfgP p i = #{k : p ∈ R k, sh k = i}`; line profile `cfgL l` likewise; cell
vector `t p l i = #{k : p ∈ R k, l ∈ C k, sh k = i}` (its sum is the multiplicity m). Cell charge
`h p l = if 3 ≤ m then chargeOf (key (t p l)) else 0`. Cancellation is `Σ_p Σ_l h = Σ_l Σ_p h` (Finset.sum_comm).

**One point (4d).** (i) `(cfgP p, E_p) ∈ profiles 0`: widths sum to 24 + E_p, E_p ≤ 21 (caps48), cost sum ≤ 10,
count ≤ 14 (lemma `mem_profiles`, induction over the fold). (ii) The heavy pattern (weights m − 1 of the cells with
m ≥ 3, sorted descending) is in `pats avail E E 13`: each weight ≤ 13 has a fitting tag (the cell vector: it is in
`subs cfg`, m ≥ 3, m − 1 ≤ E, its line-side width ≤ 20 + F_l ≤ 34), sum ≤ E, length ≤ 13. (iii) `ones = E − Σ pt`
is the number of cells with excess 1, so `length + ones ≤ 24` and `q = ones + Σ w² = qP`. (iv) `bestTags` gives, per
weight, a value ≥ the tag of every fitting sub-multiset, so `U ≥ Σ_l h p l`. (v) `checkProfile` and `ineq_of_int`:
`λ0 · score_p ≤ bn0/bd0 + P_p − Σ_l h p l`. Lines the same with `−h`: `λ1 · score_l ≤ bn1/bd1 + P_l + Σ_p h p l`.

**The sum (4d).** Add all 55 inequalities; the charges cancel; `Σ_p P_p + Σ_l P_l = Σ_k (pay0 h_k + pay1 w_k)
≤ 14 slot` by (S); so `λ0 Σ score_p + λ1 Σ score_l ≤ 25 bn0/bd0 + 30 bn1/bd1 + 14 slot < 55 (λ0 + λ1)` by (F),
against `55 ≤ Σ score_p` (point_bound_max) and `55 ≤ Σ score_l` (line_bound), with λ ≥ 0. Contradiction.

**Lean pieces, in order:** L1 board facts (kernel, sorted tuples, bit masks) · L2 classify · L3 `mem_profiles` ·
L4 `subs` membership and the `bestTags` bound · L5 `pats` membership · L6 one point / one line · L7 the sum ·
L8 stage 5 (total area ≥ 662) and stage 6 (the hub statement). Work file: the proof file with the 16 chunk
theorems as `sorry`, compiled once to an .olean; new parts in a second file that imports it.
