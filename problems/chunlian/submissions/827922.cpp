#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n,c,k; cin>>n>>c>>k;
  int p[n]; for(int i=0;i<n;++i){
    cin>>p[i];
  }
  map<int,int> take,cand;
  int res=0;
  auto rem=[&](map<int,int>&mp,const int x){
    if(!--mp[x]) mp.erase(x);
  };
  for(int i=0;i<=k;++i) ++cand[p[i]];
  for(int i=0;i<c;++i){
    int x=cand.rbegin()->first;
    rem(cand,x); ++take[x],res+=x;
  }
  int ans=res;
  for(int i=k+1;i<n;++i){
    int l=p[i-k-1],r=p[i];
    ++cand[r];
    if(cand.find(l)==cand.end()){
      rem(take,l),res-=l;
      int x=cand.rbegin()->first;
      ++take[x],res+=x;
      rem(cand,x);
    }else rem(cand,l);
    while(take.size() && cand.size() && take.begin()->first<cand.rbegin()->first){
      int x=take.begin()->first,y=cand.rbegin()->first;
      rem(take,x),res-=x; ++cand[x];
      rem(cand,y); ++take[y],res+=y;
    }
    ans=max(ans,res);
  }
  cout<<ans<<'\n';
  return 0;
}

