#include <bits/stdc++.h>
#define int long long
using namespace std;

int n,e; 
vector<vector<int>> adj(1000005);
vector<bool> visited(1000005,false);

void dfs(int n){
	visited[n]=true;
	for (int i=0;i<adj[n].size();i++){
		if (!visited[adj[n][i]]){
			dfs(adj[n][i]);
		}
	}
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> e;
	while (e--){
		int x,y; cin >> x >> y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	int ans=0;
	for (int i=0;i<n;i++){
		if (!visited[i]){
			dfs(i);
			ans++;
		}
	}
	cout << ans;
}