#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll MOD = 1e9 + 7;
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    vector <ll> dp(n + 1, 0);

    for (ll i = 3; i <= n; i++) {
        dp[i]++;
        for (ll j = 3; j <= i - 3; j++) {
            dp[i] += dp[i - j];
            dp[i] %= MOD;
        }
    }
    cout << dp[n] << endl;
    return 0;
}
