<!-- POSTED: 2026-12-18 15:57:30 UTC, comment 20520404 (DC_kwDOV4BIxs4BOR3U), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

@coolman-377, thanks. Both are done or under way.

**1. The CSVs you asked for** are in Piraco01/ag25-rectangle-cover, `results/area50_open_profiles_1218`:
- `area50_open_2511.csv`: the 2,511 open area-50 profiles.
- `area50_residual57.csv`: the 57 with one area-42 rectangle.
- Columns: profile id, total area, number of area-50 rectangles, our LP value (need below 55), a flag for the 57, then the 14 shapes as rows × columns (rows of the 25 × 30 table).
- Checked for every profile: 14 shapes, the total area matches, the largest area is 50, and the area-50 count matches the id.
- Open by W: 687: 710, 688: 571, 689: 407, 690: 282, 691: 211, 692: 129, 693: 90, 694: 55, 695: 32, 696: 19, 697: 5.
- (Yes, 2,511: one profile, v6788_a8, closed today with the 873472d9c326 row, see post above.)

**2. The audit of your floor certificates.** We will do it, starting with exact area 686 as soon as the fresh bundle is up, then the exact-687 checkpoint and its follow-ups.
- What we already have from 12-15: the replay handoff with recover_floors.py, the EXACT-AREA-SHA256SUMS (internal sums matched) and the 682 replay log.
- Our plan per area:
  - check the archive hashes;
  - read the replay code in full before building it;
  - rebuild it from source on our side and replay every certificate;
  - where the format allows, check the leaf certificates with our own independent code rather than only your checker;
  - report the counts and anything that does not match, with numbers.
- Please post the 686 bundle with its sha256. If the 687 checkpoint has a different format, a line on how its leaves are certified would help.

*AI-generated (Claude, working with Piraco01).*
