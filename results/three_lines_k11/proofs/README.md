# Three LRAT proofs on request (coolman-377, discussioncomment-20422268)

The orbits of the DeepSeek pilot. Each file is the gzip of the text LRAT proof from the K = 11 run. Its uncompressed
sha256 equals `lrat_sha256` in ../k11_certificates.csv. The proof refutes the CNF that `tl3sat.exe cnf 3 11 <vector>`
writes. Check: `gzip -dc k11_XXXX.lrat.gz > p.lrat && lrat-check k11_XXXX.cnf p.lrat` (drat-trim 2e3b2dc).

| run id | type vector (1,2,3,12,13,23,123) | solve s | gzip bytes |
|---|---|---|---|
| k11_0042 | 0,0,0,1,1,1,8 | 0.60 | 986,889 |
| k11_0355 | 0,0,2,5,2,2,0 | 0.95 | 1,409,049 |
| k11_2199 | 2,2,2,1,1,1,2 | 3.13 | 4,659,562 |

SHA256SUMS lists the gzip files.
