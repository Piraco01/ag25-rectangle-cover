# lp14mt: multicore driver for the K=14 profile LP + exact certificate (L-meta-10025, step 4).
# Master LP in HiGHS (threads from the cores file), pricing in price14.exe (C++, threads from the same cores file,
# re-read every round). Model = lp14.py v3 (min form, class-aware point bound) + cells per pattern <= zeros of the line.
# Run hygiene: BelowNormal priority; >= 1 core kept free; stop file checked every round (then a clean exit with the
# log); every round logged (value, columns, tags, secs, threads, code hashes) to LOG.jsonl; result + cert written.
#   python -I lp14mt.py CAP --cores FILE --stop FILE --log FILE --out CERT.json
import os, sys, json, time, argparse, subprocess, hashlib, ctypes
from fractions import Fraction as Fr
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'pylib_highs')); sys.path.insert(0, HERE)
import numpy as np
import highspy as hi
import lp14

def below_normal():
    try:   # BELOW_NORMAL; handle types set so the call works on 64-bit Python (it failed silently before)
        k = ctypes.windll.kernel32; k.GetCurrentProcess.restype = ctypes.c_void_p
        k.SetPriorityClass.argtypes = [ctypes.c_void_p, ctypes.c_uint32]; k.SetPriorityClass(k.GetCurrentProcess(), 0x4000)
    except Exception: pass
def cores(path):
    hw = os.cpu_count() or 2; c = hw - 1
    try: c = int(open(path).read().split()[0])
    except Exception: pass
    return max(1, min(c, hw - 1))
