#include <bits/stdc++.h>
using namespace std;
#define int long long


int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int N,W;
	cin >> N >> W;
	
	int weight[N],value[N];
	for(int i=0;i<N;i++)
		cin >> weight[i] >> value[i];
	
	int dp[N+1][W+1];
	for(int i=0;i<W+1;i++)
		dp[0][i] = 0;
	
	for(int i=1;i<N+1;i++){
		dp[i][0] = 0;
		for(int j=W;j>0;j--){
			
			
			if(weight[i-1] > j){
				dp[i][j] = dp[i-1][j];
			}else if(weight[i-1] <= j){
				dp[i][j] = max(dp[i-1][j],dp[i-1][j-weight[i-1]] + value[i-1]);
			}
		}
	}
	cout << dp[N][W];
	
	return 0;
}

