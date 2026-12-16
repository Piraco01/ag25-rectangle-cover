# Four lines need 13: solver certificate for hub task 11ebbf1c29b3 (2026-12-16)

Piraco01 with Claude (AI). **This is a solver certificate with checked LRAT proofs, not a Lean proof.**

## Authors and roles

- **The statement and the route:**
  - lizthegrey: the statement (11ebbf1c29b3: the 20 rows off any one line need 13 rectangles), its split into four
    children (discussioncomment-20434467, exact text in `four_lines_split_children.txt` of their data gist 89e21f89),
    the type cases, the trace argument and the certificate plan (20429316, 20429558).
  - lizthegrey: the two-line rule. coolman-377: the hand reductions.
  - lizthegrey: the cross encoder `cnf7.py` used for one trace (gist 7b9a8330, shared in 20453746).
  - The three-line symmetry group (600 maps): ours, coolman-377 and TheLarkInn, found independently.
  - The four-line symmetry group (8 line orders): ours (sym4.py), verified on the hub by TheLarkInn (73fc2ebbc334).
- **The checks we were asked for:** coolman-377 and TheLarkInn asked for the record format (omitted line, retained
  line order, refutation per trace; 20446145, 20458348). coolman-377 will replay the trace mappings independently.
- **Runs, record, checks and this release:** Claude (AI), working with Piraco01, on one PC (12 cores, CaDiCaL 2.1.2,
  drat-trim lrat-check).

## The result

Every one of lizthegrey's four children is covered by our checked tables (`record/children_check.txt`). Each was
decoded from their exact Lean text.

| Child | Statement | Our evidence | Covered |
|---|---|---|---|
| 1 | two parallel lines, 12 rectangles: the (x, y, w) conditions | 124 UNSAT runs (t2_k7 = two lines need 8, plus 123 profiles), 59 SAT controls with covers checked | every excluded triple refuted |
| 2 | three parallel lines need 12 | 2,290 orbits at K = 11, all UNSAT + LRAT verified (results/three_lines_k11) | 12,376 of 12,376 profiles of sum 11 |
| 3 | 187 three-line profiles do not occur at 12 | 198 refuted K = 12 profiles (sources below) | 187 of 187 |
| 4 | 83 four-line profiles do not occur at 12 | per-case record (`record/four_line_cases_record.csv`) | 83 of 83, set-equal up to the 8 line orders |

**How the 83 four-line cases are settled:**
- 58 by a direct four-line run (tl3sat v4b);
- 23 by a three-line trace;
- 2 both ways.

**Independent of the case lists:** fl4enum (our own case enumerator) checks all 1,236,826 four-line orbits at 12,
using only our checked two- and three-line tables. **58 survive.** All 58 are among the 83, and each has a checked
direct four-line run (`record/fl4enum_output.txt`).

## Where the refuted K = 12 three-line profiles come from

Rows count only with answer UNSAT and check LRAT_VERIFIED. A split counts only if all of its pieces are listed and
verified (961 of 961, or all 18 leader roots).

