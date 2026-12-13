"""Crawl the hub's AG25-COVER-AREA54 cut tree (read-only og show --json). usage: crawl.py OUTDIR [ROOT]"""
import json, subprocess, sys, os, time
sys.stdout.reconfigure(encoding='utf-8')
OG = ['python', '-I', os.path.expanduser('~/.local/share/opengoat/og.pyz').replace('\\', '/')]
out = sys.argv[1]; root = sys.argv[2] if len(sys.argv) > 2 else 'e69ce9fa40a1'
os.makedirs(out, exist_ok=True)
env = dict(os.environ, PYTHONIOENCODING='utf-8')
seen, todo, nodes = set(), [(root, None, 0)], []
while todo:
    tid, par, dep = todo.pop(0)
    if tid[:12] in seen: continue
    seen.add(tid[:12])
    r = subprocess.run(OG + ['show', tid[:16], '--json'], capture_output=True, text=True, encoding='utf-8', env=env)
    try: d = json.loads(r.stdout); t = d['task']
    except Exception as e:
        print('ERR', tid[:12], r.stdout[:200], r.stderr[:200]); continue
    json.dump(d, open(os.path.join(out, tid[:12] + '.json'), 'w', encoding='utf-8'), ensure_ascii=False)
    kids = []
    for s in t.get('splits') or []: kids += s.get('children') or []
    for k in t.get('children') or []:
        if k not in kids: kids.append(k)
    rests = {x['task'][:12]: x.get('rests') for x in t.get('deps') or []}
    nodes.append(dict(id=tid[:12], parent=par, depth=dep, state=t.get('state'), result=t.get('result'),
                      kind=t.get('kind'), price=t.get('price'), holders=(t.get('counts') or {}).get('holders'),
                      tries=(t.get('counts') or {}).get('tries'), nsplits=len(t.get('splits') or []),
                      kids=[k[:12] for k in kids], rests=rests, progress=t.get('progress'),
                      dead_cuts=len(t.get('dead_cuts') or []), author=(d.get('author') or {}),
                      plain=(t.get('ask') or {}).get('plain', '')[:400]))
    print(dep, tid[:12], t.get('state'), t.get('result'), 'kids', len(kids), flush=True)
    for k in kids: todo.append((k, tid[:12], dep + 1))
json.dump(nodes, open(os.path.join(out, 'tree.json'), 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
print('nodes', len(nodes))
