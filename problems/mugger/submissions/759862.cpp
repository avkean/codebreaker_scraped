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

struct Line {
  int m, b;
  int eval(int x) const { return m*x+b; }
};

long double intersect(const Line &a, const Line &b) {
  return (long double)(b.b - a.b) / (long double)(a.m - b.m);
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vc<int> pre(n), d(n);
  rep(i, 0, n) cin >> pre[i];
  rep(i, 0, n) cin >> d[i];
  vc<int> dp(n);
  deque<Line> hull;
  auto query = [&](int x) {
    while (sz(hull) >= 2 && hull[0].eval(x) <= hull[1].eval(x)) hull.ppf();
    return hull.front().eval(x);
  };
  auto addLine = [&](int m, int b) {
    Line L = {m, b};
    while (sz(hull) >= 2) {
      long double x1 = intersect(hull[sz(hull)-2], hull[sz(hull)-1]);
      long double x2 = intersect(hull[sz(hull)-1], L);
      if (x2 <= x1) hull.ppb();
      else break;
    }
    hull.pb(L);
  };
  dp[0] = max(0LL, pre[0]);
  addLine(2*d[0], dp[0]-d[0]*d[0]);
  int ans = dp[0];
  rep(i, 1, n) {
    dp[i] = pre[i];
    int best = query(d[i]);
    mxto(dp[i], pre[i]-d[i]*d[i]+best);
    addLine(2*d[i], dp[i]-d[i]*d[i]);
    mxto(ans, dp[i]);
  }
  cout << ans;
}