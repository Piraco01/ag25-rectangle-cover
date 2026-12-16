# Decode a CaDiCaL model of a cnf7 CNF and check the cover independently (own code): rectangle types match the profile,
# and every zero cell (point p, transversal t not through p) of the three-line sub-table is covered by a rectangle
# containing p and disjoint from t. Usage: cover_check.py solver_out c1..c7
import sys
B = []
for m in range(5):
    for c in range(5): B.append({x + 3 * ((m * x + c) % 5) for x in range(3)})
B += [{x + 3 * y for y in range(5)} for x in range(3)]
T = [1, 2, 4, 3, 5, 6, 7]
prof = list(map(int, sys.argv[2].split(','))); ty = [T[i] for i, k in enumerate(prof) for _ in range(k)]
val = set()
for l in open(sys.argv[1]):
    if l.startswith('v'): val.update(int(x) for x in l.split()[1:] if int(x) > 0)
R = [{q for q in range(15) if 1 + 15 * r + q in val} for r in range(len(ty))]
typ = lambda S: sum(1 << l for l in range(3) if any(q % 3 == l for q in S))
assert [typ(S) for S in R] == ty, 'types'
miss = [(p, t) for p in range(15) for t in range(28) if p not in B[t] and not any(p in S and not (S & B[t]) for S in R)]
print('COVER_OK' if not miss else f'COVER_BAD {len(miss)} uncovered')
