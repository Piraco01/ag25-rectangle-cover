"""ROOM BOUND for L-meta-10025 (idea 32, the user's idea, 2026-12-07): the shapes a K-cover needs leave no room.
Exact identity: total overlap = sum over points p of (lines brought by the pieces through p - (q*q-1))
                              = sum over lines L of (points brought by the pieces containing L - (q*q-q)).
LOCAL TABLES: a "point configuration" = the multiset of piece shapes (points, lines) through one point. It is
possible only if pieces of those shapes through the point have line sets covering all q*q-1 lines missing it; its
excess (that point's overlap) = sum of their line counts - (q*q-1). Same for lines (point sets covering the q*q-q
points off the line). We decide possibility EXACTLY for configurations made only of "big" shapes (lines >= bmin at a
point, points >= amin at a line) with excess <= emax; every other configuration is treated as possible (a relaxation,
so the bound stays valid).
usage: roombound.py table [q=5] [emax=12] [bmin=5] [amin=5] [engine=py|cpp]   tables -> state/roombound_tables_qQ.json
       roombound.py known [q=5] [tables=PATH] [kmax=99] [procs=10]   every stored cover must pass (soundness check)
       live cores: state/cores_roombound.txt holds how many processes / solver workers may run (default: all given)
       roombound.py ip [q=5] K=13,14 [tables=PATH] [secs=120] [workers=2]   INFEASIBLE = no cover with <= K pieces
"""
import os, sys, json, time, itertools, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'pylib_ortools'))
from cover_model import Board, low_priority
STATE = os.path.join(HERE, '..', 'state')

def shapes_of(B):
    sh = sorted({(bin(P).count('1'), len(C)) for P, C in B.pool}, key=lambda s: (-s[0] * s[1], s))
    sid = {s: k for k, s in enumerate(sh)}
    return sh, [sid[(bin(P).count('1'), len(C))] for P, C in B.pool]

class Local:
    """one point (side='pt') or one line (side='ln'): the sets each big-shape piece through it brings."""
    def __init__(self, B, sh, shp, side, x, big):
        self.side = side; pool = B.pool
        if side == 'pt':
            us = B.through_pt[x]; mk = lambda u: sum(1 << t for t in pool[u][1]); dim = lambda s: sh[s][1]
            need = [t for t in range(B.nc) if not B.rows[x] >> t & 1]
        else:
            us = B.on_line[x]; mk = lambda u: pool[u][0]; dim = lambda s: sh[s][0]
            need = [i for i in range(B.n) if not B.rows[i] >> x & 1]
        self.need = sum(1 << e for e in need); self.nneed = len(need); self.dim = dim
        self.sets = collections.defaultdict(set)
        for u in us:
            s = shp[u]
            if big(s): self.sets[s].add(mk(u))
        for s, S in self.sets.items(): assert all(m & ~self.need == 0 and bin(m).count('1') == dim(s) for m in S)
        self.by_el = {s: collections.defaultdict(list) for s in self.sets}
        for s, S in self.sets.items():
            for m in S:
                mm = m
                while mm: e = (mm & -mm).bit_length() - 1; self.by_el[s][e].append(m); mm &= mm - 1
        self.memo = {}

    def possible(self, T):
        """T = sorted tuple of shape ids (a multiset). True iff sets of those shapes cover need exactly once more
        than ... i.e. their union is the whole need set (overlap = excess, fixed by T)."""
        e = sum(self.dim(s) for s in T) - self.nneed
        if e < 0: return False
        # distinct pieces: a set is one piece, so each shape needs as many different sets as it has copies in T
        # (fix 2026-12-08: without this, extra copies were accepted once the need set was covered)
        if any(len(self.sets.get(s, ())) < c for s, c in collections.Counter(T).items()): return False
        return self._dfs(self.need, tuple(sorted(T)), e)

    def _dfs(self, unc, rest, budget):
        if unc == 0: return True
        if not rest: return False
        key = (unc, rest)
        if key in self.memo: return self.memo[key]
        cap = sum(self.dim(s) for s in rest); nu = bin(unc).count('1')
        res = False
        if cap >= nu:
            low = (unc & -unc).bit_length() - 1
            for s in sorted(set(rest)):
                r2 = list(rest); r2.remove(s); r2 = tuple(r2); d = self.dim(s)
                for m in self.by_el[s].get(low, ()):
                    ov = d - bin(m & unc).count('1')          # lines (points) this piece brings twice
                    if ov > budget: continue
                    if self._dfs(unc & ~m, r2, budget - ov): res = True; break
                if res: break
        self.memo[key] = res
        return res

