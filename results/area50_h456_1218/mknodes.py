"""Pick open area-50 profiles from results/area50_even2122 and write node files for nodelp v22.
Usage: python -I mknodes.py RESULTS_CSV NODES_GZ N OUT_PREFIX   (N = 0: all open; else the N with the smallest LP value)"""
import csv, gzip, sys
rows = [r for r in csv.DictReader(open(sys.argv[1])) if r['status'] == 'open']
rows.sort(key=lambda r: float(r['even2122_value']))
N = int(sys.argv[3]); pick = {r['profile'] for r in (rows[:N] if N else rows)}
cases, got = {}, []
case = None
for l in gzip.open(sys.argv[2], 'rt'):
    t = l.split()
    if not t: continue
    if t[0] == 'CASE': case = l.rstrip('\n')
    elif t[0] == 'NODE' and t[1] in pick: got.append((case, l.rstrip('\n')))
assert len(got) == len(pick), (len(got), len(pick))
for suf, add in (('h', ' H456'), ('reg', '')):
    with open(sys.argv[4] + '_' + suf + '.nodes', 'w', newline='\n') as f:
        last = None
        for c, n in got:
            if c != last: f.write(c + '\n'); last = c
            f.write(n + add + '\n')
print(len(got), 'nodes; LP values', rows[0]['even2122_value'], '..', [r for r in rows if r['profile'] in pick][-1]['even2122_value'])
