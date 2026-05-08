#include <bits/stdc++.h>
using namespace std;
#define ll long long
void solve(){
  ll n, x;
  cin >> n >> x;
  
  ll a[n];
  for (ll i = 0; i < n; ++i) cin >> a[i];
  
  ll minTimes[3601]; memset(minTimes, -1, sizeof(minTimes));
  minTimes[0] = 0;
  queue <ll> q;
  q.push(0);
  
  while (!q.empty()){
    ll cur = q.front();
    q.pop();
    for (ll i = 0; i < n; ++i){
      ll newVal = cur + a[i];
      newVal = max(0LL, newVal);
      newVal = min(3600LL, newVal);
      if (minTimes[newVal] == -1 || minTimes[newVal] > minTimes[cur]+1){
        minTimes[newVal] = minTimes[cur]+1;
        q.push(newVal);
      }
    }
  }
  
  //find min time above x that is not -1
  for (ll val = x; val <= 3600; ++val){
    if (minTimes[val] != -1){
      cout << minTimes[val] << " " << val - x << "\n";
      return;
    }
  }
}
int main(){
  ll t;
  cin >> t;
  
  while (t-->0) solve();
}