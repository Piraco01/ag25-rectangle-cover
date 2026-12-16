# pbenc.py v2 (2026-12-16; v2 adds mode xcut, cross-line counting; v1 = pbenc_v1.py): pseudo-Boolean (OPB) encoder for the t-line restriction of the 25 x 30 AG(2,5) board,
# with explicit counting constraints, for the counting-solver test (RoundingSat).
# Authors and roles: the restriction, types and normal form: lizthegrey (#222671, 20413236, 20414093); the separation
# counting idea ("three row sets cannot separate all twenty ordered pairs of a 5-set") and the suggestion that a
# counting-native solver should help: lizthegrey (20462190). The question (change of technique, design our own tool):
# Piraco01. This encoder: Claude (AI), working with Piraco01. Written from the definitions; mirrors tl3sat v1 semantics.
#
# Model (same as tl3sat v1): U = points of the first t lines of the parallel class of line 0. Rectangle k = row set
# S_k inside U; its columns are the lines missing S_k. Zero (p, l): p in U, l not through p. Covered by k iff p in S_k
# and l misses S_k. With a profile, rectangle k of type T has >= 1 row on each line of T and none on the others;
# rectangles of equal type in non-decreasing lex order of their row vectors (as tl3sat). Without a profile all K
# rectangles are one type (free rows, may be empty = padding), also lex ordered.
# Counting constraints (mode 'cut'; both are implied by the model, so they change no answer):
#   (C1) sep[k,p,r] <-> x[k,p] and not x[k,r], for ordered pairs p != r on the same chosen line;
#        per pair: sum_k sep[k,p,r] >= 1  (zero (p, l) for a line l through r and not p needs such a k);
#   (C2) per k and chosen line L: sum over ordered pairs of L of sep[k,p,r] <= 6  (= s(5-s) <= 6).
# Mode 'xcut' (v2) = 'cut' plus cross-line counting, all implied by the model (brute-force maxima over every row set S
# of the rectangle's type; cols(S) = number of lines missing S):
#   (C3) per k: sum of all y[k,p,l] <= A_T = max |S| cols(S)          (a rectangle covers at most its area)
#   (C4) per k, chosen line i: sum over p on i of y[k,p,l] <= max s_i cols(S)
#   (C5) per k, p: sum_l y[k,p,l] <= M_T,p * x[k,p], M_T,p = max cols(S) over S containing p
#   (C6) sep[k,p,r] for ordered pairs p != r on DIFFERENT chosen lines (the zero (p, l) of the class-0 line l of r
#        needs a rectangle with p in S and r not in S): per pair sum_k sep >= 1; per k and ordered line pair (i, j):
#        sum of sep[k,p,r] (p on i, r on j) <= max s_i (5 - s_j).
# Usage: python -I pbenc.py t K PROFILE|- MODE out.opb   (MODE: plain | cut | xcut)
import sys, itertools

ROWS5 = [34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,138938625,142643714,
         151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,553914433,538452098,539017476,
         541132296,545392688]
NP, NL = 25, 30
LINEPTS = [sum(1 << p for p in range(NP) if ROWS5[p] >> l & 1) for l in range(NL)]
assert all(bin(ROWS5[p]).count('1') == 6 for p in range(NP)) and all(bin(m).count('1') == 5 for m in LINEPTS)
seen, CLASSES = [0] * NL, []
for l in range(NL):
    if not seen[l]:
        c = [j for j in range(NL) if j == l or not (LINEPTS[j] & LINEPTS[l])]
        for j in c: seen[j] = 1
        assert len(c) == 5
        CLASSES.append(c)
assert len(CLASSES) == 6
TYPEMASK = {3: [1, 2, 4, 3, 5, 6, 7], 2: [1, 2, 3]}

