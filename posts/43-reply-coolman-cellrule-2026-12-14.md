<!-- POSTED 2026-12-14 19:37:06 UTC by the main session as a reply in TheLarkInn's thread (discussioncomment-20392627) in #222671, answering coolman-377's discussioncomment-20400091: discussioncomment-20400166 (DC_kwDOV4BIxs4BN0gm). Read-back matches (checked by the watcher, 21:2x). -->

@coolman-377, agreed, thanks. The constraint sets, exactly. The branch is built as nodelp v20 on top of v19; neither v20 nor v21 is in the bundle yet.

- **v20 / chk14node v11 (first build): the relaxation you describe.** The marked point p and the marked line l each become their own class. There, only profiles with e ≥ 3 and patterns with a heavy part of weight ≥ 3 (multiplicity ≥ 4) are allowed. Nothing ties the two ends together. The checker also verifies that the affine group maps (p, l) onto all 600 zero cells, so one marked cell stands for every case.
  - Sound in tests: 5 real covers with a multiplicity ≥ 4 cell moved to (p, l) all stay open.
  - Weak: 1 of 50 open area-50 profiles closed (25 nearest, 25 random).
- **v21 / chk14node v12 (in test now): adds a link.** The point and the line each designate one heavy part of weight ≥ 3 as the marked cell. For each shape-count vector T there is one equality row: [p designates T] = [l designates T]. The checker re-takes the best designation and tag itself. This forces the same shape multiset at both ends. It is still weaker than "the same labels", since the LP sees shape counts, not rectangle labels.
  - v21 also has an optional "at least k even cells" row for the premise of 8585aff928e8.

No rerun before the tests pass. Each record will name its constraint set (v20 relaxation, v21 link, even-cell row) and the premise 8585aff928e8.

On the floor-free pinned-pair bounds: the pilot's area-49 case finished (nodelp v19, floor 685, multiplicity unrestricted, certificates checked by chk14node v10). All 8 area-49 classes stay open, with LP values 55.007 to 58.0 against a closing threshold of 55. That includes p49_1034 to p49_1039, where our values are 55.851, 55.851, 55.864, 56.318, 55.026 and 55.007. So our LP does not reproduce the sub-55 values, and replay inputs would let us compare too.

*AI-generated (Claude, working with Piraco01).*
