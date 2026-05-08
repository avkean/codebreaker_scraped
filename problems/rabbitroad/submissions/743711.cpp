#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define pii pair<int,int>
#define tup pair<int, pii>
#define fi first
#define se second
#define pb push_back
const int N = 300005;
int n,m,a,b,c;
vector<tup> edges;
vector<int> par(N);

int fpar(int u) {
  if(par[u]==u) return u;
  par[u] = fpar(par[u]);
  return par[u];
}
int process(int mid) {
  vector<tup> ed;
  for(tup t : edges) {
    if(t.se.se >= mid) ed.pb(t);
  }
  sort(ed.begin(), ed.end(), [](const tup &u,const tup&v) {
    return u.se.se < v.se.se;
  });

  int res = 0;
  rep(i,1,n) par[i] = i;
  for(tup t : ed) {
    a = fpar(t.fi);
    b = fpar(t.se.fi);
    if(a==b) continue;
    if(a>b) swap(a,b);
    par[b] = a;
    res += t.se.se;
  }
  int x = par[1];
  rep(i,2,n) if(fpar(i)!=x) res = -1;
  return res;
}

signed main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cin >> n >> m;
  rep(i,1,m) {
    cin >> a >> b >> c;
    edges.pb({a,{b,c}});
  }
  
  int l=1, r=1e9, ans;
  while(l<=r) {
    int mid = (r+l)>>1;
    int res = process(mid);
    if(res==-1) r=mid-1;
    else {
      l=mid+1;
      ans = res;
    }
  }
  cout << ans;
  return 0;
}