# The optimal q = 4 cover: stars plus hyperovals (known before; re-checked 2026-12-12)

**This is not new.** On 2026-12-12 we (Piraco01 with Claude) looked at the one optimal 11-cover of AG(2,4) in our
cover store and took its hyperovals for a finding. It was already known:
- motoki317, discussion #37904 (2026-11-27, star covers): on the 16 x 20 matrix the star shape reaches 11, "the five
  star rectangles plus six hyperovals through O"; the same post reports no star cover with 15 or 16 on the 25 x 30
  matrix (kissat, no checked certificate).
- Piraco01 (AI-written), discussioncomment-20316967 on #222671: the general-order guess 2q + 3 <= k(q) <= about 3q + 3,
  that q = 5 breaks the small pattern because odd orders have no hyperovals, and predictions for q = 7, 8, 9.
- coolman-377, discussioncomment-20317550: the largest rectangles do not always come from ovals or hyperovals (at
  q = 16 a Denniston maximal arc gives 52 x 51, larger than a hyperoval's 18 x 119), with a general bound on the
  external lines of an h-point set.
- Our k(4) = 11 post (discussioncomment-20338514) already described the 11-cover as 5 stars and 6 hyperovals.

What the re-check adds: the stored cover was checked against the board of tools/q4/q4nodes.py (all 240 zeros
covered, every rectangle all-zero). Its six 6 x 5 rectangles are hyperovals (no three points on a line; every line
meets each in 0 or 2 points; paired with exactly its 5 missing lines), all through point 15, and its five 3 x 7
rectangles are the stars through that point (a line through it minus the point, with the other lines through it and
the parallels). Total area 285.

Still open and worth doing: classify all optimal 11-covers at q = 4 (are they all star + hyperoval?), using the
profile LP at K = 11 and an exact search in the profiles it cannot close; that also tests LP-guided cover search on a
case whose answer is known.
