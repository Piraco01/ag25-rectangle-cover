# Literature check: is k(q) (and "no 14-cover" at q = 5) already known? (2026-12-12)

Piraco01 with Claude. **Question.** k(q) is the Boolean rank (rectangle covering number, biclique cover number) of the
complement of the point-line incidence matrix of AG(2, q): the fewest all-zero rectangles covering the zeros of the
non-incidence matrix. Has anyone published values or bounds for it, so that a proof of "no 14-cover" (k(5) ≥ 15) or of
"no 15-cover" (refuting L-meta-10025) would not be new?

**Answer so far: nothing found.** No source found gives the Boolean rank or biclique cover number of the complement of
an affine or projective plane's incidence matrix, for any order. This is a search, not a proof of absence: two likely
places were not readable (below).

## What was searched

Web searches (2026-12-12): Boolean rank / biclique cover / rectangle covering number together with complement,
incidence matrix, projective plane, affine plane, AG(2,q), PG(2,q), non-incidence, finite geometry; nondeterministic
communication complexity of point-line (non-)incidence; the Haviv-Parnas line of work; the citations of Gregory,
Pullman, Jones and Lundgren (1991) on Semantic Scholar.

## What was found (closest, none answers the question)

| Source | What it has | Why it does not answer |
|---|---|---|
| M. Parnas, "Mathematical and computational perspectives on the Boolean and binary rank and their relation to the real rank", arXiv 2601.13900 (2026), a survey; full text searched | Boolean / binary rank theory, complements of C_n and I_n, de Caen-Gregory-Pullman results, a broad bibliography on biclique covers | the words projective, affine, plane, Fano, Steiner do not occur; "incidence" only for a graph's incidence matrix |
| I. Haviv, M. Parnas, "On the binary and Boolean rank of regular matrices", MFCS 2022 / JCSS 2023 (arXiv 2203.13073) | Boolean rank of complements of regular matrices can be k^Ω(log k) | general existence results, no planes |
| M. Parnas, D. Ron, A. Shraibman, "The Boolean rank of the uniform intersection matrix ..." (2019) | exact Boolean rank of intersection matrices | a different family |
| M. Göös, N. Harms, ... (arXiv 2604.03805, 2026): point-line incidence over the integers | randomized complexity of incidence; support rank of the negation ≤ 3 | over the integers, not a finite plane; not the cover number |
| p-ranks and Smith normal forms of PG(2,q) / AG(2,q) incidence matrices (several papers) | field ranks | not Boolean rank |

## Not readable (the two places most likely to hold a result)

- D. A. Gregory, N. J. Pullman, K. F. Jones, J. R. Lundgren, "Biclique coverings of regular bigraphs and minimum
  semiring ranks of regular matrices", J. Combin. Theory Ser. B 51 (1991), doi 10.1016/0095-8956(91)90006-6. The
  complement of a projective plane's incidence matrix is regular, so it may be treated there. The publisher page asks
  for a CAPTCHA (not completed by us); no abstract in Semantic Scholar; none of its indexed citing papers mentions planes.
- S. D. Monson, N. J. Pullman, R. Rees, "A survey of clique and biclique coverings and factorizations of (0,1)-matrices",
  Bull. Inst. Combin. Appl. 14 (1995) 17-86. Not found online.

Also worth checking by someone with library access: de Caen, Gregory and Pullman, "The Boolean rank of zero-one
matrices" (1981) and its 1988 sequel.

## Status

Until those two are read, the honest wording is: **"to our knowledge, no value or bound of k(q) specific to
affine planes has been published."** Any claim of novelty for no 14-cover or no 15-cover would be the
team's (coolman-377, michaelreaton, lvndrpup, Piraco01 and Claude; roles in lean/ATTRIBUTION.md and paper/paper.md).
