"""L2 part 8d-1: compare our SG4T2 degree scores (our_degrees_SG4T2.json) with the kit's certificates/SG4T2-degrees.json,
key by key (shore, group index, degree). Usage: python -I cmp8d.py <kit dir> <ours>"""
import sys, json
kit, ours = sys.argv[1], sys.argv[2]
K = json.load(open(kit + '/certificates/SG4T2-degrees.json')); O = json.load(open(ours))
for a in (0, 1):
    kk = {(g, k): v for g, d in K[a].items() for k, v in d.items()}; oo = {(g, k): v for g, d in O[a].items() for k, v in d.items()}
    neq = [x for x in kk.keys() & oo.keys() if kk[x] != oo[x]]
    print('shore', a, 'kit', len(kk), 'ours', len(oo), 'kit only', len(kk.keys() - oo.keys()), 'ours only', len(oo.keys() - kk.keys()), 'unequal', len(neq))
    for x in sorted(neq)[:5]: print('  e.g.', x, 'kit', kk[x], 'ours', oo[x], 'diff', oo[x] - kk[x])
    for x in sorted(kk.keys() ^ oo.keys())[:3]: print('  one side', x)
