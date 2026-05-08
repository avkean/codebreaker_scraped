#include <bits/stdc++.h>
using namespace std;
#define int long long
int32_t main() {
    int n, k; cin >> n >> k;
    int a[n];
    for (int i = 0; i < n; i++) cin >> a[i];
    int dp[n+1][k+1][3];
    for (int i = 0; i <= k; i++) {
        dp[0][i][0] = -1e11;
        dp[0][i][1] = -1e11;
        dp[0][i][2] = -1e11;
    }
    dp[0][0][0] = 0;
    for (int i = 1; i <= n; i++) {
        dp[i][0][0] = 0;
        for (int j = 1; j <= k; j++) dp[i][j][0] = max(max(dp[i-1][j][0],dp[i-1][j-1][0]), max(dp[i-1][j-1][1]-a[i-1],dp[i-1][j-1][2]+a[i-1]));
        for (int j = 0; j <= k; j++) {
            dp[i][j][1] = max(dp[i-1][j][1], dp[i-1][j][0] + a[i-1]);
            dp[i][j][2] = max(dp[i-1][j][2], dp[i-1][j][0] - a[i-1]);
        }
    }
    cout << dp[n][k][0];
}