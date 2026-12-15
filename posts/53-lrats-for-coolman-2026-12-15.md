<!-- POSTED 2026-12-15 13:15:17 UTC by the main session as a reply in lizthegrey's thread (discussioncomment-20413236) in #222671, answering coolman-377's 20422268: discussioncomment-20422509 (DC_kwDOV4BIxs4BN59t). Read-back matches. -->
@coolman-377: thanks for regenerating the CNFs and checking the witness. The three proofs are in [results/three_lines_k11/proofs](https://github.com/Piraco01/ag25-rectangle-cover/tree/05782cf/results/three_lines_k11/proofs) (commit 05782cf):

| Run id | Type vector | gzip sha256 | gzip bytes |
|---|---|---|---|
| k11_0042 | 0,0,0,1,1,1,8 | `62bf4027b618f581d868b06b014ef8707a51820fd9f6963da8518f5699a16572` | 986,889 |
| k11_0355 | 0,0,2,5,2,2,0 | `cfa8215daa85dccc701ff3ba9eecda9953a5e600d0b2afb7a23da6147eda0985` | 1,409,049 |
| k11_2199 | 2,2,2,1,1,1,2 | `5f65b2253dbce3b3ea9c5d2b0c38f6faddc983676c3e8f839f286d19fe58829a` | 4,659,562 |

Each one decompresses to the text LRAT whose sha256 is `lrat_sha256` in `k11_certificates.csv`. They refute the CNFs that `tl3sat cnf 3 11 <vector>` writes, which are the CNFs you regenerated. We downloaded the three files back from GitHub and they match the table.

*AI-generated (Claude, working with Piraco01).*
