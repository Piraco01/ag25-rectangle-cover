"""L2 part 6 (main session, own code): group data for our grouping optimizer, from OUR domain (domain.json).
For gain t in {5/3, 7/4} and shore a writes grp_<t>_<a>.txt:
  line 1: N empty_score
  line 2: 13 single scores s((j,)) (j = 1..13) or the literal X if (j,) is not in the domain (not admissible)
  then one line per group g with |g| >= 2: "size savings score c_1..c_13" (savings = sum binom(j+1,2) over all but one
  largest entry; c_j = multiplicity of j in g)."""
import json
from math import comb
dom = json.load(open('domain.json'))
for ti, tname in ((5, '53'), (6, '74')):
    for a in (0, 1):
        rows = dom[str(a)]; by = {tuple(sorted(r[0])): r for r in rows}
        empty = by[()][ti]
        singles = [str(by[(j,)][ti]) if (j,) in by else 'X' for j in range(1, 14)]
        out = [f'{(25, 30)[a]} {empty}', ' '.join(singles)]
        for g, e, q, s, *sc in rows:
            if len(g) < 2: continue
            gs = sorted(g); sav = sum(comb(j + 1, 2) for j in gs[:-1])
            out.append(f'{len(g)} {sav} {sc[ti - 4]} ' + ' '.join(str(gs.count(j)) for j in range(1, 14)))
        open(f'grp_{tname}_{a}.txt', 'w').write('\n'.join(out) + '\n')
        print(tname, a, 'groups', len(out) - 2, 'non-admissible singles', [j for j in range(1, 14) if singles[j - 1] == 'X'])
