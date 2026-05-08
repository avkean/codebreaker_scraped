#include <bits/stdc++.h>
using namespace std;
#define ll long long
vector <ll> par;
vector <ll> sz; 
ll ans = 0; //sum of sz(sz-1)/2 for each component

ll find(ll v){
  if (par[v] == v) return v;
  return par[v] = find(par[v]);
}

void merge(ll a, ll b){
  a = find(a); b = find(b);
  if (a == b) return;
  if (sz[a] < sz[b]) swap(a, b);
  //cout << "Merging nodes " << a << " and " << b << "\n";
  ans -= sz[a]*(sz[a]-1)/2;
  //cout << a << " contributed " << sz[a]*(sz[a]-1)/2 << "\n";
  ans -= sz[b]*(sz[b]-1)/2;
  //cout << b << " contributed " << sz[b]*(sz[b]-1)/2 << "\n";
  par[b] = a;
  sz[a] += sz[b];
  ans += sz[a]*(sz[a]-1)/2;
  //cout << "New total of " << sz[a]*(sz[a]-1)/2 << "\n";
}

int main(){
    ll n, m;
    cin >> n >> m;
    par.resize(n+1);
    sz.resize(n+1);
    for (ll i = 1; i <= n; ++i){
      par[i] = i;
      sz[i] = 1;
    }
    vector < pair <ll, pair <ll, ll> > > weights;
    for (ll i = 0; i < n-1; ++i){
      ll u, v, t;
      cin >> u >> v >> t;
      weights.push_back({t, {u, v}});
    }
    
    vector < pair <ll, ll> > queries;
    for (ll i = 0; i < m; ++i){
      ll a;
      cin >> a;
      queries.push_back({a, i});
    }
    
    sort(weights.begin(), weights.end());
    sort(queries.begin(), queries.end());
    
    vector <ll> res(m, 0);
    ll idx = 0;
    for (ll i = 0; i < m; ++i){
      ll curNum = queries[i].first;
      while (idx <= n-2 && weights[idx].first <= curNum){
        ll u = weights[idx].second.first, v = weights[idx].second.second;
        merge(u, v);
        idx++;
      }
      res[queries[i].second] = ans;
    }
    
    for (ll i : res) cout << i << " ";
    cout << "\n";
}