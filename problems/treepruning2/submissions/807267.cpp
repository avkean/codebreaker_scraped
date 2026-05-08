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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M, K;
  cin >> N >> M >> K;
  vector<vector<int>> adj(N);
  for (int i = 0; i < M; ++i) {
    int a, b;
    cin >> a >> b;
    adj[a].pb(b);
    adj[b].pb(a);
  }
  vector<int> deg(N);
  for (int i = 0; i < N; ++i) deg[i] = adj[i].size();
  vector<char> visited(N, 0);
  vector<vector<int>> layers;
  for (int i = 0; i < N; ++i) {
    if (visited[i]) continue;
    vector<int> comp;
    queue<int> q;
    q.push(i);
    visited[i] = 1;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      comp.pb(u);
      for (int v : adj[u]) {
        if (!visited[v]) {
          visited[v] = 1;
          q.push(v);
        }
      }
    }
    queue<int> leaves;
    unordered_set<int> alive(comp.begin(), comp.end());
    for (int u : comp) {
      if (deg[u] <= 1) leaves.push(u);
    }
    while (!leaves.empty()) {
      int sz = leaves.size();
      layers.pb({});
      while (sz--) {
        int u = leaves.front();
        leaves.pop();
        if (!alive.count(u)) continue;
        alive.erase(u);
        layers.back().pb(u);
        for (int v : adj[u]) {
          if (alive.count(v)) {
            deg[v]--;
            if (deg[v] == 1) leaves.push(v);
          }
        }
      }
    }
  }
  vector<vector<int>> tree_layers;
  {
    unordered_map<int, int> id;
    int tid = 0;
    for (auto &layer : layers) {
      if (layer.empty()) continue;
      int root = layer[0];
      if (!id.count(root)) id[root] = tid++;
      tree_layers.resize(tid);
      tree_layers[id[root]].pb(layer.size());
    }
  }
  priority_queue<tuple<int, int, int>> pq;
  for (int i = 0; i < (int)tree_layers.size(); ++i) {
    if (!tree_layers[i].empty()) pq.emplace(tree_layers[i][0], i, 0);
  }
  ll removed = 0;
  while (K-- && !pq.empty()) {
    auto [sz, t, idx] = pq.top();
    pq.pop();
    removed += sz;
    if (idx + 1 < (int)tree_layers[t].size()) pq.emplace(tree_layers[t][idx+1], t, idx+1);
  }
  cout << N - removed;
}