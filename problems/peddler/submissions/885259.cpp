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

void _f(){
  int n, m; cin >> n >> m;
  vl x(n);
  vvl v(2, vl(n, -1));
  vvi adj(n, vi(0));
  rep(i, 0, n){
    cin >> x[i];
  }
  rep(i, 0, m){
    int a, b; cin >> a >> b; a--; b--;
    adj[a].pb(b);
  }
  rep(i, 0, n){
    ll a=x[i];
    if(v[0][i]!=-1) a=min(a, v[0][i]);
    for(auto& u : adj[i]){
      if(v[0][u]!=-1) v[0][u]=min(v[0][u], a);
      else v[0][u]=a;
    }
  }
  ll ans=-1;
  bool take=0;
  rep(i, 0, n){
    if(v[0][i]==-1) continue;
    if(!take){
      ans=x[i]-v[0][i];
      take=1;
    } else ans=max(ans, x[i]-v[0][i]);
  }
  cout << ans;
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