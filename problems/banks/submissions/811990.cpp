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

struct Dinic {
  struct Edge {
    int to;
    ll cap;
    int rev;
  };
  int N;
  vector<vector<Edge>> G;
  vector<int> level, it;
  Dinic(int n): N(n), G(n), level(n), it(n) {}
  void addEdge(int u, int v, ll cap) {
    Edge a = {v, cap, (int)G[v].size()};
    Edge b = {u, 0, (int)G[u].size()};
    G[u].pb(a);
    G[v].pb(b);
  }
  bool bfs(int s, int t) {
    fill(level.begin(), level.end(), -1);
    queue<int> q;
    level[s] = 0;
    q.push(s);
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (const auto &e : G[u]) {
        if (e.cap > 0 && level[e.to] == -1) {
          level[e.to] = level[u] + 1;
          if (e.to == t) return 1;
          q.push(e.to);
        }
      }
    }
    return level[t] != -1;
  }
  ll dfs(int u, int t, ll f) {
    if (u == t) return f;
    for (int &i = it[u]; i < (int)G[u].size(); ++i) {
      Edge &e = G[u][i];
      if (e.cap > 0 && level[e.to] == level[u] + 1) {
        ll pushed = dfs(e.to, t, min(f, e.cap));
        if (pushed) {
          e.cap -= pushed;
          G[e.to][e.rev].cap += pushed;
          return pushed;
        }
      }
    }
    return 0;
  }
  ll maxflow(int s, int t) {
    ll flow = 0;
    while (bfs(s, t)) {
      fill(it.begin(), it.end(), 0);
      while (ll pushed = dfs(s, t, LLONG_MAX))
        flow += pushed;
    }
    return flow;
  }
};

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vector<int> a(m), b(m);
  for (int i = 0; i < m; ++i) {
    cin >> a[i] >> b[i];
    a[i]--; b[i]--;
  }
  vector<ll> demand(n, 0);
  for (int i = 0; i < m; ++i) {
    demand[a[i]]--;
    demand[b[i]]++;
  }
  int S = n, T = n+1;
  Dinic dinic(n+2);
  const ll EXTRA = 1e9-1;
  vector<pair<int, int>> edgePos(m);
  for (int i = 0; i < m; ++i) {
    edgePos[i] = {a[i], (int)dinic.G[a[i]].size()};
    dinic.addEdge(a[i], b[i], EXTRA);
  }
  ll need = 0;
  for (int i = 0; i < n; ++i) {
    if (demand[i] > 0) {
      dinic.addEdge(S, i, demand[i]);
      need += demand[i];
    } else if (demand[i] < 0) {
      dinic.addEdge(i, T, -demand[i]);
    }
  }
  ll flow = dinic.maxflow(S, T);
  if (flow != need) {
    cout << "NO";
    return 0;
  }
  cout << "YES\n";
  for (int i = 0; i < m; ++i) {
    auto [u, idx] = edgePos[i];
    ll used = EXTRA - dinic.G[u][idx].cap;
    cout << used + 1 << ' ';
  }
}