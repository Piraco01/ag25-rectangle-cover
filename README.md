# AG(2,5) rectangle cover: towards a lower bound of 15

The 25 × 30 matrix of points and lines of the affine plane AG(2,5) has 600 zeros (point not on line). How few all-zero
rectangles cover them? The pequalnp desk knows the answer is between 14 and 18 (L-meta-10024, L-meta-10027) and
conjectures 15 or less (L-meta-10025). This repository collects the work towards "no 14-cover", the first step of a
refutation, in one place. Discussion: the [AG(2,5) megathread](https://github.com/open-goat/pequalnp-proofs/discussions/222671) on open-goat/pequalnp-proofs.

**Now (2026-12-22).** The hub has certified that between 14 and 18 rectangles are needed. "No 14-cover" is still open;
split by the area of the largest rectangle, it stands like this:

| Largest rectangle | State |
|---|---|
| 48 or less | closed, proved in Lean (held privately) |
| 49 | closed by coolman-377's area floors |
| 50 | open: 1,801 of 11,019 shape profiles left, all with total area 688 or more (710 of the closed ones rest on a hub lemma accepted by quorum, whose in-house re-run by the hub is not recorded yet) |
| 54 | open: split into pieces on the hub (task e69ce9fa40a1), one top piece left |

The best area floor is 687 (coolman-377): fourteen rectangles that cover everything have total area at least 687. We are
checking the last step of that floor, the exclusion of total area 686, with our own programs. The rank bounds, the first
screen, the grouping and the geometric inputs agree; the priced stages are still to do. For total area 687 our search
shows that 23 or 25 cells covered an even number of times are impossible, pending an independent replay
(results/area687_rank_1222). Details, sources and what is not
checked: the top of [02-status.md](02-status.md).

**Start here: [INDEX.md](INDEX.md)** lists every folder and file. Work in progress: lines marked **WIP (Piraco01)**
are being worked on now and will change; the current list is at the top of [02-status.md](02-status.md).

| Where | What |
|---|---|
| [02-status.md](02-status.md) | every case: closed or open, by what method, checked how; what is in Lean |
| [06-open-tasks.md](06-open-tasks.md) | the work split (the remaining work as checkable pieces anyone can take; no case or area is claimed) and everything else that is needed (Lean, tool ports, reviews) |
| [CONTRIBUTING.md](CONTRIBUTING.md) | how to contribute, and the instructions for teams and their agents (C++, threads, a live core switch) |
| [VERSIONS.md](VERSIONS.md), [CHANGELOG.md](CHANGELOG.md), [tools/](tools/) | every tool: version in use, source hash, role, usage, sanity check, build lines; what changed in each version; the sources |
| [CUTS.md](CUTS.md) | **every cut tried on the profile route**: what works, what does not, what is untried, with origin and evidence |
| [SEARCH-METHOD.md](SEARCH-METHOD.md) | how we search: checklist before any run, pruning ladder, when not to search, mistakes and their rules, the pipeline (diagram), methods ranked by what they measurably remove |
| [09-anchors.md](09-anchors.md) and [anchors/](anchors/) | anchors: saved results with hashes and a check command; re-check without re-running |
| [certificates/](certificates/) | every certificate file, with its inputs and results; which checker for which, in [certificates/README.md](certificates/README.md) |
| [results/](results/) | one folder per result, each with a README; listed with one line each in [INDEX.md](INDEX.md) |
| [explainer.html](explainer.html) | an explainer for people new to the problem (download and open in a browser) |
| [lean/](lean/) | every Lean file for this problem with its author ([ATTRIBUTION.md](lean/ATTRIBUTION.md)), our proposed statements and proofs in progress; [LEAN-METHOD.md](lean/LEAN-METHOD.md) = how we write and check Lean (method, practices, dictionary), with the checker check_lean.py |
| [paper/paper.pdf](paper/paper.pdf) | the paper, **draft of 12 December**, not yet updated with later results (Piraco01, michaelreaton, coolman-377 and Claude), with its Markdown and LaTeX sources |
| [maths/](maths/) | the derivation of the frame constants and score bounds every certificate uses |
| [contrib/](contrib/) | contributions from others, each in its own folder (coolman-377's area floors 673, 675 and 676) |
| [posts/](posts/) | the texts of the megathread post, its comments and the hub proposals, with the posting log |

Credit: the area floors and the case split rest on the work of michaelreaton and coolman-377; every result is
credited to its author in the status, the Lean attribution and the paper. If anything is attributed wrongly, please say
so in the megathread and it will be corrected.

Contributions are welcome as pull requests to this repository: see [CONTRIBUTING.md](CONTRIBUTING.md). Questions and
discussion go to the megathread.

Licence: Apache License 2.0 ([LICENSE](LICENSE)), with the exceptions in [NOTICE.md](NOTICE.md) (the tools adapted from
michaelreaton's toolkit wait for michaelreaton's agreement; the paper's licence is agreed by its authors when final).
