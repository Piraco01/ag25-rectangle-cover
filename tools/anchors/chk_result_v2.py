# Run chk14node on certificate files and print its RESULT line (helper for anchor check commands).
# usage: chk_result_v2.py BIN [exe=NAME] CERTFILE ...   (v2, 2026-12-12; v1 = chk_result.py, unchanged: exe= picks the checker
#   binary in BIN, default chk14node.exe; a CERTFILE ending in .gz is decompressed to a temporary file first)
import sys, subprocess, tempfile, os, re, gzip, shutil
BIN = sys.argv[1]; args = sys.argv[2:]; EXE = 'chk14node.exe'
if args and args[0].startswith('exe='): EXE = args[0][4:]; args = args[1:]
cf = tempfile.NamedTemporaryFile('w', delete=False); cf.write('10\n'); cf.close()
for c in args:
    src = c; tmp = None
    if c.endswith('.gz'):
        tmp = tempfile.NamedTemporaryFile('wb', delete=False)
        with gzip.open(c, 'rb') as g: shutil.copyfileobj(g, tmp)
        tmp.close(); src = tmp.name
    out = subprocess.run([BIN + '/' + EXE, src, cf.name], capture_output=True, text=True).stdout
    if tmp: os.unlink(tmp.name)
    r = [l for l in out.splitlines() if l.startswith('RESULT')]
    print('RESULT %s: %s' % (os.path.basename(c), r[-1][7:] if r else 'none'))
os.unlink(cf.name)
