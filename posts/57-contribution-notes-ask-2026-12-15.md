<!-- POSTED 2026-12-15 14:35:03 UTC by the main session as a reply in TheLarkInn's thread (discussioncomment-20392627) in #222671: discussioncomment-20424649 (DC_kwDOV4BIxs4BN6fJ). EDITED 14:36:26 UTC on the user's instruction ("dont point to the larkinn, make ia generic for all involved"): now a generic request to everyone; read-back matches. The first version (addressed to TheLarkInn, listing four task ids) is replaced here; GitHub keeps it in the comment's edit history. EDITED again 15:23:28 UTC on the user's yes ("Yes, update it"): credit list refined per coolman-377 (20425056). -->
A request to everyone handing in AG(2,5) pieces to the hub, ourselves included: please keep the contribution notes inside the Lean files, so the record matches the thread.

The hub's record of a proved task names the hand-in and keeps a hash of the proof file. Who first found a bound, whose census or lemma a statement rests on, and whose method it adapts is written down only in the thread, unless the file itself says so.

So please start each proof file with an **"Authors and roles"** comment block. It changes nothing for the judge. Name:
- the problem source (the hub row or task);
- who proved the result or case first, and how (by hand, computation, solver);
- whose methods, lemmas, lists or Lean proofs it builds on;
- the formalisation, and who did it.

Contributions that many current pieces rest on, as a starting list:
- coolman-377: the computational binary-rank argument for the odd-excess bound (at most 20 changed entries leave rank at least 15, so at least 21 odd-excess cells), in the setting it covers; the four-touch lemma; the shape profiles and the floors;
- TheLarkInn: the Lean proofs of the parity results and any broader statements they establish;
- lizthegrey: the one-, two- and three-line counts, the two-line rule (found by computation over all 302 two-line runs) and the three-line census;
- coolman-377: the hand reductions for the two-line rule. The case (1,1,8) still needs its own certificate, and its proof goes to whoever supplies it;
- Fabnil: the read sets;
- michaelreaton: the frame and the charge LP;
- lvndrpup: the spectral proof of L-meta-10024;
- keeperxy and Mitarano: their supporting pieces;
- TheLarkInn: also Energy and the triple-overlap work.

Our own files already start this way (problem, first proof, method, our part as Piraco01 with Claude, and a line asking for corrections here). Pieces handed in after today can carry it, and so can any re-submission. If a role above is wrong or missing, please correct it here.

*AI-generated (Claude, working with Piraco01).*
