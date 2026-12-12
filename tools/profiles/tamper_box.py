# Forged and malformed box certificates for chk14node v9 (q = 4). Every file written here must be refused.
import re, sys, glob
certs = []
for f in sorted(glob.glob(sys.argv[1] + '/level*.jsonl.certs')):
    s = open(f).read()
    certs += ['BOARD 4\nNODECERT' + c for c in s.split('BOARD 4\nNODECERT')[1:] if '\nCRANGE ' in c and '\nLAM ' in c]
pl = [int(x) for x in re.search(r'COUNTS (.*)', open('D:/pnp/q4test/planted11.nodes').read()).group(1).split()][1:]
n = len(pl); out = sys.argv[2]
def w(name, items): open(out + '/' + name, 'w', newline='\n').write(''.join(items)); print(name, len(items))
def crange(lo, hi): return '\nCRANGE %d %s %s' % (n, ' '.join(map(str, lo)), ' '.join(map(str, hi)))
F1 = [re.sub(r'\nCRANGE [^\n]*', crange(pl, pl), c) for c in certs]                                   # box = the planted counts
F2 = [re.sub(r'\nCRANGE [^\n]*', crange([max(0, x - 1) for x in pl], [min(11, x + 1) for x in pl]), c) for c in certs]   # box around them
w('forged_point.certs', F1); w('forged_box.certs', F2)
c = certs[0]; m = re.search(r'\nCRANGE (\d+) ([^\n]*)', c); v = m.group(2).split(); lo, hi = v[:n], v[n:]
w('lo_gt_hi.certs', [c.replace(m.group(0), crange([int(hi[0]) + 1] + lo[1:], hi), 1)])
w('short.certs', [c.replace(m.group(0), '\nCRANGE %d %s %s' % (n - 1, ' '.join(lo[:-1]), ' '.join(hi[:-1])), 1)])
w('with_counts.certs', [c.replace(m.group(0), m.group(0) + '\nCOUNTS %d %s' % (n, ' '.join(lo)), 1)])
pb = [x for x in certs if re.search(r'\nPAIRSB [1-9]', x)]
if pb:
    d = pb[0]; q = re.search(r'\nPAIRSB (\d+)\n(\d) (\d+) (\d+) (\d) (\d+)', d)
    w('pairsb_no_crange.certs', [re.sub(r'\nCRANGE [^\n]*', '', d, 1)])
    w('pairsb_negz.certs', [d.replace(q.group(0), '\nPAIRSB %s\n%s %s %s %s -%s' % q.group(1, 2, 3, 4, 5, 6), 1)])
    w('pairsb_badv.certs', [d.replace(q.group(0), '\nPAIRSB %s\n%s %s %s 2 %s' % (q.group(1), q.group(2), q.group(3), q.group(4), q.group(6)), 1)])
    w('pairsb_v1_diag.certs', [d.replace(q.group(0), '\nPAIRSB %s\n%s %s %s 1 %s' % (q.group(1), q.group(2), q.group(3), q.group(3), q.group(6)), 1)])
print('genuine box certificates:', len(certs), 'with PAIRSB rows:', len(pb))
