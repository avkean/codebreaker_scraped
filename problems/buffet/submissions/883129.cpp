#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long K;
    cin >> N >> K;

    vector<long long> P1(N), P2(N);

    for (int i = 0; i < N; i++) cin >> P1[i];
    for (int i = 0; i < N; i++) cin >> P2[i];

    long long dp1 = P1[0];
    long long dp2 = P2[0];

    for (int i = 1; i < N; i++) {
        long long new_dp1 = P1[i] + max(dp1, dp2 - K);
        long long new_dp2 = P2[i] + max(dp2, dp1 - K);

        dp1 = new_dp1;
        dp2 = new_dp2;
    }

    cout << max(dp1, dp2) << '\n';

    return 0;
}