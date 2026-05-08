#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MOD = 1e9+7;
signed main() {
    int n,m; cin >> n >> m;
    int k; cin >> k;
    pair<int,int> a[k]; for (int i = 0; i < k; i++) {int x,y; cin >> x >> y; a[i]={x-1,y-1};}
    int dp[n][2];
    for (int i = 0; i < n; i++) dp[i][0] = 1;
    int total = n;
    for (int i = 0; i < m-1; i++) {
        for (int j = 0; j < n; j++) dp[j][1] = total;
        total = (total*n)%MOD;
        for (int j = 0; j < k; j++) {
            dp[a[j].second][1] -= dp[a[j].first][0];
            total -= dp[a[j].first][0];
            total = ((total%MOD)+MOD)%MOD;
            dp[a[j].second][1] = ((dp[a[j].second][1]%MOD)+MOD)%MOD;
        }
        for (int j = 0; j < n; j++) dp[j][0] = dp[j][1];
    }
    cout << total;
}