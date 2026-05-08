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

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vc<int> r(m+1), s(m+1), y(m+1);
  rep(i, 1, m+1) cin >> r[i];
  rep(i, 1, m+1) cin >> s[i];
  rep(i, 1, m+1) cin >> y[i];
  vc<int> dp(n+1, -1), ndp(n+1, -1);
  dp[0] = LLONG_MAX;
  rep(j, 1, m+1) {
    ndp = dp;
    int lb = max(0ll, s[j] - y[j]);
    int ub = min(n, s[j]) + y[j];
    for (int k = lb; k <= ub; ++k) {
      int tr = r[j] - abs(s[j]-k);
      for (int i = k; i <= n; ++i) if (dp[i-k] >= 0) mxto(ndp[i], min(dp[i-k], tr));
    }
    swap(dp, ndp);
  }
  if (dp[n] >= 0) cout << dp[n];
  else cout << "just cry lah!";
}