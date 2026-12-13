# Compression ideas that cut nodes (queued; estimate first, then measure)

*The user's idea (2026-12-13: "compression techniques?? Things that gzip uses"). Copied from our working ideas
list (Idea 42). None has run yet; each needs the user's yes, an estimate first, and must leave something the
independent checker can verify. Credits inside: canonical augmentation (McKay), ZDDs (Minato, Knuth), symmetric
search on this problem (motoki317, #37904).*


The gzip ideas (do not store a repeat; keep a dictionary of what was seen; short codes for common patterns; lossy
coarse versions) each have a search-side twin. Storage compression itself cuts no nodes. Every pruning rule below must
leave something the independent checker can verify (for a table hit: the reference to the closed set's certificate
and a checkable proof that the two sets are equivalent).

A. Do not search a repeat (back-references)
1. Canonical forms by symmetry: done at the root and in the symmetric route's orbit model. Extension: isomorph
   rejection at every level of the tree (canonical augmentation, McKay), not only at the anchor.
2. Transposition table: hash of the canonical form of the uncovered-zero set (plus rectangles left); a set closed
   once is closed wherever it reappears. Measure first: repeat rate in the cone 15 / 16 trees.
3. Subsumption table: if a closed node's uncovered set is contained in the new node's uncovered set and the new node
   has no more rectangles left, the new node is closed too. Generalises the orbit dominance of symv2.
4. Nogood learning in the tree (CDCL-style): when a node closes, keep the small set of placed rectangles that already
   forces the bound, and prune every later node that contains it.

B. A dictionary of shared structure
5. ZDDs / frontier-based search (Minato; Knuth's exact-cover ZDDs): one shared graph for a huge family of partial
   covers, so shared tails are stored and searched once. Can blow up; gives no checkable UNSAT proof by itself.
6. Shared column pool across profiles (warm starts, one pricing cache for all profiles of a case): speed only.
7. Cache of LP bounds per sub-configuration (shape counts already fixed), reused by profiles that extend it.

C. Short codes for common cases (ordering)
8. Fail-first branching: branch on the zero with the fewest covering rectangles left, so dead branches end early.
9. Restarts that keep the learned tables (items 2 to 4).

D. Lossy versions (relax, bound, refine)
10. The profile route and the orbit model are already lossy compressions closed by an LP bound. Next step: quotients
    by subgroups for non-symmetric covers (orbit-weighted LP bounds), refined only where the bound fails.

10b. Fold types (the user, 2026-12-13: "what about other fold types?"). Every fold is a subgroup of the board's 12,000
    symmetries: shifts (cylinder, torus), mirror (order 2), point reflection -I, the order-4 cone fold, the order-24
    spiral. Any symmetric cover has a symmetry of prime order (2, 3 or 5), so deciding each prime-order class once
    covers all symmetric covers: that is motoki317's list of nine. The order-2 fold -I contains the cone fold
    (its square), so deciding -I covers strictly more than the cone result. Lossy for asymmetric covers.

E. Storage and checkpoints (no node cut, but enables the rest)
11. Compressed checkpoint of the open stack (bit-packed, delta-coded): resume after a halt instead of restarting
    (cone 16 lost 140,917 nodes on the 12-13 halt because there is no resume).
12. Certificates: zstd or xz (about 20 to 40% smaller than gzip -9), delta coding of sorted columns, one shared store
    for columns repeated across certificates, dropping zero-weight columns.
13. Proofs: binary LRAT, trimming (drat-trim style), VeriPB proof compression.

First to test (estimate first, then measure on the cone 15 / 16 trees at fixed cores): 2 + 3 (tables), 11 (resume),
then 4 (nogoods). 5 (ZDD) only as a measured experiment.
