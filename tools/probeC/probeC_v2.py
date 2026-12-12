# Probe C driver v2 (Piraco01 with Claude, 2026-12-12; v1 = probeC.py, kept). Python only orchestrates the C++ tools.
# Changes from v1: node LP v7 (bitwise pricing); a SHORTCUT STORE (D:/pnp/runs/probeC_store): engine exports are kept
# and reused (a finished export is seed-deterministic), and node LP results are kept by canonical LP key. A node whose LP
# closed before gets that certificate with its own id and fixed rectangles, re-checked exactly by chk14node; only nodes
# with no verified reuse are solved. Results go back into the store. Below-normal priority; cores file in OUTDIR.
# usage: probeC_v2.py BRANCH DEPTH PROBES SEED ALO AHI OUTDIR [nostore] [useopen]
import sys, os, subprocess, struct, json, re, math, time
br, depth, probes, seed, alo, ahi, outdir = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), int(sys.argv[6]), sys.argv[7]
NOSTORE = 'nostore' in sys.argv[8:]; USEOPEN = 'useopen' in sys.argv[8:]
SROOT = 'D:/pnp/runs/probeC_store'; sys.path.insert(0, SROOT); import store
S = 'D:/pnp/.claude/skills/pequalnp/search'; F = S + '/frame14'; ST = 'D:/pnp/.claude/skills/pequalnp/state'
NODELP = F + '/nodelp_v7.exe'; CHK = F + '/chk14node.exe'; ENGINE = S + '/full_minbare_v11.exe'
BN = 0x00004000   # BELOW_NORMAL_PRIORITY_CLASS
os.makedirs(outdir, exist_ok=True); CORES = os.path.join(outdir, 'cores')
if not os.path.exists(CORES): open(CORES, 'w').write('10\n')
B = ST + '/branches/' + br; meta = json.load(open(B + '.json')); cap = meta['anchor_area']; anchor = meta['anchor']
c2 = {48: 45, 49: 48, 50: 49, 54: 50}[cap]; floor_rest = meta['floor_rest']; xmin = floor_rest + cap - 600
with open(ST + '/full_rects.bin', 'rb') as f:
    n = struct.unpack('<i', f.read(4))[0]; f.seek(4 + 8 * anchor); apm, alm = struct.unpack('<II', f.read(8))
tag = f'{br}_d{depth}'; P = lambda ext: os.path.join(outdir, tag + ext); t0 = time.time()
os.makedirs(SROOT + '/exports', exist_ok=True); exp = f'{SROOT}/exports/{br}_d{depth}_p{probes}_s{seed}.export'
if os.path.exists(exp) and os.path.getsize(exp) > 0 and not NOSTORE: print('export reused from store', exp, flush=True)
else:
    for attempt in range(3):   # engine v10/v11: rare crash with bounds= and threads (about 1 in 20): retry
        r = subprocess.run([ENGINE, B + '.bin', 'export', '13', '1', str(probes), str(seed), str(depth), exp + '.tmp', 'threads=5', 'cores=' + CORES,
                            'lag', 'cross', f'floor={floor_rest}', 'bounds=' + S + '/bounds14.txt', f'anchor={cap}', 'rects=' + B + '.rects', 'area=' + B + '.area', 'sym=' + B + '.sym'],
                           capture_output=True, text=True, cwd=S, creationflags=BN)
        if r.returncode == 0: break
        print('engine crashed (exit %d), retry %d' % (r.returncode, attempt + 1), flush=True)
    j = [l for l in r.stdout.splitlines() if l.startswith('{')]
    if not j: print('EXPORT FAILED', r.returncode, r.stderr[-800:]); sys.exit(1)
    os.replace(exp + '.tmp', exp); print('export', j[-1], flush=True)
W = {}; N = {}
for l in open(exp):
    t = l.split()
    if t[0] == 'W': W[t[1]] = (int(t[2]), float(t[3]))
    elif t[0] == 'NODE': N[t[1]] = [int(x) for x in t[3:]]
allnodes = P('.nodes'); hdrs = {}
with open(allnodes, 'w') as fo:
    for a in range(alo, ahi + 1):
        hdr = subprocess.run([NODELP, 'gen', ST + '/full_rects.bin', str(anchor), '14', str(cap), str(c2), str(xmin), str(a), str(a), '0', '1', '1'],
                             capture_output=True, text=True).stdout.splitlines()[0]
        hdrs[a] = hdr; fo.write(hdr + '\n')
        for pid, m in N.items(): fo.write(f'NODE {pid}_a{a} {len(m)//2 + 1} {apm} {alm} ' + ' '.join(map(str, m)) + '\n')
