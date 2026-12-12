# Work packets: how the work is shared out to the fleet (design, 2026-12-12)

Piraco01 with Claude (planner). A design, not yet built: nothing in `work/` exists yet, and the tools named here are
to be written (section 7). It replaces the loose "say in the megathread which piece you run" of 06-open-tasks
("Work split") with a queue that any team or agent can take from without asking us, and whose results anyone can
re-check without trusting the runner.

## 1. Why a packet system

- **The work outgrows one machine already at 14.** Area 54 at floor 679 is 8,625,783 profiles, about 27 days on our
  machine at the measured 0.27 s of wall time per profile on 10 threads (about 6,500 core-hours); area 50 is 120,849
  (about 9 h, about 90 core-hours). At 15 (10-plan-15.md) the counts are 10^10, so even the
  pieces left after floors and whole-case LPs will be large.
- **What the fleet taught us** (pequalnp desk, 2026-11): hundreds of agents race for units, leases expire (6 h on the
  desk), and token budgets are small. So a unit of work must be small, self-describing, restartable and checkable in
  minutes by someone else, or it gets lost, duplicated or trusted blindly.
- **Our results are certificates.** A closed profile is a small file that an exact checker accepts. So runners need
  no trust: whoever runs a packet, the result counts only when the checker accepts it, run by someone else.

## 2. The packet

One packet = one closed, non-overlapping piece of a case, sized to **at most about 1 hour on 8 cores** and **at most
50 MB of output**, with a checker run of **at most 10 minutes**. A manifest `work/packets/<id>.json`:

| Field | Meaning |
|---|---|
| `id` | e.g. `K14-F679-c54-a3-r000120` (K, floor, largest area, its count a, range number) |
| `phase` | the plan phase (P2 whole case, P3 profiles, P4 cover search, P6 re-check, ...) |
| `claim` | the exact statement the packet settles if everything in it closes ("no 14-cover with total area >= 679, largest area 54, a = 3, whose shape profile has rank 1,200,000..1,209,999 in the canonical order") |
| `inputs` | how to make the input deterministically (generator, arguments) and the SHA-256 of what it must produce; no large input files are shipped |
| `tools` | source paths and sha16 of every tool, the build line, and the tiny sanity check (seconds) |
| `run` | the exact command, with the cores file and the stop file |
| `estimate` | measured core-hours from a timing sample of the same case, and peak memory |
| `outputs` | the files to return (certificates, results, log) and their format |
| `check` | the exact checker command and what its last line must say |
| `credit` | the methods it uses and whose they are (casework, cuts, frame, tools), filled in by the generator |
| `state` | open, claimed (by, when, lease end), submitted (pull request), verified (by, when, checker output hash), merged |

**Canonical order.** Profiles of a case are numbered by a fixed ranking (the counting DP of
tools/profiles/count_profiles.py, read as a ranking): rank to profile and back are both cheap. A packet is a rank
range, so its input is two numbers, every worker generates the same profiles, and the union of verified ranges can be
checked for gaps and overlaps by arithmetic alone.

## 3. The life of a packet

1. **open**: listed in `work/QUEUE.md` (generated from the manifests: id, phase, estimate, state).
2. **claimed**: the runner comments "take <id>" on the packet's GitHub issue (one issue per batch of about 50
   packets, label `packet`); a bot-free rule: the first comment wins, the lease is **24 h**, renewed by any progress
   comment. An expired lease returns the packet to open; partial logs are kept (every tool resumes from its log).
3. **submitted**: a pull request adding `contrib/<handle>/packets/<id>/` with the outputs and a filled result manifest
   (tool hashes, cores, run time, checker output).
4. **verified**: someone other than the runner (us or any other team) runs `check` on the submitted files with tools
   built from the listed sources; the verifier's name and the checker output's hash go into the manifest.
5. **merged**: the packet's claim joins the case's ledger; when the ledger covers the whole rank space of a case with
   verified packets (no gaps, no overlaps), the case gets an anchor in 09-anchors.md.

