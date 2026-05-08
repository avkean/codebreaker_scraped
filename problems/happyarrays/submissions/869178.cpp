#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 1000000007
int main(){
  ll n, k, x;
  cin >> n >> k >> x;
  
  ll dp[n+1][k+1]; //dp[i][j]: no of arrays with length i of sum j
  memset(dp, 0, sizeof(dp));
  
  dp[0][0] = 1;
  
  //dp[i][j] = dp[i-1][j] + dp[i-1][j-1] + ... + dp[i-1][j-x]
  
  for (ll i = 1; i <= n; ++i){
    ll window = 0;
    for (ll j = 0; j <= k; ++j){
      window = (window + dp[i-1][j]%mod)%mod;
      if (j > x) window = (window - dp[i-1][j-x-1]%mod + mod)%mod;
      dp[i][j] = window;
    }
  }
  
  cout << dp[n][k] << "\n";
}