# shortcut pass
SD = {} if NOSTORE else store.load(); K = dict(store.keys(allnodes)); nodeline = {}
for l in open(allnodes):
    if l.startswith('NODE'): nodeline[l.split()[1]] = l
reuse = {}; cached_open = set()
for nid, k in K.items():
    if k[1] == 'outside': continue
    d = SD.get(store.h(k))
    if d and d['status'] == 'closed': reuse[nid] = d
    elif d and d['status'] == 'open' and USEOPEN: cached_open.add(nid)
verified_reuse = set(); failed_reuse = set()
if reuse:
    with open(P('.reuse.certs'), 'w') as fo:
        for nid, d in reuse.items(): fo.write(store.reuse_cert(d['cert'], nid, 'FIXED ' + ' '.join(nodeline[nid].split()[2:]) + '\n'))
    chk = subprocess.run([CHK, P('.reuse.certs'), CORES], capture_output=True, text=True, creationflags=BN).stdout
    open(P('.reuse.chk.txt'), 'w').write(chk)
    verified_reuse = set(m.group(1) for m in re.finditer(r'^CLOSED (\S+)', chk, re.M)); failed_reuse = set(reuse) - verified_reuse
print('store: %d node LPs, reused closures %d (verified %d, failed %d), cached open %d' % (len(SD), len(reuse), len(verified_reuse), len(failed_reuse), len(cached_open)), flush=True)
skip = verified_reuse | cached_open; solvef = P('.solve.nodes'); nsolve = 0
with open(solvef, 'w') as fo:
    for a in range(alo, ahi + 1):
        fo.write(hdrs[a] + '\n')
        for pid in N:
            nid = f'{pid}_a{a}'
            if nid not in skip: fo.write(nodeline[nid]); nsolve += 1
out = P('.jsonl'); ver_solved = set(); bad = 0; res = {}
if nsolve:
    r = subprocess.run([NODELP, 'solve', solvef, CORES, out, '300'], capture_output=True, text=True, creationflags=BN)
    open(P('.trace'), 'w').write(r.stderr)
    print([l for l in r.stderr.splitlines() if l.startswith('RESULT')][-1], flush=True)
    chk = subprocess.run([CHK, out + '.certs', CORES], capture_output=True, text=True, creationflags=BN).stdout
    open(P('.chk.txt'), 'w').write(chk)
    ver_solved = set(m.group(1) for m in re.finditer(r'^CLOSED (\S+)', chk, re.M)); bad = len(re.findall(r'^NOT_VERIFIED', chk, re.M))
    for l in open(out):
        d = json.loads(l.replace('-inf', '-1e9').replace('nan', 'null')); res[d['id']] = d
    if not NOSTORE: print('store: added', store.add(solvef, out, out + '.certs', ver_solved, 'nodelp_v7 5ee3db1a9321d0d4'), flush=True)
ver = verified_reuse | ver_solved
closed = {pid: all(f'{pid}_a{a}' in ver for a in range(alo, ahi + 1)) for pid in N}
openby = {a: sum(1 for pid in N if f'{pid}_a{a}' not in ver) for a in range(alo, ahi + 1)}
reached = [pid for pid in W if W[pid][0]]; wsum = sum(W[p][1] for p in reached); wclosed = sum(W[p][1] for p in reached if closed.get(p))
secs = [d['secs'] for d in res.values()] or [0]
print(json.dumps({'branch': br, 'depth': depth, 'cases_a': [alo, ahi], 'xmin': xmin, 'probes': probes, 'seed': seed, 'reached': len(reached),
                  'log10_nodes_at_depth': round(math.log10(wsum / probes), 2) if wsum > 0 else None,
                  'closed_nodes': sum(closed.values()), 'closed_share_weighted': round(wclosed / wsum, 4) if wsum else None,
                  'open_count_by_a': openby, 'certs_verified': len(ver), 'from_store': len(verified_reuse), 'store_failed': len(failed_reuse),
                  'cached_open_used': len(cached_open), 'solved': nsolve, 'not_verified': bad,
                  'lp_secs_median': round(sorted(secs)[len(secs)//2], 1), 'lp_secs_total': round(sum(secs), 1), 'wall_s': round(time.time() - t0, 1)}), flush=True)
