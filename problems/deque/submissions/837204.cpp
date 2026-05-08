#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n;
    cin >> n;
    
    ll a[n];
    for (ll i = 0; i < n; ++i) cin >> a[i];
    
    ll dp[n][n]; //let dp[i][j] represent value of x(taro)-y(jiro)
    //dp[i][i] = a[i]
    for (ll i = 0; i < n; ++i) dp[i][i] = a[i];
    
    for (ll length = 2; length <= n; ++length){
      //r = l + length - 1 < n
      //l < n - length + 1
      for (ll l = 0; l < n - length + 1; ++l){
        ll r = l + length - 1;
        dp[l][r] = max(a[l] - dp[l+1][r], a[r] - dp[l][r-1]);
      }
    }
    
    cout << dp[0][n-1] << "\n";
}