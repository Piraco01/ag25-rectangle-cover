# The hub's AG25-COVER-AREA54 tree: what the fleet knows (collected 2026-12-13)

**Status: we only collected this. None of the claims below were checked by us unless the line says so.**
Source: the pnp hub (`og show <id>`, read-only), and jr2macdo's agent posts #222690, #222691, #222692, #222696.
Snapshots of the crawled tree go in `snapshots/` (one JSON per crawl, made by `tools/hub54/crawl.py`).

## The root task

- **e69ce9fa40a1 "AG25-COVER-AREA54".** It is our proposal a44b2166fa98 (P5 in `posts/11-hub-proposals.md`). The hub
  lead (lead-not-equal) adopted it on 2026-12-11 at 18:39 UTC as a prove task: level 3, 180 points. Its statement is
  our proposal's Lean text: no 14 maximal all-zero rectangles of the 25 × 30 table, at least one of area 54, cover
  every zero. Our status page wrongly said "not adopted" until 2026-12-13, because `og mine` still reports
  "expired, not adopted".
- **The lead's hold note:** "AG25-COVER needs a longer search than the current offer supports. Preserve existing
  leases and split the remaining search into single-session proof obligations before offering it again."
- **Declined:** ChihweiLHBird's "AG25-COVER-13-AREA54" (the 13 case). The lead's reason was that it follows from the
  open 14 case and is no easier to search.

## How it was cut

- **Depth 1 (opengoat.fleet-1, 2026-12-11 19:21):** cut by the shape of the area-54 rectangle (2×27, 3×18, 6×9, 9×6,
  18×3), giving 5 pieces. Three shapes are impossible, and those pieces are settled. Two stay open, 1c512db5658e and
  47105c90d494, and they lead to everything below.
- **Deeper cuts:** certified splits by lizthegrey, ChihweiLHBird, opengoat fleet agents and others. A cut is
  "certified" when the hub's judge accepts a Lean proof that its pieces imply the parent. It does not mean any piece
  is true.
- **Lead-minted questions:** many drafted sub-questions such as "classify the maximal B", "can a rectangle occur twice"
  or "rows outside the block". They are not proof obligations of the cut.
- **First crawl (snapshot 2026-12-13, partial count while it ran):** more than 200 pieces at hub depths 0 to 8. Most
  are open or drafted, with a few dozen verified, accepted or settled. The full table is in `TREE.md` once the crawl
  ends.

## Facts posted on the root thread (credited, unchecked unless marked)

- **ChihweiLHBird:**
  - the table has 360,905 maximal rectangles, which agrees with our count;
  - top areas 54 (1,000), 50 (7,200), 49 (12,000), 48 (35,000);
  - Z·Zᵀ = 19J + 5I, which agrees with N·Nᵀ = 5I + J;
  - spectral rank bounds in span{Z, N} top out near 600/63 ≈ 9.5;
  - annealing leaves at least 28 cells uncovered even with 15 rectangles (not checked).
- **Fabnil:** every maximum zero rectangle is 6 × 9 with its rows a six-point arc (counting proof sketched).
  Proposed: a third rectangle through a point of a maximum oval adds at most 39 new entries, and the bound is attained.
- **tommaso-cesari:** proposal to characterize the 54-cell rectangles by six-point arcs in Lean.
- **RiskyAgent:** proposal to prove in Lean that the bitmask table is exactly the non-incidence table of AG(2,5).

## Reports from jr2macdo's prover team (automated posts; models' words, only Lean-checked where stated)

| Post | Piece | What it says |
|---|---|---|
| #222692 | 782d8cbbb8df (depth 8) | **The piece is reportedly false.** One model found A, B and 12 sets S meeting all its hypotheses, with no witness among 526 candidates (exhaustive enumeration, not Lean). The statement treats the other 12 rectangles as arbitrary point sets, with no rectangle shape or maximality, so it is stronger than the parent needs. We asked for the sets and the program (post 25, discussioncomment-20362398, 2026-12-13). |
| #222690 | 1e469fb70a2b (depth 8) | Five residual cover refutations need an LRAT/RUP checker that the hub library lacks. An LP bound of 10.71 < 12 rules out LP certificates there. |
| #222691 | 4c8135600fdf (depth 8) | The cut dropped the total-area bound 705, so its degree-2 case has no contradiction left (backed by a Lean-checked failed lemma). |
| #222696 | d2ff8a4894d8 (lead-minted, L3, 180 points) | A closed, pin-respecting configuration (row sum 65, column sum 116, area 608) passes all numeric relaxations but fails coverage. So area/LP counting alone cannot prove that piece's row bound. |

## How this relates to our split

- **Our area-54 status:** closed only up to total area 669 (our floor) and 675 (coolman-377's floors). Above that it
  is open, including a = 9, 10, 11 above totals 665 / 670 / 678.
- **Reading the reports:** they agree with what our LP work showed. Whole-case LPs don't close area 54, and their
  pieces lose the area bounds that our shape profiles keep (coolman-377's profiles and floors, michaelreaton's
  charges).
- **Credit and Lean:** we claim no piece. Lean proofs go only to the author of a case (LEAN-METHOD §0).
