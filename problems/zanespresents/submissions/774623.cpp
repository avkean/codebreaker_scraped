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

using i128 = __int128_t;

struct Line {
  int m, b;
  Line() {}
  Line (int _m, int _b): m(_m), b(_b) {}
  int eval(int x) const {
    return (int)((i128)m*x+b);
  }
};

bool bad(const Line &l1, const Line &l2, const Line &l3) {
  i128 left = (i128)(l2.b - l1.b) * (l2.m - l3.m);
  i128 right = (i128)(l3.b - l2.b) * (l1.m - l2.m);
  return left >= right;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, c;
  cin >> n >> c;
  vc<int> a(n+1);
  rep(i, 1, n+1) cin >> a[i];
  vc<int> dp(n+1, 0);
  deque<Line> dq;
  {
    int m = -2ll*a[1];
    int b = dp[0] + a[1] * a[1];
    dq.pb({m, b});
  }
  rep(i, 1, n+1) {
    while (sz(dq) > 1 && dq[0].eval(a[i]) >= dq[1].eval(a[i])) dq.ppf();
    int best = dq.front().eval(a[i]);
    dp[i] = a[i] * a[i] + c + best;
    if (i+1 <= n) {
      Line nl(-2ll * a[i+1], dp[i] + a[i+1] * a[i+1]);
      while (sz(dq) > 1 && bad(dq[sz(dq)-2], dq[sz(dq)-1], nl)) dq.ppb();
      dq.pb(nl);
    }
  }
  cout << dp[n];
}