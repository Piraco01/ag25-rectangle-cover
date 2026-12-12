# AG(2,4) non-incidence board and its maximal all-zero rectangles (Piraco01 with Claude, 2026-12-12)
import itertools, json, sys
# GF(4) = {0,1,w,w^2} as 0..3 with w=2, w^2=3: addition is XOR; multiplication table
MUL=[[0,0,0,0],[0,1,2,3],[0,2,3,1],[0,3,1,2]]
pts=[(x,y) for x in range(4) for y in range(4)]
lines=[]
for m in range(4):          # y = m x + c
    for c in range(4): lines.append(frozenset(p for p,(x,y) in enumerate(pts) if y==(MUL[m][x]^c)))
for c in range(4):          # x = c
    lines.append(frozenset(p for p,(x,y) in enumerate(pts) if x==c))
assert len(lines)==20 and all(len(l)==4 for l in lines)
assert all(sum(1 for l in lines if p in l and q in l)==1 for p in range(16) for q in range(p+1,16))
Z=[[0 if p in lines[j] else 1 for j in range(20)] for p in range(16)]   # 1 = zero (point not on line)
nz=sum(map(sum,Z)); print('zeros',nz)
# maximal rectangles: closures of point sets: P -> L(P) -> P(L(P))
def L_of(P): return frozenset(j for j in range(20) if all(Z[p][j] for p in P))
def P_of(L): return frozenset(p for p in range(16) if all(Z[p][j] for j in L))
rects=set()
for k in range(1,17):
    for P in itertools.combinations(range(16),k):
        L=L_of(P)
        if not L: continue
        PP=P_of(L)
        if L_of(PP)==L: rects.add((PP,L))
rects=sorted(rects,key=lambda r:(-len(r[0])*len(r[1]),sorted(r[0]),sorted(r[1])))
from collections import Counter
print('maximal rectangles',len(rects)); print('shapes',sorted(Counter((len(a),len(b)) for a,b in rects).items(),key=lambda t:-t[0][0]*t[0][1]))
zid={}
for p in range(16):
    for j in range(20):
        if Z[p][j]: zid[(p,j)]=len(zid)
per=Counter(); 
for P,L in rects:
    for p in P:
        for j in L: per[zid[(p,j)]]+=1
print('rects per zero: min',min(per.values()),'max',max(per.values()))
with open('q4rects.txt','w') as f:
    f.write('%d %d\n'%(nz,len(rects)))
    for P,L in rects: f.write(' '.join(str(zid[(p,j)]) for p in sorted(P) for j in sorted(L))+'\n')
json.dump({'points':pts,'lines':[sorted(l) for l in lines],'rects':[[sorted(P),sorted(L)] for P,L in rects]},open('q4board.json','w'))
