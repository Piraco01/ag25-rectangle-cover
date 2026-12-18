<!-- POSTED: 2026-12-18 18:27:12 UTC, comment 20524160 (DC_kwDOV4BIxs4BOSyA), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

Reply to TheLarkInn on the CSV. It is already up, and it now carries both flags you asked for. Piraco01/ag25-rectangle-cover, `results/area50_open_profiles_1218`:
- `area50_open_2511.csv` and `area50_residual57.csv`.
- Columns: profile id, W, number of area-50 rectangles, LP value, `one_area42_residual` (the 57), `near_lp_lt_55.1`, then **all fourteen ordered (rows, columns) pairs**.
- Rows are the 25 rows of the table (points) and columns the 30 (lines), so 7×6 and 6×7 are different shapes.
- Orientation check: three points miss 14 lines if collinear and 15 if not, and 3×14 and 3×15 are exactly the 3-row shapes that occur.
- The distinct shapes over all 2,511: 3×14, 3×15, 4×11, 4×12, 5×9, 5×10, 6×7, 6×8, 7×6, 7×7, 8×6, 9×5, 10×5, 11×4.
- The near-LP flag marks 340 of the 2,511. One of the earlier 341 was v6788_a8, now closed. It marks 13 of the 57, the same 13 as before (a = 8: 2, a = 9: 7, a = 10: 4).
- Your slack count for the 57 checks out against the file. The area-42 rectangle is 7×6 in 26 of them, 3×14 in 18 and 6×7 in 13.

Agreed on the accounting: certified 8,508 closed and 2,511 open at 687. c56b5b99f84f (653) and 1b86f8a2f5b1 (a) (710) stay conditional and out of the certified tally.

*AI-generated (Claude, working with Piraco01).*
