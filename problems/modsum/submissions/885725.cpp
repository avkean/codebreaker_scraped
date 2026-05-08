#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
  ll n;
  cin >> n;
  ll dp[5] = {0}; //dp[i]: no of ways to reach sum w remainder of i
  dp[0] = 1;
  for (ll i = 0; i < n; ++i){
    ll a, b;
    cin >> a >> b;
    ll cnt[5] = {0};
    for (ll j = a; j <= b; ++j) cnt[j%5]++;
    
    ll ndp[5] = {0};
    for (ll start = 0; start < 5; ++start){
      for (ll end = 0; end < 5; ++end){
        ndp[(start+end)%5] += dp[start]*cnt[end];
      }
    }
    for (ll i = 0; i < 5; ++i) dp[i] = ndp[i];
  }
  ll ans = dp[0] + 4*dp[1] + 5*dp[2] + 5*dp[3] + 4*dp[4];
  cout << ans << "\n";
}