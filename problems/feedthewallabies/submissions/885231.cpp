#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define sz(a) (ll) a.size()
#define rep(i, a, b) for(ll i=(ll)(a); i<(ll)(b); i++)
#define rrep(i, a, b) for(ll i=(ll)(a); i>=(ll)(b); i--)
#define vl vector<ll>
#define vpll vector<pair<ll, ll>>
#define vvl vector<vector<ll>>
#define pll pair<ll, ll>

void _f(){ 
  int n, m, k; cin >> n >> m >> k;
  vector<vpll> adj(n, vpll(0));
  vvl dp(n, vl(k, -1));
  rep(i, 0, m){
    int a, b; ll x; cin >> a >> b >> x;
    a--; b--;
    adj[a].pb({b, x});
    adj[b].pb({a, x});
  }
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
  q.push({0LL, 0});
  while(!q.empty()){
    int a=q.top().se; ll x=q.top().fi;
    q.pop();
    if(!(a==0 && x==0) && dp[a][x%k] != x) continue;
    for(auto& u : adj[a]){
      if(dp[u.fi][(x+u.se)%k] == -1 || dp[u.fi][(x+u.se)%k] > x+u.se){
        dp[u.fi][(x+u.se)%k]=x+u.se;
        q.push({dp[u.fi][(x+u.se)%k], u.fi});
      }
    }
  }
  for(auto& u : dp) cout << u[0] << ' ';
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