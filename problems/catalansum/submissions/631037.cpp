#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int t; cin>>t;
  cout<<fixed<<setprecision(12);
  while(t--){
    long double d; cin>>d;
    if(fabsl(d)>0.25L)
      cout<<0.0L<<'\n';
    else if(fabsl(d)<1e-18L)
      cout<<1.0L<<'\n';
    else
      cout<<(1-sqrt(1-4*d))/(2*d)<<'\n';
  }
  return 0;
}

