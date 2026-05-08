#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n, t;
    cin >> n >> t;
    
    ll l[n+1];
    for (ll i = 1; i <= n; ++i) cin >> l[i];
    
    ll dp[n+1]; //dp[i]: min time to reach problem i
    dp[0] = 0;
    
    ll rm = 0;
    
    for (ll i = 1; i <= n; ++i){
      dp[i] = l[i] + min(dp[i-1], (i >= 2 ? dp[i-2] : LLONG_MAX));
      if (dp[i] <= t) rm = i;
    }
    
    cout << rm << "\n";
}