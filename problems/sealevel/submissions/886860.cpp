#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    vector<vector<pair<int, long long>>> adj(n + 1);
    
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        long long h;
        cin >> a >> b >> h;
        
        // Add both directions with appropriate weights
        adj[a].push_back({b, h});      // going from a to b, height increases by h
        adj[b].push_back({a, -h});     // going from b to a, height decreases by h
    }
    
    vector<long long> height(n + 1, LLONG_MIN);
    queue<int> q;
    
    // Start BFS/DFS from node 1 as reference point
    height[1] = 0;
    q.push(1);
    
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        
        for (auto& edge : adj[curr]) {
            int next = edge.first;
            long long weight = edge.second;
            
            if (height[next] == LLONG_MIN) {  // Not visited yet
                height[next] = height[curr] + weight;
                q.push(next);
            }
        }
    }
    
    int q_count;
    cin >> q_count;
    
    while (q_count--) {
        int x, y;
        cin >> x >> y;
        
        cout << height[y] - height[x] << "\n";
    }
    
    return 0;
}