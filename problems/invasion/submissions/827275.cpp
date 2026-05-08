#include <bits/stdc++.h>
using namespace std;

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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, K;
  cin >> N >> K;
  vector<pair<int, int>> edges;
  edges.reserve(max(0, N-1));
  int maxv = -1;
  for (int i = 1; i < N; ++i) {
    int u, v;
    cin >> u >> v;
    edges.pb({u, v});
    mxto(maxv, max(u, v));
  }
  bool one_based = (maxv == N);
  vector<vector<int>> adj(N);
  for (auto &e : edges) {
    int a = e.fr, b = e.sc;
    if (one_based) {
      a--; b--;
    }
    adj[a].pb(b);
    adj[b].pb(a);
  }
  const int LOG = 20;
  vector<int> tin(N), tout(N), depth(N), parent0(N, -1);
  int timer = 0;
  vector<pair<int, int>> stk;
  stk.pb({0, 0});
  parent0[0] = -1;
  depth[0] = 0;
  vector<int> order;
  order.reserve(N);
  vector<int> itIndex(N, 0);
  while (!stk.empty()) {
    int v = stk.back().fr;
    int &it = itIndex[v];
    if (it == 0) {
      tin[v] = timer++;
      order.pb(v);
    }
    if (it < adj[v].size()) {
      int to = adj[v][it++];
      if (to == parent0[v]) continue;
      parent0[to] = v;
      depth[to] = depth[v] + 1;
      stk.pb({to, 0});
    } else {
      tout[v] = timer++;
      stk.ppb();
    }
  }
  vector<vector<int>> up(LOG, vector<int>(N, -1));
  for (int v = 0; v < N; ++v) up[0][v] = (parent0[v] == -1 ? v : parent0[v]);
  for (int k = 1; k < LOG; ++k) for (int v = 0; v < N; ++v) up[k][v] = up[k-1][up[k-1][v]];
  auto lca = [&](int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    int diff = depth[a] - depth[b];
    for (int k = 0; k < LOG; ++k) if (diff & (1<<k)) a = up[k][a];
    if (a == b) return a;
    for (int k = LOG-1; k >= 0; --k) if (up[k][a] != up[k][b]) {
      a = up[k][a];
      b = up[k][b];
    }
    return up[0][a];
  };
  auto dist = [&](int a, int b) -> int {
    int c = lca(a, b);
    return depth[a] + depth[b] - 2 * depth[c];
  };
  set<pair<int, int>> S;
  ll cyclicSum = 0;
  auto add_node = [&](int x) {
    if (S.empty()) {
      S.insert({tin[x], x});
      return;
    }
    auto it = S.lower_bound({tin[x], x});
    auto succ = (it == S.end() ? S.begin() : it);
    auto pred = (it == S.begin() ? prev(S.end()) : prev(it));
    int u = pred->sc;
    int v = succ->sc;
    cyclicSum += (ll)dist(u, x) + (ll)dist(x, v) - (ll)dist(u, v);
    S.insert({tin[x], x});
  };
  auto remove_node = [&](int x) {
    if (S.size() == 1) {
      S.erase({tin[x], x});
      cyclicSum = 0;
      return;
    }
    auto it = S.find({tin[x], x});
    auto succ = next(it); if (succ == S.end()) succ = S.begin();
    auto pred = (it == S.begin() ? prev(S.end()) : prev(it));
    int u = pred->sc;
    int v = succ->sc;
    cyclicSum -= (ll)dist(u, x) + (ll)dist(x, v) - (ll)dist(u, v);
    S.erase(it);
  };
  auto steiner = [&]() -> int {
    if (S.empty()) return 0;
    ll edges_in_subtree = cyclicSum / 2;
    return (int)(edges_in_subtree + 1);
  };
  int l = 0, ans = 0;
  for (int r = 0; r < N; ++r) {
    add_node(r);
    while (steiner() > K) {
      remove_node(l);
      l++;
    }
    mxto(ans, r-l+1);
  }
  cout << ans;
}