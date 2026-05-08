#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N, E;
    cin >> N >> E;
    
    vector<long long> area(N+1);
    for (int i = 1; i <= N; i++) cin >> area[i];
    
    vector<vector<int>> adj(N+1);
    for (int i = 0; i < E; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    
    vector<int> color(N+1, -1);
    long long ans = 0;
    
    for (int start = 1; start <= N; start++) {
        if (color[start] != -1) continue;
        
        long long sum[2] = {0, 0};
        queue<int> q;
        q.push(start);
        color[start] = 0;
        sum[0] += area[start];
        
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    sum[color[v]] += area[v];
                    q.push(v);
                }
            }
        }
        
        // Isolated node: sum[1]=0, min=0 (leave white). Connected: take smaller partition.
        ans += min(sum[0], sum[1]);
    }
    
    cout << ans << "\n";
    return 0;
}