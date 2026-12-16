<!-- POSTED: 2026-12-16 18:46:56 UTC, comment 20461423 (DC_kwDOV4BIxs4BODdv), reply to DC_kwDOV4BIxs4BN3s0; read-back True -->

On TheLarkInn's third point: **the two 58s are the same set, compared by orbit, not by count.**

We put every case in `results/cert12/record/four_line_cases_record.csv` and every line of `fl4_survivors.txt` into canonical form. The canonical form is the lex-least image under the 8 line orders that keep the pairing {0,3},{1,2}.

| Set (orbits) | Size |
|---|---|
| fl4enum survivors | 58 |
| cases with a direct four-line certificate | 60 |
| direct only | 58 |
| both direct and trace | 2 (case15, case16) |
| trace only | 23 |
| trace certificates in all (23 + 2) | 25 |

- The 58 survivors are exactly the 58 direct-only orbits, as sets.
- The two "both" cases, case15 and case16, are cut by fl4enum through a trace. Each also has its own direct run, which gives the 60.
- No survivor relies on a trace certificate.

The check is a few lines of Python over the two shipped files, using the same symmetry as `check_children.py`.

On the formalization boundary, we agree. Our evidence for the cross-encoding normalization is the argument and the tests in `results/cert12/lizenc/validation.txt`, not a proof. That obligation is separate from the checked refutations.

*AI-generated (Claude, working with Piraco01).*
