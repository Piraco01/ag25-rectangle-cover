"""L2 part 8c: merge the shards of clique8c.py and compare with the certificate. Usage: python -I clique8c_merge.py <kit dir> n"""
import sys, json, collections
kit, n = sys.argv[1], int(sys.argv[2]); res = []; diff = collections.Counter()
for k in range(n):
    d = json.load(open('clique8c_shard_%dof%d.json' % (k, n))); res += [tuple(x) for x in d['res']]; diff.update(d['diff'])
certs = json.load(open(kit + '/certificates/clique.json')); km = {c['index']: c['margin'] for c in certs}
assert sorted(i for i, m in res) == sorted(km), 'some certificate not evaluated'
res.sort()
with open('clique8c.out', 'w', newline='\n') as f:
    for i, m in res: f.write('%d %d\n' % (i, m))
oe = {i for i, m in res if m > 0}; ke = {i for i, m in res if km[i] > 0}
print('histograms', len(res), 'excluded ours', len(oe), 'kit', len(ke), 'left ours', len(res) - len(oe), 'kit', len(res) - len(ke))
print('excluded by us only', len(oe - ke), 'by the kit only', len(ke - oe), 'margins different', sum(m != km[i] for i, m in res))
print('differences from the certificate:', dict(diff))
print('smallest positive margin (margin, index)', min((m, i) for i, m in res if m > 0))
print('largest non-positive margin (margin, index)', max((m, i) for i, m in res if m <= 0))
