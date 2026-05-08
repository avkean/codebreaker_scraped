#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 676767676;

int32_t main()
{
    cin.tie(0);ios::sync_with_stdio(0);
    int n;cin>>n;
    vector<int> h(n);
    for(int i = 0; i < n; i++) cin>>h[i];
    vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(n, vector<int>(n, 0)));
    vector<int> ans(n + 1, 0);
    ans[1] = n;
    for(int i = 0; i < n; i++)
    {
        for(int j = i + 1; j < n; j++)
        {
            dp[2][i][j] = 1;
            ans[2] = (ans[2] + 1) % mod;
        }
    }
    for(int len = 2; len < n; len++)
    {
        for(int i = 0; i < n; i++)
        {
            for(int j = i + 1; j < n; j++)
            {
                if (dp[len][i][j] == 0) continue;
                for(int k = j + 1; k < n; k++)
                {
                    if (h[k] - h[j] == h[j] - h[i])
                    {
                        dp[len + 1][j][k] = (dp[len + 1][j][k] + dp[len][i][j]) % mod;
                        ans[len + 1] = (ans[len + 1] + dp[len][i][j]) % mod;
                    }
                }
            }
        }
    }
    for(int len = 1; len <= n; len++) cout << ans[len] << (len == n ? "" : " ");
    return 0;
}