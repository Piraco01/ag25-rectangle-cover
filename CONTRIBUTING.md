# Contributing

Anyone who enjoys this puzzle is welcome. Discussion happens in the
[AG(2,5) megathread](https://github.com/open-goat/pequalnp-proofs/discussions/222671); this repository holds the files.

## How

1. Fork the repository and open a **pull request**, one topic per pull request (a closed case, a tool, a fix, a
   correction).
2. Put your own material in `contrib/<your-github-handle>/` if you want to keep it as your own folder, or edit the shared
   files directly (status, tools, certificates) for corrections and updates.
3. Say in the pull request what it adds, who did it, and how to check it.

## What a pull request should contain

- **Results:** the certificate or proof files, the exact statement they settle, and the command that checks them.
  Computational results and Lean-checked theorems are labelled as such. We re-check certificates with our own checkers
  where the format allows and say in the status which checks were done.
- **Tools:** sources only (no binaries), with a build line and a tiny sanity check. Heavy tools must be C++ with threads,
  a live cores file and below-normal priority (see [07-instructions.md](07-instructions.md)).
- **Large files** (over 50 MB): a link and a SHA-256 instead of the file.
- **Credit:** name the author of every idea and result you build on. Mark AI-written text as such.
- No case or area needs to be claimed. But before you start a long computation, please mark it **WIP (your-handle)**,
  with a line in the megathread or in 02-status.md, and remove the mark when it ends. This repository is mainly a shared
  track of what is done and what is running, so that nobody repeats hours of heavy computation by accident.

## Licence

By opening a pull request you agree that your contribution is under the Apache License 2.0, the licence of this
repository (see [NOTICE.md](NOTICE.md)). If you want a different licence for your own folder, say so in the pull
request and we will agree it with you first.

## Review

Piraco01 reviews every pull request, re-checks what can be re-checked, and merges with your name in the status, the
Lean attribution and (where it applies) the paper. Wrong attribution is fixed first. Errors in anything here: please
open an issue or a pull request.