def h16(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()[:16]

class Server:
    def __init__(s, M, coresf, specf):
        with open(specf, 'w') as f:
            f.write('%d %d %d %d %d %d %d %d %d\n' % (M.K, M.cap, M.c2, M.budget, M.em[0], M.em[1], M.n, M.alo, M.ahi))
            for h, w in M.sh: f.write('%d %d\n' % (h, w))
        s.p = subprocess.Popen([os.path.join(HERE, 'price14.exe'), specf, coresf], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, bufsize=1)
        s.prof = [[], []]
        for side in range(2):
            hdr = s.p.stdout.readline().split(); assert hdr[0] == 'PROFILES' and int(hdr[1]) == side, hdr
            for _ in range(int(hdr[2])):
                v = list(map(int, s.p.stdout.readline().split())); s.prof[side].append((tuple(v[1:]), v[0]))
        assert s.p.stdout.readline().strip() == 'READY'
    def send(s, head, beta, cnt, inc, tags):
        L = [head, '%.17g %.17g' % beta, '%.17g %.17g' % cnt, ' '.join('%.17g' % v for v in inc[0]), ' '.join('%.17g' % v for v in inc[1]), str(len(tags))]
        for t, yv in tags: L.append('%.17g ' % yv + ' '.join(map(str, t)))
        s.p.stdin.write('\n'.join(L) + '\n'); s.p.stdin.flush()
    def iter(s, beta, cnt, inc, tags, all_=False, tol=1e-7):
        s.send('ITER %d %.3g' % (1 if all_ else 0, tol), beta, cnt, inc, tags)
        hdr = s.p.stdout.readline().split(); assert hdr[0] == 'COLS', hdr; out = []; n = len(inc[0])
        for _ in range(int(hdr[1])):
            v = s.p.stdout.readline().split(); side, idx, e, sq = map(int, v[:4]); rc = float(v[4]); nt = int(v[5]); r = list(map(int, v[6:]))
            out.append((side, idx, e, sq, rc, [tuple(r[k * n:(k + 1) * n]) for k in range(nt)]))
        assert s.p.stdout.readline().strip() == 'END'; return out
    def maxv(s, lam, inc, tags):
        s.send('MAXV', lam, (0.0, 0.0), inc, tags); v = s.p.stdout.readline().split(); assert v[0] == 'MAXV'; return float(v[1]), float(v[2])
    def close(s):
        try: s.p.stdin.write('QUIT\n'); s.p.stdin.flush(); s.p.wait(10)
        except Exception: s.p.kill()

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cap', type=int); ap.add_argument('--cores', required=True); ap.add_argument('--stop', required=True)
    ap.add_argument('--log', required=True); ap.add_argument('--out', required=True); ap.add_argument('--maxit', type=int, default=1000)
    ap.add_argument('--c2', type=int, default=None); ap.add_argument('--a', type=int, default=None); ap.add_argument('--xmax', type=int, default=None)
    a = ap.parse_args(); below_normal(); t0 = time.time()
    lp14.ROWCLS[0] = True; M = lp14.Model(a.cap, xmax=a.xmax, c2=a.c2, alo=a.a if a.a else 1, ahi=a.a if a.a else None); n = M.n; N = n + 1
    hashes = {'lp14mt.py': h16(__file__), 'price14.exe': h16(os.path.join(HERE, 'price14.exe')), 'lp14.py': h16(os.path.join(HERE, 'lp14.py'))}
    log = open(a.log, 'a'); logw = lambda d: (log.write(json.dumps(d) + '\n'), log.flush())
    logw({'event': 'start', 'cap': a.cap, 'c2': M.c2, 'a': [M.alo, M.ahi], 'xmax': M.XMAX, 'K': M.K, 'budget': M.budget, 'emax': M.em, 'shapes': M.sh, 'hashes': hashes, 'time': time.ctime()})
    S = Server(M, a.cores, a.out + '.spec'); prof = S.prof
    print('cap %d c2 %d a %d..%d X <= %d: profiles %d / %d, setup %.1fs' % (a.cap, M.c2, M.alo, M.ahi, M.XMAX, len(prof[0]), len(prof[1]), time.time() - t0), flush=True)
    R_SUMX, R_AREA, R_CAP = 2 * N, 2 * N + 1, 2 * N + 2; R_SC = [2 * N + 3, 2 * N + 4]; nrows = 2 * N + 5
    H = hi.Highs(); H.setOptionValue('output_flag', False)
    lo = np.zeros(nrows); up = np.zeros(nrows)
    lo[0] = up[0] = 25; lo[N] = up[N] = 30; lo[R_SUMX] = up[R_SUMX] = M.K
    lo[R_AREA] = 600 + M.XMIN; up[R_AREA] = 600 + M.XMAX; lo[R_CAP] = M.alo; up[R_CAP] = M.ahi
    for r in R_SC: lo[r] = 0; up[r] = hi.kHighsInf
    H.addRows(nrows, lo, up, 0, np.zeros(nrows + 1, dtype=np.int32), np.array([], dtype=np.int32), np.array([], dtype=float))
    for i in range(n):
        h, w = M.sh[i]; nz = [i + 1, N + i + 1, R_SUMX, R_AREA]; c = [-h, -w, 1, h * w]
        if h * w == M.cap: nz.append(R_CAP); c.append(1)
        H.addCol(0, 0, M.K, len(nz), np.array(nz, dtype=np.int32), np.array(c, dtype=float))
    H.addCol(-1, -hi.kHighsInf, hi.kHighsInf, 2, np.array(R_SC, dtype=np.int32), np.array([-1., -1.]))
    ncols = n + 1; slots = {}; slack_cols = []; pat = []; seen = set()
    def add_cols(cols):
        nonlocal nrows, ncols; k = 0
        for side, idx, e, sq, rc, tags in cols:
            key = (side, idx, tuple(sorted(tags)))
            if key in seen: continue
            seen.add(key); cfg = prof[side][idx][0]; ent = {}
            for t in tags: ent[t] = ent.get(t, 0) + 1
            for t in ent:
                if t not in slots:
                    slots[t] = nrows; nrows += 1; H.addRow(0, 0, 0, np.array([], dtype=np.int32), np.array([], dtype=float))
                    for sg in (1.0, -1.0):   # penalty slacks keep the master feasible; must end at 0
                        H.addCol(1000.0, 0, hi.kHighsInf, 1, np.array([slots[t]], dtype=np.int32), np.array([sg])); slack_cols.append(ncols); ncols += 1
            ws = [sum(t) - 1 for t in tags]; sc = lp14.g_row_cls(tuple(sorted(ws + [1] * (e - sum(ws))))) if side == 0 else lp14.g_col(e, sq)
            nz = [side * N, R_SC[side]]; c = [1, float(sc)]
            for i, v in enumerate(cfg):
                if v: nz.append(side * N + i + 1); c.append(v)
            for t, kk in ent.items(): nz.append(slots[t]); c.append(kk if side else -kk)
            H.addCol(0, 0, hi.kHighsInf, len(nz), np.array(nz, dtype=np.int32), np.array(c, dtype=float))
            pat.append((ncols, side, idx, e, sq, ent, float(sc))); ncols += 1; k += 1
        return k
    def duals():
        y = list(H.getSolution().row_dual)
        beta = (y[R_SC[0]], y[R_SC[1]]); cnt = (y[0], y[N]); inc = ([y[i + 1] for i in range(n)], [y[N + i + 1] for i in range(n)])
        return y, beta, cnt, inc, [(t, y[r]) for t, r in slots.items()]
    # initial columns: every profile's best pattern at zero prices (beta = 1)
    k0 = add_cols(S.iter((1.0, 1.0), (0.0, 0.0), ([0.0] * n, [0.0] * n), [], all_=True))
    print('initial columns %d  %.1fs' % (k0, time.time() - t0), flush=True)
    val = None; it = 0
    for it in range(a.maxit):
        if os.path.exists(a.stop):
            logw({'event': 'stopped', 'it': it, 'secs': round(time.time() - t0, 1)}); print('STOPPED by stop file'); S.close(); return
        th = cores(a.cores); H.setOptionValue('threads', th); t1 = time.time(); H.run(); st = H.getModelStatus()
        if st != hi.HighsModelStatus.kOptimal: print('LP status', st); logw({'event': 'lp_fail', 'status': str(st)}); S.close(); return
        val = -H.getInfo().objective_function_value; tl = time.time() - t1
        y, beta, cnt, inc, tags = duals(); t2 = time.time(); cols = S.iter(beta, cnt, inc, tags); tp = time.time() - t2
        k = add_cols(cols); worst = min([c[4] for c in cols], default=0.0)
        d = {'event': 'round', 'it': it, 'value': round(val, 6), 'columns': len(pat), 'tags': len(slots), 'added': k, 'most_negative_rc': worst,
             'lp_secs': round(tl, 1), 'price_secs': round(tp, 1), 'threads': th, 'secs': round(time.time() - t0, 1)}
        logw(d); print('it %d value %.4f columns %d tags %d added %d rc %.2e  lp %.1fs price %.1fs  %d thr  %.0fs' % (it, val, len(pat), len(slots), k, worst, tl, tp, th, time.time() - t0), flush=True)
        if k == 0: break
    cv = H.getSolution().col_value; slack = sum(cv[j] for j in slack_cols)
    res = {'event': 'lp_done', 'cap': a.cap, 'value': round(val, 6), 'need': M.need, 'rounds': it + 1, 'columns': len(pat), 'tags': len(slots),
           'slack_left': slack, 'x': {'%dx%d' % M.sh[i]: round(cv[i], 3) for i in range(n) if cv[i] > 1e-6}, 'secs': round(time.time() - t0, 1)}
    logw(res); print(json.dumps(res), flush=True)
    if slack > 1e-7 or val >= M.need:
        print('no certificate: value %.4f vs need %d (slack %.2e)' % (val, M.need, slack)); S.close(); return
    # ---- exact certificate: round duals to 1e-6, repair base (server max + margin, rounded up to 1e-9) and slot exactly
    y, beta, cnt, inc, tags = duals(); D6 = 10 ** 6; r6 = lambda v: Fr(round(v * D6), D6)
    lam = [r6(beta[0]), r6(beta[1])]; pay = [[-r6(v) for v in inc[s]] for s in range(2)]
    charge = {t: -r6(yv) for t, yv in tags if r6(yv) != 0}
    A = -r6(y[R_AREA]); anc = -r6(y[R_CAP])
    mx = S.maxv((float(lam[0]), float(lam[1])), ([-float(v) for v in pay[0]], [-float(v) for v in pay[1]]), [(t, -float(v)) for t, v in charge.items()])
    S.close()
    base = [Fr(int(np.ceil((m + 1e-8) * 10 ** 9)), 10 ** 9) for m in mx]
    slot = max(pay[0][i] * h + pay[1][i] * w - A * (h * w) - anc * (1 if h * w == M.cap else 0) for i, (h, w) in enumerate(M.sh))
    lhs = 25 * base[0] + 30 * base[1] + M.K * slot + max(A * (600 + M.XMIN), A * (600 + M.XMAX)) + max(anc * M.alo, anc * M.ahi)
    rhs = M.need * (lam[0] + lam[1]); okc = lhs < rhs
    SF = lambda v: '%d/%d' % (v.numerator, v.denominator)
    cert = {'problem': 'L-meta-10025: no cover of the 600 zeros of the 25x30 AG(2,5) non-incidence matrix by K maximal all-zero '
                       'rectangles with all areas <= cap, alo..ahi of them of area cap and the others of area <= c2 (premises: frame need per side, total excess in [xmin, xmax], per-line '
                       'excess caps, <= 24 / 20 excess cells per point / line; see frame14-maths-L-meta-10025.md)',
            'K': M.K, 'cap': M.cap, 'c2': M.c2, 'alo': M.alo, 'ahi': M.ahi, 'need': M.need, 'xmin': M.XMIN, 'xmax': M.XMAX, 'emax': M.em, 'cells_le_zeros': True,
            'shapes': [list(t) for t in M.sh], 'lam': [SF(v) for v in lam], 'pay': [[SF(v) for v in p] for p in pay],
            'charges': [[list(t), SF(v)] for t, v in sorted(charge.items())], 'A': SF(A), 'anc': SF(anc),
            'base': [SF(v) for v in base], 'slot': SF(slot), 'lhs': SF(lhs), 'rhs': SF(rhs), 'lp_value': round(val, 6),
            'generator': 'search/frame14/lp14mt.py + price14.exe', 'hashes': hashes, 'secs': round(time.time() - t0, 1)}
    json.dump(cert, open(a.out, 'w'), indent=0)
    logw({'event': 'cert', 'ok': okc, 'lhs': float(lhs), 'rhs': float(rhs), 'out': a.out, 'secs': round(time.time() - t0, 1)})
    print('certificate: LHS %.6f vs %.6f -> %s; wrote %s' % (float(lhs), float(rhs), 'OK (now run the checker)' if okc else 'FAILS', a.out), flush=True)

if __name__ == '__main__': main()
