#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> h(N + 2);

    h[0] = 1000000000LL;   // North Lands
    for (int i = 1; i <= N; i++) {
        cin >> h[i];
    }
    h[N + 1] = 0;          // Squeaky City

    vector<long long> dp(N + 2, LLONG_MAX);
    dp[0] = 0;

    for (int i = 1; i <= N + 1; i++) {
        for (int j = 0; j < i; j++) {
            if (h[j] >= h[i]) {   // not going uphill
                long long cost = dp[j] + 1LL * (i - j) * (i - j);
                dp[i] = min(dp[i], cost);
            }
        }
    }

    cout << dp[N + 1] << "\n";
    return 0;
}