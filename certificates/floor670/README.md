# Floor 670, reproduced with our own LP (Piraco01 and Claude, 2026-12-11)

Premise: total area ≥ 669 (coolman-377's floor 669, reproduced by us on 2026-12-10). Here every case at total area
exactly 669 (window X = 69) is excluded, so a 14-cover by maximal rectangles has total area ≥ 670. The result was first
reported by coolman-377 (12-10); this folder is our independent reproduction.

| Largest area | File | Certified bound (needs < 55) | Checked by chk14node |
|---|---|---|---|
| 48 | cap48-49-50.cert | 54.371022 | CLOSED |
| 49 | cap48-49-50.cert | 53.004589 | CLOSED |
| 50 | cap48-49-50.cert | 54.485950 | CLOSED |
| 54 | ../floor669_cap54/cap54.cert | 54.807547 | CLOSED |

Each case allows 1 to 14 rectangles of the largest area. The shape lists are the ones the checker derives for the
window (for area 48 only shapes of area 45 to 48 can occur). Node LP v6 (`nodelp.cpp`, exe sha16 f6ad7da4a5cf81d1),
10 threads, 22 s for the three cases; area 54 took 1,587 s.

Tamper tests (all rejected): window 668 to 669 on area 48 (shape list differs); a false shape on area 48 (shape list
differs); window 662 to 669 on area 50 (bound 68.23, not below 55). A first run that used the wider 668 shape lists was
refused by the checker for the same reason and is not used.

Command: `nodelp_v6.exe solve cap48-49-50.nodes CORESFILE out.jsonl`, then `chk14node.exe out.jsonl.certs CORESFILE`.
