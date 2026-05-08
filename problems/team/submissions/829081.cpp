#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n; cin>>n;
  int x[n],y[n],z[n];
  for(int i=0;i<n;++i) cin>>x[i]>>y[i]>>z[i];
  priority_queue<pair<int,int>> qx,qy,qz;
  for(int i=0;i<n;++i)
    qx.emplace(x[i],i),
    qy.emplace(y[i],i),
    qz.emplace(z[i],i);
  bool f[n]{};
  while(qx.size() && qy.size() && qz.size()){
    for(auto*q:{&qx,&qy,&qz})
      while(q->size() && f[q->top().second]) q->pop();
    if(!qx.size() || !qy.size() || !qz.size()) break;
    auto&[mx,ix]=qx.top();
    auto&[my,iy]=qy.top();
    auto&[mz,iz]=qz.top();
    if(y[ix]==my || z[ix]==mz) f[ix]=true;
    else if(z[iy]==mz || x[iy]==mx) f[iy]=true;
    else if(x[iz]==mx || y[iz]==my) f[iz]=true;
    else{
      cout<<mx+my+mz<<'\n';
      return 0;
    }
  }
  cout<<"-1\n";
  return 0;
}