def configs(sh, dims, big_ids, nneed, emax, maxn):
    """all multisets of big shapes with nneed <= sum of dims <= nneed + emax"""
    ids = sorted(big_ids, key=lambda s: -dims[s]); out = []
    def rec(k, tot, cur):
        if tot >= nneed: out.append(tuple(sorted(cur)))
        if k == len(ids) or len(cur) >= maxn: return
        for j in range(k, len(ids)):
            s = ids[j]
            if tot + dims[s] <= nneed + emax: cur.append(s); rec(j, tot + dims[s], cur); cur.pop()
    rec(0, 0, [])
    return sorted(set(out))

ENGINE = 'py'; THREADS = 1
def run_cpp(L, cs, dims, tag):
    """the same DFS in C++ (roomtab.exe); input written to state/roomtab_in_TAG.bin"""
    import struct, subprocess
    path = os.path.join(STATE, 'roomtab_in_%s.bin' % tag)
    with open(path, 'wb') as f:
        f.write(struct.pack('<i', len(L.sets)))
        for s, S in sorted(L.sets.items()):
            f.write(struct.pack('<iii', s, dims[s], len(S))); f.write(struct.pack('<%dI' % len(S), *sorted(S)))
        f.write(struct.pack('<iI', L.nneed, L.need)); f.write(struct.pack('<i', len(cs)))
        for T in cs: f.write(struct.pack('<i%di' % len(T), len(T), *T))
    if THREADS > 1:      # threaded checker (2026-12-08); progress in state/roomtab_progress_TAG.txt
        # cores can be changed while it runs: write a number (1..threads) into state/cores_roomtab.txt
        cf = os.path.join(STATE, 'cores_roomtab.txt')
        if not os.path.exists(cf): open(cf, 'w').write(str(THREADS))
        out = subprocess.run([os.path.join(HERE, 'roomtab_mt.exe'), path, str(THREADS), os.path.join(STATE, 'roomtab_progress_%s.txt' % tag), cf],
                             capture_output=True, text=True, check=True)
    else:
        out = subprocess.run([os.path.join(HERE, 'roomtab.exe'), path], capture_output=True, text=True, check=True)
    print('   ' + out.stderr.strip(), flush=True)
    assert len(out.stdout) == len(cs)
    return [c == '1' for c in out.stdout]

def table(q, emax, bmin, amin):
    B = Board(q); sh, shp = shapes_of(B)
    res = {'q': q, 'emax': emax, 'bmin': bmin, 'amin': amin, 'shapes': sh}
    for side, x2, dmin in (('pt', 0, bmin), ('ln', 0, amin)):
        big = (lambda s: sh[s][1] >= dmin) if side == 'pt' else (lambda s: sh[s][0] >= dmin)
        L = Local(B, sh, shp, side, x2, big)
        dims = {s: (sh[s][1] if side == 'pt' else sh[s][0]) for s in range(len(sh))}
        bigs = [s for s in range(len(sh)) if big(s) and s in L.sets]
        cs = configs(sh, dims, bigs, L.nneed, emax, 64)
        t0 = time.time(); ok = []; bad = []
        if ENGINE == 'cpp':
            flags = run_cpp(L, cs, dims, 'q%d_%s_e%d_b%d_a%d' % (q, side, emax, bmin, amin))   # own files per table size
            for T, fl in zip(cs, flags): (ok if fl else bad).append(T)
        else:
            for k, T in enumerate(cs):
                (ok if L.possible(T) else bad).append(T)
        res[side] = {'need': L.nneed, 'big_shapes': bigs, 'configs': len(cs), 'possible': ok, 'impossible': bad,
                     'secs': round(time.time() - t0, 1)}
        print('q=%d %s: %d big-shape configurations with excess <= %d: %d possible, %d impossible (%.1f s)' % (
            q, side, len(cs), emax, len(ok), len(bad), time.time() - t0), flush=True)
    return B, sh, shp, res

# ------------------------------------------------------------------------------------------ the integer program
def load_tables(q, path=None):
    T = json.load(open(path or os.path.join(STATE, 'roombound_tables_q%d.json' % q)))
    T['sh'] = [tuple(x) for x in T['shapes']]
    for side in ('pt', 'ln'): T[side]['possible'] = [tuple(x) for x in T[side]['possible']]
    return T

