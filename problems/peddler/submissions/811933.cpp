#include <bits/stdc++.h>
using namespace std;
#define int long long
#define MAX LLONG_MAX
#define MIN LLONG_MIN
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pb push_back
#define pf push_front
const int mod = 1e9 + 7;
signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin >> n >> m;
    int ans = MIN;
    vector <int> v (n + 1);
    vector <int> dp (n + 1);
    vector <vector <int>> adj (n + 1);
    for (int i = 1; i <= n; i++){
        cin >> v[i];
    }
    for (int i = 0; i < m; i++){
        int x, y;
        cin >> x >> y;
        adj[x].pb(y);
    }
    for (int i = n; i >= 1; i--){
        dp[i] = MIN;
        for (int x : adj[i]){
            dp[i] = max(dp[i], dp[x]);
            dp[i] = max(dp[i], v[x]);
        }
        if (dp[i] != MIN) {
            ans = max(ans, dp[i] - v[i]);
        }
    }
    cout << ans;
}
