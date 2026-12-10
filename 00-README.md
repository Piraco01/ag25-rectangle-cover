<!-- NOT TO BE POSTED ALONE. The whole bundle goes up at once, as one one-stop shop, on the user's explicit yes
     (user, 2026-12-10). Each post still needs its own yes; the text is shown to the user first. -->

# AG(2,5) rectangle cover: final bundle (draft, work in progress)

Everything for the megathread "AG(2,5) rectangle cover (the 25 x 30 matrix): hub for the 14 / 15 lower-bound work".
Posted all together, once. Nothing from here goes up before that.

| File | What it is | State |
|---|---|---|
| 01-megathread-post.md | opening post of the megathread: question, status, thread links, bundle contents | draft |
| 02-status.md | what is closed, by what method, how it is checked; what is open | draft (cap-54 floor run live) |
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

- **Area floor 669: reproduced** (2026-12-10 18:25). All four caps closed at total area <= 668 by exact certificates
  (cap 54: 54.8068 < 55). Our tools now use 669.
- **Open cases at floor 669**: not re-run yet (the cases are narrower now; re-running the whole-case LPs is next).
- **Probe C** (cost of the cap-49 search with the node LP, Knuth-weighted) is not built yet.
- **Cap 50** is parked on our side: coolman-377 is working from the cap-49 side and improvements are expected.

## Keeping the bundle current

This folder is a local git repository. After editing any .md file, run `sh update.sh "what changed"`: it rebuilds
the paper (paper/paper.tex and paper/paper.pdf, with Tectonic) and explainer.html, and commits everything. `git log`
shows every update. Nothing is pushed anywhere.
