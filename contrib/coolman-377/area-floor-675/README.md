# Unrestricted area floor 675 (AG(2,5), fourteen maximal rectangles)

Contribution by coolman-377, AI-assisted (GPT-6.2 Astra generated the
area-674 proof and certificates; GPT-6.2 Sol independently reviewed and
replayed them). Builds on the shared AG(2,5) work by michaelreaton,
Piraco01 and other contributors; see prior contribution and nested
predecessor for detailed mathematical dependencies and attribution.

## Exact statement

If fourteen inclusion-maximal nonincidence rectangles cover all 600
nonincidence cells of the full 25-point, 30-line affine plane AG(2,5),
the sum of their rectangle areas, counting overlaps, is at least 675.

This is an unrestricted total-area bound, not a restriction on the
largest rectangle shape. It does not exclude every 14-cover, and
attainment of area 675 is open at this verified milestone. No Lean
formalization is claimed.

## Verification

The unchanged exact674 release includes the exact673 predecessor,
which proves floor 674 and the cross-area shape table. All external,
internal and predecessor checksums were checked; the predecessor
archive is byte-identical to the one already verified.

In the area-674 calculation all 494 aggregates and 2,042,987
histograms are ruled out. The two exact grouping implementations agree
on all 14,811 post-singleton histograms. The final 78 pass to the
geometric test and all are excluded, with minimum integer margin 4.
A separate proof uses 30 shared pairs of integer inequalities; a
parameterized grouped verifier covers the entire histogram universe
in 21,152 terminal checks. All three routes reconcile.

Replay commands (from this directory):
    shasum -a 256 -c SHA256SUMS
    unzip M-015F-affine14-exact674.zip
    cd M-015F-affine14-exact674
    shasum -a 256 -c SHA256SUMS
    python3 -B replay.py

Python 3.10+, NumPy and a C++17 compiler, with assertions enabled.
Alternatively, 'python3 -B verify.py 674' uses only stdlib Python and
a C++17 compiler to verify the independent integer-inequality proof.
No predecessor searches, catalog enumerations, solver oracle, network
or paid services are needed. The independent replay log matches the
release's archived log byte-for-byte.

## Dependencies and scope

The proof uses the exact673 geometric pair-inventory table and the
nested exact672 binary rank lemma, which forbids rank <=14 after at
most 20 nonincidence toggles. The release authenticates the previous
archive without rerunning it.

External release SHA256:
b65fa6e17d9db676ec4bd26d9c40388237005a49da232bfc40acd9d83ad92b00

The update supersedes floor 673 from PR #1, without altering that
contribution or claiming that any other open branch is solved.
