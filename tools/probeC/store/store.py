# Shortcut store for Probe C (Piraco01 with Claude, 2026-12-12). Python only: keys, lookups, file handling.
#  * LP results by canonical LP key (lpkey.py): equal keys = the same node LP (labels of points and lines do not matter).
#  * A stored closure is a certificate; reused for another node by writing that node's id and FIXED rectangles into it,
#    then chk14node re-checks it exactly. A reuse that does not verify is simply not counted (and the node is solved).
#  * Stored "open" results are only an estimate shortcut (never a claim); they can be switched off (use_open=False).
import json, hashlib, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lpkey import keys
ROOT = os.path.dirname(os.path.abspath(__file__)); DB = os.path.join(ROOT, 'lp_store.jsonl')
def h(k): return hashlib.sha256(repr(k).encode()).hexdigest()[:24]
def load():
    S = {}
    if os.path.exists(DB):
        for l in open(DB):
            if l.strip(): d = json.loads(l); S.setdefault(d['key'], d)
    return S
def read_certs(path):
    C = {}; cur = None
    for l in open(path):
        if l.startswith('NODECERT'): cur = l.split()[1]; C[cur] = [l]
        elif cur is not None:
            C[cur].append(l)
            if l.strip() == 'END': cur = None
    return C
def add(nodesf, outjsonl, certsf, verified, solver):
    """Add the results of one nodelp run (closed only if verified by chk14node)."""
    S = load(); K = dict(keys(nodesf)); C = read_certs(certsf) if os.path.exists(certsf) else {}; n = 0
    with open(DB, 'a') as fo:
        for l in open(outjsonl):
            d = json.loads(l.replace('-inf', '-1e9').replace('nan', 'null')); nid = d['id']
            if nid not in K or K[nid][1] == 'outside': continue
            kk = h(K[nid]); st = 'closed' if nid in verified else ('open' if d['status'] == 'open' else None)
            if st is None or kk in S: continue
            rec = {'key': kk, 'status': st, 'value': d['value'], 'rounds': d.get('rounds'), 'from': os.path.basename(nodesf) + ':' + nid, 'solver': solver}
            if st == 'closed': rec['cert'] = ''.join(C[nid])
            fo.write(json.dumps(rec) + '\n'); S[kk] = rec; n += 1
    return n
def reuse_cert(cert, nid, fixed_line):
    out = []
    for l in cert.splitlines(True):
        if l.startswith('NODECERT'): out.append('NODECERT %s\n' % nid)
        elif l.startswith('FIXED'): out.append(fixed_line)
        else: out.append(l)
    return ''.join(out)
