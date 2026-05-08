#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define sz(a) (int)a.size()
#define rep(i, a, b) for(int i=(int)(a); i<(int)(b); i++)
#define rrep(i, a, b) for(int i=(int)(a); i>=(int)(b); i--)
#define vi vector<int>
#define vl vector<ll>
#define vpii vector<pair<int, int>>
#define vpll vector<pair<ll, ll>>
#define vvi vector<vector<int>>
#define vvl vector<vector<ll>>
#define pii pair<int, int>
#define pll pair<ll, ll>

// h

int n, e, q, d, tim;
vi pa;
vvi up;
vvl cost;
vpii ti;
vector<vector<pair<int, ll>>> adj;
vector<pair<ll, pii>> ed;

int findpa(int x){
  if(pa[x]==-1) return x;
  return pa[x]=findpa(pa[x]);
}

void go(int x, int p){
  ti[x].fi=tim;
  tim++;
  for(auto& u : adj[x]){
    if(u.fi==p) continue;
    up[u.fi][0]=x;
    cost[u.fi][0]=u.se;
    ll c=u.se;
    rep(i, 1, d+1){
      up[u.fi][i]=up[up[u.fi][i-1]][i-1];
      // c+=cost[up[u.fi][i-1]][i-1];
      c=max(c, cost[up[u.fi][i-1]][i-1]);
      cost[u.fi][i]=c;
    }
    go(u.fi, x);
  }
  ti[x].se=tim;
  tim++;
}

bool awinsb(int a, int b){
  if(ti[a].fi<=ti[b].fi && ti[b].se<=ti[a].se) return 1;
  return 0;
}

ll cst(int a, int p){
  if(a==p) return 0LL;
  ll ret=0;
  rrep(i, d, 0){
    if(!awinsb(up[a][i], p)){
      ret=max(ret, cost[a][i]);
      a=up[a][i];
    }
  }
  return max(ret, cost[a][0]);
}

int lca(int a, int b){
  if(awinsb(a, b)) return a;
  if(awinsb(b, a)) return b;
  int ret=a;
  rrep(i, d, 0){
    if(!awinsb(up[ret][i], b)){
      ret=up[ret][i];
    }
  }
  return up[ret][0];
}

void _f(){
  cin >> n >> e >> q;
  tim=0;
  d=ceil(log2(n))+1;
  pa.assign(n, -1);
  up.assign(n, vi(d+1, 0));
  cost.assign(n, vl(d+1, 0LL));
  ti.resize(n);
  adj.assign(n, vector<pair<int, ll>>(0));
  ed.resize(e);
  for(auto& u : ed){
    cin >> u.se.fi >> u.se.se >> u.fi;
  }
  sort(all(ed));
  rep(i, 0, e){
    int a=ed[i].se.fi, b=ed[i].se.se; 
    ll x=ed[i].fi;
    int aa=findpa(a), bb=findpa(b);
    if(aa==bb) continue;
    pa[aa]=bb;
    adj[a].pb({b, x});
    adj[b].pb({a, x});
  }
  go(0, -1);
  rep(i, 0, q){
    int a, b; cin >> a >> b;
    int c=lca(a, b);
    cout << (max(cst(a, c), cst(b, c))) << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int tc = 1;
  // cin >> tc;
  for (int i = 1; i <= tc; i++) {
    // cout << '#' << i << endl;
    _f();
    if (i != tc)
      cout << '\n';
  }
}