#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    vector <ll> vec;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back(a);
    }
    if (n == 1) {
        cout << 0 << endl;
        return 0;
    }
    vector <ll> diff;
    diff.push_back(0);
    for (ll i = 1; i < n; i++) {
        ll a = vec[i] - vec[i - 1];
        diff.push_back(a);
    }
    vector <ll> dp (n, 0);
    dp[1] = abs(diff[1]);
    for (ll i = 2; i < n; i++) {
        dp[i] = max(dp[i - 1], dp[i - 2] + abs(diff[i]));
        if (diff[i] * diff[i - 1] > 0) {
            dp[i] = max(dp[i], dp[i - 1] + abs(diff[i]));
        }
    }
    cout << dp[n - 1] << endl;
    return 0;
}
