"""Independent check (main session, own code, shares nothing with complete.cpp / factor14.cpp): for sampled matrices S
from the odd-weight search, check T, d, that the edited cells are zeros of the table (S = Z xor E, E inside Z), rank 14
over GF(2), and that the maximal rectangles (a, b) with a in colspace and b in rowspace do not span rank 14 in both
coordinates (needed if S = sum of 14 maximal rectangles). Usage: python -I indep_check.py N seed files..."""
import sys, random
from multiprocessing import Pool
def line(j,t): return sum(1<<i for i in range(25) if ((i//5) if j==0 else ((j-1)*(i//5)+i%5)%5)==t)
LN=[line(j,t) for j in range(6) for t in range(5)]; F=(1<<25)-1; Z=[F&~l for l in LN]
def basis(v):
    b=[]
    for x in v:
        for y in b: x=min(x,x^y)
        if x: b.append(x)
    return b
def inspan(B,v):
    for y in B: v=min(v,v^y)
    return v==0
def rects():
    cl=set(Z); st=list(Z)
    while st:
        a=st.pop()
        for z in Z:
            c=a&z
            if c and c not in cl: cl.add(c); st.append(c)
    return [(a,sum(1<<c for c in range(30) if not LN[c]&a)) for a in cl]
R=None
def init():
    global R; R=rects()
def chk(job):
    f,S=job
    E=[s^z for s,z in zip(S,Z)]; T=sum(bin(e).count('1') for e in E); d=sum(e>0 for e in E)
    ok=all(e&LN[c]==0 and e&~Z[c]==0 for c,e in enumerate(E))
    X=basis(S); rows=[sum((S[c]>>p&1)<<c for c in range(30)) for p in range(25)]; Y=basis(rows)
    C=[(a,b) for a,b in R if inspan(X,a) and inspan(Y,b)]
    ra=len(basis([a for a,_ in C])); rb=len(basis([b for _,b in C]))
    return (f,T,d,ok,len(X),len(R),ra,rb)
if __name__=='__main__':
    N=int(sys.argv[1]); random.seed(int(sys.argv[2])); jobs=[]
    for f in sys.argv[3:]:
        M=[list(map(int,l.split()[-30:])) for l in open(f) if l.startswith('M ')]
        for S in (M if len(M)<=N else random.sample(M,N)): jobs.append((f,S))
    with Pool(10,initializer=init) as p: res=p.map(chk,jobs,chunksize=4)
    import collections
    c=collections.Counter((f,T,d,ok,r,nr,ra>=14 and rb>=14) for f,T,d,ok,r,nr,ra,rb in res)
    for k,v in sorted(c.items()): print(v,'x  file %s T %d d %d edits-on-zeros %s rank %d rects %d could-factor %s'%k)
    print('checked',len(res),'max ranks of candidates',max(r[6] for r in res),max(r[7] for r in res))
