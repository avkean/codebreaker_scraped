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
const ll MAXN = 5e6 + 10;
const ll mod = 1e9 + 7;

ll n, k, a[MAXN], ans, maxl[MAXN], minr[MAXN];
bool lsorted[MAXN], rsorted[MAXN];
vector<pll> s;

bool check(ll l, ll r) {
  return lsorted[l - 1] && rsorted[r + 1] && (maxl[l - 1] < minr[r + 1]);
}

int main() {
  if (fopen(name ".inp", "r")) {
    freopen(name ".inp", "r", stdin);
    freopen(name ".out", "w", stdout);
  }

  ios_base::sync_with_stdio(0);
  cin.tie(0);

  fill_n(maxl, MAXN, -1);
  fill_n(minr, MAXN, LLONG_MAX);
  memset(lsorted, 1, sizeof(lsorted));
  memset(rsorted, 1, sizeof(rsorted));

  cin >> n >> k;
  for (ll i = 0; i < n; i++)
    cin >> a[i], s.pb({a[i], i});

  sort(all(s));

  ll last = -1;
  for (auto i : s) {
    if (i.se < last)
      lsorted[i.fi] = 0;

    maxl[i.fi] = max(maxl[i.fi], i.se);
    last = i.se;
  }

  for (ll i = 1; i <= k; i++)
    lsorted[i] &= lsorted[i - 1], maxl[i] = max(maxl[i], maxl[i - 1]);

  last = n;
  for (ll i = n - 1; i >= 0; i--) {
    auto j = s[i];
    if (j.se > last)
      rsorted[j.fi] = 0;
    minr[j.fi] = min(minr[j.fi], j.se);
    last = j.se;
  }
  for (ll i = k; i >= 0; i--)
    rsorted[i] &= rsorted[i + 1], minr[i] = min(minr[i], minr[i + 1]);

  for (ll l = 1; l <= k; l++) {
    ll tl = l, tr = k;
    while (tl <= tr) {
      ll mid = (tl + tr) / 2;
      if (check(l, mid)) {
        tr = mid - 1;
      } else
        tl = mid + 1;
    }
    ans += k - tl + 1;
  }

  cout << ans;
}
