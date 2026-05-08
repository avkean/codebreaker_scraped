#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n;
    cin >> n;
    
    ll b[n];
    for (ll i = 0; i < n; ++i) cin >> b[i];
    
    sort(b, b+n);
    
    ll dp[n][n]; //dp[i][j]: min cost for ppl from i to j to go on board
    for (ll i = 0; i < n; ++i) dp[i][i] = 0;
    
    for (ll length = 2; length <= n; ++length){
      for (ll i = 0; i < n - length + 1; ++i){
        ll j = i + length - 1;
        ll cand1 = dp[i+1][j] + (b[j] - b[i]);
        ll cand2 = dp[i][j-1] + (b[j] - b[i]);
        dp[i][j] = min(cand1, cand2);
      }
    }
    
    cout << dp[0][n-1] << "\n";
}