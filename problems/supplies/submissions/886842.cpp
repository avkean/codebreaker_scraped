#include <bits/stdc++.h>
using namespace std;

int main(){
	cin.tie(0);
	ios_base::sync_with_stdio(false);
	int N, E, H, T;
	cin >> N >> E >> H >> T;
	int a, b, w;
	vector<pair<int, int>> adjlist[N];
	for(int i = 0; i < E; i++){
		cin >> a >> b >> w;
		adjlist[a].push_back(make_pair(b, w));
	}
	vector<int> dist(N, 1000000000);
	dist[H] = 0;
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
	pq.push(make_pair(0, H));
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
	vector<int> dist2(N, 1000000000);
	dist2[T] = 0;
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq2;
	pq2.push(make_pair(0, T));
	while (!pq2.empty()){
		pair<int, int> front = pq2.top();
		pq2.pop();
		int d = front.first, u = front.second;
		if (d > dist2[u]) continue;
		for (int j = 0; j < adjlist[u].size(); j++){
			pair<int, int> v = adjlist[u][j];
			if (dist2[u] + v.second < dist2[v.first]){
				dist2[v.first] = dist2[u] + v.second;
				pq2.push(make_pair(dist2[v.first], v.first));
			}
		}
	}
	if (dist[T] < 1000000000 && dist2[H] < 1000000000){
	    cout << dist[T]+dist2[H];
	} else {
	    cout << -1;
	}
	
	
}