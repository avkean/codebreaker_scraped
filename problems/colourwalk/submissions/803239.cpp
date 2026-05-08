#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

bool contains_pair(const vector<pair<pair<int, int>, int>> &v, const pair<int, int> &p) {
  for (auto &x : v) if (x.fr == p) return 1;
  return 0;
}

int distinct_count(pair<int, int> base, pair<int, int> p1, pair<int, int> p2) {
  int cnt = 6;
  if (p1.fr == base.fr || p1.fr == base.sc) cnt--;
  if (p1.sc == base.fr || p1.sc == base.sc) cnt--;
  if (p2.fr == base.fr || p2.fr == base.sc || p2.fr == p1.fr || p2.fr == p1.sc) cnt--;
  if (p2.sc == base.fr || p2.sc == base.sc || p2.sc == p1.fr || p2.sc == p1.sc) cnt--;
  return cnt;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, e, x;
  cin >> n >> e >> x;
  if (x == 2) {
    vector<int> color(n+1);
    for (int i = 1; i <= n; ++i) cin >> color[i];
    for (int i = 0; i < e; ++i) {
      int u, v;
      cin >> u >> v;
      if (color[u] != color[v]) {
        cout << 1;
        return 0;
      }
    }
    cout << -1;
    return 0;
  }
  if (x == 3) {
    vector<int> color(n+1);
    for (int i = 1; i <= n; ++i) cin >> color[i];
    vector<vector<int>> adj(n+1);
    vector<pair<int, int>> edges;
    vector<ll> tag(n+1, 0);
    for (int i = 0; i < e; ++i) {
      int u, v;
      cin >> u >> v;
      adj[u].pb(v);
      adj[v].pb(u);
      edges.pb({u, v});
      if (color[u] != color[v]) {
        ll h = 1ll * min(color[u], color[v]) * 1000000ll + max(color[u], color[v]);
        if ((tag[u] && tag[u] != h) || (tag[v] && tag[v] != h)) {
          cout << 2;
          return 0;
        }
        tag[u] = tag[v] = h;
      }
    }
    queue<int> q;
    vector<int> dist(n+1, 0), vis(n+1, 0);
    for (int i = 1; i <= n; ++i) if (tag[i]) {
      q.push(i);
      vis[i] = 1;
    }
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : adj[u]) if (!vis[v]) {
        vis[v] = 1;
        tag[v] = tag[u];
        dist[v] = dist[u] + 1;
        q.push(v);
      }
    }
    int ans = INT_MAX;
    for (auto &ed : edges) if (tag[ed.fr] != tag[ed.sc]) mnto(ans, dist[ed.fr] + dist[ed.sc] + 3);
    cout << (ans == INT_MAX ? -1 : ans);
    return 0;
  }
  vector<int> color(n+1);
  for (int i = 1; i <= n; ++i) cin >> color[i];
  vector<vector<int>> adj(n+1);
  for (int i = 0; i < e; ++i) {
    int u, v;
    cin >> u >> v;
    adj[u].pb(v);
    adj[v].pb(u);
  }
  vector<vector<pair<pair<int, int>, int>>> near(n+1);
  queue<pair<pair<int, int>, pair<int, int>>> q;
  for (int u = 1; u <= n; ++u) for (int v : adj[u]) if (color[u] != color[v]) {
    pair<int, int> cp = {
      min(color[u], color[v]),
      max(color[u], color[v])
    };
    q.push({{u, 1}, cp});
    q.push({{v, 1}, cp});
  }
  while (!q.empty()) {
    auto cur = q.front();
    q.pop();
    int u = cur.fr.fr, d = cur.fr.sc;
    auto cp = cur.sc;
    if ((int)near[u].size() >= 4 || contains_pair(near[u], cp)) continue;
    near[u].pb({cp, d});
    for (int v : adj[u]) if ((int)near[v].size() < 4 && !contains_pair(near[v], cp)) q.push({{v, d+1}, cp});
  }
  int ans = INT_MAX;
  for (int u = 1; u <= n; ++u) for (int v : adj[u]) if (color[u] != color[v]) for (auto &a : near[u]) for (auto &b : near[v]) if (distinct_count({color[u], color[v]}, a.fr, b.fr) >= 4) mnto(ans, a.sc + b.sc + 1);
  cout << (ans == INT_MAX ? -1 : ans);
}