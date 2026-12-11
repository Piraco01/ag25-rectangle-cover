# Unrestricted area floor 676 (AG(2,5), fourteen maximal rectangles)

Contribution by coolman-377, AI-assisted (GPT-6.2 Astra generated the
area-675 proof and certificates; GPT-6.2 Sol independently reviewed and
replayed them). Builds on PR #2 (floor 675) and the shared AG(2,5)
work by michaelreaton, Piraco01 and other contributors. See the nested
predecessors for detailed mathematical dependencies and attribution.

## Exact statement

If fourteen inclusion-maximal nonincidence rectangles cover all 600
nonincidence cells of the full 25-point, 30-line affine plane AG(2,5),
the sum of their rectangle areas, counting overlaps, is at least 676.

All maximal rectangle shapes are allowed. This does not exclude every
14-cover; attainment of 676 remains open. No Lean formalization is
claimed.

## Verification

The unchanged exact675 release includes the authenticated exact674
predecessor and the original Mission Control frontier. Both embedded
inputs matched the independently checked originals byte-for-byte.

At area 675, all 507 aggregates and 2,270,754 excess histograms are
excluded. Transferring the previous 30 integer inequality pairs
excludes 2,270,006 histograms. A new single pair, using a rank-preserving
constant-component gain of 5/3, excludes the remaining 748: 423 by
negative overlap slack and 325 by the geometric bound (smallest
positive margin 1). A separate exact-grouping proof agrees on every
remaining case. All six replay stages passed independently, matching
the release replay log byte-for-byte.

Replay commands (from this directory):
    shasum -a 256 -c SHA256SUMS
    unzip M-015F-affine14-exact675.zip
    cd M-015F-affine14-exact675
    shasum -a 256 -c SHA256SUMS
    python3 -B replay.py

Python 3.10+, NumPy and a C++17 compiler, with assertions enabled.
Alternatively, 'python3 -B certificate_check.py' verifies the compact
integer-inequality proof using only standard-library Python and a
C++17 compiler. The predecessor archives are authenticated and their
verified data reused. No predecessor searches, catalog enumerations,
solver oracle, network or paid services are needed.

Release SHA256:
0e77193a2a0f5daaa75d33f7426aa0cb706dfe8160af3f0555f2f2c728d71eb1

## Dependencies and scope

The new proof uses the prior geometric pair-inventory envelope, the
binary-rank robustness lemma through twenty nonincidence toggles,
the earlier singleton spectral bounds and the authenticated floor-675
proof. It adds a rank-preserving transformation of the constant
component shared across each entire shore, covered by the same rank-14
spectral lower bound. See PROOF.md in the release.

This contribution supersedes the area lower bound in PR #2 without
altering either previous contribution. No claim is made about closure
of total area 676 or any other open branch.
