#include <bits/stdc++.h>
using namespace std;

#define int long long

#define vec vector

const int INF = LLONG_MAX/10;

int32_t main() {
    int N;cin>>N;
    vec<int> Array(N+1);for(int i=1;i<=N;i++)cin>>Array[i];
    
    vec<int> dp(N+1, INF);dp[0] = 0;
    for (int i = 1; i <= N; i++) {
        if (i + Array[i] <= N) {
            dp[i + Array[i]] = min(dp[i + Array[i]], dp[i-1]);
        }
        dp[i] = min(dp[i], dp[i-1]+1);
    }
    cout << dp[N];
}
