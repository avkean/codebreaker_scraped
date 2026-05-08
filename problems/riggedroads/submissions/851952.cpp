#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 3e5+5;
const ll maxb = 20;
struct UFDS{
  vector<ll> p,sz;
  UFDS(ll m){
      p.resize(m);
      iota(p.begin(),p.end(),0);
  }
  ll find(ll i){return (p[i] == i ? i : p[i] = find(p[i]));}
  void unify(ll i,ll j){
      i = find(i);
      j = find(j);
      if(i == j) return;
      p[i] = j;
  }
};
UFDS uf(maxn);


ll N,E;
ll edgelist[maxn][2];
ll r[maxn];

vector<pair<ll,ll>> adj[maxn];
ll p[maxn][maxb],edgep[maxn];
ll dep[maxn];
void dfs(ll x){
    for(int i=0;i<19;i++) if(p[x][i]!=-1) p[x][i+1] = p[p[x][i]][i];

    for(auto [child,idx]:adj[x]) if(child!=p[x][0]){
        p[child][0] = x;
        dep[child] = dep[x]+1;
        edgep[child] = idx;
        dfs(child);
    }
}
ll jump(ll x,ll k){
  ll maxW = 0;
  for(int i=19;i>=0;i--){
      if((1ll<<i)&k){
          x = p[x][i];
          if(x==-1) return -1;
      }
  }
  return x;
}
ll lca(ll x,ll y){
  if(dep[x] > dep[y]) swap(x,y);
  y = jump(y,dep[y]-dep[x]);
  if(x==y) return x;
  for(int i=19;i>=0;i--){
      if(p[x][i] != -1 && p[x][i] != p[y][i]){
          x = p[x][i];
          y = p[y][i];
      }
  }
  return p[x][0];
}

ll ans[maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> E;
    for(int i=1;i<=E;i++) cin >> edgelist[i][0] >> edgelist[i][1];
    for(int i=1;i<N;i++) cin >> r[i]; 

    for(int i=1;i<N;i++){
        adj[edgelist[r[i]][0]].push_back({edgelist[r[i]][1],r[i]});
        adj[edgelist[r[i]][1]].push_back({edgelist[r[i]][0],r[i]});
    }
    memset(p,-1,sizeof(p));
    edgep[1] = -1;
    dep[1] = 0;
    dfs(1);

    ll cur = 1;
    for(int i=1;i<=E;i++){
        if(ans[i]) continue;
        ll a = edgelist[i][0],b = edgelist[i][1],_lca = lca(a,b);
        vector<ll> fill;
        while(dep[a = uf.find(a)]>dep[_lca]){
            fill.push_back(edgep[a]);
            uf.unify(a,p[a][0]);
        }
        while(dep[b = uf.find(b)]>dep[_lca]){
            fill.push_back(edgep[b]);
            uf.unify(b,p[b][0]);
        }
        sort(fill.begin(),fill.end());
        for(int i=0;i<fill.size();i++) ans[fill[i]] = cur++;
        if(!ans[i]) ans[i] = cur++;
    }
    for(int i=1;i<=E;i++) cout << ans[i] << ' ';
}