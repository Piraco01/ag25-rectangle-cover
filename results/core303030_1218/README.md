# Small cell cores for code 303030 (the 18 normal-form roots of 11ebbf1c29b3), 2026-12-18

**Question** (TheLarkInn, thread 12-18 06:47): is there a compact structural contradiction for (0,0,0,3,3,3,3)? For each
of the 18 roots (slot 3 fixed to a normal-form mask, lizthegrey's cnf7.py orb6 encoding, root type 5), what is the
smallest set of zero cells that the twelve rectangles cannot cover?

**Answer.**
- **The five roots with large slot-3 masks die from 4 to 7 cells** (irreducible, LRAT-checked). These are 1b6d, 124d,
  126d, 136d and 5b6d.
- **Those roots no longer matter**, though. TheLarkInn's accepted sevenLeaders (hub ed5eb4dabdb9) leaves only 0005,
  000d, 002d, 004d, 0065, 006d and 014d, which are 5, 13, 45, 77, 101, 109 and 333 in decimal.
- **The seven that matter have no small core visible.**
  - Their LRAT proofs use 290 to 296 of the 330 cover clauses, including whole rows (22 cells) and whole columns
    (12 cells).
  - On 014d, the easiest of the seven (660 s full solve), removing one cell (96 tried) or a whole row or column (all 43)
    never gave SAT within the caps (120 s and 300 s). Two column removals stayed UNSAT (columns 25 and 27, two of the
    three line columns).
  - So their contradiction is spread over the board. This is evidence for a counting or global argument rather than a
    local one, but it is not a proof that no small core exists.

| root | mask | still needed | full solve (s) | cells used by the LRAT proof | max per row | max per column | irreducible core |
|---|---|---|---|---|---|---|---|
| 0005 | 5 | yes | 3,689 | 296 | 22 | 12 | - |
| 000d | 13 | yes | 4,250 | 291 | 22 | 12 | - |
| 002d | 45 | yes | 6,206 | 290 | 22 | 12 | - |
| 004d | 77 | yes | 4,001 | 294 | 22 | 12 | - |
| 0065 | 101 | yes | 3,340 | 290 | 22 | 12 | - |
| 006d | 109 | yes | 2,930 | 295 | 22 | 12 | - |
| 014d | 333 | yes | 660 | 295 | 22 | 12 | - |
| 016d | 365 | no | 254 | 300 | 22 | 12 | - |
| 024d | 589 | no | 15 | 304 | 22 | 12 | - |
| 026d | 621 | no | 18 | 306 | 22 | 12 | - |
| 032d | 813 | no | 10 | 300 | 22 | 12 | - |
| 036d | 877 | no | 7 | 305 | 22 | 12 | - |
| 0b6d | 2925 | no | 2 | 260 | 22 | 12 | - |
| 124d | 4685 | no | 0.5 | 6 | 2 | 2 | 4 |
| 126d | 4717 | no | 0.4 | 6 | 2 | 2 | 4 |
| 136d | 4973 | no | 0.5 | 6 | 2 | 2 | 4 |
| 1b6d | 7021 | no | 0.4 | 5 | 1 | 2 | 4 |
| 5b6d | 23405 | no | 0.4 | 13 | 5 | 2 | 7 |

"Cells used by the LRAT proof" is an upper bound for one proof, not a minimum. "Irreducible core" means removing any
single cell gives SAT (deletion-minimal), which is not necessarily minimum cardinality. Cells are (p, t): point
p = x + 3y (0..14), line t as in cnf7's B (0..24 transversals, 25..27 the three lines).

## Files

- `cores/core_ROOT.txt`: coremap output (cells used by each 12-16 LRAT proof; those proofs are LRAT_VERIFIED, hashes in
  results/cert12/lizenc/t01_results_raw.csv).
- `minimal/min_ROOT.txt`: the irreducible cores, each re-solved with LRAT and accepted by lrat-check;
  `steps_ROOT.txt` is the deletion log.
- `blk_014d.csv` and `blk_5b6d.csv`: row and column removals (blockdrop). `need_5b6d.csv` holds all 330 single-cell
  removals of 5b6d; `need_014d_partial_stopped.csv` holds the 96 of 014d done before I stopped that run (all TIMEOUT).
- `table.csv`: the table above. `stageA_run.log`: the extraction run.

## Tools and checks

- **Tools:** tools/three_lines/lratcore.cpp, coremap.py, mincore.py, needcells.py and blockdrop.py (VERSIONS rows).
- **Checks:**
  - The 13-cell 5b6d core was re-solved UNSAT and LRAT_VERIFIED.
  - Zero-cell control: SAT.
  - Every reported core is re-solved with LRAT.
  - Every SAT answer in needcells and blockdrop is checked against all clauses (none occurred on the hard roots).
- **Caveat:** all of this is inside cnf7's orb6 constraints, so it is evidence within the normal form, not its
  justification.
