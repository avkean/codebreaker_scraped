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

int n, m, q;
vi pa, ans;
vector<pair<int, pii>> adj;
vector<vpii> child;

int findpa(int x){
  if(pa[x]==-1) return x;
  return pa[x]=findpa(pa[x]);
}

void go(int x, int p=-1){
  for(auto& u : child[x]){
    if(u.fi==p) continue;
    if(p==-1) ans[u.fi]=u.se;
    else ans[u.fi]=min(u.se, ans[x]);
    go(u.fi, x);
  }
}

void _f(){
  cin >> n >> m >> q;
  pa.assign(n, -1);
  adj.resize(0);
  child.assign(n, vpii(0));
  ans.resize(n);
  rep(i, 0, m){
    int a, b, c; cin >> a >> b >> c; a--; b--;
    adj.pb({c, {a, b}});
  }
  sort(all(adj), greater<pair<int, pii>>());
  rep(i, 0, m){
    int a=findpa(adj[i].se.fi), b=findpa(adj[i].se.se), c=adj[i].fi;
    if(a!=b){
      pa[a]=b;
      child[adj[i].se.fi].pb({adj[i].se.se, c});
      child[adj[i].se.se].pb({adj[i].se.fi, c});
    }
  }
  go(0);
  rep(i, 0, q){
    int x; cin >> x;
    cout << ans[x-1] << endl;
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