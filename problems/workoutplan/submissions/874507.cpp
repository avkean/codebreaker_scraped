#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, k;
  cin >> n >> k;
  
  ll w[n];
  for (ll i = 0; i < n; ++i) cin >> w[i];
  
  ll v;
  cin >> v;
  
  ll ans = 0;
  
  priority_queue <ll, vector <ll>, greater <ll> > pq;
  
  for (ll i = 0; i < n; ++i){
    ll cur;
    cin >> cur;
    pq.push(cur);
    
    while (!pq.empty() && k < w[i]){
      ll optCost = pq.top();
      pq.pop();
      ans += optCost;
      k += v;
    }
    
    if (k < w[i]){
      cout << -1 << "\n";
      return 0;
    }
  }
  
  cout << ans << "\n";
}