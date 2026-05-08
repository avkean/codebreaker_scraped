#include<bits/stdc++.h>
using namespace std;
#define int long long
const int inf = 4e18;

int32_t main()
{
    cin.tie(0);
    ios::sync_with_stdio(0);

    int N, K; cin >> N >> K;
    vector<int> a(N + 1);
    int sumA = 0;
    for (int i = 1; i <= N; i++) 
    {
        cin >> a[i];
        sumA += a[i];
    }
    //:))))
    vector<vector<int>> dp(N + 1, vector<int>(K + 1, inf));
    dp[0][0] = 0;

    for (int j = 0; j <= K; j++) 
    {
        for (int i = 1; i <= N; i++) 
        {
            int mxa = 0;
            
            for (int m = i - 1; m >= 0; m--) 
            {
                mxa = max(mxa, a[m + 1]);
                
                if (j == 0 and m == 0) 
                {
                    dp[i][j] = mxa * i;
                } 
                else if (j > 0 and dp[m][j - 1] != inf) 
                {
                    dp[i][j] = min(dp[i][j], dp[m][j - 1] + mxa * (i - m));
                }
            }
        }
    }

    cout<<dp[N][K] - sumA;

    return 0;
}