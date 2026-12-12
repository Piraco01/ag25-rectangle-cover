# Re-check every closure in the shortcut store (lp_store.jsonl or .gz) with chk14node; prints one RESULT line.
import sys, os, re, json, gzip, subprocess, tempfile
p = sys.argv[1]; BIN = sys.argv[2] if len(sys.argv) > 2 else 'D:/pnp/.claude/skills/pequalnp/search/frame14'
op = gzip.open if p.endswith('.gz') else open; recs = [json.loads(l) for l in op(p, 'rt') if l.strip()]
closed = [r for r in recs if r['status'] == 'closed']; nopen = len(recs) - len(closed)
tf = tempfile.NamedTemporaryFile('w', suffix='.certs', delete=False)
for i, r in enumerate(closed): tf.write(re.sub(r'^NODECERT \S+', 'NODECERT r%d' % i, r['cert'], count=1, flags=re.M))
tf.close(); cf = tempfile.NamedTemporaryFile('w', delete=False); cf.write('10\n'); cf.close()
chk = subprocess.run([BIN + '/chk14node.exe', tf.name, cf.name], capture_output=True, text=True).stdout
os.unlink(tf.name); os.unlink(cf.name)
ok = len(re.findall(r'^CLOSED ', chk, re.M)); bad = len(re.findall(r'^NOT_VERIFIED', chk, re.M))
keys = len({r['key'] for r in recs})
print('RESULT ' + json.dumps({'records': len(recs), 'distinct_keys': keys, 'closed': len(closed), 'closed_verified': ok, 'not_verified': bad, 'open_records': nopen}, sort_keys=True))
