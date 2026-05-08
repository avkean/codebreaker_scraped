#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n,k; cin>>n>>k;
  int a[n]; for(auto&x:a) cin>>x;
  bool f=1;
  for(int i=1;i<n;++i) f&=(a[i]>=a[i-1]);
  cout<<(k>1||f?"YES\n":"NO\n");
  return 0;
}

