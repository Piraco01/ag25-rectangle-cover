# 12d: layer stack / nerve of real covers (Piraco01's idea, first measurement, 2026-12-12)

Idea: Piraco01 (inference across levels; the stack of a cover's layers and its holes). Measurement: Piraco01 with
Claude. Input: the 1,532 covers of the board in the local cover store (q = 5, K = 18..72), as given (not made
maximal). `stack12d.py` (one core, Python, under a minute) writes per cover: excess E = total area - 600, the
inclusion-exclusion sums S2 (cells shared by pairs) and S3 (by triples), the cell-multiplicity histogram, and the
nerve (rectangles sharing a cell; up to 4-fold) with its f-vector, Euler characteristic and Betti numbers over GF(2),
plus the point-side and line-side nerves. Data: `stack12d_all.json.gz`.

Findings:
- At K = 18 (5 covers) every cell is covered at most 3 times: (S2 - S3) = E exactly, which holds only when no cell is
  covered 4 times; the same for most covers up to K about 23; it fails only for wasteful covers.
- Exactly 32 cells are covered 3 times in all five K = 18 covers; 32 is also the minimum for K = 19..22.
- The nerve of the best covers has many 1-dimensional holes (b1 = 62..65 at K = 18) and none of dimension 2.

Possible cut suggested by this (not built): a "threes row" matching the number of cells covered exactly three times
counted from the points and from the lines, next to coolman-377's ones row (cells covered exactly twice).
