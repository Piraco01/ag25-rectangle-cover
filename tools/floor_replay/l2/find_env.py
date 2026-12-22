"""L2 part 7 (main session): read-only look at the 673 archive (where the shape envelope comes from), nested in the kit."""
import sys; sys.stdout.reconfigure(encoding="utf-8")
import sys, os, re
kit = sys.argv[1]; sys.path.insert(0, kit); os.chdir(kit)
from checkpoint import ancestors, member, P
from io import BytesIO
from zipfile import ZipFile
raw = ancestors()[1]
raw = member(raw, P + '678/input/' + P + '677.zip'); raw = member(raw, P + '677/input/M-015F-floor677-mission-checkpoint.zip'); raw = member(raw, 'M-015F-floor677-mission-checkpoint/' + P + '676.zip')
for a in (676, 675, 674): raw = member(raw, f'{P}{a}/input/{P}{a-1}.zip')
z = ZipFile(BytesIO(raw))

for n in z.namelist():
    if n.endswith('.md'):
        for k, l in enumerate(z.read(n).decode('utf8').split('\n')):
            if re.search('envelope|disjoint pair', l, re.I): print('##', n, k + 1, l[:1200])
for n in z.namelist():
    if n.split('/')[-1] in ('envelope.py', 'range.cpp'): print('=====', n); print(z.read(n).decode())
