#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll n, k;
vector<ll> parent, sz, ans;

ll find(ll node){
  if (parent[node] != node){
    return parent[node] = find(parent[node]);
  }
  else{return node;}
}

void make(ll a, ll i){
  a = find(a);
  auto b = find(a);
  if (a == b and a!=0){
    ans[i] = parent[a];
    parent[a] = parent[a-1];
    sz[parent[a-1]] += sz[parent[a]];
    return;
  }
  else if (a==b and a==0){
    ans[i] = parent[a];
    parent[a] = parent[n-1];
    sz[parent[n-1]] += sz[parent[a]];
    return;
  }
  
  if (sz[a] < sz[b]){swap(a,b);}
  parent[b] = a;
  sz[a] += sz[b];
  ans[i] = parent[a];
}

int main() 
{
  cin >> n >> k;
  parent.resize(n);
  sz.resize(n,1);
  ans.resize(k);
  for(ll i = 0; i < n; i++){parent[i] = i;}
  for (ll i = 0; i < k; i++){
    ll a; cin >> a;
    make(a-1, i);
  }
  for (auto x: ans) cout<< x+1 << "\n";
  
}