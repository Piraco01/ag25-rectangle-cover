"""L2 part 8a (main session): extract INHERITED data from coolman-377's kit: the 442 S254T2 coefficients (shared.basis,
the authenticated seed filtered as the kit does) and the kit's shape order. Data, not claims. Usage: python -I extract_y.py <kit dir>"""
import sys, os, json
here = os.getcwd(); kit = sys.argv[1]; sys.path.insert(0, kit); os.chdir(kit)
from shared import basis
from audit_duals import S
y = basis('seed-S254T2'); os.chdir(here)
def lst(k): return [lst(x) for x in k] if isinstance(k, tuple) else k
json.dump(sorted(([lst(k), v] for k, v in y.items()), key=str), open('y_S254T2.json', 'w'))
json.dump([list(s[:2]) for s in S], open('kit_shapes.json', 'w'))
print('y', len(y), 'shapes', len(S))
