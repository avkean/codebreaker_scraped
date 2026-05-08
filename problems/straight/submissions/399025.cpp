#include <bits/stdc++.h>
using namespace std;
int32_t main(){
    ios_base::sync_with_stdio(0); 
    cin.tie(0);
    int n,k;
    cin >> n >> k;
    int arr[n+1];
    for(int i=1; i<=n; i++) cin >> arr[i];
    long long dp[n+1][1<<k];
    for(int i=0; i<=n; i++) for(int j=0; j<(1<<k); j++) dp[i][j]=1e16;
    dp[0][0]=0;
    for(int i=1; i<=n; i++){
		for(int j=0; j<(1<<k); j++){
			if(j&(1<<(arr[i]-1))){
				int cnt=0;
				for(int x=k-1; x>=arr[i]; x--){
					if(j&(1<<x)) cnt++;
				}
				dp[i][j]=min(dp[i][j],dp[i-1][j^(1<<(arr[i]-1))]+cnt);
			}
			int cnt=__builtin_popcount(j);
			dp[i][j]=min({dp[i][j],dp[i-1][j]+cnt,dp[i-1][j]+k-cnt});
		}
	}
	cout << dp[n][(1<<k)-1];
}
