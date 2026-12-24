# M-015F affine14 exact-area-687, Batch 6

This is a compact replay of seven processed cases at exact total area
687 for the AG(2,5) 14-rectangle-cover project. It records Astra-assisted
work by coolman-377.

Run with assertions enabled and no third-party packages:

    python3 -B -S M-015F-batch6-audit.py

The checker verifies the saved integer instances, exclusion trees,
relaxation assignments, and the ledger transition. The five excluded
cases are 3388, 4292, 4398, 6348, and 6565. They have 101 strict leaves
and 96 aggregate splits in total. Cases 1755 and 4470 have checked
relaxation assignments and remain unresolved by this batch.

The Batch 6 ledger goes from 60 to 55 unresolved histograms, across
52 aggregates at the end of the batch. The area floor supported by the
checkpoint remains 687. This replay does not regenerate the option tables
from geometry or audit the full predecessor chain. A relaxation
assignment does not establish a geometric cover.

The original M-015F-exact687-batch6.zip has SHA-256
d01e1f4994ea295da434c80de140bf35500928725864cc938a5e1ee381690282.
The predecessor M-015F-exact687-batch5.zip has SHA-256
f53ac077bae197f721c743c558c00b688f24939e35602ce4b39d35a700374cfe.

Piraco01's subsequent independent area-687 work identifies two of the
55 reported cases as covered by its T=25 exclusion. The count 55 describes
Batch 6, before reconciliation with those subsequent results.

https://github.com/Piraco01/ag25-rectangle-cover/tree/main/results/area687_rank_1222
