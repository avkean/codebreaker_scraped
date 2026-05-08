#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll one_calc (ll total, ll i, ll five, ll ten) {
    return total - i * 8 - ten * 10 - five * 5;
}

ll solve (ll n, ll a, ll b, ll c) {
    ll total = a + b * 5 + c * 10;
    vector <vector <vector <ll>>> dp(n + 1, vector <vector <ll>> (201, vector <ll> (56, 1e9)));
    dp[0][b][c] = 0;
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j <= 200; j++) {
            for (ll k = 0; k <= 55; k++) {
                if (dp[i][j][k] >= 1e9) continue;
                ll five = j;
                ll ten = k;
                ll one = one_calc(total, i, five, ten);
                if (one < 0) continue;
                if (one >= 8) dp[i + 1][j][k] = min(dp[i + 1][j][k], dp[i][j][k] + 8);
                if (one >= 3 && five >= 1) dp[i + 1][j - 1][k] = min(dp[i + 1][j - 1][k], dp[i][j][k] + 4);
                if (one >= 3 && ten >= 1) dp[i + 1][j + 1][k - 1] = min(dp[i + 1][j + 1][k - 1], dp[i][j][k] + 4);
                if (five >= 2) dp[i + 1][j - 2][k] = min(dp[i + 1][j - 2][k], dp[i][j][k] + 2);
                if (ten >= 1) dp[i + 1][j][k - 1] = min(dp[i + 1][j][k - 1], dp[i][j][k] + 1);
            }
        }
    }
    ll res = LLONG_MAX;
    for (auto i : dp[n]) {
        for (auto j : i) {
            res = min(res, j);
        }
    }
    return res;
}
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll t;
    cin >> t;
    while (t--) {
        ll n, a, b, c;
        cin >> n >> a >> b >> c;
        cout << solve(n, a, b, c) << endl;
    }
    return 0;
}
