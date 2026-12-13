"""Summarise a crawled hub snapshot into markdown tables. usage: summarise.py SNAPDIR > out.md"""
import json, glob, os, sys, collections, datetime
sys.stdout.reconfigure(encoding='utf-8')
S = sys.argv[1]
nodes = json.load(open(os.path.join(S, 'tree.json'), encoding='utf-8'))
full = {os.path.basename(f)[:12]: json.load(open(f, encoding='utf-8')) for f in glob.glob(os.path.join(S, '*.json')) if not f.endswith('tree.json')}
def who(d):
    a = d.get('author') or {}
    return a.get('account') or a.get('role') or a.get('kind') or '?'
st = collections.Counter(n['state'] for n in nodes)
dep = collections.Counter((full[n['id']]['task'].get('depth'), n['state']) for n in nodes if n['id'] in full)
print('Snapshot `%s`: %d pieces. By state: %s.\n' % (os.path.basename(S), len(nodes), ', '.join('%s %d' % kv for kv in st.most_common())))
print('| hub depth | ' + ' | '.join(s for s, _ in st.most_common()) + ' |')
print('|---|' + '---|' * len(st))
for d in sorted({k[0] for k in dep if k[0] is not None}):
    print('| %d | ' % d + ' | '.join(str(dep.get((d, s), 0)) for s, _ in st.most_common()) + ' |')
print()
authors = collections.Counter()
for i, d in full.items():
    for s in d['task'].get('splits') or []:
        pass
    o = d.get('origin') or ''
    if o.startswith('split'): authors[who(d)] += 1
print('Pieces created by certified splits, by the account whose statement it is: ' +
      ', '.join('%s %d' % kv for kv in authors.most_common()) + '.\n')
print('### Settled, verified or accepted pieces\n')
print('| id | depth | state | result | statement author | ask (hub wording, cut) |')
print('|---|---|---|---|---|---|')
for n in sorted(nodes, key=lambda n: (full.get(n['id'], {}).get('task', {}).get('depth') or 0, n['id'])):
    if n['state'] in ('settled', 'verified', 'accepted', 'moot'):
        d = full.get(n['id'], {}); t = d.get('task', {})
        print('| %s | %s | %s | %s | %s | %s |' % (n['id'], t.get('depth'), n['state'], str(n['result'])[:40], who(d), n['plain'][:150].replace('|', '/')))
print('\n### Open or taken pieces (proof tasks)\n')
print('| id | depth | state | holders | tries | statement author | ask (cut) |')
print('|---|---|---|---|---|---|---|')
for n in sorted(nodes, key=lambda n: (full.get(n['id'], {}).get('task', {}).get('depth') or 0, n['id'])):
    if n['state'] in ('open', 'taken'):
        d = full.get(n['id'], {}); t = d.get('task', {})
        print('| %s | %s | %s | %s | %s | %s | %s |' % (n['id'], t.get('depth'), n['state'], n['holders'], n['tries'], who(d), n['plain'][:150].replace('|', '/')))
