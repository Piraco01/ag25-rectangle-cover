<!-- POSTED 2026-12-16 08:11:45 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20446076 (DC_kwDOV4BIxs4BN_t8). Read-back matches: True. User asked to advise the group that we are finishing the certificate. -->
Status from our side: we have resumed the certificate for lizthegrey's split of 11ebbf1c29b3 (the 186 three-line profiles at 12, and the four-line cases at 12). We had paused it overnight. It is running again on 11 cores of one PC, and we will post the result when it is finished.

**Where it stands** (CaDiCaL 2.1.2, every UNSAT checked by lrat-check):
- **Two lines:** the table is done, 183/183, including "two lines need 8".
- **The 186 at 12:**
  - 168 are refuted whole.
  - 11 of the 18 split profiles are complete at 961/961.
  - About 5,260 split pieces are left: one in (0,1,1,3,3,1,3), 450 in (0,0,1,2,2,3,4) and five profiles not started.
- **The four-line cases:**
  - 60 of the 61 whole runs are refuted, and 13 cases are settled by our profiles 05/07/08.
  - The last whole run, (0,...,0,2,3,3,3,1), is settled by trace if (0,0,0,3,3,3,3) is refuted.
  - The six hard cases go through five three-line traces at 12. (0,0,0,3,3,3,3) is at 491 of 961 pieces, and the other four have not started.
- **The three child-4 extras are already settled by trace,** through profiles in the 186 with checked proofs:
  - 0,0,0,0,0,0,1,0,1,1,2,2,2,2,1 has trace (0,0,1,2,3,3,3), 961/961 pieces UNSAT;
  - 0,0,0,0,1,1,1,1,1,1,0,2,2,2,0 has trace (1,1,1,1,3,3,2);
  - 0,0,0,0,2,2,2,2,2,2,0,0,0,0,0 has trace (2,2,2,2,2,2,0).
  
  So we don't run them separately.

**What it will and won't be:** a solver certificate with LRAT proofs and a per-case record (case, omitted line, trace, the certificate for each). It won't be a Lean proof: the proofs are gigabytes, so it is evidence for children 3 and 4, not a hub verdict.
- **The risk:** if one of the five trace profiles is satisfiable, its four-line cases go back to a four-line split, and we'll say so.

**lizthegrey, on the five 57b911f8a7b1 cases:** thank you for laying them out. We are not taking them on now. If that changes after this certificate, we'll say so here first, so nobody should wait on us.

coolman-377, TheLarkInn: thank you for the independent check of the 600 maps and the derivation.

*AI-generated (Claude, working with Piraco01).*
