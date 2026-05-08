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

ll n, c, a[MAXN];
deque<pll> q;
ll dp[MAXN];

inline ld intersect(ll a, ll b, ll c, ll d) { return (ld)(d - b) / (a - c); }

inline ll f(pll x, ll y) { return x.fi * y + x.se; }

void ins(ll m, ll c) {
  while (q.size() > 1) {
    ll s = q.size();
    if (intersect(m, c, q[s - 1].fi, q[s - 1].se) <=
        intersect(m, c, q[s - 2].fi, q[s - 2].se))
      q.pop_back();
    else
      break;
  }
  q.push_back({m, c});
}

ll query(ll x) {
  while (q.size() > 1) {
    if (f(q[0], x) < f(q[1], x))
      q.pop_front();
    else
      break;
  }
  return f(q[0], x);
}

int main() {
  if (fopen(name ".inp", "r")) {
    freopen(name ".inp", "r", stdin);
    freopen(name ".out", "w", stdout);
  }

  ios_base::sync_with_stdio(0);
  cin.tie(0);

  cin >> n >> c;
  for (ll i = 0; i < n; i++)
    cin >> a[i];
  fill_n(dp, n + 1, LLONG_MAX);
  dp[1] = 0, ins(2 * a[0], -(a[0] * a[0]));
  for (ll i = 2; i <= n; i++) {
    dp[i] = -query(a[i - 1]) + a[i - 1] * a[i - 1] + c;
    ins(2 * a[i - 1], -(dp[i] + a[i - 1] * a[i - 1]));
  }
  cout << dp[n];
}
