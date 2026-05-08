#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> v[2];
int p[2],n,e;
bool ans=1;
signed main(){
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  cin>>n>>p[1]>>p[0];
  for(int i=0;i<n;++i){
    cin>>e;
    v[i&1].emplace_back(e);
  }
  for(int k=0;k<2;++k){
    bool res=0;
    int l=v[k].size();

    int s=((l+1)>>1);
    unordered_map<int,bool> mp;
    for(int msk=0;msk<(1<<s);++msk){
      int sum=0;
      for(int i=0;i<s;++i)
        sum+=(msk>>i&1?v[k][i]:-v[k][i]);
      mp[sum]=1;
    }

    s=l-s;
    if(s) for(int msk=0;msk<(1<<s);++msk){
      int sum=0;
      for(int i=0;i<s;++i)
        sum+=(msk>>i&1?v[k][((l+1)>>1)+i]:-v[k][((l+1)>>1)+i]);
      if(mp[p[k]-sum]) res=1;
    }else res=mp[p[k]];
    ans=ans&&res;
  }
  cout<<(ans?"Yes\n":"No\n");
  return 0;
}

