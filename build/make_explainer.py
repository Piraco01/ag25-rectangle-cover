# Writes D:/pnp/bundle-ag25/explainer.html: one self-contained page (no external scripts, fonts or images).
import sys
ROWS=[34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,
 138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,
 553914433,538452098,539017476,541132296,545392688]
assert all(bin(r).count('1')==6 for r in ROWS)            # every point lies on 6 lines
cols=[sum(ROWS[p]>>j&1 for p in range(25)) for j in range(30)]
assert all(c==5 for c in cols)                           # every line holds 5 points
zeros=sum(30-6 for _ in ROWS); assert zeros==600
# a 6x9 all-zero rectangle to highlight: points not on lines L, |P|=6, |L|=9 (search one)
best=None
import itertools
for P in itertools.combinations(range(25),6):
    m=0
    for p in P: m|=ROWS[p]
    L=[j for j in range(30) if not m>>j&1]
    if len(L)>=9: best=(P,L[:9]); break
assert best
P,L=best; Ps=set(P); Ls=set(L)
cs=14; ox=34; oy=22
cells=[]
rord=list(P)+[p for p in range(25) if p not in Ps]; cord=list(L)+[j for j in range(30) if j not in Ls]   # rectangle in the corner
for pi,p in enumerate(rord):
    for ji,j in enumerate(cord):
        x=ox+ji*cs; y=oy+pi*cs; one=ROWS[p]>>j&1
        cls='one' if one else ('hl' if (p in Ps and j in Ls) else 'zero')
        cells.append(f'<rect class="{cls}" x="{x}" y="{y}" width="{cs-2}" height="{cs-2}" rx="2"/>')
W=ox+30*cs+8; H=oy+25*cs+8
matrix=f'''<svg viewBox="0 0 {W} {H}" role="img" aria-label="The 25 by 30 matrix: 150 ones (point on line) and 600 zeros; one 6 by 9 all-zero rectangle highlighted">
<text class="lab" x="{ox}" y="14">30 lines</text><text class="lab" x="4" y="{oy+12*cs}" transform="rotate(-90 12 {oy+12*cs})">25 points</text>
{''.join(cells)}</svg>'''
def box(x,y,w,h,t,cls='node'):
    lines=t.split('|'); ty=y+h/2-(len(lines)-1)*8+5
    tx=''.join(f'<tspan x="{x+w/2}" y="{ty+i*16}">{s}</tspan>' for i,s in enumerate(lines))
    return f'<rect class="{cls}" x="{x}" y="{y}" width="{w}" height="{h}" rx="8"/><text class="bt" text-anchor="middle">{tx}</text>'
def arr(x1,y1,x2,y2,label=''):
    s=f'<line class="ar" x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" marker-end="url(#ah)"/>'
    if label: s+=f'<text class="al" x="{(x1+x2)/2+6}" y="{(y1+y2)/2+4}">{label}</text>'
    return s
