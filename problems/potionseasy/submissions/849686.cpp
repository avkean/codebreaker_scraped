#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2005;
int a[N], dp[N][N];

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int n; cin>>n;
	for(int i=1; i<=n; i++) cin>>a[i];
	for(int i=1; i<=n; i++){
		for(int j=1; j<=i; j++){
			if(j == i){
				if(dp[i-1][j-1] == -1 or dp[i-1][j-1] + a[i] < 0) dp[i][j] = -1;
				else dp[i][j] = dp[i-1][j-1] + a[i];
				continue;
			}
			int c1,c2;
			if(dp[i-1][j-1] == -1 or dp[i-1][j-1] + a[i] < 0) c1 = -1;
			else c1 = dp[i-1][j-1] + a[i];
			if(dp[i-1][j] == -1) c2 = -1;
			else c2 = dp[i-1][j];
			dp[i][j] = max(c1,c2);
		}
	}
	
	int ans = 0;
	for(int i=0; i<=n; i++){
		if(dp[n][i] >= 0) ans = i;
	}
	cout<<ans;
	
	return 0;
}