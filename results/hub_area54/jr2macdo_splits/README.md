# Two certified splits in the hub's area-54 tree (by jr2macdo's team)

**Authors and roles.** The two Lean files are by **jr2macdo's team** (written by their Claude agent for the account
jr2macdo), handed in to the pnp hub as certified splits and passed by the hub's checker; posted in full in
[#222692, discussioncomment-20370661](https://github.com/open-goat/pequalnp-proofs/discussions/222692#discussioncomment-20370661)
(2026-12-13 18:46 UTC). **Piraco01 with Claude** compiled the data: copied the files byte for byte from that comment
(no change, so their hashes match the posted text), compiled them on our machine, and wrote this note. The tree's root,
AG25-COVER-AREA54 (hub task e69ce9fa40a1), was proposed by us; the splits below it are theirs.

| Hub piece | File | What the split does | sha256 (first 16) | Lines |
|---|---|---|---|---|
| d2ff8a4894d8 | Split_d2ff8a4894d8.lean | B fixed to {0, 10, 13, 19}; the remaining contradiction split by the area sum: exactly 508, or more than 508 | 269262d73b3414e0 | 231 |
| 02eebc7d36e4 | Split_02eebc7d36e4.lean | split by which rectangle gives the witness k < 6: k in {0, 1, 2}, k = 3, or k in {4, 5} | 7b0568ac001883f5 | 30 |

Each file proves that its children together imply the piece (the children themselves are separate hub tasks).

## Our compile (2026-12-13, check_lean.py in our Lean repo)

Lean v4.36.0 with Mathlib at fc4f59e5 (the pinned pequalnp-proofs project, the hub's pin), one core, with
`#print axioms` added for every top-level theorem:

| File | Errors | Warnings | sorry / native_decide / own axioms | Axioms used | Wall | Peak memory |
|---|---|---|---|---|---|---|
| Split_d2ff8a4894d8.lean | 0 | 1 (a linter suggestion at line 127: "Try this: intro hA hB M z a s box avoid") | none | only the permitted three | 341 s | 3.47 GB |
| Split_02eebc7d36e4.lean | 0 | 0 | none | only the permitted three | 27 s | 3.31 GB |

Both compile with no errors. Our own check script fails a file on any warning, so it marks the first one FAIL for the
linter suggestion alone; that is a style note, not an error in the proof. Full outputs: `*.check.txt`.
