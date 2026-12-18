"""Export the open area-50 profiles at floor 687 with their 14 shapes (rows, columns) = (points of the 25 rows,
lines of the 30 columns). Open = open in results/area50_h456_1218/h456_results.csv. Shapes from the node files
runs/area50_679/c50_a*.nodes (CASE shape list + NODE COUNTS). Usage:
python -I export.py NODES_GLOB H456_RESULTS_CSV RESIDUAL57_CSV OUTDIR   (2026-12-18, Claude with Piraco01)"""
import csv, glob, sys, collections
res = {r['profile']: r for r in csv.DictReader(open(sys.argv[2])) if r['status'] == 'open'}
r57 = {r['profile'] for r in csv.DictReader(open(sys.argv[3]))}
prof = {}
for f in glob.glob(sys.argv[1]):
    sh = None
    for l in open(f):
        t = l.split()
        if not t: continue
        if t[0] == 'CASE': n = int(t[7]); sh = [(int(t[8 + 2 * i]), int(t[9 + 2 * i])) for i in range(n)]
        elif t[0] == 'NODE' and t[1] in res:
            k = t.index('COUNTS'); n = int(t[k + 1]); c = list(map(int, t[k + 2:k + 2 + n])); assert n == len(sh)
            prof[t[1]] = sorted([s for s, m in zip(sh, c) for _ in range(m)], key=lambda s: (-s[0] * s[1], -s[0]))
assert len(prof) == len(res) and r57 <= set(prof)
for p, L in prof.items():
    assert len(L) == 14 and sum(h * w for h, w in L) == int(res[p]['total_area']) and max(h * w for h, w in L) == 50
    assert sum(h * w == 50 for h, w in L) == int(p.split('_a')[1])
hdr = ['profile', 'total_area', 'n_area50', 'lp_value_even2122', 'one_area42_residual'] + ['shape%d' % i for i in range(1, 15)]
def write(path, ids):
    with open(path, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n'); w.writerow(hdr)
        for p in sorted(ids, key=lambda p: (int(res[p]['total_area']), float(res[p]['value_even2122']), p)):
            w.writerow([p, res[p]['total_area'], p.split('_a')[1], res[p]['value_even2122'], int(p in r57)] + ['%dx%d' % s for s in prof[p]])
write(sys.argv[4] + '/area50_open_2511.csv', prof)
write(sys.argv[4] + '/area50_residual57.csv', r57)
print(len(prof), 'open;', len(r57), 'residual;', sorted(collections.Counter(int(res[p]['total_area']) for p in prof).items()))
