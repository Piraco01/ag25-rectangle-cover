# Probe C orchestration (Python only starts the C++ tools and reads their output).
# For one branch and depth: engine export (v11) -> node file with every open case a = ALO..AHI (anchor prepended)
# -> nodelp v5 -> chk14node. A node counts as closed only if EVERY case a closes with a verified certificate.
import sys, os, subprocess, struct, json, re, math
br, depth, probes, seed, alo, ahi = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), int(sys.argv[6])
C = os.path.dirname(os.path.abspath(__file__)); CORES = os.path.join(C, 'cores')
S = 'D:/pnp/.claude/skills/pequalnp/search'; F = S + '/frame14'; ST = 'D:/pnp/.claude/skills/pequalnp/state'
B = ST + '/branches/' + br; meta = json.load(open(B + '.json')); cap = meta['anchor_area']; anchor = meta['anchor']
c2 = {48: 45, 49: 48, 50: 49, 54: 50}[cap]; floor_rest = meta['floor_rest']; xmin = floor_rest + cap - 600
with open(ST + '/full_rects.bin', 'rb') as f:
    n = struct.unpack('<i', f.read(4))[0]; f.seek(4 + 8 * anchor); apm, alm = struct.unpack('<II', f.read(8))
tag = f'{br}_d{depth}'; exp = os.path.join(C, tag + '.export'); nodes = os.path.join(C, tag + '.nodes'); out = os.path.join(C, tag + '.jsonl')
for attempt in range(3):   # engine v10/v11 has a rare thread race with bounds= (about 1 run in 20 crashes before printing; output of a finished run is seed-deterministic): retry
  r = subprocess.run([S + '/full_minbare_v11.exe', B + '.bin', 'export', '13', '1', str(probes), str(seed), str(depth), exp, 'threads=5', 'cores=' + CORES,
                    'lag', 'cross', f'floor={floor_rest}', 'bounds=' + S + '/bounds14.txt', f'anchor={cap}', 'rects=' + B + '.rects', 'area=' + B + '.area', 'sym=' + B + '.sym'],
                   capture_output=True, text=True, cwd=S)
  if r.returncode == 0: break
  print('engine crashed (exit %d), retry %d' % (r.returncode, attempt + 1), flush=True)
j = [l for l in r.stdout.splitlines() if l.startswith('{')]
if not j: print('EXPORT FAILED', r.returncode, r.stderr[-800:]); sys.exit(1)
print('export', j[-1], flush=True)
W = {}; N = {}
for l in open(exp):
    t = l.split()
    if t[0] == 'W': W[t[1]] = (int(t[2]), float(t[3]))
    elif t[0] == 'NODE': N[t[1]] = [int(x) for x in t[3:]]
with open(nodes, 'w') as fo:
    for a in range(alo, ahi + 1):
        hdr = subprocess.run([F + '/nodelp_v5.exe', 'gen', ST + '/full_rects.bin', str(anchor), '14', str(cap), str(c2), str(xmin), str(a), str(a), '0', '1', '1'],
                             capture_output=True, text=True).stdout.splitlines()[0]
        fo.write(hdr + '\n')
        for pid, m in N.items(): fo.write(f'NODE {pid}_a{a} {len(m)//2 + 1} {apm} {alm} ' + ' '.join(map(str, m)) + '\n')
r = subprocess.run([F + '/nodelp_v5.exe', 'solve', nodes, CORES, out, '300'], capture_output=True, text=True)
print([l for l in r.stderr.splitlines() if l.startswith('RESULT')][-1], flush=True)
chk = subprocess.run([F + '/chk14node.exe', out + '.certs', CORES], capture_output=True, text=True).stdout
ver = set(m.group(1) for m in re.finditer(r'^CLOSED (\S+)', chk, re.M)); bad = len(re.findall(r'^NOT_VERIFIED', chk, re.M))
res = {}
for l in open(out):
    l = l.replace('-inf', '-1e9').replace('nan', 'null'); d = json.loads(l); res[d['id']] = d
closed = {pid: all(f'{pid}_a{a}' in ver for a in range(alo, ahi + 1)) for pid in N}
openby = {a: sum(1 for pid in N if f'{pid}_a{a}' not in ver) for a in range(alo, ahi + 1)}
reached = [pid for pid in W if W[pid][0]]; wsum = sum(W[p][1] for p in reached)
wclosed = sum(W[p][1] for p in reached if closed.get(p))
secs = [d['secs'] for d in res.values()]
print(json.dumps({'branch': br, 'depth': depth, 'cases_a': [alo, ahi], 'xmin': xmin, 'probes': probes, 'reached': len(reached),
                  'log10_nodes_at_depth': round(math.log10(wsum / probes), 2) if wsum > 0 else None,
                  'closed_nodes': sum(closed.values()), 'closed_share_weighted': round(wclosed / wsum, 4) if wsum else None,
                  'open_count_by_a': openby, 'certs_verified': len(ver), 'not_verified': bad,
                  'lp_secs_median': round(sorted(secs)[len(secs)//2], 1), 'lp_secs_total': round(sum(secs), 1)}), flush=True)
