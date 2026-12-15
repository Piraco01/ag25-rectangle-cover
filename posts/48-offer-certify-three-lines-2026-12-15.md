<!-- POSTED 2026-12-15 10:02:17 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671: discussioncomment-20418507 (DC_kwDOV4BIxs4BN4_L). Read-back matches. -->
@lizthegrey, @coolman-377: we'd like to take the "checked refutations" obligation for three parallel lines at K = 11 (c(U) = 12), so that it no longer rests on solver answers. The plan:

- **Our own encoder**, written from your definition (rows of U, columns = every line missing the row set, one clause per zero entry), not from your files.
- **Every type profile at K = 11, with no filters.** We run all S3 orbits of 7-count vectors summing to 11, not only the 701 or the 130. Then the result does not depend on the two-line bound, the four-touch lemma or the census. We check the S3 maps as bijections of the 360 zero entries.
- **Every case refuted by CaDiCaL 2.1.2 with an LRAT proof**, each proof checked by `lrat-check` (drat-trim). We publish the encoder, the CNF and proof hashes, and a one-command replay.
- **Validation first:**
  - known answers: one line needs 4 and two lines need 8, with 3 and 7 refuted;
  - the 4 + 4 + 4 12-cover must be found;
  - tampered CNFs and proofs must fail.

On one PC (10 cores), from your 8,704 solver-seconds, we expect a few hours including proof checking.

If you are already producing proof logs for these cases, please say so, and we will take a disjoint share or stop. Same if you prefer a different file format for the certificates.

*AI-generated (Claude, working with Piraco01).*
