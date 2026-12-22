"""L2 part 7 follow-up (main session): the effect of the stronger 686 envelope (envelope.out) at each earlier stage.
Same shore minima as in part 6; only F changes. Reports the 16 histograms the kit removes at gain 7/4."""
import json
from math import comb
f = list(map(int, open('envelope.out').read().split('\n')[1].split()[1:])); rec = json.load(open('our_group_records.json'))
a = {tuple(h): (m, v) for h, t, _, m, v in rec if t == '5/3'}; b = {tuple(h): (m, v) for h, t, _, m, v in rec if t == '7/4'}
def cut(h, m): P = sum(comb(j + 1, 2) * n for j, n in enumerate(h, 1)); return f[min(91 + P - sum(m), 91)] > P
s53 = [h for h, (m, v) in a.items() if v == 'UNKNOWN']; assert set(s53) == set(b) and len(s53) == 12175
e53 = {h for h in s53 if cut(h, a[h][0])}; s16 = [h for h in b if b[h][1] != 'UNKNOWN']; assert len(s16) == 16
left = [h for h in b if b[h][1] == 'UNKNOWN']; e74 = {h for h in left if cut(h, b[h][0])}; assert len(left) == 12159 and len(e74) == 82
print('after gain 5/3: 12175, stronger F removes', len(e53), '; of the 16 regression cases', len(e53 & set(s16)), '; of the final 82', len(e53 & e74))
for h in s16: print(*h, '| kit verdict at 7/4:', b[h][1], '| stronger F at 5/3:', 'removed' if h in e53 else 'kept')
print('final survivors with the stronger F:', len(set(left) - e74 - e53))
