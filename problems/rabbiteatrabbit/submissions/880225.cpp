#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const ll NEG_INF = -4e18;

// Pick at most K from A[lo..hi], no two adjacent (diff >= 2 in index), linear
ll solveLinear(vector<ll>& A, int lo, int hi, int K) {
    if (lo > hi || K == 0) return 0;
    int n = hi - lo + 1;
    vector<vector<ll>> dp(n+1, vector<ll>(K+1, NEG_INF));
    for (int i = 0; i <= n; i++) dp[i][0] = 0;
    for (int i = 1; i <= n; i++) {
        ll val = A[lo + i - 1];
        for (int j = 1; j <= min(i, K); j++) {
            dp[i][j] = dp[i-1][j]; // skip
            int prev = i - 2;
            ll prevBest = (prev >= 0) ? dp[prev][j-1] : (j == 1 ? 0LL : NEG_INF);
            if (prevBest != NEG_INF)
                dp[i][j] = max(dp[i][j], prevBest + val);
        }
    }
    ll ans = 0;
    for (int j = 0; j <= K; j++)
        if (dp[n][j] != NEG_INF) ans = max(ans, dp[n][j]);
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N, K;
    cin >> N >> K;
    vector<ll> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];
    
    // Cap K: can eat at most floor((N+2)/3) rabbits
    K = min(K, (N + 2) / 3);
    
    // Case A: idx 0 not chosen -> linear on idx 1..N-1
    // Wrap gap through idx 0 is always >= 1 since idx 0 is unchosen
    ll ans = solveLinear(A, 1, N-1, K);
    
    // Case B: idx 0 chosen -> idx 1 and idx N-1 are adjacent, excluded
    // Remaining available: idx 2..N-2
    if (K >= 1)
        ans = max(ans, A[0] + solveLinear(A, 2, N-2, K-1));
    
    cout << ans << "\n";
    return 0;
}