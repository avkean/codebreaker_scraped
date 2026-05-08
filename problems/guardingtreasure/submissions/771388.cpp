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
  int n, k;
  cin >> n >> k;
  vc<int> a(n);
  rep(i, 0, n) cin >> a[i];
  int lo = 1, hi = 1e18, ans = 0;
  while (lo <= hi) {
    int mid = lo + (hi-lo) / 2;
    int needed = 0;
    rep(i, 0, n) {
      needed += max(0ll, (mid+a[i]-1)/a[i]-1);
      if (needed > k) break;
    }
    if (needed <= k) {
      ans = mid;
      lo = mid+1;
    } else hi = mid-1;
  }
  cout << ans;
}