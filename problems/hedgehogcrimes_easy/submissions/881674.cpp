/*
    author:     ZH-170
    created_at: 2026-04-26 00:34:27
*/

#include <bits/stdc++.h>
#define pb push_back
#define lint long long int
using namespace std;
    
int main() {

    ios::sync_with_stdio(false); cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    lint mod = 998244353;

    vector<lint> dp(n+1, 0);
    dp[0] = 1;
    dp[1] = 2;
    
    for (int i = 2; i <= n; i ++) {
        dp[i] = dp[i-1];

        lint cur_sum = 0;
        for (int j = 1; j <= k-1; j++) {
            
            if (i - j - 1 < 0) { break; }
            cur_sum += dp[i-j-1];
            cur_sum %= mod;

        }

        dp[i] += cur_sum;
        dp[i] %= mod;

        if (i < k) {dp[i] ++;}

    }

    cout << dp[n] << endl;

    return 0;
}
