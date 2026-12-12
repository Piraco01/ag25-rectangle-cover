# Re-validate a Probe C result from its saved files only (no engine, no LP): node file + every certificate (solved and
# reused from the store) -> chk14node -> recount. Prints one RESULT line (used by anchors).
# usage: validate_probeC.py DIR TAG ALO AHI [BIN]
import sys, os, re, subprocess, json, tempfile
d, tag, alo, ahi = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
BIN = sys.argv[5] if len(sys.argv) > 5 else 'D:/pnp/.claude/skills/pequalnp/search/frame14'
P = lambda e: os.path.join(d, tag + e)
nodes = [l.split()[1] for l in open(P('.nodes')) if l.startswith('NODE')]
certs = ''.join(open(f).read() for f in (P('.jsonl.certs'), P('.reuse.certs')) if os.path.exists(f))
tf = tempfile.NamedTemporaryFile('w', suffix='.certs', delete=False); tf.write(certs); tf.close()
cf = tempfile.NamedTemporaryFile('w', delete=False); cf.write('10\n'); cf.close()
chk = subprocess.run([BIN + '/chk14node.exe', tf.name, cf.name], capture_output=True, text=True).stdout
os.unlink(tf.name); os.unlink(cf.name)
ver = set(m.group(1) for m in re.finditer(r'^CLOSED (\S+)', chk, re.M)); bad = len(re.findall(r'^NOT_VERIFIED', chk, re.M))
pids = sorted({n.rsplit('_a', 1)[0] for n in nodes})
closed = [p for p in pids if all(f'{p}_a{a}' in ver for a in range(alo, ahi + 1))]
openby = {a: sum(1 for p in pids if f'{p}_a{a}' not in ver) for a in range(alo, ahi + 1)}
print('RESULT ' + json.dumps({'node_lps': len(nodes), 'certs_verified': len(ver & set(nodes)), 'not_verified': bad,
                              'nodes': len(pids), 'closed_nodes': len(closed), 'open_count_by_a': openby}, sort_keys=True))
