# Fill the store from the verified Probe C depth-1/2 results (bundle certificates/probeC), rechecking every closure.
import sys, os, re, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import store
P = 'D:/pnp/bundle-ag25/certificates/probeC/'; CHK = 'D:/pnp/.claude/skills/pequalnp/search/frame14/chk14node.exe'
open('cores', 'w').write('10\n')
for f in ['b49_0_d1', 'b49_0_d2', 'b49_1_d1', 'b49_1_d2']:
    chk = subprocess.run([CHK, P + f + '.jsonl.certs', 'cores'], capture_output=True, text=True).stdout
    ver = set(m.group(1) for m in re.finditer(r'^CLOSED (\S+)', chk, re.M))
    print(f, 'verified', len(ver), 'added', store.add(P + f + '.nodes', P + f + '.jsonl', P + f + '.jsonl.certs', ver, 'nodelp_v5 (Probe C 2026-12-10)'))
print('store size', len(store.load()))
