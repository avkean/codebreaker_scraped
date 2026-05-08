#include <bits/stdc++.h>
#define int long long
using namespace std;

const int INF = 1e18;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N, M; cin >> N >> M;
    vector<int> T(N+1);
    for (int i=1;i<=N;i++) cin >> T[i];
    T[1]=0;
    T[N]=0;
    vector<vector<pair<int,int>>> adj;
    int id=0;
    vector<int> hub(N+1);
    for (int i=1;i<=N;i++){
        hub[i]=id++;
        adj.push_back({});
    }
    vector<vector<int>> occ(N+1);
    for (int i=0;i<M;i++){
        int S; cin >> S;
        vector<int> A(S);
        for (int j=0;j<S;j++) cin >> A[j];
        vector<int> C(S-1);
        for (int j=0;j<S-1;j++) cin >> C[j];
        vector<int> nodes(S);
        for (int j=0;j<S;j++){
            nodes[j]=id++;
            adj.push_back({});
            occ[A[j]].push_back(nodes[j]);
        }
        for (int j=0;j<S-1;j++){
            adj[nodes[j]].push_back({nodes[j+1],C[j]});
            adj[nodes[j+1]].push_back({nodes[j],C[j]});
        }
    }
    for (int s=1;s<=N;s++){
        for (int u:occ[s]){
            adj[u].push_back({hub[s],0});
            adj[hub[s]].push_back({u,T[s]});
        }
    }
    vector<int> dist(id,INF);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
    for (int u:occ[1]){
        dist[u]=0;
        pq.push({0,u});
    }
    while (!pq.empty()){
        auto [d,u]=pq.top(); pq.pop();
        if (d!=dist[u]) continue;
        for (auto [v, w]:adj[u]){
            if (dist[v]>d+w){
                dist[v]=d+w;
                pq.push({dist[v],v});
            }
        }
    }
    int ans=INF;
    for (int u:occ[N]){
        ans=min(ans,dist[u]);
    }
    if (ans==INF) cout << -1;
    else cout << ans;
}