#include <bits/stdc++.h>
using namespace std;

#define int long long

const int MOD = 1e9 + 7;

int n;
vector<vector<pair<int, pair<long double, int>>>> adj;

int dijkstra(int start, int end) {
    vector<long double> dist(n + 1, 1e9);
    vector<pair<int, int>> parent(n + 1);
    vector<bool> visited(n + 1, false);
    priority_queue<pair<long double, int>, vector<pair<long double, int>>, greater<pair<long double, int>>> pq;
    dist[start] = 0;
    pq.push({0, start});
    
    while (!pq.empty()) {
        int current = pq.top().second;
        pq.pop();
        if (visited[current]) continue;
        visited[current] = true;
        for (auto neighbor : adj[current]) {
            int nextNode = neighbor.first;
            long double weight = neighbor.second.first;
            int pathVal = neighbor.second.second;
            if (!visited[nextNode] && dist[current] + weight < dist[nextNode]) {
                dist[nextNode] = dist[current] + weight;
                parent[nextNode] = {current, pathVal};
                pq.push({dist[nextNode], nextNode});
            }
        }
    }
    
    int currentNode = end, result = 1;
    while (currentNode != start) {
        result = (result * parent[currentNode].second) % MOD;
        currentNode = parent[currentNode].first;
    }
    
    return result;
}

int32_t main() {
    int e, s, t, a, b, c;
    cin >> n >> e >> s >> t;
    adj.resize(n + 1);
    
    while (e--) {
        cin >> a >> b >> c;
        adj[a].push_back({b, {log((long double)c), c % MOD}});
        adj[b].push_back({a, {log((long double)c), c % MOD}});
    }
    
    cout << dijkstra(s, t);
    return 0;
}
