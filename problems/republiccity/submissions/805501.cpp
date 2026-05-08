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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N, M, K, S;
  cin >> N >> M >> K >> S;
  vector<int> supply(N+1);
  for (int i = 1; i <= N; ++i) {
    cin >> supply[i];
    supply[i]--;
  }
  vector<vector<pair<int, int>>> adj(N+1);
  for (int i = 0; i < M; ++i) {
    int A, B, W;
    cin >> A >> B >> W;
    adj[A].pb({B, W});
    adj[B].pb({A, W});
  }
  vector<vector<ll>> dist(K, vector<ll>(N+1, INF));
  for (int t = 0; t < K; ++t) {
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    for (int i = 1; i <= N; ++i) {
      if (supply[i] == t) {
        dist[t][i] = 0;
        pq.push({0, i});
      }
    }
    while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();
      if (d != dist[t][u]) continue;
      for (auto [v, w] : adj[u]) {
        if (dist[t][v] > d + w) {
          dist[t][v] = d + w;
          pq.push({dist[t][v], v});
        }
      }
    }
  }
  for (int i = 1; i <= N; ++i) {
    vector<ll> vals;
    vals.reserve(K);
    for (int t = 0; t < K; ++t) vals.pb(dist[t][i]);
    nth_element(vals.begin(), vals.begin() + S, vals.end());
    ll ans = 0;
    for (int j = 0; j < S; ++j) ans += vals[j];
    cout << ans << '\n';
  }
}