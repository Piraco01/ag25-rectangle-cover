# Orbits of the maximal rectangles of each area under the full group AΓL(2,4) (5,760), for the anchor of q4cover3.
# Output q4orbits.txt: per area (largest first): "AREA a n_orbits", then per orbit "size member..." (members = rect ids).
# Piraco01 with Claude, 2026-12-12.
import json, itertools, collections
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
assert len(G)==5760
LP=[[lidx[frozenset(g[p] for p in l)] for l in lines] for g in G]
rkey={(tuple(sorted(P)),tuple(sorted(L))):k for k,(P,L) in enumerate(rects)}
area=[len(P)*len(L) for P,L in rects]
by=collections.defaultdict(list)
for k in range(len(rects)): by[area[k]].append(k)
out=[]; seen=set()
for A in sorted(by,reverse=True):
    orbs=[]
    for k in by[A]:
        if k in seen: continue
        P,L=rects[k]; orb=set()
        for g,lp in zip(G,LP): orb.add(rkey[(tuple(sorted(g[p] for p in P)),tuple(sorted(lp[j] for j in L)))])
        seen|=orb; orbs.append(sorted(orb))
    out.append((A,orbs)); print('area',A,'rects',len(by[A]),'orbits',len(orbs),[len(o) for o in orbs])
with open('q4orbits.txt','w') as f:
    for A,orbs in out:
        f.write('AREA %d %d\n'%(A,len(orbs)))
        for o in orbs: f.write('%d %s\n'%(len(o),' '.join(map(str,o))))
