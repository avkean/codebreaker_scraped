#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 998244353
int main(){
  ll n;
  cin >> n;
  
  ll a[n+1];
  for (ll i = 1; i <= n; ++i) cin >> a[i];
  
  //fix subset size k
  //dp[i][r] = no of ways to choose i items with remainder of r modulo k
  ll ans = 0;
  for (ll k = 1; k <= n; ++k){
    ll dp[n+1][k]; memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;
    for (ll i = 1; i <= n; ++i){
      for (ll j = k; j >= 0; --j){
        for (ll r = 0; r < k; ++r){
          dp[j+1][(r + a[i])%k] = (dp[j+1][(r + a[i])%k] + dp[j][r])%mod;
        }
      }
    }
    ans = (ans + dp[k][0])%mod;
  }
  cout << ans << "\n";
}