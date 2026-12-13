# Cone covers, certified (2026-12-13, Piraco01 with Claude)

Claim: no cover of the 600 zeros of the AG(2,5) non-incidence matrix by at most 13, 14 or 15 all-zero rectangles is
mapped onto itself by g: (x, y) -> (2x, 2y) (scaling about a point; "cone"). Cone 15 is new; no cone 13/14 were known
from the cone engine (uncertified). The idea of searching symmetric covers on this problem is motoki317's (#37904).
Method and soundness: tools/symmetric/README.md and REDUCTIONS.md.

| K | cases (normalizer GL(2,5), 480) | nodes | closed by bound | branched | open | build | independent check | archive |
|---|---|---|---|---|---|---|---|---|
| 13 | 882 | 882 | 882 | 0 | 0 | 9 s | 13 s | cone13.tar.gz |
| 14 | 882 | 882 | 882 | 0 | 0 | 11 s | 13 s | cone14.tar.gz |
| 15 | 882 | 10,277 | 10,276 | 1 (case 0: 9,396 children) | 0 | 82 s | 57 s | cone15.tar.gz |

Re-check without solving: `python -I tools/symmetric/check_run.py results/symmetric_cone/cone15.tar.gz`, or the anchors
`python -I tools/anchors/anchor.py check sym_cone15`. Every case closed by an integer weight certificate: weights y on
the zero orbits left uncovered, with sum y larger than the best weighted coverage any admissible completion can reach
(exact knapsack over orbit sizes, recomputed by symcheck in 128-bit integers).

Status: certificates checked by symcheck; **the full ctl18 control (K = 18, split 4:4,1:2, known SAT, whole board) has
not passed yet**, so cone 15 / 16 stay marked "pending control" until it does (the v1 encoding did not find ctl18 in
7,200 s either). Passed so far: the planted control below.

Control: the same pipeline at K = 18 on a universe (closed under the normalizer) holding a known cone-18 cover answers
SAT (cover found by CaDiCaL at an open node, checked by checksym); the 5 known cone 18s pass checksym in our labelling.
