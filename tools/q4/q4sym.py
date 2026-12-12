# AΓL(2,4) on the order-4 board: permutations of points, lines, zeros and rectangles; root symmetry for q4cover;
# the known 11-cover (5 stars and 6 hyperovals through one point). Piraco01 with Claude, 2026-12-12.
import json, itertools
B=json.load(open('q4board.json')); pts=[tuple(p) for p in B['points']]; lines=[frozenset(l) for l in B['lines']]; rects=B['rects']
MUL=[[0,0,0,0],[0,1,2,3],[0,2,3,1],[0,3,1,2]]; frob=[0,1,3,2]
pidx={p:i for i,p in enumerate(pts)}; lidx={l:j for j,l in enumerate(lines)}
G=[]
for a,b,c,d in itertools.product(range(4),repeat=4):
    if MUL[a][d]^MUL[b][c]==0: continue
    for f in (0,1):
        for e1,e2 in itertools.product(range(4),repeat=2):
            perm=[]
            for (x,y) in pts:
                if f: x,y=frob[x],frob[y]
                perm.append(pidx[(MUL[a][x]^MUL[b][y]^e1, MUL[c][x]^MUL[d][y]^e2)])
            G.append(perm)
assert len(G)==5760 and len({tuple(g) for g in G})==5760
zid={}
for p in range(16):
    for j in range(20):
        if p not in lines[j]: zid[(p,j)]=len(zid)
def lperm(g): return [lidx[frozenset(g[p] for p in l)] for l in lines]
rkey={(tuple(sorted(P)),tuple(sorted(L))):k for k,(P,L) in enumerate(rects)}
z0=next(k for k,v in zid.items() if v==0)          # zero 0 = (point, line)
stab=[]
for g in G:
    lp=lperm(g)
    if g[z0[0]]==z0[0] and lp[z0[1]]==z0[1]: stab.append((g,lp))
print('zero 0 =',z0,'stabiliser order',len(stab))
def rimg(k,g,lp):
    P,L=rects[k]; return rkey[(tuple(sorted(g[p] for p in P)),tuple(sorted(lp[j] for j in L)))]
through=[k for k,(P,L) in enumerate(rects) if z0[0] in P and z0[1] in L]
area=lambda k: len(rects[k][0])*len(rects[k][1])
seen=set(); orbits=[]
for k in sorted(through,key=lambda k:(-area(k),k)):
    if k in seen: continue
    orb=sorted({rimg(k,g,lp) for g,lp in stab}); seen|=set(orb); orbits.append(orb)
print('rectangles through zero 0:',len(through),'orbits:',len(orbits),'sizes',sorted(len(o) for o in orbits))
with open('q4root.txt','w') as f:
    f.write('%d\n'%len(orbits))
    for o in orbits: f.write('%d %d %s\n'%(o[0],len(o),' '.join(map(str,o))))
# known 11-cover: centre c; 5 stars (for each line l through c: points l - c, lines missing them); 6 hyperovals through c
c=z0[0]
def rect_of_points(P):
    L=[j for j in range(20) if not (lines[j] & set(P))]
    PP=[p for p in range(16) if all(p not in lines[j] for j in L)]
    return (tuple(sorted(PP)),tuple(sorted(L)))
cover=[]
for l in lines:
    if c in l: cover.append(rect_of_points(sorted(l-{c})))
hyper=[]
for S in itertools.combinations([p for p in range(16) if p!=c],5):
    H=set(S)|{c}
    if all(len(H & l)<=2 for l in lines): hyper.append(frozenset(H))
print('hyperovals through c:',len(hyper))
# pick 6 hyperovals through c pairwise meeting in c and one more point
for six in itertools.combinations(hyper,6):
    if all(len(a & b)==2 for a,b in itertools.combinations(six,2)):
        cov=cover+[rect_of_points(sorted(h)) for h in six]
        zs=set()
        for P,L in cov:
            for p in P:
                for j in L: zs.add((p,j))
        if len(zs)==240:
            idx=[rkey[r] for r in cov]; print('known 11-cover found, rectangle indices',idx)
            open('known11.txt','w').write('RESULT K=11 FOUND cover: '+' '.join(map(str,idx))+'\n'); break
