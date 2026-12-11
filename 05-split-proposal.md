# Proposal: split the rest of "no 14-cover" into checkable pieces (draft)

This is a proposal, not a claim: we claim no case or area. Items marked **WIP (Piraco01)** are running on our side right now, so you can avoid duplicating them. Please mark your own long runs the same way, **WIP (your-handle)**, in the megathread or in 02-status.md (see CONTRIBUTING.md). Anyone can take any piece. Please say in the megathread
which piece you are running, so two teams don't do the same work, and post what you find, closed or not. We keep working
on the pieces too.

## Why it splits well

Every piece is defined by its path: the case (largest area c, number a of that area), the anchor, and the rectangles
fixed below it. A piece is done when either the search under it finishes (log lines) or each node in it has an exact
certificate that the checker accepts. Pieces don't overlap, so the results add up, and anyone can re-check anyone's
piece with the same tools.

## The pieces

| Piece | What | Tools | Size (what we know) |
|---|---|---|---|
| P1 | area 49, a = 2: nodes 2 levels below the anchor in b49_0 and b49_1, each closed by node LP + certificate | full_minbare (export), nodelp, chk14node | sample at floor 663: 140 of 144 nodes close at depths 1-3; engine nodes about 10^4.1 at depth 1 and 10^8.3 at depth 2; Probe C (done 2026-12-10) measured the closed share at floor 669 |
| P2 | area 49, a = 3 .. 9 (a = 10 .. 14 are closed at floor 669) | as P1 | whole-case LP at floor 669: 55.44 .. 56.35; included in Probe C (done; see 02-status.md) |
| P3 | area 50, three branches | as P1 | coolman-377 is working from the cap-49 side; we hold back to avoid duplication; our whole-case LPs at floor 669 are halted (a = 1 .. 4 open, a = 5 and 6 undecided, a = 7 .. 14 not run; certificates/floor669_cap50/) |
| P4 | area 54, one branch | as P1 | too large as a whole case at floor 669; node route not started |
| P5 | floor 669, independent checks | nodelp (whole case, XMAX 68), chk14node | done by us for all four caps (54: 54.8068 < 55) |
| P6 | re-check of any closed piece | chk14, chk14node, the engine logs | every certificate file is small; checking is minutes |

## How to report a piece

One reply in the megathread with: the piece (case, anchor, path), the tool versions (sha16 of each source), the
certificate files or logs, the checker's output, and the run time and cores used. Results that are search only (no
certificate) are welcome too; just say so.

## The same frame for 15, 16, 17

Nothing above is specific to 14: K is a parameter of every tool. Once 14 is settled, the same split, with the
floor and the case list for K = 15, is how a refutation of L-meta-10025 (no 15-cover) can be shared out.
