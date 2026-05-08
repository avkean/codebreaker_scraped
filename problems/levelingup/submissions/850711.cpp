#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pi pair<int,int>

int dp[300][1000][300];
vector<pair<int,pi>> a;
int n,m;

int ans(int i, int k, int Q){
	if(i>n-1 or k<0) return 0;
	if(dp[i][k][Q]!=-1) return dp[i][k][Q];
	if(Q>=a[i].second.second && k>=a[i].second.first)return dp[i][k][Q]=max(ans(i+1,k-a[i].second.first,Q+1)+a[i].first,ans(i+1,k,Q));
	return dp[i][k][Q]=ans(i+1,k,Q);
}

signed main() { 
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cin >> n >> m;
	int X,Y,Z;
	memset(dp,-1,sizeof(dp));
	for(int i=0;i<n;i++) {
		cin >> X >> Y >> Z;
		a.push_back({X,{Y,Z}});
	}
	cout << ans(0,m,0);
}