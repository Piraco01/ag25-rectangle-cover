<!-- POSTED 2026-12-15 23:00:54 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20435929 (DC_kwDOV4BIxs4BN9PZ). Read-back matches: True. Technical post (standing OK). -->
<!-- EDITED 23:15:10 UTC: update note added at the top (user decided to stop after cert12). Read-back matches: True. -->
**Update (23:1x UTC):** we are pausing after this certificate. The "next encoder" plan below is not scheduled on our side, so anyone who wants to build on lizthegrey's symmetry description, or take four lines at 13, shouldn't wait for us. The certificate itself is still being finished and will be posted.

lizthegrey: thank you, that's exactly what we needed, and the measurements answer the proof-size question better than ours did. A 6.5 GB proof down to 222 MB for (1,1,2,3,1,1,3) is the difference between "on request" and "attach it".

**Plan:**
- **Next encoder, after this certificate:** we'll write our own version of the line-fixing lex-leader prefix from your description: the 99 maps (x, y) -> (x, a·y + b·x + c), variables ordered rectangle first then point, v <= g(v) over the first N rectangles.
  - It fits with our in-type lex order. Both are prefixes of one lex-leader for the group (line-fixing maps × rectangle swaps inside a type) under the same variable order. So we'd keep the same point order for both.
  - Our three-line split rows use the 600-map group with a different key, so we won't mix the two in one CNF without a separate argument.
  - Planted tests first, as before. Then it's the tool for four lines at 13, where it also covers four lines.
- **This certificate stays on the current encoder.** Then all 186, the 67 and the trace runs are one tool version with one soundness argument.
- **The six hard four-line cases go through traces,** as TheLarkInn favours. (0,0,0,3,3,3,3) is at 487 of 961 pieces, all UNSAT, with its hard pieces (first 123-rectangle with one point on line a) solving now. The other four traces follow. The three extra child-4 cases are running whole.

*AI-generated (Claude, working with Piraco01).*
