#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n, m,q;
	cin >> n >> m>>q;
	int a, b, w;
	vector<pair<int, int>> adjlist[n];
	for (int i = 0; i < m; i++){
		cin >> a >> b >> w;
		adjlist[a].push_back(make_pair(b,w));
		adjlist[b].push_back(make_pair(a,w));
	}
	vector<vector<int>>dist(n,vector<int>(n,1e10));
	for(int i = 0; i < n; i++){
    	dist[i][i] = 0;
    	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    	pq.push(make_pair(0, i));
    	while (!pq.empty()){
    		pair<int, int> front = pq.top();
    		pq.pop();
    		int d = front.first, u = front.second;
    		if (d > dist[i][u]) continue;
    		for (int j = 0; j < adjlist[u].size(); j++){
    			pair<int, int> v = adjlist[u][j];
    			if (dist[i][u] + v.second < dist[i][v.first]){
    				dist[i][v.first] = dist[i][u] + v.second;
    				pq.push(make_pair(dist[i][v.first], v.first));
    			}
    		}
    	}
	}
	for(int i = 0; i < q; i++){
		cin >> a >> b;
    	if (dist[a][b]==1e10)cout << -1 << '\n';
    	else cout << dist[a][b] << '\n';
	}
}