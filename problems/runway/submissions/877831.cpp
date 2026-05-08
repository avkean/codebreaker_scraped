// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 100007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int n, e, k;
vector<pi> graph[maxn];

int sd() {
    priority_queue<pi, vector<pi>, greater<pi>> pq;
    pq.push(mp(0, 0));
    int dist[n];
    fill(dist, dist + n, inf);
    dist[0] = 0;
    while (!pq.empty()) {
        auto [distance, node] = pq.top();
        pq.pop();
        if (distance > dist[node]) continue;
        for (auto [neigh, edge] : graph[node]) {
            if (distance + 1 < dist[neigh]) {
                dist[neigh] = distance + 1;
                pq.push({dist[neigh], neigh});
            }
        }
    }
    return dist[n - 1];
}

bool check(int mid) {
    int dist[n];
    fill(dist, dist + n, inf);
    priority_queue<pi, vector<pi>, greater<pi>> pq;
    pq.push(mp(0, 0));
    dist[0] = 0;
    while (!pq.empty()) {
        auto [distance, node] = pq.top();
        pq.pop();
        if (distance > dist[node]) continue;
        for (auto [neighbor, dirtiness] : graph[node]) {
            int newdist = distance + (dirtiness > mid);
            if (newdist < dist[neighbor]) {
                dist[neighbor] = newdist;
                pq.push({dist[neighbor], neighbor});
            }
        }
    }
    // cerr << mid << ' ' << dist[n - 1];
    return dist[n - 1] < k;
}

void solve() {
    cin >> n >> e >> k;
    vector<int> dirtiness;
    for (int i = 0, u, v, w; i < e; i++) {
        cin >> u >> v >> w;
        u--;
        v--;
        graph[u].push_back(mp(v, w));
        graph[v].push_back(mp(u, w));
        dirtiness.push_back(w);
    }
    if (sd() < k) {
        cout << -1;
        return;
    }
    sort(dirtiness.begin(), dirtiness.end());
    dirtiness.erase(unique(dirtiness.begin(), dirtiness.end()), dirtiness.end());
    int l = 0, r = dirtiness.size() - 1;
    int ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(dirtiness[mid])) {
            ans = dirtiness[mid];
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    cout << ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}