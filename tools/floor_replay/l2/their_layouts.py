"""Their representative index -> our line mask (bit 5j+t for an affected line), via their orbits.py build (read in full)."""
import sys, json
from pathlib import Path
from itertools import combinations_with_replacement
from math import comb
kit = Path(sys.argv[1]); sys.path.insert(0, str(kit / 'binary'))
from orbits import build
def layouts(d):
    if d == 22: stock = json.loads((kit / 'binary/stock2222.json').read_text())
    else: stock = [[(1,) * x for x in row] for D in range(4, 7) for row in combinations_with_replacement(range(1, 6), D) if sum(row) == d]
    rows = [(n, t) for g in stock for n, t in build(g)]
    assert sum(n for n, t in rows) == comb(30, d)
    return rows
d = int(sys.argv[2]); L = layouts(d)
idx = [int(x) for x in sys.argv[3:]] if len(sys.argv) > 3 else range(len(L))
for i in idx:
    g = L[i][1]; print(sum(1 << (5 * j + t) for j, row in enumerate(g) for t, z in enumerate(row) if z), i, L[i][0])
