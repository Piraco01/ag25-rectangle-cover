# The pipeline (draft)

GitHub renders the diagram below; the same picture is drawn in explainer.html.

```mermaid
flowchart TD
    M[25 x 30 matrix, AG(2,5)<br/>360,905 maximal all-zero rectangles] --> S[Split by largest area 48 / 49 / 50 / 54<br/>+ anchor = orbit representative<br/>15 branches]
    S --> W[Whole-case LP per case c, a<br/>profile LP after michaelreaton, C++ + HiGHS]
    W -->|bound < 55| CW[Exact certificate] --> K1[chk14 exact checker]
    K1 --> BF[bounds14.txt<br/>closed cases only]
    W -->|bound >= 55| E[Engine full_minbare<br/>knapsack + lag + cross + symmetry + bounds file]
    BF --> E
    E -->|nodes 2-3 levels below the anchor| N[Node LP nodelp, C++ + HiGHS<br/>threads + cores file]
    N -->|bound < 55| CN[Node certificate] --> K2[chk14node exact checker]
    N -->|open| E
    K2 --> L[Lean: per-certificate proofs<br/>emit_cert + decide +kernel, chunked<br/>area 48 in progress]
    K1 --> L
```

In words:
1. The matrix has 360,905 maximal all-zero rectangles in 33 shapes; any cover can use maximal ones only.
2. Split by the largest area and fix its rectangle up to the symmetry group (the anchor).
3. For each case (largest area c, a rectangles of that area) solve the whole-case LP. If its bound is below 55, write
   an exact certificate and check it with chk14; the case is closed and goes into bounds14.txt, which the engine reads.
4. Otherwise search: the engine branches on uncovered zeros, with its cuts; a few levels below the anchor each node is
   handed to the node LP. A closed node writes a certificate that chk14node checks exactly.
5. Lean: proofs of single certificates. emit_cert.py turns a certificate into Lean data whose finite checks the kernel
   runs (`decide +kernel`, in chunks so each check stays under the judge's 12 GB); the frame, scores and caps are
   proved by hand (AG25_Frame.lean, now held privately; the area-48 proof is done, see lean/LEAN-METHOD.md).
