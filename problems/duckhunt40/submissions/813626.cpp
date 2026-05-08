#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n,m,c;
    cin >> n >> m >> c;
    vector<vector<pair<int,int>>> adj(n);
    for(int i = 0; i < m; ++i)
    {
        int a, b, w;
        cin >> a >> b >> w;
        --a;--b;
        adj[a].push_back({b,w});
    }
    vector<vector<bool>> dp(c+1, vector<bool>(n));
    dp[0][0] = true;

    for(int i = 0; i < c; ++i)
    {
        for(int j = 0; j < n; ++j)
        {
            if(!dp[i][j]) continue;
            for(auto [b, w] : adj[j])
            {
                if(i+w<=c) dp[i+w][b] = true;
            }
        }
    }
    if(dp[c][n-1]) cout << "Yes";
    else cout << "No";
}
