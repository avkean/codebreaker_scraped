#include <bits/stdc++.h>
using namespace std;

#define int long long


// main optimise idea: instead of keeping track of all segments, we realize:
// optimally, we should only start (or extend) a segment if it improves our max streak from k to k+1.
// we just only consider the segments that actually improve our max streak
// so the only states we now consider are the max streak so far, and when our current segment starts.
// with the additional condition that our current segment must be the length of our max streak.

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int N; cin >> N;
    vector<int> C(N + 1), B(N + 1);
    for (int i = 1; i <= N; i++) cin >> C[i];
    for (int i = 1; i <= N; i++) cin >> B[i];

    vector<int> P(N + 1, 0);
    for (int i = 1; i <= N; i++) P[i] = max(P[i - 1], B[i]);

    int K = P[N];
    if (K == 0) {
        cout << 0 << "\n";
        return 0;
    }

    vector<int> D(K + 1, 0);
    int i = 1;
    for (int k = 1; k <= K; k++) {
        while (i <= N && P[i] < k) i++;
        D[k] = i;
    }

    vector<int> pref(N + 1, 0);
    for (int d = 1; d <= N; d++) pref[d] = pref[d - 1] + C[d];
    auto segCost = [&](int l, int r) -> int {
        return pref[r] - pref[l - 1];
    };

    const int INF = (int)4e18;

    // dp[s] = min cost to satisfy deadlines up to k
    vector<int> dpCur(N + 2, INF), dpNext(N + 2, INF);

    for (int s = 1; s <= D[1]; s++) dpCur[s] = C[s];

    for (int k = 1; k < K; k++) {
        fill(dpNext.begin(), dpNext.end(), INF);

        // must have s2 + k <= D[k+1] so s2 <= D[k+1]-k
        int maxStart = D[k + 1]-k;
        assert(maxStart>=1);

        // Start new segment.
        // new segment [s2, s2+k]. and the previous segment is [s, s+k-1], so:
        // s2 >= (s+k-1) + 2  <=>  s <= s2 - k - 1.
        int best = INF;
        int ptr = 1;
        for (int s2 = 1; s2 <= maxStart; s2++) {
            int t = s2 - k - 1;
            while (ptr <= t) {
                best = min(best, dpCur[ptr]);
                ptr++;
            }
            if (best < INF) {
                dpNext[s2] = min(dpNext[s2], best + segCost(s2, s2 + k));
            }
        }

        // extend from prev segment
        // from dpCur[s] (segment [s, s+k-1]) we extend to [s, s+k] by taking element s+k
        for (int s = 1; s <= maxStart; s++) {
            if (dpCur[s] >= INF) continue;
            dpNext[s] = min(dpNext[s], dpCur[s] + C[s + k]);
        }

        swap(dpCur, dpNext);
    }

    // need length K segment [s, s+K-1] ending by D[K]
    int maxStart = D[K] - K + 1;
    int ans = INF;
    for (int s = 1; s <= maxStart; s++) ans = min(ans, dpCur[s]);

    cout << ans << "\n";
}
