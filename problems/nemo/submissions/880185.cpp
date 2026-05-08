#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct ufds{
  vector <ll> par, sz;
  ufds(ll n){
    par.resize(n);
    sz.resize(n);
    for (ll i = 0; i < n; ++i){
      par[i] = i;
      sz[i] = 1;
    }
  }
  ll find(ll x){
    if (par[x] == x) return x;
    return par[x] = find(par[x]);
  }
  void merge(ll a, ll b){
    a = find(a); b = find(b);
    if (a == b) return;
    if (sz[a] < sz[b]) swap(a, b);
    par[b] = a;
    sz[a] += sz[b];
  }
  bool same(ll x, ll y){
    x = find(x); y = find(y);
    return x == y;
  }
};

int main(){
  ll n, e;
  cin >> n >> e;
  
  vector < pair < pair <ll, ll>, pair <ll, ll> > > edges;
  pair <ll, ll> window = {LLONG_MIN, LLONG_MAX};
  for (ll i = 0; i < e; ++i){
    ll a, b, o, c;
    cin >> a >> b >> o >> c;
    edges.push_back({{a, b}, {o, c}});
    window.second = min(window.second, c);
  }
  
  ll tc;
  cin >> tc;
  vector < pair < pair <ll, ll> , pair <ll, ll> > > q;
  for (ll i = 0; i < tc; ++i){
    ll x, y, t;
    cin >> x >> y >> t;
    q.push_back({{t, i}, {x, y}}); //{{time. idx}, {x, y}}
  }
  sort(q.begin(), q.end(), [](auto& a, auto& b){
    return a.first.first < b.first.first;
  });
  sort(edges.begin(), edges.end(), [](auto& a, auto& b){
    return a.second.first < b.second.first;
  });
  
  ufds dsu1(n);
  bool ans[tc];
  ll ptr = 0;
  for (ll i = 0; i < tc; ++i){
    ll currentTime = q[i].first.first;
    if (currentTime > window.second) break;
    //activate all edges that o <= currentTime
    while (ptr < e && edges[ptr].second.first <= currentTime){
      ll curX = edges[ptr].first.first;
      ll curY = edges[ptr].first.second;
      dsu1.merge(curX, curY);
      ptr++;
    }
    ans[q[i].first.second] = dsu1.same(q[i].second.first, q[i].second.second);
  }
  //answer queries from the back
  ufds dsu2(n);
  sort(edges.begin(), edges.end(), [](auto& a, auto& b){
    return a.second.second > b.second.second;
  });
  ptr = 0;
  for (ll i = tc-1; i >= 0; --i){
    ll curTime = q[i].first.first;
    if (curTime <= window.second) break;
    //now activate all edges that satisfy c >= curTime
    while (ptr < e && edges[ptr].second.second >= curTime){
      ll curX = edges[ptr].first.first;
      ll curY = edges[ptr].first.second;
      dsu2.merge(curX, curY);
      ptr++;
    }
    ans[q[i].first.second] = dsu2.same(q[i].second.first, q[i].second.second);
  }
  for (ll i = 0; i < tc; ++i){
    cout << (ans[i] == 1 ? "Y" : "N") << "\n";
  }
}