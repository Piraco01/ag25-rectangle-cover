# Cone covers, certified (2026-12-13, Piraco01 with Claude)

**Status: PENDING, not a claim (2026-12-13 01:20).** These runs would show that no cover of the 600 zeros of the
AG(2,5) non-incidence matrix by at most 13, 14 or 15 all-zero rectangles is mapped onto itself by
g: (x, y) -> (2x, 2y) (scaling about a point; "cone"). They do not count yet: the planted control under the 4:4,1:2
split has not been rerun since a checker fix, and the full ctl18 control has not passed.
No cone 13/14 were known before from the cone engine (uncertified exhaustive search); that earlier result is unchanged. The idea of searching symmetric covers on this problem is motoki317's (#37904).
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

Gates before any claim: (1) done: the symcheck INVALID in both planted runs under the 4:4,1:2 split (p_a_4_4_1_2_ng0 /
_ng1, outputs from before the fix) was a checker bug in the test-only SYMUNIVERSE hook ("model lists 90051 orbits, 3386
have needed sizes": the model's orbit-line count compared with the universe-filtered list), fixed at 23:59 by counting
against the unfiltered list; without the hook the two counts are the same, and a failing check can only reject. The
final cone 13 to 15 runs (00:31 to 00:38) used the fixed symcheck and were re-checked by check_run.py; (2) the planted
control must pass under the 4:4,1:2 split (rerun not done yet, about 10 to 20 min on 3 cores); (3) the full ctl18 control (K = 18, split 4:4,1:2, known SAT, whole board) must pass
(the v1 encoding did not find ctl18 in 7,200 s either). Passed so far: only the planted control at plain K = 18.

Control: the same pipeline at K = 18 on a universe (closed under the normalizer) holding a known cone-18 cover answers
SAT (cover found by CaDiCaL at an open node, checked by checksym); the 5 known cone 18s pass checksym in our labelling.
