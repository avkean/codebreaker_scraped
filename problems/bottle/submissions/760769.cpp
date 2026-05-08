#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

struct Edge {
  int u, v, w;
  bool operator<(const Edge &o) const {
    return w < o.w;
  }
};

struct DSU {
  vc<int> p, r;
  DSU(int n): p(n+1), r(n+1, 0) {
    iota(all(p), 0);
  }
  int find(int x) {
    if (p[x] == x) return x;
    return p[x] = find(p[x]);
  }
  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return 0;
    if (r[a] < r[b]) swap(a, b);
    p[b] = a;
    if (r[a] == r[b]) r[a]++;
    return 1;
  }
};

const int LOG = 20;

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int h, w, p, q;
  cin >> h >> w >> p >> q;
  vc<string> grid(h);
  rep(i, 0, h) cin >> grid[i];
  vc<ii> building(p+1);
  vv<int> bid(h, vc<int>(w, -1));
  rep(i, 1, p+1) {
    int r, c;
    cin >> r >> c;
    --r; --c;
    building[i] = {r, c};
    bid[r][c] = i;
  }
  vv<int> dist(h, vc<int>(w, -1));
  vv<int> owner(h, vc<int>(w, -1));
  queue<ii> qu;
  rep(i, 1, p+1) {
    auto [r, c] = building[i];
    dist[r][c] = 0;
    owner[r][c] = i;
    qu.push({r, c});
  }
  const int dr[4] = {1, -1, 0, 0};
  const int dc[4] = {0, 0, 1, -1};
  vc<Edge> edges;
  while (sz(qu)) {
    auto [r, c] = qu.front(); qu.pop();
    rep(d, 0, 4) {
      int nr = r + dr[d];
      int nc = c + dc[d];
      if (nr < 0 || nr >= h || nc < 0 || nc >= w) continue;
      if (grid[nr][nc] == '#') continue;
      if (dist[nr][nc] == -1) {
        dist[nr][nc] = dist[r][c] + 1;
        owner[nr][nc] = owner[r][c];
        qu.push({nr, nc});
      } else if (owner[nr][nc] != owner[r][c]) {
        int u = owner[r][c];
        int v = owner[nr][nc];
        int w = dist[r][c] + dist[nr][nc];
        edges.pb({u, v, w});
      }
    }
  }
  sort(all(edges));
  DSU dsu(p);
  vv<ii> adj(p+1);
  for (auto &e : edges) {
    if (dsu.unite(e.u, e.v)) {
      adj[e.u].pb({e.v, e.w});
      adj[e.v].pb({e.u, e.w});
    }
  }
  vv<int> up(LOG, vc<int>(p+1, -1));
  vv<int> mx(LOG, vc<int>(p+1, 0));
  vc<int> depth(p+1, -1);
  rep(i, 1, p+1) {
    if (depth[i] != -1) continue;
    queue<int> qq;
    depth[i] = 0;
    up[0][i] = i;
    qq.push(i);
    while (sz(qq)) {
      int u = qq.front();
      qq.pop();
      for (auto [v, w] : adj[u]) {
        if (depth[v] == -1) {
          depth[v] = depth[u] + 1;
          up[0][v] = u;
          mx[0][v] = w;
          qq.push(v);
        }
      }
    }
  }
  rep(k, 1, LOG) {
    rep(i, 1, p+1) {
      int p2 = up[k-1][i];
      up[k][i] = up[k-1][p2];
      mx[k][i] = max(mx[k-1][i], mx[k-1][p2]);
    }
  }
  auto query = [&](int u, int v) {
    if (dsu.find(u) != dsu.find(v)) return -1ll;
    int ans = 0;
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    rep(k, 0, LOG) {
      if (diff & (1 << k)) {
        mxto(ans, mx[k][u]);
        u = up[k][u];
      }
    }
    if (u == v) return ans;
    rep(k, LOG-1, -1) {
      if (up[k][u] != up[k][v]) {
        mxto(ans, mx[k][u]);
        mxto(ans, mx[k][v]);
        u = up[k][u];
        v = up[k][v];
      }
    }
    mxto(ans, mx[0][u]);
    mxto(ans, mx[0][v]);
    return ans;
  };
  while (q--) {
    int s, t;
    cin >> s >> t;
    cout << query(s, t) << '\n';
  }
}