#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
#define int long long
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 1023456789

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m, l;
    cin >> n >> m >> l;

    vii adj[n*(m+1)+1];

    int u, v, w;
    for (int i = 0; i < m; i++) {
        cin >> u >> v >> w;
        for (int j = 0; j <= m; j++) {
            adj[u+n*j].push_back(make_pair(v+n*j,w));
            if (j < m) {
                adj[v+n*j].push_back(make_pair(u+n*(j+1),w));
            }
        }
    }

    int dist[n*(m+1)+1];
    fill(dist,dist+n*(m+1)+1,LLONG_MAX);
    dist[1] = 0;

    priority_queue<ii,vii,greater<ii>> pq;
    pq.push(make_pair(0,1));

    while (!pq.empty()) {
        int w = pq.top().first;
        int v = pq.top().second;
        pq.pop();

        if (dist[v] < w) continue;

        for (auto i: adj[v]) {
            int nextV = i.first;
            int nextW = i.second;
            if (w + nextW < dist[nextV]) {
                dist[nextV] = w + nextW;
                pq.push(make_pair(w + nextW, nextV));
            }
        }
    }

    for (int i = 0; i <= m; i++) {
        if (dist[n+(n*i)] <= l) {
            cout << i;
            return 0;
        }
    }
    cout << -1;
}
