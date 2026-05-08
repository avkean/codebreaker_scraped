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
#define fr first
#define sc second
#define ii pair<int, int>
#define iii tuple<int, int, int>
#define vc vector
#define sz(a) a.size()
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

template<typename T>
using vv = vc<vc<T>>;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MOD = 998244353;

struct Fenwick {
  int n;
  vc<int> bit;
  Fenwick(int n = 0): n(n), bit(n+1, 0) {}
  void add(int idx, int val) {
    while (idx <= n) {
      bit[idx] += val;
      if (bit[idx] >= MOD) bit[idx] -= MOD;
      idx += idx & -idx;
    }
  }
  int sum(int idx) {
    int r = 0;
    while (idx > 0) {
      r += bit[idx];
      if (r >= MOD) r -= MOD;
      idx -= idx & -idx;
    }
    return r;
  }
  int range_sum(int l, int r) {
    if (r < l) return 0;
    int res = (sum(r) - sum(l-1)) % MOD;
    if (res < 0) res += MOD;
    return res;
  }
};

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vc<int> a(n);
  rep(i, 0, n) cin >> a[i];
  vc<int> vals = a;
  sort(all(vals));
  vals.erase(unique(all(vals)), vals.end());
  int m = sz(vals);
  vc<int> idx(n);
  rep(i, 0, n) idx[i] = lower_bound(all(vals), a[i]) - vals.begin() + 1;
  vc<Fenwick> bit(6, Fenwick(m));
  int ans = 0;
  rep(i, 0, n) {
    int dp[6] = {0};
    dp[1] = 1;
    rep(k, 5, 1) dp[k] = bit[k-1].range_sum(1, idx[i]-1);
    rep(k, 1, 6) if (dp[k]) bit[k].add(idx[i], dp[k]);
    ans += dp[5];
    if (ans >= MOD) ans -= MOD;
  }
  cout << ans % MOD;
}