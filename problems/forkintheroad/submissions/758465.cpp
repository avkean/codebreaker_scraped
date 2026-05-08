#include <bits/stdc++.h>
using namespace std;

struct Edge { int to; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<vector<int>> g(N+1);
    for (int i = 0; i < M; i++) {
        int s, t;
        cin >> s >> t;
        g[s].push_back(t);
    }

    vector<int> topo;
    vector<int> indeg(N+1,0);
    for(int u=1;u<=N;u++)
        for(int v:g[u]) indeg[v]++;
    queue<int> q;
    for(int i=1;i<=N;i++) if(indeg[i]==0) q.push(i);
    while(!q.empty()) {
        int u=q.front(); q.pop();
        topo.push_back(u);
        for(int v:g[u]) if(--indeg[v]==0) q.push(v);
    }

    auto calcE = [&](vector<vector<int>>& G){
        vector<double> E(N+1,0.0);
        for(int i=N-1;i>=0;i--){
            int u = topo[i];
            if(G[u].empty()) continue;
            double sum=0;
            for(int v:G[u]) sum+=E[v];
            E[u]=1.0 + sum / G[u].size();
        }
        return E;
    };

    vector<double> E = calcE(g);
    double ans = E[1];

    for(int u=1;u<=N;u++){
        if(g[u].size()<=1) continue;
        int best = -1;
        double maxE = -1;
        for(int i=0;i<g[u].size();i++){
            int v=g[u][i];
            if(E[v]>maxE) { maxE=E[v]; best=i; }
        }
        vector<vector<int>> G2 = g;
        G2[u].erase(G2[u].begin()+best);
        vector<double> E2 = calcE(G2);
        ans = min(ans,E2[1]);
    }

    cout << fixed << setprecision(10) << ans << "\n";
}