def side_data(T, side, q):
    sh = T['sh']; dim = (lambda s: sh[s][1]) if side == 'pt' else (lambda s: sh[s][0])
    other = (lambda s: sh[s][0]) if side == 'pt' else (lambda s: sh[s][1])
    dmin = T['bmin'] if side == 'pt' else T['amin']
    big = [s for s in range(len(sh)) if dim(s) >= dmin]
    count = q * q if side == 'pt' else q * q + q
    need = T[side]['need']
    return dim, other, big, count, need

def build_ip(T, q, K, exactK=False):
    """CP-SAT model. Every cover with <= K pieces gives a solution (relaxation), so INFEASIBLE = no such cover.
    Variables: n[s] pieces of shape s; per side: x[C] points (lines) whose configuration is the possible table entry C;
    bucket S: points (lines) with at least one small-shape piece (only: sum of dims >= need); bucket A: all big but
    excess > emax (sum of dims >= need + emax + 1)."""
    from ortools.sat.python import cp_model
    sh = T['sh']; m = cp_model.CpModel(); ns = len(sh); emax = T['emax']
    n = [m.NewIntVar(0, K, 'n%d' % s) for s in range(ns)]
    if exactK: m.Add(sum(n) == K)
    else: m.Add(sum(n) <= K)
    parts = {}
    for side in ('pt', 'ln'):
        dim, other, big, count, need = side_data(T, side, q)
        small = [s for s in range(ns) if s not in big]
        cfg = T[side]['possible']
        x = [m.NewIntVar(0, count, '%s_x%d' % (side, k)) for k in range(len(cfg))]
        zS = m.NewIntVar(0, count, side + '_zS'); zA = m.NewIntVar(0, count, side + '_zA')
        wS = [m.NewIntVar(0, count * K, '%s_wS%d' % (side, s)) for s in range(ns)]
        wA = [m.NewIntVar(0, count * K, '%s_wA%d' % (side, s)) for s in range(ns)]
        m.Add(sum(x) + zS + zA == count)
        m.Add(sum(wS[s] * dim(s) for s in range(ns)) >= need * zS)
        m.Add(sum(wS[s] for s in small) >= zS)
        m.Add(sum(wA[s] * dim(s) for s in range(ns)) >= (need + emax + 1) * zA)
        for s in small: m.Add(wA[s] == 0)
        terms = [[] for _ in range(ns)]                  # one pass over the configurations (was shapes x configurations)
        for k, C in enumerate(cfg):
            for s, c in collections.Counter(C).items(): terms[s].append(x[k] * c if c > 1 else x[k])
        for s in range(ns):
            m.Add(sum(terms[s]) + wS[s] + wA[s] == other(s) * n[s])
        parts[side] = (cfg, x, zS, zA, wS, wA)
    return m, n, parts

def solve_ip(T, q, K, secs=120, workers=2, exactK=False):
    from ortools.sat.python import cp_model
    m, n, parts = build_ip(T, q, K, exactK)
    sv = cp_model.CpSolver(); sv.parameters.max_time_in_seconds = secs; sv.parameters.num_workers = workers
    t0 = time.time(); st = sv.Solve(m); name = sv.StatusName(st)
    row = {'q': q, 'K': K, 'exactK': exactK, 'emax': T['emax'], 'bmin': T['bmin'], 'amin': T['amin'], 'status': name,
           'secs': round(time.time() - t0, 1), 'when': time.strftime('%Y-%m-%d %H:%M:%S')}
    if st in (cp_model.OPTIMAL, cp_model.FEASIBLE):
        sh = T['sh']
        row['shapes_used'] = {'%dx%d' % sh[s]: sv.Value(n[s]) for s in range(len(sh)) if sv.Value(n[s])}
        for side in ('pt', 'ln'):
            cfg, x, zS, zA, wS, wA = parts[side]
            row[side] = {'bucket_small': sv.Value(zS), 'bucket_big_excess': sv.Value(zA),
                         'table_configs': {' + '.join('%dx%d' % sh[s] for s in cfg[k]): sv.Value(x[k]) for k in range(len(cfg)) if sv.Value(x[k])}}
    with open(os.path.join(STATE, 'roombound_ip.jsonl'), 'a') as f: f.write(json.dumps(row) + '\n')
    return row

def cover_configs(B, T, cover, side, sh, shp):
    """the configuration of every point (line) of a cover, as sorted shape tuples"""
    out = []
    if side == 'pt':
        for i in range(B.n): out.append(tuple(sorted(shp[u] for u in cover if B.pool[u][0] >> i & 1)))
    else:
        for t in range(B.nc): out.append(tuple(sorted(shp[u] for u in cover if t in B.pool[u][1])))
    return out

