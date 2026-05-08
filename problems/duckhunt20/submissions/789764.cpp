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
  int k = 0;
  while ((1 << k) < n) ++k;
  vector<ll> a(n);
  for (int i = 0; i < n; ++i) cin >> a[i];
  vector<vector<ll>> suma(k+1);
  for (int t = 0; t <= k; ++t) suma[t].assign(n>>t, 0);
  vector<vector<vector<ll>>> sb(k+1);
  for (int t = 1; t <= k; ++t) sb[t].assign(n>>t, vector<ll>(t, 0));
  for (int i = 0; i < n; ++i) suma[0][i] = a[i];
  for (int t = 1; t <= k; ++t) {
    int blocks = n>>t;
    for (int b = 0; b < blocks; ++b) {
      int left = 2*b, right = 2*b+1;
      suma[t][b] = suma[t-1][left] + suma[t-1][right];
      if (t-1 >= 1) {
        for (int bit = 0; bit < t-1; ++bit) {
          sb[t][b][bit] = sb[t-1][left][bit] + sb[t-1][right][bit];
        }
      }
      sb[t][b][t-1] = suma[t-1][right];
    }
  }
  auto update_point = [&](int orig_idx, ll nv) {
    ll delta = nv - a[orig_idx];
    if (delta == 0) { return; }
    a[orig_idx] = nv;
    for (int t = 0; t <= k; ++t) {
      int b = orig_idx >> t;
      suma[t][b] += delta;
      if (t >= 1) {
        int offset = orig_idx & ((1<<t) - 1);
        for (int bit = 0; bit < t; ++bit) {
          if ((offset >> bit) & 1) sb[t][b][bit] += delta;
        }
      }
    }
  };
  auto decompose_range = [&](int l, int r) {
    vector<pair<int, int>> res;
    int cur = l;
    while (cur <= r) {
      int tz;
      if (cur == 0) tz = k;
      else tz = __builtin_ctz((unsigned)cur);
      while (tz > k) --tz;
      while ((cur + (1<<tz) - 1) > r) --tz;
      res.pb({cur, tz});
      cur += (1 << tz);
    }
    return res;
  };
  ll rev = 0;
  while (q--) {
    int T;
    cin >> T;
    if (T == 1) {
      int x;
      cin >> x;
      rev ^= x;
    } else if (T == 2) {
      int x, y;
      cin >> x >> y;
      ll ans = 0;
      auto blocks = decompose_range(x, y);
      for (auto &pr : blocks) {
        int start = pr.fr, t = pr.sc;
        int bc = start >> t;
        int bo = (bc ^ (int)(rev >> t));
        ans += suma[t][bo];
      }
      cout << ans << '\n';
    } else if (T == 3) {
      int x, y;
      cin >> x >> y;
      ll ans = 0;
      int cb = 0;
      auto blocks = decompose_range(x, y);
      for (auto &pr : blocks) {
        int start = pr.fr, t = pr.sc;
        int bc = start >> t;
        int bo = (bc ^ (int)(rev >> t));
        ll bs = suma[t][bo];
        if (t == 0) {
          ans += (ll)(cb + 1) * bs;
          cb++;
          continue;
        }
        ll t0 = 0;
        for (int bit = 0; bit < t; ++bit) {
          t0 += ((1ll << bit) * (sb[t][bo][bit]));
        }
        int rl = (int)(rev & ((1 << t) - 1));
        ll sbwr = 0;
        for (int bit = 0; bit < t; ++bit) {
          if ((rl >> bit) & 1) {
            sbwr += ((1ll << bit) * (sb[t][bo][bit]));
          }
        }
        ll s = t0 + (ll)rl * bs - 2ll * sbwr;
        ans += (ll)(cb + 1) * bs + s;
        cb += (1<<t);
      }
      cout << ans << '\n';
    } else if (T == 4) {
      int x;
      ll y;
      cin >> x >> y;
      int oi = x ^ (int)rev;
      update_point(oi, y);
    }
  }
}