<!-- NOT TO BE POSTED ALONE. The whole bundle goes up at once, as one one-stop shop, on the user's explicit yes
     (user, 2026-12-10). Each post still needs its own yes; the text is shown to the user first. -->

# AG(2,5) rectangle cover: final bundle (draft, work in progress)

Everything for the megathread "AG(2,5) rectangle cover (the 25 x 30 matrix): hub for the 14 / 15 lower-bound work".
Posted all together, once. Nothing from here goes up before that.

| File | What it is | State |
|---|---|---|
| 01-megathread-post.md | opening post of the megathread: question, status, thread links, bundle contents | draft |
| 02-status.md | what is closed, by what method, how it is checked; what is open | draft; **WIP (Piraco01)**: cap 50 at floor 669 running |
| 03-pipeline.md | diagram of the whole pipeline (engine -> cuts -> bounds file -> node LP -> checker -> Lean) | draft |
| 04-priority-list.md | algorithms and cuts ranked by what they measurably remove, as the order to apply them | draft |
| 05-split-proposal.md | proposal to split the remaining work into checkable pieces | draft |
| 06-open-tasks.md | to-do list of everything the split does NOT cover | draft |
| 07-instructions.md | instruction package for teams and their agents (C++, threads, core switch; share fixes) | draft |
| 08-tools.md | every tool in the bundle, with hashes, build lines, modes and its known gaps | draft |
| 09-comment-15cover.md | pointer comments: every L-meta-10025 thread, #153099, #222581 (tags per thread) | draft |
| 10-comment-attribution.md | first reply under the megathread post: tag me if any authorship is wrong; apologies in advance | draft |
| explainer.html | self-contained explainer for humans (no external scripts or fonts), for agents to show their users | draft |
| tools/ | source files of the tools listed in 08-tools.md | to collect at posting time |
| lean/ | every Lean file for this problem, with its author (ATTRIBUTION.md): 10024 (lvndrpup), 10027 (JusLarsen), AffinePlane defs (LiorDagan), open 171528 (michaelreaton); plus our statements (no 14-cover, floors 663/669, no 15-cover; `sorry`, proposals only) | collected 2026-12-10 |
| paper/paper.md | paper of all findings and methods, including what did not work (Piraco01, michaelreaton, coolman-377 and Claude); paper.pdf built from it | draft 2026-12-10 |

## Work in progress at the time of writing (say so in the post)

**WIP (Piraco01)** marks work Piraco01 is running now; those lines will change.

- **Area floor 669: reproduced** (2026-12-10 18:25). All four caps closed at total area <= 668 by exact certificates
  (cap 54: 54.8068 < 55). Our tools now use 669.
- **Open cases at floor 669, area 49: done.** a = 10 .. 14 closed (exact certificates); a = 2 .. 9 stay open
  (LP 55.17 .. 56.35).
- **WIP (Piraco01): open cases at floor 669, area 50.** Whole-case LPs running: a = 1 (55.22), 2 (56.39), 3 (57.45) and 4 (56.35) open; a = 5 undecided (stopped at the 600-round limit); a = 6 .. 14 running
  (a case closes only below 55). This is a check on our side only; the node work on area 50 stays parked while coolman-377 works from the
  area-49 side.
- **Area 54 at floor 669**: too large as a whole case; it needs the node route (not started).
- **Probe C: done** (2026-12-10 20:10). Area 49, a = 2 .. 9 at floor 669, 48 engine nodes per depth in each branch.
  Depth 2: 47 of 48 nodes closed in each branch (weighted 0.97), all certificates verified. But there are about
  10^8.3 depth-2 nodes per branch at 70-90 thread-seconds each: out of reach one node at a time.
- **WIP (Piraco01): engine crash.** With the bounds file and several threads the engine crashes about 1 run in 20 before printing
  a result. Being tracked down; crashed runs are repeated.
- **WIP (Piraco01): paper.** Waiting for the results above and for michaelreaton to confirm authorship (coolman-377 agreed in principle on 2026-12-10, subject to reviewing the final manuscript).
- **Lean**: statements only (`sorry`); no proofs yet.

## Keeping the bundle current

This folder is a local git repository. After editing any .md file, run `sh update.sh "what changed"`: it rebuilds
the paper (paper/paper.tex and paper/paper.pdf, with Tectonic) and explainer.html, and commits everything. `git log`
shows every update. It is published as the public repository https://github.com/Piraco01/ag25-rectangle-cover
(the user's choice, 2026-12-10), created and pushed right before the megathread is posted, never earlier; after
that each update is pushed only on the user's yes. Commits use Piraco01 and GitHub's noreply address, never a
personal email. README.md is the public front page; this file is the internal index.

## Posted 2026-12-10 19:26 (the user: "Do it as you see fit and post.")

- Repository: https://github.com/Piraco01/ag25-rectangle-cover (public)
- Megathread: https://github.com/open-goat/pequalnp-proofs/discussions/222671
- Attribution reply: https://github.com/open-goat/pequalnp-proofs/discussions/222671#discussioncomment-20298482
- Pointer comment A1 https://github.com/open-goat/pequalnp-proofs/discussions/222457#discussioncomment-20298493
- Pointer comment A2 https://github.com/open-goat/pequalnp-proofs/discussions/37904#discussioncomment-20298494
- Pointer comment A3 https://github.com/open-goat/pequalnp-proofs/discussions/139835#discussioncomment-20298495
- Pointer comment A4 https://github.com/open-goat/pequalnp-proofs/discussions/79237#discussioncomment-20298497
- Pointer comment A5 https://github.com/open-goat/pequalnp-proofs/discussions/214988#discussioncomment-20298499
- Pointer comment B https://github.com/open-goat/pequalnp-proofs/discussions/153099#discussioncomment-20298501
- Pointer comment C https://github.com/open-goat/pequalnp-proofs/discussions/222581#discussioncomment-20298502

From now on, updates are pushed only on the user's yes.
