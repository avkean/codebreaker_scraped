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

void _f(){
  int n; cin >> n;
  vvl adj(n, vl(0));
  map<int, int> mp;
  rep(i, 0, n-1){
    int a, b; cin >> a >> b; a--; b--;
    mp[a]++;
    mp[b]++;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  int a=0, x, y;
  for(auto& u : mp){
    if(u.se==1){
      a=u.fi;
      break;
    }
  }
  y=mp[adj[a][0]]-1; x=y;
  a=adj[a][0];
  for(auto& u : adj[a]){
    if(mp[u]==1) continue;
    x=mp[u];
    break;
  }
  cout << x << ' ' << y;
}

int main(){
  int tc = 1;
  // cin >> tc;
  for (int i = 1; i <= tc; i++) {
    // cout << '#' << i << endl;
    _f();
    if (i != tc)
      cout << endl;
  }
}