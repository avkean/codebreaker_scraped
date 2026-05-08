#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int N,V;
	cin >> N >> V;
	
	int coins[N];
	for(int i=0;i<N;i++)
		cin >> coins[i];
	
	vector<int> dp(V+1,1e10);
	dp[0] = 0;
	for(int i=0;i<N;i++){
		for(int j=coins[i];j<=V;j++){
			dp[j] = min(dp[j],dp[j - coins[i]] + 1);
		}
	}
	if(dp[V] == 1e10)
		cout << -1;
	else
	cout << dp[V];
	
	return 0;
}
