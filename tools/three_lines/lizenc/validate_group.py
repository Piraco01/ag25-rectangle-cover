# Validate lizthegrey's cnf7.py group and sub-table against ours (tl3sat_group.txt). Own code (Claude with Piraco01).
import sys, importlib.util
spec = importlib.util.spec_from_file_location('cnf7', sys.argv[1]); c7 = importlib.util.module_from_spec(spec)
sys.argv_saved = sys.argv; spec.loader.exec_module(c7)   # module body only builds tables; main guarded by __name__
B = [frozenset(b) for b in c7.B]
Bset = set(B)
assert len(B) == 28 and len(Bset) == 28
# 1. each of their 600 maps is a permutation of the 15 points, maps lines to lines and the transversal family to itself
perms = set()
for g in range(600):
    m = [c7.phi6(g, q) for q in range(15)]
    assert sorted(m) == list(range(15)), g
    for b in B:
        assert frozenset(m[q] for q in b) in Bset, (g, sorted(b))
    lines = {frozenset(m[q] for q in L) for L in c7.L}
    assert lines == {frozenset(L) for L in c7.L}, g
    perms.add(tuple(m))
print('their maps: 600 listed,', len(perms), 'distinct, all preserve the 28 transversals and the 3 lines')
# 2. brute-force the full symmetry group of their sub-table (line-preserving) and compare size
import itertools
# 3. our group file: 3 line images + 25 point images (p = x + 5 y, U = x in {0,1,2}); convert to q = x + 3 y
ours = set()
with open(sys.argv[2]) as f:
    n = int(f.readline())
    for line in f:
        v = list(map(int, line.split()))
        img = v[3:]
        m = [None] * 15
        for p in range(25):
            if img[p] < 0: continue
            x, y = p % 5, p // 5; x2, y2 = img[p] % 5, img[p] // 5
            m[x + 3 * y] = x2 + 3 * y2
        ours.add(tuple(m))
print('our group file:', n, 'maps,', len(ours), 'distinct')
ok_on_B = sum(1 for m in ours if all(frozenset(m[q] for q in b) in Bset for b in B))
print('our maps preserving THEIR transversal family (same coordinates p=x+5y <-> q=x+3y):', ok_on_B)
print('sets equal:', ours == perms)
