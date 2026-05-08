#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second

bool csort (pair <ll, ll> a, pair <ll, ll> b) {
    ll prod_a = a.f * b.s;
    ll prod_b = b.f * a.s;
    return prod_a > prod_b;
}

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, k;
    cin >> n >> k;
    vector <pair <ll, ll>> vec(n);
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec[i].f = a;
    }
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec[i].s = a;
    }
    sort(vec.begin(), vec.end(), csort);
    vector <vector <ll>> dp(n, vector <ll> (k + 1, -1));
    dp[0][0] = 0;
    dp[0][vec[0].f] = 0;
    for (ll i = 1; i < n; i++) {
        ll a = vec[i].f, b = vec[i].s;
        for (ll j = 0; j <= k; j++) {
            if (j < a || dp[i - 1][j - a] == -1) {
                dp[i][j] = dp[i - 1][j];
                continue;
            }
            dp[i][j] = max(dp[i - 1][j], dp[i - 1][j - a] + (j - a) * b);
        }
    }
    if (dp[n - 1][k] < 0) {
        cout << 0 << endl;
        return 0;
    }
    cout << dp[n - 1][k] << endl;
    return 0;
}
