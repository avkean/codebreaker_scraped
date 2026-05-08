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
#define ef emplace_front
#define eb emplace_back
#define fr first
#define sc second
#define pq priority_queue
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define dq deque
#define umap unordered_map
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, e;
  cin >> n >> e;
  vc<int> deg(n+1, 0);
  vc<ii> edges;
  edges.reserve(e);
  rep(i, 0, e) {
    int u, v;
    cin >> u >> v;
    edges.eb(u, v);
    deg[u]++;
    deg[v]++;
  }
  vc<int> ord(n+1);
  iota(all(ord), 0);
  ord.erase(ord.begin());
  sort(all(ord), [&](int a, int b) {
    if (deg[a] != deg[b]) return deg[a] < deg[b];
    return a < b;
  });
  vc<int> rnk(n+1);
  rep(i, 0, n) rnk[ord[i]] = i;
  vv<int> adj(n+1);
  for (auto &e : edges) {
    int u = e.fr, v = e.sc;
    if (rnk[u] < rnk[v]) adj[u].pb(v);
    else adj[v].pb(u);
  }
  rep(i, 1, n+1) sort(all(adj[i]));
  int triangles = 0;
  rep(u, 1, n+1) {
    for (int v : adj[u]) {
      const auto &A = adj[u];
      const auto &B = adj[v];
      int i = 0, j = 0;
      while (i < sz(A) && j < sz(B)) {
        if (A[i] == B[j]) {
          triangles++;
          i++;
          j++;
        } else if (A[i] < B[j]) i++;
        else j++;
      }
    }
  }
  cout << triangles;
}