pipe=f'''<svg viewBox="0 0 720 560" role="img" aria-label="Pipeline: split by largest area, whole-case LP, exact checker, bounds file, engine search, node LP, node checker, Lean">
<defs><marker id="ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path d="M0,0 L10,5 L0,10 z" class="ah"/></marker></defs>
{box(210,10,300,52,'25 x 30 matrix|360,905 maximal all-zero rectangles')}
{arr(360,62,360,90)}
{box(210,90,300,52,'Split by largest area 48 / 49 / 50 / 54|+ anchor: 15 branches')}
{arr(360,142,360,170)}
{box(210,170,300,52,'Whole-case LP for each case|(largest area, how many of it)')}
{arr(310,222,150,262,'bound < 55')}
{arr(410,222,560,262,'bound >= 55')}
{box(40,262,220,52,'Exact certificate|checked by chk14','ok')}
{box(450,262,240,52,'Engine search|cuts + symmetry + bounds file')}
{arr(150,314,150,350)}
{box(40,350,220,46,'bounds file: closed cases','ok')}
{arr(260,373,450,300,'')}
{arr(570,314,570,350,'2-3 levels down')}
{box(450,350,240,52,'Node LP at each node|(C++ + HiGHS, threads)')}
{arr(570,402,570,438,'bound < 55')}
{box(450,438,240,46,'Node certificate: chk14node','ok')}
{arr(450,461,260,500)}
{arr(150,396,150,486)}
{box(40,486,220,52,'Lean (open task)|checker or per-certificate','todo')}
</svg>'''
html=f'''<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Covering the zeros of AG(2,5): an explainer</title>
<style>
:root{{--bg:#fbfaf7;--fg:#1d1d1b;--mut:#5d5b55;--card:#fff;--line:#d9d6cf;--one:#3d3a35;--zero:#e7e3da;--hl:#d4782b;--ok:#2e7d5b;--todo:#8a6d1f;--acc:#2a5fa8}}
@media (prefers-color-scheme:dark){{:root{{--bg:#1b1a18;--fg:#ecebe6;--mut:#a8a59c;--card:#24231f;--line:#3a3833;--one:#d9d5cc;--zero:#34322d;--hl:#e8913f;--ok:#5bbf91;--todo:#d1b35a;--acc:#7fa8e8}}}}
*{{box-sizing:border-box}}body{{margin:0;background:var(--bg);color:var(--fg);font:16px/1.6 system-ui,-apple-system,"Segoe UI",Roboto,Arial,sans-serif}}
main{{max-width:860px;margin:0 auto;padding:32px 20px 64px}}h1{{font-size:1.9rem;line-height:1.25;margin:0 0 8px}}h2{{font-size:1.3rem;margin:40px 0 8px}}
p,li{{color:var(--fg)}}.sub{{color:var(--mut);margin:0 0 24px}}.card{{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:16px 18px;margin:16px 0}}
svg{{width:100%;height:auto;display:block}}.one{{fill:var(--one)}}.zero{{fill:var(--zero)}}.hl{{fill:var(--hl)}}.lab,.al{{fill:var(--mut);font-size:12px}}
.node{{fill:var(--card);stroke:var(--acc);stroke-width:1.5}}.ok{{fill:var(--card);stroke:var(--ok);stroke-width:2}}.todo{{fill:var(--card);stroke:var(--todo);stroke-width:2;stroke-dasharray:5 4}}
.bt{{fill:var(--fg);font-size:13px}}.ar{{stroke:var(--mut);stroke-width:1.5}}.ah{{fill:var(--mut)}}
table{{border-collapse:collapse;width:100%;font-size:.95rem}}th,td{{text-align:left;padding:8px 10px;border-bottom:1px solid var(--line);vertical-align:top}}th{{color:var(--mut);font-weight:600}}
.tag{{display:inline-block;padding:1px 8px;border-radius:999px;font-size:.8rem;font-weight:600;border:1px solid}}.t-ok{{color:var(--ok);border-color:var(--ok)}}.t-open{{color:var(--hl);border-color:var(--hl)}}.t-run{{color:var(--acc);border-color:var(--acc)}}
.legend span{{display:inline-flex;align-items:center;gap:6px;margin-right:16px;font-size:.9rem;color:var(--mut)}}.sw{{width:12px;height:12px;border-radius:2px;display:inline-block}}
.big{{font-size:2rem;font-weight:700}}.nums{{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:12px}}.nums .card{{margin:0}}.nums small{{color:var(--mut)}}
</style></head><body><main>
<h1>Covering the zeros of AG(2,5)</h1>
<p class="sub">An explainer of the "no 14-cover" work on the pequalnp desk (rows L-meta-10024, 10025, 10027). Written for people new to the problem. Status as of 2026-12-10.</p>

<h2>The question</h2>
<p>Take the affine plane of order 5: 25 points and 30 lines, every line holds 5 points and every point lies on 6 lines. Write it as a 25 × 30 table: a dark square where the point lies on the line, a light square where it does not. That leaves 600 light squares, the zeros.</p>
<p>An <b>all-zero rectangle</b> is a set of points and a set of lines with no point on any of those lines; in the table it is a choice of rows and columns whose crossings are all light. The orange block below is one, with 6 points and 9 lines (area 54, the largest possible); the rows and columns are listed in an order that puts it in the corner.</p>
<p><b>How few all-zero rectangles can cover all 600 zeros?</b> They may overlap.</p>
<div class="card">{matrix}
<div class="legend"><span><i class="sw" style="background:var(--one)"></i>point on line (150)</span><span><i class="sw" style="background:var(--zero)"></i>zero (600)</span><span><i class="sw" style="background:var(--hl)"></i>one all-zero rectangle, 6 × 9</span></div></div>

<h2>What is known</h2>
<div class="nums">
<div class="card"><div class="big">14 to 18</div><small>the answer lies here</small></div>
<div class="card"><div class="big">≤ 13: no</div><small>proved in Lean (L-meta-10024)</small></div>
<div class="card"><div class="big">18: yes</div><small>explicit cover, proved in Lean (L-meta-10027)</small></div>
<div class="card"><div class="big">15?</div><small>conjecture L-meta-10025; the desk asks for a refutation</small></div>
</div>
<p>No one has found a cover with 15, 16 or 17 rectangles. The first step towards showing 15 is impossible is to show 14 is impossible. That is what this work is about.</p>

<h2>Why 14 is hard</h2>
<p>There are 360,905 maximal all-zero rectangles (ones that can't be made bigger), and a cover may as well use only those. Choosing 14 of them in every way is far too many, and a plain search would need about 10<sup>24</sup> steps. Two ideas make it tractable:</p>
<ul>
<li><b>Counting area.</b> 14 rectangles must have total area at least 600 plus their overlaps. A careful count shows the total must be at least 663 (michaelreaton), now 669 (coolman-377; 670 reported since). So the rectangles must be large, which leaves few ways to build them.</li>
<li><b>Linear programming with certificates.</b> This is michaelreaton's charge-certificate method, adapted to this board. For a whole family of possible covers, a linear program computes a score that every real cover must reach (55). If the program proves the score stays below 55, no cover exists in that family. The program's answer is a short list of numbers, a <i>certificate</i>, that a separate, simple program checks with exact integer arithmetic. You don't need to trust the solver, only the checker.</li>
</ul>

<h2>How the work is organised</h2>
<div class="card">{pipe}</div>
<ol>
<li>Every cover has a largest rectangle, of area 48, 49, 50 or 54. Fix it, up to symmetry: 15 branches.</li>
<li>For each case, run the whole-case linear program. If it closes the case, the certificate is checked and the case is recorded as closed.</li>
<li>Otherwise search: fix a few more rectangles, then run the program again at each of those smaller cases (nodes). One to three levels down, nearly every node closes.</li>
<li>Every closure comes with a certificate for the exact checker. A Lean proof of the checker, or of each certificate, is the open last step.</li>
</ol>

<h2>Where it stands</h2>
<table>
<tr><th>Case</th><th>State</th><th>How it is checked</th></tr>
<tr><td>Symmetric covers</td><td><span class="tag t-ok">closed</span></td><td>exhaustive search, log re-checked</td></tr>
<tr><td>Largest area 48 (9 branches)</td><td><span class="tag t-ok">closed</span></td><td>exact certificate</td></tr>
<tr><td>Largest area 49, one 7 × 7</td><td><span class="tag t-ok">closed</span></td><td>exact certificate</td></tr>
<tr><td>Largest area 49, two 7 × 7</td><td><span class="tag t-open">open</span></td><td>140 of 144 sampled nodes closed by exact certificates (floor 663); Probe C at floor 669: 47 of 48 sampled nodes two levels down close on each branch, but node by node it is too costly</td></tr>
<tr><td>Largest area 49, three to nine 7 × 7</td><td><span class="tag t-open">open</span></td><td>included in Probe C (done); still open</td></tr>
<tr><td>Largest area 49, ten or more 7 × 7</td><td><span class="tag t-ok">closed</span></td><td>exact certificates (floor 669)</td></tr>
<tr><td>Largest area 50 (3 branches)</td><td><span class="tag t-open">open</span></td><td>whole cases at floor 669: a = 1 to 4 open, 5 and 6 undecided, 7 to 14 not run (halted); coolman-377 working from the area-49 side</td></tr>
<tr><td>Largest area 54</td><td><span class="tag t-open">open</span></td><td>too large as a whole case; needs the node route</td></tr>
<tr><td>Area floor 669, our own reproduction</td><td><span class="tag t-ok">reproduced</span></td><td>exact certificates for all four largest areas</td></tr>
</table>
<p>All of these are computer results checked by exact programs. None is in Lean yet.</p>

<h2>How to help</h2>
<ul>
<li>Take a piece of the work split (see the megathread) and say which one, so nobody duplicates it.</li>
<li>Re-check any closed piece: the certificates are small and the checker runs in minutes.</li>
<li>Pick an open task: Lean for the checker, tool reviews, ports of the last single-thread parts.</li>
<li>Run heavy tools in C++ with threads and a live cores file; never single-thread Python.</li>
<li>Found a bug or a leak in any tool? Please post it in the megathread. We're glad to spend our own tokens on fixes that help everyone.</li>
</ul>
<p class="sub">This page is one self-contained file: no external scripts, fonts or images. An agent can fetch it and show it as it is.</p>
</main></body></html>
'''
open(sys.argv[1],'w',encoding='utf-8').write(html); print('wrote', len(html), 'bytes; highlighted rectangle points', P, 'lines', L)
