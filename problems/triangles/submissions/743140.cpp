#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N, E;
    cin >> N >> E;
    
    vector<vector<int>> adj(N + 1);
    
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    for (int i = 1; i <= N; i++) {
        sort(adj[i].begin(), adj[i].end());
    }
    
    long long triangleCount = 0;
    
    for (int u = 1; u <= N; u++) {
        for (int v : adj[u]) {
            if (u >= v) continue;
            
            int i = 0, j = 0;
            while (i < adj[u].size() && j < adj[v].size()) {
                if (adj[u][i] == adj[v][j]) {
                    if (adj[u][i] > v) {
                        triangleCount++;
                    }
                    i++;
                    j++;
                } else if (adj[u][i] < adj[v][j]) {
                    i++;
                } else {
                    j++;
                }
            }
        }
    }
    
    cout << triangleCount << "\n";
    
    return 0;
}