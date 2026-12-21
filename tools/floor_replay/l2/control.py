"""L2 part 3 positive control (main session). With the rank cap raised (env RK), complete.exe must list EXACTLY the
matrices an independent brute force lists: every edit set E on ones of Z with weight T, edits on exactly the lines of
a small set A (each line >= 1 edit), rank(Z xor E) <= RK. Brute force: itertools over per-column edit subsets.
Usage: python -I control.py"""
import itertools, random, subprocess, os
def line(j, t): return sum(1 << i for i in range(25) if ((i // 5) if j == 0 else ((j - 1) * (i // 5) + i % 5) % 5) == t)
LN = [line(j, t) for j in range(6) for t in range(5)]; ALL = (1 << 25) - 1; ZC = [ALL & ~l for l in LN]
def rank(vs):
    b = []
    for v in vs:
        for x in b: v = min(v, v ^ x)
        if v: b.append(v)
    return len(b)
def brute(A, T, RK):
    off = {a: [1 << p for p in range(25) if ZC[a] >> p & 1] for a in A}
    out = set()
    for counts in itertools.product(range(1, T + 1), repeat=len(A)):
        if sum(counts) != T: continue
        for choice in itertools.product(*[itertools.combinations(off[a], k) for a, k in zip(A, counts)]):
            cols = list(ZC)
            for a, ch in zip(A, choice): cols[a] = ZC[a] ^ sum(ch)
            if rank(cols) <= RK: out.add(tuple(cols))
    return out
random.seed(11); total = 0; agree = 0; found = 0
cases = []
for d, T in ((2, 2), (2, 3), (2, 4), (3, 3), (3, 4)):
    for _ in range(3): cases.append((sorted(random.sample(range(30), d)), T))
for A, T in cases:
    clean = rank([ZC[c] for c in range(30) if c not in A])
    for RK in (clean, clean + 1, clean + 2):
        b = brute(A, T, RK)
        mask = sum(1 << a for a in A)
        r = subprocess.run(['./complete.exe', 'layouts', str(T), '1'], input=f'{mask}\n', capture_output=True, text=True, env=dict(os.environ, RK=str(RK)))
        ours = {tuple(map(int, l.split()[4:])) for l in r.stdout.split('\n') if l.startswith('M ')}
        total += 1; agree += ours == b; found += len(b)
        print(f'A={A} T={T} RK={RK} (clean {clean}): brute {len(b)}, ours {len(ours)}, equal {ours == b}')
print(f'control: {agree}/{total} cases equal; {found} matrices in all')
