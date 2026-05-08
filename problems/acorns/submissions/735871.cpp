#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef deque<int> dqi;
typedef pair<ll, ll> pll;

#define ppf pop_front
#define pf push_front
#define pb push_back
#define eb emplace_back
#define fr first
#define sc second
#define all(a) a.begin(), a.end()
#define sr(a) sort(all(a))
#define sz(a) a.size()
#define rep(x, a, b) for(auto x=a;(a<b?x<b:x>b);(a<b?x++:x--))
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)

const ld BIG = 1e18L;
const ld EPS = 1e-12L;

struct Sapling {
    ll a, b;
};

ld intersect(ld m1, ld c1, ld m2, ld c2) {
    return (c2-c1)/(m1-m2);
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vector<Sapling> v(n);
  rep(i, 0, n) cin >> v[i].a >> v[i].b;
  struct Line { ll m, c, start, id; };
  vector<Line> lines;
  rep(i, 0, n) lines.pb({v[i].b, -v[i].a*v[i].b, v[i].a, i});
  sort(all(lines), [](auto &x, auto &y) {
    if (x.m != y.m) return x.m < y.m;
    return x.c > y.c;
  });
  vector<Line> hull;
  vi good(n, 0);
  for (auto ln : lines) {
    if (sz(hull) && hull.back().m == ln.m) continue;
    while (sz(hull) >= 2) {
        auto l1 = hull[sz(hull)-2];
        auto l2 = hull[sz(hull)-1];
        ld x1 = intersect(l1.m, l1.c, l2.m, l2.c);
        ld x2 = intersect(l2.m, l2.c, ln.m, ln.c);
        if (x1 >= x2) hull.pop_back();
        else break;
    }
    hull.pb(ln);
  }
  rep(i, 0, sz(hull)) {
    ld L = -BIG, R = BIG;
    if (i > 0) {
        auto &p = hull[i-1];
        auto &q = hull[i];
        L = intersect((ld)p.m, (ld)p.c, (ld)q.m, (ld)q.c);
    }
    if (i+1 < sz(hull)) {
        auto &q = hull[i];
        auto &r = hull[i+1];
        R = intersect((ld)q.m, (ld)q.c, (ld)r.m, (ld)r.c);
    }
    ll ceilL;
    if (L < -BIG/2) {
        ceilL = 1;
    } else {
        ceilL = (ll)ceill(L-EPS);
        if (ceilL < 1) ceilL = 1;
    }
    ll x0 = max(ceilL, (ll)hull[i].start);
    if (x0 < 1) x0 = 1;
    bool isGood = 0;
    if (R > BIG/2) isGood = 1;
    else if ((ld)x0 < R-EPS) isGood = 1;
    if (isGood) good[hull[i].id] = 1;
  }
  int bad = 0;
  rep(i, 0, n) if (!good[i]) bad++;
  cout << bad;
}