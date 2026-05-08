#include <bits/stdc++.h>
#define endl '\n'
#define int long long
#define fi first
#define se second
#define pb push_back
using namespace std;

const int inf = 1e18;
 
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<int> cows(n), cost(m+5), dp(n, inf);
    for (int i = 0; i < n; i++){
        cin >> cows[i];
    }
    sort(cows.begin(), cows.end());
    for (int i = 1; i <= m; i++){
        cin >> cost[i];
    }
    for (int i = m-1; i >= 1; i--){
        cost[i] = min(cost[i], cost[i+1]);
    }
    dp[0] = cost[1];
    for (int i = 1; i < n; i++){
        // cover the ith cow to the first cow, or only cover the ith cow
        dp[i] = min(cost[cows[i]-cows[0]+1], cost[1] + dp[i-1]);

        // cover the ith cow to the jth cow
        for (int j = i-1; j > 0; j--){
            int dist = cows[i] - cows[j] + 1;
            dp[i] = min(dp[i], dp[j-1] + cost[dist]);
        }
    }
    cout << dp[n-1];
}