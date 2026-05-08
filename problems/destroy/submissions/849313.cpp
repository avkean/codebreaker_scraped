#include <bits/stdc++.h>
using namespace std;
#define int long long
#define f first
#define s second

signed main(){
	int n; cin>>n;
	vector<int> v(n+1, 0);
	vector<vector<int>> dp(3, vector<int>(n+1, 0));
	vector<vector<int>> al(n+1);
	for(int i=1;i<=n;i++)cin>>v[i];
	for(int i=0;i<n-1;i++){
		int a,b;cin>>a>>b;
		al[a].push_back(b);
		al[b].push_back(a);
	}
	int ans=0;
	auto dfs=[&](auto && dfs, int x, int p)->void{
		vector<vector<pair<int,int>>> ch(3);
		for(int i=0;i<3;i++)dp[i][x]=max(dp[i][x], v[x]);
		int nc=0;
		for(auto it : al[x]){
			if(it==p)continue;
			nc++;
			dfs(dfs, it, x);
			for(int i=0;i<3;i++)ch[i].push_back({dp[i][it], it});
			dp[0][x]=max(dp[0][x], v[x] + dp[0][it]);
			dp[2][x]=max(dp[2][x], v[x] + dp[1][it]);
			dp[2][x]=max(dp[2][x], v[x] + dp[2][it]);
			dp[1][x]=max(dp[1][x], dp[1][it]);
			dp[1][x]=max(dp[1][x], dp[0][it]);
		}
		dp[1][x]=max(dp[1][x], dp[0][x]);
		for(int i=0;i<3;i++){
			sort(ch[i].begin(),ch[i].end(),greater<pair<int,int>>());
		}
		if(nc > 1) {
			for(int i=0;i<=1;i++){
				for(int j=0;j<=1;j++){
					for(int oa=1;oa<=2;oa++){
						if(ch[0][i].s == ch[oa][j].s) continue;
						ans=max(ans, v[x] + ch[0][i].f + ch[oa][j].f);
					}
					if(ch[0][i].s == ch[1][j].s)continue;
					dp[2][x] = max(dp[2][x], ch[0][i].f + ch[1][j].f + v[x]);
				}
			}
			dp[1][x]=max(dp[1][x], v[x] + ch[0][0].f + ch[0][1].f);
			ans=max(ans, ch[1][0].f + ch[1][1].f);
		}
		if(nc > 2){
			for (int i=0;i<=2;i++){
				for(int j=0;j<=2;j++){
					for(int k=0;k<=2;k++){
						if(ch[1][i].s == ch[0][j].s or ch[0][j].s == ch[0][k].s or
							ch[1][i].s == ch[0][k].s){
							continue;
						}
						ans=max(ans, v[x] + ch[1][i].f + ch[0][j].f + ch[0][k].f);
					}
				}
			}
		}
		for(int i=0;i<3;i++)ans=max(ans, dp[i][x]);
		//printf("x %lld, %lld %lld %lld\n", x, dp[0][x], dp[1][x], dp[2][x]);
	};
	dfs(dfs, 1, 0);
	cout<<ans;
}

