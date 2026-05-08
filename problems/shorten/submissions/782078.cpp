#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000

vector<int> adj[2000];
int n;

int bfs(vector<int> v, int k) {
    int dist[n], ans = 0;
    memset(dist, -1, sizeof(dist));
    queue<int> q;
    for(int i : v) {
        dist[i] = 0;
        q.push(i);
    }
    while(!q.empty()) {
        int c = q.front();
        q.pop();
        for(int i : adj[c]) {
            if(dist[i] == -1) {
                dist[i] = dist[c]+1;
                q.push(i);
            }
        }
    }
    for(int i = 0; i < n; i++) if(dist[i] > k) ans++;
    return ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int k, x, y, ans = INF;
    cin >> n >> k;
    for(int i = 0; i < n-1; i++) {
        cin >> x >> y;
        x--; y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    if(k % 2 == 0) {
        for(int i = 0; i < n; i++) {
            vector<int> v;
            v.push_back(i);
            ans = min(ans, bfs(v, k/2));
        }
    } else {
        for(int i = 0; i < n; i++) for(int j : adj[i]) {
            vector<int> v;
            v.push_back(i);
            v.push_back(j);
            ans = min(ans, bfs(v, k/2));
        }
    }
    cout << ans << '\n';
}