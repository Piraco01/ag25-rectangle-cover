"""Area-687 inputs: the 31 price pairs of part 6, the kit's envelope row 687 (673 archive, minimum side 1) as F, and
our stronger row as F_exact. Usage: python -I inputs687.py <kit dir> <out>"""
import sys, os, json
here = os.getcwd(); W = here + '/../l2_686/'; exec(open(W + 'find_env.py').read().split('z = ZipFile')[0])
L = member(raw, P + '673/shape-envelope.txt').splitlines(); os.chdir(here)
i = next(i for i in range(0, len(L), 8) if L[i].split()[0] == b'687' or L[i].split()[0] == '687')
F = list(map(int, L[i + 1].split())); o = next(list(map(int, l.split())) for l in open(W + 'envelope_673_698.txt') if l.startswith('687 '))
inh = json.load(open(W + 'inherited_inputs.json')); assert int(L[i].split()[1]) == o[1] and all(x >= y for x, y in zip(o[2:], F))
json.dump(dict(shape_profiles=o[1], F=F, F_exact=o[2:], pairs=inh['pairs']), open(sys.argv[2], 'w')); print('687 multisets', o[1], F[:6], o[2:8])