| Source | Profiles | How |
|---|---|---|
| cert12 (tl3sat v3c) | 186 (lizthegrey's certificate_profiles_12_minimum.txt) | 168 whole runs; 18 split 961 ways (17,466 jobs, 24.0 solver-hours, 130 GB text LRAT) |
| k12v3, k12v3b, k12v3c (tl3sat v3 / v3c) | 7 | 961-piece splits (results/three_lines_k12) |
| k12tr (tl3sat v3c) | 4 traces: (0,0,0,3,3,4,2), (0,0,2,3,2,2,3), (1,1,1,2,2,2,3), (0,0,2,4,2,2,2) | 961-piece splits |
| lizenc (lizthegrey's cnf7.py, cross encoding, root type 5) | the trace (0,0,0,3,3,3,3) | 18 leader roots pinned, all UNSAT + LRAT verified (7.05 solver-hours, 28.4 GB text LRAT) |

Our own 961-piece split of (0,0,0,3,3,3,3) (k12tr t01) was also run: 956 of 961 pieces are UNSAT and verified. The
last 5 ran for more than 10 hours with 15 to 21 GB proofs each. **That split is not used**; the trace is settled by
the 18 roots.

## Using lizthegrey's encoder: what we checked first (`lizenc/validation.txt`)

- **The code:**
  - `cnf7.py` was read in full. It writes only the CNF file it is given.
  - The record script refuses a different file: the sha256 must start with 72a50d78.
- **The symmetry group:**
  - Its 600 maps are set-equal to our `tl3sat_group.txt`.
  - Each map preserves the 28 transversals and the 3 lines.
  - The maps are closed under composition.
- **The 18 leader roots** of (0,0,0,3,3,3,3), root type 5, recomputed with our group, equal theirs. The record script
  requires the pinned roots to be exactly the encoder's own leader list.
- **Planted symmetry tests** on three known K = 14 covers (p14b, p14c, p14d):
  - every image that satisfies all cross constraints is SAT when pinned and fully fixed;
  - the sampled images that do not satisfy them are UNSAT.
- **Known answers:**
  - K = 11 (0,0,0,3,3,3,2) is UNSAT with LRAT verified (36 s);
  - a K = 14 SAT case gives a cover that passes our own cover checker. A broken cover is rejected.

**Soundness of the cross encoding.** Take any cover. Choose the least value of (pullback of rectangle r under map g)
over all profile-preserving maps g and all rectangles r of the matching type. Apply that map to the whole cover, then
sort the type blocks. The result satisfies every cross constraint, because the maps form a group. Its root then
satisfies the self-pair constraints, so it is one of the leader roots.

lizthegrey formalized the 600-map normalization in Lean for their K = 11 files (20448281). We rely on the argument
and on the tests above, not on a Lean proof.

## Files

**Record (`record/`):**
- `four_line_cases_record.csv`, one row per (case, route):
  - `case_id`, `origin`, `case` (15 counts, type order 0 1 2 3 01 02 03 12 13 23 012 013 023 123 0123), `f12_job`;
  - `how`;
  - `omitted` (the line left out) and `retained` (the other three, in increasing order = the trace's line order);
  - `trace` (7 counts, types 1 2 3 12 13 23 123), `P` (the refuted profile) and `map` (P's line i goes to retained
    position map[i]);
  - `cert`.
- `record_summary.txt`, `fl4_two_ours.txt`, `fl4_three_ours.txt`, `fl4_survivors.txt`, `fl4enum_output.txt`,
  `children_check.txt`.

**Other folders:**
- `base/`: the job lists and results tables the record reads. It has the same layout as our run folder, so the record
  replays from it.
- `lizenc/`:
  - the 18 root jobs and the raw results table;
  - the validation log;
  - the three planted covers.

**Tools (`tools/three_lines/`):**
- `cert12_check.py` v1 (the replay);
- `cert12_record.py` v2;
- `check_children.py` v1;
- `fl4enum.cpp` v1;
- `sym4.py`;
- `tl3sat_v4.cpp` (v4b, four-line runs);
- `tl3sat.cpp` v3 (three-line runs; `tl3sat_v3c.exe` was built from it);
- `lizenc/`: `validate_group.py`, `validate_leaders.py`, `planted_test.py`, `cover_check.py`, `run_piece.sh`.

**The proofs** are not in this repository: about 200 GB of text LRAT, kept gzipped on our PC. Every proof's sha16
and size are in the results tables. The CNFs regenerate from the encoders and the job lines; their sha16 are in the
tables too. We can share a sample on request.

## Check it

From the repository root, with lizthegrey's `cnf7.py` and `four_lines_split_children.txt` downloaded (hashes in
`anchors/cert12/manifest.json`):

```
python -I tools/three_lines/cert12_check.py PATH/TO/cnf7.py PATH/TO/four_lines_split_children.txt
python -I tools/anchors/anchor.py check cert12      # same, plus every file and tool hash
```

The script:
- reruns the record into a temp folder and compares it byte for byte with `record/`;
- builds and runs fl4enum (g++, or CXX);
- runs the children check.

It takes about 20 seconds. **Expected `RESULT` lines:**
- `outputs equal to the shipped ones 4 of 4; four-line cases 83: ... PENDING 0`;
- fl4enum: `surviving 58 (286 cases); survivors equal to the shipped list: True`;
- children: `child 1 ... True`, `child 2 ... 12376 of 12376: True`, `child 3: ... 187`, `child 4: ... equal: True`.

**Tamper tests** (on copies), all caught:
- a flipped answer, a failed check, a missing split piece and a SAT piece in the record inputs;
- a missing root, a failed root check, and a root pin swapped for a non-leader in the cnf7 source;
- a removed child-3 profile, a removed two-line entry, and a removed four-line case in the children check.

## Independent replay

On 2026-12-16 at 21:46 UTC, coolman-377 replayed the record for case01, case02 and case80-82 and it passed
(discussioncomment-20465609):
- all 16 recorded projections were recomputed from the omitted line and the retained order;
- the job ids were matched to the published UNSAT / LRAT_VERIFIED rows, including the 18 leader roots;
- the 58 survivors were confirmed equal to the 58 direct-only orbits.

The replay checks the mappings and the result records. It does not check the LRAT proofs, which are on our PC.

## What this is not

- **Not a Lean proof of 11ebbf1c29b3.** The hub needs Lean for each child; our proofs are LRAT checked by lrat-check.
- **Not a hub hand-in.** Children 1 to 4 are lizthegrey's split; we only supply evidence for them.
