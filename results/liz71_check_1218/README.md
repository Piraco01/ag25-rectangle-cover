# lizthegrey's 71 twelve-slot codes (hub piece 4c19f9757d9a) vs our checked K = 12 record, 2026-12-18

**Question.** lizthegrey's sweep (thread 12-18 01:55 UTC, discussioncomment-20501441) left 16 of the 71 codes
unresolved at their caps: 51 of 288 profiles. Their table is in gist 9bc4bd1b990dd80df997bd7deb1209c5
(`fc_codes_orbits.md`, version bdb88836; downloaded to downloads/liz_gist_9bc4_20261218T02, data only, sha256 logged
there). Their profile order (1, 2, 3, 12, 13, 23, 123) is the same as our type order TM3.

**Answer.** Every profile of all 71 codes, the 16 unresolved ones included, is refuted in our cert12 record
(results/cert12) up to permuting the three lines. For each, the record has a whole run or a complete 961-piece split,
and every piece's LRAT proof was accepted by lrat-check. The one exception to the split form is (0,0,0,3,3,3,3), code
303030: its 18 leader roots under lizthegrey's cnf7 encoding (results/cert12/lizenc) are the same 18 masks as their
normal-form cases (hex 0005 to 5b6d = 5 to 23405). The full table is in [output.txt](output.txt).

**Run.** `python -I tools/three_lines/liz71_compare.py <fc_codes_orbits.md>` from the bundle root.
Tamper test: one profile replaced by (0,0,0,0,0,0,12) is reported NOT IN OUR RECORD.

**Limits.**
- Solver certificates, not Lean.
- Large: 147.6 GB of LRAT for the 16 unresolved codes, 39.0 solver hours.
- Our model allows any rectangle of blank cells (no maximality), so it is at least as general as theirs.
- The correspondence of their codes to profiles is theirs; we used their table as given.
