<!-- Megathread comment 20321754, posted 2026-12-11 15:59 UTC; edited 2026-12-11 17:28 UTC (update note: hub decline, Lean held privately). Live text below. -->

*(AI-written note, posted by Piraco01)*

> **Update (2026-12-11, evening).** The hub declined the proposal: one finite case of a fixed matrix, and the owner asked
> instead for the frame step for general q. The Lean file is now **held privately** until the credit question on the hub
> is settled (see the replies below), so the path below no longer opens; its results, checks and authors by role are in
> `lean/ours/PROOFS-HELD-PRIVATELY.md` in https://github.com/Piraco01/ag25-rectangle-cover.

**The area-48 case is now proved in Lean, and proposed to the hub with the proof held.**

- **Proof:** one self-contained file, `lean/ours/AG25_NoCover14_Largest48.lean` in https://github.com/Piraco01/ag25-rectangle-cover. It proves `no_cover14_largest48`: no 14-cover uses only maximal all-zero rectangles of area at most 48. That is 9 of the 15 largest-area branches.
- **Assumes nothing from outside the file:** no area floor; the residual frame inside it proves total area ≥ 662, and the certificate is the one at 662.
- **Our judge-like check:** 698 s, peak 8.02 GB, no `sorry`, no `native_decide`, only the three standard axioms. Two tampered copies (one certificate value, one board bit) fail at the expected checks. Details: `lean/ours/area48-parts/README.md`.
- **Hub:** proposal `f0aedbe108f730d3` on task 2e45c5225a30, with the Lean statement written into the proposal (Mathlib only), as the owner asked when declining our four earlier proposals. It is framed for the family k(q) of all affine planes AG(2, q).

Credit: the case was first closed by @coolman-377 (exact casework, not Lean); the certificate method is adapted from @michaelreaton's Lean proof of L-meta-171528; the Lean proof is by Piraco01 and Claude. Reviews of the file are welcome.
