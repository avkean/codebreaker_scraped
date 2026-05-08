#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    vector <ll> vec;
    vector <ll> ind(n, -1);
    vector <vector <ll>> dp (2, vector <ll> (n, -1));
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        a--;
        vec.push_back(a);
    }
    ind[vec[0]] = 0;
    dp[0][0] = 0;
    for (ll i = 1; i < n; i++) {
        ll a = vec[i];
        if (ind[a] == -1) {
            ind[a] = i;
            dp[0][i] = max(dp[0][i - 1], dp[1][i - 1]);
        }
        else {
            dp[0][i] = max(dp[0][i - 1], dp[1][i - 1]);
            dp[1][i] = max(dp[0][ind[a]] + (i - ind[a]) + 1, dp[1][ind[a]] + (i - ind[a]));
            ind[a] = i;
        }
    }
    cout << max(dp[0][n - 1], dp[1][n - 1]) << endl;
    return 0;
}
