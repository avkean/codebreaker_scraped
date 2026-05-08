#include <bits/stdc++.h>
using namespace std;
#define int long long

int dist[50005];
int dist2[50005];

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int n,e; cin >> n >> e;
	for (int i = 0; i < n; i++) {
		dist[i] = LLONG_MAX;
		dist2[i] = LLONG_MAX;
	}
	vector<vector<pair<int,int>>> al(n);
	int a,b,f;
	for (int i = 0; i < e; i++) {
		cin >> a >> b >> f;
		al[a].push_back({b,f});
		al[b].push_back({a,f});
	}
	priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
	pq.push({0,0}); dist[0] = 0;
	while (!pq.empty()) {
		int cd = pq.top().first; int v = pq.top().second;
		pq.pop();
		if (cd > dist[v]) {
			continue;
		}
		for (int i = 0; i < (int)al[v].size(); i++) {
			int vv = al[v][i].first; int cc = al[v][i].second;
			if (dist[vv] > cc + cd) {
				dist[vv] = cc + cd;
				pq.push({dist[vv],vv});
			}
		}
	}
	priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq2;
	pq2.push({0,n-1}); dist2[n-1] = 0;
	while (!pq2.empty()) {
		int cd = pq2.top().first; int v = pq2.top().second;
		pq2.pop();
		if (cd > dist2[v]) {
			continue;
		}
		for (int i = 0; i < (int)al[v].size(); i++) {
			int vv = al[v][i].first; int cc = al[v][i].second;
			if (dist2[vv] > cc + cd) {
				dist2[vv] = cc + cd;
				pq2.push({dist2[vv],vv});
			}
		}
	}
	int k; cin >> k; int x,y;
	for (int i = 0; i < k; i++) {
		cin >> x >> y;
		if (dist[x] == LLONG_MAX || dist[y] == LLONG_MAX) {
			cout << -1 << '\n';
			continue;
		}
		int ans = max(dist[n-1]-dist[x]-dist2[y]-1,dist[n-1]-dist[y]-dist2[x]-1);
		if (ans < 0) {
			cout << -1 << '\n';
		} else {
			cout << ans << '\n';
		}
	}
}