# checkpb.py v1 (2026-12-16): independent cover check of a RoundingSat model for a pbenc.py OPB.
# Claude (AI), working with Piraco01. Usage: python -I checkpb.py out.opb.map solver_output
import sys
ROWS5 = [34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,138938625,142643714,
         151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,553914433,538452098,539017476,
         541132296,545392688]
NL = 30
LP = [sum(1 << p for p in range(25) if ROWS5[p] >> l & 1) for l in range(NL)]
mp = open(sys.argv[1]).read().split('\n')
U = list(map(int, mp[0].split()[2:])); types = mp[1].split()[2:]
var = {}
for l in mp[2:]:
    if l.strip(): k, p, v = map(int, l.split()); var[k, p] = v
true = set()
for l in open(sys.argv[2]):
    if l.startswith('v '):
        for tok in l.split()[1:]:
            if tok.startswith('x'): true.add(int(tok[1:]))
K = len(types)
S = [[p for p in U if var[k, p] in true] for k in range(K)]
cols = [[l for l in range(NL) if not any(ROWS5[p] >> l & 1 for p in S[k])] for k in range(K)]
unc = [(p, l) for p in U for l in range(NL) if not ROWS5[p] >> l & 1 and not any(p in S[k] and l in cols[k] for k in range(K))]
lines = sorted({l for l in range(NL) if all(LP[l] >> p & 1 == 0 or p in U for p in range(25)) and bin(LP[l] & sum(1 << p for p in U)).count('1') == 5})
bad = []
for k, T in enumerate(types):
    if T == 'None': continue
    T = int(T)
    for i, L in enumerate(lines):
        has = any(LP[L] >> p & 1 for p in S[k])
        if has != bool(T >> i & 1): bad.append(k)
print('COVER_OK' if not unc and not bad else f'COVER_BAD uncovered {len(unc)} typebad {sorted(set(bad))}')
