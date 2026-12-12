# k(4) >= 11: every cover of the order-4 board by 10 rectangles is excluded (2026-12-12, item 5)

Board: AG(2,4), 16 points, 20 lines; the 240 zeros of the 16 x 20 non-incidence matrix; 6,294 maximal all-zero
rectangles in 14 shapes. With the known 11-cover (results/q4_frame/cover11_v3board.txt) this gives k(4) = 11.

Methods and credit:
- shape-profile casework (one LP per multiset of shapes, case split by largest area and its count a): coolman-377;
- local count caps under pinned counts: coolman-377's suggestion (discussioncomment-20341647);
- the residual frame and the charge-certificate node LP: michaelreaton; the general-q constants of the frame
  (maths/frame14 "General q", checked in exact rationals by maths/tools/frame_q.py) and the tools' port to any q: ours;
- the idea of a checkable q = 4 proof: coolman-377.

Files: `profiles10.nodes` (input, from tools/q4/q4nodes.py), `k10.certs.gz` (15,203 certificates, nodelp v10),
`k10.results.jsonl.gz`, `k10_lp.log`, `k10_chk.txt` (chk14node v4 board=4: closed 15,203, not verified 0;
179 by structure, 15,024 by bound; largest LP value 20.10 against the need 24).

Completeness (tools/q4/q4complete.py, independent code): rebuilds the board from GF(4) tables, the 6,294 maximal
rectangles and all 15,203 multisets of 10 shapes with area >= 240; each has a verified certificate with exactly its
counts. Covers by fewer than 10 rectangles are included (add any rectangle).

What this rests on: the frame inequality for every finite field (proved in Lean as `affine_frame`, held privately,
same constants c_row = q(q^2-1)^2, c_col = (q+1)q^2(q-1)^2); the step from it to the per-point and per-line scores
the LP uses at general q (scalar fit, class packing; written out in maths/frame14 "General q" and checked in exact
rationals on both boards, not formal yet); the exact checker; the completeness script. Run times: LP 16 s, checker 31 s
(10 threads).
