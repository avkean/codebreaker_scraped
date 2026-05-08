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
  int m;
  i128 b;
  long double xleft;
  Line (int _m = 0, i128 _b = 0, long double _x = -1e30l): m(_m), b(_b), xleft(_x) {}
};

long double intersectx(const Line &l1, const Line &l2) {
  i128 numer128 = l2.b - l1.b;
  long double numer = (long double) numer128;
  long double denom = (long double) (l1.m - l2.m);
  return numer / denom;
}

string toStringi128(i128 x) {
  if (x == 0) return "0";
  bool neg = 0;
  if (x < 0) { neg = 1; x = -x; }
  string s;
  while (x > 0) {
    int digit = (int)(x % 10);
    s.pb('0' + digit);
    x /= 10;
  }
  if (neg) s.pb('-');
  reverse(all(s));
  return s;
}

int32_t main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int N;
  cin >> N;
  vc<ii> v(N);
  rep(i, 0, N) cin >> v[i].fr >> v[i].sc;
  sort(all(v), [](const ii &a, const ii &b) {
    if (a.fr != b.fr) return a.fr < b.fr;
    return a.sc < b.sc;
  });
  vc<ii> w;
  w.reserve(N);
  for (auto &p : v) {
    while (sz(w) && w.back().sc <= p.sc) w.ppb();
    w.pb(p);
  }
  int M = sz(w);
  vc<i128> dp(M+1);
  dp[0] = 0;
  vc<Line> hull;
  hull.reserve(M);
  int ptr = 0;
  rep(i, 1, M+1) {
    int ai = w[i-1].fr;
    int bi = w[i-1].sc;
    int newm = bi;
    i128 newb = dp[i-1];
    while (sz(hull) && hull.back().m <= newm) {
      mnto(newb, hull.back().b);
      hull.ppb();
    }
    Line newline(newm, newb);
    while (sz(hull)) {
      long double x = intersectx(hull.back(), newline);
      if (x <= hull.back().xleft) hull.ppb();
      else {
        newline.xleft = x;
        break;
      }
    }
    if (!sz(hull)) newline.xleft = -1e30l;
    hull.pb(newline);
    if (ptr >= sz(hull)) ptr = sz(hull)-1;
    while (ptr+1 < sz(hull) && hull[ptr+1].xleft <= (long double)ai) ++ptr;
    i128 val = (i128)hull[ptr].m * (i128)ai + hull[ptr].b;
    dp[i] = val;
  }
  cout << toStringi128(dp[M]);
}