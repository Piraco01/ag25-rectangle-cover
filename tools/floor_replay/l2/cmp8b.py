"""L2 part 8b (main session): compare our local scores with the kit's, key by key (TheLarkInn's request, #222671
comment 20626343): per shore and group, the degree scores (certificates/full-degrees.json) and the group scores
(certificates/group-scores.json): keys on one side only, unequal values. Usage: python -I cmp8b.py <kit dir> [limit]"""
import sys, json
kit = sys.argv[1]; lim = int(sys.argv[2]) if len(sys.argv) > 2 else 0
od = json.load(open('our_degrees.json')); kd = json.load(open(kit + '/certificates/full-degrees.json'))
og = json.load(open('our_group_scores.json')); kg = json.load(open(kit + '/certificates/group-scores.json'))
for a in (0, 1):
    K = kd[a]; O = od[a]
    if lim: K = {i: v for i, v in K.items() if (a == 0 and int(i) < lim)}; O = {i: v for i, v in O.items() if a == 0 and int(i) < lim}
    keys_k = {(i, k) for i, v in K.items() for k in v}; keys_o = {(i, k) for i, v in O.items() for k in v}
    both = keys_k & keys_o; neq = [(i, k) for i, k in both if K[i][k] != O[i][k]]
    print('shore', a, 'degree scores: kit', len(keys_k), 'ours', len(keys_o), 'kit only', len(keys_k - keys_o), 'ours only', len(keys_o - keys_k), 'unequal', len(neq), sorted(neq)[:5])
    n = lim if (lim and a == 0) else (0 if lim else len(kg[a]))
    gneq = [i for i in range(n) if kg[a][i] != og[a][i]]
    print('shore', a, 'group scores compared', n, 'unequal', len(gneq), gneq[:5], [(kg[a][i], og[a][i]) for i in gneq[:3]])
