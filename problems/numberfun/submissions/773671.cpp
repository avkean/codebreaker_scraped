#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    long long N;
    cin >> N;

    vector <long long> v(N);

    for (long long i = 0; i < N; i++) {
        cin >> v[i];
    }

    long long dp[30000001];
    dp[0] = 0;
    dp[1] = 1;
    dp[2] = 2;
    dp[3] = 2;

    for (long long i = 4; i < 30000001; i++) {
        if (i % 2 == 0 && i % 3 == 0) {
            dp[i] = 1 + min({dp[i / 2], dp[i / 3], dp[i - 1]});
        }

        else if (i % 2 == 0) {
            dp[i] = 1 + min({dp[i / 2], dp[i - 1]});
        }

        else if (i % 3 == 0) {
            dp[i] = 1 + min({dp[i / 3], dp[i - 1]});
        }

        else {
            dp[i] = 1 + dp[i - 1];
        }
    }

    for (auto e : v) {
        cout << dp[e] << "\n";
    }

    return 0;
}
