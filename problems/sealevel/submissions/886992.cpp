#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N; cin >> N;
    vector<vector<pair<int,int>>> adj(N+1);
    for (int i=0;i<N-1;i++){
        int A,B,H; cin >> A >> B >> H;
        adj[A].push_back({B,H});
        adj[B].push_back({A,-H});
    }
    vector<int> height(N+1,0);
    vector<bool> visited(N+1,false);
    queue<int> q;
    q.push(1);
    visited[1]=true;
    height[1]=0;
    while (!q.empty()){
        int u=q.front(); q.pop();
        for (int i=0;i<adj[u].size();i++){
            if (!visited[adj[u][i].first]){
                visited[adj[u][i].first]=true;
                height[adj[u][i].first]=height[u]+adj[u][i].second;
                q.push(adj[u][i].first);
            }
        }
    }
    int Q; cin >> Q;
    while (Q--) {
        int X, Y; cin >> X >> Y;
        cout << height[Y]-height[X] << '\n';
    }
}