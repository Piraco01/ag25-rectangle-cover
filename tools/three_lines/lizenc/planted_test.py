# Planted symmetry test for cnf7 orb6 (cross encoding), mirroring our symtest: for a known cover C, every image g(C)
# (600 maps) and every root choice is tested against ALL cross constraints in Python; the satisfying (image, root)
# pairs must exist; then the CNF (root pinned, every rectangle fixed) must be SAT for each satisfying one and UNSAT for
# 3 non-satisfying ones. Own code (Claude with Piraco01). Usage: planted_test.py cnf7.py groupfile coverfile c1..c7 rt solver
import sys, importlib.util, subprocess, os, random
spec = importlib.util.spec_from_file_location('cnf7', sys.argv[1]); c7 = importlib.util.module_from_spec(spec); spec.loader.exec_module(c7)
ours = []
with open(sys.argv[2]) as f:
    f.readline()
    for line in f:
        v = list(map(int, line.split())); img = v[3:]; m = [None] * 15
        for p in range(25):
            if img[p] >= 0: m[p % 5 + 3 * (p // 5)] = img[p] % 5 + 3 * (img[p] // 5)
        ours.append(tuple(m))
cover = []
for l in open(sys.argv[3]):
    if l.strip():
        M = int(l); S = 0
        for p in range(25):
            if M >> p & 1 and p % 5 < 3: S |= 1 << (p % 5 + 3 * (p // 5))
        cover.append(S)
prof = list(map(int, sys.argv[4].split(','))); rt = int(sys.argv[5]); solver = sys.argv[6]
T = [1, 2, 4, 3, 5, 6, 7]
def typ(S): return sum(1 << l for l in range(3) if any(S >> q & 1 for q in range(15) if q % 3 == l))
cover = [S for S in cover if S]
assert sorted(typ(S) for S in cover) == sorted(t for i, k in enumerate(prof) for t in [T[i]] * k), 'profile mismatch'
ty = []
for i, k in enumerate(prof): ty += [T[i]] * k
i0 = ty.index(rt)
prs = c7.pairs6(ty, rt)
def img(m, S): return sum(1 << m[q] for q in range(15) if S >> q & 1)
def pull(g, S): return sum(1 << t for t in range(15) if S >> c7.phi6(g, t) & 1)
def arrange(C, root):   # slots in ty order: i0 = root, others of each type sorted descending
    slots = [None] * len(ty); rest = list(C); rest.remove(root); slots[i0] = root
    for t in set(ty):
        idx = [r for r in range(len(ty)) if ty[r] == t and r != i0]
        vals = sorted([S for S in rest if typ(S) == t], reverse=True)
        assert len(idx) == len(vals)
        for r, S in zip(idx, vals): slots[r] = S
    return slots
good, bad = [], []
for m in ours:
    C = [img(m, S) for S in cover]
    for root in sorted({S for S in C if typ(S) == rt}):
        sl = arrange(C, root)
        ok = all(pull(g, sl[r]) >= sl[i0] for g, r in prs)
        (good if ok else bad).append(sl)
print('images x roots tested', len(good) + len(bad), '; satisfying all cross constraints', len(good))
assert good, 'NO image satisfies the constraints: encoding would be unsound for this cover'
def run(sl, tag):
    cnf = f'pt_{tag}.cnf'
    subprocess.run([sys.executable, '-I', sys.argv[1]] + [str(c) for c in prof] + [cnf, 'orb6', str(rt), 'fix', f'{sl[i0]:x}'], check=True, capture_output=True)
    with open(cnf) as f: lines = f.read().split('\n')
    hdr = lines[0].split(); nv, nc = int(hdr[2]), int(hdr[3])
    extra = [f'{(1 + 15 * r + q) if sl[r] >> q & 1 else -(1 + 15 * r + q)} 0' for r in range(len(ty)) for q in range(15)]
    with open(cnf, 'w') as f:
        f.write(f'p cnf {nv} {nc + len(extra)}\n' + '\n'.join(l for l in lines[1:] if l.strip()) + '\n' + '\n'.join(extra) + '\n')
    r = subprocess.run([solver, '-q', cnf], capture_output=True, text=True)
    os.remove(cnf)
    return r.returncode   # 10 SAT, 20 UNSAT
uniq = []
for sl in good:
    if sl not in uniq: uniq.append(sl)
res = [run(sl, f'g{i}') for i, sl in enumerate(uniq)]
print('distinct satisfying images', len(uniq), '-> SAT', res.count(10), 'UNSAT', res.count(20))
random.seed(1); bsample = random.sample(bad, min(3, len(bad)))   # a cover whose root is fixed by every map has none
resb = [run(sl, f'b{i}') for i, sl in enumerate(bsample)]
print('non-satisfying images tested', len(bsample), '-> UNSAT', resb.count(20), 'SAT', resb.count(10))
print('PASS' if res.count(10) == len(uniq) and resb.count(20) == len(bsample) else 'FAIL')
