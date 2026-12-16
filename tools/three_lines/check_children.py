# check_children.py v1 (2026-12-16): do our verified tables cover lizthegrey's four children of 11ebbf1c29b3 exactly as
# stated in four_lines_split_children.txt (data gist 89e21f89, sha256 d101e0be...)?
# Authors and roles: the children and their number encoding: lizthegrey (discussioncomment-20434467). This check:
# Claude (AI), working with Piraco01. Exact integers only. It reads the record outputs of cert12_record.py
# (fl4_two_ours.txt, fl4_three_ours.txt, four_line_cases_record.csv), i.e. only our UNSAT + LRAT_VERIFIED results.
#
# Encoding (their post): a profile is one decimal number; digit d (from the right, from 0) counts rectangles whose
# MISSED-line mask is d (first line 1, second 2, third 4, fourth 8). So met = full ^ d; the digit for d = full counts
# rectangles meeting none of the lines. Digits add to 12.
# Usage: python -I check_children.py children.txt RECORD_DIR
import csv, itertools, re, sys

TM3 = [1, 2, 4, 3, 5, 6, 7]                                    # our three-line type order (met masks)
TM4 = [1, 2, 4, 8, 3, 5, 9, 6, 10, 12, 7, 11, 13, 14, 15]      # our four-line type order (met masks)

def digits(n, nd):
    out = []
    for _ in range(nd):
        out.append(n % 10); n //= 10
    assert n == 0
    return out

def main():
    txt = open(sys.argv[1], encoding='utf-8').read()
    parts = [p for p in txt.split('---')]
    assert len(parts) == 4, len(parts)
    rec = sys.argv[2]
    two = {tuple(map(int, l.split(','))) for l in open(f'{rec}/fl4_two_ours.txt') if l.strip() and not l.startswith('#')}
    three = {tuple(map(int, l.split(','))) for l in open(f'{rec}/fl4_three_ours.txt') if l.strip() and not l.startswith('#')}

    # closures, exactly as fl4enum: two-line closed under swap and downward; three-line under S3 and downward
    def down2(v):
        a, b, c = v
        return any((a2, b2, c2) in two2 for a2 in range(a, 13) for b2 in range(b, 13) for c2 in range(c, 13) if a2 + b2 + c2 <= 12)
    two2 = two | {(b, a, c) for a, b, c in two}
    def img3(P, pi):
        w = [0] * 7
        for t in range(7):
            m = sum(1 << pi[i] for i in range(3) if TM3[t] >> i & 1)
            w[TM3.index(m)] += P[t]
        return tuple(w)
    three3 = {img3(P, pi) for P in three for pi in itertools.permutations(range(3))}
    def refuted3(w):
        if sum(w) <= 11:
            return True       # three lines need 12 (all 12,376 profiles of sum 11 are in the table; downward)
        return w in three3

    # child 1: two parallel lines, exactly 12 rectangles; x first only, y second only, w both, x <= y
    bad1 = []
    for x in range(13):
        for y in range(x, 13):
            for w in range(13 - x - y):
                ok = x >= 1 and (x != 1 or (w >= 7 and (y != 1 or w >= 9))) and (x != 2 or w >= 4) and \
                     (x != 3 or (w >= 2 and (y != 3 or w >= 3)))
                if not ok and not down2((x, y, w)):
                    bad1.append((x, y, w))
    print(f'child 1 (two-line table): every excluded (x, y, w) refuted by our table: {not bad1}' + (f'; NOT covered: {bad1[:10]}' if bad1 else ''))

    # child 2: three lines need 12 -> our K = 11 table (checked in cert12_record.py: 12,376 of 12,376)
    n11 = sum(1 for v in three if sum(v) == 11)
    print(f'child 2 (three lines need 12): sum-11 profiles in our table {n11} of 12376: {n11 == 12376}')

    # child 3: list of three-line numbers
    nums3 = [int(x) for x in re.search(r'∉\s*\[([0-9,\s]+)\]', parts[2]).group(1).replace(' ', '').split(',') if x]
    bad3 = []
    for n in nums3:
        dg = digits(n, 8); assert sum(dg) == 12, n
        v = [0] * 7
        for d in range(7):
            v[TM3.index(7 ^ d)] += dg[d]
        if not refuted3(tuple(v)):
            bad3.append((n, tuple(v)))
    print(f'child 3: {len(nums3)} profiles ({len(set(nums3))} distinct); refuted by our tables: {len(nums3) - len(bad3)}' + (f'; NOT: {bad3}' if bad3 else ''))

    # child 4: list of four-line numbers; compare with our 83 cases under the 8 line symmetries (pairing {0,3},{1,2})
    nums4 = [int(x) for x in re.search(r'∉\s*\[([0-9,\s]+)\]', parts[3]).group(1).replace(' ', '').split(',') if x]
    G = []
    for p in itertools.permutations(range(4)):
        if {frozenset((p[0], p[3])), frozenset((p[1], p[2]))} == {frozenset((0, 3)), frozenset((1, 2))}:
            G.append(p)
    assert len(G) == 8
    def canon4(v):
        best = None
        for p in G:
            w = [0] * 15
            for t in range(15):
                m = sum(1 << p[i] for i in range(4) if TM4[t] >> i & 1)
                w[TM4.index(m)] += v[t]
            w = tuple(w)
            if best is None or w < best:
                best = w
        return best
    theirs = {}
    for n in nums4:
        dg = digits(n, 16); assert sum(dg) == 12, n
        assert dg[15] == 0 or True
        v = [0] * 15
        for d in range(15):
            v[TM4.index(15 ^ d)] += dg[d]
        theirs[canon4(tuple(v))] = (n, dg[15])
    rows = list(csv.DictReader(open(f'{rec}/four_line_cases_record.csv', encoding='utf-8')))
    settled = {}
    for r in rows:
        if r['how'] != 'PENDING':
            settled.setdefault(canon4(tuple(map(int, r['case'].split(',')))), r['case_id'])
    ours = settled.keys()
    print(f'child 4: {len(nums4)} numbers, {len(theirs)} distinct up to the 8 symmetries; our settled cases {len(ours)}; '
          f'theirs subset of ours: {set(theirs) <= set(ours)}; equal: {set(theirs) == set(ours)}')
    missing = [theirs[v] for v in theirs if v not in ours]
    if missing:
        print('  NOT in our settled cases:', missing)
    untouched = [theirs[v] for v in theirs if theirs[v][1]]
    if untouched:
        print('  numbers with rectangles meeting none of the four lines:', untouched)

if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main()