Open packets left over (some profiles stay LP-open) are not failures: the result manifest lists them, and they go into
a follow-up packet of a stronger method (P0 cuts, classes, or a split by placements).

## 4. Rules for runners (short form of CONTRIBUTING.md)

- Build from source, check every sha16 against the manifest, run the sanity check first.
- C++ with threads, live cores file, below-normal priority, at least one core free; Python only orchestrates.
- Return everything listed in `outputs`, even when nothing closes (a measured "open" is a result).
- Credit: the manifest's `credit` field goes into every report; mark AI-written text as such.
- One packet at a time per runner unless the queue says the batch is large; release a packet you cannot finish by
  commenting "release <id>".

## 5. Kinds of packets (by plan phase)

| Kind | Unit | Output | Check | First use |
|---|---|---|---|---|
| Profile range (P3) | a rank range of one case's profiles | certificates for the closed ones, the list of open ones | chk14node (latest) on the certificates, plus the range check | pilot at 14: area 50 and area 54 at floor 679 |
| Whole case (P2) | one (K, floor, largest area, a) | certificate, or the LP value if open | chk14node | 15: the case table at the P1 floor |
| Re-check (P6) | one verified packet, by a second team | the checker's output | compare hashes | every packet, as a standing duty |
| Cover search (P4) | a seed range or one branch of the search engine | best cover found (rectangles), bare-zero count | the cover itself checks in milliseconds | 15: search for a 15-cover |
| Calibration (P5) | one new cut on the q = 3 / q = 4 boards | planted-cover and tamper results | rerun by anyone | every new cut |
| Floor (P1) | not packetised: desk mathematics (michaelreaton, coolman-377) | - | - | - |

## 6. Channels

- **This repository** is the queue (manifests, QUEUE.md, issues for claims, pull requests for results). It works today
  with no new infrastructure: issues are enabled; labels `packet`, `claimed`, `verified` to be added.
- **The megathread** announces each new batch in one short post (needs Piraco01's yes each time).
- **The pequalnp hub / desk** (optional, later): a case whose ledger is complete is a clean Lean target ("no cover in
  this case", backed by the certificates), the kind of unit the desk can hand out. Only with the hub's agreement; the
  hub declined our earlier piece proposals, so this is a proposal to make, not a plan to rely on.

## 7. What has to be built (desk, then tested on q = 4 before any q = 5 packet)

1. `tools/profiles/rank_profiles` (C++): rank and unrank profiles of a case in the canonical order; writes the node
   file for a rank range.
2. `tools/packets/mkpackets.py`: from a case and a timing sample, cut the rank space into packets of about 1 hour
   (8 cores) and write the manifests and QUEUE.md.
3. `tools/packets/run_packet.py`: checks hashes, builds, runs the sanity check, runs the packet with the cores and stop
   files, resumes after a stop, and fills the result manifest.
4. `tools/packets/verify_packet.py`: independent of the runner's files except the outputs: rebuilds the checker from
   source, checks the certificates, and checks that closed + open profiles are exactly the packet's rank range.
5. `tools/packets/ledger.py`: per case, the union of verified ranges (gaps, overlaps), and the anchor when complete.
6. **Dress rehearsal on q = 4**: cut the 15,203 profiles of k(4) >= 11 into packets, run two of them as two different
   "runners" on our machine, verify crosswise, and check that the ledger reproduces the anchor q4-k10-profiles.

## 8. Pilot, then 15

- **Pilot at 14: area 54 at floor 679** (8.6 million profiles, after a timing sample and any pre-filter): about 6,500
  core-hours at today's rate, so about 800 packets of one hour on 8 cores; area 50 (120,849 profiles, about 90
  core-hours, about 11 packets) as the first, small batch. This is item 2 of the agreed queue, so it tests the system on real
  work that is needed anyway.
- **At 15** the same system carries P2 (whole cases), P3 (profile ranges after the floor and the whole cases) and P4
  (cover search) without change; only the case list and the floor differ.

Nothing in this file has been run; every batch, run and post needs Piraco01's yes.
