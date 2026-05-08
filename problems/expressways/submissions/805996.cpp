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
  int N, R, E;
  cin >> N >> R >> E;
  vector<vector<pair<int, ll>>> adj(N);
  for (int i = 0; i < R; ++i) {
    int a, b;
    ll t;
    cin >> a >> b >> t;
    adj[a].pb({b, t});
    adj[b].pb({a, t});
  }
  vector<pair<ll, int>> express(E);
  for (int i = 0; i < E; ++i) {
    int c;
    ll s;
    cin >> c >> s;
    express[i] = {s, c};
  }
  vector<ll> best(N, INF);
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
  best[0] = 0;
  pq.push({0, 0});
  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d != best[u]) continue;
    for (auto [v, w] : adj[u]) {
      if (d + w < best[v]) {
        best[v] = d + w;
        pq.push({best[v], v});
      }
    }
  }
  sort(express.begin(), express.end());
  int useful = 0;
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq2;
  for (auto [s, c] : express) {
    if (s < best[c]) {
      useful++;
      best[c] = s;
      pq2.push({s, c});
      while (!pq2.empty()) {
        auto [d, u] = pq2.top();
        pq2.pop();
        if (d != best[u]) continue;
        for (auto [v, w] : adj[u]) {
          if (d + w < best[v]) {
            best[v] = d + w;
            pq2.push({best[v], v});
          }
        }
      }
    }
  }
  cout << E - useful;
}