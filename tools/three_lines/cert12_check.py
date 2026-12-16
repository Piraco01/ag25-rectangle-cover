# cert12_check.py v1 (2026-12-16): replay of results/cert12 for the anchor (anchors/cert12).
# Authors and roles: the statement, its four children and cnf7.py: lizthegrey; record format: coolman-377 and TheLarkInn
# asked for it; this script: Claude (AI), working with Piraco01.
# It reruns cert12_record.py from results/cert12/base into a temp folder, checks that the outputs equal the shipped ones
# byte for byte, builds and runs fl4enum, runs check_children.py, and prints RESULT lines.
# Usage (repository root): python -I tools/three_lines/cert12_check.py [CNF7] [CHILDREN]
#   CNF7: lizthegrey's cnf7.py (gist 7b9a8330, sha256 72a50d78...); CHILDREN: four_lines_split_children.txt (data gist
#   89e21f89, sha256 d101e0be...). Defaults are our download folders. CXX (env) picks the compiler, default g++.
import filecmp, hashlib, os, re, subprocess, sys, tempfile

CNF7 = sys.argv[1] if len(sys.argv) > 1 else 'D:/pnp/downloads/liz_gist_7b9a_20261216T16/cnf7.py'
CHILDREN = sys.argv[2] if len(sys.argv) > 2 else 'D:/pnp/downloads/liz_data_89e21f_20261216T18/four_lines_split_children.txt'
CHILDREN_SHA = 'd101e0be90436a88a15f0f1584a248260861f621c7d9769a1a30025fca8c7b44'

def run(args):
    r = subprocess.run(args, capture_output=True, text=True, encoding='utf-8')
    if r.returncode != 0:
        sys.exit('RESULT FAIL: %s exited %d: %s' % (args[0], r.returncode, r.stderr[-400:]))
    return r.stdout

def main():
    if hashlib.sha256(open(CHILDREN, 'rb').read()).hexdigest() != CHILDREN_SHA:
        sys.exit('RESULT FAIL: children file hash differs')
    py = [sys.executable, '-I']
    with tempfile.TemporaryDirectory() as tmp:
        out = os.path.join(tmp, 'out')
        run(py + ['tools/three_lines/cert12_record.py', out, 'results/cert12/base', CNF7])
        names = ['four_line_cases_record.csv', 'record_summary.txt', 'fl4_two_ours.txt', 'fl4_three_ours.txt']
        same = [n for n in names if filecmp.cmp(os.path.join(out, n), os.path.join('results/cert12/record', n), shallow=False)]
        summ = open(os.path.join(out, 'record_summary.txt'), encoding='utf-8').read()
        m = re.search(r'four-line cases 83: settled by direct run only (\d+), by trace only (\d+), by both (\d+), PENDING (\d+)', summ)
        print('RESULT record: outputs equal to the shipped ones %d of %d; %s' % (len(same), len(names), m.group(0) if m else 'NO CASE LINE'))
        exe = os.path.join(tmp, 'fl4enum.exe')
        run([os.environ.get('CXX', 'g++'), '-O2', '-o', exe, 'tools/three_lines/fl4enum.cpp'])
        fl = run([exe, '12', os.path.join(out, 'fl4_two_ours.txt'), os.path.join(out, 'fl4_three_ours.txt'), os.path.join(out, 'fl4_survivors.txt')])
        same_s = filecmp.cmp(os.path.join(out, 'fl4_survivors.txt'), 'results/cert12/record/fl4_survivors.txt', shallow=False)
        last = [l for l in fl.splitlines() if 'surviving' in l]
        print('RESULT fl4enum: %s; survivors equal to the shipped list: %s' % (last[-1].strip() if last else 'NO LINE', same_s))
        ch = run(py + ['tools/three_lines/check_children.py', CHILDREN, out])
        for l in ch.splitlines():
            print('RESULT ' + l)

if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main()
