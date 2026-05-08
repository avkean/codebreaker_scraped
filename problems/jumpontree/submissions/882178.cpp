#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define fi first
#define se second
#define pb push_back
#define sz(a) (int) a.size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i=(int)(a); i<(int)(b); i++)
#define rrep(i, a, b) for(int i=(int)(a); i>=(int)(b); i--)
#define vl vector<int>
#define vpll vector<pair<int, int>>
#define vvl vector<vector<int>>
#define pll pair<int, int>

void No(){ cout << "No"; }
void Yes(){ cout << "Yes"; }
void Br(){ cout << '\n'; }
int n, d, q, t;
vl dist;
vpll ti;
vvl adj, up;

void go(int x, int p){
  ti[x].fi=t;
  t++;
  for(auto& u : adj[x]){
    if(u==p) continue;
    up[u][0]=x;
    rep(i, 1, d){
      if(up[u][i-1]==0) break;
      up[u][i]=up[up[u][i-1]][i-1];
    }
    go(u, x);
  }
  ti[x].se=t;
  t++;
}

void god(int x, int p=-1){
  for(auto& u : adj[x]){
    if(u==p) continue;
    dist[u]=dist[x]+1;
    god(u, x);
  }
}

bool awinb(int a, int b){
  if(ti[a].fi<=ti[b].fi && ti[b].se<=ti[a].se) return 1;
  return 0;
}

int lca(int a, int b){
  if(awinb(a, b)) return a;
  if(awinb(b, a)) return b;
  rrep(i, d-1, 0){
    if(!awinb(up[a][i], b)) a=up[a][i];
  }
  return up[a][0];
}

int findd(int x, int dd){
  rep(i, 0, d){
    if(dd&(1<<i)) x=up[x][i];
  }
  return x;
}

void _f(){
  
  cin >> n >> q;
  t=0;
  ti.resize(n);
  adj.assign(n, vl(0));
  d=ceil(log2(n));
  up.assign(n, vl(d, 0));
  dist.assign(n, 0);
  rep(i, 0, n-1){
    int a, b; cin >> a >> b;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  go(0, -1);
  god(0);
  rep(i, 0, q){
    int a, b, x; cin >> a >> b >> x;
    int c=lca(a, b);
    if(x>(dist[a]+dist[b]-(dist[c]*2))){
      cout << -1 << '\n';
      continue;
    }
    if(x<=(dist[a]-dist[c])) cout << findd(a, x) << '\n';
    else cout << findd(b, (dist[b]-dist[c])-(x-(dist[a]-dist[c]))) << '\n';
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
    // if (i != tc) cout << endl;
  }
}