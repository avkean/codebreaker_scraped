#include <bits/stdc++.h>
using namespace std;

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

struct P {
  ll x, y;
  bool operator<(P const &o) const { return x < o.x || (x == o.x && y < o.y); }
  bool operator==(P const &o) const { return x == o.x && y == o.y; }
};

ll cross(const P &a, const P &b, const P &c) {
  return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

vector<P> convex_hull(vector<P> a) {
  int n = a.size();
  if (n <= 1) return a;
  sort(a.begin(), a.end());
  vector<P> lower, upper;
  for (int i = 0; i < n; ++i) {
    while (lower.size() >= 2 && cross(lower[lower.size()-2], lower.back(), a[i]) <= 0) lower.ppb();
    lower.pb(a[i]);
  }
  for (int i = n-1; i >= 0; --i) {
    while (upper.size() >= 2 && cross(upper[upper.size()-2], upper.back(), a[i]) <= 0) upper.ppb();
    upper.pb(a[i]);
  }
  lower.ppb();
  upper.ppb();
  lower.insert(lower.end(), upper.begin(), upper.end());
  if (lower.empty() && !a.empty()) lower.pb(a[0]);
  return lower;
}

bool point_on_segment(const P &a, const P &b, const P &p) {
  if (cross(a, b, p) != 0) return 0;
  return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool point_in_convex_polygon(const vector<P> &poly, const P &pt) {
  int k = poly.size();
  if (k == 0) return 0;
  if (k == 1) return poly[0] == pt;
  if (k == 2) return point_on_segment(poly[0], poly[1], pt);
  ll area2 = 0;
  for (int i = 0; i < k; ++i) {
    int j = (i+1) % k;
    area2 += poly[i].x * poly[j].y - poly[i].y * poly[j].x;
  }
  bool ccw = area2 > 0;
  for (int i = 0; i < k; ++i) {
    int j = (i+1) % k;
    ll cr = cross(poly[i], poly[j], pt);
    if (cr == 0) {
      if (point_on_segment(poly[i], poly[j], pt)) return 1;
    }
    if (ccw) {
      if (cr < 0) return 0;
    } else {
      if (cr > 0) return 0;
    }
  }
  return 1;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vector<P> base(n);
  for (int i = 0; i < n; ++i) cin >> base[i].x >> base[i].y;
  vector<P> queries(m);
  for (int j = 0; j < m; ++j) cin >> queries[j].x >> queries[j].y;
  vector<P> hull = convex_hull(base);
  string ans;
  ans.reserve(m);
  for (int j = 0; j < m; ++j) {
    bool ok = point_in_convex_polygon(hull, queries[j]);
    ans.pb(ok ? '1' : '0');
  }
  cout << ans << '\n';
}