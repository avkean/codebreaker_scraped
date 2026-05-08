#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
	cin.tie(0);
	int n,m; cin >> n >> m;
	vector<vector<int>> adj(n+1);
	for (int i=0;i<m;i++){
		int a,b; cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	vector<int> dist(n+1,-1);
	queue<int> q;
	q.push(1);
	dist[1]=0;
	while (!q.empty()){
		int d=q.front();
		q.pop();
		for (int v:adj[d]){
			if (dist[v]==-1){
				dist[v]=dist[d]+1;
				q.push(v);
			}
		}
	}
	int cnt=0;
	for (int i=2;i<=n;i++){
		if (dist[i]!=-1 and dist[i]<=2) cnt++;
	}
	cout << cnt;
}