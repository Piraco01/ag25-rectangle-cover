# Canonical key of a node LP (nodelp v6/v7): the LP sees only the case, the fixed shape counts, and the multiset of
# (shapes through v, bare count of v) over points and over lines. Nodes with equal keys have the same LP.
import sys, collections
def keys(path):
    out=[]; case=None; H=W=None
    for l in open(path):
        t=l.split()
        if not t: continue
        if t[0]=='CASE':
            case=' '.join(t[1:8]); nsh=int(t[7]); sh=list(map(int,t[8:8+2*nsh])); H=sh[0::2]; W=sh[1::2]
        elif t[0]=='NODE':
            m=list(map(int,t[3:])); rects=list(zip(m[0::2],m[1::2]))
            n=len(H); fix=[0]*n; FP=[[0]*n for _ in range(25)]; FL=[[0]*n for _ in range(30)]; cP=[0]*25; cL=[0]*30; bad=False
            for pm,lm in rects:
                h=bin(pm).count('1'); w=bin(lm).count('1'); i=next((k for k in range(n) if H[k]==h and W[k]==w),-1)
                if i<0: bad=True; break
                fix[i]+=1
                for p in range(25):
                    if pm>>p&1: FP[p][i]+=1; cP[p]|=lm
                for q in range(30):
                    if lm>>q&1: FL[q][i]+=1; cL[q]|=pm
            if bad: out.append((t[1],(case,'outside'))); continue
            kp=tuple(sorted((tuple(FP[p]),24-bin(cP[p]).count('1')) for p in range(25)))
            kl=tuple(sorted((tuple(FL[q]),20-bin(cL[q]).count('1')) for q in range(30)))
            out.append((t[1],(case,tuple(fix),kp,kl)))
    return out
if __name__=='__main__':
    for f in sys.argv[1:]:
        ks=keys(f); c=collections.Counter(k for _,k in ks)
        print('%s: nodes %d, distinct LPs %d, largest group %d'%(f.split('/')[-1],len(ks),len(c),max(c.values())))
