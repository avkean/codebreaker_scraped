#include <bits/stdc++.h>
using namespace std;
#define int long long

const int INF = (1LL<<60);

int32_t main(){
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, e, m, k;
    cin >> n >> e >> m >> k;
    vector<int> entr(m);
    for(int i=0;i<m;i++) cin >> entr[i];

    vector<vector<int>> radj(n);
    vector<vector<pair<int,int>>> wadj(n);

    for(int i=0;i<e;i++){
        int a,b,c;
        cin >> a >> b >> c;          // a -> b, fee c
        radj[b].push_back(a);        // reverse for BFS
        wadj[b].push_back({a,c});    // reverse for Dijkstra
    }

    int exit = n-1;

    // 1) shortest time (min edges)
    vector<int> tim(n, INF);
    queue<int> q;
    tim[exit]=0;
    q.push(exit);
    while(!q.empty()){
        int u=q.front(); q.pop();
        for(int v: radj[u]){
            if(tim[v] > tim[u] + 1){
                tim[v] = tim[u] + 1;
                q.push(v);
            }
        }
    }

    // 2) min cost
    vector<int> cost(n, INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    cost[exit]=0;
    pq.push({0, exit});
    while(!pq.empty()){
        auto [cd, u] = pq.top(); pq.pop();
        if(cd != cost[u]) continue;
        for(auto [v,w]: wadj[u]){
            if(cd + w < cost[v]){
                cost[v] = cd + w;
                pq.push({cost[v], v});
            }
        }
    }

    // 3) choose entrances
    int best = INF;
    for(int x: entr){
        if(tim[x] >= k && cost[x] < INF) best = min(best, cost[x]);
    }
    if(best == INF){
        cout << -1;
        return 0;
    }

    vector<int> ans;
    for(int x: entr){
        if(tim[x] >= k && cost[x] == best) ans.push_back(x);
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());

    for(int i=0;i<(int)ans.size();i++){
        if(i) cout << ' ';
        cout << ans[i];
    }
}
