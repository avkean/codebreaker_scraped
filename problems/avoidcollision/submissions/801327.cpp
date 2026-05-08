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

const ll INF = (ll)4e18;
const ll MOD = 1e9+7;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M;
  cin >> N >> M;
  int S, T;
  cin >> S >> T;
  --S; --T;
  vector<vector<pair<int, ll>>> g(N);
  vector<int> U(M), V(M);
  vector<ll> W(M);
  for (int i = 0; i < M; ++i) {
    cin >> U[i] >> V[i] >> W[i];
    --U[i]; --V[i];
    g[U[i]].pb({V[i], W[i]});
    g[V[i]].pb({U[i], W[i]});
  }
  auto dijkstra = [&](int src) {
    vector<ll> dist(N, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();
      if (d != dist[u]) continue;
      for (auto [v, w] : g[u]) {
        if (dist[v] > d + w) {
          dist[v] = d + w;
          pq.push({dist[v], v});
        }
      }
    }
    return dist;
  };
  vector<ll> distS = dijkstra(S);
  vector<ll> distT = dijkstra(T);
  ll D = distS[T];
  vector<int> order(N);
  iota(order.begin(), order.end(), 0);
  sort(order.begin(), order.end(), [&](int a, int b) {
    return distS[a] < distS[b];
  });
  vector<ll> waysS(N, 0), waysT(N, 0);
  waysS[S] = 1;
  for (int u : order) {
    if (distS[u] == INF) continue;
    for (auto [v, w] : g[u]) {
      if (distS[v] == distS[u] + w) {
        waysS[v] = (waysS[v] + waysS[u]) % MOD;
      }
    }
  }
  sort(order.begin(), order.end(), [&](int a, int b) {
    return distT[a] < distT[b];
  });
  waysT[T] = 1;
  for (int u : order) {
    if (distT[u] == INF) continue;
    for (auto [v, w] : g[u]) {
      if (distT[v] == distT[u] + w) {
        waysT[v] = (waysT[v] + waysT[u]) % MOD;
      }
    }
  }
  ll ans = (waysS[T] * waysT[S]) % MOD;
  if (D % 2 == 0) {
    for (int v = 0; v < N; ++v) {
      if (distS[v] == distT[v] && distS[v] * 2 == D) {
        ll x = waysS[v] * waysT[v] % MOD;
        ll sub = x * x % MOD;
        ans = (ans - sub + MOD) % MOD;
      }
    }
  }
  for (int i = 0; i < M; ++i) {
    int u = U[i], v = V[i];
    ll w = W[i];
    if (distS[u] + w + distT[v] == D) {
      if (2 * distS[u] < D && 2 * (distS[u] + w) > D) {
        ll x = waysS[u] * waysT[v] % MOD;
        ll sub = x * x % MOD;
        ans = (ans - sub + MOD) % MOD;
      }
    }
    if (distS[v] + w + distT[u] == D) {
      if (2 * distS[v] < D && 2 * (distS[v] + w) > D) {
        ll x = waysS[v] * waysT[u] % MOD;
        ll sub = x * x % MOD;
        ans = (ans - sub + MOD) % MOD;
      }
    }
  }
  cout << ans % MOD;
}