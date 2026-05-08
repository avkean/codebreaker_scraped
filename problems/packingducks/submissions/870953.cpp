#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 1000000007
int main(){
  ll n, k;
  cin >> n >> k;
  
  ll a[n+1];
  for (ll i = 1; i <= n; ++i) cin >> a[i];
  
  ll dp[n+1][k+1]; //dp[i][j]: no of ways to choose among first i ducks with sum of j
  memset(dp, 0, sizeof(dp)); dp[0][0] = 1;
  //dp[i][j] = dp[i-1][j - a[i]] + dp[i-1][j]
  for (ll i = 1; i <= n; ++i){
    for (ll j = 0; j <= k; ++j){
      dp[i][j] = ((a[i] <= j ? dp[i-1][j-a[i]] : 0) + dp[i-1][j])%mod;
    }
  }
  
  ll ans = 0;
  for (ll j = 0; j <= k; ++j) ans = (ans + dp[n][j])%mod;
  
  cout << ans << "\n";
}