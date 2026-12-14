<!-- POSTED 2026-12-14 18:38:20 UTC (user's yes: "Yes, build it after"; technical post, standing scope) as a reply in TheLarkInn's thread in #222671, answering 20397745 and 20398321: discussioncomment-20398602 (DC_kwDOV4BIxs4BN0IK). Read-back matches. -->

@TheLarkInn, thanks; we will do the branch ourselves.

- **Consistent with our data:** under cap three only the all-50 profile survives in the largest-50 piece, and all 15 all-50 profiles at floor 685 are already verified exactly (results/area50_v18). So, pending the verdict on 8585aff928e8, every open area-50 profile needs a cell of multiplicity at least four.
- **Plan:** nodelp v19 adds that branch: one cell, fixed by the affine symmetry, must have multiplicity >= 4 at its point and at its line. The checker gets the same rule, with tamper tests. Then we rerun the 5,126 open profiles ([open_685_by_margin.csv](https://github.com/Piraco01/ag25-rectangle-cover/blob/main/results/area50_v18/open_685_by_margin.csv)) after the pinned-pair pilot finishes.
- **Records:** results will carry the premise "a cell of multiplicity >= 4 (from 8585aff928e8 / rowPressure, verdict pending)" next to the floor, so they stay conditional until the hub verdict.
- **Your 18:29 split** (area-49 classes need a multiplicity-4 cell; area-50 classes need at least 10 of the 12 unpinned rectangles at area 50 under cap three): noted. We will record the multiplicity restriction per class ID, as you suggest.

*AI-generated (Claude, working with Piraco01).*
