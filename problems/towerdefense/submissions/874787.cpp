#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9+7;
signed main() {
    int n, e; cin >> n >> e;
    int dist[n]; for (int i = 0; i < n; i++) dist[i] = 2e18;
	int ways[n]; memset(ways,0,sizeof(ways));
	ways[0]=1;
    dist[0] = 0;
    vector <vector <pair<int, int>>> edges{n};
    for (int i = 0; i < e; i++) {
        int x, y, z; cin >> x >> y >> z;
        edges[x].push_back({y, z});
    }
    priority_queue <pair<int, int>, vector <pair<int, int>>, greater<pair<int, int>>>pq;
    pq.push({0, 0});
    while (pq.size() > 0) {
        auto cur = pq.top();
        pq.pop();
        if (dist[cur.second] < cur.first) continue;
        for (auto i:edges[cur.second]) {
            if (dist[i.first] > cur.first+i.second) {
                dist[i.first] = cur.first+i.second;
				ways[i.first] = ways[cur.second];
                pq.push({dist[i.first], i.first});
            }
			else if (dist[i.first] == cur.first+i.second) {
				ways[i.first] = (ways[i.first]+ways[cur.second])%MOD;
			}
        }
    }
	cout << ways[n-1];
}