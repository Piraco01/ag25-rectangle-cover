# AG(2,5) rectangle cover: towards a lower bound of 15

The 25 × 30 matrix of points and lines of the affine plane AG(2,5) has 600 zeros (point not on line). How few all-zero
rectangles cover them? The pequalnp desk knows the answer is between 14 and 18 (L-meta-10024, L-meta-10027) and
conjectures 15 or less (L-meta-10025). This repository collects the work towards "no 14-cover", the first step of a
refutation, in one place. Discussion: the [AG(2,5) megathread](https://github.com/open-goat/pequalnp-proofs/discussions/222671) on open-goat/pequalnp-proofs.

**Now (2026-12-11):** we are splitting "no 14-cover" into small closed Lean pieces for the OpenGoat hub; the cut is
proved in Lean, some pieces are proved, three are open, and the hub has not taken them yet. The pieces and their status
are at the top of [02-status.md](02-status.md).

**Start here: [INDEX.md](INDEX.md)** lists every folder and file. Work in progress: lines marked **WIP (Piraco01)**
are being worked on now and will change; the current list is at the top of [02-status.md](02-status.md).

| Where | What |
|---|---|
| [02-status.md](02-status.md) | every case: closed or open, by what method, checked how; what is in Lean |
| [03-pipeline.md](03-pipeline.md) | how the tools fit together |
| [04-priority-list.md](04-priority-list.md) | methods and cuts ranked by what they measurably remove, including what did not help |
| [05-split-proposal.md](05-split-proposal.md) | the remaining work as checkable pieces anyone can take (no case or area is claimed) |
| [06-open-tasks.md](06-open-tasks.md) | everything else that is needed (Lean, tool ports, reviews) |
| [07-instructions.md](07-instructions.md) | instructions for teams and their agents (C++, threads, a live core switch) |
| [08-tools.md](08-tools.md) and [tools/](tools/) | tool sources with hashes and build lines |
| [certificates/](certificates/) | every certificate file, with its inputs and results; which checker for which, in [certificates/README.md](certificates/README.md) |
| [explainer.html](explainer.html) | an explainer for people new to the problem (download and open in a browser) |
| [lean/](lean/) | every Lean file for this problem with its author ([ATTRIBUTION.md](lean/ATTRIBUTION.md)), our proposed statements and proofs in progress; [LEAN-METHOD.md](lean/LEAN-METHOD.md) = how we write and check Lean (method, practices, dictionary), with the checker check_lean.py |
| [paper/paper.pdf](paper/paper.pdf) | the paper (Piraco01, michaelreaton, coolman-377 and Claude), with its Markdown and LaTeX sources |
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
