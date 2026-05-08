#include <bits/stdc++.h>
using namespace std;


int n, k; 
int dp[1050000];
int arr[21][21];
int recur(int bm){
	if (dp[bm] != -1) return dp[bm];
	
	int totalSet = 0;
	for (int i = 0; i < n; i++) if ( (bm & (1<<i)) != 0 ) totalSet++;
	
	if (totalSet <= k) return dp[bm] = 0;
	
	int ans = LLONG_MAX/20;
	for (int i = 0; i < n; i++){ if ( (bm & (1<<i)) != 0 ){
		int minArr = LLONG_MAX/20;
		for (int j = 0; j < n; j++){ if ( (bm & (1<<j)) != 0 ){
			if (i == j) continue;
			
			minArr = min(minArr, arr[i][j]);
		}}
		
		int newbm = bm;
		newbm ^= (1<<i);
		ans = min(ans, recur(newbm) + minArr);
	}}
	
	return dp[bm] = ans;
}

main(){ios::sync_with_stdio(0); cin.tie(0);
	cin >> n >> k;
	
	int init = (1<<n)-1;
	for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) cin >> arr[i][j];
	
	memset(dp, -1, sizeof(dp));
	
	cout << recur(init);
}
