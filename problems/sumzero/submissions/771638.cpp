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
const ll MAXN = 5e5 + 10;
const ll mod = 1e9 + 7;

ll n, a[MAXN], s[MAXN], pre[MAXN], e[MAXN], par[20][MAXN], q;
mll m;

int main() {
  if (fopen(name ".inp", "r")) {
    freopen(name ".inp", "r", stdin);
    freopen(name ".out", "w", stdout);
  }
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  cin >> n;
  memset(pre, -1, sizeof(pre));
  fill(e, e + n + 10, LLONG_MAX);

  for (ll i = 0; i < 20; i++) {
    for (ll j = 0; j < MAXN; j++) {
      par[i][j] = LLONG_MAX;
    }
  }

  m[0] = 0;
  for (ll i = 1; i <= n; i++) {
    cin >> a[i];
    s[i] = s[i - 1] + a[i];
    if (m.count(s[i]))
      pre[i] = m[s[i]];
    m[s[i]] = i;
  }
  for (ll i = 1; i <= n; i++) {
    if (pre[i] != -1) {
      e[pre[i] + 1] = min(e[pre[i] + 1], i);
    }
  }

  for (ll i = n; i >= 1; i--)
    e[i] = min(e[i], e[i + 1]);

  for (ll i = 1; i <= n; i++) {
    ll ne = e[i] == LLONG_MAX ? n + 2 : e[i] + 1;
    par[0][i] = ne;
  }

  for (ll i = 1; i < 20; i++)
    for (ll j = 1; j <= n; j++)
      par[i][j] = par[i - 1][par[i - 1][j]];

  cin >> q;
  while (q--) {
    ll l, r;
    cin >> l >> r;
    ll pos = l, ans = 0;
    for (ll i = 19; i >= 0; i--) {
      if (par[i][pos] <= r + 1) {
        ans += (1 << i);
        pos = par[i][pos];
      }
    }

    cout << ans << '\n';
  }
}
