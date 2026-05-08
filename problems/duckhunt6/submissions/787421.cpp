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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, q;
  cin >> n >> q;
  vector<int> parent(n+1, 0);
  for (int i = 2; i <= n; ++i) cin >> parent[i];
  vector<vector<int>> children(n+1);
  for (int i = 2; i <= n; ++i) children[parent[i]].pb(i);
  vector<int> order;
  order.reserve(n);
  vector<int> st;
  st.pb(1);
  while (!st.empty()) {
    int u = st.back();
    st.ppb();
    order.pb(u);
    for (int v : children[u]) st.pb(v);
  }
  reverse(order.begin(), order.end());
  vector<int> sz(n+1, 0), heavy(n+1, 0);
  for (int u : order) {
    sz[u] = 1;
    int best = 0, best_sz = 0;
    for (int v : children[u]) {
      sz[u] += sz[v];
      if (sz[v] > best_sz) {
        best_sz = sz[v];
        best = v;
      }
    }
    heavy[u] = best;
  }
  int LOG = 1;
  while ((1 << LOG) <= n) ++LOG;
  vector<vector<int>> jump(LOG, vector<int>(n+1, 0));
  for (int i = 1; i <= n; ++i) jump[0][i] = heavy[i];
  for (int k = 1; k < LOG; ++k) {
    for (int i = 1; i <= n; ++i) {
      int mid = jump[k-1][i];
      jump[k][i] = mid ? jump[k-1][mid] : 0;
    }
  }
  for (int x = 1; x <= q; ++x) {
    int s = sz[x];
    int half = s / 2;
    int curr = x;
    for (int k = LOG-1; k >= 0; --k) {
      int nxt = jump[k][curr];
      if (nxt != 0 && sz[nxt] > half) curr = nxt;
    }
    vector<int> ans;
    ans.pb(curr);
    if (heavy[curr] != 0 && sz[heavy[curr]] * 2 == s) ans.pb(heavy[curr]);
    sort(ans.begin(), ans.end());
    cout << ans.size() << '\n';
    for (int i = 0; i < ans.size(); ++i) cout << ans[i] << ' ';
    cout << '\n';
  }
}