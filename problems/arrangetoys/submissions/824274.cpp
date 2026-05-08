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
  int N;
  cin >> N;
  vector<ll> T(N), D(N);
  for (int i = 0; i < N; ++i) cin >> T[i];
  for (int i = 0; i < N; ++i) cin >> D[i];
  ll S = 0;
  for (ll x : T) S ^= x;
  unordered_map<ll, int> freq;
  freq.reserve(N*2);
  for (ll x : T) ++freq[x];
  ++freq[S];
  for (ll x : D) --freq[x];
  for (auto &p : freq) {
    if (p.sc < 0) {
      cout << -1;
      return 0;
    }
  }
  vector<pair<ll, ll>> edges;
  edges.reserve(N);
  int E = 0;
  for (int i = 0; i < N; ++i) if (T[i] != D[i]) {
    edges.pb({T[i], D[i]});
    E++;
  }
  if (E == 0) {
    cout << 0;
    return 0;
  }
  unordered_map<ll, int> id;
  id.reserve(edges.size()*2 + 4);
  auto getid = [&](ll x) -> int {
    auto it = id.find(x);
    if (it != id.end()) return it->sc;
    int nid = id.size();
    id[x] = nid;
    return nid;
  };
  for (auto &e : edges) {
    getid(e.fr);
    getid(e.sc);
  }
  getid(S);
  int M = id.size();
  vector<vector<int>> g(M), gu(M);
  vector<int> indeg(M, 0);
  for (auto &e : edges) {
    int u = id[e.fr], v = id[e.sc];
    g[u].pb(v);
    ++indeg[v];
    gu[u].pb(v);
    gu[v].pb(u);
  }
  vector<char> seen(M, 0);
  ll extra = 0;
  int s_id = id[S];
  for (int i = 0; i < M; ++i) if (!seen[i]) {
    vector<int> comp;
    queue<int> q;
    seen[i] = 1;
    q.push(i);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      comp.pb(u);
      for (int v : gu[u]) if (!seen[v]) {
        seen[v] = 1;
        q.push(v);
      }
    }
    ll local_edges = 0;
    for (int u : comp) local_edges += g[u].size();
    if (local_edges == 0) continue;
    unordered_map<int, int> local_indeg;
    local_indeg.reserve(comp.size()*2);
    for (int u : comp) local_indeg[u] = 0;
    for (int u : comp) for (int v : g[u]) {
      if (local_indeg.find(v) != local_indeg.end()) ++local_indeg[v];
    }
    queue<int> qq;
    for (auto &p : local_indeg) if (p.sc == 0) qq.push(p.fr);
    int cnt = 0;
    while (!qq.empty()) {
      int u = qq.front();
      qq.pop();
      ++cnt;
      for (int v : g[u]) {
        auto it = local_indeg.find(v);
        if (it == local_indeg.end()) continue;
        if (--(it->sc) == 0) qq.push(it->fr);
      }
    }
    bool has_cycle = (cnt != local_indeg.size());
    if (has_cycle) {
      bool containss = 0;
      for (int u : comp) if (u == s_id) {
        containss = 1;
        break;
      }
      if (!containss) ++extra;
    }
  }
  cout << E + extra;
}