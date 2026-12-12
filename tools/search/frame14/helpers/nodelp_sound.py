# Soundness test of nodelp.py on REAL covers (state/solutions.jsonl, full 25x30 board): for a cover with k rectangles,
# fix a random subset of its rectangles and solve the node LP of the case the cover itself lies in (K = k, its shapes,
# cap = its largest area with a = how many, c2 = its next area, xmin = its own excess). The cover is a feasible point
# with t >= 5(25 - rank) >= 5(25 - k), so the LP value must be >= 5(25 - k). Any value below = a bug.
# Usage: python -I nodelp_sound.py CORESFILE NCOVERS [seed]      (processes = number in CORESFILE, read at start)
import os, sys, json, random, multiprocessing as mp, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

def one(job):
    import lp14, nodelp
    lp14.ROWCLS[0] = True
    rects, k, dsize, seed = job
    R = [([i for i in range(25) if pm >> i & 1], list(cols)) for pm, cols in rects]
    areas = [len(p) * len(l) for p, l in R]; cap = max(areas); a = areas.count(cap)
    rest = [x for x in areas if x < cap]; c2 = max(rest) if rest else cap
    X = sum(areas) - 600; shapes = sorted(set((len(p), len(l)) for p, l in R))
    M = lp14.Model(cap, K=k, xmin=X, shapes=shapes, c2=c2, alo=a, ahi=a)
    rng = random.Random(seed); fixed = rng.sample(R, dsize)
    t0 = time.time(); res = nodelp.NodeLP(M, fixed).run()
    need = 5 * (25 - k)
    return {'k': k, 'fixed': dsize, 'cap': cap, 'a': a, 'X': X, 'shapes': len(shapes), 'value': res['value'], 'need': need,
            'ok': res['value'] is not None and res['value'] >= need - 1e-6, 'status': res['status'], 'secs': round(time.time() - t0, 1)}

if __name__ == '__main__':
    cores = int(open(sys.argv[1]).read().split()[0]); ncov = int(sys.argv[2]); seed = int(sys.argv[3]) if len(sys.argv) > 3 else 1
    covs = []
    for line in open('D:/pnp/.claude/skills/pequalnp/state/solutions.jsonl'):
        c = json.loads(line)
        if c.get('q', 5) != 5: continue
        cells = set()
        for pm, cols in c['rects']:
            for i in range(25):
                if pm >> i & 1: cells.update((i, l) for l in cols)
        if len(cells) == 600: covs.append(c)
    rng = random.Random(seed); rng.shuffle(covs); covs = covs[:ncov]
    jobs = []
    for j, c in enumerate(covs):
        k = c['k']
        for d in sorted(set([0, 1, 3, k // 2, k - 2])): jobs.append((c['rects'], k, d, seed * 1000 + j))
    t0 = time.time(); bad = 0
    with mp.Pool(cores) as P:
        for r in P.imap_unordered(one, jobs):
            bad += not r['ok']; print(json.dumps(r), flush=True)
    print('RESULT: %d node LPs on %d real covers, %d below the need (must be 0), %.0fs, %d processes' % (len(jobs), len(covs), bad, time.time() - t0, cores))
