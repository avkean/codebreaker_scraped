#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
constexpr int N=(int)1e6+5;
namespace dsu{
  int pa[N],sz[N];
  void init(){
    iota(pa,pa+N,0);
    for(auto&x:sz) x=1;
  }
  int f(int x){ return x==pa[x]?x:pa[x]=f(pa[x]); }
  void m(int a,int b){
    a=f(a),b=f(b);
    if(a==b) return;
    pa[a]=b;
    sz[b]+=sz[a];
  }
};
bitset<N> dp;
int main(){
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n; cin>>n;
  int a[n]; for(auto&x:a) cin>>x,--x;
  int b[n]; for(auto&x:b) cin>>x,--x;
  dsu::init();
  for(int i=0;i<n;++i)
    dsu::m(a[i],b[i]);
  bool vi[n]; memset(vi,0,sizeof vi);
  int l[n],_l=0;
  for(int i=0;i<n;++i){
    int x=dsu::f(i);
    if(vi[x]) continue;
    l[_l++]=dsu::sz[x];
    vi[x]=1;
  }
  sort(l,l+_l);
  dp.set(0);
  for(int i=0;i<_l;){
    int j=i+1;
    while(j<_l&&l[j]==l[i]) ++j;
    int k=1,cnt=j-i;
    while(cnt){
      int take=min(cnt,k);
      dp|=(dp<<(take*l[i]));
      cnt-=take;
      k<<=1;
    }
    i=j;
  }
  string ans; ans.resize(n);
  for(int i=0;i<n;++i) ans[i]=(dp[i+1]?'1':'0');
  cout<<ans<<'\n';
  return 0;
}

