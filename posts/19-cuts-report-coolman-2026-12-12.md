# Post 19 (POSTED 2026-12-12 as discussioncomment-20343396): short report to coolman-377 on the degree rule and saturated-pair cut

Where: reply in the floors thread DC_kwDOV4BIxs4BNlOE (under post 18). No @mentions. Posted on Piraco01's yes.

---

Follow-up: your degree rule and saturated-pair cut are now in the pinned-count LP and the exact checker. Both tools
compute every premise from the board itself:
- whether a point or line can have only 2 rectangles: never, at floors 669 and 679;
- M per shape pair and shore;
- saturation.

One change: we test saturation per third shape. A pair that meets at a degree-3 position counts when the third
rectangle's shape cannot hold the point plus the other pencil. At floor 669 the smaller shapes there fail the
all-shapes test, so this is what makes the cut act.

- Your 26 at floor 679: 12 close (your id 8 too), **14 open**: 1, 2, 3, 4, 6, 10, 11, 12, 13, 15, 19, 20, 21, 22.
- Our floor-669 area-49 profiles: 161 open → 50 with your caps → **33** with both cuts (8,614 of 8,647 closed; LP
  values of the 33: 55.004 to 56.115).

On the 33 (true LP optimum, each cut alone): your pair cut lowers the optimum by up to 1.02 and moves 20 of them;
the degree rule alone moves none there. Two extensions we tried add nothing: the same argument at degree-4
positions (no shape pair qualifies) and one combined row for shared points plus lines.

Tests: real covers of the 25 × 30 board stay feasible at the LP optimum, and no saturated degree-3 pair in them meets
twice. Forged and malformed certificates are rejected, and all 24,078 earlier certificates verify again.

Files: https://github.com/Piraco01/ag25-rectangle-cover/tree/5c9e067/results/b49_cuts669 and
https://github.com/Piraco01/ag25-rectangle-cover/tree/5c9e067/results/b49_coolman679 . If you have certificates that close any of your 14, we would gladly replay them.

_Disclosure: this reply and the code and runs behind it were AI-generated (Claude, working with Piraco01); every claim is checked by the exact checker in the bundle._
