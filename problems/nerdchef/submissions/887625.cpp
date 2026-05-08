#include <bits/stdc++.h>
using namespace std;
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 1023456789

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;
    for (int ltp = 0; ltp < t; ltp++) {
        int n, x;
        cin >> n >> x;
        int a[n];
        for (int i = 0; i < n; i++) cin >> a[i];

        int dist[3601];
        fill(dist,dist+3601,INF);
        dist[0] = 0;
        queue<ii> bfs;
        bfs.push(make_pair(0,0));

        while (!bfs.empty()) {
            int u = bfs.front().first;
            int w = bfs.front().second;
            bfs.pop();
            for (int i: a) {
                int v = max(0,min(u + i,3600));
                if (dist[v] == INF) {
                    dist[v] = w+1;
                    bfs.push(make_pair(v, w+1));
                }
            }
        }
        for (int i = x; i <= 3600; i++) {
            if (dist[i] != INF) {
                cout << dist[i] << " " << i - x << endl;
                break;
            }
        }
    }
}
