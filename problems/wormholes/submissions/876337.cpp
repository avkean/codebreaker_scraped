#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
#define int long long
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 1023456789

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, e;
    cin >> n >> e;

    int a, b;
    vi prev[n];
    for (int i = 0; i < e; i++) {
        cin >> a >> b;
        prev[b].push_back(a);
    }
    for (int i = 1; i < n; i++) {
        prev[i].push_back(i-1);
    }

    int dp[n];
    fill(dp,dp+n,LLONG_MAX);
    dp[0] = 0;

    for (int i = 1; i < n; i++) {
        for (int j: prev[i]) {
            dp[i] = min(dp[i], dp[j] + 1);
        }
    }
    cout << dp[n-1];
}
