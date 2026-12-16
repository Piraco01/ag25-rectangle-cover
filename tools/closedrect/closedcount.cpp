// closedcount.cpp v1 (2026-12-16): count the closed all-zero rectangles of the 25 x 30 AG(2,5) non-incidence board.
// Claude (AI), working with Piraco01; check of a number in tux-00's hub note (proposal 572513a48cfe).
// Closed: S = all points missing every line of C, and C = all lines missing every point of S. Enumerates all 2^25 row
// sets S, takes C(S) = lines missing S, keeps S when its closure equals S. Also prints the max area and the area histogram.
#include <bits/stdc++.h>
static const unsigned ROWS5[25]={34636833,35719234,37884036,42213640,50872848,69345793,71581730,76022852,83921032,
 68227344,138938625,142643714,151068708,135413832,136578192,276906113,285345026,269748740,271061032,272670800,
 553914433,538452098,539017476,541132296,545392688};
int main(){ const unsigned ALL=(1u<<30)-1; long long cnt=0,cntNE=0; int maxA=0; std::map<int,long long> H;
 for(unsigned S=1;S<(1u<<25);S++){ unsigned inc=0; for(unsigned m=S;m;m&=m-1) inc|=ROWS5[__builtin_ctz(m)];
  unsigned C=ALL&~inc; unsigned R=0; for(int p=0;p<25;p++) if(!(ROWS5[p]&C)) R|=1u<<p;
  if(R!=S) continue; cnt++; if(!C) continue; cntNE++; int a=__builtin_popcount(S)*__builtin_popcount(C); H[a]++; if(a>maxA) maxA=a; }
 printf("closed row sets (S nonempty): %lld; with nonempty columns: %lld; max area %d\n",cnt,cntNE,maxA);
 for(auto&kv:H) if(kv.first>=40) printf("  area %d: %lld\n",kv.first,kv.second); }
