#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n,s;
  while(cin>>n>>s){
    int a[n+1]; a[0]=0;
    int ans=3e18;
    for(int i=1,j=0;i<=n;++i){
      cin>>a[i];
      a[i]+=a[i-1];
      while(a[i]-a[j+1]>=s) ++j;
      if(a[i]-a[j]>=s) ans=min(ans,i-j);
    }
    cout<<(ans==3e18?0:ans)<<'\n';
  }
  return 0;
}

