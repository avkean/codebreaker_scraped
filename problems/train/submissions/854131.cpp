#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main() {
    ll n;
    cin >> n;
    
    vector<ll> height(n + 2);
    height[0] = 1e9;
    for (ll i = 1; i <= n; i++) {
        cin >> height[i];
    }
    height[n + 1] = 0;
    
    vector<ll> dp(n + 2, LLONG_MAX);
    dp[0] = 0;
    

    for (ll i = 1; i <= n + 1; i++) {
        for (ll j = 0; j < i; j++) {
            if (height[i] <= height[j]) {
                ll cost = (i - j) * (i - j);
                if (dp[j] != LLONG_MAX) {
                    dp[i] = min(dp[i], dp[j] + cost);
                }
            }
        }
    }
    
    cout << dp[n + 1] << endl;
    
    return 0;
}