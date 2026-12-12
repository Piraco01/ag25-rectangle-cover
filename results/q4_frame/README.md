# q = 4 tests of the general-q node LP and checker (item 5, 2026-12-12)

Methods: residual frame and charge-certificate LP by michaelreaton (general-q constants: maths/frame14 "General q");
shape-profile casework by largest area and its count (coolman-377); local count caps under pinned counts suggested by
coolman-377 (discussioncomment-20341647). Tools: nodelp v10, chk14node v4 (board=4), tools/q4/q4nodes.py.

- `cover11_v3board.txt`: a known 11-cover of the order-4 board (6 rectangles 6x5, 5 rectangles 3x7, area 285),
  in the board numbering of q4nodes.py / chk14node v3+.
- `planted11.nodes`, `planted11_v10.jsonl`: the cover's profile with 0..11 of its rectangles fixed; all 12 open,
  0 real-cover violations (the cover's own frame score 21.81 is above the need 20 for K = 11).
- `sample10.*`, `chk_sample10.txt`: timing sample, up to 10 profiles per case of the 15,203 profiles for K = 10:
  101 of 101 closed by the LP (7.4 s on 10 threads) and verified exactly (16 by structure, 85 by bound).
  A sample only: the full list is not run yet.
- `tamper/`: forged and zeroed certificates and the checker's answers (see CHANGELOG, nodelp v10 entry).
