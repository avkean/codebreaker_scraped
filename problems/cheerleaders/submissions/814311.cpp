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
const ll MAXN = 1e6 + 10;
const ll mod = 1e9 + 7;

struct person {
  ll w, s, h;
} a[MAXN];

ll n, dp[MAXN], s;

int main() {
  if (fopen(name ".inp", "r")) {
    freopen(name ".inp", "r", stdin);
    freopen(name ".out", "w", stdout);
  }
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  cin >> n;
  for (ll i = 0; i < n; i++) {
    cin >> a[i].w >> a[i].s >> a[i].h;
    s += a[i].w;
  }
  sort(a, a + n, [](person &a, person &b) { return a.w + a.s < b.w + b.s; });
  fill(dp, dp + s + 1, LLONG_MIN);
  dp[0] = 0;
  for (ll i = 0; i < n; i++) {
    for (ll j = a[i].s; j >= 0; j--)
      dp[j + a[i].w] = max(dp[j + a[i].w], dp[j] + a[i].h);
  }

  cout << *max_element(dp, dp + s + 1);
  return 0;
}
