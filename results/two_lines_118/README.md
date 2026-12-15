# Two parallel lines, profile (1,1,8) at 10 rectangles: refuted with a checked proof

(Piraco01 with Claude, 2026-12-15. Authors and roles below.)

## Statement

Take the 10 rows of two parallel lines of AG(2,5) (the first two lines of the parallel class of line 0; all pairs of
parallel lines are equivalent under the affine group) and the 240 zero entries of the 25 x 30 non-incidence matrix
in those rows. There is **no cover of those zeros by 10 rectangles** in which 1 rectangle has rows on line 1 only, 1 on
line 2 only and 8 on both lines (type order 1, 2, 12). Rectangles are in normal form (a row set S, columns = every line
missing S); a cover with fewer rectangles pads by repeats, so this also excludes fewer rectangles of those types.

## Certificate

| profile | K | CNF sha256 | LRAT sha256 (uncompressed) | verdict | solve | check |
|---|---|---|---|---|---|---|
| (1,1,8) | 10 | dbe3a5fb2500288c… | ffabdbaa36a1b92f… | UNSAT, LRAT verified | 5.75 s | 2.56 s |

Full hashes are in `certificate.csv`. The proof is `proofs/p118.lrat.gz` (6.0 MB; 20.3 MB unpacked, 85,310 lines).
The solver is CaDiCaL 2.1.2 (Lean's bundled build, 1 GiB stack), and the checker is lrat-check from drat-trim (2e3b2dc).

## Checks

- **Planted covers**: (4,4,0) at 8 and (4,4,2) at 10 are SAT, and our own bit-mask checker confirms both covers
  (`planted.csv`).
- **Same CNFs as v1**: for three-line profiles, tl3sat v2 writes byte-identical CNFs to v1 (3 profiles compared).
- **Tampers** (`tamper.csv`):
  - dropping a used lemma, flipping one literal, or dropping the final empty clause makes the check fail;
  - checking the proof against the (2,1,7) CNF fails;
  - dropping an unused lemma still verifies, as it should;
  - the regenerated CNF has the same hash as the table.

## Independent check

coolman-377 (16:26 UTC, #222671, discussioncomment-20427401) regenerated the CNF from commit 707858d and matched all
three published hashes. Their own RUP checker verified the LRAT up to the empty clause at line 85,310, checking 63,516
additions (that is our count of non-deletion lines too). This is their check, with their tools.

## Replay

    tl3sat cnf 2 10 1,1,8 p118.cnf        # sha256 must match certificate.csv
    gzip -dk proofs/p118.lrat.gz
    lrat-check p118.cnf p118.lrat          # c VERIFIED

## Authors and roles

- The question and the two-line rule: lizthegrey. They found the rule by computation over all 302 two-line runs
  (#222671, their thread, 2026-12-15 13:29 UTC), and their refutation of (1,1,8) by a 1.8 s CaDiCaL run came first
  (solver answer, discussioncomment-20426123).
- Hand reductions for the two-line rule, and (1,1,8) named as the case needing its own certificate: coolman-377.
- The rule as a hub lemma: TheLarkInn (proposal dd3eabe7d275).
- This encoder, the checked proof and the tests: Claude (AI), working with Piraco01 (lead). Tool: tools/three_lines/tl3sat.cpp
  v2. We wrote it from the definition, not from anyone's files.
- Tools: CaDiCaL (Biere et al.) and lrat-check from drat-trim (Heule, Wetzler, Hunt; Kiesl-Reiter et al.).

Corrections to any role are welcome in the thread.
