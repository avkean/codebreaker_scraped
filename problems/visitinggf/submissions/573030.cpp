#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>

vector<int>v[101];
int dp[101][20001];

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int s,n,m; cin>>s>>n>>m;
	for(int i=0; i<s; i++){
		for(int j=1; j<=n; j++){
			int a; cin>>a;
			v[j].push_back(a);
		}
	}
	for(int j=1; j<=n; j++) sort(v[j].begin(),v[j].end());
	for(int i=1; i<=n; i++){
		for(int j=0; j<=m; j++){
			dp[i][j] = dp[i-1][j];
			for(int k=0; k<s; k++){
				int gain = (k+1)*i; //happiness gained
				int req = 2*v[i][k]+1; //required commitment
				if(j>=req) dp[i][j] = max(dp[i][j], dp[i-1][j-req]+gain);
			}
		}
	}
	
	int ans=0;
	for(int i=0; i<=m; i++) ans = max(ans,dp[n][i]);
	cout<<ans;
	
	return 0;
}
