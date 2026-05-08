#include <iostream>
using namespace std;

const int maxn = 5e5;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, a[maxn], b[maxn], dp[maxn][2];
    cin >> n;
    for (int i=0; i<n; i++) cin >> a[i];
    for (int i=0; i<n; i++) cin >> b[i];
    if (n == 1) {
        cout << min(a[0], b[0]);
        return 0;
    }
    dp[n-1][0] = a[n-1];
    dp[n-1][1] = b[n-1];
    dp[n-2][0] = a[n-2] + min(dp[n-1][0], dp[n-1][1]);
    dp[n-2][1] = b[n-2] + min(dp[n-1][0], dp[n-1][1]);
    if (n == 2) {
        cout << min(a[0], b[0]) + min(a[1], b[1]);
        return 0;
    }
    for (int i=n-3; i>=0; i--) {
        dp[i][0] = min(dp[i + 2][1] + a[i + 1] + a[i], dp[i + 1][1] + a[i]);
        dp[i][1] = min(dp[i + 2][0] + b[i + 1] + b[i], dp[i + 1][0] + b[i]);
    }
    // for (int i=0; i<n; i++) cout << dp[i][0] << ' '; cout << '\n';
    // for (int i=0; i<n; i++) cout << dp[i][1] << ' '; cout << '\n';
    cout << min(dp[0][0], dp[0][1]);
    return 0;
}