def main():
    t, K = int(sys.argv[1]), int(sys.argv[2]); prof = sys.argv[3]; mode = sys.argv[4]; out = sys.argv[5]
    assert mode in ('plain', 'cut', 'xcut')
    lines = CLASSES[0][:t]
    U = [p for L in lines for p in range(NP) if LINEPTS[L] >> p & 1]          # line by line, ascending
    assert len(U) == 5 * t
    lineof = {p: i for i, L in enumerate(lines) for p in range(NP) if LINEPTS[L] >> p & 1}
    if prof == '-':
        types = [None] * K
    else:
        cnt = list(map(int, prof.split(',')))
        assert len(cnt) == len(TYPEMASK[t]) and sum(cnt) == K
        types = [TYPEMASK[t][i] for i in range(len(cnt)) for _ in range(cnt[i])]
    nv = 0
    def new():
        nonlocal nv; nv += 1; return nv
    x = {(k, p): new() for k in range(K) for p in U}
    C = []                                     # constraints as (terms [(coef, lit)], rhs) meaning sum >= rhs
    def clause(lits): C.append(([(1, l) for l in lits], 1))
    # types
    for k, T in enumerate(types):
        if T is None: continue
        for i in range(t):
            pts = [p for p in U if lineof[p] == i]
            if T >> i & 1: clause([x[k, p] for p in pts])
            else:
                for p in pts: clause([-x[k, p]])
    # lex order inside equal types: row vector of k <= row vector of k+1 (bit order: U order, first = most significant)
    for k in range(K - 1):
        if types[k] == types[k + 1]:
            n = len(U)
            terms = [(2 ** (n - 1 - j), x[k + 1, U[j]]) for j in range(n)] + [(-(2 ** (n - 1 - j)), x[k, U[j]]) for j in range(n)]
            C.append((terms, 0))
    # cover
    nzeros = 0; Y = {}
    for p in U:
        for l in range(NL):
            if ROWS5[p] >> l & 1: continue
            nzeros += 1
            others = [q for q in U if LINEPTS[l] >> q & 1]
            ys = []
            for k in range(K):
                if types[k] is not None and not (types[k] >> lineof[p] & 1): continue
                y = new(); ys.append(y); Y[k, p, l] = y
                clause([-y, x[k, p]])
                for q in others: clause([-y, -x[k, q]])
            clause(ys)
    nsep = 0
    if mode in ('cut', 'xcut'):
        sep = {}
        for k in range(K):
            for i in range(t):
                pts = [p for p in U if lineof[p] == i]
                for p, r in itertools.permutations(pts, 2):
                    s = new(); sep[k, p, r] = s; nsep += 1
                    clause([-s, x[k, p]]); clause([-s, -x[k, r]]); clause([s, -x[k, p], x[k, r]])
                C.append(([(-1, sep[k, p, r]) for p, r in itertools.permutations(pts, 2)], -6))      # C2
        for i in range(t):
            pts = [p for p in U if lineof[p] == i]
            for p, r in itertools.permutations(pts, 2):
                C.append(([(1, sep[k, p, r]) for k in range(K)], 1))                               # C1
    if mode == 'xcut':
        Umask = sum(1 << p for p in U)
        linepts = [[p for p in U if lineof[p] == i] for i in range(t)]
        stats = {}
        def tstats(T):
            if T in stats: return stats[T]
            A, Ai, Mp, Bij = 0, [0] * t, {p: 0 for p in U}, {}
            n = len(U)
            for bits in range(1 << n):
                S = [U[j] for j in range(n) if bits >> j & 1]
                si = [sum(1 for q in S if lineof[q] == i) for i in range(t)]
                if T is not None and any((si[i] > 0) != bool(T >> i & 1) for i in range(t)): continue
                Sm = sum(1 << q for q in S)
                cols = sum(1 for l in range(NL) if not (LINEPTS[l] & Sm))
                A = max(A, len(S) * cols)
                for i in range(t): Ai[i] = max(Ai[i], si[i] * cols)
                for q in S: Mp[q] = max(Mp[q], cols)
                for i in range(t):
                    for j in range(t):
                        if i != j: Bij[i, j] = max(Bij.get((i, j), 0), si[i] * (5 - si[j]))
            stats[T] = (A, Ai, Mp, Bij); return stats[T]
        csep = {}
        for k in range(K):
            A, Ai, Mp, Bij = tstats(types[k])
            ys = [(v, p) for (kk, p, l), v in Y.items() if kk == k]
            if ys:
                C.append(([(-1, v) for v, p in ys], -A))                                              # C3
                for i in range(t):
                    yi = [v for v, p in ys if lineof[p] == i]
                    if yi: C.append(([(-1, v) for v in yi], -Ai[i]))                                   # C4
                for p in U:
                    yp = [v for v, q in ys if q == p]
                    if yp: C.append(([(-1, v) for v in yp] + [(Mp[p], x[k, p])], 0))                  # C5
            for i in range(t):
                for j in range(t):
                    if i == j: continue
                    terms = []
                    for p in linepts[i]:
                        for r in linepts[j]:
                            s_ = new(); csep[k, p, r] = s_; nsep += 1
                            clause([-s_, x[k, p]]); clause([-s_, -x[k, r]]); clause([s_, -x[k, p], x[k, r]])
                            terms.append((-1, s_))
                    C.append((terms, -Bij[i, j]))                                                       # C6 cap
        for i in range(t):
            for j in range(t):
                if i == j: continue
                for p in linepts[i]:
                    for r in linepts[j]:
                        C.append(([(1, csep[k, p, r]) for k in range(K)], 1))                          # C6 need
    with open(out, 'w', newline='\n') as f:
        f.write(f'* #variable= {nv} #constraint= {len(C)}\n')
        f.write(f'* pbenc v2 t={t} K={K} profile={prof} mode={mode} zeros={nzeros} sep={nsep}\n')
        for terms, rhs in C:
            f.write(' '.join(f'{"+" if c >= 0 else "-"}{abs(c)} {"x" if lit > 0 else "~x"}{abs(lit)}' for c, lit in terms) + f' >= {rhs} ;\n')
    with open(out + '.map', 'w', newline='\n') as f:
        f.write(f'# U {" ".join(map(str, U))}\n# types {" ".join(str(T) for T in types)}\n')
        for (k, p), v in x.items(): f.write(f'{k} {p} {v}\n')
    print(f'vars {nv} constraints {len(C)} zeros {nzeros} sep {nsep}')

if __name__ == '__main__':
    main()
