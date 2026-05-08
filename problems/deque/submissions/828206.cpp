#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n;
    cin >> n;

    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<vector<ll>> dp(n, vector<ll>(n));

   
    for (int i = 0; i < n; i++) {
        dp[i][i] = a[i];
    }

  
    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            dp[l][r] = max(
                a[l] - dp[l + 1][r],
                a[r] - dp[l][r - 1]
            );
        }
    }

    cout << dp[0][n - 1];
    return 0;
}
