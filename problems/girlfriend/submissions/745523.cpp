#include <bits/stdc++.h>
using namespace std;

#define int long long
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define all(a) a.begin(), a.end()
#define srtvc(a) sort(all(a))
#define bcsrtvc(a) sort(all(a), greater<__typeof__(a[0])>())
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define pq priority_queue
#define pii pair<int, int>
#define vc vector
#define dq deque
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

struct Edge {
  int u, v, w;
};

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, e, s, d;
  cin >> n >> e >> s >> d;
  vc<Edge> edges(e);
  vv<pii> g(n), rg(n);
  rep(i, 0, e) {
    int a, b, w;
    cin >> a >> b >> w;
    edges[i] = {a, b, w};
    g[a].pb({b, w});
    rg[b].pb({a, w});
  }
  vc<int> vis(n), order;
  function<void(int)> dfs1 = [&](int u) {
    vis[u] = 1;
    for (auto [v, _] : g[u]) {
      if (!vis[v]) dfs1(v);
    }
    order.pb(u);
  };
  rep(i, 0, n) if (!vis[i]) dfs1(i);
  reverse(all(order));
  vc<int> comp(n, -1);
  int cid = 0;
  function<void(int)> dfs2 = [&](int u) {
    comp[u] = cid;
    for (auto [v, _] : rg[u]) if (comp[v] == -1) dfs2(v);
  };
  for (int u : order) if (comp[u] == -1) {
    dfs2(u);
    cid++;
  }
  vv<pii> dag(cid);
  vc<int> indeg(cid, 0), hasCycle(cid, 0);
  vc<int> szSCC(cid, 0);
  rep(i, 0, n) szSCC[comp[i]]++;
  rep(i, 0, cid) if (szSCC[i] > 1) hasCycle[i] = 1;
  for (auto &E : edges) {
    int a = comp[E.u], b = comp[E.v];
    if (a == b) continue;
    dag[a].pb({b, E.w});
    indeg[b]++;
  }
  int S = comp[s], D = comp[d];
  vc<int> reachS(cid, 0), reachD(cid, 0);
  function<void(int, vv<pii> &, vc<int> &)> dfs = [&](int u, vv<pii> &G, vc<int> &mark) {
    mark[u] = 1;
    for (auto [v, _] : G[u]) if (!mark[v]) dfs(v, G, mark);
  };
  dfs(S, dag, reachS);
  vv<pii> rdag(cid);
  rep(u, 0, cid) for (auto [v, w] : dag[u]) rdag[v].pb({u, w});
  dfs(D, rdag, reachD);
  rep(i, 0, cid) {
    if (hasCycle[i] && reachS[i] && reachD[i]) {
      cout << -2;
      return 0;
    }
  }
  vc<int> topo, indeg_copy = indeg;
  queue<int> q;
  rep(i, 0, cid) if (!indeg_copy[i]) q.push(i);
  while (sz(q)) {
    int u = q.front();
    q.pop();
    topo.pb(u);
    for (auto [v, _] : dag[u]) {
      if (--indeg_copy[v] == 0) q.push(v);
    }
  }
  vc<int> dp(cid, LLONG_MIN);
  dp[S] = 0;
  for (int u : topo) {
    if (dp[u] == LLONG_MIN) continue;
    for (auto [v, w] : dag[u]) mxto(dp[v], dp[u] + w);
  }
  if (dp[D] == LLONG_MIN) cout << -1;
  else cout << dp[D];
}