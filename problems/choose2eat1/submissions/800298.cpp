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

ll modpow(ll a, ll e, ll m) {
  ll r = 1;
  while (e > 0) {
    if (e & 1) r = (r * a) % m;
    a = (a * a) % m;
    e >>= 1;
  }
  return r;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, m;
  cin >> n >> m;
  vector<int> a(n);
  for (int i = 0; i < n; ++i) cin >> a[i];
  vector<ll> best(n, -1);
  vector<bool> used(n, 0);
  best[0] = 0;
  ll ans = 0;
  for (int it = 0; it < n; ++it) {
    int u = -1;
    for (int i = 0; i < n; ++i) {
      if (!used[i] && (u == -1 || best[i] > best[u])) u = i;
    }
    used[u] = 1;
    ans += best[u];
    for (int v = 0; v < n; ++v) {
      if (!used[v]) {
        ll w = (modpow(a[u], a[v], m) + modpow(a[v], a[u], m)) % m;
        mxto(best[v], w);
      }
    }
  }
  cout << ans;
}