# Run chk14node on certificate files and print its RESULT line (helper for anchor check commands).
# usage: chk_result.py BIN CERTFILE ...
import sys, subprocess, tempfile, os, re
BIN = sys.argv[1]; cf = tempfile.NamedTemporaryFile('w', delete=False); cf.write('10\n'); cf.close()
for c in sys.argv[2:]:
    out = subprocess.run([BIN + '/chk14node.exe', c, cf.name], capture_output=True, text=True).stdout
    r = [l for l in out.splitlines() if l.startswith('RESULT')]
    print('RESULT %s: %s' % (os.path.basename(c), r[-1][7:] if r else 'none'))
os.unlink(cf.name)
