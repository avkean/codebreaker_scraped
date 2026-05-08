#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    // Optimize standard I/O operations for performance
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<pair<long long, long long>> monsters(n);
    for (int i = 0; i < n; i++) {
        cin >> monsters[i].first >> monsters[i].second; // {position, health}
    }

    vector<long long> x(k);
    for (int i = 0; i < k; i++) {
        cin >> x[i];
    }

    // Sort mines to process them linearly from left to right
    sort(x.begin(), x.end());

    // C0[j]: Cost of monsters strictly closest to mine j if mine j is OFF
    // C1[j]: Cost of monsters strictly closest to mine j if mine j is ON (starts at 1 for activation)
    vector<long long> C0(k, 0);
    vector<long long> C1(k, 1);
    
    // H[j], D[j]: Health and Distance of the midpoint monster between mine j and j+1 (0 if none)
    vector<long long> H(k - 1, 0);
    vector<long long> D(k - 1, 0);

    // Group each monster to its closest mine(s)
    for (int i = 0; i < n; i++) {
        long long pos = monsters[i].first;
        long long hp = monsters[i].second;

        auto it = lower_bound(x.begin(), x.end(), pos);

        if (it == x.begin()) {
            // Monster is to the left of all mines
            long long dist = x[0] - pos;
            C0[0] += hp;
            C1[0] += min(hp, dist);
        } else if (it == x.end()) {
            // Monster is to the right of all mines
            long long dist = pos - x[k - 1];
            C0[k - 1] += hp;
            C1[k - 1] += min(hp, dist);
        } else {
            // Monster is between mine idxL and idxR
            int idxR = distance(x.begin(), it);
            int idxL = idxR - 1;

            long long distL = pos - x[idxL];
            long long distR = x[idxR] - pos;

            if (distL < distR) { // Strictly closer to left mine
                C0[idxL] += hp;
                C1[idxL] += min(hp, distL);
            } else if (distR < distL) { // Strictly closer to right mine
                C0[idxR] += hp;
                C1[idxR] += min(hp, distR);
            } else { // Exactly in the middle
                H[idxL] = hp;
                D[idxL] = distL; // distL == distR
            }
        }
    }

    // dp[j][state]: Minimum cost up to mine j given its activation state (0=OFF, 1=ON)
    vector<vector<long long>> dp(k, vector<long long>(2, 0));
    dp[0][0] = C0[0];
    dp[0][1] = C1[0];

    // Evaluate dynamic programming states sequentially
    for (int j = 0; j < k - 1; j++) {
        long long hj = H[j];
        long long dj = D[j];

        // Transition to mine j+1 being OFF (0)
        long long cost_0_to_0 = dp[j][0] + hj;               // Both OFF: midpoint monster MUST use health
        long long cost_1_to_0 = dp[j][1] + min(hj, dj);      // Left ON, Right OFF: midpoint uses left mine or health
        dp[j + 1][0] = C0[j + 1] + min(cost_0_to_0, cost_1_to_0);

        // Transition to mine j+1 being ON (1)
        long long cost_0_to_1 = dp[j][0] + min(hj, dj);      // Left OFF, Right ON: midpoint uses right mine or health
        long long cost_1_to_1 = dp[j][1] + min(hj, dj);      // Both ON: midpoint uses either mine or health
        dp[j + 1][1] = C1[j + 1] + min(cost_0_to_1, cost_1_to_1);
    }

    // The answer is the minimum configuration reaching the last mine
    cout << min(dp[k - 1][0], dp[k - 1][1]) << "\n";

    return 0;
}