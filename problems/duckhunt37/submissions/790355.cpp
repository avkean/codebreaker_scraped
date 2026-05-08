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
  int n;
  ll m;
  cin >> n >> m;
  vector<ll> a(n);
  for (int i = 0; i < n; ++i) cin >> a[i];
  int full = 1 << n;
  vector<pair<ll, ll>> dp(full, {LLONG_MAX, LLONG_MAX});
  dp[0] = {1, 0};
  for (int mask = 1; mask < full; ++mask) {
    for (int i = 0; i < n; ++i) {
      if (mask & (1 << i)) {
        int prev = mask ^ (1 << i);
        auto [days, used] = dp[prev];
        pair<ll, ll> cand;
        if (used + a[i] <= m) cand = {days, used + a[i]};
        else cand = {days+1, a[i]};
        if (cand < dp[mask]) dp[mask] = cand;
      }
    }
  }
  cout << dp[full-1].fr;
}