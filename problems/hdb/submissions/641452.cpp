#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 500007;
const int INF = LLONG_MAX;
vector<pair<int,int>> adjlist[MAX]; //staircase, shortest time to get there
int S[MAX];
vector <pair<int,int>> stairs[100005]; // stairs in each level {location, stair id}
int dist[MAX];

int32_t main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int N,L;
	cin >> N >> L;
	int x;
	int stair_id = 0;
	for (int i=0;i<N;i++) {
		cin >> S[i];
		int T;
		cin >> T;
		for (int j=0;j<T;j++) {
			cin >> x; 
			stair_id++;
			stairs[i].push_back({x,stair_id});
			stairs[i+1].push_back({x,stair_id});
		}
	}
	stairs[0].push_back({1,0});
	stair_id++;
	stairs[N-1].push_back({L,stair_id});
	for (int i=0;i<N;i++) {
		sort(stairs[i].begin(), stairs[i].end());
		for (int j=1;j<stairs[i].size();j++) {
			int stair_1 = stairs[i][j-1].second;
			int stair_2 = stairs[i][j].second;
			int distance = abs(stairs[i][j].first-stairs[i][j-1].first)*S[i];
			adjlist[stair_1].push_back({distance, stair_2});
			adjlist[stair_2].push_back({distance,stair_1});
		}
	}
	
	for (int i=0;i<=stair_id;i++) {
		dist[i] = INF;
		/*cout << "stair_id = " << i << endl;
		for (auto &pair: adjlist[i]) {
			cout << pair.first << " node: " << pair.second << endl;
		}*/
	}
	
	priority_queue <pair<int, int>, vector <pair<int,int>>, greater<pair<int,int>>> pq; // distance, node name 
	pq.push({0,0});
	while (!pq.empty()) {
		int distance = pq.top().first;
		int node = pq.top().second;
		//cout << node << " " << distance << endl;
		pq.pop();
		if (dist[node] != INF) continue;
		dist[node] = distance;
		for (int i=0;i<adjlist[node].size();i++) {
			int v = adjlist[node][i].first; //distance
			int w = adjlist[node][i].second; //node name
			//cout << w << " " << v << endl;
			if (dist[w] != INF) continue;
			pq.push({v+dist[node],w});
		}
	}
	cout << dist[stair_id];
	
}
