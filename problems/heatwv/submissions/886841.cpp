#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n, m, s, e;
    cin >> n >> m >> s >> e;
	int a, b, w;
	vector<pair<int, int>> adjlist[n];
	for (int i = 0; i < m; i++){
		cin >> a >> b >> w;
		adjlist[a-1].push_back(make_pair(b-1, w));
		adjlist[b-1].push_back(make_pair(a-1, w));
	}
	vector<int> dist(n, 1000000000);
	dist[s-1] = 0;
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
	pq.push(make_pair(0, s-1));
	while (!pq.empty()){
		pair<int, int> front = pq.top();
		pq.pop();
		int d = front.first, u = front.second;
		if (d > dist[u]) continue;
		for (int j = 0; j < adjlist[u].size(); j++){
			pair<int, int> v = adjlist[u][j];
			if (dist[u] + v.second < dist[v.first]){
				dist[v.first] = dist[u] + v.second;
				pq.push(make_pair(dist[v.first], v.first));
			}
		}
	}
	cout << dist[e-1];
}