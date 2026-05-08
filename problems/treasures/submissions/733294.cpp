#include <bits/stdc++.h>
using namespace std;
using i64 = int64_t;
#ifdef LOCAL
#define ifloc if(1)
#else
#define ifloc if(0)
#endif

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n,m;
	cin >> n >> m;
	vector<pair<int,int>> adj[n];
	for (int i=0;i<m;i++){
		int u,v,w;
		cin >> u >> v >> w;
		u--,v--;
		adj[u].push_back({v,w});
		adj[v].push_back({u,w});
	}

	int s;
	cin >> s;
	vector<int> c(s);
	for (auto& x : c){
		cin >> x;
		x--;
	}
	int mid = c.front();
	vector<i64> dist(n, LLONG_MAX);
	dist[mid] = 0ll;
	priority_queue<pair<i64,int>, vector<pair<i64,int>>, greater<pair<i64,int>>> pq;
	pq.emplace(0ll, mid);
	while (pq.size()){
		auto [d, u] = pq.top();
		pq.pop();
		for (const auto& [v, w] : adj[u]){
			i64 next = d + w;
			if (next < dist[v]){
				dist[v] = next;
				pq.emplace(next, v);
			}
		}
	}
	ifloc{
		cout << "DIJKSTRA 1\n";
		cout << "Source: " << mid << '\n';
		for (int i=0;i<n;i++){
			cout << i+1 << ": " << dist[i] << '\n';
		}
	}
	int pa = -1;
	i64 best = -LLONG_MAX;
	for (const auto& x : c){
		if (dist[x] > best){
			best = dist[x];
			pa = x;
		}
	}
	dist.assign(n, LLONG_MAX);
	vector<int> par(n, -1);
	dist[pa] = 0ll;
	pq.emplace(0ll, pa);
	unordered_set<int> is_clue;
	for (const auto& x : c){
		is_clue.insert(x);
	}
	while (pq.size()){
		auto [d, u] = pq.top();
		pq.pop();
		if (d != dist[u]){
			continue;
		}
		for (const auto& [v, w] : adj[u]){
			i64 next = d + w;
			if (next < dist[v]){
				par[v] = u;
				dist[v] = next;
				pq.emplace(next, v);
			}
			else if (next == dist[v]){
				if (is_clue.count(u)){
					par[v] = u;
				}
			}
		}
	}
	int pb = -1;
	best = -LLONG_MAX;
	for (const auto& x : c){
		if (dist[x] > best){
			best = dist[x];
			pb = x;
		}
	}
	ifloc{
		cout << "Furthest pair of points that are in clues: (" << pa << ", " << pb << ")\n";
	}
	vector<int> path;
	path.push_back(pb);
	do {
		path.push_back(pb = par[pb]);
		assert(pb != par[par[pb]]);
	} while (pb != pa);
	cout << path.size() << '\n';
	for (const auto& x : path){
		cout << x+1 << ' ';
	}
	cout << '\n';
}