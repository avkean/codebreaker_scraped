#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fir first
#define sec second
#define INF 1e16+5
signed main(void) {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,a,b,c;
    cin>>n;
    vector<vector<pair<int,int>>> adj(n+1);
    for (int i=1;i<n;i++){
		cin>>a>>b>>c;
		adj[a].push_back({b,c});
		adj[b].push_back({a,c});
	}
	int subt[n+1];
	function<int(int,int)> dfs=[&](int idx, int parent){
		int count=1;
		for (auto&num:adj[idx]){
			if (num.first==parent) continue;
			count+=dfs(num.fir,idx);
		}
		subt[idx]=count;
		return count;
	};
	dfs(1,-1);
	vector<vector<int>> dp (n+1,vector<int>(n+1, INF)); //idx, number of nodes selected in subtree
	function<void(int,int,int)> tdp=[&](int idx, int parent, int dist){
		dp[idx][0]=0;
		dp[idx][1]=dist;
		for (auto&num:adj[idx]){
			if (num.fir==parent) continue;
			tdp(num.fir,idx,2*num.sec);
		}
		int t=1;
		for (auto [num, wei]:adj[idx]){
			if (num==parent) continue;
			for (int i=t;i>=1;i--){
				for (int j=1;j<=subt[num];j++){
					dp[idx][i+j]=min(dp[idx][i+j],dp[idx][i]+dp[num][j]);
					//~ cout << "DEBUG: "<<i << ' ' <<j << ' ' << dp[idx][i] << ' ' << dp[num][j] << ' ';
				}
			}
			t+=subt[num];
		}
	};
	tdp(1,-1,0);
	//~ for (auto&num:dp){
		//~ for (auto&numm:num){
			//~ cout<<numm<<' ';
		//~ }
		//~ cout<<endl;
	//~ }
	for (int i=2;i<=n;i++){
		cout << dp[1][i] << endl;
	}
}
