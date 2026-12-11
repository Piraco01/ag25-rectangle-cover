# Licence notes

This repository is a dossier: it documents the work on the AG(2,5) rectangle-cover problem so that anyone can follow,
check and continue it, from where it stands now to a proof. Its own content is under the **Apache License 2.0**
(see [LICENSE](LICENSE)), the same licence as open-goat/pequalnp-proofs, with the exceptions below.

Copyright 2026 Piraco01 and the contributors named in each file and in the git history.

## Exceptions

1. **Tools adapted from michaelreaton's toolkit (licence pending).** The profile LP and the certificate format are
   michaelreaton's design; our code for them was adapted from michaelreaton's toolkit, which states no licence. These
   files are shared so that every result can be checked and reproduced; their licence waits for michaelreaton's
   agreement, and at michaelreaton's request we will change their licence, change them or remove them:
   `tools/search/frame14/nodelp.cpp`, `price14.cpp`, `lp14.py`, `lp14mt.py`, `chk14.cpp`, `chk14node.cpp`; `cert14.py` (ours) builds on lp14.
2. **Lean files from open-goat/pequalnp-proofs** (`lean/desk/`, `lean/open_pr/`): copied unchanged under that
   repository's Apache License 2.0 ([lean/LICENSE-pequalnp-proofs.txt](lean/LICENSE-pequalnp-proofs.txt)); the
   authors are listed in [lean/ATTRIBUTION.md](lean/ATTRIBUTION.md).
3. **The paper** (`paper/`): written with co-authors whose authorship is still being confirmed. Its licence will be
   agreed by all authors when it is final; until then it is shared for reading, checking and comment.
4. **Results of others** (for example coolman-377's and michaelreaton's area floors and case closures) are quoted with
   credit and remain their authors' work.

HiGHS (MIT licence) is not included; `tools/highs_build/CMakeLists.txt` is our own build file for it.
