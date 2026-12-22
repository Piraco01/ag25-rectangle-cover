# Audit of coolman-377's exact-area-686 exclusion: level 2, part 8d, the Joint stage (in progress)

Date: 2026-12-22. Done by Claude (AI), working with Piraco01. The method is coolman-377's: the SG4T2 model with the
separation prices of 682-PROOF.md §5 and the transport, parallel, coupled, four-label and point-shore terms (PROOF.md
"Signed prices and geometric models"). It is recomputed with our own code in three steps, each compared key by key
before the next one uses it, as TheLarkInn asked (#222671, comment 20629486):

1. **8d-1, SG4T2 local degree scores: done (below).**
2. **8d-2, the geometric tables: triples and Gram records done (below)**; four-label placements (5,072) and patterns (111) to do.
3. 8d-3, the 629 Joint certificates (629 to 166): to do.

## 8d-1: SG4T2 local degree scores

- **Inherited:** the SG4T2 seed coefficients (input/seed-SG4T2.json, filtered as the kit admits them: 466 of 1,234
  entries), and the saved SG4T2 local prices (certificates/SG4T2-local.json, part of the certificate under test).
- **Ours:**
  - the groups the 629 Clique survivors need (chosen8d.py, our eligibility rule): 2,610 point groups and 2,076 line
    groups, **equal to the kit's degree table**;
  - the item and group terms of part 8b;
  - the separation terms written from 682-PROOF.md §5: the weak-label tests on both shores, the strong caps with the
    own tight debit and the debit allowed back by a weak label, and the single-pair demands at k = 2 and k = 3;
  - the exact-size DP (dp8b.exe from part 8b).
- **Result (cmp8d.out):** 13,760 point and 12,120 line degree scores, **all equal** to
  certificates/SG4T2-degrees.json. No key is on only one side. All 25,880 saved price vectors were used, in order.
- **Tamper tests** (first 300 chosen point groups, 1,823 degree scores; tamper8d1.out):

| Change | Scores changed |
|---|---:|
| none (control) | 0 |
| saved deficit price +1 | 1,765 |
| no label weak | 81 |
| strong cap +1 | 776 |

Run: job build on 1 core, about 12 minutes; DP on 8 threads, low priority.

## 8d-2 (partial): triple keys and Gram records

- geo8d.cpp (ours), written from 683-PROOF.md "Exact local geometry for an excess-two cell" at cutoff 70. It lists the
  closed labels through P (25,198, as the text says), then takes **unordered** triples of them, finding the third by its
  line set in a lookup table (the kit scans ordered pairs and builds the third). It reads the group at P from the
  coverage counts.
- **Result (geo8d_compare.txt):** 428 triple keys and 3,070 Gram records, **byte-equal** to certificates/triples.txt
  and certificates/grams.txt (after removing Windows line endings). About 50 s each on 1 core.
- Nothing inherited here: the tables are pure geometry.

## Scope

- Not checked yet: steps 8d-2 and 8d-3, then Weight 22, Revised, Finalfit, Weight 24, Boosted and Last width.
- No end-to-end claim about area 686.

Tools: tools/floor_replay/l2/local8d.py, chosen8d.py, extract_y2.py, cmp8d.py (VERSIONS.md, CHANGELOG.md).
