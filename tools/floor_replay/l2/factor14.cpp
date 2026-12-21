// L2 (main session, own code): can a binary matrix S (25 points x 30 lines, AG(2,5) labels i = 5x + y, line (j,t) on form
// x, y, x+y, 2x+y, 3x+y, 4x+y) be a GF(2) sum of 14 maximal all-one rectangles of Z (Z = 1 off the incidences)?
// If rank S = 14 then S = R C^T forces span(R) = colspace X and span(C) = rowspace Y, so the 14 point masks lie in X and
// the 14 line masks in Y and must span them. Necessary condition: the candidates
//   A = { x in X \ 0 : y(x) = all lines avoiding x is nonzero and in Y }          (no closure required: weaker filter)
//   B = { y in Y \ 0 : x(y) = all points off every line of y is nonzero and in X }
// must each give rank 14 in both coordinates. We print: rank, rank_x(A), rank_y(A), rank_x(B), rank_y(B), |A|, |B|.
// Input: one matrix per line, 30 column masks (25-bit). Output one line per matrix.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
static u64 LN[30];
struct Basis { vector<u64> b; // reduced, by highest bit
  bool add(u64 v){ for(u64 x: b) if((v^x)<v) v^=x; if(!v) return false; for(auto&x: b) if((x^v)<x) x^=v; b.push_back(v); sort(b.rbegin(), b.rend()); return true; }
  bool has(u64 v) const { for(u64 x: b) if((v^x)<v) v^=x; return v==0; }
  int rank() const { return (int)b.size(); } };
int rk(const vector<u64>& v){ Basis B; for(u64 x: v) B.add(x); return B.rank(); }
int main(){
  for(int j=0;j<6;j++) for(int t=0;t<5;t++){ u64 m=0; for(int i=0;i<25;i++){ int x=i/5,y=i%5; int lv= j==0? x : ((j-1)*x+y)%5; if(lv==t) m|=1ULL<<i; } LN[5*j+t]=m; }
  string s; long n=0;
  while(getline(cin,s)){
    if(s.empty()) continue; istringstream is(s); vector<u64> col(30); for(int c=0;c<30;c++) is>>col[c];
    Basis X, Y; for(int c=0;c<30;c++) X.add(col[c]);
    vector<u64> rows(25,0); for(int p=0;p<25;p++){ u64 r=0; for(int c=0;c<30;c++) if(col[c]>>p&1) r|=1ULL<<c; rows[p]=r; Y.add(r); }
    int r=X.rank(); if(r!=Y.rank()){ cerr<<"rank mismatch\n"; return 1; }
    // enumerate X and Y spans
    auto spanall=[&](const vector<u64>& b){ vector<u64> v{0}; for(u64 x: b){ size_t k=v.size(); for(size_t i=0;i<k;i++) v.push_back(v[i]^x);} return v; };
    vector<u64> Xs=spanall(X.b), Ys=spanall(Y.b);
    vector<u64> ax, ay, bx, by;
    for(u64 x: Xs){ if(!x) continue; u64 y=0; for(int c=0;c<30;c++) if(!(LN[c]&x)) y|=1ULL<<c; if(y && Y.has(y)){ ax.push_back(x); ay.push_back(y);} }
    for(u64 y: Ys){ if(!y) continue; u64 u=0; for(int c=0;c<30;c++) if(y>>c&1) u|=LN[c]; u64 x=((1ULL<<25)-1)&~u; if(x && X.has(x)){ bx.push_back(x); by.push_back(y);} }
    printf("%d %d %d %d %d %zu %zu\n", r, rk(ax), rk(ay), rk(bx), rk(by), ax.size(), bx.size()); n++;
  }
  fprintf(stderr,"%ld matrices\n",n); return 0; }
