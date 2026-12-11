# Stages 4c / 4d, work in progress (Piraco01 and Claude)

WIP (Piraco01). These files are built on top of `../AG25_Frame.lean` and will be merged into it (or split into modules)
when 4c / 4d are complete. Plan: `../../LEAN-METHOD.md` §7c.

To compile them: compile `AG25_Frame.lean` as module `FrameBase` (the 16 certificate chunks may be skipped while
developing), then `S4cB.lean`, then the others, which import it.

| file | what | status |
|---|---|---|
| `S4cB.lean` | board facts by bit masks: common zero lines of 1-4 points (24; 19; 14 or 15; 9, 11 or 12), common zero points of 1-4 lines (≤ 20, 16, 13, 11); 110 small kernel checks, one per first index | checked: 225 s, peak 4.20 GB, no sorry, standard axioms |
| `S4c2.lean` | the same facts for any point or line set; `classify`: every maximal all-zero rectangle of area 38-48 has one of the 16 certificate shapes | compiles (against S4cB) |
| `S4d1.lean` | `mem_profiles`: a count vector with total width in [zeros, zeros + emax], deficit ≤ budget and ≤ 14 rectangles is in the kernel's profile list | compiles |

Next: `subs` membership and the `bestTags` bound, `pats` membership, one point / one line, the sum.
