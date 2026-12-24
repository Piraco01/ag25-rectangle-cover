"""Standalone exact audit of Batch 6 on its archived seven option tables."""

import base64
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from math import comb
from pathlib import Path
import sys
import zlib


HERE = Path(__file__).resolve().parent
IDS = {1755, 3388, 4292, 4398, 4470, 6348, 6565}


def read_bundle(name):
    encoded = (HERE / name).read_bytes()
    return json.loads(zlib.decompress(base64.b64decode(b''.join(encoded.split()), validate=True)))


def row_dicts(text):
    rows = list(csv.DictReader(io.StringIO(text)))
    result = {int(row['index']): row for row in rows}
    assert len(result) == len(rows)
    return result


def exact_system(model):
    """Build variable bounds and ordered constraints from feature columns."""
    names, rhs, prices = model['names'], model['b'], model['prices']
    quotas, gap, histogram = model['ns'], model['gap'], model['H']
    assert len(names) == len(set(names)) == len(rhs) == len(prices)
    assert rhs[:3] == [91, 25, 30] and gap > 0 and all(p >= 0 for p in prices[quotas:])
    assert quotas == 4 + 2 * sum(n > 0 for n in histogram)
    gap_row = len(rhs)
    columns, maxima = [], []
    levels = [tuple(k for k,n in enumerate(names[:quotas]) if n.startswith(f'H{a}.'))
              for a in (0,1)]
    groups = defaultdict(list)

    def append(values, loss, limit):
        assert type(loss) is int and loss >= 0 and limit >= 0
        if loss:
            limit = min(limit, gap // loss)
        if not limit:
            return None
        index = len(columns)
        columns.append({**values, gap_row: loss})
        maxima.append(limit)
        return index

    for loss, terms in model['rows']:
        values = dict(terms)
        assert len(values) == len(terms)
        assert all(type(k) is int and 0 <= k < len(rhs) and type(v) is int
                   for k,v in terms)
        indicators = [values.get(k, 0) for k in range(3)]
        assert sorted(indicators) == [0, 0, 1]
        assert all(v >= 0 for k,v in terms if k < quotas)
        cap = min(rhs[k] // v for k,v in terms if k < quotas and v > 0)
        index = append(values, loss, cap)
        if index is not None and indicators[0] == 0:
            side = indicators.index(1) - 1
            key = tuple(values.get(k, 0) for k in levels[side])
            groups[side,key].append(index)

    duplicate = names.index('duplicate')
    for k,name in enumerate(names):
        if name.startswith('select'):
            j = int(name[6:])
            n = comb(j+1, 2)
            assert rhs[k] == n * histogram[j-1] and rhs[duplicate] == 0
            append({k:-n, duplicate:n}, (prices[duplicate]-prices[k])*n, histogram[j-1])
    for k,p in enumerate(prices[quotas:], quotas):
        if p:
            append({k:1}, p, gap//p)

    first_aggregate = len(columns)
    target = dict(enumerate([*rhs, gap]))
    eq = {k for k in range(len(rhs)) if k < quotas or prices[k] > 0}
    active = sorted(k for k in target if target[k] or any(col.get(k,0) for col in columns))
    assert active[-1] == gap_row
    for (side,key), members in sorted(groups.items()):
        if len(members) < 2:
            continue
        k = len(target)
        target[k] = 0
        eq.add(k)
        active.insert(-1,k)
        for j in members:
            columns[j][k] = 1
        columns.append({k:-1})
        cap = min([rhs[side+1]] + [rhs[f]//v for f,v in zip(levels[side],key) if v])
        maxima.append(cap)

    terms = defaultdict(list)
    for j,col in enumerate(columns):
        for k,v in col.items():
            if v:
                terms[k].append((j,v))
    constraints = [(terms[k],target[k],k in eq) for k in active]
    return constraints,maxima,first_aggregate


def tree_check(tree, constraints, maxima, first_aggregate):
    lower, upper = [0]*len(maxima), maxima[:]
    stats = Counter()

    def visit(node):
        if isinstance(node, list):
            j,pivot,left,right = node
            assert type(j) is type(pivot) is int and 0 <= j < len(lower)
            assert lower[j] <= pivot < upper[j]
            stats['splits'] += 1
            stats['aggregate'] += j >= first_aggregate
            old = upper[j]
            upper[j] = pivot
            visit(left)
            upper[j] = old
            old = lower[j]
            lower[j] = pivot + 1
            visit(right)
            lower[j] = old
            return
        assert set(node) == {'prices','delta'} and type(node['delta']) is int
        combined, rhs = Counter(), 0
        for index,multiplier in node['prices']:
            assert type(index) is type(multiplier) is int and 0 <= index < len(constraints)
            terms,target,equality = constraints[index]
            assert equality or multiplier >= 0
            rhs += multiplier * target
            for j,coefficient in terms:
                combined[j] += multiplier * coefficient
        minimum = sum(min(lower[j]*a,upper[j]*a) for j,a in combined.items())
        assert minimum-rhs == node['delta'] > 0
        stats['leaves'] += 1

    visit(tree)
    assert stats['splits'] + 1 == stats['leaves']
    return stats


def witness_check(witness, constraints, maxima):
    x = dict(witness)
    assert len(x) == len(witness)
    assert all(type(i) is type(v) is int and 0 <= i < len(maxima) and 0 < v <= maxima[i]
               for i,v in witness)
    for terms,target,equality in constraints:
        value = sum(x.get(j,0)*a for j,a in terms)
        assert (value == target if equality else value <= target)
    return target-value


def check_ledger(meta, results, batch):
    before = row_dicts(meta['cumulative_before'])
    after = row_dicts(meta['cumulative_after'])
    assert before.keys() == after.keys() and len(after) == 100
    for i,old in before.items():
        new = after[i]
        if i not in IDS:
            assert all(new[k] == v for k,v in old.items())
            continue
        assert old['stage'] == 'untested' and old['verdict'] == 'UNKNOWN' and old['T'] == '25'
        assert new['verdict'] == results[i][0] and new['batch6_attempted'] == 'True'
        assert new['verdict'] == batch[i]['verdict']
        assert all(new[k] == old[k] for k in ['T', *(f'H{j}' for j in range(1,14))])
    before_unknown = [r for r in before.values() if r['verdict']=='UNKNOWN']
    after_unknown = [r for r in after.values() if r['verdict']=='UNKNOWN']
    assert (len(before_unknown),len(after_unknown)) == (60,55)
    assert [len({(r['H2'],r['H3']) for r in group}) for group in (before_unknown,after_unknown)] == [54,52]
    assert [sum(r['stage']=='untested' for r in group) for group in (before_unknown,after_unknown)] == [40,33]
    def assignments(group):
        return {int(r['index']) for r in group if any(v.startswith('witnesses/') for v in r.values())}
    old_witnesses,new_witnesses = map(assignments,(before_unknown,after_unknown))
    assert len(old_witnesses)==17 and new_witnesses == old_witnesses | {1755,4470}
    assert {int(r['T']):sum(s['T']==r['T'] for s in after_unknown) for r in after_unknown} == {25:9,27:20,29:19,31:7}
    ledger = meta['ledger_after']
    assert ledger['area'] == ledger['floor'] == 687 and ledger['histograms'] == 7520910
    assert ledger['excluded_total'] == ledger['histograms'] - len(after_unknown) == 7520855
    assert ledger['cumulative_leaves'] == meta['ledger_before']['cumulative_leaves'] + 101 == 5393
    print('Ledger PASS: UNKNOWN 60 -> 55, aggregates 54 -> 52, assignments 17 -> 19, floor 687')


def main():
    if not __debug__:
        raise RuntimeError('Run with assertions enabled')
    models = read_bundle('M-015F-batch6-models.txt')
    evidence = read_bundle('M-015F-batch6-evidence.txt')
    batch = row_dicts(evidence['batch_csv'])
    results = {}
    manifest = {name: digest for digest,name in
                (line.split(None,1) for line in evidence['original_manifest'].splitlines())}

    def verify_bytes(name, text):
        assert hashlib.sha256(text.encode()).hexdigest() == manifest[name], name

    verify_bytes('batch6.csv',evidence['batch_csv'])
    verify_bytes('cumulative.csv',evidence['cumulative_after'])
    assert set(map(int,models)) == set(map(int,evidence['cases'])) == set(batch) == IDS
    for i in sorted(IDS):
        archived = models[str(i)]
        model = json.loads(archived)
        verify_bytes(f'rows/{i}.json',archived)
        assert model['index'] == i
        case = evidence['cases'][str(i)]
        verify_bytes(f'status/{i}.json',case['status_raw'])
        verify_bytes(f'{case["directory"]}/{i}.json',case['data_raw'])
        data = json.loads(case['data_raw'])
        status = json.loads(case['status_raw'])
        assert status['index']==i and status['nodes']+status['previous_nodes']==int(batch[i]['total_nodes'])<=10000
        assert status['seconds']==float(batch[i]['seconds'])<=240
        assert status.get('cold_reloads',0) == int(batch[i]['cold_reloads'])
        constraints,maxima,aggregates = exact_system(model)
        assert len(constraints)==status['constraints'] and len(maxima)==status['variables']
        if case['kind'] == 'tree':
            counts = tree_check(data,constraints,maxima,aggregates)
            assert counts['leaves']==status['leaves']==int(batch[i]['leaves'])
            assert counts['aggregate']==int(batch[i]['certificate_splits'])
            results[i] = ('EXCLUDED',counts['leaves'],counts['aggregate'])
            print(i,'EXCLUDED',counts['leaves'],'leaves',counts['aggregate'],'aggregate splits')
        else:
            assert case['kind'] == 'assignment'
            slack = witness_check(data,constraints,maxima)
            assert slack == {1755:3796608000000,4470:42825782000000}[i]
            results[i] = ('UNKNOWN',0,0)
            print(i,'UNKNOWN, exact relaxation witness, unused gap',slack)
    assert sum(r[1] for r in results.values())==101 and sum(r[2] for r in results.values())==96
    check_ledger(evidence,results,batch)
    status = json.loads(evidence['cases']['1755']['status_raw'])
    first = json.loads(evidence['logs']['1755-first.json'])
    assert (status['previous_nodes'],status['nodes']) == (first['nodes'],6377) == (3623,6377)
    assert status['reason'] == 'node limit'
    fallback = evidence['logs']['witness-1755.log']
    assert 'EXACT INTEGER FEASIBLE' in fallback and 'nodes 2080 status 2' in fallback
    print('1755 costing: bounded run 10,000 nodes, separately logged MILP 2,080 nodes')
    print('All seven saved models and their evidence passed')


if __name__ == '__main__':
    main()
