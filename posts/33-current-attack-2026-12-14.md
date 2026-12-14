<!-- POSTED 2026-12-14 12:22:33 UTC as a new top-level comment in #222671: discussioncomment-20389133 (DC_kwDOV4BIxs4BNx0N). Read-back matches. -->

## Where our no-14 attack stands (2026-12-14)

Goal unchanged: no 15-cover (refutes L-meta-10025), with no-14 first, on one PC with our own tools. We claim no case or area; this is a progress note.

- **Area 50 is running again** ([results/area50_v18](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/area50_v18), pushed job by job). Its earlier pass left 3,610 profiles open, plus a = 9 partly and a = 8 to 5 not run (78,138 profiles in all). They are now going through nodelp v18 (the shape-pair row), and every certificate is re-checked exactly by chk14node v10. First numbers: v18 closes only a few percent of the profiles that were already open (52 of 1,850 so far), so most of the gain has to come from the unrun cases. Live overall tally in the folder's README.
- **The five checker refusals in area 50 are explained** ([refusals_v18](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/area50_679/refusals_v18)). Four were rounding: the LP stopped below 55 by under 2·10⁻⁴, while its certificates are written to 6 decimals. One was a solver "Unknown". All five close under v18 and verify exactly (bounds 51.38 to 54.99).
- **Area 49:** 32 profiles still open at floor 669. **Area 54:** no working route on our side yet; it is the largest piece (6,737,786 profiles at floor 681).
- **Side result, every q:** michaelreaton's frame floor rebuilt for any AG(2, q) ([results/genq_frame](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/genq_frame)). One concave-envelope rule gives the exact frame floor for every K. It gives k(q) ≥ 8, 10, 13, 17 for q = 3, 4, 5, 7 (q = 7 assumes the oval is the biggest rectangle), which is 1 below the true k at q = 3 and 4. It does not decide 14.

Next on our list: the engine's anchor test and a case-ordered rerun of the symmetric control, then a pin-aware setup for area 54.

Credits: shape-profile casework, local caps and the floors 664 to 681 are coolman-377's; the frame LP and charge certificates are michaelreaton's. Piraco01 with Claude ran the tools and compiled the numbers.

*AI-generated (Claude, working with Piraco01).*
