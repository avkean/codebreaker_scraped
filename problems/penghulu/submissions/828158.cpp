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
  int N, Q;
  cin >> N >> Q;
  vector<ll> w(N+1);
  for (int i = 1; i <= N; ++i) cin >> w[i];
  vector<vector<int>> adj(N+1);
  for (int i = 1; i < N; ++i) {
    int u, v;
    cin >> u >> v;
    adj[u].pb(v);
    adj[v].pb(u);
  }
  int LOG = 1;
  while ((1<<LOG) <= N) ++LOG;
  vector<vector<int>> up(LOG, vector<int>(N+1, 0));
  vector<int> parent(N+1, 0), depth(N+1, 0), idx(N+1, 0), tin(N+1, 0), tout(N+1, 0);
  vector<ll> subsum(N+1, 0);
  int timer = 0;
  stack<int> st;
  st.push(1);
  parent[1] = depth[1] = 0;
  while (!st.empty()) {
    int v = st.top();
    if (idx[v] == 0) {
      tin[v] = ++timer;
      subsum[v] = w[v];
    }
    if (idx[v] < adj[v].size()) {
      int u = adj[v][idx[v]++];
      if (u == parent[v]) continue;
      parent[u] = v;
      depth[u] = depth[v] + 1;
      st.push(u);
    } else {
      tout[v] = timer;
      st.pop();
      if (parent[v] != 0) subsum[parent[v]] += subsum[v];
    }
  }
  for (int v = 1; v <= N; ++v) up[0][v] = parent[v];
  for (int k = 1; k < LOG; ++k) for (int v = 1; v <= N; ++v) up[k][v] = (up[k-1][v] ? up[k-1][up[k-1][v]] : 0);
  auto is_ancestor = [&](int a, int b) -> bool {
    return tin[a] <= tin[b] && tout[b] <= tout[a];
  };
  auto kth_ancestor = [&](int v, int k) -> int {
    for (int j = 0; j < LOG && v; ++j) if (k & (1<<j)) v = up[j][v];
    return v;
  };
  ll total = subsum[1];
  while (Q--) {
    int p, q;
    cin >> p >> q;
    if (p == q) {
      cout << total << '\n';
      continue;
    }
    if (!is_ancestor(q, p)) cout << subsum[q] << '\n';
    else {
      int dist = depth[p] - depth[q] - 1;
      int c = kth_ancestor(p, dist);
      cout << total - subsum[c] << '\n';
    }
  }
}