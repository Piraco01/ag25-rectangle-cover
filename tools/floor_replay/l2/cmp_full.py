"""L2 part 6 (main session): compare our full grouping result (our_group_records.json, our_frontier.json) with the kit's
group-records.json and frontier.json (data comparison only), then tamper tests on the comparison.
Usage: python -I cmp_full.py <kit dir>"""
import sys, json, copy
from collections import Counter
from math import comb
kit = sys.argv[1]
ours = json.load(open('our_group_records.json')); kits = json.load(open(kit + '/group-records.json'))
fo = {tuple(h): m for h, m in json.load(open('our_frontier.json'))}; kf = json.load(open(kit + '/frontier.json'))
F = json.load(open('inherited_inputs.json'))['F']
def compare(a, b):
    A = {(tuple(r[0]), r[1]): r[2:] for r in a}; B = {(tuple(r[0]), r[1]): r[2:] for r in b}
    assert len(A) == len(a) and len(B) == len(b)
    return len(A), len(B), len(set(A) ^ set(B)), sum(A[k] != B[k] for k in set(A) & set(B))
r = compare(ours, kits); print('records ours/kit %d/%d, keys on one side only %d, records different %d' % r)
last = {}
for h, t, v, m, ver in ours: last[tuple(h)] = ver
print('our verdicts', dict(Counter(last.values())), ' kit', kf['counts'])
bad = 0
for x in kf['terminal']:
    h = tuple(x['H']); P = sum(comb(j + 1, 2) * n for j, n in enumerate(h, 1)); m = fo.get(h)
    if m is None: bad += 1; continue
    u0 = next(i for i, z in enumerate(F) if z <= P); b = 91 + P - sum(m)
    bad += [x['P'], x['minima'], x['U_lower'], x['U_upper'], x['geometric_slack_budget']] != [P, m, u0, b, b - u0]
print('frontier ours/kit', len(fo), len(kf['terminal']), 'different (P, minima, u0, u1, slack)', bad)
t1 = copy.deepcopy(kits); i = next(i for i, x in enumerate(t1) if x[2][0] is not None); t1[i][2][0] += 1
t2 = kits[:-1]; t3 = copy.deepcopy(kits); t3[-1][4] = 'infeasible' if t3[-1][4] != 'infeasible' else 'UNKNOWN'
print('tamper tests caught:', [compare(ours, t)[2:] != (0, 0) for t in (t1, t2, t3)])
