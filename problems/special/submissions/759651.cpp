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

void getMask(int x, int &mask) {
  mask = 0;
  if (x == 0) {
    mask |= 1 << 0;
    return;
  }
  while (x > 0) {
    mask |= 1 << (x % 10);
    x /= 10;
  }
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  static int best[10] = {};
  int ans = 0;
  rep(i, 0, n) {
    int x;
    cin >> x;
    int mask;
    getMask(x, mask);
    int cur = 0;
    rep(d, 0, 10) {
      if (mask & (1 << d)) mxto(cur, best[d]);
    }
    cur++;
    rep(d, 0, 10) {
      if (mask & (1 << d)) mxto(best[d], cur);
    }
    mxto(ans, cur);
  }
  cout << n - ans;
}