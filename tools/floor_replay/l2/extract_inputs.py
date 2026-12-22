"""L2 part 6 (main session): extract the INHERITED inputs (data, not claims) from coolman-377's kit: the 686 shape
envelope row F (checkpoint()[1][0]: F[u] = least P compatible with sum u <= u... as the kit uses it: shape bound fails
when F[min(b, 91)] > P), the shape-profile count, and the 31 inherited price pairs (tau, gamma, p_1..p_13 per shore)
from transfer.json. Their K values are NOT used; we recompute K. Usage: python -I extract_inputs.py <kit dir>"""
import sys, json, hashlib
kit = sys.argv[1]; sys.path.insert(0, kit)
import os; os.chdir(kit)
from checkpoint import checkpoint
n, table, pairs, _ = checkpoint()
t = json.load(open('transfer.json'))
out = dict(shape_profiles=n, F=list(table[0]), table_rows=len(table),
           pairs=[dict(tau=p['tau'], shores=[p['pair'][a][0] for a in (0, 1)]) for p in t['pairs']])
s = json.dumps(out, sort_keys=True)
open(sys.argv[2], 'w').write(s)
print('F length', len(out['F']), 'first', out['F'][:5], 'last', out['F'][-3:], 'pairs', len(out['pairs']), 'taus', sorted({tuple(p['tau']) for p in out['pairs']}), 'sha16', hashlib.sha256(s.encode()).hexdigest()[:16])
