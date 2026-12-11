"""Independent check (Piraco01 and Claude, 2026-12-11) of coolman-377's q = 16 claim: a Denniston maximal arc of
degree n in AG(2, q), q = 2^h, gives an all-zero rectangle of the q^2 x (q^2 + q) non-incidence matrix with
(n-1)q + n points and q(q-n+1)/n - 1 affine lines (the line at infinity is the one external projective line lost).
Denniston: F(x, y) = x^2 + b x y + y^2 irreducible over GF(q), A an additive subgroup of order n;
the arc is {(x, y) : F(x, y) in A}. Everything below is exact finite-field arithmetic; nothing is assumed."""
import itertools, sys

def gf(h, poly):                      # GF(2^h) with modulus poly (bit mask including x^h)
    q = 1 << h
    def mul(a, b):
        r = 0
        while b:
            if b & 1: r ^= a
            b >>= 1; a <<= 1
            if a & q: a ^= poly
        return r
    return q, mul

def check(h, poly, n):
    q, mul = gf(h, poly)
    # b with F irreducible: F(x, y) = 0 only at (0, 0)
    for b in range(1, q):
        if all(mul(x, x) ^ mul(b, mul(x, y)) ^ mul(y, y) for x in range(q) for y in range(q) if (x, y) != (0, 0)):
            break
    else:
        raise SystemExit('no irreducible form found')
    # additive subgroup A of order n: span of the first log2(n) powers of 2 (independent over GF(2))
    k = n.bit_length() - 1
    A = {0}
    for g in [1 << i for i in range(k)]:
        A |= {a ^ g for a in A}
    assert len(A) == n
    F = lambda x, y: mul(x, x) ^ mul(b, mul(x, y)) ^ mul(y, y)
    arc = {(x, y) for x in range(q) for y in range(q) if F(x, y) in A}
    lines = [frozenset((x, mul(m, x) ^ c) for x in range(q)) for m in range(q) for c in range(q)]
    lines += [frozenset((c, y) for y in range(q)) for c in range(q)]          # q^2 + q affine lines
    assert len(lines) == q * q + q and all(len(L) == q for L in lines)
    meets = [len(L & arc) for L in lines]
    assert set(meets) <= {0, n}, sorted(set(meets))                             # maximal arc: every line meets 0 or n
    ext = [L for L, m in zip(lines, meets) if m == 0]
    # rectangle check: no external line contains an arc point (the all-zero condition, checked cell by cell)
    assert all(p not in L for p in arc for L in ext)
    return q, b, len(arc), len(ext)

if __name__ == '__main__':
    for h, poly, n in [(2, 0b111, 2), (3, 0b1011, 2), (3, 0b1011, 4), (4, 0b10011, 2), (4, 0b10011, 4), (4, 0b10011, 8)]:
        q, b, P, L = check(h, poly, n)
        print(f'q={q:2d} degree n={n}: arc {P} points, {L} external affine lines, rectangle {P} x {L} = {P*L}'
              f'  (formula: {(n-1)*q+n} x {q*(q-n+1)//n - 1})')
