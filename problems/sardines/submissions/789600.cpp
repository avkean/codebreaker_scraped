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
const ll MAXN = 3e5 + 10;
const ll mod = 1e9 + 7;

ll n, k, q, a[MAXN], pre[MAXN], s[MAXN], e[MAXN], dp[MAXN];
umll m;

int main() {
  if (fopen(name ".inp", "r")) {
    freopen(name ".inp", "r", stdin);
    freopen(name ".out", "w", stdout);
  }
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  cin >> n >> k;
  memset(pre, -1, sizeof(pre));
  fill(e, e + n + 10, LLONG_MAX);

  m[0] = 0;
  for (ll i = 1; i <= n; i++) {
    cin >> a[i];
    a[i] -= k;
    s[i] = s[i - 1] + a[i];
    if (m.count(s[i]))
      pre[i] = m[s[i]];
    m[s[i]] = i;
  }
  for (ll i = 1; i <= n; i++) {
    dp[i] = dp[i - 1];
    if (pre[i] != -1) {
      dp[i] = max(dp[i], dp[pre[i]] + (i - pre[i]));
    }
  }

  cout << dp[n];
}
