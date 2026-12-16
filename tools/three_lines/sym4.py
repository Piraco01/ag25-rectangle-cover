# Which permutations of the 4 chosen lines (CLASSES[0][0..3], our order) are realized by a row bijection keeping the
# four-line sub-table (columns restricted to the 20 points as a multiset)? Brute force: f0, f1 free, rest forced.
import itertools, sys
ROWS5=[34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,68227344,138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,553914433,538452098,539017476,541132296,545392688]
NP,NL=25,30
LP=[sum(1<<p for p in range(NP) if ROWS5[p]>>l&1) for l in range(NL)]
seen=[0]*NL; CL=[]
for l in range(NL):
    if not seen[l]:
        c=[j for j in range(NL) if j==l or not (LP[j]&LP[l])]
        for j in c: seen[j]=1
        CL.append(c)
lines=CL[0][:4]; U=0
for l in lines: U|=LP[l]
P=[[p for p in range(NP) if LP[l]>>p&1] for l in lines]
cols=sorted(LP[l]&U for l in range(NL))
trans=set(LP[l]&U for l in range(NL) if bin(LP[l]&U).count('1')==4)
assert len(trans)==25
ok=[]
for pi in itertools.permutations(range(4)):
    cnt=0
    for f0 in itertools.permutations(range(5)):
        for f1 in itertools.permutations(range(5)):
            rm={}
            for j in range(5): rm[P[0][j]]=P[pi[0]][f0[j]]; rm[P[1][j]]=P[pi[1]][f1[j]]
            # for each point on line 2 / 3 find image via transversals through it and a point of line 0 / 1
            good=True
            for i in (2,3):
                for p in P[i]:
                    imgs=set()
                    for T in trans:
                        if T>>p&1:
                            q=[x for x in P[0] if T>>x&1][0]; r=[x for x in P[1] if T>>x&1][0]
                            img=[T2 for T2 in trans if T2>>rm[q]&1 and T2>>rm[r]&1]
                            if len(img)!=1: good=False; break
                            imgs.add([x for x in P[pi[i]] if img[0]>>x&1][0])
                    if not good or len(imgs)!=1: good=False; break
                    rm[p]=imgs.pop()
                if not good: break
            if not good: continue
            if len(set(rm.values()))!=20: continue
            img=sorted(sum(1<<rm[p] for p in range(NP) if (LP[l]&U)>>p&1) for l in range(NL))
            if img==cols: cnt+=1
    if cnt: ok.append((pi,cnt))
print('lines',lines,'x-structure: realized line perms',len(ok)); 
for pi,c in ok: print(pi,c)
