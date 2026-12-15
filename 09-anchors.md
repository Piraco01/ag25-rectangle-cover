# Anchors: save states, so a result is never re-run to be checked

(Piraco01 with Claude, 2026-12-12; the user asked for it: "I just don't want to re-run the whole tree if you need something
validated at the end.")

## The idea

A search or LP run is expensive; checking its certificates is cheap. So every finished piece of work is saved as an
**anchor**: the files it produced, the hashes of those files and of the tools, the claim it supports, and one **check
command** that re-verifies the claim from the saved files alone (an exact checker over the saved certificates, then a
recount). The check's result line is recorded when the anchor is made. Later, anyone can confirm the anchor by running
its check: same hashes and the same result line means the result stands, without running the engine or an LP again.

Anchors can rest on other anchors (**parents**). An end-to-end check walks the chain of anchors, never the tree.

| Step | What is saved | What a later check does | Cost |
|---|---|---|---|
| engine sample (export) | the node list and its Knuth weights | hash only (the export is seed-deterministic) | none |
| node LPs | the node file and one certificate per closed node | chk14node on every certificate, recount closed nodes | seconds |
| shortcut store | every node LP result by canonical key, with its certificate | chk14node on every stored closure | seconds |
| whole-case / floor results | case file and certificate | chk14node | seconds |

## Rules

1. A result counts only if its anchor checks: every hash matches and the check gives the recorded result line.
2. The check never solves anything: it reads certificates and recomputes the bound exactly. Open results are recorded
   but are never a claim.
3. Anchors are never edited. A new run gives a new anchor (or a new snapshot of the store), with the old one as parent.
4. Every tool change is listed in CHANGELOG.md / VERSIONS.md; an anchor records the tool hashes it was made with.
5. A tampered file must make the check fail (tested: one edited multiplier in floor670 -> "HASH DIFFERS" and "closed 2,
   not verified 1").

## The shortcut store (save states inside a run)

`tools/probeC/store/`: each node LP gets a canonical key (the case, the fixed shape counts, and the multiset of (shapes
through v, bare count of v) over points and over lines; labels do not matter, so equal keys are the same LP). Before
solving a node, the driver looks up its key: a stored closure is copied with the node's own id and fixed rectangles
and re-checked exactly by chk14node; only nodes with no verified reuse are solved, and their results go back into the
store. Snapshots of the store are anchors (`anchors/probeC-store/`).

## Commands

```
python -I tools/anchors/anchor.py list                      # every anchor and its claim
python -I tools/anchors/anchor.py check probeC-depth3       # re-verify one anchor and its parents
python -I tools/anchors/anchor.py make NAME --claim TEXT --file F ... --tool T ... [--parent P ...] --check "CMD"
```

The check commands need the built checker (`chk14node.exe`; build line in VERSIONS.md); set `ANCHOR_BIN` to its
folder. `{PY}` and `{BIN}` in a check command stand for the Python interpreter and that folder.

## Anchors so far

| Anchor | Claim | Check |
|---|---|---|
| floor669-cap54 | largest area 54 closed at total area exactly 669 | chk14node on the certificate |
| floor670 (parent floor669-cap54) | no 14-cover with total area exactly 669, so the floor is 670 | chk14node on the certificate |
| probeC-depth1-2 | Probe C depths 1 and 2 (2026-12-10) | validate_probeC.py (chk14node + recount) |
| probeC-depth3 (parent probeC-depth1-2) | Probe C depth 3: every sampled node closed | validate_probeC.py |
| area50-even2122 | largest area 50, floor 687: 62 of the 2,574 open profiles closed with the even-cell row at 21 / 22 by area parity (premise 873472d9c326); 2,512 open | chk14node v13 on results/area50_even2122/even2122.certs.gz |
| three-lines-k12-p13 | three parallel lines: profile (0,1,1,2,3,2,3) has no 12-cover; 961 split pieces (tl3sat v3, lizthegrey's split and symmetry method), each UNSAT with an LRAT proof accepted by lrat-check | `verify_split.py tl3sat.exe s13.jobs <results> regen` on a rerun, or compare each regenerated CNF and rerun proof with results/three_lines_k12/s13_certificates.csv (proofs deterministic) |
| three-lines-k12-p09 | three parallel lines: profile (0,0,1,4,2,3,2) has no 12-cover; 961 split pieces (tl3sat v3), each UNSAT with an LRAT proof accepted by lrat-check | as three-lines-k12-p13, with s09.jobs and s09_certificates.csv |
| three-lines-k12-p06 | three parallel lines: (0,0,1,3,2,3,3) has no 12-cover; 961 v3 pieces, LRAT verified | as three-lines-k12-p13, with s06.jobs and s06_certificates.csv |
| three-lines-k12-p14 | three parallel lines: (0,1,1,3,3,2,2) has no 12-cover; 961 v3 pieces, LRAT verified | as three-lines-k12-p13, with s14.jobs and s14_certificates.csv |
| three-lines-k12-p07 | three parallel lines: (0,0,1,3,3,3,2) has no 12-cover; 961 v3 pieces, LRAT verified | as three-lines-k12-p13, with s07.jobs and s07_certificates.csv |
| three-lines-k12-p08 | three parallel lines: (0,0,1,4,2,2,3) has no 12-cover; 961 v3 pieces, LRAT verified | as three-lines-k12-p13, with s08.jobs and s08_certificates.csv |
| three-lines-k12-p05 | three parallel lines: (0,0,1,3,2,2,4) has no 12-cover; 961 v3 pieces, LRAT verified | as three-lines-k12-p13, with s05.jobs and s05_certificates.csv |
| two-lines-118 | two parallel lines: profile (1,1,8) (types 1, 2, 12) has no 10-cover; one LRAT proof, accepted by lrat-check (lizthegrey's two-line rule, the case coolman-377 flagged; our encoder tl3sat v2) | regenerate the CNF with `tl3sat cnf 2 10 1,1,8` and compare with results/two_lines_118/certificate.csv; then lrat-check on proofs/p118.lrat.gz unpacked: c VERIFIED |
| three-lines-k11 | three parallel lines need 12 rectangles: all 2,290 S3 orbits of type profiles at K = 11 UNSAT, one LRAT proof each, all accepted by lrat-check (lizthegrey's question; our encoder tl3sat v1) | regenerate CNFs with tl3sat and compare cnf_sha256 in results/three_lines_k11/k11_certificates.csv; proofs: rerun the batch (deterministic) and compare lrat_sha256, or check the kept proofs with lrat-check |
| probeC-store | the shortcut store snapshot, every closure re-checked | check_store.py |
| q4-k11 | k(4) = 11 on the order-4 board (two programs agree; no exact certificate for the lower bound) | q4anchor_check.py |
| b49-cuts669 (parent b49-cap669) | largest area 49, floor 669: 17 more profiles closed with coolman-377's degree rule and saturated-pair cut; 33 open | chk14node v6 on the gzipped certificates |
| b49-cap669 (parent b49-profiles-669) | largest area 49, floor 669: 111 of the 161 open profiles closed with coolman-377's local count caps; 50 open | chk14node v4 on the gzipped certificates |
| q4-k10-profiles (parent q4-k11) | order-4 board: no 10-cover; all 15,203 shape profiles closed and verified exactly (coolman-377's casework and caps, michaelreaton's frame for general q); with the 11-cover k(4) = 11 | chk14node v4 board=4 on the certificates, then q4complete.py |
| b49-profiles-669 (parent floor669-cap54) | largest area 49, a = 2..9, floor 669: 8,486 of 8,647 shape profiles closed (coolman-377's casework, michaelreaton's LP) | chk14node v2 on the gzipped certificates (chk_result_v2.py) |
