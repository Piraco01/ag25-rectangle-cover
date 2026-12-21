"""L2 (main session, own code): the eleven last-width substitutions of coolman-377's exact-686 kit, one by one.
For each boosted record with margin <= 0: histogram H from frontier.json, T = number of cells of odd excess
= H1 + H3 + ... + H13, sum j*H_j = 86. The width bound used by the boosted pass (22 at T = 28, 23 at T = 26) is raised by
one (RANK.md: d >= 23 at T = 28, d >= 24 at T = 26). The budget of the negative affected-line count falls by 1 and that
of the negative single-odd-line count by 2 (at least 2d - T lines carry exactly one odd mark), so with prices
v = slope 'dirty' >= 0 and w = slope 'singleOdd' >= 0 the bound falls by v + 2w and the margin rises by v + 2w.
Exact integers; compared with certificates/last_width.json and final-eleven.csv.
Usage: python -I eleven_check.py <kit dir>"""
import json, sys, csv
from pathlib import Path
kit = Path(sys.argv[1])
term = json.loads((kit / 'frontier.json').read_text())['terminal']
boosted = json.loads((kit / 'certificates/boosted.json').read_text())
last = {r['index']: r for r in json.loads((kit / 'certificates/last_width.json').read_text())}
table = {int(r['index']): r for r in csv.DictReader(open(kit / 'final-eleven.csv'))}
open_ = [z for z in boosted if z['margin'] <= 0]
print('boosted records', len(boosted), 'closed there', len(boosted) - len(open_), 'left for the last step', len(open_))
assert len(open_) == 11 and set(z['index'] for z in open_) == set(last) == set(table)
width = {28: 22, 26: 23}
ok = 0
for z in sorted(open_, key=lambda z: z['index']):
    i = z['index']; H = term[i]['H']
    H = list(H) + [0] * (13 - len(H))
    assert sum((j + 1) * h for j, h in enumerate(H)) == 86 and all(h >= 0 for h in H)
    T = sum(H[j] for j in range(0, 13, 2))
    assert T in width, T
    v, w = z['slopes']['dirty'], z['slopes']['singleOdd']
    assert v >= 0 and w >= 0
    assert z['need'] - z['upper'] == z['margin']
    new_upper = z['upper'] - v - 2 * w
    new_margin = z['need'] - new_upper
    L, C = last[i], table[i]
    same = (L['odd'] == T and L['old_width'] == width[T] and L['new_width'] == width[T] + 1 and L['upper'] == new_upper
            and L['margin'] == new_margin and L['need'] == z['need'] and L['slopes'] == z['slopes'] and L['intercepts'] == z['intercepts']
            and [int(C[k]) for k in ('H1', 'H2', 'H3')] == H[:3] and int(C['odd']) == T
            and int(C['minimum_affected_lines']) == width[T] + 1 and int(C['prior_margin']) == z['margin']
            and int(C['affected_price']) == v and int(C['singleton_price']) == w and int(C['final_margin']) == new_margin)
    ok += same and new_margin > 0
    print(f"{i:5d} H={H} T={T} d {width[T]}->{width[T]+1}  prior {z['margin']}  v {v}  w {w}  new margin {new_margin}  "
          f"{'POSITIVE' if new_margin > 0 else 'NOT POSITIVE'}  records agree: {same}")
print('eleven checked:', ok, 'of 11 positive and identical to last_width.json and final-eleven.csv')
