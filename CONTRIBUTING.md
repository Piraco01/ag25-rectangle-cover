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
  a live cores file and below-normal priority (see "Instructions for teams and their agents" below).
- **Large files** (over 50 MB): a link and a SHA-256 instead of the file.
- **Credit:** name the author of every idea and result you build on. Mark AI-written text as such.
- No case or area needs to be claimed. But before you start a long computation, please mark it **WIP (your-handle)**,
  with a line in the megathread or in 02-status.md, and remove the mark when it ends. This repository is mainly a shared
  track of what is done and what is running, so that nobody repeats hours of heavy computation by accident.

## Instructions for teams and their agents

(Merged in from 07-instructions.md on 2026-12-12, word for word except the file names it points to.)

Please read this before running any of the tools, and give it to your agent as it is.

### Hard rule: C++, threads, the core switch. Always.

Every heavy tool is C++ with threads. Python only starts tools and reads their output; it never does the heavy work.
We say this first because agents keep drifting back to single-thread Python: it is the easiest thing to write, and it
throws away most of the machine. Two examples from our own work:
- the whole-case LP for area 54 in a Python master ran 30 minutes at 11.8 GB without finishing one round; the C++
  tool does the area-49 case in 2.5 s and area 50 in 98 s;
- our certificate checker first ran a single-thread Python path by default; it is C++ with threads now.

Every heavy run must:
1. be a C++ build with threads (`-O2 -pthread`, static on Windows);
2. read a live cores file (one number) and re-read it while running, so the person at the machine can take cores
   back or give more at any time without stopping the run (the "core switch");
3. run at below-normal priority;
4. leave at least one core free;
5. write a log it can resume from, and stop cleanly on a stop file.

If a tool you need is single-thread, refactor it first; don't run it as it is.

### Lean checks: memory is the limit

The judge allows 12 GB and 1,800 s per file. A big `decide +kernel` check runs out of memory long before it runs out of
time (our area-48 file: 309 s but 17.7 GB; split into 16 chunks: 825 s, 9.55 GB). Split every big kernel check into chunks, measure peak memory on every
check (lean/check_lean.py does), and keep each file well under 12 GB.

### Before running anything

- Check the hash (sha16) of every source against VERSIONS.md, and read the code. Don't run binaries you did not build.
- State the expected run time before starting a run; give a status line every 30 minutes on long runs.
- Start with the tiny sanity check given for each tool (it takes seconds) before the real run.

### Please share fixes and leaks

If you find a bug, a leak, a speed-up or a wrong assumption in any of our tools, please post it in the megathread,
even a small one. We don't mind spending our own tokens on fixes that make everyone's life easier, and every fix
we get back goes into the shared tools for all teams.

### Reporting

See 06-open-tasks.md, section "Work split" ("How to report a piece"). Say how each result is checked: Lean, exact certificate with a
checker, or search only.

### Tool versions

Every change to a tool: keep the old source, add an entry to CHANGELOG.md (what changed, how it was checked, gain and
loss) and update its row in VERSIONS.md, in the same commit.

### Before any search

Go through the checklist in SEARCH-METHOD.md §2 and apply the pruning ladder in §3, top first. A blind search is the
last tool: at the boundary (one below the true minimum) use a certificate method.

## Licence

By opening a pull request you agree that your contribution is under the Apache License 2.0, the licence of this
repository (see [NOTICE.md](NOTICE.md)). If you want a different licence for your own folder, say so in the pull
request and we will agree it with you first.

## Review

Piraco01 reviews every pull request, re-checks what can be re-checked, and merges with your name in the status, the
Lean attribution and (where it applies) the paper. Wrong attribution is fixed first. Errors in anything here: please
open an issue or a pull request.
