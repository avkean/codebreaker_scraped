#include<bits/stdc++.h>
using namespace std;

int n,k;
vector<int> A;
vector<int> first_occ, first_occ_suffmin;

constexpr int MAXK = 500+10, INF = 1e9;
int dp[MAXK][MAXK];

void init() {
    for (int i = 0; i < MAXK; i++) for (int j = 0; j < MAXK; j++) dp[i][j]=-1;

    // now init first occurrences
    first_occ.resize(MAXK, -1);
    for (int i = 0; i < n; i++) {
        if (first_occ[A[i]] == -1) {
            first_occ[A[i]] = i;
        }
    }

    first_occ_suffmin.resize(MAXK, -1);
    int curSuffMin = INF;
    for (int i = MAXK-1; i >= 0; i--) {
        if (first_occ[i] != -1) {
            curSuffMin = min(curSuffMin, first_occ[i]);
        }
        first_occ_suffmin[i] = curSuffMin;
    }
}

int first_ge(int x) {
    int res = first_occ_suffmin[x];
    if (res >= INF) return -1;
    else return res;
}

int main() {
    cin>>n>>k;
    A.resize(n);for(int i = 0; i < n; i++)cin>>A[i];
    
    init();

    for (int M = 0; M <= k; M++) {
        // from our transition newM is in range M+1..rem, so if rem <= M then there is no newM anyway.
        for (int rem = M+1; rem <= k - M; rem++) {
            // base case: M=0 and rem = k, value = 0
            if (M == 0 && rem == k) dp[M][rem] = 0;

            if (dp[M][rem] == -1) continue; // unreachable

            for (int newM = M+1; newM <= rem; newM++) {
                // check if valid
                int j = first_ge(newM);
                if (j == -1) continue;

                int reward = (n - j) * (newM - M);
                int newRem = rem - newM;
                dp[newM][newRem] = max(dp[newM][newRem], dp[M][rem] + reward);
            }
        }
    }

    // the answer can be from any state
    int ans = 0;
    for (int M = 0; M <= k; M++) {
        for (int rem = 0; rem <= k - M; rem++) {
            ans = max(ans, dp[M][rem]);
        }
    }
    cout<<ans<<endl;
}
