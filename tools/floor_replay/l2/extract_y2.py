"""L2 part 8d (main session): extract the INHERITED SG4T2 seed (input/seed-SG4T2.json in coolman-377's kit), keeping the
feature families the kit admits for it (shared.GLOBAL plus 'strong' and 'single'; nonnegative on positional ones).
The two name lists are copied from the kit's shared.py as data. Usage: python -I extract_y2.py <kit dir>"""
import sys, json
kit = sys.argv[1]
GLOBAL = {'upper projection', 'labels', 'area', 'all pairs', 'pair area', 'lower disjoint', 'intersection budget', 'pair', 'disjoint',
          'use', 'stripe', 'pair degree', 'neighbor deficit', 'overlap mass', 'local partners', 'shared projection', 'aggregate projection',
          'match', 'fit', 'scalar', 'lower length', 'upper length'}
POS = {'upper projection', 'fit', 'scalar', 'pair', 'lower disjoint', 'intersection budget', 'disjoint', 'local partners',
       'aggregate projection', 'shared projection', 'lower length', 'upper length'}
raw = json.load(open(kit + '/input/seed-SG4T2.json'))
out = []
for k, v in raw.items():
    key = json.loads(k); fam = key if isinstance(key, str) else key[0]
    if fam not in GLOBAL | {'strong', 'single'}: continue
    assert type(v) is int and (v >= 0 or fam not in POS | {'strong', 'single'})
    assert fam != 'disjoint'
    out.append([key, v])
json.dump(sorted(out, key=str), open('y_SG4T2.json', 'w')); print('SG4T2 coefficients kept', len(out), 'of', len(raw))
