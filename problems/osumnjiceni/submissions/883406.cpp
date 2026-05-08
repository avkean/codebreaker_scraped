#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
#define ll long long
#define pll pair<long long, long long>

int main() 
{
  ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
  ll LOG = 19;
  ll n; cin >> n;
  vector<pll> event(n);
  vector<vector<ll>> up(n, vector<ll>(LOG, -1));
  for (ll i = 0; i < n; i++){cin >> event[i].first >> event[i].second;}
  multiset<pll> pq;
  // Finding the furthest R for each L;
  ll ptr = n-1;
  for (ll i = n-1; i >= 0; i--){
    
    while (!pq.empty() and pq.find(event[i]) != pq.end()){
      pq.erase(event[ptr]);
      ptr--;
    }
    pq.insert(event[i]);
    auto it = pq.find(event[i]);
    while (it != pq.begin() && (!(prev(it)->second < it->first)) ){
      pq.erase(event[ptr]);
      ptr--;
    }
    while (next(it) != pq.end() && (!(it->second < next(it)->first))){
        pq.erase(event[ptr]);
        ptr--;
    }
    up[i][0] = (ptr == n-1 ? -1 : ptr+1); 
  } 
  for (ll k = 1; k < LOG; k++){
    for (ll i = 0; i < n; i++){
      if (up[i][k-1] != -1) up[i][k] = up[ up[i][k-1] ][k-1];
      
    }
  }
  ll q; cin >> q;
  while (q--){
    ll l, r; cin >> l >> r;
    l--; r--;
    ll ans = 0, curr = l;
    for (ll k = LOG - 1; k >= 0; k--){
      if (up[curr][k] != -1 && up[curr][k] <= r){
        // Change to new node to check ==> if jump >= current 2^k
        // Then invalid as previously check 2^(k+1) as larger than r+1
        // Thus only consider new node for lower value of k
        curr = up[curr][k];
        ans += (1LL << k);
      }
    }
    cout << ans + 1 << endl;
  }
  
}