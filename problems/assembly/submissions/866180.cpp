#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    vector <vector <ll>> vec(2, vector <ll> (n + 1, 0));
    vector <vector <ll>> change (2, vector <ll> (n + 1, 0));
    ll e1, e2;
    cin >> e1 >> e2;
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec[0][i] = a;
    }
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec[1][i] = a;
    }

    for (ll i = 0; i < n - 1; i++) {
        ll a;
        cin >> a;
        change[0][i] = a;
    }
    for (ll i = 0; i < n - 1; i++) {
        ll a;
        cin >> a;
        change[1][i] = a;
    }
    ll x1, x2;
    cin >> x1 >> x2;
    /*
    for (auto i : vec) {
        for (auto j : i) {
            cout << j << " ";
        }
        cout << endl;
    }
    cout << endl;
    for (auto i : change) {
        for (auto j : i) {
            cout << j << " ";
        }
        cout << endl;
    }
    cout << endl;
    */
    vector <vector <ll>> dp (2, vector <ll> (n + 1, 0));
    dp[0][0] = e1 + vec[0][0];
    dp[1][0] = e2 + vec[1][0];
    for (ll i = 1; i < n; i++) {
        dp[0][i] = min(dp[0][i - 1], dp[1][i - 1] + change[1][i - 1]) + vec[0][i];
        dp[1][i] = min(dp[1][i - 1], dp[0][i - 1] + change[0][i - 1]) + vec[1][i];
    }
    /*
    for (auto i : dp) {
        for (auto j : i) {
            cout << j << " ";
        }
        cout << endl;
    }
    cout << endl;
    */
    cout << min(dp[0][n - 1] + x1, dp[1][n - 1] + x2) << endl;
    return 0;
}
