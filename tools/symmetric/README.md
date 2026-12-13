# Symmetric covers: certified search (symv2 pipeline, 2026-12-12)

Authors and roles: the idea of searching only covers invariant under one affine map, on this problem, is
**motoki317**'s (#37904, kissat with orbit splits). The weighted bound is our use of the LP / charge-certificate idea of
**michaelreaton**. The pipeline below is by Piraco01 with Claude. Lean's LRAT checker (`Std.Tactic.BVDecide.LRAT`,
with its proof `check_sound`) is Lean FRO's; lrat-check.c is Marijn Heule's; CaDiCaL is Armin Biere's and others'.

Question: is there a cover of the zeros of the AG(2,q) non-incidence matrix by at most K all-zero rectangles that is
mapped onto itself by g (x,y) -> (ax+by+e, cx+dy+f)? Soundness of every step: [REDUCTIONS.md](REDUCTIONS.md).

| File | Role |
|---|---|
| symv2.cpp | builder: board, maximal rectangles, g-orbits, R1 dominance, normalizer case split, per-node dominance, exact weighted bound (integer weights = certificate), node tree, CNF leaves, greedy near misses |
| symcheck.cpp | independent exact checker (no shared code): NextClosure rectangles, orbits, R1, normalizer, classes, every node's allowed set / R3 / bound (`__int128` DP) / CNF byte for byte, tree completeness |
| symrun.py | orchestrator: symv2 -> greedy cover check -> symcheck -> CaDiCaL (LRAT) on open leaves -> lratrenum -> lrat-check AND leanchk; verdict.json with tool hashes |
| lratrenum.cpp | renumbers text LRAT so added clause ids are consecutive (Lean's checker needs it); untrusted: a bad renumbering can only fail |
| leanchk/ | Lean 4 (v4.36.0) program: DIMACS parser + `LRAT.loadLRATProof` + `LRAT.check` (proved sound in Lean) |
| pe_stack.py | sets the stack reserve of a Windows exe; used to make cadical_stack1g.exe (Lean's cadical with 1 GiB stack: fixes the LRAT stack overflow, rc 127) |
| checksym.py | independent cover check (all-zero, covers every zero, count, invariant under g) |
| check_run.py | re-checks a saved run (tar.gz) for anchors: symcheck + every open node's saved LRAT with both checkers + checksym |
| planted/known18d.py, mkuni.py | the 5 known cone-18 covers in field labels; a universe of orbits closed under the normalizer for planted tests |

Build: `g++ -O2 -march=native -std=c++17 -o symv2.exe symv2.cpp` (same for symcheck, lratrenum); `lake build` in leanchk.
Run: `python -I symrun.py OUTDIR q "a b c d e f" SPLIT CORESFILE [CASE_SECONDS]` with SPLIT `s:n,...` (n orbits of size s)
or `K=k` (any sizes, at most k rectangles in all). The cores file can be edited while it runs.

Checked: q = 3/4 controls (SAT and UNSAT, both modes), forced trees with 53 LRAT-closed leaves, tamper tests (dropped
kept orbit, missing case file, flipped kept flag, edited CNF literal, lowered weights, edited rhs, dropped child block,
changed branch zero, swapped children, relabelled leaf, unreachable node, missing proof: all refused), planted test at
q = 5 K = 18 (universe holding a known cone 18: SAT found at an open leaf; greedy alone did not find it).
