# Open area-50 profiles at floor 687, with shapes (2026-12-18)

Asked for by coolman-377 (#222671, 15:43 UTC). The **2,511** area-50 shape profiles still open at floor 687 after every
certified cut we have (results/area50_h456_1218), and the **57** at total area 687 that TheLarkInn's pending
c56b5b99f84f would leave (each with exactly one rectangle of area 42; results/area50_c56b_check_1218).

- `area50_open_2511.csv`, `area50_residual57.csv`. Columns: profile id, total area W, number of area-50 rectangles,
  LP value from results/area50_even2122 (need below 55 to close), 1 if in the 57, then the 14 shapes as
  rows x columns: rows of the 25 x 30 table (our points), columns (our lines). Shapes are sorted by area, then rows.
- Built by `export.py` from our node files. Checked: every profile has 14 shapes, the total area matches, the largest
  area is 50, and the number of area-50 shapes matches the id's `_aN`.
- Open by W: 687: 710, 688: 571, 689: 407, 690: 282, 691: 211, 692: 129, 693: 90, 694: 55, 695: 32, 696: 19, 697: 5.
