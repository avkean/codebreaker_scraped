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

static const ll INF = (ll)4e18;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M;
  ll T;
  cin >> N >> M >> T;
  vector<vector<pair<int, ll>>> adj(N+1);
  vector<int> indeg(N+1, 0);
  for (int i = 0; i < M; ++i) {
    int u, v;
    ll w;
    cin >> u >> v >> w;
    adj[u].pb({v, w});
    indeg[v]++;
  }
  queue<int> q;
  for (int i = 1; i <= N; ++i) if (indeg[i] == 0) q.push(i);
  vector<int> topo;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    topo.pb(u);
    for (auto &e : adj[u]) if (--indeg[e.fr] == 0) q.push(e.fr);
  }
  vector<vector<ll>> dp(N+1, vector<ll>(N+1, INF));
  vector<vector<int>> parent(N+1, vector<int>(N+1, -1));
  dp[1][1] = 0;
  for (int u : topo) {
    for (int k = 1; k <= N; ++k) {
      if (dp[u][k] == INF) continue;
      for (auto &edge : adj[u]) {
        int v = edge.fr;
        ll w = edge.sc;
        if (dp[u][k] + w < dp[v][k+1]) {
          dp[v][k+1] = dp[u][k] + w;
          parent[v][k+1] = u;
        }
      }
    }
  }
  int bestK = 0;
  for (int k = 1; k <= N; ++k) {
    if (dp[N][k] <= T) bestK = k;
  }
  cout << bestK << '\n';
  vector<int> path;
  int cur = N, k = bestK;
  while (cur != -1 && k > 0) {
    path.pb(cur);
    cur = parent[cur][k];
    k--;
  }
  reverse(path.begin(), path.end());
  for (int v : path) cout << v << ' ';
}