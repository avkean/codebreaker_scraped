#include <bits/stdc++.h>
using namespace std;
long long dp[200005][2];
int a[200005];
int main() {
	// your code goes here
    int n;
    cin>>n;
    for(int i = 1; i <= n; i++) cin>>a[i];
    dp[0][0] = 0;
    dp[0][1] = 0;
    a[0] = 0;
    for(int i = 1; i <= n; i++)
    {
        dp[i][0] = max(dp[i-1][0], dp[i-1][1]);
        dp[i][1] = dp[i-1][0] + a[i];
    }
    cout<<max(dp[n][0],dp[n][1]);
}
