# Close the shape-count vectors of one case in BOXES (nodelp v16 CRANGE nodes), splitting open boxes.
# Authors and roles: shape-profile casework, local count caps, degree rule and saturated-pair cut: coolman-377;
# LP and charge certificates: michaelreaton's method; boxes, this driver: Piraco01 with Claude (2026-12-12).
# Python only orchestrates: the LPs run in nodelp (C++, threads, live cores file, below-normal priority).
#
# usage: python -I boxdrive.py NODEFILE NODELP CORESFILE OUTDIR [maxlevels] [minbox] [startsize]
#   NODEFILE: one CASE line and its NODE ... COUNTS lines (as written by mkcounts.py)
#   Each level writes OUTDIR/levelK.nodes, runs nodelp on it, and splits every open box on the shape whose count
#   range is widest (at the median of its profiles), shrinking each child to the bounding box of its profiles.
#   A box with at most minbox profiles (default 1) is sent as its single COUNTS nodes. Before the first LP the profiles
#   are split (same rule, no LP) into boxes of at most startsize profiles (default 64): a wide box has wide local
#   caps and so millions of point profiles (the whole case), which is slow and does not close (tested 12-12). Results: OUTDIR/summary.json;
#   every closed box's certificate is in OUTDIR/levelK.jsonl.certs (check with chk14node v9).
import sys, os, json, subprocess, time
nodef, nodelp, coresf, outd = sys.argv[1:5]
maxlev = int(sys.argv[5]) if len(sys.argv) > 5 else 30
minbox = int(sys.argv[6]) if len(sys.argv) > 6 else 1
startsize = int(sys.argv[7]) if len(sys.argv) > 7 else 64
os.makedirs(outd, exist_ok=True)
L = [l for l in open(nodef).read().split('\n') if l.strip()]
board = ''
if L[0].startswith('BOARD'): board = L[0] + '\n'; L = L[1:]   # q != 5
case = L[0]; assert case.startswith('CASE')
profs = []
for l in L[1:]:
    t = l.split(); assert t[0] == 'NODE' and t[2] == '0' and t[3] == 'COUNTS'
    profs.append(tuple(map(int, t[5:5 + int(t[4])])))
n = len(profs[0])
def bbox(P): return [min(p[i] for p in P) for i in range(n)], [max(p[i] for p in P) for i in range(n)]
def split(lo, hi, P):
    sh = max(range(n), key=lambda i: hi[i] - lo[i])
    vals = sorted(p[sh] for p in P); cut = vals[len(vals) // 2]
    A = [p for p in P if p[sh] <= cut]; B = [p for p in P if p[sh] > cut]
    if not B: A = [p for p in P if p[sh] < cut]; B = [p for p in P if p[sh] >= cut]
    return [(bbox(x), x) for x in (A, B) if x]
work = [(bbox(profs), profs)]   # (box, profiles inside)
while any(len(P) > startsize for _, P in work):   # split to small boxes before any LP
    nw = []
    for (lo, hi), P in work: nw += split(lo, hi, P) if len(P) > startsize else [((lo, hi), P)]
    work = nw
print('start: %d boxes of at most %d profiles' % (len(work), startsize), flush=True)
summary = {'case': case, 'profiles': len(profs), 'levels': []}
closed_profiles = 0; open_single = []
for lev in range(maxlev):
    if not work: break
    lines = [case]; idx = {}
    for k, ((lo, hi), P) in enumerate(work):
        if len(P) <= minbox:
            for m, p in enumerate(P):
                nid = 'L%d_b%d_p%d' % (lev, k, m); idx[nid] = (k, [p]); lines.append('NODE %s 0 COUNTS %d %s' % (nid, n, ' '.join(map(str, p))))
        else:
            nid = 'L%d_b%d' % (lev, k); idx[nid] = (k, P); lines.append('NODE %s 0 CRANGE %d %s %s' % (nid, n, ' '.join(map(str, lo)), ' '.join(map(str, hi))))
    nf = os.path.join(outd, 'level%d.nodes' % lev); open(nf, 'w', newline='\n').write(board + '\n'.join(lines) + '\n')
    jf = os.path.join(outd, 'level%d.jsonl' % lev); t0 = time.time()
    subprocess.run([nodelp, 'solve', nf, coresf, jf, '2000'], stdout=subprocess.DEVNULL, stderr=open(jf + '.log', 'w'))
    R = {}
    for l in open(jf):
        r = json.loads(l.replace('nan', 'null').replace('-inf', 'null').replace('inf', 'null')); R[r['id']] = r
    nxt = []; cl_here = 0; nodes_here = len(idx); closed_nodes = 0
    for nid, (k, P) in idx.items():
        st = R.get(nid, {}).get('status')
        if st == 'closed': closed_profiles += len(P); cl_here += len(P); closed_nodes += 1; continue
        if len(P) == 1: open_single.append(P[0]); continue
        lo, hi = work[k][0]
        nxt += split(lo, hi, P)
    summary['levels'].append({'level': lev, 'nodes': nodes_here, 'closed_nodes': closed_nodes, 'profiles_closed': cl_here, 'seconds': round(time.time() - t0, 1), 'boxes_next': len(nxt)})
    print('level %d: %d nodes, %d closed, %d profiles closed, %.1f s, %d boxes next' % (lev, nodes_here, closed_nodes, cl_here, time.time() - t0, len(nxt)), flush=True)
    work = nxt
summary['closed_profiles'] = closed_profiles; summary['open_profiles'] = len(open_single) + sum(len(P) for _, P in work)
summary['open_list'] = [list(p) for p in open_single]
json.dump(summary, open(os.path.join(outd, 'summary.json'), 'w'), indent=1)
print('closed %d of %d profiles; open %d' % (closed_profiles, len(profs), summary['open_profiles']))
