#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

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

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, k;
  cin >> n >> k;
  vector<ll> a(n), b(n);
  for (int i = 0; i < n; ++i) cin >> a[i];
  for (int i = 0; i < n; ++i) cin >> b[i];
  vector<pair<ll, ll>> v;
  v.reserve(n);
  for (int i = 0; i < n; ++i) v.pb({b[i], a[i]});
  sort(v.begin(), v.end(), [](const pair<ll, ll> &x, const pair<ll, ll> &y) {
    if (x.fr != y.fr) return x.fr > y.fr;
    return x.sc < y.sc;
  });
  if (k == 0) {
    ll ans = 0;
    for (int i = 0; i < n; ++i) {
      ll gain = v[i].fr - v[i].sc;
      if (gain > 0) ans += gain;
    }
    cout << ans;
    return 0;
  }
  if (k >= n) {
    cout << 0;
    return 0;
  }
  vector<ll> suffix(n+1, 0);
  for (int i = n-1; i >= 0; --i) {
    ll gain = v[i].fr - v[i].sc;
    suffix[i] = suffix[i+1] + (gain > 0 ? gain : 0);
  }
  priority_queue<ll> pq;
  ll sumk = 0, best = LLONG_MIN;
  for (int i = 0; i < n; ++i) {
    ll ai = v[i].sc;
    pq.push(ai);
    sumk += ai;
    if (pq.size() > k) {
      sumk -= pq.top();
      pq.pop();
    }
    if (pq.size() == k) {
      ll cand = suffix[i+1] - sumk;
      mxto(best, cand);
    }
  }
  cout << max(0ll, best);
}