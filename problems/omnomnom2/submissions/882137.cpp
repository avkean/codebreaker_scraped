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

int n;
vvl adj;
vl sz, pa;

void find(int x){
  for(auto& u : adj[x]){
    if(u==pa[x]) continue;
    find(u);
    sz[x]+=sz[u];
  }
}

void assignpa(int x, int p=-1){
  for(auto& u : adj[x]){
    if(u==p) continue;
    pa[u]=x;
    assignpa(u, x);
  }
}

void _f(){
  cin >> n; 
  adj.assign(n, vl(0));
  rep(i, 0, n-1){
    int a, b; cin >> a >> b; a--; b--;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  sz.assign(n, 1);
  pa.assign(n, -1);
  assignpa(0);
  find(0);
  ll ans=0;
  rep(i, 1, n){
    ans+=(ll)(((ll)(n-sz[i]))*(ll)(sz[i]));
  }
  cout << ans*2;
}

int main(){
  int tc = 1;
  // cin >> tc;
  for (int i = 1; i <= tc; i++) {
    // cout << '#' << i << endl;
    _f();
    // if (i != tc) cout << endl;
  }
}