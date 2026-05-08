#include "bits/stdc++.h"
using namespace std;

// DEFINES
#define ll long long
#define str string
#define ld long double
#define ull unsigned ll
#define pll pair<ll, ll>
#define vll vector<ll>
#define sll set<ll>
#define mll map<ll, ll>
#define usll unordered_set<ll>
#define umll unordered_map<ll, ll>
#define pq priority_queue

#define fi first
#define se second
#define pb push_back
#define mp make_pair
#define all(x) (x).begin(), (x).end()
#define name "test"

// CONSTANTS
const ll MAXN = 2e6 + 10;
const ll mod = 1e9 + 7;

ll n, x, m, c, k;
struct Line {
  mutable ll k, m, p;
  bool operator<(const Line &o) const { return k < o.k; }
  bool operator<(ll x) const { return p < x; }
};
struct LineContainer : multiset<Line, less<>> {
  // for doubles, use inf = 1/.0, div(a,b) = a / b
  const ull inf = 5e18; // implement this
  ll div(ll a, ll b) {  // floored division
    return a / b - ((a ^ b) < 0 && a % b);
  }
  bool isect(iterator x, iterator y) {
    if (y == end())
      return x->p = inf, 0;
    if (x->k == y->k)
      x->p = x->m > y->m ? inf : -inf;
    else
      x->p = div(y->m - x->m, x->k - y->k);
    return x->p >= y->p;
  }
  void add(ll k, ll m) { // insert y = kx + m
    auto z = insert({k, m, 0}), y = z++, x = y;
    while (isect(y, z))
      z = erase(z);
    if (x != begin() && isect(--x, y))
      isect(x, y = erase(y));
    while ((y = x) != begin() && (--x)->p >= y->p)
      isect(x, erase(y));
  }
  ll query(ll x) { // max query
    assert(!empty());
    auto l = *lower_bound(x);
    return l.k * x + l.m;
  }
};

LineContainer hull;

int main() {
  if (fopen(name ".inp", "r")) {
    freopen(name ".inp", "r", stdin);
    freopen(name ".out", "w", stdout);
  }

  ios_base::sync_with_stdio(0);
  cin.tie(0);

  cin >> n;
  while (n--) {
    cin >> x;
    if (x == 1)
      cin >> m >> c, hull.add(m, c);
    else
      cin >> k, cout << hull.query(k) << '\n';
  }
}
