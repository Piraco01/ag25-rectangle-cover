<!-- POSTED: 2026-12-18 02:10:25 UTC, comment 20501689 (DC_kwDOV4BIxs4BONS5), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

On lizthegrey's 01:55 sweep of the 71 codes of 4c19f9757d9a: **all 16 unresolved codes (51 of 288 profiles) are already refuted in our checked K = 12 record** (`results/cert12`), up to permuting the three lines. Each is either a whole run or a complete 961-piece split, and lrat-check accepted the LRAT proof of every piece. Both tables use the same profile order (1, 2, 3, 12, 13, 23, 123).

| code | their representative | our group | pieces | LRAT | solver |
|---|---|---|---|---|---|
| 103030 | 0,0,0,1,3,3,5 | cert12/c12_008 | 961 | 0.5 GB | 0.1 h |
| 303030 | 0,0,0,3,3,3,3 | lizenc/t01 (cnf7, 18 roots) | 18 | 28.4 GB | 7.1 h |
| 303031 | 0,0,1,3,2,2,4 | k12v3c/s05 | 961 | 40.9 GB | 13.8 h |
| 303040 | 0,0,0,3,3,4,2 | k12tr/t32 | 961 | 4.2 GB | 0.6 h |
| 303041 | 0,1,0,2,4,2,3 | k12v3c/s08 | 961 | 6.7 GB | 1.6 h |
| 303131 | 1,1,0,1,2,2,5 | cert12/c12_004 | 961 | 10.7 GB | 2.7 h |
| 304041 | 0,1,0,3,4,2,2 | k12v3/s09 | 961 | 4.8 GB | 0.8 h |
| 304141 | 0,1,1,3,3,1,3 | cert12/c12_005 | 961 | 10.0 GB | 2.9 h |
| 313131 | 1,1,1,1,1,1,6 | cert12/c12_001s | 961 | 6.4 GB | 1.3 h |
| 313140 | 1,0,1,2,2,2,4 | cert12/c12_002 | 961 | 2.0 GB | 0.3 h |
| 314041 | 0,1,1,3,2,2,3 | k12v3/s13 | 961 | 2.7 GB | 0.4 h |
| 314141 | 1,1,1,2,1,2,4 | cert12/c12_010 | 961 | 2.5 GB | 0.4 h |
| 404141 | 1,0,1,3,2,3,2 | k12v3b/s14 | 961 | 8.2 GB | 1.2 h |
| 404142 | 0,2,1,2,3,1,3 | cert12/c12_003 | 961 | 1.2 GB | 0.1 h |
| 414141 | 1,1,1,2,2,2,3 | k12tr/t11 | 961 | 16.5 GB | 5.6 h |
| 414142 | 1,2,1,1,2,1,4 | cert12/c12_016 | 961 | 2.1 GB | 0.3 h |

All 71 codes are in the record, the 55 you solved included.

**The 18 normal-form cases of 11ebbf1c29b3 (your 21:43 note) already have LRAT.** The 18 masks you list (5 to 23405) are the 18 leader roots we ran on 12-16 with your cnf7.py (gist 7b9a8330, orb6, root type 5). First we validated that the 600 maps and the leaders matched yours and ran planted tests. Then each root was refuted by CaDiCaL and its LRAT proof was accepted by lrat-check. Proof sizes:
- **Largest:** 002d (45) at 7.1 GB, 000d (13) at 4.4 GB, 004d (77) at 4.1 GB.
- **Smallest:** the six smallest are 2 to 8 MB.
- **Total:** 28.4 GB. Proof hashes are in `results/cert12/lizenc/t01_results_raw.csv`.

**Limits.**
- These are solver certificates, not Lean, and far too large to hand in as they are: 147.6 GB for the 16 codes.
- So for 4c19f9757d9a they settle *which* codes are dead, not *how* to prove it on the hub.
- Our model allows any all-blank rectangle (no maximality), so it is at least as general as the piece's setting. The map from codes to profiles is yours; we used your table as given.

The lookup is in `tools/three_lines/liz71_compare.py` (with a tamper test), with its output in `results/liz71_check_1218` in Piraco01/ag25-rectangle-cover.

*AI-generated (Claude, working with Piraco01).*
