# Step 1: build the AG(2,5) zero pattern and check the transformed rows/columns form tight frames (Gram 5I / eigen 5).
import numpy as np, itertools
F=range(5); pts=[(x,y) for x in F for y in F]
dirs=[(1,0),(0,1),(1,1),(1,2),(1,3),(1,4)]
lines=[]
for (a,b) in dirs:
    # lines with direction (a,b): points p with  b*x - a*y = c
    for c in F: lines.append(frozenset(p for p in pts if (b*p[0]-a*p[1])%5==c))
N=np.array([[1 if p in l else 0 for l in lines] for p in pts]); Z=1-N
assert N.shape==(25,30) and N.sum(0).tolist()==[5]*30 and N.sum(1).tolist()==[6]*25 and Z.sum()==600
def Trow(r):  # centre each parallel class (5 lines) and append sum/sqrt(2880)
    out=[]
    for d in range(6): blk=r[5*d:5*d+5]; out+=list(blk-blk.mean())
    return np.array(out+[r.sum()/np.sqrt(2880)])
def Tcol(c): return np.array(list(c-c.mean())+[c.sum()/np.sqrt(2400)])
U=np.array([Trow(Z[p].astype(float)) for p in range(25)]); V=np.array([Tcol(Z[:,l].astype(float)) for l in range(30)])
G=U@U.T; print("row Gram = 5I:", np.allclose(G,5*np.eye(25)))
ev=np.sort(np.linalg.eigvalsh(V@V.T))[::-1]; print("column Gram eigenvalues (top 26):", np.round(ev[:26],6).tolist())
print("column norms^2:", sorted(set(np.round((V*V).sum(1),6))), " trace", round(float((V*V).sum()),6))
