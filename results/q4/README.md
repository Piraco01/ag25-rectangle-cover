# Order 4: no cover by 10 rectangles (computer result, 2026-12-12; Piraco01 with Claude)

The 240 zeros of the 16 × 20 AG(2,4) non-incidence matrix have no cover by 10 all-zero rectangles. With the known
11-cover (5 stars + 6 hyperovals through a centre point), the least cover size is k(4) = 11.

| File | What |
|---|---|
| out3_K10.txt | q4cover3, 10 rectangles: RESULT line per case a = 0..10 (a = number of area-30 rectangles), all NO, 2,004 s on 11 cores |
| out3_K9.txt | 9 rectangles: all NO (check of the tool) |
| out3_K11c6.txt, out3_K11c6_cover.txt | 11 rectangles, case a = 6: a cover found in 4 s; VALID by q4verify.py (independent GF(4) code) |

Why the cases are complete: every maximal rectangle has area 30 (one orbit of 48, 6 points × 5 lines) or at most 24,
so a 10-cover has a in 0..10. For a = 0 the total area is at most 240 and some rectangle has area 24 (22 × 10 < 240);
the anchor runs over the three area-24 orbits, banning earlier orbits. For a >= 1 any cover maps under the group onto
one containing the area-30 representative. Tools: tools/q4/ (q4board.py, q4anchor.py, q4cover3.cpp, q4verify.py).
Build: `g++ -O2 -march=native -std=c++17 -pthread q4cover3.cpp -o q4cover3.exe`.
Run: `q4cover3 q4rects.txt q4orbits.txt 10 CORESFILE out.txt`.

Independent cross-check (different solver, no cuts of ours): q4ilp.py, HiGHS integer program. Status: see below.
