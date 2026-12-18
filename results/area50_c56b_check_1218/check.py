"""Which open area-50 profiles (results/area50_even2122, 2,512 open at floor 687) would TheLarkInn's pending hub proposal
c56b5b99f84f (on 1c512db5658e, filed 12-18 10:11 UTC) close? Two of its clauses can be decided from shapes alone:
 (a) all areas >= 43 and sum(4 - min side) <= 1  =>  W >= 688;   (b) all areas >= 43 and every row count even  =>  W >= 691.
Shapes are (rows = points, columns = lines), read from the area-50 node files (runs/area50_679/c50_a*.nodes, CASE line
pairs + NODE COUNTS). Usage: python -I check.py NODES_GLOB RESULTS_CSV OUTCSV   (2026-12-18, Claude with Piraco01)"""
import collections, csv, glob, sys
openids = {r['profile']: int(r['total_area']) for r in csv.DictReader(open(sys.argv[2])) if r['status'] == 'open'}
prof = {}
for f in glob.glob(sys.argv[1]):
    sh = None
    for l in open(f):
        t = l.split()
        if not t:
            continue
        if t[0] == 'CASE':
            n = int(t[7]); sh = [(int(t[8 + 2 * i]), int(t[9 + 2 * i])) for i in range(n)]
        elif t[0] == 'NODE' and t[1] in openids:
            k = t.index('COUNTS'); n = int(t[k + 1]); c = list(map(int, t[k + 2:k + 2 + n])); assert n == len(sh)
            prof[t[1]] = [s for s, m in zip(sh, c) for _ in range(m)]
assert len(prof) == len(openids)
assert all(len(L) == 14 and sum(h * w for h, w in L) == openids[i] for i, L in prof.items())
out = []
for i, L in sorted(prof.items()):
    W = openids[i]; all43 = all(h * w >= 43 for h, w in L); S4 = sum(max(0, 4 - min(h, w)) for h, w in L)
    a = all43 and S4 <= 1 and W < 688
    b = all43 and all(h % 2 == 0 for h, w in L) and W < 691
    out.append((i, W, int(all43), S4, 'a' if a else ('b' if b else '-')))
with open(sys.argv[3], 'w', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(['profile', 'total_area', 'all_area_ge43', 'S4', 'closed_by'])
    w.writerows(out)
c = collections.Counter((W, cl) for _, W, _, _, cl in out)
print('open', len(out), 'closed by (a)', sum(1 for o in out if o[4] == 'a'), 'by (b)', sum(1 for o in out if o[4] == 'b'))
print('at W = 687: open', sum(v for (W, _), v in c.items() if W == 687), 'closed', c[(687, 'a')], 'left', c[(687, '-')])
