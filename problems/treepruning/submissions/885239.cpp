#include <bits/stdc++.h>
using namespace std;
typedef int ll;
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
  int n, k; cin >> n >> k;
  vl rem(n, -1), deg(n, 0);
  vvl adj(n, vl(0));
  rep(i, 0, n-1){
    int a, b; cin >> a >> b;
    adj[a].pb(b);
    adj[b].pb(a);
    deg[a]++;
    deg[b]++;
  }
  queue<int> q;
  rep(i, 0, n){
    if(deg[i]==1 || deg[i]==0){
      rem[i]=0;
      q.push(i);
    }
  }
  while(!q.empty()){
    int id=q.front(); q.pop();
    for(auto& u : adj[id]){
      if(rem[u]!=-1) continue;
      deg[u]--;
      if(deg[u]==1){
        rem[u]=rem[id]+1;
        q.push(u);
      }
    }
  }
  int ans=n;
  rep(i, 0, n){
    if(rem[i]<k) ans--;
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