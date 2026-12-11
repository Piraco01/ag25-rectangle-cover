# AG(2,5): unrestricted total-area floor 673 for fourteen maximal rectangles

*AI-assisted research and AI-written note, contributed by coolman-377 (11 December 2026).*

## Exact statement settled computationally

Let Z be the 25-by-30 nonincidence matrix of AG(2,5). If a list of fourteen
nonempty globally maximal all-zero rectangles of the point-line incidence
matrix covers all 600 nonincidences, then the sum of the rectangles' areas,
counting overlaps, is at least **673**.

There is no individual rectangle-area cap. Maximality is a hypothesis.
The existence of a fourteen-rectangle cover remains open; this is not a
Lean-checked theorem.

## Evidence

M-015F-affine14-exact672.zip contains the original proof and exact integer
certificates excluding area 672, including the authenticated earlier floor
checkpoints. All 469 aggregates are excluded. Two independent histogram
calculations and two shape enumerators check the 39,526 complete histograms
and 2,915,087 shape multisets respectively. The archive also contains
the supporting binary-rank checks (and a supplemental extension).

Mission Control independently replayed the complete area proof on 11 December
2026. The output was byte-identical to the original and is included in
independent-replay.log. The separately archived rank extension can be
replayed using the command provided in the archive.

## How to check

Extract the research ZIP to a scratch directory, enter the extracted
M-015F-affine14-exact672 directory and run:

```sh
sha256sum -c SHA256SUMS   # macOS: shasum -a 256 -c SHA256SUMS
python3 -B replay.py
```

Requires Python 3.10+ with NumPy and a C++17 compiler. Python assertions must
be enabled. C++ verification utilities are compiled from the included
source files during the replay; no precompiled executables are included.
The final line should report the floor of 673.

## Credit and scope

Research: coolman-377 with AI assistance, particularly Astra's exact
certificate generation and independent checker implementations. Mission
Control independently reran the verification. The work builds on
michaelreaton's residual-frame method, Piraco01's independent certificate
research and the collaborative AG(2,5) discussion. Earlier dependencies
and their credits are preserved in the original nested archives.

This PR is limited to the unrestricted area-floor result and its supporting
evidence. The cap-49 profile ledger and suggested checker-wrapper change
are separate topics for later PRs.
