"""L2 part 5 positive control (main session): with the rank cap raised (env RK), complete3.exe must list EXACTLY the
matrices an independent brute force lists: S = Z + E over GF(3), E on ones of Z with entries +-1, exactly T changed
cells, changes on exactly the lines of a small set A (each >= 1), GF(3) rank(S) <= RK. Brute force: itertools over
per-column point subsets and signs; rank by row reduction over integers mod 3 (separate code).
Usage: python -I control3.py"""
import itertools, random, subprocess, os
def line(j, t): return {i for i in range(25) if ((i // 5) if j == 0 else ((j - 1) * (i // 5) + i % 5) % 5) == t}
LN = [line(j, t) for j in range(6) for t in range(5)]
Z = [[0 if p in LN[c] else 1 for p in range(25)] for c in range(30)]
def rk3(vs):
    rows = [list(v) for v in vs]; r = 0
    for col in range(25):
        piv = next((i for i in range(r, len(rows)) if rows[i][col] % 3), None)
        if piv is None: continue
        rows[r], rows[piv] = rows[piv], rows[r]; inv = 1 if rows[r][col] == 1 else 2
        rows[r] = [(x * inv) % 3 for x in rows[r]]
        for i in range(len(rows)):
            if i != r and rows[i][col]:
                f = rows[i][col]; rows[i] = [(a - f * b) % 3 for a, b in zip(rows[i], rows[r])]
        r += 1
    return r
def enc(col): return f"{sum(1 << p for p in range(25) if col[p] == 1)}:{sum(1 << p for p in range(25) if col[p] == 2)}"
class Ech:
    """Echelon basis mod 3 (separate code from complete3's bit-mask arithmetic)."""
    def __init__(self): self.rows = []  # (pivot, row normalized to 1 at pivot)
    def copy(self): e = Ech(); e.rows = list(self.rows); return e
    def add(self, v):
        v = list(v)
        for p, r in self.rows:
            if v[p]: f = v[p]; v = [(a - f * b) % 3 for a, b in zip(v, r)]
        for p in range(25):
            if v[p]:
                inv = 1 if v[p] == 1 else 2; self.rows.append((p, [(x * inv) % 3 for x in v])); return True
        return False
def brute(A, T):
    """all S on lines A with exactly T changes; returns {encoded matrix: rank}"""
    off = {a: [p for p in range(25) if Z[a][p]] for a in A}
    base = Ech(); [base.add(Z[c]) for c in range(30) if c not in A]; c0 = len(base.rows)
    out = {}
    for counts in itertools.product(range(1, T + 1), repeat=len(A)):
        if sum(counts) != T: continue
        per = []
        for a, k in zip(A, counts):
            opts = []
            for pts in itertools.combinations(off[a], k):
                for sg in itertools.product((1, 2), repeat=k):
                    col = list(Z[a])
                    for p, s in zip(pts, sg): col[p] = (col[p] + s) % 3
                    opts.append(col)
            per.append(opts)
        for choice in itertools.product(*per):
            e = base.copy(); rk = c0 + sum(e.add(col) for col in choice)
            cols = [list(Z[c]) for c in range(30)]
            for a, col in zip(A, choice): cols[a] = col
            out[tuple(enc(c) for c in cols)] = rk
    return out
random.seed(13); total = agree = found = 0
# Restrictive cases: GF(3) rank(Z) = 25, so the cap only bites when the clean columns have rank < 25. Lines of one
# parallel class do that: 2 parallel lines leave clean rank 24, 3 leave 23. Caps: clean + 0, clean + 1, both < 25
# (plus clean - 1, where nothing may exist). T = d, d + 1, d + 2 exercises single, new-direction and multi-edit paths.
def parallel(k):
    j = random.randrange(6); return sorted(5 * j + t for t in random.sample(range(5), k))
cases = [(parallel(2), T) for T in (2, 3, 4) for _ in range(2)] + [(parallel(3), T) for T in (3, 4) for _ in range(2)] + \
        [(sorted(parallel(2) + [random.choice([c for c in range(30)])]), 3) for _ in range(2)]
cases = [(sorted(set(A)), T) for A, T in cases if len(set(A)) <= T]
for A, T in cases:
    clean = rk3([Z[c] for c in range(30) if c not in A])
    allm = brute(A, T)
    for RK in sorted({clean - 1, clean, min(clean + 1, 24)}):
        b = {m for m, k in allm.items() if k <= RK}
        mask = sum(1 << a for a in A)
        r = subprocess.run(['./complete3.exe', str(T), '1'], input=f'{mask}\n', capture_output=True, text=True, env=dict(os.environ, RK=str(RK)))
        ours = {tuple(l.split()[4:]) for l in r.stdout.split('\n') if l.startswith('M ')}
        total += 1; agree += ours == b; found += len(b)
        print(f'A={A} T={T} RK={RK} (clean {clean}): brute {len(b)}, ours {len(ours)}, equal {ours == b}' + ('' if r.returncode == 0 else f' EXIT {r.returncode}'))
print(f'control: {agree}/{total} cases equal; {found} matrices in all')
