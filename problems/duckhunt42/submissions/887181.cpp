#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	int n,m; cin>>n>>m;
	vector<int> adj[n];
	for (int i = 0;i<m;i++) {
		int a,b; cin>>a>>b; a--;b--;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	queue<int> q; q.push(0);
	int vis[n]; for (int i = 0;i<n;i++) vis[i] = 0;
	while (!q.empty()) {
		int t = q.front();
		q.pop();
		for (int i = 0;i<(int)adj[t].size();i++) {
			int k = adj[t][i];
			if (!vis[k]) {
				vis[k] = 1;
				q.push(k);
			}
		}
	}
	bool ans = true;
	for (int i = 0;i<n;i++) {
		if (!vis[i]) {ans = false;break;}
	}
	if (ans) cout<<"Yes";
	else cout<<"No";
}