"""Patrol the hub's AG25-COVER-AREA54 tree + AG25 GitHub threads. Read-only.
usage: patrol.py   (crawls a new snapshot, diffs it against the last one, checks GitHub; prints a report)"""
import json, os, subprocess, sys, glob, datetime
sys.stdout.reconfigure(encoding='utf-8')
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
now = datetime.datetime.utcnow()
snaps = sorted(d for d in glob.glob('snap_*') if os.path.exists(os.path.join(d, 'tree.json')))
prev = snaps[-1] if snaps else None
new = 'snap_' + now.strftime('%Y%m%d_%H%M')
subprocess.run([sys.executable, '-I', 'crawl.py', new], capture_output=True, text=True, encoding='utf-8')
T = {n['id']: n for n in json.load(open(os.path.join(new, 'tree.json'), encoding='utf-8'))}
print('PATROL', now.strftime('%F %H:%M'), 'UTC | nodes', len(T), '| open', sum(n['state'] == 'open' for n in T.values()),
      '| taken', sum(n['state'] == 'taken' for n in T.values()), '| prev', prev)
changes = []
if prev:
    P = {n['id']: n for n in json.load(open(os.path.join(prev, 'tree.json'), encoding='utf-8'))}
    for i, n in T.items():
        o = P.get(i)
        if not o: changes.append('NEW piece %s depth %d state %s: %s' % (i, n['depth'], n['state'], n['plain'][:140])); continue
        for k in ('state', 'result', 'nsplits', 'dead_cuts', 'tries', 'rests'):
            if o.get(k) != n.get(k): changes.append('%s %s: %s -> %s' % (i, k, o.get(k), n.get(k)))
    for i in P:
        if i not in T: changes.append('GONE piece %s' % i)
# thread lines on every piece (says, verdicts, proposals) newer than the previous snapshot
since = None
if prev:
    since = datetime.datetime.strptime(prev[5:], '%Y%m%d_%H%M') if prev[5:].count('_') == 1 else None
if since:
    ms = (since - datetime.datetime(1970, 1, 1)).total_seconds() * 1000
    for f in glob.glob(os.path.join(new, '*.json')):
        if f.endswith('tree.json'): continue
        t = json.load(open(f, encoding='utf-8'))['task']
        for e in (t.get('timeline') or {}).get('events', []):
            if e.get('at', 0) > ms:
                a = e.get('author') or {}
                changes.append('EVENT %s %s %s by %s' % (os.path.basename(f)[:12], datetime.datetime.utcfromtimestamp(e['at'] / 1000).strftime('%m-%d %H:%M'),
                                                         e.get('kind'), a.get('account') or a.get('role')))
for c in changes: print(' ', c)
if prev and not changes: print('  no change in the tree')
# GitHub: new discussions mentioning AG25, and replies in our megathread + pointer threads
cut = (since or now - datetime.timedelta(hours=2)).strftime('%Y-%m-%dT%H:%M:%SZ')
q = 'query{search(query:"repo:open-goat/pequalnp-proofs AG25",type:DISCUSSION,first:20){nodes{... on Discussion{number title createdAt updatedAt author{login}}}}}'
r = subprocess.run(['gh', 'api', 'graphql', '-f', 'query=' + q], capture_output=True, text=True, encoding='utf-8')
try:
    for d in json.loads(r.stdout)['data']['search']['nodes']:
        if d and d['updatedAt'] >= cut: print('  GH #%d updated %s [%s] %s' % (d['number'], d['updatedAt'][:16], d['author']['login'], d['title'][:90]))
except Exception as e: print('  GH search failed', e)
for n in (222671, 222692, 222690, 222691, 222696, 37904, 222457, 139835, 79237, 214988):
    q = 'query{repository(owner:"open-goat",name:"pequalnp-proofs"){discussion(number:%d){comments(last:20){nodes{author{login} createdAt url replies(last:20){nodes{author{login} createdAt url}}}}}}}' % n
    r = subprocess.run(['gh', 'api', 'graphql', '-f', 'query=' + q], capture_output=True, text=True, encoding='utf-8')
    try:
        for c in json.loads(r.stdout)['data']['repository']['discussion']['comments']['nodes']:
            for x in [c] + c['replies']['nodes']:
                if x['createdAt'] >= cut and x['author'] and x['author']['login'] != 'Piraco01':
                    print('  REPLY #%d %s %s %s' % (n, x['author']['login'], x['createdAt'][:16], x['url']))
    except Exception as e: print('  thread', n, 'failed', e)
