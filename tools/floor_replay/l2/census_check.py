"""L2 (main session, own code): per-aggregate census for coolman-377's exact-686 kit.
Histograms: H_1..H_13 >= 0 with sum j*H_j = 86 (686 - 600). Aggregate = (H2, H3).
Count per aggregate = number of ways to write n = 86 - 2*H2 - 3*H3 as sum of parts from {1,4,5,...,13}
(H1 absorbs the rest), computed by our own DP. Compared with the kit's aggregates.json, every one of the 660 rows.
Usage: python -I census_check.py <kit dir>"""
import json, sys
from pathlib import Path
kit = Path(sys.argv[1])
N = 86
parts = [1] + list(range(4, 14))
ways = [1] + [0] * N                       # ways[n] = partitions of n into allowed parts
for p in parts:
    for n in range(p, N + 1):
        ways[n] += ways[n - p]
ours = {(h2, h3): ways[N - 2*h2 - 3*h3] for h2 in range(N // 2 + 1) for h3 in range((N - 2*h2) // 3 + 1)}
# cross-check of the total by a second, independent method: all partitions of 86 into parts 1..13
full = [1] + [0] * N
for p in range(1, 14):
    for n in range(p, N + 1):
        full[n] += full[n - p]
assert sum(ours.values()) == full[N], (sum(ours.values()), full[N])
rows = json.loads((kit / 'aggregates.json').read_text())
theirs = {(r['H2'], r['H3']): r['total'] for r in rows}
assert len(rows) == len(theirs)
bad = [(k, ours.get(k), theirs.get(k)) for k in sorted(set(ours) | set(theirs)) if ours.get(k) != theirs.get(k)]
inner = [(k['H2'], k['H3']) for k in rows if sum(k['exclusions'].values()) != k['total']]
print('aggregates ours', len(ours), 'theirs', len(theirs))
print('total ours', sum(ours.values()), 'theirs', sum(theirs.values()), 'partitions of 86 into parts <= 13:', full[N])
print('aggregate rows that differ:', len(bad), bad[:5])
print('their rows whose exclusion counts do not add up to the total:', len(inner), inner[:5])
print('largest aggregate', max(ours.items(), key=lambda kv: kv[1]), 'smallest', min(ours.items(), key=lambda kv: kv[1]))
