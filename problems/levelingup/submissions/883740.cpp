#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n, m;
    cin >> n >> m;
    
    ll e[n+1], t[n+1], s[n+1];
    for (ll i = 1; i <= n; ++i) cin >> e[i] >> t[i] >> s[i];
    
    ll dp[n+1][n+1][m+1];
    for (ll i = 0; i <= n; ++i){
      for (ll j = 0; j <= n; ++j){
        for (ll k = 0; k <= m; ++k){
			if (j == 0) dp[i][j][k] = 0;
			else dp[i][j][k] = -1000000000000000;
		}
      }
    }
    for (ll k = 0; k <= m; ++k) dp[0][0][k] = 0;
    
    for (ll i = 1; i <= n; ++i){
      for (ll j = 1; j <= i; ++j){
        for (ll k = 0; k <= m; ++k){
          dp[i][j][k] = dp[i-1][j][k];
          if (t[i] <= k && s[i] <= j-1){
            dp[i][j][k] = max(
              dp[i][j][k],
              dp[i-1][j-1][k - t[i]] + e[i]
            );
          }
        }
      }
    }
    
    ll ans = 0;
    for (ll j = 0; j <= n; ++j){
      for (ll k = 0; k <= m; ++k) ans = max(ans, dp[n][j][k]);
    }
    
    cout << ans << "\n";
}