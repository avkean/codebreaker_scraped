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

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n;
  cin >> n;
  vector<pair<ll, ll>> a(n);
  for (int i = 0; i < n; ++i) cin >> a[i].fr >> a[i].sc;
  sort(a.begin(), a.end(), [](const pair<ll, ll> &x, const pair<ll, ll> &y) {
    if (x.sc == y.sc) return x.fr > y.fr;
    return x.sc < y.sc;
  });
  multiset<ll> towers;
  towers.insert(1000000001ll);
  towers.insert(1000000002ll);
  vector<pair<ll, ll>> rest;
  int ans = 0;
  for (int i = 0; i < n; ) {
    if (i+1 < n && a[i].sc == a[i+1].sc) {
      towers.insert(a[i].fr);
      towers.insert(a[i+1].fr);
      ans += 2;
      i += 2;
    } else {
      rest.pb(a[i]);
      i++;
    }
  }
  sort(rest.begin(), rest.end(), [](const pair<ll, ll> &x, const pair<ll, ll> &y) {
    if (x.fr == y.fr) return x.sc > y.sc;
    return x.fr > y.fr;
  });
  for (auto &x : rest) {
    auto it = towers.lower_bound(x.sc);
    if (it == towers.end()) continue;
    towers.erase(it);
    towers.insert(x.fr);
    ans++;
  }
  cout << ans;
}