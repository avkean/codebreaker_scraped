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

const ll INF = (ll)9e18;

vector<ll> compute(const vector<ll> &f, int n) {
  vector<int> v(n);
  vector<double> z(n+1);
  vector<ll> d(n);
  int k = 0;
  v[0] = 0;
  z[0] = -1e100;
  z[1] = 1e100;
  for (int q = 1; q < n; ++q) {
    double s;
    while (1) {
      int vk = v[k];
      double num = (double)(f[q] + (ll)q * q) - double(f[vk] + (ll)vk * vk);
      double den = 2.0 * (q - vk);
      s = num / den;
      if (s <= z[k]) {
        k--;
        if (k < 0) {
          k = 0;
          break;
        }
      } else break;
    }
    ++k;
    v[k] = q;
    z[k] = s;
    z[k+1] = 1e100;
  }
  k = 0;
  for (int i = 0; i < n; ++i) {
    while (z[k+1] < (double)i) ++k;
    int j = v[k];
    ll diff = i - j;
    d[i] = f[j] + diff * diff;
    if (d[i] > INF / 2) d[i] = INF;
  }
  return d;
}

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  int n, c;
  cin >> n >> c;
  vector<string> a(c);
  for (int i = 0; i < c; ++i) cin >> a[i];
  vector<ll> dp(c, INF);
  for (int r = 0; r < c; ++r) if (a[r][0] == '1') dp[r] = 0;
  for (int col = 1; col < n; ++col) {
    vector<ll> best = compute(dp, c);
    vector<ll> ndp(c, INF);
    for (int r = 0; r < c; ++r) if (a[r][col] == '1' && best[r] < INF / 2) ndp[r] = best[r];
    dp.swap(ndp);
  }
  ll ans = INF;
  for (int r = 0; r < c; ++r) mnto(ans, dp[r]);
  cout << ans;
}