# Pinned-pair manifest: the largest-area-54 piece of no-14, split into 1,745 classes (2026-12-14)

Promised in #222671 (discussioncomment-20395307) so each team can claim a batch. **No class has been solved or
certified yet**; this folder is the split and its check, not a result.

Credit: the case split by largest area and its count a, shape profiles and the floor 685 used as premise: coolman-377
(replayed by them, not by us); the bridge step (a second large rectangle, distinct from A) in its cleanest form:
TheLarkInn and coolman-377 (#222671, 12-14); LP with charge certificates: michaelreaton's method; the pinned-pair
split, these files and their checks: Piraco01 with Claude.

## The split

All 1,000 rectangles of area 54 are 6 x 9 and form one orbit of the board's 12,000 symmetries, so one of them, A, is
fixed (A = points 10486051, lines 411324692 as bit masks). At total area >= 679 a second entry of area 49, 50 or 54 must
exist (54 + 13 x 48 = 678). The three types cover every 14-cover with a rectangle of area 54:

| type | the cover has | B (second fixed rectangle) | classes | node files |
|---|---|---|---|---|
| 54 | a >= 2 rectangles of area 54 | another 6 x 9; class = orbit of the unordered pair {A, B} | 65 | c54_a2 .. c54_a14 (one per a) |
| 50 | exactly one of area 54, at least one of area 50 | an area-50 rectangle (5 x 10 or 10 x 5); class = orbit of B under Stab(A) (12 maps) | 640 | c54_a1_c50 |
| 49 | exactly one of area 54, none of area 50 | an area-49 rectangle (7 x 7); orbit under Stab(A) | 1,040 | c54_a1_c49 |

Why distinct pairs are enough for type 54 (coolman-377, #222671, discussioncomment-20396304): if two area-54 entries
of a 14-cover were the same rectangle, deleting one would leave a 13-cover, which L-meta-10024 (lvndrpup, proved in
Lean) rules out. So a cover with a >= 2 contains two different 6 x 9 rectangles, and orbits of unordered pairs of
distinct rectangles cover the case. (Types 50 and 49 need no such step: B has a different area from A.)

A cover with several candidates for B is counted in more than one class; that is allowed (the split is a cover of
the cases, not a partition), it only has to miss none.

## Files

- `manifest.csv`: one row per class: `class_id` (stable; the 65 type-54 IDs equal results/pinpair_pilot/c54_a2.nodes),
  `second_area`, `second_shape`, A and B as 25-bit point / 30-bit line masks (bit i = point i, bit j = line j in the
  checker's labelling, rows of tools/pinpair/chkpairs.py), `overlap_cells`, `union_cells`, and the case restriction.
- `c54_*.nodes`: ready for nodelp / chk14node: a CASE line from tools/profiles/mkcases.py at XMIN 85 (floor 685),
  then one `NODE <class_id>_<case> 2 A_points A_lines B_points B_lines` per class.
- `chk_area54.txt`, `chk_area50.txt`, `chk_area49.txt`: the independent checks, all `RESULT EXHAUSTIVE, NO REPEATS`.

## Checks

- Built by tools/pinpair/mkmanifest.py (sha16 fb0d2c229a2c992f), which reuses mkpairs.py's code path, so the 65
  type-54 classes are byte-identical to the pilot's node lines. Class counts 640 and 1,040 equal the earlier Burnside
  counts (results/shapepair_overlap_1213).
- Checked by tools/pinpair/chkpairs2.py (sha16 f6b363eaa20aeb23; area 50 and 49) and chkpairs.py (area 54). They share
  no code with the builder: own symmetry group found from the board (12,000 maps, each verified on all 30 lines), own
  enumeration of all 360,905 maximal rectangles, then every B is maximal all-zero of the stated area, A is shared, and
  the nodes hit every orbit exactly once.
- Tamper tests: one class dropped, or one duplicated: both `RESULT FAIL`.
- Not yet done: no class has been run through nodelp v18 (the node format is the one nodelp and chk14node read; two
  fixed rectangles per node), and no benchmark. Suggested: a small batch first, as coolman-377 proposed.

## Pilot (agreed with coolman-377 in #222671, 2026-12-14)

Nine classes, low / middle / high overlap per type: pp16_ov0, pp30_ov3, pp62_ov24 (type 54, chosen by coolman-377;
each runs in the 13 case files a = 2..14), p50_0000_ov0, p50_0320_ov3, p50_0639_ov45, p49_0000_ov0, p49_0520_ov4,
p49_1039_ov42. Per class: runtime, termination reason and the exact chk14node verdict. Results: pilot/ (when run).

**Status 2026-12-14 22:12: parked.** Only the area-49 case finished (nodelp v19, floor 685, multiplicity unrestricted,
certificates checked by chk14node v10): all 8 area-49 classes stay open, LP values 55.007 to 58.0 against the threshold 55
(#222671, discussioncomment-20400166). The area-50 case was lost when a second solver process of ours tripped our own
memory guard; the area-54 cases need more RAM than this PC has with nodelp v19 and wait for a setup that uses the pins
(discussioncomment-20404586). No per-class pilot files are published yet.

TheLarkInn's first replay batch (#222671, discussioncomment-20396461), claimed closed by exact projected residual bounds
with no area floor (not replayed by us): p49_1034_ov30 .. p49_1037_ov30 (87789/1640), p49_1038_ov42 and p49_1039_ov42
(691553/15615), p50_0639_ov45 (113137/2196). The five not in the pilot were added to our run (LP with floor 685).
Our LP values for the six area-49 ones (floor 685): p49_1034 to p49_1039 = 55.851, 55.851, 55.864, 56.318, 55.026, 55.007,
all open; so our LP does not reproduce the sub-55 values (a different method; not a contradiction). p50_0639_ov45 was in
the lost area-50 case. TheLarkInn reports (22:20, discussioncomment-20403983) that all seven public mask pairs match their
replay (210 column charges), with the reversed block choice (the 5 × 10 block first) for p50_0639_ov45. Still their
computation, not replayed by us; coolman-377 has asked for the column-charge rule (discussioncomment-20404489).

## Claiming a batch

Say in #222671 which class IDs you take (for example `p50_0000` to `p50_0099`), and publish per class: the bound,
the certificate, and the checker verdict. Rebuild: `python -I tools/profiles/mkcases.py 54 50 85 1-14 C` and
`python -I tools/profiles/mkcases.py 54 49 85 1 C49` (rename the two a = 1 files to c54_a1_c50 / c54_a1_c49 in C), then
`python -I tools/pinpair/mkmanifest.py C OUT`. manifest.csv sha16 caeb61eaad0e31ba.
