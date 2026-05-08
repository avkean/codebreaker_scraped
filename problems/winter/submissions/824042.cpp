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

struct Edge {
  int u, v;
  ll w;
  int idx;
};

struct DSU {
  int n;
  vector<int> p, r;
  DSU(int n = 0): n(n), p(n+1), r(n+1, 0) { for (int i = 1; i <= n; ++i) p[i] = i; }
  int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
  bool unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return 0;
    if (r[a] < r[b]) swap(a, b);
    p[b] = a;
    if (r[a] == r[b]) r[a]++;
    return 1;
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vector<Edge> edges(m);
  for (int i = 0; i < m; ++i) {
    cin >> edges[i].u >> edges[i].v >> edges[i].w;
    edges[i].idx = i;
  }
  vector<Edge> sorted = edges;
  sort(sorted.begin(), sorted.end(), [](const Edge &a, const Edge &b) {
    if (a.w != b.w) return a.w < b.w;
    return a.idx < b.idx;
  });
  DSU dsu(n);
  vector<char> inMST(m, 0);
  vector<vector<pair<int, ll>>> adj(n+1);
  ll totalW = 0;
  for (auto &e : sorted) if (dsu.unite(e.u, e.v)) {
    inMST[e.idx] = 1;
    totalW += e.w;
    adj[e.u].pb({e.v, e.w});
    adj[e.v].pb({e.u, e.w});
  }
  int LOG = 1;
  while ((1<<LOG) <= n) LOG++;
  vector<vector<int>> up(LOG, vector<int>(n+1, 0));
  vector<vector<ll>> mx(LOG, vector<ll>(n+1, 0));
  vector<int> depth(n+1, -1);
  int root = 1;
  depth[root] = 0;
  up[0][root] = root;
  mx[0][root] = 0;
  stack<int> st;
  st.push(root);
  vector<int> parent(n+1, 0);
  parent[root] = root;
  while (!st.empty()) {
    int v = st.top();
    st.pop();
    for (auto &pe : adj[v]) {
      int to = pe.fr;
      ll w = pe.sc;
      if (to == parent[v]) continue;
      parent[to] = v;
      depth[to] = depth[v] + 1;
      up[0][to] = v;
      mx[0][to] = w;
      st.push(to);
    }
  }
  for (int k = 1; k < LOG; ++k) for (int v = 1; v <= n; ++v) {
    up[k][v] = up[k-1][up[k-1][v]];
    mx[k][v] = max(mx[k-1][v], mx[k-1][up[k-1][v]]);
  }
  auto getMaxOnPath = [&](int a, int b) {
    if (a == b) return 0ll;
    ll res = 0;
    if (depth[a] < depth[b]) swap(a, b);
    int diff = depth[a] - depth[b];
    for (int k = 0; k < LOG; ++k) if (diff & (1<<k)) {
      mxto(res, mx[k][a]);
      a = up[k][a];
    }
    if (a == b) return res;
    for (int k = LOG-1; k >= 0; --k) if (up[k][a] != up[k][b]) {
      mxto(res, mx[k][a]);
      mxto(res, mx[k][b]);
      a = up[k][a];
      b = up[k][b];
    }
    mxto(res, mx[0][a]);
    mxto(res, mx[0][b]);
    return res;
  };
  vector<ll> ans(m);
  for (int i = 0; i< m; ++i) {
    if (inMST[i]) ans[i] = totalW;
    else {
      ll maxp = getMaxOnPath(edges[i].u, edges[i].v);
      ans[i] = totalW + edges[i].w - maxp;
    }
  }
  for (int i = 0; i < m; ++i) cout << ans[i] << '\n';
}