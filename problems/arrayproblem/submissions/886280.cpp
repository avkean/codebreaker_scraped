#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n, k;
  cin >> n >> k;
  
  ll a[n];
  ll ans = 0;
  for (ll i = 0; i < n; ++i){
    cin >> a[i];
    ans += a[i];
  }
  
  priority_queue <ll> pq;
  
  ll suffix[n+1];
  suffix[n] = 0;
  for (ll i = n-1; i > 0; --i){
    suffix[i] = suffix[i+1] + a[i];
    pq.push(suffix[i]);
  }
  
  ll cnt = 0;
  while (cnt < k-1){
    ans += pq.top();
    pq.pop();
    cnt++;
  }
  
  cout << ans << "\n";
}