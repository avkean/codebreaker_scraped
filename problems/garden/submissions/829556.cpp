#include<bits/stdc++.h>
using namespace std;
#define int long long
int N, E, M, K;
vector<vector<pair<int,int>>> adj;
vector<vector<pair<int,int>>> rew_adj; // reverse with weight

vector<int> dist;

void dijkstra(int s, int e){
	dist.resize(N+5, 4e18); // increase the INF to 4e18
	using T = pair<int,int>;
	priority_queue<T,vector<T>,greater<T>> pq;
	
	int start = s;
	dist[start] = 0; // root dist = 0
	pq.push({0,start});
	
	while (!pq.empty()){
		const auto [cdist, node] = pq.top();
		pq.pop();
		if (cdist != dist[node]){
			continue;
		}
		for (auto i : rew_adj[node]){
			if (cdist + i.second < dist[i.first]){ // update if find shorter path
				dist[i.first] = cdist + i.second;
				pq.push({dist[i.first], i.first});
			}
		}
	}
}

int32_t main() {
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);
	cin >> N >> E >> M >> K;
	vector<int> ent(M);
	
	for (int i=0;i<M;i++){
		cin >> ent[i];
	}
	
	adj.resize(N+5);
	rew_adj.resize(N+5);
	vector<vector<int>> rev_adj(N+5); // reverse with no weight	
	
	for (int i=0;i<E;i++){
		int u,v,w;
		cin >> u >> v >> w;
		adj[u].push_back({v,w});
		rev_adj[v].push_back(u); // reverse the graph (all paths end at N-1)
		rew_adj[v].push_back({u,w});
	}
	
	set<int> ans;
	int cur = 1e16+5;
	
	vector<bool> visited(N+5, 0); // BFS on reverse graph to find SSSP once for every node 
	vector<int> sdist(N+5, -1); // shortest dist on no weight
	sdist[N-1] = 0;
	
	queue<int> q;
	q.push(N-1);
	visited[N-1] = true;
	
	while (!q.empty()){ // BFS once
		int current_node = q.front();
		q.pop();
		for (const auto& nb : rev_adj[current_node]){
			if (!visited[nb]){
				visited[nb] = true;
				sdist[nb] = sdist[current_node] + 1;
				q.push(nb);
			}
		}
	}
	
	dijkstra(N-1, 0); // dijkstra once
	
	for (const auto& s : ent){
		if (sdist[s] >= K){
			int best = dist[s];
			if (best < cur){
				ans.clear();
				ans.insert(s);
				cur = best;
			} else if (best == cur){
				ans.insert(s);
			}
		}
	}
	if (ans.size() == 0){
		cout << -1;
	} else {
		for (const auto& i : ans){
			cout << i << " ";
		}
	}
	return 0;
}
