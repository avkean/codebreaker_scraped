#include <bits/stdc++.h>
using namespace std;
#define ll long long

vector <ll> par;
vector <ll> sz;

unordered_set <ll> roots;
ll maximumSize = 0;

ll find(ll x){
  if (par[x] == x) return x;
  return par[x] = find(par[x]);
}

void merge(ll a, ll b){
  a = find(a); b = find(b);
  if (a == b) return;
  if (sz[a] < sz[b]) swap(a, b);
  roots.erase(par[b]);
  par[b] = par[a];
  sz[a] += sz[b];
  maximumSize = max(maximumSize, sz[a]);
  return;
}

int main(){
  ll n, m;
  cin >> n >> m;
  par.resize(n+1);
  sz.resize(n+1);
  for (ll i = 1; i <= n; ++i){
    par[i] = i;
    sz[i] = 1;
    roots.insert(i);
  }
  for (ll i = 0; i < m; ++i){
    ll a, b;
    cin >> a >> b;
    merge(a, b);
    cout << roots.size() << " " << maximumSize << "\n";
  }
}