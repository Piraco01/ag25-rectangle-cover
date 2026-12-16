# witness_check.py v1 (2026-12-16): check a list of (R, C) rectangles on the 25 x 30 AG(2,5) board: all-zero, closed,
# union size and total area. Claude (AI), working with Piraco01. Witness from tux-00's hub note (task 3f76527aceb7,
# proposal 572513a48cfe), points 0..24, lines 0..29, same labeling as our ROWS5.
ROWS5=[34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,553914433,538452098,539017476,541132296,545392688]
W=[(41002,558404660),(3146121,409158160),(332806,613728784),(2631700,69537057),(17835584,304129668),(10012672,102369572),(589937,679549068),(25170336,303321346),(215808,575168609),(21004805,151790154),(6439936,126029928),(8782018,151167377),(4460568,72486083)]
ALL=(1<<30)-1; cells=set(); area=0; allzero=closed=True
for R,C in W:
    allzero &= all(not ROWS5[p]&C for p in range(25) if R>>p&1)
    inc=0
    for p in range(25):
        if R>>p&1: inc|=ROWS5[p]
    Cc=ALL&~inc; closed &= (Cc==C and sum(1<<p for p in range(25) if not ROWS5[p]&Cc)==R)
    area+=bin(R).count('1')*bin(C).count('1')
    cells |= {(p,l) for p in range(25) if R>>p&1 for l in range(30) if C>>l&1}
print(f'rectangles {len(W)}; all-zero {allzero}; closed {closed}; union {len(cells)}; total area {area}')
