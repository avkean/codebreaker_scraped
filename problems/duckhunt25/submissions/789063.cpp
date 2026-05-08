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

const int MAXN = 2505;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  bool e = 1;
  vector<vector<ll>> a(MAXN, vector<ll>(MAXN)), b(MAXN, vector<ll>(MAXN));
  for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) cin >> a[i][j];
  for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) cin >> b[i][j], e &= (a[i][j] == b[i][j]);
  if (e) {
    cout << 0;
    return 0;
  }
  map<vector<ll>, vector<ll>> where;
  for (int i = 0; i < n; ++i) where[b[i]].pb(i);
  vector<ll> pos(n);
  for (int i = n-1; i >= 0; --i) {
    if (where[a[i]].empty()) {
      cout << -1;
      return 0;
    }
    pos[where[a[i]].back()] = i;
    where[a[i]].ppb();
  }
  vector<vector<ll>> effect(MAXN, vector<ll>(MAXN, 0));
  vector<ll> bad(MAXN, 0);
  for (int i = 0; i < n-1; ++i) {
    for (int j = 0; j < m; ++j) {
      if (b[i][j] < b[i+1][j]) effect[i][j] = 1;
      else if (b[i][j] > b[i+1][j]) {
        effect[i][j] = -1;
        bad[j]++;
      } else effect[i][j] = 0;
    }
  }
  vector<bool> used(MAXN, 0), resolved(MAXN, 0);
  vector<ll> ans;
  while (1) {
    bool pick = 1;
    for (int j = 0; j < m; ++j) {
      if (used[j] || bad[j] != 0) continue;
      for (int i = 0; i < n-1; ++i) {
        if (effect[i][j] == 1) {
          if (resolved[i]) continue;
          for (int k = 0; k < m; ++k) if (effect[i][k] == -1) bad[k]--;
          resolved[i] = 1;
        }
      }
      ans.pb(j);
      pick = 0;
      used[j] = 1;
      break;
    }
    if (pick) break;
  }
  for (int i = 0; i < n-1; ++i) {
    if (pos[i] < pos[i+1]) resolved[i] = 1;
    if (resolved[i] != 1) {
      cout << -1;
      return 0;
    }
  }
  reverse(ans.begin(), ans.end());
  cout << ans.size() << '\n';
  for (int x : ans) cout << x+1 << ' ';
}