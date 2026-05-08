#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;

signed main() {
	int n,m; cin>>n>>m;
	int t[n]; for (int i = 0;i<n;i++) cin>>t[i];
	t[n-1] = 0;
	vector<pii> adj[400000];
	int k = n;
	for (int i = 0;i<m;i++) {
		int s; cin>>s;
		int a[s]; for (int i = 0;i<s;i++) {cin>>a[i];a[i]--;}
		for (int i = 0;i<s-1;i++) {
			int c; cin>>c;
			adj[k].push_back(make_pair(k+1,c));
			adj[k+1].push_back(make_pair(k,c));
			adj[k].push_back(make_pair(a[i],t[a[i]]));
			adj[a[i]].push_back(make_pair(k,0));
			k++;
		}
		adj[k].push_back(make_pair(a[s-1],t[a[s-1]]));
		adj[a[s-1]].push_back(make_pair(k,0));
		k++;
	}
	priority_queue<pii,vector<pii>,greater<pii>> pq; pq.push(make_pair(0,0));
	int dist[400000]; for (int i = 0;i<400000;i++) dist[i] = -1;
	dist[0] = 0;
	while (!pq.empty()) {
		auto [d,v] = pq.top(); pq.pop();
		if (d>dist[v]) continue;
		for (int i = 0;i<(int)adj[v].size();i++) {
			pii x = adj[v][i];
			if (d+x.second<dist[x.first] || dist[x.first]==-1) {
				dist[x.first] = dist[v]+x.second;
				pq.push(make_pair(dist[x.first],x.first));
			}
		}
	}
	if (dist[n-1]==-1) cout<<-1;
	else cout<<dist[n-1];
	return 0;
}