CORESF = os.path.join(STATE, 'cores_roombound.txt')
def cores_allowed(cap):
    """live cores switch: the number in state/cores_roombound.txt (re-read during runs), at most cap"""
    try: return max(1, min(cap, int(open(CORESF).read().split()[0])))
    except Exception: return cap

_G = {}
def _init(q, tpath):
    low_priority()
    B = Board(q); sh, shp = shapes_of(B); T = load_tables(q, tpath)
    _G.update(q=q, B=B, sh=sh, shp=shp, T=T, poss={side: set(T[side]['possible']) for side in ('pt', 'ln')})

def _check_one(item):
    """one known cover: each table-domain configuration is marked possible, and the integer program at K = its size
    admits the cover's own shape counts."""
    from ortools.sat.python import cp_model
    key, k, rects = item; q, B, sh, shp, T = _G['q'], _G['B'], _G['sh'], _G['shp'], _G['T']
    cov = sorted(B.from_plane_cover(rects)); ok = True; why = []
    for side in ('pt', 'ln'):
        dim, other, big, count, need = side_data(T, side, q); poss = _G['poss'][side]
        for C in cover_configs(B, T, cov, side, sh, shp):
            tot = sum(dim(s) for s in C)
            if tot < need: ok = False; why.append('%s config does not cover' % side)
            elif all(s in big for s in C) and tot - need <= T['emax'] and C not in poss:
                ok = False; why.append('%s config %s marked impossible' % (side, C))
    m, n, parts = build_ip(T, q, len(cov))
    for s in range(len(sh)): m.Add(n[s] == sum(1 for u in cov if shp[u] == s))
    sv = cp_model.CpSolver(); sv.parameters.max_time_in_seconds = 60; sv.parameters.num_workers = 1
    st = sv.Solve(m)
    if st not in (cp_model.OPTIMAL, cp_model.FEASIBLE): ok = False; why.append('IP rejects it: %s' % sv.StatusName(st))
    return key, len(cov), ok, why[:3]

def check_known(q, tpath, kmax, procs):
    """every known cover must pass. procs worker processes; how many may hold a cover at once is re-read from the
    cores file every second (lowering it lets running covers finish, then waits)."""
    import cover_model as CM, multiprocessing as mp
    items = [(key, k, rects) for key, k, src, rects in CM.known_covers(q, kmax)]
    good = 0; bad = []; done = 0; t0 = time.time(); last = t0
    with mp.Pool(procs, initializer=_init, initargs=(q, tpath)) as pool:
        pend = []; nxt = 0
        while done < len(items):
            allow = cores_allowed(procs)
            while nxt < len(items) and len(pend) < allow: pend.append(pool.apply_async(_check_one, (items[nxt],))); nxt += 1
            time.sleep(1)
            for r in [r for r in pend if r.ready()]:
                pend.remove(r); key, k, ok, why = r.get(); done += 1
                if ok: good += 1
                else: bad.append((key[:8], k, why))
            if time.time() - last >= 60:
                last = time.time(); print('  known check: %d of %d done, %d fail, %d cores allowed, %.0f s' % (done, len(items), len(bad), allow, last - t0), flush=True)
    return good, bad

if __name__ == '__main__':
    a = sys.argv[1:]; o = dict(x.split('=') for x in a if '=' in x); p = [x for x in a if '=' not in x]; low_priority()
    ENGINE = o.get('engine', 'py'); THREADS = int(o.get('threads', 1))
    if p[0] == 'table':
        q = int(o.get('q', 5)); B, sh, shp, res = table(q, int(o.get('emax', 12)), int(o.get('bmin', 5)), int(o.get('amin', 5)))
        with open(os.path.join(STATE, o.get('out', 'roombound_tables_q%d.json' % q)), 'w') as f: json.dump(res, f)
    elif p[0] == 'known':
        q = int(o.get('q', 5))
        good, bad = check_known(q, o.get('tables'), int(o.get('kmax', 99)), int(o.get('procs', 10)))
        print('q=%d known covers: %d pass, %d fail' % (q, good, len(bad))); [print('  FAIL', b) for b in bad]
    elif p[0] == 'ip':
        q = int(o.get('q', 5)); T = load_tables(q, o.get('tables'))
        for K in map(int, o['K'].split(',')):
            r = solve_ip(T, q, K, float(o.get('secs', 120)), cores_allowed(int(o.get('workers', 10))))   # cores file read before each K
            print(json.dumps({k: r[k] for k in r if k in ('q', 'K', 'status', 'secs', 'emax', 'bmin')}),
                  ('shapes ' + str(r.get('shapes_used'))) if 'shapes_used' in r else '', flush=True)
