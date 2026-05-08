#include <bits/stdc++.h>
using namespace std;

int dp[102][102];

int main() {
    int n;
    cin >> n;
    
    // dp[i][j] = # ways to partition i into parts each >= j
    for (int j = 0; j <= 101; j++) dp[0][j] = 1;
    
    for (int i = 1; i <= n; i++)
        for (int j = i; j >= 1; j--) { // high to low so dp[i][j+1] is ready
            dp[i][j] = (j + 1 <= n ? dp[i][j+1] : 0);
            dp[i][j] += dp[i-j][j];
        }
    
    cout << dp[n][5] << "\n";
    return 0;
}