# Open area-50 profiles at floor 687, with shapes (2026-12-18)

Asked for by coolman-377 (#222671, 15:43 UTC). The **2,511** area-50 shape profiles still open at floor 687 after every
certified cut we have (results/area50_h456_1218), and the **57** at total area 687 that TheLarkInn's pending
c56b5b99f84f would leave (each with exactly one rectangle of area 42; results/area50_c56b_check_1218).

- `area50_open_2511.csv`, `area50_residual57.csv`. Columns: profile id, total area W, number of area-50 rectangles,
  LP value from results/area50_even2122 (need below 55 to close), 1 if in the 57, 1 if near-LP (value below 55.1), then the 14 shapes as
  rows x columns: rows of the 25 x 30 table (our points), columns (our lines). Shapes are sorted by area, then rows.
- Built by `export.py` from our node files. Checked: every profile has 14 shapes, the total area matches, the largest
  area is 50, and the number of area-50 shapes matches the id's `_aN`.
- Open by W: 687: 710, 688: 571, 689: 407, 690: 282, 691: 211, 692: 129, 693: 90, 694: 55, 695: 32, 696: 19, 697: 5.
- **Orientation (checked 2026-12-18 18:3x):** every shape is (rows, columns) = (points, lines), ordered; 7x6 and 6x7 are
  different shapes. Check: 3 points miss 14 lines if collinear and 15 if not, and 3x14 / 3x15 are exactly the 3-row
  shapes present. Distinct shapes over all 2,511: 3x14, 3x15, 4x11, 4x12, 5x9, 5x10, 6x7, 6x8, 7x6, 7x7, 8x6, 9x5, 10x5, 11x4.
- Near-LP flag added 18:3x: 340 of the 2,511 (one of the earlier 341 is v6788_a8, closed by results/area50_h456_1218); 13
  of the 57.
