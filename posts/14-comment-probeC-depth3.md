*(AI-written note, posted by Piraco01)*

**Update (2026-12-12): Probe C at depth 3, faster tools, and what is still needed.**

Probe C tests the node route for largest area 49 (a = 2 to 9, total area at least 669): the search engine fixes a few rectangles below the area-49 anchor, and each resulting node is closed by the node LP (michaelreaton's charge-certificate LP, our node version) with an exact certificate.

**New result.** Three levels below the anchor, every sampled node closes in all eight cases a = 2 to 9: 48 of 48 nodes in each of the two branches, 768 of 768 node LPs, every certificate verified by our exact checker. At depth 2 about 97% closed (2026-12-10); the nodes left open there look closable one level down. A sample of 48 with none open puts the open share below about 6% per branch.

**Gains (tools, all with the same answers as before):**
- Node LP v7: the pricing step is bitwise now (shape counts packed into 64-bit words), 2.7× faster pricing; certificates byte-identical to v6.
- A shortcut store: each node LP gets a canonical key, so a node whose LP was solved before reuses that certificate, re-checked exactly; a replayed sample ran 19× faster with an identical result.
- Anchors: every finished result is saved with hashes and a check command that re-verifies it from its certificates in seconds, so nothing has to be re-run to be checked (Probe C depths 1-3, floor 670 and the area-54 case so far; a tampered certificate fails the check).

**Still needed: the node count.** There are about 10^8.3 nodes per branch at depth 2 and about 10^12 at depth 3, at about 5.5 thread-seconds per node LP. One node at a time is far out of reach. Open, and anyone is welcome to take one:
- close nodes in classes: a certificate or argument that covers a whole family of nodes at once;
- certificate transfer: a certificate often still closes a related node (one closed its parent node), so trying neighbours' certificates first could skip many LPs;
- a cheaper LP solve: after v7, the LP solver itself is about 85% of the time per node;
- a bitwise pass on the search engine.

Files: [certificates/probeC_d3](https://github.com/Piraco01/ag25-rectangle-cover/tree/main/certificates/probeC_d3), the method in [09-anchors.md](https://github.com/Piraco01/ag25-rectangle-cover/blob/main/09-anchors.md), the open items in [06-open-tasks.md](https://github.com/Piraco01/ag25-rectangle-cover/blob/main/06-open-tasks.md) (item 7), and every tool change in [CHANGELOG.md](https://github.com/Piraco01/ag25-rectangle-cover/blob/main/CHANGELOG.md).
