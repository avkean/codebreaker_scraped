#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second
ll n, m;
vector <vector <pair <ll, ll>>> adj;
vector <ll> dis, res;
vector <bool> vis;

void dijkstra (ll x) {
    dis[x] = 0;
    priority_queue <pair <ll, ll>, vector <pair <ll, ll>>, greater <pair <ll, ll>>> que;
    que.push({0, x});
    while (!que.empty()) {
        ll a = que.top().f, b = que.top().s;
        que.pop();
        if (dis[b] != a) continue;
        for (auto i : adj[b]) {
            if (a + i.s < dis[i.f]) {
                dis[i.f] = a + i.s;
                que.push({dis[i.f], i.f});
            }
        }
    }
    return;
}

void bfs (ll x) {
    queue <pair <ll, ll>> que;
    que.push({0, x});
    vis[x] = 1;
    while (!que.empty()) {
        ll a = que.front().f, b = que.front().s;
        que.pop();
        if (a > n) continue;
        for (auto i : adj[b]) {
            if (vis[i.f] == 0) {
                vis[i.f] = 1;
                res[a] = min(res[a], dis[i.f]);
                que.push({a + 1, i.f});
            }
        }
    }
    return;
}

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n >> m;
    adj.resize(n);
    dis.resize(n, LLONG_MAX);
    res.resize(n, LLONG_MAX);
    vis.resize(n, 0);
    for (ll i = 0; i < m; i++) {
        ll a, b, c;
        cin >> a >> b >> c;
        a--;b--;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    dijkstra(n - 1);
    bfs(0);
    for (ll i = 1; i < n; i++) {
        if (res[i] > res[i - 1]) {
            res[i] = res[i - 1];
        }
    }
    for (auto i : res) {
        cout << i << " ";
    }
    cout << endl;
    return 0;
}
