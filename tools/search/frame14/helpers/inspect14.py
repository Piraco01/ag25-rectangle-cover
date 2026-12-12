import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lp14, collections
M = lp14.Model(48); C = lp14.CG(M, 'min', verbose=False); r = C.run()
sol = C.H.getSolution(); cv = sol.col_value; y = sol.row_dual
print('value', r['value'], 'x', r['x'])
for side in range(2):
    rows = [(cv[C.colidx[j]], c) for j, c in enumerate(C.cols) if c[0] == side and cv[C.colidx[j]] > 1e-6]
    tot = sum(v for v, c in rows); sc = sum(v * float(lp14.SCORE[side](c[2], c[3])) for v, c in rows)
    byE = collections.Counter(); 
    for v, c in rows: byE[(c[2], c[3])] += v
    print('side', side, 'lines', round(tot, 3), 'score', round(sc, 3), 'X', round(sum(v * c[2] for v, c in rows), 3))
    for (e, sq), v in sorted(byE.items()): print('   e=%d q=%d  y=%.3f  g=%.3f' % (e, sq, v, float(lp14.SCORE[side](e, sq))))
print('duals: count', round(y[0], 4), round(y[C.N], 4), 'sumx', round(y[C.R_SUMX], 4), 'area', round(y[C.R_AREA], 4), 'cap', round(y[C.R_CAP], 4), 'score rows', round(y[C.R_SC[0]], 4), round(y[C.R_SC[1]], 4))
