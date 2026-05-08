#include <bits/stdc++.h>
#define maxN 500005
using namespace std;
long long dp[maxN];
int a[maxN];
int main() {
	// your code goes here
    int n;
    cin>>n;
    for(int i = 1; i <= n; i++) cin>>a[i];
    
    dp[0] = 0;
    
    long long ans = 0;
	long long maxsum = 0;
	long long cur = 0;
    for(int i = 1; i <= n; i++)
    {
        dp[i] = max(dp[i-1], maxsum);
        dp[i] += a[i];
        ans = max(ans, dp[i]);
        
        cur += a[i];
		if(cur < 0) cur = 0;
		maxsum = max(cur, maxsum);
    }
    cout<<ans;
}
