#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 1000000007
int main(){
    ll n, k;
    cin >> n >> k;
    
    ll dp[n+1][2]; //dp[i][0] = no of ways for first i without choosing i, dp[i][1] = no of ways for choosing i
    dp[0][0] = 1;
    dp[0][1] = 0;
    dp[1][0] = 0;
    dp[1][1] = 1;
    
    //dp[i][0] = dp[i-1][1] + dp[i-1][0]
    //dp[i][1] = dp[i-1][0] + (dp[i-1][1] - no of ways with k-1 consecutive 1s)
    //no of ways: dp[i-k][0]
    //if i-k < 0: out of range, cannot - 0
    
    for (ll i = 2; i <= n; ++i){
      dp[i][0] = (dp[i-1][0]%mod + dp[i-1][1]%mod)%mod;
      dp[i][1] = dp[i-1][0]%mod;
      dp[i][1] = (dp[i][1] + (dp[i-1][1]%mod - (i < k ? 0 : dp[i-k][0]%mod))%mod)%mod;
    }
    while (dp[n][1] < 0) dp[n][1] += mod;
    cout << dp[n][1]%mod << "\n";
}