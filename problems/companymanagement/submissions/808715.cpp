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

const ll MOD = 1e9+7;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int tc;
  cin >> tc;
  ll total_ans = 0;
  while (tc--) {
    int n;
    ll m;
    cin >> n >> m;
    vector<int> parent(n+1, 0);
    for (int i = 2; i <= n; ++i) cin >> parent[i];
    vector<ll> k(n+1);
    for (int i = 1; i <= n; ++i) cin >> k[i];
    vector<vector<int>> children(n+1);
    for (int i = 2; i <= n; ++i) children[parent[i]].pb(i);
    vector<ll> sub(n+1, 0), best(n+1, 0);
    for (int u = n; u >= 1; --u) {
      ll s = k[u], sbc = 0;
      for (int c : children[u]) {
        s += (sub[c] - k[c]);
        sbc += best[c];
      }
      sub[u] = s;
      ll curbest = max(sub[u], sbc);
      mxto(curbest, 0ll);
      best[u] = curbest;
    }
    ll add = ((m % MOD) * (best[1] % MOD)) % MOD;
    total_ans = (total_ans + add) % MOD;
  }
  cout << (total_ans % MOD + MOD) % MOD;
}