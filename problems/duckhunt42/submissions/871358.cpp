#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll MAXN = 424242;
ll par[MAXN+5];
ll sz[MAXN+5];

ll find(ll v){
  if (par[v] == v) return v;
  return par[v] = find(par[v]);
}

void merge(ll a, ll b){
  a = find(a); b = find(b);
  if (a == b) return;
  if (sz[a] < sz[b]) swap(a, b);
  par[b] = a;
  sz[a] += sz[b];
}

int main(){
    ll n, m;
    cin >> n >> m;
    
    for (ll i = 1; i <= n; ++i){
      par[i] = i;
      sz[i] = 1;
    }
    
    for (ll i = 0; i < m; ++i){
      ll x, y;
      cin >> x >> y;
      merge(x, y);
    }
    
    bool found = false;
    for (ll i = 1; i <= n; ++i){
      if (sz[i] == n){
        found = true;
        break;
      }
    }
    
    cout << (found ? "Yes" : "No") << "\n";
}