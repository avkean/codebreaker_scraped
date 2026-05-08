#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
int a[100005];
long long dp[100005];
int main() {
	// your code goes here
    int n,m;
    cin>>n>>m;
    for(int i = 0; i < m; i++) cin>>a[i];
    
    long long ans = 0;
    int j = 0;
    dp[0] = 1;
    dp[1] = 1;
    if(a[j] == 1)
    {
        dp[1] = 0;
        j++;
    }
    for(int i = 2; i <= n; i++)
    {
        dp[i] = (dp[i-1] + dp[i-2]) % MOD;
        if(j < m && i == a[j]) 
        {
            dp[i] = 0;
            j++;
        }
    }
    cout<<dp[n];
}
