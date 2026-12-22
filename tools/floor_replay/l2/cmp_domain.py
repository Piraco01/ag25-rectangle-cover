"""Compare our domain.json with the kit's states(a, 86) and rational_score (data comparison only)."""
import sys, json, os
from fractions import Fraction as Fr
kit = sys.argv[1]; mine = json.load(open('domain.json')); here = os.getcwd()
sys.path.insert(0, kit); os.chdir(kit)
from audit_histograms import states
from tilt_audit import rational_score
for a in (0, 1):
    st = states(a, 86)
    m = {tuple(sorted(r[0])): r for r in mine[str(a)]}
    th = set(st)
    print('shore', a, 'ours', len(m), 'theirs', len(th), 'only ours', len(set(m) - th), 'only theirs', len(th - set(m)))
    bad1 = sum(1 for g in th & set(m) if st[g] != m[g][4])
    badt = sum(1 for g in th & set(m) for k, t in ((5, Fr(5, 3)), (6, Fr(7, 4))) if rational_score(g, a, t) != m[g][k])
    print('   gain-1 score mismatches', bad1, ' gain 5/3, 7/4 score mismatches', badt)
